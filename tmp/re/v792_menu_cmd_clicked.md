id: v792
title: v792 — メニュー cmd テーブルと `clicked` ゲート（v791 の続き）
claim: 1. **BookMenu** 0x595FC0(this, id): if(id==0x1F) call 0x595F30; else if(id==0x20){…; call 0x595F30}; else ret。→ **id で分岐**（ページ送り等）。[確定(命令)]
status: confirmed
kind: 確定
targets: 0x60CF60, 0x5898F0, 0x3E9, 0x587d20, 0x588794, 0x41B, 0x591C50, 0x587b20, 0x5900D0, 0xA6AF14, 0xFA8, 0xFE1
evidence: 確定(命令), 確定(XML)
created: 2026-12-09
split: none
claims:
  - {target: 0xFA8, status: hypothesis, text: "- 目的: v791 で「ボタン発火 = `id`(0xFA8) → メニュー cmd テーブル（vtable `+0xC`/`+0x10`）」と分かった経路の実体（`0x5898F0` の戻り・テーブル中身・`+0x10` の別経路）を確定し、XML の `clicked` ゲートの向きを断定する。"}
  - {target: 0x5898F0, status: hypothesis, text: "## 1. `0x5898F0` の戻り `ebp` のクラス"}
  - {target: 0x5898F0, status: hypothesis, text: "- `0x5898F0(child)`: `[node+0x10]`（親鎖）を辿り、**`vt[+0xC]() == 0x389`** のノードを見つけ、その **`[node+0x44]`** を返す（`0x589922 mov eax,[esi+0x44]`）。"}
  - {target: 0x389, status: hypothesis, text: "- `0x389` = 名 `\"menu\"`（`0xA6A994`、登録 `0x58A379`）＝ **TileMenu**（RTTI `.?AVTileMenu@@`、vtable `0xA6AF14`、getType `0x5900D0`、factory `0x590130`）。"}
  - {target: 0x44, status: hypothesis, text: "- **`[TileMenu+0x44]` = `Menu` オブジェクト**。設定元は TileMenu の `SetTrait`（vtable slot5 `+0x14` = `0x591C50`）:"}
  - {target: 0x4, status: hypothesis, text: "591c50: cmp [esp+0x4],0xfa2        ; trait == class (0xFA2) ?"}
  - {target: 0x9828c0, status: hypothesis, text: "591c62: call 0x9828c0              ; f2i(class id)"}
  - {target: 0x587b20, status: hypothesis, text: "591c6c: call 0x587b20              ; ★ v795 訂正: find ではない（bool 1 個の lazy-init）"}
  - {target: 0x587d20, status: hypothesis, text: "591c76: call 0x587d20              ; create menu (factory)"}
  - {target: 0x44, status: hypothesis, text: "591c7d: mov DWORD PTR [esi+0x44],eax   ; ★ [TileMenu+0x44] = Menu"}
  - {target: 0xFA2, status: hypothesis, text: "- → **`ebp` のクラス = TileMenu の `class`(0xFA2) が指す `Menu` サブクラス**。基底 RTTI は `.?AVMenu@@`（vtable `0xA696DC`）、実体は `.?AVBookMenu@@` / `.?AVStatsMenu@@` 等（47 種、§2）。"}
  - {target: 0x591B70, status: hypothesis, text: "- TileMenu の field: ctor `0x591B70` が `[+0x44]` を「vtable 付きメニュー」として読む（`[[+0x44]+0x34]()`、`0x584880([+0x44], tile)`）。factory `0x590130` は `[+0x44]=0` 初期化のみ（後で `0x591C50` が設定）。"}
  - {target: 0x587D20, status: hypothesis, text: "### 2.1 class id → `Menu` ctor（`0x587D20` の jump table、51 件）"}
  - {target: 0x587D20, status: hypothesis, text: "- `0x587D20(classid)`: `eax=classid−0x3E9`; `>0x32` → default `0x588794`（\"Unknown menu class\"）; それ以外 `jmp [eax*4+0x5887B8]`。"}
  - {target: 0x3E9, status: hypothesis, text: "- テーブル（class id `0x3E9`..`0x41B` = 1001..1051、51 件）:"}
  - {target: 0x3E9, status: hypothesis, text: "| 0x3E9 | 0x587D59 | | 0x3F9 | 0x58810F | | 0x409 | **0x588794(default)** |"}
  - {target: 0x3EA, status: hypothesis, text: "| 0x3EA | 0x587E01 | | 0x3FA | 0x58817D | | 0x40A | 0x58841D |"}
  - {target: 0x3EB, status: hypothesis, text: "| 0x3EB | 0x587E38 | | 0x3FB | 0x588146 | | 0x40B | 0x588491 |"}
  - {target: 0x3EC, status: hypothesis, text: "| 0x3EC | 0x587E72 | | 0x3FC | 0x5881B7 | | 0x40C | 0x588457 |"}
  - {target: 0x3ED, status: hypothesis, text: "| 0x3ED | 0x587EAC | | 0x3FD | 0x5881EE | | 0x40D | 0x5884FF |"}
  - {target: 0x3EE, status: hypothesis, text: "| 0x3EE | 0x588307 | | 0x3FE | 0x587DCA | | 0x40E | 0x58856D |"}
  - {target: 0x3EF, status: hypothesis, text: "| 0x3EF | 0x587EE3 | | 0x3FF | 0x587D90 | | 0x40F | 0x588536 |"}
  - {target: 0x3F0, status: hypothesis, text: "| 0x3F0 | 0x587F1A | | 0x400 | 0x58825F | | 0x410 | 0x58864F |"}
  - {target: 0x3F1, status: hypothesis, text: "| 0x3F1 | 0x587F51 | | 0x401 | 0x588228 | | 0x411 | 0x5885DE |"}
  - {target: 0x3F2, status: hypothesis, text: "| 0x3F2 | 0x587F8B | | 0x402 | 0x588296 | | 0x412 | 0x588615 |"}
  - {target: 0x3F3, status: hypothesis, text: "| 0x3F3 | 0x587FC2 | | 0x403 | 0x58833E | | 0x413 | 0x5885A4 |"}
  - {target: 0x3F4, status: hypothesis, text: "| 0x3F4 | 0x587FF9 | | 0x404 | 0x588375 | | 0x414 | 0x588689 |"}
  - {target: 0x3F5, status: hypothesis, text: "| 0x3F5 | 0x588030 | | 0x405 | **0x588794(default)** | | 0x415 | 0x5886C0 |"}
  - {target: 0x3F6, status: hypothesis, text: "| 0x3F6 | 0x588067 | | 0x406 | 0x5883AC | | 0x416 | 0x5886F7 |"}
  - {target: 0x3F7, status: hypothesis, text: "| 0x3F7 | 0x5880A1 | | 0x407 | **0x588794(default)** | | 0x417 | 0x58872E |"}
  - {target: 0x3F8, status: hypothesis, text: "| 0x3F8 | 0x5880D8 | | 0x408 | 0x5883E6 | | 0x418 | 0x5882CD |"}
  - {target: 0x419, status: hypothesis, text: "| | | | | | | 0x419 | 0x5884C8 |"}
  - {target: 0x41A, status: hypothesis, text: "| | | | | | | 0x41A | **0x588794(default)** |"}
  - {target: 0x41B, status: hypothesis, text: "| | | | | | | 0x41B | 0x588761 |"}
  - {target: 0x401F00, status: hypothesis, text: "- 各 target は `push <size>; call 0x401F00(alloc); mov ecx,eax; call <ctor>`。**default 4 件 = class 1029/1031/1033/1050**（\"Unknown menu class\" に落ちる＝ファクトリ未実装）。"}
  - {target: 0xC, status: hypothesis, text: "### 2.2 click の dispatch = `[Menu vtable+0xC]`（**per-menu 仮想**、フラット表ではない）"}
  - {target: 0x57F9F0, status: hypothesis, text: "- クリックハンドラ（`0x57F9F0`、`0x57FC27` を含む関数）: `ebp = 0x5898F0(child)`（=Menu）、`id = f2i(GetFloat(child, 0xFA8))`、**`call [ebp_vtable+0xC](ebp, id)`**。"}
  - {target: 0xC, status: hypothesis, text: "- **`[Menu vtable+0xC]` は class ごとに別メソッド**（フラットな id→handler 表ではない）。47 メニュー分を列挙:"}
  - {target: 0xC, status: hypothesis, text: "| Menu | vtable | slot3 `+0xC` | slot4 `+0x10` | | Menu | vtable | slot3 `+0xC` | slot4 `+0x10` |"}
  - {target: 0xA696DC, status: hypothesis, text: "| Menu | 0xA696DC | 0x60CF60 | 0x60CF60 | | MapMenu | 0xA6CC9C | 0x5BB880 | 0x5B6C90 |"}
  - {target: 0xA69FF4, status: hypothesis, text: "| ControlsMenu | 0xA69FF4 | 0x59C5E0 | 0x60CF60 | | MessageMenu | 0xA6CE5C | 0x5BCDD0 | 0x5BC770 |"}
  - {target: 0xA6A04C, status: hypothesis, text: "| TextEditMenu | 0xA6A04C | 0x5DD1B0 | 0x60CF60 | | NegotiateMenu | 0xA6CF0C | 0x5BD490 | 0x60CF60 |"}
  - {target: 0xA6A09C, status: hypothesis, text: "| VideoMenu | 0xA6A09C | 0x5DF160 | 0x5DDC60 | | OptionsMenu | 0xA6CFAC | 0x5BD880 | 0x60CF60 |"}
  - {target: 0xA6AF14, status: hypothesis, text: "| TileMenu | 0xA6AF14 | 0x5900D0 | 0x5900E0 | | PauseMenu | 0xA6D03C | 0x5BDE70 | 0x5BD9E0 |"}
  - {target: 0xA6B1B4, status: hypothesis, text: "| AlchemyMenu | 0xA6B1B4 | 0x595080 | 0x593370 | | PersuasionMenu | 0xA6D0CC | 0x5C0440 | 0x60CF60 |"}
  - {target: 0xA6B29C, status: hypothesis, text: "| AudioMenu | 0xA6B29C | 0x595790 | 0x60CF60 | | QuantityMenu | 0xA6D15C | 0x5C0820 | 0x60CF60 |"}
  - {target: 0xA6B334, status: hypothesis, text: "| BookMenu | 0xA6B334 | 0x595FC0 | 0x60CF60 | | QuickKeysMenu | 0xA6D1F4 | 0x60CF60 | 0x60CF60 |"}
  - {target: 0xA6B404, status: hypothesis, text: "| BreathMenu | 0xA6B404 | 0x60CF60 | 0x60CF60 | | RaceSexMenu | 0xA6D38C | 0x5CC200 | 0x60CF60 |"}
  - {target: 0xA6B49C, status: hypothesis, text: "| ClassMenu | 0xA6B49C | 0x596FE0 | 0x597170 | | RechargeMenu | 0xA6D45C | 0x5CFD90 | 0x5CF770 |"}
  - {target: 0xA6B574, status: hypothesis, text: "| ContainerMenu | 0xA6B574 | 0x59A400 | 0x597D00 | | RepairMenu | 0xA6D5B4 | 0x5D22C0 | 0x5D0560 |"}
  - {target: 0xA6B784, status: hypothesis, text: "| CreditsMenu | 0xA6B784 | 0x60CF60 | 0x60CF60 | | SaveMenu | 0xA6D624 | 0x5D3D20 | 0x5D3470 |"}
  - {target: 0xA6B88C, status: hypothesis, text: "| DialogMenu | 0xA6B88C | 0x59F010 | 0x59DB70 | | SigilStoneMenu | 0xA6D664 | 0x5D5470 | 0x5D4260 |"}
  - {target: 0xA6B92C, status: hypothesis, text: "| EffectSettingMenu | 0xA6B92C | 0x59FF60 | 0x60CF60 | | SkillsMenu | 0xA6D71C | 0x5D5E50 | 0x5D61D0 |"}
  - {target: 0xA6BA0C, status: hypothesis, text: "| EnchantmentMenu | 0xA6BA0C | 0x5A3160 | 0x5A1990 | | SleepWaitMenu | 0xA6D7C4 | 0x5D6A80 | 0x5D6C90 |"}
  - {target: 0xA6BD0C, status: hypothesis, text: "| GameplayMenu | 0xA6BD0C | 0x5A3860 | 0x5A3B90 | | SpellMakingMenu | 0xA6D864 | 0x5D7CA0 | 0x5D7780 |"}
  - {target: 0xA6BD9C, status: hypothesis, text: "| GenericMenu | 0xA6BD9C | 0x5A3D80 | 0x60CF60 | | SpellPurchaseMenu | 0xA6D8CC | 0x5D9890 | 0x5D8A40 |"}
  - {target: 0xA6BDF4, status: hypothesis, text: "| HUDInfoMenu | 0xA6BDF4 | 0x60CF60 | 0x60CF60 | | StatsMenu | 0xA6D9DC | 0x5DCD70 | 0x5DBBD0 |"}
  - {target: 0xA6BEE4, status: hypothesis, text: "| HUDMainMenu | 0xA6BEE4 | 0x5A68C0 | 0x60CF60 | | TrainingMenu | 0xA6DC74 | 0x5DD3E0 | 0x60CF60 |"}
  - {target: 0xA6C0DC, status: hypothesis, text: "| HUDSubtitleMenu | 0xA6C0DC | 0x60CF60 | 0x60CF60 | | VideoDisplayMenu | 0xA6DCCC | 0x5DDB70 | 0x5DDB20 |"}
  - {target: 0xA6C18C, status: hypothesis, text: "| InventoryMenu | 0xA6C18C | 0x5ABBC0 | 0x5A9C40 | | LevelUpMenu | 0xA6C264 | 0x5AC7B0 | 0x5AC630 |"}
  - {target: 0xA6C40C, status: hypothesis, text: "| LoadingMenu | 0xA6C40C | 0x60CF60 | 0x60CF60 | | LoadgameMenu | 0xA6C6BC | 0x5AEED0 | 0x5AE560 |"}
  - {target: 0xA6C73C, status: hypothesis, text: "| LockPickMenu | 0xA6C73C | 0x60CF60 | 0x60CF60 | | MagicMenu | 0xA6C974 | 0x5B3990 | 0x5B1660 |"}
  - {target: 0xA6CA54, status: hypothesis, text: "| MagicPopupMenu | 0xA6CA54 | 0x60CF60 | 0x60CF60 | | MainMenu | 0xA6CB1C | 0x5B64C0 | 0x5BD9E0 |"}
  - {target: 0xA6AF14, status: hypothesis, text: "| | | | | | TileMenu(gen) | 0xA6AF14 | 0x5900D0(getType) | 0x5900E0 |"}
  - {target: 0x60CF60, status: hypothesis, text: "- `0x60CF60` = `ret 0x8`（基底 `Menu` の no-op stub）。→ **no-op stub のメニューはクリックで何もしない**。"}
  - {target: 0x595FC0, status: hypothesis, text: "1. **BookMenu** `0x595FC0(this, id)`: `if(id==0x1F) call 0x595F30; else if(id==0x20){…; call 0x595F30}; else ret`。→ **id で分岐**（ページ送り等）。`[確定(命令)]`"}
  - {target: 0x5DCD70, status: hypothesis, text: "2. **StatsMenu** `0x5DCD70(this, arg)`: `arg` を `[arg−1]` で 0..4 にクランプし、`0x589390`（locus 鎖末端）へ `user0`(0xFAE) を書く＝**表示モード切替**。`[確定(命令)]`"}
  - {target: 0x5A3D80, status: hypothesis, text: "3. **GenericMenu** `0x5A3D80(this, arg)`: `arg>0` のとき `user0..user6`(0xFAE..0xFB4) を順次更新＝**汎用プロパティ設定**。`[確定(命令)]`"}
  - {target: 0x3E9, status: hypothesis, text: "- **訂正**: この経路は「id ごとのフラットなハンドラ表」ではなく **`Menu` サブクラスの仮想メソッド 1 本**（`id` を引数に取る）。フラットな id→ctor 表は §2.1 の**メニュー class ファクトリ**側にある（class id 0x3E9..0x41B）。"}
  - {target: 0x10, status: hypothesis, text: "## 3. `vtable+0x10` の別経路（`0x57FBF1`）"}
  - {target: 0x57FB8C, status: hypothesis, text: "- `0x57FB8C` 経路（`xdefault`(0xFF0) 分岐後）: **同じ `ebp`（=同じ `0x5898F0` の戻り）** の **vtable `+0x10`**（slot4）を `id` 付きで呼ぶ（`0x57FBF8 add edi,0x10` / `0x57FC0A call eax`）。"}
  - {target: 0xC, status: hypothesis, text: "- → **別テーブルではなく、同オブジェクト・同 vtable の別スロット**（slot3=`+0xC` = click 系 / slot4=`+0x10` = `xdefault` 系）。§2.2 表の slot4 列がそれ。"}
  - {target: 0xFE1, status: hypothesis, text: "- `clicked`(0xFE1) はエンジンが **0.0/1.0** で書く（`0x57FC80 SetFloat(0xFE1)=1` / `0x57FC92 SetFloat(0xFE1)=0`）＝ **1=押下中 / 0=非押下**。"}
  - {target: 0xFA8, status: hypothesis, text: "- **`id` → ハンドラ表**: port は「ボタンの `<id>`(0xFA8) → メニュー別ハンドラ」を実装する。**フラットな id→handler 表は無い**（メニュー class ごとの仮想 1 本 `[vtable+0xC]`）。class id(0x3E9..0x41B)→メニュー生成の表（§2.1）と、メニュー別の id 分岐（§2.2）を別物として持つ。"}
  - {target: 0x60CF60, status: hypothesis, text: "- 走査器は生存: `clicked` の直前演算子分布で `ref` 184 を検出（`onlyif`=0 は「存在しない」）。`0x60CF60`（`ret 0x8`）を stub として識別。"}
  - {target: 0x5898F0, status: hypothesis, text: "- `0x5898F0` の `[+0x44]` は §1 の `0x591C50`（唯一の設定元）と一致。factory jump table は 51 エントリ読み切り（`>0x32` の guard と整合）。"}
  - {target: 0xC, status: hypothesis, text: "- 各メニューの `[vtable+0xC]` ハンドラが扱う **全 id 集合**（本便は代表 3 件を実読。残り 44 件の id 分岐は未読）。"}
  - {target: 0x587B20, status: hypothesis, text: "- `0x587B20`(find by class id) の探索範囲（開いているメニュー表）。 **`[確定(命令)(negative)]`（2026-12-09 v795）**: `0x587B20` は「find by class id」では**ない**（引数は bool 1 個、ループも class id 比較も無し。`0xB13970`（`NiTArray<PAVTile>`）を `SetSize(0x33=51)` で遅延初期化し `0xB3A708` を返すだけ）。class id は **factory `0x587D20` が消費**。開いているメニューの class id 探索は **`0x5878B0`(bool)/`0x5877D0`(Menu*)** で、`[[0x582160()+0x68]+0x34]` の**単方向リンクリスト**を `[menu vtable+0x34]()`==classid で照合する線形走査。詳細 `tmp/re/v795_class_factory.md`。"}
  - {target: 0x5898F0, status: hypothesis, text: "- `0x5898F0` の親鎖が「末端」まで届く理由（`param[4]` 二重歩き、V144-a の残点）。"}
  - {target: 0x5898F0, status: hypothesis, text: "- ユーザー指示 2026-12-09（v791 続き）。C++ = `/tmp/opencode/objdump_text.txt` ＋ exe `.rdata`/vtable 直読（`0x5898F0`/`0x591C50`/`0x587D20`/`0x5887B8`/47 メニュー vtable）。XML = `menus/` 実測。`app/` 非接触・読み取り専用。"}
値表: claims.tsv#43567-43646, targets.tsv

# v792 — メニュー cmd テーブルと `clicked` ゲート（v791 の続き）

- 目的: v791 で「ボタン発火 = `id`(0xFA8) → メニュー cmd テーブル（vtable `+0xC`/`+0x10`）」と分かった経路の実体（`0x5898F0` の戻り・テーブル中身・`+0x10` の別経路）を確定し、XML の `clicked` ゲートの向きを断定する。
- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt` ＋ exe `zword/samples/Oblivion.exe`（同一 md5、.rdata/vtable 直読）。XML = `tools/BSAFileExtractor/extracted/menus/`。`app/` 非接触。

---

## 1. `0x5898F0` の戻り `ebp` のクラス

- `0x5898F0(child)`: `[node+0x10]`（親鎖）を辿り、**`vt[+0xC]() == 0x389`** のノードを見つけ、その **`[node+0x44]`** を返す（`0x589922 mov eax,[esi+0x44]`）。
- `0x389` = 名 `"menu"`（`0xA6A994`、登録 `0x58A379`）＝ **TileMenu**（RTTI `.?AVTileMenu@@`、vtable `0xA6AF14`、getType `0x5900D0`、factory `0x590130`）。
- **`[TileMenu+0x44]` = `Menu` オブジェクト**。設定元は TileMenu の `SetTrait`（vtable slot5 `+0x14` = `0x591C50`）:
  ```
  591c50: cmp [esp+0x4],0xfa2        ; trait == class (0xFA2) ?
  591c62: call 0x9828c0              ; f2i(class id)
  591c6c: call 0x587b20              ; ★ v795 訂正: find ではない（bool 1 個の lazy-init）
  591c76: call 0x587d20              ; create menu (factory)
  591c7d: mov DWORD PTR [esi+0x44],eax   ; ★ [TileMenu+0x44] = Menu
  ```
- → **`ebp` のクラス = TileMenu の `class`(0xFA2) が指す `Menu` サブクラス**。基底 RTTI は `.?AVMenu@@`（vtable `0xA696DC`）、実体は `.?AVBookMenu@@` / `.?AVStatsMenu@@` 等（47 種、§2）。
- TileMenu の field: ctor `0x591B70` が `[+0x44]` を「vtable 付きメニュー」として読む（`[[+0x44]+0x34]()`、`0x584880([+0x44], tile)`）。factory `0x590130` は `[+0x44]=0` 初期化のみ（後で `0x591C50` が設定）。

## 2. メニュー class ファクトリ（class id → `Menu`）と click dispatch

### 2.1 class id → `Menu` ctor（`0x587D20` の jump table、51 件）

- `0x587D20(classid)`: `eax=classid−0x3E9`; `>0x32` → default `0x588794`（"Unknown menu class"）; それ以外 `jmp [eax*4+0x5887B8]`。
- テーブル（class id `0x3E9`..`0x41B` = 1001..1051、51 件）:

| class id | target | | class id | target | | class id | target |
|---|---|---|---|---|---|---|---|
| 0x3E9 | 0x587D59 | | 0x3F9 | 0x58810F | | 0x409 | **0x588794(default)** |
| 0x3EA | 0x587E01 | | 0x3FA | 0x58817D | | 0x40A | 0x58841D |
| 0x3EB | 0x587E38 | | 0x3FB | 0x588146 | | 0x40B | 0x588491 |
| 0x3EC | 0x587E72 | | 0x3FC | 0x5881B7 | | 0x40C | 0x588457 |
| 0x3ED | 0x587EAC | | 0x3FD | 0x5881EE | | 0x40D | 0x5884FF |
| 0x3EE | 0x588307 | | 0x3FE | 0x587DCA | | 0x40E | 0x58856D |
| 0x3EF | 0x587EE3 | | 0x3FF | 0x587D90 | | 0x40F | 0x588536 |
| 0x3F0 | 0x587F1A | | 0x400 | 0x58825F | | 0x410 | 0x58864F |
| 0x3F1 | 0x587F51 | | 0x401 | 0x588228 | | 0x411 | 0x5885DE |
| 0x3F2 | 0x587F8B | | 0x402 | 0x588296 | | 0x412 | 0x588615 |
| 0x3F3 | 0x587FC2 | | 0x403 | 0x58833E | | 0x413 | 0x5885A4 |
| 0x3F4 | 0x587FF9 | | 0x404 | 0x588375 | | 0x414 | 0x588689 |
| 0x3F5 | 0x588030 | | 0x405 | **0x588794(default)** | | 0x415 | 0x5886C0 |
| 0x3F6 | 0x588067 | | 0x406 | 0x5883AC | | 0x416 | 0x5886F7 |
| 0x3F7 | 0x5880A1 | | 0x407 | **0x588794(default)** | | 0x417 | 0x58872E |
| 0x3F8 | 0x5880D8 | | 0x408 | 0x5883E6 | | 0x418 | 0x5882CD |
| | | | | | | 0x419 | 0x5884C8 |
| | | | | | | 0x41A | **0x588794(default)** |
| | | | | | | 0x41B | 0x588761 |

- 各 target は `push <size>; call 0x401F00(alloc); mov ecx,eax; call <ctor>`。**default 4 件 = class 1029/1031/1033/1050**（"Unknown menu class" に落ちる＝ファクトリ未実装）。

### 2.2 click の dispatch = `[Menu vtable+0xC]`（**per-menu 仮想**、フラット表ではない）

- クリックハンドラ（`0x57F9F0`、`0x57FC27` を含む関数）: `ebp = 0x5898F0(child)`（=Menu）、`id = f2i(GetFloat(child, 0xFA8))`、**`call [ebp_vtable+0xC](ebp, id)`**。
- **`[Menu vtable+0xC]` は class ごとに別メソッド**（フラットな id→handler 表ではない）。47 メニュー分を列挙:

| Menu | vtable | slot3 `+0xC` | slot4 `+0x10` | | Menu | vtable | slot3 `+0xC` | slot4 `+0x10` |
|---|---|---|---|---|---|---|---|---|
| Menu | 0xA696DC | 0x60CF60 | 0x60CF60 | | MapMenu | 0xA6CC9C | 0x5BB880 | 0x5B6C90 |
| ControlsMenu | 0xA69FF4 | 0x59C5E0 | 0x60CF60 | | MessageMenu | 0xA6CE5C | 0x5BCDD0 | 0x5BC770 |
| TextEditMenu | 0xA6A04C | 0x5DD1B0 | 0x60CF60 | | NegotiateMenu | 0xA6CF0C | 0x5BD490 | 0x60CF60 |
| VideoMenu | 0xA6A09C | 0x5DF160 | 0x5DDC60 | | OptionsMenu | 0xA6CFAC | 0x5BD880 | 0x60CF60 |
| TileMenu | 0xA6AF14 | 0x5900D0 | 0x5900E0 | | PauseMenu | 0xA6D03C | 0x5BDE70 | 0x5BD9E0 |
| AlchemyMenu | 0xA6B1B4 | 0x595080 | 0x593370 | | PersuasionMenu | 0xA6D0CC | 0x5C0440 | 0x60CF60 |
| AudioMenu | 0xA6B29C | 0x595790 | 0x60CF60 | | QuantityMenu | 0xA6D15C | 0x5C0820 | 0x60CF60 |
| BookMenu | 0xA6B334 | 0x595FC0 | 0x60CF60 | | QuickKeysMenu | 0xA6D1F4 | 0x60CF60 | 0x60CF60 |
| BreathMenu | 0xA6B404 | 0x60CF60 | 0x60CF60 | | RaceSexMenu | 0xA6D38C | 0x5CC200 | 0x60CF60 |
| ClassMenu | 0xA6B49C | 0x596FE0 | 0x597170 | | RechargeMenu | 0xA6D45C | 0x5CFD90 | 0x5CF770 |
| ContainerMenu | 0xA6B574 | 0x59A400 | 0x597D00 | | RepairMenu | 0xA6D5B4 | 0x5D22C0 | 0x5D0560 |
| CreditsMenu | 0xA6B784 | 0x60CF60 | 0x60CF60 | | SaveMenu | 0xA6D624 | 0x5D3D20 | 0x5D3470 |
| DialogMenu | 0xA6B88C | 0x59F010 | 0x59DB70 | | SigilStoneMenu | 0xA6D664 | 0x5D5470 | 0x5D4260 |
| EffectSettingMenu | 0xA6B92C | 0x59FF60 | 0x60CF60 | | SkillsMenu | 0xA6D71C | 0x5D5E50 | 0x5D61D0 |
| EnchantmentMenu | 0xA6BA0C | 0x5A3160 | 0x5A1990 | | SleepWaitMenu | 0xA6D7C4 | 0x5D6A80 | 0x5D6C90 |
| GameplayMenu | 0xA6BD0C | 0x5A3860 | 0x5A3B90 | | SpellMakingMenu | 0xA6D864 | 0x5D7CA0 | 0x5D7780 |
| GenericMenu | 0xA6BD9C | 0x5A3D80 | 0x60CF60 | | SpellPurchaseMenu | 0xA6D8CC | 0x5D9890 | 0x5D8A40 |
| HUDInfoMenu | 0xA6BDF4 | 0x60CF60 | 0x60CF60 | | StatsMenu | 0xA6D9DC | 0x5DCD70 | 0x5DBBD0 |
| HUDMainMenu | 0xA6BEE4 | 0x5A68C0 | 0x60CF60 | | TrainingMenu | 0xA6DC74 | 0x5DD3E0 | 0x60CF60 |
| HUDSubtitleMenu | 0xA6C0DC | 0x60CF60 | 0x60CF60 | | VideoDisplayMenu | 0xA6DCCC | 0x5DDB70 | 0x5DDB20 |
| InventoryMenu | 0xA6C18C | 0x5ABBC0 | 0x5A9C40 | | LevelUpMenu | 0xA6C264 | 0x5AC7B0 | 0x5AC630 |
| LoadingMenu | 0xA6C40C | 0x60CF60 | 0x60CF60 | | LoadgameMenu | 0xA6C6BC | 0x5AEED0 | 0x5AE560 |
| LockPickMenu | 0xA6C73C | 0x60CF60 | 0x60CF60 | | MagicMenu | 0xA6C974 | 0x5B3990 | 0x5B1660 |
| MagicPopupMenu | 0xA6CA54 | 0x60CF60 | 0x60CF60 | | MainMenu | 0xA6CB1C | 0x5B64C0 | 0x5BD9E0 |
| | | | | | TileMenu(gen) | 0xA6AF14 | 0x5900D0(getType) | 0x5900E0 |

- `0x60CF60` = `ret 0x8`（基底 `Menu` の no-op stub）。→ **no-op stub のメニューはクリックで何もしない**。
- **代表 3 件の実体**:
  1. **BookMenu** `0x595FC0(this, id)`: `if(id==0x1F) call 0x595F30; else if(id==0x20){…; call 0x595F30}; else ret`。→ **id で分岐**（ページ送り等）。`[確定(命令)]`
  2. **StatsMenu** `0x5DCD70(this, arg)`: `arg` を `[arg−1]` で 0..4 にクランプし、`0x589390`（locus 鎖末端）へ `user0`(0xFAE) を書く＝**表示モード切替**。`[確定(命令)]`
  3. **GenericMenu** `0x5A3D80(this, arg)`: `arg>0` のとき `user0..user6`(0xFAE..0xFB4) を順次更新＝**汎用プロパティ設定**。`[確定(命令)]`
- **訂正**: この経路は「id ごとのフラットなハンドラ表」ではなく **`Menu` サブクラスの仮想メソッド 1 本**（`id` を引数に取る）。フラットな id→ctor 表は §2.1 の**メニュー class ファクトリ**側にある（class id 0x3E9..0x41B）。

## 3. `vtable+0x10` の別経路（`0x57FBF1`）

- `0x57FB8C` 経路（`xdefault`(0xFF0) 分岐後）: **同じ `ebp`（=同じ `0x5898F0` の戻り）** の **vtable `+0x10`**（slot4）を `id` 付きで呼ぶ（`0x57FBF8 add edi,0x10` / `0x57FC0A call eax`）。
- → **別テーブルではなく、同オブジェクト・同 vtable の別スロット**（slot3=`+0xC` = click 系 / slot4=`+0x10` = `xdefault` 系）。§2.2 表の slot4 列がそれ。

## 4. XML の `clicked` ゲート（3 例）と向き

- `clicked`(0xFE1) はエンジンが **0.0/1.0** で書く（`0x57FC80 SetFloat(0xFE1)=1` / `0x57FC92 SetFloat(0xFE1)=0`）＝ **1=押下中 / 0=非押下**。

| # | site | 形 | 効果 |
|---|---|---|---|
| 1 | `book_menu.xml:26` | `<xbuttonb> <ref src="book_exit" trait="clicked"/> </xbuttonb>` | ゲームパッド B を **別ボタンの clicked へ伝播**（`ref` = 他 tile の trait 参照） |
| 2 | `book_menu.xml:370-371` | `<user9> <copy src="parent()" trait="user0"/> <add src="book_scroll_down" trait="clicked"/> <sub src="book_scroll_up" trait="clicked"/> </user9>` | **スクロール step** = down.clicked − up.clicked（押下で ±1、離すと 0） |
| 3 | `race_sex_menu.xml:314` | `<user0> <add src="me()" trait="clicked"/> <add src="me()" trait="user3"/> <max> 0 </max> </user0>` | **index 加算** = me.clicked + user3（クリックで +1） |

- **向きの断定**: `clicked` は **1.0 のとき効果が on**（押下中に加算/伝播）、**0.0 で off**。`trait="clicked"` の直前演算子は **`ref` 184 / `copy` 15 / `sub` 13 / `add` 6 件**で、**`onlyif` は 0 件**（`onlyif` は真=2.0 を要求するが `clicked`=1.0 なので直接ゲートにはならない）。→ **`clicked` は「2.0/1.0 のブール」ではなく「1.0/0.0 の数値パルス」**。表示切替は数値加算（step / index）として効く。`[確定(命令)]`＋`[確定(XML)]`

## 5. port 要件（2 行）

- **`id` → ハンドラ表**: port は「ボタンの `<id>`(0xFA8) → メニュー別ハンドラ」を実装する。**フラットな id→handler 表は無い**（メニュー class ごとの仮想 1 本 `[vtable+0xC]`）。class id(0x3E9..0x41B)→メニュー生成の表（§2.1）と、メニュー別の id 分岐（§2.2）を別物として持つ。
- **`clicked` ゲートの向き**: `clicked` は **1=押下 / 0=非押下の数値**として扱い、`ref`（伝播）＋`add`/`sub`/`mul`（数値加算）で効かせる。`onlyif`（2.0 ゲート）に直接使わない。

## 陰性対照

- 走査器は生存: `clicked` の直前演算子分布で `ref` 184 を検出（`onlyif`=0 は「存在しない」）。`0x60CF60`（`ret 0x8`）を stub として識別。
- `0x5898F0` の `[+0x44]` は §1 の `0x591C50`（唯一の設定元）と一致。factory jump table は 51 エントリ読み切り（`>0x32` の guard と整合）。

## 未確認

- 各メニューの `[vtable+0xC]` ハンドラが扱う **全 id 集合**（本便は代表 3 件を実読。残り 44 件の id 分岐は未読）。
- `0x587B20`(find by class id) の探索範囲（開いているメニュー表）。 **`[確定(命令)(negative)]`（2026-12-09 v795）**: `0x587B20` は「find by class id」では**ない**（引数は bool 1 個、ループも class id 比較も無し。`0xB13970`（`NiTArray<PAVTile>`）を `SetSize(0x33=51)` で遅延初期化し `0xB3A708` を返すだけ）。class id は **factory `0x587D20` が消費**。開いているメニューの class id 探索は **`0x5878B0`(bool)/`0x5877D0`(Menu*)** で、`[[0x582160()+0x68]+0x34]` の**単方向リンクリスト**を `[menu vtable+0x34]()`==classid で照合する線形走査。詳細 `tmp/re/v795_class_factory.md`。
- `0x5898F0` の親鎖が「末端」まで届く理由（`param[4]` 二重歩き、V144-a の残点）。

## 来歴

- ユーザー指示 2026-12-09（v791 続き）。C++ = `/tmp/opencode/objdump_text.txt` ＋ exe `.rdata`/vtable 直読（`0x5898F0`/`0x591C50`/`0x587D20`/`0x5887B8`/47 メニュー vtable）。XML = `menus/` 実測。`app/` 非接触・読み取り専用。
