# docs/evidence/234 — 撮影物の索引

複数レーンが同じ `234/` に追記したため、**番号が衝突している**（`01`/`04`/`07`/`15`〜`21` が 2 系統）。
帰属は各 `capture_meta*.txt` と `README_234_nostick.md` を根拠にする。ファイルは動かしていない。

端末はすべて Fire HD 10 `G0011K0602760BPN`（API 28, armeabi-v7a）または emulator-5554（API 34）。
`wm size` = 1920x1200、density 240。画面座標は device px。

## A. Done marker 保持（#234 ③ / t#228、APK `fb6421a5…` / `7bb09f4d…`）

| ファイル | 内容 |
|---|---|
| `01_main_nopress.png` | chargen Main、無押下の基準 |
| `04_done_downhold.png` | Done 押下保持。marker 106x37 device（bbox x[586..691] y[1001..1037]）|
| `05_main_after_release.png` | 離上後。基準との閾値>30 差分 0（固着なし）|
| `07_done_downhold_hair.png` | Hair ページで Done 保持 |
| `08_main_after_hair.png` | Hair から戻った後。差分 0 |

- 座標: Done device rect `x[528.75..750] y[982.5..1037.5]`、中心 `(639,1010)`。
- 閾値>30。ノイズ床 ≤13（同一状態の 2 連撮の最大差）。byte-identity は不可（画面が非静止）。
- 詳細: `README_234_nostick.md`。

## B. Face の Random/Reset（#234 ③ / t#228、`capture_meta_b.txt`）

| ファイル | 内容 |
|---|---|
| `01_before_fill.png` / `04_before_fill.png` / `07_before_fill.png` | 各ページの無押下基準 |
| `02_race_downhold.png` / `03_race_page.png` | Race 行の押下と遷移 |
| `06_hair_page.png` | Hair ページ |
| `09_main.png` / `10_face_page.png` | Main / Face ページ |
| `11_face_random_downhold.png` | Face Random 押下保持（FAMILY target -1 で遷移しない → marker 観測可）|
| `12_face_random_released.png` | 離上後 |
| `13_done_press_fill.png` | Done 押下（marker ではなく塗り）|
| `14_face_after_done.png` | Done 後 |

- Face 行の中心: Random `(436,534)` / Reset `(436,650)` / Done `(639,1010)`。
- APK sha256 `f9ad4702596402967b4d030685528468e86700c964d42be62674ada753289255`、script sha256 `9e788441…`。

## C. launcher / HUD / spell（#4 残件、`capture_meta_c.txt`）

| ファイル | 内容 |
|---|---|
| `15_launcher_before.png` | launcher、押下前 |
| `16_launcher_hold.png` | Play を 3 s 保持（1.5 s 時点）|
| `17_launcher_after_title.png` | 離上後（title へ遷移）|
| `21_hud_first_frame.png` | HUD 初回フレーム（fixture ESM → New Game → chargen → Done → Yes）|
| `18_spell_mag_before.png` / `19_spell_mag_hold.png` / `20_spell_mag_after.png` | MAG (CastSpellButton 1764..1897,733..866) の押下前 / 保持 / 離上後 |

- APK `13:06:07` sha256 `6193681d…395a`。
- launcher Play 行 `(676..1238, 395..455)` の変化 86.91%（全画面 2.21%）。MAG は保持 15.24%、離上後 0.00%。
- SpellSelectionPanel は fixture ESM では SpellManager 0 spells のため開かない（実 ESM が必要）。
- Done 確認ダイアログの Yes は bodyRect 中央 `x=960` でタップ成立。

## D. タブ marker（#225、`README_234_nostick.md`、APK `fb6421a5…`）

| ファイル | 内容 |
|---|---|
| `17_chargen_main.png` | Main の基準 |
| `18_tab_drag_out_hold.png` / `19_tab_drag_out_released.png` | 行外 MOVE 保持 / 離上（遷移なし・marker 消灯）|
| `20_tab_down_hold.png` | タブ DOWN 保持（107x80 の行 marker、遷移なし）|
| `21_tab_up_race.png` | タブ UP（Race ページへ遷移）|
| `15_tab_drag_out_hold.png` / `16_tab_drag_out_released.png` | 行外ドラッグ保持 / 離上（**未追跡**。他レーンが追跡するまで README のみ）|

## E. その他

- `screen_title.png` / `screen_settings.png` / `screen_hud.png`: 各画面のスクショ。
- `wm-size.txt`: `wm size` / `wm density` の一次資料。
- `logcat-234.txt` / `logcat-234-b.txt`: A/B レーンの logcat。
- `capture_meta.txt`（A）/ `capture_meta_b.txt`（B）/ `capture_meta_c.txt`（C）: APK sha・script sha・座標・端末。

## #228 の比較基準

`04_done_downhold`（Done 保持）の**81.65% は marker + 塗り抑制（label gold / overlay）の合成**。
marker を撤去した後の目標は「塗りのみ（marker なし）」で、**変化率が下がるのは退行ではない**。
比較は同一座標・同一保持時間で行い、marker の有無を別項目として見る（`#228` 本文の基準値）。

## 命名衝突の注意

`01`/`04`/`07` は A（Done marker）と B（Face）の 2 系統、`15`〜`21` は A/B/C の 3 系統が同名番号を持つ。
ファイル名の接尾辞（`_main_nopress` / `_before_fill` / `_launcher_*` / `_tab_*` / `_spell_*`）で区別する。
新規撮影は `capture_meta_<lane>.txt` を分け、番号は衝突させない。
