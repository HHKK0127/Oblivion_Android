id: v162
title: V152 / 成果物: E8・台帳ギャップ残点束の裁定（tmp/re/v162_gap_residuals.md）
claim: C群8件の呼出し元復元 / 保留6件の最終裁定（v140 の保留6 = no-boundary-term 群）/
status: confirmed
kind: 裁定
targets: 0x9E27, 0xa2f77c, 0xE00, 0x4672D0, 0xA283D4, 0xa28090, 0x700A9A, 0xA28000, 0x981CCB, 0xa28168, 0xa282b0, 0xa283d0
evidence: 本文参照
created: 2026-10-27
split: none
claims:
  - {target: -, status: hypothesis, text: "> `read_ptr()` の `va − ImageBase` 誤り（v140 原本由来の +0xE00 ズレ）が原因で、"}
  - {target: -, status: hypothesis, text: "> 「未知 22 = 0x9E27xx 帯」「FF15 302 site 帰属」はいずれも成立しない。修正版の答えと"}
  - {target: -, status: hypothesis, text: "- 共有ハーネス `python \"%TEMP%\\opencode\\probe_harness.py\" selftest` → **4/4 PASS**（着手直後に実行・`bytes@0x504050` / `bytes@0x4FB580` / `string@0xA7035C` / `opid0x0015 impl`。終了時にも再実行し 4/4 PASS）。"}
  - {target: -, status: hypothesis, text: "- 追加走査が必要な場合のみ `%TEMP%\\opencode\\v152_*.py` を新規作成し、capstone 線形走査（`0x401000`, size `0x626E00`）で実測。"}
  - {target: -, status: hypothesis, text: "| R1 | V143: C 群 8 件の呼出し元復元 | `0x410D10 0x533D60 0x533D80 0x889570 0x88D520 0x89E2E0 0x8A01D0 0x8A2D00` の site（0x9B91xx / 0x9D5Dxx–0x9D74xx / 0x410E25 帯）を含む swallowed caller 関数の入口推定。`CC×4 8B 45 xx 50 E8` 文脈が支配的 |"}
  - {target: -, status: hypothesis, text: "| R2 | V144: 保留 6 件の最終裁定 | 0x4672D0 / 0x4F65B0 / 0x4F7750 / 0x4F7800 / 0x4F78B0 / 0x4F7EF0。パディングラン内配置・直前 32 B に 0x4F 帯ポインタ表混在 |"}
  - {target: -, status: hypothesis, text: "| R3 | V145: P3 残余 call-origin 222 件の消化 | うち未知 22 件（0x9E27B0 帯、E8 サイト 0）。imm32 ポインタ表との突合で caller 特定 |"}
  - {target: -, status: hypothesis, text: "| R4 | V146: terminator FF E0-E7 欠落修正 | `term_end()` が `FF E0`(jmp reg) の第 2 バイト E0 を 2 B terminator と誤認（0x4672D0 の生成がこれに乗っかる） |"}
  - {target: -, status: hypothesis, text: "| B | 機械語本文の境界規則に残余地。span 内 `0xCC` 実行 4,923 件のうち「直前に終端命令なし」1,376 件（例 0x00402D00 / 0x004048B0）。Ghidra `Function.getBody()` と突合で決着（Ghidra 再スキャン禁止のため未実施） |"}
  - {target: -, status: hypothesis, text: "| D | **本文なし 8 件**（0x00815DB0〜0x00884D50）は decompiled.c に定義が存在せず照合不能。v127 Cat-3 との対応関係は未特定 |"}
  - {target: -, status: hypothesis, text: "- 第 7 入力源（V96/V140 の E8 直接列挙 = 規則非依存）が 6 層統合表に**層として未統合**。既知の未収録 **11 件 = 確定 5（0x98347E 0x983DC3 0x983DDB 0x988837 0x99C8B1）+ 保留 6（=V144 対象）**。→ S4 として V159 に起票済み（本タスクは Cat-3 三層差分＝V147 と論点共有）。"}
  - {target: -, status: hypothesis, text: "- 手法: `.text` 全域 E8 スキャン（`0x401000` 起点 / 6,450,233 B）で 8 ターゲットの site を全数抽出 → site から遡って 2,048 B 以内の候補境界（padCC/00/90 ラン直後・terminator 直後・台帳開始点）を線形デコードし、**site に完全着地する最初（最短距離）の入口**を採用。"}
  - {target: -, status: hypothesis, text: "- site=0x410E25 → 入口 **0x410E20**（宿主 gap `[0x410C40, 0x410EB0)`）"}
  - {target: -, status: hypothesis, text: "- site=0x9B91F7 / 0x9B9144 → **0x9B91F0 / 0x9B9140**、0x9D5Dxx–0x9D7Bxx の 15 site → **0x9D5D80 … 0x9D7BF0**（すべて gap `[D3DXVec4Transform=0x9A9D44, 次台帳 0x9D8020)`、幅約 190 KB = v127/v156 の巨大 tail 領域）"}
  - {target: -, status: hypothesis, text: "- 復元した caller 本体（証跡 `%TEMP%\\opencode\\v152_p1b_out.txt`）: `mov eax,[ebp-0x10] ; push eax ; call <target> ; pop ecx ; ret` 型の **4–6 命令ミニ wrapper**（先頭以外は `ret` で完結）。ラベル（台帳）は**全員 NONE** = 未登録。"}
  - {target: -, status: hypothesis, text: "- 重要な裏取り: 台帳関数の線形デコードから site へは**到達しない**（宿主 FUN_009A9D44 は入口から 1 命令で `int3@0x9A9D4A` 停止 / FUN_00410c40 は `int3@0x410D01` 停止）→ v140 の「site = unreached / 宿主線形 decode 不通」判定を**独立に支持**。"}
  - {target: -, status: hypothesis, text: "- wrapper 自体の呼出し元: E8/E9 サイト **0 件**、代わりに **imm32 参照**が存在（例 0x9B91F0→`.rdata 0xAE35C8`、0x9D5D80→`0xAFDD90`、0x9D6800→`.text 0x416D46`+`.rdata 0xAFE5E0`）= **関数ポインタ表（コールバック）経由の登録先**と同定。"}
  - {target: -, status: hypothesis, text: "- 裁定: C 群 8 件の呼出し元は「padCC 境界で独立化できる未ラベル wrapper 群（18 個）」に復元済。ただし wrapper 経由の上流（誰が 0x9D5D80 等を呼ぶか）は **imm32 テーブル参照の特定まで**で、テーブル走査側（登録コード）は別タスク（V145 のパイプラインと同型）= **残りは残点として起票（R-a）**。"}
  - {target: -, status: hypothesis, text: "| 0x4672D0 | 1 (0x50CC53) | FUN_0050cbc0 | **54 命令で着地** | ok (6 insns, `mov ax,[esp+4]`…) | Y | **実関数** |"}
  - {target: -, status: hypothesis, text: "| 0x4F65B0 | 1 (0x502A2E) | FUN_00502a20 | **6 命令で着地** | ok (49 insns, `fldz`…) | Y | **実関数** |"}
  - {target: -, status: hypothesis, text: "| 0x4F7750 | 1 (0x504982) | FUN_00504970 | **8 命令で着地** | ok (32) | Y | **実関数** |"}
  - {target: -, status: hypothesis, text: "| 0x4F7800 | 1 (0x5049A2) | FUN_00504990 | **8 命令で着地** | ok (32) | Y | **実関数** |"}
  - {target: -, status: hypothesis, text: "| 0x4F78B0 | 1 (0x5049C2) | FUN_005049b0 | **8 命令で着地** | ok (26) | Y | **実関数** |"}
  - {target: -, status: hypothesis, text: "| 0x4F7EF0 | 1 (0x504EC2) | FUN_00504eb0 | **8 命令で着地** | ok (34) | Y | **実関数** |"}
  - {target: -, status: hypothesis, text: "- target 側も forward accept=ok（fldz 系 5 件は 0x4F5060–0x4F8420 帯 getter 族、0x4672D0 は `jmp eax` による自前 tail-call 型セッター）で、いずれも**データ由来の兆候なし**。"}
  - {target: -, status: hypothesis, text: "- 裁定: **保留6件は全件「実在する独立関数」で最終確定**。0x4672D0 は旧ルールの FF E0 誤判別経由で P0 生成されていたが、修正ルールでも正経由で生成されることを §3-4 で確認（=「偶然的正解」ではなく「正しい経由への乗り換え」）。"}
  - {target: -, status: hypothesis, text: "- 再現結果（`%TEMP%\\opencode\\v152_p2_out.txt`）: P3 = **58,935**（期待 58,935）/ 未ラベル **40,724** / origin mix **unreached 40,502 + call 222** / 内訳 **known 147 / Cat-3 53 / unknown 22**（帯 `009E27B0..009E4200`）→ **v140 の全数値を 100% 再現**（＝v140 と同一実装。ここまでは正しい）。"}
  - {target: -, status: hypothesis, text: "- 誤実装（v140 L121–125 / v152 L100–104 とも同一）: `read_ptr(va) = raw[va - ImageBase]`、すなわち **file offset を `va - 0x400000`** と仮定。"}
  - {target: -, status: hypothesis, text: "| `.text` | 0x401000 | **0x400C00** | +0xC00 |"}
  - {target: -, status: hypothesis, text: "| `.rdata` | 0xA28000 | **0x400E00** | **+0xE00** |"}
  - {target: -, status: hypothesis, text: "| `.data` | 0xB02000 | **0x401400** | +0x1400 |"}
  - {target: -, status: hypothesis, text: "0x448E39: call dword ptr [0xa28090] -> 正しい値 [0xA28090] = 0x700A9A"}
  - {target: -, status: hypothesis, text: "誤読 [va-0x400000] = 0x9E27F0"}
  - {target: -, status: hypothesis, text: "0x44FA7E: call dword ptr [0xa28168] -> 正 0x700E6E / 誤 0x9E3460"}
  - {target: -, status: hypothesis, text: "0x403E33: call dword ptr [0xa282b0] -> 正 0x700F06 / 誤 0x9E48D0"}
  - {target: -, status: hypothesis, text: "- つまり **「0xA2808C = 0x9E27D0」「0xA28088–0xA28258 が 0x9E27xx 帯の表」という初版の記述は誤り**。実際の `[0xA28088] = 0x700A6E`、`[0xA2808C] = 0x700A84`（`.text` の補助/thunk 帯）。0x9E27B0/0x9E27D0 が載っているのは **0xA28E88 / 0xA28E8C**（+0xE00 先）である。"}
  - {target: -, status: hypothesis, text: "- 初版が挙げた「302 site」は `call dword ptr [0xA28088/0xA2808C/…]` の site であり、**それらの実呼び出し先は 0x700A6E 帯であって 0x9E27xx 帯ではない**。"}
  - {target: -, status: hypothesis, text: "| unknown 帯 | 009E27B0 .. 009E4200 | **00700A9A .. 00700F06** | 別帯 |"}
  - {target: -, status: hypothesis, text: "| 0x700A9A | 0xA28090 | 8（0x448E39 / 0x45AE4E / 0x4946D2 / 0x4947DE / 0x50A494 / 0x78246F / 0x99D997 / 0x9A1023） | `func_list_new` 未収録・`v155_union.csv` 行なし・dec ヘッダなし |"}
  - {target: -, status: hypothesis, text: "| 0x700E6E | 0xA28168 | 5（0x44FA7E / 0x983906 / 0x983978 / 0x9839EA / 0x98449F） | 同上 |"}
  - {target: -, status: hypothesis, text: "| 0x700F06 | 0xA282B0 | 4（0x403E33 / 0x405373 / 0x40F164 / 0x494B72） | 同上（直前 byte `C3` = 境界成立） |"}
  - {target: -, status: hypothesis, text: "- **v140 の前提「未知 22 = 0x9E27xx 帯・間接 call 由来」は不成立**（バグ由来）。"}
  - {target: -, status: hypothesis, text: "- **0x9E27xx 帯の真の呼び出し元**（本タスクの追加特定、`v162_probe15.py`）:"}
  - {target: -, status: hypothesis, text: "0x981CB4: mov esi, 0xa283d0 ; 登録テーブル base − 4"}
  - {target: -, status: hypothesis, text: "0x981CBB: mov edi, 0xa2f77c ; end（1 past last）"}
  - {target: -, status: hypothesis, text: "0x981CC5: mov eax, dword ptr [esi]"}
  - {target: -, status: hypothesis, text: "je 0x981ccd"}
  - {target: -, status: hypothesis, text: "0x981CCB: call eax ; <-- 登録関数へのレジスタ間接呼び出し"}
  - {target: -, status: hypothesis, text: "0x981CCD: add esi, 4"}
  - {target: -, status: hypothesis, text: "jb 0x981cc5"}
  - {target: -, status: hypothesis, text: "- 消費側は **0x981C6B 起点（直前 byte `C3`）の CRT 初期化関数**。ループ手前で `push 0x98d7e1 ; call 0x981fb4`（`0x981fb4` = `atexit` 相当、`call 0x981f78; neg eax; sbb eax,eax; neg eax` で真偽化）→ **MSVC `__CRT_INIT` / `_initterm` 系**。"}
  - {target: -, status: hypothesis, text: "- 対象テーブル = **`.rdata 0xA283D4 .. 0xA2F77C（29,608 B = 7,402 エントリ）**、値はすべて `.text` 0x9D7E40–0xA163C0 帯（先頭 `0xA1627A`、末尾 `0xA163C0`）。これは **C++ 動的初期化関数（`.CRT$XCU`）の配列**と同定。"}
  - {target: -, status: hypothesis, text: "- 配列内関数の実例（`v162_probe_table7.py`）: `0x9E27B0: push 0xa44304('Heavy'); push 0xa442f0('sArmorWeightHeavy'); mov ecx, 0xb35ae4; call 0x419a70; push 0xa1b6a0; call 0x981fb4` = **設定/GMST 登録の動的初期化関数**。"}
  - {target: -, status: hypothesis, text: "- **「E8 サイト 0」の正解**: 登録関数は `call eax`（レジスタ間接）で呼ばれるため E8/E9・imm32・FF15 のいずれにも現れない。表本体への参照も `esi`/`edi` へ**一度だけロードされる**だけなので、**表内アドレスの imm32 スキャンでは検出不能**（base 0xA283D0 / end 0xA2F77C は表の外側 1 word）。これが初版が誤帰属に落ち込んだ構造的理由。"}
  - {target: -, status: hypothesis, text: "- 補足: `.text` の線形逆アセンブル（2,257,850 命令、`v162_probe_table9.py`）で `.rdata 0xA28000–0xA2A000` を参照する実オペランドは **231 アドレス・すべて 0xA28000–0xA283FF**（IAT 0xA28044–0xA28244 と jmp テーブル 0xA28250–0xA283BC）。表本体（0xA283D4–0xA2F778）への直接参照は **0 件**、`.bind`（実行可能 X=1、136,115 命令）からも **0 件**。参照は 0xA283D0/0xA2F77C 経由のみ。"}
  - {target: -, status: hypothesis, text: "- 0x9E27xx 帯については「間接 call 表経由」ではなく「**CRT 初期化ループ + 7,402 エントリの `.CRT$XCU` 配列**」が呼び出し元であり、これを特定した。"}
  - {target: -, status: hypothesis, text: "1. **誤認の遮断**: `data[e-2] ∈ {EB, E0..E7, CF, F4}` による 2 B terminator 判定のうち、`data[e-3] == 0xFF` かつ `data[e-2]` が modrm `0xE0..0xE7`（mod=11, reg=/4 = jmp r32）のときは**拒否**（その E0 は `FF E0` の第 2 バイト）。"}
  - {target: -, status: hypothesis, text: "2. **正規検出の追加**: `data[e-2] == 0xFF` かつ `data[e-1] ∈ 0xE0..0xE7`（同 modrm 条件）なら **`FF E0-E7` = jmp reg を 2 B terminator として受理**。"}
  - {target: -, status: hypothesis, text: "| HOLD-6 の生成 | 0x4672D0 は旧=新とも **True**（旧: 誤認 `e=off(0x4672C9)`+CC ラン延長 / 新: **正しい `FF E0` terminator `e=off(0x4672C8)`** + 同 8 B ラン延長で同じ入口へ）他 5 件は新旧とも False（= 本来自生成されない＝E8 証拠依存のまま） |"}
  - {target: -, status: hypothesis, text: "- L3 で却下領域に入る 11 件はすべて **`cls=F:noncode` の領域**（例 0x6C30FE・0x9912C6・0x9B055A 等）= 領域単位の accept600 が short/no-term/bad-insn で落ちる一方、**入口単位では accept=ok を通過**した格差（領域 accept と入口 accept の適用範囲差）。"}
  - {target: -, status: hypothesis, text: "- L3 でどの L1 領域にも不在の **53 件**は、隣接領域の `lo/hi` envelope 内 16 + 領域間の未カバー gap 37（例 0x4143BB: 前領域終端 0x4136FF から 3,260 B 後、次領域開始 0x414980 まで 1,477 B）。→ **region ファイルの生成が全 gap を網羅していない**（≈領域統合/間引き）ことが 53 件の正体。"}
  - {target: -, status: hypothesis, text: "| split 17 の唯一の例外 | **BA0002（634 成員・0x9D8020 tail 帯）**: 比較可能だが検証ペア 0（roots=634）。BA は即値抽象のバイト骨格一致を拾うが mnemonic 4-gram では J<0.5（first-exit≤600B 観測 vs BA の全体本文観測の差）→ **単一の未解明 split = 残点 R-b** |"}
  - {target: -, status: hypothesis, text: "- 例（BA が逃した同一性・J=1.00）: `00A277B0` ↔ `00A27840 … 00A27A10`（BA0013 成員群）— **命令列完全同型・即値のみ相違**の組を MinHash が拾う。"}
  - {target: -, status: hypothesis, text: "| 0x815DB0 | `Cat3b=1` / `ledger-fun-no-header` | [0x815C21,0x815FDF) **A:extref** ok | **No** | 2（0x7C872D/0x7D126A） | 0 |"}
  - {target: -, status: hypothesis, text: "| 0x820C00 | `Cat3b=1` | [0x820C00,0x821440) F:noncode no-term | **No** | 2（0x7C8775/0x7D12B2） | 1 |"}
  - {target: -, status: hypothesis, text: "| 0x828280 | `Cat3b=1` | F:noncode no-term | **No** | 2 | 0 |"}
  - {target: -, status: hypothesis, text: "| 0x82D990 | `Cat3b=1` | F:noncode no-term | **No** | 2 | 0 |"}
  - {target: -, status: hypothesis, text: "| 0x836810 | `Cat3b=1` | F:noncode no-term | **No** | 2 | 0 |"}
  - {target: -, status: hypothesis, text: "| 0x85E660 | `Cat3b=1` | F:noncode no-term | **No** | 2（0x7FAAC0 E9 / 0x7FECCC E8） | 0 |"}
  - {target: -, status: hypothesis, text: "| 0x87AD10 | `Cat3b=1` | F:noncode no-term | **No** | **0** | 1 |"}
  - {target: -, status: hypothesis, text: "| 0x884D50 | `Cat3b=1` | F:noncode no-term | **No** | **0** | 1 |"}
  - {target: -, status: hypothesis, text: "- 残る副次問: 0x87AD10 / 0x884D50 の caller が E8/E9 0 件（imm32 各 1 のみ）であることの登録元特定 → **残点として起票（R-h）**（v127 R2「Cat-3b 365 件の decompiled 欠落原因」と同一系列）。"}
  - {target: -, status: hypothesis, text: "- **B（境界規則の残余地・「直前に終端命令なし」1,376 件）**: 全数決着は Ghidra `Function.getBody()` 突合が必要で **本タスクの禁止事項（Ghidra 再スキャン禁止）により不可 → 残点維持（R-f）**。代表 2 件を代替精査した結果、どちらも「1 B の CC ラン + 直前に終端命令なし」で、ラン直後 `0x402D52`（`call 0x9811E2` の開始）/ `0x4048FD` は**台帳にも統合表にも非登録のコード位置**（2/2）→ 「未請求の隣接コード」仮説は支持されたが独立エントリの実在は未証。"}
  - {target: -, status: hypothesis, text: "1. **C 群 8 件（18 site）の呼出し元は padCC 境界の未ラベル wrapper として全数復元、保留 6 件は「ラベル済み台帳関数から線形着地する実関数」で 6/6 最終確定**。P3 call-origin は v140 の数値（222 / 未知 22 / 帯 0x9E27xx）をバグ込みで 100% 再現した上で、**その帰属計算に `read_ptr()` の +0xE00 ズレ（v140 原本由来）を発見・撤回**し、セクション定数で修正して **150 件（known 147 / 未知 3）に確定、未知 3 件は FF15 17 site 全帰属**とした。0x9E27xx 帯の真の呼び出し元は **CRT 初期化ループ 0x981CCB の `call eax` と `.rdata 0xA283D4–0xA2F77C` の 7,402 エントリ配列（`.CRT$XCU`）**と同定した。"}
  - {target: -, status: hypothesis, text: "| R-a | C 群 wrapper の上流 | 中 | 復元した 18 個の wrapper は E8/E9 サイト 0 件で `.rdata` ポインタ表（0xAE35C8 / 0xAFDD90 / 0xAFE5E0 / 0xAFE834 等）参照のみ。**表の登録コード側**（誰が登録するか）は未特定 → V145 パイプライン（imm32 突合）で追跡可能な形 |"}
  - {target: -, status: hypothesis, text: "| R-b | BA0002（634 成員・0x9D8020 帯） | 中 | MinHash（mnemonic 4-gram・first-exit≤600B）でペア検証 0。BA の全体本文抽象と観測範囲が異なるため。v133-H（thunk 連鎖正規化）と併せて再観測要 |"}
  - {target: -, status: hypothesis, text: "| R-h | Cat-3b 365 件の decompiled 欠落原因 | 中 | 本文なし 8 件を含む。0x87AD10 / 0x884D50 は E8/E9 caller 0（imm32 のみ）で登録元未特定（v127-R2 と同一系列） |"}
  - {target: -, status: hypothesis, text: "| **R-k** | **`read_ptr()` の +0xE00 ズレの波及全計算** | **高** | `raw[va − ImageBase]` は `v140f2_cascade.py` L121–125（および v140 系 step2–step6 / v140b–v140f 系すべての `read_ptr`）に**共通して存在**。`.text` +0xC00 / `.rdata` +0xE00 / `.data` +0x1400 の誤解決で、walk の `memabs` エッジ（call-origin 222 中 6,210 件）・coverage 78.13%・P0–P3 全体・Cat-3/未知の分類が**すべてこのバグの影響下**にある。本タスクは call-origin 節のみ修正（§3-3）したため、**v140 の派生数値全体の再計算**が次タスクの最優先。〔**2026-10-28 v165 により前提訂正・波及調査完了**: バグは **v140b/c/d/e/f2 の 5 本のみ**（v140 系 step3/4/5・v140f_final・v140f3_64 は `pe.get_data`=正、step1/2/6 は read_ptr 無し＝本文「step2–step6 / v140b–v140f 系すべて」は**過大**だった）。影響は **P2/P3・未ラベル・origin mix・bucket・F2 拒否・Cat-3@P3 の 10 項目に限定**・他は不変（P0/P1/P4/P5・GT ゼロ損失・site 状態・A41/B15/C8）。coverage 78.13% は v140c（バグ版）出力値で**公表値 78.10% は正**。「memabs エッジ 6,210 件」は v165 未計測（代用計測: seen 差 1,208 / P2 対称差 ±33 / P3 対称差 ±58）。**v140 派生数値の全体再計算は v165（`tmp/re/v165_v140_recompute.md` + `v165_recompute.csv`）で完了**・訂正適用は v169（本ファイル R-k 行および `v140_e8_66_finalization.md` へ反映済み）。〕 |"}
  - {target: -, status: hypothesis, text: "| **R-l** | **`.CRT$XCU` 登録配列（0xA283D4–0xA2F77C・7,402 エントリ）** | 中 | CRT 初期化ループ `0x981CC5–0x981CD2`（`call eax`）が消費する動的初期化関数配列。値は `.text` 0x9D7E40–0xA163C0 帯（未ラベル領域）で、**配列内の関数は E8/E9・imm32・FF15 いずれにも現れない**ため台帳・E8 候補・Cat-3 のいずれにも拾われない。配列の用途確定（GMST/設定登録か否か）とエントリ単位の台帳化候補抽出 → 未着手。 |"}
  - {target: -, status: hypothesis, text: "| **R-m** | **未知 3 件 0x700A9A / 0x700E6E / 0x700F06** | 低 | IAT スロット 0xA28090 / 0xA28168 / 0xA282B0 の値。`func_list_new`・`v155_union.csv`・decompiled ヘッダすべて不在で**台帳未登録のまま**。FF15 17 site への帰属は完了（未特定 0）したが、関数名・役割の確定は未着手。 |"}
  - {target: -, status: hypothesis, text: "- **`python \"%TEMP%\\opencode\\probe_harness.py\" selftest` → 4/4 PASS**（前回実行に加え **本回 2026-10-28 にも再実行し ALL PASS**。`bytes@0x504050` / `bytes@0x4FB580` / `string@0xA7035C` / `opid0x0015 impl`）。"}
  - {target: -, status: hypothesis, text: "- P3 cascade（**read_ptr 修正版** `v162_p2fix_out.txt`）: P1 **156,933 不変** / P2 **111,305**（+29）/ P3 **58,989**（+54）/ 未ラベル **40,778**（+54）/ mix **40,628 + call 150** / 内訳 **147 + 0 + 3** / FF15 帰属 **17 site・未特定 0**。差分の説明: 誤解決 → 正解決で `call [abs]` の先が 0x9E27xx 帯から 0x700A9A 帯へ入れ替わった。"}
  - {target: -, status: hypothesis, text: "- **read_ptr バグの実測**: `call dword ptr [0xa28090]` @0x448E39 → 正 **0x700A9A** / 誤 **0x9E27F0**（+0xE00）。セクション定数 `.text 0x400C00` / `.rdata 0x400E00` / `.data 0x401400`。"}
  - {target: -, status: hypothesis, text: "- **CRT 登録配列**: `0xA283D4–0xA2F77C` = **29,608 B / 7,402 エントリ**、ループ `mov esi,0xa283d0` / `mov edi,0xa2f77c` / `call eax` @**0x981CCB**。`.text` 線形逆アセンブル 2,257,850 命令で `.rdata 0xA28000–0xA2A000` の実参照 **231 アドレス＝すべて 0xA28000–0xA283FF**（表本体への直接参照 0）、`.bind`（X=1・136,115 命令）からも 0。"}
  - {target: -, status: hypothesis, text: "移植側では「ラベル無し = 未実装」ではなく **(a) 実在証明済みの未ラベル wrapper（C 群 18 個・`mov/push/call/pop/ret` 型）→ 先にスタブ化、(b) ラベル済み台帳から呼出される未登録実体（保留 6 件）→ 統合表への追記候補（V159 L7）を優先して実体を移植、(c) CRT 初期化ループ 0x981CCB が `.rdata 0xA283D4–0xA2F77C`（7,402 エントリの `.CRT$XCU`）から `call eax` で起動する動的初期化関数群（0x9E27xx 帯を含む未ラベル領域）→ **移植時はこれらを「初期化フック」として一括登録し、`unimplemented(name, va)` ログは表エントリ単位で落とす**（従来の「FF15 表経由」という想定は §3-3 訂正により誤り）、(d) IAT スロット 0xA28090/0xA28168/0xA282B0 の未知 3 件 → 未登録のままなので先に名前付きスタブ化、の 4 層で未実装ログを分類できる。terminator の FF E0-E7 修正は境界生成ツール側の話で移植コードには影響しないが、**移植リポジトリでエントリ境界を再生成するツールを書く場合は本修正（§3-4）を最初から取り込む**こと（候補差 0.12%、ground truth 不変）。**ポインタ解決を再実装するツール（テーブル走査・間接 call 解決）では VA→file offset を必ずセクション定数（`.rdata` const = 0x400E00 等）で行い、`va − ImageBase` は使わないこと**（§3-3 の +0xE00 ズレ）。MinHash の near-dup クラスタ（1,386 / 8,778 成員）は「同じ実装を別名で数回移植する」事故の予防に使える——特に gap⇔gap外 13 クラスタ・4,347 ペアは Ghidra 未登録と登録済みで同一実装が並ぶ箇所であり、stub 実装レビューで二重実装しやすい地点を指す。本文なし 8 件（Cat-3b）は**デコンパイル本文すら無い**ため移植時の参照元は `v155_label_ledger_union.csv` の `Cat3b` 列をマーカーにする（実装は行わない）。"}
値表: claims.tsv#10049-10133, targets.tsv

# V152 / 成果物: E8・台帳ギャップ残点束の裁定（tmp/re/v162_gap_residuals.md）

タスク: TODO_re49.md serial **152（V152）** / 分析専任サブエージェント / 作成日 2026-10-27
スコープ（TODO 152 行どおり）:
C群8件の呼出し元復元 / 保留6件の最終裁定（v140 の保留6 = no-boundary-term 群）/
P3 残余 call-origin 222件（未知22）/ FF E0-E7（間接 jmp）欠落修正の設計 /
Cat-3 三層差分 / MinHash near-dup（BA 298組）/ 本文なし8件と Cat-3 対応。

> **2026-10-28 追記**: 前回（2026-10-27）作成分に**検証の結果、§3-3（V145）の裁定が誤り**と判明したため全面訂正した。
> `read_ptr()` の `va − ImageBase` 誤り（v140 原本由来の +0xE00 ズレ）が原因で、
> 「未知 22 = 0x9E27xx 帯」「FF15 302 site 帰属」はいずれも成立しない。修正版の答えと
> 真の呼び出し元（CRT 初期化ループ）は §3-3 を参照。他 7 残点の判定は変更なし。

出典（一次資料）:
- `tmp/re/v140_e8_66_finalization.md` 残点（5件: V143/V144/V145/V146/V147）
- `tmp/re/v133_full_dup_scan.md` 残点 A/B/C/D/E（5件）
- `tmp/re/v155_label_ledger_union.md` 第7入力源ギャップ記述（タスク記載は "v145_label_ledger_union.md" だが実ファイルは v155 — 名称差異を明記）

---

## §1 手法 / 入力

- 共有ハーネス `python "%TEMP%\opencode\probe_harness.py" selftest` → **4/4 PASS**（着手直後に実行・`bytes@0x504050` / `bytes@0x4FB580` / `string@0xA7035C` / `opid0x0015 impl`。終了時にも再実行し 4/4 PASS）。
- 共有キャッシュ `tmp/re/cache/` を最優先で引く（`call_targets.json` 13,946ターゲット / 137,421呼出し、`opcode_table.json` 533行、`vtable_index.tsv` 1,715行、`named_funcs.txt` 21,597行=読取専用）。
- 追加走査が必要な場合のみ `%TEMP%\opencode\v152_*.py` を新規作成し、capstone 線形走査（`0x401000`, size `0x626E00`）で実測。
- 引用地址はすべて probe（呼び出し数 or 逆アセンブル1本 / 全数走査）で裏取り。
- 共有台帳・docs/・TODO・他成果物は**読取のみ**（編集しない）。

---

## §2 残点の一次資料抜粋

### 2-1 v140_e8_66_finalization.md §4（残点 R1–R5 = V143–V147）

| ID | 残点 | 内容（原文要約） |
|---|---|---|
| R1 | V143: C 群 8 件の呼出し元復元 | `0x410D10 0x533D60 0x533D80 0x889570 0x88D520 0x89E2E0 0x8A01D0 0x8A2D00` の site（0x9B91xx / 0x9D5Dxx–0x9D74xx / 0x410E25 帯）を含む swallowed caller 関数の入口推定。`CC×4 8B 45 xx 50 E8` 文脈が支配的 |
| R2 | V144: 保留 6 件の最終裁定 | 0x4672D0 / 0x4F65B0 / 0x4F7750 / 0x4F7800 / 0x4F78B0 / 0x4F7EF0。パディングラン内配置・直前 32 B に 0x4F 帯ポインタ表混在 |
| R3 | V145: P3 残余 call-origin 222 件の消化 | うち未知 22 件（0x9E27B0 帯、E8 サイト 0）。imm32 ポインタ表との突合で caller 特定 |
| R4 | V146: terminator FF E0-E7 欠落修正 | `term_end()` が `FF E0`(jmp reg) の第 2 バイト E0 を 2 B terminator と誤認（0x4672D0 の生成がこれに乗っかる） |
| R5 | V147: Cat-3 台帳の三層整理 | `v127_cat3_regions.json` 16,660 / accepted 11,463 / published Cat-3a 10,261 の差分文書化 |
| （R6） | V148: accept フィルタのコスト回収 | **TODO 152 行の出典は「V143/V144/V145/V146/V147(5)」のため本タスク範囲外**（起票のみで対象外と裁定） |

### 2-2 v133_full_dup_scan.md §10（残点 A–E）

| ID | 内容（原文要約） |
|---|---|
| A | **near-dup（shingle + MinHash/LSH）未実施**。`BA` は即値抽象での粗い近似で、命令挿入・レジスタ差分を含む near-dup は未検出。第一候補 = `BA` の 298 組（4,034 件） |
| B | 機械語本文の境界規則に残余地。span 内 `0xCC` 実行 4,923 件のうち「直前に終端命令なし」1,376 件（例 0x00402D00 / 0x004048B0）。Ghidra `Function.getBody()` と突合で決着（Ghidra 再スキャン禁止のため未実施） |
| C | `EX ∩ BS = 0` は裏づけ済だが `/OPT:ICF` 有無は未判定（COMDAT 属性は PE から判別不能）。BS 12 組は「ソース重複」か「リンカ折り畳み」か区別不能 |
| D | **本文なし 8 件**（0x00815DB0〜0x00884D50）は decompiled.c に定義が存在せず照合不能。v127 Cat-3 との対応関係は未特定 |
| E | v127 の「名前付きヘッダ 684 件」が本実測 **767(VA) / 659(一意名)** と不一致（差 83 / 25） |

### 2-3 v155_label_ledger_union.md（タスク記載 "v145_..." は実ファイル名が **v155_** である名称差異）

- 第 7 入力源（V96/V140 の E8 直接列挙 = 規則非依存）が 6 層統合表に**層として未統合**。既知の未収録 **11 件 = 確定 5（0x98347E 0x983DC3 0x983DDB 0x988837 0x99C8B1）+ 保留 6（=V144 対象）**。→ S4 として V159 に起票済み（本タスクは Cat-3 三層差分＝V147 と論点共有）。
- 統合 CSV `tmp/re/v155_label_ledger_union.csv`（31,905 行、読取専用）の `Cat3` 列 = published Cat-3a 10,261 の住所集合として本タスクで利用。

---

## §3 各残点の裁定

### 3-1 [V143] C 群 8 件の呼出し元復元 — **復元完了（18/18 site）**

- 手法: `.text` 全域 E8 スキャン（`0x401000` 起点 / 6,450,233 B）で 8 ターゲットの site を全数抽出 → site から遡って 2,048 B 以内の候補境界（padCC/00/90 ラン直後・terminator 直後・台帳開始点）を線形デコードし、**site に完全着地する最初（最短距離）の入口**を採用。
- 結果: **18/18 site で caller 入口を復元**（距離 4–7 B、着地 2 命令、直前 byte はすべて `CC`）。
  - site=0x410E25 → 入口 **0x410E20**（宿主 gap `[0x410C40, 0x410EB0)`）
  - site=0x9B91F7 / 0x9B9144 → **0x9B91F0 / 0x9B9140**、0x9D5Dxx–0x9D7Bxx の 15 site → **0x9D5D80 … 0x9D7BF0**（すべて gap `[D3DXVec4Transform=0x9A9D44, 次台帳 0x9D8020)`、幅約 190 KB = v127/v156 の巨大 tail 領域）
- 復元した caller 本体（証跡 `%TEMP%\opencode\v152_p1b_out.txt`）: `mov eax,[ebp-0x10] ; push eax ; call <target> ; pop ecx ; ret` 型の **4–6 命令ミニ wrapper**（先頭以外は `ret` で完結）。ラベル（台帳）は**全員 NONE** = 未登録。
- 重要な裏取り: 台帳関数の線形デコードから site へは**到達しない**（宿主 FUN_009A9D44 は入口から 1 命令で `int3@0x9A9D4A` 停止 / FUN_00410c40 は `int3@0x410D01` 停止）→ v140 の「site = unreached / 宿主線形 decode 不通」判定を**独立に支持**。
- wrapper 自体の呼出し元: E8/E9 サイト **0 件**、代わりに **imm32 参照**が存在（例 0x9B91F0→`.rdata 0xAE35C8`、0x9D5D80→`0xAFDD90`、0x9D6800→`.text 0x416D46`+`.rdata 0xAFE5E0`）= **関数ポインタ表（コールバック）経由の登録先**と同定。
- 裁定: C 群 8 件の呼出し元は「padCC 境界で独立化できる未ラベル wrapper 群（18 個）」に復元済。ただし wrapper 経由の上流（誰が 0x9D5D80 等を呼ぶか）は **imm32 テーブル参照の特定まで**で、テーブル走査側（登録コード）は別タスク（V145 のパイプラインと同型）= **残りは残点として起票（R-a）**。

### 3-2 [V144] 保留 6 件の最終裁定 — **6/6「実関数」で確定（保留解除）**

| VA | 外部 E8 site | site の宿主（台帳） | 台帳起点からの線形着地 | forward accept | 16B 揃え | 判定 |
|---|---|---|---|---|:-:|---|
| 0x4672D0 | 1 (0x50CC53) | FUN_0050cbc0 | **54 命令で着地** | ok (6 insns, `mov ax,[esp+4]`…) | Y | **実関数** |
| 0x4F65B0 | 1 (0x502A2E) | FUN_00502a20 | **6 命令で着地** | ok (49 insns, `fldz`…) | Y | **実関数** |
| 0x4F7750 | 1 (0x504982) | FUN_00504970 | **8 命令で着地** | ok (32) | Y | **実関数** |
| 0x4F7800 | 1 (0x5049A2) | FUN_00504990 | **8 命令で着地** | ok (32) | Y | **実関数** |
| 0x4F78B0 | 1 (0x5049C2) | FUN_005049b0 | **8 命令で着地** | ok (26) | Y | **実関数** |
| 0x4F7EF0 | 1 (0x504EC2) | FUN_00504eb0 | **8 命令で着地** | ok (34) | Y | **実関数** |

- 決定的証拠: **6/6 とも呼出し site が「ラベル済み台帳関数の先頭から線形デコードで完全着地」する**（= v140 の A 群相当の L1 証拠。v140 では MID-INSN 判定ゆえ未達だったもの）。すなわち保留理由（宿主線形 decode 前提の検証不通）が**別の検証経路で解消**した。
- target 側も forward accept=ok（fldz 系 5 件は 0x4F5060–0x4F8420 帯 getter 族、0x4672D0 は `jmp eax` による自前 tail-call 型セッター）で、いずれも**データ由来の兆候なし**。
- 統合表ギャップ: **6/6 が `v155_label_ledger_union.csv` 未収録**（v155 の「11 件未収録」のうち 6 件と完全一致）→ 残るのは台帳/統合表への追加登録（分析専任のため**登録はしない**・L7 層化は v155 S4/V159 に従う）。
- 裁定: **保留6件は全件「実在する独立関数」で最終確定**。0x4672D0 は旧ルールの FF E0 誤判別経由で P0 生成されていたが、修正ルールでも正経由で生成されることを §3-4 で確認（=「偶然的正解」ではなく「正しい経由への乗り換え」）。

### 3-3 [V145] P3 残余 call-origin（未知 22）— **初版裁定を撤回し、修正版で消化**

> **重大訂正（2026-10-28 追記）**: 本節の初版は「222 件を v140 と 100% 再現し、未知 22 件を 302 の FF15 site に 22/22 帰属させた」と裁定した。
> その**帰属計算そのものが誤り**であることを独立検証で特定した。原因は `read_ptr()` の実装バグで、
> **v140 の原本（`v140f2_cascade.py` L121–125）にも同じバグが存在する**（= 数値が一致したのは「同じバグを再現した」ため）。
> 下記 (a)–(e) の順に、再現 → バグ特定 → 修正版 → 正体 → 裁定を示す。

#### (a) バグ込み再現（v140 と同一実装であることの確認）

- 手法: `v140f2_cascade.py` の origin 付き CFG walk を独立再実装（F1/F2 を先に適用し accept を後段へ移す同一述語構成）。P0 → F1 → F2 → accept の順序は述語独立のため結果不変（検算で確認）。
- 再現結果（`%TEMP%\opencode\v152_p2_out.txt`）: P3 = **58,935**（期待 58,935）/ 未ラベル **40,724** / origin mix **unreached 40,502 + call 222** / 内訳 **known 147 / Cat-3 53 / unknown 22**（帯 `009E27B0..009E4200`）→ **v140 の全数値を 100% 再現**（＝v140 と同一実装。ここまでは正しい）。

#### (b) バグの特定 — `read_ptr()` の VA→file offset 変換

- 誤実装（v140 L121–125 / v152 L100–104 とも同一）: `read_ptr(va) = raw[va - ImageBase]`、すなわち **file offset を `va - 0x400000`** と仮定。
- 正: file offset = `va - section_const`。実測のセクション定数（`v162_verify.py` / probe12）:

  | セクション | VA | const (= VA − PointerToRawData) | 誤読のズレ |
  |---|---|---|---|
  | `.text` | 0x401000 | **0x400C00** | +0xC00 |
  | `.rdata` | 0xA28000 | **0x400E00** | **+0xE00** |
  | `.data` | 0xB02000 | **0x401400** | +0x1400 |

- 決定的な実測（`v162_probe10.py`）:

  ```
  0x448E39: call dword ptr [0xa28090]   -> 正しい値 [0xA28090] = 0x700A9A
                                            誤読     [va-0x400000] = 0x9E27F0
  0x44FA7E: call dword ptr [0xa28168]   -> 正 0x700E6E / 誤 0x9E3460
  0x403E33: call dword ptr [0xa282b0]   -> 正 0x700F06 / 誤 0x9E48D0
  ```

- つまり **「0xA2808C = 0x9E27D0」「0xA28088–0xA28258 が 0x9E27xx 帯の表」という初版の記述は誤り**。実際の `[0xA28088] = 0x700A6E`、`[0xA2808C] = 0x700A84`（`.text` の補助/thunk 帯）。0x9E27B0/0x9E27D0 が載っているのは **0xA28E88 / 0xA28E8C**（+0xE00 先）である。
- 初版が挙げた「302 site」は `call dword ptr [0xA28088/0xA2808C/…]` の site であり、**それらの実呼び出し先は 0x700A6E 帯であって 0x9E27xx 帯ではない**。

#### (c) 修正版 cascade の結果（`%TEMP%\opencode\v162_p2fix_cascade.py` → `v162_p2fix_out.txt`）

read_ptr をセクション表経由（`const = VA − PointerToRawData`）に修正して同一パイプラインを再実行:

| 指標 | v140 / 初版（バグ込み） | **修正版** | 差 |
|---|---|---|---|
| walk seen / coverage | 1,635,484 / 78.13% | 1,635,166 / 78.10% | −318 |
| P1 / P2 / P3 | 156,933 / 111,276 / 58,935 | 156,933 / **111,305** / **58,989** | P1 不変、P2 +29、P3 +54 |
| P3 未ラベル | 40,724 | **40,778** | +54 |
| origin mix | unreached 40,502 + call 222 | unreached **40,628** + call **150** | call −72 |
| 222/150 の内訳 | known 147 / Cat-3 53 / unknown 22 | known **147** / Cat-3 **0** / unknown **3** | — |
| unknown 帯 | 009E27B0 .. 009E4200 | **00700A9A .. 00700F06** | 別帯 |
| call edge kinds | direct 164 / memabs 6,210 | direct 164 / **memabs 13** | memabs は実値解決で激減 |
| FF15 帰属 | 302 site（誤） | **17 site / 未特定 0** | — |

#### (d) 修正後の未知 3 件の正体（＝V145 の実際の答え）

| target | IAT スロット | 帰属 FF15 site | 台帳 |
|---|---|---|---|
| 0x700A9A | 0xA28090 | 8（0x448E39 / 0x45AE4E / 0x4946D2 / 0x4947DE / 0x50A494 / 0x78246F / 0x99D997 / 0x9A1023） | `func_list_new` 未収録・`v155_union.csv` 行なし・dec ヘッダなし |
| 0x700E6E | 0xA28168 | 5（0x44FA7E / 0x983906 / 0x983978 / 0x9839EA / 0x98449F） | 同上 |
| 0x700F06 | 0xA282B0 | 4（0x403E33 / 0x405373 / 0x40F164 / 0x494B72） | 同上（直前 byte `C3` = 境界成立） |

- **v140 の前提「未知 22 = 0x9E27xx 帯・間接 call 由来」は不成立**（バグ由来）。
- **0x9E27xx 帯の真の呼び出し元**（本タスクの追加特定、`v162_probe15.py`）:

  ```
  0x981CB4: mov esi, 0xa283d0          ; 登録テーブル base − 4
  0x981CBB: mov edi, 0xa2f77c          ; end（1 past last）
  0x981CC5: mov eax, dword ptr [esi]
            test eax, eax
            je   0x981ccd
  0x981CCB: call eax                   ; <-- 登録関数へのレジスタ間接呼び出し
  0x981CCD: add  esi, 4
            cmp  esi, edi
            jb   0x981cc5
  ```

  - 消費側は **0x981C6B 起点（直前 byte `C3`）の CRT 初期化関数**。ループ手前で `push 0x98d7e1 ; call 0x981fb4`（`0x981fb4` = `atexit` 相当、`call 0x981f78; neg eax; sbb eax,eax; neg eax` で真偽化）→ **MSVC `__CRT_INIT` / `_initterm` 系**。
  - 対象テーブル = **`.rdata 0xA283D4 .. 0xA2F77C（29,608 B = 7,402 エントリ）**、値はすべて `.text` 0x9D7E40–0xA163C0 帯（先頭 `0xA1627A`、末尾 `0xA163C0`）。これは **C++ 動的初期化関数（`.CRT$XCU`）の配列**と同定。
  - 配列内関数の実例（`v162_probe_table7.py`）: `0x9E27B0: push 0xa44304('Heavy'); push 0xa442f0('sArmorWeightHeavy'); mov ecx, 0xb35ae4; call 0x419a70; push 0xa1b6a0; call 0x981fb4` = **設定/GMST 登録の動的初期化関数**。
  - **「E8 サイト 0」の正解**: 登録関数は `call eax`（レジスタ間接）で呼ばれるため E8/E9・imm32・FF15 のいずれにも現れない。表本体への参照も `esi`/`edi` へ**一度だけロードされる**だけなので、**表内アドレスの imm32 スキャンでは検出不能**（base 0xA283D0 / end 0xA2F77C は表の外側 1 word）。これが初版が誤帰属に落ち込んだ構造的理由。
  - 補足: `.text` の線形逆アセンブル（2,257,850 命令、`v162_probe_table9.py`）で `.rdata 0xA28000–0xA2A000` を参照する実オペランドは **231 アドレス・すべて 0xA28000–0xA283FF**（IAT 0xA28044–0xA28244 と jmp テーブル 0xA28250–0xA283BC）。表本体（0xA283D4–0xA2F778）への直接参照は **0 件**、`.bind`（実行可能 X=1、136,115 命令）からも **0 件**。参照は 0xA283D0/0xA2F77C 経由のみ。

#### (e) 裁定

- **V145 は修正版で消化完了**: call-origin 未ラベル **150 件 = known 147 + unknown 3**、未知 3 件は **FF15 17 site に全帰属（未特定 0）**。
- v140 の「222 件 / 未知 22 / 302 site」は **read_ptr バグ由来の数値として訂正**（バグ込みで 100% 一致することは「v140 と同一実装」の証拠として有効）。
- 0x9E27xx 帯については「間接 call 表経由」ではなく「**CRT 初期化ループ + 7,402 エントリの `.CRT$XCU` 配列**」が呼び出し元であり、これを特定した。
- バグの波及（memabs エッジ・coverage・P0–P3 全体）の再計算は **残点 R-k** として起票（本タスクでは call-origin 節のみ修正）。

### 3-4 [V146] terminator の FF E0-E7 欠落修正 — **設計確定・判定結果は不変（検証済）**

修正規則（`%TEMP%\opencode\v152_p4_term.py` の `term_new()`）:

1. **誤認の遮断**: `data[e-2] ∈ {EB, E0..E7, CF, F4}` による 2 B terminator 判定のうち、`data[e-3] == 0xFF` かつ `data[e-2]` が modrm `0xE0..0xE7`（mod=11, reg=/4 = jmp r32）のときは**拒否**（その E0 は `FF E0` の第 2 バイト）。
2. **正規検出の追加**: `data[e-2] == 0xFF` かつ `data[e-1] ∈ 0xE0..0xE7`（同 modrm 条件）なら **`FF E0-E7` = jmp reg を 2 B terminator として受理**。
3. **`FF D0-D7`（call reg）は terminator にしない**（call は fall-through 継続）。`.text` 内に **29,830 箇所**あり、旧・新どちらのルールでも受理しないことを明記。
4. 既存の他パターン（`ret`/`ret imm16`/`E9`/`FF 25`/`0F 0B`）は不変。

定量検証（`.text` バイト走査）:

| 検査 | 結果 |
|---|---|
| `FF E0-E7`（jmp reg）出現 | **279** |
| 旧ルールの誤認（E0 が FF の第 2 バイト） | **279**（= 出現数と 1:1） |
| 旧ルールが保持する正しい 2 B jcc/loop terminator | 102,178 |
| P0 候補（R1+adjacent） 旧 / 新 | **234,975 / 234,983（差 +8）**。差分 = 失 271 / 得 279（`FF E0` 直後の 1 B シフト分） |
| ground truth 生存（66 / 214 / 64 リスト） | 旧 **61/214/64** = 新 **61/214/64**（**不変**） |
| HOLD-6 の生成 | 0x4672D0 は旧=新とも **True**（旧: 誤認 `e=off(0x4672C9)`+CC ラン延長 / 新: **正しい `FF E0` terminator `e=off(0x4672C8)`** + 同 8 B ラン延長で同じ入口へ）他 5 件は新旧とも False（= 本来自生成されない＝E8 証拠依存のまま） |

- 裁定: **設計は上記 1–3 で確定**。影響は候補集合で ±271/279（全体の 0.12%）にとどまり、**ground truth・HOLD 判定とも一切変わらない**（v140 R4 の「影響は限定的・判定結果は不変」を実測で追認）。

### 3-5 [V147] Cat-3 三層差分 — **単位の混在を解消し文書化**

| 層 | 単位 | 値 | 出典 |
|---|---|---|---|
| L1 raw regions | 領域（region） | **16,660** | `v127_cat3_regions.json`（`cls` 分解: C:v86-overlap 10,047 / D:imm32-only 319 / F:noncode 4,860 / A:extref 110 / E:orphan 987 / B:ledger-nohdr-start 337） |
| L2 accepted | 領域（region） | **11,463** | L1 の cls ∈ {A, C, D, E}（= 16,660 − F 4,860 − B 337。`acc==ok` 11,800 とは **B 337 件の差**で一致することを確認） |
| L3 published Cat-3a | 個別入口（entry） | **10,261** | `v155_label_ledger_union.csv` の `Cat3` 列（= v127_scan の分類、raw union 38,375 − 除外 28,114） |

- **「accepted 11,463 − published 10,261 = 1,202」は単位の異なる数（region − entry）の減算であり意味を持たない**ことを明記（v140 R5 の推測「距離≥16B・偽境界・領域統合由来」はこの形では検証不能）。
- 住所レベルの実差分（本タスク実測）:
  - L3 10,261 のうち **10,197 が L2 accepted 領域内 / 11 が L1 の却下領域内 / 53 がどの L1 領域にも不在**（合計 10,261 で閉じる）。
  - L2 accepted 11,463 領域のうち **10,177 領域が L3 を ≥1 含む / 1,286 領域は L3 を 0 件**。0 件の理由 = **1,157 領域は seed 自体が存在しない**（E8/E9 ターゲットも padCC 境界も無い領域）/ **129 領域は seed はあるが入口フィルタで除外**（seedA 33 / seedB-only 128 / 台帳内 1 / dist<16 3）。
  - L3 で却下領域に入る 11 件はすべて **`cls=F:noncode` の領域**（例 0x6C30FE・0x9912C6・0x9B055A 等）= 領域単位の accept600 が short/no-term/bad-insn で落ちる一方、**入口単位では accept=ok を通過**した格差（領域 accept と入口 accept の適用範囲差）。
  - L3 でどの L1 領域にも不在の **53 件**は、隣接領域の `lo/hi` envelope 内 16 + 領域間の未カバー gap 37（例 0x4143BB: 前領域終端 0x4136FF から 3,260 B 後、次領域開始 0x414980 まで 1,477 B）。→ **region ファイルの生成が全 gap を網羅していない**（≈領域統合/間引き）ことが 53 件の正体。
- 裁定: 三層の数値・単位・差分理由を上記の通り確定。以降の突合では「L1/L2 = region 数、L3 = entry 数」と明記すれば食い違いは再発しない。

### 3-6 [v133-A] MinHash near-dup（BA 298 組）— **初実施完了（21,597 本・決定的ハッシュ）**

- 手法: 各関数を「入口から最初の ret/jmp/int3 まで（≤600 B）の **mnemonic 列**」として線形デコードし、**k=4 の mnemonic シングル**（`zlib.crc32`・PYTHONHASHSEED 非依存の決定的ハッシュ）を作成 → **MinHash 64 次元 / LSH 16 バンド×4 行**で候補ペア生成 → 精確 Jaccard ≥ **0.5** で検証 → union-find でクラスタ化。入力は `v133_dup_results.csv`（読取専用）。
- 測定（`%TEMP%\opencode\v152_p6_out.txt`）:

| 検査 | 結果 |
|---|---|
| 対象 21,597 本のうち比較可能（≥4 命令） | **18,826** / シングル無し **2,771**（2 命令スタブ等 = 比較不能層） |
| LSH 候補ペア → 検証ペア（J≥0.5） | 206,250 → **143,744** |
| near-dup クラスタ（≥2） | **1,386 / 8,778 成員**（最大 2,069・次 201/179/158/154） |
| v133 層との整合 | BA 組 **333 / 4,155**、BA のうち BS を持たない組 **298 / 4,034 件** = **v133 の数値と完全一致**（母数確認） |
| **BA 298 組の復元率** | **281/298 組が単一 MinHash クラスタに完全包含**（94.3%）。split 17 組のうち **16 組（計 2,162 成員）は全員「比較不能（<4 命令）」**（BA0001 = 2,056 + 残 15 組 = 106）で MinHash 側の観測不能が原因 |
| split 17 の唯一の例外 | **BA0002（634 成員・0x9D8020 tail 帯）**: 比較可能だが検証ペア 0（roots=634）。BA は即値抽象のバイト骨格一致を拾うが mnemonic 4-gram では J<0.5（first-exit≤600B 観測 vs BA の全体本文観測の差）→ **単一の未解明 split = 残点 R-b** |
| BA ペアの検証率 | 比較可能ペア **212,362 / 検証 11,701（5.5%）** — うち **200,361（= BA0002 の 634C2）が BA0002 由来で全未検証**。BA0002 除外なら **11,701 / 12,001 = 97.5%** |
| **MinHash が新たに拾うもの** | BA クラスタ違いを跨ぐ検証ペア **42,082** / TS クラスタ違いを跨ぐ **80,905**（= BA/TS が逃した near-dup の実体量） |
| gap357（357 本）との跨り | gap⇔gap外 両含むクラスタ **13（568 成員）**・cross ペア **4,347**。gap 成員の **276/357（77%）** が ≥2 クラスタ所属（v133 の EX/TS/BS/BA では 134/357 のみ） |

- 例（BA が逃した同一性・J=1.00）: `00A277B0` ↔ `00A27840 … 00A27A10`（BA0013 成員群）— **命令列完全同型・即値のみ相違**の組を MinHash が拾う。
- 裁定: **v133 残点 A は「実施済」に更新**。BA 298 組の 94.3% が near-dup として復元、残り 16 組は比較不能・1 組（BA0002）は観測定義差による未解明。mnemonic 抽象により即値・レジスタ差を吸収できるため「命令挿入・レジスタ差分を含む near-dup 未検出」の課題は解消。比較不能 2,771 本は k≤3 への縮小または v133-H（thunk 連鎖正規化）と併せることが次の手。
- **成果物 CSV（タスク指定）**: クラスタ明細を `%TEMP%\opencode\v162_minhash.csv` に書き出し（`v162_minhash_csv.py` = `v152_p6_minhash.py` を runpy で再実行して出力を差し替え。数値は前回実行と完全一致: 比較可能 18,826 / 検証 143,744 / クラスタ 1,386 / 8,778 成員 / BA298 復元 281 / gap cross 13・4,347）。列: `mh_cluster, mh_size, va, ba_cluster, bs_cluster, ts_cluster, gap357, comparable, ba298_group, ba298_recovered`（**1,386 クラスタ / 8,778 行 / 294,284 B**）。

### 3-7 [v133-D] 本文なし 8 件と Cat-3 対応 — **8/8 が Cat-3b（排他分類で確定）**

8 件すべてについて実測（`%TEMP%\opencode\v152_p7_out.txt`）:

| VA | union CSV | L1 領域 | published L3 | E8/E9 caller | imm32 |
|---|---|---|:-:|---|---|
| 0x815DB0 | `Cat3b=1` / `ledger-fun-no-header` | [0x815C21,0x815FDF) **A:extref** ok | **No** | 2（0x7C872D/0x7D126A） | 0 |
| 0x820C00 | `Cat3b=1` | [0x820C00,0x821440) F:noncode no-term | **No** | 2（0x7C8775/0x7D12B2） | 1 |
| 0x828280 | `Cat3b=1` | F:noncode no-term | **No** | 2 | 0 |
| 0x82D990 | `Cat3b=1` | F:noncode no-term | **No** | 2 | 0 |
| 0x836810 | `Cat3b=1` | F:noncode no-term | **No** | 2 | 0 |
| 0x85E660 | `Cat3b=1` | F:noncode no-term | **No** | 2（0x7FAAC0 E9 / 0x7FECCC E8） | 0 |
| 0x87AD10 | `Cat3b=1` | F:noncode no-term | **No** | **0** | 1 |
| 0x884D50 | `Cat3b=1` | F:noncode no-term | **No** | **0** | 1 |

- 構造: 8 件はすべて**「台帳開始点自身」で、次台帳まで 12.8–30.3 KB の gap の先頭**。台帳登録済（Ghidra は関数と認識）だが decompiled.c に**定義ヘッダが無く本文も無い**。
- **対応関係の裁定: Cat-3a（10,261「台帳にも無い」）とは定義上排他**で、8/8 は **Cat-3b（365「台帳のみ・ヘッダ無し」）の部分集合**。ゆえに「v127 Cat-3 との対応」は **Cat-3b クラスへの一意分類**であり、対応表は既存の `v155_label_ledger_union.csv`（Cat3b 列）で 8/8 充足。v133 が未特定としていた問はこれで決着。
- 残る副次問: 0x87AD10 / 0x884D50 の caller が E8/E9 0 件（imm32 各 1 のみ）であることの登録元特定 → **残点として起票（R-h）**（v127 R2「Cat-3b 365 件の decompiled 欠落原因」と同一系列）。

### 3-8 [v133-E] 名前付きヘッダ 684 vs 767 — **767 が正・「v127 の 684」は出所誤り（v090 由来）と訂正**

- 本タスクの単一パス計数（`// <name> @ 0x<addr>` 全走査）: **all 21,232 = FUN_* 20,465 + named 767**、named の一意名 **659** → **v133 の 767/659 を再現**。
- named 767 の **排他的**内訳（本計数）: `thunk_FUN_*` **100** + バッククォート名 **54** + `FID_conflict:*`（backtick を含まないもの）**16** + plain **597** = **767**（`FID_conflict:` 20 件のうち 4 件は backtick も含む重複計上）。v155 の 100/50/20/597 とは backtick と FID の数え方の 4 件差のみ。
- **出所訂正**: `tmp/re/v127_labelless_cat3.md` L17 は「`// 名前付き @ 0x` ヘッダ = **767**、**v090 が 684 と記載（+83 の乖離・v127 残点 R1）**、VA 集合は台帳 non-FUN 行 767 と完全一致、distinct 659」と明記している。→ **684 の持主は v127 ではなく v090**であり、v133 残点 E の「v127 の 684」という帰属は誤り。v127 段階で 767 に決着済みのところを v133 が再検出した形。
- 第 3 の数字 `v127_cat3_out.txt` の `named=646 / total=21,226`（FUN=20,460 + thunk_FUN=100 + FID_conflict=20 + named=646）は **ヘッダ解析をカテゴリ分けした v127_cat3_scan 側の別口径**（本単一パスと 6 件差: FUN 20,465↔20,460、named 767↔646+100+20）。
- 裁定: **767（VA）/ 659（一意名）を正**（台帳 non-FUN 行 767 と一致する v127 の結論を独立再現）。684 は **v090 の旧記載**として訂正履歴に残す、646 はカテゴリ定義の別口径として併記。以降は `thunk_FUN_` を named に含めるか否かを先に定義してから数える（本タスクは v155/v127 の 767 口径を採用）。

### 3-9 [v133-B / v133-C] 本タスクでの裁定（7 点外の補足）

- **B（境界規則の残余地・「直前に終端命令なし」1,376 件）**: 全数決着は Ghidra `Function.getBody()` 突合が必要で **本タスクの禁止事項（Ghidra 再スキャン禁止）により不可 → 残点維持（R-f）**。代表 2 件を代替精査した結果、どちらも「1 B の CC ラン + 直前に終端命令なし」で、ラン直後 `0x402D52`（`call 0x9811E2` の開始）/ `0x4048FD` は**台帳にも統合表にも非登録のコード位置**（2/2）→ 「未請求の隣接コード」仮説は支持されたが独立エントリの実在は未証。
- **C（`/OPT:ICF` 有無）**: **PE 単体では判定不能（据え置き・R-g）**。COFF/PE にはリンカの ICF 設定が保存されず、OBJ/リンカログが無い限り「ソース重複」と「リンカ折り畳み」は区別できない。弱い傍証として本文同一の BS 組 12 組が**別 VA に残存**していることは「少なくともそれらは ICF 対象外（非 COMDAT）」を示すにとどまる。

---

## §4 結論（3行）

1. **C 群 8 件（18 site）の呼出し元は padCC 境界の未ラベル wrapper として全数復元、保留 6 件は「ラベル済み台帳関数から線形着地する実関数」で 6/6 最終確定**。P3 call-origin は v140 の数値（222 / 未知 22 / 帯 0x9E27xx）をバグ込みで 100% 再現した上で、**その帰属計算に `read_ptr()` の +0xE00 ズレ（v140 原本由来）を発見・撤回**し、セクション定数で修正して **150 件（known 147 / 未知 3）に確定、未知 3 件は FF15 17 site 全帰属**とした。0x9E27xx 帯の真の呼び出し元は **CRT 初期化ループ 0x981CCB の `call eax` と `.rdata 0xA283D4–0xA2F77C` の 7,402 エントリ配列（`.CRT$XCU`）**と同定した。
2. **terminator の FF E0-E7 修正（誤認 279 件の遮断＋正規 279 件の追加、P0 差 −271/+279、ground truth 61/214/64 は不変）と Cat-3 三層差分（L1 16,660 region / L2 11,463 region / L3 10,261 entry の単位分離＋住所レベル差分 10,197+11+53・10,177+1,286）を文書化**し、以降の数値食い違いを構造的に解消した。
3. **MinHash near-dup を初実施（比較可能 18,826・検証 143,744 ペア・1,386 クラスタ）して BA 298 組の 281 組（94.3%）を復元、本文なし 8 件は 8/8 が Cat-3b（Cat-3a と排他）で対応表は v155_union.csv により充足、名前付きヘッダは 767/659 が正（684 は v090 由来の旧記載で v127 段階で 767 に決着済み＝v133 残点 E の帰属を訂正）**と裁定した。クラスタ明細は `%TEMP%\opencode\v162_minhash.csv`（1,386 クラスタ / 8,778 行 / 294,284 B）に書き出した。

## §5 残留不明点

| # | 残点 | 優先度 | 内容 |
|---|---|---|---|
| R-a | C 群 wrapper の上流 | 中 | 復元した 18 個の wrapper は E8/E9 サイト 0 件で `.rdata` ポインタ表（0xAE35C8 / 0xAFDD90 / 0xAFE5E0 / 0xAFE834 等）参照のみ。**表の登録コード側**（誰が登録するか）は未特定 → V145 パイプライン（imm32 突合）で追跡可能な形 |
| R-b | BA0002（634 成員・0x9D8020 帯） | 中 | MinHash（mnemonic 4-gram・first-exit≤600B）でペア検証 0。BA の全体本文抽象と観測範囲が異なるため。v133-H（thunk 連鎖正規化）と併せて再観測要 |
| R-c | 比較不能 2,771 本（<4 命令） | 低 | 2 命令スタブ族（BA0001 2,056 ほか）。k≤3 への変更または FWD2 構造（`mov ecx,X;jmp`）での正規化が必要 |
| R-d | L3 の 53 件が L1 領域外 | 低 | `v127_cat3_regions.json` の領域生成が未カバー gap を残す（16 は lo/hi envelope 内、37 は領域間 gap）。領域ファイル再生成時の確認事項 |
| R-e | L3 ⊂ 却下領域の 11 件 | 低 | すべて `cls=F:noncode`。領域 accept と入口 accept の適用範囲差（入口側が正しければ F:noncode の領域分類が粗い） |
| R-f | v133-B（境界規則残余 1,376 件） | 中 | Ghidra 突合必須（禁止事項）。代表 2 件は「未請求コード位置」を支持（2/2）だが実在未証 → V153+ |
| R-g | v133-C（/OPT:ICF） | 低 | PE 単体で判定不能・据え置き（OBJ 不入手なら永続） |
| R-h | Cat-3b 365 件の decompiled 欠落原因 | 中 | 本文なし 8 件を含む。0x87AD10 / 0x884D50 は E8/E9 caller 0（imm32 のみ）で登録元未特定（v127-R2 と同一系列） |
| R-i | V148（accept フィルタの再現率コスト回収） | 中 | v140 R6。TODO 152 行の出典は V143–V147(5) のため**本タスク範囲外**として起票のみ（未着手） |
| R-j | v155 S4（第 7 入力源の L7 層化・統合表 11 件追加） | 低 | 台帳/統合表への追記は分析専任のため**実施しない**（V159 起票済みのまま据え置き） |
| **R-k** | **`read_ptr()` の +0xE00 ズレの波及全計算** | **高** | `raw[va − ImageBase]` は `v140f2_cascade.py` L121–125（および v140 系 step2–step6 / v140b–v140f 系すべての `read_ptr`）に**共通して存在**。`.text` +0xC00 / `.rdata` +0xE00 / `.data` +0x1400 の誤解決で、walk の `memabs` エッジ（call-origin 222 中 6,210 件）・coverage 78.13%・P0–P3 全体・Cat-3/未知の分類が**すべてこのバグの影響下**にある。本タスクは call-origin 節のみ修正（§3-3）したため、**v140 の派生数値全体の再計算**が次タスクの最優先。〔**2026-10-28 v165 により前提訂正・波及調査完了**: バグは **v140b/c/d/e/f2 の 5 本のみ**（v140 系 step3/4/5・v140f_final・v140f3_64 は `pe.get_data`=正、step1/2/6 は read_ptr 無し＝本文「step2–step6 / v140b–v140f 系すべて」は**過大**だった）。影響は **P2/P3・未ラベル・origin mix・bucket・F2 拒否・Cat-3@P3 の 10 項目に限定**・他は不変（P0/P1/P4/P5・GT ゼロ損失・site 状態・A41/B15/C8）。coverage 78.13% は v140c（バグ版）出力値で**公表値 78.10% は正**。「memabs エッジ 6,210 件」は v165 未計測（代用計測: seen 差 1,208 / P2 対称差 ±33 / P3 対称差 ±58）。**v140 派生数値の全体再計算は v165（`tmp/re/v165_v140_recompute.md` + `v165_recompute.csv`）で完了**・訂正適用は v169（本ファイル R-k 行および `v140_e8_66_finalization.md` へ反映済み）。〕 |
| **R-l** | **`.CRT$XCU` 登録配列（0xA283D4–0xA2F77C・7,402 エントリ）** | 中 | CRT 初期化ループ `0x981CC5–0x981CD2`（`call eax`）が消費する動的初期化関数配列。値は `.text` 0x9D7E40–0xA163C0 帯（未ラベル領域）で、**配列内の関数は E8/E9・imm32・FF15 いずれにも現れない**ため台帳・E8 候補・Cat-3 のいずれにも拾われない。配列の用途確定（GMST/設定登録か否か）とエントリ単位の台帳化候補抽出 → 未着手。 |
| **R-m** | **未知 3 件 0x700A9A / 0x700E6E / 0x700F06** | 低 | IAT スロット 0xA28090 / 0xA28168 / 0xA282B0 の値。`func_list_new`・`v155_union.csv`・decompiled ヘッダすべて不在で**台帳未登録のまま**。FF15 17 site への帰属は完了（未特定 0）したが、関数名・役割の確定は未着手。 |

## §6 自己検証

- **`python "%TEMP%\opencode\probe_harness.py" selftest` → 4/4 PASS**（前回実行に加え **本回 2026-10-28 にも再実行し ALL PASS**。`bytes@0x504050` / `bytes@0x4FB580` / `string@0xA7035C` / `opid0x0015 impl`）。
- **内部整合（再現・一致数）**:
  - P3 cascade（バグ込み再現）: P3 **58,935/58,935**・未ラベル **40,724/40,724**・origin mix **40,502+222**・内訳 **147/53/22** — v140 と 4 項目全一致（＝同一実装）。
  - P3 cascade（**read_ptr 修正版** `v162_p2fix_out.txt`）: P1 **156,933 不変** / P2 **111,305**（+29）/ P3 **58,989**（+54）/ 未ラベル **40,778**（+54）/ mix **40,628 + call 150** / 内訳 **147 + 0 + 3** / FF15 帰属 **17 site・未特定 0**。差分の説明: 誤解決 → 正解決で `call [abs]` の先が 0x9E27xx 帯から 0x700A9A 帯へ入れ替わった。
  - **〔2026-10-28 v165/v169 追記〕** 上記 read_ptr 修正版 **P2=111,305 / P3=58,989** は v165 の独立再計算（`v165_cascade.py` fixed 再実行）と**完全一致（追認）**。P0 の 234,974↔234,975（p2fix）の差は `.text` スライス長差（Misc_VirtualSize vs SizeOfRawData）由来で **read_ptr 無関係**。
  - **read_ptr バグの実測**: `call dword ptr [0xa28090]` @0x448E39 → 正 **0x700A9A** / 誤 **0x9E27F0**（+0xE00）。セクション定数 `.text 0x400C00` / `.rdata 0x400E00` / `.data 0x401400`。
  - **CRT 登録配列**: `0xA283D4–0xA2F77C` = **29,608 B / 7,402 エントリ**、ループ `mov esi,0xa283d0` / `mov edi,0xa2f77c` / `call eax` @**0x981CCB**。`.text` 線形逆アセンブル 2,257,850 命令で `.rdata 0xA28000–0xA2A000` の実参照 **231 アドレス＝すべて 0xA28000–0xA283FF**（表本体への直接参照 0）、`.bind`（X=1・136,115 命令）からも 0。
  - C 群復元: **18/18 site** が padCC 境界 + site 完全着地 / 台帳起点からの線形着地 0/18（v140 の unreached 判定と一致）。
  - 保留 6: **6/6** が台帳起点→site 线形着地 + forward accept ok + 外部 E8 1 件、統合表未収録 **6/6**（v155「11 件未収録」の 6 件と一致）。
  - FF E0-E7: 誤認 **279 = 出現 279**（1:1）、P0 **234,975 / 234,983**、GT 生存 **61/214/64 = 61/214/64**（新旧一致）。
  - Cat-3: L1 **16,660 = 10,047+319+4,860+110+987+337**、L2 **11,463 = 16,660−4,860−337**、L3 内訳 **10,197+11+53 = 10,261**、L2 分割 **10,177+1,286 = 11,463**、seed 再導出 **33,098/17,921/38,375 = v127 と完全一致**。
  - MinHash: BA **333/4,155**・BS を持たない BA **298/4,034** = v133 と一致、BA298 内訳 **281+17 = 298**、比較可能 BA ペア **200,361（BA0002）+12,001 = 212,362**、split 16 組 **2,056+106 = 2,162 成員**。
  - 本文なし 8: **8/8 Cat-3b / 0/8 Cat-3a / 8/8 L1 領域内**（8 で閉じる）。
  - 名前付きヘッダ: **20,465+767 = 21,232**（単一パスで閉じる）、排他内訳 **100+54+16+597 = 767**。
- 新規スクリプト（すべて `%TEMP%\opencode\`）: 前回 `v152_p1_callers.py` / `v152_p1b_evidence.py` / `v152_p2_cascade.py` / `v152_p4_term.py` / `v152_p5_cat3.py` / `v152_p6_minhash.py` / `v152_p7_nobody.py`（+ `v152_probe1..15.py`）、**本回 `v162_minhash_csv.py` / `v162_verify.py` / `v162_p2fix_cascade.py` / `v162_probe_table.py`・`table2..7.py` / `v162_probe8..15.py`**。出力: `v152_p1_out.txt` … `v152_p7_out.txt`、**`v162_p2fix_out.txt` / `v162_minhash.csv` / `v162_minhash_rerun.log`**。
- **本回の追記（中断対策どおり随時追記）**: 前回セッションが本ファイルを 2026-10-27 22:55 に新規作成済みだったため、本回は**上書きではなく追記**（§3-3 の全面訂正、§4-1/§4-3、§5 に R-k/R-l/R-m、§6、§7）。既存 `tmp/re/*.md` のうち本ファイル以外は無編集。
- 禁止事項の遵守: `docs/`・`TODO_re49.md`・共有台帳（`func_list_new.txt` / `cache/named_funcs.txt` / `v133_dup_results.csv` / `v155_union.csv` / `v155_label_ledger_union.csv`）・`GT_CHEATSHEET.md`・他成果物（`v140_*` / `v133_*` / `v127_*` / `v155_*` ほか全 `tmp/re/*.md`）・git・Supermemory・sync は**無編集**。ESM 再スキャンなし・Ghidra 再スキャンなし。本ファイルは前回セッションの新規作成物を**本回は追記のみ**（上書きせず §3-3/§4/§5/§6/§7 を更新）。

## §7 Android 移植への示唆

移植側では「ラベル無し = 未実装」ではなく **(a) 実在証明済みの未ラベル wrapper（C 群 18 個・`mov/push/call/pop/ret` 型）→ 先にスタブ化、(b) ラベル済み台帳から呼出される未登録実体（保留 6 件）→ 統合表への追記候補（V159 L7）を優先して実体を移植、(c) CRT 初期化ループ 0x981CCB が `.rdata 0xA283D4–0xA2F77C`（7,402 エントリの `.CRT$XCU`）から `call eax` で起動する動的初期化関数群（0x9E27xx 帯を含む未ラベル領域）→ **移植時はこれらを「初期化フック」として一括登録し、`unimplemented(name, va)` ログは表エントリ単位で落とす**（従来の「FF15 表経由」という想定は §3-3 訂正により誤り）、(d) IAT スロット 0xA28090/0xA28168/0xA282B0 の未知 3 件 → 未登録のままなので先に名前付きスタブ化、の 4 層で未実装ログを分類できる。terminator の FF E0-E7 修正は境界生成ツール側の話で移植コードには影響しないが、**移植リポジトリでエントリ境界を再生成するツールを書く場合は本修正（§3-4）を最初から取り込む**こと（候補差 0.12%、ground truth 不変）。**ポインタ解決を再実装するツール（テーブル走査・間接 call 解決）では VA→file offset を必ずセクション定数（`.rdata` const = 0x400E00 等）で行い、`va − ImageBase` は使わないこと**（§3-3 の +0xE00 ズレ）。MinHash の near-dup クラスタ（1,386 / 8,778 成員）は「同じ実装を別名で数回移植する」事故の予防に使える——特に gap⇔gap外 13 クラスタ・4,347 ペアは Ghidra 未登録と登録済みで同一実装が並ぶ箇所であり、stub 実装レビューで二重実装しやすい地点を指す。本文なし 8 件（Cat-3b）は**デコンパイル本文すら無い**ため移植時の参照元は `v155_label_ledger_union.csv` の `Cat3b` 列をマーカーにする（実装は行わない）。
