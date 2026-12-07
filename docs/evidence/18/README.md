# docs/evidence/18

- `fixture988.esm` は `.gitignore:16` の `*.esm` に一致する（whitelist `!docs/evidence/fixtures/*.esm` はこのディレクトリには効かない）。合成 fixture（`tools/host_tests/make_fixture_esm.py` 由来、Bethesda データを含まない）なので `git add -f docs/evidence/18/fixture988.esm` で追跡する。パス指定 `git add` だけでは静かに落ちる。
- `05_emulator_chargen_fixture988.png` / `06_emulator_loose_fixture.txt`: emulator-5554 (API 34) の loose 経路で 988 B fixture を受理し、New Game から chargen に到達した記録。
- `07_title_menu_drawn_row.png`: タイトルメニューの描画行。当初「描画 y≈792 / 矩形 y=916..970 のずれ」と報告したが、画素解析では文字列 y=930..961（center 945）と矩形 center 943.1 は一致しており、ずれは無かった（#233 は誤報として close）。
- `08_arm_timing.txt`: 出荷コード（GRUP を降下しない）の実機計測。Fire HD 10 armv7 で 0.003–0.004 ms、PC 0.000–0.001 ms。31.26 ms は再帰カウント probe（`tmp/opencode/esm_depth.cpp`）の値で、出荷経路の値ではない。
