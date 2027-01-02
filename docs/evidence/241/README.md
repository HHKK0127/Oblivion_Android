# #241 D10 × #004 Unit C — 9-slice エッジ UV を canvas 単位へ修正

> 本値は n=1 かつ独自 ROI。n=3・実 bbox 除外の権威値は [docs/evidence/004_umax/README.md](../004_umax/README.md)（上エッジ changed>20 は 1920 19,720 / 960 2,353）。

```
主張: 9-slice の length 軸 UV（uMax/vMax）が device px / texW になっていたため
      canvas 単位（w/s / texW）へ直すと、s=1.25 で uMax 0.683594→0.546875、
      s=0.5 で 0.273438→0.546875、s=1.0 では不変（0.546875）になる。
変更: 本 commit（app/src/main/cpp/ui/ui_draw_helper.cpp drawGenericBackground）
APK: before md5 dc63ab425703c9c623cbd5a9794f2210（master 235032e0、x86_64）
     after  md5 eb0e7b967a6c4d59216be1c6cb21f09c（fix-241-261 worktree、x86_64）
     build: `gradlew.bat assembleDebug -Pandroid.injected.build.abi=x86_64`
AVD: emulator-5554 / Pixel_API34 / x86_64 / Android 14 / 240dpi / physical 1920x1200
     wm size を 1280x960・1920x1200・960x480 に切り替え（実値は各撮影前に
     `wm size`、画面は `Renderer ... screen=WxH` ログで確認）/ `-no-snapshot
     -gpu swiftshader_indirect` / sys.boot_completed=1 から起動
入力: 各解像度で IntroVideoActivity 起動 → logcat の "Title screen active" を待つ →
      title の `New`（1920x1200: 740,955 / 1280x960: 490,758 / 960x480: 350,380）
      → 6 秒待って chargen を screencap
測定量: 撮影前に確定。RaceSexPanel の背景 rect は canvas 560x740（BG_CANVAS_X=70,
      Y=110, W=560, H=740）。(1) uMax = w_canvas / 1024（edge_top 1024x64 テクスチャ）、
      vMax = h_canvas / 1024（edge_left 64x1024）。修正後の期待値は 3 水準とも
      560/1024 = 0.546875、740/1024 = 0.722656。(2) 上エッジの不透明帯
      x=[70s,630s], y=[66s,110s]（debug HUD の x<320s, y<300s を除外）について
      before/after の max-channel 差分 >20 の画素数。期待: s=1.0 は 0、s=1.25/s=0.5 は >0。
      (3) 内側用紙領域（rect を 4px 内側に取った x=[70s+4,630s-4],
      y=[110s+4,850s-4]、HUD 除外）の max-channel 差分最大値 <=1（背景・文字は不変）。
run: n=1 / 解像度 / APK（決定的なジオメトリ計測。メモリ・性能の反復計測ではない）。
     除外なし。
結果:
  解像度      s     w_dev(560s) uMax before  uMax after  vMax before  vMax after
  1280x960    1.00  560         0.546875     0.546875    0.722656     0.722656
  1920x1200   1.25  700         0.683594     0.546875    0.903320     0.722656
  960x480     0.50  280         0.273438     0.546875    0.361328     0.722656

  上エッジ不透明帯の差分 >20 px:
    1280x960 : 0 / 13,640 px（>0 は 43 px、最大差分 1）→ s=1.0 は不変（陰性対照）
    1920x1200: 11,535 / 21,728 px（53.1%、平均 32.22、最大 136）
    960x480  : 1,581 / 3,410 px（46.4%、平均 24.25、最大 114）
  右エッジ不透明帯（x=[630s,674s], y=[110s,850s]）の差分 >20 px:
    1280x960 0 / 32,560、1920x1200 27,602 / 49,896、960x480 3,602 / 8,140
  内側用紙領域（4px inset）の差分最大値: 1280x960 1 / 1920x1200 1 / 960x480 1（>20 は全 0）
  パネル外周の半透明 shadow 帯は背後の title map アニメーションが透けるため、
  1280x960 の全 panel ROI では 2,386 px が >20 になるが、不透明帯の上・右エッジは
  いずれも 0 px（1280）で、これは UV 変更ではなく背景アニメーション由来。
エミュレータで判定不能: 実機 GPU / ドライバ固有のサンプラ挙動・実機性能。
      GL_CLAMP_TO_EDGE は port 側の実装確認（texture_loader.cpp:71-72）で、原典の
      wrap モードは別途 RE が必要（#241 note 参照）。
```

## 変更内容

- `app/src/main/cpp/ui/ui_draw_helper.cpp` `drawGenericBackground`:
  `w`/`h`（device px）を `canvasScale(screenW, screenH)` で canvas 単位へ戻してから
  `sliceAxisUV` に渡す（`w * deviceToCanvas` / `h * deviceToCanvas`）。
  corner の `solidU`/`bottomV`/`rightU` と `solid`（44×s）はそのまま。
- 実測の再現: raw キャプチャから Python (PIL+numpy) で max-channel 差分を計算。
  縮小版・量子化版は閲覧用で、数値は生キャプチャから算出した。

## 生データ（リポジトリ外、再取得手順つき）

`D:\Oblivion_work\evidence\241\raw\`（WSL: `/mnt/d/Oblivion_work/evidence/241/raw/`）。
再取得は上記「入力」の手順を before / after APK で 3 解像度ずつ実行する。

```text
file                    size_bytes  sha256
before_1280x960.png       1708779     785d0422466b1c9b81c72016f4907c351ca2bd40fba4c5373251ca2a5e1a7ec6
after_1280x960.png        1700453     ef053ffed39411491aeca756bb60042d9c32ba6d6b5fce76fd63df6c83dae4e8
before_1920x1200.png      2967954     fc48cd6a8d76b6cb0e51b60a16b10f41124db118c39b85dc0819d31e5b3be1f7
after_1920x1200.png       2953351     a6063b827b51e5ada07c57632f5672e75e28f18342fb09a8ac9242dad6ef9de7
before_960x480.png         743529     b9da2420951233367d1c36b8c2f67bf62ad8828f3df737d3552f8d779d9b9dbd
after_960x480.png          793010     76225ecd04836656750844ec2f0e5fb865fb03b0e3a605dc071d9080137e2e2e
```

（サイズは `docs/evidence/241/MANIFEST.tsv` ではなく raw ディレクトリの `stat` 実測。
 下の保存物は 256 色 quantize、full は 1280x960 をそのまま / 1920x1200 は 1280x800 へ /
 960x480 はそのまま、topband は native crop 無縮小。）

## 保存物

- `before_*_full.png` / `after_*_full.png`: 256 色 quantize の閲覧用フル画面。
- `before_*_topband.png` / `after_*_topband.png`: 上エッジの native crop（無縮小）。
  - 1280: (340,60)-(684,112) / 1920: (400,80)-(850,142) / 960: (160,31)-(342,62)
- `MANIFEST.tsv`: 保存物の size/sha256。

## 付記（#261 関連の同時修正）

同じ commit に #261 1b の review 修正（`bookFont` canary を KingthingsRegular 比較へ戻す、
`book menu:` ログへ `fontIndex` 追加、`closeBook()` で `bookMenuXml_` キャッシュをクリア）を含む。
詳細は `docs/evidence/261/followup_2027-01-01.md`。
