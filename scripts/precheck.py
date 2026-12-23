#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""precheck.py — コミット前検査（テキスト 3 種＋構造 3 種）。

背景: 旧 precheck は %TEMP% に置かれ 2026-11-22 の掃除で消失した。本ファイルを
追跡下（scripts/）に置き直した。以後は手動 3 検査をやめ、本スクリプトを使う。

検査:
  1. CN    : 簡体字専用字（日本語では使わない）の混入
  2. FFFD  : U+FFFD（置換文字＝文字化け）
  3. dotAV : ドット直後の "AV"（.avd/.avi/。AV8 等の英数字サフィックスは除外）
  4. 中間ファイル: .bak / .orig / .rej / *~（追跡下と未追跡の両方）
  5. versionCode: 変更された build.gradle で単調増加（比較相手は常に HEAD）
  6. レーン    : Panel 所有ファイルと共用 renderer.cpp の変更を WARN（--strict で FAIL）
  7. front-matter: tmp/re/v*.md と旧 x 系列 (xNNN_*) の先頭に閉集合キーの
     front-matter があるか（欠落・id/ファイル名不一致・未知キー・重複 id・
     kind/status 値・claims target。target: - は backfill 用プレースホルダとして有効）。
     陰性対照は scripts/test_precheck_frontmatter.py。
  8. A 系 TSV: tmp/re/*.md の変更時に gen_data_tsv.py --check で
     docs/data/corpus_index.tsv・evidence.tsv などの再生成漏れを検出する。

使い方:
  python scripts/precheck.py                 # 変更ファイルの「追加行」＋構造検査（コミット対象）
  python scripts/precheck.py FILE [FILE...]  # 指定ファイルを全文検査（テキストのみ）
  python scripts/precheck.py --all           # git 追跡下の全文書を検査（baseline 比較）
  python scripts/precheck.py --strict        # レーン WARN を FAIL に昇格
  python scripts/precheck.py --audit         # CN_CHARS ∩ 常用漢字（誤検出候補）を一覧

終了コード: 0 = OK（WARN 含む）/ 2 = FAIL（テキスト検出・構造検査・
--all の baseline 増加）。失敗の種類は 2 に統一し、出力の FAIL: / WARN: で区別する。
"""
import fnmatch
import glob
import os
import re
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# 簡体字専用字（日本語では使わない字のみ）。拡張はこの集合へ追加する。
# 「所以」等の日本語複合語・「使用/可能/点」等の日本語語彙は誤検出のため除外済み。
# 注意: 日本語漢字（降/都/防/述/除/追/学/系/件/片/査/声/宝/没 等）は入れない。
# 据（U+636E）は常用漢字（据える/据え置き）のため 2026-11-26 に除外した（--audit で検出）。
CN_CHARS = set(
    "这么话见对说们过还进运动认问题张应该简单电脑网络软关图错误检测试让给别"
    "东乐书买卖车马鸟鱼龙岁处备变头实审导层师带帮广庆义议记讨训论设访证评识诉"
    "词译语请读谁课调谈谢贝负财责贤败货质购贯贴贵贷费贸资赋赏赔赞赠红绿蓝黑边"
    "达远连"
)

FFFD = "\ufffd"

# 行単位の CN 許可マーカー。行内にこの文字列を含む行は CN 判定をスキップする。
# 付ける条件は 1 つだけ: その行を読めば理由が分かるときだけ
# （例: 過去の文字化け修正ログが簡体字を例として引用している行）。理由が読めない
# 行に付けると、次に本物の混入が来ても素通りする。
CN_ALLOW = "precheck: allow-cn"
# dotAV: MSVC RTTI 名の "?" 落ち検出。`.?AV<Name>@@` は許可し、`?` が落ちた `.AV<Name>`（直後が大文字）を FAIL。
# （2026-11-23 実測: `.?AV...`=1473 件 / `.AV<大文字>...`=少数。`.AV<name>`・`.AV_STAMINA`・裸の `.AV` は誤検出のため除外）
DOTAV = re.compile(r"(?<!\?)\.AV[A-Z]")

# 検査 4: 中間ファイル。追跡下は ls-files、未追跡/staged は status --porcelain で見る
# （片方だけだと経路が丸ごと抜ける）。
INTERMEDIATE_PATTERNS = ("*.bak", "*.orig", "*.rej", "*~")

# 検査 4 の既知 baseline。追跡下 .bak 5 本は 2026-11-26 に削除した（履歴には
# 残る）ため、現在は空。新規の中間ファイルはすべて FAIL にする。
INTERMEDIATE_BASELINE = set()

# 検査 6: Panel レーン所有ファイル（判定はファイル名だけで機械的に導ける形にする）。
PANEL_PREFIXES = ("race_sex_panel", "ui_toggle", "chargen_commit")

TEXT_EXT = {
    ".md", ".txt", ".py", ".c", ".h", ".cpp", ".hpp", ".rs", ".json", ".xml",
    ".yml", ".yaml", ".toml", ".ps1", ".sh", ".bat", ".cmd", ".kt", ".java",
    ".gradle", ".cfg", ".ini", ".csv",
}

# --all の既知ヒット数 baseline（回帰防止）。2026-11-26 実測:
#   CN=163 / FFFD=3 / dotAV=0 = 166。据（U+636E）を CN_CHARS から外した効果が
#   -51（旧 228 から。据 は tmp/re の RE 裁定文書に多用されていた）。
# --all はこの数を超えたときのみ FAIL する（既存分は許容・増加を検出）。
ALL_BASELINE = 166

# 常用漢字 2136 字（scripts/data/joyo_kanji.txt）。CN_CHARS は「日本語では使わない
# 字」だけを持つべきなので、--audit で交差（＝誤検出候補）を一覧にする。手書き
# リストの根本対策: 除外判断のたびに --audit を 1 回回す。
JOYO_PATH = os.path.join(REPO, "scripts", "data", "joyo_kanji.txt")


def load_joyo():
    try:
        with open(JOYO_PATH, encoding="utf-8") as f:
            return set(f.read().split())
    except OSError:
        return set()


def is_text(path):
    return os.path.splitext(path)[1].lower() in TEXT_EXT


def git_out(args):
    try:
        return subprocess.run(
            ["git"] + args, cwd=REPO, capture_output=True, text=True,
            encoding="utf-8", errors="replace",
        ).stdout
    except Exception:
        return ""


def changed_files():
    files = []
    for line in git_out(["-c", "core.quotepath=false", "status", "--porcelain"]).splitlines():
        if len(line) < 4:
            continue
        path = line[3:].strip()
        if " -> " in path:  # リネームは新側だけを見る
            path = path.split(" -> ", 1)[1].strip()
        if path.endswith("/") or ".bak-" in path or path.endswith(".bak"):
            continue
        files.append(path)
    return files


def intermediate_files():
    """検査 4: .bak/.orig/.rej/*~ の残存（追跡下＋未追跡/staged の両方）。

    git ls-files は index を、git status --porcelain は作業ツリーの状態を返す。
    削除（D）は「残っていない」ので除外し、最後に実在するものだけを対象にする。
    """
    found = []
    for p in git_out(["ls-files", "--"] + list(INTERMEDIATE_PATTERNS)).splitlines():
        p = p.strip()
        if p and p not in found:
            found.append(p)
    for line in git_out(["-c", "core.quotepath=false", "status", "--porcelain"]).splitlines():
        if len(line) < 4 or "D" in line[:2]:  # 削除は残存ではない
            continue
        p = line[3:].strip()
        if " -> " in p:
            p = p.split(" -> ", 1)[1].strip()
        if not any(fnmatch.fnmatch(p, pat) for pat in INTERMEDIATE_PATTERNS):
            continue
        if p and p not in found:
            found.append(p)
    return [p for p in found
            if p not in INTERMEDIATE_BASELINE
            and os.path.exists(os.path.join(REPO, p))]


def version_code_failures():
    """検査 5: 変更された build.gradle の versionCode が HEAD より増えているか。"""
    fails = []
    for rel in git_out(["ls-files", "--", "*build.gradle*"]).splitlines():
        rel = rel.strip()
        base = os.path.basename(rel)
        if not (base == "build.gradle" or base.startswith("build.gradle.")):
            continue
        # 未変更なら比較しない（HEAD と同値でも単調増加違反ではない）。
        if not git_out(["diff", "--name-only", "HEAD", "--", rel]).strip():
            continue
        head = git_out(["show", "HEAD:" + rel])
        if not head:
            continue  # 新規ファイル
        try:
            with open(os.path.join(REPO, rel), encoding="utf-8", errors="replace") as f:
                cur_text = f.read()
        except OSError:
            continue
        hm = re.search(r"versionCode\s+(\d+)", head)
        cm = re.search(r"versionCode\s+(\d+)", cur_text)
        if not hm or not cm:
            continue
        head_code, cur_code = int(hm.group(1)), int(cm.group(1))
        if cur_code <= head_code:
            fails.append(
                "versionCode が増えていません: %s (HEAD=%d, 現在=%d)"
                % (rel, head_code, cur_code))
    return fails


def lane_warnings():
    """検査 6: Panel 所有ファイルと共用 renderer.cpp の変更を WARN（--strict で FAIL）。"""
    warns = []
    files = changed_files()
    panel = [f for f in files
             if any(os.path.basename(f).startswith(p) for p in PANEL_PREFIXES)]
    if panel:
        warns.append("Panel レーン所有: %s — 合意済みか確認" % ", ".join(panel))
    if any(f.replace("\\", "/").endswith("engine/renderer.cpp") for f in files):
        warns.append("共用ファイル: renderer.cpp — 触った関数をコミット本文に書いたか確認")
    return warns


# 検査 7: corpus front-matter v2（裁定 4 で v2 キーを追加）。キーは閉集合、id は一意。
FM_KEYS = (
    "id", "title", "claim", "status", "kind", "targets", "evidence",
    "part", "alias_of", "id_prev", "created",
    "claims", "children", "parent", "split", "superseded_by",
)
FM_REQUIRED = {
    "id", "title", "claim", "status", "kind", "targets", "evidence", "created",
}
FM_KINDS = {"確定", "部分確定", "推測", "裁定", "記録", "legacy", "hub"}
FM_STATUS = {"confirmed", "hypothesis", "refuted"}
FM_SPLIT = {"none", "done"}
FM_ID_RE = re.compile(r"^(?:v\d+[a-c]?|x\d{3})$")


def frontmatter_corpus_files():
    """検査 7 の対象: tmp/re/v*.md と旧 v 系列から改名した xNNN_*。"""
    found = []
    for pat in ("v*.md", "x[0-9][0-9][0-9]_*.md"):
        for p in glob.glob(os.path.join(REPO, "tmp", "re", pat)):
            found.append(p)
    return sorted(set(found))


def parse_frontmatter_file(path):
    """1 ファイルを解析し (fails, meta) を返す。"""
    fails = []
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            lines = f.read().splitlines()
    except OSError:
        return [(1, "front-matter を読めません")], None
    if not lines or not lines[0].startswith("id: "):
        return [(1, "front-matter 欠落（先頭が id: でない）")], None
    header = []
    for i, line in enumerate(lines, 1):
        if not line.strip():
            break
        header.append((i, line))
    kv = {}
    claims = []
    claims_open = False
    claims_block_empty = False
    for ln, line in header:
        if line.startswith("  - "):
            if not claims_open:
                fails.append((ln, "front-matter 形式不正（claims 外のインデント）"))
                continue
            m = re.match(r"^  - \{(.*)\}(?:\s+#.*)?$", line)
            if not m:
                fails.append((ln, "claims 要素形式不正: %r" % line[:50]))
                continue
            inner = m.group(1)
            tm = re.search(r"(?:^|,\s*)target:\s*([^,}]*)", inner)
            target = tm.group(1).strip().strip("\"'") if tm else ""
            # target: - は v1000 backfill のプレースホルダとして有効（空文字・欠落は FAIL）
            if target != "-" and not target:
                fails.append((ln, "claims 要素に target 欠落"))
            sm = re.search(r"(?:^|,\s*)status:\s*([^,}]*)", inner)
            cst = sm.group(1).strip().strip("\"'") if sm else ""
            if cst and cst not in FM_STATUS:
                fails.append((ln, "claims status が 3 値以外: %s" % cst))
            if not re.search(r"(?:^|,\s*)text:\s*", inner):
                fails.append((ln, "claims 要素に text 欠落"))
            if target:
                claims.append(target)
            continue
        if line.startswith("値表:"):
            claims_open = False
            if "値表" in kv:
                fails.append((ln, "キー重複: 値表"))
            kv["値表"] = line.split(":", 1)[1].strip()
            continue
        if line.startswith(" ") or line.startswith("\t"):
            fails.append((ln, "front-matter 形式不正: %r" % line[:40]))
            continue
        claims_open = False
        m = re.match(r"^([a-z_]+):\s?(.*)$", line)
        if not m:
            fails.append((ln, "front-matter 形式不正: %r" % line[:40]))
            continue
        k, v = m.group(1), m.group(2).strip()
        if k not in FM_KEYS:
            fails.append((ln, "未知キー: %s" % k))
        if k in kv:
            fails.append((ln, "キー重複: %s" % k))
        kv[k] = v
        if k == "claims":
            if v == "[]":
                claims_block_empty = True
            elif v == "":
                claims_open = True
            else:
                fails.append((ln, "claims は YAML リストのみ（[] またはブロック）"))
    if claims_open and not claims and not claims_block_empty:
        fails.append((1, "claims 要素が空（要素なし）"))
    missing = sorted(FM_REQUIRED - set(kv))
    if missing:
        fails.append((1, "必須キー欠落: %s" % ", ".join(missing)))
    idv = kv.get("id", "")
    if idv and not FM_ID_RE.match(idv):
        fails.append((1, "id 形式不正: %s" % idv))
    base = os.path.basename(path)
    if idv and base != idv + ".md" and not base.startswith(idv + "_"):
        fails.append((1, "id とファイル名が不一致: id=%s file=%s" % (idv, base)))
    kind = kv.get("kind", "")
    if kind and kind not in FM_KINDS:
        fails.append((1, "kind が既知 7 値以外: %s" % kind))
    if idv.startswith("x") and kind and kind != "legacy":
        fails.append((1, "x 系列の kind は legacy が必要: %s" % kind))
    status = kv.get("status", "")
    if status and status not in FM_STATUS:
        fails.append((1, "status が 3 値以外: %s" % status))
    split = kv.get("split", "")
    if split and split not in FM_SPLIT:
        fails.append((1, "split が none|done 以外: %s" % split))
    children = []
    if kv.get("children"):
        raw = kv["children"].strip()
        if not (raw.startswith("[") and raw.endswith("]")):
            fails.append((1, "children 形式不正: %s" % raw[:40]))
        else:
            children = [x.strip().strip("\"'") for x in raw[1:-1].split(",") if x.strip()]
    meta = {
        "id": idv, "kind": kind, "split": split, "children": children,
        "parent": kv.get("parent", "").strip().strip("\"'"),
        "claims": claims, "value_table": kv.get("値表"), "rel": path,
    }
    return fails, meta


def check_frontmatter_file(path):
    """1 ファイルの front-matter 検査（後方互換ラッパ）。"""
    fails, _ = parse_frontmatter_file(path)
    return fails


DATA_DIR = os.path.join(REPO, "docs", "data")
VALUE_TABLE_NAME_RE = re.compile(r"^[a-z0-9_]+\.tsv$")
A_SYSTEM_NAMES = {
    "corpus_index.tsv", "claims.tsv", "targets.tsv",
    "evidence.tsv", "ids_ledger.tsv", "open_questions.tsv",
}


def _value_table_failures(rel, meta, expected_span, data_dir):
    """検査 8: 値表: 行（claims 範囲 / hub・0 件 / 値表参照先）。"""
    msgs = []
    raw = meta.get("value_table")
    claim_count = len(meta.get("claims", []))
    kind = meta.get("kind", "")
    if raw is None:
        if claim_count > 0:
            msgs.append("%s: 値表: 行が無い（claims %d 件）" % (rel, claim_count))
        return msgs
    if not raw:
        msgs.append("%s: 値表: 値が空" % rel)
        return msgs
    tokens = [t.strip() for t in raw.split(",") if t.strip()]
    if not tokens:
        msgs.append("%s: 値表: トークンが空" % rel)
        return msgs
    idx = 0
    claims_range = None
    if tokens[0].startswith("claims.tsv"):
        m = re.fullmatch(r"claims\.tsv#(\d+)-(\d+)", tokens[0])
        if not m:
            msgs.append("%s: 値表: claims 範囲形式不正: %s" % (rel, tokens[0]))
            return msgs
        claims_range = (int(m.group(1)), int(m.group(2)))
        if len(tokens) < 2 or tokens[1] != "targets.tsv":
            msgs.append("%s: 値表: claims 範囲の後に targets.tsv が必要" % rel)
            return msgs
        idx = 2
    elif tokens[0] == "targets.tsv":
        msgs.append("%s: 値表: targets.tsv の前に claims 範囲が必要" % rel)
        return msgs
    tables = tokens[idx:]
    seen = set()
    for tok in tables:
        if tok in ("claims.tsv", "targets.tsv") or tok.startswith("claims.tsv"):
            msgs.append("%s: 値表: 不正な参照トークン: %s" % (rel, tok))
            continue
        if not VALUE_TABLE_NAME_RE.match(tok) or tok in A_SYSTEM_NAMES:
            msgs.append("%s: 値表: 値表名が不正: %s" % (rel, tok))
            continue
        if tok in seen:
            msgs.append("%s: 値表: 参照重複: %s" % (rel, tok))
            continue
        seen.add(tok)
        if not os.path.isfile(os.path.join(data_dir, tok)):
            msgs.append("%s: 値表: 参照先が不存在: %s" % (rel, tok))
    if claims_range is not None:
        if kind == "hub" or claim_count == 0:
            msgs.append("%s: 値表: hub/claims 0 件に claims 部がある" % rel)
        else:
            start, end = claims_range
            if start < 1 or end < start:
                msgs.append("%s: 値表: claims 範囲が不正: #%d-%d" % (rel, start, end))
            elif expected_span is None or (start, end) != expected_span:
                msgs.append("%s: 値表: claims 範囲不一致: #%d-%d != 期待 %s"
                            % (rel, start, end, expected_span))
    if not tables and claims_range is None:
        msgs.append("%s: 値表: 参照先も claims 範囲も無い" % rel)
    return msgs


DATA_TABLE_KEY_SPECS = {
    "books.tsv": (("formid",), ("evidence",)),
    "formids.tsv": (("formid",), ("source_file",)),
    "pixel_runs.tsv": (("run_id", "region"), ("note",)),
    "sound_records.tsv": (("formid",), ("evidence",)),
}


def data_tsv_check_failures(files):
    """検査 8: tmp/re/*.md の変更時だけ A 系 TSV の再生成漏れを検査する。"""
    changed_corpus = False
    for path in files:
        try:
            rel = os.path.relpath(path, REPO)
        except ValueError:
            rel = path
        rel = rel.replace("\\", "/")
        if rel.startswith("tmp/re/") and rel.endswith(".md"):
            changed_corpus = True
            break
    if not changed_corpus:
        return []
    script = os.path.join(REPO, "scripts", "gen_data_tsv.py")
    proc = subprocess.run(
        [sys.executable, script, "--check"],
        cwd=REPO, capture_output=True, text=True,
        encoding="utf-8", errors="replace",
    )
    if proc.returncode == 0:
        return []
    lines = (proc.stderr or proc.stdout).strip().splitlines()
    return [lines[-1] if lines else "gen_data_tsv.py --check failed"]


def data_table_failures(data_dir=None):
    """検査 9: 追加データ表の重複キー・出所列（docs/data/）。"""
    if data_dir is None:
        data_dir = DATA_DIR
    errors = []
    for name, (key_cols, required_cols) in DATA_TABLE_KEY_SPECS.items():
        path = os.path.join(str(data_dir), name)
        if not os.path.isfile(path):
            errors.append("%s: missing data table" % name)
            continue
        try:
            with open(path, encoding="utf-8") as f:
                lines = f.read().splitlines()
        except OSError as exc:
            errors.append("%s: cannot read: %s" % (name, exc))
            continue
        if not lines:
            errors.append("%s: empty data table" % name)
            continue
        header = lines[0].split("\t")
        missing = [c for c in list(key_cols) + list(required_cols) if c not in header]
        if missing:
            errors.append("%s: missing columns: %s" % (name, ", ".join(missing)))
            continue
        idx = {c: header.index(c) for c in header}
        seen = {}
        for lineno, line in enumerate(lines[1:], 2):
            cells = line.split("\t")
            if len(cells) != len(header):
                errors.append("%s:%d: width %d != %d" % (name, lineno, len(cells), len(header)))
                continue
            key = tuple(cells[idx[c]] for c in key_cols)
            key = key[0] if len(key) == 1 else key
            if key in seen:
                errors.append("%s:%d: duplicate key %r (first at line %d)"
                              % (name, lineno, key, seen[key]))
            else:
                seen[key] = lineno
            for col in required_cols:
                if not cells[idx[col]].strip():
                    errors.append("%s:%d: empty %s" % (name, lineno, col))
    return errors


def frontmatter_failures(paths, data_dir=None, check_value_tables=True):
    """検査 7+8: 指定ファイル群の front-matter v2・値表: 検証（cross-ref を含む）。"""
    msgs = []
    metas = []
    seen = {}
    for path in paths:
        rel = path
        try:
            rel = os.path.relpath(path, REPO)
        except ValueError:
            pass
        fails, meta = parse_frontmatter_file(path)
        for ln, msg in fails:
            msgs.append("%s:%s: %s" % (rel, ln, msg))
        if meta is None:
            continue
        meta["rel"] = rel
        metas.append(meta)
        idv = meta["id"]
        if idv:
            seen.setdefault(idv, []).append(rel)
    for idv, files in sorted(seen.items()):
        if len(files) > 1:
            msgs.append("重複 id: %s (%s)" % (idv, ", ".join(files)))
    by_id = {}
    for m in metas:
        if m["id"] and m["id"] not in by_id:
            by_id[m["id"]] = m
    for m in metas:
        rel = m["rel"]
        kind = m["kind"]
        split = m["split"]
        children = m["children"]
        parent = m["parent"]
        if kind == "hub":
            if split != "done":
                msgs.append("%s: split と実体の不一致（kind=hub だが split=%s）" % (rel, split or "-"))
            if not children:
                msgs.append("%s: hub の children が空" % rel)
            for cid in children:
                cm = by_id.get(cid)
                if cm is None:
                    msgs.append("%s: hub の children が実在しない: %s" % (rel, cid))
                elif cm["parent"] != m["id"]:
                    msgs.append("%s: parent 逆参照不一致（child %s の parent=%s）" % (rel, cid, cm["parent"] or "-"))
        elif split == "done":
            msgs.append("%s: split と実体の不一致（split=done だが kind=%s）" % (rel, kind or "-"))
        if kind != "hub" and children:
            msgs.append("%s: children があるが kind=hub ではない" % rel)
        if parent:
            pm = by_id.get(parent)
            if pm is None:
                msgs.append("%s: parent が実在しない: %s" % (rel, parent))
            elif pm["kind"] != "hub" or m["id"] not in pm["children"]:
                msgs.append("%s: parent 逆参照不一致（parent=%s の children に %s なし）" % (rel, parent, m["id"]))
    if not check_value_tables:
        return msgs
    if data_dir is None:
        data_dir = DATA_DIR
    expected_spans = {}
    pos = 1
    for m in sorted(metas, key=lambda x: x["id"]):
        n = len(m.get("claims", []))
        if n > 0 and m["id"] not in expected_spans:
            expected_spans[m["id"]] = (pos, pos + n - 1)
        pos += n
    for m in metas:
        rel = m["rel"]
        expected = expected_spans.get(m["id"]) if len(m.get("claims", [])) > 0 else None
        msgs.extend(_value_table_failures(rel, m, expected, data_dir))
    return msgs


def all_tracked_files():
    return [os.path.join(REPO, p) for p in git_out(["ls-files"]).splitlines() if p.strip()]


def is_untracked(rel):
    return git_out(["ls-files", "--error-unmatch", "--", rel]).strip() == ""


def added_lines(rel):
    """変更ファイルの追加行（untracked は全文）。"""
    full = os.path.join(REPO, rel)
    if is_untracked(rel):
        try:
            with open(full, encoding="utf-8", errors="replace") as f:
                return f.read().splitlines()
        except Exception:
            return []
    out = git_out(["diff", "-U0", "--", rel]) + "\n" + git_out(["diff", "-U0", "--cached", "--", rel])
    return [l[1:] for l in out.splitlines() if l.startswith("+") and not l.startswith("+++")]


def scan_lines(lines):
    hits = []
    for n, line in enumerate(lines, 1):
        if CN_ALLOW in line:
            continue  # 行単位の許可（理由がその行を読めば分かるときだけ付ける）
        for ch in line:
            if ch in CN_CHARS:
                hits.append((n, "CN", ch))
                break
        if FFFD in line:
            hits.append((n, "FFFD", "U+FFFD"))
        m = DOTAV.search(line)
        if m:
            hits.append((n, "dotAV", m.group(0)))
    return hits


def check_file(path):
    if not is_text(path) or not os.path.isfile(path):
        return []
    if os.path.abspath(path) == os.path.abspath(__file__):
        return []  # 本スクリプトは CN リストを含むため除外
    with open(path, encoding="utf-8", errors="replace") as f:
        return scan_lines(f.read().splitlines())


def main(argv):
    if "--audit" in argv:
        joyo = load_joyo()
        inter = sorted(CN_CHARS & joyo)
        print("--audit: CN_CHARS=%d / 常用漢字=%d / 交差=%d"
              % (len(CN_CHARS), len(joyo), len(inter)))
        if not joyo:
            print("  警告: %s を読めませんでした（常用漢字リスト未取得）" % JOYO_PATH)
            return 0
        if not inter:
            print("  交差なし（CN_CHARS は簡体字専用字のみ）")
            return 0
        for ch in inter:
            print("  誤検出候補（日本語で使う字）: %s  U+%04X" % (ch, ord(ch)))
        print("  → これらは CN_CHARS から外す（『日本語では使わない字』の定義に反する）。")
        return 0

    all_mode = "--all" in argv
    strict = "--strict" in argv
    if all_mode:
        files = all_tracked_files()
    else:
        args = [a for a in argv[1:] if not a.startswith("--")]
        files = [os.path.abspath(a) for a in args] if args else None

    total = 0

    def emit(rel, hits):
        nonlocal total
        for n, kind, what in hits:
            print("%s:%d: [%s] %r" % (rel, n, kind, what))
            total += 1

    structural = 0
    warns = 0
    # 検査 7 (front-matter) は全モードで corpus 全体を検証する。
    for msg in frontmatter_failures(frontmatter_corpus_files()):
        print("FAIL: front-matter: %s" % msg)
        structural += 1
    # 検査 9 (追加データ表): 重複キー・出所列。
    for msg in data_table_failures():
        print("FAIL: data-table: %s" % msg)
        structural += 1
    if not all_mode:
        corpus_targets = files if files is not None else changed_files()
        for msg in data_tsv_check_failures(corpus_targets):
            print("FAIL: data-tsv: %s" % msg)
            structural += 1
    if not all_mode and files is None:  # 既定モード（コミット前）だけ構造検査を走らせる
        for p in intermediate_files():
            print("FAIL: 中間ファイルが残っています: %s（削除するか .gitignore へ）" % p)
            structural += 1
        for msg in version_code_failures():
            print("FAIL: " + msg)
            structural += 1
        for msg in lane_warnings():
            if strict:
                print("FAIL: " + msg)
                structural += 1
            else:
                print("WARN: " + msg)
                warns += 1

    if all_mode:
        for path in files:
            rel = os.path.relpath(path, REPO)
            emit(rel, check_file(path))
        if total > ALL_BASELINE:
            print("precheck: FAIL --all (%d > baseline %d; increase detected)"
                  % (total, ALL_BASELINE))
            return 2
        print("precheck: OK --all (%d hit(s) <= baseline %d; pre-existing)"
              % (total, ALL_BASELINE))
        return 0

    if files is not None:  # 明示ファイル列 → 全文検査
        for path in files:
            try:
                rel = os.path.relpath(path, REPO)
            except ValueError:
                rel = path
            emit(rel, check_file(path))
    else:  # 変更ファイル → 追加行のみ検査
        self_rel = os.path.relpath(os.path.abspath(__file__), REPO).replace("\\", "/")
        for rel in changed_files():
            if not is_text(rel) or rel.replace("\\", "/") == self_rel:
                continue
            emit(rel, scan_lines(added_lines(rel)))

    if structural:
        print("precheck: FAIL (%d structural, %d text hit(s))" % (structural, total))
        return 2
    if total:
        print("precheck: FAIL (%d hit(s))" % total)
        return 2
    if warns:
        print("precheck: OK (%d warning(s))" % warns)
        return 0
    print("precheck: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
