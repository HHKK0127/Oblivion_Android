# #234 item 3 — Done marker の再撮と「固着なし」の確認（2026-12-07）

- 対象 APK: `app-debug.apk` sha256 `7bb09f4d66ed4d1b67a86a43bf3f96e8d71eb3026a4695ebc583a25cd92fb8bf`（commit `53706453 fix(chargen): restore the UIButton default fill alpha (0.9)`。marker 本体は `76c3dd6d` の part B）。
- 条件: `1920x1200 / density 240 / emulator-5554`。単独 run（`/tmp/opencode/capture_234b.sh`、`capture_meta.txt` 更新済み）。
- 計測は自前 PNG デコード（PIL なし）。

## marker 実寸（Done 押下）

- `04_done_downhold` − `01_main_nopress` の **閾値>30 差分 = 3264 px / bbox `x[586..691] y[1001..1037]` = `106x37` device**。
- Done の device 矩形 `x[528.75..750] y[982.5..1037.5]` の**内側**（marker 下端 1037 ≤ Done 下端 1037.5）。
- → **クリップ節（`app/src/main/cpp/ui/ui_button.cpp:152-156` `h = btnSize.y − 15·s`）が効いている**。計算一致: `w = min(text/1.25+30, 85)*1.25 = 106`、`h = 64*1.25=80` を `btnSize.y(55) − 18.75 = 36.25 → 37` にクランプ。
- A1 の `85x31` は `s=0.5` の値（既に人間が確定）。現行 `s=1.25` は `106x37`。

## 固着なし

- `01_main_nopress` vs `05_main_after_release` / `01` vs `08_main_after_hair`: **閾値>30 の差分 = 0**（marker ゼロ）。
- **byte-identity は不可**: `cmp` で差が出る。理由は**画面が非静止**（アニメ/レンダ差）で、全画面にサブ閾値ノイズがあるため。
- **ノイズ床 = 13**: **同一状態で 2 連撮**した 2 枚の最大 channel-sum 差は **≤13**（`dup_a` vs `dup_b`）。同じ画面を続けて撮っても 13 まで違うので、バイト同一・pixel 完全一致は成立しない。参考: `01` vs `08` の最大差は **≤20**（別時刻のため床より少し大きい）。
- **閾値の根拠 = 30**: ノイズ床 13（実測の最大 20）より十分上、かつ marker の差（白 `f8f0e0` 対 背景）より十分下に置いた。閾値>30 で:
  - 押下時（`04`/`07`）: **3264 px（106x37）の marker** が検出される。
  - 離上後（`05`/`08`）: **marker 0 px**（初期 Main と同水準、閾値>30 の差が無い）。→ **固着なし** `[確定(観測)]`。
- → バイト同一の代わりに「**ノイズ床（≤13）の上、marker の下の閾値 30**」で比較した（弱めた、と明記）。

## 判定

- 条件 1（marker が Done 矩形内にクリップ）: **PASS**（106x37、下端 1037）。
- 条件 2（離上後に marker が残らない）: **PASS**（閾値>30 の差分 0）。
- 条件 3（byte-identity）: **FAIL（不可）** — 画面のサブ閾値ノイズで初期 Main と離上後もバイト差。**Pixel 閾値30 の代替で判定**（弱めた、と明記）。

## Done hover (#234 ③) — 2026-12-07 / APK 6529239e

- `v702`/`v705`/`v706`: 原作 Done は marker ではなく `button_long_on`（`shared_button_long_on.dds` 256x64、描画域 174x46、src crop (0,0,176,51)、**無クリップ**）。
- 実装: Done の `setMarkerTexture` を外し `setHoverOverlay(doneHoverTex,176,51)`（無クリップ）に。marker 経路の clip は据え置き。
- 実測（`04_done_downhold` − `01_main_nopress`）: **n=10852 / bbox x[529..745] y[983..1040] = 217x58 device**（旧 marker は 106x37）。幅 217=174 canvas×1.25、Done 下端 1037.5 を約 2.5 device 超える（＝**はみ出しが正典**）。

## #225: タブ遷移は UP 発火 — 2026-12-07 / APK fb6421a5

- 原作のクリックは UP（v701: `0x5823B1 57` / `call 0x4031E0` mode=2 / `0x58251B cmp [esp+0x48]`）。
- 実装: `renderer.cpp` の DOWN では押下のみ（marker 表示）、UP で**離上がボタン内のときだけ** `handleClick`。
- 実測（chargen Main `17` 基準）:
  - タブ DOWN 保持（`20`）: 5222px bbox x[384..490] y[263..342] = **107x80 = 行 marker、ページ遷移なし**。
  - タブ UP（`21`）: 103415px 626x775 = **Race ページへ遷移**。
  - 陰性対照（`17 → 18` 行外 MOVE 保持 → `19` 離上）: `17 vs 19` = **0px（遷移なし・離上後 marker 消灯）**。保持中 `18` は marker が残る（port は MOVE を button に転送しない＝`pressed` 維持。原作は位置ベース mouseover）。**→ t#230（tsumugi `#230`。旧 ai-todo `#230`＝ラベル色＝tsumugi `#51` とは別。押下中に行外へ出ても marker が消えない、優先 low）**。
- **注意: Done は UP でコミットし chargen が閉じる**。1 run で Done を叩くと以降の撮影は in-game になる。Done を使う run は、次の撮影の前に chargen を開き直すこと（`15`/`16` がこれで in-game になった）。
