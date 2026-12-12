# 改行はタグのみ（生 CR/LF を捨てる）— 実装と 6 冊の実測

日付: 2026-12-12 / 端末 `emulator-5554`（1920x1200, 240dpi, `canvasScale=1.25`）
コード: `stripMarkup` が生の `\r` と `\n` を捨てる（タグの `\n` だけ残す）。commit は次節。

## 根拠（命令）

- book タグ解析は `0x577c10` で **名前比較**（`strcmp` 0x98262D）:
  `BR`(0xA68AA0) → `[esp+18h] += 1` @0x5787CF、
  `P`(0xA61EB4) → `+= 2` @0x5787EB、
  `DIV`(0xA68ADC) → `+= 1` @0x57841E、
  `IMG`(0xA68AF4)/`SRC`(0xA68AF0) は画像処理。
- book テキスト帯 `0x576ab0..0x578960` に `cmp ...,0x0A` / `cmp ...,0x0D` の実命令は **0 件**。
  → 生の CR/LF は改行を作らない。

## 実測（6 冊、`paginate:` ログ）

```
書物                              bodyChars   lines   予測
----------------------------------------------------------
0x0008DC4A Crumpled Piece of Paper     120     4      4
0x0006B5C0 Letter                      173     6      6
0x0006B5D3 Handbill                    149     3      3
0x00071D50 Public Notice               247     5      5
0x0008DCCB 16 Accords of Madness v.VI 2958    75     75
0x000B162F House Upper Wall Hangings   256     6      6
```

オラクル（同じモデル）との突合: 6 冊すべて `chars` 一致・`lines` 一致・境界不一致 0、
`RESULT failures=0`。生ログは `11_tags_log_1a.txt`。

## 変化（旧 → 新）

```
書物                       旧 lines   新 lines
----------------------------------------------
Crumpled                    6          4
Letter                      8          6
Handbill                    3          3
Public Notice               9          5
16 Accords                 94         75
House                      13          6
```

- `<br>\r\n` が 1 改行になった（旧は 2 改行）。
- CRLF だけの本（Public Notice / House）は**改行されず融合**する。
  スクショ `13_house_fused.png` のとおり `1 Tapestries 5 PaintingsWe use only…` と繋がる。
  これは **「生 CRLF は改行でない」モデルの帰結を示す証拠**であり、原作の実表示と
  一致する証拠ではない（原作を実行して比べたわけではない）。
  House の DESC はタグ 0 件（`<br>` も 0、実読）なので、モデルが正しければ原作も融合する。
  1a-2 で原作の実表示と突き合わせる。

## 未確認

- ~~`</p>` / `</div>` の閉じタグの寄与~~ → 出ない（`10_book_tag_parser.md` 追記4）。
- ~~`<p>` の +2 を port に入れるか~~ → 実装した（`14_p_hr_measure.md` で実測）。
- `<font>` 属性、`<img>` の描画。
- exe の前進は `幅−1`（`+0x2c=0 / +0x30=-1`）。port は `幅` で 1px 広い（別チケット）。
