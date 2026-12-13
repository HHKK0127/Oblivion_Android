# 29/30 — ページ分割の実測と、activeFont 競合（マーカー発火例）

計測日: 2026-12-13。build `build_pages.log`（16m25s）、log `29_pages_log.txt`。

## 1. ページ分割の実測（34/35 一致）

`paginate` に AO の規則を実装:

- 行高 `HL = lineHeightVirtual(face)`。裁定 (a) により **35**（Kingthings）。
  `0xB12E08[font] = {35,35,30,60,60}`、`user7=32` は未使用（#270）。
- 論理行（明示改行で始まる行）だけが高さを積む。折返し行は積まない。
- `acc + 35 > 680`（厳密 >、加算前）または直前の `<hr>` で改ページ。
- `<hr>` は `stripMarkup` の `\x01` sentinel → `wrapText` が改ページ。

実測（`pages=` を oracle 理論値と突合）:

```
formid     論理行  app pages / oracle  備考
0x0001C162    19        1 / 1          205 表示行 → 1 ページ（折返しは数えない）
0x00038B2F     1        1 / 1          152 表示行 → 1 ページ（溢れ）
0x0008209A    39        3 / 3
0x0008DCCB    26        2 / 2
0x00022B05    ??        2 / 2
0x0006BD47    13        1 / 1
0x000C7B33    ??        2 / 2          <hr> の強制改ページ（sentinel 生存）
```

34/35 で chars・行数・wrapline 行区切り・pages が一致。`<hr>` 本は `pages>=2`。

## 2. 唯一の失敗 = activeFont の競合（0x28D82）

```
0x00028D82  209 chars  app 11 行 / oracle 15 行  pg 1/1
paginate: fontScale=1.1295 font=Tahoma Bold Small fontSize=22.0
          SCALE_INVARIANT_BROKEN, WRONG_FONT
```

- `openBook` は入力スレッドで `setActiveFont(Kingthings)` を呼び、その直後に
  `paginate` が `getTextWidth`（activeFont 依存）で測っていた。GL スレッドは
  同じ `activeFont` を FontScope（コンソール描画）で Tahoma に書き換える。
  35 冊中 1 冊で、set と wrap の間に Tahoma が入り、Tahoma の advance で
  wrap した（11 行）。
- **これは `WRONG_FONT` / `SCALE_INVARIANT_BROKEN` の実発火例**でもある
  （`29_pages_log.txt`）。マーカーは正しく機能した。

## 3. 修正: explicit face + スコープした set/restore

- `wrapText(..., FontType face)` にし、`getTextWidth(text, scale, face)` の
  **明示フォント版**で測る。activeFont に依存しない。
- `renderBody` でのみ `setActiveFont(Kingthings)` / `setFontSizeMultiplier(1.15)` /
  `setBookStrictGlyphs(true)` を設定し、描画後に必ず戻す。
- `paginate` も mult/strict を呼び出し中だけ pin し、戻す。
- これでコンソールや title のフォント/フラグ変更が本に影響しない（逆も同じ）。

## 4. 未確認

- 修正後の 35 冊再測（0x28D82 が 15 行 / pg 1 になるか）。
- `<hr>` 87 件の全数（本次測は 0xC7B33 ほか数冊のみ）。
- 0x38B2F の溢れ方（三択）と 0x1C162 の行ピッチ 43.75。
