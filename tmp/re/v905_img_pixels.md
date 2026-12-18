id: v905
title: v905 — Book DDS 174 件を画素で測る（#273「ストレッチか UV クロップか」の前提）
claim: 状態: 停止条件「book_background に透明余白」が発火。裁定（ストレッチ / クロップ）は書かない。**
status: hypothesis
kind: 推測
targets: 0x650, 0x854, 0x840, 0x001F, 0x400, 0xF800
evidence: 本文参照
created: 2026-12-14
split: none
claims:
  - {target: -, status: hypothesis, text: "- `Book/Vehk_201x325.dds` の参照元は `testqabook`（EDID `testqabook`, FormID `00088935`）1 冊だけ。SI の Textures BSA の book フォルダは 5 エントリ（`menus`/`menus80`/`menus50` の MadnessArmor・AmberArmor）で Vehk は無い。"}
  - {target: -, status: hypothesis, text: "| 0% < 可視率 <= 5% | 28 | `Book/fancy_font/a_70x61.dds` 0.08%、`Book/wantedposter.dds` 0.05% |"}
  - {target: -, status: hypothesis, text: "| `Book/ms12akaviridiary01.dds` | 0 | 0 | 186880 | 186880 | 490x650 |"}
  - {target: -, status: hypothesis, text: "| `Book/ms12akaviridiary02.dds` | 0 | 0 | 186880 | 186880 | 490x650 |"}
  - {target: -, status: hypothesis, text: "| `Book/ms02page01.dds` | 4070 | 4070 | 0 | 0 | 490x650 |"}
  - {target: -, status: hypothesis, text: "| `Book/mysteriumxarxespg2.dds` | 509 | 162 | 0 | 0 | 490x650 |"}
  - {target: -, status: hypothesis, text: "| `Book/ms02page02.dds` | 169 | 169 | 29 | 29 | 490x650 |"}
  - {target: -, status: hypothesis, text: "| `Book/mysteriumxarxespg1.dds` | 77 | 30 | 0 | 0 | 490x650 |"}
  - {target: -, status: hypothesis, text: "| birthsign 13 件（512x512 → 490x400） | 13 | 0.957 | **0.781** |"}
  - {target: -, status: hypothesis, text: "| page 系 9 件（512x1024 → 490x650 / 512x690） | 9 | 0.957〜1.000 | **0.635〜0.674** |"}
  - {target: -, status: hypothesis, text: "| `fancy_font` の 128x64 → 65〜80x61/62 | 10 | **0.508〜0.625** | 0.953〜0.969 |"}
  - {target: -, status: hypothesis, text: "- 例: `Book/ms02page01.dds`（512x1024、art bbox の高さ 639）を 490x650 に貼ると、art の高さは `639 × 650/1024 = 406 px`。矩形の下 38% は透明のまま。"}
  - {target: -, status: hypothesis, text: "- `menus50` は `menus` の半分解像度コピー（例 `fancy_font/a_70x61`: 128x64 → 64x32、内容 bbox も 0.51 倍）。"}
  - {target: -, status: hypothesis, text: "alpha>0 bbox: x 1..1150 y 0..853 -> 1150x854 (offset 1,0)"}
  - {target: -, status: hypothesis, text: "STOP(note): artwork bbox 1150x854@(1,0) != display rect 1152x856@(0,0)"}
  - {target: -, status: hypothesis, text: "alpha>0 bbox: x 0..69 y 0..839 -> 70x840 (offset 0,0)"}
  - {target: -, status: hypothesis, text: "- **紙の実体は 2048x1024 の左上 1150x854**（左 1 / 上 0 のオフセット、右 897 / 下 170 は透明）。画布の 53.41% が alpha==0。"}
  - {target: -, status: hypothesis, text: "- 栞は 128x1024 の左上 70x840。右 58 / 下 184 は透明。"}
  - {target: -, status: hypothesis, text: "**停止条件 2 発火**: 透明余白が在り、外接矩形 `1150x854@(1,0)` は XML/UI の 1152x856 と**一致しない**（各辺 1〜2 px 差）。"}
  - {target: -, status: hypothesis, text: "docs/evidence/pilot_1a/v905_book_mark_crop.png 70x840 1/1 内容のみ（栞）"}
  - {target: -, status: hypothesis, text: "| A DXT3 | alpha nibble 0..F、c0=`0xF800`(赤) c1=`0x001F`(青) 索引 `i%4` | alpha `i*17`、色 `(255,0,0)` / `(0,0,255)` / `(170,0,85)` / `(85,0,170)` | 16 画素すべて一致 |"}
  - {target: -, status: hypothesis, text: "内容 1150x854 @ (1,0)、表示矩形 1152x856 の外に alpha>0 = 0"}
  - {target: -, status: hypothesis, text: "- `book_background` の内容は左上 1150x854、表示矩形 1152x856 の外に alpha>0 は 0。"}
  - {target: -, status: hypothesis, text: "- 停止条件2（`book_background` の透明余白）: **発火**。外接矩形 1150x854@(1,0) は 1152x856 と一致しない。"}
  - {target: -, status: hypothesis, text: "- 紙の 1150x854 と 1152x856 の 2 px 差が「アーティストの 1 px 透明縁」か「別の矩形」かは未確定（画素は 1 px 縁が透明なことしか言わない）。"}
値表: claims.tsv#45910-45934, targets.tsv

# v905 — Book DDS 174 件を画素で測る（#273「ストレッチか UV クロップか」の前提）

- 計測日: 2026-12-14
- 入力: `Oblivion - Textures - Compressed.bsa`（1217817848 B）/ `D:\re\Oblivion.esm`（277504985 B）
- デコーダ: `app/src/main/cpp/assets/dds_decode.h` の `decodeDds()`（アプリの IMG 描画と同じ関数。16bit は仕様どおり false）
- スクリプト: `docs/evidence/pilot_1a/dds_pixels_census.py`, `docs/evidence/pilot_1a/dds_pixels_16bit.py`
- 出力: 本ファイル / `tmp/re/v905_img_pixels.csv` / `docs/evidence/pilot_1a/v905_*.png`
- 作業ディレクトリ: `/tmp/opencode/v905_census`（`%TEMP%` は使わない）
- **状態: 停止条件「`book_background` に透明余白」が発火。裁定（ストレッチ / クロップ）は書かない。**

知り方は各表の末尾に付ける。「実行で観測」= このスクリプトを実行して画素を数えた値、「データで確認」= ヘッダ・ESM・アーカイブの記録から読んだ値。

## 0. コマンド（原文）

```text
$ PYTHONPATH=/tmp/opencode/pylibs python3 docs/evidence/pilot_1a/dds_pixels_census.py
esm img tags: 299
decoded ok=172 fail=2
DECODE_FAIL	menus__book_background	decode-rejected
DECODE_FAIL	menus__book_mark	decode-rejected

== formats (bucket, fourCC) ==
   menus    DXT3   2
   menus    DXT5   54
   menus    RAW16  2
   menus50  DXT3   35
   menus50  DXT5   23
   menus80  DXT3   35
   menus80  DXT5   23
...
   files=174 mismatches=0
```

```text
$ PYTHONPATH=/tmp/opencode/pylibs python3 docs/evidence/pilot_1a/dds_pixels_census.py --selfcheck
A DXT3 4x4 size=(4, 4)
B DXT5 8-alpha size=(4, 4) expected alphas=[255, 0, 218, 182, 145, 109, 72, 36]
C DXT5 6-alpha size=(4, 4) expected codes/alphas={0: 85, 1: 170, 2: 102, 3: 119, 4: 136, 5: 153, 6: 0, 7: 255}
D fourCC=DXT1 -> None
D fourCC=XXXX -> None
E payload-1B -> None
F real birthsign_the warrior minus 1 byte -> None
F real intact -> (512, 512)

selfcheck: 90 checks, 0 failures
```

所要: キャッシュ後の再実行は `real 0m3.956s`。冷間 1 回目は BSA 抽出（1.2 GB の読み出しと zlib 展開）と ESM 全走査を含む（ESM 走査だけ別途 `real 2m0.774s` を実測）。

## 1. 前提の検算

| 主張（依頼文） | 実測 | 判定 |
|---|---|---|
| 299 は ESM の IMG タグ数 | BOOK 887 record を走査し IMG 299（`esm img tags: 299`） | 一致 |
| DDS は 174 件（3 系統 58 前後） | 174 = `menus` 58 / `menus80` 58 / `menus50` 58 | 一致 |
| 296/299 が Textures BSA で解決 | タグ 296 が解決、欠落 3 タグ（basename で 3） | 一致 |
| 3 件は DLC の Textures BSA | `DLCShiveringIsles - Textures.bsa` に `MadnessArmor` / `AmberArmor` の 2 件のみ。`Vehk_201x325` は**Data 配下の 17 BSA すべてに無い**（§1 末尾） | **不一致（2/3）** |
| 不一致 273 = パディング 272 + 例外 1 | tag 単位で match 23 / pad 272 / exception 1 / missing 3 | 一致 |
| 例外は `i_51x61`（タグ 78 > DDS 64） | `Book/fancy_font/i_51x61.dds` の 1 タグだけ `78x61`、他 16 タグは `51x61`、DDS は 64x64 | 一致 |

- 299 タグの内訳（データで確認）: 完全一致 23 / パディング 272 / 例外 1（`i_51x61` の 78x61 タグ）/ 欠落 3。
- 299 タグが指す src の延べ basename は 54（大文字小文字違いの `M_65x62`/`m_65x62`、`W_69x62`/`w_69x62` を含む）。`Book/` 以外の接頭辞は 0。
- 各 bucket 58 件 = タグ付き 51 + タグ無し 7。タグ無しは `book_background` / `book_mark` / `fancy_font/k_61x61` / `fancy_font/q_67x62` / `fancy_font/x_69x62` / `scroll_background` / `scroll_roll`（k/q/x は同フォルダに在るが、どの BOOK の DESC からも参照されない）。
- `Book/Vehk_201x325.dds` の参照元は `testqabook`（EDID `testqabook`, FormID `00088935`）1 冊だけ。SI の Textures BSA の book フォルダは 5 エントリ（`menus`/`menus80`/`menus50` の MadnessArmor・AmberArmor）で Vehk は無い。
- Data 配下の 17 BSA 全件でファイル名に `vehk` を含むエントリは 0 件（データで確認）:

```text
DLCBattlehornCastle.bsa 388 / DLCFrostcrag.bsa 49 / DLCHorseArmor.bsa 46 / DLCOrrery.bsa 90
DLCShiveringIsles - Meshes.bsa 3017 / - Sounds.bsa 499 / - Textures.bsa 1869 / - Voices.bsa 19089
DLCThievesDen.bsa 65 / DLCVileLair.bsa 57 / Knights.bsa 4810 / Oblivion - Meshes.bsa 20182
Oblivion - Misc.bsa 115 / Oblivion - Sounds.bsa 1533 / - Textures - Compressed.bsa 18040
Oblivion - Voices1.bsa 33198 / Oblivion - Voices2.bsa 44582      -> vehk = 0 in all
```

- したがって `IMG_UNRESOLVED` になるのは実質 `Vehk_201x325` 1 件（`testqabook` 専用）で、DLC の 2 件は SI の Textures BSA から解決できる。

## 2. 形式・ヘッダ・実データ長

| bucket | DXT5 | DXT3 | 16bit 非圧縮 | 最小 w/h | 中央 w/h | 最大 w/h |
|---|---:|---:|---:|---|---|---|
| `menus` | 54 | 2 | 2 | 64 / 64 | 512 / 512 | 2048 / 1024 |
| `menus80` | 23 | 35 | 0 | 64 / 64 | 512 / 512 | 2048 / 1024 |
| `menus50` | 23 | 35 | 0 | 32 / 32 | 256 / 256 | 1024 / 512 |

（実行で観測。DXT1 は 0 件。`menus` の DXT3 2 件は `broadsheetheader01` と `wantedposter`）

- **実データ長は 174/174 で一致**: `payload == ブロック数×16`（DXT3/5）または `w*h*2`（16bit）を **mip チェーン込み**で計算すると 1 バイトの差も無い（`files=174 mismatches=0`）。
- mip を持つのは 25 件（`menus` 10 段 1 + 11 段 8、`menus80` 11 段 8、`menus50` 10 段 8）。残り 149 件は 1 段。ベースレベルだけで期待長を出すと 25 件が「不一致」に見えるが、それは mip の分。
- アプリのデコーダはベースレベルのみ使い、`size >= bw*bh*16` を満たせば通る（mip は読まない）。実測でも 172 件が成功。

**既存文書の訂正（データで確認）**: `docs/evidence/pilot_1a/58_img_dds.md` §2/§7 の「menus=DXT5 100 / menus80=menus50=DXT3」は画素と合わない。実測は `menus` に DXT3 が 2、`menus80`/`menus50` に DXT5 が 23。**形式はバケットではなくファイル単位**。

## 3. alpha 被覆率

全 174 件の値は `tmp/re/v905_img_pixels.csv` の `alpha_gt0_ratio` / `alpha_255_ratio`（実行で観測）。

- 全画素が alpha>0 の画像は 0 件（最大 `Book/testofpatience.dds` 0.999199）。
- 全画素 alpha==255 の画像も 0 件。alpha==255 が 1 画素も無い画像が 1 件（`Book/mapgrathams.dds` 0.000000、全画素が半透明）。
- `menus` の 56 件（16bit 2 件を除く）で alpha>0 は 0.118769（`mysteriumxarxespg2`）〜0.999199（`testofpatience`）。

## 4. パディング領域の分類（本題）

定義: DDS 画布のうち **`x >= w_esm` または `y >= h_esm`** の画素（`w_esm`/`h_esm` は ESM `<IMG>` の `width`/`height`）。

| bucket | transparent | opaque | mixed | no-padding | no-tag | tag-wider | 16bit(対象外) |
|---|---:|---:|---:|---:|---:|---:|---:|
| `menus` | 16 | **0** | 31 | 4 | 5 | 0 | 2 |
| `menus80` | 44 | **0** | 3 | 4 | 7 | 0 | 0 |
| `menus50` | 0 | 0 | 0 | 0 | 7 | 51 | 0 |

- `menus50` の `tag-wider` 51 は**例外ではない**。`menus50` の画布は `menus` の半分（§6）なので、タグ寸法の方が常に大きい。
- `no-padding`（タグ寸法 == DDS 寸法）は `broadsheetheader01` / `elderscroll01` / `palepassmap` / `testofpatience` の 4 件。
- 例外 `i_51x61` は 1 冊（`SEBookAnElytrasLife`）だけタグが 78x61。DDS は 64x64 のままなので `menus` では `mixed` 側に入る。

`menus` のパディング 47 件を「パディング領域のうち alpha>0 の画素の割合」で並べる（実行で観測）:

| 可視率 | 件数 | 代表 src |
|---|---:|---|
| 0%（全画素 alpha==0） | 16 | `Book/birthsign_the apprentice.dds` ほか birthsign 12 件 |
| 0% < 可視率 <= 5% | 28 | `Book/fancy_font/a_70x61.dds` 0.08%、`Book/wantedposter.dds` 0.05% |
| 5% < 可視率 <= 50% | 1 | `Book/mapgrathams.dds` 32.48%（うち alpha>=128 は 1.31%） |
| 可視率 > 50% | 2 | `Book/ms12akaviridiary01.dds` / `02` **90.81%**（すべて alpha==255） |

**停止条件 1 の判定**: 条件は「パディングが不透明（alpha==255 全画素）の件数が 10% を超えたら」。**全画素 255 の件数は 0**（0%）なので条件は発火しない。
ただし `ms12akaviridiary01/02` はパディングの 90.81%（205788 中 186880）が alpha==255 の**黒**（RGB は (0,0,0)、§5 で確認）で、残り 18908 は alpha==0。全 255 ではないので分類は `mixed` になるが、実質は「ストレッチすると黒帯が出る」。件数 2/47 = 4.3%。

## 5. タグ矩形の外にある内容と、ストレッチが art に与える倍率

タグ矩形 `[0,w_esm) x [0,h_esm)` の外を 2 つに分けて数える（実行で観測）。

- **右ストリップ** = `x >= w_esm` かつ `y < h_esm`
- **下バンド** = `y >= h_esm`

| src | 右 alpha>0 | 右 alpha>=128 | 下 alpha>0 | 下 alpha>=128 | w_esm x h_esm |
|---|---:|---:|---:|---:|---|
| `Book/ms12akaviridiary01.dds` | 0 | 0 | 186880 | 186880 | 490x650 |
| `Book/ms12akaviridiary02.dds` | 0 | 0 | 186880 | 186880 | 490x650 |
| `Book/mapgrathams.dds` | 48055 | 1941 | 0 | 0 | 735x512 |
| `Book/ms02page01.dds` | 4070 | 4070 | 0 | 0 | 490x650 |
| `Book/umbacanosketch.dds` | 1011 | 23 | 0 | 0 | 732x512 |
| `Book/mysteriumxarxespg2.dds` | 509 | 162 | 0 | 0 | 490x650 |
| `Book/ms02page02.dds` | 169 | 169 | 29 | 29 | 490x650 |
| `Book/mysteriumxarxespg1.dds` | 77 | 30 | 0 | 0 | 490x650 |
| `Book/fancy_font/*` 15 件 | 0〜18 | 0〜9 | 0〜21 | 0〜11 | 各 1 件ずつ |

- `ms12akaviridiary01/02` のタグ外は**下バンドだけ**で、186880 px すべて alpha==255。RGB は (0,0,0)（01 は 186880/186880、02 は 186873/186880 が純黒）。右ストリップは 0。つまりタグ幅を超える art は無く、下は黒で塗られている。この 2 件は**クロップで失う art が 0**。
- `ms02page01` は右ストリップのみ 4070 px すべて alpha==255。art がタグ幅 490 を超えて x=511 まで続いている。
- `mapgrathams` は右ストリップに 48055 px の半透明（alpha>=128 は 1941）。地図の霞んだ縁。
- 下バンドに art が在るのは `ms02page02` の 29 px と `fancy_font` の数 px だけ。

### ストレッチ（UV 0..1）にすると art が何倍になるか

UV 0..1 でタグ矩形へ貼ると、art は矩形の中で `w_esm/wdds` × `h_esm/hdds` に縮む（art の画素数は変わらないため）。47 件の実測値:

| 群 | 件数 | w_esm/wdds | h_esm/hdds |
|---|---:|---|---|
| birthsign 13 件（512x512 → 490x400） | 13 | 0.957 | **0.781** |
| page 系 9 件（512x1024 → 490x650 / 512x690） | 9 | 0.957〜1.000 | **0.635〜0.674** |
| `fancy_font` の 128x64 → 65〜80x61/62 | 10 | **0.508〜0.625** | 0.953〜0.969 |
| `fancy_font` の 64x64 → 51〜63x61/62 | 13 | 0.797〜0.984 | 0.953〜0.969 |
| `mapgrathams` / `umbacanosketch`（1024x512 → 735/732x512） | 2 | **0.718 / 0.715** | 1.000 |

- 例: `Book/fancy_font/m_65x62.dds`（128x64、art bbox は x 1..65）を UV 0..1 で 65x62 の矩形に貼ると、art の幅は `65 × 65/128 = 33 px` になる。矩形の右半分は透明のまま。
- 例: `Book/ms02page01.dds`（512x1024、art bbox の高さ 639）を 490x650 に貼ると、art の高さは `639 × 650/1024 = 406 px`。矩形の下 38% は透明のまま。
- 47 件の中央値は 0.957 × 0.953。最頻タグで比べると**拡大する件は 0 で、ストレッチは常に art を縮める**。唯一の拡大は例外タグ `i_51x61` の 1 冊（78x61）で、その場合だけ 78/64 = 1.219 倍。

### クロップ（UV を w_esm/wdds, h_esm/hdds で切る）の代償

上の表の「タグ外の alpha>0」がそのまま切り捨てられる画素。

```text
alpha>=128 がタグ外に在る（生の数）  : 23 件 / 47
  うち ms12 の 2 件                 : 186880 px ずつだが中身は黒パッド。art ではない
art を実際に捨てる件                 : 21 件 / 47
  1000 px 超                        : ms02page01 4070、mapgrathams 1941（alpha>0 は 48055）
  100〜999 px                       : ms02page02 169、mysteriumxarxespg2 162
  残り 17 件                        : 1〜30 px（fancy_font 15 件の滲み + pg1 30 + umbacanosketch 23）
```

## 6. 3 系統（menus / menus80 / menus50）の比較 — 80 と 50 は倍率

同一 basename の 56 組を突き合わせた結果（実行で観測）:

| 比較 | 画布比 | 内容 bbox 比（w 中央 / h 中央） | 備考 |
|---|---|---|---|
| `menus80` / `menus` | **1.0 / 1.0（56 組すべて）** | **0.805 / 0.803**（残り 55 組の min 0.795 max 0.827） | `testofpatience` だけ 1.000（元から画布全体が内容） |
| `menus50` / `menus` | **0.5 / 0.5（56 組すべて）** | **0.506 / 0.504** | 単純な半分コピー（相対配置は同じ） |

- `menus80` は**画布を変えずに内容だけ 0.8 倍に縮めた**もの。原点基準であることを `ms12akaviridiary01` の実数で確認: `menus` bbox `(0,17,511,1023)` → `menus80` bbox `(0,13,409,818)`。`409/511=0.800`、`818/1023=0.800`、`13/17=0.765`（左上原点の 0.8 倍と整合）。
- `menus50` は `menus` の半分解像度コピー（例 `fancy_font/a_70x61`: 128x64 → 64x32、内容 bbox も 0.51 倍）。

**既存文書の訂正（データで確認）**: `58_img_dds.md` §7 の「80 は倍率ではなく画質段」は画素と矛盾する。画素は 0.8 倍。形式も固定でない（§2）。「既定は接尾辞なし `menus`」の結論自体は、`fancy_font/h_62x62` の内容 bbox が `menus` で 62x62（タグと 1:1）、`menus80` で 51x50 になることと整合する。

## 7. 16bit 2 件（紙と栞）— 停止条件 2 発火

`dds_pixels_16bit.py` の出力（実行で観測、マスクはヘッダから読んだ値 = データで確認）:

```text
== textures\menus\book\book_background.dds
   canvas 2048x1024 bits=16 masks r=0f00 g=00f0 b=000f a=f000 payload=4194304 expect=4194304
   alpha nibble histogram: {0: 1120092, ..., 15: 973782}
   alpha>0 bbox: x 1..1150 y 0..853 -> 1150x854 (offset 1,0)
   transparent margins: left=1 right=897 top=0 bottom=170
   alpha>0 pixels 977060 / 2097152 (46.5899%), fully transparent 1120092
   display rect 1152x856: alpha>0 pixels outside rect = 0
   STOP(note): artwork bbox 1150x854@(1,0) != display rect 1152x856@(0,0)

== textures\menus\book\book_mark.dds
   canvas 128x1024 masks r=0f00 g=00f0 b=000f a=f000 payload=262144 expect=262144
   alpha>0 bbox: x 0..69 y 0..839 -> 70x840 (offset 0,0)
   transparent margins: left=0 right=58 top=0 bottom=184
```

- **紙の実体は 2048x1024 の左上 1150x854**（左 1 / 上 0 のオフセット、右 897 / 下 170 は透明）。画布の 53.41% が alpha==0。
- 表示矩形 1152x856 の外に出る alpha>0 画素は **0**。紙の内容は矩形の内側に完全に収まる。
- 紙の縦横比 1150:854 = **1.34660**、表示矩形 1152:856 = **1.34579**（差 0.06%）。紙は**等倍で置かれている**。
- 栞は 128x1024 の左上 70x840。右 58 / 下 184 は透明。

**停止条件 2 発火**: 透明余白が在り、外接矩形 `1150x854@(1,0)` は XML/UI の 1152x856 と**一致しない**（各辺 1〜2 px 差）。
この結果は `58_img_dds.md` §5 の記述（「紙の原寸は 2048x1024（2:1）で、1152x856 へ横 0.5625 倍・縦 0.8359 倍で引き伸ばされる」）と矛盾する。**フル画布を 1152x856 に伸ばすと紙は幅 56% に縮み、右と下が透明なまま残る**。紙の UV は `(1152/2048, 856/1024) = (0.5625, 0.8359)` のクロップであり、ストレッチ 0..1 ではない（この 1 点は画素から直に従う。裁定はしない）。

縮小 PNG（マゼンタ = alpha 0）:

```text
docs/evidence/pilot_1a/v905_book_background_full.png   512x256  1/4 画布全体（右と下がマゼンタ）
docs/evidence/pilot_1a/v905_book_background_crop.png   575x427  1/2 内容のみ（開いた本）
docs/evidence/pilot_1a/v905_book_mark_full.png          64x512  1/2 画布全体
docs/evidence/pilot_1a/v905_book_mark_crop.png          70x840  1/1 内容のみ（栞）
```

## 8. 陰性対照（デコーダが「落ちるべきときに落ちる」こと）

`--selfcheck` で 90 チェック、失敗 0（実行で観測）。合成 DDS は 1 ブロック（4x4）。

| 検体 | 内容 | 期待（手計算） | 結果 |
|---|---|---|---|
| A DXT3 | alpha nibble 0..F、c0=`0xF800`(赤) c1=`0x001F`(青) 索引 `i%4` | alpha `i*17`、色 `(255,0,0)` / `(0,0,255)` / `(170,0,85)` / `(85,0,170)` | 16 画素すべて一致 |
| B DXT5 8-alpha | a0=255 > a1=0 | alpha `[255,0,218,182,145,109,72,36]`（1/7 刻み） | 16 画素すべて一致 |
| C DXT5 6-alpha | a0=85 <= a1=170 | code 0..7 = `{85,170,102,119,136,153,0,255}`（code6=0 / code7=255） | 16 画素すべて一致 |
| D fourCC 破壊 | 正常 DXT5 の fourCC を `DXT1` に差し替え | 拒否 | `None`（拒否） |
| D' fourCC 破壊 | 同上を `XXXX` に | 拒否 | `None`（拒否） |
| E 期待長 -1B | 正常 DXT5（16 B ペイロード）を 15 B に | 拒否 | `None`（拒否） |
| F 実ファイル -1B | `menus/birthsign_the warrior.dds` から 1 B 削る | 拒否 | `None`（拒否） |
| F' 実ファイル -16B | 同上 16 B 削る（最終ブロック欠け） | 拒否 | `None`（拒否） |
| F'' 実ファイル無傷 | 同上そのまま | 512x512 で成功 | `(512, 512)` |

- 副産物: fourCC の比較は大文字小文字を区別する（A を最初 `b"dxt3"` で作ったら拒否された）。DDS の fourCC は仕様上大文字なので実害は無い。
- この selfcheck は「測れない計測器が 0 件で緑になる」ことの確認でもある。D/E/F が通ってしまう実装なら、本編の 172 件成功は意味を持たない。

## 9. CSV の列

`tmp/re/v905_img_pixels.csv`（174 行 + ヘッダ、`,` 区切り。値の中の区切りは `;`。スクリプトが書く `$V905_WORK/census.csv` のコピー）

| 列 | 意味 |
|---|---|
| `src` | `Book/<textures\<bucket>\book\ 以下のパス>`（`/` 区切り） |
| `bucket` | `menus` / `menus80` / `menus50` |
| `wdds`, `hdds` | DDS ヘッダの幅・高さ（データで確認） |
| `w_esm`, `h_esm` | 同名 src を指す `<IMG>` の width/height。複数寸法がある src は最頻値（`note` に全値）。タグ無しは `-1` |
| `fourcc` | `DXT3` / `DXT5` / `RAW16`（データで確認） |
| `alpha_gt0_ratio` | alpha>0 の画素 / 全画素（実行で観測） |
| `pad_class` | `transparent` / `opaque` / `mixed` / `no-padding` / `no-tag` / `tag-wider` |
| `alpha_255_ratio` | alpha==255 の画素 / 全画素 |
| `pad_detail` | `pad_px=.. n0=.. n255=.. nmid=..`（n0=alpha0, n255=alpha255, nmid=中間） |
| `bbox_alpha` | alpha>0 の外接矩形 `x0;y0;x1;y1`（両端含む） |
| `outside_tag` | タグ矩形外の `alpha>0 画素数; alpha>=128 画素数` |
| `note` | `tag_sizes=...`（同 src に複数寸法がある場合） |

## 10. 裁定に効く数値（裁定は書かない）

```text
[ストレッチ]
  パディングが全画素 alpha==255             : 0 件 / 47
  パディングの 50% 以上が alpha==255         : 2 件 / 47（ms12akaviridiary01・02 = 90.81%、黒）
  パディング可視率 > 5%                      : 3 件 / 47（上記 2 + mapgrathams 32.48%）
  art の縮小率（h_esm/hdds）が 0.7 未満      : 9 件 / 47（page 8 = 0.635、wantedposter 0.674）
  art の縮小率（w_esm/wdds）が 0.7 未満      : 10 件 / 47（fancy_font の 128x64 の 10 件、0.508〜0.625）

[クロップ]
  alpha>0 の画素がタグ外に在る               : 31 件 / 47
  alpha>=128 がタグ外に在る（生の数）        : 23 件 / 47（fancy_font 15 + その他 8）
  ms12 の 2 件を除いた「art を捨てる件」     : 21 件 / 47
  1000 px 超                                 : 2 件（ms02page01 4070、mapgrathams 1941）

[紙（16bit）]
  内容 1150x854 @ (1,0)、表示矩形 1152x856 の外に alpha>0 = 0
  -> ストレッチ 0..1 だと紙は幅 56% に縮む（§7）。紙はクロップしか成立しない
```

- ストレッチは全 47 件で art を縮める（最大で幅 0.508、高さ 0.635）。目に見える形では「文字が半分の幅」「ページが上 63% に潰れて下が空く」。
- クロップは art を等倍で保つ。代償は `ms02page01` の右 22 列（4070 px）と `mapgrathams` の右 289 列（48055 px の半透明）など、21 件（ms12 の 2 件を除く）のわずかなはみ出し。
- 紙の 16bit はクロップしか成立しない（画素が一方向に決めている）。IMG 本体の裁定はこの表と、描画コード（image ランが UV をどう作るか）の 2 点で決まる。**私は裁定しない。**

## 11. 事実

- 174 件すべてをアプリのデコーダでデコードし、alpha>0 / alpha==255 の比率、パディング領域の alpha 構成、alpha>0 の外接矩形を出した（172 件成功、16bit 2 件は仕様どおり拒否）。
- 実データ長は mip チェーン込みで 174/174 一致。
- パディングが完全に不透明なファイルは 0。90.81% が不透明なファイルが 2（`ms12akaviridiary01/02`）。
- タグ矩形外に alpha>=128 の画素を持つファイルが 23（うち 1000 px 超は `ms02page01` 4070 と `mapgrathams` 1941 の 2 件。`ms12` の 186880 は黒パッドで art ではない）。
- `menus80` は同一画布で内容 0.80 倍、`menus50` は半分解像度コピー（56 組で確認）。
- `book_background` の内容は左上 1150x854、表示矩形 1152x856 の外に alpha>0 は 0。
- 陰性対照 90 チェック 0 失敗。

## 12. 判定

- 条件1（299 タグ / 174 DDS / 296 解決 / 273 = 272+1）: **PASS**（§1）。ただし「3 件とも DLC の Textures BSA」は **FAIL**（Vehk は不在）。
- 条件2（全 174 件を app デコーダで全数デコード）: **PASS**（172 + 16bit 2 件は別スクリプト、§2）。
- 条件3（fourCC / ヘッダ / 期待長 / alpha 比率）: **PASS**（§2・§3・CSV）。
- 条件4（パディングの 3 分類 + no-padding + 例外）: **PASS**（§4）。
- 条件5（16bit 2 件の A4R4G4B4 デコード・外接矩形・透明余白・PNG）: **PASS**（§7）。
- 条件6（陰性対照）: **PASS**（§8、90/90）。
- 停止条件1（不透明パディング > 10%）: **発火せず**（0 件）。
- 停止条件2（`book_background` の透明余白）: **発火**。外接矩形 1150x854@(1,0) は 1152x856 と一致しない。

## 13. 未確認

- Data 配下の全 BSA のファイル名走査は完了（17 BSA、`vehk` 0 件、§1）。
- `menus80` の 0.8 倍がエンジン側のどの設定に対応するか（`Menus%s` の `%s` を選ぶ規則）は未読。画素は「0.8 倍で置かれている」としか言わない。
- IMG の描画が UV クロップかストレッチかは、描画コード（`engine/renderer.cpp` の image ラン）を読むまで未確定。本レーンは画素のみ。
- 紙の 1150x854 と 1152x856 の 2 px 差が「アーティストの 1 px 透明縁」か「別の矩形」かは未確定（画素は 1 px 縁が透明なことしか言わない）。

## 14. 次

- 人間の裁定: 停止条件 2 の扱い（紙の UV を `1152/2048, 856/1024` で切る前提でよいか）。ここが決まらないと紙の描画を書けない。
- 裁定後: IMG 本体を「ストレッチ」にするか「クロップ」にするか。分かれ目はストレッチの縮小率（幅 0.508 / 高さ 0.635 まで縮む件が 10・9）とクロップの切り捨て（`ms02page01` 4070 px / `mapgrathams` 1941 px）。
- 未確認の 1 点（`Menus%s` の選択規則）は、描画側が `menus` 固定なら不要。
