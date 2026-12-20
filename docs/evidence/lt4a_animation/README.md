# LT-4a — v1019 アニメーション S2 / S3 / S4 実装記録

計測日: 2026-12-20。正典: `tmp/re/v1019_animation_design.md`（S2/S3/S4 の入力・出力）、
入力正典: `tmp/re/v1011_animation_flow.md`、`tmp/re/v945_anim_groups.md`、
`tmp/re/v927_anim_struct.md`、`docs/data/anim_groups.tsv`、`docs/Oblivion_decompiled.c`、
`/mnt/d/re/Oblivion.exe`（PE データ読み取りのみ）。
ベース: `18189bf8`（worktree `lt4a-animation-s234` / branch `lt4a-animation-s234`）。

## 実装内容

### S2 — TESAnimGroup 生成（43 表名前照合 + パック語 + note 解釈）

新規 `app/src/main/cpp/animation/anim_group.{h,cpp}`。

- 43 行表 `0xB102E0` を `kAnimGroups` に埋め込み（name / action_class(+0x04) /
  slot_index(+0x08) / category(+0x0C) / notes[5](+0x10..+0x20)）。ホストテスト
  `S2_TableMatchesCanonicalTsv` が `docs/data/anim_groups.tsv` の全 43 行・全列と
  一致することを検査する。
- 0x436DA0 の `_` 以降切り捨てを `truncateAnimGroupName` で再現し、43 表と
  大文字小文字無視（`__stricmp`）で照合する。一致なしは TESAnimGroup を生成しない
  （`compileAnimGroup` は `ok=false`）。
- KF ファイル名の basename から `0xB102B8`（Sneak/Swim/Fly → state 1..3）と
  `0xB102C8`（HandToHand/OneHand/TwoHand/Staff/Bow → weapon 1..5）の接頭辞を
  大文字小文字無視で取り、state 一致後は残りへ weapon を照合する
  （例: `swimonehandfastbackward.kf` → state=2, weapon=2）。パス区切りは app の
  `/` と原典の `\` の両方を受け付ける。
- パック語 `0x51A9B0` = `(state << 12) | (weapon << 8) | group`。SpecialIdle
  (group 2) は接頭辞にかかわらず `word = 2`（`0x51B490` の iVar6==2 分岐）。
  getter `unpackAnimGroupId`(byte) / `unpackAnimGroupWeapon`((w>>8)&0xF) /
  `unpackAnimGroupState`(w>>12) を提供。
- 期待 text-key 表 `0xB10900`（5 row × 8 category）と category 別件数
  （cat0..7 = 2,2,3,3,4,3,3,5）を持つ。TESAnimGroup は最初の期待 note 一致時に
  生成（`0x51B490` の local_1a4 遅延確保）。`actionTimes` は 0x51AA10 の
  `memset(...,0)` に合わせて 0.0f 初期化、`time > -1.0f`（`0xA30634`）のとき
  notes[column] 行へ格納する。列は notes[actionIndex]、行は `0xB10900[cat][row]`
  で、期待文字列の長さの大文字小文字無視 prefix 一致（`Hit ` / `a:R` の実例）。
- `m:` は先頭 2 文字無視比較、最初の出現のみ `token[2]` を `mFlag` (+0x20) へ。
  `Blend:` は後続の空白 1 個を任意で飛ばして `atol`、`uint8_t` へ cast して
  `blend` (+0x21) へ。
- `Sound:` / `Enum:` は TESAnimGroup 生成後（`local_1a4 != 0` ガード）に処理。
  先頭の `Sound: ` / `Enum: `（prefix 長 + 1 文字スキップ）の後を `,` か空白で
  名前・arg1・arg2 に分割する。
  - Sound: `0x447490`（文字列→SOUN）相当の `SoundIdResolver`（注入可能）を呼び、
    解決 ID 0 は bad note として追加しない。エントリは time (+0x00)、
    byte4 (+0x04) 既定 0xFA（250）、value8 (+0x08) 既定 1.0、id (+0x0C)。
    arg1 は `round(arg1 * 250.0)` を byte4、arg2 は atof を value8 へ。
  - Enum: `0xB109C0` の 16 名表（Left, Right, BackLeft, BackRight, Idle, Aware,
    Attack, Hit, Death, Equip, Unequip, Face, StopSounds, HitShader, RiderSoft,
    RiderLoud）を大文字小文字無視照合し、byte4 に index、value8 に
    `(tokenOffset << 8) | keyIndex` の bit 列（単一行では keyIndex）、id=0。
    未知の名前は bad note。
- 実 text key 文字列の解決: Rust `nif-core` の既存 `NiTextKeyExtraData` 読みは
  原典 `readStringRef` の placeholder（`string_<n>`）を差分オラクルのため固定
  しているので変更せず、S2 用に別 API を追加した（後述）。`parseKFData` が
  `NIFControllerSequence::realTextKeys` へ格納し、S2 は
  `compileAnimGroupFromSequence` で `realTextKeys`（無ければ `textKeys`）を使う。

S2 のスコープ外（v1019 S2 出力に含まれないもの）:
- `0x51B490` 冒頭の AccumRoot/NonAccum priority コピーは S7/S8 側の優先度に
  関わるため未実装（S2 の出力 5 項目には含まれない）。
- category 1 の loop 整合 warning（v1011 §4.2）は S2 の出力項目ではないため
  ログ生成していない（`CycleType` の解釈は既存 `NIFControllerSequence::loop`）。

### S3 — AnimController 登録（packed word キーのマップ）

新規 `app/src/main/cpp/animation/anim_controller.{h,cpp}` の
`AnimController::registerSequence`（`0x474070`）。

- TESAnimGroup の packed word（u16）をキーに `{group, sequence*, sequenceIndex,
  actionClass}` を登録する。group low byte 0xFF と null sequence は拒否する
  （`0x474070` の group != 0xFF ガード）。
- 同じ packed word に別 sequence を再登録したときは、旧 sequence を指す 5 スロット
  の現在 seq を -1、群 packed word を 0 にクリアしてから置換する
  （`0x474070` の `0x47477E`/`0x474B49` 帯の slot クリア）。
- 43 表 +0x04 の action_class を `RegisteredAnimSequence::actionClass` に記録する
  （原典の wrapper `0x473D90` はフラグ記録に留め、未解明の挙動は追加しない）。
- 原典 `0x470960` のマップは引数に map オブジェクトを取るハッシュで、
  `0x474070` は `0x475D80` のロード経路から呼ばれる。app では actor ごとに
  `AnimController` を持てるようマップをインスタンス内に持つ（同一 packed word の
  actor 間混線を避ける）。manager の AddSequence / active 配列 (+0x4C/+0x54) は
  S5 アクティベート側の責務なので本段では持たない。

### S4 — 再生要求・5 スロット確定

`AnimController` の 5 スロット（`AnimSlot`）:
`groupWord`(+0x3C) / `sequenceIndex`(+0xA0) / `actionIndex`(+0x48) /
`pendingParam1`(+0x5C) / `pendingWord`(+0x70) / `pendingParam4`(+0x7C)。
初期値は原典と同じく groupWord/pendingWord = 0x00FF、sequenceIndex = -1、
actionIndex = -1。biped 16 スロット表 `0xB06588`/`0xB06574` は使用しない。

- `playGroup(packedWord, mode, param4)`（`0x477B60`）:
  - group ID = packed word の low byte、43 表の slot_index を `5 -> 0, 6 -> 3`
    正規化（`0x51AA00` / `0x47458F`）。
  - category 0/1: mode 0 は現在スロットを触らず `pendingWord` と
    `pendingParam4` へ保留（遅延・低優先の保留要求）。mode 1 は
    `pendingWord = 0x00FF`、`pendingParam1 = param4` の後に即時配置
    （`0x476260 -> 0x474530`）。その他 mode は no-op。
  - category 2..7: mode に関わらず即時配置（割り込み要求）。
  - 0xFF sentinel / 未登録の割り込み要求 / 範囲外 category はスロットを変えず -1。
    mode 0 の保留は原典同様レジストリ参照前に保留だけ書く。
- `placeSequence(packedWord, forcedSlot)`（`0x476260 -> 0x474530` の配置部分）:
  レジストリから seq を引き、forcedSlot（-1 なら 43 表 slot_index）を
  5 -> 0 / 6 -> 3 正規化してスロットへ `groupWord = packedWord`、
  `sequenceIndex`、`actionIndex = 0` を書く。0..6 以外の slot 引数は拒否。
- `playByName(name)`（`0x5107A0` PlayGroup/name 経路）: 登録済み sequence 名の
  大文字小文字無視一致、無ければ 43 表名一致（`_` 切り捨て後）で登録済み
  packed word を引き、表 slot へ即時配置する（例: `AttackLeft_Chop` 登録時に
  `AttackLeft` 指定で slot 3）。
- `requestPendingIdle(low7, packedWord)`（`0x477DB0` / `0x476380` / `0x475300`）:
  ANAM low7 を `5 -> 0, 6 -> 3` 正規化してスロットを選び、そのスロットへ
  登録 seq を配置する（0..6 以外の low7 は拒否）。v945 の ESM 帰着
  `0=slot0, 1=slot1, 2=slot2, 3=slot3, 4=slot4, 5=slot0, 6=slot3` をテストで固定。
- v1019 S4 の「IDLE low7 の 5/6→5/3 補正」は、v1011 §2.2 / v945 の実測命令
  （`0x47458F`/`0x474594` 等の 5→0・6→3 正規化と `0x477DB0` の low7 0/5 で
  第2引数を 3 に上書き）を指すものとして、スロット正規化 5→0 / 6→3 を実装した。
  `0x477DB0` の第2引数（pending オブジェクト +0x4 に入る値）の意味は
  v945 でも未確定なので、その値自体はモデル化していない（残課題）。
- `0x474530` の active 状態 (+0x44) による遷移/モーフ検証/Blend 秒
  （max(Blend)/30.0、下限 0.01、`0x6C9BA0`/`0x6C4000`/`0x6C4060`/`0x6C5C70`）
  は S5/S6 のアクティベート責務なので本段では呼ばない。本段の出力は
  v1019 S4 の「5 スロットへの配置」= 上記スロット書込み。

### ロード経路の結線（S2/S3）

- `world/world_entity.h`: `WorldEntity::animController`（`unique_ptr<AnimController>`）、
  `WorldLoader::buildAnimController`、`NIFCache::animationPath` を追加。
- `world/world_loader.cpp`: KF ロード時（`cache->animationPath = kfPath`）と
  `loadDynamic` / `loadActor` の skeleton+animator 構築時に
  `buildAnimController` を呼び、各 sequence を S2 でコンパイルして S3 登録する。
  `S2/S3 AnimController path=... groups=N/M failed=F badNotes=B` をログする。
  AnimationPlayer の再生順・U1 の再生結果は変更しない。
- PlayerController / AnimationSubscriber の仮実装（列挙値→index、
  findSequenceByName）は本段では触っていない（S5 アクティベート接続後に置換する
  残課題）。

### Rust — 実 text key 文字列の追加 API（S2 入力）

- `rust/crates/nif-core/src/block.rs`: `ControllerSequence::text_key_block` を
  追加し、`parse_text_keys_sized_at` で `NiTextKeyExtraData` の
  Name/各 value を SizedString として読む。既存 `parse_text_keys`（placeholder
  `string_<n>`）は変更しない。
- `rust/crates/nif-core/src/lib.rs`: `parse_controller_sequence_real_text_keys`
  を追加。既存テスト `controller_manager_resolves_sequences_and_text_keys` に
  実文字列（"" / "start"）と placeholder 不変のアサーションを追加。
- `rust/crates/nif-ffi`: `nif_text_key_list` と
  `nif_parse_controller_sequence_real_text_keys` を追加（既存
  `nif_controller_sequence` ABI は不変）。`nif_ffi.h` の静的 assert と
  `c_abi_check.c` を追随。
- `app/src/main/cpp/assets/nif_types.h` / `nif_parser.cpp`: `realTextKeys` を追加し
  `parseKFData` で上記 FFI を呼ぶ（`textKeys` の placeholder はそのまま）。

## 検証

実行環境: WSL、`OBLIVION_DATA_DIR=/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data`。
ホスト Rust アーカイブは本 worktree の `rust/` を `scripts/build_host_rust.sh`
（`OBLIVION_ALLOW_WSL=1`）でビルド（`rust/target/release/lib*_ffi.a`）。

### 新規ホストテスト `AnimationS234Tests`（21 件）

対象ファイル: `app/src/main/cpp/tests/animation_s234_tests.{h,cpp}`、
`tools/host_tests/host_runner_main.cpp`、`tools/host_tests/run_host_tests.sh`。

実 KF 検体（`Oblivion - Meshes.bsa`、S2 出力は独立に Python で読んだ実測値と照合）:

```text
検体 KF                              seq 名              期待 packed / 主出力
----------------------------------- ------------------- ------------------------------------------------
creatures/horse/idle.kf              Idle                0x0000 cat=1 [0,3.3333335] realTextKeys=start,end
characters/_male/idle.kf             Idle                0x0000 [0,6.0000005]
characters/_male/sneakidle.kf        Idle                0x1000 state=1 [0,1.5]
characters/_male/bowattack.kf        AttackBow           0x0513 weapon=5 cat=7 slot=3
                                                          times[0,0.266667,1.366667,1.433333,1.966667]
                                                          Sound: WPNBowDraw@0.033333 / bowShoot@1.433343
                                                          解決あり events=2 / resolver なし bad=2
characters/_male/handtohandattackleft.kf AttackLeft      0x0114 weapon=1 cat=4 [0,0.2,0.433333,0.666667]
                                                          "a:R" が "a:" prefix 一致
characters/_male/casttargetalt.kf    CastTargetAlt       0x0027 cat=5 slot=1 blend=6 [0,0.4,0.9]
characters/_male/twohandattackbackpower.kf AttackBackPower 0x0318 weapon=3 cat=5
                                                          times[0,0.633333,1.666667]
                                                          Enum 5 件: Right/Left/Right/Left/Right
                                                          byte4=[1,0,1,0,1], value8 bits=[1,2,4,5,6], id=0
characters/_male/swimonehandfastbackward.kf FastBackward 0x2208 state=2 weapon=2
                                                          Sound FSTWaterSwim@0.266666
characters/_male/onehandattackleft_chop.kf AttackLeft_Chop 0x0214（"_" 切り捨てで AttackLeft）
                                                          [0,0.233333,0.4,0.933333]
```

合成検体テスト: 43 表 vs TSV、SpecialIdle 例外（word=2, state=1 weapon=5 でも 2）、
未知グループは TESAnimGroup 非生成、`m:` 初回優先・`Blend:12`/`Blend: 300`→44、
Enum 名/未知 Enum bad、Sound 既定/引数 (`round(0.4*250)=100`, 2.5)、未解決 Sound bad、
未一致 action time の 0 初期化、大文字小文字無視の group/prefix。

S3/S4 テスト: 登録 4 群の lookup/action_class/0xFF・null 拒否、再登録で旧 seq を
指す slot クリア、S4 即時/保留（mode 0 保留・mode 1 で pending クリア+
`pendingParam1` 書込み+即時配置・category 2..7 即時）、未登録即時要求の不変、
name 経路（大小無視・43 表名フォールバック）、low7 正規化
`0->0,1->1,2->2,3->3,4->4,5->0,6->3`、Death(slot 5→0)/SpecialIdle(slot 4) の
スロット確定。

結果（focused runner、復元後）: `Total: 21 | Pass: 21 | Fail: 0`、exit 0
（`focused_restored.log`）。U1 スイートは `AnimationU1Tests` 11/11 PASS のまま
（full suite ログ参照）。

### 陰性対照（2 種、一時改変→実測→復元→focused 21/21 再確認）

1. 段の入力落とし（S2: `compileAnimGroup` で `textKeys` があれば即 `result` を返し
   notes 入力と同等に処理を落とす）
   - `negative_control_a_input_drop.log`: `Total: 21 | Pass: 3 | Fail: 18`、exit 1。
     失敗は S2 実データ 13 + SpecialIdle/合成 2 + S3 2 + S4 3（S2 TESAnimGroup 未生成の
     波及）。S3/S4 へ流れる TESAnimGroup が入力由来であることを示す。
2. 段の出力固定（S4: `placeSequence` の正規化スロットを常に 0 固定）
   - `negative_control_b_slot_fixed.log`: `Total: 21 | Pass: 18 | Fail: 3`、exit 1。
     失敗は `S4_PlayGroupImmediatePendingSlots`（s0=0x0513, s3=0x00ff）、
     `S4_PlayByNamePath`（slot3/slot1/chop が 0x00ff）、
     `S4_IdleLow7SlotNormalization`（s0=0x0000, s4pending=0x00ff）。
- 復元後のソース差分はバックアップと同一（復元後に focused 21/21 と full suite を
  再実行、`focused_restored.log`）。ログは focused runner（`AnimationS234Tests` のみ）の
  生出力で、コマンドは worktree ルートで
  `OBLIVION_DATA_DIR=... /tmp/opencode/lt4a_focus`。

### 静的検査・Rust

- `cd rust && cargo test --offline --workspace` → exit 0、31 suites / 215 passed /
  0 failed（`rust_cargo_test.log`、既存 215 件に S2 実文字列アサーションを追加）。
- `gcc -std=c11 -O1 -Wall -Wextra -Wpedantic -I rust/crates/nif-ffi/include \
   rust/crates/nif-ffi/tests/c_abi_check.c rust/target/release/libnif_ffi.a ...`
  → `nif-ffi C ABI check: all assertions passed`（`c_abi_check.log`）。
- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (8 device-only TU(s))`、
  exit 0（`syntax_check_ui.log`）。
- `world/world_loader.cpp` の host stub 向け `g++ -std=c++17 -fsyntax-only`
  （syntax_check_ui と同じ includes/defines）→ exit 0（手動実施、
  `world_loader_syntax.log`）。
- precheck / `git diff --check` / full suite の結果は末尾の「実行結果」に記載。

### full suite（最終実行）

実行コマンド（worktree ルート）:

```sh
OBLIVION_RUST_DIR=$PWD/rust OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_ALLOW_WSL=1 \
OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
HOST_ARTIFACTS_DIR=/tmp/opencode/lt4a_final2 HOST_LOG_DIR=/tmp/opencode/lt4a_final2/logs \
OBLIVION_HOST_JOBS=12 bash tools/host_tests/run_host_tests.sh
```

結果: `SCRIPT_EXIT=0`、`Compiling 172 TU(s) with -j12`、`Linking host tests`、
`=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`、
63 suite PASSED / 63（`host_tests_full.log` 2696 行）。`AnimationU1Tests` 11/11 PASS
（U1 再生結果の回帰なし）、`AnimationS234Tests` 21/21 PASS、`SurfaceRebuildTests`
25/25 PASS。Data TSV 5 チェック・Original artifacts 3/3 も同ログの実行で PASS。

## 実行結果

- `python3 scripts/precheck.py <変更・追加ファイル>` → `precheck: OK`、exit 0
  （`precheck.log`）。
- `git diff --check`（追跡差分）および `git diff --cached --check`（ステージ後の
  新規ファイル含む）→ exit 0（`diff_check.log`）。
- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (8 device-only TU(s))`、
  exit 0（`syntax_check_ui.log`）。
- `world/world_loader.cpp` の host stub 向け `g++ -std=c++17 -fsyntax-only` →
  exit 0（`world_loader_syntax.log`）。
- `cd rust && cargo test --offline --workspace` → exit 0、31 suites / 215 passed /
  0 failed（`rust_cargo_test.log`）。
- `nif_ffi` C11 ABI チェック → `nif-ffi C ABI check: all assertions passed`、
  exit 0（`c_abi_check.log`）。
- `AnimationS234Tests` focused runner（復元後）→ `Total: 21 | Pass: 21 | Fail: 0`、
  exit 0（`focused_restored.log`）。
- 陰性対照 2 種は上記のとおり exit 1 / 18 FAIL と exit 1 / 3 FAIL、復元後は
  focused 21/21 と full suite ALL GREEN を再確認。

## 未確認・残課題

- 実機 `G0011K0602760BPN`・エミュレータ `emulator-5554` での run、APK/NDK ビルド、
  logcat・画面差分は未実施（ホスト緑は実機確認の代替ではない）。
- S2 の Sound: 解決（`0x447490` の文字列→SOUN ID）は `SoundIdResolver` の注入口のみで、
  実行時 ESM の SOUN テーブル照合は未接続。`WorldLoader::buildAnimController` は
  resolver なしで呼ぶため、`Sound:` を含む KF は現状 bad note として数えられ Sound
  エントリが記録されない（ホストテストではテスト用 resolver で照合を検証）。
- `0x477DB0` の pending 生成時の第 2 引数上書き（low7 0/5 → 3、オブジェクト +0x4）は
  その値の実行時利用が v945 でも未確定のため、スロット正規化（5→0 / 6→3）のみ実装し
  第 2 引数自体はモデル化していない。
- `0x474530` の active 状態 +0x44 による分岐・モーフ検証・Blend 秒計算
  （`max(Blend)/30.0`、下限 0.01）・`0x6C9BA0`/`0x6C4000`/`0x6C4060`/`0x6C5C70` の
  呼出し、manager active 配列 (+0x4C/+0x54)、`0x474070` の manager 生成 /
  AddSequence (`0x6C5760`) は S5/S6 のアクティベート段として本レーンでは実装していない。
- PlayerController / AnimationSubscriber の仮実装（列挙値→sequence index、
  findSequenceByName）は未置換。`WorldLoader` が actor ごとに S2/S3 を構築して
  `WorldEntity::animController` に保持するところまでで、S4 API を実プレイヤー・NPC の
  再生要求へ接続するのは S5 以降の作業。
- S2 の複数行 note（CR/LF 区切り）は行分割で近似。実 KF 検体 9 本はすべて単一行で
  検証済み。0x51B490 冒頭の AccumRoot/NonAccum priority コピーと category 1 loop
  警告ログは S2 出力外として未実装。
- レジストリのスコープ: 原典 `0x470960` は呼出し側オブジェクトのマップを取る形で、
  app では actor 間の packed word 衝突を避けるため `AnimController` インスタンス内に
  持たせた（マップをプロセス共有する場合は S3/S4 変更が必要）。
- 実 KF 9 本での S2 出力は Rust 実文字列 API 経由で検証したが、`NiTextKeyExtraData`
  の placeholder `text_keys` は差分オラクル固定のため変更していない。NIF 内
  `NiControllerManager` 経由の sequence は `parseKFData` を通らないため
  `realTextKeys` が空で、S2 は placeholder の `textKeys` へフォールバックする
  （その場合 note 照合は成立しない）。
