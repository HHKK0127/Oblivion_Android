id: v717
title: v717 — 名前欄（race_name / id=10）の入力と検証（採番 v717 / 効くチケット: #224 / t#021）
claim: [Ghidra:不可] = list_instances = instances 0。全根拠 capstone ＋ 既存裁定 ＋ XML。
status: confirmed
kind: 確定
targets: 0x5CCA77, 0xB39440, 0xFDE, 0xB38660, 0xB38668, 0xB39438, 0x579c10, 0x57DE00, 0x5ccbb7, 0x170, 0x57D2D0, 0x5801CA
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-18
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）＋ `docs/chargen_ui_spec.md`（#181）。"}
  - {target: 0xA4, status: hypothesis, text: "- 先行: `v352_chargen_name_ruling.md`（commit 先 `[obj+0xA4]`・3 経路・Done 検証 `0x5CCA77`）、`docs/chargen_ui_spec.md` §425-429（editor レイアウト・幅 clamp・#181 実装）、`v709`（`[0xB39440]` 保存名）。"}
  - {target: 0x8EC, status: hypothesis, text: "- 名前欄の入力は **内蔵テキスト editor**（`[menu+0x8EC]`、`FUN_005c4e40` の `FUN_0057fe70()` が生成、spec §425）。フィールド: `[0]`=active / `+4`=caret / `+8`=bool / **`+0xC`=許容描画幅** / `+0x14`=justify / `+0x18`=入力文字列（`{data,+0x1C:u16 len,+0x1E:u16 cap}`）/ `+0x20`=表示文字列。"}
  - {target: 00580120, status: hypothesis, text: "- UI ミラー: `FUN_00580120(editor)` が `+0x18` を **caret 付き表示文字列**にして `+0x20` へ、その data を返す（`0x5C30C0` が `SetString(race_name, 0xFDE, …)`）。"}
  - {target: 0057ff50, status: hypothesis, text: "- 入力挿入ハンドラ **`FUN_0057ff50(editor, key)`**: 挿入候補を組んだ後 `0x5800B9 call 0x57DE00`（幅フィット判定）を通し、**通ったときだけ受理**（超える keystroke は捨てる）。"}
  - {target: 0057de06, status: hypothesis, text: "0057de06  call 0x576a30          ; フォント/計量コンテキスト取得"}
  - {target: 0057de30, status: hypothesis, text: "0057de30  call 0x5739c0          ; 文字列の描画幅を測る"}
  - {target: 0057de39, status: hypothesis, text: "0057de39  call 0x9828c0          ; float -> int"}
  - {target: 0057de40, status: hypothesis, text: "0057de40  cmp  eax, [esi+0xc]    ; 幅 vs editor+0xC"}
  - {target: 0057de44, status: hypothesis, text: "0057de44  setle cl               ; 幅 <= editor+0xC  -> 1"}
  - {target: 0xC, status: hypothesis, text: "→ **受理条件 = `width(str) <= editor+0xC`**。"}
  - {target: 0xC, status: hypothesis, text: "- `editor+0xC` = `f2i(GetFloat(race_name, 0xFD4=wrapwidth)) − 5` = **425 − 5 = 420 px**（spec §428、`FUN_00583dd0`）。XML に **`maxlength` は無い**。→ **文字数上限は無く、描画幅 420 px が実効上限**。"}
  - {target: 0057de00, status: hypothesis, text: "- **幅 420 = テキスト fit 述語と同値の共有**: `v679`（wrap 規則）の **fit 述語 `FUN_0057de00` が使う `renderer+0xc` = 420（= `wrapwidth` 425 − 5）** と、名前欄の `editor+0xC` = 420 は**同じ値**。→ 名前欄の入力 clamp と `<text>` の折返し/fit は**同じ「wrapwidth − 5」幅を共有**する（片方だけ変えると不整合）。`[確定(命令)]`"}
  - {target: 0x5CCA77, status: hypothesis, text: "- **Done 検証（`0x5CCA77`）に幅チェックは無い**（幅 clamp は入力時のみ）。`[確定(命令)]`"}
  - {target: 0x7F, status: hypothesis, text: "### 3. カーソル（caret）= **`0x7F`** `[確定(命令)]`"}
  - {target: 00580120, status: hypothesis, text: "- `FUN_00580120`（表示文字列生成）に **`0x5801CA add bl, 0x7f`** → 表示文字列 `+0x20` の末尾に **caret 文字 `0x7F`** を付ける（Oblivion フォントでブロック caret として描画）。`[確定(命令)]`（spec §427-429 と一致）。"}
  - {target: 0x20, status: hypothesis, text: "- caret は**表示専用**（`+0x20` のみ。入力 `+0x18` と幅測定には入らない）。`[確定(命令)]`"}
  - {target: 005cc200, status: hypothesis, text: "- Done 検証 `FUN_005cc200` @ `0x5CCA77`（probe1/2 実読）:"}
  - {target: 0xFDE, status: hypothesis, text: "- `strlen(GetString(0xFDE))` を算出。長さ 0 なら全スペース走査をスキップ。"}
  - {target: 0x5CCAAD, status: hypothesis, text: "- 各文字を **`0x5CCAAD cmp byte [eax+edi], 0x20`（スペース）** と比較。**非スペース文字が 1 つでもあれば flag2=0**。"}
  - {target: 0x5CCA77, status: hypothesis, text: "- Done 検証 `0x5CCA77` の分岐:"}
  - {target: 005ccafe, status: hypothesis, text: "005ccafe  je 0x5ccbb7      ; strcmp(name, [0xB39440]) == 0  -> 拒否"}
  - {target: 005ccb08, status: hypothesis, text: "005ccb08  jne 0x5ccbb7     ; flag2 != 0（全スペース/空）   -> 拒否"}
  - {target: 005ccb0e, status: hypothesis, text: "005ccb0e  ...              ; 受理"}
  - {target: 0xB39440, status: hypothesis, text: "- `strcmp` 相手 `[0xB39440]` は v709 で「常に空（書き手 0 件）」→ `strcmp==0` は実質「**name が空**」。"}
  - {target: 0x5CCBB7, status: hypothesis, text: "- 拒否パス `0x5CCBB7`: `0x579c10(arg1=[0xB39438], arg2=0, arg3=1, arg4=[0xB38CF0], arg5=0)`（メッセージボックス）。"}
  - {target: 0xB39438, status: hypothesis, text: "- **`[0xB39438]` = \"You must first enter a valid name.\"**。根拠: static init `0x9F7B10`: `push 0xA63AD0`（= `sNoNameCharacter` 実文字列）`; push 0xA63ABC; mov ecx,0xB39438; call 0x419A70`（文字列 ctor）。`0xA63AD0` = `\"You must first enter a valid name.\"`（実読）。"}
  - {target: 0x5CCB0E, status: hypothesis, text: "- 受理パス `0x5CCB0E`〜（probe4 実読）:"}
  - {target: 0x5CCB26, status: hypothesis, text: "- `0x5CCB26 call 0x5E32F0` → `add eax,0x18` → `[eax+4]` = **プレイヤー名（TESFullName）**。"}
  - {target: 0x5CCB3C, status: hypothesis, text: "- `0x5CCB3C mov al,[ecx]`（先頭文字）を **`0x61 a`/`0x65 e`/`0x69 i`/`0x6f o`/`0x75 u`/`0x41 A`/`0x45 E`/`0x49 I`/`0x4F O`/`0x55 U`** と比較（**母音判定**）。"}
  - {target: 0xB38668, status: hypothesis, text: "- 母音 → `mov eax,[0xB38668]`、非母音 → `mov eax,[0xB38660]`。→ **\"an\"/\"a\"（冠詞）を使った確認**（`\"%s %s?\"` 系）。"}
  - {target: 0xB38660, status: hypothesis, text: "- `[0xB38660]`/`[0xB38668]` は静的像では未初期化ポインタ（runtime 充填）→ 実文字列は **未確認** `[部分確定]`。"}
  - {target: 0x5C30C0, status: hypothesis, text: "- `0x5C30C0`（commit 本体、3 経路 id=10 / Done(90) / focus-lost `0x5C3DD0` の共通）:"}
  - {target: 0x58CED0, status: hypothesis, text: "- `0x58CED0([this+0x30], 0xFDE, editor表示文字列)` → **UI ミラー**。"}
  - {target: 0xB333C4, status: hypothesis, text: "- `g_thePlayer[0xB333C4] → vtbl+0x170 → lea ecx,[edi+0xA4] → 0x4028D0` → **`[obj+0xA4]`（TESFullName.name BSString）へ書込**（v352 §2）。"}
  - {target: 0xA4, status: hypothesis, text: "- → 名前の保存先は **`player data obj +0xA4`**。UI は `0xFDE`。"}
  - {target: 0x57D2D0, status: hypothesis, text: "- editor は **race_name 要素の rect に配置**（`0x57D2D0`）。表示は caret 付き表示文字列（§3）。クリック直後は race_name も player 名も空（spec §427）。`[確定(命令)]`"}
  - {target: 0xC, status: hypothesis, text: "| 最大文字数 | **文字数上限なし**。実効上限 = **描画幅 `editor+0xC` = 420 px**（`0x57DE00` の `width<=+0xC`）。XML `maxlength` なし | `[確定(命令)]` §2 |"}
  - {target: 0x579c10, status: hypothesis, text: "| 拒否時の挙動 | 空 or 全スペース → メッセージボックス `0x579c10` で **\"You must first enter a valid name.\"**（`[0xB39438]`） | `[確定(命令)]` §5 |"}
  - {target: 0x5CCA77, status: hypothesis, text: "| 拒否判定 | Done 検証 `0x5CCA77`: `strcmp(name,[0xB39440])==0`（=空）または全スペース | `[確定(命令)]` §5 |"}
  - {target: 0xB38668, status: hypothesis, text: "| 受理時の挙動 | 先頭文字が母音 → `[0xB38668]` / 非母音 → `[0xB38660]`（\"an\"/\"a\" 候補）＋確認 | `[部分確定]` §6 |"}
  - {target: 0x20, status: hypothesis, text: "| カーソル描画 | 表示文字列 `+0x20` 末尾に **`0x7F`** を付与（`0x5801CA add bl,0x7f`）。表示専用 | `[確定(命令)]` §3 |"}
  - {target: 0x57D2D0, status: hypothesis, text: "| 入力中のレイアウト | editor を race_name rect に配置（`0x57D2D0`）、caret 付き表示 | `[確定(命令)]` §8 |"}
  - {target: 0x170, status: hypothesis, text: "| 確定後の書き込み先 | **`g_thePlayer → vtbl+0x170 → [obj+0xA4]`**（TESFullName.name）＋ UI `0xFDE` | `[確定(命令)]` §7 |"}
  - {target: 0x5CCA77, status: hypothesis, text: "- **N2（幅 clamp は入力時のみ）**: Done 検証 `0x5CCA77` に `0x57DE00` 呼びは無い。→ 「確定時に幅超過を弾く」仮説を否定 `[確定(命令)]` §2。"}
  - {target: 0x5CCA77, status: hypothesis, text: "- **N3（禁止文字リストは存在しない）**: `0x5CCA77` の文字走査は `cmp [eax+edi],0x20`（スペース）のみ。制御文字/記号の明示拒否は無い `[確定(命令)(negative)]` §4。"}
  - {target: 0x7F, status: hypothesis, text: "- **N4（caret は入力でない）**: `0x7F` は `FUN_00580120` が表示文字列 `+0x20` に付ける（入力 `+0x18` とは別）。→ caret は表示専用で、幅測定・保存対象ではない `[確定(命令)]` §3。"}
  - {target: 0xB38660, status: hypothesis, text: "- **U-1**: `[0xB38660]`/`[0xB38668]`（受理時の冠詞）の実文字列。静的像では未初期化ポインタ（runtime 充填）→ \"a\"/\"an\" は推定 `[部分確定]`。"}
  - {target: 0x5CCA77, status: hypothesis, text: "- **U-2**: Done 検証 `0x5CCA77` への分岐条件 `0x5CC2D0`（`0F 8B` jnp、`0x5CC2C7 fcomp`）の意味。`[esi+4]` と `0x5C3110` 戻りの **2 float 比較**（race/sex の変更判定系）だが対象未同定 `[未確定]`。"}
  - {target: 0xB39440, status: hypothesis, text: "- **U-3**: `[0xB39440]` が常に空か（v709 `[部分確定]`）。空なら §5 の「unchanged」は実質「空」。"}
  - {target: 0xC, status: hypothesis, text: "- **U-4**: `editor+0xC`（=420）を設定する `FUN_00583dd0` の `−5` の意味（spec §428 の「描画幅 clamp」）の一次確認 `[部分確定]`。"}
  - {target: 0x7F, status: hypothesis, text: "- 2026-12-08 起票。capstone probe 7 本（`v717_probe1..7`, EXIT=0）。GhidraMCP instances 0。最大長=描画幅 420 px（文字数でない）・caret=`0x7F`・拒否=空/全空白→メッセージ `0x579c10`・受理=母音で a/an。commit 先 `[obj+0xA4]` は v352、幅 clamp は spec §428（#181）と一致。"}
  - {target: 0x7F, status: hypothesis, text: "- 名前欄の入力制限は **「文字数」ではなく「描画幅 ≤ 420 canvas px」**（入力時のみ）。禁止文字は無く、空/全空白だけが確定時に弾かれる（メッセージ \"You must first enter a valid name.\"）。caret は表示専用 `0x7F`。保存先は `[obj+0xA4]`（TESFullName.name）。"}
値表: claims.tsv#38892-38944, targets.tsv

# v717 — 名前欄（race_name / id=10）の入力と検証（採番 v717 / 効くチケット: #224 / t#021）

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）＋ `docs/chargen_ui_spec.md`（#181）。
- 目的: 名前欄の **最大文字数・禁止文字・拒否時の挙動・カーソル描画・入力中のレイアウト変化・確定後の書き込み先**。陰性対照: 通る名前と通らない名前。
- 先行: `v352a_chargen_name_ruling.md`（commit 先 `[obj+0xA4]`・3 経路・Done 検証 `0x5CCA77`）、`docs/chargen_ui_spec.md` §425-429（editor レイアウト・幅 clamp・#181 実装）、`v709`（`[0xB39440]` 保存名）。
- 手法: capstone 5.0.7（`uv run --with capstone python`、probe `D:\re\v717_probe1..7.py`、全 EXIT=0、出力 `out\v717_probe*.txt`）。**読み取りのみ（コード変更なし）**。
- `[Ghidra:不可]` = `list_instances` = instances 0。全根拠 capstone ＋ 既存裁定 ＋ XML。
- 判定語彙: `[確定(命令)]` / `[確定(コード)]` / `[部分確定]` / `[未確定]`。範囲は半開区間。

---

## 事実

### 1. エディタの実体とレイアウト `[確定(命令)+コード]`

- 名前欄の入力は **内蔵テキスト editor**（`[menu+0x8EC]`、`FUN_005c4e40` の `FUN_0057fe70()` が生成、spec §425）。フィールド: `[0]`=active / `+4`=caret / `+8`=bool / **`+0xC`=許容描画幅** / `+0x14`=justify / `+0x18`=入力文字列（`{data,+0x1C:u16 len,+0x1E:u16 cap}`）/ `+0x20`=表示文字列。
- UI ミラー: `FUN_00580120(editor)` が `+0x18` を **caret 付き表示文字列**にして `+0x20` へ、その data を返す（`0x5C30C0` が `SetString(race_name, 0xFDE, …)`）。

### 2. 最大長 = **描画幅 clamp（文字数ではない）** `[確定(命令)]`

- 入力挿入ハンドラ **`FUN_0057ff50(editor, key)`**: 挿入候補を組んだ後 `0x5800B9 call 0x57DE00`（幅フィット判定）を通し、**通ったときだけ受理**（超える keystroke は捨てる）。
- 幅フィット **`FUN_0057de00(editor, str)`**（probe7 実読）:
  ```
  0057de06  call 0x576a30          ; フォント/計量コンテキスト取得
  0057de30  call 0x5739c0          ; 文字列の描画幅を測る
  0057de39  call 0x9828c0          ; float -> int
  0057de40  cmp  eax, [esi+0xc]    ; 幅 vs editor+0xC
  0057de44  setle cl               ; 幅 <= editor+0xC  -> 1
  ```
  → **受理条件 = `width(str) <= editor+0xC`**。
- `editor+0xC` = `f2i(GetFloat(race_name, 0xFD4=wrapwidth)) − 5` = **425 − 5 = 420 px**（spec §428、`FUN_00583dd0`）。XML に **`maxlength` は無い**。→ **文字数上限は無く、描画幅 420 px が実効上限**。
- **幅 420 = テキスト fit 述語と同値の共有**: `v679`（wrap 規則）の **fit 述語 `FUN_0057de00` が使う `renderer+0xc` = 420（= `wrapwidth` 425 − 5）** と、名前欄の `editor+0xC` = 420 は**同じ値**。→ 名前欄の入力 clamp と `<text>` の折返し/fit は**同じ「wrapwidth − 5」幅を共有**する（片方だけ変えると不整合）。`[確定(命令)]`
- **Done 検証（`0x5CCA77`）に幅チェックは無い**（幅 clamp は入力時のみ）。`[確定(命令)]`

### 3. カーソル（caret）= **`0x7F`** `[確定(命令)]`

- `FUN_00580120`（表示文字列生成）に **`0x5801CA add bl, 0x7f`** → 表示文字列 `+0x20` の末尾に **caret 文字 `0x7F`** を付ける（Oblivion フォントでブロック caret として描画）。`[確定(命令)]`（spec §427-429 と一致）。
- caret は**表示専用**（`+0x20` のみ。入力 `+0x18` と幅測定には入らない）。`[確定(命令)]`

### 4. 禁止文字 = **無し**（全スペースのみ拒否）`[確定(命令)(negative)]`

- Done 検証 `FUN_005cc200` @ `0x5CCA77`（probe1/2 実読）:
  - `strlen(GetString(0xFDE))` を算出。長さ 0 なら全スペース走査をスキップ。
  - 各文字を **`0x5CCAAD cmp byte [eax+edi], 0x20`（スペース）** と比較。**非スペース文字が 1 つでもあれば flag2=0**。
  - → **禁止文字リストは存在しない**。拒否は「空」または「全スペース」のみ。

### 5. 拒否時の挙動 `[確定(命令)]`

- Done 検証 `0x5CCA77` の分岐:
  ```
  005ccafe  je 0x5ccbb7      ; strcmp(name, [0xB39440]) == 0  -> 拒否
  005ccb08  jne 0x5ccbb7     ; flag2 != 0（全スペース/空）   -> 拒否
  005ccb0e  ...              ; 受理
  ```
  - `strcmp` 相手 `[0xB39440]` は v709 で「常に空（書き手 0 件）」→ `strcmp==0` は実質「**name が空**」。
  - → **拒否条件 = name が空 または 全スペース**。
- 拒否パス `0x5CCBB7`: `0x579c10(arg1=[0xB39438], arg2=0, arg3=1, arg4=[0xB38CF0], arg5=0)`（メッセージボックス）。
  - **`[0xB39438]` = "You must first enter a valid name."**。根拠: static init `0x9F7B10`: `push 0xA63AD0`（= `sNoNameCharacter` 実文字列）`; push 0xA63ABC; mov ecx,0xB39438; call 0x419A70`（文字列 ctor）。`0xA63AD0` = `"You must first enter a valid name."`（実読）。

### 6. 受理時の挙動 `[部分確定]`

- 受理パス `0x5CCB0E`〜（probe4 実読）:
  - `0x5CCB26 call 0x5E32F0` → `add eax,0x18` → `[eax+4]` = **プレイヤー名（TESFullName）**。
  - `0x5CCB3C mov al,[ecx]`（先頭文字）を **`0x61 a`/`0x65 e`/`0x69 i`/`0x6f o`/`0x75 u`/`0x41 A`/`0x45 E`/`0x49 I`/`0x4F O`/`0x55 U`** と比較（**母音判定**）。
  - 母音 → `mov eax,[0xB38668]`、非母音 → `mov eax,[0xB38660]`。→ **"an"/"a"（冠詞）を使った確認**（`"%s %s?"` 系）。
  - `[0xB38660]`/`[0xB38668]` は静的像では未初期化ポインタ（runtime 充填）→ 実文字列は **未確認** `[部分確定]`。

### 7. 確定後の書き込み先 `[確定(命令)]`

- `0x5C30C0`（commit 本体、3 経路 id=10 / Done(90) / focus-lost `0x5C3DD0` の共通）:
  - `0x58CED0([this+0x30], 0xFDE, editor表示文字列)` → **UI ミラー**。
  - `g_thePlayer[0xB333C4] → vtbl+0x170 → lea ecx,[edi+0xA4] → 0x4028D0` → **`[obj+0xA4]`（TESFullName.name BSString）へ書込**（v352 §2）。
  - → 名前の保存先は **`player data obj +0xA4`**。UI は `0xFDE`。

### 8. 入力中のレイアウト変化 `[確定(命令)]`

- editor は **race_name 要素の rect に配置**（`0x57D2D0`）。表示は caret 付き表示文字列（§3）。クリック直後は race_name も player 名も空（spec §427）。`[確定(命令)]`

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| 最大文字数 | **文字数上限なし**。実効上限 = **描画幅 `editor+0xC` = 420 px**（`0x57DE00` の `width<=+0xC`）。XML `maxlength` なし | `[確定(命令)]` §2 |
| 禁止文字 | **無し**（全スペースのみ拒否。他は制限なし） | `[確定(命令)(negative)]` §4 |
| 拒否時の挙動 | 空 or 全スペース → メッセージボックス `0x579c10` で **"You must first enter a valid name."**（`[0xB39438]`） | `[確定(命令)]` §5 |
| 拒否判定 | Done 検証 `0x5CCA77`: `strcmp(name,[0xB39440])==0`（=空）または全スペース | `[確定(命令)]` §5 |
| 受理時の挙動 | 先頭文字が母音 → `[0xB38668]` / 非母音 → `[0xB38660]`（"an"/"a" 候補）＋確認 | `[部分確定]` §6 |
| カーソル描画 | 表示文字列 `+0x20` 末尾に **`0x7F`** を付与（`0x5801CA add bl,0x7f`）。表示専用 | `[確定(命令)]` §3 |
| 入力中のレイアウト | editor を race_name rect に配置（`0x57D2D0`）、caret 付き表示 | `[確定(命令)]` §8 |
| 確定後の書き込み先 | **`g_thePlayer → vtbl+0x170 → [obj+0xA4]`**（TESFullName.name）＋ UI `0xFDE` | `[確定(命令)]` §7 |
| 幅 clamp のタイミング | **入力時のみ**（Done 検証に幅チェック無し） | `[確定(命令)]` §2 |

---

## 陰性対照

- **N1（通る名前 vs 通らない名前）**: **通らない** = 空文字（`strlen==0`）／全スペース（例 `"   "`）。**通る** = 非スペース文字を 1 つ以上含む（例 `"A"`, `"Bendu Olo"`）。→ 検証は「非スペース文字の存在」のみで、長さ・文字種は見ない `[確定(命令)]` §4/§5。
- **N2（幅 clamp は入力時のみ）**: Done 検証 `0x5CCA77` に `0x57DE00` 呼びは無い。→ 「確定時に幅超過を弾く」仮説を否定 `[確定(命令)]` §2。
- **N3（禁止文字リストは存在しない）**: `0x5CCA77` の文字走査は `cmp [eax+edi],0x20`（スペース）のみ。制御文字/記号の明示拒否は無い `[確定(命令)(negative)]` §4。
- **N4（caret は入力でない）**: `0x7F` は `FUN_00580120` が表示文字列 `+0x20` に付ける（入力 `+0x18` とは別）。→ caret は表示専用で、幅測定・保存対象ではない `[確定(命令)]` §3。

---

## 未確定

- **U-1**: `[0xB38660]`/`[0xB38668]`（受理時の冠詞）の実文字列。静的像では未初期化ポインタ（runtime 充填）→ "a"/"an" は推定 `[部分確定]`。
- **U-2**: Done 検証 `0x5CCA77` への分岐条件 `0x5CC2D0`（`0F 8B` jnp、`0x5CC2C7 fcomp`）の意味。`[esi+4]` と `0x5C3110` 戻りの **2 float 比較**（race/sex の変更判定系）だが対象未同定 `[未確定]`。
- **U-3**: `[0xB39440]` が常に空か（v709 `[部分確定]`）。空なら §5 の「unchanged」は実質「空」。
- **U-4**: `editor+0xC`（=420）を設定する `FUN_00583dd0` の `−5` の意味（spec §428 の「描画幅 clamp」）の一次確認 `[部分確定]`。

---

## 来歴

- 2026-12-08 起票。capstone probe 7 本（`v717_probe1..7`, EXIT=0）。GhidraMCP instances 0。最大長=描画幅 420 px（文字数でない）・caret=`0x7F`・拒否=空/全空白→メッセージ `0x579c10`・受理=母音で a/an。commit 先 `[obj+0xA4]` は v352、幅 clamp は spec §428（#181）と一致。
- 効くチケット: #224 / t#021。probe/out: `D:\re\v717_probe*.py`、`D:\re\out_v717_probe*.txt`。

### `#224` / `t#021` への含意

- 名前欄の入力制限は **「文字数」ではなく「描画幅 ≤ 420 canvas px」**（入力時のみ）。禁止文字は無く、空/全空白だけが確定時に弾かれる（メッセージ "You must first enter a valid name."）。caret は表示専用 `0x7F`。保存先は `[obj+0xA4]`（TESFullName.name）。
