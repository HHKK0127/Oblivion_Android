id: v736
title: v736 — 折返し分割の適用点と v679 接続（B-2）
claim: 各文字を eax = font+0x38 のグリフ表 +0x128 + char*0x38 で引き、[+0x30]+[+0x24] を f2i。ebx = 現在行幅。[確定(命令)]
status: confirmed
kind: 確定
targets: 0x576273, 0x57628a, 0xFD6, 0x576226, 0x57625E, 0x128, 0x401e60, 0x576019, 0x9828c0, 0x575C10, 0x575F5D, 0x575f6b
evidence: 確定(命令)
created: 2026-12-08
split: none
claims:
  - {target: 00575B40, status: hypothesis, text: "- 対象: `FUN_00575B40`（`0x575B40..0x576402`、`ret 8`）。呼び出し元 `0x576670` の `0x576724`。"}
  - {target: 0xFD4, status: hypothesis, text: "- 前提（確定済み）: v679（分割規則）／B-1b（ctor `+8=0xFD4(wrapwidth)` / `+0xc=0xFD5(wraplimit)` / `+0x14=0xFD6(wraplines)` / `+0x10=窓開始=0` / `+0x1c=0x0a`）／v735（`0xFD5` は `+0xc` の inout）。"}
  - {target: 0x575ED0, status: hypothesis, text: "### 1. ループ先頭と文字種の分岐（`0x575ED0`〜`0x576019`）"}
  - {target: 0x44, status: hypothesis, text: "575ed0: mov eax,[esp+0x44] ; mov ecx,[esp+0x54] ; mov al,[eax+ecx]  ; 原文 1 文字"}
  - {target: 0x5762c8, status: hypothesis, text: "575edb: test al,al ; je 0x5762c8                 ; NUL で終端"}
  - {target: 0xb, status: hypothesis, text: "575ee3: cmp al,0xb ; je 0x576273                 ; VT はスキップ"}
  - {target: 0x1c, status: hypothesis, text: "575eeb: mov edx,[esp+0x1c]                        ; params(ctor)"}
  - {target: 0x1c, status: hypothesis, text: "575eef: mov cl,[edx+0x1c]                          ; cl = 改行文字(=0x0a)"}
  - {target: 0x575f6b, status: hypothesis, text: "575ef2: cmp al,cl ; jne 0x575f6b                   ; 改行でなければ次へ"}
  - {target: 0x1c, status: hypothesis, text: "- 改行文字は **ctor `+0x1c`（=0x0a）**。`0x0b`(VT) は `0x576273` へ。"}
  - {target: 0x575edb, status: hypothesis, text: "- 生バイト: `0x575edb 84 c0` / `0x575ee3 3c 0b` / `0x575eef 8a 4a 1c` / `0x575ef2 3a c1`。"}
  - {target: 0x575FB3, status: hypothesis, text: "### 2. 字幅の積算（`0x575FB3`〜`0x575FDF`）"}
  - {target: 0x128, status: hypothesis, text: "575fcd: lea eax,[eax+edx+0x128]         ; edx = [font+0x38]（グリフ表）"}
  - {target: 0x30, status: hypothesis, text: "575fd4: fld [eax+0x30] ; fadd [eax+0x24]"}
  - {target: 0x9828c0, status: hypothesis, text: "575fda: call 0x9828c0                    ; f2i"}
  - {target: 0x38, status: hypothesis, text: "- 各文字を `eax = font+0x38` のグリフ表 `+0x128 + char*0x38` で引き、`[+0x30]+[+0x24]` を `f2i`。`ebx` = 現在行幅。`[確定(命令)]`"}
  - {target: 0x20, status: hypothesis, text: "### 3. 改行候補（空白 `0x20` とソフトハイフン `~ 0x7E`）"}
  - {target: 0x12, status: hypothesis, text: "575fe1: cmp byte [esp+0x12],0x20 ; jne 0x575ffb"}
  - {target: 0x4c, status: hypothesis, text: "575fe8: mov ecx,ebx ; sub ecx,eax ; mov [esp+0x4c],ecx   ; 空白前の幅"}
  - {target: 0x58, status: hypothesis, text: "575ff0: mov [esp+0x58],ebx                                ; 空白後の幅"}
  - {target: 0x13, status: hypothesis, text: "575ff4: mov byte [esp+0x13],0                              ; ハイフンフラグ OFF"}
  - {target: 0x12, status: hypothesis, text: "575ffb: cmp byte [esp+0x12],0x7e ; jne 0x576015"}
  - {target: 0x4c, status: hypothesis, text: "576002: mov [esp+0x4c],ebx"}
  - {target: 0x58, status: hypothesis, text: "576006: mov [esp+0x58],ebx"}
  - {target: 0x13, status: hypothesis, text: "57600a: mov byte [esp+0x13],1                              ; ハイフンフラグ ON"}
  - {target: 0x3c, status: hypothesis, text: "576011: mov [esp+0x3c],esi                                 ; 候補位置=出力長"}
  - {target: 0x20, status: hypothesis, text: "- 候補は **空白 `0x20` と `~ 0x7E` の 2 種のみ**。位置は後勝ち（`0x576011` で毎回上書き）。`[確定(命令)]`"}
  - {target: 0x576015, status: hypothesis, text: "### 4. 閾値（`0x576015`〜`0x57601C`）"}
  - {target: 0x1c, status: hypothesis, text: "576015: mov eax,[esp+0x1c]      ; params"}
  - {target: 0x8, status: hypothesis, text: "576019: cmp ebx,[eax+0x8]       ; 行幅 vs ctor+8(=0xFD4 wrapwidth)"}
  - {target: 0x576226, status: hypothesis, text: "57601c: jle 0x576226            ; 幅 <= 上限 → 分割しない"}
  - {target: 0x576226, status: hypothesis, text: "- **`jle` 側（`0x576226`）= 分割しない経路**。`0x576226` で文字を出力し前進。fall-through = 分割経路。境界は排他（`>` で折る）。`[確定(命令)]`"}
  - {target: 0x576022, status: hypothesis, text: "### 5. 分割の 3 分岐（`0x576022`〜）"}
  - {target: 0x3c, status: hypothesis, text: "576022: mov eax,[esp+0x3c] ; test eax,eax ; je 0x57613f   ; 候補なし→文字分割"}
  - {target: 0x13, status: hypothesis, text: "57602e: cmp byte [esp+0x13],0 ; je 0x5760d9               ; 空白候補"}
  - {target: 0x576050, status: hypothesis, text: "576039: ... 0x576050 call 0x401e60 (realloc +4)"}
  - {target: 0x9854c0, status: hypothesis, text: "576068: call 0x9854c0          ; memmove: 候補位置から +2 シフト"}
  - {target: 0xa, status: hypothesis, text: "576075: mov byte [ebp+1],0xa   ; [cand+1] = '\\n'"}
  - {target: 0x2d, status: hypothesis, text: "576079: mov byte [ebp+0],0x2d  ; [cand]   = '-'"}
  - {target: 0x2c, status: hypothesis, text: "576088: add [esp+0x2c],eax     ; 行数 += 2 (eax=2)"}
  - {target: 0x5760e7, status: hypothesis, text: "5760d9: cmp eax,esi ; jne 0x5760e7"}
  - {target: 0x12, status: hypothesis, text: "5760dd: ... [esp+0x12]=改行      ; 候補が末尾なら次文字を改行に"}
  - {target: 0x33, status: hypothesis, text: "5760e7: mov cl,[esp+0x33] ; mov [edi+eax],cl  ; それ以外: 空白位置を改行で置換"}
  - {target: 0x2c, status: hypothesis, text: "576129: add [esp+0x2c],1        ; 行数 += 1"}
  - {target: 0x58, status: hypothesis, text: "57612e: sub ebx,[esp+0x58]      ; 行幅を空白後幅へ"}
  - {target: 0x3c, status: hypothesis, text: "576132: mov [esp+0x3c],0"}
  - {target: 0xa, status: hypothesis, text: "576176: mov byte [esi+edi],0xa    ; 現在位置に '\\n'"}
  - {target: 0x2d, status: hypothesis, text: "57617a: mov byte [esi+edi-1],0x2d ; 直前文字を '-'"}
  - {target: 0x2c, status: hypothesis, text: "5761db: add [esp+0x2c],1          ; 行数 += 1"}
  - {target: 0x576075, status: hypothesis, text: "- `~` 候補 = **`\"-\\n\"` を候補位置へ 2 バイト挿入**（`0x576075/79`）。`[確定(命令)]`"}
  - {target: 0x5760e7, status: hypothesis, text: "- 空白候補 = **空白位置を改行文字で置換**（`0x5760e7`、挿入なし）。`[確定(命令)]`"}
  - {target: 0x576176, status: hypothesis, text: "- 候補なし = **現在位置に `-`＋`\\n` を置く文字分割**（`0x576176/7a`、はみ出さない）。`[確定(命令)]`"}
  - {target: 0x575EFA, status: hypothesis, text: "### 6. 明示改行の優先（`0x575EFA`〜`0x575F66`）"}
  - {target: 0x20, status: hypothesis, text: "575eff: add [esp+0x20],eax"}
  - {target: 0x18, status: hypothesis, text: "575f03: add [esp+0x18],eax"}
  - {target: 0x2c, status: hypothesis, text: "575f5d: add [esp+0x2c],1       ; 行数 += 1"}
  - {target: 0x3c, status: hypothesis, text: "575f62: mov [esp+0x3c],ebx     ; 候補クリア"}
  - {target: 0x576019, status: hypothesis, text: "- 改行文字は **幅判定（`0x576019`）より前**に処理され、そのまま出力・行数 +1。`[確定(命令)]`"}
  - {target: 0x57625E, status: hypothesis, text: "### 7. 行カウンタと split 停止（`0x57625E`）"}
  - {target: 0x2c, status: hypothesis, text: "- 行カウンタ `[esp+0x2c]` の増加点: `0x575F5D`（明示改行, +1）/ `0x576088`（`~`, +2）/ `0x576129`（空白, +1）/ `0x5761DB`（文字分割, +1）。`[確定(命令)]`"}
  - {target: 0x5c, status: hypothesis, text: "57625e: cmp [esp+0x5c],0 ; jle 0x576273      ; 上限 <= 0 なら無視"}
  - {target: 0x5c, status: hypothesis, text: "576265: mov edx,[esp+0x5c]"}
  - {target: 0x2c, status: hypothesis, text: "576269: cmp [esp+0x2c],edx ; jle 0x576273    ; 行数 <= 上限 なら継続"}
  - {target: 0x57628a, status: hypothesis, text: "57626f: test esi,esi ; ja 0x57628a           ; 行数 > 上限 かつ 出力あり → 停止"}
  - {target: 0x5c, status: hypothesis, text: "- `[esp+0x5c]@0x57625E` の絶対 slot = **E−1160**。この slot は `0x575C10` が `[ctor+0x14]`（=0xFD6 wraplines）を格納した slot と同一（`v679_02.txt`: `0x575c10 [esp+0x64]=E−1160 W` と `0x57625e [esp+0x5c]=E−1160 W`）。`[確定(命令)]`"}
  - {target: 0x14, status: hypothesis, text: "- → **分割器は行数 > `+0x14`(0xFD6 wraplines) で停止する**（`0x57628A` へ）。`0x57628A` は現在行を直前の改行まで逆走査して trim（`0x5762A0 sub esi,1` / `0x5762A3 cmp [esi+edi],改行`）。`[確定(命令)]`"}
  - {target: 0x10, status: hypothesis, text: "- 窓 `[+0x10,+0x14)` のコピー段は別に存在（`0x5762E5 cmp ecx,[edx+0x10]` / `0x5762EA cmp ecx,[edx+0x14]`）。ただし `0x5762D1 cmp [ecx+0x10],0; je 0x576312` で `+0x10==0` なら窓ループ自体を skip（render は arg4=0）。`[確定(命令)]`"}
  - {target: 0x09, status: hypothesis, text: "### 8. タブ `0x09`（`0x575F6B`〜`0x575F85`）"}
  - {target: 0x575f8a, status: hypothesis, text: "575f6b: cmp al,9 ; jne 0x575f8a"}
  - {target: 0x1b4e81b5, status: hypothesis, text: "575f6f: mov eax,0x1b4e81b5 ; imul ebx ; sar edx,3"}
  - {target: 0x4b, status: hypothesis, text: "575f7e: lea ebx,[edx+eax+1] ; imul ebx,ebx,0x4b   ; ebx = (ebx/75 + 1)*75"}
  - {target: 0x576273, status: hypothesis, text: "575f85: jmp 0x576273                              ; 改行候補を更新せず次へ"}
  - {target: 0x3c, status: hypothesis, text: "- タブは **次の 75px タブストップへ進めるだけ**で、改行候補（`[esp+0x3c]`）を更新しない。`[確定(命令)]`"}
  - {target: 0x576226, status: hypothesis, text: "### 9. `~` の非表示（`0x576226`）"}
  - {target: 0x12, status: hypothesis, text: "576226: mov al,[esp+0x12] ; cmp al,0x7e ; je 0x576246  ; ~ は書き込みも送りも飛ばす"}
  - {target: 0xb02020, status: hypothesis, text: "- 出力バッファ: ヒープ `0xb02020` を `0x401e60` で realloc。base=`edi`、容量=`[esp+0x34]`、長さ=`esi`。拡張点は `0x575F1F` / `0x576050` / `0x576154` / `0x57624C`。`[確定(命令)]`"}
  - {target: 0x575FD4, status: hypothesis, text: "- 送り幅: `0x575FD4 fld [eax+0x30]; 0x575FD7 fadd [eax+0x24]; 0x575FDA call 0x9828c0`。`eax = [font+0x38] + 0x128 + char*0x38`。`0x9828c0` = double→int 切り捨て。**C（depth）とは無関係**。`[確定(命令)]`"}
  - {target: 0x576019, status: hypothesis, text: "| 1. `jle` 両側 | `0x576019 cmp ebx,[eax+8]; 0x57601C jle 0x576226`。`jle` 側=`0x576226`＝**分割しない（文字を出力して前進）**。fall-through（幅 > 上限）＝**分割**（`0x576022` で 3 分岐） | `[確定(命令)]` |"}
  - {target: 0x20, status: hypothesis, text: "| 2. 改行挿入位置と区切り集合 | 候補={空白 `0x20`, `~ 0x7E`}。空白=**空白位置を改行文字で置換**（`0x5760E7`）。`~`=**候補位置へ `\"-\\n\"` を挿入**（`0x576075/79`）。タブ `0x09` はタブストップで候補外（`0x576273` へ、`[esp+0x3c]` 不更新） | `[確定(命令)]` |"}
  - {target: 0x57613F, status: hypothesis, text: "| 3. 語が 1 行に収まらない | 候補なしで幅超過 → `0x57613F` 経路。`0x576176 [esi+edi]=0x0a` / `0x57617a [esi+edi-1]=0x2d` で **現在位置に `-`＋`\\n` を置く文字分割**。はみ出し許容せず打ち切りもしない | `[確定(命令)]` |"}
  - {target: 0x1c, status: hypothesis, text: "| 4. 明示改行 `\\n` の優先 | 改行文字（ctor+0x1c=0x0a）は `0x575EFA` で**幅判定より先**に処理。`0x575F07` で出力・`0x575F5D` で行数+1・候補クリア | `[確定(命令)]` |"}
  - {target: 0x575F5D, status: hypothesis, text: "| 5. 行カウンタと wraplines | 増加点=`0x575F5D`/`0x576088`/`0x576129`/`0x5761DB`。**分割器は `+0x14`(0xFD6) で停止する**（`0x57625E`〜`0x576271`、slot E−1160、停止時 `0x57628A` で直前改行まで trim）。「分割器は wraplines で止まらない」は **否定**。コピー窓 `[+0x10,+0x14)` は別機構（`0x5762D1` で `+0x10==0` skip） | `[確定(命令)]` |"}
  - {target: 0x14, status: hypothesis, text: "| 6. v679 接続 | v679 §1（候補=空白/`~`、位置後勝ち）・§2（語中文字分割＋`-`）・§4（行数上限 `params+0x14`）・§5（タブ75px・改行文字=+0x1c・VT skip・`~` 非表示）に一致。適用点は `0x576019`（閾値）＋`0x576022`（分岐） | `[確定(命令)]` |"}
  - {target: 0x401e60, status: hypothesis, text: "| 7. 格納先/送り幅 | バッファ=`0x401e60` realloc（`0xb02020`、base `edi`）。送り幅=`0x9828c0`(f2i) of グリフ表 `[font+0x38]+0x128+char*0x38` の `+0x30/+0x24`。C(depth) と別 | `[確定(命令)]` |"}
  - {target: 0x20, status: hypothesis, text: "- **分割位置**: 空白 `0x20` と `~ 0x7E` を候補にし、`幅 > wrapwidth(0xFD4)` で最後の候補に折る。空白は改行文字で置換、`~` は `\"-\\n\"` 挿入（`~` 自体は非表示）。"}
  - {target: 0xFD6, status: hypothesis, text: "- **明示改行優先**: 改行文字（`\\n`）は幅判定より先に処理し、行数 +1。**加えて行数 > wraplines(0xFD6) で分割器自体が停止する**ため、port も「無制限分割＋コピー窓」ではなく「wraplines で分割停止」を含める。"}
  - {target: 0x57625E, status: hypothesis, text: "- **Q5 が「コピー時のみ」でないこと**: 分割ループの尾 `0x57625E` に `cmp [esp+0x5c],0` / `cmp [esp+0x2c],edx` / `ja 0x57628a` が存在し、停止は **splitter ループ内**。コピー窓の `0x5762E5/0x5762EA` とは別アドレス・別機構。→ 「停止はコピー段だけ」は成立しない。"}
  - {target: 0x576162, status: hypothesis, text: "- **Q3 のはみ出しなし**: `0x576162..0x57617A` で `-`＋`\\n` を挿入し `0x576196` で出力長 +2、後続を `0x9854C0` でシフト。→ 語が長くても行幅を超えたままコピーしない。"}
  - {target: 0x575F6B, status: hypothesis, text: "- **Q2 の区切り限定**: タブ分岐 `0x575F6B` は `0x576273` へ行き `[esp+0x3c]` を更新しない。→ タブは改行候補にならない（空白/`~` のみという判定の裏取り）。"}
  - {target: 0x57628A, status: hypothesis, text: "- `0x57628A` の trim 終端条件（`0x5762A0` 逆走査が「直前改行の直後」で止まるか、改行自体を含むか）。"}
  - {target: 0x14, status: hypothesis, text: "- `+0x14` の実値が render の `0xFD6` と一致すること（B-1b で値渡しは確定済みだが、render が実際に渡す `0xFD6` の数値は B-3 域）。"}
  - {target: 0x9854C0, status: hypothesis, text: "- `0x9854C0` の厳密な引数順（`push edx; push ebp; push eax` → memmove の dst/src/len 対応）。"}
  - {target: 0x401E60, status: hypothesis, text: "- `0x401E60` の realloc 契約（第 2 引数がバイト数か）。"}
  - {target: 0x14, status: hypothesis, text: "- v679 `tmp/re/v679_wrap_rules.md` §1/§2/§4/§5（分割規則・行数上限 `params+0x14`・タブ・VT・`~` 非表示）。"}
  - {target: 0xc, status: hypothesis, text: "- B-1b/B-1d `tmp/re/v721_text_draw_canon.md`（ctor `+8/+0xc/+0x14/+0x10`、`0xFD5` の clamp と inout）。"}
  - {target: 0x575ED0, status: hypothesis, text: "- 本便: `objdump_text.txt` 実読（`0x575ED0`〜`0x57628A`、`0x5762D1`〜`0x5762EA`）。slot は `out/v679_02.txt`（`0x575C10`/`0x57625E` = E−1160）で照合。"}
値表: claims.tsv#40483-40578, targets.tsv

# v736 — 折返し分割の適用点と v679 接続（B-2）

- 対象: `FUN_00575B40`（`0x575B40..0x576402`、`ret 8`）。呼び出し元 `0x576670` の `0x576724`。
- 前提（確定済み）: v679（分割規則）／B-1b（ctor `+8=0xFD4(wrapwidth)` / `+0xc=0xFD5(wraplimit)` / `+0x14=0xFD6(wraplines)` / `+0x10=窓開始=0` / `+0x1c=0x0a`）／v735（`0xFD5` は `+0xc` の inout）。
- 手段: `/mnt/d/re/objdump_text.txt` 実読、`/mnt/d/re/out/v679_02.txt`（esp 記号追跡の絶対 slot）。md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。
- 本便は B-2 のみ。B-3（停止/trim の窓）には踏み込まない。

---

## 事実

### 1. ループ先頭と文字種の分岐（`0x575ED0`〜`0x576019`）

```
575ed0: mov eax,[esp+0x44] ; mov ecx,[esp+0x54] ; mov al,[eax+ecx]  ; 原文 1 文字
575edb: test al,al ; je 0x5762c8                 ; NUL で終端
575ee3: cmp al,0xb ; je 0x576273                 ; VT はスキップ
575eeb: mov edx,[esp+0x1c]                        ; params(ctor)
575eef: mov cl,[edx+0x1c]                          ; cl = 改行文字(=0x0a)
575ef2: cmp al,cl ; jne 0x575f6b                   ; 改行でなければ次へ
```

- 改行文字は **ctor `+0x1c`（=0x0a）**。`0x0b`(VT) は `0x576273` へ。
- 生バイト: `0x575edb 84 c0` / `0x575ee3 3c 0b` / `0x575eef 8a 4a 1c` / `0x575ef2 3a c1`。

### 2. 字幅の積算（`0x575FB3`〜`0x575FDF`）

```
575fb3: lea eax,[ecx*8] ; sub eax,ecx   ; eax = char*7
575fcd: lea eax,[eax+edx+0x128]         ; edx = [font+0x38]（グリフ表）
575fd4: fld [eax+0x30] ; fadd [eax+0x24]
575fda: call 0x9828c0                    ; f2i
575fdf: add ebx,eax                       ; 行幅 ebx += 字幅
```

- 各文字を `eax = font+0x38` のグリフ表 `+0x128 + char*0x38` で引き、`[+0x30]+[+0x24]` を `f2i`。`ebx` = 現在行幅。`[確定(命令)]`

### 3. 改行候補（空白 `0x20` とソフトハイフン `~ 0x7E`）

```
575fe1: cmp byte [esp+0x12],0x20 ; jne 0x575ffb
575fe8: mov ecx,ebx ; sub ecx,eax ; mov [esp+0x4c],ecx   ; 空白前の幅
575ff0: mov [esp+0x58],ebx                                ; 空白後の幅
575ff4: mov byte [esp+0x13],0                              ; ハイフンフラグ OFF
575ffb: cmp byte [esp+0x12],0x7e ; jne 0x576015
576002: mov [esp+0x4c],ebx
576006: mov [esp+0x58],ebx
57600a: mov byte [esp+0x13],1                              ; ハイフンフラグ ON
57600f: sub ebx,eax                                        ; ~ の幅を戻す
576011: mov [esp+0x3c],esi                                 ; 候補位置=出力長
```

- 候補は **空白 `0x20` と `~ 0x7E` の 2 種のみ**。位置は後勝ち（`0x576011` で毎回上書き）。`[確定(命令)]`

### 4. 閾値（`0x576015`〜`0x57601C`）

```
576015: mov eax,[esp+0x1c]      ; params
576019: cmp ebx,[eax+0x8]       ; 行幅 vs ctor+8(=0xFD4 wrapwidth)
57601c: jle 0x576226            ; 幅 <= 上限 → 分割しない
```

- **`jle` 側（`0x576226`）= 分割しない経路**。`0x576226` で文字を出力し前進。fall-through = 分割経路。境界は排他（`>` で折る）。`[確定(命令)]`

### 5. 分割の 3 分岐（`0x576022`〜）

```
576022: mov eax,[esp+0x3c] ; test eax,eax ; je 0x57613f   ; 候補なし→文字分割
57602e: cmp byte [esp+0x13],0 ; je 0x5760d9               ; 空白候補
;; ~ 候補:
576039: ... 0x576050 call 0x401e60 (realloc +4)
576068: call 0x9854c0          ; memmove: 候補位置から +2 シフト
576075: mov byte [ebp+1],0xa   ; [cand+1] = '\n'
576079: mov byte [ebp+0],0x2d  ; [cand]   = '-'
576088: add [esp+0x2c],eax     ; 行数 += 2 (eax=2)
57609b: add esi,eax            ; 出力長 += 2
```

```
5760d9: cmp eax,esi ; jne 0x5760e7
5760dd: ... [esp+0x12]=改行      ; 候補が末尾なら次文字を改行に
5760e7: mov cl,[esp+0x33] ; mov [edi+eax],cl  ; それ以外: 空白位置を改行で置換
576129: add [esp+0x2c],1        ; 行数 += 1
57612e: sub ebx,[esp+0x58]      ; 行幅を空白後幅へ
576132: mov [esp+0x3c],0
```

```
57613f: ... (必要なら realloc)
576176: mov byte [esi+edi],0xa    ; 現在位置に '\n'
57617a: mov byte [esi+edi-1],0x2d ; 直前文字を '-'
5761db: add [esp+0x2c],1          ; 行数 += 1
```

- `~` 候補 = **`"-\n"` を候補位置へ 2 バイト挿入**（`0x576075/79`）。`[確定(命令)]`
- 空白候補 = **空白位置を改行文字で置換**（`0x5760e7`、挿入なし）。`[確定(命令)]`
- 候補なし = **現在位置に `-`＋`\n` を置く文字分割**（`0x576176/7a`、はみ出さない）。`[確定(命令)]`

### 6. 明示改行の優先（`0x575EFA`〜`0x575F66`）

```
575efa: mov eax,1
575eff: add [esp+0x20],eax
575f03: add [esp+0x18],eax
575f07: mov [esi+edi],cl      ; 改行文字をそのまま出力
575f0a: add esi,eax
...
575f5d: add [esp+0x2c],1       ; 行数 += 1
575f62: mov [esp+0x3c],ebx     ; 候補クリア
```

- 改行文字は **幅判定（`0x576019`）より前**に処理され、そのまま出力・行数 +1。`[確定(命令)]`

### 7. 行カウンタと split 停止（`0x57625E`）

- 行カウンタ `[esp+0x2c]` の増加点: `0x575F5D`（明示改行, +1）/ `0x576088`（`~`, +2）/ `0x576129`（空白, +1）/ `0x5761DB`（文字分割, +1）。`[確定(命令)]`
- ループ尾（各文字の後）:

```
57625e: cmp [esp+0x5c],0 ; jle 0x576273      ; 上限 <= 0 なら無視
576265: mov edx,[esp+0x5c]
576269: cmp [esp+0x2c],edx ; jle 0x576273    ; 行数 <= 上限 なら継続
57626f: test esi,esi ; ja 0x57628a           ; 行数 > 上限 かつ 出力あり → 停止
```

- `[esp+0x5c]@0x57625E` の絶対 slot = **E−1160**。この slot は `0x575C10` が `[ctor+0x14]`（=0xFD6 wraplines）を格納した slot と同一（`v679_02.txt`: `0x575c10 [esp+0x64]=E−1160 W` と `0x57625e [esp+0x5c]=E−1160 W`）。`[確定(命令)]`
- → **分割器は行数 > `+0x14`(0xFD6 wraplines) で停止する**（`0x57628A` へ）。`0x57628A` は現在行を直前の改行まで逆走査して trim（`0x5762A0 sub esi,1` / `0x5762A3 cmp [esi+edi],改行`）。`[確定(命令)]`
- 窓 `[+0x10,+0x14)` のコピー段は別に存在（`0x5762E5 cmp ecx,[edx+0x10]` / `0x5762EA cmp ecx,[edx+0x14]`）。ただし `0x5762D1 cmp [ecx+0x10],0; je 0x576312` で `+0x10==0` なら窓ループ自体を skip（render は arg4=0）。`[確定(命令)]`

### 8. タブ `0x09`（`0x575F6B`〜`0x575F85`）

```
575f6b: cmp al,9 ; jne 0x575f8a
575f6f: mov eax,0x1b4e81b5 ; imul ebx ; sar edx,3
575f7e: lea ebx,[edx+eax+1] ; imul ebx,ebx,0x4b   ; ebx = (ebx/75 + 1)*75
575f85: jmp 0x576273                              ; 改行候補を更新せず次へ
```

- タブは **次の 75px タブストップへ進めるだけ**で、改行候補（`[esp+0x3c]`）を更新しない。`[確定(命令)]`

### 9. `~` の非表示（`0x576226`）

```
576226: mov al,[esp+0x12] ; cmp al,0x7e ; je 0x576246  ; ~ は書き込みも送りも飛ばす
57622e: mov [esi+edi],al
```

- `~` は折らなかった場合も出力しない（ソフトハイフン専用）。`[確定(命令)]`

### 10. 分割結果の格納先と送り幅の供給元

- 出力バッファ: ヒープ `0xb02020` を `0x401e60` で realloc。base=`edi`、容量=`[esp+0x34]`、長さ=`esi`。拡張点は `0x575F1F` / `0x576050` / `0x576154` / `0x57624C`。`[確定(命令)]`
- 送り幅: `0x575FD4 fld [eax+0x30]; 0x575FD7 fadd [eax+0x24]; 0x575FDA call 0x9828c0`。`eax = [font+0x38] + 0x128 + char*0x38`。`0x9828c0` = double→int 切り捨て。**C（depth）とは無関係**。`[確定(命令)]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1. `jle` 両側 | `0x576019 cmp ebx,[eax+8]; 0x57601C jle 0x576226`。`jle` 側=`0x576226`＝**分割しない（文字を出力して前進）**。fall-through（幅 > 上限）＝**分割**（`0x576022` で 3 分岐） | `[確定(命令)]` |
| 2. 改行挿入位置と区切り集合 | 候補={空白 `0x20`, `~ 0x7E`}。空白=**空白位置を改行文字で置換**（`0x5760E7`）。`~`=**候補位置へ `"-\n"` を挿入**（`0x576075/79`）。タブ `0x09` はタブストップで候補外（`0x576273` へ、`[esp+0x3c]` 不更新） | `[確定(命令)]` |
| 3. 語が 1 行に収まらない | 候補なしで幅超過 → `0x57613F` 経路。`0x576176 [esi+edi]=0x0a` / `0x57617a [esi+edi-1]=0x2d` で **現在位置に `-`＋`\n` を置く文字分割**。はみ出し許容せず打ち切りもしない | `[確定(命令)]` |
| 4. 明示改行 `\n` の優先 | 改行文字（ctor+0x1c=0x0a）は `0x575EFA` で**幅判定より先**に処理。`0x575F07` で出力・`0x575F5D` で行数+1・候補クリア | `[確定(命令)]` |
| 5. 行カウンタと wraplines | 増加点=`0x575F5D`/`0x576088`/`0x576129`/`0x5761DB`。**分割器は `+0x14`(0xFD6) で停止する**（`0x57625E`〜`0x576271`、slot E−1160、停止時 `0x57628A` で直前改行まで trim）。「分割器は wraplines で止まらない」は **否定**。コピー窓 `[+0x10,+0x14)` は別機構（`0x5762D1` で `+0x10==0` skip） | `[確定(命令)]` |
| 6. v679 接続 | v679 §1（候補=空白/`~`、位置後勝ち）・§2（語中文字分割＋`-`）・§4（行数上限 `params+0x14`）・§5（タブ75px・改行文字=+0x1c・VT skip・`~` 非表示）に一致。適用点は `0x576019`（閾値）＋`0x576022`（分岐） | `[確定(命令)]` |
| 7. 格納先/送り幅 | バッファ=`0x401e60` realloc（`0xb02020`、base `edi`）。送り幅=`0x9828c0`(f2i) of グリフ表 `[font+0x38]+0x128+char*0x38` の `+0x30/+0x24`。C(depth) と別 | `[確定(命令)]` |

### port 要件（3 行）

- **分割位置**: 空白 `0x20` と `~ 0x7E` を候補にし、`幅 > wrapwidth(0xFD4)` で最後の候補に折る。空白は改行文字で置換、`~` は `"-\n"` 挿入（`~` 自体は非表示）。
- **はみ出し時**: 候補の無い幅超過は語中で文字分割し `-`＋改行を入れる（はみ出し許容しない）。
- **明示改行優先**: 改行文字（`\n`）は幅判定より先に処理し、行数 +1。**加えて行数 > wraplines(0xFD6) で分割器自体が停止する**ため、port も「無制限分割＋コピー窓」ではなく「wraplines で分割停止」を含める。

---

## 陰性対照

- **Q5 が「コピー時のみ」でないこと**: 分割ループの尾 `0x57625E` に `cmp [esp+0x5c],0` / `cmp [esp+0x2c],edx` / `ja 0x57628a` が存在し、停止は **splitter ループ内**。コピー窓の `0x5762E5/0x5762EA` とは別アドレス・別機構。→ 「停止はコピー段だけ」は成立しない。
- **Q3 のはみ出しなし**: `0x576162..0x57617A` で `-`＋`\n` を挿入し `0x576196` で出力長 +2、後続を `0x9854C0` でシフト。→ 語が長くても行幅を超えたままコピーしない。
- **Q2 の区切り限定**: タブ分岐 `0x575F6B` は `0x576273` へ行き `[esp+0x3c]` を更新しない。→ タブは改行候補にならない（空白/`~` のみという判定の裏取り）。

---

## 未確定

- `0x57628A` の trim 終端条件（`0x5762A0` 逆走査が「直前改行の直後」で止まるか、改行自体を含むか）。
- `+0x14` の実値が render の `0xFD6` と一致すること（B-1b で値渡しは確定済みだが、render が実際に渡す `0xFD6` の数値は B-3 域）。
- `0x9854C0` の厳密な引数順（`push edx; push ebp; push eax` → memmove の dst/src/len 対応）。
- `0x401E60` の realloc 契約（第 2 引数がバイト数か）。

---

## 来歴

- v679 `tmp/re/v679_wrap_rules.md` §1/§2/§4/§5（分割規則・行数上限 `params+0x14`・タブ・VT・`~` 非表示）。
- B-1b/B-1d `tmp/re/v721_text_draw_canon.md`（ctor `+8/+0xc/+0x14/+0x10`、`0xFD5` の clamp と inout）。
- 本便: `objdump_text.txt` 実読（`0x575ED0`〜`0x57628A`、`0x5762D1`〜`0x5762EA`）。slot は `out/v679_02.txt`（`0x575C10`/`0x57625E` = E−1160）で照合。
- **B-2 のみ。B-3（停止/trim の詳細）は次便。**
