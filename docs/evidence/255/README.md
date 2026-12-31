# #255 chargen 名前/OK 残差分（4-0 / D5 / D6）emulator 差分

対象: `#255` のうち正典確定済みの 3 項目（`#364` v1044 準拠）。
- 4-0: `race_name` (id 10) のタップ arm は UP エッジ（DOWN では arm しない）
- D5: Done 確認文は選択 race 名が主語 + 冠詞実文字列（"Are you sure you want to be a/an <Race>?"）
- D6: name editor armed 中のクリックは dispatch 前に `Player.name` へ書込（`0x5CC272`→`0x5C30C0`）

D9/D10（stats 再計算・適用条件）と D11（caret 0x7F）は未実装（裁定待ち）。D8 は追加 RE 待ち。

## 条件

- device: `emulator-5554`（Pixel_API34 / x86_64 / Android 14 / 1920x1200 / 240dpi）
- before APK: `95a3db1c136ce4e5ab0d41ae153fd44e`（master 53c4d049 系、`#255` 残差分修正前）
- after APK: `28eea07507210c9a21c9038936ad992b`（worktree `255-remain`、x86_64 単一 ABI ビルド:
  `gradlew.bat assembleDebug -Pandroid.injected.build.abi=x86_64`）
- 手順（before / after 共通）: `am force-stop com.example.oblivion` →
  `am start -n com.example.oblivion/.IntroVideoActivity` → 約 85 秒待機 →
  title `New` (740,955) → chargen `Main` → `Done` (635,995) → confirm ダイアログを screencap。

## 結果

| ファイル | APK | 内容 |
|---|---|---|
| `before_confirm_player_1920x1200.png` | before `95a3db1c` | confirm 文が `a Player?`（プレイヤー名 + 旧文言） |
| `after_confirm_race_1920x1200.png` | after `28eea075` | confirm 文が `Are you sure you want to be an Argonian?`（race 名 + 正典冠詞文言） |
| `after_name_armed_typed_1920x1200.png` | after `28eea075` | 名前欄をタップして `Tester` 入力後: IME キーボードが開き `Tester_` 表示（4-0 ARM） |

- confirm before vs after の生キャプチャ差分: changed=140,479 px / bbox=(399,179)-(1356,748)。
  dialog 領域 (x550..1370, y450..750) の差分 139,852 px、領域外 627 px（背景の微小差）。
- 4-0 実測ログ: `CharacterNameBridge: Character name input opened`（タップ arm 時）。
  修正前 APK では名前欄タップで arm されなかった（widgetForId(10)==nullptr で handleClick(10) 未到達）。
- D6 は host pin で確認: armed 再タップ・`cycleRaceFromTap`・`stepToggleFromTap` のすべてが
  `on_name_write_` を dispatch 前に呼ぶ（`name write: armed click writes before dispatch...`,
  `name write: cycler paths disarming race_name also write`）。
- 保存: 1920x1200 生キャプチャを 1280x800・256 色（Pillow, dither=NONE, optimize）に縮小。
  grayscale std: before 43.8 / after 44.3 / armed 70.2。
- host: `HOST RUNNER: ALL GREEN`（`RaceSexPanelTests` 全 PASS、D5/D6 pin 追加）。
- 途中の verifier 指摘: index cycler 経路（`cycleRaceFromTap`/`stepToggleFromTap`）が
  `setNameInputActive(false)` のみで `on_name_write_` を呼ばない欠落 → `disarmNameForClick()`
  に集約して修正、host pin 追加。再 host テスト・APK build は修正後。
