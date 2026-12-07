# docs/evidence/18

- `fixture988.esm` は `.gitignore:16` の `*.esm` に一致する（whitelist `!docs/evidence/fixtures/*.esm` はこのディレクトリには効かない）。合成 fixture（`tools/host_tests/make_fixture_esm.py` 由来、Bethesda データを含まない）なので `git add -f docs/evidence/18/fixture988.esm` で追跡する。パス指定 `git add` だけでは静かに落ちる。
- `05_emulator_chargen_fixture988.png` / `06_emulator_loose_fixture.txt`: emulator-5554 (API 34) の loose 経路で 988 B fixture を受理し、New Game から chargen に到達した記録。
- `07_title_menu_drawn_row.png`: タイトルメニューの描画位置（y≈792）とヒット矩形（y=916..970）のずれ（#233）。
