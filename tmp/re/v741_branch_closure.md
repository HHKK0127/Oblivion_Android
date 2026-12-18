id: v741
title: v741 — 分岐条件の構成要素を閉じる
claim: → **[esp+0x17] = (GetFloat(ishtml) > 0.0)**。ishtml == 0（未設定）と負は 0。[確定(命令)]
status: confirmed
kind: 確定
targets: 0xFD4, 0x578C10, 0x58CA00, 0xA2FAA8, 0xFCB, 0xFD8, 0x57D7A0, 0x592680, 0x576A30, 0x58CEB0, 0xFCA, 0x578CA8
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 00592390, status: hypothesis, text: "- 対象: `FUN_00592390` の分岐（`0x592680`〜`0x5926B6`）と `0x58CEB0`/`0x58CA00`/`0x578C10`/`0x57D7A0`。"}
  - {target: 0xFD8, status: hypothesis, text: "### 1. `0xFD8` の名前"}
  - {target: 0xFD8, status: hypothesis, text: "- `trait_names.tsv`: `4056(0xFD8)  ishtml  0xA6A494  0x58AB3E  0x58AB43  0x58AB4A`。**登録あり、名前 = `ishtml`**。`[確定(ESM)]`（名前表）"}
  - {target: 0xA2FAA8, status: hypothesis, text: "### 2. `0xA2FAA8` の実値・比較方向"}
  - {target: 0xA2FAA8, status: hypothesis, text: "- `v741_probe.py`: `0xA2FAA8 raw = 00000000`、float `0.0`、int 0。"}
  - {target: 0x59249E, status: hypothesis, text: "- 比較点: `0x59249E call 0x588BD0`（GetFloat 0xFD8）→ `0x5924A3 fcomp [0xA2FAA8]`。`0x5924AB mov [esp+0x17],1` → `0x5924B2 test ah,0x41` → `0x5924B5 je 0x5924BB` → 不一致時 `0x5924B7 mov [esp+0x17],bl`。"}
  - {target: 0x41, status: hypothesis, text: "- `test ah,0x41`（C0|C3）が 0（＝ greater）のときだけ `je` が成立し、値は 1 のまま。それ以外（0=equal / 負 / unordered）で 0。"}
  - {target: 0x17, status: hypothesis, text: "- → **`[esp+0x17] = (GetFloat(ishtml) > 0.0)`**。`ishtml == 0`（未設定）と負は 0。`[確定(命令)]`"}
  - {target: 0x14, status: hypothesis, text: "### 3. font 表エントリ `+0x14` の意味"}
  - {target: 0x576A30, status: hypothesis, text: "- v724 D-3: singleton `0x576A30` の構造体 `0x18B` = `+0x00..+0x10` に font オブジェクト 5 本、**`+0x14` = byte フラグ**（ctor `0x576556 c6 46 14 00` で 0 初期化）。"}
  - {target: 0x576A30, status: hypothesis, text: "- **意味は未確定**（`0x576A30()+0x14` を非 0 に立てる writer を本便で特定できず）。候補: 計測スキップ / HTML フォント指定。`[未確定]`"}
  - {target: 0x5926AE, status: hypothesis, text: "- 分岐では `0x5926AE call 0x576A30` → `0x5926B3 cmp bl,[eax+0x14]` → `0x5926B6 jne 0x592784`。**フラグ非 0 で計測スキップ**。`[確定(命令)]`"}
  - {target: 0x578C10, status: hypothesis, text: "### 4. `0x578C10` の戻り値"}
  - {target: 0x578C10, status: hypothesis, text: "- `v741_probe.py`: `0x578C10` = stdcall 4 引数（`0x578CBD  c2 10 00  ret 0x10`）、**単一出口で `0x578CA8 b0 01  mov al,1`**。"}
  - {target: 0x5928A9, status: hypothesis, text: "- → **常に AL=1 を返す**。呼び出し側 `0x5928A9 cmp al,bl; 0x5928AB jne 0x5928e5` は **常に成立** → 分岐 B の `0x5928AD`→`0x5928E0 jmp 0x592a46`（早期終了）は **到達しない死コード**。`[確定(命令)]`"}
  - {target: 0x578C10, status: hypothesis, text: "- → v740 の「分岐 B は `0x578C10==0` で早期終了」を **撤回**。分岐 B は常に `0x5928E5`→`0x592933`/`0x592947` へ進む。"}
  - {target: 0x58CA00, status: hypothesis, text: "### 5. `0x58CA00` の clamp"}
  - {target: 0x1a, status: hypothesis, text: "58ca06: mov byte [esi+0x1a],1 ; modified フラグ"}
  - {target: 0x44, status: hypothesis, text: "58ca10: fnstsw ax ; test ah,0x44 ; jp 0x58ca1f"}
  - {target: 0x18, status: hypothesis, text: "58ca17: cmp word [esi+0x18],0xfde ; 型==string?"}
  - {target: 0x58ca45, status: hypothesis, text: "58ca1d: jne 0x58ca45         ; 非 string かつ同値 → 書かない"}
  - {target: 0x4028d0, status: hypothesis, text: "58ca1f: ... call 0x4028d0（値を BSString 化）"}
  - {target: 0x588930, status: hypothesis, text: "58ca37: call 0x588930 ; push 1 ; call 0x58bee0"}
  - {target: 0x1a, status: hypothesis, text: "- 数値の**min/max clamp は無い**。既存値と等しければ書込みスキップ（変更検出）、`+0x1a` に modified フラグを立てるだけ。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- → **`0x58CEB0`（SetFloat）は値を clamp せずそのまま格納**。`[確定(命令)(negative)]`"}
  - {target: 0x9C, status: hypothesis, text: "### 6. 分岐 B における E−0x9C（0xFD4 slot）の正規化"}
  - {target: 0x1c, status: hypothesis, text: "592680: cmp [esp+0x1c],1     ; E−0x9C (0xFD4 slot) < 1 ?"}
  - {target: 0x592695, status: hypothesis, text: "592685: jge 0x592695"}
  - {target: 0x57d7a0, status: hypothesis, text: "592687: call 0x57d7a0        ; viewport 比ヘルパ"}
  - {target: 0x9828c0, status: hypothesis, text: "59268c: call 0x9828c0        ; f2i"}
  - {target: 0x1c, status: hypothesis, text: "592691: mov [esp+0x1c],eax   ; E−0x9C ← f2i(aspect)"}
  - {target: 0x28, status: hypothesis, text: "592695: cmp [esp+0x28],1     ; E−0x90 (0xFD6 slot)"}
  - {target: 0x5926a4, status: hypothesis, text: "59269a: jge 0x5926a4"}
  - {target: 0x28, status: hypothesis, text: "59269c: mov [esp+0x28],0x7fffffff"}
  - {target: 0x57D7A0, status: hypothesis, text: "- `0x57D7A0`（`v741b_probe.py`）= `[0xb06c4c]`/`[0xb06c50]`（viewport 幅/高）の比 × 定数（`0xa68d70`）または既定 `[0xa688a8]` を返す **aspect ヘルパ**。"}
  - {target: 0x9C, status: hypothesis, text: "- **E−0x9C の正規化は分岐判定より前（`0x592680`）で行われる** → 分岐 A/B 両方に適用。値は「<1 なら aspect 由来、>=1 なら f2i(0xFD4) のまま」。"}
  - {target: 0xFD4, status: hypothesis, text: "- → ユーザ仮説「分岐 B で 0xFD4 slot が生のまま」は **`0xFD4 >= 1` のときに限る**。`0xFD4 < 1` では両分岐とも aspect 値。`[確定(命令)]`"}
  - {target: 0xFD8, status: hypothesis, text: "| 1 `0xFD8` の名前 | **`ishtml`**（登録あり、`0x58AB3E`） | `[確定(ESM)]` |"}
  - {target: 0xA2FAA8, status: hypothesis, text: "| 2 `0xA2FAA8` と方向 | **0.0**。`[esp+0x17] = (ishtml > 0)`。0 は未設定（0/負 → 偽） | `[確定(命令)]` |"}
  - {target: 0x14, status: hypothesis, text: "| 3 font `+0x14` | byte フラグ（v724、init 0）。**非 0 で計測スキップ**。意味は `[未確定]` | `[部分確定]`（フラグ性は確定、意味は未確定） |"}
  - {target: 0x578C10, status: hypothesis, text: "| 4 `0x578C10` | **常に AL=1**（`ret 0x10`、単一出口）。→ 分岐 B の早期終了は **死コード** | `[確定(命令)]` |"}
  - {target: 0x58CA00, status: hypothesis, text: "| 5 `0x58CA00` の clamp | **無し**（変更検出のみ）。SetFloat は値を加工しない | `[確定(命令)(negative)]` |"}
  - {target: 0x9C, status: hypothesis, text: "| 6 分岐 B の E−0x9C | 正規化は分岐**前**（`0x592680`）→ 両分岐。`>=1` で生 f2i(0xFD4)、`<1` で aspect | `[確定(命令)]` |"}
  - {target: 0x576670, status: hypothesis, text: "- **分岐 A（計測）**: `ishtml <= 0` かつ fontflag==0。`0x576670` を呼び layout 高さを E−0x8C に得て `0xFCA`（height）へ。`0xFCB`（width）← E−0x9C。"}
  - {target: 0xFCA, status: hypothesis, text: "- **分岐 B（宣言採用）**: `ishtml > 0` または fontflag!=0。計測せず `0xFCA` ← 正規化 `f2i(0xFD5)`、`0xFCB` ← E−0x9C。"}
  - {target: 0x8C, status: hypothesis, text: "- **非対称**: `E−0x8C`（高さ）の正規化（0→INT_MAX）は**分岐 B のみ**。`E−0x9C`（幅）の正規化（<1→aspect）は**分岐前**で両分岐。`0xFCB←E−0x9C` は無条件 → **分岐 B で 0xFD4 の slot が（>=1 のとき）生値のまま `0xFCB`（width）に入る**。"}
  - {target: 0xFD8, status: hypothesis, text: "- `0xFD8`=ishtml, font flag → 「明示サイズ指定時は計測せず宣言値を採用」。`0xFD5` はその条件下でのみ height として効く。"}
  - {target: 0x578C10, status: hypothesis, text: "- `0x578C10` が「条件で 0/1 を返す」という事前期待は**否定**: 単一出口で `mov al,1`（`0x578CA8`）、他の ret 無し。"}
  - {target: 0x58CA00, status: hypothesis, text: "- `0x58CA00` が clamp するという期待も**否定**: `fucompp`（比較）と `fstp [esi+4]`（格納）のみ、min/max 比較なし。"}
  - {target: 0xA2FAA8, status: hypothesis, text: "- `0xA2FAA8` が非 0 という期待は**否定**: raw `00000000`。"}
  - {target: 0x9C, status: hypothesis, text: "- E−0x9C 正規化の位置: `0x592680` < `0x5926A4`（分岐）で、分岐前に実行されることをアドレス順で確認。"}
  - {target: 0x14, status: hypothesis, text: "- font 表フラグ `+0x14` を非 0 にする writer と意味。"}
  - {target: 0x57D7A0, status: hypothesis, text: "- `0x57D7A0` の定数 `0xa68d70`/`0xa688a8` の値と、aspect が wrapwidth の代替として妥当か。"}
  - {target: 0x58CA00, status: hypothesis, text: "- `0x58CA00` 内 `0x588930`/`0x58bee0(1)` の意味（変更通知）。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `0x58CEB0` の `0x58B220`（slot 検索）が返すオブジェクトと `+0x18`（型）の妥当性。"}
  - {target: 0x8C, status: hypothesis, text: "- 前提: v740（分岐 A/B）、v739（E−0x8C read）、v724（font 表 `+0x14`）、v733（trait 名）。"}
  - {target: 0xFD8, status: hypothesis, text: "- 本便: `trait_names.tsv`（0xFD8=ishtml / 0xFCB=width / 0xFCA=height / 0xFEF=pagecount）、`0xA2FAA8`=0.0（probe）、`0x578C10` 本体（probe）、`0x58CA00` 本体（probe）、`0x57D7A0`（probe）、`0x592680`（E−0x9C 正規化位置）。"}
  - {target: 0xFCB, status: hypothesis, text: "- **canon/port 更新: 正規化は非対称。幅は分岐 B で生値が `0xFCB` に入る。分岐 B の早期終了は死コード。**"}
値表: claims.tsv#40973-41030, targets.tsv

# v741 — 分岐条件の構成要素を閉じる

- 対象: `FUN_00592390` の分岐（`0x592680`〜`0x5926B6`）と `0x58CEB0`/`0x58CA00`/`0x578C10`/`0x57D7A0`。
- 手段: `objdump_text.txt` 実読、`v741_probe.py`/`v741b_probe.py`（値取得）、`trait_names.tsv`。md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。

---

## 事実

### 1. `0xFD8` の名前

- `trait_names.tsv`: `4056(0xFD8)  ishtml  0xA6A494  0x58AB3E  0x58AB43  0x58AB4A`。**登録あり、名前 = `ishtml`**。`[確定(ESM)]`（名前表）

### 2. `0xA2FAA8` の実値・比較方向

- `v741_probe.py`: `0xA2FAA8 raw = 00000000`、float `0.0`、int 0。
- 比較点: `0x59249E call 0x588BD0`（GetFloat 0xFD8）→ `0x5924A3 fcomp [0xA2FAA8]`。`0x5924AB mov [esp+0x17],1` → `0x5924B2 test ah,0x41` → `0x5924B5 je 0x5924BB` → 不一致時 `0x5924B7 mov [esp+0x17],bl`。
- `test ah,0x41`（C0|C3）が 0（＝ greater）のときだけ `je` が成立し、値は 1 のまま。それ以外（0=equal / 負 / unordered）で 0。
- → **`[esp+0x17] = (GetFloat(ishtml) > 0.0)`**。`ishtml == 0`（未設定）と負は 0。`[確定(命令)]`

### 3. font 表エントリ `+0x14` の意味

- v724 D-3: singleton `0x576A30` の構造体 `0x18B` = `+0x00..+0x10` に font オブジェクト 5 本、**`+0x14` = byte フラグ**（ctor `0x576556 c6 46 14 00` で 0 初期化）。
- **意味は未確定**（`0x576A30()+0x14` を非 0 に立てる writer を本便で特定できず）。候補: 計測スキップ / HTML フォント指定。`[未確定]`
- 分岐では `0x5926AE call 0x576A30` → `0x5926B3 cmp bl,[eax+0x14]` → `0x5926B6 jne 0x592784`。**フラグ非 0 で計測スキップ**。`[確定(命令)]`

### 4. `0x578C10` の戻り値

- `v741_probe.py`: `0x578C10` = stdcall 4 引数（`0x578CBD  c2 10 00  ret 0x10`）、**単一出口で `0x578CA8 b0 01  mov al,1`**。
- → **常に AL=1 を返す**。呼び出し側 `0x5928A9 cmp al,bl; 0x5928AB jne 0x5928e5` は **常に成立** → 分岐 B の `0x5928AD`→`0x5928E0 jmp 0x592a46`（早期終了）は **到達しない死コード**。`[確定(命令)]`
- → v740 の「分岐 B は `0x578C10==0` で早期終了」を **撤回**。分岐 B は常に `0x5928E5`→`0x592933`/`0x592947` へ進む。

### 5. `0x58CA00` の clamp

```
58ca00: push esi ; mov esi,ecx
58ca03: fld [esi+4]          ; 既存値
58ca06: mov byte [esi+0x1a],1 ; modified フラグ
58ca0a: fld [esp+8]          ; 新値
58ca0e: fucompp              ; 既存 vs 新値 比較
58ca10: fnstsw ax ; test ah,0x44 ; jp 0x58ca1f
58ca17: cmp word [esi+0x18],0xfde ; 型==string?
58ca1d: jne 0x58ca45         ; 非 string かつ同値 → 書かない
58ca1f: ... call 0x4028d0（値を BSString 化）
58ca34: fstp [esi+4]         ; 新値を格納
58ca37: call 0x588930 ; push 1 ; call 0x58bee0
58ca45: pop esi ; ret 4
```

- 数値の**min/max clamp は無い**。既存値と等しければ書込みスキップ（変更検出）、`+0x1a` に modified フラグを立てるだけ。
- → **`0x58CEB0`（SetFloat）は値を clamp せずそのまま格納**。`[確定(命令)(negative)]`

### 6. 分岐 B における E−0x9C（0xFD4 slot）の正規化

```
592680: cmp [esp+0x1c],1     ; E−0x9C (0xFD4 slot) < 1 ?
592685: jge 0x592695
592687: call 0x57d7a0        ; viewport 比ヘルパ
59268c: call 0x9828c0        ; f2i
592691: mov [esp+0x1c],eax   ; E−0x9C ← f2i(aspect)
592695: cmp [esp+0x28],1     ; E−0x90 (0xFD6 slot)
59269a: jge 0x5926a4
59269c: mov [esp+0x28],0x7fffffff
```

- `0x57D7A0`（`v741b_probe.py`）= `[0xb06c4c]`/`[0xb06c50]`（viewport 幅/高）の比 × 定数（`0xa68d70`）または既定 `[0xa688a8]` を返す **aspect ヘルパ**。
- **E−0x9C の正規化は分岐判定より前（`0x592680`）で行われる** → 分岐 A/B 両方に適用。値は「<1 なら aspect 由来、>=1 なら f2i(0xFD4) のまま」。
- → ユーザ仮説「分岐 B で 0xFD4 slot が生のまま」は **`0xFD4 >= 1` のときに限る**。`0xFD4 < 1` では両分岐とも aspect 値。`[確定(命令)]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 `0xFD8` の名前 | **`ishtml`**（登録あり、`0x58AB3E`） | `[確定(ESM)]` |
| 2 `0xA2FAA8` と方向 | **0.0**。`[esp+0x17] = (ishtml > 0)`。0 は未設定（0/負 → 偽） | `[確定(命令)]` |
| 3 font `+0x14` | byte フラグ（v724、init 0）。**非 0 で計測スキップ**。意味は `[未確定]` | `[部分確定]`（フラグ性は確定、意味は未確定） |
| 4 `0x578C10` | **常に AL=1**（`ret 0x10`、単一出口）。→ 分岐 B の早期終了は **死コード** | `[確定(命令)]` |
| 5 `0x58CA00` の clamp | **無し**（変更検出のみ）。SetFloat は値を加工しない | `[確定(命令)(negative)]` |
| 6 分岐 B の E−0x9C | 正規化は分岐**前**（`0x592680`）→ 両分岐。`>=1` で生 f2i(0xFD4)、`<1` で aspect | `[確定(命令)]` |

### 統合解釈

- **分岐 A（計測）**: `ishtml <= 0` かつ fontflag==0。`0x576670` を呼び layout 高さを E−0x8C に得て `0xFCA`（height）へ。`0xFCB`（width）← E−0x9C。
- **分岐 B（宣言採用）**: `ishtml > 0` または fontflag!=0。計測せず `0xFCA` ← 正規化 `f2i(0xFD5)`、`0xFCB` ← E−0x9C。
- **非対称**: `E−0x8C`（高さ）の正規化（0→INT_MAX）は**分岐 B のみ**。`E−0x9C`（幅）の正規化（<1→aspect）は**分岐前**で両分岐。`0xFCB←E−0x9C` は無条件 → **分岐 B で 0xFD4 の slot が（>=1 のとき）生値のまま `0xFCB`（width）に入る**。
- `0xFD8`=ishtml, font flag → 「明示サイズ指定時は計測せず宣言値を採用」。`0xFD5` はその条件下でのみ height として効く。

---

## 陰性対照

- `0x578C10` が「条件で 0/1 を返す」という事前期待は**否定**: 単一出口で `mov al,1`（`0x578CA8`）、他の ret 無し。
- `0x58CA00` が clamp するという期待も**否定**: `fucompp`（比較）と `fstp [esi+4]`（格納）のみ、min/max 比較なし。
- `0xA2FAA8` が非 0 という期待は**否定**: raw `00000000`。
- E−0x9C 正規化の位置: `0x592680` < `0x5926A4`（分岐）で、分岐前に実行されることをアドレス順で確認。

---

## 未確認

- font 表フラグ `+0x14` を非 0 にする writer と意味。
- `0x57D7A0` の定数 `0xa68d70`/`0xa688a8` の値と、aspect が wrapwidth の代替として妥当か。
- `0x58CA00` 内 `0x588930`/`0x58bee0(1)` の意味（変更通知）。
- `0x58CEB0` の `0x58B220`（slot 検索）が返すオブジェクトと `+0x18`（型）の妥当性。

---

## 来歴

- 前提: v740（分岐 A/B）、v739（E−0x8C read）、v724（font 表 `+0x14`）、v733（trait 名）。
- 本便: `trait_names.tsv`（0xFD8=ishtml / 0xFCB=width / 0xFCA=height / 0xFEF=pagecount）、`0xA2FAA8`=0.0（probe）、`0x578C10` 本体（probe）、`0x58CA00` 本体（probe）、`0x57D7A0`（probe）、`0x592680`（E−0x9C 正規化位置）。
- **canon/port 更新: 正規化は非対称。幅は分岐 B で生値が `0xFCB` に入る。分岐 B の早期終了は死コード。**