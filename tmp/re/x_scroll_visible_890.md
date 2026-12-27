# x_scroll_visible_890 — 「スクロール前提」の反証（`0x5B6CC4`=MapMenu slot4）と pane 可視・`user0` 式（レーン X）

- 対象: `Oblivion.exe` 1.2.0.416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、read-only）。
- dump: `/tmp/opencode/objdump_text.txt`（md5 `e32d8669108dab85c334ce1a8d6f9f7c`、再生成なし）。
- 走査基点 SHA: `e4ec2f34d071d2c94f88d00a1ffc5f56d970534e`（`git fetch` は `cannot exec 'C:/WINDOWS/System32/OpenSSH/ssh.exe'` で FAIL。refs 比較で `HEAD==origin/master==e4ec2f3`）。
- probe: `/tmp/opencode/x/`（`mapmenu_slot4.txt`＝関数範囲の抜粋）。read-only。`app/` `rust/` `tools/` 非接触。
- 判定語: `[確定(命令)]` / `[確定(アドレス)(negative)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. `0x5B6CC4` の所属（関数 head・vtable・クラス）

- 関数 head は **`0x5B6C90`**（直前 `0x5B6C87 c2 08 00 ret 0x8` ＋ `int3`×5）。`0x5B6CC4` はその中の `68 b5 0f 00 00 push 0xfb5`。`[確定(命令)]`
- exe 全体で dword `0x005B6C90` の出現は **1 件のみ**、file offset `0x66BEAC` = VA `0xA6CCAC` = vtable `0xA6CC9C` の **slot4（`vtable+0x10`）**。
- `vtable[-1]`=`0xA6CC98`=`0xAC27B0`（COL）→ TypeDescriptor `0xB14398` → RTTI 名 **`.?AVMapMenu@@`**。
- v798 が確定した「slot4 = `[Menu vtable+0x10](this, id, tile)`」と一致。→ **`0x5B6C90` = `MapMenu` の slot4 ハンドラ**。`[確定(命令)]`

### 2. caller と「入力 id」の正体

caller は関数 `0x57F9F0` 内の click 帯（`0x57FB8C`〜）:

```
57fbe1 call 0x5898f0          ; eax → this（内容コンテナ）
57fbe6 mov  esi,[esi+0x88]    ; menu
57fbec mov  ebx,eax
57fbee mov  edi,[ebx]
57fbf0 push esi               ; arg2 = menu
57fbf1 push 0xfa8             ; trait = id(0xFA8)
57fbf6 mov  ecx,esi
57fbf8 add  edi,0x10          ; slot4
57fbfb call 0x588bd0          ; GetFloat(menu, 0xFA8) = 対象 tile の id
57fc00 call 0x9828c0          ; ftol
57fc05 push eax               ; arg1 = id(int)
57fc06 mov  eax,[edi]         ; slot4 関数ポインタ
57fc08 mov  ecx,ebx
57fc0a call eax               ; slot4(this=ebx, id, menu)
```

→ slot4 の `id` 引数は **クリック対象の `id` trait（`0xFA8`）を ftol した整数**。`0x2B`(43) は `map_menu.xml` の `<template name="map_world_icon">`／`<image name="map_world_icon"><id>43</id>`（L1522/1523）。**スクロール/ホイールの入力コードでも `clicked`(0xFE1) でもなく、タイル `id`**。`[確定(命令)]`

### 3. `0x5B6CC4` を含む関数（`0x5B6C90`〜`ret 8` @`0x5B6F92`）の全 id 分岐

id 判定: `0x33`/`0x34` → `0x5B6E21`、`0x2B` → `0x5B6CB6`、`0x31` → `0x5B6D87`、他の id → `0x5B6F8D`（epilogue で何もせず ret）。`this=esi(=MapMenu)`、`edi=arg2(通知元 menu)`。

| id (dec) | XML 名（`map_menu.xml`） | 動作 |
|---|---|---|
| `0x2B`(43) | `map_world_icon`（L1522） | 下記 §3.1 |
| `0x31`(49) | `map_local_icon`（L1680） | §3.1 と同型、末尾で `this.[+0x5c].user6 = 1.0` |
| `0x33`(51) | `map_item`（L772） | §3.2 |
| `0x34`(52) | XML `<id>52</id>` は抽出 XML に **0 件**（`&generic;`/別由来） | §3.2 |

#### 3.1 id 0x2B/0x31 の本体（`0x5B6CB6`〜）

- `fld [0xA2FE7C]`（PE 実読 = `100.0`）→ **`SetFloat(arg2_menu, 0xFB5=user7, 100.0)`**（`0x5B6CC4` はこの値 push の直後）
- `SetFloat(this.[+0x5c], 0xFAE=user0, 0x588D90(arg2))` ← 絶対 **depth**（`0xFAB` + `locus`(0xFA6) 親鎖）
- `SetFloat(this.[+0x5c], 0xFAF=user1, 0x588C50(arg2))` ← 絶対 **x**（`0xFAD` + locus）
- `SetFloat(this.[+0x5c], 0xFB0=user2, 0x588CF0(arg2))` ← 絶対 **y**（`0xFAC` + locus）
- `SetString(this.[+0x5c], 0xFDE=string, GetString(arg2, 0xFB2=user4))`
- `SetFloat(this.[+0x5c], 0xFA1=visible, 2.0)`（`[0xA379B4]`=`2.0`）
- `SetFloat(this.[+0x5c], 0xFB4=user6, GetFloat(arg2, 0xFB4))`
- `0x58FBA0(this.[+0x5c], 0)`; `this.[+0xF4]=arg2`; ret 8

#### 3.2 id 0x33/0x34 の本体（`0x5B6E21`〜）

- `GetFloat(arg2, 0xFE0=focusinset)` を 2 倍 → `height(0xFCA)` 控除 → 丸め → `0x588CF0/50/90` の絶対 y/x/depth。
- `0x5B6E93 cmp ebx,ebp; jge` と `0x5B6EC1 cmp edx,ecx; jle` の **座標 clamp**（スクロール位置の clamp ではない）。
- `SetFloat(this.[+0x4c], 0xFAB/0xFCB/0xFCA/0xFAD/0xFAC=..., 0xFA1=2.0)`; `this.[+0x78]=arg2`; `byte this.[+0x84]=0xFF`; ret 8。

#### 3.3 trait 使用集合（関数内 `push 0x…` 集計）

`0xFCA`height(3) / `0xFA1`visible(3) / `0xFDE`string(2) / `0xFCB`width(2) / `0xFB5`user7(2) / `0xFB4`user6(2) / `0xFB2`user4(2) / `0xFB0`user2(2) / `0xFAF`user1(2) / `0xFAE`user0(2) / `0xFE0`focusinset(1) / `0xFAD`x(1) / `0xFAC`y(1) / `0xFAB`depth(1)。
**`0xFB7`(user9)=0 件、`0xFE1`(clicked)=0 件**（§陰性対照）。繰り返し/周期を作る命令（カウンタ増分・`jmp` ループ）も無い。

#### 3.4 スクロール前提への帰結

`0x5B6CC4` は **MapMenu の「マップアイコン click」ハンドラ**であり、`user1/user2` は min/max ではなく **絶対 x/y**、`user4` は jump ではなく **文字列（0xFDE へ複写）**、`user9`・クランプ（スクロール）・押下継続周期・`clicked` のいずれも **存在しない**。`r_user0_retention_820.md` の「scroll タイルへ `SetFloat(0xFB5)`」は **MapMenu への誤帰属**（同報告の「関数 `0x5B6040`」も誤り。`0x5B6040` は dword 参照 **0 件**の別関数）。`[確定(命令)]`

### 4. X-2: `menu.user0 == me().user0`（pane 可視）の評価 site・周期・falsy

#### 4.1 XML 側（要素ゲート）

- `race_sex_menu.xml:250-253`（`race_template_pane`）: `<visible><copy src="me()" trait="user0"/><eq src="RaceSexMenu" trait="user0"/></visible>` = **`pane.user0 == menu.user0`**。
- `:275` `<user0> 0 </user0>`（pane の `user0` は **literal 0**、式なし）。`:249` `<id>100</id>`。
- pane 生成 **`0x5C4340`**: `pane.id(0xFA8) := index`（`0x5C43F5`）、`pane.listindex(0xFAA=0xFAA) := childcount(0xFD0)-1`（`0x5C4421`）、`pane.user0(0xFAE) := index`（`0x5C4435`）、`[ebx+idx*4+0x94]=pane`。→ **`id == user0 == ページ index`**。`[確定(命令)]`

#### 4.2 C++ 側（同値判定）

関数 `0x5C6390` 内、`0x5C646B` で `0x5C3110(menu, セクション名)` → pane を取得し:

```
5c644a push 0xfa8             ; ← 2 回目の GetFloat 用（stack に残る）
...0x5c3110(menu, name) → eax=pane
5c6470 mov  ecx,[ebp+0x4]
5c6473 push 0xfae
5c647a call 0x588bd0          ; GetFloat(menu.[+4], 0xFAE=user0) = menu.user0
5c647f fstp qword [esp+0x28]
5c6483 mov  ecx,esi           ; esi=pane
5c6485 call 0x588bd0          ; GetFloat(pane, 0xFA8=id) = pane.id
5c648a fcomp qword [esp+0x24] ; 比較
```

`0x5C644A` の `push 0xFA8` が 2 回目（pane）の id、`0x5C6473` の `push 0xFAE` が 1 回目（menu）の user0。→ **C++ ガード = `menu.user0 == pane.id`**（builder が id==user0 にするので XML の `pane.user0` と等価）。`[確定(命令)]`

#### 4.3 再計算周期

- `0x5C6390` の唯一 caller は **`0x5C9B2B`**（関数 `0x5C9980`）。呼ぶ直前に `menu.user0 != menu.user10(0xFB8)` を判定（`0x5C9AF0-0x5C9B15`）。
  ```
  5c9af0 GetFloat(menu,0xfae) ; user0
  5c9b00 GetFloat(menu,0xfb8) ; user10
  5c9b0c fcomp; jnp 0x5c9b55 ; 等しければ skip
  5c9b2b call 0x5c6390        ; 変わった時だけ pane 再計算
  ```
- `0x5C9980` は `0x5CDEF0`（RaceSexMenu slot11=Update の実体）と `0x5CDA30` から呼ばれる（`0x5CE4CB`/`0x5CDBD6`）。→ Update 経路は per-frame だが、**pane 再計算は「ページ変化時のみ」**。`[確定(命令)]`

#### 4.4 falsy 時の扱い

- `0x5C6390` は equality に応じて **alpha の目標値**（`[actor+0xa4]`/`[actor+0xa0]`/定数）を選び補間する（フェード）。`visible(0xFA1)` は書かない。
- 実可視ゲートは XML `<visible>` → `visible` trait。`visible` は fade 関数 `0x57EA20`（`0x57EABC`/`0x57EACE` で強制書込）と hit-test `0x581390` が消費。`visible==1.0(&false;)` は除外（v637/v690）。→ **描画スキップとヒットテスト除外の両方**（極性の厳密値は §未確認）。`[部分確定]`

### 5. Task3: `0x5C3110` の正体

- `__thiscall, ret 0x8`（2 引数）。`this=ecx=RaceSexMenu`、第1引数 = 名前（8-byte `BSString`）。
- `0x98539F`（`0x985283` を呼ぶ strcmp 相当）で globals（`0xB38F70`="sMain"、`0xB38F78`="sRace"、`0xB38F88`="sHair"、…）と比較し、一致 section の tile を返す: `sMain→[this+0x40]`、`sRace→[+0x44]`、`sHair→[+0x48]`、`sFace→[+0x4c]`、… `[this+0x90]`。
- **`.id`(0xFA8) = その section tile の `<id>`**。`RaceSexMenu.user0` = 現在ページ（section）の id（XML:12 の注記「what pane/page is currently visible」どおり）。
- caller の一例 `0x5C646B`（= §4.2）で戻り pane の `.id` を `menu.user0` と比較。
- v353/s_pane_user0_840 の「`0x5C3110` = key→members 表」と一致（本便は `.id` 比較の実使用を `0x5C6485` で新たに独立確認）。`[確定(命令)]`

### 6. Task4: pane `<user0>` literal と「`:=` か `+=`」

- pane `:275` = **literal `0`（式なし）**。
- `clicked + user3` の式は pane ではなく **button 行 `:313-317`**:
  ```
  <user0>
      <add src="me()" trait="clicked"/>
      <add src="me()" trait="user3"/>
      <max> 0 </max>
  </user0>
  ```
  と slider **`:417-430`**（先頭に `<!-- retain old value -->` ＋ `add clicked - left + right + user3 … mod`）。
- 評価器の `acc` は node の **`Value::number`（+0x04）**。node = `Tile::Value`（`0x58CA06 mov byte[esi+0x1a],1`=isNumber、+0x04=number は v614 のレイアウト）。
- ドライバ `0x58BEE0` は **`fld [esi+4]`（=現在の number）を acc に積んで子を畳む**（`0x58BF74`）。結果は `fstp [esi+4]` で書戻し（`0x58CA34`、`0x58CA01`＝SetFloat 経路）。→ **最初の `<add>` は「現在値」に加算**。
- XML の著者注記も裏付け: `prefabs/vertical_scroll.xml:126` **`<!-- copy old value -->`**、`race_sex_menu.xml:418` **`<!-- retain old value -->`**。
- → button/slider の `user0` 再計算は **`+= clicked + user3`（基数 = 現在値）**。`:= clicked + user3`（基数 0）は **誤り**。`[確定(命令)]`

---

## 判定

| # | 合格条件 | 結果 |
|---|---|---|
| X-1a | `0x5B6CC4` の所属関数・class を exe で同定（vtable/RTTI 実読） | **PASS** — `0x5B6C90`=MapMenu slot4（`.?AVMapMenu@@`） |
| X-1b | id 0x2B の消費（user1/user2/user4/user9・clamp・user7・周期）を全読みで列挙 | **PASS（前提を否定）** — user1/2=絶対 x/y、user4=文字列、user9=0・clamp/周期なし・user7=100.0 |
| X-1c | `clicked` 非関与の明示 | **PASS** — 関数内 `push 0xFE1`=0 |
| X-1d | caller と id 表 | **PASS** — caller `0x57FC0A`（slot4）、id=対象 tile の `id(0xFA8)`、4 分岐表提出 |
| X-2a | `menu.user0==me.user0` の評価 site | **PASS** — XML `:250-253` ＋ C++ `0x5C6483`（`menu.user0==pane.id`） |
| X-2b | 再計算周期 | **PASS** — `menu.user0!=user10(0xFB8)` の変化時のみ（`0x5C9B0C`） |
| X-2c | falsy 時の扱い | **部分確定** — `visible` は描画（`0x57EA20`）と hit-test（`0x581390`）の両方が消費（極性は §未確認） |
| T3 | `0x5C3110` の引数・戻り・`.id` 対象、`RaceSexMenu.user0` の意味 | **PASS** — 名前→section tile、`.id`=比較対象、user0=現在ページ id |
| T4 | pane literal と `:=`/`+=` の基数 | **PASS（canon 訂正要）** — pane=literal 0、再計算は `+=`（基数=現在値） |

canon 訂正要否: `docs/chargen_ui_spec.md:546-547` の
`user0 = ((clicked − left.clicked + right.clicked + user3) − user4) mod (user5 − user4 + 1) + user4`
は **先頭の「現 user0」項が抜けている**。実命令（`0x58BF74` fld `[esi+4]`）と XML 注記（`copy/retain old value`）から **`user0 = ((old_user0 + clicked − left + right + user3) − user4) mod (user5 − user4 + 1) + user4`**（= `+=`）へ訂正が必要。pane は別で `literal 0`（builder が index を代入、`0x5C4435`）。

---

## 陰性対照

- **検索器の生存（陽性）**: `push 0xFE1`(clicked)=**11** 件・`push 0xFB5`(user7)=**110** 件・`push 0xFB7`(user9)=**157** 件・`push 0xFAE`(user0)=**322** 件（dump 全域）。→ MapMenu slot4 内の `0xFE1`=0・`0xFB7`=0 は「不在」を意味する（盲目 0 ではない）。
- **関数 head の正当性**: `0x5B6C90` は `ret 0x8`（`0x5B6C87`）＋`int3`×5 の直後。`0x5B6040` は dword `0x005B6040` の出現 **0** 件（r_820 の関数帰属が誤りであることの裏取り）。
- **vtable 解決**: `0x5B6C90` の dword 出現=1（`0xA6CCAC`）。同 vtable の slot3=`0x5BB880`・slot11=`0x5B70F0` を同時に読み、slot4 だけが対象関数であることを確認。
- **`Value` レイアウト**: `0x58CA06` が `[esi+0x1a]=1`（isNumber）を立て、`0x58BF74` が `[esi+4]`（number）を acc に積む。v614 の `Value{+0x04 number,+0x1A isNumber}` と一致。
- **XML 注記の機械的裏取り**: `grep 'copy old value|retain old value'` が `vertical_scroll.xml:126`・`race_sex_menu.xml:418` を返す（注記の実在）。
- **`0x5C3110`**: `sMain→[this+0x40]` の strcmp 連鎖と、`0x5C6485` の `GetFloat(pane,0xFA8)` が同一 pane を指すことを `0x5C644A` の push 位置で確認。

---

## 未確認

- MapMenu `[+0x5c]`/`[+0x4c]`/`[+0x48]` が具体にどの表示タイルか（マップの選択ボックス/ズーム先）。`[未確定]`
- `pane.listindex(0xFAA) := childcount-1` の用途（`0xFAA`=listindex の consumer）。`[未確定]`
- `visible` の極性の厳密整合: 比較演算は「成立=1.0/不成立=2.0」（§52.6）、boole 定数は `&true;=2/&false;=1`。`<visible>`=`<eq>` なら成立=1.0 だが表示は 2.0 側。実際にメニューが動く以上どこかで反転しているが、本便では式→visible の最終値を pin できず。`[部分確定]`
- `0x5CDEF0`/`0x5CDA30` が slot11（per-frame Update）であることの動的確認（静的に slot11 target=0x5CDEF0、`0x5C9980` の caller に `0x5CE4CB` を含む、まで）。`[部分確定]`
- `0x5C6390` が比較に使う section global `0xB39000` の名前（runtime std::string、静的解決不可）。`[未確定]`
- `0x5C6390` の alpha 目標値 `[actor+0xa4]`/`[actor+0xa0]` の意味。`[未確定]`

---

## 次

- canon `docs/chargen_ui_spec.md:546-547` の `user0` 式を `+=`（old 項追加）へ訂正するか、人間/台帳で裁定。port `ui/menu_xml_interpreter.cpp` の zero-seed（L224/268「pure operator chains keep their zero seed」）も同根で要確認（engine は前値起点）。
- `0x5C6390` の section global（`0xB39000`）名を ctor/初期化側で解決。
- `visible` 極性（`<eq>`→1.0 と表示 2.0 の食い違い）を fade `0x57EA20`／hit-test `0x581390` で再確認。
- MapMenu の `[+0x5c]`/`[+0x4c]` 表示タイルを builder（`0x5C5xxx`）で同定。

## 追記（2026-12-24, v1039 / #256）

- MapMenu `[+0x5c]` = `map_world_icon_paper`（id 42、`map_menu.xml:165-166`）、`[+0x4c]` = `map_focusBox`（id 23、`:156-158`）。SetElement `0x5B6670` の byte/jump table（`0x5B67AC`/`0x5B6758`）で id42→+0x5c（case `0x5B6710`）、id23→+0x4c（case `0x5B66E8`）。
- pane.listindex(`0xFAA`):=childcount-1 は RaceSex XML/C++ に consumer 0（pane template は listindex 非参照、RaceSex C++ の GetFloat(0xFAA) 0 site）。
- `visible` 極性は **1.0(`&false;`)=非表示 / 2.0(`&true;`)=表示**（`0x579172` は 0xFA1 が `[0xA2F948]=1.0f` に等しければ 0、他は 1。比較演算子は真=2/偽=1）。上記 §未確認の「成立=1.0」は逆。`[確定(命令)]`
