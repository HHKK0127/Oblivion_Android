# #288 + #304 エミュレータ受入記録（device: emulator、実機未実施）

状態（2026-12-19）:
- **#304**: エミュレータで機能受入 3/3 一致。**実機未実施**。判定の対象を `emulator-5554` に限定する。
- **#288 FaceGen**: **エミュレータでも受入未実施**。実行時 EGM 切替手段が未実装で、before/after の撮影方式が runbook §3.2 の裁定待ちのため、Vajhira の撮影を行っていない。

この記録は実機受入の代替ではない。実機 `G0011K0602760BPN` での受入は未実施であり、`docs/evidence/288/acceptance_runbook.md` の手順で別途行う。

## 1. 環境と対象 APK

- 証跡: `docs/evidence/288/emulator_acceptance/00_env.txt`、`install_apk.txt`、`obliviondata_md5.txt`
- device: `emulator-5554` / model `sdk_gphone64_x86_64` / Android 14 / ABI `x86_64`
- 画面: `wm size` `Physical size: 1920x1200`、`wm density` `Physical density: 240`
- 設定: `user_rotation=0`、`accelerometer_rotation=1`、`screen_off_timeout=2147483647`、`hide_error_dialogs=1`（runbook 期待の `null` と不一致。由来の候補は #306 の設定手順 `docs/evidence/306/real_gpu_report.txt:63` の `settings put global hide_error_dialogs 1` だが、エミュレータで誰が設定したかは未確認。受入中は変更していない）
- insets 一次資料: 同 `00_env.txt`（ROTATION_0 `configInsets=[0,36][0,90]`）
- 対象 HEAD: `e76504f1`（#304 console isEquippable 事前チェック修正入り）
- APK 同一性（ホスト = 端末 `base.apk`）:
  - size `148353823`
  - md5 `426a6a108020146b20f309610704a391`
  - sha256 `08a47170ca323f517d39898a4241ec72a737e1094791485561be0690c5385e76`
  - versionCode `1000` / versionName `0.1.0`
- データ: `/sdcard/OblivionData` 18 件、全 md5 がホスト Steam Data と一致（`obliviondata_md5.txt`）。復元後のアプリ内 `files/data` は 18 件・5.1G。

## 2. 実行した run の区分

| run | pm clear の証跡 | files/data 復元 | 記録状態 |
|---|---|---|---|
| run1 | 開始前の `pm clear` 証跡なし | 実施 | 予備（ログ取得範囲が不完全。3 run 一致の判定に含めない） |
| run2 | あり（files/data 0 件確認） | あり（18 件） | 完全 run 1/3 |
| run3 | あり（files/data 0 件確認） | あり（18 件・5.1G） | 完全 run 2/3 |
| run4 | あり（files/data 0 件確認） | あり（18 件・5.1G） | 完全 run 3/3 |

- `pm clear` は `files/data` を消す。各完全 run は起動後に Debug → `GAME DATA` → `Select Steam Data Folder` → `/sdcard/OblivionData` → `USE THIS FOLDER` → `ALLOW` → コピー完了 18 件 → `Restart App (Load Data)` → New → chargen → Done → 確認 Yes → OK で HUD へ到達した。
- run2 の復元ログは `docs/evidence/288/emulator_acceptance/run2/logcat_restore_load.txt`（`[OK] Loaded BSA:` 17 件、`Loaded ESM from file:` 1 件）。run3 は復元確認の `files/data` 18 件・5.1G と ESM ロード行はあるが、BSA 17 件のログ行は logcat バッファ都合で残っていない。run4 は同 17 件 + ESM 1 件。
- 記録容量削減のため、巨大な生 logcat は受入に関係する行（EquipmentManager / Console / Inventory / BSA ロード / 致命的エラー）の抜粋へ置換した。各ステップのログとスクショは `run2/`・`run3/`・`run4/` に残る。

## 3. #304 受入結果（device: emulator）

正典: `tmp/re/v1006_304_design.md`、`tmp/re/v1008_304_residual.md`、`docs/evidence/288/acceptance_runbook.md` §4〜§5。

### 3.1 console 経路（run2/3/4 完全一致）

対象 ARMO:
- A = `0x0004967B`（decimal `300667`）`Weaponbane Cuirass`、BMDT `0x8004`
- B = `0x00049673`（decimal `300659`）`Mountaineer's Shield`、BMDT `0xA000`

3 run の EquipmentManager ログ（タイムスタンプと PID を除くと 3/3 同一。`docs/evidence/288/emulator_acceptance/run_consistency.txt`）:

```text
equip id=0x0004967B mask=0x8004 occupied=0x8004 equipped=1 replaced=0x00000000
equip id=0x00049673 mask=0xA000 occupied=0xA000 equipped=1 replaced=0x0004967B
unequip id=0x00049673 mask=0xA000 occupied=0x0000 equipped=0
equip id=0x00049673 mask=0xA000 occupied=0xA000 equipped=1 replaced=0x00000000
equip id=0x0004967B mask=0x8004 occupied=0x8004 equipped=1 replaced=0x00049673
unequip id=0x0004967B mask=0x8004 occupied=0x0000 equipped=0
```

陰性対照（3 run 同一）:

```text
console equip failed: id=999999999 reason=unknown item
console equip failed: id=3 reason=unknown item
console equip failed: id=2001 reason=not equippable
```

- BMDT 不変: 全ログで A `mask=0x8004`、B `mask=0xA000` のまま変わりなし。
- 陰性対照後に potion 行の追加はなし。
- 証跡: 各 run の `console_openmenu.txt`、`console_equip_A.txt`、`console_equip_B.txt`、`console_unequip.txt`、`console_reverse.txt`、`console_reverse_unequip.txt`、`console_neg_unknown.txt`、`console_neg_id3.txt`、`console_neg_potion2001.txt` とスクリーンショット `20_304_console_before.png` 〜 `26_304_console_negative_potion2001.png`。

### 3.2 UIInventoryPanel 経路（run2/3/4 完全一致）

- A 行（`(900,764)`）を 2 回タップ → A equip（`replaced=0x00000000`）。`31_304_ui_equip_A.png`（armorRating 12、A 行マーカー）。
- B 行（`(900,865)`）を 2 回タップ → B が A を置換（`replaced=0x0004967B`）。`32_304_ui_equip_B_replaces_A.png`（armorRating 15）。
- B 行再タップ → B unequip（`occupied=0x0000 equipped=0`）。`33_304_ui_unequip_B.png`。
- 逆順: B 1 回 → A 2 回 → B equip（`replaced=0x00000000`）→ A が B を置換（`replaced=0x00049673`）。`34_304_ui_reverse_A_replaces_B.png`。
- A 行再タップ → A unequip（`id=0x0004967B occupied=0x0000 equipped=0`）。`35_304_ui_reverse_unequip_A.png`。
- スクロール後の potion 行（`(900,663)`）を 2 回タップ → EquipmentManager ログなし、マーカーなし、選択ハイライトのみ。`36_304_ui_scrolled_potions.png` / `37_304_ui_potion_non_equippable.png`。
- console 経路と UI 経路の最終状態（id / mask / occupied / equipped / replaced の系列）は 3/3 で一致した。

### 3.3 画面差分（3 run の符号一致）

`docs/evidence/288/emulator_acceptance/pixel_compare_304.txt`。
Inventory panel の行領域 `(420,880)-(1540,1010)`（145,600 画素）を比較。閾値はチャンネル差 > 8。

| run | before→A（diff_gt8） | before→B（diff_gt8） | A→B（diff_gt8） |
|---|---|---|---|
| run2 | 890 | 33532 | 33033 |
| run3 | 803 | 33073 | 32661 |
| run4 | 957 | 33406 | 32840 |

- 3 run とも「before→A は小さい（装備マーカーと armorRating の変化）」「before→B / A→B は大きい（行の位置・値・マーカーの変化）」で符号と桁が一致。
- 参考: run2 と run4 の A 画像同士の平均絶対チャンネル差 0.264（最大 9）。run2 と run3 は 3.245（最大 74、run3 の背景・フレームレート表示差による）。

## 4. #288 FaceGen 受入結果（未実施）

- **実施していない**: 実行時に EGM / 係数を切り替える手段が無く、runbook §3.2 の before/after 方式（baseline 利用か初回再訪ショットか）のユーザー裁定待ちのため。Vajhira の撮影、`facegen head:` ログ確認、body 5 部位の退行比較は未実施。
- host 受入の既知期待値は既存どおり: 実 NIF 1501 頂点へ Vajhira RACE+NPC を適用した v0 変位 `[-0.140104, 0.164535, 0.136399] ±1e-4`、NPC 単独 `[-0.064614, 0.033996, 0.002723]`。
- 実機・エミュレータとも、この節が埋まるまで #288 を完了扱いにしない。

## 5. 停止条件の判定

| 条件 | 結果 | 根拠 |
|---|---|---|
| APK md5 不一致 | 該当なし | ホスト・端末とも `426a6a108020146b20f309610704a391`（`install_apk.txt`） |
| データ 18 件未満 | 該当なし | `/sdcard/OblivionData` 18 件・md5 全一致、各 run 復元後 `files/data` 18 件 |
| console と UI の結果不一致 | 該当なし | run2/3/4 の 15 ログ行がタグ・値とも 3/3 同一（`run_consistency.txt`） |
| BMDT 書換 | 該当なし | 全ログで `mask=0x8004` / `mask=0xA000` 不変 |
| 3 run で再現しない | 該当なし | run2/3/4 の完全 3 run が同一系列・同一符号 |
| エミュレータが落ちる | 該当なし（受入操作中） | 保存した受入ログ（抜粋）に Fatal / ANR / プロセス終了なし。生 logcat 全件の ANR 集計は行っていない（#306/#313 の領域）。なお run2 の復元ログに emulator GL ドライバの `GL error 0x501` が 2 行あるが、これも本受入の判定に混ぜない |

## 6. runbook との差分（実測）

- §4 step 6 の `equip 3` は Health Potion の実 ID ではない。実測は `equip 3` → `unknown item`、`equip 2001` → `not equippable`。runbook の「Health Potion で not equippable」は `2001` で確認した。
- §6 の復元ログ期待は `[BSA] Loaded:` だが、実機ログ形式は `[OK] Loaded BSA: <name>`（17 件）。この形式で確認した。
- §1 の `hide_error_dialogs` 期待 `null` に対し、エミュレータは `1`。由来の候補は #306 の設定手順（`docs/evidence/306/real_gpu_report.txt:63`）だが、エミュレータでの設定者は未確認。受入中は変更していない。
- 記録ファイル名は runbook §4 の例と一部異なる（unequip を `23_304_console_unequip.png`、逆順を `24_...` / `24b_...` に分けて保存）。
- runbook の「エミュレータ代用禁止」に従い、本記録は実機受入ではなく device: emulator の機能検証として扱う。

## 7. 証跡一覧

- 環境・APK・データ: `docs/evidence/288/emulator_acceptance/00_env.txt`、`install_apk.txt`、`obliviondata_md5.txt`
- 3 run 一致: `docs/evidence/288/emulator_acceptance/run_consistency.txt`
- 画面差分: `docs/evidence/288/emulator_acceptance/pixel_compare_304.txt`
- 各 run: `docs/evidence/288/emulator_acceptance/run1/`（予備）、`run2/`、`run3/`、`run4/`
- 実機用 runbook: `docs/evidence/288/acceptance_runbook.md`
