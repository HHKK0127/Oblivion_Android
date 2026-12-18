id: v712
title: v712 — スクロール入力の意味論（ホイール／クリック／ドラッグ）
claim: 判定語彙: [確定(XML)] / [確定(命令)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0xA6E573, 0xA6B874, 0xA6E583
evidence: 確定(命令), 確定(データ), 確定(XML), 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 0xA6B874, status: hypothesis, text: "- 文字列: `ScrollSpeed:Menu`（`.rdata 0xA6B874`、1 件・**直接参照 0**）＝ INI/設定キー（メニューのスクロール速度）。`ITMScrollUp`/`ITMScrollDown`（`.rdata 0xA6E573/0xA6E583`）は**インベントリのスクロール animation 名**（別物）。"}
  - {target: 0xA6E573, status: hypothesis, text: "- **NC-3（ホイール≠インベントリ）**: `ITMScrollUp/Down` は item スクロール animation（`.rdata 0xA6E573`）。メニューの `user9` とは別経路 `[確定(データ)]`。"}
値表: claims.tsv#38788-38789, targets.tsv

# v712 — スクロール入力の意味論（ホイール／クリック／ドラッグ）

- 対象チケット: **t#227/#217 系（chargen/汎用メニューの scroll）**、V-652-3。`#234` ⑤・`v695` とは別レーン（コード不接触）。
- 根拠: XML prefab `tools/BSAFileExtractor/extracted/menus/prefabs/vertical_scroll.xml`（`[XML]`）＋ capstone（`D:\re\v712_probe1.py`〜`probe4.py`、EXIT=0、`out\v712_probe{1..4}.txt`）`[capstone]`。
- 判定語彙: `[確定(XML)]` / `[確定(命令)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. prefab が定義するスクロール入力（`[確定(XML)]`）

`vertical_scroll.xml`（親メニューが `include`）:

| trait | 既定 | 意味 |
|---|---|---|
| `user1` | 1 | 最小値（通常 0） |
| `user2` | 100 | 最大値（= 項目数 − 可視数） |
| `user3` | 1 | **矢印クリックの前進量（items）** |
| `user4` | 10 | **バー（side）クリックの前進量（items）** |
| `user5` | 0 | 初期位置 |
| `user6` | -1 | **マーカーをドラッグするための一意 ID** |
| `user7` | copy(marker `_value_scrolled_to`) | 現在値（DO NOT SET） |
| `user8` | 5 | 可視数 |
| `user9` | 0 | **手動 step（×step distance）**＝ホイール相当 |
| `user10` | — | reserved |

- `<visible>` = `(user2 + user8) > user8`（＝ `user2>0`）→ スクロール可能なときだけバー表示。
- `_scrollable_range` = `max(user2 − user1, 0)`。
- マーカー `y` = `(parent.height − me.height) × (_value_scrolled_to − user1) / _scrollable_range`。
- `_value_scrolled_to` = `(bottom.clicked − top.clicked)×user3` ＋ `(bottomside.clicked − topside.clicked)×user4` ＋ `(me.user9 + me.user10)×user3` ＋ `parent.user5` ＋ `parent.user10` を **`[0, user2−user1]` にクランプ**（`<min>user2−user1</min>`＋`<max>0</max>`）。
- マーカー `user8` = `(parent.height − me.height) / _scrollable_range`（**ドラッグ間隔**）、`user10` = `copy parent().user9`。
- 要素（`vertical_scroll_top`/`_bottom` 矢印、`_topside`/`_bottomside` バー両側、`_marker`）は全て **`<target>true</target>`**（クリック/ドラッグ受付）。

### 2. 入力の種別（`[確定(XML)]`）

- **ホイール** = `user9` に加算（×`user3`）→ **行数（items）単位**。
- **矢印クリック** = ±`user3`（items）。**バー両側クリック** = ±`user4`。
- **マーカードラッグ** = `user6`（一意 ID）＋ マーカー `user8`（ドラッグ間隔）で移動 → **原作もドラッグ対応**。
- 値は全て **items（行）** で、行の描画原点は items×行高 → **行単位に量子化**。
- 慣性・速度項は式に**無い**（`[確定(XML)(negative)]`）。

### 3. ホイール量の外部根拠（`[部分確定]`）

- 文字列: `ScrollSpeed:Menu`（`.rdata 0xA6B874`、1 件・**直接参照 0**）＝ INI/設定キー（メニューのスクロール速度）。`ITMScrollUp`/`ITMScrollDown`（`.rdata 0xA6E573/0xA6E583`）は**インベントリのスクロール animation 名**（別物）。
- `ScrollSpeed:Menu` は名前解決で読まれる（即値参照 0）ため、ホイール 1 ノッチの実量は**原典未計測（V-652-3 のまま）**。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| ホイール 1 ノッチ | `user9` 加算 → **×user3 items = 行単位**。実量は未計測 | §1/§3 | `[部分確定]` |
| スクロールバー自体がドラッグ可能か | **可能**（`user6`「ドラッグ用 ID」＋マーカー `user8` ドラッグ間隔） | §1 | `[確定(XML)]` |
| 行単位か画素連続か | **行単位（items 量子化）**。描画原点 = items×行高 | §1/§2 | `[確定(XML)]` |
| 上下端クランプ | **あり**：`[0, user2−user1]`（`min`+`max`） | §1 | `[確定(XML)]` |
| 慣性 | **無し**（速度/減衰項なし） | §1 | `[確定(XML)(negative)]` |
| 「ドラッグは port の発明」 | **[確定負]** 原作 prefab がドラッグを定義（`user6`/`user8`） | §1 | `[確定(XML)]` |

- **含意**: port のドラッグ実装は**原作にある**（発明ではない）。原典がホイールを持つのも事実だが、行単位クランプ付きの同一 `_value_scrolled_to` に集約される。ホイール実量（V-652-3）だけが残る。

## 陰性対照

- **NC-1（収まるページでは動かない）**: `<visible>` = `user2>0`。`user2=0`（項目数 ≤ 可視数、例: Main）ならバー/マーカーは非表示＝スクロール不能 `[確定(XML)]`。
- **NC-2（クランプ）**: 式末尾の `min(user2−user1)`→`max(0)`。上端で 0、下端で `user2−user1` に張り付く `[確定(XML)]`。
- **NC-3（ホイール≠インベントリ）**: `ITMScrollUp/Down` は item スクロール animation（`.rdata 0xA6E573`）。メニューの `user9` とは別経路 `[確定(データ)]`。

## 未確定

- **ホイール 1 ノッチの実量（V-652-3）**: `ScrollSpeed:Menu`（ini キー）の値と、エンジンが `user9` へ書く量。文字列は直接参照 0（名前解決）で、入力経路は本便で追えず（probe 4 本）。
- **エンジンがホイールをどの関数で `user9` に落とすか**。
- マーカードラッグの捕捉関数（`user6` ID の消費者）。

## 来歴

- 2026-12-07 起票。prefab `[XML]` 読み＋capstone probe 4 本（v712_probe1〜4、EXIT=0）。wheel は `ScrollSpeed:Menu`/`user9` までで実量は [未確定]。
- 効くチケット: chargen/汎用メニューの scroll（t#227 系）・V-652-3。「drag は port 発明」の前提を [確定負] で訂正。
