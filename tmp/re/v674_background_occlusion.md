id: v674
title: v674: race_background の上に不透明塗りが載るか — Z 順と塗りの有無
claim: 注: port の drawGenericBackground() は border を **44 device px 固定**で描く（ui_draw_helper.cpp:444 kGenericBorder=44.0f）。原作は 44 canvas px なので s=0.5 では 22 device px が正寸。
status: confirmed
kind: 確定
targets: 0xfa4, 0xfab, 0x1200, 0x279, 0x100, 0x1000, 0x370, 0x480, 0x558, 0x588d90, 0x58b2f0, 0xfa6
evidence: 部分確定
created: 2026-12-04
split: none
claims:
  - {target: 966f4146, status: hypothesis, text: "- 前提更新: port は `966f4146`（#229）で `generic_background.xml` 相当の 9 スライスを `RaceSexPanel::render()` 先頭に描き、パネル背景を透明化済み。旧 v673 の「Panel の不透明背景 `(62,62,73)`」はもう無い。"}
  - {target: 0x1000, status: hypothesis, text: "| `race_player_grab` | rect | L36 | 1 | 800x1000, x=650 | 無地 |"}
  - {target: 0x3, status: hypothesis, text: "| `race_name_separator` | image | L134 | 3 | `stat_border_horizontal_1.dds` 400x3 | 画像 |"}
  - {target: 0x558, status: hypothesis, text: "| `race_window` | rect（id 1） | L148 | 8 | `x=30`（bg 相対）, `y=85`, 500x558, `clipwindow=true` | **filename / red-green-blue / alpha 属性なし** |"}
  - {target: 0x480, status: hypothesis, text: "`#231` の実機 surface 960x480 / `layoutScale = min(960/1280, 480/960) = 0.5`。`race_sex_panel.cpp:590 layoutScale()` / `:598 canvasOriginX/Y` / `:696 backgroundRectDevice()` / `:608 panelOriginX/Y` の規約どおり検算（暗算せず python）。"}
  - {target: 0x279, status: hypothesis, text: "- `race_window`（250x279）は `race_background` 内側（280x370）に**完全に含まれる**（X 右端 460 < 475、Y 下端 376.5 < 425）。重なりは `race_window` 全面 = 250x279 = **69750 px²**（半開区間 `[210,460) x [97.5,376.5)`）。"}
  - {target: 0xfe6, status: hypothesis, text: "- XML に `<filename>`（trait `0xfe6`）・`<red>/<green>/<blue>`（`0xfcc/0xfcd/0xfce`）・`<alpha>`（`0xfa7`）が無い。内容は `clipwindow` と子の scroll bar のみ。"}
  - {target: 0xfa4, status: hypothesis, text: "- `clipwindow` は trait トークン **`0xfa4`**（`docs/RE_EXE_REPORT.md` §3.2 L55、`Oblivion_decompiled.c:295510 FUN_0058a0a0(\"clipwindow\",0xfa4)`）。`FUN_0058b2f0`（0x58b2f0）が `0xfa4` を読み、値が既定値 `_DAT_00a379b4` と等しいときフラグ `0x100` を立てる（`:295796-295799`）。これは**矩形クリップ用のフラグ**で、幾何や色を作らない。→ clipwindow は「クリップ専用」。"}
  - {target: 0xfab, status: hypothesis, text: "- `depth` = trait `0xfab`（`docs/RE_EXE_REPORT.md` §3.2 L58）。§32.0 L4049「値が大きいほど手前」。"}
  - {target: 00588d90, status: hypothesis, text: "- 有効 depth は**祖先をさかのぼって加算**する: `FUN_00588d90`（0x588d90）は自身の `0xfab` を初期値に、`+0x10` の子リストを辿り `0xfa6`(locus) を見て `0xfab` を加え、メニュールート（`FUN_00582160(0,1)+0x68`）に到達するまで累積する（`Oblivion_decompiled.c:293922` 付近が `FUN_00588bd0(0xfab)`）。"}
  - {target: 0x10, status: hypothesis, text: "- 同 depth のタイブレークは**明示的な比較関数を見つけられなかった**。子は XML パース順に `+0x10` リストへ append される（`FUN_0058cb70` / `FUN_0058cc60`）ので、同値は子リスト順＝**宣言順**にフォールバックすると推定（`[部分確定]`）。"}
  - {target: 0x1200, status: hypothesis, text: "- 実機証拠 `docs/evidence/229/after_race.png`（1920x1200、s=1.25）のピクセル（自作 PNG デコーダで観測）:"}
  - {target: 966f4146, status: hypothesis, text: "- `966f4146`（#229）のコミット本文は「canon-coloured (117,59,33) text pixels in the name (611), description (74) and row (250) bands」と主張する。"}
  - {target: 106dd9a5, status: hypothesis, text: "- しかし実ピクセルは name/description = **(255,255,255)**、行ラベル = **(184,163,125)**（`kLabelColor`、`race_sex_panel_instantiator.cpp:28`）で、**(117,59,33) はどこにも無い**。`MenuTextComponent` の既定色は白（`menu_text_component.h:45 color_ = glm::vec4(1.0f)`）、行ラベルのみ `kLabelColor`（#217 A / `106dd9a5` 以降ずっと羊皮紙色）。"}
  - {target: 00588bd0, status: hypothesis, text: "- EXE: `docs/Oblivion_decompiled.c` `FUN_00588bd0`（trait getter, :293746、未宣言→0）, `FUN_0058b2f0`（0xfa4 処理, :295769）, `FUN_00588d90`（depth 累積, :293908）, `FUN_0058a0a0(\"clipwindow\",0xfa4)`（:295510）。Ghidra 稼働インスタンス無し（`list_instances` 空）のため capstone/既存デコンパイルで代替。"}
  - {target: 0x1200, status: hypothesis, text: "- 実機証拠: `docs/evidence/229/after_race.png`, `after_main.png`, `negative_race_solid.png`（1920x1200、s=1.25）。ピクセルは自作 PNG デコーダ（`zlib`＋unfilter）で採取。コミット `966f4146`(#229) / `106dd9a5`(#217 A) 本文は `git show` で確認。"}
値表: claims.tsv#37344-37359, targets.tsv

# v674: race_background の上に不透明塗りが載るか — Z 順と塗りの有無

- チケット: `#230`。v664 追補2 の「原作 `(117,59,33)` × 羊皮紙 = 7.19:1」は**ラベルの直下が羊皮紙**であることが前提。復元してよいかを、描画順と塗りの有無で決める。
- 前提更新: port は `966f4146`（#229）で `generic_background.xml` 相当の 9 スライスを `RaceSexPanel::render()` 先頭に描き、パネル背景を透明化済み。旧 v673 の「Panel の不透明背景 `(62,62,73)`」はもう無い。
- 成果物: 本ファイルのみ（ソースは読むだけ、デバイス変更なし）。

---

## 事実

### (a) 正典 XML の要素と depth（データで確認）

出典: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（705 行、正典 md5 `d367341334fa89101ba4fc077edb52fe`）。

| 要素 | 種別 | 行 | depth | 寸法/位置 | 塗り |
|---|---|---|---|---|---|
| `race_background` | rect（`<include generic_background.xml>`、`<id> &generic; </id>`） | L19 | 1 | `x=70`, `y=(screen().height - me().height)/2`, `user0=560`（幅）, `user1=740`（高） | rect 自身は無地。中身の 9 image が絵 |
| `race_player_grab` | rect | L36 | 1 | 800x1000, x=650 | 無地 |
| `race_name` | text（`<string>`） | L48 | 5 | `x=parent().width/2`, y=20, wrapwidth 425, justify center | 塗りなし |
| `race_name_marker` | image | L67 | 3 | `dialog_selection_full.dds`、alpha = `255 * race_name.mouseover` | マウスオーバー時のみ |
| `race_name_left/right` | image | L105/L121 | 5 | `stat_title_left/right.dds` 35x17 | 画像 |
| `race_name_separator` | image | L134 | 3 | `stat_border_horizontal_1.dds` 400x3 | 画像 |
| `race_window` | rect（id 1） | L148 | 8 | `x=30`（bg 相対）, `y=85`, 500x558, `clipwindow=true` | **filename / red-green-blue / alpha 属性なし** |
| `race_scroll_bar` | image（`<include vertical_scroll.xml>`） | L169 | 20 | `x=parent.w-20`, `y=25`, w=20, h=parent.h-50 | スクロール画像 |
| `race_button_done` | image（`<include button_long.xml>`） | L211 | 5 | `x=parent.w-me.w-30`, `y=parent.h-me.h-20` | ボタン画像 |
| template 101 `race_template_button` | rect | L296 | **`<alpha> 0 </alpha>`（L300）** | 幅=parent, 高 93, `y=listindex*height` | rect は alpha 0（＝透明）。子に `<text>` label / `<text>` text / mouseover marker |
| template 102 `race_template_toggle` | rect（id 102） | L402 | なし | 幅=parent, 高 93, `y=listindex*93` | **alpha 属性なし**。子に `<text>` label(depth 2) / arrow left/right(depth 4) / value text(depth 5) / marker(alpha=`255*_mouseover_any`) |
| template 103 `race_template_slider` | rect（id 103） | L563 | なし | 幅=parent, 高 93, `y=listindex*93` | **alpha 属性なし**。子に `<text>` label(depth 3) / bar(depth 6) / marker(depth 4,5, alpha=`_mouseover_any` 連動) |
| template 104 `race_template_text` | text（id 104） | L686 | 2 | `y=listindex*93+20` | 塗りなし |

- 正典 widget 表（`docs/RE_EXE_REPORT.md` §32.3 L4501-4539）でも `race_window`(rect, id 1, depth 8) と `race_template_*` の content 列は空（filename/string なし）。`race_background` の content も空で、絵は include された 9 image。
- 行 rect のうち **template 101 だけが `<alpha> 0 </alpha>` を明示**（他 3 つは alpha なし）。行 rect は「背景を描かない枠」として扱われている（後述 (e)/(g)）。

### (b) generic_background.xml の構成（データで確認）

出典: `tools/BSAFileExtractor/extracted/menus/prefabs/generic_background.xml`（193 行）。

- `<_tile_size> 1` / `<_border_thickness> 44`。`_rounded_width/_height` は `tile_size` が 1 なので `user0/user1` と同値（560/740）。
- 9 image: `Background_TopLeft/Top/TopRight/LeftCenter/Center/RightCenter/BottomLeft/Bottom/BottomRight`。
- **`Background_Center` だけが `<depth> 2 </depth>`** と `<filename> Menus\GenericBackground\center_background.dds </filename>`、`<zoom> -1 </zoom>`。他 8 枚（枠）は depth 未指定。→ 羊皮紙の本体はこの image 1 枚。
- つまり rect `race_background` 自身は無地で、羊皮紙は子 image の合成。rect が塗りを持たないことは generic_background の構造から確認できる。

### (c) 実画面矩形と重なり（s=0.5、実行で観測）

`#231` の実機 surface 960x480 / `layoutScale = min(960/1280, 480/960) = 0.5`。`race_sex_panel.cpp:590 layoutScale()` / `:598 canvasOriginX/Y` / `:696 backgroundRectDevice()` / `:608 panelOriginX/Y` の規約どおり検算（暗算せず python）。

```
$ python3 -c "...（下記）..."
layoutScale s = 0.5
canvasOrigin = (160.0, 0.0)
race_background  x= 195.00 y=  55.00 w= 280.00 h= 370.00  X=[195.00,475.00) Y=[55.00,425.00)
race_window      x= 210.00 y=  97.50 w= 250.00 h= 279.00  X=[210.00,460.00) Y=[97.50,376.50)
bg border fixed 44 dev: outer X=[151.00,519.00) Y=[11.00,469.00)
bg border 44*0.5=22 dev: outer X=[173.00,497.00) Y=[33.00,447.00)
overlap(inner) = (210.0, 97.5, 250.0, 279.0) w*h= 69750.0
race_name        x= 228.75 y=  65.00 w= 212.50 h=  15.00  X=[228.75,441.25) Y=[65.00,80.00)
race_name overlap with bg: (228.75, 65.0, 212.5, 15.0)
race_name inside race_window X? win X=[210.00,460.00) label X=[228.75,441.25)
```

- `race_window`（250x279）は `race_background` 内側（280x370）に**完全に含まれる**（X 右端 460 < 475、Y 下端 376.5 < 425）。重なりは `race_window` 全面 = 250x279 = **69750 px²**（半開区間 `[210,460) x [97.5,376.5)`）。
- `race_name` は `race_window` の外（Y=65〜80 < 97.5）、 `race_background` の上帯にある。
- 注: port の `drawGenericBackground()` は border を **44 device px 固定**で描く（`ui_draw_helper.cpp:444 kGenericBorder=44.0f`）。原作は 44 canvas px なので s=0.5 では 22 device px が正寸。**枠だけ 2 倍厚**（`race_background` の幾何の話であり #230 の結論には影響しないが、別途確認の価値あり）。

### (d) race_window は背景 quad を持たない（データ＋命令で確認）

- XML に `<filename>`（trait `0xfe6`）・`<red>/<green>/<blue>`（`0xfcc/0xfcd/0xfce`）・`<alpha>`（`0xfa7`）が無い。内容は `clipwindow` と子の scroll bar のみ。
- `clipwindow` は trait トークン **`0xfa4`**（`docs/RE_EXE_REPORT.md` §3.2 L55、`Oblivion_decompiled.c:295510 FUN_0058a0a0("clipwindow",0xfa4)`）。`FUN_0058b2f0`（0x58b2f0）が `0xfa4` を読み、値が既定値 `_DAT_00a379b4` と等しいときフラグ `0x100` を立てる（`:295796-295799`）。これは**矩形クリップ用のフラグ**で、幾何や色を作らない。→ clipwindow は「クリップ専用」。
- trait 参照関数 `FUN_00588bd0(this, token)`（`Oblivion_decompiled.c:293746`）は**未宣言 trait に対して `0` を返す**（`:293763 return (float10)0`）。
- 反例の対比: `loading_menu.xml` の全画面黒は `<rect name="black">` に `<red>0</red><green>0</green><blue>0</blue><alpha>1</alpha>` を**明示**（`docs/MENU_XML_INTERPRETER_DESIGN.md:52-60`）。rect で塗りたいときは色と alpha を明示する設計。
- → **race_window / race_pane / 行 rect は filename も色も alpha も無いので描画 quad を作らない**（無地）。羊皮紙はこの下（`race_background`）が見える。

### (e) 行 template 101/102/103 は塗りを持たない（データで確認）

- 行 3 種の中身は `<text>` / `<image>`(arrow・scroll) / mouseover marker のみ。全行共通で**行矩形を塗る要素は無い**。
- 行に現れる唯一の「面」画像は marker（`dialog_selection_full.dds` / `dialog_selection_cut.dds`）だが、alpha が `255 * mouseover`（toggle は `_mouseover_any`）で**通常 0**。→ 通常状態では不可視。
- template 101 は加えて rect に `<alpha> 0 </alpha>`（L300）を持つ。
- → **全行に塗りは無い**（「塗りを持つ行」は存在しない）。差が無いので全行一様、の結論でよい。

### (f) ラベル直下の要素列（原作、下から順）（データ＋推測）

`race_name`（depth 5、`race_background` の子）の下（同じ x/y を通る面を下から）:

1. `race_background` の `Background_Center`（`center_background.dds`、bg 内 depth 2、羊皮紙）… 最下
2. （同帯に重なるなら）`race_name_marker`（depth 3、mouseover 時のみ alpha>0）/ `race_name_separator`（depth 3、`x=75 y=75` なので glyph 帯とは別位置）
3. `race_name`（depth 5）＝ラベル本人
4. （同 depth 5 の）`race_name_left/right`（`stat_title_*` 35x17、glyph の左右）

→ ラベルの直下は **羊皮紙（center_background.dds）**。`race_window`(depth 8) は Y=97.5 より下で、ラベル Y=[65,80) とは重ならない。

行 `<text>` ラベル（`race_pane`(depth 2) > 行 rect(depth 2) > `<text>`(depth 2〜5)）の直下:
1. `race_background` の `Background_Center`
2. `race_window`（rect、塗りなし）／`race_pane`（rect、塗りなし）／行 rect（塗りなし）
3. 行 `<text>`＝ラベル本人

→ 行ラベル直下も **羊皮紙**。

### (g) depth 解決規則（命令で確認＋部分確定）

- `depth` = trait `0xfab`（`docs/RE_EXE_REPORT.md` §3.2 L58）。§32.0 L4049「値が大きいほど手前」。
- 有効 depth は**祖先をさかのぼって加算**する: `FUN_00588d90`（0x588d90）は自身の `0xfab` を初期値に、`+0x10` の子リストを辿り `0xfa6`(locus) を見て `0xfab` を加え、メニュールート（`FUN_00582160(0,1)+0x68`）に到達するまで累積する（`Oblivion_decompiled.c:293922` 付近が `FUN_00588bd0(0xfab)`）。
- 同 depth のタイブレークは**明示的な比較関数を見つけられなかった**。子は XML パース順に `+0x10` リストへ append される（`FUN_0058cb70` / `FUN_0058cc60`）ので、同値は子リスト順＝**宣言順**にフォールバックすると推定（`[部分確定]`）。
- port 側は depth を使わず、`RaceSexPanel::render()`（`race_sex_panel.cpp:918-950`）が**明示的なコード順**で描く: ① `drawGenericBackground()`（羊皮紙）→ ② `UIPanel::render()`（子すべて）→ ③ index cycler の arrows/marker → ④ `label_widget->render()`（最後）。→ 行ラベルは arrows/marker より後に描かれる。

### (h) generic_background.xml を使うメニュー一覧（データで確認）

`grep -rl generic_background tools/BSAFileExtractor/extracted/` の 25 ファイル（うち 1 は定義本体 `prefabs/generic_background.xml`）。

- chargen: `chargen/class_menu.xml` / `chargen/race_sex_menu.xml` / `chargen/skills_menu.xml`
- ルート: `class_menu.xml`
- options: `audio/controls/downloads/gameplay/load/options/pause/save/video/xcontrols`
- dialog: `enchantmentsetting/texteditmenu`、generic: `quest_added/skill_perk`
- その他: `levelup_menu` / `message_menu` / `negotiate_menu` / `quantity_menu` / `sleep_wait_menu` / `training_menu`

不透明要素が背景の上に来るか: 各メニューは背景 rect（depth 1）に対し、内容 text/image を depth 3〜10 で重ねる（例 `levelup_menu` L22 `<depth>1</depth>` → L115 `level_up_picture depth 10`）。**背景を覆い隠す全画面の不透明 rect は無く**、内容は局所（枠は羊皮紙のまま見える）。つまり背景は「全メニュー共通の羊皮紙枠」で、内容はその上に載る設計。

### (i) port の #229 実装と実機ピクセル（コード読解＋実行で観測）

- `race_sex_panel_instantiator.cpp:159-188`: 9 スライスを一度だけ load。**全部揃えば** `setBackgroundColor(0,0,0,0)`（透明）、1 枚でも欠ければ `(0.1,0.1,0.12,0.9)`（不透明フォールバック）。
- `ui_component.cpp:202-206 renderBackground()` は `alpha <= 0.01` で早期 return。→ 透明化後は quad を描かない。
- `race_sex_panel.cpp:918-950 render()`: 羊皮紙 → 子 → arrows/marker → ラベル の順。
- 実機証拠 `docs/evidence/229/after_race.png`（1920x1200、s=1.25）のピクセル（自作 PNG デコーダで観測）:

```
Gender ラベル帯 (x300..480, y208..246) の主色:
   (184,163,125) 796   ← kLabelColor(0.72,0.64,0.49) と一致（羊皮紙色の文字）
   (0,0,0)       175   ← 文字の黒フチ
race_name "Player"      = (255,255,255)  bbox [589,167]-[660,192]
description "A test race (A)." = (255,255,255)  bbox [337,452]-[507,480]
羊皮紙内側           = (226,206,168)〜(252,241,212)（before の (32,32,48) ではない）
背景（race_background 外）      (100,600) = (181,174,198)  … 羊皮紙ではない
negative_race_solid.png（9 PNG を隠したフォールバック）= 全面 (41,40,48)（羊皮紙なし）
after_main.png ボタン行 "Race" 直下 (600,300) = (83,81,88)  ← UIButton 塗り (0.25,0.25,0.3,0.9)
```

- 目視（`docs/evidence/229/after_race.png`）: 「Gender」「Race」ラベルは羊皮紙の**上**に直接描かれ、toggle box / slider track はラベルの**下**に離れて描かれている（重ならない）。「Player」「A test race (A).」は白文字で羊皮紙上。
- 目視（`docs/evidence/229/after_main.png`）: Main 頁の「Race/Face/Hair」ボタン行は **UIButton の塗り `(0.25,0.25,0.3,0.9)` が 3 行連結した大きな暗い矩形**になり、白ラベルはその**上**。toggles/sliders 行（Eyes/Age/Complexion）のラベルは羊皮紙上。
- → port でも「toggle/slider/text 行のラベル直下＝羊皮紙」。ただし **button 行だけは UIButton の塗りの上**（原作 template 101 は無地なので port 固有の逸脱）。

### (j) 文書と実装の不一致（要指摘）

- `966f4146`（#229）のコミット本文は「canon-coloured (117,59,33) text pixels in the name (611), description (74) and row (250) bands」と主張する。
- しかし実ピクセルは name/description = **(255,255,255)**、行ラベル = **(184,163,125)**（`kLabelColor`、`race_sex_panel_instantiator.cpp:28`）で、**(117,59,33) はどこにも無い**。`MenuTextComponent` の既定色は白（`menu_text_component.h:45 color_ = glm::vec4(1.0f)`）、行ラベルのみ `kLabelColor`（#217 A / `106dd9a5` 以降ずっと羊皮紙色）。
- → #229 コミット本文の色主張は実装・実ピクセルと矛盾（証拠の流用か記載ミス）。本報告の結論はピクセル実測を採る。

---

## 判定

- **条件（ラベル直下が羊皮紙か塗りか）: 原作・port とも「羊皮紙」。塗りは無い。**
  - 原作: `race_window`（rect）は filename/色/alpha を持たず描画 quad を作らない（事実 d）。`clipwindow` はクリップ専用フラグ（事実 d）。行 rect も無地（事実 e）。→ `race_name` / 行 `<text>` の直下は `race_background` の羊皮紙（事実 f）。`[部分確定]`（未宣言 trait→0 は命令で確認、rect が quad を作らない点はデータ＋推測）。
  - port: #229 でパネルが透明化（事実 i）。toggle/slider/text 行のラベルは羊皮紙上（実ピクセル一致）。`[確定(実行)]`（実機画像のピクセル）。
- **→ 原作の受入条件「ラベルは羊皮紙の上」は成立し、canon `(117,59,33)` の復元は妥当**（7.19:1 は羊皮紙直下で成立）。
- **例外（port 側のみ）**: **button 行（Main/Face/Shape/Tone 頁の `add_button`）は UIButton の塗り `(0.25,0.25,0.3,0.9)` の上**にラベルが出る（事実 i の `after_main.png`）。原作 template 101 は無地なので port 固有の逸脱。ここに canon 色を載せると 7.19:1 は成立しない。→ #230 の受入条件は「**原作準拠で button 行の塗りを廃した上で** 全ラベルを canon に」または「button 行だけ現状維持」のどちらかを人間が選ぶ必要がある。
- **1 行結論**: **ラベル（race_name および行 `<text>`）の直下は羊皮紙（`race_background` の center_background.dds）で、不透明な塗りは無い。ただし port の button 行だけは UIButton 塗りの上にある。**

---

## 陰性対照

1. **羊皮紙を使わないメニュー**: `birthsign_menu.xml` は `generic_background.xml` を使わず `Menus\Level_up\level_up_background.dds` を 1 枚背景にする（`docs/RE_EXE_REPORT.md` §32.3 L4459）。`generic_background` 非使用なので羊皮紙は無い（対比）。デバイス実測では `docs/evidence/229/negative_race_solid.png`（9 PNG を隠した同パネル）が全面 `(41,40,48)` で**羊皮紙が無い**ことを示す。
2. **塗りを持つ行／持たない行**: 原作の行 3 種（101 button / 102 toggle / 103 slider）は**いずれも行矩形を塗る要素を持たない**（事実 e）。差が出ないので「全行に塗りは無い」で結論してよい。唯一の面画像 marker は alpha=`255*mouseover`（通常 0）。port では toggle/slider 行も塗り無しだが、**button 行だけ UIButton 塗り**（事実 i）。
3. **`race_background` の外側**: `docs/evidence/229/after_race.png` の `(100,600)` = `(181,174,198)`。羊皮紙内側 `(226,206,168)〜(252,241,212)` とは別色 → x<195(s=0.5) に羊皮紙は無い。

---

## 未確定

- 原作の `<rect>` が「filename 無し・rgb 無し」のとき quad を作らないのか、alpha 0 の不可視 quad を作るのかは区別できていない（どちらでも見た目は「塗り無し」）。後者の場合も結果は同じ。`[部分確定]`。
- port の汎用 XML 経路（`menu_ui_builder.cpp:103-104` が `<alpha>` 無し rect を `alpha=1.0` にし、`menu_ui_instantiator.cpp:18-22` が `setBackgroundColor(r,g,b,1.0)` で塗る）は、無地 rect を**不透明 (0,0,0,1) で塗る**。原作の「未宣言 alpha→0（`FUN_00588bd0`）」と逆。汎用経路で `race_sex_menu.xml` を流すと `race_window` が羊皮紙を覆う恐れがある（RaceSexPanel は専用実装なので現状は無事）。設計の不一致として要確認。
- `race_name` / description の原作色（正典は `rgb(117,59,33)` か白か）。port 実装は白（`MenuTextComponent` 既定）で、#229 コミット本文の「canon (117,59,33)」と食い違う（事実 j）。
- 同 depth のタイブレーク（子リスト順）は比較関数を特定できていない。`[部分確定]`。
- port `drawGenericBackground()` の枠厚 44 device px 固定が原作（44 canvas px = s=0.5 で 22）と 2 倍ずれる点（見た目の枠太り）。
- 行ラベルと toggle box / 矢印の重なり（原作は label y=0・矢印 y=35 で近接）。port は実機画像上、離れて描かれている（重なりなし）。canvas 座標の厳密な重なりは未検算。

---

## 来歴

- XML: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（705 行）、`.../prefabs/generic_background.xml`（193 行）、`.../levelup_menu.xml`。
- EXE: `docs/Oblivion_decompiled.c` `FUN_00588bd0`（trait getter, :293746、未宣言→0）, `FUN_0058b2f0`（0xfa4 処理, :295769）, `FUN_00588d90`（depth 累積, :293908）, `FUN_0058a0a0("clipwindow",0xfa4)`（:295510）。Ghidra 稼働インスタンス無し（`list_instances` 空）のため capstone/既存デコンパイルで代替。
- 二次資料: `docs/RE_EXE_REPORT.md` §3.2（trait 表）/ §32.0（depth の読み方）/ §32.3（RaceSexMenu widget 表）/ §24.2（generic_background 共通骨格）、`docs/MENU_XML_INTERPRETER_DESIGN.md` §2（loading black rect）/ §5.5（rect→色 quad の port 規則）。
- port: `app/src/main/cpp/ui/race_sex_panel.cpp:590-719,918-950`, `race_sex_panel_instantiator.cpp:28,159-188`, `ui_component.cpp:34-60,202-206`, `ui_panel.cpp:24-60`, `ui_draw_helper.cpp:437-500`, `ui_button.cpp:20-33,63-119`, `ui_toggle.cpp:7-31`, `ui_slider.cpp:23-49`, `menu_ui_builder.cpp:94-137`, `menu_ui_instantiator.cpp:18-22`。
- 実機証拠: `docs/evidence/229/after_race.png`, `after_main.png`, `negative_race_solid.png`（1920x1200、s=1.25）。ピクセルは自作 PNG デコーダ（`zlib`＋unfilter）で採取。コミット `966f4146`(#229) / `106dd9a5`(#217 A) 本文は `git show` で確認。
- 検算: `python3`（`layoutScale`/矩形/重なり）。算術は暗算せず python 出力を引用。
