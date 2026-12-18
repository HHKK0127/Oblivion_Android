id: v985
title: 陰性対照
claim: 陰性対照
status: hypothesis
kind: 裁定
targets: 0x0009761C, 0x00000100, 0x14, 0x000970E2, 0x00002002, 0x00097100, 0x0000085C, 0x4, 0x5672a0, 0x63b356, 0x63acdc, 0x6384b0, 0x100, 0xB12988, 0x567603, 0x5672bf, 0x650030, 0x569020
evidence: 確定(命令), v954_claim_audit.tsv
parent: v944
split: none
created: 2026-12-18
claims:
  - {target: 0x0009761C, status: hypothesis, text: "Wander: PACK 0x0009761C EDID=SEBruscusDannusWanderAtHome type=5 (Wander) owner NPC_ 0x15594"}
  - {target: 0x00000100, status: hypothesis, text: "PKDT 8B: 00 01 00 00 05 cd cd cd -> flags=0x00000100, type=5"}
  - {target: 0x14, status: hypothesis, text: "PSDT 8B:  ff ff 00 14 0a 00 00 00 -> month=FF dow=FF date=0 time=0x14(20) duration=10"}
  - {target: 0x000970E2, status: hypothesis, text: "Travel: PACK 0x000970E2 EDID=SE32GuardBoss type=6 (Travel) owner なし（PKID 参照 0 件）"}
  - {target: 0x00002002, status: hypothesis, text: "PKDT 8B: 02 20 00 00 06 00 00 00 -> flags=0x00002002 (bit1,bit13), type=6"}
  - {target: 0x00097100, status: hypothesis, text: "PLDT 12B: type=0 (Near reference), FormID=0x00097100, radius=0"}
  - {target: 0x0000085C, status: hypothesis, text: "参考（所有者あり Travel）: PACK 0x0000085C EDID=AleswellSakeepaBackToSheepfold type=6 owner NPC_ 0x2F85F"}
  - {target: 0x4, status: hypothesis, text: "flags=0x4, PLDT=(0,194536,0), PSDT=(255,255,0,17,0), CTDA=0"}
  - {target: 0x5672a0, status: hypothesis, text: "- **分類と action 列**: `0x5672a0` の type5 ハンドラ `0x5672cf: mov [esi+0x18],1` → 行 1 = `[0,1,44]`（action 0 → action 1 → 終端）。type6 ハンドラ `0x5672db: mov [esi+0x18],0` → 行 0 = `[0,44]`（action 0 → 終端）。[確定(命令)]"}
  - {target: 0x63b356, status: hypothesis, text: "- Wander は action 0 の後 action 1 を実行する。HighProcess action 1 は `0x63b356: push edi; mov ecx,esi; call 0x6384b0`。`0x6384b0` 内の `0x63892c: mov edx,[eax+0x370]` は `0x638932: push edi` の前に `0x63892a..` の分岐で setter を呼び、**条件成立時に process state 0 を書く**（`0x63892c-0x638935`、引数は `0x63892c` 直前の push で byte=0x7f, pkg=0, state=0, actor=edi）。"}
  - {target: 0x63acdc, status: hypothesis, text: "- Travel は action 0 のみ（行 0 = `[0,44]`）。action 0 は `0x63acdc: mov edx,[esi]; mov edx,[edx+0x58c]; push -1; push 1; push [esp+0x14]; push edi; call edx` → vtable `+0x58c = 0x635f10` を呼ぶ。`0x635f10` の関数内には `+0x370]` / `+0x11d]` 参照は 0 件（grep 実測）。したがって Travel の action 0 は +0x11D を書き換えない。"}
  - {target: 0x6384b0, status: hypothesis, text: "- **両者とも action 列に 22/23/24 を含まない**（行 1 `[0,1,44]`、行 0 `[0,44]`）ため、状態 5 には到達しない。Wander は action 1 経由で `0x6384b0`（state 0 書込みの可能性）を通る点が Travel との遷移差。"}
  - {target: 0x100, status: hypothesis, text: "- 共通: どちらも PKDT に bit15/bit2/bit10 はなく（Wander flags=0x100 は bit8、Travel 0x2002 は bit1+bit13）、CTDA なし。`0x569020` では bit15/bit10/bit2 の除外に当たらず、PSDT の time/duration 判定（Wander: time=20,duration=10 → end=30>24 で月日曜の翌日フラグ計算＋`0x568eb0(20,10,hour)`。Travel: time=0xFF で時間窓チェックなし）と CTDA 空リスト真（`0x56a510`）を経て選択され得る。"}
  - {target: 0xB12988, status: hypothesis, text: "type  name(0xB12988)              ESM件数  0x5672a0 の分類結果 [pkg+0x18] / 行"}
  - {target: 0x567603, status: hypothesis, text: "13    CombatLow                    0       0x567603 -> -1（警告）"}
  - {target: 0x567603, status: hypothesis, text: "16    Flee                         0       0x567603 -> -1（警告）"}
  - {target: 0x567603, status: hypothesis, text: "20    ReactToDead                  0       0x567603 -> -1（警告）"}
  - {target: 0x567603, status: hypothesis, text: "27    Vampire Feed                 0       0x567603 -> -1（HighProcess 0x650030 が型0x1bを直接特例処理）"}
  - {target: 0x5672bf, status: hypothesis, text: "- 型 >32 は `0x5672bf: cmp eax,0x20; 0x5672c2: ja 0x567603` で同じ -1 経路。ESM には存在しない。"}
  - {target: 0x567603, status: hypothesis, text: "- **[確定(命令)] 型 13,16,20,27 の -1 経路**: `0x567603: mov [esi+0x18],edi`（edi=-1）、`0x567606: cmp [esi+0x18],edi; jne`、`0x56760b-0x567631` で `0x4a7a60` に `0xa673b8` の文字列を渡す。文字列実測: `0xa673b8 = \"Package '%s' is not a valid package because it is missing necessary Target Or Lo...\"`（NUL まで）。HighProcess `0x63ab98: cmp DWORD PTR [ebx+0x18],0xffffffff; je 0x63ad44` で action switch を実行せず終了する。"}
  - {target: 0x650030, status: hypothesis, text: "- 型 27（Vampire Feed、ESM 0 件）は分類 -1 だが HighProcess `0x650030` 冒頭の `0x650063: cmp BYTE PTR [edi+0x20],0x1b` 特例があり、`[this+0x120]==0` でも `0x650030` の状態 0 経路が動く（`0x65006d` へ）。[確定(命令)]"}
  - {target: 0x569020, status: hypothesis, text: "- **条件が存在しない PACK**: 7209 件中 **3318 件**が CTDA/CTDT を 1 つも持たない（probe 実測: `zero_cond 3318`, `packs_with_cond 3891`; 型別内訳 `0:274,1:18,2:8,3:594,4:596,5:1097,6:406,7:8,8:302,9:10,10:1,11:4`）。この場合 `0x569020` は PTDT が無ければ target=0 として `0x56a950(pkg+0x34, actor, 0)` を呼び、条件リスト空のため `0x56a510` が **真（al=1）** を返し、CTDA 条件は通過する（`0x56a525` 初期値 1、`0x56a54f` 空判定、`0x56a607→0x56a72b→0x56a739→0x56a740`）。[確定(命令)]"}
  - {target: 0x650030, status: hypothesis, text: "- **範囲外状態値の安全動作**: 状態値 11..255 はコード上定義されていない。`0x650030` は状態 2..8 以外を `0x650422`（return 1）へ落とし、`0x654f10` は `0x6553ab` で 4/9 に正規化し、`0x656c90` は state-1>8 で `0x656ec2: ja 0x656f30` の既定経路を通る。いずれもテーブル外参照なし。[確定(命令)]"}
値表: claims.tsv#50710-50732, targets.tsv

## 陰性対照

### 陰性対照 1: Wander 1 件 vs Travel 1 件（実 FormID）[確定(命令)]

v932 の対照と同じ実 PACK を用いる。

```text
Wander: PACK 0x0009761C EDID=SEBruscusDannusWanderAtHome type=5 (Wander) owner NPC_ 0x15594
  PKDT 8B: 00 01 00 00 05 cd cd cd -> flags=0x00000100, type=5
  PLDT 12B: type=3 (Near editor location), FormID=0, radius=512
  PSDT 8B:  ff ff 00 14 0a 00 00 00 -> month=FF dow=FF date=0 time=0x14(20) duration=10
  subrecords: EDID,PKDT,PLDT,PSDT（CTDA なし）

Travel: PACK 0x000970E2 EDID=SE32GuardBoss type=6 (Travel) owner なし（PKID 参照 0 件）
  PKDT 8B: 02 20 00 00 06 00 00 00 -> flags=0x00002002 (bit1,bit13), type=6
  PLDT 12B: type=0 (Near reference), FormID=0x00097100, radius=0
  PSDT 8B:  ff ff 00 ff 00 00 00 00 -> month=FF dow=FF date=0 time=FF(any) duration=0
  subrecords: EDID,PKDT,PLDT,PSDT（CTDA なし）

参考（所有者あり Travel）: PACK 0x0000085C EDID=AleswellSakeepaBackToSheepfold type=6 owner NPC_ 0x2F85F
  flags=0x4, PLDT=(0,194536,0), PSDT=(255,255,0,17,0), CTDA=0
```

- **分類と action 列**: `0x5672a0` の type5 ハンドラ `0x5672cf: mov [esi+0x18],1` → 行 1 = `[0,1,44]`（action 0 → action 1 → 終端）。type6 ハンドラ `0x5672db: mov [esi+0x18],0` → 行 0 = `[0,44]`（action 0 → 終端）。[確定(命令)]
- **遷移・状態の違い**:
  - Wander は action 0 の後 action 1 を実行する。HighProcess action 1 は `0x63b356: push edi; mov ecx,esi; call 0x6384b0`。`0x6384b0` 内の `0x63892c: mov edx,[eax+0x370]` は `0x638932: push edi` の前に `0x63892a..` の分岐で setter を呼び、**条件成立時に process state 0 を書く**（`0x63892c-0x638935`、引数は `0x63892c` 直前の push で byte=0x7f, pkg=0, state=0, actor=edi）。
  - Travel は action 0 のみ（行 0 = `[0,44]`）。action 0 は `0x63acdc: mov edx,[esi]; mov edx,[edx+0x58c]; push -1; push 1; push [esp+0x14]; push edi; call edx` → vtable `+0x58c = 0x635f10` を呼ぶ。`0x635f10` の関数内には `+0x370]` / `+0x11d]` 参照は 0 件（grep 実測）。したがって Travel の action 0 は +0x11D を書き換えない。
  - **両者とも action 列に 22/23/24 を含まない**（行 1 `[0,1,44]`、行 0 `[0,44]`）ため、状態 5 には到達しない。Wander は action 1 経由で `0x6384b0`（state 0 書込みの可能性）を通る点が Travel との遷移差。
  - 共通: どちらも PKDT に bit15/bit2/bit10 はなく（Wander flags=0x100 は bit8、Travel 0x2002 は bit1+bit13）、CTDA なし。`0x569020` では bit15/bit10/bit2 の除外に当たらず、PSDT の time/duration 判定（Wander: time=20,duration=10 → end=30>24 で月日曜の翌日フラグ計算＋`0x568eb0(20,10,hour)`。Travel: time=0xFF で時間窓チェックなし）と CTDA 空リスト真（`0x56a510`）を経て選択され得る。

### 陰性対照 2: 件数 0 の PKDT 型と不正型の扱い [確定(命令)]

- ESM 7209 件で件数 0 の型（すべて 12..32）:

```text
type  name(0xB12988)              ESM件数  0x5672a0 の分類結果 [pkg+0x18] / 行
12    Combat                       0       12 / [9,44]
13    CombatLow                    0       0x567603 -> -1（警告）
14    Activate                     0       13 / [14,2,44]
15    Alarm                        0       11 / [8,15,36,43,44]
16    Flee                         0       0x567603 -> -1（警告）
17    Trespass                     0       20 / [15,21,44]
18    Dialogue                     0       10 / [2,13,12,44]
19    Spectator                    0       15 / [18,44]
20    ReactToDead                  0       0x567603 -> -1（警告）
21    GetUp from Chair/Bed         0       21 / [22,44]   ← 状態5経路（action22）
22    Mount Horse                  0       23 / [0,23,44] ← state4生成（action23）
23    Dis-mount Horse              0       24 / [24,44]   ← 状態5経路（action24）
24    Do Nothing                   0       25 / [25,44]
25    Cast Target Spell            0       27 / [0,28,27,26,44]
26    Cast Touch Spell             0       28 / [0,27,26,44]
27    Vampire Feed                 0       0x567603 -> -1（HighProcess 0x650030 が型0x1bを直接特例処理）
28    Surface                      0       33 / [26,34,42,33,44]
29    Search for Attacker          0       36 / [38,44]
30    Clear Mount Position         0       37 / [39,44]
31    Summon Creature Defend       0       38 / [40,44]
32    Movement Blocked             0       39 / [41,44]
```
- 型 >32 は `0x5672bf: cmp eax,0x20; 0x5672c2: ja 0x567603` で同じ -1 経路。ESM には存在しない。
- **[確定(命令)] 型 13,16,20,27 の -1 経路**: `0x567603: mov [esi+0x18],edi`（edi=-1）、`0x567606: cmp [esi+0x18],edi; jne`、`0x56760b-0x567631` で `0x4a7a60` に `0xa673b8` の文字列を渡す。文字列実測: `0xa673b8 = "Package '%s' is not a valid package because it is missing necessary Target Or Lo..."`（NUL まで）。HighProcess `0x63ab98: cmp DWORD PTR [ebx+0x18],0xffffffff; je 0x63ad44` で action switch を実行せず終了する。
- 型 27（Vampire Feed、ESM 0 件）は分類 -1 だが HighProcess `0x650030` 冒頭の `0x650063: cmp BYTE PTR [edi+0x20],0x1b` 特例があり、`[this+0x120]==0` でも `0x650030` の状態 0 経路が動く（`0x65006d` へ）。[確定(命令)]
- **条件が存在しない PACK**: 7209 件中 **3318 件**が CTDA/CTDT を 1 つも持たない（probe 実測: `zero_cond 3318`, `packs_with_cond 3891`; 型別内訳 `0:274,1:18,2:8,3:594,4:596,5:1097,6:406,7:8,8:302,9:10,10:1,11:4`）。この場合 `0x569020` は PTDT が無ければ target=0 として `0x56a950(pkg+0x34, actor, 0)` を呼び、条件リスト空のため `0x56a510` が **真（al=1）** を返し、CTDA 条件は通過する（`0x56a525` 初期値 1、`0x56a54f` 空判定、`0x56a607→0x56a72b→0x56a739→0x56a740`）。[確定(命令)]
- **範囲外状態値の安全動作**: 状態値 11..255 はコード上定義されていない。`0x650030` は状態 2..8 以外を `0x650422`（return 1）へ落とし、`0x654f10` は `0x6553ab` で 4/9 に正規化し、`0x656c90` は state-1>8 で `0x656ec2: ja 0x656f30` の既定経路を通る。いずれもテーブル外参照なし。[確定(命令)]

---

