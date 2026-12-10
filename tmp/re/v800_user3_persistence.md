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

## 来歴

- ユーザー指示 2026-12-10（v800）。C++ = objdump 実読（`0x5C472D`/`0x5C6F74`/`0x5C2B50`/`0x5C91E0`/`0x5C2730`/`0x5C30C0`/`0x5CC107`）＋ exe `.rdata`（`[0xA6D2D8]`）。XML = `race_sex_menu.xml`。port = `app/src/main/cpp/ui/menu_xml_interpreter.{cpp,h}`（読み取りのみ）。`app/` 非編集。
