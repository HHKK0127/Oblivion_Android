id: v1014
title: addr:code 抽出ノイズの除外規則提案と未収載 7 件の claim 案
claim: v1003 の gate 298 行（addr:code かつ main）に対する 5 つの除外規則は gate unmatched 64 行だけを落とし matched 140 行を減らさない。未収載 7 件は Oblivion.exe .text の実命令を確認でき、rules でも消えない。
status: confirmed
kind: 記録
targets: 0x40DBCB, 0x52AF40, 0x5016D0, 0x50E9D0, 0x507320, 0x62AE3C, 0x511720
evidence: tmp/re/v1003_unmatched_sample.tsv, tmp/re/v1001_code_targets.tsv, tmp/re/v1003_code_ref_audit.tsv, docs/evidence/308/e_ref_audit.log
created: 2026-12-19
split: none
claims:
  - {target: 0x40DBCB, status: confirmed, text: "`0x40DBCB` は .text 実命令 `88 1d b8 33 b3 00` (`mov BYTE PTR ds:0xb333b8,bl`)。直前 0x40DBC5 は `mov BYTE PTR ds:0xb3b77c,bl`、直後 0x40DBD1 は `call 0x4f5db0`。app/src/main/cpp/system/scene_time_throttle.h:39 が参照するラッチ格納 4 連 (0x40DBB9/0x40DBBF/0x40DBC5/0x40DBCB) の最終格納。bl の値の由来と 0xb333b8 の意味名は未確認。"}
  - {target: 0x52AF40, status: confirmed, text: "`0x52AF40` は .text 関数入口の実命令 `55` (`push ebp`)、続く `8b ec` (`mov ebp,esp`)、`83 ec 0c` (`sub esp,0xc`)、`a1 ac 0a b3 00` (`mov eax,ds:0xb30aac`)、`33 c5` (`xor eax,ebp`)。直前 0x52AF3E は `ret`、0x52AF3F は `int3`。rust/crates/vm-handlers/src/lib.rs:98 の known_names は `QuestTarget_UpdateUI` と呼ぶが名前の正否は未確認。"}
  - {target: 0x5016D0, status: confirmed, text: "`0x5016D0` は .text 関数入口の実命令 `83 ec 08` (`sub esp,0x8`)、続く `8b 54 24 20` (`mov edx,[esp+0x20]`)、`56` (`push esi`)、`8b 74 24 18` (`mov esi,[esp+0x18]`)。直前 0x5016CE-0x5016CF は `int3`×2。rust/crates/vm-handlers/src/lib.rs:55 の known_names は `Script_SetActorValue` と呼ぶが名前の正否は未確認。"}
  - {target: 0x50E9D0, status: confirmed, text: "`0x50E9D0` は .text 関数入口の実命令 `51` (`push ecx`)、続く `8b 4c 24 1c` (`mov ecx,[esp+0x1c]`)、`8b 54 24 18` (`mov edx,[esp+0x18]`)、`8d 04 24` (`lea eax,[esp]`)。直前 0x50E9CE-0x50E9CF は `int3`×2。app/src/main/cpp/system/scene_time_throttle.h:59 の記述は本関数入口を指す。"}
  - {target: 0x507320, status: confirmed, text: "`0x507320` は .text 関数入口の実命令 `6a ff` (`push 0xffffffff`)、続く `68 c8 6d 9b 00` (`push 0x9b6dc8`)、`64 a1 00 00 00 00` (`mov eax,fs:0x0`)、`50` (`push eax`) で SEH プロローグ。直前 0x50731E-0x50731F は `int3`×2。rust/crates/vm-handlers/src/lib.rs:63 の known_names は `Script_AddItem` と呼ぶが名前の正否は未確認。"}
  - {target: 0x62AE3C, status: confirmed, text: "`0x62AE3C` は .text 実命令 `80 3d 08 32 b1 00 00` (`cmp BYTE PTR ds:0xb13208,0x0`)、直後 `0f 84 96 00 00 00` (`je 0x62aedf`)。直前 0x62AE3A は `ff d0` (`call eax`)。グローバル 0xb13208 の意味名と分岐の意義は未確認。"}
  - {target: 0x511720, status: confirmed, text: "`0x511720` は .text 関数入口の実命令 `83 ec 08` (`sub esp,0x8`)、続く `8b 4c 24 20` (`mov ecx,[esp+0x20]`)、`8b 54 24 1c` (`mov edx,[esp+0x1c]`)、`8d 04 24` (`lea eax,[esp]`)。直前 0x51171E-0x51171F は `int3`×2。rust/crates/vm-handlers/src/lib.rs:82 の known_names は `SetCameraFOV_Console` と呼ぶが名前の正否は未確認。"}
値表: claims.tsv#5902-5908, targets.tsv

# v1014 — addr:code 抽出ノイズの除外規則提案と未収載 7 件

対象: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` を実測）、`/mnt/d/re/objdump_text.txt`。read-only 解析（抽出器・corpus・app/・rust/ は未変更、commit なし）。

前提の確認:
- 抽出器の実装ファイル `/tmp/opencode/p1_extract.py` は現在存在しない（抽出器はリポジトリ外・未コミット。仕様は `docs/evidence/308/p1_extract.log` に記録）。本報告の実測は `tmp/re/v1001_code_targets.tsv` の 5 列（path/line/target/kind/surrounding）に対する後段フィルタとして行った。
- gate の定義は `scripts/test_code_ref_audit.py:4-9,52-55`（`kind == 'addr:code'` かつ path category `main`）。`tmp/re/v1001_code_targets.tsv` 31,894 行と `docs/data/claims.tsv` 50,757 行から再計算した gate は 298 行、内訳 hypothesis 111 / confirmed 29 / unmatched 158、matched 140。全 addr:code は 1,772 行（matched 1,042 / unmatched 730）。全 31,894 行は matched 1,681 / unmatched 30,213。

## 1. 20 件サンプルの再分類

`tmp/re/v1003_unmatched_sample.tsv` の 20 件は既存分類どおり **抽出ノイズ 13 / コーパス未収載 7 / 住所が実在しない 0**（`category` 列を python で集計）。

抽出ノイズ 13 件のパターン内訳:

| パターン | 件数 | 対象 |
|---|---:|---|
| 4CC・文字列リテラル定数 | 7 | `0x35545844` FOURCC_DXT5, `0x51535453` QSTS marker, `0x434E5452` CNTR marker, `0x504C5952` PLYR marker, `0x38425053` PSD magic, `0x42475852` FOURCC_RXGB, `0x52494148` TAG_HAIR |
| 数値リテラル（float ビット表現・ハッシュ定数・FormID） | 4 | `0x3E800000` float 0.25, `0x3D8F5C29` float 0.07, `0x10325476` SHA-1 初期値, `0x0001BD70` FormID |
| ARGB 色・ビットマスク | 2 | `0xFF888888`, `0xFF7A7A7A` |

- 指示の 4 区分のうち「コメント内の例示」は、20 件サンプルの 13 件には 0 件である。一方 gate unmatched 158 行には `app/src/main/cpp/dialogue/voice_sound_db.h:17` の `* e.g. the formID 0x0018BD5D ...` が 1 行あり、この種の混入は実在する（下の R5 が除去対象にする）。
- gate unmatched 158 には、ブロックコメント継続行（先頭 `*`）が addr:code と判定された行も多い（`scene_time_throttle.h`, `settings_manager.h`, `fader_slot_array.h` 等）。ただしこの 20 件サンプルの未収載 7 件のうち `0x40DBCB` / `0x50E9D0` / `0x62AE3C` はコメント行に書かれた実在 .text アドレスであり、コメント行の一括除外は不可（下の却下例を参照）。

## 2. 提案する除外規則（5 本）と gate 298 行での実測

規則はすべて「抽出後の addr:code 行に適用する」ものとして定義し、`tmp/re/v1001_code_targets.tsv` の `kind` / `target` / `surrounding` のみで判定できる形にした。判定は probe `/tmp/opencode/v1014_probe_v2.py` の実行結果による。

| 規則 | 判定条件（要約） | gate 落ち | うち matched | サンプル抽出ノイズ落ち |
|---|---|---:|---:|---:|
| R1 4CC/format magic | `target` が 8 hex 4 バイトすべて printable ASCII（BE/LE いずれか）かつ `surrounding` が `FOURCC_` / `DDS_MAGIC` / `MAGIC_NUMBER` / `stbi__get32be` / `// "XXXX"` の 4 文字引用 / `Marker`（大文字 M または単語 marker）のいずれか | 34 | 0 | 6/13 |
| R2 float 小数ビット | `target` が `0x`+8 hex の非ゼロ値（`0x00000000` は除外）かつ `surrounding` に `// 0.d+` の小数コメント | 7 | 0 | 2/13 |
| R3 terrain ARGB | `target` が `0xFF`+6 hex かつ `surrounding` に `terrainColor` を含む | 6 | 0 | 2/13 |
| R4 ハッシュ定数 | `target`（小文字化）が SHA-1 の IV/K 10 値（`0x67452301`, `0xefcdab89`, `0x98badcfe`, `0x10325476`, `0xc3d2e1f0`, `0x5a827999`, `0x6ed9eba1`, `0x8f1bbcdc`, `0xca62c1d6`）または CRC-32 多項式 `0xedb88320` | 10 | 0 | 1/13 |
| R5 FormID/例示コンテキスト | `kind == addr:code` かつ `target` が `0x00`+6 hex かつ `surrounding` に `FACTION_EDITORID` を含む、または `e.g.` と `formID` の両方を含む | 7 | 0 | 1/13 |

合計（重複なし）: gate 落ち **64 行**（すべて unmatched）、matched 落ち **0 行**、サンプル抽出ノイズ落ち **12/13 件**。

- gate 298 行の適用前後: 298 行（matched 140 = hypothesis 111 + confirmed 29, unmatched 158）→ **234 行（matched 140, unmatched 94）**。matched は 1 件も減らない。
- 全 addr:code 1,772 行に同じ規則を適用した参考値: 落ち 72 行（gate 64 + info 8、すべて unmatched）、matched 1,042 行は不変。全 31,894 行の matched 1,681 行も不変。
- サンプル抽出ノイズの残り 1 件は `0x52494148`（TAG_HAIR）。4CC 定数を一律に落とすと、claims 一致済みの `0x4D414E52`（TAG_RNAM, v933-015）と `0x4D414E45`（TAG_ENAM, v638a-010）を落とすため、R1 は TAG_ 定数を対象外にしている。

### 却下・不採用の確認（提案規則に含めない）

- 4CC 一律除外: gate 52 行を落とすが matched 4 行（上記 TAG_RNAM/ENAM と `0x55555555`×2）を落とすため却下。
- `0xFFxxxxxx` 一律除外: gate 44 行のうち matched 36 行を落とすため却下（`0xFFFFFFFF` 等の sentinel や `0xFF000000` 等のマスクを含む）。
- コメント行（先頭 `*` / `//` / `/*`）一律除外: gate 41 行のうち matched 8 行を落とすため却下。さらに未収載 7 件のうち 3 件も落とす。
- R2 の初期案（`0x00000000` を含む `// 0.x` 全般）: confirmed の `0x00000000`（blend_settings.cpp:23、`// 0.0f`）を 1 件落とすため却下し、非ゼロ値に限定した。
- R5 を `kind` で絞らない案: info の `addr:stringliteral` 行 `app/src/main/cpp/ui/game_console.cpp:460`（`0x00002DAB`, hypothesis v951-006, `e.g. readbook ...`）を落とすため、`kind == addr:code` 限定にした。

## 3. 未収載 7 件の実命令確認

すべて `/mnt/d/re/objdump_text.txt` の該当行で確認した（`objdump` 表記のアドレスは先頭 0 なしの小文字）。

| アドレス | 参照元（v1003 sample） | 実命令（bytes / text） | objdump_text 行 |
|---|---|---|---:|
| `0x40DBCB` | `app/src/main/cpp/system/scene_time_throttle.h:39` | `88 1d b8 33 b3 00` `mov BYTE PTR ds:0xb333b8,bl` | 17019 |
| `0x52AF40` | `rust/crates/vm-handlers/src/lib.rs:98` | `55` `push ebp`; 続く `8b ec` `mov ebp,esp` | 437011 |
| `0x5016D0` | `rust/crates/vm-handlers/src/lib.rs:55` | `83 ec 08` `sub esp,0x8` | 375450 |
| `0x50E9D0` | `app/src/main/cpp/system/scene_time_throttle.h:59` | `51` `push ecx` | 397004 |
| `0x507320` | `rust/crates/vm-handlers/src/lib.rs:63` | `6a ff` `push 0xffffffff`; 続く `68 c8 6d 9b 00` `push 0x9b6dc8`; 続く `64 a1 00 00 00 00` `mov eax,fs:0x0`（SEH プロローグ） | 386030 |
| `0x62AE3C` | `app/src/main/cpp/system/settings_manager.h:41` | `80 3d 08 32 b1 00 00` `cmp BYTE PTR ds:0xb13208,0x0`; 直後 `0f 84 96 00 00 00` `je 0x62aedf` | 792090 |
| `0x511720` | `rust/crates/vm-handlers/src/lib.rs:82` | `83 ec 08` `sub esp,0x8` | 400671 |

- `0x40DBCB` は直前 0x40DBC5 の `mov BYTE PTR ds:0xb3b77c,bl` と同型で、0x40DBB9/0x40DBBF/0x40DBC5/0x40DBCB の 4 連格納の 4 番目。`bl` の値の由来とグローバル 0xb333b8 の意味名は未確認。
- `0x52AF40` / `0x5016D0` / `0x50E9D0` / `0x507320` / `0x511720` は直前が `ret`/`int3` で関数入口（0x52AF40 は `ret` の直後、他は `int3`×2 の直後）。`rust/crates/vm-handlers/src/lib.rs` の `known_names()` が付ける名前（QuestTarget_UpdateUI / Script_SetActorValue / Script_AddItem / SetCameraFOV_Console）は名前の正否を本タスクでは確認していない。
- `0x62AE3C` は 0x62AE3A の `call eax` の直後にあり、グローバル 0xb13208 の 1 バイト比較で 0 なら 0x62aedf へ分岐する。0xb13208 の意味名は未確認。

## 4. corpus 追加用 claim 案

`tmp/re/v1014_code_uncovered_claims.tsv` に 7 行を出力した（適用はしない提案。抽出器・corpus は未変更）。

- 列: `claim_uid`, `file_id`, `seq`, `target`, `status`, `text`（`docs/data/claims.tsv` と同列）。
- `claim_uid` は `v1014-001`..`v1014-007`、`file_id` は `v1014`、`seq` は 1..7、`target` は既存書式の `0x`+6 hex、`status` は `confirmed`（実命令一致のため）。
- `docs/data/claims.tsv` への適用、`gen_data_tsv.py` の再生成、v1014 本文への claims block 追加はいずれも行っていない。

## 5. 陰性対照

- 規則適用前後で gate matched は **140 → 140**（hypothesis 111 / confirmed 29 の内訳も不変）。unmatched だけが 158 → 94 に減る。
- 規則ごとの matched 落ちは R1..R5 すべて 0 件（合計 0 件）。
- 未収載 7 件のうち規則で落ちるものは **0/7**。5 規則のいずれにも一致しないことを probe で確認した（`0x40DBCB`, `0x52AF40`, `0x5016D0`, `0x50E9D0`, `0x507320`, `0x62AE3C`, `0x511720`）。
- 全 31,894 行の matched 1,681 行も不変（addr:code 限定の適用で 72 行すべて unmatched が落ちる）。
- 抽出ノイズ 13 件のうち 12 件が規則で落ち、残る `0x52494148` は matched 2 件を守るために意図的に残した（上記）。

## 6. 停止条件

- 規則で matched が 1 件でも減る: 最終提案 5 規則では該当なし（初期案 R2 は 1 件落としたため却下・修正済み）。
- 未収載 7 件の実命令が確認できない: 該当なし（7 件すべて `objdump_text.txt` で実命令を確認）。
- 規則が 5 本超: 該当なし（採用規則 5 本、却下例は提案に含めない）。

## 7. 未確認

- `/tmp/opencode/p1_extract.py` は現存せず、規則の実装（抽出器本体への組み込み）は未実施。本実測は `tmp/re/v1001_code_targets.tsv` に対する後段フィルタのシミュレーションである。
- `0x40DBCB` の `bl` の値の由来、`0x62AE3C` のグローバル 0xb13208 の意味名、`known_names()` の関数名の正否は未確認。
- 20 件サンプルは seed 20261218 の 20 件であり、158 行全体に対する除外規則の網羅的な誤除外/残存評価は gate 298 行全体（および参考の全 addr:code 1,772 行）で行ったもので、サンプル外の手動分類はしていない。
