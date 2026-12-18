id: v882
title: v882 レーンAI: port のフォント資産・fontSize 経路（read-only）
claim: 実測 co-run: cp=32 の f[1..f[13]] は全て 0 で f[12] のみ 11。空 record 判定 :959 を通るため glyph は合成される。
status: hypothesis
kind: 推測
targets: 0x828, 0x858, 0xB12E1C
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "- 原作 `0xB12E1C` のポインタ列 `[Kingthings_Regular, Kingthings_Shadowed, Tahoma, Daedric, Handwritten]`（1-based、`docs/agent/longrun_state.md:354-356`）との対応:"}
  - {target: -, status: hypothesis, text: "- cp=32 の record は `296 + 32*56 = 2088`（0x828）、`f[12]` は +48 = 0x858。python で `f[12]=11.0`。"}
値表: claims.tsv#44711-44712, targets.tsv

# v882 レーンAI: port のフォント資産・fontSize 経路（read-only）

作業日: 2026-12-13（検証のみ。ソース・資産は変更していない）

## 事実

### F1. `app/src/main/assets/fonts/` の `.fnt` は 5 本（欠落なし）

```text
bytes   fontSize  space_f12  md5                               file
14632   55.0      19.0       e8cc736027983703bd04af1c6b86c1e9  daedric_font.fnt
14632   57.0      17.0       e1e5940c953a72b451ed7c3f43b5b078  handwritten.fnt
14632   28.0      11.0       9f282ce08a883ec0d360a42373950fee  kingthings_regular.fnt
14632   35.0      14.0       f889c5c926da74de85ef313cc386562f  kingthings_shadowed.fnt
14632   22.0       8.0       7046ea6bc6bbe2bf1b46d7b5e766999f  tahoma_bold_small.fnt
```

- 出典: `ls -l app/src/main/assets/fonts/*.fnt` / `python3` で offset 0（float）と offset `296+32*56+48`（=f[12]）を `struct.unpack`。
- 全ファイル 14632 B = 296 + 256×56（`ls -l`、`python3` の len）。`.fnt` は `app/src/main/` 配下にこの 5 本だけ（`find app -name '*.fnt'` → TOTAL=5、`glob app/src/main/**/*.fnt` → 5）。
- 要求された 5 書体はファイル名（小文字 snake、Daedric は `daedric_font`、Tahoma は `tahoma_bold_small`）で全在。欠落 0。
- 同ディレクトリには port 追加の TTF もある: `KingthingsPetrockLight.ttf` / `NotoSansJP-Regular.ttf` / `SAIMOJI_Hokkyoku.ttf` / `TKaisho-GT01.ttc`。`font_atlas.json` は上記 5 書体の `font_size` を .fnt と同値で持つ（`valid_glyphs: 0` は未使用の inspector 出力）。

### F2. fontSize は定数ではなく `.fnt` offset 0 から読む

- `app/src/main/cpp/ui/text_renderer.cpp:914` `float fontSize;`
- `app/src/main/cpp/ui/text_renderer.cpp:915` `memcpy(&fontSize, fntBuf + 0, 4);`
- `app/src/main/cpp/ui/text_renderer.cpp:919` `oblivionFonts[idx].fontSize = fontSize;`
- 宣言は `app/src/main/cpp/ui/text_renderer.h:134` `float fontSize;`（`OblivionFontAtlas`）。
- 使用は描画 `text_renderer.cpp:672`、計測 `text_renderer.cpp:734`、cap 高 `text_renderer.cpp:782`、CJK 混合比 `text_renderer.cpp:737`。
- したがって `kingthings_regular` の 28 はコード定数ではなく、`kingthings_regular.fnt` の先頭 4 B（`0000 e041` = 28.0f）由来。

### F3. `22.0f` の意味（scale の基準 em）

- `text_renderer.cpp:672` `float fontScale = scale * (atlas.fontSize / 22.0f) * fontSizeMultiplier_;`
- `text_renderer.cpp:734` 同式（`getTextWidth` の Oblivion 分岐）
- `text_renderer.cpp:782` `atlas.capBaseline * scale * (atlas.fontSize / 22.0f) * fontSizeMultiplier_`
- 計測: 5 本のうち fontSize が 22 なのは `tahoma_bold_small.fnt` のみ（F1 表）。
- 意味（推定）: 呼び出し側の `scale=1.0` を「Tahoma Bold Small の 22 px em」に合わせる正規化。各 atlas は `fontSize/22` で拡大される（Kingthings_Regular は 28/22 = 1.2727）。「22 の根拠が Tahoma」は値の一致からの推定で、式の近傍にコメントは無い。

### F4. `fontSizeMultiplier_ = 1.15` はどこで乗るか（本文と title で同じ）

- 既定値: `app/src/main/cpp/ui/text_renderer.h:251` `float fontSizeMultiplier_ = 1.15f;`
- 乗る箇所は 3 つだけ: 描画 `text_renderer.cpp:672`、幅計測 `text_renderer.cpp:734`、cap 高 `text_renderer.cpp:782`。
- book の本文と title は同じ倍率を通る（個別引数は無い）。差は `scale` だけ:
  - title: `app/src/main/cpp/ui/ui_book_reader.cpp:399-400` `renderText(bookTitle, ..., 1.15f)`
  - 本文: `app/src/main/cpp/ui/ui_book_reader.cpp:422-423` `renderText(line, ..., 0.85f)`
  - 折返し計測も 0.85: `ui_book_reader.cpp:306`（`bodyScale = 0.85f`）、`ui_book_reader.cpp:325`
- 例外はメインメニューの title screen だけ: `app/src/main/cpp/ui/title_screen.cpp:565` で一時的に `setFontSizeMultiplier(1.0f)`、`title_screen.cpp:583` で復元（`render()` の `title_screen.cpp:503` / `532` から呼ぶ）。
- 実行時に全体を変える経路: `app/src/main/cpp/ui/game_console.cpp:864`（`fontsize <mult>`、clamp 0.5–2.0 は `text_renderer.cpp:1183`）。

### F5. `FontType` enum と `.fnt` 解決経路、原作 font table との対応

- enum: `app/src/main/cpp/ui/text_renderer.h:18-26`
  `Roboto=0 / Daedric=1 / KingthingsRegular=2 / KingthingsShadowed=3 / Handwritten=4 / TahomaBoldSmall=5 / COUNT=6`
- 解決: `app/src/main/cpp/ui/text_renderer.cpp:1101-1108` のローカル `fontFiles[]` を `idx`（`static_cast<int>(type)`）で引く（`:1109-1114`）。Roboto(0) は Daedric のパスを持つが `:1110` の `idx < 1` で弾かれ、`.fnt` を読まない。
- 原作 `0xB12E1C` のポインタ列 `[Kingthings_Regular, Kingthings_Shadowed, Tahoma, Daedric, Handwritten]`（1-based、`docs/agent/longrun_state.md:354-356`）との対応:

```text
原作 face(1-based)  名前                  port FontType(0-based)  port ファイル
1                   Kingthings_Regular    KingthingsRegular(2)    kingthings_regular.fnt
2                   Kingthings_Shadowed   KingthingsShadowed(3)   kingthings_shadowed.fnt
3                   Tahoma                TahomaBoldSmall(5)      tahoma_bold_small.fnt
4                   Daedric               Daedric(1)              daedric_font.fnt
5                   Handwritten           Handwritten(4)          handwritten.fnt
```

- 変換関数: `app/src/main/cpp/ui/menu_ui_builder.cpp:44-63`（`xmlFontToFontType`、`case 1..5` → 2/3/5/1/4、既定 2）。`menu_ui_builder.cpp:51` `kDefaultFontType = 2`。
- 注意: enum 順は原作 1-based 順と一致しない（Daedric が 1、Tahoma が 5）。生番号を cast してはいけない（`menu_ui_builder.cpp:44-48` のコメントも同旨）。

### F6. book reader は base font を指定していない（active font 依存）

- `ui_book_reader.cpp` に `setActiveFont` 呼び出しは 0 件（`grep -n "FontType\|setActiveFont\|getActiveFont" app/src/main/cpp/ui/ui_book_reader.cpp` は `getFontTypeName(getActiveFont())` のログ `:330` のみ）。
- `setBookStyle(true/false)` は CJK 顔（TKaisho/SAIMOJI）の切替だけで、Latin の active font は変えない: `ui_book_reader.cpp:283` / `:291` / `:322`、実体 `text_renderer.h:77`。
- 描画は `renderText(text, x, y, color, scale)`（`ui_book_reader.cpp:399` / `:422` / `:437` / `:450` / `:460`）で、これは `activeFont` を読む: `text_renderer.cpp:417` / `:428`。
- 既定の active font は起動時に `KingthingsRegular`: `app/src/main/cpp/engine/renderer.cpp:9666-9669`。ただしレイアウト計測フックが `setActiveFont(...)` を復元せずに呼ぶ: `app/src/main/cpp/ui/menu_ui_instantiator.cpp:108`。よって book の base は「active font 依存」で、コード上の固定指定は無い。
- 参考（主張であり本調査のコード追跡外）: `docs/agent/longrun_state.md:358` は実測時点の active font を Tahoma Bold Small（22）と記録している。`renderer.cpp:4741-4764` の `openBook` も font を切り替えない。

### F7. `kingthings_regular.fnt` の fontSize=28 / space f[12]=11

- ファイル先頭 4 B: `xxd -l 64` → `0000 e041` = 28.0f。python `struct.unpack_from('<f', b, 0)` → `28.0`。
- cp=32 の record は `296 + 32*56 = 2088`（0x828）、`f[12]` は +48 = 0x858。python で `f[12]=11.0`。
- ローダ側の対応: `text_renderer.cpp:956` `if (cp == 32) spaceAdvance = f[12];`、`:980` `space.advance = spaceAdvance > 0.0f ? spaceAdvance : fontSize * 0.35f;`、`:984` で `glyphs[32]` に登録。
- 実測 co-run: cp=32 の f[1..f[13]] は全て 0 で f[12] のみ 11。空 record 判定 `:959` を通るため glyph は合成される。

## 判定

```text
条件1 .fnt 5 本の有無とサイズ           PASS（F1、5/5 在、各 14632 B）
条件2 fontSize の取得元を file:line で  PASS（F2、cpp:914-920、offset 0）
条件3 22.0f と 1.15 の位置を file:line  PASS（F3/F4、672/734/782、h:251）
条件4 book の base font 指定有無        PASS（F6、指定なし＝active font 依存）
条件5 Kingthings_Regular 28 / f12=11   PASS（F7、実ファイルで確認）
条件6 陰性対照（Foo.fnt が 0 件）        PASS（下節）
条件7 app/rust/tools を編集していない    PASS（本レポート以外の書き込みなし）
```

## 陰性対照

```text
ls app/src/main/assets/fonts/Foo.fnt 2>/dev/null | wc -l   -> 0
ls app/src/main/assets/fonts/*.fnt | wc -l                 -> 5
ls app/src/main/assets/fonts/Foo.fnt                        -> exit 2（No such file or directory）
find app -name '*.fnt' -not -path '*/build/*' | wc -l       -> 5
```

- 存在しない名前では 0 件、実在 glob では 5 件。計器（ls/find）は「無い」を 0 として返す。

## 未確認

- `22.0f` が Tahoma の 22 を基準に選ばれたという意図はコメントに無い（値の一致による推定）。コミット履歴は追っていない。
- book を開いた瞬間の active font が実際に何かは、本調査では実行ログを取っていない（`longrun_state.md:358` の Tahoma 22 は既存記録の引用）。
- `spawn` した `find app` は build 除外で 5 件を返したが、`app/build/` 等の生成物は対象外にした。

## 文書とコードの不一致（報告）

- `app/src/main/cpp/ui/text_renderer.h:116` は glyph record を「offset 344, stride 56」と書くが、実装は `text_renderer.cpp:939` `GLYPH_START_OFFSET = 296` で読む。ファイル長 14632 = 296 + 256×56 が 296 を裏付ける（344 だと 344 + 14336 = 14680 で 48 B 余る）。コメント側が古い。
- `text_renderer.h:116` のコメントは「record」を 14 floats とするが、実装の field 対応（`text_renderer.cpp:924-934`）と一致しており、offset のみ不一致。

## 次

- 修正はしない（本レーンは read-only、指示どおり）。
- book base font を原作どおり `FontType::KingthingsRegular` に固定するかは別チケットの裁定事項（`longrun_state.md:362` が次工程として挙げている）。本レポートは現状が「無指定・active font 依存」であることの証拠まで。
