# #268 ブックページ送りクリック音 — UIMenuTabs 3 音の SoundPool 経路（before/after）

`#268` の book page-turn クリック音を v1.0 ルール（`docs/evidence/_env/EMULATOR_RULES.md`、adoption_commit `3b786d60`）に沿って
再取得した証跡。after は `3a648552`、before はその親 `e1ba1172`。
`-no-audio` の emulator では音声全般を判定不能なので、証跡は SoundPool の `load` 完了 status と `play` 呼出ログ
（と book の画面遷移）のみとし、可聴は実機待ちとする。加えてユーザー指示により `-no-audio` を外した emulator で
`after_audio_r1` を 1 run 取得し、load status=0 を確認した。

主張: after APK では book (`readbook 0x0008209A`) を開くと `UIMenuTabs` 3 音（`audio/sounds/ui/menu/tabs/ui_menu_tab_01..03.wav`）が
SoundPool に `status=0` で load され、Next タップ 1 回で `BookClick SE play` と `book sound: click=5 variant=N result=requested` が
1 件ずつ出る。before APK では book は開いてページも送れるが、この 2 種のログは 0 件（負の対照）。
変更: 3a6485522cd60590e5a5c58eb40b2a2319efa706（parent e1ba1172c1d2d89613cff2a7d01948d8e5186fef）
APK(before): md5 a722df059685fe3653f9da1084253e33 / sha256 00e3cb4d846923ee56a0d1e747536820333053cb7b2b2e25e02d2f4cbcfa719a / built 2027-01-02 01:27:05 +0900（CI 53164729367 Build debug APK success、artifact mtime 2027-01-02 02:08:14 +0900） / ABIs arm64-v8a, armeabi-v7a, x86_64（`unzip -l`: lib/arm64-v8a/libnative-lib.so, lib/armeabi-v7a/libnative-lib.so, lib/x86_64/libnative-lib.so） / versionName 0.1.0 / versionCode 1000
APK(after): md5 e430f41e8afbe9f5b512c8f94329868c / sha256 2b8e3013cadf1f9e6612b95d0ae1166c4bb9563f11d958f024c1ffacc3078540 / built 2027-01-02 01:07:05 +0900（CI 53162029643 Build debug APK success、artifact mtime 2027-01-02 01:12:38 +0900） / ABIs arm64-v8a, armeabi-v7a, x86_64（`unzip -l`: lib/arm64-v8a/libnative-lib.so, lib/armeabi-v7a/libnative-lib.so, lib/x86_64/libnative-lib.so） / versionName 0.1.0 / versionCode 1000
APK 実機(撮影前): before pm path=package:/data/app/~~vVDStJmZlgkjs3ErEaoFeg==/com.example.oblivion-X21E--SeQoAQ8n5utvt7Xw==/base.apk / sha256=00e3cb4d846923ee56a0d1e747536820333053cb7b2b2e25e02d2f4cbcfa719a / install ts 2027-01-01 18:32:07（`lastUpdateTime`）; after pm path=package:/data/app/~~gfHJ3Gto0ZcdRiX8XgliQA==/com.example.oblivion-_joHDz-gepf_zCeIhLIwjw==/base.apk / sha256=2b8e3013cadf1f9e6612b95d0ae1166c4bb9563f11d958f024c1ffacc3078540 / install ts 2027-01-01 17:41:19（`lastUpdateTime`）
APK 実機(撮影後): before series 終了時 `before_device.txt`（2027-01-01T18:36:40Z）で pm path=...X21E--... / sha256=00e3cb4d846923ee56a0d1e747536820333053cb7b2b2e25e02d2f4cbcfa719a、after series 終了時 `after_device.txt`（2027-01-01T18:30:19Z）で pm path=..._joHDz-... / sha256=2b8e3013cadf1f9e6612b95d0ae1166c4bb9563f11d958f024c1ffacc3078540（各 run の env.txt も同一 sha256）
AVD: emulator-5554 / Pixel_API34 / 1920x1200 native / 240dpi / x86_64 / Android 14 (API 34) / avd_config_sha256 bc28ff78bc30188052493cc80f6f9ccd2f978dd710f32f09c1c9b793cb33f545
avd_config_version: 0
launch_args: 通常 run（before_noaudio_r1..3 / after_noaudio_r1..3）= `-no-window -no-audio -no-boot-anim -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save`、audio-enabled run（after_audio_r1）= `-no-window -no-boot-anim -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save`（`-no-audio` なし） / avd_launch_mismatch: yes（avd_config.ini は -no-snapshot 系を含まない。cold boot のため追加）
screen: wm size=1920x1200 native（override なし、各 run env.txt [wm_size]） / wm density=240 / rotation=0 / insets=各 run の env.txt [insets]（RAW_MANIFEST.tsv） / AVD native size=1920x1200
起動条件: cold boot（-no-snapshot-load -no-snapshot-save） / sys.boot_completed=1 / readiness gate=title:`Found 15 races` → chargen:`Game started! Opening character creation` → book 表示:`UIComponent: paginate:`（book 画面用の独自 gate。各 run logcat.txt に記録）
hud(native): on（判定は logcat のみで画面 HUD 領域は対象外）
hud_overlay: btn_debug_toggle の device rect x[15,69) y[15,69)（固定 device px、非表示不可）。本証跡に画面 ROI は無い。
stage: hud（startGame 後、Debug Console で `readbook 0x0008209A` を実行して book を表示）
scale_level: 1920x1200（s=1.25, native）
省略軸: scale_level（音声ロジックのみの変更で解像度・スケール非依存のため撮影前に宣言） / stage（book 画面に固定）
入力: physical px（origin top-left、1920x1200）。各 run で `am force-stop` → `logcat -c` → `am start -n com.example.oblivion/.MainActivity` → title gate → `input tap 740 955`（title New）→ chargen gate → `input tap 437 180` + `input text Tester` + `KEYCODE_BACK` → `input tap 635 995`（Done）→ `input tap 960 626`（confirm Yes）→ `input tap 960 727`（startGame メッセージ OK）→ `input tap 42 42`（D）→ `input tap 210 169`（Debug Console）→ `input text readbook%0x0008209A` + Enter → book gate → `KEYCODE_BACK`(111) → `input tap 1881 37`（X）→ screencap `book_open.png` → `input tap 1000 1045`（Next）→ screencap `book_next.png`。hold なし。
測定量: 撮影前に確定。after 各 run: (a) `book menu: ... clickSound=5` 1 件、(b) `BookClick SE load complete: variant=<0|1|2> sampleId=<1|2|3> status=0` が 3 件、(c) Next タップ後 `BookClick SE play: variant=<v> sampleId=<id>` 1 件と `book sound: click=5 variant=<v> result=requested` 1 件、(d) `book_open.png` と `book_next.png` の md5 不一致（ページ送り）。before 各 run: (a)-(c) が 0 件、(d) が真。after_audio_r1 は (b) の load status=0 を確認。
計測スクリプト: docs/evidence/268/capture_268.py sha256 6d597dd04ea4d8ddbc109cd8951b9f0979c076b20865cae85f4ce7aecfc7365a + docs/evidence/268/measure_268.py sha256 749124700016724b36bc610a034bfe0b532b3aa8ddbcdcd4550a9126cecc6c03
raw: RAW_MANIFEST.tsv（生の置き場 D:/Oblivion_work/evidence_raw/268/<run>/。各 run は book_open.png / book_next.png / logcat.txt / env.txt、series 情報は before_device.txt / after_device.txt）
陰性対照 / A-A: before APK の 3 run は book 表示（paginate lines=133 pages=3）とページ送り（画像 md5 不一致）に成功するが、`book menu ... clickSound` / `BookClick` / `book sound` のログは 0 件（負の対照）。after の -no-audio 3 run は同一 APK で load 3/3 status=0・play 1 回・book sound 1 件を毎回再現した（run 間で variant は 0/1/2 に散らばる）。
除外条件（撮影前定義）: readiness gate timeout（title 180s / chargen 30s / book paginate 20s）、起動失敗、screencap サイズ不一致。適用: なし。
run: n=3（after, -no-audio: after_noaudio_r1..r3）+ n=1（after, audio-enabled: after_audio_r1）+ n=3（before, -no-audio: before_noaudio_r1..r3）= 7 run / 除外=なし
結果: after_noaudio_r1..r3 と after_audio_r1 は全 run で load 3 件すべて status=0（variant 0 sampleId 1 / variant 1 sampleId 2 / variant 2 sampleId 3）、menu clickSound=5、Next タップ後 play 1 件 + `book sound: click=5 variant=<v> result=requested` 1 件、page_turned=1。before_noaudio_r1..r3 は全 run で menu/load/play/sound 0 件、page_turned=1。詳細は results.tsv。
エミュレータで判定不能: 音声の可聴（`-no-audio` の run では音声出力なし。audio-enabled run も `-no-window` ヘッドレスで可聴確認不可）。現行 OpenAL は未リンクの no-op stub で、判定は SoundPool の load status と play 呼出ログのみ。実機の可聴・AudioFlinger 遅延・音量は実機待ち。

## 結果（生キャプチャから算出、全 run）

```text
run               apk     audio  menu_clickSound  load_complete (variant:sampleId:status)  play_count  plays (variant:sampleId)  book_sound (click:variant:result)  page_turned
after_audio_r1    after   on     5                0:1:0, 1:2:0, 2:3:0                     1           1:2                       5:1:requested                     1
after_noaudio_r1  after   no     5                1:2:0, 0:1:0, 2:3:0                     1           0:1                       5:0:requested                     1
after_noaudio_r2  after   no     5                0:1:0, 1:2:0, 2:3:0                     1           1:2                       5:1:requested                     1
after_noaudio_r3  after   no     5                0:1:0, 1:2:0, 2:3:0                     1           1:2                       5:1:requested                     1
before_noaudio_r1 before  no     -                -                                       0           -                         -                                 1
before_noaudio_r2 before  no     -                -                                       0           -                         -                                 1
before_noaudio_r3 before  no     -                -                                       0           -                         -                                 1
```

- 各 run の機械可読な値は `results.tsv`（`measure_268.py` が raw の `logcat.txt` と PNG から生成）。
- `book menu` の `clickSound=5` は book_menu.xml 評価器由来（`UIComponent: book menu: wrap=510 page=510 font=Kingthings Regular fontIndex=1 clickSound=5 source=book_menu.xml`）。
- DebugHUD は debug build 既定で表示（`2-finger double-tap` は adb から注入不可）。証跡の判定は logcat のみで、画面の HUD 領域は判定対象外。
- `-no-audio` の run は `launch_args` に `-no-audio` を含むため、EMULATOR_RULES §0 に従い可聴は判定不能として log のみで判定する。

## 生データ（リポジトリ外）

`D:/Oblivion_work/evidence_raw/268/`（WSL: `/mnt/d/Oblivion_work/evidence_raw/268/`）。
各 run の `book_open.png` / `book_next.png` / `logcat.txt` / `env.txt`、series 情報 `before_device.txt` / `after_device.txt`。
サイズ・sha256・captured_at は `RAW_MANIFEST.tsv`。再取得は `capture_268.py` → `measure_268.py`。
