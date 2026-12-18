id: v713
title: v713 — スクロール量の消費（`xscroll`/`listindex` → 行カウント、`0x5C3BE0`）
claim: 判定語彙: [確定(XML)] / [確定(命令)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0x5C3BE0, 0x5C3C39, 0x5C3D39, 0xA6B1F0, 0x582160, 0x588C50, 0x588CF0, 0x5C3BEC, 0x5C3BF7, 0x5C3C30, 0x5C3C61, 0x5C3C73
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 0x5C3BE0, status: hypothesis, text: "# v713 — スクロール量の消費（`xscroll`/`listindex` → 行カウント、`0x5C3BE0`）"}
  - {target: 0x5C3BE0, status: hypothesis, text: "### 2. `0x5C3BE0`（vtable+0x20）= scroll 更新（`[確定(命令)]`）"}
  - {target: 005c3be0, status: hypothesis, text: "`FUN_005c3be0`（`0x5C3BE0..`、RaceSexMenu vtable `0xA6D38C` +0x20）:"}
  - {target: 0x5C3BF7, status: hypothesis, text: "- `0x5C3BF7 mov ebx, [esi+eax*4+0x94]`（引数 index の pane スロット）／`[esi+0x34]`/`[esi+0x38]`（scroll 系タイル）。"}
  - {target: 0x5C3BEC, status: hypothesis, text: "- `0x5C3BEC call 0x582160`（tile 取得）→ `0x5C3C30/0x5C3CD8 call 0x588C50/0x588CF0`（寸法取得）→ `0x5C3C39 push 0xFB6`(GetFloat user8) を割り、**`push 0xFB7`(SetFloat user9) を 3 回**（`0x5C3C61`/`0x5C3C73`/`0x5C3C85`）。`cmp eax,0x15`（index 0x15=21）分岐（`0x5C3C9A`）。"}
  - {target: 0x5C3BE0, status: hypothesis, text: "- → **`0x5C3BE0` は pane タイルの `user8`（可視数/ドラッグ間隔）と `user9`（手動 step）を毎フレーム更新**する。定数 `0xA6B1F0`（float）を step に使用。"}
  - {target: 0x94, status: hypothesis, text: "- 引数 index は `[esi+0x94+idx*4]`（21 pane スロット、`v634`）＝ **ページ番号**。→ そのページのリストのスクロールを更新。"}
  - {target: 0x5C3BE0, status: hypothesis, text: "| `0x5C3BE0` の消費 | **pane タイルの `user8`/`user9` を毎フレーム更新**（step 含む）。ページ番号引数 | §2 | `[部分確定]` |"}
  - {target: 0x5C3BE0, status: hypothesis, text: "- **含意**: スクロールは「値（items）を行高倍して pane/行の y に効かせる」構造。`0x5C3BE0` は値そのものより **step（user8/user9）の再計算**を担う。port の `scroll_rows`/`row_px` はこの式の再現。"}
  - {target: 0x5C3BE0, status: hypothesis, text: "- **NC-3（`0x5C3BE0` は値でなく step を書く）**: `0x5C3BE0` の SetFloat は `user9`（step）で、`user7`（現在値）は書かない（`0x5C3C39`-`0x5C3C8C`）`[部分確定]`。"}
  - {target: 0x5C3BE0, status: hypothesis, text: "- **`0x5C3BE0` の全命令**（本 probe は `0x5C3D39` で打切り）。`0xA6B1F0` の値（step 定数）と `cmp eax,0x15` 分岐の意味。"}
  - {target: 0x5C3BE0, status: hypothesis, text: "- 2026-12-07 起票。capstone probe 1 本（v713_probe1, EXIT=0, `0x5C3BE0` 打切り `0x5C3D39`）＋ prefab/v692/v634。`0x5C3BE0` の更新内容は [部分確定]、消費の実命令特定は [未確定]（3 試行前に context 都合で打切り）。"}
  - {target: 0x5C3BE0, status: hypothesis, text: "- 効くチケット: chargen/汎用 menu scroll（t#227）・`v712` の続き。`0x5C3BE0` は v634 §2 の「スクロール更新」を補強。"}
値表: claims.tsv#38790-38802, targets.tsv

# v713 — スクロール量の消費（`xscroll`/`listindex` → 行カウント、`0x5C3BE0`）

- 対象チケット: chargen/汎用メニューの scroll（t#227 系）。`v712` の続き。コード不接触。
- 根拠: `vertical_scroll.xml`（`[XML]`）＋ capstone（`D:\re\v713_probe1.py`、EXIT=0）＋既存 `tmp/re/v692_classmenu_rows.md`・`STATE.md`（`v634`）`[prior]`。
- 判定語彙: `[確定(XML)]` / `[確定(命令)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. 値の保持と行オフセット（`[確定(XML)]`）

- 現在値 `user7` = `copy(child(vertical_scroll_marker), _value_scrolled_to)`（`vertical_scroll.xml:22-24`）。
- 行の描画原点は **items × 行高**（chargen=pane `y = −scroll.user7 × 93`／ClassMenu 行 `y = listindex × 50`、`v692 §3`・`STATE.md`）。→ **スクロール量は行数**で、オフセット = 値 × 行高。
- `xscroll`（行 template）: ClassMenu `xscroll = listindex − ceil(user8/2) + 1`（`v692 §3`）＝ **可視窓の上端 index** を出す補助式。

### 2. `0x5C3BE0`（vtable+0x20）= scroll 更新（`[確定(命令)]`）

`FUN_005c3be0`（`0x5C3BE0..`、RaceSexMenu vtable `0xA6D38C` +0x20）:

- `0x5C3BF7 mov ebx, [esi+eax*4+0x94]`（引数 index の pane スロット）／`[esi+0x34]`/`[esi+0x38]`（scroll 系タイル）。
- `0x5C3BEC call 0x582160`（tile 取得）→ `0x5C3C30/0x5C3CD8 call 0x588C50/0x588CF0`（寸法取得）→ `0x5C3C39 push 0xFB6`(GetFloat user8) を割り、**`push 0xFB7`(SetFloat user9) を 3 回**（`0x5C3C61`/`0x5C3C73`/`0x5C3C85`）。`cmp eax,0x15`（index 0x15=21）分岐（`0x5C3C9A`）。
- → **`0x5C3BE0` は pane タイルの `user8`（可視数/ドラッグ間隔）と `user9`（手動 step）を毎フレーム更新**する。定数 `0xA6B1F0`（float）を step に使用。
- 引数 index は `[esi+0x94+idx*4]`（21 pane スロット、`v634`）＝ **ページ番号**。→ そのページのリストのスクロールを更新。

### 3. 陰性対照の材料（`[確定(XML)]`）

- オフセット 0（先頭）では行 `y = listindex × 行高`、最大（`user7=user2`）では `y = (listindex − user2) × 行高` → **差 = user2 × 行高**（例: user2=6・93 → 558 canvas）。→ 描画位置が変わる。
- `user2=0`（収まるページ）では `<visible>` 偽＝scroll 無し（`v712`）。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| `xscroll`/`listindex` → 行カウント | 値は items。行原点 = 値 × 行高、`listindex` は行番号、`xscroll` = 窓上端 index | §1 | `[確定(XML)]` |
| `0x5C3BE0` の消費 | **pane タイルの `user8`/`user9` を毎フレーム更新**（step 含む）。ページ番号引数 | §2 | `[部分確定]` |
| オフセット→行描画原点 | `y = (listindex − scroll) × 行高` | §1 | `[確定(XML)]` |

- **含意**: スクロールは「値（items）を行高倍して pane/行の y に効かせる」構造。`0x5C3BE0` は値そのものより **step（user8/user9）の再計算**を担う。port の `scroll_rows`/`row_px` はこの式の再現。

## 陰性対照

- **NC-1（offset 0 vs 最大で描画位置が変わる）**: 差 = `user2 × 行高`（§3）`[確定(XML)]`。
- **NC-2（収まるページは動かない）**: `user2=0` → `<visible>` 偽（`v712`）`[確定(XML)]`。
- **NC-3（`0x5C3BE0` は値でなく step を書く）**: `0x5C3BE0` の SetFloat は `user9`（step）で、`user7`（現在値）は書かない（`0x5C3C39`-`0x5C3C8C`）`[部分確定]`。

## 未確定

- **`0x5C3BE0` の全命令**（本 probe は `0x5C3D39` で打切り）。`0xA6B1F0` の値（step 定数）と `cmp eax,0x15` 分岐の意味。
- **`xscroll` の消費者**（行 template の `y` か可視判定か）。ClassMenu `v692 §3` の式は XML 側の記述で、engine の解釈関数は未同定。
- 行描画原点を書く実命令（pane `y` の SetFloat）の特定。

## 来歴

- 2026-12-07 起票。capstone probe 1 本（v713_probe1, EXIT=0, `0x5C3BE0` 打切り `0x5C3D39`）＋ prefab/v692/v634。`0x5C3BE0` の更新内容は [部分確定]、消費の実命令特定は [未確定]（3 試行前に context 都合で打切り）。
- 効くチケット: chargen/汎用 menu scroll（t#227）・`v712` の続き。`0x5C3BE0` は v634 §2 の「スクロール更新」を補強。
