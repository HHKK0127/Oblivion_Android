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
- 2026-12-16 #284: `ReferenceData::Extra`（unique_ptr、希少サブレコードがある参照のみ
  ~15k 件が確保）に以下を実装:
  - `XESP`（8B: enable parent FormID u32@0 / flags u8@4）
  - `XLOC`（12B: lockLevel u8@0 / lockKey FormID u32@4 / lockFlags u8@8 bit2=Leveled Lock;
    UESP の bytes5-8 記述は xEdit と 1 バイトずれており xEdit を採用）
  - `XOWN`/`XRNK`/`XGLB`（所有）、`XMRK`/`FNAM`/`TNAM`/`FULL`（マップマーカー）
  - `XTRG`/`XRTM`/`XLCM`/`XCNT`/`ONAM`/`XSED`
  - `XRGD`（ACHR/ACRE、可変長を raw 保持）
  代表 pin: 0x5E496 XESP=0x5E49C、0x87FA6 XLOC(7,0,0x04)、0x18D896 XMRK FNAM=3/TNAM=3、
  0x65420 XOWN=0x1CF76 + XLOC(30,0,0x04)、0x91D67 XTRG=0x8E21A、
  0x6F38D ACHR XRGD 504B、0x70F51 ACRE XRGD 476B。
- 2026-12-16 #284 phase 1: `Extra` に追加:
  - `XLOD` 12B = 3 floats（REFR 42,981 / ACHR 1。例 0xE03B6 (-0.1183,-0.3597,0.9257)）。
  - `XACT` 4B u32（107 件、値は 13 が 106・5 が 1）。
  - `XPCI` 4B FormID（24 件 = REFR 17 + ACHR 7、全件 CELL レコードを指す。例 0x281B4=0x894）。
  - `XMRC` 4B u32（ACHR 101 件、例 0x2C8D9=0x37C30）と `XHRS` 4B u32
    （ACHR 35 件、例 0xA12C=0x3291A）。値は Oblivion.esm のどのレコード FormID にも
    解決しないため raw 保持。
  - XLOC は 12B 2841 件 + 16B 25 件（現行は先頭 9B の同一レイアウトのみ読む）。
  - XCHG/XHLT/XSOL は REFR/ACHR/ACRE の実コーパスで 0 件のため未実装・記録のみ。
  - ACRE の XMRC/XHRS も 0 件。
- 未実装・記録のみ: ACHR/ACRE のその他 rare フィールド。
