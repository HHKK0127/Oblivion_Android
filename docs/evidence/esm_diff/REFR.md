# REFR / ACHR / ACRE レコード実測（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRefRecordDef(REFR) / UESP `Mod File Format/REFR` / 実 ESM（読み取り専用 probe）。

## 実測

```text
REFR count=1,025,617 (compressed 0)
  NAME 1,025,617 (4B formid), DATA 1,025,617 (全件 24B: pos xyz + rot xyz f32)
  XSCL 651,575 (4B float), XSED 129,302 (1B 128,729 / 4B 573),
  XLOD 42,981 (12B), XESP 9,157 (8B), EDID 6,523, XTEL 4,397 (全件 28B),
  XLOC 2,866 (12B 2,841 / 16B 25), XOWN 2,635, FULL 530, XMRK 513 (0B),
  FNAM 513 (1B), TNAM 513 (2B), XLCM 240, XRTM 167, XRNK 111, XACT 107,
  ONAM 106, XTRG 90, XCNT 29, XPCI 17, XGLB 3
ACHR count=2,190 (compressed 0)
  NAME/DATA 100% (DATA 24B), EDID 1,480, XESP 358, XRGD 157, XMRC 101,
  XHRS 35, XSCL 8, XPCI 7, FULL 7, XLOD 1
ACRE count=1,473 (compressed 0)
  NAME/DATA 100% (DATA 24B), XRGD 618, EDID 285, XESP 146, XOWN 90, XSCL 36
```

- xEdit/UESP の REFR DATA は 24 B（X,Y,Z と rX,rY,rZ の 6 float）で、実 ESM 全
  1,025,617 件が 24 B。現行 `decodeReference` / `decodeActorReference` の
  NAME 4B・DATA 24B・XSCL 4B・XTEL 28B・cellFormID(parent) の読みは実測と一致。
- 代表: 0x00089611 REFR (NAME=0x00000004, XTEL target=0x000459CA, DATA z=928.0,
  rot=0)、0x0005E5AB REFR (XSCL≈7.11)、0x0006F38D ACHR (NAME=0x000651A7)、
  0x00070F51 ACRE (NAME=0x0001E798)。

## 45 分上限での切り分け（記録・未実装）

- 現行のコア（配置・向き・スケール・ドア XTEL・所属セル・種別）に型ずれは無い。
- 残り約 20 サブレコード（XLOC 施錠、XESP enable parent、XOWN/XRNK/XGLB 所有、
  XMRK/FNAM/TNAM マップマーカー、XLOD/XLCM/XRTM/XACT/XTRG/XCNT/XPCI/XSED、
  ONAM、FULL など）は 1M 件のメモリ増と時間のため今回は実装せず記録のみ。
  必要になった時点で個別チケット化する。
- ACHR/ACRE の XESP/XRGD/XMRC/XHRS 等も同様に記録のみ。
