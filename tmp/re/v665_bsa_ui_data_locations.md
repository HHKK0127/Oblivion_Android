id: v665
title: v665 BSA と UI データの所在（#217/#218/#224 の前提）
claim: v668 の結論（tmp/re/v668_skillsmenu_scope.md:90-93）と一致: EXE は chargen_skill_template（0xA6D758、参照は 0x5D6296 の 1 件）を引くが、データ側は skills_template。
status: confirmed
kind: 確定
targets: 0x70C, 0xA6D758, 0xF6B, 0xFC0, 0x150BB8, 0x28C, 0x2F6A7, 0x4028, 0x5D6296, 0x8E0, 0x9B2, 0xA4B
evidence: 本文参照
created: 2026-12-02
split: none
claims:
  - {target: -, status: hypothesis, text: "| `menus\\chargen` | 1 | 0x70C | フォルダ名 `menus\\chargen`（= ゲームパス `Data\\Menus\\CharGen\\`） |"}
  - {target: -, status: hypothesis, text: "| `race_sex_menu.xml` | 4 | 0xFC0 | chargen 人種/性別 |"}
  - {target: -, status: hypothesis, text: "| `skills_menu.xml` | 7 | 0xF6B | chargen 技能 |"}
  - {target: -, status: hypothesis, text: "| `birthsign_menu.xml` | 2 | 0x8E0 | chargen 星座 |"}
  - {target: -, status: hypothesis, text: "| `class_menu.xml` | 5 | 0xA4B | chargen クラス |"}
  - {target: -, status: hypothesis, text: "| `loading_menu.xml` | 4 | 0x9B2 | ローディング XML |"}
  - {target: -, status: hypothesis, text: "| `fonts` | 1 | 0x28C | フォルダ名 `fonts` |"}
  - {target: -, status: hypothesis, text: "| `.fnt` | 5 | 0xA7E | `kingthings_regular.fnt` 等 |"}
  - {target: -, status: hypothesis, text: "| `Kingthings` | 2 | 0x150BB8 | `Kingthings_Regular_0_Lod_A`（フォント用 TEX） |"}
  - {target: -, status: hypothesis, text: "| `Oblivion - Textures - Compressed.bsa`（1,217,817,848 B） | 1（first 0x2F6A7 → `textures\\menus\\loading`） | 23 |"}
  - {target: -, status: hypothesis, text: "| `DLCShiveringIsles - Textures.bsa`（312,806,750 B） | 1（first 0x4028 → `textures\\menus\\loading`） | 2 |"}
  - {target: -, status: hypothesis, text: "- `Oblivion - Misc.bsa` は全 7,229,551 B 走査で `chargen_skill_template` **0**（`v668_bsa_scan.py` も同じ: `skills_menu.xml -> 0xF6B count 7` / `chargen_skill_template -> NOT FOUND count 0`）。"}
  - {target: -, status: hypothesis, text: "- v668 の結論（`tmp/re/v668_skillsmenu_scope.md:90-93`）と一致: EXE は `chargen_skill_template`（`0xA6D758`、参照は `0x5D6296` の 1 件）を引くが、データ側は `skills_template`。"}
  - {target: -, status: hypothesis, text: "- N3（BSA 走査が空振りでないこと）: `Misc.bsa` 同一ファイルを「構造化パース（誤り）」と「生バイト走査（正）」の 2 手法で当てた。誤パースは XML 断片をファイル名として出力したが、生バイト走査は `menus\\chargen` 0x70C / `race_sex_menu.xml` 0xFC0 を再現。→ needle のヒットは実在で、パーサの取り違えではない `[BSA]`。"}
  - {target: -, status: hypothesis, text: "- `chargen_skill_template`（EXE `0xA6D758`）が有名無実か、実機で SkillsMenu の行が生成されるかは未確定（v668 U-1 継続）。本稿は「どのアーカイブにも無い」ことの確定まで。"}
値表: claims.tsv#36414-36428, targets.tsv

# v665 BSA と UI データの所在（#217/#218/#224 の前提）

- 目的: UI データ（chargen XML・フォント・ローディングテクスチャ）がどのアーカイブにあり、なぜアプリで読めていないかを確定する。
- 対象: アプリの BSA 探索コード（`app/src/main/cpp/`、読取のみ）と実インストール `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Data`。
- 来歴: `[コード]` = リポジトリの該当ファイル実読 / `[データ]` = Data 実ファイル列挙 / `[BSA]` = BSA 先頭部の生バイト走査 / `[抽出物]` = 既存抽出 `D:\Cargo\Other\Oblivion\BSA\bsa_Extraction\` / `[STATE]` = `STATE.md`。
- 成果物補助（`D:\re\`）: `v665_bsa_names.py`/`v665_bsa_names_out.txt`（全 22 BSA 先頭部の生バイト走査）、`v665_compare.py`/`v665_compare_out.txt`（コード 22 名 × Data 突合）、`v665_slices.py`。
- 注意: BSA の「フォルダ→ファイル」対応表の構造化パースは本稿では確定できなかった（後述 §未確定）。ファイル→アーカイブの対応は **生バイト走査 `[BSA]` ＋ 既存抽出物 `[抽出物]`** で示す。

---

## 事実

### 1. 探索する 22 名の一覧はコードのハードコード

`app/src/main/cpp/engine/renderer.cpp:3228-3251` に配列リテラルとして直書き。ESM や INI からは導出していない `[コード]`。

```
"Oblivion - Meshes.bsa", "Oblivion - Textures - Compressed.bsa", "Oblivion - Textures.bsa",
"Oblivion - Sounds.bsa", "Oblivion - Voices1.bsa", "Oblivion - Voices2.bsa",
"Oblivion - Misc.bsa", "DLCShiveringIsles - Meshes.bsa", "DLCShiveringIsles - Textures.bsa",
"DLCShiveringIsles - Textures - Compressed.bsa", "DLCShiveringIsles - Sounds.bsa",
"DLCShiveringIsles - Voices.bsa", "DLCShiveringIsles - Misc.bsa", "Knights.bsa",
"DLCBattlehornCastle.bsa", "DLCFrostcrag.bsa", "DLCHorseArmor.bsa", "DLCMehrunesRazor.bsa",
"DLCOrrery.bsa", "DLCSpellTomes.bsa", "DLCThievesDen.bsa", "DLCVileLair.bsa"
```

- 走査本体（`renderer.cpp:3256-3269`）: `if (!archivesLoaded) { for (const auto& bsa : bsaArchives) if (loadArchive(bsa)) loadedCount++; }`。**上限なし**、22 件すべてを回す `[コード]`。
- パス解決（`asset_manager.cpp:137-158`）: `fullPath = m_dataPath + "/" + bsaPath` → `BSArchive::open(fullPath)`。区切りは `/` 固定、ディレクトリ接頭は付かない `[コード]`。
- 参考（別経路）: INI 既定 `sArchiveList` は 6 件のみ（`system/oblivion_ini_defaults.cpp:73`）。`loadBSAArchives` はこの INI を参照しない `[コード]`。

### 2. 実インストール `Data` の実体 `[データ]`

`Data` 内のファイル（BSA 17 / ESP 11 / ESM 1 / TXT 2）:

| 種別 | 件数 | 名前 |
|---|---:|---|
| BSA | 17 | 下表 §3 の「PRESENT」 |
| ESM | 1 | `Oblivion.esm`（277,504,985 B） |
| ESP | 11 | `DLCBattlehornCastle` / `DLCFrostcrag` / `DLCHorseArmor` / `DLCMehrunesRazor` / `DLCOrrery` / `DLCShiveringIsles` / `DLCSpellTomes` / `DLCThievesDen` / `DLCVileLair` / `Knights` の `.esp` |
| TXT | 2 | `Credits.txt` / `DLCList.txt` |

- `DLCShiveringIsles.esp` は **85 B**（中身がほぼ無いダミー）`[データ]`。
- `Oblivion - Menus.bsa` は **存在しない** `[データ]`。

### 3. コード 22 名 × Data 突合（`v665_compare_out.txt`）`[コード/データ]`

IN LIST & PRESENT（17）:

```
Oblivion - Meshes.bsa / Oblivion - Textures - Compressed.bsa / Oblivion - Sounds.bsa
Oblivion - Voices1.bsa / Oblivion - Voices2.bsa / Oblivion - Misc.bsa
DLCShiveringIsles - Meshes.bsa / - Textures.bsa / - Sounds.bsa / - Voices.bsa
Knights.bsa / DLCBattlehornCastle.bsa / DLCFrostcrag.bsa / DLCHorseArmor.bsa
DLCOrrery.bsa / DLCThievesDen.bsa / DLCVileLair.bsa
```

IN LIST & ABSENT from Data（5）:

```
Oblivion - Textures.bsa
DLCShiveringIsles - Textures - Compressed.bsa
DLCShiveringIsles - Misc.bsa
DLCMehrunesRazor.bsa
DLCSpellTomes.bsa
```

- `reorderArchivesByPluginOrder`（`asset_manager.cpp:420-451`）は `SomeMod.esp → SomeMod.bsa` の名前対応で**読み込み済み**アーカイブを並べ替えるだけ。一覧の生成源ではない `[コード]`。

### 4. UI データの収録アーカイブ `[BSA/抽出物]`

`Oblivion - Misc.bsa`（7,229,551 B、md5 `2f5761282fb50ebc22ee3166fe097bf3`）を全バイト走査（`v665_bsa_names_out.txt`）:

| needle | count | first | 意味 |
|---|---:|---:|---|
| `menus\chargen` | 1 | 0x70C | フォルダ名 `menus\chargen`（= ゲームパス `Data\Menus\CharGen\`） |
| `race_sex_menu.xml` | 4 | 0xFC0 | chargen 人種/性別 |
| `skills_menu.xml` | 7 | 0xF6B | chargen 技能 |
| `birthsign_menu.xml` | 2 | 0x8E0 | chargen 星座 |
| `class_menu.xml` | 5 | 0xA4B | chargen クラス |
| `loading_menu.xml` | 4 | 0x9B2 | ローディング XML |
| `fonts` | 1 | 0x28C | フォルダ名 `fonts` |
| `.fnt` | 5 | 0xA7E | `kingthings_regular.fnt` 等 |
| `Kingthings` | 2 | 0x150BB8 | `Kingthings_Regular_0_Lod_A`（フォント用 TEX） |
| `.xml` | 758 | — | メニュー XML 群（`menus\` 配下） |

既存抽出物 `D:\Cargo\Other\Oblivion\BSA\bsa_Extraction\`（`[抽出物]`）でファイル名を確認:

- chargen XML: `menus\chargen\{race_sex_menu,skills_menu,class_menu,birthsign_menu}.xml`（`race_sex_menu.xml` 22,156 B / `skills_menu.xml` 17,943 B）。
- フォント: `fonts\{kingthings_regular,kingthings_shadowed,tahoma_bold_small,daedric_font,handwritten}.fnt` と同 `_0_lod_a.tex`。
- ローディング系 XML: `menus\{loading_menu,loading_ingame_menu,loading_bar_ingame_menu}.xml`。

ローディングのテクスチャ（フォルダ `textures\menus\loading`）`[BSA]`:

| アーカイブ | needle `menus\loading` | 「loading」を含む行 |
|---|---:|---:|
| `Oblivion - Textures - Compressed.bsa`（1,217,817,848 B） | 1（first 0x2F6A7 → `textures\menus\loading`） | 23 |
| `DLCShiveringIsles - Textures.bsa`（312,806,750 B） | 1（first 0x4028 → `textures\menus\loading`） | 2 |
| `Oblivion - Misc.bsa` | 0 | 36（XML テキスト内の "loading"） |

→ **ローディング画面の画像（フォルダ `textures\menus\loading`）は `Oblivion - Textures - Compressed.bsa` にある**（SI は `DLCShiveringIsles - Textures.bsa` に追加分）。アプリが使う `textures/ui/menus/loading__*.png` はこの系譜 `[データ]`。

### 5. `chargen_skill_template` は「どのアーカイブにも無い」`[BSA]`

- 全 22 BSA（存在する 17 件）の先頭 48 MB を生バイト走査。`chargen_skill_template` / `chargen_skill` / `chargen_class_template` / `chargen_template` のヒットはいずれも **0**。`skills_template` は `Oblivion - Misc.bsa` のみ 14、他 16 アーカイブは 0（`v665_slices_out.txt:184-201`）`[BSA]`。
- `Oblivion - Misc.bsa` は全 7,229,551 B 走査で `chargen_skill_template` **0**（`v668_bsa_scan.py` も同じ: `skills_menu.xml -> 0xF6B count 7` / `chargen_skill_template -> NOT FOUND count 0`）。
- 出荷 `skills_menu.xml` が定義する行テンプレートは `skills_template` のみ（`D:\re\skills_menu.xml:522` `<template name="skills_template">`）。
- v668 の結論（`tmp/re/v668_skillsmenu_scope.md:90-93`）と一致: EXE は `chargen_skill_template`（`0xA6D758`、参照は `0x5D6296` の 1 件）を引くが、データ側は `skills_template`。

### 6. `Menus.bsa` が一覧に無い理由

- `Data` に `Oblivion - Menus.bsa` は無い。22 名の一覧にも無い `[コード/データ]`。
- メニュー XML の実体は `Oblivion - Misc.bsa` の `menus\` 配下（§4、`.xml` 758 ヒット、`menus\chargen` フォルダ）`[BSA/抽出物]`。
- 原版 INI `sArchiveList` にも `Menus` アーカイブは無い（6 件: Meshes / Textures-Compressed / Sounds / Voices1 / Voices2 / Misc）`[コード]`。
- → **「一覧側の欠落」でも「パス解決の失敗」でもなく、そもそも `Menus.bsa` というアーカイブが存在しない**。メニューは Misc に入っている。

### 7. 「1 / 22」で止まる原因

- 走査は上限なしで 22 件全てを試す（§1）`[コード]`。→ 上限説は否定。
- パス解決は `m_dataPath + "/" + name`。Misc は実際に `[OK] Loaded BSA: Oblivion - Misc.bsa` で通っているので、解決自体は動く `[コード/STATE]`。
- アプリのデータ配置先は `filesDir/data`。中身は (a) APK 同梱 `assets/data/` の `.bsa`/`.esm`、または (b) Steam フォルダピッカーで選んだフォルダの `.bsa`/`.esm` を取り込む。`app/src/main/assets/data/` は **README.md のみで BSA は同梱されていない** `[コード/データ]`。
- 実機記録 `STATE.md:46`: 「`Oblivion - Menus.bsa` は Data に存在せず… Misc を入れて `Loaded 1 / 22`」。`STATE.md:42` で `pm clear` 後に端末へ戻したのは `Oblivion.esm`（＋手動で Misc）。
- → **原因は「不在」**。端末 `files/data` に 22 件中 1 件（Misc）しか置かれていない。上限でもパス解決でもない。
- 補足（別メカニズム候補）: BSA 走査は `if (!archivesLoaded)` で**1 回だけ**（`renderer.cpp:3256`）。ESM は `maybeRetryGameDataLoad()` で再試行するが、BSA は再走査しない。初回走査の後にファイルを足した場合、再起動するまで件数は増えない `[コード]`。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| 22 名の出所 | `renderer.cpp:3228-3251` のハードコード配列（ESM/INI 由来ではない） | `[コード]` |
| 実装との突合 | 22 中 17 が Data に存在、5 が不在 | `[コード/データ]` |
| chargen XML のアーカイブ | `Oblivion - Misc.bsa`（`menus\chargen\*.xml`） | `[BSA/抽出物]` |
| フォントのアーカイブ | `Oblivion - Misc.bsa`（`fonts\kingthings_regular.fnt` 等） | `[BSA/抽出物]` |
| ローディングテクスチャのアーカイブ | `Oblivion - Textures - Compressed.bsa`（`textures\menus\loading\`）。SI 分は `DLCShiveringIsles - Textures.bsa` | `[BSA]` |
| `chargen_skill_template` のアーカイブ | **存在する全アーカイブで 0 件**（Misc も全バイト 0）。データ側の名前は `skills_template` | `[BSA]` |
| Menus.bsa が一覧に無い理由 | 一覧欠落でもパス失敗でもなく、**そのようなアーカイブが存在しない**（メニューは Misc 内） | `[コード/データ/BSA]` |
| 1 / 22 で止まる原因 | **不在**（端末 `files/data` に 1 件のみ）。上限なし・パスは通る。BSA 走査は 1 回だけなので追加後は再起動が要る | `[コード/STATE]` |

---

## 陰性対照

- N1（一覧にあるが実ファイルに無い）: `Oblivion - Textures.bsa`。22 名に含まれるが Data に無い。同じく `DLCShiveringIsles - Textures - Compressed.bsa` / `DLCShiveringIsles - Misc.bsa` / `DLCMehrunesRazor.bsa` / `DLCSpellTomes.bsa` も不在。→ **コード一覧は実出荷より広く、最大でも 17/22 しか埋まらない** `[コード/データ]`。
- N2（実ファイルにあるが一覧に無い）: `Oblivion.esm`（Data に存在、22 名の BSA 一覧に無い。ESM は別経路 `extractEsmFromArchive` で読む）。加えて `DLCMehrunesRazor.esp` / `DLCSpellTomes.esp` は存在するが、対応する `.bsa` は存在しない（＝ESP あり／BSA なしの自然な対照）`[コード/データ]`。
- N3（BSA 走査が空振りでないこと）: `Misc.bsa` 同一ファイルを「構造化パース（誤り）」と「生バイト走査（正）」の 2 手法で当てた。誤パースは XML 断片をファイル名として出力したが、生バイト走査は `menus\chargen` 0x70C / `race_sex_menu.xml` 0xFC0 を再現。→ needle のヒットは実在で、パーサの取り違えではない `[BSA]`。
- N4（`chargen_skill_template` 不在が版差でないこと）: 0 件は Misc 全バイト＋他 BSA 先頭で一貫。v668 は Steam/DISC 3 コピー md5 一致を報告済み `[BSA/抽出物]`。

---

## 未確定

- BSA の「フォルダ→ファイル」対応表（各 folder レコードの `count`/`offset` の指す先）を構造化パースで確定できなかった。`Misc.bsa` のヘッダは folders=10 files=115 を返し、生バイト検索ではフォルダ名とファイル名が名前ブロックに混在して並ぶが（`v665_slices_out.txt`）、本稿の簡易パーサ（folder 名をレコード順に連続と仮定）は取り違えて誤出力した（`v665_bsa_dump_out.txt` は未採用）。ファイル→アーカイブの対応は生バイト走査と既存抽出物で代替した。→ `textures\menus\loading\` の**個別ファイル名一覧**は未取得（「フォルダ `textures\menus\loading` が Textures-Compressed にある」までが確定）。
- 端末実機の `files/data` の中身そのものは本稿では列挙していない（`STATE.md` の記述に依拠）。「1/22」は `STATE.md:46` の記録値。
- `Oblivion - Textures.bsa`（非圧縮）が Steam 版で常に不在なのが配布差か版差かは未確定（Data には圧縮版のみ）。
- `chargen_skill_template`（EXE `0xA6D758`）が有名無実か、実機で SkillsMenu の行が生成されるかは未確定（v668 U-1 継続）。本稿は「どのアーカイブにも無い」ことの確定まで。
