#!/usr/bin/env python3
"""Read-only RE probe helpers for the Oblivion x86 executable.

Wraps the ad-hoc probes used during static RE:
  python3 scripts/re_probe.py pe-info
  python3 scripts/re_probe.py bytes 0x588794 16
  python3 scripts/re_probe.py str 0xA6A0D8
  python3 scripts/re_probe.py rtti 0xA73A0C
  python3 scripts/re_probe.py find-ptr 0xA6A0D8
  python3 scripts/re_probe.py disasm 0x588794 0x5887B5
  python3 scripts/re_probe.py xref 0xA6A0D8

The canonical input is the real Oblivion executable; nothing here writes to
it.  Disassembly uses a pre-generated objdump text file (set --objdump or
OBLIVION_OBJDUMP; default /tmp/opencode/objdump_text.txt).
"""
from __future__ import annotations

import argparse
import os
import re
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

DEFAULT_PE = "/mnt/d/re/Oblivion.exe"
DEFAULT_OBJDUMP = "/tmp/opencode/objdump_text.txt"
DEFAULT_IMAGE_BASE = 0x400000
LINE_RE = re.compile(r"^\s*([0-9a-fA-F]+):")


def parse_int(value: str) -> int:
    """Parse decimal or 0x-prefixed hex."""
    text = value.strip()
    if text.lower().startswith("0x"):
        return int(text, 16)
    return int(text, 10)


@dataclass
class Section:
    """One PE section header and its RVA/raw mapping."""

    name: str
    virtual_address: int
    virtual_size: int
    raw_offset: int
    raw_size: int


class PEImage:
    """Minimal PE32 reader: VA<->file-offset mapping and string/RTTI helpers."""

    def __init__(self, data: bytes):
        self.data = data
        if len(data) < 0x40 or data[:2] != b"MZ":
            raise ValueError("not a DOS/PE image (missing MZ)")
        self.pe_offset = self._u32(0x3C)
        if data[self.pe_offset : self.pe_offset + 4] != b"PE\0\0":
            raise ValueError("not a PE image (missing PE signature)")
        coff = self.pe_offset + 4
        self.section_count = self._u16(coff + 2)
        optional_size = self._u16(coff + 16)
        optional = coff + 20
        magic = self._u16(optional)
        if magic != 0x10B:
            raise ValueError(f"unsupported PE optional header magic: 0x{magic:04x}")
        self.image_base = self._u32(optional + 28)
        self.size_of_headers = self._u32(optional + 60)
        self.sections: list[Section] = []
        section_table = optional + optional_size
        for index in range(self.section_count):
            offset = section_table + index * 40
            raw_name = data[offset : offset + 8]
            name = raw_name.split(b"\0", 1)[0].decode("ascii", errors="replace")
            virtual_size, virtual_address, raw_size, raw_offset = struct.unpack_from(
                "<IIII", data, offset + 8
            )
            self.sections.append(
                Section(name, virtual_address, virtual_size, raw_offset, raw_size)
            )

    @classmethod
    def from_path(cls, path: str | os.PathLike[str]) -> "PEImage":
        return cls(Path(path).read_bytes())

    def _u16(self, offset: int) -> int:
        return struct.unpack_from("<H", self.data, offset)[0]

    def _u32(self, offset: int) -> int:
        return struct.unpack_from("<I", self.data, offset)[0]

    def va_to_offset(self, va: int) -> int | None:
        """Map an absolute VA to a file offset, or None if unmapped."""
        rva = va - self.image_base
        for section in self.sections:
            extent = max(section.virtual_size, section.raw_size)
            if section.virtual_address <= rva < section.virtual_address + extent:
                delta = rva - section.virtual_address
                if delta >= section.raw_size:
                    return None
                return section.raw_offset + delta
        if 0 <= rva < self.size_of_headers:
            return rva
        return None

    def offset_to_va(self, offset: int) -> int | None:
        """Map a file offset inside a section to an absolute VA."""
        for section in self.sections:
            if section.raw_offset <= offset < section.raw_offset + section.raw_size:
                return self.image_base + section.virtual_address + (offset - section.raw_offset)
        return None

    def is_va(self, va: int) -> bool:
        return self.va_to_offset(va) is not None

    def read(self, va: int, size: int) -> bytes | None:
        offset = self.va_to_offset(va)
        if offset is None or offset + size > len(self.data):
            return None
        return self.data[offset : offset + size]

    def u32_at(self, va: int) -> int | None:
        raw = self.read(va, 4)
        if raw is None:
            return None
        return struct.unpack("<I", raw)[0]

    def cstring(self, va: int, max_len: int = 256) -> str | None:
        """Read a NUL-terminated Latin-1 string starting at va."""
        offset = self.va_to_offset(va)
        if offset is None:
            return None
        end = self.data.find(b"\0", offset, offset + max_len)
        if end < 0:
            end = min(offset + max_len, len(self.data))
        return self.data[offset:end].decode("latin1", errors="replace")

    def rtti_name(self, vtable_va: int) -> str | None:
        """Return the MSVC RTTI mangled type name for a vtable, if present."""
        col = self.u32_at(vtable_va - 4)
        if col is None or not self.is_va(col):
            return None
        type_descriptor = self.u32_at(col + 0x0C)
        if type_descriptor is None or not self.is_va(type_descriptor):
            return None
        return self.cstring(type_descriptor + 8)

    def find_pointer(self, target_va: int) -> list[tuple[int, int | None]]:
        """Find 4-byte little-endian occurrences of target_va.

        Returns (file_offset, va_or_None) pairs.  The vtable's own 4-byte slots
        and raw .rdata constants are included, so callers should filter by
        section or VA when they want code references only.
        """
        needle = struct.pack("<I", target_va)
        hits: list[tuple[int, int | None]] = []
        start = 0
        while True:
            offset = self.data.find(needle, start)
            if offset < 0:
                break
            hits.append((offset, self.offset_to_va(offset)))
            start = offset + 1
        return hits


def parse_objdump_lines(objdump_path: str) -> list[tuple[int, str]]:
    """Extract (address, original_line) pairs from objdump -d output."""
    lines: list[tuple[int, str]] = []
    with open(objdump_path, encoding="utf-8", errors="replace") as handle:
        for raw in handle:
            match = LINE_RE.match(raw)
            if match:
                lines.append((int(match.group(1), 16), raw.rstrip("\n")))
    return lines


def filter_disasm(
    lines: list[tuple[int, str]], start: int, end: int
) -> list[str]:
    """Return source lines whose address is in [start, end)."""
    return [line for address, line in lines if start <= address < end]


def filter_xrefs(lines: list[tuple[int, str]], target: int) -> list[str]:
    """Return disassembly lines that mention an absolute target address."""
    pattern = re.compile(rf"0x{target:x}\b", re.IGNORECASE)
    needle = f"0x{target:x}"
    return [line for _, line in lines if needle in line.lower() or pattern.search(line)]


def _build_pe_fixture() -> tuple[bytes, dict[str, int]]:
    """Build a minimal PE32 file with a .rdata section for tests."""
    image_base = 0x400000
    section_rva = 0x1000
    raw_off = 0x200
    raw_size = 0x400
    blob = bytearray(raw_off + raw_size)
    section_va = image_base + section_rva

    def put(rva_offset: int, payload: bytes) -> int:
        blob[raw_off + rva_offset : raw_off + rva_offset + len(payload)] = payload
        return section_va + rva_offset

    hello = put(0x00, b"hello\0")
    put(0x80, struct.pack("<I", 0) + b"\0" * 8 + struct.pack("<I", section_va + 0xA0))
    put(0xA0, b"\0" * 8 + b".?AVFoo@@\0")
    put(0x40, struct.pack("<I", 0xDEADBEEF))
    put(0x3C, struct.pack("<I", section_va + 0x80))
    blob[raw_off + 0x200 : raw_off + 0x204] = b"\x90\x90\x90\x90"

    pe = bytearray(0x80)
    pe[0:4] = b"PE\0\0"
    struct.pack_into("<H", pe, 4, 0x14C)  # COFF machine i386
    struct.pack_into("<H", pe, 6, 1)  # one section
    struct.pack_into("<H", pe, 20, 0xE0)  # optional header size
    opt = bytearray(0xE0)
    struct.pack_into("<H", opt, 0, 0x10B)
    struct.pack_into("<I", opt, 28, image_base)
    struct.pack_into("<I", opt, 60, 0x200)
    pe[24 : 24 + 0xE0] = opt
    section = bytearray(40)
    section[0:7] = b".rdata\0"
    struct.pack_into("<IIII", section, 8, raw_size, section_rva, raw_size, raw_off)
    pe.extend(section)
    out = bytearray(raw_off)
    out[0:2] = b"MZ"
    struct.pack_into("<I", out, 0x3C, 0x80)
    out[0x80 : 0x80 + len(pe)] = pe
    out[raw_off : raw_off + raw_size] = blob[raw_off : raw_off + raw_size]
    return bytes(out), {
        "image_base": image_base,
        "section_rva": section_rva,
        "hello": hello,
        "vtable": section_va + 0x40,
    }


def cmd_pe_info(image: PEImage) -> int:
    print(f"image_base\t0x{image.image_base:x}")
    print(f"sections\t{len(image.sections)}")
    for section in image.sections:
        print(
            f"{section.name}\tva=0x{image.image_base + section.virtual_address:x}"
            f"\tvsize=0x{section.virtual_size:x}\traw=0x{section.raw_offset:x}"
            f"\trsize=0x{section.raw_size:x}"
        )
    return 0


def cmd_bytes(image: PEImage, va: int, size: int) -> int:
    raw = image.read(va, size)
    if raw is None:
        print(f"unmapped: 0x{va:x} ({size} bytes)", file=sys.stderr)
        return 2
    print(raw.hex(" "))
    return 0


def cmd_str(image: PEImage, va: int) -> int:
    text = image.cstring(va)
    if text is None:
        print(f"unmapped: 0x{va:x}", file=sys.stderr)
        return 2
    print(f"0x{va:x}\t{text!r}")
    return 0


def cmd_rtti(image: PEImage, vtable_va: int) -> int:
    name = image.rtti_name(vtable_va)
    if name is None:
        print(f"no RTTI vtable at 0x{vtable_va:x}", file=sys.stderr)
        return 2
    print(f"0x{vtable_va:x}\t{name}")
    return 0


def cmd_find_ptr(image: PEImage, target_va: int) -> int:
    hits = image.find_pointer(target_va)
    for offset, va in hits:
        where = f"0x{va:x}" if va is not None else "-"
        print(f"file=0x{offset:x}\tva={where}")
    print(f"hits={len(hits)}")
    return 0


def cmd_disasm(objdump_path: str, start: int, end: int) -> int:
    lines = parse_objdump_lines(objdump_path)
    if not lines:
        print(f"no disassembly lines in {objdump_path}", file=sys.stderr)
        return 2
    for line in filter_disasm(lines, start, end):
        print(line)
    return 0


def cmd_xref(objdump_path: str, target: int) -> int:
    lines = parse_objdump_lines(objdump_path)
    matches = filter_xrefs(lines, target)
    for line in matches:
        print(line)
    print(f"xrefs={len(matches)}")
    return 0


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pe", default=os.environ.get("OBLIVION_PE", DEFAULT_PE))
    parser.add_argument(
        "--objdump",
        default=os.environ.get("OBLIVION_OBJDUMP", DEFAULT_OBJDUMP),
    )
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("pe-info", help="print image base and section table")
    p_bytes = sub.add_parser("bytes", help="dump raw bytes at a VA")
    p_bytes.add_argument("va", type=parse_int)
    p_bytes.add_argument("size", type=parse_int)
    p_str = sub.add_parser("str", help="read a NUL-terminated string at a VA")
    p_str.add_argument("va", type=parse_int)
    p_rtti = sub.add_parser("rtti", help="read RTTI name pointed to by a vtable")
    p_rtti.add_argument("vtable", type=parse_int)
    p_ptr = sub.add_parser("find-ptr", help="find absolute 4-byte pointers")
    p_ptr.add_argument("target", type=parse_int)
    p_dis = sub.add_parser("disasm", help="print objdump lines in [start, end)")
    p_dis.add_argument("start", type=parse_int)
    p_dis.add_argument("end", type=parse_int)
    p_xref = sub.add_parser("xref", help="find objdump lines mentioning target")
    p_xref.add_argument("target", type=parse_int)
    return parser


def main(argv: list[str] | None = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)
    if args.command in ("disasm", "xref"):
        if args.command == "disasm":
            return cmd_disasm(args.objdump, args.start, args.end)
        return cmd_xref(args.objdump, args.target)
    try:
        image = PEImage.from_path(args.pe)
    except (OSError, ValueError) as exc:
        print(f"re_probe: {exc}", file=sys.stderr)
        return 2
    if args.command == "pe-info":
        return cmd_pe_info(image)
    if args.command == "bytes":
        return cmd_bytes(image, args.va, args.size)
    if args.command == "str":
        return cmd_str(image, args.va)
    if args.command == "rtti":
        return cmd_rtti(image, args.vtable)
    if args.command == "find-ptr":
        return cmd_find_ptr(image, args.target)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
