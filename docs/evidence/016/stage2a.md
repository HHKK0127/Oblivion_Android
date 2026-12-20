# #016 段2a — RACE 体格 4 floats の player 適用と startingHealth caller 接続（2026-12-20）

## 対象

- `app/src/main/cpp/game/player.h` / `player.cpp`: `Player::raceHeight` / `Player::raceWeight`（既定 1.0）と `Player::RaceBonus.height` / `weight` を追加。`applyRace` が設定し `<= 0` は 1.0 にフォールバック。
- `app/src/main/cpp/game/npc_manager.cpp::applyRaceToPlayer`: `player.isFemale()` で `RaceData` の `maleHeight` / `femaleHeight` / `maleWeight` / `femaleWeight` を選択し `RaceBonus` へ渡す。
- `app/src/main/cpp/assets/esm_reader.h`: `RaceData::startingHealthFor(bool female)` = `2 × attr(kEndurance, female)` を追加（V-664-3、level 1 max health = 2×Endurance）。
- `app/src/main/cpp/ui/ui_character_creation.cpp::loadRacesFromESM`: `displayRace.startingHealth = displayRace.startingHealthFor(false)` を設定（Legacy UI は性別トグル無し・Player 既定 male のため男性行）。
- テスト: `race_decode_tests.cpp`、`race_sex_panel_tests.cpp`、`esm_behavior_tests.cpp`。
- `renderer.cpp` は未変更（段2b で扱う）。

## 実 ESM 実測（read-only）

`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、RACE 15 件すべて DATA 36 B:

```text
コード     EDID          maleH  femaleH  maleW  femaleW
00023FE9  Argonian      1.0300 1.0000   1.0500 1.0000
000224FC  Breton        1.0000 0.9500   1.0000 0.9000
000191C1  DarkElf       1.0000 1.0000   0.9500 0.9000
0001208E  DarkSeducer   1.0000 1.1000   1.0000 1.1000
00038010  Dremora       1.1000 1.1000   1.1000 1.1000
0001208F  GoldenSaint   1.0000 1.1000   1.0000 1.1000
00019204  HighElf       1.1000 1.1000   1.0000 1.0000
00000907  Imperial      1.0000 1.0000   1.0000 1.0000
000223C7  Khajiit       1.0000 0.9500   1.0000 0.9500
000224FD  Nord          1.0600 1.0600   1.1000 1.0600
000191C0  Orc           1.0600 1.0600   1.1000 1.0000
00000D43  Redguard      1.0300 1.0000   1.0300 1.0000
0005308E  Sheogorath    1.0000 1.0000   1.0000 1.0000
00000019  VampireRace   1.0000 1.0000   1.0000 1.0000
000223C8  WoodElf       0.9000 1.0000   0.9500 0.9000
```

- 値域 0.9〜1.1、0 値 0 件。それでも「0 は未設定」として `1.0` にフォールバックする。
- ATTR の Endurance は 7/15 レースで男女差あり（例: Nord male 50 / female 40 → maxHealth 100 / 80）。

## 検証

```text
$ OBLIVION_HOST_JOBS=16 OBLIVION_RUST_SKIP_BUILD=1 \
  OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
  OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh
...
--- SUITE: RaceDecodeTests ---
Total: 43 | Pass: 43 | Fail: 0
...
--- SUITE: EsmLayoutTests ---
Total: 396 | Pass: 396 | Fail: 0
--- SUITE: EsmBehaviorTests ---
Total: 33 | Pass: 33 | Fail: 0
...
--- SUITE: RaceSexPanelTests ---
Total: 167 | Pass: 167 | Fail: 0
...
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===

$ bash scripts/syntax_check_ui.sh
syntax_check_ui: OK (6 device-only TU(s))

$ python3 scripts/precheck.py <変更ファイル>
precheck: OK

$ git diff --check
(exit 0)
```

新規テスト（抜粋）:

```text
[RaceSexPanelTests] [PASS] race physique: 4 floats applied by sex (M 1.10/1.20, F 0.95/0.80)
[RaceSexPanelTests] [PASS] race physique: zero/negative falls back to 1.0
[RaceSexPanelTests] [PASS] race physique: negative fallback / apply / base revert
EsmBehaviorTests: RACE physique male Argonian 1.03/1.05 + female Breton 0.95/0.90 (33/33)
RaceDecodeTests: ImperialStartingHealth 80 / ArgonianStartingHealth60 / DistinctStartingHealthSexRows 12/32 / NoAttrStartingHealthZero (43/43)
```

## 未確認

- 実機受入（端末未接続）。
- 段2b: `renderer.cpp` の Race トグル変更時のみの `applyRaceToPlayer` コールバック配線、race 変更で属性基礎値を上書きするかの原作確認。
- 段3: class guard（`classFormID == 0x230E6` で skip）。段2 の実機確認後、端末復帰時に `#003` と同梱。
- Legacy UI の `applyRaceBonuses` は属性/HP の `createdCharacter_` 適用を従来どおり変えていない（startingHealth は表示用導出のみ）。
