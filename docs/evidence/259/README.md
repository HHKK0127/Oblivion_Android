# #259 空の呪文リストにプレースホルダを出す（2026-12-13）

## 内容

`app/src/main/cpp/ui/spell_selection_panel.cpp` に `render()` を追加し、`spells` が空のとき
content 中央に `No spells known` を 1 行描く。文言は**仮テキスト**（原作の文言は未取得）。
`refresh()` で `Empty spell list: placeholder row will be drawn` をログする。

## 実機確認（エミュレータ）

- 端末: `emulator-5554`（1920x1200 / 240dpi、x86_64、ESM 配置済み）
- APK: mtime `2026-12-13 00:32:11`
- 手順: chargen → HUD → コンソール `clearspells` → MAG 左半分 `(1770,750)` をタップ

```
D Renderer: Player equippedSpells count: 0, knownSpells count: 0
D SpellSelectionPanel: Empty spell list: placeholder row will be drawn
D Renderer: Opened spell selection panel with 0 spells
```

- 画面: `01_emulator_placeholder.png`（パネル中央に `No spells known`）
- 非空の回帰: `equipspell 293582` 後に MAG → `Opened spell selection panel with 1 spells`、
  1 行（`[RES] Argonian Disease Resistance`）が出てプレースホルダは出ない
  （`docs/evidence/249/02_emulator_one_spell.png`）。

## 未確認

- 原作の空リスト文言（未取得）。仮テキストなので、文言が判明したら差し替える。
- 実機 `G0011K0602760BPN` では未確認（2026-12-13 時点で adb 未接続）。
