id: v969
title: AK NIF ブロック型棚卸し（Oblivion - Meshes.bsa 全 NIF）
claim: Oblivion - Meshes.bsa 全 8,032 NIF（pre-5 6 本含む）のブロック型は 120 型・329,933 ブロックで、walker は 120 型すべて処理可（parsed 32 / skipped 88 / unhandled 0 / unknown 0）。
status: confirmed
kind: 記録
targets: Oblivion - Meshes.bsa
evidence: v969_nif_block_census.tsv
created: 2026-12-18
split: none

# AK NIF ブロック型棚卸し（Oblivion - Meshes.bsa 全 NIF）

Lane AK（read-only）。目的は corpus の NIF に現れる全ブロック型を列挙し、パーサ実装状況と対応づけて描画欠落を可視化すること。既存ファイル・`app/`・`rust/`・`scripts/` は不編集、端末/adb 不使用、commit なし。新規出力は `tmp/re/v969_nif_block_census.tsv` と本ファイルのみ。

## 1. 入力と走査範囲

- corpus: `tools/BSAFileExtractor/extracted/meshes`（`Oblivion - Meshes.bsa` の既存展開。`.nif` 8,032 本。v941 / v776 の 8,032 本と一致）
- 実装参照: `rust/crates/nif-core/src/{walk.rs,block.rs,geometry.rs,lib.rs,header.rs}`、`scripts/nif_coverage.py`、`scripts/data/known_out_of_corpus.txt`
- nif.xml: `/mnt/d/re/nifxml/nif.xml`（md5 `47a04c9699d6003961b1703c32907329`、`niftoolsxml version="0.10.0.0"`。v771 / v782 と同一）
- 主走査: `/tmp/opencode/v969_probe`（`nif-core` に path 依存した一時 probe、リポジトリ外）。全 8,032 本を `NifParser::parse_from_data` → `block_count()` / `block_type_name(i)` で数えた。
  - 出力: `files=8032 walked_files=8032 total_blocks=329933 distinct_types=120 parse_err={} walk_err={}`
  - 6 本の pre-5.0.0.1（型テーブル無し）は walker が各ブロック先頭の inline 型名を読むため、型数 120 にはその 6 本の型も含む。
- 独立照合: `/tmp/opencode/v969_header_scan.py`（Python のヘッダ直読み。型テーブルを持つ 8,026 本のみ）。
  - 出力: `files 8032 notype 6 totalblocks 329889 types 119 errs {}`
  - 型テーブル 119 型・329,889 ブロック。差は pre-5 6 本の 44 ブロック（後述の陰性対照）。

## 2. 分類基準（機械的判定）

判定はパーサ実装の有無だけで決めた。主観は入れない。

- `parsed`: `nif-core` にその型を名指しした本体リーダがあり、`locate` / `seek_to_block_of_type` / 専用 match でブロック本体のフィールドをデコードするもの。または walker が型固有の値を収集して公開しているもの。
  - `geometry.rs`: `NiTriShape` / `NiTriStrips`（`Decoder::run` → `parse_geometry_node` → `decode_shape`）、`NiTriShapeData` / `NiTriStripsData`（`read_geometry_data`、`decode_tri_strips_data`）、`NiTexturingProperty`（`resolve_texture_path`）、`NiSourceTexture`（`read_source_texture_path`）
  - `block.rs`: `NiSkinInstance`（`parse_skin_instance`）、`NiSkinData`（`parse_skin_data`）、`NiSkinPartition`（`parse_skin_partition`）、`bhkCollisionObject` / `bhkBlendCollisionObject`（`parse_collision_object`）、`bhkRigidBody` / `bhkRigidBodyT`（`parse_rigid_body`）、`bhkSphereShape` / `bhkBoxShape` / `bhkCapsuleShape` / `bhkConvexVerticesShape` / `bhkNiTriStripsShape` / `bhkMoppBvTreeShape` / `bhkListShape` / `bhkMeshShape` / `bhkTransformShape` / `bhkMultiSphereShape`（`parse_shape` / `parse_shape_at` → `read_*_shape`）、`NiControllerManager`（`parse_controller_manager`）、`NiControllerSequence`（`parse_controller_sequence`）、`NiStringPalette`（`parse_string_palette_at`）、`NiKeyframeData` / `NiTransformData`（`parse_keyframe_data`）、`NiFloatData`（`parse_float_data`）、`NiPosData`（`parse_pos_data`）、`NiTextKeyExtraData`（`parse_controller_sequence_at` → `parse_text_keys`）
  - `walk.rs` + `lib.rs` / `nif-ffi`: `BSXFlags`（`walk_block_body` が u32 値を `bsx_flags` に収集、`NifParser::bsx_flags()` と FFI が公開）
  - 注: `bhkCylinderShape` は `block.rs::read_cylinder_shape` があるが base corpus に 0 件（合成テスト専用、`known_out_of_corpus.txt` 登録）なので本表に現れない。
- `skipped`: `walk_block_body` の match 腕があり本体を計測・スキップできるが、型別の本体デコーダは無いもの（walk は成功するがフィールドは捨てる）。
  - `NiNode` / `NiBillboardNode` / `NiBSBoneLODController` は `lib.rs::parse_object_array` が block 0 の inline name だけ読むが、本体デコーダ（transform / children / LOD 等）ではないため `skipped` 扱いとし `note` に明記。
  - `NiMaterialProperty` は `geometry.rs` が property ref index を記録するだけ（色・光沢・アルファは読まない）ため `skipped`。
- `unhandled`: `walk_block_body` に腕が無く walk が失敗する型。全 120 型が `walk_block_body` の match 腕に存在することを確認（`nif_coverage.scan_impl` の 136 型 ⊇ corpus 120 型）。0 型。
- `unknown`: 型名が空、または `NiUnknown`（nif.xml に定義なし）。0 型。
- `parent_types` / `child_types`: nif.xml の `<niobject inherit="...">` の直接親（各型 1 種類）と、直接派生型（nif.xml 全型、`;` 区切り）。corpus 外の派生型も含む。親型が 3 種類以上の型は 0 件。
- `known_out_of_corpus`: `scripts/data/known_out_of_corpus.txt` に載っている型なら `yes`。corpus 120 型では `NiKeyframeController` のみ `yes`。

## 3. 全型集計（120 型・329,933 ブロック）

```text
classification  types   blocks   files(型別合計)  block%
parsed             32   191031             67139   57.90
skipped            88   138902             41834   42.10
unhandled           0        0                 0    0.00
unknown             0        0                 0    0.00
--------------------------------------------------------
total             120   329933            108973  100.00
```

- `files(型別合計)` は型ごとの出現ファイル数の総和（1 ファイルが複数型を持つため重複あり）。ユニークな corpus ファイル数は 8,032 本。
- 全型の一覧（blocks 降順でない型名昇順、9 列）は `tmp/re/v969_nif_block_census.tsv`。

### parsed 32 型（全件）

```text
type                          blocks   files
NiTriStripsData                40553    7055
NiTriStrips                    33778    7011
NiSourceTexture                31276    7853
NiTexturingProperty            30121    7853
bhkCollisionObject              7929    6401
BSXFlags                        6638    6638
bhkRigidBody                    5789    4045
bhkNiTriStripsShape             4521    4466
bhkMoppBvTreeShape              4504    4451
NiTransformData                 4412     321
bhkRigidBodyT                   2941    2440
NiTriShape                      2138     995
NiTriShapeData                  2136     995
bhkConvexVerticesShape          2091    1261
NiSkinData                      1596     731
NiSkinInstance                  1596     731
NiSkinPartition                 1596     731
bhkBoxShape                     1455     682
bhkCapsuleShape                 1167     209
NiFloatData                      965     148
NiTextKeyExtraData               822     453
bhkBlendCollisionObject          801      34
NiControllerSequence             792     423
NiControllerManager              423     423
NiStringPalette                  410     410
NiPosData                        255     135
bhkListShape                     185     180
NiKeyframeData                    62       2
bhkSphereShape                    46      46
bhkTransformShape                 31      14
bhkMeshShape                       1       1
bhkMultiSphereShape                1       1
```

### skipped 上位 20 型（全 88 型は TSV 参照）

```text
type                          blocks   files  representative_path
NiBinaryExtraData              31303    6341  architecture/anvil/altarcloth01.nif
NiMaterialProperty             30874    7898  architecture/anvil/altarcloth01.nif
NiNode                         25244    7922  architecture/anvil/altarcloth01.nif
NiStringExtraData              14361    6852  architecture/anvil/altarcloth01.nif
NiTransformInterpolator         6907     464  architecture/anvil/anvildoormcanim01.nif
NiVertexColorProperty           4968    4881  architecture/anvil/altarcloth01.nif
NiBoolInterpolator              2655     144  architecture/anvil/lorgrenskeleton01.nif
NiTransformController           2645     164  architecture/arena/arenaspectatorf01.nif
NiFloatInterpolator             2284     222  architecture/anvil/lorgrenskeleton01.nif
NiAlphaProperty                 1315    1184  architecture/anvil/anvilaltar01.nif
NiBoolData                       986     141  architecture/anvil/lorgrenskeleton01.nif
bhkBlendController               850      34  characters/_male/skeleton.nif
NiBlendBoolInterpolator          726      82  architecture/anvil/lorgrenskeleton01.nif
NiStencilProperty                699     695  architecture/anvil/altarcloth01.nif
NiBlendFloatInterpolator         684      96  architecture/anvil/lorgrenskeleton01.nif
bhkLimitedHingeConstraint        592     280  architecture/arena/chaindollarena01.nif
bhkRagdollConstraint             572      63  architecture/arena/arenacolumn01.nif
NiPSysAgeDeathModifier           547     141  architecture/anvil/lorgrenskeleton01.nif
NiPSysBoundUpdateModifier        547     141  architecture/anvil/lorgrenskeleton01.nif
NiPSysEmitterCtlr                547     141  architecture/anvil/lorgrenskeleton01.nif
```

描画欠落の観点（推定を含む・実装からの帰結）: `skipped` には描画設定・シーン階層・アニメーション・パーティクル・ライト/カメラ・衝突制約が含まれる。特に `NiMaterialProperty`（色/光沢/アルファ）、`NiAlphaProperty`（ブレンド/アルファテスト）、`NiVertexColorProperty`（頂点色モード）、`NiStencilProperty`、`NiSpecularProperty`、`NiFogProperty`、`NiZBufferProperty`、`NiWireframeProperty`、`NiDitherProperty`、`NiNode`（transform/children）、`NiParticleSystem` / `NiPSys*`、`NiAmbientLight` / `NiDirectionalLight`、`NiCamera`、`bhk*Constraint` は本体フィールドが未デコード。`NiTexturingProperty` / `NiSourceTexture` は diffuse パス解決のみで、他スロットや詳細 TexDesc は未使用（推定: 描画側で使うには追加デコードが必要）。

## 4. unhandled / unknown の詳細

該当なし（0 型）。全 120 型が `walk_block_body` の腕に存在し、walk 失敗は 0 本（8,032/8,032 成功）。

```text
classification  types  representative_path  expected_render_contribution
unhandled           0  -                    -
unknown             0  -                    -
```

## 5. nif_coverage.py の stray 判定との突合

`python3 scripts/nif_coverage.py --corpus tools/BSAFileExtractor/extracted/meshes --top 30` の結果（header 119 型基準）:

```text
corpus_types    : 119 distinct
corpus_versions : 10 distinct
impl_covered    : 119 (100.0%)
missing         : 0
除外（known_out_of_corpus.txt・実装にあるがコーパス外）: 17
stray           : 0（出力に stray 節なし。scan_impl 136 - corpus 119 = 17 = known 17 で全一致）
```

`scan_impl` は 136 型。header corpus 119 型との差 17 型は `known_out_of_corpus.txt` の 17 行と完全一致し、stray は 0。型ごとの確認:

```text
type                              in_impl  header119  full120(blocks/files)  disposition
NiBSplineBasisData                yes      no         0/0                     excluded(known)
NiBSplineCompFloatInterpolator    yes      no         0/0                     excluded(known)
NiBSplineCompPoint3Interpolator   yes      no         0/0                     excluded(known)
NiBSplineCompTransformInterpolator yes     no         0/0                     excluded(known)
NiBSplineData                     yes      no         0/0                     excluded(known)
NiBSplineFloatInterpolator        yes      no         0/0                     excluded(known)
NiBSplineInterpolator             yes      no         0/0                     excluded(known)
NiBSplinePoint3Interpolator       yes      no         0/0                     excluded(known)
NiBSplineTransformInterpolator    yes      no         0/0                     excluded(known)
NiBlendColorInterpolator          yes      no         0/0                     excluded(known)
NiBlendQuaternionInterpolator     yes      no         0/0                     excluded(known)
NiKeyframeController              yes      no         1/1 (marker_map.nif)   excluded(known) だが実コーパスに出現
NiPointLight                      yes      no         0/0                     excluded(known)
NiSpotLight                       yes      no         0/0                     excluded(known)
bhkCylinderShape                  yes      no         0/0                     excluded(known)
bhkPackedNiTriStripsShape         yes      no         0/0                     excluded(known)
hkPackedNiTriStripsData           yes      no         0/0                     excluded(known)
```

- 16 型は全 8,032 本でも 0 件。`NiKeyframeController` だけは pre-5 の `marker_map.nif` に 1 ブロック（1 ファイル）実在する（walker 実装済み）。
- 既存 `known_out_of_corpus.txt` のコメント「NiKeyframeController はこの meshes コーパスには無い」は、header 型テーブル走査（8,026 本・119 型）限定の記述で、pre-5 6 本を含む全 8,032 本では成立しない。
- 提案（リスト本体は不編集）:
  1. 現状の `nif_coverage.py` は pre-5 を型表なしとして飛ばすため、`known_out_of_corpus.txt` はそのまま維持（`NiKeyframeController` を外すと header 基準で stray=1 になりゲートが落ちる）。
  2. コメントだけ「119 型 header コーパスには無い（pre-5 `marker_map.nif` に 1 ブロックあり、walker 実装済み）」に訂正するのが安全。
  3. 将来 `nif_coverage.py` の corpus 走査を pre-5 inline 型名対応にした場合のみ、`NiKeyframeController` を `known_out_of_corpus.txt` から外す（そのとき corpus_types は 120 になる）。

## 6. 陰性対照

### 6.1 実装済み 5 型の件数一致（TSV vs 独立集計）

TSV（Rust walker 全 8,032 本）と、独立な Python ヘッダ走査（8,026 本）＋ pre-5 6 本のオラクルダンプ（`docs/evidence/fixtures/nif/oracle/markers/*.nif.txt` の `bt[]`）の手集計を比較。5 型すべてで blocks / files が一致。

```text
type                TSV blocks  TSV files  manual blocks  manual files  result
NiTriStrips              33778       7011          33778          7011  match
NiTriStripsData          40553       7055          40553          7055  match
bhkCollisionObject        7929       6401           7929          6401  match
NiTexturingProperty      30121       7853          30121          7853  match
NiSkinInstance            1596        731           1596           731  match
```

- 5 型はいずれも `parsed` 側の型（Rust walker 実装＋本体リーダあり）。
- pre-5 6 本を含む型の手集計例: `NiNode` は header 8,026 本で 25,238 ブロック / 7,917 ファイル。pre-5 6 本の `bt[]` を手で数えると `marker_arrow` 1、`marker_divine` 1、`marker_map` 2、`marker_temple` 1、`marker_travel` 1 = 6 ブロック / 5 ファイル。合計 25,244 / 7,922 で TSV と一致。
- pre-5 6 本の差は全 44 ブロック（9 型: 上記 8 型 + `NiKeyframeController`）。header 走査と Rust 走査の差はこの 44 ブロック・8 型（+ 新型 1）のみで、残り 111 型は完全一致。
- 参考: pre-5 6 本の総ブロック数 44 はオラクルダンプの `blockTypes` 合計（5+9+13+3+9+5）と一致。

### 6.2 fixture コーパスとの差

- fixture コーパス（`docs/evidence/fixtures/nif`、104 ファイル）のヘッダ型集合は 119 型。`nif_coverage.py --corpus docs/evidence/fixtures/nif ... --expect-corpus-types 119` は 119/119、missing 0、stray 0 で一致。
- fixture 119 型に無く実コーパス 120 型にある型: `NiKeyframeController`（1 ブロック / 1 ファイル、`marker_map.nif`）。これは `known_out_of_corpus.txt` に既登録の型で、known_out_of_corpus 候補としては既知（上記 §5 のとおり実コーパスに実在する点が食い違い）。
- fixture 119 型にあって実コーパス 120 型に 0 件の型: 0 型（fixture ⊂ 実コーパス）。
- fixture オラクルダンプ（104 本）の `bt[]` 型集合は 120 型で、実コーパス 120 型と完全一致（`oracle - real = 0`、`real - oracle = 0`）。

## 7. 停止条件

```text
条件                                                  結果
未実装型（unhandled + unknown）が 60 種超             非該当: 0 種（0 + 0）。参考: 意味解析なしの skipped は 88 型
走査例外が 1% 超                                      非該当: parse_err 0/8032、walk_err 0/8032（0.00%）
型名が NiUnknown で中身が空                            非該当: 空型名 0、NiUnknown 0
同一型で親型が 3 種類以上                              非該当: nif.xml の直接親は各型 1 種類（3 種以上 0）
走査中に新規の corpus 外型が出た                       形式該当: NiKeyframeController（1 型）。ただし既知登録済み・walker 実装済みで未知型ではない
```

- 最後の条件は、header 119 型基準では corpus 外だが pre-5 6 本の走査で `NiKeyframeController` が出現したことを指す。新規の未知型ではないため全結果を提示する。`known_out_of_corpus.txt` の既知登録で説明可能（§5）。
- 「未実装型」を `skipped` まで含める解釈なら 88 型 > 60 で該当するが、本報告は分類語彙どおり `unhandled` / `unknown` を未実装型として扱った。内訳表は §3 に示す。

## 8. 未確認

- `parsed` は `nif-core` のリーダ実装有無による分類であり、各型の全フィールドが描画に十分かは未確認（例: `NiTexturingProperty` は diffuse スロットのみ、`NiSourceTexture` は File Name のみ）。
- `skipped` 型の「描画に寄与するはずの要素」は実装からの推定であり、実レンダラでの使用有無・欠落影響は未確認。
- `parent_types` / `child_types` は nif.xml の継承関係（直接親・直接派生）であり、実 NIF のブロック参照グラフ（誰が誰を参照するか）の観測値ではない。
- `DLCShiveringIsles - Meshes.bsa` は未走査（主対象は base `Oblivion - Meshes.bsa` の 8,032 本）。
- `nif_coverage.py` の header 走査は pre-5.0.0.1 の 6 本を型 0 件として扱う（例外ではない）。この仕様により 119 型 / 120 型の差が生じる。

## 9. 末尾集計

```text
classification  types   blocks   files(型別合計)  block%
parsed             32   191031             67139   57.90
skipped            88   138902             41834   42.10
unhandled           0        0                 0    0.00
unknown             0        0                 0    0.00
--------------------------------------------------------
total             120   329933            108973  100.00
```

- 型数: 120（parsed 32 / skipped 88 / unhandled 0 / unknown 0）
- ブロック数: 329,933（parsed 191,031 / skipped 138,902 / unhandled 0 / unknown 0）
- ファイル数: ユニーク 8,032 本（全型走査）。型別出現ファイル数の総和は 108,973（parsed 67,139 / skipped 41,834 / unhandled 0 / unknown 0）。
- 証拠 TSV: `tmp/re/v969_nif_block_census.tsv`（ヘッダ付き UTF-8、9 列、120 データ行）
