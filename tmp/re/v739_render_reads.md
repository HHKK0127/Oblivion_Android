id: v739
title: v739 — FUN_00592390（TileText render）の `[esp+X]` read 表と 0xFD5 消費判定
claim: 判定語: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0xFD5, 0xFD1, 0x576670, 0x592A5F, 0x592947, 0xFAC, 0xFAD, 0x592390, 0x5926F6, 0x592822, 0x592909, 0x592A46
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 00592390, status: hypothesis, text: "# v739 — FUN_00592390（TileText render）の `[esp+X]` read 表と 0xFD5 消費判定"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0x592390, status: hypothesis, text: "- 専有範囲: `0x592390..0x592A60`（`FUN_00592390`）のみ。"}
  - {target: 0x592390, status: hypothesis, text: "- 手法: `/mnt/d/re/objdump_text.txt` の `0x592390..0x592A5F`（496 命令、addr_index 行 583016〜583526）を切り出し、prologue から `D = esp - E` を 1 命令ずつ積んで絶対 slot を算出。**読取のみ**。既存 probe（capstone 線形）は使っていない。"}
  - {target: 0x592A5F, status: hypothesis, text: "- 計測器の自己検証: 算出した D は関数末尾 `ret`（`0x592A5F`）で **0** に閉じる（`0x592A59 add esp,0xA4` + pop 5 = 164 + 20 = 184 = 初期 D の絶対値）。閉じないと slot が全部ずれるので、これは表全体の前提条件。"}
  - {target: 0x592390, status: hypothesis, text: "| `0x592390` | `6a ff` `push 0xffffffff` | −1（try level） | −4 |"}
  - {target: 0x592392, status: hypothesis, text: "| `0x592392` | `68 c5 fc 9b 00` `push 0x9bfcc5` | SEH handler | −8 |"}
  - {target: 0x592397, status: hypothesis, text: "| `0x592397` | `64 a1 00 00 00 00` `mov eax,fs:0x0` | — | −8 |"}
  - {target: 0x59239d, status: hypothesis, text: "| `0x59239d` | `50` `push eax` | 旧 fs:[0] を退避 → E−12 | −12 |"}
  - {target: 0x59239e, status: hypothesis, text: "| `0x59239e` | `81 ec 98 00 00 00` `sub esp,0x98` | ローカル 152B（E−164..E−13） | −164 |"}
  - {target: 0x5923a4, status: hypothesis, text: "| `0x5923a4` | `53` `push ebx` | — | −168 |"}
  - {target: 0x5923a5, status: hypothesis, text: "| `0x5923a5` | `55` `push ebp` | — | −172 |"}
  - {target: 0x5923a6, status: hypothesis, text: "| `0x5923a6` | `56` `push esi` | — | −176 |"}
  - {target: 0x5923a7, status: hypothesis, text: "| `0x5923a7` | `57` `push edi` | — | −180 |"}
  - {target: 0x5923a8, status: hypothesis, text: "| `0x5923a8` | `a1 ac 0a b3 00` `mov eax,ds:0xb30aac` | security cookie | −180 |"}
  - {target: 0x5923af, status: hypothesis, text: "| `0x5923af` | `50` `push eax` | cookie → E−184 | −184 |"}
  - {target: 0x5923BF, status: hypothesis, text: "- **D₀ = E−184**（`0x5923BF` の最初の call 時点）。"}
  - {target: 0x5923B0, status: hypothesis, text: "- SEH レコードは E−12（`0x5923B0` `lea eax,[esp+0xac]` = E−12 を `0x5923B7` で fs:[0] に書く）。"}
  - {target: 0x592A59, status: hypothesis, text: "- 関数末尾: `0x592A59` `81 c4 a4 00 00 00` `add esp,0xa4`（164）+ `0x592A54..0x592A58` の pop 5 個（20）= 184。**D は 0 で閉じる**。"}
  - {target: 0x592A5F, status: hypothesis, text: "- `ret` は **`0x592A5F`**。`0x592A46` は `0x5928E0`/`0x592A20` の `jmp 0x592a46` が合流する清算ラベルで、その後 `0x592A4D..0x592A5F` に epilogue が続く（read は `0x592A46` が最後、以降に `[esp+X]` の read は無い）。"}
  - {target: 0x8C, status: hypothesis, text: "`D` は当該命令実行時の `esp - E`。絶対 slot は `E + D + X`。表記 `E−0x8C` は `E − 140`。"}
  - {target: 0x592469, status: hypothesis, text: "| 1 | `0x592469` | `d9 44 24 18` `fld    DWORD PTR [esp+0x18]` | -184 | E-160 (E−0xA0) | fld [esp+X] |"}
  - {target: 0x592555, status: hypothesis, text: "| 2 | `0x592555` | `d8 54 24 18` `fcom   DWORD PTR [esp+0x18]` | -184 | E-160 (E−0xA0) | fcom [esp+X] |"}
  - {target: 0x59256A, status: hypothesis, text: "| 3 | `0x59256A` | `d9 44 24 18` `fld    DWORD PTR [esp+0x18]` | -184 | E-160 (E−0xA0) | fld [esp+X] |"}
  - {target: 0x59257E, status: hypothesis, text: "| 4 | `0x59257E` | `d9 44 24 18` `fld    DWORD PTR [esp+0x18]` | -184 | E-160 (E−0xA0) | fld [esp+X] |"}
  - {target: 0x592598, status: hypothesis, text: "| 5 | `0x592598` | `d9 44 24 44` `fld    DWORD PTR [esp+0x44]` | -184 | E-116 (E−0x74) | fld [esp+X] |"}
  - {target: 0x5925B1, status: hypothesis, text: "| 6 | `0x5925B1` | `d9 44 24 40` `fld    DWORD PTR [esp+0x40]` | -184 | E-120 (E−0x78) | fld [esp+X] |"}
  - {target: 0x5925C8, status: hypothesis, text: "| 7 | `0x5925C8` | `d9 44 24 3c` `fld    DWORD PTR [esp+0x3c]` | -184 | E-124 (E−0x7C) | fld [esp+X] |"}
  - {target: 0x592680, status: hypothesis, text: "| 8 | `0x592680` | `83 7c 24 1c 01` `cmp    DWORD PTR [esp+0x1c],0x1` | -184 | E-156 (E−0x9C) | cmp/test [esp+X],imm |"}
  - {target: 0x592695, status: hypothesis, text: "| 9 | `0x592695` | `83 7c 24 28 01` `cmp    DWORD PTR [esp+0x28],0x1` | -184 | E-144 (E−0x90) | cmp/test [esp+X],imm |"}
  - {target: 0x5926A4, status: hypothesis, text: "| 10 | `0x5926A4` | `38 5c 24 17` `cmp    BYTE PTR [esp+0x17],bl` | -184 | E-161 (E−0xA1) | cmp/test [esp+X],reg |"}
  - {target: 0x5926E5, status: hypothesis, text: "| 11 | `0x5926E5` | `8b 54 24 34` `mov    edx,DWORD PTR [esp+0x34]` | -184 | E-132 (E−0x84) | mov reg,[esp+X] |"}
  - {target: 0x5926F6, status: hypothesis, text: "| 12 | `0x5926F6` | `8b 44 24 38` `mov    eax,DWORD PTR [esp+0x38]` | -200 | E-144 (E−0x90) | mov reg,[esp+X] |"}
  - {target: 0x592745, status: hypothesis, text: "| 13 | `0x592745` | `d9 44 24 64` `fld    DWORD PTR [esp+0x64]` | -192 | E-92 (E−0x5C) | fld [esp+X] |"}
  - {target: 0x59274D, status: hypothesis, text: "| 14 | `0x59274D` | `8b 4c 24 68` `mov    ecx,DWORD PTR [esp+0x68]` | -192 | E-88 (E−0x58) | mov reg,[esp+X] |"}
  - {target: 0x592751, status: hypothesis, text: "| 15 | `0x592751` | `d9 44 24 3c` `fld    DWORD PTR [esp+0x3c]` | -192 | E-132 (E−0x84) | fld [esp+X] |"}
  - {target: 0x59275C, status: hypothesis, text: "| 16 | `0x59275C` | `8b 54 24 6c` `mov    edx,DWORD PTR [esp+0x6c]` | -192 | E-84 (E−0x54) | mov reg,[esp+X] |"}
  - {target: 0x592760, status: hypothesis, text: "| 17 | `0x592760` | `d9 44 24 50` `fld    DWORD PTR [esp+0x50]` | -192 | E-112 (E−0x70) | fld [esp+X] |"}
  - {target: 0x59276B, status: hypothesis, text: "| 18 | `0x59276B` | `8b 44 24 70` `mov    eax,DWORD PTR [esp+0x70]` | -192 | E-80 (E−0x50) | mov reg,[esp+X] |"}
  - {target: 0x5927DD, status: hypothesis, text: "| 19 | `0x5927DD` | `8b 4c 24 1c` `mov    ecx,DWORD PTR [esp+0x1c]` | -184 | E-156 (E−0x9C) | mov reg,[esp+X] |"}
  - {target: 0x592803, status: hypothesis, text: "| 20 | `0x592803` | `8b 4c 24 34` `mov    ecx,DWORD PTR [esp+0x34]` | -184 | E-132 (E−0x84) | mov reg,[esp+X] |"}
  - {target: 0x592807, status: hypothesis, text: "| 21 | `0x592807` | `8b 54 24 4c` `mov    edx,DWORD PTR [esp+0x4c]` | -184 | E-108 (E−0x6C) | mov reg,[esp+X] |"}
  - {target: 0x59280F, status: hypothesis, text: "| 22 | `0x59280F` | `8b 4c 24 50` `mov    ecx,DWORD PTR [esp+0x50]` | -184 | E-104 (E−0x68) | mov reg,[esp+X] |"}
  - {target: 0x592817, status: hypothesis, text: "| 23 | `0x592817` | `8b 4c 24 58` `mov    ecx,DWORD PTR [esp+0x58]` | -184 | E-96 (E−0x60) | mov reg,[esp+X] |"}
  - {target: 0x592822, status: hypothesis, text: "| 24 | `0x592822` | `8b 4c 24 2c` `mov    ecx,DWORD PTR [esp+0x2c]` | -184 | **E-140 (E−0x8C)** | mov reg,[esp+X] |"}
  - {target: 0x59282C, status: hypothesis, text: "| 25 | `0x59282C` | `8b 54 24 54` `mov    edx,DWORD PTR [esp+0x54]` | -184 | E-100 (E−0x64) | mov reg,[esp+X] |"}
  - {target: 0x592848, status: hypothesis, text: "| 26 | `0x592848` | `8b 54 24 30` `mov    edx,DWORD PTR [esp+0x30]` | -184 | E-136 (E−0x88) | mov reg,[esp+X] |"}
  - {target: 0x59284C, status: hypothesis, text: "| 27 | `0x59284C` | `8b 4c 24 28` `mov    ecx,DWORD PTR [esp+0x28]` | -184 | E-144 (E−0x90) | mov reg,[esp+X] |"}
  - {target: 0x592858, status: hypothesis, text: "| 28 | `0x592858` | `8a 54 24 1b` `mov    dl,BYTE PTR [esp+0x1b]` | -188 | E-161 (E−0xA1) | mov reg,[esp+X] |"}
  - {target: 0x592882, status: hypothesis, text: "| 29 | `0x592882` | `8b 54 24 30` `mov    edx,DWORD PTR [esp+0x30]` | -200 | E-152 (E−0x98) | mov reg,[esp+X] |"}
  - {target: 0x5928AD, status: hypothesis, text: "| 30 | `0x5928AD` | `8b 84 24 a4 00 00 00` `mov    eax,DWORD PTR [esp+0xa4]` | -184 | E-20 (E−0x14) | mov reg,[esp+X] |"}
  - {target: 0x5928BA, status: hypothesis, text: "| 31 | `0x5928BA` | `8b 4c 24 24` `mov    ecx,DWORD PTR [esp+0x24]` | -188 | E-152 (E−0x98) | mov reg,[esp+X] |"}
  - {target: 0x5928E5, status: hypothesis, text: "| 32 | `0x5928E5` | `db 84 24 98 00 00 00` `fild   DWORD PTR [esp+0x98]` | -184 | E-32 (E−0x20) | fild [esp+X] |"}
  - {target: 0x5928EC, status: hypothesis, text: "| 33 | `0x5928EC` | `8b 94 24 88 00 00 00` `mov    edx,DWORD PTR [esp+0x88]` | -184 | E-48 (E−0x30) | mov reg,[esp+X] |"}
  - {target: 0x5928F3, status: hypothesis, text: "| 34 | `0x5928F3` | `8b 84 24 8c 00 00 00` `mov    eax,DWORD PTR [esp+0x8c]` | -184 | E-44 (E−0x2C) | mov reg,[esp+X] |"}
  - {target: 0x592912, status: hypothesis, text: "| 35 | `0x592912` | `8b 94 24 a4 00 00 00` `mov    edx,DWORD PTR [esp+0xa4]` | -184 | E-20 (E−0x14) | mov reg,[esp+X] |"}
  - {target: 0x592919, status: hypothesis, text: "| 36 | `0x592919` | `8a 8c 24 a0 00 00 00` `mov    cl,BYTE PTR [esp+0xa0]` | -184 | E-24 (E−0x18) | mov reg,[esp+X] |"}
  - {target: 0x592933, status: hypothesis, text: "| 37 | `0x592933` | `db 44 24 1c` `fild   DWORD PTR [esp+0x1c]` | -184 | E-156 (E−0x9C) | fild [esp+X] |"}
  - {target: 0x592947, status: hypothesis, text: "| 38 | `0x592947` | `db 44 24 2c` `fild   DWORD PTR [esp+0x2c]` | -184 | **E-140 (E−0x8C)** | fild [esp+X] |"}
  - {target: 0x592983, status: hypothesis, text: "| 39 | `0x592983` | `8b 4c 24 38` `mov    ecx,DWORD PTR [esp+0x38]` | -184 | E-128 (E−0x80) | mov reg,[esp+X] |"}
  - {target: 0x592A34, status: hypothesis, text: "| 40 | `0x592A34` | `8b 54 24 20` `mov    edx,DWORD PTR [esp+0x20]` | -184 | E-152 (E−0x98) | mov reg,[esp+X] |"}
  - {target: 0x592A46, status: hypothesis, text: "| 41 | `0x592A46` | `8b 8c 24 ac 00 00 00` `mov    ecx,DWORD PTR [esp+0xac]` | -184 | E-12 (E−0x0C) | mov reg,[esp+X]（SEH 次ポインタ） |"}
  - {target: 0x592A46, status: hypothesis, text: "- **最終 read 命令 = `0x592A46`**。関数の最終命令は `0x592A5F` `c3 ret`。"}
  - {target: 0x5923B0, status: hypothesis, text: "| `0x5923B0` | `8d 84 24 ac 00 00 00` `lea    eax,[esp+0xac]` | -184 | E-12 | SEH レコードのアドレス |"}
  - {target: 0x5925F7, status: hypothesis, text: "| `0x5925F7` | `8d 4c 24 28` `lea    ecx,[esp+0x28]` | -192 | E-152 | 文字列 CString の this |"}
  - {target: 0x592651, status: hypothesis, text: "| `0x592651` | `8d 4c 24 28` `lea    ecx,[esp+0x28]` | -192 | E-152 | 同上（`0x4028D0` assign 先） |"}
  - {target: 0x59266E, status: hypothesis, text: "| `0x59266E` | `8d 44 24 28` `lea    eax,[esp+0x28]` | -192 | E-152 | `sprintf` 出力先 |"}
  - {target: 0x5926EB, status: hypothesis, text: "| `0x5926EB` | `8d 4c 24 50` `lea    ecx,[esp+0x50]` | -188 | E-108 | `0x576670` arg8（out 構造体） |"}
  - {target: 0x5926FC, status: hypothesis, text: "| `0x5926FC` | `8d 4c 24 44` `lea    ecx,[esp+0x44]` | -208 | **E-140** | `0x576670` arg3 = **&(E−0x8C)** |"}
  - {target: 0x592701, status: hypothesis, text: "| `0x592701` | `8d 54 24 38` `lea    edx,[esp+0x38]` | -212 | E-156 | `0x576670` arg2 = &(E−0x9C) |"}
  - {target: 0x592706, status: hypothesis, text: "| `0x592706` | `8d 44 24 40` `lea    eax,[esp+0x40]` | -216 | E-152 | `0x576670` arg1 = &(E−0x98) |"}
  - {target: 0x59285C, status: hypothesis, text: "| `0x59285C` | `8d 44 24 70` `lea    eax,[esp+0x70]` | -188 | E-76 | `0x578C10` の by-value 構造体 |"}
  - {target: 0x5926EF, status: hypothesis, text: "- `0x5926EF` の `51 push ecx` は 1 バイト命令として objdump に存在する（496 命令が `0x592390..0x592A5F` を隙間 0 で覆うことをバイト長で検算済み）。この push を落とすと `0x5926F6` の slot が E−0x8C に化ける（既知の ±4 ずれの正体）。"}
  - {target: 0x8C, status: hypothesis, text: "### 3. E−0x8C（E−140, 0xFD5）の read `[確定(命令)]`"}
  - {target: 0x592822, status: hypothesis, text: "| `0x592822` | `8b 4c 24 2c` `mov    ecx,DWORD PTR [esp+0x2c]` | **比較**: 直後 `0x592826` `3b cb` `cmp ecx,ebx`（0 判定）→ `0x592834` で E−0x2C へ退避、0 のとき `0x59283D` で `0x7fffffff` に置換 |"}
  - {target: 0x592947, status: hypothesis, text: "| `0x592947` | `db 44 24 2c` `fild   DWORD PTR [esp+0x2c]` | **引数（算術: int→FP）**: `0x59294B` push ecx → `0x592951` `push 0xfca` → `0x592956` `call 0x58CEB0`（既存裁定 = `UpdateFloat`、TODO_re49 row518/v615） |"}
  - {target: 0x5926FC, status: hypothesis, text: "- さらに **lea 1 件**（値 read ではない）: `0x5926FC` `lea ecx,[esp+0x44]` で **&(E−0x8C) を `0x576670` の arg3** として渡す（v679_06 の argv 表 arg3 = `&(E-140)` と一致）。callee 側がこのアドレスを読むかは本レーンの範囲外（`0x576670` は触れない指定）。"}
  - {target: 0x592947, status: hypothesis, text: "- `0x592947` の読み手が「0xFD5 の生値」か「正規化コピー」かは経路で変わる:"}
  - {target: 0x5926A8, status: hypothesis, text: "- `0x5926A8`（`jne 0x592784`）と `0x5926B6`（`jne 0x592784`）を抜けて `0x576670` 経路に入った場合、`0x59277F` `e9 af 01 00 00` `jmp 0x592933` で `0x5928E5..0x592930` を飛ばすため、E−0x8C は `0x592417` の `f2i(0xFD5)` のまま。"}
  - {target: 0x592909, status: hypothesis, text: "- それ以外の経路では `0x592909` が E−0x8C を E−0x2C の値（= `0x592822` で読んだ 0xFD5 の正規化値）で上書きしてから `0x592947` に来る。"}
  - {target: 0x8C, status: hypothesis, text: "### 4. E−0x8C への store（再 store の有無）`[確定(命令)]`"}
  - {target: 0x592417, status: hypothesis, text: "| `0x592417` | `89 44 24 30` `mov    DWORD PTR [esp+0x30],eax` | -188 | `f2i(GetFloat(0xFD5))`（`0x592406` call `0x588BD0`、`0x59240B` call `0x9828C0`） |"}
  - {target: 0x592909, status: hypothesis, text: "| `0x592909` | `89 44 24 34` `mov    DWORD PTR [esp+0x34],eax` | -192 | `0x5928F3` `mov eax,DWORD PTR [esp+0x8c]`（= E−0x2C）→ 同じ 0xFD5 の正規化値 |"}
  - {target: 0x8C, status: hypothesis, text: "- **E−0x8C への store は計 2 件、うち再 store は 1 件（`0x592909`）**。値は 0xFD5 の再書き込み（0 のとき `0x7fffffff`）で、別の trait ではない。"}
  - {target: 0x592390, status: hypothesis, text: "- 既存 store 表（`out/v679_06.txt`）は `0x592390..0x592720` で切れており `0x592909` を含まない。**表の範囲外に store がある**（同表の「E-140 = ftol(0xFD5)」1 件だけでは足りない）。"}
  - {target: 0x5C, status: hypothesis, text: "### 5. E−0x5C（E−92）と E−0x70（E−112）の書き込み元 `[確定(命令)]`"}
  - {target: 0x5C, status: hypothesis, text: "| E−0x5C | `0x5923D4` | `d9 5c 24 5c` `fstp   DWORD PTR [esp+0x5c]` | **trait `0xFAD`**: `0x5923C4` `push 0xfad` → `0x5923CF` `call 0x588BD0`（GetFloat）→ fstp。**この 1 件のみ** |"}
  - {target: 0x70, status: hypothesis, text: "| E−0x70 | `0x5923EB` | `d9 5c 24 4c` `fstp   DWORD PTR [esp+0x4c]` | **trait `0xFAC`**: `0x5923D8` `push 0xfac` → `0x5923DF` call → `0x5923E4` `d9 e0` `fchs` → fstp（= −y） |"}
  - {target: 0x70, status: hypothesis, text: "| E−0x70 | `0x592791` | `89 44 24 48` `mov    DWORD PTR [esp+0x48],eax` | trait ではない: `0x592784` `push 0xdc` → `0x592789` `call 0x401F00`（malloc, GT_CHEATSHEET 表記）の戻り値 → `0x5927A4` `call 0x70B780` で構築する確保オブジェクト |"}
  - {target: 0x5C, status: hypothesis, text: "- E−0x5C は **store 1 件 / read 1 件**（`0x592745`）、E−0x70 は **store 2 件 / read 1 件**（`0x592760`）。E−0x70 の 2 件目（`0x592791`）は `0x592784` 分岐（wrap しない経路）だけを通り、この経路は `0x592760` に到達しないため寿命は衝突しない。"}
  - {target: 0x84, status: hypothesis, text: "- 既知の render ローカル trait slot（E−0x84=0xFD1 / E−0x8C=0xFD5 / E−0x90=0xFD6 / E−0x9C=0xFD4 / E−0x88=0xFD7 / E−0xA1=0xFD8 / E−0x80=0x5894D0 戻り）とは**別スロット**。座標系ローカル（0xFA）、wrap 系（0xFD4..0xFD8）とは独立。"}
  - {target: 0x54, status: hypothesis, text: "### 6. `edi+0x54` / `edi+0x5c` への流れ（1 行）`[確定(命令)]`"}
  - {target: 0x5C, status: hypothesis, text: "E−0x5C（0xFAD）→ `0x592745` `fld [E−0x5C]` → `0x592755` `mov [edi+0x54]` / E−0x70（−0xFAC）→ `0x592760` `fld [E−0x70]` → `0x59276F` `mov [edi+0x5c]`（中間の `edi+0x58` ← `0x592751` `fld [E−0x84]`（アルファ×スケール）は `0x592764` store）。"}
  - {target: 0x592441, status: hypothesis, text: "- `0x592441` `89 44 24 38` `mov DWORD PTR [esp+0x38],eax` は D=−188 → **E−132 = E−0x84**。この eax は `0x592425` `push 0xfd1` → `0x592430` GetFloat → `0x592435` f2i の戻り。**justify = E−0x84 = 0xFD1 で一致**（`out/v679_06.txt` の「`@00592441 E-132 = ftol(0xFD1)`」と同じ絶対番地）。"}
  - {target: 0x592417, status: hypothesis, text: "- `0x592417` は **E−140 = E−0x8C = 0xFD5** で一致。"}
  - {target: 0x5926F6, status: hypothesis, text: "- 追加の一致: `0x5926F6` は D=−200 で E−144（0xFD6）— `out/v679_07.txt` の「`0x5926f6 d=-200`」と一致（既知の ±4 ずれの発生源 `0x5926EF push ecx` を数えた結果）。"}
  - {target: 0x592A5F, status: hypothesis, text: "- 独立な閉合検算: `0x592A5F` の `ret` 時点で D=0。"}
  - {target: 00592425, status: hypothesis, text: "- `tmp/re/v721_text_draw_canon.md` §2 の `00592425 push 0xfd1 ; GetFloat(0xFD1) ; f2i -> [esp+0x2c]` は、その時点の `[esp+0x2c]` が **D=−188 → E−0x90（= 0xFD6 の f2i）** を指すため、**0xFD1 の格納先としては誤り**。0xFD1 の f2i は `0x592441` の `[esp+0x38]` = **E−0x84** に入る（本節 7 の実測）。justify を 0xFD1 とする結論自体は `0x592441` で裏付けられる。"}
  - {target: 0x592A46, status: hypothesis, text: "- 条件2（全 read 表・件数・最終アドレス）: **PASS** `[確定(命令)]` — 値 read 41 件 + lea 9 件、最終 read `0x592A46`、関数末尾 `0x592A5F ret`。"}
  - {target: 0x8C, status: hypothesis, text: "- 条件3（E−0x8C の read 件数）: **PASS（2 件）** `[確定(命令)]` — `0x592822`（比較）と `0x592947`（`0x58CEB0` の引数）。**「0 件」という事前期待は否定された**ため `[確定(命令)(negative)]` は付けない。別途 lea 1 件（`0x5926FC` = `0x576670` arg3）。"}
  - {target: 0x8C, status: hypothesis, text: "- 条件4（E−0x8C の再 store）: **PASS（1 件）** `[確定(命令)]` — `0x592909`（値 E−0x2C、0xFD5 の正規化値）。"}
  - {target: 0x5C, status: hypothesis, text: "- 条件5（E−0x5C / E−0x70 の供給元）: **PASS** `[確定(命令)]` — E−0x5C ← `0xFAD`（1 件のみ）/ E−0x70 ← `−0xFAC`（`fchs`）＋ malloc 戻り値 1 件。"}
  - {target: 0x54, status: hypothesis, text: "- 条件6（edi+0x54 / +0x5c の対応）: **PASS** `[確定(命令)]` — E−0x5C → `edi+0x54`、E−0x70 → `edi+0x5c`。"}
  - {target: 0x84, status: hypothesis, text: "- 条件7（E−0x84=justify の検算）: **PASS** `[確定(命令)]` — `0x592441` が E−0x84 で 0xFD1。"}
  - {target: 0x8C, status: hypothesis, text: "- **旧仮説の否定（陰性対照の代わり）**: 本チケットの前提「E−0x8C の read = 0 件なら negative」は **成立しない**。`0x592822` と `0x592947` の 2 件が値 read として存在する。0 件判定を出す前に read 表を全件通した結果で、`read 0` を主張する側が誤りだった。"}
  - {target: 0x28, status: hypothesis, text: "- **計測器の陰性対照 1（0 を 0 と出せるか）**: 同じ走査で「store はあるが `[esp+X]` 値 read が 0 件」の slot を列挙できる。実例: E−0x28（store `0x5927D6` のみ）、E−0x24（store `0x59286D`/`0x5928CE`）、E−0x34（store `0x5927C7`）、E−0x38/E−0x3C/E−0x40/E−0x44/E−0x48 はいずれも R=0。**走査は 0 を 0 と返す**ので、E−0x8C の R=2 は数え上げの副作用ではない。"}
  - {target: 0xFD1, status: hypothesis, text: "- **計測器の陰性対照 2（既知アンカー）**: 独立資料 `out/v679_06.txt` の `E-132=ftol(0xFD1)` と `E-140=ftol(0xFD5)` に、私の絶対番地が一致（§7）。D 追跡が 1 箇所でもずれれば両方が 4 ずれるので、ここが通ることは slot 表全体の検算になる。"}
  - {target: 0x98, status: hypothesis, text: "- **計測器の陰性対照 3（閉合）**: `ret` で D=0。`sub esp,0x98` + push 3 + push 4 + cookie 1 = 184、epilogue の pop 5 + `add esp,0xA4` = 184。"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670`（`0x5926FC` の arg3 = &E−0x8C を受け取る先）が当該アドレスを**値として読むか書くか**は未確認（本レーンの専有外・触れない指定）。したがって「0xFD5 がレイアウト計算に効く」の実体は `0x576670` 側の裁定に依存する。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `0x58CEB0` を `UpdateFloat` とするのは既存裁定（`tmp/re/TODO_re49.md` row518/v615、xOBSE 一次資料）の引用であり、本レーンで再検証していない。`0x5928FE push 0xfef` / `0x59293D push 0xfcb` / `0x592951 push 0xfca` が「書く」であることは call 形（最後の push が trait）までで、書き込み先の意味は未確認。"}
  - {target: 0xFAD, status: hypothesis, text: "- `0xFAD`=x / `0xFAC`=y の名前は `tmp/re/v721_text_draw_canon.md` §2 の既存裁定に依拠（trait 番号と fchs の存在は `[確定(命令)]`、x/y の意味付けは `[部分確定]`）。"}
  - {target: 0x70, status: hypothesis, text: "- E−0x70 の 2 件目（`0x592791` の malloc 戻り値）を読む命令は本関数内に無い（`0x5927AD` で `[esi+0x24]` へ渡す）。ポインタの寿命と解放は未確認。"}
  - {target: 00592390, status: hypothesis, text: "- v679（`out/v679_06.txt` / `out/v679_07.txt`）: FUN_00592390 の store 表（`0x592390..0x592720`）と layout argv 表。本レーンはその後半 `0x592720..0x592A5F` を含む全域を read 側から再計算。"}
  - {target: 0x2c, status: hypothesis, text: "- v721（`tmp/re/v721_text_draw_canon.md`）: render の入口 trait 読みと font 解決。§2 の `f2i -> [esp+0x2c]` は本稿 §8 で訂正（絶対番地の取り違え）。"}
  - {target: 0x5926EF, status: hypothesis, text: "- v738（`D:\\re\\v738_probe_readslots.py`, メイン試作）: capstone 線形逆アセンブルが `0x5926EF` の 1 バイト `push ecx` を落とし、`0x5926F6` を E−0x8C と誤認（±4 ずれ）。本稿は objdump のバイト列を正とし、496 命令の連続性（隙間 0）をバイト長で検算して排除。"}
  - {target: 0x8C, status: hypothesis, text: "- v739（本稿）: `[esp+X]` の値 read 41 / lea 9 / store 68 を全件化。E−0x8C は read 2 + lea 1、再 store 1。E−0x5C←0xFAD、E−0x70←−0xFAC、最終的に `edi+0x54`/`edi+0x5c`。"}
  - {target: 00592390, status: hypothesis, text: "台帳追記用: `v739 | FUN_00592390 render | D0=E−184(閉合0), read 41+lea 9, E−0x8C: read 2(0x592822 cmp / 0x592947 fild→0x58CEB0) + lea 1(0x5926FC=0x576670 arg3) + 再store 1(0x592909←E−0x2C), E−0x5C←0xFAD x(0x5923D4), E−0x70←fchs(0xFAC) y(0x5923EB)+malloc(0x592791), edi+0x54←E−0x5C / edi+0x5c←E−0x70, 検算 0x592441=E−0x84=0xFD1 / 0x592417=E−0x8C=0xFD5 / 0x5926F6=E−0x90 OK`"}
値表: claims.tsv#40793-40909, targets.tsv

# v739 — FUN_00592390（TileText render）の `[esp+X]` read 表と 0xFD5 消費判定

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 専有範囲: `0x592390..0x592A60`（`FUN_00592390`）のみ。
- 手法: `/mnt/d/re/objdump_text.txt` の `0x592390..0x592A5F`（496 命令、addr_index 行 583016〜583526）を切り出し、prologue から `D = esp - E` を 1 命令ずつ積んで絶対 slot を算出。**読取のみ**。既存 probe（capstone 線形）は使っていない。
- 判定語: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。
- 計測器の自己検証: 算出した D は関数末尾 `ret`（`0x592A5F`）で **0** に閉じる（`0x592A59 add esp,0xA4` + pop 5 = 164 + 20 = 184 = 初期 D の絶対値）。閉じないと slot が全部ずれるので、これは表全体の前提条件。

---

## 事実

### 1. prologue と初期 D `[確定(命令)]`

| addr | raw | 効果 | D |
|---|---|---|---|
| `0x592390` | `6a ff` `push 0xffffffff` | −1（try level） | −4 |
| `0x592392` | `68 c5 fc 9b 00` `push 0x9bfcc5` | SEH handler | −8 |
| `0x592397` | `64 a1 00 00 00 00` `mov eax,fs:0x0` | — | −8 |
| `0x59239d` | `50` `push eax` | 旧 fs:[0] を退避 → E−12 | −12 |
| `0x59239e` | `81 ec 98 00 00 00` `sub esp,0x98` | ローカル 152B（E−164..E−13） | −164 |
| `0x5923a4` | `53` `push ebx` | — | −168 |
| `0x5923a5` | `55` `push ebp` | — | −172 |
| `0x5923a6` | `56` `push esi` | — | −176 |
| `0x5923a7` | `57` `push edi` | — | −180 |
| `0x5923a8` | `a1 ac 0a b3 00` `mov eax,ds:0xb30aac` | security cookie | −180 |
| `0x5923af` | `50` `push eax` | cookie → E−184 | −184 |

- **D₀ = E−184**（`0x5923BF` の最初の call 時点）。
- SEH レコードは E−12（`0x5923B0` `lea eax,[esp+0xac]` = E−12 を `0x5923B7` で fs:[0] に書く）。
- 関数末尾: `0x592A59` `81 c4 a4 00 00 00` `add esp,0xa4`（164）+ `0x592A54..0x592A58` の pop 5 個（20）= 184。**D は 0 で閉じる**。
- `ret` は **`0x592A5F`**。`0x592A46` は `0x5928E0`/`0x592A20` の `jmp 0x592a46` が合流する清算ラベルで、その後 `0x592A4D..0x592A5F` に epilogue が続く（read は `0x592A46` が最後、以降に `[esp+X]` の read は無い）。

### 2. 本文の全 `[esp+X]` 値 read（41 件・出現順）

`D` は当該命令実行時の `esp - E`。絶対 slot は `E + D + X`。表記 `E−0x8C` は `E − 140`。

| # | 命令 addr | raw | D | 絶対 slot | 分類 |
|---|---|---|---|---|---|
| 1 | `0x592469` | `d9 44 24 18` `fld    DWORD PTR [esp+0x18]` | -184 | E-160 (E−0xA0) | fld [esp+X] |
| 2 | `0x592555` | `d8 54 24 18` `fcom   DWORD PTR [esp+0x18]` | -184 | E-160 (E−0xA0) | fcom [esp+X] |
| 3 | `0x59256A` | `d9 44 24 18` `fld    DWORD PTR [esp+0x18]` | -184 | E-160 (E−0xA0) | fld [esp+X] |
| 4 | `0x59257E` | `d9 44 24 18` `fld    DWORD PTR [esp+0x18]` | -184 | E-160 (E−0xA0) | fld [esp+X] |
| 5 | `0x592598` | `d9 44 24 44` `fld    DWORD PTR [esp+0x44]` | -184 | E-116 (E−0x74) | fld [esp+X] |
| 6 | `0x5925B1` | `d9 44 24 40` `fld    DWORD PTR [esp+0x40]` | -184 | E-120 (E−0x78) | fld [esp+X] |
| 7 | `0x5925C8` | `d9 44 24 3c` `fld    DWORD PTR [esp+0x3c]` | -184 | E-124 (E−0x7C) | fld [esp+X] |
| 8 | `0x592680` | `83 7c 24 1c 01` `cmp    DWORD PTR [esp+0x1c],0x1` | -184 | E-156 (E−0x9C) | cmp/test [esp+X],imm |
| 9 | `0x592695` | `83 7c 24 28 01` `cmp    DWORD PTR [esp+0x28],0x1` | -184 | E-144 (E−0x90) | cmp/test [esp+X],imm |
| 10 | `0x5926A4` | `38 5c 24 17` `cmp    BYTE PTR [esp+0x17],bl` | -184 | E-161 (E−0xA1) | cmp/test [esp+X],reg |
| 11 | `0x5926E5` | `8b 54 24 34` `mov    edx,DWORD PTR [esp+0x34]` | -184 | E-132 (E−0x84) | mov reg,[esp+X] |
| 12 | `0x5926F6` | `8b 44 24 38` `mov    eax,DWORD PTR [esp+0x38]` | -200 | E-144 (E−0x90) | mov reg,[esp+X] |
| 13 | `0x592745` | `d9 44 24 64` `fld    DWORD PTR [esp+0x64]` | -192 | E-92 (E−0x5C) | fld [esp+X] |
| 14 | `0x59274D` | `8b 4c 24 68` `mov    ecx,DWORD PTR [esp+0x68]` | -192 | E-88 (E−0x58) | mov reg,[esp+X] |
| 15 | `0x592751` | `d9 44 24 3c` `fld    DWORD PTR [esp+0x3c]` | -192 | E-132 (E−0x84) | fld [esp+X] |
| 16 | `0x59275C` | `8b 54 24 6c` `mov    edx,DWORD PTR [esp+0x6c]` | -192 | E-84 (E−0x54) | mov reg,[esp+X] |
| 17 | `0x592760` | `d9 44 24 50` `fld    DWORD PTR [esp+0x50]` | -192 | E-112 (E−0x70) | fld [esp+X] |
| 18 | `0x59276B` | `8b 44 24 70` `mov    eax,DWORD PTR [esp+0x70]` | -192 | E-80 (E−0x50) | mov reg,[esp+X] |
| 19 | `0x5927DD` | `8b 4c 24 1c` `mov    ecx,DWORD PTR [esp+0x1c]` | -184 | E-156 (E−0x9C) | mov reg,[esp+X] |
| 20 | `0x592803` | `8b 4c 24 34` `mov    ecx,DWORD PTR [esp+0x34]` | -184 | E-132 (E−0x84) | mov reg,[esp+X] |
| 21 | `0x592807` | `8b 54 24 4c` `mov    edx,DWORD PTR [esp+0x4c]` | -184 | E-108 (E−0x6C) | mov reg,[esp+X] |
| 22 | `0x59280F` | `8b 4c 24 50` `mov    ecx,DWORD PTR [esp+0x50]` | -184 | E-104 (E−0x68) | mov reg,[esp+X] |
| 23 | `0x592817` | `8b 4c 24 58` `mov    ecx,DWORD PTR [esp+0x58]` | -184 | E-96 (E−0x60) | mov reg,[esp+X] |
| 24 | `0x592822` | `8b 4c 24 2c` `mov    ecx,DWORD PTR [esp+0x2c]` | -184 | **E-140 (E−0x8C)** | mov reg,[esp+X] |
| 25 | `0x59282C` | `8b 54 24 54` `mov    edx,DWORD PTR [esp+0x54]` | -184 | E-100 (E−0x64) | mov reg,[esp+X] |
| 26 | `0x592848` | `8b 54 24 30` `mov    edx,DWORD PTR [esp+0x30]` | -184 | E-136 (E−0x88) | mov reg,[esp+X] |
| 27 | `0x59284C` | `8b 4c 24 28` `mov    ecx,DWORD PTR [esp+0x28]` | -184 | E-144 (E−0x90) | mov reg,[esp+X] |
| 28 | `0x592858` | `8a 54 24 1b` `mov    dl,BYTE PTR [esp+0x1b]` | -188 | E-161 (E−0xA1) | mov reg,[esp+X] |
| 29 | `0x592882` | `8b 54 24 30` `mov    edx,DWORD PTR [esp+0x30]` | -200 | E-152 (E−0x98) | mov reg,[esp+X] |
| 30 | `0x5928AD` | `8b 84 24 a4 00 00 00` `mov    eax,DWORD PTR [esp+0xa4]` | -184 | E-20 (E−0x14) | mov reg,[esp+X] |
| 31 | `0x5928BA` | `8b 4c 24 24` `mov    ecx,DWORD PTR [esp+0x24]` | -188 | E-152 (E−0x98) | mov reg,[esp+X] |
| 32 | `0x5928E5` | `db 84 24 98 00 00 00` `fild   DWORD PTR [esp+0x98]` | -184 | E-32 (E−0x20) | fild [esp+X] |
| 33 | `0x5928EC` | `8b 94 24 88 00 00 00` `mov    edx,DWORD PTR [esp+0x88]` | -184 | E-48 (E−0x30) | mov reg,[esp+X] |
| 34 | `0x5928F3` | `8b 84 24 8c 00 00 00` `mov    eax,DWORD PTR [esp+0x8c]` | -184 | E-44 (E−0x2C) | mov reg,[esp+X] |
| 35 | `0x592912` | `8b 94 24 a4 00 00 00` `mov    edx,DWORD PTR [esp+0xa4]` | -184 | E-20 (E−0x14) | mov reg,[esp+X] |
| 36 | `0x592919` | `8a 8c 24 a0 00 00 00` `mov    cl,BYTE PTR [esp+0xa0]` | -184 | E-24 (E−0x18) | mov reg,[esp+X] |
| 37 | `0x592933` | `db 44 24 1c` `fild   DWORD PTR [esp+0x1c]` | -184 | E-156 (E−0x9C) | fild [esp+X] |
| 38 | `0x592947` | `db 44 24 2c` `fild   DWORD PTR [esp+0x2c]` | -184 | **E-140 (E−0x8C)** | fild [esp+X] |
| 39 | `0x592983` | `8b 4c 24 38` `mov    ecx,DWORD PTR [esp+0x38]` | -184 | E-128 (E−0x80) | mov reg,[esp+X] |
| 40 | `0x592A34` | `8b 54 24 20` `mov    edx,DWORD PTR [esp+0x20]` | -184 | E-152 (E−0x98) | mov reg,[esp+X] |
| 41 | `0x592A46` | `8b 8c 24 ac 00 00 00` `mov    ecx,DWORD PTR [esp+0xac]` | -184 | E-12 (E−0x0C) | mov reg,[esp+X]（SEH 次ポインタ） |

- **read 41 件 / lea 9 件 / store 68 件**（`[esp+0]` の引数退避 4 件を除く）。
- **最終 read 命令 = `0x592A46`**。関数の最終命令は `0x592A5F` `c3 ret`。
- `push [esp+X]` 形は 0 件。`test [esp+X],..` も 0 件（`test` は全てレジスタ）。
- **`lea reg,[esp+X]` は 9 件**（値 read ではない）:

| addr | raw | D | 絶対 slot | 用途 |
|---|---|---|---|---|
| `0x5923B0` | `8d 84 24 ac 00 00 00` `lea    eax,[esp+0xac]` | -184 | E-12 | SEH レコードのアドレス |
| `0x5925F7` | `8d 4c 24 28` `lea    ecx,[esp+0x28]` | -192 | E-152 | 文字列 CString の this |
| `0x592651` | `8d 4c 24 28` `lea    ecx,[esp+0x28]` | -192 | E-152 | 同上（`0x4028D0` assign 先） |
| `0x59266E` | `8d 44 24 28` `lea    eax,[esp+0x28]` | -192 | E-152 | `sprintf` 出力先 |
| `0x5926EB` | `8d 4c 24 50` `lea    ecx,[esp+0x50]` | -188 | E-108 | `0x576670` arg8（out 構造体） |
| `0x5926FC` | `8d 4c 24 44` `lea    ecx,[esp+0x44]` | -208 | **E-140** | `0x576670` arg3 = **&(E−0x8C)** |
| `0x592701` | `8d 54 24 38` `lea    edx,[esp+0x38]` | -212 | E-156 | `0x576670` arg2 = &(E−0x9C) |
| `0x592706` | `8d 44 24 40` `lea    eax,[esp+0x40]` | -216 | E-152 | `0x576670` arg1 = &(E−0x98) |
| `0x59285C` | `8d 44 24 70` `lea    eax,[esp+0x70]` | -188 | E-76 | `0x578C10` の by-value 構造体 |

- `0x5926EF` の `51 push ecx` は 1 バイト命令として objdump に存在する（496 命令が `0x592390..0x592A5F` を隙間 0 で覆うことをバイト長で検算済み）。この push を落とすと `0x5926F6` の slot が E−0x8C に化ける（既知の ±4 ずれの正体）。

### 3. E−0x8C（E−140, 0xFD5）の read `[確定(命令)]`

**値 read = 2 件。0 件ではない。**

| addr | raw | 消費内容 |
|---|---|---|
| `0x592822` | `8b 4c 24 2c` `mov    ecx,DWORD PTR [esp+0x2c]` | **比較**: 直後 `0x592826` `3b cb` `cmp ecx,ebx`（0 判定）→ `0x592834` で E−0x2C へ退避、0 のとき `0x59283D` で `0x7fffffff` に置換 |
| `0x592947` | `db 44 24 2c` `fild   DWORD PTR [esp+0x2c]` | **引数（算術: int→FP）**: `0x59294B` push ecx → `0x592951` `push 0xfca` → `0x592956` `call 0x58CEB0`（既存裁定 = `UpdateFloat`、TODO_re49 row518/v615） |

- さらに **lea 1 件**（値 read ではない）: `0x5926FC` `lea ecx,[esp+0x44]` で **&(E−0x8C) を `0x576670` の arg3** として渡す（v679_06 の argv 表 arg3 = `&(E-140)` と一致）。callee 側がこのアドレスを読むかは本レーンの範囲外（`0x576670` は触れない指定）。
- `0x592947` の読み手が「0xFD5 の生値」か「正規化コピー」かは経路で変わる:
  - `0x5926A8`（`jne 0x592784`）と `0x5926B6`（`jne 0x592784`）を抜けて `0x576670` 経路に入った場合、`0x59277F` `e9 af 01 00 00` `jmp 0x592933` で `0x5928E5..0x592930` を飛ばすため、E−0x8C は `0x592417` の `f2i(0xFD5)` のまま。
  - それ以外の経路では `0x592909` が E−0x8C を E−0x2C の値（= `0x592822` で読んだ 0xFD5 の正規化値）で上書きしてから `0x592947` に来る。

### 4. E−0x8C への store（再 store の有無）`[確定(命令)]`

| addr | raw | D | 値の出所 |
|---|---|---|---|
| `0x592417` | `89 44 24 30` `mov    DWORD PTR [esp+0x30],eax` | -188 | `f2i(GetFloat(0xFD5))`（`0x592406` call `0x588BD0`、`0x59240B` call `0x9828C0`） |
| `0x592909` | `89 44 24 34` `mov    DWORD PTR [esp+0x34],eax` | -192 | `0x5928F3` `mov eax,DWORD PTR [esp+0x8c]`（= E−0x2C）→ 同じ 0xFD5 の正規化値 |

- **E−0x8C への store は計 2 件、うち再 store は 1 件（`0x592909`）**。値は 0xFD5 の再書き込み（0 のとき `0x7fffffff`）で、別の trait ではない。
- 既存 store 表（`out/v679_06.txt`）は `0x592390..0x592720` で切れており `0x592909` を含まない。**表の範囲外に store がある**（同表の「E-140 = ftol(0xFD5)」1 件だけでは足りない）。

### 5. E−0x5C（E−92）と E−0x70（E−112）の書き込み元 `[確定(命令)]`

| slot | store addr | raw | 供給元 |
|---|---|---|---|
| E−0x5C | `0x5923D4` | `d9 5c 24 5c` `fstp   DWORD PTR [esp+0x5c]` | **trait `0xFAD`**: `0x5923C4` `push 0xfad` → `0x5923CF` `call 0x588BD0`（GetFloat）→ fstp。**この 1 件のみ** |
| E−0x70 | `0x5923EB` | `d9 5c 24 4c` `fstp   DWORD PTR [esp+0x4c]` | **trait `0xFAC`**: `0x5923D8` `push 0xfac` → `0x5923DF` call → `0x5923E4` `d9 e0` `fchs` → fstp（= −y） |
| E−0x70 | `0x592791` | `89 44 24 48` `mov    DWORD PTR [esp+0x48],eax` | trait ではない: `0x592784` `push 0xdc` → `0x592789` `call 0x401F00`（malloc, GT_CHEATSHEET 表記）の戻り値 → `0x5927A4` `call 0x70B780` で構築する確保オブジェクト |

- E−0x5C は **store 1 件 / read 1 件**（`0x592745`）、E−0x70 は **store 2 件 / read 1 件**（`0x592760`）。E−0x70 の 2 件目（`0x592791`）は `0x592784` 分岐（wrap しない経路）だけを通り、この経路は `0x592760` に到達しないため寿命は衝突しない。
- 既知の render ローカル trait slot（E−0x84=0xFD1 / E−0x8C=0xFD5 / E−0x90=0xFD6 / E−0x9C=0xFD4 / E−0x88=0xFD7 / E−0xA1=0xFD8 / E−0x80=0x5894D0 戻り）とは**別スロット**。座標系ローカル（0xFA）、wrap 系（0xFD4..0xFD8）とは独立。

### 6. `edi+0x54` / `edi+0x5c` への流れ（1 行）`[確定(命令)]`

E−0x5C（0xFAD）→ `0x592745` `fld [E−0x5C]` → `0x592755` `mov [edi+0x54]` / E−0x70（−0xFAC）→ `0x592760` `fld [E−0x70]` → `0x59276F` `mov [edi+0x5c]`（中間の `edi+0x58` ← `0x592751` `fld [E−0x84]`（アルファ×スケール）は `0x592764` store）。

### 7. 検算（既知 slot との一致）`[確定(命令)]`

- `0x592441` `89 44 24 38` `mov DWORD PTR [esp+0x38],eax` は D=−188 → **E−132 = E−0x84**。この eax は `0x592425` `push 0xfd1` → `0x592430` GetFloat → `0x592435` f2i の戻り。**justify = E−0x84 = 0xFD1 で一致**（`out/v679_06.txt` の「`@00592441 E-132 = ftol(0xFD1)`」と同じ絶対番地）。
- `0x592417` は **E−140 = E−0x8C = 0xFD5** で一致。
- 追加の一致: `0x5926F6` は D=−200 で E−144（0xFD6）— `out/v679_07.txt` の「`0x5926f6 d=-200`」と一致（既知の ±4 ずれの発生源 `0x5926EF push ecx` を数えた結果）。
- 独立な閉合検算: `0x592A5F` の `ret` 時点で D=0。

### 8. 既存文書との不一致（コードが正）

- `tmp/re/v721_text_draw_canon.md` §2 の `00592425 push 0xfd1 ; GetFloat(0xFD1) ; f2i -> [esp+0x2c]` は、その時点の `[esp+0x2c]` が **D=−188 → E−0x90（= 0xFD6 の f2i）** を指すため、**0xFD1 の格納先としては誤り**。0xFD1 の f2i は `0x592441` の `[esp+0x38]` = **E−0x84** に入る（本節 7 の実測）。justify を 0xFD1 とする結論自体は `0x592441` で裏付けられる。

---

## 判定

- 条件1（prologue の列挙と D₀）: **PASS** `[確定(命令)]` — D₀ = E−184、`ret` で D=0。
- 条件2（全 read 表・件数・最終アドレス）: **PASS** `[確定(命令)]` — 値 read 41 件 + lea 9 件、最終 read `0x592A46`、関数末尾 `0x592A5F ret`。
- 条件3（E−0x8C の read 件数）: **PASS（2 件）** `[確定(命令)]` — `0x592822`（比較）と `0x592947`（`0x58CEB0` の引数）。**「0 件」という事前期待は否定された**ため `[確定(命令)(negative)]` は付けない。別途 lea 1 件（`0x5926FC` = `0x576670` arg3）。
- 条件4（E−0x8C の再 store）: **PASS（1 件）** `[確定(命令)]` — `0x592909`（値 E−0x2C、0xFD5 の正規化値）。
- 条件5（E−0x5C / E−0x70 の供給元）: **PASS** `[確定(命令)]` — E−0x5C ← `0xFAD`（1 件のみ）/ E−0x70 ← `−0xFAC`（`fchs`）＋ malloc 戻り値 1 件。
- 条件6（edi+0x54 / +0x5c の対応）: **PASS** `[確定(命令)]` — E−0x5C → `edi+0x54`、E−0x70 → `edi+0x5c`。
- 条件7（E−0x84=justify の検算）: **PASS** `[確定(命令)]` — `0x592441` が E−0x84 で 0xFD1。

---

## 陰性対照

- **旧仮説の否定（陰性対照の代わり）**: 本チケットの前提「E−0x8C の read = 0 件なら negative」は **成立しない**。`0x592822` と `0x592947` の 2 件が値 read として存在する。0 件判定を出す前に read 表を全件通した結果で、`read 0` を主張する側が誤りだった。
- **計測器の陰性対照 1（0 を 0 と出せるか）**: 同じ走査で「store はあるが `[esp+X]` 値 read が 0 件」の slot を列挙できる。実例: E−0x28（store `0x5927D6` のみ）、E−0x24（store `0x59286D`/`0x5928CE`）、E−0x34（store `0x5927C7`）、E−0x38/E−0x3C/E−0x40/E−0x44/E−0x48 はいずれも R=0。**走査は 0 を 0 と返す**ので、E−0x8C の R=2 は数え上げの副作用ではない。
- **計測器の陰性対照 2（既知アンカー）**: 独立資料 `out/v679_06.txt` の `E-132=ftol(0xFD1)` と `E-140=ftol(0xFD5)` に、私の絶対番地が一致（§7）。D 追跡が 1 箇所でもずれれば両方が 4 ずれるので、ここが通ることは slot 表全体の検算になる。
- **計測器の陰性対照 3（閉合）**: `ret` で D=0。`sub esp,0x98` + push 3 + push 4 + cookie 1 = 184、epilogue の pop 5 + `add esp,0xA4` = 184。

---

## 未確定

- `0x576670`（`0x5926FC` の arg3 = &E−0x8C を受け取る先）が当該アドレスを**値として読むか書くか**は未確認（本レーンの専有外・触れない指定）。したがって「0xFD5 がレイアウト計算に効く」の実体は `0x576670` 側の裁定に依存する。
- `0x58CEB0` を `UpdateFloat` とするのは既存裁定（`tmp/re/TODO_re49.md` row518/v615、xOBSE 一次資料）の引用であり、本レーンで再検証していない。`0x5928FE push 0xfef` / `0x59293D push 0xfcb` / `0x592951 push 0xfca` が「書く」であることは call 形（最後の push が trait）までで、書き込み先の意味は未確認。
- `0xFAD`=x / `0xFAC`=y の名前は `tmp/re/v721_text_draw_canon.md` §2 の既存裁定に依拠（trait 番号と fchs の存在は `[確定(命令)]`、x/y の意味付けは `[部分確定]`）。
- E−0x70 の 2 件目（`0x592791` の malloc 戻り値）を読む命令は本関数内に無い（`0x5927AD` で `[esi+0x24]` へ渡す）。ポインタの寿命と解放は未確認。

---

## 来歴

- v679（`out/v679_06.txt` / `out/v679_07.txt`）: FUN_00592390 の store 表（`0x592390..0x592720`）と layout argv 表。本レーンはその後半 `0x592720..0x592A5F` を含む全域を read 側から再計算。
- v721（`tmp/re/v721_text_draw_canon.md`）: render の入口 trait 読みと font 解決。§2 の `f2i -> [esp+0x2c]` は本稿 §8 で訂正（絶対番地の取り違え）。
- v738（`D:\re\v738_probe_readslots.py`, メイン試作）: capstone 線形逆アセンブルが `0x5926EF` の 1 バイト `push ecx` を落とし、`0x5926F6` を E−0x8C と誤認（±4 ずれ）。本稿は objdump のバイト列を正とし、496 命令の連続性（隙間 0）をバイト長で検算して排除。
- v739（本稿）: `[esp+X]` の値 read 41 / lea 9 / store 68 を全件化。E−0x8C は read 2 + lea 1、再 store 1。E−0x5C←0xFAD、E−0x70←−0xFAC、最終的に `edi+0x54`/`edi+0x5c`。

台帳追記用: `v739 | FUN_00592390 render | D0=E−184(閉合0), read 41+lea 9, E−0x8C: read 2(0x592822 cmp / 0x592947 fild→0x58CEB0) + lea 1(0x5926FC=0x576670 arg3) + 再store 1(0x592909←E−0x2C), E−0x5C←0xFAD x(0x5923D4), E−0x70←fchs(0xFAC) y(0x5923EB)+malloc(0x592791), edi+0x54←E−0x5C / edi+0x5c←E−0x70, 検算 0x592441=E−0x84=0xFD1 / 0x592417=E−0x8C=0xFD5 / 0x5926F6=E−0x90 OK`
