id: v737
title: v737 — 停止と trim（B-3）＋ `0xFD5` escape の 2 点
claim: 0x576670 は戻り前に 0x576743 mov [esi],eax（esi=arg3）で **ctor+0xc を E−140 へ書き戻す**。[確定(命令)]
status: confirmed
kind: 確定
targets: 0xFD5, 0x5763CA, 0x5762C4, 0x57628a, 0x4C8, 0x575C10, 0x57625E, 0x576273, 0x5762a0, 0x576670, 0x576743, 0x575B40
evidence: 確定(命令), 部分確定
created: 2026-12-08
split: none
claims:
  - {target: 0xFD5, status: hypothesis, text: "# v737 — 停止と trim（B-3）＋ `0xFD5` escape の 2 点"}
  - {target: 00575B40, status: hypothesis, text: "- 対象: `FUN_00575B40` の停止経路 `0x57625E`〜`0x5762C4`、および `0xFD5`（ctor+0xc）。"}
  - {target: 0x5763CA, status: hypothesis, text: "- 前提（受理済み）: 実行順は `0x5763CA`（callee 内、`0x575B40`）→ `0x576740/0x576743`（戻り後）。`0x575B6D [esp+0x14]`(D=0x4DC)=E−0x4C8 と `0x57639F [esp+0x1c]`(D=0x4E4)=E−0x4C8 は同一 slot（=ctor）。「tail は ctor で死ぬ」は撤回。"}
  - {target: 0x575B40, status: hypothesis, text: "- 手段: `objdump_text.txt` 実読、`out/v679_02.txt`（0x575B40 の esp 追跡）、`out/v679_06.txt`（0x592390 の frame/argv 追跡）。md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。"}
  - {target: 0xFD5, status: hypothesis, text: "### A. `0xFD5` escape の 2 点（前便の追加要求）"}
  - {target: 0x8C, status: hypothesis, text: "**A-1. 呼び出し後に render ローカル `E−0x8C`（=E−140）は読まれるか**"}
  - {target: 00592417, status: hypothesis, text: "- `out/v679_06.txt`: `@00592417 E−140 = ftol(0xFD5)`、`arg3 @E−212 = &(E−140)`。→ arg3 は **render ローカル E−140** を指す。"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670` は戻り前に `0x576743 mov [esi],eax`（esi=arg3）で **ctor+0xc を E−140 へ書き戻す**。`[確定(命令)]`"}
  - {target: 0xFD5, status: hypothesis, text: "- render 側に `push 0xFD5; call 0x58CEB0`（SetFloat 0xFD5）は **無い**（v734: `push 0xFD5` は getter `0x5923FB` の 1 site のみ）。`[確定(命令)(negative)]`"}
  - {target: 0x592719, status: hypothesis, text: "- `0x592719` 以降の render 本体は layout 戻り `edi`・文字列 `esi`・node `[esi+0x24]` を使い、E−140 を読む命令は見当たらない。`v679_06.txt` の「every frame store」でも E−140 の再 store は無い。→ **E−140 は書き戻されるが消費されない見込み**。`[部分確定]`（全 read を機械列挙した probe は無い）"}
  - {target: 0xFD5, status: hypothesis, text: "- したがって **tile の trait 0xFD5 は入力のまま**。理由は「ctor で捨てる」ではなく **render が SetFloat しない＋E−140 を読まない**。"}
  - {target: 0x5763CA, status: hypothesis, text: "**A-2. `0x5763CA` の `edx`（`[esp+0x24]`）の導出**"}
  - {target: 0x24, status: hypothesis, text: "- `[esp+0x24]` は **縦方向の累積（y カーソル／テキスト高さ、px）**。行数ではない。"}
  - {target: 0x576192, status: hypothesis, text: "- 加算: `0x576192 fiadd [esp+0x24]`（st0 は `0x576182 fadd [ebp+0]`＝フォント行高）→ `0x57619C call 0x9828C0` → `0x5761AD mov [esp+0x24],eax`。＝ `[esp+0x24] = f2i(line_height + [esp+0x24])`。"}
  - {target: 0x5762AC, status: hypothesis, text: "- 減算（trim）: `0x5762AC fild [esp+0x24]` → `0x5762B9 fiadd [esp+0x48]` → `0x5762BD fsubp` → `0x5762C4 mov [esp+0x24],eax`。＝ `[esp+0x24] = f2i([esp+0x24] − (line_height + [esp+0x48]))`。"}
  - {target: 0x5760AE, status: hypothesis, text: "- 初期/別経路: `0x5760AE` / `0x57633F` で `f2i(font+0xb30 + font+0xb24)` / `f2i(font+0x850)`。"}
  - {target: 0x2c, status: hypothesis, text: "- 行数は **別 slot `[esp+0x2c]`**（`0x575F5D`/`0x576088`/`0x576129`/`0x5761DB` で増加）。`[確定(命令)]`"}
  - {target: 0x5763CA, status: hypothesis, text: "- よって `0x5763CA` が ctor+0xc に書く値 = **テキストの総高さ（保持行の高さ）**。行数は ctor+0x14（`0x5763D4`）へ。"}
  - {target: 0x575BFC, status: hypothesis, text: "- `0x575BFC mov eax,[edx+0x14]`（edx=ctor）→ `0x575C10 mov [esp+0x64],eax`。`v679_02.txt` は `0x575c10 [esp+0x64]=E−1160`、`0x57625e [esp+0x5c]=E−1160`。→ `[esp+0x5c]@0x57625E` = **ctor+0x14（上限）**。"}
  - {target: 0x2c, status: hypothesis, text: "- `[esp+0x2c]` = **行カウンタ**（4 箇所で増加）。→ `0x576269 cmp [esp+0x2c],edx` は **カウンタ vs 上限**。`[確定(命令)]`"}
  - {target: 0x576263, status: hypothesis, text: "- `0x576263 cmp [esp+0x5c],0; jle 0x576273` は **上限 <= 0 なら無視**（未設定=0→無制限の名残。ただし ctor+0x14 は 0→INT_MAX に clamp 済み）。"}
  - {target: 0x5c, status: hypothesis, text: "57625e: cmp [esp+0x5c],0 ; jle 0x576273     ; 上限 <= 0 → 継続"}
  - {target: 0x5c, status: hypothesis, text: "576265: mov edx,[esp+0x5c]"}
  - {target: 0x2c, status: hypothesis, text: "576269: cmp [esp+0x2c],edx ; jle 0x576273   ; 行数 <= 上限 → 継続"}
  - {target: 0x57628a, status: hypothesis, text: "57626f: test esi,esi ; ja 0x57628a           ; 行数 > 上限 かつ 出力長>0 → 停止"}
  - {target: 0x1c, status: hypothesis, text: "57628d: mov eax,[esp+0x1c]            ; ctor"}
  - {target: 0x1c, status: hypothesis, text: "576291: cmp cl,[eax+0x1c]             ; == 改行?"}
  - {target: 0x5762a8, status: hypothesis, text: "576294: je 0x5762a8"}
  - {target: 0x1c, status: hypothesis, text: "576296: mov al,[eax+0x1c]             ; al = 改行文字"}
  - {target: 0x5762a0, status: hypothesis, text: "5762a3: cmp [esi+edi],al ; jne 0x5762a0   ; 直前の改行まで逆走査"}
  - {target: 0x38, status: hypothesis, text: "5762a8: mov edx,[esp+0x38]"}
  - {target: 0x24, status: hypothesis, text: "5762ac: fild [esp+0x24]"}
  - {target: 0x38, status: hypothesis, text: "5762b4: mov eax,[edx+0x38]            ; font"}
  - {target: 0x48, status: hypothesis, text: "5762b9: fiadd [esp+0x48]"}
  - {target: 0x48, status: hypothesis, text: "5762bd: fsubp st(1),st                ; 高さ −= (行高 + [esp+0x48])"}
  - {target: 0x9828c0, status: hypothesis, text: "5762bf: call 0x9828c0"}
  - {target: 0x24, status: hypothesis, text: "5762c4: mov [esp+0x24],eax"}
  - {target: 0x5762A0, status: hypothesis, text: "- 戻し先 = **出力バッファ `edi`**。終端条件 = **最後の改行位置**（`0x5762A0` 逆走査）。改行自体も NUL に置換して切除。`[確定(命令)]`"}
  - {target: 0x5762B0, status: hypothesis, text: "- 挿入なし。`0x5762B0 mov [esi+edi],0` の NUL のみ。`-` も `…` も入れない。`[確定(命令)(negative)]`"}
  - {target: 0x576271, status: hypothesis, text: "- 停止は `0x576271 ja 0x57628A` → `0x5762C8`（loop 脱出）。`0x576273` の `[esp+0x44]+1`（次文字への前進）を踏まない。→ **残りの原文は破棄**。次ページ繰り越しなし。`[確定(命令)]`"}
  - {target: 0xc, status: hypothesis, text: "**B-6. 停止時の ctor+0xc**"}
  - {target: 0x24, status: hypothesis, text: "- trim で `[esp+0x24]` を「行高 + [esp+0x48]」だけ減算（`0x5762C4`）。その後 `0x5763CA mov [ebx+0xc],edx`（edx=`[esp+0x24]`）。→ ctor+0xc = **trim 後の保持行の高さ**（落とした行の高さを差し引いた値）。行数ではない。`[確定(命令)]`"}
  - {target: 0x5763A6, status: hypothesis, text: "- 結果文字列: `0x5763A6 call 0x4028D0` で ctor+0（BSString）へ assign。結果長: `0x5763D7 mov [ebx+0x18],esi`（ctor+0x18）。"}
  - {target: 0x576670, status: hypothesis, text: "- 呼び出し側 `0x576670`: `0x576729 mov ecx,[esp+0x3c]`（ctor+0 の data ptr）→ `0x576733 call 0x4028D0` で文字列を複写。数値は `0x576738/0x57673C` で ctor+8/+0xc を読み `0x576740/0x576743` で *arg2/*arg3 へ。"}
  - {target: 0x18, status: hypothesis, text: "- ctor+0x18（結果長）は `0x576670` の `+0x18` 参照が無く、**BSString ヘッダの長さで受け渡される**（ctor+0x18 は実質 dead）。`[部分確定]`"}
  - {target: 0x5c, status: hypothesis, text: "| 1 slot 役割 | `[esp+0x5c]`=上限（ctor+0x14, `0x575C10` stash, slot E−1160）、`[esp+0x2c]`=行カウンタ（4 箇所で増加） | `[確定(命令)]` |"}
  - {target: 0x576269, status: hypothesis, text: "| 2 条件 | `行数 > 上限`（厳密超過・signed）かつ `出力長 > 0`（`0x576269 jle` / `0x576271 ja`） | `[確定(命令)]` |"}
  - {target: 0x5762A0, status: hypothesis, text: "| 3 trim | 最後の改行まで逆走査（`0x5762A0`）し、改行位置を NUL（`0x5762B0`）。バッファ=出力 `edi` | `[確定(命令)]` |"}
  - {target: 0x57628A, status: hypothesis, text: "| 5 残テキスト | 破棄（`0x57628A`→`0x5762C8`、次ページなし） | `[確定(命令)]` |"}
  - {target: 0xc, status: hypothesis, text: "| 6 ctor+0xc | trim 後高さ（`[esp+0x24]` − 行高、`0x5762C4`→`0x5763CA`）。行数ではない | `[確定(命令)]` |"}
  - {target: 0x18, status: hypothesis, text: "| 7 結果長 | ctor+0x18（`0x5763D7`、実質 dead）。文字列は ctor+0 から `0x576733` で複写 | `[部分確定]` |"}
  - {target: 0x576743, status: hypothesis, text: "| A-1 escape | arg3=E−140、`0x576743` で高さを書き戻すが、render は SetFloat(0xFD5) せず E−140 も読まない見込み → trait は入力のまま | `[部分確定]`（SetFloat 無しは `[確定(命令)(negative)]`） |"}
  - {target: 0x24, status: hypothesis, text: "| A-2 `[esp+0x24]` | 縦方向の累積高さ（px）。行数は `[esp+0x2c]` | `[確定(命令)]` |"}
  - {target: 0x14, status: hypothesis, text: "- **上限到達時の戻し位置**: 行数が `+0x14`(wraplines) を超えたら、最後の改行まで戻して切除（改行も消す）。部分行は残さない。"}
  - {target: 0x2c, status: hypothesis, text: "- **A-2 が行数でないこと**: 行数 `[esp+0x2c]` は newline で +1/+2 されるだけ。`[esp+0x24]` は `0x576192 fiadd` で行高を累積し、`0x5762BD fsubp` で trim 時に減算する。→ 高さ専用で、行数とは別 slot。`[確定(命令)]`"}
  - {target: 0x57628A, status: hypothesis, text: "- **B-4 が記号なしであること**: trim 経路 `0x57628A..0x5762C4` に文字ストアは `0x5762B0` の NUL 1 個のみ。`-`/`…` を置く store は無い。"}
  - {target: 0x575C10, status: hypothesis, text: "- **B-1 の slot 同一性**: `0x575C10`（上限 stash, E−1160）と `0x57625E`（`[esp+0x5c]` 読, E−1160）が `v679_02.txt` で同一。`0x575B6D`（ctor, E−0x4C8）と `0x57639F`（`[esp+0x1c]`, E−0x4C8）も同一。"}
  - {target: 0x18, status: hypothesis, text: "- ctor+0x18（結果長）が `0x576670` 以外の経路で読まれるか。"}
  - {target: 0x5762A0, status: hypothesis, text: "- `0x5762A0` の逆走査が esi=0 を越えない保証（超過時は改行が存在するため実害なし、という推定は未証明）。"}
  - {target: 0xFD5, status: hypothesis, text: "- 受理: v736（B-2）の停止/trim を前提。`0xFD5` の順序訂正（`0x575B6D`/`0x57639F` 同一 slot、`0x5763CA` が `0x576740/743` より先）。"}
  - {target: 0x57628A, status: hypothesis, text: "- 本便: `0x57628A..0x5762C4`、`0x576192`/`0x5762BD`（`[esp+0x24]` 導出）、`out/v679_06.txt`（arg3=&E−140）。"}
  - {target: 0x24, status: hypothesis, text: "## 追補（2026-12-08）— `[esp+0x24]` の初期化元と比較の有無"}
  - {target: 0x575BA9, status: hypothesis, text: "- **初期化元**: `0x575BA9 fld [eax+0x850]`（eax=`[ecx+0x38]`＝font+0x38）→ `0x575BBF call 0x9828C0`（f2i）→ `0x575BC4 mov [esp+0x1c],eax`。slot は `v679_02.txt` の esp 追跡で `[esp+0x24]`@`0x575F37` と同一 **E−1216**（`0x575BC4` esp=E−1244 / `0x575F37` esp=E−1252、差 8）。→ 初期値は **`f2i(font+0x38->+0x850)`（フォント縦メトリクス）**、**ctor+0xc ではない**。`[確定(命令)]`"}
  - {target: 0xc, status: hypothesis, text: "- **ctor+0xc は値ロード 0 件**: `0x575B40` 内の `[+0xc]` は `0x575B84 cmp [eax+0xc],0` / `0x575B89 mov [eax+0xc],INT_MAX` / `0x5763CA mov [ebx+0xc],edx` の 3 件のみで、`mov reg,[...+0xc]` は無い。→ **wraplimit は初期化元になり得ない**。`[確定(命令)(negative)]`"}
  - {target: 0x24, status: hypothesis, text: "- **比較なし**: `[esp+0x24]`(E−1216) は `fiadd`/`fild`/`mov` のみで `cmp` のオペランドに現れない。`0x575F51 cmp [esp+0x28],ebx` は **E−1212（別 slot）**。`cmp [esp+0x24]` は 0 件。`[確定(命令)(negative)]`"}
  - {target: 0xFD5, status: hypothesis, text: "- **結論**: **`wraplimit` (0xFD5) は完全に不活性**。`0x575B84/89` の clamp は tail（`0x5763CA`）で上書きされ、値ロードも無いため **dead**。port は `0xFD5` を完全な不活性 trait として扱う（初期高さの seed にも、比較にも使われない）。"}
  - {target: 0x575B66, status: hypothesis, text: "- 例外: 原文が空（`0x575B66 cmp [ebp+0],0; je 0x5763EC`）の早期終了では tail を踏まず ctor+0xc が clamp 値のまま残るが、空テキストで高さは無意味。`[確定(命令)(negative)]`（レイアウトへの寄与なし）"}
値表: claims.tsv#40579-40645, targets.tsv

# v737 — 停止と trim（B-3）＋ `0xFD5` escape の 2 点

- 対象: `FUN_00575B40` の停止経路 `0x57625E`〜`0x5762C4`、および `0xFD5`（ctor+0xc）。
- 前提（受理済み）: 実行順は `0x5763CA`（callee 内、`0x575B40`）→ `0x576740/0x576743`（戻り後）。`0x575B6D [esp+0x14]`(D=0x4DC)=E−0x4C8 と `0x57639F [esp+0x1c]`(D=0x4E4)=E−0x4C8 は同一 slot（=ctor）。「tail は ctor で死ぬ」は撤回。
- 手段: `objdump_text.txt` 実読、`out/v679_02.txt`（0x575B40 の esp 追跡）、`out/v679_06.txt`（0x592390 の frame/argv 追跡）。md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。

---

## 事実

### A. `0xFD5` escape の 2 点（前便の追加要求）

**A-1. 呼び出し後に render ローカル `E−0x8C`（=E−140）は読まれるか**

- `out/v679_06.txt`: `@00592417 E−140 = ftol(0xFD5)`、`arg3 @E−212 = &(E−140)`。→ arg3 は **render ローカル E−140** を指す。
- `0x576670` は戻り前に `0x576743 mov [esi],eax`（esi=arg3）で **ctor+0xc を E−140 へ書き戻す**。`[確定(命令)]`
- render 側に `push 0xFD5; call 0x58CEB0`（SetFloat 0xFD5）は **無い**（v734: `push 0xFD5` は getter `0x5923FB` の 1 site のみ）。`[確定(命令)(negative)]`
- `0x592719` 以降の render 本体は layout 戻り `edi`・文字列 `esi`・node `[esi+0x24]` を使い、E−140 を読む命令は見当たらない。`v679_06.txt` の「every frame store」でも E−140 の再 store は無い。→ **E−140 は書き戻されるが消費されない見込み**。`[部分確定]`（全 read を機械列挙した probe は無い）
- したがって **tile の trait 0xFD5 は入力のまま**。理由は「ctor で捨てる」ではなく **render が SetFloat しない＋E−140 を読まない**。

**A-2. `0x5763CA` の `edx`（`[esp+0x24]`）の導出**

- `[esp+0x24]` は **縦方向の累積（y カーソル／テキスト高さ、px）**。行数ではない。
  - 加算: `0x576192 fiadd [esp+0x24]`（st0 は `0x576182 fadd [ebp+0]`＝フォント行高）→ `0x57619C call 0x9828C0` → `0x5761AD mov [esp+0x24],eax`。＝ `[esp+0x24] = f2i(line_height + [esp+0x24])`。
  - 減算（trim）: `0x5762AC fild [esp+0x24]` → `0x5762B9 fiadd [esp+0x48]` → `0x5762BD fsubp` → `0x5762C4 mov [esp+0x24],eax`。＝ `[esp+0x24] = f2i([esp+0x24] − (line_height + [esp+0x48]))`。
  - 初期/別経路: `0x5760AE` / `0x57633F` で `f2i(font+0xb30 + font+0xb24)` / `f2i(font+0x850)`。
- 行数は **別 slot `[esp+0x2c]`**（`0x575F5D`/`0x576088`/`0x576129`/`0x5761DB` で増加）。`[確定(命令)]`
- よって `0x5763CA` が ctor+0xc に書く値 = **テキストの総高さ（保持行の高さ）**。行数は ctor+0x14（`0x5763D4`）へ。

### B. B-3（停止と trim）

**B-1. slot の役割**

- `0x575BFC mov eax,[edx+0x14]`（edx=ctor）→ `0x575C10 mov [esp+0x64],eax`。`v679_02.txt` は `0x575c10 [esp+0x64]=E−1160`、`0x57625e [esp+0x5c]=E−1160`。→ `[esp+0x5c]@0x57625E` = **ctor+0x14（上限）**。
- `[esp+0x2c]` = **行カウンタ**（4 箇所で増加）。→ `0x576269 cmp [esp+0x2c],edx` は **カウンタ vs 上限**。`[確定(命令)]`
- `0x576263 cmp [esp+0x5c],0; jle 0x576273` は **上限 <= 0 なら無視**（未設定=0→無制限の名残。ただし ctor+0x14 は 0→INT_MAX に clamp 済み）。

**B-2. 超過条件**

```
57625e: cmp [esp+0x5c],0 ; jle 0x576273     ; 上限 <= 0 → 継続
576265: mov edx,[esp+0x5c]
576269: cmp [esp+0x2c],edx ; jle 0x576273   ; 行数 <= 上限 → 継続
57626f: test esi,esi ; ja 0x57628a           ; 行数 > 上限 かつ 出力長>0 → 停止
```

- 停止条件 = **`行数 > 上限`（厳密超過）かつ `esi > 0`（出力非空）**。符号は signed（`jle`）。`[確定(命令)]`

**B-3. trim 全文**

```
57628a: mov cl,[esi+edi]              ; 次スロットの文字
57628d: mov eax,[esp+0x1c]            ; ctor
576291: cmp cl,[eax+0x1c]             ; == 改行?
576294: je 0x5762a8
576296: mov al,[eax+0x1c]             ; al = 改行文字
5762a0: sub esi,1
5762a3: cmp [esi+edi],al ; jne 0x5762a0   ; 直前の改行まで逆走査
5762a8: mov edx,[esp+0x38]
5762ac: fild [esp+0x24]
5762b0: mov [esi+edi],0               ; 改行位置を NUL に（改行と後続を切除）
5762b4: mov eax,[edx+0x38]            ; font
5762b7: fld [eax]                     ; font->+0（行高）
5762b9: fiadd [esp+0x48]
5762bd: fsubp st(1),st                ; 高さ −= (行高 + [esp+0x48])
5762bf: call 0x9828c0
5762c4: mov [esp+0x24],eax
```

- 戻し先 = **出力バッファ `edi`**。終端条件 = **最後の改行位置**（`0x5762A0` 逆走査）。改行自体も NUL に置換して切除。`[確定(命令)]`
- 行数 > 上限のときは必ず改行が存在する（超過は改行で数えるため）ので逆走査は安全。

**B-4. 省略記号/マーカー**

- 挿入なし。`0x5762B0 mov [esi+edi],0` の NUL のみ。`-` も `…` も入れない。`[確定(命令)(negative)]`

**B-5. 残り入力**

- 停止は `0x576271 ja 0x57628A` → `0x5762C8`（loop 脱出）。`0x576273` の `[esp+0x44]+1`（次文字への前進）を踏まない。→ **残りの原文は破棄**。次ページ繰り越しなし。`[確定(命令)]`

**B-6. 停止時の ctor+0xc**

- trim で `[esp+0x24]` を「行高 + [esp+0x48]」だけ減算（`0x5762C4`）。その後 `0x5763CA mov [ebx+0xc],edx`（edx=`[esp+0x24]`）。→ ctor+0xc = **trim 後の保持行の高さ**（落とした行の高さを差し引いた値）。行数ではない。`[確定(命令)]`

**B-7. 結果長と受け側**

- 結果文字列: `0x5763A6 call 0x4028D0` で ctor+0（BSString）へ assign。結果長: `0x5763D7 mov [ebx+0x18],esi`（ctor+0x18）。
- 呼び出し側 `0x576670`: `0x576729 mov ecx,[esp+0x3c]`（ctor+0 の data ptr）→ `0x576733 call 0x4028D0` で文字列を複写。数値は `0x576738/0x57673C` で ctor+8/+0xc を読み `0x576740/0x576743` で *arg2/*arg3 へ。
- ctor+0x18（結果長）は `0x576670` の `+0x18` 参照が無く、**BSString ヘッダの長さで受け渡される**（ctor+0x18 は実質 dead）。`[部分確定]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 slot 役割 | `[esp+0x5c]`=上限（ctor+0x14, `0x575C10` stash, slot E−1160）、`[esp+0x2c]`=行カウンタ（4 箇所で増加） | `[確定(命令)]` |
| 2 条件 | `行数 > 上限`（厳密超過・signed）かつ `出力長 > 0`（`0x576269 jle` / `0x576271 ja`） | `[確定(命令)]` |
| 3 trim | 最後の改行まで逆走査（`0x5762A0`）し、改行位置を NUL（`0x5762B0`）。バッファ=出力 `edi` | `[確定(命令)]` |
| 4 記号 | 省略記号/マーカーなし（NUL のみ） | `[確定(命令)(negative)]` |
| 5 残テキスト | 破棄（`0x57628A`→`0x5762C8`、次ページなし） | `[確定(命令)]` |
| 6 ctor+0xc | trim 後高さ（`[esp+0x24]` − 行高、`0x5762C4`→`0x5763CA`）。行数ではない | `[確定(命令)]` |
| 7 結果長 | ctor+0x18（`0x5763D7`、実質 dead）。文字列は ctor+0 から `0x576733` で複写 | `[部分確定]` |
| A-1 escape | arg3=E−140、`0x576743` で高さを書き戻すが、render は SetFloat(0xFD5) せず E−140 も読まない見込み → trait は入力のまま | `[部分確定]`（SetFloat 無しは `[確定(命令)(negative)]`） |
| A-2 `[esp+0x24]` | 縦方向の累積高さ（px）。行数は `[esp+0x2c]` | `[確定(命令)]` |

### port 要件（3 行）

- **上限到達時の戻し位置**: 行数が `+0x14`(wraplines) を超えたら、最後の改行まで戻して切除（改行も消す）。部分行は残さない。
- **記号**: 省略記号・マーカーは挿さない（NUL 終端のみ）。
- **残テキスト**: 破棄する（次ページへ繰り越さない）。

---

## 陰性対照

- **A-2 が行数でないこと**: 行数 `[esp+0x2c]` は newline で +1/+2 されるだけ。`[esp+0x24]` は `0x576192 fiadd` で行高を累積し、`0x5762BD fsubp` で trim 時に減算する。→ 高さ専用で、行数とは別 slot。`[確定(命令)]`
- **B-4 が記号なしであること**: trim 経路 `0x57628A..0x5762C4` に文字ストアは `0x5762B0` の NUL 1 個のみ。`-`/`…` を置く store は無い。
- **B-1 の slot 同一性**: `0x575C10`（上限 stash, E−1160）と `0x57625E`（`[esp+0x5c]` 読, E−1160）が `v679_02.txt` で同一。`0x575B6D`（ctor, E−0x4C8）と `0x57639F`（`[esp+0x1c]`, E−0x4C8）も同一。

---

## 未確認

- A-1 の「E−140 が後続で読まれない」ことの機械列挙（既存 probe は store のみ。render 全 `[esp+X]` の read→絶対 slot 対応表は未作成）。
- ctor+0x18（結果長）が `0x576670` 以外の経路で読まれるか。
- `0x5762A0` の逆走査が esi=0 を越えない保証（超過時は改行が存在するため実害なし、という推定は未証明）。

---

## 来歴

- 受理: v736（B-2）の停止/trim を前提。`0xFD5` の順序訂正（`0x575B6D`/`0x57639F` 同一 slot、`0x5763CA` が `0x576740/743` より先）。
- 本便: `0x57628A..0x5762C4`、`0x576192`/`0x5762BD`（`[esp+0x24]` 導出）、`out/v679_06.txt`（arg3=&E−140）。
- **B-3 は本便で閉止。v724 の canon 転記は A/B/C レーン報告と B-3 閉止後にまとめる。**

## 追補（2026-12-08）— `[esp+0x24]` の初期化元と比較の有無

- **初期化元**: `0x575BA9 fld [eax+0x850]`（eax=`[ecx+0x38]`＝font+0x38）→ `0x575BBF call 0x9828C0`（f2i）→ `0x575BC4 mov [esp+0x1c],eax`。slot は `v679_02.txt` の esp 追跡で `[esp+0x24]`@`0x575F37` と同一 **E−1216**（`0x575BC4` esp=E−1244 / `0x575F37` esp=E−1252、差 8）。→ 初期値は **`f2i(font+0x38->+0x850)`（フォント縦メトリクス）**、**ctor+0xc ではない**。`[確定(命令)]`
- **ctor+0xc は値ロード 0 件**: `0x575B40` 内の `[+0xc]` は `0x575B84 cmp [eax+0xc],0` / `0x575B89 mov [eax+0xc],INT_MAX` / `0x5763CA mov [ebx+0xc],edx` の 3 件のみで、`mov reg,[...+0xc]` は無い。→ **wraplimit は初期化元になり得ない**。`[確定(命令)(negative)]`
- **比較なし**: `[esp+0x24]`(E−1216) は `fiadd`/`fild`/`mov` のみで `cmp` のオペランドに現れない。`0x575F51 cmp [esp+0x28],ebx` は **E−1212（別 slot）**。`cmp [esp+0x24]` は 0 件。`[確定(命令)(negative)]`
- **結論**: **`wraplimit` (0xFD5) は完全に不活性**。`0x575B84/89` の clamp は tail（`0x5763CA`）で上書きされ、値ロードも無いため **dead**。port は `0xFD5` を完全な不活性 trait として扱う（初期高さの seed にも、比較にも使われない）。
  - 例外: 原文が空（`0x575B66 cmp [ebp+0],0; je 0x5763EC`）の早期終了では tail を踏まず ctor+0xc が clamp 値のまま残るが、空テキストで高さは無意味。`[確定(命令)(negative)]`（レイアウトへの寄与なし）
