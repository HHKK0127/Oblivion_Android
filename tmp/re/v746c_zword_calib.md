id: v746c
title: v746 — zword 校正（C1〜C3 + callers）
claim: value_uses/value_origin のスタック slot 対応（v746-3 の dead 判定は objdump で確定済み）。
status: confirmed
kind: 確定
targets: 0x576A30, 0x588BAC, 0x5926E5, 0x5926ef, 0x576AA6, 0x576AB0, 0x576f30, 0x57d7a0, 0x588B80, 0x588BC4, 0x58ca00
evidence: 本文参照
part: c
created: 2026-12-08
split: none
claims:
  - {target: 0x588BAC, status: hypothesis, text: "### C1 `0x588BAC`（`0x588B80` Has/set 判定の `+0x1a` read）"}
  - {target: 0x588bac, status: hypothesis, text: "- zword: `0x588bac 807a1a00 cmp byte ptr [edx+1Ah],0` → `7512 jne 0x588BC4` → `d9ee fldz` → `d85a04 fcomp dword ptr [edx+4]`。"}
  - {target: 0x588bac, status: hypothesis, text: "- objdump: `0x588bac 80 7a 1a 00 cmp BYTE PTR [edx+0x1a],0x0`（同一 4 B）。続く 3 命令も同一。"}
  - {target: 0x5926E5, status: hypothesis, text: "### C2 `0x5926E5`（render の read、絶対 E−0x84）"}
  - {target: 0x5926e5, status: hypothesis, text: "- zword: `0x5926e5 8b542434 mov edx,[esp+34h]`。続けて `0x5926ef 51 push ecx` を含む全域を正しく列挙。"}
  - {target: 0x5926e5, status: hypothesis, text: "- objdump: `0x5926e5 8b 54 24 34 mov edx,DWORD PTR [esp+0x34]`（同一）。"}
  - {target: 0x5926ef, status: hypothesis, text: "- **一致**。**加えて zword は `0x5926ef push ecx`（`51`）を落とさない**（旧 capstone 試作 `v738_probe_readslots.py` が落として ±4 ずれを起こした命令）。`[確定(校正)]`"}
  - {target: 0x576A30, status: hypothesis, text: "### C3 `0x576A30`（font 表 singleton getter）"}
  - {target: 0x576a30, status: hypothesis, text: "- zword `function_at {address:\"0x576a30\"}`: `address:\"0x576a30\"`, `confidence:\"speculative\"`, `end:\"0x576f30\"`, `extent:\"next_start\"`, `status:\"partial\"`（`function_index` incomplete: 「control flow enters a previously decoded instruction」「unresolved successors」「indirect calls unresolved target」「instruction overlaps …」「unreachable / truncated」「4471701 bytes unreached_executable_bytes」）。"}
  - {target: 0x576A30, status: hypothesis, text: "- objdump: 実関数 `0x576A30..`（本体は短く、`0x576AA6` 付近で終端。`0x576AB0` は別関数）。"}
  - {target: 0x57d7a0, status: hypothesis, text: "- `callers {address:\"0x57d7a0\"}`: `total:19` 関数、call_sites ~36、`status:\"partial\"`（`reference_index` incomplete）。"}
  - {target: 0x58ca00, status: hypothesis, text: "- `callers {address:\"0x58ca00\"}`: `total:8` 関数、call_sites 13、`status:\"partial\"`。"}
  - {target: 0x5926ef, status: hypothesis, text: "- C2 で zword が `0x5926ef push ecx` を含むこと自体が「zword のバイト読みが完全」の裏付け（capstone 線形は落とした）。"}
値表: claims.tsv#41320-41332, targets.tsv

# v746 — zword 校正（C1〜C3 + callers）

- 目的: 既知の objdump 事実 3 本で zword を校正し、一致した局面だけ zword に切り替える。不一致は objdump 維持。
- 準備: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）を **`~/zword/samples/Oblivion.exe`** へコピー（md5 一致確認）。zword `binary_id` = `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6`。
- 手段: zword `instructions_at` / `function_at` / `callers`（path=`Oblivion.exe`）。突合相手は `objdump_text.txt`。

---

## 事実（校正）

### C1 `0x588BAC`（`0x588B80` Has/set 判定の `+0x1a` read）

- zword: `0x588bac 807a1a00 cmp byte ptr [edx+1Ah],0` → `7512 jne 0x588BC4` → `d9ee fldz` → `d85a04 fcomp dword ptr [edx+4]`。
- objdump: `0x588bac 80 7a 1a 00 cmp BYTE PTR [edx+0x1a],0x0`（同一 4 B）。続く 3 命令も同一。
- **一致**。`[確定(校正)]`

### C2 `0x5926E5`（render の read、絶対 E−0x84）

- zword: `0x5926e5 8b542434 mov edx,[esp+34h]`。続けて `0x5926ef 51 push ecx` を含む全域を正しく列挙。
- objdump: `0x5926e5 8b 54 24 34 mov edx,DWORD PTR [esp+0x34]`（同一）。
- **一致**。**加えて zword は `0x5926ef push ecx`（`51`）を落とさない**（旧 capstone 試作 `v738_probe_readslots.py` が落として ±4 ずれを起こした命令）。`[確定(校正)]`

### C3 `0x576A30`（font 表 singleton getter）

- zword `function_at {address:"0x576a30"}`: `address:"0x576a30"`, `confidence:"speculative"`, `end:"0x576f30"`, `extent:"next_start"`, `status:"partial"`（`function_index` incomplete: 「control flow enters a previously decoded instruction」「unresolved successors」「indirect calls unresolved target」「instruction overlaps …」「unreachable / truncated」「4471701 bytes unreached_executable_bytes」）。
- objdump: 実関数 `0x576A30..`（本体は短く、`0x576AA6` 付近で終端。`0x576AB0` は別関数）。
- → **関数境界（extent）は不一致**。zword は「次に index された関数の先頭」まで連結（`partial`）。`[確定(校正)]`

### 追加校正: `callers`（v746-4 の用途）

- `callers {address:"0x57d7a0"}`: `total:19` 関数、call_sites ~36、`status:"partial"`（`reference_index` incomplete）。
  - objdump grep: call site **38**。
  - → 集合は大きく一致するが **`partial`（不完全の可能性）**。`[確定(校正)]`
- `callers {address:"0x58ca00"}`: `total:8` 関数、call_sites 13、`status:"partial"`。

---

## 判定

| 局面 | zword | objdump | 採否 |
|---|---|---|---|
| 命令バイト/アドレス（`instructions_at`） | 一致（C1/C2、capstone の取りこぼしも無し） | 正 | **zword 採用可** |
| 関数境界/範囲（`function_at` extent） | 不一致（`partial`、next_indexed_start で連結） | 正 | **objdump 維持** |
| caller/xref 集合（`callers`/`xrefs`） | `partial`（不完全の可能性） | grep | **補助のみ**（単独根拠にしない） |

- **切り替え**: 「命令列の列挙・元バイト確認」は zword を使ってよい（速く、capstone の 1 バイト取りこぼしが無い）。**関数境界と caller 集合は objdump を正**とし、zword は照合に使う。**
- 逆アセンブル全体（`/mnt/d/re/objdump_text.txt`）と `addr_index.tsv` は引き続き正。

---

## 陰性対照

- C2 で zword が `0x5926ef push ecx` を含むこと自体が「zword のバイト読みが完全」の裏付け（capstone 線形は落とした）。
- C3 の不一致は zword 側の `partial`（`unreached_executable_bytes` 4.47 MB）で説明でき、objdump 側の関数切り出し（`addr_index`）と食い違う。→ 「zword の関数 index はこの PE で不完全」の証拠。

---

## 未確認

- `search_bytes`/`search_instructions`/`search_constants` の網羅性（`partial` の影響範囲）。
- `value_uses`/`value_origin` のスタック slot 対応（v746-3 の dead 判定は objdump で確定済み）。
- zword を再 import したときの `binary_id` 安定性。

---

## 来歴

- 前便: zword 導入（166 ツール）、`~/zword/USAGE-AI.md`。
- 本便: `Oblivion.exe` を `~/zword/samples/` へコピー（md5 一致）、C1/C2/C3 + callers を objdump と突合。
- **結論: 命令読みは zword へ切替可。関数境界・caller 集合は objdump 正（zword は `partial`）。**
