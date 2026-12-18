id: v763
title: v763 — `+0x54`（local translate x）2 系統の書込み順: `0x57E7C0`（入力）と tile render（`0x592755`）の前後確定
claim: 判定語: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0x57E7C0, 0x58E870, 0x58FBA0, 0x57F170, 0x5821F0, 0x592390, 0x592755, 0x579ec4, 0x579f39, 0x582360, 0x40fda0, 0x579CF0
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x54, status: hypothesis, text: "# v763 — `+0x54`（local translate x）2 系統の書込み順: `0x57E7C0`（入力）と tile render（`0x592755`）の前後確定"}
  - {target: 0x57E7C0, status: hypothesis, text: "- 対象: `0x57E7C0`（入力 x/z 更新、`+0x54`/`+0x58`/`+0x5c` 書込み）、`FUN_00592390`（TileText vt slot[2]）、`0x579CF0`（menu-mode do-while）、`0x5821F0`、`0x57F170`、`0x58FBA0`（tile 木描画 R）、`0x58E870`。"}
  - {target: 0x400000, status: hypothesis, text: "- 環境: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase 0x400000（先頭で再確認）。"}
  - {target: 0x57E7C0, status: hypothesis, text: "### 1. `0x57E7C0` の呼び出し元は 3 件（objdump 全域 grep `call 0x57e7c0`）"}
  - {target: 0x57e7c0, status: hypothesis, text: "548862:  5799aa: e8 11 4e 00 00   call 0x57e7c0   ; FUN_579970 内"}
  - {target: 0x57e7c0, status: hypothesis, text: "560806:  582100: e8 bb c6 ff ff   call 0x57e7c0   ; FUN_581CC0 内"}
  - {target: 0x57e7c0, status: hypothesis, text: "560988:  582360: e8 5b c4 ff ff   call 0x57e7c0   ; FUN_5821F0 内"}
  - {target: 0x57E956, status: hypothesis, text: "- `0x57E956` の直前は `0x57E953` の `add eax,0x54`（生バイト `83 c0 54`）。`[確定(命令)]`"}
  - {target: 0xa6aec4, status: hypothesis, text: "vtable 0xa6aec4 (magic \"TEXT\"): slot0=0x58ff30 slot1=0x592250 slot2=0x592390 slot3=0x58fe30 ..."}
  - {target: 0xa69110, status: hypothesis, text: "vtable 0xa69110 (magic \"IMGE\"): slot0=0x581980 slot1=0x590f80 slot2=0x591600 slot3=0x5818d0 ..."}
  - {target: 0xa690e8, status: hypothesis, text: "- 基底 vtable `0xa690e8`（magic \"TILE\"）の slot2 = `0x6f7070` = `xor eax,eax; ret`（no-op）。→ slot2 は派生クラスが上書きする per-tile の処理。`[確定(命令)]`"}
  - {target: 0xa6aec4, status: hypothesis, text: "- `0xa6aec4` slot2 = `0x592390`（本便で `.rdata` から再確認）。`[確定(命令)]`"}
  - {target: 0x579CF0, status: hypothesis, text: "### 3. `0x579CF0` の do-while と本体内の call 順（生バイト）"}
  - {target: 0x579E00, status: hypothesis, text: "- ループ上端 `0x579E00`（`549271: 579e00: 33 c0  xor eax,eax`）、後端 `0x579F6C`（`549398: 579f6c: 0f 84 8e fe ff ff  je 0x579e00`）。`[確定(命令)]`"}
  - {target: 0x4046a0, status: hypothesis, text: "549305: 579e51: e8 ...        call 0x4046a0"}
  - {target: 0x582160, status: hypothesis, text: "549309: 579e5f: e8 ...        call 0x582160   ; menu singleton getter"}
  - {target: 0x583e60, status: hypothesis, text: "549324: 579e8f: e8 ...        call 0x583e60   ; (A) menu 状態遷移/refresh"}
  - {target: 0x5821f0, status: hypothesis, text: "549342: 579ec4: e8 27 83 00 00  call 0x5821f0  ; (B) ★更新（内 0x582360→0x57e7c0）"}
  - {target: 0x583f40, status: hypothesis, text: "549360: 579ef9: e8 ...        call 0x583f40"}
  - {target: 0x57f170, status: hypothesis, text: "549382: 579f39: e8 32 52 00 00  call 0x57f170  ; (C) ★render（内 0x57f36f→R）"}
  - {target: 0x40fda0, status: hypothesis, text: "549395: 579f60: e8 ...        call 0x40fda0"}
  - {target: 0x579e00, status: hypothesis, text: "549398: 579f6c: je 0x579e00"}
  - {target: 0x579ec4, status: hypothesis, text: "- 本体後半は **更新 (B) `0x579ec4` → render (C) `0x579f39`** の順。`[確定(命令)]`"}
  - {target: 0x5821F0, status: hypothesis, text: "### 4. (B) 更新の経路（`0x5821F0` → `0x57E7C0`）"}
  - {target: 0x58E870, status: hypothesis, text: "- `FUN_5821F0` は menu 状態 (`[esi+8]`) が `1` の枝で `0x58E870` を、`2`/`5` の枝（`0x582326`〜）で入力更新を呼ぶ。`2`/`5` 枝で:"}
  - {target: 0x57e7c0, status: hypothesis, text: "560988: 582360: e8 5b c4 ff ff   call 0x57e7c0   ; 入力 x/z 更新"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `0x57E7C0` は `0x57E956`（`+0x54`=`[esp+0x2c]`=x）を書く。`[確定(命令)]`（v744/v735）"}
  - {target: 0x57F170, status: hypothesis, text: "### 5. (C) render の経路（`0x57F170` → R `0x58FBA0` → `0x58E870` → vt slot2 `0x592390` → `0x592755`）"}
  - {target: 0x58fba0, status: hypothesis, text: "556947: 57f36f: e8 2c 08 01 00   call 0x58fba0   ; R = tile 木描画"}
  - {target: 0x5903e0, status: hypothesis, text: "556949: 57f376: e8 65 10 01 00   call 0x5903e0   ; menu render（内 0x5903f8 でも R を呼ぶ）"}
  - {target: 0x58e870, status: hypothesis, text: "579431: 58fc3e: e8 2d ec ff ff   call 0x58e870   ; R 内: 1 tile を render（子 [edi+0x34] を再帰）"}
  - {target: 0x8, status: hypothesis, text: "577997: 58e93c: 8b 42 08         mov  eax,[edx+0x8]   ; vt[2]"}
  - {target: 0x58E870, status: hypothesis, text: "- `0x58E870` は `ecx`=tile を trait getter（`0x588bd0`, trait `0xfa4`/`0xfa1`）と `[tile+0x24]`（node）で扱う **tile メソッド**。`[確定(命令)]`"}
  - {target: 0x58FBA0, status: hypothesis, text: "- `0x58FBA0`（R）は `0x58FC3E` で 1 tile を render した後、子リスト `[edi+0x34]` を辿り `0x58FD30: call 0x58fba0` で自身を再帰。→ menu の root tile（`[menu+0x68]`）から木全体を render する。`[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "### 6. `+0x54` への書込み 2 site（生バイト）"}
  - {target: 0x54, status: hypothesis, text: "入力 x 系統:  556098: 57e953: 83 c0 54   add  eax,0x54"}
  - {target: 0x54, status: hypothesis, text: "556099: 57e956: 89 08      mov  DWORD PTR [eax],ecx   ; +0x54 ← x"}
  - {target: 0x2c, status: hypothesis, text: "（ecx=[esp+0x2c]=x、edx=[esp+0x30]=depth×-0.008、edi=[esp+0x34]=z）"}
  - {target: 0x54, status: hypothesis, text: "layout 系統:  583310: 592755: 89 4f 54   mov  DWORD PTR [edi+0x54],ecx ; +0x54 ← x（render 内 [esp+0x64]）"}
  - {target: 0x1c, status: hypothesis, text: "- 両者は同一オブジェクトの同一欄（`[esi+0x1c]+0x24` の `+0x54` = NiAVObject m_localTranslate.x）。`[部分確定]`（v735/v744）"}
  - {target: 0x57E7C0, status: hypothesis, text: "- **前後断定**: `0x57E7C0`（入力更新）は tile render（vt slot2 `0x592390` 内 `0x592755`）より **前** に走る。do-while 本体で **更新 `0x579EC4`（call `0x5821F0`）→ render `0x579F39`（call `0x57F170`→R→`0x58E870`→slot2）** の順だから。→ **`fld [esp+0x64]`（layout）が最終値になり、layout が勝つ**（parallax は layout に上書きされる）。`[確定(命令)]`（同一フレームで両 writer が走る前提下）"}
  - {target: 0x57E7C0, status: hypothesis, text: "- **port 更新順（1 行）**: 「入力 x を translate に書く `0x57E7C0`」を先に適用し、その後に「layout 由来の x を translate に書く tile render `0x592755`（`fld [esp+0x64]`）」を適用する（render を最後の writer にする）。`[確定(命令)]`"}
  - {target: 0x57E7C0, status: hypothesis, text: "| `0x57E7C0` と tile render の前後 | 更新（`0x579EC4`）が render（`0x579F39`）より前 | `[確定(命令)]` |"}
  - {target: 0x54, status: hypothesis, text: "| 最終値に勝つ系統 | **layout**（render が最後に `+0x54` を上書き） | `[確定(命令)]` |"}
  - {target: 0x54, status: hypothesis, text: "| `+0x54` 書込み 2 site | 入力: `57e956: 89 08`（直前 `57e953: 83 c0 54`）／layout: `592755: 89 4f 54` | `[確定(命令)]` |"}
  - {target: 0x5821f0, status: hypothesis, text: "549342: 579ec4: e8 27 83 00 00   call 0x5821f0   ; 更新（内 0x582360→0x57e7c0）"}
  - {target: 0x57f170, status: hypothesis, text: "549382: 579f39: e8 32 52 00 00   call 0x57f170   ; render（内 0x57f36f→0x58fba0→0x58e870→slot2）"}
  - {target: 0x579EC4, status: hypothesis, text: "→ アドレス順 `0x579EC4 < 0x579F39`、本体フローもこの順（間にループバック無し）。`[確定(命令)]`"}
  - {target: 0x592390, status: hypothesis, text: "- render 経路が tile slot2 に到達することの陰性: `0x592390` への直接 `call` は `.text` に **0 件**（grep `call 0x592390` 空）→ vtable slot2 経由のみで、その caller は `0x58E870`（`0x58E93C: call [edx+8]`）。`0x590810`（`[ebx+0xb0]` 子配列を辿る関数）は NiNode 子の slot2 を呼ぶ別系で、tile 木描画 R（`0x58FBA0`）は `0x58E870` を呼ぶ側。混同しない。`[確定(命令)]`"}
  - {target: 0x5821F0, status: hypothesis, text: "- (B) `0x5821F0` の `0x57E7C0` 呼び出し（`0x582360`）は状態 `2`/`5` 枝、render (C) `0x57F170` は状態に依らず呼ばれる（`0x579F20 call 0x40fda0` の真偽のみ条件）。両者が同一フレームで走る状態遷移の具体値（`[esi+8]` の `2`/`5` と `0x40fda0` の戻り）は未確定。"}
  - {target: 0x592755, status: hypothesis, text: "- `0x592755` の供給元 `[esp+0x64]` が trait `0xFAD`（layout x）そのものか（v735 は render ローカル A と記す）。`[esp+0x64]` の絶対番地 E−0x5C の供給元（trait `0xFAD` 経由か）は未読。"}
  - {target: 0x1c, status: hypothesis, text: "- `[esi+8]`（menu 状態）／`[menu+0x1c]`（`0x57E7C0` が回す tile）と `[menu+0x68]`（render が回す root tile）が同一 tile か。本便は「同一フィールド `+0x54`」前提（依頼条件）で判定。"}
  - {target: 0x58E870, status: hypothesis, text: "- `0x58E870` の slot2 呼び出し（`0x58E93C`）は `test BYTE [esi+0x2c],0x2`（`0x58E906`）で gate される。tile ごとにこの bit が立つ条件（layout 適用の有無）は未確定。"}
  - {target: 0x54, status: hypothesis, text: "- v735: `+0x54`(x)/`+0x58`(depth)/`+0x5c`(y) 三欄、layout site `0x592755`、`[esp+0x64]`。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- v744: `0x57E7C0` の `+0x54`←x、`+0x58`←depth×-0.008、`+0x5c`←z 由来（store `0x57E956/958/95B`）。"}
  - {target: 0x5c, status: hypothesis, text: "- v746: `+0x5c` の自己参照供給・第 1 fidiv dead。"}
  - {target: 0x5c, status: hypothesis, text: "- v762: `+0x5c` clamp 境界。"}
  - {target: 0x579EC4, status: hypothesis, text: "- **本便: 前後断定 = 更新（`0x579EC4` call `0x5821F0` → `0x57E7C0` @`0x582360`）→ render（`0x579F39` call `0x57F170` → R `0x58FBA0` @`0x57F36F` → `0x58E870` @`0x58FC3E` → tile vt slot2 `0x592390` @`0x58E941` → `+0x54` @`0x592755`）。→ layout 勝ち。`+0x54` 書込み 2 site 生バイト確定。**"}
  - {target: 0x579cf0, status: hypothesis, text: "- 再生成: `/mnt/d/re/objdump_text.txt`、索引 `/mnt/d/re/addr_index.tsv`（`0x579cf0`→549188 / `0x5821f0`→560895 / `0x57f170`→556794 / `0x58fba0`→579383 / `0x58e870`→577926 / `0x592390`→583016 / `0x57e7c0`→555978）。"}
値表: claims.tsv#42242-42300, targets.tsv

# v763 — `+0x54`（local translate x）2 系統の書込み順: `0x57E7C0`（入力）と tile render（`0x592755`）の前後確定

- 対象: `0x57E7C0`（入力 x/z 更新、`+0x54`/`+0x58`/`+0x5c` 書込み）、`FUN_00592390`（TileText vt slot[2]）、`0x579CF0`（menu-mode do-while）、`0x5821F0`、`0x57F170`、`0x58FBA0`（tile 木描画 R）、`0x58E870`。
- 手段: `/mnt/d/re/objdump_text.txt` 実読 ＋ `/mnt/d/re/addr_index.tsv`（VA→行）。vtable は `/mnt/d/re/Oblivion.exe` の PE セクションから直接 read（`resolve_data` は import root 外で不可）。
- 環境: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase 0x400000（先頭で再確認）。
- 判定語: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 1. `0x57E7C0` の呼び出し元は 3 件（objdump 全域 grep `call 0x57e7c0`）

```
548862:  5799aa: e8 11 4e 00 00   call 0x57e7c0   ; FUN_579970 内
560806:  582100: e8 bb c6 ff ff   call 0x57e7c0   ; FUN_581CC0 内
560988:  582360: e8 5b c4 ff ff   call 0x57e7c0   ; FUN_5821F0 内
```

- `0x57E956` の直前は `0x57E953` の `add eax,0x54`（生バイト `83 c0 54`）。`[確定(命令)]`

### 2. TileText / TileImage の vtable slot[2]（`.rdata` 直読）

```
vtable 0xa6aec4 (magic "TEXT"): slot0=0x58ff30 slot1=0x592250 slot2=0x592390 slot3=0x58fe30 ...
vtable 0xa69110 (magic "IMGE"): slot0=0x581980 slot1=0x590f80 slot2=0x591600 slot3=0x5818d0 ...
```

- 基底 vtable `0xa690e8`（magic "TILE"）の slot2 = `0x6f7070` = `xor eax,eax; ret`（no-op）。→ slot2 は派生クラスが上書きする per-tile の処理。`[確定(命令)]`
- `0xa6aec4` slot2 = `0x592390`（本便で `.rdata` から再確認）。`[確定(命令)]`

### 3. `0x579CF0` の do-while と本体内の call 順（生バイト）

- ループ上端 `0x579E00`（`549271: 579e00: 33 c0  xor eax,eax`）、後端 `0x579F6C`（`549398: 579f6c: 0f 84 8e fe ff ff  je 0x579e00`）。`[確定(命令)]`
- 本体の call（アドレス昇順）:

```
549271: 579e00: ...                       ; ループ上端（DInput 関数ポインタ で入力 pump）
549305: 579e51: e8 ...        call 0x4046a0
549309: 579e5f: e8 ...        call 0x582160   ; menu singleton getter
549324: 579e8f: e8 ...        call 0x583e60   ; (A) menu 状態遷移/refresh
549342: 579ec4: e8 27 83 00 00  call 0x5821f0  ; (B) ★更新（内 0x582360→0x57e7c0）
549360: 579ef9: e8 ...        call 0x583f40
549382: 579f39: e8 32 52 00 00  call 0x57f170  ; (C) ★render（内 0x57f36f→R）
549395: 579f60: e8 ...        call 0x40fda0
549398: 579f6c: je 0x579e00
```

- 本体後半は **更新 (B) `0x579ec4` → render (C) `0x579f39`** の順。`[確定(命令)]`

### 4. (B) 更新の経路（`0x5821F0` → `0x57E7C0`）

- `FUN_5821F0` は menu 状態 (`[esi+8]`) が `1` の枝で `0x58E870` を、`2`/`5` の枝（`0x582326`〜）で入力更新を呼ぶ。`2`/`5` 枝で:

```
560988: 582360: e8 5b c4 ff ff   call 0x57e7c0   ; 入力 x/z 更新
```

- `0x57E7C0` は `0x57E956`（`+0x54`=`[esp+0x2c]`=x）を書く。`[確定(命令)]`（v744/v735）

### 5. (C) render の経路（`0x57F170` → R `0x58FBA0` → `0x58E870` → vt slot2 `0x592390` → `0x592755`）

```
556947: 57f36f: e8 2c 08 01 00   call 0x58fba0   ; R = tile 木描画
556949: 57f376: e8 65 10 01 00   call 0x5903e0   ; menu render（内 0x5903f8 でも R を呼ぶ）
579431: 58fc3e: e8 2d ec ff ff   call 0x58e870   ; R 内: 1 tile を render（子 [edi+0x34] を再帰）
577996: 58e93a: 8b 16            mov  edx,[esi]
577997: 58e93c: 8b 42 08         mov  eax,[edx+0x8]   ; vt[2]
577999: 58e941: ff d0            call eax             ; tile vt slot2
```

- `0x58E870` は `ecx`=tile を trait getter（`0x588bd0`, trait `0xfa4`/`0xfa1`）と `[tile+0x24]`（node）で扱う **tile メソッド**。`[確定(命令)]`
- `0x58FBA0`（R）は `0x58FC3E` で 1 tile を render した後、子リスト `[edi+0x34]` を辿り `0x58FD30: call 0x58fba0` で自身を再帰。→ menu の root tile（`[menu+0x68]`）から木全体を render する。`[確定(命令)]`

### 6. `+0x54` への書込み 2 site（生バイト）

```
入力 x 系統:  556098: 57e953: 83 c0 54   add  eax,0x54
             556099: 57e956: 89 08      mov  DWORD PTR [eax],ecx   ; +0x54 ← x
             （ecx=[esp+0x2c]=x、edx=[esp+0x30]=depth×-0.008、edi=[esp+0x34]=z）

layout 系統:  583310: 592755: 89 4f 54   mov  DWORD PTR [edi+0x54],ecx ; +0x54 ← x（render 内 [esp+0x64]）
```

- 両者は同一オブジェクトの同一欄（`[esi+0x1c]+0x24` の `+0x54` = NiAVObject m_localTranslate.x）。`[部分確定]`（v735/v744）

---

## 判定

- **前後断定**: `0x57E7C0`（入力更新）は tile render（vt slot2 `0x592390` 内 `0x592755`）より **前** に走る。do-while 本体で **更新 `0x579EC4`（call `0x5821F0`）→ render `0x579F39`（call `0x57F170`→R→`0x58E870`→slot2）** の順だから。→ **`fld [esp+0x64]`（layout）が最終値になり、layout が勝つ**（parallax は layout に上書きされる）。`[確定(命令)]`（同一フレームで両 writer が走る前提下）
- **port 更新順（1 行）**: 「入力 x を translate に書く `0x57E7C0`」を先に適用し、その後に「layout 由来の x を translate に書く tile render `0x592755`（`fld [esp+0x64]`）」を適用する（render を最後の writer にする）。`[確定(命令)]`

| 問 | 答え | ラベル |
|---|---|---|
| `0x57E7C0` と tile render の前後 | 更新（`0x579EC4`）が render（`0x579F39`）より前 | `[確定(命令)]` |
| 最終値に勝つ系統 | **layout**（render が最後に `+0x54` を上書き） | `[確定(命令)]` |
| `+0x54` 書込み 2 site | 入力: `57e956: 89 08`（直前 `57e953: 83 c0 54`）／layout: `592755: 89 4f 54` | `[確定(命令)]` |

---

## 陰性対照

- 「更新が render より前」の陰性（かつ本便の証拠そのもの）: do-while 本体で更新 call が render call より **先** に現れる生バイトを並べる。

```
549342: 579ec4: e8 27 83 00 00   call 0x5821f0   ; 更新（内 0x582360→0x57e7c0）
549382: 579f39: e8 32 52 00 00   call 0x57f170   ; render（内 0x57f36f→0x58fba0→0x58e870→slot2）
```

  → アドレス順 `0x579EC4 < 0x579F39`、本体フローもこの順（間にループバック無し）。`[確定(命令)]`
- render 経路が tile slot2 に到達することの陰性: `0x592390` への直接 `call` は `.text` に **0 件**（grep `call 0x592390` 空）→ vtable slot2 経由のみで、その caller は `0x58E870`（`0x58E93C: call [edx+8]`）。`0x590810`（`[ebx+0xb0]` 子配列を辿る関数）は NiNode 子の slot2 を呼ぶ別系で、tile 木描画 R（`0x58FBA0`）は `0x58E870` を呼ぶ側。混同しない。`[確定(命令)]`

---

## 未確認

- (B) `0x5821F0` の `0x57E7C0` 呼び出し（`0x582360`）は状態 `2`/`5` 枝、render (C) `0x57F170` は状態に依らず呼ばれる（`0x579F20 call 0x40fda0` の真偽のみ条件）。両者が同一フレームで走る状態遷移の具体値（`[esi+8]` の `2`/`5` と `0x40fda0` の戻り）は未確定。
- `0x592755` の供給元 `[esp+0x64]` が trait `0xFAD`（layout x）そのものか（v735 は render ローカル A と記す）。`[esp+0x64]` の絶対番地 E−0x5C の供給元（trait `0xFAD` 経由か）は未読。
- `[esi+8]`（menu 状態）／`[menu+0x1c]`（`0x57E7C0` が回す tile）と `[menu+0x68]`（render が回す root tile）が同一 tile か。本便は「同一フィールド `+0x54`」前提（依頼条件）で判定。
- `0x58E870` の slot2 呼び出し（`0x58E93C`）は `test BYTE [esi+0x2c],0x2`（`0x58E906`）で gate される。tile ごとにこの bit が立つ条件（layout 適用の有無）は未確定。

---

## 来歴

- v735: `+0x54`(x)/`+0x58`(depth)/`+0x5c`(y) 三欄、layout site `0x592755`、`[esp+0x64]`。
- v744: `0x57E7C0` の `+0x54`←x、`+0x58`←depth×-0.008、`+0x5c`←z 由来（store `0x57E956/958/95B`）。
- v746: `+0x5c` の自己参照供給・第 1 fidiv dead。
- v762: `+0x5c` clamp 境界。
- **本便: 前後断定 = 更新（`0x579EC4` call `0x5821F0` → `0x57E7C0` @`0x582360`）→ render（`0x579F39` call `0x57F170` → R `0x58FBA0` @`0x57F36F` → `0x58E870` @`0x58FC3E` → tile vt slot2 `0x592390` @`0x58E941` → `+0x54` @`0x592755`）。→ layout 勝ち。`+0x54` 書込み 2 site 生バイト確定。**
- 再生成: `/mnt/d/re/objdump_text.txt`、索引 `/mnt/d/re/addr_index.tsv`（`0x579cf0`→549188 / `0x5821f0`→560895 / `0x57f170`→556794 / `0x58fba0`→579383 / `0x58e870`→577926 / `0x592390`→583016 / `0x57e7c0`→555978）。
