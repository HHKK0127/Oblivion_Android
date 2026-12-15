# #280 — グリフごとの縦メトリクス（g34/g28）で本文を描く

計測日: 2026-12-15。emulator-5554、1920x1200 / 240dpi。ビルド apk_win9。

## 1. 変更

```text
text_renderer.h    OblivionGlyph に vertical_offset（.fnt +0x34 = f[13]）を追加
text_renderer.cpp  loadOblivionFnt: g.vertical_offset = f[13]（space は 0）
                   appendMixedRun: bookStrictGlyphs_ のとき
                     posY = currentY - g.vertical_offset * fontScale   （currentY = baseline）
                     gh   = g.height * fontScale                        （g.height = f[10] = g28）
                   CJK フォールバックは currentY + bearingY * cjkScale（book のみ）
                   UI 経路は従来のアトラス baseline 揃えのまま
ui_book_reader.h   kKingthingsGlyphTopXml (21) を削除
ui_book_reader.cpp renderText(run, x, baseline, ...)（glyphTop の定数廃止）
行送り・acc・ページ判定は不変（35 * canvasScale のみ加算。g28 は描画専用）
```

- UV は .fnt のインク矩形（f[1..3], f[6]）で、セルはインクのタイト箱。したがって `gh = g28` が正しい。
- 実 .fnt（assets/fonts/kingthings_regular.fnt、BSA 抽出と同一）: `'A'` h27 g34=21、`'T'` h27 g34=21、`'S'` h26 g34=21、`'I'` h27 g34=21、`'o'` h19 g34=13、`'g'` h25 g34=14、`'\''` h11 g34=22。

## 2. 実測（device px、fontScale = 1.4375 = canvasScale 1.25 × mult 1.15）

```text
92_after_glyph_metrics_8dccb.png  0x0008DCCB 16 Accords of Madness v.VI
  左ページ タイトル "Sixteen Accords of" は行 4（baseline = 141.25 + 5*43.75 = 360.0）
    'S' 331..366、'o'（Sixteen / Accords の o）341..366 h=26（予測 341.3..368.6、AA で下端 2px 浅い）
  左 "Hircine's Tale" は行 8（baseline = 535.0）
    アポストロフィ: x507..518 y505..518
      予測 top = 535 - 22*1.4375 = 503.4、bottom = 535 - 11*1.4375 = 519.2
      → ベースラインより完全に上に浮いている（旧: baseline 着地）
  右ページ 行 1 "given day, Hircine"（baseline = 228.75）
    'g': x1000..1018 y209..244
      予測 top = 228.75 - 14*1.4375 = 208.6、bottom = 228.75 + 11*1.4375 = 244.6 → 一致
```

```text
pages=（readbook のログ、apk_win9）
  0x1C162 lines=205 pages=1
  0x8209A lines=133 pages=3
  0x8DCCB lines=149 pages=2
  0xC7B33 lines=58  pages=2
  → #278 の 4 冊と一致（行送り・acc は不変）
host suite: ALL GREEN（54 suite）
```

## 3. 判定

- 条件1 アポストロフィがベースラインより上に浮く: PASS（505..518 vs 予測 503.4..519.2）
- 条件2 'g' の下端が baseline + 11 design 相当: PASS（244 vs 予測 244.6 = baseline + 11*1.4375）
- 条件3 'o' の高さが 19 design 相当に縮む: PASS（h=26 ≈ 19*1.4375=27.3、AA）
- 条件4 pages= 4 冊不変（1/3/2/2）: PASS
- 条件5 ホストスイート緑: PASS（ALL GREEN 54 suite）

## 4. 未確認

- 'o' の下端 366 と予測 368.6 の 2.6px 差は AA 閾値（r<110）によるものと推定。
  画素のしきい値を緩めれば一致方向（[部分確定]）。
- グリフ前進（advance）は不変（f[9]+f[11]+f[12] のまま）。
