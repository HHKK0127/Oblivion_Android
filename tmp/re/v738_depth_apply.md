id: v738
title: v738 — depth 適用点（`+0x84` の実体・`+0x58` の式・描画順への寄与）
claim: 判定語: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0xb06c50, 0xFD4, 0x403190, 0x70AF00, 0x57E7C0, 0xFAB, 0xFD7, 0xb06c4c, 0x576670, 0x57E8C3, 0x718a50, 0x588BD0
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x84, status: hypothesis, text: "# v738 — depth 適用点（`+0x84` の実体・`+0x58` の式・描画順への寄与）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0x1000, status: hypothesis, text: "- 手法: `/mnt/d/re/objdump_text.txt` を `grep -n` → `read`、`addr_index.tsv` で VA→行。生バイトは `Oblivion.exe` の PE セクション（`.text` rva `0x1000`/raw `0x400`、`.rdata` rva `0x628000`/raw `0x627200`、`.data` rva `0x702000`/raw `0x700c00`）から直接読んだ。"}
  - {target: 0x592390, status: hypothesis, text: "- 専有: 本ファイルのみ。`0x592390..0x592A60`（レーン D）・`0x575B40..0x576402`・`0x576670` は再解析していない。`0xFD4`/`0xFD5`/`0xFD6` は再読していない（v736/v737 の確定を引用）。"}
  - {target: 0x24, status: hypothesis, text: "### 1. `[esi+0x24]` のクラスと `vtable+0x84` の実体 `[確定(命令)]`"}
  - {target: 0x5926BC, status: hypothesis, text: "`0x5926BC` の確保と初期化:"}
  - {target: 0xdc, status: hypothesis, text: "5926bc: 68 dc 00 00 00        push   0xdc"}
  - {target: 0x401f00, status: hypothesis, text: "5926c1: e8 3a f8 e6 ff        call   0x401f00          ; malloc(0xDC)"}
  - {target: 0x30, status: hypothesis, text: "5926c9: 89 44 24 30           mov    [esp+0x30],eax"}
  - {target: 0x70b780, status: hypothesis, text: "5926dc: e8 9f 90 17 00        call   0x70b780          ; ctor"}
  - {target: 0x34, status: hypothesis, text: "5926e5: 8b 54 24 34           mov    edx,[esp+0x34]"}
  - {target: 0x24, status: hypothesis, text: "5926f3: 89 46 24              mov    [esi+0x24],eax    ; ← NiNode"}
  - {target: 0x70b780, status: hypothesis, text: "ctor `0x70b780` は `[esi]=0xa7e38c` を書く:"}
  - {target: 0x708450, status: hypothesis, text: "70b7a9: e8 a2 cc ff ff        call   0x708450          ; NiAVObject base ctor"}
  - {target: 0xa7e38c, status: hypothesis, text: "70b7c1: c7 06 8c e3 a7 00     mov    DWORD PTR [esi],0xa7e38c"}
  - {target: 0xbc, status: hypothesis, text: "70b7de: c7 86 bc 00 00 00 78 e3 a7 00  mov [esi+0xbc],0xa7e378"}
  - {target: 0xA7E388, status: hypothesis, text: "| `0xA7E388` | `0x67D588` | `84 8b ac 00` | vtable[-1] = COL `0xAC8B84` |"}
  - {target: 0xAC8B84, status: hypothesis, text: "| `0xAC8B84` | — | `00 00 00 00`×3, `e8 30 b0 00`, `20 39 ab 00` | COL: sig=0 / off=0 / cdOff=0 / pTypeDescriptor=`0xB030E8` / pClass=`0xAB3920` |"}
  - {target: 0xB030E8, status: hypothesis, text: "| `0xB030E8` | — | `80 3e aa 00 00 00 00 00 2e 3f 41 56 4e 69 4e 6f 64 65 40 40` | TypeDescriptor 名 = `.?AVNiNode@@` |"}
  - {target: 0x84, status: hypothesis, text: "`vtable+0x84` のスロット（`0xA7E38C + 0x84 = 0xA7E410`、file offset `0x67D610`）= **`0x70AF00`**:"}
  - {target: 0xA7E408, status: hypothesis, text: "| `0xA7E408` | `0x70AB40` | — |"}
  - {target: 0xA7E40C, status: hypothesis, text: "| `0xA7E40C` | `0x70AB90` | — |"}
  - {target: 0xA7E410, status: hypothesis, text: "| `0xA7E410` | **`0x70AF00`** | `00 af 70 00` |"}
  - {target: 0xA7E414, status: hypothesis, text: "| `0xA7E414` | `0x70B120` | `20 b1 70 00` |"}
  - {target: 0x84, status: hypothesis, text: "（隣接スロットが別関数なので、`+0x84` の index 計算（0x84/4=33）はずれていない。）"}
  - {target: 0x70AF00, status: hypothesis, text: "`0x70AF00` の本体 = **`NiNode::AttachChild(NiAVObject*, bool)`**（子配列へ append、`+0x54/+0x58/+0x5c` は一切読まない）:"}
  - {target: 0x24, status: hypothesis, text: "70af26: 8b 74 24 24           mov    esi,[esp+0x24]     ; esi = child"}
  - {target: 0x7074b0, status: hypothesis, text: "70af41: e8 6a c5 ff ff        call   0x7074b0          ; child->SetParent(this)（[child+0x1c]=this）"}
  - {target: 0xb6, status: hypothesis, text: "70af70: 0f b7 ab b6 00 00 00  movzx  ebp,WORD PTR [ebx+0xb6]  ; count"}
  - {target: 0xb4, status: hypothesis, text: "70af77: 0f b7 8b b4 00 00 00  movzx  ecx,WORD PTR [ebx+0xb4]  ; capacity"}
  - {target: 0x70af9e, status: hypothesis, text: "70af8e: 72 0e                 jb     0x70af9e"}
  - {target: 0xe, status: hypothesis, text: "70af90: 0f b7 53 0e           movzx  edx,WORD PTR [ebx+0xe]"}
  - {target: 0x523b10, status: hypothesis, text: "70af99: e8 72 8b e1 ff        call   0x523b10          ; 容量拡張"}
  - {target: 0x28, status: hypothesis, text: "70af9e: 8d 44 24 28           lea    eax,[esp+0x28]"}
  - {target: 0x70af7e, status: hypothesis, text: "70afa4: 8b cb                 mov    ecx,ebx           ; ebx は 0x70af7e で +0xac 済み"}
  - {target: 0x4b34e0, status: hypothesis, text: "70afa6: e8 35 85 da ff        call   0x4b34e0          ; 配列 append"}
  - {target: 0x8, status: hypothesis, text: "70afee: c2 08 00              ret    0x8"}
  - {target: 0x592772, status: hypothesis, text: "呼び出し側 `0x592772..0x59277D` は `[esi+0x24]->vtable+0x84(edi, 0)`:"}
  - {target: 0x24, status: hypothesis, text: "592772: 8b 4e 24              mov    ecx,[esi+0x24]"}
  - {target: 0x84, status: hypothesis, text: "592777: 8b 82 84 00 00 00     mov    eax,[edx+0x84]"}
  - {target: 0x84, status: hypothesis, text: "→ **`+0x84` は「depth を適用する関数」ではなく「layout node を NiNode の子に繋ぐ AttachChild」。** depth は子ノードの local transform に載る（`0x54/58/5c` は変換の一部）。"}
  - {target: 0x54, status: hypothesis, text: "#### `+0x54/+0x58/+0x5c` の軸割当 `[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "`+0x54/+0x58/+0x5c` は頂点属性ではなく **`NiAVObject::m_kLocal`（NiTransform）の translate**。レイアウトを ctor の閉合で確認:"}
  - {target: 0x30, status: hypothesis, text: "7084ad: 8d 4e 30              lea    ecx,[esi+0x30]"}
  - {target: 0x718a50, status: hypothesis, text: "7084bc: e8 8f 05 01 00        call   0x718a50          ; m_kLocal 初期化"}
  - {target: 0x64, status: hypothesis, text: "7084c1: 8d 4e 64              lea    ecx,[esi+0x64]"}
  - {target: 0x718a50, status: hypothesis, text: "7084c4: e8 87 05 01 00        call   0x718a50          ; m_kWorld 初期化"}
  - {target: 0x718A50, status: hypothesis, text: "`0x718A50`（= NiTransform の identity 化）:"}
  - {target: 0x70fd10, status: hypothesis, text: "718a53: e8 b8 72 ff ff        call   0x70fd10          ; 9 float を +0x00..+0x20 へ（3x3 行列）"}
  - {target: 0xb3f9a8, status: hypothesis, text: "718a5a: a1 a8 f9 b3 00        mov    eax,ds:0xb3f9a8"}
  - {target: 0x24, status: hypothesis, text: "718a5f: 89 46 24              mov    [esi+0x24],eax    ; ← abs +0x54 = translate.x"}
  - {target: 0xb3f9ac, status: hypothesis, text: "718a65: 8b 0d ac f9 b3 00     mov    ecx,ds:0xb3f9ac"}
  - {target: 0x28, status: hypothesis, text: "718a68: 89 4e 28              mov    [esi+0x28],ecx    ; ← abs +0x58 = translate.y"}
  - {target: 0xb3f9b0, status: hypothesis, text: "718a6b: 8b 15 b0 f9 b3 00     mov    edx,ds:0xb3f9b0"}
  - {target: 0x2c, status: hypothesis, text: "718a74: 89 56 2c              mov    [esi+0x2c],edx    ; ← abs +0x5c = translate.z"}
  - {target: 0x30, status: hypothesis, text: "718a71: d9 5e 30              fstp   [esi+0x30]        ; ← abs +0x60 = scale 1.0"}
  - {target: 0x70FD10, status: hypothesis, text: "- `0x70FD10` は `[ecx]=1, +0x10=1, +0x20=1, 他=0` を書く（9 float の identity matrix）。"}
  - {target: 0xb3f9a8, status: hypothesis, text: "- `0xb3f9a8/b3f9ac/b3f9b0` は `.data` の raw 範囲外（rva `0x73f9a8` > raw 終端 `0x732c00`）＝ロード時に 0 埋め。よって translate=(0,0,0)、scale=1.0。"}
  - {target: 0x30, status: hypothesis, text: "- 閉合: `+0x30 + 0x34 = +0x64`（m_kWorld）、`+0x64 + 0x34 = +0x98`（`0x708450` が `[esi+0x98]=0xa7df14` を書く `NiTPointerList<NiPointer<NiProperty>>`）。"}
  - {target: 0x54, status: hypothesis, text: "→ **`+0x54 = translate.x / +0x58 = translate.y / +0x5c = translate.z`**。"}
  - {target: 0x54, status: hypothesis, text: "| `+0x54` | `0x592755` | `GetFloat(0xFAD)`（x） | translate.x |"}
  - {target: 0x58, status: hypothesis, text: "| `+0x58` | `0x592764` | `GetFloat(0xFAB)` × `-0.008`（depth） | translate.y |"}
  - {target: 0x5c, status: hypothesis, text: "| `+0x5c` | `0x59276F` | `fchs(GetFloat(0xFAC))`（−y） | translate.z |"}
  - {target: 0x58, status: hypothesis, text: "→ **depth の軸は Y（`+0x58`）。x が X、画面上下（−y）が Z。** 画面平面が XZ になり、残る Y が視線軸（depth）になる。"}
  - {target: 0x57E7C0, status: hypothesis, text: "### 2. `0x57E7C0` の `+0x58` 上書きと `fidiv [0xb06c50]` の式 `[確定(命令)]`"}
  - {target: 0x588BD0, status: hypothesis, text: "**esp 追跡の罠**: `0x588BD0` は `c2 04 00`（`ret 4`）で引数を自分で捨てる。`push 0xfab` を D に残したまま次を読むと slot が 4 ずれる。0x57E7C0 の callee cleanup（`0x58CEB0`=ret 8 / `0x403190`=ret 4 / `0x588BD0`=ret 4 / `0x57E3xx`/`0x57D7xx`=ret 0）を反映した D と絶対 slot（E = `0x57E7D0` の esp）:"}
  - {target: 0x57E7D0, status: hypothesis, text: "| `0x57E7D0` | `8b 78 20` | 0 | — | edi = `[[0xb33398]+0x20]` |"}
  - {target: 0x57E80E, status: hypothesis, text: "| `0x57E80E` | `e8 7d 49 e8 ff` call `0x403190` | 0 | — | Mh = 0x403190(1) → `[+0x1b20]` |"}
  - {target: 0x57E817, status: hypothesis, text: "| `0x57E817` | `89 44 24 0c` | −4 | E+0x08 | Mh を保存 |"}
  - {target: 0x57E81B, status: hypothesis, text: "| `0x57E81B` | `e8 70 49 e8 ff` call `0x403190` | 0 | — | Mv = 0x403190(2) → `[+0x1b24]` |"}
  - {target: 0x57E823, status: hypothesis, text: "| `0x57E823` | `89 44 24 14` | 0 | E+0x14 | Mv を保存 |"}
  - {target: 0x57E830, status: hypothesis, text: "| `0x57E830` | `89 54 24 2c` | 0 | E+0x2c | ← `+0x54`（x） |"}
  - {target: 0x57E837, status: hypothesis, text: "| `0x57E837` | `89 4c 24 30` | 0 | E+0x30 | ← `+0x58`（depth） |"}
  - {target: 0x57E83B, status: hypothesis, text: "| `0x57E83B` | `89 54 24 34` | 0 | E+0x34 | ← `+0x5c`（−y） |"}
  - {target: 0x57E859, status: hypothesis, text: "| `0x57E859` | `da 4c 24 08` fimul | 0 | E+0x08 | x 項 = (Sx / W) × Mh |"}
  - {target: 0x57E85D, status: hypothesis, text: "| `0x57E85D` | `d8 44 24 2c` fadd | 0 | E+0x2c | x += x 項 |"}
  - {target: 0x57E8AD, status: hypothesis, text: "| `0x57E8AD` | `68 ab 0f 00 00` push 0xfab | −4 | — | depth trait |"}
  - {target: 0x57E8B2, status: hypothesis, text: "| `0x57E8B2` | `d9 5c 24 30` fstp | −4 | **E+0x2c** | x を確定（+0x54 slot） |"}
  - {target: 0x57E8B8, status: hypothesis, text: "| `0x57E8B8` | `e8 13 a3 00 00` call `0x588BD0` | 0 | — | GetFloat(0xFAB)（ret 4 で D 復帰） |"}
  - {target: 0x57E8BD, status: hypothesis, text: "| `0x57E8BD` | `dc 0d d0 8f a6 00` fmul | 0 | — | × `[0xA68FD0]` = −0.008 |"}
  - {target: 0x57E8C3, status: hypothesis, text: "| `0x57E8C3` | **`d9 5c 24 30`** fstp | 0 | **E+0x30** | **depth' を `+0x58` slot へ** |"}
  - {target: 0x57E8CC, status: hypothesis, text: "| `0x57E8CC` | `dc 05 28 f9 a2 00` fadd | 0 | — | + `[0xA2F928]` = **+1.0（上限側）** |"}
  - {target: 0x57E8D6, status: hypothesis, text: "| `0x57E8D6` | `d9 44 24 34` fld | 0 | E+0x34 | **`+0x5c`（−y）を読む（depth ではない）** |"}
  - {target: 0x57E8E3, status: hypothesis, text: "| `0x57E8E3` | **`da 35 50 6c b0 00`** fidiv | 0 | — | **/ `[0xB06C50]` = H（viewport 高）** |"}
  - {target: 0x57E8E9, status: hypothesis, text: "| `0x57E8E9` | `da 4c 24 14` fimul | 0 | E+0x14 | × Mv |"}
  - {target: 0x57E8ED, status: hypothesis, text: "| `0x57E8ED` | `dc 6c 24 20` fsubr | 0 | E+0x20 | z = (−y) − その積 |"}
  - {target: 0x57E911, status: hypothesis, text: "| `0x57E911` | `dc 05 28 f9 a2 00` fadd | 0 | — | + **+1.0（下限側）** |"}
  - {target: 0x57E940, status: hypothesis, text: "| `0x57E940` | `d9 5c 24 34` fstp | 0 | E+0x34 | 最終 z を `+0x5c` slot へ |"}
  - {target: 0x57E956, status: hypothesis, text: "| `0x57E956` | `89 08` mov `[eax],ecx` | 0 | — | `+0x54` = x |"}
  - {target: 0x57E958, status: hypothesis, text: "| `0x57E958` | `89 50 04` mov `[eax+4],edx` | 0 | — | `+0x58` = depth' |"}
  - {target: 0x57E95B, status: hypothesis, text: "| `0x57E95B` | `89 78 08` mov `[eax+8],edi` | 0 | — | `+0x5c` = z |"}
  - {target: 0xA68FD0, status: hypothesis, text: "| `0xA68FD0` | `00 00 00 e0 4d 62 80 bf` | double −0.008 |"}
  - {target: 0xA2F928, status: hypothesis, text: "| `0xA2F928` | `00 00 00 00 00 00 f0 3f` | double 1.0 |"}
  - {target: 0xA3D0C0, status: hypothesis, text: "| `0xA3D0C0` | `00 00 00 00 00 00 00 40` | double 2.0 |"}
  - {target: 0xA2FAA0, status: hypothesis, text: "| `0xA2FAA0` | `00 00 00 00 00 00 e0 3f` | double 0.5 |"}
  - {target: 0xA68D70, status: hypothesis, text: "| `0xA68D70` | `00 00 00 00 00 8e 40` | double 960.0 |"}
  - {target: 0xA688A0, status: hypothesis, text: "| `0xA688A0` | `00 00 00 00 00 94 40` | double 1280.0 |"}
  - {target: 0xA688A8, status: hypothesis, text: "| `0xA688A8` | `ab aa aa 3f` | float 0.05208335 |"}
  - {target: 0xA68D78, status: hypothesis, text: "| `0xA68D78` | `00 00 70 44` | float 960.0 |"}
  - {target: 0xb06c4c, status: hypothesis, text: "補助関数（すべて viewport `W=0xb06c4c`, `H=0xb06c50` だけの関数）:"}
  - {target: 0x57D7A0, status: hypothesis, text: "| `0x57D7A0` Sx | `H>=W` → `0.05208335f` / else `(W/H)*960.0` |"}
  - {target: 0x57D7F0, status: hypothesis, text: "| `0x57D7F0` Sy | `W>=H` → `960.0f` / else `(H/W)*1280.0` |"}
  - {target: 0x57E330, status: hypothesis, text: "| `0x57E330` Ux | `0.5 * Sx` |"}
  - {target: 0x57E2D0, status: hypothesis, text: "| `0x57E2D0` Lx | `−0.5 * Sx` |"}
  - {target: 0x57E3F0, status: hypothesis, text: "| `0x57E3F0` Uz | `0.5 * Sy` |"}
  - {target: 0x57E390, status: hypothesis, text: "| `0x57E390` Lz | `−0.5 * Sy` |"}
  - {target: 0x57E7C0, status: hypothesis, text: "`0x57E7C0` の実式（`x0 = +0x54`, `z0 = +0x5c`, `d = GetFloat(0xFAB)`）:"}
  - {target: 0x403190, status: hypothesis, text: "Mh = 0x403190(1) = [[0xB33398]+0x20 + 0x1B20]   ; fimul 0x57E859"}
  - {target: 0x403190, status: hypothesis, text: "Mv = 0x403190(2) = [[0xB33398]+0x20 + 0x1B24]   ; fimul 0x57E8E9"}
  - {target: 0x57E83F, status: hypothesis, text: "x' = clamp( x0 + (Sx / W) * Mh , Lx - 2.0 , Ux - 2.0 )     ; 0x57E83F..0x57E8B2"}
  - {target: 0x57E8BD, status: hypothesis, text: "d' = d * (-0.008)                                         ; 0x57E8BD / 0x57E8C3"}
  - {target: 0x57E8D6, status: hypothesis, text: "z' = clamp( z0 - (Sy / H) * Mv , Lz + 1.0 , Uz + 1.0 )     ; 0x57E8D6..0x57E940"}
  - {target: 0x54, status: hypothesis, text: "store: (+0x54,+0x58,+0x5c) = (x', d', z')                  ; 0x57E956..0x57E95B"}
  - {target: 0x58, status: hypothesis, text: "**depth は `d' = −0.008·d` を `+0x58`（Y）に置くだけ。`fidiv [0xb06c50]`（0x57E8E3）は `+0x5c`（−y）から作る縦座標 z' の除数で、depth には掛からない。** `+1.0` は z' の clamp 上下限（`0x57E8CC` 上限 / `0x57E911` 下限）に足される。`[確定(命令)(negative)]`（「0x57E8E3 が depth を割る」という前提を否定）。"}
  - {target: 0xb06c4c, status: hypothesis, text: "### 3. `0xb06c4c`/`0xb06c50` = viewport 幅/高さ `[部分確定]`"}
  - {target: 0x4983AC, status: hypothesis, text: "- `0x4983AC` `89 0d 4c 6c b0 00` `mov ds:0xb06c4c,ecx`（ecx = `[0xb06c5c]` @ `0x49839F`）。"}
  - {target: 0x4983B2, status: hypothesis, text: "- `0x4983B2` `89 15 50 6c b0 00` `mov ds:0xb06c50,edx`（edx = `[0xb06c64]` @ `0x498389`）。"}
  - {target: 0x4983ED, status: hypothesis, text: "- 直後の `0x4983ED..0x498413` は `push [0xb06c50]` / `push [0xb06c4c]` / `push 0x50000000`（= `D3DFMT_A8R8G8B8`）で `call [0xa28270]`（テクスチャ生成系ラッパ）へ渡す → **引数順 width=`0xb06c4c`, height=`0xb06c50`**。"}
  - {target: 0x497C18, status: hypothesis, text: "- 代入元: `0x497C18` `a3 5c 6c b0 00` `mov ds:0xb06c5c,eax` / `0x497C1D` `89 0d 64 6c b0 00` `mov ds:0xb06c64,ecx`。この setter `0x497C10` の呼び出しは `0x5DDAA0`（`push [esp+8]` / `push [esp+4]`）と `0x5DF1E9`（`push [edi+4]` / `push [edi]`、画面モード構造体の w/h）の 2 箇所。"}
  - {target: 0xB06C50, status: hypothesis, text: "- s102_camera.md も `0xB06C50`=スクリーン高さ / `0xB06C4C`=スクリーン幅と同定済み。"}
  - {target: 0xFD7, status: hypothesis, text: "### 4. `0xFD7`（pagenum）は depth と独立 `[確定(命令)]`"}
  - {target: 0xFD7, status: hypothesis, text: "- `0xFD7` の使用は 3 site のみ: `0x58ABD7`（名前登録）/ `0x58B34B`（`cmp esi,0xfd7` の型判定）/ `0x592482`（render の読取）。"}
  - {target: 0x592482, status: hypothesis, text: "- `0x592482` `68 d7 0f 00 00` push 0xFD7 → GetFloat → f2i（`0x59248E`）→ `0x59249A` `89 44 24 34` `mov [esp+0x34],eax`（D=−188 → **E−0x88**）。`0x592848` `8b 54 24 30` で読み、`0x592851` `89 94 24 94 00 00 00` `mov [esp+0x94],edx`（D=−188 → **E−0x28**）へ退避。"}
  - {target: 0x28, status: hypothesis, text: "- E−0x28 は `0x59285C` `lea eax,[esp+0x70]`（D=−188 → **E−0x4C**）を起点とする作業域の内側で、`0x5928A4` の `call 0x578C10`（layout/measure）の前後で使われる。"}
  - {target: 0x59271B, status: hypothesis, text: "- depth 経路（`0x59271B..0x59277D` と `0x57E7C0`）が読む slot は `+0x54/+0x58/+0x5c` と E−0x84/E−0x5C/E−0x70 のみで、**E−0x28 は読まない**。"}
  - {target: 0x84, status: hypothesis, text: "- **ソートキー: 否定 `[確定(命令)]`**。`+0x84` は `AttachChild`（`0x70AF00`）で、子配列（`+0xac`、count=`+0xb6`、capacity=`+0xb4`）へ **append するだけ**。depth を比較する命令・depth で挿入位置を選ぶ分岐は無い。`0x592390` 側でも `edi` を子に繋ぐだけ（`0x59277D`）。"}
  - {target: 0x58, status: hypothesis, text: "- **z バッファ: 肯定 `[部分確定]`**。depth は `+0x58`（NiTransform translate.y）という**幾何座標**として頂点変換に入る。画面平面は XZ（x=`+0x54`, 画面上下=`+0x5c`）なので、残る Y が視線軸＝view-space depth になる。したがって clip-space z は Y から投影で決まり、depth テストで前後が決まる。"}
  - {target: 0xFD4, status: hypothesis, text: "### 6. `0xFD4`（wrapwidth）は `+0x54`/`+0x5c` と無関係 `[確定(命令)]`"}
  - {target: 0xFD4, status: hypothesis, text: "- `0xFD4` は `0x5923E6` で GetFloat → f2i され E−0x9C へ。`0x592701` `lea edx,[esp+0x38]`（= E−0x9C）で **`0x576670` の引数**として渡る。"}
  - {target: 0x576019, status: hypothesis, text: "- その値は layout 側で行幅と比較されるだけ（v736 § の `0x576019` `cmp ebx,[eax+0x8]`、`0x576022` `jle`）。`+0x54`/`+0x5c` は `0x592755`/`0x59276F` で `0xFAD`/`0xFAC` から書かれ、clamp は `0x57E2D0`/`0x57E330`（viewport 依存）で決まる。**wrap は幅判定のみで、座標成分には入らない。**"}
  - {target: 0xA7E38C, status: hypothesis, text: "- 条件1（クラス名と軸割当）: **PASS** `[確定(命令)]` — `NiNode`（`0xA7E38C` / RTTI `.?AVNiNode@@`）、`+0x84`=`0x70AF00`=`AttachChild`（`+0x54/58/5c` を読まない）。軸は `+0x54=x` / `+0x58=y(depth)` / `+0x5c=z(−y)`（NiTransform 閉合 `+0x30+0x34=+0x64`、`0x70FD10`+`0x718A50`）。"}
  - {target: 0x58, status: hypothesis, text: "- 条件2（式）: **PASS（前提を訂正）** `[確定(命令)]` — depth は `d'=−0.008d` で `+0x58` のみ。`fidiv [0xb06c50]` と `+1.0`（`0x57E8CC`/`0x57E911`）は `+0x5c` 由来の縦座標 z' の式。depth を H で割る式は存在しない `[確定(命令)(negative)]`。"}
  - {target: 0x4983AC, status: hypothesis, text: "- 条件3（viewport 裏付け）: **PASS** `[部分確定]` — `0x4983AC/B2` のコピー元 `0xb06c5c`/`0xb06c64` は `0x497C18/1D` の setter（`0x5DDAA0`・`0x5DF1E9`）由来、`D3DFMT_A8R8G8B8` のテクスチャ生成に width/height で渡る。"}
  - {target: 0xFD7, status: hypothesis, text: "- 条件4（0xFD7 独立）: **PASS** `[確定(命令)]` — render ローカル E−0x28 へ退避、depth slot 非読。"}
  - {target: 0xFD4, status: hypothesis, text: "- 条件6（0xFD4 非干渉）: **PASS** `[確定(命令)]` — `0x576670` 引数 → 幅比較のみ。"}
  - {target: 0x57E8B2, status: hypothesis, text: "- **slot 追跡の罠（陰性対照 1）**: `0x57E8B2` と `0x57E8C3` は同じ `[esp+0x30]` に見えるが、間の `0x588BD0` が `ret 4` なので D が 4 戻る。素朴に D を積むと両方が同じ slot になり、depth を x slot（`+0x54`）に誤割当する。callee cleanup を入れると `0x57E8B2`=E+0x2c（x）、`0x57E8C3`=E+0x30（depth）に分離する。`0x588BD0` の末尾 `c2 04 00` を実読して確定。"}
  - {target: 0x30, status: hypothesis, text: "- **閉合の陰性（陰性対照 2）**: `+0x30` の NiTransform を `+0x64` の m_kWorld と誤らないため、`0x7084AD`/`0x7084C1` の 2 回の `lea ecx,[esi+0x30]/[esi+0x64]`+`call 0x718A50` と、`+0x98` の property list vtable `0xa7df14` の位置で `+0x30+0x34=+0x64`、`+0x64+0x34=+0x98` を閉じた。1 箇所でもずれれば property list と重なる。"}
  - {target: 0xA7E40C, status: hypothesis, text: "- **vtable index の陰性（陰性対照 3）**: `0xA7E40C`=`0x70AB90` / `0xA7E410`=`0x70AF00` / `0xA7E414`=`0x70B120`。`+0x84` を 1 slot ずらすと別関数になる。生バイト `00 af 70 00` で固定。"}
  - {target: 0x57E8D6, status: hypothesis, text: "- **depth 非介在の陰性（陰性対照 4）**: `0x57E8D6` が読むのは E+0x34（`+0x5c` のコピー）で、depth の E+0x30 ではない。順序を入れ替えると「depth が縦座標に入る」誤読になる。"}
  - {target: 0x403190, status: hypothesis, text: "- `0x403190(1)/(2)`（`[[0xB33398]+0x20 + 0x1B20/0x1B24]`）の意味（s50_section.md は `[0xB33398]+0x20`=input mgr と記す）。0x57E7C0 では `fimul` の整数乗数として使われるが、値の名前は未確定。"}
  - {target: 0x58, status: hypothesis, text: "- `+0x58` の depth が親 NiNode と layout 子の両方に書かれる（`0x592764` と `0x57E8C3`）ため、world で depth が二重加算されるかは layout 子の親子関係（`0x576670` 側）依存。本レーンでは未確認。"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670`（layout）の戻りオブジェクトのクラスは未特定（触れない指定）。`+0x84` が AttachChild であることは確定したが、子の vtable は未読。"}
  - {target: 0x58, status: hypothesis, text: "- v735: `+0x58`=`GetFloat(0xFAB)×-0.008`、`0x57E7C0` の同型上書き、`0xFD4/0xFD5` の wrap 側。"}
  - {target: 0xFD4, status: hypothesis, text: "- v736/v737: `0xFD4` の行幅比較（`0x576019`）と wrap 停止。本稿は 0xFD4 を再解析せず引用。"}
  - {target: 00592390, status: hypothesis, text: "- v739: `FUN_00592390` の `[esp+X]` 全 read 表。`0x592755`=`+0x54`←`0xFAD`、`0x59276F`=`+0x5c`←`fchs(0xFAC)`。"}
  - {target: 0x59277D, status: hypothesis, text: "- v738（本稿）: `0x59277D` の `vtable+0x84`=`0x70AF00`=`NiNode::AttachChild`、`+0x54/58/5c`=NiTransform translate x/y/z（閉合で確定）、`0x57E7C0` の式を callee-cleanup 込みで再計算、`0xFD7` 独立、0xFD4 非干渉。depth は `+0x58`（Y）で、`fidiv [0xb06c50]`/`+1.0` は縦座標（`0xFAC`→`+0x5c`）側。"}
  - {target: 0x24, status: hypothesis, text: "台帳追記用: `v738 | depth 適用点 | [esi+0x24]=NiNode(vtable 0xA7E38C, RTTI .?AVNiNode@@), +0x84=0x70AF00=AttachChild(子配列+0xac append, +0x54/58/5c 非読), +0x54/58/5c=NiTransform translate x/y/z (0x708450→0x718A50→0x70FD10 identity; +0x30+0x34=+0x64, +0x64+0x34=+0x98), depth=+0x58=GetFloat(0xFAB)*-0.008 (0x57E8C3), 0x57E8E3 fidiv[0xb06c50] は +0x5c(-y) 由来の縦座標 (depth 非介在, negative), +1.0 は clamp 上下限 0x57E8CC/0x57E911, 0xb06c4c/50=viewport w/h (0x4983AC/B2←0xb06c5c/64←0x497C18/1D; D3DFMT_A8R8G8B8 の texture 生成へ), 0xFD7 pagenum=E-0x28 (0x578C10 argv, depth 非読) 独立, 0xFD4=0x576670 引数→幅比較のみ, 描画順=z バッファ寄与/ソートキー否定 (AttachChild append), ZENABLE・投影 near/far 未読`"}
値表: claims.tsv#40646-40792, targets.tsv

# v738 — depth 適用点（`+0x84` の実体・`+0x58` の式・描画順への寄与）

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 手法: `/mnt/d/re/objdump_text.txt` を `grep -n` → `read`、`addr_index.tsv` で VA→行。生バイトは `Oblivion.exe` の PE セクション（`.text` rva `0x1000`/raw `0x400`、`.rdata` rva `0x628000`/raw `0x627200`、`.data` rva `0x702000`/raw `0x700c00`）から直接読んだ。
- 専有: 本ファイルのみ。`0x592390..0x592A60`（レーン D）・`0x575B40..0x576402`・`0x576670` は再解析していない。`0xFD4`/`0xFD5`/`0xFD6` は再読していない（v736/v737 の確定を引用）。
- 判定語: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 1. `[esi+0x24]` のクラスと `vtable+0x84` の実体 `[確定(命令)]`

`0x5926BC` の確保と初期化:

```
5926bc: 68 dc 00 00 00        push   0xdc
5926c1: e8 3a f8 e6 ff        call   0x401f00          ; malloc(0xDC)
5926c9: 89 44 24 30           mov    [esp+0x30],eax
5926d9: 53                    push   ebx
5926da: 8b c8                 mov    ecx,eax
5926dc: e8 9f 90 17 00        call   0x70b780          ; ctor
5926e5: 8b 54 24 34           mov    edx,[esp+0x34]
...
5926f3: 89 46 24              mov    [esi+0x24],eax    ; ← NiNode
```

ctor `0x70b780` は `[esi]=0xa7e38c` を書く:

```
70b7a9: e8 a2 cc ff ff        call   0x708450          ; NiAVObject base ctor
70b7c1: c7 06 8c e3 a7 00     mov    DWORD PTR [esi],0xa7e38c
70b7de: c7 86 bc 00 00 00 78 e3 a7 00  mov [esi+0xbc],0xa7e378
```

**クラス名 = `NiNode`（MSVC RTTI `.?AVNiNode@@`）**。RTTI 連鎖を生バイトで確認:

| 位置 | file offset | 生バイト | 意味 |
|---|---|---|---|
| `0xA7E388` | `0x67D588` | `84 8b ac 00` | vtable[-1] = COL `0xAC8B84` |
| `0xAC8B84` | — | `00 00 00 00`×3, `e8 30 b0 00`, `20 39 ab 00` | COL: sig=0 / off=0 / cdOff=0 / pTypeDescriptor=`0xB030E8` / pClass=`0xAB3920` |
| `0xB030E8` | — | `80 3e aa 00 00 00 00 00 2e 3f 41 56 4e 69 4e 6f 64 65 40 40` | TypeDescriptor 名 = `.?AVNiNode@@` |

`vtable+0x84` のスロット（`0xA7E38C + 0x84 = 0xA7E410`、file offset `0x67D610`）= **`0x70AF00`**:

| vtable slot | 値 | 生バイト @file |
|---|---|---|
| `0xA7E408` | `0x70AB40` | — |
| `0xA7E40C` | `0x70AB90` | — |
| `0xA7E410` | **`0x70AF00`** | `00 af 70 00` |
| `0xA7E414` | `0x70B120` | `20 b1 70 00` |

（隣接スロットが別関数なので、`+0x84` の index 計算（0x84/4=33）はずれていない。）

`0x70AF00` の本体 = **`NiNode::AttachChild(NiAVObject*, bool)`**（子配列へ append、`+0x54/+0x58/+0x5c` は一切読まない）:

```
70af24: 8b d9                 mov    ebx,ecx            ; ebx = this (NiNode)
70af26: 8b 74 24 24           mov    esi,[esp+0x24]     ; esi = child
70af2a: 85 f6                 test   esi,esi
70af3e: 53                   push   ebx
70af3f: 8b ce                 mov    ecx,esi
70af41: e8 6a c5 ff ff        call   0x7074b0          ; child->SetParent(this)（[child+0x1c]=this）
70af70: 0f b7 ab b6 00 00 00  movzx  ebp,WORD PTR [ebx+0xb6]  ; count
70af77: 0f b7 8b b4 00 00 00  movzx  ecx,WORD PTR [ebx+0xb4]  ; capacity
70af8e: 72 0e                 jb     0x70af9e
70af90: 0f b7 53 0e           movzx  edx,WORD PTR [ebx+0xe]
70af96: 52                   push   edx
70af97: 8b cb                 mov    ecx,ebx
70af99: e8 72 8b e1 ff        call   0x523b10          ; 容量拡張
70af9e: 8d 44 24 28           lea    eax,[esp+0x28]
70afa2: 50                   push   eax
70afa3: 55                   push   ebp               ; index = count
70afa4: 8b cb                 mov    ecx,ebx           ; ebx は 0x70af7e で +0xac 済み
70afa6: e8 35 85 da ff        call   0x4b34e0          ; 配列 append
70afee: c2 08 00              ret    0x8
```

呼び出し側 `0x592772..0x59277D` は `[esi+0x24]->vtable+0x84(edi, 0)`:

```
592772: 8b 4e 24              mov    ecx,[esi+0x24]
592775: 8b 11                 mov    edx,[ecx]
592777: 8b 82 84 00 00 00     mov    eax,[edx+0x84]
59273f: 53                   push   ebx               ; arg2 = 0
592740: 57                   push   edi               ; arg1 = layout node
59277d: ff d0                 call   eax
```

→ **`+0x84` は「depth を適用する関数」ではなく「layout node を NiNode の子に繋ぐ AttachChild」。** depth は子ノードの local transform に載る（`0x54/58/5c` は変換の一部）。

#### `+0x54/+0x58/+0x5c` の軸割当 `[確定(命令)]`

`+0x54/+0x58/+0x5c` は頂点属性ではなく **`NiAVObject::m_kLocal`（NiTransform）の translate**。レイアウトを ctor の閉合で確認:

```
7084ad: 8d 4e 30              lea    ecx,[esi+0x30]
7084bc: e8 8f 05 01 00        call   0x718a50          ; m_kLocal 初期化
7084c1: 8d 4e 64              lea    ecx,[esi+0x64]
7084c4: e8 87 05 01 00        call   0x718a50          ; m_kWorld 初期化
```

`0x718A50`（= NiTransform の identity 化）:

```
718a53: e8 b8 72 ff ff        call   0x70fd10          ; 9 float を +0x00..+0x20 へ（3x3 行列）
718a5a: a1 a8 f9 b3 00        mov    eax,ds:0xb3f9a8
718a5f: 89 46 24              mov    [esi+0x24],eax    ; ← abs +0x54 = translate.x
718a65: 8b 0d ac f9 b3 00     mov    ecx,ds:0xb3f9ac
718a68: 89 4e 28              mov    [esi+0x28],ecx    ; ← abs +0x58 = translate.y
718a6b: 8b 15 b0 f9 b3 00     mov    edx,ds:0xb3f9b0
718a74: 89 56 2c              mov    [esi+0x2c],edx    ; ← abs +0x5c = translate.z
718a58: d9 e8                 fld1
718a71: d9 5e 30              fstp   [esi+0x30]        ; ← abs +0x60 = scale 1.0
```

- `0x70FD10` は `[ecx]=1, +0x10=1, +0x20=1, 他=0` を書く（9 float の identity matrix）。
- `0xb3f9a8/b3f9ac/b3f9b0` は `.data` の raw 範囲外（rva `0x73f9a8` > raw 終端 `0x732c00`）＝ロード時に 0 埋め。よって translate=(0,0,0)、scale=1.0。
- 閉合: `+0x30 + 0x34 = +0x64`（m_kWorld）、`+0x64 + 0x34 = +0x98`（`0x708450` が `[esi+0x98]=0xa7df14` を書く `NiTPointerList<NiPointer<NiProperty>>`）。

→ **`+0x54 = translate.x / +0x58 = translate.y / +0x5c = translate.z`**。

データの割当（v735/v739 の store）:

| フィールド | store | 値 | 軸 |
|---|---|---|---|
| `+0x54` | `0x592755` | `GetFloat(0xFAD)`（x） | translate.x |
| `+0x58` | `0x592764` | `GetFloat(0xFAB)` × `-0.008`（depth） | translate.y |
| `+0x5c` | `0x59276F` | `fchs(GetFloat(0xFAC))`（−y） | translate.z |

→ **depth の軸は Y（`+0x58`）。x が X、画面上下（−y）が Z。** 画面平面が XZ になり、残る Y が視線軸（depth）になる。

### 2. `0x57E7C0` の `+0x58` 上書きと `fidiv [0xb06c50]` の式 `[確定(命令)]`

**esp 追跡の罠**: `0x588BD0` は `c2 04 00`（`ret 4`）で引数を自分で捨てる。`push 0xfab` を D に残したまま次を読むと slot が 4 ずれる。0x57E7C0 の callee cleanup（`0x58CEB0`=ret 8 / `0x403190`=ret 4 / `0x588BD0`=ret 4 / `0x57E3xx`/`0x57D7xx`=ret 0）を反映した D と絶対 slot（E = `0x57E7D0` の esp）:

| addr | raw | D | slot | 意味 |
|---|---|---|---|---|
| `0x57E7D0` | `8b 78 20` | 0 | — | edi = `[[0xb33398]+0x20]` |
| `0x57E80E` | `e8 7d 49 e8 ff` call `0x403190` | 0 | — | Mh = 0x403190(1) → `[+0x1b20]` |
| `0x57E817` | `89 44 24 0c` | −4 | E+0x08 | Mh を保存 |
| `0x57E81B` | `e8 70 49 e8 ff` call `0x403190` | 0 | — | Mv = 0x403190(2) → `[+0x1b24]` |
| `0x57E823` | `89 44 24 14` | 0 | E+0x14 | Mv を保存 |
| `0x57E830` | `89 54 24 2c` | 0 | E+0x2c | ← `+0x54`（x） |
| `0x57E837` | `89 4c 24 30` | 0 | E+0x30 | ← `+0x58`（depth） |
| `0x57E83B` | `89 54 24 34` | 0 | E+0x34 | ← `+0x5c`（−y） |
| `0x57E859` | `da 4c 24 08` fimul | 0 | E+0x08 | x 項 = (Sx / W) × Mh |
| `0x57E85D` | `d8 44 24 2c` fadd | 0 | E+0x2c | x += x 項 |
| `0x57E8AD` | `68 ab 0f 00 00` push 0xfab | −4 | — | depth trait |
| `0x57E8B2` | `d9 5c 24 30` fstp | −4 | **E+0x2c** | x を確定（+0x54 slot） |
| `0x57E8B8` | `e8 13 a3 00 00` call `0x588BD0` | 0 | — | GetFloat(0xFAB)（ret 4 で D 復帰） |
| `0x57E8BD` | `dc 0d d0 8f a6 00` fmul | 0 | — | × `[0xA68FD0]` = −0.008 |
| `0x57E8C3` | **`d9 5c 24 30`** fstp | 0 | **E+0x30** | **depth' を `+0x58` slot へ** |
| `0x57E8CC` | `dc 05 28 f9 a2 00` fadd | 0 | — | + `[0xA2F928]` = **+1.0（上限側）** |
| `0x57E8D6` | `d9 44 24 34` fld | 0 | E+0x34 | **`+0x5c`（−y）を読む（depth ではない）** |
| `0x57E8E3` | **`da 35 50 6c b0 00`** fidiv | 0 | — | **/ `[0xB06C50]` = H（viewport 高）** |
| `0x57E8E9` | `da 4c 24 14` fimul | 0 | E+0x14 | × Mv |
| `0x57E8ED` | `dc 6c 24 20` fsubr | 0 | E+0x20 | z = (−y) − その積 |
| `0x57E911` | `dc 05 28 f9 a2 00` fadd | 0 | — | + **+1.0（下限側）** |
| `0x57E940` | `d9 5c 24 34` fstp | 0 | E+0x34 | 最終 z を `+0x5c` slot へ |
| `0x57E956` | `89 08` mov `[eax],ecx` | 0 | — | `+0x54` = x |
| `0x57E958` | `89 50 04` mov `[eax+4],edx` | 0 | — | `+0x58` = depth' |
| `0x57E95B` | `89 78 08` mov `[eax+8],edi` | 0 | — | `+0x5c` = z |

定数（生バイト実読）:

| VA | 生バイト | 値 |
|---|---|---|
| `0xA68FD0` | `00 00 00 e0 4d 62 80 bf` | double −0.008 |
| `0xA2F928` | `00 00 00 00 00 00 f0 3f` | double 1.0 |
| `0xA3D0C0` | `00 00 00 00 00 00 00 40` | double 2.0 |
| `0xA2FAA0` | `00 00 00 00 00 00 e0 3f` | double 0.5 |
| `0xA68D70` | `00 00 00 00 00 8e 40` | double 960.0 |
| `0xA688A0` | `00 00 00 00 00 94 40` | double 1280.0 |
| `0xA688A8` | `ab aa aa 3f` | float 0.05208335 |
| `0xA68D78` | `00 00 70 44` | float 960.0 |

補助関数（すべて viewport `W=0xb06c4c`, `H=0xb06c50` だけの関数）:

| 関数 | 戻り値 |
|---|---|
| `0x57D7A0` Sx | `H>=W` → `0.05208335f` / else `(W/H)*960.0` |
| `0x57D7F0` Sy | `W>=H` → `960.0f` / else `(H/W)*1280.0` |
| `0x57E330` Ux | `0.5 * Sx` |
| `0x57E2D0` Lx | `−0.5 * Sx` |
| `0x57E3F0` Uz | `0.5 * Sy` |
| `0x57E390` Lz | `−0.5 * Sy` |

`0x57E7C0` の実式（`x0 = +0x54`, `z0 = +0x5c`, `d = GetFloat(0xFAB)`）:

```
Mh = 0x403190(1) = [[0xB33398]+0x20 + 0x1B20]   ; fimul 0x57E859
Mv = 0x403190(2) = [[0xB33398]+0x20 + 0x1B24]   ; fimul 0x57E8E9

x' = clamp( x0 + (Sx / W) * Mh , Lx - 2.0 , Ux - 2.0 )     ; 0x57E83F..0x57E8B2
d' = d * (-0.008)                                         ; 0x57E8BD / 0x57E8C3
z' = clamp( z0 - (Sy / H) * Mv , Lz + 1.0 , Uz + 1.0 )     ; 0x57E8D6..0x57E940

store: (+0x54,+0x58,+0x5c) = (x', d', z')                  ; 0x57E956..0x57E95B
```

**depth は `d' = −0.008·d` を `+0x58`（Y）に置くだけ。`fidiv [0xb06c50]`（0x57E8E3）は `+0x5c`（−y）から作る縦座標 z' の除数で、depth には掛からない。** `+1.0` は z' の clamp 上下限（`0x57E8CC` 上限 / `0x57E911` 下限）に足される。`[確定(命令)(negative)]`（「0x57E8E3 が depth を割る」という前提を否定）。

### 3. `0xb06c4c`/`0xb06c50` = viewport 幅/高さ `[部分確定]`

- `0x4983AC` `89 0d 4c 6c b0 00` `mov ds:0xb06c4c,ecx`（ecx = `[0xb06c5c]` @ `0x49839F`）。
- `0x4983B2` `89 15 50 6c b0 00` `mov ds:0xb06c50,edx`（edx = `[0xb06c64]` @ `0x498389`）。
- 直後の `0x4983ED..0x498413` は `push [0xb06c50]` / `push [0xb06c4c]` / `push 0x50000000`（= `D3DFMT_A8R8G8B8`）で `call [0xa28270]`（テクスチャ生成系ラッパ）へ渡す → **引数順 width=`0xb06c4c`, height=`0xb06c50`**。
- 代入元: `0x497C18` `a3 5c 6c b0 00` `mov ds:0xb06c5c,eax` / `0x497C1D` `89 0d 64 6c b0 00` `mov ds:0xb06c64,ecx`。この setter `0x497C10` の呼び出しは `0x5DDAA0`（`push [esp+8]` / `push [esp+4]`）と `0x5DF1E9`（`push [edi+4]` / `push [edi]`、画面モード構造体の w/h）の 2 箇所。
- s102_camera.md も `0xB06C50`=スクリーン高さ / `0xB06C4C`=スクリーン幅と同定済み。

### 4. `0xFD7`（pagenum）は depth と独立 `[確定(命令)]`

- `0xFD7` の使用は 3 site のみ: `0x58ABD7`（名前登録）/ `0x58B34B`（`cmp esi,0xfd7` の型判定）/ `0x592482`（render の読取）。
- `0x592482` `68 d7 0f 00 00` push 0xFD7 → GetFloat → f2i（`0x59248E`）→ `0x59249A` `89 44 24 34` `mov [esp+0x34],eax`（D=−188 → **E−0x88**）。`0x592848` `8b 54 24 30` で読み、`0x592851` `89 94 24 94 00 00 00` `mov [esp+0x94],edx`（D=−188 → **E−0x28**）へ退避。
- E−0x28 は `0x59285C` `lea eax,[esp+0x70]`（D=−188 → **E−0x4C**）を起点とする作業域の内側で、`0x5928A4` の `call 0x578C10`（layout/measure）の前後で使われる。
- depth 経路（`0x59271B..0x59277D` と `0x57E7C0`）が読む slot は `+0x54/+0x58/+0x5c` と E−0x84/E−0x5C/E−0x70 のみで、**E−0x28 は読まない**。
→ pagenum は depth と独立。t#227 持ち越しへ。

### 5. 深度の描画順への寄与 `[部分確定]`（1・2 の結果から）

- **ソートキー: 否定 `[確定(命令)]`**。`+0x84` は `AttachChild`（`0x70AF00`）で、子配列（`+0xac`、count=`+0xb6`、capacity=`+0xb4`）へ **append するだけ**。depth を比較する命令・depth で挿入位置を選ぶ分岐は無い。`0x592390` 側でも `edi` を子に繋ぐだけ（`0x59277D`）。
- **z バッファ: 肯定 `[部分確定]`**。depth は `+0x58`（NiTransform translate.y）という**幾何座標**として頂点変換に入る。画面平面は XZ（x=`+0x54`, 画面上下=`+0x5c`）なので、残る Y が視線軸＝view-space depth になる。したがって clip-space z は Y から投影で決まり、depth テストで前後が決まる。
- 併用の根拠（明示ソート）は見つからない。**断定 = z バッファ寄与**（ソートキーではない）。D3D の `ZENABLE` 状態と UI カメラの投影行列は未読（下記 未確定）。

### 6. `0xFD4`（wrapwidth）は `+0x54`/`+0x5c` と無関係 `[確定(命令)]`

- `0xFD4` は `0x5923E6` で GetFloat → f2i され E−0x9C へ。`0x592701` `lea edx,[esp+0x38]`（= E−0x9C）で **`0x576670` の引数**として渡る。
- その値は layout 側で行幅と比較されるだけ（v736 § の `0x576019` `cmp ebx,[eax+0x8]`、`0x576022` `jle`）。`+0x54`/`+0x5c` は `0x592755`/`0x59276F` で `0xFAD`/`0xFAC` から書かれ、clamp は `0x57E2D0`/`0x57E330`（viewport 依存）で決まる。**wrap は幅判定のみで、座標成分には入らない。**

---

## 判定

- 条件1（クラス名と軸割当）: **PASS** `[確定(命令)]` — `NiNode`（`0xA7E38C` / RTTI `.?AVNiNode@@`）、`+0x84`=`0x70AF00`=`AttachChild`（`+0x54/58/5c` を読まない）。軸は `+0x54=x` / `+0x58=y(depth)` / `+0x5c=z(−y)`（NiTransform 閉合 `+0x30+0x34=+0x64`、`0x70FD10`+`0x718A50`）。
- 条件2（式）: **PASS（前提を訂正）** `[確定(命令)]` — depth は `d'=−0.008d` で `+0x58` のみ。`fidiv [0xb06c50]` と `+1.0`（`0x57E8CC`/`0x57E911`）は `+0x5c` 由来の縦座標 z' の式。depth を H で割る式は存在しない `[確定(命令)(negative)]`。
- 条件3（viewport 裏付け）: **PASS** `[部分確定]` — `0x4983AC/B2` のコピー元 `0xb06c5c`/`0xb06c64` は `0x497C18/1D` の setter（`0x5DDAA0`・`0x5DF1E9`）由来、`D3DFMT_A8R8G8B8` のテクスチャ生成に width/height で渡る。
- 条件4（0xFD7 独立）: **PASS** `[確定(命令)]` — render ローカル E−0x28 へ退避、depth slot 非読。
- 条件5（描画順）: **PASS（z バッファ、ソートキー否定）** `[部分確定]` — 1・2 の幾何座標化から。ZENABLE/投影は未読。
- 条件6（0xFD4 非干渉）: **PASS** `[確定(命令)]` — `0x576670` 引数 → 幅比較のみ。

---

## 陰性対照

- **slot 追跡の罠（陰性対照 1）**: `0x57E8B2` と `0x57E8C3` は同じ `[esp+0x30]` に見えるが、間の `0x588BD0` が `ret 4` なので D が 4 戻る。素朴に D を積むと両方が同じ slot になり、depth を x slot（`+0x54`）に誤割当する。callee cleanup を入れると `0x57E8B2`=E+0x2c（x）、`0x57E8C3`=E+0x30（depth）に分離する。`0x588BD0` の末尾 `c2 04 00` を実読して確定。
- **閉合の陰性（陰性対照 2）**: `+0x30` の NiTransform を `+0x64` の m_kWorld と誤らないため、`0x7084AD`/`0x7084C1` の 2 回の `lea ecx,[esi+0x30]/[esi+0x64]`+`call 0x718A50` と、`+0x98` の property list vtable `0xa7df14` の位置で `+0x30+0x34=+0x64`、`+0x64+0x34=+0x98` を閉じた。1 箇所でもずれれば property list と重なる。
- **vtable index の陰性（陰性対照 3）**: `0xA7E40C`=`0x70AB90` / `0xA7E410`=`0x70AF00` / `0xA7E414`=`0x70B120`。`+0x84` を 1 slot ずらすと別関数になる。生バイト `00 af 70 00` で固定。
- **depth 非介在の陰性（陰性対照 4）**: `0x57E8D6` が読むのは E+0x34（`+0x5c` のコピー）で、depth の E+0x30 ではない。順序を入れ替えると「depth が縦座標に入る」誤読になる。

---

## 未確定

- UI カメラの投影行列（near/far）と D3D `ZENABLE`/`ZWRITEENABLE` の実 state。したがって「z バッファで前後が決まる」は**機構**の断定で、最終 pass の state は未読。
- テキスト quad はフォントアトラス由来で alpha 前提。エンジンの alpha 距離ソートが同じ Y を二次的に使う可能性は本レーンで読んでいない（明示 sort-key 経路は無い、という主張の範囲は `AttachChild` と tile 更新経路まで）。
- `0x403190(1)/(2)`（`[[0xB33398]+0x20 + 0x1B20/0x1B24]`）の意味（s50_section.md は `[0xB33398]+0x20`=input mgr と記す）。0x57E7C0 では `fimul` の整数乗数として使われるが、値の名前は未確定。
- `+0x58` の depth が親 NiNode と layout 子の両方に書かれる（`0x592764` と `0x57E8C3`）ため、world で depth が二重加算されるかは layout 子の親子関係（`0x576670` 側）依存。本レーンでは未確認。
- `0x576670`（layout）の戻りオブジェクトのクラスは未特定（触れない指定）。`+0x84` が AttachChild であることは確定したが、子の vtable は未読。

---

## 来歴

- v735: `+0x58`=`GetFloat(0xFAB)×-0.008`、`0x57E7C0` の同型上書き、`0xFD4/0xFD5` の wrap 側。
- v736/v737: `0xFD4` の行幅比較（`0x576019`）と wrap 停止。本稿は 0xFD4 を再解析せず引用。
- v739: `FUN_00592390` の `[esp+X]` 全 read 表。`0x592755`=`+0x54`←`0xFAD`、`0x59276F`=`+0x5c`←`fchs(0xFAC)`。
- v738（本稿）: `0x59277D` の `vtable+0x84`=`0x70AF00`=`NiNode::AttachChild`、`+0x54/58/5c`=NiTransform translate x/y/z（閉合で確定）、`0x57E7C0` の式を callee-cleanup 込みで再計算、`0xFD7` 独立、0xFD4 非干渉。depth は `+0x58`（Y）で、`fidiv [0xb06c50]`/`+1.0` は縦座標（`0xFAC`→`+0x5c`）側。

台帳追記用: `v738 | depth 適用点 | [esi+0x24]=NiNode(vtable 0xA7E38C, RTTI .?AVNiNode@@), +0x84=0x70AF00=AttachChild(子配列+0xac append, +0x54/58/5c 非読), +0x54/58/5c=NiTransform translate x/y/z (0x708450→0x718A50→0x70FD10 identity; +0x30+0x34=+0x64, +0x64+0x34=+0x98), depth=+0x58=GetFloat(0xFAB)*-0.008 (0x57E8C3), 0x57E8E3 fidiv[0xb06c50] は +0x5c(-y) 由来の縦座標 (depth 非介在, negative), +1.0 は clamp 上下限 0x57E8CC/0x57E911, 0xb06c4c/50=viewport w/h (0x4983AC/B2←0xb06c5c/64←0x497C18/1D; D3DFMT_A8R8G8B8 の texture 生成へ), 0xFD7 pagenum=E-0x28 (0x578C10 argv, depth 非読) 独立, 0xFD4=0x576670 引数→幅比較のみ, 描画順=z バッファ寄与/ソートキー否定 (AttachChild append), ZENABLE・投影 near/far 未読`
