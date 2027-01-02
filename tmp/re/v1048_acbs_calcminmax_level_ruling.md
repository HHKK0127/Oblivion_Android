id: v1048
title: v1048 — #284/T1 ACBS calcMin/calcMax と PC Level Offset のレベル解決規則（FUN_004677f0）
claim: NPC_/CREA 共通のレベル解決 FUN_004677f0 は ACBS flags bit7 (0x80) が立つときだけ Player vt+0x170 の +0x32 s16 を加算し、calcMin -> calcMax -> 下限1 の順に補正する。bit7=0 は raw level を無補正で返し、calcMin/calcMax の 0 は無制限。現行 resolveNpcLevel は level<0 ゲートで calcMin/calcMax 未適用、直接配置 2 箇所は playerLevel 既定 0。
status: confirmed
kind: 確定
targets: 0x4677f0, 0x52836d, 0x467807, 0x66c45e, 0x5e1fd0, 0x51c980, 0x5222d0
evidence: 確定(命令), 確定(データ), 確定(コード), 未確認
created: 2026-12-30
split: none
claims:
  - {target: 0x4677f0, status: confirmed, text: "FUN_004677f0 は TESActorBaseData のレベル解決関数。level=u16[+0xE] (ACBS+0xA)。flags[+4] bit7 (0x80, PC Level Offset) が 0 なら raw level を calcMin/calcMax/下限1 の補正なしで返す (0x467805 je 0x467872)。bit7=1 なら Player vt+0x170 の返り値 +0x32 s16 を 16bit 加算し、calcMin[+0x10]!=0 かつ (s16)level<(u16)calcMin なら calcMin を返し、次に calcMax[+0x12]!=0 かつ (u16)calcMax<(s16)level なら calcMax を返し、最後に (s16)level<1 なら 1 を返す。calcMin/calcMax の 0 は無効 (無制限)、min は max より優先。`[確定(命令)]`"}
  - {target: 0x52836d, status: confirmed, text: "NPC_ (FUN_00527e40 @0x52836d-0x528385) と CREA (FUN_0051dd00) はどちらも ACBS 16B を object+0x28 へ生コピーする。TESActorBaseData は object+0x24 にあり、+0x28=flags u32、+0x32=level s16、+0x34=calcMin u16、+0x36=calcMax u16。レベル解決は両レコード種とも FUN_004677f0 が共通に読む (+4/+0xE/+0x10/+0x12)。`[確定(命令)]`"}
  - {target: 0x467807, status: confirmed, text: "FUN_004677f0 の PC Level Offset 加算元は Player vt+0x170 (v448: [vt+0x170]=0x4D9B40 = mov eax,[ecx+0x1C]; ret) の返り値 +0x32 s16 (= +0x24 + 0xE, TESActorBaseData の level)。レベルアップ FUN_0066c3e0 は 0x66c45e-0x66c47b で FUN_005e02e0 (vt+0x170 経由の base 取得) の返り値 +0x24 を FUN_004677f0 で読んで +1 し FUN_00467270 で word[+0xE] へ書き戻す。`[確定(命令)]`"}
  - {target: 0x5e1fd0, status: confirmed, text: "Actor レベル取得は 0x5e1fd0 (vt+0x170 で base を取り +0x24 を FUN_004677f0 へ jmp)。CREA のレベル依存 stat virtual 群 (0x51c980 等) は ACBS flags bit7 を gate に FUN_004677f0 の結果を stat へ反映し、NPC 自動計算 FUN_005222d0 も先頭で FUN_004677f0 を呼ぶ。calcMin/calcMax はレベル取得の段階で既に適用される。`[確定(命令)]`"}
  - {target: 0x4677f0, status: confirmed, text: "現行 resolveNpcLevel (npc_manager.cpp:207-214) は level<0 のときだけ playerLevel を加算し (playerLevel==0 は 1 に clamp)、ACBS flags bit7 を見ず calcMin/calcMax を一切適用しない。直接配置 renderer.cpp:4885 (createTestScenario) と :8224 (ensureInteriorActorsPlaced) は createNPCFromESM に playerLevel を渡さず既定 0。calcMin/calcMax の本番 consumer は 0 件 (esm_reader とテスト pin のみ)。`[確定(コード)]`"}
値表: claims.tsv#5966-5970, targets.tsv

# v1048 — #284/T1 ACBS calcMin/calcMax と PC Level Offset のレベル解決規則

計測日: 2026-12-30。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
参照: `tmp/re/v447_av_level_ruling.md:14,64,83`、`tmp/re/v448_level_bonus_ruling.md:12,13,35`、`tmp/re/v075a_findings.md:35,145`、`tmp/re/v261_clas_service_flags.md:61`、`tmp/re/v924_npc_record_matrix.md:13,75,261,273-274`、`tmp/re/v933_crea_matrix.md:186,208`、`docs/Oblivion_decompiled.c:81346-81370`。詳細解析: `/tmp/opencode/analysis/284_t1_calcminmax.md`。

## 1. EXE 規則（FUN_004677f0 @0x4677f0..0x467879）

```text
u16 FUN_004677f0(TESActorBaseData* b):
  level = *(u16*)(b + 0xE)                    # ACBS level
  if ((*(u32*)(b + 4) >> 7 & 1) != 0) {       # ACBS flags bit7 (PC Level Offset)
      p = Player->vt[0x170]()                 # 0x4D9B40 = [Player+0x1C]
      if (p != 0 && p != -0x24)
          level = (u16)(level + *(s16*)(p + 0x32))  # add ax (16bit wrap)
      min = *(u16*)(b + 0x10)
      if (min != 0 && (s16)level < (int)(u32)min) return min
      max = *(u16*)(b + 0x12)
      if (max != 0 && (int)(u32)max < (s16)level) return max
      if ((s16)level < 1) level = 1
  }
  return level
```

| 条件 | 動作 |
|---|---|
| flags bit7 == 0 | raw level を返す。calcMin/calcMax/下限1 は一切見ない |
| flags bit7 == 1 | Player の s16 level を 16bit 加算 → calcMin → calcMax → 下限1 の順で判定 |
| calcMin != 0 && level < calcMin | calcMin を返す（calcMax より優先） |
| calcMax != 0 && level > calcMax | calcMax を返す |
| calcMin == 0 / calcMax == 0 | それぞれクランプ無し（0=無制限） |
| Player ポインタ 0 または -0x24 | 加算だけスキップし clamp 群はそのまま適用 |
| 計算タイミング | ゲッター呼び出しごとに都度計算（保存値ではない） |

## 2. 実データ代表例（既存 docs の引用、ESM 再走査なし）

- NPC `0x00096765`: ACBS flags `0x100098` (bit7=1) / level -5 / calcMin 3 / calcMax 0。P-5 を calcMin=3 で clamp（P<=8 で 3、P>8 で P-5）。
- CREA `0x00094C2B`: flags `0x2C8` (bit7=1) / level 0 / calcMin 21 / calcMax 0。現行 `resolveNpcLevel(0,P)` は `max(1,0)=1` を返し原版 `max(21,P)` と食い違う。
- CREA `0x0009661A`: flags `0x10248` (bit7=0) / level 2 / calcMin 1 / calcMax 0。bit7=0 なので raw 2（calcMin は不使用）。
- NPC `0x000C47EC`: flags `0x8002` (bit7=0) / level 40 / calcMin 1 / calcMax 0。bit7=0 なので raw 40。

## 3. 現行実装との差分（HEAD 465d9028）

- `npc_manager.cpp:207-214` の `resolveNpcLevel` は `level < 0` のみを PC 相対とし、`playerLevel == 0` で `max(1, level)`、ACBS flags bit7 を参照しない。calcMin/calcMax は本番 consumer 0 件。
- 直接配置 `renderer.cpp:4885` / `:8224` は `createNPCFromESM(baseFormID, pos)` の既定 `playerLevel=0` を使う。`npc_manager.cpp:532` の leveled-list 経路は `playerLevel` を渡すが `spawnFromLeveledList` の本番 caller は 0 件。
- 神話（訂正）: `TESActorBaseData` 先頭基準 +0xE は `NPC+0x28` の ACBS 生コピー基準では +0x32。

## 4. 未確認

- `FUN_004677f0` 以外の EXE 関数が ACBS calcMin/calcMax を直接読むかは網羅走査していない。
- `Player[+0x1C]` の setter / chargen 初期化（v448 残点）は未確定。
- 実データの bit7 × level 符号 × calcMin/Max 非 0 のクロス集計（NPC_/CREA）は未実施。
- `REFR XLCM` (levelModifier) と `FUN_004677f0` の相互作用、CREA stat scaling の倍率式は範囲外。
- 外部資料（UESP/CS Wiki 等）は websearch の参考情報で、canon は EXE 実命令と既存正典を根拠とする。
