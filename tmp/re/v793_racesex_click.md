id: v793
title: v793 — RaceSexMenu の click id と `me()`
claim: clicked は**押下中=1 / 非押下=0**（v791/v792: 0x57FC80 SetFloat(0xFE1)=1 / 0x57FC92=0）。→ 押下中は user0 = user3+1、離すと user0 = user3。[確定(XML)]＋[確定(アドレス)]
status: confirmed
kind: 確定
targets: 0x5CC200, 0x5C2730, 0x5C30C0, 0x5C91E0, 0x526F00, 0x5CC8A3, 0x5CC8BA, 0x5CCBF4, 0x60CF60, 0xB38F70, 0x170, 0x400000
evidence: 確定(XML), 部分確定
created: 2026-12-09
split: none
claims:
  - {target: 0xC, status: hypothesis, text: "- 目的: RaceSexMenu の `[vtable+0xC]`（slot3）の実体を特定し、扱う id を列挙。`me()` の返り値、`race_sex_menu.xml:314` の `user0` 計算の意味（毎フレーム or UP 1 回、`max 0` の役割）、`user3` の意味を断定する。"}
  - {target: 0x400000, status: hypothesis, text: "- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt`（VA、ImageBase 0x400000）＋ exe `zword/samples/Oblivion.exe`（.rdata/vtable）。XML = `tools/BSAFileExtractor/extracted/menus/`。`app/` 非接触。"}
  - {target: 0xC, status: hypothesis, text: "## 1. RaceSexMenu `[vtable+0xC]` の実体と id"}
  - {target: 0xA6D38C, status: hypothesis, text: "- RaceSexMenu vtable `0xA6D38C`、**slot3（`+0xC`）= `0x5CC200`**（slot4 `+0x10`=`0x60CF60` no-op）。"}
  - {target: 0x5CC200, status: hypothesis, text: "- `0x5CC200` は大きな関数（`0x5CC200`〜`0x5CDA23`、**1762 命令**、末尾 `ret 0x8`）。slot3 は `(this=ecx, id=[ebp+8])` を取る。"}
  - {target: 0xA, status: hypothesis, text: "| `0xA`(10) | `0x5CC8A3 cmp ebx,0xa` | `0x5CC8AC` → `0x5C2730`・`0x5C30C0` → 共通 `0x5CC8BA` | 選択系の更新（`0x5C2730`=UI 同期 / `0x5C30C0`=`[tile+0x30]` へ `0xFD8`/半径系を書く）。`[部分確定]` |"}
  - {target: 0x5A, status: hypothesis, text: "| `0x5A`(90) | `0x5CC277 cmp ebx,0x5a` | `0x5CC280`（global tile `0xB38F70` の id を `GetFloat(0xFA8)`） | race/sex 確定系。`0xB38F70` の選択 tile を読み user0(`0xFAE`)と比較。`[部分確定]` |"}
  - {target: 0x62, status: hypothesis, text: "| `0x62`(98) | `0x5CCBF4 cmp ebx,0x62` | `0x5CCBF9` → `Player vtable+0x170`(=`0x526F00`)・`0x5C91E0` → exit | プレイヤー確定（`0x5C91E0`=commit）。`[部分確定]` |"}
  - {target: 0x5CC8BA, status: hypothesis, text: "| その他 | — | `0x5CC8BA`（共通フォールスルー） | id 非該当時の汎用更新。`[部分確定]` |"}
  - {target: 0x0A, status: hypothesis, text: "- **id の全件 = `0x0A`(10) / `0x5A`(90) / `0x62`(98) （＋汎用フォールスルー）**。XML の `<id>` は `2/10/20/90/100/101/102/103/104` だが、**100..104（race/class ボタン）は slot3 で分岐されない**（§3 の XML 式が処理）。`[確定(アドレス)]`"}
  - {target: 0x57FC80, status: hypothesis, text: "- `clicked` は**押下中=1 / 非押下=0**（v791/v792: `0x57FC80` SetFloat(0xFE1)=1 / `0x57FC92`=0）。→ 押下中は `user0 = user3+1`、離すと `user0 = user3`。`[確定(XML)]`＋`[確定(アドレス)]`"}
  - {target: 0x5C2790, status: hypothesis, text: "- 走査器は生存: slot3 を `cmp ebx,imm` で走査し **3 本**を検出。同時に slot2/slot5 等（`0x5C2790`/`0x60CF60`）を非該当として観測。vtable 直読で slot3=`0x5CC200` を確認。"}
  - {target: 0x5C2730, status: hypothesis, text: "- id 10/90/98 各分岐の**詳細効果**（`0x5C2730`/`0x526F00`/`0x5C91E0` の本体は未読。`[部分確定]`）。"}
  - {target: 0x5CC200, status: hypothesis, text: "- ユーザー指示 2026-12-09（v793 キュー先頭）。C++ = objdump 実読（`0x5CC200`/`0x5CC8A3`/`0x5CCBF4`/`0x5C30C0`/`0x5C3110`）＋ exe vtable。XML = `menus/chargen/race_sex_menu.xml`。`app/` 非接触・読み取り専用。"}
値表: claims.tsv#43647-43660, targets.tsv

# v793 — RaceSexMenu の click id と `me()`

- 目的: RaceSexMenu の `[vtable+0xC]`（slot3）の実体を特定し、扱う id を列挙。`me()` の返り値、`race_sex_menu.xml:314` の `user0` 計算の意味（毎フレーム or UP 1 回、`max 0` の役割）、`user3` の意味を断定する。
- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt`（VA、ImageBase 0x400000）＋ exe `zword/samples/Oblivion.exe`（.rdata/vtable）。XML = `tools/BSAFileExtractor/extracted/menus/`。`app/` 非接触。

---

## 1. RaceSexMenu `[vtable+0xC]` の実体と id

- RaceSexMenu vtable `0xA6D38C`、**slot3（`+0xC`）= `0x5CC200`**（slot4 `+0x10`=`0x60CF60` no-op）。
- `0x5CC200` は大きな関数（`0x5CC200`〜`0x5CDA23`、**1762 命令**、末尾 `ret 0x8`）。slot3 は `(this=ecx, id=[ebp+8])` を取る。
- **id の分岐はフラット表ではなく `cmp ebx,imm` の 3 本のみ**（`ebx = id`）:

| id | site | 分岐先 | 効果（1 行） |
|---|---|---|---|
| `0xA`(10) | `0x5CC8A3 cmp ebx,0xa` | `0x5CC8AC` → `0x5C2730`・`0x5C30C0` → 共通 `0x5CC8BA` | 選択系の更新（`0x5C2730`=UI 同期 / `0x5C30C0`=`[tile+0x30]` へ `0xFD8`/半径系を書く）。`[部分確定]` |
| `0x5A`(90) | `0x5CC277 cmp ebx,0x5a` | `0x5CC280`（global tile `0xB38F70` の id を `GetFloat(0xFA8)`） | race/sex 確定系。`0xB38F70` の選択 tile を読み user0(`0xFAE`)と比較。`[部分確定]` |
| `0x62`(98) | `0x5CCBF4 cmp ebx,0x62` | `0x5CCBF9` → `Player vtable+0x170`(=`0x526F00`)・`0x5C91E0` → exit | プレイヤー確定（`0x5C91E0`=commit）。`[部分確定]` |
| その他 | — | `0x5CC8BA`（共通フォールスルー） | id 非該当時の汎用更新。`[部分確定]` |

- **id の全件 = `0x0A`(10) / `0x5A`(90) / `0x62`(98) （＋汎用フォールスルー）**。XML の `<id>` は `2/10/20/90/100/101/102/103/104` だが、**100..104（race/class ボタン）は slot3 で分岐されない**（§3 の XML 式が処理）。`[確定(アドレス)]`
- 訂正: 「メニューごとの id→handler フラット表」ではなく、**menu 別の巨大仮想メソッド 1 本**で、その中の `cmp id,imm` 数本だけが id 分岐（v792 §2.2 の再確認）。`[確定(アドレス)]`

## 2. `me()` が返すもの

- `me()` = **式を持つ要素自身**（self）。`race_sex_menu.xml:314` の `<add src="me()" trait="clicked"/>` はその要素（リスト項目）の `clicked` を読む。
- 根拠（XML 意味論）: `me()` は同一 `<user0>` ブロック内で `<user0>` を書く要素の `clicked` を参照。`[確定(XML)]`。C++ のセレクタ解決コードは v796 の範囲（本便は XML 意味論で断定、`[部分確定]`）。
- 参考: XML コーパスの `src=` セレクタ出現 = `parent(` 2809 / `me(` 2703 / `strings(` 764 / `screen(` 673 / `child(` 420 / `sibling(` 178 / `last(` 6。

## 3. `race_sex_menu.xml:314` の `user0` 計算

```xml
<user0>                          <!-- current index -->
  <add src="me()" trait="clicked"/>
  <add src="me()" trait="user3"/>
  <max> 0 </max>
</user0>
<user1> 0 </user1>   <!-- starting value - compare this to current to see changes -->
<user2> </user2>     <!-- text label -->
<user3> 0 </user3>   <!-- manual set value -->
<user6> Button </user6>  <!-- button name -->
```

- `user0 = me().clicked + me().user3`、`<max> 0 </max>` = **`max(user0, 0)`（下限 0 クランプ）**。
- **毎フレーム or UP 1 回か**: 式は**評価のたびに再計算される（level、アキュムレータではない）**。`user0 += clicked` ではなく `user0 = clicked + user3` なので、**`clicked`=1 の間だけ +1 される**（UP 後に 1 回加算して保持する形ではない）。
- `clicked` は**押下中=1 / 非押下=0**（v791/v792: `0x57FC80` SetFloat(0xFE1)=1 / `0x57FC92`=0）。→ 押下中は `user0 = user3+1`、離すと `user0 = user3`。`[確定(XML)]`＋`[確定(アドレス)]`
- **`<max>0</max>` の役割** = `user3` が負（前方向の wrap 端など）でも `user0` を **0 未満にしない**（index の下限クランプ）。`[確定(XML)]`
- この要素は**リスト項目**で、扱えない入力コマンドは**親へ委譲**する（XML コメント: 「list item … defer the command to its parent. The `xlist` trait set to true triggers this」＝ `xlist`=`&xitem;`, `xdefault`=`&false;`）。`[確定(XML)]`

## 4. `user3` の意味

- **`user3` = "manual set value"（手動設定値）**（XML コメント）。`clicked`（押下パルス）と対で、`user0`（current index）の**基点**になる量。`user1`=starting value（比較用）/ `user2`=text label / `user6`=button name。`[確定(XML)]`
- つまり `user0`(current index) = **基点 `user3` + 押下 `clicked`**、下限 0。

## 5. port 要件（2 行）

- **click id は menu 別の `cmp id,imm` 数本**（RaceSexMenu = 10/90/98）。flat な id 表を作らず、menu 別メソッド内の `switch(id)` 相当で実装する。id 非該当は汎用フォールスルー。
- **`clicked` は 1/0 の数値**として `user0 = clicked + user3` を**毎フレーム再計算**（下限 0 クランプ）。UP 時の 1 回加算（アキュムレータ）としては実装しない。`user3`=基点、`user1`=比較用、`user2`=label、`user6`=name。

## 陰性対照

- 走査器は生存: slot3 を `cmp ebx,imm` で走査し **3 本**を検出。同時に slot2/slot5 等（`0x5C2790`/`0x60CF60`）を非該当として観測。vtable 直読で slot3=`0x5CC200` を確認。
- XML: 「`user0 = clicked + user3`」は `grep` の実 site（`:310-320`）で確認（master 集約コピーを除いても `chargen/race_sex_menu.xml` 単体に残る）。

## 未確認

- id 10/90/98 各分岐の**詳細効果**（`0x5C2730`/`0x526F00`/`0x5C91E0` の本体は未読。`[部分確定]`）。
- `me()` の C++ セレクタ解決コード（v796）。
- RaceSexMenu の id 100..104 が XML 式のみで処理されることの**実行時確認**（静的には slot3 非分岐）。

## 来歴

- ユーザー指示 2026-12-09（v793 キュー先頭）。C++ = objdump 実読（`0x5CC200`/`0x5CC8A3`/`0x5CCBF4`/`0x5C30C0`/`0x5C3110`）＋ exe vtable。XML = `menus/chargen/race_sex_menu.xml`。`app/` 非接触・読み取り専用。
