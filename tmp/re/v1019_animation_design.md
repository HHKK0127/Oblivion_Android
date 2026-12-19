id: v1019
title: v1019 — アニメーション再生 実装設計メモ（v1011 段分解の app 現状差分・欠落段・最小受入）
claim: v1011 の S0–S10 を実装単位に組み直すと、現行 app が持つのは (1) NIF 内 NiControllerManager/NiControllerSequence のメタデータ読込（Rust nif-core→FFI、Rust の keyframe data / string palette は C++ 未接続）、(2) Skeleton/SkinnedMesh と描画結線、(3) AnimationPlayer の単純な時間前進・線形/slerp 補間・骨格 local 上書き、(4) PlayerController/AnimationSubscriber の呼出骨格のみ。KF ファイルのパス解決・読込（.kf は unsupported）、キーフレーム配列と interpolator（NiTransformInterpolator / NiBSplineCompTransformInterpolator / NiFloatInterpolator）の解決、KF ターゲット名→骨格ノード名の結合、TESAnimGroup 43 表・5 スロット、重み伝播と正規化ブレンド、イベント/root motion は無い。NPC 描画は bind-pose の CPU メッシュで skeleton/animator を持たず、loadActorForNpc の呼出は 0。最小受入はアクター 1 体の Idle.KF 単独再生（検証アクター: 既存 testNifs の meshes/creatures/horse/horse.nif + meshes/creatures/horse/idle.kf、次に NPC: M'aiq 0x000C47EC + meshes/characters/_male/idle.kf）とし、ブレンド（S5 crossfade/S7/S8）は v1011 の未確定が残るため最小受入に含めない。
status: confirmed
kind: 部分確定
targets: 0xB102E0, 0x51B490, 0x4E3490, 0x668D00, 0x475D80, 0x6C8E40, 0x6C8820, 0x474530, 0x477B60, 0x5107A0, 0x6C4200, 0x6CA950, 0x6C6DC0, 0x6CD0F0, 0x6CC3A0, 0x6C9590, 0x476D10, 0x51AF70, 0x6C9BA0
evidence: 確定(命令), 確定(データ), 確定(ソース), 部分確定, 未確定
created: 2026-12-19
split: none
claims: []

# v1019 — アニメーション再生 実装設計メモ

計測日: 2026-12-19。read-only 設計。`app/`・`rust/` は編集していない。commit していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。
入力正典（再導出しない）: `tmp/re/v1011_animation_flow.md`（段分解・43 表・ブレンド・未確認）、`tmp/re/v927_anim_struct.md`（KF/KFFZ/骨格名/KF 実測）、`tmp/re/v945_anim_groups.md`（43 表と実行時消費者）、`tmp/re/v926_biped_slots.md` / `docs/data/biped_slots.tsv`（biped 16 スロット）、`tmp/re/v371_nif_resolve_ruling.md` / `tmp/re/v405_storetargets_resolve_ruling.md`（StoreTargets と palette lookup）、`app/src/main/cpp` 現状コード。
記号: `[確定(命令)]`、`[確定(データ)]`、`[確定(ソース)]`、`[部分確定]`、`[推定]`、`[未確定]`。
追加実測: `tools/BSAFileExtractor/extracted/meshes/...` の KF/NIF 実ファイル（Python でヘッダ・block0 を読取）。EXE への追加逆コンパイルは行っていない。

---

## 1. v1011 段分解の現状対応（app コード実読）

```text
段   v1011 の役割                                  現行 app の実装（path:line）                                                            判定
---  ---------------------------------------------  ------------------------------------------------------------------------------------  --------
S0   KF パス解決・ファイル読込                      なし。asset_extensions.h:27,46-48 が kf を known-unimplemented 扱い。                   欠落
     (MODL/KFFZ/IDLE/KFFZ SpecialAnims)             ESM は NPCData/CreatureData.animationFiles(KFFZ) を読むだけ                         [確定(ソース)]
                                                    (esm_reader.h:356,387; esm_reader.cpp:684-685,822-823)。IDLE/ANIO テーブルは
                                                    パース済み (esm_reader.h:1615,1893) だが実行時消費なし。
                                                    AssetManager::loadFileData(asset_manager.h:59) は汎用 BSA 読取あり。
S1   Sequence バイナリ読込                          部分。Rust nif-core の parse_controller_sequence が sequence 名/ncb/weight/     部分
     (ControlledBlock/keyframe/palette)             cycle/freq/start/stop/累積ルート名/priority/5 offset/textkeys を読む              [確定(ソース)]
                                                    (rust/crates/nif-core/src/block.rs:1477-1560)。FFI 経由で C++ の
                                                    parseNiControllerManager/Sequence が NIFControllerManager/Sequence へ        Rust 側のみ:
                                                    convert (nif_parser.cpp:589-617; nif_types.h:406-461)。                       keyframe_data は
                                                    一方 parseNiKeyframeController/Data/TextKeyExtraData/TransformController/       first block のみ、
                                                    resolveControllerReferences は全部 return false の stub                 palette は FFI なし
                                                    (nif_parser.cpp:622-642)。buildTracks は resolvedBoneIndex>=0 と clip を要求
                                                    (animation_player.cpp:114-125) が resolvedBoneIndex は -1 のまま
                                                    (rust block.rs:1520)。C++ NIFKeyframeController は clip 未設定。
S2   TESAnimGroup 生成 (43 表名前照合)              なし。0xB102E0 43 表・TESAnimGroup・'_' 以降切り捨て (0x436DA0)・              欠落
     + packed word / Blend: / Sound: / Enum:        Blend:/Sound:/Enum:/m: 解釈のコードは app に 0。表データ                                [確定(ソース)]
                                                    のみ docs/data/anim_groups.tsv。
S3   AnimController 登録 (group ID マップ)          なし。NIFCache に controllerManager と hasAnimation を持つだけ                       欠落
                                                    (world_entity.h:32-33)、AnimationPlayer は sequences ベクタを指すだけ。          [確定(ソース)]
S4   再生要求・5 スロット確定                      なし（仮実装のみ）。PlayerController は PlayerAnimState 列挙値               欠落/仮実装
     (PlayGroup / 名前経路 / pending idle)         (IDLE=0..ATTACK=4, player_controller.h:132-136) をそのまま sequence index に    [確定(ソース)]
                                                    使う (player_controller.cpp:394-428,493-498)。AnimationSubscriber は
                                                    findSequenceByName の完全/部分一致 (animation_player.cpp:379-402) を使う
                                                    (animation_subscriber.cpp:114-159) が getEntityByNpcId は常に null (§1.1)。
S5   アクティベート・登録・遷移・StoreTargets       部分（骨組みのみ）。AnimationPlayer::play/crossfade は active 配列と              部分
                                                    blendWeight を操作 (animation_player.cpp:31-105) するが、製品の             [確定(ソース)]
                                                    seq+0x44 状態機械/manager active 配列/遷移時間の計算はなし。
                                                    KF ターゲット名解決 (StoreTargets 0x6C9590、v405: palette lookup) はなし。
                                                    resolvedBoneIndex を埋めるコードは app/Rust とも 0。
S6   毎フレーム更新 (時刻/状態機械/loop/freq)       部分。AnimationPlayer::update は globalTime += deltaTime、                       部分
                                                    state.currentTime += deltaTime*playbackSpeed (animation_player.cpp:277-307)。 [確定(ソース)]
                                                    state.looping の while で start/stop にクランプ (313-326) するが
                                                    seq.frequency と seq.loop は使わない。EASEIN/TRANSDEST 等の状態はなし。
                                                    manager Update の絶対時刻源は v1011 §5 のまま未確認。
S7   重み伝播 (unit weight/ease/phase)             なし。SequenceState.blendWeight は更新される (animation_player.cpp:88-94,      欠落
                                                    282-299) が、sample/apply ループ (333-347) が読まない。priority/ease/       [確定(ソース)]
                                                    phase/unit 配列なし。
S8   ブレンド正規化・複数合成                      なし。複数 active は同じ bone の localTransform を後勝ち上書き                     欠落
                                                    (animation_player.cpp:334-347)。priority 群・denominator・threshold・        [確定(ソース)]
                                                    OnlyUseHighestWeight・quat 半球反転/Transform 合成はなし。
                                                    sampleTrack は interpType を無視して常に linear/slerp (153-208)。
S9   骨格ターゲットへ適用                          部分。Skeleton::setBoneLocalTransform/update/skinningMatrix と                   部分
                                                    SkinnedMesh 描画はある (skeleton.cpp:159-184; renderer.cpp:5830-5863)。       [確定(ソース)]
                                                    ただし KF ターゲット名→骨格ノード名の解決なし。骨格構築は bone i に
                                                    nodes[i] の名前/parent を割り当て (skeleton.cpp:56-68)、
                                                    skinInstance.boneNodeIndices を使わない。morph float ターゲットなし。
S10  アクター側イベント (action/Sound/Enum/root)    欠落。AnimationPlayer の textkey→EventBus 通知はある (animation_player.cpp:     欠落
                                                    210-240,245-275) が、KF の action time (0x51AE20) / Sound/Enum            [確定(ソース)]
                                                    (0x51AF70) / actor 速度 root motion (0x4723A0) はなし。イベント文字列も
                                                    "attack_start" 等の独自マップで原典テキストキーではない。
```

### 1.1 更新経路と描画結線の現状（NPC/player）

- `WorldLoader::loadActor` は NIF 自身の `hasSkin` と `hasAnimation`（NIF 内 `NiControllerManager`）が両方あるときだけ `skeleton`/`animator` を作る（`world_loader.cpp:246-296`、`buildAnimator` 594-614）。キャラクタの `skeleton.nif` / `skeletonbeast.nif` は 370/426 block の NiNode + 物理のみで `NiControllerManager` を持たない（`tools/BSAFileExtractor/extracted/.../skeleton.nif` 実測 block 型一覧、`phase30_integration_test.cpp:476-478` コメントも同旨）。[確定(ソース)] [確定(データ)]
- `worldEntities` へ入る actor は現状 `renderer.cpp:4444-4476` のハードコード `testNifs` 5 本を `loadActor` したものだけ（`loadActorForNpc` の呼出は全 repo 0）。playerController は `skeleton && animator` を持つ最初の actor に結線される（`renderer.cpp:4482-4487`）が、前述の理由で animator が立たないため `PlayerController::applyAnimToSkeleton`（`player_controller.cpp:550-559`）は no-op。[確定(ソース)]
- `AnimationSubscriber::updateNpcAnimations` は `worldLoader->getEntityByNpcId(npcId)` を引く（`animation_subscriber.cpp:72`）が、`npcToEntityMap` を書く `loadActorForNpc`（`world_loader.cpp:299-329`）が未呼出のため常に null。`NPC::triggerHitReaction/Attack/Block/Death` は `NPC::animState` を書き換えるだけ（`npc.cpp:320-357`）で `NPC_ANIM_STATE_CHANGE` を emit する箇所は 0（subscribe 側のみ `animation_subscriber.cpp:15`）。[確定(ソース)]
- NPC 描画は `NpcManager` の `bodyMeshes`（`loadNifBindPoseMesh` で bind-pose 化）と `facegenHeadMesh` を VAO で直接 draw する（`renderer.cpp:5751-5764,7751-7880`）。`NPC` 構造体に skeleton/animator は無い（`game/npc.h`）。[確定(ソース)]
- worldEntities の描画ループは `entity.type != WorldEntityType::ACTOR || !playerController` のときだけ `entity.animator->update` を呼ぶ（`renderer.cpp:5841-5847`）。playerController があると ACTOR のうち playerController に結線された 1 体以外は animator が更新されない。[確定(ソース)]
- Imperial Weave 初期化は AnimationPlayer に `nullptr` を渡している（`renderer.cpp:3046`）。text key の EventBus 通知は actor 個別 animator の `setEventBus`（`buildAnimator`、`world_loader.cpp:603-605`）経由のみ。[確定(ソース)]

---

## 2. 欠落段の入力・出力・必要データ

```text
段   入力                                          出力                                            必要データ（構造体・ファイル・ESM フィールド・表）
---  --------------------------------------------  ----------------------------------------------  ---------------------------------------------------------------------
S0   NPC/CREA MODL と KFFZ、ESM IDLE/ANIO、         BSA/loose から読んだ KF 生バイトと解決パス       ESM: NPCData/CreatureData.modelPath, animationFiles(KFFZ は NUL 区切り
     モデルパス規約 (v1011 S0, v927)              (複数 seq 候補)                                  .kf 名リスト; esm_reader.h:356,387)。IDLE 650 件: modelPath,
                                                                                                    animationGroup(ANAM low7/bit7), parent/previous(DATA 8B), CTDA
                                                                                                    (esm_reader.h:1615)。ANIO (esm_reader.h:1893)。
                                                                                                    経路: モデルディレクトリ + Idle.KF/Death.KF、<weapon>Idle.KF,
                                                                                                    <weapon>TorchIdle.KF (0x668D00/0x4E3490)、KFFZ は SpecialAnims\。
                                                                                                   既存: AssetManager::loadFileData (BSA+loose 汎用)。.kf の読込口・
                                                                                                   拡張子分類・実行時 IDLE 条件評価 (CTDA) は app に無い。
S1   KF バイト列 (Gamebryo 20.0.0.4)               NiControllerSequence 一式、各 block の          NiControllerSequence: Name/Num Controlled Blocks(33B/件:
                                                    interpolator と keyframe データ、string palette    interp idx/controller idx/priority/palette idx/5 u16 相当 offset)、
                                                    から引いたターゲット名と 5 識別子                Weight/TextKeys ref/CycleType/Frequency/Start/Stop/Manager/
                                                                                                    AccumRootName/NiStringPalette ref (v927:v169-188; v405 補2)。
                                                                                                    NiStringPalette: len + NUL 文字列 blob + declared_len、
                                                                                                    offset 0xFFFF は「なし」(v371/v405)。
                                                                                                    NiTransformInterpolator (32B TRS + Data ref、Data=-1 は静的)、
                                                                                                    NiBSplineCompTransformInterpolator (+NiBSplineData/
                                                                                                    NiBSplineBasisData)、NiFloatInterpolator (+NiFloatData)。
                                                                                                    実測: _male/idle.kf = 75 cb, 50 TransformInterp(48 static?) +
                                                                                                    23 BSplineComp + 2 FloatInterp (v927:v182-188)。
                                                                                                    horse/idle.kf = 127 cb, 102 TransformInterp + 20 BSplineComp +
                                                                                                    5 FloatInterp、stop=3.3333s、cycle=0、freq=1.0。
                                                                                                    既存 Rust: parse_controller_sequence, parse_string_palette(FFI 未公開),
                                                                                                    parse_keyframe_data(先頭 block のみ FFI), parse_float_data/pos_data。
                                                                                                    C++ 側に per-block keyframeData 配列・interpolator 値・target 名が無い。
S2   seq 名 + KF ファイル名、text keys (+20)       TESAnimGroup: packed word (state<<12 |          0xB102E0 43 行 × 0x24B (name +8 個 int; docs/data/anim_groups.tsv)、
                                                    weapon<<8 | group)、action times +C/+10、       0xB10290 補助名 (state 10..13, weapon 14..19)、0xB102B8/0xB102C8。
                                                    m:+20 / Blend:+21、Sound/Enum 表 +24/+28        category 表 0xB102EC、text key 名表 0xB10900 / Sound/Enum 名表。
                                                                                                    既存実データ: tmp/re/v945, docs/data/anim_groups.tsv のみ。
S3   TESAnimGroup + seq                              group ID 別のロード済み seq/AnimController      AnimController 5 スロット (群 +3C, 現在 seq +A0, action idx +48,
                                                     (0x474070/0x475D80/0x474398)                      pending +70, manager +4C/+54) = v1011 §2.2。
                                                                                                    現行 app に対応構造体なし (NIFControllerManager は NIF 内用)。
S4   再生要求 (group ID / 名前 / pending idle)      AnimController 5 スロットへの配置と優先順位      0x477B60 (packed word)、0x474530 (即時/遷移分岐)、0x5107A0 (PlayGroup/
                                                     (IDLE low7 の 5/6→5/3 補正含む)                 name 経路)。5 スロットは biped 16 スロット表 0xB06588/0xB06574 と
                                                                                                    非紐づけ (v1011 §2.2)。biped スロットは装着/骨格側で別物。
S5   seq / 遷移時間 / weight                        アクティブ化 (seq+0x44=1/2/5, weight+1C,       StoreTargets (0x6C9590): palette NodeName offset → node lookup
                                                    manager active 配列)、クロスフェード、           (v405: NiDefaultAVObjectPalette のハッシュ lookup)、0xFFFF→なし、
                                                    StoreTargets による target controller 解決        Bip01→Bip02 fallback、propertyType の子照合、5 識別子。
                                                                                                    クロスフェード時間は Blend:+0x21 最大/30.0 (下限 0.01)、
                                                                                                    __TempBlendSequence__ 生成 (0x6C5860) と 0x6C9D30 は未確定 (v1011 §5)。
S6   絶対時刻 (manager Update 引数)                  毎フレームの seq 状態遷移と重みランプ           0x6C4200→0x6CA950→0x6C5FC0。KF Frequency (+0x28) で時間前進、
                                                     (INACTIVE/ANIMATING/EASEIN/EASEOUT/              CycleType (+0x24) 0=ラップ else クランプ、+0x38 累積時間。
                                                     TRANSSOURCE/TRANSDEST/MORPHSOURCE)              上流から渡される絶対時刻の生成源は未確認 (v1011 §5)。
S7   seq weight × ramp/ease/phase                   各 blend unit の weight +4 / ease +10 /         0x6C6DC0。BlendInterpolator unit 配列 (+0x14, stride 0x18)、
                                                     phase +0x14 と cache リセット                     priority +0xC、weight +4、ease +10、phase +14、flags bit2。
                                                                                                    priority の min/max (+0x10/+0x11) と flags bit0/1/2、threshold
                                                                                                    +0x1C の初期化元は未確認 (v1011 §5)。
S8   unit 群 / normalized weight                    正規化 weight +8 → Transform/Float 合成          0x6CC5C0(AddInterpolator), 0x6CD0F0(正規化: priority 高/低群、
                                                                                                     maxEase、denom、threshold、OnlyUseHighestWeight)、0x6CC900(2 体)、
                                                                                                     0x6CC3A0/0x6CBEE0(評価と合成)。KF Priority byte (+0xD) の実効差
                                                                                                     と unit priority 写像は未確定 (v927:v295, v945)。
S9   normalized Transform / Float                   骨格 NiNode の TRS と morph float へ適用        0x6CCBC0 (unit vtable+0x38)。ターゲットは KF のターゲット名で
                                                                                                    骨格ノード名照合 (v405; v1011 §2.2)。morph は "Bow:0" 等の
                                                                                                     FloatInterpolator ターゲット (v927:v187)。
                                                                                                    既存: Skeleton::setBoneLocalTransform/update、SkinnedMesh 描画。
S10  action times / Sound・Enum 表 / slot 時刻       スロット遷移・Sound/Enum 発火・root motion 速度   TESAnimGroup +0xC/+10 action times (0x51AE20)、+0x24/+0x28
                                                     (0x476D10 / 0x51AF70 / 0x4723A0)                 Sound/Enum 表、slot action index (+48)、actor+0xBC 速度。
                                                                                                    既存: AnimationPlayer textkey→EventBus のみ。
```

---

## 3. 既存資産と再利用可否（要点）

- Rust `nif-core` は KF のヘッダ/ブロック walk、`parse_controller_sequence`、`parse_string_palette`、`parse_keyframe_data`、`parse_float_data`、`parse_pos_data`、`resolve_controller_references` を持つ（`rust/crates/nif-core/src/lib.rs:538-580,725-742`）。ただし FFI 公開は manager/sequence/keyframe_data(先頭 1 個)/float_data/pos_data までで、**string palette と block 単位 keyframe 配列、interpolator 値は FFI を通っていない**。C++ `NIFParser` の `parseNi*` のうち keyframe/textkey/transform/resolve は stub のまま（`nif_parser.cpp:622-642`）。[確定(ソース)]
- Rust `resolve_controller_references` は `block.target_node_index`（既定 0）をそのまま `resolved_bone_index` に写すが、`target_node_index` を書く reader は無く（`rust/crates/nif-core/src/lib.rs:714-742`、RE #145 未解決）。v405 も StoreTargets は `resolved_bone_index` を書かないと裁定している。**骨格結合に `resolvedBoneIndex` を当てにしない**。KF ターゲット名（palette offset）→骨格ノード名の名前解決を実装単位 S5 に置く。[確定(命令)] [確定(ソース)]
- KF `NiTextKeyExtraData` の Rust 読みは `readStringRef` 相当の placeholder を返す（`nif_ffi.h:424-434`、`block.rs:1570-1592`）。実ファイルには `start`/`end` 等の文字列が存在する（v927:v180、`_male/idle.kf` の regex 実測で `start`,`end` を確認）。S10 のテキストキー文字列を使う段では実際の文字列解決が必要。[確定(ソース)] [確定(データ)] [未確定: 原典の解決手順]
- `NiBSplineCompTransformInterpolator` の評価式（compact spline 値から TRS を作る式）は v927 にレイアウトはあるが評価本体は未展開（v1011 §5 の known_out_of_corpus）。線形/slerp で代用した値を「原典一致」と書かない。最小受入は可視の骨格運動の確認に留め、原典一致の判定は別途評価式確定後に行う。[部分確定]
- 既存 `Skeleton::buildFromNIF` は `skinData.boneData` の添字 i に `nodes[i]` の名前・parent を対応付ける（`skeleton.cpp:31-85`）。`skinInstance.boneNodeIndices` を参照していないため、KF ターゲット名で bone を引く前にこの対応の正しさを実データ（例: `_male/skeleton.nif` の bone 名と `Bip01` 階層）で確認する必要がある。[確定(ソース)] [未確定: 実データでの対応検証]

---

## 4. 最小受入単位（提案）

### U1（最初の「動いた」）: 既存スキンドアクター 1 体の Idle.KF 単独再生

- 目的: S0+S1+S5(名前解決のみ)+S6(単一 seq)+S9(骨格適用·スキン描画) の最小鎖を通す。S2/S3/S4/S7/S8/S10 とブレンドは含めない。
- 検証アクター: 既存 `testNifs[1]` の `meshes/creatures/horse/horse.nif`（`renderer.cpp:4444-4464` で `loadActor` される既存経路）。NIF は `NiSkinInstance/NiSkinData/NiSkinPartition` と `NiNode` 41 個を含む（`tools/BSAFileExtractor/extracted/meshes/creatures/horse/horse.nif`、`docs/evidence/corpus_sweep/all.tsv:3926`）。`WorldLoader::loadActor` が SkinnedMesh と Skeleton を作る既存経路に乗る。[確定(データ)]
- 対象 KF: `meshes/creatures/horse/idle.kf`（same-directory 規約 `<MODL dir>/Idle.KF`）。実測: version `0x14000004`、block0 `NiControllerSequence`、seq 名 `Idle`、ncb=127、weight=1.0、cycle=0（ループ）、freq=1.0、start=0.0、stop=3.3333335、accum root `Bip02`、palette ref=2。block 型は NiTransformInterpolator 102 / NiBSplineCompTransformInterpolator 20 / NiFloatInterpolator 5 / NiTransformData 27 等。[確定(データ)]
- 確認ログ条件（logcat タグ例: `AnimKF`, `AnimationPlayer`, `WorldLoader`）:
  1. `loadFileData` が `meshes/creatures/horse/idle.kf` を BSA/loose から読み、`KF loaded path=... bytes=59433 seq=Idle blocks=127 stop=3.333333` に一致する行が出る。
  2. target 解決ログが `targets resolved=N/127 unresolved=M` を出し、`Bip01`→`Bip02` の fallback と `0xFFFF` 未設定 offset のスキップを区別して数える。N>0、解決した名前のうち少なくとも 1 つが `skeleton` の bone に一致する。
  3. `AnimationPlayer::update` で `seq=Idle time=...` が複数フレーム出力され、時間が 3.3333 で wrap する（cycle=0）。
  4. 骨格の非 bind-pose 変化: 少なくとも 1 つの bone の `worldTransform` が bind pose から非零差（ログで bone 名と delta を出力）。
- 確認スクリーンショット条件（実機、1280x960 / 240dpi / rotation 1 固定はプロジェクト既定）:
  - 同一カメラ・同一アクター・同一解像度で `t0`（KF 開始直後）と `t1`（t0 から ~0.8s 後）の 2 枚を撮る。horse の画面 bounding box 内で画素差分（グレー／アルファ含む）が 0 でないこと。before は KF 適用前（bind pose）または `AnimationPlayer` 更新停止状態で撮る。スクリーンショットは `docs/evidence/<ticket>/` に保存し、判定は目視とピクセル差分の数値で行う。
  - 既存 `testNifs[1]` は world 座標 (5,0,-15) 固定で、プレイヤー初期位置と地形高さ次第で画面外/地下になり得る（`renderer.cpp:4444-4465`、docs/evidence/293/README.md:92 の初期スポーン実測例）。撮影条件は「検証時はテストアクターをカメラ前に配置（既存テスト配置の座標をプレイヤー面前へ移すか、デバッグカメラで撮る）」とし、座標は証拠に残す。この配置が変わる場合は before/after を同一条件で取り直す。
- 否定条件: KF が読めない、target 0 件、時間が進まない、骨格差分 0、2 枚のスクリーンショット差分 0 のいずれかなら未達成。

### U2（NPC の可視検証）: M'aiq 0x000C47EC の Idle（次段）

- 検証 NPC: NPC_ `0x000C47EC`（M'aiq the Liar、base Oblivion.esm）。MODL = `Characters\_Male\SkeletonBeast.NIF`、KFFZ 0 件。既定 idle はモデルディレクトリ規約の `meshes\characters\_male\idle.kf`（seq 名 `Idle`、ncb=75、cycle=0、freq=1.0、start=0.0、stop=6.0、accum root `Bip01`、weight=1.0）。walk 例は同ディレクトリ `walkforward.kf`（seq 名 `Forward`、ncb=73、cycle=0、freq=1.0、stop=1.0、accum root `Bip01`）。実ファイルは `tools/BSAFileExtractor/extracted/meshes/characters/_male/` に存在。[確定(データ)]（ESM 値は v927 陰性対照 A、`_male` の stop/ncb は本メモの実測）
- 前提となる欠落: NPC は現在 `NpcManager` の bind-pose `bodyMeshes`/`facegenHeadMesh` 描画のみ（`renderer.cpp:5751-5764,7751-7880`）で skeleton/animator を持たない。M'aiq の body/head を骨格に結び付けて SkinnedMesh として描く経路（または NPC 用の骨格駆動描画）が別途必要。U1 の後に実装し、Sheogorath `0x00013640`（KFFZ 3: `Forward_SheogorathWithCane.kf` / `TurnLeft_SheogorathWithCane.kf` / `TurnRight_SheogorathWithCane.kf`、SpecialAnims 上書き）は後段。
- ログ/スクリーン条件は U1 と同じ（KF 名・seq 名・target 解決数・bone 差分・2 フレーム差分）。NPC の位置は ESM ACHR の実測位置を証拠に残し、到達できなければ `moverel` / テレポートで移動する。

---

## 5. 保留・未確定（最小受入に組み込まない）

- **ブレンドの重み経路（S5 crossfade / S7 / S8）は未確定**: `0x6C5860` の `__TempBlendSequence__` の重み配分式、`0x6C9D30` の引数意味（v1011 §5）、BlendInterpolator flags +0xC bit0/1/2・threshold +0x1C・priority の初期化元（v1011 §5）、KF Priority byte (+0xD) と unit priority の写像（v927:v295; v945:206）は未確認。**これらを確定するまで複数シーケンスの混ぜ合わせを計画の前提に置かない**。`AnimationPlayer::update` の `blendWeight` は現在適用にも使われていないことを明記する。
- **絶対時刻源**: manager Update (0x6C4200) を呼ぶ上位コールサイトと時刻の生成源は未確認（v1011 §5）。U1 は `AnimationPlayer::update(deltaTime)` の相対時間で可視運動を確認する範囲に留め、原典の時刻契約とは分離する。
- **KF 内 interpolator 評価式**: NiBSplineCompTransformInterpolator / NiFloatInterpolator の評価本体は未展開（v1011 §5、v927）。U1 は骨格の可視運動と時間/ループの確認に限り、原典一致の数値判定は評価式確定後に行う。
- **KF ターゲット解決の最終形**: v405 は StoreTargets が `NiDefaultAVObjectPalette` lookup でノードを引き、propertyType の子照合と controller 選択を行うとする。U1 は transform トラックの「ノード名一致」のみを最小範囲とし、controller ID / propertyType / morph（NiGeomMorpherController）は段階追加する。`resolvedBoneIndex` は使わない（v405）。
- **テキストキー文字列**: Rust の text key 値は placeholder（nif_ffi.h:424-434）。S10 の action/Sound/Enum には実文字列と TESAnimGroup 表の照合が必要。
- **43 グループ表と biped 16 スロットの非混同**: 0xB102E0 の 43 行・+0x08 は AnimController の 5 スロット（5→0, 6→3 正規化）であり、`0xB06588` の biped 16 スロット名表・`0xB06574` の body local→biped slot とは非紐づけ（v1011 §2.2）。骨格トラックの結び付きは KF ターゲット名→骨格ノード名（StoreTargets、v405）で行い、biped スロット表を骨格結合に使わない。装着/表示スロットの話と混ぜない。
- **app 側の追加確認事項**: (1) `Skeleton::buildFromNIF` の bone 添字↔NiNode 名対応（`skinInstance.boneNodeIndices` 未使用、skeleton.cpp:56-68）を実データで検証する。(2) `NIFControllerSequence.textKeys` の実文字列、`sequence.frequency`/`loop` を `AnimationPlayer::update` が使っていない件（animation_player.cpp:307-313）。(3) `AnimationPlayer::buildTracks` が `resolvedBoneIndex>=0` と `cb.clip.keyframes` を要求する件（106-129）。(4) NPC 用の SkinnedMesh 経路が未整備（§1.1）。

---

## 6. 停止条件の該当有無

- app の対応状況が読み取れるか: **読み取れる**（§1 に path:line 付きで列挙）。
- 最小受入単位が撮影かログで判定できるか: **判定できる**（U1 のログ 4 条件と 2 フレーム画素差分条件、U2 も同型）。
- ブレンドの重み経路が未確定のまま計画に組み込まれていないか: **組み込んでいない**（§4 は単一シーケンスのみ。S5 crossfade/S7/S8 は §5 の未確定として分離）。
- 該当: **なし**。ただし §5 の未確定（Blend 重み配分、絶対時刻源、interpolator 評価式、テキストキー実文字列）は実装時に追加 RE が必要。

---

## 7. 実行した主なコマンド（read-only）

```text
# app 現状の読取・grep（例）
rg -n "NIFControllerSequence|KFM|resolvedBoneIndex|AnimationPlayer|animator" app/src/main/cpp
rg -n "parseNiKeyframeData|resolveControllerReferences|parseNiControllerManager" app/src/main/cpp
nl -ba app/src/main/cpp/animation/animation_player.cpp | sed -n '100,132p'
nl -ba app/src/main/cpp/animation/animation_player.cpp | sed -n '277,352p'
nl -ba app/src/main/cpp/assets/nif_parser.cpp | sed -n '585,650p'

# KF/NIF 実ファイルのヘッダ・block0 実測（Python、repo 外の抽出物を読むだけ）
python3 - <<'PY'  # tools/BSAFileExtractor/extracted/meshes/creatures/horse/idle.kf 等を
...             # version 0x14000004, seq 名, ncb, weight, cycle, freq, start/stop, accum root を読取
PY

# 出力検査
python3 scripts/precheck.py tmp/re/v1019_animation_design.md
```
