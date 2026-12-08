# v745 — Part B 棚卸し（wrap/justify の port 実装スコープ）

- 種別: **棚卸しのみ（読むだけ。`app/` は未編集・非ビルド、L1）**。書換は v744 と canon 転記の閉止後（本便で閉止済み）。
- 目的: canon B 節（wrap 分割規則）と port 現行の差分を列挙し、一括書換の対象と除外リストを作る。
- 根拠: `app/src/main/cpp/ui/` の読取りのみ。

---

## 事実

### 1. port 現行（wrap/justify）

- `text_wrap.h` / `text_wrap.cpp`: 共有 wrap ヘルパ `wrapText` / `appendWrappedParagraph` / `trimSpaces` / `utf8Offsets`。
  - 分割規則: **空白のみ**を候補（`lastSpace`、`0x54`-`0x60`）に、**排他閾値**（`width > maxWidth`、`text_wrap.cpp:57`）。`\n` で段落分割（`:98`）。
  - 候補なし → **文字分割**（`cut = i`、`-` 挿入なし、`:72`）。
  - 空白は consume（`++cut`、`:79`）＝**空白消去**（改行置換に相当）。
  - **`~`（ソフトハイフン）の扱いなし**。タブは `trimSpaces` が除去（`:12`）、タブストップなし。
  - **行数上限（wraplines）なし**。trim/破棄なし。
- `menu_text_component.{h,cpp}`: `wrap_width_` を保持するが、`render()`（`:15-33`）は **1 行描画のみ**で wrap 未実装（`menu_text_component.h:47` のコメント「Multi-line wrapping is not implemented yet」）。justify は `center`/`right` の x 補正のみ（`:27-31`）。
- 配線: `menu_ui_builder.cpp:128` が `wrapwidth` のみ取得、`menu_ui_instantiator.cpp:50-51` が `setJustify`/`setWrapWidth`。**`wraplines`/`ishtml` は未取得**。

### 2. canon B 節の要件（`tmp/re/v721_text_draw_canon.md` B-1〜B-4 + C 節）

- 候補 = **空白 `0x20` と `~ 0x7E`**（位置後勝ち）、排他閾値 `幅 > wrapwidth(0xFD4)`。
- 空白 → **改行文字で置換**。`~` → **`"-\n"` 挿入**（`~` は非表示）。候補なし → **現在位置に `-`＋改行**（はみ出し許容しない）。
- 明示改行は幅判定より先（port は `\n` 先行で一致）。
- **`0xFD6`(wraplines) で分割器がハード停止**し、**最後の改行まで逆走査して NUL（trim）**、残テキスト破棄、省略記号なし。
- **タブ `0x09` = 75px タブストップ**（候補外）。
- **`0xFD5`(wraplimit) は入力を保持するだけ（不活性）**。
- 正規化: `wrapwidth < 1` → viewport aspect（`w/h×960`、両経路）。`ishtml>0` または font フラグ → 計測スキップ、`0xFCA=height`/`0xFCB=width` を宣言値採用。
- `0x58CEB0` 相当は差分時のみ modified（port の wrap には無関係）。

### 3. 差分（書換候補）

| # | 対象 | 現行 | canon 要件 |
|---|---|---|---|
| D1 | `text_wrap.cpp:60-63` | 空白のみ候補 | 空白＋`~`（後勝ち） |
| D2 | `text_wrap.cpp:72-79` | 候補なし=文字分割（`-` なし）／空白 consume | 候補なし=`-`＋改行挿入／空白=改行置換／`~`=`"-\n"` |
| D3 | `text_wrap.cpp:57` | 排他（一致） | 排他（一致）— 変更不要 |
| D4 | `text_wrap.cpp` 全体 | 行数上限なし | `+0x14`(wraplines) で停止＋trim（逆走査 NUL）＋破棄 |
| D5 | `text_wrap.cpp:12` | タブ除去 | タブ=75px ストップ（候補外） |
| D6 | `menu_text_component.cpp:15-33` | 1 行描画 | wrap 経由の複数行描画（justify＋行送り） |
| D7 | `menu_ui_builder.cpp:112-128` / `menu_ui_instantiator.cpp:50-51` | `wrapwidth` のみ | `wraplines`(0xFD6)/`ishtml`(0xFD8) も取得・伝達 |
| D8 | （幅正規化） | 呼び出し側任せ | `wrapwidth<1` → aspect、`ishtml`/fontflag → 宣言サイズ |

### 4. 除外リスト（触らない）

- `#234` ⑤ の対象: **chargen / options / message_box / dialogue**（同チケットが専有）。
- 走行中/直近レーンの専有ファイル: `tmp/re/v738_depth_apply.md` 等（`tmp/re/` は本棚卸しも読むのみ）。
- `rust/` `tools/`（本タスク対象外）。
- `text_wrap` の**既存呼び出し元の意味を変える変更**は禁止（`message_menu`/`hud_subtitle_menu` が依存。D1/D2/D4 は挙動変更なので、既存テスト `menu_xml_tests.cpp`（justify/wrap width）への影響を L2 時に確認）。

---

## 判定

- **Part B の書換対象 = `text_wrap.cpp`（D1/D2/D4/D5）＋ `menu_text_component.cpp`（D6）＋ builder/instantiator 配線（D7）＋ 幅正規化（D8）**。
- **D3（排他閾値）は現行一致**で変更不要。
- **すべて L2 待ち**（本便は読取りのみ）。

---

## 陰性対照

- port が「すでに canon 準拠」ではないこと: `menu_text_component.cpp:15-33` が wrap を呼ばない（1 行描画）＋ `menu_text_component.h:47` の「not implemented yet」。→ D6 は未実装の裏付け。
- D1/D2 の差: `text_wrap.cpp` に `~`（0x7E）判定が 0 件（`:42`〜`:85` 全読）。

---

## 未確認

- `menu_xml_tests.cpp`（justify/wrap width の既存テスト）が D1/D2/D4 変更で落ちるか（L2 時に実行）。
- port の幅正規化（`wrapwidth<1`）が既存呼び出し元で起きうるか。
- `text_wrap` の呼び出し元全件（`message_menu`/`hud_subtitle_menu` の想定が完全か）。

---

## 来歴

- canon: `tmp/re/v721_text_draw_canon.md` B 節（v736/v737/v740/v741/v742/v743）＋ C 節（v738/v744）。
- port: `app/src/main/cpp/ui/text_wrap.{h,cpp}` / `menu_text_component.{h,cpp}` / `menu_ui_builder.cpp` / `menu_ui_instantiator.cpp` の読取り。
- **本便は棚卸しのみ。書換は L2 明示後（端末キューは t#235→#234⑤→J 適用の後）。**
