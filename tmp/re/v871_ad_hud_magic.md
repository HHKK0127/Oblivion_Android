id: v871
title: v871 — #251 HUD magic のクリック / 詠唱キーと 0 件時分岐（レーン AD・read-only）
claim: 判定語: [確定(命令)] / [確定(アドレス)(negative)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0x5A5F60, 0x57C5F0, 0x5A68C0, 0x699190, 0x3FE, 0x5E46C0, 0x60CF60, 0xa6bee4, 0x584390, 0x67291e, 0xFE1, 0x3EA
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-18
split: none
claims:
  - {target: 0x671620, status: hypothesis, text: "**1 行: 詠唱キー（action 7 = `sUActnCast`、既定 C）は「装備スロットの magic item を cast する」入力（`0x671620` → `0x699190`）。HUD magic アイコンのクリックは `0x5A68C0` slot3 → `0x5A5F60` → `0x57C5F0` → `0x584390` で「MagicMenu を開く」だけ。両者に共有呼び先は無い。**"}
  - {target: 0x14, status: hypothesis, text: "- `9f6205: c7 44 24 14 07 00 00 00  mov DWORD PTR [esp+0x14],0x7`（index = 7）"}
  - {target: 0xa2fa2c, status: hypothesis, text: "- `9f6207: 68 2c fa a2 00           push 0xa2fa2c`（`\"Cast\"`）"}
  - {target: 0xa627dc, status: hypothesis, text: "- `9f620c: 68 dc 27 a6 00           push 0xa627dc`（`\"sUActnCast\"`）"}
  - {target: 0x419a70, status: hypothesis, text: "- `9f6213: e8 58 38 a2 ff           call 0x419a70`（GameSetting 構築）`[確定(命令)]`"}
  - {target: 0x1b7e, status: hypothesis, text: "- 既定キー表（キーボード device）: 先頭 `4039bd: c6 81 7e 1b 00 00 11` の連続で **base `[this+0x1b7e]` + action index**。"}
  - {target: 0x1b85, status: hypothesis, text: "- `4039e7: c6 81 85 1b 00 00 2e  mov BYTE PTR [ecx+0x1b85],0x2e` → `0x1b7e + 7 = 0x1b85`、値 `0x2E` = DirectInput scan code の **C** `[確定(命令)]`"}
  - {target: 0x403520, status: hypothesis, text: "- 押下状態の取得: `0x403520(mgr, action, flag)`。`403533: lea ebx,[eax+edi+0x1b7e]` / `40355a: add ebx,0x1d` / `403560: cmp esi,0x3` = **3 device、stride 0x1D** の binding を合算 `[確定(命令)]`"}
  - {target: 0x671620, status: hypothesis, text: "- ハンドラは player 入力更新 `0x671620` の中。詠唱分岐の実命令列（dump 原文）:"}
  - {target: 0x65d4a0, status: hypothesis, text: "672823: e8 78 ac fe ff        call   0x65d4a0        ; 装備 item ([Player+0x624]) を返す"}
  - {target: 0x672939, status: hypothesis, text: "67282a: 0f 84 09 01 00 00     je     0x672939        ; item なし → cast しない（無言）"}
  - {target: 0x58, status: hypothesis, text: "672830: 8b 4b 58              mov    ecx,[ebx+0x58]  ; MagicCaster"}
  - {target: 0x2dc, status: hypothesis, text: "672835: 8b 82 dc 02 00 00     mov    eax,[edx+0x2dc] ; MagicCaster vt+0x2DC"}
  - {target: 0x672939, status: hypothesis, text: "67283f: 0f 84 f4 00 00 00     je     0x672939        ; 0 → cast しない（無言）"}
  - {target: 0x1, status: hypothesis, text: "672845: 6a 01                 push   0x1"}
  - {target: 0x7, status: hypothesis, text: "672847: 6a 07                 push   0x7             ; ★ action 7 = Cast"}
  - {target: 0x403520, status: hypothesis, text: "67284b: e8 d0 0c d9 ff        call   0x403520        ; 3 device 合算"}
  - {target: 0x672866, status: hypothesis, text: "672852: 75 12                 jne    0x672866        ; 押下"}
  - {target: 0x7, status: hypothesis, text: "672855: 6a 07                 push   0x7"}
  - {target: 0x403520, status: hypothesis, text: "672859: e8 c2 0c d9 ff        call   0x403520        ; release 側の同型判定"}
  - {target: 0x67291e, status: hypothesis, text: "672860: 0f 84 b8 00 00 00     je     0x67291e        ; 離している → 状態フラグ 0"}
  - {target: 0x5e0ee0, status: hypothesis, text: "672868: e8 73 e6 f6 ff        call   0x5e0ee0"}
  - {target: 0x2, status: hypothesis, text: "67286d: 83 f8 02              cmp    eax,0x2"}
  - {target: 0x67291e, status: hypothesis, text: "672870: 0f 84 a8 00 00 00     je     0x67291e"}
  - {target: 0x5e0ee0, status: hypothesis, text: "672878: e8 63 e6 f6 ff        call   0x5e0ee0"}
  - {target: 0x4, status: hypothesis, text: "67287d: 83 f8 04              cmp    eax,0x4"}
  - {target: 0x67291e, status: hypothesis, text: "672880: 0f 84 98 00 00 00     je     0x67291e"}
  - {target: 0x5e0ee0, status: hypothesis, text: "672888: e8 53 e6 f6 ff        call   0x5e0ee0"}
  - {target: 0x5, status: hypothesis, text: "67288d: 83 f8 05              cmp    eax,0x5"}
  - {target: 0x67291e, status: hypothesis, text: "672890: 0f 84 88 00 00 00     je     0x67291e"}
  - {target: 0x5e0ee0, status: hypothesis, text: "672898: e8 43 e6 f6 ff        call   0x5e0ee0"}
  - {target: 0x3, status: hypothesis, text: "67289d: 83 f8 03              cmp    eax,0x3"}
  - {target: 0x67291e, status: hypothesis, text: "6728a0: 74 7c                 je     0x67291e"}
  - {target: 0x628, status: hypothesis, text: "6728a2: 8b 83 28 06 00 00     mov    eax,[ebx+0x628] ; 予約 item"}
  - {target: 0x6728c6, status: hypothesis, text: "6728aa: 74 1a                 je     0x6728c6"}
  - {target: 0x2d0, status: hypothesis, text: "6728b1: 8b 82 d0 02 00 00     mov    eax,[edx+0x2d0] ; Actor vt+0x2D0"}
  - {target: 0x5c, status: hypothesis, text: "6728c6: 8b 7b 5c              mov    edi,[ebx+0x5c]  ; MagicCaster"}
  - {target: 0x65d4a0, status: hypothesis, text: "6728f4: e8 a7 ab fe ff        call   0x65d4a0"}
  - {target: 0x5c, status: hypothesis, text: "6728fa: 8b ce                 mov    ecx,esi         ; &[Player+0x5c]"}
  - {target: 0x699190, status: hypothesis, text: "6728fc: e8 8f 68 02 00        call   0x699190        ; ★ 詠唱実行"}
  - {target: 0x699190, status: hypothesis, text: "- `0x699190` は `ret 0xC`（3 引数）で、先頭 `call 0x415180(item+0xc)` が真なら状態 `[esi+8]=5` で `al=0` 返却、途中で `[esi+8]=6` を書く拒否経路もある（`6991a8` / `6991db`）。**詠唱状態機械の入口** `[確定(命令)]`（状態値の意味は本便では未確定）。"}
  - {target: 0xFE1, status: hypothesis, text: "- クリックイベント `0xFE1`(`clicked`) の分岐（dump 原文）:"}
  - {target: 0xfe1, status: hypothesis, text: "57fc27: 3d e1 0f 00 00        cmp    eax,0xfe1        ; clicked ?"}
  - {target: 0x5898f0, status: hypothesis, text: "57fca0: e8 4b 9c 00 00        call   0x5898f0        ; child → 親鎖上の Menu"}
  - {target: 0xfa8, status: hypothesis, text: "57fcab: 68 a8 0f 00 00        push   0xfa8           ; trait = id"}
  - {target: 0xc, status: hypothesis, text: "57fcb2: 83 c3 0c              add    ebx,0xc         ; ★ vtable + 0xC = slot3"}
  - {target: 0x588bd0, status: hypothesis, text: "57fcb5: e8 16 8f 00 00        call   0x588bd0        ; GetFloat(child, 0xFA8)"}
  - {target: 0x9828c0, status: hypothesis, text: "57fcba: e8 01 2c 40 00        call   0x9828c0        ; f2i"}
  - {target: 0x5A68C0, status: hypothesis, text: "- `HUDMainMenu` の slot3 = `0x5A68C0`（F5）。`0x5A68C0` は id 11（`hudmain_magic_cover`）で `0x5A5F60` を呼ぶ（F3）。"}
  - {target: 0x5A5F60, status: hypothesis, text: "- `0x5A5F60` の全 body（`0x5A5F60`..`0x5A5FCD`、`ret`）で呼ぶのは `0x589b70` / `0x57a1c0` / `0x588bd0` / `0x58ceb0` / `0x57c5f0` / `0x5898f0` / `0x57de50` の 7 つ。**間接 call 0 件**、`0x699190` / `0x5E46C0` は 0 件（F6 の走査）。"}
  - {target: 0x57a1c0, status: hypothesis, text: "5a5f74: e8 47 42 fd ff        call   0x57a1c0        ; 既開ガード（MagicMenu 0x3FE）"}
  - {target: 0x5a5fcc, status: hypothesis, text: "5a5f7b: 75 4f                 jne    0x5a5fcc        ; 既に開いている → 何もしない"}
  - {target: 0x0, status: hypothesis, text: "5a5f7d: 6a 00                 push   0x0"}
  - {target: 0x1, status: hypothesis, text: "5a5f7f: 6a 01                 push   0x1"}
  - {target: 0x57c5f0, status: hypothesis, text: "5a5f81: e8 6a 66 fd ff        call   0x57c5f0        ; (1, 0) = open"}
  - {target: 0xa46c30, status: hypothesis, text: "5a5fa5: d9 05 30 6c a4 00     fld    ds:0xa46c30     ; 3.0"}
  - {target: 0x58ceb0, status: hypothesis, text: "5a5fb6: e8 f5 6e fe ff        call   0x58ceb0        ; SetFloat(0xFB2)=user4"}
  - {target: 0x5898f0, status: hypothesis, text: "5a5fbd: e8 2e 39 fe ff        call   0x5898f0"}
  - {target: 0xe, status: hypothesis, text: "5a5fc2: 6a 0e                 push   0xe"}
  - {target: 0x57de50, status: hypothesis, text: "5a5fc4: e8 87 7e fd ff        call   0x57de50        ; UI sound id 0xE"}
  - {target: 0xFB2, status: hypothesis, text: "- `5a5f89`..`5a5fa0` では `GetFloat(0xFB2)`（user4）を `SetFloat(0xFB3)`（user5）へコピーする。"}
  - {target: 0x57C5F0, status: hypothesis, text: "- `0x57C5F0(1,0)` の内部で **MagicMenu(0x3FE) を open** する（F4 に起動 site）。"}
  - {target: 0x5A68C0, status: hypothesis, text: "### F3. `HUDMainMenu` slot3 `0x5A68C0` の分岐と飛び先（受入 2）"}
  - {target: 0xfb1, status: hypothesis, text: "- 前置ゲート: `push 0xfb1; call 0x589390`（locus 鎖末端 tile を返す。この関数は引数を消費しない `ret`）→ `call 0x588bd0`（`ret 4` で直前の `0xFB1` を trait として読み、**user3** を float で返す）→ `fcomp ds:0xa2faa8`（**0.0**）→ `jp 0x5a6937`（等しくないと即 return）。"}
  - {target: 0xfb1, status: hypothesis, text: "5a68df: 68 b1 0f 00 00        push   0xfb1"}
  - {target: 0x589390, status: hypothesis, text: "5a68e6: e8 a5 2a fe ff        call   0x589390"}
  - {target: 0x588bd0, status: hypothesis, text: "5a68ed: e8 de 22 fe ff        call   0x588bd0"}
  - {target: 0xa2faa8, status: hypothesis, text: "5a68f2: d8 1d a8 fa a2 00     fcomp  DWORD PTR ds:0xa2faa8   ; 0.0"}
  - {target: 0x44, status: hypothesis, text: "5a68fa: f6 c4 44              test   ah,0x44"}
  - {target: 0x5a6937, status: hypothesis, text: "5a68fd: 7a 38                 jp     0x5a6937"}
  - {target: 0x5A5E80, status: hypothesis, text: "| 9 | `0x5A5E80` | `0x57A480` → StatsMenu(0x3EB) |"}
  - {target: 0x5A5EF0, status: hypothesis, text: "| 10 | `0x5A5EF0` | `0x57C7C0` → InventoryMenu(0x3EA) |"}
  - {target: 0x5A5F60, status: hypothesis, text: "| **11** | **`0x5A5F60`** | **`0x57C5F0` → MagicMenu(0x3FE)** |"}
  - {target: 0x5A5FD0, status: hypothesis, text: "| 12 | `0x5A5FD0` | `0x57C420` → MapMenu(0x3FF) |"}
  - {target: 0x5A6937, status: hypothesis, text: "| その他 | `0x5A6937`（return） | 何もしない |"}
  - {target: 0x57C5F0, status: hypothesis, text: "- `0x57C5F0` は class id 4 種（`0x3EB`/`0x3EA`/`0x3FE`/`0x3FF`）を `0x589B70` で引き、`0x5790E0(0x3FE, flags)` の可否を見た後、"}
  - {target: 0x3FE, status: hypothesis, text: "- `57c75a: mov ecx,esi`（esi = 0x3FE tile）/ `57c75c: call 0x5898f0` / `57c763: e8 28 7c 00 00 call 0x584390` で **MagicMenu を open** `[確定(命令)]`"}
  - {target: 0x584390, status: hypothesis, text: "- `0x584390` は `[menu+0x24]=8` を書いて `0x584300` → `0x583C30` へ（open フラグ）`[確定(命令)]`"}
  - {target: 0x5A5F60, status: hypothesis, text: "- この 2 関数（`0x5A5F60`, `0x57C5F0`）に **spell 数を見る call は無い**。出現する比較は「UI 系オブジェクト非 null」「`GetFloat([+0x68],0xFAE)==2.0`（`0xA379B4`=2.0）」「MagicMenu tile の非 null」だけ。既開判定 `GetFloat(0xFA1)!=1.0` は callee `0x5790E0` 側にある。"}
  - {target: 0x5B2B70, status: hypothesis, text: "- 一覧の再構築 `0x5B2B70`（MagicMenu 内部）は 0 件で空になるだけ:"}
  - {target: 0x5B3910, status: hypothesis, text: "- call site は 4 本（`0x5B3910` / `0x5B3B45` / `0x5B3B5F` / `0x5B3C0A`）で **すべて MagicMenu 側**。クリック経路からは呼ばれない。"}
  - {target: 0x3FE, status: hypothesis, text: "- 入口ガードは (a) MagicMenu tile(0x3FE) 非 null（`5b2bc5: je 0x5b3732`）、(b) global `0xb333c4` 非 null（`5b2c4d: je 0x5b3732`）。一覧取得部（`0x5B2C45`..`0x5B2C8C`）に **件数 0 で分岐する命令は無い**（`5b2c8c: jle 0x5b2d9b` は inventory 0 件のスキップ）。"}
  - {target: 0x5e02e0, status: hypothesis, text: "- 供給: `5b2c5b: call 0x5e02e0` → `+0x58`（spell list）→ `5b2c71: call 0x5b27a0`（callback 走査）。0 件なら callback が 1 度も呼ばれないだけ。続く inventory は `5b2c8c: jle 0x5b2d9b` で 0 件を飛ばす。"}
  - {target: 0xA3B918, status: hypothesis, text: "- 関数内の文字列 push は `\"%s\\%s\"`(0xA3B918) / `\"Icons\"`(0xA3B920) / `\"%s: %0.0f%%\"`(0xA6C9D0) と dynamic_cast 用の型記述子 `0xB084F0` / `0xB03248` のみ。**空リスト用の文言は無い**。"}
  - {target: 0x67282A, status: hypothesis, text: "- 詠唱キー側（0 件相当）: 装備 item が無いので `0x67282A: je 0x672939` に落ちる。`0x699190` に到達しないので、詠唱失敗メッセージも出ない。"}
  - {target: 0x9DA080, status: hypothesis, text: "- メッセージは「cast 実装内」にしかない: GMST 登録は `0x9DA080`(sMagicCastSilenced) / `0x9DA0A0`(sMagicCastInsufficientMagicka) / `0x9DA0C0`(sMagicCastInsufficientSkill) / `0x9DA0E0`(sMagicCastPowerUsed) 等。**「呪文を 1 つも覚えていない」用の GMST は存在しない**（`grep -a \"no spell\"` 系 0 件）。"}
  - {target: 0x5A6780, status: hypothesis, text: "- ctor `0x5A6780`: `5a67a4: call 0x584640`（Menu 基底）→ `5a67ad: c7 06 e4 be a6 00 mov DWORD PTR [esi],0xa6bee4`（vtable ストア）`[確定(命令)]`"}
  - {target: 0x3EC, status: hypothesis, text: "- クラス id `0x3EC` → factory `0x587D20` の case（`0x587E72`、alloc 0x94）→ `587e95: call 0x5a6780` `[確定(命令)]`"}
  - {target: 0x708c6c, status: hypothesis, text: "- RTTI 名 `.?AVHUDMainMenu@@` は .data の file `0x708c6c`（VA `0xB0A06C`）に存在。vtable 直前 dword `[0xA6BEE4-4] = 0xAC2388`（Complete Object Locator 参照）。"}
  - {target: 0xA6BEE4, status: hypothesis, text: "- vtable `0xA6BEE4` の dword 列（PE 直読）:"}
  - {target: 0x5A6AE0, status: hypothesis, text: "[0]=0x5A6AE0  [1]=0x5A55F0  [2]=0x5A5890  [3]=0x5A68C0  [4]=0x60CF60"}
  - {target: 0x60CF60, status: hypothesis, text: "[5]=0x60CF60  [6]=0x890B90  [7]=0x890B90  [8]=0x5A6940  [9]=0x60CF60"}
  - {target: 0x60CF60, status: hypothesis, text: "[10]=0x60CF60 [11]=0x5A6DE0"}
  - {target: 0xC, status: hypothesis, text: "- slot3（`+0xC`）= click、slot4/5（`+0x10`/`+0x14`）= `0x60CF60`（`ret 0x8` の no-op）。実際に `0xFE1`(clicked) が slot3 を、`0xFDD`(mouseover) が slot5 を呼ぶ（F1b と `57fae1..57fb1f` の `add ebx,0x14`）。→ HUD は **hover では何も起きず、click だけ slot3 に落ちる**。"}
  - {target: 0x400000, status: hypothesis, text: "base=0x400000"}
  - {target: 0x1000, status: hypothesis, text: "secs=[('.text',0x1000,0x626c39,0x400,0x626e00),"}
  - {target: 0x628000, status: hypothesis, text: "('.rdata',0x628000,0xd98d2,0x627200,0xd9a00),"}
  - {target: 0x702000, status: hypothesis, text: "('.data',0x702000,0xa9c1c,0x700c00,0x30c00)]"}
  - {target: 0x5A68C0, status: hypothesis, text: "targets=[0x5A68C0,0x5A5F60,0x57C5F0,0x699190,0x5E46C0]"}
  - {target: 0x400, status: hypothesis, text: "ra,rs=0x400,0x626e00                   # E8 rel32 call"}
  - {target: 0xE8, status: hypothesis, text: "if d[off]==0xE8:"}
  - {target: 0x1000, status: hypothesis, text: "va=base+0x1000+(off-ra)"}
  - {target: 0xffffffff, status: hypothesis, text: "if (va+5+rel)&0xffffffff==t: sites.append(hex(va))"}
  - {target: 0x5a68c0, status: hypothesis, text: "ABS 0x5a68c0 1 [('0xa6bef0', '.rdata')]"}
  - {target: 0x5a5f60, status: hypothesis, text: "ABS 0x5a5f60 0 []"}
  - {target: 0x57c5f0, status: hypothesis, text: "ABS 0x57c5f0 0 []"}
  - {target: 0x699190, status: hypothesis, text: "ABS 0x699190 0 []"}
  - {target: 0x5e46c0, status: hypothesis, text: "ABS 0x5e46c0 4 [('0xa6e348','.rdata'),('0xa6ff70','.rdata'),('0xa713c8','.rdata'),('0xa73ce0','.rdata')]"}
  - {target: 0x5a5f60, status: hypothesis, text: "CALL 0x5a5f60 4 ['0x583a81','0x5a6924','0x5ac414','0x5bc1c5']"}
  - {target: 0x57c5f0, status: hypothesis, text: "CALL 0x57c5f0 3 ['0x57cb9d','0x57cc7d','0x5a5f81']"}
  - {target: 0x699190, status: hypothesis, text: "CALL 0x699190 13 ['0x5020d6','0x50212f','0x514942','0x5e4496','0x601439','0x6033f2','0x6174c2','0x62b3f3','0x62b539','0x634fae','0x64ae06','0x64d786','0x6728fc']"}
  - {target: 0x5e46c0, status: hypothesis, text: "CALL 0x5e46c0 0 []"}
  - {target: 0x5A68C0, status: hypothesis, text: "- `0x5A68C0` の絶対 dword は **1 個だけ**（`0xA6BEF0` = `0xA6BEE4+0xC` = slot3）。他は相対 call なので 0。"}
  - {target: 0x699190, status: hypothesis, text: "- `0x699190` の direct call は 13 本。**`0x5A5F60`〜`0x5A5FCD` と `0x57C5F0`〜`0x57C7B9` の範囲に 1 本も無い**（`0x6728FC` は詠唱キー側）。"}
  - {target: 0x5E46C0, status: hypothesis, text: "- `0x5E46C0`（Actor::Cast）は direct call 0、絶対 dword 4 個はすべて .rdata の vtable スロット（`0xA6E348` ほか。Actor vtable の `+0x2D4` = `0x5E46C0` は `s57_magic.md` / `s57_section.md` で確定済み）。"}
  - {target: 0xc, status: hypothesis, text: "- `grep -n \"a2fa2c\" objdump_text.txt` → `8ad80f`（`mov [ecx+0xc],0xa2fa2c`、別構造体 `0xA97C88` への name 書き込みでキー入力とは無関係）と `9f6207`（`push 0xa2fa2c`、GMST 登録）の 2 件のみ。"}
  - {target: 0x5A68C0, status: hypothesis, text: "- `sed -n '<0x5A68C0 の行>,+52p' | grep \"cmp\"` → `cmp eax,0x9 / 0xa / 0xb / 0xc` の 4 本だけ（他 id の cmp は無い）。"}
  - {target: 0x699190, status: hypothesis, text: "- `grep -n \"call   0x699190\"` → 13 件（上と一致）。"}
  - {target: 0x2E, status: hypothesis, text: "- 条件1（受入 3: 詠唱キーとクリックを別々に）: **PASS**。詠唱キー = action 7（既定 `0x2E`=C）→ `0x403520` → `0x6728FC call 0x699190`（`[確定(命令)]`）。クリック = `0xFE1` → slot3 `0x5A68C0` → id 11 → `0x5A5F60` → `0x57C5F0` → `0x584390`（MagicMenu open）。クリック側に cast 呼び出し 0 件（`[確定(アドレス)(negative)]`）。"}
  - {target: 0x5A68C0, status: hypothesis, text: "- 条件3（受入 2: slot3 の分岐と飛び先）: **PASS**。`0x5A68C0` は id 9/10/11/12 の 4 分岐、id 11 → `0x5A5F60`。前置は `GetFloat(locus,0xFB1)==0.0`（`[確定(命令)]`）。"}
  - {target: 0x5A5F81, status: hypothesis, text: "- 条件4（受入 4: 0 件時）: **PASS（開く）**。起動 site は `0x5A5F81 call 0x57C5F0` → `0x57C763 call 0x584390`。spell 数ゲート無し、一覧 0 件で空、メッセージ無し。詠唱キー側は装備なしで `0x67282A je 0x672939`（無言）。"}
  - {target: 0x5A6780, status: hypothesis, text: "- 条件5（受入 5: Menu 系）: **PASS**。ctor `0x5A6780` が `call 0x584640` 後に vtable `0xA6BEE4` をストア、slot3 = `0x5A68C0`、RTTI `.?AVHUDMainMenu@@` 存在。"}
  - {target: 0x5A5EF0, status: hypothesis, text: "1. **同じ XML の別 cover は別ハンドラ・別メニュー**: `hudmain_weapon_cover` id 10（`:514`）→ `0x5A5EF0` → `0x57C7C0` の `0x5790E0(0x3EA)`（`57c86c: push 0x3ea`）→ InventoryMenu。magic の `0x5A5F60`/`0x3FE` とは別 `[確定(命令)]`。"}
  - {target: 0x5A6940, status: hypothesis, text: "2. **同 XML の別 tile が slot3 に無い**: `player_grab_zone` id 91（`:22-23`）は slot3 の cmp 集合（9/10/11/12）に無い。別スロット **slot8 `0x5A6940` が `cmp DWORD PTR [esp+0xc],0x5b`**（0x5B=91）を比較する `[確定(命令)]`（どのイベントが slot8 を呼ぶかは未確定）。"}
  - {target: 0xFDD, status: hypothesis, text: "3. **クリックと hover の分離**: HUD の mouseover 経路（`0xFDD`、`57fae1..57fb1f`）は `[vtable+0x14]`（slot5）を呼ぶが、slot5 = `0x60CF60`（stub）。click（`0xFE1`）だけが slot3 に落ちる `[確定(命令)]`。"}
  - {target: 0x699190, status: hypothesis, text: "4. **cast 経路との非共有**: `0x699190` の call 13 本に `0x5A5F60`/`0x57C5F0` は含まれない（F6）。逆に詠唱キー `0x6728FC` は `0x5A5F60` を呼ばない。"}
  - {target: 0x9DA080, status: hypothesis, text: "5. **0 件用メッセージの不存在**: `grep -a` で `\"no spell\"` / `\"No spell\"` / `\"spells to cast\"` / `\"no spells\"` = 0 件。GMST 登録列（`0x9DA080`..`0x9DA160`）にも該当名なし。空リスト用文言の追加は原作に無い。"}
  - {target: 0x589390, status: hypothesis, text: "- `0x589390` が返す「locus 鎖末端」が HUDMainMenu のどの tile か（`<locus> &true;` の解決結果）。user3 を 0.0 に書く C++ site も未読。"}
  - {target: 0x582160, status: hypothesis, text: "- `0x582160()` の戻り `[+0x1c]` / `[+0x68]` と `GetFloat([+0x68],0xFAE)==2.0` の意味（共通 open ゲートの対象オブジェクト名）。"}
  - {target: 0x57A1C0, status: hypothesis, text: "- `0x57A1C0`（既開ガード）の完全な条件（`0x3FE` tile の `0xFA1 != 1.0` と UI 系ゲート）。「既に開いている → 何もしない」までを実読。"}
  - {target: 0x5B2B70, status: hypothesis, text: "- `0x5B2B70` の全経路（本便は先頭ガードと一覧取得 `0x5B2C45..0x5B2C8C` を実読。以降の行生成・スクロールは未読）。"}
  - {target: 0x5A5F60, status: hypothesis, text: "- `0x5A5F60` の他の呼び出し元（`0x583A81` の class id 分岐、`0x5AC414`、`0x5BC1C5`）がどの画面遷移か（本裁定は slot3 経由のクリックのみ）。"}
  - {target: 0x57A1C0, status: hypothesis, text: "- 追加 RE 不要。`0x57A1C0` の完全条件と `0x582160` の対象名が必要になったら別チケット。"}
  - {target: 0xA6BEE4, status: hypothesis, text: "- ユーザー指示（レーン AD・#251、read-only）。C++ = `D:\\re\\objdump_text.txt`（md5 固定）実読＋`Oblivion.exe` PE 直読（vtable `0xA6BEE4`、`0x4039BD` 既定キー表、RTTI 文字列、絶対 dword / rel32 call 走査）。XML = `main/hud_main_menu.xml`。`app/`・`rust/`・`tools/` 非接触。"}
値表: claims.tsv#44384-44517, targets.tsv

# v871 — #251 HUD magic のクリック / 詠唱キーと 0 件時分岐（レーン AD・read-only）

- 対象: `Oblivion.exe` 1.2.0416 md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（read-only）／objdump `D:\re\objdump_text.txt` md5 `e32d8669108dab85c334ce1a8d6f9f7c`（再生成なし）／XML `tools/BSAFileExtractor/extracted/menus/main/hud_main_menu.xml`（889 行）。
- 手段: dump の grep/awk 実読 ＋ exe の PE 直読（vtable・`push` 即値・RTTI 文字列）。`app/`・`rust/`・`tools/` 非接触。mcpx/Ghidra 不使用。
- 判定語: `[確定(命令)]` / `[確定(アドレス)(negative)]` / `[部分確定]` / `[未確定]`。
- 先行: `tmp/re/x004_spell_870.md`（#246・同じ経路を別セッションで裁定）。本便は #251 用に **詠唱キー側／クリック側の分離**と **0 件時**を独立に再測し、0 件主張を 2 手段（exe 絶対 dword 検索＋dump grep）で裏取りしたもの。

---

## 事実

### F1. 詠唱キー側とアイコンクリック側は別ハンドラ（受入 3・最初に書く）

**1 行: 詠唱キー（action 7 = `sUActnCast`、既定 C）は「装備スロットの magic item を cast する」入力（`0x671620` → `0x699190`）。HUD magic アイコンのクリックは `0x5A68C0` slot3 → `0x5A5F60` → `0x57C5F0` → `0x584390` で「MagicMenu を開く」だけ。両者に共有呼び先は無い。**

#### F1a. 詠唱キー（入力 / キーマップ側）

- action 番号と名前（GMST 初期化列）:
  - `9f6205: c7 44 24 14 07 00 00 00  mov DWORD PTR [esp+0x14],0x7`（index = 7）
  - `9f6207: 68 2c fa a2 00           push 0xa2fa2c`（`"Cast"`）
  - `9f620c: 68 dc 27 a6 00           push 0xa627dc`（`"sUActnCast"`）
  - `9f6213: e8 58 38 a2 ff           call 0x419a70`（GameSetting 構築）`[確定(命令)]`
- 既定キー表（キーボード device）: 先頭 `4039bd: c6 81 7e 1b 00 00 11` の連続で **base `[this+0x1b7e]` + action index**。
  - `4039e7: c6 81 85 1b 00 00 2e  mov BYTE PTR [ecx+0x1b85],0x2e` → `0x1b7e + 7 = 0x1b85`、値 `0x2E` = DirectInput scan code の **C** `[確定(命令)]`
- 押下状態の取得: `0x403520(mgr, action, flag)`。`403533: lea ebx,[eax+edi+0x1b7e]` / `40355a: add ebx,0x1d` / `403560: cmp esi,0x3` = **3 device、stride 0x1D** の binding を合算 `[確定(命令)]`
- ハンドラは player 入力更新 `0x671620` の中。詠唱分岐の実命令列（dump 原文）:

```
672823: e8 78 ac fe ff        call   0x65d4a0        ; 装備 item ([Player+0x624]) を返す
672828: 85 c0                 test   eax,eax
67282a: 0f 84 09 01 00 00     je     0x672939        ; item なし → cast しない（無言）
672830: 8b 4b 58              mov    ecx,[ebx+0x58]  ; MagicCaster
672835: 8b 82 dc 02 00 00     mov    eax,[edx+0x2dc] ; MagicCaster vt+0x2DC
67283b: ff d0                 call   eax
67283d: 84 c0                 test   al,al
67283f: 0f 84 f4 00 00 00     je     0x672939        ; 0 → cast しない（無言）
672845: 6a 01                 push   0x1
672847: 6a 07                 push   0x7             ; ★ action 7 = Cast
672849: 8b cf                 mov    ecx,edi
67284b: e8 d0 0c d9 ff        call   0x403520        ; 3 device 合算
672850: 85 c0                 test   eax,eax
672852: 75 12                 jne    0x672866        ; 押下
672854: 50                    push   eax
672855: 6a 07                 push   0x7
672857: 8b cf                 mov    ecx,edi
672859: e8 c2 0c d9 ff        call   0x403520        ; release 側の同型判定
67285e: 85 c0                 test   eax,eax
672860: 0f 84 b8 00 00 00     je     0x67291e        ; 離している → 状態フラグ 0
672866: 8b cb                 mov    ecx,ebx
672868: e8 73 e6 f6 ff        call   0x5e0ee0
67286d: 83 f8 02              cmp    eax,0x2
672870: 0f 84 a8 00 00 00     je     0x67291e
672876: 8b cb                 mov    ecx,ebx
672878: e8 63 e6 f6 ff        call   0x5e0ee0
67287d: 83 f8 04              cmp    eax,0x4
672880: 0f 84 98 00 00 00     je     0x67291e
672886: 8b cb                 mov    ecx,ebx
672888: e8 53 e6 f6 ff        call   0x5e0ee0
67288d: 83 f8 05              cmp    eax,0x5
672890: 0f 84 88 00 00 00     je     0x67291e
672896: 8b cb                 mov    ecx,ebx
672898: e8 43 e6 f6 ff        call   0x5e0ee0
67289d: 83 f8 03              cmp    eax,0x3
6728a0: 74 7c                 je     0x67291e
6728a2: 8b 83 28 06 00 00     mov    eax,[ebx+0x628] ; 予約 item
6728a8: 85 c0                 test   eax,eax
6728aa: 74 1a                 je     0x6728c6
6728b1: 8b 82 d0 02 00 00     mov    eax,[edx+0x2d0] ; Actor vt+0x2D0
6728b9: ff d0                 call   eax             ; (item, 0)
6728c6: 8b 7b 5c              mov    edi,[ebx+0x5c]  ; MagicCaster
6728f4: e8 a7 ab fe ff        call   0x65d4a0
6728f9: 50                    push   eax
6728fa: 8b ce                 mov    ecx,esi         ; &[Player+0x5c]
6728fc: e8 8f 68 02 00        call   0x699190        ; ★ 詠唱実行
```

- `0x699190` は `ret 0xC`（3 引数）で、先頭 `call 0x415180(item+0xc)` が真なら状態 `[esi+8]=5` で `al=0` 返却、途中で `[esi+8]=6` を書く拒否経路もある（`6991a8` / `6991db`）。**詠唱状態機械の入口** `[確定(命令)]`（状態値の意味は本便では未確定）。
- → 詠唱キーは **「装備スロットの item を cast」**。known spell 一覧は直接見ない（F4）。

#### F1b. アイコンクリック（menu dispatch 側）

- クリックイベント `0xFE1`(`clicked`) の分岐（dump 原文）:

```
57fc27: 3d e1 0f 00 00        cmp    eax,0xfe1        ; clicked ?
57fca0: e8 4b 9c 00 00        call   0x5898f0        ; child → 親鎖上の Menu
57fca7: 8b e8                 mov    ebp,eax
57fcaa: 57                    push   edi             ; child
57fcab: 68 a8 0f 00 00        push   0xfa8           ; trait = id
57fcb0: 8b cf                 mov    ecx,edi
57fcb2: 83 c3 0c              add    ebx,0xc         ; ★ vtable + 0xC = slot3
57fcb5: e8 16 8f 00 00        call   0x588bd0        ; GetFloat(child, 0xFA8)
57fcba: e8 01 2c 40 00        call   0x9828c0        ; f2i
57fcbf: 8b 13                 mov    edx,[ebx]
57fcc1: 50                    push   eax             ; arg2 = id
57fcc2: 8b cd                 mov    ecx,ebp         ; this = Menu
57fcc4: ff d2                 call   edx             ; Menu::slot3(this, id)
```

- `HUDMainMenu` の slot3 = `0x5A68C0`（F5）。`0x5A68C0` は id 11（`hudmain_magic_cover`）で `0x5A5F60` を呼ぶ（F3）。
- `0x5A5F60` の全 body（`0x5A5F60`..`0x5A5FCD`、`ret`）で呼ぶのは `0x589b70` / `0x57a1c0` / `0x588bd0` / `0x58ceb0` / `0x57c5f0` / `0x5898f0` / `0x57de50` の 7 つ。**間接 call 0 件**、`0x699190` / `0x5E46C0` は 0 件（F6 の走査）。
- 実命令（dump 原文）:

```
5a5f74: e8 47 42 fd ff        call   0x57a1c0        ; 既開ガード（MagicMenu 0x3FE）
5a5f79: 84 c0                 test   al,al
5a5f7b: 75 4f                 jne    0x5a5fcc        ; 既に開いている → 何もしない
5a5f7d: 6a 00                 push   0x0
5a5f7f: 6a 01                 push   0x1
5a5f81: e8 6a 66 fd ff        call   0x57c5f0        ; (1, 0) = open
5a5fa5: d9 05 30 6c a4 00     fld    ds:0xa46c30     ; 3.0
5a5fb6: e8 f5 6e fe ff        call   0x58ceb0        ; SetFloat(0xFB2)=user4
5a5fbd: e8 2e 39 fe ff        call   0x5898f0
5a5fc2: 6a 0e                 push   0xe
5a5fc4: e8 87 7e fd ff        call   0x57de50        ; UI sound id 0xE
```

- `5a5f89`..`5a5fa0` では `GetFloat(0xFB2)`（user4）を `SetFloat(0xFB3)`（user5）へコピーする。

- `0x57C5F0(1,0)` の内部で **MagicMenu(0x3FE) を open** する（F4 に起動 site）。

### F2. magic アイコンの tile と `<id>`（受入 1）

| 用途 | XML 行 | 要素 | `id` |
|---|---:|---|---:|
| 表示アイコン（DDS） | `main/hud_main_menu.xml:527-528` | `<image name="hudmain_Magic_Icon">` | **6** |
| **クリック当たり** | `main/hud_main_menu.xml:547-548` | `<rect name="hudmain_magic_cover">`（`<target> &true;`） | **11** |
| 発動中エフェクトのアイコン列 | `main/hud_main_menu.xml:32-33` | `<rect name="magic_icons">` | 16 |
| 3 本リボンの cover | `main/hud_main_menu.xml:376` | `<rect name="hudmain_bars_cover">` (`<ID> 9`) | 9 |
| プレイヤーつかみ領域 | `main/hud_main_menu.xml:22-23` | `<rect name="player_grab_zone">` | 91 |

- 表示 image の id 6 は slot3 の分岐に現れない。クリックを受けるのは `target=true` の cover（id 11）だけ `[確定(XML)]`＋`[確定(命令)]`（F3 の cmp 集合）。
- `hudmain_Magic_Icon` は `<user2> &true;`（comment `can cast`）で alpha を 128/255 に切替（`:534-546`）。**見た目の淡色化だけ**でクリック判定には使われない。
- `hudmain_magic_empty`（`:289`）は magic バーの空リボン画像で、id を持たない（クリック対象ではない）。
- `user4`=現在モード / `user5`=前モード（1=stats, 2=inventory, 3=magic, 4=map、`:14-15`）。F1b の handler が `user4=3.0` を書くのはこの値。

### F3. `HUDMainMenu` slot3 `0x5A68C0` の分岐と飛び先（受入 2）

- 前置ゲート: `push 0xfb1; call 0x589390`（locus 鎖末端 tile を返す。この関数は引数を消費しない `ret`）→ `call 0x588bd0`（`ret 4` で直前の `0xFB1` を trait として読み、**user3** を float で返す）→ `fcomp ds:0xa2faa8`（**0.0**）→ `jp 0x5a6937`（等しくないと即 return）。
- XML のコメント（`:13`）は user3 を **1=explore / 0=menu mode** と定義する。したがって命令上のクリック成立条件は「**menu mode（user3 == 0.0）**」`[部分確定]`（user3 を書く C++ site は未読）。

```
5a68df: 68 b1 0f 00 00        push   0xfb1
5a68e6: e8 a5 2a fe ff        call   0x589390
5a68ed: e8 de 22 fe ff        call   0x588bd0
5a68f2: d8 1d a8 fa a2 00     fcomp  DWORD PTR ds:0xa2faa8   ; 0.0
5a68fa: f6 c4 44              test   ah,0x44
5a68fd: 7a 38                 jp     0x5a6937
```

- 分岐（dump の cmp は 4 本だけ。走査は F6）:

| id | 飛び先 | 効果 |
|---:|---|---|
| 9 | `0x5A5E80` | `0x57A480` → StatsMenu(0x3EB) |
| 10 | `0x5A5EF0` | `0x57C7C0` → InventoryMenu(0x3EA) |
| **11** | **`0x5A5F60`** | **`0x57C5F0` → MagicMenu(0x3FE)** |
| 12 | `0x5A5FD0` | `0x57C420` → MapMenu(0x3FF) |
| その他 | `0x5A6937`（return） | 何もしない |

### F4. known spell 0 件時の分岐（受入 4）

**結論: クリックは「開く」。0 件でも MagicMenu は空で開き、メッセージも詠唱失敗も出さない。詠唱キー側は装備 item が無ければ「無言で何もしない」。**

- 起動 site（クリック経路）:
  - `0x57C5F0` は class id 4 種（`0x3EB`/`0x3EA`/`0x3FE`/`0x3FF`）を `0x589B70` で引き、`0x5790E0(0x3FE, flags)` の可否を見た後、
  - `57c75a: mov ecx,esi`（esi = 0x3FE tile）/ `57c75c: call 0x5898f0` / `57c763: e8 28 7c 00 00 call 0x584390` で **MagicMenu を open** `[確定(命令)]`
  - `0x584390` は `[menu+0x24]=8` を書いて `0x584300` → `0x583C30` へ（open フラグ）`[確定(命令)]`
- この 2 関数（`0x5A5F60`, `0x57C5F0`）に **spell 数を見る call は無い**。出現する比較は「UI 系オブジェクト非 null」「`GetFloat([+0x68],0xFAE)==2.0`（`0xA379B4`=2.0）」「MagicMenu tile の非 null」だけ。既開判定 `GetFloat(0xFA1)!=1.0` は callee `0x5790E0` 側にある。
- 一覧の再構築 `0x5B2B70`（MagicMenu 内部）は 0 件で空になるだけ:
  - call site は 4 本（`0x5B3910` / `0x5B3B45` / `0x5B3B5F` / `0x5B3C0A`）で **すべて MagicMenu 側**。クリック経路からは呼ばれない。
  - 入口ガードは (a) MagicMenu tile(0x3FE) 非 null（`5b2bc5: je 0x5b3732`）、(b) global `0xb333c4` 非 null（`5b2c4d: je 0x5b3732`）。一覧取得部（`0x5B2C45`..`0x5B2C8C`）に **件数 0 で分岐する命令は無い**（`5b2c8c: jle 0x5b2d9b` は inventory 0 件のスキップ）。
  - 供給: `5b2c5b: call 0x5e02e0` → `+0x58`（spell list）→ `5b2c71: call 0x5b27a0`（callback 走査）。0 件なら callback が 1 度も呼ばれないだけ。続く inventory は `5b2c8c: jle 0x5b2d9b` で 0 件を飛ばす。
  - 関数内の文字列 push は `"%s\%s"`(0xA3B918) / `"Icons"`(0xA3B920) / `"%s: %0.0f%%"`(0xA6C9D0) と dynamic_cast 用の型記述子 `0xB084F0` / `0xB03248` のみ。**空リスト用の文言は無い**。
- 詠唱キー側（0 件相当）: 装備 item が無いので `0x67282A: je 0x672939` に落ちる。`0x699190` に到達しないので、詠唱失敗メッセージも出ない。
- メッセージは「cast 実装内」にしかない: GMST 登録は `0x9DA080`(sMagicCastSilenced) / `0x9DA0A0`(sMagicCastInsufficientMagicka) / `0x9DA0C0`(sMagicCastInsufficientSkill) / `0x9DA0E0`(sMagicCastPowerUsed) 等。**「呪文を 1 つも覚えていない」用の GMST は存在しない**（`grep -a "no spell"` 系 0 件）。

### F5. `HUDMainMenu` が Menu 系であること（受入 5）

- ctor `0x5A6780`: `5a67a4: call 0x584640`（Menu 基底）→ `5a67ad: c7 06 e4 be a6 00 mov DWORD PTR [esi],0xa6bee4`（vtable ストア）`[確定(命令)]`
- クラス id `0x3EC` → factory `0x587D20` の case（`0x587E72`、alloc 0x94）→ `587e95: call 0x5a6780` `[確定(命令)]`
- RTTI 名 `.?AVHUDMainMenu@@` は .data の file `0x708c6c`（VA `0xB0A06C`）に存在。vtable 直前 dword `[0xA6BEE4-4] = 0xAC2388`（Complete Object Locator 参照）。
- vtable `0xA6BEE4` の dword 列（PE 直読）:

```
[0]=0x5A6AE0  [1]=0x5A55F0  [2]=0x5A5890  [3]=0x5A68C0  [4]=0x60CF60
[5]=0x60CF60  [6]=0x890B90  [7]=0x890B90  [8]=0x5A6940  [9]=0x60CF60
[10]=0x60CF60 [11]=0x5A6DE0
```

- slot3（`+0xC`）= click、slot4/5（`+0x10`/`+0x14`）= `0x60CF60`（`ret 0x8` の no-op）。実際に `0xFE1`(clicked) が slot3 を、`0xFDD`(mouseover) が slot5 を呼ぶ（F1b と `57fae1..57fb1f` の `add ebx,0x14`）。→ HUD は **hover では何も起きず、click だけ slot3 に落ちる**。

### F6. 0 件主張の裏取り（2 手段）

exe 絶対 dword 検索（`struct.pack('<I', addr)`）と dump grep の両方で確認した。

```text
$ python3 - <<'PY'
import struct
d=open('/home/hirokikogarumai/zword/samples/Oblivion.exe','rb').read()
base=0x400000
secs=[('.text',0x1000,0x626c39,0x400,0x626e00),
      ('.rdata',0x628000,0xd98d2,0x627200,0xd9a00),
      ('.data',0x702000,0xa9c1c,0x700c00,0x30c00)]
def va_of(off):
    for n,va,vs,ra,rs in secs:
        if ra<=off<ra+rs-1: return base+va+(off-ra),n
targets=[0x5A68C0,0x5A5F60,0x57C5F0,0x699190,0x5E46C0]
for t in targets:                       # 絶対 dword
    pat=struct.pack('<I',t); hits=[]; i=0
    while True:
        i=d.find(pat,i)
        if i<0: break
        hits.append(va_of(i)); i+=1
    print('ABS',hex(t),len(hits),[(hex(a),s) for a,s in hits[:8]])
ra,rs=0x400,0x626e00                   # E8 rel32 call
for t in targets:
    sites=[]
    for off in range(ra,ra+rs-5):
        if d[off]==0xE8:
            rel=struct.unpack_from('<i',d,off+1)[0]
            va=base+0x1000+(off-ra)
            if (va+5+rel)&0xffffffff==t: sites.append(hex(va))
    print('CALL',hex(t),len(sites),sites[:20])
PY
```

出力（原文）:

```text
ABS 0x5a68c0 1 [('0xa6bef0', '.rdata')]
ABS 0x5a5f60 0 []
ABS 0x57c5f0 0 []
ABS 0x699190 0 []
ABS 0x5e46c0 4 [('0xa6e348','.rdata'),('0xa6ff70','.rdata'),('0xa713c8','.rdata'),('0xa73ce0','.rdata')]
CALL 0x5a5f60 4 ['0x583a81','0x5a6924','0x5ac414','0x5bc1c5']
CALL 0x57c5f0 3 ['0x57cb9d','0x57cc7d','0x5a5f81']
CALL 0x699190 13 ['0x5020d6','0x50212f','0x514942','0x5e4496','0x601439','0x6033f2','0x6174c2','0x62b3f3','0x62b539','0x634fae','0x64ae06','0x64d786','0x6728fc']
CALL 0x5e46c0 0 []
```

- `0x5A68C0` の絶対 dword は **1 個だけ**（`0xA6BEF0` = `0xA6BEE4+0xC` = slot3）。他は相対 call なので 0。
- `0x699190` の direct call は 13 本。**`0x5A5F60`〜`0x5A5FCD` と `0x57C5F0`〜`0x57C7B9` の範囲に 1 本も無い**（`0x6728FC` は詠唱キー側）。
- `0x5E46C0`（Actor::Cast）は direct call 0、絶対 dword 4 個はすべて .rdata の vtable スロット（`0xA6E348` ほか。Actor vtable の `+0x2D4` = `0x5E46C0` は `s57_magic.md` / `s57_section.md` で確定済み）。
- dump grep 側:
  - `grep -n "a2fa2c" objdump_text.txt` → `8ad80f`（`mov [ecx+0xc],0xa2fa2c`、別構造体 `0xA97C88` への name 書き込みでキー入力とは無関係）と `9f6207`（`push 0xa2fa2c`、GMST 登録）の 2 件のみ。
  - `sed -n '<0x5A68C0 の行>,+52p' | grep "cmp"` → `cmp eax,0x9 / 0xa / 0xb / 0xc` の 4 本だけ（他 id の cmp は無い）。
  - `grep -n "call   0x699190"` → 13 件（上と一致）。

---

## 判定

- 条件1（受入 3: 詠唱キーとクリックを別々に）: **PASS**。詠唱キー = action 7（既定 `0x2E`=C）→ `0x403520` → `0x6728FC call 0x699190`（`[確定(命令)]`）。クリック = `0xFE1` → slot3 `0x5A68C0` → id 11 → `0x5A5F60` → `0x57C5F0` → `0x584390`（MagicMenu open）。クリック側に cast 呼び出し 0 件（`[確定(アドレス)(negative)]`）。
- 条件2（受入 1: tile と id）: **PASS**。表示 `hudmain_Magic_Icon` id 6（`:527-528`）、クリック `hudmain_magic_cover` id 11（`:547-548`、`target=true`）。
- 条件3（受入 2: slot3 の分岐と飛び先）: **PASS**。`0x5A68C0` は id 9/10/11/12 の 4 分岐、id 11 → `0x5A5F60`。前置は `GetFloat(locus,0xFB1)==0.0`（`[確定(命令)]`）。
- 条件4（受入 4: 0 件時）: **PASS（開く）**。起動 site は `0x5A5F81 call 0x57C5F0` → `0x57C763 call 0x584390`。spell 数ゲート無し、一覧 0 件で空、メッセージ無し。詠唱キー側は装備なしで `0x67282A je 0x672939`（無言）。
- 条件5（受入 5: Menu 系）: **PASS**。ctor `0x5A6780` が `call 0x584640` 後に vtable `0xA6BEE4` をストア、slot3 = `0x5A68C0`、RTTI `.?AVHUDMainMenu@@` 存在。

---

## 陰性対照

1. **同じ XML の別 cover は別ハンドラ・別メニュー**: `hudmain_weapon_cover` id 10（`:514`）→ `0x5A5EF0` → `0x57C7C0` の `0x5790E0(0x3EA)`（`57c86c: push 0x3ea`）→ InventoryMenu。magic の `0x5A5F60`/`0x3FE` とは別 `[確定(命令)]`。
2. **同 XML の別 tile が slot3 に無い**: `player_grab_zone` id 91（`:22-23`）は slot3 の cmp 集合（9/10/11/12）に無い。別スロット **slot8 `0x5A6940` が `cmp DWORD PTR [esp+0xc],0x5b`**（0x5B=91）を比較する `[確定(命令)]`（どのイベントが slot8 を呼ぶかは未確定）。
3. **クリックと hover の分離**: HUD の mouseover 経路（`0xFDD`、`57fae1..57fb1f`）は `[vtable+0x14]`（slot5）を呼ぶが、slot5 = `0x60CF60`（stub）。click（`0xFE1`）だけが slot3 に落ちる `[確定(命令)]`。
4. **cast 経路との非共有**: `0x699190` の call 13 本に `0x5A5F60`/`0x57C5F0` は含まれない（F6）。逆に詠唱キー `0x6728FC` は `0x5A5F60` を呼ばない。
5. **0 件用メッセージの不存在**: `grep -a` で `"no spell"` / `"No spell"` / `"spells to cast"` / `"no spells"` = 0 件。GMST 登録列（`0x9DA080`..`0x9DA160`）にも該当名なし。空リスト用文言の追加は原作に無い。

---

## 未確認

- `0x589390` が返す「locus 鎖末端」が HUDMainMenu のどの tile か（`<locus> &true;` の解決結果）。user3 を 0.0 に書く C++ site も未読。
- `0x582160()` の戻り `[+0x1c]` / `[+0x68]` と `GetFloat([+0x68],0xFAE)==2.0` の意味（共通 open ゲートの対象オブジェクト名）。
- `0x57A1C0`（既開ガード）の完全な条件（`0x3FE` tile の `0xFA1 != 1.0` と UI 系ゲート）。「既に開いている → 何もしない」までを実読。
- `0x5B2B70` の全経路（本便は先頭ガードと一覧取得 `0x5B2C45..0x5B2C8C` を実読。以降の行生成・スクロールは未読）。
- known spell 0 件時の **実機挙動**（空メニューの見た目・タブ表示）。また文言が ESM/strings 側に無いことは未確認（exe 内 0 件のみ確認）。
- `0x5A5F60` の他の呼び出し元（`0x583A81` の class id 分岐、`0x5AC414`、`0x5BC1C5`）がどの画面遷移か（本裁定は slot3 経由のクリックのみ）。

---

## 次

- #251 実装判断: port の `MAG`（`CastSpellButton`）は原作では「MagicMenu を開く」ボタン。詠唱は Cast キーに分離する（アイコンクリックに cast を足さない）。
- HUD のクリック id は cover の **11** を使う（表示 image の 6 ではない）。`target=true` の有無で判定する。
- known spell 0 件は「空のメニューが開く」を再現し、空リスト用メッセージを port が独自追加しない。詠唱キーは装備なしで無言 no-op。
- 追加 RE 不要。`0x57A1C0` の完全条件と `0x582160` の対象名が必要になったら別チケット。

---

## 来歴

- ユーザー指示（レーン AD・#251、read-only）。C++ = `D:\re\objdump_text.txt`（md5 固定）実読＋`Oblivion.exe` PE 直読（vtable `0xA6BEE4`、`0x4039BD` 既定キー表、RTTI 文字列、絶対 dword / rel32 call 走査）。XML = `main/hud_main_menu.xml`。`app/`・`rust/`・`tools/` 非接触。
