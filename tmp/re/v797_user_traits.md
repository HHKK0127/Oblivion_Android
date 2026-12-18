id: v797
title: v797 — `user0`..`user9`（0xFAE..0xFB7）の全 XML site と index 分類
claim: user0 はこの scroll 束に含まれない**（scroll prefab は user1..user10 を使い、user0 を定義しない）。これが user0 だけ「汎用」になる構造的な理由 [確定(XML)]。
status: confirmed
kind: 確定
targets: 0xFAE, 0xFB7, 0x5C2B50, 0x5C4630, 0x5C6EA0, 0x5C8AF9, 0xFAF, 0xFB0, 0xFB1, 0xFB2, 0xFB3, 0xFB4
evidence: 確定(命令), 確定(XML), 部分確定
created: 2026-12-10
split: none
claims:
  - {target: 0xFAE, status: hypothesis, text: "# v797 — `user0`..`user9`（0xFAE..0xFB7）の全 XML site と index 分類"}
  - {target: 0xFAE, status: hypothesis, text: "| user0 | 0xFAE | 292 | 385 | 汎用スロット（index / tab / 文字列 / 状態） |"}
  - {target: 0xFAF, status: hypothesis, text: "| user1 | 0xFAF | 209 | 234 | scroll 最小値（＋ icon pathname / enabled / name） |"}
  - {target: 0xFB0, status: hypothesis, text: "| user2 | 0xFB0 | 145 | 171 | scroll 最大値（＋ page number / icon zoom / font） |"}
  - {target: 0xFB1, status: hypothesis, text: "| user3 | 0xFB1 | 113 | 162 | scroll step（＋ 2nd column value） |"}
  - {target: 0xFB2, status: hypothesis, text: "| user4 | 0xFB2 | 92 | 102 | scroll jump（＋ 3rd column value / flag） |"}
  - {target: 0xFB3, status: hypothesis, text: "| user5 | 0xFB3 | 81 | 131 | scroll 開始値（＋ last mode） |"}
  - {target: 0xFB4, status: hypothesis, text: "| user6 | 0xFB4 | 98 | 48 | scroll marker id |"}
  - {target: 0xFB5, status: hypothesis, text: "| user7 | 0xFB5 | 33 | 158 | scroll 現在値（読み専用・computed） |"}
  - {target: 0xFB6, status: hypothesis, text: "| user8 | 0xFB6 | 92 | 99 | 可視 item 数 / slider 値の可視性 |"}
  - {target: 0xFB7, status: hypothesis, text: "| user9 | 0xFB7 | 51 | 48 | manual step value / lines dragged |"}
  - {target: 0x5C4630, status: hypothesis, text: "- **(B) item/template タイル**（`race_template_button`/`race_template_toggle`）: `user0 = clicked + user3`（`:315`/`:422`）の **\"manual set value\"** だが、**C++ が open/refresh で `user3 := 0` を書く**（`0x5C4630`=`race_template_toggle` タイル / `0x5C6EA0`/`0x5C8AF9`/`0x5C2B50`=item タイル。`user3 := -user0` と `:= INT_MIN` は同一基本ブロックで**死書込み**、実効 `0`）。→ **(B) では `user3` は実効 0 の死スロットで `user0 = clicked + user3` は `user0 = clicked` に縮退**。"}
  - {target: 0xFAE, status: hypothesis, text: "- trait id（0xFAE..0xFB7）と XML 名の対応は `tmp/re/trait_reg.txt` の RE 記録に依拠（XML 側は名だけを持ち、id はコード側）。XML から id を直接観測したわけではない。"}
値表: claims.tsv#43889-43901, targets.tsv, user_traits.tsv

# v797 — `user0`..`user9`（0xFAE..0xFB7）の全 XML site と index 分類

- 目的: menu XML の prefab/汎用 trait `user0`..`user9` が、どのメニュー / どのノードで何の意味に使われているかを列挙・分類する。
- 手段: `tools/BSAFileExtractor/extracted/menus/` の `*.xml`（89 本）に対して `<userN>` 設定と `trait="userN"` 読みを grep し、各 site のインラインコメント（`<!-- ... -->`）と周辺ノードを読む。
- 範囲: 主対象は `user0`..`user9`。`user10`..`user25` は分類の対照としてのみ触れる。読み取り専用（`app/` `rust/` `tools/` 非接触、`write` のみ）。

## 事実

### F1. 抽出コマンドと総数

使ったコマンド（集約コピーを含めないため `--include='*.xml'`）:

```
cd tools/BSAFileExtractor/extracted/menus
grep -rnE "<[[:space:]]*user[0-9][[:space:]]*>|trait=\"user[0-9]\"" --include='*.xml' .
```

- `user0`..`user9` のマッチ行 = **2733**（= `... | wc -l` の出力）。全 site は別ファイル `/tmp/opencode/v797_sites.txt` に退避。
- `user10`..`user25` を含む全 index の設定タグは計 1300 行超（`user20`=89 が最大、`user25`=1 が最小）。
- `trait=` は常にダブルクォート付き（unquoted `trait=userN` は 0 件）。`<userN>` と `trait="userN"` は 1 タグ 1 行で書かれており、行数 = 出現数。

### F2. index ごとの site 数（設定 `<userN>` / 読み `trait="userN"`、xml のみ）

| index | id | 設定 site | 読み site | 主分類（多数派） |
|---|---:|---:|---:|---|
| user0 | 0xFAE | 292 | 385 | 汎用スロット（index / tab / 文字列 / 状態） |
| user1 | 0xFAF | 209 | 234 | scroll 最小値（＋ icon pathname / enabled / name） |
| user2 | 0xFB0 | 145 | 171 | scroll 最大値（＋ page number / icon zoom / font） |
| user3 | 0xFB1 | 113 | 162 | scroll step（＋ 2nd column value） |
| user4 | 0xFB2 | 92 | 102 | scroll jump（＋ 3rd column value / flag） |
| user5 | 0xFB3 | 81 | 131 | scroll 開始値（＋ last mode） |
| user6 | 0xFB4 | 98 | 48 | scroll marker id |
| user7 | 0xFB5 | 33 | 158 | scroll 現在値（読み専用・computed） |
| user8 | 0xFB6 | 92 | 99 | 可視 item 数 / slider 値の可視性 |
| user9 | 0xFB7 | 51 | 48 | manual step value / lines dragged |

読み > 設定 の index（`user0`..`user5`, `user8`）は「メニュー側で 1 回設定し、子ノードが `copy` で何度も読む」形。設置 > 読み の index（`user6`）は「marker id を各スクロールバーで設定し、prefab が 1 回だけ読む」形。`user7` は設定 33 に対し読み 158（= 現在値は計算で導出され、多数の子が参照する）。

### F3. scroll prefab が定める canonical 束（`user1`..`user9`）

`prefabs/vertical_scroll.xml` と `prefabs/horizontal_scroll.xml` が、この 9 スロットの「原義」をコメント付きで定義している。

```
prefabs/vertical_scroll.xml:14  <user1> 1 </user1>    <!-- Minimum value that can be scrolled to (should usually be zero) -->
prefabs/vertical_scroll.xml:15  <user2> 100 </user2>  <!-- Maximum value that can be scrolled to ... -->
prefabs/vertical_scroll.xml:18  <user3> 1 </user3>    <!-- When the scroll arrow is clicked on, this is how many items it will advance -->
prefabs/vertical_scroll.xml:19  <user4> 10 </user4>   <!-- When the scroll bar is clicked on, this is how many items it will advance -->
prefabs/vertical_scroll.xml:20  <user5> 0 </user5>    <!-- The starting position of the scroll bar (set this only once) -->
prefabs/vertical_scroll.xml:21  <user6> -1 </user6>   <!-- A unique ID so that the scroll marker can be dragged around -->
prefabs/vertical_scroll.xml:22  <user7> ... </user7>  <!-- DO NOT SET - The current value of the scrollbar -->
prefabs/vertical_scroll.xml:25  <user8> 5 </user8>    <!-- How many items are visible at once -->
prefabs/vertical_scroll.xml:26  <user9> 0 </user9>    <!-- Manual step value (multiplied by step distance and added to scroll value) -->
```

- `horizontal_scroll.xml:13-20,181` も同義（user1=min range / user2=max range / user3=step distance / user4=jump distance / user5=starting value / user6=marker id / user7=current value / user8=is text value field visible / user9=lines dragged）。
- **`user0` はこの scroll 束に含まれない**（scroll prefab は user1..user10 を使い、user0 を定義しない）。これが `user0` だけ「汎用」になる構造的な理由 [確定(XML)]。

### F4. index ごとの代表 site と分類根拠

#### user0 — 汎用（index / tab / 文字列 / 状態）
スクロール束の外側なので、メニューごとに意味が違う。代表:
- `prefabs/button_long.xml:39` `<user0> </user0> <!-- text of the button -->` — ボタンのラベル文字列。
- `main/stats_menu.xml:8` `<user0> 1 </user0> <!-- current visible tab page -->` — メニュー直下は現在タブ。
- `main/stats_menu.xml:170` `<user0> 0 </user0> <!-- index value -->` — リスト行ノードでは行 index。
- `lockpick_menu.xml:105` `<user0> 1 </user0> <!-- animation to play -->` — 再生アニメ番号。
- `dialog/alchemy.xml:670` `<user0></user0> <!-- effect description string -->` — 効果説明文字列。
- その他の観測ラベル: `stack count` / `position in list - set by code` / `current tab` / `list index` / `menu width` / `set by code - number of visible elements in list` など。→ 汎用プロパティ／index [部分確定]
- **canon 更新（2026-12-10, v800 追補5 C/D）— `user0` は owner で意味が割れる**:
  - **menu の `user0` = 状態**（`RaceSexMenu.user0`、`== 2.0` ゲート / `race_pane` の `visible = (me().user0 == RaceSexMenu.user0)`）。
  - **tile の `user0` = 押下インジケータ**（engine の `user0 = clicked + user3` の結果）。
  - → `user3` と同じ**母集団分離**を `user0` にも適用する。`[確定(命令)]`
  - **bar（`race_template_slider_bar`）は `<user0>` を持たない** → tile として `user0` は**生成されるが未消費**。「consumer 無しだから計算しない」と最適化しない（後で consumer が付くと壊れる）。`[確定(XML)]`

#### user1 — scroll 最小値（多数派）
- `prefabs/vertical_scroll.xml:14` `<!-- Minimum value that can be scrolled to -->`。
- 別文脈: `prefabs/button_long.xml:40` `<user1> &true; </user1> <!-- enabled - true=enabled, false=disabled -->`（ボタン）、`dialog/alchemy.xml:671` `<user1></user1> <!-- icon pathname -->`（アイコン経路）。
- 観測ラベル（併用）: `name` / `item name` / `starting value - compare to current`。→ scroll 最小値 [確定(XML)]、他はノード依存 [部分確定]

#### user2 — scroll 最大値（多数派）
- `prefabs/vertical_scroll.xml:15` `<!-- Maximum value that can be scrolled to -->`。
- `options/xcontrols_menu.xml:39` `<copy src="XControlsMenu" trait="user2"/> <!-- page number -->` — ページ番号。
- `main/magic_popup_menu.xml:319` `<user2>-1</user2> <!-- icon zoom -->` — アイコン拡大率。
- 他: `font to use for button text` / `1st column value` / `Date`。→ scroll 最大値 [確定(XML)]

#### user3 — scroll step（矢印クリック時の増分）
- `prefabs/vertical_scroll.xml:18` `<!-- ... scroll arrow is clicked on, this is how many items it will advance -->`。
- `container_menu.xml:2165` `<user3> Second Value </user3> <!-- 2nd column value -->` — 一覧の第 2 列。
- 他: `mode of menu: 0=skills,1=attributes,2=specialization`（chargen/skills_menu.xml:14）。→ scroll step [確定(XML)]
- **canon 更新（2026-12-10, v800）— `user3` は 2 つの無関係な母集団に割れる**:
  - **(A) scroll/slider タイル = step（system-wide の慣習）**: `vertical_scroll.xml:18`（scroll step）、`race_sex_menu.xml:188` `<user3> 1 </user3>`、`:638-643`（`race_template_slider_bar` の slider step `0.04`/`0.05`）＝ **XML 静値**で生きている。**RaceSex 固有ではなく scroll 系タイルの体系的な慣習**。`[確定(XML)]`
  - **(D) port は `user3` を「読んで加算する」形を保つ**（0 決め打ちで `<add trait="user3"/>` を削らない。後の改変に耐える）。
  - 補足: `race_template_slider` rect の user3 = 0（静的）、`race_template_slider_bar` の user5 = `parent().user3` = slider の user3 = 0。bar の step user3 は 0.04（生きている）。
  - **読み 3 サイトの値はすべて 0**（`:315`/`:422`=(B) の 0、`:644`=(A) slider の静値 0）。誤りは分類のみ（「3 サイトとも (B)」）。
  - **(B) item/template タイル**（`race_template_button`/`race_template_toggle`）: `user0 = clicked + user3`（`:315`/`:422`）の **"manual set value"** だが、**C++ が open/refresh で `user3 := 0` を書く**（`0x5C4630`=`race_template_toggle` タイル / `0x5C6EA0`/`0x5C8AF9`/`0x5C2B50`=item タイル。`user3 := -user0` と `:= INT_MIN` は同一基本ブロックで**死書込み**、実効 `0`）。→ **(B) では `user3` は実効 0 の死スロットで `user0 = clicked + user3` は `user0 = clicked` に縮退**。
  - → port は `user3` を「意味のある状態変数」として実装しない。(A)=静的な step、(B)=実効 0。`[確定(アドレス)]`（詳細 `tmp/re/v800_user3_persistence.md`）

#### user4 — scroll jump（バークリック時の増分）
- `prefabs/vertical_scroll.xml:19` `<!-- ... scroll bar is clicked on, this is how many items it will advance -->`。
- `container_menu.xml:2166` `<user4> Third Value </user4> <!-- 3rd column value -->`。
- `main/hud_info_menu.xml:15` `<user4> &false; </user4> <!-- true if telekenisis is active -->` — フラグ用途。
- 他: `current mode... 1=stats,2=inventory,3=magic,4=map`（menu 直下）。→ scroll jump [確定(XML)]

#### user5 — scroll 開始値
- `prefabs/vertical_scroll.xml:20` `<!-- The starting position of the scroll bar (set this only once) -->`。
- `main/hud_main_menu.xml:15` `<user5> 1 </user5> <!-- last mode... 1=stats, 2=inventory, 3=magic, 4=map -->` — 直前モード記憶。
- `container_menu.xml:2167` `<user5> Fourth Value </user5> <!-- 4th column value -->`。→ scroll 開始値 [確定(XML)]

#### user6 — scroll marker id
- `prefabs/vertical_scroll.xml:21` `<user6> -1 </user6> <!-- A unique ID so that the scroll marker can be dragged around -->`。
- `options/audio_menu.xml:122` `<user6> 2 </user6> <!-- scroll marker id -->`（audio は 2/4/6/8/10 と採番）。
- 他: `icon pathname`（container_menu.xml:2168）。→ marker id [確定(XML)]

#### user7 — scroll 現在値（読み専用）
- `prefabs/vertical_scroll.xml:22` `<!-- DO NOT SET - The current value of the scrollbar -->`（値は `child(vertical_scroll_marker)` の `_value_scrolled_to` から copy）。
- `book_menu.xml:366` `<!-- user7 = current value -->`。
- `container_menu.xml:581` `<copy src="cont_scroll_bar" trait="user7"/>` — 子が現在スクロール位置を読む。
- 他: `set by code - depth adjustment` / `alpha`。[確定(XML)] 設定 33 < 読み 158 と整合。

#### user8 — 可視 item 数 / slider 値の可視性
- `prefabs/vertical_scroll.xml:25` `<user8> 5 </user8> <!-- How many items are visible at once -->`。
- `prefabs/horizontal_scroll.xml:20` `<user8> &true; </user8> <!-- is text value field visible -->`。
- `chargen/skills_menu.xml:97` `<user8> 10 </user8> <!-- How many items are visible at once -->`。
- 他: `visibility of slider value`（options 系）。→ 可視 item 数 [確定(XML)]

#### user9 — manual step value / lines dragged
- `prefabs/vertical_scroll.xml:26` `<user9> 0 </user9> <!-- Manual step value (multiplied by step distance and added to scroll value) -->`。
- `prefabs/horizontal_scroll.xml:181` `<user9> 0 </user9> <!-- for dragging - lines dragged -->`。
- 別文脈: `book_menu.xml:24` `<user9> <copy src="book_background" trait="_pagenum"/> </user9> <!-- current page number (on left) -->`（BookMenu 専用）。→ manual step [確定(XML)]、他はノード依存 [部分確定]

### F5. 同じ index でもメニュー横断で意味が変わる実例（user0..user9 の「意味の束」）

major メニューのメニュー直下設定を並べると、同名 index が全く別の用途に割り当てられている:

| ファイル:行 | user0 | user1 | user2 | user3 |
|---|---|---|---|---|
| `main/stats_menu.xml:8,125-133` | 現在タブ | 名前 | 種族 | 星座 |
| `container_menu.xml:10-19` | 現在タブ | weapons ヘッダ位置 | apparel ヘッダ位置 | alchemy ヘッダ位置 |
| `main/inventory_menu.xml:9-18` | 現在タブ | weapons ヘッダ位置 | apparel ヘッダ位置 | alchemy ヘッダ位置 |
| `main/hud_main_menu.xml:11-15` | （無） | 2 | 1 | explore/menu モード |
| `main/magic_menu.xml:9-16` | 現在タブ | greater powers ヘッダ位置 | lesser powers ヘッダ位置 | spells ヘッダ位置 |
| `chargen/race_sex_menu.xml:12-13` | 表示中 pane | 可視 pane の item 数 | — | — |
| `options/controls_menu.xml:9-21` | ページ番号 | メニュー項目高+バッファ | 左スティック設定 | 右スティック設定 |

→ 同一 index は「型」ではなく「スロット」であり、意味は親ノード／メニューが決める。汎用 trait 名が `userN` である理由と整合 [確定(XML)]。

## 判定

- 判定1（canonical 束）: `user1`..`user9` は scroll prefab 由来の共通義（min/max/step/jump/start/marker-id/current/visible-count/manual-step）を持つ。PASS — F3 のコメント原文。
- 判定2（user0 の特殊性）: `user0` は scroll 束の外にあり、index/tab/文字列/状態の汎用スロット。PASS — F4。
- 判定3（横断的な意味差）: 同じ index がメニューごとに別義。PASS — F5 の表。
- 判定4（site 数）: 全 index の site 数は F2 のとおり。PASS — F1 のコマンド出力。
- 判定5（読み/設定の非対称）: `user7` は読み専用（読み 158 > 設定 33）、`user6` は設定主体。PASS — F2。

## 陰性対照

- 集約コピー除外の確認: `master_menu_file.txt`（`@#$%` 区切りの集約コピー）は **89 本中 63 本ぶん**を収録し、`user0`..`user9` の行を **2406** 行含む。一方、集約コピーを除いた `*.xml` 単体では **2733** 行。→ 集約コピーを除いても site は 0 に潰れず（2733 残存）、集約コピーは全 XML の部分集合（63/89）である。集約を混ぜても結論（分類）は変わらない。
- index 偏りの観測: 設定タグ数は `user0`=292 に対し `user7`=33、`user25`=1（F2 と全 index 集計）。→ 一様分布ではない＝「分類」に意味がある（全 index が機械的に同じ数なら分類不能。この偏りが陰性対照になる）。

## 未確認

- `user0`..`user9` の **全 2733 site を 1 行ずつ手で読んだわけではない**。分類は (a) 同一行の `<!-- -->` コメント、(b) scroll prefab の canonical 束、(c) 主要 12 メニューのメニュー直下設定、の 3 経路で代表を確定し、残りは多数決の傾向として扱った。網羅できていない site は F2 の site 数の差として残る（例: `book_menu.xml` の user7/user8/user9 は BookMenu 独自義、`dialog/*` の user1=icon pathname 系など）。
- trait id（0xFAE..0xFB7）と XML 名の対応は `tmp/re/trait_reg.txt` の RE 記録に依拠（XML 側は名だけを持ち、id はコード側）。XML から id を直接観測したわけではない。
- `user10`..`user25` の分類は本タスク対象外（一部の対照例のみ記載）。特に `user20`..`user23`（ボタン外見 / RGB）は button prefab で確認したが全 site は未分類。

## 来歴

- v797。入力: `tools/BSAFileExtractor/extracted/menus/`（89 XML ＋ master_menu_file.txt）、`tmp/re/v792_menu_cmd_clicked.md`、`tmp/re/trait_reg.txt`。
- 参照: `prefabs/vertical_scroll.xml` / `horizontal_scroll.xml` / `item_listing.xml` / `button_long.xml` / `button_no_background.xml`、`main/stats_menu.xml` / `container_menu.xml` / `inventory_menu.xml` / `hud_main_menu.xml` / `magic_menu.xml` / `map_menu.xml`、`chargen/race_sex_menu.xml` / `skills_menu.xml` / `class_menu.xml`、`options/*`、`dialog/*`、`lockpick_menu.xml`、`book_menu.xml`。
- git commit はしていない。`app/` `rust/` `tools/` は非編集。
