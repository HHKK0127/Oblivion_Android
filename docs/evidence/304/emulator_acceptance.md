# #304 エミュレータ受入記録（device: emulator、実機未実施）

状態（2026-12-19）: **エミュレータで機能受入 3/3 一致。実機 `G0011K0602760BPN` は未実施**。
対象 APK は `e76504f1`（md5 `426a6a108020146b20f309610704a391`、size `148353823`）。
詳細・全証跡の一覧は `docs/evidence/288/emulator_acceptance.md` と `docs/evidence/288/emulator_acceptance/` を参照。本書は #304 の判定に必要な範囲を抜き出した記録である。

## 1. 対象と前提

- 環境: `emulator-5554`（`sdk_gphone64_x86_64`、Android 14、`x86_64`、`wm size 1920x1200`、density 240、rotation 0）。証跡 `docs/evidence/288/emulator_acceptance/00_env.txt`。
- データ: `/sdcard/OblivionData` 18 件・md5 全一致。各完全 run の開始前に `pm clear` し、`files/data` が 0 件であることを確認してから 18 件を復元した。
- 完全 run は `run2` / `run3` / `run4` の 3 本。`run1` は開始前の `pm clear` 証跡とログ取得が不完全なため、3 run 一致の判定から除外した予備記録。
- 正典: `tmp/re/v1006_304_design.md`、`tmp/re/v1008_304_residual.md`、`docs/evidence/288/acceptance_runbook.md` §4〜§6。

## 2. 受入 ARMO と期待値

- A = `0x0004967B`（decimal `300667`）`Weaponbane Cuirass`、BMDT `0x8004`（UpperBody + Tail）
- B = `0x00049673`（decimal `300659`）`Mountaineer's Shield`、BMDT `0xA000`（Shield + Tail）
- 両者は Tail(15) を共有するため、後者の装備で前者の全 slot が解除される。

## 3. 結果

### 3.1 console 経路

3 run とも次の 6 行が同一（タイムスタンプ・PID を除く。`docs/evidence/288/emulator_acceptance/run_consistency.txt`）:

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

- 非装備 item の grid 追加なし（`equip 2001` 後の画面 `26_304_console_negative_potion2001.png`）。
- BMDT は全ログで `mask=0x8004` / `mask=0xA000` のまま不変。

### 3.2 UIInventoryPanel 経路

- A 行 2 回タップで A equip（`replaced=0x00000000`）。
- B 行 2 回タップで B が A を置換（`replaced=0x0004967B`）。
- B 行再タップで B unequip（`occupied=0x0000 equipped=0`）。
- 逆順 B → A でも B equip（`replaced=0x00000000`）→ A が B を置換（`replaced=0x00049673`）、A 再タップで `unequip id=0x0004967B ... occupied=0x0000 equipped=0`。
- potion 行（非装備）の 2 回タップでは EquipmentManager ログなし・マーカーなし（選択ハイライトのみ）。
- console 経路と同じ系列が 3/3 で得られ、console と UI の結果の割れはない。

### 3.3 画面差分（3 run の符号一致）

行領域 `(420,880)-(1540,1010)`（145,600 画素、チャンネル差 > 8 の画素数）:

| run | before→A | before→B | A→B |
|---|---|---|---|
| run2 | 890 | 33532 | 33033 |
| run3 | 803 | 33073 | 32661 |
| run4 | 957 | 33406 | 32840 |

3 run とも before→A は小さく（マーカー・armorRating の変化）、before→B / A→B は大きい（行内容の置換）。証跡 `docs/evidence/288/emulator_acceptance/pixel_compare_304.txt`。

## 4. 停止条件

| 条件 | 結果 |
|---|---|
| APK md5 不一致 | 該当なし（ホスト・端末一致） |
| データ 18 件未満 | 該当なし（18 件） |
| console と UI の不一致 | 該当なし（3/3 同一） |
| BMDT 書換 | 該当なし（mask 不変） |
| 3 run で再現しない | 該当なし（run2/3/4 一致） |
| エミュレータが落ちる | 該当なし（保存ログに Fatal / ANR / 終了なし。run2 復元ログの `GL error 0x501` は #306/#313 領域として判定に混ぜない） |

## 5. 未確認・実機への引き継ぎ

- 実機 `G0011K0602760BPN` での受入は未実施。同一 APK（`e76504f1`、md5 `426a6a108020146b20f309610704a391`）で `docs/evidence/288/acceptance_runbook.md` を実施する。
- runbook との差分: `equip 3` は実測 `unknown item`、Health Potion の非装備確認は `equip 2001`（`not equippable`）。復元ログ形式は `[OK] Loaded BSA:`。`hide_error_dialogs` は runbook 期待 `null` に対しエミュレータで `1`（由来の候補は #306 の設定手順 `docs/evidence/306/real_gpu_report.txt:63`、エミュレータでの設定者は未確認、受入中は未変更）。
- 残差（v1008 の既知事項）: `replaced=` は複数衝突時は最後の 1 件のみ、UI 再タップは従来の選択解除を置換、`0x41DF40`/`0x45A500` は未実装。
