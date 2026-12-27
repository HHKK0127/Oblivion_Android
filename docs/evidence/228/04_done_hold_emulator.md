# #228 Done 押下 feedback の再検証（emulator・2026-12-27）

端末待ちだった `docs/evidence/device_queue/2026-12-13_plan.md` §8-1（Done に marker が無いこと・
hover が `button_long_on` であること）を `device: emulator` で検証した。
**実機 `G0011K0602760BPN` は `#355` の OOM で未確認。**

## 条件

- `emulator-5554` / `Pixel_API34` / `1920x1200`（物理）/ `240dpi`（`wm size reset`）
- APK: stage 3b（md5 `4a32dedcb61d2d5bbf796ef505823376`、`docs/evidence/008/README.md`）
- Done rect（`DONE_X=323, DONE_Y=591, 177x44` canvas × s=1.25 + panelOrigin (125, 243.75)）:
  device `x 528.75..750.0`, `y 982.5..1037.5`
- 手順: chargen Main 表示 → base 撮影 → `input motionevent DOWN 639 1010` → 1.5 s 保持 →
  hold 撮影 → `input motionevent UP 639 1010` → 1 s → release 撮影
- 画像: `04_emulator_base_1920x1200.png` / `04_emulator_hold_1920x1200.png` /
  `04_emulator_release_1920x1200.png`

## 実測

| 比較 | 範囲 | 変化画素 (>16) | max | mean |
|---|---|---|---|---|
| base → hold | Done rect `x528-750, y980-1040` | **10530 / 13320（79.05%）** | 193 | 47.527 |
| base → hold | whole panel `40-830, 80-1080` | 10530 / 790000（1.33%） | 193 | 0.879 |
| base → hold | whole screen | 10530 / 2304000（0.46%） | 193 | 0.786 |

- hold の変化 bbox は `x 529..745, y 983..1039`（Done rect 内。テクスチャの不透明部）。
- 旧値（2026-12-08、Fire HD 10 = 実機、marker ありの APK）は Done rect 内 **81.65%**（mean 148.597）。
  今回は **79.05%**（mean 47.527）へ低下。overlay は `shared_button_long_on`（176×51 canvas）の
  明るいテクスチャで、旧の選択マーカー（`dialog_selection_full`）ではない（`04_emulator_hold_...png`）。
- ログ: `TextureLoader: Loading texture: textures/ui/menus/shared__shared_button_long_on.png (256x64)`
  （06:22:48、chargen 起動時。Done の hover overlay 用）。
- UP 後: `04_emulator_release_...png` に確認ダイアログ `a Player? Yes / No` が表示
  （base との差 2,261,377 px）。Done の DOWN→overlay / UP→click が動く。

## 判定

- Done の押下 feedback は marker ではなく `shared__shared_button_long_on.png` の overlay。
- 変化率は旧 marker 時の 81.65% → 79.05%（低下）。

## 未確認

- 実機 `G0011K0602760BPN`（`#355` の OOM で chargen 到達不可）。emulator 計測のみ。
