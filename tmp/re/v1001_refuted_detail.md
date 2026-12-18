id: v1001
title: §2b 抽出側 — AJ refuted 8 件の個別化
claim: v954_claim_audit.tsv の refuted 8 件を主張・対象命令・反証命令・差分・現行実装の該当有無に個別化した
status: confirmed
kind: 記録
targets: app/, rust/
evidence: tmp/re/v954_claim_audit.tsv, tmp/re/v954_claim_audit.md, docs/evidence/308/p1_extract.log
created: 2026-12-18

# v1001 — AJ refuted 8 件の個別化

出典: `tmp/re/v954_claim_audit.tsv`（refuted 8 行）と `tmp/re/v954_claim_audit.md` の refuted 一覧（8 行）を突合し、各行を個別の節にした。反証内容は AJ の記録を転記し、現行実装の有無は `app/` と `rust/crates/` の grep で確認した。`docs/claims.tsv` には依存しない。

## v954-024002（`v423_node_layout_ruling.md:16`・分類: 矛盾）

- 主張: `0x6C0B80` / `0x6C0BF0` / `0x6C1FC0` は `mov [ecx+0xc], eax; ret` の single-line setter で、`E8=0` の virtual 登録（vtable entry）である。
- 対象命令: `0x6C0B80` / `0x6C0BF0` / `0x6C1FC0` の `mov [ecx+0xc], eax; ret`（single-line setter）。
- 反証命令: `0x6C0B80` は `0x6c0b80..0x6c0bea` で f32/dword を `+0x00..+0x1c` へコピーして ret（objdump 先頭 `8b 44 24 08`）。`0x6C0BF0` は `0x6c0c18` の `call 0x714f80` の後 16 B コピー。`0x6C1FC0` は fcomp 条件付きで 4 dword コピー。E8=0 と `.rdata/.data` への直接ポインタ 0 件は一致（出現は `.text` 内 `0x6c13eb` 等の即値のみ）。
- 差分: 関数本体が single-line setter ではなく構造体コピー。identity の記載が誤りで、v426 の撤回が正しい。
- 現行実装の該当有無: 該当なし（アドレス依存なし）。`grep -rn -i -E "6C0B80|6C0BF0|6C1FC0|6C2980|6C2A06|6C13EB" app/src/main/cpp app/src/main/java app/src/main/res rust/crates --exclude-dir=graphify-out` はヒット 0。NiNode 型の定義・パーサ自体は `app/src/main/cpp/assets/nif_types.h` と `rust/crates/nif-core/` に存在するが、本主張の vtable/setter アドレスは参照していない。

## v954-024360（`v435_record_layout_ruling.md:26`・分類: 矛盾）

- 主張: `FUN_0040d4d0` は console command handler で、`FUN_00977c50(3)` を呼ぶ no-arg command entry である（唯一の E8 caller は `0x40DEFC`）。
- 対象命令: `FUN_0040d4d0`（`0x40DEFC` から `FUN_00407AE0` を呼ぶ）と `FUN_00977c50(3)` 呼び出し。
- 反証命令: `0x40D74A` が globals `0xB02D50`（TestCameraPath 文字列）/ `0xB02D58`（連番）を読み、`0x40D762 push 0xa30060`（`"%s%03d"`）、`0x40D76E call 0x98208B`（sprintf）、`0x40D77C call DWORD PTR ds:0xa280d8`（CreateDirectoryA IAT）。`0x977C50` は `b0 01 c3`（`mov al,1; ret`）のスタブ。exe strings: file `0x62f260` `"%s%03d"`、`0x63070c` `"TestCameraPath"`。
- 差分: console command handler ではなく TestCameraPath 連番ディレクトリ作成の debug tick。v436 の撤回が正しい。
- 現行実装の該当有無: 該当なし（アドレス依存なし）。`grep -rn -i -E "40D4D0|40DEFC|40D74A|40D762|40D76E|40D77C|977C50|TestCameraPath" app/src/main/cpp app/src/main/java app/src/main/res rust/crates --exclude-dir=graphify-out` は `app/src/main/cpp/system/oblivion_ini_defaults.cpp:194` の INI 既定値 `{"CameraPath", "sDirectoryName", "TestCameraPath", ...}` のみ。debug tick や `%s%03d` ディレクトリ作成の実装は存在しない。

## v954-024773（`v444_case_index_ruling.md:18`・分類: 矛盾）

- 主張: `FUN_0056a3b0` に `FF/4` jump table は無く switch は cmp/jcc linear chain 形式である。`0x56A464` への direct branch は 0 件で fall-through、case index は未確定。
- 対象命令: `FUN_0056a3b0` に `FF/4` jump table が無いこと、および `0x56A464` への direct branch 0 件。
- 反証命令: `0x56A3B4 cmp eax,0x5`、`0x56A3B9 ff 24 85 38 a4 56 00`（`jmp DWORD PTR [eax*4+0x56a438]`、6 cases）。
- 差分: switch 実装形式の記載が誤り（linear chain ではなく `FF/4` jump table が実在、6 cases）。v445 の撤回が正しい。
- 現行実装の該当有無: 実装あり・アドレス依存なし。`app/src/main/cpp/game/condition_system.cpp:1-3,33-66` が `FUN_0056a3b0 @ 0x56A3B0` の literal port で、`switch (op)` に case 0..5 を持つ（`app/src/main/cpp/game/condition_system.h:6,64`、`app/src/main/cpp/tests/condition_tests.h:5` も参照）。一方 `grep -rn -i -E "56A464|56A3B4|56A3B9|56A438" ...` はヒット 0 で、`0x56A3B0` は上記コメントのみ。実装は 6 cases の振る舞いを満たし、jump table アドレスには依存しない。

## v954-044358（`v891_af_book_tags_port.md:137`・分類: アドレス不成立）

- 主張: `0x57815a` で画像フラグ `[esp+0x13]=1` を書く（同行の `0x578144` `push 0xa68af4` "IMG" タグ名は一致）。
- 対象命令: `0x57815a mov BYTE [esp+0x13],1`（バイト列 `c6 44 24 13 01`）。
- 反証命令: `0x57815a` の実命令は `8b 7c 24 3c`（`mov edi,[esp+0x3c]`）。フラグ書込 `c6 44 24 13 01` は `0x578160`。
- 差分: `0x57815a` → `0x578160`（+6 B）。`0x578144` の "IMG" タグは一致。
- 現行実装の該当有無: 実装あり・アドレス依存なし。`grep -rn -i -E "578144|57815A|578160|A68AF4" ...` はヒット 0。IMG タグ処理は `app/src/main/cpp/ui/ui_book_reader.cpp:256`（`name == "img"`）と `app/src/main/cpp/ui/book_image_uv.h:1` に存在するが、本アドレスは参照していない。

## v954-044525（`v904_img_rules.md:16`・分類: アドレス不成立）

- 主張: `0x57815a mov BYTE [esp+0x13],1`（IMG フラグ）。
- 対象命令: `0x57815a mov BYTE [esp+0x13],1`。
- 反証命令: `0x57815a` は `8b 7c 24 3c`（`mov edi,[esp+0x3c]`）。主張の `c6 44 24 13 01` は `0x578160`。
- 差分: `0x57815a` → `0x578160`（+6 B）。v954-044358 と同じアドレスずれ。
- 現行実装の該当有無: 実装あり・アドレス依存なし。`grep -rn -i -E "578144|57815A|578160|A68AF4" ...` はヒット 0。IMG タグ処理は `app/src/main/cpp/ui/ui_book_reader.cpp:256` と `app/src/main/cpp/ui/book_image_uv.h:1` に存在するが、本アドレスは参照していない。

## v954-046357（`v928_facegen_struct.md:67`・分類: アドレス不成立）

- 主張: FGGS → `NPC+0x108`（index 11 × 24 B）。比較 `0x5282dc`、分岐 `0x52838a`/`0x5283da`、サイズ計算 `0x5283f7 shr eax,2`、データコピー `0x52843d..0x52847d`。
- 対象命令: `0x5283f7 shr eax,2`（`c1 e8 02`）。
- 反証命令: `0x5283f7` の実命令は `89 45 e0`（`mov [ebp-0x20],eax`）。`shr eax,2` は `0x5283fa`（`c1 e8 02`）。
- 差分: `0x5283f7` → `0x5283fa`（+3 B）。同行の `0x5282dc` / `0x52838a` / `0x5283da` / `0x52843d..0x52847d` は一致。
- 現行実装の該当有無: 実装あり・アドレス依存なし。`grep -rn -i -E "5282DC|52838A|5283DA|5283F7|5283FA|52843D" ...` はヒット 0。FGGS 解析は `app/src/main/cpp/assets/esm_reader.cpp:692` と `app/src/main/cpp/character/face_gen_data.h:250`（`parseFGGS`）に存在し、テストは `app/src/main/cpp/tests/esm_layout_tests.cpp:2355,2403` にあるが、本アドレスは参照していない。

## v954-048448（`v944_pack_states.md:34`・分類: アドレス不成立）

- 主張: 状態バイト `[process+0x11d]` の全数は 0..10 の 11 値で、5 の即値 setter は `0x655011` / `0x655e95` / `0x655ea9` の 3 箇所。
- 対象命令: `0x655e95 push 0x5` と `0x655ea9 push 0x5`。
- 反証命令: `0x655e95` は `8b 90 70 03 00 00`（`mov edx,[eax+0x370]`）、`0x655ea9` も `8b 90 70 03 00 00`。`push 0x5` は `0x655e9f` (`6a 05`) と `0x655eb3` (`6a 05`)。`0x655011` は `6a 05` で一致。
- 差分: `0x655e95` → `0x655e9f`、`0x655ea9` → `0x655eb3`（各 +0xa）。
- 現行実装の該当有無: 実装あり・アドレス依存なし。`grep -rn -i -E "655011|655E95|655E9F|655EA9|655EB3|655009|654D00|654F10" ...` はヒット 0。`process+0x11D` のゲートは `app/src/main/cpp/game/ai_package.h:141-145`（`processStateAllowsPackageUpdate`、state 0/4/9）、`app/src/main/cpp/game/ai_scheduler.h:132-135`、`app/src/main/cpp/game/ai_scheduler.cpp:239,278` に実装されているが、setter のアドレスは参照していない。

## v954-048449（`v944_pack_states.md:36`・分類: アドレス不成立）

- 主張: `0x655009: 6a 05 ...`（`0x655011: push 0x5` → `0x654d00` 呼出し、関数 `0x654f10` 内）。
- 対象命令: `0x655009` の `6a 05`（`push 0x5`）。
- 反証命令: `0x655009` の実バイト列は `8b 80 70 03 00 00`（`mov eax,[eax+0x370]`）で `6a 05` ではない。`push 0x5` は `0x655011`（`6a 05`）。
- 差分: `0x655009` → `0x655011`（+8 B）。同行の括弧内 `0x655011` は一致。
- 現行実装の該当有無: 実装あり・アドレス依存なし。上記 v954-048448 と同じ grep でアドレスはヒット 0。`process+0x11D` のゲートは `app/src/main/cpp/game/ai_package.h:141-145` と `app/src/main/cpp/game/ai_scheduler.h:132-135` / `app/src/main/cpp/game/ai_scheduler.cpp:239,278` に存在するが、本アドレスは参照していない。
