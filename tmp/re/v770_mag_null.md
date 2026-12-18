id: v770
title: v770 — MAG（CastSpellButton）onClick が false になる原因（#4）
claim: 判定語彙: [確定(アドレス)] / [確定(ソース)] / [確定(命令)] / [確定(負)] / [部分確定] / [推測]。exe アドレスは 6 桁。
status: confirmed
kind: 確定
targets: 0x5A6B00, 0x57D480, 0x5A6780, 0xA6BEE4, 0x3EC, 0x400000, 0x57B950, 0x582160, 0x589B70, 0x590420, 0x5A6040, 0x5A67AD
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-09
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 原作 EXE: `/mnt/d/re/Oblivion.exe`（7,898,624 B / md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` / ImageBase `0x400000`）。zword 取込値 `/home/hirokikogarumai/zword/samples/Oblivion.exe` も md5 一致 → `binary_id` = `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6`。"}
  - {target: 0x5A6780, status: hypothesis, text: "- 原作 EXE に `SpellManager` / `CombatManager` / `PlayerController` / `CastSpell` の**文字列は 0 件**（大小無視）。HUD 構築関数 `0x5A6780` / `0x5A6B00` / `0x57D480` は**4 ポインタを代入しない** `[確定(アドレス)(負)]`。→ 4 経路は **port 固有**。"}
  - {target: 0x5A6780, status: hypothesis, text: "- HUDMainMenu ctor `0x5A6780`: vtable `0xA6BEE4` を `[esi]` にストア（`0x5A67AD`）後は `[esi+28h..90h]` の 0 埋め／即値のみ。**spell/combat/player 系のポインタ代入は 0 件**。"}
  - {target: 0x5A6B00, status: hypothesis, text: "- HUD 生成ヘルパ `0x5A6B00`: `0x582160(1,0)` ×2 → `[eax+60h]==0` ゲート → `push 0x3EC; call 0x589B70`（既存 HUD 取得）→ vtable[0] 破棄 → `0x590420`（XML ロード）等。**4 ポインタ代入は 0 件**。"}
  - {target: 0x57D480, status: hypothesis, text: "- HUD push `0x57D480`（既存裁定 v584）: `0x57B950` ×2（フェード）→ `call 0x5A6B00`（HUD 生成）→ `0x5A6040`（`push 0xFA1` 系）。**4 ポインタ代入は 0 件**。"}
  - {target: 0x5A6780, status: hypothesis, text: "- 条件7（exe に対応する 4 経路があるか）: **無し**。文字列 0 件、HUD 構築 `0x5A6780` / `0x5A6B00` / `0x57D480` に 4 ポインタ代入 0 件 `[確定(アドレス)(負)]`。"}
  - {target: 0xA6BEE4, status: hypothesis, text: "- **前置裁定**: v694（HUD ボタン 4 箇所の由来＝port 独自。原作 XML に対応物なし）／v574・v575（HUDMainMenu vtable `0xA6BEE4`・`0x5A6B00` の生成構造）／v581（`0x5A6B00`＝生成ヘルパ）／v584（`0x57D480` HUD push・`[+8]==1` ゲート、chargen 外）。"}
  - {target: 57b31a16, status: hypothesis, text: "- **ガード導入**: commit `57b31a16`（`Phase 32-34: ... spell UI ...`）。以降 `renderer.cpp:394` の 1 箇所のみ（`grep -rn \"spellManager && combatManager\" --include=*.cpp --include=*.h --include=*.md .` = 1 行）。"}
  - {target: 0x5A6780, status: hypothesis, text: "- **使用ツール**: zword `instructions_at`（`0x5A6780` / `0x5A6B00` / `0x57D480`）・`find_string`（6 語）。`binary_id` = `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6`。"}
値表: claims.tsv#42445-42453, targets.tsv

# v770 — MAG（CastSpellButton）onClick が false になる原因（#4）

- 対象チケット: **#4**（MAG の onClick が false になる原因）。`tsumugi resolve 4` = `NOT_FOUND: ai-todo id "4"`（内部キュー番号。`tmp/re/00_longrun_state.md` の v770 行）。
- 対象アーティファクト:
  - 原作 EXE: `/mnt/d/re/Oblivion.exe`（7,898,624 B / md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` / ImageBase `0x400000`）。zword 取込値 `/home/hirokikogarumai/zword/samples/Oblivion.exe` も md5 一致 → `binary_id` = `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6`。
  - port（**読むだけ。編集禁止**）: `app/src/main/cpp/engine/renderer.cpp` / `renderer.h` / `app/src/main/cpp/game/player_controller.h` / `player_controller.cpp` / `app/src/main/cpp/jni_bridge.cpp`。
- 取得手段: zword `instructions_at` / `find_string`（exe）＋ port ソースの実読（`[ソース]`）。`app/` は非接触。
- 判定語彙: `[確定(アドレス)]` / `[確定(ソース)]` / `[確定(命令)]` / `[確定(負)]` / `[部分確定]` / `[推測]`。exe アドレスは 6 桁。

---

## 事実

### 0. 結論の骨子

- onClick のガード `spellManager && combatManager && playerController && playerController->getPlayer()`（`renderer.cpp:394`）の 4 項は、**いずれも port の `Renderer` / `PlayerController` の所有メンバで、singleton getter ではない** `[確定(ソース)]`。
- 4 つの生成は **1 関数 `Renderer::initGameSystems()`（`renderer.cpp:609`）の末尾**で、**`spellManager` → `combatManager` → `playerController` → `player`** の順に行われる `[確定(ソース)]`。**この順はガードの順と一致する**。
- **`Renderer::init()` が `initGameSystems()` で失敗すると renderer は破棄され Java に handle 0 が返る**（`jni_bridge.cpp:75-81`）→ **HUD 自体が存在しない**。「MAG ボタンが押せる」＝ `init()` 成功＝ 4 つとも non-null。よって **既定経路で onClick が false になることはない** `[確定(ソース)(負)]`。
- **初期化順の欠陥でも「未初期化」でもない**。false を生むのは (a) init 失敗（HUD 無し）か (b) teardown（`cleanup`、HUD 無し）のみで、**ボタンが押せる状態では unreachable**。
- 原作 EXE に `SpellManager` / `CombatManager` / `PlayerController` / `CastSpell` の**文字列は 0 件**（大小無視）。HUD 構築関数 `0x5A6780` / `0x5A6B00` / `0x57D480` は**4 ポインタを代入しない** `[確定(アドレス)(負)]`。→ 4 経路は **port 固有**。

### 1. CastSpellButton の onClick 本体と 4 経路

出典: `app/src/main/cpp/engine/renderer.cpp`（行番号は現行）`[ソース]`。

- onClick 本体は `Renderer::resize()`（`renderer.cpp:186`）内、`renderer.cpp:392-445`。`castSpellButton->setOnClick([this]() { ... })`。ガードは `renderer.cpp:394`:

```cpp
if (spellManager && combatManager && playerController && playerController->getPlayer()) {
```

- ガード false 側のログは `renderer.cpp:443`（`"Cast spell button pressed - SpellManager not available"`）。

| # | 項 | 実体 | 種別 | 出典 |
|---:|---|---|---|---|
| 1 | `spellManager` | `std::unique_ptr<SpellManager>` | `Renderer` の private **メンバ** | `renderer.h:186` |
| 2 | `combatManager` | `std::unique_ptr<CombatManager>` | `Renderer` の private **メンバ** | `renderer.h:185` |
| 3 | `playerController` | `std::unique_ptr<PlayerController>` | `Renderer` の private **メンバ** | `renderer.h:189` |
| 4 | `playerController->getPlayer()` | `std::shared_ptr<Player>` を返す **メソッド** | `PlayerController` の所有メンバ `player` を値返し | `player_controller.h:52`（実体 `player_controller.h:88`） |

- 4 項はいずれも **singleton `getInstance()` を経由しない**。項1〜3 は `Renderer` が `unique_ptr` で所有し、lambda は `[this]`（`Renderer*`）でキャプチャして**クリック時にそのメンバを直接読む**。項4 のみメソッドだが、返すのは `PlayerController` が所有する `player`（`shared_ptr`）`[確定(ソース)]`。
- 参考: `Renderer` には getter `getCombatManager()`（`renderer.h:416`）/ `getSpellManager()`（`:417`）/ `getPlayerController()`（`:437`）もあるが、**onClick は getter ではなくメンバを直接参照している**。

### 2. HUD/ゲーム系構築時の 4 ポインタ代入順

**port 側（代入文の出現順）** `[確定(ソース)]`:

1. `renderer.cpp:2417` `spellManager = std::make_unique<SpellManager>();`（直後 `:2418` `initialize(worldManager->getNpcManager())`）
2. `renderer.cpp:2430` `combatManager = std::make_unique<CombatManager>();`（`:2431-2432` `initialize(worldManager, npcManager, spellManager.get())` = **spellManager が先に存在することを要求**）
3. `renderer.cpp:2438` `playerController = std::make_unique<PlayerController>();`（`:2439` `initialize(worldManager)`）
4. `player_controller.cpp:43` `player = std::make_shared<Player>();`（項3 の `initialize()` 内）
   - その後 `renderer.cpp:2446` `combatManager->setPlayer(playerController->getPlayer().get());`（**playerController が先に存在することを要求**）

- 代入順 = **`spellManager` → `combatManager` → `playerController` → `player`**。**onClick ガードの順と完全一致**（ガードは「同じ順で依存を満たした後」を前提にしている）`[確定(ソース)]`。
- いずれも `Renderer::initGameSystems()` の**1 箇所のみ**で生成。`spellManager` / `combatManager` の明示 null 化は無く、`playerController = nullptr` は `Renderer::cleanup()`（`renderer.cpp:8887`）のみ。`player = nullptr` は `PlayerController::cleanup()`（`player_controller.cpp:144`）のみ。→ **代入順の後退・上書き経路は存在しない** `[確定(ソース)]`。

**exe 側（対応物の有無）** `[確定(アドレス)(負)]`:

- HUDMainMenu ctor `0x5A6780`: vtable `0xA6BEE4` を `[esi]` にストア（`0x5A67AD`）後は `[esi+28h..90h]` の 0 埋め／即値のみ。**spell/combat/player 系のポインタ代入は 0 件**。
- HUD 生成ヘルパ `0x5A6B00`: `0x582160(1,0)` ×2 → `[eax+60h]==0` ゲート → `push 0x3EC; call 0x589B70`（既存 HUD 取得）→ vtable[0] 破棄 → `0x590420`（XML ロード）等。**4 ポインタ代入は 0 件**。
- HUD push `0x57D480`（既存裁定 v584）: `0x57B950` ×2（フェード）→ `call 0x5A6B00`（HUD 生成）→ `0x5A6040`（`push 0xFA1` 系）。**4 ポインタ代入は 0 件**。
- 文字列検索: `find_string`（大小無視）で `SpellManager` / `CombatManager` / `PlayerController` / `CastSpell` はいずれも `total=0`。→ **exe に対応する 4 経路は存在しない**。

### 3. onClick 発火時点で null になり得るのはどれか

- 生成は `initGameSystems()` の 1 箇所のみ（項1〜4）。null になり得るのは teardown 経路:
  - `playerController = nullptr`（`renderer.cpp:8887`、`Renderer::cleanup()`）
  - `player = nullptr`（`player_controller.cpp:144`、`PlayerController::cleanup()`。呼び出し元は `~PlayerController`（`:30`）と `Renderer::cleanup()`（`renderer.cpp:8886`）の 2 つだけ）
- 一方 **`Renderer::init()` は `initGameSystems()` 失敗で `return false`**（`renderer.cpp:135-139`）→ `nativeInitEngine` が **renderer を破棄して Java に handle 0 を返す**（`jni_bridge.cpp:75-81`）。handle 0 の間は `resize()` も `startGame()` も呼べず（`jni_bridge.cpp:165-176` の `nativeSetViewport` は handle が renderer でないと `resize()` に到達しない）、**MAG ボタンは生成されない**。
- したがって **「MAG ボタンが存在し、押せる」という条件そのものが `init()` 成功を含意し、その時点で 4 項は全て non-null**（`playerController->getPlayer()` は `initialize()` が `player` を `make_shared` した後に true を返すため non-null: `player_controller.cpp:43-48`）`[確定(ソース)]`。

| 項 | null になり得るか | 既定経路（HUD 到達＝init 成功） |
|---|---|---|
| `spellManager` | teardown のみ | non-null |
| `combatManager` | teardown のみ | non-null |
| `playerController` | `Renderer::cleanup()`（`8887`）のみ | non-null |
| `getPlayer()` | `PlayerController::cleanup()`（`144`）のみ | non-null |

- **分類: 初期化順の欠陥ではない。また「未初期化」でもない。** false を成立させる唯一の経路は「init 失敗」または「teardown」で、いずれも HUD 非表示と同時に起きる。→ **前提「HUD 到達後に null（既定経路で再現）」は本ソースでは成立しない** `[確定(ソース)(負)]`。

### 4. ガードが false になる条件（1 行）

`spellManager==nullptr || combatManager==nullptr || playerController==nullptr || playerController->getPlayer()==nullptr` のいずれかが真のとき false。**既定経路では 4 項とも non-null のため不成立**（`Renderer::init()` 成功＝HUD 存在）。

### 5. port 要件（2 行）

- 4 項は **`spellManager` → `combatManager` → `playerController` → `player` の依存順**で生成し（現状維持）、MAG ボタンは **4 項が全て non-null になってから可視化する**（現状は `startGame()` が `init()` 成功後のみ到達するので満たしている）。
- 「MAG を押しても何も起きない」を直す対象は **ガードではなく**、`renderer.cpp:399` の `if (true)` ブロック内の **`playerSpells.empty()` 早期 return（`:417-420`、既知 spell 0 件でパネルを開かない）** と **`spellSelectionPanel` の有無（`:422`）** である。ガードは触らない。

---

## 判定

- 条件1（onClick の 4 経路がメンバか singleton getter か）: **項1〜3＝`Renderer` 所有メンバ（`unique_ptr`）、項4＝`PlayerController::getPlayer()`（所有メンバ `shared_ptr` を値返すメソッド）。singleton getter は 0 件** `[確定(ソース)]`。
- 条件2（HUD/ゲーム系構築時の代入順）: **`spellManager`(2417) → `combatManager`(2430) → `playerController`(2438) → `player`(player_controller.cpp:43)**。ガード順と一致 `[確定(ソース)]`。
- 条件3（発火時点で null になり得るのはどれか）: **既定経路では 0 件**。teardown で `playerController` / `player` が null になり得るが、その際 HUD は無い `[確定(ソース)(負)]`。
- 条件4（初期化順の欠陥か未初期化か）: **どちらでもない**。HUD 到達＝`init()` 成功＝全項初期化済み `[確定(ソース)(負)]`。
- 条件5（false 条件 1 行）: 事実 §4 のとおり。
- 条件6（port 要件 2 行）: 事実 §5 のとおり。
- 条件7（exe に対応する 4 経路があるか）: **無し**。文字列 0 件、HUD 構築 `0x5A6780` / `0x5A6B00` / `0x57D480` に 4 ポインタ代入 0 件 `[確定(アドレス)(負)]`。

---

## 陰性対照

- **計器の感度確認**: ガード式そのものは**メンバが実際に null のとき false を返せる**。`Renderer::cleanup()` が `playerController = nullptr`（`renderer.cpp:8887`）にする／`PlayerController::cleanup()` が `player = nullptr`（`player_controller.cpp:144`）にする経路を通すと、同名のガードは false になる。一方、既定経路（`init()` 成功→HUD）では 4 項とも non-null で true。
- 差分: **「null が実際に存在する入力」でだけ false を返し、「null が無い入力」で true を返す**ことを確認。→ 既定経路の true は「チェックが効かないから」ではなく「null が無いから」である `[確定(ソース)]`。陰性対照 成立。
- 補助（exe 側）: `find_string` が既知の port 専用識別子 4 語で `total=0` を返すことは、**exe に同名実体が無いこと**の裏取り（`xrefs` 空を「無い」の根拠にしない原則に代えて文字列索引を使用）。

---

## 未確認

- **実機/エミュレータでの MAG 押下ログ**（`"Cast spell button pressed"` / `"SpellManager not available"` / `"No spells available for player"` のどれが出るか）は未取得。RE レーンは端末不使用。`docs/` に該当ログ 0 件（`grep -rln "Cast spell button pressed\|SpellManager not available\|No spells available" docs/` = 空）。
- 「MAG を押しても何も起きない」が実症状である場合、その一次原因（`playerSpells.empty()` / `spellSelectionPanel` null / パネル非描画）は未検証（`[推測]` の域を出ない。STATE.md の「spell パネルは fixture ESM で 0 spells のため未取得」が傍証）。
- orchestrator 前提「既定経路で再現」の出典（どの観測で false を見たか）は未提示。本ソースと矛盾する。
- 原作 EXE 側に **HUD 魔法要素のコード生成クリックハンドラが存在するか**は本裁定のスコープ外（v694 で HUD XML に `button` 0 件は確定済み）。否定条件: コード生成のボタン／魔法ハンドラが見つかれば条件7 を訂正。

---

## 来歴

- **前置裁定**: v694（HUD ボタン 4 箇所の由来＝port 独自。原作 XML に対応物なし）／v574・v575（HUDMainMenu vtable `0xA6BEE4`・`0x5A6B00` の生成構造）／v581（`0x5A6B00`＝生成ヘルパ）／v584（`0x57D480` HUD push・`[+8]==1` ゲート、chargen 外）。
- **ガード導入**: commit `57b31a16`（`Phase 32-34: ... spell UI ...`）。以降 `renderer.cpp:394` の 1 箇所のみ（`grep -rn "spellManager && combatManager" --include=*.cpp --include=*.h --include=*.md .` = 1 行）。
- **使用ツール**: zword `instructions_at`（`0x5A6780` / `0x5A6B00` / `0x57D480`）・`find_string`（6 語）。`binary_id` = `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6`。
- **環境**: `/mnt/d` の 9p が切断（`md5sum /mnt/d/re/Oblivion.exe` = `そのようなデバイスはありません`）→ zword 取込済みコピー（md5 一致）で代用。probe 無し。
- **文書と実装の不一致**: `renderer.cpp:2444-2445` のコメント「created inside the PlayerController constructor above」は誤り。`PlayerController` の ctor（`player_controller.cpp:20-27`）は `player(nullptr)` で、`player` を生成するのは `initialize()`（`:43`）。コメントが指す「above」は `construct` ではなく `initialize`。
