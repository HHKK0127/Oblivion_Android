# #016 段3 — commit の class guard（2026-12-21）

## 対象

- `app/src/main/cpp/game/chargen_commit.h`
  - `chargen::kCharactergenClassFormID = 0x230E6`（iClassCharactergenClass, v719/v752）を追加。
  - `CommitInput::classFormID` の既定値をこの定数にし、コメントを段3 後の意味へ更新。
- `app/src/main/cpp/game/chargen_commit.cpp`
  - commit の race 再適用に class guard を追加。
  - `classFormID == 0x230E6` かつ `previousRaceFormID == in.raceFormID`（段2b の live apply が既に同じ race を載せている）なら `applyRaceToPlayer` を呼ばない。
  - `classFormID != 0x230E6` は従来どおり再適用する（クラス変更時の再構築）。
  - race 未選択（`raceFormID == 0`）は従来どおり適用しない。
  - gender-only 変更（`raceChanged == false`）は V-664-2 の再適用を維持（port の Gender トグルには live apply が無い）。
  - `in.raceChanged` の `player.raceFormID` 書き込みは skip 時も行う。
- `app/src/main/cpp/tests/race_sex_panel_tests.cpp`
  - 段3 の host pin 3 件を追加（`RaceSexPanelTests` 171 → 174）。

## 根拠

- `tmp/re/v731_changecheck_guard.md`: `FUN_005C28F0` の変化ガードは `0x5C2983 cmp [0xB37D00], [[npcBase+0x104]+0xC]`、`0x5C2986 je 0x5C2ABC` で revert 塊を飛ばす。等値でも早期 return せず共通尾へ合流する。`[確定(命令)]`
- `tmp/re/v752_class_cmp.md`: 5 site すべて比較相手は `[[npcBase+0x104]+0xC]`（NPC の TESClass formID）。`0xB37D00` の唯一の書込は static init の `0x230E6`。`[確定(命令)]`
- `tmp/re/v719_b37d00.md`: race formID の線は `[確定負]`。
- 段2b（`docs/evidence/016/stage2b.md`）: Race トグルタップで選択が変わった時だけ `applyRaceLiveOnChange` が走り、成功時に `player.raceFormID` を更新する。→ 同じ race が既に player に載っていることは、live apply 済みの判定に使える。

## class guard の条件（段3 の設計）

原作の「クラス == CharactergenClass なら revert 塊を飛ばす」は、live apply 済みの race を commit で二重適用しないためのガードである。
port は原作の live apply と同じく `player.raceFormID` を印として使い、次の条件で commit の `applyRaceToPlayer` を skip する。

```text
skip = in.raceChanged && (in.classFormID == 0x230E6) && (previousRaceFormID == in.raceFormID)
```

- Race トグルで live apply 済み → skip（二重適用なし、属性編集も残る）。
- パネルを開いただけで Race トグルを触っていない（`previousRaceFormID == 0`）→ 適用する（live apply が走っていないため）。
- `classFormID != 0x230E6` → 適用する（クラス側の派生値を再計算する経路、段4 で意味を持つ）。
- gender-only → 適用する（V-664-2、port に Gender の live apply は無い）。

### 受入文との差分（port 固有の意図的逸脱）

`#016` の受入文は「適用条件は class が 0x230E6 のときのみ（race は見ない）」「race=0 挙動は class 判定へ置き換えて解消する」と書くが、port は skip 条件に `previousRaceFormID == in.raceFormID` を残す。理由:

- 原作はパネル表示中に race の live apply が済んでいるため、commit の class 比較だけで二重適用を防げる。
- port は Race トグルを触らずに Done を押す既定経路（`renderer.cpp` は panel の current race を `player->raceFormID`=0 で seed する。`newgame_smoke.cpp` も同じ）で live apply が走らない。class だけで skip すると、この経路で race 属性が一切適用されない。
- `player.raceFormID &&` は残置（`raceFormID == 0` では `applyRaceToPlayer` が race 不在で false を返すだけで、適用先が無い）。
- 受入文の文言は段4（class 選択）実装時にチケット側で更新する。

## 検証

ホストテスト（実装状態）:

```text
$ OBLIVION_HOST_JOBS=8 OBLIVION_RUST_SKIP_BUILD=1 \
  OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
  OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
  OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh
RC=0
Total: 174 | Pass: 174 | Fail: 0   (RaceSexPanelTests)
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

新規 pin（3 件 PASS）:

```text
[RaceSexPanelTests] [PASS] commit class guard: class==0x230E6 skips re-apply of live-applied race
[RaceSexPanelTests] [PASS] commit class guard: class != 0x230E6 re-applies the race
[RaceSexPanelTests] [PASS] commit class guard: first apply still runs when not live-applied
```

既存 pin で V-664-2 の gender-only 再適用（`chargen::commit: gender-only change re-applies the ATTR row`）と既定クラス 0x230E6 の carry は緑のまま。

陰性対照（`!alreadyLiveApplied` 条件を外した旧挙動）:

```text
RC=1
[RaceSexPanelTests] [FAIL] commit class guard: class==0x230E6 skips re-apply of live-applied race: live=1 applied=1 str=1
[RaceSexPanelTests] [PASS] commit class guard: class != 0x230E6 re-applies the race
[RaceSexPanelTests] [PASS] commit class guard: first apply still runs when not live-applied
--- SUITE RESULT: RaceSexPanelTests FAILED ---
```

注記: 同じ陰性対照 run は `SurfaceRebuildTests` も 24/25 FAIL（`=== HOST RUNNER: FAILED (2 suite(s) failed...)`）。当該 suite は #313 の計測・sleep ベースのホストテストで、本差分（`chargen_commit.*`）をリンクしていない。実装状態の run では 25/25 PASS。本差分の陰性対照は `RaceSexPanelTests` の新規 pin 1 件のみが落ちれば十分で、他 2 pin は別の誤実装（race 等値判定を外す／class 判定を外す）で落ちる。

その他ゲート:

- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (8 device-only TU(s))`
- `python3 scripts/precheck.py` → `precheck: OK (1 warning(s))`（Panel レーン WARN のみ、exit 0）
- `git diff --check` → exit 0

newgame smoke（実装状態・clean tree）:

```text
$ OBLIVION_HOST_JOBS=8 OBLIVION_RUST_SKIP_BUILD=1 \
  OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
  OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_smoke.sh > out.json
SMOKE_RC=0
$ diff out.json docs/evidence/golden/newgame-no-esm.json
SMOKE_GOLDEN_IDENTICAL
```

smoke は `setCurrentRaceFormID(0)` から commit する（`raceChanged=true`・`player.raceFormID==0`）ため、first apply 経路で race が適用され、golden は不変。

## 未確認

- 実機受入は未実施（端末未接続）。端末復帰後に `#003` と同梱し、`chargen race live apply:` ログと commit 後の Endurance/HP で二重適用なしを確認する。
- v720 の commit 副作用 `[player+0x184] = 0`（major カウンタ）と `[player+0x1DC] = 0`（レベルアップ可能フラグ）は `Player` に対応フィールドが無く未実装（本段では触っていない）。
- 段4（class 選択メニュー）は未実装。`classFormID != 0x230E6` 経路はテストの合成値のみ。
