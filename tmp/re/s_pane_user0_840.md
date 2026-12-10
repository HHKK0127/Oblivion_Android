# s_pane_user0_840 — RaceSexMenu `user0` / pane テンプレート / 0x62 dispatch / [+0x68].user0 / 0x5898F0（レーン S）

- 対象: `Oblivion.exe` 1.2.0.416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`, read-only）
- dump: `/tmp/opencode/objdump_text.txt`（md5 `e32d8669108dab85c334ce1a8d6f9f7c`, 再生成なし）
- 走査基点 HEAD: `b30436ac6a526e8a4402996c8147815e1e229d6e`（執筆時 HEAD `327c4432…` の祖先。dump/exe は不変）
- probe: `/tmp/opencode/s/{esptrack,traits,sectglob,census2,user0_recv,user0_val}.py`
- 役割: read-only。`app/` `rust/` `tools/` 非接触。

## 事実

### 0. 先に確定した trait id ↔ name 対応（0x58A0A0 登録会）

`push <id>; push <name>; mov ecx,<table>; call 0x58A0A0` を機械抽出（`traits.py`）。今回関係する id:

| id | name | id | name |
|---|---|---|---|
| 0xFA1 | visible | 0xFDD | mouseover |
| 0xFA8 | **id** | 0xFE1 | clicked |
| 0xFAE | **user0** | 0xFE5 | clicksound |
| 0xFAF | user1 | 0xFF0 | xdefault |
| 0xFB0 | user2 | 0xFF6 | xlist |
| 0xFB1 | **user3** | 0xFF7 | xbuttona |
| 0xFB5 | **user7** | 0x1001 | xbuttonstart |
| 0xFB7 | **user9** | 0xFBB | user13 |

- `0xFA8`=`id`, `0xFAE`=`user0`（`0x58ac8d` の登録）、`0xFB1`=`user3`（`0x58acc0`）、`0xFB7`=`user9`（`0x58ad26`）。`[確定(命令)]`
- 注意: **`0xFB1..0xFBB` は user3..user13**（user1..user9 ではない）。user1..9 は `0xFAF..0xFB7`。

### 1. pane テンプレートの `<user0>` と評価器

`tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`:

- `:248` `<rect name="race_pane">` / `:249` `<id> 100 </id>`
- `:250-253`（`<visible>`）: `<copy src="me()" trait="user0"/>` ＋ `<eq src="RaceSexMenu" trait="user0"/>`
- **`:275` `<user0> 0 </user0>`** ← pane の user0 は **literal 0**（式なし）

`clicked + user3` の式は pane ではなく **button 行テンプレート** `:313-317`:

```
<user0>
    <add src="me()" trait="clicked"/>
    <add src="me()" trait="user3"/>
    <max> 0 </max>
</user0>				<!-- current index -->
```

評価器の書き込みは代入（`:＝`）:

- `0x58CEB0`（SetFloat）→ `0x58B220`（trait ノード解決）→ `0x58CA01` 本体。
- `0x58CA32 mov ecx,esi` / **`0x58CA34 fstp DWORD PTR [esi+0x4]`** → ノードの float 値へ**上書き代入**。
- したがって `<user0>` の評価結果は「加算で積む」のではなく「式の結果を代入」。式は `<add>` で 0 起点に clicked, user3 を加算し `<max> 0 </max>` で 0 以上に clamp。
- pane は literal 0（式なし）、button は literal 基数なし（0 起点の add 連鎖）。

C++ 側の RaceSexMenu 専用 user0 再計算 site（1つの実命令で確定）:

```
5cbb98 mov ecx,esi
5cbb9a call 0x5c3110        ; GetSectionTile(BSString{"sMain"})
5cbb9f mov ecx,eax
5cbba1 call 0x588bd0        ; GetFloat(section, 0xFA8='id')
5cbba6 push ecx
5cbba7 mov ecx,[esp+0x1c]   ; receiver
5cbbab fstp DWORD PTR [esp]
5cbbae push 0xfae           ; 'user0'
5cbbb3 call 0x58ceb0        ; SetFloat(receiver, user0, section.id)
```

→ **`RaceSexMenu.user0 := GetSectionTile("sMain").id`**（代入。`+= clicked` ではない）。`[確定(命令)]`

### 2. `0x5CBBAE` の receiver（pane か item か）

- `0x5CBBAE` は関数 **`0x5CA010`**（RaceSexMenu 構築）内。SEH プロローグ `0x5CA010 push -1 … sub esp,0x14`。
- `esp` 追跡（`esptrack.py`, プロローグ完了点 `0x5CA031` を基準 R）: `0x5CBBA7` の `esp = R-4`。よって `[esp+0x1c] = [R+0x18]`。`[確定(命令)]`
- `[R+0x18]` の唯一の書き込みは `0x5CA073 mov DWORD PTR [esp+0x18],ebx`（関数内 `esp+0x18]` は 1 箇所のみ）。
- `ebx` の出所: `0x5CA062 mov ecx,[esi+0x68]`（`esi`=RaceSexMenu 実体, `0x582160` の戻り）→ `0x5CA065 push 0xa6973c`（= `"Data\Menus\CharGen\race_sex_menu.xml"`）→ `0x5CA06a call 0x590420`。
- `0x590420` = **XML からメニューをロード＋構築**（`0x58DBD0` load, `0x590330` build, 戻り `ebp`）。戻りは構築済みメニュー根。
- したがって receiver は **load したメニュー根**（`race_pane` rect でも item tile でもない）。書き込み trait = **`user0`(0xFAE)**、値 = **section("sMain").`id`(0xFA8)**。`[確定(命令)]`
- この site は「メニュー既存なら `0x5CA046 jne 0x5CC1DD`（関数末尾 ret へ）」の**生成分岐の内側のみ**。既存時は実行されない（= 生成時 1 回）。

### 3. `0x5C3110` の正体

- `__thiscall`, `ret 0x8`（2 引数）。`this=ecx`, 第1引数 `[esp+0x1c]`（prologue 後）= 名前。
- 引数は `BSString`（8 byte: {`char* data`; `word len`; `word cap`}）。`0x419b10`+`0x4028d0` が `"sMain"` を構築（`0x4028d0` は `[edi]=buffer`, `[edi+6]=cap` の assign）。
- 本体は `0x98539f`（strcmp）で名前を比較し、一致した section のフィールドを返す:

| name(strcmp) | 戻り |
|---|---|
| `sMain` | `[this+0x40]` |
| `sRace` | `[this+0x44]` |
| `sHair` | `[this+0x48]` |
| `sFace` | `[this+0x4c]` |
| `sShape` | `[this+0x50]` |
| `sTone` | `[this+0x54]` |
| … | `…`〜`[this+0x90]` |

- 名前 globals: `0xb38f70`→`"sMain"`(0xa62964)/`"Main"`(0xa2fc44), `0xb38f78`→`"sRace"`, `0xb38f88`→`"sHair"` 等（静的初期化 `0x9f67fa` ほか、`sectglob.py`）。
- 戻り = **section tile ポインタ**。`.id`(0xFA8) はその tile の XML `<id>`。`[確定(命令)]`
- `RaceSexMenu.user0` の意味 = XML `:12` の注記「what pane/page is currently visible」どおり **現在表示中ページ（section）の `<id>`**。pane は `<visible>` で `me().user0 (=0)` と比較して表示可否を決める。

### 4. `0x62`(98) を dispatch `0x57FC27` に渡す site

- `0x57FC27` は関数 **`0x57F9F0`**（`push ebx; push ebp; push esi; push edi; mov edi,[esp+0x14]; …; mov esi,ecx`）内。引数 = (`Tile* arg1`, `int actionId` as arg2=`[esp+0x18]`)。`0x57FB38 jne 0x57FC27`（actionId != 0xFDD=mouseover の click 分岐）。
- `call 0x57F9F0` は **21 site**。各 site の actionId（`push` 2個の先頭）を全数列挙（probe 出力）:

| actionId (arg2) | 件数 |
|---|---|
| `0xFDD` (mouseover) | 8 |
| `0x0` (null tile / 無) | 11 |
| 動的（`push ecx/edx/eax`） | 2 |

- **`0x62` を渡す site は 0 件**。`[確定(アドレス)(negative)]`
- LE 実検: `push 0x62` は全 exe で **2 件のみ**（`0x5BAA0D` は `push …0x62; push 0xa6cd48("local_player")` の script 呼び出し、`0x856703` は `0x7e2370` への debug 呼び出し）。どちらも `call 0x57f9f0` の caller ではない。
- `0x62` が C++ 側で現れるのは **要素 id の比較**: `0x5CCBF4 cmp ebx,0x62`（`0x5CA010` 内）→ `0x5CCBF7 jne`、一致時 `0x5CCC12 call 0x5C91E0`（sex toggle ハンドラ）。他の `cmp …,0x62` は座標/範囲判定（`0x5FF569`, `0x6721A4/0x6721A9`）。
- XML 実検: `menus/` 配下（`master_menu_file.txt` 除く）に `<id> 98 </id>` は **0 件**。よって 98 は action id ではなく **C++ 内部の要素/値**。

### 5. `[manager+0x68].user0` を 2.0 以外へ戻す writer

- `SetFloat(id=0xFAE)` 全 120 site のうち receiver が `[reg+0x68]` は **1 site のみ**:
  ```
  57d50b fld DWORD PTR ds:0xa379b4      ; 0xa379b4 = 2.0f
  57d512 mov ecx,DWORD PTR [esi+0x68]
  57d518 push 0xfae
  57d521 call 0x58ceb0                  ; [esi+0x68].user0 := 2.0
  ```
- `0xa379b4` = `2.0f`（PE 実読）。`[確定(命令)]`
- receiver `[reg+0x68]` への user0 writer は **この 1 件のみ、値は常に 2.0**。**2.0 以外へ戻す writer は 0 件**。`[確定(アドレス)(negative)]`
- 文脈: 関数 `0x57D480`（メニュー表示/open 系, `[esi+0x1c].visible=1.0` → `0x58E870` → `[esi+0x68].user0=2.0` → `[esi+0x8]=1`）。復元・別値書き込みなし → **初回のみ（no restore）で確定**。

### 6. `0x5898F0` の `[+0x44]` と `[Menu+0x10]`

- selector 解決 `0x58B800`: `0x588FC0(name)`→id。**`cmp eax,0x6b`（id 0x6B = `"&last;"`, 登録 `0x58a2a4`）** の分岐が `last()`:
  ```
  58b84b mov ecx,esi
  58b84d call 0x5898f0        ; X = 0x5898F0(self)
  58b852 mov eax,DWORD PTR [eax+0x10]   ; last() = [X+0x10]
  ```
  → `last() = [[0x5898F0(self)] + 0x10]`。`[確定(命令)]`
- `0x5898F0` 本体:
  ```
  5898f7 mov eax,[esi+0x10]      ; [x+0x10] = parent
  5898fe cmp [eax+0x10],0        ; 親の親が 0 で止める
  ...
  589919 call [vtable+0xc]       ; 型判定
  58991b cmp eax,0x389           ; 型 0x389 のときだけ
  589922 mov eax,[esi+0x44]      ; 戻り = [tile+0x44]
  ```
  → `[x+0x10]`=**parent**（`parent()` selector `0x58B86D mov eax,[esi+0x10]` と一致）を根まで登り、型 0x389 の tile の `[+0x44]` を返す。
- `[+0x44]` の consumer:
  - `0x590420`（メニューロード）は `0x5898F0(menuRoot)` の戻り(=EDI) に子を attach（`0x5904ea call 0x584960(ecx=EDI, child)`, `0x5904ef mov BYTE [EDI+0x1c],1`）。→ **メニュー内容コンテナ**。
  - `0x5C3110` はこの戻りを `this` として `+0x40..+0x90` を section tile として解決。→ **section/page コンテナ**。
- `[Menu+0x10]`: menu/tile 側では `parent`（`0x58b86d`）。`last()` の `[X+0x10]` は「コンテナ X の `+0x10`」で、message_menu（`:133-134` `<copy src="last()" trait="y"/>`＋`<add ... trait="height"/>`＝直前メッセージの下端に置く）から、**直前に追加された子 tile**（最後の item）を指す軸と読める。ただしコンテナクラスの `+0x10` の役割は未確認。

### 7. SetFloat(user0..user13) census

`call 0x58CEB0` 直近の small `push 0x…` を id として全数抽出（`census2.py`）。receiver は直前 `mov ecx,…`。

| id | name | SetFloat 数 | 値の内訳（上位） |
|---|---|---:|---|
| 0xFAE | user0 | 120 | fild(idx):70, 2.0:13, 1.0:8 |
| 0xFAF | user1 | 110 | 1.0:23, fild:20, ret:16 |
| 0xFB0 | user2 | 103 | fild:40, -2.0:11, ret:10 |
| 0xFB1 | user3 | 127 | 0.0:24, fild:22, ret:21 |
| 0xFB2 | user4 | 74 | fild:17, -2.0:11, 0.0:10 |
| 0xFB3 | user5 | 174 | 0.0:59, fild:36, -99999.0:24 |
| 0xFB4 | user6 | 33 | fild:11, 0.0:6, 1.0:5 |
| 0xFB5 | user7 | 24 | fild:12, 0.0:4, 2.0:3 |
| 0xFB6 | user8 | 28 | 1.0:10, 2.0:8, fild:5 |
| 0xFB7 | user9 | 139 | 0.0:51, fild:46, -1e9:20 |
| 0xFB8 | user10 | 27 | fild:15, ret:6, 1.0:4 |
| 0xFB9 | user11 | 25 | fild:13, 1.0:5, ret:3 |
| 0xFBA | user12 | 17 | fild:9, 1.0:5, 2.0:2 |
| 0xFBB | user13 | 16 | 2.0:5, fild:4, 1.0:4 |

- receiver 分類（user0 例）: `esi`(22)/`edi`(20)/`ebx`(7)/`ebp`(5)＝this 系、`[esi+0x4]`(9)/`[esi+0x34]`(4)/`[esi+0x2c]`(4)/`[esi+0x178]`(4)＝取得 tile 系。
- **user0..user13 のいずれも engine(setter) writer が存在**（最小は user13=16）。`[確定(命令)]`
- `user7`(0xFB5)=24 writer（既知「engine 書込」を確認）。`user9`(0xFB7)=139 writer、`user8`(0xFB6)=28。scroll 束（user7=current 読み専用 / user8 / user9）で「engine が書かない」記述は**成り立たない穴**。

## 判定

- 条件1（pane に `<user0>` literal があるか/値）: **PASS** — `:275 <user0> 0 </user0>`。canon「`user0 = clicked + user3`」は **pane では成立しない**（pane は static 0、式なし）。`clicked+user3` は button 行 `:313-317` のみ。`[確定(命令)]`
- 条件1b（評価器 site の実命令と `:=` / `+=`）: **PASS（代入で確定）** — SetFloat core `0x58CA34 fstp [node+4]`＝上書き代入、`<add>` 連鎖は 0 起点。加えて RaceSexMenu 専用 site `0x5CBBAE` は `menu.user0 := section("sMain").id`。`[確定(命令)]`
- 条件2（`0x5CBBAE` receiver の同定）: **PASS** — receiver=`[R+0x18]`=`0x590420([RaceSexMenu+0x68], "…race_sex_menu.xml")` の構築済みメニュー根。pane rect でも item tile でもない。trait=`user0`(0xFAE)。`[確定(命令)]`
- 条件3（`0x5C3110` 正体）: **PASS** — `__thiscall ret 0x8` / 引数 BSString 名前 / section tile 戻り、`.id`=`<id>`(0xFA8)。`RaceSexMenu.user0`=現在ページ id。`[確定(命令)]`
- 条件4（`0x62`→`0x57FC27` site 全数）: **PASS（0 件）** — 21 caller の arg2 は {0xFDD, 0, 動的 2}、`0x62` なし。LE 実検 `push 0x62`=2（非 caller）。`[確定(アドレス)(negative)]`
- 条件5（`[+0x68].user0` の 2.0 以外 writer）: **PASS（0 件）** — `[reg+0x68]` receiver は 1 件（`0x57D521`, 常に 2.0）。→ 初回のみガードで確定。`[確定(アドレス)(negative)]`
- 条件6（`0x5898F0` `[+0x44]`/`[Menu+0x10]`）: **部分確定** — `last()`=`[[0x5898F0(self)]+0x10]`、`[x+0x10]`=parent、`[+0x44]`=内容/section コンテナ。コンテナ `+0x10` の厳密役割は `[未確定]`。`[部分確定]`
- 条件7（SetFloat census / receiver 分類）: **PASS** — user0..user13 全数表を提示。`0xFB1..0xFBB` は **user3..user13**（前提の user1..9 を訂正）。全 id に engine writer あり。`[確定(命令)]`

## 陰性対照

- 条件4: `push 0xFDD`(mouseover)=**33 件**・`push 0xFE1`(clicked)=**11 件** は実在し、literal action id の push を検索器が拾えることを示す（陽性対照）。一方 `push 0x62`=**2 件**でいずれも `call 0x57f9f0` の caller でない → 「0 件」は検索器の不作動ではない。
- 条件4: `call 0x57f9f0`=**21 件**を全数列挙（打ち切りなし）。arg2 の動的 2 件も含め `0x62` 定数は現れない。
- 条件5: 同じ receiver 走査が他の 2.0 site で `[esi+0x40]`(0x5A10C8)・`[esi+0x28]`(0x5BBF6F)・`edi`(0x5B9B94) 等を拾う（= `[+0x68]` フィルタが一律 0 ではない）。`0xa379b4`=2.0f を PE 実読で確認。
- 条件1: `push 0xFAE` 総数 322 に対し SetFloat(0xFAE)=120（残りは GetFloat/他 API）→ 「push を数えるだけ」では過大、`call 0x58ceb0` 必須であることを確認。
- 条件3: trait 表が既知名（0xFA1=visible, 0xFDD=mouseover, 0x1001=xbuttonstart）を正しく解決 → 名前解決器が生存。
- 条件7: `push 0xFB1`=189・`0xFB7`=157 の生カウントと SetFloat 抽出（127/139）の差は「SetFloat 以外の用途」で説明でき、抽出が id を誤認していない（`0x5A10A0 push 0xFB1; 0x5A10A5 call 0x58CEB0` を個別確認）。

## 未確認

- `<add>` 評価器の**アキュムレータ初期値が厳密に 0 か**（命令で pin していない。XML grammar と代入 store `0x58CA34` からの推定）。`[部分確定]`
- コンテナクラス `[+0x44]` の `+0x10` が「最後に追加した子」であること（`last()` の consumer 文脈からの推定）。`[未確定]`
- `0x5CCBF4 cmp ebx,0x62` の `ebx` が「要素 `<id>`」か「別の値（race/gender/index）」か。`0x5C91E0` が sex toggle であることは v800 由来（本セッションで再確認せず）。`[未確定]`
- `[R+0x18]` が関数内で別 esp オフセット経由に alias されないことの全数証明（`[esp+0x18]` の書き込みが 1 箇所のみ、までは確認済み）。
- `GetSectionTile("sMain").id` の実値（静的 XML からは未同定。`0x5CA010` が生成時 1 回だけ書く）。

## 次

- 条件1 の `<add>` アキュムレータ初期値を、式評価関数（`0x590330` parser の node→eval 経路）で pin する。
- `0x5CCBF4` の `ebx` 供給元を `0x5CA010` 冒頭から追い、98 の正体（要素 id か他か）を確定。
- `0x5898F0` 戻りオブジェクトのクラス vtable を特定し、`+0x10` のフィールド名を確定（条件6 の `[未確定]` 解消）。
