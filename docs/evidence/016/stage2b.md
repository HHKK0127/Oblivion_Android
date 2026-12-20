# #016 段2b — Race トグル変更時のみの live apply（2026-12-20）

## 対象

- `app/src/main/cpp/game/chargen_live_apply.h`（新規）: `applyRaceLiveOnChange(NpcManager*, Player&, previousRaceID, selectedRaceID)`。
  `selectedRaceID == 0` または `selectedRaceID == previousRaceID` なら何もしない。異なる時だけ `applyRaceToPlayer` を呼び、成功時に `player.raceFormID` を更新する。
- `app/src/main/cpp/engine/renderer.cpp`: `Renderer::onTouchEvent` の `RaceSexPanel::RACE_TOGGLE_ID` タップ経路だけに配線。`cycleRaceFromTap` の前後で `selectedRaceFormID()` を比較し、変化時のみ `applyRaceLiveOnChange` を呼ぶ。毎フレーム経路・スライダー経路・commit 経路には追加していない。
- `app/src/main/cpp/tests/race_sex_panel_tests.cpp`: 段2b の host pin 4 件を追加。

## 発火条件

- Race トグル（`RACE_TOGGLE_ID`）のタップで `selectedRaceFormID()` が変わる時のみ。
- 同じ race を選び直した場合（`raceAfter == raceBefore`）、または race 未選択（0）では再適用しない。
- 毎フレームの描画更新、スライダー操作、他のトグル（Gender / Style / Eyes 等）では呼ばない。
- Gender 変更で `applyRaceToPlayer` を呼ぶのは従来どおり commit 経路の `chargen::commit` 側（段2a で体格を性別別に選択）。

## 属性基礎値の上書きと根拠

- race が変わった時は `applyRaceToPlayer` による race のフル適用（属性基礎値・skill・spell・HP・体格）で上書きする。
- 根拠:
  - `tmp/re/v714_attr_layout.md`: RACE `ATTR` は 16 B = male 8 属性デルタ + female 8 属性デルタ。属性順は Str/Int/Wil/Agi/Spd/End/Per/Luck。PC の level-1 HP は Endurance × 2.0。
  - `tmp/re/v719_b37d00.md`: `[0xB37D00]` は INI `iClassCharactergenClass` の値 = formID `0x230E6`（CharactergenClass）。読み手 5 件はすべて `cmp [class+0xC], [0xB37D00]` であり、race の formID は比較しない（race 線は確定負）。v752 の裁定どおり commit 側の class 一致 skip は「race が live apply 済み」を意味する想定であり、段2 では race 変更時に先にフル適用しておく。class guard 自体は段3（実機確認後）。
- 同値・0 選択で再適用しないため、属性編集を消さない。race を実際に変更した場合は v714 の基礎値で上書きされる（host pin `race live: race change overwrites prior attribute edit`）。

## スライダーの扱い

- race 変更で FaceGen スライダーの値は初期化されない。
  - `RaceSexPanel::setSelectedRaceIndex` → `refreshIndexRanges()` は Style/Eyes トグルの範囲（HNAM/ENAM 件数）だけを更新し、Slider 要素の `value` には触れない。
  - renderer の Race トグル経路は `cycleRaceFromTap` と `applyRaceLiveOnChange` のみで、スライダー配列の初期化は行わない。
- host pin `race live: race toggle keeps slider values unchanged` が、Random で非 0 にした 90 スライダー値が Race サイクル前後で一致することを確認。
- スライダー操作（ドラッグ等）では `applyRaceToPlayer` を呼ばないため、属性基礎値の編集は保持される。

## 検証

```text
$ OBLIVION_HOST_JOBS=6 OBLIVION_RUST_SKIP_BUILD=1 \
  OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
  OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh
...
--- SUITE: RaceDecodeTests ---
Total: 43 | Pass: 43 | Fail: 0
--- SUITE: EsmLayoutTests ---
Total: 405 | Pass: 405 | Fail: 0
--- SUITE: EsmBehaviorTests ---
Total: 34 | Pass: 34 | Fail: 0
--- SUITE: RaceSexPanelTests ---
Total: 171 | Pass: 171 | Fail: 0
...
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
HOST_RC=0
```

- 全 62 suites ALL GREEN。新規 pin（`RaceSexPanelTests` 167 → 171）:

```text
[RaceSexPanelTests] [PASS] race live: changed race applies full race (base attrs/HP/physique)
[RaceSexPanelTests] [PASS] race live: same race / zero selection does not re-apply
[RaceSexPanelTests] [PASS] race live: race change overwrites prior attribute edit
[RaceSexPanelTests] [PASS] race live: race toggle keeps slider values unchanged
```

- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (8 device-only TU(s))`
- `python3 scripts/precheck.py` → `precheck: OK`
- `git diff --check` → exit 0

## 未確認

- 実機受入（端末未接続）。`#003` と同梱で、端末復帰後に `#016` 段2b の live apply（ログ `chargen race live apply:`）とスライダー保持を確認する。
- 段3（class guard: `classFormID == 0x230E6` で commit の race 再適用を skip）は段2b の実機確認後に実装する。`#016` は `in_progress` のまま。
- Legacy UI（`UICharacterCreation`）側の commit 経路は段2b の live apply 対象外（RaceSexPanel のトグル経路のみ）。
