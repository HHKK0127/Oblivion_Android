id: v934
title: v934 — BMDT 全数 census（Lane AD）
claim: ESM 全走査で ARMO **996** 件、CLOT **604** 件、合計 **1600** 件を取得した。型別件数は {'ARMO': 996, 'CLOT': 604}。ARMO/CLOT に圧縮レコードは無く、圧縮は他型（NPC_ 2482、PGRD 8224、LAND 31083）だけであった [確定(
status: confirmed
kind: 確定
targets: 0x468ff0, 0x0004, 0xb06588, 0x0008, 0x000C, 0x0020, 0x0003, 0x0010, 0x0040, 0x0080, 0x0100, 0x4691b0
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-16
split: none
claims:
  - {target: 0x8000, status: hypothesis, text: "3. `0x8000`（Tail）を持つ ARMO を全件列挙し、種族または該当レコードの性質と対応づける。全件を CSV に出す。"}
  - {target: 0x468ff0, status: hypothesis, text: "5. 装着経路で BMDT がどう読まれるかを、exe の `0x468ff0` / `0x469020` / `0x4691b0` 等と app の `armorBipedToSlot` / 装備処理の行番号で追う。exe が 16 要素表 `0xb06588` と `1<<slot` を使うことを実測で再確認する。"}
  - {target: 0x0, status: confirmed, text: "- レコードフラグは ARMO `0x0` 973 / `0x400` 23、CLOT `0x0` 570 / `0x400` 34。`0x400` はクエストアイテム [確定(命令)]。"}
  - {target: 0xb06588, status: confirmed, text: "- 16 要素表 `0xb06588` を EXE の `.data`（file offset `0x705188`）から直接読み直し、v926 の 16 要素と一致した [確定(命令)]:"}
  - {target: 0xb06588, status: confirmed, text: "0   0xb06588   0xa3cc08  Head         0x0001"}
  - {target: 0xb0658c, status: confirmed, text: "1   0xb0658c   0xa3cc00  Hair         0x0002"}
  - {target: 0xb06590, status: confirmed, text: "2   0xb06590   0xa3cbf4  UpperBody    0x0004"}
  - {target: 0xb06594, status: confirmed, text: "3   0xb06594   0xa3cbe8  LowerBody    0x0008"}
  - {target: 0xb06598, status: confirmed, text: "4   0xb06598   0xa3cbe0  Hand         0x0010"}
  - {target: 0xb0659c, status: confirmed, text: "5   0xb0659c   0xa3cbd8  Foot         0x0020"}
  - {target: 0xb065a0, status: confirmed, text: "6   0xb065a0   0xa3cbcc  RightRing    0x0040"}
  - {target: 0xb065a4, status: confirmed, text: "7   0xb065a4   0xa3cbc0  LeftRing     0x0080"}
  - {target: 0xb065a8, status: confirmed, text: "8   0xb065a8   0xa3cbb8  Amulet       0x0100"}
  - {target: 0xb065ac, status: confirmed, text: "9   0xb065ac   0xa348dc  Weapon       0x0200"}
  - {target: 0xb065b0, status: confirmed, text: "10  0xb065b0   0xa3cc24  BackWeapon   0x0400"}
  - {target: 0xb065b4, status: confirmed, text: "11  0xb065b4   0xa3cc18  SideWeapon   0x0800"}
  - {target: 0xb065b8, status: confirmed, text: "12  0xb065b8   0xa3cc10  Quiver       0x1000"}
  - {target: 0xb065bc, status: confirmed, text: "13  0xb065bc   0xa33bfc  Shield       0x2000"}
  - {target: 0xb065c0, status: confirmed, text: "14  0xb065c0   0xa3cab8  Torch        0x4000"}
  - {target: 0xb065c4, status: confirmed, text: "15  0xb065c4   0xa3cbb0  Tail         0x8000"}
  - {target: 0x0002, status: confirmed, text: "0x0002  171"}
  - {target: 0x0003, status: confirmed, text: "0x0003   42"}
  - {target: 0x0004, status: confirmed, text: "0x0004  152"}
  - {target: 0x0008, status: confirmed, text: "0x0008  119"}
  - {target: 0x000C, status: confirmed, text: "0x000C    7"}
  - {target: 0x0010, status: confirmed, text: "0x0010  135"}
  - {target: 0x0020, status: confirmed, text: "0x0020  119"}
  - {target: 0x003C, status: confirmed, text: "0x003C   36"}
  - {target: 0x003D, status: confirmed, text: "0x003D    7"}
  - {target: 0x0100, status: confirmed, text: "0x0100    1"}
  - {target: 0x2000, status: confirmed, text: "0x2000  205"}
  - {target: 0x8004, status: confirmed, text: "0x8004    1"}
  - {target: 0xA000, status: confirmed, text: "0xA000    1"}
  - {target: 0x0002, status: confirmed, text: "0x0002   21"}
  - {target: 0x0003, status: confirmed, text: "0x0003    1"}
  - {target: 0x0004, status: confirmed, text: "0x0004   51"}
  - {target: 0x0008, status: confirmed, text: "0x0008   32"}
  - {target: 0x000C, status: confirmed, text: "0x000C   64"}
  - {target: 0x0010, status: confirmed, text: "0x0010    3"}
  - {target: 0x0014, status: confirmed, text: "0x0014    2"}
  - {target: 0x001C, status: confirmed, text: "0x001C    2"}
  - {target: 0x0020, status: confirmed, text: "0x0020   30"}
  - {target: 0x002C, status: confirmed, text: "0x002C    2"}
  - {target: 0x003C, status: confirmed, text: "0x003C   27"}
  - {target: 0x0040, status: confirmed, text: "0x0040  217"}
  - {target: 0x007C, status: confirmed, text: "0x007C    2"}
  - {target: 0x0080, status: confirmed, text: "0x0080   43"}
  - {target: 0x00C0, status: confirmed, text: "0x00C0    1"}
  - {target: 0x0100, status: confirmed, text: "0x0100  106"}
  - {target: 0x0001, status: hypothesis, text: "0   0x0001 Head              49               0           1                0"}
  - {target: 0x0002, status: hypothesis, text: "1   0x0002 Hair             213             171          22               21"}
  - {target: 0x0004, status: hypothesis, text: "2   0x0004 UpperBody        203             152         150               51"}
  - {target: 0x0008, status: hypothesis, text: "3   0x0008 LowerBody        169             119         129               32"}
  - {target: 0x0010, status: hypothesis, text: "4   0x0010 Hand             178             135          36                3"}
  - {target: 0x0020, status: hypothesis, text: "5   0x0020 Foot             162             119          61               30"}
  - {target: 0x0040, status: hypothesis, text: "6   0x0040 RightRing          0               0         220              217"}
  - {target: 0x0080, status: hypothesis, text: "7   0x0080 LeftRing           0               0          44               43"}
  - {target: 0x0100, status: hypothesis, text: "8   0x0100 Amulet             1               1         106              106"}
  - {target: 0x0200, status: hypothesis, text: "9   0x0200 Weapon             0               0           0                0"}
  - {target: 0x0400, status: hypothesis, text: "10  0x0400 BackWeapon         0               0           0                0"}
  - {target: 0x0800, status: hypothesis, text: "11  0x0800 SideWeapon         0               0           0                0"}
  - {target: 0x1000, status: hypothesis, text: "12  0x1000 Quiver             0               0           0                0"}
  - {target: 0x2000, status: hypothesis, text: "13  0x2000 Shield           206             205           0                0"}
  - {target: 0x4000, status: hypothesis, text: "14  0x4000 Torch              0               0           0                0"}
  - {target: 0x8000, status: confirmed, text: "15  0x8000 Tail               2               0           0                0"}
  - {target: 0x0003, status: confirmed, text: "- **bit0 Head の単一ビットレコードは ARMO/CLOT とも 0 件**。ARMO の Head 49 件は `0x0003`（Head+Hair、42 件）と `0x003D`（Head+UpperBody+LowerBody+Hand+Foot、7 件）、CLOT の Head 1 件は `0x0003`（1 件）である [確定(命令)]。"}
  - {target: 0x00, status: hypothesis, text: "0x00  335"}
  - {target: 0x01, status: hypothesis, text: "0x01   41"}
  - {target: 0x02, status: hypothesis, text: "0x02   68"}
  - {target: 0x40, status: hypothesis, text: "0x40   21"}
  - {target: 0x41, status: hypothesis, text: "0x41    6"}
  - {target: 0x42, status: hypothesis, text: "0x42    1"}
  - {target: 0x80, status: hypothesis, text: "0x80  321"}
  - {target: 0x81, status: hypothesis, text: "0x81   56"}
  - {target: 0x82, status: hypothesis, text: "0x82   53"}
  - {target: 0x83, status: hypothesis, text: "0x83    8"}
  - {target: 0xC0, status: hypothesis, text: "0xC0   55"}
  - {target: 0xC1, status: hypothesis, text: "0xC1    8"}
  - {target: 0xC2, status: hypothesis, text: "0xC2   17"}
  - {target: 0xC3, status: hypothesis, text: "0xC3    6"}
  - {target: 0x00, status: hypothesis, text: "0x00  521"}
  - {target: 0x02, status: hypothesis, text: "0x02   77"}
  - {target: 0x40, status: hypothesis, text: "0x40    3"}
  - {target: 0x42, status: hypothesis, text: "0x42    3"}
  - {target: 0x00, status: hypothesis, text: "0x00  462"}
  - {target: 0x01, status: hypothesis, text: "0x01   80"}
  - {target: 0x0D, status: hypothesis, text: "0x0D    8"}
  - {target: 0x3E, status: hypothesis, text: "0x3E   10"}
  - {target: 0x45, status: hypothesis, text: "0x45    8"}
  - {target: 0x46, status: hypothesis, text: "0x46    3"}
  - {target: 0x5A, status: hypothesis, text: "0x5A  337"}
  - {target: 0x61, status: hypothesis, text: "0x61   13"}
  - {target: 0x65, status: hypothesis, text: "0x65    9"}
  - {target: 0x69, status: hypothesis, text: "0x69    5"}
  - {target: 0x6C, status: hypothesis, text: "0x6C    6"}
  - {target: 0x7C, status: hypothesis, text: "0x7C    7"}
  - {target: 0xBD, status: hypothesis, text: "0xBD   14"}
  - {target: 0xCD, status: hypothesis, text: "0xCD    7"}
  - {target: 0xFF, status: hypothesis, text: "0xFF   27"}
  - {target: 0x00, status: hypothesis, text: "0x00  425"}
  - {target: 0x01, status: hypothesis, text: "0x01    3"}
  - {target: 0x02, status: hypothesis, text: "0x02   17"}
  - {target: 0x04, status: hypothesis, text: "0x04    2"}
  - {target: 0x09, status: hypothesis, text: "0x09    2"}
  - {target: 0x25, status: hypothesis, text: "0x25    2"}
  - {target: 0x3E, status: hypothesis, text: "0x3E    4"}
  - {target: 0x3F, status: hypothesis, text: "0x3F    3"}
  - {target: 0x41, status: hypothesis, text: "0x41    8"}
  - {target: 0x42, status: hypothesis, text: "0x42    1"}
  - {target: 0x43, status: hypothesis, text: "0x43    6"}
  - {target: 0x44, status: hypothesis, text: "0x44    1"}
  - {target: 0x45, status: hypothesis, text: "0x45   24"}
  - {target: 0x53, status: hypothesis, text: "0x53    2"}
  - {target: 0x5C, status: hypothesis, text: "0x5C   16"}
  - {target: 0x62, status: hypothesis, text: "0x62    1"}
  - {target: 0x69, status: hypothesis, text: "0x69   11"}
  - {target: 0x6F, status: hypothesis, text: "0x6F    1"}
  - {target: 0x70, status: hypothesis, text: "0x70    6"}
  - {target: 0x77, status: hypothesis, text: "0x77    1"}
  - {target: 0x7B, status: hypothesis, text: "0x7B    2"}
  - {target: 0x94, status: hypothesis, text: "0x94    1"}
  - {target: 0xBD, status: hypothesis, text: "0xBD    6"}
  - {target: 0xC2, status: hypothesis, text: "0xC2    1"}
  - {target: 0xCD, status: hypothesis, text: "0xCD   54"}
  - {target: 0xDE, status: hypothesis, text: "0xDE    1"}
  - {target: 0xFF, status: hypothesis, text: "0xFF    3"}
  - {target: 0x00010000, status: hypothesis, text: "16   0x00010000    125     0"}
  - {target: 0x00020000, status: hypothesis, text: "17   0x00020000    153    80"}
  - {target: 0x00040000, status: hypothesis, text: "18   0x00040000      0     0"}
  - {target: 0x00080000, status: hypothesis, text: "19   0x00080000      0     0"}
  - {target: 0x00100000, status: hypothesis, text: "20   0x00100000      0     0"}
  - {target: 0x00200000, status: hypothesis, text: "21   0x00200000      0     0"}
  - {target: 0x00400000, status: hypothesis, text: "22   0x00400000    114     6"}
  - {target: 0x00800000, status: hypothesis, text: "23   0x00800000    524     0"}
  - {target: 0x01000000, status: hypothesis, text: "24   0x01000000    171   128"}
  - {target: 0x02000000, status: hypothesis, text: "25   0x02000000    377    43"}
  - {target: 0x04000000, status: hypothesis, text: "26   0x04000000     99   119"}
  - {target: 0x08000000, status: hypothesis, text: "27   0x08000000    421   103"}
  - {target: 0x10000000, status: hypothesis, text: "28   0x10000000    395    45"}
  - {target: 0x20000000, status: hypothesis, text: "29   0x20000000     91    40"}
  - {target: 0x40000000, status: hypothesis, text: "30   0x40000000    422   139"}
  - {target: 0x80000000, status: hypothesis, text: "31   0x80000000     48    66"}
  - {target: 0x00800000, status: hypothesis, text: "- bit23（`0x00800000`）は byte2 bit7 = heavy armour で、ARMO の 524 件（`armorType == 1` の 524 件）と一致する [確定(命令)]。CLOT の byte2 は 0x01/0x02/0x40/0x42 のみで、heavy ビットは無い。"}
  - {target: 0x5A, status: hypothesis, text: "- byte3 は仕様上の pad で、実データでは `0x5A`・`0xCD` などのゴミ値が入る。high16 の非 0 は大半がこの pad と general flags によるもので、biped スロットのビットではない [確定(命令)]。current decode も ARMO/CLOT とも byte3 を捨て、3 B だけを `bmdtFlags` に入れる（`esm_reader.cpp:2091-2095` / `:2537-2541`）[確定(命令)]。"}
  - {target: 0xFFFF, status: hypothesis, text: "- 16 要素表は bit0..15 をすべて覆うため、**biped ワード low16 に表外ビットは 0 件**である。`low16 & ~0xFFFF` は定義上常に 0 [確定(命令)]。"}
  - {target: 0x00000C09, status: hypothesis, text: "- 4 B 全体を 32 bit の biped マスクと誤解すると、bit16..31 にビットがあるレコードが ARMO 904 / CLOT 206 件ある。しかし BMDT の仕様は low16 が biped flags、byte2 が general flags、byte3 が pad であり、exe の読み手も `WORD [form+4]`（2 B）だけを読む（後述）。したがってこれらは「biped 表外ビット」ではない [確定(命令)]。例: ARMO `0x00000C09 BladesHelmet` は BMDT `02008000` で high16 `0x0080`（byte2 の heavy ビット）、CLOT `0x00097153 SE32RingofBurden` は BMDT `40004000` で high16 `0x0040`（byte2 の 0x40）を持つ。どちらも low16 は表内の biped ビットだけである。"}
  - {target: 0x8000, status: hypothesis, text: "### 3. `0x8000`（Tail）を持つ ARMO 全件"}
  - {target: 0x0004967B, status: hypothesis, text: "ARMO  0x0004967B EnchDwarvenCuirassResistNormalWeapons     Weaponbane Cuirass    04808200  0x8004  2,15       UpperBody, Tail"}
  - {target: 0x00049673, status: hypothesis, text: "ARMO  0x00049673 EnchDwarvenShieldFrostShield              Mountaineer's Shield  00a08000  0xA000  13,15      Shield, Tail"}
  - {target: 0x0004967B, status: hypothesis, text: "0x0004967B Weaponbane Cuirass"}
  - {target: 0x82, status: hypothesis, text: "byte2=0x82 general flags, byte3=0x00, armorType=1 (heavy), armorRating=12.5,"}
  - {target: 0x0004786A, status: hypothesis, text: "value=400, health=800, weight=40.0, ENAM=0x0004786A,"}
  - {target: 0x00049673, status: hypothesis, text: "0x00049673 Mountaineer's Shield"}
  - {target: 0x80, status: hypothesis, text: "byte2=0x80 general flags, byte3=0x00, armorType=1 (heavy), armorRating=15.0,"}
  - {target: 0x0004784C, status: hypothesis, text: "value=210, health=600, weight=16.0, ENAM=0x0004784C,"}
  - {target: 04008200, status: hypothesis, text: "- 同じ MODL を共有する ARMO は、cuirass が 7 件、shield が 13 件。Tail を持つ 2 件を除く全兄弟は、cuirass が `04008200`（low16 `0x0004`）、shield が `00208000`（low16 `0x2000`）で Tail ビットを持たない [確定(命令)]。したがって 2 件は同一モデル集団の中の単発の BMDT 異常である。原因（意図的な Tail 隠蔽か、データ誤りか）は未確認 [推測]。"}
  - {target: 0xb06574, status: hypothesis, text: "- 参考: global slot 15 は RACE body local 4 に対応する（`0xb06574 = [2,3,4,5,15]`、v926 `:61-71`）。これは Tail が獣人系の body 部位名であることを示すが、上記 2 件の ARMO を特定種族へ結び付けるデータは無い [部分確定]。"}
  - {target: 0x4691b0, status: hypothesis, text: "- `0x4691b0`（objdump `objdump_text.txt:151160-151172`）: 引数のフォーム `[ecx+4]` の型 byte を見て、`0x14`（ARMO）なら `lea eax,[ecx+0x64]`、`0x16`（CLOT）なら `lea eax,[ecx+0x5c]` を返す。返り値は `TESBipedModelForm*` で、その `+4` が BMDT の biped word である [確定(命令)]。`0x4691ba: movzx edx,BYTE PTR [ecx+0x4]`、`0x4691be: sub edx,0x14`、`0x4691c8: lea eax,[ecx+0x5c]`、`0x4691cc: lea eax,[ecx+0x64]`。"}
  - {target: 0x468ff0, status: hypothesis, text: "- `0x468ff0`（`objdump_text.txt:150980-150995`）: 第 1 引数 `cl` をスロット番号として `movzx eax,WORD PTR [eax+0x4]`（BMDT low16）、`mov edx,1`、`shl edx,cl`、`test edx,eax`、`setne al`。**`1 << slot` と BMDT low16 の AND** である [確定(命令)]。EXE の生バイトでも `0x468ff0` の file offset `0x683f0` に `0f b7 40 04 ba 01 00 00 00 d3 e2 85 c2 0f 95 c0` を確認した。`[esp+8] != 0 && slot == 1` の特殊枝（`0x469002: test BYTE PTR [eax+0x4],1`）だけは byte テストである [確定(命令)]。"}
  - {target: 0x469020, status: hypothesis, text: "- `0x469020`（`:150997-151007`）: `mov eax,1` / `shl eax,cl` / `cmp BYTE PTR [esp+8],0` / `or WORD PTR [edx+0x4],ax`（set）または `not eax` / `and WORD PTR [edx+0x4],ax`（clear）。BMDT の bit を立てる/消す [確定(命令)]。呼び出し例は `0x44c043`（slot 2 を set、CLOT `+0x5c`）と `0x44c054`（slot 3）で、objdump `:109844,109849`。"}
  - {target: 0x469050, status: hypothesis, text: "- `0x469050`（`:151020-151034`）: `WORD [ecx+4]` の bit6/bit7/bit8（`0x0040` RightRing / `0x0080` LeftRing / `0x0100` Amulet）を `shr`/`test` で判定する。リング・アミュレットの 3 ビットを同じ BMDT 語から読む [確定(命令)]。"}
  - {target: 0x469b7e, status: hypothesis, text: "- 装備側の ARMO 呼び出し: `0x469b7e: lea ecx,[esi+0x64]` → `0x469b81: call 0x468ff0`。直前に `0x469b76: cmp ebx,0xffffffff` で slot 引数の無効値を除外している（`objdump_text.txt:152235-152240`）。CLOT 側は `0x469c1e: lea ecx,[esi+0x5c]` → `0x469c21: call 0x468ff0`（`:152306-152311`）。ARMO は `+0x64` の form から `+4`、すなわちレコード `+0x68` の word を読む。CLOT は `+0x5c` の form から `+4`、レコード `+0x60` の word を読む [確定(命令)]。"}
  - {target: 0x45b8e5, status: hypothesis, text: "- `0x45b8e5: call 0x4691b0` の後、`push 0x7`（slot 7 LeftRing）、`push 0x6`（slot 6 RightRing）、`push 0x8`（slot 8 Amulet）、`push 0xd`（slot 13 Shield）で `call 0x468ff0`（`0x45b8f5` / `0x45b904` / `0x45b913` / `0x45b922`、`objdump_text.txt:131868-131892`）。型チェックは `0x45b8da: cmp cl,0x16` / `0x45b8df: cmp cl,0x14`（`:131863-131866`）[確定(命令)]。"}
  - {target: 0x47aaa5, status: hypothesis, text: "- 16 スロットのループ: `0x47aaa5` の `call 0x468ff0` は `ebx` を `0..0xf` で回し、`0x47aaf3: cmp ebx,0x10` / `0x47aaf6: jb` で終端（`objdump_text.txt:178082-178115`）。別ループ `0x47ab05` は `edi` を `0..0xf` で回し、`push 1` を渡す（`:178118-178126`）[確定(命令)]。"}
  - {target: 0xb06588, status: hypothesis, text: "- 名前表 `0xb06588` の使用: `0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`、ループ終端 `0x5244c0: cmp esi,0x10`（`objdump_text.txt:427864,427877`）。他の参照は `0x47a9a6`（`:177982`）、`0x47ae1c`（`:178403`）、`0x47c2f5`（`:180046`）[確定(命令)]。"}
  - {target: 0x01, status: hypothesis, text: "- ARMO の実装経路: `renderer.cpp:4189` が `inventory::ItemFactory::getInstance().loadArmorsFromESM(esmMgr)` を呼び、`item_factory.cpp:30-64` が全 ARMO を `Item` に変換する。slot は `:44 item.equipSlot = armorBipedToSlot(a.bipedModelID);` で決まり、`:16-28` の `switch` は `0x01/0x08/0x20/0x40` の**値一致**で、`default` は `EquipSlot::Body` [確定(命令)]。"}
  - {target: 0x0003, status: hypothesis, text: "**Head の単一ビットレコードは ARMO/CLOT ともに 0 件**である。bit0 は `0x0003`（Head+Hair）と `0x003D`（Head+Upper+Lower+Hand+Foot）の中にしか存在しない。したがって Head の単一ビット例は作れない。以下は Body（UpperBody/LowerBody）と Feet（Foot）の単一ビット 5 件で、すべて expected slot と BMDT を実データで示す [確定(命令)]。"}
  - {target: 0x0009255F, status: hypothesis, text: "1  ARMO  0x0009255F  SEMadnessMagicCuirass2     Lesser Madness Cuirass  0400805a  0x0004  UpperBody (slot 2)"}
  - {target: 0x00008A76, status: hypothesis, text: "2  ARMO  0x00008A76  PitCuirass                 Pit Cuirass             04000000  0x0004  UpperBody (slot 2)"}
  - {target: 0x00092573, status: hypothesis, text: "3  ARMO  0x00092573  SEMadnessMagicGreaves2     Lesser Madness Greaves  0800805a  0x0008  LowerBody (slot 3)"}
  - {target: 0x00092553, status: hypothesis, text: "4  ARMO  0x00092553  SEMadnessMagicBoots2       Lesser Madness Boots    2000805a  0x0020  Foot (slot 5)"}
  - {target: 0x00000016, status: hypothesis, text: "5  CLOT  0x00000016  JailShoes                  Shoes                   20000094  0x0020  Foot (slot 5)"}
  - {target: 0xb06588, status: hypothesis, text: "- 期待 slot の根拠は `0xb06588[2]=UpperBody`、`[3]=LowerBody`、`[5]=Foot` と `1<<slot`（`0x0004` / `0x0008` / `0x0020`）の一致。各 BMDT の low16 は期待ビットのみ [確定(命令)]。"}
  - {target: 0x000972BB, status: hypothesis, text: "- Head の補助証拠: ARMO `0x000972BB SE32CirionsHelmet4 \"Count Cirion's Helmet\"` は BMDT `03008000`、low16 `0x0003`（bit0 Head + bit1 Hair）で、`0xb06588[0]` と `[1]` の両方に一致する。これは単一ビットではないため上の 5 件には含めない [確定(命令)]。"}
  - {target: 0x0000C4D5, status: hypothesis, text: "例: ARMO `0x0000C4D5 MQEmperorRobeArmor \"Emperor's Robe\"`、BMDT `0c00c000`、low16 `0x000C`、bits 2,3 [確定(命令)]。"}
  - {target: 0x4691b0, status: hypothesis, text: "- `0x4691b0` で ARMO の `TESBipedModelForm*` が `[record+0x64]` として返る（型 byte `0x14`）。`0x469b81` の `lea ecx,[esi+0x64]` も同じ form を渡す [確定(命令)]。"}
  - {target: 0x468ff0, status: hypothesis, text: "- `0x468ff0` の `movzx eax,WORD PTR [eax+0x4]` は `0x000C`。`edx=1<<slot` として:"}
  - {target: 0x0004, status: hypothesis, text: "- slot 2: `edx=0x0004`、`test 0x0004,0x000C` → 非 0 → `al=1`（UpperBody）"}
  - {target: 0x0008, status: hypothesis, text: "- slot 3: `edx=0x0008`、`test 0x0008,0x000C` → 非 0 → `al=1`（LowerBody）"}
  - {target: 0x0010, status: hypothesis, text: "- slot 4: `edx=0x0010`、`test 0x0010,0x000C` → 0 → `al=0`"}
  - {target: 0x47aaa5, status: hypothesis, text: "- `0x47aaa5` の 16 回ループ（`ebx=0..0xf`）と `0x47ab05` の 16 回ループ（`edi=0..0xf`）が各 slot で `0x468ff0` を呼ぶため、このレコードは slot 2 と slot 3 の**両方で真**になる。名前表 `0xb06588[2]` / `[3]` は `UpperBody` / `LowerBody` [確定(命令)]。"}
  - {target: 0x0004967B, status: hypothesis, text: "- 条件3（Tail 全件）: PASS。ARMO 2 件（`0x0004967B` / `0x00049673`）、CLOT 0 件、単一 Tail 0 件。両方とも Dwarven heavy armor の兄弟レコード群から外れた BMDT 異常で、種族参照は無い。原因は未確認（[推測]）。"}
  - {target: 0x4691b0, status: hypothesis, text: "- 条件5（装着経路）: PASS。exe は `0x4691b0` でフォームを取得し、`0x468ff0` の `WORD [form+4] & (1<<slot)` で BMDT を読む。`0x469020` は同じ word の set/clear、`0x469050` は ring/amulet の 3 ビットを読む。`0xb06588` は `0x524493` で index され、ループは `cmp esi,0x10`。app 側の ARMO は `bipedModelID` 未代入、CLOT は BMDT 非参照である。"}
  - {target: 0x468ff0, status: hypothesis, text: "- exe の複数ビットが「複数スロットへの同時装着」を意味するか、UI 上の候補判定だけか。`0x468ff0` が slot ごとに真を返すことは確定したが、上位の装備確定処理は未追跡 [部分確定]。"}
  - {target: 0x8000, status: hypothesis, text: "- `0x8000` の 2 件が特定の RACE / NPC_ から参照されるか。参照関係は本 probe の範囲外 [未確認]。"}
  - {target: 0xffff, status: hypothesis, text: "1. 親レーン: `decodeArmor` で `bipedModelID` を BMDT low16 から設定するか、`armorBipedToSlot` を `bmdtFlags & 0xffff` のビットテストへ置換する。16 要素表 `0xb06588` の slot 名と `1<<slot` をそのまま使う。"}
  - {target: 0xffff, status: hypothesis, text: "2. `ClothingConverter::determineEquipSlot` の文字列ヒューリスティックを、CLOT の `bmdtFlags & 0xffff` のビットテストへ置換するか、少なくとも BMDT を優先する。現行は Tail/Shield/Hand の BMDT を無視する。"}
  - {target: 0x0004967B, status: hypothesis, text: "3. `0x0004967B` / `0x00049673` の Tail 異常をテスト fixture に固定し、`0x8004` / `0xA000` が slot 2+15 / 13+15 に展開されることを検証する。"}
  - {target: 0x468ff0, status: hypothesis, text: "4. `0x468ff0` の `[esp+8] != 0 && slot == 1` 特殊枝（Head の byte テスト）と、`0x469050` の ring/amulet 3 ビットの高水準用途を必要なら追加調査する。"}
値表: claims.tsv#47907-48095, targets.tsv

# v934 — BMDT 全数 census（Lane AD）

計測日: 2026-12-16。read-only レーン（`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし、正典 read-only）。
正典: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B）、`/mnt/d/re/objdump_text.txt`（md5 `e32d8669108dab85c334ce1a8d6f9f7c`、112,544,890 B）。
probe/出力: `/tmp/opencode/v934_probe.py`（ESM 全数 census、CSV 生成）、`/tmp/opencode/v934_out.txt`（434 行の集計ログ）、`/tmp/opencode/v934_exe_out.txt`（objdump の該当行抜粋）、`/tmp/opencode/v934_stdout.txt`。
計測時点の app 側ハッシュ（行番号の基準）: `esm_reader.cpp` `d81184ad0365ee08053250a0c9eee3bbaa19e67f`、`esm_reader.h` `afd3f3fe369263c7972e1e91dd65f54ffae8a555`、`item_factory.cpp` `6e70e7ad9b4d145623bcdf4cf6c98524a24e4934`、`clothing_converter.cpp` `07180546c79060dee06d9e7c3581c2ebe4a86ccc`、`renderer.cpp` `55c40ec0e09b95ac2a4cbf624c10ff5e9d2bab01`。`esm_reader.cpp` は計測中に別レーンが編集して行番号が移動したため、以下の app 行番号は上記ハッシュ時点の値である。

## 質問

1. BMDT 値を ARMO / CLOT 別に全数集計し、4 B のローワード・上位語、bit0..15 と範囲外ビットの件数を出す。
2. 表の範囲外ビット、複数ビット、0 ビットの件数を出す。
3. `0x8000`（Tail）を持つ ARMO を全件列挙し、種族または該当レコードの性質と対応づける。全件を CSV に出す。
4. `bipedModelID` が空の ARMO の件数とスロット分布を出し、未代入（コード側）か実データ無しかを切り分ける。
5. 装着経路で BMDT がどう読まれるかを、exe の `0x468ff0` / `0x469020` / `0x4691b0` 等と app の `armorBipedToSlot` / 装備処理の行番号で追う。exe が 16 要素表 `0xb06588` と `1<<slot` を使うことを実測で再確認する。

## 事実

### 0. 入力・走査・完全性

- ESM 全走査で ARMO **996** 件、CLOT **604** 件、合計 **1600** 件を取得した。型別件数は `{'ARMO': 996, 'CLOT': 604}`。ARMO/CLOT に圧縮レコードは無く、圧縮は他型（`NPC_` 2482、`PGRD` 8224、`LAND` 31083）だけであった [確定(命令)]。
- 1600 件すべてに BMDT があり、BMDT 長は ARMO `{4: 996}`、CLOT `{4: 604}`。BMDT 欠落 0、BMDT 重複 0、サブレコード切り出しエラー 0 [確定(命令)]（`/tmp/opencode/v934_out.txt:2-5,133`）。
- レコードフラグは ARMO `0x0` 973 / `0x400` 23、CLOT `0x0` 570 / `0x400` 34。`0x400` はクエストアイテム [確定(命令)]。
- 16 要素表 `0xb06588` を EXE の `.data`（file offset `0x705188`）から直接読み直し、v926 の 16 要素と一致した [確定(命令)]:

```text
idx table VA   ptr       string       bit
0   0xb06588   0xa3cc08  Head         0x0001
1   0xb0658c   0xa3cc00  Hair         0x0002
2   0xb06590   0xa3cbf4  UpperBody    0x0004
3   0xb06594   0xa3cbe8  LowerBody    0x0008
4   0xb06598   0xa3cbe0  Hand         0x0010
5   0xb0659c   0xa3cbd8  Foot         0x0020
6   0xb065a0   0xa3cbcc  RightRing    0x0040
7   0xb065a4   0xa3cbc0  LeftRing     0x0080
8   0xb065a8   0xa3cbb8  Amulet       0x0100
9   0xb065ac   0xa348dc  Weapon       0x0200
10  0xb065b0   0xa3cc24  BackWeapon   0x0400
11  0xb065b4   0xa3cc18  SideWeapon   0x0800
12  0xb065b8   0xa3cc10  Quiver       0x1000
13  0xb065bc   0xa33bfc  Shield       0x2000
14  0xb065c0   0xa3cab8  Torch        0x4000
15  0xb065c4   0xa3cbb0  Tail         0x8000
```

### 1. BMDT 全数集計

BMDT 4 B は little endian で、`low16 = bytes[0..1]`（biped flags）、`byte2 = general flags`、`byte3 = pad` と解釈した。4 B 全体を `uint32` とした上位語は `high16 = byte2 | (byte3 << 8)` である。ARMO 996 / CLOT 604 の全件を CSV に記録した（1 レコード 1 行、列は後述）。

#### 1.1 ARMO 996 件のローワード（low16）全分布

```text
low16    n
0x0002  171
0x0003   42
0x0004  152
0x0008  119
0x000C    7
0x0010  135
0x0020  119
0x003C   36
0x003D    7
0x0100    1
0x2000  205
0x8004    1
0xA000    1
合計     996（13 種）
```

#### 1.2 CLOT 604 件のローワード（low16）全分布

```text
low16    n
0x0002   21
0x0003    1
0x0004   51
0x0008   32
0x000C   64
0x0010    3
0x0014    2
0x001C    2
0x0020   30
0x002C    2
0x003C   27
0x0040  217
0x007C    2
0x0080   43
0x00C0    1
0x0100  106
合計     604（16 種）
```

#### 1.3 bit0..15 の件数（複数ビットを含む membership）

```text
bit mask   name        ARMO total  ARMO single-only  CLOT total  CLOT single-only
0   0x0001 Head              49               0           1                0
1   0x0002 Hair             213             171          22               21
2   0x0004 UpperBody        203             152         150               51
3   0x0008 LowerBody        169             119         129               32
4   0x0010 Hand             178             135          36                3
5   0x0020 Foot             162             119          61               30
6   0x0040 RightRing          0               0         220              217
7   0x0080 LeftRing           0               0          44               43
8   0x0100 Amulet             1               1         106              106
9   0x0200 Weapon             0               0           0                0
10  0x0400 BackWeapon         0               0           0                0
11  0x0800 SideWeapon         0               0           0                0
12  0x1000 Quiver             0               0           0                0
13  0x2000 Shield           206             205           0                0
14  0x4000 Torch              0               0           0                0
15  0x8000 Tail               2               0           0                0
```

- ARMO の bit 合計は 1183（996 レコード中 94 件が複数ビット）。CLOT の bit 合計は 769（604 レコード中 101 件が複数ビット）。[確定(命令)]
- **bit0 Head の単一ビットレコードは ARMO/CLOT とも 0 件**。ARMO の Head 49 件は `0x0003`（Head+Hair、42 件）と `0x003D`（Head+UpperBody+LowerBody+Hand+Foot、7 件）、CLOT の Head 1 件は `0x0003`（1 件）である [確定(命令)]。

#### 1.4 上位語（high16 = byte2 | byte3<<8）

- ARMO: high16 は 47 種。high16=0 は 92 件、非 0 は 904 件。byte2 は 14 種、byte3 は 15 種。byte3 が 0 のレコードは 462 件、非 0 は 534 件。4 B 全体が 0 のレコードは 0 件 [確定(命令)]。
- CLOT: high16 は 37 種。high16=0 は 398 件、非 0 は 206 件。byte2 は 4 種、byte3 は 27 種。byte3 が 0 のレコードは 425 件、非 0 は 179 件。4 B 全体が 0 のレコードは 0 件 [確定(命令)]。

ARMO byte2（general flags）全分布:

```text
byte2   n
0x00  335
0x01   41
0x02   68
0x40   21
0x41    6
0x42    1
0x80  321
0x81   56
0x82   53
0x83    8
0xC0   55
0xC1    8
0xC2   17
0xC3    6
```

CLOT byte2 全分布:

```text
byte2   n
0x00  521
0x02   77
0x40    3
0x42    3
```

ARMO byte3（pad）全分布:

```text
byte3   n
0x00  462
0x01   80
0x0D    8
0x3E   10
0x45    8
0x46    3
0x5A  337
0x61   13
0x65    9
0x69    5
0x6C    6
0x7C    7
0xBD   14
0xCD    7
0xFF   27
```

CLOT byte3（pad）全分布:

```text
byte3   n
0x00  425
0x01    3
0x02   17
0x04    2
0x09    2
0x25    2
0x3E    4
0x3F    3
0x41    8
0x42    1
0x43    6
0x44    1
0x45   24
0x53    2
0x5C   16
0x62    1
0x69   11
0x6F    1
0x70    6
0x77    1
0x7B    2
0x94    1
0xBD    6
0xC2    1
0xCD   54
0xDE    1
0xFF    3
```

上位語の bit16..31（4 B 全体のビット位置）の membership:

```text
bit  mask (4B)    ARMO  CLOT
16   0x00010000    125     0
17   0x00020000    153    80
18   0x00040000      0     0
19   0x00080000      0     0
20   0x00100000      0     0
21   0x00200000      0     0
22   0x00400000    114     6
23   0x00800000    524     0
24   0x01000000    171   128
25   0x02000000    377    43
26   0x04000000     99   119
27   0x08000000    421   103
28   0x10000000    395    45
29   0x20000000     91    40
30   0x40000000    422   139
31   0x80000000     48    66
```

- bit23（`0x00800000`）は byte2 bit7 = heavy armour で、ARMO の 524 件（`armorType == 1` の 524 件）と一致する [確定(命令)]。CLOT の byte2 は 0x01/0x02/0x40/0x42 のみで、heavy ビットは無い。
- byte3 は仕様上の pad で、実データでは `0x5A`・`0xCD` などのゴミ値が入る。high16 の非 0 は大半がこの pad と general flags によるもので、biped スロットのビットではない [確定(命令)]。current decode も ARMO/CLOT とも byte3 を捨て、3 B だけを `bmdtFlags` に入れる（`esm_reader.cpp:2091-2095` / `:2537-2541`）[確定(命令)]。

### 2. 範囲外ビット、複数ビット、0 ビット

```text
項目                                      ARMO 996   CLOT 604
low16 == 0（biped 0 ビット）                     0          0
low16 が単一ビット                              902        503
low16 が複数ビット                               94        101
bit count 2 / 3 / 4 / 5                    51/0/36/7  68/4/27/2
low16 の表外ビット（0..15 以外）                  0          0
high16 非 0（4B 上位語にビットがある）           904        206
4B 全体が 0                                      0          0
```

- 16 要素表は bit0..15 をすべて覆うため、**biped ワード low16 に表外ビットは 0 件**である。`low16 & ~0xFFFF` は定義上常に 0 [確定(命令)]。
- 4 B 全体を 32 bit の biped マスクと誤解すると、bit16..31 にビットがあるレコードが ARMO 904 / CLOT 206 件ある。しかし BMDT の仕様は low16 が biped flags、byte2 が general flags、byte3 が pad であり、exe の読み手も `WORD [form+4]`（2 B）だけを読む（後述）。したがってこれらは「biped 表外ビット」ではない [確定(命令)]。例: ARMO `0x00000C09 BladesHelmet` は BMDT `02008000` で high16 `0x0080`（byte2 の heavy ビット）、CLOT `0x00097153 SE32RingofBurden` は BMDT `40004000` で high16 `0x0040`（byte2 の 0x40）を持つ。どちらも low16 は表内の biped ビットだけである。

### 3. `0x8000`（Tail）を持つ ARMO 全件

Tail ビットを持つレコードは **ARMO 2 件、CLOT 0 件**。単一ビットの Tail レコードは 0 件で、2 件とも他ビットとの複数ビットである [確定(命令)]。

```text
RECT  FormID     EDID                                      FULL                  BMDT      low16   bits       slots
ARMO  0x0004967B EnchDwarvenCuirassResistNormalWeapons     Weaponbane Cuirass    04808200  0x8004  2,15       UpperBody, Tail
ARMO  0x00049673 EnchDwarvenShieldFrostShield              Mountaineer's Shield  00a08000  0xA000  13,15      Shield, Tail
```

レコードの性質（ESM 実測）:

```text
0x0004967B Weaponbane Cuirass
  byte2=0x82 general flags, byte3=0x00, armorType=1 (heavy), armorRating=12.5,
  value=400, health=800, weight=40.0, ENAM=0x0004786A,
  MODL=Armor\Dwarven\M\Cuirass.NIF, MOD2=Armor\Dwarven\M\Cuirass_gnd.NIF
  subrecords: BMDT DATA EDID ENAM FULL ICON MO2B MO2T MOD2 MODB MODL MODT

0x00049673 Mountaineer's Shield
  byte2=0x80 general flags, byte3=0x00, armorType=1 (heavy), armorRating=15.0,
  value=210, health=600, weight=16.0, ENAM=0x0004784C,
  MODL=Armor\Dwarven\Shield.NIF, MOD2=Armor\Dwarven\Shield.NIF
  subrecords: BMDT DATA EDID ENAM FULL ICON MO2B MO2T MOD2 MODB MODL MODT
```

- 両レコードとも ARMO に種族参照（RACE/RNAM 等）を持たない。種族ではなく「Dwarven の heavy armor」という性質だけを持つ [確定(命令)]。
- 同じ MODL を共有する ARMO は、cuirass が 7 件、shield が 13 件。Tail を持つ 2 件を除く全兄弟は、cuirass が `04008200`（low16 `0x0004`）、shield が `00208000`（low16 `0x2000`）で Tail ビットを持たない [確定(命令)]。したがって 2 件は同一モデル集団の中の単発の BMDT 異常である。原因（意図的な Tail 隠蔽か、データ誤りか）は未確認 [推測]。
- 参考: global slot 15 は RACE body local 4 に対応する（`0xb06574 = [2,3,4,5,15]`、v926 `:61-71`）。これは Tail が獣人系の body 部位名であることを示すが、上記 2 件の ARMO を特定種族へ結び付けるデータは無い [部分確定]。

### 4. `bipedModelID` が空の ARMO

- `ArmorData::bipedModelID` は `esm_reader.h:981` で `uint32_t bipedModelID = 0;` と宣言されるだけである。`app/src/main/cpp` 全体の grep で `bipedModelID` の出現は宣言 1 件と `item_factory.cpp:16,21,44` のみで、**代入箇所は存在しない** [確定(命令)]。
- `decodeArmor`（`esm_reader.cpp:2080-2098`）は BMDT から `armor.bmdtFlags` と `armor.armorType` を設定するが、`bipedModelID` は設定しない [確定(命令)]。したがって ARMO 996/996 で `bipedModelID == 0` である。
- 実データ側は BMDT 996/996 が存在し、長さも 4 B で欠落 0。**「実データ無し」ではなく、decode の未代入（コード側）** である [確定(命令)]。ESM に `bipedModelID` という独立サブレコードは無く、BMDT の low16 が相当する。
- 現行 `armorBipedToSlot`（`item_factory.cpp:16-28`）は `switch (bipedModelID)` の**値一致**で、ビットテストではない。`bipedModelID=0` は `:26 default` に落ちるため、`loadArmorsFromESM`（`item_factory.cpp:30-64`）の全 996 件が `EquipSlot::Body` になる [確定(命令)]（`:44`、`:21-26`）。
- 参考として、`bipedModelID` に BMDT low16 を正しく入れた場合の ARMO のビット所属分布は §1.3 の ARMO 列（Head 49 / Hair 213 / UpperBody 203 / LowerBody 169 / Hand 178 / Foot 162 / Amulet 1 / Shield 206 / Tail 2、他 0）。複数ビット 94 件のため合計は 1183 で、996 ではない [確定(命令)]。
- CLOT 側に `bipedModelID` フィールドは無い。`ClothingData` は `bmdtFlags` だけを持ち（`esm_reader.h:1332`）、`ClothingConverter::determineEquipSlot`（`clothing_converter.cpp:78-137`）は `editorID` と `modelPath` の文字列ヒューリスティックだけで slot を決め、`bmdtFlags` を読まない [確定(命令)]。このヒューリスティックを 604 件に適用した分布は Body 216 / Accessory 330 / Feet 29 / Head 28 / Hands 1 で、BMDT の Tail/Shield/Hand 等とは一致しない [確定(命令)]。

### 5. 装着経路の BMDT 読み取り（exe と app）

#### 5.1 exe: BMDT の実際の読み手

- `0x4691b0`（objdump `objdump_text.txt:151160-151172`）: 引数のフォーム `[ecx+4]` の型 byte を見て、`0x14`（ARMO）なら `lea eax,[ecx+0x64]`、`0x16`（CLOT）なら `lea eax,[ecx+0x5c]` を返す。返り値は `TESBipedModelForm*` で、その `+4` が BMDT の biped word である [確定(命令)]。`0x4691ba: movzx edx,BYTE PTR [ecx+0x4]`、`0x4691be: sub edx,0x14`、`0x4691c8: lea eax,[ecx+0x5c]`、`0x4691cc: lea eax,[ecx+0x64]`。
- `0x468ff0`（`objdump_text.txt:150980-150995`）: 第 1 引数 `cl` をスロット番号として `movzx eax,WORD PTR [eax+0x4]`（BMDT low16）、`mov edx,1`、`shl edx,cl`、`test edx,eax`、`setne al`。**`1 << slot` と BMDT low16 の AND** である [確定(命令)]。EXE の生バイトでも `0x468ff0` の file offset `0x683f0` に `0f b7 40 04 ba 01 00 00 00 d3 e2 85 c2 0f 95 c0` を確認した。`[esp+8] != 0 && slot == 1` の特殊枝（`0x469002: test BYTE PTR [eax+0x4],1`）だけは byte テストである [確定(命令)]。
- `0x469020`（`:150997-151007`）: `mov eax,1` / `shl eax,cl` / `cmp BYTE PTR [esp+8],0` / `or WORD PTR [edx+0x4],ax`（set）または `not eax` / `and WORD PTR [edx+0x4],ax`（clear）。BMDT の bit を立てる/消す [確定(命令)]。呼び出し例は `0x44c043`（slot 2 を set、CLOT `+0x5c`）と `0x44c054`（slot 3）で、objdump `:109844,109849`。
- `0x469050`（`:151020-151034`）: `WORD [ecx+4]` の bit6/bit7/bit8（`0x0040` RightRing / `0x0080` LeftRing / `0x0100` Amulet）を `shr`/`test` で判定する。リング・アミュレットの 3 ビットを同じ BMDT 語から読む [確定(命令)]。
- 装備側の ARMO 呼び出し: `0x469b7e: lea ecx,[esi+0x64]` → `0x469b81: call 0x468ff0`。直前に `0x469b76: cmp ebx,0xffffffff` で slot 引数の無効値を除外している（`objdump_text.txt:152235-152240`）。CLOT 側は `0x469c1e: lea ecx,[esi+0x5c]` → `0x469c21: call 0x468ff0`（`:152306-152311`）。ARMO は `+0x64` の form から `+4`、すなわちレコード `+0x68` の word を読む。CLOT は `+0x5c` の form から `+4`、レコード `+0x60` の word を読む [確定(命令)]。
- `0x45b8e5: call 0x4691b0` の後、`push 0x7`（slot 7 LeftRing）、`push 0x6`（slot 6 RightRing）、`push 0x8`（slot 8 Amulet）、`push 0xd`（slot 13 Shield）で `call 0x468ff0`（`0x45b8f5` / `0x45b904` / `0x45b913` / `0x45b922`、`objdump_text.txt:131868-131892`）。型チェックは `0x45b8da: cmp cl,0x16` / `0x45b8df: cmp cl,0x14`（`:131863-131866`）[確定(命令)]。
- 16 スロットのループ: `0x47aaa5` の `call 0x468ff0` は `ebx` を `0..0xf` で回し、`0x47aaf3: cmp ebx,0x10` / `0x47aaf6: jb` で終端（`objdump_text.txt:178082-178115`）。別ループ `0x47ab05` は `edi` を `0..0xf` で回し、`push 1` を渡す（`:178118-178126`）[確定(命令)]。
- 名前表 `0xb06588` の使用: `0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`、ループ終端 `0x5244c0: cmp esi,0x10`（`objdump_text.txt:427864,427877`）。他の参照は `0x47a9a6`（`:177982`）、`0x47ae1c`（`:178403`）、`0x47c2f5`（`:180046`）[確定(命令)]。

#### 5.2 app: ARMO / CLOT の装備経路

- ARMO の実装経路: `renderer.cpp:4189` が `inventory::ItemFactory::getInstance().loadArmorsFromESM(esmMgr)` を呼び、`item_factory.cpp:30-64` が全 ARMO を `Item` に変換する。slot は `:44 item.equipSlot = armorBipedToSlot(a.bipedModelID);` で決まり、`:16-28` の `switch` は `0x01/0x08/0x20/0x40` の**値一致**で、`default` は `EquipSlot::Body` [確定(命令)]。
- `bipedModelID` は §4 のとおり常に 0 なので、現行の実装では ARMO 996 件がすべて `Body` になる。装備時の消費側は `EquipmentManager::equip`（`equipment_manager.cpp:5-12`）で、`slotToIndex(item.equipSlot)` を使うだけで BMDT を再読しない [確定(命令)]。UI の装備表示も `ui_inventory_panel.cpp:587-597` が `getEquipped(item.equipSlot)` を読むだけである [確定(命令)]。
- CLOT の `ClothingConverter::convertToItem`（`clothing_converter.cpp:27-47`）は `:35 item.equipSlot = determineEquipSlot(clothing);` を呼ぶが、`determineEquipSlot`（`:78-137`）は `clothing.editorID` / `clothing.modelPath` の小文字文字列だけを判定し、`clothing.bmdtFlags` を参照しない [確定(命令)]。さらに `app/src/main/cpp` 内で `ClothingConverter` のインスタンス生成・`convertAllClothing` 呼び出しは見つからず、定義だけが存在する [確定(命令)(negative)]。
- 別系統の `InventoryManager::loadItemsFromESM`（`inventory_manager.cpp:121-207`）は ARMO/CLOT を `ItemType::ARMOR` / `CLOTHING` として登録するが、`equipSlot` を設定せず、BMDT も読まない。`renderer.cpp:3544` から呼ばれる [確定(命令)]。したがって app 側には「BMDT を読む装備経路」は現状存在しない（ARMO の `bmdtFlags` は decode されるが装備に未使用、CLOT は `bmdtFlags` 自体を読まない）[確定(命令)].

## 陰性対照

監査が空振りでないことを示す実データと命令の対応。

### 単一ビット 5 件（Head / Body / Feet）

**Head の単一ビットレコードは ARMO/CLOT ともに 0 件**である。bit0 は `0x0003`（Head+Hair）と `0x003D`（Head+Upper+Lower+Hand+Foot）の中にしか存在しない。したがって Head の単一ビット例は作れない。以下は Body（UpperBody/LowerBody）と Feet（Foot）の単一ビット 5 件で、すべて expected slot と BMDT を実データで示す [確定(命令)]。

```text
#  RECT  FormID      EDID                       FULL                    BMDT      low16   expected slot
1  ARMO  0x0009255F  SEMadnessMagicCuirass2     Lesser Madness Cuirass  0400805a  0x0004  UpperBody (slot 2)
2  ARMO  0x00008A76  PitCuirass                 Pit Cuirass             04000000  0x0004  UpperBody (slot 2)
3  ARMO  0x00092573  SEMadnessMagicGreaves2     Lesser Madness Greaves  0800805a  0x0008  LowerBody (slot 3)
4  ARMO  0x00092553  SEMadnessMagicBoots2       Lesser Madness Boots    2000805a  0x0020  Foot (slot 5)
5  CLOT  0x00000016  JailShoes                  Shoes                   20000094  0x0020  Foot (slot 5)
```

- 期待 slot の根拠は `0xb06588[2]=UpperBody`、`[3]=LowerBody`、`[5]=Foot` と `1<<slot`（`0x0004` / `0x0008` / `0x0020`）の一致。各 BMDT の low16 は期待ビットのみ [確定(命令)]。
- Head の補助証拠: ARMO `0x000972BB SE32CirionsHelmet4 "Count Cirion's Helmet"` は BMDT `03008000`、low16 `0x0003`（bit0 Head + bit1 Hair）で、`0xb06588[0]` と `[1]` の両方に一致する。これは単一ビットではないため上の 5 件には含めない [確定(命令)]。

### 複数ビット 1 件の付与先（exe 命令）

例: ARMO `0x0000C4D5 MQEmperorRobeArmor "Emperor's Robe"`、BMDT `0c00c000`、low16 `0x000C`、bits 2,3 [確定(命令)]。

- `0x4691b0` で ARMO の `TESBipedModelForm*` が `[record+0x64]` として返る（型 byte `0x14`）。`0x469b81` の `lea ecx,[esi+0x64]` も同じ form を渡す [確定(命令)]。
- `0x468ff0` の `movzx eax,WORD PTR [eax+0x4]` は `0x000C`。`edx=1<<slot` として:
  - slot 2: `edx=0x0004`、`test 0x0004,0x000C` → 非 0 → `al=1`（UpperBody）
  - slot 3: `edx=0x0008`、`test 0x0008,0x000C` → 非 0 → `al=1`（LowerBody）
  - slot 4: `edx=0x0010`、`test 0x0010,0x000C` → 0 → `al=0`
- `0x47aaa5` の 16 回ループ（`ebx=0..0xf`）と `0x47ab05` の 16 回ループ（`edi=0..0xf`）が各 slot で `0x468ff0` を呼ぶため、このレコードは slot 2 と slot 3 の**両方で真**になる。名前表 `0xb06588[2]` / `[3]` は `UpperBody` / `LowerBody` [確定(命令)]。

## 判定

- 条件1（BMDT 全数集計）: PASS。ARMO 996 / CLOT 604、BMDT 欠落 0、長さ 4 B 固定、low16・byte2・byte3・bit membership を全数集計した。
- 条件2（表外・複数・0 ビット）: PASS。biped low16 の表外ビット 0 件、複数ビット ARMO 94 / CLOT 101、low16=0 は 0/0、4 B 全体の 0 も 0/0。上位語 bit16..31 の非 0 は ARMO 904 / CLOT 206 件だが、仕様上の general flags / pad であり biped ビットではない。
- 条件3（Tail 全件）: PASS。ARMO 2 件（`0x0004967B` / `0x00049673`）、CLOT 0 件、単一 Tail 0 件。両方とも Dwarven heavy armor の兄弟レコード群から外れた BMDT 異常で、種族参照は無い。原因は未確認（[推測]）。
- 条件4（bipedModelID 空）: PASS。ARMO 996/996 が `bipedModelID == 0`。BMDT は 996/996 に存在するため「実データ無し」ではなく、`decodeArmor` が `bipedModelID` を代入しないコード側の未実装。現行の `armorBipedToSlot(0)` により全件 `EquipSlot::Body`。
- 条件5（装着経路）: PASS。exe は `0x4691b0` でフォームを取得し、`0x468ff0` の `WORD [form+4] & (1<<slot)` で BMDT を読む。`0x469020` は同じ word の set/clear、`0x469050` は ring/amulet の 3 ビットを読む。`0xb06588` は `0x524493` で index され、ループは `cmp esi,0x10`。app 側の ARMO は `bipedModelID` 未代入、CLOT は BMDT 非参照である。

## 未確認

- Tail ビットを持つ 2 件の原因（意図的な Tail 隠蔽か、データ誤りか）。同一 MODL の兄弟が Tail を持たないことは確定したが、意図は未確認 [推測]。
- exe の複数ビットが「複数スロットへの同時装着」を意味するか、UI 上の候補判定だけか。`0x468ff0` が slot ごとに真を返すことは確定したが、上位の装備確定処理は未追跡 [部分確定]。
- app の `EquipmentManager::equip` の呼び出し元。`app/src/main/cpp` の grep では `equip(` の呼び出しが見つからず、UI は `getEquipped` のみを使う。実際のゲーム操作でこの経路が使われるかは未確認 [確定(命令)(negative)]。
- `byte3` のゴミ値がどこで生成されたか（ローダの未初期化メモリ由来か、ファイル上の値か）。値の分布は確定したが由来は未確認 [推測]。
- `0x8000` の 2 件が特定の RACE / NPC_ から参照されるか。参照関係は本 probe の範囲外 [未確認]。

## 次

1. 親レーン: `decodeArmor` で `bipedModelID` を BMDT low16 から設定するか、`armorBipedToSlot` を `bmdtFlags & 0xffff` のビットテストへ置換する。16 要素表 `0xb06588` の slot 名と `1<<slot` をそのまま使う。
2. `ClothingConverter::determineEquipSlot` の文字列ヒューリスティックを、CLOT の `bmdtFlags & 0xffff` のビットテストへ置換するか、少なくとも BMDT を優先する。現行は Tail/Shield/Hand の BMDT を無視する。
3. `0x0004967B` / `0x00049673` の Tail 異常をテスト fixture に固定し、`0x8004` / `0xA000` が slot 2+15 / 13+15 に展開されることを検証する。
4. `0x468ff0` の `[esp+8] != 0 && slot == 1` 特殊枝（Head の byte テスト）と、`0x469050` の ring/amulet 3 ビットの高水準用途を必要なら追加調査する。

## 停止条件の該当有無

- **biped ワード（low16）に 16 要素表の外側のビットは 0 件**（ARMO/CLOT とも）。したがって「表に無いビットが 1 件でもあれば FormID を出して止まる」には**該当しない**。
- 上位語 bit16..31 の非 0 は ARMO 904 / CLOT 206 件あるが、これは BMDT 仕様の general flags（byte2）と pad（byte3）であり、exe の biped 読み手も 2 B の low16 しか読まない。biped ビットとしての表外ビットではないため、停止しない。
- **装着経路が BMDT を読まないという停止条件には該当しない**（exe は読む）。ただし app 側は ARMO の `bipedModelID` 未代入、CLOT の BMDT 非参照であり、app の装着経路は現状 BMDT を実質的に読まない。これは停止ではなく、上記「次」の修正対象として報告する。
