# FACT レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(FACT) / 実 ESM（476 件、無圧縮）。

## 実測

```text
FACT count=476 (compressed 0)
  EDID 476, FULL 411, DATA 476 (全件 1B flags), CNAM 347 (4B float),
  RNAM 193 (4B s32), MNAM 177 (zstring 4..22B), FNAM 156 (4..22B),
  INAM 69 (36..80B zstring), XNAM 660 (全件 8B)
CNAM 値: 1.0×346, 1.5×1（欠落 129 件は xEdit 既定 1.0）
XNAM: target FormID u32 + modifier s32、全 660 件の target が FACT に存在、
      modifier 範囲 -200..100
代表 0x00080D18 SERooftopClubFaction:
  DATA=0x01, CNAM=1.0, ranks=[RNAM 0, MNAM "Fighter", FNAM "Fighter"],
  XNAM=[target 0x00080D18, modifier 15]
```

- **CNAM の誤り**: 現行は存在しない `CRIM` を探して int 読みしていた（常に 0）。
  正しくは `CNAM` 4B f32（crime gold multiplier）。
- **ランクの誤り**: 現行は `RNAM`（s32 rank#）を rank 名文字列として読み、次の `MNAM`
  （male zstring）の先頭 4B を rankData としていた。正しくは
  RNAM(rank#) + MNAM(male 名) + FNAM(female 名) + INAM(insignia パス) の組。
- **XNAM の誤り**: 現行は `size >= 12` を要求し、実体 8B を全て捨てていた
  （relations 常に空）。正しくは 8B = target FormID + modifier s32。
- DATA 1B flags は現行未読だったため `flags` に追加。

## 現行コードとの差分（修正した実バグ）

- `FactionData`: `flags` u8、`crimeGoldMultiplier` を float（既定 1.0）に修正。
- `FactionRank`: `rankNumber` s32 / `maleName` / `femaleName` / `insignia` に変更。
- `FactionRelation`: 8B（`factionFormID` + `modifier`）に修正、`groupFlags` 削除。
- `decodeFaction` を上記レイアウトで再実装。
- `faction_manager.cpp` の `getFactionRankName` を `maleName`（空なら `femaleName`）へ追従。

## 未実装・記録のみ

- ランクが RNAM のみの 13 件は名前空のまま（実データが空）。
- なし（その他は全サブレコードを読む）。

## テスト pin

- FACT count 476、XNAM 合計 660 / ranks 193 / insignia 69。
- 0x00080D18 の flags/CNAM/rank/XNAM、0x0008FAB6 の XNAM -100。
