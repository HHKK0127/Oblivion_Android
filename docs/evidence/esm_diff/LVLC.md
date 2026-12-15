# LVLC / LVL* レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(LVLC/LVLI/LVSP) / 実 ESM（LVLC 682 / LVLI 1398 / LVSP 306、無圧縮）。

## 実測

```text
LVLC 682: EDID 682, LVLD 682 (全件1B), LVLF 645 (1B; 37件欠落), LVLO 4118 (12B 4117 / 8B 1),
          SCRI 27, TNAM 176
LVLI 1398: EDID 1398, LVLD 1398 (1B), LVLF 1376 (1B; 22件欠落),
           LVLO 16274 (12B 16181 / 8B 93), DATA 22 (1B unused)
LVSP 306: EDID 306, LVLD 306 (1B), LVLF 306 (1B), LVLO 1313 (全件12B)
LVLO 12B: level u16@0, unused u16@2, formID u32@4, count u16@8, unused u16@10
LVLO 8B:  level u16@0, unused u16@2, formID u32@4 (count=1)
代表 0x0008FAB5 LVLC: LVLD=0, LVLF=3, LVLO(level=1, 0x0003407B, count=1), TNAM=0x0004682E
     0x00097607 LVLI: LVLF=0, 7 entries (level 1→0x00097604 など)
     0x0007FDC7 LVSP: LVLF=1, 4 entries (level 25→0x0007FDBE など)
```

- **LVLD/LVLF の誤り**: 現行は LVLD を >=2B（chanceNone@0 / flags@1）として読んでいたが
  実体は LVLD 1B (chance none) と LVLF 1B (flags) の別サブレコード。条件が成立せず
  chanceNone と flags が常に 0 だった（LVLC/LVLI の欠落レコードは flags=0 既定）。
- **LVLO の誤り**: 現行は formID@0 / level@4 / count@8 と読んでいたが、正しくは
  level@0 / unused@2 / formID@4 / count@8。参照 FormID がゴミになり、
  レベルドリストのアイテム・敵・呪文解決が壊れていた（resolveLeveledList / NPC spawn / loot が消費）。
- TNAM（LVLC template FormID）と SCRI は未読だった → 保持追加。

## 現行コードとの差分（修正した実バグ）

- `decodeLeveledList`: LVLD 1B / LVLF 1B / LVLO 12B・8B レイアウトに修正。
  `templateFormID`(TNAM) / `scriptFormID`(SCRI) を追加。

## 未実装・記録のみ

- LVLI の DATA 1B は未使用（xEdit `wbUnused`）。
- 欠落 LVLF 37+22 件は flags=0 既定のまま。

## テスト pin

- LVL* 合計 2386、LVLO 合計 21705。
- 0x0008FAB5 / 0x00097607 / 0x0007FDC7 の LVLD/LVLF/LVLO/TNAM 値。
