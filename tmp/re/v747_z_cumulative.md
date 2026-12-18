id: v747
title: v747 — `+0x5c` 累積の供給元・毎フレーム性・クランプ
claim: 判定語 [確定(命令)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0x403190, 0x1b20, 0x582100, 0x1b24, 0x57E7C0, 0x5799AA, 0x57E8F5, 0x57E93D, 0x57E95B, 0x582360, 0x1b28, 0x57E330
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x5c, status: hypothesis, text: "# v747 — `+0x5c` 累積の供給元・毎フレーム性・クランプ"}
  - {target: 0x57E7C0, status: hypothesis, text: "- 対象: `0x57E7C0`（`+0x5c` 更新）、`0x403190`（入力）、呼び出し元 `0x5799AA`/`0x582100`/`0x582360`。"}
  - {target: 0x14, status: hypothesis, text: "### 1. `[esp+0x14]` の供給元"}
  - {target: 0x57E813, status: hypothesis, text: "- `0x57E813 push 2; 0x57E815 mov ecx,edi; 0x57E817 call 0x403190` → `0x57E823 mov [esp+0x14],eax`。"}
  - {target: 0x403190, status: hypothesis, text: "- `0x403190`（`ret 4`、ecx=this）: `mov eax,[esp+4]; sub 1; je → [ecx+0x1b20]; sub 1; je → [ecx+0x1b24]; sub 1; je → [ecx+0x1b28]; else 0`。"}
  - {target: 0x14, status: hypothesis, text: "- → **`[esp+0x14] = 0x403190(2) = [inputMgr+0x1b24]`**。`0x403190(1)`=`[+0x1b20]` は `[esp+0x8]`（同ブロックで使用）。"}
  - {target: 0xB33398, status: hypothesis, text: "- **trait でも固定値でもなく、入力マネージャの軸値**（`ecx=[0xB33398]+0x20`=input manager）。`[部分確定]`（`+0x1b20/24/28` の厳密な意味＝マウス/アナログ軸は未読）"}
  - {target: 0x5c, status: hypothesis, text: "### 2. `+0x5c` の「前回値」の read 元"}
  - {target: 0x1c, status: hypothesis, text: "57e820: edi = [esi+0x1c]        ; tile の node"}
  - {target: 0x24, status: hypothesis, text: "57e827: eax = [edi+0x24]        ; tile の NiNode"}
  - {target: 0x5c, status: hypothesis, text: "57e834: edx = [eax+0x5c]        ; ★NiNode+0x5c（前回の m_localTranslate.z）"}
  - {target: 0x34, status: hypothesis, text: "57e83b: [esp+0x34] = edx"}
  - {target: 0x1c, status: hypothesis, text: "- 読み元は **`[[tile+0x1c]+0x24]+0x5c`＝tile の NiNode の `m_localTranslate.z`**。→ **スタックのフレームローカルではなく、tile オブジェクトから毎回読み直す**。`[確定(命令)]`"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `0x57E7C0` の呼び出し元 = **3 件**（`0x5799AA` / `0x582100` / `0x582360`）。`0x582100` は tile の node 更新（直後に `or WORD [node+0x18],0x01`）＝**フレーム/メニュー更新経路**。→ **毎フレーム呼ばれ、`+0x5c` はフレームをまたいで tile に残る**。`[部分確定]`"}
  - {target: 0x5c, status: hypothesis, text: "新 z = z_old（[eax+0x5c]） − (aspect2 ÷ H × [esp+0x14])"}
  - {target: 0x57E8D6, status: hypothesis, text: "（0x57E8D6 fld z_old / 0x57E8ED fsubr / 0x57E940 fstp / 0x57E95B store）"}
  - {target: 0x57E8F5, status: hypothesis, text: "- **クランプあり**: `0x57E8F5 fld [esp+0x18]; 0x57E8F9 fcom; ... jnp 0x57E93D; else 0x57E926 fld [esp+0x20]; fld [esp+0x8]; fcom` で min/max を選ぶ（`[esp+0x8]`/`[esp+0x18]`/`[esp+0x20]`）。→ z は**上下限で飽和**。`[部分確定]`"}
  - {target: 0x14, status: hypothesis, text: "| 1 `[esp+0x14]` の供給元 | `0x403190(2)` = `[inputMgr+0x1b24]`（入力軸値） | `[部分確定]` |"}
  - {target: 0x5c, status: hypothesis, text: "| 2 `+0x5c` の read 元 | **tile の NiNode `[[tile+0x1c]+0x24]+0x5c`**（毎回読み直し）。呼び出し元 3 件 | `[確定(命令)]` |"}
  - {target: 0x5c, status: hypothesis, text: "- 原作の描画は **tile の状態（`+0x5c`、`0xFCB`/`0xFCA`）を毎フレーム書き換える**（v740/v746/v747）。→ **port の「描画＝純関数」前提は成立しない**。`MenuTextComponent::render` を wrap 経路へ寄せる際、`+0x5c` 累積に相当する状態（視差オフセット）をコンポーネントに持たせる必要がある。→ Part B パッチ計画に 1 行追記（下記 v745 更新）。"}
  - {target: 0x5c, status: hypothesis, text: "- `+0x5c` の read 元が tile であること: `0x57E820/827/834` が `[esi+0x1c]→[edi+0x24]→[eax+0x5c]` と辿る（フレームローカル `[esp+X]` ではない）。呼び出し後 `0x57E95B` が同じ `[eax+8]` へ書き戻す。"}
  - {target: 0x57E8F5, status: hypothesis, text: "- クランプの存在: `0x57E8F5..0x57E93D` に `fcom`＋分岐が 2 段（min/max）。"}
  - {target: 0x1b20, status: hypothesis, text: "- `inputMgr+0x1b20/24/28` の厳密な意味（マウス X/Y、アナログ軸、押下量のどれか）。"}
  - {target: 0x8, status: hypothesis, text: "- クランプ上下限 `[esp+0x8]`/`[esp+0x18]`/`[esp+0x20]` の由来（`0x403190(1)` と `0x57E330` 計算）。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `0x57E7C0` が「毎フレーム」か「メニュー更新時のみ」か（呼び出し元 `0x582100` の外側ループ未読）。→ 必要なら x32dbg（`0x57E834` ブレーク）で実測。"}
  - {target: 0x5c, status: hypothesis, text: "- v746: `+0x5c` 供給元の初回記述。"}
  - {target: 0x14, status: hypothesis, text: "- 本便: `[esp+0x14]`=`0x403190(2)`、read 元（tile の NiNode）、クランプ、呼び出し元 3 件。"}
  - {target: 0x5c, status: hypothesis, text: "- **結論: `+0x5c` は入力駆動の累積（クランプ付き・非単調）で、tile にフレームをまたいで残る。→ port の描画は純関数にできない。**"}
値表: claims.tsv#41333-41360, targets.tsv

# v747 — `+0x5c` 累積の供給元・毎フレーム性・クランプ

- 対象: `0x57E7C0`（`+0x5c` 更新）、`0x403190`（入力）、呼び出し元 `0x5799AA`/`0x582100`/`0x582360`。
- 手段: `objdump_text.txt` 実読。zword は関数境界が `partial` のため objdump 正。
- 判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. `[esp+0x14]` の供給元

- `0x57E813 push 2; 0x57E815 mov ecx,edi; 0x57E817 call 0x403190` → `0x57E823 mov [esp+0x14],eax`。
- `0x403190`（`ret 4`、ecx=this）: `mov eax,[esp+4]; sub 1; je → [ecx+0x1b20]; sub 1; je → [ecx+0x1b24]; sub 1; je → [ecx+0x1b28]; else 0`。
- → **`[esp+0x14] = 0x403190(2) = [inputMgr+0x1b24]`**。`0x403190(1)`=`[+0x1b20]` は `[esp+0x8]`（同ブロックで使用）。
- **trait でも固定値でもなく、入力マネージャの軸値**（`ecx=[0xB33398]+0x20`=input manager）。`[部分確定]`（`+0x1b20/24/28` の厳密な意味＝マウス/アナログ軸は未読）

### 2. `+0x5c` の「前回値」の read 元

```
57e820: edi = [esi+0x1c]        ; tile の node
57e827: eax = [edi+0x24]        ; tile の NiNode
57e834: edx = [eax+0x5c]        ; ★NiNode+0x5c（前回の m_localTranslate.z）
57e83b: [esp+0x34] = edx
```

- 読み元は **`[[tile+0x1c]+0x24]+0x5c`＝tile の NiNode の `m_localTranslate.z`**。→ **スタックのフレームローカルではなく、tile オブジェクトから毎回読み直す**。`[確定(命令)]`
- `0x57E7C0` の呼び出し元 = **3 件**（`0x5799AA` / `0x582100` / `0x582360`）。`0x582100` は tile の node 更新（直後に `or WORD [node+0x18],0x01`）＝**フレーム/メニュー更新経路**。→ **毎フレーム呼ばれ、`+0x5c` はフレームをまたいで tile に残る**。`[部分確定]`

### 3. 累積の式と単調性

```
新 z = z_old（[eax+0x5c]） − (aspect2 ÷ H × [esp+0x14])
       （0x57E8D6 fld z_old / 0x57E8ED fsubr / 0x57E940 fstp / 0x57E95B store）
```

- `Δz = −(aspect2/H) × input2`。**input2（入力軸値）依存**なので、**単調減少とは限らない**（入力符号で増減）。`[部分確定]`
- **クランプあり**: `0x57E8F5 fld [esp+0x18]; 0x57E8F9 fcom; ... jnp 0x57E93D; else 0x57E926 fld [esp+0x20]; fld [esp+0x8]; fcom` で min/max を選ぶ（`[esp+0x8]`/`[esp+0x18]`/`[esp+0x20]`）。→ z は**上下限で飽和**。`[部分確定]`
- → **累積は有界（クランプ付き）で、単調ではない**。`[部分確定]`

### 4. 同一 tile の z 推移

- `z_new = clamp(z_old − k·input2)`。入力が同符号で続けば一定方向へドリフトし、**複数 tile の相対 z が反転した時点で z バッファ順が入れ替わる**。入力がゼロなら停止。`[部分確定]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 `[esp+0x14]` の供給元 | `0x403190(2)` = `[inputMgr+0x1b24]`（入力軸値） | `[部分確定]` |
| 2 `+0x5c` の read 元 | **tile の NiNode `[[tile+0x1c]+0x24]+0x5c`**（毎回読み直し）。呼び出し元 3 件 | `[確定(命令)]` |
| 3 単調性 | **単調ではない**（入力符号依存）。**クランプで有界** | `[部分確定]` |
| 4 z 推移 | `clamp(z_old − k·input2)`。相対 z 反転で順序入替 | `[部分確定]` |

### 5. Part B（`MenuTextComponent` D6/D7/D8）への含意

- 原作の描画は **tile の状態（`+0x5c`、`0xFCB`/`0xFCA`）を毎フレーム書き換える**（v740/v746/v747）。→ **port の「描画＝純関数」前提は成立しない**。`MenuTextComponent::render` を wrap 経路へ寄せる際、`+0x5c` 累積に相当する状態（視差オフセット）をコンポーネントに持たせる必要がある。→ Part B パッチ計画に 1 行追記（下記 v745 更新）。

---

## 陰性対照

- `+0x5c` の read 元が tile であること: `0x57E820/827/834` が `[esi+0x1c]→[edi+0x24]→[eax+0x5c]` と辿る（フレームローカル `[esp+X]` ではない）。呼び出し後 `0x57E95B` が同じ `[eax+8]` へ書き戻す。
- クランプの存在: `0x57E8F5..0x57E93D` に `fcom`＋分岐が 2 段（min/max）。
- 単調でないこと: Δz の符号が `input2`（可変）に依存する。

---

## 未確認

- `inputMgr+0x1b20/24/28` の厳密な意味（マウス X/Y、アナログ軸、押下量のどれか）。
- クランプ上下限 `[esp+0x8]`/`[esp+0x18]`/`[esp+0x20]` の由来（`0x403190(1)` と `0x57E330` 計算）。
- `0x57E7C0` が「毎フレーム」か「メニュー更新時のみ」か（呼び出し元 `0x582100` の外側ループ未読）。→ 必要なら x32dbg（`0x57E834` ブレーク）で実測。

---

## 来歴

- v746: `+0x5c` 供給元の初回記述。
- 本便: `[esp+0x14]`=`0x403190(2)`、read 元（tile の NiNode）、クランプ、呼び出し元 3 件。
- **結論: `+0x5c` は入力駆動の累積（クランプ付き・非単調）で、tile にフレームをまたいで残る。→ port の描画は純関数にできない。**
