id: v800
title: v800 — `user3` の書き手（永続化）と RaceSexMenu commit 経路
claim: → **XML は user3 を静的に 0/定数で置くだけ**。[確定(XML)]
status: confirmed
kind: 確定
targets: 0xFB1, 0x5C4630, 0x5C472D, 0x5CA010, 0xfae, 0x5C28F0, 0x5CC107, 0x5C6EA0, 0xA6D2D8, 0x57B7E0, 0x5C2B50, 0x5C30C0
evidence: 確定(命令), 確定(XML), 確定, 部分確定, 推測, 未確定
created: 2026-12-10
split: none
claims:
  - {target: 0x62, status: hypothesis, text: "- 目的: `user0 = clicked + user3`（level 再計算）の永続化機構＝**`user3` の書き手**を XML/C++ 両面で特定する。あわせて id `0x62`(98) の commit 経路、id `0xA`(10) の `0x5C2730`/`0x5C30C0` を確定する。"}
  - {target: 0xFB1, status: hypothesis, text: "- `push 0xFB1` の全 site = **189**。直後 call で分類: **`SetFloat(0x58CEB0)` = 131（writer）** / `SetString(0x58CED0)` = 27 / `GetFloat(0x588BD0)` = 22（reader）/ 登録 `0x58A0A0` = 1。"}
  - {target: 0x5C472D, status: hypothesis, text: "| `0x5C472D` | `5c472d: 68 ae 0f 00 00 push 0xfae` → `call 0x588bd0`(GetFloat user0) → `5c4739: d9 e0 fchs` → `5c473f: push 0xfb1` → `call 0x58ceb0` | **`user3 := -user0`** |"}
  - {target: 0x5C4751, status: hypothesis, text: "| `0x5C4751` | `5c474b: d9 ee fldz` → `push 0xfb1` → `call 0x58ceb0` | 続けて **`user3 := 0`**（net = reset） |"}
  - {target: 0x5C6F74, status: hypothesis, text: "| `0x5C6F74` | `push 0xfae`→GetFloat→`fchs`→`push 0xfb1`→SetFloat（`0x5C3440` の item tile） | `user3 := -user0` |"}
  - {target: 0x5C2B50, status: hypothesis, text: "| `0x5C2B50` | `GetFloat(0xFAE)`→`fchs`→`SetFloat(0xFB1)`; `fld [esp+0xc]`→`SetFloat(0xFB1)`; `fldz`→`SetFloat(0xFB1)` | `user3 := -user0`; `:= arg`; `:= 0`（**reset**。caller 8: `0x5C4BB9`/`0x5C5C0C`/`0x5C80B3`/`0x5C847A`/`0x5C890C`/`0x5C8F8A`/`0x5C9A8A`/`0x5CC10F`） |"}
  - {target: 0x5C8AF9, status: hypothesis, text: "| `0x5C8AF9`/`0x5C8BA9`/`0x5C9E25` | `call 0x5C3440`（item tile）→ `fld [0xA6D2D8]` → `push 0xfb1` → SetFloat | `user3 := [0xA6D2D8]`（**= `0xCF000000` = -2147483648.0、sentinel**） |"}
  - {target: 0x5CC107, status: hypothesis, text: "| `0x5CC107` | `call 0x5C3440` → `push eax; call 0x5C2B50`（`add eax,1; add ebx,4; cmp eax,0x10`） | **16 item ループ**で各 item の user3 を reset |"}
  - {target: 0x5C4000, status: hypothesis, text: "- **`user3 := user0`（正の retain）は RaceSex 帯（0x5C4000-0x5D0000）に 0 件**（`GetFloat(0xFAE)`→`SetFloat(0xFB1)` の連続を機械走査。`fchs` 付きのみ検出）。`[確定(アドレス)]`"}
  - {target: 0xFB1, status: hypothesis, text: "- **書き手 = C++**（`SetFloat(0xFB1)`、131 site）。XML は静的置値と読みのみ。"}
  - {target: 0x5CC107, status: hypothesis, text: "- **トリガ = item 構築/更新**（`0x5CC107` の 16-item ループが `0x5C3440`（item tile 取得）→ `0x5C2B50`（user3 reset））。**click の DOWN/UP ではない**。"}
  - {target: 0x62, status: hypothesis, text: "## 3. id `0x62`(98) の commit 経路（`0x5C91E0`）"}
  - {target: 0x5C91E0, status: hypothesis, text: "- `0x5C91E0` 本体の call 列（実読）:"}
  - {target: 0xb333c4, status: hypothesis, text: "5c920d: mov ecx,ds:0xb333c4      ; Player singleton"}
  - {target: 0x170, status: hypothesis, text: "5c9215: mov edx,[eax+0x170]      ; Player vtable+0x170 (=0x526F00)"}
  - {target: 0x65d750, status: hypothesis, text: "5c9228/38/4c: call 0x65d750      ; Player 状態取得（3 回、[+0x98] 検査）"}
  - {target: 0x716620, status: hypothesis, text: "5c9280/92dd: call 0x716620       ; TESForm/ref 系"}
  - {target: 0x405ce0, status: hypothesis, text: "5c932b: call 0x405ce0"}
  - {target: 0x525a70, status: hypothesis, text: "5c934a: call 0x525a70"}
  - {target: 0x527c90, status: hypothesis, text: "5c9353: call 0x527c90"}
  - {target: 0x52cd50, status: hypothesis, text: "5c936f: call 0x52cd50"}
  - {target: 0x5551c0, status: hypothesis, text: "5c938c/93ac: call 0x5551c0"}
  - {target: 0x5c2f20, status: hypothesis, text: "5c93b4: call 0x5c2f20            ; ★ sex toggle（v365 既知）"}
  - {target: 0x526ce0, status: hypothesis, text: "5c93c8: call 0x526ce0"}
  - {target: 0x62, status: hypothesis, text: "- → id `0x62` = **「確定/Done」**で、Player の race/sex を確定適用（`0x5C2F20` = sex toggle を含む）。`[部分確定]`"}
  - {target: 0x5C28F0, status: hypothesis, text: "- **`0x5C28F0`（`0x589B70(0x40C=1036)`=GetMenuByID(RaceSexMenu) → `0x5898F0`(Menu) → `SetFloat(0x1772, 2.0)` + `0x584740` + `0x5FAEA0`）の直接 caller は 0 件**（`call 0x5C28F0` 全走査 0）。→ vtable/間接経由 or 未使用。**`0x5C91E0` は `0x5C28F0` を直接呼ばない**。`[確定(アドレス)(negative)]`"}
  - {target: 0xA, status: hypothesis, text: "## 4. id `0xA`(10) の `0x5C2730` / `0x5C30C0`"}
  - {target: 0x5C2730, status: hypothesis, text: "- `0x5C2730`（id 0xA の分岐先）: `0x580120` 相当の UI 同期の後、**`0xFD3`(font) と `0xFD4`(wrapwidth) を GetFloat→f2i→`0x57D2D0`/`0x57D2D0` へ反映**（`5c2746 push 0xfd3` / `5c2764 push 0xfd4`）。"}
  - {target: 0x5C30C0, status: hypothesis, text: "- `0x5C30C0`: **`0xFDE`(string) を `SetString(0x58CED0)`**（`5c30d3 push 0xfde`）＋ `0x580120`。"}
  - {target: 0x5C30C0, status: hypothesis, text: "- **訂正**: 指示文の「`0x5C30C0` が `0xFD8` を書く」は**誤り**。`0xFD8`=ishtml であり、`0x5C2730`/`0x5C30C0` は `0xFD3`/`0xFD4`（font/wrapwidth）と `0xFDE`（string）を扱う。`[確定(アドレス)(negative)]`"}
  - {target: 0x5CC2AD, status: hypothesis, text: "- **`user0` の再計算順**: `user0` を先に再計算（`clicked`/`user3` を読む）→ その値で選択を判定（`0x5CC2AD` の `GetFloat(user0)` 比較）。**`user0` を書いてから `user3` を書く逆順にしない**（`user3` は基準、`user0` は導出）。"}
  - {target: 0xFE1, status: hypothesis, text: "- → **「評価器の要否」の新規起票は不要**。実装規模の論点は「評価器の存在」ではなく、**`clicked`(0xFE1)/`user3`/menu cmd をこの評価器のランタイムに配線する**部分。"}
  - {target: 0x58B84B, status: hypothesis, text: "- **乖離 1 件**: port の `last()` = 「直前に宣言された tile」（`menu_xml_interpreter.cpp:368` コメント「the tile declared just before the current one」）だが、原作 `last()` は `0x58B84B: mov ecx,esi; call 0x5898F0; mov eax,[eax+0x10]`（= Menu の `+0x10`）で**意味が異なる**（v796 `[部分確定]`）。→ L2 後の走査対象。`[確定(ソース)]`"}
  - {target: 0xFB1, status: hypothesis, text: "- `push 0xFB1` の 189 件を call で分類（writer 131 / reader 22 / string 27 / 登録 1）。同時に `GetFloat(0xFAE)`→`SetFloat(0xFB1)` を RaceSex 帯で走査し、`fchs` 付き（`-user0`）のみ検出（正の retain 0 件）。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- `call 0x5C28F0` 全走査 0 件（直接 caller なし）＝「`0x5C91E0` は `0x5C28F0` を呼ばない」の裏取り。"}
  - {target: 0x5C91E0, status: hypothesis, text: "- `0x5C91E0` の id `0x62` が「確定」か「キャンセル」か（Player 適用先の詳細）。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- `0x5C28F0` の呼出経路（vtable/間接）。"}
  - {target: 7203bb9c, status: hypothesis, text: "- `git merge-base --is-ancestor 7203bb9c b887d2ff` = **YES**（`7203bb9c` は `b887d2ff` の**祖先**）。`git branch --contains 7203bb9c`/`b887d2ff` とも `* master`、`git worktree list` の master worktree は `b887d2ff`。"}
  - {target: 7203bb9c, status: hypothesis, text: "- → **矛盾なし**。`7203bb9c`（実装セッションの #236 ゲート）は **`b887d2ff` の landing 時点で既に履歴内**（=祖先）にあった。新規事象ではない。`HEAD==origin==b887d2ff` は我々の worktree（master）の等式として正しい。`[確定]`"}
  - {target: 0x5CC107, status: hypothesis, text: "### B. `0x5CC107` の発火頻度（本件の核心）"}
  - {target: 0x5CC107, status: hypothesis, text: "- `0x5CC107` を含む関数 = **`0x5CA010`**。その先頭は `push 0x40C; call 0x589B70`（=GetMenuByID(1036=RaceSexMenu)）→ 存在すれば `0x5CC1DD` へ、無ければ `0x582160(0,1)` で生成。→ **`0x5CA010` は RaceSexMenu の「open/生成」関数**。`[確定(アドレス)]`"}
  - {target: 0x5CC107, status: hypothesis, text: "- `0x5CC107` ← `0x5CA010` ← **`0x57B7E0`**（`0x582160` で menu manager 取得 → `[+0x1c]`/`[+0x68]` 検査 → `[+0x68].user0(0xFAE)==2.0`(0xA379B4) ゲート → `0x9832E6` cast → `0x5CA010(1)`）。"}
  - {target: 0x57B7E0, status: hypothesis, text: "- `0x57B7E0` ← **`0x505850`**（`if [0xB333C4](Player)!=0 call 0x57B7E0; return 1`。LE 参照 `0x70D6E8` に 1 件＝vtable/関数表スロット）／ **`0x66EAF0`**（engine、direct caller 15）。"}
  - {target: 0x5C472D, status: hypothesis, text: "- `0x5C472D` ← `0x5C4630` ← `0x5CA53A`/`0x5CA5C9`/`0x5CA5EB`/`0x5CA652`/`0x5CA674`（0x5CAxxx）。"}
  - {target: 0x5C6F74, status: hypothesis, text: "- `0x5C6F74` ← `0x5C6EA0` ← `0x5CBC9F`/`0x5CDBDD`。"}
  - {target: 0x5CC107, status: hypothesis, text: "- → **item build（`0x5CC107`）は「メニュー open/生成時」**（`0x5CA010` が `GetMenuByID(0x40C)` で存在チェックし、無い時のみ構築）。(b)/(c) ではない。`[部分確定]`（`0x66EAF0`/`0x505850` の完全な呼出周期は未確定）"}
  - {target: 0xA6D2D8, status: hypothesis, text: "- `0xA6D2D8` の全参照 = **19 件、すべて `fld DWORD PTR ds:0xa6d2d8`**（`0x5C4590`/`0x5C5FFF`/…/`0x802B3A`/`0x88DE94`/`0x88DF51`）。**`cmp`/`comisd` で `0xA6D2D8` を比較する site は 0 件**。"}
  - {target: 0xFB1, status: hypothesis, text: "- `0xFB1` を `INT_MIN`(0x80000000)/`0xCF000000` と比較する命令も **0 件**。"}
  - {target: 0xFAE, status: hypothesis, text: "- 全 exe で **`push 0xFAE` + `GetFloat(0x588BD0)` → 8 命令以内に `push 0xFB1` + `SetFloat(0x58CEB0)`** を機械走査 → **3 件、すべて `fchs` 付き（= `-user0`）**:"}
  - {target: 0x5C2B55, status: hypothesis, text: "- `0x5C2B55→0x5C2B67`（**帯外**、`0x5C2B50` 内）"}
  - {target: 0x5C472D, status: hypothesis, text: "- `0x5C472D→0x5C473F`（帯内）/ `0x5C6F74→0x5C6F86`（帯内）"}
  - {target: 0xFB1, status: hypothesis, text: "- `push 0xFB1` + `SetFloat` の writer = **131**。うち **帯内(0x5C4000-0x5D0000) = 51 / 帯外 = 80**（0x59=11 / 0x5A=24 / 0x5B=16 / 0x5C=4 / 0x5D=25）。"}
  - {target: 0x5C28F0, status: hypothesis, text: "### F. `0x5C28F0` の直接 caller 0（間接も確認）"}
  - {target: 0x5C28F0, status: hypothesis, text: "- exe 全体で LE 絶対 `F0 28 5C 00` を検索 → **0 件**（`0x5C28F0` を指す dword が vtable/関数ポインタ表にも無い）。"}
  - {target: 0x5CA010, status: hypothesis, text: "- 参考: `0x5CA010`/`0x5C4630`/`0x5C6EA0`/`0x57B7E0`/`0x66EAF0` も LE 出現 **0**（direct 呼出のみ）。"}
  - {target: 0x5C4630, status: hypothesis, text: "- `0x5C4630`（func `0x5C4630`-`0x5C47F3`）の caller = `0x5CA53A`/`0x5CA5C9`/`0x5CA5EB`/`0x5CA652`/`0x5CA674` — **すべて `0x5CA010`（0x5CA010-0x5CC1CA）内**。"}
  - {target: 0x5C6EA0, status: hypothesis, text: "- `0x5C6EA0`（func `0x5C6EA0`-`0x5C7061`）の caller = `0x5CBC9F`（**`0x5CA010` 内**）/ `0x5CDBDD`（func `0x5CDA30`-`0x5CDEEA`）。"}
  - {target: 0x5CDA30, status: hypothesis, text: "- `0x5CDA30` ← `0x5CE2B4`（func `0x5CDEF0`-`0x5CE561`）← `0x5CE613`（**`0x5CE570` = RaceSexMenu vtable slot11 内**）。"}
  - {target: 0x5CC200, status: hypothesis, text: "- **click dispatch（slot3 = `0x5CC200`-`0x5CDA23`）は `0x5C4630`/`0x5C6EA0` を call しない**（dispatch 範囲からの直接 caller = **0**）。"}
  - {target: 0x5CA010, status: hypothesis, text: "- → **`user3 := -user0` は click dispatch 配下にない**。到達元 = `0x5CA010`（open/build）と **RaceSexMenu slot11（`0x5CE570`）**。→ B の結論（**open/refresh 時**）を維持。`[部分確定]`（slot11 の呼出周期は未確定）"}
  - {target: 0x57B7E0, status: hypothesis, text: "**2. `0x57B7E0` の `[+0x68].user0 == 2.0`**"}
  - {target: 0x57B7E0, status: hypothesis, text: "- `0x57B7E0` の `0x582160(0,1)` = **manager singleton**（`0xB3A6E0`、`0x582160` 先頭 `mov eax,ds:0xb3a6e0`）。その `[+0x68]` = **MenuRoot**（v796: `screen()` = `[manager+0x68]`、名前 `MenuRoot`）。"}
  - {target: 0xA6D2D8, status: hypothesis, text: "- INT_MIN（`[0xA6D2D8]`）を積む 3 サイト（`0x5C8AF9`/`0x5C8BA9`/`0x5C9E25`）はいずれも **`user3 := INT_MIN` → `user3 := [esp+X]` → `user3 := 0.0`**（`fldz`）の 3 連続 SetFloat。**間に clamp 命令なし**。"}
  - {target: 0xFAE, status: hypothesis, text: "- `GetFloat(0xFAE)` と `SetFloat(0xFB1)` が**同一関数に共存**する関数 = **44**。うち **`user0` 読 → 8 命令以内に `user3` 書 の直接ペア = 3（すべて `fchs`）**（`0x5C2B55→0x5C2B67` / `0x5C472D→0x5C473F` / `0x5C6F74→0x5C6F86`）。"}
  - {target: 0xFAE, status: hypothesis, text: "- **帯外 writer 80 のうち `GetFloat(0xFAE)` 由来は 0**（直接ペア 3 = 帯内 2 ＋ 帯外 1=`0x5C2B67`。これは `fchs` で retain でない）。→ 帯外 80 は `user0` 以外の源から書いており、D と両立する。"}
  - {target: 7203bb9c, status: hypothesis, text: "**6. A の文言**（上で訂正済）: `7203bb9c` は `b887d2ff` の **landing 時点で既に履歴内**（祖先）。新規事象ではない。"}
  - {target: 0x5CC200, status: hypothesis, text: "- LE 絶対検索の陽性対照: **`0x5CC200` → 1 件**（`0x66C598` = RaceSexMenu vtable slot3 の格納）、**`0x595FC0` → 1 件**（`0x66A540` = BookMenu vtable slot3）。→ **検索器は vtable スロット値を検出できる**（陽性成立）。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- `0x5C28F0` → **0 件**（`0x5CA010`/`0x5C4630`/`0x5C6EA0`/`0x5CDA30`/`0x5CDEF0` も 0）。"}
  - {target: 0x2C, status: hypothesis, text: "- slot11（`[menu+0x2C]`）の caller = **23 site（すべて間接）**、所属関数は engine 帯（`0x899B6A`/`0x89B3CC`/`0x89D0C4`/`0x8D33E0`/`0x8F59E0`/`0x92A350` …）。基底 `Menu` slot11 = `0x60D0A0: ret`（no-op）、RaceSexMenu slot11 = `0x5CE570`。"}
  - {target: 0x5C472D, status: hypothesis, text: "- **`0x5C472D`/`0x5C4751` は同一基本ブロック**（`0x5C472D`〜`0x5C476A` に `jcc` なし）: `user3 := -user0`（`0x5C4746`）→ `:= 0`（`0x5C4758`）→ `:= 0`（`0x5C476A`）。"}
  - {target: 0x5C4630, status: hypothesis, text: "- `0x5C4630`: `0x585410(0xA6D318, arg)`（`0xA6D318` = **`\"race_template_toggle\"`**）で**名前からタイルを取得** → `esi` = その tile → `esi` に user3 を書く（`ecx=esi`）。**`this`(edi) ではない**。"}
  - {target: 0x5C6EA0, status: hypothesis, text: "- `0x5C6EA0`/`0x5C8AF9`: `call 0x5C3440`（item tile 取得）の戻り（`eax`→`esi`/`ebp`）に user3 を書く。"}
  - {target: 0x5C2B50, status: hypothesis, text: "- `0x5C2B50`: 引数（`[esp+8]`）= `0x5CC107` ループが `0x5C3440` の戻り（item tile）を渡す → item tile に書く。"}
  - {target: 0x5C8AF9, status: hypothesis, text: "- `0x5C8AF9`〜`0x5C8B26` は**同一基本ブロック**（`jcc` なし）: `user3 := INT_MIN`（`0x5C8B00`）→ `:= [esp+0x1c]`（`0x5C8B14`）→ `:= 0.0`（`0x5C8B26`）。"}
  - {target: 0x1c, status: hypothesis, text: "- → INT_MIN と `[esp+0x1c]` は**死書込み**、実効 = **`0.0`**。→ 「clamp 用の負値」に戻さず、**「INT_MIN は書くが即上書き、実効なし」**で確定。`[確定(アドレス)]`"}
  - {target: 0x5C4630, status: hypothesis, text: "**C. `0x5C4630` の write は無条件（指摘 C）**"}
  - {target: 0x5C4630, status: hypothesis, text: "- `0x5C4630`（`0x5C4630`-`0x5C47F3`）内の `jcc` は **1 件のみ**、write 列（`0x5C472D`-`0x5C476A`）の直前は**直線**（SetFloat 連続）。→ **`user3 := 0` は引数非依存・無条件**。5 caller の引数（`[esi+0x40]`/`[esi+0x44]`/`[esi+0x48]`）は `0x585410(name, arg)` の lookup 用で、書込み条件には使われない。→ 「open で無条件 0」維持。`[確定(アドレス)]`"}
  - {target: 0x57F9F0, status: hypothesis, text: "- slot3（click）= **input 経路**（`0x57F9F0` = Tile::HandleClick）。slot11 = **engine 帯（`0x89`-`0x92`、23 site）**。両者は**別経路**。"}
  - {target: 0xA6D318, status: hypothesis, text: "**4. `0xA6D318` の型**"}
  - {target: 0xA6D318, status: hypothesis, text: "- `0xA6D318` = **`const char*`**（`.rdata` の文字列 `\"race_template_toggle\"` の先頭 VA）。**trait id ではない**（trait id は `0xFA8` 級の小整数）。"}
  - {target: 0x585410, status: hypothesis, text: "- `0x585410(name_ptr, ...)` = **名前でタイルを引く**経路 → **v790 の一般則「消費は (a) 即値 id と (b) 名前解決の 2 経路」の (b) の実例**。`[確定(アドレス)]`"}
  - {target: 0x5C8AF9, status: hypothesis, text: "- `0x5C8AF9`/`0x5C8BA9`/`0x5C9E25` の `SetFloat(user3, INT_MIN)` は **`[確定(命令)(negative)]`**: 同一基本ブロック内で直後に `[esp+X]`→`0.0` と上書きされ、**実効なし**。「sentinel」に戻さない。"}
  - {target: 0x5C4630, status: hypothesis, text: "**3. `0x5C4630` の唯一の jcc は write 列の後方 → 無条件**"}
  - {target: 0x5C4630, status: hypothesis, text: "- `0x5C4630` 内の jcc = **`0x5C47A8: je 0x5C47C0`**（1 件のみ）。**write 列（`0x5C472D`-`0x5C476A`）より後方**。→ write は skip され得ない = **無条件**。C 維持。`[確定(アドレス)]`"}
  - {target: 0x5C4630, status: hypothesis, text: "**A. `0x5C4630`-`0x5C472D` に分岐・早期 return は 0 件 → C 完全に閉じる**"}
  - {target: 0x5C472D, status: hypothesis, text: "- → write 列（`0x5C472D`-`0x5C476A`）へ飛び込む分岐・早期 return は無い（唯一の jcc `0x5C47A8` も write 列の後方）。`user3 := 0` は**無条件**、C は skip 不能。**`[確定(命令)(negative)]`**（条件付きと読む余地なし）。"}
  - {target: 0x5C472D, status: hypothesis, text: "- ユーザー指示 2026-12-10（v800）。C++ = objdump 実読（`0x5C472D`/`0x5C6F74`/`0x5C2B50`/`0x5C91E0`/`0x5C2730`/`0x5C30C0`/`0x5CC107`）＋ exe `.rdata`（`[0xA6D2D8]`）。XML = `race_sex_menu.xml`。port = `app/src/main/cpp/ui/menu_xml_interpreter.{cpp,h}`（読み取りのみ）。`app/` 非編集。"}
  - {target: 0x5B6CC4, status: hypothesis, text: "## 追補6（lane S/X の確定、2026-12-10）— `user0` は `+=`、`0x5B6CC4` は MapMenu"}
  - {target: 0x04, status: hypothesis, text: "- 評価器 acc は `Tile::Value::number(+0x04)`。`0x58BEE0` 冒頭 `0x58BF74 fld [esi+4]`（現在値）を基数に畳み、`0x58CA34 fstp [esi+4]` で書戻す → **`user0_new = max(user0_old + clicked + user3, 0)`**。"}
  - {target: 0x5B6CC4, status: hypothesis, text: "**2. `0x5B6CC4` は scroll ではない — MapMenu slot4（マップアイコン click）**"}
  - {target: 0x5B6C90, status: hypothesis, text: "- `0x5B6C90` = 関数 head、vtable `0xA6CC9C` slot4、RTTI `.?AVMapMenu@@`。caller = `0x57FC0A call [vtable+0x10]`、id = `ftol(GetFloat(menu,0xFA8))`。"}
  - {target: 0x2B, status: hypothesis, text: "- `0x2B`(43) = `map_menu.xml` の `map_world_icon` の `<id>43</id>`（**入力イベントコードではなくタイル id**）。"}
  - {target: 0x5c, status: hypothesis, text: "- 効果: `user7=100.0`、`this.[+0x5c]` に絶対 depth/x/y 複写、`string←user4`、`visible=2.0`。`push 0xFE1`(clicked)=0・`push 0xFB7`(user9)=0。"}
  - {target: 0x5B6040, status: hypothesis, text: "- → **R の「scroll タイル／関数 `0x5B6040`」は誤帰属**（`0x5B6040` dword=0 件）。スクロールは別途。"}
  - {target: 0x5C4340, status: hypothesis, text: "- pane `:275` は `<user0> 0 </user0>`（literal）。builder `0x5C4340` が `pane.id := index`（`0x5C43F5`）と `pane.user0 := index`（`0x5C4435`）を**両方**書く。"}
  - {target: 0x5C6483, status: hypothesis, text: "- `<visible>`（`:250-253`）= `me.user0 == RaceSexMenu.user0`。C++ `0x5C6483-8A` は `GetFloat(menu.[+4],0xFAE) vs GetFloat(pane,0xFA8)` = **`menu.user0 == pane.id`**（builder が両方 index にするので等価）。周期 = `menu.user0 != user10(0xFB8)` の**変化時のみ**（`0x5C9B0C`）。"}
  - {target: 0x57EA20, status: hypothesis, text: "- falsy は fade `0x57EA20` と hit-test `0x581390` の**両方**が消費（描画スキップ＋ヒット除外。極性の厳密値は未確認）。"}
  - {target: 0x5C3110, status: hypothesis, text: "- `0x5C3110` = `__thiscall ret 8`、名前(BSString)→`0x98539F`(strcmp) で section tile を返す（`sMain→[this+0x40]`）。`.id(0xFA8)`=section の `<id>`。"}
  - {target: 0x5CBBAE, status: hypothesis, text: "- `0x5CBBAE` = `SetFloat(menu root, user0, GetSectionTile(\"sMain\").id)`。"}
  - {target: 0xFB1, status: hypothesis, text: "- census: user0..user13 すべてに SetFloat writer（user3=127 / user7=24 / user9=139）。`0xFB1..0xFBB` = user3..user13（従来の「user1..9」前提を訂正）。"}
値表: claims.tsv#44002-44101, targets.tsv

# v800 — `user3` の書き手（永続化）と RaceSexMenu commit 経路

- 目的: `user0 = clicked + user3`（level 再計算）の永続化機構＝**`user3` の書き手**を XML/C++ 両面で特定する。あわせて id `0x62`(98) の commit 経路、id `0xA`(10) の `0x5C2730`/`0x5C30C0` を確定する。
- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt` ＋ exe `zword/samples/Oblivion.exe`（.rdata 直読）。XML = `menus/chargen/race_sex_menu.xml`。`app/` は読み取りのみ。`[確定(アドレス)]`/`[部分確定]`/`[推測]`。

---

## 1. `user3` の書き手の所在

### 1.1 XML 側（動的書込は 0 件）

- `race_sex_menu.xml` の `user3`:
  - **設定（静的）**: `:320` `<user3> 0 </user3>` / `:433` 同 / `:580` 同 / `:188` `<user3> 1 </user3>`（scroll step）/ `:638-643` `<user3> <copy>0.04</copy><onlyif>&xbox;</onlyif><add>0.01</add> </user3>`（slider step distance）。
  - **読み**: `:315`/`:422` `<add src="me()" trait="user3"/>`、`:644` `<user5> <copy src="parent()" trait="user3"/> </user5>`。
  - **`user3` を他要素から書く式（`<user3>` の動的ブロック）は 0 件**。`:638` の `<user3>` は slider の step distance（定数）で、index 永続化ではない。
- → **XML は `user3` を静的に 0/定数で置くだけ**。`[確定(XML)]`

### 1.2 C++ 側（`user3` を書く）

- `push 0xFB1` の全 site = **189**。直後 call で分類: **`SetFloat(0x58CEB0)` = 131（writer）** / `SetString(0x58CED0)` = 27 / `GetFloat(0x588BD0)` = 22（reader）/ 登録 `0x58A0A0` = 1。
- → **`user3` は C++ が書く**（writer 131 site）。`[確定(アドレス)]`

### 1.3 RaceSex 帯での `user3` 書込（実読）

| site | 命令（addr / 生バイト / ニーモニック） | 効果 |
|---|---|---|
| `0x5C472D` | `5c472d: 68 ae 0f 00 00 push 0xfae` → `call 0x588bd0`(GetFloat user0) → `5c4739: d9 e0 fchs` → `5c473f: push 0xfb1` → `call 0x58ceb0` | **`user3 := -user0`** |
| `0x5C4751` | `5c474b: d9 ee fldz` → `push 0xfb1` → `call 0x58ceb0` | 続けて **`user3 := 0`**（net = reset） |
| `0x5C6F74` | `push 0xfae`→GetFloat→`fchs`→`push 0xfb1`→SetFloat（`0x5C3440` の item tile） | `user3 := -user0` |
| `0x5C2B50` | `GetFloat(0xFAE)`→`fchs`→`SetFloat(0xFB1)`; `fld [esp+0xc]`→`SetFloat(0xFB1)`; `fldz`→`SetFloat(0xFB1)` | `user3 := -user0`; `:= arg`; `:= 0`（**reset**。caller 8: `0x5C4BB9`/`0x5C5C0C`/`0x5C80B3`/`0x5C847A`/`0x5C890C`/`0x5C8F8A`/`0x5C9A8A`/`0x5CC10F`） |
| `0x5C8AF9`/`0x5C8BA9`/`0x5C9E25` | `call 0x5C3440`（item tile）→ `fld [0xA6D2D8]` → `push 0xfb1` → SetFloat | `user3 := [0xA6D2D8]`（**= `0xCF000000` = -2147483648.0、sentinel**） |
| `0x5CC107` | `call 0x5C3440` → `push eax; call 0x5C2B50`（`add eax,1; add ebx,4; cmp eax,0x10`） | **16 item ループ**で各 item の user3 を reset |

- **`user3 := user0`（正の retain）は RaceSex 帯（0x5C4000-0x5D0000）に 0 件**（`GetFloat(0xFAE)`→`SetFloat(0xFB1)` の連続を機械走査。`fchs` 付きのみ検出）。`[確定(アドレス)]`

## 2. 断定: `user3` の書き手とトリガ

- **書き手 = C++**（`SetFloat(0xFB1)`、131 site）。XML は静的置値と読みのみ。
- **トリガ = item 構築/更新**（`0x5CC107` の 16-item ループが `0x5C3440`（item tile 取得）→ `0x5C2B50`（user3 reset））。**click の DOWN/UP ではない**。
- **`user3` を `user0` に追従させる「永続化」書込（`user3 := user0`）は見つからない**。RaceSex 帯の `user0`→`user3` 書込は `-user0`（`fchs`）＋ 0/arg/sentinel の **reset のみ**。`[部分確定]`
- → **v793 の「level 再計算」は維持されるが、`user3` が `user0` を追従して永続化する機構は確認できない**。`user3` は C++ が item ごとに **基準値（0/sentinel/arg）を置く**スロットで、click の結果は `user0`（level）にのみ現れ、離すと基準値に戻る。
- → **port への含意**: 「押下中だけ index が動く」挙動が原典どおり。恒久 index が必要なら **menu 側が別途保持**（`user3` への書き戻しではない）。

## 3. id `0x62`(98) の commit 経路（`0x5C91E0`）

- `0x5C91E0` 本体の call 列（実読）:
  ```
  5c920d: mov ecx,ds:0xb333c4      ; Player singleton
  5c9215: mov edx,[eax+0x170]      ; Player vtable+0x170 (=0x526F00)
  5c921b: call edx                 ; -> Player 本体
  5c9228/38/4c: call 0x65d750      ; Player 状態取得（3 回、[+0x98] 検査）
  5c9280/92dd: call 0x716620       ; TESForm/ref 系
  5c932b: call 0x405ce0
  5c934a: call 0x525a70
  5c9353: call 0x527c90
  5c936f: call 0x52cd50
  5c938c/93ac: call 0x5551c0
  5c93b4: call 0x5c2f20            ; ★ sex toggle（v365 既知）
  5c93c8: call 0x526ce0
  ```
- → id `0x62` = **「確定/Done」**で、Player の race/sex を確定適用（`0x5C2F20` = sex toggle を含む）。`[部分確定]`
- **`0x5C28F0`（`0x589B70(0x40C=1036)`=GetMenuByID(RaceSexMenu) → `0x5898F0`(Menu) → `SetFloat(0x1772, 2.0)` + `0x584740` + `0x5FAEA0`）の直接 caller は 0 件**（`call 0x5C28F0` 全走査 0）。→ vtable/間接経由 or 未使用。**`0x5C91E0` は `0x5C28F0` を直接呼ばない**。`[確定(アドレス)(negative)]`

## 4. id `0xA`(10) の `0x5C2730` / `0x5C30C0`

- `0x5C2730`（id 0xA の分岐先）: `0x580120` 相当の UI 同期の後、**`0xFD3`(font) と `0xFD4`(wrapwidth) を GetFloat→f2i→`0x57D2D0`/`0x57D2D0` へ反映**（`5c2746 push 0xfd3` / `5c2764 push 0xfd4`）。
- `0x5C30C0`: **`0xFDE`(string) を `SetString(0x58CED0)`**（`5c30d3 push 0xfde`）＋ `0x580120`。
- **訂正**: 指示文の「`0x5C30C0` が `0xFD8` を書く」は**誤り**。`0xFD8`=ishtml であり、`0x5C2730`/`0x5C30C0` は `0xFD3`/`0xFD4`（font/wrapwidth）と `0xFDE`（string）を扱う。`[確定(アドレス)(negative)]`

## 5. port 要件（2 行）

- **`user3` の永続化**: port は `user3` を XML から動的に書かない（原典も XML は静的置値のみ）。**C++ 側で item ごとに基準値（0/sentinel）を置く**。`user0 = clicked + user3` は**毎フレーム再計算**し、離すと基準値に戻す（「押下中のみ index が動く」）。恒久 index は **menu 側が別途保持**する。
- **`user0` の再計算順**: `user0` を先に再計算（`clicked`/`user3` を読む）→ その値で選択を判定（`0x5CC2AD` の `GetFloat(user0)` 比較）。**`user0` を書いてから `user3` を書く逆順にしない**（`user3` は基準、`user0` は導出）。

## 追加（読み取りのみ）: port に XML 式評価器はあるか

- **ある**。`app/src/main/cpp/ui/menu_xml_interpreter.{cpp,h}` に `MenuExpressionEvaluator`（＋ `MenuDef`/`WidgetDef`/`TemplateDef`/`EvalValue`/`MenuEvalContext`）が実装され、`resolve()` が trait 式を評価する。
  - セレクタ対応: `screen()`/`me()`/`parent()`/`strings()`/`child(NAME)`/`sibling(NAME)`/`last()` ＋ 素の widget 名（ヘッダ §コメント `:23-24`、`.cpp:348/355/368`）。
  - 演算子: `add`/`sub`/`mul`/… ＋ `onlyif`/`onlyifnot`/`onlynotif`（ヘッダ `:13-15`）。
  - テスト: `app/src/main/cpp/tests/menu_xml_tests.cpp` が `screen()`/`me()`/`parent()`/`child()`/`onlyif`/`clicked`（`:171/177/190/207/268/326`）を検証。
- → **「評価器の要否」の新規起票は不要**。実装規模の論点は「評価器の存在」ではなく、**`clicked`(0xFE1)/`user3`/menu cmd をこの評価器のランタイムに配線する**部分。
- **乖離 1 件**: port の `last()` = 「直前に宣言された tile」（`menu_xml_interpreter.cpp:368` コメント「the tile declared just before the current one」）だが、原作 `last()` は `0x58B84B: mov ecx,esi; call 0x5898F0; mov eax,[eax+0x10]`（= Menu の `+0x10`）で**意味が異なる**（v796 `[部分確定]`）。→ L2 後の走査対象。`[確定(ソース)]`

## 陰性対照

- `push 0xFB1` の 189 件を call で分類（writer 131 / reader 22 / string 27 / 登録 1）。同時に `GetFloat(0xFAE)`→`SetFloat(0xFB1)` を RaceSex 帯で走査し、`fchs` 付き（`-user0`）のみ検出（正の retain 0 件）。
- `call 0x5C28F0` 全走査 0 件（直接 caller なし）＝「`0x5C91E0` は `0x5C28F0` を呼ばない」の裏取り。
- port 評価器: `menu_xml_interpreter.{cpp,h}` の存在を実ファイルで確認（コメントだけでなく `EvalValue`/`resolve` の実体）。

## 未確認

- 「click 結果が永続する」原典挙動の実体（menu 側の保持先。`user3` ではない）。→ 実機/静的の追加解析。
- `0x5C91E0` の id `0x62` が「確定」か「キャンセル」か（Player 適用先の詳細）。
- `0x5C28F0` の呼出経路（vtable/間接）。
- port の `clicked`/`user3` 配線の実装状況（評価器はあるが menu cmd 配線は L2 後の走査対象）。

## 追記（2026-12-10）— 指摘 A〜F の追試

### A. HEAD の矛盾（解消）

- `git merge-base --is-ancestor 7203bb9c b887d2ff` = **YES**（`7203bb9c` は `b887d2ff` の**祖先**）。`git branch --contains 7203bb9c`/`b887d2ff` とも `* master`、`git worktree list` の master worktree は `b887d2ff`。
- → **矛盾なし**。`7203bb9c`（実装セッションの #236 ゲート）は **`b887d2ff` の landing 時点で既に履歴内**（=祖先）にあった。新規事象ではない。`HEAD==origin==b887d2ff` は我々の worktree（master）の等式として正しい。`[確定]`

### B. `0x5CC107` の発火頻度（本件の核心）

- `0x5CC107` を含む関数 = **`0x5CA010`**。その先頭は `push 0x40C; call 0x589B70`（=GetMenuByID(1036=RaceSexMenu)）→ 存在すれば `0x5CC1DD` へ、無ければ `0x582160(0,1)` で生成。→ **`0x5CA010` は RaceSexMenu の「open/生成」関数**。`[確定(アドレス)]`
- caller 連鎖:
  - `0x5CC107` ← `0x5CA010` ← **`0x57B7E0`**（`0x582160` で menu manager 取得 → `[+0x1c]`/`[+0x68]` 検査 → `[+0x68].user0(0xFAE)==2.0`(0xA379B4) ゲート → `0x9832E6` cast → `0x5CA010(1)`）。
  - `0x57B7E0` ← **`0x505850`**（`if [0xB333C4](Player)!=0 call 0x57B7E0; return 1`。LE 参照 `0x70D6E8` に 1 件＝vtable/関数表スロット）／ **`0x66EAF0`**（engine、direct caller 15）。
  - `0x5C472D` ← `0x5C4630` ← `0x5CA53A`/`0x5CA5C9`/`0x5CA5EB`/`0x5CA652`/`0x5CA674`（0x5CAxxx）。
  - `0x5C6F74` ← `0x5C6EA0` ← `0x5CBC9F`/`0x5CDBDD`。
- → **item build（`0x5CC107`）は「メニュー open/生成時」**（`0x5CA010` が `GetMenuByID(0x40C)` で存在チェックし、無い時のみ構築）。(b)/(c) ではない。`[部分確定]`（`0x66EAF0`/`0x505850` の完全な呼出周期は未確定）
- **含意**: user3 の reset は **メニュー open 時**に走る。→「押下中のみ index が動く」は、open 以降 user3 が基準値のまま（(a)）で整合。`user0 = clicked + user3` は同フレーム内の一時合成。

### C. sentinel `-2147483648.0` の consumer（未検出 → 降格）

- `0xA6D2D8` の全参照 = **19 件、すべて `fld DWORD PTR ds:0xa6d2d8`**（`0x5C4590`/`0x5C5FFF`/…/`0x802B3A`/`0x88DE94`/`0x88DF51`）。**`cmp`/`comisd` で `0xA6D2D8` を比較する site は 0 件**。
- `0xFB1` を `INT_MIN`(0x80000000)/`0xCF000000` と比較する命令も **0 件**。
- → **「sentinel」は命名にすぎない**（consumer 未検出）。`[部分確定]` に**降格**（`[確定]` を撤回）。

### D. 「retain 0 件」の scope（全 exe）

- 全 exe で **`push 0xFAE` + `GetFloat(0x588BD0)` → 8 命令以内に `push 0xFB1` + `SetFloat(0x58CEB0)`** を機械走査 → **3 件、すべて `fchs` 付き（= `-user0`）**:
  - `0x5C2B55→0x5C2B67`（**帯外**、`0x5C2B50` 内）
  - `0x5C472D→0x5C473F`（帯内）/ `0x5C6F74→0x5C6F86`（帯内）
- → **`user3 := user0`（正の retain）は exe 全体で 0 件**（帯内 2・帯外 1、すべて negate）。`[確定(アドレス)]`（帯外にも retain なし＝「他メニューは retain する」可能性は否定）

### E. writer 131 の帯外分布

- `push 0xFB1` + `SetFloat` の writer = **131**。うち **帯内(0x5C4000-0x5D0000) = 51 / 帯外 = 80**（0x59=11 / 0x5A=24 / 0x5B=16 / 0x5C=4 / 0x5D=25）。
- → **`user3` は RaceSex 専用スロットではない**（80 site が他メニュー）。他メニューの `user3` は別義（scroll step / manual set 等）であり、RaceSex の reset 機構を一般化しない。`[確定(アドレス)]`

### F. `0x5C28F0` の直接 caller 0（間接も確認）

- exe 全体で LE 絶対 `F0 28 5C 00` を検索 → **0 件**（`0x5C28F0` を指す dword が vtable/関数ポインタ表にも無い）。
- → `[確定(アドレス)(negative)]` を**維持**（direct-only ではなくデータ出現 0 を確認）。
- 参考: `0x5CA010`/`0x5C4630`/`0x5C6EA0`/`0x57B7E0`/`0x66EAF0` も LE 出現 **0**（direct 呼出のみ）。

### 追補（指摘 1〜7）

**1. B の残り（caller 実アドレス＋dispatch 到達）**
- `0x5C4630`（func `0x5C4630`-`0x5C47F3`）の caller = `0x5CA53A`/`0x5CA5C9`/`0x5CA5EB`/`0x5CA652`/`0x5CA674` — **すべて `0x5CA010`（0x5CA010-0x5CC1CA）内**。
- `0x5C6EA0`（func `0x5C6EA0`-`0x5C7061`）の caller = `0x5CBC9F`（**`0x5CA010` 内**）/ `0x5CDBDD`（func `0x5CDA30`-`0x5CDEEA`）。
- `0x5CDA30` ← `0x5CE2B4`（func `0x5CDEF0`-`0x5CE561`）← `0x5CE613`（**`0x5CE570` = RaceSexMenu vtable slot11 内**）。
- **click dispatch（slot3 = `0x5CC200`-`0x5CDA23`）は `0x5C4630`/`0x5C6EA0` を call しない**（dispatch 範囲からの直接 caller = **0**）。
- → **`user3 := -user0` は click dispatch 配下にない**。到達元 = `0x5CA010`（open/build）と **RaceSexMenu slot11（`0x5CE570`）**。→ B の結論（**open/refresh 時**）を維持。`[部分確定]`（slot11 の呼出周期は未確定）

**2. `0x57B7E0` の `[+0x68].user0 == 2.0`**
- `0x57B7E0` の `0x582160(0,1)` = **manager singleton**（`0xB3A6E0`、`0x582160` 先頭 `mov eax,ds:0xb3a6e0`）。その `[+0x68]` = **MenuRoot**（v796: `screen()` = `[manager+0x68]`、名前 `MenuRoot`）。
- → `user0==2.0` は **MenuRoot の user0**（別オブジェクト）。race item の user0（index）とは**別オブジェクトの同 trait ID**。→ 「同一スロット」ではない。`[部分確定]`

**3. INT_MIN の clamp 読み（否定）**
- INT_MIN（`[0xA6D2D8]`）を積む 3 サイト（`0x5C8AF9`/`0x5C8BA9`/`0x5C9E25`）はいずれも **`user3 := INT_MIN` → `user3 := [esp+X]` → `user3 := 0.0`**（`fldz`）の 3 連続 SetFloat。**間に clamp 命令なし**。
- → INT_MIN は**直後に上書き**され（net = 0.0）、clamp 用の確定値ではない。→ 「clamp 用の負値」読みは**支持されない**。`[部分確定]`（transient の意図は未確定）

**4. D の関数スコープ再走査**
- `GetFloat(0xFAE)` と `SetFloat(0xFB1)` が**同一関数に共存**する関数 = **44**。うち **`user0` 読 → 8 命令以内に `user3` 書 の直接ペア = 3（すべて `fchs`）**（`0x5C2B55→0x5C2B67` / `0x5C472D→0x5C473F` / `0x5C6F74→0x5C6F86`）。
- → 44 は「同関数で両 trait を使う」だけ。直接ペアは 3 のまま → **retain 0 の結論を維持**。

**5. D と E の突合（1 文）**
- **帯外 writer 80 のうち `GetFloat(0xFAE)` 由来は 0**（直接ペア 3 = 帯内 2 ＋ 帯外 1=`0x5C2B67`。これは `fchs` で retain でない）。→ 帯外 80 は `user0` 以外の源から書いており、D と両立する。

**6. A の文言**（上で訂正済）: `7203bb9c` は `b887d2ff` の **landing 時点で既に履歴内**（祖先）。新規事象ではない。

**7. F の陽性対照（差し替え）**
- LE 絶対検索の陽性対照: **`0x5CC200` → 1 件**（`0x66C598` = RaceSexMenu vtable slot3 の格納）、**`0x595FC0` → 1 件**（`0x66A540` = BookMenu vtable slot3）。→ **検索器は vtable スロット値を検出できる**（陽性成立）。
- `0x5C28F0` → **0 件**（`0x5CA010`/`0x5C4630`/`0x5C6EA0`/`0x5CDA30`/`0x5CDEF0` も 0）。
- **negative の前提**: computed call（`call [base+idx*4]`）でも base が静的なら格納は `.rdata` に残る → データ出現 0 は「vtable/関数ポインタ表に無い」の証拠になる。`[確定(アドレス)(negative)]` 維持。

### 追補2（指摘 1〜3、最終 3 点）

**1. slot11 の周期と分岐構造 → (c) 確定**
- slot11（`[menu+0x2C]`）の caller = **23 site（すべて間接）**、所属関数は engine 帯（`0x899B6A`/`0x89B3CC`/`0x89D0C4`/`0x8D33E0`/`0x8F59E0`/`0x92A350` …）。基底 `Menu` slot11 = `0x60D0A0: ret`（no-op）、RaceSexMenu slot11 = `0x5CE570`。
- **`0x5C472D`/`0x5C4751` は同一基本ブロック**（`0x5C472D`〜`0x5C476A` に `jcc` なし）: `user3 := -user0`（`0x5C4746`）→ `:= 0`（`0x5C4758`）→ `:= 0`（`0x5C476A`）。
- → **`-user0` は死書込み**（直後に上書き）。実効 = **`user3 := 0`**。→ **(c) 確定**: `-user0` は死経路、効くのは `:= 0` のみ。
- → **発振しない**（`u = clicked + 0 = clicked` の 0/1）。B = 「open/refresh（および slot11）で `user3 := 0`」。`[確定(アドレス)]`

**2. SetFloat の受け手オブジェクト（別タイル）**
- `0x5C4630`: `0x585410(0xA6D318, arg)`（`0xA6D318` = **`"race_template_toggle"`**）で**名前からタイルを取得** → `esi` = その tile → `esi` に user3 を書く（`ecx=esi`）。**`this`(edi) ではない**。
- `0x5C6EA0`/`0x5C8AF9`: `call 0x5C3440`（item tile 取得）の戻り（`eax`→`esi`/`ebp`）に user3 を書く。
- `0x5C2B50`: 引数（`[esp+8]`）= `0x5CC107` ループが `0x5C3440` の戻り（item tile）を渡す → item tile に書く。
- → **書き先 = 別タイル**（`race_template_toggle` tile / item tile）。**scroll bar の user3（step=`1`）とは別タイル** → 「user3=0 で step 消失」の反例は**立たない**。`[確定(アドレス)]`

**3. INT_MIN 3 サイトの分岐構造（同一基本ブロック）**
- `0x5C8AF9`〜`0x5C8B26` は**同一基本ブロック**（`jcc` なし）: `user3 := INT_MIN`（`0x5C8B00`）→ `:= [esp+0x1c]`（`0x5C8B14`）→ `:= 0.0`（`0x5C8B26`）。
- → INT_MIN と `[esp+0x1c]` は**死書込み**、実効 = **`0.0`**。→ 「clamp 用の負値」に戻さず、**「INT_MIN は書くが即上書き、実効なし」**で確定。`[確定(アドレス)]`

**4/5（L2 後）**: 4 = MenuRoot の user0 を 2.0 にする writer（未確認）。5 = **「クリック時に menu 側の退避スロットへ保存」は未検証**（`user3` が open で 0 に落ち、`user0 = clicked + user3` だけなら click の効果は残らない。次段で user0 の再計算元を確認する）。

### 追補3（canon 衛生、指摘 1〜4）

**1. `user3` の canon 定義更新**（`v797_user_traits.md` §user3 に反映済）
- `user3` は 2 母集団: **(A) scroll/slider タイル**（XML 静値の step、生きている）/ **(B) item/template タイル**（C++ が open で `user3 := 0`、`user0 = clicked + user3` は `user0 = clicked` に**縮退**）。
- → port は `user3` を「意味のある状態変数」として実装しない。

**2. XML の `user3` 読み 3 サイトの親タイル**（= item/template タイル。scroll ではない）
- `race_sex_menu.xml:315` `<add src="me()" trait="user3"/>` — 親 = **`race_template_button`**（`race_template_button_layout`, id 101）→ `me()` = **button item tile**。
- `race_sex_menu.xml:422` `<add src="me()" trait="user3"/>` — 親 = **`race_template_toggle`**（id 102）→ `me()` = **toggle tile**。
- `race_sex_menu.xml:644` `<user5> <copy src="parent()" trait="user3"/> </user5>` — 親 = **`race_template_slider_bar`**（`<template name="race_template_slider">` :562 の `race_template_slider` rect 内の image :624）→ `parent()` = **`race_template_slider`**（**toggle ではない**）。→ **`:644` は (A) 母集団**（slider の静値 user3 = 0）を読む。
- **訂正（指摘 A）**: 3 サイトの内訳 = `:315`（button, **(B)**）/ `:422`（toggle, **(B)**）/ **`:644`（slider, (A)）**。→ **2 サイトが (B)、1 サイトが (A)**。「3 サイトとも実効 0」は**誤り**（`:644` は slider の静値 user3）。`[確定(XML)]`

**2b. slider と bar の user3（指摘 B）**
- `race_template_slider`（rect :563, id 103）: `<user3> 0 </user3>`（:580 静的 "manual set value"）。`race_template_slider_bar`（image :624）: `<user3>` = **step distance**（:638-643、`0.04`/`0.05`）、`<user5>` = `parent().user3` = **slider の user3 = 0**。
- → **bar の step user3 = 0.04（生きている）**、slider の user3 = 0（静的、C++ は item/template タイルのみ書くので slider は触らない）。**step 0 の実害なし**（bar の step ≠ 0）。`[確定(XML)]`

**C. `0x5C4630` の write は無条件（指摘 C）**
- `0x5C4630`（`0x5C4630`-`0x5C47F3`）内の `jcc` は **1 件のみ**、write 列（`0x5C472D`-`0x5C476A`）の直前は**直線**（SetFloat 連続）。→ **`user3 := 0` は引数非依存・無条件**。5 caller の引数（`[esi+0x40]`/`[esi+0x44]`/`[esi+0x48]`）は `0x585410(name, arg)` の lookup 用で、書込み条件には使われない。→ 「open で無条件 0」維持。`[確定(アドレス)]`

**D. `add trait="user3"` の評価は残す（指摘 D）**
- `:315`/`:422` の `<add src="me()" trait="user3"/>` は user3=0 で**加算として無効**だが、port は「**user3 を読んで加算する**」形を保つ（0 決め打ちで式を削らない）。後の改変に耐える。`[確定(XML)]`

**E. (A) の一般化（指摘 E）**
- `user3 = step` は RaceSex 固有でなく **scroll 系タイルの体系的な慣習**（`vertical_scroll.xml:18` が裏取り）。→ 母集団 (A) = 「**scroll 系 = step（system-wide）**」と一般化する。

**3. slot3(click) と slot11 のフレーム内順序 → 非拘束（open）**
- slot3（click）= **input 経路**（`0x57F9F0` = Tile::HandleClick）。slot11 = **engine 帯（`0x89`-`0x92`、23 site）**。両者は**別経路**。
- **user3 の実効が常に `:= 0`**（`-user0` は死書込み）なので、frame でも open でも `user0 = clicked` で**同一結果** → **順序は非拘束**。23 site は「slot11 が汎用仮想である」ことの証拠で、周期の証拠ではない。`[部分確定]`（順序は open のまま）

**4. `0xA6D318` の型**
- `0xA6D318` = **`const char*`**（`.rdata` の文字列 `"race_template_toggle"` の先頭 VA）。**trait id ではない**（trait id は `0xFA8` 級の小整数）。
- `0x585410(name_ptr, ...)` = **名前でタイルを引く**経路 → **v790 の一般則「消費は (a) 即値 id と (b) 名前解決の 2 経路」の (b) の実例**。`[確定(アドレス)]`

**INT_MIN 3 サイトへの negative 注記**
- `0x5C8AF9`/`0x5C8BA9`/`0x5C9E25` の `SetFloat(user3, INT_MIN)` は **`[確定(命令)(negative)]`**: 同一基本ブロック内で直後に `[esp+X]`→`0.0` と上書きされ、**実効なし**。「sentinel」に戻さない。

### 追補4（指摘 1〜5、最終）

**1. `:644` は bar の `user5`（user3 ではない）→ B 維持**
- `race_sex_menu.xml:624-648`（`race_template_slider_bar` image）: `:638-642` `<user3>` = step distance（`0.04`/`0.05`）、`:643` `<user4>` = jump、**`:644` `<user5> <copy src="parent()" trait="user3"/> </user5>`**。
- → `:644` が書くのは **bar の `user5`**（`parent()`=slider の user3=0 を user5 へコピー）。**bar の `user3`（0.04 step）は不変**。→ **step 0 の実害なし**（B 維持）。`[確定(XML)]`

**2. 文言訂正: 値は依然すべて 0（分類のみ訂正）**
- `:315`/`:422`/`:644` の**読む値は 3 サイトとも 0**（`:644` は (A) slider の静値 0）。誤っていたのは「3 サイトとも (B)」という**分類**のみ。→ canon は「**3 サイトとも値は 0（`:644` は (A) 由来の 0）**」と表現する（「実効 0 は誤り」は撤回）。`[確定(XML)]`

**3. `0x5C4630` の唯一の jcc は write 列の後方 → 無条件**
- `0x5C4630` 内の jcc = **`0x5C47A8: je 0x5C47C0`**（1 件のみ）。**write 列（`0x5C472D`-`0x5C476A`）より後方**。→ write は skip され得ない = **無条件**。C 維持。`[確定(アドレス)]`

**4. `:251` は pane の user0（bar ではない）**
- `race_sex_menu.xml:247-253`（`race_template_pane` / `race_pane` rect, id 100）: `<visible> = (me().user0 == RaceSexMenu.user0)`。→ 読むのは **pane の user0**（bar ではない）。
- **`race_template_slider_bar` は `<user0>` を持たない**（user1..user6/user8/user13 のみ）。→ bar の user0 は未使用。slider rect の user0 = `child(race_template_slider_bar).user7`。→ 「bar の user0 = clicked + user3」の前提は成立しない。`[確定(XML)]`
- 補足: `user0 = clicked + user3` の原始演算は **item/template タイル（button/toggle）**の式（`:315`/`:422`）。pane の user0 は状態値（menu の user0 と比較）。

**5. `vertical_scroll.xml:18` の実値 = 1（非 0）**
- `vertical_scroll.xml:18` `<user3> 1 </user3>`（step = **1**）。`horizontal_scroll.xml:16` も `<user3> 1 </user3>`。→ scroll 系は**既定 step 1 を持つ**（名目でなく実値）。`<user3>` を持つ prefab = **7**（button_long/horizontal_scroll/horiz_floating_scroll/item_listing/skill_item/vertical_scroll/vert_floating_scroll）。`[確定(XML)]`

### 追補5（指摘 A〜D、最終）

**A. `0x5C4630`-`0x5C472D` に分岐・早期 return は 0 件 → C 完全に閉じる**
- 広い正規表現 `grep -cE "\b(l?jmpq?|loop(e|ne|z|nz)?|jecxz)\b"` = **0**（`ljmp`/`jmpq`/`loop*`/`jecxz` を含む。`\bjmp ` だけでは `jmpq` を落とす）。範囲内 `ret` も `grep -cE "\bret\b"` = **0**。
- → write 列（`0x5C472D`-`0x5C476A`）へ飛び込む分岐・早期 return は無い（唯一の jcc `0x5C47A8` も write 列の後方）。`user3 := 0` は**無条件**、C は skip 不能。**`[確定(命令)(negative)]`**（条件付きと読む余地なし）。

**B. `bar.user7` の書き手と `slider.user0` の読み手 → L2 後（`user7` の項）**
- slider rect の `user0 = child(race_template_slider_bar).user7`（`:577`）、bar は `user7` を持たない（user1..6/8/13）。bar の `user7` 相当（現在値）の供給元と slider `user0` の XML consumer が未採取 → **step 0.04 が実際にどこへ流れるか**（位置鎖の成立/不成立）は L2 後の走査項目。`[未確定]`

**C. `user0` は所有者ごとに別義（canon 1 行）**
- **menu の `user0` = 状態**（`RaceSexMenu.user0`、`== 2.0` ゲート）。**tile の `user0` = 押下インジケータ**（`clicked + user3` の結果）。同じ trait id が **owner で意味を変える**。`user3` と同じ母集団分離を `user0` にも適用する。`[確定(命令)]`（詳細 `v797` §user0）

**D. bar の `user0` = 生成されるが未消費（canon 1 行）**
- engine が全タイルで `user0 = clicked + user3` を回すなら bar にも `user0` はできるが、**bar に XML consumer が無い**（`race_template_slider_bar` は `<user0>` を持たない）→ 「bar では成立しない」ではなく「**生成されるが未消費**」。port で「consumer 無しだから計算しない」と最適化すると、後で consumer が付いたときに壊れる。`[確定(XML)]`

## 来歴

- ユーザー指示 2026-12-10（v800）。C++ = objdump 実読（`0x5C472D`/`0x5C6F74`/`0x5C2B50`/`0x5C91E0`/`0x5C2730`/`0x5C30C0`/`0x5CC107`）＋ exe `.rdata`（`[0xA6D2D8]`）。XML = `race_sex_menu.xml`。port = `app/src/main/cpp/ui/menu_xml_interpreter.{cpp,h}`（読み取りのみ）。`app/` 非編集。

## 追補6（lane S/X の確定、2026-12-10）— `user0` は `+=`、`0x5B6CC4` は MapMenu

**1. `user0` の再計算は `+=`（基数＝現在値）。`:= clicked + user3`（基数 0）は誤り**
- 評価器 acc は `Tile::Value::number(+0x04)`。`0x58BEE0` 冒頭 `0x58BF74 fld [esi+4]`（現在値）を基数に畳み、`0x58CA34 fstp [esi+4]` で書戻す → **`user0_new = max(user0_old + clicked + user3, 0)`**。
- 根拠 XML: button 行 `race_sex_menu.xml:313-317` = `<add me().clicked/> <add me().user3/> <max>0</max>`。`clicked` は 1 パルスで index が 1 進む。
- → canon の `user0 = clicked + user3` は「**`+=`（base=現在値）**」に訂正。`docs/chargen_ui_spec.md:546-547` と port `menu_xml_interpreter.cpp` の zero-seed（L224/268）が要確認。

**2. `0x5B6CC4` は scroll ではない — MapMenu slot4（マップアイコン click）**
- `0x5B6C90` = 関数 head、vtable `0xA6CC9C` slot4、RTTI `.?AVMapMenu@@`。caller = `0x57FC0A call [vtable+0x10]`、id = `ftol(GetFloat(menu,0xFA8))`。
- `0x2B`(43) = `map_menu.xml` の `map_world_icon` の `<id>43</id>`（**入力イベントコードではなくタイル id**）。
- 効果: `user7=100.0`、`this.[+0x5c]` に絶対 depth/x/y 複写、`string←user4`、`visible=2.0`。`push 0xFE1`(clicked)=0・`push 0xFB7`(user9)=0。
- → **R の「scroll タイル／関数 `0x5B6040`」は誤帰属**（`0x5B6040` dword=0 件）。スクロールは別途。

**3. pane の `user0` と `<visible>`**
- pane `:275` は `<user0> 0 </user0>`（literal）。builder `0x5C4340` が `pane.id := index`（`0x5C43F5`）と `pane.user0 := index`（`0x5C4435`）を**両方**書く。
- `<visible>`（`:250-253`）= `me.user0 == RaceSexMenu.user0`。C++ `0x5C6483-8A` は `GetFloat(menu.[+4],0xFAE) vs GetFloat(pane,0xFA8)` = **`menu.user0 == pane.id`**（builder が両方 index にするので等価）。周期 = `menu.user0 != user10(0xFB8)` の**変化時のみ**（`0x5C9B0C`）。
- falsy は fade `0x57EA20` と hit-test `0x581390` の**両方**が消費（描画スキップ＋ヒット除外。極性の厳密値は未確認）。
- → pane の `user0` は「static 0」ではなく、**builder が index を書く**（S の「static 0」は初期値のみ）。

**4. `RaceSexMenu.user0` = 現在ページ id**
- `0x5C3110` = `__thiscall ret 8`、名前(BSString)→`0x98539F`(strcmp) で section tile を返す（`sMain→[this+0x40]`）。`.id(0xFA8)`=section の `<id>`。
- `0x5CBBAE` = `SetFloat(menu root, user0, GetSectionTile("sMain").id)`。

**5. user trait は user7 だけでなく全 user0..13 に engine writer**
- census: user0..user13 すべてに SetFloat writer（user3=127 / user7=24 / user9=139）。`0xFB1..0xFBB` = user3..user13（従来の「user1..9」前提を訂正）。
- → 「user7 絶対 read-only」は誤り。read-only 記述は trait ごとに再点検。
