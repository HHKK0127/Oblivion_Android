id: v762
title: v762 — `0x57E7C0` のクランプ上下限の由来（`0x57E330` の意味・`0xA3D0C0` の実値・3 スロットの役割割当）
claim: 判定語 [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0x57E330, 0xA3D0C0, 0xA2FAA0, 0xA2F928, 0x1b20, 0x57E2D0, 0x57E390, 0x57E3F0, 0x57E7C0, 0x1b24, 0x57E911, 0x57E93D
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x57E7C0, status: hypothesis, text: "# v762 — `0x57E7C0` のクランプ上下限の由来（`0x57E330` の意味・`0xA3D0C0` の実値・3 スロットの役割割当）"}
  - {target: 0x400000, status: hypothesis, text: "対象: `Oblivion.exe` v1.2.0416（`/mnt/d/re/Oblivion.exe`、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B、ImageBase `0x400000`）。"}
  - {target: 0x57E330, status: hypothesis, text: "### 1. `0x57E330` の本体と戻り値 = **仮想幅の半分（virtW/2）**"}
  - {target: 0x57E330, status: hypothesis, text: "`0x57E330`（本体 33 命令、`ret`）は `0x57D7A0`（virtW）と同一の式で「仮想幅」を求め、最後に定数 `0xA2FAA0` を掛ける:"}
  - {target: 0x8, status: hypothesis, text: "57e330: 83 ec 08             sub   esp,0x8"}
  - {target: 0xb06c4c, status: hypothesis, text: "57e333: db 05 4c 6c b0 00    fild  DWORD PTR ds:0xb06c4c   ; st0 = iSizeW (W)"}
  - {target: 0xb06c50, status: hypothesis, text: "57e33c: db 05 50 6c b0 00    fild  DWORD PTR ds:0xb06c50   ; st0 = iSizeH (H)"}
  - {target: 0x4, status: hypothesis, text: "57e349: d9 44 24 04          fld   DWORD PTR [esp+0x4]    ; st0 = H, st1 = W"}
  - {target: 0x5, status: hypothesis, text: "57e351: f6 c4 05             test  ah,0x5"}
  - {target: 0x57e360, status: hypothesis, text: "57e354: 7a 0a                jp    0x57e360                ; H >= W → 縦長枝"}
  - {target: 0xa68d70, status: hypothesis, text: "57e358: dc 0d 70 8d a6 00    fmul  QWORD PTR ds:0xa68d70   ; ×960.0(double)  → virtW"}
  - {target: 0x57e36a, status: hypothesis, text: "57e35e: eb 0a                jmp   0x57e36a"}
  - {target: 0xa688a8, status: hypothesis, text: "57e360: dd d9 / dd d8 / d9 05 a8 88 a6 00   fstp st(1); fstp st(0); fld 0xa688a8  ; 1280.0f"}
  - {target: 0xa2faa0, status: hypothesis, text: "57e370: dc 0d a0 fa a2 00    fmul  QWORD PTR ds:0xa2faa0   ; ★ ×0.5(double)"}
  - {target: 0x4, status: hypothesis, text: "57e376: d9 5c 24 04          fstp  DWORD PTR [esp+0x4]"}
  - {target: 0x4, status: hypothesis, text: "57e37a: d9 44 24 04          fld   DWORD PTR [esp+0x4]"}
  - {target: 0xA2FAA0, status: hypothesis, text: "- `0xA2FAA0` = **0.5**（double `000000000000e03f`）。→ **`0x57E330()` = 仮想幅 × 0.5 = 仮想W/2**。`[確定(命令)]`"}
  - {target: 0x57E330, status: hypothesis, text: "- 式は v596 §2.2 の virtW（横長 `W/H×960` / 縦長 `1280`）と一致。→ v596 の「`0x57E330`=`+virtW/2`」を実読で再確認。`[確定(命令)]`"}
  - {target: 0x57E2D0, status: hypothesis, text: "- 同型ファミリ（v596 §2.4 と一致）: `0x57E2D0`=`−virtW/2`（`fchs` あり）／`0x57E3F0`=`+virtH/2`（virtH 式＋`fmul 0.5`）／`0x57E390`=`−virtH/2`（virtH 式＋`fchs`＋`fmul 0.5`）。`[確定(命令)]`"}
  - {target: 0x57E2D0, status: hypothesis, text: "| `0x57E2D0` | `57e2d0` | **−virtW/2** | virtW 式 → `fchs` → `fmul 0xa2faa0` |"}
  - {target: 0x57E330, status: hypothesis, text: "| `0x57E330` | `57e330` | **+virtW/2** | virtW 式 → `fmul 0xa2faa0` |"}
  - {target: 0x57E390, status: hypothesis, text: "| `0x57E390` | `57e390` | **−virtH/2** | virtH 式 → `fchs` → `fmul 0xa2faa0` |"}
  - {target: 0x57E3F0, status: hypothesis, text: "| `0x57E3F0` | `57e3f0` | **+virtH/2** | virtH 式 → `fmul 0xa2faa0` |"}
  - {target: 0xA3D0C0, status: hypothesis, text: "### 2. 定数 `0xA3D0C0` の実値 = **2.0（double）**"}
  - {target: 0x628000, status: hypothesis, text: "PE セクションは `.rdata` RVA `0x628000` / raw `0x627200`（差 `0xE00`）。file offset = VA − `0x400000` − `0xE00`。"}
  - {target: 0xA3D0C0, status: hypothesis, text: "| `0xA3D0C0` | `0x63C2C0` | `0000000000000040` | **2.0** | x クランプ両限の −2.0（`0x57E844`/`0x57E881` `fsub`） |"}
  - {target: 0xA2FAA0, status: hypothesis, text: "| `0xA2FAA0` | `0x62ECA0` | `000000000000e03f` | 0.5 | `0x57E2D0/0x57E330/0x57E390/0x57E3F0` の ÷2 |"}
  - {target: 0xA2F928, status: hypothesis, text: "| `0xA2F928` | `0x62EB28` | `000000000000f03f` | 1.0 | z クランプ両限の +1.0（`0x57E8CC`/`0x57E911` `fadd`） |"}
  - {target: 0xA68D70, status: hypothesis, text: "- 整合（v596 と同値・別ファイル比較）: `0xA68D70`=`960.0d`、`0xA688A0`=`1280.0d`、`0xA688A8`=`1280.0f`、`0xA68D78`=`960.0f`、`0xA68D08`=`0.74d` をすべて再読して一致 → マッピングは正。`[確定(命令)]`"}
  - {target: 0xA3D0C0, status: hypothesis, text: "- zword `resolve_data` の `bytes.file_offset`（`0xA3D0C0`→6537920=`0x63C2C0` / `0xA2FAA0`→6483104=`0x62ECA0` / `0xA2F928`→6482728=`0x62EB28`）と一致。`[確定(命令)]`"}
  - {target: 0xB06C4C, status: hypothesis, text: "- `iSizeW`(`0xB06C4C`)=640 / `iSizeH`(`0xB06C50`)=480（初期値、`.data` 実読）。`[確定(命令)]`"}
  - {target: 0x57E7C0, status: hypothesis, text: "### 3. `0x57E7C0` は「2 つの軸クランプ」を持つ（x と z）。`[esp+0x8]/[esp+0x18]/[esp+0x20]` はブロックごとに再利用される"}
  - {target: 0x57E7C0, status: hypothesis, text: "`0x57E7C0` は tile ノード（`[[esi+0x1c]+0x24]`）の `+0x54`(x) / `+0x58`(y) / `+0x5c`(z) を更新する。読み込みと書き戻しの実読:"}
  - {target: 0x54, status: hypothesis, text: "57e82a: 8b 50 54    mov edx,[eax+0x54]   ; x_old"}
  - {target: 0x58, status: hypothesis, text: "57e82d: 8b 48 58    mov ecx,[eax+0x58]   ; y_old"}
  - {target: 0x5c, status: hypothesis, text: "57e834: 8b 50 5c    mov edx,[eax+0x5c]   ; z_old  → [esp+0x34]"}
  - {target: 0x54, status: hypothesis, text: "57e953: 83 c0 54    add eax,0x54"}
  - {target: 0x54, status: hypothesis, text: "57e956: 89 08       mov [eax],ecx        ; +0x54 = x_final (S2C)"}
  - {target: 0x58, status: hypothesis, text: "57e958: 89 50 04    mov [eax+4],edx      ; +0x58 = S30"}
  - {target: 0x5c, status: hypothesis, text: "57e95b: 89 78 08    mov [eax+8],edi      ; ★ +0x5c = z_final (S34)"}
  - {target: 0x5c, status: hypothesis, text: "→ **ブロック 2 の結果（S34）が `+0x5c` に入る**。したがって `+0x5c` クランプは `0x57E8F5`〜`0x57E93D`。`[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "**ブロック 1 = x 軸クランプ（`+0x54`、入力＝マウス X）**"}
  - {target: 0x403190, status: hypothesis, text: "57e80e: call 0x403190(1)          ; eax = [+0x1b20] = マウス X（v749）"}
  - {target: 0x57d7a0, status: hypothesis, text: "57e84e: call 0x57d7a0             ; virtW"}
  - {target: 0xb06c4c, status: hypothesis, text: "57e853: da 35 4c 6c b0 00  fidiv [0xb06c4c]  ; virtW / W"}
  - {target: 0x8, status: hypothesis, text: "57e859: da 4c 24 08        fimul [esp+0x8]    ; × S8(=マウス X)"}
  - {target: 0x2c, status: hypothesis, text: "57e85d: d8 44 24 2c        fadd  [esp+0x2c]   ; + x_old"}
  - {target: 0x20, status: hypothesis, text: "57e861: dd 54 24 20        fst   [esp+0x20]   ; S20[8B] = x_new（自己値）"}
  - {target: 0x57e330, status: hypothesis, text: "57e83f/844/84a: call 0x57e330 ; fsub 0xa3d0c0(2.0) ; fstp [esp+0x18]  ; S18 = virtW/2−2.0"}
  - {target: 0x57e870, status: hypothesis, text: "57e869: fcom st(1)  ; 0x57e870 jp      ; min(S18, S20)"}
  - {target: 0x8, status: hypothesis, text: "57e878: dd 5c 24 08        fstp  [esp+0x8]    ; S8[8B] = min(x_new, virtW/2−2.0)"}
  - {target: 0x57e2d0, status: hypothesis, text: "57e87c/881: call 0x57e2d0 ; fsub 0xa3d0c0     ; −virtW/2−2.0（下限・inline）"}
  - {target: 0x57e892, status: hypothesis, text: "57e88b: fcomp st(1) ; 0x57e892 jnp"}
  - {target: 0x20, status: hypothesis, text: "57e896/89a: fld [esp+0x20]; fld [esp+0x18]    ; max 側の再計算"}
  - {target: 0x5c, status: hypothesis, text: "**ブロック 2 = z 軸クランプ（`+0x5c`、入力＝マウス Y）** ← 本件の対象"}
  - {target: 0x57e3f0, status: hypothesis, text: "57e8c7: call 0x57e3f0             ; +virtH/2"}
  - {target: 0xa2f928, status: hypothesis, text: "57e8cc: dc 05 28 f9 a2 00  fadd  0xa2f928     ; + 1.0(double)"}
  - {target: 0x8, status: hypothesis, text: "57e8d2: dd 5c 24 08        fstp  [esp+0x8]    ; ★ S8[8B] = virtH/2 + 1.0（上限）"}
  - {target: 0x34, status: hypothesis, text: "57e8d6: d9 44 24 34        fld   [esp+0x34]   ; z_old"}
  - {target: 0x20, status: hypothesis, text: "57e8da: dd 5c 24 20        fstp  [esp+0x20]   ; S20[8B] = z_old"}
  - {target: 0x57d7f0, status: hypothesis, text: "57e8de/8e3/8e9/8ed/8f1:  call 0x57d7f0 ; fidiv [0xb06c50] ; fimul [esp+0x14] ; fsubr [esp+0x20] ; fst [esp+0x20]"}
  - {target: 0x1b24, status: hypothesis, text: "→ z_new = z_old − (virtH/H)·[+0x1b24](マウス Y)   ; ★ S20 = z_new（自己値）"}
  - {target: 0x8, status: hypothesis, text: "57e8f5: dd 44 24 08        fld   [esp+0x8]    ; st0 = S8(=上限), st1 = S20(=z_new)"}
  - {target: 0x5, status: hypothesis, text: "57e8fd: f6 c4 05           test  ah,0x5"}
  - {target: 0x57e906, status: hypothesis, text: "57e900: 7a 04              jp    0x57e906     ; 上限 >= z_new"}
  - {target: 0x18, status: hypothesis, text: "57e908: dd 5c 24 18        fstp  [esp+0x18]    ; ★ S18[8B] = min(z_new, 上限)（中間値）"}
  - {target: 0x57e390, status: hypothesis, text: "57e90c: call 0x57e390             ; −virtH/2"}
  - {target: 0xa2f928, status: hypothesis, text: "57e911: dc 05 28 f9 a2 00  fadd  0xa2f928     ; ★ + 1.0 → 下限 = −virtH/2 + 1.0（inline・スロット外）"}
  - {target: 0x18, status: hypothesis, text: "57e917: dd 44 24 18        fld   [esp+0x18]   ; st0 = S18, st1 = 下限"}
  - {target: 0x5, status: hypothesis, text: "57e91f: f6 c4 05           test  ah,0x5"}
  - {target: 0x57e93d, status: hypothesis, text: "57e922: 7b 19              jnp   0x57e93d     ; S18 < 下限 → 下限 を採用"}
  - {target: 0x20, status: hypothesis, text: "57e926: dd 44 24 20        fld   [esp+0x20]   ; z_new"}
  - {target: 0x8, status: hypothesis, text: "57e92a: dd 44 24 08        fld   [esp+0x8]    ; 上限"}
  - {target: 0x57e935, status: hypothesis, text: "57e92e: fcom st(1) ; 0x57e935 jp"}
  - {target: 0x57E330, status: hypothesis, text: "| 1 | `0x57E330` の意味 | **仮想幅の半分 `virtW/2`**（virtW 式 × 0.5） | `[確定(命令)]` |"}
  - {target: 0xA3D0C0, status: hypothesis, text: "| 2 | `0xA3D0C0` の実値 | **2.0（double）** | `[確定(命令)]` |"}
  - {target: 0x5c, status: hypothesis, text: "| 3a | z クランプ（`+0x5c`）の**下限** | `0x57E390() + 0xA2F928` = **−virtH/2 + 1.0**（inline、3 スロットの外） | `[確定(命令)]` |"}
  - {target: 0x8, status: hypothesis, text: "| 3b | z クランプの**上限** | `[esp+0x8]` = `0x57E3F0() + 0xA2F928` = **+virtH/2 + 1.0** | `[確定(命令)]` |"}
  - {target: 0x20, status: hypothesis, text: "| 3c | z クランプの**自己値** | `[esp+0x20]` = **z_new** = z_old − (virtH/H)·`[+0x1b24]` | `[確定(命令)]` |"}
  - {target: 0x18, status: hypothesis, text: "| 3d | `[esp+0x18]` の役割 | **中間値** = min(自己値, 上限)。**下限でも上限でもない** | `[確定(命令)]` |"}
  - {target: 0x8, status: hypothesis, text: "| `[esp+0x8]` (S8, 8B) | `virtH/2 + 1.0` | **上限** | `0x57E8D2` |"}
  - {target: 0x18, status: hypothesis, text: "| `[esp+0x18]` (S18, 8B) | `min(z_new, 上限)` | **中間値**（限界値ではない） | `0x57E908` |"}
  - {target: 0x20, status: hypothesis, text: "| `[esp+0x20]` (S20, 8B) | `z_new` | **自己値** | `0x57E8F1` |"}
  - {target: 0x57E911, status: hypothesis, text: "| （下限） | `−virtH/2 + 1.0` | **下限** | `0x57E911`（inline） |"}
  - {target: 0x8, status: hypothesis, text: "v748 は「上下限は `[esp+0x8]`=`+0x1b20`(マウス X) / `[esp+0x18]`=`0x57E330()−0xA3D0C0` / `[esp+0x20]`=`z_old`」としたが、これは **ブロック 1（x クランプ）** のスロット内容であり、**z クランプには当てはまらない**。z クランプの 3 スロットは上表のとおり別値。x 側の正しい割当は:"}
  - {target: 0x8, status: hypothesis, text: "| `[esp+0x8]` (S8) | マウス X →（`0x57E878` で）min 結果に上書き | **Δドライバ**（限界値ではない） | `0x57E817`→`0x57E878` |"}
  - {target: 0x18, status: hypothesis, text: "| `[esp+0x18]` (S18) | `virtW/2 − 2.0` | **上限**（x） | `0x57E84A` |"}
  - {target: 0x20, status: hypothesis, text: "| `[esp+0x20]` (S20) | `x_new` | **自己値**（x） | `0x57E861` |"}
  - {target: 0x57E881, status: hypothesis, text: "| （下限 x） | `−virtW/2 − 2.0` | **下限**（x） | `0x57E881`（inline） |"}
  - {target: 0x1b20, status: hypothesis, text: "- つまり **`+0x1b20`/`+0x1b24`（マウス X/Y）は「Δのドライバ」であってクランプ限界ではない**。限界は `±仮想半幅`（±virtW/2 は x、±virtH/2 は z）＋オフセット（x: −2.0、z: +1.0）で、いずれも `iSizeW/iSizeH` 由来の**動的**値。`[確定(命令)]`"}
  - {target: 0x5c, status: hypothesis, text: "- `+0x5c`(z) の限界が `±virtH/2`（縦半幅）で、ドライバがマウス Y であることと整合（x 側は `±virtW/2`・マウス X）。→ ブロック 1=x、ブロック 2=z の同定を裏取り。`[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "| x (`+0x54`) | virtW=1280 | `638.0` | `−642.0` |"}
  - {target: 0x5c, status: hypothesis, text: "| z (`+0x5c`) | virtH=960 | `481.0` | `−479.0` |"}
  - {target: 0x57E8F5, status: hypothesis, text: "- `0x57E8F5 fld [esp+0x8]` で **上限を st(0) にロード**、`fcom st(1)` の **st(1) は自分値 z_new**（`0x57E8F1 fst [esp+0x20]` で直前に置いた計算結果）。"}
  - {target: 0x5, status: hypothesis, text: "- `jp`（= st0 ≥ st1、`test ah,0x5` の C2|C0 偶パリティ）で **上限 ≥ z_new**:"}
  - {target: 0x57E906, status: hypothesis, text: "- `jp` 側 `0x57E906 fstp st(0)` は **st0（上限）を捨て**、残る st0 は **z_new** → 出力 = z_new（小さい方）。"}
  - {target: 0x57E902, status: hypothesis, text: "- fall-through `0x57E902 fstp st(1)` は **st1 に上限を書き戻し pop**、残る st0 は **上限** → 出力 = 上限（小さい方）。"}
  - {target: 0x57E917, status: hypothesis, text: "- `0x57E917 fld [esp+0x18]`（= 前段出力 min）を st(0)、**下限**（`0x57E911` で算出、inline）を st(1) として `fcomp st(1)`（pop）。"}
  - {target: 0x57E922, status: hypothesis, text: "- `jnp`（= st0 < st1）で **min < 下限** → `0x57E922 jnp 0x57e93d`、st0 は **下限** → 出力 = 下限。"}
  - {target: 0x57E924, status: hypothesis, text: "- fall-through では **下限を捨て**（`0x57E924 fstp st(0)`）、`[esp+0x20]`/`[esp+0x8]` から min を再計算 → 出力 = min。"}
  - {target: 0x8, status: hypothesis, text: "- → 出力 = **max(min, 下限)**。**下限は `[esp+0x8]/[esp+0x18]/[esp+0x20]` のどれでもなく、`0x57E911` の inline 値**。よって下限を 3 スロットのいずれかと取り違えていない。`[確定(命令)]`"}
  - {target: 0x8, status: hypothesis, text: "### B. `[esp+0x8]` が「マウス X」であるのは書き込み `0x57E817` の瞬間だけで、z クランプでは別値"}
  - {target: 0x57E817, status: hypothesis, text: "- `0x57E817 89 44 24 0c`（`push 2` 未 pop、esp=R−4）は実効 **R+8** = `[esp+0x8]`（esp=R）と同一スロット。値は `0x403190(1)`=`[+0x1b20]`=マウス X。`[確定(命令)]`"}
  - {target: 0x57E878, status: hypothesis, text: "- しかし `0x57E878` で同スロットは **min 結果**、`0x57E8D2` で **`virtH/2+1.0`** に上書きされる。→ 「マウス X」を z クランプの限界と読むのは誤り。`[確定(命令)]`"}
  - {target: 0x57E330, status: hypothesis, text: "### C. `0x57E330` と `0xA3D0C0` が x 側の値であること"}
  - {target: 0x57E330, status: hypothesis, text: "- `0x57E330()`（virtW/2）は `0x57E83F` で呼ばれ、結果は `0x57E84A` で `[esp+0x18]`（ブロック 1）にのみ入る。`[確定(命令)]`"}
  - {target: 0xA3D0C0, status: hypothesis, text: "- `0xA3D0C0`(2.0) は `0x57E844`（= `0x57E330()−2.0`）と `0x57E881`（= `0x57E2D0()−2.0`）の 2 箇所のみで使われ、いずれもブロック 1（x）。z クランプは `0xA2F928`(1.0) を使う。`[確定(命令)(negative)]`"}
  - {target: 0x57E8AD, status: hypothesis, text: "- `0x57E8AD` 直後の `0x57E8B8 call 0x588bd0`（trait `0xfab` 読み）と `0x57E8C3 [esp+0x30]` の意味（y=`+0x58` に何を書くか）。`0x588bd0` が `ret 4`（`0x588bf9 c2 04 00`）であることは実読済み。`[部分確定]`"}
  - {target: 0x5c, status: hypothesis, text: "- なぜ縦方向（マウス Y 駆動）の格納先が `+0x5c`(z) なのか（エンジン側の座標規約）。本件は「`+0x5c`=`+0x5c`」の同定までで、ノード座標の xyz の意味は未裁定。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `0x57E7C0` の最上位フレームループ（v748/v749 の未確認を継続）。"}
  - {target: 0x5c, status: hypothesis, text: "- v747: `+0x5c` は入力駆動の累積（クランプ付き・非単調）、クランプは `0x57E8F5..0x57E93D`。"}
  - {target: 0x8, status: hypothesis, text: "- v748: クランプ上下限を `[esp+0x8]`=`+0x1b20` / `[esp+0x18]`=`0x57E330()−0xA3D0C0` / `[esp+0x20]`=`z_old` と記載（→ 本便で訂正）。"}
  - {target: 0x1b20, status: hypothesis, text: "- v749: `+0x1b20`=マウス X / `+0x1b24`=マウス Y（DIMOUSESTATE2）。"}
  - {target: 0x57E330, status: hypothesis, text: "- 本便（v762）: `0x57E330`=`virtW/2`（×0.5 実値）／`0xA3D0C0`=2.0(double)／`0x57E7C0` が x と z の 2 クランプを持ち、`[esp+0x8]/[esp+0x18]/[esp+0x20]` はブロック間で再利用されると断定。z クランプ（`+0x5c`）の割当は **上限=`[esp+0x8]`(virtH/2+1.0) / 自己値=`[esp+0x20]`(z_new) / 中間値=`[esp+0x18]` / 下限=inline(−virtH/2+1.0)**。"}
  - {target: 0xA3D0C0, status: hypothesis, text: "- 検証: PE パースの file_offset が zword `resolve_data` と一致（`0xA3D0C0`=`0x63C2C0` ほか）、`0xA68D70`=960.0d 等が v596 と一致。zword `decompile 0x57E7C0` は call 順（`0x57E330`→`0x57E2D0`→`0x57E3F0`→`0x57D7F0`→`0x57E390`）と 2 つの分岐ブロック構造を再現（関数境界は objdump 正）。"}
値表: claims.tsv#42127-42241, targets.tsv

# v762 — `0x57E7C0` のクランプ上下限の由来（`0x57E330` の意味・`0xA3D0C0` の実値・3 スロットの役割割当）

対象: `Oblivion.exe` v1.2.0416（`/mnt/d/re/Oblivion.exe`、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B、ImageBase `0x400000`）。
手段: `objdump_text.txt` 実読（`.text`）＋ 自前 PE パースで `.rdata`/`.data` の 8 バイト実読（zword `resolve_data` の file_offset と一致で裏取り）。
判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 1. `0x57E330` の本体と戻り値 = **仮想幅の半分（virtW/2）**

`0x57E330`（本体 33 命令、`ret`）は `0x57D7A0`（virtW）と同一の式で「仮想幅」を求め、最後に定数 `0xA2FAA0` を掛ける:

```
57e330: 83 ec 08             sub   esp,0x8
57e333: db 05 4c 6c b0 00    fild  DWORD PTR ds:0xb06c4c   ; st0 = iSizeW (W)
57e33c: db 05 50 6c b0 00    fild  DWORD PTR ds:0xb06c50   ; st0 = iSizeH (H)
57e346: d9 04 24             fld   DWORD PTR [esp]        ; st0 = W
57e349: d9 44 24 04          fld   DWORD PTR [esp+0x4]    ; st0 = H, st1 = W
57e34d: d8 d1                fcom  st(1)                   ; H vs W
57e351: f6 c4 05             test  ah,0x5
57e354: 7a 0a                jp    0x57e360                ; H >= W → 縦長枝
57e356: de f9                fdivp st(1),st                ; W/H
57e358: dc 0d 70 8d a6 00    fmul  QWORD PTR ds:0xa68d70   ; ×960.0(double)  → virtW
57e35e: eb 0a                jmp   0x57e36a
57e360: dd d9 / dd d8 / d9 05 a8 88 a6 00   fstp st(1); fstp st(0); fld 0xa688a8  ; 1280.0f
57e36a: d9 1c 24             fstp  DWORD PTR [esp]         ; virtW を float で確定
57e36d: d9 04 24             fld   DWORD PTR [esp]         ; st0 = virtW
57e370: dc 0d a0 fa a2 00    fmul  QWORD PTR ds:0xa2faa0   ; ★ ×0.5(double)
57e376: d9 5c 24 04          fstp  DWORD PTR [esp+0x4]
57e37a: d9 44 24 04          fld   DWORD PTR [esp+0x4]
57e381: c3                   ret
```

- `0xA2FAA0` = **0.5**（double `000000000000e03f`）。→ **`0x57E330()` = 仮想幅 × 0.5 = 仮想W/2**。`[確定(命令)]`
- 式は v596 §2.2 の virtW（横長 `W/H×960` / 縦長 `1280`）と一致。→ v596 の「`0x57E330`=`+virtW/2`」を実読で再確認。`[確定(命令)]`
- 同型ファミリ（v596 §2.4 と一致）: `0x57E2D0`=`−virtW/2`（`fchs` あり）／`0x57E3F0`=`+virtH/2`（virtH 式＋`fmul 0.5`）／`0x57E390`=`−virtH/2`（virtH 式＋`fchs`＋`fmul 0.5`）。`[確定(命令)]`

| 関数 | VA | 値 | 根拠 |
|---|---|---|---|
| `0x57E2D0` | `57e2d0` | **−virtW/2** | virtW 式 → `fchs` → `fmul 0xa2faa0` |
| `0x57E330` | `57e330` | **+virtW/2** | virtW 式 → `fmul 0xa2faa0` |
| `0x57E390` | `57e390` | **−virtH/2** | virtH 式 → `fchs` → `fmul 0xa2faa0` |
| `0x57E3F0` | `57e3f0` | **+virtH/2** | virtH 式 → `fmul 0xa2faa0` |

### 2. 定数 `0xA3D0C0` の実値 = **2.0（double）**

PE セクションは `.rdata` RVA `0x628000` / raw `0x627200`（差 `0xE00`）。file offset = VA − `0x400000` − `0xE00`。

| VA | file offset | 8 バイト（生） | double | 用途 |
|---|---|---|---|---|
| `0xA3D0C0` | `0x63C2C0` | `0000000000000040` | **2.0** | x クランプ両限の −2.0（`0x57E844`/`0x57E881` `fsub`） |
| `0xA2FAA0` | `0x62ECA0` | `000000000000e03f` | 0.5 | `0x57E2D0/0x57E330/0x57E390/0x57E3F0` の ÷2 |
| `0xA2F928` | `0x62EB28` | `000000000000f03f` | 1.0 | z クランプ両限の +1.0（`0x57E8CC`/`0x57E911` `fadd`） |

- 整合（v596 と同値・別ファイル比較）: `0xA68D70`=`960.0d`、`0xA688A0`=`1280.0d`、`0xA688A8`=`1280.0f`、`0xA68D78`=`960.0f`、`0xA68D08`=`0.74d` をすべて再読して一致 → マッピングは正。`[確定(命令)]`
- zword `resolve_data` の `bytes.file_offset`（`0xA3D0C0`→6537920=`0x63C2C0` / `0xA2FAA0`→6483104=`0x62ECA0` / `0xA2F928`→6482728=`0x62EB28`）と一致。`[確定(命令)]`
- `iSizeW`(`0xB06C4C`)=640 / `iSizeH`(`0xB06C50`)=480（初期値、`.data` 実読）。`[確定(命令)]`

### 3. `0x57E7C0` は「2 つの軸クランプ」を持つ（x と z）。`[esp+0x8]/[esp+0x18]/[esp+0x20]` はブロックごとに再利用される

`0x57E7C0` は tile ノード（`[[esi+0x1c]+0x24]`）の `+0x54`(x) / `+0x58`(y) / `+0x5c`(z) を更新する。読み込みと書き戻しの実読:

```
57e82a: 8b 50 54    mov edx,[eax+0x54]   ; x_old
57e82d: 8b 48 58    mov ecx,[eax+0x58]   ; y_old
57e834: 8b 50 5c    mov edx,[eax+0x5c]   ; z_old  → [esp+0x34]
...
57e953: 83 c0 54    add eax,0x54
57e956: 89 08       mov [eax],ecx        ; +0x54 = x_final (S2C)
57e958: 89 50 04    mov [eax+4],edx      ; +0x58 = S30
57e95b: 89 78 08    mov [eax+8],edi      ; ★ +0x5c = z_final (S34)
```

→ **ブロック 2 の結果（S34）が `+0x5c` に入る**。したがって `+0x5c` クランプは `0x57E8F5`〜`0x57E93D`。`[確定(命令)]`

**ブロック 1 = x 軸クランプ（`+0x54`、入力＝マウス X）**

```
57e80e: call 0x403190(1)          ; eax = [+0x1b20] = マウス X（v749）
57e817: 89 44 24 0c               ; S8[4B] = マウス X（esp=R-4 → R+8）
57e84e: call 0x57d7a0             ; virtW
57e853: da 35 4c 6c b0 00  fidiv [0xb06c4c]  ; virtW / W
57e859: da 4c 24 08        fimul [esp+0x8]    ; × S8(=マウス X)
57e85d: d8 44 24 2c        fadd  [esp+0x2c]   ; + x_old
57e861: dd 54 24 20        fst   [esp+0x20]   ; S20[8B] = x_new（自己値）
57e83f/844/84a: call 0x57e330 ; fsub 0xa3d0c0(2.0) ; fstp [esp+0x18]  ; S18 = virtW/2−2.0
57e869: fcom st(1)  ; 0x57e870 jp      ; min(S18, S20)
57e878: dd 5c 24 08        fstp  [esp+0x8]    ; S8[8B] = min(x_new, virtW/2−2.0)
57e87c/881: call 0x57e2d0 ; fsub 0xa3d0c0     ; −virtW/2−2.0（下限・inline）
57e88b: fcomp st(1) ; 0x57e892 jnp
57e896/89a: fld [esp+0x20]; fld [esp+0x18]    ; max 側の再計算
→ x_final = max( min(x_new, virtW/2−2.0), −virtW/2−2.0 )
```

**ブロック 2 = z 軸クランプ（`+0x5c`、入力＝マウス Y）** ← 本件の対象

```
57e8c7: call 0x57e3f0             ; +virtH/2
57e8cc: dc 05 28 f9 a2 00  fadd  0xa2f928     ; + 1.0(double)
57e8d2: dd 5c 24 08        fstp  [esp+0x8]    ; ★ S8[8B] = virtH/2 + 1.0（上限）
57e8d6: d9 44 24 34        fld   [esp+0x34]   ; z_old
57e8da: dd 5c 24 20        fstp  [esp+0x20]   ; S20[8B] = z_old
57e8de/8e3/8e9/8ed/8f1:  call 0x57d7f0 ; fidiv [0xb06c50] ; fimul [esp+0x14] ; fsubr [esp+0x20] ; fst [esp+0x20]
                          → z_new = z_old − (virtH/H)·[+0x1b24](マウス Y)   ; ★ S20 = z_new（自己値）
57e8f5: dd 44 24 08        fld   [esp+0x8]    ; st0 = S8(=上限), st1 = S20(=z_new)
57e8f9: d8 d1              fcom  st(1)         ; 上限 vs z_new
57e8fd: f6 c4 05           test  ah,0x5
57e900: 7a 04              jp    0x57e906     ; 上限 >= z_new
57e902: dd d9              fstp  st(1)         ; （上限 < z_new）→ 上限 を残す
57e906: dd d8              fstp  st(0)         ; （上限 >= z_new）→ z_new を残す
57e908: dd 5c 24 18        fstp  [esp+0x18]    ; ★ S18[8B] = min(z_new, 上限)（中間値）
57e90c: call 0x57e390             ; −virtH/2
57e911: dc 05 28 f9 a2 00  fadd  0xa2f928     ; ★ + 1.0 → 下限 = −virtH/2 + 1.0（inline・スロット外）
57e917: dd 44 24 18        fld   [esp+0x18]   ; st0 = S18, st1 = 下限
57e91b: d8 d9              fcomp st(1)         ; S18 vs 下限, pop
57e91f: f6 c4 05           test  ah,0x5
57e922: 7b 19              jnp   0x57e93d     ; S18 < 下限 → 下限 を採用
57e924: dd d8              fstp  st(0)
57e926: dd 44 24 20        fld   [esp+0x20]   ; z_new
57e92a: dd 44 24 08        fld   [esp+0x8]    ; 上限
57e92e: fcom st(1) ; 0x57e935 jp
57e93d: (st0 を S34 へ)  → z_final = max( min(z_new, virtH/2+1.0), −virtH/2+1.0 )
```

---

## 判定

| # | 問い | 答え | ラベル |
|---|---|---|---|
| 1 | `0x57E330` の意味 | **仮想幅の半分 `virtW/2`**（virtW 式 × 0.5） | `[確定(命令)]` |
| 2 | `0xA3D0C0` の実値 | **2.0（double）** | `[確定(命令)]` |
| 3a | z クランプ（`+0x5c`）の**下限** | `0x57E390() + 0xA2F928` = **−virtH/2 + 1.0**（inline、3 スロットの外） | `[確定(命令)]` |
| 3b | z クランプの**上限** | `[esp+0x8]` = `0x57E3F0() + 0xA2F928` = **+virtH/2 + 1.0** | `[確定(命令)]` |
| 3c | z クランプの**自己値** | `[esp+0x20]` = **z_new** = z_old − (virtH/H)·`[+0x1b24]` | `[確定(命令)]` |
| 3d | `[esp+0x18]` の役割 | **中間値** = min(自己値, 上限)。**下限でも上限でもない** | `[確定(命令)]` |
| 3e | v748 の割当 | **誤り（ブロック 1 = x クランプの値）**。下記「訂正」 | `[確定(命令)]` |

### 3 スロットの役割割当（z クランプ読み時点）

| スロット | z クランプでの内容 | 役割 | 書き込み元 |
|---|---|---|---|
| `[esp+0x8]` (S8, 8B) | `virtH/2 + 1.0` | **上限** | `0x57E8D2` |
| `[esp+0x18]` (S18, 8B) | `min(z_new, 上限)` | **中間値**（限界値ではない） | `0x57E908` |
| `[esp+0x20]` (S20, 8B) | `z_new` | **自己値** | `0x57E8F1` |
| （下限） | `−virtH/2 + 1.0` | **下限** | `0x57E911`（inline） |

### 訂正（v748 §3）

v748 は「上下限は `[esp+0x8]`=`+0x1b20`(マウス X) / `[esp+0x18]`=`0x57E330()−0xA3D0C0` / `[esp+0x20]`=`z_old`」としたが、これは **ブロック 1（x クランプ）** のスロット内容であり、**z クランプには当てはまらない**。z クランプの 3 スロットは上表のとおり別値。x 側の正しい割当は:

| スロット | x クランプ読み時点の内容 | 役割 | 書き込み元 |
|---|---|---|---|
| `[esp+0x8]` (S8) | マウス X →（`0x57E878` で）min 結果に上書き | **Δドライバ**（限界値ではない） | `0x57E817`→`0x57E878` |
| `[esp+0x18]` (S18) | `virtW/2 − 2.0` | **上限**（x） | `0x57E84A` |
| `[esp+0x20]` (S20) | `x_new` | **自己値**（x） | `0x57E861` |
| （下限 x） | `−virtW/2 − 2.0` | **下限**（x） | `0x57E881`（inline） |

- つまり **`+0x1b20`/`+0x1b24`（マウス X/Y）は「Δのドライバ」であってクランプ限界ではない**。限界は `±仮想半幅`（±virtW/2 は x、±virtH/2 は z）＋オフセット（x: −2.0、z: +1.0）で、いずれも `iSizeW/iSizeH` 由来の**動的**値。`[確定(命令)]`
- `+0x5c`(z) の限界が `±virtH/2`（縦半幅）で、ドライバがマウス Y であることと整合（x 側は `±virtW/2`・マウス X）。→ ブロック 1=x、ブロック 2=z の同定を裏取り。`[確定(命令)]`

### 具体値（4:3 設計箱 = 1280×960 のとき）

| 軸 | virtW/virtH | 上限 | 下限 |
|---|---|---|---|
| x (`+0x54`) | virtW=1280 | `638.0` | `−642.0` |
| z (`+0x5c`) | virtH=960 | `481.0` | `−479.0` |

---

## 陰性対照

### A. 自己値を上限/下限に誤認していないこと（fcom のロード順と fstp 分岐で示す）

z クランプの 1 段目（min）:

- `0x57E8F5 fld [esp+0x8]` で **上限を st(0) にロード**、`fcom st(1)` の **st(1) は自分値 z_new**（`0x57E8F1 fst [esp+0x20]` で直前に置いた計算結果）。
- `jp`（= st0 ≥ st1、`test ah,0x5` の C2|C0 偶パリティ）で **上限 ≥ z_new**:
  - `jp` 側 `0x57E906 fstp st(0)` は **st0（上限）を捨て**、残る st0 は **z_new** → 出力 = z_new（小さい方）。
  - fall-through `0x57E902 fstp st(1)` は **st1 に上限を書き戻し pop**、残る st0 は **上限** → 出力 = 上限（小さい方）。
- → 出力 = **min(上限, z_new)**。**上限は st(0) にロードされ、`jp` の分岐先で捨てられる側**。自己値 z_new は **st(1) 側（保持される側）**。よって自己値は限界に誤認されていない。`[確定(命令)]`

z クランプの 2 段目（max）:

- `0x57E917 fld [esp+0x18]`（= 前段出力 min）を st(0)、**下限**（`0x57E911` で算出、inline）を st(1) として `fcomp st(1)`（pop）。
- `jnp`（= st0 < st1）で **min < 下限** → `0x57E922 jnp 0x57e93d`、st0 は **下限** → 出力 = 下限。
- fall-through では **下限を捨て**（`0x57E924 fstp st(0)`）、`[esp+0x20]`/`[esp+0x8]` から min を再計算 → 出力 = min。
- → 出力 = **max(min, 下限)**。**下限は `[esp+0x8]/[esp+0x18]/[esp+0x20]` のどれでもなく、`0x57E911` の inline 値**。よって下限を 3 スロットのいずれかと取り違えていない。`[確定(命令)]`

### B. `[esp+0x8]` が「マウス X」であるのは書き込み `0x57E817` の瞬間だけで、z クランプでは別値

- `0x57E817 89 44 24 0c`（`push 2` 未 pop、esp=R−4）は実効 **R+8** = `[esp+0x8]`（esp=R）と同一スロット。値は `0x403190(1)`=`[+0x1b20]`=マウス X。`[確定(命令)]`
- しかし `0x57E878` で同スロットは **min 結果**、`0x57E8D2` で **`virtH/2+1.0`** に上書きされる。→ 「マウス X」を z クランプの限界と読むのは誤り。`[確定(命令)]`

### C. `0x57E330` と `0xA3D0C0` が x 側の値であること

- `0x57E330()`（virtW/2）は `0x57E83F` で呼ばれ、結果は `0x57E84A` で `[esp+0x18]`（ブロック 1）にのみ入る。`[確定(命令)]`
- `0xA3D0C0`(2.0) は `0x57E844`（= `0x57E330()−2.0`）と `0x57E881`（= `0x57E2D0()−2.0`）の 2 箇所のみで使われ、いずれもブロック 1（x）。z クランプは `0xA2F928`(1.0) を使う。`[確定(命令)(negative)]`

---

## 未確認

- `0x57E8AD` 直後の `0x57E8B8 call 0x588bd0`（trait `0xfab` 読み）と `0x57E8C3 [esp+0x30]` の意味（y=`+0x58` に何を書くか）。`0x588bd0` が `ret 4`（`0x588bf9 c2 04 00`）であることは実読済み。`[部分確定]`
- なぜ縦方向（マウス Y 駆動）の格納先が `+0x5c`(z) なのか（エンジン側の座標規約）。本件は「`+0x5c`=`+0x5c`」の同定までで、ノード座標の xyz の意味は未裁定。
- `0x57E7C0` の最上位フレームループ（v748/v749 の未確認を継続）。
- offset の適用範囲（x: −2.0、z: +1.0）の由来（境界 1 タイル分の余白か、クリップ余裕か）。値は実読確定、意味は未確定。

---

## 来歴

- v747: `+0x5c` は入力駆動の累積（クランプ付き・非単調）、クランプは `0x57E8F5..0x57E93D`。
- v748: クランプ上下限を `[esp+0x8]`=`+0x1b20` / `[esp+0x18]`=`0x57E330()−0xA3D0C0` / `[esp+0x20]`=`z_old` と記載（→ 本便で訂正）。
- v749: `+0x1b20`=マウス X / `+0x1b24`=マウス Y（DIMOUSESTATE2）。
- 本便（v762）: `0x57E330`=`virtW/2`（×0.5 実値）／`0xA3D0C0`=2.0(double)／`0x57E7C0` が x と z の 2 クランプを持ち、`[esp+0x8]/[esp+0x18]/[esp+0x20]` はブロック間で再利用されると断定。z クランプ（`+0x5c`）の割当は **上限=`[esp+0x8]`(virtH/2+1.0) / 自己値=`[esp+0x20]`(z_new) / 中間値=`[esp+0x18]` / 下限=inline(−virtH/2+1.0)**。
- 検証: PE パースの file_offset が zword `resolve_data` と一致（`0xA3D0C0`=`0x63C2C0` ほか）、`0xA68D70`=960.0d 等が v596 と一致。zword `decompile 0x57E7C0` は call 順（`0x57E330`→`0x57E2D0`→`0x57E3F0`→`0x57D7F0`→`0x57E390`）と 2 つの分岐ブロック構造を再現（関数境界は objdump 正）。
