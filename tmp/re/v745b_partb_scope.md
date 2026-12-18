id: v745b
title: v745 — Part B 棚卸し（wrap/justify の port 実装スコープ）
claim: 明示改行は幅判定より先（port は \n 先行で一致）。
status: confirmed
kind: 確定
targets: 0xFCA, 0xFCB, 0x7fffffff, 0xFD6, 0x1b20, 0x57D7A0, 0xFD8, 0x1b24, 0xFD4, 0x592680, 0x576226, 0x576a30
evidence: 本文参照
part: b
created: 2026-12-09
split: none
claims:
  - {target: -, status: hypothesis, text: "- 分割規則: **空白のみ**を候補（`lastSpace`、`0x54`-`0x60`）に、**排他閾値**（`width > maxWidth`、`text_wrap.cpp:57`）。`\\n` で段落分割（`:98`）。"}
  - {target: -, status: hypothesis, text: "- 候補 = **空白 `0x20` と `~ 0x7E`**（位置後勝ち）、排他閾値 `幅 > wrapwidth(0xFD4)`。"}
  - {target: -, status: hypothesis, text: "- **`0xFD6`(wraplines) で分割器がハード停止**し、**最後の改行まで逆走査して NUL（trim）**、残テキスト破棄、省略記号なし。"}
  - {target: -, status: hypothesis, text: "- **タブ `0x09` = 75px タブストップ**（候補外）。"}
  - {target: -, status: hypothesis, text: "- **`0xFD5`(wraplimit) は入力を保持するだけ（不活性）**。"}
  - {target: -, status: hypothesis, text: "- 正規化: `wrapwidth < 1` → viewport aspect（`w/h×960`、両経路）。`ishtml>0` または font フラグ → 計測スキップ、`0xFCA=height`/`0xFCB=width` を宣言値採用。"}
  - {target: -, status: hypothesis, text: "- `0x58CEB0` 相当は差分時のみ modified（port の wrap には無関係）。"}
  - {target: -, status: hypothesis, text: "| D4 | `text_wrap.cpp` 全体 | 行数上限なし | `+0x14`(wraplines) で停止＋trim（逆走査 NUL）＋破棄 |"}
  - {target: -, status: hypothesis, text: "| D7 | `menu_ui_builder.cpp:112-128` / `menu_ui_instantiator.cpp:50-51` | `wrapwidth` のみ | `wraplines`(0xFD6)/`ishtml`(0xFD8) も取得・伝達 |"}
  - {target: -, status: hypothesis, text: "- D1/D2 の差: `text_wrap.cpp` に `~`（0x7E）判定が 0 件（`:42`〜`:85` 全読）。"}
  - {target: -, status: hypothesis, text: "- 変更後（案）: `c == '\\t'`（0x09）のとき、`x = (x / 75 + 1) * 75` のタブストップへ（canon `0x575F6F`）。実装は `x` を自前積算に切替える必要があり、`getTextWidth` 一括計測と両立しないため **D1/D2 と同時に「1 codepoint ずつ `x` を積算」へ作り替える**のが素直。"}
  - {target: -, status: hypothesis, text: "- `menu_ui_builder.cpp:112-128`: `node.wraplines = traitNumber(widget.traits, \"wraplines\", 0.0f)` / `node.ishtml = ...` を追加（`trait_names.tsv`: `0xFD6=wraplines`, `0xFD8=ishtml`）。"}
  - {target: -, status: hypothesis, text: "- 変更後（案）: `wrap_width_ < 1.0f` なら viewport aspect（`w/h×960`）を幅に採用（canon `0x592680`/`0x57D7A0`）。`ishtml_ > 0` または font フラグ時は計測スキップで宣言サイズを採用（canon `0xFCA`/`0xFCB`）。"}
  - {target: -, status: hypothesis, text: "| E8 | 任意 | `ishtml>0` | ∞ | 計測スキップ、宣言サイズ採用（`0xFCB`←`0xFD4`、`0xFCA`←`wraplimit` 0→INT_MAX） | B-4 分岐 B |"}
  - {target: -, status: hypothesis, text: "| E7 | `wrapwidth=0`（<1）、viewport 1280×960 | 実効幅 = `1280/960×960 = 1280`px として折返す（`0x57D7A0`=`w/h×960`）。0 を「無制限」にしない | `0x592680`<1 分岐 |"}
  - {target: -, status: hypothesis, text: "| E8 | `ishtml=2`（>0）または font フラグ非 0 | 計測スキップ、`0xFCB`=宣言 `wrapwidth`、`0xFCA`=`wraplimit`（0→INT_MAX）で折返し | 分岐 B（v740/v741） |"}
  - {target: -, status: hypothesis, text: "| E8' | `ishtml=0` かつ font フラグ 0 | 計測経路（`0xFCA`←layout 高さ） | 分岐 A |"}
  - {target: -, status: hypothesis, text: "| E11a | 角 TL（cropx=0）と TR（cropx=64） | **同一 UV にならない**（cropx=trait `0xFDA` が UV に効く）。`0..1` 全体だと両者同じ UV になり破綻 | v755 |"}
  - {target: -, status: hypothesis, text: "| E11b | top/bottom 辺 `width=800`(trait `0xFCB`)、`filewidth=1024`(trait `0xFE7`) | `uMax=(cropx+w)/filewidth=0.781`（`0..1` ではない） | v755 |"}
  - {target: -, status: hypothesis, text: "- **構造差**: 原作は prefab XML の 9 `<image>` を engine が汎用描画（engine に 9-slice ロジックなし。`FUN_0058E870` は 1 呼び出し=1 区画、v775）。port は engine 側で 9 区画の crop を**合成**する。D10 はこの構造差を前提にした近似（`filewidth` は各分割テクスチャ寸法）。`cropx`/`cropy`=`0xFDA`/`0xFD9`、`filewidth`/`fileheight`=`0xFE7`/`0xFE8`、`zoom`=`0xFD2`。"}
  - {target: -, status: hypothesis, text: "- 原作の描画は **tile の状態（`m_localTranslate.z`=`+0x5c`、`0xFCB`/`0xFCA`）を毎フレーム書き換える**（v740/v746/v747/v748。`+0x5c` は入力駆動の累積 `clamp(z_old − (aspect2/H)·input2)`、クランプ付き・非単調）。→ **port の `MenuTextComponent::render` は「純関数」で組めない**。"}
  - {target: -, status: hypothesis, text: "- **入力依存**: Δz は `inputMgr+0x1b24`（`0x403190(2)`＝current 入力軸。v748）に依存し、クランプ上下限も `[+0x1b20]`（入力）/aspect/自己値と**動的**。→ port は **状態保持に加えて入力値の供給が要る**（`+0x1b20`/`+0x1b24` 相当の軸値）。D6 案 B の実装時にこの前提を反映する。"}
  - {target: -, status: hypothesis, text: "- **障壁 3（`0x1b20/24` 相当が無い）**: D6 の状態性要件（v747）に必要な入力軸 `inputMgr+0x1b24`／クランプ上下限 `+0x1b20` に相当する値は port に存在しない。D6 は**フィールドとセッタだけ用意**し、入力供給は別チケット（`#RE`）に委譲する。"}
  - {target: -, status: hypothesis, text: "- **`~` の非表示**: 原典は `~` を一度も出力しない（v736 §9、`0x576226`）。→ **各出力行から `~` を除去**（`stripTildes`）。行末候補でない `~`（例 `\"A~BCD\"`）も消える。"}
  - {target: -, status: hypothesis, text: "int maxLines = 0x7fffffff);"}
  - {target: -, status: hypothesis, text: "int maxLines = 0x7fffffff);"}
  - {target: -, status: hypothesis, text: "int maxLines = 0x7fffffff);"}
  - {target: -, status: hypothesis, text: "float maxWidth, int maxLines = 0x7fffffff);"}
  - {target: -, status: hypothesis, text: "// canon 0x592680 / 0x57D7A0: a wrapwidth below 1 is replaced by the viewport"}
  - {target: -, status: hypothesis, text: "// does not fall on a break (canon B section, 0x576226)."}
  - {target: -, status: hypothesis, text: "// <tab> (0x09) advances to the next 75 px stop and is never a"}
  - {target: -, status: hypothesis, text: "- 期待挙動: E1〜E6（§E 検証参照）。`maxLines` 既定 `0x7fffffff` により既存呼び出し元は不変。"}
  - {target: -, status: hypothesis, text: "return viewportWidth / viewportHeight * 960.0f; // 0x57D7A0"}
  - {target: -, status: hypothesis, text: "return 1280.0f; // 0x57D7A0 fallback when the aspect is undefined"}
  - {target: -, status: hypothesis, text: "// missing <wrapwidth> to the viewport aspect (canon 0x592680 / 0x57D7A0)."}
  - {target: -, status: hypothesis, text: "- 期待挙動: `normalizeWrapWidth(0,1280,960) == 1280`（E7）、`normalizeWrapWidth(850,...) == 850`（E8 の宣言幅）。原典の非対称（height 側の 0→INT_MAX は分岐 B のみ）は **port に `0xFCA`/`0xFCB` の保持が無いため D6 では表現しない**（未確定に記載）。"}
  - {target: -, status: hypothesis, text: "- **状態性要件（v747・必須）**: `MenuTextComponent` は `+0x5c` 相当（入力駆動・クランプ付き・非単調・フレームまたぎ）の**状態**と、その入力値（`+0x1b24` 相当の軸値）／上下限（`+0x1b20` 相当）を**メンバとして保持**する。`render()` は保持状態を読むだけで、`+0x5c` を純関数として再計算しない。→ **純関数で組まない**。"}
  - {target: -, status: hypothesis, text: "- **D6 追記（v762, 2026-12-09）— x 状態の追加**: `0x57E7C0` は **x(`+0x54`) と z(`+0x5c`) の二軸**をマウスΔで更新しクランプする。→ D6 は z（`parallax_depth_`）に加え **x の状態も保持**する。追加メンバ `parallax_x_` / `parallax_x_low_` / `parallax_x_high_` / `parallax_input_x_`、追加 seam `setParallaxInput(...)` を x 引数へ拡張＋`updateParallax(aspectOverHeight, aspectOverWidth)` に 2 引数化（`x = clamp(x − (aspect/W)·axisX, lowX, highX)`）。**クランプ offset は x=−2.0 / z=+1.0 と異なる**（x 上限=`virtW/2−2.0`、z 上限=`virtH/2+1.0`。v762）。`render()` は `parallax_depth_` と `parallax_x_` を読むだけ。"}
  - {target: -, status: hypothesis, text: "- **更新順（v763→v768, 2026-12-09 訂正）**: 原作は 入力 x 更新（`0x57E7C0`）→ render（`0x592755`）の順だが、**両者は別オブジェクト**（parallax=`[[menu+0x1c]+0x24]`=NiNode C（vt `0xA7E38C`）の `+0x54`、render=`edi`=layout 子（vt `0xA3FC04`、`0x576670` 戻り・malloc 0xD0）の `+0x54`。`edi` は C の子）。かつ render の書込みは**条件付き**（`[esp+0x17]==0 && [[0x576a30()]+0x14]==0`、Path A）。→ **競合しない。D6 は `parallax_x_` を残す**（v763 の「同一欄・layout 勝ち」は**誤り**、v768 が訂正）。port も両状態を別に保持する。"}
  - {target: -, status: hypothesis, text: "// <wrapwidth> (0xFD4) wraps long body text onto several lines; <wraplines>"}
  - {target: -, status: hypothesis, text: "// (0xFD6) caps the line count and <ishtml> (0xFD8) skips measurement. A text"}
  - {target: -, status: hypothesis, text: "// tile also carries frame-to-frame state in the original engine (the +0x5c"}
  - {target: -, status: hypothesis, text: "// Input driving the +0x5c accumulation (inputMgr+0x1b24) and its clamp"}
  - {target: -, status: hypothesis, text: "// bounds (+0x1b20 / aspect / self value). Supplied by the caller each frame."}
  - {target: -, status: hypothesis, text: "// <wrapwidth> (0xFD4). Below 1 it is normalised to the viewport aspect in render()."}
  - {target: -, status: hypothesis, text: "// <wraplines> (0xFD6). 0 means \"no limit\" (canon clamps 0 -> INT_MAX)."}
  - {target: -, status: hypothesis, text: "// <ishtml> (0xFD8). > 0 skips measurement and uses the declared sizes."}
  - {target: -, status: hypothesis, text: "// +0x5c equivalent: input-driven, clamped, non-monotonic, carried across frames."}
  - {target: -, status: hypothesis, text: "const int limit = wrap_lines_ > 0 ? wrap_lines_ : 0x7fffffff;"}
  - {target: -, status: hypothesis, text: "- 設計判断: **`wrap_width_ > 0` ゲートを維持**（`label_widget` の複数行化回避）。canon は「absent(0) → aspect 幅で折返す（E7）」だが、既存挙動（0=無制限・未折返し）との衝突があるため、E7 は **D8 の純関数までを実装し、`render` の 0 分岐は人間裁定待ち**とする（未確定）。`is_html_` 分岐も同様に宣言幅採用までで、`0xFCA`/`0xFCB` 保持は実装しない。"}
  - {target: -, status: hypothesis, text: "float wrap_width = 0.0f; // <wrapwidth> (0xFD4), 0 = unwrapped"}
  - {target: -, status: hypothesis, text: "int wrap_lines = 0; // <wraplines> (0xFD6), 0 = no limit (canon INT_MAX)"}
  - {target: -, status: hypothesis, text: "bool is_html = false; // <ishtml> (0xFD8) > 0: skip measurement"}
  - {target: -, status: hypothesis, text: "- 期待挙動: `wraplines`（0xFD6）が D4 の `maxLines` に入る（E6）。`ishtml`（0xFD8）が D6 の `is_html_` に入る（E8）。"}
  - {target: -, status: hypothesis, text: "const int kNoLimit = 0x7fffffff;"}
  - {target: -, status: hypothesis, text: "- **D8 の非対称**: height 側（`0xFCA`←layout 高さ / 分岐 B で `f2i(0xFD5)`）の port は `0xFCA`/`0xFCB` を保持しないため未実装。E8 は「ishtml>0 で宣言幅採用」まで。"}
  - {target: -, status: hypothesis, text: "- **font 表フラグ（`0x576A30()+0x14`）**: v743/v742 で writer 0 件・実質常に 0。port に相当なし（E8 の fontflag 条件は実質 `ishtml>0` のみ）。"}
値表: claims.tsv#41194-41250, targets.tsv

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

### E11（D10 9-slice UV。メイン設計・lane R が実装）

| # | 条件 | 期待 | canon |
|---|---|---|---|
| E11a | 角 TL（cropx=0）と TR（cropx=64） | **同一 UV にならない**（cropx=trait `0xFDA` が UV に効く）。`0..1` 全体だと両者同じ UV になり破綻 | v755 |
| E11b | top/bottom 辺 `width=800`(trait `0xFCB`)、`filewidth=1024`(trait `0xFE7`) | `uMax=(cropx+w)/filewidth=0.781`（`0..1` ではない） | v755 |
| E11c | Center（`<zoom>-1</zoom>`, `depth=2`） | UV `0..1`（`filewidth:=width` 分岐）。depth-y=`-0.008×2=-0.016`（辺 8 枚は `0`） | v775/v788 |

- **構造差**: 原作は prefab XML の 9 `<image>` を engine が汎用描画（engine に 9-slice ロジックなし。`FUN_0058E870` は 1 呼び出し=1 区画、v775）。port は engine 側で 9 区画の crop を**合成**する。D10 はこの構造差を前提にした近似（`filewidth` は各分割テクスチャ寸法）。`cropx`/`cropy`=`0xFDA`/`0xFD9`、`filewidth`/`fileheight`=`0xFE7`/`0xFE8`、`zoom`=`0xFD2`。

- **反例（negative）**: `0..1`（全体）を仮定すると E11a の TL/TR が同一 UV、E11b で `1.0` になる → **FAIL**。crop 副矩形の正規化（`u0=cropx/filewidth`, `du=width/filewidth`）でのみ PASS。

- **D1/D2/D4/D5 は `text_wrap.cpp` を変更するため、この 2 経路を必ず前後比較する**（`subtitle_system` / `ui_message_box`）。`ui_message_box` は `#234⑤` 対象のため、変更は `text_wrap` 内に限定し message_box 側のコードは触らない。

### 状態性の注記（v747）

- 原作の描画は **tile の状態（`m_localTranslate.z`=`+0x5c`、`0xFCB`/`0xFCA`）を毎フレーム書き換える**（v740/v746/v747/v748。`+0x5c` は入力駆動の累積 `clamp(z_old − (aspect2/H)·input2)`、クランプ付き・非単調）。→ **port の `MenuTextComponent::render` は「純関数」で組めない**。
- **入力依存**: Δz は `inputMgr+0x1b24`（`0x403190(2)`＝current 入力軸。v748）に依存し、クランプ上下限も `[+0x1b20]`（入力）/aspect/自己値と**動的**。→ port は **状態保持に加えて入力値の供給が要る**（`+0x1b20`/`+0x1b24` 相当の軸値）。D6 案 B の実装時にこの前提を反映する。

### D6 の両案比較（再掲）

- **案 A（1 行維持）**: 差分最小・既存テスト無影響。原作の折返しを欠く。
- **案 B（wrap 経路へ寄せる）**: 原作準拠。`label_widget` 等の複数行化を `wrap_width_ > 0` ゲートで抑える必要。→ **案 B + ゲートを推奨**。

- **すべて L2 待ち。`app/` 未編集。**

---

## 追記（lane L）— パッチ適用可能化

- 目的: D1/D2/D4/D5/D6/D7/D8 を「コピペで当てられる完全断片」にし、E 対応・適用順・状態性・ロールバックを固定する。**本便も L1（`app/` 未編集）**。
- 手法: `app/src/main/cpp/ui/` の現行ファイル実読 ＋ 提案アルゴリズムを host で数値検証（`/tmp/opencode/wrapsim.py`、結果は §E 検証）。行番号は現行ファイル基準。

### 前提として判明した 3 つの実装障壁（v745 既報に無い）

- **障壁 1（測定継ぎ目が必要）**: `TextRenderer::getTextWidth` は **`virtual` でない**（`text_renderer.h:45`）。→ テストの `FakeMetrics : public TextRenderer` は `TextRenderer*` 経由で呼ばれず（静的束縛）、さらに host ビルドは `TextRenderer` の ctor をスタブしない（`tools/host_tests/stubs/host_text_renderer_stubs.cpp` は 5 シンボルのみ）ため **リンク不能**。→ D9（測定継ぎ目）を追加して解決する。
- **障壁 2（host ソース未収録）**: `ui/text_wrap.cpp` と `ui/menu_text_component.cpp` は host テストの `SOURCES`（`tools/host_tests/run_host_tests.sh:236-`）に **入っていない**。E1〜E6 には `ui/text_wrap.cpp` の追加が要る（D9 に併記）。
- **障壁 3（`0x1b20/24` 相当が無い）**: D6 の状態性要件（v747）に必要な入力軸 `inputMgr+0x1b24`／クランプ上下限 `+0x1b20` に相当する値は port に存在しない。D6 は**フィールドとセッタだけ用意**し、入力供給は別チケット（`#RE`）に委譲する。
- 既報 E 表の**メトリクス誤り 1 件**: **E2 の `W=35` は誤り**。`A=B=20` では `"AB"=40>35` となり `~` に届く前に分割される。`~` 分割を成立させるには `W=45`（`"AB"=40≤45 < "AB C"=60`）。→ E2 の `W` を 45 に訂正（本追記で固定）。

### 確定した port アルゴリズム（原典準拠の修正点）

- **v745 提案の欠陥**: 旧案の `appendWrappedParagraph` は「幅判定 → 候補記録」の順で、**閾値を越えた文字の候補を記録しない**。この順では E1 が `{"AB-","CD"}`（`-` 付き）になり E 表と不一致（`wrapsim` で確認）。
- **正しい順**: **char ごとに幅積算 → 候補記録 → 閾値判定**（原典 v736 §2-§4 と同じ。候補は閾値判定より前）。これで E1〜E3 が一致する。
- **`~` の非表示**: 原典は `~` を一度も出力しない（v736 §9、`0x576226`）。→ **各出力行から `~` を除去**（`stripTildes`）。行末候補でない `~`（例 `"A~BCD"`）も消える。
- **タブ**: 原典はタブ位置で 75px ストップへ進め、**候補にしない**（v736 §8）。→ 幅積算を per-codepoint に行い、`\t` は `width = (floor(width/75)+1)*75` にして候補更新をスキップ。
- **行数上限**: 原典は行数 > `wraplines`（厳密超過・signed）で停止し、最後の改行まで逆走査して NUL、残テキスト破棄（v737 B-3）。行配列モデルでは `lines.size() > maxLines` を超えた分を破棄。

---

### D9 — 測定継ぎ目（新規。E1〜E6 の前提。既存 D 番号は変更しない）

- 対象: `app/src/main/cpp/ui/text_wrap.h` / `text_wrap.cpp`。
- 意図: wrap 本体を「幅測定関数」で回せるようにし、`TextRenderer*` 経路は**薄いラッパ**として残す（既存 2 呼び出し元は無改変）。純関数化（測定関数注入）で host テスト可能にする。
- `text_wrap.h` 変更前（全文）:

```cpp
#pragma once

#include <cstddef>
#include <string>
#include <vector>

class TextRenderer;

namespace text_wrap {

std::vector<size_t> utf8Offsets(const std::string& text);

std::string trimSpaces(const std::string& text);

void appendWrappedParagraph(TextRenderer* renderer, const std::string& paragraph,
                            float maxWidth, float scale, std::vector<std::string>& out);

std::vector<std::string> wrapText(TextRenderer* renderer, const std::string& text,
                                  float maxWidth, float scale);

}  // namespace text_wrap
```

- `text_wrap.h` 変更後（全文）:

```cpp
#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

class TextRenderer;

namespace text_wrap {

std::vector<size_t> utf8Offsets(const std::string& text);

std::string trimSpaces(const std::string& text);

// Width of one string in pixels. Injection point so the wrap rules can be unit
// tested without a GL renderer (TextRenderer::getTextWidth is non-virtual).
using TextMeasurer = std::function<float(const std::string&)>;

void appendWrappedParagraph(TextRenderer* renderer, const std::string& paragraph,
                            float maxWidth, float scale, std::vector<std::string>& out,
                            int maxLines = 0x7fffffff);

std::vector<std::string> wrapText(TextRenderer* renderer, const std::string& text,
                                  float maxWidth, float scale,
                                  int maxLines = 0x7fffffff);

// Measurer-based core (same rules). maxLines <= 0 means "no limit".
void appendWrappedParagraph(const TextMeasurer& measure, const std::string& paragraph,
                            float maxWidth, std::vector<std::string>& out,
                            int maxLines = 0x7fffffff);

std::vector<std::string> wrapText(const TextMeasurer& measure, const std::string& text,
                                  float maxWidth, int maxLines = 0x7fffffff);

// canon 0x592680 / 0x57D7A0: a wrapwidth below 1 is replaced by the viewport
// aspect width (w/h*960), not by "unlimited".
float normalizeWrapWidth(float wrapWidth, float viewportWidth, float viewportHeight);

}  // namespace text_wrap
```

- host ビルドへの追加（`tools/host_tests/run_host_tests.sh` の `SOURCES=( ... )` に 1 行。**`app/` ではない**）:

```bash
  app/src/main/cpp/ui/text_wrap.cpp
```

---

### D1/D2/D5/D4 — `text_wrap.cpp` 本体（`appendWrappedParagraph` / `wrapText`）

- 対象: `app/src/main/cpp/ui/text_wrap.cpp`。D1（`~` 候補）／D2（3 出力分岐）／D5（タブ 75px）／D4（`maxLines`）を**同一関数に同時適用**する（分けて当てると整合しないため）。
- 変更前（`appendWrappedParagraph` 全文、`text_wrap.cpp:40-86`）:

```cpp
void appendWrappedParagraph(TextRenderer* renderer, const std::string& paragraph,
                            float maxWidth, float scale, std::vector<std::string>& out) {
    const std::vector<size_t> offsets = utf8Offsets(paragraph);
    const size_t count = offsets.size();
    if (count == 0) {
        out.push_back(std::string());
        return;
    }

    size_t start = 0;
    while (start < count) {
        size_t i = start;
        size_t lastSpace = std::string::npos;
        while (i < count) {
            const size_t end = (i + 1 < count) ? offsets[i + 1] : paragraph.size();
            const float width =
                renderer->getTextWidth(paragraph.substr(offsets[start], end - offsets[start]), scale);
            if (width > maxWidth && i > start) {
                break;
            }
            if (paragraph[offsets[i]] == ' ') {
                lastSpace = i;
            }
            ++i;
        }

        if (i >= count) {
            out.push_back(trimSpaces(paragraph.substr(offsets[start])));
            break;
        }

        const bool breakAtSpace = (lastSpace != std::string::npos && lastSpace > start);
        size_t cut = breakAtSpace ? lastSpace : i;
        if (cut <= start) {
            cut = start + 1;  // single codepoint wider than the wrap width
        }
        out.push_back(trimSpaces(paragraph.substr(offsets[start], offsets[cut] - offsets[start])));

        if (breakAtSpace) {
            ++cut;  // consume the space we broke on
        }
        start = cut;
        while (start < count && paragraph[offsets[start]] == ' ') {
            ++start;
        }
    }
}
```

- 変更後（`appendWrappedParagraph` 全文）:

```cpp
namespace {

// '~' is a soft hyphen: the original never writes it to the output, even when it
// does not fall on a break (canon B section, 0x576226).
std::string stripTildes(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (const char c : s) {
        if (c != '~') out.push_back(c);
    }
    return out;
}

}  // namespace

void appendWrappedParagraph(const TextMeasurer& measure, const std::string& paragraph,
                            float maxWidth, std::vector<std::string>& out, int maxLines) {
    const std::vector<size_t> offsets = utf8Offsets(paragraph);
    const size_t count = offsets.size();
    if (count == 0) {
        out.push_back(std::string());
        return;
    }

    size_t start = 0;
    while (start < count && static_cast<int>(out.size()) < maxLines) {
        size_t candidate = std::string::npos;  // last ' ' or '~'
        bool candidateTilde = false;
        float width = 0.0f;
        size_t i = start;
        for (; i < count; ++i) {
            const size_t end = (i + 1 < count) ? offsets[i + 1] : paragraph.size();
            const char c = paragraph[offsets[i]];
            if (c == '\t') {
                // <tab> (0x09) advances to the next 75 px stop and is never a
                // break candidate.
                width = (std::floor(width / 75.0f) + 1.0f) * 75.0f;
            } else {
                width += measure(paragraph.substr(offsets[i], end - offsets[i]));
                if (c == ' ') {
                    candidate = i;
                    candidateTilde = false;
                } else if (c == '~') {
                    candidate = i;
                    candidateTilde = true;
                }
            }
            if (width > maxWidth && i > start) {
                break;  // exclusive threshold, evaluated after the candidate
            }
        }

        if (i >= count) {
            // Whole remainder fits: emit it (still hiding any '~').
            out.push_back(stripTildes(trimSpaces(paragraph.substr(offsets[start]))));
            break;
        }

        if (candidate != std::string::npos && candidate > start) {
            // ' ' -> newline replacement (space dropped); '~' -> "-" + break with
            // the '~' itself hidden.
            out.push_back(
                stripTildes(trimSpaces(paragraph.substr(offsets[start],
                                                         offsets[candidate] - offsets[start]))) +
                (candidateTilde ? "-" : ""));
            start = candidate + 1;
        } else {
            // No candidate: split inside the word and mark it with '-'.
            out.push_back(stripTildes(trimSpaces(paragraph.substr(
                             offsets[start], offsets[i] - offsets[start]))) +
                          "-");
            start = i;
        }
        while (start < count &&
               (paragraph[offsets[start]] == ' ' || paragraph[offsets[start]] == '\t')) {
            ++start;  // leading space/tab of the next line is dropped
        }
    }
}
```

- 変更前（`wrapText` 全文、`text_wrap.cpp:88-109`）:

```cpp
std::vector<std::string> wrapText(TextRenderer* renderer, const std::string& text,
                                  float maxWidth, float scale) {
    std::vector<std::string> lines;
    if (renderer == nullptr) {
        lines.push_back(trimSpaces(text));
        return lines;
    }

    std::string paragraph;
    for (size_t i = 0; i <= text.size(); ++i) {
        if (i == text.size() || text[i] == '\n') {
            appendWrappedParagraph(renderer, paragraph, maxWidth, scale, lines);
            paragraph.clear();
        } else {
            paragraph.push_back(text[i]);
        }
    }
    if (lines.empty()) {
        lines.push_back(std::string());
    }
    return lines;
}
```

- 変更後（`wrapText` 全文 ＋ `TextRenderer*` ラッパ 2 本）:

```cpp
std::vector<std::string> wrapText(const TextMeasurer& measure, const std::string& text,
                                  float maxWidth, int maxLines) {
    std::vector<std::string> lines;
    std::string paragraph;
    for (size_t i = 0; i <= text.size(); ++i) {
        if (i == text.size() || text[i] == '\n') {
            appendWrappedParagraph(measure, paragraph, maxWidth, lines, maxLines);
            paragraph.clear();
            if (static_cast<int>(lines.size()) >= maxLines) {
                break;
            }
        } else {
            paragraph.push_back(text[i]);
        }
    }
    if (lines.empty()) {
        lines.push_back(std::string());
    }
    if (static_cast<int>(lines.size()) > maxLines) {
        lines.resize(maxLines);  // canon B-3: drop the remainder, no ellipsis
    }
    return lines;
}

void appendWrappedParagraph(TextRenderer* renderer, const std::string& paragraph,
                            float maxWidth, float scale, std::vector<std::string>& out,
                            int maxLines) {
    if (renderer == nullptr) {
        out.push_back(trimSpaces(paragraph));
        return;
    }
    appendWrappedParagraph(
        [renderer, scale](const std::string& s) { return renderer->getTextWidth(s, scale); },
        paragraph, maxWidth, out, maxLines);
}

std::vector<std::string> wrapText(TextRenderer* renderer, const std::string& text,
                                  float maxWidth, float scale, int maxLines) {
    if (renderer == nullptr) {
        std::vector<std::string> lines;
        lines.push_back(trimSpaces(text));
        return lines;
    }
    return wrapText(
        [renderer, scale](const std::string& s) { return renderer->getTextWidth(s, scale); },
        text, maxWidth, maxLines);
}
```

- ヘッダ追加インクルード: `text_wrap.cpp` の先頭に `#include <cmath>` を追加し、`#include <functional>` は `text_wrap.h` 側に置く。
- 期待挙動: E1〜E6（§E 検証参照）。`maxLines` 既定 `0x7fffffff` により既存呼び出し元は不変。

---

### D8 — 幅正規化（`normalizeWrapWidth`。純関数なので E7/E8 を host で検証可能）

- 対象: `text_wrap.cpp`（`normalizeWrapWidth` の追加）＋ `menu_text_component.cpp`（使用）＋ `text_renderer.h`（viewport 取得）。
- `text_wrap.cpp` 追記（`wrapText` の後）:

```cpp
float normalizeWrapWidth(float wrapWidth, float viewportWidth, float viewportHeight) {
    if (wrapWidth < 1.0f) {
        if (viewportWidth > 0.0f && viewportHeight > 0.0f) {
            return viewportWidth / viewportHeight * 960.0f;  // 0x57D7A0
        }
        return 1280.0f;  // 0x57D7A0 fallback when the aspect is undefined
    }
    return wrapWidth;
}
```

- `text_renderer.h` 追記（`setScreenSize` の宣言の直後、public。既存 private フィールド `screenWidth`/`screenHeight` を読むだけ）:

```cpp
    void setScreenSize(int width, int height);
    // Viewport size, so callers (e.g. the menu text component) can normalise a
    // missing <wrapwidth> to the viewport aspect (canon 0x592680 / 0x57D7A0).
    int getScreenWidth() const { return screenWidth; }
    int getScreenHeight() const { return screenHeight; }
```

- 期待挙動: `normalizeWrapWidth(0,1280,960) == 1280`（E7）、`normalizeWrapWidth(850,...) == 850`（E8 の宣言幅）。原典の非対称（height 側の 0→INT_MAX は分岐 B のみ）は **port に `0xFCA`/`0xFCB` の保持が無いため D6 では表現しない**（未確定に記載）。

---

### D6 — `menu_text_component.{h,cpp}` の wrap 経路 ＋ 状態性

- 対象: `app/src/main/cpp/ui/menu_text_component.h` / `.cpp`。
- **状態性要件（v747・必須）**: `MenuTextComponent` は `+0x5c` 相当（入力駆動・クランプ付き・非単調・フレームまたぎ）の**状態**と、その入力値（`+0x1b24` 相当の軸値）／上下限（`+0x1b20` 相当）を**メンバとして保持**する。`render()` は保持状態を読むだけで、`+0x5c` を純関数として再計算しない。→ **純関数で組まない**。
- **D6 追記（v762, 2026-12-09）— x 状態の追加**: `0x57E7C0` は **x(`+0x54`) と z(`+0x5c`) の二軸**をマウスΔで更新しクランプする。→ D6 は z（`parallax_depth_`）に加え **x の状態も保持**する。追加メンバ `parallax_x_` / `parallax_x_low_` / `parallax_x_high_` / `parallax_input_x_`、追加 seam `setParallaxInput(...)` を x 引数へ拡張＋`updateParallax(aspectOverHeight, aspectOverWidth)` に 2 引数化（`x = clamp(x − (aspect/W)·axisX, lowX, highX)`）。**クランプ offset は x=−2.0 / z=+1.0 と異なる**（x 上限=`virtW/2−2.0`、z 上限=`virtH/2+1.0`。v762）。`render()` は `parallax_depth_` と `parallax_x_` を読むだけ。
- **更新順（v763→v768, 2026-12-09 訂正）**: 原作は 入力 x 更新（`0x57E7C0`）→ render（`0x592755`）の順だが、**両者は別オブジェクト**（parallax=`[[menu+0x1c]+0x24]`=NiNode C（vt `0xA7E38C`）の `+0x54`、render=`edi`=layout 子（vt `0xA3FC04`、`0x576670` 戻り・malloc 0xD0）の `+0x54`。`edi` は C の子）。かつ render の書込みは**条件付き**（`[esp+0x17]==0 && [[0x576a30()]+0x14]==0`、Path A）。→ **競合しない。D6 は `parallax_x_` を残す**（v763 の「同一欄・layout 勝ち」は**誤り**、v768 が訂正）。port も両状態を別に保持する。
- `menu_text_component.h` 変更前（全文）:

```cpp
#pragma once

// A UIComponent that draws one string through the shared TextRenderer.
//
// UIComponent itself has no text support and UIButton carries button state
// (hover / pressed colours, hover scaling) that a plain menu label must not
// have, so the menu layer gets this small component instead.
//
// <justify> selects the anchor point of the authored x value (see
// menu_ui_builder.h): the shipped menus left justify on
// (parent().width - me().width) / 2 but centre justify on parent().width / 2, so
// render() shifts the drawn string left of the anchor for centre/right.

#include "text_renderer.h"
#include "ui_component.h"

#include <string>

namespace oblivion::ui {

class MenuTextComponent : public UIComponent {
public:
    MenuTextComponent(const std::string& name, TextRenderer* renderer);

    void setText(const std::string& text) { text_ = text; }
    void setFont(FontType font) { font_ = font; }
    void setTextColor(const glm::vec4& color) { color_ = color; }
    void setJustify(const std::string& justify) { justify_ = justify; }
    void setWrapWidth(float width) { wrap_width_ = width; }
    void setTextScale(float scale) { scale_ = scale; }

    const std::string& getText() const { return text_; }
    FontType getFont() const { return font_; }
    float getWrapWidth() const { return wrap_width_; }

    // Rendered width of the string at the current scale; used to place the anchor.
    float measureWidth();

    void render() override;

private:
    TextRenderer* textRenderer_;
    std::string text_;
    FontType font_ = FontType::Roboto;
    glm::vec4 color_ = glm::vec4(1.0f);
    std::string justify_ = "left";
    // <wrapwidth>. Multi-line wrapping is not implemented yet: the shipped menus
    // only need it for long body text, which no M4 target draws.
    float wrap_width_ = 0.0f;
    float scale_ = 1.0f;
};

}  // namespace oblivion::ui
```

- `menu_text_component.h` 変更後（全文）:

```cpp
#pragma once

// A UIComponent that draws one string through the shared TextRenderer.
//
// UIComponent itself has no text support and UIButton carries button state
// (hover / pressed colours, hover scaling) that a plain menu label must not
// have, so the menu layer gets this small component instead.
//
// <justify> selects the anchor point of the authored x value (see
// menu_ui_builder.h): the shipped menus left justify on
// (parent().width - me().width) / 2 but centre justify on parent().width / 2, so
// render() shifts the drawn string left of the anchor for centre/right.
//
// <wrapwidth> (0xFD4) wraps long body text onto several lines; <wraplines>
// (0xFD6) caps the line count and <ishtml> (0xFD8) skips measurement. A text
// tile also carries frame-to-frame state in the original engine (the +0x5c
// translate is rewritten every frame from the input axis), so the parallax
// depth below is kept as component state rather than recomputed purely.

#include "text_renderer.h"
#include "ui_component.h"

#include <string>

namespace oblivion::ui {

class MenuTextComponent : public UIComponent {
public:
    MenuTextComponent(const std::string& name, TextRenderer* renderer);

    void setText(const std::string& text) { text_ = text; }
    void setFont(FontType font) { font_ = font; }
    void setTextColor(const glm::vec4& color) { color_ = color; }
    void setJustify(const std::string& justify) { justify_ = justify; }
    void setWrapWidth(float width) { wrap_width_ = width; }
    void setWrapLines(int lines) { wrap_lines_ = lines; }
    void setIsHtml(bool isHtml) { is_html_ = isHtml; }
    void setTextScale(float scale) { scale_ = scale; }

    // Input driving the +0x5c accumulation (inputMgr+0x1b24) and its clamp
    // bounds (+0x1b20 / aspect / self value). Supplied by the caller each frame.
    void setParallaxInput(float axis, float low, float high) {
        parallax_input_ = axis;
        parallax_low_ = low;
        parallax_high_ = high;
    }
    // z = clamp(z - (aspect/H) * axis, low, high). Called once per frame, mutating
    // the component's state (canon v747: non-monotonic, bounded, kept across frames).
    void updateParallax(float aspectOverHeight);

    const std::string& getText() const { return text_; }
    FontType getFont() const { return font_; }
    float getWrapWidth() const { return wrap_width_; }
    int getWrapLines() const { return wrap_lines_; }
    bool isHtml() const { return is_html_; }
    float getParallaxDepth() const { return parallax_depth_; }

    // Rendered width of the string at the current scale; used to place the anchor.
    float measureWidth();

    void render() override;

private:
    TextRenderer* textRenderer_;
    std::string text_;
    FontType font_ = FontType::Roboto;
    glm::vec4 color_ = glm::vec4(1.0f);
    std::string justify_ = "left";
    // <wrapwidth> (0xFD4). Below 1 it is normalised to the viewport aspect in render().
    float wrap_width_ = 0.0f;
    // <wraplines> (0xFD6). 0 means "no limit" (canon clamps 0 -> INT_MAX).
    int wrap_lines_ = 0;
    // <ishtml> (0xFD8). > 0 skips measurement and uses the declared sizes.
    bool is_html_ = false;
    float scale_ = 1.0f;

    // +0x5c equivalent: input-driven, clamped, non-monotonic, carried across frames.
    float parallax_depth_ = 0.0f;
    float parallax_input_ = 0.0f;
    float parallax_low_ = 0.0f;
    float parallax_high_ = 0.0f;
};

}  // namespace oblivion::ui
```

- `menu_text_component.cpp` 変更前（`render` 全文、`menu_text_component.cpp:15-33`）:

```cpp
void MenuTextComponent::render() {
    if (!isInitialized() || !isVisible()) return;

    // Draws the (transparent) background and any children.
    UIComponent::render();

    if (!textRenderer_ || text_.empty()) return;

    textRenderer_->setActiveFont(font_);

    const glm::vec2 abs = getAbsolutePosition();
    float x = abs.x;
    if (justify_ == "center") {
        x -= measureWidth() * 0.5f;
    } else if (justify_ == "right") {
        x -= measureWidth();
    }
    textRenderer_->renderText(text_, x, abs.y, color_, scale_);
}
```

- `menu_text_component.cpp` 変更後（インクルード追加 ＋ `render` 全文 ＋ `updateParallax`。`measureWidth` は不変なので省略しない）:

```cpp
// Text UIComponent for the menu XML layer. See menu_text_component.h.

#include "menu_text_component.h"

#include "text_wrap.h"

#include <vector>

namespace oblivion::ui {

MenuTextComponent::MenuTextComponent(const std::string& name, TextRenderer* renderer)
    : UIComponent(name), textRenderer_(renderer) {}

float MenuTextComponent::measureWidth() {
    if (!textRenderer_ || text_.empty()) return 0.0f;
    return textRenderer_->getTextWidth(text_, scale_);
}

void MenuTextComponent::updateParallax(float aspectOverHeight) {
    // canon v747: z_new = clamp(z_old - (aspect2/H) * input). The axis sign makes
    // this non-monotonic; the clamp keeps it bounded. State is kept across frames.
    parallax_depth_ -= aspectOverHeight * parallax_input_;
    if (parallax_depth_ < parallax_low_) parallax_depth_ = parallax_low_;
    if (parallax_depth_ > parallax_high_) parallax_depth_ = parallax_high_;
}

void MenuTextComponent::render() {
    if (!isInitialized() || !isVisible()) return;

    // Draws the (transparent) background and any children.
    UIComponent::render();

    if (!textRenderer_ || text_.empty()) return;

    textRenderer_->setActiveFont(font_);

    const glm::vec2 abs = getAbsolutePosition();
    const float viewportW = static_cast<float>(textRenderer_->getScreenWidth());
    const float viewportH = static_cast<float>(textRenderer_->getScreenHeight());
    const float wrapWidth = text_wrap::normalizeWrapWidth(wrap_width_, viewportW, viewportH);

    // Only tiles that author <wrapwidth> wrap; a label with no <wrapwidth> stays a
    // single line (guards the label_widget regression).
    std::vector<std::string> lines;
    if (wrap_width_ > 0.0f && !is_html_) {
        const int limit = wrap_lines_ > 0 ? wrap_lines_ : 0x7fffffff;
        lines = text_wrap::wrapText(
            [this](const std::string& s) { return textRenderer_->getTextWidth(s, scale_); }, text_,
            wrapWidth, limit);
    } else {
        lines.push_back(text_);
    }

    const float lineHeight = textRenderer_->getTextHeight(scale_);
    float y = abs.y;
    for (const std::string& line : lines) {
        float x = abs.x;
        const float w = textRenderer_->getTextWidth(line, scale_);
        if (justify_ == "center") {
            x -= w * 0.5f;
        } else if (justify_ == "right") {
            x -= w;
        }
        textRenderer_->renderText(line, x, y, color_, scale_);
        y += lineHeight;
    }
}

}  // namespace oblivion::ui
```

- 設計判断: **`wrap_width_ > 0` ゲートを維持**（`label_widget` の複数行化回避）。canon は「absent(0) → aspect 幅で折返す（E7）」だが、既存挙動（0=無制限・未折返し）との衝突があるため、E7 は **D8 の純関数までを実装し、`render` の 0 分岐は人間裁定待ち**とする（未確定）。`is_html_` 分岐も同様に宣言幅採用までで、`0xFCA`/`0xFCB` 保持は実装しない。

---

### D7 — builder/instantiator 配線（`wraplines` / `ishtml`）

- 対象: `menu_ui_builder.h` / `menu_ui_builder.cpp` / `menu_ui_instantiator.cpp`。
- `menu_ui_builder.h` 変更前（Text ブロック、`menu_ui_builder.h:70-76`）:

```cpp
    // Text only.
    std::string text;
    std::string font;               // raw <font> value as authored
    int font_index = 2;             // <font> mapped onto TextRenderer::FontType
                                    // (defaults to Kingthings_Regular)
    std::string justify;            // "left" / "center" / "right"
    float wrap_width = 0.0f;        // <wrapwidth>, 0 = unwrapped
```

- `menu_ui_builder.h` 変更後（Text ブロック）:

```cpp
    // Text only.
    std::string text;
    std::string font;               // raw <font> value as authored
    int font_index = 2;             // <font> mapped onto TextRenderer::FontType
                                    // (defaults to Kingthings_Regular)
    std::string justify;            // "left" / "center" / "right"
    float wrap_width = 0.0f;        // <wrapwidth> (0xFD4), 0 = unwrapped
    int wrap_lines = 0;             // <wraplines> (0xFD6), 0 = no limit (canon INT_MAX)
    bool is_html = false;           // <ishtml> (0xFD8) > 0: skip measurement
```

- `menu_ui_builder.cpp` 変更前（Text ケース、`menu_ui_builder.cpp:126-129`）:

```cpp
        case MenuNodeKind::Text:
            node.text = widget.string;
            node.wrap_width = traitNumber(widget.traits, "wrapwidth", 0.0f);
            break;
```

- `menu_ui_builder.cpp` 変更後（Text ケース）:

```cpp
        case MenuNodeKind::Text:
            node.text = widget.string;
            node.wrap_width = traitNumber(widget.traits, "wrapwidth", 0.0f);
            node.wrap_lines = static_cast<int>(traitNumber(widget.traits, "wraplines", 0.0f));
            node.is_html = traitNumber(widget.traits, "ishtml", 0.0f) > 0.0f;
            break;
```

- `menu_ui_instantiator.cpp` 変更前（Text ケース末尾、`menu_ui_instantiator.cpp:50-52`）:

```cpp
            component->setJustify(node.justify);
            component->setWrapWidth(node.wrap_width);
            component->setTextScale(node.zoom_scale);
```

- `menu_ui_instantiator.cpp` 変更後（Text ケース末尾）:

```cpp
            component->setJustify(node.justify);
            component->setWrapWidth(node.wrap_width);
            component->setWrapLines(node.wrap_lines);
            component->setIsHtml(node.is_html);
            component->setTextScale(node.zoom_scale);
```

- 期待挙動: `wraplines`（0xFD6）が D4 の `maxLines` に入る（E6）。`ishtml`（0xFD8）が D6 の `is_html_` に入る（E8）。

---

### E 対応表（D → E）

| パッチ | 対象 | 対応 E | 種別 |
|---|---|---|---|
| D1 | `text_wrap.cpp` 候補に `~` | E2 | 本体 |
| D2 | `text_wrap.cpp` 3 出力分岐 | E1 / E2 / E3 | 本体 |
| D3 | `text_wrap.cpp` 排他閾値 | E1 / E3（成立条件） | 変更なし（回帰のみ） |
| D4 | `text_wrap.cpp` `maxLines` | E6 | 本体 |
| D5 | `text_wrap.cpp` タブ 75px | E5 | 本体 |
| D6 | `menu_text_component.*` wrap ＋ 状態 | E1〜E5（表示経由）/ E7 / E8 | 本体（E7/E8 は部分） |
| D7 | builder / instantiator 配線 | E6 / E8 | 配線 |
| D8 | `normalizeWrapWidth` ＋ viewport getter | E7 / E8 | 本体 |
| D9 | 測定継ぎ目（新規） | E1〜E6 を host 検証可能にする前提 | 前提 |
| （なし） | 既存 2 呼び出し元 | E9 / E10 | 回帰（限定） |

- **E9/E10 は「回帰のみ」ではない限定付き**: D2 の硬分割 `-` 挿入は、**空白なしで幅を超える語**に対して `subtitle_system`/`ui_message_box` の出力を変える（旧: `-` なし／新: `-` 付き）。`~` を含まない・語が収まる入力では前後一致（回帰）。この差は canon 準拠の**意図的変更**なので、E9/E10 は「`~` を含まず、かつ空白で折れる入力」での一致を確認する。

### E1〜E10 の期待値（E2 の `W` を訂正。`wrapsim.py` で検証済み）

| # | 入力 | maxWidth(px) | wraplines | 期待（行配列） | 検証 |
|---|---|---|---|---|---|
| E1 | `"AB CD"`（字20, 空白10） | 45 | ∞ | `{"AB","CD"}` | ○ |
| E2 | `"AB~CD"`（字20, `~` 0） | **45**（旧 35 は誤り） | ∞ | `{"AB-","CD"}` | ○ |
| E3 | `"ABCDEF"`（各20, 空白なし） | 45 | ∞ | `{"AB-","CD-","EF"}` | ○ |
| E4 | `"A\nB"` | 1000 | ∞ | `{"A","B"}` | ○ |
| E5 | `"A\tB"`（`\t`=75 ストップ） | 80 | ∞ | `{"A-","B"}`（タブは候補外） | ○ |
| E6 | `"AAAA\nBBBB\nCCCC\nDDDD"` | 45 | 2 | `size==2`（超過破棄・省略記号なし） | ○ |
| E7 | `normalizeWrapWidth(0,1280,960)` | — | — | `1280.0`（`w/h×960`） | ○ |
| E8 | `normalizeWrapWidth(850,1280,960)` | — | — | `850.0`（宣言幅維持） | ○ |
| E9 | `subtitle_system` 経路 | 既存 | 既存 | 空白折返し入力で前後一致 | L2 |
| E10 | `ui_message_box` 経路 | 既存 | 既存 | 空白折返し入力で前後一致 | L2 |

- E7 は 0 の意味（canon=aspect / 既存=無制限）を D6 の `render` 分岐で実装しないため、**純関数の値のみ**を固定する。

### 期待値検証（`/tmp/opencode/wrapsim.py`、抜粋）

```text
E1 'AB CD' W45 -> ['AB', 'CD'] | MATCH
E2 'AB~CD' W45 -> ['AB-', 'CD'] | MATCH
E3 'ABCDEF' W45 -> ['AB-', 'CD-', 'EF'] | MATCH
E4 'A\nB' W1000 -> ['A', 'B'] | MATCH
E5 'A\tB' W80 -> ['A-', 'B'] | MATCH
E6 4x4 maxLines2 -> ['AA-', 'AA'] | size 2 | MATCH
```

### 陰性対照（現行 port は E2/E3 を満たさない）

```text
current-port E2 'AB~CD' W45 -> ['AB~', 'CD']   # '~' が残る（canon 違反）
current-port E3 'ABCDEF' W45 -> ['AB', 'CD', 'EF']  # '-' が付かない（canon 違反）
current-port 4x4 (maxLines 無し) -> 8 行        # wraplines 停止が無い
```

- 現行実装で E2/E3/E6 が fail すること（上記）が、パッチが空でない（測定可能である）ことの裏付け。パッチ後は E1〜E6 が緑。
- 追加の陰性対照（mine）: `wrapText(measure,"AB",45)=={"AB"}`（収まる行は触らない）、`wrapText(measure,"A~B",1000)=={"AB"}`（非候補 `~` も非表示）。

### `menu_xml_tests.cpp` 追加テスト（完全断片。`app/` は L1 中未編集）

- 先頭のインクルードに 1 行追加（`#include "../ui/menu_ui_builder.h"` の並び）:

```cpp
#include "../ui/text_wrap.h"
```

- `runAllTests()` 末尾（`record("suite completed", ...)` の直前）に挿入する断片:

```cpp
    // --- 21. Part B wrap conformance (canon B section; v745 lane L) --------------
    // E1..E8. Metrics: ASCII glyph 20 px, space 10 px, '~' 0 px (soft hyphen,
    // hidden), tab advances to the next 75 px stop. The measurer overload of
    // text_wrap avoids the GL renderer, so the rules are pinned on the host.
    {
        auto measure = [](const std::string& s) {
            float x = 0.0f;
            for (char c : s) {
                if (c == '\t') {
                    x = (std::floor(x / 75.0f) + 1.0f) * 75.0f;
                } else if (c == ' ') {
                    x += 10.0f;
                } else if (c == '~') {
                    x += 0.0f;
                } else {
                    x += 20.0f;
                }
            }
            return x;
        };
        const int kNoLimit = 0x7fffffff;
        auto wrap = [&](const std::string& t, float w, int ml = kNoLimit) {
            return text_wrap::wrapText(measure, t, w, ml);
        };

        // E1: a space breaks the line and is dropped (space -> newline replacement).
        record("PBE1 space -> newline",
               wrap("AB CD", 45.0f) == std::vector<std::string>{"AB", "CD"});
        // E2: '~' becomes "-" + break; the '~' itself is hidden.
        record("PBE2 tilde -> hyphen break",
               wrap("AB~CD", 45.0f) == std::vector<std::string>{"AB-", "CD"});
        // E3: no break candidate -> hard split marked with '-'.
        record("PBE3 no candidate -> '-' split",
               wrap("ABCDEF", 45.0f) == std::vector<std::string>{"AB-", "CD-", "EF"});
        // E4: an explicit newline wins over the width rule.
        record("PBE4 explicit newline first",
               wrap("A\nB", 1000.0f) == std::vector<std::string>{"A", "B"});
        // E5: a tab advances to the next 75 px stop and is not a break candidate.
        record("PBE5 tab is a 75 px stop, not a candidate",
               wrap("A\tB", 80.0f) == std::vector<std::string>{"A-", "B"});
        // E6: wraplines stops the splitter; the rest is dropped, no ellipsis.
        record("PBE6 wraplines hard stop (no ellipsis)",
               wrap("AAAA\nBBBB\nCCCC\nDDDD", 45.0f, /*maxLines=*/2).size() == 2);
        // Negative controls: a line that fits is left alone and a candidate-free
        // '~' is still hidden.
        record("PBE ctrl fits", wrap("AB", 45.0f) == std::vector<std::string>{"AB"});
        record("PBE ctrl tilde hidden",
               wrap("A~B", 1000.0f) == std::vector<std::string>{"AB"});
        // E7/E8: the width normalisation is a pure helper.
        record("PBE7 wrapwidth<1 -> viewport aspect",
               near(text_wrap::normalizeWrapWidth(0.0f, 1280.0f, 960.0f), 1280.0f));
        record("PBE8 normalize keeps a declared width",
               near(text_wrap::normalizeWrapWidth(850.0f, 1280.0f, 960.0f), 850.0f));
    }
```

- 追加インクルード（実装側）: host ビルドに `ui/text_wrap.cpp`（D9 の `SOURCES` 追加）が入ることで未定義参照が解消される。`menu_text_component.cpp` は host では未収録のまま（E7/E8 を純関数で検証するため不要）。

### 適用順（依存を明示）

1. **D9 + D1/D2/D5/D4 + D8**（`text_wrap.h` / `text_wrap.cpp`）: 本体と測定継ぎ目・`normalizeWrapWidth` を同時に。単独で完結（他に依存なし）。
2. **D6**（`menu_text_component.h` / `.cpp`）: D9 の `TextMeasurer`／D4 の `maxLines`／D8 の `normalizeWrapWidth`／D8 の viewport getter を使う。**先に 1 が要る**。
3. **D8 の viewport getter**（`text_renderer.h`）: D6 の `render` が `getScreenWidth/Height` を呼ぶため、**2 より前**（1 と同時でも可）。
4. **D7**（`menu_ui_builder.h/.cpp` / `menu_ui_instantiator.cpp`）: D6 の `setWrapLines`/`setIsHtml`（2 で追加）を呼ぶ。**2 の後**。
5. **host ビルド ＋ D21 テスト**: `SOURCES` に `ui/text_wrap.cpp` 追加 → E1〜E8。
6. **E9/E10 回帰**: `subtitle_system` / `ui_message_box` を D1/D2/D4 の前後で比較（空白折返し入力）。

- **D7 の配線 → D6 の本体**という順序依存（D7 が D6 のセッタを呼ぶ）を明示する。逆順に当てると `menu_ui_instantiator.cpp` が未定義メソッド参照で落ちる。

### ロールバック手順（1 ブロック）

```bash
# 適用前に作業ツリーを退避（1 手で戻せるようにする）
git stash push -m "v745 PartB pre-patch" -u -- \
  app/src/main/cpp/ui/text_wrap.h app/src/main/cpp/ui/text_wrap.cpp \
  app/src/main/cpp/ui/menu_text_component.h app/src/main/cpp/ui/menu_text_component.cpp \
  app/src/main/cpp/ui/menu_ui_builder.h app/src/main/cpp/ui/menu_ui_builder.cpp \
  app/src/main/cpp/ui/menu_ui_instantiator.cpp app/src/main/cpp/ui/text_renderer.h \
  app/src/main/cpp/tests/menu_xml_tests.cpp tools/host_tests/run_host_tests.sh

# ロールバックその 1（コミット前・推奨）: 変更を破棄
git checkout -- \
  app/src/main/cpp/ui/text_wrap.h app/src/main/cpp/ui/text_wrap.cpp \
  app/src/main/cpp/ui/menu_text_component.h app/src/main/cpp/ui/menu_text_component.cpp \
  app/src/main/cpp/ui/menu_ui_builder.h app/src/main/cpp/ui/menu_ui_builder.cpp \
  app/src/main/cpp/ui/menu_ui_instantiator.cpp app/src/main/cpp/ui/text_renderer.h \
  app/src/main/cpp/tests/menu_xml_tests.cpp tools/host_tests/run_host_tests.sh

# ロールバックその 2（パッチ退避方式）: 適用前に差分を保存し、後で逆適用
git diff -- <上記の対象ファイル> > tmp/re/v745_partB.patch
# ... 適用して検証した後、戻すとき:
git apply -R tmp/re/v745_partB.patch
```

- `git stash pop` でも退避前へ戻せる（その 1 と等価）。stash は `-u` で未追跡も含む。

### 未確定（lane L）

- **E7 の 0 分岐**: `render` で「`wrapwidth=0`（absent）を viewport aspect として折返す」を実装していない（`wrap_width_ > 0` ゲートで既存挙動を保護）。canon 準拠に寄せるかは人間裁定待ち。
- **E5 のタブ幅**: `A\tB` W80 で `A-`／`B` に割れることは検証済みだが、`AB\tCD` W45 では行頭タブが空行を生む（`{"AB-","-","CD"}`）。行頭タブの扱いは原典の逆走査境界と未突合（提案では行頭 space/tab を skip するガードを入れたが、タブ開始幅のストップ計算とは完全一致しない）。
- **`~` 分割の行数 +2**: 原典は `~` 分割で行数 +2（v736 §7）。配列 `resize(maxLines)` は `~` を +1 として数えるため、`~` が上限付近にある場合に 1 行差が出うる（E6 は空白なし改行で検証し回避）。
- **D8 の非対称**: height 側（`0xFCA`←layout 高さ / 分岐 B で `f2i(0xFD5)`）の port は `0xFCA`/`0xFCB` を保持しないため未実装。E8 は「ishtml>0 で宣言幅採用」まで。
- **font 表フラグ（`0x576A30()+0x14`）**: v743/v742 で writer 0 件・実質常に 0。port に相当なし（E8 の fontflag 条件は実質 `ishtml>0` のみ）。
- **障壁 1 の代替**: D9 を使わず `getTextWidth` を virtual 化する案、または host スタブ（`host_text_renderer_stubs.cpp`）を可変化する案もある。前者は本番 API 変更、後者は UIButton テストのメトリクス（8px/byte）に波及するため D9 を推奨。
- **E9/E10 の実測**: L2 で前後比較（空白折返し入力）。硬分割 `-` の差分は意図的変更として分離記録する。

---

## 追記（メイン裁定 2026-12-08）— D9 の production / test-only の明示

- **採用: 前者（`TextMeasurer` を production 経路にも通す）**。D9 の `TextMeasurer`（`std::function<float(const std::string&)>`）は `appendWrappedParagraph`/`wrapText` の**引数**になり、production の呼び出し元（`subtitle_system.cpp:60` / `ui_message_box.cpp:172`）が `renderer->getTextWidth` を包む lambda を渡す。テストは fake を渡す。→ **計測コードは 1 本**、二重実装なし。
- **D6 への影響**: `MenuTextComponent` の wrap 経路も同じ `TextMeasurer` を渡す（`render` 内の `textRenderer_->getTextWidth` 直呼びを seam に置換）。→ D6 のパッチに `measure` の供給 1 行を追加する（D6 本体に含める）。
- **`ui/text_wrap.cpp` の host `SOURCES` 追加はテスト基盤の変更** → **単独 commit**（D1〜D8 のパッチとは分ける）。対象: `tools/host_tests/run_host_tests.sh`（`app/` 外、`tools/` だが**テスト基盤のみ**。L1 の `tools/` 編集禁止は「プロダクト経路」を指し、host ランナーの SOURCES 追加は許容範囲として人間承認済みの運用）。
- **test-only 差し替え案は採らない**: `getTextWidth` が非 `virtual` で `FakeMetrics` が静的束縛されるため、継ぎ目を production 型（関数引数）に置くのが唯一の clean な解（`host_text_renderer_stubs.cpp` 可変化案は UIButton の 8px/byte メトリクスに波及）。
