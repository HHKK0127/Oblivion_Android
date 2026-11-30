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

---

# 2026-11-30 13:29–13:37 JST — アンカー修正＋受理ログ入り APK での再実行（Step 1〜6）

上の 51 行は **旧 APK（mtime `2026/11/29 23:39:44`、アンカー修正前・受理ログ無し）** の記録で、
Step の対応も本節とは別（あちらは 6=再タップ）。本節が **landing 対象の再実行**。

- **APK**: `app/build/outputs/apk/debug/app-debug.apk` **245,388,456 B**（234.0 MiB）、mtime `2026/11/30 9:18:35`。
  `assembleDebug` = `BUILD SUCCESSFUL in 1m 56s`（09:16:39 → 09:18:37）。
  一時ログ削除後の最終ビルドは `BUILD SUCCESSFUL in 1m 51s`（13:38:59 → 13:40:52）—
  実機 APK との差は `afterTextChanged` の受理ログ 1 行の有無だけ。
- **差分**: `race_sex_panel_instantiator.cpp`（`setPosition(r.x + r.w*0.5f, r.y)` ＝ rect 中心）＋
  `CharacterNameBridge.kt` の一時ログ（`name sync typed=… accepted=… after=…`）。この 2 つは HEAD には未コミット。
- **端末**: emulator-5554。`wm size` = `Physical size: 1920x1200` / `Override size: 1280x960`、
  `wm density` = `Physical density: 240`、`settings get system user_rotation` = **0**、
  `mDisplayRotation=ROTATION_0` / `mAppBounds=Rect(0, 0 - 1280, 870)`。
  **旧節の「rotation 1」とは異なる**（この run の実測値は 0。landscape 表示・タップ座標は旧節と同じ）。
- **名前欄のタップ**: **(377, 131)**。

## 手順と結果

| # | 操作 | 観測（原文） | 結果 |
|---|---|---|---|
| 1 | (377,131) タップ | `mInputShown=true` / `CharacterNameBridge: Character name input opened`。ラベルは空＋caret `_`、描画中心 x≈377（`step1-ime-empty-caret.png`） | **PASS** |
| 2 | `input text "Vesper"` | ラベル `Vesper_`（中心 x≈377）。ログ末尾 `name sync typed=6 accepted=6 after=6` | **PASS** |
| 3 | 再タップ | `mInputShown=false` / `Character name input closed`。ラベル `Vesper`（caret なし）で**保持**（`step3-retained.png`） | **PASS** |
| 4 | 再タップ | `mInputShown=true` / `opened`。ラベルは**空＋caret**（再 arm で空化）（`step4-blank-again.png`） | **PASS** |
| 5 | 60 文字 `A-Za-z0-8` を送信 | ラベルは **32 文字 + caret** で頭打ち（`step5-width-cap.png`）。ログ全 66 行の解析は下表 | **PASS** |
| 6 | Done (523,730) → ダイアログ → Yes | ダイアログ `a ABCDEFGHIJKLMNOPQRSTUVWXYZabcdei?`（**名前 32 文字 = accepted 32**、`step6-dialog-32.png`）→ Yes → `NpcManager: chargen commit applied: race=0x00023FE9 hp=60/60 str=40 end=30 gender=0`、chargen が閉じて世界へ（`step7-world.png`） | **PASS** |

### Step 5 の数値（`name sync` 全 66 行の解析）

送信 60 文字。`CharacterNameBridge.afterTextChanged` の一時ログを `adb logcat -d -s CharacterNameBridge:*` で取得し、
`typed / accepted / after` を全行パースした（Vesper 6 行 + 本 run 60 行 = 66 行）。

| 指標 | 実測 |
|---|---|
| sync 行数 | 66 |
| `after != accepted` | **0 件**（＝ EditText は毎回 accepted に書き戻された） |
| `accepted` 最大 | **32** |
| `typed` 最大 | 33 |
| 拒否行（`accepted < typed`） | 28 |

代表的原文:
```
11-30 04:35:09.819  3943  3943 I CharacterNameBridge: name sync typed=32 accepted=31 after=31
11-30 04:35:11.410  3943  3943 I CharacterNameBridge: name sync typed=33 accepted=32 after=32
```

送信は 60 文字だが `typed` の最大は 33 — 拒否された打鍵はその都度 EditText から消えるため、
`typed` が 60 まで積み上がらない。判定は「`accepted` が 32 で頭打ち」「`after == accepted` が全行」で行った。

補足（手順の罠）: IME 表示中はパネルが縮み **Done (523,730) は IME の下に隠れる**。
最初の Done タップはキーボードに落ち、`name sync typed=33 accepted=32 after=32` が 1 行増えただけだった。
`input keyevent 4`（BACK）で IME を閉じてから Done を押している（キャレットは残る = armed のまま）。

## 副次的な確認: ラベルの描画アンカー

旧 APK では `setPosition(r.x, r.y)` のため center-justify のラベルが rect の**左端**（device x≈184）に描かれ、
長い名前で左半分が切れていた。修正後は rect 中心（device x≈377）に描かれる（`step0-main-anchor.png` の `Player`、
`step2-vesper.png` の `Vesper_`、`step5-width-cap.png` の 32 文字が左右対称）。**rect の定義は変えていない**。

## 未確認

- **`player.name` の実値は実機で観測していない**。`chargen::commit` は `in.name` が非空のとき `player.name = in.name`
  （`game/chargen_commit.cpp:45-48`）で、`in.name` は `raceSexPanel->playerName()`（`engine/renderer.cpp:9135`）だが、
  コミットログに名前は出さず、名前を描く画面も無い。本節で確認したのは **ダイアログの名前長 = accepted 長（32）** まで。
- 幅ゲートの境界値（420 / 421）は実機未計測（host `RaceSexPanelTests` が pin）。
- 旧節の Step 5「約 21 文字」は文字種が違う（`N` 反復 + `Boruta`）ため、本節の 32 とは比較できない。

## 参照

- スクショ: 本ディレクトリの `step0-main-anchor.png` 〜 `step7-world.png`（8 枚）
- `tmp/dev_181.ps1`（ドライバ、ローカルのみ）／`tmp/name_ink.py`・`tmp/name_art.py`・`tmp/crop*.py`（画像判定）
- raw: `artifacts/181-device/`（gitignore）— `step*.png`・`crop_*.png`・`wide_*.png`・`tail_*.png`・`logcat.txt`
- host: `RaceSexPanelTests 133/133`（`HOST RUNNER: ALL GREEN`、STATE.md 2026-11-29 節）
