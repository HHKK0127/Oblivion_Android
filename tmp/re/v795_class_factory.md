id: v795
title: v795 — メニュー class ファクトリ `0x587D20` の全 51 件と `0x587B20` の探索範囲
claim: 規約: 断定 [確定(アドレス)] / 意味未確定 [部分確定] / 推定 [推測]。
status: confirmed
kind: 確定
targets: 0x587B20, 0x587D20, 0xb13970, 0x588794, 0x3E9, 0x42bb90, 0x5878B0, 0x5887B8, 0x582160, 0x401F00, 0xb3a708, 0x5877D0
evidence: 確定, 部分確定, 推測
created: 2026-12-09
split: none
claims:
  - {target: 0x587D20, status: hypothesis, text: "# v795 — メニュー class ファクトリ `0x587D20` の全 51 件と `0x587B20` の探索範囲"}
  - {target: 0x587D20, status: hypothesis, text: "- 目的: `0x587D20`（メニュー class ファクトリ）の jump table `0x5887B8` の全 51 件を class id → 生成関数（target）/ size / ctor / Menu クラス（RTTI）で列挙し、v792 の未確定「`0x587B20`(find by class id) の探索範囲」を断定する。"}
  - {target: 0x400000, status: hypothesis, text: "- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt`（VA、ImageBase 0x400000）＋ exe `/home/hirokikogarumai/zword/samples/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）の jump table / .rdata vtable / RTTI 直読。参照: `tmp/re/b07_vtable_index.md`、`tmp/re/v792_menu_cmd_clicked.md`。"}
  - {target: 0x587D20, status: hypothesis, text: "- `0x587D20` 本体先頭（objdump 生バイト）:"}
  - {target: 0x14, status: hypothesis, text: "587d40: 8b 44 24 14           mov    eax,DWORD PTR [esp+0x14]   ; eax = class id"}
  - {target: 0xfffffc17, status: hypothesis, text: "587d44: 05 17 fc ff ff        add    eax,0xfffffc17            ; eax -= 0x3E9 (=1001)"}
  - {target: 0x32, status: hypothesis, text: "587d49: 83 f8 32              cmp    eax,0x32                  ; 0x32 = 50"}
  - {target: 0x588794, status: hypothesis, text: "587d4c: 0f 87 42 0a 00 00     ja     0x588794                  ; >0x32 → default"}
  - {target: 0x5887b8, status: hypothesis, text: "587d52: ff 24 85 b8 87 58 00  jmp    DWORD PTR [eax*4+0x5887b8] ; index = id-0x3E9"}
  - {target: 0x64, status: hypothesis, text: "587d59: 6a 64                 push   0x64                      ; ★ index0"}
  - {target: 0x587D20, status: hypothesis, text: "`[確定(0x587D20)]` index 範囲は 0..0x32 = 51 件、class id は `0x3E9`..`0x41B` = 1001..1051。"}
  - {target: 0x401000, status: hypothesis, text: "- jump table は exe から直読（VA→file offset 変換）: section `.text` VA `0x401000` / raw ptr `0x400` → VA `0x5887B8` は file offset **`0x187BB8`**。先頭 4 バイトは `59 7d 58 00` = `0x00587D59`（上の index0 と一致）。"}
  - {target: 0x401F00, status: hypothesis, text: "- 各非 default target の形は `push <size>; call 0x401F00(alloc); …; mov ecx,eax; call <ctor>`。例（index0 / class 1001）:"}
  - {target: 0x64, status: hypothesis, text: "587d59: 6a 64                 push   0x64"}
  - {target: 0x401f00, status: hypothesis, text: "587d5b: e8 a0 a1 e7 ff        call   0x401f00"}
  - {target: 0x5bc450, status: hypothesis, text: "587d79: e8 d2 46 03 00        call   0x5bc450            ; ctor"}
  - {target: 0x588794, status: hypothesis, text: "- default target `0x588794`:"}
  - {target: 0xa6a0d8, status: hypothesis, text: "588794: 68 d8 a0 a6 00        push   0xa6a0d8"}
  - {target: 0x4a7a60, status: hypothesis, text: "588799: e8 c2 f2 f1 ff        call   0x4a7a60"}
  - {target: 0x4, status: hypothesis, text: "58879e: 83 c4 04              add    esp,0x4"}
  - {target: 0x4, status: hypothesis, text: "...                                                 ret    0x4"}
  - {target: 0x587D59, status: hypothesis, text: "| 1001 | 0x587D59 | 0x64 | 0x5BC450 | MessageMenu | 0xA6CE5C |"}
  - {target: 0x587E01, status: hypothesis, text: "| 1002 | 0x587E01 | 0x58 | 0x5A9B00 | InventoryMenu | 0xA6C18C |"}
  - {target: 0x587E38, status: hypothesis, text: "| 1003 | 0x587E38 | 0xB4 | 0x5D9AD0 | StatsMenu | 0xA6D9DC |"}
  - {target: 0x587E72, status: hypothesis, text: "| 1004 | 0x587E72 | 0x94 | 0x5A6780 | HUDMainMenu | 0xA6BEE4 |"}
  - {target: 0x587EAC, status: hypothesis, text: "| 1005 | 0x587EAC | 0x5C | 0x5A4660 | HUDInfoMenu | 0xA6BDF4 |"}
  - {target: 0x588307, status: hypothesis, text: "| 1006 | 0x588307 | 0x28 | 0x5A7FE0 | HUDReticle | 0xA6C004 |"}
  - {target: 0x587EE3, status: hypothesis, text: "| 1007 | 0x587EE3 | 0x74 | 0x5AD0D0 | LoadingMenu | 0xA6C40C |"}
  - {target: 0x587F1A, status: hypothesis, text: "| 1008 | 0x587F1A | 0x68 | 0x597A90 | ContainerMenu | 0xA6B574 |"}
  - {target: 0x587F51, status: hypothesis, text: "| 1009 | 0x587F51 | 0x98 | 0x59E4E0 | DialogMenu | 0xA6B88C |"}
  - {target: 0x587F8B, status: hypothesis, text: "| 1010 | 0x587F8B | 0x44 | 0x5A8DF0 | HUDSubtitleMenu | 0xA6C0DC |"}
  - {target: 0x587FC2, status: hypothesis, text: "| 1011 | 0x587FC2 | 0x38 | 0x5A3BE0 | GenericMenu | 0xA6BD9C |"}
  - {target: 0x587FF9, status: hypothesis, text: "| 1012 | 0x587FF9 | 0x50 | 0x5D6870 | SleepWaitMenu | 0xA6D7C4 |"}
  - {target: 0x588030, status: hypothesis, text: "| 1013 | 0x588030 | 0x3C | 0x5BD960 | PauseMenu | 0xA6D03C |"}
  - {target: 0x588067, status: hypothesis, text: "| 1014 | 0x588067 | 0x180 | 0x5AF310 | LockPickMenu | 0xA6C73C |"}
  - {target: 0x5880A1, status: hypothesis, text: "| 1015 | 0x5880A1 | 0x40 | 0x5BD580 | OptionsMenu | 0xA6CFAC |"}
  - {target: 0x5880D8, status: hypothesis, text: "| 1016 | 0x5880D8 | 0x58 | 0x5C04F0 | QuantityMenu | 0xA6D15C |"}
  - {target: 0x58810F, status: hypothesis, text: "| 1017 | 0x58810F | 0x54 | 0x595150 | AudioMenu | 0xA6B29C |"}
  - {target: 0x58817D, status: hypothesis, text: "| 1018 | 0x58817D | 0x118 | 0x587BC0 | VideoMenu | 0xA6A09C |"}
  - {target: 0x588146, status: hypothesis, text: "| 1019 | 0x588146 | 0x48 | 0x5DD960 | VideoDisplayMenu | 0xA6DCCC |"}
  - {target: 0x5881B7, status: hypothesis, text: "| 1020 | 0x5881B7 | 0x4C | 0x5A3310 | GameplayMenu | 0xA6BD0C |"}
  - {target: 0x5881EE, status: hypothesis, text: "| 1021 | 0x5881EE | 0xE8 | 0x5874A0 | ControlsMenu | 0xA69FF4 |"}
  - {target: 0x587DCA, status: hypothesis, text: "| 1022 | 0x587DCA | 0x5C | 0x5B1F20 | MagicMenu | 0xA6C974 |"}
  - {target: 0x587D90, status: hypothesis, text: "| 1023 | 0x587D90 | 0x100 | 0x5B7360 | MapMenu | 0xA6CC9C |"}
  - {target: 0x58825F, status: hypothesis, text: "| 1024 | 0x58825F | 0x60 | 0x5B3D30 | MagicPopupMenu | 0xA6CA54 |"}
  - {target: 0x588228, status: hypothesis, text: "| 1025 | 0x588228 | 0x68 | 0x5BCE40 | NegotiateMenu | 0xA6CF0C |"}
  - {target: 0x588296, status: hypothesis, text: "| 1026 | 0x588296 | 0x3C | 0x595BE0 | BookMenu | 0xA6B334 |"}
  - {target: 0x58833E, status: hypothesis, text: "| 1027 | 0x58833E | 0x34 | 0x5AC550 | LevelUpMenu | 0xA6C264 |"}
  - {target: 0x588375, status: hypothesis, text: "| 1028 | 0x588375 | 0x64 | 0x5DD200 | TrainingMenu | 0xA6DC74 |"}
  - {target: 0x588794, status: hypothesis, text: "| **1029** | **0x588794 (default)** | – | – | – | – |"}
  - {target: 0x5883AC, status: hypothesis, text: "| 1030 | 0x5883AC | 0x8C | 0x596EF0 | ClassMenu | 0xA6B49C |"}
  - {target: 0x588794, status: hypothesis, text: "| **1031** | **0x588794 (default)** | – | – | – | – |"}
  - {target: 0x5883E6, status: hypothesis, text: "| 1032 | 0x5883E6 | 0x50 | 0x5D5610 | SkillsMenu | 0xA6D71C |"}
  - {target: 0x588794, status: hypothesis, text: "| **1033** | **0x588794 (default)** | – | – | – | – |"}
  - {target: 0x58841D, status: hypothesis, text: "| 1034 | 0x58841D | 0xFC | 0x5BDFF0 | PersuasionMenu | 0xA6D0CC |"}
  - {target: 0x588491, status: hypothesis, text: "| 1035 | 0x588491 | 0x78 | 0x5D1000 | RepairMenu | 0xA6D5B4 |"}
  - {target: 0x588457, status: hypothesis, text: "| 1036 | 0x588457 | 0x9B0 | 0x5C4E40 | RaceSexMenu | 0xA6D38C |"}
  - {target: 0x5884FF, status: hypothesis, text: "| 1037 | 0x5884FF | 0x68 | 0x5D8900 | SpellPurchaseMenu | 0xA6D8CC |"}
  - {target: 0x58856D, status: hypothesis, text: "| 1038 | 0x58856D | 0x68 | 0x5AE450 | LoadgameMenu | 0xA6C6BC |"}
  - {target: 0x588536, status: hypothesis, text: "| 1039 | 0x588536 | 0x60 | 0x5D3290 | SaveMenu | 0xA6D624 |"}
  - {target: 0x58864F, status: hypothesis, text: "| 1040 | 0x58864F | 0xC0 | 0x593050 | AlchemyMenu | 0xA6B1B4 |"}
  - {target: 0x5885DE, status: hypothesis, text: "| 1041 | 0x5885DE | 0x78 | 0x5D73C0 | SpellMakingMenu | 0xA6D864 |"}
  - {target: 0x588615, status: hypothesis, text: "| 1042 | 0x588615 | 0xA0 | 0x5A1390 | EnchantmentMenu | 0xA6BA0C |"}
  - {target: 0x5885A4, status: hypothesis, text: "| 1043 | 0x5885A4 | 0x9C | 0x59F9B0 | EffectSettingMenu | 0xA6B92C |"}
  - {target: 0x588689, status: hypothesis, text: "| 1044 | 0x588689 | 0x50 | 0x5B5F20 | MainMenu | 0xA6CB1C |"}
  - {target: 0x5886C0, status: hypothesis, text: "| 1045 | 0x5886C0 | 0x34 | 0x596420 | BreathMenu | 0xA6B404 |"}
  - {target: 0x5886F7, status: hypothesis, text: "| 1046 | 0x5886F7 | 0x50 | 0x5C0B50 | QuickKeysMenu | 0xA6D1F4 |"}
  - {target: 0x58872E, status: hypothesis, text: "| 1047 | 0x58872E | 0x5C | 0x59C960 | CreditsMenu | 0xA6B784 |"}
  - {target: 0x5882CD, status: hypothesis, text: "| 1048 | 0x5882CD | 0x80 | 0x5D3EB0 | SigilStoneMenu | 0xA6D664 |"}
  - {target: 0x5884C8, status: hypothesis, text: "| 1049 | 0x5884C8 | 0x54 | 0x5CE680 | RechargeMenu | 0xA6D45C |"}
  - {target: 0x588794, status: hypothesis, text: "| **1050** | **0x588794 (default)** | – | – | – | – |"}
  - {target: 0x588761, status: hypothesis, text: "| 1051 | 0x588761 | 0x5C | 0x5879C0 | TextEditMenu | 0xA6A04C |"}
  - {target: 0x78, status: hypothesis, text: "- ctor が二次 vtable も設定する例: 1004 HUDMainMenu `[esi+0x78]=0xA6BED8`（`IconArray`）、1018 VideoMenu `[esi+0x100]=0xA6A08C`（`NiTList<UVideoRes::VideoMenu>`）、1035 RepairMenu `[esi+0x68]=0xA6D5A4`（`RepairMenuList@RepairMenu`）。一次 vtable（上表 vt）は `[esi]`。"}
  - {target: 0x587B20, status: hypothesis, text: "### 3. `0x587B20` の実体（find by class id ではない）"}
  - {target: 0x18, status: hypothesis, text: "587b41: 80 7c 24 18 00        cmp    BYTE PTR [esp+0x18],0x0    ; 引数は bool 1 個のみ"}
  - {target: 0xb3a708, status: hypothesis, text: "587b46: a1 08 a7 b3 00        mov    eax,ds:0xb3a708            ; global 0xB3A708"}
  - {target: 0x587b9c, status: hypothesis, text: "587b4b: 74 4f                 je     0x587b9c"}
  - {target: 0x587b9c, status: hypothesis, text: "587b4f: 75 4b                 jne    0x587b9c                   ; 既存ならそのまま返す"}
  - {target: 0x1, status: hypothesis, text: "587b51: 6a 01                 push   0x1"}
  - {target: 0x401f00, status: hypothesis, text: "587b53: e8 a8 a3 e7 ff        call   0x401f00                  ; alloc(1)"}
  - {target: 0x33, status: hypothesis, text: "587b6d: 6a 33                 push   0x33                    ; 51"}
  - {target: 0xb13970, status: hypothesis, text: "587b6f: b9 70 39 b1 00        mov    ecx,0xb13970              ; NiTArray<PAVTile>"}
  - {target: 0x4e4a10, status: hypothesis, text: "587b74: e8 97 ce f5 ff        call   0x4e4a10                  ; SetSize(51)"}
  - {target: 0x33, status: hypothesis, text: "587b7d: 6a 33                 push   0x33"}
  - {target: 0xb13970, status: hypothesis, text: "587b7f: b9 70 39 b1 00        mov    ecx,0xb13970"}
  - {target: 0x4e4a10, status: hypothesis, text: "587b92: e8 79 ce f5 ff        call   0x4e4a10                  ; SetSize(51) 再度"}
  - {target: 0xb3a708, status: hypothesis, text: "587b8c: 89 35 08 a7 b3 00     mov    DWORD PTR ds:0xb3a708,esi"}
  - {target: 0xb3a708, status: hypothesis, text: "587b97: a1 08 a7 b3 00        mov    eax,ds:0xb3a708"}
  - {target: 0x587B20, status: hypothesis, text: "- `0x587B20` はループも class id 比較も持たない。**class id → menu の探索関数ではない**。`[確定(0x587B20)]`"}
  - {target: 0x591C50, status: hypothesis, text: "- v792（line 16）の `0x591C50` 呼び出し列を再読:"}
  - {target: 0x587D20, status: hypothesis, text: "591c69: 53                    push   ebx            ; class id（0x587D20 用）"}
  - {target: 0x1, status: hypothesis, text: "591c6a: 6a 01                 push   0x1            ; 0x587B20 用の bool"}
  - {target: 0x587b20, status: hypothesis, text: "591c6c: e8 af 5e ff ff        call   0x587b20"}
  - {target: 0x4, status: hypothesis, text: "591c71: 83 c4 04              add    esp,0x4        ; bool を 1 個だけ捨てる"}
  - {target: 0x587d20, status: hypothesis, text: "591c76: e8 a5 60 ff ff        call   0x587d20       ; factory が class id を [esp+0x14] で受ける"}
  - {target: 0x587B20, status: hypothesis, text: "class id は **`0x587B20` ではなく `0x587D20`（factory）が消費**する。v792 の「`0x587B20`=find menu by class id」は**誤ラベル**。`[確定(0x591C6C/0x591C76)]`"}
  - {target: 0xB13970, status: hypothesis, text: "- `0xB13970` の実体は vtable `0xA69680`（静的初期化 `a24916: c7 05 70 39 b1 00 80 …mov ds:0xb13970,0xA69680`）→ `.?AV?$NiTArray@PAVTile@@@@`（b07 #76）。"}
  - {target: 0xB13970, status: hypothesis, text: "- **固定 51 スロット配列**: `0xB13970`（`NiTArray<PAVTile>`）を **index = classid − 0x3E9** で書く。Menu dtor `0x585330`:"}
  - {target: 0x20, status: hypothesis, text: "58535a: 8b 4e 20              mov    ecx,DWORD PTR [esi+0x20]   ; [Menu+0x20] = class id"}
  - {target: 0x3e9, status: hypothesis, text: "585361: 81 e9 e9 03 00 00     sub    ecx,0x3e9"}
  - {target: 0xb13970, status: hypothesis, text: "585369: b9 70 39 b1 00        mov    ecx,0xb13970"}
  - {target: 0x42bb90, status: hypothesis, text: "585372: e8 19 68 ea ff        call   0x42bb90                  ; NiTArray::SetAt"}
  - {target: 0xfffffc17, status: hypothesis, text: "TileMenu 側も同型（`591bc3: 05 17 fc ff ff add eax,0xfffffc17` → `mov ecx,0xb13970; call 0x42bb90`）。"}
  - {target: 0x42BB90, status: hypothesis, text: "`0x42BB90` は `mov edx,[ecx+0x4]; mov [edx+eax*4],val`（index に store）＝ `NiTArray::SetAt`。`[確定(0x585361/0x591BC3/0x42BB90)]`"}
  - {target: 0x5878B0, status: hypothesis, text: "- **線形探索（開いているメニュー）**: `0x5878B0(classid) -> bool` と `0x5877D0() -> Menu*`。`0x5878B0`:"}
  - {target: 0x1, status: hypothesis, text: "5878b3: 6a 01 … 6a 00 …      push 0x1; push 0x0"}
  - {target: 0x582160, status: hypothesis, text: "5878b7: e8 a4 a8 ff ff        call   0x582160                 ; singleton 取得"}
  - {target: 0x68, status: hypothesis, text: "5878bc: 8b 40 68              mov    eax,DWORD PTR [eax+0x68]"}
  - {target: 0x34, status: hypothesis, text: "5878bf: 8b 70 34              mov    esi,DWORD PTR [eax+0x34]  ; esi = リスト先頭"}
  - {target: 0x8, status: hypothesis, text: "5878d9: 8b 4e 08              mov    ecx,DWORD PTR [esi+0x8]   ; node->data(=TileRect)"}
  - {target: 0x5898f0, status: hypothesis, text: "5878e8: e8 03 20 00 00        call   0x5898f0                 ; TileRect -> Menu 抽出"}
  - {target: 0x34, status: hypothesis, text: "5878fb: 8b 42 34              mov    eax,DWORD PTR [edx+0x34]  ; virtual class id getter"}
  - {target: 0x582160, status: hypothesis, text: "node は `next=[node+0]` / `data=[node+8]`、head は `[[0x582160()+0x68]+0x34]`。`[node+8]` の vtable は `0xA69138` = `TileRect`（`0x5898F0` が `[tile+0x44]` = Menu を返す）。`[確定(0x5878B0)]`"}
  - {target: 0x5878B0, status: hypothesis, text: "- `0x5878B0` / `0x5877D0` は ecx（呼び出し元が `0x587B20` の戻りを入れる `this`）を**使わない**（冒頭で `0x582160` から取り直す）。`[確定]`"}
  - {target: 0x587D20, status: hypothesis, text: "1. `0x587D20` の jump table `0x5887B8` は **51 件**、index = `classid − 0x3E9`、`>0x32` は default `0x588794`。`[確定(0x587D52)]`"}
  - {target: 0x5887B8, status: hypothesis, text: "2. 51 件の内訳 = **非 default 47 件 + default 4 件（1029/1031/1033/1050）**。`[確定(0x5887B8)]`"}
  - {target: 0x401F00, status: hypothesis, text: "3. 非 default の各 target は `push <size>; call 0x401F00; mov ecx,eax; call <ctor>` 形で、ctor 冒頭の一次 vptr から Menu サブクラス（RTTI）が一意に決まる（47/47 解決）。`[確定]`"}
  - {target: 0x587B20, status: hypothesis, text: "4. **`0x587B20` は class id 探索関数ではない**（引数 bool 1 個・ループ無し・class id 比較無し。class id は `0x587D20` が消費する）。v792 のラベルは誤り。`[確定(0x587B20)]`"}
  - {target: 0xB13970, status: hypothesis, text: "5. class id → メニュー枠の索引は **固定 51 スロット配列 `0xB13970`（NiTArray<PAVTile>, vtable 0xA69680）を index=`classid−0x3E9` で書く**形。`0x587B20` はこの配列を `SetSize(0x33)` で遅延初期化するだけ。`[確定(0x585361/0x42BB90)]`"}
  - {target: 0x5878B0, status: hypothesis, text: "6. **開いているメニューを class id で引く実体は `0x5878B0`（bool）/ `0x5877D0`（Menu*）**で、head = `[[0x582160()+0x68]+0x34]` の**単方向リンクリスト**を線形走査し、`[menu vtable+0x34]()`（class id getter）== classid で照合する。**「探索範囲」= このリンクリスト**（51 スロット表ではない）。`[確定(0x5878B0)]`"}
  - {target: 0xA6B334, status: hypothesis, text: "- **既知対応の一致**: `b07`（v792 が引く既知値）**BookMenu vtable `0xA6B334`** ↔ 本手法の **id 1026 → ctor `0x595BE0`**。ctor 実バイト `595bf0: c7 06 34 b3 a6 00 mov DWORD PTR [esi],0xa6b334`。一致。`[確定]`"}
  - {target: 0x32, status: hypothesis, text: "- **計測器の生存**: 走査器は jump table を 51 件読み切り（`>0x32` guard と整合）、`0x42BB90` を「index 書き込み（`[ecx+4][eax*4]` へ store）」と実バイトで識別（`SetSize` でなく `SetAt`）。陰性（default 4 件）も target=`0x588794` として正しく落ちた。"}
  - {target: 0xB13970, status: hypothesis, text: "- `0xB13970`（51 スロット配列）は本 EXE 内で **4 箇所すべて書き込み（SetAt/SetSize）**のみで、絶対参照での読み出しが見つからない。読み出し経路（別ポインタ経由か、あるいは未使用）は未特定。"}
  - {target: 0x582160, status: hypothesis, text: "- `0x582160` が返す singleton `0xB3A6E0`（0x134 B、ctor `0x5802B0`、vtable 無し）のクラス名は未同定。`[singleton+0x68]` のオブジェクトは vtable `0xA69138` = `TileRect`。"}
  - {target: 0x4A7A60, status: hypothesis, text: "- `0x4A7A60`（default から呼ぶ）と `0xA6A0D8`（その引数。当該 VA の文字列は空）の意味は未確定。`[部分確定]`"}
  - {target: 0x9B0, status: hypothesis, text: "- 上表 `size` は `push` の即値（alloc 要求サイズ）。実際のオブジェクト実サイズとの一致は別途（RaceSexMenu 0x9B0 等、値としては妥当）。"}
  - {target: 0xC, status: hypothesis, text: "- 前記 47 メニューの `[vtable+0xC]`/`+0x10` ハンドラ内容は v792 で代表のみ既読（本便は踏襲せず）。"}
  - {target: 0x587B20, status: hypothesis, text: "- ユーザー指示 2026-12-09（v792 の未確定「`0x587B20` の探索範囲」の解消 ＋ jump table 全件列挙）。実行 2026-12-09 19:09 JST。"}
  - {target: 0x5887B8, status: hypothesis, text: "- 使用: `python3` で exe 直読（PE→section→RVA→offset、jump table `0x5887B8` = file off `0x187BB8`、`u32[vtable-4]`→COL→TypeDescriptor 名）＋ `/tmp/opencode/objdump_text.txt` の命令列解析。`write` のみで出力。`app/` `rust/` `tools/` 非接触・読み取り専用。git commit は未実施。"}
値表: claims.tsv#43716-43844, targets.tsv

# v795 — メニュー class ファクトリ `0x587D20` の全 51 件と `0x587B20` の探索範囲

- 目的: `0x587D20`（メニュー class ファクトリ）の jump table `0x5887B8` の全 51 件を class id → 生成関数（target）/ size / ctor / Menu クラス（RTTI）で列挙し、v792 の未確定「`0x587B20`(find by class id) の探索範囲」を断定する。
- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt`（VA、ImageBase 0x400000）＋ exe `/home/hirokikogarumai/zword/samples/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）の jump table / .rdata vtable / RTTI 直読。参照: `tmp/re/b07_vtable_index.md`、`tmp/re/v792_menu_cmd_clicked.md`。
- 規約: 断定 `[確定(アドレス)]` / 意味未確定 `[部分確定]` / 推定 `[推測]`。

---

## 事実

### 1. ファクトリ本体と jump table の読み

- `0x587D20` 本体先頭（objdump 生バイト）:
  ```
  587d40:	8b 44 24 14          	mov    eax,DWORD PTR [esp+0x14]   ; eax = class id
  587d44:	05 17 fc ff ff       	add    eax,0xfffffc17            ; eax -= 0x3E9 (=1001)
  587d49:	83 f8 32             	cmp    eax,0x32                  ; 0x32 = 50
  587d4c:	0f 87 42 0a 00 00    	ja     0x588794                  ; >0x32 → default
  587d52:	ff 24 85 b8 87 58 00 	jmp    DWORD PTR [eax*4+0x5887b8] ; index = id-0x3E9
  587d59:	6a 64                	push   0x64                      ; ★ index0
  ```
  `[確定(0x587D20)]` index 範囲は 0..0x32 = 51 件、class id は `0x3E9`..`0x41B` = 1001..1051。
- jump table は exe から直読（VA→file offset 変換）: section `.text` VA `0x401000` / raw ptr `0x400` → VA `0x5887B8` は file offset **`0x187BB8`**。先頭 4 バイトは `59 7d 58 00` = `0x00587D59`（上の index0 と一致）。
- 各非 default target の形は `push <size>; call 0x401F00(alloc); …; mov ecx,eax; call <ctor>`。例（index0 / class 1001）:
  ```
  587d59:	6a 64                	push   0x64
  587d5b:	e8 a0 a1 e7 ff       	call   0x401f00
  587d77:	8b c8                	mov    ecx,eax
  587d79:	e8 d2 46 03 00       	call   0x5bc450            ; ctor
  ```
- default target `0x588794`:
  ```
  588794:	68 d8 a0 a6 00       	push   0xa6a0d8
  588799:	e8 c2 f2 f1 ff       	call   0x4a7a60
  58879e:	83 c4 04             	add    esp,0x4
  5887a1:	33 c0                	xor    eax,eax
  ...                                                	ret    0x4
  ```

### 2. 全 51 件の列挙（class id → target / size / ctor / Menu）

- size は `push` の即値、ctor は alloc 直後の `mov ecx,eax` の次の `call`、Menu は ctor 冒頭の `mov DWORD PTR [reg],0x<rdata>` の vtable を RTTI TypeDescriptor で解決した値。
- `vt` 列は ctor が設定する一次 vtable（先頭 store）。

| class id | target | size | ctor | Menu (RTTI) | vt |
|---|---:|---:|---|---:|---:|
| 1001 | 0x587D59 | 0x64 | 0x5BC450 | MessageMenu | 0xA6CE5C |
| 1002 | 0x587E01 | 0x58 | 0x5A9B00 | InventoryMenu | 0xA6C18C |
| 1003 | 0x587E38 | 0xB4 | 0x5D9AD0 | StatsMenu | 0xA6D9DC |
| 1004 | 0x587E72 | 0x94 | 0x5A6780 | HUDMainMenu | 0xA6BEE4 |
| 1005 | 0x587EAC | 0x5C | 0x5A4660 | HUDInfoMenu | 0xA6BDF4 |
| 1006 | 0x588307 | 0x28 | 0x5A7FE0 | HUDReticle | 0xA6C004 |
| 1007 | 0x587EE3 | 0x74 | 0x5AD0D0 | LoadingMenu | 0xA6C40C |
| 1008 | 0x587F1A | 0x68 | 0x597A90 | ContainerMenu | 0xA6B574 |
| 1009 | 0x587F51 | 0x98 | 0x59E4E0 | DialogMenu | 0xA6B88C |
| 1010 | 0x587F8B | 0x44 | 0x5A8DF0 | HUDSubtitleMenu | 0xA6C0DC |
| 1011 | 0x587FC2 | 0x38 | 0x5A3BE0 | GenericMenu | 0xA6BD9C |
| 1012 | 0x587FF9 | 0x50 | 0x5D6870 | SleepWaitMenu | 0xA6D7C4 |
| 1013 | 0x588030 | 0x3C | 0x5BD960 | PauseMenu | 0xA6D03C |
| 1014 | 0x588067 | 0x180 | 0x5AF310 | LockPickMenu | 0xA6C73C |
| 1015 | 0x5880A1 | 0x40 | 0x5BD580 | OptionsMenu | 0xA6CFAC |
| 1016 | 0x5880D8 | 0x58 | 0x5C04F0 | QuantityMenu | 0xA6D15C |
| 1017 | 0x58810F | 0x54 | 0x595150 | AudioMenu | 0xA6B29C |
| 1018 | 0x58817D | 0x118 | 0x587BC0 | VideoMenu | 0xA6A09C |
| 1019 | 0x588146 | 0x48 | 0x5DD960 | VideoDisplayMenu | 0xA6DCCC |
| 1020 | 0x5881B7 | 0x4C | 0x5A3310 | GameplayMenu | 0xA6BD0C |
| 1021 | 0x5881EE | 0xE8 | 0x5874A0 | ControlsMenu | 0xA69FF4 |
| 1022 | 0x587DCA | 0x5C | 0x5B1F20 | MagicMenu | 0xA6C974 |
| 1023 | 0x587D90 | 0x100 | 0x5B7360 | MapMenu | 0xA6CC9C |
| 1024 | 0x58825F | 0x60 | 0x5B3D30 | MagicPopupMenu | 0xA6CA54 |
| 1025 | 0x588228 | 0x68 | 0x5BCE40 | NegotiateMenu | 0xA6CF0C |
| 1026 | 0x588296 | 0x3C | 0x595BE0 | BookMenu | 0xA6B334 |
| 1027 | 0x58833E | 0x34 | 0x5AC550 | LevelUpMenu | 0xA6C264 |
| 1028 | 0x588375 | 0x64 | 0x5DD200 | TrainingMenu | 0xA6DC74 |
| **1029** | **0x588794 (default)** | – | – | – | – |
| 1030 | 0x5883AC | 0x8C | 0x596EF0 | ClassMenu | 0xA6B49C |
| **1031** | **0x588794 (default)** | – | – | – | – |
| 1032 | 0x5883E6 | 0x50 | 0x5D5610 | SkillsMenu | 0xA6D71C |
| **1033** | **0x588794 (default)** | – | – | – | – |
| 1034 | 0x58841D | 0xFC | 0x5BDFF0 | PersuasionMenu | 0xA6D0CC |
| 1035 | 0x588491 | 0x78 | 0x5D1000 | RepairMenu | 0xA6D5B4 |
| 1036 | 0x588457 | 0x9B0 | 0x5C4E40 | RaceSexMenu | 0xA6D38C |
| 1037 | 0x5884FF | 0x68 | 0x5D8900 | SpellPurchaseMenu | 0xA6D8CC |
| 1038 | 0x58856D | 0x68 | 0x5AE450 | LoadgameMenu | 0xA6C6BC |
| 1039 | 0x588536 | 0x60 | 0x5D3290 | SaveMenu | 0xA6D624 |
| 1040 | 0x58864F | 0xC0 | 0x593050 | AlchemyMenu | 0xA6B1B4 |
| 1041 | 0x5885DE | 0x78 | 0x5D73C0 | SpellMakingMenu | 0xA6D864 |
| 1042 | 0x588615 | 0xA0 | 0x5A1390 | EnchantmentMenu | 0xA6BA0C |
| 1043 | 0x5885A4 | 0x9C | 0x59F9B0 | EffectSettingMenu | 0xA6B92C |
| 1044 | 0x588689 | 0x50 | 0x5B5F20 | MainMenu | 0xA6CB1C |
| 1045 | 0x5886C0 | 0x34 | 0x596420 | BreathMenu | 0xA6B404 |
| 1046 | 0x5886F7 | 0x50 | 0x5C0B50 | QuickKeysMenu | 0xA6D1F4 |
| 1047 | 0x58872E | 0x5C | 0x59C960 | CreditsMenu | 0xA6B784 |
| 1048 | 0x5882CD | 0x80 | 0x5D3EB0 | SigilStoneMenu | 0xA6D664 |
| 1049 | 0x5884C8 | 0x54 | 0x5CE680 | RechargeMenu | 0xA6D45C |
| **1050** | **0x588794 (default)** | – | – | – | – |
| 1051 | 0x588761 | 0x5C | 0x5879C0 | TextEditMenu | 0xA6A04C |

- 非 default = **47 件**（すべて RTTI 名を解決）、**default = 4 件（1029 / 1031 / 1033 / 1050）**。
- ctor が二次 vtable も設定する例: 1004 HUDMainMenu `[esi+0x78]=0xA6BED8`（`IconArray`）、1018 VideoMenu `[esi+0x100]=0xA6A08C`（`NiTList<UVideoRes::VideoMenu>`）、1035 RepairMenu `[esi+0x68]=0xA6D5A4`（`RepairMenuList@RepairMenu`）。一次 vtable（上表 vt）は `[esi]`。

### 3. `0x587B20` の実体（find by class id ではない）

```
587b41:	80 7c 24 18 00       	cmp    BYTE PTR [esp+0x18],0x0    ; 引数は bool 1 個のみ
587b46:	a1 08 a7 b3 00       	mov    eax,ds:0xb3a708            ; global 0xB3A708
587b4b:	74 4f                	je     0x587b9c
587b4d:	85 c0                	test   eax,eax
587b4f:	75 4b                	jne    0x587b9c                   ; 既存ならそのまま返す
... 作成時:
587b51:	6a 01                	push   0x1
587b53:	e8 a8 a3 e7 ff       	call   0x401f00                  ; alloc(1)
587b6d:	6a 33                	push   0x33                    ; 51
587b6f:	b9 70 39 b1 00       	mov    ecx,0xb13970              ; NiTArray<PAVTile>
587b74:	e8 97 ce f5 ff       	call   0x4e4a10                  ; SetSize(51)
587b7d:	6a 33                	push   0x33
587b7f:	b9 70 39 b1 00       	mov    ecx,0xb13970
587b92:	e8 79 ce f5 ff       	call   0x4e4a10                  ; SetSize(51) 再度
587b8c:	89 35 08 a7 b3 00    	mov    DWORD PTR ds:0xb3a708,esi
587b97:	a1 08 a7 b3 00       	mov    eax,ds:0xb3a708
```
- `0x587B20` はループも class id 比較も持たない。**class id → menu の探索関数ではない**。`[確定(0x587B20)]`
- v792（line 16）の `0x591C50` 呼び出し列を再読:
  ```
  591c69:	53                   	push   ebx            ; class id（0x587D20 用）
  591c6a:	6a 01                	push   0x1            ; 0x587B20 用の bool
  591c6c:	e8 af 5e ff ff       	call   0x587b20
  591c71:	83 c4 04             	add    esp,0x4        ; bool を 1 個だけ捨てる
  591c74:	8b c8                	mov    ecx,eax
  591c76:	e8 a5 60 ff ff       	call   0x587d20       ; factory が class id を [esp+0x14] で受ける
  ```
  class id は **`0x587B20` ではなく `0x587D20`（factory）が消費**する。v792 の「`0x587B20`=find menu by class id」は**誤ラベル**。`[確定(0x591C6C/0x591C76)]`
- `0xB13970` の実体は vtable `0xA69680`（静的初期化 `a24916: c7 05 70 39 b1 00 80 …mov ds:0xb13970,0xA69680`）→ `.?AV?$NiTArray@PAVTile@@@@`（b07 #76）。

### 4. class id → menu の索引（51 スロット配列）と線形探索（リンクリスト）

- **固定 51 スロット配列**: `0xB13970`（`NiTArray<PAVTile>`）を **index = classid − 0x3E9** で書く。Menu dtor `0x585330`:
  ```
  58535a:	8b 4e 20             	mov    ecx,DWORD PTR [esi+0x20]   ; [Menu+0x20] = class id
  585361:	81 e9 e9 03 00 00    	sub    ecx,0x3e9
  585368:	50                   	push   eax
  585369:	b9 70 39 b1 00       	mov    ecx,0xb13970
  585372:	e8 19 68 ea ff       	call   0x42bb90                  ; NiTArray::SetAt
  ```
  TileMenu 側も同型（`591bc3: 05 17 fc ff ff add eax,0xfffffc17` → `mov ecx,0xb13970; call 0x42bb90`）。
  `0x42BB90` は `mov edx,[ecx+0x4]; mov [edx+eax*4],val`（index に store）＝ `NiTArray::SetAt`。`[確定(0x585361/0x591BC3/0x42BB90)]`
- **線形探索（開いているメニュー）**: `0x5878B0(classid) -> bool` と `0x5877D0() -> Menu*`。`0x5878B0`:
  ```
  5878b3:	6a 01 … 6a 00 …     	push 0x1; push 0x0
  5878b7:	e8 a4 a8 ff ff       	call   0x582160                 ; singleton 取得
  5878bc:	8b 40 68             	mov    eax,DWORD PTR [eax+0x68]
  5878bf:	8b 70 34             	mov    esi,DWORD PTR [eax+0x34]  ; esi = リスト先頭
  ...ループ:
  5878d9:	8b 4e 08             	mov    ecx,DWORD PTR [esi+0x8]   ; node->data(=TileRect)
  5878df:	8b 36                	mov    esi,DWORD PTR [esi]       ; node = node->next
  ...
  5878e8:	e8 03 20 00 00       	call   0x5898f0                 ; TileRect -> Menu 抽出
  5878f9:	8b 17                	mov    edx,DWORD PTR [edi]       ; Menu vtable
  5878fb:	8b 42 34             	mov    eax,DWORD PTR [edx+0x34]  ; virtual class id getter
  587900:	ff d0                	call   eax
  587902:	3b c3                	cmp    eax,ebx                   ; == classid ?
  ```
  node は `next=[node+0]` / `data=[node+8]`、head は `[[0x582160()+0x68]+0x34]`。`[node+8]` の vtable は `0xA69138` = `TileRect`（`0x5898F0` が `[tile+0x44]` = Menu を返す）。`[確定(0x5878B0)]`
- `0x5878B0` / `0x5877D0` は ecx（呼び出し元が `0x587B20` の戻りを入れる `this`）を**使わない**（冒頭で `0x582160` から取り直す）。`[確定]`

---

## 判定

1. `0x587D20` の jump table `0x5887B8` は **51 件**、index = `classid − 0x3E9`、`>0x32` は default `0x588794`。`[確定(0x587D52)]`
2. 51 件の内訳 = **非 default 47 件 + default 4 件（1029/1031/1033/1050）**。`[確定(0x5887B8)]`
3. 非 default の各 target は `push <size>; call 0x401F00; mov ecx,eax; call <ctor>` 形で、ctor 冒頭の一次 vptr から Menu サブクラス（RTTI）が一意に決まる（47/47 解決）。`[確定]`
4. **`0x587B20` は class id 探索関数ではない**（引数 bool 1 個・ループ無し・class id 比較無し。class id は `0x587D20` が消費する）。v792 のラベルは誤り。`[確定(0x587B20)]`
5. class id → メニュー枠の索引は **固定 51 スロット配列 `0xB13970`（NiTArray<PAVTile>, vtable 0xA69680）を index=`classid−0x3E9` で書く**形。`0x587B20` はこの配列を `SetSize(0x33)` で遅延初期化するだけ。`[確定(0x585361/0x42BB90)]`
6. **開いているメニューを class id で引く実体は `0x5878B0`（bool）/ `0x5877D0`（Menu*）**で、head = `[[0x582160()+0x68]+0x34]` の**単方向リンクリスト**を線形走査し、`[menu vtable+0x34]()`（class id getter）== classid で照合する。**「探索範囲」= このリンクリスト**（51 スロット表ではない）。`[確定(0x5878B0)]`

---

## 陰性対照

- **既知対応の一致**: `b07`（v792 が引く既知値）**BookMenu vtable `0xA6B334`** ↔ 本手法の **id 1026 → ctor `0x595BE0`**。ctor 実バイト `595bf0: c7 06 34 b3 a6 00 mov DWORD PTR [esi],0xa6b334`。一致。`[確定]`
- **独立表との全照合**: v792 §2.2（クリックハンドラ表で独立に列挙した 47 メニュー名 ↔ vtable）と、本手法の 47 メニュー名 ↔ vtable を機械照合 → 共通 **46 件すべてで vtable 一致・mismatch 0**（差集合は基底 `Menu`/`TileMenu` の 2 件のみ＝factory 表に存在しないのが正しい）。`[確定]`
- **計測器の生存**: 走査器は jump table を 51 件読み切り（`>0x32` guard と整合）、`0x42BB90` を「index 書き込み（`[ecx+4][eax*4]` へ store）」と実バイトで識別（`SetSize` でなく `SetAt`）。陰性（default 4 件）も target=`0x588794` として正しく落ちた。

---

## 未確認

- `0xB13970`（51 スロット配列）は本 EXE 内で **4 箇所すべて書き込み（SetAt/SetSize）**のみで、絶対参照での読み出しが見つからない。読み出し経路（別ポインタ経由か、あるいは未使用）は未特定。
- `0x582160` が返す singleton `0xB3A6E0`（0x134 B、ctor `0x5802B0`、vtable 無し）のクラス名は未同定。`[singleton+0x68]` のオブジェクトは vtable `0xA69138` = `TileRect`。
- `0x4A7A60`（default から呼ぶ）と `0xA6A0D8`（その引数。当該 VA の文字列は空）の意味は未確定。`[部分確定]`
- 上表 `size` は `push` の即値（alloc 要求サイズ）。実際のオブジェクト実サイズとの一致は別途（RaceSexMenu 0x9B0 等、値としては妥当）。
- 前記 47 メニューの `[vtable+0xC]`/`+0x10` ハンドラ内容は v792 で代表のみ既読（本便は踏襲せず）。

---

## 来歴

- ユーザー指示 2026-12-09（v792 の未確定「`0x587B20` の探索範囲」の解消 ＋ jump table 全件列挙）。実行 2026-12-09 19:09 JST。
- 使用: `python3` で exe 直読（PE→section→RVA→offset、jump table `0x5887B8` = file off `0x187BB8`、`u32[vtable-4]`→COL→TypeDescriptor 名）＋ `/tmp/opencode/objdump_text.txt` の命令列解析。`write` のみで出力。`app/` `rust/` `tools/` 非接触・読み取り専用。git commit は未実施。
