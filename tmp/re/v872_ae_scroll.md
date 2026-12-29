id: v872
title: v872_ae_scroll — スクロールの供給元（#256、`0x5B6CC4` 反証後 / レーン AE、read-only）
claim: 判定語: [確定(命令)] / [確定(アドレス)(negative)] / [部分確定] / [未確定]
status: confirmed
kind: 確定
targets: 0xFE1, 0x588bd0, 0x58ceb0, 0x58BEE0, 0x5934F0, 0xfa8, 0x5B6CC4, 0x57FC27, 0x58CA00, 0x58CA40, 0x5935C0, 0x9828c0
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-12
split: none
claims:
  - {target: 0x5B6CC4, status: hypothesis, text: "# v872_ae_scroll — スクロールの供給元（#256、`0x5B6CC4` 反証後 / レーン AE、read-only）"}
  - {target: 0xffffffff, status: hypothesis, text: "58a1c1: push   0xffffffff"}
  - {target: 0xa6aae0, status: hypothesis, text: "58a1c3: push   0xa6aae0        ; \"&generic;\""}
  - {target: 0x58a0a0, status: hypothesis, text: "58a1ca: call   0x58a0a0        ; (name, value) 登録"}
  - {target: 0x58A1C0, status: hypothesis, text: "同関数 `0x58A1C0` 内の他エントリ: `&false;`=1（`0x58a1cf`）、`&true;`=2（`0x58a1dd`）、`&left;`=1、`&scale;`=4。"}
  - {target: 0x57FC27, status: hypothesis, text: "#### 2-b. `clicked` の dispatch（`0x57FC27` は「クリックコマンドの分岐」であって、id 表ではない）"}
  - {target: 0x57FC13, status: hypothesis, text: "関数 head `0x57FC13`（直前 `0x57FC10 c2 0c 00 ret 0xc` / `int3`）。`eax` = コマンド id を `0xFDD` → `0xFE1` の順に比較する直列チェーン。`0x57FC27` は **`cmp eax,0xfe1; jne 0x57fd57`** の 1 命令。"}
  - {target: 0xFE1, status: hypothesis, text: "`0xFE1`(=clicked) 側 `0x57FC32-0x57FCC4` 全 16 命令:"}
  - {target: 0xfe5, status: hypothesis, text: "57fc32: push   0xfe5                 ; clicksound"}
  - {target: 0x588bd0, status: hypothesis, text: "57fc39: call   0x588bd0            ; GetFloat(tile, 0xfe5)"}
  - {target: 0x9828c0, status: hypothesis, text: "57fc3e: call   0x9828c0            ; ftol"}
  - {target: 0x57fc50, status: hypothesis, text: "57fc45: je     0x57fc50"}
  - {target: 0x57de50, status: hypothesis, text: "57fc48: call   0x57de50            ; クリック音"}
  - {target: 0xfe2, status: hypothesis, text: "57fc50: push   0xfe2                 ; clickcountbefore"}
  - {target: 0x588bd0, status: hypothesis, text: "57fc57: call   0x588bd0"}
  - {target: 0xa2f928, status: hypothesis, text: "57fc5c: fadd   QWORD PTR ds:0xa2f928 ; +1.0"}
  - {target: 0xfe3, status: hypothesis, text: "57fc70: push   0xfe3                 ; clickcountafter"}
  - {target: 0x58ceb0, status: hypothesis, text: "57fc75: call   0x58ceb0            ; SetFloat(tile, 0xfe3, before+1)"}
  - {target: 0xfe1, status: hypothesis, text: "57fc80: push   0xfe1                 ; clicked"}
  - {target: 0x58ceb0, status: hypothesis, text: "57fc87: call   0x58ceb0            ; SetFloat(tile, 0xfe1, 1.0)"}
  - {target: 0xfe1, status: hypothesis, text: "57fc92: push   0xfe1"}
  - {target: 0x58ceb0, status: hypothesis, text: "57fc99: call   0x58ceb0            ; SetFloat(tile, 0xfe1, 0.0)"}
  - {target: 0x5898f0, status: hypothesis, text: "57fca0: call   0x5898f0            ; tile → menu コンテナ"}
  - {target: 0xfa8, status: hypothesis, text: "57fcab: push   0xfa8                 ; id"}
  - {target: 0xc, status: hypothesis, text: "57fcb2: add    ebx,0xc                 ; slot3"}
  - {target: 0x588bd0, status: hypothesis, text: "57fcb5: call   0x588bd0            ; GetFloat(tile, 0xfa8) = クリックされた tile の id"}
  - {target: 0x9828c0, status: hypothesis, text: "57fcba: call   0x9828c0            ; ftol"}
  - {target: 0xFA8, status: hypothesis, text: "→ `[確定(命令)]` slot3 に渡るのは **クリックされた tile の id（`0xFA8`）を ftol した整数**。アローは id=-1 なので、この dispatch でアロー専用ハンドラに到達しない。"}
  - {target: 0x595FC0, status: hypothesis, text: "**slot3 側は id を自分の XML の id と比較する**ことの実例（BookMenu slot3 = `0x595FC0`）:"}
  - {target: 0x4, status: hypothesis, text: "595fc0: mov    eax,[esp+0x4]"}
  - {target: 0x1f, status: hypothesis, text: "595fc4: cmp    eax,0x1f          ; 31"}
  - {target: 0x595fd5, status: hypothesis, text: "595fca: jne    0x595fd5"}
  - {target: 0x595f30, status: hypothesis, text: "595fcc: call   0x595f30"}
  - {target: 0x20, status: hypothesis, text: "595fd5: cmp    eax,0x20          ; 32"}
  - {target: 0x30, status: hypothesis, text: "595fda: mov    ecx,[esi+0x30]"}
  - {target: 0xfe1, status: hypothesis, text: "`push 0xfe1` は exe 全体で **11 件**、内訳は **5 対（10 件）が SetFloat の 1.0/0.0 ペア**、残り 1 件が trait 名登録（`0x58a9d9`）。"}
  - {target: 0xFE1, status: hypothesis, text: "**`GetFloat(tile, 0xFE1)` は 0 件** `[確定(アドレス)(negative)]`（＝ `clicked` を C++ が読む経路は無い。読むのは XML 評価器だけ）。"}
  - {target: 0x57fc80, status: hypothesis, text: "ペアの位置: `0x57fc80/0x57fc92`、`0x580ec1/0x580ed3`、`0x580fb5/0x580fc7`、`0x58110b/0x58111d`、`0x5825e4/0x5825fa`。すべて「1.0 を書く →（clicksound/clickcount の数命令）→ 0.0 を書く」。"}
  - {target: 0x588BD0, status: hypothesis, text: "- `GetFloat` = `0x588BD0`（`[tile+0x18]` のソート済み連結リストを線形探索、見つからなければ `fldz`。**`0x58BEE0` を call しない**＝読むだけでは評価しない）"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `SetFloat` = `0x58CEB0` → `0x58B220`（値レコード検索）→ `0x58CA00`。`0x58CA00` は値が変われば `[value+4]` を書き、`0x58CA40 call 0x58BEE0`（評価器）を呼ぶ。同値なら何も書かずに戻る（`0x58ca0e-0x58ca1d`）。"}
  - {target: 0x58BEE0, status: hypothesis, text: "- `0x58BEE0`（評価器）の caller は **8 件のみ**（`0x58beca`/`0x58ca40`/`0x58cb48`/`0x58cbcf`/`0x58cc35`/`0x58cc4a`/`0x58cd15`/`0x58cfc2`）＝すべて値レイヤ内。フレーム毎の全走査 call は見当たらない。"}
  - {target: 0x58BEE0, status: hypothesis, text: "- 依存はタイル横断（`0x58BEE0` 系が吐く文字列: `0xA6AB42 \"Loop Involves Tiles:\"` / `0xA6AB5E \"ERROR: Loop Detected\"` / `0xA6AAFD \"All references targeting %s have been nullified.\"`）→ 参照グラフ + 循環検出を持つ。"}
  - {target: 0x57F9F0, status: hypothesis, text: "`0x57F9F0`（別関数。head 確認済み）`:0x57FA00`〜:"}
  - {target: 0xff6, status: hypothesis, text: "57fa00: push   0xff6            ; xlist"}
  - {target: 0x588bd0, status: hypothesis, text: "57fa07: call   0x588bd0         ; GetFloat(menu, xlist)"}
  - {target: 0xa69070, status: hypothesis, text: "57fa0c: fcomp  QWORD PTR ds:0xa69070"}
  - {target: 0x57fa79, status: hypothesis, text: "57fa17: jp     0x57fa79         ; 0 なら skip"}
  - {target: 0xff5, status: hypothesis, text: "57fa21: push   0xff5            ; xscroll"}
  - {target: 0x58e3b0, status: hypothesis, text: "57fa2a: call   0x58e3b0         ; ref 解決 → 対象 tile (ebx)"}
  - {target: 0xa6906c, status: hypothesis, text: "57fa35: fld    DWORD PTR ds:0xa6906c"}
  - {target: 0xfb3, status: hypothesis, text: "57fa3f: push   0xfb3            ; user5"}
  - {target: 0x58ceb0, status: hypothesis, text: "57fa46: call   0x58ceb0         ; SetFloat(target, user5, const)"}
  - {target: 0xff5, status: hypothesis, text: "57fa4b: push   0xff5"}
  - {target: 0x588bd0, status: hypothesis, text: "57fa57: call   0x588bd0         ; GetFloat(menu, xscroll)"}
  - {target: 0xfb3, status: hypothesis, text: "57fa5b: push   0xfb3"}
  - {target: 0x58ceb0, status: hypothesis, text: "57fa62: call   0x58ceb0         ; SetFloat(target, user5, xscroll値)"}
  - {target: 0xfb3, status: hypothesis, text: "57fa6d: push   0xfb3"}
  - {target: 0x58ceb0, status: hypothesis, text: "57fa74: call   0x58ceb0         ; SetFloat(target, user5, 0.0)"}
  - {target: 0x5934F0, status: hypothesis, text: "**ドラッグ有り。** エンジン側の共通ハンドラ `0x5934F0`（メッセージ `0xC` のときだけ動く: `0x5934f3 cmp DWORD PTR [esp+0xc],0xc; jne 0x5935b4`）。"}
  - {target: 0x8, status: hypothesis, text: "5934f0: sub    esp,0x8"}
  - {target: 0xc, status: hypothesis, text: "5934f3: cmp    DWORD PTR [esp+0xc],0xc"}
  - {target: 0x1, status: hypothesis, text: "593501: push   0x1 / push 0x0 / call 0x582160   ; manager"}
  - {target: 0x57d7f0, status: hypothesis, text: "593510: call   0x57d7f0        ; float を返す移動量ヘルパ（役割は推定）"}
  - {target: 0x8, status: hypothesis, text: "593515: fstp   QWORD PTR [esp+0x8]"}
  - {target: 0x57d7f0, status: hypothesis, text: "593519: call   0x57d7f0"}
  - {target: 0xa2faa0, status: hypothesis, text: "59351e: fmul   QWORD PTR ds:0xa2faa0   ; 感度"}
  - {target: 0x28, status: hypothesis, text: "593524: fadd   DWORD PTR [edi+0x28]"}
  - {target: 0x8, status: hypothesis, text: "593527: fsubr  QWORD PTR [esp+0x8]"}
  - {target: 0x9828c0, status: hypothesis, text: "59352b: call   0x9828c0        ; ftol → px"}
  - {target: 0x8c, status: hypothesis, text: "593530: fld    DWORD PTR [esi+0x8c]   ; 累積 [this+0x8C]"}
  - {target: 0x14, status: hypothesis, text: "59353d: fiadd  DWORD PTR [esp+0x14]   ; + px"}
  - {target: 0x8, status: hypothesis, text: "593541: fstp   QWORD PTR [esp+0x8]"}
  - {target: 0x588cf0, status: hypothesis, text: "593545: call   0x588cf0        ; 絶対 y（[esi+0x64] = marker tile）"}
  - {target: 0x8, status: hypothesis, text: "59354a: fsubr  QWORD PTR [esp+0x8]     ; 累積 − absY"}
  - {target: 0xfb6, status: hypothesis, text: "593551: push   0xfb6           ; user8 = 1 行あたり px"}
  - {target: 0x588bd0, status: hypothesis, text: "59355a: call   0x588bd0        ; GetFloat(marker, user8)"}
  - {target: 0x8, status: hypothesis, text: "59355f: fdivr  QWORD PTR [esp+0x8]     ; (累積 − absY) / user8 = 行数"}
  - {target: 0xfb7, status: hypothesis, text: "593574: push   0xfb7           ; user9"}
  - {target: 0x58ceb0, status: hypothesis, text: "593579: call   0x58ceb0        ; SetFloat(marker, user9, 番兵 -1e9)"}
  - {target: 0x59359b, status: hypothesis, text: "59358b..0x59359b: 行数を int 化 → SetFloat(marker, user9, 行数)"}
  - {target: 0x5935ae, status: hypothesis, text: "5935a0..0x5935ae: fldz    → SetFloat(marker, user9, 0.0)"}
  - {target: 0x60, status: hypothesis, text: "- `[this+0x60]` = バー tile、`[this+0x64]` = マーカー tile、`[this+0x8C]` = ドラッグ累積 px（`[部分確定]`。フィールド名は未確定、役割は命令列から）。"}
  - {target: 0x5934F0, status: hypothesis, text: "- `0x5934F0` と `0x5935C0` は関数ポインタ表 `0xA6B1C0` の **+0x14（slot5）/ +0x1C（slot7）** に格納（`0xA6B1D4` / `0xA6B1DC`）。同表は `vtable[-1]=0x60CF60` を持つが **0xA6B1C0 を指す dword は 0 件**（vtable ストアが無い）→ クラス名は未確定。"}
  - {target: 0x5935C0, status: hypothesis, text: "- `0x5935C0`（slot7）は逆方向: `GetFloat(bar=[+0x60], user7)` → int 化（`imul 0x77777777` + `sar 6` の除算）→ `SetFloat(marker, user9, n)` → `0` → `user7` と比較し差があれば vtable+0x14 を call。"}
  - {target: 0x5934F0, status: hypothesis, text: "**`user4` は jump（トラッククリック）でありドラッグではない**（`0x5934F0` は `0xFB2`(user4) を 1 度も push しない）。jump は XML 側 `(bottomside.clicked − topside.clicked) × user4`（§1-a `:133-137`）でのみ実装される。"}
  - {target: 0x58A1C3, status: hypothesis, text: "- 条件2（アローの `<id>` と slot3 ハンドラ、clicked の経路）: **PASS** — `&generic;`=-1（`0x58A1C3`）、`0x57FC27` は `0xFE1`(clicked) 分岐、`ftol(id)` を slot3 に渡す、slot3 は id 比較（BookMenu `0x595FC0` vs `0x1F/0x20`）。"}
  - {target: 0x5934F0, status: hypothesis, text: "- 条件3（ドラッグ有無の 1 行）: **PASS** — **ドラッグ有り**（`0x5934F0`、msg `0xC`、`user8`→行数→`user9`）。`user4` はドラッグでなく jump。"}
  - {target: 0x5B6CC4, status: hypothesis, text: "2. **`0x5B6CC4` が MapMenu slot4 であることの再確認（LE 絶対検索 + dump）**"}
  - {target: 0x5B6C90, status: hypothesis, text: "python3 (struct.pack('<I', 0x5B6C90)) -> 出現 1 件: file offset 0x66BEAC = VA 0xA6CCAC"}
  - {target: 0xA6CC9C, status: hypothesis, text: "vtable base 0xA6CC9C（0xA6CCAC − 0x10）= slot4"}
  - {target: 0xAC27B0, status: hypothesis, text: "vtable[-1] = 0xAC27B0 (COL) -> TypeDescriptor 0xB14398 -> \".?AVMapMenu@@\""}
  - {target: 0x5B6CC4, status: hypothesis, text: "python3 (struct.pack('<I', 0x5B6CC4)) -> 出現 0 件（関数内部アドレスなのでデータ出現は無い）"}
  - {target: 0x5B6CC4, status: hypothesis, text: "→ `0x5B6CC4` = `0x5B6C90`（MapMenu slot4）内の `push 0xfb5`。**スクロールではない**（前レーンの反証を dump/LE の両方で裏取り）。"}
  - {target: 0xfe1, status: hypothesis, text: "grep -c \"push   0xfe1\" objdump_text.txt -> 11"}
  - {target: 0x57fc80, status: hypothesis, text: "内訳: 5 対（0x57fc80/0x57fc92, 0x580ec1/0x580ed3, 0x580fb5/0x580fc7,"}
  - {target: 0x58110b, status: hypothesis, text: "0x58110b/0x58111d, 0x5825e4/0x5825fa）+ 1 件 0x58a9d9（trait 名登録）"}
  - {target: 0x588BD0, status: hypothesis, text: "→ GetFloat(0x588BD0) に渡す 0xfe1 は 0 件"}
  - {target: 0x588BD0, status: hypothesis, text: "- `SetFloat(clicked, 1.0)` が**どの時点で**バー `user7`／マーカー `_value_scrolled_to` の再評価を起動するか（依存グラフの走査順）。`GetFloat(0x588BD0)` は評価を起こさず、`SetFloat` 経由の `0x58CA40 call 0x58BEE0` だけが評価器を呼ぶ、までは確定。1 click = 1 回の加算になるかは未実測。"}
  - {target: 0x5934F0, status: hypothesis, text: "- `0x5934F0` の `user9` 3 連続書込み（番兵 ≈ -1e9 → 行数 → 0.0）が累積器とどう整合するか。番兵の意味（`0xA6B1F0` を float で読む値）は未確定。"}
  - {target: 0x5934F0, status: hypothesis, text: "- `0x5934F0` / `0x5935C0` を所有するクラス名。`0xA6B1C0` は関数ポインタ表で、当該アドレスを指す dword が 0 件（vtable ストアなし）。"}
  - {target: 0x58BEE0, status: hypothesis, text: "- フレーム毎に全タイルを評価するパスがあるか（`0x58BEE0` の caller 8 件は全て値レイヤ内で、フレーム走査 call は見つからない）。"}
  - {target: 0x58BEE0, status: hypothesis, text: "1. `0x58BEE0`（評価器）の参照走査を実測し、「`clicked` 1.0 書き込み → `_value_scrolled_to` 再評価」の到達を確認する（本レーン最大の残点）。"}
  - {target: 0xFA8, status: hypothesis, text: "2. `&generic;`(-1) のタイル生成時に id を採番するコードがあるか（`SetFloat(0xFA8)` の writer を `0xFA8` 直後が `0xFFFFFFFF` 比較の site で洗う）。"}
  - {target: 0x5934F0, status: hypothesis, text: "3. `0x5934F0` の番兵値 `0xA6B1F0` と `_value_scrolled_to` の `<add me().user9>` の相互作用を、`0x58CA00` の同値 skip 条件と合わせて机上検算する。"}
値表: claims.tsv#44534-44637, targets.tsv

# v872_ae_scroll — スクロールの供給元（#256、`0x5B6CC4` 反証後 / レーン AE、read-only）

- 対象 exe: `/home/hirokikogarumai/zword/samples/Oblivion.exe`
  - `md5 cdd2f0c5eff198d4f26b7b5b54ce4930` / 7,898,624 B（python 実測）
- dump: `/mnt/d/re/objdump_text.txt`（`md5 e32d8669108dab85c334ce1a8d6f9f7c`、再生成なし。`wc -l` = 2,278,001）
- XML: `tools/BSAFileExtractor/extracted/menus/`（`Oblivion - Misc.bsa` 抽出物。`race_sex_menu.xml` = raw md5 `d367341334fa89101ba4fc077edb52fe` / 705 行）
- 判定語: `[確定(命令)]` / `[確定(アドレス)(negative)]` / `[部分確定]` / `[未確定]`
- 編集したファイルは本 1 枚のみ。`app/` `rust/` `tools/` 非接触。

---

## 事実

### 1. `_value_scrolled_to` を持つテンプレートは 4 本（全数）

```
grep -c _value_scrolled_to (menus/ 配下)
prefabs/vertical_scroll.xml            4
prefabs/horizontal_scroll.xml          5
prefabs/vert_floating_scroll.xml       4
prefabs/horiz_floating_scroll.xml      6
prefabs/button_long.xml                0   <- 陰性対照（非スクロール template）
scroll_menu.xml                        0   <- 中身はコメント 1 行のみ
chargen/race_sex_menu.xml              0   <- <include> で取り込むため直書き 0
master_menu_file.txt                  14   <- 上記 4 本の連結（全 XML の結合ファイル）
```

`master_menu_file.txt` は 4 prefab を内包した結合ファイルなので、**独立テンプレートとしての全数は 4**。
`race_sex_menu.xml` は `:170 <include src="vertical_scroll.xml" />` で取り込む（`race_scroll_bar` は `<image>`、`:169-171`）。よって prefab 内の式がそのまま race のバーになる。

#### 1-a. `vertical_scroll.xml`（`race_sex_menu.xml` が使うもの）

供給（バー側 `user7`）`:22-24`:
```
22:	<user7>					<!-- DO NOT SET - The current value of the scrollbar -->
23:		<copy src="child(vertical_scroll_marker)" trait="_value_scrolled_to"/>
24:	</user7>
```

本体 `:126-150`（全文）:
```
126:		<_value_scrolled_to>
127:			<!-- copy old value -->
128:			<add>
129:				<copy src="sibling(vertical_scroll_bottom)" trait="clicked"/>
130:				<sub src="sibling(vertical_scroll_top)" trait="clicked"/>
131:				<mul src="parent()" trait="user3"/> <!-- step distance -->
132:			</add>
133:			<add>
134:				<copy src="sibling(vertical_scroll_bottomside)" trait="clicked"/>
135:				<sub src="sibling(vertical_scroll_topside)" trait="clicked"/>
136:				<mul src="parent()" trait="user4"/>	<!-- jump distance -->
137:			</add>
138:			<add>
139:				<copy src="me()" trait="user9"/>
140:				<add src="me()" trait="user10"/>
141:				<mul src="parent()" trait="user3"/> <!-- step distance -->
142:			</add>
143:			<add src="parent()" trait="user5"/>
144:			<add src="parent()" trait="user10"/>
145:			<min>
146:				<copy src="parent()" trait="user2"/>
147:				<sub src="parent()" trait="user1"/>
148:			</min>
149:			<max> 0 </max>
150:		</_value_scrolled_to>
```

マーカー y への写像 `:117-125`:
```
117:		<y> <!-- set my position relative to the current scroll -->
118:			<copy src="parent()" trait="height"/>
119:			<sub src="me()" trait="height"/>
120:			<mul>
121:				<copy src="me()" trait="_value_scrolled_to"/>
122:				<sub src="parent()" trait="user1"/>
123:				<div src="parent()" trait="_scrollable_range"/>
124:			</mul>
125:		</y>
```
ドラッグ用 `:151-157`: `<user8>` = `(parent.height - me.height)/_scrollable_range`（= 1 行あたり px）、`<user9> 0`、`<user10> = parent.user9`。

#### 1-b. `horizontal_scroll.xml`

供給 `:19`:
```
19:	<user7> <copy src="child(horizontal_scroll_marker)" trait="_value_scrolled_to"/> </user7>
```
本体 `:154-173`（全文）:
```
154:		<_value_scrolled_to>
155:			<!-- copy old value -->
156:			<sub>
157:				<copy src="sibling(horizontal_scroll_left)" trait="clicked"/>
158:				<mul src="parent()" trait="user3"/>
159:			</sub>
160:			<add>
161:				<copy src="sibling(horizontal_scroll_right)" trait="clicked"/>
162:				<mul src="parent()" trait="user3"/>
163:			</add>
164:			<add>
165:				<copy src="sibling(horizontal_scroll_rightside)" trait="clicked"/>
166:				<sub src="sibling(horizontal_scroll_leftside)" trait="clicked"/>
167:				<mul src="parent()" trait="user4"/>	<!-- jump distance -->
168:			</add>
169:			<add src="me()" trait="user9"/>
170:			<add src="parent()" trait="user5"/>
171:			<max src="parent()" trait="user1"/>
172:			<min src="parent()" trait="user2"/>
173:		</_value_scrolled_to>
```
（`user3` は式: `:20-24` = `&xbox;` なら 4、それ以外 1+…）

#### 1-c. `vert_floating_scroll.xml`

供給 `:17-19`:
```
17:	<user7>						<!-- current value as ineger between min and max -->
18:		<copy src="child(vertical_scroll_marker)" trait="_value_scrolled_to"/>
19:	</user7>
```
本体 `:107-130`（全文）:
```
107:		<_value_scrolled_to>
108:			<!-- copy old value -->
109:			<add>
110:				<copy src="sibling(vertical_scroll_bottom)" trait="clicked"/>
111:				<sub src="sibling(vertical_scroll_top)" trait="clicked"/>
112:				<mul src="parent()" trait="user3"/> <!-- step distance -->
113:			</add>
114:			<add>
115:				<copy src="sibling(vertical_scroll_bottomside)" trait="clicked"/>
116:				<sub src="sibling(vertical_scroll_topside)" trait="clicked"/>
117:				<mul src="parent()" trait="user4"/>	<!-- jump distance -->
118:			</add>
119:			<add>
120:				<copy src="me()" trait="user9"/>
121:				<add src="me()" trait="user10"/>
122:				<mul src="parent()" trait="user3"/> <!-- step distance -->
123:			</add>
124:			<add src="parent()" trait="user5"/>
125:			<min>
126:				<copy src="parent()" trait="user2"/>
127:				<sub src="parent()" trait="user1"/>
128:			</min>
129:			<max> 0 </max>
130:		</_value_scrolled_to>
```

#### 1-d. `horiz_floating_scroll.xml`

供給 `:28-30`（`user9` = 百分率 `:32-36` も同じ `_value_scrolled_to` を読む）:
```
28:	<user7>						<!-- current value as ineger between min and max -->
29:		<copy src="child(horizontal_scroll_marker)" trait="_value_scrolled_to"/>
30:	</user7>
```
本体 `:178-197`（全文）:
```
178:		<_value_scrolled_to>
179:			<!-- copy old value -->
180:			<sub>
181:				<copy src="sibling(horizontal_scroll_left)" trait="clicked"/>
182:				<mul src="parent()" trait="user3"/>
183:			</sub>
184:			<add>
185:				<copy src="sibling(horizontal_scroll_right)" trait="clicked"/>
186:				<mul src="parent()" trait="user3"/>
187:			</add>
188:			<add>
189:				<copy src="sibling(horizontal_scroll_rightside)" trait="clicked"/>
190:				<sub src="sibling(horizontal_scroll_leftside)" trait="clicked"/>
191:				<mul src="parent()" trait="user4"/>	<!-- jump distance -->
192:			</add>
193:			<add src="me()" trait="user9"/>
194:			<add src="parent()" trait="user5"/>
195:			<max src="parent()" trait="user1"/>
196:			<min src="parent()" trait="user2"/>
197:		</_value_scrolled_to>
```

#### 1-e. 4 本の共通構造

- 先頭に `<add>`/`<sub>`（**基数 = 現在値**）があり、コメントに `<!-- copy old value -->` とある。つまり **累積器**（`_value_scrolled_to := 直前値 + Δ`）。`copy` ではなく `add`/`sub` で始まるのが 4 本共通。
- Δ = (下/右 アロー `clicked` − 上/左 アロー `clicked`)×`user3` + (下/右 サイド `clicked` − 上/左 サイド `clicked`)×`user4` + (`marker.user9` + `user10`)×`user3` + `parent.user5` + `parent.user10`。
- 端は `<min>`/`<max>` で clamp: 縦 2 本は `<min>(user2−user1)` の後に `<max> 0`、横 2 本は `<max> user1` の後に `<min> user2`。実効範囲は縦 `[0, user2−user1]`（上端がリスト末尾）、横 `[user1, user2]`。
- 供給は必ず `child(<prefix>_scroll_marker)._value_scrolled_to` → バー `user7`。**バー自身は値を持たず、マーカーの計算値を中継するだけ**。

### 2. 上下アロー／サイドの `<id>` と slot3

#### 2-a. `<id>` は全部 `&generic;`（= -1）

```
grep -n '<id> &generic; </id>' prefabs/*scroll.xml
vertical_scroll.xml:4,48,61,79,94
horizontal_scroll.xml:2,56,74,97,116
vert_floating_scroll.xml:3,37,50,68,80
horiz_floating_scroll.xml:3,78,92,111,133
```
`vertical_scroll.xml` の内訳: `:4` バー本体（親メニューが `20` 等で上書き）、`:48` topside、`:61` bottomside、`:79` top アロー、`:94` bottom アロー。**アロー・サイドは 4 枚とも `&generic;` のまま**（どのメニューも上書きしない）。
マーカーだけは動的 id `:109 <id> <copy src="parent()" trait="user6"/> </id>`（race は `user6=21`、inventory は `12`）。

`&generic;` の実体は exe の登録テーブルで **-1**:
```
58a1c0:	push   esi
58a1c1:	push   0xffffffff
58a1c3:	push   0xa6aae0        ; "&generic;"
58a1ca:	call   0x58a0a0        ; (name, value) 登録
```
同関数 `0x58A1C0` 内の他エントリ: `&false;`=1（`0x58a1cf`）、`&true;`=2（`0x58a1dd`）、`&left;`=1、`&scale;`=4。
→ `[確定(命令)]` **上下アロー・サイドの id は -1**。

#### 2-b. `clicked` の dispatch（`0x57FC27` は「クリックコマンドの分岐」であって、id 表ではない）

関数 head `0x57FC13`（直前 `0x57FC10 c2 0c 00 ret 0xc` / `int3`）。`eax` = コマンド id を `0xFDD` → `0xFE1` の順に比較する直列チェーン。`0x57FC27` は **`cmp eax,0xfe1; jne 0x57fd57`** の 1 命令。

`0xFE1`(=clicked) 側 `0x57FC32-0x57FCC4` 全 16 命令:
```
57fc32:	push   0xfe5                 ; clicksound
57fc37:	mov    ecx,edi
57fc39:	call   0x588bd0            ; GetFloat(tile, 0xfe5)
57fc3e:	call   0x9828c0            ; ftol
57fc43:	cmp    eax,ebp
57fc45:	je     0x57fc50
57fc47:	push   eax
57fc48:	call   0x57de50            ; クリック音
57fc50:	push   0xfe2                 ; clickcountbefore
57fc57:	call   0x588bd0
57fc5c:	fadd   QWORD PTR ds:0xa2f928 ; +1.0
57fc70:	push   0xfe3                 ; clickcountafter
57fc75:	call   0x58ceb0            ; SetFloat(tile, 0xfe3, before+1)
57fc7a:	fld1
57fc80:	push   0xfe1                 ; clicked
57fc87:	call   0x58ceb0            ; SetFloat(tile, 0xfe1, 1.0)
57fc8c:	fldz
57fc92:	push   0xfe1
57fc99:	call   0x58ceb0            ; SetFloat(tile, 0xfe1, 0.0)
57fc9e:	mov    ecx,edi
57fca0:	call   0x5898f0            ; tile → menu コンテナ
57fca5:	mov    ebp,eax
57fca7:	mov    ebx,[ebp]
57fcaa:	push   edi
57fcab:	push   0xfa8                 ; id
57fcb0:	mov    ecx,edi
57fcb2:	add    ebx,0xc                 ; slot3
57fcb5:	call   0x588bd0            ; GetFloat(tile, 0xfa8) = クリックされた tile の id
57fcba:	call   0x9828c0            ; ftol
57fcbf:	mov    edx,[ebx]
57fcc1:	push   eax                   ; arg1 = id
57fcc2:	mov    ecx,ebp
57fcc4:	call   edx                   ; slot3(menu, id)
```
→ `[確定(命令)]` slot3 に渡るのは **クリックされた tile の id（`0xFA8`）を ftol した整数**。アローは id=-1 なので、この dispatch でアロー専用ハンドラに到達しない。

**slot3 側は id を自分の XML の id と比較する**ことの実例（BookMenu slot3 = `0x595FC0`）:
```
595fc0:	mov    eax,[esp+0x4]
595fc4:	cmp    eax,0x1f          ; 31
595fca:	jne    0x595fd5
595fcc:	call   0x595f30
595fd5:	cmp    eax,0x20          ; 32
595fda:	mov    ecx,[esi+0x30]
```
`book_menu.xml:257 <id> 31 </id>`（`book_exit`）、`:152 <id> 32 </id>`（`book_take`）と一致。
→ `[確定(命令)]` **slot3 = 「クリックされた tile の id」を受けるハンドラで、各メニューは自前の id と比較する**。アロー（-1）を引くハンドラは存在しない（`&generic;` は「id 無し」の意味）。

#### 2-c. `clicked` は 1 フレーム pulse（1.0 → 少数命令 → 0.0）で、読むコードは 0

`push 0xfe1` は exe 全体で **11 件**、内訳は **5 対（10 件）が SetFloat の 1.0/0.0 ペア**、残り 1 件が trait 名登録（`0x58a9d9`）。
**`GetFloat(tile, 0xFE1)` は 0 件** `[確定(アドレス)(negative)]`（＝ `clicked` を C++ が読む経路は無い。読むのは XML 評価器だけ）。
ペアの位置: `0x57fc80/0x57fc92`、`0x580ec1/0x580ed3`、`0x580fb5/0x580fc7`、`0x58110b/0x58111d`、`0x5825e4/0x5825fa`。すべて「1.0 を書く →（clicksound/clickcount の数命令）→ 0.0 を書く」。

`clicked` が XML に効くには、1.0 を書いた瞬間に依存先が再評価される必要がある。値系の実測:
- `GetFloat` = `0x588BD0`（`[tile+0x18]` のソート済み連結リストを線形探索、見つからなければ `fldz`。**`0x58BEE0` を call しない**＝読むだけでは評価しない）
- `SetFloat` = `0x58CEB0` → `0x58B220`（値レコード検索）→ `0x58CA00`。`0x58CA00` は値が変われば `[value+4]` を書き、`0x58CA40 call 0x58BEE0`（評価器）を呼ぶ。同値なら何も書かずに戻る（`0x58ca0e-0x58ca1d`）。
- `0x58BEE0`（評価器）の caller は **8 件のみ**（`0x58beca`/`0x58ca40`/`0x58cb48`/`0x58cbcf`/`0x58cc35`/`0x58cc4a`/`0x58cd15`/`0x58cfc2`）＝すべて値レイヤ内。フレーム毎の全走査 call は見当たらない。
- 依存はタイル横断（`0x58BEE0` 系が吐く文字列: `0xA6AB42 "Loop Involves Tiles:"` / `0xA6AB5E "ERROR: Loop Detected"` / `0xA6AAFD "All references targeting %s have been nullified."`）→ 参照グラフ + 循環検出を持つ。

→ `[部分確定]` 「SetFloat(clicked,1.0) が依存先（バー `user7` → マーカー `_value_scrolled_to`）を再評価させ、その 1 回だけ step/jump が積まれる。直後の 0.0 は Δ=0 の再評価」という構造。**呼出順の実測は §未確認**。

#### 2-d. アローキー／ホイールは `xscroll` 経由で `user5` に pulse

`0x57F9F0`（別関数。head 確認済み）`:0x57FA00`〜:
```
57fa00:	push   0xff6            ; xlist
57fa07:	call   0x588bd0         ; GetFloat(menu, xlist)
57fa0c:	fcomp  QWORD PTR ds:0xa69070
57fa17:	jp     0x57fa79         ; 0 なら skip
57fa21:	push   0xff5            ; xscroll
57fa2a:	call   0x58e3b0         ; ref 解決 → 対象 tile (ebx)
57fa35:	fld    DWORD PTR ds:0xa6906c
57fa3f:	push   0xfb3            ; user5
57fa46:	call   0x58ceb0         ; SetFloat(target, user5, const)
57fa4b:	push   0xff5
57fa57:	call   0x588bd0         ; GetFloat(menu, xscroll)
57fa5b:	push   0xfb3
57fa62:	call   0x58ceb0         ; SetFloat(target, user5, xscroll値)
57fa67:	fldz
57fa6d:	push   0xfb3
57fa74:	call   0x58ceb0         ; SetFloat(target, user5, 0.0)
```
対応 XML: `race_sex_menu.xml:165` / `:284` `<xscroll> <ref src="race_scroll_bar" trait="user5" /> </xscroll>`（`vertical_scroll.xml:143 <add src="parent()" trait="user5"/>` が受け取る）。
→ `[確定(命令)]` キー/ホイールは「対象 tile の `user5` に ±値を 1 回書いて 0 に戻す」pulse。**累積は XML 側の `<add parent().user5>` が行う**。

### 3. バーのドラッグ（`user4` とは別機構）

**ドラッグ有り。** エンジン側の共通ハンドラ `0x5934F0`（メッセージ `0xC` のときだけ動く: `0x5934f3 cmp DWORD PTR [esp+0xc],0xc; jne 0x5935b4`）。

```
5934f0:	sub    esp,0x8
5934f3:	cmp    DWORD PTR [esp+0xc],0xc
593501:	push   0x1 / push 0x0 / call 0x582160   ; manager
593510:	call   0x57d7f0        ; float を返す移動量ヘルパ（役割は推定）
593515:	fstp   QWORD PTR [esp+0x8]
593519:	call   0x57d7f0
59351e:	fmul   QWORD PTR ds:0xa2faa0   ; 感度
593524:	fadd   DWORD PTR [edi+0x28]
593527:	fsubr  QWORD PTR [esp+0x8]
59352b:	call   0x9828c0        ; ftol → px
593530:	fld    DWORD PTR [esi+0x8c]   ; 累積 [this+0x8C]
59353d:	fiadd  DWORD PTR [esp+0x14]   ; + px
593541:	fstp   QWORD PTR [esp+0x8]
593545:	call   0x588cf0        ; 絶対 y（[esi+0x64] = marker tile）
59354a:	fsubr  QWORD PTR [esp+0x8]     ; 累積 − absY
593551:	push   0xfb6           ; user8 = 1 行あたり px
59355a:	call   0x588bd0        ; GetFloat(marker, user8)
59355f:	fdivr  QWORD PTR [esp+0x8]     ; (累積 − absY) / user8 = 行数
593574:	push   0xfb7           ; user9
593579:	call   0x58ceb0        ; SetFloat(marker, user9, 番兵 -1e9)
59358b..0x59359b: 行数を int 化 → SetFloat(marker, user9, 行数)
5935a0..0x5935ae: fldz    → SetFloat(marker, user9, 0.0)
```
- `[this+0x60]` = バー tile、`[this+0x64]` = マーカー tile、`[this+0x8C]` = ドラッグ累積 px（`[部分確定]`。フィールド名は未確定、役割は命令列から）。
- `0x5934F0` と `0x5935C0` は関数ポインタ表 `0xA6B1C0` の **+0x14（slot5）/ +0x1C（slot7）** に格納（`0xA6B1D4` / `0xA6B1DC`）。同表は `vtable[-1]=0x60CF60` を持つが **0xA6B1C0 を指す dword は 0 件**（vtable ストアが無い）→ クラス名は未確定。
- `0x5935C0`（slot7）は逆方向: `GetFloat(bar=[+0x60], user7)` → int 化（`imul 0x77777777` + `sar 6` の除算）→ `SetFloat(marker, user9, n)` → `0` → `user7` と比較し差があれば vtable+0x14 を call。

**`user4` は jump（トラッククリック）でありドラッグではない**（`0x5934F0` は `0xFB2`(user4) を 1 度も push しない）。jump は XML 側 `(bottomside.clicked − topside.clicked) × user4`（§1-a `:133-137`）でのみ実装される。

### 4. 一覧側が `user7` を読む式（y シフト）

```
race_sex_menu.xml:265-271
265:				<copy> 0 </copy>
266:				<sub>
267:					<copy src="race_scroll_bar" trait="user7"/>
268:					<mul> 93 </mul>
269:				</sub>
270:				<onlyif src="me()" trait="visible"/>
```
```
class_menu.xml:125-130
125:				<y>
126:					<copy> 0 </copy>
127:					<sub>
128:						<copy src="class_list_scroll_bar" trait="user7" />
129:						<mult> 50 </mult>
130:					</sub>
```
```
book_menu.xml:403-410
403:			<rect name="book_scroll_pane">
...
406:					<sub src="vertical_scroll" trait="user7"/>	<!-- current scroll value -->
407:					<mult> 33 </mult>							<!-- height of lines -->
```
→ `[確定(XML)]` **一覧の移動は「行高 × user7 を y から引く」= y シフト**。行高は race 93 / class 50 / book 33 とメニュー固有。

### 5. 他メニューの同型・別型

供給側は**同型**（共有 prefab）:
```
grep -l "vertical_scroll.xml|horizontal_scroll.xml|vert_floating_scroll.xml|horiz_floating_scroll.xml" *.xml
book_menu.xml, chargen/class_menu.xml, chargen/race_sex_menu.xml, chargen/skills_menu.xml,
class_menu.xml, container_menu.xml, dialog/alchemy.xml, dialog/dialog_menu.xml,
dialog/enchantment.xml, dialog/enchantmentsetting_menu.xml, dialog/sigilstone.xml,
dialog/spell_purchase.xml, dialog/spellmaking.xml, main/inventory_menu.xml,
main/magic_menu.xml, main/map_menu.xml, main/stats_menu.xml, negotiate_menu.xml,
options/audio_menu.xml, options/controls_menu.xml, options/downloads_menu.xml,
options/gameplay_menu.xml, options/load_menu.xml, options/save_menu.xml,
options/video_menu.xml, options/xcontrols_menu.xml, prefabs/item_listing.xml,
quantity_menu.xml, recharge_menu.xml, repair_menu.xml, sleep_wait_menu.xml
```
全メニューのバーは `<include>` で同じ `_value_scrolled_to` を持ち、`user7` に中継する（`book_menu.xml:366`、`inventory_menu.xml:1028-1036` の `inv_scroll_bar` = `id 11` / `user6 12`、`container_menu.xml:537` の `cont_scroll_bar`）。

消費側は **2 型**:
- **(A) y シフト型**: `-user7 × 行高` を `<y>` に置く（book 33 / class 50 / race 93 / skills 等）。
- **(B) listclip 型**: 行を `listindex` で絶対配置し、`<listclip>` で表示窓を `[user7, user7+user8)` に切る。
```
inventory_menu.xml:2037-2045
2037:				<copy src="me()" trait="listindex"/>
2038:				<gte>
2039:					<copy src="inv_scroll_bar" trait="user7"/>
2040:					<add src="inv_scroll_bar" trait="user8"/>
2041:				</gte>
2042:				<or>
2043:					<copy src="me()" trait="listindex"/>
2044:					<lt src="inv_scroll_bar" trait="user7"/>
2045:				</or>
            </listclip>
2053-2055: <y> <copy src="me()" trait="listindex"/> <mult src="me()" trait="height"/> </y>  (repeatvertical)
```
→ 供給 = 同型（4 prefab 共有）、消費 = (A) y シフト / (B) listclip の 2 型。inventory/container の `user7` は主に header カウンタ（`:633` 以下、`container_menu.xml:581` 以下）と listclip 窓に使う。

---

## 判定

- 条件1（`_value_scrolled_to` を持つテンプレート全数と式の全文）: **PASS** — 4 本（vertical / horizontal / vert_floating / horiz_floating）、`:126-150` / `:154-173` / `:107-130` / `:178-197` の全文を §1 に掲載。`master_menu_file.txt` の 14 件は同 4 本の連結。
- 条件2（アローの `<id>` と slot3 ハンドラ、clicked の経路）: **PASS** — `&generic;`=-1（`0x58A1C3`）、`0x57FC27` は `0xFE1`(clicked) 分岐、`ftol(id)` を slot3 に渡す、slot3 は id 比較（BookMenu `0x595FC0` vs `0x1F/0x20`）。
- 条件3（ドラッグ有無の 1 行）: **PASS** — **ドラッグ有り**（`0x5934F0`、msg `0xC`、`user8`→行数→`user9`）。`user4` はドラッグでなく jump。
- 条件4（一覧の `user7` 読み = y シフト）: **PASS** — race `:265-269`（×93）/ class `:125-130`（×50）/ book `:403-410`（×33）。
- 条件5（同型・別型）: **PASS** — 供給は同型（4 prefab を 31 XML が include）、消費は (A) y シフト / (B) listclip の 2 型。
- 陰性対照: **PASS**（§陰性対照）。

---

## 陰性対照

1. **grep が空振りしていないことの確認（prefab 非該当）**
```
grep -c _value_scrolled_to prefabs/button_long.xml   -> 0
grep -c _value_scrolled_to prefabs/vertical_scroll.xml -> 4
grep -c _value_scrolled_to scroll_menu.xml           -> 0
```
`button_long.xml` は非スクロール template（0 件）で、同じ grep が `vertical_scroll.xml` では 4 件を返す。`scroll_menu.xml`（45 B）は中身が `<!-- SNOT USED - SEE BOOK MENU 2nd HALF -->` の 1 行のみ。

2. **`0x5B6CC4` が MapMenu slot4 であることの再確認（LE 絶対検索 + dump）**
```
python3 (struct.pack('<I', 0x5B6C90)) -> 出現 1 件: file offset 0x66BEAC = VA 0xA6CCAC
   vtable base 0xA6CC9C（0xA6CCAC − 0x10）= slot4
   vtable[-1] = 0xAC27B0 (COL) -> TypeDescriptor 0xB14398 -> ".?AVMapMenu@@"
python3 (struct.pack('<I', 0x5B6CC4)) -> 出現 0 件（関数内部アドレスなのでデータ出現は無い）
```
→ `0x5B6CC4` = `0x5B6C90`（MapMenu slot4）内の `push 0xfb5`。**スクロールではない**（前レーンの反証を dump/LE の両方で裏取り）。

3. **`clicked` を読む C++ が 0 件**
```
grep -c "push   0xfe1" objdump_text.txt -> 11
内訳: 5 対（0x57fc80/0x57fc92, 0x580ec1/0x580ed3, 0x580fb5/0x580fc7,
      0x58110b/0x58111d, 0x5825e4/0x5825fa）+ 1 件 0x58a9d9（trait 名登録）
→ GetFloat(0x588BD0) に渡す 0xfe1 は 0 件
```

---

## 未確認

- `SetFloat(clicked, 1.0)` が**どの時点で**バー `user7`／マーカー `_value_scrolled_to` の再評価を起動するか（依存グラフの走査順）。`GetFloat(0x588BD0)` は評価を起こさず、`SetFloat` 経由の `0x58CA40 call 0x58BEE0` だけが評価器を呼ぶ、までは確定。1 click = 1 回の加算になるかは未実測。
- `&generic;`(-1) にローダが自動 id を振るか（`MUST change` コメントがあるため、id を書き換える経路の有無）。アローが slot3 に到達しないことは id=-1 前提。自動採番があれば §2-a の結論は変わる。
- `0x5934F0` の `user9` 3 連続書込み（番兵 ≈ -1e9 → 行数 → 0.0）が累積器とどう整合するか。番兵の意味（`0xA6B1F0` を float で読む値）は未確定。
- `0x5934F0` / `0x5935C0` を所有するクラス名。`0xA6B1C0` は関数ポインタ表で、当該アドレスを指す dword が 0 件（vtable ストアなし）。
- フレーム毎に全タイルを評価するパスがあるか（`0x58BEE0` の caller 8 件は全て値レイヤ内で、フレーム走査 call は見つからない）。

## 次

1. `0x58BEE0`（評価器）の参照走査を実測し、「`clicked` 1.0 書き込み → `_value_scrolled_to` 再評価」の到達を確認する（本レーン最大の残点）。
2. `&generic;`(-1) のタイル生成時に id を採番するコードがあるか（`SetFloat(0xFA8)` の writer を `0xFA8` 直後が `0xFFFFFFFF` 比較の site で洗う）。
3. `0x5934F0` の番兵値 `0xA6B1F0` と `_value_scrolled_to` の `<add me().user9>` の相互作用を、`0x58CA00` の同値 skip 条件と合わせて机上検算する。

## 追記（2026-12-24, v1039 / #256）

- `0x5934F0` / `0x5935C0` のクラスは **AlchemyMenu**（vtable `0xA6B1B4`、COL `0xAC1E34` → TD `0xB13E28` = `.?AVAlchemyMenu@@`）。`0x5934F0` = slot8 `+0x20`（`0xA6B1D4`、msg 0xC drag）、`0x5935C0` = slot10 `+0x28`（`0xA6B1DC`）。上記「`0xA6B1C0` は関数ポインタ表・クラス不明」はオフセットずれ（`0xA6B1C0` は slot3 = `0x595080`、`0xA6B1BC` は slot2 stub `0x60CF60`）。`[確定(命令)]`
- clicked pulse の評価順は `SetFloat` 内 `0x58CA40 call 0x58BEE0(1)` の同期呼び出しで確定（1.0 書込で Δ 1 回、直後の 0.0 書込は Δ=0）。評価器は `0x58BF74 fld [esi+4]` で現在値を acc 初期値にする（v1039 §1-a）。
