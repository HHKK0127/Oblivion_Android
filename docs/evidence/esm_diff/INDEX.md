# ESM レコード差分 棚卸し INDEX（2026-12-16 作成）

各 `<TAG>.md` の「実装済み / 未実装 / 判別不能 / 実機未確認」を 1 行に集約する。
新しいレコードを掃討したら、同じ表の末尾へ追記する。
未実装の一覧と優先度は tsumugi **#284**（ESM バックログ）を参照。

消費棚卸し: `CONSUMERS.md`（2026-12-16 Phase 2、959 フィールドの読み手一覧と #284 候補）。

判定語彙:
- 実装済み: 実 ESM + xEdit/UESP で型・オフセットを確認し、`esm_reader` に反映済み。
- 未実装: フィールド自体を読んでいない（または struct に持っていない）。
- 判別不能: xEdit と UESP が食い違い、実 ESM でも決め手が無い（原則 `#279` に記録）。
- 実機未確認: 実装したが実機で挙動を確認していない（device queue 待ち）。

```text
TAG     | 実装済み (主要)                                  | 未実装 (残)                                              | 判別不能                         | 実機未確認 | 証拠
--------+--------------------------------------------------+----------------------------------------------------------+----------------------------------+------------+------------------
WEAP    | DATA 30B (type/speed/reach/ignores/value/health/ | SCRI/ENAM/ANAM/ICON/MODT (未接続)、speed/reach/ignores を  | -                                | -          | WEAP.md
        | weight/damage)                                   | struct に保持しない (#236/#245 側)                       |                                  |            |
CONT    | DATA/CNTO/FULL/EDID/MODL/MODB/MODT               | -                                                        | -                                | -          | CONT.md
CLAS    | attrs/skills/flags/services/teaches/max, DATA48/52| -                                                        | flags u8 vs u32 (全0パディング)   | -          | CLAS.md / 02_probe_verdicts.md
SPEL    | SPIT type/cost/level/flags, EFIT 24B, SCIT 4/12/16| -                                                        | SPIT cost 高バイト異常 2 件       | -          | SPEL.md / 02_probe_verdicts.md
BOOK    | DATA 10B, ICON/SCRI/ENAM/ANAM                    | MODT (消費側未接続)                                       | -                                | -          | BOOK.md
ACTI    | EDID/FULL/MODL/SCRI/SNAM (50/1252)               | MODB/MODT (記録のみ)                                     | -                                | -          | ACTI.md
INGR    | DATA 4B weight, EFIT (actorValue@20), ICON/SCRI/SCIT | EFIT type@16                                            | ENIT Value 符号 (0..300, 全非負)  | -          | INGR.md
ALCH    | DATA 4B weight, ENIT flags u8/Value, EFIT (actorValue), ICON/SCRI/SCIT | EFIT type@16                                            | ENIT Value 符号 (0..1055, 全非負) | -          | ALCH.md
MISC    | DATA 8B (value s32/weight f32; decider flags 0xC0 は vanilla 0 件で確定), ICON/SCRI | -                                      | -                                | -          | MISC.md / 02_probe_verdicts.md
CLOT    | DATA 8B, BMDT 3B, ENAM/ANAM/SCRI                 | MODL/MODB/MODT/ICON (既存未接続)                         | -                                | -          | CLOT.md
APPA    | DATA 13B (type/value/weight/quality), ICON/SCRI  | -                                                        | -                                | -          | APPA.md
LIGH    | DATA 共通16B + 32B (falloff/fov/value/weight), 24B (@16 value/@20 weight, falloff/fov 既定1/90 [推測]), FNAM/SNAM/SCRI | - | - | - | LIGH.md
DOOR    | DATA/NAME/MODL/FULL/BNAM/TNAM/SCRI/SNAM/ANAM/FNAM| MODB/MODT                                                | -                                | -          | DOOR.md
FLOR    | EDID/FULL/MODL/PFIG/PFPC/INGR/CNTO               | -                                                        | -                                | -          | FLOR.md
AMMO    | DATA 18B (speed/flags u8/value/weight/damage), ENAM/ANAM/ICON | SCRI (実コーパス 0 件)                                  | -                                | -          | AMMO.md
KEYM    | DATA 8B, SCRI                                    | -                                                        | Value 符号 (全件 0)               | -          | KEYM.md
SLGM    | DATA 8B, SOUL, SLCP, SCRI, ICON                  | -                                                        | -                                | -          | SLGM.md
SGST    | DATA 9B (uses/value/weight), EFID/EFIT, ICON     | SCIT/SCRI (実コーパス 0 件)                              | -                                | -          | SGST.md
ENCH    | ENIT flags u8/type/value, SCIT 40 件             | -                                                        | -                                | -          | ENCH.md
MGEF    | DATA 36B/64B (flags@0 修正), ESCE, 任意 7 フィールド | -                                                        | assoc@8 の av<=200 境界 (RE #282) | -          | MGEF.md
RACE    | DATA boosts/flags/体格4floats(2026-12-20 消費接続), ATTR, SPLO/HNAM/ENAM, VNAM/DNAM/CNAM/PNAM/UNAM, INDX+MODL+MODB+ICON 19部品, XNAM 34件, SNAM 2B, FaceGen FGGS/FGGA/FGTS (hash+prefix), startingHealth caller (2×Endurance) | MNAM/FNAM fallback 保留 | PNAM/UNAM required 欠落 8件 | MNAM/FNAM (#003) | RACE.md
NPC_    | ACBS (level s16@10含む), AIDT, DATA 33B, CNAM/RNAM/SNAM全4594件配列, INAM/SCRI/SPLO/HNAM/LNAM/ENAM/HCLR/ZNAM/FNAM, MODL/KFFZ, FaceGen FGGS/FGGA/FGTS (hash+prefix) | 直接配置の offset 解決, Calc Min/Max | - | 体力/level clamp/商人 gold (§6) | NPC_.md / NPC_class.md
CREA    | ACBS, AIDT, DATA 20B, RNAM/Attack reach, ZNAM/TNAM/BNAM/WNAM/CSCR/SCRI/INAM/SPLO, NIFZ/NIFT/KFFZ, CSDT/CSDC/CSDI sound types, SNAM全1360件配列, NAM0/NAM1 | MODB/MODT 型付き保持, 直接配置の offset 解決, Calc Min/Max | - | 体力/level clamp/商人 gold (§6) | CREA.md
PACK    | PKDT 8B/4B, PLDT/PTDT 12B, PSDT (month/dayOfWeek/date/time/duration), CTDA 6172 + CTDT 18 (conditions 6190) | -                              | -                                | AI 移動 (§7) | PACK.md
CELL    | DATA flags 1B (bit0 interior), XCLC, XCLL 36B, XCLW/XCWT, XCMT/XCCM/XOWN/XGLB/XRNK/XCLR | - (色のバイト順正規化は未実施)                          | DATA bit0 は xEdit 採用 (UESP食い違い記録) | 屋外セル配置 (§7) | CELL.md
GLOB    | EDID, FNAM type u8, FLTV f32 (94件, 一致)       | -                                                        | -                                | -          | GLOB.md
GMST    | EDID, DATA (EDID 先頭 s/f/i で型分け, 382件)     | -                                                        | -                                | -          | GMST.md
SKIL    | INDX + DATA 20B (action/attr/spec/use2) に修正, DESC/ICON/ランクテキスト | -                                | -                                | -          | SKIL.md
BSGN    | EDID/FULL/ICON/DESC, SPLO 配列 (16件)            | -                                                        | -                                | -          | BSGN.md
FACT    | DATA flags, CNAM f32, RNAM rank#+MNAM/FNAM/INAM, XNAM 8B (660) に修正 | -                         | -                                | -          | FACT.md
SCPT    | EDID, SCHR 20B, SCDA 非圧縮, SCTX, SLSD/SCVR/SCRV/SCRO (2393件) | SCDA zlib 圧縮は実コーパス0件 (将来未対応) | -                                | -          | SCPT.md
EFSH    | EDID, ICON/ICO2, DATA 224B/96B raw, flags u8 | DATA のシェーダー各フィールド（raw保持のみ）              | -                                | -          | EFSH.md
EYES    | EDID/FULL/ICON, DATA u8 playable (13件, RACE ENAM 30解決) | -                                                 | -                                | -          | EYES.md
HAIR    | EDID/FULL/MODL/ICON, DATA u8 flags (57件, RACE HNAM 197解決) | MODB (未使用)                                    | -                                | -          | HAIR.md
IDLE    | EDID/MODL, ANAM, DATA Parent@0/Previous@4修正, CTDA 1627 | CTDT 3件 (旧条件形式)                              | -                                | -          | IDLE.md
ANIO    | EDID/MODL, DATA IDLE FormID (34件, 全解决)       | -                                                        | -                                | -          | ANIO.md
LSCR    | EDID/ICON/DESC, LNAM 12B 配列 457件 (cell/world+grid) | -                                                   | -                                | -          | LSCR.md
LVLC    | LVLD 1B chance, LVLF 1B flags, LVLO 12B/8B (level@0 formID@4 count@8), TNAM/SCRI に修正 (682) | - | - | - | LVLC.md
LVLI    | 同上 LVLO (1398, 16181×12B+93×8B)             | DATA 1B unused (22件)                                     | -                                | -          | LVLI.md
LVSP    | 同上 LVLO (306, 全件12B)                          | -                                                        | -                                | -          | LVSP.md
SOUN    | SNDX 12B/SNDD 8B (atten/freq s8/flags u16/static/time) に修正 (1140) | SNDD 2件は8Bのみ (後半0)         | -                                | -          | SOUN.md
STAT    | EDID/MODL (6014件, 一致)                          | MODB/MODT 未保持                                          | -                                | -          | STAT.md
TREE    | SNAM seeds/ CNAM 32B/ BNAM 8B に修正 (142件, seeds 369; 旧INGR/CNTOは存在せず) | MODB/MODT 未保持     | -                                | -          | TREE.md
GRAS    | DATA 32B: flags u8@28修正, waterAmount/Type追加 (108件) | -                                                    | -                                | -          | GRAS.md
LTEX    | materialType=HNAM[0], friction/restitution/specular/GNAM GRAS 追加 (229件) | -                            | -                                | -          | LTEX.md
WATR    | GNAM 3 FormID (関連水面), MNAM materialID 文字列, DATA damage u16 に修正 (23件) | DATA シェーダー各値は raw のみ             | -                                | -          | WATR.md
WTHR    | DATA 15B の全フィールド/flags/lightningColor に修正 (37件) | MODL/MODB 未保持                                  | -                                | -          | WTHR.md
ROAD    | PGRP 16B/点, PGRR 12B vec3 接続点に修正 (2件)     | PGRP connection バイト未保持                              | -                                | -          | ROAD.md
SBSP    | DNAM 12B (x,y,z) (33件, 一致)                     | -                                                        | -                                | -          | SBSP.md
CSTY    | CSTD dodge/lr/flags/doNotAcquire + CSAD raw に修正 (126件) | CSTD/CSAD 残りは raw のみ                        | -                                | -          | CSTY.md
QUST    | DATA flags/prio, INDX s16, QSDT/SCHR/SCDA/SCTX/SCRO/CNAM, 直下CTDA 719, QSTA targets 1154+CTDA 2115, SCRI/ICON に修正 (390) | CTDT 0件 | - | - | QUST.md
DIAL    | EDID/FULL/DATA type, QSTI 4372 FormID 配列 (3817)      | flags は xEdit に無し(常に0)                             | -                                | -          | DIAL.md
INFO    | DATA Type/NextSpeaker/Flags に修正, TRDT u32/s32, QSTI/NAM1/NAM2, NAME/TCLT/TCLF 配列, SCHD 47件, scripts (19278) | CTDT 72件 (旧条件) | - | - | INFO.md
CLMT    | EDID, WLST 8B 配列 (weatherFormID+chance, 32件), TNAM 6B | FNAM/GNAM sun path, MODL/MODB model (未接続)          | -                                | -          | CLMT.md
REFR    | NAME 4B, DATA 24B, XSCL, XTEL 28B, cell/refType, Extra (XESP/XLOC/XOWN/XRNK/XGLB/XMRK/FNAM/TNAM/FULL/XTRG/XRTM/XLCM/XCNT/ONAM/XSED/XRGD/XLOD/XACT/XPCI/XMRC/XHRS) | XCHG/XHLT/XSOL (実コーパス0件), XLOC 16B variant 先頭9Bのみ | - | DATA 座標照合 (§7) | REFR.md
ACHR    | NAME/DATA 24B/cell/refType + Extra (REFR 共通 + XLOD/XPCI/XMRC/XHRS) | その他 rare フィールド | - | (REFR と同様) | REFR.md
ACRE    | NAME/DATA 24B/cell/refType + Extra (XESP/XRGD/XOWN/XRNK/XGLB/XTRG 等 REFR 共通) | XMRC/XHRS は実コーパス0件 | - | (REFR と同様) | REFR.md
WRLD    | DATA flags 1B, NAM0/NAM9 bounds f32, WNAM/CNAM/NAM2/SNAM, ICON map path, MNAM 16B | OFST (可変長オフセット表; 保持しない)                     | -                                | -          | WRLD.md
REGN    | RCLR mapColor, WNAM, ICON, RDAT entries, RDWT/RDOT/RDGS 配列展開 | RPLI/RPLD 点列, RDSD サウンド, RDOT 残り48B              | -                                | -          | REGN.md
LAND    | DATA flags 4B, VHGT (offset+1089 deltas), BTXT/ATXT/VTXT/VTEX | VNML/VCLR は保持しない(既存方針)                        | -                                | -          | LAND.md
```

## 未実装バックログ（tsumugi #284）

2026-12-29 再棚卸し: `BACKLOG_INVENTORY.md`（HEAD `465d9028` 時点の 20 件短リストと個別チケット案 T1〜T8。`CONSUMERS.md` の 2026-12-16 以降の接続済み差分を反映）。

高優先（挙動に効く / 消費側が近い）:
1. RACE の MNAM/FNAM fallback 見直し（`npc_manager.cpp` のメッシュ解決、`#003` 実機確認と同時）と `startingHealth` caller（`#016` 段 2）。
2. Calc Min/Max と直接配置の PC level offset 解決（NPC_/CREA）。
3. 消費側の接続（`CONSUMERS.md` 参照）。
（複数 SNAM・FaceGen/KFFZ・モデル/サウンド列挙・REFR Extra・PACK CTDT・WEAP 保持は 2026-12-16 に実装済み）

低優先・記録のみ:
- ALCH/INGR EFIT type@16、SGST SCIT/SCRI（0 件）、BOOK/DOOR/WEAP の MODT・DOOR MODB（消費側未接続）。

## 判別不能（#279）

- CLAS flags u8 vs u32（`+1..+3` 全 0）、
  INGR/ALCH/KEYM Value 符号（全非負 / 0; 2026-12-16 再確認でデータ差なし）。
- 2026-12-16 #279 再確認: MISC DATA union 分岐は xEdit decider (record flags 0xC0) が
  vanilla 407 件で 0 件のため通常経路に確定。LIGH 24B 末尾 8B は UESP + 分布相関を根拠に
  Value/Weight を採用し [推測]（Falloff/FOV 既定 1/90 も UESP 既定の [推測]）。
- MGEF assoc@8 の `av <= 200` 境界は `#282`（lane:re）で RE 依頼中。

## 実機未確認（device queue `2026-12-13_plan.md`）

- §6: NPC_/CREA の体力（DATA health）、ACBS level の clamp、商人 gold。
- §7: 屋外セル配置（原点固まり・地面埋没）、REFR `DATA` x/y/z とゲーム内位置の照合、PACK AI 移動。
- 既存: `#003`（RACE MNAM/FNAM 変更とまとめる）、`#266`、`#264`、`#261.2.7`、`#259`、`#249`、`#269`、`#029`。

## 未着手レコード

- なし（`QUST` / `DIAL` / `INFO` は実装済み: `esm_reader.cpp` の `decodeQuest` /
  `decodeDialog` / `decodeInfo`、Lane N v923 指摘。旧「後半: QUST/DIAL/INFO」は削除）。
