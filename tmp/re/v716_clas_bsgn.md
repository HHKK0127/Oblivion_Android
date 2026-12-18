id: v716
title: v716 — CLAS / BSGN の実データ（採番 v716 / 効くチケット: #224 / t#021）
claim: 判定語彙: [確定(esm)] / [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。範囲は半開区間。算術は python で検算。
status: confirmed
kind: 確定
targets: 0x51BEC0, 0x597373, 0xA6DAFA, 0xB33A98, 0x01FD91, 0x01FD92, 0x01FD93, 0x01FD94, 0x01FD95, 0x01FD96, 0x01FD97, 0x01FD98
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.esm`（`D:\\re\\Oblivion.esm`、277,504,985 B）＋ `Oblivion.exe`（7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0xB33A98, status: hypothesis, text: "- 先行: `v692`（ClassMenu 行 = `[0xB33A98]+0x54` の bit0 フィルタ）、`v261`（`CLAS+0x60` = DATA+0x28 bit0/bit1）、`v148`（CLAS DATA 48/52 B）、`v559`（StatsMenu タブ）。"}
  - {target: 0x0, status: hypothesis, text: "- `Oblivion.esm` の **CLAS レコード = 111 件**（`v692` と一致）。record-header flags = `0x0`（全件）。DATA サブレコード長 = **48 / 52 B**（v148 と一致）。"}
  - {target: 0x28, status: hypothesis, text: "- **選択可否フラグ = DATA byte `0x28` の bit0**。根拠: DATA は `form+0x38` へ生コピー（v261 §3）→ DATA+0x28 = **`form+0x60`**。`FUN_0051BEC0` = `mov al,[ecx+0x60]; and al,1; ret`（= `[class+0x60] & 1`）。ClassMenu の一覧再構築 `FUN_00597340` は `0x597373 call 0x51BEC0` が真のノードだけを行にする（v692 §2）。"}
  - {target: 0051BEF0, status: hypothesis, text: "- **bit1**（`FUN_0051BEF0` = `movzx eax,[ecx+0x60]; shr eax,1; and al,1; ret`）が立つのは **6 件**（`+0x60` = `0x02`）: `Dark Seducer`(SEDarkSeducerClassGuard) / `Dark04 Prison Guard`(Dark04Guard) / `Golden Saint`(SEGoldenSaintClassGuard) / `Guard` / `Guard Archer` / `Guard Battlemage`。→ bit1 の意味は `[部分確定]`（guard 系クラス。名称未確定）。"}
  - {target: 0x51BED0, status: hypothesis, text: "> **v261 の訂正**: v261 §部分確定は bit0 を「Autocalcs（推定）」としたが、ESM 実測で bit0 = **21 標準クラス（＝chargen 選択可 / playable）** と相関。→ **bit0 = 「(chargen) 選択可」** が実データ上自然（Autocalcs より playable）。`0x51BED0` = `if (arg) [ecx+0x60] |= 1`（bit0 セッタ）も存在。"}
  - {target: 0x0, status: hypothesis, text: "- `Oblivion.esm` の **BSGN レコード = 13 件**。record-header flags = `0x0`。**DATA サブレコード長 = 0 B**（空）。"}
  - {target: 0x01FD91, status: hypothesis, text: "| `0x01FD91` | BirthSignApprentice | The Apprentice | 116 B |"}
  - {target: 0x01FD95, status: hypothesis, text: "| `0x01FD95` | BirthSignAtronach | The Atronach | 181 B |"}
  - {target: 0x01FD92, status: hypothesis, text: "| `0x01FD92` | BirthSignLady | The Lady | 93 B |"}
  - {target: 0x01FD96, status: hypothesis, text: "| `0x01FD96` | BirthSignLord | The Lord | 192 B |"}
  - {target: 0x01FD97, status: hypothesis, text: "| `0x01FD97` | BirthSignLover | The Lover | 115 B |"}
  - {target: 0x01FD93, status: hypothesis, text: "| `0x01FD93` | BirthSignMage | The Mage | 73 B |"}
  - {target: 0x01FD98, status: hypothesis, text: "| `0x01FD98` | BirthSignRitual | The Ritual | 139 B |"}
  - {target: 0x01FD99, status: hypothesis, text: "| `0x01FD99` | BirthSignSerpent | The Serpent | 186 B |"}
  - {target: 0x01FD9A, status: hypothesis, text: "| `0x01FD9A` | BirthSignShadow | The Shadow | 73 B |"}
  - {target: 0x01FD9B, status: hypothesis, text: "| `0x01FD9B` | BirthSignSteed | The Steed | 65 B |"}
  - {target: 0x01FD94, status: hypothesis, text: "| `0x01FD94` | BirthSignThief | The Thief | 88 B |"}
  - {target: 0x01FD9C, status: hypothesis, text: "| `0x01FD9C` | BirthSignTower | The Tower | 169 B |"}
  - {target: 0x01FD9D, status: hypothesis, text: "| `0x01FD9D` | BirthSignWarrior | The Warrior | 92 B |"}
  - {target: 0x700, status: hypothesis, text: "- `BirthSign_Picture`（id2, `Menus\\Menus\\BirthSign\\load_image_apprentice.dds`, 600x700）"}
  - {target: 0xA6DAFA, status: hypothesis, text: "- **13 件の一覧 UI（list template / row）はこの XML に無い**。`BirthSign\\Birthsign_`（`0xA6DAFA`）という **アイコン接頭辞**が .rdata に存在 → サイン別アイコンを出す設計と読めるが、一覧生成関数は未同定（U-1）。"}
  - {target: 0x28, status: hypothesis, text: "| CLAS 選択可否フラグ | **DATA+0x28 bit0**（= `form+0x60` bit0 = `0x51BEC0`） | `[確定(esm)+命令]` §1 |"}
  - {target: 0xB33A98, status: hypothesis, text: "- **N3（クラスリストと BSGN リストは別）**: ClassMenu の行は `[0xB33A98]+0x54`（CLAS リスト）。BSGN とは別コンテナ。`[確定(命令)]`（v692 §2）。"}
  - {target: 0xA6DAFA, status: hypothesis, text: "- **U-1（BirthSignMenu の選択 UI）**: 13 件をどう選ばせるか（一覧生成関数・リスト元オフセット）。XML に一覧が無く、`BirthSign\\Birthsign_`（`0xA6DAFA`）・`BirthSignMenu`（`0xA4ED18`）への `push` 参照は **0 件**（`lea`/テーブル経由の可能性）。→ 実機 or 追加 probe で要確認。**RE チケット化候補**。"}
  - {target: 0x60, status: hypothesis, text: "- **U-2（`+0x60` bit1 の意味）**: guard 系 6 件で観測（`0x02`）。名称未確定 `[部分確定]`。"}
  - {target: 0x28, status: hypothesis, text: "CLAS total = 111 ; DATA+0x28 bit0 == 1 -> 21 ; bit0 == 0 -> 90   # v716_esm.py"}
  - {target: 0x60, status: hypothesis, text: "CLAS +0x60 == 0x02 (bit1) -> 6 件 (Guard/DarkSeducerGuard/GoldenSaintGuard 等)"}
  - {target: 0xFAE, status: hypothesis, text: "0xFAE+... (trait) と無関係。CLAS DATA = form+0x38..+0x6B, DATA+0x28 = form+0x60"}
  - {target: 0051BEC0, status: hypothesis, text: "- 命令: `FUN_0051BEC0`（`[+0x60]&1`）/ `FUN_0051BEF0`（`[+0x60]>>1&1`）/ `FUN_0051BED0`（`[+0x60]|=1` セッタ）、`FUN_00597340`（ClassMenu 一覧再構築, `0x597373 call 0x51BEC0`）、`0x51BEC0` caller 7 サイト。"}
  - {target: 0x60, status: hypothesis, text: "- クラス選択は **bit0（`form+0x60` / DATA+0x28）の 21 件**を名前昇順で出す（v692 の移植指針どおり）。フラグは EXE の `0x51BEC0` 相当。"}
値表: claims.tsv#38861-38891, targets.tsv

# v716 — CLAS / BSGN の実データ（採番 v716 / 効くチケット: #224 / t#021）

- 対象: `Oblivion.esm`（`D:\re\Oblivion.esm`、277,504,985 B）＋ `Oblivion.exe`（7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 目的: ClassMenu / BirthSignMenu が使う **CLAS / BSGN の実データ**（件数・名前・選択可否フラグ・レベル依存）。陰性対照: 選択不可のレコード。
- 先行: `v692`（ClassMenu 行 = `[0xB33A98]+0x54` の bit0 フィルタ）、`v261`（`CLAS+0x60` = DATA+0x28 bit0/bit1）、`v148`（CLAS DATA 48/52 B）、`v559`（StatsMenu タブ）。
- 手法:
  - `[esm]` = ESM 走査（WSL `python3`、probe `D:\re\v716_esm.py`、出力 `D:\re\out\v716_esm.txt`）。読み取りのみ。
  - `[capstone]` = capstone 5.0.7（`uv run --with capstone python`、probe `D:\re\v716_probe1..6.py`、全 EXIT=0）。
  - `[XML]` = BSA 抽出 `tools/BSAFileExtractor/extracted/menus/chargen/birthsign_menu.xml` / `class_menu.xml`。
  - `[Ghidra:不可]` = `list_instances` = instances 0。**Ghidra 由来の根拠は 0 件**、全根拠 ESM ＋ capstone ＋ XML。
- 判定語彙: `[確定(esm)]` / `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。範囲は半開区間。算術は python で検算。

---

## 事実

### 1. CLAS 件数・名前・選択可否 `[確定(esm)+命令]`

- `Oblivion.esm` の **CLAS レコード = 111 件**（`v692` と一致）。record-header flags = `0x0`（全件）。DATA サブレコード長 = **48 / 52 B**（v148 と一致）。
- **選択可否フラグ = DATA byte `0x28` の bit0**。根拠: DATA は `form+0x38` へ生コピー（v261 §3）→ DATA+0x28 = **`form+0x60`**。`FUN_0051BEC0` = `mov al,[ecx+0x60]; and al,1; ret`（= `[class+0x60] & 1`）。ClassMenu の一覧再構築 `FUN_00597340` は `0x597373 call 0x51BEC0` が真のノードだけを行にする（v692 §2）。
- bit0 = 1 → **21 件**。名前は **21 標準クラス**（`[esm]` 実測、名前昇順）:

| # | FULL | EDID |
|---|---|---|
| 1 | Acrobat | Acrobat |
| 2 | Agent | Agent |
| 3 | Archer | Archer |
| 4 | Assassin | Assassin |
| 5 | Barbarian | Barbarian |
| 6 | Bard | Bard |
| 7 | Battlemage | Battlemage |
| 8 | Crusader | Crusader |
| 9 | Healer | Healer |
| 10 | Knight | Knight |
| 11 | Mage | Mage |
| 12 | Monk | Monk |
| 13 | Nightblade | Nightblade |
| 14 | Pilgrim | Pilgrim |
| 15 | Rogue | Rogue |
| 16 | Scout | Scout |
| 17 | Sorcerer | Sorcerer |
| 18 | Spellsword | Spellsword |
| 19 | Thief | Thief |
| 20 | Warrior | Warrior |
| 21 | Witchhunter | Witchhunter |

- bit0 = 0 → **90 件**（NPC 専用クラス。例: CharactergenClass / PlayerCustomClass / Bandit 系 / Marauder 系 / Merchant 系 / Guard 系 / Trainer 系 / 各ギルド・SE クラス）。→ **全 111 が選択可ではない**。
- **bit1**（`FUN_0051BEF0` = `movzx eax,[ecx+0x60]; shr eax,1; and al,1; ret`）が立つのは **6 件**（`+0x60` = `0x02`）: `Dark Seducer`(SEDarkSeducerClassGuard) / `Dark04 Prison Guard`(Dark04Guard) / `Golden Saint`(SEGoldenSaintClassGuard) / `Guard` / `Guard Archer` / `Guard Battlemage`。→ bit1 の意味は `[部分確定]`（guard 系クラス。名称未確定）。

> **v261 の訂正**: v261 §部分確定は bit0 を「Autocalcs（推定）」としたが、ESM 実測で bit0 = **21 標準クラス（＝chargen 選択可 / playable）** と相関。→ **bit0 = 「(chargen) 選択可」** が実データ上自然（Autocalcs より playable）。`0x51BED0` = `if (arg) [ecx+0x60] |= 1`（bit0 セッタ）も存在。

### 2. BSGN 件数・名前 `[確定(esm)]`

- `Oblivion.esm` の **BSGN レコード = 13 件**。record-header flags = `0x0`。**DATA サブレコード長 = 0 B**（空）。
- 13 件（formID / EDID / FULL / DESC 長）:

| formID | EDID | FULL | DESC |
|---|---|---|---|
| `0x01FD91` | BirthSignApprentice | The Apprentice | 116 B |
| `0x01FD95` | BirthSignAtronach | The Atronach | 181 B |
| `0x01FD92` | BirthSignLady | The Lady | 93 B |
| `0x01FD96` | BirthSignLord | The Lord | 192 B |
| `0x01FD97` | BirthSignLover | The Lover | 115 B |
| `0x01FD93` | BirthSignMage | The Mage | 73 B |
| `0x01FD98` | BirthSignRitual | The Ritual | 139 B |
| `0x01FD99` | BirthSignSerpent | The Serpent | 186 B |
| `0x01FD9A` | BirthSignShadow | The Shadow | 73 B |
| `0x01FD9B` | BirthSignSteed | The Steed | 65 B |
| `0x01FD94` | BirthSignThief | The Thief | 88 B |
| `0x01FD9C` | BirthSignTower | The Tower | 169 B |
| `0x01FD9D` | BirthSignWarrior | The Warrior | 92 B |

- **BSGN に選択可否フラグは無い**（DATA 0 B、record flags 0）。→ **13 件すべてが候補**。CLAS の bit0 のような絞り込みフィールドが無い。

### 3. BirthSignMenu の構造 `[確定(XML)]`

- `menus/chargen/birthsign_menu.xml`（142 行）は **一覧ではなく単一表示**: `<menu name="BirthSignMenu">`、`<class> BirthSignMenu </class>`、`<stackingtype> no_click_past`。
  - `BirthSign_background`（id1, `level_up_background.dds`）
  - `apprentice_Text`（id4, `<string> The Apprentice </string>`, justify Left, (120,34,0)）
  - `BirthSign_Picture`（id2, `Menus\Menus\BirthSign\load_image_apprentice.dds`, 600x700）
  - `Birth_Text`（id3, `<string> BirthSign Description </string>`）
  - `done_button`（id17, `cont_button_long_off.dds` + hover `cont_button_long_on.dds` + `Done_button_text`）
- **13 件の一覧 UI（list template / row）はこの XML に無い**。`BirthSign\Birthsign_`（`0xA6DAFA`）という **アイコン接頭辞**が .rdata に存在 → サイン別アイコンを出す設計と読めるが、一覧生成関数は未同定（U-1）。

### 4. レベル依存 `[部分確定]`

- CLAS / BSGN レコードに**レベル条件フィールドは無い**。chargen は L1 固定。ClassMenu のクラス一覧は **bit0 フィルタのみ**でレベル非依存（`FUN_00597340` にレベル参照 0 件）。BSGN もレベル分岐なし。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| CLAS 件数 | **111** | `[確定(esm)]` §1 |
| CLAS 選択可否フラグ | **DATA+0x28 bit0**（= `form+0x60` bit0 = `0x51BEC0`） | `[確定(esm)+命令]` §1 |
| CLAS 選択可の数 | **21**（21 標準クラス） | `[確定(esm)]` §1 |
| CLAS 選択不可の数 | **90**（NPC 専用） | `[確定(esm)]` §1 |
| CLAS 名前 | FULL（EDID と概ね同名）。固定テーブルは EXE に無くデータ由来（v692） | `[確定(esm)]` §1 |
| BSGN 件数 | **13** | `[確定(esm)]` §2 |
| BSGN 選択可否フラグ | **無し**（DATA 0 B）→ 13 件すべて候補 | `[確定(esm)]` §2 |
| BSGN 名前 | The Apprentice/Atronach/Lady/Lord/Lover/Mage/Ritual/Serpent/Shadow/Steed/Thief/Tower/Warrior | `[確定(esm)]` §2 |
| レベル依存 | CLAS/BSGN にレベル条件なし。クラス一覧は bit0 のみ（レベル非依存） | `[部分確定]` §4 |
| BirthSignMenu の選択 UI | XML は単一表示（一覧 template なし）。選択機構は未同定 | `[確定(XML)]` §3 / `[未確定]` U-1 |

---

## 陰性対照

- **N1（選択不可が実在する）**: 90 件の非選択 CLAS（CharactergenClass / PlayerCustomClass / Bandit 系 / Merchant 系 / Guard 系 / Trainer 系 / SE 各クラス）は bit0=0 で ClassMenu の行にならない。→ bit0 が実際に選択可否を分けている（全 111 が選択可ではない）。`[確定(esm)]` §1。
- **N2（BSGN にフラグ分岐が無い）**: BSGN は DATA 0 B・record flags 0 で、CLAS の bit0 に相当するフィールドが無い。→ 「選択可否フラグ」は **CLAS 固有**。`[確定(esm)]` §2。
- **N3（クラスリストと BSGN リストは別）**: ClassMenu の行は `[0xB33A98]+0x54`（CLAS リスト）。BSGN とは別コンテナ。`[確定(命令)]`（v692 §2）。

---

## 未確定

- **U-1（BirthSignMenu の選択 UI）**: 13 件をどう選ばせるか（一覧生成関数・リスト元オフセット）。XML に一覧が無く、`BirthSign\Birthsign_`（`0xA6DAFA`）・`BirthSignMenu`（`0xA4ED18`）への `push` 参照は **0 件**（`lea`/テーブル経由の可能性）。→ 実機 or 追加 probe で要確認。**RE チケット化候補**。
- **U-2（`+0x60` bit1 の意味）**: guard 系 6 件で観測（`0x02`）。名称未確定 `[部分確定]`。
- **U-3（BSGN の ICON と EDID の対応）**: `BirthSign\Birthsign_` 接頭辞と各 EDID の対応（アイコン名の完全形）。
- **U-4（`v261` bit0 名称）**: 「Autocalcs」→「(chargen) 選択可 / playable」へ実データ相関で更新（本稿 §1 の訂正）。確定名は未取得。

### 検算（python）

```
CLAS total = 111 ; DATA+0x28 bit0 == 1 -> 21 ; bit0 == 0 -> 90   # v716_esm.py
CLAS +0x60 == 0x02 (bit1) -> 6 件 (Guard/DarkSeducerGuard/GoldenSaintGuard 等)
BSGN total = 13 ; DATA len = 0  -> フラグ無し
0xFAE+... (trait) と無関係。CLAS DATA = form+0x38..+0x6B, DATA+0x28 = form+0x60
```

---

## 参照

- ESM: `D:\re\Oblivion.esm`。probe `D:\re\v716_esm.py`、出力 `D:\re\out\v716_esm.txt`。先行 `D:\re\v692_esm.py`（`D:\re\out\v692_esm.txt`、CLAS 111 名）。
- 命令: `FUN_0051BEC0`（`[+0x60]&1`）/ `FUN_0051BEF0`（`[+0x60]>>1&1`）/ `FUN_0051BED0`（`[+0x60]|=1` セッタ）、`FUN_00597340`（ClassMenu 一覧再構築, `0x597373 call 0x51BEC0`）、`0x51BEC0` caller 7 サイト。
- XML: `tools/BSAFileExtractor/extracted/menus/chargen/birthsign_menu.xml`（142 行）、`class_menu.xml`。
- 先行裁定: `tmp/re/v692_classmenu_rows.md`、`tmp/re/v261_clas_service_flags.md`、`tmp/re/v148_*`（CLAS DATA）、`tmp/re/v559_statsmenu_tabs_ruling.md`。

### `#224` / `t#021` への含意

- クラス選択は **bit0（`form+0x60` / DATA+0x28）の 21 件**を名前昇順で出す（v692 の移植指針どおり）。フラグは EXE の `0x51BEC0` 相当。
- 星座（birthsign）は **13 件・フラグ無し**。BirthSignMenu は単一表示で、選択機構は U-1 で要追試。
