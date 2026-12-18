id: v705
title: v705 — button 系テンプレの hover 機構の全列挙（#234 ③ / #225）
claim: 判定語彙: [確定(XML)] / [部分確定] / [未確定]。根拠は ファイル:行 [XML]。
status: confirmed
kind: 確定
targets: none
evidence: 確定(XML), 部分確定, 未確定
created: 2026-12-07
split: none
claims: []

# v705 — button 系テンプレの hover 機構の全列挙（#234 ③ / #225）

- 対象チケット: **#234 ③**。marker を使うテンプレと、専用 include でテクスチャ hover を持つテンプレが混在しているかを確定し、port が「marker を付けるべき要素」を切り分ける。
- 対象アーティファクト（正典 XML、読むだけ）:
  - `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B / raw md5 `d367341334fa89101ba4fc077edb52fe` / 705 行 / CRLF）。
  - `tools/BSAFileExtractor/extracted/menus/prefabs/button_{long,short,xtralong,floating,floating_2,floating_3,no_background}.xml`。
  - 実アセット: `app/src/main/assets/textures/ui/menus/*button_long*`（PNG ヘッダ）。
- 判定語彙: `[確定(XML)]` / `[部分確定]` / `[未確定]`。根拠は `ファイル:行 [XML]`。
- 関連既存裁定: `tmp/re/v702_done_rect_marker_clip.md`（Done は `button_long.xml`）／`v686_button_feedback.md`（template 101 は無地＋marker）。

---

## 事実

### 1. `race_sex_menu.xml` の template 一覧と hover 機構

| template | 行 | id | hover の実体 | 種別 | `clips` |
|---|---:|---:|---|---|---|
| `race_template_pane` | 247 | 100 | — | — | L274 ✓ |
| `race_template_button` | 295 | 101 | `image race_template_button_marker` = `Menus\dialog\dialog_selection_full.dds`（alpha=`255×parent().mouseover`） | **marker** | L310 ✓ |
| `race_template_toggle` | 401 | 102 | `image race_template_toggle_marker` = `dialog_selection_full.dds` | **marker** | L414 ✓ |
| `race_template_slider` | 562 | 103 | `image race_template_slider_marker` = `dialog_selection_full.dds` | **marker** | L575 ✓ |
| `race_template_text` | 685 | 104 | —（text） | なし | L700 ✓ |

- `race_button_done`（L211・id90）は **template ではなく `<image>`＋`<include src="button_long.xml"/>`**（`race_sex_menu.xml:212`）。**`button_long.xml` を使う要素は Done の 1 つのみ** `[確定(XML)]`。
- marker 3 種（button/toggle/slider）はすべて **`dialog_selection_full.dds`**（同一テクスチャ）。

### 2. `prefabs/button_*.xml` の hover 機構

| prefab | hover の実体 | 種別 |
|---|---|---|
| `button_long.xml` | `image button_long_on`（visible=`mouseover==1 && user1`）→ `Menus\Shared\shared_button_long_on.dds`（`_filename_1`） | **texture `*_on`** |
| `button_short.xml` | `image button_short_on`（mouseover）→ `*_on.dds` | **texture `*_on`** |
| `button_xtralong.xml` | `image button_xtralong_on`（mouseover）→ `*_on.dds` | **texture `*_on`** |
| `button_floating.xml` | `image button_floating`（visible=`mouseover==1`）→ `Menus\Dialog\dialog_selection_full.dds`（width=parent.w, height=64） | **marker**（`dialog_selection_full`） |
| `button_no_background.xml` | `image button_no_background_icon`（mouseover 無し・アイコンのみ） | **なし** |

- → **機構は 3 種に分かれる**: **marker（`dialog_selection_full.dds`）** = race_sex の 101/102/103＋`button_floating` ／ **texture `*_on`（`shared_button_*_on.dds`）** = `button_long`/`button_short`/`button_xtralong` ／ **なし** = `button_no_background` `[確定(XML)]`。

### 3. `button_long_on` の実体（Done の hover）

`prefabs/button_long.xml:57` `image button_long_on`:
- visible: `parent().mouseover == 1` AND `parent().user1`（enabled）（非 xbox）。
- filename: `_filename_` + (xbox?1:0) → 非 xbox は `_filename_1` = **`Menus\Shared\shared_button_long_on.dds`**。
- width=`176`（非 xbox）/ height=`51`（非 xbox）、`x=0`、`y`=xbox のみ、`cropx`= 非 xbox は `_cropx_`（動的 trait）。
- alpha: 非 xbox かつ enabled で `128 + 127 = 255`。
- アセット実寸（PNG ヘッダ）: **`shared__shared_button_long_on.png` = 256x64**（`shared__shared_button_long_off.png` も 256x64）。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| marker 系と texture-hover 系は混在しているか | **混在**。marker=101/102/103/`button_floating`、texture=`button_long`/`button_short`/`button_xtralong`、なし=`button_no_background` | §1/§2 | `[確定(XML)]` |
| `button_long.xml` を使う要素 | **Done（`race_button_done`）のみ** | `race_sex_menu.xml:212` | `[確定(XML)]` |
| 各 template が `clips` を持つか | race_sex の top-level template 5 種はすべて `clips=&true;`（L274/310/414/575/700）。**Done（`<image>`）は `clips` を持たない** | §1 | `[確定(XML)]` |
| Done の hover は何か | **`button_long_on`（`shared_button_long_on.dds` 256x64、176x51 で描画）**。marker ではない | §3 | `[確定(XML)]`（crop は [部分確定]） |

---

## 陰性対照

- **marker（101）と Done（texture）は機構が違う**（`[確定(XML)]`、数値）:
  - 101 の hover = `race_template_button_marker`（`dialog_selection_full.dds`、実描画 x[0..1050]y[0..62]＝1051x63、`alpha=255×mouseover`）。
  - Done の hover = `button_long_on`（`shared_button_long_on.dds` 256x64、描画 **176x51**）。
  - → **別テクスチャ・別寸法・別要素**（marker は `alpha` 式、Done は `visible` 式）。「Done に marker が出る」は port の逸脱 `[確定(XML)]`。
- **`button_floating` は `dialog_selection_full.dds` を使うが marker 系**（テンプレ 101 と同じ `dialog_selection_full.dds`）。→ 「dialog_selection を使う = marker 系」は成立するが、「短いボタン = texture」ではない（`button_floating` は height64 で `dialog_selection_full`、`button_long` は height44 で `_on`）。機構は**ファイル名ではなくテンプレ/要素で決まる** `[確定(XML)]`。

---

## 含意（#234 ③ / #225）

- **port が marker を付けるべきは marker 系（101/102/103）のみ**。Done（`button_long.xml`）は **`button_long_on` の texture hover** にすべき（v702 の結論と一致）。
- Unit A（clip 節 `ui_button.cpp:152-156`）は **Done 以外の短いボタンが出たときの保険**として残す（行は 79≤93 で不発）。ただし **Done に marker を付けるのは canon 逸脱**。
- ③ の受入に「**Done に marker が無い**」「**Done の hover が `button_long_on`（`shared_button_long_on.dds` 256x64→176x51）**」を追加。
- `#225`（タブ DOWN→UP）は v701 で前提裏付け済み。

## 未確定

- `button_long_on` の **`cropx`/`cropy` の実値**（非 xbox は `_cropx_` 動的 trait で XML からは決まらない。DDS 256x64 を 176x51 で描く際の UV は実行時）。→ 実機/EXE で `_cropx_` を取るか、256x64 の全描画で近似する。
- `button_floating_2.xml` / `button_floating_3.xml` の hover（本裁定は `_floating` のみ確認）。

## 来歴

- 2026-12-07 起票。文書（XML）突き合わせのみ（EXE/Ghidra 不使用）。`race_sex_menu.xml` の template/`clips`/marker と `prefabs/button_*.xml` を grep、アセットは PNG ヘッダ。
- 引用: `race_sex_menu.xml:212,295,310,360,401,414,529,562,575,650,685,700`／`prefabs/button_long.xml:57-110`、`button_short.xml:59`、`button_xtralong.xml:56`、`button_floating.xml:15-31`、`button_no_background.xml:21`。
