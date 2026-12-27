id: v1039
title: v1039 — #256 スクロール真の供給元（XML データフロー＋メニュー別 vtable スロット）と X-1 残点
claim: スクロールは単一の engine 実装ではなく、(1) XML 4 prefab の `_value_scrolled_to` 式が現在値・min/max clamp・arrow/jump/step を計算し、(2) クリックは `0x57FC13` の `clicked` 1.0→0.0 pulse、ホイール/キーは `0x57F9F0` の `user5` pulse、(3) ドラッグは各メニュークラスの vtable slot8（msg 0xC）が marker.user9 または bar.user5 を直接書く。`SetFloat`（0x58CEB0→0x58CA00）は書き込むたびに 0x58BEE0 を同期評価するので pulse 1 回 = 1 step/jump。v872 が不明とした 0x5934F0/0x5935C0 は AlchemyMenu vtable（0xA6B1B4）slot8/slot10。X-1: MapMenu +0x5c = map_world_icon_paper(id42)、+0x4c = map_focusBox(id23)。pane の listindex(0xFAA):=childcount-1 は RaceSex XML/C++ に consumer 0。visible は真=2.0/偽=1.0 で、1.0（&false;）が非表示。
status: confirmed
kind: 部分確定
targets: 0x5B6C90, 0x5B6670, 0xA6B1B4, 0x5934F0, 0x5935C0, 0x58CA00, 0x58CA40, 0x58BEE0, 0x58BF74, 0x57FC80, 0x57FC92, 0x57F9F0, 0x5C4340, 0x5C4421, 0x579172, 0x57EA20, 0xA2F948, 0xA379B4
evidence: 確定(命令), 確定(XML), 部分確定
created: 2026-12-24
split: none

# v1039 — #256 スクロール真の供給元と X-1 残点

計測日: 2026-12-24。read-only 解析。`app/`・`rust/`・`tools/` 非編集。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
対象 XML: `tools/BSAFileExtractor/extracted/menus/` の 4 scroll prefab・`book_menu.xml`・`chargen/race_sex_menu.xml`・`main/map_menu.xml`。
参照: `tmp/re/v872_ae_scroll.md`、`tmp/re/v713_scroll_consume.md`、`tmp/re/v800_user3_persistence.md`、`tmp/re/v910_scroll_layout.md`、`tmp/re/x_scroll_visible_890.md`、`tmp/re/v676_toggle_parts.md`、`tmp/re/v690_disablefade_mouseover.md`。

## 1. 裁定: スクロールの供給元は「XML データフロー＋メニュー別 C++ スロット」

### 1-a. 中核は XML 式の同期再評価（命令）

- `SetFloat` = `0x58CEB0` → `0x58B220`（値レコード解決）→ `0x58CA00`。`0x58CA00` は新旧値を比較し、変われば `[node+4]` に書いて **`0x58CA40 call 0x58BEE0(1)` を同期的に呼ぶ**（`58CA34 fstp [esi+4]` / `58CA40 call 0x58BEE0`）。数値 trait は同値なら skip（`0x58CA17: cmp word [esi+0x18],0xFDE` の型 0xFDE=string だけは同値でも書込・評価経路に入るが、clicked 0xFE1 は該当しない）。
- 評価器 `0x58BEE0` は **ノードの現在値 `[esi+4]` を acc に積み**（`58BF74 fld dword [esi+4]`）、子式を畳んで書き戻す。→ `_value_scrolled_to` の先頭 `<add>` は「現在値 + Δ」の累積。
- `clicked` pulse: `0x57FC13` の 0xFE1 分岐が `0x57FC80 SetFloat(clicked,1.0)` → 数命令 → `0x57FC92 SetFloat(clicked,0.0)`。
  1.0 書き込み時に同期再評価が走り Δ×1 を加算、0.0 書き込み時は Δ=0 で再評価しても値不変。
  **1 click = 1 step（user3）または 1 jump（user4）**。`[確定(命令)]`
- ホイール/キー: `0x57F9F0` が対象 tile の `user5`(0xFB3) に「定数 → xscroll 値 → 0.0」を SetFloat（`0x57FA3F..0x57FA74`）。prefab 式の `<add src="parent()" trait="user5"/>` で無倍率加算。同じく同期再評価。`[確定(命令)]`

### 1-b. user1/2/3/4/5/7/9 の消費は XML prefab + メニュー別スロット

| 入力 | 経路 | 実体 |
|---|---|---|
| arrow clicked | XML `(bottom.clicked − top.clicked) × user3` | `0x57FC13` の clicked 1→0 pulse |
| side clicked | XML `(bottomside.clicked − topside.clicked) × user4` | 同 clicked pulse（jump 専用） |
| wheel/keys | `0x57F9F0` → 対象 tile.user5 pulse → XML `<add parent().user5>` | C++ helper |
| drag | 各メニュー vtable slot8（`arg==0xC`）が marker.user9 または bar.user5 を SetFloat | メニュー別 (下記) |
| min/max clamp | XML `<min>`/`<max>`（`user1`/`user2`） | 4 prefab の式 |
| current value | marker `_value_scrolled_to` → bar `user7` | XML copy |
| 表示 | y-shift（book/class/race 等）または listclip（inventory/container） | XML |

- **Drag は AlchemyMenu では `0x5934F0`（slot8）**: `0x5934F0` は AlchemyMenu vtable `0xA6B1B4` の `+0x20`（`0xA6B1D4`）、`0x5935C0` は `+0x28`（`0xA6B1DC`、slot10）。RTTI は COL `0xAC1E34` → TD `0xB13E28` = `.?AVAlchemyMenu@@`。
  v872 が「`0xA6B1C0` の関数ポインタ表（クラス不明）」としたのは 4 バイトずれ（`0xA6B1C0` は slot3 `0x595080`、`0xA6B1BC` は slot2 stub `0x60CF60`）。`[確定(命令)]`
- 同型のメニュー別コピー: BookMenu slot8 `0x595CD0` は bar.user5（無倍率経路）、slot10 `0x595DA0` が bar.user7 読みと marker.user9 書き（v910）。Container `0x597BD0` / Magic `0x5B1590` も slot8 が marker.user9 を書く（v910 の既存記録）。→ 「engine 共通 scrollbar」は無く、**各メニュークラスの vtable 実装**がドラッグを処理し、数値の流れと clamp は XML が持つ。

### 1-c. 4 prefab の式（個別・v872 §1 の再確認）

- **vertical_scroll.xml:126-150**: 現在値 + `(bottom−top)clicked×user3` + `(bottomside−topside)clicked×user4` + `(me.user9 + me.user10)×parent.user3` + `parent.user5` + `parent.user10`。clamp は `<min>(parent.user2−parent.user1)` の後に `<max>0` → `[0, user2−user1]`。
- **vert_floating_scroll.xml:107-130**: 同型だが `parent.user10` 項なし（`(me.user9+me.user10)×parent.user3` + `parent.user5`）。clamp `[0, user2−user1]`。
- **horizontal_scroll.xml:154-173**: 現在値 + `(right−left)clicked×user3` + `(rightside−leftside)clicked×user4` + `me.user9`（無倍率） + `parent.user5`。clamp `<max>parent.user1` → `<min>parent.user2` = `[user1, user2]`。`me.user10`/`parent.user10` 項なし。
- **horiz_floating_scroll.xml:178-197**: horizontal と同型（`me.user9` 無倍率 + `parent.user5`、user10 項なし）。clamp `[user1, user2]`。
- 共通: bar `user7` は marker `_value_scrolled_to` の copy のみ。bar 自身は計算しない。`[確定(XML)]`

## 2. X-1 残点の確定

### 2-a. MapMenu `[+0x5c]` / `[+0x4c]` の表示タイル

MapMenu の SetElement `0x5B6670` は arg1 id を byte table `0x5B67AC` → jump table `0x5B6758` でフィールドへ振り分ける（`0x5B6670..0x5B6753`）。実読結果:

```text
arg1 id 42 (0x2A) -> 0x5B6710 -> [this+0x5c]
arg1 id 23 (0x17) -> 0x5B66E8 -> [this+0x4c]
```

- `map_menu.xml:165-166` `<image name="map_world_icon_paper"><id> 42 </id>` → **`[+0x5c]` = `map_world_icon_paper`**（マップアイコンのポップアップ紙・文字）。
- `map_menu.xml:156-158` `<rect name="map_focusBox"><id> 23 </id>` → **`[+0x4c]` = `map_focusBox`**（選択枠）。
- クリック handler `0x5B6C90`（MapMenu slot4）: id 0x2B=43（`map_world_icon` template `:1521-1522`）と id 0x31=49（`map_local_icon` `:1679-1680`）は `[this+0x5c]`（map_world_icon_paper）の x/y/depth/string/visible を更新。id 0x33=51（`map_item` template `:771-772`）と id 0x34=52 は `[this+0x4c]`（map_focusBox）を更新。既存 v890 の「`[+0x5c]`/`[+0x4c]` 不明」は解消。`[確定(命令)+XML]`

### 2-b. `pane.listindex(0xFAA) := childcount-1`

- 生産者: RaceSex pane builder `0x5C4340` は `race_template_pane`（文字列 `0xA6D2DC`）を生成し、
  `0x5C43F5 SetFloat(pane,0xFA8=id,paneIndex)`、`0x5C4403 GetFloat(parent,0xFD0=childcount)` → `0x5C4413 fsub 1.0` → `0x5C4421 SetFloat(pane,0xFAA=listindex,childcount-1)`、`0x5C4435 SetFloat(pane,0xFAE=user0,paneIndex)`。
- 消費: RaceSex XML が `trait="listindex"` を読むのは row template（`race_template_button` :305/:330、`race_template_toggle` :410/:455、`race_template_slider` :571/:606、`race_template_text` :693）のみ。**`race_template_pane`（:247-291）は listindex を読まない**。RaceSex C++ の GetFloat(0xFAA) site は 0（0x5C4xxx-0x5CExxx に Get なし。Set は 0x5C4421/4556/4704/48D6/94CD の 5 箇所）。→ **pane 自身の listindex 書き込みは consumer 0 の予約値**（行 template の listindex は各 builder が同様に書くので消費される）。`[確定(命令)(negative)]`＋`[確定(XML)]`

### 2-c. `visible` の極性

- 比較 handler（`gt`/`lt`/`eq`）は **真=2.0 / 偽=1.0**（`0x58C4DD` が default 2、不成立で 1。v676 の 0x58C4DD 実読と一致）。boole トークンは `&true;=2.0`、`&false;=1.0`（`0x58A1C0` 登録）。
- `visible`(0xFA1) の consumer `0x579172`: `GetFloat(tile,0xFA1)` → `fcomp [0xA2F948]`（実値 `1.0f`）。等しい（`&false;`）なら `return 0`（非表示）、等しくなければ `return 1`（表示）。`0x57EA20` の強制書込も `|fade|<1` で **1.0（非表示）**、それ以外 **2.0（表示）**。
- したがって `<visible><eq .../></visible>` は **成立→2.0→表示、不成立→1.0→非表示**。v890 §未確認の「成立=1.0」は逆で、正しくは上記。`[確定(命令)]`

## 3. 判定表

```text
条件                                                         判定   根拠
-----------------------------------------------------------  -----  ---------------------------------------
1 スクロール値の供給元が engine 単一実装でないこと            PASS   §1（XML 4 prefab + メニュー別 slot8/10）
2 clicked 1 pulse = 1 step/jump の同期評価順                  PASS   §1-a（58CA00→58CA40→58BEE0、58BF74）
3 0x5934F0/0x5935C0 のクラス帰属が AlchemyMenu               PASS   §1-b（vtable 0xA6B1B4 slot8/10）
4 MapMenu +0x5c/+0x4c が id42/id23 の要素と一致              PASS   §2-a（0x5B6670 分岐 + XML 行）
5 pane.listindex の consumer が 0                            PASS   §2-b（XML/C++ 読み 0）
6 visible は 1.0=&false; 非表示 / 2.0=&true; 表示             PASS   §2-c（0x579172・0x58C4DD・0x57EA20）
```

## 4. 未確認・残点

- `xscroll`/`listindex` を入力コマンド処理（キー/ホイールのフォーカス移動）側で読む C++ 経路は、`GetFloat(0xFAA)` 29 sites のうち RaceSex 以外に存在するが、Menu 入力処理本体（`0x581390` 等）との対応は未全数。今回の「スクロール真の供給元」には不要（数値移動は XML 式で確定）。
- 人物/メニューごとの 4 prefab の実効 clamp 値（race user2=21 等）の全数表は既存 v634/v692/v872 に散在。本票では式の確定まで。
- `0x57F9F0` の xscroll 入力がキーボードかホイールかの区別は v872 のまま（軸名は未確定）。

## 5. 次

- port のスクロール移植は「`_value_scrolled_to` 式（累積・clamp）＋ y-shift/listclip 型」を照合先にし、C++ のドラッグ換算はメニュー別 slot8 の実装（Book は bar.user5、Alchemy は marker.user9）に合わせる。
- 既存 v872 の「クラス不明」「clicked 評価順」の 2 残点、v890 の `[+0x5c]`/listindex/visible の 3 残点は本票で解消。
