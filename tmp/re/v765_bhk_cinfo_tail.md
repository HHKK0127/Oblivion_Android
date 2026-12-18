id: v765
title: v765 bhk CInfo 末尾 16B と 2010/2014 変種（v750 の続き）
claim: 判定語彙: [確定(命令)] / [部分確定] / [推測] / [未確定]。
status: confirmed
kind: 確定
targets: 0x0A01
evidence: 確定(命令), 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 970a6238, status: hypothesis, text: "source: `/mnt/d/re/nifxml/nif.xml`（`niftools/nifxml` @`970a6238`）、`<struct name=\"bhkRigidBodyCInfo550_660\">` の最終 5 フィールド（`nif.xml:2837-2841`）:"}
  - {target: 0x04, status: hypothesis, text: "| `handscythe01` | 10.0.1.0 | 168 | `0x04` BOX_INERTIA | `0x02` SPATIAL | **`0x70`=112 範囲外** | **`0x3f`=63 範囲外** | `de f2 af 3e 13 9f 8a bb 00 00 00 00` |"}
  - {target: 0x04, status: hypothesis, text: "| `oar01` | 10.0.1.0 | 168 | `0x04` BOX_INERTIA | `0x02` SPATIAL | **`0x70`=112 範囲外** | **`0x3f`=63 範囲外** | 上と同一 |"}
  - {target: 0x07, status: hypothesis, text: "| `floorplane01` | 10.0.1.0 | 168 | `0x07` MO_SYS_FIXED | `0x01` NEVER | `0x00` | `0x00` | 全 0 |"}
  - {target: 0x06, status: hypothesis, text: "| `ungrdltraphingedoor` | 10.0.1.0 | 168 | `0x06` KEYFRAMED | `0x02` SPATIAL | `0x00` | `0x00` | 全 0 |"}
  - {target: 0x04, status: hypothesis, text: "| `scythe01` | 20.0.0.4 | 196 | `0x04` BOX_INERTIA | `0x02` SPATIAL | `0x02` LOW | `0x04` MO_QUAL_MOVING | `00 f0 9a 04 2c 00 00 00 03 00 00 00` |"}
  - {target: 0x0A01, status: hypothesis, text: "移植 walker の実装は 1/2 のみ相当（`rust/crates/nif-core/src/walk.rs:1927` `if self.version() >= 0x0A01_0000 { 196 } else { 168 }`、oracle `tmp/nif_oracle/orig_src/nif_parser.cpp:2123` も同一の version 分岐）。3 は未実装。"}
  - {target: 0x70, status: hypothesis, text: "- CInfo 相対 **+154 = `Solver Deactivation`、+155 = `Quality Type`、+156..+167 = `Unused 05`（12 B）** `[部分確定]`。196 変種（`scythe01`）は nif.xml 通り妥当（Solver=2/LOW、Quality=4/MO_QUAL_MOVING）。168 変種 4 標本のうち `floorplane01`=0/0、`ungrdltraphingedoor`=0/0 が nif.xml 通り、`handscythe01`/`oar01` は `0x70`/`0x3f` で範囲外かつ `Unused 05` 非ゼロ。16 B の**サイズと最初の 2 フィールドは確定**、残り 14 B のフィールド境界は 4 標本中 2 標本で矛盾するため部分確定に留める。"}
  - {target: 0x07, status: hypothesis, text: "- 陰性（多重性）: CInfo+152/+153 を入れ替える解釈（Deactivator 先）は、`floorplane01` が Motion=0x07/Deact=0x01 に割れる一方 0x01 単独では非整合となり不成立。"}
  - {target: 970a6238, status: hypothesis, text: "- nifxml: `/mnt/d/re/nifxml/nif.xml`（`niftools/nifxml` @`970a6238`）。"}
値表: claims.tsv#42312-42321, targets.tsv

# v765 bhk CInfo 末尾 16B と 2010/2014 変種（v750 の続き）

判定語彙: `[確定(命令)]` / `[部分確定]` / `[推測]` / `[未確定]`。
対象: lane T（NIF 解析）。前提は `tmp/re/v750_bhk_legacy.md`（判別子=NIF ヘッダバージョン、`bhkRigidBodyCInfo550_660` の 168 B 変種、196 B 固定読みで 28 B 超読み）を再走しない。
`app/` は読むだけ。

## 事実

### 1. `nif.xml` の末尾 16B 定義（手順1）

source: `/mnt/d/re/nifxml/nif.xml`（`niftools/nifxml` @`970a6238`）、`<struct name="bhkRigidBodyCInfo550_660">` の最終 5 フィールド（`nif.xml:2837-2841`）:

| # | フィールド | 型 | サイズ | 有効値域（`nif.xml` の enum） |
|---|---|---|---|---|
| 1 | `Motion System` | `hkMotionType` (byte) | 1 | 0..9 |
| 2 | `Deactivator Type` | `hkDeactivatorType` (byte) | 1 | 0..2 |
| 3 | `Solver Deactivation` | `hkSolverDeactivation` (byte) | 1 | 0..5 |
| 4 | `Quality Type` | `hkQualityType` (byte) | 1 | 0..9 |
| 5 | `Unused 05` | `byte[12]` (`binary="true"`) | 12 | 任意 |

合計 **16 B**。CInfo 相対で **+152..+167**（168 B 変種）／**+180..+195**（196 B 変種）。この 5 フィールドに `since`/`until` は無く、両サイズ変種に共通。

enum 定義（値域の根拠、`nif.xml`）:
- `hkMotionType`: `MO_SYS_INVALID(0)`..`MO_SYS_CHARACTER(9)`
- `hkDeactivatorType`: `DEACTIVATOR_INVALID(0)`, `NEVER(1)`, `SPATIAL(2)`
- `hkSolverDeactivation`: `INVALID(0)`..`SOLVER_DEACTIVATION_MAX(5)`
- `hkQualityType`: `MO_QUAL_INVALID(0)`..`MO_QUAL_KEYFRAMED_REPORT(9)`

`bhkRigidBodyCInfo2010` / `2014` の末尾は別構造（§4）。2010 の対応末尾は `Motion System`+`Deactivator Type`+`Solver Deactivation`+`Quality Type`+`Auto Remove Level`+`Response Modifier Flags`+`Num Shape Keys in Contact Point`+`Force Collided Onto PPU`+`Unused 04(12)`、2014 は `Quality Type` 以降に `Auto Remove Level`..`Unused 06(3)` を持つ。

### 2. 実測照合（手順2）

移植 walker（`nif.xml` 定義を実装、trailer 着地でブロック長を裏取り）で CInfo 末尾 16 B を抽出。ファイル原文（`xxd`）:

- `handscythe01` CInfo@`1886`（168 B）、末尾@`2038`: `0402 703f def2 af3e 139f 8abb 0000 0000`
- `oar01` CInfo@`852`（168 B）、末尾@`1004`: `0402 703f def2 af3e 139f 8abb 0000 0000`
- `floorplane01` CInfo@`460`（168 B）、末尾@`612`: `0701 0000 0000 0000 0000 0000 0000 0000`
- `ungrdltraphingedoor` CInfo@`7818`（168 B）、末尾@`7970`: `0602 0000 0000 0000 0000 0000 0000 0000`
- `scythe01`（20.0.0.4、196 B 対照）CInfo@`2053`、末尾@`2233`: `0402 0204 00f0 9a04 2c00 0000 0300 0000`

§1 定義による decode:

| 検体 | NIF ver | CInfo サイズ | byte0 Motion | byte1 Deactivator | byte2 Solver | byte3 Quality | byte4..15 Unused05 |
|---|---|---|---|---|---|---|---|
| `handscythe01` | 10.0.1.0 | 168 | `0x04` BOX_INERTIA | `0x02` SPATIAL | **`0x70`=112 範囲外** | **`0x3f`=63 範囲外** | `de f2 af 3e 13 9f 8a bb 00 00 00 00` |
| `oar01` | 10.0.1.0 | 168 | `0x04` BOX_INERTIA | `0x02` SPATIAL | **`0x70`=112 範囲外** | **`0x3f`=63 範囲外** | 上と同一 |
| `floorplane01` | 10.0.1.0 | 168 | `0x07` MO_SYS_FIXED | `0x01` NEVER | `0x00` | `0x00` | 全 0 |
| `ungrdltraphingedoor` | 10.0.1.0 | 168 | `0x06` KEYFRAMED | `0x02` SPATIAL | `0x00` | `0x00` | 全 0 |
| `scythe01` | 20.0.0.4 | 196 | `0x04` BOX_INERTIA | `0x02` SPATIAL | `0x02` LOW | `0x04` MO_QUAL_MOVING | `00 f0 9a 04 2c 00 00 00 03 00 00 00` |

**v750 が指摘した「`70 3f` が範囲外」の箇所**: CInfo 相対 **+154（`Solver Deactivation`）と +155（`Quality Type`）**。ファイル絶対位置は `handscythe01` @`2040`/`2041`、`oar01` @`1006`/`1007`。`nif.xml` の有効値域（5 / 9）に対し 112 / 63 で逸脱。

### 3. `2010`/`2014` に該当する NIF バージョンの検体（手順3）

コーパス全体（`tools/BSAFileExtractor/extracted`、8032 NIF）のヘッダバージョンと BSVER（`nif.xml` の `<version>` 表より。ファイル原文の version u32 + 20.0.0.x は endian byte + user version を実測）:

| NIF version | 件数 | user version | BSVER | CInfo 選択の vercond 帰結 |
|---|---|---|---|---|
| 10.0.1.0 | 41 | — | 0 | `550_660`（168 B） |
| 10.0.1.2 | 23 | — | 1 または 3 | `550_660`（168 B） |
| 10.1.0.101 | 8 | 10 | 4 | `550_660`（196 B） |
| 10.1.0.106 | 82 | 10 | 5 | `550_660`（196 B） |
| 10.2.0.0 | 490 | 0 | 0 | `550_660`（196 B） |
| 20.0.0.4 | 7282 | 10/11 | 11 | `550_660`（196 B） |
| 20.0.0.5 | 100 | 10/11 | 11 | `550_660`（196 B） |
| 3.3.0.13 / 4.0.0.2 / 4.2.1.0 | 6 | — | 旧 | CInfo 無し |

`2010` は `#BS_GTE_SKY# #AND# (!#BS_FO4#)` = **BSVER ≥ 83 かつ ≠130**、`2014` は `#BS_FO4#` = **BSVER == 130**。コーパスの最大 BSVER は **11**（20.0.0.4/20.0.0.5 user=10/11）で、BSVER ≥ 83 の検体は **0 件**。10.0.1.0 の 41 件のうち `bhkRigidBody`/`bhkRigidBodyT` を持つのは 4 件のみ（`ungrdltraphingedoor` / `floorplane01` / `handscythe01` / `oar01`、すべて 168 B）。

**→ `2010`/`2014`（212 B）の検体は存在しない**。

### 4. 196 B 固定読みで `2010`/`2014` を読めるか（手順4）

`2010`/`2014` は `550_660` と**別構造（212 B、フィールド順・個数が異なる）**。`nif.xml` から `2010` は `Unused 01|Havok Filter|Unused 02|Unknown Int 1(uint)|Collision Response|...|Time Factor|Gravity Factor|...|Rolling Friction Multiplier|...|Auto Remove Level|Response Modifier Flags|Num Shape Keys in Contact Point|Force Collided Onto PPU|Unused 04(12)`、`2014` は `Unused 02(12)` 以降の順序が別、と確認（合計とも 212）。よって `550_660` 用の 196 B 読みを当てるとフィールド位置がずれ、`Num Constraints`/`Body Flags` で破綻する。移植パーサは BSVER 分岐を持たず 550_660 前提（`rust/crates/nif-core/src/block.rs:715` `parse_rigid_body_at` はバージョンを見ずに 196 B 固定読み）。**訂正: v750 の「196 B 固定で 28 B 超読み」は 168 変種に対する所見であり、2010/2014 はそもそも別レイアウトで、196 B では読めない。**

### 5. パーサ分岐仕様（手順5、3 行）

1. **NIF version < 10.1.0.0**（BSVER ≤ 34。Oblivion `10.0.1.0`/`10.0.1.2`）→ `bhkRigidBodyCInfo550_660` を **168 B**。
2. **NIF version ≥ 10.1.0.0**（BSVER ≤ 34。Oblivion `10.1.0.x`/`10.2.0.0`/`20.0.0.4-5`）→ `bhkRigidBodyCInfo550_660` を **196 B**。
3. **BSVER ≥ 83**（Skyrim/FO3 系）→ `bhkRigidBodyCInfo2010` を **212 B**、**BSVER == 130**（FO4）→ `bhkRigidBodyCInfo2014` を **212 B**。

移植 walker の実装は 1/2 のみ相当（`rust/crates/nif-core/src/walk.rs:1927` `if self.version() >= 0x0A01_0000 { 196 } else { 168 }`、oracle `tmp/nif_oracle/orig_src/nif_parser.cpp:2123` も同一の version 分岐）。3 は未実装。

## 判定

### 末尾 16 B の内訳

- CInfo 相対 **+152 = `Motion System`、+153 = `Deactivator Type`** `[確定(命令)]`。168 変種 3 検体 + 196 変種 1 検体の計 4 標本で、値が物体種別と整合: `floorplane01`=FIXED/NEVER（静的床）、`ungrdltraphingedoor`=KEYFRAMED/SPATIAL（扉）、`handscythe01`/`oar01`/`scythe01`=BOX_INERTIA/SPATIAL（可動武器）。既定値・値域内。
- CInfo 相対 **+154 = `Solver Deactivation`、+155 = `Quality Type`、+156..+167 = `Unused 05`（12 B）** `[部分確定]`。196 変種（`scythe01`）は nif.xml 通り妥当（Solver=2/LOW、Quality=4/MO_QUAL_MOVING）。168 変種 4 標本のうち `floorplane01`=0/0、`ungrdltraphingedoor`=0/0 が nif.xml 通り、`handscythe01`/`oar01` は `0x70`/`0x3f` で範囲外かつ `Unused 05` 非ゼロ。16 B の**サイズと最初の 2 フィールドは確定**、残り 14 B のフィールド境界は 4 標本中 2 標本で矛盾するため部分確定に留める。
- 「`70 3f` 範囲外」は §2 のとおり CInfo+154/+155 で、nif.xml の 5 フィールド順を 168 変種に当てた場合に Solver Deactivation / Quality Type に落ちる位置。2 検体のみが同一バイト列 `04 02 70 3f de f2 af 3e 13 9f 8a bb 00 00 00 00` を持ち、他の 168 剛体 2 検体は当該位置が全 0。

### 2010/2014 検体

`[確定(命令)]` コーパスに BSVER ≥ 83 の NIF は 0 件（最大 BSVER=11）→ `2010`/`2014` の検体は**存在しない**。したがって 212 B は `nif.xml` からの算出のみ `[部分確定]`、バイト検証は不能。

### 196 B 読みの可否

`[確定(命令)]` `2010`/`2014` は別レイアウトのため 196 B 固定読みでは読めない（§4）。本コーパスには存在しないため実害は表面化しない。

## 陰性対照

- 陽性（着地）: 5 検体とも walker の trailer が `remain 8` で厳密着地。ブロック長は 168 変種 `212 = 36 + 168 + 4 + 4`、196 変種 `236 = 32 + 196 + 4 + 4`。
- 陽性（定義の裏取り、196）: `scythe01` の 196 B 末尾が nif.xml 通り全フィールド妥当（Motion=4/Deact=2/Solver=2/Quality=4）→ nif.xml の末尾 5 フィールド列は 196 変種で正しい。
- 陰性（範囲）: `handscythe01`/`oar01` の CInfo+154/+155 は `hkSolverDeactivation`（≤5）・`hkQualityType`（≤9）の値域外。nif.xml 既定値（Solver=1/OFF、Quality=1/FIXED）とも不一致。→ この 2 検体の当該 2 バイトは「既定値でも値域内でもない」= 逸脱。
- 陰性（多重性）: CInfo+152/+153 を入れ替える解釈（Deactivator 先）は、`floorplane01` が Motion=0x07/Deact=0x01 に割れる一方 0x01 単独では非整合となり不成立。

## 未確認

- `handscythe01`/`oar01` の CInfo+154..+167（Solver/Quality/Unused05 相当）が**意味値か未初期化残留バイトか**は未確定。2 ファイルが完全一致する一方、168 剛体の標本は 4 件のみ（当該 2 件以外は全 0）。41 件（10.0.1.0）中で剛体を持つのは 4 件で統計不足。
- `2010`/`2014` の **212 B は nif.xml からの算出**（検体 0、バイト検証なし）`[部分確定]`。
- 168 変種の bytes[2..15] の正確なフィールド境界（nif.xml の Solver/Quality/Unused12 の並びか）は `[部分確定]`。可能性として (A) nif.xml 通り（Solver/Quality が逸脱値）、(B) 末尾 16 B が Max Linear/Angular/Pen + Motion/Deact/Solver/Quality（順序別）の 2 仮説が残るが、(B) は `scythe01`/`handscythe01` の Motion 値（4）と床/扉の Motion（7/6）が一致せず、かつ `handscythe01` の当該 float 解釈が負の penetration を生むため不採用。

## 来歴

- 解析日: 2026-12-09。lane T（NIF 解析、v750 の続き）。
- nifxml: `/mnt/d/re/nifxml/nif.xml`（`niftools/nifxml` @`970a6238`）。
- 検体: `tools/BSAFileExtractor/extracted/meshes/clutter/farm/{handscythe01,oar01,scythe01}.nif`、`.../clutter/floorplane01.nif`、`.../architecture/basementsections/ungrdltraphingedoor.nif`（すべて BSA 抽出済み、上書きなし）。
- 参照コード（読むだけ）: `rust/crates/nif-core/src/{walk.rs:1916-1931,block.rs:697-808}`、`tmp/nif_oracle/orig_src/nif_parser.cpp:3612-3709, 2123`、`app/src/main/cpp/assets/nif_parser.cpp:662`。
- 手法: scratch walker `/tmp/opencode/walk.py`（nif.xml 定義を実装、`bhkMeshShape`/`bhkMoppBvTreeShape`/`NiIntegerExtraData` ハンドラを追加）で各ブロックを着地検証。CInfo 末尾 16 B は `xxd` の原文で確認。成果物（本ファイル）以外はリポジトリに追加していない。commit なし（メインが代行）。
