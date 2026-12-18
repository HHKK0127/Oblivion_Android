id: v638b
title: v638 — #210 の hair / eyes リストと hair color パレットの出所裁定
claim: 手法の開示**: Ghidra MCP（127.0.0.1:8089）は本裁定の時点で**不在**（Get-NetTCPConnection -LocalPort 8089 で listen 無し、
status: confirmed
kind: 裁定
targets: 0xfb3, 0x51FFD0, 0x1208F, 0x519D20, 0x51ED80, 0x51FE80, 0x5C89D1, 0xa468fc, 0x000F436A, 0x001E1F40, 0x001F1F21, 0x00222C31
evidence: 確定(命令), 部分確定
part: b
created: 2026-11-30
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、image base `0x400000`）と"}
  - {target: 0x5308E, status: hypothesis, text: "| 0x5308E | 0 | 0 |"}
  - {target: 0x1208F, status: hypothesis, text: "| 0x1208F | 14 | 1 |"}
  - {target: 0x1208E, status: hypothesis, text: "| 0x1208E | 15 | 1 |"}
  - {target: 0x19, status: hypothesis, text: "| 0x19 | 0 | 1 |"}
  - {target: 0x38010, status: hypothesis, text: "| 0x38010 | 3 | 1 |"}
  - {target: 0x23FE9, status: hypothesis, text: "| 0x23FE9 (Argonian) | 6 | 1 |"}
  - {target: 0x224FD, status: hypothesis, text: "| 0x224FD | 18 | 4 |"}
  - {target: 0x224FC, status: hypothesis, text: "| 0x224FC | 18 | 4 |"}
  - {target: 0x223C8, status: hypothesis, text: "| 0x223C8 | 22 | 4 |"}
  - {target: 0x223C7, status: hypothesis, text: "| 0x223C7 | 9 | 1 |"}
  - {target: 0x191C1, status: hypothesis, text: "| 0x191C1 | 22 | 2 |"}
  - {target: 0x191C0, status: hypothesis, text: "| 0x191C0 | 10 | 1 |"}
  - {target: 0x19204, status: hypothesis, text: "| 0x19204 | 22 | 3 |"}
  - {target: 0xD43, status: hypothesis, text: "| 0xD43 | 20 | 3 |"}
  - {target: 0x907, status: hypothesis, text: "| 0x907 | 18 | 3 |"}
  - {target: 0x1208F, status: hypothesis, text: "- HNAM の中身は FormID 連続（例 0x1208F: `0x18A891, 0x690C2, 0x690BB, 0x1DA83, 0x1DA82, 0x690C1, …`）。**全件が `HAIR` レコードに解決**（15 レコード・全 204 エントリ）。"}
  - {target: 0xB33A98, status: hypothesis, text: "上表のとおり。#199 の「`[0xB33A98]+0x3C` の TESEyes フォーム」は実行時ポインタで、**ESM 側の出所は `RACE.ENAM`**。"}
  - {target: 0xA639BC, status: hypothesis, text: "- 名前テーブル: `.rdata` VA `0xA639BC`(iHairColor00) … `0xA63AAC`(iHairColor15)（各 16 B で連続）。ファイル offset 6,695,868。"}
  - {target: 0x00, status: hypothesis, text: "PUSH 0x00??R G B   ; 既定値"}
  - {target: 0x007E7E7E, status: hypothesis, text: "| 00 | iHairColor00 | 0x007E7E7E | (126,126,126) | Bright Grey |"}
  - {target: 0x00373739, status: hypothesis, text: "| 01 | iHairColor01 | 0x00373739 | (57,55,55) | Charcoal |"}
  - {target: 0x001F1F21, status: hypothesis, text: "| 02 | iHairColor02 | 0x001F1F21 | (33,31,31) | Black |"}
  - {target: 0x0041727A, status: hypothesis, text: "| 03 | iHairColor03 | 0x0041727A | (122,114,65) | Bright Blonde |"}
  - {target: 0x00476C85, status: hypothesis, text: "| 04 | iHairColor04 | 0x00476C85 | (133,108,71) | Rose Blonde |"}
  - {target: 0x0036495C, status: hypothesis, text: "| 05 | iHairColor05 | 0x0036495C | (92,73,54) | Light Brown |"}
  - {target: 0x0033474D, status: hypothesis, text: "| 06 | iHairColor06 | 0x0033474D | (77,71,51) | Cool Brown |"}
  - {target: 0x002B2F4D, status: hypothesis, text: "| 07 | iHairColor07 | 0x002B2F4D | (77,47,43) | Auburn |"}
  - {target: 0x002D3E66, status: hypothesis, text: "| 08 | iHairColor08 | 0x002D3E66 | (102,62,45) | Copper |"}
  - {target: 0x00416A81, status: hypothesis, text: "| 09 | iHairColor09 | 0x00416A81 | (129,106,65) | Golden Blonde |"}
  - {target: 0x000F436A, status: hypothesis, text: "| 10 | iHairColor10 | 0x000F436A | (106,67,15) | Bright Copper |"}
  - {target: 0x001E1F40, status: hypothesis, text: "| 11 | iHairColor11 | 0x001E1F40 | (64,31,30) | Mahogany |"}
  - {target: 0x002D2322, status: hypothesis, text: "| 12 | iHairColor12 | 0x002D2322 | (34,35,45) | Blue Black |"}
  - {target: 0x00222C31, status: hypothesis, text: "| 13 | iHairColor13 | 0x00222C31 | (49,44,34) | Dark Brown |"}
  - {target: 0x006E6E6E, status: hypothesis, text: "| 14 | iHairColor14 | 0x006E6E6E | (110,110,110) | Grey |"}
  - {target: 0x0052667C, status: hypothesis, text: "| 15 | iHairColor15 | 0x0052667C | (124,102,82) | Satin Blonde |"}
  - {target: 0x00, status: hypothesis, text: "- **符号順の裁定**: 生 u32 を `0x00RRGGBB` と読むと「Bright Blonde = (65,114,122)（青緑）」「Satin Blonde = (82,102,124)（青）」となり色名と矛盾する。"}
  - {target: 0x00BB, status: hypothesis, text: "`0x00BBGGR R`（＝Windows COLORREF 順、下位バイトが R）で読むと上表のとおり全件が色名と整合する → **パック順は `R | G<<8 | B<<16`** `[部分確定]`（色名との整合で。実際の適用時の分解順は未確認）。"}
  - {target: 005c7ba0, status: hypothesis, text: "- 215 Hair Color の max は `FUN_005c7ba0` の `0x5C89D1: fld dword [0xa468fc]` → `0x5C89DB: push 0xfb3`（＝15.0f、#206 の記載と一致）`[確定(命令)]`。"}
  - {target: 0051fe80, status: hypothesis, text: "| `FUN_0051fe80` @0x51FE80 | `mov al,[ecx+0x48] / and al,1 / ret` | `[+0x48]` bit0 |"}
  - {target: 0x51FE90, status: hypothesis, text: "| 隣 @0x51FE90 | `movzx eax,[ecx+0x48] / shr eax,3 / and al,1 / ret` | `[+0x48]` bit3 |"}
  - {target: 00519d20, status: hypothesis, text: "| `FUN_00519d20` @0x519D20 | `cmp byte [ecx+4],0x23 / jne → or eax,-1`；`movzx eax,[ecx+0x28] / and eax,1 / ret` | **`[form+4]==0x23` のとき `[+0x28]` bit0、それ以外は -1(0xFFFFFFFF)** |"}
  - {target: 0051ed80, status: hypothesis, text: "| `FUN_0051ed80` @0x51ED80 | `mov al,[ecx+0x30] / and al,1 / ret` | `[+0x30]` bit0 |"}
  - {target: 0051ffd0, status: hypothesis, text: "### `FUN_0051ffd0(hair, arg)`（hair の適格判定）@0x51FFD0"}
  - {target: 0xc, status: hypothesis, text: "mov ecx, [esp+0xc]          ; arg  （リスト所有者）"}
  - {target: 0xe8, status: hypothesis, text: "mov eax,[ecx+0xe8] / add eax,0x8c        ; リスト先頭 = (arg+0xE8) + 0x8C"}
  - {target: 0x519d20, status: hypothesis, text: "call 0x519d20               ; ecx は arg のまま（ループで不変）→ FUN_00519d20(arg)"}
  - {target: 0x48, status: hypothesis, text: "sub eax,0 / je  → r==0 → test byte [esi+0x48], 2"}
  - {target: 0x48, status: hypothesis, text: "→ r==1 → test byte [esi+0x48], 4"}
  - {target: 00519d20, status: hypothesis, text: "要約: **リスト所属 && `FUN_00519d20(arg)` の 0/1 で `[hair+0x48]` の bit1/bit2 を選び、"}
  - {target: 00519d20, status: hypothesis, text: "立っていれば除外・下がっていれば適格。`FUN_00519d20(arg)==-1`（`[arg+4]!=0x23`）なら必ず除外。**"}
  - {target: 005c7ba0, status: hypothesis, text: "### カウントと min/max の書き込み `FUN_005c7ba0`（0x5C7FA0 起点の関数内）"}
  - {target: 0x5C7F53, status: hypothesis, text: "- **Eyes**: `0x5C7F53 fldz` → `push 0xfb2`（min=0）／`0x5C7FBC add ebp,-1` → `fild` → `push 0xfb3`（max=件数−1）`[確定(命令)]`"}
  - {target: 0x5C8316, status: hypothesis, text: "- **min=0 と max=count−1 の対**: `0x5C8316 fldz` + `0x5C8383 mov ecx,[esp+0x14] / add ecx,-1 / fild / push 0xfb3`、"}
  - {target: 0x5C87A8, status: hypothesis, text: "`0x5C87A8` + `0x5C8815 add edx,-1`、`0x5C8968` + `0x5C89D1 fld [0xa468fc]`(=15.0)、`0x5C8E25` + `0x5C8E8E fld1`"}
  - {target: 0x5C82A5, status: hypothesis, text: "- **カウントループの一例**: `0x5C82A5: test byte [ebp+0x70],1 / je / add dword [esp+0x14],1`（**この行の述語は `[+0x70]` bit0**）"}
  - {target: 0x5C84CC, status: hypothesis, text: "- **別ループ**: `0x5C84CC call 0x51fe80` → `0x5C84E0 call 0x51ffd0`（`mov ecx,[esp+0x18]; push ecx; mov ecx,ebp`＝"}
  - {target: 0051ffd0, status: hypothesis, text: "`FUN_0051ffd0(hair, arg)`）→ 1 のとき `0x5C84ED cmp [esp+0x14],0` が 0 なら user6(0xFB4) に hair 名を書き、"}
  - {target: 0x5C85AD, status: hypothesis, text: "**`0x5C85AD mov [esi+0x870],ebx`（Style index を 0 にリセット）**"}
  - {target: 0x5C8483, status: hypothesis, text: "- `0x5C8483 mov eax,[edx+0xe8] / add eax,0x8c` で**リストの構造（`(arg+0xE8)+0x8C`）が呼び出し側でも一致** `[確定(命令)]`"}
  - {target: 00519d20, status: hypothesis, text: "- 条件3 性別ごとの件数を出す根拠: **部分確定** — 述語とカウント式は命令で出た（§4）。ただし **「性別」の入力元が未同定**（`FUN_00519d20(arg)` の arg が race か player か、`[arg+4]==0x23` が何の型判定かが未確定）。"}
  - {target: 0xFB3, status: hypothesis, text: "- 条件5 Style max の式: **PASS** — `件数 − 1`（`add ecx,-1 / fild / UpdateFloat(0xFB3)`、min は `fldz`＝0）。"}
  - {target: 0x23, status: hypothesis, text: "1. **`[arg+4] == 0x23` が何の型判定か**（0x23 が RACE の formType か、arg が race か player か）。-1 経路が「リスト所有者が期待型でない＝除外」なら、性別判定の入力元もここで決まる `[不確定]`。"}
  - {target: 0x48, status: hypothesis, text: "2. **`[hair+0x48]` bit0/1/2/3、`[+0x70]` bit0、`[eye+0x30]` bit0、`[eye+0x1d0]` の意味**（male/female・playable のどれかとみられるが命令だけでは決まらない）`[不確定]`。"}
  - {target: 0xb38f70, status: hypothesis, text: "3. **どの min/max 対がどの行（Main/Race/Face/Shape/Tone/…）に対応するか**。pane グローバル（`0xb38f70/78/88/90/b8/a8`、`0xb39330`）と行の対応が未マップ `[不確定]`。"}
  - {target: 0x5F6D16, status: hypothesis, text: "4. **`iHairColor00..15` の値が実際にどこへ使われるか**（`0x5F6D16` 帯の init 以外の読み手）`[不確定]`。"}
  - {target: 0x51FFD0, status: hypothesis, text: "python tmp/disasm.py 0x51FFD0 0x51ED80   # 述語の逆アセンブル"}
  - {target: 0x5C7BA0, status: hypothesis, text: "python tmp/scan_traits.py 0x5C7BA0 6000  # min/max(user4/user5) の書き込み列挙"}
値表: claims.tsv#35459-35526, targets.tsv

# v638 — #210 の hair / eyes リストと hair color パレットの出所裁定

対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、image base `0x400000`）と
`Oblivion.esm`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Data\Oblivion.esm`、277,504,985 B）。

**手法の開示**: Ghidra MCP（`127.0.0.1:8089`）は本裁定の時点で**不在**（`Get-NetTCPConnection -LocalPort 8089` で listen 無し、
Ghidra 本体 java pid 19644 は稼働中＝**サーバだけ止まっている**）。そこで同一バイナリを `pefile` + `capstone 5.0.9` で
直接逆アセンブルした（Ghidra の `FUN_xxxxxx` 名はアドレスを意味するので、そのアドレスをエントリに線形デコード）。
ESM 側はリポジトリの自前パーサのフレーミングに合わせた。**推測は入れていない。判定語彙は 5 段階のまま。**

---

## 0. フレーミング（ESM）

`rust/crates/esm-parser/src/lib.rs:538-539`:

```rust
let tag: [u8; 4] = buf[offset..offset + 4].try_into().unwrap();
let size = u16::from_le_bytes(buf[offset + 4..offset + 6].try_into().unwrap()) as usize;
```

→ サブレコード = **`tag(4) + size(u16) + payload(size)`**（`RECORD_HEADER_SIZE=20`、`GROUP_HEADER_SIZE=20`、lib.rs:32,34）。
ヘッダ部のコメント（lib.rs:14）も同じ。このフレーミングで `HNAM`/`ENAM` を走査すると次タグが全件一致する
（size-first 仮説では 0 件一致＝否定された）。

## 1. hair リスト = `RACE.HNAM` `[確定(命令)]`

RACE レコード 15 件が `HNAM` を持ち、直後に `ENAM` が続く（15/15）。

| formID | HNAM 件数 | ENAM 件数 |
|---|---|---|
| 0x5308E | 0 | 0 |
| 0x1208F | 14 | 1 |
| 0x1208E | 15 | 1 |
| 0x19 | 0 | 1 |
| 0x38010 | 3 | 1 |
| 0x23FE9 (Argonian) | 6 | 1 |
| 0x224FD | 18 | 4 |
| 0x224FC | 18 | 4 |
| 0x223C8 | 22 | 4 |
| 0x223C7 | 9 | 1 |
| 0x191C1 | 22 | 2 |
| 0x191C0 | 10 | 1 |
| 0x19204 | 22 | 3 |
| 0xD43 | 20 | 3 |
| 0x907 | 18 | 3 |

- HNAM の中身は FormID 連続（例 0x1208F: `0x18A891, 0x690C2, 0x690BB, 0x1DA83, 0x1DA82, 0x690C1, …`）。**全件が `HAIR` レコードに解決**（15 レコード・全 204 エントリ）。
- ENAM の中身も FormID で、**全件が `EYES` レコードに解決**（0..4 件/race）。
- **陰性対照**: 同じ `HNAM` タグは RACE 以外にもある — `LTEX` ×218（payload 3 B）、`WTHR` ×37（payload 56 B）。
  **レコード種別で絞らないと hair リストとして拾えない**（270/295 がこの 2 種）。

→ **Style の件数 = 対象 race の `HNAM` エントリ数**（原典の「リンクリストの件数 − 1」と整合）。
port の `esm_reader.cpp` は `HNAM` を一切解析しない（grep 0 件）＝#210 の「未 parse」は実態と一致 `[確定(命令)]`。

## 2. eyes リスト = `RACE.ENAM` `[確定(命令)]`

上表のとおり。#199 の「`[0xB33A98]+0x3C` の TESEyes フォーム」は実行時ポインタで、**ESM 側の出所は `RACE.ENAM`**。

## 3. hair color パレット `[確定(命令)]`（値）／`[部分確定]`（利用経路）

### 3-1. ESM 側: `sHairColor0..15` は**色名の文字列**

GMST 16 件（EDID と DATA の実読）:

| EDID | 値 |
|---|---|
| sHairColor0 | Bright Grey |
| sHairColor1 | Charcoal |
| sHairColor2 | Black |
| sHairColor3 | Bright Blonde |
| sHairColor4 | Rose Blonde |
| sHairColor5 | Light Brown |
| sHairColor6 | Cool Brown |
| sHairColor7 | Auburn |
| sHairColor8 | Copper |
| sHairColor9 | Golden Blonde |
| sHairColor10 | Bright Copper |
| sHairColor11 | Mahogany |
| sHairColor12 | Blue Black |
| sHairColor13 | Dark Brown |
| sHairColor14 | Grey |
| sHairColor15 | Satin Blonde |

### 3-2. ESM 側: `iHairColor*` は**不在**（0 件）

`re.finditer(rb"iHairColor\w*")` を ESM 全文に → **0 件**（`iHair\w*` も 0 件）。
つまり **ESM から RGB を読めない**。チケットの「GameSetting から読む」は、**EXE 側に既定値がある GameSetting** として正しい
（v664 の `sRandomizeFace`/`sResetFace` と同型: 「exe に実在、Oblivion.esm には無い」）。

### 3-3. EXE 側: 16 個の既定値を抽出 `[確定(命令)]`

- 名前テーブル: `.rdata` VA `0xA639BC`(iHairColor00) … `0xA63AAC`(iHairColor15)（各 16 B で連続）。ファイル offset 6,695,868。
- 各名前は `.text` に **1 本だけ** xref があり、その並びは

```
PUSH 0x00??R G B   ; 既定値
PUSH <EDID VA>     ; "iHairColorNN"
MOV  ECX, <global>
CALL <GameSetting ctor>   ; ctor(EDID, 既定値) — v664 と同じ形
```

- 抽出値（`push` オペランド、小 endian u32）と、`sHairColorN` の色名との対応:

| # | EDID | 既定値 (u32) | BGR 解釈 (R,G,B) | 色名 |
|---|---|---|---|---|
| 00 | iHairColor00 | 0x007E7E7E | (126,126,126) | Bright Grey |
| 01 | iHairColor01 | 0x00373739 | (57,55,55) | Charcoal |
| 02 | iHairColor02 | 0x001F1F21 | (33,31,31) | Black |
| 03 | iHairColor03 | 0x0041727A | (122,114,65) | Bright Blonde |
| 04 | iHairColor04 | 0x00476C85 | (133,108,71) | Rose Blonde |
| 05 | iHairColor05 | 0x0036495C | (92,73,54) | Light Brown |
| 06 | iHairColor06 | 0x0033474D | (77,71,51) | Cool Brown |
| 07 | iHairColor07 | 0x002B2F4D | (77,47,43) | Auburn |
| 08 | iHairColor08 | 0x002D3E66 | (102,62,45) | Copper |
| 09 | iHairColor09 | 0x00416A81 | (129,106,65) | Golden Blonde |
| 10 | iHairColor10 | 0x000F436A | (106,67,15) | Bright Copper |
| 11 | iHairColor11 | 0x001E1F40 | (64,31,30) | Mahogany |
| 12 | iHairColor12 | 0x002D2322 | (34,35,45) | Blue Black |
| 13 | iHairColor13 | 0x00222C31 | (49,44,34) | Dark Brown |
| 14 | iHairColor14 | 0x006E6E6E | (110,110,110) | Grey |
| 15 | iHairColor15 | 0x0052667C | (124,102,82) | Satin Blonde |

- **符号順の裁定**: 生 u32 を `0x00RRGGBB` と読むと「Bright Blonde = (65,114,122)（青緑）」「Satin Blonde = (82,102,124)（青）」となり色名と矛盾する。
  `0x00BBGGR R`（＝Windows COLORREF 順、下位バイトが R）で読むと上表のとおり全件が色名と整合する → **パック順は `R | G<<8 | B<<16`** `[部分確定]`（色名との整合で。実際の適用時の分解順は未確認）。
- 215 Hair Color の max は `FUN_005c7ba0` の `0x5C89D1: fld dword [0xa468fc]` → `0x5C89DB: push 0xfb3`（＝15.0f、#206 の記載と一致）`[確定(命令)]`。

## 4. EXE 側の述語（#210 の核心）`[確定(命令)]`

| 関数 | 命令列 | 返り値 |
|---|---|---|
| `FUN_0051fe80` @0x51FE80 | `mov al,[ecx+0x48] / and al,1 / ret` | `[+0x48]` bit0 |
| 隣 @0x51FE90 | `movzx eax,[ecx+0x48] / shr eax,3 / and al,1 / ret` | `[+0x48]` bit3 |
| `FUN_00519d20` @0x519D20 | `cmp byte [ecx+4],0x23 / jne → or eax,-1`；`movzx eax,[ecx+0x28] / and eax,1 / ret` | **`[form+4]==0x23` のとき `[+0x28]` bit0、それ以外は -1(0xFFFFFFFF)** |
| `FUN_0051ed80` @0x51ED80 | `mov al,[ecx+0x30] / and al,1 / ret` | `[+0x30]` bit0 |

### `FUN_0051ffd0(hair, arg)`（hair の適格判定）@0x51FFD0

```
mov esi, ecx                ; this = hair
mov ecx, [esp+0xc]          ; arg  （リスト所有者）
mov eax,[ecx+0xe8] / add eax,0x8c        ; リスト先頭 = (arg+0xE8) + 0x8C
loop: cmp [eax], esi  → 一致で found
      mov eax,[eax+4] → 次へ（NULL で抜けて 0 を返す）
found:
call 0x519d20               ; ecx は arg のまま（ループで不変）→ FUN_00519d20(arg)
sub eax,0 / je  → r==0 → test byte [esi+0x48], 2
sub eax,1 / jne → r==-1 ならここで 0 を返す（除外）／r==1 なら fall through
                  → r==1 → test byte [esi+0x48], 4
jne → ビットが立っていたら 0（除外）
mov bl,1 → 1（適格）
```

要約: **リスト所属 && `FUN_00519d20(arg)` の 0/1 で `[hair+0x48]` の bit1/bit2 を選び、
立っていれば除外・下がっていれば適格。`FUN_00519d20(arg)==-1`（`[arg+4]!=0x23`）なら必ず除外。**

チケットの「`FUN_00519d20()` の 0/1 で分岐」は正しいが、**実際は 0/1/-1 の3 値**で -1 が別経路 `[確定(命令)]`（訂正）。

### カウントと min/max の書き込み `FUN_005c7ba0`（0x5C7FA0 起点の関数内）

- **Eyes**: `0x5C7F53 fldz` → `push 0xfb2`（min=0）／`0x5C7FBC add ebp,-1` → `fild` → `push 0xfb3`（max=件数−1）`[確定(命令)]`
- **min=0 と max=count−1 の対**: `0x5C8316 fldz` + `0x5C8383 mov ecx,[esp+0x14] / add ecx,-1 / fild / push 0xfb3`、
  `0x5C87A8` + `0x5C8815 add edx,-1`、`0x5C8968` + `0x5C89D1 fld [0xa468fc]`(=15.0)、`0x5C8E25` + `0x5C8E8E fld1`
- **カウントループの一例**: `0x5C82A5: test byte [ebp+0x70],1 / je / add dword [esp+0x14],1`（**この行の述語は `[+0x70]` bit0**）
- **別ループ**: `0x5C84CC call 0x51fe80` → `0x5C84E0 call 0x51ffd0`（`mov ecx,[esp+0x18]; push ecx; mov ecx,ebp`＝
  `FUN_0051ffd0(hair, arg)`）→ 1 のとき `0x5C84ED cmp [esp+0x14],0` が 0 なら user6(0xFB4) に hair 名を書き、
  **`0x5C85AD mov [esi+0x870],ebx`（Style index を 0 にリセット）**
- `0x5C8483 mov eax,[edx+0xe8] / add eax,0x8c` で**リストの構造（`(arg+0xE8)+0x8C`）が呼び出し側でも一致** `[確定(命令)]`

## 5. 判定

- 条件1 hair リストの ESM 出所: **PASS** — `RACE.HNAM`（15 レコード、HAIR FormID、0..22 件）。ESM 未 parse は実態と一致。
- 条件2 eyes リストの ESM 出所: **PASS** — `RACE.ENAM`（EYES FormID、0..4 件）。
- 条件3 性別ごとの件数を出す根拠: **部分確定** — 述語とカウント式は命令で出た（§4）。ただし **「性別」の入力元が未同定**（`FUN_00519d20(arg)` の arg が race か player か、`[arg+4]==0x23` が何の型判定かが未確定）。
- 条件4 hair color の出所: **PASS（値）/ 部分確定（利用経路）** — ESM に `iHairColor*` は無く、EXE の既定値 16 件を抽出（§3-3）。適用時の分解順は未確認。
- 条件5 Style max の式: **PASS** — `件数 − 1`（`add ecx,-1 / fild / UpdateFloat(0xFB3)`、min は `fldz`＝0）。

## 未確認（残点）

1. **`[arg+4] == 0x23` が何の型判定か**（0x23 が RACE の formType か、arg が race か player か）。-1 経路が「リスト所有者が期待型でない＝除外」なら、性別判定の入力元もここで決まる `[不確定]`。
2. **`[hair+0x48]` bit0/1/2/3、`[+0x70]` bit0、`[eye+0x30]` bit0、`[eye+0x1d0]` の意味**（male/female・playable のどれかとみられるが命令だけでは決まらない）`[不確定]`。
3. **どの min/max 対がどの行（Main/Race/Face/Shape/Tone/…）に対応するか**。pane グローバル（`0xb38f70/78/88/90/b8/a8`、`0xb39330`）と行の対応が未マップ `[不確定]`。
4. **`iHairColor00..15` の値が実際にどこへ使われるか**（`0x5F6D16` 帯の init 以外の読み手）`[不確定]`。
5. **Ghidra MCP（8089）が落ちている**。以降の RE は同手順（`Tools > GhidraMCP > Start Server`）で復帰させるか、本裁定と同じ capstone 経路で続けるか要裁定。

## 手順（再現）

```bash
python tmp/esm_hair_probe5.py     # レコード走査: HNAM/ENAM の所有レコード種別
python tmp/esm_hair_probe6.py     # FormID → レコード種別の解決（HAIR/EYES）
python tmp/esm_hair_probe7.py     # sHairColor0..15 の GMST 値
python tmp/exe_hair_values_probe.py  # iHairColor00..15 の既定値抽出
python tmp/disasm.py 0x51FFD0 0x51ED80   # 述語の逆アセンブル
python tmp/scan_traits.py 0x5C7BA0 6000  # min/max(user4/user5) の書き込み列挙
```
