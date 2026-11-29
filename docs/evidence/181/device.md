# #181 名前入力の実機確認 — race_name の arm / 空化 / poll / 幅ゲート / トグル

- **日付**: 2026-11-30（logcat は UTC、実行 15:00–15:26 = JST 00:00–00:26）
- **端末**: emulator-5554（`wm size` = Physical 1920x1200 / Override 1280x960、density 240、rotation 1）
- **APK**: `app/build/outputs/apk/debug/app-debug.apk` 234.0 MB、mtime `2026/11/29 23:39:44`
  （`git rev-parse HEAD` = `18c36283`。`libnative-lib.so` 3 ABI とも 23:36–23:39 でビルド開始より新 = 古い .so を積んでいない）
- **手順**: `tmp/dev_181.ps1`（表示条件を設定→APK 置換→logcat 取得→6 手順）。名前欄のタップは **(377, 131)**。
- **観測手段**: ラベルは GL 描画なので uiautomator で読めない。`adb shell screencap`（`>` はバイナリを壊すので pull 経路）で撮り、名前矩形
  `(184,117)-(570,145)` のインク画素と、切り出し画像の目視で判定した。
  ** EditText の中身は直接読めていない**（uiautomator は `console_input_sink` を階層に出さない。後述の「未確認」参照）。

## 手順と結果

| # | 操作 | 観測 | 結果 |
|---|---|---|---|
| 1 | New Game → chargen | log `Game started! Opening character creation`（**taps=2**）。ラベル = `Player`（切り出しで `yer` が見える） | **PASS** |
| 2 | 名前欄 (377,131) タップ | log `Character name input opened`、`dumpsys input_method` の `mInputShown=true`。ラベルは空に + **末尾に `_` のキャレットが描画**（`wide_step2-armed.png` で確認） | **PASS** |
| 3 | 空化の伝播 | タップ直後に `Boru` を打鍵 → ラベル = `Boru`（**`PlayerBoru` ではない**）。 EditText が空だったことが分かる | **PASS**（導出） |
| 4 | poll 経路 | 続けて `ta` を打鍵 → ラベル = `Boruta` + キャレット（`crop_step4-typed.png`）。打鍵が native を通りパネルへ届く | **PASS** |
| 5 | 幅超過 | `N`×120 を打鍵 → ラベルは **約 21 文字で頭打ち**（`Boruta`+`N`×15、`crop_step5-overlong.png`）。126 文字は描かれない。続けて `Z` を打鍵しても**ラベルが 1 ピクセルも伸びない**（ink 1605 / w=180 で同一）＝ 受理済みの頭打ちに達し、超過分が捨てられている | **PASS**（導出） |
| 6 | 名前欄を再タップ | log `Character name input closed`、`mInputShown=false`。**ラベルの名前は保持**され、**キャレットが消える**（`tail_step5`（armed）に `_` あり／`tail_step6`（disarmed）になし） | **PASS**（旧実装の FAIL＝トグル欠落の回帰確認） |

## 判定

| 条件 | 結果 |
|---|---|
| Step 1: New Game がクラッシュせず chargen が開く | ✓（タップ 2 回目で開いた。1 回目は ESM ロード中に消費された） |
| Step 2: タップでクリア＋キャレット＋IME | ✓（`opened` / `mInputShown=true` / `_` 描画） |
| Step 3: パネルの空化が EditText に伝播する | ✓（`Boru` が `Boru` として届いた＝空だった） |
| Step 4: 打鍵が poll を通りパネルへ届く | ✓（`Boruta`） |
| Step 5: 幅超過の拒否と EditText の切り詰め | ✓（頭打ち＋`Z` が入らない。ただし EditText 本体は未直接観測） |
| Step 6: 再タップで非アクティブ化（クリアしない） | ✓（`closed` / 名前保持 / キャレット消滅） |

## 実行中の事故（再現手順に効く）

1. **別レーンの `adb install` が実行を殺した**: 1 回目の run で `14:50:45 ActivityManager: Force stopping com.example.oblivion ... installPackageLI` → `Killing 32481 ... due to installPackageLI`（`lastUpdateTime=2026-11-29 14:50:45` UTC = 当方の APK ビルド 23:39:44 JST の後）。APK 置換は相手の run を殺すので、並行実施は要調整。
2. **表示条件が別レーンで reset された**: run 中に `user_rotation` が 0 になっていた（`newgame.sh` の cleanup が `wm size reset` するため）。ドライバは条件を設定し直してから検査するようにした。
3. **ESM ロード中の New Game は先送りされる**: 15:08 の run で `Menu selection: New Game` は出たが `Game started!` が出ず、`Title screen active ... titleStarted=0` のまま 5 分経過。`Loaded Oblivion.esm (async, accepted esm size=277504985)` を**待ってから**タップする必要がある（修正後 taps=2 で開いた）。
4. **PowerShell の `>` は PNG を壊す**: `adb exec-out screencap -p > x.png` の先頭が `FF FE FD FF 50 00 4E 00` に化けた（`PIL` が開けない）。`adb shell screencap /sdcard/…` + `adb pull` に変え、PNG マジックを検査するようにした。

## 未確認

- **EditText の中身を直接読んでいない**。`uiautomator dump` は `console_input_sink`（1×1・alpha 0）を階層に出さず、native 側にも受理文字列のログが無い。Step 3 / Step 5 の判定は**パネルのラベルから導出**した（Step 4 の `Boruta`、Step 5 の頭打ちと `Z` 拒否が根拠）。直接観測するには `CharacterNameBridge.afterTextChanged` に `typed` / `accepted` のログが要る（コード変更＝要承認）。
- 幅ゲートの**境界値（ちょうど 420 / 421）は実機未計測**。host 側の `RaceSexPanelTests`（419 / 420 / 421 / 幅0）で pin 済み。
- Done 以降（確認ダイアログ → ゲーム反映）は本手順の範囲外。

## 参照

- `tmp/dev_181.ps1`（ドライバ、ローカルのみ）／`tmp/name_ink.py`・`tmp/name_art.py`・`tmp/crop*.py`（画像判定）
- raw: `artifacts/181-device/`（gitignore）— `step*.png`・`crop_*.png`・`wide_*.png`・`tail_*.png`・`logcat.txt`
- host: `RaceSexPanelTests 133/133`（`HOST RUNNER: ALL GREEN`、STATE.md 2026-11-29 節）
