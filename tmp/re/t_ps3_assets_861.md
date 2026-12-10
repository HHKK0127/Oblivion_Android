# t_ps3_assets_861 — PS3 復号の解除条件（ISO ＋ BLJS10034 の IRD/.dkey）実在調査

[2026-12-10 19:57 JST]

- レーン: T（PS3 復号の解除条件だけを調べる。repo 非接触・read-only）。
- 採番: 台帳 `docs/agent/longrun_state.md` の最終 `v801` + 60 → `v861`（+60〜69 の先頭）。
- 目的: lane P（PS3 復号）の解除条件「ISO（`BLJS10034`）＋ IRD/`.dkey`」が機械上に存在するかだけを確認。無ければ P は保留継続で即終了。
- 基点: `HEAD==origin/master==e33c2b8f`（`git -c core.sshCommand=ssh fetch origin` 成功後）。

## 事実

### 0. E: の正体（ISO ファイルではなく物理 USB 光学ドライブの実メディア）
- `powershell Get-CimInstance Win32_CDROMDrive`:
  - `DeviceID=E:` / `Caption=BUFFALO Optical Drive USB Device` / `MediaType=DVD Writer` / `MediaLoaded=True`
  - `Size=6257833984` / `VolumeName=OBLIVION GOTY` / `VolumeSerialNumber=776545CA`
  - `PNPDeviceID=USBSTOR\CDROM&VEN_BUFFALO&PROD_OPTICAL_DRIVE&REV_BN14\B4A2502377&0`
- `/mnt/e` は UDF としてマウントされ、`PS3_DISC.SFB`・`PS3_GAME/`・`PS3_UPDATE/` が見える（ファイル 71 個、`du -sh` = 5.9G）。→ **物理ディスクに挿入された媒体**であり、`.iso` ファイルではない。

### 1. ディスク ID は `BLJS10034`（OBLIVION GOTY・日本語版）
- `strings /mnt/e/PS3_GAME/PARAM.SFO` → `TITLE_ID` = `BLJS10034` / `TITLE` = `OBLIVION Game Of The Year` / `VERSION` = `02.00`。
- `strings /mnt/e/PS3_DISC.SFB | grep BLJS` → `BLJS-10034`。

### 2. 本文は暗号化済み（目次・メタだけ平文）
- `EBOOT.BIN` 先頭16 = `e7 df ac 29 e0 c9 0d 21 2c db b3 0e d7 fd 6c e1`（ELF `7f 45 4c 46` でない = SELF 暗号化、23.1M）。
- `OBLIVION.INI` 先頭16 = `97 bf 3b 8c 3e da ed 1b 3b 40 0a 57 c4 f3 0b 3d`（テキストでない = 暗号化）。
- 対照: `PARAM.SFO` 先頭16 = `00 50 53 46 01 01 00 00 e4 00 00 00 68 01 00 00`（`\0PSF` = 平文）。
- → ディスクのファイル目次・SFO は読めるが、ゲーム本文（EBOOT・INI・BSA）は暗号。復号鍵（IRD/`.dkey`）が必須であることを実データで裏取り。

### 3. `*.ird` / `*.dkey` / `ps3dec*` の探索（すべて 0 件）
- `/mnt/e` 全再帰: `find /mnt/e -iname '*.ird' -o -iname '*.dkey' -o -iname 'ps3dec*'` → 0 件（timeout 120s、ファイル 71 個）。
- `/mnt/c` 全再帰（`Windows`・`ProgramData`・`AppData`・`$Recycle.Bin` を prune）: `find ... -iname '*.ird' -o -iname '*.dkey' -o -iname 'ps3dec*'` → 0 件（timeout 150s、EXIT=0）。
- `/mnt/d`: WSL から `ls /mnt/d` → `No such device`（9p 未マウント）。Windows 側で探索:
  - `cmd /c dir D:\*.ird /s /b` → 0 件
  - `cmd /c dir D:\*.dkey /s /b` → 0 件
  - `cmd /c dir D:\ps3dec* /s /b` → 0 件
  - `powershell Get-ChildItem D:\re,D:\Temp,D:\GoogleDrive -Recurse -Include *.iso,*.ird,*.dkey` → 0 件
- repo 内 `tmp/re`: `find tmp/re -iname '*.ird' -o -iname '*.dkey' -o -iname 'ps3dec*'` → 0 件（sanity）。

### 4. 1GB 超 `*.iso` の列挙と PS3 判定（PS3 は 0 件）
- `cmd /c dir C:\*.iso /s /b` → 4 件、いずれも PS3 でない:
  - `C:\Closet\Image\Windows11_25H2.iso` = 6,684,934,144 B（先頭1MB に `UDF LV Info` / `OSTA UDF Compliant` のみ。PS3 マーカー無し）
  - `C:\Program Files\Docker\Docker\resources\docker-desktop.iso`
  - `C:\Program Files\Docker\Docker\resources\wsl\docker-wsl-cli.iso`
  - `C:\Program Files (x86)\Windows Kits\10\References\10.0.26100.0\Windows.Security.Isolation.Isolatedwindowsenvironmentcontract`（`.iso`）
- `cmd /c dir D:\*.iso /s /b` → 1 件 `D:\Cargo\Image\ubuntu-26.04.1-desktop-amd64.iso`。先頭16 = `eb 63 90 90 90 90 90 90 90 90 90 90 90 90 90 90`、先頭1MB 内に `PS3VOLUME`/`PLAYSTATION3`/`PS3_DISC` 無し → PS3 でない。
- `/mnt/e` の `*.iso`: 0 件（E: は物理媒体、ISO ファイル無し）。

### 5. リッピング/復号ツールの確認
- PATH: `where ps3dec` / `where ps3dec.exe` / `where anydvd` → いずれも「見つかりません」。
- `Program Files`・`Program Files (x86)` の maxdepth 2 で `*anydvd*`/`*dvd*fab*`/`*ps3*`/`*decrypt*` → 0 件。
- 実在するのは `C:\Program Files (x86)\ImgBurn\ImgBurn.exe`（焼き・読み取りのみ。PS3 復号機能なし）。
- `/mnt/c/Closet/Image` は `Windows11_25H2.iso` と `mct.exe` のみ（PS3 の同一コピー無し）。

### 探索範囲と打ち切り条件
- 対象: `/mnt/c`（C:）、`/mnt/d`（D:）、`/mnt/e`（E:）の 3 ドライブ。深さ制限なしの拡張子全走査を基本とした。
- 打ち切り: 各 `find` は 120〜150 秒、`cmd dir /s` は 120〜170 秒で timeout。`/mnt/c` は `Windows`/`ProgramData`/`AppData`/`$Recycle.Bin` を prune（内部未走査）。`/mnt/d` は WSL 未マウントのため Windows シェル経由。
- E: は 9p read-only マウント（物理ディスク、書込なし）。

## 判定
- 条件（P 解除 = ISO（`BLJS10034`）＋ IRD/`.dkey`）: **FAIL**。ISO ファイル無し・IRD 無し・`.dkey` 無し・`ps3dec` 無し。
- 物理ディスク（BUFFALO USB、`OBLIVION GOTY`、`BLJS10034`、本文暗号化）は実在するが、これは解除条件の「ISO ファイル」ではない。
- 結論: **P は保留継続**。解除には (a) 本ディスクの ISO ダンプ、(b) 対応 IRD か `.dkey` の入手、(c) `ps3dec` の導入、が必要。

## 陰性対照
- NC1: `find /mnt/e -iname '*.png'` → `PS3_GAME/ICON0.PNG`・`PIC1.PNG`・`USRDIR/DATA/*.PNG` ヒット（探索器は在るファイルを拾える）。
- NC2: `find /mnt/e -iname 'PS3*'` → `PS3_DISC.SFB`・`PS3_GAME/PS3LOGO.DAT`・`PS3_UPDATE/PS3UPDAT.PUP` ヒット。
- NC3: `find /mnt/e -iname '*.SFB'` → `PS3_DISC.SFB` ヒット。
- NC4: C: の ISO 探索が機能することの確認。`cmd /c dir C:\*.iso /s /b` が `Windows11_25H2.iso` を返す。
- NC5（暗号化判定の陽性/陰性）: `OBLIVION.INI` = 非テキスト（暗号）／`PARAM.SFO` = `\0PSF`（平文）。同じドライブ上で「読める/読めない」を分離できた。
- → 探索器は命中すべき対象を命中させる。よって上記 0 件は「存在しない」の根拠になる。

## 未確認
- `/mnt/d` は WSL 未マウント（9p `No such device`）。Windows シェルで拡張子検索は全ドライブ実施したが、4TB 全域のバイト単位走査はしていない。
- `/mnt/c` の `Windows`/`ProgramData`/`AppData`/`$Recycle.Bin` は prune した（内部は未走査）。IRD/dkey が置かれる可能性は低いがゼロではない。
- IRD は DiscID(d1) から生成/DB 取得する必要があり、機械上に「無い」ことだけ確認（生成可否・オンライン取得可否は未検証）。
- 物理ドライブからの ISO ダンプ可否（読取エラー・所要時間）は未検証。

## 次
- (a) `ImgBurn` か `dd` で E: を ISO 化（書込先 ~6GB が必要。人間ゲート）。
- (b) 得た ISO の d1 から IRD を生成、または対応 `.dkey` を入手（外部取得。人間ゲート）。
- (c) `ps3dec` を導入（PATH 無し。導入要）。
- いずれも書込・外部取得を伴うため、P は保留のまま人間判断を待つ。
