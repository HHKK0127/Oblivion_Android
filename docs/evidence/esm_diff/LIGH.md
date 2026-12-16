# LIGH レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(LIGH) / UESP `Mod File Format/LIGH` / 実 ESM（`probe_8records.py`、読み取り専用）。

## 資料の突き合わせ（先に実施）

xEdit DATA:
```text
Time s32(-1), Radius u32(16), Color 4B, Flags u32,
Falloff f32(0.001), FOV f32(90), Value u32, Weight f32
SetOptionalFrom(6)  → 24 B は index 0..5（Time..FOV）、Value/Weight が省略
```
UESP DATA:
```text
Time 4, Radius 4, Color 4, Flags 4, Falloff 4, FOV 4, Value 4, Weight 4（32 B）
24 B は「Falloff Exponent と FOV をスキップしデフォルト 1 / 90」
  → 24 B の @16/@20 は Value/Weight で、Falloff/FOV は省略、という解釈
```
→ 32 B は両資料一致。24 B の末尾 8 バイトの解釈が食い違う（xEdit: Falloff/FOV、
UESP: Value/Weight）。

## 実測

```text
LIGH records=1625
DATA {32: 1064, 24: 561}
FNAM {4: 1559}（float: 1.0(1090), 0.75(95), 0.7(77), 0.5(71), ...）、欠落 66
SNAM 75 (4B FormID), SCRI 42 (4B), ICON 2, FULL 3
MODL 297 / MODB 297 / MODT 288
```

- 32 B 代表 0x000948E5 RootGreenBright0650:
  `ffffffff 8a020000 36746600 00040000 9a99193f 0000c842 00000000 00000000`
  → time=-1, radius=650, color=0x00667436, flags=0x400, falloff=0.6, fov=100,
  value=0, weight=0。
- 24 B は全 561 件で @16..@23 が 0（value=0/weight=0 とも falloff=0/fov=0 とも読める）。
  加えて全 LIGH で value/weight は 0。**24 B 末尾のレイアウトは実データでも判別不能**（2026-12-15 時点）。
- FNAM の値は 1.0 / 0.75 / 0.7 / 0.5 等の float。66 件は FNAM 欠落（xEdit 既定 1.0）。

## 現行コードとの差（型ずれ）

- 現行は Time を float、Radius を float として読んでいた（実体は s32 / u32。値が壊れる）。
- 現行は Value/Weight を +24/+28 で逆に読んでいた（正しくは Value@24, Weight@28）。
- 現行は DATA>=32 のみ読み、24 B の共通ヘッダ（Time/Radius/Color/Flags）が 0 になっていた。
- FNAM / SNAM / SCRI が未読だった。

## 判定（実装）

- 共通 16 B ヘッダ: Time s32@0 / Radius u32@4 / Color u32@8 / Flags u32@12 を実装。
- 32 B のみ Falloff@16 / FOV@20 / Value@24 / Weight@28 を実装。
- 24 B は末尾 8 B が実データで判別不能（xEdit/UESP 食い違い）なので読まない（記録）。
- 2026-12-16 #279 再確認 [推測]: 別切り口で UESP 解釈を採用した（確定ではなく相関からの推定）。
  UESP と xEdit が 24 B の末尾 8 B で食い違うなか、実測相関を根拠に UESP を採る。
  - UESP ページ（2026-12-16 取得）: 24 B は「Falloff Exponent と FOV をスキップ
    （既定 1 / 90）」で、@16/@20 は Value/Weight。
  - 相関: 32 B 1064 件は Value/Weight が全件 0、Falloff は全件非 0（1.4e-45..4.0）、
    FOV も全件非 0（1.0..100.0、90 が 1015 件）。24 B 561 件の末尾 8 B は全件 0 で、
    Value/Weight=0 の分布と一致し、Falloff/FOV=0 は 32 B に 1 件も無い。
  - 24 B に Spot Light/Spot Shadow フラグ（0x200/0x400）は 0 件。
  - xEdit の `wbStruct(..., cpNormal, True, nil, 6)`（`tmp/wbDefinitionsTES4.pas:3778`）は
    24 B で Value/Weight を省略する読みだが、上記分布と矛盾するため採用しない。
  - 実装 [推測]: 24 B の @16 を value u32、@20 を weight f32 として読み、
    Falloff=1.0f / FOV=90.0f を既定値にした（この 1.0 / 90.0 は UESP 既定値の
    採用であり、実データで直接観測した値ではない）。pin: 0x000CA213 は
    value=0 / weight=0 / falloff=1.0 / fov=90.0（テスト追加）。
- FNAM fade（欠落時は xEdit 既定 1.0）・SNAM・SCRI を追加。
- LightData の duration を int32_t、radius を uint32_t、value を uint32_t に修正。

## テスト pin

- 0x000948E5: time=-1 radius=650 color=0x00667436 flags=0x400 falloff=0.6 fov=100
  value=0 weight=0 fade=1.0。
- 0x000CA213（24 B）: time=-1 radius=420 color=0x00C1BB9B flags=0。
  value=0 / weight=0 / falloff=1.0 / fov=90.0 のうち falloff/fov は [推測]（UESP 既定）。
- 0x0007FF56 SE06FlameOfAgnonDEM: SNAM=0x00097CD8 SCRI=0x00013206 fade=1.0 radius=384 flags=0x19 fov=90。
- SNAM 75 / SCRI 42 件。
