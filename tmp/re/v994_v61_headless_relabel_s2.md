id: v994
title: 項目3: gap 362 件 vs 357 件の内訳差 → **[確定] 差5 = 同一実装を共有するエイリアス opcode が2 opid 登録** / 項目4: `isExecute` フラグの用途 → **[確定] 「コードブロックだが seed 不在」か「data 誤分割」かの切り分け軸。実測は362/362 が実行可能ブロック** / 項目5: cc2〜cc3 の 59 件の最終分類 → **[確定] V5「欠落」が正（完全独立関数 51 / 薄片 5 / ガベージ 1）**
claim: 項目3: gap 362 件 vs 357 件の内訳差 → **[確定] 差5 = 同一実装を共有するエイリアス opcode が2 opid 登録** / 項目4: `isExecute` フラグの用途 → **[確定] 「コードブロックだが seed 不在」か「data 誤分割」かの切り分け軸。実測は362/362 が実行可能ブロック** / 項目5: cc2〜cc3 の 59 件の最終分類 → **[確定] V5「欠落」が正（完全独立関数 51 / 薄片 5 / ガベージ 1）**
status: hypothesis
kind: 裁定
targets: 0x00503E10, 0x00503E90, 0x0050D020, 0x005007D0, 0x00500890, 0x500450, 0x50, 0x00500E40
evidence: 確定, v954_claim_audit.tsv
parent: v284
split: none
created: 2026-12-18
claims:
  - {target: 0x00503E10, status: hypothesis, text: "| `0x00503E10` | `0x0004` **OnEquip** / `0x001C` **OnActorEquip** | ghidra_missing |"}
  - {target: 0x00503E90, status: hypothesis, text: "| `0x00503E90` | `0x0005` **OnUnequip** / `0x001D` **OnActorUnequip** | ghidra_missing |"}
  - {target: 0x0050D020, status: hypothesis, text: "| `0x0050D020` | `0x10D4` **AdvancePCSkill** / `0x110F` **ModPCSkill** | ghidra_missing |"}
  - {target: 0x005007D0, status: hypothesis, text: "| `0x005007D0` | `0x0151` **ShowSubtitle** / `0x1164` **ShowDialogSubtitles** | absorbed_suspect |"}
  - {target: 0x00500890, status: hypothesis, text: "| `0x00500890** | `0x0155` **OutputMemContexts** / `0x0169` **ResetMemContexts** | absorbed_suspect |"}
  - {target: 0x500450, status: hypothesis, text: "ギャップ VA 範囲 = `0x500450 .. 0x514500`。全362件は **`.text` セクション（VA 0x401000 / size 0x626C39 / Characteristics `0x60000020` = IMAGE_SCN_CNT_CODE | EXECUTE | READ）** の内側:"}
  - {target: 0x50, status: hypothesis, text: "- → **「実行可能ブロックに在るのに関数 seed が無い」が確定**。data 誤分割説は本集合には適用されない（= V5 の seed 不在説に有利、V79 の「オペコードハンドラ領域 0x50xxxx への集中」とも整合）。"}
  - {target: 0x00500E40, status: hypothesis, text: "- **最終分類 = V5 の「欠落（missing）」が正**。57件中51件が本文200字超・分岐/複数呼び出しを備えた完全な独立関数。薄片5件（`0x00500E40`/`0x005064A0` tiny、`0x00508180` 等）とガベージ1件（`0x005087A0`、`DAT_00b42f3c = … != 1` の最小反転）も V70 で create 成功済み＝**自己完結した実在関数**。"}

## 項目3: gap 362 件 vs 357 件の内訳差 → **[確定] 差5 = 同一実装を共有するエイリアス opcode が2 opid 登録**

`v10_impl_decompile_join.csv` の impl 集合で照合（362行 = 357ユニークVA、重複5 VA × 各2行）:

| 共有 impl | opid / name（2件ずつ） | V10 gap_kind |
|---|---|---|
| `0x00503E10` | `0x0004` **OnEquip** / `0x001C` **OnActorEquip** | ghidra_missing |
| `0x00503E90` | `0x0005` **OnUnequip** / `0x001D` **OnActorUnequip** | ghidra_missing |
| `0x0050D020` | `0x10D4` **AdvancePCSkill** / `0x110F` **ModPCSkill** | ghidra_missing |
| `0x005007D0` | `0x0151` **ShowSubtitle** / `0x1164` **ShowDialogSubtitles** | absorbed_suspect |
| `0x00500890** | `0x0155` **OutputMemContexts** / `0x0169` **ResetMemContexts** | absorbed_suspect |

- **台帳（opid）単位 = 362 行 / VA 単位 = 357 件**。差5 は「1つの実装関数に2つの opcode 名が登録されている（エイリアス）」ことで、**実装の一覧側の重複ではなく opcode 側の多対一**。
- V79 §6-6 の残点「opid を変えて2行登録されている原因」→ **上表で確定**（OnEquip⇔OnActorEquip 等の別名群＋スキル系・字幕系・メモリ文脈系の2名共通実装）。
- 運用ルール（V61 §7-3 を維持）: **集合比較は VA 単位（357）、台帳報告は opid 単位（362）**。

---

## 項目4: `isExecute` フラグの用途 → **[確定] 「コードブロックだが seed 不在」か「data 誤分割」かの切り分け軸。実測は362/362 が実行可能ブロック**

### 4-1. 用途（V70 仕様での位置づけ）

`getMemoryBlock(va).isExecute()` は、ギャップが **実行可能ブロック（コード）** に属するか **data ブロック**（=オペコードテーブル等のデータを関数と誤分割した結果）に属するかを切り分ける判定軸。共通原因の仮説（V5 行595「オペコードテーブル由来で CALL 到達不能＝関数作成の seed が無い」）の検証が目的。

### 4-2. 実測値（PE セクション属性で全数判定）

ギャップ VA 範囲 = `0x500450 .. 0x514500`。全362件は **`.text` セクション（VA 0x401000 / size 0x626C39 / Characteristics `0x60000020` = IMAGE_SCN_CNT_CODE | EXECUTE | READ）** の内側:

| 判定 | 件数 |
|---|---|
| isExecute = **true**（.text / EXECUTE） | **362 / 362** |
| isExecute = false（data ブロック） | **0** |

- → **「実行可能ブロックに在るのに関数 seed が無い」が確定**。data 誤分割説は本集合には適用されない（= V5 の seed 不在説に有利、V79 の「オペコードハンドラ領域 0x50xxxx への集中」とも整合）。
- 補足: Ghidra 側の `getMemoryBlock(va)` は .text を1ブロックとしてマップするため、ブロック単位の再照会でも同一結果になる（本判定は PE ヘッダの Characteristics による全数実測。Ghidra 再実行は行っていない = 方法の注記）。

---

## 項目5: cc2〜cc3 の 59 件の最終分類 → **[確定] V5「欠落」が正（完全独立関数 51 / 薄片 5 / ガベージ 1）**

入力: `v79_classified.csv`（357行、`cc` 列 = V5 の CC前置バケット、`cls`/`reason` 列 = V79 分類）。`cc=2` / `cc=3` を抽出:

| バケット | 行数 | class1 完全独立 | class2 薄片 | class3 ガベージ |
|---|---|---|---|---|
| cc×2 | 43行 → 42U | 39 | 2 | 1 |
| cc×3 | 16行 → 15U | 12 | 3 | 0 |
| **計（= 依頼の59件）** | **59行 / 57ユニーク** | **51（89.5%）** | **5（8.8%）** | **1（1.8%）** |

- reason 内訳: `full-body` 50 / `tiny` 4 / `call+return-forwarder` 1 / `small-with-cf` 1 / `trivial-garbage` 1。
- **最終分類 = V5 の「欠落（missing）」が正**。57件中51件が本文200字超・分岐/複数呼び出しを備えた完全な独立関数。薄片5件（`0x00500E40`/`0x005064A0` tiny、`0x00508180` 等）とガベージ1件（`0x005087A0`、`DAT_00b42f3c = … != 1` の最小反転）も V70 で create 成功済み＝**自己完結した実在関数**。
- → **V10 の `absorbed_suspect`（吸収の可能性）はこの59件について再分類すべき**（`ghidra_missing` 側へ）。V61 §7-6 の「最終分類が未決着」→ **決着**。
- 根拠の重ね: V61 の `contained=0`（本項目1で前関数実在を確認し決定化）＋ V70 の `created=357/failed=0` ＋ V79 の χ²=0.611（cc と薄片化は無相関）。

---

