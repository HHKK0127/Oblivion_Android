# #288 + #304 実機受入 runbook（端末 G0011K0602760BPN）

対象端末: `G0011K0602760BPN`（KFMAWI / 実 GPU）。
対象 HEAD: `e76504f1`（#304 console isEquippable 事前チェック修正入り）。
APK: `C:\Users\hiroki.kogarumai\tmp_head_build\app\build\outputs\apk\debug\app-debug.apk`
APK md5: `426a6a108020146b20f309610704a391`（size 148353823 / sha256 `08a47170ca323f517d39898a4241ec72a737e1094791485561be0690c5385e76`）— 記録は `docs/evidence/288/ndk_build_head.log`。
結果記録先: `docs/evidence/288/real_device_acceptance.md`（本 runbook は手順書であり、受入結果は別ファイル）。

正典: `tmp/re/v1007_288_design.md`（#288 最小受入）、`tmp/re/v1006_304_design.md` と `tmp/re/v1008_304_residual.md`（#304 受入条件）。
エミュレータ代用禁止。端末未接続のまま実施しない。一部だけ実施して完了としない。

## 0. 共通コマンドと保存先

```bash
ADB=/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe
SERIAL=G0011K0602760BPN
PKG=com.example.oblivion
OUT=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/docs/evidence/288/acceptance
mkdir -p "$OUT"
```

- 端末接続確認: `"$ADB" devices` に `$SERIAL device` が出ること。出なければ停止。
- 実機操作前後で画面寸法・inset の一次資料を保存（AGENTS 規約）:

```bash
"$ADB" -s "$SERIAL" shell wm size > "$OUT/00_wm_size_before.txt"
"$ADB" -s "$SERIAL" shell dumpsys window | grep -i inset > "$OUT/00_inset_before.txt"
"$ADB" -s "$SERIAL" shell settings get global hide_error_dialogs > "$OUT/00_hide_error_dialogs.txt"
```

- 停止条件: APK md5 不一致 / `0x501`・Fatal・ANR / console と UI で結果が割れる / BMDT 書換 / 3 run で再現しない / 端末切断。

## 1. 事前確認

```bash
"$ADB" -s "$SERIAL" shell ls -1 /sdcard/OblivionData | wc -l   # 期待: 18
"$ADB" -s "$SERIAL" shell ls -1 /sdcard/OblivionData > "$OUT/01_sdcard_obliviondata.txt"
"$ADB" -s "$SERIAL" shell df -h /data /sdcard > "$OUT/01_df.txt"
"$ADB" -s "$SERIAL" shell settings get system user_rotation > "$OUT/01_rotation_before.txt"
"$ADB" -s "$SERIAL" shell settings get system accelerometer_rotation >> "$OUT/01_rotation_before.txt"
```

- `/sdcard/OblivionData` の件数を記録（期待 18）。欠落があれば停止して報告（再転送は 5.1 GB なので勝手に始めない）。
- `files/data` の存在は初回起動／データコピー後に確認:

```bash
"$ADB" -s "$SERIAL" shell run-as "$PKG" sh -c 'ls -1 files/data 2>/dev/null | wc -l' > "$OUT/01_files_data_count.txt"
```

- 期待 18。`files/data` が空なら（`pm clear` 後など）Debug → `GAME DATA` → `Select Steam Data Folder` → `/sdcard/OblivionData` → コピー完了 → `Restart App (Load Data)` で復元する（`docs/evidence/306/runbook.md` の手順）。
- `hide_error_dialogs` が `null` であること（記録は `00_hide_error_dialogs.txt`）。`1` になっていれば受入前に理由を確認する。
- 画面サイズ・rotation・inset を記録。検証中に変更する場合は元値を保持し、最後に戻す。

## 2. APK インストールと同一性確認

```bash
"$ADB" -s "$SERIAL" install -r -t 'C:\Users\hiroki.kogarumai\tmp_head_build\app\build\outputs\apk\debug\app-debug.apk'
"$ADB" -s "$SERIAL" shell pm path "$PKG"
```

- `pm path` の APK パスについて `adb shell md5sum <path>` を取り、ホスト APK の md5 と一致することを記録（`docs/evidence/306/apk_install.log` と同じ方法）。
- 一致しなければ停止。端末の APK md5・versionCode/versionName（`dumpsys package`）を `real_device_acceptance.md` に残す。
- インストール後は `pm clear` せず、まず下記 3 run の手順で 1 run 分を実施する（3 run 目までは各 run の開始時に `pm clear`）。

## 3. #288 FaceGen 受入（v1007 最小受入単位）

対象: Vajhira（NPC_ `0x0001EC5D`、Khajiit、FNAM `0x5B54`、ACHR `0x00026B57`、Tamriel cell `(10,2)`、pos `(43155.5, 10455.9, 4296.0)`）。
対照: Hunting Tail（ACHR `0x0009823C` / NPC_ `0x00098295`、Argonian）。
対象メッシュ: `meshes/characters/khajiit/headkhajiit.nif`（NIF `V=1501`、EGM `headkhajiit.egm` `V=1820 / S=50 / A=30 / ver=2001060901`、TRI `V=1501 / K=319 / T=2608 / Md=35 / Ms=6`）。

### 3.1 到達とカメラ

1. `pm clear` 後の初回起動（またはデータ復元後）は New → chargen（Race/Face/Hair/Eyes/Age/Complexion）→ Done → 確認 Yes で HUD へ。
2. Console を開く（`D` → `Debug Console`、`docs/agent/device_testing.md` の座標）。以下を入力して Enter:
   - `settime 12`
   - `show1stperson`
   - `teleportcell 10 2`
   - `moverel 148 616`
3. 屋外 Tamriel (10,2) で Vajhira の顔が正面中央に来るよう、`moverel` の微調整・視点移動で構図を決める。同一 run 内・run 間で同じ構図を使う。
4. logcat を取得（推奨: 画面操作前から末尾まで `adb -s "$SERIAL" logcat --pid=<pid> -v time` をファイルへ）。`Renderer` タグの DEBUG が必要なら `setprop log.tag.Renderer DEBUG`（終了後 `""` に戻す）。

### 3.2 撮影（before / after）

**実装に EGM／係数を実行時に切り替える手段は無い**（#288 骨格は常時 EGM 適用。v1007 §3 の「EGM 無効化」用トグルは未実装）。したがって:

- **before**: `docs/evidence/293` / `docs/evidence/306/baseline_npc_10_2.png` と同一の画面条件（cell 10,2、屋外、同一カメラ・同一 HUD 状態）で、head が描画されていない既存 baseline を使う。条件が一致しない場合は、同一視点の再訪で得た 1 回目のスクショを before とし、条件差を `real_device_acceptance.md` に明記する（勝手に before 扱いしない）。
- **after**: 現行 HEAD（Vajhira の RACE+NPC 係数で EGM 適用済み）の同一構図スクショ。同一視点への再訪でもう 1 枚撮り、after 同士の再現性（差分画素・目視）を確認する。
- 撮影は `adb exec-out` を使わず必ずファイルへ: `"$ADB" -s "$SERIAL" exec-out screencap -p > "$OUT/10_288_after.png"`（PNG 破損を避けるため端末側 `/sdcard/...` 経由 + `adb pull` でも可）。画面スリープ時は `KEYCODE_WAKEUP` で起こしてから撮る。
- logcat で `facegen head: mesh=1501 egm=1820 modes=80 applied_verts=1501 changed_verts=<N> max_delta=<D> path=meshes/characters/khajiit/headkhajiit.nif` を確認し、`changed_verts > 0` を記録。`mesh`/`egm`/`modes`/`applied_verts` が期待値と一致しない場合は停止。
- 画面差分: `10_288_after.png` と before（baseline）から顔領域を crop し、差分画素数・平均輝度差を記録。after 再訪画像同士の差分も記録。数値は `real_device_acceptance.md` に残す。

### 3.3 body 5 部位の退行確認

- #293/#306 と同じ領域比較: cell (10,2) の body 5 部位（RACE body MODL + GMST upper/lower/hand/foot と Tail）を同じカメラ・同じ frame 条件で撮り、`docs/evidence/306/baseline_npc_10_2.png` の body 領域と crop 比較する。
- 顔領域を除く body 領域で差分が 0 近傍（または説明可能な差のみ）であることを数値と目視で確認。顔の追加で body が見えなくなった・欠けた場合は FAIL。
- Host 受入の既知期待値（再確認用）: 実 NIF 1501 頂点に Vajhira RACE+NPC を適用した v0 変位 `[-0.140104, 0.164535, 0.136399] ±1e-4`、NPC 単独 `[-0.064614, 0.033996, 0.002723]`。host テストは commit `f5dbf6ba` 以降で固定済み。

## 4. #304 受入（console 経路）

正典 v1006 §5.3 / v1008 §1.4。受入 ARMO:
- A = `0x0004967B`（decimal `300667`）`Weaponbane Cuirass`、BMDT low16 `0x8004`（bit2 UpperBody + bit15 Tail）。
- B = `0x00049673`（decimal `300659`）`Mountaineer's Shield`、BMDT low16 `0xA000`（bit13 Shield + bit15 Tail）。
- 両者は Tail(15) を共有 → 後者が前者を全 slot 解除して置換する。
- 注意: console の `equip`/`unequip` は**原作 console に無い検証用入口**で、script 関数 `0x10EE`/`0x10EF`（handler `0x5162B0`/`0x5164C0`）相当の中核を呼ぶ。ログの `replaced=` は複数衝突時は最後の 1 件のみ（残差）なので、全解除は `occupied` と `equipped=` サイズ、および次の log で確認する。

1. Console で `openmenu inventory`（または Debug Console から）を送り、inventory panel を表示。初期状態（marker なし）を撮る: `20_304_console_before.png`。
2. `equip 300667` を送る。logcat 期待:
   - `EquipmentManager: equip id=0x0004967B mask=0x8004 occupied=0x8004 equipped=1 replaced=0x00000000`
   - `console equip failed` が出ないこと。UI 再表示で A 行の装備マーカー、armorRating が A の defense に変化。
3. `equip 300659` を送る。期待:
   - `equip id=0x00049673 mask=0xA000 occupied=0xA000 equipped=1 replaced=0x0004967B`
   - `getAllEquipped().size()==1`、A が slot {2,15} から消え B のみ {13,15}、armorRating は B 単体 defense（合計でない）。
   - 撮影 `21_304_console_B_replaces_A.png`（A marker 消滅、B marker）。
4. `unequip 15`（または `unequip 13`）を送る。期待:
   - `unequip id=0x00049673 mask=0xA000 occupied=0x0000 equipped=0`
   - armorRating=0、marker 全消滅。撮影 `22_304_console_unequip.png`。
5. 逆順も 1 回: `equip 300659` → `equip 300667`（B→A 置換、`replaced=0x00049673`、occupied=0x8004 equipped=1）→ `unequip 2`（A 全 slot 解除、occupied=0x0000）。ログ・撮影 `23_304_console_reverse.png`。
6. 陰性対照（console）:
   - `equip 999999999`（存在しない ID）→ `Failed to equip item 999999999`・状態変化なし・grid 変化なし。
   - `equip 3`（Health Potion、非装備 item）→ `console equip failed: id=3 reason=not equippable` が 1 行出て `Failed to equip item 3`、`InventoryGrid` に追加されない（panel 行が増えない）。#304 事前チェック修正 `e76504f1` の実機確認点。
7. BMDT 不変: 上記ログの `mask=0x8004` / `mask=0xA000` が装備後も変わらず、host test `304 stored item keeps BMDT after equip`（ArmorBipedTests 89/89）と整合すること。on-device で BMDT が書き換わった兆候（mask 変化）があれば FAIL。

## 5. #304 受入（UIInventoryPanel 経路）

1. 同じ run で A/B を `InventoryGrid` に表示させる（console `equip` で追加済みの A/B が panel に出る。出ない場合は `openmenu inventory` を開き直す / ページ切替）。
2. 撮影 `30_304_ui_before.png`（marker なし・armorRating=0 の状態から開始するには、console で A/B を入れた後に `unequip` して未装備の行を作る）。
3. A の行を 1 回タップ → 選択、続けてもう 1 回タップ（再タップ）で equip/unequip トグル（v1006 §5.4 の操作）。A 行 tap 後:
   - logcat に `equip id=0x0004967B mask=0x8004 occupied=0x8004 equipped=1 replaced=0x00000000`、A 行 marker、armorRating=A defense。撮影 `31_304_ui_equip_A.png`。
4. B 行を再タップで equip → A が消え B のみ。logcat に `equip id=0x00049673 mask=0xA000 occupied=0xA000 equipped=1 replaced=0x0004967B`。撮影 `32_304_ui_equip_B_replaces_A.png`。
5. B 行を再タップで unequip（または A 行で逆順も 1 回）→ `unequip id=0x00049673 mask=0xA000 occupied=0x0000 equipped=0`、marker 全消滅・armorRating=0。撮影 `33_304_ui_unequip_B.png`。
6. console 経路と同じ最終状態（occupied 16-bit、`getAllEquipped().size()`、marker/armorRating）になることを logcat とスクショで比較する。console と UI で結果が割れたら停止。
7. 空行・非装備行（potion）の再タップでは equip されない（既存選択解除の挙動変更は残差、verifier 記録済み）。非装備行で marker が出ないことを確認。

## 6. 3 run 再現性と pm clear

- 各 run の最初に `"$ADB" -s "$SERIAL" shell pm clear "$PKG"` を実行する。
- **pm clear は `files/data` を消す**: 起動後、`/sdcard/OblivionData` から `files/data` を復元する（Debug → `GAME DATA` → `Select Steam Data Folder` → `/sdcard/OblivionData` → コピー完了 → `Restart App`）。復元後に `files/data` の件数 18 と logcat の `[BSA] Loaded:` を確認してから受入を開始する。復元できない場合は停止。
- 各 run で 3〜5 を実施し、run 番号付きで保存（例: `run1/10_288_after.png`, `run1/20_304_console_before.png`, `run2/...`）。logcat も run ごとに `run1/logcat.txt` 等で保存。
- 3 run とも same log values（`mask`, `occupied`, `equipped`, `replaced`）と same 画面差分の符号を示すこと。3/3 で一致しない場合は FAIL。

## 7. 後始末（必須）

検証前の元値を `00_*` / `01_*` に記録したうえで、終了時に:

```bash
"$ADB" -s "$SERIAL" shell wm size reset
"$ADB" -s "$SERIAL" shell settings put system user_rotation 0
"$ADB" -s "$SERIAL" shell settings put system accelerometer_rotation <元の値>
"$ADB" -s "$SERIAL" shell settings put system screen_off_timeout <元の値>
"$ADB" -s "$SERIAL" shell settings delete global hide_error_dialogs   # 元が null の場合のみ。変更していたら元へ戻す
```

- 検証時に無効化した GMS/Play/検索/ランチャー等のパッケージを `pm enable` で元に戻し、`lmkd` を起動、`am force-stop "$PKG"` を実行（`docs/evidence/306/runbook.md` の手順に合わせる）。
- `setprop log.tag.Renderer ""` などで設定した log level を戻す。
- 元値が分からない設定は推測で上書きせず「変更した」と `real_device_acceptance.md` に残す。
- 一時コピー・スクショ・log は `docs/evidence/288/acceptance/` に残し、端末上の一時ファイルを片付ける。

## 8. 結果記録テンプレート（`real_device_acceptance.md` に記載）

- 実機: serial / model / Android / 解像度・density / 実装日 / APK md5（ホスト・端末一致）
- 各 run: `pm clear` 有無、files/data 復元、#288 before/after（差分画素・`facegen head` log 行）、body 領域差分、#304 console ログ（A/B/A→B/unequip/逆順/陰性対照）、#304 UI ログと console 比較
- 停止条件ヒット有無と根拠（0x501/Fatal/ANR 件数、md5、BMDT）
- 未確認・残差（#304 の RTTI cast コメント、replaced 最後の 1 件、UI 再タップ挙動、0x41DF40/0x45A500、#304 受入後の NDK ビルドは本 APK が HEAD e76504f1 のため既に包含）
