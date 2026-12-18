id: v702
title: v702 — Done 要素の定義と marker のクリップ（#234 ③）
claim: 判定語彙: [確定(XML)] / [部分確定] / [未確定]。根拠は ファイル:行 [XML]。
status: confirmed
kind: 確定
targets: 0x1200
evidence: 確定(XML), 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 7bb09f4d, status: hypothesis, text: "- 証拠（実測は `docs/evidence/234/`、APK `7bb09f4d`、1920x1200 / s=1.25）: `README_234_nostick.md`（Done marker = 106x37 device）。"}
値表: claims.tsv#38730-38730, targets.tsv

# v702 — Done 要素の定義と marker のクリップ（#234 ③）

- 対象チケット: **#234 ③**。Done の rect は 44 canvas だが marker 仕様は h=64 / y=15。はみ出しが正典か確認する。
- 対象アーティファクト（正典 XML、読むだけ）:
  - `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B / raw md5 `d367341334fa89101ba4fc077edb52fe` / 705 行 / CRLF）。
  - `tools/BSAFileExtractor/extracted/menus/prefabs/button_long.xml`。
- 証拠（実測は `docs/evidence/234/`、APK `7bb09f4d`、1920x1200 / s=1.25）: `README_234_nostick.md`（Done marker = 106x37 device）。
- 判定語彙: `[確定(XML)]` / `[部分確定]` / `[未確定]`。根拠は `ファイル:行 [XML]`。
- 関連既存裁定: `tmp/re/v686_button_feedback.md`（template 101 は無地＋marker）／`docs/evidence/234/README_234_nostick.md`（marker 実測）。

---

## 事実

### 1. Done は専用 rect（template 101 の行ではない）

`race_sex_menu.xml:211` の `race_button_done`（id=90）は **`<image>` で、`<include src="button_long.xml"/>`**:
- `race_sex_menu.xml:211-233`: `<image name="race_button_done">` `<include src="button_long.xml"/>` `<id> 90 </id>` / x=parent.w−me.w−30 / y=parent.h−me.h−20 / `<depth> 5 </depth>` / `<user0>`=text / `<user5> &false; </user5>`（1=Done, 2=Back）/ `<clicksound> 2 </clicksound>` / `<user20> &xbuttonb; </user20>` / `<xup> <ref src="race_window" trait="mouseover"/> </xup>`。
- **`clips` も `race_template_button_marker` も持たない**（Done ブロックに marker 子は 0）`[確定(XML)]`。

### 2. `button_long.xml`（Done の実体）

`prefabs/button_long.xml`:
- `<width> 177 </width>` / `<height> 44 </height>` / `<depth> 1 </depth>` / `<locus> &true; </locus>` / `<target> <copy src="me()" trait="user1"/> </target>`（user1=enabled）。
- `<filename>` = `user20`（look）依存: 1=button（`Menus\Shared\shared_button_long_off.dds`）／2-7=Xbox 画像。
- 子: `<image name="button_long_on">`（=`mouseover==1` のとき `shared_button_long_on.dds` を重ねる hover 画像、width176/height51）＋ `<text name="cont_button_exit_text">`（center、font=user2、rgb 117/59/33）。
- → **Done の hover 視覚は `button_long_on`（テクスチャ差し替え）**であり、塗り quad でも marker でもない `[確定(XML)]`。

### 3. 行（template 101）の marker 幾何

`race_sex_menu.xml:296`（`race_template_button_layout`）: `<height> 93 </height>` / `<alpha> 0 </alpha>`（無地）/ `<clips> &true; </clips>`。
`race_sex_menu.xml:360`（`race_template_button_marker`）: `<filename> Menus\dialog\dialog_selection_full.dds </filename>` / `<alpha>`=`255 × parent().mouseover` / `<width>`=`min(sibling(race_template_button_text).width + 30, 85)` / `<height> 64 </height>` / `<x>`=中央 / `<y> 15 </y>` / `<depth> 1 </depth>`。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| Done は通常の行（93）か専用 rect か | **専用 rect**（`button_long.xml`＝177x44、`race_template_button_layout` ではない） | `race_sex_menu.xml:211`＋`button_long.xml` | `[確定(XML)]` |
| 原作の Done に marker はあるか | **無い**（Done 要素に `race_template_button_marker` 子が 0。hover は `button_long_on` テクスチャ） | `race_sex_menu.xml:211-233`＋`button_long.xml` の子 | `[確定(XML)]` |
| marker が行 rect でクリップされるか | **される**（template 101 `clips=&true;`＝93 行 rect で clip）。**ただし行 marker は y15+h64=79 ≤ 93 で clip は実際には発動しない** | `race_sex_menu.xml:296,360`＋算術 | `[確定(XML)]` |
| Done の marker 幾何が行用と同一か別か | 原作 Done に marker は無い。**port が行用幾何（h64/y15）を流用** → 44 の Done で y15+64=79 が **35 canvas はみ出す** → port の clip（`ui_button.cpp:152-156` `h=Done高−15=29 canvas`）は **port stopgap** | `ui_button.cpp`＋`README_234_nostick.md` | `[確定(XML)+code]` |

- **算術**（python 検算）:
  - 行（93, s=1.25→116.25 device）: marker y=15→18.75, h=64→80, 下端=98.75 ≤ 116.25 → **clip 不発**。
  - Done（44, s=1.25→55 device）: 行用幾何なら下端=18.75+80=98.75 > 55 → **35 canvas(43.75 device) はみ出し**。port clip 後 h=55−18.75=**36.25 device**（実測 bbox 高 **37**、`x[586..691] y[1001..1037]`）。

---

## 陰性対照

- **行（93）の marker と Done の marker は見え方が変わる**（`[確定(XML)+観測]`）: 行は y15+h64=79≤93 で clip 不発（フル 106x80 device）、Done は port clip で 106x**37** device。→ 同じ `race_template_button_marker` を使っても、行は非クリップ・Done はクリップされる。**数値の差 = 高さ 80 vs 37 device**。
- **原作 Done の hover は marker ではない**（`[確定(XML)]`）: Done の hover は `button_long_on`（`shared_button_long_on.dds` を重ねる）で、template 101 の `race_template_button_marker`（`dialog_selection_full.dds`）とは別ファイル・別要素。→ 「Done に marker が出る」は port の逸脱 `[確定(XML)]`。

---

## 未確定

- `button_long.xml` の `button_long_on`（hover 画像）の **crop/UV と表示条件**（`mouseover==1 && user1 && (_is_xbox || ...)`）の全分岐は本裁定で踏んでいない（本裁定は marker の有無まで）。
- Corruption/legacy: 他の専用ボタン（`button_short.xml` 等）が marker を持つかは未確認（本裁定は Done のみ）。

## 含意（#234 ③）

- **Unit A（clip 節 `ui_button.cpp:152-156`）は port stopgap**。原作は Done に marker を持たないので、canon に忠実なのは「**Done に marker を付けない**」であり、clip は port が Done に marker を足した逸脱を 44 矩形内に収めるための後始末。
- `mouseover` は位置ベース（v690）、`clicksound` は Done で `2`。
- v702 の答えは単純な「clip 有り/無し」ではなく **「原作 Done に marker 無し＝clip は port 発明」**。Unit A を残すなら「Done の port-marker を 44 内に収める stopgap」と明記、外すなら「Done に marker を付けない（canon）」に寄せるのが整合的。

## 来歴

- 2026-12-07 起票。文書（XML）突き合わせのみ（EXE/Ghidra 不使用）。証拠は `docs/evidence/234/README_234_nostick.md`（実測 106x37）を参照。
- 引用: `race_sex_menu.xml:211-233`（Done）／同 `:296`（template 101 rect）、`:360`（marker）／`prefabs/button_long.xml`（07 種）／`app/src/main/cpp/ui/ui_button.cpp:136-162,269-272`。
