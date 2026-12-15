# REGN レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(REGN) / UESP `Mod File Format/REGN` /
実 ESM（211 件、無圧縮、`probe_wrld_regn_land.py`）。

## 実測

```text
REGN count=211 (compressed 0)
  EDID 211, ICON 1 (zstring 23B), RCLR 211 (全件 4B = map color),
  WNAM 210 (4B WRLD FormID), RPLI 379 (4B) + RPLD 379 (可変 24..3272B),
  RDAT 372 (全件 8B: type u32@0, override u8@4, priority u8@5, unused 2B),
  RDWT 57 サブレコード (8B×(1..6) の配列 → 合計 262 entries),
  RDOT 71 (52B 配列 → 合計 3506 entries),
  RDGS 1 (32B = 8B×4 = 4 entries),
  RDMD 127 (4B u32), RDMP 113 (zstring), RDSD 127
RDAT type 内訳: 2 Objects 71 / 3 Weather 59 / 4 Map 113 / 5 Land 1 / 6 Grass 1 / 7 Sound 127
override: 0=252, 1=120 ; priority: 50=285, 70=5, 60=3, 45=1, 100=27, ...
```

- `RCLR` は全 211 件が 4 バイトのスカラー（map color 0xRRGGBB 相当）で、
  `XCLR`（CELL の複数 FormID 配列）と同じ罠は **REGN には無い**。
  現行の `memcpy(&mapColor, 4B)` は正しい。
- 配列の罠は `RDWT` / `RDOT` / `RDGS` にあった: 1 サブレコード内に複数要素が
  詰まっている。現行 `decodeRegion` は `RDWT` の先頭 8 バイトだけを 1 件の
  weather として読み、57 件しか取れていなかった（実体 262 件）。
- `RDWT` 8B×N = {weatherFormID u32, chance u32}。
  `RDOT` 52B×N = オブジェクト配置構造（先頭 u32 が FLOR/LTEX/STAT/TREE の FormID）。
  `RDGS` 8B×N = {grass FormID u32, unused u32}。
- `RDAT` は後続サブレコードを束ねるヘッダ（次の RDAT まで）。
- 代表 0x00078FD6: RCLR=0x00008000、WNAM=0x00009F18、
  RDAT type=3 override=1 priority=70、RDWT 4 件
  [0x00044F5A 40, 0x00077B28 20, 0x00044F5C 10, 0x00044F5D 10]。

## 現行コードとの差分（実装）

- `RegionData` に `iconPath`、`RegionDataEntry` 配列（type/override/priority、
  musicType/RDMD、mapName/RDMP、objectFormIDs/RDOT、weathers/RDWT、grassFormIDs/RDGS）を追加。
- `RDWT`/`RDOT`/`RDGS` を要素ストライドで全件展開。既存の `weathers` は
  type-3 の全 weather をフラットに保持（57→262 件）。

## 未実装・記録のみ

- `RPLI`/`RPLD`（リージョン点列; 379×2 サブレコード、RPLD は可変長）は保持しない。
- `RDSD`（サウンドデータ、127 件、可変長 23..384B）は保持しない。
- `RDOT` は先頭 FormID のみ保持（Parent Index/Density/Sink 等の残り 48 B は未保持）。

## テスト pin

- REGN count 211、RDAT 372 / RDWT 262 / RDOT 3506 / RDGS 4。
- 0x00078FD6: mapColor=0x00008000、worldSpaceFormID=0x00009F18、type=3、
  override=1、priority=70、weathers 4 件の値。
