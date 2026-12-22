# #343（#C）スポーン NPC の待機アニメーションが再生されない（T ポーズ）修正（device: emulator、2026-12-21）

- 環境: `emulator-5554`（`Pixel_API34` / x86_64 / `wm size` 1920x1200 / density 240 / rotation 0）。実機 `G0011K0602760BPN` は `adb devices` に表示されていたが未使用（実機受入の代替ではない）。
- 対象ブランチ: `343-npc-idle`（`#342` の `669ba8ed` 上）。
- APK（最終）: `app/build/intermediates/apk/debug/app-debug.apk`（md5 `34fa201aeeb0cc80105ec5d6d74f8cfe`、141,922,736 B、sha256 `a51af14a3296ac621b75f826d7f6ea2be96a72b962e6fa32ed6a3ec7ad61a489`）。
  - ビルド: `gradlew.bat :app:assembleDebug -Pandroid.injected.build.abi=x86_64 -Poblivion.rust.dir=C:/Users/hiroki.kogarumai/Oblivion_wt_341/rust -Poblivion.rust.offline=true --console=plain` → `BUILD SUCCESSFUL in 6m 5s`（verifier 指摘の `AnimationPlayer::sampleTrack` fallback 修正後の最終ビルド）。
  - install: `adb -s emulator-5554 install -r -t <app-debug.apk>` → `Success`。端末側 `base.apk` md5 も `34fa201aeeb0cc80105ec5d6d74f8cfe`（`38_idle_animation_fix_env.txt`）。

## 原因

- スポーン NPC は `NpcManager` の `bodyMeshes` / `facegenHeadParts` を bind-pose のまま `Renderer::renderNpcMeshes()` で描画しており、`NPC` 構造体に skeleton / AnimationPlayer が無かった。
- `AnimationSubscriber::updateNpcAnimations` は `worldLoader->getEntityByNpcId(npcId)` を引くが、スポーン NPC は `npcToEntityMap` に登録されていない（`loadActorForNpc` 未呼出）ため常に null。
- `NIFParser::parseKFData` は `NiBSplineCompTransformInterpolator` を評価せず、さらに `keyframeDataToClip` が translation / rotation / scale の独立キー列を時刻一致で 1 本に混ぜ、回転キーが無い時刻に既定 identity のキーを挿入していた。`idle.kf` の `Bip01 NonAccum` は rotation 124 キー / translation 181 キーの疎な組で、このため回転が identity と本来値の間で飛び、待機ポーズが崩れていた。

## 修正

- `rust/crates/nif-core` / `rust/crates/nif-ffi`:
  - 形状ごとの `NiSkinInstance` / `NiSkinData` を引く API（`parse_geometry_skin_instance_index` / `parse_skin_instance_at` / `parse_skin_data_at` と FFI）を追加。`upperbody.nif` 等の 2 形状パーツで各形状が自分の骨ウェイトを読める。
  - `NiBSplineCompTransformInterpolator` の compact カーブを復号・30Hz（2..=240 キー）でサンプルする API（`sample_bspline_comp_transform_keys` と FFI）。オフセット/倍率は `bias + raw/32767*multiplier`、開一様 3 次 B-spline を De Boor で評価。`valid_mask` で欠落チャンネルを通知。
  - 回帰テスト: shape-local skin 読み、idle.kf の compact transform サンプル（回転が単位クォータニオン、時刻単調）。C ABI check にサイズ・NO_BLOCK 契約を追加。
- `assets/nif_parser.{h,cpp}`, `assets/nif_types.h`:
  - `geometrySkinInstanceIndex` / `parseNiSkinInstanceAt` / `parseNiSkinDataAt` を追加。
  - `parseKFData`: `NiBSplineCompTransformInterpolator` を上記 API でサンプルして `cb.clip` に格納。`NIFKeyframe::validMask` を追加。
  - `keyframeDataToClip`: 独立した translation / rotation / scale キー列を統合タイムラインで補間（回転は slerp、並進・スケールは線形）。疎な回転キーへ identity を挿入していた問題を解消。
- `animation/npc_skeleton_data.h`（新規・生成物）: `skeleton.nif` 71 ノード / `skeletonbeast.nif` 80 ノードの名前・親・ローカル TRS。
- `animation/skeleton.{h,cpp}`: `buildFromNodeDefs` を追加。
- `animation/npc_animation.{h,cpp}`（新規）: スポーン NPC 用ランタイム。
  - `idle.kf` を読み、`AnimController` へ登録して `requestPendingIdle(0, 0x0000)` で slot 0（Idle）へ配置、`AnimationPlayer::play(0, loop=true)`。
  - 各 body part / head part の形状別 `NiSkinData` を読み、頂点ごとの最大 4 ボーン重みを保持。
  - 毎フレーム `AnimationPlayer::update` → 骨格 world 行列 → `axisFix * W_cur * (B_i * S) * axisFix^-1` を重み付き合成し、NPC 専用に clone した `Mesh::setVertexPositions` を更新。
- `game/npc.h`: `npcAnimation` メンバーを追加。
- `engine/renderer.cpp`（触った関数: `Renderer::render` の NPC mesh streaming ループ）:
  - `loadNifBindPoseMesh` の結果を NPC ごとに `clone()` し、ロード済み body parts と FaceGen head part メッシュを `NpcAnimationRuntime` へ渡す。
  - プレイヤー近傍ループで `npcAnimation->update(deltaTime, aiState == AIState::IDLE)` を毎フレーム呼ぶ。
- `CMakeLists.txt` / `tools/host_tests/run_host_tests.sh`: `animation/npc_animation.cpp` を追加。
- `tests/animation_s234_tests.cpp`: `S343_NpcIdlePoseLoweredAndAdvances` を追加（idle.kf の 73 キー付きブロック、NonAccum の疎回転キー補間、待機で手が bind より 10 単位超下がること、1 秒で姿勢が変化すること）。

## 検証

### ホスト

- Rust workspace gate（`rust/` で `cargo test --offline --workspace`）: `217 passed (31 suites, 0 failed)`。追加テスト `geometry_skin_reads_follow_each_shapes_own_block` / `bspline_comp_idle_keys_decode_to_unit_quaternions` を含む。
- C ABI check（`gcc ... c_abi_check.c libnif_ffi.a`）: `nif-ffi C ABI check: all assertions passed`。
- host diagnostic（実データ `idle.kf` + `upperbody/lowerbody/hand/foot/khajiit tail/head`、変更 TU 再コンパイル）:
  - `[NpcAnim] npc=1002 idle ready ... seq=Idle blocks=75 stop=6.000 word=0x0000 slot=0 seqIndex=0`
  - `[AnimPlayer] Built 73 tracks for sequence 'Idle' (targets resolved=73/75 unresolved=2 fallback=0 empty=0)`
  - 60 フレーム後: `frame=60 changed=5377 maxDelta=61.257423`、120 フレーム後: `frame=120 changed=5377 maxDelta=61.248692`
  - 上体 X 範囲 bind `[-46.9..46.9]` → 待機 `[-20.4..19.6]`、手の Y 範囲 bind `[95.6..102.5]` → 待機 `[53.7..70.1]`（腕が下りた待機姿勢）。
  - `Bip01 NonAccum` の 2 番目キー回転 w は補間後 `0.760`（修正前は identity `1.0`）。
- verifier 指摘（既存 `world_loader` 経路の BSpline 欠落チャンネル回帰）を修正: `Bone` に rest の `bindLocalTranslation/Rotation/Scale` を保持し、`AnimationPlayer::sampleTrack` が `validMask` の欠落チャンネルを骨格 rest にフォールバック。NPC 固有の事前パッチを削除し、`S343_NpcIdlePoseLoweredAndAdvances` は `Bip01 R UpperArmTwist`（translation 欠落 track）の rest 保持も検査（`twistRestDelta < 1e-3`）。
- host runner（`OBLIVION_DATA_DIR` 実データ、`OBLIVION_HOST_JOBS=6`、最終コード）: 64 suites PASSED / 0 failed / 0 inconclusive、`HOST RUNNER: ALL GREEN`。`S343_NpcIdlePoseLoweredAndAdvances` PASS（`idle blocks=75 keyed=73 handLowered=44.51 poseDelta=1.49580 twistRestDelta=0.00000`）。抜粋は `38_idle_animation_fix_host.txt`。

### エミュレータ（`device: emulator`）

- 起動: `am start -n com.example.oblivion/.MainActivity` → ロード → タイトル → New → Done → Yes → OK → HUD。`Console command: moverel 131100 10937` 後、`Console command: moverel -250 0` / `moverel 0 -300` / `moverel 180 170` で M'aiq を正面に収める。
- ログ（`38_idle_animation_fix_log.txt`）:
  - `NPC 1002 bind-pose parts: 5/5 loaded from 5 paths`
  - `[NpcAnim] npc=1002 idle ready model=meshes/characters/_male/skeletonbeast.nif skeleton=skeletonbeast bones=80 kf=meshes/characters/_male/idle.kf bytes=25817 seq=Idle blocks=75 stop=6.000 word=0x0000 slot=0 seqIndex=0`
  - `[NpcAnim] npc=1002 part meshes/characters/_male/upperbody.nif: verts=885 shapes=2 weighted=885 unweightedShapes=0` ほか lowerbody 760 / hand 1646 / foot 440 / tail 145 / headkhajiit 1501
  - `[Renderer] NPC 1002 idle animation runtime attached parts=13 slot=0`
  - `[NpcAnim] npc=1002 aiState=IDLE slot=0 group=0x0000 slotSeq=0`
  - 周期ログで `seq=Idle time=1.000` … `6.000` → `1.000` と 6.0 秒で wrap し、`maxVertexDelta=61.2487..61.4144` を継続（最終ビルド実行）。
  - `[AnimPlayer] seq=Idle time=...` / `bone=Bip01 delta=67.4140` も継続。
- 画像:
  - 最終ビルドの証跡: `40_final_idle_pose_a.png`（ムアイクが腕を下ろした待機姿勢、頭部・胴・両腕・両脚・尻尾）と `41_final_idle_pose_b.png`（2 秒後の同カメラ）。最終ログは `seq=Idle time=1.000 ... 6.000` を複数回 wrap。 なお画像内の頭部描画は `#341` の `d027239d`（`loadNpcHeadPart` の spec コピー修正）で解消済みであり、`#343` の idle 修正によるものではない。
  - 参考（レビュー前の初回ビルド md5 `50e6a43f4180d35ae011e566df79ee7f` の同等証跡）: `38_after_fix_idle_pose_a.png` / `39_after_fix_idle_pose_b.png`。
  - 比較: 修正前 `10_maiq_body_headless_tpose.png`（頭部なし T ポーズ）、`#341` after `31_after_fix_maiq_head.png`（頭部あり T ポーズ）。本修正後は腕が体側へ下り、待機ポーズになる。

## 未確認・範囲外（正直な記録）

- `NiBSplineCompTransformInterpolator` の曲線評価は外部 NIF ツールの慣例（open uniform cubic B-spline + De Boor）に従った近似で、Oblivion 実バイナリの評価関数本体は v1019 §5 のとおり未展開。原典一致は主張しない。実データ検証として、復号した全回転キーが単位クォータニオン（norm 0.9996）になること、`Bip01 NonAccum` の疎回転キー補間で w が 0.760 を保つことを確認した。
- AI 状態は IDLE のみ idle slot へ結線。WANDER / PATROL / COMBAT 等のアニメーション切替は本修正の範囲外。
- FaceGen の補助パーツ（ears / mouth / teeth / eyes / tongue）は NIF に `NiSkinData` が無く（`weighted=0`）バインド位置のまま。idle での頭部骨の移動は 1 単位弱で、画面上の破綻は確認していないが、これら補助パーツ自体はスキニングしていない。
- 実機 `G0011K0602760BPN` での受入は未実施（`emulator-5554` のみ）。
