id: v748
title: v748 — `0x403190` の索引・入力フィールドの書き手・クランプ由来・z 式
claim: → **push 2 → [ecx+0x1b24]**（+0x1b20 + (2−1)*4）。[確定(命令)]
status: confirmed
kind: 確定
targets: 0x1b20, 0x1b24, 0x1b28, 0x403190, 0x57E7C0, 0x1b44, 0x57E330, 0x1b30, 0x1b34, 0x4031ba, 0x4047F7, 0xB33398
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x403190, status: hypothesis, text: "# v748 — `0x403190` の索引・入力フィールドの書き手・クランプ由来・z 式"}
  - {target: 0x403190, status: hypothesis, text: "- 対象: `0x403190`（getter）、input manager（`[0xB33398]+0x20`）の `+0x1b20..+0x1b44`、`0x57E330`、`0x57E7C0` 呼び出し元。"}
  - {target: 0x403190, status: hypothesis, text: "### 1. `0x403190` = 1 始まり getter（setter ではない）"}
  - {target: 0x4031ba, status: hypothesis, text: "403194: sub eax,1 ; je 0x4031ba ; arg==1 → [ecx+0x1b20]"}
  - {target: 0x4031b1, status: hypothesis, text: "403199: sub eax,1 ; je 0x4031b1 ; arg==2 → [ecx+0x1b24]"}
  - {target: 0x4031a8, status: hypothesis, text: "40319e: sub eax,1 ; je 0x4031a8 ; arg==3 → [ecx+0x1b28]"}
  - {target: 0x1b28, status: hypothesis, text: "4031a8: mov eax,[ecx+0x1b28] ; ret 4"}
  - {target: 0x1b24, status: hypothesis, text: "4031b1: mov eax,[ecx+0x1b24] ; ret 4"}
  - {target: 0x1b20, status: hypothesis, text: "4031ba: mov eax,[ecx+0x1b20] ; ret 4"}
  - {target: 0x1b24, status: hypothesis, text: "- → **`push 2` → `[ecx+0x1b24]`**（`+0x1b20 + (2−1)*4`）。`[確定(命令)]`"}
  - {target: 0x1b28, status: hypothesis, text: "- **v747 の読みは正しい**（ユーザ仮説「`push 2` が `[+0x1b28]`＝0 始まり `idx*4`」は**成立しない**。`sub 1`×3 の生バイトで 1 始まりを裏取り）。`[確定(命令)]`"}
  - {target: 0x1b20, status: hypothesis, text: "### 2. `[inputMgr+0x1b20..0x1b30]`（current）と `[+0x1b34..0x1b44]`（previous）"}
  - {target: 0xB33398, status: hypothesis, text: "- input manager = `[0xB33398]+0x20`（`ebx`）。poll（`0x4046A0` 領域）:"}
  - {target: 0x1b20, status: hypothesis, text: "404794: eax = [ebx+0x1b20]   ; current 0"}
  - {target: 0x1b24, status: hypothesis, text: "40479a: ecx = [ebx+0x1b24]   ; current 1"}
  - {target: 0x1b28, status: hypothesis, text: "4047a0: edx = [ebx+0x1b28]   ; current 2"}
  - {target: 0x1b34, status: hypothesis, text: "4047a6: [ebx+0x1b34] = eax   ; previous 0 ← current 0"}
  - {target: 0x1b2c, status: hypothesis, text: "4047ac: eax = [ebx+0x1b2c]   ; current 3"}
  - {target: 0x1b20, status: hypothesis, text: "4047b2: esi = &[ebx+0x1b20]"}
  - {target: 0x1b38, status: hypothesis, text: "4047b8: [ebx+0x1b38] = ecx   ; previous 1 ← current 1"}
  - {target: 0x10, status: hypothesis, text: "4047be: ecx = [esi+0x10] = [ebx+0x1b30]  ; current 4"}
  - {target: 0x1b3c, status: hypothesis, text: "4047c1: [ebx+0x1b3c] = edx   ; previous 2 ← current 2"}
  - {target: 0x1b40, status: hypothesis, text: "4047c7: [ebx+0x1b40] = eax   ; previous 3 ← current 3"}
  - {target: 0x1b44, status: hypothesis, text: "4047cf: [ebx+0x1b44] = ecx   ; previous 4 ← current 4"}
  - {target: 0x1b20, status: hypothesis, text: "- → **フレーム冒頭で current（`+0x1b20..0x1b30`、5 dword）を previous（`+0x1b34..0x1b44`）へスナップショット**（B=A コピー）。`[確定(命令)]`"}
  - {target: 0x40433A, status: hypothesis, text: "- init/リセット: `0x40433A xor eax,eax` → `0x40433C/342/348/34E/354/35A/360/366/36C` で `+0x1b20..0x1b40 = 0`。`[確定(命令)]`"}
  - {target: 0x1b20, status: hypothesis, text: "- 実行時更新: poll 内で **`esi=&[ebx+0x1b20]` のポインタ経由**（`0x4047F7 mov [esi],eax` / `0x4047F9 [esi+4]` / `0x4047FD [esi+8]` / `0x404800 [esi+0xc]` / `0x404803 [esi+0x10]`）。固定 offset の `mov [reg+0x1b2x],` は init 以外に無い（よって grep では見えない）。`[確定(命令)]`"}
  - {target: 0x40477, status: hypothesis, text: "- 値の供給は poll のデバイス読み（`0x40477x call [ecx+0x24]`）。→ **current 5 成分は入力軸**。名称（マウス X/Y/W 等）は `[部分確定]`。`[確定(命令)]`（入力更新経路であること）"}
  - {target: 0x8, status: hypothesis, text: "- `[esp+0x8]` = `0x403190(1)` = **`[inputMgr+0x1b20]`（current 軸 0）**（`0x57E80E`→`0x57E817`）。`[確定(命令)]`"}
  - {target: 0x18, status: hypothesis, text: "- `[esp+0x18]` = `0x57E330()`（= `[0xb06c4c]/[0xb06c50] × 960`＝aspect1）− `[0xa3d0c0]`（`0x57E844 fsub`→`0x57E84A fstp`）。→ **aspect 由来（動的）**。`[確定(命令)]`"}
  - {target: 0x20, status: hypothesis, text: "- `[esp+0x20]` = `z_old`（`0x57E8D6 fld [esp+0x34]`→`0x57E8DA fstp [esp+0x20]`）／第 1 ブロック値（`0x57E861 fst`）。→ **`+0x5c`（自己値）由来（動的）**。`[確定(命令)]`"}
  - {target: 0x8, status: hypothesis, text: "- **[確定(命令)(negative)]（v762, 2026-12-08 訂正）**: 上の §3 の `[esp+0x8]`/`[esp+0x18]` は **z クランプではなくブロック1（x クランプ）** の値。`0x57E7C0` は **x と z の 2 クランプ**を持つ。**z クランプ**（`+0x5c`）: 上限=`0x57E3F0()+1.0`=`+virtH/2+1.0`（`0x57E8C7/8CC`）、自己値=`z_new`（`[esp+0x20]`）、`[esp+0x18]`=**中間値**=`min(自己値,上限)`、下限=`0x57E390()+1.0`=`−virtH/2+1.0`（inline）。`0x57E330()`=`virtW/2`（`0x57E370 fmul 0xA2FAA0=0.5`）、`0xA3D0C0`=**2.0**(double)。**z クランプ=`max(min(z_new, virtH/2+1.0), −virtH/2+1.0)`**、x クランプ=`max(min(x_new, virtW/2−2.0), −virtW/2−2.0)`。マウス X/Y は **Δドライバであり限界値ではない**。詳細 `tmp/re/v762_clamp_bounds.md`。"}
  - {target: 0x1b24, status: hypothesis, text: "- `z_new = clamp( z_old − (aspect2 ÷ viewportH) × [inputMgr+0x1b24] )`。"}
  - {target: 0x14, status: hypothesis, text: "- `[esp+0x14]`=`0x403190(2)`＝**`+0x1b24`**（1 始まり）。→ **v747 の式はそのまま**（0x1b28 への訂正は不要）。`[確定(命令)]`"}
  - {target: 0x57E7C0, status: hypothesis, text: "### 5. `0x57E7C0` 呼び出し元の外側"}
  - {target: 0x5799AA, status: hypothesis, text: "- `0x5799AA`: `FUN_00579xxx` 内で `0x582160(id,1)` を呼んで item を取得→ `0x57E7C0`。**item を走査する更新パス**（同行で `[0xB33398]+0x20` を再読）。"}
  - {target: 0x582100, status: hypothesis, text: "- `0x582100`: `0x57E7C0` の直後 `or WORD [node+0x18],0x01`（node の更新フラグ）。**tile node 更新**。"}
  - {target: 0x1b24, status: hypothesis, text: "| 1 getter/setter と実フィールド | **getter（1 始まり）**。`push 2` → **`[ecx+0x1b24]`**。v747 訂正不要 | `[確定(命令)]` |"}
  - {target: 0x1b20, status: hypothesis, text: "| 2 `+0x1b20..30` の書き手 | current 5 成分。init（`0x40433C..`=0）＋ poll の `esi=&0x1b20` 経由（`0x4047F7..`）。**入力更新経路**。名称は `[部分確定]` | `[確定(命令)]` |"}
  - {target: 0x8, status: hypothesis, text: "| 3 クランプ上下限 | **動的**（`[esp+0x8]`=`+0x1b20`／`[esp+0x18]`=aspect1−const／`[esp+0x20]`=`z_old`）。固定定数ではない | `[確定(命令)]` |"}
  - {target: 0x1b24, status: hypothesis, text: "| 4 z 式 | `clamp(z_old − (aspect2/H)·[+0x1b24])`。**v747 から変更なし** | `[確定(命令)]` |"}
  - {target: 0x1b28, status: hypothesis, text: "- ユーザ指摘の「`push 2` → `[+0x1b28]`（0 始まり）」は、getter が **1 始まり**（`sub 1`×3、`0x403194/199/19E`）のため**成立しない**。`0x4031ba`（arg 1）が `+0x1b20` を返す生バイトが根拠。→ **v747 の `[esp+0x14]=[+0x1b24]` を維持**。"}
  - {target: 0x403194, status: hypothesis, text: "- 1 始まり: `0x403194 83 e8 01`（sub 1）→ `je 0x4031ba`（`mov eax,[ecx+0x1b20]`）が arg=1 の枝。arg=2 は `0x403199`→`0x4031b1`（`[ecx+0x1b24]`）。0 始まり（`[+0x1b20+idx*4]`）にする命令列は存在しない。"}
  - {target: 0x1b20, status: hypothesis, text: "- 書き手が見えない理由: current は poll で `esi=&[ebx+0x1b20]` のポインタ経由 store（`0x4047F7 [esi]`）で、固定 offset の `mov [reg+0x1b2x],` は init のみ。"}
  - {target: 0x18, status: hypothesis, text: "- 上下限が固定でない: `[esp+0x18]`=`0x57E330()−const`、`[esp+0x8]`=`+0x1b20`（入力）。"}
  - {target: 0x1b20, status: hypothesis, text: "- current 5 成分（`+0x1b20/24/28/2c/30`）の名称（マウス X/Y/W・スクロール等）。"}
  - {target: 0x4046A0, status: hypothesis, text: "- poll（`0x4046A0`）のデバイス読み（`0x40477x call [ecx+0x24]`）の実体。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `0x57E7C0` の最上位フレームループ。"}
  - {target: 0x14, status: hypothesis, text: "- v747: `[esp+0x14]`=`0x403190(2)`=`[+0x1b24]`。"}
  - {target: 0x1b24, status: hypothesis, text: "- **結論: 成分のずれなし。`z_new = clamp(z_old − (aspect2/H)·[+0x1b24])`。上下限は動的。入力は current 5 成分のうち軸 0/1 を clamp と Δz に使う。**"}
値表: claims.tsv#41361-41410, targets.tsv

# v748 — `0x403190` の索引・入力フィールドの書き手・クランプ由来・z 式

- 対象: `0x403190`（getter）、input manager（`[0xB33398]+0x20`）の `+0x1b20..+0x1b44`、`0x57E330`、`0x57E7C0` 呼び出し元。
- 手段: `objdump_text.txt` 実読。判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. `0x403190` = 1 始まり getter（setter ではない）

```
403190: mov eax,[esp+4]        ; arg
403194: sub eax,1 ; je 0x4031ba ; arg==1 → [ecx+0x1b20]
403199: sub eax,1 ; je 0x4031b1 ; arg==2 → [ecx+0x1b24]
40319e: sub eax,1 ; je 0x4031a8 ; arg==3 → [ecx+0x1b28]
4031a3: xor eax,eax ; ret 4      ; else 0
4031a8: mov eax,[ecx+0x1b28] ; ret 4
4031b1: mov eax,[ecx+0x1b24] ; ret 4
4031ba: mov eax,[ecx+0x1b20] ; ret 4
```

- **getter**（戻り値 eax、`ret 4`＝stdcall 1 引数）。索引は `(arg−1)` の **1 始まり**。
- → **`push 2` → `[ecx+0x1b24]`**（`+0x1b20 + (2−1)*4`）。`[確定(命令)]`
- **v747 の読みは正しい**（ユーザ仮説「`push 2` が `[+0x1b28]`＝0 始まり `idx*4`」は**成立しない**。`sub 1`×3 の生バイトで 1 始まりを裏取り）。`[確定(命令)]`

### 2. `[inputMgr+0x1b20..0x1b30]`（current）と `[+0x1b34..0x1b44]`（previous）

- input manager = `[0xB33398]+0x20`（`ebx`）。poll（`0x4046A0` 領域）:
  ```
  404794: eax = [ebx+0x1b20]   ; current 0
  40479a: ecx = [ebx+0x1b24]   ; current 1
  4047a0: edx = [ebx+0x1b28]   ; current 2
  4047a6: [ebx+0x1b34] = eax   ; previous 0 ← current 0
  4047ac: eax = [ebx+0x1b2c]   ; current 3
  4047b2: esi = &[ebx+0x1b20]
  4047b8: [ebx+0x1b38] = ecx   ; previous 1 ← current 1
  4047be: ecx = [esi+0x10] = [ebx+0x1b30]  ; current 4
  4047c1: [ebx+0x1b3c] = edx   ; previous 2 ← current 2
  4047c7: [ebx+0x1b40] = eax   ; previous 3 ← current 3
  4047cf: [ebx+0x1b44] = ecx   ; previous 4 ← current 4
  ```
- → **フレーム冒頭で current（`+0x1b20..0x1b30`、5 dword）を previous（`+0x1b34..0x1b44`）へスナップショット**（B=A コピー）。`[確定(命令)]`
- current の**書き手**:
  - init/リセット: `0x40433A xor eax,eax` → `0x40433C/342/348/34E/354/35A/360/366/36C` で `+0x1b20..0x1b40 = 0`。`[確定(命令)]`
  - 実行時更新: poll 内で **`esi=&[ebx+0x1b20]` のポインタ経由**（`0x4047F7 mov [esi],eax` / `0x4047F9 [esi+4]` / `0x4047FD [esi+8]` / `0x404800 [esi+0xc]` / `0x404803 [esi+0x10]`）。固定 offset の `mov [reg+0x1b2x],` は init 以外に無い（よって grep では見えない）。`[確定(命令)]`
- 値の供給は poll のデバイス読み（`0x40477x call [ecx+0x24]`）。→ **current 5 成分は入力軸**。名称（マウス X/Y/W 等）は `[部分確定]`。`[確定(命令)]`（入力更新経路であること）

### 3. クランプ上下限の由来（各 1 件）

- `[esp+0x8]` = `0x403190(1)` = **`[inputMgr+0x1b20]`（current 軸 0）**（`0x57E80E`→`0x57E817`）。`[確定(命令)]`
- `[esp+0x18]` = `0x57E330()`（= `[0xb06c4c]/[0xb06c50] × 960`＝aspect1）− `[0xa3d0c0]`（`0x57E844 fsub`→`0x57E84A fstp`）。→ **aspect 由来（動的）**。`[確定(命令)]`
- `[esp+0x20]` = `z_old`（`0x57E8D6 fld [esp+0x34]`→`0x57E8DA fstp [esp+0x20]`）／第 1 ブロック値（`0x57E861 fst`）。→ **`+0x5c`（自己値）由来（動的）**。`[確定(命令)]`
- → **上下限は固定定数ではなく入力/aspect/自己値の動的値**。`[確定(命令)]`
- **[確定(命令)(negative)]（v762, 2026-12-08 訂正）**: 上の §3 の `[esp+0x8]`/`[esp+0x18]` は **z クランプではなくブロック1（x クランプ）** の値。`0x57E7C0` は **x と z の 2 クランプ**を持つ。**z クランプ**（`+0x5c`）: 上限=`0x57E3F0()+1.0`=`+virtH/2+1.0`（`0x57E8C7/8CC`）、自己値=`z_new`（`[esp+0x20]`）、`[esp+0x18]`=**中間値**=`min(自己値,上限)`、下限=`0x57E390()+1.0`=`−virtH/2+1.0`（inline）。`0x57E330()`=`virtW/2`（`0x57E370 fmul 0xA2FAA0=0.5`）、`0xA3D0C0`=**2.0**(double)。**z クランプ=`max(min(z_new, virtH/2+1.0), −virtH/2+1.0)`**、x クランプ=`max(min(x_new, virtW/2−2.0), −virtW/2−2.0)`。マウス X/Y は **Δドライバであり限界値ではない**。詳細 `tmp/re/v762_clamp_bounds.md`。

### 4. `z_new` の式（訂正不要）

- `z_new = clamp( z_old − (aspect2 ÷ viewportH) × [inputMgr+0x1b24] )`。
- `[esp+0x14]`=`0x403190(2)`＝**`+0x1b24`**（1 始まり）。→ **v747 の式はそのまま**（0x1b28 への訂正は不要）。`[確定(命令)]`

### 5. `0x57E7C0` 呼び出し元の外側

- `0x5799AA`: `FUN_00579xxx` 内で `0x582160(id,1)` を呼んで item を取得→ `0x57E7C0`。**item を走査する更新パス**（同行で `[0xB33398]+0x20` を再読）。
- `0x582100`: `0x57E7C0` の直後 `or WORD [node+0x18],0x01`（node の更新フラグ）。**tile node 更新**。
- → **メニューの render/update パスで呼ばれる（毎フレーム相当）**。`[部分確定]`（外側ループの最上位未読）

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 getter/setter と実フィールド | **getter（1 始まり）**。`push 2` → **`[ecx+0x1b24]`**。v747 訂正不要 | `[確定(命令)]` |
| 2 `+0x1b20..30` の書き手 | current 5 成分。init（`0x40433C..`=0）＋ poll の `esi=&0x1b20` 経由（`0x4047F7..`）。**入力更新経路**。名称は `[部分確定]` | `[確定(命令)]` |
| 3 クランプ上下限 | **動的**（`[esp+0x8]`=`+0x1b20`／`[esp+0x18]`=aspect1−const／`[esp+0x20]`=`z_old`）。固定定数ではない | `[確定(命令)]` |
| 4 z 式 | `clamp(z_old − (aspect2/H)·[+0x1b24])`。**v747 から変更なし** | `[確定(命令)]` |
| 5 外側ループ | メニュー render/update パス（毎フレーム相当）。最上位は `[部分確定]` | `[部分確定]` |

### 成分のずれは無い

- ユーザ指摘の「`push 2` → `[+0x1b28]`（0 始まり）」は、getter が **1 始まり**（`sub 1`×3、`0x403194/199/19E`）のため**成立しない**。`0x4031ba`（arg 1）が `+0x1b20` を返す生バイトが根拠。→ **v747 の `[esp+0x14]=[+0x1b24]` を維持**。

---

## 陰性対照

- 1 始まり: `0x403194 83 e8 01`（sub 1）→ `je 0x4031ba`（`mov eax,[ecx+0x1b20]`）が arg=1 の枝。arg=2 は `0x403199`→`0x4031b1`（`[ecx+0x1b24]`）。0 始まり（`[+0x1b20+idx*4]`）にする命令列は存在しない。
- 書き手が見えない理由: current は poll で `esi=&[ebx+0x1b20]` のポインタ経由 store（`0x4047F7 [esi]`）で、固定 offset の `mov [reg+0x1b2x],` は init のみ。
- 上下限が固定でない: `[esp+0x18]`=`0x57E330()−const`、`[esp+0x8]`=`+0x1b20`（入力）。

---

## 未確認

- current 5 成分（`+0x1b20/24/28/2c/30`）の名称（マウス X/Y/W・スクロール等）。
- poll（`0x4046A0`）のデバイス読み（`0x40477x call [ecx+0x24]`）の実体。
- `0x57E7C0` の最上位フレームループ。

---

## 来歴

- v747: `[esp+0x14]`=`0x403190(2)`=`[+0x1b24]`。
- 本便: getter の 1 始まり索引（生バイト）、current/previous スナップショット、書き手（init＋poll ポインタ）、クランプ上下限の由来、呼び出し元外側。
- **結論: 成分のずれなし。`z_new = clamp(z_old − (aspect2/H)·[+0x1b24])`。上下限は動的。入力は current 5 成分のうち軸 0/1 を clamp と Δz に使う。**
