id: v1010
title: NIF skipped 88 型の描画影響分類
claim: Oblivion - Meshes.bsa の NIF ブロック型のうち skipped 88 型（138,902 ブロック / 41,834 ファイル延べ）を描画影響で分類し、影響あり 68 型 / 影響なし 17 型 / 不明 3 型。影響ありは形状・マテリアル・スキン・テクスチャ・アニメのいずれかを運び、現行パーサの walk.rs の skip 腕か未実装デコーダで落ちる。
status: confirmed
kind: 記録
targets: Oblivion - Meshes.bsa
evidence: v1010_nif_skipped_class.tsv
created: 2026-12-19
split: none

# NIF skipped 88 型の描画影響分類

Lane AK（read-only）。入力は `tmp/re/v969_nif_block_census.tsv`（`docs/data/nif_blocks.tsv` と同一）と `rust/crates/nif-core/src/{walk.rs,block.rs,geometry.rs,lib.rs}`、nif.xml（`/mnt/d/re/nifxml/nif.xml`）、実コーパス代表ファイル。書き込みは `tmp/re/v1010_nif_skipped_class.tsv` と本ファイルのみで、パーサ・`known_out_of_corpus.txt`・`app/`・`rust/` は無編集、commit なし。

## 1. 分類結果サマリ

```text
判定        型数  ブロック数  根拠の要旨
影響あり      68      90,307  形状/マテリアル/スキン/テクスチャ/アニメを運び walk skip 等で落ちる
影響なし      17      47,633  メタデータ・Havok 衝突物理・未使用カメラ
不明           3         962  ライト 2 型と bhkBlendController
-----------------------------------------------
合計          88     138,902
```

- 出現数 0 の型: 0 型（skipped 88 型はすべて実コーパスに出現、最小 1 ブロック）。
- 代表ファイル: 88 型すべて `tools/BSAFileExtractor/extracted/meshes/<代表パス>` が存在・非空。87 型はヘッダ型表から型名を確認し、`NiKeyframeController` の `marker_map.nif`（pre-5）は型表なしのため v969 の walk 実測（1 ブロック）を根拠とする。
- 停止条件: 判定不能 3 型（<=30）、同一型で判定 2 通り 0 型、代表ファイル読み込み不能 0 型。いずれも非該当。

## 2. 判定基準

- 影響あり: 形状・マテリアル・スキン・テクスチャ・アニメのいずれかを運ぶ型。現行パーサで落ちる箇所を `walk.rs` の match 腕行、必要に応じて `geometry.rs` / `block.rs` / `lib.rs` で特定した。パーティクルは形状（粒子・エミッタ）とアニメ（モディファイア/コントローラ）を運ぶため影響ありに含めた。
- 影響なし: NiExtraData/家具位置などのメタデータ、Havok 衝突・物理データ、未使用のカメラ。
- 不明: 5 分類の外で描画照明に寄与しうるライト（NiAmbientLight/NiDirectionalLight）、および用途不明の `bhkBlendController`。
- 既存登録の確認: `scripts/data/known_out_of_corpus.txt` を検索。skipped 88 型のうち登録済みは `NiKeyframeController` のみ（pre-5 `marker_map.nif` に 1 ブロック出現）。追加提案は不要で、コメント内の「この meshes コーパスには無い」は v969 実測（pre-5 6 本を walk が読む）と食い違うため注記修正を提案（本タスクでは未編集）。

## 3. 上位 10 型の詳細（出現数順）

### 1. NiBinaryExtraData（31,303 ブロック / 6,341 ファイル）

- 親型 / 子型: `NiExtraData` / `-`
- 代表ファイル: `architecture/anvil/altarcloth01.nif`
- 判定: **影響なし**
- 根拠 / 落ちている箇所: NiExtraData の任意バイナリメタデータ。5 要素（形状/マテリアル/スキン/テクスチャ/アニメ）を運ばず、walk.rs:1262 は Name と ByteArray を計測するだけ。

### 2. NiMaterialProperty（30,874 ブロック / 7,898 ファイル）

- 親型 / 子型: `NiProperty` / `-`
- 代表ファイル: `architecture/anvil/altarcloth01.nif`
- 判定: **影響あり**
- 根拠 / 落ちている箇所: マテリアル（4 色・Glossiness・Alpha）を運ぶ。walk.rs:1305 が本体を skip するのみで、geometry.rs:176 は ref index を記録するだけで色/光沢/アルファを読まない。

### 3. NiNode（25,244 ブロック / 7,922 ファイル）

- 親型 / 子型: `NiAVObject` / `AvoidNode;BSFadeNode;BSLeafAnimNode;BSMasterParticleSystem;BSMultiBoundNode;BSOrderedNode;BSRangeNode;BSTreeNode;BSValueNode;CsNiNode;FxWidget;JPSJigsawNode;NiBSAnimationNode;NiBSParticleNode;NiBillboardNode;NiBone;NiCollisionSwitch;NiRoom;NiRoomGroup;NiSortAdjustNode;NiSwitchNode;NiWall;RootCollisionNode`
- 代表ファイル: `architecture/anvil/altarcloth01.nif`
- 判定: **影響あり**
- 根拠 / 落ちている箇所: 形状階層とトランスフォーム（NiAVObject の Translation/Rotation/Scale と Children）を運ぶ。lib.rs:399-414 は block 0 の inline name だけ読み、walk.rs:1430 が transform/children を skip するのみで Node.child_indices は空のまま。
- 補足: `lib.rs:364-414` の `parse_object_array` は block 0 の inline name だけ書き、`lib.rs:419-425` の `build_node_hierarchy` は parent_index=-1 の全ノードを root にする。NiNode の children 参照から parent_index/child_indices を埋める処理はなく、親ノードの transform も子の `Geometry.transform` に合成されない。

### 4. NiStringExtraData（14,361 ブロック / 6,852 ファイル）

- 親型 / 子型: `NiExtraData` / `-`
- 代表ファイル: `architecture/anvil/altarcloth01.nif`
- 判定: **影響なし**
- 根拠 / 落ちている箇所: NiExtraData の文字列メタデータ。5 要素を運ばず、walk.rs:1258 は Name と String Data を計測するだけ。

### 5. NiTransformInterpolator（6,907 ブロック / 464 ファイル）

- 親型 / 子型: `NiKeyBasedInterpolator` / `BSRotAccumTransfInterpolator`
- 代表ファイル: `architecture/anvil/anvildoormcanim01.nif`
- 判定: **影響あり**
- 根拠 / 落ちている箇所: アニメ（Translation/Rotation/Scale の補間値と Data 参照）。walk.rs:1615 が 32B+Data ref を skip するのみで block.rs にデコーダがない。
- 補足: 現行のアニメ読み手は `block.rs:1370` の `parse_controller_manager`、`block.rs:1477` の `parse_controller_sequence_at`、`block.rs:1602/1615/1623` の keyframe/float/pos data まで。`parse_controller_sequence_at` は controlled block の ref index を読むが、`NiTransformInterpolator` の値や `NiKeyframeData` への解決をこの型のデコーダ経由で行わない。

### 6. NiVertexColorProperty（4,968 ブロック / 4,881 ファイル）

- 親型 / 子型: `NiProperty` / `-`
- 代表ファイル: `architecture/anvil/altarcloth01.nif`
- 判定: **影響あり**
- 根拠 / 落ちている箇所: マテリアル（Vertex Color Flags/Mode）を運ぶ。walk.rs:1316 が Flags/Mode を skip するのみで、geometry.rs に読み手がない。
- 補足: `geometry.rs:149` の `decode_shape` は property ref のうち `NiMaterialProperty` と `NiTexturingProperty` の index だけ記録し、`NiVertexColorProperty` の ref は捨てる。

### 7. NiBoolInterpolator（2,655 ブロック / 144 ファイル）

- 親型 / 子型: `NiKeyBasedInterpolator` / `NiBoolTimelineInterpolator`
- 代表ファイル: `architecture/anvil/lorgrenskeleton01.nif`
- 判定: **影響あり**
- 根拠 / 落ちている箇所: アニメ（bool 補間値と Data 参照）。walk.rs:1625 が Value/Data を skip するのみで block.rs にデコーダがない。
- 補足: `NiBoolData`（986 ブロック）も walk.rs:1665 の skip のみで、`block.rs` に bool key group のデコーダがない。interpolator 側の Value/Data 参照と対で落ちている。

### 8. NiTransformController（2,645 ブロック / 164 ファイル）

- 親型 / 子型: `NiKeyframeController` / `-`
- 代表ファイル: `architecture/arena/arenaspectatorf01.nif`
- 判定: **影響あり**
- 根拠 / 落ちている箇所: アニメ（KeyframeController の Interpolator 参照）。walk.rs:1513 が Interpolator ref を skip するのみで block.rs にデコーダがない。
- 補足: `walk.rs:1513` の腕は `NiAlphaController` / `NiVisController` と共通で、`skip_ni_interp_controller` + Interpolator ref のみ。`block.rs` に controller 型別のデコーダはない。

### 9. NiFloatInterpolator（2,284 ブロック / 222 ファイル）

- 親型 / 子型: `NiKeyBasedInterpolator` / `-`
- 代表ファイル: `architecture/anvil/lorgrenskeleton01.nif`
- 判定: **影響あり**
- 根拠 / 落ちている箇所: アニメ（float 補間値と Data 参照）。walk.rs:1622 が Value/Data を skip するのみで block.rs にデコーダがない。
- 補足: `NiFloatData` は parsed（block.rs の `parse_float_data`）だが、`NiFloatInterpolator` の Value/Data は読まれず、controller からの補間値参照も解決されない。

### 10. NiAlphaProperty（1,315 ブロック / 1,184 ファイル）

- 親型 / 子型: `NiProperty` / `-`
- 代表ファイル: `architecture/anvil/anvilaltar01.nif`
- 判定: **影響あり**
- 根拠 / 落ちている箇所: マテリアル（Alpha Flags/Threshold）を運ぶ。walk.rs:1312 が Flags/Threshold を skip するのみで、geometry.rs に読み手がない。
- 補足: `geometry.rs:149` の `decode_shape` は property ref のうち material/texturing の index だけ記録し、AlphaProperty の ref も読まない（`geometry.material_property_index` / `texturing_property_index` 以外の field がない）。

## 4. コード側の落ち方（共通）

- `walk.rs:1255` の `walk_block_body` は 88 型すべてに腕があり、ブロックのバイト数を測って cursor を進めるだけでフィールドを捨てる。型別デコーダは `geometry.rs`（NiTriShape/NiTriStrips と NiTriShapeData/NiTriStripsData、NiTexturingProperty/NiSourceTexture）、`block.rs`（skin、collision の一部 shape、controller manager/sequence、string palette、keyframe/float/pos data）、`lib.rs`（block 0 の inline name と BSXFlags 収集）に限られる。
- 影響あり 68 型のうち、walk.rs の腕はあるが `block.rs` / `geometry.rs` / `lib.rs` に対応する読み手がないものが全件。マテリアル/プロパティ系は `geometry.rs:149-181` が ref index を記録するだけ（色・フラグ・アルファ値は未読）、シーン階層は `lib.rs:399-414` が block 0 の名前だけ、アニメ/パーティクルは `walk.rs` の skip のみ。

## 5. 全 88 型の基礎表（子型・代表ファイル付き）

```text
型	出現数	親型	判定	子型	代表ファイル
NiBinaryExtraData	31303	NiExtraData	影響なし	-	architecture/anvil/altarcloth01.nif
NiMaterialProperty	30874	NiProperty	影響あり	-	architecture/anvil/altarcloth01.nif
NiNode	25244	NiAVObject	影響あり	AvoidNode;BSFadeNode;BSLeafAnimNode;BSMasterParticleSystem;BSMultiBoundNode;BSOrderedNode;BSRangeNode;BSTreeNode;BSValueNode;CsNiNode;FxWidget;JPSJigsawNode;NiBSAnimationNode;NiBSParticleNode;NiBillboardNode;NiBone;NiCollisionSwitch;NiRoom;NiRoomGroup;NiSortAdjustNode;NiSwitchNode;NiWall;RootCollisionNode	architecture/anvil/altarcloth01.nif
NiStringExtraData	14361	NiExtraData	影響なし	-	architecture/anvil/altarcloth01.nif
NiTransformInterpolator	6907	NiKeyBasedInterpolator	影響あり	BSRotAccumTransfInterpolator	architecture/anvil/anvildoormcanim01.nif
NiVertexColorProperty	4968	NiProperty	影響あり	-	architecture/anvil/altarcloth01.nif
NiBoolInterpolator	2655	NiKeyBasedInterpolator	影響あり	NiBoolTimelineInterpolator	architecture/anvil/lorgrenskeleton01.nif
NiTransformController	2645	NiKeyframeController	影響あり	-	architecture/arena/arenaspectatorf01.nif
NiFloatInterpolator	2284	NiKeyBasedInterpolator	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiAlphaProperty	1315	NiProperty	影響あり	-	architecture/anvil/anvilaltar01.nif
NiBoolData	986	NiObject	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
bhkBlendController	850	NiTimeController	不明	-	characters/_male/skeleton.nif
NiBlendBoolInterpolator	726	NiBlendInterpolator	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiStencilProperty	699	NiProperty	影響あり	-	architecture/anvil/altarcloth01.nif
NiBlendFloatInterpolator	684	NiBlendInterpolator	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
bhkLimitedHingeConstraint	592	bhkConstraint	影響なし	-	architecture/arena/chaindollarena01.nif
bhkRagdollConstraint	572	bhkConstraint	影響なし	-	architecture/arena/arenacolumn01.nif
NiPSysAgeDeathModifier	547	NiPSysModifier	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiPSysBoundUpdateModifier	547	NiPSysModifier	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiPSysEmitterCtlr	547	NiPSysModifierCtlr	影響あり	BSPSysMultiTargetEmitterCtlr	architecture/anvil/lorgrenskeleton01.nif
NiPSysPositionModifier	547	NiPSysModifier	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiPSysSpawnModifier	547	NiPSysModifier	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiPSysUpdateCtlr	547	NiTimeController	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiPSysData	543	NiParticlesData	影響あり	BSStripPSysData;NiMeshPSysData	architecture/anvil/lorgrenskeleton01.nif
NiParticleSystem	543	NiParticles	影響あり	BSStripParticleSystem;NiMeshParticleSystem	architecture/anvil/lorgrenskeleton01.nif
NiPSysGrowFadeModifier	449	NiPSysModifier	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiDefaultAVObjectPalette	423	NiAVObjectPalette	影響あり	-	architecture/anvil/anvildoormcanim01.nif
NiColorData	421	NiObject	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiPSysColorModifier	421	NiPSysModifier	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiMultiTargetTransformController	413	NiInterpController	影響あり	-	architecture/anvil/anvildoormcanim01.nif
NiVisController	361	NiBoolInterpController	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
bhkConvexTransformShape	338	bhkConvexShapeBase	影響なし	-	architecture/castle/skingrad/skcastleroof02upper.nif
NiPSysGravityModifier	299	NiPSysModifier	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiPSysBoxEmitter	277	NiPSysVolumeEmitter	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiPoint3Interpolator	231	NiKeyBasedInterpolator	影響あり	-	architecture/anvil/benirusdoor01.nif
NiBillboardNode	213	NiNode	影響あり	-	dungeons/ayleidruins/exterior/arwellgrate01.nif
NiBoolTimelineInterpolator	187	NiBoolInterpolator	影響あり	-	creatures/ghost/skeleton.nif
NiPSysRotationModifier	181	NiPSysModifier	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
NiMaterialColorController	177	NiPoint3InterpController	影響あり	-	architecture/anvil/benirusdoor01.nif
NiZBufferProperty	177	NiProperty	影響あり	-	architecture/anvil/lorgrenskeleton01.nif
bhkMalleableConstraint	163	bhkConstraint	影響なし	-	architecture/ships/shipflag01.nif
NiSpecularProperty	159	NiProperty	影響あり	-	architecture/anvil/anvilbasementdoorframe01.nif
NiPSysModifierActiveCtlr	128	NiPSysModifierBoolCtlr	影響あり	-	creatures/ghost/skeleton.nif
NiBlendTransformInterpolator	124	NiBlendInterpolator	影響あり	-	architecture/castleinterior/narrowsections/castleintnarrowsecretdoor02.nif
NiBlendPoint3Interpolator	123	NiBlendInterpolator	影響あり	-	architecture/anvil/benirusdoor01.nif
NiPSysDragModifier	116	NiPSysModifier	影響あり	-	effects/bloodspray.nif
NiPSysSphereEmitter	105	NiPSysVolumeEmitter	影響あり	NiPSysTrailEmitter	clutter/davaerminorb.nif
NiGeomMorpherController	96	NiInterpController	影響あり	-	architecture/ships/mainmast02.nif
NiMorphData	96	NiObject	影響あり	-	architecture/ships/mainmast02.nif
NiDirectionalLight	95	NiLight	不明	-	architecture/daedricstatues/daedricshrinehircine01.nif
NiTextureTransformController	95	NiFloatInterpController	影響あり	-	dungeons/fortruins/dungeon/sancretor/rfhubwaterfall.nif
NiPSysMeshEmitter	84	NiPSysEmitter	影響あり	-	creatures/ghost/skeleton.nif
NiPathInterpolator	82	NiKeyBasedInterpolator	影響あり	-	landscape/miscbutterfly01.nif
NiPSysCylinderEmitter	80	NiPSysVolumeEmitter	影響あり	-	architecture/bruma/brumabraiser01.nif
BSFurnitureMarker	75	NiExtraData	影響なし	BSFurnitureMarkerNode	architecture/anvil/anviltreebenchseat01.nif
BSKeyframeController	61	NiKeyframeController	影響あり	-	creatures/minotaur/minotaurold.nif
NiFlipController	54	NiFloatInterpController	影響あり	-	creatures/endgame/battle.nif
bhkSPCollisionObject	54	bhkPCollisionObject	影響なし	-	architecture/bruma/brumabraiser01.nif
bhkSimpleShapePhantom	54	bhkShapePhantom	影響なし	-	architecture/bruma/brumabraiser01.nif
NiPSysEmitterSpeedCtlr	48	NiPSysModifierFloatCtlr	影響あり	-	creatures/ghost/skeleton.nif
NiPSysPlanarCollider	44	NiPSysCollider	影響あり	-	creatures/endgame/battle.nif
BSBound	43	NiExtraData	影響なし	-	characters/_1stperson/skeleton.nif
NiPSysColliderManager	41	NiPSysModifier	影響あり	-	creatures/endgame/battle.nif
NiBSBoneLODController	36	NiBoneLODController	影響あり	-	characters/_1stperson/skeleton.nif
NiPSysEmitterInitialRadiusCtlr	31	NiPSysModifierFloatCtlr	影響あり	-	creatures/ghost/skeleton.nif
NiAlphaController	27	NiFloatInterpController	影響あり	-	creatures/endgame/battle.nif
NiPSysGravityStrengthCtlr	26	NiPSysModifierFloatCtlr	影響あり	-	magiceffects/binditem.nif
bhkStiffSpringConstraint	20	bhkConstraint	影響なし	-	creatures/willothewisp/skeleton.nif
NiAmbientLight	17	NiLight	不明	-	architecture/daedricstatues/daedricshrinesanguine01.nif
NiPSysEmitterLifeSpanCtlr	16	NiPSysModifierFloatCtlr	影響あり	-	creatures/willothewisp/skeleton.nif
NiBooleanExtraData	15	NiExtraData	影響なし	-	characters/imperial/female/hair01.nif
NiIntegerExtraData	15	NiExtraData	影響なし	BSXFlags	characters/imperial/female/hair01.nif
BSParentVelocityModifier	11	NiPSysModifier	影響あり	-	creatures/ghost/skeleton.nif
NiFogProperty	11	NiProperty	影響あり	-	architecture/kvatch/kvanimations/beamshift01.nif
bhkConvexSweepShape	10	bhkConvexShapeBase	影響なし	-	clutter/farm/handscythe01.nif
bhkPrismaticConstraint	10	bhkConstraint	影響なし	-	weapons/daedric/arrow.nif
NiWireframeProperty	8	NiProperty	影響あり	-	furnituremarker01.nif
bhkHingeConstraint	6	bhkConstraint	影響なし	-	architecture/ships/shipflag01.nif
NiMeshPSysData	4	NiPSysData	影響あり	-	sky/rainheavy.nif
NiMeshParticleSystem	4	NiParticleSystem	影響あり	-	sky/rainheavy.nif
NiPSysMeshUpdateModifier	4	NiPSysModifier	影響あり	BSPSysHavokUpdateModifier	sky/rainheavy.nif
NiCamera	2	NiAVObject	影響なし	-	magiceffects/illusion.nif
NiPSysEmitterDeclinationCtlr	2	NiPSysModifierFloatCtlr	影響あり	-	creatures/wraith/skeleton.nif
NiPSysResetOnLoopCtlr	2	NiTimeController	影響あり	-	architecture/leyawiin/blackwoodpump01.nif
BSPSysArrayEmitter	1	NiPSysVolumeEmitter	影響あり	-	magiceffects/fireball.nif
NiDitherProperty	1	NiProperty	影響あり	-	sky/snow.nif
NiKeyframeController	1	NiSingleInterpController	影響あり	BSKeyframeController;NiTransformController	marker_map.nif
NiPSysBombModifier	1	NiPSysModifier	影響あり	-	magiceffects/conjuration.nif
```

## 6. known_out_of_corpus.txt への提案（未適用）

- 新規追加: 不要（skipped 88 型はすべて実コーパスに出現し、walk_block_body の腕は掃過 120 型すべてを覆う）。
- 既存 `NiKeyframeController`（1 行）: pre-5 6 本の `marker_map.nif` に 1 ブロック出現するため、コメント「この meshes コーパスには無い」を「8,026 本の版付きコーパスには 0 件だが pre-5 6 本に 1 件（marker_map.nif）」へ直す提案。エントリ自体は walker 実装済み・corpus 外扱いの既存規則を維持。本ファイルでは `scripts/data/known_out_of_corpus.txt` を編集していない。

## 7. 未確認

- ライト 2 型（NiAmbientLight/NiDirectionalLight）は 5 分類外のため「不明」に置いた。Oblivion 実機で NIF ライトが描画照明に寄与するかは未確認。
- `bhkBlendController` の Keys が全 850 ブロックで 0 かは nif.xml の記載のみで、実ブロックの値走査は未実施。
- パーティクル型 27 型は形状/アニメデータの意味分類であり、現行アプリがパーティクルを描画しないことの実機確認は別件。欠落時の見た目差も未計測。
- 上位 10 型の一部（NiNode/NiTransformInterpolator など）の実データ欠落の画素影響は未測定。
