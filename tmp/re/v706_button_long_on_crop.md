id: v706
title: v706 — `button_long_on` の crop と `button_floating_2/3` の hover 機構（#234 ③）
claim: 判定語彙: [確定(XML)] / [確定(命令)] / [確定(観測)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: none
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 0x63, status: hypothesis, text: "| 描画先/寸法 | **176x51 canvas**（s=1.25 → 220x63.75 device）、Done の原点に重ね、**clip しない**（Done 44 を 7 canvas 超える） | §2/§3 | `[確定(XML)]` |"}
  - {target: 0x63, status: hypothesis, text: "- Done の hover は **`shared_button_long_on.png`（256x64）を crop (0,0,176,51)・UV uMax=0.6875/vMax=0.796875 で、Done 原点に 176x51 canvas（=220x63.75 device）で描く。clip しない**。"}
値表: claims.tsv#38740-38741, targets.tsv

# v706 — `button_long_on` の crop と `button_floating_2/3` の hover 機構（#234 ③）

- 対象チケット: **#234 ③**。Done の hover を `button_long_on`（`shared_button_long_on.dds`）へ変える前提として、crop（source rect）を確定する。
- 対象アーティファクト:
  - `tools/BSAFileExtractor/extracted/menus/prefabs/button_long.xml`（正典 XML）。
  - `tools/BSAFileExtractor/extracted/menus/prefabs/button_floating_2.xml` / `button_floating_3.xml`。
  - 実アセット: `app/src/main/assets/textures/ui/menus/shared__shared_button_long_{on,off}.png`。
  - EXE entity 登録: `docs/Oblivion_decompiled.c:295383-295403`（`FUN_0058a0a0`）。
- 判定語彙: `[確定(XML)]` / `[確定(命令)]` / `[確定(観測)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. `&xbuttonb;` の値 = 1（EXE entity 登録）

`docs/Oblivion_decompiled.c:295383-295403` の `FUN_0058a0a0(name, value)`（entity→値の登録、`:295319`）:
- `&xenon;`=1 / `&xbox;`=1 / `&xboxhint;`=1
- `&xbuttona;`=1 / `&xbuttonb;`=1 / `&xbuttonx;`=1 / `&xbuttony;`=1 / `&xbuttonlt;`=1 / `&xbuttonrt;`=1 / `&xbuttonlb;`=1 / `&xbuttonrb;`=1 / `&xbuttonls;`=1 / `&xbuttonrs;`=1
- → **`&xbuttonb;` = 1** `[確定(命令)]`。Done（`race_sex_menu.xml:234 <user20> &xbuttonb; </user20>`）は **user20 = 1**。

### 2. `_is_xbox` と filename の分岐

`button_long.xml:52-55` `<_is_xbox>` = `user20 > 1`。user20=1 なので **`_is_xbox` = false**（PC パス）`[確定(XML)]`。
- filename（`:74-79`）: `copy 1` → (xbox なら `+1`) → `_filename_<N>`。PC は N=1 → **`_filename_1` = `Menus\Shared\shared_button_long_on.dds`**（`:122`）`[確定(XML)]`。
- width/height（`:88-103`）: PC は **176 x 51**（xbox は 64x64 加算）`[確定(XML)]`。

### 3. cropx の解決（PC パス）

`button_long.xml:80-87`:
```
<cropx>
  <copy src="parent()" trait="user20"/>   ; acc = user20 = 1
  <sub> &xbuttona; </sub>                 ; [onlyif xbox]
  <add> 2 </add>                          ; [onlyif xbox]
  <onlyif> &xbox; </onlyif>
  <max> 1 </max>                          ; acc = max(acc, 1) = 1
  <copy src="me()" trait="_cropx_"/>      ; acc = _cropx_<1>
</cropx>
```
- **cropx = `_cropx_1` = 0**（`:124 <_cropx_1> 0 </_cropx_1>`）`[確定(XML)]`。
- `<cropy>` は button_long.xml に**存在しない** → **cropy = 0**（既定）`[確定(XML)]`。
- → **source rect = (cropx=0, cropy=0, width=176, height=51)**（256x64 テクスチャの左上）。

### 4. 実描画域（裏取り）

- `shared__shared_button_long_on.png` = **256x64**、alpha>16 の描画域 = **x[0..173] y[0..45]（174x46）** `[確定(観測)]`（自前 PNG デコード）。
- `shared__shared_button_long_off.png` = 256x64、描画域 = x[0..174] y[0..40]（175x41）。
- → **cropx=0 / cropy=0 が正しい**（アートが左上原点から始まる）。crop (0,0,176,51) はアート（174x46）を 2px 程の余白付きで含む。

### 5. `button_floating_2.xml` / `button_floating_3.xml` の hover

- `button_floating_2.xml:27-35`: `<image name="button_floating">` visible=`mouseover==1`、filename=**`Menus\Dialog\dialog_selection_full.dds`**、height=64。
- `button_floating_3.xml:28-35`: 同様に **`dialog_selection_full.dds`**、height=64。
- → **両方とも marker 系**（`button_floating` と同一の `dialog_selection_full.dds`）`[確定(XML)]`。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| `button_long_on` の crop | **cropx=0 / cropy=0 / src 176x51**（256x64 の左上） | §1-§4 | `[確定(XML)+観測]` |
| Done の user20 | **1**（`&xbuttonb;`=1、`_is_xbox`=false） | `Oblivion_decompiled.c:295395` | `[確定(命令)]` |
| 描画先/寸法 | **176x51 canvas**（s=1.25 → 220x63.75 device）、Done の原点に重ね、**clip しない**（Done 44 を 7 canvas 超える） | §2/§3 | `[確定(XML)]` |
| `button_floating_2/3` の hover | **marker 系（`dialog_selection_full.dds`）** | §5 | `[確定(XML)]` |

- **UV（port 実装用）**: u∈[0, 176/256 = 0.6875]、v∈[0, 51/64 = 0.796875]。`drawTexturedQuad` の uMax/vMax に相当。

## 陰性対照

- **marker 系（`button_floating`）と Done（`button_long_on`）はファイルが違う**（`[確定(XML)+観測]`）: `button_floating` = `dialog_selection_full.dds`（実描画 1051x63、`alpha=255×mouseover`）／Done = `shared_button_long_on.dds`（256x64、描画域 174x46、`visible=mouseover`）。→ 別テクスチャ・別駆動。
- **cropx が 0 でないと破綻する**: もし cropx=128（`_cropx_2`）なら src x[128..304] は 256 幅を超える。実描画域が x[0..173] である事実と整合しない → cropx=0 の裏付け `[確定(観測)]`。

## 未確定

- Xbox パス（`_is_xbox`=true）の cropx（`all_xbox_buttons.dds` の `_cropx_<user20>`）は本裁定の対象外（PC のみ確定）。
- `button_long_on` の y は `<onlyif src="parent()" trait="_is_xbox"/>` なので PC は y=0（既定）。x=0 固定。

## 含意（#234 ③ / Done 実装）

- Done の hover は **`shared_button_long_on.png`（256x64）を crop (0,0,176,51)・UV uMax=0.6875/vMax=0.796875 で、Done 原点に 176x51 canvas（=220x63.75 device）で描く。clip しない**。
- marker 経路（101/102/103/`button_floating`）は従来どおり。**clip 節は marker 経路のみ**に適用し、hover テクスチャは無クリップ（v702 の指示と一致）。

## 来歴

- 2026-12-07 起票。文書（XML）＋ EXE entity 登録（`docs/Oblivion_decompiled.c`）＋ 実アセット（PNG デコード）の突き合わせ。EXE 逆アセンブル/Ghidra は不使用（entity 登録は逆コンパイルの `FUN_0058a0a0` 呼出列）。
- 引用: `button_long.xml:52-55,74-79,80-87,88-103,122-132`／`button_floating_2.xml:27-35`／`button_floating_3.xml:28-35`／`Oblivion_decompiled.c:295319,295383-295403`／`race_sex_menu.xml:234`。
