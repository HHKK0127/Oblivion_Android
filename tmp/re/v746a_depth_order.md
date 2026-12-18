id: v746a
title: v746 — `+0x5c` の供給元・描画順への depth 寄与・第 1 fidiv の生存・text_wrap 呼び出し元
claim: 判定語 [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0xFAB, 0x57E834, 0x57E8C3, 0x57E8DA, 0x57E7C0, 0x57E95B, 0x592390, 0x403190, 0x576670, 0x57E820, 0x57E853, 0x57E861
evidence: 確定(命令), 部分確定, 未確定
part: a
created: 2026-12-18
split: none
claims:
  - {target: 0x5c, status: hypothesis, text: "# v746 — `+0x5c` の供給元・描画順への depth 寄与・第 1 fidiv の生存・text_wrap 呼び出し元"}
  - {target: 0x57E7C0, status: hypothesis, text: "- 対象: `0x57E7C0`（`+0x5c` 供給）、`0x592390`（render の `+0x5c`）、第 1 `fidiv`、`text_wrap` 使用箇所。"}
  - {target: 0x5c, status: hypothesis, text: "### 1. `+0x5c` の供給元（`0x57E820`〜`0x57E95B`）"}
  - {target: 0x24, status: hypothesis, text: "57e827: eax = [edi+0x24]        ; 対象オブジェクト"}
  - {target: 0x5c, status: hypothesis, text: "57e834: edx = [eax+0x5c]        ; ★前回の z（自己値）"}
  - {target: 0x34, status: hypothesis, text: "57e83b: [esp+0x34] = edx        ; z_old"}
  - {target: 0x34, status: hypothesis, text: "57e8d6: fld [esp+0x34]          ; z_old"}
  - {target: 0x20, status: hypothesis, text: "57e8da: fstp [esp+0x20]         ; [esp+0x20] = z_old"}
  - {target: 0x57d7f0, status: hypothesis, text: "57e8de: call 0x57d7f0           ; aspect2"}
  - {target: 0xb06c50, status: hypothesis, text: "57e8e3: fidiv [0xb06c50]        ; ÷H"}
  - {target: 0x14, status: hypothesis, text: "57e8e9: fimul [esp+0x14]"}
  - {target: 0x20, status: hypothesis, text: "57e8ed: fsubr [esp+0x20]        ; st0 = z_old − (aspect2/H × [esp+0x14])"}
  - {target: 0x34, status: hypothesis, text: "57e940: fstp [esp+0x34]         ; [esp+0x34] = 新 z"}
  - {target: 0x5c, status: hypothesis, text: "57e95b: mov [eax+8],edi         ; +0x5c ← 新 z"}
  - {target: 0x5c, status: hypothesis, text: "- **`+0x5c` の供給元 = 対象オブジェクト自身の前回 `+0x5c`**（`0x57E834`）に `−(aspect2 ÷ H × [esp+0x14])` を加えた **派生値（自己参照）**。`[確定(命令)]`"}
  - {target: 0x5c, status: hypothesis, text: "- → **layout の縦ベースラインと同一ではない**（入力は「前回の `+0x5c`」であって layout 値ではない）。`[確定(命令)]`"}
  - {target: 0x592390, status: hypothesis, text: "- render（`0x592390`）では `+0x5c` ← `fchs(0xFAC)`＝`−y`（`0x59276F`）で、こちらは trait から直接。→ 二経路で供給が異なる。`[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "- `+0x54=x（静的）/ +0x58=y（`GetFloat(0xFAB)×-0.008`=depth）/ +0x5c=z（自己参照派生）`。`[確定(命令)]`"}
  - {target: 0x58, status: hypothesis, text: "- depth（`+0x58`）は **大きさ `−0.008×depth`** の微小オフセット（例 depth=1 → −0.008）で、z バッファの深さキーとして不自然に小さい。`[部分確定]`"}
  - {target: 0x5c, status: hypothesis, text: "- `+0x5c` は「前回値 − aspect 項」で、layout 縦値そのものでも z バッファの深さキーでもない（自己更新の視差項）。`[部分確定]`"}
  - {target: 0xFAB, status: hypothesis, text: "- → **`depth`(0xFAB) が描画順（z バッファ／ソートキー）に寄与する証拠は無い**（別軸の視差オフセット）。**否定**。`[部分確定]`（UI カメラの向きは未読のため完全確定にしない）"}
  - {target: 0x57E853, status: hypothesis, text: "### 3. 第 1 `fidiv`（÷W、`0x57E853`）の出力生存"}
  - {target: 0xb06c4c, status: hypothesis, text: "57e853: fidiv [0xb06c4c]"}
  - {target: 0x8, status: hypothesis, text: "57e859: fimul [esp+0x8]"}
  - {target: 0x2c, status: hypothesis, text: "57e85d: fadd [esp+0x2c]"}
  - {target: 0x20, status: hypothesis, text: "57e861: fst [esp+0x20]          ; (1) [esp+0x20] へ"}
  - {target: 0x18, status: hypothesis, text: "... clamp（[esp+0x18] と比較）..."}
  - {target: 0xfab, status: hypothesis, text: "57e8ad: push 0xfab"}
  - {target: 0x30, status: hypothesis, text: "57e8b2: fstp [esp+0x30]         ; (2) [esp+0x30] へ"}
  - {target: 0x588bd0, status: hypothesis, text: "57e8b8: call 0x588bd0           ; GetFloat(0xFAB)"}
  - {target: 0xa68fd0, status: hypothesis, text: "57e8bd: fmul [esp+0xa68fd0]"}
  - {target: 0x30, status: hypothesis, text: "57e8c3: fstp [esp+0x30]         ; (3) ★[esp+0x30] を depth×-0.008 で上書き"}
  - {target: 0x20, status: hypothesis, text: "- `[esp+0x20]` は `0x57E8DA` で z_old に上書き。`[esp+0x30]` は `0x57E8C3` で上書き。両スロットとも第 1 fidiv の結果は**上書きされ、最終 store（`0x57E94B`/`0x57E958`）には残らない**。`[確定(命令)]`"}
  - {target: 0x20, status: hypothesis, text: "- `[esp+0x20]` の残る読は `0x57E896`/`0x57E926`（clamp の比較）のみ。→ 第 1 fidiv(÷W) の結果は **dead（tile 非出力）**。`[確定(命令)(negative)]`"}
  - {target: 0x5c, status: hypothesis, text: "| 1 `+0x5c` の供給元 | 対象自身の**前回 `+0x5c`** に `−(aspect2/H×[esp+0x14])` を加えた派生値。**layout ベースラインと別** | `[確定(命令)]` |"}
  - {target: 0x58, status: hypothesis, text: "| 2 depth の順序寄与 | **否定**（`+0x58` は微小視差、z バッファキーではない見込み） | `[部分確定]` |"}
  - {target: 0x30, status: hypothesis, text: "| 3 第 1 fidiv の生存 | **[esp+0x30]/[esp+0x20] 上書きで dead**（tile 非出力） | `[確定(命令)(negative)]` |"}
  - {target: 0x5c, status: hypothesis, text: "- `+0x5c` が layout 値でないこと: 入力は `0x57E834 mov edx,[eax+0x5c]`（前回値）であり、`0x576670`（layout）の戻りではない。"}
  - {target: 0x58, status: hypothesis, text: "- depth の順序非寄与: `+0x58` の Δ は `−0.008×depth`。depth=1 で −0.008、depth=100 でも −0.8 と微小。z バッファの深さキーとしての寄与は数値的に不自然。"}
  - {target: 0x30, status: hypothesis, text: "- 第 1 fidiv dead: 同スロット（`[esp+0x30]`）への連続 store（`0x57E8B2`→`0x57E8C3`）、`[esp+0x20]` への連続 store（`0x57E861`→`0x57E8DA`）、間に read なし。"}
  - {target: 0x5c, status: hypothesis, text: "- `+0x5c` の自己参照派生（前回値 − aspect 項）の振る舞い（視差/平滑化のどちらか）。"}
  - {target: 0x14, status: hypothesis, text: "- `[esp+0x14]`（`0x403190(2)`）と `[esp+0x8]` の意味。"}
  - {target: 0x54, status: hypothesis, text: "- v735/v738/v744（`+0x54/58/5c`=translate x/y/z、depth=`+0x58`、fidiv=`+0x5c` 側）。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- 本便: `0x57E7C0` の `+0x5c` 供給（`0x57E834`/`0x57E8DA`/`0x57E8ED`/`0x57E95B`）、第 1 fidiv の上書き（`0x57E8C3`）、`text_wrap` 呼び出し元。"}
値表: claims.tsv#41251-41294, targets.tsv

# v746 — `+0x5c` の供給元・描画順への depth 寄与・第 1 fidiv の生存・text_wrap 呼び出し元

- 対象: `0x57E7C0`（`+0x5c` 供給）、`0x592390`（render の `+0x5c`）、第 1 `fidiv`、`text_wrap` 使用箇所。
- 手段: `objdump_text.txt` 実読（zword 校正は別稿 `tmp/re/v746c_zword_calib.md`。callers は `partial` のため本稿は objdump 正）。
- 判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 1. `+0x5c` の供給元（`0x57E820`〜`0x57E95B`）

```
57e827: eax = [edi+0x24]        ; 対象オブジェクト
57e834: edx = [eax+0x5c]        ; ★前回の z（自己値）
57e83b: [esp+0x34] = edx        ; z_old
...
57e8d6: fld [esp+0x34]          ; z_old
57e8da: fstp [esp+0x20]         ; [esp+0x20] = z_old
57e8de: call 0x57d7f0           ; aspect2
57e8e3: fidiv [0xb06c50]        ; ÷H
57e8e9: fimul [esp+0x14]
57e8ed: fsubr [esp+0x20]        ; st0 = z_old − (aspect2/H × [esp+0x14])
57e940: fstp [esp+0x34]         ; [esp+0x34] = 新 z
57e95b: mov [eax+8],edi         ; +0x5c ← 新 z
```

- **`+0x5c` の供給元 = 対象オブジェクト自身の前回 `+0x5c`**（`0x57E834`）に `−(aspect2 ÷ H × [esp+0x14])` を加えた **派生値（自己参照）**。`[確定(命令)]`
- → **layout の縦ベースラインと同一ではない**（入力は「前回の `+0x5c`」であって layout 値ではない）。`[確定(命令)]`
- render（`0x592390`）では `+0x5c` ← `fchs(0xFAC)`＝`−y`（`0x59276F`）で、こちらは trait から直接。→ 二経路で供給が異なる。`[確定(命令)]`

### 2. 描画順への depth の寄与

- `+0x54=x（静的）/ +0x58=y（`GetFloat(0xFAB)×-0.008`=depth）/ +0x5c=z（自己参照派生）`。`[確定(命令)]`
- depth（`+0x58`）は **大きさ `−0.008×depth`** の微小オフセット（例 depth=1 → −0.008）で、z バッファの深さキーとして不自然に小さい。`[部分確定]`
- `+0x5c` は「前回値 − aspect 項」で、layout 縦値そのものでも z バッファの深さキーでもない（自己更新の視差項）。`[部分確定]`
- → **`depth`(0xFAB) が描画順（z バッファ／ソートキー）に寄与する証拠は無い**（別軸の視差オフセット）。**否定**。`[部分確定]`（UI カメラの向きは未読のため完全確定にしない）

### 3. 第 1 `fidiv`（÷W、`0x57E853`）の出力生存

```
57e853: fidiv [0xb06c4c]
57e859: fimul [esp+0x8]
57e85d: fadd [esp+0x2c]
57e861: fst [esp+0x20]          ; (1) [esp+0x20] へ
... clamp（[esp+0x18] と比較）...
57e8ad: push 0xfab
57e8b2: fstp [esp+0x30]         ; (2) [esp+0x30] へ
57e8b8: call 0x588bd0           ; GetFloat(0xFAB)
57e8bd: fmul [esp+0xa68fd0]
57e8c3: fstp [esp+0x30]         ; (3) ★[esp+0x30] を depth×-0.008 で上書き
```

- `[esp+0x20]` は `0x57E8DA` で z_old に上書き。`[esp+0x30]` は `0x57E8C3` で上書き。両スロットとも第 1 fidiv の結果は**上書きされ、最終 store（`0x57E94B`/`0x57E958`）には残らない**。`[確定(命令)]`
- `[esp+0x20]` の残る読は `0x57E896`/`0x57E926`（clamp の比較）のみ。→ 第 1 fidiv(÷W) の結果は **dead（tile 非出力）**。`[確定(命令)(negative)]`

### 4. `text_wrap` の呼び出し元（全件）

- `text_wrap::wrapText`: **`subtitle_system.cpp:60`**。
- `text_wrap::appendWrappedParagraph`: **`ui_message_box.cpp:172`**。
- （`ui_book_reader.cpp:48` の `wrapText` は**同名の別関数**＝文字数ベース。`text_wrap.h` を include しない。）
- → `text_wrap` の実呼び出し元は **2 箇所**（`subtitle_system` / `ui_message_box`）。`menu_text_component` は呼ばない（D6 の裏取り）。`[確定(コード)]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 `+0x5c` の供給元 | 対象自身の**前回 `+0x5c`** に `−(aspect2/H×[esp+0x14])` を加えた派生値。**layout ベースラインと別** | `[確定(命令)]` |
| 2 depth の順序寄与 | **否定**（`+0x58` は微小視差、z バッファキーではない見込み） | `[部分確定]` |
| 3 第 1 fidiv の生存 | **[esp+0x30]/[esp+0x20] 上書きで dead**（tile 非出力） | `[確定(命令)(negative)]` |
| 4 `text_wrap` 呼び出し元 | **`subtitle_system.cpp:60` / `ui_message_box.cpp:172`**（+ `ui_book_reader` の同名別関数） | `[確定(コード)]` |

---

## 陰性対照

- `+0x5c` が layout 値でないこと: 入力は `0x57E834 mov edx,[eax+0x5c]`（前回値）であり、`0x576670`（layout）の戻りではない。
- depth の順序非寄与: `+0x58` の Δ は `−0.008×depth`。depth=1 で −0.008、depth=100 でも −0.8 と微小。z バッファの深さキーとしての寄与は数値的に不自然。
- 第 1 fidiv dead: 同スロット（`[esp+0x30]`）への連続 store（`0x57E8B2`→`0x57E8C3`）、`[esp+0x20]` への連続 store（`0x57E861`→`0x57E8DA`）、間に read なし。

---

## 未確認

- UI カメラの投影（near/far）と向き。これが確定すれば「z バッファ順 = どの軸順」が言い切れる。
- `+0x5c` の自己参照派生（前回値 − aspect 項）の振る舞い（視差/平滑化のどちらか）。
- `[esp+0x14]`（`0x403190(2)`）と `[esp+0x8]` の意味。

---

## 来歴

- v735/v738/v744（`+0x54/58/5c`=translate x/y/z、depth=`+0x58`、fidiv=`+0x5c` 側）。
- 本便: `0x57E7C0` の `+0x5c` 供給（`0x57E834`/`0x57E8DA`/`0x57E8ED`/`0x57E95B`）、第 1 fidiv の上書き（`0x57E8C3`）、`text_wrap` 呼び出し元。
- **結論: depth は描画順に寄与しない（別軸視差）。第 1 fidiv は dead。`text_wrap` 呼び出し元は 2 件。**
