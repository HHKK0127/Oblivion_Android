id: v1027
title: v1027 — アニメーション KF 未解析 302 本の停止ブロック型特定とパーサ拡張工数見積もり
claim: v1021 row 40 の分母 2457 本（Oblivion - Meshes.bsa 1843 + DLCShiveringIsles - Meshes.bsa 614、重複パスは別エントリ）を再抽出して走査し、Python walker の解析成功 2155 本・停止 302 本を完全再現した。302 本の内訳は未対応ブロック型 293 本（初回停止は NiBSplineCompFloatInterpolator 207、NiBoolInterpolator 85、NiBSplineTransformInterpolator 1）とレガシー版 9 本（10.2.0.0 8、10.1.0.106 1、20.0.0.4 レイアウトで解析不能）で、出現ベースでは NiBSplineCompFloatInterpolator 207 / NiBoolInterpolator 89 / NiBoolData 17 / NiBSplineTransformInterpolator 1 / NiPoint3Interpolator 3 / NiPosData 3 の 6 型である。Rust のブロック walker（walk.rs）は 16 型すべてとレガシー版を既に長さ計測できるが、C++ NIFParser のキーフレーム系 API は未結線で .kf のロード経路も無い。V6 最小受入 U1 の horse/idle.kf と _male/idle.kf は 302 本に含まれず、既存 10 型だけで解析可能（302 由来の必要型は 0）。
status: confirmed
kind: 記録
targets: tmp/re/v1021_coverage_recheck.tsv#40, tmp/re/v927_anim_struct.md, tmp/re/v1019_animation_design.md, Data/Oblivion - Meshes.bsa, Data/DLCShiveringIsles - Meshes.bsa, meshes/creatures/horse/idle.kf, meshes/characters/_male/idle.kf
evidence: 確定(データ), 確定(ソース), 部分確定, 推定
created: 2026-12-20
split: none

# v1027 — アニメーション KF 未解析 302 本の停止ブロック型特定とパーサ拡張工数見積もり

計測日: 2026-12-20。read-only 解析。`app/`・`rust/` は編集していない。commit していない。
入力: `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion - Meshes.bsa` と `DLCShiveringIsles - Meshes.bsa`、`/mnt/d/re/nifxml/nif.xml`、`tmp/re/v1021_coverage_recheck.tsv` row 40、`tmp/re/v927_anim_struct.md`、`tmp/re/v1011_animation_flow.md`、`tmp/re/v1019_animation_design.md`、既存 `tools/BSAFileExtractor/extracted/`、`app/src/main/cpp`・`rust/crates/nif-core`。
記号: `[確定(データ)]` = 実データ走査・一致で確定、`[確定(ソース)]` = コード実読で確定、`[部分確定]` = 一部未確認、`[推定]` = 工数などの推定。
出力 TSV: `tmp/re/v1027_kf_unparsed.tsv`（列: `cause_category`, `type_or_issue`, `first_stop_files`, `occurrence_files_in_302`, `occurrence_blocks_in_302`, `all_files_in_2457`, `all_blocks_in_2457`, `python_walker_v927`, `rust_walk_walk_rs`, `rust_typed_decode`, `cpp_nif_parser`, `representative_files`）。

## 結論サマリ

- 分母 2457 本を再抽出し、版内訳は 20.0.0.4 が 2448 本、10.2.0.0 が 8 本、10.1.0.106 が 1 本だった。v927 / v1021 と一致。`[確定(データ)]`
- 解析用 Python walker の再構成版は成功 2155 本・停止 302 本で、v1021 row 40 の 2155 / 302 と完全一致した。`[確定(データ)]`
- 302 本の初回停止原因は 4 区分に閉じた: `NiBSplineCompFloatInterpolator` 207 本、`NiBoolInterpolator` 85 本、`NiBSplineTransformInterpolator` 1 本、レガシー版 9 本。合計 302。`[確定(データ)]`
- 型の出現ベース（複数型を持つファイルは重複計上）では 6 型: `NiBSplineCompFloatInterpolator` 207 本、`NiBoolInterpolator` 89 本、`NiBoolData` 17 本、`NiBSplineTransformInterpolator` 1 本、`NiPoint3Interpolator` 3 本、`NiPosData` 3 本。`[確定(データ)]`
- アプリ側は Rust のブロック walker（`rust/crates/nif-core/src/walk.rs`）が 6 型とレガシー版を既に長さ計測できる。一方、型付きデコーダは `NiPosData` だけで、他の 5 型とレガシー版の型付き `NiControllerSequence` は未実装、C++ `NIFParser` のキーフレーム系 API は false を返すスタブで .kf ロード経路も存在しない。`[確定(ソース)]`
- U1（`meshes/creatures/horse/idle.kf` と `meshes/characters/_male/idle.kf`）はどちらも 302 本に含まれず、既存 10 型のみで解析成功する 2155 本側にある。302 由来で U1 に必要な型は 0。`[確定(データ)]`

## 1. 母集団の再現と計数方針

- BSA 2 本を読み、拡張子 `.kf` を大文字小文字を無視して列挙した: `Oblivion - Meshes.bsa` 1843 本 + `DLCShiveringIsles - Meshes.bsa` 614 本 = 2457 本。`[確定(データ)]`
- 計数単位は **BSA エントリ**。同じ論理パスが両アーカイブに存在する場合は別エントリとして数える。論理パス distinct は 2327、アーカイブ間の重複は 130 エントリ。分母 2457 は v927 / v1021 と同じエントリ単位の値。`[確定(データ)]`
- v1021 の 302 本の母集団定義は「v927 の Python walker が全ブロック解析に成功しなかった .kf」。今回、v927 の元スクリプト `/tmp/opencode/v927_kfparse.py` は `/tmp/opencode` に残っていなかったため、v927 本文に記載された 10 型（`NiControllerSequence`, `NiTransformInterpolator`, `NiStringPalette`, `NiBSplineCompTransformInterpolator`, `NiBSplineData`, `NiBSplineBasisData`, `NiTransformData`, `NiFloatInterpolator`, `NiFloatData`, `NiTextKeyExtraData`）を 20.0.0.4 レイアウトで読む walker を再構成した。再構成版の成功 2155 / 失敗 302 が v1021 と一致し、302 本の集合も「版が 20.0.0.4 でない 9 本」と「6 型のいずれかを含む 293 本」の合併（互いに素）に完全一致した。`[確定(データ)]`（元スクリプト消失のため対応型の推定は v927 記載に基づく `[部分確定]`）
- 全 16 ブロック型を Rust `walk.rs` と同等の版分岐で読む独立 walker も作成し、2457 本すべてを最終バイトまで走査できた（成功 2457、失敗 0）。`[確定(データ)]`

2457 本でのブロック型出現（ヘッダの block type table 由来、ファイル数 / ブロック数）:

```text
型                                   ファイル数  ブロック数  Python walker 10 型
-----------------------------------  ----------  ----------  ------------------
NiTextKeyExtraData                         2457        2465  対応
NiControllerSequence                       2457        2465  対応
NiTransformInterpolator                    2456       99846  対応
NiStringPalette                            2456        2456  対応
NiTransformData                            2425       52025  対応
NiBSplineData                              1965        1971  対応
NiBSplineBasisData                         1964        2049  対応
NiBSplineCompTransformInterpolator         1962       61846  対応
NiFloatInterpolator                         683        3613  対応
NiFloatData                                 528        1909  対応
NiBSplineCompFloatInterpolator              207         571  未対応
NiBoolInterpolator                           89         376  未対応
NiBoolData                                   17          81  未対応
NiPosData                                     3           4  未対応
NiPoint3Interpolator                          3           4  未対応
NiBSplineTransformInterpolator                1          30  未対応
```

## 2. 302 本の停止原因型

初回停止区分（各ファイルが最初に未対応型へ当たった型。重複なし、合計 302）:

```text
初回停止区分                         本数  備考
-----------------------------------  ----  ---------------------------------------------------------------
NiBSplineCompFloatInterpolator        207  302 本の過半。207 本すべてがこの型を初回停止に持つ
NiBoolInterpolator                     85  NiBoolData を伴うファイルを含む。残り 4 本は CompFloat が先
NiBSplineTransformInterpolator          1  DLCShiveringIsles の baliwog 1 本のみ
legacy_version（10.2.0.0 / 10.1.0.106） 9  型ではなく版の不一致。20.0.0.4 レイアウトで解析不能
-----------------------------------  ----  ---------------------------------------------------------------
合計                                  302  未対応型 293 本 + レガシー版 9 本
```

型の出現ベース（302 本内でその型を 1 個以上含むファイル数。複数型を持つ 21 本は重複計上するため合計は 302 にならない）:

```text
型                                302内ファイル数  302内ブロック数  初回停止  代表ファイル例（archive:path）
--------------------------------  ---------------  ---------------  --------  --------------------------------------------------------------
NiBSplineCompFloatInterpolator              207              571       207  Oblivion - Meshes.bsa:meshes/creatures/bear/handtohandattackrightpower.kf
NiBoolInterpolator                            89              376        85  Oblivion - Meshes.bsa:meshes/creatures/wraith/onehandfastforward.kf
NiBoolData                                    17               81         0  Oblivion - Meshes.bsa:meshes/creatures/wraith/death.kf
NiBSplineTransformInterpolator                 1               30         1  DLCShiveringIsles - Meshes.bsa:meshes/creatures/baliwog/swimhandtohandattackbackpower.kf
NiPoint3Interpolator                           3                4         0  Oblivion - Meshes.bsa:meshes/creatures/wraith/death.kf
NiPosData                                      3                4         0  Oblivion - Meshes.bsa:meshes/characters/_male/idleanims/ascension.kf
```

- 依存の対: `NiBoolData` は 17 本すべてが `NiBoolInterpolator` を持つ（`NiBoolData` 単独ファイル 0）。`NiPoint3Interpolator` と `NiPosData` は 3 本とも同時に出現し、どちらも `NiBoolInterpolator` に後続するため初回停止にはならない。`NiBoolInterpolator` と `NiBSplineCompFloatInterpolator` の同時出現は 4 本。
- アーカイブ別: 302 本のうち `Oblivion - Meshes.bsa` 297 本、`DLCShiveringIsles - Meshes.bsa` 5 本。DLC 側 5 本は `characters/_male/idleanims/ascension.kf`、`creatures/baliwog/swimhandtohandattackbackpower.kf`、`creatures/elytra/{casttarget,handtohandunequip,fastforward}.kf`。
- レガシー版 9 本（すべて `Oblivion - Meshes.bsa`）: 10.2.0.0 が `creatures/deer/idleanims/{graze,startle,lookright,lookleft}.kf`、`creatures/dog/idleanims/specialidle_sandup.kf`、`creatures/boxtest/idle.kf`、`creatures/endgame/{entry,battle}.kf` の 8 本、10.1.0.106 が `creatures/sheep/idleanims/sleep.kf` の 1 本。
- 実測フィールド値の補足: `NiBoolData` 81 ブロックはすべてキー数が正で、Interpolation 値は 5（`nif.xml` の `KeyType` では `CONST_KEY`、`NiBoolData` の可視性キー用ステップ関数）だった。`NiPosData` 4 ブロックはすべて Interpolation 値が 2（`QUADRATIC_KEY`、前後接線付き）。`NiBSplineCompFloatInterpolator` 571 ブロック中 129 ブロックが Basis Data 参照 -1、442 ブロックが非 -1。`[確定(データ)]` / 意味付けの一部は `[部分確定]`

## 3. アプリ側 C++/Rust KF パーサと解析用 Python walker の対応差

まず層を分ける:

- **Rust ブロック walker**（`rust/crates/nif-core/src/walk.rs`）: `NIFParser::parseFromData` の `nif_parse_memory` 経由で常に走る。16 型すべてのブロック長を版分岐込みで計測でき、`nif_walk_blocks` で再実行もできる。`[確定(ソース)]`
- **Rust 型付きデコーダ**（`rust/crates/nif-core/src/block.rs`、公開は `lib.rs`、FFI は `nif-ffi/src/lib.rs`）: `NiControllerSequence`（20.0.0.4 レイアウト固定、`block.rs:1477`、コメント `block.rs:1489-1490`）、`NiStringPalette`（公開 API `lib.rs:557` のみ、FFI なし）、`NiTransformData/NiKeyframeData`（`block.rs:1638`、FFI `nif_parse_keyframe_data` `lib.rs:1823`）、`NiFloatData`（`block.rs:1615`、FFI `lib.rs:1853`）、`NiPosData`（`block.rs:1623`、FFI `lib.rs:1888`）。`NiBoolInterpolator/NiBoolData`、`NiBSpline*`、`NiPoint3Interpolator`、`NiTransformInterpolator`、`NiFloatInterpolator` の型付き読取は無い。`[確定(ソース)]`
- **C++ `NIFParser`**（`app/src/main/cpp/assets/nif_parser.cpp`）: `parseNiControllerSequence`（`nif_parser.cpp:609`）だけが FFI に接続され、`parseNiKeyframeController`（`:622`）、`parseNiKeyframeData`（`:626`）、`parseNiTextKeyExtraData`（`:630`）、`parseNiTransformController`（`:634`）、`resolveControllerReferences`（`:638`）は false を返すスタブ。`nif_parser.cpp:619` の「no Rust counterpart yet」というコメントは古く、Rust 側には `nif_parse_keyframe_data` / `nif_parse_float_data` / `nif_parse_pos_data` が実在して C++ 未接続というのが実際の差分。`.kf` のロード経路は無く、`asset_extensions.h:27,46` は `kf` を no loader path 扱い、`renderer.cpp:3135` は `AnimationPlayer` を nullptr 渡し。`[確定(ソース)]`
- **解析用 Python walker**（v927 の再構成版）: 10 型のみ、20.0.0.4 レイアウトのみ。6 型とレガシー版が未対応。`[確定(データ)]` / 元スクリプト消失のため `[部分確定]`

型ごとの対応差:

```text
型                              Python walker  Rust walk(walk.rs)                 Rust 型付き decode/FFI          C++ NIFParser
------------------------------  -------------  -------------------------------  ------------------------------  --------------------------------
NiBSplineCompFloatInterpolator  未対応         walk.rs:1651,682 固定 32B で対応   無し                            無し（キーフレーム API はスタブ）
NiBoolInterpolator              未対応         walk.rs:1625 1B+4B で対応          無し                            無し
NiBoolData                      未対応         walk.rs:1665 KeyGroup<byte> 対応   無し                            無し
NiBSplineTransformInterpolator  未対応         walk.rs:1652,670 固定 60B で対応   無し                            無し
NiPoint3Interpolator            未対応         walk.rs:1628 12B+4B で対応         無し                            無し
NiPosData                       未対応         walk.rs:1671 KeyGroup<Vector3>     解析済み（block.rs:1623,        parseNiKeyframeData は
                                                                                 FFI lib.rs:1888）               スタブで未接続
legacy_version(10.2/10.1.106)   未対応         walk.rs:156,1701-1745 版分岐で     型付き NiControllerSequence は   20.0.0.4 固定の FFI を
                                            対応（block_prefix 4B 含む）        20.0.0.4 固定（block.rs:1477）   経由するため不可
```

## 4. パーサ拡張の工数見積もり

前提: 1 人日の実働を 8 時間とし、既存の Rust 構造体・FFI・テスト雛形（`nif-core` の unit test、実 BSA サンプル）を再利用できると仮定した `[推定]`。C++ の KF ローダ・`AnimationPlayer` 結線（v1011 S0〜S6、v1019 U1 本体）は含まない。B スプラインの数値評価式は v1011 §5 で未確定のため、評価式の実装・照合は別枠の工数として示す。

```text
型 / 区分                     読むフィールド・依存型                                           Python walker 拡張  app(Rust 型付き+FFI+C++ 接続)  テスト難易度
----------------------------  --------------------------------------------------------------  ------------------  -----------------------------  ------------------------------
NiBSplineCompFloatInterpolator Start/Stop f32、Spline Data ref、Basis Data ref、Value f32、     0.5h                0.5d（型付き decode・FFI）    ブロック配置は易。
                              Handle u32、Float Offset f32、Float Half Range f32（32B 固定）。                     + 1〜2d（B スプライン数値評価）数値評価は数値正解が無く難。
                              依存: NiBSplineData、NiBSplineBasisData
NiBoolInterpolator +          NiBoolInterpolator: Value u8、Data ref（5B）。                     1h                  1d（型付き decode・FFI・    易〜中。可視性・
NiBoolData                    NiBoolData: KeyGroup<byte>（Num Keys u32、Interpolation u32、      （2 型合わせて）    可視性トラックのテスト）      定数キーの意味確認が中。
                              キーは Time f32 + byte。実測は全 81 ブロック Interpolation=5）。   依存無し                                                             
NiBSplineTransformInterpolator NiBSplineInterpolator 16B + NiQuatTransform 32B + Handle×3 12B     0.25h               0.5d（B スプライン基盤を   配置は易。評価は Comp
                              （60B 固定、Offset/Half Range 無し）。                            共有できれば）         共有すれば Comp に上乗せ）  Transform と共通で中〜高。
                              依存: NiBSplineData、NiBSplineBasisData
NiPoint3Interpolator +        NiPoint3Interpolator: Value vec3 12B + Data ref（16B）。            1h（2 型合わせて）    0.5d（NiPosData は既存の      易。NiPosData は Rust 既存
NiPosData                     NiPosData: KeyGroup<Vector3>（Num Keys、Interpolation、Time+vec3、                        parse_pos_data/FFI を接続、  テストがあり実データ 4 ブロック。
                              Interpolation=2 なら前後接線 2×vec3。実測 4 ブロックすべて 2）。                     NiPoint3Interpolator を追加）                              
                              依存: NiPoint3Interpolator → NiPosData
legacy_version 9 本           NiControllerSequence の版分岐（Phase 4B、Play Backwards 1B は       0.5d                1〜1.5d（型付き NiController   中。対象は 9 本のみで
(10.2.0.0 / 10.1.0.106)       10.1.0.106 のみ、String Palette ref、ControlledBlock の          （版分岐の再構成と     Sequence の版分岐、TRS Valid  実データの応答照合が境界。
                              palette オフセット/文字列差、10.1.0.106 の 4B block prefix       回帰確認込み）          3B、block prefix 4B）。
                              と NiTransformInterpolator の TRS Valid 3B）。                                           依存: 既存 walk.rs:156,1701-1745
----------------------------  --------------------------------------------------------------  ------------------  -----------------------------  ------------------------------
合計（302 本を walker で読める                                                            0.5〜1 人日        3〜4.5 人日（数値評価を除く）  数値評価込み 4.5〜7 人日
にする範囲 / app 型付き decode 込みの目安）
```

- Python walker 側はブロック長を読むだけなら 0.5〜1 人日で全 302 本が解析可能になる見積もり。`[推定]`
- app 側は Rust walker が既に全型を長さ計測できるため、必要なのは型付きデコーダ・FFI・C++ 接続とレガシー版分岐。数値評価を除く型付き decode は 3〜4.5 人日、`NiBSplineCompFloatInterpolator` の数値評価まで含めると 4.5〜7 人日。`[推定]`
- テスト難易度: `NiPosData` は Rust 既存テストと実データ 4 ブロックで易、`NiBool` は可視性トラックの意味確認で中、B スプライン 2 種は数値評価の正解（原典一致）が未確定で高。9 本のレガシー版は対象が少なく、版分岐ごとの実データ一致で中。

## 5. V6 最小受入 U1 に必要な型

U1 のターゲットは `meshes/creatures/horse/horse.nif` + `meshes/creatures/horse/idle.kf`（v1019）。`[確定(ソース)]`

- `meshes/creatures/horse/idle.kf`（`Oblivion - Meshes.bsa`、版 0x14000004）: ブロック数 160、型は既存 10 型のみ（`NiControllerSequence` 1、`NiTransformInterpolator` 102、`NiBSplineCompTransformInterpolator` 20、`NiFloatInterpolator` 5、`NiTransformData` 27、`NiBSplineData` 1、`NiBSplineBasisData` 1、`NiFloatData` 1、`NiStringPalette` 1、`NiTextKeyExtraData` 1）。再構成 Python walker で解析成功（2155 本側）。302 本には含まれない。`[確定(データ)]`
- 次の NPC 受入 `meshes/characters/_male/idle.kf`（`Oblivion - Meshes.bsa`、版 0x14000004）: ブロック数 84、型は同じく既存 10 型のみ（`NiTransformInterpolator` 50、`NiBSplineCompTransformInterpolator` 23、`NiFloatInterpolator` 2、`NiTransformData` 2、`NiBSplineBasisData` 2、他 1 ずつ）。解析成功（2155 本側）。302 本には含まれない。`[確定(データ)]`
- したがって **U1 に必要な 302 由来の型は 0**。U1 の実装で別途必要なのは、302 の拡張ではなく v1011 / v1019 が指摘する KF ロード経路、既存 10 型（特に `NiTransformInterpolator` / `NiBSplineCompTransformInterpolator` / `NiTransformData` / `NiFloatInterpolator`）の型付き読取・評価、`AnimationPlayer` 結線である。`[確定(ソース)]`

## 6. 陰性対照と検証

- **母集団の陰性対照（BSA 列挙）**: `.kf` 2457 本（1843 + 614）。論理パス重複 130 を除外した distinct は 2327 で、エントリ単位 2457 と区別して記録。版内訳 2448 / 8 / 1 が v927 と一致。`[確定(データ)]`
- **再現の陰性対照（walker）**: 再構成 Python walker の成功 2155 / 停止 302 が v1021 row 40 と完全一致。302 集合は「レガシー版 9 本」∪「6 型のいずれかを含む 293 本」と完全一致し、両集合は互いに素。302 内の全ファイルで初回停止型が block type index の実型名と一致（不一致 0）。`[確定(データ)]`
- **検出器の感度**: 既知成功ファイル `meshes/creatures/horse/idle.kf` を半分に切り詰めた入力では独立 walker が `eof`（`NiTransformData` block 35）で失敗し、破損を検出できることを確認。`[確定(データ)]`
- **レガシー版の陰性対照**: 9 本を版ゲート無しで 20.0.0.4 レイアウトに通すと 9 本すべて `NiControllerSequence` block 0 で parse error。版分岐が必要であることを確認。`[確定(データ)]`
- **型の寄与（leave-one-out）**: 302 本から `NiBSplineCompFloatInterpolator` を対応扱いにすると残失敗 99、`NiBoolInterpolator` を対応扱いにすると 217、`NiBSplineTransformInterpolator` を対応扱いにすると 301。単一型の対応では 302 本は解消しない。`[確定(データ)]`
- **U1 の陰性対照**: U1 の 2 本はどちらも再構成 Python walker で成功し、型集合が既存 10 型の部分集合であることを確認。302 本との交差 0。`[確定(データ)]`
- **precheck**: 本ファイルと TSV に `python3 scripts/precheck.py tmp/re/v1027_kf_unparsed.md tmp/re/v1027_kf_unparsed.tsv` を実行し OK（詳細は最終報告に記載）。

## 7. 未確認・注意

- v927 の元 Python walker `/tmp/opencode/v927_kfparse.py` は存在しなかった。10 型対応は v927 本文の記載からの再構成で、成功 2155 / 失敗 302 の完全一致により母集団と原因型は再現できたが、元実装の内部順序（初回停止型の集計）は `[部分確定]`。型の出現ファイル数・ブロック数はヘッダ block type table の実測で独立に確定している `[確定(データ)]`。
- `NiBSplineCompFloatInterpolator` / `NiBSplineTransformInterpolator` の B スプライン評価式（compact 値の展開式、制御点・基底の評価アルゴリズム）は v1011 §5 で未確定。今回の工数表では「型付き decode」と「数値評価」を分離した `[部分確定]`。
- v1021 / v927 の注記は残り 302 本を「未実装ブロック型で停止」と一括表現しているが、実測では 302 本のうち 9 本は未対応ブロック型ではなくレガシー版（10.2.0.0 8 本、10.1.0.106 1 本）が原因。残り 293 本のうち、`NiPoint3Interpolator` / `NiPosData` は `NiBoolInterpolator` に後続して現れる依存型で初回停止にはならない。`[確定(データ)]`
- `app/src/main/cpp/assets/nif_parser.cpp:619` の「no Rust counterpart yet」は実態とずれている（Rust には `nif_parse_keyframe_data` / `nif_parse_float_data` / `nif_parse_pos_data` が存在し、C++ 側が未接続）。`[確定(ソース)]`
- `rust/crates/nif-core/src/block.rs:1477` の型付き `NiControllerSequence` 読取は 20.0.0.4 固定で、レガシー 9 本には使えない。Rust ブロック walker（`walk.rs`）は版分岐済みなので、walk と型付き decode の対応範囲が異なる。`[確定(ソース)]`
- C++ 側は .kf のファイル読込・ロード経路自体が未実装であり、302 本の型対応だけでは KF 再生は成立しない（v1011 / v1019 の範囲）。`[確定(ソース)]`

## 8. 実行した主なコマンドと結果

```text
python3 /tmp/opencode/v1027_extract.py
  Oblivion - Meshes.bsa kf 1843 total 20182
  DLCShiveringIsles - Meshes.bsa kf 614 total 3017
  total extracted 2457

python3 /tmp/opencode/v1027_headers.py
  files 2457 versions {'Gamebryo File Format, Version 20.0.0.4 0x14000004': 2448,
  'Gamebryo File Format, Version 10.2.0.0 0xa020000': 8,
  'Gamebryo File Format, Version 10.1.0.106 0xa01006a': 1}

python3 /tmp/opencode/v1027_walk.py
  full_walk ok 2457 fail 0 {}
  v927_walk ok 2155 fail 302
    ('unsupported_type', 'NiBSplineCompFloatInterpolator') 207
    ('unsupported_type', 'NiBoolInterpolator') 85
    ('legacy_version', 'NiControllerSequence') 9
    ('unsupported_type', 'NiBSplineTransformInterpolator') 1

python3 /tmp/opencode/v1027_fields.py
  NiBoolData.interp {5: 81}
  NiPosData.interp {2: 4}
  NiBSplineCompFloatInterpolator.basis_ref_neg1 {False: 442, True: 129}

python3 scripts/precheck.py tmp/re/v1027_kf_unparsed.md tmp/re/v1027_kf_unparsed.tsv
  （別途、最終報告に結果を記載）
```
