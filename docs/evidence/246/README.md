# #246 MAG パッチ（呪文 0 件でもパネルを開く）

## 内容

`app/src/main/cpp/engine/renderer.cpp` の MAG（CastSpellButton）onClick から、
`playerSpells.empty()` の早期 return を外す。

```c
if (playerSpells.empty()) {
    LOGD("No spells available for player");
    return;
}
```

## 理由

- 実機ログ（`docs/agent/device_testing.md` の手順）で、呪文 3 件時は `:422` のパネル表示分岐が走ることを確認済み（`#246` note）。
- 呪文 0 件時のみ `:417-420` で無言 return する。原作の呪文メニューは 0 件でも開いて「無い」ことを示すので、**早期 return を外して開かせる**のが canon 側。

## 状態

- **適用済み（2026-12-10）。** 現 master のビルドで Phase 5 を再確認（`Cast spell button pressed` → `equippedSpells 0, knownSpells 3` → `Opened spell selection panel with 3 spells`）した後に当てた。
- 適用したのは差分のみ（`git apply`）。`renderer.cpp` は別レーン所有のため、変更は最小 1 箇所。
- **実機確認済み（2026-12-11）。** 早期 return を一時的に戻した「before」ビルドと、パッチ済みの「after」ビルドの両方で 0 件ケースを撮影。before=無言 return（パネル開かず）、after=空パネルが開く。

## 実機確認（2026-12-11）

呪文状態を空にする test hook `clearspells`（#260、`ui/game_console.*` ＋ `renderer.cpp` ref 1 行）で 0 件経路を再現した。

| ケース | ログ | 画面 |
|---|---|---|
| after・呪文 3 件（回帰） | `Opened spell selection panel with 3 spells` | `01_after_3spell_panel.png` |
| after・呪文 0 件 | `Opened spell selection panel with 0 spells` | `02_after_0spell_empty_panel.png` |
| before・呪文 0 件 | `No spells available for player` | `03_before_0spell_nothing.png` |

- 3 件ケースはパッチ前後で同一（早期 return を踏まない）＝回帰確認であり、修正の証明ではない。
- 修正の証明は 0 件ケースの after/before 対（`02` と `03`）。ログ全文は同ディレクトリの `0*_log.txt`。
- APK: after = mtime 2026-12-11 15:40:24 / sha256 `0f0533a07c09675716cd02905389c9197f363645ff9eb71307b1b33e9e5d08a2`、before = mtime 2026-12-11 16:03:29。

## 当て方（再現用）

```
git apply --check docs/evidence/246/mag_empty_panel.diff   # まず検査
git apply docs/evidence/246/mag_empty_panel.diff
```

- 基準: 作成時点で `app/src/main/cpp/engine/renderer.cpp` == HEAD（`c1d3a9e2` 時点）。他レーンが `renderer.cpp` を変更したら `--check` で確認してから当てる。

## 別増分

- 空リスト（0 件）のときのプレースホルダ表示は #259（基準画像は `02_after_0spell_empty_panel.png`）。
