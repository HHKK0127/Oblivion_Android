id: v1013
title: v1013 — スクリプト VM の命令表・実行入口・オブジェクト紐づけ・変数格納
claim: SCPT は 20 B の SCHR と非暗号の SCDA バイトコード [u16 op][u16 argLen]（0x001C のみ固定 4 B [op][u16 refSlot]）を持ち、vanilla ESM の 2393 スクリプトは 2393/2393 完走（65628 命令・141 種）。実行は 0x5169C2 で opcode 0x10 begin をブロック型表 0xB0AF48 の impl へ、0x10..0x1E を switch 0x516B76（class 表 0x517320 / jump 表 0x517300）へ、その他を 0x517036→0x4FCA30→entry+0x18 impl へ dispatch する。オブジェクトは ESM の SCRI→SCPT と実行時 BaseExtraList の extra type 0x12（+0xC Script / +0x10 ScriptEventList）で結び、イベントは (form,bit) リストへ OR 蓄積され 0x4FBE00/0x4F9EC0 で実行、クエストは fQuestScriptDelayTime（既定 5.0 秒、0xB09E28）周期、ローカル変数は ScriptEventList+0x0C の double 値、グローバルは GLOB+0x24 の float 値に置く。
status: confirmed
kind: 部分確定
targets: 0xB0AF48, 0x5169C2, 0x516835, 0x516A23, 0x516B76, 0x517300, 0x517320, 0x517036, 0x4FCA30, 0x4FBAA0, 0x4FC0D0, 0x4FC7A0, 0x4F9EC0, 0x4FBE00, 0x4FBB60, 0x4FBF90, 0x4FB580, 0x4FB5F0, 0x4FB630, 0x4FBDC0, 0x4FA910, 0x4FA110, 0x4FAB20, 0x4F7330, 0x41E900, 0x41E920, 0x531290, 0x52B1F0
evidence: 確定(命令), 確定(データ), 部分確定, 推定, 未確定
created: 2026-12-19
split: none

# v1013 — スクリプト VM の命令表・実行入口・オブジェクト紐づけ（read-only 解析）

対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
入力: `/mnt/d/re/Oblivion.esm`、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`、既存 `tmp/re/`（s57 / s59 / s69 / v141 等の参照のみ）。
probe / 中間物（repo 外）: `/tmp/opencode/v1013_final_stats.py`（ESM 全走査）、`/tmp/opencode/v1013_exe.py`（PE / 表 / バイト列）、`/tmp/opencode/v1013_dis_more.txt`。`app/`・`rust/` は編集せず、commit していない。

## 1. SCPT レコード構造（ESM 実測）

`/mnt/d/re/Oblivion.esm` を全走査（record 総数 1,167,017、SCPT 2,393、圧縮フラグ 0x40000 のレコードは zlib 展開して subrecord を列挙）。

- SCPT 2,393 件すべてで subrecord walk 完走（2393/2393）。subrecord 出現数:
  `EDID 2393, SCHR 2393, SCDA 2393, SCTX 2393, SCVR 7266, SLSD 7266, SCRO 10848, SCRV 996`。
- `SCHR` は全件 20 B。実測フィールド:
  - `+0x00`: 全 2393 件で `0`。
  - `+0x04`: `SCRO 数 + SCRV 数` と全 2393 件で一致（refCount）。
  - `+0x08`: `SCDA のバイト長` と全 2393 件で一致（compiledLength）。
  - `+0x0C`: `SCVR/SLSD の件数` と一致するのは 1855/2393（残り 538 件は不一致。SLSD index 最大値とは 2250/2393 で一致）。`variableCount` / `lastVarIndex` の厳密な意味は未確定。
  - `+0x10`: `scriptType` 分布 = `{0: 2031, 1: 265, 256 (0x100): 97}`。ESM の SCRI 参照元は type 0 がオブジェクト基底フォーム、type 1 が QUST、256 は ScriptEffect* ブロックを持つ魔法効果系（推定）。
  例: SCPT `0x0009764C` の SCHR bytes `00 00 00 00 03 00 00 00 08 02 00 00 07 00 00 00 00 00 00 00` → dw=(0,3,520,7,0)、SCDA 520 B。
- `SCDA` は全 2393 件に存在（合計 807,893 B、最大 7,371 B（SCPT 0x00018FFC））。暗号化・難読化は無く、平文の `[u16 opcode][u16 argLen][argLen bytes]` 形式。
  - 例外は `0x001C` のみ固定 4 B `[u16 0x001C][u16 refSlot]`（argLen フィールドを slot 番号に流用。slot 分布 1..37、合計 5,647、最頻 slot 1 = 2,702）。
  - 先頭 4 B は全 2393 件が `1d 00 00 00`（Prologue 0x1D）。最終命令は `0x0011` が 2,321 件、`0x001D` が 72 件。
  - 命令総数 65,628、distinct opcode 141 種、完走 2393/2393（fail 0）。
- `SCTX` は全 2393 件（ソーステキスト、例 `0x9764C` は 1,255 B）。`SCVR` は変数名文字列（7266 件）、`SLSD` は 24 B 固定 × 7266 件（+0 に u32 の変数 index、+8 に double 初期値、+0x10 に byte 型フラグ。+17..+23 に `cd` 埋めが残る例あり）、`SCRO`/`SCRV` は各 4 B（FormID / 変数 index）。

## 2. 命令ディスパッチと命令表

### 2.1 関数表 0xB0AF48（既知の基底・格子を実測で再確認）

- 533 行を読み出し（`[0xB0AF48, 0xB10268 + 0x28)`）、`0xB0AF48 + idx*0x28` の layout は `+0 name* / +4 alias* / +8 opid / +0xC desc* / +0x10 flagA / +0x12 argn / +0x14 argdesc* / +0x18 impl / +0x1C dispatcher / +0x20 helper / +0x24 f24`。
- idx 0..531 の 532 件（うち idx 162 は opid `0x183` の内部 fence `ADD NEW CONSOLE COMMANDS BEFORE THIS ONE!!!`、argdesc=0, impl=0, dispatcher=0）、idx 532 は終端 sentinel `0xB10268`（opid `0x1171`、`ADD NEW FUNCTIONS BEFORE THIS ONE!!!`、impl=0）。
- バンド: block 31（opid 0x000..0x01E）/ console 132（0x100..0x183、fence 含む）/ function 369（0x1000..0x1170）/ sentinel 1。opid 重複 0。
- dispatcher 分布: `0x4FDE30` = 528、`0x500130` = 2（0x1000 MessageBox など可変長）、`0x500150` = 1（0x1059 Message）、`0` = 2（idx162 fence と sentinel）。impl=0 は fence 2 + `UnusedFunction1`(0x1019) / `UnusedFunction2`(0x101A) / `GetScriptVariable`(0x1035) / `GetQuestVariable`(0x104F) の 6 件。helper(+0x20) 非 0 は 169 件。argn 合計（有効 532 件）: 0=251, 1=195, 2=65, 3=12, 4=5, 5=3, 6=1。

### 2.2 文実行器 0x5169C2（function B）と制御オペコード switch

実命令（`objdump_text.txt`、バイト列は PE 読み出しと一致）:

```text
0x5169C2: 53 55 56 57 ...                      push ebx/ebp/esi/edi (SEH 付き)
0x5169FC: 8b 8c 24 64 07 00 00                 mov ecx,[esp+0x764]   ; opcode
0x516A03: 83 f9 10                             cmp ecx,0x10
0x516A1D: 0f 85 32 01 00 00                    jne 0x516B55
0x516A23: 0f bf 0c 07                          movsx ecx,word [edi+eax] ; blockType
0x516A27: 83 f9 1e                             cmp ecx,0x1e
0x516A31: 0f 87 98 00 00 00                    ja 0x516ACF
0x516A45: 8b 8c 00 5c af b0 00                 mov ecx,[eax+eax+0xB0AF5C] ; entry+0x14 (argdesc)
0x516A5D: 8b 88 60 af b0 00                    mov ecx,[eax+0xB0AF60]     ; entry+0x18 (impl)
0x516AF3: ff d1                                call ecx                   ; block handler
```

- `opcode == 0x10`（begin）は blockType 0..0x1E を `0xB0AF48 + id*0x28` のエントリに変換し、`+0x18` の impl を引数付きで call する。blockType 0..0x1E の表レコードは「ブロック型 ID」であり、SCDA の opcode 名ではない（同名数値の用途違いに注意）。
- `opcode != 0x10` は `0x516B55` で以下の 2 段 switch に入る:

```text
0x516B55: 80 bc 24 80 07 00 00 00              cmp byte [esp+0x780],0
0x516B5D: 0f 85 70 07 00 00                    jne 0x5172D3
0x516B63: 83 c1 f0                             add ecx,-0x10        ; opcode -= 0x10
0x516B66: 83 f9 0e                             cmp ecx,0x0e
0x516B69: 0f 87 c7 04 00 00                    ja 0x517036          ; 既定 (opcode >= 0x1F)
0x516B6F: 0f b6 89 20 73 51 00                 movzx ecx,byte [ecx+0x517320] ; class 表 (15 B)
0x516B76: ff 24 8d 00 73 51 00                 jmp dword [ecx*4+0x517300]     ; jump 表 (8 class)
```

実データ:
- class 表 `0x517320` (15 B): `00 00 07 07 07 01 02 03 04 05 07 07 00 00 06`
- jump 表 `0x517300` (8 dword): `0x5172D3, 0x516B7D, 0x516E9F, 0x516FCE, 0x516EBE, 0x517007, 0x517028, 0x517036`

| opcode | 名称 | class | ハンドラ VA | 実測出現数 | 挙動（実命令 / 部分確定） |
|---|---|---:|---|---:|---|
| 0x10 | Begin | 別経路 0x516A23 | ブロック型 impl | 4,344 | blockType を引数に型表 impl を call |
| 0x11 | End | 0 | 0x5172D3 | 4,344 | 即 return（al=1）。ブロック終端/スクリプト終端 |
| 0x12/0x13/0x14 | 未使用 | 7 | 0x517036 | 0 | 既定経路へ（vanilla 出現 0） |
| 0x15 | Set | 1 | 0x516B7D | 12,098 | 変数代入。タグ 'G'/'r'/'f'/'l'/'s' と式評価 0x4F3620 |
| 0x16 | If | 2 | 0x516E9F | 10,480 | 状態スタック push + 条件式評価 |
| 0x17 | Else | 3 | 0x516FCE | 953 | 状態スタックのフラグで分岐 |
| 0x18 | ElseIf | 4 | 0x516EBE | 1,986 | if と同系統（式評価 + 分岐） |
| 0x19 | EndIf | 5 | 0x517007 | 10,530 | 状態スタック pop |
| 0x1A/0x1B | 未使用 | 7 | 0x517036 | 0 | 既定経路へ（vanilla 出現 0） |
| 0x1C | RefPrefix | 0 | 0x5172D3（実処理は 0x516835） | 5,647 | 固定 4 B `[1C 00][slot u16]` の参照接頭辞 |
| 0x1D | Prologue | 0 | 0x5172D3 | 2,393 | 全スクリプト先頭の 4 B `1d 00 00 00`、no-op |
| 0x1E | Return | 6 | 0x517028 | 191 | 条件付き return、そうでなければ 0x517036 へ fall-through |

- 参照接頭辞 0x001C の実処理は関数 A `0x516835` 側で行う（`0x51684A mov eax,[edi+0x30]` で bytecode ptr、`0x516851 movsx ecx,word [ecx+eax]` で opcode 読み、`0x51685B cmp dword [ebp],0x1C`、一致時は `0x51686B` で slot を読み `0x51688C call 0x4FA9C0` で Script+0x40 の参照リストを index 解決し、続けて次 opcode を読む）。未解決時は `0xA4DB08` の文字列 `Unknown reference object for function '%s'.  Execution of script '%s' stopped.` を使う。

### 2.3 関数/コンソール帯の dispatch（0x517036 → 0x4FCA30 → impl）

```text
0x517036: 8b 84 24 64 07 00 00                 mov eax,[esp+0x764] ; opcode
0x51703D: 50                                   push eax
0x51703E: e8 ed 59 fe ff                       call 0x4FCA30       ; GetCommandByID
0x5170C9: 80 78 10 00                          cmp byte [eax+0x10],0 ; flagA
0x5171A8: e8 d3 3c fe ff                       call 0x4FAE80       ; 引数ゲート/evaluator
0x5171B7: 2d 00 10 00 00                       sub eax,0x1000      ; MessageBox 特例
0x5171BE: 83 e8 59                             sub eax,0x59        ; Message 特例 (0x1059)
0x517295: 80 78 25 00                          cmp byte [eax+0x25],0 ; f24 上位バイト
0x517299: 8b 48 18                             mov ecx,[eax+0x18]  ; impl
0x5172AD: ...                                  (ハンドラ引数 push)
0x5172C6: ff d1                                call ecx            ; impl 呼び出し
0x5172CB: 84 c0                                test al,al
0x5172CD: 0f 84 fc f7 ff ff                    je 0x516ACF
```

- `0x4FCA30`（GetCommandByID）は id `0x100..0x182` → `0xB0B420 + (id-0x100)*0x28`、id `0x1000..0x1170` → `0xB0C8C0 + (id-0x1000)*0x28` を返す（実バイト列 `8b 4c 24 04` / `8d 91 00 ff ff ff` / `81 fa 82 00 00 00` / `8d 04 c5 20 b4 b0 00`、`0x1000` 側は `8d 04 c5 c0 c8 b0 00`）。
- 可変長の MessageBox(0x1000) / Message(0x1059) は 0x5171B7 の分岐で個数・可変引数を特別処理し、それ以外は 0x4FAE80 で引数を評価して `entry+0x18` を直接 call する。
- 命令表の完全版は `tmp/re/v1013_script_opcodes.tsv`（146 行 = vanilla ESM 実出現 141 opcode + 未使用 5 制御スロット）。上位 30 命令は TSV の `top30=yes` 列で確定（一覧は §2.4、残りは TSV の name/impl/meaning 列を参照）。
- 141 種すべてが関数表の opid と一致し、未対応 opcode は 0 件（制御 10 種 + 表由来 131 種）。実出現の内訳は制御系 10 種 52,966 命令、関数/コンソール系 131 種 12,662 命令（合計 65,628）。

### 2.4 実測上位 30 opcode（コーパス件数順）

| opcode | 件数 | 名称 / 意味（ハンドラ） |
|---|---:|---|
| 0x0015 | 12098 | Set（0x516B7D） |
| 0x0019 | 10530 | EndIf（0x517007） |
| 0x0016 | 10480 | If（0x516E9F） |
| 0x001C | 5647 | RefPrefix 固定4B（0x516835 / switch 0x5172D3） |
| 0x0010 | 4344 | Begin（0x516A23 → ブロック型 impl） |
| 0x0011 | 4344 | End/STOP（0x5172D3） |
| 0x001D | 2393 | Prologue（0x5172D3） |
| 0x0018 | 1986 | ElseIf（0x516EBE） |
| 0x1039 | 1391 | SetStage（0x502CB0） |
| 0x0017 | 953 | Else（0x516FCE） |
| 0x100D | 888 | Activate（0x507650） |
| 0x1013 | 824 | PlayGroup（0x5107A0） |
| 0x101D | 580 | RemoveSpell（0x510B90） |
| 0x105E | 558 | EvaluatePackage（0x50AF90） |
| 0x1021 | 538 | Enable（0x50A150） |
| 0x1000 | 482 | MessageBox（0x513280 / dispatcher 0x500130） |
| 0x109E | 463 | MoveToMarker（0x512870） |
| 0x1022 | 410 | Disable（0x50A240） |
| 0x1002 | 385 | AddItem（0x507320） |
| 0x1052 | 374 | RemoveItem（0x513810） |
| 0x101E | 338 | Cast（0x501F50） |
| 0x100F | 307 | SetActorValue（0x5016D0） |
| 0x101C | 260 | AddSpell（0x514950） |
| 0x1033 | 240 | Say（0x5118D0） |
| 0x1059 | 230 | Message（0x513600 / dispatcher 0x500150） |
| 0x1097 | 212 | AddScriptPackage（0x5123A0） |
| 0x001E | 191 | Return（0x517028） |
| 0x1016 | 186 | StartCombat（0x514660） |
| 0x1089 | 179 | SetFactionRank（0x50AB80） |
| 0x1034 | 169 | SayTo（0x511AB0） |

## 3. オブジェクトへの紐づけと実行タイミング

### 3.1 ESM 側の紐づけ（確定(データ)）

- オブジェクト基底レコードの `SCRI` subrecord（4 B = SCPT FormID）が SCPT を指す。全走査での `SCRI -> 有効 SCPT FormID` 件数:
  `NPC_ 1089, ACTI 927, CREA 256, QUST 255, DOOR 180, WEAP 130, BOOK 112, MISC 96, ARMO 80, CONT 55, LIGH 42, LVLC 27, CLOT 26, INGR 15, KEYM 11, FURN 9, FLOR 5, APPA 3, SLGM 3, ALCH 3`（合計 3,324、不整合 0）。
- `NPC_` は全件が圧縮フラグ 0x40000 を持ち、展開後に 2,482 件中 1,089 件が SCRI を持つ。`REFR`/`ACHR` に SCRI は無く、スクリプトは基底フォーム（NPC_ / CREA / CONT 等）または QUST に紐づく。
- `QUST` 390 件: トップレベル `SCRI` が 255 件（SCPT へ）、加えて `QSDT` 2,978 件・`SCHR` 2,978 件・`SCDA` 1,701 件・`SCTX` 1,881 件の埋め込みステージ/フラグメント用スクリプトを持つ。
- `CONT` 873 件中 55 件が SCRI、`CREA` 914 件中 256 件が SCRI、`NPC_` 2,482 件中 1,089 件が SCRI。

### 3.2 EXE 側: Script フォームと extra type 0x12 / ScriptEventList

- SCPT は Script クラス（vtable `0xA49DA4`、ctor `0x4FBAA0`、`0x4FBAD1: c7 06 a4 9d a4 00`、`0x4FBB0C: c6 46 04 0d` = formType 0x0D）。ctor は `+0x18..+0x4C` を初期化する。
- ローダ `0x531290` はスタック Script を ctor 後、global Script `0xB36530` へコピーし（`0x5312E8 call 0x4FC7A0`）、SCHR を `0xB36548`（= `0xB36530+0x18`）へ読む（`0x53137B: push 0; push 0xB36548; mov ecx,ebx; call 0x450C20`）、SCRO を `0xB36570`（+0x40 の参照リスト）へ追加（`0x5313CF call 0x67B1E0`）、SCDA を `0x4F9DF0` で bytecode バッファへコピーする（`0x531402 call 0x4F9DF0`）。`FUN_004FC0D0`（Script vtable slot7 の subrecord 読込）も EDID / SCHR / SCDA / SCVR / SLSD / SCRO / SCRV を Script の `+0x18/+0x30/+0x40/+0x48` 等へ格納する。
- 参照オブジェクト `obj` の `BaseExtraList`（`obj+0x44`）の extra type `0x12` ノードが実行時状態を保持する:
  - `0x41E210(extraList, 0x12)` が presence bitmap / リンクリストからノードを返す。
  - `0x41E900`: `push 0x12; call 0x41E210; mov eax,[eax+0xc]` → **node+0xC = 付属 Script***。
  - `0x41E920`: `push 0x12; call 0x41E210; mov eax,[eax+0x10]` → **node+0x10 = ScriptEventList***。
- `ScriptEventList` は `0x4FBDC0(script)` が `malloc(0x14)` で生成し、`[0]=script`、`[0xC]=0x4FA910(script)`（Script+0x48 の変数記述子のコピー）を設定する。`0x4FBDC0` の caller は 23 箇所（`0x428C25` 等）。

### 3.3 イベント蓄積と実行入口・周期

- イベント発火は `0x4FBF90(obj, form, bit)` → `0x41E920(obj)` で ScriptEventList を取り → `0x4FB580(eventList, form, bit)` で `eventList+0x08` の `(form, bitmask)` ノードに bit を OR する（`0x4FBF9E call 0x41E920`、`0x4FBFA9 call 0x41E920`、`0x4FBFBA call 0x4FB580`；`0x4FB5BA: 09 72 04 or [edx+4],esi`）。`0x4FBF90` の caller は 77 箇所。
- ブロック handler は `0x4FB5F0(eventList, form, bit)` で自分の bit を test する（`0x4FB600..0x4FB621`、`0x4FB621: 85 42 04 test [edx+4],eax`）。caller は 22 箇所の block impl（0x503D6D ほか）。begin の block impl 呼び出しは §2.2 の `0x516AF3 call ecx`。
- 実行入口:
  - `0x4F9EC0(obj)` は `0x41E920(obj)` で ScriptEventList を取得し、`[eventList+8] == 0` のとき `0x516970`（VM singleton `0xB36208`）→ `0x517950`（0xA4 B フレーム）で起動する（caller 5 箇所: `0x4422D9, 0x4CFE04, 0x4D5C7A, 0x4DC1DA, 0x67534C`）。
  - `0x4FBE00` は event/quest 実行の共通入口で、`0x4FBE68 call 0x516970` → `0x4FBE6F call 0x517810` を呼ぶ（caller 20 箇所）。実行前後の遅延制御は `[script+0x28]`（quest フラグ）と `+0x38`/`+0x3C` の float で、`fQuestScriptDelayTime` の実値 `0xB09E28`（既定 5.0f）を `0x4FBE7E` / `0x4FBEAA` / `0x4FBEC8` / `0x4FBEDD` で参照し、`0x4FBE91` で変数名 `0xA49E80` (`fQuestDelayTime`) を `0x4FAA90` で検索して上書き値を得る。
  - `0x4FBB60(script, delta)` は `script+0x40` の参照リストを解決しつつ（`0x4FBCB2 fld [0xB09E28]`、`0x4FBD3D fld [0xB09E28]`）quest スクリプトの次回時刻を設定する。caller は `0x4FBDB0`（thunk `push ecx; call 0x4FBB60`）、`0x52B0F8`、`0x53142C` の 3 箇所。
- 結論として: オブジェクトスクリプトは **イベント駆動**（emit 側 77 箇所で bit を蓄積し、block handler が bit を test、イベント実行入口 20 箇所/オブジェクト起動 5 箇所から VM 起動）。クエストスクリプトは **周期実行**（既定 5.0 秒 = `fQuestScriptDelayTime`、`fQuestDelayTime` 変数で上書き可能）で、無条件の毎フレーム命令実行ではない。GameMode(0x5022D0) / MenuMode(0x502270) の block は状態述語系で、VM のフレーム実行タイミング自体は上記のイベント/周期入口に従う（外側の毎フレーム呼び出し回数は未列挙、部分確定）。OnActivate は event list ではなく extra type 0x13 のラッチを使う（既存 `tmp/re/v138_b16_alarm_residuals.md` の所見。本セッション未再検証）。

## 4. 変数とスタック・ローカル/グローバル格納

- 変数記述子: ESM の `SCVR`（名前）と `SLSD`（24 B）が Script の変数リストを作る。ローダ `0x4FC0D0` は SLSD ごとに 0x20 B ノードを割り当て、`0x517A50` が先頭 0x18 B をコピーし、Script+0x48 のリンクリストに繋ぐ（`0x4FC0D0` の `SLSD 0x44534C53` 分岐）。`0x4FA840(script, varIndex)` は Script+0x48 を走査してノードを返し、無ければ `Trying to access local variable %d in script '%s' -- variable not found.` を出す（デバッグ用の名前/値表示経路: `0x516DBF` / `0x516DFD` から call）。
- ローカル実体（インスタンスごと）: `ScriptEventList+0x0C` のリスト。生成は `0x4FBDC0` → `0x4FA910(script)` が Script+0x48 の各ノードを 0x18 B レコードへ複製する（`0x4FA959..0x4FA969`: +0 u32 index、+8 double 値、+0x10 byte 型フラグ）。読み出しは `0x4FA110(eventList, varID, script)`（`*(double*)(node+8)` を返し、キャッシュ `0xB361BC`/`0xB09E20`/`0xB361C0` を持つ）、書き込みは `0x4FB630(eventList, varID, double)`（`eventList+0x0C` を走査し `node+8` に double を書く。`0x516DAD` / `0x516DE2` から call）。VM の Set 経路では `0x516B7D` がタグ byte を読み、ローカル系 `'f'(0x66)`/`'l'(0x6C)`/`'s'(0x73)` は `0x516D80` で判定し、u16 変数 index を `0x516D95` 等で取り出して `0x4FB630` に渡す。
- グローバル: GLOB フォーム（formType byte `+4 == 4`）の **`+0x24` に float 値**。`0x4F7330` が `GetGlobalValue`（impl `0x503930`）の値を `[form+0x24]` から読む（decompiled `*(float *)(param_2 + 0x24)`）。VM Set の 'G'(0x47) 経路は `0x516D31..0x516D4C` で参照 slot の GLOB フォームを取得し `0x516D4C: fst dword [eax+0x24]` で書き戻す。式評価器 `0x4FAB20` は先頭 byte で `'G'`（`*(float*)(form+0x24)`）、`'Z'`（`*(u32*)(form+0xC)`）、`'r'`（Script+0x40 の参照変数解決）、`'X'`（`0x4FCA30` で関数表参照）を分岐する。参照変数 index は ESM の `SCRV`、参照フォームは `SCRO`（Script+0x40 のリスト）が対応する。
- スタック / フレーム: VM フレームは `0x517950` / `0x517810` が 0xA4 B を確保する。`0x5169C2` の `esi` がフレームで、`[esi]` が bytecode PC オフセット、`[esi+0x20]` が if ブロック深度、`[esi+0x24 + i*4]` が if/else 状態フラグ（`0x516E9F` で深度++ / flag=1、`0x517007` で pop）。`0x51729E: c6 86 a1 00 00 00 01` は entry+0x25 が非 0 のとき frame+0xA1 を立てる。式評価は `0x4F32E0` で初期化した評価器コンテキストを `0x4F3620` に渡し（`0x516CBB` / `0x516F16` / `0x516F51`）、結果を x87 ST0 → `0x516CC8: dd 54 24 34 fst qword [esp+0x34]` で受け取る。この EXE の文実行器に app の独自 VM のような汎用 RPN オペランドスタックは無く、式の再帰評価は `0x4F3620` → `0x4FAB20` 側で行う（部分確定）。引数評価ゲートは `0x4FAE80`（u16 個数/引数ストリームを読む）。

## 5. 会話（DIAL/INFO）と AI（PACK）への接続点（詳細は次段）

- ESM 実測（全会走査）:
  - `DIAL` 3,817 件: `QSTI` 4,372、`DATA` 3,817、`EDID` 3,814、`FULL` 3,813。`SCDA`/`SCHR` は持たない。
  - `INFO` 19,278 件: `QSTI` 19,278、`CTDA` 48,531、`TRDT`/`NAM1`/`NAM2` 各 23,877、`DATA` 19,278、`SCHR` 19,231、`SCDA` 5,552、`SCTX` 5,718、`SCRO` 8,405、`TCLT` 9,698、`TCLF` 4,141。**INFO 5,552 件に結果スクリプトの SCDA が埋め込み**（SCHR/SCDA/SCTX 形式は SCPT と同じ）。
  - `PACK` 7,209 件: `PKDT` 7,209、`PSDT` 7,209、`EDID` 7,202、`PLDT` 6,576、`CTDA` 6,172、`PTDT` 1,776（PKDT 型 0..11 と入口 0x569020 は既知前提で再導出しない）。
- EXE 接続点:
  - 埋め込みスクリプト読込 `0x52B1F0` は `0x52B21F: 3d 53 43 48 52 cmp eax,0x52484353`（SCHR）と `0x52B230: 3d 53 43 44 41 cmp eax,0x41444353`（SCDA）で QUST/INFO 系の埋め込み SCHR/SCDA/SCTX を読む。呼び出し元は `0x52A570` 系（`0x52A5A7 cmp al,0x3B` = QUST）で 2 箇所（既存 `tmp/re/v141_b19_quest_residuals.md`）。INFO 側の呼び出し合流は次段で確定する（部分確定）。
  - スクリプト命令から会話へ: `Say` 0x1033 impl `0x5118D0`、`SayTo` 0x1034 impl `0x511AB0`、`StartConversation` 0x1056 impl `0x50AE10`、`AddTopic` 0x1058 impl `0x503B60`、`ModDisposition` 0x1053 impl `0x503A50`、`GetDisposition` 0x104C impl `0x503990`、`GetTalkedToPC` 0x1032 impl `0x502B00`（すべて関数表の実測）。
  - スクリプト命令から AI PACK へ: `EvaluatePackage` 0x105E impl `0x50AF90`、`AddScriptPackage` 0x1097 impl `0x5123A0`、`RemoveScriptPackage` 0x1098 impl `0x50B6A0`、`PickIdle` 0x1064 impl `0x511FA0`、`SetAlert` 0x105A impl `0x503BC0`、`StartCombat` 0x1016 impl `0x514660`、`StopCombat` 0x1017 impl `0x501D30`。
  - PACK イベントブロック: `OnPackageStart` block id 0x0F impl `0x5043E0`、`OnPackageDone` block id 0x10 impl `0x504460`、`OnPackageChange` block id 0x14 impl `0x5044E0`。これらは §3.3 の `0x4FB5F0` で event bit（`0x200` / `0x400` / `0x800`、s57 §5.1）を test する。PACK 本体の条件/優先度評価（PKDT/PLDT/CTDA）の詳細は次段。

## 6. 結論（3 行）

1. SCPT は 20 B SCHR + 平文 SCDA（`[u16 op][u16 len]`、0x001C のみ固定 4 B 参照接頭辞）で、vanilla 2,393 本が全件完走（65,628 命令、141 種、合計 807,893 B）。関数表は `0xB0AF48` / stride `0x28` の 532 有効行 + sentinel `0xB10268`。
2. ディスパッチは `0x5169C2` が opcode 0x10 をブロック型表 impl へ、`0x10..0x1E` を switch `0x516B76`（class `0x517320` / jump `0x517300`）へ、その他を `0x517036 → 0x4FCA30 → entry+0x18 impl`（引数ゲート `0x4FAE80`、MessageBox/Message は 0x500130/0x500150 特例）へ振る。`0x001C` は `0x516835` が固定 4 B として slot を `0x4FA9C0` で解決する。
3. 紐づけは ESM `SCRI → SCPT`（合計 3,324、NPC 1,089 / ACTI 927 / CREA 256 / QUST 255 / CONT 55 等）と実行時 BaseExtraList extra type 0x12（+0xC Script、+0x10 ScriptEventList）。イベントは `(form, bitmask)` リストに OR 蓄積され `0x4FBE00` / `0x4F9EC0` で実行、クエストは `fQuestScriptDelayTime`（5.0 秒）周期。ローカルは ScriptEventList+0x0C の double、グローバルは GLOB+0x24 の float。

## 7. 残留不明点

- SCHR `+0x0C` の厳密な意味（SCVR/SLSD 件数と 538 件不一致、SLSD 最大 index とも 143 件不一致）。`variableCount` / `lastVarIndex` の別名候補だが未確定。
- 式バイトコードの全タグ・文法（`0x4F3620` / `0x4FAB20` の `'G'/'Z'/'r'/'X'` と Set 側 `'f'/'l'/'s'` は確認、その他のタグ・演算子列は未列挙）。
- `0x4F9EC0` の `[eventList+8] == 0` 条件の意味（未実行マーカーか待機キューか）と、`0x4FBE00` caller 20 箇所のフレーム周期内の呼び出し順序。GameMode/MenuMode の毎フレーム実行有無。
- OnActivate の extra type 0x13 ラッチは既存 v138 の所見の引用のみ（本セッションで再検証せず）。
- INFO 結果スクリプトの実行入口（`0x52B1F0` の INFO 側 caller と実行タイミング）は次段。
- 停止条件への該当: なし（ディスパッチは 1 段の switch + 直接 impl call、命令表 141 種 < 300、SCDA は暗号化なし、1 命令 30 分超なし）。

## 8. 自己検証

- `md5sum /mnt/d/re/Oblivion.exe` → `cdd2f0c5eff198d4f26b7b5b54ce4930`。
- ESM 再走査: records 1,167,017 / SCPT 2,393 / complete 2,393 / SCDA bytes 807,893 / insns 65,628 / distinct 141 / decode fail 0 / `0x1C` 5,647（slot 1..37）/ SCHR 20 B × 2,393 / `d2==SCDA_len` 2,393 / `d1==SCRO+SCRV` 2,393。
- TSV 検算: 146 データ行（control 15 + console/function 131 のうち実出現 141 を含む）、TSV の実出現集合 = ESM の 141 opcode 集合（一致）、上位 30 行の `top30=yes`。リンク合計 3,324 = 各 type 件数の和。
- 実命令の裏取り: `0x5169C2` / `0x516A03` / `0x516B55` / `0x516B63` / `0x516B76` / `0x517036` / `0x51703E` / `0x4FCA30` / `0x516835` / `0x4FBF90` / `0x4FB580` / `0x4FB5F0` / `0x4FBE00` / `0x4FBB60` / `0x4FBDC0` / `0x4FA910` / `0x4FA110` / `0x4FB630` / `0x4F7330` / `0x41E900` / `0x41E920` / `0x531290` / `0x52B1F0` を objdump と PE バイト列で確認。
- 出力検査: `python3 scripts/precheck.py tmp/re/v1013_script_vm.md` が exit 0 であること（本ファイル作成後に実行）。front-matter は先頭 `id: v1013` で開始し `---` 行を付けない。

## 9. Android 移植への示唆（実装はしない）

現行 `app/src/main/cpp/script/` は独自の合成 opcode 空間（`script_opcodes.h` の 0x0000..0x0097）と `native_scda_*` を持ち、SCDA の実 opcode 0x10..0x1E / 0x1000..0x1170 とは ID 空間が分離している。本ファイルの `v1013_script_opcodes.tsv`（opcode→関数表 impl/dispatcher→意味）を、`native_scda_decoder` の opcode 表と `FunctionID` 名対応の正典として使うのが自然。実行モデルは「文実行器 0x5169C2 の block 状態スタック + 0x517036 経由の impl 呼び出し + ScriptEventList のイベント bit/ローカル変数」であり、RPN 合成 VM に押し込まずに別レイヤとして分けるのが忠実。会話 (DIAL/INFO) と AI (PACK) はまず `INFO` 埋め込み SCDA の `0x52B1F0` 読込経路と PACK イベント bit 0x200/0x400/0x800 の接続から実装境界を切る。 
