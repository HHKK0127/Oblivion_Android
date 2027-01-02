# エミュレータ計測ルール

- version: 1.0
- 適用開始日: 2027-01-01
- adoption_commit: 3b786d6031d02e0577a6e60d3a6e91a185ebf34e
- 変更履歴:
  - 2027-01-01 v1.0 初版（#004 の取りこぼしを受け、環境固定・3 水準・生データ・n と除外・メモリ・入力・機械検査・legacy を規定）
  - 2027-01-02 v1.0 追補（§0 音声全般 -no-audio の判定不能、§1 CI smoke の AVD は証跡対象外を明記）
  - 2027-01-02 v1.0 追補2（§0 音声: 現行 OpenAL は未リンクの no-op stub で SoundPool 経路の load/play ログが対象と明記）
  - 2027-01-02 v1.0 追補3（§1 avd_config の版管理・起動引数既定・SELinux 復旧、§1.6 rotation 正典=0、§9 に avd_config_version と hud、§10 検査拡張）
  - 2027-01-02 v1.0 追補4（§1.8/§9/§10 の hud を hud(native) と hud_overlay に分割、§10 に非 capture ディレクトリ除外と SKIP 時の WARN を追加）

## 0. 原則

1. エミュレータは**代理指標**。実機でしか判定できない項目（OOM、熱、GPU ドライバ差、SoC 固有の挙動、タッチ遅延）はエミュレータで PASS にせず、必ず実機待ちタスクへ紐付ける。
   - **GPU ラスタ依存の見た目（swiftshader）**: `hw.gpu.enabled=no` に `-gpu swiftshader_indirect` を明示しているため、ブレンド精度・テクスチャフィルタ・dither など GPU ラスタ差異に依存する見た目はエミュレータで PASS にできない。D10 の枠サンプル量（uMax）のようなソフトウェアラスタでも観測できる幾何量はこの除外対象外。
   - **`-no-window` のフレーム時間**: ヘッドレスは vsync / frame pacing が実機と異なるため、`-no-window` で測ったフレーム時間を実機性能として流用しない。
   - **音声全般（`-no-audio`）**: 起動引数に `-no-audio` を含むエミュレータ run では音声の可聴・再生を判定できない。現行 OpenAL は未リンク（`app/src/main/cpp/include/AL/al.h` の no-op stub で `alGenSources` 等が空実装）のため `alSourcePlay` は動作せず、`-no-audio` 下での OpenAL ソース生成成否を事前確認する項目は無い（SoundPool 経路へ置換済み）。証拠は JNI SoundPool の `load` 完了 status と `play` 呼出ログ（BGM は MediaPlayer の再生ログ）のみとし、可聴は実機待ちタスクへ紐付ける。
2. **1 つの証跡は 1 つの主張に限る。** 別の主張を同じ画像で済ませない。
3. 差分 0 px は「変更が無効」ではない。**「どの観測量が変わらないことを示すのか」を 1 行書く。** リファクタの等価性確認には有効、欠陥検出には無効。
4. 閾値と測定量は**撮影前に決める**。撮ってから都合のよい指標を選ばない。

## 1. 環境の固定

1. AVD 定義を `docs/evidence/_env/avd_config.ini` として追跡し、各 evidence の README ヘッダに `avd_config_version` と `avd_config_sha256` を書く。版ごとの sha256・path・理由は `docs/evidence/_env/avd_config_history.tsv` に記録し、旧版は `docs/evidence/_env/avd_config_v<N>.ini` として残す（履歴の path もそこへ向ける）。設定を変えたら `avd_config.ini` の `config_version` を上げ、履歴に理由を追記し、旧版を消さない。ヘッダの version と sha256 は履歴の同じ版の組と一致させる。
2. 固定項目: ABI、`hw.lcd.width/height`、`hw.lcd.density`、GPU モード、RAM、API レベル、device id。
3. debug HUD の固定は §1.8 参照。
4. cold boot から起動し、`sys.boot_completed=1` を待ってから開始。snapshot 復帰は記録に残す。
5. 実効起動引数を `launch_args` として必須記載する。通常 run の既定値は `avd_config.ini` の `launch_args`（`-no-window -no-audio -no-boot-anim -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save`）。実行した引数が既定と一致するときは README ヘッダに `avd_launch_mismatch: no`、既定から外れたときだけ `avd_launch_mismatch: yes` とし、差分と理由を書く（例: 音声 run で `-no-audio` を外す）。AVD `config.ini` の `hw.gpu.enabled=no` / `hw.gpu.mode=auto` と `-gpu swiftshader_indirect` の差は既定引数に含めて固定するため mismatch に数えない。
6. 撮影前に次を確認し、実値を README ヘッダに書く。
   - `dumpsys power` に Awake、`dumpsys window | grep -i -E 'keyguard|mDreamingLockscreen'` の出力をファイルに保存しキーガード非表示を確認
   - `settings get system user_rotation` が想定値（rotation 正典は 0。全 v1.0 証跡は rotation=0 で撮影）
   - `svc power stayon true`（終了時に復元）
7. readiness gate: 画面ごとの操作可能ログを待つ。gate は timeout（既定 20 秒）付きで、timeout した run は無効として記録し、黙って再試行しない。gate ログは下表で固定する。
8. debug HUD は 2 種に分けて記録する。① `hud(native): <off|on>` = native の DebugHUD テキスト（`debug_hud.cpp`、`DEBUG_HUD_DEFAULT_VISIBLE`。product build は既定 off、debug build は既定 on）。OFF を既定とし `DEBUG: OFF` を確認してから撮る（HUD 自体が検証対象のときだけ on）。② `hud_overlay: <...>` = 実行時に消せない overlay。debug build の Android debug toggle ボタン `btn_debug_toggle`（`activity_main.xml`、36dp + margin 10dp、top|start）は density 固定の device px rect（例: density 240 で x[15,69) y[15,69)）で非表示にできない。README ヘッダに §9 の `hud(native):` と `hud_overlay:` を両方書く。`hud_overlay` が ROI と重なる場合はその重なり画素数を測定量から除き、除外した画素数と下限値である旨を README に記録する。
9. `wm size` / `wm density` / `settings put` を変えたら、復元手順を README ヘッダに書き、復元後に `wm size` を再取得して既定と一致することを確認する。不一致なら記録して失敗扱い。
10. CI smoke のエミュレータ AVD はローカル計測用 AVD とは別物であり証跡の対象外（別 AVD）。証跡はローカル AVD のみを対象とし、`avd_config_version` と `avd_config_sha256` は `docs/evidence/_env/avd_config_history.tsv` のローカル AVD の版を指す。

### 1.1 Readiness gate 画面別ログ

| 画面 | readiness gate ログ | 備考 |
|---|---|---|
| title | `Found 15 races` | `Menu hit rect` は `onSurfaceCreated` 前に出るため gate に使わない |
| chargen-main（New 後） | `Game started! Opening character creation` | — |
| chargen-hair（Hair タブ後） | 現行ログなし（gate 未整備） | 計測するなら同じコミットでログと本表を追加する。未整備のまま撮ったものは `invalid` |
| hud（startGame 後） | `startGame() called - skipping launcher and title screen` | `chargen commit applied` は commit 確認用 |

- この表の gate 文字列を変更する場合は、同じコミットで表も更新する。過去 evidence の gate 記録は、その時点の version の表で読む。

### 1.2 再インストール後の既知失敗と復旧

1. APK 再インストール後、復元した `/data/data/com.example.oblivion/files` に SELinux context 不整合が残り、title readiness gate が timeout することがある（既知失敗）。
2. 復旧は `adb shell chcon -R u:object_r:app_data_file:s0 /data/data/com.example.oblivion/files`。`restorecon` だけではカテゴリが残るため復旧しない。
3. 失敗した attempt は黙って再試行せず、§6.2 の除外として raw に保存し（例: `invalid/`）、理由と復旧手順を README の除外条件に書いてから再取得する。

## 2. APK の同定

1. README ヘッダに `md5sum`、`sha256`、ビルド時刻、ABI、対象 commit sha、`versionName`、`versionCode`、`unzip -l` の ABI 一覧を必須記載する。
2. before は 1 md5、after は 1 md5 の対で管理する。途中ビルドが混ざったら md5 ごとに別シリーズに分け、1 つの差分に混ぜない。
3. before と after は同じ AVD 設定・同じ解像度・同じ入力手順で撮る。
4. `pm path` と `dumpsys package` で、端末に入っている APK がビルドした APK と一致することを確認する。
5. 時系列は build ts < install ts < capture ts。撮影後にも `pm path` の APK sha256 を再取得し、撮影中の差し替えが無かったことを確認する。

## 3. 測定水準

1. レイアウト/スケールに触れる変更は**3 水準必須**: 1280x960（s=1.0）、1920x1200（s=1.25）、960x480（s=0.5）。
2. `s=1.0` 単独の証跡で PASS にしない。スケール依存の不具合はここで必ず隠れる。
3. 解像度を変えたら `wm size` / `wm density` の実値を README ヘッダに残す。
4. insets / nav bar / content area を `dumpsys window | grep -i inset` の生出力として保存する。解析はしない。
5. run 順は 1280x960 → 1920x1200 → 960x480 に固定。各水準で `wm size` / `wm density` の実値を取得する。
6. 3 水準すべてについて before / after のペアを要求する。片側だけの水準は未検証として扱う。
7. 1 run 内で解像度を変えない。水準ごとに run を分ける。
8. `s=1.0` は `wm size` 上書きで作るため、native 1280x960 の AVD と厳密には同条件でない。README ヘッダに `scale_level: 1.0 (wm size override)` と書く。

## 4. 何を測るか

1. **変更した量そのもの**を測る。ジオメトリを変えたらサンプル量（UV、texel 数）、色を変えたら該当行の画素数、時間を変えたらフレーム時間、メモリを変えたら PSS と native。
2. 画素差分は補助。単独で根拠にしない。
3. 差分は bbox と件数を必ず併記。**期待 bbox を撮影前に README に宣言し、実測 bbox が期待領域の外へ出たら失敗**として扱う。
4. 陰性対照を必ず 1 つ入れる。同一 APK の A/A ペア（同一入力列）か、変更しない対照領域の測定。A/A は必ず変更対象を含む ROI で取り、同一入力列を使う。静止領域だけの 0 px は「その領域に感度がない」ことしか示さない。
5. 測定スクリプトを保存し、sha256 を README ヘッダに書く。閾値・ROI・色条件・座標系（origin は top-left、範囲の inclusive/exclusive）を README に書く。
6. 撮影後に閾値を変えたら、変更前後の両方の数値を残す。
7. 位相やアニメーションで変わる領域を比較から外すなら、撮影前に除外 bbox を宣言する。

## 5. 生データと保存物

1. 数値は**生キャプチャ**で計算する。保存は縮小・減色してよいが、**縮小版で再計算しない**。
2. 生ファイルのパス・サイズ・sha256 は `RAW_MANIFEST.tsv` に書く。リポジトリ外に置く場合は再取得手順も書く。
3. 縮小版には元の解像度・色数・量子化条件をファイル名か README に残す。
4. `MANIFEST.tsv` の 5 列（`size_bytes path sha256 status reason`）は変えず、別に `RAW_MANIFEST.tsv` を置く（列: `size_bytes path sha256 task run captured_at 再取得手順`）。
5. 生の置き場は `<raw_root>\<task>\<run>\<name>` に固定する（既定値: `D:\Oblivion_work\evidence_raw\<task>\<run>\<name>`、WSL: `/mnt/d/Oblivion_work/evidence_raw/<task>/<run>/<name>`）。
6. 縮小・量子化版のファイル名は `*_q<色数>_<WxH>.png` に固定する。
7. 生が失われた証跡は `legacy` 化し、その数値を新しい主張の根拠に使わない。
8. 証跡は削除せず追記で無効化する。後から無効と判明した run は削除せず、README / `run<n>.log` に `invalid: <理由>` 行を追記する。
9. `MANIFEST.tsv` の `status=verified` は §9 ヘッダが揃っていることを要件とし、揃わなければ `legacy`（または `invalid`）とする。

## 6. 反復と記録

1. `run` は `(task, stage, scale_level, APK)` の 1 回の測定とする。異なる stage / scale_level / APK をまたいで 1 run と数えない。同一 key について n ≥ 3 を要求し、**全 run を記録する**。中央値だけ残さず min / max / 中央値を併記する。
2. 除外は事前定義した条件のみ（例: 起動失敗、title 到達フラグ欠落）。run 前に README の `除外条件` 行へ書き、後から足さない。除外した run の番号と理由、置換したかどうかを残す。
3. 置換した場合は、置換前後の中央値の差と、除外が無ければ結論が変わったかを 1 行で書く。
4. 除外した run も `run<n>.log` と画像を残す。
5. 軸の省略: 変更が効かない軸は run 前に README に `省略軸: <軸>（理由）` を書けば省略できる。例: メモリ変更は scale_level を 1 水準（1920x1200）に固定し理由を書く。レイアウト変更は stage を 1 つに固定してよい。省略した軸は「未検証」として扱う。

## 7. メモリ測定の追加規則

1. stage ごとに `am force-stop` → 再起動。連続遷移の値を混ぜない。メモリ計測は stage ごとに cold boot し、stage をまたいで 1 run と数えない。
2. 各 run に title 到達フラグを取る。フラグ欠落 run は使わない。
3. PSS 単独で語らない。native heap と texture メモリを併記する。
4. エミュレータの RAM 割当を明記し、実機の RAM との差を 1 行書く。
5. 削減効果を主張するなら A/B（対策あり/なし）を同一条件で取る。片側だけ測って「効果あり」としない。
6. stage は固定 enum とし、自由記述を禁止する。`title` = title 動画初期化後 / `chargen-main` = New 後 / `chargen-hair` = Hair タブ後 / `hud` = startGame 後。待機ログは §1.1 の表を参照する。stage enum に無い stage を追加する場合は、enum 追加 + §1.1 表更新 + 待機ログ追加を同一コミットで行う。
7. `dumpsys meminfo` の生出力を保存し、TOTAL PSS / TOTAL RSS / Native Heap / Graphics / GL mtrack / Unknown を併記する。RAM は設定値でなく `MemTotal` の実値。
8. A/B は同一 APK ではなく、対策あり/なしの 2 APK。同一 AVD・同一 stage・n≥3。両者の差が対策コミットだけであることを親 sha で示す。

## 8. 入力

1. DOWN / hold / UP / CANCEL の各時点を撮る。hold 中の撮影は待ち時間を固定して README ヘッダに書く。
2. `input motionevent` の座標と、その座標が何を指すか（行名・ウィジェット名）を書く。
3. `input tap` は DOWN/UP 同時なので hold に使わない。`input motionevent DOWN` → 固定待機 → `UP` とし、待機秒を記録する。
4. 座標はログの矩形から算出した根拠を書き、物理画面座標かアプリ内座標かを明示する。
5. 入力前に readiness gate 通過を記録する。

## 9. 証跡ヘッダ（テンプレ、evidence README 先頭に必須）

```
主張: <1 行。何がどうなることを示すか>
変更: <commit sha>
APK(before): <md5> / <sha256> / built <ts> / <ABI> / <versionName> / <versionCode>
APK(after): <md5> / <sha256> / built <ts> / <ABI> / <versionName> / <versionCode>
APK 実機(撮影前): pm path=<...> / sha256=<...> / install ts <ts>
APK 実機(撮影後): pm path=<...> / sha256=<...>
AVD: emulator-5554 / <WxH> / <dpi> / avd_config_sha256 <sha>
avd_config_version: <N>
launch_args: <...> / avd_launch_mismatch: <yes|no>
screen: wm size=<...> / wm density=<...> / rotation=<...> / insets=<path> / AVD native size=<...>
起動条件: <cold boot|snapshot> / sys.boot_completed=<...> / readiness gate=<ログ行>
hud(native): <off|on>
hud_overlay: <btn_debug_toggle の device rect と ROI との重なり画素数、または「なし」>
stage: <title|chargen-main|chargen-hair|hud>
scale_level: <...>
省略軸: <軸（理由）。無ければ「なし」>
入力: <座標と対象>
測定量: <量と閾値。撮影前に確定>
計測スクリプト: <path> + <sha256>
raw: <RAW_MANIFEST.tsv のパス>
陰性対照 / A-A: <結果>
除外条件（撮影前定義）: <...>
run: n=<n> / 除外=<番号と理由>
結果: <中央値・min・max、または px 数と bbox>
エミュレータで判定不能: <項目。無ければ「なし」>
```

- single series（before のみ）の証跡は `APK(after): n/a (single series)` と書く。
- `avd_config_version` と `avd_config_sha256` は同じ版の組で書く。`hud(native):` は `off` または `on`、`hud_overlay:` は実 overlay の device rect と ROI との重なり画素数（無ければ「なし」）を書く。
- rotation は正典の 0 を書く。

## 10. 機械的強制

1. `scripts/check_evidence_env.py` に分離して `run_host_tests.sh` から呼ぶ（`content_guard.py` には足さない）。README ヘッダの md5 / AVD 名 / avd_config_version / avd_config_sha256（`avd_config_history.tsv` の版と照合）/ hud(native) / hud_overlay を検査し、色数と解像度は PNG ファイル名 `*_q<色数>_<WxH>.png` から検査する（`MANIFEST.tsv` の 5 列は変えない）。
2. レイアウト系タスクで 1280x960 の PNG が 1 枚も無ければ WARN（`#004` 型）、1280x960 以外が 1 枚も無ければ WARN（`s=1.0` 単独）。
3. 生ファイルの sha256 が `RAW_MANIFEST.tsv` に無い縮小画像は **FAIL → `verified` にしない → 人が `legacy.tsv` に理由付きで追記して免除**の順に扱う。検査器は `legacy.tsv` を自動で書き換えない。
4. `測定量` 行が空の evidence README を WARN。
5. legacy は `docs/evidence/_env/legacy.tsv`（`path`、`reason`、`declared_at`）で一元的に管理する。legacy ディレクトリ配下でも適用開始日以降に追加された新規ファイルは legacy を継承せず検査対象。
6. 陰性対照は検査器自身のテスト（ホストスイート）に入れる（md5 欠落 / avd_config_sha256 不一致 / avd_config_version 不一致・未知 / hud(native) 欠落 / hud_overlay 欠落 / 測定量行なし / s=1.0 欠落 / RAW_MANIFEST 不在 / 履歴 sha256 不一致）。手で少数ケースを流す運用にしない。
7. 検査対象:
   - 対象 = `git diff --name-status --diff-filter=AM <adoption_commit> -- docs/evidence/` ＋未追跡の `docs/evidence/` 配下ファイル。`adoption_commit` は本書冒頭に固定した hash を使う。
   - 除外 = `docs/evidence/_env/legacy.tsv` に載る path。ただし legacy ディレクトリ配下の新規ファイルは除外しない。非 capture の corpus ディレクトリ（`docs/evidence/esm_diff/` など。検査器の `NON_CAPTURE_DIRS`）も除外する。
   - `adoption_commit` が shallow clone 等で履歴に存在せず diff が取れない環境では、理由を出力して SKIP する。SKIP は静かに通さず **WARN として出力し、job summary に載せる**（CI で強制するには `fetch-depth: 0` の設定が必要）。
8. `verified` の要件は §5.9 のとおり（FAIL の証跡を `verified` にしない）。

## 11. 既存証跡の扱い

新ルールは遡及適用しない。適用開始日以降の evidence のみ対象。
`#004` は s=1.25 / s=0.5 の 2 水準のみで、s=1.0 が無く、測定量も枠厚だけでエッジ uMax を測っていない。保存物は 1280x800 / 960x480 の 256 色量子化版で、生原本の sha256 管理も無い。したがって既存 `#004` の数値は raw lock 無しの subdued として扱い、ルール適用後に「エッジ uMax を 3 水準で測る」evidence を追加して置き換える。
`docs/evidence/_env/legacy.tsv` に `docs/evidence/004/` を `reason: pre-v1.0 evidence: s=1.25/s=0.5 only, no s=1.0, border thickness only, no raw lock`、`declared_at: 2027-01-01` で登録済み（既存ファイルのみ免除、新規追加ファイルは検査対象）。
追補3 の `hud(native):` / `avd_config_version` と追補4 の `hud_overlay:` は既存 v1.0 証跡にも遡って記録する（既存分は `avd_config_version: 0` = 版管理導入前の `avd_config_v0.ini` に対応）。
