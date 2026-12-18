id: v560
title: v560 — U1 残点 3 点の裁定: 第6引数の意味 / 再生中の入力 / 動画と RaceSexMenu の順序（ai-todo #164）
claim: 判定: [確定(命令)] / [部分確定] / [確定負]
status: confirmed
kind: 裁定
targets: 0x3E9, 0xB030A4, 0xB33426, 0x360, 0x410BA0, 0x57B7E0, 0x66F2D1, 0x103, 0x280, 0x40C, 0x410390, 0x410A90
evidence: 確定(命令), 部分確定
created: 2026-11-19
split: none
claims:
  - {target: 00410ba0, status: hypothesis, text: "| ⒜ | `FUN_00410ba0` の**第 6 引数 `1`** の意味 | **[確定(命令)]** | **映像のフィット基準**。`FUN_00410A70` は第 6 引数をそのまま `FUN_004104C0` の第 5 引数へ渡し、その値が `0` なら**高さ基準（480）**、非 0 なら**幅基準（640）**でスケールを算出する。Intro の `1` は**幅基準**（1280x720 → 640x360、y=60 で中央寄せ＝640x480 の論理画面にフィット）。 |"}
  - {target: 00410390, status: hypothesis, text: "| ⒝ | 再生中の**入力の塞がり方** | **[確定(命令)]** | **塞がない**。`FUN_00410390` が毎フレーム自前でメッセージポンプ（`PeekMessageA`→`TranslateMessage`→`DispatchMessageA`）を回し、入力デバイスを更新し、**キー 5 / 0x1D を skip として消費**する。中断条件は「skip フラグ `[0xB33426]`」「`MessageMenu`(0x3E9) の出現（前景ムービーのみ）」「入力デバイス更新が負」。 |"}
  - {target: 0x66F295, status: hypothesis, text: "| ⒞ | **動画開始と RaceSexMenu 生成の順序** | **[確定(命令)]** | **RaceSexMenu 生成が先、`OblivionIntro.bik` 再生が後**（同一ブロック・`0x66F295` → `0x66F2D1`）。間に「新規ゲームフラグのクリア」と「音楽停止」が入る。 |"}
  - {target: 0x66F2BE, status: hypothesis, text: "呼出側（`0x66F2BE`〜`0x66F2D1`）の push 順は `a7=0, a6=1, a5=0, a4=0, a3=1, a2=1, a1=[0xB030A4]`。つまり第 6 引数 = `1`。"}
  - {target: 0x410C05, status: hypothesis, text: "転送（`0x410C05`〜`0x410C29` の実読）:"}
  - {target: 004104C0, status: hypothesis, text: "├─ FUN_004104C0(movie, a2, a3, a5, a6)     ; 0x410A90–0x410AA9  → param_5 = a6"}
  - {target: 004106C0, status: hypothesis, text: "└─ FUN_004106C0(movie, a2, a4)             ; 0x410ABC–0x410AC9"}
  - {target: 0xB06C4C, status: hypothesis, text: "（`0xB06C4C`=640 / `0xB06C50`=480 は実測済みの論理画面サイズ定数。）"}
  - {target: 00410390, status: hypothesis, text: "### 2.2 ⒝ 入力の扱い `FUN_00410390(0x410390)`"}
  - {target: 0xB3F928, status: hypothesis, text: "4103E3  inputDev = [[0xB3F928]+0x280]; inputDev->vtable[+0x0C]()   ; 入力デバイス更新（負なら中断）"}
  - {target: 0xB33426, status: hypothesis, text: "4103FF  if ([0xB33426] /*skip*/ != 0) → return 0                    ; 中断"}
  - {target: 00582160, status: hypothesis, text: "41040C  if (FUN_00582160(0,1) && movie && movie[0x20] != 2 && GetMenuByType(0x3E9))"}
  - {target: 0xB33425, status: hypothesis, text: "41043C  if (arg != 0 || [0xB33425] != 0) {"}
  - {target: 0xB33398, status: hypothesis, text: "410457      input = [[0xB33398]+0x20]"}
  - {target: 00403520, status: hypothesis, text: "410471      FUN_00403520(input, 1, 0x1D)"}
  - {target: 0xB33434, status: hypothesis, text: "410481  if (GetExitCodeThread([0xB33434]) == 0x103 /*STILL_ACTIVE*/) [0xB33426] = 1"}
  - {target: 0x1D, status: hypothesis, text: "* skip を立てるのは**キー 5 / 0x1D が押されている**とき（MoviePlayer スレッドが生きている場合のみ）。"}
  - {target: 0x20, status: hypothesis, text: "* 前景ムービー（`movie+0x20 != 2`）は `MessageMenu`(0x3E9) が開くと中断する＝**メッセージボックス系 UI だけが動画を止められる**。背景ムービー（mode 2）はこの条件の対象外。"}
  - {target: 0x66EAF0, status: hypothesis, text: "### 2.3 ⒞ 順序（`0x66EAF0` の末尾・実読）"}
  - {target: 0x5732D0, status: hypothesis, text: "66F27D  push 2 ; call 0x5732D0            ; FUN_005732d0(2, …) クエスト開始"}
  - {target: 0x440AF0, status: hypothesis, text: "66F290  call 0x440AF0"}
  - {target: 0x57B7E0, status: hypothesis, text: "66F295  call 0x57B7E0                     ; ★ キャラ生成開始（FUN_00589b70(0x40C, RaceSexMenu) を含む）"}
  - {target: 0x7F8, status: hypothesis, text: "66F29C  mov byte [ebp+0x7F8], 0           ; 新規ゲームフラグをクリア"}
  - {target: 0x572EC0, status: hypothesis, text: "66F2AB  call 0x572EC0(2)"}
  - {target: 0x6A9B40, status: hypothesis, text: "66F2B9  call 0x6A9B40                     ; 音楽停止"}
  - {target: 0xB030A4, status: hypothesis, text: "66F2BE  ecx = [0xB030A4]                  ; sOblivionIntro の現在値（既定 \"OblivionIntro.bik\"）"}
  - {target: 0x410BA0, status: hypothesis, text: "66F2D1  call 0x410BA0(path,1,1,0,0,1,0)   ; ★ 導入ムービー再生（同期・前景）"}
  - {target: 0x6A8D50, status: hypothesis, text: "66F2DB  call 0x6A8D50"}
  - {target: 0x6A9C00, status: hypothesis, text: "66F2E2  call 0x6A9C00"}
  - {target: 0x57B7E0, status: hypothesis, text: "→ **RaceSexMenu の生成（0x57B7E0）→ フラグクリア・音楽停止 → ムービー再生（0x410BA0）** の順。`a7=0` なので前景モードで**同期ブロック**するため、RaceSexMenu は生成済みだが表示はされず、ムービー終了後に前面に出る。"}
  - {target: 0xB030A4, status: hypothesis, text: "（`docs/RE_EXE_REPORT.md` §21.3 の記載と一致。`0xB030A4` は v557 で GMST `sOblivionIntro` の値フィールドと確定済み。）"}
  - {target: 0x360, status: hypothesis, text: "3. フィットは**幅基準（640 論理幅）**。720p 素材なら 640x360＋上下 60 のレターボックス。"}
  - {target: 0x1D, status: hypothesis, text: "| V-560-1 | キーコード `5` / `0x1D` が実際にどの物理キーか（DirectInput のスキャンコードか独自マップか） | 低 |"}
値表: claims.tsv#32542-32574, targets.tsv

# v560 — U1 残点 3 点の裁定: 第6引数の意味 / 再生中の入力 / 動画と RaceSexMenu の順序（ai-todo #164）

対象: `Oblivion.exe` v1.2.0416 (Steam)。骨格（NEW→導入ムービー→RaceSexMenu）は `docs/RE_EXE_REPORT.md` §21.3〜§21.7 で確定済みのため**再解析せず**、残点 3 点のみを埋める。
判定: `[確定(命令)]` / `[部分確定]` / `[確定負]`

---

## 1. 結論

| # | 残点 | 判定 | 結論 |
|---|------|------|------|
| ⒜ | `FUN_00410ba0` の**第 6 引数 `1`** の意味 | **[確定(命令)]** | **映像のフィット基準**。`FUN_00410A70` は第 6 引数をそのまま `FUN_004104C0` の第 5 引数へ渡し、その値が `0` なら**高さ基準（480）**、非 0 なら**幅基準（640）**でスケールを算出する。Intro の `1` は**幅基準**（1280x720 → 640x360、y=60 で中央寄せ＝640x480 の論理画面にフィット）。 |
| ⒝ | 再生中の**入力の塞がり方** | **[確定(命令)]** | **塞がない**。`FUN_00410390` が毎フレーム自前でメッセージポンプ（`PeekMessageA`→`TranslateMessage`→`DispatchMessageA`）を回し、入力デバイスを更新し、**キー 5 / 0x1D を skip として消費**する。中断条件は「skip フラグ `[0xB33426]`」「`MessageMenu`(0x3E9) の出現（前景ムービーのみ）」「入力デバイス更新が負」。 |
| ⒞ | **動画開始と RaceSexMenu 生成の順序** | **[確定(命令)]** | **RaceSexMenu 生成が先、`OblivionIntro.bik` 再生が後**（同一ブロック・`0x66F295` → `0x66F2D1`）。間に「新規ゲームフラグのクリア」と「音楽停止」が入る。 |

---

## 2. 根拠

### 2.1 ⒜ 第 6 引数 = フィット基準

呼出側（`0x66F2BE`〜`0x66F2D1`）の push 順は `a7=0, a6=1, a5=0, a4=0, a3=1, a2=1, a1=[0xB030A4]`。つまり第 6 引数 = `1`。

転送（`0x410C05`〜`0x410C29` の実読）:
```
FUN_00410A70(movie, a1=path, a2, a3, a4, a5, a6)
  ├─ FUN_004104C0(movie, a2, a3, a5, a6)     ; 0x410A90–0x410AA9  → param_5 = a6
  └─ FUN_004106C0(movie, a2, a4)             ; 0x410ABC–0x410AC9
```
`FUN_004104C0`（`docs/Oblivion_decompiled.c` L9316-9325）:
```
if (param_5 == 0) { iVar9 = movie->height; iVar2 = DAT_00b06c50 /*480*/; }
else              { iVar9 = movie->width;  iVar2 = DAT_00b06c4c /*640*/; }
fVar3 = (float)iVar2 / (float)iVar9;          // スケール
```
さらに `param_5 != 0` のとき x オフセット `param_1[6] = 0`、y オフセット `param_1[7] = 0.5 * (480 - height*scale)`。

→ **第 6 引数は「フィット基準（0=高さ 480 / 非 0=幅 640）」**。Intro は `1` なので幅基準。
（`0xB06C4C`=640 / `0xB06C50`=480 は実測済みの論理画面サイズ定数。）

### 2.2 ⒝ 入力の扱い `FUN_00410390(0x410390)`

```
410390  PeekMessageA(…, PM_REMOVE) → TranslateMessage → DispatchMessageA のループ（OS メッセージを空にする）
4103E3  inputDev = [[0xB3F928]+0x280]; inputDev->vtable[+0x0C]()   ; 入力デバイス更新（負なら中断）
4103FF  if ([0xB33426] /*skip*/ != 0) → return 0                    ; 中断
41040C  if (FUN_00582160(0,1) && movie && movie[0x20] != 2 && GetMenuByType(0x3E9))
            → return 0                                              ; 前景ムービー中に MessageMenu が出たら中断
41043C  if (arg != 0 || [0xB33425] != 0) {
410457      input = [[0xB33398]+0x20]
410462      FUN_00403520(input, 1, 5)
410471      FUN_00403520(input, 1, 0x1D)
        }
41047A  return 1                                                    ; 継続
410481  if (GetExitCodeThread([0xB33434]) == 0x103 /*STILL_ACTIVE*/) [0xB33426] = 1
4104B3  return 0
```

要点:
* **メニューやキー入力で「止まる」のではなく、ムービー自身がポンプを回して処理する**。
* skip を立てるのは**キー 5 / 0x1D が押されている**とき（MoviePlayer スレッドが生きている場合のみ）。
* 前景ムービー（`movie+0x20 != 2`）は `MessageMenu`(0x3E9) が開くと中断する＝**メッセージボックス系 UI だけが動画を止められる**。背景ムービー（mode 2）はこの条件の対象外。

### 2.3 ⒞ 順序（`0x66EAF0` の末尾・実読）

```
66F27D  push 2 ; call 0x5732D0            ; FUN_005732d0(2, …) クエスト開始
66F290  call 0x440AF0
66F295  call 0x57B7E0                     ; ★ キャラ生成開始（FUN_00589b70(0x40C, RaceSexMenu) を含む）
66F29C  mov byte [ebp+0x7F8], 0           ; 新規ゲームフラグをクリア
66F2AB  call 0x572EC0(2)
66F2B9  call 0x6A9B40                     ; 音楽停止
66F2BE  ecx = [0xB030A4]                  ; sOblivionIntro の現在値（既定 "OblivionIntro.bik"）
66F2D1  call 0x410BA0(path,1,1,0,0,1,0)   ; ★ 導入ムービー再生（同期・前景）
66F2DB  call 0x6A8D50
66F2E2  call 0x6A9C00
```

→ **RaceSexMenu の生成（0x57B7E0）→ フラグクリア・音楽停止 → ムービー再生（0x410BA0）** の順。`a7=0` なので前景モードで**同期ブロック**するため、RaceSexMenu は生成済みだが表示はされず、ムービー終了後に前面に出る。

（`docs/RE_EXE_REPORT.md` §21.3 の記載と一致。`0xB030A4` は v557 で GMST `sOblivionIntro` の値フィールドと確定済み。）

---

## 3. 移植への示唆

1. 導入ムービーは **RaceSexMenu を生成した後**に再生する（移植は「NEW 確定 → 直接 chargen 表示」なので、ムービーを挟むなら生成→再生→表示の順）。
2. ムービー中の入力は「塞ぐ」のではなく「skip キーだけ拾う」。移植でブロックするなら原版より強く閉じている。
3. フィットは**幅基準（640 論理幅）**。720p 素材なら 640x360＋上下 60 のレターボックス。

---

## 4. 残点

| ID | 内容 | 重要度 |
|---|---|---|
| V-560-1 | キーコード `5` / `0x1D` が実際にどの物理キーか（DirectInput のスキャンコードか独自マップか） | 低 |
| V-560-2 | `FUN_00582160(0,1)` の戻り値の意味（前景判定の前段） | 低 |
