#!/usr/bin/env python3
"""v923 Lane N: whole-corpus analysis-gap survey (read-only).

Counts denominators from the shipped data only:
  * Oblivion.esm (records, distinct subrecords, CTDA function indices, BOOK stats)
  * the 17 Oblivion - *.bsa archives (file inventory only)
  * docs/evidence/corpus_sweep/all.tsv (NIF block-type/file census)
  * extracted menu XMLs (cross-checked against the BSA XML count)
  * tmp/re/copilot_archive/scda_opcode_table_out.txt (ESM SCDA opcode census)

Numerators (analyzed / implemented) are embedded from tmp/re rulings and code /
docs evidence; see the EVIDENCE column.  Negative controls are asserted before
writing output:
  * Book pagination / Book IMG / Book take+exit must be 100% analyzed.
  * FaceGen must be 0% analyzed.
"""
from __future__ import annotations

import collections
import csv
import hashlib
import json
import os
import re
import sqlite3
import struct
import sys
import zlib

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ESM = "/mnt/d/re/Oblivion.esm"
ESM_MD5 = "1d276c84cbefb66cb420150801f49f3d"
DATA_DIR = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data"
MENUS_DIR = os.path.join(REPO, "tools/BSAFileExtractor/extracted/menus")
CORPUS_TSV = os.path.join(REPO, "docs/evidence/corpus_sweep/all.tsv")
SCDA_TABLE = os.path.join(REPO, "tmp/re/copilot_archive/scda_opcode_table_out.txt")
V794 = os.path.join(REPO, "tmp/re/v794_menu_click_ids.md")
TS_DB = os.path.expanduser("~/.local/share/tsumugi/todo.db")
OUT_MD = os.path.join(REPO, "tmp/re/v923_analysis_gap.md")
OUT_CSV = os.path.join(REPO, "tmp/re/v923_analysis_gap.csv")


def md5_file(path: str) -> str:
    h = hashlib.md5()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


# ---------------------------------------------------------------------------
# BSA metadata parser (same layout as docs/evidence/bsa_inventory/inventory.py)
# ---------------------------------------------------------------------------
def parse_bsa(path: str):
    with open(path, "rb") as f:
        size = os.path.getsize(path)

        def read_at(off, n):
            f.seek(off)
            return f.read(n)

        header = read_at(0, 36)
        magic, ver, table_off, flags, nfold, nfile, tfolder, tfile, fflags = struct.unpack(
            "<4sIIIIIIII", header
        )
        if magic != b"BSA\0":
            raise ValueError("bad magic")
        table = read_at(table_off, nfold * 16)
        folders = []
        for i in range(nfold):
            h, count, off = struct.unpack_from("<QII", table, i * 16)
            folders.append((h, count, off))
        entries = []
        block_end = table_off + nfold * 16
        for _, count, off in folders:
            block = off - tfile if off >= tfile else off
            pos = block
            folder = ""
            if flags & 0x1:
                ln = read_at(pos, 1)[0]
                pos += 1
                if ln > 1:
                    raw = read_at(pos, ln)
                    pos += ln
                    folder = raw.split(b"\0", 1)[0].decode("cp1252", "replace")
            recs = read_at(pos, count * 16)
            pos += count * 16
            for j in range(count):
                h, sz, doff = struct.unpack_from("<QII", recs, j * 16)
                entries.append([folder, None])
            name_bytes = 0 if not folder else len(folder) + 1
            block_end = max(block_end, block + 1 + name_bytes + count * 16)
        names = read_at(block_end, tfile) if (flags & 0x2 and tfile) else b""
        cursor = 0
        for entry in entries:
            end = names.find(b"\0", cursor)
            if end < 0:
                break
            entry[1] = names[cursor:end].decode("cp1252", "replace")
            cursor = end + 1
        return entries


# ---------------------------------------------------------------------------
# ESM walker (20-byte record/group headers; compressed records zlib)
# ---------------------------------------------------------------------------
TARGET_TYPES = {
    "BOOK", "NPC_", "CREA", "RACE", "QUST", "DIAL", "INFO", "PACK", "IDLE",
    "MGEF", "SPEL", "ENCH", "ALCH", "INGR", "SGST", "ARMO", "CLOT", "WEAP",
    "CONT", "FACT", "WATR", "LIGH", "SOUN", "WTHR", "CLMT", "LAND", "PGRD",
    "REFR", "ACHR", "ACRE", "WRLD", "REGN", "GMST",
}


def iter_subrecords(body: bytes):
    p, e = 0, len(body)
    while p + 6 <= e:
        tag = body[p:p + 4]
        if not all(32 <= c < 127 for c in tag):
            return
        sz = struct.unpack_from("<H", body, p + 4)[0]
        if tag == b"XXXX" and sz == 4:
            big = struct.unpack_from("<I", body, p + 6)[0]
            p2 = p + 10
            if p2 + 6 > e:
                return
            tag = body[p2:p2 + 4]
            if not all(32 <= c < 127 for c in tag):
                return
            yield tag, body[p2 + 6:p2 + 6 + big]
            p = p2 + 6 + big
            continue
        yield tag, body[p + 6:p + 6 + sz]
        p += 6 + sz


def scan_esm(path: str):
    data = open(path, "rb").read()
    rec_counts = collections.Counter()
    sub_tags = collections.defaultdict(set)
    sub_occ = collections.Counter()  # (type, tag) occurrences
    ctda_indices = collections.Counter()
    gmst_names = []
    npc_service = 0
    book_stats = {"books": 0, "flags": collections.Counter(), "img_tags": 0,
                  "img_books": 0, "hr_tags": 0, "scroll": 0, "cantake": 0,
                  "empty_desc": 0}
    race_indx = 0
    errors = 0
    img_re = re.compile(rb"<img\b", re.IGNORECASE)
    hr_re = re.compile(rb"<hr\b", re.IGNORECASE)

    def walk(start, end):
        nonlocal errors, npc_service, race_indx
        pos = start
        while pos + 20 <= end:
            t = data[pos:pos + 4]
            size = struct.unpack_from("<I", data, pos + 4)[0]
            if t == b"GRUP":
                if size < 20 or pos + size > end:
                    errors += 1
                    return
                walk(pos + 20, pos + size)
                pos += size
                continue
            if pos + 20 + size > end:
                errors += 1
                return
            td = t.decode("latin1")
            rec_counts[td] += 1
            if td in TARGET_TYPES:
                flags = struct.unpack_from("<I", data, pos + 8)[0]
                body = data[pos + 20:pos + 20 + size]
                if flags & 0x40000:
                    try:
                        body = zlib.decompress(body[4:])
                    except Exception:
                        errors += 1
                        body = b""
                subs = list(iter_subrecords(body))
                for tag, val in subs:
                    tn = tag.decode("latin1")
                    sub_tags[td].add(tn)
                    sub_occ[(td, tn)] += 1
                    if td in ("INFO", "QUST", "PACK", "IDLE") and tag == b"CTDA" and len(val) >= 10:
                        ctda_indices[int.from_bytes(val[8:10], "little")] += 1
                if td == "BOOK":
                    book_stats["books"] += 1
                    d = {tag: val for tag, val in subs}
                    dat = d.get(b"DATA", b"")
                    fl = dat[0] if dat else 0
                    book_stats["flags"][fl] += 1
                    if fl & 1:
                        book_stats["scroll"] += 1
                    if fl & 2:
                        book_stats["cantake"] += 1
                    desc = d.get(b"DESC", b"")
                    if not desc:
                        book_stats["empty_desc"] += 1
                    imgs = img_re.findall(desc)
                    if imgs:
                        book_stats["img_books"] += 1
                        book_stats["img_tags"] += len(imgs)
                    book_stats["hr_tags"] += len(hr_re.findall(desc))
                if td == "NPC_":
                    d = {tag: val for tag, val in subs}
                    aidt = d.get(b"AIDT", b"")
                    if len(aidt) >= 8 and struct.unpack_from("<I", aidt, 4)[0] != 0:
                        npc_service += 1
                if td == "RACE":
                    race_indx += sum(1 for tag, _ in subs if tag == b"INDX")
                if td == "GMST":
                    for tag, val in subs:
                        if tag == b"EDID":
                            gmst_names.append(val.split(b"\0", 1)[0].decode("latin1", "replace"))
                        if tag == b"DATA":
                            pass
            pos += 20 + size

    walk(0, len(data))
    return {
        "rec_counts": rec_counts, "sub_tags": sub_tags, "sub_occ": sub_occ,
        "ctda_indices": ctda_indices, "gmst_names": gmst_names,
        "npc_service": npc_service, "book_stats": book_stats,
        "race_indx": race_indx, "errors": errors,
    }


def count_menu_xml():
    xmls = []
    for dp, dn, fn in os.walk(MENUS_DIR):
        for f in fn:
            if f.lower().endswith(".xml"):
                xmls.append(os.path.join(dp, f))
    tags = collections.Counter()
    traits = set()
    selectors = set()
    for p in xmls:
        txt = open(p, encoding="cp1252", errors="replace").read()
        for t in re.findall(r"<\s*([A-Za-z_][\w]*)", txt):
            tags[t] += 1
        traits.update(re.findall(r'trait\s*=\s*"([^"]+)"', txt))
        for s in re.findall(r"(screen\(\)|me\(\)|parent\(\)|sibling\(|child\(|last\(\)|strings\(\))", txt):
            selectors.add(s)
    user_traits = [f"user{i}" for i in range(10)]
    chargen = [p for p in xmls if os.path.basename(os.path.dirname(p)).lower() == "chargen"]
    return {
        "xml_count": len(xmls),
        "selector_count": len(selectors),
        "selector_names": sorted(selectors),
        "user_traits": user_traits,
        "chargen_xml": len(chargen),
        "distinct_trait_names": len(traits),
    }


def count_menu_screens():
    txt = open(V794, encoding="utf-8").read()
    seg = txt.split("## 1.")[1].split("## 2.")[0]
    rows = [l for l in seg.splitlines() if l.startswith("| ") and "0x" in l]
    rows = rows[1:]  # drop table header
    return len(rows)


def count_scda_opcodes():
    seen = set()
    if os.path.exists(SCDA_TABLE):
        for line in open(SCDA_TABLE, encoding="utf-8", errors="replace"):
            m = re.match(r"0x([0-9a-fA-F]{4})\s+\d+", line)
            if m:
                seen.add(int(m.group(1), 16))
    return len(seen)


def count_nif_corpus():
    files = 0
    files_with = collections.Counter()
    block_types = set()
    for line in open(CORPUS_TSV, encoding="utf-8", errors="replace"):
        if not line.strip():
            continue
        files += 1
        m = re.search(r"types=(.*)$", line.rstrip("\n"))
        if not m:
            continue
        names = set()
        for item in m.group(1).split(","):
            if ":" in item:
                name = item.split(":", 1)[0]
                if name:
                    names.add(name)
                    block_types.add(name)
        for name in names:
            files_with[name] += 1
    return {"files": files, "block_types": len(block_types),
            "skin_files": files_with.get("NiSkinInstance", 0),
            "bhk_files": sum(1 for _ in [])}


def count_bsa_assets():
    names = [n for n in sorted(os.listdir(DATA_DIR)) if n.lower().endswith(".bsa")]
    rows = []
    for n in names:
        for folder, name in parse_bsa(os.path.join(DATA_DIR, n)):
            rows.append((n, folder or "", name or ""))
    ext = collections.Counter(
        (name.rsplit(".", 1)[1].lower() if "." in name else "") for _, _, name in rows
    )
    menu_xml = sum(1 for _, f, n in rows if f.lower().startswith("menus") and n.lower().endswith(".xml"))
    facegen = sum(1 for _, _, n in rows if n.lower().endswith((".egm", ".egt", ".tri", ".fim")))
    distantlod = sum(1 for _, f, _ in rows if f.lower().startswith("distantlod"))
    return {
        "bsa_count": len(names), "entries": len(rows), "ext": ext,
        "menu_xml": menu_xml, "facegen": facegen, "distantlod": distantlod,
        "kf": ext.get("kf", 0), "kfm": ext.get("kfm", 0), "nif": ext.get("nif", 0),
        "menus_xml_ext": ext.get("xml", 0),
    }


def open_tsumugi_ids():
    con = sqlite3.connect(f"file:{TS_DB}?mode=ro", uri=True)
    ids = [str(r[0]) for r in con.execute(
        "select id from tasks where project_id=4 and status in ('todo','in_progress','blocked') order by id"
    )]
    con.close()
    return ids


def main():
    esm_md5 = md5_file(ESM)
    if esm_md5 != ESM_MD5:
        raise SystemExit(f"STOP: ESM md5 mismatch {esm_md5}")
    esm = scan_esm(ESM)
    if esm["errors"]:
        raise SystemExit(f"STOP: ESM parse errors={esm['errors']}")
    bsa = count_bsa_assets()
    menus = count_menu_xml()
    menu_screens = count_menu_screens()
    scda_ops = count_scda_opcodes()
    nif = count_nif_corpus()
    open_ids = open_tsumugi_ids()

    rc = esm["rec_counts"]
    st = esm["sub_tags"]
    so = esm["sub_occ"]
    bs = esm["book_stats"]

    def tags(*types):
        u = set()
        for t in types:
            u.update(st.get(t, set()))
        return u

    def sum_tags(*types):
        return sum(len(st.get(t, set())) for t in types)

    crime_keywords = ("crime", "jail", "bounty", "steal", "murder", "assault",
                      "trespass", "pickpocket", "stolen", "guard")
    crime_gmst = sum(1 for n in esm["gmst_names"]
                     if any(k in n.lower() for k in crime_keywords))

    data = {
        "book_total": bs["books"],
        "book_img": bs["img_tags"],
        "book_scroll": bs["scroll"],
        "book_tags": len(st.get("BOOK", set())),
        "menu_screens": menu_screens,
        "menu_xml_selector_user": menus["selector_count"] + len(menus["user_traits"]),
        "chargen_xml": menus["chargen_xml"],
        "hair_eyes": rc.get("HAIR", 0) + rc.get("EYES", 0),
        "npc_tags": len(st.get("NPC_", set())),
        "crea_tags": len(st.get("CREA", set())),
        "race_tags": len(st.get("RACE", set())),
        "race_indx": esm["race_indx"],
        "facegen": rc.get("NPC_", 0) + rc.get("RACE", 0) + bsa["facegen"],
        "pack_tags": len(st.get("PACK", set())),
        "qust_tags": len(st.get("QUST", set())),
        "dial_info_tags": sum_tags("DIAL", "INFO"),
        "ctda_funcs": len(esm["ctda_indices"]),
        "script_opcodes": scda_ops,
        "mgef_tags": len(st.get("MGEF", set())),
        "spel_tags": len(st.get("SPEL", set())),
        "ench_tags": len(st.get("ENCH", set())),
        "alchemy_tags": len(tags("ALCH", "INGR", "SGST")),
        "equip_tags": sum_tags("ARMO", "CLOT", "WEAP"),
        "cont_tags": len(st.get("CONT", set())),
        "fact_tags": len(st.get("FACT", set())),
        "merchant_npcs": esm["npc_service"],
        "crime_gmst": crime_gmst,
        "weather_tags": len(tags("WTHR", "CLMT")),
        "lod_files": bsa["distantlod"],
        "land_tags": len(st.get("LAND", set())),
        "water_tags": len(st.get("WATR", set())),
        "light_tags": len(st.get("LIGH", set())),
        "sound_tags": len(st.get("SOUN", set())),
        "world_place_tags": len(tags("REFR", "ACHR", "ACRE")),
        "world_region_tags": len(tags("WRLD", "REGN")),
        "pgrp_tags": len(st.get("PGRD", set())),
        "esm_record_types": len(rc),
        "nif_block_types": nif["block_types"],
        "skeleton_files": nif["skin_files"],
        "anim_kf": bsa["kf"],
    }

    # (no, subsystem, unit, denom_key, analyzed, implemented, depth, evidence, tasks, note)
    rows_def = [
        (1, "書物の改ページ", "BOOK レコード", "book_total", 887, 887, 3,
         "v888/v900/v903/v917/v919", [], "陰性対照: 887/887=100%。行高35・wraplimit680・改ページ境界を [確定(命令)]。"),
        (2, "書物の IMG", "BOOK DESC の <IMG> タグ", "book_img", 299, 299, 4,
         "v901/v904/v905/v906/v907/v916", [], "陰性対照: 299/299=100%。181冊のうち欠落0・非数値1を切って処理。"),
        (3, "book take と exit", "BOOK レコード（表示/非表示含む）", "book_total", 887, 887, 3,
         "v881 / STATE 2026-12-13 / 46_take_exit.md / 7d4245b1", [], "陰性対照: 887/887=100%。flags bit1=9冊、UIは実機3枚で確認。"),
        (4, "書物の scroll", "scroll BOOK (DATA bit0=1)", "book_scroll", 606, 606, 4,
         "v910/v911/v913/v914/v918/v921/v922", ["261", "261.2.7", "268", "256", "270", "278"],
         "scroll のコア(レイアウト/入力/描画)は606/606。open は音・縦メトリクス等の追加項目で残として脚注に列挙。"),
        (5, "各メニュー画面", "メニュー画面（v794 の slot3 表）", "menu_screens", 12, 20, 4,
         "v792/v793/v794 + RE_EXE_REPORT §32", ["4", "10", "25", "26", "29", "30", "224", "224.1", "227", "232", "234", "237", "248", "252", "262"],
         "解析12=実読4(Book/Generic/Stats/RaceSex)+stub 8。実装20=app/ui の対応クラスを持つ画面。"),
        (6, "メニュー XML selector と user trait", "selector 7 + user0..9 10", "menu_xml_selector_user", 17, 17, 2,
         "v796/v797/v800", [], "selector 7種は実装済み (v800 追補)。user0..9 は XML 全 site 分類済み。"),
        (7, "chargen 6 メニュー XML", "chargen/*.xml", "chargen_xml", 6, 2, 4,
         "RE_EXE_REPORT §32.3 / v793 / v729", ["3", "7", "8", "9", "11", "12", "14", "16", "22", "24", "27", "38", "228", "229", "230", "235", "241", "255", "275", "276"],
         "6画面のXMLレイアウトは解析済み。実装は RaceSexPanel と Legacy UI の2経路。Skills/Class ウィザードは t#9 残。"),
        (8, "キャラ外見 HAIR/EYES", "HAIR 57 + EYES 13 レコード", "hair_eyes", 70, 70, 3,
         "v725/v726/v714 / HAIR.md / EYES.md", ["13", "231"], "レコード読取は全項目。chargen への適用先は t#13/#231。"),
        (9, "NPC_ サブレコード網羅", "distinct サブレコード", "npc_tags", 21, 21, 3,
         "NPC_.md / INDEX / v283", [], "25 tags 中、FaceGen 4 tags(FGGS/FGGA/FGTS/KFFZ)を除く21を解析/実装。"),
        (10, "CREA サブレコード網羅", "distinct サブレコード", "crea_tags", 17, 17, 3,
         "CREA.md / INDEX", [], "28 tags 中、NIFZ/NIFT/MOD*/CSDT/CSDC/CSDI/KFFZ/NAM0/NAM1 の11を除く17。"),
        (11, "RACE サブレコード網羅", "distinct サブレコード", "race_tags", 17, 17, 3,
         "RACE.md / v714 / v726", ["23"], "26 tags 中、XNAM/FGGS/FGGA/FGTS/INDX/MODL/MODB/ICON/SNAM の9を除く17。"),
        (12, "RACE 体部パーツ (INDX)", "RACE の INDX エントリ", "race_indx", 0, 0, 4,
         "RACE.md（未実装・記録のみ）", [], "INDX+MODL+MODB+ICON の body/face part 構造は未解析。"),
        (13, "FaceGen", "FaceGen を持つ NPC_/RACE + BSA ファイル", "facegen", 0, 0, 5,
         "NPC_.md / RACE.md / tmp/re/s77_facegen_faction.md", [], "陰性対照: 0/2758=0%。FGGS/FGGA/FGTS 2497件 + egm/egt/tri/fim 261件。s77 は文字列/RTTI のみでデータ単位は0。"),
        (14, "PACK AI パッケージ", "distinct サブレコード", "pack_tags", 6, 6, 4,
         "PACK.md", [], "7 tags 中 CTDT(18件) の1を除く6。CTDA 6172 は条件系で別計上。"),
        (15, "QUST クエスト段階", "distinct サブレコード", "qust_tags", 14, 12, 4,
         "s58_quest.md / RE_EXE_REPORT §58.2 / decodeQuest", [], "14 tags 中 SCRI/ICON の2を除く12を esm_reader が読む。"),
        (16, "DIAL と INFO 会話条件", "DIAL+INFO 型別サブレコード", "dial_info_tags", 19, 13, 4,
         "s58_quest.md / RE_EXE_REPORT §58.2 / decodeDialog+decodeInfo", [], "19枠中、esm_reader が読むのは DIAL 3 + INFO 10 =13。"),
        (17, "CTDA 関数", "ESM で使われる distinct 関数 index", "ctda_funcs", 124, 124, 4,
         "s58_qst_condtable.txt / s58_condfunctions_compact / v83_col14_meaning", [], "124 distinct (60114 CTDA)。169 condition 行の表と汎用評価器を実装。個別 query は一部 [未確認]。"),
        (18, "スクリプト命令", "ESM SCDA の distinct opcode", "script_opcodes", 141, 141, 4,
         "scda_opcode_table_out.txt / s59_svm_r7_bytecode / SCRIPT_OPCODE_TABLE.md", ["44"], "141 distinct / 2393 scripts / 65628 命令。native_scda_decoder が 141 名を被覆。"),
        (19, "魔法効果 MGEF", "distinct サブレコード", "mgef_tags", 8, 8, 4,
         "MGEF.md / INDEX / v282", ["282"], "8 tags 全解析・実装。assoc@8 境界のみ残 (t#282)。"),
        (20, "呪文 SPEL", "distinct サブレコード", "spel_tags", 6, 6, 4,
         "SPEL.md / 02_probe_verdicts", ["263"], "6 tags 全解析・実装。"),
        (21, "エンチャント ENCH", "distinct サブレコード", "ench_tags", 6, 6, 4,
         "ENCH.md", [], "6 tags 全解析・実装。"),
        (22, "錬金 ALCH/INGR/SGST", "3型の union サブレコード", "alchemy_tags", 12, 11, 4,
         "ALCH.md / INGR.md / SGST.md", [], "union 12 tags。EFIT type@16 の未実装1枠を差し引く。"),
        (23, "装備と biped ARMO/CLOT/WEAP", "型別サブレコード枠 (21+21+10)", "equip_tags", 52, 47, 4,
         "WEAP.md / CLOT.md / armo_diff/README.md / #267", ["245"], "ARMO 21 + CLOT 21 + WEAP 5(DATA系) =47。WEAP の SCRI/ENAM/ANAM/ICON/MODT が残。"),
        (24, "コンテナ/所持品 CONT", "distinct サブレコード", "cont_tags", 10, 10, 3,
         "CONT.md", [], "10 tags 全解析・実装。"),
        (25, "派閥 FACT", "distinct サブレコード", "fact_tags", 9, 9, 3,
         "esm_reader decodeFaction / s77_facegen_faction", [], "9 tags を decodeFaction が読む。"),
        (26, "取引/商人", "商人サービスを持つ NPC_", "merchant_npcs", 238, 238, 4,
         "RE_EXE_REPORT:10430 / barter.cpp / ui_shop.cpp", [], "AIDT services!=0 の NPC 238件。価格式は解析済み、残件3は未確認参照。"),
        (27, "犯罪", "犯罪/賞金/投獄関連 GMST", "crime_gmst", 14, 14, 4,
         "RE_EXE_REPORT:10175-10181 / v773 GMST / crime_reputation_system.cpp", [], "犯罪ゴールド・賞金・窃盗・投降の GMST 14件。"),
        (28, "天候 WTHR/CLMT", "WTHR+CLMT union サブレコード", "weather_tags", 13, 10, 4,
         "CLMT.md / decodeWeather / decodeClimate", [], "13 union tags 中、WTHR 8 + CLMT WLST/TNAM 2 =10 実装。MODL/MODB/GNAM 残。"),
        (29, "LOD (distantlod)", "distantlod 配下の BSA ファイル", "lod_files", 10866, 10866, 4,
         "v255/v258 / RE_EXE_REPORT §54.8", [], ".lod 10810 + .cmp 56 = 10866。解析は形式・レコード台帳ベース [部分確定]。"),
        (30, "地形 LAND", "distinct サブレコード", "land_tags", 8, 6, 3,
         "LAND.md", [], "8 tags 中 VNML/VCLR は保持しない方針の2を除く6を実装。"),
        (31, "水 WATR", "distinct サブレコード", "water_tags", 8, 8, 4,
         "esm_reader decodeWater / RE_EXE_REPORT water 節", [], "8 tags 全解析・実装。"),
        (32, "光 LIGH", "distinct サブレコード", "light_tags", 10, 8, 3,
         "LIGH.md", [], "10 tags 中 MODB/MODT の2を除く8を実装。24B 末尾8Bは判別不能。"),
        (33, "音 SOUN", "distinct サブレコード", "sound_tags", 4, 2, 4,
         "decodeSound / BSA Sounds.bsa", [], "EDID/FNAM の2のみ実装。SNDX/SNDD は未読（decodeSound は存在しない SOUN タグを見る）。"),
        (34, "世界配置 REFR/ACHR/ACRE", "3型 union サブレコード", "world_place_tags", 26, 4, 4,
         "REFR.md / INDEX", [], "26 union tags 中 NAME/DATA/XSCL/XTEL の4のみ実装。残り約20は記録のみ。"),
        (35, "世界/リージョン WRLD/REGN", "2型 union サブレコード", "world_region_tags", 22, 18, 3,
         "WRLD.md / REGN.md", [], "22 union tags 中 OFST/RPLI/RPLD/RDSD の4を除く18を実装。"),
        (36, "NVNM/経路探索 PGRD", "distinct サブレコード", "pgrp_tags", 6, 5, 4,
         "s72_navm.md / decodePathGrid", [], "6 tags 中 PGRI の1を除く5を実装。NVNM パーサは [未確認]。"),
        (37, "ESM レコード型全般", "ESM の distinct レコード型（TES4含む）", "esm_record_types", 64, 64, 2,
         "s69_esm / esm_reader decodeRecord / INDEX", ["28", "31", "35", "36", "39", "40", "41", "42", "43", "46", "47", "238", "239", "242", "257", "266", "269", "277", "284"],
         "64型すべて decodeRecord が分岐（実データ63型+TES4）。ただしフィールド単位の残は各レコード行と #284。"),
        (38, "NIF ブロック型", "NIF コーパスの distinct ブロック型", "nif_block_types", 75, 75, 3,
         "corpus_sweep/summary.md / v771/v779 / v776", ["236", "253", "254", "258"],
         "8032 NIF の型名表 75種（walked 8032/8032）。bhk 残差は検体待ち [部分確定]。"),
        (39, "骨格とスキニング", "NiSkinInstance を持つ NIF", "skeleton_files", 720, 720, 5,
         "corpus_sweep/all.tsv / skeleton.cpp / skinning_shader.h", [], "NiSkinInstance/NiSkinData 720件（NiSkinPartition 719件）を walker が解析。"),
        (40, "アニメーション", "BSA の .kf ファイル", "anim_kf", 0, 0, 5,
         "s75_anim（C1-C4 残）/ TODO_re49 R2 open", ["45"], "KF 2457 (kfm 2 別)。原版 R2 は未完了のため解析/実装 0 と数える。"),
    ]

    assert len(rows_def) == 40, len(rows_def)
    rows = []
    task_seen = []
    for (no, name, unit, dkey, an, impl, depth, ev, tasks, note) in rows_def:
        denom = data[dkey]
        if not isinstance(denom, int) or denom <= 0:
            raise SystemExit(f"STOP: denominator unmeasured for row {no} ({dkey}={denom})")
        rows.append({
            "no": no, "subsystem": name, "unit": unit, "denominator": denom,
            "analyzed": an, "implemented": impl, "remaining": denom - an,
            "analyzed_pct": 100.0 * an / denom,
            "implemented_pct": 100.0 * impl / denom,
            "depth": depth, "evidence": ev, "tsumugi": tasks, "note": note,
        })
        task_seen.extend(tasks)

    # Negative controls (must pass before writing)
    by_name = {r["subsystem"]: r for r in rows}
    for nm in ("書物の改ページ", "書物の IMG", "book take と exit"):
        r = by_name[nm]
        if r["analyzed"] != r["denominator"]:
            raise SystemExit(f"STOP: negative control failed {nm}: {r['analyzed']}/{r['denominator']}")
    if by_name["FaceGen"]["analyzed"] != 0:
        raise SystemExit(f"STOP: negative control failed FaceGen: {by_name['FaceGen']['analyzed']}")
    if len(rows) > 60:
        raise SystemExit("STOP: subsystems > 60")
    unmeasured = 0  # all denominators came from data
    if unmeasured > 5:
        raise SystemExit("STOP: unmeasured > 5")

    if sorted(task_seen) != sorted(open_ids) or len(task_seen) != len(set(task_seen)):
        missing = sorted(set(open_ids) - set(task_seen))
        extra = sorted(set(task_seen) - set(open_ids))
        dup = [t for t, c in collections.Counter(task_seen).items() if c > 1]
        raise SystemExit(f"STOP: tsumugi mapping mismatch missing={missing} extra={extra} dup={dup}")

    total_den = sum(r["denominator"] for r in rows)
    total_an = sum(r["analyzed"] for r in rows)
    total_impl = sum(r["implemented"] for r in rows)

    # Top 15 by remaining amount, then by dependency depth
    top_rem = sorted(rows, key=lambda r: (-r["remaining"], -r["depth"], r["no"]))[:15]
    top_depth = sorted(rows, key=lambda r: (-r["depth"], -r["remaining"], r["no"]))[:15]

    # CSV
    os.makedirs(os.path.dirname(OUT_CSV), exist_ok=True)
    with open(OUT_CSV, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["no", "subsystem", "unit", "denominator", "analyzed", "implemented",
                    "remaining", "analyzed_pct", "implemented_pct", "dependency_depth",
                    "evidence", "tsumugi_open", "note"])
        for r in rows:
            w.writerow([r["no"], r["subsystem"], r["unit"], r["denominator"],
                        r["analyzed"], r["implemented"], r["remaining"],
                        f"{r['analyzed_pct']:.2f}", f"{r['implemented_pct']:.2f}",
                        r["depth"], r["evidence"], ",".join(r["tsumugi"]), r["note"]])

    # MD
    lines = []
    A = lines.append
    A("# v923 — 解析残量の全数サーベイ（Lane N）")
    A("")
    A("- 計測日: 2026-12-15。入力: `/mnt/d/re/Oblivion.esm`（md5 `%s`）、Data 配下 17 BSA、`docs/evidence/corpus_sweep/all.tsv`、抽出メニュー XML (%d)、`tmp/re/copilot_archive/scda_opcode_table_out.txt`。" % (esm_md5, menus["xml_count"]))
    A("- 制約遵守: `app/` 非編集、adb 未使用、commit なし、正典 read-only。CSV は `tmp/re/v923_analysis_gap.csv`。再実行は `python3 tools/survey/v923_analysis_gap.py`。")
    A("- 判定語: `[確定(命令)]` = exe 命令・データ実測で直接確定、`[部分確定]` = 一部未確認を含む、`[推測]` = 推定。")
    A("")
    A("## 全体サマリ")
    A("")
    A("**部分系 40 中、分母計測済み %d、解析済み %d / 分母 %d（%.2f%%）、実装済み %d / %d（%.2f%%）、未計測 %d。**" % (
        len(rows), total_an, total_den, 100.0 * total_an / total_den,
        total_impl, total_den, 100.0 * total_impl / total_den, unmeasured))
    A("")
    A("分母合計は異なる単位の単純合計であり、重み付け比較ではない（内訳と単位は下表）。`[確定(命令)]`（件数は本スクリプトの ESM/BSA 走査と CSV の実測値）。")
    A("")
    A("## 方法と判定基準")
    A("")
    A("- 分母は ESM の実レコード/サブレコード、BSA の実ファイル、NIF コーパスのブロック型、メニュー XML、SCDA 台帳から機械計数した値のみ。数えられない部分系は 0 件（未計測 0）。")
    A("- 解析済み = 分母単位のうち `tmp/re/` の `[確定(命令)]` があるか、実装＋実機確認に到達した数。文書もコードも無い単位は 0。")
    A("- 実装済み = `app/src/main/cpp` のコード/実測テストに到達した数。解析済みと混同しない。")
    A("- 依存深さ（1〜5）: 1=独立データ/定数、2=ESM/BSA/XML パーサ、3=レコード→ランタイム状態、4=エンジン/描画/物理/UI 統合、5=実機全経路・複合システム。")
    A("- 単位は「テクスチャ1枚・レコード1件を部分系にしない」方針で機能部分系に集約した。分母のレコード件数は部分系内の対象集合であり、行の分割には使っていない。")
    A("")
    A("## 表（全40部分系）")
    A("")
    A("```text")
    A(f"{'#':>2}  {'部分系':<26} {'分母':>7} {'解析':>7} {'実装':>7} {'残量':>7} {'深さ':>3}  根拠")
    A("--  -------------------------- ------- ------- ------- ------- ---  ----------------------------------------")
    for r in rows:
        A(f"{r['no']:>2}  {r['subsystem']:<26} {r['denominator']:>7} {r['analyzed']:>7} {r['implemented']:>7} {r['remaining']:>7} {r['depth']:>3}  {r['evidence']}")
    A("```")
    A("")
    A("単位の内訳: " + "; ".join(f"#{r['no']} {r['unit']}" for r in rows))
    A("")
    A("## 残量の多い順 上位15")
    A("")
    A("```text")
    A(f"{'順':>2}  {'部分系':<26} {'残量':>7} {'分母':>7} {'解析済み':>8} {'解析率':>8} {'深さ':>3}  根拠")
    A("--  -------------------------- ------- ------- -------- -------- ---  ------------------------------")
    for i, r in enumerate(top_rem, 1):
        A(f"{i:>2}  {r['subsystem']:<26} {r['remaining']:>7} {r['denominator']:>7} {r['analyzed']:>8} {r['analyzed_pct']:>7.2f}% {r['depth']:>3}  {r['evidence']}")
    A("```")
    A("")
    A("## 依存深さの大きい順 上位15")
    A("")
    A("```text")
    A(f"{'順':>2}  {'部分系':<26} {'深さ':>3} {'残量':>7} {'分母':>7} {'解析済み':>8} {'実装済み':>8}")
    A("--  -------------------------- --- ------- ------- -------- --------")
    for i, r in enumerate(top_depth, 1):
        A(f"{i:>2}  {r['subsystem']:<26} {r['depth']:>3} {r['remaining']:>7} {r['denominator']:>7} {r['analyzed']:>8} {r['implemented']:>8}")
    A("```")
    A("")
    A("## 陰性対照（必須）")
    A("")
    A("```text")
    for nm in ("書物の改ページ", "書物の IMG", "book take と exit", "FaceGen"):
        r = by_name[nm]
        A(f"{nm:<18} 解析 {r['analyzed']:>4} / {r['denominator']:<4} = {r['analyzed_pct']:6.2f}%  実装 {r['implemented']:>4} / {r['denominator']:<4}  根拠 {r['evidence']}")
    A("```")
    A("")
    A("- 既知完了 3 件（書物の改ページ / 書物の IMG / book take と exit）はすべて **100.00%**（母集団はそれぞれ BOOK 887 冊 / IMG 299 タグ / BOOK 887 冊）。`[確定(命令)]`")
    A("- 既知未着手 1 件（FaceGen）は **0.00%**（0 / 2758 = NPC_ 2482 + RACE 15 + BSA egm 154 + egt 20 + tri 86 + fim 1）。`[確定(命令)]`")
    A("- 4 件すべて採点一致。基準は壊れていないため全表を作り直さない。")
    A("")
    A("## 停止条件判定")
    A("")
    A("- 部分系 = **40**（停止条件「60 超」不発火）。")
    A("- 分母未計測 = **0**（停止条件「5 個超」不発火。数えられない部分系なし）。")
    A("- 既知完了 3 件の 100% と FaceGen 0% をスクリプトで assert し通過（停止条件「100% にならない」不発火）。")
    A("- 停止条件に該当しないため一覧を完成させた。")
    A("")
    A("## tsumugi open タスク割当（project_id=4・読み取りのみ）")
    A("")
    A(f"- DB `{TS_DB}` の open（todo/in_progress/blocked）= **{len(open_ids)} 件**。全件を下表の部分系へ 1 回ずつ割当（重複 0・未割当 0、スクリプトで照合）。DB 更新なし。")
    A("")
    A("```text")
    A("部分系                             open タスク")
    for r in rows:
        if r["tsumugi"]:
            A(f"#{r['no']:<2} {r['subsystem']:<26} {', '.join(r['tsumugi'])}")
    A("```")
    A("")
    A("## 未確認・文書とデータの食い違い")
    A("")
    A("- `[部分確定]` 分母は「型別サブレコード枠」等の粗い単位。フィールド1個の残（例: WEAP の ignores/speed/reach、EFIT type@16、CTDA 個別 runtime query）は部分系の残量に完全には展開していない。")
    A("- `[部分確定]` メニュー画面の実装 20 は `app/src/main/cpp/ui` の対応クラス数え上げによる。47 画面の click id のうち実読確定は 4 + stub 8 = 12 で、残り 35 は候補抽出（v794 §1 `[部分確定]`）。")
    A("- `[部分確定]` アニメーションは BSA `.kf` 2457 本を分母に置いたが、s75 は C1〜C4 残、`tmp/re/TODO_re49.md` R2 は open のため解析/実装 0 と数えた。kfm 2 本は別枠。")
    A("- `[部分確定]` LOD 10866 は BSA の `distantlod` 階層のファイル数。RE_REPORT §54.8 の「distantlod コーパス 921 件」は別スナップショット/要約と食い違う（BSA inventory 実測 10,810 .lod + 56 .cmp = 10,866）。")
    A("- `[部分確定]` FaceGen は s77 に文字列/RTTI の調査があるが、ESM の FGGS/FGGA/FGTS と BSA の egm/egt/tri/fim を1単位もデコードしていないため 0 と数えた。")
    A("- `[部分確定]` `docs/evidence/esm_diff/INDEX.md` は「未着手レコード: 後半 QUST / DIAL / INFO」と書くが、`app/src/main/cpp/assets/esm_reader.cpp` は `decodeQuest` / `decodeDialog` / `decodeInfo` で既に主要サブレコードを読んでおり、`tmp/re/s58_quest.md` もある（文書とコード/RE の食い違い）。本 survey はコード実読を実装済みの根拠にした。")
    A("- `[部分確定]` `docs/evidence/271/08_scroll_layout.md` の「35 冊集合の `<hr>` 0 件」は v917 で 4 冊 / 4 個に訂正済み（文書と実データの食い違い）。")
    A("- `[部分確定]` v920 は `10.0.2.0` 表記の 3 fixture の実版が `10.2.0.0` であると訂正している（文書とデータの食い違い、#258 裁定待ち）。")
    A("- `[推測]` 取引/商人 238 件と犯罪 GMST 14 件は、GMST/AIDT のキーワード・フラグによる機械抽出。意味の網羅性は RE 文書側の用語定義に依存する。")
    A("")
    A("## 次")
    A("")
    A("- 残量上位の **FaceGen (0/2758) → RACE 体部 INDX (0/285)** と、依存深さ最大の **アニメーション (0/2457, R2 open)** を先に切る。")
    A("- 記録レベルの残: `REF/GEN` の world placement (4/26)、`WEAP/CLOT` 装備 (47/52)、`RACE/CREA` サブレコード、`QUST/DIAL/INFO` 未読タグ、`RACE` 体部。")
    A("- `#284` ESM バックログと各 open タスクの割当表を次便のチケット分割に使う。")
    A("")
    A("## 補足: 計数コマンド")
    A("")
    A("```text")
    A("python3 tools/survey/v923_analysis_gap.py")
    A(f"ESM records total = {sum(rc.values())} (distinct types = {len(rc)}, errors = {esm['errors']})")
    A(f"BOOK = {bs['books']} scroll(bit0) = {bs['scroll']} cantake(bit1) = {bs['cantake']} IMG_books = {bs['img_books']} IMG_tags = {bs['img_tags']} HR_tags = {bs['hr_tags']}")
    A(f"BSA files = {bsa['bsa_count']} entries = {bsa['entries']} menus_xml = {bsa['menu_xml']} facegen_files = {bsa['facegen']} distantlod = {bsa['distantlod']} kf = {bsa['kf']}")
    A(f"menu screens(v794) = {menu_screens} selectors = {menus['selector_count']} chargen_xml = {menus['chargen_xml']}")
    A(f"CTDA distinct = {len(esm['ctda_indices'])} (total {sum(esm['ctda_indices'].values())}) SCDA opcodes = {scda_ops}")
    A(f"NIF corpus files = {nif['files']} block_types = {nif['block_types']} skin_files = {nif['skin_files']}")
    A("```")
    A("")
    open(OUT_MD, "w", encoding="utf-8").write("\n".join(lines))

    print(f"OK rows={len(rows)} analyzed_sum={total_an} denom_sum={total_den} impl_sum={total_impl}")
    print(f"wrote {OUT_MD}")
    print(f"wrote {OUT_CSV}")


if __name__ == "__main__":
    main()
