# #313 陰性対照（実経路・実 GL/エミュレータ 0x501・画面差分、2026-12-20）

前回 verifier REJECT（条件 6: 陰性対照が `FakeGl` の単体テストと scheduler の
`sleep_for` のみで、実経路・実 GL/エミュレータ 0x501・画面差分の証跡が無い）への
追加実測。すべて一時ビルド（リポジトリ外 `C:/Users/hiroki.kogarumai/tmp_head_build`
に patch を適用）で取得し、**patch・APK は commit していない**。commit 済みソースは
遅延有効・`glIs*` guard 有効のまま（guard 監査は `../guard_audit.log`）。

## 1. 実経路の遅延 off 陰性対照（NC1）

- patch: `nc1_deferral_off_and_broken_draw.patch`
- APK: md5 `5aa19e52adccdbbf596bf314fe6bb1ec` / size 133926435（`build_info.txt`）
- 内容: `Renderer::initSync()` 末尾で 18 startup job を同期ドレイン
  （`while (deferredInitNext_ < deferredInitJobs_.size()) runNextDeferredInitJob();`）。
  併せて画面差分の陰性対照用に `Renderer::render()` 先頭で default framebuffer を
  magenta に clear して return（描画欠け注入）。2 つは別関数・別段階で、時間計測は
  `initSync()` 側、画素比較は `render()` 側で互いに干渉しない。
- 実測（`emulator-5554`、`nc1_deferral_off.log`、full logcat）:
  - `12-19 16:17:51.419 I/Renderer(22312): NEGATIVE_CONTROL_NC1: startup deferral disabled; 18 job(s) drained synchronously`
  - `12-19 16:17:51.420 I/Renderer(22312): InitSync completed sync essentials in 5751.6 ms; deferred jobs=18 (FBO/RBO + essential shaders ready; cap=1 job/frame)`
  - `12-19 16:17:51.423 I/GameRenderer(22312): onSurfaceCreated returned in 5772 ms (target < 2000 ms)`
  - `12-19 16:17:51.461 I/GameRenderer(22312): first draw frame after surface change returned in 5810 ms (target < 2000 ms, budget=OVER)`
  - 18 job の個別時間も full log に残る（job 1〜18、合計 18 件）。
  - 対照: 同じ実装経路の通常ビルド（`../emulator/`）は最大 callback 合計 1572 ms。
    deferral off の実経路では 5772 ms となり 2 秒予算を超過することを確認。
- 再現手順:
  1. 最終 source を `tmp_head_build` にコピーし `git apply` 相当で
     `nc1_deferral_off_and_broken_draw.patch` を適用して `gradlew.bat :app:assembleDebug ...`。
  2. `adb.exe -s emulator-5554 install -r -t app-nc1.apk`
  3. `adb.exe -s emulator-5554 shell am force-stop com.example.oblivion` → `logcat -c` →
     `am start -n com.example.oblivion/.MainActivity`。
  4. `logcat -d -v time` を保存し上記 4 行と job 1〜18 を grep。

## 2. 実 GL/エミュレータ 0x501 陰性対照（NC2）

- patch: `nc2_guard_off.patch`
- APK: md5 `c90f3b3828f3a566f6e8685cb15a7ac5` / size 141444588（`build_info.txt`）
- 内容: `gl_safe_delete.h` の `deleteIfValid()` から `glIs*` predicate を外し、
  `id != 0` なら無条件に `deleteObject(id)` を呼ぶ（guard 除去）。
- 実測（`emulator-5554`、`nc2_guard_off.log`、full logcat / 0x501=9 行）:
  - startup 完了（`InitDeferred complete` + `SurfaceRebuild frame=9` = world shader 9 種
    compile 完了）後に `wm size 640x360` で Activity/EGL context を再生成。
  - 新 context で旧 Renderer の `cleanupForContextSwitch()` →
    `resetRendererStaticGlCaches()` が旧 context の program 名を削除:
    `12-19 16:22:32.240 E/emuglGLESv2_enc(22437): device/generic/goldfish-opengl/system/GLESv2_enc/GL2Encoder.cpp:s_glDeleteProgram:2026 GL error 0x501 condition [!isShaderOrProgramObject]`
    （8 行）
  - 未消費の GL error が次の GL 呼び出しへ漏れることも実測:
    `12-19 16:22:35.600 E/RetroFilter(22437): RetroFilter: GL error after gen sceneFBO (line 103): 0x501`
  - 同条件の通常ビルド（positive final APK）は `../emulator/scan_summary.txt` の
    全 5 本 full log で `0x501`=0 / `GL error`=0（guard ありで 0 件）。
  - 完全な grep 出力は `nc2_guard_off_grep.txt`。
- 再現手順:
  1. 最終 source に `nc2_guard_off.patch` を適用して APK をビルド・install。
  2. `am force-stop` → `logcat -c` → `am start` → startup 完了
     （`InitDeferred complete: 18 job(s)`、`SurfaceRebuild frame=9`）を待つ。
  3. `wm size 640x360` を実行し、`onSurfaceCreated returned` 後に
     `logcat -d -v time` を保存。
  4. `grep -n "0x501"` で `s_glDeleteProgram ... 0x501` と
     `RetroFilter ... 0x501` を確認（9 行）。

## 3. 画面差分の陰性対照（pixel comparison）

- 実測値は `pixel_compare_negative_control.txt`（positive と同じ Pure Python PNG decoder）。
- NC1 の描画欠け注入フレーム（`nc1_broken_draw_magenta.png`、実 emulator screencap）:
  - `mean_rgb=169.94`（solid magenta RGBA 255,0,255,255）、nonblack=100.00%、
    baseline vs NC1 `mean_rgb_sum_diff=461.122` / `pixels_diff_gt30=100.00%`。
  - 画素比較が正常 baseline と破壊フレームを 100% 差として検出（FAIL 判定可能）。
- 実 emulator の黒フレーム実捕獲（`real_emulator_blank_capture_trans4_firstframe_1920x1200.png`、
  trans4 の Activity config 再生成 cycle 間に capture されたもの）:
  - `mean_rgb=0.05` / nonblack=0.12%、baseline vs blank
    `mean_rgb_sum_diff=143.966` / `pixels_diff_gt30=99.99%`。
- 対照（positive）: `../emulator/pixel_compare.txt` の baseline vs settled は
  `mean_rgb_sum_diff=0.209〜0.320` / `pixels_diff_gt30=0.49〜0.69%`、
  firstframe vs settled 非黒 100% で小さな差に留まる。

## 4. ホスト単体テスト（補助、実 GL 証跡ではない）

`../negative_controls.log` の `SurfaceRebuildTests` 出力は unit-level の補助であり、
`FakeGl` が 0x501 ログ文字列を模擬するもので実 GL の 0x501 ではない。scheduler の
`setDeferralEnabled(false)` + `sleep_for` も実 Renderer 経路の時間計測ではない。
条件 6 の実測根拠は本ディレクトリの NC1（実経路の遅延 off）、NC2（実 GL/emulator
0x501）、NC3（画面差分検出）の 3 点である。
