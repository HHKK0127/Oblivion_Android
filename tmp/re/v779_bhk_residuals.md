id: v779
title: v779 v771 残差 3 点の振り分け（対象外 / 要検体 / 実装要）
claim: 判定語彙: [確定(アドレス)] / [部分確定] / [推測] / [未確定]。振り分け語彙: **対象外** / **要検体** / **実装要**（v779 追加指示で 3 語彙に拡張）。
status: confirmed
kind: 確定
targets: 0x401000, 0x400000, 0x627200, 0x69523c, 0x695254, 0x72e4d4, 0x72e548, 0xa27c38, 0x400, 0x6948c0, 0x700c00, 0x72e300
evidence: 部分確定, 推測, 未確定
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- PE マッピング `[確定(アドレス)]`: image_base=`0x400000`。`.text` VA=`0x401000` Raw=`0x400` / `.rdata` VA=`0xa28000` Raw=`0x627200` / `.data` VA=`0xb02000` Raw=`0x700c00`。"}
  - {target: 00401000, status: hypothesis, text: "- 正典の被覆 `[確定(アドレス)]`: `objdump_text.txt` は **`.text` の逆アセンブル**（先頭 `00401000 <.text>`）、`addr_index.tsv` は `0x401000..0xa27c38` のアドレス→行番号索引。NIF 型名/RTTI は **`.rdata`** 側にあり、本ファイルでは file offset → VA 換算（`VA = 0x400000 + RVA_rdata + (fileoff - 0x627200)`）して引用する。"}
  - {target: 0x6948c0, status: hypothesis, text: "- `.rdata` の **NIF 型名テーブル**（name→factory 用）`[確定(アドレス)]`: file `0x6948c0` 付近に連続（`...bhkSphereShape..bhkPlaneShape...hkPackedNiTriStripsData.bhkPackedNiTriStripsShape...bhkNiTriStripsShape.bhkMeshShape....bhkMultiSphereShape.bhkCylinderShape....`）。"}
  - {target: 0x695254, status: hypothesis, text: "- `bhkPackedNiTriStripsShape` @file `0x695254` = VA **`0xe96054`**（`FindAll` = 2 箇所: `0x695254`, `0x72e548`）。"}
  - {target: 0x69523c, status: hypothesis, text: "- `hkPackedNiTriStripsData` @file `0x69523c` = VA **`0xe9603c`**（同 2 箇所: `0x69523c`, `0x72e4d4`）。"}
  - {target: 0x72e300, status: hypothesis, text: "- `.rdata` の **MSVC RTTI 型記述子**（`?` 保持、`.?AV` 形式）`[確定(アドレス)]`: file `0x72e300` 付近に連続。"}
  - {target: 0x72e4d4, status: hypothesis, text: "- `.?AVhkPackedNiTriStripsData@@` @file `0x72e4d4`、`.?AVhkPackedNiTriStripsShape@@` @file `0x72e4fc` = VA `0xf2f2fc`、`.?AVbhkPackedNiTriStripsShape@@` @file `0x72e548` = VA **`0xf2f348`**。"}
  - {target: 0xe96070, status: hypothesis, text: "- **exe 文字列計器が生きた計器であること** `[確定(アドレス)]`: 同 `FindAll`/`findstr` で、存在する語 `NiNode` = FOUND、`bhkNiTriStripsShape` @VA `0xe96070` = FOUND。FO3+/Skyrim 専用 `bhkCompressedMeshShape` = ABSENT。捏造語 `bhkXXXNoSuchTypeZXQZ` = **0 件**（誤ヒットしない）。→ Oblivion 型 FOUND / FO3+ 型 ABSENT / 捏造語 0 の 3 値が揃うので、`bhkPackedNiTriStripsShape` FOUND は「常に FOUND を返す計器の陽性」ではない。"}
  - {target: 0x401000, status: hypothesis, text: "- exe: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（7,898,624 B）。`/mnt/d` の 9p が不安定なため exe 走査は Windows `powershell.exe`（`[System.IO.File]::ReadAllBytes` / `findstr`）。`objdump_text.txt`＝`.text` 逆アセンブル、`addr_index.tsv`＝`0x401000..0xa27c38` のアドレス索引。"}
  - {target: 970a6238, status: hypothesis, text: "- nifxml: `niftools/nifxml` @`970a6238`（`/tmp/opencode/nifxml/nif.xml`、md5 `47a04c9699d6003961b1703c32907329`）。参照: `verexpr` 5、`condexpr` 35、`#BSSTREAMHEADER#` 38、`verset` 41、`#BETHESDA#` 43、`bhkPackedNiTriStripsShape` 3193-3205、`hkPackedNiTriStripsData` 3958-3971。"}
created: 2026-12-09
値表: claims.tsv#43034-43043, targets.tsv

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

## 判定

- **点1 = 要検体** `[確定(アドレス)]`。理由: nif.xml の版条件（`#BETHESDA#`, `nif.xml:43`）はコーパス版（`V10_0_1_2`〜`V20_0_0_5_OBL`）を**被覆**し、型を版で排除しない。加えて Oblivion.exe は実クラスを実装する（§2）。よって「この版/範囲では発生し得ない」条件は成立せず、0 件は**検体側の欠落**に帰せられる。`bhkPackedNiTriStripsShape` の `Num Sub Shapes`/`Sub Shapes` が `until="20.0.0.5"`（＝Oblivion Shivering Isles 版まで有効）であることも版域被覆と整合する。`app/` の walk は既に本 2 型のアームを持つ（v771 §4.1）ため実装要ではなく検体待ち。
- **点2 = 要検体** `[確定(アドレス)]`。必要検体は BSVER ≥ 83（2010、NIF 20.2.0.7／Skyrim 圏）または BSVER == 130（2014、FO4）。コーパス最大 BSVER = 11、該当 **0 件**（41 件中・8032 中とも 0）。したがって 212 B は nif.xml 算出のみ `[部分確定]`、バイト検証は検体待ちで閉じる。
- **点3 = 対象外** `[確定(アドレス)]`。`#BETHESDA#` は **verset**（`nif.xml:41/43`）で、condexpr（`#BSSTREAMHEADER#`, `nif.xml:38`）とは別トークン種。**「ヘッダ文字列の有無で分岐」は不要**（verset はバイトを持たず、フィールドの挿入/省略も起こさない）。パーサは型名表で型を選び `since`/`until`/`vercond` でフィールドを決めるため（nif-core に verset 依存 0）、`V10_0_1_0` が `#BETHESDA#` に無いことは実装差分を生まない。10.0.1.0 の 41 件は legacy 分岐で walk 済み（= 間接証拠）。→ 実装要ではない。**したがって 3 点は「点1・点2 = 要検体 / 点3 = 対象外」に振り分ける。**

## 陰性対照

- **exe 文字列計器が生きた計器であること** `[確定(アドレス)]`: 同 `FindAll`/`findstr` で、存在する語 `NiNode` = FOUND、`bhkNiTriStripsShape` @VA `0xe96070` = FOUND。FO3+/Skyrim 専用 `bhkCompressedMeshShape` = ABSENT。捏造語 `bhkXXXNoSuchTypeZXQZ` = **0 件**（誤ヒットしない）。→ Oblivion 型 FOUND / FO3+ 型 ABSENT / 捏造語 0 の 3 値が揃うので、`bhkPackedNiTriStripsShape` FOUND は「常に FOUND を返す計器の陽性」ではない。
- **コーパス計器** `[確定(アドレス)]`: `bhkNiTriStripsShape` = 4466（値が出る）に対し `bhkPackedNiTriStripsShape` = 0・`hkPackedNiTriStripsData` = 0。型名表 scan（`v779_scan.py`）と生バイト grep の 2 手法が同一値。→ 0 は「死んだ計器の 0」ではない。
- **点2 計器** `[確定(アドレス)]`: bsver ヒストグラムが `11:7411` を出せる（値域に値がある）一方 `>= 83` は 0。値域外の 0 ではなく、実測の 0。
- **点3 分岐の要否** `[確定(アドレス)]`: 同型の condexpr `#BSSTREAMHEADER#` は分岐を要した（v776: `skip_bs=False` で 41/8032 のみ解析、`skip_bs=True` で 8026/8032）。verset `#BETHESDA#` にはこの種の切替が存在しない（byte なし・挿入省略なし）ため、分岐要否が `#BSSTREAMHEADER#` と**異なる**ことを裏取りする。

## 未確認

- `[未確定]` Oblivion の他 BSA/DLC（Shivering Isles 等）は本抽出範囲に含まれない。Oblivion の**出荷メッシュが実際に** `bhkPackedNiTriStripsShape` を使うかは本範囲（`Oblivion - Meshes.bsa` 相当、8032 中 0）では観測されない。exe が実クラスを持つ（§2）ため「型が版で排除される」条件は満たさず、要検体に寄せた。
- `[部分確定]` 点1 の実装側: `walk.rs` の `bhkPackedNiTriStripsShape` は `hkSubPartData` を常に 12 B で読む（v771 §4.4）。`hkSubPartData` は 10.0.1.2 以下で 16 B のため、当該版検体が来れば 4 B ずれる可能性（検体 0 件で顕在化せず）。
- `[部分確定]` 点2 の 212 B は nif.xml 算出のみ（BSVER ≥ 83 検体 0 件、バイト検証不能）。
- `[未確定]` 点3 はゲーム側の型選択を直接実測していない（10.0.1.0 の 41 件が walk 成功という間接証拠まで）。verset の `V10_0_1_0` 欠落がゲームに与える影響は本範囲では 0。

## 来歴

- 解析日: 2026-12-09。lane N 相当（v771 残差 3 点の振り分け）。v750/v765/v771 は再走せず引用のみ。`app/` 編集なし。
- exe: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（7,898,624 B）。`/mnt/d` の 9p が不安定なため exe 走査は Windows `powershell.exe`（`[System.IO.File]::ReadAllBytes` / `findstr`）。`objdump_text.txt`＝`.text` 逆アセンブル、`addr_index.tsv`＝`0x401000..0xa27c38` のアドレス索引。
- nifxml: `niftools/nifxml` @`970a6238`（`/tmp/opencode/nifxml/nif.xml`、md5 `47a04c9699d6003961b1703c32907329`）。参照: `verexpr` 5、`condexpr` 35、`#BSSTREAMHEADER#` 38、`verset` 41、`#BETHESDA#` 43、`bhkPackedNiTriStripsShape` 3193-3205、`hkPackedNiTriStripsData` 3958-3971。
- 検体: `tools/BSAFileExtractor/extracted/meshes/` の NIF 8032 件。
- 手法と成果物（リポジトリ外）: 型名表縦断 `/tmp/opencode/v779_scan.py` ＋ `/tmp/opencode/v779_scan.txt`、生バイト grep（`grep -rl`）、walk は `nif-core` 直結プローブ `/tmp/opencode/v776_walkprobe`（本タスクで再走: `total=8032 / walked=8032 / walk_fail=0 / header_fail=0`）、exe 走査は powershell の `FindAll`/`findstr`。リポジトリに追加したのは本ファイルのみ。commit なし（メインが代行）。
