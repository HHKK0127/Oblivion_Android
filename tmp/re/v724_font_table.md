id: v724
title: v724 レーンC — 0x576A30 フォント表
claim: v724 レーンC — 0x576A30 フォント表
status: confirmed
kind: 確定
targets: 0x850, 0x9828c0, 0x576A30, 0xFD3, 0x128, 0xb12db4, 0x57D2D0, 0xB24, 0xB30, 0x588bd0, 0x3928, 0xb3a6bc
evidence: 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x576A30, status: hypothesis, text: "# v724 レーンC — 0x576A30 フォント表"}
  - {target: 00575B40, status: hypothesis, text: "禁止範囲 `FUN_00575B40` / `FUN_00592390` / `0x576670` の本体は解析していない。下記で引用する `0x575FC0`–`0x575FD7`、`0x57617F`–`0x576182`、`0x5761A1`、`0x59246D`–`0x59247F` は"}
  - {target: 0x576A30, status: hypothesis, text: "### D-1 0x576A30 の実体（引数・戻り値・遅延 singleton）"}
  - {target: 0x576A30, status: hypothesis, text: "関数範囲は `0x576A30`–`0x576AA6`（`0x576AA7` から `cc` 埋め）。"}
  - {target: 0xffffffff, status: hypothesis, text: "576a30: 6a ff                 push   0xffffffff"}
  - {target: 0x9c74db, status: hypothesis, text: "576a32: 68 db 74 9c 00        push   0x9c74db"}
  - {target: 0x0, status: hypothesis, text: "576a37: 64 a1 00 00 00 00     mov    eax,fs:0x0"}
  - {target: 0xb30aac, status: hypothesis, text: "576a3f: a1 ac 0a b3 00        mov    eax,ds:0xb30aac"}
  - {target: 0x8, status: hypothesis, text: "576a47: 8d 44 24 08           lea    eax,[esp+0x8]"}
  - {target: 0x0, status: hypothesis, text: "576a4b: 64 a3 00 00 00 00     mov    fs:0x0,eax"}
  - {target: 0xb3a6bc, status: hypothesis, text: "576a51: a1 bc a6 b3 00        mov    eax,ds:0xb3a6bc"}
  - {target: 0x576a97, status: hypothesis, text: "576a58: 75 3d                 jne    0x576a97"}
  - {target: 0x18, status: hypothesis, text: "576a5a: 6a 18                 push   0x18"}
  - {target: 0x401f00, status: hypothesis, text: "576a5c: e8 9f b4 e8 ff        call   0x401f00"}
  - {target: 0x4, status: hypothesis, text: "576a61: 83 c4 04              add    esp,0x4"}
  - {target: 0x4, status: hypothesis, text: "576a64: 89 44 24 04           mov    DWORD PTR [esp+0x4],eax"}
  - {target: 0x10, status: hypothesis, text: "576a6a: c7 44 24 10 00 00 00  mov    DWORD PTR [esp+0x10],0x0"}
  - {target: 0x576a90, status: hypothesis, text: "576a72: 74 1c                 je     0x576a90"}
  - {target: 0x576420, status: hypothesis, text: "576a76: e8 a5 f9 ff ff        call   0x576420"}
  - {target: 0xb3a6bc, status: hypothesis, text: "576a7b: a3 bc a6 b3 00        mov    ds:0xb3a6bc,eax"}
  - {target: 0x8, status: hypothesis, text: "576a80: 8b 4c 24 08           mov    ecx,DWORD PTR [esp+0x8]"}
  - {target: 0x0, status: hypothesis, text: "576a84: 64 89 0d 00 00 00 00  mov    DWORD PTR fs:0x0,ecx"}
  - {target: 0x10, status: hypothesis, text: "576a8c: 83 c4 10              add    esp,0x10"}
  - {target: 0xb3a6bc, status: hypothesis, text: "576a92: a3 bc a6 b3 00        mov    ds:0xb3a6bc,eax"}
  - {target: 0x8, status: hypothesis, text: "576a97: 8b 4c 24 08           mov    ecx,DWORD PTR [esp+0x8]"}
  - {target: 0x576A5A, status: hypothesis, text: "- 指示の形はそのまま存在する: `0x576A5A push 0x18` → `0x576A5C call 0x401f00`（確保）→ `0x576A76 call 0x576420`（`ecx`=確保先、constructor）→ `0x576A7B mov ds:0xb3a6bc,eax`（singleton 保存）。既に非 0 なら `0x576A58 jne 0x576A97` で確保を飛ばす = 遅延 singleton。"}
  - {target: 0x576A3E, status: hypothesis, text: "- 引数: エントリで `ecx` を保存も参照もしない（`mov esi,ecx` 等が無い）。`0x576A3E push ecx` は SEH フレームのローカル 1 dword 枠で、`0x576A64 mov [esp+0x4],eax` の退避先。出口は 2 つとも `83 c4 10` + `c3`（`ret 0`）。"}
  - {target: 0x576A7B, status: hypothesis, text: "- 新規確保成功: `0x576A7B` で `eax` = `0x576420` の戻り値（constructor は `0x57655A mov eax,esi`）。"}
  - {target: 0x576A90, status: hypothesis, text: "- 確保失敗: `0x576A90 xor eax,eax` → `0x576A92` で `ds:0xb3a6bc=0` → 戻り値 NULL。"}
  - {target: 0x576A51, status: hypothesis, text: "- 既存: `0x576A51 mov eax,ds:0xb3a6bc` の値。"}
  - {target: 0x18, status: hypothesis, text: "- よって型は `FontTable* __cdecl(void)`（引数 0、戻り値は 0x18 バイト構造体へのポインタ）。構造体を値返しする形（隠し第 1 引数 / `rep movs`）ではない。"}
  - {target: 0x576420, status: hypothesis, text: "`0x576420`（constructor、`__thiscall`、`ret 0`）が 0x18 バイト構造体を埋める:"}
  - {target: 0x3c, status: hypothesis, text: "576445: 6a 3c                 push   0x3c"}
  - {target: 0x401f00, status: hypothesis, text: "576447: e8 b4 ba e8 ff        call   0x401f00"}
  - {target: 0x5757a0, status: hypothesis, text: "57646c: e8 2f f3 ff ff        call   0x5757a0      ; 1本目: push 1, ds:0xb12e1c, push 1"}
  - {target: 0x5757a0, status: hypothesis, text: "5764a5: e8 f6 f2 ff ff        call   0x5757a0      ; 2本目: push 1, ds:0xb12e24, push 2"}
  - {target: 0x4, status: hypothesis, text: "5764b4: 89 46 04              mov    DWORD PTR [esi+0x4],eax"}
  - {target: 0x5757a0, status: hypothesis, text: "5764dc: e8 bf f2 ff ff        call   0x5757a0      ; 3本目: push 1, ds:0xb12e2c, push 3"}
  - {target: 0x8, status: hypothesis, text: "5764eb: 89 46 08              mov    DWORD PTR [esi+0x8],eax"}
  - {target: 0x5757a0, status: hypothesis, text: "576513: e8 88 f2 ff ff        call   0x5757a0      ; 4本目: push 1, ds:0xb12e34, push 4"}
  - {target: 0xc, status: hypothesis, text: "576522: 89 46 0c              mov    DWORD PTR [esi+0xc],eax"}
  - {target: 0x5757a0, status: hypothesis, text: "57654a: e8 51 f2 ff ff        call   0x5757a0      ; 5本目: push 1, ds:0xb12e3c, push 5"}
  - {target: 0x10, status: hypothesis, text: "576553: 89 46 10              mov    DWORD PTR [esi+0x10],eax"}
  - {target: 0x14, status: hypothesis, text: "576556: c6 46 14 00           mov    BYTE PTR [esi+0x14],0x0"}
  - {target: 0x18, status: hypothesis, text: "構造体 0x18 B の内訳: `+0x00..+0x10` = フォントオブジェクト 5 本のポインタ、`+0x14` = byte フラグ（0 初期化）。残り 3 B はパディング。"}
  - {target: 0xb3a6bc, status: hypothesis, text: "`ds:0xb3a6bc` は `.data` の未初期化域（RVA `0x73A6BC` > `.data` 生データ終端 `0x732C00`、セクションヘッダ実測）＝実行時初期値 0。"}
  - {target: 0xffffffff, status: hypothesis, text: "407c55: 83 c6 ff              add    esi,0xffffffff      ; esi = ds:0xb12db4"}
  - {target: 0x576a30, status: hypothesis, text: "407c58: e8 d3 ed 16 00        call   0x576a30"}
  - {target: 0x571ac5, status: hypothesis, text: "571abd: 75 06                 jne    0x571ac5"}
  - {target: 0xb12db4, status: hypothesis, text: "571abf: 8b 3d b4 2d b1 00     mov    edi,DWORD PTR ds:0xb12db4"}
  - {target: 0x576a30, status: hypothesis, text: "571ac5: e8 66 4f 00 00        call   0x576a30"}
  - {target: 0x4, status: hypothesis, text: "571acc: 8b 44 b8 fc           mov    eax,DWORD PTR [eax+edi*4-0x4]"}
  - {target: 0xb12db4, status: hypothesis, text: "57243f: a1 b4 2d b1 00        mov    eax,ds:0xb12db4"}
  - {target: 0x576a30, status: hypothesis, text: "57247e: e8 ad 45 00 00        call   0x576a30"}
  - {target: 0x54, status: hypothesis, text: "572483: 8b 4c 24 54           mov    ecx,DWORD PTR [esp+0x54]"}
  - {target: 0x4, status: hypothesis, text: "572487: 8b 44 88 fc           mov    eax,DWORD PTR [eax+ecx*4-0x4]"}
  - {target: 0xb12db4, status: hypothesis, text: "5828a7: 8b 0d b4 2d b1 00     mov    ecx,DWORD PTR ds:0xb12db4"}
  - {target: 0xffffffff, status: hypothesis, text: "5828ad: 83 c1 ff              add    ecx,0xffffffff"}
  - {target: 0x18, status: hypothesis, text: "592469: fld    DWORD PTR [esp+0x18]"}
  - {target: 0xa2f928, status: hypothesis, text: "59246d: dc 25 28 f9 a2 00     fsub   QWORD PTR ds:0xa2f928   ; 1.0 を引く"}
  - {target: 0x9828c0, status: hypothesis, text: "592473: e8 48 04 3f 00        call   0x9828c0               ; f2i"}
  - {target: 0x576a30, status: hypothesis, text: "59247a: e8 b1 45 fe ff        call   0x576a30"}
  - {target: 0x14, status: hypothesis, text: "57de2d: 8b 0c 90              mov    ecx,DWORD PTR [eax+edx*4]  ; edx = [esi+0x14]（別経路・0..2 にクランプ済み）"}
  - {target: 0xa2f928, status: hypothesis, text: "- `ds:0xa2f928` の生バイト = `00 00 00 00 00 00 f0 3f` = double `1.0`（データ側で確認）。よって `0x59246D` の `fsub` が `font - 1`。"}
  - {target: 0x571ACC, status: hypothesis, text: "- 例外: `0x571ACC` と `0x572487` は `disp8 = -0x4` を併用（`[base+idx*4-4]`）。`0x407C5D` / `0x5828C4` / `0x59247F` / `0x57DE2D` は `[base+idx*4]`（添字側で先に -1）。"}
  - {target: 0x576B62, status: hypothesis, text: "- `0x576B62 mov eax,DWORD PTR [eax+esi*4]` だけは `esi` が 0..4（構築ループ、`0x576B94 cmp esi,0x5; jl`）なので -1 しない。"}
  - {target: 0x3C, status: hypothesis, text: "| フォントオブジェクト | `0x3C`(60) B | `0x576445 push 0x3c` → `0x401F00`（5 回） |"}
  - {target: 0x3928, status: hypothesis, text: "| FontData（グリフ表） | `0x3928`(14632) B | `0x574518 push 0x3928` → `0x401F00`（`0x574567 mov [esi+0x38],eax`） |"}
  - {target: 0x38, status: hypothesis, text: "グリフエントリの係数は `lea/shl` 実バイトで `0x38`:"}
  - {target: 0x0, status: hypothesis, text: "575fb3: 8d 04 cd 00 00 00 00  lea    eax,[ecx*8+0x0]"}
  - {target: 0x128, status: hypothesis, text: "575fcd: 8d 84 10 28 01 00 00  lea    eax,[eax+edx*1+0x128]"}
  - {target: 0x0, status: hypothesis, text: "574b66: 8d 14 c5 00 00 00 00  lea    edx,[eax*8+0x0]"}
  - {target: 0x128, status: hypothesis, text: "574b72: 8d ac d0 28 01 00 00  lea    ebp,[eax+edx*8+0x128]"}
  - {target: 0x38, status: hypothesis, text: "`char*8 - char` = `7*char`、そのあと `*8` → `char*0x38`。ベースは `[font+0x38]`。エントリ先頭 = `font+0x38` の指す先 `+0x128 + char*0x38`。"}
  - {target: 0x30, status: hypothesis, text: "### D-3 フィールド表（B-2 の「送り幅 = グリフ表 +0x30/+0x24」と接続）"}
  - {target: 0x3C, status: hypothesis, text: "#### (1) 表スロットの指す先 = フォントオブジェクト（0x3C B）"}
  - {target: 0x5757A0, status: hypothesis, text: "`0x5757A0`（constructor、`ret 0xc`、3 引数 = index, name, loadFlag）が埋める。"}
  - {target: 0x00, status: hypothesis, text: "| `+0x00` | WORD | 状態/参照カウント。`0x57451D` で 0 判定して未ロードなら読込、`0x574A11 add WORD PTR [esi],1`。**行高ではない** |"}
  - {target: 0x04, status: hypothesis, text: "| `+0x04` | `char*` | フォント名（`0x575819` で確保し `0x575828` でコピー、`0x573ECF` で free） |"}
  - {target: 0x08, status: hypothesis, text: "| `+0x08` | int | フォント番号 1..5（builder が `push 1`〜`push 5`、`0x57583B` で格納） |"}
  - {target: 0x0C, status: hypothesis, text: "| `+0x0C` | 4B×8 配列 | `0x5757D7 0x984BCF(dest,4,8,0x7C88A0,0x7016A0)` で 8 要素構築、各要素は `0x7C88A0 mov [ecx],0`。破棄 `0x573EEC 0x98124F`。テクスチャページ保持域と推定 |"}
  - {target: 0x2C, status: hypothesis, text: "| `+0x2C` | float | 全グリフの x 最小（`0x574735 fstp [esi+0x2c]`） |"}
  - {target: 0x30, status: hypothesis, text: "| `+0x30` | float | 全グリフの x 最大（`0x574778 fstp [esi+0x30]`） |"}
  - {target: 0x34, status: hypothesis, text: "| `+0x34` | float | 用途 [未確定]（本ローダは書かない） |"}
  - {target: 0x38, status: hypothesis, text: "| `+0x38` | `FontData*` | グリフ表ベース。非 NULL 判定 `0x5758A8 cmp DWORD PTR [edi+0x38],0`、取得 `0x575FC0 mov edx,[ecx+0x38]` |"}
  - {target: 0x5748D1, status: hypothesis, text: "フォントハンドル相当: OS の `HFONT` は持たない。`.tex` を読んでテクスチャ化する（`0x5748D1 push 0xA689DC` = `Data\\Fonts`、`0x5748DA push 0xA689D0` = 書式 `%s\\%s.tex`）。ページ数上限 8（後述）。実ハンドルの格納先は [未確定]。"}
  - {target: 0x38, status: hypothesis, text: "#### (2) `[font+0x38]` の指す先 = FontData（0x3928 B）"}
  - {target: 0x00, status: hypothesis, text: "| `+0x00` | float | 行高（縦メトリクス）。`0x5745AA fld DWORD PTR [edx]`（edx=`[esi+0x38]`）で y 範囲計算、`0x576182 fadd DWORD PTR [ebp+0x0]`（ebp=`[ecx+0x38]`）で行送り |"}
  - {target: 0x04, status: hypothesis, text: "| `+0x04` | int | テクスチャページ数。`0x574895 mov eax,[ecx+4]; cmp eax,8`、超過時 `Too many font textures for %s.` |"}
  - {target: 0x08, status: hypothesis, text: "| `+0x08`–`+0x127` | 8×`0x24` | ページレコード。ファイル名は各レコード `+0x04`（= `+0x0C + i*0x24`、`0x5748CC lea edx,[ebx+ecx*1+0xc]`、`0x5749FD add ebx,0x24`） |"}
  - {target: 0x128, status: hypothesis, text: "| `+0x128`– | 256×`0x38` | グリフエントリ配列（char 0..255、`0x575A65 cmp ecx,0x100; jle` で 256 超は 0 に丸め） |"}
  - {target: 0x850, status: hypothesis, text: "| `+0x850` | float | **行高／縦カーソル初期値**。`= entry(0x20=space)+0x28`（`0x128 + 0x20*0x38 + 0x28 = 0x850`、python 検算）。書き込み `0x5747AA fst DWORD PTR [edx+0x850]`。読み出しは下表 |"}
  - {target: 0x128, status: hypothesis, text: "サイズ検算: `0x128 + 256*0x38 = 0x3928`、`0x08 + 8*0x24 = 0x128`（python で検算、両式一致）。"}
  - {target: 0x850, status: hypothesis, text: "`[FontData+0x850]` の消費者（縦方向）:"}
  - {target: 0x850, status: hypothesis, text: "574aa8: d9 80 50 08 00 00     fld    DWORD PTR [eax+0x850]   ; eax=[ebp+0x38]"}
  - {target: 0x9828c0, status: hypothesis, text: "574aba: e8 01 de 40 00        call   0x9828c0                ; f2i"}
  - {target: 0x14, status: hypothesis, text: "574abf: 89 44 24 14           mov    DWORD PTR [esp+0x14],eax ; 改行1回ぶんの歩進"}
  - {target: 0x850, status: hypothesis, text: "5758ff: d9 80 50 08 00 00     fld    DWORD PTR [eax+0x850]   ; 0x5758FC mov eax,[edi+0x38]"}
  - {target: 0x00, status: hypothesis, text: "575905: d8 20                 fsub   DWORD PTR [eax]         ; -[FontData+0x00]"}
  - {target: 0x850, status: hypothesis, text: "575ba9: d9 80 50 08 00 00     fld    DWORD PTR [eax+0x850]   ; 0x575BA6 mov eax,[ecx+0x38]（禁止関数内・参照のみ）"}
  - {target: 0x9828c0, status: hypothesis, text: "575bbf: e8 fc cc 40 00        call   0x9828c0                ; f2i"}
  - {target: 0x850, status: hypothesis, text: "576325: d9 83 50 08 00 00     fld    DWORD PTR [ebx+0x850]   ; 空行枝: 0x57631B が ' ' + NUL を書く"}
  - {target: 0x9828c0, status: hypothesis, text: "576334: e8 87 c5 40 00        call   0x9828c0                ; f2i → 行高"}
  - {target: 0x84c, status: hypothesis, text: "576339: d9 83 4c 08 00 00     fld    DWORD PTR [ebx+0x84c]   ; 同枝のスペース送り幅 = entry(0x20)+0x24"}
  - {target: 0x9828c0, status: hypothesis, text: "576343: e8 78 c5 40 00        call   0x9828c0                ; f2i → スペース幅"}
  - {target: 0x850, status: hypothesis, text: "- 縦の使い方は 2 段: `f2i(FontData+0x850)` が行高／縦カーソル初期値、改行時は `0x574BAA fild [esp+0x14]` → `0x574BC4 fadd [FontData+0x00]` → `0x9828C0` で次の y を作る（`0x574BC1` の `mov eax,[edx+0x38]` がベース）。"}
  - {target: 0x850, status: hypothesis, text: "- `0x850` は `entry(0x20)+0x28` と同アドレスなので、**縦メトリクスは「スペースグリフの `+0x28`」と「ヘッダ `+0x850`」の二重表現**。ローダ `0x5747AA` が後者を書く。"}
  - {target: 0x30, status: hypothesis, text: "- B-2（横）との対応: 横 = `f2i((entry+0x30) + (entry+0x24))`（`0x574B79`–`0x574B84`、`0x575FD4`–`0x575FDA`）。B-3（縦）= `f2i([FontData+0x850])`（`0x574ABA` / `0x575BBF` / `0x576334`）。"}
  - {target: 0x38, status: hypothesis, text: "#### (3) グリフエントリ（0x38 B）"}
  - {target: 0x24, status: hypothesis, text: "| `+0x24` | float | 送り幅の第 1 項（ベアリング側）。`0x575FD7 fadd DWORD PTR [eax+0x24]`、`0x574B7C` も同型 |"}
  - {target: 0x28, status: hypothesis, text: "| `+0x28` | float | y 系（[部分確定]）。ローダが entry0 の `+0x28`（`0x5745AA` の `ecx+0x0`）を範囲計算に使用 |"}
  - {target: 0x2C, status: hypothesis, text: "| `+0x2C` | float | x/y 系 [未確定]（`0x573F10` が `[arg1+0x2c]` を加算） |"}
  - {target: 0x30, status: hypothesis, text: "| `+0x30` | float | 送り幅の第 2 項（アドバンス側）。`0x575FD4 fld DWORD PTR [eax+0x30]`、`0x574B79 fld DWORD PTR [ebp+0x30]` |"}
  - {target: 0x34, status: hypothesis, text: "| `+0x34` | float | y 系 [未確定]（`0x5745AA` 系の範囲計算、`0x573F10` が `[arg1+0x34]` を使用） |"}
  - {target: 0x158, status: hypothesis, text: "| `+0x158` | float | `= +0x128 + 0*0x38 + 0x30` = char 0 の `+0x30`。ローダ `0x574821 fst DWORD PTR [edx+0x158]` が書く（entry0 = 文字 0 の送り幅） |"}
  - {target: 0x30, status: hypothesis, text: "送り幅の合成（B-2 と一致）: `width = (float)(entry+0x30) + (float)(entry+0x24)` を `0x9828C0` で整数化。"}
  - {target: 0x574B79, status: hypothesis, text: "`0x574B79 fld [ebp+0x30]` → `0x574B7C fadd [ebp+0x24]` → `0x574B7F call 0x9828C0` → `0x574B84 add ebx,eax`。"}
  - {target: 0xB24, status: hypothesis, text: "#### (4) `+0xB24` / `+0xB30` の訂正（重要）"}
  - {target: 0xb24, status: hypothesis, text: "追加指示の `[font+0xb24]` / `[font+0xb30]` は **フォントオブジェクト（0x3C B）ではなく FontData 相対**で、しかも"}
  - {target: 0x2D, status: hypothesis, text: "「ハイフン文字（0x2D = 45）のグリフエントリ」の `+0x24` / `+0x30` そのもの。検算:"}
  - {target: 0x2D, status: hypothesis, text: "0x2D*0x38 = 0x9D8"}
  - {target: 0x128, status: hypothesis, text: "0x128 + 0x9D8 = 0xB00        ; entry('-') 先頭"}
  - {target: 0xB00, status: hypothesis, text: "0xB00 + 0x24 = 0xB24         ; = [FontData+0xB24]"}
  - {target: 0xB00, status: hypothesis, text: "0xB00 + 0x30 = 0xB30         ; = [FontData+0xB30]"}
  - {target: 0x575B40, status: hypothesis, text: "利用側（禁止関数 `0x575B40` 内・参照のみ）: 改行前に `-` を差し込む枝で、`0x57617A mov BYTE PTR [esi+edi*1-0x1],0x2d` の直後に"}
  - {target: 0x57617F, status: hypothesis, text: "`0x57617F mov ebp,[ecx+0x38]` → `0x576182 fadd DWORD PTR [ebp+0x0]`（行高）→ `0x5761A1 fld DWORD PTR [ebp+0xb30]` / `0x5761A7 fadd DWORD PTR [ebp+0xb24]`（`-` の送り幅）→ `0x9828C0`。"}
  - {target: 0x576080, status: hypothesis, text: "同型が `0x576080` / `0x5760A2` にもある。つまり `0xB24`/`0xB30` は「ハイフンの送り幅」で、縦メトリクスではない。"}
  - {target: 0x00, status: hypothesis, text: "縦メトリクスは `[FontData+0x00]`（float 行高）と `[FontData+0x850]`（`= entry(0x20=space)+0x28`、`0x574AA8 fld [eax+0x850]`、改行 1 回ぶんの歩進）。"}
  - {target: 0xFD3, status: hypothesis, text: "### D-4 0xFD3（font）の setter → 表引き経路と範囲外挙動"}
  - {target: 0xfd3, status: hypothesis, text: "58aafa: 68 d3 0f 00 00        push   0xfd3                 ; ID"}
  - {target: 0xa6a4b0, status: hypothesis, text: "58aaff: 68 b0 a4 a6 00        push   0xa6a4b0             ; 名前（実体 \"font\"）"}
  - {target: 0x58a0a0, status: hypothesis, text: "58ab06: e8 95 f5 ff ff        call   0x58a0a0             ; 登録"}
  - {target: 0x4, status: hypothesis, text: "58ceb0: 8b 44 24 04           mov    eax,DWORD PTR [esp+0x4]  ; ID（=0xFD3）"}
  - {target: 0x58b220, status: hypothesis, text: "58ceb5: e8 66 e3 ff ff        call   0x58b220             ; 設定オブジェクト取得/生成"}
  - {target: 0x58cecd, status: hypothesis, text: "58cebc: 74 0f                 je     0x58cecd"}
  - {target: 0x8, status: hypothesis, text: "58cebe: d9 44 24 08           fld    DWORD PTR [esp+0x8]    ; 設定値"}
  - {target: 0x58ca00, status: hypothesis, text: "58cec8: e8 33 fb ff ff        call   0x58ca00             ; 格納"}
  - {target: 0x8, status: hypothesis, text: "58cecd: c2 08 00              ret    0x8"}
  - {target: 0x4, status: hypothesis, text: "58ca03: d9 46 04              fld    DWORD PTR [esi+0x4]"}
  - {target: 0x1a, status: hypothesis, text: "58ca06: c6 46 1a 01           mov    BYTE PTR [esi+0x1a],0x1"}
  - {target: 0x4, status: hypothesis, text: "58ca34: d9 5e 04              fstp   DWORD PTR [esi+0x4]    ; 設定値"}
  - {target: 0x588930, status: hypothesis, text: "58ca37: e8 f4 be ff ff        call   0x588930             ; 反映"}
  - {target: 0x58bee0, status: hypothesis, text: "58ca40: e8 9b f4 ff ff        call   0x58bee0             ; 通知"}
  - {target: 0x18, status: hypothesis, text: "588bd0: 8b 41 18              mov    eax,DWORD PTR [ecx+0x18]   ; getter（ID→float）"}
  - {target: 0x18, status: hypothesis, text: "588be6: 0f b7 4a 18           movzx  ecx,WORD PTR [edx+0x18]"}
  - {target: 0x4, status: hypothesis, text: "588bfc: d9 42 04              fld    DWORD PTR [edx+0x4]"}
  - {target: 0xfd3, status: hypothesis, text: "59243a: 68 d3 0f 00 00        push   0xfd3"}
  - {target: 0x588bd0, status: hypothesis, text: "592445: e8 86 67 ff ff        call   0x588bd0"}
  - {target: 0xa2f928, status: hypothesis, text: "59246d: fsub   QWORD PTR ds:0xa2f928   ; -1.0"}
  - {target: 0x9828c0, status: hypothesis, text: "592473: e8 48 04 3f 00        call   0x9828c0   ; f2i"}
  - {target: 0x576a30, status: hypothesis, text: "59247a: e8 b1 45 fe ff        call   0x576a30"}
  - {target: 0x58CEB0, status: hypothesis, text: "- setter（`0x58CEB0`）: ID で設定オブジェクトを引き（無ければ `0x58B220` が 0x1C B を確保して挿入）、float を `+0x04` に書き、`+0x1A` に dirty、`0x588930`/`0x58BEE0` で反映・通知。**レンジ検査は無い**（`0x58CA01`–`0x58CA46` に `cmp` は設定 ID `0xFDE` との比較のみ）。"}
  - {target: 0x588BD0, status: hypothesis, text: "- getter（`0x588BD0`）: `[obj+0x18]` の WORD ID で木を辿り、見つかれば `[node+0x04]` の float、無ければ `0.0f`。"}
  - {target: 0x9828C0, status: hypothesis, text: "- `f2i` は `0x9828C0`（MSVC `_ftol` 系: `0x9828D5 cvttsd2si` 経路と `0x982905 fistp` + 補正経路）。位置は `0x592473` のほか `0x407C7B` / `0x5828D2` / `0x574B7F` / `0x575FDA` / `0x57619C` / `0x5761B1` / `0x574ABA`。"}
  - {target: 0x407C55, status: hypothesis, text: "| `0x407C55`–`0x407C5D` | `esi = ds:0xB12DB4 - 1` | 無し（直前の `cmp eax,0x21` は別グローバル `ds:0xB02E0C` 用） |"}
  - {target: 0x571ABF, status: hypothesis, text: "| `0x571ABF`–`0x571ACC` | `edi = ds:0xB12DB4`（0 のときだけ代入） | 無し（`cmp edi,ebx` は 0 判定） |"}
  - {target: 0x57243F, status: hypothesis, text: "| `0x57243F`–`0x572487` | `ecx = ds:0xB12DB4` | 無し |"}
  - {target: 0x5828A7, status: hypothesis, text: "| `0x5828A7`–`0x5828C4` | `ecx = ds:0xB12DB4 - 1` | 無し |"}
  - {target: 0x59246D, status: hypothesis, text: "| `0x59246D`–`0x59247F` | `edi = f2i(font - 1.0)` | 無し（`f2i` の直後が `call 0x576A30`） |"}
  - {target: 0x57DE2D, status: hypothesis, text: "| `0x57DE2D` | `edx = [obj+0x14]`（別経路） | 添字は `0x57D2D0` で 0..2 にクランプ済み |"}
  - {target: 0xFD3, status: hypothesis, text: "同じ `0xFD3` → `f2i` → 設定、という並びのうち、**クランプが入る版**が 5 箇所ある（`0x57D2D0` へ渡す）:"}
  - {target: 0xfd3, status: hypothesis, text: "592fd1: 68 d3 0f 00 00        push   0xfd3"}
  - {target: 0x588bd0, status: hypothesis, text: "592fd6: e8 f5 5b ff ff        call   0x588bd0"}
  - {target: 0x9828c0, status: hypothesis, text: "592fdb: e8 e0 f8 3e 00        call   0x9828c0"}
  - {target: 0x57d2d0, status: hypothesis, text: "592fe7: e8 e4 a2 fe ff        call   0x57d2d0      ; 0..2 クランプ"}
  - {target: 0xfd3, status: hypothesis, text: "5a1628: 68 d3 0f 00 00        push   0xfd3"}
  - {target: 0x588bd0, status: hypothesis, text: "5a162d: e8 9e 75 fe ff        call   0x588bd0"}
  - {target: 0x9828c0, status: hypothesis, text: "5a1632: e8 89 12 3e 00        call   0x9828c0"}
  - {target: 0x57d2d0, status: hypothesis, text: "5a163e: e8 8d bc fd ff        call   0x57d2d0"}
  - {target: 0xfd3, status: hypothesis, text: "5c2746: 68 d3 0f 00 00        push   0xfd3"}
  - {target: 0x588bd0, status: hypothesis, text: "5c274b: e8 80 64 fc ff        call   0x588bd0"}
  - {target: 0x9828c0, status: hypothesis, text: "5c2750: e8 6b 01 3c 00        call   0x9828c0"}
  - {target: 0x57d2d0, status: hypothesis, text: "5c275c: e8 6f ab fb ff        call   0x57d2d0"}
  - {target: 0xfd3, status: hypothesis, text: "5d40e2: 68 d3 0f 00 00        push   0xfd3"}
  - {target: 0x588bd0, status: hypothesis, text: "5d40e7: e8 e4 4a fb ff        call   0x588bd0"}
  - {target: 0x9828c0, status: hypothesis, text: "5d40ec: e8 cf e7 3a 00        call   0x9828c0"}
  - {target: 0x57d2d0, status: hypothesis, text: "5d40f5: e8 d6 91 fa ff        call   0x57d2d0"}
  - {target: 0xfd3, status: hypothesis, text: "5d75b2: 68 d3 0f 00 00        push   0xfd3"}
  - {target: 0x588bd0, status: hypothesis, text: "5d75b7: e8 14 16 fb ff        call   0x588bd0"}
  - {target: 0x9828c0, status: hypothesis, text: "5d75bc: e8 ff b2 3a 00        call   0x9828c0"}
  - {target: 0x57d2d0, status: hypothesis, text: "5d75c5: e8 06 5d fa ff        call   0x57d2d0"}
  - {target: 0xFD3, status: hypothesis, text: "これら 5 箇所はいずれも `0xFD3`（と隣の `0xFD4`）を UI オブジェクトの `+0x14` へ落とす経路で、`0x57D2D0` が 1..3 の外を 0 に丸める。"}
  - {target: 0x576A30, status: hypothesis, text: "`0x576A30` の表へ直接届く `0x592445`–`0x59247F` だけがこのクランプを経由しない。"}
  - {target: 0xB3A6B8, status: hypothesis, text: "具体例: `font = 0` → `f2i(-1.0) = -1` → `[table-4] = ds:0xB3A6B8`（`.data` 未初期化域 = 0）→ NULL。"}
  - {target: 0xB3A6D0, status: hypothesis, text: "`font = 6` → 添字 5 → `ds:0xB3A6D0` 付近（0）→ NULL。`0 < font < 2` は `f2i` が 0 方向へ丸めるため添字 0（フォント 1）になる。"}
  - {target: 0x576445, status: hypothesis, text: "| フォント表 | 5 | 5 回の確保＋挿入（`0x576445`–`0x576553`）、構築ループ `0x576B94 cmp esi,0x5`、破棄ループ `0x576598 cmp esi,0x5` |"}
  - {target: 0xB12E1C, status: hypothesis, text: "| フォント定義（データ） | 5 | `ds:0xB12E1C/24/2C/34/3C` の 5 ポインタ = `Data\\Fonts\\Kingthings_Regular.fnt` / `Kingthings_Shadowed.fnt` / `Tahoma_Bold_Small.fnt` / `Daedric_Font.fnt` / `Handwritten.fnt`、各 `+4` に `sFontFile_1:Fonts`〜`sFontFile_5:Fonts`（exe の `.rdata` を直接読んで確認） |"}
  - {target: 0x3928, status: hypothesis, text: "| グリフ | 256 | `0x3928 = 0x128 + 256*0x38`、添字は byte（`0x575A65 cmp ecx,0x100; jle`、超過は 0） |"}
  - {target: 0x574895, status: hypothesis, text: "| テクスチャページ | 最大 8 | `0x574895 mov eax,[ecx+4]; cmp eax,8; jle`、超過文字列 `Too many font textures for %s. Max textures is %d yours has %d.`、配列は `0x0C` の 8×4B |"}
  - {target: 0xB12DB4, status: hypothesis, text: "| 既定フォント番号 | 3 | `ds:0xB12DB4` のファイル初期値 `03 00 00 00`（`.data` 生データ） |"}
  - {target: 0x18, status: hypothesis, text: "- 条件1 D-1（引数 0 / 戻り値は 0x18 B 構造体へのポインタ / `ret` 実バイト）: PASS（`c3`×2、`push 0x18`→`0x401F00`→`0x576420` の順を確認）"}
  - {target: 0x3C, status: hypothesis, text: "- 条件2 D-2（`font-1` の適用箇所とストライド）: PASS（6 箇所の添字計算、SIB scale=4、エントリ `0x3C` / FontData `0x3928` / グリフ `0x38`）"}
  - {target: 0x00, status: hypothesis, text: "- 条件3 D-3（フィールド表）: PASS（`+0x00`/`+0x38` は確定、`0xB24`/`0xB30` は FontData 相対かつ `-` グリフの `+0x24`/`+0x30` と確定、`+0x158 = entry(0)+0x30` を確定、`+0x850` を行高／縦カーソル初期値として確定。`+0x28`/`+0x2C`/`+0x34` は [未確定]）"}
  - {target: 0x576A30, status: hypothesis, text: "- 表の引き方: `t = 0x576A30(); slot = f2i(fontSetting - 1.0); f = t->ptr[slot];`（`fontSetting` は 0xFD3 の float、既定 3）"}
  - {target: 0x57D2D0, status: hypothesis, text: "- 範囲外時の代替: 原作は代替なし（未定義アクセス）。移植では `slot` を 0..4 にクランプするか、原作どおり「未定義」として扱う。クランプを採るなら既存実装 `0x57D2D0`（`idx = (v-1 <= 2) ? v-1 : 0`）と同じ形にする"}
  - {target: 0x588BD0, status: hypothesis, text: "- フォント未指定時: getter `0x588BD0` は未登録 ID に `0.0f` を返すため `slot = -1` になる。移植では既定 3（`ds:0xB12DB4` の初期値）へフォールバックするのが安全（原作は未定義）"}
  - {target: 0x850, status: hypothesis, text: "- 行高（縦）: `lineH = f2i(FontData->[0x850])`、改行の y 歩進は `nextY = f2i([esp+0x14] + FontData->[0x00])`（`0x574ABA` / `0x574BC4`）。`0x850` は `glyph[0x20]+0x28` と同アドレス"}
  - {target: 0x57D2D0, status: hypothesis, text: "- 範囲チェックの「有る」例が同バイナリに存在する: `0x57D2D0` は `8d 50 ff lea edx,[eax-1]; 83 fa 02 cmp edx,0x2; 77 09 ja` で `+0x14` を 0..2 にクランプする。同じ検査が表引き経路（`0x59246D`–`0x59247F` ほか）に無いことを、この「有る形」との比較で確認した（検査を探し損ねたのではなく、無い）。"}
  - {target: 0x576B94, status: hypothesis, text: "- 表の件数側の境界は構築・破棄ループに存在する: `0x576B94 cmp esi,0x5 / jl`、`0x576598 cmp esi,0x5 / jl`。つまり「5」は測れる値で、推測ではない。"}
  - {target: 0xA2F928, status: hypothesis, text: "- 定数の同定は生バイトで行った: `0xA2F928` = `00 00 00 00 00 00 f0 3f`（1.0）、`0xA6A4B0` = `font`、`0xA6A4A8` = `green`。`0xFD3` の名前が \"font\" であることは文字列で確認（ID だけからの推測ではない）。"}
  - {target: 0x575A68, status: hypothesis, text: "- グリフ 256 の境界もコード側に有る: `0x575A68 81 f9 00 01 00 00 cmp ecx,0x100; 7e 02 jle` / 超過時 `0x575A70 32 c0 xor al,al`。256 という数をサイズ式だけから決めていない。"}
  - {target: 0x574898, status: hypothesis, text: "- ページ上限 8 はエラーメッセージ文字列と `0x574898 cmp eax,8` の両方で一致。"}
  - {target: 0x0C, status: hypothesis, text: "- `[font+0x0C]` の 8×4B 配列へのテクスチャハンドル書き込み箇所を特定できていない（構築 `0x5757D7` / 破棄 `0x573EEC` と、上限 8・要素数 8 の一致までは確認）。「テクスチャページ保持域」は [部分確定]。"}
  - {target: 0x34, status: hypothesis, text: "- `[font+0x34]`（float）の書き込み元。ローダ `0x5744E0` は `+0x2C`/`+0x30`/`+0x38` しか書かない。"}
  - {target: 0x28, status: hypothesis, text: "- グリフエントリ `+0x28` / `+0x2C` / `+0x34` の個別の意味（x/y の min/max のどれか）は [未確定]。`0x573F10` が `[entry+0x2C]` と `[entry+0x34]` を加算に使うことだけ確認。"}
  - {target: 0x00, status: hypothesis, text: "- `[FontData+0x00]` を「行高」と呼んでいるが、`0x5745AA` の y 範囲計算と `0x576182` の `fadd` の 2 用途のみ確認。単位（ピクセル）は [未確定]。"}
  - {target: 0xB12DB4, status: hypothesis, text: "- `ds:0xB12DB4`（既定 3 の int）への書き込みは `.text` に直接現れない（`0xA242B0` でアドレスを登録し、`0x65C620` で解除するのみ）。登録経由の書き手が値をクランプするかは [未確定]。"}
  - {target: 0x9828C0, status: hypothesis, text: "- `0x9828C0` の丸めは FPU 制御ワード依存（`cvttsd2si` と `fistp` の 2 経路）。整数値の `font` では差が出ないが、非整数のときに「0 方向」か「最近接」かは [部分確定]。"}
  - {target: 0x576A30, status: hypothesis, text: "- 2026-12-08 レーンC（v724）: `0x576A30` を探索。当初仮説「0x576A30 自身が `font-1` を計算して表を引く」は否定（`0x576A30` は引数 0 の遅延 singleton getter で、引き算は各消費者が行う）。`font-1` は 5 箇所（`0x407C55` / `0x571ABF` / `0x57243F` / `0x5828AD` / `0x59246D`）で確認。クランプ済みの別経路 `0x57DE2D`（`[obj+0x14]`）を加えると 6 箇所。"}
  - {target: 0x00, status: hypothesis, text: "- 追加指示（B-2 接続）を受けて、`[font+0x00]` が行高ではなく WORD 状態であること、行高は `[ [font+0x38] + 0x00 ]`、`0xB24`/`0xB30` は FontData 相対でハイフン（0x2D）グリフの `+0x24`/`+0x30` であることを訂正として記録。"}
  - {target: 0x850, status: hypothesis, text: "- 追加指示（B-3 接続）を受けて、`[FontData+0x850]` を「行高／縦カーソル初期値」として D-3 に追加。`0x850 = entry(0x20=space)+0x28`、writer `0x5747AA`、reader `0x574AA8`→f2i `0x574ABA`、`0x5758FF`、`0x575BA9`→f2i `0x575BBF`（参照のみ）、`0x576325`→f2i `0x576334`。横＝`entry+0x30 + entry+0x24`（B-2）と並ぶ縦フィールドとして接続。"}
  - {target: 0x576A30, status: hypothesis, text: "- 台帳追記用: `v724 laneC | 0x576A30=font-table lazy singleton(void*, ret c3 x2, 0x18B, ctor 0x576420) | table=5 x ptr(4B) | idx=f2i(0xFD3-1.0) f2i@0x9828C0 | no bounds check (OOB) | fontobj 0x3C, FontData 0x3928=0x128+256*0x38, glyph 0x38 | adv=entry+0x30+entry+0x24, lineH=FontData+0x850(=glyph[0x20]+0x28), [0xB24/0xB30]=entry('-')+0x24/+0x30 | default font=3`"}
値表: claims.tsv#39609-39820, targets.tsv

# v724 レーンC — 0x576A30 フォント表

対象: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（確認済み・再確認不要）。
探索: `/mnt/d/re/objdump_text.txt` / `/mnt/d/re/addr_index.tsv` の grep のみ。`awk/sed` 全走査はせず、`read` offset/limit で読んだ。
禁止範囲 `FUN_00575B40` / `FUN_00592390` / `0x576670` の本体は解析していない。下記で引用する `0x575FC0`–`0x575FD7`、`0x57617F`–`0x576182`、`0x5761A1`、`0x59246D`–`0x59247F` は
**利用側の参照として命令 1〜3 行を引くだけ**で、関数本体の解析は行っていない。

---

## 事実

### D-1 0x576A30 の実体（引数・戻り値・遅延 singleton）

関数範囲は `0x576A30`–`0x576AA6`（`0x576AA7` から `cc` 埋め）。

```
  576a30:	6a ff                	push   0xffffffff
  576a32:	68 db 74 9c 00       	push   0x9c74db
  576a37:	64 a1 00 00 00 00    	mov    eax,fs:0x0
  576a3d:	50                   	push   eax
  576a3e:	51                   	push   ecx
  576a3f:	a1 ac 0a b3 00       	mov    eax,ds:0xb30aac
  576a44:	33 c4                	xor    eax,esp
  576a46:	50                   	push   eax
  576a47:	8d 44 24 08          	lea    eax,[esp+0x8]
  576a4b:	64 a3 00 00 00 00    	mov    fs:0x0,eax
  576a51:	a1 bc a6 b3 00       	mov    eax,ds:0xb3a6bc
  576a56:	85 c0                	test   eax,eax
  576a58:	75 3d                	jne    0x576a97
  576a5a:	6a 18                	push   0x18
  576a5c:	e8 9f b4 e8 ff       	call   0x401f00
  576a61:	83 c4 04             	add    esp,0x4
  576a64:	89 44 24 04          	mov    DWORD PTR [esp+0x4],eax
  576a68:	85 c0                	test   eax,eax
  576a6a:	c7 44 24 10 00 00 00 	mov    DWORD PTR [esp+0x10],0x0
  576a71:	00 
  576a72:	74 1c                	je     0x576a90
  576a74:	8b c8                	mov    ecx,eax
  576a76:	e8 a5 f9 ff ff       	call   0x576420
  576a7b:	a3 bc a6 b3 00       	mov    ds:0xb3a6bc,eax
  576a80:	8b 4c 24 08          	mov    ecx,DWORD PTR [esp+0x8]
  576a84:	64 89 0d 00 00 00 00 	mov    DWORD PTR fs:0x0,ecx
  576a8b:	59                   	pop    ecx
  576a8c:	83 c4 10             	add    esp,0x10
  576a8f:	c3                   	ret
  576a90:	33 c0                	xor    eax,eax
  576a92:	a3 bc a6 b3 00       	mov    ds:0xb3a6bc,eax
  576a97:	8b 4c 24 08          	mov    ecx,DWORD PTR [esp+0x8]
  ...
  576aa6:	c3                   	ret
```

- 指示の形はそのまま存在する: `0x576A5A push 0x18` → `0x576A5C call 0x401f00`（確保）→ `0x576A76 call 0x576420`（`ecx`=確保先、constructor）→ `0x576A7B mov ds:0xb3a6bc,eax`（singleton 保存）。既に非 0 なら `0x576A58 jne 0x576A97` で確保を飛ばす = 遅延 singleton。
- 引数: エントリで `ecx` を保存も参照もしない（`mov esi,ecx` 等が無い）。`0x576A3E push ecx` は SEH フレームのローカル 1 dword 枠で、`0x576A64 mov [esp+0x4],eax` の退避先。出口は 2 つとも `83 c4 10` + `c3`（`ret 0`）。
- 戻り値: `eax`。経路は 3 つ。
  - 新規確保成功: `0x576A7B` で `eax` = `0x576420` の戻り値（constructor は `0x57655A mov eax,esi`）。
  - 確保失敗: `0x576A90 xor eax,eax` → `0x576A92` で `ds:0xb3a6bc=0` → 戻り値 NULL。
  - 既存: `0x576A51 mov eax,ds:0xb3a6bc` の値。
- よって型は `FontTable* __cdecl(void)`（引数 0、戻り値は 0x18 バイト構造体へのポインタ）。構造体を値返しする形（隠し第 1 引数 / `rep movs`）ではない。

`0x576420`（constructor、`__thiscall`、`ret 0`）が 0x18 バイト構造体を埋める:

```
  576443:	8b f1                	mov    esi,ecx
  576445:	6a 3c                	push   0x3c
  576447:	e8 b4 ba e8 ff       	call   0x401f00
  ...
  57646c:	e8 2f f3 ff ff       	call   0x5757a0      ; 1本目: push 1, ds:0xb12e1c, push 1
  57647e:	89 06                	mov    DWORD PTR [esi],eax
  ...
  5764a5:	e8 f6 f2 ff ff       	call   0x5757a0      ; 2本目: push 1, ds:0xb12e24, push 2
  5764b4:	89 46 04             	mov    DWORD PTR [esi+0x4],eax
  ...
  5764dc:	e8 bf f2 ff ff       	call   0x5757a0      ; 3本目: push 1, ds:0xb12e2c, push 3
  5764eb:	89 46 08             	mov    DWORD PTR [esi+0x8],eax
  ...
  576513:	e8 88 f2 ff ff       	call   0x5757a0      ; 4本目: push 1, ds:0xb12e34, push 4
  576522:	89 46 0c             	mov    DWORD PTR [esi+0xc],eax
  ...
  57654a:	e8 51 f2 ff ff       	call   0x5757a0      ; 5本目: push 1, ds:0xb12e3c, push 5
  576553:	89 46 10             	mov    DWORD PTR [esi+0x10],eax
  576556:	c6 46 14 00          	mov    BYTE PTR [esi+0x14],0x0
  57655a:	8b c6                	mov    eax,esi
  ...
  57656d:	c3                   	ret
```

構造体 0x18 B の内訳: `+0x00..+0x10` = フォントオブジェクト 5 本のポインタ、`+0x14` = byte フラグ（0 初期化）。残り 3 B はパディング。

`ds:0xb3a6bc` は `.data` の未初期化域（RVA `0x73A6BC` > `.data` 生データ終端 `0x732C00`、セクションヘッダ実測）＝実行時初期値 0。

### D-2 索引計算 `font-1` とストライド／エントリサイズ

`font-1` の適用箇所（すべて「値 - 1」を表の添字にする。表関数の側では引き算しない）:

```
  407c55:	83 c6 ff             	add    esi,0xffffffff      ; esi = ds:0xb12db4
  407c58:	e8 d3 ed 16 00       	call   0x576a30
  407c5d:	8b 04 b0             	mov    eax,DWORD PTR [eax+esi*4]

  571abd:	75 06                	jne    0x571ac5
  571abf:	8b 3d b4 2d b1 00    	mov    edi,DWORD PTR ds:0xb12db4
  571ac5:	e8 66 4f 00 00       	call   0x576a30
  571acc:	8b 44 b8 fc          	mov    eax,DWORD PTR [eax+edi*4-0x4]

  57243f:	a1 b4 2d b1 00       	mov    eax,ds:0xb12db4
  ...
  57247e:	e8 ad 45 00 00       	call   0x576a30
  572483:	8b 4c 24 54          	mov    ecx,DWORD PTR [esp+0x54]
  572487:	8b 44 88 fc          	mov    eax,DWORD PTR [eax+ecx*4-0x4]

  5828a7:	8b 0d b4 2d b1 00    	mov    ecx,DWORD PTR ds:0xb12db4
  5828ad:	83 c1 ff             	add    ecx,0xffffffff
  ...
  5828c4:	8b 0c 90             	mov    ecx,DWORD PTR [eax+edx*4]

  592469:	fld    DWORD PTR [esp+0x18]
  59246d:	dc 25 28 f9 a2 00    	fsub   QWORD PTR ds:0xa2f928   ; 1.0 を引く
  592473:	e8 48 04 3f 00       	call   0x9828c0               ; f2i
  592478:	8b f8                	mov    edi,eax
  59247a:	e8 b1 45 fe ff       	call   0x576a30
  59247f:	8b 2c b8             	mov    ebp,DWORD PTR [eax+edi*4]

  57de2d:	8b 0c 90             	mov    ecx,DWORD PTR [eax+edx*4]  ; edx = [esi+0x14]（別経路・0..2 にクランプ済み）
```

- `ds:0xa2f928` の生バイト = `00 00 00 00 00 00 f0 3f` = double `1.0`（データ側で確認）。よって `0x59246D` の `fsub` が `font - 1`。
- 添字は `lea/shl` ではなく SIB スケールで ×4。実バイトは `b0` / `b8` / `88` / `90`（いずれも scale=2^2=4、index は esi/edi/ecx/edx）。**表スロット = 4 B、ストライド 4**。
- 例外: `0x571ACC` と `0x572487` は `disp8 = -0x4` を併用（`[base+idx*4-4]`）。`0x407C5D` / `0x5828C4` / `0x59247F` / `0x57DE2D` は `[base+idx*4]`（添字側で先に -1）。
- `0x576B62 mov eax,DWORD PTR [eax+esi*4]` だけは `esi` が 0..4（構築ループ、`0x576B94 cmp esi,0x5; jl`）なので -1 しない。

エントリサイズ（3 段）:

| 対象 | サイズ | 実バイト根拠 |
|---|---|---|
| 表スロット | 4 B（ポインタ） | `[eax+idx*4]` の SIB scale=4（`8b 04 b0` / `8b 44 b8 fc` 等） |
| フォントオブジェクト | `0x3C`(60) B | `0x576445 push 0x3c` → `0x401F00`（5 回） |
| FontData（グリフ表） | `0x3928`(14632) B | `0x574518 push 0x3928` → `0x401F00`（`0x574567 mov [esi+0x38],eax`） |

グリフエントリの係数は `lea/shl` 実バイトで `0x38`:

```
  575fb3:	8d 04 cd 00 00 00 00 	lea    eax,[ecx*8+0x0]
  575fba:	2b c1                	sub    eax,ecx
  575fc3:	03 c0                	add    eax,eax
  575fc5:	03 c0                	add    eax,eax
  575fc7:	03 c0                	add    eax,eax
  575fcd:	8d 84 10 28 01 00 00 	lea    eax,[eax+edx*1+0x128]

  574b66:	8d 14 c5 00 00 00 00 	lea    edx,[eax*8+0x0]
  574b6d:	2b d0                	sub    edx,eax
  574b72:	8d ac d0 28 01 00 00 	lea    ebp,[eax+edx*8+0x128]
```

`char*8 - char` = `7*char`、そのあと `*8` → `char*0x38`。ベースは `[font+0x38]`。エントリ先頭 = `font+0x38` の指す先 `+0x128 + char*0x38`。

### D-3 フィールド表（B-2 の「送り幅 = グリフ表 +0x30/+0x24」と接続）

#### (1) 表スロットの指す先 = フォントオブジェクト（0x3C B）

`0x5757A0`（constructor、`ret 0xc`、3 引数 = index, name, loadFlag）が埋める。

| オフセット | 型 | 内容・根拠 |
|---|---|---|
| `+0x00` | WORD | 状態/参照カウント。`0x57451D` で 0 判定して未ロードなら読込、`0x574A11 add WORD PTR [esi],1`。**行高ではない** |
| `+0x04` | `char*` | フォント名（`0x575819` で確保し `0x575828` でコピー、`0x573ECF` で free） |
| `+0x08` | int | フォント番号 1..5（builder が `push 1`〜`push 5`、`0x57583B` で格納） |
| `+0x0C` | 4B×8 配列 | `0x5757D7 0x984BCF(dest,4,8,0x7C88A0,0x7016A0)` で 8 要素構築、各要素は `0x7C88A0 mov [ecx],0`。破棄 `0x573EEC 0x98124F`。テクスチャページ保持域と推定 |
| `+0x2C` | float | 全グリフの x 最小（`0x574735 fstp [esi+0x2c]`） |
| `+0x30` | float | 全グリフの x 最大（`0x574778 fstp [esi+0x30]`） |
| `+0x34` | float | 用途 [未確定]（本ローダは書かない） |
| `+0x38` | `FontData*` | グリフ表ベース。非 NULL 判定 `0x5758A8 cmp DWORD PTR [edi+0x38],0`、取得 `0x575FC0 mov edx,[ecx+0x38]` |

フォントハンドル相当: OS の `HFONT` は持たない。`.tex` を読んでテクスチャ化する（`0x5748D1 push 0xA689DC` = `Data\Fonts`、`0x5748DA push 0xA689D0` = 書式 `%s\%s.tex`）。ページ数上限 8（後述）。実ハンドルの格納先は [未確定]。

#### (2) `[font+0x38]` の指す先 = FontData（0x3928 B）

| オフセット | 型 | 内容・根拠 |
|---|---|---|
| `+0x00` | float | 行高（縦メトリクス）。`0x5745AA fld DWORD PTR [edx]`（edx=`[esi+0x38]`）で y 範囲計算、`0x576182 fadd DWORD PTR [ebp+0x0]`（ebp=`[ecx+0x38]`）で行送り |
| `+0x04` | int | テクスチャページ数。`0x574895 mov eax,[ecx+4]; cmp eax,8`、超過時 `Too many font textures for %s.` |
| `+0x08`–`+0x127` | 8×`0x24` | ページレコード。ファイル名は各レコード `+0x04`（= `+0x0C + i*0x24`、`0x5748CC lea edx,[ebx+ecx*1+0xc]`、`0x5749FD add ebx,0x24`） |
| `+0x128`– | 256×`0x38` | グリフエントリ配列（char 0..255、`0x575A65 cmp ecx,0x100; jle` で 256 超は 0 に丸め） |
| `+0x850` | float | **行高／縦カーソル初期値**。`= entry(0x20=space)+0x28`（`0x128 + 0x20*0x38 + 0x28 = 0x850`、python 検算）。書き込み `0x5747AA fst DWORD PTR [edx+0x850]`。読み出しは下表 |

サイズ検算: `0x128 + 256*0x38 = 0x3928`、`0x08 + 8*0x24 = 0x128`（python で検算、両式一致）。

`[FontData+0x850]` の消費者（縦方向）:

```
  574aa8:	d9 80 50 08 00 00    	fld    DWORD PTR [eax+0x850]   ; eax=[ebp+0x38]
  574aba:	e8 01 de 40 00       	call   0x9828c0                ; f2i
  574abf:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax ; 改行1回ぶんの歩進

  5758ff:	d9 80 50 08 00 00    	fld    DWORD PTR [eax+0x850]   ; 0x5758FC mov eax,[edi+0x38]
  575905:	d8 20                	fsub   DWORD PTR [eax]         ; -[FontData+0x00]

  575ba9:	d9 80 50 08 00 00    	fld    DWORD PTR [eax+0x850]   ; 0x575BA6 mov eax,[ecx+0x38]（禁止関数内・参照のみ）
  575bbf:	e8 fc cc 40 00       	call   0x9828c0                ; f2i

  576325:	d9 83 50 08 00 00    	fld    DWORD PTR [ebx+0x850]   ; 空行枝: 0x57631B が ' ' + NUL を書く
  576334:	e8 87 c5 40 00       	call   0x9828c0                ; f2i → 行高
  576339:	d9 83 4c 08 00 00    	fld    DWORD PTR [ebx+0x84c]   ; 同枝のスペース送り幅 = entry(0x20)+0x24
  576343:	e8 78 c5 40 00       	call   0x9828c0                ; f2i → スペース幅
```

- 縦の使い方は 2 段: `f2i(FontData+0x850)` が行高／縦カーソル初期値、改行時は `0x574BAA fild [esp+0x14]` → `0x574BC4 fadd [FontData+0x00]` → `0x9828C0` で次の y を作る（`0x574BC1` の `mov eax,[edx+0x38]` がベース）。
- `0x850` は `entry(0x20)+0x28` と同アドレスなので、**縦メトリクスは「スペースグリフの `+0x28`」と「ヘッダ `+0x850`」の二重表現**。ローダ `0x5747AA` が後者を書く。
- B-2（横）との対応: 横 = `f2i((entry+0x30) + (entry+0x24))`（`0x574B79`–`0x574B84`、`0x575FD4`–`0x575FDA`）。B-3（縦）= `f2i([FontData+0x850])`（`0x574ABA` / `0x575BBF` / `0x576334`）。


#### (3) グリフエントリ（0x38 B）

| オフセット | 型 | 内容・根拠 |
|---|---|---|
| `+0x24` | float | 送り幅の第 1 項（ベアリング側）。`0x575FD7 fadd DWORD PTR [eax+0x24]`、`0x574B7C` も同型 |
| `+0x28` | float | y 系（[部分確定]）。ローダが entry0 の `+0x28`（`0x5745AA` の `ecx+0x0`）を範囲計算に使用 |
| `+0x2C` | float | x/y 系 [未確定]（`0x573F10` が `[arg1+0x2c]` を加算） |
| `+0x30` | float | 送り幅の第 2 項（アドバンス側）。`0x575FD4 fld DWORD PTR [eax+0x30]`、`0x574B79 fld DWORD PTR [ebp+0x30]` |
| `+0x34` | float | y 系 [未確定]（`0x5745AA` 系の範囲計算、`0x573F10` が `[arg1+0x34]` を使用） |
| `+0x158` | float | `= +0x128 + 0*0x38 + 0x30` = char 0 の `+0x30`。ローダ `0x574821 fst DWORD PTR [edx+0x158]` が書く（entry0 = 文字 0 の送り幅） |

送り幅の合成（B-2 と一致）: `width = (float)(entry+0x30) + (float)(entry+0x24)` を `0x9828C0` で整数化。
`0x574B79 fld [ebp+0x30]` → `0x574B7C fadd [ebp+0x24]` → `0x574B7F call 0x9828C0` → `0x574B84 add ebx,eax`。

#### (4) `+0xB24` / `+0xB30` の訂正（重要）

追加指示の `[font+0xb24]` / `[font+0xb30]` は **フォントオブジェクト（0x3C B）ではなく FontData 相対**で、しかも
「ハイフン文字（0x2D = 45）のグリフエントリ」の `+0x24` / `+0x30` そのもの。検算:

```
0x2D*0x38 = 0x9D8
0x128 + 0x9D8 = 0xB00        ; entry('-') 先頭
0xB00 + 0x24 = 0xB24         ; = [FontData+0xB24]
0xB00 + 0x30 = 0xB30         ; = [FontData+0xB30]
```

利用側（禁止関数 `0x575B40` 内・参照のみ）: 改行前に `-` を差し込む枝で、`0x57617A mov BYTE PTR [esi+edi*1-0x1],0x2d` の直後に
`0x57617F mov ebp,[ecx+0x38]` → `0x576182 fadd DWORD PTR [ebp+0x0]`（行高）→ `0x5761A1 fld DWORD PTR [ebp+0xb30]` / `0x5761A7 fadd DWORD PTR [ebp+0xb24]`（`-` の送り幅）→ `0x9828C0`。
同型が `0x576080` / `0x5760A2` にもある。つまり `0xB24`/`0xB30` は「ハイフンの送り幅」で、縦メトリクスではない。
縦メトリクスは `[FontData+0x00]`（float 行高）と `[FontData+0x850]`（`= entry(0x20=space)+0x28`、`0x574AA8 fld [eax+0x850]`、改行 1 回ぶんの歩進）。

### D-4 0xFD3（font）の setter → 表引き経路と範囲外挙動

経路（すべて実バイトで追跡）:

```
  58aafa:	68 d3 0f 00 00       	push   0xfd3                 ; ID
  58aaff:	68 b0 a4 a6 00       	push   0xa6a4b0             ; 名前（実体 "font"）
  58ab04:	8b ce                	mov    ecx,esi               ; GameSetting 群
  58ab06:	e8 95 f5 ff ff       	call   0x58a0a0             ; 登録

  58ceb0:	8b 44 24 04          	mov    eax,DWORD PTR [esp+0x4]  ; ID（=0xFD3）
  58ceb4:	50                   	push   eax
  58ceb5:	e8 66 e3 ff ff       	call   0x58b220             ; 設定オブジェクト取得/生成
  58ceba:	85 c0                	test   eax,eax
  58cebc:	74 0f                	je     0x58cecd
  58cebe:	d9 44 24 08          	fld    DWORD PTR [esp+0x8]    ; 設定値
  58cec2:	51                   	push   ecx
  58cec3:	8b c8                	mov    ecx,eax
  58cec5:	d9 1c 24             	fstp   DWORD PTR [esp]
  58cec8:	e8 33 fb ff ff       	call   0x58ca00             ; 格納
  58cecd:	c2 08 00             	ret    0x8

  58ca01:	8b f1                	mov    esi,ecx
  58ca03:	d9 46 04             	fld    DWORD PTR [esi+0x4]
  58ca06:	c6 46 1a 01          	mov    BYTE PTR [esi+0x1a],0x1
  ...
  58ca34:	d9 5e 04             	fstp   DWORD PTR [esi+0x4]    ; 設定値
  58ca37:	e8 f4 be ff ff       	call   0x588930             ; 反映
  58ca40:	e8 9b f4 ff ff       	call   0x58bee0             ; 通知

  588bd0:	8b 41 18             	mov    eax,DWORD PTR [ecx+0x18]   ; getter（ID→float）
  588be6:	0f b7 4a 18          	movzx  ecx,WORD PTR [edx+0x18]
  588bea:	3b ce                	cmp    ecx,esi
  588bfc:	d9 42 04             	fld    DWORD PTR [edx+0x4]
  588bf6:	d9 ee                	fldz                         ; 見つからなければ 0.0f

  59243a:	68 d3 0f 00 00       	push   0xfd3
  592445:	e8 86 67 ff ff       	call   0x588bd0
  59246d:	fsub   QWORD PTR ds:0xa2f928   ; -1.0
  592473:	e8 48 04 3f 00       	call   0x9828c0   ; f2i
  59247a:	e8 b1 45 fe ff       	call   0x576a30
  59247f:	8b 2c b8             	mov    ebp,DWORD PTR [eax+edi*4]
```

- setter（`0x58CEB0`）: ID で設定オブジェクトを引き（無ければ `0x58B220` が 0x1C B を確保して挿入）、float を `+0x04` に書き、`+0x1A` に dirty、`0x588930`/`0x58BEE0` で反映・通知。**レンジ検査は無い**（`0x58CA01`–`0x58CA46` に `cmp` は設定 ID `0xFDE` との比較のみ）。
- getter（`0x588BD0`）: `[obj+0x18]` の WORD ID で木を辿り、見つかれば `[node+0x04]` の float、無ければ `0.0f`。
- `f2i` は `0x9828C0`（MSVC `_ftol` 系: `0x9828D5 cvttsd2si` 経路と `0x982905 fistp` + 補正経路）。位置は `0x592473` のほか `0x407C7B` / `0x5828D2` / `0x574B7F` / `0x575FDA` / `0x57619C` / `0x5761B1` / `0x574ABA`。

範囲外挙動の判断材料（表引き側に範囲チェックが無いこと）:

| 箇所 | 添字の作り方 | 添字に対する `cmp/jl/ja` |
|---|---|---|
| `0x407C55`–`0x407C5D` | `esi = ds:0xB12DB4 - 1` | 無し（直前の `cmp eax,0x21` は別グローバル `ds:0xB02E0C` 用） |
| `0x571ABF`–`0x571ACC` | `edi = ds:0xB12DB4`（0 のときだけ代入） | 無し（`cmp edi,ebx` は 0 判定） |
| `0x57243F`–`0x572487` | `ecx = ds:0xB12DB4` | 無し |
| `0x5828A7`–`0x5828C4` | `ecx = ds:0xB12DB4 - 1` | 無し |
| `0x59246D`–`0x59247F` | `edi = f2i(font - 1.0)` | 無し（`f2i` の直後が `call 0x576A30`） |
| `0x57DE2D` | `edx = [obj+0x14]`（別経路） | 添字は `0x57D2D0` で 0..2 にクランプ済み |

同じ `0xFD3` → `f2i` → 設定、という並びのうち、**クランプが入る版**が 5 箇所ある（`0x57D2D0` へ渡す）:

```
  592fd1:	68 d3 0f 00 00       	push   0xfd3
  592fd6:	e8 f5 5b ff ff       	call   0x588bd0
  592fdb:	e8 e0 f8 3e 00       	call   0x9828c0
  592fe7:	e8 e4 a2 fe ff       	call   0x57d2d0      ; 0..2 クランプ

  5a1628:	68 d3 0f 00 00       	push   0xfd3
  5a162d:	e8 9e 75 fe ff       	call   0x588bd0
  5a1632:	e8 89 12 3e 00       	call   0x9828c0
  5a163e:	e8 8d bc fd ff       	call   0x57d2d0

  5c2746:	68 d3 0f 00 00       	push   0xfd3
  5c274b:	e8 80 64 fc ff       	call   0x588bd0
  5c2750:	e8 6b 01 3c 00       	call   0x9828c0
  5c275c:	e8 6f ab fb ff       	call   0x57d2d0

  5d40e2:	68 d3 0f 00 00       	push   0xfd3
  5d40e7:	e8 e4 4a fb ff       	call   0x588bd0
  5d40ec:	e8 cf e7 3a 00       	call   0x9828c0
  5d40f5:	e8 d6 91 fa ff       	call   0x57d2d0

  5d75b2:	68 d3 0f 00 00       	push   0xfd3
  5d75b7:	e8 14 16 fb ff       	call   0x588bd0
  5d75bc:	e8 ff b2 3a 00       	call   0x9828c0
  5d75c5:	e8 06 5d fa ff       	call   0x57d2d0
```

これら 5 箇所はいずれも `0xFD3`（と隣の `0xFD4`）を UI オブジェクトの `+0x14` へ落とす経路で、`0x57D2D0` が 1..3 の外を 0 に丸める。
`0x576A30` の表へ直接届く `0x592445`–`0x59247F` だけがこのクランプを経由しない。

結論（命令で確認）: 表引き経路にクランプもフォールバックも無い。範囲外はそのまま添字になり、`.data` 上の隣接グローバルを読む（低アドレス側）／表の後続を読む（高アドレス側）。
表の外は `.data` ページ内なので即時フォルトはせず、**得たポインタ（多くは 0）を後で参照した時点で落ちる**。
具体例: `font = 0` → `f2i(-1.0) = -1` → `[table-4] = ds:0xB3A6B8`（`.data` 未初期化域 = 0）→ NULL。
`font = 6` → 添字 5 → `ds:0xB3A6D0` 付近（0）→ NULL。`0 < font < 2` は `f2i` が 0 方向へ丸めるため添字 0（フォント 1）になる。

### D-5 件数（データ側）

| 対象 | 件数 | 根拠 |
|---|---|---|
| フォント表 | 5 | 5 回の確保＋挿入（`0x576445`–`0x576553`）、構築ループ `0x576B94 cmp esi,0x5`、破棄ループ `0x576598 cmp esi,0x5` |
| フォント定義（データ） | 5 | `ds:0xB12E1C/24/2C/34/3C` の 5 ポインタ = `Data\Fonts\Kingthings_Regular.fnt` / `Kingthings_Shadowed.fnt` / `Tahoma_Bold_Small.fnt` / `Daedric_Font.fnt` / `Handwritten.fnt`、各 `+4` に `sFontFile_1:Fonts`〜`sFontFile_5:Fonts`（exe の `.rdata` を直接読んで確認） |
| グリフ | 256 | `0x3928 = 0x128 + 256*0x38`、添字は byte（`0x575A65 cmp ecx,0x100; jle`、超過は 0） |
| テクスチャページ | 最大 8 | `0x574895 mov eax,[ecx+4]; cmp eax,8; jle`、超過文字列 `Too many font textures for %s. Max textures is %d yours has %d.`、配列は `0x0C` の 8×4B |
| 既定フォント番号 | 3 | `ds:0xB12DB4` のファイル初期値 `03 00 00 00`（`.data` 生データ） |

---

## 判定

- 条件1 D-1（引数 0 / 戻り値は 0x18 B 構造体へのポインタ / `ret` 実バイト）: PASS（`c3`×2、`push 0x18`→`0x401F00`→`0x576420` の順を確認）
- 条件2 D-2（`font-1` の適用箇所とストライド）: PASS（6 箇所の添字計算、SIB scale=4、エントリ `0x3C` / FontData `0x3928` / グリフ `0x38`）
- 条件3 D-3（フィールド表）: PASS（`+0x00`/`+0x38` は確定、`0xB24`/`0xB30` は FontData 相対かつ `-` グリフの `+0x24`/`+0x30` と確定、`+0x158 = entry(0)+0x30` を確定、`+0x850` を行高／縦カーソル初期値として確定。`+0x28`/`+0x2C`/`+0x34` は [未確定]）
- 条件4 D-4（範囲外挙動）: PASS（否定 = クランプ・フォールバック無し。範囲チェック命令は表引き直前に存在しない）
- 条件5 D-5（件数）: PASS（表 5、グリフ 256、ページ 8、既定 3）
- 移植要件（4 行）
  - 表の引き方: `t = 0x576A30(); slot = f2i(fontSetting - 1.0); f = t->ptr[slot];`（`fontSetting` は 0xFD3 の float、既定 3）
  - 範囲外時の代替: 原作は代替なし（未定義アクセス）。移植では `slot` を 0..4 にクランプするか、原作どおり「未定義」として扱う。クランプを採るなら既存実装 `0x57D2D0`（`idx = (v-1 <= 2) ? v-1 : 0`）と同じ形にする
  - フォント未指定時: getter `0x588BD0` は未登録 ID に `0.0f` を返すため `slot = -1` になる。移植では既定 3（`ds:0xB12DB4` の初期値）へフォールバックするのが安全（原作は未定義）
  - 行高（縦）: `lineH = f2i(FontData->[0x850])`、改行の y 歩進は `nextY = f2i([esp+0x14] + FontData->[0x00])`（`0x574ABA` / `0x574BC4`）。`0x850` は `glyph[0x20]+0x28` と同アドレス

---

## 陰性対照

- 範囲チェックの「有る」例が同バイナリに存在する: `0x57D2D0` は `8d 50 ff lea edx,[eax-1]; 83 fa 02 cmp edx,0x2; 77 09 ja` で `+0x14` を 0..2 にクランプする。同じ検査が表引き経路（`0x59246D`–`0x59247F` ほか）に無いことを、この「有る形」との比較で確認した（検査を探し損ねたのではなく、無い）。
- 表の件数側の境界は構築・破棄ループに存在する: `0x576B94 cmp esi,0x5 / jl`、`0x576598 cmp esi,0x5 / jl`。つまり「5」は測れる値で、推測ではない。
- 定数の同定は生バイトで行った: `0xA2F928` = `00 00 00 00 00 00 f0 3f`（1.0）、`0xA6A4B0` = `font`、`0xA6A4A8` = `green`。`0xFD3` の名前が "font" であることは文字列で確認（ID だけからの推測ではない）。
- グリフ 256 の境界もコード側に有る: `0x575A68 81 f9 00 01 00 00 cmp ecx,0x100; 7e 02 jle` / 超過時 `0x575A70 32 c0 xor al,al`。256 という数をサイズ式だけから決めていない。
- ページ上限 8 はエラーメッセージ文字列と `0x574898 cmp eax,8` の両方で一致。

---

## 未確定

- `[font+0x0C]` の 8×4B 配列へのテクスチャハンドル書き込み箇所を特定できていない（構築 `0x5757D7` / 破棄 `0x573EEC` と、上限 8・要素数 8 の一致までは確認）。「テクスチャページ保持域」は [部分確定]。
- `[font+0x34]`（float）の書き込み元。ローダ `0x5744E0` は `+0x2C`/`+0x30`/`+0x38` しか書かない。
- グリフエントリ `+0x28` / `+0x2C` / `+0x34` の個別の意味（x/y の min/max のどれか）は [未確定]。`0x573F10` が `[entry+0x2C]` と `[entry+0x34]` を加算に使うことだけ確認。
- `[FontData+0x00]` を「行高」と呼んでいるが、`0x5745AA` の y 範囲計算と `0x576182` の `fadd` の 2 用途のみ確認。単位（ピクセル）は [未確定]。
- `ds:0xB12DB4`（既定 3 の int）への書き込みは `.text` に直接現れない（`0xA242B0` でアドレスを登録し、`0x65C620` で解除するのみ）。登録経由の書き手が値をクランプするかは [未確定]。
- `0x9828C0` の丸めは FPU 制御ワード依存（`cvttsd2si` と `fistp` の 2 経路）。整数値の `font` では差が出ないが、非整数のときに「0 方向」か「最近接」かは [部分確定]。

---

## 来歴

- 2026-12-08 レーンC（v724）: `0x576A30` を探索。当初仮説「0x576A30 自身が `font-1` を計算して表を引く」は否定（`0x576A30` は引数 0 の遅延 singleton getter で、引き算は各消費者が行う）。`font-1` は 5 箇所（`0x407C55` / `0x571ABF` / `0x57243F` / `0x5828AD` / `0x59246D`）で確認。クランプ済みの別経路 `0x57DE2D`（`[obj+0x14]`）を加えると 6 箇所。
- 追加指示（B-2 接続）を受けて、`[font+0x00]` が行高ではなく WORD 状態であること、行高は `[ [font+0x38] + 0x00 ]`、`0xB24`/`0xB30` は FontData 相対でハイフン（0x2D）グリフの `+0x24`/`+0x30` であることを訂正として記録。
- 追加指示（B-3 接続）を受けて、`[FontData+0x850]` を「行高／縦カーソル初期値」として D-3 に追加。`0x850 = entry(0x20=space)+0x28`、writer `0x5747AA`、reader `0x574AA8`→f2i `0x574ABA`、`0x5758FF`、`0x575BA9`→f2i `0x575BBF`（参照のみ）、`0x576325`→f2i `0x576334`。横＝`entry+0x30 + entry+0x24`（B-2）と並ぶ縦フィールドとして接続。
- 台帳追記用: `v724 laneC | 0x576A30=font-table lazy singleton(void*, ret c3 x2, 0x18B, ctor 0x576420) | table=5 x ptr(4B) | idx=f2i(0xFD3-1.0) f2i@0x9828C0 | no bounds check (OOB) | fontobj 0x3C, FontData 0x3928=0x128+256*0x38, glyph 0x38 | adv=entry+0x30+entry+0x24, lineH=FontData+0x850(=glyph[0x20]+0x28), [0xB24/0xB30]=entry('-')+0x24/+0x30 | default font=3`
