id: v991
title: 事実
claim: 事実
status: hypothesis
kind: 裁定
targets: 0x400000, 00401000, 0x6948c0, 0x695254, 0x69523c, 0x72e300, 0x72e4d4
evidence: 部分確定, 推測, 未確定, v954_claim_audit.tsv
parent: v779
split: none
created: 2026-12-18
claims:
  - {target: 0x400000, status: hypothesis, text: "- PE マッピング `[確定(アドレス)]`: image_base=`0x400000`。`.text` VA=`0x401000` Raw=`0x400` / `.rdata` VA=`0xa28000` Raw=`0x627200` / `.data` VA=`0xb02000` Raw=`0x700c00`。"}
  - {target: 00401000, status: hypothesis, text: "- 正典の被覆 `[確定(アドレス)]`: `objdump_text.txt` は **`.text` の逆アセンブル**（先頭 `00401000 <.text>`）、`addr_index.tsv` は `0x401000..0xa27c38` のアドレス→行番号索引。NIF 型名/RTTI は **`.rdata`** 側にあり、本ファイルでは file offset → VA 換算（`VA = 0x400000 + RVA_rdata + (fileoff - 0x627200)`）して引用する。"}
  - {target: 0x6948c0, status: hypothesis, text: "- `.rdata` の **NIF 型名テーブル**（name→factory 用）`[確定(アドレス)]`: file `0x6948c0` 付近に連続（`...bhkSphereShape..bhkPlaneShape...hkPackedNiTriStripsData.bhkPackedNiTriStripsShape...bhkNiTriStripsShape.bhkMeshShape....bhkMultiSphereShape.bhkCylinderShape....`）。"}
  - {target: 0x695254, status: hypothesis, text: "- `bhkPackedNiTriStripsShape` @file `0x695254` = VA **`0xe96054`**（`FindAll` = 2 箇所: `0x695254`, `0x72e548`）。"}
  - {target: 0x69523c, status: hypothesis, text: "- `hkPackedNiTriStripsData` @file `0x69523c` = VA **`0xe9603c`**（同 2 箇所: `0x69523c`, `0x72e4d4`）。"}
  - {target: 0x72e300, status: hypothesis, text: "- `.rdata` の **MSVC RTTI 型記述子**（`?` 保持、`.?AV` 形式）`[確定(アドレス)]`: file `0x72e300` 付近に連続。"}
  - {target: 0x72e4d4, status: hypothesis, text: "- `.?AVhkPackedNiTriStripsData@@` @file `0x72e4d4`、`.?AVhkPackedNiTriStripsShape@@` @file `0x72e4fc` = VA `0xf2f2fc`、`.?AVbhkPackedNiTriStripsShape@@` @file `0x72e548` = VA **`0xf2f348`**。"}

# v779 v771 残差 3 点の振り分け（対象外 / 要検体 / 実装要）

判定語彙: `[確定(アドレス)]` / `[部分確定]` / `[推測]` / `[未確定]`。振り分け語彙: **対象外** / **要検体** / **実装要**（v779 追加指示で 3 語彙に拡張）。
対象: v771（`tmp/re/v771_bhk_table.md`）§未確認に残った 3 点。`app/` は読むだけ。v750/v765/v771 は再走せず引用のみ。commit なし（メインが代行）。
正典: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（7,898,624 B）＋ `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`。nifxml: `/tmp/opencode/nifxml/nif.xml` md5 `47a04c9699d6003961b1703c32907329`。

## 事実

### 0. 対象と一次資料の再確認

- exe md5 `[確定(アドレス)]`: `powershell (Get-FileHash 'D:\re\Oblivion.exe' -Algorithm MD5)` → `cdd2f0c5eff198d4f26b7b5b54ce4930`（7,898,624 B）。指示値と一致。
- PE マッピング `[確定(アドレス)]`: image_base=`0x400000`。`.text` VA=`0x401000` Raw=`0x400` / `.rdata` VA=`0xa28000` Raw=`0x627200` / `.data` VA=`0xb02000` Raw=`0x700c00`。
- 正典の被覆 `[確定(アドレス)]`: `objdump_text.txt` は **`.text` の逆アセンブル**（先頭 `00401000 <.text>`）、`addr_index.tsv` は `0x401000..0xa27c38` のアドレス→行番号索引。NIF 型名/RTTI は **`.rdata`** 側にあり、本ファイルでは file offset → VA 換算（`VA = 0x400000 + RVA_rdata + (fileoff - 0x627200)`）して引用する。

### 1. コーパス実測（新規・dump ベース）

- 型名表縦断（`/tmp/opencode/v779_scan.py`、ヘッダ→`BS Header`→型名表を読む。v776 と同一の前進規則）:

  | 指標 | 値 |
  |---|---:|
  | files / unparsed / total | 8026 / 6 / 8032 |
  | version hist | `10.0.1.0`=41 `10.0.1.2`=23 `10.1.0.101`=8 `10.1.0.106`=82 `10.2.0.0`=490 `20.0.0.4`=7282 `20.0.0.5`=100 |
  | bsver hist | 1:14 / 3:9 / 4:8 / 5:82 / 6:172 / 7:16 / 8:45 / 9:228 / 11:7411（**最大 11**） |
  | `bhkPackedNiTriStripsShape` | **0 files** |
  | `hkPackedNiTriStripsData` | **0 files** |
  | `bhkNiTriStripsShape` | 4466 files |

- 生バイト grep（独立手法、`grep -rl <name> tools/BSAFileExtractor/extracted/meshes/`）`[確定(アドレス)]`: `bhkPackedNiTriStripsShape`=**0**、`hkPackedNiTriStripsData`=**0**、`bhkNiTriStripsShape`=**4466**。型名表 scan と一致。
- walk 実測（`/tmp/opencode/v776_walkprobe`、`nif-core` 直結、本タスクで再走）`[確定(アドレス)]`: `total=8032 / walked=8032 / walk_fail=0 / header_fail=0`。v776 の同コーパス結果（`walked=8032`）と一致。
- 一致確認 `[確定(アドレス)]`: 版ヒストグラム・BSVER 最大 11・bhk 型 25 種は v771 §4.3 と `corpus_bhk_types.txt` に一致。

### 2. exe 側の型サポート（新規・アドレス）

- `.rdata` の **NIF 型名テーブル**（name→factory 用）`[確定(アドレス)]`: file `0x6948c0` 付近に連続（`...bhkSphereShape..bhkPlaneShape...hkPackedNiTriStripsData.bhkPackedNiTriStripsShape...bhkNiTriStripsShape.bhkMeshShape....bhkMultiSphereShape.bhkCylinderShape....`）。
  - `bhkPackedNiTriStripsShape` @file `0x695254` = VA **`0xe96054`**（`FindAll` = 2 箇所: `0x695254`, `0x72e548`）。
  - `hkPackedNiTriStripsData` @file `0x69523c` = VA **`0xe9603c`**（同 2 箇所: `0x69523c`, `0x72e4d4`）。
- `.rdata` の **MSVC RTTI 型記述子**（`?` 保持、`.?AV` 形式）`[確定(アドレス)]`: file `0x72e300` 付近に連続。
  - `.?AVhkPackedNiTriStripsData@@` @file `0x72e4d4`、`.?AVhkPackedNiTriStripsShape@@` @file `0x72e4fc` = VA `0xf2f2fc`、`.?AVbhkPackedNiTriStripsShape@@` @file `0x72e548` = VA **`0xf2f348`**。
  - 同一 RTTI 列に `.?AVbhkNiTriStripsShape@@`、`.?AVbhkPlaneShape@@`、`.?AVbhkCylinderShape@@`、`.?AVhkShapeCollection@@`、`.?AV?$NiTLargeArray@VhkNiTriStripsData@@@@` など。
- → **Oblivion.exe は `bhkPackedNiTriStripsShape` / `hkPackedNiTriStripsData` / `hkPackedNiTriStripsShape` の実クラスを実装している** `[確定(アドレス)]`。
- 同一計器での弁別 `[確定(アドレス)]`（`findstr /M`）: FO3+/Skyrim/FO4 専用型は **ABSENT**（`bhkCompressedMeshShape` / `bhkConvexListShape` / `bhkPoseArray` / `bhkLiquidAction` / `bhkRagdollSystem` / `bhkPhysicsSystem` / `bhkOrientHingedBodyAction`）。Oblivion 版域型は **FOUND**（`bhkPlaneShape` / `bhkCylinderShape` / `bhkBreakableConstraint` / `hkQuaternion` / `hkMatrix3`）。exe の型テーブルは Oblivion 世代に限定されており、FO3+ 型の不在と Oblivion 型の存在が対になっている。

### 3. 点2: `2010`/`2014` の必要検体バージョン

- `bhkRigidBody` の CInfo 選択（nif.xml, v750 §2 引用）`[確定(アドレス)]`: `2010` = `#BS_GTE_SKY# #AND# (!#BS_FO4#)` = **BSVER ≥ 83 かつ ≠ 130**、`2014` = `#BS_FO4#` = **BSVER == 130**。
- verset 対応 `[確定(アドレス)]`: BSVER 83 は `V20_2_0_7_SKY`（NIF 20.2.0.7、Skyrim）に相当。BSVER 130 は `V20_2_0_7_FO4`（FO4）。いずれも **NIF 版 20.2.0.7 圏**で、コーパス版域（`10.0.1.0`〜`20.0.0.5`、BSVER ≤ 11）より外側。
- コーパス §1: 最大 BSVER = **11**、`>= 83` の件数 = **0**。40 件（`10.0.1.0`）は BSVER = 0。→ **必要検体（BSVER ≥ 83）を満たすファイルは 41 件（`10.0.1.0`）中 0、コーパス 8032 中 0**。

### 4. 点3: `#BETHESDA#` は verset（condexpr ではない）

- nif.xml のトークン群 `[確定(アドレス)]`: `verexpr`（`nif.xml:5`, attrs=`vercond`） / `condexpr`（`nif.xml:35`, attrs=`cond`） / `verset`（`nif.xml:41`, attrs=`versions`）の 3 種。
  - `#BSSTREAMHEADER#` は **condexpr**（`nif.xml:38`）。
  - `#BETHESDA#` は **verset**（`nif.xml:43`）であり、condexpr ではない。値は版名集合 `V10_0_1_2 V10_1_0_101 ... V20_2_0_7_F76`（`V10_0_1_0` を含まない）。
- 意味の違い `[確定(アドレス)]`: verset は「型・構造が制限される**版の集合**」＝定義レベルの型可用性（`<niobject>` 等の `versions=` 属性。`versions="#BETHESDA#"` は nif.xml に 122 箇所）。condexpr は「フィールドの挿入/省略を起こす**条件式**」。verset はバイトを挿入も省略もしない（フィールド単位の版差は `since`/`until`/`vercond` が担う）。
- パーサ実装 `[確定(アドレス)]`: `rust/crates/nif-core/src/` に `verset`/`BETHESDA` 依存は **0**（grep）。パーサはファイル内の型名表でブロック型を選び、フィールド有無は `since`/`until`/`vercond` で決める。10.0.1.0 の 41 件は legacy 版分岐で解析され、v776 で `walked=8032/8032`。

