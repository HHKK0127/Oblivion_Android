id: v778
title: v778 — 文書⇔コードの乖離一覧（wraplimit / depth / pagecount / HAIR bit3）
claim: 判定語: [確定(アドレス)] / [確定(文書)] / [部分確定] / [推測] / [未確定]。**文書一致はコード側の [確定(アドレス)] に上げない（補強止まり）**。
status: confirmed
kind: 確定
targets: 0xFEF, 0xFD5, 0xFAB, 0xFD6, 0x58B2F0, 0x51FE90, 0x5928FE, 0xFD7, 0x578960, 0x57E8C3, 0x58ABC6, 0x58b317
evidence: 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（本便頭で `Get-FileHash -Algorithm MD5` により再確認）、ImageBase `0x400000`。"}
  - {target: 0xFD5, status: hypothesis, text: "## 1. `wraplimit`（`0xFD5`）"}
  - {target: 0xFD5, status: hypothesis, text: "| `uesp-oblivion-xml-traits.md:559-561`（`https://en.uesp.net/wiki/Oblivion_Mod:Oblivion_XML/Traits`）: \"its text will be limited to this many lines, and extra lines of text will not be displayed.\"＝**行数制限**。同 `:563-565` は `wraplines` を \"appears to be an alias for wraplimit\" とする。`[確定(文書)]` | `wraplimit`(`0xFD5`) を行数上限として比較する命令は `.text` に **0 件**（dead）。実効の行数上限は **`wraplines`(`0xFD6`)**（テキスト計量 struct `params+0x14`）。`0xFD5` は計測スキップ経路の宣言高さにのみ入り、行数文脈では不活性。 | `push 0xfd5` census = **2 件**（登録＋読取。本便実測）／行数比較 0 件（`tmp/re/v734_wraplimit_enforce.md:85`、`tmp/re/v737_wrap_stop_trim.md:140,142`）／実効上限 `0x57625E`（`tmp/re/v679_wrap_rules.md:298`）・`params+0x14`（`tmp/re/v736_wrap_split.md:127,173`）。`tmp/re/v721_text_draw_canon.md` B-1（`0xFD5→[esp+0x30]`・`0xFD6→[esp+0x2c]`、float→int `0x9828C0`）。 | **実装**（`wraplimit`＝行数制限は成立しない。実効上限は `wraplines`=`0xFD6`）。 |"}
  - {target: 0xFD5, status: hypothesis, text: "- 1 行の乖離: 文書は `wraplimit`(`0xFD5`) を行数制限・`wraplines`(`0xFD6`) をその alias とするが、**コードは逆**で、行数上限は `wraplines`(`0xFD6`)、`wraplimit`(`0xFD5`) は行数比較 0 件の dead。→ **実装を正**とする。"}
  - {target: 0xFAB, status: hypothesis, text: "## 2. `depth`（`0xFAB`）"}
  - {target: 0x84, status: hypothesis, text: "| `uesp-oblivion-xml-traits.md:377-383`（`.../Traits#depth`）: \"tiles with a higher depth will be drawn on top of tiles with a lower depth, and they can also block mouse interactions...\"＝**描画順**。同 `:383` は \"each unit of menu depth translates to -0.008 3D units\" と 3D 視差の数値まで記す。`[確定(文書)]` | 明示ソート**無し**。`+0x84` は `NiNode::AttachChild`（子配列 `+0xac` へ append のみ。depth 比較・挿入位置選択の分岐 0 件）。`depth`(`0xFAB`) は `+0x58`（NiTransform translate.y）へ **`-0.008×depth`** として入り、**y 方向の視差**として頂点変換され、前後は z バッファで決まる。`fidiv [0xb06c50]`（viewport 高）は `+0x5c` 由来の縦座標 z' の除数で depth には掛からない。 | 文書 `:377-383`／実装 `0x592764`（`+0x58`←`GetFloat(0xFAB)`）、`0x57E8C3`（`d'=-0.008d`）、`0x70AF00`（`NiNode::AttachChild`、RTTI `.?AVNiNode@@`）、`0x58B2F0`（`0xFAB` を分岐する setter、`0x58b317 cmp esi,0xfab`→`0x58b562`）。`tmp/re/v738_depth_apply.md` §1/§2/§5、`tmp/re/v723_9slice_consumer.md` §3（prefab center の `<depth>2</depth>`）。 | **実装**（「描画順の明示ソート」ではなく **Y 座標の視差**。文書 `:383` の `-0.008` 数値自体は一致＝補強止まり）。 |"}
  - {target: 0x58, status: hypothesis, text: "- 1 行の乖離: 文書は depth を**描画順**（higher depth ＝ drawn on top）として説明するが、実装に depth の**ソートキーは無い**（AttachChild は append のみ）。depth は `+0x58` の **y の視差**（`-0.008×depth`）になり、前後は z バッファで決まる。→ **実装を正**とする。"}
  - {target: 0x57E8C3, status: hypothesis, text: "- 補強止まり: 文書 `:383` の `-0.008 3D units` と実装 `0x57E8C3` の係数 `-0.008`（`[0xA68FD0]` = double `-0.008`）は一致。ただしこれは文書一致なので `[確定(アドレス)]` に上げず、doc 側は `[確定(文書)]` に留める。"}
  - {target: 0xFEF, status: hypothesis, text: "## 3. `pagecount`（`0xFEF`）"}
  - {target: 0xFEF, status: hypothesis, text: "| `uesp-oblivion-xml-traits.md:547-549`（`.../Traits#pagecount`）: \"HTML-formatted text can be broken into 'pages' using the HR element. In these cases, the executable automatically sets the pagecount trait to the number of pages available.\"＝**ページ数**。`[確定(文書)]` | `0xFEF` の writer は `TileText::render` `0x5928FE`（`SetFloat(0xFEF)`）**1 件のみ**。値 = 構造体 `P` の `+0x2C`（`0x578960` が `P+0x0C` を転記）＝**色正規化値**で、行数・`wraplines`・子要素数の計数ではない。reader は **0 件**（`push 0xfef` 全 2 件は登録 `0x58ABC6`＋writer `0x5928FE`）。→ ページ数を設定する経路も読む経路も engine に無い。 | 文書 `:547-549`／実装 `0x5928FE`（writer）、`0x5928E5`（`fild DWORD PTR [esp+0x98]`）、`0x58ABC6`（`push 0xfef` 登録）、`0x578960`（`P+0x2C := P+0x0C`）。`push 0xfef` census = **2 件**（本便実測）。`tmp/re/v758_pagecount.md` §2/§7。 | **実装**（「ページ数」の producer/consumer は存在しない。`0xFEF` は色正規化値を書くだけで **reader 0**）。 |"}
  - {target: 0xFEF, status: hypothesis, text: "- 1 行の乖離: 文書は「executable が `pagecount` にページ数を自動設定する」とするが、実装の `0xFEF` は色正規化値を書くだけで、**ページ数を数える式も読む site も無い**（reader 0）。→ **実装を正**とする。 **注記（2026-12-09 監査・v789）**: この「reader 0」は **`push 0xFEF` 即値 census に限る**。データ側は `menus/book_menu.xml:60/65/241` が `<copy>`/`<lt>` の `trait=\"pagecount\"` で **`pagecount` を消費している**。trait 名→id 解決を経由するデータ駆動 read の有無は未確認（`tmp/re/v758_pagecount.md` 追記）。→ 「consumer 0」は「即値 id site 0」の意味に限定する。"}
  - {target: 0x48, status: hypothesis, text: "| **該当なし**。UESP/CS の取得済みソース（`uesp-oblivion-xml-traits.md`・`cs-list-of-element-codes.md`・`wiki-facegen.md`）に HAIR.DATA `bit3` の記述は 0 件。`[未確定]`（文書側に主張が存在しない） | `HAIR.DATA` は **1 byte**（form `+0x48`、`0x46BBB0` が size=1 で束縛）。`bit3`=1 のとき **髪色名ラベルの抑制のみ**（候補除外・件数・性別判定には無関係）。getter `0x51FE90` は `shr`+`and`（即値 `test ...,0x8` は 0 件）。4 site はいずれも label/enabled 設定に落ちる。 | 実装 `0x51FE90`（getter: `movzx eax,BYTE PTR [ecx+0x48]` / `shr eax,0x3` / `and al,0x1`）、`0x51FDD4`（DATA size=1 束縛）、4 site `0x5C350F`・`0x5C5E31`・`0x5C61A3`・`0x5CBCB6`。`tmp/re/v725_clas_hair_eyes.md` §3、`tmp/re/TODO_re49.md:1285`（v353: `0x51FE90`=`byte[[player+0x1C8]+0x48] bit3` → `user13(0xFBB)=1.0`）。 | **実装**（文書に対置物が無いため乖離ではなく「文書未記載」。照合するなら実装が正）。 |"}
  - {target: 0xfd5, status: hypothesis, text: "- **N1（`wraplimit` の dead は census と一致）**: `push 0xfd5` は本便 census で **2 件**（登録 `0x58AE5D` と render `0x5923FB` の GetFloat）。`0xFD6`・`0xFD7`・`0xFEF` も各 2 件（登録＋getter/writer）。**`0xFD5` を行数上限に使う比較命令はこの 2 件以外に無い**＝「比較 0 件」は grep 漏れではない（正の対照: 同じ census 手法で `push 0xfab`（depth）は **89 件**返る＝手法は生きている）。"}
  - {target: 0x58B2F0, status: hypothesis, text: "- **N4（`0x58B2F0` は素の depth getter ではない）**: `0x58B2F0` の本体先頭は `fld DWORD PTR ds:0xa379b4`（`2.0f`）で、`0xFAB` は `0x58b317 cmp esi,0xfab`→`0x58b562` の分岐で処理する setter である（getter は `0x588BD0`）。「`0x58B2F0`＝depth getter」と読むと誤る（`[確定(アドレス)(negative)]`）。"}
  - {target: 0x54, status: hypothesis, text: "- `depth` の「mouse interactions を block する」（文書 `:379`）のコード側裏付け。v738 は `AttachChild`（append）と `+0x54/58/5c` の幾何座標化まで。ヒットテスト順序の実装は本便未読（`[未確定]`）。"}
  - {target: 0xFEF, status: hypothesis, text: "- `pagecount`（`0xFEF`）も `pagenum`（`0xFD7`）も、HR 要素でテキストを「ページ分割」する処理そのものの所在（文書 `:549`/`:553`）。`0xFEF` は色正規化値、`0xFD7` は render 入力（reader 1 件）までを確認（v758 §8）。"}
  - {target: 0x08, status: hypothesis, text: "- HAIR.DATA `bit3` が立つ 4 レコード（`0x08`/`0x09`/`0x0b`/`0x0d`）の意味（固定色か色変更不可か）。効果が表示のみ、は `[確定(アドレス)]`（v725 §3）。"}
  - {target: 0xA379B4, status: hypothesis, text: "- `depth` の doc `:381`「menu は depth 2 units 間隔」のコード側の実装（`2.0` 定数 `0xA379B4` は justify==2 と depth 文脈の双方に現れ、区別に注意）。"}
  - {target: 0x5928E5, status: hypothesis, text: "- 手段: `Oblivion.exe` の md5 を Windows 側で再確認（`cdd2f0c5eff198d4f26b7b5b54ce4930`）。9p（`/mnt/d`）切断のため objdump は `powershell.exe` の `findstr`/`Get-Content` で読み、`0x5928E5`・`0x5928FE`・`0x51FE90`・`0x51FE94`・`0x58B2F0` と census（`push 0xfab`=89 / `0xfd5`・`0xfd6`・`0xfef`・`0xfd7`=各 2）を実測。"}
  - {target: 0xFEF, status: hypothesis, text: "- 相互リンク（既存 canon・再走せず引用）: `tmp/re/v721_text_draw_canon.md`（B 節: wrap trait の型と stack slot）、`tmp/re/v738_depth_apply.md`（depth の y 視差）、`tmp/re/v758_pagecount.md`（`0xFEF` producer/consumer）、`tmp/re/v725_clas_hair_eyes.md`（HAIR bit3）。傍証: `tmp/re/v723_9slice_consumer.md`（prefab `<depth>2</depth>`）、`tmp/re/v679_wrap_rules.md`・`tmp/re/v734_wraplimit_enforce.md`・`tmp/re/v736_wrap_split.md`・`tmp/re/v737_wrap_stop_trim.md`（wraplimit/wraplines）。"}
値表: claims.tsv#43014-43033, targets.tsv

# v778 — 文書⇔コードの乖離一覧（wraplimit / depth / pagecount / HAIR bit3）

- 方針: **この一覧の項目は、文書と食い違ったら実装を正とする**。
- 対象: `/mnt/d/re/Oblivion.exe`、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（本便頭で `Get-FileHash -Algorithm MD5` により再確認）、ImageBase `0x400000`。
- 正典: `/mnt/d/re/objdump_text.txt`（112,544,890 B）＋ `/mnt/d/re/addr_index.tsv`（37,614,521 B）。caller・関数境界は objdump を正とする。本便は 9p（`/mnt/d`）が切断していたため、読み取りは Windows 側 `powershell.exe`（`findstr` / `Get-Content`）で行い、抽出値を再掲した。
- 文書: `~/research/oblivion-game-spec/sources/uesp-oblivion-xml-traits.md`（UESP、repo 外コーパス）。
- 判定語: `[確定(アドレス)]` / `[確定(文書)]` / `[部分確定]` / `[推測]` / `[未確定]`。**文書一致はコード側の `[確定(アドレス)]` に上げない（補強止まり）**。
- 列: 文書の主張（URL かファイル名と行） / 実装の事実 / 根拠アドレス / 採る側（＝実装）。

---

## 1. `wraplimit`（`0xFD5`）

| 文書の主張（ファイル名と行） | 実装の事実 | 根拠アドレス | 採る側（＝実装） |
|---|---|---|---|
| `uesp-oblivion-xml-traits.md:559-561`（`https://en.uesp.net/wiki/Oblivion_Mod:Oblivion_XML/Traits`）: "its text will be limited to this many lines, and extra lines of text will not be displayed."＝**行数制限**。同 `:563-565` は `wraplines` を "appears to be an alias for wraplimit" とする。`[確定(文書)]` | `wraplimit`(`0xFD5`) を行数上限として比較する命令は `.text` に **0 件**（dead）。実効の行数上限は **`wraplines`(`0xFD6`)**（テキスト計量 struct `params+0x14`）。`0xFD5` は計測スキップ経路の宣言高さにのみ入り、行数文脈では不活性。 | `push 0xfd5` census = **2 件**（登録＋読取。本便実測）／行数比較 0 件（`tmp/re/v734_wraplimit_enforce.md:85`、`tmp/re/v737_wrap_stop_trim.md:140,142`）／実効上限 `0x57625E`（`tmp/re/v679_wrap_rules.md:298`）・`params+0x14`（`tmp/re/v736_wrap_split.md:127,173`）。`tmp/re/v721_text_draw_canon.md` B-1（`0xFD5→[esp+0x30]`・`0xFD6→[esp+0x2c]`、float→int `0x9828C0`）。 | **実装**（`wraplimit`＝行数制限は成立しない。実効上限は `wraplines`=`0xFD6`）。 |

- 1 行の乖離: 文書は `wraplimit`(`0xFD5`) を行数制限・`wraplines`(`0xFD6`) をその alias とするが、**コードは逆**で、行数上限は `wraplines`(`0xFD6`)、`wraplimit`(`0xFD5`) は行数比較 0 件の dead。→ **実装を正**とする。

---

## 2. `depth`（`0xFAB`）

| 文書の主張（ファイル名と行） | 実装の事実 | 根拠アドレス | 採る側（＝実装） |
|---|---|---|---|
| `uesp-oblivion-xml-traits.md:377-383`（`.../Traits#depth`）: "tiles with a higher depth will be drawn on top of tiles with a lower depth, and they can also block mouse interactions..."＝**描画順**。同 `:383` は "each unit of menu depth translates to -0.008 3D units" と 3D 視差の数値まで記す。`[確定(文書)]` | 明示ソート**無し**。`+0x84` は `NiNode::AttachChild`（子配列 `+0xac` へ append のみ。depth 比較・挿入位置選択の分岐 0 件）。`depth`(`0xFAB`) は `+0x58`（NiTransform translate.y）へ **`-0.008×depth`** として入り、**y 方向の視差**として頂点変換され、前後は z バッファで決まる。`fidiv [0xb06c50]`（viewport 高）は `+0x5c` 由来の縦座標 z' の除数で depth には掛からない。 | 文書 `:377-383`／実装 `0x592764`（`+0x58`←`GetFloat(0xFAB)`）、`0x57E8C3`（`d'=-0.008d`）、`0x70AF00`（`NiNode::AttachChild`、RTTI `.?AVNiNode@@`）、`0x58B2F0`（`0xFAB` を分岐する setter、`0x58b317 cmp esi,0xfab`→`0x58b562`）。`tmp/re/v738_depth_apply.md` §1/§2/§5、`tmp/re/v723_9slice_consumer.md` §3（prefab center の `<depth>2</depth>`）。 | **実装**（「描画順の明示ソート」ではなく **Y 座標の視差**。文書 `:383` の `-0.008` 数値自体は一致＝補強止まり）。 |

- 1 行の乖離: 文書は depth を**描画順**（higher depth ＝ drawn on top）として説明するが、実装に depth の**ソートキーは無い**（AttachChild は append のみ）。depth は `+0x58` の **y の視差**（`-0.008×depth`）になり、前後は z バッファで決まる。→ **実装を正**とする。
- 補強止まり: 文書 `:383` の `-0.008 3D units` と実装 `0x57E8C3` の係数 `-0.008`（`[0xA68FD0]` = double `-0.008`）は一致。ただしこれは文書一致なので `[確定(アドレス)]` に上げず、doc 側は `[確定(文書)]` に留める。

---

## 3. `pagecount`（`0xFEF`）

| 文書の主張（ファイル名と行） | 実装の事実 | 根拠アドレス | 採る側（＝実装） |
|---|---|---|---|
| `uesp-oblivion-xml-traits.md:547-549`（`.../Traits#pagecount`）: "HTML-formatted text can be broken into 'pages' using the HR element. In these cases, the executable automatically sets the pagecount trait to the number of pages available."＝**ページ数**。`[確定(文書)]` | `0xFEF` の writer は `TileText::render` `0x5928FE`（`SetFloat(0xFEF)`）**1 件のみ**。値 = 構造体 `P` の `+0x2C`（`0x578960` が `P+0x0C` を転記）＝**色正規化値**で、行数・`wraplines`・子要素数の計数ではない。reader は **0 件**（`push 0xfef` 全 2 件は登録 `0x58ABC6`＋writer `0x5928FE`）。→ ページ数を設定する経路も読む経路も engine に無い。 | 文書 `:547-549`／実装 `0x5928FE`（writer）、`0x5928E5`（`fild DWORD PTR [esp+0x98]`）、`0x58ABC6`（`push 0xfef` 登録）、`0x578960`（`P+0x2C := P+0x0C`）。`push 0xfef` census = **2 件**（本便実測）。`tmp/re/v758_pagecount.md` §2/§7。 | **実装**（「ページ数」の producer/consumer は存在しない。`0xFEF` は色正規化値を書くだけで **reader 0**）。 |

- 1 行の乖離: 文書は「executable が `pagecount` にページ数を自動設定する」とするが、実装の `0xFEF` は色正規化値を書くだけで、**ページ数を数える式も読む site も無い**（reader 0）。→ **実装を正**とする。 **注記（2026-12-09 監査・v789）**: この「reader 0」は **`push 0xFEF` 即値 census に限る**。データ側は `menus/book_menu.xml:60/65/241` が `<copy>`/`<lt>` の `trait="pagecount"` で **`pagecount` を消費している**。trait 名→id 解決を経由するデータ駆動 read の有無は未確認（`tmp/re/v758_pagecount.md` 追記）。→ 「consumer 0」は「即値 id site 0」の意味に限定する。

---

## 4. `HAIR bit3`

| 文書の主張（ファイル名と行） | 実装の事実 | 根拠アドレス | 採る側（＝実装） |
|---|---|---|---|
| **該当なし**。UESP/CS の取得済みソース（`uesp-oblivion-xml-traits.md`・`cs-list-of-element-codes.md`・`wiki-facegen.md`）に HAIR.DATA `bit3` の記述は 0 件。`[未確定]`（文書側に主張が存在しない） | `HAIR.DATA` は **1 byte**（form `+0x48`、`0x46BBB0` が size=1 で束縛）。`bit3`=1 のとき **髪色名ラベルの抑制のみ**（候補除外・件数・性別判定には無関係）。getter `0x51FE90` は `shr`+`and`（即値 `test ...,0x8` は 0 件）。4 site はいずれも label/enabled 設定に落ちる。 | 実装 `0x51FE90`（getter: `movzx eax,BYTE PTR [ecx+0x48]` / `shr eax,0x3` / `and al,0x1`）、`0x51FDD4`（DATA size=1 束縛）、4 site `0x5C350F`・`0x5C5E31`・`0x5C61A3`・`0x5CBCB6`。`tmp/re/v725_clas_hair_eyes.md` §3、`tmp/re/TODO_re49.md:1285`（v353: `0x51FE90`=`byte[[player+0x1C8]+0x48] bit3` → `user13(0xFBB)=1.0`）。 | **実装**（文書に対置物が無いため乖離ではなく「文書未記載」。照合するなら実装が正）。 |

- 注記: 文書側に HAIR.DATA `bit3` の記述が無いため、**文書⇔コードの乖離としては成立しない（片側欠落）**。実装側の事実のみ確定（`bit3`＝髪色名ラベルの抑制に限る）。UESP/CS に HAIR レコードの bit 定義ページが存在するかは本便の指定 3 文書の外であり `[未確定]`。

---

## 陰性対照

- **N1（`wraplimit` の dead は census と一致）**: `push 0xfd5` は本便 census で **2 件**（登録 `0x58AE5D` と render `0x5923FB` の GetFloat）。`0xFD6`・`0xFD7`・`0xFEF` も各 2 件（登録＋getter/writer）。**`0xFD5` を行数上限に使う比較命令はこの 2 件以外に無い**＝「比較 0 件」は grep 漏れではない（正の対照: 同じ census 手法で `push 0xfab`（depth）は **89 件**返る＝手法は生きている）。
- **N2（文書の dead 分類器は働く）**: `uesp-oblivion-xml-traits.md:591-603` は `clickedfunc`/`linecount`/`repeathorizontal`/`repeatvertical`/`returnvalue` を `Unused` と明記する（`:593` "never actually used by the executable"）。この節に `wraplimit` は**無い**。→ 「文書が `wraplimit` を行数制限として定義している」ことは grep 漏れでなく、文書が実際にそう分類していることの証拠。
- **N3（HAIR bit3 の文書欠落は grep 漏れでない）**: `grep -riE "hair|bit ?3|bit3"` を UESP XML traits / CS element codes / wiki-facegen に適用して HAIR の bit 記述は 0 件。同時に、repo `docs/` の `bit3` ヒット（`RE_EXE_REPORT.md:9908` の save changeFlags bit3、音楽 bit3 等）は**別対象**で HAIR.DATA ではない。→ 「HAIR bit3 の文書記述が無い」は検索手法の不備ではない。
- **N4（`0x58B2F0` は素の depth getter ではない）**: `0x58B2F0` の本体先頭は `fld DWORD PTR ds:0xa379b4`（`2.0f`）で、`0xFAB` は `0x58b317 cmp esi,0xfab`→`0x58b562` の分岐で処理する setter である（getter は `0x588BD0`）。「`0x58B2F0`＝depth getter」と読むと誤る（`[確定(アドレス)(negative)]`）。

---

## 未確認

- `depth` の「mouse interactions を block する」（文書 `:379`）のコード側裏付け。v738 は `AttachChild`（append）と `+0x54/58/5c` の幾何座標化まで。ヒットテスト順序の実装は本便未読（`[未確定]`）。
- `pagecount`（`0xFEF`）も `pagenum`（`0xFD7`）も、HR 要素でテキストを「ページ分割」する処理そのものの所在（文書 `:549`/`:553`）。`0xFEF` は色正規化値、`0xFD7` は render 入力（reader 1 件）までを確認（v758 §8）。
- HAIR.DATA `bit3` が立つ 4 レコード（`0x08`/`0x09`/`0x0b`/`0x0d`）の意味（固定色か色変更不可か）。効果が表示のみ、は `[確定(アドレス)]`（v725 §3）。
- UESP/CS に HAIR レコードの bit 定義ページが存在するか（本便は指定 3 文書のみ）。存在すれば本項は「片側欠落」から「乖離」に変わるが、未取得のため `[未確定]`。
- `depth` の doc `:381`「menu は depth 2 units 間隔」のコード側の実装（`2.0` 定数 `0xA379B4` は justify==2 と depth 文脈の双方に現れ、区別に注意）。

---

## 来歴

- 2026-12-09: v778 として新規作成。**成果物 1 ファイルのみ**、`app/` 非接触（読取のみ）、原本上書きなし、`commit` しない。
- 手段: `Oblivion.exe` の md5 を Windows 側で再確認（`cdd2f0c5eff198d4f26b7b5b54ce4930`）。9p（`/mnt/d`）切断のため objdump は `powershell.exe` の `findstr`/`Get-Content` で読み、`0x5928E5`・`0x5928FE`・`0x51FE90`・`0x51FE94`・`0x58B2F0` と census（`push 0xfab`=89 / `0xfd5`・`0xfd6`・`0xfef`・`0xfd7`=各 2）を実測。
- 文書: `uesp-oblivion-xml-traits.md`（UESP、`:377-383` depth / `:547-549` pagecount / `:559-565` wraplimit・wraplines、`:591-603` Unused 節）。URL `https://en.uesp.net/wiki/Oblivion_Mod:Oblivion_XML/Traits`。
- 相互リンク（既存 canon・再走せず引用）: `tmp/re/v721_text_draw_canon.md`（B 節: wrap trait の型と stack slot）、`tmp/re/v738_depth_apply.md`（depth の y 視差）、`tmp/re/v758_pagecount.md`（`0xFEF` producer/consumer）、`tmp/re/v725_clas_hair_eyes.md`（HAIR bit3）。傍証: `tmp/re/v723_9slice_consumer.md`（prefab `<depth>2</depth>`）、`tmp/re/v679_wrap_rules.md`・`tmp/re/v734_wraplimit_enforce.md`・`tmp/re/v736_wrap_split.md`・`tmp/re/v737_wrap_stop_trim.md`（wraplimit/wraplines）。
- 台帳（`tmp/re/00_numbering_ledger.md`）への登録は本便では行わない（**メインで登録**）。`tmp/re/00_longrun_state.md:55` に v778 の走行中エントリあり。
- precheck 留意: 本文に MSVC RTTI 名の `?` 落ち（`.AV…`）と簡体字専用字を書かない（`.?AVNiNode@@` は `?` を保持）。
