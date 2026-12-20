#!/usr/bin/env python3
"""Analytical KF block walker (read-only).

Walks every block body of an Oblivion .kf file using the same layouts as
rust/crates/nif-core/src/walk.rs:

  * all 16 block types the shipped .kf corpus uses;
  * the 20.0.0.4 layout, the 10.2.0.0 legacy sequence layout and the
    10.1.0.106 legacy sequence layout (including its 4-byte block prefix).

The walker only measures bodies, matching the Rust walker.  It does not
evaluate B-spline curves.  `--mode base10` reproduces the v927 10-type
20.0.0.4-only walker as a regression oracle for the 2155 files it already
covered.

Exit status is 0 when every walked file succeeds (or `--allow-failures` is
passed), 1 when a file fails or an input path is missing, and 2 on usage
errors.
"""
from __future__ import annotations

import argparse
import collections
import json
import os
import struct
import sys

VERSION_10_1_0_104 = 0x0A010068
VERSION_10_1_0_106 = 0x0A01006A
VERSION_10_1_0_109 = 0x0A01006D
VERSION_10_1_0_110 = 0x0A01006E
VERSION_10_1_0_113 = 0x0A010071
VERSION_10_2_0_0 = 0x0A020000
VERSION_10_4_0_1 = 0x0A040001
VERSION_20_0_0_4 = 0x14000004
VERSION_20_0_0_5 = 0x14000005
VERSION_20_1_0_0 = 0x14010000

BASE10_TYPES = {
    "NiControllerSequence",
    "NiTransformInterpolator",
    "NiStringPalette",
    "NiBSplineCompTransformInterpolator",
    "NiBSplineData",
    "NiBSplineBasisData",
    "NiTransformData",
    "NiFloatInterpolator",
    "NiFloatData",
    "NiTextKeyExtraData",
}

NEW_TYPES = {
    "NiBSplineCompFloatInterpolator",
    "NiBoolInterpolator",
    "NiBoolData",
    "NiBSplineTransformInterpolator",
    "NiPoint3Interpolator",
    "NiPosData",
}


class WalkError(Exception):
    def __init__(self, kind, block_type=None, block_index=None):
        super().__init__(f"{kind}:{block_type}@{block_index}")
        self.kind = kind
        self.block_type = block_type
        self.block_index = block_index


class Reader:
    def __init__(self, data, offset=0):
        self.data = data
        self.p = offset

    def need(self, n):
        if n < 0 or self.p + n > len(self.data):
            raise WalkError("eof")
        return self.p

    def skip(self, n):
        self.need(n)
        self.p += n

    def take(self, n):
        self.need(n)
        out = self.data[self.p:self.p + n]
        self.p += n
        return out

    def u8(self):
        self.need(1)
        value = self.data[self.p]
        self.p += 1
        return value

    def u16(self):
        self.need(2)
        value = struct.unpack_from("<H", self.data, self.p)[0]
        self.p += 2
        return value

    def u32(self):
        self.need(4)
        value = struct.unpack_from("<I", self.data, self.p)[0]
        self.p += 4
        return value

    def f32(self):
        self.need(4)
        value = struct.unpack_from("<f", self.data, self.p)[0]
        self.p += 4
        return value

    def sized_string_bytes(self):
        length = self.u32()
        return self.take(length)

    def string_array(self, count):
        for _ in range(count):
            self.sized_string_bytes()


def read_header(data):
    r = Reader(data, 0)
    magic = bytearray()
    while len(magic) < 255:
        b = r.u8()
        if b in (0x0A, 0x00):
            break
        magic.append(b)
    magic_text = bytes(magic).decode("latin1")
    version = r.u32()
    if version < 0x05000001:
        num_objects = r.u32()
        return {
            "magic": magic_text,
            "version": version,
            "types": [],
            "type_indices": [0] * num_objects,
            "block_data_offset": r.p,
            "has_type_table": False,
        }
    if "NetImmerse File Format" in magic_text:
        num_objects = r.u32()
        if version == 0x0A000102:
            r.u32()
            for _ in range(3):
                n = r.u8()
                r.skip(n)
    else:
        if version >= 0x14000000:
            r.u8()  # endian byte
        r.u32()  # user version
        num_objects = r.u32()
        r.u32()  # BS stream version
        for _ in range(3):
            n = r.u8()
            r.skip(n)
    num_types = r.u16()
    types = []
    for _ in range(num_types):
        types.append(r.sized_string_bytes().decode("latin1"))
    type_indices = [r.u16() for _ in range(num_objects)]
    num_groups = r.u32()
    for _ in range(num_groups):
        r.u32()
    return {
        "magic": magic_text,
        "version": version,
        "types": types,
        "type_indices": type_indices,
        "block_data_offset": r.p,
        "has_type_table": True,
    }


def _key_group_float(r):
    n = r.u32()
    interp = r.u32() if n else 0
    stride = 8 + (8 if interp == 2 else (12 if interp == 3 else 0))
    r.skip(n * stride)


def _key_group_vec3(r):
    n = r.u32()
    interp = r.u32() if n else 0
    stride = 16 + (24 if interp == 2 else (12 if interp == 3 else 0))
    r.skip(n * stride)


def _key_group_byte(r):
    n = r.u32()
    interp = r.u32() if n else 0
    stride = 5 + (2 if interp == 2 else (12 if interp == 3 else 0))
    r.skip(n * stride)


def _controlled_block(r, version):
    if version < VERSION_10_1_0_104:
        r.string_array(1)  # Target Name
        r.skip(4)  # Controller
        return
    if version < VERSION_10_1_0_106:
        r.skip(4)  # Controller
    else:
        r.skip(8)  # Interpolator, Controller
    if version <= VERSION_10_1_0_110:
        r.skip(4 + 2)  # Blend Interpolator, Blend Index
    if version >= VERSION_10_1_0_106:
        r.skip(1)  # Priority
    if version <= VERSION_10_1_0_113:
        r.string_array(5)  # Node Name .. Interpolator ID
    elif version <= VERSION_20_1_0_0:
        r.skip(4 + 20)  # String Palette, five name offsets
    else:
        r.string_array(5)


def _controller_sequence(r, version):
    r.string_array(1)  # Name
    if version < VERSION_10_1_0_106:
        r.string_array(1)  # Accum Root Name
        r.skip(4)  # Text Keys
        n = r.u32()
        for _ in range(n):
            _controlled_block(r, version)
        return
    n = r.u32()  # Num Controlled Blocks
    r.skip(4)  # Array Grow By
    for _ in range(n):
        _controlled_block(r, version)
    r.skip(4 + 4 + 4 + 4)  # Weight, Text Keys, Cycle Type, Frequency
    if VERSION_10_1_0_106 <= version <= VERSION_10_4_0_1:
        r.skip(4)  # Phase
    r.skip(4 + 4)  # Start Time, Stop Time
    if version == VERSION_10_1_0_106:
        r.skip(1)  # Play Backwards
    r.skip(4)  # Manager
    r.string_array(1)  # Accum Root Name
    if VERSION_10_1_0_113 <= version <= VERSION_20_1_0_0:
        r.skip(4)  # String Palette


def _transform_data(r, version):
    num_rotation_keys = r.u32()
    rotation_type = r.u32() if num_rotation_keys else 0
    if rotation_type != 4:
        stride = 20 + (12 if rotation_type == 3 else 0)
        r.skip(num_rotation_keys * stride)
    else:
        if version <= 0x0A010000:
            r.skip(4)  # Order
        for _ in range(3):
            _key_group_float(r)
    _key_group_vec3(r)  # Translations
    _key_group_float(r)  # Scales


def walk_block(r, type_name, version):
    if type_name == "NiControllerSequence":
        _controller_sequence(r, version)
    elif type_name == "NiTransformInterpolator":
        r.skip(32)  # Translation, Rotation, Scale
        if version <= VERSION_10_1_0_109:
            r.skip(3)  # TRS Valid: bool[3]
        r.skip(4)  # Data
    elif type_name == "NiStringPalette":
        r.string_array(1)  # Palette
        r.skip(4)  # Length (declared)
    elif type_name == "NiBSplineCompTransformInterpolator":
        r.skip(16)  # Start/Stop/Spline Data/Basis Data
        r.skip(32)  # NiQuatTransform
        r.skip(12)  # Translation, Rotation, Scale Handles
        r.skip(24)  # 3 offset / half-range pairs
    elif type_name == "NiBSplineTransformInterpolator":
        r.skip(16)
        r.skip(32)  # NiQuatTransform
        r.skip(12)  # 3 handles
    elif type_name == "NiBSplineCompFloatInterpolator":
        r.skip(16)  # Start/Stop/Spline Data/Basis Data
        r.skip(8)  # Value, Handle
        r.skip(8)  # Float Offset, Float Half Range
    elif type_name == "NiBSplineData":
        nf = r.u32()
        r.skip(nf * 4)
        nc = r.u32()
        r.skip(nc * 2)
    elif type_name == "NiBSplineBasisData":
        r.skip(4)
    elif type_name == "NiFloatInterpolator":
        r.skip(8)  # Value, Data
    elif type_name == "NiFloatData":
        _key_group_float(r)
    elif type_name == "NiBoolInterpolator":
        r.skip(1 + 4)  # Value, Data
    elif type_name == "NiBoolData":
        _key_group_byte(r)
    elif type_name == "NiPosData":
        _key_group_vec3(r)
    elif type_name == "NiPoint3Interpolator":
        r.skip(12 + 4)  # Value, Data
    elif type_name == "NiTransformData":
        _transform_data(r, version)
    elif type_name == "NiTextKeyExtraData":
        r.string_array(1)  # Name
        n = r.u32()
        for _ in range(n):
            r.skip(4)  # Time
            r.string_array(1)  # Value
    else:
        raise WalkError("unsupported_type", type_name)


def block_body_prefix(version, type_name):
    # Mirrors walk.rs: the 10.0.1.x / 10.1.0.x lines prefix each block body
    # with a 4-byte word.  The bhkCollisionObject subclasses opt out, but a
    # .kf only carries the animation / geometry-data types above.
    if 0x0A000100 <= version <= VERSION_10_1_0_106:
        return 4
    return 0


def walk_file(path, mode="full"):
    with open(path, "rb") as handle:
        data = handle.read()
    header = read_header(data)
    version = header["version"]
    if not header["has_type_table"]:
        return {
            "path": path,
            "ok": False,
            "cause": "no_type_table",
            "type": None,
            "block_index": None,
            "version": version,
        }
    if mode == "base10" and version != VERSION_20_0_0_4:
        return {
            "path": path,
            "ok": False,
            "cause": "legacy_version",
            "type": "NiControllerSequence",
            "block_index": 0,
            "version": version,
        }
    r = Reader(data, header["block_data_offset"])
    for index, type_index in enumerate(header["type_indices"]):
        if type_index >= len(header["types"]):
            return {
                "path": path,
                "ok": False,
                "cause": "bad_type_index",
                "type": None,
                "block_index": index,
                "version": version,
            }
        type_name = header["types"][type_index]
        if mode == "base10" and type_name not in BASE10_TYPES:
            return {
                "path": path,
                "ok": False,
                "cause": "unsupported_type",
                "type": type_name,
                "block_index": index,
                "version": version,
            }
        if mode == "base10":
            prefix = 0
        else:
            prefix = block_body_prefix(version, type_name)
        try:
            r.skip(prefix)
            walk_block(r, type_name, version)
        except WalkError as error:
            return {
                "path": path,
                "ok": False,
                "cause": error.kind,
                "type": type_name,
                "block_index": index,
                "version": version,
            }
    return {
        "path": path,
        "ok": True,
        "cause": None,
        "type": None,
        "block_index": None,
        "version": version,
        "end_offset": r.p,
        "file_size": len(data),
    }


def collect_block_ranges(path, mode="full"):
    with open(path, "rb") as handle:
        data = handle.read()
    header = read_header(data)
    version = header["version"]
    r = Reader(data, header["block_data_offset"])
    blocks = []
    for index, type_index in enumerate(header["type_indices"]):
        type_name = header["types"][type_index]
        prefix = 0 if mode == "base10" else block_body_prefix(version, type_name)
        r.skip(prefix)
        start = r.p
        walk_block(r, type_name, version)
        blocks.append({
            "index": index,
            "type": type_name,
            "start": start,
            "end": r.p,
        })
    return data, header, blocks


def _decode_bool_interpolator(data, start):
    value = data[start]
    data_index = struct.unpack_from("<I", data, start + 1)[0]
    return {"value": value, "data_index": data_index}


def _decode_bool_data(data, start):
    q = start
    count = struct.unpack_from("<I", data, q)[0]
    q += 4
    interpolation = struct.unpack_from("<I", data, q)[0] if count else 0
    if count:
        q += 4
    keys = []
    for _ in range(count):
        time = struct.unpack_from("<f", data, q)[0]
        q += 4
        value = data[q]
        q += 1
        if interpolation == 2:
            q += 2
        elif interpolation == 3:
            q += 12
        keys.append([round(time, 6), value])
    return {
        "count": count,
        "interpolation": interpolation,
        "keys": keys,
    }


def _decode_point3_interpolator(data, start):
    x, y, z = struct.unpack_from("<fff", data, start)
    data_index = struct.unpack_from("<I", data, start + 12)[0]
    return {
        "value": [round(x, 6), round(y, 6), round(z, 6)],
        "data_index": data_index,
    }


def _decode_pos_data(data, start):
    q = start
    count = struct.unpack_from("<I", data, q)[0]
    q += 4
    interpolation = struct.unpack_from("<I", data, q)[0] if count else 0
    if count:
        q += 4
    keys = []
    for _ in range(count):
        time = struct.unpack_from("<f", data, q)[0]
        q += 4
        x, y, z = struct.unpack_from("<fff", data, q)
        q += 12
        if interpolation == 2:
            q += 24
        elif interpolation == 3:
            q += 12
        keys.append([round(time, 6), [round(x, 6), round(y, 6), round(z, 6)]])
    return {
        "count": count,
        "interpolation": interpolation,
        "keys": keys,
    }


def _decode_spline_comp_float(data, start):
    values = struct.unpack_from("<ffiifIff", data, start)
    return {
        "start_time": round(values[0], 6),
        "stop_time": round(values[1], 6),
        "spline_data_index": values[2],
        "basis_data_index": values[3],
        "value": round(values[4], 6),
        "handle": values[5],
        "float_offset": round(values[6], 6),
        "float_half_range": round(values[7], 6),
    }


def _decode_spline_transform(data, start):
    values = struct.unpack_from("<ffii3f4ffIII", data, start)
    return {
        "start_time": round(values[0], 6),
        "stop_time": round(values[1], 6),
        "spline_data_index": values[2],
        "basis_data_index": values[3],
        "translation": [round(v, 6) for v in values[4:7]],
        "rotation": [round(v, 6) for v in values[7:11]],
        "scale": round(values[11], 6),
        "translation_handle": values[12],
        "rotation_handle": values[13],
        "scale_handle": values[14],
    }


def _decode_legacy_sequence(data, start, version):
    q = start
    def u32():
        nonlocal q
        value = struct.unpack_from("<I", data, q)[0]
        q += 4
        return value
    def f32():
        nonlocal q
        value = struct.unpack_from("<f", data, q)[0]
        q += 4
        return value
    def sized_string():
        nonlocal q
        length = u32()
        value = data[q:q + length].decode("latin1")
        q += length
        return value
    name = sized_string()
    count = u32()
    grow = u32()
    controlled = []
    for _ in range(count):
        interpolator = u32()
        controller = u32()
        blend = None
        blend_index = None
        if version <= VERSION_10_1_0_110:
            blend = u32()
            blend_index = struct.unpack_from("<H", data, q)[0]
            q += 2
        priority = data[q] if version >= VERSION_10_1_0_106 else None
        if version >= VERSION_10_1_0_106:
            q += 1
        if version <= VERSION_10_1_0_113:
            strings = [sized_string() for _ in range(5)]
            controlled.append({
                "interpolator_index": interpolator,
                "controller_index": controller,
                "blend_interpolator_index": blend,
                "blend_index": blend_index,
                "priority": priority,
                "legacy_strings": strings,
            })
        elif version <= VERSION_20_1_0_0:
            palette = u32()
            offsets = [u32() for _ in range(5)]
            controlled.append({
                "interpolator_index": interpolator,
                "controller_index": controller,
                "priority": priority,
                "string_palette_index": palette,
                "offsets": offsets,
            })
        else:
            strings = [sized_string() for _ in range(5)]
            controlled.append({
                "interpolator_index": interpolator,
                "controller_index": controller,
                "priority": priority,
                "strings": strings,
            })
    weight = f32()
    text_key_block = u32()
    cycle_type = u32()
    frequency = f32()
    phase = f32() if VERSION_10_1_0_106 <= version <= VERSION_10_4_0_1 else 0.0
    start_time = f32()
    stop_time = f32()
    play_backwards = None
    if version == VERSION_10_1_0_106:
        play_backwards = data[q]
        q += 1
    manager = u32()
    accum_root = sized_string()
    palette = u32() if VERSION_10_1_0_113 <= version <= VERSION_20_1_0_0 else None
    return {
        "name": name,
        "controlled_block_count": count,
        "array_grow_by": grow,
        "first_controlled_block": controlled[0] if controlled else None,
        "weight": round(weight, 6),
        "text_key_block": text_key_block,
        "cycle_type": cycle_type,
        "frequency": round(frequency, 6),
        "phase": round(phase, 6),
        "start_time": round(start_time, 6),
        "stop_time": round(stop_time, 6),
        "play_backwards": play_backwards,
        "manager_index": manager,
        "target_name": accum_root,
        "string_palette_index": palette,
    }


def dump_values(path):
    data, header, blocks = collect_block_ranges(path)
    out = {
        "path": path,
        "version": header["version"],
        "blocks": len(blocks),
        "first": {},
    }
    seen = set()
    for block in blocks:
        type_name = block["type"]
        start = block["start"]
        if type_name in seen:
            continue
        if type_name == "NiBoolInterpolator":
            out["first"]["NiBoolInterpolator"] = _decode_bool_interpolator(data, start)
            seen.add(type_name)
        elif type_name == "NiBoolData":
            decoded = _decode_bool_data(data, start)
            decoded["first_keys"] = decoded["keys"][:3]
            decoded["last_key"] = decoded["keys"][-1] if decoded["keys"] else None
            del decoded["keys"]
            out["first"]["NiBoolData"] = decoded
            seen.add(type_name)
        elif type_name == "NiPoint3Interpolator":
            out["first"]["NiPoint3Interpolator"] = _decode_point3_interpolator(data, start)
            seen.add(type_name)
        elif type_name == "NiPosData":
            decoded = _decode_pos_data(data, start)
            decoded["first_keys"] = decoded["keys"][:2]
            del decoded["keys"]
            out["first"]["NiPosData"] = decoded
            seen.add(type_name)
        elif type_name == "NiBSplineCompFloatInterpolator":
            out["first"]["NiBSplineCompFloatInterpolator"] = _decode_spline_comp_float(data, start)
            seen.add(type_name)
        elif type_name == "NiBSplineTransformInterpolator":
            out["first"]["NiBSplineTransformInterpolator"] = _decode_spline_transform(data, start)
            seen.add(type_name)
        elif type_name == "NiControllerSequence" and header["version"] != VERSION_20_0_0_4:
            out["first"]["NiControllerSequence"] = _decode_legacy_sequence(
                data, start, header["version"]
            )
            seen.add(type_name)
    return out


def iter_kf_files(paths):
    for input_path in paths:
        if os.path.isfile(input_path):
            yield input_path
            continue
        if not os.path.isdir(input_path):
            raise FileNotFoundError(input_path)
        for root, dirs, files in os.walk(input_path):
            dirs.sort()
            for name in sorted(files):
                if name.lower().endswith(".kf"):
                    yield os.path.join(root, name)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="+", help=".kf files or directories to scan")
    parser.add_argument("--mode", choices=("full", "base10"), default="full")
    parser.add_argument("--json", dest="json_path", default=None)
    parser.add_argument("--allow-failures", action="store_true")
    parser.add_argument("--values", action="store_true",
                        help="print decoded representative values as JSON")
    args = parser.parse_args(argv)

    if args.values:
        results = [dump_values(path) for path in iter_kf_files(args.paths)]
        print(json.dumps(results, indent=2, sort_keys=True))
        return 0

    results = []
    failures = collections.Counter()
    ok = 0
    try:
        files = list(iter_kf_files(args.paths))
    except FileNotFoundError as error:
        print(f"kf_walker: missing path: {error}", file=sys.stderr)
        return 2
    for path in files:
        result = walk_file(path, args.mode)
        results.append(result)
        if result["ok"]:
            ok += 1
        else:
            failures[(result["cause"], result["type"])] += 1
    if args.json_path:
        with open(args.json_path, "w", encoding="utf-8") as handle:
            json.dump(results, handle, indent=1)
    print(f"mode={args.mode} files={len(files)} ok={ok} fail={len(files) - ok}")
    for (cause, type_name), count in sorted(failures.items(), key=lambda item: (-item[1], str(item[0]))):
        print(f"  {cause}:{type_name} {count}")
    if failures and not args.allow_failures:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
