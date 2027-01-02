# #262 インベントリ item 名の wrap — wrapwidth 280 / wraplines 2（3 水準 before/after）

`#262` の item 名折り返し修正を v1.0 ルール（`docs/evidence/_env/EMULATOR_RULES.md`、adoption_commit `3b786d60`）に沿って
3 水準 × before/after × n=3 で計測した証跡。before/after は **同じ画面サイズ修正（commit `2fcd7e15`）を含む APK** で、
差は wrap 修正（commit `16983f89`）だけである。画面サイズ修正は、`UIInventoryPanel` が init の deferred UI resize より後に
生成され `UIComponent` の既定 1920x1080 のままになっていた既存不具合（`onScreenResize` 未伝播）を直すもので、
これを入れないと 1280x960 / 960x480 で在庫画面がクリップされ 3 水準の計測が成立しないため前提として同ブランチに置いた。

主張: `inventory_menu.xml` の `inv_item_name` は `wrapwidth=280` / `wraplines=2`（v667/v736 canon）。
after では 280 canvas px を超える名前（`Leather Helm` 322.0、`Health Potion` 324.9 canvas px）が 2 行に折り返され、
名前列から 280 px を越える ink が消え（overflow strip 0 px）、値列（col0）左端との間隔は全水準で正のまま
（実測 min 32.50 canvas px、コード幾何 31.655 canvas px）。before では 1 行のままで 280 px を越える ink が
strip に残り（508〜855 px / 129〜138 px）、値列と接触する。
変更: 16983f89ad66c6d8333d8bc6308281696e436334（wrap; parent 2fcd7e1512ec60a697233b03a8501555c8b654d6 は画面サイズ修正）
APK(before): md5 d78123ff9bc1f4896dc7191646a163ec / sha256 1143acc1c3572f2c6061c7e1fdb42484e85c7b9cb4e514c3d1a9e33d8296c5ce / built 2027-01-02 03:34:45 +0900（CI 53180235957 Build debug APK success, 2027-01-01T18:25:09Z–18:34:45Z） / ABIs arm64-v8a, armeabi-v7a, x86_64（`unzip -l`） / versionName 0.1.0 / versionCode 1000
APK(after): md5 dd5480130d30475d2880236e89431f59 / sha256 397471db770191143421c3f82ccb597697d5bac83b619e3c7ebff819c8fab520 / built 2027-01-02 03:36:00 +0900（CI 53180231581 Build debug APK success, 2027-01-01T18:25:08Z–18:36:00Z） / ABIs arm64-v8a, armeabi-v7a, x86_64（`unzip -l`） / versionName 0.1.0 / versionCode 1000
APK 実機(撮影前): before pm path=package:/data/app/~~o33f0vj7V9Z5mAuAgLEr3Q==/com.example.oblivion-fd_ZgQk5rtNl3mtTWE3UjQ==/base.apk / sha256=1143acc1c3572f2c6061c7e1fdb42484e85c7b9cb4e514c3d1a9e33d8296c5ce / install ts 2027-01-01 19:01:46（`lastUpdateTime`）; after pm path=package:/data/app/~~Y3U9IZSWvO_yiL0rP-liKQ==/com.example.oblivion-tdH6O0GjIvIsdLUi5eBsAg==/base.apk / sha256=397471db770191143421c3f82ccb597697d5bac83b619e3c7ebff819c8fab520 / install ts 2027-01-01 19:13:07（`lastUpdateTime`）
APK 実機(撮影後): before series 終了時 `before_device.txt` で pm path=...fd_ZgQk5... / sha256=1143acc1c3572f2c6061c7e1fdb42484e85c7b9cb4e514c3d1a9e33d8296c5ce、after series 終了時 `after_device.txt` で pm path=...tdH6O0Gj... / sha256=397471db770191143421c3f82ccb597697d5bac83b619e3c7ebff819c8fab520（各 run の env.txt も同一 sha256）
AVD: emulator-5554 / Pixel_API34 / 1920x1200 native / 240dpi / x86_64 / Android 14 (API 34) / avd_config_sha256 bc28ff78bc30188052493cc80f6f9ccd2f978dd710f32f09c1c9b793cb33f545
avd_config_version: 0
launch_args: `-no-window -no-audio -no-boot-anim -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save` / avd_launch_mismatch: yes（avd_config.ini は -no-snapshot 系を含まない。cold boot のため追加）
screen: 3 水準（wm size override）: 1280x960 (s=1.0) / 1920x1200 (s=1.25, native と同値) / 960x480 (s=0.5) / wm density=240 / rotation=0 / insets=各 run の env.txt [insets]（RAW_MANIFEST.tsv） / AVD native size=1920x1200。撮影後 `wm size reset` / `wm density reset` で Physical 1920x1200 / density 240 / rotation 0 を確認
起動条件: cold boot（-no-snapshot-load -no-snapshot-save） / sys.boot_completed=1 / readiness gate=title:`Found 15 races` → chargen:`Game started! Opening character creation` → startGame:`chargen commit applied` → console:`Console opened` → inventory:`Inventory UI opened`（各 run logcat.txt に記録）
hud(native): off（chargen-main では native DebugHUD テキストは描画されない）
hud_overlay: btn_debug_toggle の device rect x[15,69) y[15,69)（固定 device px、非表示不可）。ROI x[40s,685s) y[90s,576s) と 960x480 のみ x[20,69)×y[45,69)=1,176 px 重なる（1920/1280 は 0）。ボタンは before/after で同一のため changed>20 には寄与しない。
stage: hud（startGame 後、Debug Console に `openmenu inventory` を入力して在庫画面を表示）
scale_level: 1280x960 (s=1.0 wm size override) / 1920x1200 (s=1.25) / 960x480 (s=0.5)
省略軸: なし
入力: physical px（origin top-left）。各 run で `wm size <WxH>` / `wm density 240` → `am force-stop` → wakeup/dismiss-keyguard → `logcat -c` → `am start -n com.example.oblivion/.MainActivity` → title gate → `input tap` New: 1280x960 (490,758) / 1920x1200 (740,955) / 960x480 (350,380) → chargen gate → name tap 1280x960 (350,145) / 1920x1200 (438,181) / 960x480 (175,73) + `input text Tester` + `KEYCODE_BACK` → Done tap (512,808)/(639,1010)/(256,404) → confirm Yes tap (640,506)/(960,626)/(480,266) → startGame gate → OK tap (640,607)/(960,727)/(480,367) → D tap (42,42) → Debug Console tap (210,169) → console gate → `input text openmenu%sinventory` + Enter → inventory gate → `KEYCODE_BACK`(111) → D tap (42,42) → `screencap`。hold なし。
測定量: 撮影前に確定。canvas=1280x960、s=min(W/1280,H/960)、originX=(W-745s)/2、originY=H-795s。行 i の top=82+81i canvas、name 列 x0=120、wrap limit=400 canvas（x0+280）、値 col0 center=458 canvas。ROI=在庫 window canvas x[40,685) y[90,576)。対象行は i=3 `Leather Helm` と i=5 `Health Potion`。各 run で (a) name 折返し行数: name 列 canvas x[140,402) の ink band 高さが 52*s px 超なら 2 行（単行 ~39s px / 2 行 ~70s px、960 の HUD 重なりを避けるため左端は 140）、(b) overflow strip: canvas x[402,431) の ink 画素数（wrap limit 400 を越えた名前 ink。値列 ink 左端は canvas ~431.7 でこの strip の右に来る）、(c) 値 col0 の ink bbox: canvas x[405,496)（after のみ。before は名前 overflow が重なる）、gap = 値 ink 左端 − wrap limit（device px と canvas px）、(d) before/after 差分: ROI 内の max-channel |diff|>20 画素の数と bbox（期待 bbox は名前列 canvas x[120,450)、y 行3 [325,406) ∪ 行5 [487,568)）、(e) A/A: 同一 APK r1 vs r2 の ROI 内 changed>20 = 0 を期待。
計測スクリプト: docs/evidence/262/capture_262.py sha256 c99cf80b8ab0257f84c2cc51a6a5131c8adefdeead3da0a8a84ebe671cfe907b + docs/evidence/262/measure_262.py sha256 2b182ea8f870b814b85bbda125edfd013fdad3e43a6916bdbaf11bfe11431317
raw: RAW_MANIFEST.tsv（生の置き場 D:/Oblivion_work/evidence_raw/262/<apk>_<WxH>_r<N>/。各 run は screen.png / logcat.txt / env.txt、series 情報は before_device.txt / after_device.txt）
陰性対照 / A-A: A/A（before r1 vs r2、after r1 vs r2）は 3 水準とも ROI 内 changed>20 = 0 px。before/after の差分は行 3・5 の名前列に限定され、期待 bbox 内（inside=1）。
除外条件（撮影前定義）: readiness gate timeout（title 180s / chargen 30s / chargen commit / console 8s / inventory 10s）、起動失敗、screencap サイズ不一致。適用: なし（最終シリーズ 18 run は全 run 成功）。※ 手順確立前のパイロット（画面サイズ修正前の fresh launch、入力待ち無しの flake）は証跡に含めず破棄。
run: n=3 / APK 2 × scale_level 3 × r1..r3 = 18 run / 除外=なし
結果: 全水準で after は `Leather Helm`・`Health Potion` とも 2 行（band_h 70/88/35 px）、overflow strip 0 px、値 col0 左端は Leather `30` 700/1035/510 px・Health `15` 706/1043/513 px、gap = Leather 32.50/40.62/16.25 px = canvas 32.50/32.50/32.50、Health 38.50/48.62/19.25 px = canvas 38.50/38.90/38.50。before は全水準とも 1 行（band_h 39/49/19 px）、overflow strip Leather 508/816/129 px・Health 533/855/138 px。before/after 差分 changed>20: 1280x960 18,756 px bbox (388,497,709,730)、1920x1200 29,382 px bbox (645,622,1047,912)、960x480 4,780 px bbox (354,249,514,364)（全 r 同一、inside=1）。コード幾何の最小 gap は 280 wrap limit と値 `30`/`50` 左端（458−52.691/2=431.655）の差 **31.655 canvas px**（`15` は 37.509）。実測 ink gap の最小は 32.50 canvas px で 280 は値列に収まる。
エミュレータで判定不能: 実機 GPU/フォントラスタの見た目・実機の文字幅差。swiftshader_indirect のソフトウェア GL で観測した画素のみ。CJK 文字折りと `wraplines=2` 超過時の canon（v736: break 候補は space と `~`、候補なしは UTF-8 codepoint 間分割＋`-`、CJK も文字単位、`wraplines` 超過行は破棄し省略記号なし、v667 の wrapwidth は生値 280 で `-5` は editor fit のみ）はホスト pin（`app/src/main/cpp/tests/ui_button_tests.cpp`、production `text_wrap.cpp`）と CI ホストテスト（53180231581 / 53180235957 Native C++ host tests success）で検証し、実機・エミュレータの CJK 表示は未確認。

## 結果（生キャプチャから算出、3 run 全記録）

```text
level      s      apk     lines(Leather/Health)  band_h px      overflow strip px(Leather/Health)  value ink left px(30/15)  gap px(30/15)   gap canvas(30/15)  before->after diff bbox (changed>20)
1280x960   1.00   after   2 / 2                  70 / 69        0 / 0                               700 / 706                 32.50 / 38.50   32.50 / 38.50      (388,497,709,730) 18,756 px
1280x960   1.00   before  1 / 1                  39 / 39        508 / 533                           -                         -               -                  inside expected = 1
1920x1200  1.25   after   2 / 2                  88 / 87        0 / 0                               1035 / 1043               40.62 / 48.62   32.50 / 38.90      (645,622,1047,912) 29,382 px
1920x1200  1.25   before  1 / 1                  49 / 48        816 / 855                           -                         -               -                  inside expected = 1
960x480    0.50   after   2 / 2                  35 / 35        0 / 0                               510 / 513                 16.25 / 19.25   32.50 / 38.50      (354,249,514,364) 4,780 px
960x480    0.50   before  1 / 1                  19 / 19        129 / 138                           -                         -               -                  inside expected = 1
```

- 各 run の値は `results.tsv`（`measure_262.py` が raw から生成）、差分と A/A は `diff_results.tsv`。3 run とも同一値（960 の値は整数丸めで 1 px 単位）。
- 数値は無量子化の生 `screen.png` から算出。リポジトリ保存の `*_q256_<WxH>.png` は r1 生画像の 256 色 median cut プレビューのみ。
- 折返し後の 2 行は `Leather` / `Helm`、`Health` / `Potion`（155〜196 canvas px で 280 以内に収まる）。before の名前全幅は `Leather Helm` 322.0 canvas、`Health Potion` 324.9 canvas（Kingthings 28px × font multiplier 1.15 の advance 合計）。
- 画面には debug build 既定の DebugHUD（2-finger double-tap は adb から注入不可）と、startGame 後に常時表示される旧タッチボタン（ATK/BLK/MAG の半透明矩形）が重なるが、測定量の name 解析領域（canvas x[140,402)）・overflow strip（x[402,431)）・値 col0（x[405,496)）には入らない（960 の HUD テキストは canvas x≤131、タッチボタンは 960 で y≤205 / 1280 で x≥770 に位置し、対象行 3・5 と重ならない）。差分 ROI でも before/after とも同じ位置・同じ画素なので changed に寄与しない（A/A 0 px で確認）。

## 生データ（リポジトリ外）

`D:/Oblivion_work/evidence_raw/262/`（WSL: `/mnt/d/Oblivion_work/evidence_raw/262/`）。
各 run の `screen.png` / `logcat.txt` / `env.txt`、series 情報 `before_device.txt` / `after_device.txt`。
サイズ・sha256・captured_at は `RAW_MANIFEST.tsv`。再取得は `capture_262.py` → `measure_262.py`。
