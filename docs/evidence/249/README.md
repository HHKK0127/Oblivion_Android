# #249 MAG 左半分が仮想スティックに食われる（2026-12-13 修正）

## 原因

`Renderer::onTouchEvent` が **VirtualController → UISystem** の順で当たり判定しており、
右スティック円（中心 `(1735,840)`、ヒット半径 `115.6`）が MAG 矩形
（`(1764,733)` 133x133 → `1764..1897 / 733..866`）の左側を覆っていた。
MAG 左半分のタップは VC が消費し、UISystem に届かなかった。

## 修正（規則: UI 矩形 > 仮想スティック円）

`app/src/main/cpp/engine/renderer.cpp` で 2 ブロックを入れ替え、**UISystem を先に**ディスパッチする。
UISystem が消費したら VC へ渡さない。1 箇所のみ。

## 実機確認（エミュレータ）

- APK: mtime `2026-12-13 00:32:11`
- タップ `(1770,750)` は MAG 矩形と右スティック円の**両方の内側**:
  - `I UISystem: - 'CastSpellButton' at (1764, 733) size (133x133) vis=1 en=1 hit=1`
  - `I Renderer: Touch consumed by UISystem`
  - `D Renderer: Cast spell button pressed` → `Opened spell selection panel with 0 spells`
  - 画面: `01_emulator_mag_left_half.png`
- 回帰:
  - 左スティックのドラッグ `(185,840)→(185,780)` は VC が受ける
    （`D VirtualController: D-pad DOWN: direction=1` / `UP`）→ スティックは壊れていない。
  - ATK タップ `(1825,1100)` は `event consumed by 'AttackButton'` → `ATK button callback fired!`。
  - 呪文 1 件のリスト表示は従来どおり（`02_emulator_one_spell.png`）。

## 未確認

- 実機 `G0011K0602760BPN` では未確認（adb 未接続）。判定順は画面サイズ非依存。
