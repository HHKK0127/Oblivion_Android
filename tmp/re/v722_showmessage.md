id: v722
title: v722 — メッセージ表示経路（MessageBox → MessageMenu）（採番 v722）
claim: 判定語: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。アドレスは 6 桁。
status: confirmed
kind: 確定
targets: 0x579C10, 0x5BC8B0, 0x5BCC00, 0xB39438, 0xFDE, 0x5CCA77, 0x5CCBC8, 0xFAE, 0xb38cf0, 0x52EAB0, 0x588c10, 0x5BCAFC
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。読み取りのみ。"}
  - {target: 0x5BC8B0, status: hypothesis, text: "- 先行: `v721_text_draw_canon.md`（TileText 描画）、`v588`/`v595`（MessageMenu の notify / init / `0x5BC8B0` の 5 引数）。"}
  - {target: 0x575B40, status: hypothesis, text: "- 禁止範囲（`0x575B40` / `0x592390` / `0x576670`）は読んでいない。"}
  - {target: 0xA63ABC, status: hypothesis, text: "GMST 名 `sNoNameCharacter`（`0xA63ABC`）/ 値 `\"You must first enter a valid name.\"`（`0xA63AD0`）の登録関数（`0x9F7B10`）から GMST スロット `0xB39438` を特定し、その唯一のコード xref を辿った。"}
  - {target: 0x9F7B10, status: hypothesis, text: "- GMST 登録（`0x9F7B10`、`objdump_text.txt` L2187387-2187394）:"}
  - {target: 0xa63ad0, status: hypothesis, text: "9f7b10: 68 d0 3a a6 00   push 0xa63ad0   ; \"You must first enter a valid name.\""}
  - {target: 0xa63abc, status: hypothesis, text: "9f7b15: 68 bc 3a a6 00   push 0xa63abc   ; \"sNoNameCharacter\""}
  - {target: 0xb39438, status: hypothesis, text: "9f7b1a: b9 38 94 b3 00   mov  ecx,0xb39438"}
  - {target: 0x419a70, status: hypothesis, text: "9f7b1f: e8 4c 1f a2 ff   call 0x419a70"}
  - {target: 0xB39438, status: hypothesis, text: "- スロット `0xB39438` の**読み出し**コード xref は 1 件だけ（`0x5CCBBC`。他は `0xA22F90` の `mov ecx,0xb39438; jmp 0x4055e0` thunk）。その site が呼ぶのが `0x579C10`:"}
  - {target: 0xb38cf0, status: hypothesis, text: "5ccbb7: a1 f0 8c b3 00   mov  eax,ds:0xb38cf0   ; sOk（=0xB38CF0）"}
  - {target: 0xb39438, status: hypothesis, text: "5ccbbc: 8b 0d 38 94 b3 00 mov ecx,ds:0xb39438   ; sNoNameCharacter"}
  - {target: 0x1, status: hypothesis, text: "5ccbc4: 6a 01            push 0x1               ; arg3 = 1"}
  - {target: 0x579c10, status: hypothesis, text: "5ccbc8: e8 43 d0 fa ff   call 0x579c10"}
  - {target: 0x14, status: hypothesis, text: "5ccbcd: 83 c4 14         add  esp,0x14          ; 5 引数を caller が後始末"}
  - {target: 0x579C10, status: hypothesis, text: "- `0x579C10` は中で実体 `0x5BC8B0` を呼ぶ（`0x579CB7` / `0x579CD9`）。`0x5BC8B0` の引数契約は 5（`v595` と一致、本稿でも後述の frame 読みで再確認）。"}
  - {target: 0x579C10, status: hypothesis, text: "- 関数先頭の実バイト: `0x579C10 = 51`（`push ecx`、ローカル 4 B 確保）。"}
  - {target: 0x579CE6, status: hypothesis, text: "- 末尾の実バイト: `0x579CE6 = c3`（`ret`）。`ret n` ではない。"}
  - {target: 0x579c10, status: hypothesis, text: "- caller 側はすべて `call 0x579c10` の直後に `add esp,0xN` で後始末する（90/90 site）。→ **cdecl（caller clean）**。`[確定(命令)]`"}
  - {target: 0x579C10, status: hypothesis, text: "- **thiscall ではない**: `0x579C10` は先頭 `push ecx` で 4 B ローカルを確保するだけで、`ecx` を this として読む命令が無い。call site 側も `ecx` を this 用に設定しない。`[確定(命令)]`"}
  - {target: 0x18, status: hypothesis, text: "- 実引数の個数は可変（最小は 5 引数＝固定 4＋ボタン終端。`add esp,0x18`/`0x1c` の 6/7 引数 site もある）。固定 4 引数＋可変長のボタン列。"}
  - {target: 0x5BC8B0, status: hypothesis, text: "- 実体 `0x5BC8B0` も cdecl 5 引数: `0x5BCBF0 = 83 c4 24`（ローカル 0x24 の後始末）+ `0x5BCBF3 = c3`。`0x579CBC` / `0x579CDE` に `add esp,0x14`（5 引数）がある。`[確定(命令)]`"}
  - {target: 0x5BC8B0, status: hypothesis, text: "### 3. 引数の意味（実体 `0x5BC8B0` = 5 引数。`0x579C10` はその arg1..arg4 と `&arg5` を渡す）"}
  - {target: 0x5BC8B0, status: hypothesis, text: "`0x5BC8B0` の frame は `push -1; push seh; push fs; sub esp,0x18; push ebx/ebp/esi/edi; push cookie` = D=0x38。よって"}
  - {target: 0x3c, status: hypothesis, text: "`arg1=[esp+0x3c]` / `arg2=[esp+0x40]` / `arg3=[esp+0x44]` / `arg4=[esp+0x48]` / `arg5=[esp+0x4c]`。"}
  - {target: 0x5c, status: hypothesis, text: "| `arg2` → `[MessageMenu+0x5c]` | `5bc9f0: 8b 4c 24 40` / `5bca01: 89 4d 5c` | 呼び出し元ポインタ（callback 等）。consumer は未読 |"}
  - {target: 0x60, status: hypothesis, text: "| `arg3`（byte）→ `[MessageMenu+0x60]` | `5bcb35: 8a 44 24 44` / `5bcb3f: 88 45 60` | フラグ（v594 の base） |"}
  - {target: 0x34, status: hypothesis, text: "| `arg4` = ボタン1 ラベル | `5bc9f4: 8b 44 24 48` → `[ebp+0x34]` の `0xFDE` へ SetString | 空/NULL なら既定 `sOk` に落ちる（`5bca1b: 8b 15 f0 8c b3 00`） |"}
  - {target: 0x2c, status: hypothesis, text: "| `arg1` = メッセージ本文 | `5bcb15: 8b 44 24 3c` → `[ebp+0x2c]` へ SetString（`5bcb30 call 0x58ced0`） | 空なら GMST `0xB38E10` に差し替え（`5bcb24`） |"}
  - {target: 0x579C10, status: hypothesis, text: "| `arg5` = 追加ボタン列の先頭 | `5bca3e: 8b 7c 24 4c`（=`0x579C10` の arg5 の**アドレス**） | 4 B ずつ進めて文字列を読む可変長リスト |"}
  - {target: 0x5BCA4A, status: hypothesis, text: "- 可変長ボタンの走査（`0x5BCA4A`〜`0x5BCAFC`、生 dump）:"}
  - {target: 0x4, status: hypothesis, text: "5bca4a: 83 07 04      add dword [edi],0x4"}
  - {target: 0x4, status: hypothesis, text: "5bca4f: 8b 40 fc      mov eax,[eax-0x4]      ; 次のボタン文字列"}
  - {target: 0x28, status: hypothesis, text: "5bca53: 8d 4c 24 28   lea ecx,[esp+0x28]"}
  - {target: 0x419b10, status: hypothesis, text: "5bca57: e8 b4 d0 e5 ff call 0x419b10         ; BSString 代入"}
  - {target: 0x5bcafc, status: hypothesis, text: "5bca96: 74 64         je 0x5bcafc            ; 空文字列で終端"}
  - {target: 0x5bc5e0, status: hypothesis, text: "5bcaa2: e8 39 fb ff ff call 0x5bc5e0         ; tile 取得（esi は 4→+1 で 5 から。id 4 は arg4 側）"}
  - {target: 0x58ced0, status: hypothesis, text: "5bcab5: e8 16 04 fd ff call 0x58ced0         ; SetString(0xFDE, label)"}
  - {target: 0x419B10, status: hypothesis, text: "`0x419B10` は文字列→BSString 代入（空/NULL で長さ 0）。`0x5BCAFC` で終端処理。"}
  - {target: 0x5BC8B0, status: hypothesis, text: "- 但し arg1/arg4 の**tile の XML 名**（message_text / button_1）との対応は `0x5BC8B0` 内の tile 取得（`0x5BC5E0`）を経由するため、ここでは番地だけ確定（`[部分確定]`）。"}
  - {target: 0x579C10, status: hypothesis, text: "- `0x579C10` 自身の分岐: MessageMenu の `0xFAE` が `2.0` と等しい → `0x5BC8B0`、等しくない → `0x5BCC00`。"}
  - {target: 0xfae, status: hypothesis, text: "579c86: 68 ae 0f 00 00   push 0xfae"}
  - {target: 0x588bd0, status: hypothesis, text: "579c8d: e8 3e ef 00 00   call 0x588bd0"}
  - {target: 0xa379b4, status: hypothesis, text: "579c92: d8 1d b4 79 a3 00 fcomp dword [0xa379b4]   ; 2.0"}
  - {target: 0x44, status: hypothesis, text: "579c9a: f6 c4 44         test ah,0x44"}
  - {target: 0x579cc1, status: hypothesis, text: "579c9d: 7a 22            jp 0x579cc1                  ; !=2.0 → 0x5BCC00"}
  - {target: 0x5bc8b0, status: hypothesis, text: "579cb7: e8 f4 2b 04 00   call 0x5bc8b0                ; ==2.0"}
  - {target: 0x5bcc00, status: hypothesis, text: "579cd9: e8 22 2f 04 00   call 0x5bcc00"}
  - {target: 0x5BCC00, status: hypothesis, text: "- `0x5BCC00` = `0x5BC8B0` を呼んだ後、MessageMenu を強制可視化（`0xFA1=1.0` / `0x1772=1.0` / `[+0x24]=1`）する薄いラッパ（`5bcc1b call 0x5bc8b0` / `5bcc81 call 0x58ceb0` / `5bcc91 call 0x58fba0`、末尾 `5bcca1 c3`）。"}
  - {target: 0x579c10, status: hypothesis, text: "### 4. 全 call site = 90（`grep -c \"call   0x579c10\"` = 90、重複なし）"}
  - {target: 0x579c10, status: hypothesis, text: "分類規則 = `call 0x579c10` の直前に push された arg1 レジスタの、直近の `mov/lea` 供給元。call を挟む場合は「関数戻り値」、`lea [esp+..]`/sprintf 後なら「可変文言」、`ds:0xB3xxxx` なら「文言テーブル（GMST スロット）」、`[esp+..]` の単純ロードは「間接（ローカル/引数）」。"}
  - {target: 0xB3, status: hypothesis, text: "| 文言テーブル引き（GMST 文字列スロット `ds:0xB3xxxx`） | 66 | 45A4F1 45CBCD 466A65 4AE97E 4AEA0A 4AEA4D 4AEA72 4AEA96 4AEADC 4B67C6 524956 59AC67 59BB03 59C3C7 5A011A 5AC616 5AD05E 5AE1CB 5AEEB3 5AEFE7 5AF05D 5B0742 5B5DD6 5B6505 5B6535 5B65BE 5BBD42 5BBE48 5BC30B 5BC33E 5BC401 5BC433 5BDD27 5BDF80 5CC966 5CCBC8 5CCCB4 5D024B 5D241E 5D24DD 5D291E 5D2A46 5D3DAC 5D3DF0 5D3E82 5D6006 5D7F7E 5D808F 5D9A7A 5DD48C 5DDB02 5DE98F 5DF1E1 5DF81F 5DFA8C 5DFB17 5DFC91 5DFCE2 5DFE2A 5FB492 666659 66A504 66A532 66A55F 672D8C 67391A |"}
  - {target: 0x402E30, status: hypothesis, text: "| 可変文言（ローカルバッファ＋`0x402E30`/`0x4028D0` 整形） | 20 | 4B8ED5 507289 5970AC 59788F 59A905 59C733 5BB9BD 5CCB9C 5D022E 5D23FD 5D29D9 5D6151 5D9A5C 5DF72A 5DF95C 5DFA1D 5DFDC9 610701 66A5BB 670C1E |"}
  - {target: 0xa2f7ec, status: hypothesis, text: "- 即値文字列が現れるのは**ボタン側**（arg4/arg5）。例: `45A4E7: 68 ec f7 a2 00 push 0xa2f7ec`。`0xA2F7EC` の先頭バイトは `00` = 空文字列（直後の `\"MemoryHeap::MemoryProblem\"` は別文字列。`0xA2F7F0` が本体）。空文字 → 既定 `\"Ok\"`（`0x5BCA1B`）。"}
  - {target: 0x5CCBC8, status: hypothesis, text: "- **(a) 文言テーブル（GMST）— chargen 名エラーの site `0x5CCBC8`**"}
  - {target: 0xb38cf0, status: hypothesis, text: "5ccbb7: a1 f0 8c b3 00    mov eax,ds:0xb38cf0   ; sOk (\"Ok\")"}
  - {target: 0xb39438, status: hypothesis, text: "5ccbbc: 8b 0d 38 94 b3 00 mov ecx,ds:0xb39438   ; sNoNameCharacter (\"You must first enter a valid name.\")"}
  - {target: 0x1, status: hypothesis, text: "5ccbc4: 6a 01             push 0x1               ; arg3 = 1"}
  - {target: 0x579c10, status: hypothesis, text: "5ccbc8: e8 43 d0 fa ff    call 0x579c10"}
  - {target: 0x5CCB9C, status: hypothesis, text: "- **(b) 可変文言 — 同一ハンドラの `0x5CCB9C`**（`\"%s %s?\"` を sprintf してから渡す）"}
  - {target: 0x5CCB3C, status: hypothesis, text: "5ccb71: 50                push eax                ; 冠詞（a/an。0x5CCB3C の母音判定で選択）"}
  - {target: 0x24, status: hypothesis, text: "5ccb72: 8d 44 24 24       lea eax,[esp+0x24]      ; 出力バッファ"}
  - {target: 0xa6b4d8, status: hypothesis, text: "5ccb76: 68 d8 b4 a6 00    push 0xa6b4d8           ; \"%s %s?\""}
  - {target: 0x402e30, status: hypothesis, text: "5ccb7c: e8 af 62 e3 ff    call 0x402e30           ; BSString 整形（sprintf 相当。後始末は 5ccbaf に合算）"}
  - {target: 0x2c, status: hypothesis, text: "5ccb8d: 8b 74 24 2c       mov esi,[esp+0x2c]      ; = 整形バッファ"}
  - {target: 0x5C2BA0, status: hypothesis, text: "; arg6=0, arg5=sNo, arg4=sYes, arg3=1, arg2=0x5C2BA0, arg1=esi"}
  - {target: 0x579c10, status: hypothesis, text: "5ccb9c: e8 6f d0 fa ff    call 0x579c10"}
  - {target: 0x2c, status: hypothesis, text: "5ccbaf: 83 c4 2c          add esp,0x2c            ; 整形 4 + delete 1 + 6 引数"}
  - {target: 0x494ACB, status: hypothesis, text: "- **(c) 間接（ローカル）— `0x494ACB`**（7 push、`add esp,0x1c`。本文は `[esp+0x40]` のローカル、ボタンは 3 種の GMST）"}
  - {target: 0x0, status: hypothesis, text: "494aba: 6a 00             push 0x0"}
  - {target: 0x40, status: hypothesis, text: "494abe: 8b 4c 24 40       mov ecx,[esp+0x40]     ; 本文（ローカル）"}
  - {target: 0x48, status: hypothesis, text: "494ac3: 8b 44 24 48       mov eax,[esp+0x48]"}
  - {target: 0x0, status: hypothesis, text: "494ac8: 6a 00             push 0x0"}
  - {target: 0x579c10, status: hypothesis, text: "494acb: e8 40 51 0e 00    call 0x579c10"}
  - {target: 0x1c, status: hypothesis, text: "494ad0: 83 c4 1c          add esp,0x1c"}
  - {target: 0x50D358, status: hypothesis, text: "- **(d) 関数戻り値 — `0x50D358`**（引数を先に積み、`0x52EAB0` の戻り値を arg1 に push）"}
  - {target: 0x0, status: hypothesis, text: "50d348: 6a 00             push 0x0               ; arg5"}
  - {target: 0x1, status: hypothesis, text: "50d34b: 6a 01             push 0x1               ; arg3"}
  - {target: 0x0, status: hypothesis, text: "50d34d: 6a 00             push 0x0               ; arg2"}
  - {target: 0x52EAB0, status: hypothesis, text: "50d34f: 55                push ebp               ; 0x52EAB0 の引数"}
  - {target: 0x52eab0, status: hypothesis, text: "50d352: e8 59 17 02 00    call 0x52eab0          ; ← 本文を返す"}
  - {target: 0x579c10, status: hypothesis, text: "50d358: e8 b3 c8 06 00    call 0x579c10"}
  - {target: 0x14, status: hypothesis, text: "50d360: 83 c4 14          add esp,0x14"}
  - {target: 0x579C10, status: hypothesis, text: "- `0x579C10` は `0x5BC8B0`/`0x5BCC00` を呼んで**そのまま `ret`**。ループ・メッセージポンプ・`Sleep`/`GetMessage` 系の import 呼び出しは関数内に無い（`0x5BC8B0` 本体に `ds:0xA2xxxx` の IAT call は 0 件）。"}
  - {target: 0x14, status: hypothesis, text: "- `5ccbc8 call` → `5ccbcd add esp,0x14` → SEH 復元 → `ret 8`（即 return）"}
  - {target: 0x18, status: hypothesis, text: "- `4ae97e call` → `4ae983 add esp,0x18` → `pop edi; mov al,1; ...`"}
  - {target: 0x2c, status: hypothesis, text: "- `50d358 call` → `50d35d mov esi,[esi+0x2c]` → `add esp,0x14` → 続行"}
  - {target: 0x5CCBC8, status: hypothesis, text: "### 7. chargen の name 検証 → この経路（該当 site = `0x5CCBC8`）"}
  - {target: 005CC200, status: hypothesis, text: "`FUN_005CC200`（`0x5CC200`、`ret 8` = thiscall 2 引数、`ecx`=RaceSexMenu）が chargen の Done 通知を処理する。"}
  - {target: 0xfffffff8, status: hypothesis, text: "5cc203: 83 e4 f8         and esp,0xfffffff8"}
  - {target: 0x8, status: hypothesis, text: "5cc25a: 8b 5d 08         mov ebx,[ebp+0x8]      ; id"}
  - {target: 0x5a, status: hypothesis, text: "5cc277: 83 fb 5a         cmp ebx,0x5a           ; id == 90"}
  - {target: 0x5cc8ba, status: hypothesis, text: "5cc27a: 0f 85 3a 06 00 00 jne 0x5cc8ba"}
  - {target: 0x8, status: hypothesis, text: "5ccbe2: c2 08 00         ret 0x8"}
  - {target: 0x5A, status: hypothesis, text: "`race_sex_menu.xml` の `race_button_done` は `<id> 90 </id>`（L211-213）。→ **Done ボタン id = 90 = 0x5A**。"}
  - {target: 0x5A, status: hypothesis, text: "- id=0x5A 分支内で `0xFAE` 比較が一致すると検証ブロック `0x5CCA77` へ:"}
  - {target: 0x5cca77, status: hypothesis, text: "5cc2d0: 0f 8b a1 07 00 00 jnp 0x5cca77   ; 0xFAE 同士が等しい → 検証"}
  - {target: 0x5CCA77, status: hypothesis, text: "- 検証本体（`0x5CCA77`〜`0x5CCB08`、空/空白のみ拒否）:"}
  - {target: 0x30, status: hypothesis, text: "5cca77: 8b 4e 30         mov ecx,[esi+0x30]     ; 名前 tile"}
  - {target: 0xfde, status: hypothesis, text: "5cca7a: 68 de 0f 00 00   push 0xfde"}
  - {target: 0x16, status: hypothesis, text: "5cca7f: c6 44 24 16 01   mov byte [esp+0x16],1  ; ← push 後なので物理 slot は [esp+0x12]（空白フラグ初期値 1）"}
  - {target: 0x588c10, status: hypothesis, text: "5cca86: e8 85 c1 fb ff   call 0x588c10          ; GetString(0xFDE)"}
  - {target: 0x1, status: hypothesis, text: "5cca92: 83 c0 01         add eax,0x1"}
  - {target: 0x5cca90, status: hypothesis, text: "5cca97: 75 f7            jne 0x5cca90           ; strlen"}
  - {target: 0x5ccadf, status: hypothesis, text: "5cca9b: 74 42            je 0x5ccadf            ; 長さ 0（空文字）→ 空白ループを飛ばす（フラグは 1 のまま）"}
  - {target: 0x30, status: hypothesis, text: "5ccaa0: 8b 4e 30         mov ecx,[esi+0x30]"}
  - {target: 0xfde, status: hypothesis, text: "5ccaa3: 68 de 0f 00 00   push 0xfde"}
  - {target: 0x588c10, status: hypothesis, text: "5ccaa8: e8 63 c1 fb ff   call 0x588c10"}
  - {target: 0x20, status: hypothesis, text: "5ccaad: 80 3c 38 20      cmp byte [eax+edi],0x20 ; ' ' のみ空白扱い"}
  - {target: 0x5ccab7, status: hypothesis, text: "5ccab1: 74 04            je 0x5ccab7"}
  - {target: 0x12, status: hypothesis, text: "5ccab3: 88 5c 24 12      mov byte [esp+0x12],bl  ; 非空白あり → フラグ 0（bl=0）"}
  - {target: 0x5ccaa0, status: hypothesis, text: "5ccadd: 72 c1            jb 0x5ccaa0            ; 全文字走査"}
  - {target: 0x30, status: hypothesis, text: "5ccadf: 8b 4e 30         mov ecx,[esi+0x30]"}
  - {target: 0xb39440, status: hypothesis, text: "5ccae2: 8b 3d 40 94 b3 00 mov edi,ds:0xb39440   ; sEnterName = \"Enter character name.\""}
  - {target: 0xfde, status: hypothesis, text: "5ccae8: 68 de 0f 00 00   push 0xfde"}
  - {target: 0x588c10, status: hypothesis, text: "5ccaed: e8 1e c1 fb ff   call 0x588c10"}
  - {target: 0x98539f, status: hypothesis, text: "5ccaf4: e8 a6 88 3b 00   call 0x98539f          ; 文字列比較（CRT 0x985283）"}
  - {target: 0x8, status: hypothesis, text: "5ccaf9: 83 c4 08         add esp,0x8"}
  - {target: 0x5ccbb7, status: hypothesis, text: "5ccafe: 0f 84 b3 00 00 00 je 0x5ccbb7          ; プレースホルダと一致 → エラー"}
  - {target: 0x12, status: hypothesis, text: "5ccb04: 38 5c 24 12      cmp byte [esp+0x12],bl  ; bl=0"}
  - {target: 0x5ccbb7, status: hypothesis, text: "5ccb08: 0f 85 a9 00 00 00 jne 0x5ccbb7         ; フラグ≠0（全空白/空）→ エラー"}
  - {target: 0x20, status: hypothesis, text: "→ **空文字（長さ 0）または空白（0x20）のみ、またはプレースホルダ `sEnterName` と一致 → `0x5CCBB7` → `0x5CCBC8` でメッセージボックス**。`[確定(命令)]`"}
  - {target: 0x5CCB0E, status: hypothesis, text: "- 正しい名前のときは `0x5CCB0E` 以降へ進み、冠詞（a/an）＋種族名で `\"%s %s?\"` を作って `0x5CCB9C` の Yes/No ダイアログを出す（同関数の別 site）。"}
  - {target: 0x5CC966, status: hypothesis, text: "- 同関数の他 site: `0x5CC966` = `sRandomizeFace`（\"Randomize face?\"、cb `0x5C9FC0`）、`0x5CCCB4` = `sResetFace`（\"Reset face?\"、cb `0x5C9F70`）。GMST スロット: `0xB39450`=sRandomizeFace、`0xB39448`=sResetFace。"}
  - {target: 00579C10, status: hypothesis, text: "| メッセージ表示経路の関数 | **`FUN_00579C10`**（変則 cdecl、`text,cb,flag,btn1,...`）→ 実体 `0x5BC8B0`（必要時 `0x5BCC00`） | `[確定(命令)]` §1 |"}
  - {target: 005CC200, status: hypothesis, text: "| chargen 名検証の該当 | **あり**。`FUN_005CC200` の id 0x5A（Done, id 90）→ `0x5CCA77` → site **`0x5CCBC8`** | `[確定(命令)]` §7 |"}
  - {target: 0xFDE, status: hypothesis, text: "2. **文言供給**: 本文・ボタンラベルは**呼び出し側が `const char*` で渡す**（GMST 値 / sprintf バッファ / 関数戻り値）。MessageMenu は受け取った文字列を `0xFDE` に SetString するだけで、整形もローカライズ解決もしない。ボタンは可変長（NULL 終端）、空ラベルは既定 `\"Ok\"`。"}
  - {target: 0x5BC8B0, status: hypothesis, text: "- **N1（arg4 = NULL）**: `0x5BC8B0` は `5bc9f4 mov eax,[esp+0x48]` の後 `5bca07 je 0x5bca2e` で分岐し、NULL でも `0xFA1=1.0`（可視）を設定して表示する。→「ボタン無し＝表示されない」ではない。"}
  - {target: 0x4AEA96, status: hypothesis, text: "- **N2（4 push に見える site `0x4AEA96`）**: 直近 window では 4 push だが `add esp,0x14`（5 引数）。唯一の入口 `0x4AE99C: 6a 00 push 0x0` → `jne 0x4aea84` で 5 個目が積まれている。→ **直近数命令だけの引数数判定は誤る**（本稿は入口分岐まで確認）。"}
  - {target: 0x579C10, status: hypothesis, text: "- **N3（menu 未生成）**: `0x579C10` は `0x582160(0,1)` が 0 なら `579ce3 xor al,al` で false を返し、ボックスを出さない（クラッシュしない）。"}
  - {target: 0xA2F7EC, status: hypothesis, text: "- **N4（即値文字列の誤読）**: `0xA2F7EC` は先頭 `00` の空文字列。`0xA2F7F0` の `\"MemoryHeap::MemoryProblem\"` を arg と誤認しないこと（生バイト `00 00 00 00 4d 65 6d ...`）。"}
  - {target: 0x5c, status: hypothesis, text: "- **arg2（callback）の呼び出し点**: `[MessageMenu+0x5c]` への書き込み（`0x5BCA01`）は確認。consumer は本稿で読んでいない（UI 帯に `call [reg+0x5c]` は 0 件、`0x8D9288` の 1 件は別構造体）。→ `[未確定]`"}
  - {target: 0xFAE, status: hypothesis, text: "- **`0xFAE` の意味**: `0x579C10`（==2.0 で分岐）と `0x5CC200`（比較一致で名検証）の両方で使われるが、trait 名は未確定（v594 は「[+0x7e] 現在値」と記す）。→ `[未確定]`"}
  - {target: 0xB38CF0, status: hypothesis, text: "- **GMST スロット名の全同定**: 66 site のうち名前を確認したのは `0xB38CF0`=sOk / `0xB38CF8`=sYes / `0xB38D00`=sNo / `0xB38D08`=sCancel / `0xB39438`=sNoNameCharacter / `0xB39440`=sEnterName / `0xB39448`=sResetFace / `0xB39450`=sRandomizeFace のみ。他は番地のみ。→ `[未確定]`"}
  - {target: 0xB3, status: hypothesis, text: "- **分類の境界**: `5D024B` / `5D241E` / `5D9A7A` は同一 16 行 window 内に前の call が入り、arg1 の供給元を「直前の `mov ds:0xB3xxxx`」と機械判定した。人手再確認の余地あり。→ `[部分確定]`"}
  - {target: 0x579CF0, status: hypothesis, text: "- **`0x579CF0`（別ラッパ、caller 3 件）の位置づけ**: 同じ `0x5BC8B0` を呼ぶが、本稿の対象外。→ `[未確定]`"}
  - {target: 0x2c, status: hypothesis, text: "- **メッセージ本文 tile の XML 対応**: `[MessageMenu+0x2c]`=本文 / `[+0x34]`=ボタン1 と読めるが、`0x5BC5E0`（id→tile）を辿っていない。→ `[部分確定]`"}
  - {target: 0xA63ABC, status: hypothesis, text: "- 手順: ①文字列 `sNoNameCharacter` / `\"You must first enter a valid name.\"` を exe から検索（file offset 6696124 / 6696144）→ VA `0xA63ABC` / `0xA63AD0` → ②`objdump_text.txt` の即値 push から GMST 登録関数 `0x9F7B10` とスロット `0xB39438` → ③スロット xref（`0x5CCBBC`）→ ④呼び出し先 `0x579C10` → ⑤`grep -c \"call   0x579c10\"` = 90 → ⑥`grep -B16 -A3` の 1 回走査で 90 site を分割し、arg1 供給元で分類 → ⑦代表 site を `read` で逐語確認 → ⑧`0x579C10` / `0x5BC8B0` / `0x5BCC00` / `0x5CC200` の頭と尾の生バイトを exe から直接確認。"}
  - {target: 00579C10, status: hypothesis, text: "台帳追記用: `v722 | showMessage | FUN_00579C10（cdecl 可変長、text,cb,flag,btn1,...,NULL）→ 0x5BC8B0/0x5BCC00。call site 90（即値0/GMST66/可変20/間接3/戻値1）。非ブロッキング。chargen 名検証 = FUN_005CC200 id 0x5A → 0x5CCA77 → site 0x5CCBC8。XML: menus/message_menu.xml`"}
値表: claims.tsv#39444-39582, targets.tsv

# v722 — メッセージ表示経路（MessageBox → MessageMenu）（採番 v722）

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。読み取りのみ。
- 目的: 「モーダルなメッセージボックスを出す関数」を同定し、引数規約・全 call site・文言の供給元・ブロッキング性・chargen 名検証の該当 site を確定する。
- 手法: `D:\re\objdump_text.txt`（行番号 → `read` offset）と `D:\re\addr_index.tsv`（VA→行）。grep 以外で全ファイル走査はしていない。生バイトは `Oblivion.exe` の該当 RVA を直接 read して確認。decompile は使っていない。
- 先行: `v721_text_draw_canon.md`（TileText 描画）、`v588`/`v595`（MessageMenu の notify / init / `0x5BC8B0` の 5 引数）。
- 判定語: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。アドレスは 6 桁。
- 禁止範囲（`0x575B40` / `0x592390` / `0x576670`）は読んでいない。

---

## 事実

### 1. 同定: メッセージボックス表示 API = `FUN_00579C10`

GMST 名 `sNoNameCharacter`（`0xA63ABC`）/ 値 `"You must first enter a valid name."`（`0xA63AD0`）の登録関数（`0x9F7B10`）から GMST スロット `0xB39438` を特定し、その唯一のコード xref を辿った。

- GMST 登録（`0x9F7B10`、`objdump_text.txt` L2187387-2187394）:
  ```
  9f7b10: 68 d0 3a a6 00   push 0xa63ad0   ; "You must first enter a valid name."
  9f7b15: 68 bc 3a a6 00   push 0xa63abc   ; "sNoNameCharacter"
  9f7b1a: b9 38 94 b3 00   mov  ecx,0xb39438
  9f7b1f: e8 4c 1f a2 ff   call 0x419a70
  ```
- スロット `0xB39438` の**読み出し**コード xref は 1 件だけ（`0x5CCBBC`。他は `0xA22F90` の `mov ecx,0xb39438; jmp 0x4055e0` thunk）。その site が呼ぶのが `0x579C10`:
  ```
  5ccbb7: a1 f0 8c b3 00   mov  eax,ds:0xb38cf0   ; sOk（=0xB38CF0）
  5ccbbc: 8b 0d 38 94 b3 00 mov ecx,ds:0xb39438   ; sNoNameCharacter
  5ccbc2: 53               push ebx               ; arg5 = NULL
  5ccbc3: 50               push eax               ; arg4 = "Ok"
  5ccbc4: 6a 01            push 0x1               ; arg3 = 1
  5ccbc6: 53               push ebx               ; arg2 = 0（callback なし）
  5ccbc7: 51               push ecx               ; arg1 = text
  5ccbc8: e8 43 d0 fa ff   call 0x579c10
  5ccbcd: 83 c4 14         add  esp,0x14          ; 5 引数を caller が後始末
  ```
  → **`FUN_00579C10(text, callback, flag, button1, ... , NULL)` が MessageBox の表示 API**。`[確定(命令)]`

- `0x579C10` は中で実体 `0x5BC8B0` を呼ぶ（`0x579CB7` / `0x579CD9`）。`0x5BC8B0` の引数契約は 5（`v595` と一致、本稿でも後述の frame 読みで再確認）。

### 2. 規約: `FUN_00579C10` は cdecl・可変長（引数個数は固定でない）

- 関数先頭の実バイト: `0x579C10 = 51`（`push ecx`、ローカル 4 B 確保）。
- 末尾の実バイト: `0x579CE6 = c3`（`ret`）。`ret n` ではない。
  ```
  579ce3: 32 c0    xor al,al      ; メニュー未生成時の戻り値 false
  579ce5: 59       pop ecx
  579ce6: c3       ret            ; ← cdecl
  ```
- caller 側はすべて `call 0x579c10` の直後に `add esp,0xN` で後始末する（90/90 site）。→ **cdecl（caller clean）**。`[確定(命令)]`
- **thiscall ではない**: `0x579C10` は先頭 `push ecx` で 4 B ローカルを確保するだけで、`ecx` を this として読む命令が無い。call site 側も `ecx` を this 用に設定しない。`[確定(命令)]`
- 実引数の個数は可変（最小は 5 引数＝固定 4＋ボタン終端。`add esp,0x18`/`0x1c` の 6/7 引数 site もある）。固定 4 引数＋可変長のボタン列。
- 実体 `0x5BC8B0` も cdecl 5 引数: `0x5BCBF0 = 83 c4 24`（ローカル 0x24 の後始末）+ `0x5BCBF3 = c3`。`0x579CBC` / `0x579CDE` に `add esp,0x14`（5 引数）がある。`[確定(命令)]`

### 3. 引数の意味（実体 `0x5BC8B0` = 5 引数。`0x579C10` はその arg1..arg4 と `&arg5` を渡す）

`0x5BC8B0` の frame は `push -1; push seh; push fs; sub esp,0x18; push ebx/ebp/esi/edi; push cookie` = D=0x38。よって
`arg1=[esp+0x3c]` / `arg2=[esp+0x40]` / `arg3=[esp+0x44]` / `arg4=[esp+0x48]` / `arg5=[esp+0x4c]`。

| 実体側の読み | 生 dump | 意味（命令で確認できる範囲） |
|---|---|---|
| `arg2` → `[MessageMenu+0x5c]` | `5bc9f0: 8b 4c 24 40` / `5bca01: 89 4d 5c` | 呼び出し元ポインタ（callback 等）。consumer は未読 |
| `arg3`（byte）→ `[MessageMenu+0x60]` | `5bcb35: 8a 44 24 44` / `5bcb3f: 88 45 60` | フラグ（v594 の base） |
| `arg4` = ボタン1 ラベル | `5bc9f4: 8b 44 24 48` → `[ebp+0x34]` の `0xFDE` へ SetString | 空/NULL なら既定 `sOk` に落ちる（`5bca1b: 8b 15 f0 8c b3 00`） |
| `arg1` = メッセージ本文 | `5bcb15: 8b 44 24 3c` → `[ebp+0x2c]` へ SetString（`5bcb30 call 0x58ced0`） | 空なら GMST `0xB38E10` に差し替え（`5bcb24`） |
| `arg5` = 追加ボタン列の先頭 | `5bca3e: 8b 7c 24 4c`（=`0x579C10` の arg5 の**アドレス**） | 4 B ずつ進めて文字列を読む可変長リスト |

- 可変長ボタンの走査（`0x5BCA4A`〜`0x5BCAFC`、生 dump）:
  ```
  5bca4a: 83 07 04      add dword [edi],0x4
  5bca4d: 8b 07         mov eax,[edi]
  5bca4f: 8b 40 fc      mov eax,[eax-0x4]      ; 次のボタン文字列
  5bca52: 50            push eax
  5bca53: 8d 4c 24 28   lea ecx,[esp+0x28]
  5bca57: e8 b4 d0 e5 ff call 0x419b10         ; BSString 代入
  5bca94: 85 c0         test eax,eax
  5bca96: 74 64         je 0x5bcafc            ; 空文字列で終端
  ...
  5bcaa2: e8 39 fb ff ff call 0x5bc5e0         ; tile 取得（esi は 4→+1 で 5 から。id 4 は arg4 側）
  5bcab5: e8 16 04 fd ff call 0x58ced0         ; SetString(0xFDE, label)
  ```
  `0x419B10` は文字列→BSString 代入（空/NULL で長さ 0）。`0x5BCAFC` で終端処理。
- → **`FUN_00579C10(text, callback, flag, button1, button2, ... , NULL)`**。`[確定(命令)]`
  - 但し arg1/arg4 の**tile の XML 名**（message_text / button_1）との対応は `0x5BC8B0` 内の tile 取得（`0x5BC5E0`）を経由するため、ここでは番地だけ確定（`[部分確定]`）。

- `0x579C10` 自身の分岐: MessageMenu の `0xFAE` が `2.0` と等しい → `0x5BC8B0`、等しくない → `0x5BCC00`。
  ```
  579c86: 68 ae 0f 00 00   push 0xfae
  579c8d: e8 3e ef 00 00   call 0x588bd0
  579c92: d8 1d b4 79 a3 00 fcomp dword [0xa379b4]   ; 2.0
  579c9a: f6 c4 44         test ah,0x44
  579c9d: 7a 22            jp 0x579cc1                  ; !=2.0 → 0x5BCC00
  579cb7: e8 f4 2b 04 00   call 0x5bc8b0                ; ==2.0
  579cd9: e8 22 2f 04 00   call 0x5bcc00
  ```
- `0x5BCC00` = `0x5BC8B0` を呼んだ後、MessageMenu を強制可視化（`0xFA1=1.0` / `0x1772=1.0` / `[+0x24]=1`）する薄いラッパ（`5bcc1b call 0x5bc8b0` / `5bcc81 call 0x58ceb0` / `5bcc91 call 0x58fba0`、末尾 `5bcca1 c3`）。

### 4. 全 call site = 90（`grep -c "call   0x579c10"` = 90、重複なし）

所属関数は「直前に `int3` パディング連続を持つ最初の関数頭」で求めた（47 関数）。全 47 head は objdump 上で直前 2 バイトが `cc cc` であることを確認済み（`/tmp` 側で機械照合、全て一致）。

| 関数頭 | site 数 | site |
|---|---:|---|
| `45A4E0` | 1 | 45A4F1 |
| `45C9C0` | 1 | 45CBCD |
| `465860` | 1 | 466A65 |
| `4949E0` | 1 | 494ACB |
| `4AE8C0` | 6 | 4AE97E, 4AEA0A, 4AEA4D, 4AEA72, 4AEA96, 4AEADC |
| `4B66B0` | 1 | 4B67C6 |
| `4B8A60` | 1 | 4B8ED5 |
| `5071D0` | 1 | 507289 |
| `50D020` | 1 | 50D358 |
| `513280` | 1 | 513582 |
| `524660` | 1 | 524956 |
| `596FE0` | 1 | 5970AC |
| `5976B0` | 1 | 59788F |
| `59A400` | 2 | 59A905, 59AC67 |
| `59BA40` | 2 | 59BB03, 59C3C7 |
| `59C5E0` | 1 | 59C733 |
| `59FF60` | 1 | 5A011A |
| `5AC5E0` | 1 | 5AC616 |
| `5ACE20` | 1 | 5AD05E |
| `5AE140` | 1 | 5AE1CB |
| `5AEDF0` | 3 | 5AEEB3, 5AEFE7, 5AF05D |
| `5B0620` | 1 | 5B0742 |
| `5B5D60` | 1 | 5B5DD6 |
| `5B64C0` | 3 | 5B6505, 5B6535, 5B65BE |
| `5BB880` | 3 | 5BB9BD, 5BBD42, 5BBE48 |
| `5BC180` | 4 | 5BC30B, 5BC33E, 5BC401, 5BC433 |
| `5BDCD0` | 1 | 5BDD27 |
| `5BDE70` | 1 | 5BDF80 |
| **`5CC200`** | 4 | 5CC966, 5CCB9C, **5CCBC8**, 5CCCB4 |
| `5CFD90` | 2 | 5D022E, 5D024B |
| `5D22C0` | 6 | 5D23FD, 5D241E, 5D24DD, 5D291E, 5D29D9, 5D2A46 |
| `5D3D20` | 2 | 5D3DAC, 5D3DF0 |
| `5D3E10` | 1 | 5D3E82 |
| `5D48A0` | 1 | 5D48DA |
| `5D5E50` | 2 | 5D6006, 5D6151 |
| `5D7CA0` | 2 | 5D7F7E, 5D808F |
| `5D9890` | 2 | 5D9A5C, 5D9A7A |
| `5DD3E0` | 1 | 5DD48C |
| `5DDAA0` | 1 | 5DDB02 |
| `5DE920` | 1 | 5DE98F |
| `5DF160` | 11 | 5DF1E1, 5DF72A, 5DF81F, 5DF95C, 5DFA1D, 5DFA8C, 5DFB17, 5DFC91, 5DFCE2, 5DFDC9, 5DFE2A |
| `5FAAE0` | 1 | 5FB492 |
| `610540` | 1 | 610701 |
| `6665E0` | 1 | 666659 |
| `66A400` | 4 | 66A504, 66A532, 66A55F, 66A5BB |
| `670700` | 1 | 670C1E |
| `671620` | 2 | 672D8C, 67391A |

### 5. 文言（arg1）の分類: 即値文字列 0 / 文言テーブル 66 / 可変文言 20 / 間接 3 / 関数戻り値 1

分類規則 = `call 0x579c10` の直前に push された arg1 レジスタの、直近の `mov/lea` 供給元。call を挟む場合は「関数戻り値」、`lea [esp+..]`/sprintf 後なら「可変文言」、`ds:0xB3xxxx` なら「文言テーブル（GMST スロット）」、`[esp+..]` の単純ロードは「間接（ローカル/引数）」。

| 分類 | 件数 | site |
|---|---:|---|
| 固定文言（即値文字列を arg1 に push） | **0** | — |
| 文言テーブル引き（GMST 文字列スロット `ds:0xB3xxxx`） | 66 | 45A4F1 45CBCD 466A65 4AE97E 4AEA0A 4AEA4D 4AEA72 4AEA96 4AEADC 4B67C6 524956 59AC67 59BB03 59C3C7 5A011A 5AC616 5AD05E 5AE1CB 5AEEB3 5AEFE7 5AF05D 5B0742 5B5DD6 5B6505 5B6535 5B65BE 5BBD42 5BBE48 5BC30B 5BC33E 5BC401 5BC433 5BDD27 5BDF80 5CC966 5CCBC8 5CCCB4 5D024B 5D241E 5D24DD 5D291E 5D2A46 5D3DAC 5D3DF0 5D3E82 5D6006 5D7F7E 5D808F 5D9A7A 5DD48C 5DDB02 5DE98F 5DF1E1 5DF81F 5DFA8C 5DFB17 5DFC91 5DFCE2 5DFE2A 5FB492 666659 66A504 66A532 66A55F 672D8C 67391A |
| 可変文言（ローカルバッファ＋`0x402E30`/`0x4028D0` 整形） | 20 | 4B8ED5 507289 5970AC 59788F 59A905 59C733 5BB9BD 5CCB9C 5D022E 5D23FD 5D29D9 5D6151 5D9A5C 5DF72A 5DF95C 5DFA1D 5DFDC9 610701 66A5BB 670C1E |
| 間接（ローカル/引数の文字列をそのまま渡す） | 3 | 494ACB 513582 5D48DA |
| 関数戻り値（直前に call があり、その `eax` を arg1 に push） | 1 | 50D358 |

- 数値メッセージ ID（数値テーブル引き）として渡す site は **0**（arg1 は常に `const char*`）。
- 即値文字列が現れるのは**ボタン側**（arg4/arg5）。例: `45A4E7: 68 ec f7 a2 00 push 0xa2f7ec`。`0xA2F7EC` の先頭バイトは `00` = 空文字列（直後の `"MemoryHeap::MemoryProblem"` は別文字列。`0xA2F7F0` が本体）。空文字 → 既定 `"Ok"`（`0x5BCA1B`）。

#### 代表 4 件の実引数

- **(a) 文言テーブル（GMST）— chargen 名エラーの site `0x5CCBC8`**
  ```
  5ccbb7: a1 f0 8c b3 00    mov eax,ds:0xb38cf0   ; sOk ("Ok")
  5ccbbc: 8b 0d 38 94 b3 00 mov ecx,ds:0xb39438   ; sNoNameCharacter ("You must first enter a valid name.")
  5ccbc2: 53                push ebx               ; arg5 = 0 → ボタン列終端
  5ccbc3: 50                push eax               ; arg4 = "Ok"
  5ccbc4: 6a 01             push 0x1               ; arg3 = 1
  5ccbc6: 53                push ebx               ; arg2 = 0（callback なし）
  5ccbc7: 51                push ecx               ; arg1 = 本文
  5ccbc8: e8 43 d0 fa ff    call 0x579c10
  ```
- **(b) 可変文言 — 同一ハンドラの `0x5CCB9C`**（`"%s %s?"` を sprintf してから渡す）
  ```
  5ccb70: 51                push ecx                ; 種族名
  5ccb71: 50                push eax                ; 冠詞（a/an。0x5CCB3C の母音判定で選択）
  5ccb72: 8d 44 24 24       lea eax,[esp+0x24]      ; 出力バッファ
  5ccb76: 68 d8 b4 a6 00    push 0xa6b4d8           ; "%s %s?"
  5ccb7b: 50                push eax
  5ccb7c: e8 af 62 e3 ff    call 0x402e30           ; BSString 整形（sprintf 相当。後始末は 5ccbaf に合算）
  5ccb8d: 8b 74 24 2c       mov esi,[esp+0x2c]      ; = 整形バッファ
  5ccb91: 53 51 52 6a 01 68 a0 2b 5c 00 56
                            ; arg6=0, arg5=sNo, arg4=sYes, arg3=1, arg2=0x5C2BA0, arg1=esi
  5ccb9c: e8 6f d0 fa ff    call 0x579c10
  5ccbaf: 83 c4 2c          add esp,0x2c            ; 整形 4 + delete 1 + 6 引数
  ```
- **(c) 間接（ローカル）— `0x494ACB`**（7 push、`add esp,0x1c`。本文は `[esp+0x40]` のローカル、ボタンは 3 種の GMST）
  ```
  494aba: 6a 00             push 0x0
  494abc: 52                push edx               ; GMST（ボタン3）
  494abd: 51                push ecx               ; GMST（ボタン2）
  494abe: 8b 4c 24 40       mov ecx,[esp+0x40]     ; 本文（ローカル）
  494ac2: 50                push eax               ; GMST（ボタン1）
  494ac3: 8b 44 24 48       mov eax,[esp+0x48]
  494ac7: 50                push eax
  494ac8: 6a 00             push 0x0
  494aca: 51                push ecx               ; arg1
  494acb: e8 40 51 0e 00    call 0x579c10
  494ad0: 83 c4 1c          add esp,0x1c
  ```
- **(d) 関数戻り値 — `0x50D358`**（引数を先に積み、`0x52EAB0` の戻り値を arg1 に push）
  ```
  50d348: 6a 00             push 0x0               ; arg5
  50d34a: 50                push eax               ; arg4 = sOk
  50d34b: 6a 01             push 0x1               ; arg3
  50d34d: 6a 00             push 0x0               ; arg2
  50d34f: 55                push ebp               ; 0x52EAB0 の引数
  50d352: e8 59 17 02 00    call 0x52eab0          ; ← 本文を返す
  50d357: 50                push eax               ; arg1
  50d358: e8 b3 c8 06 00    call 0x579c10
  50d360: 83 c4 14          add esp,0x14
  ```

### 6. ブロッキング性: 呼び出しは待たない（非ブロッキング）

- `0x579C10` は `0x5BC8B0`/`0x5BCC00` を呼んで**そのまま `ret`**。ループ・メッセージポンプ・`Sleep`/`GetMessage` 系の import 呼び出しは関数内に無い（`0x5BC8B0` 本体に `ds:0xA2xxxx` の IAT call は 0 件）。
- 全 90 site の直後は `add esp,0xN`（または `push`+`add esp,0xN`）で、**戻り値を待つループも後方ジャンプも無い**。例:
  - `5ccbc8 call` → `5ccbcd add esp,0x14` → SEH 復元 → `ret 8`（即 return）
  - `4ae97e call` → `4ae983 add esp,0x18` → `pop edi; mov al,1; ...`
  - `50d358 call` → `50d35d mov esi,[esi+0x2c]` → `add esp,0x14` → 続行
- → **表示要求はキュー／設定だけで戻る**。モーダルに見えるのは MessageMenu の `stackingtype &no_click_past;`（`message_menu.xml` L4）と表示状態による。応答は後続フレームの notify（`v588`: MessageMenu 通知 id 2 / ボタン id）で届く。`[確定(命令)]`（待たないこと）／モーダル性の実体は `[部分確定]`（XML と v588 依存）

### 7. chargen の name 検証 → この経路（該当 site = `0x5CCBC8`）

`FUN_005CC200`（`0x5CC200`、`ret 8` = thiscall 2 引数、`ecx`=RaceSexMenu）が chargen の Done 通知を処理する。

- 関数頭と id: 
  ```
  5cc200: 55               push ebp
  5cc201: 8b ec            mov ebp,esp
  5cc203: 83 e4 f8         and esp,0xfffffff8
  5cc22c: 8b f1            mov esi,ecx            ; this = RaceSexMenu
  5cc25a: 8b 5d 08         mov ebx,[ebp+0x8]      ; id
  5cc277: 83 fb 5a         cmp ebx,0x5a           ; id == 90
  5cc27a: 0f 85 3a 06 00 00 jne 0x5cc8ba
  ...
  5ccbe2: c2 08 00         ret 0x8
  ```
  `race_sex_menu.xml` の `race_button_done` は `<id> 90 </id>`（L211-213）。→ **Done ボタン id = 90 = 0x5A**。
- id=0x5A 分支内で `0xFAE` 比較が一致すると検証ブロック `0x5CCA77` へ:
  ```
  5cc2d0: 0f 8b a1 07 00 00 jnp 0x5cca77   ; 0xFAE 同士が等しい → 検証
  ```
- 検証本体（`0x5CCA77`〜`0x5CCB08`、空/空白のみ拒否）:
  ```
  5cca77: 8b 4e 30         mov ecx,[esi+0x30]     ; 名前 tile
  5cca7a: 68 de 0f 00 00   push 0xfde
  5cca7f: c6 44 24 16 01   mov byte [esp+0x16],1  ; ← push 後なので物理 slot は [esp+0x12]（空白フラグ初期値 1）
  5cca84: 33 ff            xor edi,edi
  5cca86: e8 85 c1 fb ff   call 0x588c10          ; GetString(0xFDE)
  5cca8b: 8d 50 01         lea edx,[eax+1]
  5cca90: 8a 08            mov cl,[eax]
  5cca92: 83 c0 01         add eax,0x1
  5cca95: 84 c9            test cl,cl
  5cca97: 75 f7            jne 0x5cca90           ; strlen
  5cca99: 2b c2            sub eax,edx
  5cca9b: 74 42            je 0x5ccadf            ; 長さ 0（空文字）→ 空白ループを飛ばす（フラグは 1 のまま）
  5ccaa0: 8b 4e 30         mov ecx,[esi+0x30]
  5ccaa3: 68 de 0f 00 00   push 0xfde
  5ccaa8: e8 63 c1 fb ff   call 0x588c10
  5ccaad: 80 3c 38 20      cmp byte [eax+edi],0x20 ; ' ' のみ空白扱い
  5ccab1: 74 04            je 0x5ccab7
  5ccab3: 88 5c 24 12      mov byte [esp+0x12],bl  ; 非空白あり → フラグ 0（bl=0）
  5ccad9: 2b c2            sub eax,edx
  5ccadb: 3b f8            cmp edi,eax
  5ccadd: 72 c1            jb 0x5ccaa0            ; 全文字走査
  5ccadf: 8b 4e 30         mov ecx,[esi+0x30]
  5ccae2: 8b 3d 40 94 b3 00 mov edi,ds:0xb39440   ; sEnterName = "Enter character name."
  5ccae8: 68 de 0f 00 00   push 0xfde
  5ccaed: e8 1e c1 fb ff   call 0x588c10
  5ccaf2: 57               push edi
  5ccaf3: 50               push eax
  5ccaf4: e8 a6 88 3b 00   call 0x98539f          ; 文字列比較（CRT 0x985283）
  5ccaf9: 83 c4 08         add esp,0x8
  5ccafc: 85 c0            test eax,eax
  5ccafe: 0f 84 b3 00 00 00 je 0x5ccbb7          ; プレースホルダと一致 → エラー
  5ccb04: 38 5c 24 12      cmp byte [esp+0x12],bl  ; bl=0
  5ccb08: 0f 85 a9 00 00 00 jne 0x5ccbb7         ; フラグ≠0（全空白/空）→ エラー
  ```
  → **空文字（長さ 0）または空白（0x20）のみ、またはプレースホルダ `sEnterName` と一致 → `0x5CCBB7` → `0x5CCBC8` でメッセージボックス**。`[確定(命令)]`
- 正しい名前のときは `0x5CCB0E` 以降へ進み、冠詞（a/an）＋種族名で `"%s %s?"` を作って `0x5CCB9C` の Yes/No ダイアログを出す（同関数の別 site）。
- 同関数の他 site: `0x5CC966` = `sRandomizeFace`（"Randomize face?"、cb `0x5C9FC0`）、`0x5CCCB4` = `sResetFace`（"Reset face?"、cb `0x5C9F70`）。GMST スロット: `0xB39450`=sRandomizeFace、`0xB39448`=sResetFace。

### 8. XML

- メッセージボックスの XML は**存在する**: `/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/tools/BSAFileExtractor/extracted/menus/message_menu.xml`
  - `<menu name="Messagemenu">`、`<class> &MessageMenu; </class>`、`<stackingtype> &no_click_past; </stackingtype>`（L2-4）
  - `<text name="message_text">`（id 2, L37-53）、`<image name="button_1">`（id 4, L55-57）、`button_2`（id 5, L88-90）、`button_3`（id 6, L124-126）。ボタン id は 4〜11。
- chargen の名前欄は `/mnt/c/.../menus/chargen/race_sex_menu.xml` の `<text name="race_name">`（id 10、既定 `<string> </string>` = 空白 1 文字、L48-51）。→ 既定が空白なので「空白のみ拒否」が必要になる。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| メッセージ表示経路の関数 | **`FUN_00579C10`**（変則 cdecl、`text,cb,flag,btn1,...`）→ 実体 `0x5BC8B0`（必要時 `0x5BCC00`） | `[確定(命令)]` §1 |
| 規約 | **cdecl・可変長**（頭 `51` / 尾 `c3`、caller が `add esp,0xN`） | `[確定(命令)]` §2 |
| 固定引数 | 4（text, callback, flag, button1）。arg5 以降がボタン列、NULL 終端 | `[確定(命令)]` §3 |
| call site 総数 | **90**（47 関数） | `[確定(命令)]` §4 |
| 文言の内訳 | 即値 0 / GMST 66 / 可変 20 / 間接 3 / 戻り値 1 | `[部分確定]` §5（2〜3 site は供給元の再確認余地、下記） |
| 数値メッセージ ID 経路 | 0（arg1 は常に `const char*`） | `[確定(命令)]` §5 |
| モーダルか | 見た目はモーダル（`stackingtype=no_click_past`）。**呼び出しは待たない** | 待たない=`[確定(命令)]` §6 / モーダル=`[部分確定]` |
| chargen 名検証の該当 | **あり**。`FUN_005CC200` の id 0x5A（Done, id 90）→ `0x5CCA77` → site **`0x5CCBC8`** | `[確定(命令)]` §7 |
| XML | あり（`message_menu.xml`、chargen は `race_sex_menu.xml`） | `[確定(命令)]` §8 |

## port 要件（3 行）

1. **モーダル性**: MessageMenu は `stackingtype &no_click_past;` で背後のクリックを遮断し、最前面に積む。呼び出し API 自体は待たずに戻る（即時 return）。
2. **文言供給**: 本文・ボタンラベルは**呼び出し側が `const char*` で渡す**（GMST 値 / sprintf バッファ / 関数戻り値）。MessageMenu は受け取った文字列を `0xFDE` に SetString するだけで、整形もローカライズ解決もしない。ボタンは可変長（NULL 終端）、空ラベルは既定 `"Ok"`。
3. **待ちの有無**: 待ち合わせは無い。応答は後続フレームの notify（MessageMenu 通知 id 2 / ボタン id）で返るので、port は「表示して即 return、結果はコールバックで受ける」モデルにする（ブロッキング呼び出しにしない）。

## 陰性対照

- **N1（arg4 = NULL）**: `0x5BC8B0` は `5bc9f4 mov eax,[esp+0x48]` の後 `5bca07 je 0x5bca2e` で分岐し、NULL でも `0xFA1=1.0`（可視）を設定して表示する。→「ボタン無し＝表示されない」ではない。
- **N2（4 push に見える site `0x4AEA96`）**: 直近 window では 4 push だが `add esp,0x14`（5 引数）。唯一の入口 `0x4AE99C: 6a 00 push 0x0` → `jne 0x4aea84` で 5 個目が積まれている。→ **直近数命令だけの引数数判定は誤る**（本稿は入口分岐まで確認）。
- **N3（menu 未生成）**: `0x579C10` は `0x582160(0,1)` が 0 なら `579ce3 xor al,al` で false を返し、ボックスを出さない（クラッシュしない）。
- **N4（即値文字列の誤読）**: `0xA2F7EC` は先頭 `00` の空文字列。`0xA2F7F0` の `"MemoryHeap::MemoryProblem"` を arg と誤認しないこと（生バイト `00 00 00 00 4d 65 6d ...`）。

## 未確定

- **arg2（callback）の呼び出し点**: `[MessageMenu+0x5c]` への書き込み（`0x5BCA01`）は確認。consumer は本稿で読んでいない（UI 帯に `call [reg+0x5c]` は 0 件、`0x8D9288` の 1 件は別構造体）。→ `[未確定]`
- **`0xFAE` の意味**: `0x579C10`（==2.0 で分岐）と `0x5CC200`（比較一致で名検証）の両方で使われるが、trait 名は未確定（v594 は「[+0x7e] 現在値」と記す）。→ `[未確定]`
- **GMST スロット名の全同定**: 66 site のうち名前を確認したのは `0xB38CF0`=sOk / `0xB38CF8`=sYes / `0xB38D00`=sNo / `0xB38D08`=sCancel / `0xB39438`=sNoNameCharacter / `0xB39440`=sEnterName / `0xB39448`=sResetFace / `0xB39450`=sRandomizeFace のみ。他は番地のみ。→ `[未確定]`
- **分類の境界**: `5D024B` / `5D241E` / `5D9A7A` は同一 16 行 window 内に前の call が入り、arg1 の供給元を「直前の `mov ds:0xB3xxxx`」と機械判定した。人手再確認の余地あり。→ `[部分確定]`
- **`0x579CF0`（別ラッパ、caller 3 件）の位置づけ**: 同じ `0x5BC8B0` を呼ぶが、本稿の対象外。→ `[未確定]`
- **メッセージ本文 tile の XML 対応**: `[MessageMenu+0x2c]`=本文 / `[+0x34]`=ボタン1 と読めるが、`0x5BC5E0`（id→tile）を辿っていない。→ `[部分確定]`

## 来歴

- 2026-12-08 / v722 / RE レーン A（showMessage）。`Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）を読み取りのみ。
- 手順: ①文字列 `sNoNameCharacter` / `"You must first enter a valid name."` を exe から検索（file offset 6696124 / 6696144）→ VA `0xA63ABC` / `0xA63AD0` → ②`objdump_text.txt` の即値 push から GMST 登録関数 `0x9F7B10` とスロット `0xB39438` → ③スロット xref（`0x5CCBBC`）→ ④呼び出し先 `0x579C10` → ⑤`grep -c "call   0x579c10"` = 90 → ⑥`grep -B16 -A3` の 1 回走査で 90 site を分割し、arg1 供給元で分類 → ⑦代表 site を `read` で逐語確認 → ⑧`0x579C10` / `0x5BC8B0` / `0x5BCC00` / `0x5CC200` の頭と尾の生バイトを exe から直接確認。
- 使用ファイル: `D:\re\objdump_text.txt`（行番号で slice）、`D:\re\addr_index.tsv`（VA→行、4 件のみ）、`/tmp/opencode/v722_sites2.txt`（grep 結果の作業コピー）。`tmp/re/v721_text_draw_canon.md` は読むだけ。
- `[Ghidra:不可]`（instances 0）。decompile 単独根拠は使っていない。

台帳追記用: `v722 | showMessage | FUN_00579C10（cdecl 可変長、text,cb,flag,btn1,...,NULL）→ 0x5BC8B0/0x5BCC00。call site 90（即値0/GMST66/可変20/間接3/戻値1）。非ブロッキング。chargen 名検証 = FUN_005CC200 id 0x5A → 0x5CCA77 → site 0x5CCBC8。XML: menus/message_menu.xml`
