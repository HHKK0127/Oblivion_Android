id: v637
title: v637 — 名前入力（`race_name`）の RE 裁定: SetString の出所・幅上限・`xdefault`・`[menu+0x8ec]` の型
claim: v637 — 名前入力（`race_name`）の RE 裁定: SetString の出所・幅上限・`xdefault`・`[menu+0x8ec]` の型
status: confirmed
kind: 裁定
targets: 0x8ec, 0xFF0, 0x57ff50, 0x28B, 0xB39440, 0xFFFF, 0x0057dd90, 0x005c30c0, 0x005c3dd0, 0x009828c0, 0x00a6d38c, 0x580120
evidence: 確定(命令), 部分確定
created: 2026-11-29
split: none
claims:
  - {target: 0x8ec, status: hypothesis, text: "# v637 — 名前入力（`race_name`）の RE 裁定: SetString の出所・幅上限・`xdefault`・`[menu+0x8ec]` の型"}
  - {target: 0x00400000, status: hypothesis, text: "対象: `Oblivion.exe` v1.2.0416 (Steam)。Ghidra 12.1.4 + GhidraMCP、program `/OblivionStandalone.exe`、image base `0x00400000`。再解析なし。以下の命令列は `disassemble_bytes` / `disassemble_function` の実読、XML は `D:\\re\\race_sex_menu.xml` の実読。"}
  - {target: 0x5C30C0, status: hypothesis, text: "| A `0x5C30C0` の第2引数 | `[確定(命令)]` | text-input の**表示用コピー**（キャレット `0x7F`/`0x7C` 入り）。元は編集バッファ `[+0x18]`（アーム時のタップで空にされる）で、保存名 `[0xB39440]` ではない |"}
  - {target: 0xFF0, status: hypothesis, text: "| C trait `0xFF0` | 名前は `[確定(命令)]` / 意味は `[部分確定]` | XML タグ **`xdefault`**。コードは**存在テストのみ**。値 1.0/2.0 は書かれるが比較されない。名前文字列とは無関係 |"}
  - {target: 0x8ec, status: hypothesis, text: "| D `[menu+0x8ec]` の型 | `[確定(命令)]` | vtable を持たない **0x28B の POD 編集バッファ**。多態クラスではない |"}
  - {target: 0x5C30C0, status: hypothesis, text: "## A. `0x5C30C0` の SetString 第2引数の出所"}
  - {target: 005c30c3, status: hypothesis, text: "005c30c3 MOV ECX,[ESI+0x8ec]      ; text-input オブジェクト"}
  - {target: 005c30ca, status: hypothesis, text: "005c30ca CALL 0x00580120          ; → EAX = 表示用文字列（キャレット入り）"}
  - {target: 005c30cf, status: hypothesis, text: "005c30cf MOV ECX,[ESI+0x30]       ; 対象タイル（race_name）"}
  - {target: 005c30d2, status: hypothesis, text: "005c30d2 PUSH EAX                 ; value"}
  - {target: 005c30d3, status: hypothesis, text: "005c30d3 PUSH 0xfde               ; trait id = \"string\""}
  - {target: 005c30d8, status: hypothesis, text: "005c30d8 CALL 0x0058ced0          ; tile[\"string\"] = EAX"}
  - {target: 0xfde, status: hypothesis, text: "`0xfde` は trait 名テーブル `FUN_0058a1c0` の `FUN_0058a0a0(\"string\",0xfde)` と一致。"}
  - {target: 00580120, status: hypothesis, text: "`FUN_00580120`（`0x580120`）の実体:"}
  - {target: 0x18, status: hypothesis, text: "- `[+0x18]` = 文字データ、`[+0x1c]` = u16 長（`0xFFFF` なら NUL 終端として `strlen`）。"}
  - {target: 0x18, status: hypothesis, text: "- `[+0x18]` を `local_404[1024]` にコピーする。"}
  - {target: 0x5800a3, status: hypothesis, text: "- キャレット挿入（`0x5800a3` 付近）: `local_804[iVar6] = (-(param_1[8] != 0) & 0xfdU) + 0x7f;` → **`0x7F` か `0x7C`** の 1 文字をカーソル位置 `[+4]` に差し込む。"}
  - {target: 004028d0, status: hypothesis, text: "- `FUN_004028d0` で `[+0x20]`（表示用 BSString）へ書き込み、そのデータポインタを EAX で返す。"}
  - {target: 0xB39440, status: hypothesis, text: "→ **SetString の元は「入力中のバッファ + キャレット」**。保存名 `[0xB39440]` への参照は `search_instructions(0xb39440)` で 2 件（`0x009f7b3a`, `0x00a22fa0`）のみで、`0x5c30c0` / `0x580120` からは読まれない。"}
  - {target: 0x5CC200, status: hypothesis, text: "**訂正（`[確定(命令)(negative)]`）**: 初版で「確定 → 再クリックで編集再開しても編集中の文字列は失われない」と書いたが、これは誤り。`race_name` を**非アクティブから**タップすると HandleClick `0x5CC200` の `arg1==10` 分岐が `0x5C2730` を呼び、そこで編集バッファが空にされる:"}
  - {target: 005cc8a3, status: hypothesis, text: "005cc8a3 CMP EBX,0xa"}
  - {target: 005cc8a6, status: hypothesis, text: "005cc8a6 JNZ 0x005cc277"}
  - {target: 005cc8ae, status: hypothesis, text: "005cc8ae CALL 0x005c2730"}
  - {target: 005c2733, status: hypothesis, text: "005c2733 MOV ECX,[ESI+0x8ec]"}
  - {target: 005c2739, status: hypothesis, text: "005c2739 PUSH 0xa2f7ec        ; グローバル空文字列（実読: 先頭 4 バイト 00 00 00 00）"}
  - {target: 005c273e, status: hypothesis, text: "005c273e CALL 0x0057ff20      ; [+0x18] と [+0x20] の両方に \"\" を代入"}
  - {target: 0057ff20, status: hypothesis, text: "`FUN_0057ff20` は SetString で、`0057ff2b LEA ECX,[ESI+0x18]` / `0057ff36 LEA ECX,[ESI+0x20]` に同じ文字列を書く（`0057ff20` の実読）。したがって **アーム時のタップで編集中の文字列は消える**。"}
  - {target: 0x5CC253, status: hypothesis, text: "一方、**アクティブ中の再タップ**は消さない。`0x5CC253 CALL 0x0057d2f0`（`MOV AL,[ECX]; RET` = `[+0]` を返す）が非 0 のとき `0x5CC25D JZ` を落ちて `0x5CC263 PUSH 0; CALL 0x0057dd90`（非アクティブ化）→ `0x5CC270 CALL 0x005c30c0`（表示更新）→ `0x5CC277 CMP EBX,0x5a` → `JNZ 0x005cc8ba`。`0x5C2730` は通らないのでバッファは残る。"}
  - {target: 005c2730, status: hypothesis, text: "> **訂正（2026-11-29, #181 `[確定(命令)(negative)]`）**: 上の「編集中の文字列は失われない」は**誤り**。`FUN_005c2730` の先頭に **`0x5C273E CALL 0x0057ff20`**（`0x5C2733 MOV ECX,[ESI+0x8ec]`＝editor、`0x5C2739 PUSH 0xa2f7ec`=\"\"）があり、editor の `+0x18`（編集）と `+0x20`（表示）を**空化**する（`FUN_0057ff20` は `[this+0x18]`/`[this+0x20]` に arg を代入）。本ノートは `0x5C2743` から読んでおり `0x5C2733`–`0x5C273E` を欠いていた。→ クリック（id10、editor 非 active 時）で編集文字列は**失われる**（race_name 表示も player 名も空）。旧記述は削除せず残す。"}
  - {target: 0x00a6d38c, status: hypothesis, text: "パネル vtable `0x00a6d38c` の **slot 12（+0x30）= `0x005c3dd0`** が文字入力ハンドラ。"}
  - {target: 005c3dd3, status: hypothesis, text: "005c3dd3 MOV ECX,[ESI+0x8ec]"}
  - {target: 005c3dd9, status: hypothesis, text: "005c3dd9 CALL 0x0057d2f0          ; *obj（active フラグ）を返す"}
  - {target: 005c3de6, status: hypothesis, text: "005c3de6 MOV ECX,[ESI+0x8ec]"}
  - {target: 005c3dec, status: hypothesis, text: "005c3dec PUSH EAX                 ; キーコード"}
  - {target: 005c3ded, status: hypothesis, text: "005c3ded CALL 0x0057ff50          ; ← 唯一の編集本体"}
  - {target: 005c3df4, status: hypothesis, text: "005c3df4 CALL 0x005c30c0          ; 表示更新"}
  - {target: 0x57ff50, status: hypothesis, text: "`0x57ff50` の呼び出し元は 6 本（`0x593c90`, `0x5a2cd0`, `0x5c3dd0`, `0x5d46c0`, `0x5d8660`, `0x5dd160`）だが、このパネルに来るのは `0x5c3dd0` のみ。"}
  - {target: 0x57ff50, status: hypothesis, text: "### B-2. `0x57ff50` に文字数比較は無い"}
  - {target: 00580080, status: hypothesis, text: "00580080 CMP EAX,[EBP+0x4]              ; 現在長 vs カーソル（挿入位置の計算だけ）"}
  - {target: 005800a3, status: hypothesis, text: "005800a3 CMP dword ptr [EBP+0xc],-0x1   ; 幅上限が -1（無制限）か"}
  - {target: 005800b9, status: hypothesis, text: "005800b9 CALL 0x0057de00                ; 候補文字列の描画幅を測る"}
  - {target: 005800c0, status: hypothesis, text: "005800c0 JZ 0x005800d4                  ; 幅超過なら「何もせず戻る」"}
  - {target: 005800c2, status: hypothesis, text: "005800c2 ADD dword ptr [EBP+0x4],0x1    ; 受理: カーソル前進"}
  - {target: 005800cf, status: hypothesis, text: "005800cf CALL 0x004028d0                ; バッファ確定"}
  - {target: 0x4, status: hypothesis, text: "`[EBP+0x4]`（カーソル）と `[EBP+0xc]`（幅上限）以外に、長さを定数と比べる命令は無い。**文字数上限は 0 件**。"}
  - {target: 0xc, status: hypothesis, text: "### B-3. `[+0xc]` = 描画幅の上限（文字数ではない）"}
  - {target: 0057de00, status: hypothesis, text: "`FUN_0057de00`（`0x57de00`）:"}
  - {target: 0057de29, status: hypothesis, text: "0057de29 MOV EDX,[ESI+0x14]       ; フォント番号"}
  - {target: 0057de2d, status: hypothesis, text: "0057de2d MOV ECX,[EAX+EDX*4]      ; フォント実体"}
  - {target: 0057de30, status: hypothesis, text: "0057de30 CALL 0x005739c0          ; グリフ送り幅の総和（float: 幅, 行高）"}
  - {target: 0057de39, status: hypothesis, text: "0057de39 CALL 0x009828c0          ; float → int"}
  - {target: 0057de40, status: hypothesis, text: "0057de40 CMP EAX,[ESI+0xc]        ; 幅 <= 上限 ?"}
  - {target: 0057de44, status: hypothesis, text: "0057de44 SETLE CL"}
  - {target: 005739c0, status: hypothesis, text: "`FUN_005739c0` はフォントテーブル `[font+0x38]` の `+0x128 + c*0x38` からグリフ送り幅を足し込む（= ピクセル幅）。"}
  - {target: 0xc, status: hypothesis, text: "### B-4. `[+0xc]` の設定元"}
  - {target: 00583dd0, status: hypothesis, text: "`FUN_00583dd0`（`0x583dd0`）:"}
  - {target: 00583dd7, status: hypothesis, text: "00583dd7 ADD EAX,-0x5"}
  - {target: 00583dda, status: hypothesis, text: "00583dda MOV dword ptr [ESI+0xc],EAX   ; 上限 = wrapwidth - 5"}
  - {target: 00583ddd, status: hypothesis, text: "00583ddd JNS 0x00583dec"}
  - {target: 00583ddf, status: hypothesis, text: "00583ddf CALL 0x0057d7a0               ; 負なら画面幅にフォールバック"}
  - {target: 00583de9, status: hypothesis, text: "00583de9 MOV dword ptr [ESI+0xc],EAX"}
  - {target: 005c2743, status: hypothesis, text: "005c2743 MOV ECX,[ESI+0x30]"}
  - {target: 005c2746, status: hypothesis, text: "005c2746 PUSH 0xfd3                ; \"font\""}
  - {target: 005c274b, status: hypothesis, text: "005c274b CALL 0x00588bd0"}
  - {target: 005c2750, status: hypothesis, text: "005c2750 CALL 0x009828c0           ; float→int（trait 無しなら 0）"}
  - {target: 005c275c, status: hypothesis, text: "005c275c CALL 0x0057d2d0           ; [+0x14] = フォント番号"}
  - {target: 005c2761, status: hypothesis, text: "005c2761 MOV ECX,[ESI+0x30]"}
  - {target: 005c2764, status: hypothesis, text: "005c2764 PUSH 0xfd4                ; \"wrapwidth\""}
  - {target: 005c2769, status: hypothesis, text: "005c2769 CALL 0x00588bd0"}
  - {target: 005c276e, status: hypothesis, text: "005c276e CALL 0x009828c0"}
  - {target: 005c277a, status: hypothesis, text: "005c277a CALL 0x00583dd0           ; [+0xc] = wrapwidth - 5"}
  - {target: 005c2785, status: hypothesis, text: "005c2785 PUSH 0x1"}
  - {target: 005c2787, status: hypothesis, text: "005c2787 CALL 0x0057dd90           ; active 化 + カーソルを末尾へ"}
  - {target: 0xc, status: hypothesis, text: "→ `[+0xc] = 425 - 5 = 420`。`<font>` 指定が無いので `[+0x14] = 0`（`FUN_0057d2d0` は 1..3 以外を 0 にする）。"}
  - {target: 004028d0, status: hypothesis, text: "- `FUN_004028d0`（`0x4028d0`）: BSString 代入。`0040297b CMP ESI,0xffff` / `0040298f CMP ESI,0xffff` で長さを **u16 に clamp**。実質 65,535 文字。"}
  - {target: 0057ff50, status: hypothesis, text: "- `FUN_0057ff50` の作業バッファは `local_404[1024]`（`0057ff50 SUB ESP,0x408`）。長さチェックは無いが、420 単位の幅制限が先に効く。"}
  - {target: 0x57ff50, status: hypothesis, text: "- 条件B1「入力中の文字数上限が存在する」: **FAIL（存在しない）**。根拠: `0x57ff50` に長さ定数比較 0 件。"}
  - {target: 0xFF0, status: hypothesis, text: "## C. trait `0xFF0` の意味"}
  - {target: 0058a1c0, status: hypothesis, text: "trait 名テーブル `FUN_0058a1c0` @ `0x58a1c0`:"}
  - {target: 0058aafa, status: hypothesis, text: "0058aafa PUSH 0xfd3                       ; \"font\"      → 0xfd3"}
  - {target: 0xfd4, status: hypothesis, text: "...    PUSH \"wrapwidth\"; PUSH 0xfd4    ; \"wrapwidth\" → 0xfd4"}
  - {target: 0xff0, status: hypothesis, text: "...    PUSH \"xdefault\";  PUSH 0xff0    ; \"xdefault\"  → 0xff0"}
  - {target: 0x00a6a4b0, status: hypothesis, text: "- メモリ実読: `0x00a6a4b0` = `\"font\"`（`inspect_memory_content` の hex/ascii）。"}
  - {target: 0058a0a0, status: hypothesis, text: "- デコンパイルに `FUN_0058a0a0(\"xdefault\",0xff0)` が現れる。"}
  - {target: 005cc22e, status: hypothesis, text: "005cc22e MOV ECX,[ESI+0x30]"}
  - {target: 005cc231, status: hypothesis, text: "005cc231 FLD1                     ; 1.0 = &false;"}
  - {target: 005cc233, status: hypothesis, text: "005cc233 PUSH ECX / FSTP [ESP]"}
  - {target: 005cc237, status: hypothesis, text: "005cc237 PUSH 0xff0"}
  - {target: 005cc248, status: hypothesis, text: "005cc248 CALL 0x0058ceb0          ; tile[\"xdefault\"] = 1.0"}
  - {target: 005c45cf, status: hypothesis, text: "005c45cf FLD float ptr [0x00a379b4]   ; = 2.0 (&true;)"}
  - {target: 005c45d9, status: hypothesis, text: "005c45d9 PUSH 0xff0"}
  - {target: 005c45e0, status: hypothesis, text: "005c45e0 CALL 0x0058ceb0              ; 新規要素[\"xdefault\"] = 2.0"}
  - {target: 0x00a379b4, status: hypothesis, text: "`0x00a379b4` の実読は `00 00 00 40` = 2.0f。"}
  - {target: 0xFA1, status: hypothesis, text: "- 兄弟要素を走査し、`visible`（`0xFA1`）が **1.0（=`&false;`）なら除外**。"}
  - {target: 00588b50, status: hypothesis, text: "- `FUN_00588b50(0xff0)` が**非 0（trait が存在）**の要素を候補にし、`listindex`（`0xFAA`）の大小で 1 つ選ぶ。"}
  - {target: 00578ed0, status: hypothesis, text: "- 候補が無ければ `FUN_00578ed0(0xff0,0)` で 0 を書き、`0x80000000` で既定処理へ。"}
  - {target: 0xFF0, status: hypothesis, text: "`0xFF0` の全参照 159 件を機械分類（`search_instructions`）した結果、**値**を定数と比べる命令は 0 件。`CMP CX,0xff0` は 2 件（`0x58e48e`, `0x58e56f`）で、いずれも **trait id の照合**（値ではない）。"}
  - {target: 0xFF0, status: hypothesis, text: "- 条件C1「`0xFF0` のタグ名」: **PASS**。`xdefault`。"}
  - {target: 0x8ec, status: hypothesis, text: "## D. `[menu+0x8ec]` の型"}
  - {target: 005c4fcd, status: hypothesis, text: "005c4fcd PUSH 0x28"}
  - {target: 005c5017, status: hypothesis, text: "005c5017 CALL 0x00401f00          ; operator new(0x28)"}
  - {target: 005c502c, status: hypothesis, text: "005c502c MOV ECX,EAX"}
  - {target: 005c502e, status: hypothesis, text: "005c502e CALL 0x0057fe70          ; 初期化（戻り値 EAX = 同じポインタ）"}
  - {target: 005c503b, status: hypothesis, text: "005c503b MOV dword ptr [ESI+0x8ec],EAX"}
  - {target: 0057fe70, status: hypothesis, text: "`FUN_0057fe70`（`0x57fe70`）は **vtable を書かない**:"}
  - {target: 0x18, status: hypothesis, text: "*(param_1 + 0x18) = 0;  *(u16*)(param_1 + 0x1c) = 0;  *(u16*)(param_1 + 0x1e) = 0;"}
  - {target: 0x20, status: hypothesis, text: "*(param_1 + 0x20) = 0;  *(u16*)(param_1 + 0x24) = 0;  *(u16*)(param_1 + 0x26) = 0;"}
  - {target: 0xc, status: hypothesis, text: "*(param_1 + 0xc) = 0xffffffff;  *(param_1 + 0x10) = 0;  *(param_1 + 0x14) = 1;"}
  - {target: 0x28B, status: hypothesis, text: "### D-2. レイアウト（0x28B）"}
  - {target: 0x00, status: hypothesis, text: "| +0x00 | u8 | active / 編集中フラグ | `0x57d2f0` が返す / `0x5c3dd0` が判定 |"}
  - {target: 0x04, status: hypothesis, text: "| +0x04 | i32 | カーソル位置 | `0x58001f`, `0x58006c` |"}
  - {target: 0x08, status: hypothesis, text: "| +0x08 | u8 | キャレット種別（0x7F / 0x7C） | `0x5800a7` の式 |"}
  - {target: 0x0c, status: hypothesis, text: "| +0x0c | i32 | 描画幅上限（既定 -1） | `0x57de40`, `0x583dda` |"}
  - {target: 0x10, status: hypothesis, text: "| +0x10 | i32 | 不明（観測経路では常に 0） | `0x57fe70` |"}
  - {target: 0x14, status: hypothesis, text: "| +0x14 | i32 | フォント番号（既定 1） | `0x57de29`, `0x57d2d0` |"}
  - {target: 0x18, status: hypothesis, text: "| +0x18 | BSString | 編集バッファ | `0x57ff50` の `[+0x18/+0x1c/+0x1e]` |"}
  - {target: 0x20, status: hypothesis, text: "| +0x20 | BSString | 表示用（キャレット入り） | `0x580120` の `[+0x20/+0x24/+0x26]` |"}
  - {target: 0x00a6d38c, status: hypothesis, text: "入力は**パネル**の vtable `0x00a6d38c` slot 12（+0x30）= `0x005c3dd0` が受け、`[+0x8ec]` を this として `0x57ff50` を呼ぶ。オブジェクト自身は関数ポインタを持たない。"}
  - {target: 0x28B, status: hypothesis, text: "- 条件D2「サイズと全フィールド」: **PASS**。0x28B、上表 8 フィールド。"}
  - {target: 005c4e40, status: hypothesis, text: "- 条件D3「所有者」: **PASS（生成側）**。`FUN_005c4e40` が 1 個だけ new し `[+0x8ec]` に保持。破棄経路は未確認。"}
  - {target: 0x28B, status: hypothesis, text: "**型名**: 不明（RTTI が無いので断定不可）。本ノートでは `TextEditState`（0x28B の非多態 POD）と呼ぶ。"}
  - {target: 0x10, status: hypothesis, text: "- `[+0x10]` の用途（観測した経路では 0 のまま）。"}
  - {target: 0xB39440, status: hypothesis, text: "- 名前の最終保存（プレイヤー名へのコピー）経路。本ノートは入力 UI までで、`0xB39440` への書き込み元は未追跡。"}
  - {target: 0x8ec, status: hypothesis, text: "- `[+0x8ec]` の破棄経路（`FUN_005c4bf0` が free するか）。"}
  - {target: 0x005c3dd0, status: hypothesis, text: "| 文字入力ハンドラ（vtable slot 12） | `0x005c3dd0` |"}
  - {target: 0x0057ff50, status: hypothesis, text: "| 編集本体 | `0x0057ff50` |"}
  - {target: 0x0057de00, status: hypothesis, text: "| 幅テスト | `0x0057de00` |"}
  - {target: 0x005739c0, status: hypothesis, text: "| テキスト計測 | `0x005739c0` |"}
  - {target: 0x00583dd0, status: hypothesis, text: "| 幅上限設定 | `0x00583dd0` |"}
  - {target: 0x0057d2d0, status: hypothesis, text: "| フォント設定 | `0x0057d2d0` |"}
  - {target: 0x0057dd90, status: hypothesis, text: "| active 化 / カーソル末尾 | `0x0057dd90` |"}
  - {target: 0x00580120, status: hypothesis, text: "| 表示文字列生成（キャレット） | `0x00580120` |"}
  - {target: 0x005c30c0, status: hypothesis, text: "| `string` trait 書き込み | `0x005c30c0` |"}
  - {target: 0x005c2730, status: hypothesis, text: "| `<id>10</id>` ハンドラ | `0x005c2730` |"}
  - {target: 0x005cc200, status: hypothesis, text: "| パネル入力（`arg1==10`） | `0x005cc200` |"}
  - {target: 0x0057fe70, status: hypothesis, text: "| 初期化 | `0x0057fe70` |"}
  - {target: 0x005c4e40, status: hypothesis, text: "| パネルコンストラクタ | `0x005c4e40` |"}
  - {target: 0xFFFF, status: hypothesis, text: "| BSString 代入（0xFFFF clamp） | `0x004028d0` |"}
  - {target: 0x00a6d38c, status: hypothesis, text: "| パネル vtable | `0x00a6d38c` |"}
  - {target: 0x0058a1c0, status: hypothesis, text: "| trait 名テーブル | `0x0058a1c0` |"}
  - {target: 0x0058e3b0, status: hypothesis, text: "| フォーカス移動（`xdefault` 読み） | `0x0058e3b0` |"}
値表: claims.tsv#35246-35386, targets.tsv

# v637 — 名前入力（`race_name`）の RE 裁定: SetString の出所・幅上限・`xdefault`・`[menu+0x8ec]` の型

対象: `Oblivion.exe` v1.2.0416 (Steam)。Ghidra 12.1.4 + GhidraMCP、program `/OblivionStandalone.exe`、image base `0x00400000`。再解析なし。以下の命令列は `disassemble_bytes` / `disassemble_function` の実読、XML は `D:\re\race_sex_menu.xml` の実読。

## 結論

| 項目 | 判定 | 結論（1 行） |
|---|---|---|
| A `0x5C30C0` の第2引数 | `[確定(命令)]` | text-input の**表示用コピー**（キャレット `0x7F`/`0x7C` 入り）。元は編集バッファ `[+0x18]`（アーム時のタップで空にされる）で、保存名 `[0xB39440]` ではない |
| B 最大長 / clamp | `[確定(命令)]` | **文字数上限は存在しない**。実効上限は `<wrapwidth>425</wrapwidth>` 由来の **420 UI 単位（ピクセル）**。超過キーは捨てる |
| C trait `0xFF0` | 名前は `[確定(命令)]` / 意味は `[部分確定]` | XML タグ **`xdefault`**。コードは**存在テストのみ**。値 1.0/2.0 は書かれるが比較されない。名前文字列とは無関係 |
| D `[menu+0x8ec]` の型 | `[確定(命令)]` | vtable を持たない **0x28B の POD 編集バッファ**。多態クラスではない |

---

## A. `0x5C30C0` の SetString 第2引数の出所

`FUN_005c30c0`（this = パネル）:

```
005c30c3 MOV ECX,[ESI+0x8ec]      ; text-input オブジェクト
005c30ca CALL 0x00580120          ; → EAX = 表示用文字列（キャレット入り）
005c30cf MOV ECX,[ESI+0x30]       ; 対象タイル（race_name）
005c30d2 PUSH EAX                 ; value
005c30d3 PUSH 0xfde               ; trait id = "string"
005c30d8 CALL 0x0058ced0          ; tile["string"] = EAX
```

`0xfde` は trait 名テーブル `FUN_0058a1c0` の `FUN_0058a0a0("string",0xfde)` と一致。

`FUN_00580120`（`0x580120`）の実体:

- `[+0x18]` = 文字データ、`[+0x1c]` = u16 長（`0xFFFF` なら NUL 終端として `strlen`）。
- `[+0x18]` を `local_404[1024]` にコピーする。
- キャレット挿入（`0x5800a3` 付近）: `local_804[iVar6] = (-(param_1[8] != 0) & 0xfdU) + 0x7f;` → **`0x7F` か `0x7C`** の 1 文字をカーソル位置 `[+4]` に差し込む。
- `FUN_004028d0` で `[+0x20]`（表示用 BSString）へ書き込み、そのデータポインタを EAX で返す。

→ **SetString の元は「入力中のバッファ + キャレット」**。保存名 `[0xB39440]` への参照は `search_instructions(0xb39440)` で 2 件（`0x009f7b3a`, `0x00a22fa0`）のみで、`0x5c30c0` / `0x580120` からは読まれない。

**訂正（`[確定(命令)(negative)]`）**: 初版で「確定 → 再クリックで編集再開しても編集中の文字列は失われない」と書いたが、これは誤り。`race_name` を**非アクティブから**タップすると HandleClick `0x5CC200` の `arg1==10` 分岐が `0x5C2730` を呼び、そこで編集バッファが空にされる:

```
005cc8a3 CMP EBX,0xa
005cc8a6 JNZ 0x005cc277
005cc8ae CALL 0x005c2730
...
005c2733 MOV ECX,[ESI+0x8ec]
005c2739 PUSH 0xa2f7ec        ; グローバル空文字列（実読: 先頭 4 バイト 00 00 00 00）
005c273e CALL 0x0057ff20      ; [+0x18] と [+0x20] の両方に "" を代入
```

`FUN_0057ff20` は SetString で、`0057ff2b LEA ECX,[ESI+0x18]` / `0057ff36 LEA ECX,[ESI+0x20]` に同じ文字列を書く（`0057ff20` の実読）。したがって **アーム時のタップで編集中の文字列は消える**。

一方、**アクティブ中の再タップ**は消さない。`0x5CC253 CALL 0x0057d2f0`（`MOV AL,[ECX]; RET` = `[+0]` を返す）が非 0 のとき `0x5CC25D JZ` を落ちて `0x5CC263 PUSH 0; CALL 0x0057dd90`（非アクティブ化）→ `0x5CC270 CALL 0x005c30c0`（表示更新）→ `0x5CC277 CMP EBX,0x5a` → `JNZ 0x005cc8ba`。`0x5C2730` は通らないのでバッファは残る。

> **訂正（2026-11-29, #181 `[確定(命令)(negative)]`）**: 上の「編集中の文字列は失われない」は**誤り**。`FUN_005c2730` の先頭に **`0x5C273E CALL 0x0057ff20`**（`0x5C2733 MOV ECX,[ESI+0x8ec]`＝editor、`0x5C2739 PUSH 0xa2f7ec`=""）があり、editor の `+0x18`（編集）と `+0x20`（表示）を**空化**する（`FUN_0057ff20` は `[this+0x18]`/`[this+0x20]` に arg を代入）。本ノートは `0x5C2743` から読んでおり `0x5C2733`–`0x5C273E` を欠いていた。→ クリック（id10、editor 非 active 時）で編集文字列は**失われる**（race_name 表示も player 名も空）。旧記述は削除せず残す。

**port 側**: `race_name` の表示文字列は「編集バッファの現在値 + カーソル記号」から毎回組み立てる。保存済み名を表示に使い回さない。

---

## B. 名前の最大長 / clamp

### B-1. 入力経路（これ以外に無い）

パネル vtable `0x00a6d38c` の **slot 12（+0x30）= `0x005c3dd0`** が文字入力ハンドラ。

```
005c3dd3 MOV ECX,[ESI+0x8ec]
005c3dd9 CALL 0x0057d2f0          ; *obj（active フラグ）を返す
005c3de6 MOV ECX,[ESI+0x8ec]
005c3dec PUSH EAX                 ; キーコード
005c3ded CALL 0x0057ff50          ; ← 唯一の編集本体
005c3df4 CALL 0x005c30c0          ; 表示更新
```

`0x57ff50` の呼び出し元は 6 本（`0x593c90`, `0x5a2cd0`, `0x5c3dd0`, `0x5d46c0`, `0x5d8660`, `0x5dd160`）だが、このパネルに来るのは `0x5c3dd0` のみ。

### B-2. `0x57ff50` に文字数比較は無い

既定ケース（印字可能文字）の実読:

```
00580080 CMP EAX,[EBP+0x4]              ; 現在長 vs カーソル（挿入位置の計算だけ）
005800a3 CMP dword ptr [EBP+0xc],-0x1   ; 幅上限が -1（無制限）か
005800b9 CALL 0x0057de00                ; 候補文字列の描画幅を測る
005800c0 JZ 0x005800d4                  ; 幅超過なら「何もせず戻る」
005800c2 ADD dword ptr [EBP+0x4],0x1    ; 受理: カーソル前進
005800cf CALL 0x004028d0                ; バッファ確定
```

`[EBP+0x4]`（カーソル）と `[EBP+0xc]`（幅上限）以外に、長さを定数と比べる命令は無い。**文字数上限は 0 件**。

### B-3. `[+0xc]` = 描画幅の上限（文字数ではない）

`FUN_0057de00`（`0x57de00`）:

```
0057de29 MOV EDX,[ESI+0x14]       ; フォント番号
0057de2d MOV ECX,[EAX+EDX*4]      ; フォント実体
0057de30 CALL 0x005739c0          ; グリフ送り幅の総和（float: 幅, 行高）
0057de39 CALL 0x009828c0          ; float → int
0057de40 CMP EAX,[ESI+0xc]        ; 幅 <= 上限 ?
0057de44 SETLE CL
```

`FUN_005739c0` はフォントテーブル `[font+0x38]` の `+0x128 + c*0x38` からグリフ送り幅を足し込む（= ピクセル幅）。

### B-4. `[+0xc]` の設定元

`FUN_00583dd0`（`0x583dd0`）:

```
00583dd7 ADD EAX,-0x5
00583dda MOV dword ptr [ESI+0xc],EAX   ; 上限 = wrapwidth - 5
00583ddd JNS 0x00583dec
00583ddf CALL 0x0057d7a0               ; 負なら画面幅にフォールバック
00583de9 MOV dword ptr [ESI+0xc],EAX
```

呼び出し元 `FUN_005c2730`（`<id>10</id>` = `race_name` タイルのハンドラ）:

```
005c2743 MOV ECX,[ESI+0x30]
005c2746 PUSH 0xfd3                ; "font"
005c274b CALL 0x00588bd0
005c2750 CALL 0x009828c0           ; float→int（trait 無しなら 0）
005c275c CALL 0x0057d2d0           ; [+0x14] = フォント番号
005c2761 MOV ECX,[ESI+0x30]
005c2764 PUSH 0xfd4                ; "wrapwidth"
005c2769 CALL 0x00588bd0
005c276e CALL 0x009828c0
005c277a CALL 0x00583dd0           ; [+0xc] = wrapwidth - 5
005c2785 PUSH 0x1
005c2787 CALL 0x0057dd90           ; active 化 + カーソルを末尾へ
```

XML 実値（`D:\re\race_sex_menu.xml` 48-66 行）:

```xml
<text name="race_name">
    <id> 10 </id>
    <target> &true; </target>
    <string> </string>
    <justify> &center; </justify>
    <wrapwidth> 425 </wrapwidth>
    <wraplines>1</wraplines>
    ...
    <xdefault> &false; </xdefault>
    <xdown> <ref src="race_window" trait="mouseover"/> </xdown>
</text>
```

→ `[+0xc] = 425 - 5 = 420`。`<font>` 指定が無いので `[+0x14] = 0`（`FUN_0057d2d0` は 1..3 以外を 0 にする）。

### B-5. その他の上限（実効しない）

- `FUN_004028d0`（`0x4028d0`）: BSString 代入。`0040297b CMP ESI,0xffff` / `0040298f CMP ESI,0xffff` で長さを **u16 に clamp**。実質 65,535 文字。
- `FUN_0057ff50` の作業バッファは `local_404[1024]`（`0057ff50 SUB ESP,0x408`）。長さチェックは無いが、420 単位の幅制限が先に効く。

### B-6. 判定

- 条件B1「入力中の文字数上限が存在する」: **FAIL（存在しない）**。根拠: `0x57ff50` に長さ定数比較 0 件。
- 条件B2「実効上限が特定できる」: **PASS**。420 UI 単位（`wrapwidth 425 - 5`）、フォント 0。
- 条件B3「超過時の挙動が特定できる」: **PASS**。キーを**捨てる**（カーソルもバッファも不変）。

**port 側**: 文字数で切らず、フォント 0 の描画幅 420 単位で「入るか」を判定して超過キーを捨てる。確定時にまとめて切り詰める（truncate）のは原作と挙動が違う。

---

## C. trait `0xFF0` の意味

### C-1. 名前の確定（`[確定(命令)]`）

trait 名テーブル `FUN_0058a1c0` @ `0x58a1c0`:

```
0058aafa PUSH 0xfd3                       ; "font"      → 0xfd3
   ...    PUSH "wrapwidth"; PUSH 0xfd4    ; "wrapwidth" → 0xfd4
   ...    PUSH "xdefault";  PUSH 0xff0    ; "xdefault"  → 0xff0
```

- メモリ実読: `0x00a6a4b0` = `"font"`（`inspect_memory_content` の hex/ascii）。
- デコンパイルに `FUN_0058a0a0("xdefault",0xff0)` が現れる。

同時に、XML の真偽値は **`&false;` → 1、`&true;` → 2**（`FUN_0058a1c0` 冒頭の `FUN_0058a0a0("&false;",1)` / `("&true;",2)`）。0 は「未設定」。

### C-2. 書き込み

1. `FUN_005cc200`（パネル入力、`arg1==10` = `race_name` の経路）

```
005cc22e MOV ECX,[ESI+0x30]
005cc231 FLD1                     ; 1.0 = &false;
005cc233 PUSH ECX / FSTP [ESP]
005cc237 PUSH 0xff0
005cc248 CALL 0x0058ceb0          ; tile["xdefault"] = 1.0
```

2. `FUN_005c4480`（要素ファクトリ、最終引数 `param_8 != 0` のとき）

```
005c45cf FLD float ptr [0x00a379b4]   ; = 2.0 (&true;)
005c45d9 PUSH 0xff0
005c45e0 CALL 0x0058ceb0              ; 新規要素["xdefault"] = 2.0
```

`0x00a379b4` の実読は `00 00 00 40` = 2.0f。

### C-3. 読み（値は比較されない）

`FUN_0058e3b0`（方向フォーカス移動）:

- 兄弟要素を走査し、`visible`（`0xFA1`）が **1.0（=`&false;`）なら除外**。
- `FUN_00588b50(0xff0)` が**非 0（trait が存在）**の要素を候補にし、`listindex`（`0xFAA`）の大小で 1 つ選ぶ。
- 候補が無ければ `FUN_00578ed0(0xff0,0)` で 0 を書き、`0x80000000` で既定処理へ。

`0xFF0` の全参照 159 件を機械分類（`search_instructions`）した結果、**値**を定数と比べる命令は 0 件。`CMP CX,0xff0` は 2 件（`0x58e48e`, `0x58e56f`）で、いずれも **trait id の照合**（値ではない）。

### C-4. 判定

- 条件C1「`0xFF0` のタグ名」: **PASS**。`xdefault`。
- 条件C2「値の意味」: **FAIL（値は意味を持たない）**。1.0/2.0 が書かれるが読まれない。
- 条件C3「名前入力への影響」: **無し**。`race_name` タイルの `<xdefault> &false; </xdefault>` はフォーカス候補の印で、文字列・長さに影響しない。

**意味の格付け**: `[部分確定]` = 「方向キー/パッド入力時のフォーカス候補マーカー」。根拠は `FUN_0058e3b0` の候補選択と、`x*` 系 trait（`xlist`/`xdown`/`xleft`/`xright`/`xscroll`/`xbutton*`）と同じ名前空間にあること。Xbox 360 パッド専用とまでは命令から確定できない。

---

## D. `[menu+0x8ec]` の型

### D-1. 生成

`FUN_005c4e40`（パネルコンストラクタ）:

```
005c4fcd PUSH 0x28
005c5017 CALL 0x00401f00          ; operator new(0x28)
005c502c MOV ECX,EAX
005c502e CALL 0x0057fe70          ; 初期化（戻り値 EAX = 同じポインタ）
005c503b MOV dword ptr [ESI+0x8ec],EAX
```

`FUN_0057fe70`（`0x57fe70`）は **vtable を書かない**:

```
*(param_1 + 0x18) = 0;  *(u16*)(param_1 + 0x1c) = 0;  *(u16*)(param_1 + 0x1e) = 0;
*(param_1 + 0x20) = 0;  *(u16*)(param_1 + 0x24) = 0;  *(u16*)(param_1 + 0x26) = 0;
*param_1 = 0;           *(param_1 + 4) = 0;            param_1[8] = 0;
*(param_1 + 0xc) = 0xffffffff;  *(param_1 + 0x10) = 0;  *(param_1 + 0x14) = 1;
```

`*param_1 = 0` は **1 バイトのフラグ**（vtable ポインタではない）。RTTI も無い。

### D-2. レイアウト（0x28B）

| offset | 型 | 意味 | 根拠 |
|---|---|---|---|
| +0x00 | u8 | active / 編集中フラグ | `0x57d2f0` が返す / `0x5c3dd0` が判定 |
| +0x04 | i32 | カーソル位置 | `0x58001f`, `0x58006c` |
| +0x08 | u8 | キャレット種別（0x7F / 0x7C） | `0x5800a7` の式 |
| +0x0c | i32 | 描画幅上限（既定 -1） | `0x57de40`, `0x583dda` |
| +0x10 | i32 | 不明（観測経路では常に 0） | `0x57fe70` |
| +0x14 | i32 | フォント番号（既定 1） | `0x57de29`, `0x57d2d0` |
| +0x18 | BSString | 編集バッファ | `0x57ff50` の `[+0x18/+0x1c/+0x1e]` |
| +0x20 | BSString | 表示用（キャレット入り） | `0x580120` の `[+0x20/+0x24/+0x26]` |

`BSString` は `{char* data; u16 len; u16 cap;}` = 8B（`FUN_004028d0` が `+0`/`+4`/`+6` を使う）。

### D-3. ディスパッチ

入力は**パネル**の vtable `0x00a6d38c` slot 12（+0x30）= `0x005c3dd0` が受け、`[+0x8ec]` を this として `0x57ff50` を呼ぶ。オブジェクト自身は関数ポインタを持たない。

### D-4. 判定

- 条件D1「多態クラスか」: **FAIL（vtable 無し、RTTI 無し）**。
- 条件D2「サイズと全フィールド」: **PASS**。0x28B、上表 8 フィールド。
- 条件D3「所有者」: **PASS（生成側）**。`FUN_005c4e40` が 1 個だけ new し `[+0x8ec]` に保持。破棄経路は未確認。

**型名**: 不明（RTTI が無いので断定不可）。本ノートでは `TextEditState`（0x28B の非多態 POD）と呼ぶ。

---

## 未確認

- `[+0x10]` の用途（観測した経路では 0 のまま）。
- `xdefault` の 1.0 / 2.0 の使い分け（値を読む箇所が 0 件）。
- `FUN_0058e3b0` の `param_2` = 104/105/106/107 が何のキーコードか。
- 名前の最終保存（プレイヤー名へのコピー）経路。本ノートは入力 UI までで、`0xB39440` への書き込み元は未追跡。
- `[+0x8ec]` の破棄経路（`FUN_005c4bf0` が free するか）。

## 参照アドレス一覧

| 用途 | アドレス |
|---|---|
| 文字入力ハンドラ（vtable slot 12） | `0x005c3dd0` |
| 編集本体 | `0x0057ff50` |
| 幅テスト | `0x0057de00` |
| テキスト計測 | `0x005739c0` |
| 幅上限設定 | `0x00583dd0` |
| フォント設定 | `0x0057d2d0` |
| active 化 / カーソル末尾 | `0x0057dd90` |
| 表示文字列生成（キャレット） | `0x00580120` |
| `string` trait 書き込み | `0x005c30c0` |
| `<id>10</id>` ハンドラ | `0x005c2730` |
| パネル入力（`arg1==10`） | `0x005cc200` |
| 初期化 | `0x0057fe70` |
| パネルコンストラクタ | `0x005c4e40` |
| BSString 代入（0xFFFF clamp） | `0x004028d0` |
| パネル vtable | `0x00a6d38c` |
| trait 名テーブル | `0x0058a1c0` |
| フォーカス移動（`xdefault` 読み） | `0x0058e3b0` |
