id: v698
title: v698 — `user13`(0xFBB "enabled") の書き手・消費者（#234 ③ / V-616-3）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。範囲は半開区間。
status: confirmed
kind: 確定
targets: 0xFBB, 0x51FE90, 0x1C8, 0x419B10, 0x578ED0, 0x5C3440, 0xB38FC0, 0x588BD0, 0x58CEB0, 0x58CED0, 0x5AA958, 0x5C34D0
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-18
split: none
claims:
  - {target: 0xFBB, status: hypothesis, text: "# v698 — `user13`(0xFBB \"enabled\") の書き手・消費者（#234 ③ / V-616-3）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。read-only。"}
  - {target: 0xFBB, status: hypothesis, text: "- 目的: **#234 ③（chargen 行の無効表現）**の前提。`user13`(=`0xFBB`) の**書き手全量**と、それが効く**消費者（toggle 矢印 / slider バーの alpha）**を EXE 命令と XML で固定する。既存裁定 v353（enabled=user13）・v676 §3（矢印/バー alpha 128/255）・v686 §e（button に user13 無し）を**書き手側から裏取りし直し**、V-616-3（builder `user13`×6 の用途）を閉じる。"}
  - {target: 0xFBB, status: hypothesis, text: "- `[capstone]` = capstone 5.0.7（`uv run --with capstone python`）PE `.text` 線形逆アセンブル＋生 `68 BB 0F 00 00`（push 0xFBB）走査。probe `D:\\re\\v698_probe1.py`〜`probe4.py`（全 EXIT=0）、出力 `D:\\re\\out\\v698_probe{1,2,3,4}.txt`。本稿のアドレスはすべてこれ。"}
  - {target: 0xFBB, status: hypothesis, text: "- `[prior]` = `tmp/re/v353_chargen_page_ruling.md`（user13=0xFBB=4011/enabled）・`v353_racsex_page_slider.md`（fn 0x5C34D0）・`v615_builder_slot11_recount_projects_ruling.md`（builder 0x5CA010 の user13×6）・`v616_v615_self_correction_user0_read_ruling.md`（V-616-3）・`v664`（無効=子 image alpha 128）・`v676 §3`・`v686 §e`・`v559`（StatsMenu の user13 再利用）。"}
  - {target: 0xFBB, status: hypothesis, text: "### 1. `user13` = `0xFBB`、意味は「enabled」`[確定(命令)+XML]`"}
  - {target: 0xFAE, status: hypothesis, text: "- user 帯 = `0xFAE + N`（v353/s56）。`user13` = **`0xFBB`(4027)**。trait 名登録は `0xFBB` ← \"user13\"（`s56_section.md`）。"}
  - {target: 0xFBB, status: hypothesis, text: "### 3. 書き手（`push 0xFBB` の全サイト, probe1）`[確定(命令)]`"}
  - {target: 0058A1C0, status: hypothesis, text: "| `FUN_0058A1C0` | 1 | trait 登録（`user13`→0xFBB、`0x58AD5E`） |"}
  - {target: 0x5C34F9, status: hypothesis, text: "- 述語: `0x5C34F9 mov ecx,[0xB333C4]`(g_thePlayer) → `0x5C3501 mov edx,[eax+0x170]; call edx` → `0x5C3509 mov ecx,[eax+0x1C8]` → `0x5C350F call 0x51FE90`（predicate）。`0x5C3518 je 0x5C3700`。"}
  - {target: 0x5C351E, status: hypothesis, text: "- **TRUE 枝**（predicate 真, `0x5C351E`〜）: RGB スライダのキー（`[0xB38F88]` 等）で element を取得（`call 0x5C3440`）し、**`0x5C356E fld1` → `0x5C3574 push 0xFBB` → `0x5C357B call 0x58CEB0`(SetFloat) ＝ `user13 = 1.0`（enabled ON）**。続けて `user6`(0xFB4) に \"sRed\"/\"sGreen\"/\"sBlue\" 系ラベル（`0x5C3585 push 0xA36430`…）を SetStr（`0x58CED0`）。"}
  - {target: 0x5C3700, status: hypothesis, text: "- **FALSE 枝**（`0x5C3700`〜）: `[0xB38FC0]`(sRed)/`[0xB38FC8]`(sGreen)/`[0xB38FD0]`(sBlue) の element に **`0x5C3713`/`0x5C3798`/`0x5C37F7` で `user0`(page) = 5 / 6 / 7** を設定（RGB スライダをページ 5-7 へ移す）。続けて `call 0x588BD0`(GetFloat) で 3 値（`[esp+0x20/0x1c/0x14]`）を読み、`fmul`×3 → `fistp` → 1 バイトずつ詰めて `ecx = (b0<<16)|(b1<<8)|b2` ＝ **RGB を 1 つの packed 色に合成**。"}
  - {target: 005C34D0, status: hypothesis, text: "- → `FUN_005C34D0` は「レースが髪色を持つか」で **RGB スライダを enabled(1.0) にする／別ページ(5-7)へ畳んで色読取に回す**、の二択。predicate `0x51FE90` = `[+0x1C8]+0x48` の **bit3**（v353 §2/§4）。"}
  - {target: 0x5CBD69, status: hypothesis, text: "- 5 サイト（`0x5CBD69` / `0x5CBE00` / `0x5CBE4A` / `0x5CBE94` / `0x5CBEDC`）。各サイトは"}
  - {target: 0xFBB, status: hypothesis, text: "`push 1; push 0xFBB; sub esp,8; …; push <element key>; call 0x419B10` → `call 0x5C3440`(element 取得) → `call 0x578ED0`(設定) の形で、**`user13 = 1` を RGB 系 element（`[0xB38FC0]` sRed / `[0xB38FC8]` sGreen / `[0xB38FD0]` sBlue ほか）に初期設定**する。"}
  - {target: 0x17, status: hypothesis, text: "- element index の即値 `0x17,0x18,0x19,0x1a,0x1b,0x1c`（連番 6 個）が並ぶ。→ site は 5（`push` 形）だが **index は 6 連番**。"}
  - {target: 0x17, status: hypothesis, text: "- **V-616-3 の裁定**: builder の `user13` 書きは「**初期 enabled を RGB 系 element に与える**」ためのもの。v615 の「×6」は index 6 個（0x17..0x1C）を数えたもので、`push 0xFBB` の形は 5 箇所（差 1 は別エンコード/別サイトの可能性）→ **用途は確定・個数は [部分確定]**。"}
  - {target: 0x419B10, status: hypothesis, text: "- 注: v615 は builder の user13 を「`0x419B10`(文字列代入系) を伴う」と記したが、`0x419B10` はここでは**値スタック構築**（`push 1` 済み）で、実設定は `0x578ED0`。→ v615 の「文字列代入」は誤同定の疑い `[部分確定]`。"}
  - {target: 0x5AA958, status: hypothesis, text: "- `0x5AA958 push 0xFBB`(GetFloat) → `fcomp [0xA53954]` → 条件で別 trait（`0xFBC`=user14 / `0xFB2`=user4 / `0xFB1`=user1 …）を user13 へ**コピー**する相互依存処理。＝ tick が enabled を他スロットと突き合わせて更新する（読も書も両方この関数に現れる）。"}
  - {target: 005B3760, status: hypothesis, text: "- `FUN_005B3760`（`0x5B39C5`/`0x5B3B97`）は StatsMenu の AV 行で user13 を数値添字として読む（v559）。**chargen とは別用途**。"}
  - {target: 0xFBB, status: hypothesis, text: "| `user13` の id / 意味 | `0xFBB` / enabled（true=有効, false=無効）。target も兼ねる | $1, XML L404/L437/L565/L585 | `[確定(命令)+XML]` |"}
  - {target: 0x51FE90, status: hypothesis, text: "| 動的 enabled の条件 | predicate `0x51FE90`（`[+0x1C8]+0x48` bit3）。真=user13 1.0 / 偽=page 5-7 へ切替 | §4 | `[確定(命令)]` |"}
  - {target: 0xFBB, status: hypothesis, text: "- **NC-3（chargen 専用でない）** `[確定(命令)]`: `push 0xFBB` 35 サイト中、chargen 帯（0x5C…）は `FUN_005C34D0`/`FUN_005CA010` の 12 のみ。残りは StatsMenu/actor value 等の**別メニューの enabled スロット**（v559）。→ user13 は汎用 user スロットで、chargen 固有の意味は XML 側の規約。"}
  - {target: 0x5C356E, status: hypothesis, text: "- **NC-4（`fld1`=1.0 が enabled の向き）** `[確定(命令)]`: TRUE 枝の `user13` 設定は `0x5C356E fld1`（=1.0）。偽枝では user13 を 0 にする命令は無く、代わりに **page を 5-7 へ**動かす。→ 「enabled=1.0」の向きは命令で確定。"}
  - {target: 005CA010, status: hypothesis, text: "- **U-1**: `FUN_005CA010` の `user13` サイト数（`push 0xFBB` 形 5 / v615 は 6 / index 連番 6）。6 個目のエンコード（`mov`/別経路）は未同定 `[部分確定]`。"}
  - {target: 005AA3A0, status: hypothesis, text: "- **U-2**: `FUN_005AA3A0` tick が user13 を「読んで書く」相互依存の完全な規則（`0xA53954` の比較定数＝0.0 か、`0xFBC`/`0xFB2`/`0xFB1` との写像）。本稿は site の存在まで `[未確定]`。"}
  - {target: 005C34D0, status: hypothesis, text: "- **U-3**: `FUN_005C34D0` TRUE 枝で enabled にする element の正確な集合（sRed/Gr/Bl の 3 only か、sSkin 等を含むか）。キー `[0xB38F88]`（中間バッファ？）の役割も未確定 `[部分確定]`。"}
  - {target: 005C34D0, status: hypothesis, text: "- 引用: `race_sex_menu.xml:404,437,484-488,522-526,531-534,565,585,647,652-655,667`／`FUN_005C34D0`（`0x5C34D0`〜`0x5C3BC0`）／`FUN_005CA010`（`0x5CBD69,0x5CBE00,0x5CBE4A,0x5CBE94,0x5CBEDC`）／`FUN_005AA3A0`（`0x5AA958`）／getter `0x588BD0`／SetFloat `0x58CEB0`／SetStr `0x58CED0`／element `0x5C3440`／setter `0x578ED0`／predicate `0x51FE90`／globals `0xB38FC0/FC8/FD0`（sRed/sGreen/sBlue）、`0xB333C4`（g_thePlayer）、`0xB39330`。"}
値表: claims.tsv#38642-38669, targets.tsv

# v698 — `user13`(0xFBB "enabled") の書き手・消費者（#234 ③ / V-616-3）

- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。read-only。
- 目的: **#234 ③（chargen 行の無効表現）**の前提。`user13`(=`0xFBB`) の**書き手全量**と、それが効く**消費者（toggle 矢印 / slider バーの alpha）**を EXE 命令と XML で固定する。既存裁定 v353（enabled=user13）・v676 §3（矢印/バー alpha 128/255）・v686 §e（button に user13 無し）を**書き手側から裏取りし直し**、V-616-3（builder `user13`×6 の用途）を閉じる。
- 来歴:
  - `[capstone]` = capstone 5.0.7（`uv run --with capstone python`）PE `.text` 線形逆アセンブル＋生 `68 BB 0F 00 00`（push 0xFBB）走査。probe `D:\re\v698_probe1.py`〜`probe4.py`（全 EXIT=0）、出力 `D:\re\out\v698_probe{1,2,3,4}.txt`。本稿のアドレスはすべてこれ。
  - `[XML]` = `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（toggle template 102 L404-548、slider template 103 L565-667）。
  - `[prior]` = `tmp/re/v353a_chargen_page_ruling.md`（user13=0xFBB=4011/enabled）・`v353b_racsex_page_slider.md`（fn 0x5C34D0）・`v615_builder_slot11_recount_projects_ruling.md`（builder 0x5CA010 の user13×6）・`v616_v615_self_correction_user0_read_ruling.md`（V-616-3）・`v664`（無効=子 image alpha 128）・`v676 §3`・`v686 §e`・`v559`（StatsMenu の user13 再利用）。
  - `%TEMP%` に成果物なし。Ghidra 由来の根拠は 0 件（全 capstone＋XML）。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。範囲は半開区間。

---

## 事実

### 1. `user13` = `0xFBB`、意味は「enabled」`[確定(命令)+XML]`

- user 帯 = `0xFAE + N`（v353/s56）。`user13` = **`0xFBB`(4027)**。trait 名登録は `0xFBB` ← "user13"（`s56_section.md`）。
- XML コメント（正典）: `race_sex_menu.xml:437` / `:585` の `<!-- true if enabled, false if disabled -->`。toggle(102) と slider(103) の親だけが `user13` を持つ。
- **行の `target` = `me().user13`**（toggle `L404`、slider `L565`）＝有効/無効が**入力の受理**も左右する。
- 既定値 = `<user13> &true; </user13>`（`L437`/`L585`）＝初期 enabled。

### 2. 消費者（無効の見え方）＝ toggle 矢印 / slider バー の alpha `[確定(XML)]`

- toggle 左/右矢印（`race_template_toggle_left` L484-488 / `_right` L522-526、`shared_arrow_left/right.dds`）:
  ```
  <alpha> <copy> 128 </copy> <onlyif src="parent()" trait="user13"/> <add> 128 </add> </alpha>
  ```
  → **enabled=user13 真: 128+128=256→255（描画クランプ）／無効=偽: 128**。＝**無効時だけ半分の alpha**。
- slider バー子（`L647`）: `<user13> <copy src="parent()" trait="user13"/> </user13>`、`L652-655` の alpha が同じ `onlyif parent().user13` 連鎖 → **enabled 255 / 無効 128**。
- **marker は user13 非依存** `[確定(XML)]`:
  - toggle marker（`L531-534`）: `<alpha> <copy>255</copy> <mul src="parent()" trait="_mouseover_any"/> </alpha>`（＝押下/ホバーのみ）。
  - slider marker（`L667`）: `sibling(race_template_slider_marker).alpha` を copy（同系）。
  - → **無効表現は「矢印/バーの減光(128)」であり、marker の有無とは別**。v686 §179「テキスト側の 128 は user13 の alpha 由来」と整合。

### 3. 書き手（`push 0xFBB` の全サイト, probe1）`[確定(命令)]`

- `.text` の `68 BB 0F 00 00` = **35 サイト**。機能別の内訳:

| 関数 | サイト数 | 役割 |
|---|---|---|
| `FUN_005C34D0` | 7 | **chargen 動的 enabled（RGB スライダ）**（§4） |
| `FUN_005CA010` | 5 | **chargen 初期化 builder**（§5） |
| `FUN_005AA3A0` | 5 | chargen tick（user13↔user14/user10 の相互依存／読も含む） |
| `FUN_005992C0` | 3 | 別メニュー（enabled 系） |
| `FUN_005AADC0` | 2 | 別メニュー |
| `FUN_005B2B70` / `FUN_005B3760` | 2 / 2 | StatsMenu 系（v559 の user13 再利用） |
| `FUN_005DA1A0` | 2 | actor value（health/magicka/fatigue）表示 |
| `FUN_0058A1C0` | 1 | trait 登録（`user13`→0xFBB、`0x58AD5E`） |
| `FUN_005AF440` / `FUN_005B1660` / `FUN_005B67F0` / `FUN_005B69B0` / `FUN_005C7BA0` / `FUN_005DEB80` | 1 each | tick / 別メニュー / chargen 他 |

- → **`user13` は chargen 専用ではなく「有効(1.0)/無効(0.0)の数値 user スロット」**。chargen の実需は `FUN_005C34D0`（動的）＋`FUN_005CA010`（初期化）の 2 関数。

### 4. `FUN_005C34D0`（chargen 動的 enabled, probe2）`[確定(命令)]`

- 述語: `0x5C34F9 mov ecx,[0xB333C4]`(g_thePlayer) → `0x5C3501 mov edx,[eax+0x170]; call edx` → `0x5C3509 mov ecx,[eax+0x1C8]` → `0x5C350F call 0x51FE90`（predicate）。`0x5C3518 je 0x5C3700`。
- **TRUE 枝**（predicate 真, `0x5C351E`〜）: RGB スライダのキー（`[0xB38F88]` 等）で element を取得（`call 0x5C3440`）し、**`0x5C356E fld1` → `0x5C3574 push 0xFBB` → `0x5C357B call 0x58CEB0`(SetFloat) ＝ `user13 = 1.0`（enabled ON）**。続けて `user6`(0xFB4) に "sRed"/"sGreen"/"sBlue" 系ラベル（`0x5C3585 push 0xA36430`…）を SetStr（`0x58CED0`）。
- **FALSE 枝**（`0x5C3700`〜）: `[0xB38FC0]`(sRed)/`[0xB38FC8]`(sGreen)/`[0xB38FD0]`(sBlue) の element に **`0x5C3713`/`0x5C3798`/`0x5C37F7` で `user0`(page) = 5 / 6 / 7** を設定（RGB スライダをページ 5-7 へ移す）。続けて `call 0x588BD0`(GetFloat) で 3 値（`[esp+0x20/0x1c/0x14]`）を読み、`fmul`×3 → `fistp` → 1 バイトずつ詰めて `ecx = (b0<<16)|(b1<<8)|b2` ＝ **RGB を 1 つの packed 色に合成**。
- → `FUN_005C34D0` は「レースが髪色を持つか」で **RGB スライダを enabled(1.0) にする／別ページ(5-7)へ畳んで色読取に回す**、の二択。predicate `0x51FE90` = `[+0x1C8]+0x48` の **bit3**（v353 §2/§4）。

### 5. `FUN_005CA010`（chargen 初期化 builder, probe4）`[部分確定]`

- 5 サイト（`0x5CBD69` / `0x5CBE00` / `0x5CBE4A` / `0x5CBE94` / `0x5CBEDC`）。各サイトは
  `push 1; push 0xFBB; sub esp,8; …; push <element key>; call 0x419B10` → `call 0x5C3440`(element 取得) → `call 0x578ED0`(設定) の形で、**`user13 = 1` を RGB 系 element（`[0xB38FC0]` sRed / `[0xB38FC8]` sGreen / `[0xB38FD0]` sBlue ほか）に初期設定**する。
  - element index の即値 `0x17,0x18,0x19,0x1a,0x1b,0x1c`（連番 6 個）が並ぶ。→ site は 5（`push` 形）だが **index は 6 連番**。
- **V-616-3 の裁定**: builder の `user13` 書きは「**初期 enabled を RGB 系 element に与える**」ためのもの。v615 の「×6」は index 6 個（0x17..0x1C）を数えたもので、`push 0xFBB` の形は 5 箇所（差 1 は別エンコード/別サイトの可能性）→ **用途は確定・個数は [部分確定]**。
- 注: v615 は builder の user13 を「`0x419B10`(文字列代入系) を伴う」と記したが、`0x419B10` はここでは**値スタック構築**（`push 1` 済み）で、実設定は `0x578ED0`。→ v615 の「文字列代入」は誤同定の疑い `[部分確定]`。

### 6. 読（tick）`FUN_005AA3A0` `[確定(命令)]`

- `0x5AA958 push 0xFBB`(GetFloat) → `fcomp [0xA53954]` → 条件で別 trait（`0xFBC`=user14 / `0xFB2`=user4 / `0xFB1`=user1 …）を user13 へ**コピー**する相互依存処理。＝ tick が enabled を他スロットと突き合わせて更新する（読も書も両方この関数に現れる）。
- `FUN_005B3760`（`0x5B39C5`/`0x5B3B97`）は StatsMenu の AV 行で user13 を数値添字として読む（v559）。**chargen とは別用途**。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| `user13` の id / 意味 | `0xFBB` / enabled（true=有効, false=無効）。target も兼ねる | $1, XML L404/L437/L565/L585 | `[確定(命令)+XML]` |
| 無効の見え方 | toggle 矢印 / slider バー の alpha が **enabled 255 / 無効 128**（`onlyif parent().user13` 連鎖）。marker は非依存 | §2 | `[確定(XML)]` |
| chargen の書き手 | `FUN_005C34D0`（動的, 7 site）＋`FUN_005CA010`（初期化, 5 site） | §3/§4/§5 | `[確定(命令)]` |
| 動的 enabled の条件 | predicate `0x51FE90`（`[+0x1C8]+0x48` bit3）。真=user13 1.0 / 偽=page 5-7 へ切替 | §4 | `[確定(命令)]` |
| V-616-3（builder user13×6） | 用途=RGB 系 element の初期 enabled。個数は index 6/`push` 5 | §5 | `[部分確定]` |
| port への含意 | port は user13 を一切書かない（矢印は色クワッド #49）。無効表現を出すなら `user13` 相当のゲートを追加する必要 | §3, #49 | `[確定(コード)]` |

- 含意（#234 ③）: 原作の「無効」は **toggle の矢印 / slider のバーだけを alpha 128 に落とす**（行全体や marker は不変）。源は `user13`。→ port で無効を再現するときは**この 2 部品のみ**をゲートするのが正典（行 marker やボタン塗りを無効色にしない）。`FUN_005C34D0` のロジック（髪色の有無で RGB スライダ enable/畳み）も恒久対応が要る。

## 陰性対照

- **NC-1（marker は user13 非依存）** `[確定(XML)]`: toggle marker `L531-534` = `255×_mouseover_any`、slider marker `L667` = sibling marker alpha。→ 無効でも marker の式は変わらない。
- **NC-2（button 行に user13 無し）** `[確定(XML)]`（v686 §e の再掲）: `race_sex_menu.xml` で `user13` を持つのは **L437(toggle)/L585(slider) の 2 箇所**のみ、button template 101 には無い。→ #234 ③ の「無効」は toggle/slider に限る。
- **NC-3（chargen 専用でない）** `[確定(命令)]`: `push 0xFBB` 35 サイト中、chargen 帯（0x5C…）は `FUN_005C34D0`/`FUN_005CA010` の 12 のみ。残りは StatsMenu/actor value 等の**別メニューの enabled スロット**（v559）。→ user13 は汎用 user スロットで、chargen 固有の意味は XML 側の規約。
- **NC-4（`fld1`=1.0 が enabled の向き）** `[確定(命令)]`: TRUE 枝の `user13` 設定は `0x5C356E fld1`（=1.0）。偽枝では user13 を 0 にする命令は無く、代わりに **page を 5-7 へ**動かす。→ 「enabled=1.0」の向きは命令で確定。

## 未確定

- **U-1**: `FUN_005CA010` の `user13` サイト数（`push 0xFBB` 形 5 / v615 は 6 / index 連番 6）。6 個目のエンコード（`mov`/別経路）は未同定 `[部分確定]`。
- **U-2**: `FUN_005AA3A0` tick が user13 を「読んで書く」相互依存の完全な規則（`0xA53954` の比較定数＝0.0 か、`0xFBC`/`0xFB2`/`0xFB1` との写像）。本稿は site の存在まで `[未確定]`。
- **U-3**: `FUN_005C34D0` TRUE 枝で enabled にする element の正確な集合（sRed/Gr/Bl の 3 only か、sSkin 等を含むか）。キー `[0xB38F88]`（中間バッファ？）の役割も未確定 `[部分確定]`。

## 来歴

- 2026-12-07 起票。capstone probe 4 本（`v698_probe1`〜`4`, EXIT=0）＋ XML 読み。既存 v353/v615/v616/v664/v676/v686/v559 を書き手側から再確認し V-616-3 を閉じた（個数は [部分確定]）。
- 引用: `race_sex_menu.xml:404,437,484-488,522-526,531-534,565,585,647,652-655,667`／`FUN_005C34D0`（`0x5C34D0`〜`0x5C3BC0`）／`FUN_005CA010`（`0x5CBD69,0x5CBE00,0x5CBE4A,0x5CBE94,0x5CBEDC`）／`FUN_005AA3A0`（`0x5AA958`）／getter `0x588BD0`／SetFloat `0x58CEB0`／SetStr `0x58CED0`／element `0x5C3440`／setter `0x578ED0`／predicate `0x51FE90`／globals `0xB38FC0/FC8/FD0`（sRed/sGreen/sBlue）、`0xB333C4`（g_thePlayer）、`0xB39330`。

## 効くチケット

- **#234 ③**（無効 alpha 源=user13）: 無効は toggle 矢印/slider バーの alpha 128 であり、源は `user13`（書き手 `FUN_005C34D0`/`FUN_005CA010`）。行 marker・button 塗りは無効対象外。
- **#8 / #229**（toggle/slider 行）: 矢印/バー/値テキストの正典化で、無効時に alpha 128 へ落とす規則を移植に含める。
- 前提: `v353`（enabled=user13）・`v615`/`v616`（V-616-3）・`v664`/`v676`/`v686`（無効 alpha）・`v559`（StatsMenu 再利用）。
