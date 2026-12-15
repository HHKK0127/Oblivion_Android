# LVLI レコード差分（2026-12-16）

実測・修正は `LVLC.md`（LVL* 共通）に集約。LVLI count 1398、LVLO 16274（12B 16181 / 8B 93）、
LVLF 1376（22 件欠落）、DATA 1B unused 22 件。代表 0x00097607 は LVLF=0・7 entries・
level1→0x00097604。旧実装の LVLO formID@0 / LVLD>=2B 読みは LVLC.md の通り修正。
