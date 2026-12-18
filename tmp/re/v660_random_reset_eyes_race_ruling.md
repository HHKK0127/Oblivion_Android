id: v660
title: v660 裁定書 — chargen Random/Reset 本体・Main "Eyes" トグル・Race 説明文
claim: 実行本体**: Random = **0x5C9CD0**、Reset = **0x5C9C70** [確定(命令)]。
status: confirmed
kind: 裁定
targets: 0x5C9CD0, 0xB3B4C8, 0xFB4, 0x5C3440, 0x5C7BA0, 0x5C9C70, 0x5C9FC0, 0x5CCBE5, 0xB38FA0, 0xFA8, 0x521E40, 0x522230
evidence: 確定(命令), 部分確定, 未確定
created: 2026-11-23
split: none
claims:
  - {target: 0x579C10, status: hypothesis, text: "- 前提（v570 §4・再掲）: Random=`0x579C10(text=[0xB39450], yes=[0xB38CF8], no=[0xB38D00], flag=1, cb=0x5C9FC0)`＋flg `[0xB3B4C8]`／Reset=`0x579C10(text=[0xB39448], flag=1, cb=0x5C9F70)`＋flg `[0xB3B4C9]`"}
  - {target: 0x5C9FC0, status: hypothesis, text: "- Random の cb `0x5C9FC0`: `FindMenu(0x40C)` → base tile → `0x9832E6` → `call 0x578D70` → `cmp al,2` → **`jne` なら `[0xB3B4C8]=0` で ret、`==2` なら `0x5C9FFC: jmp 0x5C9CD0`**。"}
  - {target: 0x5C9F70, status: hypothesis, text: "- Reset の cb `0x5C9F70`: 同型で **`0x5C9FAC: jmp 0x5C9C70`**、失敗時 `[0xB3B4C9]=0`。"}
  - {target: 0x5C9CD0, status: hypothesis, text: "- **実行本体**: Random = **`0x5C9CD0`**、Reset = **`0x5C9C70`** `[確定(命令)]`。"}
  - {target: 005CC200, status: hypothesis, text: "- どちらも `FUN_005CC200` からも直接呼ばれる（`0x5CCBE5`→`0x5C9CD0`、`0x5CCCC8`→`0x5C9C70`）。"}
  - {target: 0x5C9CD0, status: hypothesis, text: "- **訂正**: `docs/chargen_ui_spec.md` §10.2 が `0x5C9CD0` を「commit」と記述していたのは**誤り**。`0x5C9CD0` = **Random 本体**。commit（確定→適用）は `0x5C28F0`（confirmed 経路）。"}
  - {target: 0x5C9CD0, status: hypothesis, text: "- **Random 本体（187 命令, `0x5C9CD0..0x5C9F54`）が push する trait 即値は `0xFB1`（user3）のみ**。`SetFloat(tile,0xFB1,…)` は 6 回＝ **2 つの tile へ各 3 回**（`0x5C9E2C/0x5C9E40/0x5C9E52` と `0x5C9F0B/0x5C9F1F/0x5C9F31`）。"}
  - {target: 0x5C3440, status: hypothesis, text: "- tile は `0x5C3440(pane名,tile名)` の**名前引き**（`0x5C9E0A`, `0x5C9EE9`）。pane 名 `[0xB38F70]`、tile 名 `[0xB38F98]`/`[0xB38FA0]`（実行時ポインタ）。"}
  - {target: 0xFB5, status: hypothesis, text: "- **顔モーフ軸（`0xFB5`=user7 等）への直接書込は無い**。軸の値は actor 側 API（後述）が持つ。"}
  - {target: 0x5C9C70, status: hypothesis, text: "- **Reset 本体（`0x5C9C70..0x5C9CCE`）は trait を書かない**: `0x521E40(player actor)` → `0x5C91E0(base)` → `0x5C7BA0(base, 0)`。"}
  - {target: 0x521E40, status: hypothesis, text: "- Reset 本体に **0.5 固定値も軸別テーブルも無い**。`0x521E40` が actor の外見リセットを行う（内部で `0x5528F0` / `0x552880` / `0x5538D0` を呼ぶ）。"}
  - {target: 0x5C7BA0, status: hypothesis, text: "- その後 `0x5C7BA0(base, 0)` が toggles/lists を再充填する（race 一覧もここで再構築）。"}
  - {target: 0x5528F0, status: hypothesis, text: "- → **既定値の実体は actor の外見データ側**。軸別テーブルの有無は `0x5528F0`/`0x5538D0` の解析が必要 → **V-660-A1 [未確定]**。"}
  - {target: 0x553B30, status: hypothesis, text: "- Random 本体は `0x553B30`（→ `0x6EDD30`）と `0x522230` から値を取る。"}
  - {target: 0x6EDD30, status: hypothesis, text: "- `0x6EDD30`: `cmp ebp,5` / `cmp ebx,2` / `cmp esi,2` で範囲検査（違反で push 0xbb/0xbc/0xbd）、`cmp byte [edi],0` → `fldz`。＝**顔モーフ accessor**であって乱数生成器ではない。"}
  - {target: 0x522230, status: hypothesis, text: "- `0x522230`: `0x519D20(actor)` の結果で **`[0xA53954]`(-2.0f)** か **`[0xA379B4]`(2.0f)** を返す。"}
  - {target: 0x880, status: hypothesis, text: "- `[esi+0x880] = (v - 15.0) / 50.0`（`[0xA492F0]`=**15.0**, `[0xA3F3D0]`=**50.0**）"}
  - {target: 0x884, status: hypothesis, text: "- `[esi+0x884] = (v - (-2.0)) * 0.25 * [esp+0x2c] + 0.0`（`[0xA3F400]`=**-2.0**, `[0xA3C770]`=**0.25**, `[0xA2FC68]`=**0.0**）"}
  - {target: 0x578D70, status: hypothesis, text: "- cb は `0x578D70()` の戻りが 2 以外なら **フラグ（`[0xB3B4C8]`/`[0xB3B4C9]`）を 0 にクリアして ret**し、**本体へ jmp しない**。"}
  - {target: 0x578D70, status: hypothesis, text: "- コールバックの判定は **`0x578D70()==2` → Yes**（`cmp al,2`）。→ **「2 = Yes」はコールバック側の規約**であり、ボタン id そのものではない。"}
  - {target: 0xB39450, status: hypothesis, text: "- text 文字列（`[0xB39450]`/`[0xB39448]`/`[0xB38CF8]`/`[0xB38D00]`）は **実行時ポインタ**でファイルからは読めない → **v570 §4 の記載を正典**とする `[部分確定]`。"}
  - {target: 005CC200, status: hypothesis, text: "- `FUN_005CC200` が arg1(ebx) と**即値**比較するのは **`0x5A`(90) / `0xA`(10) / `0x62`(98) の 3 つのみ**（probe 全走査）。"}
  - {target: 0xFA8, status: hypothesis, text: "- それ以外は **「クリック要素の id を、各 pane の特定 tile の `0xFA8`(id) と比較する」ブロック列**で処理される（`mov eax,[0xB38Fxx]` → `push 0xFA8` → `0x5C3440`/`0x5C3110` → `0x588BD0`(GetFloat) → `fucompp` → `jp <next>`）。"}
  - {target: 0x5CC8BA, status: hypothesis, text: "### B.1 `0x5CC8BA` ブロックは **Random ボタン** `[確定(命令)]`"}
  - {target: 0x5CC8BA, status: hypothesis, text: "- `0x5CC8BA`: tile（pane `[0xB38FF0]`, tile `[0xB38F80]`）の `0xFA8` と arg1 を比較。"}
  - {target: 0xB3B4C8, status: hypothesis, text: "- 一致時: `[0xB3B4C8]==0` なら **`0x579C10(text=[0xB39450], yes=[0xB38CF8], no=[0xB38D00], flag=1, cb=0x5C9FC0)` を表示**し `[0xB3B4C8]=1`（`0x5CC966`）。"}
  - {target: 0xB3B4C8, status: hypothesis, text: "- `[0xB3B4C8]!=0` なら **`jmp 0x5CCBE5`**＝`call 0x5C9CD0`（**Random 本体**）。"}
  - {target: 0x5CCBE5, status: hypothesis, text: "- → **`0x5CCBE5` は「フラグ済み→本体実行」の経路**。Random の実行は「初回クリック→ダイアログ→cb `0x5C9FC0`→`0x5C9CD0`」または「フラグ済み→`0x5CCBE5`→`0x5C9CD0`」の 2 経路。"}
  - {target: 005CC200, status: hypothesis, text: "- `FUN_005CC200` 内の `push 0xFA8` は **51 サイト**（probe `D:\\re\\v662_probe.py`、EXIT=0）。内訳（全分類）:"}
  - {target: 0x5C3110, status: hypothesis, text: "- **chain の現在ページ判定 19**（`0x5C3110` 名前引き）: `0x5CC285`(Main) … `0x5CC7D2`(NoseTex)。"}
  - {target: 0x5CC984, status: hypothesis, text: "- **chain の commit 先 3**（`jnp` 先・paneX の id を読む）: `0x5CC984`(→Tone) / `0x5CC9C9`(→Shape) / `0x5CCA0E`(→Face)。"}
  - {target: 0x5CC82E, status: hypothesis, text: "- **chain 末尾（Main 復帰）1**: `0x5CC82E`（`0x5CC816` で `SetFloat(race_button_done,0xFB3,1.0)` → 現在ページ=Main）。"}
  - {target: 0x5CCCD8, status: hypothesis, text: "- **family の tab 26**: `0x5CCCD8` … `0x5CD93C`。"}
  - {target: 0x5CC8BF, status: hypothesis, text: "- **Random 1**（`0x5CC8BF`）/ **Reset 1**（`0x5CCC21`）。"}
  - {target: 0x5C3440, status: hypothesis, text: "- **family（`0x5C3440(paneName, tileName)`、`eax`=pane 名 / `edx`=tile 名）は 28 サイト**。Main pane `[0xB38F70]` と組むのは **Age`[0xB38F98]` / Face`[0xB38F80]` / Hair`[0xB38F88]` / Race`[0xB38F78]` の 4 つのみ**（builder Main 要素 = button Race/Face/Hair + toggle Eyes`[0xB38F90]` + slider Age`[0xB38F98]`/Complexion`[0xB38FA0]`、`0x5CA491`…`0x5CA582`）。→ **(Main, Eyes) も (Main, Complexion) も存在しない** `[確定(命令)(negative)]`。"}
  - {target: 0xB38F90, status: hypothesis, text: "- **HandleClick 内の名前参照** `[確定(命令)]`: `[0xB38F90]`(Eyes) は **`0x5CC4A5`（chain の Eyes ページ判定）と `0x5CD3FC`/`0x5CD459`（family の (Shape, Eyes) tile）のみ**。`[0xB38FA0]`(Complexion) は **0 件**。"}
  - {target: 0x5CD991, status: hypothesis, text: "- **family 全不一致の挙動** `[確定(命令)]`: 最後の family guard（Tone/NoseTex、`0x5CD991`）は不一致で **`0x5CDA11`（SEH epilogue + `ret 8`）へ = 何もせず return**。**「Main 復帰」ではない**（Main 復帰は chain=`arg1==90` の末尾 `0x5CC816` のみ）。"}
  - {target: 0x5CA60B, status: hypothesis, text: "- Race ページの Text（builder 生成サイト `0x5CA60B`）の string は **`[0xB38FB0]`**（実行時ポインタ）。"}
  - {target: 0x5C7BA0, status: hypothesis, text: "- **`0x5C7BA0` は RACE の `DESC` サブレコードを読む**（`0x5C81E5: push 0x43534544`＝ASCII **\"DESC\"**、`ecx=[ebp+0x24]+0x24` のメソッド `[[ebp+0x24]+0x10]` を呼ぶ）。取得結果は **`0xFB4`(user6) へ `SetString`**（`0x5C8205`/`0x5C8236` の 2 サイト、`push 0xFB4`）。**DESC が無い場合のフォールバックは `0xA36430` = `\" \"`（空白 1 文字）**。"}
  - {target: 0xFB4, status: hypothesis, text: "- したがって **`0xFB4`(user6) は「項目の表示名」と「説明文本体」の両方**に使われる（tile ごとに違う）。v283 の「sRaceDescription→0xFB4」は本文明側と整合する。"}
  - {target: 0x5CA60B, status: hypothesis, text: "- 見出し \"Race Description\"（`sRaceDescription` GMST）は別（builder が `0x5CA60B` で `[0xB38FB0]` を text の string に入れる）。"}
  - {target: 0x5C3440, status: hypothesis, text: "- → **残**: 説明文を受ける tile の特定（`0x5C3440` に渡る `[0xB38F78]`/tile#10 の実名）と、見出し/本体の最終的な割当 → **V-660-C1 [部分確定]（DESC の書手と trait は判明）**。"}
  - {target: 0x521E40, status: hypothesis, text: "| V-660-A1 | Reset の既定値の実体（actor 外見データ／軸別テーブルの有無）＝`0x521E40`→`0x5528F0`/`0x5538D0` | `[未確定]` |"}
  - {target: 0x5273A0, status: hypothesis, text: "| V-660-A2 | Random の乱数源と分布（`0x5273A0`/`0x553B30`/`0x522230` のどれが発生源か） | `[未確定]` |"}
  - {target: 0xB38FA0, status: hypothesis, text: "| V-660-B1 | **close（v662）**。Main \"Eyes\" トグル（id 204）／Complexion スライダー（id 207）は **family に無く、HandleClick にハンドラも無い**（`[0xB38FA0]` は HandleClick 内 0 参照）→ クリックしても何も起きない。family 全不一致は `0x5CDA11`（epilogue）で return（Main 復帰ではない） | `[確定(命令)(negative)]` |"}
  - {target: 0x43534544, status: hypothesis, text: "| V-660-C1 | Race 説明文本体の供給元。**DESC サブレコード（`0x43534544`）を `0x5C7BA0` が読み `0xFB4`(user6) へ SetString**（フォールバック `\" \"`=`0xA36430`）まで判明。残は受ける tile の実名と見出し/本体の割当 | `[部分確定]` |"}
  - {target: 0x5C9CD0, status: hypothesis, text: "- `docs/chargen_ui_spec.md` §10.2 の「commit `0x5C9CD0`」を訂正: **`0x5C9CD0` = Random 本体**（commit は `0x5C28F0`）。"}
値表: claims.tsv#36113-36159, targets.tsv

# v660 裁定書 — chargen Random/Reset 本体・Main "Eyes" トグル・Race 説明文

- 対象: `Oblivion.exe` v1.2.0416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）
- probe: `D:\re\v660_probe.py`（**EXIT=0**）／補助 `D:\re\v660_1.py`〜`v660_4.py`
- 依頼元: 作製レーン（port #96）。ai-todo **#175 / #176 / #177**
- 前提（v570 §4・再掲）: Random=`0x579C10(text=[0xB39450], yes=[0xB38CF8], no=[0xB38D00], flag=1, cb=0x5C9FC0)`＋flg `[0xB3B4C8]`／Reset=`0x579C10(text=[0xB39448], flag=1, cb=0x5C9F70)`＋flg `[0xB3B4C9]`

---

## A. Random / Reset 実行本体（#175）

### A.0 同定 `[確定(命令)]`

- Random の cb `0x5C9FC0`: `FindMenu(0x40C)` → base tile → `0x9832E6` → `call 0x578D70` → `cmp al,2` → **`jne` なら `[0xB3B4C8]=0` で ret、`==2` なら `0x5C9FFC: jmp 0x5C9CD0`**。
- Reset の cb `0x5C9F70`: 同型で **`0x5C9FAC: jmp 0x5C9C70`**、失敗時 `[0xB3B4C9]=0`。
- **実行本体**: Random = **`0x5C9CD0`**、Reset = **`0x5C9C70`** `[確定(命令)]`。
- どちらも `FUN_005CC200` からも直接呼ばれる（`0x5CCBE5`→`0x5C9CD0`、`0x5CCCC8`→`0x5C9C70`）。
- **訂正**: `docs/chargen_ui_spec.md` §10.2 が `0x5C9CD0` を「commit」と記述していたのは**誤り**。`0x5C9CD0` = **Random 本体**。commit（確定→適用）は `0x5C28F0`（confirmed 経路）。

### A.1 触る trait の列挙 `[確定(命令)]`

- **Random 本体（187 命令, `0x5C9CD0..0x5C9F54`）が push する trait 即値は `0xFB1`（user3）のみ**。`SetFloat(tile,0xFB1,…)` は 6 回＝ **2 つの tile へ各 3 回**（`0x5C9E2C/0x5C9E40/0x5C9E52` と `0x5C9F0B/0x5C9F1F/0x5C9F31`）。
- tile は `0x5C3440(pane名,tile名)` の**名前引き**（`0x5C9E0A`, `0x5C9EE9`）。pane 名 `[0xB38F70]`、tile 名 `[0xB38F98]`/`[0xB38FA0]`（実行時ポインタ）。
- **顔モーフ軸（`0xFB5`=user7 等）への直接書込は無い**。軸の値は actor 側 API（後述）が持つ。
- **Reset 本体（`0x5C9C70..0x5C9CCE`）は trait を書かない**: `0x521E40(player actor)` → `0x5C91E0(base)` → `0x5C7BA0(base, 0)`。

### A.2 Reset が戻す「既定値」の実体 `[部分確定]`

- Reset 本体に **0.5 固定値も軸別テーブルも無い**。`0x521E40` が actor の外見リセットを行う（内部で `0x5528F0` / `0x552880` / `0x5538D0` を呼ぶ）。
- その後 `0x5C7BA0(base, 0)` が toggles/lists を再充填する（race 一覧もここで再構築）。
- → **既定値の実体は actor の外見データ側**。軸別テーブルの有無は `0x5528F0`/`0x5538D0` の解析が必要 → **V-660-A1 [未確定]**。

### A.3 乱数源とスケール `[部分確定]`

- Random 本体は `0x553B30`（→ `0x6EDD30`）と `0x522230` から値を取る。
- `0x6EDD30`: `cmp ebp,5` / `cmp ebx,2` / `cmp esi,2` で範囲検査（違反で push 0xbb/0xbc/0xbd）、`cmp byte [edi],0` → `fldz`。＝**顔モーフ accessor**であって乱数生成器ではない。
- `0x522230`: `0x519D20(actor)` の結果で **`[0xA53954]`(-2.0f)** か **`[0xA379B4]`(2.0f)** を返す。
- **スケール（実測定数）**:
  - `[esi+0x880] = (v - 15.0) / 50.0`（`[0xA492F0]`=**15.0**, `[0xA3F3D0]`=**50.0**）
  - `[esi+0x884] = (v - (-2.0)) * 0.25 * [esp+0x2c] + 0.0`（`[0xA3F400]`=**-2.0**, `[0xA3C770]`=**0.25**, `[0xA2FC68]`=**0.0**）
- → **乱数そのものの発生源・分布（一様か軸別か）は未同定** → **V-660-A2 [未確定]**。

### A.4 終端の再確認ループとキャンセル不変 `[確定(命令)]`

- cb は `0x578D70()` の戻りが 2 以外なら **フラグ（`[0xB3B4C8]`/`[0xB3B4C9]`）を 0 にクリアして ret**し、**本体へ jmp しない**。
- → **キャンセル時は本体（trait 書込）に到達しない＝状態は不変** `[確定(命令)]`。

### A.5 ダイアログのボタン id と文字列 `[部分確定]`

- `FUN_00579C10` = `message_menu.xml` の汎用ダイアログ。ボタンは `button_1..button_10` = **id 4..13**（`button_1` id 4, `button_2` id 5, … , `button_10` id 13）。各ボタンの `<string>` = `parent().string`。
- コールバックの判定は **`0x578D70()==2` → Yes**（`cmp al,2`）。→ **「2 = Yes」はコールバック側の規約**であり、ボタン id そのものではない。
- text 文字列（`[0xB39450]`/`[0xB39448]`/`[0xB38CF8]`/`[0xB38D00]`）は **実行時ポインタ**でファイルからは読めない → **v570 §4 の記載を正典**とする `[部分確定]`。

---

## B. Main ページの Toggle "Eyes"（#176 / V-610-A1）

### B.0 `FUN_005CC200` の id 分岐 `[確定(命令)]`

- `FUN_005CC200` が arg1(ebx) と**即値**比較するのは **`0x5A`(90) / `0xA`(10) / `0x62`(98) の 3 つのみ**（probe 全走査）。
- それ以外は **「クリック要素の id を、各 pane の特定 tile の `0xFA8`(id) と比較する」ブロック列**で処理される（`mov eax,[0xB38Fxx]` → `push 0xFA8` → `0x5C3440`/`0x5C3110` → `0x588BD0`(GetFloat) → `fucompp` → `jp <next>`）。

### B.1 `0x5CC8BA` ブロックは **Random ボタン** `[確定(命令)]`

- `0x5CC8BA`: tile（pane `[0xB38FF0]`, tile `[0xB38F80]`）の `0xFA8` と arg1 を比較。
- 一致時: `[0xB3B4C8]==0` なら **`0x579C10(text=[0xB39450], yes=[0xB38CF8], no=[0xB38D00], flag=1, cb=0x5C9FC0)` を表示**し `[0xB3B4C8]=1`（`0x5CC966`）。
- `[0xB3B4C8]!=0` なら **`jmp 0x5CCBE5`**＝`call 0x5C9CD0`（**Random 本体**）。
- → **`0x5CCBE5` は「フラグ済み→本体実行」の経路**。Random の実行は「初回クリック→ダイアログ→cb `0x5C9FC0`→`0x5C9CD0`」または「フラグ済み→`0x5CCBE5`→`0x5C9CD0`」の 2 経路。

### B.2 "Eyes" トグルは **family に無い**＝クリック無効 `[確定(命令)(negative)]`（v662）

- `FUN_005CC200` 内の `push 0xFA8` は **51 サイト**（probe `D:\re\v662_probe.py`、EXIT=0）。内訳（全分類）:
  - **chain の現在ページ判定 19**（`0x5C3110` 名前引き）: `0x5CC285`(Main) … `0x5CC7D2`(NoseTex)。
  - **chain の commit 先 3**（`jnp` 先・paneX の id を読む）: `0x5CC984`(→Tone) / `0x5CC9C9`(→Shape) / `0x5CCA0E`(→Face)。
  - **chain 末尾（Main 復帰）1**: `0x5CC82E`（`0x5CC816` で `SetFloat(race_button_done,0xFB3,1.0)` → 現在ページ=Main）。
  - **family の tab 26**: `0x5CCCD8` … `0x5CD93C`。
  - **Random 1**（`0x5CC8BF`）/ **Reset 1**（`0x5CCC21`）。
  - → **51 = 19 + 3 + 1 + 26 + 1 + 1**。spec §6.3 の family「28」= **26 tab + Random + Reset** なので、`chain(19)+family(28)=47`、残り **4 = chain 末尾 1 + chain commit 3**。
- **family（`0x5C3440(paneName, tileName)`、`eax`=pane 名 / `edx`=tile 名）は 28 サイト**。Main pane `[0xB38F70]` と組むのは **Age`[0xB38F98]` / Face`[0xB38F80]` / Hair`[0xB38F88]` / Race`[0xB38F78]` の 4 つのみ**（builder Main 要素 = button Race/Face/Hair + toggle Eyes`[0xB38F90]` + slider Age`[0xB38F98]`/Complexion`[0xB38FA0]`、`0x5CA491`…`0x5CA582`）。→ **(Main, Eyes) も (Main, Complexion) も存在しない** `[確定(命令)(negative)]`。
- **HandleClick 内の名前参照** `[確定(命令)]`: `[0xB38F90]`(Eyes) は **`0x5CC4A5`（chain の Eyes ページ判定）と `0x5CD3FC`/`0x5CD459`（family の (Shape, Eyes) tile）のみ**。`[0xB38FA0]`(Complexion) は **0 件**。
- **family 全不一致の挙動** `[確定(命令)]`: 最後の family guard（Tone/NoseTex、`0x5CD991`）は不一致で **`0x5CDA11`（SEH epilogue + `ret 8`）へ = 何もせず return**。**「Main 復帰」ではない**（Main 復帰は chain=`arg1==90` の末尾 `0x5CC816` のみ）。
- → **Main の Eyes トグル（id 204）と Complexion スライダー（id 207）は family に無く、メニュー側ハンドラも無い＝no menu handler (v662)**。**204 は toggle なので値の反転は widget 側の責務、207 は slider でドラッグによる値変更が正常**（HandleClick の不在とは独立）。**V-660-B1 は close**（「Eyes ブロック」は存在しない）。

---

## C. Race ページ説明文本体の供給元（#177）`[部分確定]`

- Race ページの Text（builder 生成サイト `0x5CA60B`）の string は **`[0xB38FB0]`**（実行時ポインタ）。
- **`0x5C7BA0` は RACE の `DESC` サブレコードを読む**（`0x5C81E5: push 0x43534544`＝ASCII **"DESC"**、`ecx=[ebp+0x24]+0x24` のメソッド `[[ebp+0x24]+0x10]` を呼ぶ）。取得結果は **`0xFB4`(user6) へ `SetString`**（`0x5C8205`/`0x5C8236` の 2 サイト、`push 0xFB4`）。**DESC が無い場合のフォールバックは `0xA36430` = `" "`（空白 1 文字）**。
- したがって **`0xFB4`(user6) は「項目の表示名」と「説明文本体」の両方**に使われる（tile ごとに違う）。v283 の「sRaceDescription→0xFB4」は本文明側と整合する。
- 見出し "Race Description"（`sRaceDescription` GMST）は別（builder が `0x5CA60B` で `[0xB38FB0]` を text の string に入れる）。
- → **残**: 説明文を受ける tile の特定（`0x5C3440` に渡る `[0xB38F78]`/tile#10 の実名）と、見出し/本体の最終的な割当 → **V-660-C1 [部分確定]（DESC の書手と trait は判明）**。

---

## 残点

| ID | 内容 | 状態 |
|---|---|---|
| V-660-A1 | Reset の既定値の実体（actor 外見データ／軸別テーブルの有無）＝`0x521E40`→`0x5528F0`/`0x5538D0` | `[未確定]` |
| V-660-A2 | Random の乱数源と分布（`0x5273A0`/`0x553B30`/`0x522230` のどれが発生源か） | `[未確定]` |
| V-660-B1 | **close（v662）**。Main "Eyes" トグル（id 204）／Complexion スライダー（id 207）は **family に無く、HandleClick にハンドラも無い**（`[0xB38FA0]` は HandleClick 内 0 参照）→ クリックしても何も起きない。family 全不一致は `0x5CDA11`（epilogue）で return（Main 復帰ではない） | `[確定(命令)(negative)]` |
| V-660-C1 | Race 説明文本体の供給元。**DESC サブレコード（`0x43534544`）を `0x5C7BA0` が読み `0xFB4`(user6) へ SetString**（フォールバック `" "`=`0xA36430`）まで判明。残は受ける tile の実名と見出し/本体の割当 | `[部分確定]` |

## D. port への含意（v662）

- `RaceSexPanel::FAMILY`（28）と `docs/chargen_ui_spec.md` §6.3 は **原作 family と集合一致**（26 tab + Random + Reset）。**`static_assert(28)` は正しい**（29 行目は存在しない）。
- `RaceSexPanel::handleClick(204/207)` は family 不一致で `return false`。renderer（`renderer.cpp:8255`）は戻り値を無視するので **何も起きない**＝原作に忠実。
- **推測実装は不要**: Main の Eyes トグル／Complexion スライダーは原作でも**メニュー側ハンドラ無し（no menu handler）**。204 の toggle 値反転は widget 側、207 は slider ドラッグが正常（`handleClick` が何もしないのは正しい）。

## spec 訂正

- `docs/chargen_ui_spec.md` §10.2 の「commit `0x5C9CD0`」を訂正: **`0x5C9CD0` = Random 本体**（commit は `0x5C28F0`）。
- §6.3 の family は「各タブボタンの遷移」ではなく **toggles/sliders も含む 26 要素 + Random/Reset**。**Main の Eyes トグル（204）と Complexion スライダー（207）は family に無く、クリック無反応**（v662）。
- §10.6 の V-660-B1 は close（「Eyes ブロック」は存在しない）。
