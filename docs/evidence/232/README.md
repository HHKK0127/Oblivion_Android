# #232 canvasScale 集約 — 確定記録

- 日付: 2027-01-01
- 裁定: #232 の残件は追加のコード変更なしで close する。
- 根拠: `tmp/re/232_canvas_scale.md`（追跡下・commit `e3f41c12`）、`docs/evidence/234/j_canvasScale.diff`。

## 確認結果

- `UIInventoryPanel` / `loading_screen`: commit `16fc1aee` で `UIDrawHelper::canvasScale()` へ置換済み（`ui_inventory_panel.cpp:371-375`、`loading_screen.cpp:117,166,182,214`）。
- `ui_container_menu` / `ui_sleep_wait_menu`: 軸別スケール（`scaleX_`/`scaleY_`）を維持し、min へは潰さない（`tmp/re/232_canvas_scale.md:197-230`）。min 化は非 4:3 で可視の幾何変更（1920x1200 で背景幅 1920→1600、originX 0→160、パネル幅 600→500）を伴うため別裁定。

## 確認水準

1920x1200（s=1.25）、1280x960（s=1.0）、960x480（s=0.5、2:1）の式・コード照合のみ。960x480 では軸別が scaleX_=0.75 / scaleY_=0.50 に対し canvasScale=min=0.50 で差 0.25（min 化の差が最も出る非 4:3・s<1 側）。コード変更なしのため実機・エミュレータ再撮は行っていない。
