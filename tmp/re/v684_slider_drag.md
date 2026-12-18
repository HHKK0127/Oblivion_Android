id: v684
title: v684 裁定書 — chargen slider の「ドラッグ→値」対応（#227）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。
status: confirmed
kind: 裁定
targets: 0x58ceb0, 0xA6D38C, 0xFB7, 0x588bd0, 0x588c50, 0x58BEE0, 0x58C45A, 0x58CA00, 0x5C3BE0, 0xFC9, 0x58C998, 0x5934F0
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 原作 EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（7,898,624 B、image base `0x400000`）"}
  - {target: 0x58C998, status: hypothesis, text: "- 演算子の実体（dispatcher ジャンプテーブル `0x58C998`、`e [ecx−0x7d2]; cmp eax,0x19; ja; jmp [eax*4+0x58C998]`＝`0x58C411`）:"}
  - {target: 0x7d2, status: hypothesis, text: "- `add`(0x7d2)=idx0 → `0x58C427`（`fadd`）、`sub`(0x7d3)=idx1 → `0x58C438`、`mul`(0x7d4)=idx2 → `0x58C449`、`div`(0x7d5)=idx3 → `0x58C45A`、`gt`(0x7d8)=idx6 → `0x58C4DD`。"}
  - {target: 0x7dd, status: hypothesis, text: "- **`min`(0x7dd)=idx11 → `0x58C5C3`、`max`(0x7de)=idx12 → `0x58C5EB`**。両者とも `fld acc; fld operand; fcom st(1); …` で**大きい方/小さい方を残す**（`0x58C5D8 fstp st(0); 0x58C5DA fld [ebx]` 等）。→ `max(v,user1)` は下限、`min(.,user2)` は上限の**クランプ**。"}
  - {target: 0x58A1C0, status: hypothesis, text: "- `userN` の trait id（registry `0x58A1C0`）: `user1=0xFAF` / `user2=0xFB0` / `user3=0xFB1` / `user4=0xFB2` / `user5=0xFB3` / `user8=0xFB6` / `user9=0xFB7` / `user13=0xFBB` / `clicked=0xFE1` / `target=0xFC9` `[確定(命令)]`（`v684_probe2`）。"}
  - {target: 005c3be0, status: hypothesis, text: "**RaceSex 専用ハンドラ = `FUN_005c3be0`（0x5C3BE0、RaceSexMenu vtable slot 8）**"}
  - {target: 0xA6D38C, status: hypothesis, text: "- vtable 確認: RaceSexMenu の vtable base = **`0xA6D38C`**。ctor が `mov dword ptr [edi], 0xa6d38c`（`0x5C4C1B` `c7078cd3a600`）／`mov dword ptr [esi], 0xa6d38c`（`0x5C4E8C` `c7068cd3a600`）で install。slot 8 の実体は `0xA6D3AC: 005c3be0`（`v684_probe12/14/16`）。同じ vtable に click ハンドラ `0x5CC200`（slot3）と race_name 入力 `0x5C3DD0`（slot12）がある。"}
  - {target: 0x5C4EA7, status: hypothesis, text: "- ctor 直後 `0x5C4EA7 lea edi,[esi+0x94]` → `[menu+arg1*4+0x94]` は**パラメータ別 tile 配列**（`v684_probe16`）。`FUN_005c3be0` は `mov ebx,[esi+eax*4+0x94]`（`0x5C3BF7`）で 1 行の tile を取る。"}
  - {target: 005c3c22, status: hypothesis, text: "005c3c22  mov   [esp+0x18],eax       ; P = ftol(canvas 換算値) を退避"}
  - {target: 005c3c2c, status: hypothesis, text: "005c3c2c  fstp  qword [esp+0xc]      ; (canvasX 相当) を退避"}
  - {target: 005c3c30, status: hypothesis, text: "005c3c30  call  0x588c50             ; ★ absX(ebx)  (= 0x588C50 = 絶対 X getter, v662b)"}
  - {target: 005c3c35, status: hypothesis, text: "005c3c35  fsubr qword [esp+0xc]      ; cursor − absX"}
  - {target: 005c3c3d, status: hypothesis, text: "005c3c3d  push  0xfb6                ; user8"}
  - {target: 005c3c48, status: hypothesis, text: "005c3c48  call  0x588bd0             ; ★ GetFloat(marker,user8)   (= drag interval)"}
  - {target: 005c3c4d, status: hypothesis, text: "005c3c4d  fdivr qword [esp+0xc]      ; ★ (cursor − absX) / user8"}
  - {target: 005c3c54, status: hypothesis, text: "005c3c54  fstp  dword [esp+0x1c]     ; 商を退避（丸めなし = float のまま）"}
  - {target: 005c3c58, status: hypothesis, text: "005c3c58  fld   dword [0xa6b1f0]     ; = -1e9 (float, bytes 286b6ece)"}
  - {target: 005c3c5e, status: hypothesis, text: "005c3c5e  fstp  dword [esp]"}
  - {target: 005c3c61, status: hypothesis, text: "005c3c61  push  0xfb7 ; 0x5c3c66 call 0x58ceb0   ; SetFloat(marker,user9, -1e9)"}
  - {target: 005c3c6b, status: hypothesis, text: "005c3c6b  fld   dword [esp+0x18]     ; ★ 商（丸めなし）"}
  - {target: 005c3c73, status: hypothesis, text: "005c3c73  push  0xfb7 ; 0x5c3c7a call 0x58ceb0   ; SetFloat(marker,user9, 商)"}
  - {target: 005c3c7f, status: hypothesis, text: "005c3c7f  fldz"}
  - {target: 005c3c85, status: hypothesis, text: "005c3c85  push  0xfb7 ; 0x5c3c8c call 0x58ceb0   ; SetFloat(marker,user9, 0)"}
  - {target: 0x588BD0, status: hypothesis, text: "- `0x588BD0` = GetFloat（`mov eax,[ecx+0x18]; …`）、`0x58CEB0` = SetFloat（`mov eax,[esp+4]; push; call 0x58B220(node find); …; call 0x58CA00(store)`、`ret 8`）`[確定(命令)]`。"}
  - {target: 0x58CA00, status: hypothesis, text: "- `0x58CA00`（store）: 旧値 == 新値 **かつ** trait≠`0xFDE`(string) のときは**何も書かない**。書くときは `[node+4]=値` → `call 0x588930` → `call 0x58BEE0`（依存再評価）。→ **同じ値を再設定しても chain は走らない**。`[確定(命令)]`"}
  - {target: 005934f0, status: hypothesis, text: "- **丸めなし**: このハンドラ（chargen slider の branch）は商をそのまま `SetFloat` する（`ftol` を踏まない）。対照に汎用縦スクロール `FUN_005934f0`（0x5934F0、同じ族）は `0x59355F fdivr` のあと **`0x593582 call 0x9828c0`（`ftol`=`cvttsd2si`、0 方向切り捨て）** して `fild` しなおして `SetFloat(user9,…)` する（`v684_probe16`）。→ **chargen slider は float、汎用メニュースクロールは int**。"}
  - {target: 0x7e2, status: hypothesis, text: "`mod`(0x7e2)=idx16。**toggle は端で反対側へ回り込む**。"}
  - {target: 005c3be0, status: hypothesis, text: "- `FUN_005c3be0` は RaceSexMenu vtable slot 8 の入口で、`mov esi,eax`（`0x582160(0,1)` を `0x5C3BEC`）→ その呼出頻度＝フレーム／入力イベントのいずれか。**どちらかは未確定**（呼出元は vtable 経由で `callers_of(0x5C3BE0)=[]`。`call [reg+0x20]` の literal 57 site は `0x89xxxx`〜`0x94xxxx` の別サブシステムで、menu UI 経路の dispatcher を特定できなかった）。"}
  - {target: 0xFC9, status: hypothesis, text: "- **無効行**: 行／bar／marker の **`<target>` = `copy user13`**（race_sex_menu L565 / L585 / L647、prefab L79/112/134/160）。`target` trait = **`0xFC9`**（registry）。`user13=false` の行は入力（click/drag）を受けない設計 `[部分確定(XML)]`（`target`＝入力受付フラグの engine 実装は本裁定で未 decode）。alpha も `onlyif user13` で 128/255 に落ちる（prefab L12-16 / L121-125）。race_sex は全行 `user13=&true;`（L585）。"}
  - {target: 0x7D5, status: hypothesis, text: "- **範囲 0（`user1==user2`）**: 除数 `_scrollable_range = user2−user1 = 0`、`user8 =(幅)/0`。XML `<div>` は `div`(0x7D5) ハンドラ `0x58C45A` にガードがあるが、その述語（`fucom`＋`test ah,0x44; jnp`）が「除数 0」を意味するか命令で確定できなかった。→ **クランプ（`max=min`）で `user1` に張り付く**と推定されるが、0 除算の実値（inf/NaN）とその後の clamp 結果は **`[未確定]`**。"}
  - {target: 0x5C3C54, status: hypothesis, text: "| ピクセル→値の丸め | **chargen slider は丸めなし（float）**（`0x5C3C54 fstp dword` → `SetFloat`）。汎用縦スクロールは `ftol`（0 方向切り捨て、`0x593582`） | [部分確定(命令)] |"}
  - {target: 0xFB7, status: hypothesis, text: "| engine が slider で書く trait | marker の **`user9`（0xFB7）のみ**（SetFloat 3 回: −1e9 → 値 → 0）。RaceSex ハンドラ `FUN_005c3be0`（vtable slot 8, base 0xA6D38C） | [部分確定(命令)] |"}
  - {target: 0xFC9, status: hypothesis, text: "| 無効行の挙動 | `<target>`=`user13`(0xFC9)。false の行は入力不受付 | [部分確定(XML)] |"}
  - {target: 005c3be0, status: hypothesis, text: "- **NC-4（丸めの有無は経路依存）** `[部分確定(命令)]`: chargen slider `FUN_005c3be0` は商を**そのまま** `SetFloat`（`0x5C3C6B fld [esp+0x18]`）。同族の縦スクロール `FUN_005934f0` は `0x593582 call 0x9828c0`（`ftol`）→`fild`→`SetFloat`。→ 「常に整数化」ではない。"}
  - {target: 005c3be0, status: hypothesis, text: "- **U-1**: `FUN_005c3be0` の `arg1`（`[menu+arg1*4+0x94]` の index）の意味。パラメータ index か、コマンド値（`eax==0x15`／`eax==2` 分岐の別 tile `[esi+0x34]/[esi+0x38]`）か。`[menu+0x94]` 配列の要素型（row か bar か marker か）が未確定。"}
  - {target: 0x58BEE0, status: hypothesis, text: "- **U-3**: `SetFloat(user9, -1e9) → 値 → 0` の 3 連書込の意図。`0` を最後に書くので、値の commit は `0x58BEE0` の依存再評価を介するはずだが、chargen パラメータへの確定経路（user5/user0 への反映）を特定できなかった。"}
  - {target: 005c3be0, status: hypothesis, text: "- **U-4**: 更新頻度（フレーム毎か mouse-move 毎か）。`FUN_005c3be0` を駆動する menu dispatcher を vtable 経由で特定できなかった（`call [reg+0x20]` literal site は別サブシステム 0x89xxxx〜0x94xxxx のみ）。"}
  - {target: 0x58C45A, status: hypothesis, text: "- **U-5**: 範囲 0（`user1==user2`）の実挙動。`div` handler `0x58C45A` のガード述語の意味と、0 除算時の inf/NaN の clamp 結果が未確定。"}
  - {target: 0xFC9, status: hypothesis, text: "- **U-6**: `target`(0xFC9) が入力受付を直接 gate する命令経路。§6 は XML と一般意味からの推定。"}
  - {target: 0x588BD0, status: hypothesis, text: "| `v684_probe2.py` | `v684_02.txt` | 各 trait site の直後 call を GetFloat(0x588BD0)/SetFloat(0x58CEB0) に分類 |"}
  - {target: 0x588C50, status: hypothesis, text: "| `v684_probe7.py` | `v684_07.txt` | absX(0x588C50)/absY(0x588CF0) call site と user8/user9 近傍を交差 |"}
  - {target: 0x582160, status: hypothesis, text: "| `v684_probe9.py` | `v684_09.txt` | SetFloat/GetFloat/absX/absY/0x582160/演算子テーブル dump |"}
  - {target: 0x58CA00, status: hypothesis, text: "| `v684_probe11.py` | `v684_11.txt` | `min`/`max` handler＋`div` handler＋`0x58CA00`(store) |"}
  - {target: 0x5C3BE0, status: hypothesis, text: "| `v684_probe12.py` | `v684_12.txt` | `0x5C3BE0`/`0x5934F0` 等の vtable 探索 |"}
  - {target: 0x58BEE0, status: hypothesis, text: "| `v684_probe13.py` | `v684_13.txt` | RaceSex vtable region＋`0x58BEE0`(依存再評価) dump |"}
  - {target: 0xA6D38C, status: hypothesis, text: "| `v684_probe14.py` | `v684_14.txt` | vtable base 0xA6D38C の install 元 `0x5C4C1B`/`0x5C4E8C` 同定 |"}
  - {target: 0x20, status: hypothesis, text: "| `v684_probe15.py` | `v684_15.txt` | `call [reg+0x20]` 57 site（別サブシステムのみ） |"}
  - {target: 005c3be0, status: hypothesis, text: "- 主要アドレス: **`FUN_005c3be0`(0x5C3BE0, RaceSexMenu vtable slot8)**、`FUN_005934f0`(0x5934F0, 汎用縦)、`0x588C50`(absX)/`0x588CF0`(absY)、`0x588BD0`(GetFloat)/`0x58CEB0`(SetFloat)、`0x58CA00`(store)、`0x58BEE0`(依存再評価)、演算子 dispatcher `0x58C411`/table `0x58C998`（`add 0x58C427`/`sub 0x58C438`/`mul 0x58C449`/`div 0x58C45A`/`min 0x58C5C3`/`max 0x58C5EB`/`gt 0x58C4DD`）。"}
  - {target: 0xA6B1F0, status: hypothesis, text: "- データ/即値: `0xA6B1F0`=float **-1e9**（`286b6ece`）、`0xA2FAA0`=double 0.5、`0xA2F928`=double 1.0、`0xA46E48`=20.0、`0xA3F3E8`=10.0、`0xA3F3F0`=5.0、RaceSex vtable base **`0xA6D38C`**、trait id `user8=0xFB6`/`user9=0xFB7`。"}
値表: claims.tsv#38004-38052, targets.tsv

# v684 裁定書 — chargen slider の「ドラッグ→値」対応（#227）

- 対象アーティファクト:
  - XML 正典: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe`、CRLF、705 行 — 正典一致）`[XML]`
  - XML include: `tools/BSAFileExtractor/extracted/menus/prefabs/horiz_floating_scroll.xml`（`race_template_slider_bar` が `<include>` するスライダ本体）
  - 比較用 include 元: `tools/BSAFileExtractor/extracted/menus/prefabs/horizontal_scroll.xml`
  - 原作 EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B、image base `0x400000`）
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`）による `.text` 逆アセンブル＋即値／生バイト走査。EXE 根拠は `0xXXXXXX [capstone]`、XML は `[XML]`。**Ghidra MCP は稼働 instance 0 件**（`list_instances` → `{"instances":[]}`）のため不使用。
- probe: `D:\re\v684_probe1.py`〜`v684_probe16.py`（出力 `D:\re\out\v684_01.txt`〜`v684_16.txt`）。すべて **EXIT=0**。`%TEMP%` に成果物なし。抽出物は `/mnt/d/re/`。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。
- 依頼: **`#227`**（port は toggle と slider を同じ扱い。原作は別実装のはず）。既存裁定: `tmp/re/v662_toggle_slider_label_rect.md`、`tmp/re/v676_toggle_parts.md`、`tmp/re/v667_wrap_break_rule.md`。

---

## 事実

### 0. 結論の骨子

- **slider の値は XML の動的 trait `_value_scrolled_to` が決める**。式は「矢印クリック×`user3`（step）＋サイドクリック×`user4`（jump）＋**ドラッグ量 `user9`**＋開始値 `user5`」を **`<max user1>`／`<min user2>` でクランプ**。**slider は wrap しない（clamp）** `[確定(XML)]`。
- **engine が書くのは marker の `user9` だけ**。RaceSex の slider では **`user9 = (カーソル canvasX − トラック absX) / user8`（丸めなしの float）** を計算し、`SetFloat(marker, user9, …)` を **3 回**（`-1e9` → 値 → `0`）書く `[部分確定(命令)]`。
- **除数 `user8`** = marker の「drag interval」= **`(トラック幅 − marker幅) / 値域`**（XML）。race_sex では `rowW − 140` px/unit（下記 §2 の python 検算）。
- **矢印 1 タップ = `user3` = 0.04（固定 step）**、**トラックサイド 1 タップ = `user4` = 0.1（jump）**、ドラッグ = 連続。**toggle は別式**（`<mod>` で index を wrap、矢印 1 タップ = ±1）`[確定(XML)]`。

### 1. slider の値式 = `_value_scrolled_to`（`horiz_floating_scroll.xml` L178-197）`[確定(XML)]`

```
<_value_scrolled_to>                                  <!-- marker(horizontal_scroll_marker) の動的 trait -->
  <sub><copy src="sibling(horizontal_scroll_left)"  trait="clicked"/><mul src="parent()" trait="user3"/></sub>  ; -step
  <add><copy src="sibling(horizontal_scroll_right)" trait="clicked"/><mul src="parent()" trait="user3"/></add>  ; +step
  <add><copy src="sibling(horizontal_scroll_rightside)" trait="clicked"/>
       <sub src="sibling(horizontal_scroll_leftside)"  trait="clicked"/><mul src="parent()" trait="user4"/></add>; ±jump
  <add src="me()" trait="user9"/>                    ; ★ドラッグ量（engine が書く）
  <add src="parent()" trait="user5"/>                ; 開始値
  <max src="parent()" trait="user1"/>                ; 下限 clamp（user1 = minimum range value）
  <min src="parent()" trait="user2"/>                ; 上限 clamp（user2 = maximum range value）
</_value_scrolled_to>
```

- 演算子の実体（dispatcher ジャンプテーブル `0x58C998`、`e [ecx−0x7d2]; cmp eax,0x19; ja; jmp [eax*4+0x58C998]`＝`0x58C411`）:
  - `add`(0x7d2)=idx0 → `0x58C427`（`fadd`）、`sub`(0x7d3)=idx1 → `0x58C438`、`mul`(0x7d4)=idx2 → `0x58C449`、`div`(0x7d5)=idx3 → `0x58C45A`、`gt`(0x7d8)=idx6 → `0x58C4DD`。
  - **`min`(0x7dd)=idx11 → `0x58C5C3`、`max`(0x7de)=idx12 → `0x58C5EB`**。両者とも `fld acc; fld operand; fcom st(1); …` で**大きい方/小さい方を残す**（`0x58C5D8 fstp st(0); 0x58C5DA fld [ebx]` 等）。→ `max(v,user1)` は下限、`min(.,user2)` は上限の**クランプ**。
- `userN` の trait id（registry `0x58A1C0`）: `user1=0xFAF` / `user2=0xFB0` / `user3=0xFB1` / `user4=0xFB2` / `user5=0xFB3` / `user8=0xFB6` / `user9=0xFB7` / `user13=0xFBB` / `clicked=0xFE1` / `target=0xFC9` `[確定(命令)]`（`v684_probe2`）。
- race_sex の bar 実値（race_sex_menu.xml L636-647）: `user1=0`（min）/`user2=1`（max）/`user3=0.04`（+0.01 if xbox）/`user4=0.1`（jump）/`user8=false`（数値非表示）/`user6=-1`（marker id）。marker 側（prefab L157-205）: `width=39`、`user8=(parent.width−me.width)/parent._scrollable_range`、`user9=0`。

### 2. ドラッグ量 `user9` を書く engine 経路 `[部分確定(命令)]`

**RaceSex 専用ハンドラ = `FUN_005c3be0`（0x5C3BE0、RaceSexMenu vtable slot 8）**

- vtable 確認: RaceSexMenu の vtable base = **`0xA6D38C`**。ctor が `mov dword ptr [edi], 0xa6d38c`（`0x5C4C1B` `c7078cd3a600`）／`mov dword ptr [esi], 0xa6d38c`（`0x5C4E8C` `c7068cd3a600`）で install。slot 8 の実体は `0xA6D3AC: 005c3be0`（`v684_probe12/14/16`）。同じ vtable に click ハンドラ `0x5CC200`（slot3）と race_name 入力 `0x5C3DD0`（slot12）がある。
- ctor 直後 `0x5C4EA7 lea edi,[esi+0x94]` → `[menu+arg1*4+0x94]` は**パラメータ別 tile 配列**（`v684_probe16`）。`FUN_005c3be0` は `mov ebx,[esi+eax*4+0x94]`（`0x5C3BF7`）で 1 行の tile を取る。

ドラッグ演算（`FUN_005c3be0`、`v684_probe16` の連続 dump。`ebx`=トラック系 tile、`esi`=arg2=marker tile）:

```text
005c3c22  mov   [esp+0x18],eax       ; P = ftol(canvas 換算値) を退避
005c3c2c  fstp  qword [esp+0xc]      ; (canvasX 相当) を退避
005c3c30  call  0x588c50             ; ★ absX(ebx)  (= 0x588C50 = 絶対 X getter, v662b)
005c3c35  fsubr qword [esp+0xc]      ; cursor − absX
005c3c3d  push  0xfb6                ; user8
005c3c48  call  0x588bd0             ; ★ GetFloat(marker,user8)   (= drag interval)
005c3c4d  fdivr qword [esp+0xc]      ; ★ (cursor − absX) / user8
005c3c54  fstp  dword [esp+0x1c]     ; 商を退避（丸めなし = float のまま）
005c3c58  fld   dword [0xa6b1f0]     ; = -1e9 (float, bytes 286b6ece)
005c3c5e  fstp  dword [esp]
005c3c61  push  0xfb7 ; 0x5c3c66 call 0x58ceb0   ; SetFloat(marker,user9, -1e9)
005c3c6b  fld   dword [esp+0x18]     ; ★ 商（丸めなし）
005c3c73  push  0xfb7 ; 0x5c3c7a call 0x58ceb0   ; SetFloat(marker,user9, 商)
005c3c7f  fldz
005c3c85  push  0xfb7 ; 0x5c3c8c call 0x58ceb0   ; SetFloat(marker,user9, 0)
```

- `0x588BD0` = GetFloat（`mov eax,[ecx+0x18]; …`）、`0x58CEB0` = SetFloat（`mov eax,[esp+4]; push; call 0x58B220(node find); …; call 0x58CA00(store)`、`ret 8`）`[確定(命令)]`。
- `0x58CA00`（store）: 旧値 == 新値 **かつ** trait≠`0xFDE`(string) のときは**何も書かない**。書くときは `[node+4]=値` → `call 0x588930` → `call 0x58BEE0`（依存再評価）。→ **同じ値を再設定しても chain は走らない**。`[確定(命令)]`
- **丸めなし**: このハンドラ（chargen slider の branch）は商をそのまま `SetFloat` する（`ftol` を踏まない）。対照に汎用縦スクロール `FUN_005934f0`（0x5934F0、同じ族）は `0x59355F fdivr` のあと **`0x593582 call 0x9828c0`（`ftol`=`cvttsd2si`、0 方向切り捨て）** して `fild` しなおして `SetFloat(user9,…)` する（`v684_probe16`）。→ **chargen slider は float、汎用メニュースクロールは int**。

**除数 `user8`（drag interval）の実値**（`horiz_floating_scroll.xml` L198-202 + race_sex L627-634、python 検算）:

| rowW（行幅 canvas px） | トラック幅 `rowW−101` | `user8 = (トラック幅 − 39)/値域(=1)` |
| ---: | ---: | ---: |
| 500 | 399 | 360.0 px/unit |
| 700 | 599 | 560.0 px/unit |
| 960 | 859 | 820.0 px/unit |

→ **1 unit あたり `トラック幅 − 39` px**。`rowW−140`（`python3` 出力、§来歴）。

### 3. 端での wrap の有無 `[確定(XML)]`

- **slider = clamp（wrap なし）**: §1 の `<max user1>`／`<min user2>`。値は `[user1, user2]` に張り付き、端を越えない。
- **toggle = wrap（mod）**: `race_template_toggle` の `<user0>`（L417-430）:
  ```
  (me.clicked) − child(toggle_left).clicked + child(toggle_right).clicked + user3 − user4
  <mod> (user5 − user4 + 1) </mod>   ; ← 剰余＝wrap
  + user4
  ```
  `mod`(0x7e2)=idx16。**toggle は端で反対側へ回り込む**。

### 4. ドラッグ中の更新頻度 `[部分確定]`

- 値は**カーソル位置から毎回再計算**する（累算ではない、§2 の `(cursor − absX)/user8`）。したがって「前フレーム値＋増分」ではなく、**呼ばれるたびに現在位置へ一致**する。
- `FUN_005c3be0` は RaceSexMenu vtable slot 8 の入口で、`mov esi,eax`（`0x582160(0,1)` を `0x5C3BEC`）→ その呼出頻度＝フレーム／入力イベントのいずれか。**どちらかは未確定**（呼出元は vtable 経由で `callers_of(0x5C3BE0)=[]`。`call [reg+0x20]` の literal 57 site は `0x89xxxx`〜`0x94xxxx` の別サブシステムで、menu UI 経路の dispatcher を特定できなかった）。

### 5. 押下位置と値の初期対応 `[部分確定(命令)]`

- 式が **`(カーソル − tile absX) / user8`** であり、直前値に依存しない。→ **掴んだ位置へ飛ぶ（absolute jump）**。掴みオフセット（marker 中央合わせ）は無く、marker の**左端がカーソル X に一致**する（XML marker `<x>` = `(parent.width−me.width)×(_value_scrolled_to−user1)/_scrollable_range`、prefab L167-175）。
- 相対移動ではない根拠: もし「押下 X からの増分」なら前値の加算項が必要だが、演算は `(cursor−absX)/user8` を**そのまま** `user9` に入れる。

### 6. 無効行・範囲 0 のときの挙動 `[部分確定]`/`[未確定]`

- **無効行**: 行／bar／marker の **`<target>` = `copy user13`**（race_sex_menu L565 / L585 / L647、prefab L79/112/134/160）。`target` trait = **`0xFC9`**（registry）。`user13=false` の行は入力（click/drag）を受けない設計 `[部分確定(XML)]`（`target`＝入力受付フラグの engine 実装は本裁定で未 decode）。alpha も `onlyif user13` で 128/255 に落ちる（prefab L12-16 / L121-125）。race_sex は全行 `user13=&true;`（L585）。
- **範囲 0（`user1==user2`）**: 除数 `_scrollable_range = user2−user1 = 0`、`user8 =(幅)/0`。XML `<div>` は `div`(0x7D5) ハンドラ `0x58C45A` にガードがあるが、その述語（`fucom`＋`test ah,0x44; jnp`）が「除数 0」を意味するか命令で確定できなかった。→ **クランプ（`max=min`）で `user1` に張り付く**と推定されるが、0 除算の実値（inf/NaN）とその後の clamp 結果は **`[未確定]`**。

### 7. port 現状（対比）`[確定(命令)]`

- **port の slider は入力経路が無い**。`UISlider::stepValue` の呼出元は**テストのみ**（`app/src/main/cpp/tests/race_sex_panel_tests.cpp:437,440`）。renderer の chargen タッチ（`renderer.cpp:8433-8463`）は 4 つの toggle index-cycler id だけを `cycleRaceFromTap/stepToggleFromTap` に回し、**slider id は `handleClick(id)` に落ちて `false`**（`race_sex_panel.cpp:508-512` の fall-through）。ドラッグ経路（`beginScrollDrag/updateScrollDrag`）は**スクロールバー専用**で slider には掛からない。
- つまり **port の slider は「toggle と同じ」以前に“無反応”**。原作は §2〜§5 のドラッグ＋clamp、§1 の矢印/サイドす tap を持つ。→ #227 で slider に必要なのは (a) 押下位置→値の絶対マップ、(b) ドラッグ中の再計算、(c) 矢印 ±0.04／サイド ±0.1、の追加。
- 描画側の既存差（v676 §2）: `UISlider::render()` は縦中央・全幅のトラックを描くが、XML は `y=45, x∈[50, P−51]`（`ui_slider.cpp:35-46`）。

---

## 判定

| 問い | 答え | ラベル |
|---|---|---|
| slider の「値」を決める式の出所 | XML 動的 trait **`_value_scrolled_to`**（`horiz_floating_scroll.xml` L178-197）。engine は `user9` を書くだけ | [確定(XML)] |
| ピクセル→値の除数 | **marker の `user8`** = `(トラック幅 − marker幅)/値域`。race_sex は `rowW − 140` px/unit（値域 0..1） | [部分確定(命令)+確定(XML)] |
| ピクセル→値の丸め | **chargen slider は丸めなし（float）**（`0x5C3C54 fstp dword` → `SetFloat`）。汎用縦スクロールは `ftol`（0 方向切り捨て、`0x593582`） | [部分確定(命令)] |
| 端での wrap の有無（slider） | **無し。clamp**（`<max user1>`/`<min user2>`） | [確定(XML)] |
| 端での wrap の有無（toggle） | **有り。`<mod> (user5−user4+1) </mod>` で index を wrap** | [確定(XML)] |
| ドラッグ中の更新頻度 | カーソルから毎回再計算（累算でない）。フレーム／入力イベントの別は **未確定** | [部分確定] |
| 押下位置と値の初期対応 | **絶対マップ（掴んだ位置へ飛ぶ）**。`(cursor − tile absX)/user8`、marker 左端＝カーソル | [部分確定(命令)] |
| engine が slider で書く trait | marker の **`user9`（0xFB7）のみ**（SetFloat 3 回: −1e9 → 値 → 0）。RaceSex ハンドラ `FUN_005c3be0`（vtable slot 8, base 0xA6D38C） | [部分確定(命令)] |
| 無効行の挙動 | `<target>`=`user13`(0xFC9)。false の行は入力不受付 | [部分確定(XML)] |
| 範囲 0 の挙動 | `_scrollable_range=0` → 0 除算。clamp で `user1` 張り付き推定、実値は未確定 | [未確定] |
| port の slider 入力 | **存在しない**（`stepValue` はテストのみ、タッチは toggle 4 id のみに分岐） | [確定(命令)] |

---

## 陰性対照

- **NC-1（slider と toggle は端の扱いが違う）** `[確定(XML)]`: slider は `<max user1>`/`<min user2>`（`horiz_floating_scroll.xml` L195-196）で **clamp**、toggle は `<mod> (user5−user4+1) </mod>`（race_sex L424-428）で **wrap**。同じ「端を越える操作」で値の到達点が変わる（clamp=端に留まる / wrap=反対端へ）。→ 「同じ扱い」ではない数値根拠。
- **NC-2（タップ 1 回の進み方が違う）** `[確定(XML)]`: toggle の矢印（`race_template_toggle_left/right`、`<xleft>/<xright>` L452-453）は **±1 index**。slider の矢印（`horizontal_scroll_left/right`、`<xleft>/<xright>` L603-604）は **±`user3`=0.04**、トラックサイド（`horizontal_scroll_leftside/rightside`、`<xbuttonlb>/<xbuttonrb>` L587-588）は **±`user4`=0.1**。1 タップの単位（index / 0.04 / 0.1）が別。
- **NC-3（トラック外＝行背景のタップ）** `[確定(XML)]`: toggle の値式には **`+ me.clicked`**（race_sex L419）があり**行のどこを叩いても +1**。slider の値式（`horiz_floating_scroll.xml` L178-197）には **`me.clicked` 項が無い**。slider 行は `<xdefault> &false; </xdefault>`＋`<xlist> &xitem; </xlist>`（L599-600）で、子が処理しない入力は**親リストへ defer**する。→ slider の行背景タップは値を変えない。
- **NC-4（丸めの有無は経路依存）** `[部分確定(命令)]`: chargen slider `FUN_005c3be0` は商を**そのまま** `SetFloat`（`0x5C3C6B fld [esp+0x18]`）。同族の縦スクロール `FUN_005934f0` は `0x593582 call 0x9828c0`（`ftol`）→`fild`→`SetFloat`。→ 「常に整数化」ではない。

---

## 未確定

- **U-1**: `FUN_005c3be0` の `arg1`（`[menu+arg1*4+0x94]` の index）の意味。パラメータ index か、コマンド値（`eax==0x15`／`eax==2` 分岐の別 tile `[esi+0x34]/[esi+0x38]`）か。`[menu+0x94]` 配列の要素型（row か bar か marker か）が未確定。
- **U-2**: `arg2`（marker tile）と `ebx`（`absX` を取る tile）が同一か別か。別なら絶対マップ（jump）、同一なら自己フィードバック。§5 は「別＝jump」と推定。
- **U-3**: `SetFloat(user9, -1e9) → 値 → 0` の 3 連書込の意図。`0` を最後に書くので、値の commit は `0x58BEE0` の依存再評価を介するはずだが、chargen パラメータへの確定経路（user5/user0 への反映）を特定できなかった。
- **U-4**: 更新頻度（フレーム毎か mouse-move 毎か）。`FUN_005c3be0` を駆動する menu dispatcher を vtable 経由で特定できなかった（`call [reg+0x20]` literal site は別サブシステム 0x89xxxx〜0x94xxxx のみ）。
- **U-5**: 範囲 0（`user1==user2`）の実挙動。`div` handler `0x58C45A` のガード述語の意味と、0 除算時の inf/NaN の clamp 結果が未確定。
- **U-6**: `target`(0xFC9) が入力受付を直接 gate する命令経路。§6 は XML と一般意味からの推定。
- **U-7**: `user3` の xbox 分岐（`<onlyif> &xbox; </onlyif> <add> 0.01 </add>`、L639-641）で 0.04→0.05 になるのか、`add` が xbox でのみ適用されるのかの読み分け。

---

## 来歴（probe / アドレス / ファイル）

| probe | 出力 | 内容 |
|---|---|---|
| `v684_probe1.py` | `v684_01.txt` | `push user6/user8/user9/clicked/mouseover/target/id` 即値 site 全走査＋`drag` 文字列 |
| `v684_probe2.py` | `v684_02.txt` | 各 trait site の直後 call を GetFloat(0x588BD0)/SetFloat(0x58CEB0) に分類 |
| `v684_probe3.py` | `v684_03.txt` | user8 と user9 を両方触る関数の find_head 交差 |
| `v684_probe4.py` | `v684_04.txt` | `FUN_005934f0`/`FUN_00595da0` 全 dump |
| `v684_probe5.py` | `v684_05.txt` | user8 GetFloat site の近傍 div/absX/absY 分類 |
| `v684_probe6.py` | `v684_06.txt` | `FUN_005c6390/6860/6af0`（chargen range）dump＋caller |
| `v684_probe7.py` | `v684_07.txt` | absX(0x588C50)/absY(0x588CF0) call site と user8/user9 近傍を交差 |
| `v684_probe8.py` | `v684_08.txt` | absX 候補 `FUN_005c09a0/5c3be0/5d6bc0` dump |
| `v684_probe9.py` | `v684_09.txt` | SetFloat/GetFloat/absX/absY/0x582160/演算子テーブル dump |
| `v684_probe10.py` | `v684_10.txt` | 定数 float/double 実読＋演算子 handler＋`FUN_005c2bf0` |
| `v684_probe11.py` | `v684_11.txt` | `min`/`max` handler＋`div` handler＋`0x58CA00`(store) |
| `v684_probe12.py` | `v684_12.txt` | `0x5C3BE0`/`0x5934F0` 等の vtable 探索 |
| `v684_probe13.py` | `v684_13.txt` | RaceSex vtable region＋`0x58BEE0`(依存再評価) dump |
| `v684_probe14.py` | `v684_14.txt` | vtable base 0xA6D38C の install 元 `0x5C4C1B`/`0x5C4E8C` 同定 |
| `v684_probe15.py` | `v684_15.txt` | `call [reg+0x20]` 57 site（別サブシステムのみ） |
| `v684_probe16.py` | `v684_16.txt` | ctor install bytes＋slider drag math の連続 dump（確定用） |

- 主要アドレス: **`FUN_005c3be0`(0x5C3BE0, RaceSexMenu vtable slot8)**、`FUN_005934f0`(0x5934F0, 汎用縦)、`0x588C50`(absX)/`0x588CF0`(absY)、`0x588BD0`(GetFloat)/`0x58CEB0`(SetFloat)、`0x58CA00`(store)、`0x58BEE0`(依存再評価)、演算子 dispatcher `0x58C411`/table `0x58C998`（`add 0x58C427`/`sub 0x58C438`/`mul 0x58C449`/`div 0x58C45A`/`min 0x58C5C3`/`max 0x58C5EB`/`gt 0x58C4DD`）。
- データ/即値: `0xA6B1F0`=float **-1e9**（`286b6ece`）、`0xA2FAA0`=double 0.5、`0xA2F928`=double 1.0、`0xA46E48`=20.0、`0xA3F3E8`=10.0、`0xA3F3F0`=5.0、RaceSex vtable base **`0xA6D38C`**、trait id `user8=0xFB6`/`user9=0xFB7`。
- XML: `race_sex_menu.xml` L401-556(toggle)/L562-679(slider)、`prefabs/horiz_floating_scroll.xml` L157-205(marker)/L178-197(`_value_scrolled_to`)、`prefabs/horizontal_scroll.xml`（比較）。
- port: `app/src/main/cpp/ui/ui_slider.cpp`（`render` L35-46 / `stepValue` L13-16）、`ui_slider.h`（L25-36）、`race_sex_panel_instantiator.cpp:99-104`、`race_sex_panel.cpp:530-538`、`engine/renderer.cpp:8433-8463`、`tests/race_sex_panel_tests.cpp:427-442`。
- 算術: `python3`（§2 の px/unit 表、`user8=rowW−140`）。

## 効くチケット

| チケット | 本裁定の効き方 |
|---|---|
| **#227** | 主対象。port slider は入力を一切持たない（`stepValue` はテストのみ）。原作に合わせるには (a) 押下位置→値の**絶対マップ** `(cursor−トラックabsX)/user8`、(b) ドラッグ中の再計算（float, 丸めなし）、(c) 矢印 ±0.04／トラックサイド ±0.1、(d) 端は **clamp**（wrap なし）、を実装。除数 `user8`=`(トラック幅−39)/値域`。 |
| **#229 / #235** | トラック/マーカー/矢印の DDS は v676 §2 と同じ。slider の矢印は prefab の `horizontal_scroll_left/right`（`horizontal_scrollbar_parts.dds`）で、toggle の `shared_arrow_*` とは別。 |
| **#234** | マーカー alpha=`_mouseover_any`（touch では常時 0）は v676 §4。無効行は `target=user13` と alpha=128 の二重ゲート。 |
