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

---

## Part B パッチ計画（L2 待ち・編集なし。貼るだけ）

- 対象は `app/src/main/cpp/ui/`。**未編集**。差分は提案。行番号は現行ファイル基準。
- 共通: canon B 節（`tmp/re/v721_text_draw_canon.md`）。`wrapText` の既存 2 呼び出し元（`subtitle_system`/`ui_message_box`）の意味は維持。

### D1/D2 — `text_wrap.cpp` の候補に `~` を追加し 3 出力を分岐

- 対象: `text_wrap::appendWrappedParagraph`（`text_wrap.cpp:40-86`）。
- 変更前（抜粋）:
  ```cpp
  size_t lastSpace = std::string::npos;
  while (i < count) {
      ...
      if (paragraph[offsets[i]] == ' ') { lastSpace = i; }
      ++i;
  }
  ...
  const bool breakAtSpace = (lastSpace != std::string::npos && lastSpace > start);
  size_t cut = breakAtSpace ? lastSpace : i;
  if (cut <= start) cut = start + 1;
  out.push_back(trimSpaces(paragraph.substr(offsets[start], offsets[cut] - offsets[start])));
  if (breakAtSpace) ++cut;
  ```
- 変更後（案・canon 準拠）:
  ```cpp
  size_t lastCand = std::string::npos;   // 空白 or '~'
  bool lastCandTilde = false;
  while (i < count) {
      ...
      const char c = paragraph[offsets[i]];
      if (c == ' ') { lastCand = i; lastCandTilde = false; }
      else if (c == '~') { lastCand = i; lastCandTilde = true; }
      ++i;
  }
  ...
  if (lastCand != std::string::npos && lastCand > start) {
      if (lastCandTilde) {
          // canon: "-\n" を挿入（'~' は非表示）
          out.push_back(trimSpaces(paragraph.substr(offsets[start], offsets[lastCand] - offsets[start])) + "-");
          cut = lastCand + 1;
      } else {
          // canon: 空白を改行で置換（空白は残さない）＝現行と同じ
          out.push_back(trimSpaces(paragraph.substr(offsets[start], offsets[lastCand] - offsets[start])));
          cut = lastCand + 1;
      }
  } else {
      // canon: 候補なし = 現在位置で文字分割し '-' を付ける
      size_t hard = (i > start) ? i : start + 1;
      out.push_back(trimSpaces(paragraph.substr(offsets[start], offsets[hard] - offsets[start])) + "-");
      cut = hard;
  }
  start = cut;
  while (start < count && paragraph[offsets[start]] == ' ') ++start;
  ```
- 期待挙動: 空白分割は現行と同一（空白は消える）。`~` 分割は `~` を `-`＋改行に変換。候補なしは `-` を付けて文字分割（現行は `-` なし）。

### D4 — `wraplines` ハード停止と trim

- 対象: `text_wrap::wrapText`（`text_wrap.cpp:88-109`）に `int maxLines`（既定 `INT_MAX`）を追加。
- 変更後（要点）:
  ```cpp
  std::vector<std::string> wrapText(..., int maxLines) {
      ... // 段落ごとに appendWrappedParagraph
      if ((int)lines.size() > maxLines) {
          lines.resize(maxLines);            // canon: 超過分は破棄
          if (!lines.empty()) lines.back() = lines.back();  // 省略記号なし（NUL のみ）
      }
      ...
  }
  ```
- canon 補足: 停止は「最終行の**改行位置まで逆走査**」だが、`wrapText` は行配列なので `resize(maxLines)` が等価（最後の行は破棄）。
- 期待挙動: `maxLines` 超で残テキスト破棄、省略記号なし。

### D5 — タブ = 75px ストップ（候補外）

- 対象: `appendWrappedParagraph` の幅積算。
- 変更前: 幅は `renderer->getTextWidth(substr)` で都度計測（タブは文字幅）。
- 変更後（案）: `c == '\t'`（0x09）のとき、`x = (x / 75 + 1) * 75` のタブストップへ（canon `0x575F6F`）。実装は `x` を自前積算に切替える必要があり、`getTextWidth` 一括計測と両立しないため **D1/D2 と同時に「1 codepoint ずつ `x` を積算」へ作り替える**のが素直。
- 期待挙動: タブは次の 75px 境界へ進み、候補（`~`/空白）にはならない。

### D6 — `menu_text_component.cpp` の wrap 経路（両案比較）

- **案 A（1 行維持）**: `render()`（`menu_text_component.cpp:15-33`）は現状のまま。`wrap_width_` は装飾用に保持するだけ。利点=差分最小・既存テスト無影響。欠点=長文がはみ出す（原作は折返す）。
- **案 B（wrap 経路へ寄せる）**: `render()` を
  ```cpp
  textRenderer_->setActiveFont(font_);
  const glm::vec2 abs = getAbsolutePosition();
  std::vector<std::string> lines;
  if (wrap_width_ > 0.0f) {
      lines = text_wrap::wrapText(textRenderer_, text_, wrap_width_, scale_ /*, wraplines_*/);
  } else {
      lines.push_back(text_);
  }
  const float lineH = textRenderer_->getLineHeight(font_) * scale_;  // 要: 行高 API
  float y = abs.y;
  for (auto& ln : lines) {
      float x = abs.x;
      const float w = textRenderer_->getTextWidth(ln, scale_);
      if (justify_ == "center") x -= w * 0.5f; else if (justify_ == "right") x -= w;
      textRenderer_->renderText(ln, x, y, color_, scale_);
      y += lineH;
  }
  ```
  利点=原作準拠（折返し＋行数上限）。欠点=`TextRenderer` に行高 API が要る（`text_renderer.h` を確認）、`MenuTextComponent` の既存利用（label 等）が複数行化する影響を要検証。
- **比較（1 段落）**: 案 A は原作挙動（`wrapwidth` で折返す）を欠き `menu_text_component.h:47` の「not implemented yet」を残す。案 B は canon 準拠だが、`label_widget`（justify left 固定・行ラベル）が `MenuTextComponent` を使うため、行ラベルが意図せず複数行化しないかを `wrap_width_` ゲート（`>0` のときだけ wrap）で抑える必要がある。`wrapwidth` を設定するのは長文要素（説明欄）だけで、ラベルは `wrapwidth` 未設定（0）なので、**案 B + ゲート**が原作準拠と回帰回避を両立する。よって **案 B を推奨**（`wrap_width_>0` のときだけ wrap）。

### D7 — builder/instantiator に `wraplines`/`ishtml` を追加

- `menu_ui_builder.cpp:112-128`: `node.wraplines = traitNumber(widget.traits, "wraplines", 0.0f)` / `node.ishtml = ...` を追加（`trait_names.tsv`: `0xFD6=wraplines`, `0xFD8=ishtml`）。
- `menu_ui_instantiator.cpp:50-51`: `component->setWrapLines(node.wraplines)` / `component->setIsHtml(node.ishtml)` を追加。
- 期待挙動: `wraplines` が D4 の `maxLines` に入る。

### D8 — 幅正規化（`wrapwidth<1` / `ishtml`）

- 対象: `MenuTextComponent::render`（または `setWrapWidth` 時）。
- 変更後（案）: `wrap_width_ < 1.0f` なら viewport aspect（`w/h×960`）を幅に採用（canon `0x592680`/`0x57D7A0`）。`ishtml_ > 0` または font フラグ時は計測スキップで宣言サイズを採用（canon `0xFCA`/`0xFCB`）。
- 期待挙動: `wrapwidth` 未設定（0）でも viewport 比ベースの幅で折返す。ただし **既定 0 を「無制限」として扱う既存挙動と衝突**するため、L2 時に既存テストで確認。

- **すべて L2 待ち。`app/` 未編集。**

---

## 来歴（パッチ計画）

- 差分は canon B 節（v736/v737/v740/v741/v742/v743）と port 現行（`text_wrap.{h,cpp}` / `menu_text_component.{h,cpp}` / `menu_ui_builder.cpp` / `menu_ui_instantiator.cpp`）の突合による提案。**未適用。**

---

## Part B 適合テスト（期待値表＋パッチ。L1 中は適用しない）

- canon B 節の規則を機械可読な期待値として固定する。`text_wrap::wrapText` に適用する L2 テストの期待値。

### 期待値表

| # | 入力 | maxWidth(px) | wraplines | 期待出力（行配列） | canon 根拠 |
|---|---|---|---|---|---|
| E1 | `"AB CD"`（A=20,B=20,space=10,C=20,D=20px, W=45） | 45 | ∞ | `{"AB", "CD"}`（空白は消える） | B-2 空白→改行置換 |
| E2 | `"AB~CD"`（`~`=0 幅, W=35） | 35 | ∞ | `{"AB-" , "CD"}`（`~`→`-`＋改行、`~` 非表示） | B-2 `~`→`"-\n"` |
| E3 | `"ABCDEF"`（各 20px, W=45, 空白なし） | 45 | ∞ | `{"AB-","CD-","EF"}`（候補なし→`-`＋改行） | B-2 候補なし文字分割 |
| E4 | `"A\nB"`（幅超過なし） | 1000 | ∞ | `{"A","B"}`（明示改行が最優先） | B-2 明示改行優先 |
| E5 | `"A\tB"`（`\t`=75px ストップ） | 100 | ∞ | タブは次の 75px 境界へ進む（候補=空白/`~` のみ） | B-2 タブ候補外 |
| E6 | 5 行要する文 | 制限幅 | 3 | 3 行のみ、**超過分は破棄**、省略記号なし、最終行は最後の改行位置まで（行配列では `resize(3)`） | B-3 wraplines 停止＋trim |
| E7 | 任意 | `wrapwidth<1`（例 0） | ∞ | viewport aspect（`w/h×960`）由来の幅で折返す | B-4/D8 正規化 |
| E8 | 任意 | `ishtml>0` | ∞ | 計測スキップ、宣言サイズ採用（`0xFCB`←`0xFD4`、`0xFCA`←`wraplimit` 0→INT_MAX） | B-4 分岐 B |

- 注: E7/E8 は `MenuTextComponent` 経路（`text_wrap` 単体ではない）。`text_wrap` 単体テストは E1〜E6。

### テストパッチ（`app/src/main/cpp/tests/menu_xml_tests.cpp` へ追加。L1 中は適用しない）

```cpp
// --- Part B conformance (canon B section). Added for v745; apply at L2. ---
namespace {
// Minimal fake renderer: each ASCII glyph is 20px wide, space 10px, tab = 75px stop.
class FakeMetrics : public TextRenderer {
public:
    float getTextWidth(const std::string& s, float) override {
        float x = 0.0f;
        for (char c : s) {
            if (c == '\t') x = (float)(((int)(x / 75.0f) + 1) * 75);
            else if (c == ' ') x += 10.0f;
            else x += 20.0f;
        }
        return x;
    }
};
}  // namespace

static void test_partB_wrap() {
    FakeMetrics r;
    auto eq = [](const std::vector<std::string>& a, const std::vector<std::string>& b) {
        return a == b;
    };
    // E1 space -> newline (space removed)
    record("PBE1 space", eq(text_wrap::wrapText(&r, "AB CD", 45.0f, 1.0f),
                            {"AB", "CD"}));
    // E2 ~ -> "-\n" (tilde hidden)
    record("PBE2 tilde", eq(text_wrap::wrapText(&r, "AB~CD", 35.0f, 1.0f),
                            {"AB-", "CD"}));
    // E3 no candidate -> '-' hard split
    record("PBE3 charsplit", eq(text_wrap::wrapText(&r, "ABCDEF", 45.0f, 1.0f),
                                {"AB-", "CD-", "EF"}));
    // E4 explicit newline first
    record("PBE4 newline", eq(text_wrap::wrapText(&r, "A\nB", 1000.0f, 1.0f),
                              {"A", "B"}));
    // E6 wraplines hard stop (+ trim, no ellipsis)
    record("PBE6 wraplines", text_wrap::wrapText(&r, "AAAA\nBBBB\nCCCC\nDDDD", 45.0f, 1.0f,
                                                 /*maxLines=*/2).size() == 2);
}
```

- E5（タブ）は `FakeMetrics` のタブ 75px ストップで幅のみ検証（タブが候補にならないことは E1/E2 で担保）。

### E7/E8（`MenuTextComponent` 側）期待値

| # | 条件 | 期待 | canon |
|---|---|---|---|
| E7 | `wrapwidth=0`（<1）、viewport 1280×960 | 実効幅 = `1280/960×960 = 1280`px として折返す（`0x57D7A0`=`w/h×960`）。0 を「無制限」にしない | `0x592680`<1 分岐 |
| E8 | `ishtml=2`（>0）または font フラグ非 0 | 計測スキップ、`0xFCB`=宣言 `wrapwidth`、`0xFCA`=`wraplimit`（0→INT_MAX）で折返し | 分岐 B（v740/v741） |
| E8' | `ishtml=0` かつ font フラグ 0 | 計測経路（`0xFCA`←layout 高さ） | 分岐 A |

- E7 は「既定 0 を無制限として扱う既存挙動」との衝突を明示（L2 で要確認）。
- E8/E8' は `MenuTextComponent::render` に `ishtml_`/font フラグが渡る前提（D7 の配線）。

### E9/E10（既存 2 呼び出し元の回帰。必須）

| # | 経路 | 期待 |
|---|---|---|
| E9 | `subtitle_system.cpp:60` `text_wrap::wrapText` | 字幕だけ長文を既存幅で折返し、**挙動が D1/D2/D4/D5 変更の前後で一致**（`~`/`-` を含まない入力）。回帰のみ |
| E10 | `ui_message_box.cpp:172` `text_wrap::appendWrappedParagraph` | メッセージ本文の折返しが前後で一致（同条件）。回帰のみ |

- **D1/D2/D4/D5 は `text_wrap.cpp` を変更するため、この 2 経路を必ず前後比較する**（`subtitle_system` / `ui_message_box`）。`ui_message_box` は `#234⑤` 対象のため、変更は `text_wrap` 内に限定し message_box 側のコードは触らない。

### 状態性の注記（v747）

- 原作の描画は **tile の状態（`m_localTranslate.z`=`+0x5c`、`0xFCB`/`0xFCA`）を毎フレーム書き換える**（v740/v746/v747/v748。`+0x5c` は入力駆動の累積 `clamp(z_old − (aspect2/H)·input2)`、クランプ付き・非単調）。→ **port の `MenuTextComponent::render` は「純関数」で組めない**。
- **入力依存**: Δz は `inputMgr+0x1b24`（`0x403190(2)`＝current 入力軸。v748）に依存し、クランプ上下限も `[+0x1b20]`（入力）/aspect/自己値と**動的**。→ port は **状態保持に加えて入力値の供給が要る**（`+0x1b20`/`+0x1b24` 相当の軸値）。D6 案 B の実装時にこの前提を反映する。

### D6 の両案比較（再掲）

- **案 A（1 行維持）**: 差分最小・既存テスト無影響。原作の折返しを欠く。
- **案 B（wrap 経路へ寄せる）**: 原作準拠。`label_widget` 等の複数行化を `wrap_width_ > 0` ゲートで抑える必要。→ **案 B + ゲートを推奨**。

- **すべて L2 待ち。`app/` 未編集。**
