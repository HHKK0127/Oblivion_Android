id: v929
title: v929 — BMDT ビット対応の監査（Lane T）
claim: コメントに列挙はあるが switch は :21 の switch (bipedModelID) で **1 値と一致する case だけ**を判定している（ビットテスト bipedModelID & (1<<slot) ではない）[確定(命令)]。bipedModelID に代入する箇所は app/src/main/
status: confirmed
kind: 確定
targets: 0xb06588, 0x2000, 0x0004, 0x0008, 0x8000, 0x0010, 0x0020, 0x0100, 0x468ff0, 0x0040, 0x0002, 0x0080
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0xb06588, status: hypothesis, text: "2. 16 要素表（`0xb06588` の `Head`..`Tail`）と突き合わせ、食い違いをスロット番号・ビット・行番号で列挙する。"}
  - {target: 0x8000, status: hypothesis, text: "3. `0x8000`（Tail）と `0x04` / `0x08` / `0x10` / `0x20` が正しく対応しているかを重点確認する。"}
  - {target: 0x01, status: hypothesis, text: ":18  // 0x01=head, 0x02=hair, 0x04=amulet, 0x08=body/upper, 0x10=lower,"}
  - {target: 0x20, status: hypothesis, text: ":19  // 0x20=hand, 0x40=foot, 0x80=shield, 0x200=ring, 0x400=knee,"}
  - {target: 0x800, status: hypothesis, text: ":20  // 0x800=finger, 0x1000=tail, 0x2000=weapon"}
  - {target: 0x01, status: hypothesis, text: ":22  case 0x01: return EquipSlot::Head;"}
  - {target: 0x08, status: hypothesis, text: ":23  case 0x08: return EquipSlot::Body;"}
  - {target: 0x20, status: hypothesis, text: ":24  case 0x20: return EquipSlot::Hands;"}
  - {target: 0x40, status: hypothesis, text: ":25  case 0x40: return EquipSlot::Feet;"}
  - {target: 0xb06588, status: hypothesis, text: "### 2. 正典 16 要素表 `0xb06588` の再確認"}
  - {target: 0xb06588, status: hypothesis, text: "v926（`tmp/re/v926_biped_slots.md:26-50`）の実測を EXE から再読み出しして一致を確認。`0xb06588` の 16 本の 4B ポインタを読んだ結果 [確定(命令)]:"}
  - {target: 0xb06588, status: confirmed, text: "0    0xb06588   0xa3cc08  Head         0x0001"}
  - {target: 0xb0658c, status: confirmed, text: "1    0xb0658c   0xa3cc00  Hair         0x0002"}
  - {target: 0xb06590, status: confirmed, text: "2    0xb06590   0xa3cbf4  UpperBody    0x0004"}
  - {target: 0xb06594, status: confirmed, text: "3    0xb06594   0xa3cbe8  LowerBody    0x0008"}
  - {target: 0xb06598, status: confirmed, text: "4    0xb06598   0xa3cbe0  Hand         0x0010"}
  - {target: 0xb0659c, status: confirmed, text: "5    0xb0659c   0xa3cbd8  Foot         0x0020"}
  - {target: 0xb065a0, status: confirmed, text: "6    0xb065a0   0xa3cbcc  RightRing    0x0040"}
  - {target: 0xb065a4, status: confirmed, text: "7    0xb065a4   0xa3cbc0  LeftRing     0x0080"}
  - {target: 0xb065a8, status: confirmed, text: "8    0xb065a8   0xa3cbb8  Amulet       0x0100"}
  - {target: 0xb065ac, status: confirmed, text: "9    0xb065ac   0xa348dc  Weapon       0x0200"}
  - {target: 0xb065b0, status: confirmed, text: "10   0xb065b0   0xa3cc24  BackWeapon   0x0400"}
  - {target: 0xb065b4, status: confirmed, text: "11   0xb065b4   0xa3cc18  SideWeapon   0x0800"}
  - {target: 0xb065b8, status: confirmed, text: "12   0xb065b8   0xa3cc10  Quiver       0x1000"}
  - {target: 0xb065bc, status: confirmed, text: "13   0xb065bc   0xa33bfc  Shield       0x2000"}
  - {target: 0xb065c0, status: confirmed, text: "14   0xb065c0   0xa3cab8  Torch        0x4000"}
  - {target: 0xb065c4, status: confirmed, text: "15   0xb065c4   0xa3cbb0  Tail         0x8000"}
  - {target: 0xb06574, status: confirmed, text: "- `0xb06574`（body local→global）: `[2, 3, 4, 5, 15]`、`0xb065c8`: `[0, 0, -1, -1, -1, -1, 1, 2, -1, 3, 4, 5, 6, 7, 8, -1]` を再読込で確認（v926 `:56-71` と一致）[確定(命令)]。"}
  - {target: 00468ff0, status: confirmed, text: "- EXE のビット判定 `FUN_00468ff0`（`0x468ff0`、`objdump_text.txt:150980-150996`）: `0x46900c: movzx eax,WORD PTR [eax+0x4]` / `0x469010: mov edx,1` / `0x469015: shl edx,cl` / `0x469017: test edx,eax` / `0x469019: setne al`。`cl=[esp+4]` が **スロット番号 = ビット位置** [確定(命令)]。"}
  - {target: 0x524280, status: confirmed, text: "- 名前表とビット位置の結合は `0x524280` 側: `0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`（`objdump_text.txt:427864`）、ループ終端 `0x5244bd: add esi,1` / `0x5244c0: cmp esi,0x10`（`:427877`）[確定(命令)]。"}
  - {target: 0xb06588, status: hypothesis, text: "| ビット | 正典 0xb06588 名 | item_factory.cpp:18-20 の記述 | 判定 |"}
  - {target: 0x0001, status: hypothesis, text: "| 0x0001 | Head | `:18 0x01=head` | 一致 |"}
  - {target: 0x0002, status: hypothesis, text: "| 0x0002 | Hair | `:18 0x02=hair` | 一致（ただし switch に case 無し） |"}
  - {target: 0x0004, status: hypothesis, text: "| 0x0004 | UpperBody | `:18 0x04=amulet` | 不一致（Amulet は 0x0100） |"}
  - {target: 0x0008, status: hypothesis, text: "| 0x0008 | LowerBody | `:18 0x08=body/upper` | 不一致（UpperBody は 0x0004） |"}
  - {target: 0x0010, status: hypothesis, text: "| 0x0010 | Hand | `:18 0x10=lower` | 不一致（LowerBody は 0x0008） |"}
  - {target: 0x0020, status: hypothesis, text: "| 0x0020 | Foot | `:19 0x20=hand` | 不一致（Hand は 0x0010） |"}
  - {target: 0x0040, status: hypothesis, text: "| 0x0040 | RightRing | `:19 0x40=foot` | 不一致（Foot は 0x0020） |"}
  - {target: 0x0080, status: hypothesis, text: "| 0x0080 | LeftRing | `:19 0x80=shield` | 不一致（Shield は 0x2000） |"}
  - {target: 0x0100, status: hypothesis, text: "| 0x0100 | Amulet | 記述なし | 欠落 |"}
  - {target: 0x0200, status: hypothesis, text: "| 0x0200 | Weapon | `:19 0x200=ring` | 不一致（ring は 0x0040/0x0080） |"}
  - {target: 0x0400, status: hypothesis, text: "| 0x0400 | BackWeapon | `:19 0x400=knee` | 不一致・表に無い名 `knee` |"}
  - {target: 0x0800, status: hypothesis, text: "| 0x0800 | SideWeapon | `:20 0x800=finger` | 不一致・表に無い名 `finger` |"}
  - {target: 0x1000, status: hypothesis, text: "| 0x1000 | Quiver | `:20 0x1000=tail` | 不一致（Tail は 0x8000） |"}
  - {target: 0x2000, status: hypothesis, text: "| 0x2000 | Shield | `:20 0x2000=weapon` | 不一致（Weapon は 0x0200） |"}
  - {target: 0x4000, status: hypothesis, text: "| 0x4000 | Torch | 記述なし | 欠落 |"}
  - {target: 0x8000, status: hypothesis, text: "| 0x8000 | Tail | 記述なし | 欠落 |"}
  - {target: 0x0001, status: hypothesis, text: "コメントの合計: 記述 13 ビットのうち一致 **2**（0x0001, 0x0002）、不一致 **11**、欠落 **3**（0x0100, 0x4000, 0x8000）。表に無い名称 `knee`（0x0400）・`finger`（0x0800）が 2 件 [確定(命令)]。"}
  - {target: 0x0001, status: hypothesis, text: "| :22 | 0x0001 | Head | slot 0 Head | 一致 |"}
  - {target: 0x0008, status: hypothesis, text: "| :23 | 0x0008 | Body | slot 3 LowerBody | 不一致（Body は slot 2 UpperBody 0x0004） |"}
  - {target: 0x0020, status: hypothesis, text: "| :24 | 0x0020 | Hands | slot 5 Foot | 不一致（Hands は slot 4 Hand 0x0010） |"}
  - {target: 0x0040, status: hypothesis, text: "| :25 | 0x0040 | Feet | slot 6 RightRing | 不一致（Feet は slot 5 Foot 0x0020） |"}
  - {target: 0x0004, status: hypothesis, text: "| :26 | default | Body | case 以外の全値（未処理 12 ビット） | 不一致（slot 2 UpperBody 0x0004 だけは偶然 Body、他は誤帰属） |"}
  - {target: 0x01, status: hypothesis, text: "- switch の case は `0x01` の 1 件だけがビット名と一致し、残り 3 case が誤対応。`0x04`（UpperBody）/`0x10`（Hand）/`0x80`（LeftRing）/`0x100`（Amulet）/`0x2000`（Shield）/`0x4000`（Torch）/`0x8000`（Tail）を含む値はすべて `:26 default` に落ちる [確定(命令)]。"}
  - {target: 0x04, status: hypothesis, text: "- 1 値 switch のため、複数ビットが立つ BMDT（後述のとおり ARMO 94 件・CLOT 101 件）はたとえ `0x04` を含んでも `default` になる [確定(命令)]。"}
  - {target: 0x08, status: hypothesis, text: "- ARMO 996 件: `0x08→Body` 119、`0x20→Hands` 119、`0x01→Head` 0、`0x40→Feet` 0、`default→Body` 758。"}
  - {target: 0x08, status: hypothesis, text: "- CLOT 604 件: `0x08→Body` 32、`0x20→Hands` 30、`0x40→Feet` 217、`0x01→Head` 0、`default→Body` 325。"}
  - {target: 0x08, status: hypothesis, text: "- 誤対応 case に該当するレコードは ARMO+CLOT で **517 件**（0x08: 151、0x20: 149、0x40: 217）。このうち `0x08→Body` を LowerBody の誤りとみなすかは `EquipSlot::Body` の定義次第（未確認）。"}
  - {target: 0x8000, status: hypothesis, text: "### 4. 重点確認: 0x8000（Tail）と 0x04/0x08/0x10/0x20"}
  - {target: 0x8000, status: hypothesis, text: "- 正典表: slot 15 = `Tail` = `0x8000`（`0xb065c4`、ptr `0xa3cbb0`）。body local 4 → global slot 15 は `0xb06574[4]=15` と `FUN_0052be80` の特殊分岐（v926 `:68-71`, `:169`）[確定(命令)]。"}
  - {target: 0x8000, status: hypothesis, text: "- item_factory: `0x8000` はコメントに記述なし（`:18-20` は `0x1000=tail` と誤記）。switch にも case が無く `:26 default → Body`。**Tail は正しく対応していない** [確定(命令)]。"}
  - {target: 0x04, status: hypothesis, text: "- `0x04`（UpperBody）: 正典は slot 2 UpperBody。item_factory はコメント `:18` で amulet と誤記、switch case 無しで `default → Body`（偶々 Body だがビット定義は誤り）[確定(命令)]。"}
  - {target: 0x08, status: hypothesis, text: "- `0x08`（LowerBody）: 正典は slot 3 LowerBody。item_factory `:23` は `Body`（コメント `:18` は body/upper と誤記）。`Body` が胴（UpperBody）を意味するなら誤り [確定(命令)]（`Body` の意図は [未確認]）。"}
  - {target: 0x10, status: hypothesis, text: "- `0x10`（Hand）: 正典は slot 4 Hand。item_factory はコメント `:18` で lower と誤記、switch case 無しで `default → Body`（正しくは Hands）[確定(命令)]。"}
  - {target: 0x20, status: hypothesis, text: "- `0x20`（Foot）: 正典は slot 5 Foot。item_factory `:24` は `Hands`。**矛盾** [確定(命令)]。"}
  - {target: 0x04, status: hypothesis, text: "- 0x04: `SEMadnessMagicCuirass2` 0x0009255F \"Lesser Madness Cuirass\" BMDT hex `0400805a`（low16 0x0004）"}
  - {target: 0x08, status: hypothesis, text: "- 0x08: `SEMadnessMagicGreaves2` 0x00092573 \"Lesser Madness Greaves\" hex `0800805a`（low16 0x0008）"}
  - {target: 0x10, status: hypothesis, text: "- 0x10: `SEMadnessMagicGauntlets2` 0x00092563 \"Lesser Madness Gauntlets\" hex `1000805a`（low16 0x0010）"}
  - {target: 0x20, status: hypothesis, text: "- 0x20: `SEMadnessMagicBoots2` 0x00092553 \"Lesser Madness Boots\" hex `2000805a`（low16 0x0020）"}
  - {target: 0x8000, status: hypothesis, text: "- 0x8000 単独ビットの ARMO/CLOT は 0 件。ARMO で bit15 が立つのは 2 件のみ: `EnchDwarvenCuirassResistNormalWeapons` 0x0004967B BMDT hex `04808200`（low16 0x8004）と `EnchDwarvenShieldFrostShield` 0x00049673 hex `00a08000`（low16 0xa000）[確定(命令)]（データ異常の理由は未確認）。"}
  - {target: 0x2000, status: hypothesis, text: "ARMO low16: 0x2000=205, 0x0002=171, 0x0004=152, 0x0010=135, 0x0008=119,"}
  - {target: 0x0020, status: hypothesis, text: "0x0020=119, 0x0003=42, 0x003c=36, 0x003d=7, 0x000c=7,"}
  - {target: 0x0100, status: hypothesis, text: "0x0100=1, 0x8004=1, 0xa000=1   (合計 996)"}
  - {target: 0x0040, status: hypothesis, text: "CLOT low16: 0x0040=217, 0x0100=106, 0x000c=64, 0x0004=51, 0x0080=43,"}
  - {target: 0x0008, status: hypothesis, text: "0x0008=32, 0x0020=30, 0x003c=27, 0x0002=21, 0x0010=3,"}
  - {target: 0x007c, status: hypothesis, text: "0x007c=2, 0x002c=2, 0x0014=2, 0x001c=2, 0x0003=1, 0x00c0=1 (合計 604)"}
  - {target: 0x0100, status: hypothesis, text: "- 代表例: 0x0100 は CLOT の Amulet/Necklace（例 `JewelryAmulet5Gold` 0x00038031 \"Gold Amulet\" hex `00010000`）、0x0080 は `SE07BRingofLordshipMania30` 0x000895DA \"Ring of Lordship\" hex `80000000`（LeftRing）、0x0040 は `SE07RingRewardDCoW` 0x00091D28 \"Ring of the Oceanborn\" hex `40000000`（RightRing）、0x2000 は `SEMadnessMagicShield2` 0x00092581 \"Lesser Madness Shield\" hex `0020805a`（Shield）。0x0002 単独はヘルメット（例 `SEAmberMagicHelmet2` 0x00092515 \"Lesser Amber Helmet\" hex `0200005a`）[確定(命令)]。"}
  - {target: 00468ff0, status: hypothesis, text: "- `FUN_00468ff0`（`0x468ff0`）: ビット取得。`0x46900c-0x469019` で `WORD [TESBipedModelForm+4] & (1 << cl)`。`cl=[esp+4]` はスロット番号、`[esp+8]` 非 0 かつ slot==1 の特殊枝は `0x469002: test BYTE [eax+0x4],1`。`objdump_text.txt:150980-150996` [確定(命令)]。"}
  - {target: 00469020, status: hypothesis, text: "- `FUN_00469020`（`0x469020`）: ビット設定/解除。`1 << cl` を作り `or`/`and ~mask` を `WORD [edx+4]` に適用（`objdump_text.txt:150997-151019`）[確定(命令)]。"}
  - {target: 00469050, status: hypothesis, text: "- `FUN_00469050`（`0x469050`）: `WORD [ecx+0x4]` の bit6 / bit7 / bit8（`0x0040` / `0x0080` / `0x0100` = RightRing / LeftRing / Amulet）のいずれかが立つか判定（`objdump_text.txt:151020-151032`）[確定(命令)]。"}
  - {target: 004691b0, status: hypothesis, text: "- `FUN_004691b0`（`0x4691b0`）: 型 byte `[ecx+4]` が `0x14`（ARMO）なら `ecx+0x64`（`0x4691cc: lea eax,[ecx+0x64]`）、`0x16`（CLOT）なら `ecx+0x5c`（`0x4691c8: lea eax,[ecx+0x5c]`）を返す `TESBipedModelForm*` getter（`objdump_text.txt:151160-151173`）[確定(命令)]。"}
  - {target: 0x469b7e, status: hypothesis, text: "- `0x469b7e: lea ecx,[esi+0x64]`（ARMO BMDT）→ `0x469b81: call 0x468ff0`。slot 引数は `ebx=[esp+0x18]`（`0x469b47`）、`0x469b76: cmp ebx,0xffffffff` で無効値除外（`objdump_text.txt:152235-152240,152239`）。"}
  - {target: 0x469c1e, status: hypothesis, text: "- `0x469c1e: lea ecx,[esi+0x5c]`（CLOT BMDT）→ `0x469c21: call 0x468ff0`。同じく `ebx` が slot 番号（`:152310-152311`）。"}
  - {target: 0x45b8e5, status: hypothesis, text: "- `0x45b8e5: call 0x4691b0` の直後に `0x45b8f5`（`push 0x7` = slot 7 LeftRing）、`0x45b904`（`push 0x6` = RightRing）、`0x45b913`（`push 0x8` = Amulet）、`0x45b922`（`push 0xd` = 13 Shield）で `call 0x468ff0`。型チェックは `0x45b8da`/`0x45b8df` の `0x16`/`0x14`（`objdump_text.txt:131874-131892`）。"}
  - {target: 0x47aa4e, status: hypothesis, text: "- `0x47aa4e`（`push 0x7`）・`0x47aa5d`（`push 0x6`）・`0x47aaa5` の `ebx` ループ `0..0xf`（`0x47aaf3: cmp ebx,0x10`）・`0x47ab05` の `edi` ループ `0..0xf`（`0x47ab11: cmp edi,0x10`）がすべて `call 0x468ff0`（`objdump_text.txt:178051-178121`）。"}
  - {target: 0x524493, status: hypothesis, text: "- エラー文字列側は `0x524493: mov ecx,[esi*4+0xb06588]` と `0x5244c0: cmp esi,0x10` で 16 要素名表と結合（`:427864-427877`）。"}
  - {target: 0x64, status: hypothesis, text: "- 結論: ARMO（`+0x64`）と CLOT（`+0x5c`）の BMDT は **同じ 16 ビット・同じ名前表 0xb06588・同じ `1<<slot` テスト**を使う [確定(命令)]。app 側の `item_factory.cpp` だけが別対応表（誤り）を持っている。"}
  - {target: 0x0004, status: hypothesis, text: "1. **slot 2 = `UpperBody` = `0x0004`**: `0xb06588[2]` ptr `0xa3cbf4` = `UpperBody`。`0x468ff0` は `1<<2`。ESM `SEMadnessMagicCuirass2` 0x0009255F \"Lesser Madness Cuirass\" の BMDT hex `0400805a` は low16 `0x0004` で胴鎧に対応。`item_factory.cpp:18` の `0x04=amulet` が実データと矛盾することを確認。"}
  - {target: 0x0008, status: hypothesis, text: "2. **slot 3 = `LowerBody` = `0x0008`**: `0xb06588[3]` ptr `0xa3cbe8` = `LowerBody`。ESM `SEMadnessMagicGreaves2` 0x00092573 \"Lesser Madness Greaves\" の BMDT hex `0800805a` は low16 `0x0008` で脚鎧（Greaves）に対応。"}
  - {target: 0x0010, status: hypothesis, text: "3. **slot 4 = `Hand` = `0x0010`**: `0xb06588[4]` ptr `0xa3cbe0` = `Hand`。ESM `SEMadnessMagicGauntlets2` 0x00092563 \"Lesser Madness Gauntlets\" の BMDT hex `1000805a` は low16 `0x0010` で籠手（Gauntlets）に対応。"}
  - {target: 0x45b922, status: hypothesis, text: "4. 補助（装備側の一致）: `0x45b922` の `push 0xd`（slot 13）→ `0x468ff0` は `0x2000`。`0xb06588[13]` = `Shield`。ESM ARMO の low16 `0x2000` は 205 件（例 `SEMadnessMagicShield2` 0x00092581 hex `0020805a`）。装備処理と正典表の一致を確認。"}
  - {target: 0x20, status: hypothesis, text: "5. 補助（`0x20` の反証）: `0xb06588[5]` = `Foot`（`0xa3cbd8`）。ESM `SEMadnessMagicBoots2` 0x00092553 \"Lesser Madness Boots\" hex `2000805a` は low16 `0x0020` で靴。`item_factory.cpp:24` の `0x20→Hands` が実データと矛盾することを確認。"}
  - {target: 0xb06588, status: hypothesis, text: "- 正典側の 16 要素表 `0xb06588` は **ちょうど 16 エントリ（bit 0..15）** で 16 を超えず、表に無いスロット名も無い [確定(命令)]。**正典側の停止条件は該当なし**。"}
  - {target: 0x0400, status: hypothesis, text: "- ただし監査対象の `app/src/main/cpp/inventory/item_factory.cpp:19-20` のコメントに、正典表に存在しないスロット名 `knee`（0x0400）・`finger`（0x0800）が 2 件ある。これは正典表の拡張ではなく**対象コード側の誤記（監査結果）**として列挙済み。停止する代わりに監査を完了した。"}
  - {target: 0x0008, status: hypothesis, text: "- `EquipSlot::Body`（`item_base.h:58`）が胴（UpperBody）専用か総称か。`0x0008 LowerBody → Body` の当否はこの定義に依存（`EquipSlot` に Legs/指輪/アミュレット/盾/尻尾の値が無い）[部分確定]。"}
  - {target: 0x469b30, status: hypothesis, text: "- EXE 側関数 `0x469b30`（`0x469b81` 呼び出し元）・`0x469bd0`（`0x469c21` 呼び出し元）・`0x47aa00` 帯・`0x45b8xx` の高水準の役割名（スロット引数と BMDT アドレス `+0x64`/`+0x5c` は確認済み）。"}
  - {target: 0x0004967B, status: hypothesis, text: "- ARMO 2 件（`EnchDwarvenCuirassResistNormalWeapons` 0x0004967B low16 `0x8004`、`EnchDwarvenShieldFrostShield` 0x00049673 low16 `0xa000`）で Tail ビットが立つ理由（データ異常の可能性、未追跡）。"}
  - {target: 0xb06588, status: hypothesis, text: "1. 親レーン: `item_factory.cpp:16-28` を `0xb06588` の 16 スロット表（`1<<slot` のビットテスト）に置換し、`0x04=UpperBody / 0x08=LowerBody / 0x10=Hand / 0x20=Foot / 0x40=RightRing / 0x80=LeftRing / 0x100=Amulet / 0x2000=Shield` 等を `EquipSlot` へ正しく写像するチケットを起票する（`app/` は本レーンで未編集）。"}
  - {target: 0xffff, status: hypothesis, text: "2. `ArmorData::bipedModelID` が未代入である点（`esm_reader.h:954` / `esm_reader.cpp:1976-1994`）を修正し、ARMO/CLOT とも `bmdtFlags & 0xffff` からビットテストする方針を決める。"}
値表: claims.tsv#47403-47501, targets.tsv

# v929 — BMDT ビット対応の監査（Lane T）

計測日: 2026-12-16。Lane T（`app/`・`rust/` 編集なし、端末/adb 不使用、commit なし、`docs/` 書き込みなし）。
正典: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/d/re/objdump_text.txt`。
probe: `/tmp/opencode/v929_armo_bmdt.py`（出力 `/tmp/opencode/v929_armo_bmdt_out.txt`）、`/tmp/opencode/v929_summary.py`、EXE テーブル読み出しは `python3` インライン（read-only）。

## 質問

1. `item_factory.cpp` の BMDT ビットとスロット名の対応を全数抜き出す（全ビット・全スロット、行番号付き）。
2. 16 要素表（`0xb06588` の `Head`..`Tail`）と突き合わせ、食い違いをスロット番号・ビット・行番号で列挙する。
3. `0x8000`（Tail）と `0x04` / `0x08` / `0x10` / `0x20` が正しく対応しているかを重点確認する。
4. 装備側（ARMO の BMDT）でも同じ表が使われているかを確認する（ESM の ARMO BMDT 実データ、app の読み手、exe の BMDT 参照関数 VA）。

## 事実

### 1. `item_factory.cpp` の全数抜き出し

対象実ファイル: `app/src/main/cpp/inventory/item_factory.cpp`（206 行）。

- `:15`: コメント `// Map ESM armor type (0=light,1=heavy,2=cloth) to EquipSlot based on BMDT biped flags`（引数は armor type ではなく `bipedModelID`）
- `:16`: `static EquipSlot armorBipedToSlot(uint32_t bipedModelID)`
- `:17-20`: コメント（`// Biped object flags in Oblivion (partial mapping):` の 3 行）
- `:21-27`: `switch (bipedModelID)`（`case` は **4 件**、`default` 1 件）
- `:44`: 呼び出し `item.equipSlot = armorBipedToSlot(a.bipedModelID);`

コメント `:18-20` の全ビット列挙（原文）:

```text
:18  // 0x01=head, 0x02=hair, 0x04=amulet, 0x08=body/upper, 0x10=lower,
:19  // 0x20=hand, 0x40=foot, 0x80=shield, 0x200=ring, 0x400=knee,
:20  // 0x800=finger, 0x1000=tail, 0x2000=weapon
```

switch `:22-26` の全分岐（原文）:

```text
:22  case 0x01: return EquipSlot::Head;
:23  case 0x08: return EquipSlot::Body;
:24  case 0x20: return EquipSlot::Hands;
:25  case 0x40: return EquipSlot::Feet;
:26  default:   return EquipSlot::Body;  // default to body slot
```

コメントに列挙はあるが switch は `:21` の `switch (bipedModelID)` で **1 値と一致する `case` だけ**を判定している（ビットテスト `bipedModelID & (1<<slot)` ではない）[確定(命令)]。`bipedModelID` に代入する箇所は `app/src/main/cpp` 全体の grep で見つからず、宣言 `app/src/main/cpp/assets/esm_reader.h:954` と `item_factory.cpp:16,:21,:44` のみ。`decodeArmor`（`app/src/main/cpp/assets/esm_reader.cpp:1976-1994`）は `:1991 armor.bmdtFlags = bmdtVal;` を設定するが `bipedModelID` は設定しない [確定(命令)]。したがって実行時は常に `armorBipedToSlot(0)` → `:26 default` → `EquipSlot::Body` になる [確定(命令)]。

参照: `EquipSlot` 定義は `app/src/main/cpp/inventory/item_base.h:55-64`（`None=0, Head=1, Body=2, Hands=3, Feet=4, Weapon=5, Offhand=6, Accessory=7` の 8 値。リング/アミュレット/盾/尻尾専用の値は無い）[確定(命令)]。

### 2. 正典 16 要素表 `0xb06588` の再確認

v926（`tmp/re/v926_biped_slots.md:26-50`）の実測を EXE から再読み出しして一致を確認。`0xb06588` の 16 本の 4B ポインタを読んだ結果 [確定(命令)]:

```text
idx  table VA   ptr       string       bit
0    0xb06588   0xa3cc08  Head         0x0001
1    0xb0658c   0xa3cc00  Hair         0x0002
2    0xb06590   0xa3cbf4  UpperBody    0x0004
3    0xb06594   0xa3cbe8  LowerBody    0x0008
4    0xb06598   0xa3cbe0  Hand         0x0010
5    0xb0659c   0xa3cbd8  Foot         0x0020
6    0xb065a0   0xa3cbcc  RightRing    0x0040
7    0xb065a4   0xa3cbc0  LeftRing     0x0080
8    0xb065a8   0xa3cbb8  Amulet       0x0100
9    0xb065ac   0xa348dc  Weapon       0x0200
10   0xb065b0   0xa3cc24  BackWeapon   0x0400
11   0xb065b4   0xa3cc18  SideWeapon   0x0800
12   0xb065b8   0xa3cc10  Quiver       0x1000
13   0xb065bc   0xa33bfc  Shield       0x2000
14   0xb065c0   0xa3cab8  Torch        0x4000
15   0xb065c4   0xa3cbb0  Tail         0x8000
```

- `0xb06574`（body local→global）: `[2, 3, 4, 5, 15]`、`0xb065c8`: `[0, 0, -1, -1, -1, -1, 1, 2, -1, 3, 4, 5, 6, 7, 8, -1]` を再読込で確認（v926 `:56-71` と一致）[確定(命令)]。
- EXE のビット判定 `FUN_00468ff0`（`0x468ff0`、`objdump_text.txt:150980-150996`）: `0x46900c: movzx eax,WORD PTR [eax+0x4]` / `0x469010: mov edx,1` / `0x469015: shl edx,cl` / `0x469017: test edx,eax` / `0x469019: setne al`。`cl=[esp+4]` が **スロット番号 = ビット位置** [確定(命令)]。
- 名前表とビット位置の結合は `0x524280` 側: `0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`（`objdump_text.txt:427864`）、ループ終端 `0x5244bd: add esi,1` / `0x5244c0: cmp esi,0x10`（`:427877`）[確定(命令)]。

### 3. 食い違い一覧（表 vs `item_factory.cpp`）

#### 3.1 コメント `:18-20` の 16 ビット突き合わせ

| ビット | 正典 0xb06588 名 | item_factory.cpp:18-20 の記述 | 判定 |
|---|---|---|---|
| 0x0001 | Head | `:18 0x01=head` | 一致 |
| 0x0002 | Hair | `:18 0x02=hair` | 一致（ただし switch に case 無し） |
| 0x0004 | UpperBody | `:18 0x04=amulet` | 不一致（Amulet は 0x0100） |
| 0x0008 | LowerBody | `:18 0x08=body/upper` | 不一致（UpperBody は 0x0004） |
| 0x0010 | Hand | `:18 0x10=lower` | 不一致（LowerBody は 0x0008） |
| 0x0020 | Foot | `:19 0x20=hand` | 不一致（Hand は 0x0010） |
| 0x0040 | RightRing | `:19 0x40=foot` | 不一致（Foot は 0x0020） |
| 0x0080 | LeftRing | `:19 0x80=shield` | 不一致（Shield は 0x2000） |
| 0x0100 | Amulet | 記述なし | 欠落 |
| 0x0200 | Weapon | `:19 0x200=ring` | 不一致（ring は 0x0040/0x0080） |
| 0x0400 | BackWeapon | `:19 0x400=knee` | 不一致・表に無い名 `knee` |
| 0x0800 | SideWeapon | `:20 0x800=finger` | 不一致・表に無い名 `finger` |
| 0x1000 | Quiver | `:20 0x1000=tail` | 不一致（Tail は 0x8000） |
| 0x2000 | Shield | `:20 0x2000=weapon` | 不一致（Weapon は 0x0200） |
| 0x4000 | Torch | 記述なし | 欠落 |
| 0x8000 | Tail | 記述なし | 欠落 |

コメントの合計: 記述 13 ビットのうち一致 **2**（0x0001, 0x0002）、不一致 **11**、欠落 **3**（0x0100, 0x4000, 0x8000）。表に無い名称 `knee`（0x0400）・`finger`（0x0800）が 2 件 [確定(命令)]。

#### 3.2 switch `:22-26` の食い違い

| 行 | 条件 | 返す EquipSlot | 正典のスロット | 判定 |
|---|---|---|---|---|
| :22 | 0x0001 | Head | slot 0 Head | 一致 |
| :23 | 0x0008 | Body | slot 3 LowerBody | 不一致（Body は slot 2 UpperBody 0x0004） |
| :24 | 0x0020 | Hands | slot 5 Foot | 不一致（Hands は slot 4 Hand 0x0010） |
| :25 | 0x0040 | Feet | slot 6 RightRing | 不一致（Feet は slot 5 Foot 0x0020） |
| :26 | default | Body | case 以外の全値（未処理 12 ビット） | 不一致（slot 2 UpperBody 0x0004 だけは偶然 Body、他は誤帰属） |

- switch の case は `0x01` の 1 件だけがビット名と一致し、残り 3 case が誤対応。`0x04`（UpperBody）/`0x10`（Hand）/`0x80`（LeftRing）/`0x100`（Amulet）/`0x2000`（Shield）/`0x4000`（Torch）/`0x8000`（Tail）を含む値はすべて `:26 default` に落ちる [確定(命令)]。
- 1 値 switch のため、複数ビットが立つ BMDT（後述のとおり ARMO 94 件・CLOT 101 件）はたとえ `0x04` を含んでも `default` になる [確定(命令)]。

#### 3.3 実行時の実害（フィールド未代入）

- `ArmorData::bipedModelID` は `app/src/main/cpp/assets/esm_reader.h:954` で宣言されるだけで、`decodeArmor`（`esm_reader.cpp:1976-1994`）を含む `app/src/main/cpp` 内に代入箇所が無い（grep で hit は宣言 1 件と `item_factory.cpp:16,21,44` のみ）[確定(命令)]。
- 結果として `loadArmorsFromESM`（`item_factory.cpp:30-64`）の全 996 件で `armorBipedToSlot(0)` が呼ばれ、`:26 default` により **全 ARMO が `EquipSlot::Body`** になる [確定(命令)]。
- 仮に `bipedModelID` に BMDT 低 16 ビットが入っていた場合の switch 結果（ESM probe 集計）[確定(命令)]:
  - ARMO 996 件: `0x08→Body` 119、`0x20→Hands` 119、`0x01→Head` 0、`0x40→Feet` 0、`default→Body` 758。
  - CLOT 604 件: `0x08→Body` 32、`0x20→Hands` 30、`0x40→Feet` 217、`0x01→Head` 0、`default→Body` 325。
  - 誤対応 case に該当するレコードは ARMO+CLOT で **517 件**（0x08: 151、0x20: 149、0x40: 217）。このうち `0x08→Body` を LowerBody の誤りとみなすかは `EquipSlot::Body` の定義次第（未確認）。

### 4. 重点確認: 0x8000（Tail）と 0x04/0x08/0x10/0x20

- 正典表: slot 15 = `Tail` = `0x8000`（`0xb065c4`、ptr `0xa3cbb0`）。body local 4 → global slot 15 は `0xb06574[4]=15` と `FUN_0052be80` の特殊分岐（v926 `:68-71`, `:169`）[確定(命令)]。
- item_factory: `0x8000` はコメントに記述なし（`:18-20` は `0x1000=tail` と誤記）。switch にも case が無く `:26 default → Body`。**Tail は正しく対応していない** [確定(命令)]。
- `0x04`（UpperBody）: 正典は slot 2 UpperBody。item_factory はコメント `:18` で amulet と誤記、switch case 無しで `default → Body`（偶々 Body だがビット定義は誤り）[確定(命令)]。
- `0x08`（LowerBody）: 正典は slot 3 LowerBody。item_factory `:23` は `Body`（コメント `:18` は body/upper と誤記）。`Body` が胴（UpperBody）を意味するなら誤り [確定(命令)]（`Body` の意図は [未確認]）。
- `0x10`（Hand）: 正典は slot 4 Hand。item_factory はコメント `:18` で lower と誤記、switch case 無しで `default → Body`（正しくは Hands）[確定(命令)]。
- `0x20`（Foot）: 正典は slot 5 Foot。item_factory `:24` は `Hands`。**矛盾** [確定(命令)]。
- ESM 実データの裏付け（`/tmp/opencode/v929_armo_bmdt_out.txt`）[確定(命令)]:
  - 0x04: `SEMadnessMagicCuirass2` 0x0009255F "Lesser Madness Cuirass" BMDT hex `0400805a`（low16 0x0004）
  - 0x08: `SEMadnessMagicGreaves2` 0x00092573 "Lesser Madness Greaves" hex `0800805a`（low16 0x0008）
  - 0x10: `SEMadnessMagicGauntlets2` 0x00092563 "Lesser Madness Gauntlets" hex `1000805a`（low16 0x0010）
  - 0x20: `SEMadnessMagicBoots2` 0x00092553 "Lesser Madness Boots" hex `2000805a`（low16 0x0020）
  - 0x8000 単独ビットの ARMO/CLOT は 0 件。ARMO で bit15 が立つのは 2 件のみ: `EnchDwarvenCuirassResistNormalWeapons` 0x0004967B BMDT hex `04808200`（low16 0x8004）と `EnchDwarvenShieldFrostShield` 0x00049673 hex `00a08000`（low16 0xa000）[確定(命令)]（データ異常の理由は未確認）。

### 5. 装備側（ARMO の BMDT）の確認

#### 5.1 ESM 実データ（ARMO 996 件・CLOT 604 件）[確定(命令)]

- BMDT は ARMO 996/996、CLOT 604/604 が保持し、サイズは全件 **4 B**（`{4: 996}` / `{4: 604}`）。低 16 ビットが 0 のレコードは 0 件。複数ビット集合は ARMO 94 件、CLOT 101 件。
- 低 16 ビットの分布:

```text
ARMO low16: 0x2000=205, 0x0002=171, 0x0004=152, 0x0010=135, 0x0008=119,
            0x0020=119, 0x0003=42, 0x003c=36, 0x003d=7, 0x000c=7,
            0x0100=1, 0x8004=1, 0xa000=1   (合計 996)
CLOT low16: 0x0040=217, 0x0100=106, 0x000c=64, 0x0004=51, 0x0080=43,
            0x0008=32, 0x0020=30, 0x003c=27, 0x0002=21, 0x0010=3,
            0x007c=2, 0x002c=2, 0x0014=2, 0x001c=2, 0x0003=1, 0x00c0=1 (合計 604)
```

- ビット別件数（low16）: ARMO は bit0=49, bit1=213, bit2=203, bit3=169, bit4=178, bit5=162, bit6=0, bit7=0, bit8=1, bit13=206, bit15=2、その他 0。CLOT は bit0=1, bit1=22, bit2=150, bit3=129, bit4=36, bit5=61, bit6=220, bit7=44, bit8=106、bit9..15=0。
- 代表例: 0x0100 は CLOT の Amulet/Necklace（例 `JewelryAmulet5Gold` 0x00038031 "Gold Amulet" hex `00010000`）、0x0080 は `SE07BRingofLordshipMania30` 0x000895DA "Ring of Lordship" hex `80000000`（LeftRing）、0x0040 は `SE07RingRewardDCoW` 0x00091D28 "Ring of the Oceanborn" hex `40000000`（RightRing）、0x2000 は `SEMadnessMagicShield2` 0x00092581 "Lesser Madness Shield" hex `0020805a`（Shield）。0x0002 単独はヘルメット（例 `SEAmberMagicHelmet2` 0x00092515 "Lesser Amber Helmet" hex `0200005a`）[確定(命令)]。
- 既存パーサは ARMO/CLOT とも BMDT の先頭 3 B のみ読み、`bmdtFlags` に格納する（`esm_reader.cpp:1987-1993`、`:2433-2438`、CLOT 側は `esm_reader.h:1261-1268` の注記どおり byte3 を捨てる）。ビット判定を行う reader は app 側に存在せず、`bmdtFlags` を読むのはテスト `tests/esm_layout_tests.cpp:494,512` のみ [確定(命令)]。`container.cpp:196-204` と `item_catalog.cpp:89-93` は `ArmorData` の名前/重量/価値だけを使い BMDT を参照しない [確定(命令)]。

#### 5.2 EXE 側の BMDT 参照関数（VA）

- `FUN_00468ff0`（`0x468ff0`）: ビット取得。`0x46900c-0x469019` で `WORD [TESBipedModelForm+4] & (1 << cl)`。`cl=[esp+4]` はスロット番号、`[esp+8]` 非 0 かつ slot==1 の特殊枝は `0x469002: test BYTE [eax+0x4],1`。`objdump_text.txt:150980-150996` [確定(命令)]。
- `FUN_00469020`（`0x469020`）: ビット設定/解除。`1 << cl` を作り `or`/`and ~mask` を `WORD [edx+4]` に適用（`objdump_text.txt:150997-151019`）[確定(命令)]。
- `FUN_00469050`（`0x469050`）: `WORD [ecx+0x4]` の bit6 / bit7 / bit8（`0x0040` / `0x0080` / `0x0100` = RightRing / LeftRing / Amulet）のいずれかが立つか判定（`objdump_text.txt:151020-151032`）[確定(命令)]。
- `FUN_004691b0`（`0x4691b0`）: 型 byte `[ecx+4]` が `0x14`（ARMO）なら `ecx+0x64`（`0x4691cc: lea eax,[ecx+0x64]`）、`0x16`（CLOT）なら `ecx+0x5c`（`0x4691c8: lea eax,[ecx+0x5c]`）を返す `TESBipedModelForm*` getter（`objdump_text.txt:151160-151173`）[確定(命令)]。
- 装備処理の呼び出し例（同じ bit 位置 = スロット番号表を使用）[確定(命令)]:
  - `0x469b7e: lea ecx,[esi+0x64]`（ARMO BMDT）→ `0x469b81: call 0x468ff0`。slot 引数は `ebx=[esp+0x18]`（`0x469b47`）、`0x469b76: cmp ebx,0xffffffff` で無効値除外（`objdump_text.txt:152235-152240,152239`）。
  - `0x469c1e: lea ecx,[esi+0x5c]`（CLOT BMDT）→ `0x469c21: call 0x468ff0`。同じく `ebx` が slot 番号（`:152310-152311`）。
  - `0x45b8e5: call 0x4691b0` の直後に `0x45b8f5`（`push 0x7` = slot 7 LeftRing）、`0x45b904`（`push 0x6` = RightRing）、`0x45b913`（`push 0x8` = Amulet）、`0x45b922`（`push 0xd` = 13 Shield）で `call 0x468ff0`。型チェックは `0x45b8da`/`0x45b8df` の `0x16`/`0x14`（`objdump_text.txt:131874-131892`）。
  - `0x47aa4e`（`push 0x7`）・`0x47aa5d`（`push 0x6`）・`0x47aaa5` の `ebx` ループ `0..0xf`（`0x47aaf3: cmp ebx,0x10`）・`0x47ab05` の `edi` ループ `0..0xf`（`0x47ab11: cmp edi,0x10`）がすべて `call 0x468ff0`（`objdump_text.txt:178051-178121`）。
  - エラー文字列側は `0x524493: mov ecx,[esi*4+0xb06588]` と `0x5244c0: cmp esi,0x10` で 16 要素名表と結合（`:427864-427877`）。
- 結論: ARMO（`+0x64`）と CLOT（`+0x5c`）の BMDT は **同じ 16 ビット・同じ名前表 0xb06588・同じ `1<<slot` テスト**を使う [確定(命令)]。app 側の `item_factory.cpp` だけが別対応表（誤り）を持っている。

## 陰性対照

監査が全件空振りでないことを示す、正典表・EXE ビットテスト・ESM 実データが相互一致するスロット 3 件（+ 補助 2 件）[確定(命令)]:

1. **slot 2 = `UpperBody` = `0x0004`**: `0xb06588[2]` ptr `0xa3cbf4` = `UpperBody`。`0x468ff0` は `1<<2`。ESM `SEMadnessMagicCuirass2` 0x0009255F "Lesser Madness Cuirass" の BMDT hex `0400805a` は low16 `0x0004` で胴鎧に対応。`item_factory.cpp:18` の `0x04=amulet` が実データと矛盾することを確認。
2. **slot 3 = `LowerBody` = `0x0008`**: `0xb06588[3]` ptr `0xa3cbe8` = `LowerBody`。ESM `SEMadnessMagicGreaves2` 0x00092573 "Lesser Madness Greaves" の BMDT hex `0800805a` は low16 `0x0008` で脚鎧（Greaves）に対応。
3. **slot 4 = `Hand` = `0x0010`**: `0xb06588[4]` ptr `0xa3cbe0` = `Hand`。ESM `SEMadnessMagicGauntlets2` 0x00092563 "Lesser Madness Gauntlets" の BMDT hex `1000805a` は low16 `0x0010` で籠手（Gauntlets）に対応。
4. 補助（装備側の一致）: `0x45b922` の `push 0xd`（slot 13）→ `0x468ff0` は `0x2000`。`0xb06588[13]` = `Shield`。ESM ARMO の low16 `0x2000` は 205 件（例 `SEMadnessMagicShield2` 0x00092581 hex `0020805a`）。装備処理と正典表の一致を確認。
5. 補助（`0x20` の反証）: `0xb06588[5]` = `Foot`（`0xa3cbd8`）。ESM `SEMadnessMagicBoots2` 0x00092553 "Lesser Madness Boots" hex `2000805a` は low16 `0x0020` で靴。`item_factory.cpp:24` の `0x20→Hands` が実データと矛盾することを確認。

## 停止条件判定

- 正典側の 16 要素表 `0xb06588` は **ちょうど 16 エントリ（bit 0..15）** で 16 を超えず、表に無いスロット名も無い [確定(命令)]。**正典側の停止条件は該当なし**。
- ただし監査対象の `app/src/main/cpp/inventory/item_factory.cpp:19-20` のコメントに、正典表に存在しないスロット名 `knee`（0x0400）・`finger`（0x0800）が 2 件ある。これは正典表の拡張ではなく**対象コード側の誤記（監査結果）**として列挙済み。停止する代わりに監査を完了した。

## 未確認

- `EquipSlot::Body`（`item_base.h:58`）が胴（UpperBody）専用か総称か。`0x0008 LowerBody → Body` の当否はこの定義に依存（`EquipSlot` に Legs/指輪/アミュレット/盾/尻尾の値が無い）[部分確定]。
- EXE 側関数 `0x469b30`（`0x469b81` 呼び出し元）・`0x469bd0`（`0x469c21` 呼び出し元）・`0x47aa00` 帯・`0x45b8xx` の高水準の役割名（スロット引数と BMDT アドレス `+0x64`/`+0x5c` は確認済み）。
- ARMO 2 件（`EnchDwarvenCuirassResistNormalWeapons` 0x0004967B low16 `0x8004`、`EnchDwarvenShieldFrostShield` 0x00049673 low16 `0xa000`）で Tail ビットが立つ理由（データ異常の可能性、未追跡）。
- `item_factory.cpp` の `EquipSlot` が実際にゲームプレイの装備判定で消費されるか、および本監査で `app/` 未編集のため修正差分は未作成。

## 次

1. 親レーン: `item_factory.cpp:16-28` を `0xb06588` の 16 スロット表（`1<<slot` のビットテスト）に置換し、`0x04=UpperBody / 0x08=LowerBody / 0x10=Hand / 0x20=Foot / 0x40=RightRing / 0x80=LeftRing / 0x100=Amulet / 0x2000=Shield` 等を `EquipSlot` へ正しく写像するチケットを起票する（`app/` は本レーンで未編集）。
2. `ArmorData::bipedModelID` が未代入である点（`esm_reader.h:954` / `esm_reader.cpp:1976-1994`）を修正し、ARMO/CLOT とも `bmdtFlags & 0xffff` からビットテストする方針を決める。
3. `item_factory.cpp:18-20` コメントの誤記 11 件・欠落 3 件・非正典名 `knee`/`finger` 2 件を除去する（上記 1 の修正に含める）。
