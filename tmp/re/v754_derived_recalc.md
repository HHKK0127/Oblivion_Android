id: v754
title: v754 — 派生値再計算の発火位置（起点: `FUN_00548020` HP 式 / 再計算 `FUN_005222D0`）
claim: 起点裁定: tmp/re/v714_attr_layout.md（HP 式・ATTR 16B）、v636_health_formula_ruling.md（FUN_00548020）、v411_attr_bonus_ruling.md・v412_iVar10_source_ruling.md（FUN_005222D0＝
status: confirmed
kind: 確定
targets: 0x596A00, 0x5222D0, 0x523F40, 0x447300, 0x52263C, 0x5C28F0, 0x44733A, 0x66C551, 0x52268E, 0x5C2A54, 0x66C200, 0x4471A0
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象アーティファクト: `Oblivion.exe` v1.2.0416（Steam）7,898,624 B、md5 **`cdd2f0c5eff198d4f26b7b5b54ce4930`**、ImageBase `0x400000`（先頭で再確認済み）。"}
  - {target: 00548020, status: hypothesis, text: "- **計算箇所 = `FUN_00548020`（`0x548020`）**: `FILD [esp+8]; FMUL [0xB37720](=fPCBaseHealthMult 2.0); JMP 0x9828c0`（`v636`）＝PC base health = Endurance×2.0。"}
  - {target: 0x52263C, status: hypothesis, text: "| 1 | `0x52263C` | `e8 df 59 02 00` | `FUN_005222D0`（`0x5222D0`） | 再計算本体。`bVar18`（PC）分岐で health を計算 |"}
  - {target: 0x5E2266, status: hypothesis, text: "| 2 | `0x5E2266` | `e8 b5 5d f6 ff` | `FUN_005E2210`（`0x5E2210`、AV getter。v451） | AV index 8 の float 取得（読み手） |"}
  - {target: 00548020, status: hypothesis, text: "- → **「計算箇所を含む関数」= `FUN_00548020`（呼び出し元 2）**。再計算の発火を論じる対象は、この呼び出しを含む **`FUN_005222D0`（呼び出し点 `0x52263C`）**。"}
  - {target: 005222D0, status: hypothesis, text: "- `FUN_005222D0` の入口ガード `[確定(命令)]`: `0x5222E4 cmp [edi+0xE8],0 / je 0x522759`（race null）＋ `0x5222F5 cmp [edi+0x104],0 / je 0x522759`（class null）→ **race と class の両方が非 null のときだけ**本体が走る。"}
  - {target: 005222D0, status: hypothesis, text: "### 2. 再計算 `FUN_005222D0`（`0x5222D0`）の全呼び出し元 = 8 件"}
  - {target: 0x5222d0, status: hypothesis, text: "objdump `call 0x5222d0` grep = **8 件**。`0x5222D0` の値は `.text/.rdata/.data` にデータとして 1 件も出ない → **8 件で網羅** `[確定(命令)]`（§陰性対照 NC-1）。"}
  - {target: 0x44733A, status: hypothesis, text: "| 1 | `0x44733A` | `e8 91 af 0d 00` | `0x447336 6a 00` | **0** | `0x447300` | actor 反復 sweep（`FUN_00447300`） |"}
  - {target: 0x50AB73, status: hypothesis, text: "| 2 | `0x50AB73` | `e8 58 77 01 00` | `0x50AB6F 6a 00` | **0** | `0x50AAA0` | script opcode **DuplicateNPCStats（0x114F）** |"}
  - {target: 0x50C77C, status: hypothesis, text: "| 3 | `0x50C77C` | `e8 4f 5b 01 00` | `0x50C778 6a 00` | **0** | `0x50C6E0` | script opcode **SetClass（0x10F0）** |"}
  - {target: 0x50CF9D, status: hypothesis, text: "| 4 | `0x50CF9D` | `e8 2e 53 01 00` | `0x50CF99 6a 00` | **0** | `0x50CD30` | script opcode **SetLevel（0x1133）** |"}
  - {target: 0x523FF4, status: hypothesis, text: "| 5 | `0x523FF4` | `e8 d7 e2 ff ff` | `0x523FF0 6a 00` | **0** | `0x523F40` | actor sub-object reset＋class 再適用（正式名 `[未確定]`） |"}
  - {target: 0x596AE5, status: hypothesis, text: "| 6 | `0x596AE5` | `e8 e6 b7 f8 ff` | `0x596AE1 6a 01` | **1** | `0x596A00` | **ClassMenu（0x406）確定 callback** |"}
  - {target: 0x5C29E6, status: hypothesis, text: "| 7 | `0x5C29E6` | `e8 e5 f8 f5 ff` | `0x5C29E2 6a 01` | **1** | `0x5C28F0` | **RaceSexMenu（0x40C）commit**（v696） |"}
  - {target: 0x5C2AC0, status: hypothesis, text: "| 8 | `0x5C2AC0` | `e8 0b f8 f5 ff` | `0x5C2ABC 6a 01` | **1** | `0x5C28F0` | 同上（両枝で呼ぶ。v696 §4） |"}
  - {target: 0x50AAA0, status: hypothesis, text: "- 註（境界）: `docs/Oblivion_decompiled.c` の Ghidra 関数境界は objdump `int3` 境界と 4 箇所で食い違う（#2 `0x50AAA0`、#3 `0x50C6E0`、#5 `0x523F40`、#6 `0x596A00`）。本ノートは **objdump を正**とした。`v411` の旧呼称（#1「record load 0x4471A0」#5「skill band 0x523F40」#6「chargen `FUN_00596980`」）は、呼び出し点の所属関数がずれている（実所属は表のとおり）。"}
  - {target: 0x50AB7C, status: hypothesis, text: "- 各 opcode handler は内部に複数の `ret`（早期 return）を持つ（`0x50AB7C`/`0x50C785`/`0x50CFAA` が末尾、直後 `int3`。`0x50AAE0`/`0x50C720`/`0x50CDBF` は途中の早期 return）。呼び出し点はいずれも末尾ブロック側。"}
  - {target: 0x522684, status: hypothesis, text: "- `0x522684 cmp BYTE PTR [esp+0x30],0x0; 0x522689 jne 0x522706` = `if (param_2 == 0)` 分岐 `[確定(命令)]`。"}
  - {target: 0x52268E, status: hypothesis, text: "- `0x52268E call 0x519C50` → `[Player+0x84] = health`（AV#8 Health、v427）"}
  - {target: 0x5226AE, status: hypothesis, text: "- `0x5226AE call 0x467290` → `[Player+0x24+8] = magicka`（AV#9）"}
  - {target: 0x522701, status: hypothesis, text: "- `0x522701 call 0x4672B0` → `[Player+0x24+0xA] = fatigue`（AV#10）"}
  - {target: 005C3BE0, status: hypothesis, text: "- slider handler `FUN_005C3BE0`（RaceSexMenu vtable slot 8、`v684` §2）には `call 0x5222d0` が無い（8 件に不在）。"}
  - {target: 0x5C3C61, status: hypothesis, text: "- slider が書くのは marker の `user9` のみ（`0x5C3C61`/`0x5C3C7A`/`0x5C3C8C` の SetFloat 3 回、`v684`）。値は XML `_value_scrolled_to` が決め、効果は live tick（`v691`）で反映。"}
  - {target: 005C28F0, status: hypothesis, text: "- #7/#8 `FUN_005C28F0` は RaceSexMenu の Done/commit（Done → 名前検証 → `0x5C2BA0` → Yes → `0x5C28F0`。spec §6 / `v696`）。"}
  - {target: 0x596A00, status: hypothesis, text: "- #6 `0x596A00` は `0x5970A6 push 0x596A00; 0x5970AC call 0x579C10`（`FUN_00579C10`＝message_menu 汎用 Yes/No ダイアログ）＝ **Yes 時に発火する確定 callback**。"}
  - {target: 0x447300, status: hypothesis, text: "| **ロード / グローバル sweep** | **有**（`param_2=0`、derived 書込） | `0x447300`（`FUN_00447300`）が actor を反復し PC flag（`[obj+0x28]>>7&1`）で `FUN_005222D0(0)`。`FUN_00447300` の呼び出し元 = 5 件（`0x40EBAA`/`0x40F45D`/`0x466990`/`0x500CF3`/`0x66C551`） |"}
  - {target: 0066C200, status: hypothesis, text: "| **chargen commit** | **有**。直接は `param_2=1`（derived 無し）だが、同時に `FUN_0066C200` を呼び、そこから derived に到達 | RaceSex commit `0x5C28F0` → `0x5C2A54 call 0x66C200`。ClassMenu 確定 `0x596A00` → `0x596B4B call 0x66C200` |"}
  - {target: 005222D0, status: hypothesis, text: "| **levelup** | **`FUN_005222D0` を経由しない**（別経路で health 直書） | `FUN_0066C200` @`0x66C546` が `FUN_00519C50` を直接呼ぶ。計算 = `0x66C513` Endurance（attr5） × `0x66C52C fld [0xB37708]`（`fStatsHealthLevelMult`=0.1） ＋ `0x66C51C FUN_00519C10`（level）→ `0x66C53E` round |"}
  - {target: 0066C200, status: hypothesis, text: "- 補（commit の derived 到達）: `FUN_0066C200` の末尾 `0x66C551 call 0x447300`（= 上記 sweep）→ そこで `FUN_005222D0(0)`（`0x44733A`）に入り derived を書く。よって commit 経路は **`FUN_005C28F0` → `FUN_0066C200` → `FUN_00447300` → `FUN_005222D0(0)`** の順で HP まで到達する `[確定(命令)]`。"}
  - {target: 00468AD0, status: hypothesis, text: "- 属性 8（index 0..7）: `base=FUN_00468AD0(attr)` → class primary/secondary に ＋5（GMST `0xB362E4`/`0xB362EC`、既定 5.0）→ clamp100 → `FUN_00468AF0` で byte SET（`0x52249D`）。"}
  - {target: 0x14, status: hypothesis, text: "- skill 21（index 0..0x14）: major ＋25／非 major ×0.1＋5／spec ＋0.5×base＋5／race skill bonus（`[Player+0xE8]+0x50` の 7 対）→ clamp100 → `[Player+0xEC+idx]`。"}
  - {target: 0046ABF0, status: hypothesis, text: "- 通知 `FUN_0046ABF0(0x200)`（`0x5225E2`）。"}
  - {target: 0x84, status: hypothesis, text: "- **`param_2==0` のときだけ**: derived 3 値 — Health `[Player+0x84]`（`0x52268E`）／Magicka `[Player+0x24+8]`（`0x5226AE`）／Fatigue `[Player+0x24+0xA]`（`0x522701`）。"}
  - {target: 005222D0, status: hypothesis, text: "- `FUN_005222D0` の属性段は `base = FUN_00468AD0(attr)`（**既存 byte の読み取り**、`0x52249D`）であり、**RACE ATTR デルタ（`[race+0x74]`/`[race+0x80]`、`v714`）を関数内で加算しない**。加算するのは class primary/secondary（`0xB362E4`/`EC`、既定 5）のみ。"}
  - {target: 005C28F0, status: hypothesis, text: "- 距離の実測（RaceSex confirm 経路）: `確定(cb)` → `FUN_005C28F0` → `FUN_0066C200`（`0x5C2A54`）→ `FUN_00447300`（`0x66C551`）→ `FUN_005222D0(0)`（`0x44733A`）= **3 関数跨ぎ** `[確定(命令)]`。"}
  - {target: 00548020, status: hypothesis, text: "| 計算箇所とそれを含む関数 | `FUN_00548020`（`0x548020`）。再計算本体は `FUN_005222D0`（呼び出し点 `0x52263C`） | §1 | `[確定(命令)]` |"}
  - {target: 00548020, status: hypothesis, text: "| `FUN_00548020` 呼び出し元 | **2**（`0x52263C` / `0x5E2266`） | §1 | `[確定(命令)]` |"}
  - {target: 0x5222d0, status: hypothesis, text: "- **NC-1（呼び出し元 8 件で網羅）**: objdump `call 0x5222d0` = **8**。加えて `0x5222D0` の値が `.text/.rdata/.data` にデータとして 1 件も出現しない（PE セクション走査、6 セクションすべて）→ **間接呼び出しは存在しない**。判定: **PASS**。"}
  - {target: 0x52268E, status: hypothesis, text: "- **NC-2（`param_2` の差分が実在）**: 同一再計算関数で、`param_2==0`（#1-5）は `0x52268E call 0x519C50` を踏むが、`param_2!=0`（#6-8）は `0x522689 jne 0x522706` で derived 塊を飛ばす。push 定数（`6a 00`/`6a 01`）の違いで書込有無が変わる。判定: **PASS**。"}
  - {target: 0x5C3BE0, status: hypothesis, text: "- **NC-3（slider 経路が再計算を呼ばない）**: RaceSex の slider handler `0x5C3BE0`（RaceSexMenu vtable slot 8）と click handler `0x5CC200` のいずれも 8 件の call site に現れない。slider が書くのは marker `user9` の SetFloat 3 回のみ（`v684` §2）。→「**slider 変更ごと**」仮説を否定。判定: **PASS**（negative）。"}
  - {target: 0x596A00, status: hypothesis, text: "- **NC-4（`0x596A00` は Yes cb）**: `0x5970A6 push 0x596A00; 0x5970AC call 0x579C10`（`FUN_00579C10`＝汎用ダイアログ）＝ 0x596A00 は確認 callback。→ 変更ごとでなく**確定時**に走る。判定: **PASS**。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- **NC-5（param_2==1 でも derived に到達する）**: RaceSex commit `0x5C28F0` は `FUN_005222D0(_,1)`（`0x5C29E6`/`0x5C2AC0`）で直接は derived を書かないが、同関数内 `0x5C2A54 call 0x66C200` → `0x66C551 call 0x447300` → `0x44733A FUN_005222D0(0)`。→「commit では HP が書かれない」仮説を否定。判定: **PASS**（negative）。"}
  - {target: 0x523F40, status: hypothesis, text: "- **`0x523F40` の正式名**（`v413` で「未注記」）。範囲 `0x523F40..0x5240F3`（末尾 `0x5240F3 ret`／`0x5240F4 int3`）。内容 = sub-object reset（`0x46F020`/`0x469E90`/`0x468590`/`0x46E4F0`/`0x4676B0`/`0x46FC10` → `+0xC4/+0x44/+0x68/+0xE4/+0x24/+0x54`）＋class lookup（`0x46B680`→`0x46BB20`→`0x46B250`）＋`FUN_005222D0(0)`（`0x523FF4`）＋`FUN_00519C50`（`0x5240C5`）。formType==7（PC）ゲート `0x5240B2 cmp [esi+0xC],7`。0 直接 call（`call 0x523f40` = 0）で、`.rdata 0xA53E40` の関数ポインタ経由 → 起動経路は未同定。"}
  - {target: 0066C200, status: hypothesis, text: "- **`FUN_0066C200` の語**（`v414` は「levelup 適用」）。本ノートは「commit から呼ばれ、`[player+0x84]` を `round(level + 0.1×End)` で書き、sweep `FUN_00447300` を起動する」事実のみ確定。`FUN_00519C10` の identity（level getter か否か）は未確認。`[player+0x84]` が maxHealth か Health AV かは `v427`（AV#8）と `v636`（`0x52263C` は End×2.0）の解釈差として残る。"}
  - {target: 00447300, status: hypothesis, text: "- **`FUN_00447300`（`0x447300`）の sweep リスト**（`FUN_004B2460`/`FUN_004B2360` が辿る actor 集合）の実体。PC を含むことは PC flag 条件（`[obj+0x28]>>7&1`）が示唆するが、リスト源は未同定。"}
  - {target: 0x4471A0, status: hypothesis, text: "- `v411` の 8 呼び出し元の旧呼称（#1 `0x4471A0`／#5「skill band」／#6 `FUN_00596980`）と、objdump `int3` での実所属関数（`0x447300`／`0x523F40`／`0x596A00`）のずれの原因（Ghidra の関数分割差）は、本ノートでは「objdump 正」として断つのみ。"}
値表: claims.tsv#41674-41720, targets.tsv

# v754 — 派生値再計算の発火位置（起点: `FUN_00548020` HP 式 / 再計算 `FUN_005222D0`）

- 対象アーティファクト: `Oblivion.exe` v1.2.0416（Steam）7,898,624 B、md5 **`cdd2f0c5eff198d4f26b7b5b54ce4930`**、ImageBase `0x400000`（先頭で再確認済み）。
- 目的: **HP = Endurance×2.0（base 40）等の式は確定済み**。式を探し直さず、**再計算がどの発火点で呼ばれるか**を確定する（port の再計算トリガ合わせ・item 6）。
- 起点裁定: `tmp/re/v714_attr_layout.md`（HP 式・ATTR 16B）、`v636_health_formula_ruling.md`（`FUN_00548020`）、`v411_attr_bonus_ruling.md`・`v412_iVar10_source_ruling.md`（`FUN_005222D0`＝再計算本体）、`v696_commit_path.md`（`FUN_005C28F0`＝RaceSex commit）。
- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`。**呼び出し元 = objdump `call 0x<addr>` grep**（`E8 <rel32>` は objdump が復号済で全件出る）。間接呼び出しの有無は PE セクションの即値走査で補完。
- 判定語彙: `[確定(命令)]` / `[確定(prior)]` / `[部分確定]` / `[未確定]`。`app/` は読むだけ。

---

## 事実

### 1. 起点（計算箇所）と、それを含む関数

- **計算箇所 = `FUN_00548020`（`0x548020`）**: `FILD [esp+8]; FMUL [0xB37720](=fPCBaseHealthMult 2.0); JMP 0x9828c0`（`v636`）＝PC base health = Endurance×2.0。
- **`FUN_00548020` の呼び出し元は 2 件のみ** `[確定(命令)]`:

| # | call site | 命令バイト | 所属関数 | 役割 |
|---|---|---|---|---|
| 1 | `0x52263C` | `e8 df 59 02 00` | `FUN_005222D0`（`0x5222D0`） | 再計算本体。`bVar18`（PC）分岐で health を計算 |
| 2 | `0x5E2266` | `e8 b5 5d f6 ff` | `FUN_005E2210`（`0x5E2210`、AV getter。v451） | AV index 8 の float 取得（読み手） |

- → **「計算箇所を含む関数」= `FUN_00548020`（呼び出し元 2）**。再計算の発火を論じる対象は、この呼び出しを含む **`FUN_005222D0`（呼び出し点 `0x52263C`）**。
- `FUN_005222D0` の入口ガード `[確定(命令)]`: `0x5222E4 cmp [edi+0xE8],0 / je 0x522759`（race null）＋ `0x5222F5 cmp [edi+0x104],0 / je 0x522759`（class null）→ **race と class の両方が非 null のときだけ**本体が走る。

### 2. 再計算 `FUN_005222D0`（`0x5222D0`）の全呼び出し元 = 8 件

objdump `call 0x5222d0` grep = **8 件**。`0x5222D0` の値は `.text/.rdata/.data` にデータとして 1 件も出ない → **8 件で網羅** `[確定(命令)]`（§陰性対照 NC-1）。

| # | call site | 命令バイト | 直前 push | param_2 | 所属関数（objdump `int3` 境界） | 同定 |
|---|---|---|---|---|---|---|
| 1 | `0x44733A` | `e8 91 af 0d 00` | `0x447336 6a 00` | **0** | `0x447300` | actor 反復 sweep（`FUN_00447300`） |
| 2 | `0x50AB73` | `e8 58 77 01 00` | `0x50AB6F 6a 00` | **0** | `0x50AAA0` | script opcode **DuplicateNPCStats（0x114F）** |
| 3 | `0x50C77C` | `e8 4f 5b 01 00` | `0x50C778 6a 00` | **0** | `0x50C6E0` | script opcode **SetClass（0x10F0）** |
| 4 | `0x50CF9D` | `e8 2e 53 01 00` | `0x50CF99 6a 00` | **0** | `0x50CD30` | script opcode **SetLevel（0x1133）** |
| 5 | `0x523FF4` | `e8 d7 e2 ff ff` | `0x523FF0 6a 00` | **0** | `0x523F40` | actor sub-object reset＋class 再適用（正式名 `[未確定]`） |
| 6 | `0x596AE5` | `e8 e6 b7 f8 ff` | `0x596AE1 6a 01` | **1** | `0x596A00` | **ClassMenu（0x406）確定 callback** |
| 7 | `0x5C29E6` | `e8 e5 f8 f5 ff` | `0x5C29E2 6a 01` | **1** | `0x5C28F0` | **RaceSexMenu（0x40C）commit**（v696） |
| 8 | `0x5C2AC0` | `e8 0b f8 f5 ff` | `0x5C2ABC 6a 01` | **1** | `0x5C28F0` | 同上（両枝で呼ぶ。v696 §4） |

- 註（境界）: `docs/Oblivion_decompiled.c` の Ghidra 関数境界は objdump `int3` 境界と 4 箇所で食い違う（#2 `0x50AAA0`、#3 `0x50C6E0`、#5 `0x523F40`、#6 `0x596A00`）。本ノートは **objdump を正**とした。`v411` の旧呼称（#1「record load 0x4471A0」#5「skill band 0x523F40」#6「chargen `FUN_00596980`」）は、呼び出し点の所属関数がずれている（実所属は表のとおり）。
- 各 opcode handler は内部に複数の `ret`（早期 return）を持つ（`0x50AB7C`/`0x50C785`/`0x50CFAA` が末尾、直後 `int3`。`0x50AAE0`/`0x50C720`/`0x50CDBF` は途中の早期 return）。呼び出し点はいずれも末尾ブロック側。

### 3. `param_2` の意味論

- `0x522684 cmp BYTE PTR [esp+0x30],0x0; 0x522689 jne 0x522706` = `if (param_2 == 0)` 分岐 `[確定(命令)]`。
- **`param_2==0`（#1〜#5）→ derived を書く**:
  - `0x52268E call 0x519C50` → `[Player+0x84] = health`（AV#8 Health、v427）
  - `0x5226AE call 0x467290` → `[Player+0x24+8] = magicka`（AV#9）
  - `0x522701 call 0x4672B0` → `[Player+0x24+0xA] = fatigue`（AV#10）
- **`param_2!=0`（#6〜#8）→ derived ブロックを丸ごと飛ばす**（属性・skill byte のみ。class 関連の尾は両枝共通）。

### 4. 発火トリガ分類（3 択＋別枠）

- RaceSex パネルの入力経路は再計算を呼ばない `[確定(命令)(negative)]`:
  - slider handler `FUN_005C3BE0`（RaceSexMenu vtable slot 8、`v684` §2）には `call 0x5222d0` が無い（8 件に不在）。
  - click handler `FUN_005CC200`（RaceSexMenu slot 3、`v662`/`v696`）にも無い。
  - slider が書くのは marker の `user9` のみ（`0x5C3C61`/`0x5C3C7A`/`0x5C3C8C` の SetFloat 3 回、`v684`）。値は XML `_value_scrolled_to` が決め、効果は live tick（`v691`）で反映。
- **3 択の答え = 「確定時」**:
  - #7/#8 `FUN_005C28F0` は RaceSexMenu の Done/commit（Done → 名前検証 → `0x5C2BA0` → Yes → `0x5C28F0`。spec §6 / `v696`）。
  - #6 `0x596A00` は `0x5970A6 push 0x596A00; 0x5970AC call 0x579C10`（`FUN_00579C10`＝message_menu 汎用 Yes/No ダイアログ）＝ **Yes 時に発火する確定 callback**。
- **別枠（levelup / load / commit）**:

| 経路 | `FUN_005222D0` に到達? | 根拠 |
|---|---|---|
| **ロード / グローバル sweep** | **有**（`param_2=0`、derived 書込） | `0x447300`（`FUN_00447300`）が actor を反復し PC flag（`[obj+0x28]>>7&1`）で `FUN_005222D0(0)`。`FUN_00447300` の呼び出し元 = 5 件（`0x40EBAA`/`0x40F45D`/`0x466990`/`0x500CF3`/`0x66C551`） |
| **chargen commit** | **有**。直接は `param_2=1`（derived 無し）だが、同時に `FUN_0066C200` を呼び、そこから derived に到達 | RaceSex commit `0x5C28F0` → `0x5C2A54 call 0x66C200`。ClassMenu 確定 `0x596A00` → `0x596B4B call 0x66C200` |
| **levelup** | **`FUN_005222D0` を経由しない**（別経路で health 直書） | `FUN_0066C200` @`0x66C546` が `FUN_00519C50` を直接呼ぶ。計算 = `0x66C513` Endurance（attr5） × `0x66C52C fld [0xB37708]`（`fStatsHealthLevelMult`=0.1） ＋ `0x66C51C FUN_00519C10`（level）→ `0x66C53E` round |

- 補（commit の derived 到達）: `FUN_0066C200` の末尾 `0x66C551 call 0x447300`（= 上記 sweep）→ そこで `FUN_005222D0(0)`（`0x44733A`）に入り derived を書く。よって commit 経路は **`FUN_005C28F0` → `FUN_0066C200` → `FUN_00447300` → `FUN_005222D0(0)`** の順で HP まで到達する `[確定(命令)]`。

### 5. 対象ステータス範囲

`FUN_005222D0` が触る範囲 `[確定(命令)]`:

- **常時**（`param_2` 非依存）:
  - 属性 8（index 0..7）: `base=FUN_00468AD0(attr)` → class primary/secondary に ＋5（GMST `0xB362E4`/`0xB362EC`、既定 5.0）→ clamp100 → `FUN_00468AF0` で byte SET（`0x52249D`）。
  - skill 21（index 0..0x14）: major ＋25／非 major ×0.1＋5／spec ＋0.5×base＋5／race skill bonus（`[Player+0xE8]+0x50` の 7 対）→ clamp100 → `[Player+0xEC+idx]`。
  - 通知 `FUN_0046ABF0(0x200)`（`0x5225E2`）。
- **`param_2==0` のときだけ**: derived 3 値 — Health `[Player+0x84]`（`0x52268E`）／Magicka `[Player+0x24+8]`（`0x5226AE`）／Fatigue `[Player+0x24+0xA]`（`0x522701`）。
- → **HP は「`param_2==0` 経路」でのみこの関数から書かれる**（`param_2==1` では属性・skill byte のみ）。

### 6. ATTR デルタ適用から再計算までの距離

- `FUN_005222D0` の属性段は `base = FUN_00468AD0(attr)`（**既存 byte の読み取り**、`0x52249D`）であり、**RACE ATTR デルタ（`[race+0x74]`/`[race+0x80]`、`v714`）を関数内で加算しない**。加算するのは class primary/secondary（`0xB362E4`/`EC`、既定 5）のみ。
- RACE ATTR は別関数で属性 byte へ反映済みの前提で再計算はそれを読むだけ → **跨ぎ（cross-function）** `[部分確定]`。
- 距離の実測（RaceSex confirm 経路）: `確定(cb)` → `FUN_005C28F0` → `FUN_0066C200`（`0x5C2A54`）→ `FUN_00447300`（`0x66C551`）→ `FUN_005222D0(0)`（`0x44733A`）= **3 関数跨ぎ** `[確定(命令)]`。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| 計算箇所とそれを含む関数 | `FUN_00548020`（`0x548020`）。再計算本体は `FUN_005222D0`（呼び出し点 `0x52263C`） | §1 | `[確定(命令)]` |
| `FUN_00548020` 呼び出し元 | **2**（`0x52263C` / `0x5E2266`） | §1 | `[確定(命令)]` |
| 再計算 `FUN_005222D0` 呼び出し元 | **8**（§2 の表） | §2 | `[確定(命令)]` |
| 3 択（slider 変更ごと / 変更を離した時 / 確定時） | **確定時（commit / Yes cb）**。slider・click 経路はどちらも再計算を呼ばない | §4 | `[確定(命令)(negative)]` |
| levelup / load / commit | load=有（`param_2=0`）／commit=有（`param_2=1` ＋ `FUN_0066C200` 経由で derived に到達）／levelup=`FUN_005222D0` 非経由（別経路） | §4 | `[確定(命令)]` |
| 対象範囲 | 属性 8＋skill 21 が常時。derived（Health/Magicka/Fatigue）は `param_2==0` のみ | §5 | `[確定(命令)]` |
| ATTR デルタ → 再計算の距離 | **跨ぎ**（再計算は属性 byte を読むだけ・delta 非適用） | §6 | `[部分確定]` |

---

## 陰性対照

- **NC-1（呼び出し元 8 件で網羅）**: objdump `call 0x5222d0` = **8**。加えて `0x5222D0` の値が `.text/.rdata/.data` にデータとして 1 件も出現しない（PE セクション走査、6 セクションすべて）→ **間接呼び出しは存在しない**。判定: **PASS**。
- **NC-2（`param_2` の差分が実在）**: 同一再計算関数で、`param_2==0`（#1-5）は `0x52268E call 0x519C50` を踏むが、`param_2!=0`（#6-8）は `0x522689 jne 0x522706` で derived 塊を飛ばす。push 定数（`6a 00`/`6a 01`）の違いで書込有無が変わる。判定: **PASS**。
- **NC-3（slider 経路が再計算を呼ばない）**: RaceSex の slider handler `0x5C3BE0`（RaceSexMenu vtable slot 8）と click handler `0x5CC200` のいずれも 8 件の call site に現れない。slider が書くのは marker `user9` の SetFloat 3 回のみ（`v684` §2）。→「**slider 変更ごと**」仮説を否定。判定: **PASS**（negative）。
- **NC-4（`0x596A00` は Yes cb）**: `0x5970A6 push 0x596A00; 0x5970AC call 0x579C10`（`FUN_00579C10`＝汎用ダイアログ）＝ 0x596A00 は確認 callback。→ 変更ごとでなく**確定時**に走る。判定: **PASS**。
- **NC-5（param_2==1 でも derived に到達する）**: RaceSex commit `0x5C28F0` は `FUN_005222D0(_,1)`（`0x5C29E6`/`0x5C2AC0`）で直接は derived を書かないが、同関数内 `0x5C2A54 call 0x66C200` → `0x66C551 call 0x447300` → `0x44733A FUN_005222D0(0)`。→「commit では HP が書かれない」仮説を否定。判定: **PASS**（negative）。

---

## 未確認

- **`0x523F40` の正式名**（`v413` で「未注記」）。範囲 `0x523F40..0x5240F3`（末尾 `0x5240F3 ret`／`0x5240F4 int3`）。内容 = sub-object reset（`0x46F020`/`0x469E90`/`0x468590`/`0x46E4F0`/`0x4676B0`/`0x46FC10` → `+0xC4/+0x44/+0x68/+0xE4/+0x24/+0x54`）＋class lookup（`0x46B680`→`0x46BB20`→`0x46B250`）＋`FUN_005222D0(0)`（`0x523FF4`）＋`FUN_00519C50`（`0x5240C5`）。formType==7（PC）ゲート `0x5240B2 cmp [esi+0xC],7`。0 直接 call（`call 0x523f40` = 0）で、`.rdata 0xA53E40` の関数ポインタ経由 → 起動経路は未同定。
- **RACE ATTR デルタの「適用」サイトそのもの**は本ノートで未同定（`v714` も ATTR の read 側を open）。§6 は「再計算が delta を内包しないこと」を命令で示すに留める。
- **`FUN_0066C200` の語**（`v414` は「levelup 適用」）。本ノートは「commit から呼ばれ、`[player+0x84]` を `round(level + 0.1×End)` で書き、sweep `FUN_00447300` を起動する」事実のみ確定。`FUN_00519C10` の identity（level getter か否か）は未確認。`[player+0x84]` が maxHealth か Health AV かは `v427`（AV#8）と `v636`（`0x52263C` は End×2.0）の解釈差として残る。
- **`FUN_00447300`（`0x447300`）の sweep リスト**（`FUN_004B2460`/`FUN_004B2360` が辿る actor 集合）の実体。PC を含むことは PC flag 条件（`[obj+0x28]>>7&1`）が示唆するが、リスト源は未同定。
- `v411` の 8 呼び出し元の旧呼称（#1 `0x4471A0`／#5「skill band」／#6 `FUN_00596980`）と、objdump `int3` での実所属関数（`0x447300`／`0x523F40`／`0x596A00`）のずれの原因（Ghidra の関数分割差）は、本ノートでは「objdump 正」として断つのみ。

---

## 来歴

- 2026-12-08 起票（item 6・派生値再計算の発火位置）。起点 `v714`＋`v636`/`v411`/`v412`/`v696`/`v684`/`v691`。手法 = objdump `call 0x<addr>` grep（`E8 rel32` 復号済）＋ `int3` padding 境界 ＋ PE セクション即値走査（間接呼び出し排除）。`app/` は読むのみ。**commit しない**（メイン代行）。
- 成果物: 本ファイルのみ。効くチケット: 派生値再計算の port トリガ合わせ（RaceSex / ClassMenu confirm 経路）。
