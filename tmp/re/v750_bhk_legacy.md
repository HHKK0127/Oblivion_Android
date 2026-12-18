id: v750
title: #236 legacy `bhkRigidBody` の on-disk レイアウトと新旧判別子 (v750)
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0x04921000, 0x0007000f, 0x0A000100, 0x80000000, 0xffff
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x29, status: hypothesis, text: "- 文字列直後の u32 `@0x29` = `0x0A000100` (両ファイル)。endian byte なし・user version なし (`nif.xml` は User Version を 10.0.1.8 以降にゲート)。続いて `u32 numObjects @0x2D = 47`、`u16 numBlockTypes @0x31 = 14`、型名表は `NiNode,BSXFlags,bhkBoxShape,bhkConvexSweepShape,bhkTransformShape,bhkListShape,bhkRigidBodyT,bhkCollisionObject,NiTriStrips,NiBinaryExtraData,NiMaterialProperty,NiTexturingProperty,NiSourceTexture,NiTriStripsData`。"}
  - {target: 970a6238, status: hypothesis, text: "source: `niftools/nifxml` commit `970a6238`, `<niftoolsxml version=\"0.10.0.0\">`。`niobject name=\"bhkRigidBody\"` は **1 件のみ** (別バージョン定義は無い)。先頭と分岐:"}
  - {target: 0x04921000, status: hypothesis, text: "| +12 `@1862` | `World Object Info` (20) | Unused01=`0x04921000`, BroadPhase=0, Property=`0/0/0x80000000` |"}
  - {target: 0x6f, status: hypothesis, text: "| +32 `@1882` | `Entity Info` (4) | resp=1, unused=`0x6f`, delay=`0xffff` |"}
  - {target: 00000000, status: hypothesis, text: "- **`bhkCollisionObject` 側フィールドではない** `[確定(命令)]`。`bhkCollisionObject` と親 `bhkNiCollisionObject` に vercond 付きフィールドは無く、実測も Target(4)+Flags(2)+Body(4)=10 B で不変 (block 28 `@2062` = `00000000 0100 1b000000`、Body=27)。"}
  - {target: 0x04921000, status: hypothesis, text: "- `bhkWorldObject` の `Unknown Int` と `World Object Info Unused 01` はバイトがページ毎に変わる (`handscythe01`=0 / `0x04921000`、`scythe01`=0x0007000f) が、意味 (フラグか) は未確定。"}
  - {target: 970a6238, status: hypothesis, text: "- nifxml: `/mnt/d/re/nifxml/nif.xml` (`niftools/nifxml` @`970a6238`, 2023-06-18)。"}
値表: claims.tsv#41482-41488, targets.tsv

# #236 legacy `bhkRigidBody` の on-disk レイアウトと新旧判別子 (v750)

判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。
対象: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` (7898624 B)。
検体: `tools/BSAFileExtractor/extracted/meshes/clutter/farm/handscythe01.nif` / `oar01.nif` (BSA Meshes 由来)。

## 事実

### 1. 検体ヘッダ実測 (手順4)

- `md5sum /mnt/d/re/Oblivion.exe` → `cdd2f0c5eff198d4f26b7b5b54ce4930`。
- `xxd -l 40 handscythe01.nif` → `NetImmerse File Format, Version 10.0.1.0`、`oar01.nif` も同一。
- 文字列直後の u32 `@0x29` = `0x0A000100` (両ファイル)。endian byte なし・user version なし (`nif.xml` は User Version を 10.0.1.8 以降にゲート)。続いて `u32 numObjects @0x2D = 47`、`u16 numBlockTypes @0x31 = 14`、型名表は `NiNode,BSXFlags,bhkBoxShape,bhkConvexSweepShape,bhkTransformShape,bhkListShape,bhkRigidBodyT,bhkCollisionObject,NiTriStrips,NiBinaryExtraData,NiMaterialProperty,NiTexturingProperty,NiSourceTexture,NiTriStripsData`。
- BSVER: `nif.xml` の `<version num="10.0.1.0">` に `bsver` 指定なし → `#BSVER# #EQ# 0`。

### 2. `nif.xml` の `bhkRigidBody` 定義 (手順2)

source: `niftools/nifxml` commit `970a6238`, `<niftoolsxml version="0.10.0.0">`。`niobject name="bhkRigidBody"` は **1 件のみ** (別バージョン定義は無い)。先頭と分岐:

```
<niobject name="bhkRigidBody" inherit="bhkEntity" module="BSHavok" versions="#BETHESDA#">
  <field name="Rigid Body Info" suffix="550_660" type="bhkRigidBodyCInfo550_660" vercond="#NI_BS_LTE_FO3#" />
  <field name="Rigid Body Info" suffix="2010"    type="bhkRigidBodyCInfo2010"    vercond="#BS_GTE_SKY# #AND# (!#BS_FO4#)" />
  <field name="Rigid Body Info" suffix="2014"    type="bhkRigidBodyCInfo2014"    vercond="#BS_FO4#" />
  <field name="Num Constraints" type="uint" />
  <field name="Constraints" type="Ref" template="bhkSerializable" length="Num Constraints" />
  <field name="Body Flags" type="uint"   vercond="#BSVER# #LT# 76" />
  <field name="Body Flags" type="ushort" vercond="#BSVER# #GTE# 76" />
</niobject>
```

`bhkRigidBodyT` は `inherit="bhkRigidBody"` でフィールド追加なし。

`<verexpr>` 原文 (境界):
`#NI_BS_LTE_FO3#` = `(#BSVER# #LTE# 34)` / `#BS_GTE_SKY#` = `(#BSVER# #GTE# 83)` / `#BS_FO4#` = `(#BSVER# #EQ# 130)`。

CInfo 3 種の先頭フィールドとサイズ:

| 型 | 先頭フィールド | サイズ | 選択 vercond |
|---|---|---|---|
| `bhkRigidBodyCInfo550_660` | `Unused 01` byte×4 (`since="10.1.0.0"`) | 196 (>=10.1.0.0) / **168** (<10.1.0.0) | `#NI_BS_LTE_FO3#` |
| `bhkRigidBodyCInfo2010` | `Unused 01` byte×4 | 212 (算出) | `#BS_GTE_SKY# #AND# (!#BS_FO4#)` |
| `bhkRigidBodyCInfo2014` | `Unused 01` byte×4 | 212 (算出) | `#BS_FO4#` |

550_660 は先頭 6 個 (`Unused 01`+`Havok Filter`+`Unused 02`+`Collision Response`+`Unused 03`+`Process Contact Callback Delay` = 16 B) と末尾 3 個 (`Max Linear/Angular Velocity`+`Penetration Depth` = 12 B) に `since="10.1.0.0"` が付く。よって 10.0.1.0 の CInfo は 196 − 28 = **168 B**。

親クラス (`bhkWorldObject` の第 1 フィールドが Shape):

```
bhkWorldObject : bhkSerializable (abstract)
  Shape             Ref
  Unknown Int       uint          until="10.0.1.2"
  Havok Filter      HavokFilter   size="4"   (Layer byte + Flags byte + Group ushort)
  World Object Info bhkWorldObjectCInfo (20)
bhkEntity : bhkWorldObject
  Entity Info       bhkEntityCInfo (4: hkResponseType byte + byte + ushort)
bhkRigidBody : bhkEntity
  (Rigid Body Info 上) + Num Constraints + Constraints + Body Flags
bhkCollisionObject : bhkNiCollisionObject   (固有フィールド無し。継承は Target/Flags/Body)
```

### 3. 実データ decode — `handscythe01` block 27 `bhkRigidBodyT` `@1850` (212 B)

`tmp/nif_oracle/orig_src/nif_parser.cpp` の `walkAllBlocks` / `walkBlockBody` を移植した walker が trailer に**厳密着地** (`trailer at 56505, file 56513, remain 8`)。

| block +offset | 内容 | 値 |
|---|---|---|
| +0 `@1850` | `Shape` Ref | `1a 00 00 00` = **26** → block 26 `bhkListShape` |
| +4 `@1854` | `Unknown Int` (until 10.0.1.2) | `00 00 00 00` |
| +8 `@1858` | `Havok Filter` | layer=4, flags=0, group=0 |
| +12 `@1862` | `World Object Info` (20) | Unused01=`0x04921000`, BroadPhase=0, Property=`0/0/0x80000000` |
| +32 `@1882` | `Entity Info` (4) | resp=1, unused=`0x6f`, delay=`0xffff` |
| +36 `@1886` | `bhkRigidBodyCInfo550_660` **168 B** | 下表 |
| +204 `@2054` | `Num Constraints` uint | 0 |
| +208 `@2058` | `Body Flags` uint (BSVER<76) | 0 |

CInfo (CInfo 相対, `@1886`):

| +off | フィールド | 値 |
|---|---|---|
| 0 | `Unused 04` | 0 |
| 4 | `Translation` | (−0.155, 0.0098, 0.0567, 0) |
| 20 | `Rotation` | (0, 0, 0, 1) |
| 36 | `Linear Velocity` | 0 |
| 52 | `Angular Velocity` | 0 |
| 68 | `Inertia Tensor` (hkMatrix3) | diag(5.9884, 8.0416, 2.0667), m14/m24/m34=0 |
| 116 | `Center` | (0.6994, −0.006, 0.7795, 0.4739) |
| 132 | `Mass` | 2.11 |
| 136 | `Linear Damping` | 0.1 |
| 140 | `Angular Damping` | 0.05 |
| 144 | `Friction` | 0.3 |
| 148 | `Restitution` | 0.3 |
| 152 | 末尾 16 B | `04 02 70 3f de f2 af 3e 13 9f 8a bb 00 00 00 00` |

`oar01` block 9 も同一構成 (start 816, 212 B, Shape=8, tail 16 B は上と完全一致)。

対照: `scythe01.nif` (20.0.0.4) block 22 `@2021` = 236 B = `4 + [4 WObjInfo + 20] + 4 + 196 + 4 + 4`、Shape@0 = **21**、`Unknown Int` は無い。

### 4. 現行リーダの実測 (手順6)

`tmp/nif_oracle/dump_rust` (Rust `nif-ffi` 版) と `dump_orig` (旧 C++ 版) は出力が一致:

- `handscythe01.nif` (10.0.1.0): `collision ... rigid_body_index=27(bhkRigidBodyT)`、`shape type=0` (None)、`rigid_body=none`。
- `oar01.nif` (10.0.1.0): 同上。
- `scythe01.nif` / `hoe01.nif` (20.0.0.4): `shape type=7` (List)、`shape sub_shapes=9`。

## 判定

### 判別子と境界 (手順3)

- **判別子 = NIF ヘッダバージョン** `[確定(命令)]`。`nif.xml` は CInfo 選択を `Rigid Body Info` フィールドの **vercond** で、550_660 内部の差を **`since`/`until`** で行う。両検体の実測 10.0.1.0 は BSVER=0 → `(#BSVER# #LTE# 34)` 成立 → `bhkRigidBodyCInfo550_660`、かつ `since="10.1.0.0"` 不成立で 168 B、`Unknown Int until="10.0.1.2"` 成立で 4 B 加算。
- **`bhkCollisionObject` 側フィールドではない** `[確定(命令)]`。`bhkCollisionObject` と親 `bhkNiCollisionObject` に vercond 付きフィールドは無く、実測も Target(4)+Flags(2)+Body(4)=10 B で不変 (block 28 `@2062` = `00000000 0100 1b000000`、Body=27)。
- **`bhkRigidBody` 先頭の型フィールドでもない** `[確定(命令)]`。先頭は `Shape:Ref` (u32 のブロック索引、実測 26/8/21) で、型タグではない。
- 境界 (数値): BSVER **34 以下** → 550_660 / BSVER **83 以上** (130 を除く) → 2010 / BSVER **130** → 2014。加えて NIF 版 **10.1.0.0** が 550_660 の 196→168 境界、**10.0.1.2** が `Unknown Int` の境界。

### 該当定義 (手順4)

`[確定(命令)]` `handscythe01` / `oar01` は NIF 10.0.1.0 → `bhkRigidBodyCInfo550_660` の **168 B** 変種 (block 全体 212 B)。

### Shape 参照オフセット (手順5)

`[確定(命令)]` `bhkRigidBody` の Shape は基底 `bhkWorldObject` の**第 1 フィールド**なので、block 本体先頭 **+0**。実測 `handscythe01` @1850=26 / `oar01`=8 / `scythe01`(20.0.0.4) @2021=21。
注意: walker はこの先頭 u32 を per-block prefix (`blockBodyPrefix` = 4) として記録するため `locateBlockBody` は本体 **+4** を返す。10.0.1.x では本体 +4 = `Unknown Int` (=0) であり Shape ではない。

### 現行パーサが読めない理由 (手順6、1 行)

`[確定(命令)]` 現行リーダ `parseBhkRigidBodyAt` (`tmp/nif_oracle/orig_src/nif_parser.cpp:3612`、`rust/crates/nif-core/src/block.rs:714`) は 20.0.0.4 固定で `bhkRigidBodyCInfo550_660` を **196 B** 読み、10.0.1.0 の実体 **168 B** より 28 B 多く読むため `Num Constraints` を block 外から読み、body 読取が未完 (`complete=false`) となって shape を解決しない。

## 陰性対照

- **陽性**: 正しい 168 B で walk → `trailer at 56505, file 56513, remain 8` (厳密着地)。
- **陰性 (168 B の裏取り)**: CInfo を 196 B 固定にすると block 27 の実測が 240 B (212+28) になり `ERR at block 27 bhkRigidBodyT pos 2090`、`trailer at 2090 remain 54423` で着地しない → 168 B は着地検証で裏取り `[確定(命令)]`。
- **陰性 (リーダ)**: 20.0.0.4 の `scythe01` は `shape type=7` を返し、リーダは一律には壊れていない。legacy のみ失敗する。

## 未確定

- 168 B CInfo 末尾 16 B の内訳 `[未確定]`。`nif.xml` は `Motion System(1)+Deactivator Type(1)+Solver Deactivation(1)+Quality Type(1)+Unused 05(12)` とするが、実データは先頭 2 B が `04 02` (Motion 4 / Deactivator 2、`floorplane01` は `07 01` で妥当) な一方、3・4 バイト目が `70 3f` で `hkSolverDeactivation`/`hkQualityType` の範囲外。20.0.0.4 の `scythe01` は 3・4 バイト目が `02 04` (Solver 2 / Quality 4) で妥当。後半 14 B の区切りは未確定。
- `bhkRigidBodyCInfo2010` / `2014` のサイズ 212 は `nif.xml` からの**算出** `[部分確定]`。バイト検証なし。
- 10.0.1.0 の剛体付き検体で walk 成功は 3 件のみ (`handscythe01` / `oar01` / `floorplane01`)。同版 41 件のうち他 38 件は未対応ブロック型で walker が停止。剛体 168 B 変種の統計は 3 標本。
- `bhkWorldObject` の `Unknown Int` と `World Object Info Unused 01` はバイトがページ毎に変わる (`handscythe01`=0 / `0x04921000`、`scythe01`=0x0007000f) が、意味 (フラグか) は未確定。

## 来歴

- 解析日: 2026-12-08。
- 対象: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` (7898624 B)。
- nifxml: `/mnt/d/re/nifxml/nif.xml` (`niftools/nifxml` @`970a6238`, 2023-06-18)。
- 検体: `tools/BSAFileExtractor/extracted/meshes/clutter/farm/{handscythe01,oar01}.nif`、対照 `.../farm/{scythe01,hoe01}.nif` (20.0.0.4)、`.../clutter/floorplane01.nif`。
- 参照コード (読むだけ): `tmp/nif_oracle/orig_src/nif_parser.cpp` (`walkBlockBody` 1554-, `parseBhkRigidBodyAt` 3612-, `blockBodyPrefix` 2334-)、`rust/crates/nif-core/src/{block.rs,walk.rs}`、`app/src/main/cpp/assets/nif_{parser,types}.{cpp,h}`。
- 手法: `nif.xml` 定義を移植した scratch walker (`/tmp/opencode/walk.py`) を実行し、trailer 着地で byte を検証。現行判定は `tmp/nif_oracle/dump_rust` / `dump_orig` で再現。成果物 (本ファイル) 以外はリポジトリに追加していない。
