# #278 再撮（#280 後）— 0x3AA3 / 0x73A62 の縦位置 [確定(観測)]

計測日: 2027-01-01。emulator-5554（Pixel_API34 / x86_64 / 1920x1200 / 240dpi）。
APK: md5 `25441335bbaa9ca73159dd9357d2e02c`（master `d670963b`、`gradlew.bat assembleDebug -Pandroid.injected.build.abi=x86_64`、2m18s）。
対象: `07_vertical_metrics.md`（#278 pre-#280）と `08_glyph_metrics.md`（#280）の受入のうち、未再撮だった 0x3AA3 / 0x73A62 を現行ビルドで撮り直した。

## 手順

1. `am force-stop com.example.oblivion` → `am start -n com.example.oblivion/.IntroVideoActivity` → 約 85 秒待機。
2. title `New` (740,955) → chargen `Done` (635,990) → 確認 `Yes` (958,634) → 開始ダイアログ `OK` (960,745)。
3. debug overlay `D` (42,42) → `Debug Console` (210,169) → `input text "readbook 0x00003AA3"` → Enter(66) → ESC(111) → debug panel 閉 `X` (1881,37) → 2 秒 → `exec-out screencap -p` を `93_after_280_3aa3.png` に保存。
4. 戻る(4) → `D` (42,42) → `Debug Console` (210,169) → `input text "readbook 0x00073A62"` → Enter → ESC → `X` → 2 秒 → `94_after_280_73a62.png`。

ログ抜粋（`logcat -d`）:

```text
Console command: readbook 0x00003AA3
UIComponent: IMG: book='Tome of Unlife' images=2 resolved=2 unresolved=0 fallback=0 overwidth=0 tall=2 pages=2
Renderer: Book opened: 0x00003AA3 'Tome of Unlife' (121 chars)
UIComponent: book IMG: Book/MS02Page01.dds -> texture 239 (512x1024, 2097152 bytes)
UIComponent: book IMG: Book/MS02Page02.dds -> texture 240 (512x1024, 2097152 bytes)
Console command: readbook 0x00073A62
UIComponent: IMG: book='The Legendary Sancre Tor' images=1 resolved=1 unresolved=0 fallback=0 overwidth=0 tall=0 pages=2
Renderer: Book opened: 0x00073A62 'The Legendary Sancre Tor' (4148 chars)
UIComponent: book IMG: Book/fancy_font/d_80x61.dds -> texture 242 (128x64, 32768 bytes)
```

## 実測（before = `90_after_vm_3aa3.png` / `91_after_vm_73a62.png` を同一スクリプトで再計測、after = 今回）

予測式（`08_glyph_metrics.md` / #280 実装）: baseline(n) = 141.25 + 43.75·n device、インク上端 = baseline − g34×1.4375（fontScale = canvasScale 1.25 × mult 1.15）。

```text
対象                     before(90/91)   after(93/94)   予測(after)     判定
0x3AA3 アート下端 x=400  169             169            (不変)          一致
0x3AA3 アート下端 x=600  171             171            (不変)          一致
0x3AA3 アート下端 x=800  174             174            (不変)          一致
0x3AA3 アート下端 x=1200 161             161            (不変)          一致
0x73A62 赤 D bbox        x298..395 y372..447  x298..395 y372..447  371.5..447.5  一致（画像は不変）
0x73A62 タイトル行上端    203             197            198.6 ('T' g34=21)  AA 内
0x73A62 "Skyrim" 上端     422             416            417.3 ('S'/'k' g34=21) AA 内
0x73A62 "u" 上端          433             429            428.8 ('u' g34=13) 一致
```

計測法: `PIL`+`numpy`。アート下端は列 x ごとに y=30..500 を走査して「紙でない最後の行」（紙 = `r>180, g>150, b>110, r>=b`）。赤 D は `r>110 かつ r>g+40 かつ r>b+40` の bbox（x 280..460, y 250..520）。テキスト上端は `mean(rgb)<100` の最初の行（タイトル x 290..770 / "Skyrim" 領域 x 530..810 / "u" x 400..426、y 範囲は該当行のみ）。

## 判定

- 0x3AA3: 画像経路は #280 の影響を受けず、4 列すべて before と同値（陰性対照）。アート下端は texel 643 由来の予測 176.25 に対し最終非紙行 174（フェード込み）で 07 の 175 と同範囲 → PASS。
- 0x73A62: 画像（赤 D）bbox は不変。#280 により大文字・小文字で上端が分離: `'T'` 203→197（予測 198.6）、`'u'` 433→429（予測 428.8）→ PASS。
- 07 の予測値（158.75 系 / 202.5・421.25）は #280 前の capBaseline 前提のため、現行式（g34×1.4375）では上記のとおり置き換わる。

## 未確認

- TextPage+0x20 の `(n-1)` 行高（2 段落目以降で最大 `(n-1)*1 design`）は未実装・裁定待ち（`tmp/re/v1038_book_lineheight_and_z.md` §6）。
- 実機 `G0011K0602760BPN` では未撮影（emulator のみ）。
