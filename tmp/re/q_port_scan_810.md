# q_port_scan_810 — L2 後 port 走査地図（Q レーン、read-only）

[2026-12-10 JST]

- 目的: L2 後の修正を速くするため、`app/src/main/cpp` の trait 消費・状態保持が canon（`tmp/re/v789`・`v790`・`v796`・`v797`・`v800`）とどう一致／乖離しているかの地図を作る。
- 範囲: `app/src/main/cpp`（`third_party/**`・`include/**` を除外。`app/` は編集しない）。読み取り専用。
- 対象 exe: `Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、dump `/tmp/opencode/objdump_text.txt` md5 `e32d8669108dab85c334ce1a8d6f9f7c`（再生成なし）。
- 走査基点 SHA: `c319172232fd0ff723ef9ba7e07104b6b1c34d80`（origin/main と一致。`git fetch` は ssh.exe 不在で FAIL、refs 比較で一致を確認）。
- 判定語: `[確定(命令)]` / `[確定(アドレス)(negative)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 前提（走査で判明した構造）

- `MenuXmlInterpreter`（`ui/menu_xml_interpreter.{cpp,h}`）は **trait を名前で解決する**。即値 trait id は一切使わない。宣言済み trait は `w.traits` / `menu_def->traits` から引き、特殊 trait だけ `widgetTrait`/`menuTrait` で分岐する（`ui/menu_xml_interpreter.cpp:397-487`）。
- **`MenuXmlInterpreter::buildMenuDef` / `resolve` / `resolveMenu` は非テストの呼び出し元が 0**（`ui/menu_xml_interpreter.cpp:738/771/777` が定義、`ui/menu_ui_instantiator.cpp` も非テスト呼出 0）。つまり XML 評価器スタックは**現時点で host テスト専用**で、生きたアプリの描画には未配線。実 UI は手書きパネル（`ui/race_sex_panel.cpp`・`ui/ui_*.cpp`）。
- したがって「即値 id 経路」は port に**構造的に存在しない**（id 定数 0 件）。名前解決経路は存在するが、live では未配線。

### Task 1 — `v789` の 10 パターンを `app/src/main/cpp` 全体へ

| # | パターン（残骸の定義） | 走査語（ripgrep, `--glob '!third_party/**' --glob '!include/**'`） | ヒット | file:line |
|---|---|---|---:|---|
| 1 | `depth` を「水平オフセット」 | `depth.*(horizontal\|x.?offset)` | **0** | — |
| 2 | `0xFDA`/`0xFD9` = `filewidth`/`fileheight` | `0xFDA\|0xFD9` | **0** | — （正: `ui/menu_xml_interpreter.cpp:417-431` が filewidth/fileheight を「ネイティブ画素サイズ」で実装） |
| 3 | `+0x54`/`+0x5c` を「同一欄・layout 勝ち」 | `0x54\|0x5c` | **0（layout 文脈）** | 唯一の一致は顔モーフ slot: `ui/race_sex_panel.cpp:206`（`Tone slot +0x54`）/`:227`（`Brow slot +0x5c`）。canon パターン3の parallax/render とは別物 |
| 4 | `0xFAB` を x 加算点 | `0xFAB` | **0** | — |
| 5 | 「グループ親で 1 回で等価」 | `per.?image\|group.?parent\|once.*parent` | **0** | — |
| 6 | `#BSSTREAMHEADER#` を「バイトあり」 | `BSSTREAMHEADER` | **0** | — |
| 7 | `wraplimit` を「行数制限」（事実断定） | `wraplimit\|wrapLimit\|wrap_limit` | **0** | — （`wraplimit` トークン自体が port に無い） |
| 8 | `wraplimit`(`0xFD5`) を「高さとして効く」断定 | `0xFD5\|0xFD6` | **0** | — |
| 9 | `pagecount`(`0xFEF`) を「consumer あり」（即値前提） | `0xFEF\|pagecount\|pageCount` | **0（非テスト即値）** | 非テストは 0。名前解決 consumer は `ui/menu_xml_interpreter.cpp:400`（宣言済み trait を汎用読み）だが未配線。live の本読みは `ui/ui_book_reader.h:44` `getPageCount()`（自前ページ数） |
| 10 | 9-slice の UV を「`0..1` 全体」 | `nine.?slice\|9.?slice\|0\.\.1` | **0（誤断定）** | 正しい記述のみ: `ui/ui_draw_helper.cpp:485-506`、特に `:491`「uMax/vMax is w/filewidth …, never 1.0: 0..1 is only right when w == filewidth」 |

- `docs/` の残骸混入は本走査では対象外（`app/` のみ）。パターン 9/10 は **docs とコードがむしろ正**（コードが訂正済み canon に一致）。

### Task 2 — trait 消費の 2 経路（即値 id / 名前解決）

走査語は trait 名（`"pagecount"` 等の文字列）と trait id hex（`0xFEF`/`0xFD5`/`0xFDA`/`0xFD9`/`0xFAB`/`0xFE4`/`0xFB1` 等）。名前解決は `ui/menu_xml_interpreter.cpp:397-487` と `ui/menu_ui_builder.cpp:29-33/128`、`fillResolved` の汎用蓄積（`:580-602`）。

| trait | id | 即値 id ヒット | 名前解決の扱い | 非テスト consumer |
|---|---|---:|---|---|
| `pagecount` | `0xFEF` | **0** | 宣言 trait なら汎用読み（`:400`）、`user_traits`/`traits` に蓄積（`:600-601`） | XML 経路は未配線。live は `ui/ui_book_reader.*` が自前 `pages` で代替（`ui/ui_book_reader.h:44`） |
| `wraplimit` | `0xFD5` | **0** | 宣言 trait なら汎用読み可 | **0（consumer 不在）**。port は `wraplimit` を一切読まない |
| `wrapwidth` | `0xFD4`※ | **0** | — | **`ui/menu_ui_builder.cpp:128`** `node.wrap_width = traitNumber(widget.traits, "wrapwidth", 0.0f)`（唯一の生きた consumer） |
| `cropoffset*`（`cropx`/`cropy`） | `0xFDA`/`0xFD9` | **0** | **解決しない**（`ResolvedWidget`/`MenuUiNode` に crop フィールド無し。`widgetTrait` に crop 分岐無し）→ **名前解決の取りこぼし** | 手書きパネルが atlas 矩形で直接 crop（`ui/ui_inventory_panel.h:77` の `cropx,cropy,...`、`ui/*_options_ui.cpp` の `drawCropped`） |
| `depth` | `0xFAB` | **0** | 宣言 trait → `rw.depth`（`:588`）/`out.depth`（`:800`）/`node.depth`（`ui/menu_ui_builder.cpp:102`）。未宣言は 0.0 補完（`:463-466`・`:482-484`） | `node.depth` の読者は 0（書くだけ） |
| `clicked` | `0xFDD` | **0** | 宣言 trait なら汎用読み可（テストは静的宣言 `tests/menu_xml_tests.cpp:274-275`）。**runtime の書き手は 0** | 0（状態として保持しない。Task 4） |
| `clickedfunc` | `0xFE4` | **0** | **解決しない**（分岐・consumer とも 0） | 0（Task 3） |
| `user0..9` | `0xFAE..0xFB7` | **0（id 定数）** | 汎用に `user_traits`/`traits` へ蓄積（`:600-601`）。特殊 consumer は手書き側（Task 7） | 下記 Task 7 |

- `wrapwidth` の id は canon で `0xFD4` 相当（`wrapwidth`。`wraplimit`=`0xFD5`）。port は id を使わないため hex は 0。
- 名前解決の取りこぼし（重点）: **`cropoffset*` が `widgetTrait` に無く、`ResolvedWidget`/`MenuUiNode` に格納先も無い**。`clickedfunc` も同様に 0。`wraplimit` は読めるが consumer が無い。

### Task 3 — `clickedfunc`(`0xFE4`) は port で生きているか（原作 dead）

- 走査語: `clickedfunc|clicked_func|clickedFunction|0xFE4|0xfe4`、範囲 `app/src/main/cpp`（`third_party`/`include` 除外）。
- 結果: **0 件**。`[確定(アドレス)(negative)]`（原作 dead と一致。port も未実装＝consumer 無し）。
- 参照箇所: なし。

### Task 4 — `clicked` を port が「状態」として保持していないか

- 走査語: `\bclicked\b`、`isclicked|clicked_|m_clicked|clickedState|clickState|wasClicked`。
- 結果: **`clicked` という名前の状態フィールド／runtime writer は 0**。
  - 出現はコメントとテストのみ: `engine/renderer.cpp:8342`・`:8522`（説明コメント）、`tests/menu_xml_tests.cpp:258-298`（XML に `<clicked>` を静的宣言して評価器を試験）。
  - UI の押下状態は別機構 `UIButton::pressed`（`ui/ui_button.h:117`、`isPressed()`=`ui/ui_button.h:43`）。これは「現在押しているか」の visual state で、原作の `clicked` trait パルス（1.0/0.0）とは別物。
- 判定: **状態として保持していない** → 原作（write-only の数値パルス）と整合。`[確定(命令)(negative)]`。

### Task 5 — `user3` を port が状態変数として実装していないか（原作 item タイルで実効 0）

- port は **`user3` を `Element` の状態フィールドとして保持している**:
  - `ui/race_sex_panel.h:179` `float user3 = 0.0f;` / `:180` `int user3_writes = 0;`
  - `ui/race_sex_panel.cpp:1116-1118` で 3-write（sentinel `-0.0f` → `e.value` → `0.0f`）を記録。sentinel 定義 `ui/race_sex_panel.cpp:1081`。
- ただし **非テストの読み手は 0**（`e.user3`/`e.user3_writes` を読むのは `tests/race_sex_panel_tests.cpp:1139-1146` のみ）。最終値は `0.0f` で、原作 (B) item/template の「実効 0」と一致。意味のある状態変数としては未使用。
- 判定: **形式は「状態として保持」、実効は 0**。canon「port は user3 を意味のある状態変数として実装しない」に対し、**テスト観測用の write-only フィールドが残る**点だけ形が違う（`[確定(命令)]`）。

### Task 6 — `last()` 実装と原作の乖離（修正しない）

- port 実装: `ui/menu_xml_interpreter.cpp:368-374`
  - `:369` コメント「`"last()"` = the tile declared just before the current one.」
  - `:371` `findPreviousSibling(*ctx.widget_def, ctx)` → 実体 `ui/menu_xml_interpreter.cpp:106-122`（**同じ親の子リスト上で直前の兄弟**を返す）。
  - テスト `tests/menu_xml_tests.cpp:557`「last() reads the previous sibling」。
- 原作（dump 実読）: `0x58B84B` `mov ecx,esi` → `0x58B84D` `call 0x5898F0` → `0x58B852` `mov eax,[eax+0x10]`。`0x5898F0`（`0x5898F0-0x589926`）は `+0x10` 親鎖を最上位まで遡り、型 id `0x389`(menu) の `[menu+0x44]` を返す（`0x589922` `mov eax,[esi+0x44]`）。よって原作 `last()` = **`[[0x5898F0(self)]+0x10]`**（= `[menu+0x44]` の `+0x10`）。`[menu+0x44]` の意味は `[未確定]`（`tmp/re/v796_selectors.md` §未確認）。
- **乖離（1 行）**: port は「同じ親の直前の兄弟（宣言順）」を返すが、原作は「root menu getter `0x5898F0` の返り値 `[menu+0x44]` の `+0x10`（親/next 鎖）」で、**兄弟順ではなく親鎖由来**（軸が別）。`[確定(命令)]`（port）/ `[部分確定]`（原作の `+0x44` 意味）。
- 文書とコードの不一致: `docs/MENU_XML_INTERPRETER_DESIGN.md:146` は `last()` を「同じ親の**最後の**兄弟ウィジェット」と書くが、コードは「**直前の**兄弟」。docs が誤り（コード正）。

### Task 7 — `user0` の owner 別義（menu=状態 / tile=押下）が潰れていないか

- 評価器は owner を構造で分離: menu 側 `menu_def->traits["user0"]`（`ui/menu_xml_interpreter.cpp:470-487` の `menuTrait`）と tile 側 `w.traits["user0"]`（`:397-468` の `widgetTrait`）は**別マップ**。`me()` は `self_is_menu`（`:330`）で振り分け → **潰れていない**。`[確定(命令)]`。
- menu `user0` = 状態（port の手書き側）:
  - `ui/race_sex_panel.h:222` `current_page_ mirrors the +0xFAE "current page" value`
  - `ui/ui_inventory_panel.h:55` `InventoryMenu.user0: 1=All, 2=Weapons, …`
  - `ui/video_options_ui.cpp:39`（`VideoMenu.user0`）、`ui/ui_pause_menu.cpp:18`（`pause_background user0`）、`engine/renderer.cpp:9728`（`OptionsMenu.user0 == 2.0f`）、`ui/ui_message_box.h:20`（`background.user0 - 24` wrap 幅）
- tile `user0` = 押下インジケータ（原作 `user0 = clicked + user3` → item tile で実効 `clicked`）:
  - port は**押下インジケータとして実装していない**（`user0 = clicked` に相当する consumer は 0）。押下の見た目は `UIButton::pressed`（`ui/ui_button.h:117`）で代替。
  - `race_template_toggle` の user0（index cycler）は port の `Element::index`（`ui/race_sex_panel.h:172`）として実装、コメント `ui/race_sex_panel.h:274`・`ui/race_sex_panel.cpp:823`。
  - 注意: `Element::user0_id`（`ui/race_sex_panel.h:153`、`ui/race_sex_panel.cpp:49/54`）は「slider が消費する 2 つ目の id（user0 スロット）」で、原作 trait の `user0` とは別概念。名前だけの衝突（意味の潰れではない）。
- 判定: owner 別義は**潰れていない**（menu/tile は別マップ、加えて手書き側は別フィールド）。ただし **tile user0 = 押下インジケータの consumer が port に無い**（欠落であって潰れではない）。`[確定(命令)]` / `[部分確定]`（tile 側の欠落）。

---

## 判定

- Task 1: 10 パターンすべて `app/src/main/cpp` に残骸なし（パターン 3 は顔モーフの別用途のみ、9/10 はコードが訂正済み canon に一致）。`[確定(命令)]`。
- Task 2: 即値 id 経路は port に存在せず 0。名前解決の**取りこぼし**は `cropoffset*`（格納先なし）と `clickedfunc`（分岐なし）、consumer 不在は `wraplimit`。`pagecount` の XML consumer は未配線（live は `ui_book_reader` 自前）。`[確定(命令)]` / `[部分確定]`（配線状況）。
- Task 3: `clickedfunc`(`0xFE4`) は port で 0 件＝死んでいる。`[確定(アドレス)(negative)]`。
- Task 4: `clicked` は状態として保持されない（`UIButton::pressed` は別物）。`[確定(命令)(negative)]`。
- Task 5: `user3` は `Element` 状態フィールドとして**保持される**が write-only・最終 0.0（実効 0）。`[確定(命令)]`。
- Task 6: port `last()` = 直前兄弟（`menu_xml_interpreter.cpp:368-374`/`106-122`）。原作 = `[[0x5898F0(self)]+0x10]`（親鎖由来）。**軸が別**。`[確定(命令)]`（port）/`[部分確定]`（原作 +0x44）。
- Task 7: owner 別義は潰れていない（別マップ）。tile user0=押下 の consumer は欠落。`[確定(命令)]` / `[部分確定]`。

## 陰性対照

- 名前検索器は生存（陽性）: `wrapwidth` → `ui/menu_ui_builder.cpp:128`、`user3` → `ui/race_sex_panel.h:179` を同一手法で検出。
- hex 検索器は生存（陽性）: `0xFB1` → `ui/race_sex_panel.cpp:1077`、`0xFAE` → `ui/race_sex_panel.h:222`（いずれもコメント）を検出。よって Task 2/3 の `0xFE4`/`0xFEF`/`0xFD5` = 0 は「検索不能」ではなく「不在」。
- 語の切り分け（陽性対照つき 0）: `clickedfunc`=0 の一方、`clicked` は `tests/menu_xml_tests.cpp:274-275` に出現 → 検索器は両者を区別できている。
- Task 1 の `0x54`/`0x5c` 検索器は生存（`ui/race_sex_panel.cpp:206/227` の顔モーフ slot を検出）。canon パターン3 の layout 文脈だけが 0。
- `last()` 検索器は生存: `ui/menu_xml_interpreter.cpp:369`・`tests/menu_xml_tests.cpp:537/557` を検出。

## 未確認

- `0x5898F0(self)` が返す `[menu+0x44]` のフィールド意味（`tmp/re/v796_selectors.md` §未確認 のまま）。原作 `last()` の厳密な選択対象はこれに依存。
- `MenuXmlInterpreter`/`MenuUiBuilder`/`MenuUiInstantiator` が**将来 live 配線される予定か**（現状非配線）。配線時に `cropoffset*` 取りこぼしと `last()` 乖離が実害化する。
- `wrapwidth` の trait id（本便は canon 表記 `0xFD4` を仮置き。exe 直読は未実施）。
- tile `user0` = 押下インジケータを port が**今後実装する必要があるか**（現状 consumer 0 で欠落）。

## 次

- L2 で XML 評価器を live 配線する前に、(a) `cropoffset*` を `ResolvedWidget`/`MenuUiNode` へ追加、(b) `last()` を原作 `[[0x5898F0(self)]+0x10]` に合わせるか port 独自仕様として明文化、の 2 点を起票候補に。
- `wraplimit` を port が実装しない方針の明文化（consumer 0 の裏取りは本ファイル）。
- `Element::user3`（write-only, final 0.0）は canon と実効一致。テスト観測フィールドとして残すか、コメントで「状態変数ではない」と明記するかは人間判断。

## 追補（訂正、2026-12-10）— builder/instantiator は dead、wrapwidth consumer も dead

**訂正: 「唯一の生きた consumer は wrapwidth」は誤り**
- `MenuUiBuilder` は `MenuUiInstantiator` からのみ呼ばれ、`MenuUiInstantiator` は**非テスト呼出 0**（`tests/` にも参照なし。`ui/menu_ui_instantiator.*` 自身のみ）。
- `MenuXmlInterpreter` も非テスト呼出 0（`tests/menu_xml_tests.cpp` のみ）。
- 3 クラスとも `CMakeLists.txt:437-440` でビルド対象だが **live の呼出は 0** → `ui/menu_ui_builder.cpp:128` の `wrapwidth` consumer は **dead code**。
- → 訂正: **XML パスの trait consumer は全て dead（live 0）**。live な trait 保持は手書きパネル（`ui/race_sex_panel.h:179` の `Element::user3` 等）のみ。「wrapwidth のみ live」は取り下げ。

**判定範囲（「非テスト呼出 0」の根拠）**: `grep -rlnE "Menu(XmlInterpreter|UiBuilder|UiInstantiator)" app/src/main/cpp --include=*.cpp --include=*.h` から `graphify-out/` を除外。ヒットは各クラスの `.cpp/.h` と `tests/menu_xml_tests.cpp` のみ。JNI（`jni_bridge.cpp`/`native_activity.cpp`）参照 0。`CMakeLists.txt` には 3 ファイルとも含まれる（ビルドはされるが未使用）。

**user0 consumer 不在の意味（1 行）**: `menuTrait`/`widgetTrait` の別マップで owner 別義は潰れていないが、tile `user0`（押下インジケータ）の consumer は 0 → **port の表示は `clicked` を見ていない**（未使用）。配線判断の材料。

**`wrapwidth` の id は `0xFD4` で確定（「仮置き」は誤り）**
- 台帳 v733（`tmp/re/00_numbering_ledger.md`）: trait 名登録器 `0x58A0A0`（登録表 `0x58A1C0..0x58B03A`）で **`0xFD4`=wrapwidth / `0xFD5`=wraplimit / `0xFD6`=wraplines**。`tmp/re/v721_text_draw_canon.md:44` も `0xFD4`(wrapwidth) と明記。
- → `0xFD4` は**確定**（exe 即値ではなく名前登録表由来の `[確定(命令)]`）。本便 Task 2 の「仮置き」表記を取り下げる。
