id: v607
title: v607 — 依頼 A 裁定: 前景ムービーの fit basis の画面上の幾何（`FUN_004104C0` の a6 実効）＝**アスペクト保存フィット（基準軸ぴったり＋非基準軸は余り=黒帯／超過=クロップ）**
claim: 判定: [確定(命令)] / [確定負] / [部分確定]
status: confirmed
kind: 裁定
targets: 0xB06C4C, 0xB06C50, 0xB06C5C, 0xA2FAA0, 0xB06C64, 0xB350CC, 0xB350D0, 0x40FA20, 0x4104C0, 0x41052F, 0x497C18, 0x497EDF
evidence: 確定(命令), 部分確定
created: 2026-11-20
split: none
claims:
  - {target: 0xB06C4C, status: hypothesis, text: "| **A-2** 640/480 はスケール係数か描画先論理解像度か | **[確定(命令)]** | **どちらでもない。640/480 は `0xB06C4C`/`0xB06C50` の静的初期値**（`.data` 実測）で、**実行時は起動時に実画面（描画バッファ）寸法へ上書き**される（`FUN_00498340` L121945-121946: `0xB06C4C=0xB06C5C`／`0xB06C50=0xB06C64`、この 2 値は `FUN_00497E70` が描画バッファ `0xB350CC`/`0xB350D0` から設定）。したがって **`scale = 実画面の基準軸寸法 / フレームの基準軸寸法`**（幅基準＝実W/フレームW、高さ基準＝実H/フレームH）。640/480 は「16:9 ではない既定ウィンドウ（640×480）」の初期値にすぎない。 |"}
  - {target: 004104C0, status: hypothesis, text: "### 2.1 `FUN_004104C0` の fit 計算（`0x4104C0`・decompiled L9297-9364）"}
  - {target: 0x280, status: hypothesis, text: "param_1[1] = renderer[+0x280]                  // 描画バッファ/レンダラ"}
  - {target: 0x41052F, status: hypothesis, text: "param_1[5] = fVar3                             // scale（float 格納: 0x41052F fst [esi+0x14]）"}
  - {target: 0x41053C, status: hypothesis, text: "if (a6==0) param_1[6] = (実W - frame.W*scale) * 0.5   // x offset（中央揃え） 0x41053C-0x41055C"}
  - {target: 0x410571, status: hypothesis, text: "if (a6!=0) param_1[7] = 0.5 * (実H - frame.H*scale)   // y offset（中央揃え） 0x410571-0x41058D"}
  - {target: 00a2faa0, status: hypothesis, text: "- `_DAT_00a2faa0` = **`0.5`（f64, `0xA2FAA0` 実測 `000000000000e03f`）**＝オフセットの 1/2（中央揃え）の係数。"}
  - {target: 00a2fc78, status: hypothesis, text: "- `_DAT_00a2fc78` = `4294967296.0f`（`0xA2FC78`）＝int→float 変換補助（負値の 2^32 補正）。"}
  - {target: 0xB06C4C, status: hypothesis, text: "static .data:  0xB06C4C=640 / 0xB06C50=480 / 0xB06C5C=640 / 0xB06C64=480   (probe u20_5)"}
  - {target: 0x497C18, status: hypothesis, text: "0x497C18  mov [0xB06C5C], eax     ; FUN_00497E70 内（描画バッファ再生成）"}
  - {target: 0x497EDF, status: hypothesis, text: "0x497EDF  mov [0xB06C5C], eax     ; 同上"}
  - {target: 0xB350CC, status: hypothesis, text: "- `0xB350CC`/`0xB350D0` = **描画バッファの幅/高**（v600 で [確定(命令)]: `0x497E70` が設定元）。"}
  - {target: 0xB06C4C, status: hypothesis, text: "- よって `0xB06C4C`/`0xB06C50` は**起動時に実画面（バッファ）寸法へコピー**される。**640/480 は初期値**。"}
  - {target: 0xB06C5C, status: hypothesis, text: "- `0xB06C5C`/`0xB06C64` も静的初期値 640/480 を持つが、実行時は描画バッファ寸法。"}
  - {target: 004106C0, status: hypothesis, text: "FUN_004106C0 (per-frame): 0x41076E-0x410790"}
  - {target: 0x14, status: hypothesis, text: "fld [ebp+0x14] → [esp+0xc]   ; param_1[5] scale"}
  - {target: 0x14, status: hypothesis, text: "fld [ebp+0x14] → [esp+8]     ; param_1[5] scale"}
  - {target: 0x1c, status: hypothesis, text: "fld [ebp+0x1c] → [esp+4]     ; param_1[7] y offset"}
  - {target: 0x18, status: hypothesis, text: "fld [ebp+0x18] → [esp]       ; param_1[6] x offset"}
  - {target: 0x40FA20, status: hypothesis, text: "push param_1 ; call 0x40FA20(quad)"}
  - {target: 004105F0, status: hypothesis, text: "`FUN_004105F0`（背景モード＝`movie+0x20=2`）は **常に高さ基準**（`fVar3 = 実H`、`param_1[5]=実H/frame.H`、`param_1[7]=0`、`param_1[6]=(実W−frame.W*scale)*0.5`）＝**タイトル背景も高さ基準フィット（ピラーボックス）**。前景（`FUN_004104C0`）は `a6` で幅/高を選ぶ。"}
  - {target: 0040F760, status: hypothesis, text: "- **V-607-1【低】**: `FUN_0040F760` の vtable 実装（`*esi+0x170`/`+0x1ac`/`+0x164`/`+0x14c` の 4 連呼）の厳密な頂点計算（UV と頂点の対応）。本裁定は `FUN_0040FA20` の scale/offset 供給までで幾何は確定（タイル内部の頂点式は Ghidra の `unaff_*` のため逐語は未読）。"}
  - {target: 0xB350CC, status: hypothesis, text: "- **V-607-2【低】**: `0xB350CC`/`0xB350D0` が IME 等で変わる際の再フィット（`FUN_00497E70` 再入）のタイミング。"}
  - {target: 0x4104C0, status: hypothesis, text: "- 主要生バイト: `0x4104C0`（`fild [0xB06C4C]`/`[0xB06C50]`→`fdivp`→`fst [esi+0x14]`、offset 計算に `0xA2FAA0`=0.5）／`0x41052F`/`0x410566`/`0x4105A1`（scale/xoff/yoff の float 格納）／`0x4106C0`（quad への引数供給）／`0x40FA20`（タイル step）／`0x4105F0`（背景＝常に高さ基準）／`0x497C18`/`0x497EDF`（`0xB06C5C` 書込み）／`0x4983FA`（`0xB06C4C` 読取）。"}
  - {target: 0xA2FAA0, status: hypothesis, text: "- 定数実測: `0xA2FAA0`=0.5(f64)／`0xA2FC78`=4294967296.0f／`0xB06C4C`=640／`0xB06C50`=480（いずれも静的初期値）。"}
値表: claims.tsv#33945-33969, targets.tsv

# v607 — 依頼 A 裁定: 前景ムービーの fit basis の画面上の幾何（`FUN_004104C0` の a6 実効）＝**アスペクト保存フィット（基準軸ぴったり＋非基準軸は余り=黒帯／超過=クロップ）**

対象: `Oblivion.exe` v1.2.0416 (Steam, 7,898,624 B)。根拠は命令実読（probe **u20_1〜u20_6**・全 EXIT=0・冒頭 Test-Path）＋ `docs/Oblivion_decompiled.c`（`FUN_004104c0` @L9293 / `FUN_004105f0` @L9368 / `FUN_0040fa20` @L8834 / `FUN_00410810` @L9466 / `FUN_00410a70` @L9483 / `FUN_00410ba0` @L9560 / `FUN_00497e70`）。
先行: `tmp/re/v557_title_video_ruling.md` §2.7（a6=フィット基準）、`v560_u1_residuals_ruling.md`（⒜ a6 の意味）、`v596_u10_screen_virtual_resolution_ruling.md`（仮想解像度・直交投影）。
依頼書: `tmp/re/handoff_20261120_movie_fit_loading_slideshow_chargen_pages.md` 依頼 A（ai-todo #164）。
判定: `[確定(命令)]` / `[確定負]` / `[部分確定]`

---

## 1. 結論

| 問い | 判定 | 結果 |
|---|---|---|
| **A-1** `a6`=幅基準 640 のとき 1280×720 フレームは画面へどう写るか | **[確定(命令)]** | **アスペクト保存フィット。ストレッチでも無条件クロップでもない。** 幅基準（`a6≠0`）は **`scale = 実画面W / フレームW`** で**幅をぴったり実画面に合わせ**、高さ＝`フレームH × scale` を**中央揃え**する（y オフセット＝`(実画面H − フレームH×scale) × 0.5`）。高さが実画面に**満たなければ上下に黒帯（レターボックス）／超えれば上下が見切れる（クロップ）**。 |
| **A-2** 640/480 はスケール係数か描画先論理解像度か | **[確定(命令)]** | **どちらでもない。640/480 は `0xB06C4C`/`0xB06C50` の静的初期値**（`.data` 実測）で、**実行時は起動時に実画面（描画バッファ）寸法へ上書き**される（`FUN_00498340` L121945-121946: `0xB06C4C=0xB06C5C`／`0xB06C50=0xB06C64`、この 2 値は `FUN_00497E70` が描画バッファ `0xB350CC`/`0xB350D0` から設定）。したがって **`scale = 実画面の基準軸寸法 / フレームの基準軸寸法`**（幅基準＝実W/フレームW、高さ基準＝実H/フレームH）。640/480 は「16:9 ではない既定ウィンドウ（640×480）」の初期値にすぎない。 |
| **A-3** 実画面と 16:9 が一致（1280×720）のとき恒等か | **[確定(命令)]** | **恒等**（幅基準: scale=1・xoff=0・yoff=0／高さ基準: scale=1・yoff=0・xoff=0）。1280×720 画面で 1280×720 フレームなら両基準とも `scale=1`・オフセット 0 で全画面一致。 |
| 移植の現行（16:9 仮定クロップ）の正否 | **[確定負]（機構）** | port の `renderIntroMovieOverlay` の「16:9 を仮定して広い軸をクロップ」は**原版の機構ではない**。原版は**基準軸（a6 が選ぶ軸）をぴったり合わせ、非基準軸を中央揃え**する。**結果としての黒帯/見切れは従属的に決まる**（基準軸の選択が主）。 |

---

## 2. 根拠（命令逐語）[確定(命令)]

### 2.1 `FUN_004104C0` の fit 計算（`0x4104C0`・decompiled L9297-9364）

```
FUN_004104c0(this=movie, path, a3, a5, a6=fit)   // a6=='\0' → 高さ基準 / 非0 → 幅基準
  param_1[1] = renderer[+0x280]                  // 描画バッファ/レンダラ
  if (a6==0) { iVar2 = DAT_00b06c50(480→実H); ref = frame.H }   // ★ 高さ基準
  else       { iVar2 = DAT_00b06c4c(640→実W); ref = frame.W }   // ★ 幅基準
  fVar3 = (float)iVar2 / (float)ref              // ★ scale = 実基準軸 / フレーム基準軸
  param_1[5] = fVar3                             // scale（float 格納: 0x41052F fst [esi+0x14]）
  if (a6==0) param_1[6] = (実W - frame.W*scale) * 0.5   // x offset（中央揃え） 0x41053C-0x41055C
  else       param_1[6] = 0.0                            // 幅基準は x offset 0
  if (a6!=0) param_1[7] = 0.5 * (実H - frame.H*scale)   // y offset（中央揃え） 0x410571-0x41058D
  else       param_1[7] = 0.0                            // 高さ基準は y offset 0
  param_1[2] = FUN_0040fee0(...)                 // テクスチャ確保
```
- `_DAT_00a2faa0` = **`0.5`（f64, `0xA2FAA0` 実測 `000000000000e03f`）**＝オフセットの 1/2（中央揃え）の係数。
- `_DAT_00a2fc78` = `4294967296.0f`（`0xA2FC78`）＝int→float 変換補助（負値の 2^32 補正）。
- **基準軸はぴったり一致、非基準軸は `(実寸 − フレーム寸法×scale) × 0.5` のオフセットで中央揃え**。オフセットが**負なら非基準軸は見切れる（クロップ）**、**正なら黒帯**。

### 2.2 640/480 が実行時に実画面寸法へ更新される証跡 [確定(命令)]

```
static .data:  0xB06C4C=640 / 0xB06C50=480 / 0xB06C5C=640 / 0xB06C64=480   (probe u20_5)
0x497C18  mov [0xB06C5C], eax     ; FUN_00497E70 内（描画バッファ再生成）
0x497EDF  mov [0xB06C5C], eax     ; 同上
FUN_00497E70:  DAT_00b06c5c = DAT_00b350cc ;  DAT_00b06c64 = DAT_00b350d0   (decompiled)
FUN_00498340:  DAT_00b06c4c = DAT_00b06c5c ;  DAT_00b06c50 = DAT_00b06c64   (L121945-121946)
```
- `0xB350CC`/`0xB350D0` = **描画バッファの幅/高**（v600 で [確定(命令)]: `0x497E70` が設定元）。
- よって `0xB06C4C`/`0xB06C50` は**起動時に実画面（バッファ）寸法へコピー**される。**640/480 は初期値**。
- `0xB06C5C`/`0xB06C64` も静的初期値 640/480 を持つが、実行時は描画バッファ寸法。

### 2.3 描画側の写像（`FUN_004106C0` → `FUN_0040FA20` → `FUN_0040F760`）

```
FUN_004106C0 (per-frame): 0x41076E-0x410790
  fld [ebp+0x14] → [esp+0xc]   ; param_1[5] scale
  fld [ebp+0x14] → [esp+8]     ; param_1[5] scale
  fld [ebp+0x1c] → [esp+4]     ; param_1[7] y offset
  fld [ebp+0x18] → [esp]       ; param_1[6] x offset
  push param_1 ; call 0x40FA20(quad)
FUN_0040FA20 (quad, decompiled L8838): タイル分割し
  fVar4 = tileW * scale (x step) ; fVar5 = tileW * scale (y step)
  開始 x = x_offset、開始 y = y_offset から step ずつ進め
  FUN_0040F760(タイル) を vtable 経由で呼ぶ = 各タイルの頂点を scale 倍＋offset 加算で配置
```
→ **scale 倍してオフセットを加算するだけ**（アスペクト保存）。ストレッチ（軸別倍率）は無い。

### 2.4 背景モードの対比（`FUN_004105F0`・decompiled L9372-9412）

`FUN_004105F0`（背景モード＝`movie+0x20=2`）は **常に高さ基準**（`fVar3 = 実H`、`param_1[5]=実H/frame.H`、`param_1[7]=0`、`param_1[6]=(実W−frame.W*scale)*0.5`）＝**タイトル背景も高さ基準フィット（ピラーボックス）**。前景（`FUN_004104C0`）は `a6` で幅/高を選ぶ。

---

## 3. 移植への示唆（依頼 A）

1. **原版はクロップでもストレッチでもない**。**基準軸（`a6`）をぴったり実画面に合わせ、非基準軸を中央揃え**する。port の「16:9 仮定で広い軸をクロップ」は機構が異なる。
2. `OblivionIntro` は **`a6=1`＝幅基準**。実機 GL viewport 1920×1017（aspect 1.888）では、16:9 フレーム（例 1280×720）に対し `scale = 1920/1280 = 1.5`、フレーム高 `= 720×1.5 = 1080 > 1017` → **y offset = (1017−1080)/2 = −31.5 → 上下が各 31.5px 見切れる（クロップ）**。左右は offset 0（ぴったり）。
   - port の現行も結果的に上下クロップだが、**原版の根拠は「幅基準フィット→上下超過分がクロップ」**であり、「16:9 仮定」ではない。実画面が 4:3（例 1024×768）なら原版は `scale=1024/1280=0.8`、フレーム高 `=576 < 768` → **上下に各 96px の黒帯（レターボックス）**となり、クロップは起きない。**port の 16:9 仮定ロジックはこの 4:3 ケースで原版と食い違う**。
3. **`640`/`480` を実装定数にしないこと**。原版は**実画面寸法を基準**に使う（`640`/`480` は既定ウィンドウの初期値）。port は `viewport の実寸` を基準軸に使うのが正しい。
4. iv ロゴ（`a6=0`＝高さ基準）と背景モード（常に高さ基準）は **ピラーボックス**側。混同しないこと。

---

## 4. 残点

- **V-607-1【低】**: `FUN_0040F760` の vtable 実装（`*esi+0x170`/`+0x1ac`/`+0x164`/`+0x14c` の 4 連呼）の厳密な頂点計算（UV と頂点の対応）。本裁定は `FUN_0040FA20` の scale/offset 供給までで幾何は確定（タイル内部の頂点式は Ghidra の `unaff_*` のため逐語は未読）。
- **V-607-2【低】**: `0xB350CC`/`0xB350D0` が IME 等で変わる際の再フィット（`FUN_00497E70` 再入）のタイミング。

---

## 5. 検証

- probe: **u20_1〜u20_6（6本）全 EXIT=0**（冒頭 Test-Path 実施）。
- 主要生バイト: `0x4104C0`（`fild [0xB06C4C]`/`[0xB06C50]`→`fdivp`→`fst [esi+0x14]`、offset 計算に `0xA2FAA0`=0.5）／`0x41052F`/`0x410566`/`0x4105A1`（scale/xoff/yoff の float 格納）／`0x4106C0`（quad への引数供給）／`0x40FA20`（タイル step）／`0x4105F0`（背景＝常に高さ基準）／`0x497C18`/`0x497EDF`（`0xB06C5C` 書込み）／`0x4983FA`（`0xB06C4C` 読取）。
- 定数実測: `0xA2FAA0`=0.5(f64)／`0xA2FC78`=4294967296.0f／`0xB06C4C`=640／`0xB06C50`=480（いずれも静的初期値）。
- decompiled: `FUN_004104c0` @L9297／`FUN_004105f0` @L9372／`FUN_0040fa20` @L8838／`FUN_00410810` @L9468／`FUN_00410a70` @L9485／`FUN_00410ba0` @L9562／`FUN_00497e70`。
