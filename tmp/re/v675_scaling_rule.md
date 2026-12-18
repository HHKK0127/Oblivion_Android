id: v675
title: v675 — キャンバス→端末のスケーリング規則（letterbox / stretch）
claim: 判定: [確定(命令)]（(b)(c)(d)）。知り方: 命令で確認。
status: confirmed
kind: 確定
targets: 0xB06C4C, 0xB06C50, 0xa2faa0, 0xfca, 0xfcb, 0x57d7a0, 0x58F4F4, 0x57E9BC, 0x960, 0xa688a0, 0xa688a8, 0xa68d70
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x960, status: hypothesis, text: "対象: 1280x960 キャンバスから実画面（render surface）への変換。倍率の式・丸め・端数・非 4:3 画面の扱い。"}
  - {target: 0x400000, status: hypothesis, text: "実行ファイルは `D:\\re\\Oblivion.exe`（`/mnt/d/re/Oblivion.exe`、7.5M、PE32 imagebase `0x400000`）。"}
  - {target: 0x628000, status: hypothesis, text: "`.rdata` RVA `0x628000` / rawptr `0x627200`、`.data` RVA `0x603000`（→ `0xb02000`）… 正確な値は下記の raw バイトで示す。"}
  - {target: 00a688a8, status: hypothesis, text: "| `_DAT_00a688a8` | `0x00a688a8` | `00 00 a0 44` | f32 | **1280.0** | ルート width の既定（縦長時） |"}
  - {target: 00a688a0, status: hypothesis, text: "| `_DAT_00a688a0` | `0x00a688a0` | `00 00 00 00 00 00 94 40` | f64 | **1280.0** | 縦長時 height=`(H/W)*1280` |"}
  - {target: 00a68d78, status: hypothesis, text: "| `_DAT_00a68d78` | `0x00a68d78` | `00 00 70 44` | f32 | **960.0** | ルート height の既定（横長時） |"}
  - {target: 00a68d70, status: hypothesis, text: "| `_DAT_00a68d70` | `0x00a68d70` | `00 00 00 00 00 00 8e 40` | f64 | **960.0** | 横長時 width=`(W/H)*960` |"}
  - {target: 00a31c70, status: hypothesis, text: "| `_DAT_00a31c70` | `0x00a31c70` | `00 00 00 00 00 00 e8 3f` | f64 | **0.75** | 4:3 判定（`H/W` と比較） |"}
  - {target: 00a2faa0, status: hypothesis, text: "| `_DAT_00a2faa0` | `0x00a2faa0` | `00 00 00 00 00 00 e0 3f` | f64 | **0.5** | 中央寄せ係数 |"}
  - {target: 00a6b808, status: hypothesis, text: "| `_DAT_00a6b808` | `0x00a6b808` | `00 00 00 00 00 c0 6a 40` | f64 | **214.0** | ワイド画面の x 補正（Credits/Save 等） |"}
  - {target: 00a6cba0, status: hypothesis, text: "| `_DAT_00a6cba0` | `0x00a6cba0` | `00 00 00 00 00 00 64 40` | f64 | **160.0** | ワイド補正の高さ（SaveLoad） |"}
  - {target: 00b06c4c, status: hypothesis, text: "| `DAT_00b06c4c` | `0x00b06c4c` | `80 02 00 00` | i32 | 起動時 640 | **実行時＝描画バッファ幅 `W`** |"}
  - {target: 00b06c50, status: hypothesis, text: "| `DAT_00b06c50` | `0x00b06c50` | `e0 01 00 00` | i32 | 起動時 480 | **実行時＝描画バッファ高 `H`** |"}
  - {target: 0xB06C4C, status: hypothesis, text: "- `0xB06C4C`/`0xB06C50` は静的初期値 640/480（v607 と同じ）。実行時は `FUN_00498340`（`0x4983FA`）が"}
  - {target: 0xB350CC, status: hypothesis, text: "描画バッファ `0xB350CC`/`0xB350D0` から上書きする（`docs/Oblivion_decompiled.c:121945-946`）。＝**DPI ではなく surface 画素**。"}
  - {target: 00582160, status: hypothesis, text: "`FUN_00582160` が返す「スクリーンルート」（`0x138e screen()` の実体、`DAT_00b3a6e0`）を"}
  - {target: 00581cc0, status: hypothesis, text: "`FUN_00581cc0`（`0x581cc0`、名前 \"InterfaceManager: Menus Root\"）が初期化する。"}
  - {target: 0xfcb, status: hypothesis, text: "この関数でルートの **width trait（`0xfcb`）と height trait（`0xfca`）** が次で決まる（逆アセンブル原文）:"}
  - {target: 0x581d9f, status: hypothesis, text: "0x581d9f: db054c6cb000   fild dword ptr [0xb06c4c]   ; W"}
  - {target: 0x581da9, status: hypothesis, text: "0x581da9: db05506cb000   fild dword ptr [0xb06c50]   ; H"}
  - {target: 0x581dc6, status: hypothesis, text: "0x581dc6: dc0d708da600   fmul qword ptr [0xa68d70]   ; * 960.0"}
  - {target: 0x581dd2, status: hypothesis, text: "0x581dd2: d905a888a600   fld  dword ptr [0xa688a8]   ; 1280.0（既定）"}
  - {target: 0x581e18, status: hypothesis, text: "0x581e18: dc0da088a600   fmul qword ptr [0xa688a0]   ; * 1280.0"}
  - {target: 0x581e24, status: hypothesis, text: "0x581e24: d905788da600   fld  dword ptr [0xa68d78]   ; 960.0（既定）"}
  - {target: 0xfcb, status: hypothesis, text: "// width (0xfcb)"}
  - {target: 0058ceb0, status: hypothesis, text: "FUN_0058ceb0(0xfcb, fVar3);"}
  - {target: 0xfca, status: hypothesis, text: "// height (0xfca)"}
  - {target: 0058ceb0, status: hypothesis, text: "FUN_0058ceb0(0xfca, fVar3);"}
  - {target: 0x57d7c8, status: hypothesis, text: "（`docs/Oblivion_decompiled.c:285311-285333`。逆アセンブル `0x57d7c8 fmul qword [0xa68d70]` /"}
  - {target: 0x57d7de, status: hypothesis, text: "`0x57d7de fld dword [0xa688a8]`、`0x57d818 fmul qword [0xa688a0]` / `0x57d82e fld dword [0xa68d78]`。）"}
  - {target: 0x57e853, status: hypothesis, text: "逆アセンブルに `0x57e853 fidiv dword ptr [0xb06c4c]`（仮想幅 ÷ 実幅）がある。"}
  - {target: 0x960, status: hypothesis, text: "`layoutScale = min(sw/1280, sh/960)`、`canvasOriginX/Y = (screen − 1280x960·s)/2`、`panelOrigin = canvasOrigin + 100/195·s`。"}
  - {target: 0x960, status: hypothesis, text: "1280x960: scale=1.00000 virtual=(1280.0000,960.0000)"}
  - {target: 0x480, status: hypothesis, text: "960x480: scale=0.50000 virtual=(1920.0000,960.0000)"}
  - {target: 0x1080, status: hypothesis, text: "1920x1080: scale=1.12500 virtual=(1706.6667,960.0000)"}
  - {target: 0x421, status: hypothesis, text: "960x421: scale=0.43854 virtual=(2189.0736,960.0000)"}
  - {target: 00411160, status: hypothesis, text: "`FUN_00411160`（`0x411160`）等は `_DAT_00a31c70` を使う別系統（3D カメラ aspect）で、UI とは別レイヤ。判定: [未確定]。"}
  - {target: 0x627200, status: hypothesis, text: "- 定数: `D:\\re\\Oblivion.exe` の PE セクションを自前 python で写像し raw バイト読取（`.rdata` rawptr `0x627200`、`.data` rawptr `0x700c00`）。"}
  - {target: 0x581cc0, status: hypothesis, text: "`0x581cc0`（`FUN_00581cc0`）、`0x57d7a0`（`FUN_0057d7a0/f0`）、`0x57e7c0`（`FUN_0057e7c0`）。"}
  - {target: 0xB06C4C, status: hypothesis, text: "- ソース: `docs/Oblivion_decompiled.c`（`288576-288585` ルート trait、`286159` マウス変換、`285311-285333` 仮想寸法、`121945-946` 描画バッファ→`0xB06C4C/50`）。"}
  - {target: 0xB06C4C, status: hypothesis, text: "- 先行: `v607_u_handoffA_movie_fit_geometry_ruling.md`（movie fit の scale/offset、`0xB06C4C/50`=640/480 初期値）、"}
  - {target: 0xb06c4c, status: hypothesis, text: "`0xb06c4c`(W) / `0xb06c50`(H) を読む命令は 2 つだけで、いずれも **width(`0xfcb`)/height(`0xfca`) trait の値**になる（x オフセットには使われない）:"}
  - {target: 0x581d9f, status: hypothesis, text: "0x581d9f: db054c6cb000   fild dword ptr [0xb06c4c]   ; W"}
  - {target: 0x581da9, status: hypothesis, text: "0x581da9: db05506cb000   fild dword ptr [0xb06c50]   ; H"}
  - {target: 0x581dc6, status: hypothesis, text: "0x581dc6: dc0d708da600   fmul qword ptr [0xa68d70]   ; * 960.0 (横長)"}
  - {target: 0x581dd2, status: hypothesis, text: "0x581dd2: d905a888a600   fld  dword ptr [0xa688a8]   ; 1280.0 (既定)"}
  - {target: 0x581de7, status: hypothesis, text: "0x581de7: push 0xfcb                                 ; width trait"}
  - {target: 0x581e18, status: hypothesis, text: "0x581e18: dc0da088a600   fmul qword ptr [0xa688a0]   ; * 1280.0 (縦長)"}
  - {target: 0x581e24, status: hypothesis, text: "0x581e24: d905788da600   fld  dword ptr [0xa68d78]   ; 960.0 (既定)"}
  - {target: 0x581e39, status: hypothesis, text: "0x581e39: push 0xfca                                 ; height trait"}
  - {target: 0x581de7, status: hypothesis, text: "この関数に **`0x581de7`(width) / `0x581e39`(height) 以外に座標を設定する trait push は無い**。"}
  - {target: 0xfad, status: hypothesis, text: "メニュー要素の x/y trait（`0xfad`=**x** / `0xfac`=**y** / `0xfab`=depth）を NiNode の translation"}
  - {target: 0x54, status: hypothesis, text: "`+0x54`(x) / `+0x58`(z) / `+0x5c`(y) へ書く関数が `FUN_0058e870`。"}
  - {target: 00582160, status: hypothesis, text: "**親が Menus Root（`FUN_00582160` の `+0x68`）のときだけ**、x から `virtualW*0.5`、y から `virtualH*0.5` を引く:"}
  - {target: 0x58F4D7, status: hypothesis, text: "0x58F4D7: call 0x582160                              ; screen() ルート取得"}
  - {target: 0x58F4E2, status: hypothesis, text: "0x58F4E2: mov ecx,[esi+0x10] / cmp ecx,[eax+0x68]     ; 要素の親 == Menus Root ?"}
  - {target: 0x58F4E5, status: hypothesis, text: "0x58F4E5: jne 0x58f522"}
  - {target: 0x58F4E7, status: hypothesis, text: "0x58F4E7: fld dword ptr [esp+0x3c]                    ; x (trait 0xfad)"}
  - {target: 0x58F4EF, status: hypothesis, text: "0x58F4EF: call 0x57d7a0                               ; virtualW"}
  - {target: 0x58F4F4, status: hypothesis, text: "0x58F4F4: fmul qword ptr [0xa2faa0]                   ; virtualW * 0.5"}
  - {target: 0x58F4FA, status: hypothesis, text: "0x58F4FA: fsubr qword ptr [esp+0x4c]                  ; x := x − virtualW*0.5"}
  - {target: 0x58F4FE, status: hypothesis, text: "0x58F4FE: fstp dword ptr [esp+0x3c]"}
  - {target: 0x58F502, status: hypothesis, text: "0x58F502: call 0x57d7f0                               ; virtualH"}
  - {target: 0x58F507, status: hypothesis, text: "0x58F507: fadd dword ptr [esp+0x44]                   ; virtualH + y"}
  - {target: 0x58F50F, status: hypothesis, text: "0x58F50F: call 0x57d7f0"}
  - {target: 0x58F514, status: hypothesis, text: "0x58F514: fmul qword ptr [0xa2faa0]                   ; virtualH * 0.5"}
  - {target: 0x58F51A, status: hypothesis, text: "0x58F51A: fsubr qword ptr [esp+0x4c]                  ; y := (virtualH+y) − virtualH*0.5"}
  - {target: 0x58F51E, status: hypothesis, text: "0x58F51E: fstp dword ptr [esp+0x44]"}
  - {target: 0x58F522, status: hypothesis, text: "0x58F522: mov eax,[esi+0x24]"}
  - {target: 0x58F52D, status: hypothesis, text: "0x58F52D: add eax, 0x54"}
  - {target: 0x58F530, status: hypothesis, text: "0x58F530: mov dword ptr [eax], edx                    ; node.x = x"}
  - {target: 0x58F539, status: hypothesis, text: "0x58F539: mov dword ptr [eax+8], edx                  ; node.y = y"}
  - {target: 0xA6A220, status: hypothesis, text: "trait 名は EXE 内文字列で確認: `0xA6A220:s=\"x\"` / `0xA6A21C:s=\"y\"` / `0xA6A214:s=\"zoom\"`（`v675b_names_out.txt`）。"}
  - {target: 0x57E84E, status: hypothesis, text: "0x57E84E: call 0x57d7a0                          ; virtualW"}
  - {target: 0x57E853, status: hypothesis, text: "0x57E853: fidiv dword ptr [0xb06c4c]            ; virtualW / W"}
  - {target: 0x57E859, status: hypothesis, text: "0x57E859: fimul dword ptr [esp+8]               ; × マウス x"}
  - {target: 0x57E85D, status: hypothesis, text: "0x57E85D: fadd dword ptr [esp+0x2c]             ; + 直前 ui x"}
  - {target: 0x57E992, status: hypothesis, text: "0x57E992: fild dword ptr [0xb06c4c]             ; W"}
  - {target: 0x57E9A4, status: hypothesis, text: "0x57E9A4: call 0x57d7a0                          ; virtualW"}
  - {target: 0x57E9A9, status: hypothesis, text: "0x57E9A9: fdivr qword ptr [esp+0x20]            ; s = W / virtualW"}
  - {target: 0x57E9B5, status: hypothesis, text: "0x57E9B5: fmul dword ptr [esi+0x20]             ; s * node.x"}
  - {target: 0x57E9BC, status: hypothesis, text: "0x57E9BC: fmul qword ptr [0xa2faa0]             ; W * 0.5"}
  - {target: 0x57E9C2, status: hypothesis, text: "0x57E9C2: faddp st(1)                            ; device_x = s*node.x + W*0.5"}
  - {target: 0x57E9D5, status: hypothesis, text: "; y は 0x57E9D5 fild [0xb06c50] … 0x57EA03 fstp [esi+0x34]"}
  - {target: 0xa2faa0, status: hypothesis, text: "`0xa2faa0` = f64 **0.5**。ui の可動域は `FUN_0057e330`=**+virtualW*0.5** / `FUN_0057e2d0`=**−virtualW*0.5**、"}
  - {target: 0x410544, status: hypothesis, text: "0x410544: fild dword ptr [0xb06c4c]   ; W"}
  - {target: 0x41054C, status: hypothesis, text: "0x41054C: fild dword ptr [eax]        ; contentW (bik 幅)"}
  - {target: 0x410556, status: hypothesis, text: "0x410556: fmul st(4)                  ; contentW * scale"}
  - {target: 0x410558, status: hypothesis, text: "0x410558: fsubp st(1)                 ; W − contentW*scale"}
  - {target: 0x41055A, status: hypothesis, text: "0x41055A: fmul st(2)                  ; × 0.5"}
  - {target: 0x410654, status: hypothesis, text: "0x410654: fild dword ptr [0xb06c4c]"}
  - {target: 0x41065C, status: hypothesis, text: "0x41065C: fild dword ptr [eax]"}
  - {target: 0x410668, status: hypothesis, text: "0x410668: fmulp st(2)"}
  - {target: 0x410673, status: hypothesis, text: "0x410673: fsubrp st(1)"}
  - {target: 0x410675, status: hypothesis, text: "0x410675: fmul qword ptr [0xa2faa0]   ; × 0.5"}
  - {target: 0x54, status: hypothesis, text: "ワイド画面で x(`+0x54`) を動かすのは `_DAT_00a6b808`=**214.0**（v675 (a)）の加減算で、"}
  - {target: 0x307961, status: hypothesis, text: "**Credits スクロール**（`0x307961`: `+0x54 = +0x54 + 214.0`）と **SaveLoad**（`0x322299`: `−214.0`）の 2 箇所のみ。"}
  - {target: 0x58F4F4, status: hypothesis, text: "| 1280×960 | 1.000000 | 1280.0000 | 100.0000 | 100.0000 | **0.0000** | 0x58F4F4 で −640 / 0x57E9BC で +640 |"}
  - {target: 0x58F4F4, status: hypothesis, text: "| 960×480 | 0.500000 | 1920.0000 | 50.0000 | 210.0000 | **160.0000** | 0x58F4F4 で −960 / 0x57E9BC で +480 |"}
  - {target: 0x58F4F4, status: hypothesis, text: "- **960×480 で原版 x=50** = `100·(960/1920)`。命令レベルでは `node.x = 100 − 1920/2 = −860`（0x58F4F4）、"}
  - {target: 0x57E9C2, status: hypothesis, text: "`device = 480 + 0.5·(−860) = 50`（0x57E9C2）。port=210 はこれに `(960 − 1280·0.5)/2 = 160` を加えた値。"}
  - {target: 0057e7c0, status: hypothesis, text: "- 逆アセンブル: capstone 5.0.7（`uv run --with capstone python`）で `FUN_0057e7c0`(0x57e7c0)、"}
  - {target: 0058e870, status: hypothesis, text: "`FUN_0058e870` の centre 部(0x58f490–0x58f540)、`FUN_004104c0`(0x4104c0)、`FUN_004105f0`(0x4105f0)。"}
  - {target: 0xA6A220, status: hypothesis, text: "- trait 名: `v675b_names.py` → `/mnt/d/re/v675b_names_out.txt`（`0xA6A220`=\"x\"、`0xA6A21C`=\"y\"）。"}
値表: claims.tsv#37360-37463, targets.tsv

# v675 — キャンバス→端末のスケーリング規則（letterbox / stretch）

チケット: **#217 / #230 の座標全般**（chargen メニュー・レース/性別パネルの device 座標）。
対象: 1280x960 キャンバスから実画面（render surface）への変換。倍率の式・丸め・端数・非 4:3 画面の扱い。
port 側の現状（読むだけ）: `app/src/main/cpp/ui/race_sex_panel.cpp:590 layoutScale()`（`min(sw/1280, sh/960)`）、
`:598-606 canvasOriginX/Y`、`:608-615 panelOriginX/Y`。

---

## 事実

### (a) 定数（アドレス・生バイト・値。データで確認）

実行ファイルは `D:\re\Oblivion.exe`（`/mnt/d/re/Oblivion.exe`、7.5M、PE32 imagebase `0x400000`）。
`.rdata` RVA `0x628000` / rawptr `0x627200`、`.data` RVA `0x603000`（→ `0xb02000`）… 正確な値は下記の raw バイトで示す。

| 記号 | VA | 生バイト（file） | 型 | 値 | 用途 |
|---|---|---|---|---|---|
| `_DAT_00a688a8` | `0x00a688a8` | `00 00 a0 44` | f32 | **1280.0** | ルート width の既定（縦長時） |
| `_DAT_00a688a0` | `0x00a688a0` | `00 00 00 00 00 00 94 40` | f64 | **1280.0** | 縦長時 height=`(H/W)*1280` |
| `_DAT_00a68d78` | `0x00a68d78` | `00 00 70 44` | f32 | **960.0** | ルート height の既定（横長時） |
| `_DAT_00a68d70` | `0x00a68d70` | `00 00 00 00 00 00 8e 40` | f64 | **960.0** | 横長時 width=`(W/H)*960` |
| `_DAT_00a31c70` | `0x00a31c70` | `00 00 00 00 00 00 e8 3f` | f64 | **0.75** | 4:3 判定（`H/W` と比較） |
| `_DAT_00a2faa0` | `0x00a2faa0` | `00 00 00 00 00 00 e0 3f` | f64 | **0.5** | 中央寄せ係数 |
| `_DAT_00a6b808` | `0x00a6b808` | `00 00 00 00 00 c0 6a 40` | f64 | **214.0** | ワイド画面の x 補正（Credits/Save 等） |
| `_DAT_00a6cba0` | `0x00a6cba0` | `00 00 00 00 00 00 64 40` | f64 | **160.0** | ワイド補正の高さ（SaveLoad） |
| `DAT_00b06c4c` | `0x00b06c4c` | `80 02 00 00` | i32 | 起動時 640 | **実行時＝描画バッファ幅 `W`** |
| `DAT_00b06c50` | `0x00b06c50` | `e0 01 00 00` | i32 | 起動時 480 | **実行時＝描画バッファ高 `H`** |

- `0xB06C4C`/`0xB06C50` は静的初期値 640/480（v607 と同じ）。実行時は `FUN_00498340`（`0x4983FA`）が
  描画バッファ `0xB350CC`/`0xB350D0` から上書きする（`docs/Oblivion_decompiled.c:121945-946`）。＝**DPI ではなく surface 画素**。
- 1280/960 は **f32 と f64 の両方**に存在する（v664 の「EXE に定数なし」は誤り。f32 だけを `.text` 即値で探していた）。
  知り方: データで確認（raw バイト読取）。

### (b) ルート画面の width/height 決定 `FUN_00581cc0`（命令で確認。ここが倍率の土台）

`FUN_00582160` が返す「スクリーンルート」（`0x138e screen()` の実体、`DAT_00b3a6e0`）を
`FUN_00581cc0`（`0x581cc0`、名前 "InterfaceManager: Menus Root"）が初期化する。
この関数でルートの **width trait（`0xfcb`）と height trait（`0xfca`）** が次で決まる（逆アセンブル原文）:

```
0x581d9f: db054c6cb000   fild dword ptr [0xb06c4c]   ; W
0x581da9: db05506cb000   fild dword ptr [0xb06c50]   ; H
0x581dc6: dc0d708da600   fmul qword ptr [0xa68d70]   ; * 960.0
0x581dd2: d905a888a600   fld  dword ptr [0xa688a8]   ; 1280.0（既定）
0x581e18: dc0da088a600   fmul qword ptr [0xa688a0]   ; * 1280.0
0x581e24: d905788da600   fld  dword ptr [0xa68d78]   ; 960.0（既定）
```

対応する式（`docs/Oblivion_decompiled.c:288576-288585`）:

```
// width (0xfcb)
fVar3 = 1280.0f;
if (H < W) fVar3 = (W / H) * 960.0;      // 横長
FUN_0058ceb0(0xfcb, fVar3);
// height (0xfca)
fVar3 = 960.0f;
if (W < H) fVar3 = (H / W) * 1280.0;     // 縦長
FUN_0058ceb0(0xfca, fVar3);
```

つまり **横長では「高さ 960 固定・幅 = 960×(W/H)」、縦長では「幅 1280 固定・高さ = 1280×(H/W)」**。
4:3 でだけ 1280×960 になる。知り方: 命令で確認（capstone 逆アセンブル）＋ソースで確認（decompile）。

### (c) 仮想画面サイズ関数 `FUN_0057d7a0` / `FUN_0057d7f0`（命令で確認）

```
FUN_0057d7a0:  if (H < W) return (W/H)*960;   else return 1280;   // ＝仮想 width
FUN_0057d7f0:  if (W < H) return (H/W)*1280;  else return 960;    // ＝仮想 height
```
（`docs/Oblivion_decompiled.c:285311-285333`。逆アセンブル `0x57d7c8 fmul qword [0xa68d70]` /
`0x57d7de fld dword [0xa688a8]`、`0x57d818 fmul qword [0xa688a0]` / `0x57d82e fld dword [0xa68d78]`。）
(b) のルート trait と同じ値で、両者が一致する＝仮想座標空間の幅・高さ。知り方: 命令で確認。

### (d) 仮想座標 ↔ device 画素の倍率（命令で確認）

カーソル/マウスの device 画素 → 仮想座標変換 `FUN_0057e7c0`（`docs/Oblivion_decompiled.c:286159`）:

```
fVar10 = (FUN_0057d7a0() / DAT_00b06c4c) * mouse_x + root.x;   // 仮想 width / 実 W
```

逆アセンブルに `0x57e853 fidiv dword ptr [0xb06c4c]`（仮想幅 ÷ 実幅）がある。
`FUN_0057d7a0()/W = ((W/H)*960)/W = 960/H` なので

```
device → ui :  ui = device × (960 / H)
ui → device :  device = ui × (H / 960)          … 縦横同一倍率（等方）
```

＝ **倍率は常に `H/960`（横長）/ `W/1280`（縦長）で、両軸共通**。ルートの原点は (0,0)（letterbox オフセット無し）。
知り方: 命令で確認（decompile＋逆アセンブル）。

### (e) XML 座標（データで確認）

正典 `D:\re\race_sex_menu.xml`（raw md5 `d367341334fa89101ba4fc077edb52fe`、22156 B、705 行。`md5sum` で照合一致）。

- `race_background`（`/mnt/d/re/race_sex_menu.xml:19-32`）: `<x> 70 </x>`（**絶対**）、
  `<y>` = `screen().height − me().height` `÷ 2`、`user0=560` / `user1=740`。＝左上アンカー＋縦のみ中央寄せ。
- `race_window`（`/mnt/d/re/race_sex_menu.xml:45` 付近、`RE_EXE_REPORT.md:4513`）: 親 `race_background` の `x=30, y=85, w=500, h=558`。
  → パネル絶対位置 = ui **x=100, y=195**（port の `PANEL_CANVAS_X/Y` と一致）。
- `race_player_grab`: `x=650, w=800, y=0, h=1000`（画面右の 3D モデル枠）。

知り方: データで確認（XML 直読＋md5）。

### (f) port の現状（ソースで確認。読むだけ）

`app/src/main/cpp/ui/race_sex_panel.cpp:590-615` は
`layoutScale = min(sw/1280, sh/960)`、`canvasOriginX/Y = (screen − 1280x960·s)/2`、`panelOrigin = canvasOrigin + 100/195·s`。
`race_sex_panel.h:394-397`: `CANVAS_WIDTH=1280`, `CANVAS_HEIGHT=960`, `PANEL_CANVAS_X=100`, `PANEL_CANVAS_Y=195`。

### 検算（python3。暗算せず出力を引用）

```
1280x960: scale=1.00000 virtual=(1280.0000,960.0000)
    panel origin  original=(100.000,195.000)  port=(100.000,195.000)  dx=0.000
960x480: scale=0.50000 virtual=(1920.0000,960.0000)
    panel origin  original=(50.000,97.500)   port=(210.000,97.500)   dx=160.000
1920x1080: scale=1.12500 virtual=(1706.6667,960.0000)
    panel origin  original=(112.500,219.375) port=(352.500,219.375)  dx=240.000
960x421: scale=0.43854 virtual=(2189.0736,960.0000)
    panel origin  original=(43.854,85.516)   port=(243.187,85.516)   dx=199.333
16:9 extra half-width = 213.3333  (const 214.0)
```

`dx = port.canvasOriginX = (W − 1280·s)/2`。`_DAT_00a6b808=214.0` は 16:9 の
「余分な幅の半分 `((W/H)·960 − 1280)/2 = 213.33`」とほぼ一致（ワイド補正の根拠）。

---

## 判定

条件は「倍率の式 / letterbox か stretch か / 非等方か / 端数・最小 1px / 4:3 以外」。

- **倍率の式 = `scale = min(W/1280, H/960)`**（横長で `H/960`、縦長で `W/1280`、両軸共通）。port の式と同じ。
  判定: [確定(命令)]（(b)(c)(d)）。知り方: 命令で確認。
- **letterbox か stretch か = どちらでもない**。原版は**アスペクト可変の仮想キャンバス**で、
  横長なら「高さ 960 固定・幅 = 960×(W/H)」、縦長なら「幅 1280 固定・高さ = 1280×(H/W)」。
  仮想キャンバスのアスペクトは常に実画面と一致するので、**letterbox の余白も stretch の歪みも発生しない**
  （実質は高さ基準の一様スケール）。原点は (0,0)。判定: [確定(命令)]（(b)(d)）。
- **等方か = 等方**（`ui→device` は両軸 `H/960`）。判定: [確定(命令)]（(d) の `fidiv`＋`fmul`）。知り方: 命令で確認。
- **端数・丸め = float 経路で丸め無し**。倍率・座標は f32/f64 のまま（ルート trait へ `float` 格納、マウス経路は f64）。
  **最小 1px クランプは変換部に無い**。判定: [部分確定]（変換部は確認、描画以降の丸めは未確認）。知り方: 命令で確認（一部推測）。
- **4:3 以外の振る舞い = 余白は右（横長）/下（縦長）に増える**。左寄せ要素（`race_background x=70`）は
  **左上アンカーのまま**（device x = 70·s）で、右へは寄らない。`screen()` 基準で中央寄せする XML
  （`generic_background` の `(screen().width − me().width)/2`）だけが device 中央へ再センタされる。
  判定: [確定(命令)]（(b)(e)）＋[部分確定]（一般の XML は (e) の 1 例と report §24 の式から）。知り方: 命令で確認＋データで確認。
- **port との差 = 水平 letterbox オフセット `(W − 1280·s)/2` の有無のみ**。原版は 0、port は
  `(W − 1280·s)/2` を加算する。縦方向は横長で一致（port の `canvasOriginY` は `H = 960·s` のため 0）。
  判定: [確定(命令)]（検算表）。知り方: 命令で確認＋ソースで確認。
- **影響（#217/#230 への効き方）**: 非 4:3 で、絶対 `x` を持つ要素の device x が port は
  右へ `dx` ずれる（下の陰性対照の表）。`race_window`/`race_button_done` 系はすべて `dx` 分ずれる。
  4:3（`s=1`）と、`screen()` で中央寄せする要素だけは一致する。
- **文書との食い違い（AGENTS「docs と code が矛盾したら指摘」）**:
  - `RE_EXE_REPORT.md:1833` は `_DAT_00a31c70` を「4:3 = **1.3333**」と書くが、実値は f64 **0.75**（比較は `H/W`）。
  - `v664_label_color_and_scale.md:129` は「1280/960 は `.text` 即値として 0 件・基準解像度は EXE に定数として無い」と書くが、
    **f32/f64 で `.rdata` に存在**する（(a)）。
  - `v664 …:134` の「letterbox」判定は誤り（原版は原点 (0,0) の可変キャンバス。中央寄せオフセットは無い）。
  - `RE_EXE_REPORT.md:1844` は `<C>` の除数 `_DAT_00a3ddd8` を「1000.0f 相当」と書くが、実値は f64 **255.0**。

---

## 陰性対照

同一要素（`race_window` 左上＝ui (100,195)）を、4:3 と 2:1 に加え 16:9・実機 surface で比較。
`original = ui·s`、`port = (W−1280·s)/2 + ui·s`、`s = min(W/1280, H/960)`。

| 画面 (W×H) | aspect | `s` | 仮想 (vw×960) | original x,y | port x,y | `dx` |
|---|---|---|---|---|---|---|
| 1280×960 | 1.3333 | 1.00000 | 1280.0 | 100.000, 195.000 | 100.000, 195.000 | **0.000** |
| 960×480 | 2.0000 | 0.50000 | 1920.0 | 50.000, 97.500 | 210.000, 97.500 | **160.000** |
| 1920×1080 | 1.7778 | 1.12500 | 1706.667 | 112.500, 219.375 | 352.500, 219.375 | **240.000** |
| 960×421（Echo Show surface） | 2.2803 | 0.43854 | 2189.074 | 43.854, 85.516 | 243.187, 85.516 | **199.333** |

- 4:3 では両者が一致（`dx=0`）＝式の基準点。判定: PASS。
- 2:1（960×480）では原版 `x=50`・port `x=210` で **`dx=160` ずれる**（y は両者 97.5 で一致）。判定: PASS（式どおり変化）。
- 16:9・実機 surface でも `dx = (W−1280·s)/2` が単調に増える。判定: PASS。
- `dx` が「letterbox オフセットそのもの」であり、原版には無い量であることを示す。

---

## 未確定

- **最小 1px クランプの有無**。変換部（(b)(c)(d)）にはクランプ命令を観測していないが、
  描画パイプライン後段（タイル矩形の整数化など）は追えていない。判定: [未確定]。知り方: −。
- **3D シーン viewport・HUD・フォントの倍率が同じ 960 基準か**。本稿はメニュー UI ルート（`FUN_00581cc0`）に限る。
  `FUN_00411160`（`0x411160`）等は `_DAT_00a31c70` を使う別系統（3D カメラ aspect）で、UI とは別レイヤ。判定: [未確定]。
- **縦長（`W < H`）の実機挙動**。式は `width=1280・height=(H/W)·1280` だが、Oblivion PC に縦長画面の実例が無く、
  実描画は未観測。判定: [未確定]。
- **`FUN_0057e7c0` のクランプ部の完全な式**（マウス座標の上下限）。倍率の根拠（`fidiv`）は確認済みだが全式は未読。判定: [未確定]。
- **v664 の「1280/960 定数なし」記述をどう訂正するか**（本稿 (a) が反例）。台帳側の更新は未実施。判定: [未確定]。

---

## 来歴

- 2026-12-04 起票（v675）。骨子（4 見出し）を probe 前に保存。
- 定数: `D:\re\Oblivion.exe` の PE セクションを自前 python で写像し raw バイト読取（`.rdata` rawptr `0x627200`、`.data` rawptr `0x700c00`）。
- 逆アセンブル: capstone 5.0.7（`uv run --with capstone python`、Windows path `D:\re\Oblivion.exe` で開く。WSL path は uv の Windows python から不可）。
  `0x581cc0`（`FUN_00581cc0`）、`0x57d7a0`（`FUN_0057d7a0/f0`）、`0x57e7c0`（`FUN_0057e7c0`）。
- ソース: `docs/Oblivion_decompiled.c`（`288576-288585` ルート trait、`286159` マウス変換、`285311-285333` 仮想寸法、`121945-946` 描画バッファ→`0xB06C4C/50`）。
- XML: `D:\re\race_sex_menu.xml`（raw md5 `d367341334fa89101ba4fc077edb52fe`）、`docs/RE_EXE_REPORT.md:4501-4515`。
- port: `app/src/main/cpp/ui/race_sex_panel.cpp:590-615`、`race_sex_panel.h:394-397`（読むだけ）。
- 検算: `python3`（`min(sw/1280, sh/960)`・矩形・`dx`）。算術は暗算せず python 出力を引用。
- 先行: `v607_u_handoffA_movie_fit_geometry_ruling.md`（movie fit の scale/offset、`0xB06C4C/50`=640/480 初期値）、
  `v664_label_color_and_scale.md`（§2 変換規則。本稿で letterbox 判定と「定数なし」を訂正）、`v672_scale_0439.md`（surface 高さ 421）。

---

# v675 追補 — メニュー x の device 座標化命令（中央寄せの有無）

対象: `#217` / `#230`（chargen メニュー・レース/性別パネルの device x）。上の本文（v675）は結論のみで、
**device x を組む命令列**を示していなかった。本節はそれを提示する。判断基準は
「原作が `(W − contentW)/2` 系の中央寄せを **device x に** 残すか」の 1 点。
本節は既存本文を書き換えない（追補のみ）。

## 事実

### (補1) ルート trait 設定 `FUN_00581cc0` は W/H を幅・高さにだけ使う（命令で確認）

`0xb06c4c`(W) / `0xb06c50`(H) を読む命令は 2 つだけで、いずれも **width(`0xfcb`)/height(`0xfca`) trait の値**になる（x オフセットには使われない）:

```
0x581d9f: db054c6cb000   fild dword ptr [0xb06c4c]   ; W
0x581da9: db05506cb000   fild dword ptr [0xb06c50]   ; H
0x581dc6: dc0d708da600   fmul qword ptr [0xa68d70]   ; * 960.0 (横長)
0x581dd2: d905a888a600   fld  dword ptr [0xa688a8]   ; 1280.0 (既定)
0x581de7: push 0xfcb                                 ; width trait
0x581e18: dc0da088a600   fmul qword ptr [0xa688a0]   ; * 1280.0 (縦長)
0x581e24: d905788da600   fld  dword ptr [0xa68d78]   ; 960.0 (既定)
0x581e39: push 0xfca                                 ; height trait
```

この関数に **`0x581de7`(width) / `0x581e39`(height) 以外に座標を設定する trait push は無い**。
W/H から x オフセットを組む減算・除算は無い。
知り方: 命令で確認（capstone 逆アセンブル、`out664_fn581cc0.txt`）。判定 [確定(命令)]。

### (補2) レイアウト `FUN_0058e870` は Menus Root の子の x から `−virtualW/2` を引く（命令で確認）

メニュー要素の x/y trait（`0xfad`=**x** / `0xfac`=**y** / `0xfab`=depth）を NiNode の translation
`+0x54`(x) / `+0x58`(z) / `+0x5c`(y) へ書く関数が `FUN_0058e870`。
**親が Menus Root（`FUN_00582160` の `+0x68`）のときだけ**、x から `virtualW*0.5`、y から `virtualH*0.5` を引く:

```
0x58F4D7: call 0x582160                              ; screen() ルート取得
0x58F4E2: mov ecx,[esi+0x10] / cmp ecx,[eax+0x68]     ; 要素の親 == Menus Root ?
0x58F4E5: jne 0x58f522
0x58F4E7: fld dword ptr [esp+0x3c]                    ; x (trait 0xfad)
0x58F4EF: call 0x57d7a0                               ; virtualW
0x58F4F4: fmul qword ptr [0xa2faa0]                   ; virtualW * 0.5
0x58F4FA: fsubr qword ptr [esp+0x4c]                  ; x := x − virtualW*0.5
0x58F4FE: fstp dword ptr [esp+0x3c]
0x58F502: call 0x57d7f0                               ; virtualH
0x58F507: fadd dword ptr [esp+0x44]                   ; virtualH + y
0x58F50F: call 0x57d7f0
0x58F514: fmul qword ptr [0xa2faa0]                   ; virtualH * 0.5
0x58F51A: fsubr qword ptr [esp+0x4c]                  ; y := (virtualH+y) − virtualH*0.5
0x58F51E: fstp dword ptr [esp+0x44]
0x58F522: mov eax,[esi+0x24]
0x58F52D: add eax, 0x54
0x58F530: mov dword ptr [eax], edx                    ; node.x = x
0x58F539: mov dword ptr [eax+8], edx                  ; node.y = y
```

trait 名は EXE 内文字列で確認: `0xA6A220:s="x"` / `0xA6A21C:s="y"` / `0xA6A214:s="zoom"`（`v675b_names_out.txt`）。
知り方: 命令で確認（capstone、`v675c_out.txt`）＋データで確認（文字列）。

### (補3) 画面要素→device 変換 `FUN_0057e7c0` は中心基準（命令で確認）

`FUN_0057e7c0`（カーソル/画面要素）の device x/y は **中心フレーム基点**:

```
; device→ui (マウス)
0x57E84E: call 0x57d7a0                          ; virtualW
0x57E853: fidiv dword ptr [0xb06c4c]            ; virtualW / W
0x57E859: fimul dword ptr [esp+8]               ; × マウス x
0x57E85D: fadd dword ptr [esp+0x2c]             ; + 直前 ui x
; ui→device
0x57E992: fild dword ptr [0xb06c4c]             ; W
0x57E9A4: call 0x57d7a0                          ; virtualW
0x57E9A9: fdivr qword ptr [esp+0x20]            ; s = W / virtualW
0x57E9B5: fmul dword ptr [esi+0x20]             ; s * node.x
0x57E9BC: fmul qword ptr [0xa2faa0]             ; W * 0.5
0x57E9C2: faddp st(1)                            ; device_x = s*node.x + W*0.5
; y は 0x57E9D5 fild [0xb06c50] … 0x57EA03 fstp [esi+0x34]
;           device_y = H*0.5 − s*node.y
```

`0xa2faa0` = f64 **0.5**。ui の可動域は `FUN_0057e330`=**+virtualW*0.5** / `FUN_0057e2d0`=**−virtualW*0.5**、
`FUN_0057e390`=**−virtualH*0.5** / `FUN_0057e3f0`=**+virtualH*0.5`（同 0.5 係数）→ **ui は中心基準の座標系**。
知り方: 命令で確認（`v675b_out.txt`）。

### (補4) 恒等式 — 補2 と補3 が相殺し device x = `s`·絶対 xml x（python 検算）

```
node.x = xml_x − virtualW/2                       (補2)
device_x = W/2 + s·node.x ,  s = W/virtualW       (補3)
         = W/2 + (W/virtualW)·xml_x − (W/virtualW)·(virtualW/2)
         = (W/virtualW)·xml_x                     ← W/2 が消える
```

検算（`v675c_arith_out.txt`、panel 絶対 xml x = 100）:

```
W=1280 H= 960  virtW=1280.0000  s=1.000000  original_x=100.0000  identity=100.0000  diff=0.0e+00
W= 960 H= 480  virtW=1920.0000  s=0.500000  original_x= 50.0000  identity= 50.0000  diff=0.0e+00
W=1920 H=1080  virtW=1706.6667  s=1.125000  original_x=112.5000  identity=112.5000  diff=-1.1e-13
W= 960 H= 421  virtW=2189.0736  s=0.438542  original_x= 43.8542  identity= 43.8542  diff=-2.1e-14
```

知り方: 命令で確認（補2/補3）＋実行で観測（検算）。

### (補5) `(W − contentW)·0.5` は movie fit にのみ実在（メニュー経路には無い）（命令で確認）

EXE 全体で `(W − contentW)·0.5` 形の命令列は **Bink 動画再生の 2 関数だけ**:

```
FUN_004104c0 (movie open):
0x410544: fild dword ptr [0xb06c4c]   ; W
0x41054C: fild dword ptr [eax]        ; contentW (bik 幅)
0x410556: fmul st(4)                  ; contentW * scale
0x410558: fsubp st(1)                 ; W − contentW*scale
0x41055A: fmul st(2)                  ; × 0.5
FUN_004105f0 (movie fit):
0x410654: fild dword ptr [0xb06c4c]
0x41065C: fild dword ptr [eax]
0x410668: fmulp st(2)
0x410673: fsubrp st(1)
0x410675: fmul qword ptr [0xa2faa0]   ; × 0.5
```

対応ソース: `docs/Oblivion_decompiled.c:9339` / `:9400`（`"Could not allocate textures for %s playback."` の動画経路）。
メニュー要素を描く関数群にこの形は無い。知り方: 命令で確認（`v675c_out.txt`）。

### (補6) ワイド補正は固定定数 214.0（特定メニューのみ）（命令で確認）

ワイド画面で x(`+0x54`) を動かすのは `_DAT_00a6b808`=**214.0**（v675 (a)）の加減算で、
**Credits スクロール**（`0x307961`: `+0x54 = +0x54 + 214.0`）と **SaveLoad**（`0x322299`: `−214.0`）の 2 箇所のみ。
これは `(W − 1280·s)/2` ではなく 4:3 以外で一律の定数。`race_sex`（`race_background`/`race_window`）側に
この加算は無い（`_DAT_00a6b808` の参照は上記 2 箇所だけ）。知り方: 命令で確認（ソース参照一覧）＋データで確認。

## 判定

- **原作メニュー経路の device x に `(W − contentW)/2` は残らない**。
  中央寄せ系の計算自体は存在する（補2 の `−virtualW/2`）が、補3 の `+W/2` と**対で相殺**する（補4）。
  判定: [確定(命令)]（補2・補3・補4）。
- **device_x = `s`·(絶対 xml x)、`s = W/virtualW`、原点 (0,0)**（横長で `s=H/960`）。判定: [確定(命令)]（補4 検算 diff≈1e-13）。
- **`dx = (W − 1280·s)/2` に相当する計算は原作メニュー経路に存在しない**。反例の探索範囲:
  補1 に x オフセット無し / 補2+補3 は相殺 / 補5 は動画専用 / 補6 は固定 214.0。
  判定: [確定(命令)]（補1・補5・補6）。
- **port の差は `canvasOriginX = (W − 1280·s)/2` を足すことだけ**。これが #217/#230 の divergence。
  原作 device x = `s`·xml、port = `(W−1280·s)/2 + xml·s`（付加項 `(W−1280·s)/2` が余分）。判定: [確定(命令)]（補4＋検算表）。

## 陰性対照

同一要素（`race_window` 左上 = 絶対 ui x=100）で `s` と offset を比較。
`original = W/2 + s·(100 − virtualW/2)`（補2+補3）、`port = (W−1280·s)/2 + 100·s`。

| 画面 (W×H) | `s` | virtW | original x | port x | 差 | 原版の根拠（命令） |
|---|---|---|---|---|---|---|
| 1280×960 | 1.000000 | 1280.0000 | 100.0000 | 100.0000 | **0.0000** | 0x58F4F4 で −640 / 0x57E9BC で +640 |
| 960×480 | 0.500000 | 1920.0000 | 50.0000 | 210.0000 | **160.0000** | 0x58F4F4 で −960 / 0x57E9BC で +480 |
| 1920×1080 | 1.125000 | 1706.6667 | 112.5000 | 352.5000 | **240.0000** | 同上 |
| 960×421 | 0.438542 | 2189.0736 | 43.8542 | 243.1875 | **199.3333** | 同上（W=960, H=421） |

- **1280×960 で `dx=0`**（原版 `original`=port=100）。`−virtualW/2`(−640) と `+W/2`(+640) が厳密に相殺。
  判定: PASS（補4 検算 diff=0.0e+00）。
- **960×480 で原版 x=50** = `100·(960/1920)`。命令レベルでは `node.x = 100 − 1920/2 = −860`（0x58F4F4）、
  `device = 480 + 0.5·(−860) = 50`（0x57E9C2）。port=210 はこれに `(960 − 1280·0.5)/2 = 160` を加えた値。
  判定: PASS（補4 検算 original=50.0000）。
- 対照: **動画経路は中央寄せする**。1280×720 の bik を 960×480 で再生すると
  `(W − contentW·scale)/2 = 53.3333`（補5、`v675c_arith_out.txt`）。メニュー径路の 0 と対比。
  判定: PASS（補5 の命令列が存在する）。

## 未確定

- **Gamebryo renderer 内部の ortho/viewport**。補3 の `+W/2` を直接観測したのは `FUN_0057e7c0`（カーソル経路）
  のみ。一般要素の `+W/2` は「renderer が中心フレームを viewport へ写す」と**推定**（補2 が全 Menus Root 子に
  一律 `−virtualW/2` する事実からの逆算）。描画 API 内部は未読。判定: [部分確定]。知り方: 推測。
- **子要素（`race_window`）の局所 x**。補2 は「親が Menus Root のとき」だけ減算する。`race_window` は
  `race_background` の子なので直接は減算されず、親の絶対ノード位置に加算される（`device = s·(70+30)`）。
  途中ノード（NiNode 階層）の座標合成そのものは未読。判定: [部分確定]。知り方: 命令で確認＋推測。
- **カーソル中心フレームと要素中心フレームが同一変換か**。両者は `s` と `W/2` を共有するが、
  カーソルは `FUN_0057e7c0` が手計算、要素は renderer 任せ。同一である直接の証拠は未取得。判定: [未確定]。
- **`_DAT_00a6b808`=214.0 の導出**。`((W/H)·960 − 1280)/2` の 16:9 値 213.33 に近いが、コンパイル時定数で
  runtime 計算ではない。どの解像度を想定した値かは未確認。判定: [未確定]。知り方: −。

## 来歴（追補）

- 2026-12-04 追補起票（v675b）。骨子（4 見出し）を probe 前に保存。
- 逆アセンブル: capstone 5.0.7（`uv run --with capstone python`）で `FUN_0057e7c0`(0x57e7c0)、
  `FUN_0058e870` の centre 部(0x58f490–0x58f540)、`FUN_004104c0`(0x4104c0)、`FUN_004105f0`(0x4105f0)。
  出力: `/mnt/d/re/v675b_out.txt`（FUN_0057e7c0, FUN_00405370, FUN_00579320, movie 2 関数）、
  `/mnt/d/re/v675c_out.txt`（FUN_0058e870 centre 部＋movie）。
- trait 名: `v675b_names.py` → `/mnt/d/re/v675b_names_out.txt`（`0xA6A220`="x"、`0xA6A21C`="y"）。
- バイト列: `v675b_bytes.py` → `/mnt/d/re/v675b_bytes_out.txt`（capstone `.bytes` で補1〜補5 の命令列を再掲）。
- ソース: `docs/Oblivion_decompiled.c` 286123-286235（FUN_0057e7c0）、298509-299160（FUN_0058e870）、
  9339 / 9400（movie `(W−contentW)*0.5`）、307961 / 322299（`_DAT_00a6b808` 214.0）。
- 検算: `python3 /mnt/d/re/v675c_arith.py` → `/mnt/d/re/v675c_arith_out.txt`（恒等式 diff≈1e-13、movie dx=53.3333）。
- port: `app/src/main/cpp/ui/race_sex_panel.cpp:590-616`（読むだけ。`canvasOriginX` は v675 で 0 済み）。
- 効くチケット: **#217**（chargen メニュー device 座標）/ **#230**（レース/性別パネル device 座標）。
