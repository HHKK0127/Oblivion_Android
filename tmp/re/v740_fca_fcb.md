id: v740
title: v740 — 分岐条件と `0xFCA`/`0xFCB` の確定
claim: [esp+0x17] は 0xFD8 由来: 0x59249E push 0xD8 → 0x5924A3 fcomp [0xA2FAA8] → 0x5924AB mov byte [esp+0x17],1 / 一致時 0x5924B7 mov [esp+0x17],bl。[確定(命令)]
status: confirmed
kind: 確定
targets: 0xFCA, 0x592933, 0xFD5, 0x58ceb0, 0x592784, 0xFCB, 0x576670, 0x59277F, 0x592822, 0x592909, 0x592947, 0x576A30
evidence: 確定(命令)
created: 2026-12-08
split: none
claims:
  - {target: 0xFCA, status: hypothesis, text: "# v740 — 分岐条件と `0xFCA`/`0xFCB` の確定"}
  - {target: 00592390, status: hypothesis, text: "- 対象: `FUN_00592390`（`0x592390..0x592A5F`）の `call 0x576670` 前後と tail。範囲は render 本体のみ。"}
  - {target: 0x9C, status: hypothesis, text: "- 前提（v739）: E−0x9C=0xFD4 / E−0x8C=0xFD5 / E−0x90=0xFD6 / E−0x84=0xFD1。arg2=`&E−0x9C`、arg3=`&E−0x8C`、arg5=E−0x90。"}
  - {target: 0x576670, status: hypothesis, text: "### 1. `call 0x576670` の可否分岐（`0x5926A4`〜`0x5926B6`）"}
  - {target: 0x17, status: hypothesis, text: "5926a4: cmp bl,[esp+0x17]      ; [esp+0x17] == 0 ?"}
  - {target: 0x592784, status: hypothesis, text: "5926a8: jne 0x592784           ; != 0 → 分岐 B"}
  - {target: 0x576A30, status: hypothesis, text: "5926ae: call 0x576A30          ; font 表 singleton"}
  - {target: 0x14, status: hypothesis, text: "5926b3: cmp bl,[eax+0x14]      ; font 表フラグ [+0x14] == 0 ?"}
  - {target: 0x592784, status: hypothesis, text: "5926b6: jne 0x592784           ; != 0 → 分岐 B"}
  - {target: 0xdc, status: hypothesis, text: "5926bc: push 0xdc ...          ; fallthrough = 分岐 A（0x576670 を呼ぶ）"}
  - {target: 0x5926BC, status: hypothesis, text: "- **分岐 A**（`0x5926BC` 経路）: 条件 `[esp+0x17]==0 かつ fontflag[+0x14]==0`。ここで `0x592DC0` の 0xDC オブジェクトを確保し、`0x592714 call 0x576670` を実行。"}
  - {target: 0x592784, status: hypothesis, text: "- **分岐 B**（`0x592784` 経路）: 条件 `[esp+0x17]!=0 または fontflag!=0`。`0x592784` で別の 0xDC オブジェクトを確保し、**`0x576670` を呼ばない**。"}
  - {target: 0x17, status: hypothesis, text: "- `[esp+0x17]` は `0xFD8` 由来: `0x59249E push 0xD8` → `0x5924A3 fcomp [0xA2FAA8]` → `0x5924AB mov byte [esp+0x17],1` / 一致時 `0x5924B7 mov [esp+0x17],bl`。`[確定(命令)]`"}
  - {target: 0x576A30, status: hypothesis, text: "- font 表フラグは `0x576A30()` 戻り `[+0x14]`（byte）。`0x576A30` は遅延 singleton（v724）。`[確定(命令)]`"}
  - {target: 0x8C, status: hypothesis, text: "### 2. 分岐 A の E−0x8C（`0x592714`〜`0x59277F`）"}
  - {target: 0x592714, status: hypothesis, text: "- `0x592714 call 0x576670`（arg3=`&E−0x8C`）。callee は戻り直前に `0x576740 mov [ebp],edx`（*arg2=`&E−0x9C`）と **`0x576743 mov [esi],eax`（*arg3=`&E−0x8C` ← ctor+0xc）** を実行。"}
  - {target: 0xc, status: hypothesis, text: "- ctor+0xc は v737 で **trim 後の高さ**と確定。→ **分岐 A の E−0x8C = layout が計算した高さ**（`0xFD5` の生値ではない）。`[確定(命令)]`"}
  - {target: 0x59277F, status: hypothesis, text: "- 続いて `0x59277F e9 af 01 00 00 jmp 0x592933`。**`0x592784..0x592930` を飛ばす**。"}
  - {target: 0x5926BD, status: hypothesis, text: "- `0x5926BD`〜`0x59276F` で `edi+0x54/58/5c` を設定し `0x59277D call [edx+0x84]`（consumer）。`[確定(命令)]`"}
  - {target: 0x8C, status: hypothesis, text: "### 3. 分岐 B の E−0x8C（`0x592784`〜`0x592930`）"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670` を呼ばないため、E−0x8C は `0x592417` の **`f2i(GetFloat(0xFD5))`** のまま残る。"}
  - {target: 0x592822, status: hypothesis, text: "- `0x592822 8b 4c 24 2c mov ecx,[esp+0x2c]`（E−0x8C）→ `0x592826 3b cb cmp ecx,ebx`（ebx=0）。`0x592834 89 8c 24 8c 00 00 00 mov [esp+0x8c],ecx`（E−0x2C へ退避）。`0x59283B 75 0b jne 0x592848`。**`ecx==0` のときだけ** `0x59283D mov [esp+0x8c],0x7fffffff`（E−0x2C=INT_MAX）。"}
  - {target: 0x5928E5, status: hypothesis, text: "- `0x5928E5 fild [esp+0x98]`（E−0x20）…（`0x578C10` 経路）… `0x5928F3 mov eax,[esp+0x8c]`（E−0x2C）→ **`0x592909 89 44 24 34 mov [esp+0x34],eax`（E−0x8C ← E−0x2C、正規化値）**。"}
  - {target: 0x8C, status: hypothesis, text: "- → **分岐 B の E−0x8C = 正規化された `f2i(0xFD5)`**（0 → INT_MAX）。**生 0xFD5 のままではない**。`[確定(命令)]`"}
  - {target: 0x592933, status: hypothesis, text: "### 4. tail の書込み（`0x592933`〜`0x592956`、両分岐合流）"}
  - {target: 0x1c, status: hypothesis, text: "592933: fild [esp+0x1c]     ; E−0x9C = 0xFD4"}
  - {target: 0xfcb, status: hypothesis, text: "59293d: push 0xfcb"}
  - {target: 0x58ceb0, status: hypothesis, text: "592942: call 0x58ceb0       ; SetFloat(0xFCB, f2i(0xFD4))"}
  - {target: 0x2c, status: hypothesis, text: "592947: fild [esp+0x2c]     ; E−0x8C"}
  - {target: 0xfca, status: hypothesis, text: "592951: push 0xfca"}
  - {target: 0x58ceb0, status: hypothesis, text: "592956: call 0x58ceb0       ; SetFloat(0xFCA, E−0x8C)"}
  - {target: 0x592933, status: hypothesis, text: "- `0x592933`/`0x592947` は分岐 A（`0x59277F jmp 0x592933`）と分岐 B の両方が到達する合流点。`[確定(命令)]`"}
  - {target: 0xFCB, status: hypothesis, text: "- **`0xFCB` ← `f2i(0xFD4)`**、**`0xFCA` ← E−0x8C（分岐 A=layout 高さ / 分岐 B=正規化 `f2i(0xFD5)`）**。`[確定(命令)]`"}
  - {target: 0x58CEB0, status: hypothesis, text: "### 5. `0x58CEB0` の同定（SetFloat、書込のみ）"}
  - {target: 0x4, status: hypothesis, text: "58ceb0: mov eax,[esp+0x4]   ; trait id"}
  - {target: 0x58b220, status: hypothesis, text: "58ceb4: push eax ; call 0x58b220   ; slot 検索（[ebp+0x18] から）"}
  - {target: 0x58cecd, status: hypothesis, text: "58ceba: test eax,eax ; je 0x58cecd ; 未登録なら no-op"}
  - {target: 0x8, status: hypothesis, text: "58cebe: fld [esp+0x8]       ; float 値"}
  - {target: 0x58ca00, status: hypothesis, text: "58cec8: call 0x58ca00       ; スロットへ格納"}
  - {target: 0x8, status: hypothesis, text: "58cecd: ret 0x8"}
  - {target: 0x58B220, status: hypothesis, text: "- 引数 = (trait id, float)、`ret 8`（stdcall 2 引数）。`0x58B220`=slot 検索、`0x58CA00`=格納。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- **既存値の read も clamp も無い**（fld [esp+8] の値をそのまま格納）。→ **`0x58CEB0` = 素の SetFloat**。既存裁定の \"UpdateFloat\" 呼称は本体と不整合。`[確定(命令)]`"}
  - {target: 0x592933, status: hypothesis, text: "- `0x592933`/`0x592947` は合流後に無条件。ただし**分岐 B は `0x5928A4 call 0x578C10` の戻り `al==0` で `0x5928AB jne 0x5928e5` を取らず、`0x5928AD`→`0x5928E0 jmp 0x592a46` で早期終了**（`0xFCA`/`0xFCB` を書かない）。"}
  - {target: 0x592933, status: hypothesis, text: "- 分岐 A は常に `0x592933`/`0x592947` に到達。`[確定(命令)]`"}
  - {target: 0x17, status: hypothesis, text: "| 1 分岐条件 | `[esp+0x17]==0 && fontflag[+0x14]==0` → 分岐 A（呼ぶ `0x5926BC`）。それ以外 → 分岐 B（呼ばない `0x592784`）。`[esp+0x17]`=`0xFD8` 由来、fontflag=`0x576A30()[+0x14]` | `[確定(命令)]` |"}
  - {target: 0x8C, status: hypothesis, text: "| 2 分岐 B の E−0x8C | **正規化 `f2i(0xFD5)`（0→INT_MAX）**（`0x592822`→`0x592909`）。**生 0xFD5 のままではない** | `[確定(命令)]` |"}
  - {target: 0x592933, status: hypothesis, text: "| 3 実行順 / INT_MAX | tail は `0x592933`→`0x592947`。`0x592822`(`0x592777`)は **分岐 B のみ**。INT_MAX 代入は**分岐 B にだけ**効く（分岐 A は `0x59277F jmp 0x592933` で `0x592822`/`0x592909` を飛ばす→E−0x8C は layout 高さのまま） | `[確定(命令)]` |"}
  - {target: 0x58CEB0, status: hypothesis, text: "| 4 `0x58CEB0` | **素の SetFloat**（trait,float / `ret 8`）、既存値 read も clamp も無し。`0x58B220`=slot 検索 → `0x58CA00`=格納 | `[確定(命令)]` |"}
  - {target: 0xFCB, status: hypothesis, text: "| 5 FCA/FCB の裏付け | `0xFCB` ← `0x592933 fild [E−0x9C=0xFD4]`→`0x59293D push 0xFCB`。`0xFCA` ← `0x592947 fild [E−0x8C]`→`0x592951 push 0xFCA` | `[確定(命令)]` |"}
  - {target: 0x578C10, status: hypothesis, text: "| 6 ゲート | 合流後は無条件。ただし分岐 B は `0x578C10==0` で早期終了（書かない）。分岐 A は常時 | `[確定(命令)]` |"}
  - {target: 0xFD8, status: hypothesis, text: "- **分岐 B の扱い**: layout をスキップする条件（`0xFD8` 一致 または font 表フラグ）では `0xFCA ← f2i(0xFD5)`（0→INT_MAX）。layout を回す通常経路では `0xFCA ← layout 高さ`（`0xFD5` は不関与）。"}
  - {target: 0xFCA, status: hypothesis, text: "- **0 時の INT_MAX**: `0xFCA` の元が 0 のときだけ INT_MAX に置換（分岐 B）。layout 高さ経路では `0xFD6` の trim が先に効く。"}
  - {target: 0xFCB, status: hypothesis, text: "- **書込みのゲート**: `0xFCB`/`0xFCA` は合流後に書かれる（分岐 B でも `0x578C10!=0` のときのみ）。早期終了条件を port でも再現する。"}
  - {target: 0xFD5, status: hypothesis, text: "- 「分岐 B に生 0xFD5 が残る」という事前期待は**成立しない**: `0x592909 mov [esp+0x34],eax`（E−0x2C の正規化値）が E−0x8C を上書きする。raw のまま `0x592947` に届くのは **分岐 A の layout 高さ**（別値）だけ。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `0x58CEB0` が UpdateFloat（read-modify）である事前期待も**否定**: 本体に既存値の `fld [slot]` は無く `fld [esp+8]` のみ。"}
  - {target: 0x59277F, status: hypothesis, text: "- `0x59277F`（`e9` jmp）と `0x592822`/`0x592909` のアドレス順で、分岐 A が正規化を飛ばすことを確認（`0x59277F` < `0x592822` < `0x592909` < `0x592933`）。"}
  - {target: 0xA2FAA8, status: hypothesis, text: "- `[0xA2FAA8]`（`0xFD8` 比較定数）の値と意味。"}
  - {target: 0x576A30, status: hypothesis, text: "- font 表フラグ `[0x576A30()+0x14]` の意味（v724 の未確定と同一）。"}
  - {target: 0x58CA00, status: hypothesis, text: "- `0x58CA00`（格納関数）の内部に clamp があるか（0x58CA00 は関数先頭として索引に無く、本便で本体未読）。"}
  - {target: 0x578C10, status: hypothesis, text: "- 分岐 B の `0x578C10` 判定の意味（早期終了条件）。"}
  - {target: 0x8C, status: hypothesis, text: "- 前提: v739（E−0x8C read 2）、v737（ctor+0xc=高さ、trim）、v721 B 節。"}
  - {target: 0x5926A4, status: hypothesis, text: "- 本便: `0x5926A4..0x5926B6`（分岐条件）、`0x592714..0x59277F`（分岐 A）、`0x592784..0x592930`（分岐 B、`0x592822`/`0x592909`）、`0x592933..0x592956`（tail）、`0x58CEB0` 本体（`0x58CEB0..0x58CECD`）。"}
  - {target: 0xFCA, status: hypothesis, text: "- **結論: `wraplimit` は「layout をスキップする条件下でのみ」高さ（`0xFCA`）になる。通常経路では layout 高さが入る。**"}
値表: claims.tsv#40910-40972, targets.tsv

# v740 — 分岐条件と `0xFCA`/`0xFCB` の確定

- 対象: `FUN_00592390`（`0x592390..0x592A5F`）の `call 0x576670` 前後と tail。範囲は render 本体のみ。
- 前提（v739）: E−0x9C=0xFD4 / E−0x8C=0xFD5 / E−0x90=0xFD6 / E−0x84=0xFD1。arg2=`&E−0x9C`、arg3=`&E−0x8C`、arg5=E−0x90。
- 手段: `objdump_text.txt` 実読。md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。

---

## 事実

### 1. `call 0x576670` の可否分岐（`0x5926A4`〜`0x5926B6`）

```
5926a4: cmp bl,[esp+0x17]      ; [esp+0x17] == 0 ?
5926a8: jne 0x592784           ; != 0 → 分岐 B
5926ae: call 0x576A30          ; font 表 singleton
5926b3: cmp bl,[eax+0x14]      ; font 表フラグ [+0x14] == 0 ?
5926b6: jne 0x592784           ; != 0 → 分岐 B
5926bc: push 0xdc ...          ; fallthrough = 分岐 A（0x576670 を呼ぶ）
```

- **分岐 A**（`0x5926BC` 経路）: 条件 `[esp+0x17]==0 かつ fontflag[+0x14]==0`。ここで `0x592DC0` の 0xDC オブジェクトを確保し、`0x592714 call 0x576670` を実行。
- **分岐 B**（`0x592784` 経路）: 条件 `[esp+0x17]!=0 または fontflag!=0`。`0x592784` で別の 0xDC オブジェクトを確保し、**`0x576670` を呼ばない**。
- `[esp+0x17]` は `0xFD8` 由来: `0x59249E push 0xD8` → `0x5924A3 fcomp [0xA2FAA8]` → `0x5924AB mov byte [esp+0x17],1` / 一致時 `0x5924B7 mov [esp+0x17],bl`。`[確定(命令)]`
- font 表フラグは `0x576A30()` 戻り `[+0x14]`（byte）。`0x576A30` は遅延 singleton（v724）。`[確定(命令)]`

### 2. 分岐 A の E−0x8C（`0x592714`〜`0x59277F`）

- `0x592714 call 0x576670`（arg3=`&E−0x8C`）。callee は戻り直前に `0x576740 mov [ebp],edx`（*arg2=`&E−0x9C`）と **`0x576743 mov [esi],eax`（*arg3=`&E−0x8C` ← ctor+0xc）** を実行。
- ctor+0xc は v737 で **trim 後の高さ**と確定。→ **分岐 A の E−0x8C = layout が計算した高さ**（`0xFD5` の生値ではない）。`[確定(命令)]`
- 続いて `0x59277F e9 af 01 00 00 jmp 0x592933`。**`0x592784..0x592930` を飛ばす**。
- `0x5926BD`〜`0x59276F` で `edi+0x54/58/5c` を設定し `0x59277D call [edx+0x84]`（consumer）。`[確定(命令)]`

### 3. 分岐 B の E−0x8C（`0x592784`〜`0x592930`）

- `0x576670` を呼ばないため、E−0x8C は `0x592417` の **`f2i(GetFloat(0xFD5))`** のまま残る。
- `0x592822 8b 4c 24 2c mov ecx,[esp+0x2c]`（E−0x8C）→ `0x592826 3b cb cmp ecx,ebx`（ebx=0）。`0x592834 89 8c 24 8c 00 00 00 mov [esp+0x8c],ecx`（E−0x2C へ退避）。`0x59283B 75 0b jne 0x592848`。**`ecx==0` のときだけ** `0x59283D mov [esp+0x8c],0x7fffffff`（E−0x2C=INT_MAX）。
- `0x5928E5 fild [esp+0x98]`（E−0x20）…（`0x578C10` 経路）… `0x5928F3 mov eax,[esp+0x8c]`（E−0x2C）→ **`0x592909 89 44 24 34 mov [esp+0x34],eax`（E−0x8C ← E−0x2C、正規化値）**。
- → **分岐 B の E−0x8C = 正規化された `f2i(0xFD5)`**（0 → INT_MAX）。**生 0xFD5 のままではない**。`[確定(命令)]`

### 4. tail の書込み（`0x592933`〜`0x592956`、両分岐合流）

```
592933: fild [esp+0x1c]     ; E−0x9C = 0xFD4
59293d: push 0xfcb
592942: call 0x58ceb0       ; SetFloat(0xFCB, f2i(0xFD4))
592947: fild [esp+0x2c]     ; E−0x8C
592951: push 0xfca
592956: call 0x58ceb0       ; SetFloat(0xFCA, E−0x8C)
```

- `0x592933`/`0x592947` は分岐 A（`0x59277F jmp 0x592933`）と分岐 B の両方が到達する合流点。`[確定(命令)]`
- **`0xFCB` ← `f2i(0xFD4)`**、**`0xFCA` ← E−0x8C（分岐 A=layout 高さ / 分岐 B=正規化 `f2i(0xFD5)`）**。`[確定(命令)]`

### 5. `0x58CEB0` の同定（SetFloat、書込のみ）

```
58ceb0: mov eax,[esp+0x4]   ; trait id
58ceb4: push eax ; call 0x58b220   ; slot 検索（[ebp+0x18] から）
58ceba: test eax,eax ; je 0x58cecd ; 未登録なら no-op
58cebe: fld [esp+0x8]       ; float 値
58cec2: push ecx ; mov ecx,eax ; fstp [esp]
58cec8: call 0x58ca00       ; スロットへ格納
58cecd: ret 0x8
```

- 引数 = (trait id, float)、`ret 8`（stdcall 2 引数）。`0x58B220`=slot 検索、`0x58CA00`=格納。
- **既存値の read も clamp も無い**（fld [esp+8] の値をそのまま格納）。→ **`0x58CEB0` = 素の SetFloat**。既存裁定の "UpdateFloat" 呼称は本体と不整合。`[確定(命令)]`

### 6. ゲート

- `0x592933`/`0x592947` は合流後に無条件。ただし**分岐 B は `0x5928A4 call 0x578C10` の戻り `al==0` で `0x5928AB jne 0x5928e5` を取らず、`0x5928AD`→`0x5928E0 jmp 0x592a46` で早期終了**（`0xFCA`/`0xFCB` を書かない）。
- 分岐 A は常に `0x592933`/`0x592947` に到達。`[確定(命令)]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 分岐条件 | `[esp+0x17]==0 && fontflag[+0x14]==0` → 分岐 A（呼ぶ `0x5926BC`）。それ以外 → 分岐 B（呼ばない `0x592784`）。`[esp+0x17]`=`0xFD8` 由来、fontflag=`0x576A30()[+0x14]` | `[確定(命令)]` |
| 2 分岐 B の E−0x8C | **正規化 `f2i(0xFD5)`（0→INT_MAX）**（`0x592822`→`0x592909`）。**生 0xFD5 のままではない** | `[確定(命令)]` |
| 3 実行順 / INT_MAX | tail は `0x592933`→`0x592947`。`0x592822`(`0x592777`)は **分岐 B のみ**。INT_MAX 代入は**分岐 B にだけ**効く（分岐 A は `0x59277F jmp 0x592933` で `0x592822`/`0x592909` を飛ばす→E−0x8C は layout 高さのまま） | `[確定(命令)]` |
| 4 `0x58CEB0` | **素の SetFloat**（trait,float / `ret 8`）、既存値 read も clamp も無し。`0x58B220`=slot 検索 → `0x58CA00`=格納 | `[確定(命令)]` |
| 5 FCA/FCB の裏付け | `0xFCB` ← `0x592933 fild [E−0x9C=0xFD4]`→`0x59293D push 0xFCB`。`0xFCA` ← `0x592947 fild [E−0x8C]`→`0x592951 push 0xFCA` | `[確定(命令)]` |
| 6 ゲート | 合流後は無条件。ただし分岐 B は `0x578C10==0` で早期終了（書かない）。分岐 A は常時 | `[確定(命令)]` |

### 7. port 要件（3 行）

- **分岐 B の扱い**: layout をスキップする条件（`0xFD8` 一致 または font 表フラグ）では `0xFCA ← f2i(0xFD5)`（0→INT_MAX）。layout を回す通常経路では `0xFCA ← layout 高さ`（`0xFD5` は不関与）。
  - → **`wraplimit` が高さとして効くのは「layout をスキップする条件下のみ」**。
- **0 時の INT_MAX**: `0xFCA` の元が 0 のときだけ INT_MAX に置換（分岐 B）。layout 高さ経路では `0xFD6` の trim が先に効く。
- **書込みのゲート**: `0xFCB`/`0xFCA` は合流後に書かれる（分岐 B でも `0x578C10!=0` のときのみ）。早期終了条件を port でも再現する。

---

## 陰性対照

- 「分岐 B に生 0xFD5 が残る」という事前期待は**成立しない**: `0x592909 mov [esp+0x34],eax`（E−0x2C の正規化値）が E−0x8C を上書きする。raw のまま `0x592947` に届くのは **分岐 A の layout 高さ**（別値）だけ。
- `0x58CEB0` が UpdateFloat（read-modify）である事前期待も**否定**: 本体に既存値の `fld [slot]` は無く `fld [esp+8]` のみ。
- `0x59277F`（`e9` jmp）と `0x592822`/`0x592909` のアドレス順で、分岐 A が正規化を飛ばすことを確認（`0x59277F` < `0x592822` < `0x592909` < `0x592933`）。

---

## 未確認

- `[0xA2FAA8]`（`0xFD8` 比較定数）の値と意味。
- font 表フラグ `[0x576A30()+0x14]` の意味（v724 の未確定と同一）。
- `0x58CA00`（格納関数）の内部に clamp があるか（0x58CA00 は関数先頭として索引に無く、本便で本体未読）。
- 分岐 B の `0x578C10` 判定の意味（早期終了条件）。

---

## 来歴

- 前提: v739（E−0x8C read 2）、v737（ctor+0xc=高さ、trim）、v721 B 節。
- 本便: `0x5926A4..0x5926B6`（分岐条件）、`0x592714..0x59277F`（分岐 A）、`0x592784..0x592930`（分岐 B、`0x592822`/`0x592909`）、`0x592933..0x592956`（tail）、`0x58CEB0` 本体（`0x58CEB0..0x58CECD`）。
- **結論: `wraplimit` は「layout をスキップする条件下でのみ」高さ（`0xFCA`）になる。通常経路では layout 高さが入る。**
