# #288 S7 modifier split/skip（実装単位、2027-01-01）

- 対象: `#288` の S7 修飾適用。canon `tmp/re/v1046_facegen_residuals.md` §2.3（`54F5E0`/`55C900`）。
- 実装: `app/src/main/cpp/character/facegen_sidecar.cpp` `applyTriMorphs` の modifier カテゴリ。
  - LookDown(8)=max(0,w8-w11) / LookUp(11)=max(0,w11-w8)
  - LookLeft(9)=max(0,w9-w10) / LookRight(10)=max(0,w10-w9)
  - HeadPitch/HeadRoll/HeadYaw (14..16) は skip（=0）
  - SquintLeft/Right (12,13) と 0..7 は通常適用のまま
- テスト: `app/src/main/cpp/tests/facegen_sidecar_tests.cpp`
  - 実 Imperial TRI: LookDown 0.6 - LookUp 0.2 == LookDown 0.4（0.6 単独と異なる）
  - 合成 TRI: LookLeft 0.2 - LookRight 0.6 == LookRight 0.4
  - 合成 TRI（HeadPitch/Roll/Yaw の Md delta 入り）: modifier[14..16]=1.0 で out==base（旧実装なら FAIL する陰性対照）
  - 合成 TRI: SquintLeft 12 は通常適用（+0.5）
  - 既存 BlinkLeft 728 期待値・DispAnger1 回帰なし
- 検証: 実 Oblivion データ host `HOST RUNNER: ALL GREEN`、`FaceGenSidecarTests 173/173`
  （ログ `/tmp/opencode/host_288_s7c.log` / `/mnt/d/Oblivion_work/host_art/288/host_logs/host_tests-20270101-024257-633567.log`）。
  `precheck: OK`、`git diff --check` clean。verifier 2 回（初回 REJECT: skip テストが実 TRI に Head* が無く陰性対照にならない → 合成 TRI 化で APPROVE）。
- 未確認・対象外: ゲーム中の外部アニメ重み供給は未実装（0 のまま）なので実機/emulator の見た目変化なし。
  14..16 skip が別経路（頭部ノード変換等）で使われないかは未確認（v1046 残点）。`_50.NIF` LOD は到達不能、BSNiNodeBiped 手続き生成は不要（v1046 §4/§5）。
