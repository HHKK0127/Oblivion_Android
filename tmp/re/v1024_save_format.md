id: v1024
title: v1024 — セーブ形式（TES4SAVEGAME / .ess）独立解析（W3・v923/v1021 母集団外）
claim: v923/v1021 の 40 部分系には含まれないセーブ形式を独立トラックとして棚卸しした。実 .ess 1 件（836,742 B、MD5 fc32efaeb90d26141d3dc4a325ac10e7、v320 検体と同一）を読み取り専用で再検証し、TES4SAVEGAME ヘッダ（38 B + 名前 2 本 + thumb）、version ゲート 0x52/0x38/0x34/0x1D/0x2E/0x5B と文書記載値の不一致、payload の masters/dir/2 表/5,527 change レコード/trailer/index/WorldSpace 配列、無圧縮 1 サンプルを確定した。現行 app は OBLV 独自形式 v5 で、.ess 互換層・change form・REF 変更状態は未実装である。残点は主に save#2・別検体・旧版・CON・payload 内訳の実データ待ちで、1 本に収まるため分割しない。
status: confirmed
kind: 裁定
targets: 0x45DBC0, 0x464AB0, 0x45D5F0, 0x465130, 0x465860, 0x461680, 0x45E220, 0x462280, 0x45FB50, 0x679480, 0x679630, 0x45F2E0, 0x45D920, 0x45B300, 0x464320, 0x453A90, 0x45E6A0, 0x4302B0, 0x42FF80, 0x430030
evidence: 確定(命令), 確定(データ), 確定(ソース), 部分確定, 推定, 未確定
created: 2026-12-20
split: none

# v1024 — セーブ形式（TES4SAVEGAME / .ess）独立解析（W3・v923/v1021 母集団外）

計測日: 2026-12-20。read-only 解析。`app/`・`rust/` は編集していない。commit なし。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。
参照: `docs/RE_EXE_REPORT.md` §27、`tmp/re/v303`〜`v356` の ESS 系、`tmp/re/v529_save_pipeline_ruling.md`、`tmp/re/s58_save.md`、`docs/todo.md` #039/#046/#157/#163〜#168、tsumugi #39/#40/#46/#319。
判定語: `[確定(命令)]` = EXE 命令・既存逆アセンブル証跡、`[確定(データ)]` = 実 .ess 再読取、`[確定(ソース)]` = app ソース読取、`[部分確定]` / `[推定]` / `[未確定]` / `[確定負]`。本日の再実行は「検体のハッシュ・ヘッダ・payload 歩行の再計測」と「repo 内文書・app ソースの突合」に限る。EXE 命令の再逆アセンブルは行わず、既存成果物の命令証跡を引用した（引用箇所を各表の evidence に明示）。

## 0. 前提の訂正（検体の有無）と再現確認

- 依頼文の前提「実際の .ess 検体が無い」は **2026-12-20 時点では不成立**。v313（2026-11-07 午前）は 8 系統検索で不在を確定したが、同日ユーザーが Oblivion を起動して 1 件保存し、v320 が解析済み（tsumugi #39 note）。現在も原本が存在し、ハッシュは v320 と完全一致した。`[確定(データ)]`
- 原本: `/mnt/c/Users/hiroki.kogarumai/OneDrive - 関東航空計器株式会社/ドキュメント/My Games/Oblivion/Saves/Save 1 - None - Imperial Prison, Level 1, Playing Time 00.01.11.ess`
- 再計測結果: size `836742`、md5 `fc32efaeb90d26141d3dc4a325ac10e7`、sha256 `3c03f43af047a9066655c61d39230b8e405f56cfe3ee2cd2afe77016234ad627`。v320 §1.1 の値と一致。`[確定(データ)]`
- 実行コマンド（read-only）:
  ```bash
  md5sum /mnt/d/re/Oblivion.exe
  md5sum "/mnt/c/Users/hiroki.kogarumai/OneDrive - 関東航空計器株式会社/ドキュメント/My Games/Oblivion/Saves/Save 1 - None - Imperial Prison, Level 1, Playing Time 00.01.11.ess"
  sha256sum "<同上>"
  python3 - <<'EOF'  # ヘッダ・masters・dir・2 表・5,527 レコード歩行・trailer/index/末尾の再計測
  # struct.unpack_from で §2 の offset を読み、o=150364 から 822976 まで 12+tailSize で歩行
  EOF
  ```
- 再計測値: magic `TES4SAVEGAME`、byte12=0、byte13=0x7d、u32@30=125、u32@34=147521（`38+size=147559`）、u32@38=1、name1=`None\0`（5 B）、level=1、name2=`Imperial Prison\0`（16 B）、f32@67=1.0423610、u32@71=71015 ms、SYSTEMTIME@14=(2026,11,6,7,5,20,22,318)、SYSTEMTIME@75=(2026,11,6,7,14,20,22,318)、thumb size=147464 / w=256 / h=192、masters=11 件（終端 147753）、dir=(822982,5527)、表① count=95（終端 148555）、表② count=212（終端 150364）、records=5527（終端 822976）、trailer 6 B=`02 00 00 00 00 00`、index count=3437（終端 836734）、末尾 8 B=`01 00 00 00 00 00 00 00`。`[確定(データ)]`
- v1021/v923 の 40 部分系 TSV にセーブ形式の行が無いのは母集団外であり、計測不能ではない。本件は母集団を作り直さず独立トラックとして 1 回だけ解析した。`[確定(記録)]`

## 1. 既存セーブ形式解析の棚卸し

| 出典 | 範囲 | 既確定（本報告で再導出しない） | 残点・注記 |
|---|---|---|---|
| `tmp/re/s58_save.md` | 初期 save/load 静的解析（0x465130/0x465860、ヘッダ、autosave、quicksave） | マジック・ヘッダ概要、セーブ/ロード呼出元、オートセーブ bool 設定、クイックセーブ配線 | 初期版の一部は後続で訂正。§2.4 の「`+0x94` を GUID と表記」等は v307/v309 の SYSTEMTIME 確定を優先する |
| `tmp/re/v303_ref_change_state_assessment.md` / `v304_ref_change_state_evidence.md` | REF 変更状態の評価と CHANGE_* 棚卸し | 67 `CHANGE_*` ラベル・単一 formatter `FUN_00453A90`、66 変更状態カタログ、保存レコードに 4cc サブレコード名なし、zlib 静的リンク | 変更レコード payload の全バイト境界は実データ待ちだった（v320 後も formType 内訳の先まで） |
| `tmp/re/v305_ess_record_evidence.md` / `v307_saveheader_residuals.md` / `v309_saveheader_followup.md` | ヘッダ I/O、version ゲート、ストリーム層、size 式、名前/thumb | `FUN_45DBC0`（読）・`FUN_464AB0`（書）、`TES4SAVEGAME`、ゲート 0x38/0x34/0x1D/0x2E/0x52、size=`0x24+len1+len2+thumb`、`FUN_45D5F0` 10 引数・F1〜F10 順、`+0x94` SYSTEMTIME、`+0xA4` version、`'CON '` 分岐、CRT stdio+自前バッファ | v305 の band 内 0x1C/0x37/0x51 不在、raw 579 の再現不能は v309 で整理済み |
| `tmp/re/v312_phase2_gate_verification.md` / `v315` / `v317` / `v319` / `v335` | 変更レコード枠・pass2・formatter 対比・formType 名表 | 12 B レコード枠、formType 0x23=NPC_/0x30=CELL/0x31=REFR/0x32=ACHR/0x33=ACRE/0x35=WRLD の名表 `0xB05E04`、`+9` は version byte 候補、loader は `+9` を型分岐に使わず pass-through、tail==0 失敗は entry 生存 | `+9` の最終命名と payload 内訳は実検体・追加解析依存。v319 は「typeID」旧称を version 寄りに裁定 |
| `tmp/re/v313_save_ess_boundary_followup.md` / `v316_v313_residuals.md` | スロット・名前生成・counter・thumb・XBox 変換 | `FUN_45B300` ctor、`+0x154`=FILETIME cache valid、`+0x88`=offset38 counter、名前書式 `Save %i - %s - %s, Level %i, Playing Time %02i.%02i.%02i`、`FUN_45D5F0` 読取 caller 4 件（ロードは thumb を読まない）、`FUN_45E6A0`=XBoxSaves→.ess 変換 | v313 時点は検体不在。後に v320 が実検体で thumb=256x192 を確定（v313 の 256x256 推定を訂正） |
| `tmp/re/v320_ess_dynamic_phaseA.md` | 実 .ess 1 件のファイル側 Phase A（12 probe） | 836,742 B 検体、ヘッダ全境界、無圧縮、masters/dir/表①/中間/表②/5,527 records/trailer/index/footer、formType 分布、thumb 256x192 RGB24 候補 | 残点 12 件（表の意味・save#2・RGB/BGR・Δ0x1C 等） |
| `tmp/re/v328_ess_phaseB_ruling.md` | Phase B 12 件（P1〜P12） | loader の 12 B 単一 read、flags 別 payload 読取サイズ（4/6/0xC/0x24/0x2C/可変）、pass2 bit27 ゲート、frame 分解、dir/trailer/index writer、`+0x94` 更新ゲート、F5 日数 float | 残点 10 件。P3 の index=[+0x78] は後に v334/v339 が訂正 |
| `tmp/re/v334_ess_next_bundle_T_ruling.md` / `v338_plus_residuals_ruling.md` / `v339_ess_next_bundle_V_ruling.md` | trailer 6 B、dir、45E220 配列、`[B333A0]=TES` | trailer=`u32 size=2`+`u16 count=0`、45E220 は第1配列 3,437（Numeric ID Array）と第2配列 1 件 0（WorldSpace ID Array）を EOF まで出力。dir[0]=index 開始、dir[1]=5,527 | dir[1] の count/formID 二重解釈、GLOB/GMST 表の正式命名、dir[0] 上流は未確定 |
| `tmp/re/v529_save_pipeline_ruling.md` | 保存系の縦の並び（TESFile と TESSaveLoadGame） | `+0x20`/`+0x2C` は `TESFile` の 20 B ヘッダ保存、`[0xB33B00]=TESSaveLoadGame`、`[0xB05E20]='GRUP'`、manager cursor `+0x14` | これは plugin `TESFile` 側の記録保存経路であり、`.ess` の 12 B change レコード枠とは別層。混同しない注記として採用 |
| `tmp/re/v341_v337_v339_next_bundle_W_ruling.md` / `v343_bundle_X_ruling.md` | 679xxx Temp Effects、`TESSaveLoadGame::SaveGameData`、LoadGame 引数 | 679480/679630 の size/count 契約、Temp Effects 要素=BSTempEffect 系、`0x45F7A0=SaveGameData`、LoadGame の arg1 は死引数 | 容器クラス名・個別要素の実データは未確定 |
| `docs/RE_EXE_REPORT.md` §27 | 正典の逆コンパイル要約 | スロット 0x160、TES4SAVEGAME、ヘッダ順、`header_field_reader`、`ess_file_obj_load` 非パーサ | §1.3 の文書矛盾を参照。v307/v309/v313 の訂正を正とする |
| `docs/todo.md` #039/#040/#046/#157/#163〜#168、tsumugi #39/#319 | 追跡・外部確認 | 実 .ess 取得済み・Phase A 済み、docs 反映候補、#319 の母集団外扱い | 本稿で v1024 として集約。個別チケットの close は親が判断 |
| `tmp/re/ess_phaseA_probe.py` / `ess_sample_inspect.py` | 読取専用観測ツール | Phase A の生観測・既知ヘッダ照合 | `ess_sample_inspect.py` は初期の field 順誤りを注記で訂正済み |
| `tmp/re/v244`〜`v253` / `v957_port_saveslot_residuals6.md` | 移植セーブスロット UI/メニュー | スロット一覧・メニュー・パネル系 | ファイル形式解析ではないため本稿の形式確定からは除外（境界注記） |

---

## 2. 確定した構造（静的解析＋実検体 1 件）

### 2.1 ファイルシグネチャとヘッダ（`[確定(命令)]` + `[確定(データ)]`）

書き手 `FUN_464AB0`（0x464AB0..0x465130、ヘッダ書出、呼出元 0x465228 の 1 件）、読み手 `FUN_45DBC0`（0x45DBC0..0x45DE30、ヘッダ前半）と `FUN_45D5F0`（0x45D5F0..0x45D919、10 引数、残りフィールド）。`[確定(命令)]`（v305/v307/v309/v313）。

| 開始 offset | 長さ | ファイル上の値（検体） | 書き手/読み手の意味 | 判定 |
|---:|---:|---|---|---|
| 0 | 12 | `TES4SAVEGAME` | マジック。`.rdata` 0xA38FA0、`FUN_45DBC0` と `FUN_464AB0` の 2 参照のみ | `[確定(命令+データ)]` |
| 12 | 1 | `0x00` | オブジェクト `this+0x70`（書き手は 0 固定）。バイト列としては 12 B マジック直後の NUL に見えるが、実体は独立 1 B フィールド | `[確定(命令+データ)]` |
| 13 | 1 | `0x7D` (125) | `this+0x71` = ファイル version byte。`FUN_45DBC0` が `this+0x7C` へ転送 | `[確定(命令+データ)]` |
| 14 | 16 | SYSTEMTIME (2026,11,6,7,5,20,22,318) | `this+0x94`。version >= 0x52 で読む。`GetSystemTime` 由来の UTC 帯（v328 P6/P10） | `[確定(命令+データ)]` |
| 30 | 4 | `125` (0x7D) | `this+0xA4` u32 version。version >= 0x52 で読む。書き手は `+0xA4==0` のとき `GetSystemTime` を更新して 125 を入れるゲート | `[確定(命令+データ)]` |
| 34 | 4 | `147521` | size = `0x24 + len1 + len2 + thumb`。`38 + size = 147559` = ヘッダ+thumb 終端。ファイル総長とは一致しない | `[確定(命令+データ)]` |
| 38 | 4 | `1` | F1 counter = `[SaveGame+0x88]`。通常保存は書出後に +1、quicksave/autosave は 0 書出・非増加。0 なら `FUN_464320` が max(ファイル名連番, ヘッダ F1)+1 で再計算 | `[確定(命令+データ)]` |
| 42 | 1 | `5` | F2 name1 長（`strlen+1`、NUL 含む） | `[確定(命令+データ)]` |
| 43 | 5 | `None\0` | F2 name1 本体。`FUN_4DA2A0` 経由（TESFullName） | `[確定(命令+データ)]` |
| 48 | 2 | `1` | F3 u16 Level。version >= 0x34、未満は 0。`0x5E1FD0`→`0x4677F0` | `[確定(命令+データ)]` |
| 50 | 1 | `16` | F4 name2 長（NUL 含む） | `[確定(命令+データ)]` |
| 51 | 16 | `Imperial Prison\0` | F4 name2 本体。`0x4DE8D0` 経由。len=0 は既定文字列 `[0xB38728]` | `[確定(命令+データ)]` |
| 67 | 4 | `1.0423610` f32 | F5 経過ゲーム日数 float。`[0xB332E0]` 時→日（÷24.0）由来 | `[確定(命令+データ)]` |
| 71 | 4 | `71015` ms | F6 遊戯時間 ms。version >= 0x1D、未満は 0。ファイル名の `00.01.11`（秒切捨）と一致 | `[確定(命令+データ)]` |
| 75 | 16 | SYSTEMTIME (2026,11,6,7,14,20,22,318) | F7 ローカル時刻。`GetLocalTime`。version < 0x38 は `0x4301A0` がファイル mtime→FileTimeToSystemTime→SystemTimeToTzSpecificLocalTime で補完 | `[確定(命令+データ)]` |
| 91 | 4 | `147464` | F8 thumb size = pixels + 8 = `8 + 256*192*3` | `[確定(命令+データ)]` |
| 95 | 4 | `256` | thumb width（writer 初期値 0x100、reader は 2 つ目の u32 を h として読む） | `[確定(命令+データ)]` |
| 99 | 4 | `192` | thumb height | `[確定(命令+データ)]` |
| 103 | 147456 | 生ピクセル | 256×192×3 B。RGB24 候補。チャンネル順 RGB/BGR は未確定 | `[確定(データ)]` / 順序 `[未確定]` |
| 147559 | - | - | ヘッダ+thumb 終端。以降 payload | `[確定(データ)]` |

- ヘッダの書き出し順は F1→F2→F3→F4→F5→F6→F7→F8（`FUN_45D5F0` の F1〜F10 読取順と 1:1。F9/F10 は thumb 幅・高さ/配列）。`[確定(命令)]`（v313 §項目5）
- **version ゲート（実命令の即値）**: `[確定(命令)]`（v305 §2.4、v307 残点4/5、v309 項目5、v313 §項目5、v316 §4-9）

```text
gate     site VA                        object             effect
>=0x52   0x45DCD0 / 0x45DD38            FUN_45DBC0         +0x94 16B と +0xA4 4B を file 14..33 から読む。未満は -1 埋め、size は offset14 から読む
>=0x38   0x45D67E/699/7B6/7DB          FUN_45D5F0         F1 counter u32 を読む（未満 0）。F7 16B を file から読む（未満 0x4301A0 の mtime 補完）
>=0x34   0x45D6DF                       FUN_45D5F0         F3 Level u16 を読む（未満 0）
>=0x1D   0x45D791                       FUN_45D5F0         F6 playtime u32 を読む（未満 0）。docs §27.2 の "> 0x1c" と同じ境界
>=0x2E   0x45D84A                       FUN_45D5F0         F9/F10 経路で ver<0x2E のときだけ +0x24 を skip
>=0x5B   0x465DE4/0x465DEE              FUN_465860         ロードの payload/cell cursor 分岐（4/6/12 B）。ほか 459AF0/460BC0/45BB00 caller も 0x5B で分岐
その他   0x462B20 (0x21/0x53/0x79)       FUN_462B20         Quick Keys/HUD Reticle/Interface 系の版差
その他   0x45FC60 (0x25/0x27/0x5E)       FUN_45FC60         Temp Effects List 系の版差
現行     0x7D=125                       writer/読取        検体の byte13=0x7D、u32@30=125。0x7E はロードエラー、0x7D 超は版数差メッセージ経路（s58/v319、一部 [部分確定]）
```

- **文書と実命令の不一致**: `docs/RE_EXE_REPORT.md` §27.2 は閾値 `0x1c/0x2e/0x34/0x37/0x38/0x51/0x52` を列挙するが、v305 の band 0x440000〜0x470000 の命令境界検証では `+0x7C` 比較即値は 0x38/0x34/0x1D/0x2E/0x52 のみで、0x1C/0x37/0x51 は該当なし。0x1C/0x37 は文書側の不等号表記（`> 0x1c` / `> 0x37`）に対応し、実即値は 0x1D/0x38。0x51 は本帯に根拠が見当たらない（v305 は「該当なし [確定]」）。`[確定(命令)]`（文書矛盾は未編集・本稿で記録のみ）
- 文書の他の不一致: §27.1 の `+0x154`「意味は未確定」は v313 が FILETIME cache valid flag と確定。§27.2 の `'CON '`「デバイス名の誤検出として 0xd000 で弾く」は、v307/v313 の実命令（一致時 `seek(0xD000, SEEK_SET)` で 12 B 再読し TES4SAVEGAME を再検査）と表現が食い違う。§27.4 の `ess_file_obj_load` 非パーサ注記は維持。`[確定(命令)]` / 文書側は未編集。

### 2.2 payload のセクション構造（検体 836,742 B の実測）

開始 147,559（ヘッダ+thumb 終端）から 836,742 まで。`[確定(データ)]`（本日再計測）＋ writer 証跡 `[確定(命令)]`。

| 範囲 | 長さ | 内容 | 判定 |
|---|---:|---|---|
| 147559..147753 | 194 | **masters/plugin リスト**: `u8 count=11` + 11×(u8 len + ANSI 名)。`Oblivion.esm`, `Knights.esp`, `DLCBattlehornCastle.esp`, `DLCMehrunesRazor.esp`, `DLCSpellTomes.esp`, `DLCShiveringIsles.esp`, `DLCOrrery.esp`, `DLCHorseArmor.esp`, `DLCVileLair.esp`, `DLCFrostcrag.esp`, `DLCThievesDen.esp` | `[確定(データ)]` |
| 147753..147761 | 8 | **dir**: u32 `822982`（45E220 第1配列の開始 offset）+ u32 `5527`（change レコード数と一致）。writer `0x462290` が `[[0xB33A98]+0x8C0]` を dir[0]、`0x4622D2` が `[[0xB333A0]+0x74]+0xC` を dir[1] として書く | 値・writer `[確定(命令+データ)]`、dir[1] の count/formID 二重解釈は `[部分確定]` |
| 147761..147793 | 32 | `00 08 00 FF` / u32 60 / u32 0 / u32 -1 / formID `0x0001FBB9` / f32×3 (1406.9, -54.42, -107.59)。`FUN_462280` 冒頭の u32 群 + `[Player]+0x2C..` の f32×3 位置と formID（parent cell/worldspace 候補） | `[部分確定]`（浮動小数 3 連は位置候補、変数意味は未確定） |
| 147793..148555 | 762 | **表①**: u16 count=95 + 95×(u32 id, f32 val)、id 1..95 連続。`FUN_462280` → `0x462456` `0x441000` (TES) → u16 count → `0x4410D0` buffer | 境界 `[確定]`、GLOB/GMST の正式名 `[未確定]` |
| 148555..148666 | 111 | 中間セクション: u32 8 / f32≈2.0 / u16 16 / f32 1.938 / 0 / -1 … / u32 1003 / u16 1700 等。`FUN_462280` のセクション連鎖途中（'TES Class' 等のログ候補） | 境界・連鎖位置 `[部分確定]`、値の 1:1 対応 `[未確定]` |
| 148666..150364 | 1698 | **表②**: u16 count=212 + 212×(u32 id 97..308 連続, f32 値)。終端 150,364 が change レコード起点と完全一致 | 境界 `[確定]`、正式名 `[未確定]` |
| 150364..822976 | 672612 | **change レコード連鎖 = 5,527 件**。1 件 = `[formID u32][formType u8][changeFlags u32][+9 u8][tailSize u16][tail payload tailSize B]`（12 B + payload）。`+9` は 5,527/5,527 が `0x7D`。formType 分布: 0x23=1,680 / 0x30=186 / 0x31=1,015 / 0x32=2,038 / 0x33=334 / 0x3B=274。`0xB05E04` 名表で 0x23=NPC_, 0x30=CELL, 0x31=REFR, 0x32=ACHR, 0x33=ACRE（0x3B は quest と v320 が記載） | 外枠・連鎖 `[確定(データ+命令)]`、個別 payload 内訳 `[未確定]` |
| 822976..822982 | 6 | **trailer**: `u32 2`（`0x679480` の size、空リスト時 2）+ `u16 0`（`0x679630` の u16 count、空リスト時 0）。`0x45FB50` 経路 | `[確定(命令+データ)]`（v328/v339） |
| 822982..836734 | 13752 | **45E220 第1配列（Numeric ID Array）**: u32 count=3,437 + 3,437×u32 entries。dir[0] と開始 offset が一致 | `[確定(命令+データ)]`（v339 item3） |
| 836734..836742 | 8 | **45E220 第2配列（WorldSpace ID Array）**: u32 count=1 + entry `0`。v320 が footer と呼んだ 8 B の正体 | `[確定(命令+データ)]`（v339 item3） |

- **圧縮**: 本サンプルは無圧縮（zlib 候補 44 件全滅、raw deflate 4,273 試行 0、エントロピー ≥7.0 0 件、payload に `Oblivion.esm` 等が平文）。EXE には zlib 1.2.1 が静的リンクされ、COMP/DECOMP/SCON 等のチャンクマジックは存在しない。`.ess` の他条件で圧縮が掛かるかは `[未確定]`（この検体では無圧縮 `[確定(データ)]`）。`[確定(データ+命令)]`
- **CON 経路**: `FUN_45DBC0` は先頭 4 B が `'CON '` なら `seek(0xD000, SEEK_SET)` して 12 B を再読し TES4SAVEGAME を検査する。`FUN_45E6A0` は `XBoxSaves\*.*` を列挙し `seek(0xD000)` 後に初回 0xA9000/以降 0xAA000 を読み、`seek(+0x4000 / +0x2000, SEEK_CUR)` で進めながら `.ess` へ変換する別経路（PC 用の `.ess` ヘッダ読取とは独立）。検体は 0xD000 が thumb pixels 内部で構造を持たないため、PC `.ess` は CON seek 非該当。`[確定(命令+データ)]`
- **書き手の dry-run と保存ガード**: `FUN_465130` の mode は定数 0、続行条件は `dry || 0x452330() || name=="autosave"`。`[SaveGame+0x18]>>9 & 1`（dry）のときは実書込の代わりにサイズ計上のみで、counter は dry でも +1。bit9 を立てる静的経路は帯内走査で 0 件（`[部分確定]`、動的未確認）。`[確定(命令)]`（v313/v316）

### 2.3 セーブ時とロード時の差分（コールドパス）

| 項目 | セーブ（`FUN_464AB0` / `FUN_465130`） | ロード（`FUN_465860` / `FUN_45DBC0` / `FUN_45D5F0`） | 判定 |
|---|---|---|---|
| ヘッダ前半 | 12 B magic + 2 B + 16 B SYSTEMTIME + 4 B version + 4 B size を書く | 12 B magic と 2 B、version>=0x52 で 16 B + 4 B を読み、size 4 B を読む | `[確定(命令)]` |
| version 書出 | `this+0x70=0`、`this+0x71=this+0x7C=0x7D` を設定 | ファイル byte を `this+0x70/0x71`、byte13 を `this+0x7C` へ。0x7E エラー/版数差警告 | `[確定(命令)]` / 0x7D 超警告条件は `[部分確定]` |
| F1 counter | 通常は `+0x88` を書いて +1。quicksave/autosave は 0 書出・非増加 | ロードの `FUN_45D5F0` は arg3=0 で F1 を読まない（スキップのみ） | `[確定(命令)]` |
| F2/F3/F4/F5/F6/F7/F8 | F1〜F8 を順に書く。F7 は保存ごとに `GetLocalTime` | arg4=name1、arg5=level、arg7=F5、arg9=playtime を読み、name2/F7/thumb は arg=0 で読まない | `[確定(命令)]` |
| thumb | F8 size + w/h + pixels（RGB24 候補）を書く | `FUN_465860` は arg10=0 で thumb を読まない。`FUN_4610F0` のみ arg10 非 0 で読む（受け先型は `[部分確定]`） | `[確定(命令)]` |
| `+0x94` 更新 | `+0xA4==0` のときだけ `GetSystemTime` で更新し `+0xA4=125`。2 回目保存で固定されるかは未観測 | ファイルの `+0x94/+0xA4` を読む | ゲート `[確定(命令)]`、save#2 実効 `[未確定]` |
| payload | 先頭に masters、dir、表、change 連鎖、trailer、45E220 配列を書く（`FUN_462280` 等） | ヘッダ後に masters/table/change 連鎖を順に読み、`0x465C88` 等で 12 B レコードを読む | 外枠 `[確定(命令+データ)]`、全 payload 意味 `[未確定]` |
| 読み書きレコード枠 | `FUN_465130` は 12 B レコードヘッダを書く（+9 は version、tail≠0 では旧 tail b3 を上書き） | `0x465C88` は `push 0xC` の単一 read。12 B を `[esp+0x1C..0x27]` に格納し、`+9` は typeID 分岐に使わず tail ヘッダへ pass-through | `[確定(命令)]`（v328/v335/v319） |

### 2.4 動的データ（アクター・クエスト・インベントリ・MOD 等）の静的確定範囲

- **MOD/プラグイン**: 検体の masters リスト 11 件を `u8 count + len-prefixed 名` で確認。保存側ワールドのプラグイン一覧を書く経路であり、ESM からのロード順解決そのものは app 側 `esm_reader` の責務。`[確定(データ)]`（本サンプル 1 件のみ、他構成の count/順序は未検証）
- **アクター/NPC/クリーチャー**: change 連鎖に formType `0x23`（NPC_）1,680 件、`0x24`（CREA）は検体 0 件。formatter 側には `CHANGE_NPC_FAME/SKILLS/COMBATSTYLE`、`CHANGE_CREATURE_*`、`CHANGE_ACTOR_*` 等のラベル群（67 件）があるが、各 changeFlags bit と tail payload のバイト対応は全型では確定していない。外枠 `[確定]`、個別 payload `[未確定]`。
- **クエスト**: formType `0x3B` が 274 件（v320 が quest と記載）。独立セクションではなく change 連鎖内。`CHANGE_QUEST_FLAGS/STAGES/SCRIPT` のラベルは formatter で確認済み。payload 内容とステージ値のデコードは `[未確定]`。
- **セル/ワールド**: formType `0x30`（CELL）186 件。`CHANGE_CELL_FLAGS/SEENDATA/DETACHTIME/CREATED/PATHGRID_MODIFIED/FULLNAME/OWNERSHIP` 等のラベルあり。pass2 の created 系は bit31 で 44 B（0x2C）読取、bit31 無しは GetForm 失敗時に台帳 tail+4 から 44 B 再構成、28 B（0x1C）固定読取は load 側に存在しない。検体には bit31 立ち entry が 0 件のため 44 B 実例は未観測。`[部分確定]` / `[未確定]`
- **インベントリ/装備**: formatter ラベル `CHANGE_REFR_INVENTORY`、`CHANGE_ACTOR_EQUIPMENT`、`CHANGE_OBJECT_EXTRA_*` は確認できるが、change 連鎖内のインベントリ差/装備差の payload を実際にパースした確定境界はない。`[部分確定]`（ラベル存在）/ `[未確定]`（バイト配置・実例）
- **派生/生成オブジェクト（created）**: formType `0x31/0x32/0x33`（REFR/ACHR/ACRE）が計 3,387 件。pass2 の bit27 外周ゲート、bit3 単独→`0x452DF0` 削除、bit3+他→bit11 翻訳・tail 再発行（Δ=0x1C/0x2C 除去）、tail==0 探索失敗は entry 生存。`+0x1C` の load 側直接対応は無く、実例も検体に無い。`[確定(命令)]` / 実データ `[未確定]`
- **Temp Effects / Havok / AttachedAnimation**: `SaveQueuedHavokData`（`FUN_45D220`）・`SaveQueuedAttachedAnimation`（`FUN_45D390`）の呼出枠は確定。Temp Effects の trailer 6 B（size=2, count=0）と BSTempEffect 系要素の型まで確定。実検体の個別エフェクト内容は 0 件で、別検体照合が必要。`[確定(命令)]` / 実内容 `[未確定]`
- **グローバル変数/スクリプト**: 表①（count 95, ids 1..95）と表②（count 212, ids 97..308）の境界は確定。GLOB/GMST の正式分類と値の意味は未確定。スクリプトグローバルは formatter の change 状態群とは別に、表/セクション連鎖側の未同定要素が残る。`[部分確定]`

---

## 3. 現行 `app/` セーブ実装との差分

現行実装は原作 `.ess` ではなく、独自の `OBLV` 形式（`app/src/main/cpp/save_system/save_format_version.h`、`save_manager.cpp`、`save_slot_manager.cpp`）である。`[確定(ソース)]`

| 項目 | 原作 `.ess`（確定範囲） | 現行 `app/` | 差分判定 |
|---|---|---|---|
| ファイル名/拡張子 | `%s%s%s.ess`、`Save N - name1 - name2, Level L, Playing Time HH.MM.SS`、`*.ess` を都度列挙 | `.sav` 固定（`autosave.sav`, `quicksave.sav`, `slot_N.sav`）、固定 12 スロットを列挙 | 非互換。原作の可変スロット発見・名前書式なし |
| マジック | `TES4SAVEGAME` 12 B | `OBLV` = `0x4F424C56`、4 B | 非互換 |
| ヘッダ | 可変長（38 B + 名前 2 + thumb、version バイト 0x7D、SYSTEMTIME UTC/local、size、counter、level、playtime、days、thumb） | 固定 72 B `SaveHeader`（magic/formatVersion/gameVersion/timestamp/checksum/payloadSize/slotIndex/slotName[32]/playerLevel/playTimeSeconds） | 非互換。SYSTEMTIME/thumb/counter/名前長可変構造なし |
| version ゲート | 0x52/0x38/0x34/0x1D/0x2E/0x5B ほか、`0x7D` 現行・`0x7E` エラー | 独自 `formatVersion` 1〜5 と `gameVersion`、`MIN_SUPPORTED_VERSION=1` | 非互換。原作ゲートなし |
| thumb | 256×192×3 raw pixels、ヘッダ内 F8 以降 | 保存しない | 未実装 |
| payload | masters 11 件、dir、表①/②、5,527 change レコード、45E220 2 配列、temp effects | タグ付き固定セクション `PLYR/INVT/SPLL/QSTS/WLDS/SCRP/CNTR/MERC` | 非互換。セーブ対象も「固定ゲーム状態」のみで formID 変更台帳なし |
| プレイヤー状態 | change 連鎖内の REFR/ACHR/Player 系 | `PLYR` に position/rotation/velocity/health/magicka/stamina/skills/attributes/quick slots 等 | 機能の一部は独自形式で保存。`.ess` 互換なし |
| インベントリ/容器/商人 | change 連鎖内の inventory/equipment extra | `INVT`（player のみ）、`CNTR`（v4+）、`MERC`（v5+） | 独自形式。原作 change payload の再現ではない |
| クエスト/グローバル/スクリプト | change 連鎖（0x3B 等）＋表/セクション | `QSTS`, `SCRP` | 独自形式。ESM formID/quest 段階の再現は未確認 |
| セル/アクター/AI/Havok | change 連鎖内（0x30 CELL, 0x23 NPC_, created REFR/ACHR/ACRE）、Havok/AttachedAnimation キュー | `WLDS`（時刻・天候・cell 座標の簡易状態）のみ。REF 変更状態・NPC 状態・Havok なし | 未実装。v303 の REF change state 評価のまま |
| 圧縮 | 検体は無圧縮。EXE は zlib 静的リンク、他条件は未確定 | 無圧縮の独自 payload | 形式上は無圧縮同士だが互換層なし |
| CRC/検証 | ヘッダ size、record tailSize、version/magic 検査。独自 CRC32 なし | `payloadSize` + `computeCRC32(payload)` | 独自。`.ess` の CRC はない |
| ロード時読み飛ばし | counter/name2/SYSTEMTIME/thumb を読まない。`0x7E` エラー | 全独自ヘッダを検証し、セクションを順次読む | 非互換 |
| セーブ時/ロード時の差分 | 別関数・非対称（上記 §2.3） | `saveGame` が全セクションを書き、`loadGame` が全セクションを読む（v4/v5 は条件付き） | 構造思想が異なる |
| 実装済みの移植要素 | - | slot 管理、autosave/quicksave、固定セクションの round-trip、v1〜v5 後方互換（`readSaveHeader` 64/72 B）、rename/copy/delete | `.ess` 読み書き・インポート/エクスポートは 0 |

- 既存 `app/` に `TES4SAVEGAME` 文字列・`.ess` パス・`.ess` 読み書きは grep 0 件（`app/src/main/cpp` と `app/src/main/java`）。`[確定(ソース)]`
- したがって「原作セーブ形式の再現」は未着手であり、既存 TODO #39/#40 の「移植側 OBLV との差分」は本表が最小差分表になる。`.ess` を読む/書く機能の追加は別チケット・人間裁定が必要。

---

## 4. 残点（外部サンプル待ち・未確認）

1. **save#2 検体**（同一セッションで 2 回目保存、ロード→再保存）: `+0x94` SYSTEMTIME が固定されるか（`+0xA4==0` ゲート）、F1 counter の増加回数（dry→real 2 パス）、担当: #82/#39 系。`[未確定]`
2. **別セル/別進行度の検体**: formType 0x3B（quest）・0x23（NPC_）・0x30（CELL）の payload 内容、作成 REFR/ACHR/ACRE（0x31..33）の Δ=0x1C/0x2C 実例、44 B created 再構成、dir[1]=5,527 の count/formID 二重解釈、Temp Effects の非空例、GLOB/GMST 表の意味。`[未確定]`
3. **旧 version の検体**（ver < 0x52 / < 0x34 / < 0x38 / < 0x1D / < 0x2E）: ヘッダ欠落時の実バイトと警告/代替値の実測。`[部分確定]`
4. **CON コンテナ検体**（XBox360 等）: `'CON '` 経路と `0xD000`/`0x4000`/`0x2000` 変換の実データ照合。`[未確定]`
5. **thumb の RGB/BGR 順**: 実機初回表示の画素比較、または D3D format 証拠が必要。`[未確定]`
6. **`+0x9` record byte の最終的な意味**: 検体全件 0x7D、loader は型分岐に使わず pass-through、writer は version byte または旧 tail b3 を積む。version byte 説を支持するが命名と全経路は `[部分確定]`。
7. **F5 days float / name2 語彙 / 2 SYSTEMTIME の用途差**: 値と機構は確定、語彙一般化と用途名は `[未確定]`（例: name2=`Imperial Prison` のみ 1 件）。
8. **payload 内訳の完全なパーサ**: changeFlags と tail payload の formType/bit 別対応表、表①/②・中間セクション・45E220 要素の個別意味。`[未確定]`（v304 の 66 ラベルが手掛かり）
9. **`0x1C` apply 経路の load 側**: 28 B 固定読取が load 側に存在しないことは確定、実際の tail 再発行ファイルでの挙動は実データなし。`[未確定]`
10. **文書の版数ゲート 0x51 の出典**: 実命令 band に無い。文書修正は #40 の一括承認待ち。`[部分確定]`

> 停止条件の判定: 既存解析の前提（EXE md5・検体パス/hash/ヘッダ/payload 歩行）は再現できた。形式の外枠は実検体で判定可能、payload の詳細・save#2・旧版・CON は外部サンプル依存として明記した。残点は 10 項目あるが 1 本の表・節に収まるため分割しない（`split: none`）。推測で境界を埋めていない。

## 5. 次に必要な最小追加サンプル（優先順）

| 優先 | サンプル | 判別できる残点 |
|---:|---|---|
| 1 | 同一キャラで新規 → 保存 → ロード → 再保存した `.ess`（save#2） | `+0x94` 固定、counter、F7、再発行 tail の有無 |
| 2 | 進行後の別セル/複数クエスト/created REFR を含む `.ess` | 0x3B/0x23/0x30 payload、Δ=0x1C/0x2C 実例、Temp Effects 非空、dir[1]/index 変化 |
| 3 | PC 旧 version 相当の `.ess`（可能なら）または version byte を変えた合成検体 | 0x38/0x34/0x1D/0x2E/0x52 の実分岐 |
| 4 | XBox360 CON セーブ（`'CON '`） | CON→0xD000 経路の実照合 |
| 5 | 実機でロード画面を表示した画像（thumb の色順） | RGB/BGR の確定 |

## 6. 証跡・再現

- 本日の再計測は上記 §0 の read-only コマンドのみ。EXE の再逆アセンブルは未実施で、命令 VA は既存 `tmp/re/v30x`/`v31x`/`v32x`/`v33x`/`v34x`/`v35x`/`v529` の記録を引用した。`[確定(命令)]` の主張はそれらの成果物の probe 出力に依拠する。
- 正典と実装の不整合:
  - `docs/RE_EXE_REPORT.md` §27.2 の version 閾値 `0x1c/0x37/0x51` と実命令（0x1D/0x38、0x51 不在）の差。
  - 同 §27.2 の `+0x94` の GUID 表現・`'CON '` の「0xd000 エラー」表現と、v307/v309/v313 の SYSTEMTIME・seek 再読機構の差。
  - 同 §27.1 の `+0x154` 未確定表現と v313 の FILETIME cache valid 確定の差。
  - `app/src/main/cpp/save_system/` は `docs/RE_EXE_REPORT.md` §27 のヘッダ仕様を参照しつつ `OBLV` 独自形式を実装しており、`.ess` 形式そのものとは非互換。既存コードのコメント「RE_EXE_REPORT §27」はスロット一覧/プレイ時間表示の参考であり、バイナリ互換を意味しない。
- 本稿は read-only 解析の記録であり、`app/`・`rust/`・既存 `tmp/re`・正典文書は編集していない。commit もしていない。
