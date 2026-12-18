id: v693
title: v693 — プレビュー矩形と Face / Shape の行構成（#227 / #217）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。各結論に知り方（命令で確認／データで確認／実行で観測／推測）を散文で添える。
status: confirmed
kind: 確定
targets: 0xB38FF0, 0xB38FF8, 0xB39008, 0xFAE, 0xFB8, 0x5CA010, 0x5CC9C4, 0x5C9ba0, 0x5CA85B, 0x5CC3C7, 0x5CC580, 0xB38FE0
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-05
split: none
claims:
  - {target: 0x5CA010, status: hypothesis, text: "- probe（すべて EXIT=0、`D:\\re\\`、出力 `_out.txt` 同名）: `v693_probe1.py`（builder `0x5CA010` の 21 pane / 139 item をページ別列挙）／`v693_probe2b.py`（chain Brow 2 サイトの同一性）／`v693_probe3.py`・`v693_probe3b.py`（name global `0xB38FF0`/`0xB38FF8` の GMST 同定）。"}
  - {target: 0x960, status: hypothesis, text: "- 親 `race_background`（`:19-32`）`[確定(XML)]`: x=**70**（絶対）、y=**`(screen().height − me().height)/2`**（`me().height=740`）、user0=560（幅）/ user1=740（高）、depth 1。→ 1280x960 キャンバスで canvas **X[70,630) Y[110,850)**。"}
  - {target: 005c4e40, status: hypothesis, text: "- **行 rect との位置関係**: 行はすべて `race_window`（canvas **X[100,600) Y[195,753)**）の内側。`race_player_grab` は **X[720,1520)** で X 区間が重ならない → **重ならない**（x 重なり幅 0）。`FUN_005c4e40`（ctor）はこの rect を `+0x2c` に保持するが、builder では **guard（非 NULL 前提）のみ**で、実際の回転ドラッグ消費は未同定 `[未確定]`（V-636-4 継続）`[確定(命令)]`（知り方: 命令で確認）。"}
  - {target: 0x5CE547, status: hypothesis, text: "- tick 末尾 `0x5CE547 call 0x5C9ba0`（v691 §6）。`FUN_005c9ba0(menu)` は pane `+0x40,+0x58,+0x5c,…,+0x90` の各 item を `FUN_005c9ab0` で走査する（capstone 出力 `0x5C9BA0`、16 呼出）。"}
  - {target: 005c9ab0, status: hypothesis, text: "- `FUN_005c9ab0`（decompile、逐語の制御構造）: pane の子リスト（`+0x34`）を歩き、各 item で"}
  - {target: 0xFC2, status: hypothesis, text: "`if (GetFloat(item,0xFC2) == _DAT_00a2f948) {` の内側で `GetFloat(0xFAE)` と `GetFloat(0xFB8)` を比較し、**不一致のときだけ**「変更あり」。"}
  - {target: 0xFB4, status: hypothesis, text: "- 変更あり → `GetFloat(0xFB4)` を `FUN_009828c0`（丸め）→ `FUN_005c6390`（値テキスト更新）＋ `bVar3=true`。さらに `GetFloat(0xFB6) == _DAT_00a2f948` なら `bVar2=true`。"}
  - {target: 005c7800, status: hypothesis, text: "- `FUN_005c7800`（decompile）は `0x40C`（RaceSexMenu）を取り、player NPC の skeleton を再構築して `FUN_005551c0` へ渡す（＝メッシュ解決。本裁定では深追いしない）。"}
  - {target: 0xFAE, status: hypothesis, text: "- **無効化**は明示フラグでなく、`0xFAE`（user0＝現在値）対 `0xFB8`（user10＝XML `user10`＝\"flag for if this slider has been changed\"、`:584`）の毎 tick 差分比較 `[確定(命令)]`。→ 「毎フレーム再適用」でも「明示 invalidate」でもなく、**差分検出**。"}
  - {target: 0x5CA010, status: hypothesis, text: "- 生成順は probe1（builder `0x5CA010` の `call` 列と直前の name global）で復元。表示名は GMST 登録 thunk（probe3）と v634 §1・v610 の対応で確定 `[確定(命令)]`（知り方: 命令で確認）。"}
  - {target: 0x4c, status: hypothesis, text: "- **Face ページ**（slot `+0x4c`、page_id **224**、生成帯 `0x5CA726..0x5CA85B`）= **Button×4**:"}
  - {target: 0xB38FE0, status: hypothesis, text: "| 1 | Button | `0xB38FE0` | `sShape` | Shape |"}
  - {target: 0xB38FE8, status: hypothesis, text: "| 2 | Button | `0xB38FE8` | `sTone` | Tone |"}
  - {target: 0xB38FF0, status: hypothesis, text: "| 3 | Button | `0xB38FF0` | `sRandom` | Random |"}
  - {target: 0xB38FF8, status: hypothesis, text: "| 4 | Button | `0xB38FF8` | `sReset` | Reset |"}
  - {target: 0x50, status: hypothesis, text: "- **Shape ページ**（slot `+0x50`、page_id **229**、生成帯 `0x5CA85B..0x5CAAE4`）= **Button×9**:"}
  - {target: 0xB39000, status: hypothesis, text: "| 1 | `0xB39000` | `sGeneralFace` | General(Face) |"}
  - {target: 0xB39008, status: hypothesis, text: "| 2 | `0xB39008` | `sBrow` | Brow |"}
  - {target: 0xB39010, status: hypothesis, text: "| 3 | `0xB39010` | `sCheeks` | Cheeks |"}
  - {target: 0xB39018, status: hypothesis, text: "| 4 | `0xB39018` | `sChin` | Chin |"}
  - {target: 0xB38F90, status: hypothesis, text: "| 5 | `0xB38F90` | `sEyes` | Eyes |"}
  - {target: 0xB39020, status: hypothesis, text: "| 6 | `0xB39020` | `sForehead` | Forehead |"}
  - {target: 0xB39028, status: hypothesis, text: "| 7 | `0xB39028` | `sJaw` | Jaw |"}
  - {target: 0xB39030, status: hypothesis, text: "| 8 | `0xB39030` | `sMouth` | Mouth |"}
  - {target: 0xB39038, status: hypothesis, text: "| 9 | `0xB39038` | `sNose` | Nose |"}
  - {target: 0x5CC3C7, status: hypothesis, text: "- chain の Brow サイトは 2 つ（name-load `0x5CC3C7` と `0x5CC580`）。**両者は同一** `[確定(命令)]`（知り方: 命令で確認）:"}
  - {target: 0xB39008, status: hypothesis, text: "- どちらも `mov edx, dword ptr [0xB39008]`（Brow pane name）を引く（probe2b）。"}
  - {target: 0x5CC9C4, status: hypothesis, text: "- どちらも `jnp 0x5CC9C4`（Shape の commit）へ飛ぶ（probe2b）。"}
  - {target: 005c4e40, status: hypothesis, text: "| プレビュー領域の rect | `race_player_grab`（id 2）800×1000, 親相対 (650,0) → canvas **X[720,1520) Y[110,1110)**（`s=1`）。無地・depth 1 | §A（XML L36-44, L19-32; `FUN_005c4e40` ctor `+0x2c`） | `[確定(XML)]`＋`[部分確定]`（絶対配置） |"}
  - {target: 0xB39008, status: hypothesis, text: "| Brow 重複 2 サイト | **同一の重複**（pane 名 `0xB39008`・`jnp 0x5CC9C4`・20 命令一致） | §D probe2b | `[確定(命令)]` |"}
  - {target: 0xB39008, status: hypothesis, text: "- **NC-3（Brow 2 サイトは「2 つの別コントロール」ではない）** `[確定(命令)]`: probe2b で 2 ブロックの mnemonic+op が完全一致（`jXX` 変位のみ差）、同一 pane 名 `0xB39008`・同一 `jnp 0x5CC9C4`。→ port コメント「two distinct controls」を **否定**。判定: **PASS**（negative）。"}
  - {target: 0x2c, status: hypothesis, text: "- **U-1**: `race_player_grab`（menu `+0x2c`）の EXE 実消費経路（3D 回転ドラッグ）。ctor は保持、builder は guard のみ。consumer 命令は本裁定でも未同定 `[未確定]`（V-636-4 / V-637-2 / V-638-2 / V-639-3 から継続）。"}
  - {target: 0xFAE, status: hypothesis, text: "- **U-4**: dirty check の trait 対応の厳密性（`0xFAE`=user0 / `0xFB8`=user10 / `0xFB4`=user6 / `0xFB6`=user8 の書き手）。decompile の比較は `0xFAE` vs `0xFB8`。XML の user0=current / user10=changed フラグとは整合するが、書き手の完全同定は v691 §6 の再掲に留める `[部分確定]`。"}
  - {target: 005c7800, status: hypothesis, text: "- **メッシュ（NIF）解決は別依頼に切る**。本裁定は矩形と行構成で閉じる。提案番号: **v694**（`FUN_005c7800`→`0x5551C0`→skeleton/hair NIF の消費、`TESHair` MODL の最終ロード）。`#217` の「次」に起票。"}
  - {target: 0x5CA010, status: hypothesis, text: "- `v693_probe1.py`（builder `0x5CA010` の `call` 列＋name global → 21 pane / 139 item のページ別表）。出力 `v693_probe1_out.txt`。"}
  - {target: 0x5CC3C7, status: hypothesis, text: "- `v693_probe2b.py`（chain の Brow name-load 2 サイト `0x5CC3C7`/`0x5CC580` を同定し、20 命令を比較 → `identical = True`）。出力 `v693_probe2b_out.txt`。"}
  - {target: 0xB38FF0, status: hypothesis, text: "- `v693_probe3.py` / `v693_probe3b.py`（`mov ecx,0xB38FF0/0xB38FF8/0xB38FE0/0xB39000` の登録 thunk から GMST key/表示名を確認 → `0xB38FF0=sRandom/Random`, `0xB38FF8=sReset/Reset`）。出力 `v693_probe3_out.txt` / `v693_probe3b_out.txt`。"}
値表: claims.tsv#38514-38550, targets.tsv

# v693 — プレビュー矩形と Face / Shape の行構成（#227 / #217）

- 対象アーティファクト:
  - `Oblivion.exe` v1.2.0416（`D:\re\Oblivion.exe`、**7,898,624 B / md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`**＝v688 と一致）。
  - 正典 XML: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（**22156 B / raw md5 `d367341334fa89101ba4fc077edb52fe` / 705 行 / CRLF**、`D:\re\race_sex_menu.xml` と一致）。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`）。**GhidraMCP は起動インスタンス無し**。EXE 根拠は `0xXXXXXX [capstone]`、XML は `[XML]`、port は `[ソース]`（読むだけ）。
- probe（すべて EXIT=0、`D:\re\`、出力 `_out.txt` 同名）: `v693_probe1.py`（builder `0x5CA010` の 21 pane / 139 item をページ別列挙）／`v693_probe2b.py`（chain Brow 2 サイトの同一性）／`v693_probe3.py`・`v693_probe3b.py`（name global `0xB38FF0`/`0xB38FF8` の GMST 同定）。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。各結論に知り方（命令で確認／データで確認／実行で観測／推測）を散文で添える。
- **スコープ**: 矩形と行構成のみ。**プレビューのメッシュ（NIF）解決は踏まない**（本裁定の「次」で別番号を提案）。

---

## 事実

### A. プレビュー領域の rect

- 正典 XML `race_player_grab`（`race_sex_menu.xml:36-44`）`[確定(XML)]`（知り方: データで確認）:

  | 属性 | 値 |
  |---|---|
  | name | `race_player_grab` |
  | id | **2** |
  | target | `&true;` |
  | x / y | **650 / 0**（親 `race_background` 相対） |
  | width / height | **800 / 1000** |
  | depth | 1 |
  | 塗り | 無地（filename/red/green/blue/alpha なし） |

- 親 `race_background`（`:19-32`）`[確定(XML)]`: x=**70**（絶対）、y=**`(screen().height − me().height)/2`**（`me().height=740`）、user0=560（幅）/ user1=740（高）、depth 1。→ 1280x960 キャンバスで canvas **X[70,630) Y[110,850)**。
- 子は**親相対**（engine 規則）。裏付け: `race_window`（`:148-153`）の x=30 が canvas **100**（= 70+30）になり、port の `RaceSexPanel::PANEL_CANVAS_X=100`（`race_sex_panel.h:396`）と一致 `[確定(命令)]`＋`[ソース]`（知り方: 命令で確認／ソースで確認）。
  - → `race_player_grab` の絶対 canvas = x **70+650 = 720**、y = `bg_y + 0`（960 キャンバスで **110**）。矩形 = **X[720,1520) Y[110,1110)**。右へ **240** はみ出し・下へ **150** はみ出し（python 検算、§陰性対照）。判定 `[部分確定]`（engine の親相対規則は確定だが、EXE 側 consumer 未同定のため「描画先の絶対配置」としては部分確定）。
- **行 rect との位置関係**: 行はすべて `race_window`（canvas **X[100,600) Y[195,753)**）の内側。`race_player_grab` は **X[720,1520)** で X 区間が重ならない → **重ならない**（x 重なり幅 0）。`FUN_005c4e40`（ctor）はこの rect を `+0x2c` に保持するが、builder では **guard（非 NULL 前提）のみ**で、実際の回転ドラッグ消費は未同定 `[未確定]`（V-636-4 継続）`[確定(命令)]`（知り方: 命令で確認）。
- 注記（docs と engine 規則の不一致）: `tmp/re/v674_background_occlusion.md:18` と `tmp/re/v675_scaling_rule.md:103` は `x=650` とだけ記す（親 70 を足していない raw 引用）。`race_window` を `100` と扱うのと同じ規則なら `race_player_grab` の絶対 canvas は **720**。

### B. プレビューの更新タイミング

- **3D モデル本体はゲームの通常描画（毎フレーム）**で、メニューはその上の overlay。port は chargen 中 `raceSexPanel->update(deltaTime)` / `render()` を毎フレーム呼ぶ（`renderer.cpp:5243-5245` と `5836-5839`）`[ソース]`（知り方: ソースで確認）。プレビュー（3D モデル/メッシュ）は port 未実装（`ui_character_creation.cpp:20,30` の `kCanonicalPreviewGrabId=2` はコメントのみ）`[ソース]`。
- **原作のメッシュ（morph）再構築は変更検出ベース**で、毎フレームではない `[確定(命令)]`（知り方: 命令で確認）:
  - tick 末尾 `0x5CE547 call 0x5C9ba0`（v691 §6）。`FUN_005c9ba0(menu)` は pane `+0x40,+0x58,+0x5c,…,+0x90` の各 item を `FUN_005c9ab0` で走査する（capstone 出力 `0x5C9BA0`、16 呼出）。
  - `FUN_005c9ab0`（decompile、逐語の制御構造）: pane の子リスト（`+0x34`）を歩き、各 item で
    `if (GetFloat(item,0xFC2) == _DAT_00a2f948) {` の内側で `GetFloat(0xFAE)` と `GetFloat(0xFB8)` を比較し、**不一致のときだけ**「変更あり」。
    - 変更あり → `GetFloat(0xFB4)` を `FUN_009828c0`（丸め）→ `FUN_005c6390`（値テキスト更新）＋ `bVar3=true`。さらに `GetFloat(0xFB6) == _DAT_00a2f948` なら `bVar2=true`。
    - ループ後: `if (bVar2) { FUN_005c7800(); FUN_005c2f20(); }`（**プレビュー再構築**）／`if (bVar3) { FUN_005c6af0(...); return 1; }`。
  - `FUN_005c7800`（decompile）は `0x40C`（RaceSexMenu）を取り、player NPC の skeleton を再構築して `FUN_005551c0` へ渡す（＝メッシュ解決。本裁定では深追いしない）。
  - → **更新 = 変更時（毎 tick の dirty check で差分が出たときのみ再構築）**。v691 §6「apply と同一 tick の末尾で再構築、次フレーム待ちなし」と一致。
- **無効化**は明示フラグでなく、`0xFAE`（user0＝現在値）対 `0xFB8`（user10＝XML `user10`＝"flag for if this slider has been changed"、`:584`）の毎 tick 差分比較 `[確定(命令)]`。→ 「毎フレーム再適用」でも「明示 invalidate」でもなく、**差分検出**。

### C. Face / Shape 行の種類・順序・ラベル・rect

- 生成順は probe1（builder `0x5CA010` の `call` 列と直前の name global）で復元。表示名は GMST 登録 thunk（probe3）と v634 §1・v610 の対応で確定 `[確定(命令)]`（知り方: 命令で確認）。
- **Face ページ**（slot `+0x4c`、page_id **224**、生成帯 `0x5CA726..0x5CA85B`）= **Button×4**:

  | 順 | 型 | name global | GMST | 表示 |
  |---|---|---|---|---|
  | 1 | Button | `0xB38FE0` | `sShape` | Shape |
  | 2 | Button | `0xB38FE8` | `sTone` | Tone |
  | 3 | Button | `0xB38FF0` | `sRandom` | Random |
  | 4 | Button | `0xB38FF8` | `sReset` | Reset |

- **Shape ページ**（slot `+0x50`、page_id **229**、生成帯 `0x5CA85B..0x5CAAE4`）= **Button×9**:

  | 順 | name global | GMST | 表示 |
  |---|---|---|---|
  | 1 | `0xB39000` | `sGeneralFace` | General(Face) |
  | 2 | `0xB39008` | `sBrow` | Brow |
  | 3 | `0xB39010` | `sCheeks` | Cheeks |
  | 4 | `0xB39018` | `sChin` | Chin |
  | 5 | `0xB38F90` | `sEyes` | Eyes |
  | 6 | `0xB39020` | `sForehead` | Forehead |
  | 7 | `0xB39028` | `sJaw` | Jaw |
  | 8 | `0xB39030` | `sMouth` | Mouth |
  | 9 | `0xB39038` | `sNose` | Nose |

- 「**Face 系 10**」= chain（Done/Return, `arg1==90`）で**遷移先が Shape の 10 サイト / 9 名**（General(Face), Brow, Cheeks, Chin, Eyes, Forehead, Jaw, **Brow（重複）**, Mouth, Nose）。Face ページ自体の行は 4（上表）。「**Shape 9**」= Shape ページの Button×9。両者は別物（§D と §C の Face 表を混同しない）。
- **行 rect** `[確定(XML)]`（知り方: データで確認）: Face/Shape の行は**全て Button** → template **101** `race_template_button_layout`（`:296-307`）: `x=0`、`y = me().listindex * me().height`(=`*93`)、`width = parent().width`、`height = 93`。
  - pane 幅（`race_template_pane`, `:254-262`）= `parent.width − ((childcount>6) ? 40 : 0)`（`(gt 6)−1`×40 の定数化）。
    - Face: childcount 4 → **500**。行 canvas **X[100,600)**、行 i の Y[195+i·93, +93)。
    - Shape: childcount 9 → **460**（40 のスクロール・ガター）。行 canvas **X[100,560)**、行 i の Y[195+i·93, +93)。可視は 6 行（`user8=6`、`scroll_rows`）。
  - port の `itemRectCanvas()`（`race_sex_panel.cpp:631-638`）はこの式と同じ: `(0, row*93 − scroll*93, paneWidth, 93)` `[ソース]`。
- 行ラベルは Button 行が自前で描く（`race_template_button_label`=user2 / 中央 `race_template_button_text`=user6）。Face/Shape は toggle/slider 行ではないので `#217 A` の label widget（toggle/slider 限定）は付かない `[ソース]`。

### D. Brow の重複 2 サイト

- chain の Brow サイトは 2 つ（name-load `0x5CC3C7` と `0x5CC580`）。**両者は同一** `[確定(命令)]`（知り方: 命令で確認）:
  - どちらも `mov edx, dword ptr [0xB39008]`（Brow pane name）を引く（probe2b）。
  - どちらも `jnp 0x5CC9C4`（Shape の commit）へ飛ぶ（probe2b）。
  - 20 命令が **mnemonic+op 完全一致**（`jXX` の変位のみ相違、probe2b 出力 `identical = True`）。
  - → **別物ではなく重複**（`docs/chargen_ui_spec.md:169` の `[確定(命令)]` と一致）。
- **port の不整合** `[ソース]`: `race_sex_panel.h:56-59` のコメントは「Brow appears twice because the original chains **two distinct controls**」と書く。table（`CHAIN` 19 行、Brow 2 行）は EXE と一致するが、**根拠コメントが誤り**。正典/EXE は「identical duplicate（同一 pane 名・同一 commit 先・命令一致）」。→ コメント訂正が必要（実装変更なし）。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| プレビュー領域の rect | `race_player_grab`（id 2）800×1000, 親相対 (650,0) → canvas **X[720,1520) Y[110,1110)**（`s=1`）。無地・depth 1 | §A（XML L36-44, L19-32; `FUN_005c4e40` ctor `+0x2c`） | `[確定(XML)]`＋`[部分確定]`（絶対配置） |
| 行 rect との位置関係 | **重ならない**（行 = `race_window` canvas X[100,600)、grab = X[720,1520)、x 重なり 0） | §A python | `[確定(XML)]`＋検算 |
| プレビューの更新タイミング | **変更時**（毎 tick の dirty check、差が出たときのみ `FUN_005c7800`）。3D シーン描画自体は毎フレーム。次フレーム待ちなし | §B（`FUN_005c9ba0`/`FUN_005c9ab0`/`FUN_005c7800`; v691 §6） | `[確定(命令)]` |
| Face ページの行 | **Button×4**（Shape/Tone/Random/Reset）。v571・v353 §37 の Button×3 を訂正 | §C probe1 | `[確定(命令)]` |
| Shape ページの行 | **Button×9**（General(Face)/Brow/Cheeks/Chin/Eyes/Forehead/Jaw/Mouth/Nose）。v353 §37 の「Face(戻る)」は誤り | §C probe1 | `[確定(命令)]` |
| Face 行の rect | `(0, i*93, 500, 93)` pane-local（pane 幅 500、childcount 4） | §C XML template 101/100 | `[確定(XML)]` |
| Shape 行の rect | `(0, i*93, 460, 93)` pane-local（pane 幅 460、childcount 9>6） | §C XML template 101/100 | `[確定(XML)]` |
| 「Face 系 10」の意味 | chain で遷移先 Shape の **10 サイト / 9 名**（Brow 重複）。Face ページ自体は 4 行 | §C/§D（v649, spec §6.2） | `[確定(命令)]` |
| Brow 重複 2 サイト | **同一の重複**（pane 名 `0xB39008`・`jnp 0x5CC9C4`・20 命令一致） | §D probe2b | `[確定(命令)]` |

---

## 陰性対照

- **NC-1（Face と Shape の行集合は互いに素）** `[確定(命令)]`: Face = {Shape, Tone, Random, Reset}、Shape = {General(Face), Brow, Cheeks, Chin, Eyes, Forehead, Jaw, Mouth, Nose}。交差は **∅**（python で集合交差 0、`len` 4/9）。→ 期待どおり。判定: **PASS**。
- **NC-2（プレビュー rect と行 rect は重ならない）** `[確定(XML)]`＋python: 行は `race_window` canvas **X[100,600)**、grab は **X[720,1520)**。x 重なり幅 = `max(0, min(600,1520) − max(100,720)) = 0`。y は grab が行を包含する（Y[110,1110) ⊃ [195,753)）が、**x 重なり 0 → 面積 0**。→ 重ならない。判定: **PASS**。
- **NC-3（Brow 2 サイトは「2 つの別コントロール」ではない）** `[確定(命令)]`: probe2b で 2 ブロックの mnemonic+op が完全一致（`jXX` 変位のみ差）、同一 pane 名 `0xB39008`・同一 `jnp 0x5CC9C4`。→ port コメント「two distinct controls」を **否定**。判定: **PASS**（negative）。

---

## 未確認

- **U-1**: `race_player_grab`（menu `+0x2c`）の EXE 実消費経路（3D 回転ドラッグ）。ctor は保持、builder は guard のみ。consumer 命令は本裁定でも未同定 `[未確定]`（V-636-4 / V-637-2 / V-638-2 / V-639-3 から継続）。
- **U-2**: `race_player_grab` の子要素座標系。engine の親相対規則（`race_window`→100 で裏付け）では canvas **(720,110)** だが、consumer 未同定のため「3D プレビューの描画先」として使う絶対座標かは `[部分確定]`。`x=650`（親無視）を採る v674/v675 の記述との不一致も未裁定。
- **U-3**: プレビューの描画先が menu rect（`race_player_grab`）なのか、独立の 3D シーン描画（menu は入力域のみ）なのか。原作は後者と推定されるが、consumer 未同定のため `[未確定]`。
- **U-4**: dirty check の trait 対応の厳密性（`0xFAE`=user0 / `0xFB8`=user10 / `0xFB4`=user6 / `0xFB6`=user8 の書き手）。decompile の比較は `0xFAE` vs `0xFB8`。XML の user0=current / user10=changed フラグとは整合するが、書き手の完全同定は v691 §6 の再掲に留める `[部分確定]`。

---

## 次

- **メッシュ（NIF）解決は別依頼に切る**。本裁定は矩形と行構成で閉じる。提案番号: **v694**（`FUN_005c7800`→`0x5551C0`→skeleton/hair NIF の消費、`TESHair` MODL の最終ロード）。`#217` の「次」に起票。
- port の `race_sex_panel.h:56-59` コメント訂正（`two distinct controls` → `identical duplicate`）は `#227` 実装時に同梱（表・挙動の変更は不要）。
- `race_player_grab` の絶対配置（U-2）は、consumer 同定（U-1）とセットで人間裁定 or 別 RE（v694）。

## 効くチケット

| チケット | 本裁定の効き方 |
|---|---|
| **#227** | toggle/slider 行の「マーカー/値テキスト/トラック」を XML 準拠にする。本裁定の行 rect（`y=listindex*93`, `w=parent.width`, `h=93`）と pane 幅（Face 500 / Shape 460）が描画先。Face/Shape の行は Button のみで toggle/slider 値テキストは付かない（`#217 A` の label と同様、行型で分岐）。 |
| **#217** | プレビュー矩形。`race_player_grab`（canvas X[720,1520)）がプレビューの入力域。port は未実装。メッシュ解決は v694 に分離。 |

## 来歴

- 2026-12-05 起票。`#227` / `#217`。成果物 = 本ファイルのみ（read-only RE、`app/`/`rust/`/`tools/` 非接触）。
- GhidraMCP は起動インスタンス無し → capstone 5.0.7 で全取得。
- probe（`uv run --with capstone python`, すべて EXIT=0）:
  - `v693_probe1.py`（builder `0x5CA010` の `call` 列＋name global → 21 pane / 139 item のページ別表）。出力 `v693_probe1_out.txt`。
  - `v693_probe2b.py`（chain の Brow name-load 2 サイト `0x5CC3C7`/`0x5CC580` を同定し、20 命令を比較 → `identical = True`）。出力 `v693_probe2b_out.txt`。
  - `v693_probe3.py` / `v693_probe3b.py`（`mov ecx,0xB38FF0/0xB38FF8/0xB38FE0/0xB39000` の登録 thunk から GMST key/表示名を確認 → `0xB38FF0=sRandom/Random`, `0xB38FF8=sReset/Reset`）。出力 `v693_probe3_out.txt` / `v693_probe3b_out.txt`。
- 参照: `docs/chargen_ui_spec.md`（§6.2 chain / §6.3 family）・`tmp/re/v634_pane_names_global_ruling.md`（name global 対照）・`tmp/re/v610_racesexmenu_page_rows_ruling.md`（Face=Button×4 訂正）・`tmp/re/v649_family_sites_constants_chain_ruling.md`（Brow 重複）・`tmp/re/v691_appearance_apply.md`（§6 更新タイミング）・`tmp/re/v674_background_occlusion.md` / `v675_scaling_rule.md`（rect 引用）・`docs/Oblivion_decompiled.c`（`FUN_005c9ab0`/`FUN_005c9ba0`/`FUN_005c7800`/`FUN_005c4e40`）。
- 不一致の指摘: (1) `race_sex_panel.h:56-59` の「Brow = two distinct controls」は `docs/chargen_ui_spec.md:169`（重複）と矛盾（code 側コメントを訂正）。(2) `v571`/`v353 §37` の「Face=Button×3」「Shape に Face(戻る) 行」は本実測（Button×4 / 9 行）と不一致（v610 が既訂正）。(3) `v674`/`v675` の `race_player_grab x=650` は親 70 を足していない raw 値（絶対 canvas は 720）。
