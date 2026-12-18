id: v042
title: V42: DAT_00b42f48 レジスタ経由の閾値16件の特定・解読
claim: V42: DAT_00b42f48 レジスタ経由の閾値16件の特定・解読
status: confirmed
kind: 確定
targets: 0xb42f48, 0x406AB8, 0x406B0B, 0x40CC2E, 0x40CD08, 0x504560, 0x510255, 0x5102FB, 0x7C3290, 0x7E8372, 0x7E8399, 0x7E8651
evidence: 本文参照
created: 2026-10-24
split: none
claims:
  - {target: -, status: hypothesis, text: "| ① | bytes@0x504050 (file 0x103450) | `518b4c24188b5424` | 同左 | **PASS** |"}
  - {target: -, status: hypothesis, text: "| ② | bytes@0x4FB580 (file 0x0FA980) | `578b7908` | 同左 | **PASS** |"}
  - {target: -, status: hypothesis, text: "| ③ | string@0xA7035C (file 0x66F55C) | `.\\AI\\CombatController.cpp` | 同左 | **PASS** |"}
  - {target: -, status: hypothesis, text: "| ④ | opid 0x0015 impl | table 0xB0AF48/stride 0x28、entry#21 @0xB0B290、opid(+0x08)=0x15 → impl(+0x18)=`0x504560` | `0x504560` | **PASS** |"}
  - {target: -, status: hypothesis, text: "1. **V40 のリストを実読み**: `tmp\\re\\v040_shader_level.md` §4.3 末尾に「レジスタ閾値比較（16件）」が明示されていた（0x406B0B(edi) … 0x80D7D4(edi) の16 VA）。§7-2 で「閾値は直前24byte に即値がなく解決不能」と記載。"}
  - {target: -, status: hypothesis, text: "2. **実命令 VA の補正**: V40 の VA は生スキャンのバイト列 `48 2F B4 00`（disp32）位置。capstone 再デコードで実 cmp 命令 VA を確定（`cmp dword [0xb42f48], reg` = `39 /r + disp32` のため V40 VA − 2 が命令開始。ただし 0x5102FB のみ V40 VA が命令開始と一致）。"}
  - {target: -, status: hypothesis, text: "3. **capstone で各サイト前後 10〜40 命令をデコード**し、(a) 命令形式（`cmp [0xb42f48], reg` + jl/setl/je）、(b) 閾値レジスタのロード位置を特定。V40 が「直前24byte」で断念したが、実際は **10〜59 命令前**の `mov reg, imm` / `xor reg,reg` に遡れば全件解決した。"}
  - {target: -, status: hypothesis, text: "比較は全件 `cmp dword ptr [0xB42F48], reg` 形式（level 減算側がメモリ、閾値側がレジスタ）。"}
  - {target: -, status: hypothesis, text: "| 1 | 0x406B09 (0x406B0B) | FUN_00406950 | `mov edi,2`@0x406AB8 → … → `cmp [b42f48],edi; jl` | 即値ロード（13命令前、途中 edi 変更なし） | **2** | level<2 | **≤1系**（DAT<2） |"}
  - {target: -, status: hypothesis, text: "| 2 | 0x40CD08 (0x40CD0A) | FUN_004073d0 | `mov esi,2`@0x40CC2E → … → `cmp [b42f48],esi; jl` | 即値ロード（59命令前、call 5回挟むが esi callee-saved） | **2** | level<2 | **≤1系**（L8240 `DAT<2` 補強） |"}
  - {target: -, status: hypothesis, text: "| 3 | 0x510288 (0x51028A) | FUN_0050ff70 | `mov esi,2`@0x510255 → `xor eax,eax; cmp; setl al; sub eax,1; and eax,0x20; or ax,0xF` | 即値ロード（33命令前） | **2** | (level<2) | **定数選択習語**（flags=(level<2)?0x0F:0x2F） |"}
  - {target: -, status: hypothesis, text: "| 4 | 0x5102FB (同左) | FUN_0050ff70 | `xor ecx,ecx; cmp [b42f48],esi; setl cl; sub ecx,ebx; and ecx,0x20; or cx,0xF` | #3 と**同一ロード共有**（esi は関数先頭で2、以降不変） | **2** | (level<2) | **定数選択習語**（同習語・ecx経路） |"}
  - {target: -, status: hypothesis, text: "| 5 | 0x51043D (同左) | FUN_0050ff70 | `cmp [b42f48],esi; jl` → level>=2 で `or ebx,0x20` → `[b42f40]=flags` | #3 と同一ロード共有 | **2** | level<2 | **≤1系**（bit5(0x20) 判定を含む） |"}
  - {target: -, status: hypothesis, text: "| 6 | 0x7B2AE4 (0x7B2AE6) | FUN_007b2aa0 | `xor ebp,ebp; cmp [b42f48],ebp; je` | xor ゼロロード直前 | **0** | level==0 | **==0系**（L668975 補強） |"}
  - {target: -, status: hypothesis, text: "| 7 | 0x7C3295 (0x7C3297) | FUN_007c3240 | `mov edi,2`@0x7C3290; `cmp; jl` | 即値ロード（直前1命令） | **2** | level<2 | **≤1系**（level>=2 かつ b43070==0 でシェーダー生成経路） |"}
  - {target: -, status: hypothesis, text: "| 8 | 0x7C3C94 (0x7C3C96) | FUN_007c3c50 | `xor esi,esi; cmp [b42f48],esi; je` | xor ゼロロード直前 | **0** | level==0 | **==0系**（L681204 補強） |"}
  - {target: -, status: hypothesis, text: "| 9 | 0x7E8399 (0x7E839B) | FUN_007e7f70 | `mov ebx,2`@0x7E8372 → push/call → `cmp [b42f48],ebx; jl` | 即値ロード（39命令前、ebx callee-saved） | **2** | level<2 | **≤1系**（jl→0x7E8524 低品質経路） |"}
  - {target: -, status: hypothesis, text: "| 10 | 0x7E8651 (0x7E8653) | FUN_007e7f70 | `cmp [b42f48],ebx; jl` | #9 と**同一ロード共有**（0x7E8399〜0x7E8651 で ebx への書込0件をデコード全範囲で確認） | **2** | level<2 | **≤1系**（jl→0x7E872A） |"}
  - {target: -, status: hypothesis, text: "| 11 | 0x7E91B2 (0x7E91B4) | FUN_007e8e10 | `mov esi,2`@0x7E9199 → test系 → `cmp [b42f48],esi; jl` | 即値ロード（9命令前、callなし） | **2** | level<2 | **≤1系**（jl でフラグ byte=0） |"}
  - {target: -, status: hypothesis, text: "| 12 | 0x7E9214 (0x7E9216) | FUN_007e8e10 | `cmp [b42f48],esi; jl` → level>=2 で `ebp=0x14` | #11 と**同一ロード共有**（call 0x7E6A90 挟むが esi callee-saved、区間で esi 書込0件） | **2** | level<2 | **≤1系**（level>=2 で ebp=0x14、else 0） |"}
  - {target: -, status: hypothesis, text: "| 13 | 0x80B7CE (0x80B7D0) | FUN_0080b7a0 | `mov esi,2`@0x80B7C9; `cmp [b42f48],esi; jl` | 即値ロード（直前3命令） | **2** | level<2 | **≤1系**（jl→0x80BF57 スキップ） |"}
  - {target: -, status: hypothesis, text: "| 14 | 0x80D78D (0x80D78F) | FUN_0080d110 | `mov edi,2`@0x80D788; `cmp [b42f48],edi; jl` | 即値ロード（直前1命令） | **2** | level<2 | **≤1系**（レベルでポインタ切替 [x+0] vs [x+4]） |"}
  - {target: -, status: hypothesis, text: "| 15 | 0x80D7B8 (0x80D7BA) | FUN_0080d110 | `cmp [b42f48],edi; jl` | #14 と**同一ロード共有**（call 0x7AEC60 挟むが edi callee-saved） | **2** | level<2 | **≤1系**（[x+0xC] vs [x+0x18]） |"}
  - {target: -, status: hypothesis, text: "| 16 | 0x80D7D2 (0x80D7D4) | FUN_0080d110 | `cmp [b42f48],edi; jl` | #14 と**同一ロード共有** | **2** | level<2 | **≤1系**（[x+4] vs [x+0x14]） |"}
  - {target: -, status: hypothesis, text: "| **2** | **14** | `mov reg, imm32(2)` 即値ロード | 8箇所（0x406AB8 / 0x40CC2E / 0x510255 / 0x7C3290 / 0x7E8372 / 0x7E9199 / 0x80B7C9 / 0x80D788）を14箇所の cmp が共有 |"}
  - {target: -, status: hypothesis, text: "| **0** | **2** | `xor reg,reg` ゼロロード | 2箇所（0x7B2AE2 / 0x7C3C92、いずれも cmp 直前） |"}
  - {target: -, status: hypothesis, text: "- **定数選択習語（((DAT<2)-1 & MASK)+base）**: 2件（#3,4 — いずれも `(level<2)?0x0F:0x2F` の flags 構築）"}
  - {target: -, status: hypothesis, text: "- #2 の所属関数名 `FUN_004073d0` は Ghidra デコンパイルの境界（L5436 起点）由来。実バイナリで 0x4073d0〜0x40CD73 が1関数かは Ghidra 推定に依存するが、比較文（L8240 `DAT_00b42f48 < 2`）と命令列は完全一致。"}
  - {target: -, status: hypothesis, text: "| **(c) enum 廃止** | **±0件（内包）** | 264参照全消去に含まれる。16件も「レジスタ閾値」であって参照自体は同じ `0xB42F48` disp32 |"}
  - {target: -, status: hypothesis, text: "| 3,4（習語・<2） | 死（0x2F 固定） | 死 | 死 | **生**（0x0F側） |"}
  - {target: -, status: hypothesis, text: "1. **FUN_004073d0 の実関数境界**: デコンパイルは L5436〜L8260+ を1関数とし 0x40CD08 を包含するが、実バイナリの prologue/epilogue 連鎖での境界検証は未実施（比較文の一致で実害なし）。"}
  - {target: -, status: hypothesis, text: "2. **#12 の ebp=0x14 の意味**: level>=2 で ebp=0x14（20）が設定されるが、これがフォーマット数/ループ境界/定数のどれかは FUN_007e8e10 全体解析が未実施のため未確定（閾値解読には無関係）。"}
値表: claims.tsv#1823-1854, targets.tsv

# V42: DAT_00b42f48 レジスタ経由の閾値16件の特定・解読

対象: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe` (v1.2.0416, Steam)
作業dir: `C:\Users\hiroki.kogarumai\Oblivion_Android`
解析: 自前 PE パーサ (struct) + capstone 5.0.7 + Ghidra デコンパイル `docs\Oblivion_decompiled.c`（lowercased 照合）
前作: `tmp\re\v040_shader_level.md`（V40 §4.3末尾 / §7-2 の「未解決16件」を引き継ぎ）
作成日: 2026-10-24 / 新規1ファイル（既存ドキュメント無改変）

---

## 1. セルフテスト 4 件（実測・全 PASS）

| # | 検査 | 実測 | 期待値 | 結果 |
|---|---|---|---|---|
| ① | bytes@0x504050 (file 0x103450) | `518b4c24188b5424` | 同左 | **PASS** |
| ② | bytes@0x4FB580 (file 0x0FA980) | `578b7908` | 同左 | **PASS** |
| ③ | string@0xA7035C (file 0x66F55C) | `.\AI\CombatController.cpp` | 同左 | **PASS** |
| ④ | opid 0x0015 impl | table 0xB0AF48/stride 0x28、entry#21 @0xB0B290、opid(+0x08)=0x15 → impl(+0x18)=`0x504560` | `0x504560` | **PASS** |

---

## 2. 16件の洗い出し方法

1. **V40 のリストを実読み**: `tmp\re\v040_shader_level.md` §4.3 末尾に「レジスタ閾値比較（16件）」が明示されていた（0x406B0B(edi) … 0x80D7D4(edi) の16 VA）。§7-2 で「閾値は直前24byte に即値がなく解決不能」と記載。
2. **実命令 VA の補正**: V40 の VA は生スキャンのバイト列 `48 2F B4 00`（disp32）位置。capstone 再デコードで実 cmp 命令 VA を確定（`cmp dword [0xb42f48], reg` = `39 /r + disp32` のため V40 VA − 2 が命令開始。ただし 0x5102FB のみ V40 VA が命令開始と一致）。
3. **capstone で各サイト前後 10〜40 命令をデコード**し、(a) 命令形式（`cmp [0xb42f48], reg` + jl/setl/je）、(b) 閾値レジスタのロード位置を特定。V40 が「直前24byte」で断念したが、実際は **10〜59 命令前**の `mov reg, imm` / `xor reg,reg` に遡れば全件解決した。
4. **Ghidra デコンパイルで裏付け**: `DAT_00b42f48` を含む 137 行を全走査し、該当関数の行と照合。デコンパイルは `mov reg,2; cmp [mem],reg` を**定数伝播**して `DAT_00b42f48 < 2` / `== 0` の形に簡約済み（アドレスコメント無しのため関数定義行 `void FUN_xxx` から所属を追跡）。
   - 裏付け行: #1→L5139(FUN_00406950)、#2→L8240(FUN_004073d0)、#6→L668975(FUN_007b2aa0)、#8→L681204(FUN_007c3c50)。
   - 残り12件（#3-5, #7, #9-16）の所属関数（FUN_0050ff70 / FUN_007c3240 / FUN_007e7f70 / FUN_007e8e10 / FUN_0080b7a0 / FUN_0080d110）は**未デコンパイル**（DAT_00b42f48 行なし）で、バイナリデコードが一次証拠。

---

## 3. 解読表（16件）

比較は全件 `cmp dword ptr [0xB42F48], reg` 形式（level 減算側がメモリ、閾値側がレジスタ）。

| # | 実cmp VA (V40 VA) | 関数 | 命令列（要約） | 閾値の由来 | 確定値 | 条件 | V40カテゴリへの割当 |
|---|---|---|---|---|---|---|---|
| 1 | 0x406B09 (0x406B0B) | FUN_00406950 | `mov edi,2`@0x406AB8 → … → `cmp [b42f48],edi; jl` | 即値ロード（13命令前、途中 edi 変更なし） | **2** | level<2 | **≤1系**（DAT<2） |
| 2 | 0x40CD08 (0x40CD0A) | FUN_004073d0 | `mov esi,2`@0x40CC2E → … → `cmp [b42f48],esi; jl` | 即値ロード（59命令前、call 5回挟むが esi callee-saved） | **2** | level<2 | **≤1系**（L8240 `DAT<2` 補強） |
| 3 | 0x510288 (0x51028A) | FUN_0050ff70 | `mov esi,2`@0x510255 → `xor eax,eax; cmp; setl al; sub eax,1; and eax,0x20; or ax,0xF` | 即値ロード（33命令前） | **2** | (level<2) | **定数選択習語**（flags=(level<2)?0x0F:0x2F） |
| 4 | 0x5102FB (同左) | FUN_0050ff70 | `xor ecx,ecx; cmp [b42f48],esi; setl cl; sub ecx,ebx; and ecx,0x20; or cx,0xF` | #3 と**同一ロード共有**（esi は関数先頭で2、以降不変） | **2** | (level<2) | **定数選択習語**（同習語・ecx経路） |
| 5 | 0x51043D (同左) | FUN_0050ff70 | `cmp [b42f48],esi; jl` → level>=2 で `or ebx,0x20` → `[b42f40]=flags` | #3 と同一ロード共有 | **2** | level<2 | **≤1系**（bit5(0x20) 判定を含む） |
| 6 | 0x7B2AE4 (0x7B2AE6) | FUN_007b2aa0 | `xor ebp,ebp; cmp [b42f48],ebp; je` | xor ゼロロード直前 | **0** | level==0 | **==0系**（L668975 補強） |
| 7 | 0x7C3295 (0x7C3297) | FUN_007c3240 | `mov edi,2`@0x7C3290; `cmp; jl` | 即値ロード（直前1命令） | **2** | level<2 | **≤1系**（level>=2 かつ b43070==0 でシェーダー生成経路） |
| 8 | 0x7C3C94 (0x7C3C96) | FUN_007c3c50 | `xor esi,esi; cmp [b42f48],esi; je` | xor ゼロロード直前 | **0** | level==0 | **==0系**（L681204 補強） |
| 9 | 0x7E8399 (0x7E839B) | FUN_007e7f70 | `mov ebx,2`@0x7E8372 → push/call → `cmp [b42f48],ebx; jl` | 即値ロード（39命令前、ebx callee-saved） | **2** | level<2 | **≤1系**（jl→0x7E8524 低品質経路） |
| 10 | 0x7E8651 (0x7E8653) | FUN_007e7f70 | `cmp [b42f48],ebx; jl` | #9 と**同一ロード共有**（0x7E8399〜0x7E8651 で ebx への書込0件をデコード全範囲で確認） | **2** | level<2 | **≤1系**（jl→0x7E872A） |
| 11 | 0x7E91B2 (0x7E91B4) | FUN_007e8e10 | `mov esi,2`@0x7E9199 → test系 → `cmp [b42f48],esi; jl` | 即値ロード（9命令前、callなし） | **2** | level<2 | **≤1系**（jl でフラグ byte=0） |
| 12 | 0x7E9214 (0x7E9216) | FUN_007e8e10 | `cmp [b42f48],esi; jl` → level>=2 で `ebp=0x14` | #11 と**同一ロード共有**（call 0x7E6A90 挟むが esi callee-saved、区間で esi 書込0件） | **2** | level<2 | **≤1系**（level>=2 で ebp=0x14、else 0） |
| 13 | 0x80B7CE (0x80B7D0) | FUN_0080b7a0 | `mov esi,2`@0x80B7C9; `cmp [b42f48],esi; jl` | 即値ロード（直前3命令） | **2** | level<2 | **≤1系**（jl→0x80BF57 スキップ） |
| 14 | 0x80D78D (0x80D78F) | FUN_0080d110 | `mov edi,2`@0x80D788; `cmp [b42f48],edi; jl` | 即値ロード（直前1命令） | **2** | level<2 | **≤1系**（レベルでポインタ切替 [x+0] vs [x+4]） |
| 15 | 0x80D7B8 (0x80D7BA) | FUN_0080d110 | `cmp [b42f48],edi; jl` | #14 と**同一ロード共有**（call 0x7AEC60 挟むが edi callee-saved） | **2** | level<2 | **≤1系**（[x+0xC] vs [x+0x18]） |
| 16 | 0x80D7D2 (0x80D7D4) | FUN_0080d110 | `cmp [b42f48],edi; jl` | #14 と**同一ロード共有** | **2** | level<2 | **≤1系**（[x+4] vs [x+0x14]） |

### 3.1 由来分布まとめ

| 閾値 | 件数 | 由来 | ユニークロード |
|---|---|---|---|
| **2** | **14** | `mov reg, imm32(2)` 即値ロード | 8箇所（0x406AB8 / 0x40CC2E / 0x510255 / 0x7C3290 / 0x7E8372 / 0x7E9199 / 0x80B7C9 / 0x80D788）を14箇所の cmp が共有 |
| **0** | **2** | `xor reg,reg` ゼロロード | 2箇所（0x7B2AE2 / 0x7C3C92、いずれも cmp 直前） |
| 引数/スタック/他レジスタ | **0** | — | — |

- V40 が「解決不能（スタック引数/遠距離ロード）」と推測した 2 類型は**実在せず**、全件が即値/xor ロードで解決。
- V40 の「直前24byte」探索では、#1(13命令前=24byte超)・#2(59命令前)・#3/#4/#5(33命令前)・#9/#10(39命令前)・#11/#12(9命令前だが call 域) が取りこぼされた。

### 3.2 V40 カテゴリへの割当内訳

- **≤1系（DAT < 2 / level<=1）**: 12件（#1,2,5,7,9,10,11,12,13,14,15,16）
- **定数選択習語（((DAT<2)-1 & MASK)+base）**: 2件（#3,4 — いずれも `(level<2)?0x0F:0x2F` の flags 構築）
- **==0系（DAT == 0）**: 2件（#6,8）
- 新カテゴリ（呼び出し元依存）: **0件**

> **重要な訂正**: V40 §7-2 は「16件が V40 の定数ベース分類から漏れた」と記載したが、**デコンパイル分類では漏れていない**。デコンパイルは定数伝播済みで、16件は既に「≤1系26 / 習語13 / ==0系6」の内側に数えられていた（§137行照合で確認）。漏れたのは「生スキャンの `cmp [mem], reg` 形式として閾値を特定する段階」のみ。よって V40 ヒストグラム（137件）の件数は変更不要。

---

## 4. 不明件と理由

**0件 / 16件すべて確定**。

残存の留意点（不明ではないが証拠レベルの差）:
- #2 の所属関数名 `FUN_004073d0` は Ghidra デコンパイルの境界（L5436 起点）由来。実バイナリで 0x4073d0〜0x40CD73 が1関数かは Ghidra 推定に依存するが、比較文（L8240 `DAT_00b42f48 < 2`）と命令列は完全一致。
- #10/#12 は「間の call が ebx/esi を保存する」という x86 stdcall/cdecl 呼び出し規約（callee-saved）に依存。区間デコードでレジスタ書込 0 件を実測済み。

---

## 5. V40 の移植3案（a固定 / b GLES caps / c 廃止）への追加影響

前提（V40 §6）: (a) 分岐死 117/137、(b) level2 端末で92件死・level7 端末で91件死、(c) 264参照全消去。今回の16件はデコンパイル分類では既にこれらのカウントに**内包**されていた。

| 案 | 追加影響 | 説明 |
|---|---|---|
| **(a) level=2 固定** | **±0件（内包）** | 14件の `level<2` は常に false（死に分岐）、2件の `level==0` も常に false。V40 の「比較100件全部定数化」に含まれていた。ただしバイナリ書き換え（手作業）対象としては「レジスタ経由で定数化の手順が別」である点が実装上の差（`cmp [b42f48],reg` は `cmp [b42f48],2` 等への2バイト置換で済む） |
| **(b) GLES caps から level 算出** | **±0件（内包）** | GLES 機能で level 2..6 のみを出力する設計（V40 の想定）なら16件全件が両端末とも死に分岐。**新情報**: もし GLES caps 設計で level 0/1 を出す方針を採る場合、≤1系12件（+#3,4 習語の片側、+#6,8 ==0系の片側）＝**最大16件が新たに生存**する。これは V40 の「2値間で分岐する比較約8〜9件」に**追加で+16件**しうる（level 0/1 を出す場合のみ） |
| **(c) enum 廃止** | **±0件（内包）** | 264参照全消去に含まれる。16件も「レジスタ閾値」であって参照自体は同じ `0xB42F48` disp32 |

各件の (a)/(b) での生存/死亡:

| # | (a) level=2 | (b) level2端末 | (b) level6端末 | (b) level0/1を出す新設計 |
|---|---|---|---|---|
| 1,2,5,7,9-16（閾値2・<2） | 死（false固定） | 死 | 死 | **生** |
| 3,4（習語・<2） | 死（0x2F 固定） | 死 | 死 | **生**（0x0F側） |
| 6,8（閾値0・==0） | 死（false固定） | 死 | 死 | **生**（level0 時） |

---

## 6. 未解決点

1. **FUN_004073d0 の実関数境界**: デコンパイルは L5436〜L8260+ を1関数とし 0x40CD08 を包含するが、実バイナリの prologue/epilogue 連鎖での境界検証は未実施（比較文の一致で実害なし）。
2. **#12 の ebp=0x14 の意味**: level>=2 で ebp=0x14（20）が設定されるが、これがフォーマット数/ループ境界/定数のどれかは FUN_007e8e10 全体解析が未実施のため未確定（閾値解読には無関係）。
3. **デコンパイル未了関数6件**（FUN_0050ff70 / FUN_007c3240 / FUN_007e7f70 / FUN_007e8e10 / FUN_0080b7a0 / FUN_0080d110）: 本タスクの閾値解読はバイナリデコードで完結したが、各関数の高レベル意味（レンダリングパス名等）は別タスク。

---

（本レポートは新規作成1ファイル。既存ドキュメント・%TEMP% 外への書込みなし。スクリプトは `%TEMP%\opencode\v42_*.py` のみ。）
