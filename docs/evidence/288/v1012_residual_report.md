# #288 v1012 残段（S2 / S6 / S7 / head[1..8]）実装記録

計測日: 2026-12-20。正典: `tmp/re/v1012_facegen_stages.md`、`tmp/re/v1002_facegen_remaining.md`、`tmp/re/v1004_facegen_residual_ab.md`、`tmp/re/v1007_288_design.md`、`tmp/re/v1018_blockbc_verdict.md`。
ベース: `cbd387f5`（worktree branch `288-facegen-residual`）。host 実行環境: `OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data"`。

## 実装内容（v1012 との接続）

- S2: `character/facegen_sictl.{h,cpp}`
  - `FRCTL001` の header + group0/1/2（50/30/50、56/26/33 行）を parse し、tail 314,160 B は読まない（v1018）。
  - `resolveShapeClamp`: UI 0xfae 一致は RACE+0xa4(UNAM) か 3.0、不一致は RACE+0xa0(PNAM) か 5.0（v942 §2.1）。
  - `sliderTargetValue`: Shape `S*(2u0-1)`、Tone `20u0-10`。
  - `applySictlSliderUpdate`: `k=selector*2`（0=FGGS 50、2=FGTS 50）、`c=w·x`、`x += (t-c)w`、`x_1`(FGGA) 不変、delta ブロック（BlockB 相当）を返す。
  - 既存 RACE FGGS/FGGA/FGTS の f32 化（`FaceGenRACE` -> `RaceData::fggs/fgga/fgts`、`combineRaceAndNpc`）と `FaceGenCoefficients` へ接続。
- S6: `character/facegen_sidecar.{h,cpp}`
  - EGT parse を 3 チャンネル平面（mode-major / ch / row-major）へ修正。
  - `applyEgt`: face 経路先頭 30 モード clamp、`ftol(x2*256)`、`ftol(scale*256)`、i32 累積、`/65536`、clamp -255..255 → floor → `(+255)*0.5` → trunc の RGBA8 出力。
  - `faceDdsPath`: head[0] ICON の拡張子を剥がし `Textures\%s%c%d.dds`（M/F、0..100、10 単位 fallback）を解決。
- S7: `character/facegen_sidecar.{h,cpp}`
  - TRI の Md（label + scale + V s16×3、float3 化）と Ms（label + L + VtxIdxList + 累積 sourceVertexStart=V+ΣL）を parse。
  - `FaceGenAnimationWeights`（expression 13 / modifier 17 / phoneme 16 / custom 1）と `applyTriMorphs`。0<w<=1 のみ適用、Md は差分加算、Ms は `(target-sourceBase)*w` 加算、同名 label は Ms 優先。呼出順は 0x55d1b0 の phoneme→expression→modifier→custom。EGM/EGT は参照しない。
- head[1..8]: `character/facegen_head.{h,cpp}`、`game/npc.{h}`、`game/npc_manager.cpp`、`engine/renderer.cpp`
  - RACE head 9 スロット（`RaceData::headParts[0..8]` の INDX+MODL+ICON）から spec を構築。slot1/2 は性別で選択（male=slot1 / female=slot2）、slot7/8 は ICON 欠落時 `Textures\Characters\Eyes\EyeDefault.dds`。
  - `loadNpcHeadPart`: スロット別 NIF を clone し、その NIF のサイドカー（.egm/.egt/.tri）をロードして EGM を適用。head 9 の容器側（既存 S4 経路）は維持。
  - `Renderer::render` / `Renderer::renderNpcMeshes` のみ変更: スロット別ロード・描画、S7 の per-frame 適用（animData 重みが非 0 のとき base から再適用）。

## 受入（実データ・既知期待値 ±1e-4）

コマンド（worktree 内）:

```bash
OBLIVION_RUST_SKIP_BUILD=1 \
OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
OBLIVION_ALLOW_WSL=1 \
OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
HOST_ARTIFACTS_DIR=/tmp/opencode/288_res_final \
OBLIVION_HOST_JOBS=6 bash tools/host_tests/run_host_tests.sh
```

結果（`v1012_residual_host_tests_final.log`）:

```text
FaceGen Sidecar Test Results
Total: 139 | Pass: 139 | Fail: 0
--- SUITE RESULT: FaceGenSidecarTests PASSED ---
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

段ごとの実測期待値（テストで固定）:

```text
S2 Shape control0 u0=1.0 (Khajiit clamp default 3.0):
  Vajhira RACE+NPC+shape v0 = [-0.1399886, 0.1776958, 0.1551480] ±1e-4
  before (input dropped)     = [-0.140104, 0.164535, 0.136399]（既存値）
  EGM delta (BlockB) 再適用と full recompute の最大差 < 1e-3
S2 Tone control0 u0=0.75 (t=5.0) + Khajiit EGT:
  pixel 29576 before = [130,130,132] -> after = [116,119,122]（exact）
S6 Imperial EGT planar first bytes = 80 / 93 / 109
  zero coeff RGB = 127,127,127（alpha 0）
  x2[0]=1 pixel0 = [136,137,139]、last pixel = [135,137,139]
  x2[30]=1 は zero と完全一致（face 30 モード clamp）
S7 Imperial TRI: Md=36/Ms=6、Ms[0]=BlinkLeft L=34 start=1275 idx0=728、ΣL=461
  expression(5=DispAnger1) w=0.5 v0 = [-7.9055835e-05,-0.0010830649,-0.0008221807]
  modifier(0=BlinkLeft) w=0.5 vertex728 = [-2.9876672,8.6584268,6.2442765]
head[1]=EarsKhajiit (EGM V=594) Vajhira v0 = [0.4278991,-0.8112081,0.1364566]
head[2] は male で inactive、slot0..8 の各サイドカー有無を実 BSA で確認
```

## 陰性対照（独立に production code を一時改変して実測、復元済み）

1. 入力落とし（S2 delta=0 / S6 EGT coeff 無視 / S7 weight 無視 / head[1..8] sidecar ロード無効）:
   - `v1012_residual_negative_control_input_drop.log`: `Total: 139 | Pass: 113 | Fail: 26`
   - 例: `S2 shape EGM v0 displacement known (-0.140104,0.164538,0.136399)`（before のまま）、`S7 expression v0 displacement known (0.000000,...)`、`S6 EGT rebuild ... (127,127,127)`、`head slot 0..8` 失敗。
   - 復元後: `v1012_residual_baseline_restored_after_input_drop.log` = `139/139 Pass`。
2. 変位未適用（`applyEgm` / `applyTriMorphs` を頂点未変更で返す）:
   - `v1012_residual_negative_control_no_displacement.log`: `Total: 139 | Pass: 120 | Fail: 19`
   - 例: `Vajhira v0 displacement RACE+NPC (0.000000,0.000000,0.000000)`、`S2 shape EGM v0 displacement known (0.000000,...)`、`head[1] Ears EGM v0 displacement known (0.000000,...)`、`S7 expression v0 displacement known (0.000000,...)`（いずれも before/base と一致）。
   - 復元後: `v1012_residual_baseline_restored_final.log` = `139/139 Pass`。

## precheck

```text
$ python3 scripts/precheck.py
WARN: 共用ファイル: renderer.cpp — 触った関数をコミット本文に書いたか確認
precheck: OK (1 warning(s))
```

変更した `renderer.cpp` の関数: `Renderer::render` / `Renderer::renderNpcMeshes`（chargen 系には未接触）。`v1012_residual_precheck.log`。

## 未確認 / 残差

- 実機受入は未実施（端末未接続）。Android NDK ビルドは本ブランチで未実行（host のみ）。
- S2 の UI スライダ結線（`race_sex_panel*` / chargen 経路）は禁止レーンのため未接触。純関数のみ実装。
- S6 の EGT 出力は RGB8 相当の純関数までで、GPU テクスチャ生成・NPC シェーダへのマテリアル結線は行っていない（4 番目 alpha は v1012 の「書き込まれない」に従い 0）。faceDDS の `%d` age は BlockA 由来の値が未供給。
- S7 の animData list 投入 API の外部呼出元は v1004/v1012 の [部分確定] のまま。`0x55c900` の修飾 8/11・9/10 連動も [部分確定] のため未実装（C 配列 index をそのまま適用）。
- head[0] の LOD `_50.NIF`（`param+0xc0` 上位条件 [未確定]）は不使用。head[1..8] のボーン/アタッチ行列/描画順は範囲外（同一 NPC modelMatrix で描画）。
