id: v921
title: v921 — scrollbar アトラス（all_general_scrollbar.dds）の crop 定義と 9-slice 判定
claim: marker の cropx 既定 0 は v688 の記載（tmp/re/v688_scroll_marker.md、STATE.md 2026-12-04 節）と一致。top も cropx/cropy タグを持たないので 0,0。[部分確定]
status: confirmed
kind: 確定
targets: 0x543, 0x58F1AC, 0x58F1C6, 0x58F1D6
evidence: 確定(命令), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x58F1AC, status: hypothesis, text: "`du = width / filewidth`、`dv = height / fileheight`（`0x58F1AC` / `0x58F1C6` 系、`/mnt/d/re/objdump_text.txt:578637-578658`）。"}
  - {target: 0x40, status: hypothesis, text: "既定 `filewidth = texW = 64`、`fileheight = texH = 128`（zoom=100、`[esi+0x40]=1.0`、v755 §3）。`[確定(命令)]`（v755 の実読・本回は objdump 行の存在のみ再確認）"}
  - {target: 0x32, status: hypothesis, text: "top     x=0, y=-32（親=bar, y=-me.height）                          20 x 32     x[0,20)  y[0,32)            (0.0000,0.0000)-(0.3125,0.2500)             x=0..19 y=0..31（20x32、上矢印）"}
  - {target: 0x32, status: hypothesis, text: "bottom  x=0, y=543（親=bar, y=parent.height）                       20 x 32     x[0,20)  y[98,130)           (0.0000,0.765625)-(0.3125,1.015625)         y96..127 が本来の下矢印（20x32）。crop 内は y98..127 の 18x30"}
  - {target: 0x32, status: hypothesis, text: "- 左列 x0..19: y0..31 上矢印（20x32）、y32..73 中央ノブ（14x42）、y74..95 は x7..11 の縦ステム、y96..127 下矢印（20x32）。"}
  - {target: 0x58F1AC, status: hypothesis, text: "9-slice の「角を固定して辺だけ伸ばす」分割処理はこの経路に無い（`0x58F1AC`..`0x58F1D6`、`tmp/re/v755_9slice_uv.md` §2）。`[確定(命令)]`"}
  - {target: 0x543, status: hypothesis, text: "- bar は 1 枚の縦線画像を 20x543 の矩形へ割り当てる（伸縮/繰り返しの別問題は §停止条件判定の未確認参照）。`[部分確定]`"}
  - {target: 0x32, status: hypothesis, text: "- **差 0 のパーツ**: `top` の crop 範囲 x[0,20) y[0,32) 内の alpha>0 bbox は 20x32 @(0,0) で、描画矩形 20x32 と**寸法差 0**（clamp 切れなし）。`marker` も crop 高 42 に対し内容高 42 で高さ方向の差は 0（幅は内容 14 対 矩形 20 で左右 3px ずつ透明余白）。`[部分確定]`（実行で観測）"}
  - {target: 0x543, status: hypothesis, text: "- **差があるパーツ**: `bar` の crop 範囲 20x543 に対し内容は x39..43 の 5x128 の縦線のみ（幅 -15、高さは 128 行を 543 へ伸縮/繰り返し）。`bottom` は内容が crop 範囲の先頭 2 行外と下端 2 行外にまたがる。`[部分確定]`"}
値表: claims.tsv#46955-46963, targets.tsv

# v921 — scrollbar アトラス（all_general_scrollbar.dds）の crop 定義と 9-slice 判定

計測日: 2026-12-15。Lane O（read-only: `app/` 編集なし・端末なし・commit なし・正典 read-only）。
正典: `tools/BSAFileExtractor/extracted/menus/prefabs/vertical_scroll.xml`（md5 `ebd9690769a84663261e369c1cff3d05`）、
`tools/BSAFileExtractor/extracted/menus/book_menu.xml`（md5 `df24acaa2a0724482e538e574b7b3833`）。
テクスチャ: `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion - Textures - Compressed.bsa` の
`textures\menus\shared\all_general_scrollbar.dds` を `/tmp/opencode/v913_scroll/` へ抽出したもの（`tmp/re/v913_scroll_textures.md`）。
デコード: Pillow 13.0 と `app/src/main/cpp/assets/dds_decode.h` の `decodeDds()` で一致を確認済み（v913 追記）。

## 質問

1. `all_general_scrollbar.dds`（DXT3 64x128）の bar / marker / top / bottom の cropx / cropy 定義行を、`vertical_scroll.xml` と `book_menu.xml` から列挙する。
2. 各パーツの実際の描画矩形・crop 範囲・9-slice か単純 crop かを XML 行番号付きで整理する。
3. 停止条件に当たったら止まり、未確認を明記する。

## 事実

### 1. cropx / cropy 定義行の列挙 [部分確定]（XML 実読）

```text
パーツ   定義箇所                     行          タグ / 値
bar      book_menu.xml:337-373        book:338    include src="vertical_scroll.xml"（prefab を展開）
         prefab（vertical_scroll.xml） prefab:5    filename Menus\Shared\all_general_scrollbar.dds
                                       prefab:6    cropx 32
                                       prefab:7    width 20
                                       prefab:8    height 300（book 側で上書き）
                                       prefab:12   x 0（book 側で上書き）
                                       prefab:13   y 0（book 側で上書き）
         book 側上書き                 book:340    depth 5
                                       book:341-344 x = book_scroll_window.width + 32
                                       book:345    y 32
                                       book:346-349 height = book_scroll_window.height - 80
                                       （cropx 32 / width 20 の上書きなし → prefab 値が実効）
top      prefab:78-91                 prefab:81   filename Menus\Shared\all_general_scrollbar.dds
                                       （cropx/cropy タグなし → 既定 0）
                                       prefab:83   width 20
                                       prefab:84   height 32
                                       prefab:85   x 0
                                       prefab:86-89 y = 0 - me().height
bottom   prefab:93-106                prefab:96   filename Menus\Shared\all_general_scrollbar.dds
                                       prefab:97   cropy 98
                                       （cropx タグなし → 既定 0）
                                       prefab:99   width 20
                                       prefab:100  height 32
                                       prefab:101  x 0
                                       prefab:102-104 y = parent().height
marker   prefab:108-159               prefab:111  filename Menus\Shared\all_general_scrollbar.dds
         （実名 vertical_scroll_marker） prefab:112 cropy 32
                                       （cropx タグなし → 既定 0）
                                       prefab:114  width 20
                                       prefab:115  height 42
                                       prefab:116  x 0
                                       prefab:117-125 y = (parent.height - me.height) * ((_value_scrolled_to - parent.user1) / parent._scrollable_range)
```

- marker の cropx 既定 0 は v688 の記載（`tmp/re/v688_scroll_marker.md`、`STATE.md` 2026-12-04 節）と一致。top も cropx/cropy タグを持たないので 0,0。`[部分確定]`
- bar の親コンテナ `book_scroll_window`: `book_menu.xml:322-336`（width = BookMenu.user4 + 20、height = roller.y - 116、x 115、y 156、`clipwindow`）。BookMenu.user4 は scroll 時（user0=false）`copy 260 (onlyifnot user0) + add 510 = 770`（`book_menu.xml:16-20`、`book_menu.xml:11` の `user0 &false;`）。よって設計値で window.width=790、window.height=623（v911: roller.y=739）。`[部分確定]`（XML 実読＋算術）

### 2. 描画矩形と crop 範囲（64x128 アトラス） [部分確定]（XML・ヘッダ・画素計測）

UV の原作規則（v755 で命令確認済み、`docs/todo.md:94`）: `u0 = cropx / filewidth`、`v0 = cropy / fileheight`、
`du = width / filewidth`、`dv = height / fileheight`（`0x58F1AC` / `0x58F1C6` 系、`/mnt/d/re/objdump_text.txt:578637-578658`）。
既定 `filewidth = texW = 64`、`fileheight = texH = 128`（zoom=100、`[esi+0x40]=1.0`、v755 §3）。`[確定(命令)]`（v755 の実読・本回は objdump 行の存在のみ再確認）

```text
パーツ  描画矩形（親ローカル）                                      幅x高        crop 範囲（ソース px）       UV (u0,v0)-(u1,v1)                         同範囲の alpha>0 実内容
bar     x=window.w+32 (=822), y=32（親=book_scroll_window）        20 x 543    x[32,52) y[0,543)           (0.5000,0.0000)-(0.8125,4.2421875)          x=39..43 y=0..127（5x128、縦線）
top     x=0, y=-32（親=bar, y=-me.height）                          20 x 32     x[0,20)  y[0,32)            (0.0000,0.0000)-(0.3125,0.2500)             x=0..19 y=0..31（20x32、上矢印）
marker  x=0, y=501*ratio（親=bar）                                  20 x 42     x[0,20)  y[32,74)           (0.0000,0.2500)-(0.3125,0.578125)           x=3..16 y=32..73（14x42、中央ノブ）
bottom  x=0, y=543（親=bar, y=parent.height）                       20 x 32     x[0,20)  y[98,130)           (0.0000,0.765625)-(0.3125,1.015625)         y96..127 が本来の下矢印（20x32）。crop 内は y98..127 の 18x30
```

- bar の描画高さ: `book_scroll_window.height - 80` = 623 - 80 = 543（v911 の 543 と一致）。`[部分確定]`（算術）
- marker の y 係数 `501 = 543 - 42` は v911 の `marker.user8 = 501/range` と一致。`[部分確定]`（算術）
- アトラスの画素配置（DXT3 64x128、`/tmp/opencode/v921_bbox.py` 実行で観測）: alpha>0 は x0..19（左列）と x39..43（右列の縦線）のみ。x20..38 と x44..63 は完全透明。
  - 左列 x0..19: y0..31 上矢印（20x32）、y32..73 中央ノブ（14x42）、y74..95 は x7..11 の縦ステム、y96..127 下矢印（20x32）。
  - 右列 x32..51（bar の cropx=32）内には x39..43 の 5px 縦線が全 128 行にわたり不透明。`[部分確定]`（実行で観測）

### 3. 9-slice か単純 crop か [部分確定]（XML 実読）／[確定(命令)]（原作 UV 式）

- **4 パーツとも 9-slice ではなく「単純 crop（アトラスの副矩形 1 枚）」**。XML に 9-slice の角/辺/中央分割や tile 指定は無く、各パーツは 1 個の `<image>` に対し
  `filename` + `cropx`/`cropy`（省略時 0）+ `width`/`height` だけを持つ。`[部分確定]`
- 原作の画像 UV は `u0=cropx/filewidth, du=width/filewidth, v0=cropy/fileheight, dv=height/fileheight` の副矩形正規化で、
  9-slice の「角を固定して辺だけ伸ばす」分割処理はこの経路に無い（`0x58F1AC`..`0x58F1D6`、`tmp/re/v755_9slice_uv.md` §2）。`[確定(命令)]`
- bar は 1 枚の縦線画像を 20x543 の矩形へ割り当てる（伸縮/繰り返しの別問題は §停止条件判定の未確認参照）。`[部分確定]`

### 4. seam / 欠損の実測（2px 超過）

- **bottom**: `cropy 98 + height 32 = 130 > fileheight 128`。crop 範囲 y[98,130) は 2px 分テクスチャ下端を超える。本来の下矢印画素は y96..127 にあり、crop は先頭 2 行（y96..97）を落とし、下端 2 行を範囲外から読む形になる。`[部分確定]`（XML とヘッダ・画素実測の突合）
- **bar**: `height 543 > fileheight 128` のため `dv = 543/128 = 4.2421875 > 1`、`v` が [0,1] を超える。縦線は全 128 行使って同一列が不透明なので、clamp でも repeat でも見た目は縦線のままになり得るが、テクスチャのサンプラ状態（wrap/clamp）は未確認。`[部分確定]`（式と画素）／挙動は未確認

## 陰性対照

- **差 0 のパーツ**: `top` の crop 範囲 x[0,20) y[0,32) 内の alpha>0 bbox は 20x32 @(0,0) で、描画矩形 20x32 と**寸法差 0**（clamp 切れなし）。`marker` も crop 高 42 に対し内容高 42 で高さ方向の差は 0（幅は内容 14 対 矩形 20 で左右 3px ずつ透明余白）。`[部分確定]`（実行で観測）
- **差があるパーツ**: `bar` の crop 範囲 20x543 に対し内容は x39..43 の 5x128 の縦線のみ（幅 -15、高さは 128 行を 543 へ伸縮/繰り返し）。`bottom` は内容が crop 範囲の先頭 2 行外と下端 2 行外にまたがる。`[部分確定]`

## 停止条件判定

```text
明示停止条件: なし（停止条件は前回分から解除済み）。
ただし原作の描画挙動として次の 2 点が未確定のため、描画実装の断定はここで止める。
  1) bottom の cropy 98 + height 32 = 130 > 128（2px 超過）をエンジンがどうサンプルするか
     （clamp / repeat / テクスチャ外 [0..1] 超え UV の扱い）。STATE.md 2026-12-04 節でも未確認と記載。
  2) bar の height 543 / fileheight 128 = 4.242 で v > 1 になる際のサンプラ設定（wrap/clamp）。
```

## 未確認

- bottom の 2px 超過（y96..97 欠落・y128..129 範囲外読み）のエンジン実挙動。
- bar の v > 1（543/128）のサンプラ設定（repeat か clamp か）と、原作の描画で縦線がどう補間されるか。
- `all_general_scrollbar.dds` の左列 y74..95 のステム（22px）がどの要素から使われるか（top y0..31 / marker y32..73 / bottom y96..127 のどれにも含まれない）。
- `book_scroll_window` の clipwindow と top(y=-32)/bottom(y=543) のクリップ端（window.height=623 との関係）。

## 次

- 上記 1) 2) のサンプラ/UV 処理を原作命令（画像描画のテクスチャ設定・UV クランプ）で確認する。
- 確認後に bar/top/marker/bottom の移植側 UV 規則（crop 副矩形 1:1 か、bbox 端クロップか）を裁定する。
