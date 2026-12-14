# 57 — IMG land: レイアウト＝ESM 属性、10 冊 failures=0、マーカー 6/8

計測日: 2026-12-14。commit `40171811`（app）+ `97d45535`（oracle）。
build `build_img_attrs.log` = BUILD SUCCESSFUL 2m 4s。端末 1920x1200（`canvasScale=1.2500`）。

## 1. 何を land したか

- 折返し幅・`IMG_OVERWIDTH`・`IMG_TALL` は **タグ属性**（`%i`、0x57834b/0x57837c）。
  DDS ヘッダは描画用だけ。`IMG_UNRESOLVED` は「描画だけ落ちた」の意味に変更。
- 画像は幅 W の分割不能な語として `lineW + W > 510` の加算前比較で折る
  （`i > start` の空行ガードは原作にも実質あり、0x57737b）。
- 高さは和に入れない（`acc + 0`、v904）。白紙ページは出ない。
- トークン幅のスケールは **canvasScale**（fscale / mult = 1.25）。本文の 1.15 は掛からない。

## 2. provisional 10 冊（`--include-provisional`）

```text
books=10 failures=0 bodyChars_mismatch=0 linecount_mismatch=0
        row_mismatch=0 width_mismatch=0
```

- 修正前は 0x3AA3 / 0x228F1（490x650）で line0 が 1 文字短く、行数 5/6 対 3/4。
  原因はトークンに 1.15 を掛けていたこと（490×1.4375 = 704 > 637.5）。
  1.25 に直すと 612.5 + 空白で行内に収まり、dev と一致した。
- strict 25 冊（IMG 無し）は別ログ（31）で `books=25 failures=0` のまま。

## 3. マーカー（10 冊、属性由来）

```text
book（ログの表示名）                  imgs  ow  tall  pages
16 Accords of Madness, v. VI            1   0    0      2
0xCD31E 'Elder Scroll'                  1   1    1      1
0x22DB0 'Elder Scroll'（同名）           1   1    1      1
Mysterious Scroll                       1   1    1      1
Mythic Dawn Commentaries 2              8   0    0      2
New 'Doomstones' Series!                4   1    0      1
Oghma Infinium                          2   0    2      2
Pale Pass Map                           1   1    0      1
Tome of Unlife                          2   0    2      2
Wanted Poster                           1   1    1      1
TOTAL                                  19   6    8      -
```

- 期待値（ESM 属性）と一致: overwidth 6 / tall 8。0xCD31E と 0x22DB0 は同名のため
  ログ上の重複に見えるが、行は別に 2 本出ている。
- `IMG_UNRESOLVED` は 10 冊すべて（`AssetManager: File not found: Book/ElderScroll01.dds`）。
  描画は未実装（DDS 経路の別項目）。行区切りは属性で決まるので `failures` に影響しない。
- `pages=`: テキスト由来のみ（Mythic 2 / Oghma 2 / Tome 2 / 16 Accords 2、他 1）。
  **白紙ページ 0 件**（acc + 0 の帰結）。

## 4. 未確認

- 画像の描画（`Book/*.dds` の解決失敗。Textures BSA の経路）。
- 画像の後に本文がある本の重なり/押し出しの画素（描画後）。
- 白紙ページの有無の外部証拠（原作 PC）。
- Lane 2（DDS 実寸と属性の乖離率）: 行区切りは属性なので land を止めない。描画側の資料。

## 5. 追記（push ゲート・2026-12-14）

```text
gate1  host tests（HEAD、OBLIVION_ALLOW_WSL=1）: ALL GREEN（0 failed / 0 skipped）
gate2  新ビルド（40171811）で strict 25 冊を再測:
       compare_wraplines.py → books=25 failures=0
       pages= は 31 ログの冊別値と compared=25 mismatched=0（旧合計 29）
```

- `stripMarkup` は 887 冊共通の経路なので、旧ログの failures=0 では足りない。
  新ビルドで strict 25 の行区切りと `pages=` が全冊一致したことをここに固定する。
- 初回 open が落ちる現象（chargen 直後の数回）があり、ウォームアップ 2 回の後に
  25 冊を取得した。冊数が足りない run は `books=` と `compared=` で検出できる。

### 描画の接続率

- `IMG_UNRESOLVED` は **10/10 冊（全画像）**。ログは `AssetManager: File not found:
  Book/ElderScroll01.dds` で、**DDS 解決率 0%**。`Book/` 始まりのパスに `Textures\`
  前置と BSA 選択が入っていないためと思われるが、**推測で直さない**（描画の別項目）。
- したがって `w_esm = w_dds` の一致率はまだ測れない（w_dds は常に 0）。
  描画接続後に、乖離した冊と src を列挙する。
- `40171811`（app）と `97d45535`（oracle ×1.25）は**対で使う**。片方だけを
  bisect すると app 側が赤になる。
