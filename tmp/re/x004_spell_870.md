# v_spell_870 — #246 HUD magic アイコンの機能確定 ＋ 原作 MagicMenu（SpellSelect）仕様

- 目的: (1) HUD magic アイコンのクリックと詠唱キー（既定 C）を別々に読み、機能を確定する（ゲート）。(2) `hud_main_menu.xml` の magic tile と id。(3) その id を `HUDMainMenu` slot3 で引いた分岐と飛び先。(4) known spell 0 件時の分岐。(5) 原作 SpellSelect 相当（`MagicMenu`）の menu id・XML・item 供給元・フィルタ有無・cast 呼び先。
- 手段: `Oblivion.exe` 1.2.0.416 md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（read-only）＋ objdump `/tmp/opencode/objdump_text.txt`（md5 `e32d8669108dab85c334ce1a8d6f9f7c`、再生成なし）＋ 同 exe の PE 直読（vtable / .data）＋ XML `tools/BSAFileExtractor/extracted/menus/`。probe `/tmp/opencode/v/`（`pe.py`/`pe2.py`/`findstr.py`）。`app/`・`rust/`・`tools/` 非接触、読み取り専用。
- 採番: 台帳の最後 v800 + 70 = **870**（`v_spell_870.md`）。

---

## 前提訂正（本文）

**「HUD は `TileMenu` ではない」という従来前提は誤り。** HUD は `HUDMainMenu` で `Tile → TileMenu → Menu` の系譜に載り、`[vtable+0xC]` の click dispatch は他メニューと共通である。実測: `HUDMainMenu` vtable `0xA6BEE4` の dword 列は `[0]=0x5A6AE0, [1]=0x5A55F0, [2]=0x5A5890, [3]=0x5A68C0` で、`+0xC`（index 3）に click ハンドラ `0x5A68C0` を持つ。`+0x10`（index 4）は `0x60CF60`（`ret 8` の no-op）。`0x5898F0` の親鎖が返す `Menu` オブジェクトに対する `[vtable+0xC](menu, id)` が共通経路（v791/v792）で、HUD もこの系で追える。

---

## 事実

### F1. ゲート — 詠唱キーとアイコンクリックは別物（先に確定）

**1 行: 詠唱キー（action 7 = `sUActnCast`、既定 C）は「準備済み magic item を詠唱する」入力で、HUD magic アイコンのクリックは「MagicMenu（呪文選択メニュー）を開く」だけで詠唱しない。**

#### F1a. 詠唱キーの同定（action 7 = Cast、既定キー = C）

- action 7 の名前は `sUActnCast`、表示名は `Cast`。GMST 初期化列 `0x9F6040` 帯:
  - `9f6205: c7 44 24 14 07 00 00 00  mov DWORD PTR [esp+0x14],0x7`
  - `9f6207: 68 2c fa a2 00           push 0xa2fa2c        ; "Cast"`
  - `9f620c: 68 dc 27 a6 00           push 0xa627dc        ; "sUActnCast"`
  - `9f6213: e8 58 38 a2 ff           call 0x419a70        ; GameSetting 構築` → `[確定(命令)]`
- 既定キーボード表（device 0）: `0x4039BD` から 29 byte を書き、index 7 が `0x2E`:
  - `4039e7: c6 81 85 1b 00 00 2e     mov BYTE PTR [ecx+0x1b85],0x2e`（base `+0x1b7e` + 7）`[確定(命令)]`
  - `0x2E` = DirectInput scan code の **C**。前後も既知既定（idx0 `0x11`=W/Forward、idx1 `0x1F`=S/Back、idx8 `0x21`=F/Ready Item、idx9 `0x1D`=LCtrl/Crouch、idx10 `0x2A`=LShift/Run、idx11 `0x3A`=CapsLock/Always Run）と整合。
- よって「既定 C」は exe 内で **action 7 の既定キー = 0x2E** として確認できる（ユーザー前提と一致）`[確定(命令)]`。

#### F1b. 詠唱キーのハンドラ（player 入力更新 `0x671620`）

- `0x671620` は先頭で InputManager `[0xB33398]` を読み、`[+0x20]` の device 表を使う player 入力更新関数。
- Cast 押下判定:
  - `672845: 6a 01        push 0x1`
  - `672847: 6a 07        push 0x7`（action index 7 = Cast）
  - `672849: 8b cf        mov ecx,edi`（InputManager）
  - `67284b: e8 d0 0c d9 ff call 0x403520` ← `0x403520(mgr, action, flags)` = 3 device の binding を合算する状態取得
  - `672850: 85 c0        test eax,eax` / `672852: 75 12 jne 0x672866`（押下時）/ `0x672854-0x672860` は release 側の同型判定
- 詠唱可能ゲートと詠唱状態:
  - `672830: 8b 4b 58           mov ecx,[ebx+0x58]`（MagicCaster）
  - `672835: 8b 82 dc 02 00 00  mov eax,[edx+0x2dc]`
  - `67283b: ff d0              call eax` → `al==0` なら `0x672939` へ（詠唱しない）
  - `0x672866-0x6728A0` で `0x5E0EE0`（MagicCaster の詠唱状態）を 4 回読み、`2 / 4 / 5 / 3` のいずれかなら `0x67291E`（何もしない）
- 詠唱の実呼び先（2 系統）:
  1. 予約 item `[Player+0x628]` が非 0 のとき: `6728A2: 8b 83 28 06 00 00 mov eax,[ebx+0x628]` → `6728B1: 8b 82 d0 02 00 00 mov eax,[edx+0x2d0]` → `6728B9: ff d0 call eax`（Actor vt+0x2D0、`(item,0)`）`[確定(命令)]`
  2. それ以外: `6728F4: e8 a7 ab fe ff call 0x65d4a0`（`[Player+0x624]` を返す。null 時は `0x41B870()+0x18`）→ `6728FC: e8 8f 68 02 00 call 0x699190`（`ecx=[Player+0x5C]` = MagicCaster、`(item,0,0)`）`[確定(命令)]`

→ 詠唱キーは **「準備スロットの magic item を cast する」入力**。

#### F1c. アイコンクリックのハンドラ（cast を呼ばない）

- `hudmain_magic_cover` の id 11 → `HUDMainMenu` slot3 `0x5A68C0` → `0x5A5F60`（F3）。
- `0x5A5F60` から呼ばれる関数は `0x57A1C0`（既開ガード）/ `0x588BD0` / `0x58CEB0` / `0x5898F0` / `0x589B70` / `0x57C5F0`（MagicMenu を開く）/ `0x57DE50`（sound 0xE）。**indirect call 0 件**、`0x699190`・`0x5E46C0`・`vt+0x2D4` は 0 件 `[確定(命令)(negative)]`。
- `0x57C5F0`（MagicMenu を開く関数）の call 列にも cast は無い（F3 参照）。

### F2. `hud_main_menu.xml` の magic tile と id

| 用途 | XML 行 | 要素 | `id` | 備考 |
|---|---:|---|---:|---|
| 見た目のアイコン | `main/hud_main_menu.xml:527-528` | `<image name="hudmain_Magic_Icon">` | **6** | `Menus\Icons\icon_hud_default_magic.dds`、63×63、`<user2> &true;`（can cast = alpha 用） |
| クリック対象（cover） | `main/hud_main_menu.xml:547-548` | `<rect name="hudmain_magic_cover">` | **11** | `<target> &true; </target>`、72×80、alpha 0 |

- click dispatch が使うのは **`target=true` の cover rect の id 11**。見た目 image の id 6 は slot3 の分岐（9/10/11/12）に現れない。`[確定(XML)]`＋`[確定(命令)]`（F3 の `cmp eax,0xb`）。

### F3. `HUDMainMenu` slot3 `0x5A68C0` の分岐と飛び先

- `0x5A68C0` の先頭で `HUDMainMenu` tile（`0x589B70(0x3EC)`）と `Menu`（`0x5898F0`）の非 null を確認し、`GetFloat(locus(tile), 0xFB1)`（= **user3**）を定数 `0xA2FAA8`（= `0.0`）と比較。**等しくないと即 return**（`5A68F2: fcomp ds:0xa2faa8` / `5A68FA: test ah,0x44` / `5A68FD: jp 0x5A6937`）`[確定(命令)]`。
- 次に第 2 引数（= click された tile の id）で 4 分岐:

| id | 飛び先 | 効果（要約） |
|---:|---|---|
| 9 | `0x5A5E80` | HUD user4=1（stats モード）、`0x57A480`（StatsMenu 0x3EB を開く） |
| 10 | `0x5A5EF0` | HUD user4=2（inventory モード）、`0x57C7C0`（InventoryMenu 0x3EA を開く） |
| **11** | **`0x5A5F60`** | **HUD user4=3（magic モード）、`0x57C5F0`（MagicMenu 0x3FE を開く）** |
| 12 | `0x5A5FD0` | HUD user4=4（map モード）、`0x57C420`（MapMenu 0x3FF を開く） |
| その他 | `0x5A6937` | 何もしない（return） |

- `0x5A5F60` の実体（`[確定(命令)]`）:
  - `5A5F74: e8 47 42 fd ff call 0x57a1c0` → `al!=0` なら return（既に開いている等のガード）
  - `5A5F7D: 6a 00 / 6a 01 / call 0x57c5f0`
  - `5A5F89-5A5FA0`: `GetFloat(0xFB2)`（user4）を `SetFloat(0xFB3)`（user5 = last mode）へコピー
  - `5A5FA5: d9 05 30 6c a4 00 fld ds:0xa46c30`（= `3.0`）→ `SetFloat(0xFB2)`（user4 = magic）
  - `5A5FBB: mov ecx,esi / call 0x5898f0` → `5A5FC2: push 0xe / call 0x57de50`（sound 0xE）
- `0x57C5F0` の実体（`[確定(命令)]`）: stats(0x3EB)・inventory(0x3EA)・map(0x3FF) の tile を `0x584740`（close, `[menu+0x24]=2`）で閉じ、MagicMenu tile(0x3FE) を `0x584390`（open, `[menu+0x24]=8`）で開く。`0x57C69C: push 0x3fe / call 0x5790e0`、`0x57C70A: fld ds:0xa68c08`（= `1022.0`）→ `[Player+0x1771]`。`0x57C7**` の `0x5B3E90` は MagicPopupMenu(0x400) を閉じる。

→ **id 11 の飛び先は `0x5A5F60` → MagicMenu（window 1022）を開く。** 詠唱はしない。

### F4. known spell 0 件時の分岐

- **開く（無言）。メッセージも詠唱失敗も出さない。** 根拠:
  - `0x5A5F60` / `0x57C5F0` の call 列に spell 数・known spell 数を見る関数は無い（F1c/F3 の call 列）。
  - MagicMenu の一覧再構築 `0x5B2B70` は、player の spell list を `0x5E02E0(player,0)+0x58` から取り（`5B2C5B`）、`0x5B27A0(callback 0x5B2430)` で走査、続いて inventory を `0x4D8950(player,0)` / `0x4D88F0(player,i,0)` で走査して追加する。0 件なら 1 件も追加されないだけで、早期 return も message も無い `[確定(命令)]`。
  - この関数が参照する文字列は `%s\%s` / `Icons` / `%i %s%s %s` のみで、空リスト用の文言は無い。`0x5B3990`（slot3）側には `"Spell item index did was not in saved list."`（保存リスト不整合時）があるだけ `[確定(命令)]`。
- 参考（別経路）: 詠唱キー側で準備 spell が無い場合は `MagicCaster vt+0x2DC` が `al=0` を返して `0x672939` へ落ち、**無言で何もしない**（`0x67283B: call eax; 67283D: test al,al; 67283F: je 0x672939`）`[確定(命令)]`。

### F5. 原作 SpellSelect 相当 = `MagicMenu`（4 点）

| # | 項目 | 実測 |
|---:|---|---|
| 1 | menu id | **1022（0x3FE）**。`0x5B1F60: b8 fe 03 00 00 mov eax,0x3fe; ret`。v544 の窓 ID 表でも 1022=`MagicMenu` `[確定(命令)]` |
| 2 | layout XML | **`menus/main/magic_menu.xml`**（`<menu name="MagicMenu">`、`<class> &MagicMenu; </class>`、1150 行）。`HUDMainMenu` の XML ではない `[確定(XML)]` |
| 3 | item 供給元 | **player の known spell list（spellbook）＋ inventory の scroll 枠**。equipped（`[Player+0x624]`）は一覧の供給元ではなく「装備中」表示の比較用（`0x5B30CE: call 0x65d4a0` / `0x5B3C62`）。供給は `0x5B2B70` が `0x5E02E0(player,0)+0x58`（MagicCaster の spell list ＝ known spells）を `0x5B27A0` で走査し、callback `0x5B2430` が item の `vt+0x18` type で分類（type 2→`'A'` greater power、3→`'B'` lesser power、0/5/6→`'C'`、それ以外→`'D'`）。続いて `0x4D8950(player,0)` / `0x4D88F0(player,i,0)` で inventory を走査して scroll 枠へ追加（XML `magic_scrolls_header` / user4 と対応）。`[確定(命令)]` |
| 4 | `0x548030` 系フィルタ | **無し（negative）**。`0x548030` は magnitude/duration/area と school 係数から cost を出す式（`fild [esp+4]` / `fmul ds:0xb37d98` / `call 0x985b70` / `fmul` 2 回 / `ret`）で、caller は `0x663CF5` の 1 件のみ。`0x5B2B70` 内の `call 0x548030` は **0 件**。一覧供給に cost フィルタは入らない `[確定(命令)(negative)]` |
| 5 | cast 呼び先 | **メニュー自身は cast しない**。item click（slot3 `0x5B3990`）は `0x664700(player,item)` で `[Player+0x624]` に equip（`0x664717: mov ecx,[esi+0x624]` / `0x66473A: mov [esi+0x624],edi`）、装備替え前に `0x664850(player,0)` で `[Player+0x628]` を clear。quickkey 割当は `0x5C25C0`（QuickKeysMenu 0x416）。cast の実体は F1b の `0x699190`（Cast キー経由）`[確定(命令)]` |

---

## 判定

- 条件1（ゲート: 詠唱キーとアイコンクリックの分離）: **PASS**。詠唱キー = action 7（既定 C=0x2E）→ `0x699190` / Actor vt+0x2D0。アイコンクリック = id 11 → `0x5A5F60` → MagicMenu を開く（cast 呼び出し 0 件）。
- 条件2（magic tile と id）: **PASS**。image id **6**（`hud_main_menu.xml:527-528`）、click cover id **11**（`:547-548`、`target=true`）。
- 条件3（slot3 の分岐と飛び先）: **PASS**。`0x5A68C0` は id 9/10/11/12 の 4 分岐、id 11 → `0x5A5F60`。user3(0xFB1)==0.0 の前置ゲートあり。
- 条件4（known spell 0 件）: **PASS（開く）**。spell 数ゲート無し、一覧 0 件で無言。
- 条件5（SpellSelect 4 点）: **PASS**。1022 / `main/magic_menu.xml` / known spell＋scroll / `0x548030` フィルタ無し / menu は equip のみで cast は `0x699190`（Cast キー）。

---

## 陰性対照

- **id 分岐の実在**: 同じ `0x5A68C0` で id 9→`0x5A5E80`（StatsMenu 0x3EB）、10→`0x5A5EF0`（InventoryMenu 0x3EA）、12→`0x5A5FD0`（MapMenu 0x3FF）と別メニューへ飛ぶ。id 11 だけが MagicMenu。`0x57A480` は `push 0x3eb` / `0x57C420` は `push 0x3ff` / `0x57C7C0` は `push 0x3ea` / `0x57C5F0` は `push 0x3fe` をそれぞれ `0x5790e0` へ渡す（各 1 件ずつ実読）。→ 「id 11 = magic」は他分岐との差分で裏取り。
- **「アイコンクリックが cast する」の否定**: `0x5A5F60` の indirect call = 0、`0x57C5F0` の indirect call = 0、両者の E8 call 列に `0x699190` / `0x5E46C0` は 0 件。逆に Cast キー経路 `0x6728FC` は `0x699190` を直接 call。→ 同一機能の取り違えを否定。
- **`0x548030` フィルタの否定**: `0x548030` の call は `0x663CF5` の 1 件のみ（grep 全 `call 0x548030` = 1）。`0x5B2B70`（一覧再構築）内は 0 件。→ 「供給時に 0x548030 系で濾す」を否定。
- **XML の二重 id の否定**: `hudmain_Magic_Icon` id 6 と `hudmain_magic_cover` id 11 は別要素で、`target=true` は cover のみ。slot3 の `cmp eax,0xb` が cover 側だけを拾うことを命令で確認（id 6 は分岐に無い）。

---

## 未確認

- `MagicCaster vt+0x2DC`（`0x672835` で呼ぶ述語）の正確な関数名。挙動は「0 なら詠唱しない」まで確認。
- inventory 走査 `0x4D8950` / `0x4D88F0` が厳密にどの form type（scroll / staff 等）を拾うか。`0x9832E6` の dynamic_cast 先クラス（`0xB084F0`/`0xB03248`）は未同定。
- `HUDMainMenu` の `user3`（0xFB1）が実ゲームでいつ 0 になるか（コード上の click 前置は `==0.0` 必須と確認。explore 中の実入力可否は実機未確認）。
- `hudmain_Magic_Icon` の `user2`（can cast）を書く C++ site。XML 既定は `&true;`、alpha を 128/255 で切り替えるだけ。
- MagicMenu の一覧 entry がもつ cost 表示値の算出元（`0x4851B0` / `0x488DF0` 系）と `0x548030` の関係。

---

## 次

- #246 の実装判断: 原作 HUD magic アイコンは **メニューを開くボタン**。port の `MAG`（`CastSpellButton`）が呪文選択パネルを開く挙動は原作の機能と一致する。詠唱は別入力（Cast キー → 0x699190）として分離する。
- port 側に「アイコンクリックで cast」を足さない（原作に無い）。
- known spell 0 件は「メニューは開くが空」を再現する。空リスト用メッセージを port が独自追加しない。
- 追加 RE 不要。`MagicCaster vt+0x2DC` の名前が必要になったら別チケット。

---

## 来歴

- ユーザー指示 2026-12-10（RE 並行レーン V、#246）。C++ = objdump 実読（`0x5A68C0` / `0x5A5F60` / `0x57C5F0` / `0x672845` / `0x403520` / `0x4039BD` / `0x5B2B70` / `0x5B3990` / `0x699190` / `0x664700` / `0x664850`）＋ exe PE 直読（vtable `0xA6BEE4`/`0xA6C974`、`.data` GMST 列、`0x4039BD` 既定キー表）。XML = `main/hud_main_menu.xml` / `main/magic_menu.xml`。`app/` 非接触・読み取り専用。採番 870（台帳最後 v800 + 70）。
