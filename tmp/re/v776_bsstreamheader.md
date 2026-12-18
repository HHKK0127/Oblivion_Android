id: v776
title: v776 `BSStreamHeader`（`#BSSTREAMHEADER#`）の検出・読み飛ばしと通過数の実測
claim: 判定語彙: [確定(アドレス)] / [部分確定] / [推測] / [未確定]。
status: confirmed
kind: 確定
targets: 0x0A000102, 0x0A01
evidence: 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 065f1f4e, status: hypothesis, text: "目的: `065f1f4e`（legacy `bhkRigidBody` 168 B CInfo 修正）の見直し。v771（`tmp/re/v771_bhk_table.md` §1/§4.4/§陰性）が「Bethesda ストリームは `Num Blocks` と `Num Block Types` の間に `BS Header`（nif.xml `#BSSTREAMHEADER#`）が入り、無視すると 10.0.1.0 の 41 件しか解析できない」とした件を、**現行 port**（`rust/crates/nif-core/`）で確認し、通過数を実測する。"}
  - {target: 0x0A000102, status: hypothesis, text: "- `header.rs:138-151`（`NetImmerse File Format` 系）: `num_objects` の後、`version == VERSION_10_0_1_2`（`0x0A000102`）のときだけ `unknown_field = reader.u32()` ＋ `read_header_strings()` を読む。"}
  - {target: 0x29, status: hypothesis, text: "| `0x29-0x2c` | `02 01 00 0a` | version `0x0A000102` |"}
  - {target: 0x2d, status: hypothesis, text: "| `0x2d-0x30` | `5b 00 00 00` | `Num Blocks` = 91 |"}
  - {target: 0x31, status: hypothesis, text: "| `0x31-0x34` | `01 00 00 00` | `BS Version` = 1 |"}
  - {target: 0x35, status: hypothesis, text: "| `0x35` | `0b` | Author 長 11 → `gstruthers\\0`（`0x36-0x40`） |"}
  - {target: 0x41, status: hypothesis, text: "| `0x41` | `18` | Process Script 長 24 → `TriStrip Process Script\\0`（`0x42-0x59`） |"}
  - {target: 0x5a, status: hypothesis, text: "| `0x5a` | `16` | Export Script 長 22 → `Default Export Script\\0` |"}
  - {target: 065f1f4e, status: hypothesis, text: "- `[確定(アドレス)]` **差し戻し可否: BSStreamHeader については差し戻し不要**。実装済み（`header.rs`）かつ実測緑（8032/8032）。`065f1f4e` の CInfo 168 B（`block.rs:764`、`walk.rs:1927-1931`、`version >= 0x0A01_0000` で 196/未満 168）も walk 緑（10.0.1.0 の `bhkRigidBodyT` を含む 41 件が着地）で有効。`#236` の解析側に残る実装ギャップは本測定では見つからない。"}
  - {target: 0A000100, status: hypothesis, text: "`skip_bs=False` で `0A000100`（10.0.1.0）の 41 件のみ＝v771 §陰性の「41 件しか解析できない」を独立再現。`skip_bs=True` 側の 6 未解析は pre-5.0.0.1 marker（型名表を持たない）。"}
  - {target: 970a6238, status: hypothesis, text: "- nifxml: `niftools/nifxml` @`970a6238`（`/tmp/opencode/nifxml/nif.xml`、md5 `47a04c9699d6003961b1703c32907329`）。参照箇所: `condexpr #BSSTREAMHEADER#` 38、`ExportString` 1889、`BSStreamHeader` 1952-1960、`Header` 1963-1972。"}
値表: claims.tsv#42987-42997, targets.tsv

# v776 `BSStreamHeader`（`#BSSTREAMHEADER#`）の検出・読み飛ばしと通過数の実測

判定語彙: `[確定(アドレス)]` / `[部分確定]` / `[推測]` / `[未確定]`。
目的: `065f1f4e`（legacy `bhkRigidBody` 168 B CInfo 修正）の見直し。v771（`tmp/re/v771_bhk_table.md` §1/§4.4/§陰性）が「Bethesda ストリームは `Num Blocks` と `Num Block Types` の間に `BS Header`（nif.xml `#BSSTREAMHEADER#`）が入り、無視すると 10.0.1.0 の 41 件しか解析できない」とした件を、**現行 port**（`rust/crates/nif-core/`）で確認し、通過数を実測する。
`app/` は読むだけ。commit なし。v750/v765 の CInfo 判別子結論は再走せず引用のみ。

## 事実

### 1. port は `BS Header` を読み飛ばしている（有る）`[確定(アドレス)]`

- `#BSSTREAMHEADER#` は **nif.xml の condexpr トークン**であり、ファイル中のバイト列ではない。`nif.xml:38` に定義、`nif.xml:1971` の `Header` に `<field name="BS Header" type="BSStreamHeader" cond="#BSSTREAMHEADER#" />` として挿入される。コーパス実測: `grep -rl "#BSSTREAMHEADER#" tools/BSAFileExtractor/extracted/` → **0 件**（バイトに無い）。
- condexpr（`nif.xml:38`）: `(#VER# == 10.0.1.2) OR ((#VER# == 20.2.0.7) OR (#VER# == 20.0.0.5) OR ((#VER# >= 10.1.0.0) AND (#VER# <= 20.0.0.4) AND (#USER# <= 11))) AND (#USER# >= 3)`。AND を OR より高く取ると `A OR ((B OR C OR (D∧E∧F)) ∧ G)`。Oblivion 版域では **10.0.1.0 以外すべて真**（10.0.1.0 は A 不成立・VER<10.1.0.0 で D 不成立）。
- port はこの条件を **NIF バージョン分岐で実装**している（`rust/crates/nif-core/src/header.rs`）:
  - `header.rs:138-151`（`NetImmerse File Format` 系）: `num_objects` の後、`version == VERSION_10_0_1_2`（`0x0A000102`）のときだけ `unknown_field = reader.u32()` ＋ `read_header_strings()` を読む。
  - `header.rs:152-163`（`Gamebryo File Format` 系＝10.1.0.0 以降）: `user_version` → `num_objects` → `unknown_field = reader.u32()` → `read_header_strings()` を **全版で** 読む。
  - `read_header_strings`（`header.rs:210-215`）は `byte_string()` ×3（Creator / Process Script / Export Script）。`reader.rs:233-248` の `byte_string` = `u8` 長（NUL 込み）＋本体＝nif.xml `ExportString`（`nif.xml:1889`）と一致。
- したがって「`#BSSTREAMHEADER#` を検出」という字義の処理は無い（そんなバイトは無い）。**等価な条件判定で `BS Header` を読み飛ばしている**。

### 2. 前進サイズは正しい（Oblivion 版域 = 1 u32 + ExportString ×3）`[確定(アドレス)]`

- nif.xml `BSStreamHeader`（`nif.xml:1952-1960`）= `BS Version(ulittle32)` ＋ `Author(ExportString)` ＋ `Unknown Int(uint, BS Version>130)` ＋ `Process Script(ExportString, BS Version<131)` ＋ `Export Script(ExportString)` ＋ `Max Filepath(ExportString, BS Version>=103)`。
- Oblivion の BSVER は実測で最大 11（v771 §1。10.0.1.0=0 は BS Header 無し）。よって `Unknown Int`（>130）と `Max Filepath`（>=103）は不発、**`unknown_field(u32)` ＋ ExportString ×3** が正しい前進量。port はこの 4 フィールドだけを読む。
- バイト一次資料（10.0.1.2 検体 `meshes/architecture/skingrad/skingradtestcastle.nif`）`[確定(アドレス)]`:

  | off | バイト | 解釈 |
  |---|---|---|
  | `0x29-0x2c` | `02 01 00 0a` | version `0x0A000102` |
  | `0x2d-0x30` | `5b 00 00 00` | `Num Blocks` = 91 |
  | `0x31-0x34` | `01 00 00 00` | `BS Version` = 1 |
  | `0x35` | `0b` | Author 長 11 → `gstruthers\0`（`0x36-0x40`） |
  | `0x41` | `18` | Process Script 長 24 → `TriStrip Process Script\0`（`0x42-0x59`） |
  | `0x5a` | `16` | Export Script 長 22 → `Default Export Script\0` |

  `dump_rust` 同検体出力: `creator=gstruthers processScript=TriStrip Process Script exportScript=Default Export Script`（`unknown=1`）。BSVER=1 では `Unknown Int`/`Max Filepath` 不発＝1 u32 ＋ 3 ExportString ちょうど。

### 3. 実測通過数（受入）`[確定(アドレス)]`

- ヘッダ経路（`dump_rust`＝現行 Rust/FFI ビルド、oracle。`/tmp/nif_oracle/dump_rust`）: コーパス 8032 件を全走査 → `parse=1` が **8032 件**（`parse=0` 0 件）。`parse=1` は `parse_from_data` の成功＝ヘッダ（型名表まで）＋ object array 成功を意味し、BS Header の前進が正しくなければ型名表読みで `Corrupt` になる。
- ブロック walk 経路（本タスクで作成した `nif-core` 直結プローブ `/tmp/opencode/v776_walkprobe`、path 依存で現行 `rust/crates/nif-core` を source からビルド）: `are_blocks_walked()` を全件で評価 →

  | 指標 | 件数 |
  |---|---:|
  | total | 8032 |
  | walked | 8032 |
  | walk_fail | 0 |
  | header_fail | 0 |

  walk 成功＝全ブロック本体の計測＋trailer 着地（`walk.rs` の `state.walked`）。**8032/8032 が walk まで通る**。
- 版ヒストグラム（8032）: `20.0.0.4`=7282 / `10.2.0.0`=490 / `20.0.0.5`=100 / `10.1.0.106`=82 / `10.0.1.0`=41 / `10.0.1.2`=23 / `10.1.0.101`=8 / 4.0.0.2=4 / 4.2.1.0=1 / 3.3.0.13=1（後ろ 6 件は pre-5.0.0.1 marker）。
- BSVER の一次確認（`dump_rust`）: 10.0.1.2 → `unknown=1`、10.2.0.0（`anvilbasementdoorframe01.nif`）→ `unknown=6`、20.0.0.4（`altarcloth01.nif`）→ `unknown=11`。`unknown_field` は `BS Version` として読めている。

## 判定

- `[確定(アドレス)]` **1 の検出/読み飛ばし: 有り**。port は nif.xml `#BSSTREAMHEADER#` の条件をバージョン分岐で実装し、`BS Header`（`BS Version` u32 ＋ ExportString ×3）を読み飛ばす（`header.rs:138-163`）。字義の「`#BSSTREAMHEADER#` バイト検出」はファイルにバイトが無いため成立しない（0 件）。
- `[確定(アドレス)]` **2 のサイズ前進: 正しい**。Oblivion 版域（BSVER<=11）は `BS Version(u32)` ＋ `Author`/`Process Script`/`Export Script`（ExportString ×3）＝ 4 フィールド。10.0.1.2 検体のバイト（§2 表）と port 出力が一致。型名表読みが全 8032 で成立（`parse=1`）ことが前進量の裏取り。
- `[確定(アドレス)]` **4 の通過数: 8032 / 8032**（walked。ヘッダも 8032/8032 が `parse=1`）。v771 の scan 値 8026/8032 より強い（差 6 は pre-5.0.0.1 marker で、scan が型名表前提のため未解析。port は `has_block_type_table=false` 経路で解析する）。
- `[確定(アドレス)]` **3 の「無視した場合」**: 陰性対照（後述）で skip 無しは **41 件**のみ（10.0.1.0）＝ v771 §陰性と一致。無視すれば `#236` は閉じないという主張自体は正しい。**ただし現行 port は無視していない**。
- `[確定(アドレス)]` **差し戻し可否: BSStreamHeader については差し戻し不要**。実装済み（`header.rs`）かつ実測緑（8032/8032）。`065f1f4e` の CInfo 168 B（`block.rs:764`、`walk.rs:1927-1931`、`version >= 0x0A01_0000` で 196/未満 168）も walk 緑（10.0.1.0 の `bhkRigidBodyT` を含む 41 件が着地）で有効。`#236` の解析側に残る実装ギャップは本測定では見つからない。
- `[部分確定]` 注意（バグではない、ticket 材料）: `header.rs:152-163` の `Gamebryo` 分岐は condexpr の `#USER# >= 3` を明示せず **全版で `BS Header` を読む**。Oblivion コーパスの `user_version` は 10/11（`10.0.1.x` は legacy 分岐で user 無し＝0）なので顕在化しない。`user_version < 3` の Gamebryo 検体が将来入れば過読になり得る。

## 陰性対照

- **陽性（`BS Header` の存在）** `[確定(アドレス)]`: 10.0.1.2 検体 `skingradtestcastle.nif` のバイトに `BS Version=1` と ExportString ×3 が実在（§2 表、`unknown=1`）。`BS Header` を挟まないモデルではこの 1 u32 ＋ 26 バイト（Author+Process+Export）が型名表の先頭に食い込み `corpus_scan.py` 相当が `Corrupt` になる。
- **陰性（scan、無視した場合の再現）** `[確定(アドレス)]`: ヘッダ走査スクリプト（`/tmp/opencode/v776_negctl.py`、nif.xml condexpr を実装）で `BS Header` 読み飛ばしの有無を切替 →

  | skip_bs | files | unparsed | total |
  |---|---:|---:|---:|
  | True（正しい） | 8026 | 6 | 8032 |
  | False（無視） | 41 | 7991 | 8032 |

  `skip_bs=False` で `0A000100`（10.0.1.0）の 41 件のみ＝v771 §陰性の「41 件しか解析できない」を独立再現。`skip_bs=True` 側の 6 未解析は pre-5.0.0.1 marker（型名表を持たない）。
- **陰性（walk 計器が生きた計器であること）** `[確定(アドレス)]`: プローブの総当たりが常緑でないことを確認。検体を細工した陰性ディレクトリで → `total=4 / walked=1 / walk_fail=1 / header_fail=2`、`trunc.nif`（前半 5000 B に切詰）= `cannot measure block 30 (NiBinaryExtraData)`、`tiny.nif`（100 B）= `HEADER:Corrupt`、`notnif.nif` = `HEADER:BadMagic`。壊れた入力で落ちるため、コーパス `walked=8032 / fail=0` は「緑固定の計器の 0 件」ではない。
- **陰性（`BS Header` が不発な版）** `[確定(アドレス)]`: 10.0.1.0 の 41 件は condexpr が偽（`VER=10.0.1.0` は A 不成立・D 不成立）で、port は legacy 分岐で `num_objects` の直後に型名表を読む。41 件すべて `walked=1`（コーパス集計に包含）。同版に `BS Version` の語は存在しない。

## 未確認

- `[未確定]` `user_version < 3` かつ `10.1.0.0 <= VER <= 20.0.0.4` の `BS Header` 無し検体はコーパスに 0 件（当該版は user 10 で `>=3` 成立）。よって `header.rs` Gamebryo 分岐の「`#USER# >= 3` 未ゲート」の負の対照は検体不在で不能（未確認ではなく対象外）。
- `[未確定]` `BSVER > 130` の `Unknown Int`（>=103 の `Max Filepath` も）は Oblivion（BSVER<=11）で不発のため、port の当該サブフィールドは実測不能。FO3+/Skyrim の検体が必要。
- `[部分確定]` `BS Version` 語の意味（`unknown_field` の使われ方）は本測定の範囲外。値（1/3/4/5/6..11）の版対応は v771 §1 と一致することを確認したのみ。
- `[未確定]` `#236` の下流（解析済み衝突データをレンダラ/衝突判定が利用する側）は本 RE の範囲外。本ファイルは解析側の通過数まで。

## 来歴

- 解析日: 2026-12-09。lane N 相当（NIF 解析、v776 `BSStreamHeader` 実測）。v750/v765 の再走なし（引用のみ）。
- 対象コード（読むだけ）: `rust/crates/nif-core/src/header.rs`（`read_header` 98-207、legacy 分岐 138-151、Gamebryo 分岐 152-163、`read_header_strings` 210-215）、`rust/crates/nif-core/src/reader.rs`（`byte_string` 233-248）、`rust/crates/nif-core/src/walk.rs`（`bhkRigidBody` 1916-1938、CInfo 分岐 1927-1931）、`rust/crates/nif-core/src/block.rs`（`parse_rigid_body_at` 726-841、CInfo 分岐 764）、`rust/crates/nif-core/src/lib.rs`（`parse_from_data` 286-347、walk 結果は best effort 336-344）、`app/src/main/cpp/assets/nif_parser.cpp`（`parseFromData` 259-288）。`app/` 編集なし。
- nifxml: `niftools/nifxml` @`970a6238`（`/tmp/opencode/nifxml/nif.xml`、md5 `47a04c9699d6003961b1703c32907329`）。参照箇所: `condexpr #BSSTREAMHEADER#` 38、`ExportString` 1889、`BSStreamHeader` 1952-1960、`Header` 1963-1972。
- 検体: `tools/BSAFileExtractor/extracted/meshes/` の NIF 8032 件。一次資料の例: `architecture/skingrad/skingradtestcastle.nif`（10.0.1.2、BSVER=1）、`architecture/anvil/anvilbasementdoorframe01.nif`（10.2.0.0、BSVER=6）、`architecture/anvil/altarcloth01.nif`（20.0.0.4、BSVER=11）、`meshes/marker_*.nif`（pre-5.0.0.1）。
- 手法と成果物（リポジトリ外）: ヘッダ走査スクリプト `/tmp/opencode/v776_negctl.py` と `/tmp/opencode/v776_negctl2.py`、コーパス一覧 `/tmp/opencode/v776_nifs.txt`、dump 集計 `/tmp/opencode/v776_corpus.tsv`、`nif-core` 直結 walk プローブ `/tmp/opencode/v776_walkprobe`（`Cargo.toml` で `nif-core` に path 依存、source からビルド）＋結果 `/tmp/opencode/v776_walk.tsv`、陰性ディレクトリ `/tmp/opencode/v776_negctl_probe/`。リポジトリに追加したのは本ファイルのみ。commit なし（メインが代行）。
