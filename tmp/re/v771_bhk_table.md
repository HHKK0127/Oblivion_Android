id: v771
title: v771 bhk 全表 — nif.xml の Havok 衝突定義と現行パーサ突合
claim: 判定語彙: [確定(アドレス)] / [部分確定] / [推測] / [未確定]。
status: confirmed
kind: 確定
targets: 0x0A01, 0x0A00, 0x0A000100, 0x0A000102, 0x0A010065, 0x0A01006A, 0x0A020000, 0x14000004, 0x14000005
evidence: 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 970a6238, status: hypothesis, text: "対象: `niftools/nifxml` @`970a6238` の `nif.xml`（`niftoolsxml version=\"0.10.0.0\"`）と、現行 NIF パーサ（`rust/crates/nif-core/src/{walk.rs,block.rs}`、`app/src/main/cpp/assets/nif_parser.cpp` は Rust FFI へ委譲）。`app/` は読むだけ。"}
  - {target: 970a6238, status: hypothesis, text: "- `git rev-parse HEAD` = `970a6238218a106daaeb89a61bcda0eeaf9d08c4`（`Sun Jun 18 14:55:59 2023 +0200`、working tree clean）。v750/v765 が引用する `970a6238` と一致。"}
  - {target: 0x0A000100, status: hypothesis, text: "| `10.0.1.0` (0x0A000100) | 41 | — | 0（BS Header 無し） | Oblivion 初期メッシュ |"}
  - {target: 0x0A000102, status: hypothesis, text: "| `10.0.1.2` (0x0A000102) | 23 | — | 1:14 / 3:9 | BS Header 有り |"}
  - {target: 0x0A010065, status: hypothesis, text: "| `10.1.0.101` (0x0A010065) | 8 | 10 | 4 | |"}
  - {target: 0x0A01006A, status: hypothesis, text: "| `10.1.0.106` (0x0A01006A) | 82 | 10 | 5 | |"}
  - {target: 0x0A020000, status: hypothesis, text: "| `10.2.0.0` (0x0A020000) | 490 | 10 | 6:172 / 7:16 / 8:45 / 9:228 | |"}
  - {target: 0x14000004, status: hypothesis, text: "| `20.0.0.4` (0x14000004) | 7282 | 10/11 | 11 | 大半は user=11 |"}
  - {target: 0x14000005, status: hypothesis, text: "| `20.0.0.5` (0x14000005) | 100 | 10/11 | 11 | Shivering Isles |"}
  - {target: 0x0A01, status: hypothesis, text: "- rigid body: `bhkRigidBody` / `bhkRigidBodyT`（`block.rs:701-841`）。CInfo は `version >= 0x0A01_0000` で 196、未満で 168（`block.rs:764`）。"}
  - {target: 0x0A00, status: hypothesis, text: "`walk.rs` はブロック本体の先頭に **per-block prefix 4 B** を置く（`walk.rs:152-157`、version `0x0A00_0100..=0x0A01_006A`、すなわち 10.0.1.x と 10.1.0.x）。`block_body_prefix`（`walk.rs:77-88`）は `bhkCollisionObject`/`bhkBlendCollisionObject`/`bhkSPCollisionObject` で 0、10.0.1.2 以下では `bhkListShape`/`bhkMeshShape` で 0、他は 4。"}
  - {target: 0x0A01, status: hypothesis, text: "`walk.rs:1927` / `block.rs:764` は `version >= 0x0A01_0000` で 196、未満で 168 の 2 分岐のみ。`bhkRigidBodyCInfo2010`（`#BS_GTE_SKY#` = BSVER>=83）と `2014`（BSVER==130）は **未実装**（v765 の指摘と一致）`[確定(アドレス)]`。コーパス最大 BSVER=11 のため実害なし。"}
  - {target: 970a6238, status: hypothesis, text: "- nifxml: `niftools/nifxml` @`970a6238`（`/tmp/opencode/nifxml/nif.xml`。`/mnt/d/re/nifxml/nif.xml` と同一。2026-12-09 時点で `/mnt/d` 未接続のため git 管理 clone で照合、md5 `47a04c9699d6003961b1703c32907329`）。"}
値表: claims.tsv#42454-42466, targets.tsv

# v771 bhk 全表 — nif.xml の Havok 衝突定義と現行パーサ突合

判定語彙: `[確定(アドレス)]` / `[部分確定]` / `[推測]` / `[未確定]`。
対象: `niftools/nifxml` @`970a6238` の `nif.xml`（`niftoolsxml version="0.10.0.0"`）と、現行 NIF パーサ（`rust/crates/nif-core/src/{walk.rs,block.rs}`、`app/src/main/cpp/assets/nif_parser.cpp` は Rust FFI へ委譲）。`app/` は読むだけ。
v750（`tmp/re/v750_bhk_legacy.md`）・v765（`tmp/re/v765_bhk_cinfo_tail.md`）を再走せず、その上位表として束ねる。

## 事実

### 1. 出典と版域の土台（手順1/2 の前提）

- `nif.xml` の同定 `[確定(アドレス)]`: 検体は `/tmp/opencode/nifxml/nif.xml`（lane N 取得分。`/mnt/d/re/nifxml/nif.xml` と同一。2026-12-09 時点で `/mnt/d` がデバイス未接続のため、git 管理された clone で照合）。
  - `git rev-parse HEAD` = `970a6238218a106daaeb89a61bcda0eeaf9d08c4`（`Sun Jun 18 14:55:59 2023 +0200`、working tree clean）。v750/v765 が引用する `970a6238` と一致。
  - md5 `47a04c9699d6003961b1703c32907329`（551.8 KB、8563 行）。
  - `nif.xml:3` = `<niftoolsxml version="0.10.0.0">`。
- verexpr の境界（`nif.xml:10-31`）`[確定(アドレス)]`:

  | token | 展開 | 意味 |
  |---|---|---|
  | `#NISTREAM#` | `(#BSVER# == 0)` | Bethesda ストリームでない |
  | `#BSSTREAM#` | `(#BSVER# > 0)` | Bethesda ストリーム |
  | `#NI_BS_LTE_16#` | `(#BSVER# <= 16)` | BSVER 16 まで |
  | `#NI_BS_LT_FO3#` | `(#BSVER# < 34)` | FO3 未満 |
  | `#NI_BS_LTE_FO3#` | `(#BSVER# <= 34)` | FO3 まで |
  | `#NI_BS_LT_SSE#` | `(#BSVER# < 100)` | SSE 未満 |
  | `#NI_BS_LT_FO4#` | `(#BSVER# < 130)` | FO4 未満 |
  | `#BS_GT_FO3#` | `(#BSVER# > 34)` | FO3 超 |
  | `#BS_GTE_FO3#` | `(#BSVER# >= 34)` | FO3 以降 |
  | `#BS_GTE_SKY#` | `(#BSVER# >= 83)` | Skyrim 以降 |
  | `#BS_SSE#` | `(#BSVER# == 100)` | SSE |
  | `#BS_FO4#` | `(#BSVER# == 130)` | FO4（dev 132/139 除く） |
  | `#BS_FO4_2#` | `(#BSVER# >= 130) && (#BSVER# <= 139)` | FO4/76 + dev |

- `#BETHESDA#` の verset（`nif.xml:43`）`[確定(アドレス)]`。**`#BETHESDA#` は verset であり、`#BSSTREAMHEADER#`（condexpr, `nif.xml:35/38`）とは別トークン種**（v779/v786）。verset は定義レベルの版域で、バイトを持たずフィールド挿入/省略を起こさない:
  `V10_0_1_2 V10_1_0_101 V10_1_0_106 V10_2_0_0__10 V20_0_0_4__10 V20_0_0_4__11 V20_0_0_5_OBL V20_2_0_7__11_1..__11_8 V20_2_0_7_FO3 V20_2_0_7_SKY V20_2_0_7_SSE V20_2_0_7_FO4 V20_2_0_7_F76`。
  - 注意 `[部分確定]`: **`V10_0_1_0` は `#BETHESDA#` に含まれない**。にもかかわらずコーパスには version `10.0.1.0` の Bethesda NIF が 41 件あり、`bhkCollisionObject`/`bhkRigidBodyT` を持つ（§4）。nif.xml の `versions="#BETHESDA#"` は 10.0.1.0 を厳密には被覆しない（10.0.1.0 は Zoo Tycoon 2 / Civilization IV と共用の版）。個別フィールドの `since`/`until`（`10.0.1.2`・`10.1.0.0`）が 10.0.1.0 を救う形になっている。
- コーパス版域（`tools/BSAFileExtractor/extracted`、8032 NIF、ヘッダ全走査）`[確定(アドレス)]`:

  | NIF version | 件数 | user | BSVER 実測 | 備考 |
  |---|---:|---|---|---|
  | `10.0.1.0` (0x0A000100) | 41 | — | 0（BS Header 無し） | Oblivion 初期メッシュ |
  | `10.0.1.2` (0x0A000102) | 23 | — | 1:14 / 3:9 | BS Header 有り |
  | `10.1.0.101` (0x0A010065) | 8 | 10 | 4 | |
  | `10.1.0.106` (0x0A01006A) | 82 | 10 | 5 | |
  | `10.2.0.0` (0x0A020000) | 490 | 10 | 6:172 / 7:16 / 8:45 / 9:228 | |
  | `20.0.0.4` (0x14000004) | 7282 | 10/11 | 11 | 大半は user=11 |
  | `20.0.0.5` (0x14000005) | 100 | 10/11 | 11 | Shivering Isles |
  | 計 | 8026 解析 / 8032（6 未解析） | | | v765 の履歴と一致 |

  - ヘッダ実測（scan 手法、`[確定(アドレス)]`）: Bethesda ストリームでは nif.xml `Header` の `BS Header` (`#BSSTREAMHEADER#`) フィールドが `Num Blocks` と `Num Block Types` の間に挿入される。`BSStreamHeader` (`nif.xml:1952-1960`) = `BS Version(ulittle32)` + `Author(ExportString)` + `Unknown Int(uint, BS Version>130)` + `Process Script(ExportString, BS Version<131)` + `Export Script(ExportString)` + `Max Filepath(ExportString, BS Version>=103)`。`ExportString` (`nif.xml:1889`) = `Length(byte)` + `char[Length]`。**`#BSSTREAMHEADER#` は nif.xml の condexpr トークンで、ファイルにバイトを持たない**（v776: grep 0 件）。**通過数は「挿入の有無」ではなくバージョン分岐で決まる**（v776）: condexpr を実装した正しい走査は 8026/8032（本 v771 の scan）/ 8032/8032（walk, v776）、`skip_bs=False`（無視）では 10.0.1.0 の 41 件のみ（7991 未解析）を独立再現。

### 2. `bhk*`/`hk*` 定義の全リスト（105 件）

`[確定(アドレス)]` `name="bhk..."`/`name="hk..."` の全定義（`<niobject>`/`<struct>`/`<enum>`/`<bitfield>`/`<bitflags>`、`nif.xml` 行番号つき）。
- `size@10.0.1.0` / `size@20.0.0.4` は §3 の定義から算出した **フィールド合計**（niobject は継承鎖込みの実サイズ、struct は自フィールド合計）。`VAR` = 配列長が他フィールド依存で固定値なし。enum/bitfield は storage 由来のため値は無し（`-`）。
- `versions` は定義レベルの版域。`Bethesda全般(10.0.1.2〜,10.0.1.0含まず)` は `#BETHESDA#`（§1 の注記のとおり 10.0.1.0 を含まない）。

| 名前 | kind | nif.xml行 | versions | inherit | abstract | size@10.0.1.0 | size@20.0.0.4 |
|---|---|---:|---|---|---|---:|---:|
| `hkQuaternion` | struct | 1795 | #BETHESDA# | - |  | 16 | 16 |
| `hkMatrix3` | struct | 1860 | #BETHESDA# | - |  | 48 | 48 |
| `bhkWeldInfo` | bitfield | 2239 | - | - |  | - | - |
| `hkSubPartData` | struct | 2301 | #BETHESDA# | - |  | 16 | 12 |
| `hkAabb` | struct | 2308 | #BETHESDA# | - |  | 32 | 32 |
| `bhkConstraintCInfo` | struct | 2322 | #BETHESDA# | - |  | 16 | 16 |
| `bhkConstraintChainCInfo` | struct | 2330 | #BETHESDA# | - |  | VAR | VAR |
| `bhkPositionConstraintMotor` | struct | 2337 | #BETHESDA# | - |  | 25 | 25 |
| `bhkVelocityConstraintMotor` | struct | 2350 | #BETHESDA# | - |  | 18 | 18 |
| `bhkSpringDamperConstraintMotor` | struct | 2360 | #BETHESDA# | - |  | 17 | 17 |
| `bhkConstraintMotorCInfo` | struct | 2377 | #BETHESDA# | - |  | VAR | VAR |
| `bhkRagdollConstraintCInfo` | struct | 2385 | #BETHESDA# | - |  | 120 | 120 |
| `bhkLimitedHingeConstraintCInfo` | struct | 2416 | #BETHESDA# | - |  | 124 | 124 |
| `bhkHingeConstraintCInfo` | struct | 2447 | #BETHESDA# | - |  | 80 | 80 |
| `bhkBallAndSocketConstraintCInfo` | struct | 2467 | #BETHESDA# | - |  | 32 | 32 |
| `bhkPrismaticConstraintCInfo` | struct | 2474 | #BETHESDA# | - |  | 140 | 140 |
| `bhkStiffSpringConstraintCInfo` | struct | 2506 | #BETHESDA# | - |  | 36 | 36 |
| `bhkMeshMaterial` | struct | 2603 | #SKY_AND_LATER# | - |  | - | 8 |
| `bhkCMSBigTri` | struct | 2609 | #SKY_AND_LATER# | - |  | - | 12 |
| `bhkQsTransform` | struct | 2616 | #SKY_AND_LATER# | - |  | - | 32 |
| `bhkCMSChunk` | struct | 2622 | #SKY_AND_LATER# | - |  | - | VAR |
| `bhkMalleableConstraintCInfo` | struct | 2638 | #BETHESDA# | - |  | VAR | VAR |
| `bhkWrappedConstraintData` | struct | 2653 | #BETHESDA# | - |  | VAR | VAR |
| `bhkWorldObjCInfoProperty` | struct | 2751 | #BETHESDA# | - |  | 12 | 12 |
| `bhkWorldObjectCInfo` | struct | 2758 | #BETHESDA# | - |  | 20 | 20 |
| `bhkEntityCInfo` | struct | 2797 | #BETHESDA# | - |  | 4 | 4 |
| `bhkRigidBodyCInfo550_660` | struct | 2808 | #BETHESDA# | - |  | 168 | 196 |
| `bhkRigidBodyCInfo2010` | struct | 2844 | #BETHESDA# | - |  | 212 | 212 |
| `bhkRigidBodyCInfo2014` | struct | 2887 | #BETHESDA# | - |  | 212 | 212 |
| `hkpMoppCode` | struct | 3140 | #BETHESDA# | - |  | VAR | VAR |
| `bhkRefObject` | niobject | 2743 | #BETHESDA# | NiObject | true | 0 | 0 |
| `bhkSerializable` | niobject | 2747 | #BETHESDA# | bhkRefObject | true | 0 | 0 |
| `bhkWorldObject` | niobject | 2765 | #BETHESDA# | bhkSerializable | true | 32 | 28 |
| `bhkPhantom` | niobject | 2773 | #BETHESDA# | bhkWorldObject | true | 32 | 28 |
| `bhkAabbPhantom` | niobject | 2778 | #BETHESDA# | bhkPhantom |  | 72 | 68 |
| `bhkShapePhantom` | niobject | 2786 | #BETHESDA# | bhkPhantom | true | 32 | 28 |
| `bhkSimpleShapePhantom` | niobject | 2790 | #BETHESDA# | bhkShapePhantom |  | 104 | 100 |
| `bhkEntity` | niobject | 2803 | #BETHESDA# | bhkWorldObject | true | 36 | 32 |
| `bhkRigidBody` | niobject | 2931 | #BETHESDA# | bhkEntity |  | VAR | VAR |
| `bhkRigidBodyT` | niobject | 2944 | #BETHESDA# | bhkRigidBody |  | VAR | VAR |
| `bhkAction` | niobject | 2949 | #BETHESDA# | bhkSerializable | true | 0 | 0 |
| `bhkUnaryAction` | niobject | 2953 | #BETHESDA# | bhkAction | true | 12 | 12 |
| `bhkBinaryAction` | niobject | 2959 | #BETHESDA# | bhkAction | true | 16 | 16 |
| `bhkConstraint` | niobject | 2966 | #BETHESDA# | bhkSerializable | true | 16 | 16 |
| `bhkLimitedHingeConstraint` | niobject | 2971 | #BETHESDA# | bhkConstraint |  | 140 | 140 |
| `bhkMalleableConstraint` | niobject | 2977 | #BETHESDA# | bhkConstraint |  | 16 | 16 |
| `bhkStiffSpringConstraint` | niobject | 2983 | #BETHESDA# | bhkConstraint |  | 52 | 52 |
| `bhkRagdollConstraint` | niobject | 2988 | #BETHESDA# | bhkConstraint |  | 136 | 136 |
| `bhkPrismaticConstraint` | niobject | 2995 | #BETHESDA# | bhkConstraint |  | 156 | 156 |
| `bhkHingeConstraint` | niobject | 3002 | #BETHESDA# | bhkConstraint |  | 96 | 96 |
| `bhkBallAndSocketConstraint` | niobject | 3007 | #BETHESDA# | bhkConstraint |  | 48 | 48 |
| `bhkBallSocketConstraintChain` | niobject | 3013 | #BETHESDA# | bhkSerializable |  | VAR | VAR |
| `bhkShape` | niobject | 3024 | #BETHESDA# | bhkSerializable | true | 0 | 0 |
| `bhkTransformShape` | niobject | 3029 | #BETHESDA# | bhkShape |  | 88 | 84 |
| `bhkConvexShapeBase` | niobject | 3038 | #BETHESDA# | bhkShape | true | 0 | 0 |
| `bhkSphereRepShape` | niobject | 3042 | #BETHESDA# | bhkConvexShapeBase | true | 8 | 4 |
| `bhkConvexShape` | niobject | 3047 | #BETHESDA# | bhkSphereRepShape | true | 12 | 8 |
| `bhkHeightFieldShape` | niobject | 3052 | #BETHESDA# | bhkShape | true | 8 | 4 |
| `bhkPlaneShape` | niobject | 3057 | #BETHESDA# | bhkHeightFieldShape |  | 68 | 64 |
| `bhkSphereShape` | niobject | 3066 | #BETHESDA# | bhkConvexShape |  | 12 | 8 |
| `bhkCylinderShape` | niobject | 3070 | #BETHESDA# | bhkConvexShape |  | 68 | 64 |
| `bhkCapsuleShape` | niobject | 3079 | #BETHESDA# | bhkConvexShape |  | 52 | 48 |
| `bhkBoxShape` | niobject | 3088 | #BETHESDA# | bhkConvexShape |  | 36 | 32 |
| `bhkConvexVerticesShape` | niobject | 3095 | #BETHESDA# | bhkConvexShape |  | VAR | VAR |
| `bhkConvexTransformShape` | niobject | 3107 | #BETHESDA# | bhkConvexShapeBase |  | 88 | 84 |
| `bhkConvexSweepShape` | niobject | 3117 | V10_0_1_0 | bhkConvexShapeBase |  | 28 | 24 |
| `bhkMultiSphereShape` | niobject | 3124 | #BETHESDA# | bhkSphereRepShape |  | VAR | VAR |
| `bhkBvTreeShape` | niobject | 3134 | #BETHESDA# | bhkShape | true | 4 | 4 |
| `bhkMoppBvTreeShape` | niobject | 3153 | #BETHESDA# | bhkBvTreeShape |  | 20 | 20 |
| `bhkShapeCollection` | niobject | 3161 | #BETHESDA# | bhkShape | true | 0 | 0 |
| `bhkListShape` | niobject | 3165 | #BETHESDA# | bhkShapeCollection |  | VAR | VAR |
| `bhkMeshShape` | niobject | 3179 | V10_0_1_0 | bhkShape |  | VAR | VAR |
| `bhkPackedNiTriStripsShape` | niobject | 3193 | #BETHESDA# | bhkShapeCollection |  | VAR | VAR |
| `bhkNiTriStripsShape` | niobject | 3207 | #BETHESDA# | bhkShapeCollection |  | VAR | VAR |
| `hkPackedNiTriStripsData` | niobject | 3958 | #BETHESDA# | bhkShapeCollection |  | VAR | VAR |
| `bhkNiCollisionObject` | niobject | 3403 | - | NiCollisionObject | true | 6 | 6 |
| `bhkCollisionObject` | niobject | 3420 | - | bhkNiCollisionObject |  | 6 | 6 |
| `bhkBlendCollisionObject` | niobject | 3424 | - | bhkCollisionObject |  | 22 | 14 |
| `bhkPCollisionObject` | niobject | 3432 | - | bhkNiCollisionObject |  | 6 | 6 |
| `bhkSPCollisionObject` | niobject | 3436 | - | bhkPCollisionObject |  | 6 | 6 |
| `bhkBlendController` | niobject | 3927 | - | NiTimeController |  | 4 | 4 |
| `bhkConvexListShape` | niobject | 6835 | #FO3# | bhkConvexShapeBase |  | VAR | VAR |
| `bhkLiquidAction` | niobject | 6893 | #FO3_AND_LATER# | bhkAction |  | - | 28 |
| `bhkBreakableConstraint` | niobject | 7027 | #BETHESDA# | bhkConstraint |  | 21 | 21 |
| `bhkOrientHingedBodyAction` | niobject | 7035 | #BETHESDA# | bhkUnaryAction |  | 68 | 68 |
| `bhkPoseArray` | niobject | 7045 | #FO3_AND_LATER# | NiObject |  | - | VAR |
| `bhkRagdollTemplate` | niobject | 7055 | #FO3_AND_LATER# | NiExtraData |  | - | VAR |
| `bhkRagdollTemplateData` | niobject | 7061 | #FO3_AND_LATER# | NiObject |  | - | VAR |
| `bhkCompressedMeshShape` | niobject | 8111 | #SKY_AND_LATER# | bhkShape |  | - | 56 |
| `bhkCompressedMeshShapeData` | niobject | 8139 | #SKY_AND_LATER# | bhkRefObject |  | - | VAR |
| `bhkSystem` | niobject | 8284 | #FO4# #F76# | NiObject | true | - | - |
| `bhkNPCollisionObject` | niobject | 8288 | #FO4# #F76# | NiCollisionObject |  | - | - |
| `bhkPhysicsSystem` | niobject | 8297 | #FO4# #F76# | bhkSystem |  | - | - |
| `bhkRagdollSystem` | niobject | 8302 | #FO4# #F76# | bhkSystem |  | - | - |
| `hkMotionType` | enum | 1109 | #BETHESDA# | - |  | - | - |
| `hkDeactivatorType` | enum | 1123 | #BETHESDA# | - |  | - | - |
| `hkSolverDeactivation` | enum | 1130 | #BETHESDA# | - |  | - | - |
| `hkQualityType` | enum | 1142 | #BETHESDA# | - |  | - | - |
| `hkResponseType` | enum | 1288 | #BETHESDA# | - |  | - | - |
| `hkConstraintType` | enum | 1489 | #BETHESDA# | - |  | - | - |
| `hkMotorType` | enum | 2370 | #BETHESDA# | - |  | - | - |
| `hkMoppCodeBuildType` | enum | 858 | #SKY_AND_LATER# | - |  | - | - |
| `hkWeldingType` | enum | 8123 | - | - |  | - | - |
| `bhkCMSMatType` | enum | 8131 | - | - |  | - | - |
| `bhkCOFlags` | bitflags | 3386 | #BETHESDA# | - |  | - | - |

計 105 件（niobject 64 / struct 29 / enum 10 / bitfield 1 / bitflags 1）。うち **abstract niobject 19 件**（原本の Havok 継承を NiStream 用に束ねた「実在しない」基底: `bhkRefObject`/`bhkSerializable`/`bhkWorldObject`/`bhkPhantom`/`bhkShapePhantom`/`bhkEntity`/`bhkAction`/`bhkUnaryAction`/`bhkBinaryAction`/`bhkConstraint`/`bhkShape`/`bhkConvexShapeBase`/`bhkSphereRepShape`/`bhkConvexShape`/`bhkHeightFieldShape`/`bhkBvTreeShape`/`bhkShapeCollection`/`bhkNiCollisionObject`/`bhkSystem`）。

### 3. 主要定義のフィールド列とサイズ（手順2/3）

`HavokMaterial`（`nif.xml:2293`, サイズ可変）`[確定(アドレス)]`:
`Unknown Int(uint, until 10.0.1.2)` + `Material(OB/Fallout3/SkyrimHavokMaterial, vercond 分岐)` → 10.0.1.0/10.0.1.2 = **8 B**、10.1.0.0 以降 = **4 B**。
`HavokFilter`（`nif.xml:2284`, 既定 size=4）= `Layer(byte, OB/FO/SK 分岐)` + `Flags(CollisionFilterFlags byte)` + `Group(ushort)` = **4 B**。

#### 3.1 `bhkRigidBodyCInfo550_660`（`nif.xml:2808-2842`）— 先頭 6 フィールドと末尾 3 フィールドに `since=10.1.0.0`

| # | フィールド | 型 | B | since |
|---|---|---:|---|---|
| 1 | `Unused 01` | byte[4] | 4 | 10.1.0.0 |
| 2 | `Havok Filter` | HavokFilter | 4 | 10.1.0.0 |
| 3 | `Unused 02` | byte[4] | 4 | 10.1.0.0 |
| 4 | `Collision Response` | hkResponseType | 1 | 10.1.0.0 |
| 5 | `Unused 03` | byte | 1 | 10.1.0.0 |
| 6 | `Process Contact Callback Delay` | ushort | 2 | 10.1.0.0 |
| 7 | `Unused 04` | byte[4] | 4 | — |
| 8 | `Translation` | Vector4 | 16 | — |
| 9 | `Rotation` | hkQuaternion | 16 | — |
| 10 | `Linear Velocity` | Vector4 | 16 | — |
| 11 | `Angular Velocity` | Vector4 | 16 | — |
| 12 | `Inertia Tensor` | hkMatrix3 | 48 | — |
| 13 | `Center` | Vector4 | 16 | — |
| 14 | `Mass` | float | 4 | — |
| 15 | `Linear Damping` | float | 4 | — |
| 16 | `Angular Damping` | float | 4 | — |
| 17 | `Friction` | float | 4 | — |
| 18 | `Restitution` | float | 4 | — |
| 19 | `Max Linear Velocity` | float | 4 | 10.1.0.0 |
| 20 | `Max Angular Velocity` | float | 4 | 10.1.0.0 |
| 21 | `Penetration Depth` | float | 4 | 10.1.0.0 |
| 22 | `Motion System` | hkMotionType | 1 | — |
| 23 | `Deactivator Type` | hkDeactivatorType | 1 | — |
| 24 | `Solver Deactivation` | hkSolverDeactivation | 1 | — |
| 25 | `Quality Type` | hkQualityType | 1 | — |
| 26 | `Unused 05` | byte[12] | 12 | — |

合計 **168 B**（10.1.0.0 未満、先頭 6+末尾 3 = 28 B を除く）/ **196 B**（10.1.0.0 以降）。v750/v765 の実測と一致 `[確定(アドレス)]`。

`bhkRigidBodyCInfo2010`（212 B）/ `bhkRigidBodyCInfo2014`（212 B）は **別レイアウト**（§4 参照）。先頭は 2010 が `Unused01(4)|HavokFilter|Unused02(4)|Unknown Int 1(uint)|Collision Response|...`、2014 が `Unused01(4)|HavokFilter|Unused02(12)|Translation|...`。末尾は 2010 = `Motion System|Deactivator Type|Solver Deactivation|Quality Type|Auto Remove Level(1)|Response Modifier Flags(1)|Num Shape Keys in Contact Point(1)|Force Collided Onto PPU(1：bool)|Unused 04(12)`、2014 = `Solver Deactivation|Unused03(1)|Penetration Depth(4)|Time Factor(4)|Unused04(4)|Collision Response(1)|Unused05(1)|Process Contact Callback Delay 3(2)|Quality Type(1)|Auto Remove Level|Response Modifier Flags|Num Shape Keys in Contact Point|Force Collided Onto PPU|Unused 06(3)`。

#### 3.2 剛体鎖 `bhkWorldObject → bhkEntity → bhkRigidBody`（`nif.xml:2765/2803/2931`）

| 層 | フィールド | 型 | B | 条件 |
|---|---|---|---:|---|
| bhkWorldObject | `Shape` | Ref | 4 | |
| bhkWorldObject | `Unknown Int` | uint | 4 | until 10.0.1.2 |
| bhkWorldObject | `Havok Filter` | HavokFilter | 4 | |
| bhkWorldObject | `World Object Info` | bhkWorldObjectCInfo | 20 | |
| bhkEntity | `Entity Info` | bhkEntityCInfo | 4 | |
| bhkRigidBody | `Rigid Body Info` | 550_660 / 2010 / 2014 | 168/196/212 | vercond 分岐 |
| bhkRigidBody | `Num Constraints` | uint | 4 | |
| bhkRigidBody | `Constraints` | Ref[Num] | 可変 | |
| bhkRigidBody | `Body Flags` | uint / ushort | 4 / 2 | `#BSVER# < 76` / `>= 76` |

`bhkWorldObjectCInfo` = `Unused01(byte[4])`+`BroadPhaseType(byte)`+`Unused02(byte[3])`+`Property(bhkWorldObjCInfoProperty 12)` = **20 B**。`bhkEntityCInfo` = `hkResponseType(byte)`+`byte`+`ushort` = **4 B**。
`bhkRigidBody` ブロック実サイズ `[確定(アドレス)]`: 10.0.1.0 = 32+168+4+4 = **212 B**（v750 実測 212 と一致）。20.0.0.4 = 28+196+4+4 = **236 B**（v750 実測 236 と一致）。

#### 3.3 collision object（`nif.xml:3403-3439`）

`bhkNiCollisionObject` = `Flags(bhkCOFlags ushort)` + `Body(Ref)` = **6 B**。`bhkCollisionObject`/`bhkPCollisionObject`/`bhkSPCollisionObject` は固有フィールド無し（実サイズ 6 B）。`bhkBlendCollisionObject` = 6 + `Heir Gain(4)`+`Vel Gain(4)`+`Unknown Float 1/2(各4, BSVER<9)` = **14 B**（BSVER>=9）/ **22 B**（BSVER<9）。`bhkCOFlags` = ushort bitflags（ACTIVE…DISMEMBERED_LIMB）。

#### 3.4 shape 群（`nif.xml:3024-3219`）

| shape | 固有フィールド合計 | 継承合計@10.0.1.0 / @20.0.0.4 | 主なフィールド |
|---|---:|---|---|
| `bhkSphereShape` | 0 | 12 / 8 | Material(8/4)+Radius(4) |
| `bhkBoxShape` | 24 | 36 / 32 | +Unused01[8]+Dimensions(Vector3)+Unused Float |
| `bhkCapsuleShape` | 40 | 52 / 48 | +Unused01[8]+P1(Vector3)+R1+P2(Vector3)+R2 |
| `bhkCylinderShape` | 56 | 68 / 64 | +Unused01[8]+VertexA/B(Vector4)+Radius+Unused02[12] |
| `bhkConvexVerticesShape` | 12+16Nv+4+16Nn | VAR | VProp(12)+NProp(12)+NumV+Vec4[Nv]+NumN+Vec4[Nn] |
| `bhkMultiSphereShape` | 12+4+16N | VAR | Mat(4)+ShapeProperty(12)+NumSpheres+NiBound[N] |
| `bhkTransformShape` | 4+8+4+8+64 | 88 / 84 | Shape+Material+Radius+Unused01[8]+Matrix44 |
| `bhkConvexTransformShape` | 4+8+4+8+64 | 88 / 84 | 同上 |
| `bhkConvexSweepShape` | 4+8+4+12 | 28 / 24 | Shape+Material+Radius+Unknown(Vector3)、版 10.0.1.0 |
| `bhkListShape` | 4+4N+8/4+12+12+4+4Nf | VAR | NumSub+Ref[N]+Material+2 property+NumFilters+Filter[Nf] |
| `bhkMeshShape` | 8+4+8+16+4+12Np+12+4+4Ns | VAR | 版 10.0.1.0、末尾 strips-data until 10.0.1.0 |
| `bhkMoppBvTreeShape` | 4+12+4+hkpMoppCode | 20 + code | Shape+Unused01[12]+Scale+MOPP |
| `bhkNiTriStripsShape` | 8/4+4+20+4+(16)+4+4Ns+4+4Nf | VAR | Scale since 10.1.0.0 |
| `bhkPlaneShape` | 12+12+4+16+16 | 68 / 64 | Unused01[12]+Normal+Constant+AABB HalfExtents+Center |

`hkpMoppCode`（`nif.xml:3140`）= `Data Size(uint)`+`Offset(Vector4, since 10.1.0.0)`+`Build Type(hkMoppCodeBuildType, vercond #BS_GT_FO3#)`+`Data(byte[Data Size])`。

#### 3.5 constraint 群（`nif.xml:2966-3023` + CInfo 群 2322-2672）

`bhkConstraint` 基底 = `Constraint Info(bhkConstraintCInfo 16)`。`bhkConstraintCInfo` = `Num Entities(uint)`+`Entity A(Ptr)`+`Entity B(Ptr)`+`Priority(ConstraintPriority uint)` = **16 B**。
子 CInfo の実サイズ `[確定(アドレス)]`: `bhkLimitedHingeConstraint` = 16+124 = **140 B**、`bhkPrismaticConstraint` = 16+140 = **156**、`bhkRagdollConstraint` = 16+120 = **136**、`bhkHingeConstraint` = 16+80 = **96**、`bhkStiffSpringConstraint` = 16+36 = **52**、`bhkBallAndSocketConstraint` = 16+32 = **48**、`bhkMalleableConstraint` = `Constraint Info(16)`+`Type(uint)`+nested `Constraint Info(16)`+本体+`Tau(4)+Damping(4)`（10.0.1.0）/`Strength(4)`（20.2.0.7 以降）。
CInfo 内の版差: `bhkRagdollConstraintCInfo`/`bhkLimitedHingeConstraintCInfo` は `#NI_BS_LTE_16#` で先頭 Vector4 の順序が別（Oblivion/Havok550 と FO3+）、`bhkHingeConstraintCInfo`/`bhkPrismaticConstraintCInfo` は `until="20.0.0.5"`/`since="20.2.0.7"` でフィールド順が別、各 CInfo 末尾に `Motor(bhkConstraintMotorCInfo, since 20.2.0.7)`。

#### 3.6 FO3 以降 / Skyrim / FO4 の bhk 定義（Oblivion 版域外）

`bhkConvexListShape`(#FO3#, VAR)、`bhkLiquidAction`(#FO3_AND_LATER# 28)、`bhkPoseArray`/`bhkRagdollTemplate`/`bhkRagdollTemplateData`(#FO3_AND_LATER# VAR)、`bhkBreakableConstraint`(#BETHESDA# 21)、`bhkOrientHingedBodyAction`(#BETHESDA# 68)、`bhkCompressedMeshShape`(#SKY_AND_LATER# 56)/`bhkCompressedMeshShapeData`(VAR)、`bhkSystem`/`bhkNPCollisionObject`/`bhkPhysicsSystem`/`bhkRagdollSystem`(#FO4#/#F76#)。Skyrim 用 struct: `bhkMeshMaterial(8)`/`bhkCMSBigTri(12)`/`bhkQsTransform(32)`/`bhkCMSChunk(VAR)`。これらは Oblivion コーパス（最大 BSVER=11）には現れない（§4）。

### 4. 現行パーサ突合（手順4）

#### 4.1 ブロック走査（`walk.rs`）が扱う型 `[確定(アドレス)]`

`rust/crates/nif-core/src/walk.rs` の `walk_block_body` マッチ（`walk.rs:1906-2152`）が持つ bhk/hk アームは **27 型**:
`bhkCollisionObject` / `bhkSPCollisionObject` / `bhkBlendCollisionObject` / `bhkRigidBody` / `bhkRigidBodyT` / `bhkTransformShape` / `bhkConvexTransformShape` / `bhkConvexSweepShape` / `bhkMultiSphereShape` / `bhkSimpleShapePhantom` / `bhkSphereShape` / `bhkBoxShape` / `bhkCapsuleShape` / `bhkConvexVerticesShape` / `bhkNiTriStripsShape` / `bhkListShape` / `bhkMeshShape` / `bhkMoppBvTreeShape` / `bhkLimitedHingeConstraint` / `bhkHingeConstraint` / `bhkPrismaticConstraint` / `bhkStiffSpringConstraint` / `bhkRagdollConstraint` / `bhkMalleableConstraint` / `bhkPackedNiTriStripsShape` / `hkPackedNiTriStripsData` / `bhkBlendController`。

走査は型名を知らないブロックで `false` を返し、そのファイルの walk が停止する（`walk.rs:2155`）。

#### 4.2 値リーダ（`block.rs`）が読む型 `[確定(アドレス)]`

- collision object: `bhkCollisionObject` / `bhkBlendCollisionObject`（`block.rs:655-697`）。
- rigid body: `bhkRigidBody` / `bhkRigidBodyT`（`block.rs:701-841`）。CInfo は `version >= 0x0A01_0000` で 196、未満で 168（`block.rs:764`）。
- shape: `bhkSphereShape` / `bhkBoxShape` / `bhkCapsuleShape` / `bhkConvexVerticesShape` / `bhkNiTriStripsShape` / `bhkMoppBvTreeShape` / `bhkListShape` / `bhkMeshShape`（`block.rs:846-888`）。上記以外の shape 型は値リーダ無し（`_ => set_error`）。

#### 4.3 コーパスに出る bhk/hk 型（縦断）`[確定(アドレス)]`

8032 NIF（`tools/BSAFileExtractor/extracted`）の型名表を縦断。出現型は **25 型**、いずれも §4.1 の走査アームに含まれる:

| 型 | ファイル数 | 型 | ファイル数 |
|---|---:|---|---:|
| `bhkCollisionObject` | 6401 | `bhkTransformShape` | 14 |
| `bhkNiTriStripsShape` | 4466 | `bhkPrismaticConstraint` | 10 |
| `bhkMoppBvTreeShape` | 4451 | `bhkHingeConstraint` | 5 |
| `bhkRigidBody` | 4045 | `bhkStiffSpringConstraint` | 3 |
| `bhkRigidBodyT` | 2440 | `bhkConvexSweepShape` | 2 |
| `bhkConvexVerticesShape` | 1261 | `bhkMeshShape` | 1 |
| `bhkBoxShape` | 682 | `bhkMultiSphereShape` | 1 |
| `bhkLimitedHingeConstraint` | 280 | `bhkBlendController` | 34 |
| `bhkCapsuleShape` | 209 | `bhkMalleableConstraint` | 21 |
| `bhkListShape` | 180 | `bhkSPCollisionObject` | 44 |
| `bhkConvexTransformShape` | 96 | `bhkBlendCollisionObject` | 34 |
| `bhkRagdollConstraint` | 63 | `bhkSimpleShapePhantom` | 44 |
| `bhkSphereShape` | 46 | | |

- **出現しない** nif.xml 定義（Oblivion 版域で実在しうるがコーパス 0 件）`[確定(アドレス)]`: `bhkPlaneShape` / `bhkCylinderShape` / `bhkAabbPhantom` / `bhkPCollisionObject` / `bhkBallAndSocketConstraint` / `bhkBallSocketConstraintChain` / `bhkBreakableConstraint` / `bhkOrientHingedBodyAction` / `bhkPoseArray` / `bhkRagdollTemplate(Data)` / `bhkPackedNiTriStripsShape` / `hkPackedNiTriStripsData`。FO3+/Skyrim/FO4 型も 0 件。
- 値リーダを持たないが走査だけはする（= コーパスで値解決されない）shape/constraint: `bhkTransformShape` / `bhkConvexTransformShape` / `bhkConvexSweepShape` / `bhkMultiSphereShape` / `bhkSimpleShapePhantom`、および全 constraint。`bhkListShape` の値リーダは sub-shape ref を保持するが、sub が `bhkTransformShape` の場合その中身は解決しない。

版別の bhk 型内訳 `[確定(アドレス)]`（同縦断、型名表ベース）:

| NIF version | bhk を持つファイル | 主な bhk 型（件数） |
|---|---:|---|
| `10.0.1.0` | 4 / 41 | CollisionObject(4) RigidBodyT(4) BoxShape(3) ConvexSweepShape(2) ListShape(2) TransformShape(2) MeshShape(1) MoppBvTreeShape(1) |
| `10.0.1.2` | 2 / 23 | MoppBvTreeShape(2) NiTriStripsShape(2) CollisionObject(2) RigidBodyT(1) RigidBody(1) |
| `10.1.0.101` / `10.1.0.106` | **0** / 90 | **bhk ブロック無し** |
| `10.2.0.0` | 347 / 490 | CollisionObject(347) MoppBvTreeShape(218) NiTriStripsShape(218) RigidBody(210) RigidBodyT(143) BoxShape(74) ConvexVerticesShape(56) CapsuleShape(11) SPCollisionObject/SimpleShapePhantom(5/5) ほか |
| `20.0.0.4` | 6048 / 7282 | §4.3 の全型（BoxShape 605、ConvexVerticesShape 1205、CapsuleShape 198 ほか） |
| `20.0.0.5` | **0** / 100 | **bhk ブロック無し** |

#### 4.4 走査サイズの版差と nif.xml のずれ `[部分確定]`

`walk.rs` はブロック本体の先頭に **per-block prefix 4 B** を置く（`walk.rs:152-157`、version `0x0A00_0100..=0x0A01_006A`、すなわち 10.0.1.x と 10.1.0.x）。`block_body_prefix`（`walk.rs:77-88`）は `bhkCollisionObject`/`bhkBlendCollisionObject`/`bhkSPCollisionObject` で 0、10.0.1.2 以下では `bhkListShape`/`bhkMeshShape` で 0、他は 4。
- 10.0.1.0 の `bhkBoxShape` は walk = prefix4 + `4+4+8+12+4` = **36 B**、nif.xml の算術 = `HavokMaterial(8)+Radius(4)+8+12+4` = **36 B**。一致（§4.3 の box 3 件。`handscythe01` は `dump_rust` で `parse=1`・`shape type=7`（List）を実測）。
- 10.1.0.x では nif.xml の `HavokMaterial` が 4 B になる（`Unknown Int until 10.0.1.2`）ため nif.xml 算術は **32 B** だが、walk は prefix4 + 32 = **36 B**。**両者の差 4 B は per-block prefix を nif.xml が `HavokMaterial` の追加語としてしか表現しないため**と見られる `[推測]`。ただし **10.1.0.x（10.1.0.101/106、計 90 ファイル）には bhk ブロックが 1 件も無く**（§4.3 の版別内訳）、この差はコーパスで顕在化しない `[確定(アドレス)]`。box は `10.0.1.0`（prefix4+32=36、nif.xml 36）と `10.2.0.0`/`20.0.0.4`（`block_prefix=0`、Material 4 → nif.xml 32 = walk 32）にのみ現れ、両版で一致する `[確定(アドレス)]`。
- `hkSubPartData`（`nif.xml:2301`）= `HavokFilter(4)+NumVertices(4)+HavokMaterial(8/4)` → 10.0.1.2 以下 = **16 B**、10.1.0.0 以降 = **12 B**。walk の `bhkPackedNiTriStripsShape` は常に `12*N`（`walk.rs:2142`）なので、10.0.1.2 以下では **4 B 不足**する。ただし `bhkPackedNiTriStripsShape`/`hkPackedNiTriStripsData` はコーパス 0 件のため実害は表面化しない `[確定(アドレス)]`。

#### 4.5 版域の選択（CInfo）

`walk.rs:1927` / `block.rs:764` は `version >= 0x0A01_0000` で 196、未満で 168 の 2 分岐のみ。`bhkRigidBodyCInfo2010`（`#BS_GTE_SKY#` = BSVER>=83）と `2014`（BSVER==130）は **未実装**（v765 の指摘と一致）`[確定(アドレス)]`。コーパス最大 BSVER=11 のため実害なし。

### 5. v750 / v765 との整合 `[確定(アドレス)]`

- v750: 判別子 = NIF ヘッダバージョン、10.0.1.0 は `bhkRigidBodyCInfo550_660` の **168 B** 変種、`bhkWorldObject::Unknown Int until 10.0.1.2`。本表の §3.1/§3.2 と一致。
- v765: CInfo 末尾 16 B = `Motion System|Deactivator Type|Solver Deactivation|Quality Type|Unused 05(12)`、2010/2014 は 212 B の別レイアウト、パーサ分岐は 168/196 の 2 本のみ。本表 §3.1/§4.5 と一致。
- 補足（v750 が開いた問い）: `bhkRigidBody` ブロック全体は 10.0.1.0 = **212 B**（`32 + 168 + 4 + 4`）、20.0.0.4 = **236 B**（`28 + 196 + 4 + 4`）。§3.2 の算術と一致。

## 判定

### 定義数と版域

- `[確定(アドレス)]` `bhk*`/`hk*` 定義は計 **105 件**（niobject 64・struct 29・enum 10・bitfield 1・bitflags 1）。CInfo 3 変種のサイズは `550_660`/`2010`/`2014` = **168・196 / 212 / 212 B**（§3.1、168/196 は v750/v765 のバイト実測、212 は nif.xml 算出）。
- `[確定(アドレス)]` 版域の境界: BSVER **34**（`#NI_BS_LTE_FO3#`）で CInfo が 550_660→2010 に切替、BSVER **83**（`#BS_GTE_SKY#`）で 2010、BSVER **130**（`#BS_FO4#`）で 2014。NIF 版 **10.1.0.0** で 550_660 の 168→196、NIF 版 **10.0.1.2** で `Unknown Int`/`HavokMaterial` 追加語が消える。Oblivion 版域（`10.0.1.0`〜`20.0.0.5`、BSVER<=11）はすべて 550_660（168 または 196）。
- `[部分確定]` `#BETHESDA#` verset は `V10_0_1_0` を含まない。10.0.1.0 の Bethesda NIF（コーパス 41 件）は定義レベルの版域では被覆されず、フィールドの `since`/`until` のみで表現される。

### パーサ対応

- `[確定(アドレス)]` 走査（`walk.rs`）は 27 型を扱い、コーパスに出る 25 型をすべて含む。値リーダ（`block.rs`）は collision object 2・rigid body 2・shape 8 型のみ。
- `[確定(アドレス)]` 未対応（走査・値とも）でコーパス 0 件のため実害なし: `bhkPlaneShape` / `bhkCylinderShape` / `bhkAabbPhantom` / `bhkPCollisionObject` / `bhkBallAndSocketConstraint` / `bhkBallSocketConstraintChain` / `bhkBreakableConstraint` / `bhkOrientHingedBodyAction` / `bhkPoseArray` / `bhkRagdollTemplate(Data)`、および FO3+/Skyrim/FO4 の bhk 型一式。
- `[確定(アドレス)]` `bhkRigidBodyCInfo2010`/`2014` は未実装（BSVER 分岐無し）。BSVER<=11 の本コーパスでは 550_660 のみで足りる。
- `[部分確定]` `hkSubPartData` の 10.0.1.2 以下 16 B 変種は walk 未対応（常に 12 B）。該当型はコーパス 0 件。

## 陰性対照

- **陽性（定義数の裏取り）** `[確定(アドレス)]`: 105 件は `name="bhk|hk"` の全定義を構文抽出した件数（niobject 64 + struct 29 + enum 10 + bitfield 1 + bitflags 1）。1 件でも取りこぼすと §2 表の行数が減る。
- **陽性（CInfo 算術の裏取り）** `[確定(アドレス)]`: `bhkRigidBodyCInfo550_660` のフィールド合計が 168/196、`bhkRigidBody` ブロックが 212（10.0.1.0）/ 236（20.0.0.4）— いずれも v750/v765 のバイト着地実測（`trailer remain 8`）と一致。算術モデルが実測を再現しないなら値がずれる。
- **陰性（ヘッダ走査）** `[確定(アドレス)]`: `#BSSTREAMHEADER#` は nif.xml の **condexpr トークン（バイト無し, v776 grep 0 件）**。通過数はバージョン分岐で決まる。`skip_bs=False`（無視）の走査は 10.0.1.0 の 41 件のみ（7991 未解析）で、正しい走査（8026/8032, v771 scan / 8032/8032 walk, v776）と差が出る＝この差が condexpr 分岐の要否を裏取りする（v776 で独立再現）。版ヒストグラム（41/23/8/82/490/7282/100）は v765 の既測と一致。
- **陰性（コーパス型域）** `[確定(アドレス)]`: 型名表の縦断で `bhkPlaneShape`/`bhkCylinderShape` は 0 件。walk がこれらを実装していないことは本コーパスでは欠落にならない（実装漏れが顕在化しないことの裏取り）。
- **陰性（prefix の裏取り）** `[確定(アドレス)]`: `bhkBoxShape` は bhk を持つ版ごとに nif.xml 算術と walk が一致する — 10.0.1.0 は 36（prefix4+32 / Material 8）、10.2.0.0・20.0.0.4 は 32（`block_prefix=0` / Material 4）。10.1.0.x のみ 4 B ずれ得るが、当該版に bhk は 0 件（§4.3）。差が prefix 由来である推定は、10.0.1.0 で両者が一致することと整合（prefix を除いた nif.xml 算術が 10.0.1.0 で 36 になるのは `HavokMaterial` 8 B のため）。

## 未確認

- `[確定(アドレス)]` 10.1.0.x（10.1.0.101/106、計 90 ファイル）には bhk ブロックが 1 件も無い（§4.3 の版別内訳）。よって §4.4 の box prefix 4 B 差はコーパスで顕在化しない。10.0.1.0 で nif.xml 算術 36 = walk 36、10.2.0.0/20.0.0.4 で 32 = 32 が一致する。box を含む 10.1.0.x 検体の着地実測は**検体が存在しないため不能**（未確認ではなく対象外）。
- `[未確定]` `bhkPackedNiTriStripsShape`/`hkPackedNiTriStripsData`（walk 実装済み）が本コーパス 0 件である理由。版別内訳では `20.0.0.5`（100 件）も bhk 0 件であり、Shivering Isles の packed 形状は本抽出範囲に含まれない。v750 の「SI メッシュに同梱」との抽出範囲依存の整合は未確認。
- `[未確定]` `bhkRigidBodyCInfo2010`/`2014` の 212 B は nif.xml からの算出のみ（BSVER>=83 の検体 0 件、バイト検証不能）。v765 と同一の未確認。
- `[部分確定]` `#BETHESDA#` verset が 10.0.1.0 を含まない件は、nif.xml の定義レベルの版域とコーパス実在（41 件）の矛盾。ゲーム側の扱い（特別扱いか非対応か）は未確認。
- `[未確定]` 値リーダ未実装の shape（`bhkTransformShape` 等）が解決されない場合、ゲーム側でどの程度の衝突精度が失われるか（nif.xml の定義はあるが block.rs は読まない）。

## 来歴

- 解析日: 2026-12-09。lane N 相当（NIF 解析、v771 bhk 全表）。v750/v765 の再走なし。
- nifxml: `niftools/nifxml` @`970a6238`（`/tmp/opencode/nifxml/nif.xml`。`/mnt/d/re/nifxml/nif.xml` と同一。2026-12-09 時点で `/mnt/d` 未接続のため git 管理 clone で照合、md5 `47a04c9699d6003961b1703c32907329`）。
- 参照コード（読むだけ）: `rust/crates/nif-core/src/walk.rs`（`block_body_prefix` 77-88、版差 152-157、`walk_block_body` 1906-2152）、`rust/crates/nif-core/src/block.rs`（`parse_collision_object` 655、`parse_rigid_body_at` 726、`parse_shape_at` 863）、`app/src/main/cpp/assets/nif_parser.cpp`（Rust FFI 委譲 648-702）、`app/src/main/cpp/assets/nif_block_type_map.cpp`（補助マップ 26-54）。
- 検体: `tools/BSAFileExtractor/extracted` の 8032 NIF（ヘッダ縦断）、`.../meshes/clutter/farm/{handscythe01,scythe01}.nif` ほか（`tmp/re/v750_bhk_legacy.md` / `tmp/re/v765_bhk_cinfo_tail.md` の一次資料を参照）。
- 手法: `nif.xml` を構文解析するスクリプトで全定義の版域・フィールド・サイズを算出（`/tmp/opencode/bhk_sizes.json`）。コーパスはヘッダ走査（`BSStreamHeader` 対応、`/tmp/opencode/corpus_scan.py`）で版・BSVER・bhk 型の縦断を取得。成果物（本ファイル）以外はリポジトリに追加していない。commit なし（メインが代行）。
