id: v734
title: v734 `0xFD5`(wraplimit) の強制点
claim: よって 0x592402 は 0x20-0xBC=-0x9C（0xFD4 局所）、0x592417 は 0x30-0xBC=-0x8C（0xFD5 局所）。v721 の store 表（0xFD4=E−0x9C / 0xFD5=E−0x8C / 0xFD6=E−0x90）と一致。[確定(命令)]
status: confirmed
kind: 確定
targets: 0xFD5, 0xFD4, 0xfd6, 0x58b363, 0x576670, 0x58B33B, 0xfd8, 0x575610, 0x578C10, 0x588BD0, 0x58AE5D, 0x5923FB
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0xFD5, status: hypothesis, text: "# v734 `0xFD5`(wraplimit) の強制点"}
  - {target: 0xFD5, status: hypothesis, text: "- `push 0xFD5`（`68 D5 0F 00 00`）: **2 site のみ**"}
  - {target: 0x58AE5D, status: hypothesis, text: "- `0x58AE5D` 登録器（v733、name `wraplimit`）"}
  - {target: 0x5923FB, status: hypothesis, text: "- `0x5923FB` render `FUN_00592390`（TileText vtable slot+08）"}
  - {target: 0xFD5, status: hypothesis, text: "- `cmp esi,0xFD5`（`81 FE D5 0F 00 00`）: **1 site** `0x58B33B`"}
  - {target: 0x58AE5D, status: hypothesis, text: "| 登録 | `0x58AE5D` | v733 の名前表（`push id; push name; call 0x58A0A0`） |"}
  - {target: 0x5923FB, status: hypothesis, text: "| getter | `0x5923FB` | 直後 `call 0x588BD0`（GetFloat, `ret 4`） |"}
  - {target: 0x588B80, status: hypothesis, text: "| 存在チェック | なし | `0x588B80` へ `0xFD5` を渡す site は 0 |"}
  - {target: 0x58CEB0, status: hypothesis, text: "| setter | なし | `0x58CEB0` / `0x58CED0` へ `0xFD5` を渡す site は 0 |"}
  - {target: 0x58B33B, status: hypothesis, text: "| その他 | `0x58B33B` | setter 関数 `0x58B2F0` の再レイアウト分岐 |"}
  - {target: 0xfd5, status: hypothesis, text: "5923fb push 0xfd5"}
  - {target: 0x20, status: hypothesis, text: "592402 mov  [esp+0x20],eax    ; 直前の 0xFD4 f2i を格納"}
  - {target: 0x588bd0, status: hypothesis, text: "592406 call 0x588bd0          ; GetFloat(0xFD5)  ret 4"}
  - {target: 0x9828c0, status: hypothesis, text: "59240b call 0x9828c0          ; f2i             ret 0"}
  - {target: 0xfd6, status: hypothesis, text: "592410 push 0xfd6"}
  - {target: 0x30, status: hypothesis, text: "592417 mov  [esp+0x30],eax    ; 0xFD5 の f2i を格納"}
  - {target: 0x98, status: hypothesis, text: "- `E` を entry esp とすると、prologue（`push -1` / `push SEH` / `push fs:0` / `sub esp,0x98` / `push ebx,ebp,esi,edi` / `push cookie`）で **D=0xB8**。`push 0xfd5` で D=0xBC。"}
  - {target: 0x592402, status: hypothesis, text: "- よって `0x592402` は `0x20-0xBC=-0x9C`（0xFD4 局所）、`0x592417` は `0x30-0xBC=-0x8C`（0xFD5 局所）。v721 の store 表（`0xFD4`=E−0x9C / `0xFD5`=E−0x8C / `0xFD6`=E−0x90）と一致。`[確定(命令)]`"}
  - {target: 0x8C, status: hypothesis, text: "### getter 値の消費（E−0x8C の全アクセス）"}
  - {target: 0x592417, status: hypothesis, text: "- `0x592417` store（上）。"}
  - {target: 0x5926FC, status: hypothesis, text: "- `0x5926FC lea ecx,[esp+0x44]`（D=0xD0 → `0x44-0xD0=-0x8C`）: 9 引数 call `0x576670` の **arg3 ポインタ**。"}
  - {target: 0x592822, status: hypothesis, text: "- `0x592822 mov ecx,[esp+0x2c]`（D=0xB8 → `0x2c-0xB8=-0x8C`）: `cmp ecx,ebx` で 0 なら INT_MAX に clamp し、引数ブロック `[esp+0x8c]` へ複写。"}
  - {target: 0x592909, status: hypothesis, text: "- `0x592909` 付近の store は D が 0xB8/0xC0 に分裂するためスロット同一性は `[未確定]`（本裁定の結論には使わない）。"}
  - {target: 0x592390, status: hypothesis, text: "- render `0x592390..0x592A5F`（510 命令）に `cmp ...,0xA`（改行 `\\n` との比較）は **0 件**。`[確定(命令)]`"}
  - {target: 0x576670, status: hypothesis, text: "### `0x576670` への引数（arg3 = E−0x8C の確認）"}
  - {target: 0x1, status: hypothesis, text: "5926e9 push 0x1                 ; arg9"}
  - {target: 0x50, status: hypothesis, text: "5926ef push lea [esp+0x50]      ; arg8 = E-0x6C"}
  - {target: 0xa, status: hypothesis, text: "5926f0 push 0xa                 ; arg7 = 10"}
  - {target: 0x84, status: hypothesis, text: "5926f2 push edx                 ; arg6 = E-0x84 (justify 0xFD1)"}
  - {target: 0x90, status: hypothesis, text: "5926fa push eax                 ; arg5 = E-0x90 (wraplines 0xFD6)"}
  - {target: 0x44, status: hypothesis, text: "5926fc push lea [esp+0x44]      ; arg3 = E-0x8C (wraplimit 0xFD5)  D=0xD0"}
  - {target: 0x38, status: hypothesis, text: "592701 push lea [esp+0x38]      ; arg2 = E-0x9C (wrapwidth 0xFD4)"}
  - {target: 0x40, status: hypothesis, text: "592706 push lea [esp+0x40]      ; arg1 = E-0x98"}
  - {target: 0x576670, status: hypothesis, text: "592714 call 0x576670            ; ret 0x24（9 引数）"}
  - {target: 0x24, status: hypothesis, text: "- 9 push の後 `ret 0x24`。arg3 の `lea` はちょうど `E−0x8C` を指す。`[確定(命令)]`"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670` は `0x5766ba mov esi,[esp+0x7c]`（=arg3）、`0x5766be cmp [esi],ebx` / `0x5766c6 mov [esi],0x7fffffff` で **`*arg3` を 0→INT_MAX に clamp** し、`0x576705 mov eax,[esi]` → `0x576708 push eax` で ctor `0x575610` の第 2 引数へ渡す。`[確定(命令)]`"}
  - {target: 0x575610, status: hypothesis, text: "- ctor `0x575610` は `[esi+0xc]=arg2`（B-1a）。`0x575B40` は `+0xc` を**カウンタ比較に一切使わない**（B-1d の `[確定(命令)(negative)]`、本便では再走していない）。tail は ctor+0xc を arg3 へ書き戻す（B-1d）。"}
  - {target: 0xFD5, status: hypothesis, text: "- → `0xFD5` は「読んで渡す」が、**行数上限として行送りを止める比較には使われない**。"}
  - {target: 0x8C, status: hypothesis, text: "- 670 の arg3 書き戻し（B-1d）により、復帰後の E−0x8C は入力 `wraplimit` ではなくレイアウト結果に置き換わる。"}
  - {target: 0x592947, status: hypothesis, text: "- `0x592947 fild [esp+0x2c]`（D=0xB8）→ `0x592951 push 0xFCA` → `SetFloat` で **height(0xFCA)** に再設定。同型で `0x592933 fild [esp+0x1c]`（E−0x9C）→ `0xFCB`(width)。`[部分確定]`（`0x59277d call eax` の ret を 8 とすると D=0xB8 で整合。ret が異なれば局所対応がずれる）"}
  - {target: 0xFD5, status: hypothesis, text: "### setter 側 `cmp esi,0xFD5`（0x58B33B）"}
  - {target: 0xa379b4, status: hypothesis, text: "58b2f0 fld  [0xa379b4]"}
  - {target: 0xfad, status: hypothesis, text: "58b2fc cmp  esi,0xfad ; ..."}
  - {target: 0xfab, status: hypothesis, text: "58b317 cmp  esi,0xfab ; je 0x58b562"}
  - {target: 0xfd4, status: hypothesis, text: "58b333 cmp  esi,0xfd4 ; je 0x58b363"}
  - {target: 0xfd5, status: hypothesis, text: "58b33b cmp  esi,0xfd5 ; je 0x58b363"}
  - {target: 0xfd6, status: hypothesis, text: "58b343 cmp  esi,0xfd6 ; je 0x58b363"}
  - {target: 0xfd7, status: hypothesis, text: "58b34b cmp  esi,0xfd7 ; je 0x58b363"}
  - {target: 0xfd8, status: hypothesis, text: "58b353 cmp  esi,0xfd8 ; je 0x58b363"}
  - {target: 0xfd3, status: hypothesis, text: "58b35b cmp  esi,0xfd3 ; jne 0x58b36f"}
  - {target: 0x2c, status: hypothesis, text: "58b363 or   [edi+0x2c],0x2"}
  - {target: 0xFD3, status: hypothesis, text: "- 0xFD3〜0xFD8 のいずれかを設定すると `[edi+0x2C] |= 2`（再レイアウト要求）して返るだけ。**行数カウンタとの比較ではない**。`[確定(命令)]`"}
  - {target: 0xFD5, status: hypothesis, text: "- 条件1（`push 0xFD5` の全 site 分類）: PASS（2 site: 登録 1、getter 1。exists/setter 0）"}
  - {target: 0xFD5, status: hypothesis, text: "- 条件2（`cmp 0xFD5` の分類）: PASS（1 site、setter の再レイアウト分岐）"}
  - {target: 0xA, status: hypothesis, text: "- 条件3（getter 所属関数内の改行比較）: PASS（`cmp ...,0xA` 0 件）"}
  - {target: 0xFD5, status: hypothesis, text: "- 条件5（強制点の有無）: **なし** `[確定(命令)(negative)]`。`0xFD5` を行数上限として比較する命令は `.text` に存在しない。"}
  - {target: 0xFD5, status: hypothesis, text: "- **扱い**: `0xFD5` は「入力は clamp 付き初期値、出力はレイアウト結果」の **inout メトリクス**。B-2 設計の `wraplimit` 入力は外す。書き戻し（height）はメトリクスとして扱う。"}
  - {target: 0xFD4, status: hypothesis, text: "- 同じバイト走査で `push 0xFD4`=8 site、`push 0xFD6`=2 site、`push 0xFDE`=163 site を検出。`0xFD5` の 2 site は走査漏れではない。"}
  - {target: 0xFD4, status: hypothesis, text: "- `cmp esi` 形は `0xFD4`/`0xFD5`/`0xFD6`/`0xFD7`/`0xFD8` がすべて `0x58B3xx` 帯に 1 個ずつ。`0xFD5` だけ特別扱いされていない（setter の再レイアウト群の一員）。"}
  - {target: 0xFD4, status: hypothesis, text: "- `0xFD4`(wrapwidth) は render 以外に 6 site（`0x592FEF` / `0x5A1646` / `0x5C2764` / `0x5D40FD` / `0x5D75CD` / `0x5DD04E`）で読まれるが、`0xFD5` は 0。wraplimit は特定 render 1 経路の inout 専用。"}
  - {target: 0x578C10, status: hypothesis, text: "- `0x578C10`（render が clamp 済み E−0x8C を含む引数ブロックを渡す、`ret 0x10`）の内部が行数上限として使うか。0x578C10 自体は `0x578CBD ret 0x10` までの小さな関数で `cmp ...,0xA` を持たないが、呼び先 `0x578960` の内部は未確認。本裁定は「getter 所属関数（render）内」の検査に限定した。"}
  - {target: 0x592909, status: hypothesis, text: "- `0x592909` 付近の store のスロット同一性（D 分裂）。"}
  - {target: 0xc, status: hypothesis, text: "- 575B40 の `+0xc` の**読み**の全量（B-1d は「カウンタ比較に出ない」ことの negative。他の用途での読みは未列挙）。"}
値表: claims.tsv#40330-40392, targets.tsv

# v734 `0xFD5`(wraplimit) の強制点

## 事実

### 全出現（`.text` バイト走査、索引と独立）
- `push 0xFD5`（`68 D5 0F 00 00`）: **2 site のみ**
  - `0x58AE5D` 登録器（v733、name `wraplimit`）
  - `0x5923FB` render `FUN_00592390`（TileText vtable slot+08）
- `cmp esi,0xFD5`（`81 FE D5 0F 00 00`）: **1 site** `0x58B33B`
- 分類:

| 種別 | site | 根拠 |
|---|---|---|
| 登録 | `0x58AE5D` | v733 の名前表（`push id; push name; call 0x58A0A0`） |
| getter | `0x5923FB` | 直後 `call 0x588BD0`（GetFloat, `ret 4`） |
| 存在チェック | なし | `0x588B80` へ `0xFD5` を渡す site は 0 |
| setter | なし | `0x58CEB0` / `0x58CED0` へ `0xFD5` を渡す site は 0 |
| その他 | `0x58B33B` | setter 関数 `0x58B2F0` の再レイアウト分岐 |

### render の getter と格納先
```
5923fb push 0xfd5
592400 mov  ecx,esi
592402 mov  [esp+0x20],eax    ; 直前の 0xFD4 f2i を格納
592406 call 0x588bd0          ; GetFloat(0xFD5)  ret 4
59240b call 0x9828c0          ; f2i             ret 0
592410 push 0xfd6
592415 mov  ecx,esi
592417 mov  [esp+0x30],eax    ; 0xFD5 の f2i を格納
```

- `E` を entry esp とすると、prologue（`push -1` / `push SEH` / `push fs:0` / `sub esp,0x98` / `push ebx,ebp,esi,edi` / `push cookie`）で **D=0xB8**。`push 0xfd5` で D=0xBC。
- よって `0x592402` は `0x20-0xBC=-0x9C`（0xFD4 局所）、`0x592417` は `0x30-0xBC=-0x8C`（0xFD5 局所）。v721 の store 表（`0xFD4`=E−0x9C / `0xFD5`=E−0x8C / `0xFD6`=E−0x90）と一致。`[確定(命令)]`

### getter 値の消費（E−0x8C の全アクセス）
- `0x592417` store（上）。
- `0x5926FC lea ecx,[esp+0x44]`（D=0xD0 → `0x44-0xD0=-0x8C`）: 9 引数 call `0x576670` の **arg3 ポインタ**。
- `0x592822 mov ecx,[esp+0x2c]`（D=0xB8 → `0x2c-0xB8=-0x8C`）: `cmp ecx,ebx` で 0 なら INT_MAX に clamp し、引数ブロック `[esp+0x8c]` へ複写。
- `0x592909` 付近の store は D が 0xB8/0xC0 に分裂するためスロット同一性は `[未確定]`（本裁定の結論には使わない）。
- render `0x592390..0x592A5F`（510 命令）に `cmp ...,0xA`（改行 `\n` との比較）は **0 件**。`[確定(命令)]`

### `0x576670` への引数（arg3 = E−0x8C の確認）
```
5926e9 push 0x1                 ; arg9
5926ef push lea [esp+0x50]      ; arg8 = E-0x6C
5926f0 push 0xa                 ; arg7 = 10
5926f2 push edx                 ; arg6 = E-0x84 (justify 0xFD1)
5926fa push eax                 ; arg5 = E-0x90 (wraplines 0xFD6)
5926fb push ebx                 ; arg4 = 0
5926fc push lea [esp+0x44]      ; arg3 = E-0x8C (wraplimit 0xFD5)  D=0xD0
592701 push lea [esp+0x38]      ; arg2 = E-0x9C (wrapwidth 0xFD4)
592706 push lea [esp+0x40]      ; arg1 = E-0x98
592714 call 0x576670            ; ret 0x24（9 引数）
```
- 9 push の後 `ret 0x24`。arg3 の `lea` はちょうど `E−0x8C` を指す。`[確定(命令)]`
- `0x576670` は `0x5766ba mov esi,[esp+0x7c]`（=arg3）、`0x5766be cmp [esi],ebx` / `0x5766c6 mov [esi],0x7fffffff` で **`*arg3` を 0→INT_MAX に clamp** し、`0x576705 mov eax,[esi]` → `0x576708 push eax` で ctor `0x575610` の第 2 引数へ渡す。`[確定(命令)]`
- ctor `0x575610` は `[esi+0xc]=arg2`（B-1a）。`0x575B40` は `+0xc` を**カウンタ比較に一切使わない**（B-1d の `[確定(命令)(negative)]`、本便では再走していない）。tail は ctor+0xc を arg3 へ書き戻す（B-1d）。
- → `0xFD5` は「読んで渡す」が、**行数上限として行送りを止める比較には使われない**。

### 670 復帰後の書き戻し
- 670 の arg3 書き戻し（B-1d）により、復帰後の E−0x8C は入力 `wraplimit` ではなくレイアウト結果に置き換わる。
- `0x592947 fild [esp+0x2c]`（D=0xB8）→ `0x592951 push 0xFCA` → `SetFloat` で **height(0xFCA)** に再設定。同型で `0x592933 fild [esp+0x1c]`（E−0x9C）→ `0xFCB`(width)。`[部分確定]`（`0x59277d call eax` の ret を 8 とすると D=0xB8 で整合。ret が異なれば局所対応がずれる）

### setter 側 `cmp esi,0xFD5`（0x58B33B）
```
58b2f0 fld  [0xa379b4]
58b2fc cmp  esi,0xfad ; ...
58b317 cmp  esi,0xfab ; je 0x58b562
58b333 cmp  esi,0xfd4 ; je 0x58b363
58b33b cmp  esi,0xfd5 ; je 0x58b363
58b343 cmp  esi,0xfd6 ; je 0x58b363
58b34b cmp  esi,0xfd7 ; je 0x58b363
58b353 cmp  esi,0xfd8 ; je 0x58b363
58b35b cmp  esi,0xfd3 ; jne 0x58b36f
58b363 or   [edi+0x2c],0x2
58b367 mov  eax,edi
```
- 0xFD3〜0xFD8 のいずれかを設定すると `[edi+0x2C] |= 2`（再レイアウト要求）して返るだけ。**行数カウンタとの比較ではない**。`[確定(命令)]`

## 判定
- 条件1（`push 0xFD5` の全 site 分類）: PASS（2 site: 登録 1、getter 1。exists/setter 0）
- 条件2（`cmp 0xFD5` の分類）: PASS（1 site、setter の再レイアウト分岐）
- 条件3（getter 所属関数内の改行比較）: PASS（`cmp ...,0xA` 0 件）
- 条件4（575B40 のカウンタ比較）: PASS（B-1d の negative を引用。再走なし）
- 条件5（強制点の有無）: **なし** `[確定(命令)(negative)]`。`0xFD5` を行数上限として比較する命令は `.text` に存在しない。
- **扱い**: `0xFD5` は「入力は clamp 付き初期値、出力はレイアウト結果」の **inout メトリクス**。B-2 設計の `wraplimit` 入力は外す。書き戻し（height）はメトリクスとして扱う。

## 陰性対照
- 同じバイト走査で `push 0xFD4`=8 site、`push 0xFD6`=2 site、`push 0xFDE`=163 site を検出。`0xFD5` の 2 site は走査漏れではない。
- `cmp esi` 形は `0xFD4`/`0xFD5`/`0xFD6`/`0xFD7`/`0xFD8` がすべて `0x58B3xx` 帯に 1 個ずつ。`0xFD5` だけ特別扱いされていない（setter の再レイアウト群の一員）。
- `0xFD4`(wrapwidth) は render 以外に 6 site（`0x592FEF` / `0x5A1646` / `0x5C2764` / `0x5D40FD` / `0x5D75CD` / `0x5DD04E`）で読まれるが、`0xFD5` は 0。wraplimit は特定 render 1 経路の inout 専用。

## 未確定
- `0x578C10`（render が clamp 済み E−0x8C を含む引数ブロックを渡す、`ret 0x10`）の内部が行数上限として使うか。0x578C10 自体は `0x578CBD ret 0x10` までの小さな関数で `cmp ...,0xA` を持たないが、呼び先 `0x578960` の内部は未確認。本裁定は「getter 所属関数（render）内」の検査に限定した。
- `0x592909` 付近の store のスロット同一性（D 分裂）。
- 575B40 の `+0xc` の**読み**の全量（B-1d は「カウンタ比較に出ない」ことの negative。他の用途での読みは未列挙）。
