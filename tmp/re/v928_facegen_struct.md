id: v928
title: v928 — FaceGen 構造（NPC_ FGGS/FGGA/FGTS/FNAM・EGM/EGT/TRI・EXE 消費経路）（Lane R）
claim: 停止条件: BSA に EGM/EGT/TRI のいずれかが無い場合。**3 形式とも BSA に存在したため停止条件は非該当**（§判定）。
status: confirmed
kind: hub
targets: 0x108, 0x168, 0x5c93f0, 0x1e0, 0x358E, 0x52829c, 0x5283e1, 0x5B54, 0x5C6390, 0x5C9AB0, 0x5c9ba0, 0x2fc
evidence: 確定(命令), 部分確定
split: done
children: [v980, v981, v982, v983]
claims: []
created: 2026-12-16

本ファイルは分割済みの索引。内容は子にある。

## children

- `v980` — 質問 / 事実（84 主張 / 288 行）
- `v981` — 陰性対照（10 主張 / 51 行）
- `v982` — 判定 / 未確認（8 主張 / 43 行）
- `v983` — 次（11 主張 / 35 行）

## refuted 索引

| target | 子 id | 反証理由 |
|---|---|---|
| 0x108 | v980 | 0x5283f7 の実命令は 89 45 e0 (mov [ebp-0x20],eax)。shr eax,2 は 0x5283fa (c1 e8 02)。差分: 0x5283f7→0x5283fa (+3 B)。同行の 0x5282dc / 0x52838a / 0x5283da / 0x52843d..47d は一致。 / objdump 0x5283f7: 89 45 e0; 0x5283fa: c1 e8 02 |
