# R — RaceSexMenu.user0 の再計算元とクリック結果の退避先（exe 解析）

- 目的: `race_sex_menu.xml:247-253`（`race_pane` の `<visible> = me().user0 == RaceSexMenu.user0`）を起点に、(1) `RaceSexMenu.user0` の writer 全数、(2) `0x57B7E0` の `[+0x68].user0==2.0` の 2.0 の出所、(3) `slider.user0 = child(bar).user7` の鎖、(4) id `0x0A/0x5A/0x62` の効果、(5) `0x5CC200` の id 比較表、(6) slot11 `0x5CE570` の周期、を exe 1.2.0.416 で確定する。
- 手段: `/tmp/opencode/objdump_text.txt`（VA, ImageBase 0x400000, md5 `e32d8669108dab85c334ce1a8d6f9f7c`、再生成なし）＋ `zword/samples/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、read-only）。XML = `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（md5 `d367341334fa89101ba4fc077edb52fe`）。probe 作業域 `/tmp/opencode/r/`。`app/` 非接触・読み取りのみ。

---

## 事実

### 前提: trait id（`0x58A0A0` 登録テーブル `0x58AC42-0x58AD40` 実読）

`push <id>; push <name 文字列 VA>; ecx; call 0x58A0A0` の並びで確定:

| id | 名前 | id | 名前 |
|---|---|---|---|
| `0xFA8` | `id` | `0xFAE` | `user0` |
| `0xFAF` | `user1` | `0xFB0` | `user2` |
| `0xFB1` | `user3` | `0xFB2` | `user4` |
| `0xFB3` | `user5` | `0xFB4` | `user6` |
| `0xFB5` | `user7` | `0xFB6` | `user8` |
| `0xFB8` | `user10` | `0xFA6` | `locus` |
| `0xFAA` | `listindex` | `0xFA5` | `stackingtype` |

（`0xFA8`=`"id"` は `0x58AB2D` の登録、`0xFAE`=`"user0"` は `0x58AC81`。`0xFB5`=`"user7"` は `0x58ACF8`.）

### Task 1 — `RaceSexMenu.user0` の writer 全数

**同定: `RaceSexMenu.user0` = `[RaceSexMenu+4].user0`（メニューの root タイル）。**

- XML `<menu name="RaceSexMenu">` 直下 `<user0> 0 </user0> <!-- what pane/page is currently visible -->`（`:12`）。
- 他メニューの own user0 も `[menu+4]` に置かれる: StatsMenu `0x5DCE4C: mov ecx,[edi+4]; push 0xfae; call 0x588bd0`（自メニューの user0 を `[+4]` から読む）。
- `0x584740`（menu 更新）は XML 由来 trait を `[esi+4]` から読む（`0x584744: mov ecx,[esi+4]; push 0xfa1` / `0x584762`/`0x5847af`）。
- 基底 Tile ctor `0x584640` が `[eax+4]=0` で初期化（`0x584650`）。

**writer（`SetFloat(0xFAE)`、receiver = `[esi+4]`、`esi`=this=RaceSexMenu）**:

| site | 所属関数 | receiver の由来 | 書く値 |
|---|---|---|---|
| `0x5CC857` | slot3 `0x5CC200`（block `0x5CC829`） | `0x5CC849: mov edi,[esi+4]` → `ecx=edi` | `0x5C3110(menu, [0xB38F70]).id`（`0xFA8`） |
| `0x5CC9AD` | slot3（block `0x5CC97F`） | `0x5CC99F: mov edi,[esi+4]` → `ecx=edi` | `0x5C3110(menu, [0xB38FE8]).id` |
| `0x5CC9F2` | slot3（block `0x5CC9C4`） | `0x5CC9E4: mov edi,[esi+4]` → `ecx=edi` | `0x5C3110(menu, [0xB38FE0]).id` |
| `0x5CCA42` | slot3（block `0x5CCA09`） | `0x5CCA34: mov edi,[esi+4]` → `ecx=edi` | `0x5C3110(menu, [0xB38F80]).id` |
| `0x5C96D2` | `0x5C9650`（slot3 `0x5CCFCC` から `ecx=esi` で呼出） | `0x5C96BF: mov ebp,[esi+4]` → `ecx=ebp` | `0x5C3110(menu, [0xB38F70]).id` |

- `0x5C3110(menu, desc)`: `[0xB38F70]`/`[0xB38F78]` との一致で `[menu+0x40]` か `[menu+0x44]` を返す（`0x5C3149`/`0x5C317F`/`0x5C314B mov esi,[esi+0x40]`/`0x5C3181 mov esi,[esi+0x44]`）。値は選択リストタイルの `id`（`0xFA8`）。
- `0x5C9650` は slot3 `0x5CCFC6: mov ecx,esi; call 0x5c9650` で `esi`=menu を渡す（`0x5CCFC6-0x5CCFCC` 実読）。

**除外（receiver が menu root でない＝writer ではない）**:

| site | 所属関数 | receiver | 理由 |
|---|---|---|---|
| `0x5C4435` | `0x5C4340`（button item builder、`0x5CA010` から21回呼出） | `esi`=button タイル | `0x5C4444: mov [ebx+edx*4+0x94],esi`（item 配列へ格納）。値=`[esp+0x14]`（index）。 |
| `0x5CBBAE` | `0x5CA010`（open/build） | `[esp+0x1c]`（スタック局所） | 直前 `0x5CBB70` で slider を构建後の pane/item 想定。由来は未確定。 |

- RaceSexMenu の**メニューオブジェクト自身（`esi.user0`）**を書く site は、RaceSexMenu のメソッド群（vtable `0xA6D38C`）内に **0 件**。RaceSex 帯の `esi.user0` writer `0x5CEF03`/`0x5CF352`/`0x5CF4EB`/`0x5CFBE8`/`0x5CFD62` は別クラス（vtable `0xA6D45C`/`0xA6D49C` 等を install する `0x5CE6C0` 以降）所属。
- `GetMenuByID(0x40C)`（`0x589B70`）後に `SetFloat(0xFAE)` を書く site は 0 件（`push 0x40c`+`call 0x589b70` の 12 site を走査、直後 70 命令に `0xfae` なし）。`0x5C28F0` は `SetFloat(0x1772, 2.0)`（相異なる trait）。

### Task 2 — `0x57B7E0` の `[+0x68].user0==2.0` の 2.0 の出所

- ゲート `0x57B7E0`（`0x57B82F-0x57B846`）: `[manager+0x68]` を `ecx` にして `GetFloat(0xFAE)`→`fcomp [0xA379B4]`→`test ah,0x44; jp 0x57B8DF`（等しければ早期 return）。同型ゲート `0x57C980`（`0x57C9F4`）。
- `[0xA379B4]` = `00 00 00 40` = **float 2.0**（exe `.rdata` 直読）。
- `0x582160(0,1)` = manager singleton `[0xB3A6E0]`（`0x582185: mov eax,ds:0xb3a6e0`）。manager ctor `0x581D20-0x581D70` が `[edi+0x68]=eax`（vtable `0xA69138` のタイル、`0x581D3B`）を代入し、名前 `"MenuRoot"`（`0xA690B8`）を `0x581D54` でセット、`SetFloat(0xFA6=locus, 2.0)` を `0x581D64-0x581D70` で書く（**trait は locus、user0 ではない**）。
- `[manager+0x68].user0` を書く唯一の site = **`0x57D518`**（関数 `0x57D480`、caller `0x57E79F` で `ecx=ebp`=manager）:
  - `0x57D50B: fld DWORD PTR ds:0xa379b4`（2.0）→ `0x57D512: mov ecx,[esi+0x68]` → `0x57D518: push 0xfae; call 0x58ceb0`（SetFloat）。
  - 同時に `0x57D51D: mov BYTE PTR [esi+8],0x1`。
- **`[+0x68].user0 = 1` を書く site は 0 件**（§陰性対照）。→ 「1 の writer」という前提は成立しない。`2.0` の出所は `[0xA379B4]` 定数（`0x57D50B`）で、単一 site `0x57D518` が源。

### Task 3 — `slider.user0 = child(bar).user7` の鎖

- `race_template_slider`（rect `:562`, id 103）: `<user0> = child(race_template_slider_bar).user7`（`:577`）。
- `bar` = `race_template_slider_bar`（image `:624`、`<include src="horiz_floating_scroll.xml"/>`）。
- **`bar.user7` の C++ writer は 0 件**。`horiz_floating_scroll.xml:35-37` が `<user7> = <copy src="child(horizontal_scroll_marker)" trait="_value_scrolled_to"/>`（コメント「current value」）。`horizontal_scroll.xml:19`、`vertical_scroll.xml:22-24`（「DO NOT SET - The current value of the scrollbar」）も同型。→ `bar.user7` は **XML 評価で `marker._value_scrolled_to`（engine 所有の内部状態）から毎回導出**される派生値。
- RaceSex 帯の `SetFloat(0xFB5)` writer は 1 件のみ = **`0x5C955D`**（関数 `0x5C93F0` = slider builder、`0x585410(name="race_template_slider" 0xA6D3D0)` で得た slider タイルへ）: `user7 := [esp+0x38]`（`0x5C9548-0x5C9556` で `template counter + 1` を fild）。これは **`slider.user7`（XML `:582`「editor id of whatever I'm sliding」）**であり bar の user7 ではない。
- **`slider.user0` の consumer（全数）**: 関数 `0x5C6390`（slider 適用）内
  - `0x5C64FF`: `ecx=[ebp+edi*4+0x94]`（item=slider）の `user0` を GetFloat → 値を `[esp+0x1c]` に取り計算（`0x5C6539`/`0x5C653e`）。
  - `0x5C67C0`: `esi=[ebp+edi*4+0x94]`（slider）の `user0` を GetFloat → `SetFloat(esi, 0xFB8=user10, その値)`（`0x5C67D0-0x5C67D7`、XML `:590`「flag for if this slider has been changed」）。
- 補: `0x5C6860`（別 slider 適用）も item の `user7`(editor id)/`user8` を読む（`0x5C69AA`/`0x5C6642`）。`0x5C691E` は `[esi+4]`=menu root の user0（slider ではない）。

### Task 4 — id `0x0A / 0x5A / 0x62` の効果

`0x5CC200` 先頭で `esi=ecx`（menu）、`0x5CC25A: mov ebx,[ebp+8]` = **id**。

| id | 比較 site | 飛び先 | 効果（1 行） |
|---|---|---|---|
| `0x0A`(10) | `0x5CC8A3: cmp ebx,0xa` | `0x5CC8AC` | `0x5C2730(menu)`（フォント `0xFD3`/折返し `0xFD4` を GetFloat→`0x57D2D0` 反映、v800 §4）＋ `0x5C30C0(menu)`（`0x580120` の文字列を `SetString(0xFDE)`、`0x5C30D3`）→ 共通の選択更新へ落ちる。**race 名テキストの書式/文字列再同期**。 |
| `0x5A`(90) | `0x5CC277: cmp ebx,0x5a` | `0x5CC280` | `0x5C3110(menu,[0xB38F70])` で選択タイルを取り、`[menu+4].user0` と選択タイル `.user0` を比較（`0x5CC2AD`）。一致→`0x5CCA77` で Player の race 名（`0x5E32F0`→`+0x18→[+4]`）の頭字（母音/子音）から冠詞を選び `"%s %s"`（`0xA6B4D8`）を組み立て表示更新（`0x5CCB7C`）。不一致→`0x5CC2D6` で `0xB38FE0` 等から選択ページを切替。**commit なし**。 |
| `0x62`(98) | `0x5CCBF4: cmp ebx,0x62` | `0x5CCBF9` | `Player=[0xB333C4]`→`[+0x170]`→`0x526F00`（`[+0x1fa]`/`[+0x1f4]` のリストを `0x405020` で消去・free）→ `0x5C91E0`（Player へ race/sex を適用＝**確定**）。 |
| その他 | — | `0x5CC8BA` / `0x5CCC1C` | 既定: `0xB38FF0`+`0xB38F80`（→`0x5C3440` item ループ）/ `0xB38FF8`+`0xB38F80` から選択を再構築。 |

**`0x62` = 確定 か キャンセルか**:
- `0x5C2F20`（`0x5C2F20-0x5C30BF`）は末尾 **`ret`（引数なし、`0x5C30BF`）**。Player→`0x550240`、`[0xB33D80]=1`→0、`0x4D7C50`/`0x434020(0xB33A10, 5)` 等で **chargen 結果を適用**。→ **確定**。
- `0x526CE0`（`0x526CE0-0x526DA9`）は **デストラクタ**（`[esi+0xa4]=0xa539bc`/`[esi+0x94]=0xa3640c`/`[esi+0x84]=0xa53964`/`[esi+0x74]=0xa5395c` を設定し `[+0xa8]`/`[+0x98]`/`[+0x88]`/`[+0x78]` を `0x401f20` で free）。`0x5C91E0` の `0x5C93C8` は `ecx=&[esp+0x1c]` の**局所一時オブジェクト破棄**であり、確定/キャンセルの判定点ではない。→ `0x62` は **確定**（`0x526CE0` は判定に関与しない）。

### Task 5 — `0x5CC200` の id 比較表（全件）

`0x5CC200-0x5CDA23` 内の `cmp reg,imm`（`imm<0x1000`）と直後の jcc を機械抽出:

| 比較 site | 命令 | 直後 jcc | 分岐 |
|---|---|---|---|
| `0x5CC277` | `cmp ebx,0x5a` | `jne 0x5CC8BA` | id==0x5A → `0x5CC280` |
| `0x5CC8A3` | `cmp ebx,0xa` | `jne 0x5CC277` | id==0x0A → `0x5CC8AC` |
| `0x5CCBF4` | `cmp ebx,0x62` | `jne 0x5CCC1C` | id==0x62 → `0x5CCBF9` |

- **真の button id = `0x0A` / `0x5A` / `0x62` の 3 個のみ**。他の `cmp al,0x61/0x65/0x69/0x6f/0x75/0x41…`（`0x5CCB3E-0x5CCB64`）は **id ではなく文字（母音判定）比較**（`0x5CCA90` の文字列走査と同ブロック）。
- v794 の RaceSexMenu 行（`ebx 0xA / ebx 0x5A / ebx 0x62`）と **完全一致**。v794 は「候補抽出」で 44 ハンドラの実読が未完だったが、本便で 3 個が全件（偽陽性なし）と確定。
- XML の `<id>` 集合 = `1 / 2 / 10 / 20 / 90 / 100 / 101 / 102 / 103 / 104`（`&generic;` 含む）。dispatch の `0x0A`=race_name タイル id、`0x5A`=done ボタン id（`race_button_done` `:213`）と一致。**`0x62`(98) は XML に `<id>98</id>` を持たない**＝入力側で割り当てられる command id（後述 未確認）。

### Task 6 — slot11 `0x5CE570` の周期

- `call DWORD PTR [reg+0x2c]`（= slot11）site = **23 件**（`0x4CBCED`…`0x93EFFA`、v800 §追補2 と同数）。
- **ループ内の site**（同一関数内で後方 jcc に囲まれる）:
  - `0x8F5A1B` は loop `[0x8F5A00, 0x8F5A2C]` 内（`0x8F5A2C: jg 0x8f5a00` が後方分岐、`0x8F5A1B: call [edx+0x2c]` は範囲内）。バッファ drain ループで slot11 を繰り返し呼ぶ。
  - `0x8F5A8B` は loop `[0x8F5A85, 0x8F5A9A]` 内（`0x8F5A9A: jg 0x8f5a85`）。
  - 他: `0x89D2A5`（loop `0x89D251-0x89D2B2`）、`0x8D3534`（`0x8D33F0-0x8D35D6`）。
- → **少なくとも 1 つの slot11 呼出がループ内** → slot11 は **frame（flush/update 周期）**、open 専用ではない（v800 の「順序は open」を周期の面で更新）。

---

## 判定

- 条件1 `RaceSexMenu.user0` の writer 全数: PASS — `[RaceSexMenu+4].user0` への `SetFloat(0xFAE)` は **5 site**（`0x5CC857`/`0x5CC9AD`/`0x5CC9F2`/`0x5CCA42`/`0x5C96D2`）、receiver はすべて `[esi+4]`（esi=RaceSexMenu）。`esi.user0` 直接書込は 0。`0x5C4435`（item）/`0x5CBBAE`（stack 局所）は除外。`[確定(命令)]`
- 条件2 `2.0` の出所: PASS — `[0xA379B4]=2.0`、`0x57D50B` でロード、`0x57D518` が `[manager+0x68].user0` に書く唯一の site。`1` の writer は 0 件。`[確定(アドレス)]`
- 条件3 bar.user7/slider.user0: PASS — `bar.user7` の C++ writer 0（XML 派生、`_value_scrolled_to`）。`slider.user0` consumer = `0x5C64FF`/`0x5C67C0`（関数 `0x5C6390`）。`[確定(命令)]`（bar.user7 の「engine 書込」は別 tile で `[部分確定]`）
- 条件4 id 0x0A/0x5A/0x62 の効果: PASS — 0x0A=テキスト書式/文字列再同期、0x5A=選択同期＋race 名表示、0x62=Player へ適用（確定）。`[確定(命令)]`
- 条件5 id 比較表: PASS — `cmp ebx,{0xa,0x5a,0x62}` の 3 件のみ、v794 と一致。`[確定(命令)]`
- 条件6 slot11 周期: PASS — `0x8F5A1B`/`0x8F5A8B` がループ内 → frame。`[部分確定]`（受信者のクラス同一性は未証明）

---

## 陰性対照

- **検索器の生存（陽性）**: `push 0xfae`（bytes `68 ae 0f 00 00`）= **322** site。直後 call 分類 = `SetFloat(0x58ceb0)`=121 / `GetFloat(0x588bd0)`=125 / `SetString(0x58ced0)`=35 / `0x4028d0`=31 / 他。既知の陽性（`0x57D518` = `[+0x68].user0` 書込）が 121 の 1 件として検出される。
- **vtable 陽性（LE 絶対）**: exe 全体で dword `0x005CC200` の出現 = **1**（RaceSexMenu vtable slot3 `0xA6D398`）、`0x005CE570` = **1**（slot11 `0xA6D3B8`）。→ 静的格納を検出できる（v800 §F と同値）。
- **「1 の writer 0 件」の対照**: 121 の `SetFloat(0xFAE)` writer のうち receiver に `[X+0x68]` を含むのは **`0x57D518` の 1 件のみ**（値 2.0）。`[X+0x68].user0=1` を書く site は 0。SetFloat への直接 call 解決数 = **1767**（探索は盲目でない）。`[確定(アドレス)(negative)]`
- **「bar.user7 の C++ writer 0 件（帯内）」の対照**: `SetFloat(0xFB5)` writer = 全 24 site（`0x59a1c9`…`0x5dc8bc`）。RaceSex 帯（`0x5C4000-0x5D0000`）は **`0x5C955D` の 1 件のみ**で、これは `slider.user7`（editor id）であって bar ではない。同時に `0x5C955D` を「slider.user7 writer」として正しく検出（走査は blind でない）。
- **engine が user7 を書く反例**: `0x5B6CC4`（関数 `0x5B6040`、入力 id `0x2B`）が scroll タイルへ `SetFloat(0xFB5, [0xA2FE7C])` を書く（`0x5B6CC4-0x5B6CCB`）。→ `user7` は「XML 作者には DO NOT SET」だが、engine は scroll tile の user7 を書く。**canon は「絶対 read-only」ではなく「XML 作者 read-only／engine は scroll・slider で書く」へ訂正候補**。`[部分確定]`

---

## 未確認

- `0x57B7E0` が「レースメニューを開く」処理か「開かない」ゲートか（`MenuRoot.user0==2.0` の意味）。`0x57D480`（2.0 を書く側）が `0x57E79F` から呼ばれ manager を渡すことは確認したが、何が 2.0 をリセットして 0/1 に戻すかは未検出（`[X+0x68].user0` の writer が 1 件のみのため、通常は 2.0 のまま）。→ ただし「1 の writer」は存在しないことを確定。
- `0x5CBBAE`（`0x5CA010` open/build）の receiver `[esp+0x1c]` の実体（pane か item か）。multi-push/sub esp でスタック座標がずれ、値の由来を静的に確定できず。menu root でないことは確実（`esi+4` ではない）。
- id `0x62`(98) を送る入力／ボタンの対応（XML に `<id>98</id>` が無い）。done ボタンは `<id>90</id>`（`0x5A` 分岐側）で、`0x62` は別 command 由来と推定。`[未確定]`
- slot11 23 site のうち、`0x8F5A1B`/`0x8F5A8B` の receiver が RaceSexMenu（vtable `0xA6D38C`）であることの動的確認。`[+0x2c]` が slot11 であることは vtable 直読で確定だが、受信オブジェクトのクラスは未証明。
- `0x5C3110(menu, global)` が返す `[menu+0x40]`/`[menu+0x44]` の役割（race list / class list の区別）と、`.id` が「page 番号」になる意味の最終確認。`[部分確定]`

---

## 次

- `[X+0x68].user0`（MenuRoot）を 2.0 以外へ戻す経路の有無を、`[manager+0x68]` のポインタ差し替え（`mov [reg+0x68],X`）で追加走査する（本便は user0 の SetFloat のみ走査）。
- `0x5CBBAE` のレシーバ解決: `0x5CA010` の `esp` 追跡を sub/`push` 込みで 1 命令ずつ再計算し、pane/item の別を確定。
- `_value_scrolled_to` の engine 側 writer（marker の内部状態）を特定し、bar.user7 → slider.user0 → `0x5C6390` の適用鎖を閉じる。
- `0x62`(98) の入力元（`Tile::HandleClick` から slot3 への id 受け渡し）を `call [vtable+0xC]` の site 走査で確定。
- slot11 23 site の receiver vtable を 1 件ずつ取り、frame 呼出の実体（描画/更新ループ）を確定。

## 来歴

- ユーザー指示 2026-12-10（RE 並行レーン R）。C++ = objdump 実読（`0x5CC200`/`0x57B7E0`/`0x57C980`/`0x57D480`/`0x5C91E0`/`0x5C2F20`/`0x526CE0`/`0x5C6390`/`0x5C93F0`/`0x5CE570`）＋ exe `.rdata`（`0xA379B4`/`0xA690B8`/`0xA6D38C` ほか）＋ XML（`race_sex_menu.xml`、`horiz_floating_scroll.xml`、`horizontal_scroll.xml`、`vertical_scroll.xml`）。`app/` 非接触・読み取り専用。採番 v820（台帳の最後 v800 + 20）。probe は `/tmp/opencode/r/`（`dump.py`/`objrange.py`/`writers_fae.py`/`scan_push.py`）。
