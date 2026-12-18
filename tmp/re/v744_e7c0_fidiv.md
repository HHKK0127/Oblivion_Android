id: v744
title: v744 — `0x57E7C0` の fidiv 帰属の決着（v735 vs v738 の矛盾）
claim: 判定語 [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0x57E8E3, 0x57E7C0, 0x57D7F0, 0x57E8C3, 0x57E95B, 0x57E84E, 0x57D7A0, 0x57E853, 0x57E940, 0xb06c50, 0x57E820, 0x57E8B2
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x57E7C0, status: hypothesis, text: "# v744 — `0x57E7C0` の fidiv 帰属の決着（v735 vs v738 の矛盾）"}
  - {target: 0x57E7C0, status: hypothesis, text: "- 対象: `0x57E7C0`（`0x57E7C0..0x57EA19`）の `+0x54/58/5c` 三成分の書込みと fidiv 系列。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- 手段: `objdump_text.txt` 実読（`0x57E7C0` 全域）。"}
  - {target: 0x57E820, status: hypothesis, text: "### 0. 入力スナップショット（`0x57E820`〜`0x57E83B`）"}
  - {target: 0x1c, status: hypothesis, text: "57e820: edi = [esi+0x1c]        ; node"}
  - {target: 0x24, status: hypothesis, text: "57e827: eax = [edi+0x24]        ; 対象オブジェクト"}
  - {target: 0x54, status: hypothesis, text: "57e82a: edx = [eax+0x54]        ; x"}
  - {target: 0x58, status: hypothesis, text: "57e82d: ecx = [eax+0x58]        ; y"}
  - {target: 0x2c, status: hypothesis, text: "57e830: [esp+0x2c] = edx        ; x を退避"}
  - {target: 0x5c, status: hypothesis, text: "57e834: edx = [eax+0x5c]        ; z"}
  - {target: 0x30, status: hypothesis, text: "57e837: [esp+0x30] = ecx        ; y を退避"}
  - {target: 0x34, status: hypothesis, text: "57e83b: [esp+0x34] = edx        ; z を退避"}
  - {target: 0x54, status: hypothesis, text: "- `+0x54/58/5c` は **既存の translate 3 成分**（x/y/z）で、`[esp+0x2c/0x30/0x34]` に写される。`[確定(命令)]`"}
  - {target: 0x57E84E, status: hypothesis, text: "### 1. fidiv の被除数（`0x57E84E`〜`0x57E8E3`）"}
  - {target: 0x57E853, status: hypothesis, text: "- **第 1 の `0x57E853 fidiv [0xb06c4c]`**（÷ viewport 幅）の被除数 = **`0x57E84E call 0x57D7A0` の戻り（st0、レジスタ）**。直前に `fstp [esp+0x18]` があるが、これは別値（`0x57E844 fsub [0xa3d0c0]` の結果）で、`0x57E84E` の後に `fld` していない。`[確定(命令)]`"}
  - {target: 0x57E8E3, status: hypothesis, text: "- **第 2 の `0x57E8E3 fidiv [0xb06c50]`**（÷ viewport 高）の被除数 = **直直前 `0x57E8DE call 0x57D7F0` の戻り（st0、レジスタ）**。`[確定(命令)]`"}
  - {target: 0x58, status: hypothesis, text: "- → **どちらの fidiv の被除数も「ヘルパ戻り（レジスタ）」であり、`+0x58` スロットでも `+0x5c` スロットでも無い**。`[確定(命令)]`"}
  - {target: 0x57E8E3, status: hypothesis, text: "- **第 2 の fidiv（÷H）**: `0x57E8E3` → `0x57E8E9 fimul [esp+0x14]` → `0x57E8ED fsubr [esp+0x20]`（=[esp+0x34]=z）→ `0x57E940 fstp [esp+0x34]` → **`0x57E95B mov DWORD PTR [eax+8],edi`（= `+0x5c`）**。`[確定(命令)]`"}
  - {target: 0x57E8B2, status: hypothesis, text: "- **第 1 の fidiv（÷W）**: `0x57E8B2 fstp [esp+0x30]` に書いた後、**`0x57E8C3 fstp [esp+0x30]` が `depth×-0.008` で同じスロットを上書き**する。`[esp+0x30]` の読は `0x57E94B`（上書き後）のみ。→ 第 1 の fidiv 結果は **tile に出ない（dead）**。`[部分確定]`（[esp+0x20] 経由の生存は `0x57E8DA` で上書きされ、確認できず）"}
  - {target: 0x58, status: hypothesis, text: "### 3. `+0x58` と `+0x5c` の書き手"}
  - {target: 0x57E7C0, status: hypothesis, text: "`0x57E7C0` の store（`0x57E956`〜`0x57E95B`、`eax=[esi+0x1c]+0x24` の `+0x54` 起点）:"}
  - {target: 0x54, status: hypothesis, text: "57e956: mov [eax],ecx       ; +0x54 ← [esp+0x2c] = x（入力そのまま）"}
  - {target: 0x58, status: hypothesis, text: "57e958: mov [eax+4],edx     ; +0x58 ← [esp+0x30] = depth×-0.008"}
  - {target: 0x5c, status: hypothesis, text: "57e95b: mov [eax+8],edi     ; +0x5c ← [esp+0x34] = z 由来（aspect2 系列）"}
  - {target: 0x54, status: hypothesis, text: "- **`+0x54`**: x（入力値のまま）。`[確定(命令)]`"}
  - {target: 0x58, status: hypothesis, text: "- **`+0x58`**: **`GetFloat(0xFAB)`（depth）× `-0.008`**（`0x57E8B8 call 0x588BD0` → `0x57E8BD fmul [0xa68fd0]` → `0x57E8C3 fstp` → `0x57E958`）。**depth 由来は `+0x58` のみ**。`[確定(命令)]`"}
  - {target: 0x5c, status: hypothesis, text: "- **`+0x5c`**: z（入力）から **fidiv÷H 系列**を引いた値（`0x57E8ED fsubr` → `0x57E95B`）。座標由来。`[確定(命令)]`"}
  - {target: 0x58, status: hypothesis, text: "- → **depth 由来 = `+0x58` / 座標由来 = `+0x5c`**（書き手で切れる）。`[確定(命令)]`"}
  - {target: 0x592390, status: hypothesis, text: "- render 側（`0x592390`）も同型: `0x592755`=`+0x54`←`0xFAD`(x)、`0x592764`=`+0x58`←depth×-0.008、`0x59276F`=`+0x5c`←`fchs(0xFAC)`(-y)。`[確定(命令)]`（v739）"}
  - {target: 0x59277D, status: hypothesis, text: "- `0x59277D call [edx+0x84]`（= `0x70AF00` = **NiNode::AttachChild(NiAVObject*, bool)**、v738）。AttachChild は子の world transform を読むので、**translate 3 成分を直接引数で取らない**。`[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "- 3 成分の並びは **`+0x54=x / +0x58=y / +0x5c=z`**（NiTransform translate、E の `0x708450`→`0x718A50`→`0x70FD10` 閉合）。**depth は y（`+0x58`）**。`[確定(命令)]`"}
  - {target: 0xFAB, status: hypothesis, text: "- depth（`0xFAB`）は **`+0x58` = translate.y** に入る。これは **NiAVObject の local transform の y 成分**で、D3D の clip z ではない。`[部分確定]`"}
  - {target: 0x57E8E3, status: hypothesis, text: "- `0x57E8E3 fidiv` 系列は **`+0x5c`（z）**の側で、**depth は介在しない**。`[確定(命令)]`"}
  - {target: 0x5c, status: hypothesis, text: "- → **depth が描画順（z バッファ／ソートキー）に直接寄与する証拠は無い**。描画順は幾何 z（`+0x5c`）由来。v738 の「z バッファ寄与／ソートキー否定」を維持。`[部分確定]`"}
  - {target: 0xb06c50, status: hypothesis, text: "| 1 fidiv[0xb06c50] の被除数 | **`0x57D7F0()` の戻り（レジスタ）**。slot ではない | `[確定(命令)]` |"}
  - {target: 0x5c, status: hypothesis, text: "| 2 除算結果の格納先 | **`+0x5c`**（`0x57E940`→`0x57E95B`）。第 1 の fidiv(÷W) 結果は `[esp+0x30]` 上書きで tile 非出力 | `[確定(命令)]` |"}
  - {target: 0x58, status: hypothesis, text: "| 3 `+0x58`/`+0x5c` の書き手 | `+0x54`←x / **`+0x58`←depth×-0.008（depth 由来）** / `+0x5c`←z 由来（fidiv÷H 系列）。render も同型 | `[確定(命令)]` |"}
  - {target: 0x54, status: hypothesis, text: "| 4 実引数順 | `+0x54=x / +0x58=y / +0x5c=z`（NiTransform）。AttachChild は translate を直接取らない | `[確定(命令)]` |"}
  - {target: 0x58, status: hypothesis, text: "| 5 描画順 | depth は `+0x58`（y）で、**描画順への直接寄与の証拠なし**。描画順は幾何 z | `[部分確定]` |"}
  - {target: 0x57E8E3, status: hypothesis, text: "- **v735 の該当記述を `[確定(命令)(negative)]` 撤回**: 「`0x57E8E3 fidiv [0xb06c50]` は depth をクリップ空間 z へ落とす」は、被除数が `0x57D7F0()` の戻り（aspect）であり成立しない。depth は `+0x58` に直接入る（`0x57E8C3`→`0x57E958`）。v735 の「`+0x58`=depth×-0.008」の部分は維持。"}
  - {target: 0x57E8DE, status: hypothesis, text: "- 被除数が slot でないこと: `0x57E8DE call 0x57D7F0` の直後に `fidiv`（間に `fld [slot]` 無し）→ 被除数は戻り値。`0x57E853` も同様（`0x57E84E call 0x57D7A0` 直後）。"}
  - {target: 0x5c, status: hypothesis, text: "- depth 経路が `+0x5c` に混ざらないこと: `+0x5c` は `0x57E940 fstp`→`0x57E95B` の z 系列のみで、depth の `fstp`（`0x57E8C3`）は `+0x58` のスロットへ流れる。"}
  - {target: 0x57E8B2, status: hypothesis, text: "- 第 1 fidiv の dead: `0x57E8B2`/`0x57E8C3` が同一スロット `[esp+0x30]` へ連続 store、間に読なし。"}
  - {target: 0xb06c4c, status: hypothesis, text: "- 第 1 の fidiv(÷[0xb06c4c]) 系列の出力が `[esp+0x20]` 経由で生存するか（`0x57E8DA` で上書きされるため dead の見込み）。"}
  - {target: 0x57D7A0, status: hypothesis, text: "- `0x57D7A0`/`0x57D7F0` の戻り（aspect）の最終的な用途。"}
  - {target: 0x54, status: hypothesis, text: "- `+0x54/58/5c` の全 writer の全体列挙（offset が汎用のため、対象オブジェクトのデータフロー限定が必要）。"}
  - {target: 0x58, status: hypothesis, text: "- v735: `+0x58`=depth×-0.008 は正、`0x57E8E3 fidiv` の depth 帰属は誤（本便で撤回）。"}
  - {target: 0x54, status: hypothesis, text: "- v738: `+0x54/58/5c`=translate x/y/z、fidiv は `+0x5c` 側 — 本便で裏付け・確定。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- 本便: `0x57E7C0` 全域実読（入力 `0x57E820`、fidiv `0x57E853`/`0x57E8E3`、store `0x57E956/958/95B`）。"}
  - {target: 0x58, status: hypothesis, text: "- **結論: depth は `+0x58`（y）に直接。`0x57E8E3 fidiv` は z 系列で depth 非介在。矛盾は v738 側に決着。**"}
値表: claims.tsv#41103-41152, targets.tsv

# v744 — `0x57E7C0` の fidiv 帰属の決着（v735 vs v738 の矛盾）

- 対象: `0x57E7C0`（`0x57E7C0..0x57EA19`）の `+0x54/58/5c` 三成分の書込みと fidiv 系列。
- 手段: `objdump_text.txt` 実読（`0x57E7C0` 全域）。
- 判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 0. 入力スナップショット（`0x57E820`〜`0x57E83B`）

```
57e820: edi = [esi+0x1c]        ; node
57e827: eax = [edi+0x24]        ; 対象オブジェクト
57e82a: edx = [eax+0x54]        ; x
57e82d: ecx = [eax+0x58]        ; y
57e830: [esp+0x2c] = edx        ; x を退避
57e834: edx = [eax+0x5c]        ; z
57e837: [esp+0x30] = ecx        ; y を退避
57e83b: [esp+0x34] = edx        ; z を退避
```

- `+0x54/58/5c` は **既存の translate 3 成分**（x/y/z）で、`[esp+0x2c/0x30/0x34]` に写される。`[確定(命令)]`

### 1. fidiv の被除数（`0x57E84E`〜`0x57E8E3`）

- **第 1 の `0x57E853 fidiv [0xb06c4c]`**（÷ viewport 幅）の被除数 = **`0x57E84E call 0x57D7A0` の戻り（st0、レジスタ）**。直前に `fstp [esp+0x18]` があるが、これは別値（`0x57E844 fsub [0xa3d0c0]` の結果）で、`0x57E84E` の後に `fld` していない。`[確定(命令)]`
- **第 2 の `0x57E8E3 fidiv [0xb06c50]`**（÷ viewport 高）の被除数 = **直直前 `0x57E8DE call 0x57D7F0` の戻り（st0、レジスタ）**。`[確定(命令)]`
- → **どちらの fidiv の被除数も「ヘルパ戻り（レジスタ）」であり、`+0x58` スロットでも `+0x5c` スロットでも無い**。`[確定(命令)]`

### 2. 除算結果の格納先

- **第 2 の fidiv（÷H）**: `0x57E8E3` → `0x57E8E9 fimul [esp+0x14]` → `0x57E8ED fsubr [esp+0x20]`（=[esp+0x34]=z）→ `0x57E940 fstp [esp+0x34]` → **`0x57E95B mov DWORD PTR [eax+8],edi`（= `+0x5c`）**。`[確定(命令)]`
- **第 1 の fidiv（÷W）**: `0x57E8B2 fstp [esp+0x30]` に書いた後、**`0x57E8C3 fstp [esp+0x30]` が `depth×-0.008` で同じスロットを上書き**する。`[esp+0x30]` の読は `0x57E94B`（上書き後）のみ。→ 第 1 の fidiv 結果は **tile に出ない（dead）**。`[部分確定]`（[esp+0x20] 経由の生存は `0x57E8DA` で上書きされ、確認できず）

### 3. `+0x58` と `+0x5c` の書き手

`0x57E7C0` の store（`0x57E956`〜`0x57E95B`、`eax=[esi+0x1c]+0x24` の `+0x54` 起点）:
```
57e956: mov [eax],ecx       ; +0x54 ← [esp+0x2c] = x（入力そのまま）
57e958: mov [eax+4],edx     ; +0x58 ← [esp+0x30] = depth×-0.008
57e95b: mov [eax+8],edi     ; +0x5c ← [esp+0x34] = z 由来（aspect2 系列）
```

- **`+0x54`**: x（入力値のまま）。`[確定(命令)]`
- **`+0x58`**: **`GetFloat(0xFAB)`（depth）× `-0.008`**（`0x57E8B8 call 0x588BD0` → `0x57E8BD fmul [0xa68fd0]` → `0x57E8C3 fstp` → `0x57E958`）。**depth 由来は `+0x58` のみ**。`[確定(命令)]`
- **`+0x5c`**: z（入力）から **fidiv÷H 系列**を引いた値（`0x57E8ED fsubr` → `0x57E95B`）。座標由来。`[確定(命令)]`
- → **depth 由来 = `+0x58` / 座標由来 = `+0x5c`**（書き手で切れる）。`[確定(命令)]`
- render 側（`0x592390`）も同型: `0x592755`=`+0x54`←`0xFAD`(x)、`0x592764`=`+0x58`←depth×-0.008、`0x59276F`=`+0x5c`←`fchs(0xFAC)`(-y)。`[確定(命令)]`（v739）

### 4. 読み手 / AttachChild の実引数順

- `0x59277D call [edx+0x84]`（= `0x70AF00` = **NiNode::AttachChild(NiAVObject*, bool)**、v738）。AttachChild は子の world transform を読むので、**translate 3 成分を直接引数で取らない**。`[確定(命令)]`
- 3 成分の並びは **`+0x54=x / +0x58=y / +0x5c=z`**（NiTransform translate、E の `0x708450`→`0x718A50`→`0x70FD10` 閉合）。**depth は y（`+0x58`）**。`[確定(命令)]`

### 5. 描画順への寄与

- depth（`0xFAB`）は **`+0x58` = translate.y** に入る。これは **NiAVObject の local transform の y 成分**で、D3D の clip z ではない。`[部分確定]`
- `0x57E8E3 fidiv` 系列は **`+0x5c`（z）**の側で、**depth は介在しない**。`[確定(命令)]`
- → **depth が描画順（z バッファ／ソートキー）に直接寄与する証拠は無い**。描画順は幾何 z（`+0x5c`）由来。v738 の「z バッファ寄与／ソートキー否定」を維持。`[部分確定]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 fidiv[0xb06c50] の被除数 | **`0x57D7F0()` の戻り（レジスタ）**。slot ではない | `[確定(命令)]` |
| 2 除算結果の格納先 | **`+0x5c`**（`0x57E940`→`0x57E95B`）。第 1 の fidiv(÷W) 結果は `[esp+0x30]` 上書きで tile 非出力 | `[確定(命令)]` |
| 3 `+0x58`/`+0x5c` の書き手 | `+0x54`←x / **`+0x58`←depth×-0.008（depth 由来）** / `+0x5c`←z 由来（fidiv÷H 系列）。render も同型 | `[確定(命令)]` |
| 4 実引数順 | `+0x54=x / +0x58=y / +0x5c=z`（NiTransform）。AttachChild は translate を直接取らない | `[確定(命令)]` |
| 5 描画順 | depth は `+0x58`（y）で、**描画順への直接寄与の証拠なし**。描画順は幾何 z | `[部分確定]` |
| 6 どちらが正しいか | **v738 が正しく、v735 の「fidiv は depth をクリップ z へ落とす」は誤り。両立しない** | `[確定(命令)]` |

- **v735 の該当記述を `[確定(命令)(negative)]` 撤回**: 「`0x57E8E3 fidiv [0xb06c50]` は depth をクリップ空間 z へ落とす」は、被除数が `0x57D7F0()` の戻り（aspect）であり成立しない。depth は `+0x58` に直接入る（`0x57E8C3`→`0x57E958`）。v735 の「`+0x58`=depth×-0.008」の部分は維持。

---

## 陰性対照

- 被除数が slot でないこと: `0x57E8DE call 0x57D7F0` の直後に `fidiv`（間に `fld [slot]` 無し）→ 被除数は戻り値。`0x57E853` も同様（`0x57E84E call 0x57D7A0` 直後）。
- depth 経路が `+0x5c` に混ざらないこと: `+0x5c` は `0x57E940 fstp`→`0x57E95B` の z 系列のみで、depth の `fstp`（`0x57E8C3`）は `+0x58` のスロットへ流れる。
- 第 1 fidiv の dead: `0x57E8B2`/`0x57E8C3` が同一スロット `[esp+0x30]` へ連続 store、間に読なし。

---

## 未確認

- 第 1 の fidiv(÷[0xb06c4c]) 系列の出力が `[esp+0x20]` 経由で生存するか（`0x57E8DA` で上書きされるため dead の見込み）。
- `0x57D7A0`/`0x57D7F0` の戻り（aspect）の最終的な用途。
- depth（y）が視線軸として間接的に clip z へ写るか（UI カメラの向き）。
- `+0x54/58/5c` の全 writer の全体列挙（offset が汎用のため、対象オブジェクトのデータフロー限定が必要）。

---

## 来歴

- v735: `+0x58`=depth×-0.008 は正、`0x57E8E3 fidiv` の depth 帰属は誤（本便で撤回）。
- v738: `+0x54/58/5c`=translate x/y/z、fidiv は `+0x5c` 側 — 本便で裏付け・確定。
- 本便: `0x57E7C0` 全域実読（入力 `0x57E820`、fidiv `0x57E853`/`0x57E8E3`、store `0x57E956/958/95B`）。
- **結論: depth は `+0x58`（y）に直接。`0x57E8E3 fidiv` は z 系列で depth 非介在。矛盾は v738 側に決着。**
