# #288 LT-3b: S6 EGT GPU テクスチャ結線 実装記録

計測日: 2026-12-20。正典: `tmp/re/v1012_facegen_stages.md` §4、`tmp/re/v1002_facegen_remaining.md` §2、`tmp/re/v1004_facegen_residual_ab.md`。
ベース: `18189bf8`（worktree `lt3b-facegen-s6` / branch `lt3b-facegen-s6`）。
計算部（S3 `applyEgt` / `facegen_sidecar.*`）は未変更。

## 実装内容

- 新規 `character/facegen_texture.{h,cpp}`（ホストテスト可能な GPU テクスチャ層）
  - `uploadEgtTexture(egt, textureCoefficients, out, gl)`:
    S3 `applyEgt` の出力（v1012 §4 face 経路: 先頭 30 モード clamp、3 チャンネル平面、
    i32 累積→`/65536`、RGBA8 量子化で alpha 127）を、EGT ヘッダの `width×height`
    （実データ 256×256 など固定値にせずヘッダ値を使用）の `GL_TEXTURE_2D` に
    `GL_RGBA` / `GL_UNSIGNED_BYTE` でアップロードする。min/mag は linear、wrap は
    CLAMP_TO_EDGE、mipmap 生成あり。
  - `uploadDefaultFaceTexture(out, gl)`: 未ロード時の既定テクスチャ。1×1 の不透過白
    (255,255,255,255) を 1 枚アップロードする（シェーダの RGB 乗算で従来のフラット色を保つ）。
  - `selectFaceTextureId()` / `bindFaceTexture()`: EGT テクスチャがアップロード済みなら
    それを選択、未アップロードなら既定テクスチャへフォールバックし、
    `kFaceTextureUnit=0` を有効化して `GL_TEXTURE_2D` にバインドする。
    どちらも無い場合のみ 0（シェーダでは `uUseFaceTexture=0`）。
  - GL 呼び出しは `FaceGenGlApi`（関数ポインタ）で抽象化。既定は実 GLES3
    (`defaultFaceGenGl()`)、ホストテストは記録用 fake GL を注入する。
  - シェーダ結線定数 `kFaceTextureUniform="uFaceTexture"` /
    `kUseFaceTextureUniform="uUseFaceTexture"`。
- `character/facegen_head.h`
  - `HeadPartRuntime` に `FaceGenTexture egtTexture` を追加。
- `engine/renderer.cpp`（変更関数: `Renderer::render` / `Renderer::renderNpcMeshes` /
  `Renderer::initNpcShaderCache` / `resetRendererStaticGlCaches`）
  - `Renderer::render` のスロット別 head ロード成功直後に、そのスロットの EGT サイドカーと
    NPC 係数 `textureSymmetric` から `uploadEgtTexture` を実行し、成功時は
    `facegen texture: egt=<W>x<H> id=<id> bytes=<n> path=<nif>` を、EGT 無しは
    `facegen texture: no egt path=<nif> (fallback default)` を、失敗は WARN を出す。
    アップロードした GL 名はファイルスコープの `facegenEgtTextureIds` で追跡。
  - `Renderer::renderNpcMeshes` は既定テクスチャを遅延アップロードし、NPC シェーダの
    `uFaceTexture` にユニット 0、`uUseFaceTexture` を設定。body / legacy head は既定
    テクスチャをバインドし、各 `facegenHeadParts` は `bindFaceTexture` で EGT テクスチャ
    または既定テクスチャを選択してバインドする。描画サマリログに
    `egt_tex_parts=<n> fallback_tex_parts=<n>` を追加。
  - `Renderer::initNpcShaderCache` は NPC 専用の `npcVertexSrc` / `npcFragmentSrc`
    を使用。頂点シェーダは Mesh 属性 2 の `aTexCoord` を `vTexCoord` へ渡し、フラグメント
    シェーダは `uFaceTexture` と `uUseFaceTexture` を持ち、
    `uUseFaceTexture > 0.5` のとき `baseColor.rgb *= texture(uFaceTexture, vTexCoord).rgb`
    を適用する。既定テクスチャは白なので未ロード部位の見た目は従来どおり。
  - `resetRendererStaticGlCaches` で既定テクスチャと全 EGT テクスチャを
    `gl_safe::deleteTexture`（`glIsTexture` guard）で解放し、名前をクリアする
    （#303/#313 の 0x501 対策を維持）。
- `app/src/main/cpp/CMakeLists.txt` / `tools/host_tests/run_host_tests.sh`
  - `character/facegen_texture.cpp` を APK・ホストテスト対象に追加。
- `tests/facegen_sidecar_tests.cpp`
  - 新規 12 テスト（fake GL の生成/バインド/`texImage2D` 引数・ピクセル内容を検証、
    既定 1×1 白テクスチャ、未アップロード EGT の既定フォールバック選択とバインド、
    アップロード済み EGT 優先、EGT ヘッダ寸法反映（4×2 合成）、実 Imperial EGT
    256×256 の `applyEgt` 一致（pixel0 136/137/139/127）、GL 形式 RGBA/UNSIGNED_BYTE、
    ミップマップ/パラメータ、0 次元 EGT の拒否）。
  - `FaceGenSidecarTests` は既存 156 件 + 12 件 = **168 件**。

## 検証（実行コマンドと結果）

ホスト実行環境:
`OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust OBLIVION_ALLOW_WSL=1 OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" OBLIVION_HOST_JOBS=6 bash tools/host_tests/run_host_tests.sh`

### ベースライン / 復元後フルスイート

- ベースライン（実装直後、`lt3b_host_tests_baseline.log`）:
  `FaceGenSidecarTests: Total: 168 | Pass: 168 | Fail: 0`、
  `=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`、
  `RaceSexPanelTests: Total: 167 | Pass: 167 | Fail: 0`。
- 復元後フルスイート（陰性対照の一時改変を戻した後、`lt3b_host_tests_restored.log`）:
  `FaceGenSidecarTests: Total: 168 | Pass: 168 | Fail: 0`、
  `=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`、
  `RaceSexPanelTests: Total: 167 | Pass: 167 | Fail: 0`。
- 復元後 focused runner（`lt3b_focused_restored.log`）:
  `Total: 168 | Pass: 168 | Fail: 0`。

### 陰性対照 2 種（production code を一時改変 → 実測 → 復元）

1. **テクスチャ未読**（`uploadEgtTexture` の先頭で `return false;`、一時改変後に復元）:
   - `lt3b_negative_control_no_texture.log`: `Total: 168 | Pass: 163 | Fail: 5`
   - 失敗: `S6 GPU EGT upload uses EGT header dimensions 4x2 (0x0)` /
     `S6 GPU EGT upload 256x256 RGBA8 matches applyEgt (0x0)` /
     `S6 GPU EGT upload GL width/height/format RGBA8 (0x0)` /
     `S6 GPU loaded EGT preferred over fallback` /
     `S6 GPU shader bind uses loaded EGT on unit 0`。
2. **フォールバック無効**（`selectFaceTextureId` から既定テクスチャ選択を除去し、
   未アップロード時は 0 を返すよう一時改変後に復元）:
   - `lt3b_negative_control_no_fallback.log`: `Total: 168 | Pass: 166 | Fail: 2`
   - 失敗: `S6 GPU fallback selects default when EGT unloaded` /
     `S6 GPU fallback binds default on shader unit 0`。
- 復元後はソースに `NEGATIVE_CONTROL` マーカーなし、focused/full とも 168/168 ALL GREEN。

### 静的検査・差分

- `python3 scripts/precheck.py <変更・追加ファイル>` → `precheck: OK`（`lt3b_precheck.log`）
- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (8 device-only TU(s))`（`lt3b_syntax_check_ui.log`）
- `git diff --check` → exit 0（`lt3b_diff_check.log`）

### エミュレータ（#313 計測手順、emulator-5554）

- 端末: `emulator-5554` / `sdk_gphone64_x86_64` / Android 14 / x86_64、接続確認済み。
- 画面条件: `wm size` 1920x1200、`wm density` 240、`user_rotation` 0、
  `accelerometer_rotation` 0（検証中に emulator 再起動で 1 に戻ったため終了時に 0 へ復元）、
  `hide_error_dialogs` 1。一次資料: `lt3b_emulator/00_env_before.txt` / `00_env_after.txt`。
- APK: `tmp_lt3b_build/app/build/intermediates/apk/debug/app-debug.apk`
  （x86_64、size 134092067、md5 `1000dd27efc53f2fdbdfd1af2929c56c`）。
  端末 `base.apk` の md5 と一致（`lt3b_emulator/01_build_info.txt` / `02_install.txt`）。
- 手順: `am force-stop` → `logcat -c` → `am start .MainActivity` → `InitDeferred complete: 18 job(s)`
  を待って `startup.log` を取得。以降 `logcat -c` → `wm size 640x360` → `onSurfaceCreated returned`
  を待って `trans1_640x360.log`、`wm size 1920x1200` → `trans2_1920x1200.log`、
  `wm size 640x360` → `trans3_640x360.log`、`wm size reset` → `trans4_1920x1200.log`。
- 結果（`lt3b_emulator/scan_summary.txt`）:
  - 5 本すべてで **`0x501`=0 / `GL error`=0**、アプリ PID **1989** は全 transition で生存。
  - `ANR in com.example.oblivion`=0、アプリ由来の `Fatal signal` / `FATAL EXCEPTION`=0。
  - エミュレータ環境側の無関係なシステムアプリの ANR（com.android.phone 6、
    gms.persistent 4、systemui 2、`com.android.as` 2、messaging:rcs 2 他）と
    `droid.bluetooth` の Fatal signal 6 4 件が混在した（起動直後の boot storm / 負荷由来。
    アプリのログ・PID には該当なし）。そのため system-wide の ANR=0 は成立していない。
  - `onSurfaceCreated/Changed` は全 transition で記録（transition は 640x360 と 1920x1200 の往復）。
- 制限: `adb exec-out screencap` は timeout 30s でブロックしたためスクリーンショット・画素比較は
  取得していない（#313 README 記載の長時間稼働 emulator の既知事象）。0x501 のログ検査は上記のとおり実施。

## 停止条件の判定

- テクスチャ結線で 0x501 再発: **該当なし**（emulator full log 5 本で 0x501=0 / GL error=0）。
- 寸法が v1002 と食い違う: **該当なし**（実 Imperial EGT 256×256、EGT ヘッダ寸法駆動をテストで固定）。
- 既存 FaceGen テスト回帰: **該当なし**（168/168、full suite ALL GREEN）。
- 陰性対照が効かない: **該当なし**（未読 5 fail / フォールバック無効 2 fail、復元後 green）。

## 未確認・残課題

- **実機 `G0011K0602760BPN` は未接続**のため、実機での 0x501 再発確認・画面確認は未実施。
  本記録のエミュレータ確認は実機受入の代替にしない。
- エミュレータ実行はタイトル/起動直後の状態で resize を行ったため、ワールド内 NPC 描画による
  `facegen texture: egt=...` ログおよび EGT テクスチャ使用描画は未観測。EGT テクスチャの
  upload / fallback / shader bind はホストテスト（fake GL）と実データテストで検証。
- 原作の EGT テクスチャの最終マテリアル/シェーダスロットは v1012 §6 のとおり [部分確定]。
  本実装は EGT RGBA8 テクスチャを NPC シェーダの RGB 乗算として参照し、未ロード時は
  1×1 白の既定テクスチャへフォールバックする（見た目の最終一致までは未確認）。
- chargen の Tone スライダ変更時の EGT GPU テクスチャ再構築は、chargen プレビュー描画先が
  現行 app に無いため未結線（S2 は係数/ログまで、LT-3a の記載どおり）。
- エミュレータ環境は再起動直後のシステムアプリ ANR / bluetooth crash / 高負荷があり、
  surface callback の 2 秒予算評価には使っていない（本作業の判定は 0x501 とプロセス生存のみ）。
