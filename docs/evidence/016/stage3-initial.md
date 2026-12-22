# #016 段3 直後 — 初期表示の既定 race live apply と class guard 逸脱の解消（2026-12-22）

## 対象

- `app/src/main/cpp/game/chargen_live_apply.h`
  - `chargen::applyInitialRaceOnOpen(NpcManager*, Player&, defaultRaceID)` を追加。`player.raceFormID == 0` のときだけ `applyRaceLiveOnChange(..., 0, defaultRaceID)` を呼ぶ（再表示・再 seed では上書きしない）。
- `app/src/main/cpp/engine/renderer.cpp` / `renderer.h`
  - `Renderer::applyInitialChargenRace()`（新規）: `raceSexPanel`/`npcManager`/`playerController` を確認し、`applyInitialRaceOnOpen` が作用したときだけ `setCurrentRaceFormID(player->raceFormID)` と `chargen race initial apply:` ログを行う。
  - `Renderer::setChargenUi(ChargenUi::Panel)`: `seedChargenRaces()` の後（player の current race seed の後）に `applyInitialChargenRace()` を呼ぶ。
  - `Renderer::onGameDataLoaded()`: 遅延 game-data ロードで `seedChargenRaces()` する経路でも `applyInitialChargenRace()` を呼ぶ。
  - 触った関数は `setChargenUi` / `onGameDataLoaded` / `applyInitialChargenRace`（新規）のみ。chargen 系 draw には触れていない。
- `app/src/main/cpp/game/chargen_commit.cpp`
  - commit の skip を `class == 0x230E6 && !genderApplied` に純化。`previousRaceFormID == in.raceFormID` の等値判定を削除（race は見ない）。
- `app/src/main/cpp/tests/race_sex_panel_tests.cpp`
  - 段3 pin を更新（「first apply still runs」→「class==0x230E6 skips without race look」）し、初期適用 pin「race initial: panel open applies default race once」を追加（`RaceSexPanelTests` 174 → 175）。
  - V-664-2 の gender-only 再適用 pin と体格 pin は、male 行の準備を `applyInitialRaceOnOpen` に切り替え（パネル表示時に既定 race が載る renderer 手順に一致）。
- `tools/host_tests/newgame_smoke.cpp`
  - `NpcManager`/`Player` をパネル構築前に用意し、パネル表示時の初期適用（`applyInitialRaceOnOpen` + `setCurrentRaceFormID`）を再現してから commit する。

## 裁定（逸脱の解消）

段3 初回 land（`677d6dd8`）は、skip 条件に `previousRaceFormID == in.raceFormID` を残した（port 固有の意図的逸脱）。理由は「パネルを開いただけの既定 New Game 経路では live apply が走らないため、class だけで skip すると race 属性が一切適用されない」ことだった。

原因は**ガード側ではなく初期表示側**（既定 race の live apply が無い）にある。ガードに例外を足すのではなく、原作文どおりパネルを開いた時点で既定 race を適用する（原因側を直す）ことで逸脱を解消する。

## 実装の意味

- 既定 New Game 経路: パネル表示 → `applyInitialChargenRace()` が既定 race を 1 回適用（`player.raceFormID` が 0 のときのみ）→ 以降の Race トグルは段2b の `applyRaceLiveOnChange` → commit は class guard（`class == 0x230E6`）で skip。二重適用なし・属性編集保持。
- `classFormID != 0x230E6`（段4 の class 選択）→ commit で再適用。
- gender-only → commit で再適用（V-664-2、port に Gender の live apply は無い）。
- 遅延 game-data ロード（パネル表示後に ESM が届く）でも既定 race を 1 回適用する。

## 検証

ホストテスト（実装状態）:

```text
$ OBLIVION_HOST_JOBS=8 OBLIVION_RUST_SKIP_BUILD=1 \
  OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
  OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
  OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh
RC=0
RaceSexPanel Test Results
Total: 175 | Pass: 175 | Fail: 0
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

新規/更新 pin:

```text
[RaceSexPanelTests] [PASS] commit class guard: class==0x230E6 skips without race look
[RaceSexPanelTests] [PASS] commit class guard: class != 0x230E6 re-applies the race
[RaceSexPanelTests] [PASS] commit class guard: class==0x230E6 skips re-apply of live-applied race
[RaceSexPanelTests] [PASS] race initial: panel open applies default race once
[RaceSexPanelTests] [PASS] chargen::commit: gender-only change re-applies the ATTR row
```

陰性対照（`applyInitialRaceOnOpen` を `return false;` に固定して初期適用を無効化）:

```text
RC=1
[RaceSexPanelTests] [FAIL] chargen::commit: gender-only change re-applies the ATTR row: maleRow=0 femaleRow=0
[RaceSexPanelTests] [FAIL] race physique: 4 floats applied by sex (M 1.10/1.20, F 0.95/0.80): M=0 F=0 now=1.000000/1.000000
[RaceSexPanelTests] [FAIL] race initial: panel open applies default race once: once=0 again=0 str=77
RaceSexPanel Test Results
Total: 175 | Pass: 172 | Fail: 3
--- SUITE RESULT: RaceSexPanelTests FAILED ---
=== HOST RUNNER: FAILED (1 suite(s) failed, 0 suite(s) inconclusive) ===
```

初期適用を無効化すると、既定 race を前提とする 3 pin（gender-only ATTR 行・体格 male 行・初期適用）が落ちる。class guard の skip pin は緑のまま（commit は class で skip し、`player.raceFormID` は書き込むが属性は base 40/80 のまま）。

その他ゲート:

- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (8 device-only TU(s))`
- `python3 scripts/precheck.py` → `precheck: OK (2 warning(s))`（Panel レーン + renderer.cpp の WARN、exit 0）
- `git diff --check`（変更 7 ファイルのみ）→ exit 0

## newgame smoke と golden 更新

landed commit `2077080c` の clean tree で smoke を採取（`tools/host_tests/run_smoke.sh`、linux-gnu）。`raceChanged`/`raceApplied` が `true` → `false` に変わった（既定 race はパネル表示時に適用済みで、commit は class guard で skip する）。属性/HP/spell は不変（初期適用は `applyRaceToPlayer` の同じ経路）。

```text
$ diff /tmp/opencode/016_smoke_landed.json docs/evidence/golden/newgame-no-esm.json
5,6c5,6
<   "raceChanged": false,
<   "raceApplied": false,
---
>   "raceChanged": true,
>   "raceApplied": true,
```

golden は `docs/evidence/golden/newgame-no-esm.json` を理由付きで更新（`test(golden): #016 default race applied at panel open` の単独コミット）。`sliders` は 90 個のまま、`pageCount`=21 / `itemCount`=118 は不変。

## 未確認

- 実機受入は未実施（端末未接続）。端末復帰後に `#003` と同梱し、`chargen race initial apply:` ログと、Race トグル未操作で Done したときの race 属性/HP 適用（初期適用）を確認する。
- 段4（class 選択メニュー）は未実装。`classFormID != 0x230E6` 経路はテストの合成値のみ。
