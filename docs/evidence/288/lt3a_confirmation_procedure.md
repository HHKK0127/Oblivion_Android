# #288 LT-3a 確認手順（S2 UI スライダ→FaceGen 入力 / S7 per-frame 外部重み）

対象: commit `a139c931`（+ 本手順書 commit）の LT-3a 実装。
実機端末: `G0011K0602760BPN`（KFMAWI / 実 GPU）。
エミュレータ: `emulator-5554`。
**状態: 本手順は確認手順書であり、実機・エミュレータとも LT-3a の確認は未実施（2026-12-20 時点）。結果は本ファイルではなく `docs/evidence/288/real_device_acceptance.md` / `docs/evidence/288/emulator_acceptance.md` 側へ記録する。**

## 0. 既存 runbook との関係

- 既存 `docs/evidence/288/acceptance_runbook.md` は #288 最小受入（Vajhira head[0] の EGM before/after、body 5 部位退行）と #304 の手順書。本手順書は LT-3a で追加した以下 2 系統の確認を補足するもので、既存 runbook を置き換えない。
  - S2: RaceSexPanel のスライダ値 → `ChargenFaceGenInput` → si.ctl 行更新・係数/差分（Shape は EGM 増分 BlockB、Tone は EGT 再構築入力）。
  - S7: `FaceGenAnimationData::updatePerFrame` 経由の getter 配列更新（外部重み供給 / 未供給時の既定 0）。
- 共通コマンド（ADB パス、`$SERIAL`、`$PKG`、`$OUT`）、データ復元（`/sdcard/OblivionData` 18 件・`files/data`）、APK 同一性確認（ホスト md5 = 端末 `base.apk` md5）、画面寸法/inset の一次資料保存、終了時の設定復元は既存 runbook §0〜§2・§7 に従う。エミュレータの結果は実機受入の代替にしない（runbook 冒頭の規定のまま）。

## 1. 前提・ビルド / インストール

### 1.1 ビルド前の前提

- 対象ブランチ: `lt3a-facegen-s2-s7`（`a139c931` 以降、本手順書 commit を含む HEAD）。
- host テスト済みの変更: `character/facegen_chargen.{h,cpp}`、`character/facegen_animation.{h,cpp}`、`ui/race_sex_panel.{h,cpp}`、`engine/renderer.{h,cpp}`、`game/npc.h`、`tests/facegen_sidecar_tests.cpp`、`CMakeLists.txt`、`tools/host_tests/run_host_tests.sh`。
- NDK ビルド（APK）は通常手順で行う。ホストには実データ `Oblivion.esm` / `Oblivion - Meshes.bsa` / `Oblivion - Misc.bsa` がある環境（host テスト 156/156・ALL GREEN の確認済み環境）を使う。
- 実機 `G0011K0602760BPN` の接続確認と、既存 runbook §1 の `/sdcard/OblivionData` 18 件・`files/data` 復元手順を実施してから開始する。`pm clear` は `files/data` を消すため、各 run の開始時に復元する。

```bash
ADB=/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe
PKG=com.example.oblivion
SERIAL=G0011K0602760BPN   # 実機。エミュレータは SERIAL=emulator-5554
OUT=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/docs/evidence/288/lt3a_acceptance
mkdir -p "$OUT"
"$ADB" devices
```

### 1.2 ビルドとインストール

```bash
# リポジトリ/該当 worktree のルートで（Android NDK は通常の Gradle assembleDebug）
./gradlew assembleDebug
APK=app/build/outputs/apk/debug/app-debug.apk
md5sum "$APK" > "$OUT/00_host_apk_md5.txt"

"$ADB" -s "$SERIAL" install -r -t "$APK"
"$ADB" -s "$SERIAL" shell pm path "$PKG"
# base.apk の md5 を取得し、ホスト APK の md5 と一致することを記録
```

- 停止: APK の md5 がホストと端末で不一致、`files/data` 18 件未満、BSA/ESM ロード失敗、`0x501`・Fatal・ANR。既存 runbook の停止条件に準じる。

### 1.3 確認解像度・条件（実機 / エミュレータ）

- 実機 `G0011K0602760BPN`: 既存 AGENTS 規約と runbook §0 に従い、操作前に `wm size` / `dumpsys window | grep -i inset` / `wm density` / `user_rotation` / `accelerometer_rotation` / `settings get global hide_error_dialogs` を保存する。標準条件は `1280x960` / `240dpi` / rotation `1`（変更した場合は終了時に元値へ戻す。端末既定の解像度を使う場合は実測値を記録し、before/after で条件を変えない）。
- エミュレータ `emulator-5554`: 固定条件 `wm size 1280x960` / `wm density 240` / `user_rotation 1`（`accelerometer_rotation 0`）。操作前の元値を `$OUT/00_wm_before_emulator.txt` に保存し、終了時に復元する。
- データ条件: `pm clear` 後の既定経路（`files/data` 復元後 18 件、ESM/BSA ロードログ確認）から開始し、3 run 実施する。各 run で同じ画面条件・同じ操作順を使う。
- logcat 取得: 操作前に `logcat -c` し、`"$ADB" -s "$SERIAL" logcat --pid=$(pidof $PKG) -v time > "$OUT/runN/logcat.txt"` を開始。少なくとも `Renderer` タグを含める（`facegen chargen input:` / `facegen chargen slider:` / `facegen head:` を確認）。終了後 `adb logcat -d` も保存する。

## 2. chargen 到達（共通）

1. `pm clear` 後の起動（またはデータ復元後の `Restart App (Load Data)`）でタイトル画面へ。
2. `New Game` をタップ。既定の chargen UI は `RaceSexPanel`（Panel、21 ページ）で、Main ページが開く。
3. chargen 開放直後の `Renderer` ログに以下が出ることを確認する（`ensureChargenFaceGenInput` が si.ctl と選択 RACE から初期化した証跡）:
   - 期待ログ: `facegen chargen input: race=0x<8桁> clamp=<main>/<face> groups=56/26/33`
   - `groups=56/26/33` は `FaceGen\si.ctl` の FRCTL001 group0/1/2 件数。RACE clamp は `RACE+0xa0`(PNAM) / `RACE+0xa4`(UNAM) の実値、既定は shape 用に `3.000`。
   - 停止: このログが出ない（資産/ESM 未ロード、`si.ctl` 不在、RACE 未解決）。
4. 必要なら `facegen head:`（Vajhira 等のロード）ログを既存 runbook §3 と同様に確認する。ただし `facegen head:` は EGM ロードのログであり、S7 の重みログは現行コードには無い（§4 参照）。

## 3. S2 確認: スライダ値変更 → FaceGen 入力・差分

入力範囲は UI テンプレートの `[0,1]`（`race_sex_menu.xml` / spec §5）。値変更 tick は次の `RaceSexPanel::update` で 1 回だけ通知され、変更が無いフレームは通知されない。

### 3.1 Random 経由（UI 操作）

1. chargen で `Face` ページへ移動し、`Random` ボタンをタップ → 確認ダイアログ `Randomize face?` で `Yes`。
2. `doRandom()` が全 90 スライダを `rngNext()/32767.0f`（0..1）に設定し、次フレームの tick で、値が変わった morph スライダ（期待: Shape 55 本 + Tone 29 本 = 84 本、ordinal 6..89）だけが通知される。
3. 期待ログ（`Renderer` タグ、1 本につき 1 行）:
   ```text
   facegen chargen slider: ordinal=<N> kind=shape selector=0 control=<0..54> u=<0..1> target=<S*(2u-1)> delta0=<g0>,<g0>,<0>
   facegen chargen slider: ordinal=<N> kind=tone selector=1 control=<0..19|22..26|28..31> u=<0..1> target=<20u-10> delta0=<0>,<0>,<t0>
   ```
   - Shape（ordinal 6..60）: `selector=0`、`control` は 0..54 を全被覆、`target = 3.0*(2u-1)`（Khajiit 等 PNAM/UNAM 無しの RACE は既定 3.0、PNAM/UNAM があれば `RACE+0xa4` の値。`uiValuesMatch=true` 既定）。`target` は `[-3,3]`（PNAM 5.0 経路なら `[-5,5]`）。
   - Tone（ordinal 61..89）: `selector=1`、`control` は `{0..19,22..26,28..31}`、`target = 20u-10`（`[-10,10]`）。
   - non-morph（ordinal 0..5 = Age/Complexion/Hair Red/Green/Blue/Length）は `facegen chargen slider:` を出さない。
   - 同一スライダの再通知は次に値が変わるまで起きない（毎フレーム同一行が増えないこと）。
4. 停止: `facegen chargen slider:` が 0 行のまま（結線不全）、ordinal/selector/control が上記対応と食い違う、`u` が `[0,1]` 外、target 式が合わない、`delta0` の非ゼロ軸が Shape/Tone で逆（Shape は geometrySymmetric、Tone は textureSymmetric、geometryAsymmetric は常に 0）。

### 3.2 Reset 経由（UI 操作）

1. 同じ run で `Face` ページの `Reset` ボタン → 確認ダイアログ `Reset face?` → `Yes`。
2. 全スライダが 0.0 になる。値が変わった morph スライダごとに次 tick で通知され、期待ログは `u=0.0000`、Shape は `target=-3.0000`（または PNAM 5.0 経路なら `-5.0000`）、Tone は `target=-10.0000`。Random 直後は 84 本分（値が偶然 0 だったスライダは省かれる）。
3. 続けて同ページで `Reset` を再実行した場合、全値が既に 0 のため `facegen chargen slider:` は 1 行も増えないこと（変更 tick の重複通知なし）。
4. 停止: Reset で通知が一切ない、または毎フレーム同じ通知を繰り返す。

### 3.3 `setSliderValue` / slider UI 操作

- **現行 HEAD の制限（未実装）**: `UISlider` / `RaceSexPanel` にはドラッグ用のタッチ処理が無く、スライダー行のタップ・ドラッグでは値は変化しない。また `setSliderValue(id, value)` は C++ API で、console/debug からの呼出入口も無い。したがって現行 APK ではスライダー行の UI 操作で `facegen chargen slider:` を発生させることはできない（操作して「新規ログが出ないこと」は確認できるが、それは未実装の確認であり受入の代替にしない）。
- `setSliderValue` 経路を確認する場合は、確認専用の一時テストビルド（例: chargen 表示中にデバッグ入力から `setSliderValue(sliderId, u)` を呼ぶ一時フック、または計測用ログ 1 行）を追加したビルドで以下を確認する（一時フックは commit に含めない）:
  - 代表例: Shape は ordinal 11（`Brow Ridge high/low`、selector=0 control=0）、Tone は ordinal 66（`General(Skin)` の 1 本目、selector=1 control=0）を `u=1.0` / `u=0.75` に設定する（sliderId は実 build の `elements()` / 画面で確認）。
  - 期待ログ（Shape ordinal 11, u=1.0）: `facegen chargen slider: ordinal=11 kind=shape selector=0 control=0 u=1.0000 target=3.0000 ...`（Khajiit 既定 clamp）。続くフレームで同一通知が繰り返されない。
  - 期待ログ（Tone ordinal 66, u=0.75）: `facegen chargen slider: ordinal=66 kind=tone selector=1 control=0 u=0.7500 target=5.0000 ...`。
  - `u=5.0` / `u=-2.0` を渡した場合はそれぞれ 1.0 / 0.0 にクランプされて通知される（`setSliderValue` と `onSliderChanged` の [0,1] クランプ）。
  - host テストの既知値（実データ、`FaceGenSidecarTests`）: Khajiit/Vajhira で ordinal 11 u=1.0 は Shape EGM v0 変位 `[-0.1399886, 0.1776958, 0.1551480] ±1e-4`、ordinal 66 u=0.75 は Tone で EGT pixel 29576 `[116,119,122]`。実機では chargen プレビュー用 head/EGT 描画先が現行 app に無いため、画面差分ではなくログ（および一時フックを付けた場合のみ内部状態）で確認する。
- 停止: `setSliderValue` を呼んでも次 tick で 1 回だけ通知されない、クランプされない、non-morph で通知される、Shape/Tone の selector/control がずれる。

## 4. S7 確認: 外部重み供給 / 未供給（per-frame）

### 4.1 現行 HEAD の制限と観測点

- 現行 HEAD の `Renderer::render` は NPC の `facegenAnimWeights`（既定で全 0）を毎フレーム `FaceGenAnimationData::updatePerFrame(deltaTime, &npc->facegenAnimWeights)` に渡し、`applyTriMorphs` へ getter 配列（expression 13 / modifier 17 / phoneme 16 / custom 1）を渡す。
- ただし **現行 HEAD には S7 の重み供給を非 0 にする外部呼出元が無く（v1004 §3 の [部分確定]）、S7 の重み・getter 配列・apply 結果を出す専用ログも実装していない**。したがって現行 APK の実機/エミュレータでは「重み未供給（既定 0）で静的面が不変」であることだけが既定経路であり、S7 供給側の直接ログ確認は未実施・計測用フック待ちである。host テストでは `S7 wiring` 4 件（合成 1 + 実データ 3、`FaceGenSidecarTests` 156/156 内）が供給/未供給を固定している。
- 現行 APK で確認できる既存ログ: `facegen head: mesh=1501 egm=1820 modes=80 applied_verts=1501 changed_verts=<N> max_delta=<D> path=...`（EGM ロード時。S7 のログではない）。S7 未供給の既定状態では、このロード後に TRI による追加変位が発生せず、顔は EGM 適用後の静的面のまま（`applyTriMorphs` が base と同一を返す）。

### 4.2 確認手順（計測用フックを入れたビルドで実施する場合の期待ログ）

コード変更を伴わない確認では §4.1 の制限を記録して終了する。供給側まで実機/エミュレータで確認する場合は、確認専用の一時計測（commit しない）として以下を追加してから実施する:

- `Renderer::render` の `updatePerFrame` 直後に 1 行ログ（例: `facegen animData: formID=0x... expr5=<v> mod0=<v> phon0=<v> cust0=<v> getter_expr5=<v>`）を出し、外部重み設定用の一時入口（例: 特定 NPC の `facegenAnimWeights.expression[5]` / `modifier[0]` を設定する debug 操作）を用意する。

1. **重み未供給（既定 0）**:
   - 一時入口を呼ばずに NPC の顔（例: 既存 runbook §3 の Vajhira、または Imperial TRI を持つ NPC）を表示する。
   - 期待ログ: `facegen animData: ... expr5=0 ... mod0=0 ... getter_expr5=0 ...`（全カテゴリ 0）。`facegen head:` の EGM ロードは成功し、TRI による追加変位は無い（静的面不変）。
   - host 対応期待値: 未供給の `applyTriMorphs` は base と完全一致（`S7 wiring no external weights keeps zero default` / `S7 wiring NPC default zero / supplied weight path` の default 側）。
2. **重み供給（例: expression DispAnger1 w=0.5）**:
   - 一時入口で対象 NPC の `facegenAnimWeights.expression[5] = 0.5f` を設定し、次フレーム以降の per-frame 更新を待つ。
   - 期待ログ: `facegen animData: ... expr5=0.5000 ... getter_expr5=0.5000 ...`（供給値が getter 配列へ反映）。`0<w<=1` のみ適用され、範囲外は skip。
   - host 対応期待値: Imperial TRI（V=1275）で expression[5]=0.5 のとき v0 変位 `[-7.9055835e-05, -0.0010830649, -0.0008221807]`。modifier[0]=0.5（BlinkLeft）なら vertex 728 が `[-2.9876672, 8.6584268, 6.2442765]`。肉眼で判別したい場合は変位の大きい modifier[0]=0.5 側を使う。
3. **供給停止 → 既定へ戻る**:
   - 一時入口で外部重みを 0 に戻す（または未供給にする）と、次の per-frame 更新で getter 配列が全 0 に戻り、期待ログは `expr5=0.0000 ... getter_expr5=0.0000 ...`、頂点は base（EGM 適用後）へ戻る。
4. 停止: 供給した値が getter に反映されない、未供給で非 0 が残る、値が毎フレーム蓄積する、`applyTriMorphs` で範囲外重みが適用される、NPC のロードや描画が退行する。

## 5. 記録・後始末

- 3 run の各 `$OUT/runN/` に `logcat.txt`、`00_env.txt`（wm size/density/inset/rotation/accelerometer_rotation/hide_error_dialogs）、スクショ（必要な場合）、`summary.txt` を保存。3 run のログ一致（`facegen chargen input` の race/clamp/groups、Random/Reset の ordinal/kind/selector/control/target 系列、S7 は計測用フックの有無を明記）を比較する。
- 既存 runbook §7 に従い、変更した解像度・density・rotation・`accelerometer_rotation`・`screen_off_timeout`・`hide_error_dialogs`・log tag を元値へ戻す。実機・エミュレータとも、設定を推測で上書きしない。
- 実機・エミュレータとも本手順の実施結果が出るまで LT-3a / #288 の受入完了としない。
