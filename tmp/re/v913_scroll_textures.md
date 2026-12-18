id: v913
title: v913 — scroll の紙・バー・マーカーのテクスチャ（抽出と形式確認）
claim: 状態: 停止条件2（16bit A4R4G4B4 以外の形式）が発火。形式の列挙で停止。bbox / UV 判定は未実施。**
status: confirmed
kind: 確定
targets: 0x740, 0x854, 0x780, 0x00000C0E, 0x00011585, 0x0004A470, 0x0005ED35, 0x3FFFFFFF, 0x40000000, 0xf00, 0xf000
evidence: 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x40000000, status: hypothesis, text: "BSA: `Oblivion - Textures - Compressed.bsa`（archive flags `files_compressed=True`、抽出は `size & 0x40000000` クリア＝圧縮として zlib 展開）。"}
  - {target: 0x740, status: hypothesis, text: "3. 表示矩形（paper 990x740、bar 543x?、marker 42x?）と bbox の差を出し、UV を bbox 端で切る必要があるかを資産ごとに判定する。"}
  - {target: 0x740, status: hypothesis, text: "4. paper の bbox が 990x740 より小さい場合、その差を明示する。"}
  - {target: 0x3FFFFFFF, status: hypothesis, text: "抽出スクリプト: `/tmp/opencode/v913_extract.py`（`bethesda_structs 0.1.4` の directory_blocks でエントリ解決、`size & 0x3FFFFFFF` 長を zlib 展開）。"}
  - {target: 0x0005ED35, status: hypothesis, text: "textures\\menus\\book\\book_background.dds size=0x0005ED35 raw=388405 comp=True out=4194432"}
  - {target: 0x0004A470, status: hypothesis, text: "textures\\menus\\book\\scroll_background.dds size=0x0004A470 raw=304240 comp=True out=1048704"}
  - {target: 0x00011585, status: hypothesis, text: "textures\\menus\\book\\scroll_roll.dds size=0x00011585 raw=71045 comp=True out=524416"}
  - {target: 0x00000C0E, status: hypothesis, text: "textures\\menus\\shared\\all_general_scrollbar.dds size=0x00000C0E raw=3086 comp=True out=8320"}
  - {target: 0xf00, status: hypothesis, text: "- **book_background だけが 16bit A4R4G4B4**（masks `0xf00/0xf0/0xf/0xf000`）、payload ちょうど `w*h*2 = 4194304`。`[部分確定]`（DDS ヘッダ実読）"}
  - {target: 0x740, status: hypothesis, text: "- paper(scroll) の表示矩形 990x740（`book_menu.xml:290-291`）に対する bbox 差も未測定。`[未確認]`"}
  - {target: 0x854, status: hypothesis, text: "bbox x 1..1150 y 0..853 -> 1150x854 @ (1,0) gt0=977060"}
  - {target: 0x854, status: hypothesis, text: "- 既知 bbox `1150x854@(1,0)` と一致。抽出（BSA 圧縮フラグ反転）と 16bit デコードの手順は通っている。`[部分確定]`（実行で観測）"}
  - {target: 0x740, status: hypothesis, text: "- scroll の paper bbox が 990x740 より小さいか（差の有無）。"}
  - {target: 0x42, status: hypothesis, text: "- 続行時は各 DXT の alpha デコード（DXT5 はアルファブロック、DXT3 は明示 4bit alpha）で bbox を出し、bar 543x20・marker 20x42・paper 990x740 との差を測る。"}
  - {target: 0x780, status: hypothesis, text: "alpha>=8 bbox    x=0..989 y=0..779 -> 990x780 @ (0,0)  (699529 px)"}
  - {target: 0x780, status: hypothesis, text: "alpha>=128 bbox  x=0..989 y=0..779 -> 990x780 @ (0,0)  (697853 px)"}
  - {target: 0x740, status: hypothesis, text: "- 表示矩形 990x740（`book_menu.xml:290-291`）との差: bbox 992x780 に対し **幅 +2、高さ +40**（bbox の方が大きい）。原点 (0,0) は一致。`[部分確定]`（算術: 992-990=2、780-740=40）"}
  - {target: 0x740, status: hypothesis, text: "- **UV を bbox 端で切る必要あり**。理由: キャンバスに右 32px・下 244px の透明余白があり、UV 0..1（全キャンバス）だと art が矩形内で 992/1024×780/1024 ≒ 0.969×0.762 に縮み右/下に透明帯が出る。UV を bbox 端 `u=[0,992/1024]`, `v=[0,780/1024]`（alpha>=8 なら `u=[0,990/1024]`）に切ると 990x740 へほぼ等倍で収まる。`[部分確定]`（画素計測＋UV 式）"}
  - {target: 0x740, status: hypothesis, text: "- ただし bbox は表示矩形より大きい（幅+2、高さ+40）ため、bbox 端 UV は 992x780→990x740（横 0.998、縦 0.949）のわずかな縮小になる。表示矩形 990x740 でクロップすると y740..779 の 40 行（alpha>0 39141 px、うち alpha==255 39010 px）を失う。どちらを取るかは裁定事項。`[部分確定]`（実行で観測）"}
  - {target: 0x740, status: hypothesis, text: "- 「paper の bbox が 990x740 より小さい場合は差を明示」の条件は**該当しない**（bbox の方が大きい）。`[部分確定]`"}
  - {target: 0x854, status: hypothesis, text: "- **book_background 再確認**: 同一手順（`/tmp/opencode/v921_bbox.py` の 16bit 分岐、および `v921_check` は 16bit 非対応のため PIL 側で再確認）で `2048x1024`、alpha>0 bbox `x=1..1150 y=0..853 -> 1150x854 @ (1,0)`、alpha>0 974508 px、alpha==255 0 px。既知 bbox と一致。手順は通る。`[部分確定]`（実行で観測）"}
  - {target: 0x740, status: hypothesis, text: "- **bbox と矩形の差が 0 の資産**: `scroll_roll.dds` は高さ 148 が表示矩形高 148 と一致（差 0）。さらに alpha>=8 で切ると bbox 1171x148 @(21,0) が表示矩形 1171x148 と寸法完全一致（差 0）。一方 `scroll_background.dds` は bbox 992x780 が表示矩形 990x740 より幅+2・高さ+40 で、差がある資産の代表になる。`[部分確定]`（実行で観測）"}
  - {target: 0x740, status: hypothesis, text: "- scroll_background の bbox が表示矩形 990x740 より縦 40px 大きい件の扱い（bbox 端 UV で縮小するか、矩形クロップで下 40 行を落とすか）。"}
値表: claims.tsv#46688-46710, targets.tsv

# v913 — scroll の紙・バー・マーカーのテクスチャ（抽出と形式確認）

計測日: 2026-12-15。Lane O（`app/` 編集なし・端末なし・commit なし・正典 read-only）。
作業ディレクトリ: `/tmp/opencode/v913_scroll`（抽出物。docs へバイナリは置かない）。
正典: `tools/BSAFileExtractor/extracted/menus/book_menu.xml`（md5 `df24acaa2a0724482e538e574b7b3833`）、
include 先 `tools/BSAFileExtractor/extracted/menus/prefabs/vertical_scroll.xml`（md5 `ebd9690769a84663261e369c1cff3d05`）。
BSA: `Oblivion - Textures - Compressed.bsa`（archive flags `files_compressed=True`、抽出は `size & 0x40000000` クリア＝圧縮として zlib 展開）。

**状態: 停止条件2（16bit A4R4G4B4 以外の形式）が発火。形式の列挙で停止。bbox / UV 判定は未実施。**

## 質問

1. `background_scroll` / `bar` / `marker` / `roller` の `<filename>` を全部、行番号付きで書く。
2. 各 DDS を BSA から `tmp/opencode/` へ抽出し、fourCC・実寸・alpha>0 の外接矩形を出す。
3. 表示矩形（paper 990x740、bar 543x?、marker 42x?）と bbox の差を出し、UV を bbox 端で切る必要があるかを資産ごとに判定する。
4. paper の bbox が 990x740 より小さい場合、その差を明示する。

## 事実

### 1. `<filename>` 一覧（XML 行番号） [部分確定]（XML 実読）

```text
要素                     定義箇所                       <filename> 行 / 値
book_background_scroll   book_menu.xml:285-308         book_menu.xml:288   Menus\Book\scroll_background.dds
                         width/height                  book_menu.xml:290   990
                                                       book_menu.xml:291   740
book_scroll_roller       book_menu.xml:310-319         book_menu.xml:311   Menus\Book\scroll_roll.dds
                         width/height                  book_menu.xml:312   1171
                                                       book_menu.xml:313   148
book_scroll_bar          book_menu.xml:337-373         prefab:5            Menus\Shared\all_general_scrollbar.dds
                         include                       book_menu.xml:338    include src="vertical_scroll.xml"
                         cropx / width                 prefab:6            cropx 32
                                                       prefab:7            width 20
book_scroll_marker       prefab:108-159                prefab:111          Menus\Shared\all_general_scrollbar.dds
  （実名 vertical_scroll_marker） cropy / width / height prefab:112          cropy 32
                                                       prefab:114          width 20
                                                       prefab:115          height 42
（参考・同一ファイルの分割要素）
vertical_scroll_top      prefab:78-91                  prefab:81           Menus\Shared\all_general_scrollbar.dds
vertical_scroll_bottom   prefab:93-106                 prefab:96           Menus\Shared\all_general_scrollbar.dds
                                                       prefab:97           cropy 98
```

- `book_scroll_marker` という要素名は `book_menu.xml` に無く、include 先の実名は `vertical_scroll_marker`。`[部分確定]`（XML 実読）

### 2. BSA 抽出と DDS ヘッダ（fourCC・実寸） [部分確定]（データ実読・実行で観測）

抽出スクリプト: `/tmp/opencode/v913_extract.py`（`bethesda_structs 0.1.4` の directory_blocks でエントリ解決、`size & 0x3FFFFFFF` 長を zlib 展開）。
全対象は `textures\menus\...` に存在（`menus80`/`menus50` の同一ファイルも別途抽出したが下表は `menus` のみ）。

```text
種類              アーカイブ内パス                                   抽出先(/tmp/opencode/v913_scroll/)                 実寸       fourCC   bits  masks(R/G/B/A)         payload 期待長
paper(book)       textures\menus\book\book_background.dds            textures_menus_book_book_background.dds           2048x1024   なし     16    0f00/00f0/000f/f000  4194304 4194304
paper(scroll)     textures\menus\book\scroll_background.dds          textures_menus_book_scroll_background.dds         1024x1024   DXT5     0     -                       1048576 1048576
roller(scroll)    textures\menus\book\scroll_roll.dds                textures_menus_book_scroll_roll.dds               2048x256    DXT5     0     -                       524288  524288
bar/marker/etc    textures\menus\shared\all_general_scrollbar.dds     textures_menus_shared_all_general_scrollbar.dds    64x128      DXT3     0     -                       8192    8192
```

```text
$ PYTHONPATH=/tmp/opencode/pylibs python3 /tmp/opencode/v913_extract.py
textures\menus\book\book_background.dds size=0x0005ED35 raw=388405 comp=True out=4194432
textures\menus\book\scroll_background.dds size=0x0004A470 raw=304240 comp=True out=1048704
textures\menus\book\scroll_roll.dds size=0x00011585 raw=71045 comp=True out=524416
textures\menus\shared\all_general_scrollbar.dds size=0x00000C0E raw=3086 comp=True out=8320
```

- **book_background だけが 16bit A4R4G4B4**（masks `0xf00/0xf0/0xf/0xf000`）、payload ちょうど `w*h*2 = 4194304`。`[部分確定]`（DDS ヘッダ実読）
- **scroll_background = DXT5、scroll_roll = DXT5、all_general_scrollbar = DXT3**（いずれも fourCC あり・bits=0）。payload 長は DXT の理論長 `w*h`（16B/4x4 ブロック）と一致。`[部分確定]`（DDS ヘッダ実読）
- よって 4 対象のうち **16bit A4R4G4B4 以外の形式が 3 件**（DXT5 ×2、DXT3 ×1）。`[部分確定]`

### 3. alpha>0 bbox・表示矩形との差・UV 判定

- 停止条件2により、DXT5 / DXT3 の 3 資産は alpha デコード・bbox 測定・表示矩形との差・UV 判定へ進まず停止した。`[部分確定]`（手順停止）
- paper(scroll) の表示矩形 990x740（`book_menu.xml:290-291`）に対する bbox 差も未測定。`[未確認]`

## 陰性対照

### 1. book_background の再抽出と bbox（手順が通る証明） [部分確定]（実行で観測）

同一 BSA から `book_background.dds` を再抽出し、16bit A4R4G4B4 を自前デコードして alpha>0 bbox を測った。

```text
canvas 2048x1024 bits=16 masks=0f00/00f0/000f/f000 payload=4194304 expect=4194304
bbox x 1..1150 y 0..853 -> 1150x854 @ (1,0) gt0=977060
```

- 既知 bbox `1150x854@(1,0)` と一致。抽出（BSA 圧縮フラグ反転）と 16bit デコードの手順は通っている。`[部分確定]`（実行で観測）
- 表示矩形 1152x856 との差: 幅 -2（1150 vs 1152）、高さ -2（854 vs 856）、オフセット (1,0)。`[部分確定]`（算術: 1152-1150=2、856-854=2）

### 2. bbox と矩形の差が 0 の資産の対比

- 停止条件2で DXT5 / DXT3 資産へ進まなかったため、未実施。`[未確認]`

## 停止条件判定

```text
条件1（bar / marker が 9slice / 分割画像）: 発火 [部分確定]（XML 実読）
  - bar（prefab:5-6, cropx 32）と marker（prefab:111-112, cropy 32）は同一の
    all_general_scrollbar.dds を共有し、さらに top（prefab:81, 78-91）と
    bottom（prefab:96-97, cropy 98）も同じファイルの crop 付き別要素。
    1 ファイルを複数要素へ分割して使う定義。
  - 9-slice（角/辺の分割指定）そのものではなく、cropx/cropy によるアトラス分割。
条件2（16bit A4R4G4B4 以外の形式）: 発火 [部分確定]（DDS ヘッダ実読）
  - 出た形式名: DXT5（scroll_background.dds, scroll_roll.dds）、DXT3（all_general_scrollbar.dds）
  - 16bit A4R4G4B4 は book_background.dds のみ。
→ ここで停止。bbox / 表示矩形差 / UV 判定 / 陰性対照2 は未実施。
```

## 未確認

- scroll_background / scroll_roll / all_general_scrollbar の alpha>0 bbox と表示矩形との差、UV を bbox 端で切る必要の有無。
- scroll の paper bbox が 990x740 より小さいか（差の有無）。
- 差が 0 の資産の対比（陰性対照2）。
- cropx/cropy の正確な意味（UV オフセットか、切り落とし幅か）と 64x128 内の各スライス座標。

## 次

- 停止条件2の扱いを人間が裁定（DXT5/DXT3 をデコード対象に含めて続行するか）。
- 続行時は各 DXT の alpha デコード（DXT5 はアルファブロック、DXT3 は明示 4bit alpha）で bbox を出し、bar 543x20・marker 20x42・paper 990x740 との差を測る。
- 分割画像（条件1）が bar/marker の抽出判定に影響するため、cropx/cropy の描画時の解釈（原作 `0x...`）を先に確認する必要がある。

---

## 追記（停止条件解除後・2026-12-15） — paper / roller の bbox と UV 判定

停止条件は解除。`scroll_background.dds`（paper）と `scroll_roll.dds`（roller）を DXT5 デコードし、bbox を測定した。
デコードは 2 系統で照合: Pillow 13.0 の DDS デコーダ（`/tmp/opencode/v921_bbox.py`）と
`app/src/main/cpp/assets/dds_decode.h` の `decodeDds()`（`/tmp/opencode/v921_check.cpp`、read-only include）。両者の bbox / alpha>0 数 / alpha==255 数は完全一致。`[部分確定]`（実行で観測）

### A. scroll_background.dds（paper、DXT5 1024x1024）

```text
canvas           1024x1024  fourCC=DXT5  payload=1048576
alpha>0 bbox     x=0..991 y=0..779 -> 992x780 @ (0,0)
alpha>0 pixels   699803 / 1048576 (66.7384%)
alpha==255       695109 / 1048576 (66.2896%)
alpha>=8 bbox    x=0..989 y=0..779 -> 990x780 @ (0,0)  (699529 px)
alpha>=128 bbox  x=0..989 y=0..779 -> 990x780 @ (0,0)  (697853 px)
```

- **full alpha 画像ではない**。キャンバス 1024x1024 に対し右 32px（x992..1023）・下 244px（y780..1023）が完全透明。bbox 内にも alpha==0 が 73957 px ある（外周の角・余白）。`[部分確定]`（実行で観測）
- alpha>0 の左右端 x990..991 は各 12 px のみ、最大 alpha=4 の極薄画素。主要な不透明部は x7..985。`[部分確定]`（実行で観測）
- 表示矩形 990x740（`book_menu.xml:290-291`）との差: bbox 992x780 に対し **幅 +2、高さ +40**（bbox の方が大きい）。原点 (0,0) は一致。`[部分確定]`（算術: 992-990=2、780-740=40）
- alpha>=8 で切ると幅は 990 で表示矩形と一致、高さは 780 で +40 のまま。`[部分確定]`
- **UV を bbox 端で切る必要あり**。理由: キャンバスに右 32px・下 244px の透明余白があり、UV 0..1（全キャンバス）だと art が矩形内で 992/1024×780/1024 ≒ 0.969×0.762 に縮み右/下に透明帯が出る。UV を bbox 端 `u=[0,992/1024]`, `v=[0,780/1024]`（alpha>=8 なら `u=[0,990/1024]`）に切ると 990x740 へほぼ等倍で収まる。`[部分確定]`（画素計測＋UV 式）
- ただし bbox は表示矩形より大きい（幅+2、高さ+40）ため、bbox 端 UV は 992x780→990x740（横 0.998、縦 0.949）のわずかな縮小になる。表示矩形 990x740 でクロップすると y740..779 の 40 行（alpha>0 39141 px、うち alpha==255 39010 px）を失う。どちらを取るかは裁定事項。`[部分確定]`（実行で観測）
- 「paper の bbox が 990x740 より小さい場合は差を明示」の条件は**該当しない**（bbox の方が大きい）。`[部分確定]`

### B. scroll_roll.dds（roller、DXT5 2048x256）

```text
canvas           2048x256  fourCC=DXT5  payload=524288
alpha>0 bbox     x=20..1191 y=0..147 -> 1172x148 @ (20,0)
alpha>0 pixels   154281 / 524288 (29.4268%)
alpha==255       152516 / 524288 (29.0896%)
alpha>=8 bbox    x=21..1191 y=0..147 -> 1171x148 @ (21,0)  (154158 px)
alpha>=128 bbox  x=21..1191 y=0..147 -> 1171x148 @ (21,0)  (153631 px)
```

- 表示矩形 1171x148（`book_menu.xml:312-313`）との差: alpha>0 bbox は幅 +1（1172 vs 1171）、高さ 0（148 vs 148）。原点は (20,0) で矩形 (0,0) と 20px ずれる。`[部分確定]`（算術: 1172-1171=1、148-148=0）
- 幅 +1 の原因は x20 の 4 画素のみ（すべて alpha=2）。alpha>=8 で切ると bbox は 1171x148 @(21,0) で表示矩形の寸法と**完全一致（差 0）**。`[部分確定]`（実行で観測）
- キャンバス 2048x256 に対し左右・下に透明余白（左 20px、右 856px、下 108px）。**UV を bbox 端で切る必要あり**（全キャンバス 0..1 だと art が 1172/2048×148/256 ≒ 0.572×0.578 に縮む）。bbox 端 `u=[20/2048,1192/2048]`, `v=[0,148/256]` で 1172x148→1171x148（幅のみ 0.999 縮小、高さ 1:1）、alpha>=8 端 `u=[21/2048,1192/2048]` なら 1:1。`[部分確定]`（画素計測＋UV 式）

### C. 陰性対照（追加分）

- **book_background 再確認**: 同一手順（`/tmp/opencode/v921_bbox.py` の 16bit 分岐、および `v921_check` は 16bit 非対応のため PIL 側で再確認）で `2048x1024`、alpha>0 bbox `x=1..1150 y=0..853 -> 1150x854 @ (1,0)`、alpha>0 974508 px、alpha==255 0 px。既知 bbox と一致。手順は通る。`[部分確定]`（実行で観測）
- **bbox と矩形の差が 0 の資産**: `scroll_roll.dds` は高さ 148 が表示矩形高 148 と一致（差 0）。さらに alpha>=8 で切ると bbox 1171x148 @(21,0) が表示矩形 1171x148 と寸法完全一致（差 0）。一方 `scroll_background.dds` は bbox 992x780 が表示矩形 990x740 より幅+2・高さ+40 で、差がある資産の代表になる。`[部分確定]`（実行で観測）

### D. 更新後の停止条件判定

```text
条件1（分割画像）: all_general_scrollbar は引き続き分割アトラス。詳細は tmp/re/v921_scrollbar_9slice.md へ分離。
条件2（16bit A4R4G4B4 以外）: 解除済み。DXT5/DXT3 をデコードして測定を完了。
```

### E. 未確認（追記分）

- scroll_background の bbox が表示矩形 990x740 より縦 40px 大きい件の扱い（bbox 端 UV で縮小するか、矩形クロップで下 40 行を落とすか）。
- bar の縦 UV（height 543 / fileheight 128 > 1）と bottom の cropy 98+32=130 > 128 の 2px 超過の描画挙動 → `tmp/re/v921_scrollbar_9slice.md` 参照。
