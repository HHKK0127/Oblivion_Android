id: v789
title: v789 — canon 整合監査（訂正の積み重ねで残った古い記述の一掃）
claim: v789 — canon 整合監査（訂正の積み重ねで残った古い記述の一掃）
status: confirmed
kind: 確定
targets: 0xFD5, 0xFCA, 0xFAB, 0xFEF, 0x576743, 0x58F1AC, 0xA3FC04, 0xFD9, 0xFDA, 0xFE7, 0xFE8
evidence: 確定(命令), 確定(XML)
created: 2026-12-09
split: none
claims:
  - {target: 0xFDA, status: hypothesis, text: "| 2 | `0xFDA`/`0xFD9` = `filewidth`/`fileheight` | `cropx`/`cropy`（分母は `0xFE7`/`0xFE8`） | **0** | 一致なし（全て正、または negative 注記） |"}
  - {target: 0x54, status: hypothesis, text: "| 3 | `+0x54`/`+0x5c` を「同一欄・layout 勝ち」 | 別スロット・条件付き | **1**（台帳 v763 行） | **残骸 → 訂正**（v768） |"}
  - {target: 0xFAB, status: hypothesis, text: "| 4 | `0xFAB` を x 加算点 | 深度 | **0** | v721 C-0 は既に「`0xFAB`(depth) の適用点」へ訂正済（v735） |"}
  - {target: 0xFD5, status: hypothesis, text: "| 8 | `wraplimit`(`0xFD5`) を「高さとして効く」と断定（分岐言及なし） | **分岐 B（`ishtml>0` または `fontflag!=0`）のときだけ** `0xFCA` | **4**（台帳 2・`v721:685`・`v735:123`） | **残骸 → 訂正**（v740/v741） |"}
  - {target: 0xFEF, status: hypothesis, text: "| 9 | `pagecount`(`0xFEF`) を「consumer あり」 | **即値 id reader 0**（データ駆動は未確認） | **0**（`tmp/re`） | 一致なし。**ただし前提に穴**（§2.5） |"}
  - {target: 0xA3FC04, status: hypothesis, text: "1. `00_numbering_ledger.md` v763 行（`:400`）: 「同一欄・layout 勝ち」に `[確定(命令)(negative)]`（v768 訂正 = **別オブジェクト**（parallax=NiNode C / render=layout 子 `edi` vt `0xA3FC04`）＋**条件付き** store `[esp+0x17]==0 && [font+0x14]==0`。D6 は `parallax_x_` を残す）。"}
  - {target: 0xFD5, status: hypothesis, text: "- `00_numbering_ledger.md:126`（「`0xFD5` は高さ」＝用途ラベルのみ）"}
  - {target: 0xFCA, status: hypothesis, text: "- `00_numbering_ledger.md:141`（「`0xFCA←0xFD5`（高さ）を実装する」＝無条件）"}
  - {target: 0xFD5, status: hypothesis, text: "- `tmp/re/v721_text_draw_canon.md:685`（「`0xFD5` スロットが `0xFCA` へ消費」＝分岐言及なし）"}
  - {target: 0x8C, status: hypothesis, text: "- `tmp/re/v735_depth_and_fields.md:123`（「render も `E−0x8C` を読まない（実質 dead output）」＋「`0xFD5`=高さ」）"}
  - {target: 0xFCA, status: hypothesis, text: "- 正: `wraplimit` が `0xFCA` に入るのは **分岐 B（`ishtml>0` または `fontflag!=0`）のときだけ**。通常経路の `0xFCA` は layout 高さ（`0x576743` writeback）。`0xFD5` は行数上限としては完全不活性（v737）。"}
  - {target: 0xFEF, status: hypothesis, text: "6. **パターン 9** — `tmp/re/` に「consumer あり」の残骸は **0**。**ただし前提に穴**: `menus/book_menu.xml:60/65`（`<copy ... trait=\"pagecount\"/>`）と `:241`（`<lt ... trait=\"pagecount\"/>`）が `pagecount` を**消費している**。v758 の「reader 0」は **`push 0xFEF` 即値 census に限る**（v758 自身が computed-id 経路を未確認と明記）。→ 「consumer 0」は「**即値 id で読む site が 0**」の意味に限定。データ駆動 read の有無は未確認。`tmp/re/v758_pagecount.md` に追記、`tmp/re/v778_doc_code_divergence.md` の pagecount 行にも注記。`docs/MENU_XML_INTERPRETER_DESIGN.md:125` の例示は実データ（`book_menu.xml`）と整合するため**誤りではない**。"}
  - {target: 0x58F1AC, status: hypothesis, text: "7. **パターン 10** — `tmp/re/v723_9slice_consumer.md:76`（「反証候補: engine が length 軸に UV `0..1` を張るなら…」）に `[確定(命令)(negative)]`。v755/v775 で engine の UV は **crop 副矩形**（`0x58F1AC`: `u0=cropx/filewidth`, `du=width/filewidth`）と確定。`0..1` は `filewidth==width` のときだけ＝ **Center（`zoom=-1`）のみ**。"}
値表: claims.tsv#43474-43486, targets.tsv

# v789 — canon 整合監査（訂正の積み重ねで残った古い記述の一掃）

- 目的: 静的フェーズ締めの前の canon 矛盾チェック。**10 種**の「古い記述」パターンを `tmp/re/*.md` ＋ `docs/*.md` で grep し、残骸に **`[確定(命令)(negative)]` 注記をその場に足す（消さない）**。
- 手段: 読み取り専用 grep（`app/` 非接触）。判定語 `[確定(命令)]` / `[確定(命令)(negative)]` / `[確定(XML)]`。

## 1. 走査パターンと結果（10 種）

| # | パターン（残骸の定義） | 正 | 検出 | 判定 |
|---|---|---|---|---|
| 1 | `depth` を「水平オフセット」 | 奥行き y | **0**（UI depth 文脈） | 一致なし（`DepthOffset`=map 定数 / RTTI `depth`=階層深さは**別物**） |
| 2 | `0xFDA`/`0xFD9` = `filewidth`/`fileheight` | `cropx`/`cropy`（分母は `0xFE7`/`0xFE8`） | **0** | 一致なし（全て正、または negative 注記） |
| 3 | `+0x54`/`+0x5c` を「同一欄・layout 勝ち」 | 別スロット・条件付き | **1**（台帳 v763 行） | **残骸 → 訂正**（v768） |
| 4 | `0xFAB` を x 加算点 | 深度 | **0** | v721 C-0 は既に「`0xFAB`(depth) の適用点」へ訂正済（v735） |
| 5 | 「グループ親で 1 回で等価」 | per-image 近似 | **1**（`v788:133`） | **残骸 → 訂正**（同 `:134`） |
| 6 | `#BSSTREAMHEADER#` を「バイトあり・無視すると 41 件」 | condexpr トークン | **1**（台帳 v771 行） | **残骸 → 訂正**（v776） |
| 7 | `wraplimit` を「行数制限」（事実断定） | 完全不活性 | **0** | 文書の主張としてのみ可（`v777`/`v778` は「文書=行数制限 / コード=dead」で記録済） |
| 8 | `wraplimit`(`0xFD5`) を「高さとして効く」と断定（分岐言及なし） | **分岐 B（`ishtml>0` または `fontflag!=0`）のときだけ** `0xFCA` | **4**（台帳 2・`v721:685`・`v735:123`） | **残骸 → 訂正**（v740/v741） |
| 9 | `pagecount`(`0xFEF`) を「consumer あり」 | **即値 id reader 0**（データ駆動は未確認） | **0**（`tmp/re`） | 一致なし。**ただし前提に穴**（§2.5） |
| 10 | 9-slice の UV を「`0..1` 全体」（原作/engine の性質として） | crop 副矩形（Center だけ `0..1`） | **1**（`v723:76`） | **残骸 → 訂正**（v755/v775） |

- `docs/*.md` は **パターン 1〜8・10 とも 0**。パターン 9 のみ `docs/MENU_XML_INTERPRETER_DESIGN.md:125` が `<min> <copy ... trait="pagecount"/> </min>` を例示（§2.5）。残骸は `tmp/re/`（台帳 2＋`v721`/`v735`/`v723`）に限局。

## 2. 適用した修正（negative 注記。削除せず）

1. `00_numbering_ledger.md` v763 行（`:400`）: 「同一欄・layout 勝ち」に `[確定(命令)(negative)]`（v768 訂正 = **別オブジェクト**（parallax=NiNode C / render=layout 子 `edi` vt `0xA3FC04`）＋**条件付き** store `[esp+0x17]==0 && [font+0x14]==0`。D6 は `parallax_x_` を残す）。
2. `00_numbering_ledger.md` v771 行（`:476`）: 「挿入を無視すると 41 件」に `[確定(命令)(negative)]`（`#BSSTREAMHEADER#` は **condexpr トークン（バイト無し）**、通過数はバージョン分岐。v776）。
3. `tmp/re/v788_depth_parent.md`（`:133`）: 「親 1 回で等価」に `[確定(命令)(negative)]`（直下 `:134` 訂正 = per-image）。
4. `tmp/re/v745a_d10_9slice_uv.md` §3': Center の `cropx`/`cropy` を `–` → **`0(未設定)`** に明示（9/9 セルの crop が埋まる）。

### 2.5 追加走査の修正（パターン 8/9/10、2026-12-09 第 2 便）

5. **パターン 8** — `wraplimit` を「高さとして効く」と断定する **4 箇所**に `[確定(命令)(negative)]`：
   - `00_numbering_ledger.md:126`（「`0xFD5` は高さ」＝用途ラベルのみ）
   - `00_numbering_ledger.md:141`（「`0xFCA←0xFD5`（高さ）を実装する」＝無条件）
   - `tmp/re/v721_text_draw_canon.md:685`（「`0xFD5` スロットが `0xFCA` へ消費」＝分岐言及なし）
   - `tmp/re/v735_depth_and_fields.md:123`（「render も `E−0x8C` を読まない（実質 dead output）」＋「`0xFD5`=高さ」）
   - 正: `wraplimit` が `0xFCA` に入るのは **分岐 B（`ishtml>0` または `fontflag!=0`）のときだけ**。通常経路の `0xFCA` は layout 高さ（`0x576743` writeback）。`0xFD5` は行数上限としては完全不活性（v737）。
6. **パターン 9** — `tmp/re/` に「consumer あり」の残骸は **0**。**ただし前提に穴**: `menus/book_menu.xml:60/65`（`<copy ... trait="pagecount"/>`）と `:241`（`<lt ... trait="pagecount"/>`）が `pagecount` を**消費している**。v758 の「reader 0」は **`push 0xFEF` 即値 census に限る**（v758 自身が computed-id 経路を未確認と明記）。→ 「consumer 0」は「**即値 id で読む site が 0**」の意味に限定。データ駆動 read の有無は未確認。`tmp/re/v758_pagecount.md` に追記、`tmp/re/v778_doc_code_divergence.md` の pagecount 行にも注記。`docs/MENU_XML_INTERPRETER_DESIGN.md:125` の例示は実データ（`book_menu.xml`）と整合するため**誤りではない**。
7. **パターン 10** — `tmp/re/v723_9slice_consumer.md:76`（「反証候補: engine が length 軸に UV `0..1` を張るなら…」）に `[確定(命令)(negative)]`。v755/v775 で engine の UV は **crop 副矩形**（`0x58F1AC`: `u0=cropx/filewidth`, `du=width/filewidth`）と確定。`0..1` は `filewidth==width` のときだけ＝ **Center（`zoom=-1`）のみ**。

## 3. 陰性対照

- 走査器は生存: パターン 3/5/6/8/10 を検出、1/2/4/7/9 は 0（または正しい negative/文書主張）。両側を同一手法で観測。
- `docs/*.md`（仕様）はパターン 1〜8・10 とも 0 → 古い記述は解析台帳側のみ。パターン 9 は docs の例示 1 件（実データと整合、誤りではない）。

## 4. 未確認

- `pagecount` の**データ駆動 reader 経路**の有無（`book_menu.xml` が消費するため存在する蓋然性が高いが、即値 census では未確認）。
- v778（文書⇔コード乖離の一覧）の成果 → 本便で landing。
- 台帳 v763 行（`:400`）は履歴行のため negative 注記のみで本文は残す。

## 5. L2 後の `app/` 走査（実施予定）

- **`app/` は L1 中は編集対象外**（走査のみ可）。**L2 後に同一の 10 パターンを `app/src/main/cpp` にもかける**。コード内コメントに古い断定（例: 9-slice の「`0..1` 全体」、`depth` の水平扱い、`wraplimit` の高さ）が残ると実装時に引っ張られるため、**L2 の最初のコミット前に走査**する。

## 来歴

- ユーザー指示 2026-12-09（静的フェーズ締め）: 当初 7 パターン → grep 走査（`tmp/re`＋`docs`）→ 残骸 3 件に negative 注記＋D10 の crop セル明示。
- 追加指示 2026-12-09（第 2 便）: パターン 8/9/10 を追加 → 再走査。残骸 8（4 件）・10（1 件）に negative 注記、9 は前提の穴を `v758`/`v778` に追記。`app/` 非接触・読み取り専用。
