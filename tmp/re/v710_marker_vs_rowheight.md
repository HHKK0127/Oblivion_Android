id: v710
title: v710 — 押下 marker の寸法 vs 行高 93 / Done 44（t#228）
claim: 判定語彙: [確定(コード)] / [確定(XML)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: none
evidence: 確定(XML), 確定, 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 725b5f20, status: hypothesis, text: "- **含意（t#228）**: marker は 93 行用（h=64,y=15）。Done は 44 行で**高さが足りず clamp（実効 29 canvas）**になるのが port の stopgap（`ui_button.cpp:155`）。Done は原作では `button_long`（marker 対象外）＝`v705`。→ **Done から marker を外す（`725b5f20` 済）**が正しく、clamp 節は他短ボタン用の保険。"}
  - {target: 72653076, status: hypothesis, text: "- 効くチケット: **t#228**・**#234 ③**。証拠 `docs/evidence/234/09-14`（保全済 `72653076`）。"}
値表: claims.tsv#38784-38785, targets.tsv

# v710 — 押下 marker の寸法 vs 行高 93 / Done 44（t#228）

- 対象チケット: **t#228**（Done marker）・**#234 ③**。前バッチ 3-2。
- 根拠: `[code]`（`ui_button.cpp:130-165`）・`[XML]`（`race_sex_menu.xml` template 101＝行高 93、Done 44）・実測（`#225` の `docs/evidence/234/17 vs 20`＝tab 行 marker）。
- 判定語彙: `[確定(コード)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. marker の幾何（`[確定(コード)]`）

`ui_button.cpp:143-157`（race_template_button_marker = `dialog_selection_full.dds`）:
- 幅 `w = min(textWidth + 30, 85) canvas`・高さ `h = 64 canvas`・`y = 15 canvas`（行の上端基準）。
- **クランプ**: `if (markerTop + h > btnSize.y) h = max(0, btnSize.y − markerTop)`（`markerTop = 15×scale`）＝ ボタン高が 79 canvas 未満なら切り詰め。
- `uMax = 1053/2048`（`kMarkerU1`、painted 左半分だけ）。

### 2. 実測寸法（`#225` の tab 行 marker）`[部分確定]`

- `docs/evidence/234/17_chargen_main.png`（無押下）vs `20_tab_down_hold.png`（tab DOWN 保持）の差分 = **小領域 x[384..490] y[263..342] = 107×80 device**（#225 実測、s=1.25）。
- device→canvas: 107/1.25 = **85.6** × 80/1.25 = **64** → §1 の `w≤85`・`h=64` と一致。
- 注: 本バッチの `docs/evidence/234/11_face_random_downhold.png`（Face Random）は**制御されていない**（`10_face_page` との差が全画面＝別状態、`11` vs `12` の差は上端 y2..74 の微小差のみ）。→ **Face 行の marker は 09-14 では切り出せない**。寸法は #225 の tab 行（同 template 101）で代用。

### 3. 行高との比較（`[確定(XML)]`）

| 対象 | 行高 | marker 高 64 | 15+64=79 | 判定 |
|---|---|---|---|---|
| chargen 行（template 101） | **93 canvas** | 64 | 79 ≤ 93 | **収まる**（余白 14 canvas = 17.5 device @s=1.25） |
| Done（button_long） | **44 canvas** | 64 | 79 > 44 | **収まらない** → clamp で `h = 44−15 = 29 canvas`（44 の 66%） |

- 比率: 行 93 に対し marker 高 64 = **68.8%**。Done 44 に対し本来 64 = **145%**（溢れる）→ clamp 後 29 = **66%**（切詰め）。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| marker 実寸 | **≈85.6×64 canvas**（device 107×80 @s=1.25） | §1/§2 | `[部分確定]` |
| 「行 93 で足りる」 | **足りる**（15+64=79 ≤ 93、余白 14 canvas） | §3 | `[確定]` |
| 「Done 44 で足りない」 | **足りない**（15+64=79 > 44 → clamp 29 canvas） | §3 | `[確定]` |
| 09-14 で marker 計測 | **不可**（制御されていない） | §2 | `[確定(実行)]` |

- **含意（t#228）**: marker は 93 行用（h=64,y=15）。Done は 44 行で**高さが足りず clamp（実効 29 canvas）**になるのが port の stopgap（`ui_button.cpp:155`）。Done は原作では `button_long`（marker 対象外）＝`v705`。→ **Done から marker を外す（`725b5f20` 済）**が正しく、clamp 節は他短ボタン用の保険。

## 陰性対照

- **NC-1（行 93 は収まる）**: 79 ≤ 93。clamp 不発 `[確定]`。
- **NC-2（Done 44 は収まらない）**: 79 > 44 → clamp `h=29` `[確定]`。
- **NC-3（marker 幅は行テキスト依存）**: `w=min(textWidth+30,85)`。短いテキスト（Random）で 85 未満になりうる `[確定(コード)]`。

## 未確定

- **Face 行（Random/Reset）marker の実測 bbox**（09-14 が制御されていないため）。要: 同一状態で押下のみ変えた再撮影。
- marker 幅の実測（Face 行の textWidth）。

## 来歴

- 2026-12-07 起票（前バッチ 3-2）。`ui_button.cpp` ＋ `#225` 実測（17 vs 20）＋ template 101/Done 44。09-14 は全画面差分のため marker 抽出に使えず（nc）。
- 効くチケット: **t#228**・**#234 ③**。証拠 `docs/evidence/234/09-14`（保全済 `72653076`）。
