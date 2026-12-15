# CELL レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(CELL) / UESP `Mod File Format/CELL` / 実 ESM（35494 件、無圧縮、read-only probe）。

## 実測

```text
CELL count=35494（無圧縮）
DATA 1B (35494): byte 値の bit0=1 が 1855 件（全て XCLC 無しの interior）。
                  XCLC を持つ 33560 件は全て bit0=0。
                  → xEdit の「bit0 = Is Interior Cell」が実データと一致。
                  （UESP の表は 0x01 = Can't travel from here としており食い違う）
XCLC 8B (33560): gridX i32, gridY i32
XCLL 36B (1770): Ambient/Directional/Fog colors 4B×3, FogNear/Far f32,
                 DirRotXY/Z s32, DirFade f32, FogClip f32
XCWT 4B (162), XCLW 4B (751), XCMT 1B (1871), XCCM 4B (55),
XOWN 4B (820), XGLB 4B (1), XRNK 4B (32),
XCLR 4B array (25685 レコード; 4..28B)
EDID 2965, FULL 1759
```

代表:
- interior 0x00010360 XPAichan01 "Aichan Prison":
  DATA=0x43 (bit0 interior, bit1 has water, bit6 hand changed)、XCLC 無し、
  XCMT=2、XCWT=0x0008F516、
  XCLL=`16171900 00000000 1d1b1600 00000000 00803b45 00000000 00000000 0000803f 00803b45`
  → ambient=0x00191716 directional=0 fog=0x00161b1d fogNear=0 fogFar=3000
    dirRot=0/0 dirFade=1 fogClip=3000。
- exterior 0x00005FC6: DATA=0x02 (has water)、XCLC=(1,7)、XCLR 5 件
  [0x0001C40D, 0x00094161, 0x0007B864, 0x001194AF, 0x0006EF2F]。

## 現行コードとの差分

- 既存の isExterior（GRUP の worldspaceFormID 由来）、XCLC、XCLW（負センチネル→NaN）、
  XCWT は実測と一致。
- DATA 1B はログの cross-check にしか使っていなかった → `flags` に保持。
- 未実装だった XCLL 36B、XCMT、XCCM、XOWN、XGLB、XRNK、XCLR を追加。

## 未実装・記録のみ

- XCLL の各色の並びは 4B 生値として保持（バイト順の正規化は未実施）。
- UESP の DATA フラグ表記との食い違い（bit0 の意味）は xEdit + 実測を正とした。

## テスト pin

- count 35494 / DATA bit0 interior 1855 / XCLL 1770 / XCLW 751。
- 0x00010360 の DATA/XCLL/XCMT/XCWT、0x00005FC6 の XCLC/XCLR。
