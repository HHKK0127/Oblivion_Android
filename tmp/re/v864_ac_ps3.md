id: v864
title: v864_ac_ps3 — BLJS10034（OBLIVION GOTY 日本版）の復号ダンプ取得と版・鍵の裁定
claim: MediaType=DVD Writer は書込能力の表記。BD 読取は 6,257,833,984 B の媒体内容を実際に読めていることで判定（ls /mnt/e/PS3_GAME/USRDIR/ → DATA EBOOT.BIN OBLIVION.INI）。
status: confirmed
kind: 裁定
targets: 0x707, 0x703, 0x00011114, 0x73b, 0x73f, 0x713, 0x2e8, 0x787, 0xff09764d
evidence: 確定(データ)
created: 2026-12-11
split: none
claims:
  - {target: 0x2e8, status: hypothesis, text: "- 279,290,445 B。先頭 `TES4`、TES4 レコードヘッダは **20B**（`20 + 0x2e8` の位置に `GRUP`）。`HEDR` は LE（float 1.0 = `00 00 80 3f`）で、**big-endian ではない**。"}
  - {target: 0x00011114, status: hypothesis, text: "- `HEDR`: version 1.0 / numRecords 1,260,530 / nextObjectID `0x00011114`。"}
  - {target: 0x83, status: hypothesis, text: "- 日本語文字列は CP932（`0x83xx` カナ）で入っている（`0x83 0x30` 等、ESM 全体で 248,307 対）。"}
  - {target: 0x00011114, status: hypothesis, text: "| HEDR nextObjectID | `0x00011114` | `0xff09764d` |"}
  - {target: 0x707, status: hypothesis, text: "| OBLIVION - MESHES.BSA | 103 | 0x707 | 534 | 20256 |"}
  - {target: 0x73f, status: hypothesis, text: "| OBLIVION - MISC.BSA | 103 | 0x73f | 10 | 109 |"}
  - {target: 0x73b, status: hypothesis, text: "| OBLIVION - SOUNDS.BSA | 103 | 0x73b | 385 | 1572 |"}
  - {target: 0x707, status: hypothesis, text: "| OBLIVION - STGFILES.BSA | 103 | 0x707 | 1 | 342 |"}
  - {target: 0x707, status: hypothesis, text: "| OBLIVION - TEXTURES - COMPRESSED.BSA | 103 | 0x707 | 1102 | 18254 |"}
  - {target: 0x703, status: hypothesis, text: "| OBLIVION - VOICES DIALOGUE.BSA | 103 | 0x703 | 12 | 45700 |"}
  - {target: 0x703, status: hypothesis, text: "| OBLIVION - VOICES NONDIALOGUE.BSA | 103 | 0x703 | 12 | 43939 |"}
  - {target: 0x707, status: hypothesis, text: "| SI - MESHES.BSA | 103 | 0x707 | 138 | 3014 |"}
  - {target: 0x713, status: hypothesis, text: "| SI - SOUNDS.BSA | 103 | 0x713 | 116 | 496 |"}
  - {target: 0x707, status: hypothesis, text: "| SI - TEXTURES - COMPRESSED.BSA | 103 | 0x707 | 185 | 2900 |"}
  - {target: 0x703, status: hypothesis, text: "| SI - VOICES.BSA | 103 | 0x703 | 14 | 19088 |"}
  - {target: 0x703, status: hypothesis, text: "- `Oblivion - Misc.bsa` = v103 flags `0x703` folders 10 files 115（PS3 は `0x73f` files 109）"}
  - {target: 0x713, status: hypothesis, text: "- `Oblivion - Sounds.bsa` = v103 flags `0x713` folders 376 files 1533（PS3 は `0x73b` folders 385 files 1572）"}
  - {target: 0x787, status: hypothesis, text: "- `Oblivion - Meshes.bsa` = v103 flags `0x787` folders 524 files 20182（PS3 は `0x707` folders 534 files 20256）"}
  - {target: 0x00011114, status: hypothesis, text: "- B-4-2 ESM: **LE**（`HEDR` の float 1.0 = `00 00 80 3f`）。親の「big-endian の可能性」は**否定**。版差は numRecords +8,435、nextObjectID が `0x00011114`、グループ外 GMST 942 件。[確定(データ)]"}
  - {target: 0x73f, status: hypothesis, text: "- B-4-3 BSA: **v103・LE**。flags は PC と差があり、PS3 の MISC/SOUNDS は `0x73f`/`0x73b`（0x04 圧縮＋名前保持ビット）、PC は `0x703`。PS3 のみ `STGFILES.BSA`。[確定(データ)]"}
値表: claims.tsv#44364-44383, targets.tsv

# v864_ac_ps3 — BLJS10034（OBLIVION GOTY 日本版）の復号ダンプ取得と版・鍵の裁定

[2026-12-11 16:12 JST 開始] レーン AC（PS3・優先度低）。repo 非接触。成果物は本ファイルのみ。

## 事実

### B-0-1 ディスクの APP_VER（実ディスク再読）
- 場所: `/mnt/e`（WSL マウント中の物理媒体。`du -sh /mnt/e` = `5.9G`）。
- コマンド: `/mnt/e/PS3_GAME/PARAM.SFO` を 5 フィールド SFO として `python3` でパース。
- 出力（原文）: `APP_VER = '02.00'` / `VERSION = '02.00'` / `TITLE_ID = 'BLJS10034'` / `TITLE = 'OBLIVION™ Game Of The Year'` / `PS3_SYSTEM_VER = '03.3000'`。
- 先頭 4B = `00 50 53 46`（`\0PSF` 平文）。

### B-0-2 ドライブ（BD 読取）
- `Get-CimInstance Win32_CDROMDrive`（原文）: `Caption=BUFFALO Optical Drive USB Device` / `MediaType=DVD Writer` / `MediaLoaded=True` / `Size=6257833984` / `VolumeName=OBLIVION GOTY` / `PNPDeviceID=USBSTOR\CDROM&VEN_BUFFALO&PROD_OPTICAL_DRIVE&REV_BN14\B4A2502377&0`。
- `MediaType=DVD Writer` は書込能力の表記。BD 読取は 6,257,833,984 B の媒体内容を実際に読めていることで判定（`ls /mnt/e/PS3_GAME/USRDIR/` → `DATA` `EBOOT.BIN` `OBLIVION.INI`）。

### B-0-3 正典 ESM の言語
- `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm`（277,504,985 B）先頭 = `TES4`、`strings` に `Anvil`/`Chorrol`/`Bruma` → EN マスター。

### B-1 ツールと鍵の探索結果
- ツール: `13xforever/ps3-disc-dumper` v4.6.0（Windows zip、`ps3-disc-dumper.exe` 47.2M、`dotnet --list-runtimes` に `Microsoft.NETCore.App 8.0.34`）。v4.6.0 は Avalonia GUI で、引数起動後に GUI の `Start` を UIAutomation で押して開始した。
- ログ（`C:\TEMP\ps3dd\logs\2026-12-11.log`、原文）:
  - `Game version: 02.00` / `App version: 02.00`
  - `Found 1 IRD files`
  - `Using \PS3_GAME\LICDIR\LIC.DAT for disc key detection`
  - `Selected disc key: c28d07a269fc658faed6269f36331ee5, known key sources:`
  - `	Ird: 0B4B5AFA_15D13E5F_00B7DCB4_ED508208.ird`
  - `	Redump: Elder Scrolls IV, The - Oblivion - Game of the Year Edition (Japan) (v01.01).key`
- GUI（UIAutomation の読み取り）: `Disc Key` = `0B4B5AFA_15D13E5F_00B7DCB4_ED508208.ird`、`Dump Size` = `5.58 GB (70 files)`、`Drive Model` = `BUFFALO Optical Drive USB Device`。
- 鍵は「`v01.01` ラベルの Redump 鍵」が採用された。ツールは `LIC.DAT` を使って鍵候補を照合し、`Selected disc key` に到達している（GUI は `Start` を押すまで `Ready to dump` で停止する。自動開始しない）。
- redump.org の鍵要求は `503 Service Unavailable` で失敗し、同梱の埋め込みスナップショット（`Found 4220 redump keys`）から鍵を取得した。

### B-2 ダンプ完了（成功）
- 出力: `D:\ps3dump\BLJS10034`（Windows 側。WSL から `/mnt/d` は未マウントのため Windows シェルで操作）。当初 `C:\TEMP\ps3dd\OBLIVION Game Of The Year [BLJS10034]` に生成し、完了後に移動して改名（移動後も `files=70 bytes=5988149355` を再計測）。
- ログ末尾（原文）: `Fixing directory modification time stamps...` → `Completed`（04:49:04）。
- 出力実数: 70 ファイル / 5,988,149,355 B（= 5.578 GiB、GUI の `5.58 GB (70 files)` と一致）。
- ソース実数: 71 ファイル / 6,256,584,811 B。
- 差分は `PS3_UPDATE/PS3UPDAT.PUP`（268,435,456 B）1 件のみ。ツールがファームウェア更新 PUP を意図的に除外したため。それ以外の 70 ファイルはサイズがソースと完全一致。
- 11 個の BSA すべて先頭 4B = `42 53 41 00`（`BSA\0`）、直後 `67 00 00 00`（version 103・LE）。
- `JAPANESE/OBLIVION.ESM` 先頭 4B = `54 45 53 34`（`TES4`）。

### B-3 IRD と鍵の記録
- 元 IRD（ツールのキャッシュ）: `C:\Users\hiroki.kogarumai\AppData\Roaming\ps3-iso-dumper\ird\0B4B5AFA_15D13E5F_00B7DCB4_ED508208.ird`。gzip 済み 15,227 B。
- sha256（gzip 生）: `b8f75c23e792aa89c79cd4ad1a0ee4ed6f50f80609a787db52ba2afb698e738b`
- 展開後 `3IRD` v9 コンテナ: `sha256 f6a1f202ca7c55c6692a995fa7b8891c2a9edbf8f58a69920e4b86a3830e5120`。ヘッダは `3IRD` + `BLJS10034` + `OBLIVION™ Game Of The Year` + `3.1501.0101.01`。中身は 2 本の gzip メンバー（1,048,576 B と 65,536 B）で、**鍵 `c28d…31ee5` も d1..d4 のバイト列も含まれない**（鍵は Redump 鍵 DB 側から来ている）。
- コピー先: `D:\ps3dump_ird\0B4B5AFA_15D13E5F_00B7DCB4_ED508208.ird`（ダンプとは別ディレクトリ）。`Get-FileHash -Algorithm SHA256` = `B8F75C23E792AA89C79CD4AD1A0EE4ED6F50F80609A787DB52BA2AFB698E738B`（元キャッシュと一致）。展開後 `ird_raw.bin` も同ディレクトリ。

### B-4-1 `FINAL_MASTER_XML.DAT`（復号済み）
- 1,282,682 B。先頭 12B = `00 00 00 64 00 00 00 30 00 13 92 6e`（BE で 100 / 48 / 1,282,670）。
- 直後から `quantity_menu.xml` 等の名前と、`<menu name="QuantityMenu">…` の XML 本文が平文で入る。抽出した `*.xml` 名は 49 件（`quantity_menu.xml` `container_menu.xml` `breath_meter_menu.xml` `main_menu.xml` `message_menu.xml` `book_menu.xml` `hud_subtitle_menu.xml` `xcontrols_menu.xml` `loading_menu.xml` `dialog_menu.xml` `class_menu.xml` `TextEditMenu.xml` `spell_purchase.xml` `lockpick_menu.xml` `inventory_menu.xml` `quickkeys_menu.xml` `enchantmentsetting_menu.xml` ほか）。
- XML 内の画像パスは `Menus\GenericBackground\*.dds` 形式（バックスラッシュ）。

### B-4-2 `JAPANESE/OBLIVION.ESM`（復号済み・版差）
- 279,290,445 B。先頭 `TES4`、TES4 レコードヘッダは **20B**（`20 + 0x2e8` の位置に `GRUP`）。`HEDR` は LE（float 1.0 = `00 00 80 3f`）で、**big-endian ではない**。
- `HEDR`: version 1.0 / numRecords 1,260,530 / nextObjectID `0x00011114`。
- トップレベル構造: `GRUP` 56 個 + グループ外 `GMST` 942 レコード。ファイル末尾まで 20B ヘッダで厳密にparse でき、終端一致（`off == 279290445`）。
- 日本語文字列は CP932（`0x83xx` カナ）で入っている（`0x83 0x30` 等、ESM 全体で 248,307 対）。
- PC 正典との差（同一パーサで実測）:

| 項目 | PS3 JP | PC 1.2.0.416 |
|---|---:|---:|
| ファイルサイズ | 279,290,445 | 277,504,985 |
| HEDR numRecords | 1,260,530 | 1,252,095 |
| HEDR nextObjectID | `0x00011114` | `0xff09764d` |
| トップレベル（グループ外）レコード | 942（GMST） | 0 |
| `GRUP` 数 | 56 | 56 |

### B-4-3 BSA ヘッダ（復号済み・版差）
- 全 BSA が v103（LE）。PS3 側の実測（flags は 16 進）:

| ファイル | version | flags | folders | files |
|---|---:|---|---:|---:|
| OBLIVION - MESHES.BSA | 103 | 0x707 | 534 | 20256 |
| OBLIVION - MISC.BSA | 103 | 0x73f | 10 | 109 |
| OBLIVION - SOUNDS.BSA | 103 | 0x73b | 385 | 1572 |
| OBLIVION - STGFILES.BSA | 103 | 0x707 | 1 | 342 |
| OBLIVION - TEXTURES - COMPRESSED.BSA | 103 | 0x707 | 1102 | 18254 |
| OBLIVION - VOICES DIALOGUE.BSA | 103 | 0x703 | 12 | 45700 |
| OBLIVION - VOICES NONDIALOGUE.BSA | 103 | 0x703 | 12 | 43939 |
| SI - MESHES.BSA | 103 | 0x707 | 138 | 3014 |
| SI - SOUNDS.BSA | 103 | 0x713 | 116 | 496 |
| SI - TEXTURES - COMPRESSED.BSA | 103 | 0x707 | 185 | 2900 |
| SI - VOICES.BSA | 103 | 0x703 | 14 | 19088 |

- PC 正典との差（原文）:
  - `Oblivion - Misc.bsa` = v103 flags `0x703` folders 10 files 115（PS3 は `0x73f` files 109）
  - `Oblivion - Sounds.bsa` = v103 flags `0x713` folders 376 files 1533（PS3 は `0x73b` folders 385 files 1572）
  - `Oblivion - Meshes.bsa` = v103 flags `0x787` folders 524 files 20182（PS3 は `0x707` folders 534 files 20256）
  - PS3 のみ `OBLIVION - STGFILES.BSA`（135,753,081 B）を持つ（PC の `Data` に同名なし）。
  - PS3 は VOICES を DIALOGUE/NONDIALOGUE の 2 本に分割（PC は Voices1/Voices2）。

### 陰性対照
- NC1（既知平文フォーマット）: `DATA/GAMEDATA.PNG` 先頭 = `89 50 4e 47 0d 0a 1a 0a`（PNG）、`USRDIR/EBOOT.BIN` 先頭 = `53 43 45 00 00 00 00 02`（`SCE\0`）。
- NC2（復号前後の同一ファイル）: `USRDIR/OBLIVION.INI` はソースで `97 bf 3b 8c…`（非テキスト）→ ダンプ後 `5b 47 65 6e 65 72 61 6c`（`[General`）。
- NC3（構造検証）: PS3 ESM は `TES4` + 56 GRUP を 20B ヘッダで終端まで parse して `off == file size`。PC ESM も同一パーサで終端一致（パーサ自体の妥当性）。
- NC4（エントロピーの実測。BSA には判定に使えないことの確認）:
  - 暗号化ソース先頭 1MiB: ESM `7.9998` / MISC.BSA `7.9998`
  - 復号後: ESM 先頭 1MiB `5.8063`（`TES4`）／MISC.BSA 全体 `7.9590`（`BSA\0`）／TEXTURES.BSA 先頭 1MiB `7.2400`（`BSA\0`）
  - → **ESM は低下するが BSA は低下しない**。BSA の成否は magic `42 53 41 00` とヘッダ整合で判定する（親の訂正どおり）。
- NC5（欠落の説明）: ソース 71 ファイル − ダンプ 70 ファイル = `PS3_UPDATE/PS3UPDAT.PUP` 1 件のみ（268,435,456 B）。他の差は 0。

## 判定

- B-0-1 APP_VER: **02.00**（実ディスク再読）。[確定(データ)]
- B-0-2 BD 読取: **可**（6.26GB 媒体の内容を実際に読めている）。[確定(実行で観測)]
- B-0-3 正典 ESM: **英語マスター**。[確定(データ)]
- B-1 鍵: **`APP_VER 02.00` のディスクに `v01.01` ラベルの鍵（`c28d07a269fc658faed6269f36331ee5`）が一致**。親の前提「02.00 の鍵が無い」は、少なくとも本ディスクでは**成立しない**（鍵は d1 一致の IRD＋Redump DB から供給され、`LIC.DAT` 照合で選択）。つまり **「02.00 の公開鍵は未保存」ではない**。[確定(実行で観測)]
- B-2 復号ダンプ: **成功**。70 ファイル / 5,988,149,355 B、全 BSA が `BSA\0`、ESM が `TES4` で終端まで parse、PNG/SCE/INI も平文。**版違いでも同一鍵で通る例**として残す。[確定(実行で観測)]
- B-4-1 `FINAL_MASTER_XML.DAT`: 復号済みで XML 本文が読める（49 個の `*.xml` 名）。port に効く実利。[確定(データ)]
- B-4-2 ESM: **LE**（`HEDR` の float 1.0 = `00 00 80 3f`）。親の「big-endian の可能性」は**否定**。版差は numRecords +8,435、nextObjectID が `0x00011114`、グループ外 GMST 942 件。[確定(データ)]
- B-4-3 BSA: **v103・LE**。flags は PC と差があり、PS3 の MISC/SOUNDS は `0x73f`/`0x73b`（0x04 圧縮＋名前保持ビット）、PC は `0x703`。PS3 のみ `STGFILES.BSA`。[確定(データ)]

## 未確認

- `v01.01` ラベルと `APP_VER 02.00` の食い違いの由来（同一 d1..d4 で版だけ違う登録なのか、Redump の版ラベルが SFO と別基準なのか）。redump.org は 503 で直接確認できず。
- `FINAL_MASTER_XML.DAT` の完全なレイアウト（先頭 12B と名前・XML の並びは見えたが、100 エントリのインデックス構造は未確定）。
- 942 件のグループ外 GMST が PC 側のどれと対応するか（formID 対応表は未作成）。
- PS3 版 ESM/BSA を現行 LE リーダで読めるか（ヘッダは読めたが、レコード本体の全走査は未実施）。
- ダンプは `D:\ps3dump\BLJS10034` へ移動済み（移動後 `files=70 bytes=5988149355` を再計測）。
