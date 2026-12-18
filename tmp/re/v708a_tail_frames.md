id: v708a
title: v708 — 押下マーカー tail のフレーム実測（#234 ③ / t#228 の直前検証）
claim: 判定語彙: [確定(ログ)] / [確定(コード)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0x1200
evidence: 部分確定, 未確定
part: a
created: 2026-12-08
split: none
claims:
  - {target: 0x1200, status: hypothesis, text: "- 実機: `emulator-5554`（1920x1200）。chargen Main を表示（タブ Race/Face/Hair ＋ Eyes/Age/Complexion/Done）。"}
値表: claims.tsv#38742-38742, targets.tsv

# v708 — 押下マーカー tail のフレーム実測（#234 ③ / t#228 の直前検証）

- 対象チケット: **#234 ③**（押下マーカー）・**t#228**（Done marker）。
- 入力: `docs/evidence/234/logcat-234-b.txt`（5693 行、12-07 06:30〜06:35）・`capture_meta_b.txt`（apk sha256 `f9ad4702596402967b4d030685528468e86700c964d42be62674ada753289255`、script sha256 `9e78844172475968d87101e28a23d5f82131d391dced8b1d0912d1471b953ad2`）。
- 関連コード: `app/src/main/cpp/ui/ui_button.cpp:130-165`、`ui_button.h:154`。
- 判定語彙: `[確定(ログ)]` / `[確定(コード)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 0. tail の定義（コード）`[確定(コード)]`

- `ui_button.h:154` **`MARKER_TAIL_MS = 120`**、`ui_button.h:155 pressedAtMs = -MARKER_TAIL_MS*1000`。
- `ui_button.cpp:138` `const bool tail = (steadyMillis() - pressedAtMs) < MARKER_TAIL_MS;`
- `ui_button.cpp:139` `const bool markerVisible = isPressed() || tail;`
- `ui_button.cpp:230` `pressedAtMs = steadyMillis();`（**押下（DOWN）時**に更新）。
- → **tail は「DOWN からの最小表示窓 120 ms」であり、離上からの tail ではない**。押下が 120 ms 未満の速いタップで、marker を 120 ms 表示し続けるための機構。押下が 120 ms を超えると tail は先に失効し、marker 表示は `isPressed()` のみが担う。

### 1. 押下→離上の時刻と保持時間 `[確定(ログ)]`

`logcat-234-b.txt` の `Renderer: === Touch event detected === ... Action: 0/1`（DOWN/UP）より:

| 操作 | 座標 | DOWN | UP | 保持 |
|---|---|---|---|---|
| title メニュー | (721,943) | 06:31:27.605 | 06:31:27.623 | **18 ms** |
| chargen 行 | (430,401) | 06:31:43.090 | 06:31:43.103 | **13 ms** |
| **Random（Face 行）** | (436,534) | 06:34:16.791 | 06:34:20.381 | **3590 ms** |
| **Done** | (639,1010) | 06:34:25.153 | 06:34:28.410 | **3257 ms** |

- `isPressed()` の遷移時刻は**ログに行が無い**（`isPressed`/`pressed=` のログ出力なし）。`pressed` は DOWN〜UP と同義とみなせるため、上表の DOWN/UP を遷移時刻として用いる `[部分確定]`。
- **注意**: Random/Done の撮影は **3.5 秒の長押し**であり、120 ms の tail 窓を大きく超える。→ **この 2 枚は tail を検証していない**（marker は `isPressed()` で出ていた）。tail は上の 18 ms / 13 ms の速いタップ相当でしか効かない。

### 2. 押下中のフレーム統計 `[確定(ログ)]`

`EGL_emulation: app_time_stats`（約 1 秒区間の avg/min/max/count、pid 8305）を用いる。Random 押下区間（06:34:16.79〜20.38）:

| 区間終端 | avg | min | max | count |
|---|---|---|---|---|
| 06:34:16.404 | 30.85 | 16.09 | 72.75 | 31 |
| 06:34:17.419 | 23.54 | 16.95 | 40.70 | 40 |
| 06:34:18.440 | 36.27 | 15.23 | 155.30 | 27 |
| 06:34:19.464 | 40.00 | 23.70 | 74.78 | 25 |
| 06:34:20.526 | 69.54 | 20.56 | 193.25 | 14 |

- Total Frames（`PerformanceMonitor` 06:34:25.297）= **6570**、Current FPS **49.5**、Avg **31.53 ms**、Min **11.06 ms**、Max **205.63 ms**。
- **押下→離上のフレーム数（実測、EGL count の積算）**: 押下区間 16.791→20.381 を覆う区間は [16.404,17.419]=40・[17.419,18.440]=27・[18.440,19.464]=25・[19.464,20.381]=部分（区間 count 14 の 0.917/1.062）≈12 → **計 ≈ 104 frame / 3590 ms**（≈29.0 fps）。
- **押下中のフレーム時間**: 区間 avg は 23.54〜40.00 ms、max は最大 **155.30 ms**（区間）／**205.63 ms**（PerformanceMonitor 全体）。**中央値は EGL にも PerformanceMonitor にも無い** → `[未確定]`。

### 3. tail（120 ms）に収まるフレーム数 `[部分確定]`

- 120 ms ÷ 押下中の実測フレーム時間（avg ≈ 31.5 ms）≈ **3.8 frame**。
- 参考: 60 fps 設計なら 120 ms = 7.2 frame。本 emulator は ~29〜49 fps なので **実測 3〜6 frame**。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| tail は離上からか | **いいえ**。DOWN からの最小表示窓 120 ms | §0 | `[確定(コード)]` |
| Random 押下→離上のフレーム数 | **≈ 104 frame / 3590 ms**（≈29.0 fps） | §1/§2 | `[確定(ログ)]` |
| tail 120 ms のフレーム数（実測） | **≈ 4 frame**（avg 31.5 ms、~29 fps） | §3 | `[部分確定]` |
| 120 ms は長い/短い | **~30 fps で 4 frame**。速いタップ（本ログの 18/13 ms）の marker を可視化するには十分（1〜2 frame だと見えない）。60 fps 基準の 7.2 frame と、実機 ~30 fps の 4 frame で**下限の目安として妥当**。長すぎるとは言えない（frame 数で） | §3 | `[部分確定]` |
| 押下中のフレーム時間（中央値/最悪） | **最悪 max 205.63 ms**（PerformanceMonitor）／**中央値は未取得** | §2 | `[部分確定]` |
| 離上後 tail 中に何が描かれたか | **本ログの 2 枚は長押しで tail 窓外**。tail を踏む速いタップのログが無い | §1 | `[未確定]` |

- **含意（#234 ③ / t#228）**: tail は「DOWN から 120 ms」であり、押下中表示（`isPressed()`）とは独立。**本 capture（Random/Done の長押し）は tail を検証しない**。tail の可視挙動を見るには **120 ms 未満の速いタップ**のログ／スクショが要る。Done の 44 canvas 行では marker 高（64 canvas）を `btnSize.y − 15` にクランプする stopgap（`ui_button.cpp:155`）も tail とは別（高さの問題）。

## 陰性対照

- **NC-1（長押しでは離上後 marker が残らない）** `[確定(ログ)]`: Random/Done は DOWN〜UP が 3.5 s で、tail 窓（DOWN+120 ms）は押下中に失効。UP 後の marker 残存は capture の `12_face_random_released.png`（t#228 側の数値化で扱う）。→ 「tail は DOWN 起点」の対偶。
- **NC-2（tail は速いタップでのみ効く）** `[確定(ログ)]`: 18 ms / 13 ms のタップは DOWN+120 ms まで marker が出るはずだが、本ログではそのスクショが無い → tail の可視確認は不能 `[部分確定]`。
- **NC-3（marker 以外の描画）** `[未確定]`: ログに widget 単位の draw ログは無い（frame 全体のみ）。「tail 中に marker 以外が描かれたか」は**ログでは判定できない**。コード上は marker は `UIButton::render()` の中で背景/子の後に描かれる（`ui_button.cpp:130-165`）＝**通常フレーム内**で、追加の描画パスではない `[確定(コード)]`。

## 未確定

- **押下中のフレーム時間の中央値**（EGL/PerformanceMonitor は avg/min/max のみ）。
- **tail を踏む速いタップ**（<120 ms）の実測ログ／スクショ（tail の可視挙動・「marker 以外の描画」）。
- 「離上後 tail」という表現自体、コードの tail（DOWN 起点）と一致しない。指示の語と実装の差は要統一。

## 追補（2026-12-08）— 短タップで tail を測る試行 `[未確定]`

- 目的: tail は DOWN 起点 120 ms。3.5 s 長押しでは効かないため、**短タップ**で「離上後に marker が残るか・何 ms か」を測る。
- 実機: `emulator-5554`（1920x1200）。chargen Main を表示（タブ Race/Face/Hair ＋ Eyes/Age/Complexion/Done）。
- 手順と結果 `[確定(実行)]`:
  - **40 ms 指定タップ**（`input swipe 424 283 424 283 40`、Race タブ想定座標）→ 実測 **DOWN 23:39:31.911 → UP 32.007 = 96 ms**（タッチは受理）。tail は DOWN+120ms＝**UP+24ms**。
  - **screenrecord**（`--time-limit 3 --bit-rate 8000000`）→ pull した mp4 は **3232 B・`Video: none`**（映像ストリーム無し）＝**空動画**。frame 抽出不可（`imageio-ffmpeg` でも "Output file does not contain any stream"）。
  - **保持撮影**（`motionevent DOWN` → screencap → `UP`）: screencap 遅延で保持が **2022 ms**（DOWN 23:41:00.110 → UP 23:41:02.132）。`base.png` と `hold.png`/`after.png` は **完全同一**（閾値 40 で差分 nz=0）。
- 判定:
  - **離上後 tail（~24 ms）は screencap 遅延（~1.6 s）では捕捉不能**。screenrecord は当 emulator で空動画を返し frame 単位の実測不可。→ **U-4 相当の frame 実測は [未確定]**（当環境の計測器不足）。
  - タブ行（Race 424,283）で **2 s 保持しても marker の画素差 0**（#225 の tab marker bbox x[384..490] y[263..342] 域と重なる座標だが差なし）。現行 emulator のビルド（別レーンが #234 ⑤/v695 を進行中の可能性）でタブが marker を出さない、または座標/当たり帯がずれている疑い。→ [未確定]。
- 陰性対照: `base` vs `hold`（2 s 保持）= **差分 0**。→ 「押下中に marker が出る」ことすら当座標では観測できず（#225 の別ビルド証拠と不一致）。
- 未確定: ①離上後 tail の実 ms（計測器: screenrecord が使える環境 or 高速 screencap が要る）、②現行ビルドのタブ marker の有無（#225 証拠との差）。

## 来歴

- 2026-12-07 起票。`docs/evidence/234/logcat-234-b.txt`（汎用 logcat）＋ `ui_button.cpp/.h` の読み。新規 probe 無し（ログとコードのみ）。数値は原文のまま（touch は `.fff` 秒、EGL は avg/min/max/count）。
- 2026-12-08 追補: 短タップ（96 ms）＋ screenrecord（空動画）＋保持 screencap（差分 0）。frame 実測は計測器不足で [未確定]。
- 効くチケット: **#234 ③**（押下 marker）・**t#228**（Done marker）。tail の可視検証は速いタップを撮れる環境（screenrecord が動く端末）が必要。
