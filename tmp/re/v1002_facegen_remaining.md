id: v1002
title: v1002 — #295 残: FNAM/SNAM・si.ctl tail 全オフセットと読み手・TRI Md/Ms と重み供給・3頂点未満/縮退
claim: FNAM=NPC+0x1e0、RACE SNAM=RACE+0x2fc の 2 B u16。FNAM は head 構築時に RACE+0x2fc を複製し、既定 0x00ff、NPC 比較とセーブにのみ使う。si.ctl tail 314,160 B は BlockA 4,080 B / BlockB 8,080 B / BlockC 302,000 B に分かれ、T=obj+0xc8 の obj+0x04..0xd9c に展開される。読み手は FanControls の FUN_006edd30 / FUN_006ede10 に限られ、BlockB・BlockC 密度・派生行列 T+0xa54 を読む命令は静的走査で 0。TRI Md=differential (0xa64c48)・Ms=statistical (0xa64c58)、重みは BSFaceGenAnimationData (0xa6424c) の getter 0x54/0x5c/0x68/0x70 から 0<w<=1 で供給。TRI の T/Q は生バイト一括読込のみで 3 頂点未満・縮退の検証/除外は無く、loader は T/Q を消費しない。
status: confirmed
kind: 確定
targets: 0x52829c, 0x52da69, 0x5232c0, 0x525f59, 0x522174, 0x52cbb0, 0x52c849, 0x5531f3, 0x6ed9c2, 0x6ee270, 0x6ee2a8, 0x6ee3a1, 0x6ee4be, 0x6edd30, 0x6ede10, 0x55a3b0, 0x55a800, 0x55d1b0, 0x54caf0, 0x54bec0, 0x54bf10, 0x54bf70, 0x54bfe0, 0x6f4b50, 0x559330
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-18
split: none

# v1002 — #295 残の FaceGen 解析（read-only）

計測日: 2026-12-18。対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、`md5sum` = `cdd2f0c5eff198d4f26b7b5b54ce4930`、PE32 ImageBase `0x400000`）。
記号: `[確定(命令)]` = 実命令/逆コンパイルで確認、`[部分確定]` = 一部未確認、`[推定]` = 根拠弱、`[未確定]` = 未確認。
既存解析（再導出しない）: `docs/evidence/295/facegen_arrays.md`、`tmp/re/v937_si_ctl.md`、`tmp/re/v942_facegen_apply.md`、`tmp/re/v928_facegen_struct.md`、`tmp/re/v925_race_beast.md`、`tmp/re/v941_vertex_format.md`。
probe / 中間物（repo 外）: `/tmp/opencode/v1002_dis.py`（objdump アドレス窓）、`/tmp/opencode/v1002_dec.py`（decompiled.c 関数抽出）、`/tmp/opencode/v1002_refpat.py`（命令パターン走査）、`/tmp/opencode/v1002_pe.py`（PE vtable/VA 読み）。

## 1. FNAM と RACE SNAM

### 1.1 格納先・サイズ・型 [確定(命令)]

```text
項目        フィールド         サイズ/型      ロード命令                        セーブ/コピー
NPC_ FNAM   NPC+0x1e0          2 B / u16 LE    0x52829c..0x5282b2 (FUN_00527e40)  0x525a49..0x525a56 (FUN_00525a70 内)
RACE SNAM   RACE+0x2fc         2 B / u16 LE    0x52da69..0x52da7f (FUN_0052d800)  -
```

- NPC_ ロード（`FUN_00527e40`）[確定(命令)]:
  - `0x52829c 83 bb 54 02 00 00 02` `cmp DWORD PTR [ebx+0x254],0x2`
  - `0x5282a3 0f 82 17 02 00 00` `jb 0x5284c0`（payload 長 < 2 なら読まない）
  - `0x5282a9 8d 8e e0 01 00 00` `lea ecx,[esi+0x1e0]`
  - `0x5282af 51` `push ecx` / `0x5282b0 8b cb` `mov ecx,ebx` / `0x5282b2 e8 39 8e f2 ff` `call 0x4510f0`
  - `0x4510f0 8b 44 24 04 ... 6a 02 ... e8 24 fb ff ff` → `FUN_004510f0` が `FUN_00450c20(dst, 2)` を呼ぶ（2 B 読み）。`0x4510f0: push 2; push eax; call 0x450c20; ret 4`。
- RACE ロード（`FUN_0052d800` の SNAM 分岐）[確定(命令)]:
  - `0x52da69 83 bf 54 02 00 00 02` `cmp DWORD PTR [edi+0x254],0x2`
  - `0x52da70 0f 82 d6 02 00 00` `jb 0x52dd4c`
  - `0x52da76 8d 93 fc 02 00 00` `lea edx,[ebx+0x2fc]` / `0x52da7c 52` `push edx` / `0x52da7d 8b cf` `mov ecx,edi` / `0x52da7f e8 6c 36 f2 ff` `call 0x4510f0`（同じ 2 B 読み）
- NPC セーブ [確定(命令)]: `0x525a49 0f b7 86 e0 01 00 00` `movzx eax,WORD PTR [esi+0x1e0]`、`0x525a51 68 46 4e 41 4d` `push 0x4d414e46`（LE バイト列 = `FNAM`）、`0x525a56 e8 75 60 f4 ff` `call 0x46bad0`（2 B 値の書き出し）。ESM 実測は全 2482 NPC が 2 B（`tmp/re/v928_facegen_struct.md` §1）。

### 1.2 格納・生成・使用箇所の全 xref

- 0x52xxxx 系の TESNPC/TESRace 文脈に限った `+0x1e0]` / `+0x2fc]` 参照は以下で全部 [確定(命令)]:
  - `0x521e24`（`FUN_00521da0` 末尾）`66 c7 83 e0 01 00 00 ff 00` `mov WORD PTR [ebx+0x1e0],0xff` — 初期化 0x00ff。
  - `0x52566e`（`FUN_005255a0` 内）`66 c7 87 e0 01 00 00 ff 00` `mov WORD PTR [edi+0x1e0],0xff` — 初期化 0x00ff（同関数で顔係数ブロック等もリセット）。
  - `0x52829c..0x5282b2` — 上記 FNAM ロード。
  - `0x525a49..0x525a56` — 上記 FNAM セーブ。
  - `0x5232b9..0x5232c0`（`FUN_00523220` 末尾）: `66 8b 91 fc 02 00 00 mov dx,WORD PTR [ecx+0x2fc]`（`ecx = [esi+0xe8]` = RNAM の RACE）/ `66 89 96 e0 01 00 00 mov WORD PTR [esi+0x1e0],dx`。条件: `[esi+0x1d4]==0` (`0x523283`)、`[esi+0x1d8]==0` (`0x52328c`)、RACE!=0 (`0x523295..0x52329d`)。直前に `0x5232ae call 0x52ded0`（BSFaceGenNiNodeBiped/Skinned と FaceGen モデル生成、`FUN_0052ded0` 内で文字列 `BSFaceGenNiNodeBiped` @ `0xa46ec0` / `BSFaceGenNiNodeSkinned` @ `0xa46ed8` を `0x6ff420` に渡す: `0x52df6f` / `0x52dfd8`）。
  - `0x525f45..0x525f59`（`FUN_00525a70` 内）: `[ebx+0xe8]` RACE を `eax` に取り、`0x525f4f 0f b7 80 fc 02 00 00 movzx eax,WORD PTR [eax+0x2fc]`、`0x525f59 66 89 83 e0 01 00 00 mov WORD PTR [ebx+0x1e0],ax`。条件: `[ebx+0x1d4]==0` (`0x525f13`)、`[esi]==0` (`0x525f22`)、RACE!=0 (`0x525f27..0x525f2f`)。直前に `0x525f40 call 0x52ded0`。
  - `0x522174..0x522182`（TESNPC 比較関数 `0x522040`）: `66 8b 83 e0 01 00 00 mov ax,WORD PTR [ebx+0x1e0]` / `66 3b 87 e0 01 00 00 cmp ax,WORD PTR [edi+0x1e0]` / `74 09 je 0x52218d`（不一致→ `0x522187 b0 01 mov al,1` を返す。一致→ `[vtable+0x120]` 比較へ進む）。
  - RACE 側 [確定(命令)]:
    - コンストラクタ `0x52b84a xor ebx,ebx` → `0x52b8d0 66 89 9d fc 02 00 00 mov WORD PTR [ebp+0x2fc],bx`（SNAM=0 初期化）。
    - 複製（`FUN_0052bf20` 末尾）: `0x52c836..0x52c844` で `0x29c` の係数ブロック 4 セルを `FUN_005528f0` で複製した直後、`0x52c849 66 8b 86 fc 02 00 00 mov ax,WORD PTR [esi+0x2fc]` / `0x52c853 66 89 87 fc 02 00 00 mov WORD PTR [edi+0x2fc],ax`。
      - 訂正（v1004）: `0x52c849..0x52c853` は関数 `0x52c460` 内（slot `+0xb4` 複製）。上記の「`FUN_0052bf20` 末尾」は関数境界の誤記であり、`0x52bf20` は `0x52c457` で ret するセーブ関数。[確定(命令)](tmp/re/v1004_facegen_residual_ab.md)
    - 比較・再生成（`FUN_0052c870` 末尾）: `0x52cb98 call 0x551990`（RACE 係数ブロック 2×2 の比較。`FUN_00551990` は全セル一致で 0 を返す）。`0x52cba2 test al,al; 0x52cba4 je 0x52cbc3`。
      - 一致しない（al!=0）経路: `0x52cba6 push 0; 0x52cba8 call 0x47df80` → `0x47df80` は `_rand()`（引数 0 は `0x9859dd` = rand へ jmp; 引数!=0 は seed して rand）、`0x52cbb0 66 89 87 fc 02 00 00 mov WORD PTR [edi+0x2fc],ax` で **乱数下位 16 bit を書き戻す**。
      - 一致（al==0）経路: `0x52cbc3 mov dx,[edi+0x2fc]; 0x52cbca cmp dx,[ebx+0x2fc]; 0x52cbd4 setne al`。

### 1.3 意味（判定）[確定(命令)] / [部分確定]

- FNAM は「NPC ごとの顔生成用 16-bit 値」で、実体は **RACE の SNAM (`RACE+0x2fc`) の複製キャッシュ**。NPC の顔モデル（BSFaceGenNiNodeBiped/Skinned）を作り直す `FUN_0052ded0` 直後に、条件付きで `RACE+0x2fc` が `NPC+0x1e0` にコピーされる。既定は 0x00ff。`FUN_0052c870` は RACE の係数ブロックが異なるとき SNAM を `_rand() & 0xffff` に更新し、一致時は SNAM の一致で比較する。NPC の `0x522040` 比較は FNAM 不一致を即「別」と判定する。
- EXE に FNAM / SNAM を形状・色・テクスチャの数値として読む命令は見つからない（色彩は `HCLR` 4 B、顔係数は FGGS/FGGA/FGTS）。したがって **レンダリング意味は持たず、race 由来の顔生成スタンプ/キャッシュ** として使われる [確定(命令)]。
- 設計意図上の厳密な名称・将来用途（外部ツール等）はコードからは決まらない [未確定]。

## 2. si.ctl 末尾 314,160 B（offset 単位の構造と読み手）

### 2.1 全体位置と実行時オブジェクト関係 [確定(命令)]

- `FaceGen\si.ctl` 全体 338,421 B = header 0x20 + 4 groups 24,229 B + tail 314,160 B（`0x5ec5..0x529f5`）。既存 v937 の再掲。
- ランタイム base はグローバル `DAT_00b39b80`。`FUN_00553550` が `0xdc0`? 実測 `push 0xdbc; call 0x401f00`（`0x55357a..0x55357f`）で確保し、`FUN_00553140` の戻り値を `0x55359e a3 80 9b b3 00 mov ds:0xb39b80,eax` に格納。
- `FUN_00553140` は `0x553192 8d bd c8 00 00 00 lea edi,[ebp+0xc8]` / `0x55319f call 0x552d90` で **tail サブオブジェクト T = obj+0xc8** を構築する。
- `FUN_00552d90`（T のコンストラクタ）の実命令:
  - `0x552dca c6 06 00` `mov byte [esi],0`（T+0x00）
  - `0x552db8..0x552dcd`: `push 5; push 0x78; lea eax,[esi+4]; call 0x984bcf`（T+0x04 から 5 要素×0x78）
  - `0x552dd2..0x552de7`: `push 0x14; push 0x20; lea ecx,[esi+0x25c]; call 0x984bcf`（T+0x25c から 20 要素×0x20）
  - `0x552df4..0x552e0e`: `push 0x19; push 0x38; lea edx,[esi+0x4dc]; call 0x984bcf`（T+0x4dc から 25 要素×0x38）
  - `0x552e13..0x552e2d`: `push 0x14; push 0x18; lea eax,[esi+0xa54]; call 0x984bcf`（T+0xa54 から 20 要素×0x18）
  - 破棄は `FUN_00551fe0` が同じ 4 配列（T+0xa54/T+0x4dc/T+0x25c/T+0x04）を逆順に破棄（`0x552011`, `0x55202e`, `0x552048` 等）。
- `FUN_00553140` は `FUN_006ed850` に `arg2=obj`, `arg3=obj+4`, `arg4=obj+0xd9c`, `arg5=obj+0x88`, `arg6=obj+0xc8` を渡す（`0x5531db push edi(=obj+0xc8); 0x5531dc push esi(=obj+0x88); 0x5531e3 push ebx(=obj+0xd9c); 0x5531e4..e7 push obj+4; 0x5531ec push ebp(=obj); 0x5531ed push eax(path)`、`0x5531f3 call 0x6ed850`）。
  - `FUN_006ed850` は `0x6ed9c2 call 0x6ee270` で tail パーサを呼ぶ。`0x6ee270` の `ecx` が T（上記 4 配列の書き先 = obj+0xc8）で、終端 `0x6ee9e3 88 08 mov byte [eax],cl` が `T+0x00=1` を書く。T の最終端: T+0xcd4 = obj+0xd9c（mode counts `[50,30,50,0]` の開始位置、`0x6ed9a5..0x6ed9a8` で `edi+0xc` まで書く）。
  - mode 配列は `obj+0xd9c`（`FUN_006ed850` の `param_4`）。`FUN_006ee270` では `[esp+0xb0]` 経由で `mode[0]=50`, `mode[2]=50` のみ使う（`0x6ee2d9 mov eax,[ecx+edi*8]` の edi=0/1、`0x6ee4ad add eax,[ecx]` = 50+50=100）。

### 2.2 ファイル末尾のオフセット構造 [確定(命令)]

tail はファイル `0x5ec5..0x529f5` の 3 ブロック（読込順に A→B→C）。

```text
ブロック  ファイル範囲          長さ       内容（要素ごとのファイル表現）
A         0x5ec5..0x6eb5         4,080 B    5×2×2 = 20 要素。各要素 = f32[50] (200 B) + f32 (4 B offset) = 204 B
          内訳: race 0..4（外） × 中間 0..1 × 内側 0..1
          ファイル順 idx = race*4 + mid*2 + inner
B         0x6eb5..0x8e45         8,080 B    25 セル中 20 非対角（j 0..4 外 × i 0..4 内、i==j を skip）。各 = f32[50] + f32[50] + f32 = 404 B
          ファイル順 idx = i + 5*j（i==j はファイルに存在しない）
C         0x8e45..0x529f5       302,000 B    5 レコード（race 0..4）。各 60,400 B = 0xebf0:
          +0       f32[50]  mean(GS)        200 B
          +200     f32[50]  mean(TS)        200 B
          +400     f32[100][100] combined density  40,000 B
          +40400   f32[50][50]  geo density        10,000 B
          +50400   f32[50][50]  tex density        10,000 B
          合計 4,080 + 8,080 + 302,000 = 314,160 B (= 0x4cb30)
```

- Block A 読込の実命令: `0x6ee2a8 81 c1 68 02 00 00 add ecx,0x268`、`0x6ee2e0 8d 6e f4 lea ebp,[esi-0xc]`（要素 base = T+0x25c）、`0x6ee2e7 c7 45 00 01 00 00 00 mov DWORD PTR [ebp],1`、`0x6ee2ee 89 46 f8 mov [esi-8],eax`（count=50）、`0x6ee320 call [stream_vt+0x10]`（50 f32 読込）、`0x6ee33b call [stream_vt+0x10]`（4 B 読込先 = elem+0x1c）、`0x6ee345 call 0x5511d0`、`0x6ee34c fld1; fdivrp`、`0x6ee359 d9 5e ec fstp DWORD PTR [esi-0x14]`（elem+0x18 に 1/結果）。ループ: `0x6ee362..0x6ee391` で内側 edi<2 / 中間 +0x40 / race +0x80 / race<5。
- Block B 読込の実命令: `0x6ee3a1..0x6ee3a7`（i=[esp+0x24]、j=[esp+0x1c]、`cmp eax,[esp+0x1c]; je 0x6ee481` で対角 skip）、`0x6ee3b7 add eax,ecx`（idx=i+5*j）、`0x6ee3c4 sub ecx,eax; lea esi,[edx+ecx*8]`（T+idx*0x38）、`0x6ee3cf add esi,0x4e8`（第1コンテナ data 領域）、`0x6ee410..0x6ee449` で 2 本の 50 f32 を読み `0x5511d0` の和を加算、`0x6ee458 lea ecx,[esi+0x510]` で 4 B 読み、`0x6ee47b fstp DWORD PTR [esi+0x50c]` に総和の逆数を保存（esi は復元後 `T+idx*0x38`）。ループ `0x6ee481..0x6ee49c` で i=0..4、j=0..4。
- Block C 読込の実命令: `0x6ee4ad add eax,[ecx]`（`mode[2]+mode[0]`=100）、`0x6ee4be add eax,0x40; mov [esp+0x14],eax`（R=T+0x40）、`0x6ee4d0..0x6ee4f7` の 2 回で 50 f32×2（`mode[0]`, `mode[2]`）を読み、`0x6ee53a..0x6ee57c` で 100×100 f32 を読み、`0x6ee586..0x6ee5e9` で 50×50 f32×2 を読み、`0x6ee5ef add [esp+0x14],0x78` / `0x6ee5f7 cmp eax,5` で 5 レコード。

### 2.3 ランタイム配置（T = obj+0xc8、すべて T 相対）[確定(命令)]

```text
T offset        サイズ  構造 / 生成命令                                          読み手
0x000           1 B     u8 初期化フラグ（ctor 0 / loader 末尾 0x6ee9e3 で 1）     FUN_006edd30 0x6edd8a, FUN_006ede10 0x6ede54
0x004..0x25c    0x258   BlockC 5 レコード × 0x78:
   rec r base = T+0x04+0x78*r（r=0..4）
   +0x00  container: rows=50, cols=1,  data ptr +0x0c   (mean GS)
   +0x18  container: rows=50, cols=1,  data ptr +0x24   (mean TS)
   +0x30  container: rows=100, cols=100, data ptr +0x3c (combined density)
   +0x48  container: rows=50, cols=50, data ptr +0x54   (geo density)
   +0x60  container: rows=50, cols=50, data ptr +0x6c   (tex density)
                                                                                静的参照 0（書込のみ）
0x25c..0x4dc    0x280   BlockA 20 要素 × 0x20:
   elem idx = race*4 + mid*2 + inner（race0..4, mid0..1, inner0..1）
   +0x00 dword=1, +0x04 dword=50, +0x0c data ptr, +0x10 end ptr,
   +0x18 f32 = 1/計算値（0x6ee359）, +0x1c f32 = ファイル4B offset（0x6ee33b）
                                                                                 FUN_006edd30: 0x6eddb6 (container), 0x6eddf3 (offset)
                                                                                 FUN_006ede10: 0x6edf6b (container; stride 0x40 で2本)
0x4dc..0xa54    0x578   BlockB 25 エントリ × 0x38（diagonal i==j は ctor 未使用/ゼロのまま）:
   entry idx = i+5*j、base = T+0x4dc+0x38*idx
   +0x00 container v0 (rows=1, cols=50, data ptr +0x0c)
   +0x18 container v1 (rows=1, cols=50, data ptr +0x24)
   +0x30 f32 = 1/(v0 値 + v1 値)（0x6ee47b）
   +0x34 4 B ファイル値（0x6ee458; 未変換のまま。offset と推定 [推定]）
                                                                                静的参照 0（書込のみ）
0xa54..0xc34    0x1e0   20 コンテナ × 0x18（= 10 ペア × 2、pair=(race*2+j)）:
   pair base = T+0xa54+0x30*pair。pair ごとに +0x00 と +0x18。
   0x6ee612 lea edi,[eax+0xa6c]; 0x6ee68a lea esi,[edi-0x18]; 0x5520e0 で
   BlockA (race, mid=0/1, j) のスケール付きコピーと積を格納（0x6ee69b, 0x6ee76b...）
                                                                                読手なし（書込のみ）
0xc34..0xcd4    0xa0    10 レコード × 0x10（4 f32、index = race*2 + j。j=0..1）
   → 0x6edf17: (edi + ebx*2)*0x10 + T+0xc34, ebx=race, edi=j
   初期化 0→計算 0x6ee867..0x6ee9c7（5 race × 2 inner、+0x10 ずつ）
                                                                                 FUN_006ede10: 0x6edf1d/0x6edf24/0x6edf40/0x6edf44/0x6edf5d/0x6edf60
0xcd4 以降     -       T 終端 = obj+0xd9c; 直後は mode[4] (obj+0xd9c)
```

- T を指す `add ...,0xc8` は `0x553b55`（FUN_00553b30→FUN_006edd30）、`0x553ba0`（FUN_00553b70→FUN_006ee010; ただし `0x6ee010` は ecx を参照しない）、`0x5552a6`（FUN_005551c0→FUN_006edd30）、`0x555a38` / `0x555a6c`（FUN_00555a00→FUN_006edd30/FUN_006ede10）の 5 箇所（＋ctor/dtor の `0x5530f1`/`0x553192`）[確定(命令)]。
- 読み手の詳細:
  - **FUN_006edd30**（`ecx=T`, args `(race, a, b, matrix_ptr)`）: `0x6edd8a cmp BYTE PTR [edi],0; je 0x6edd8f` でフラグ 0 なら 0 を返す。`0x6edd9b..0x6eddb6`: `(b + (a + race*2)*2)*0x20` を計算し `lea ecx,[edi+0x25c]` → BlockA の container を `0x5523c0` に渡す（`0x5523c0` は this.cols(=50) と matrix_ptr→rows を比較して積を返す）。`0x6eddf3 fld DWORD PTR [edi+0x278]` で BlockA の offset f32（elem+0x1c）を読み、`0x6eddfa fadd` で積に加算して返す。
  - **FUN_006ede10**（`ecx=T`）: `0x6ede54 cmp BYTE PTR [ebp],0; je 0x6edff5` でフラグ 0 なら即 return。`0x6edf17..0x6edf24` で T+0xc34 の結果レコードを読み（`[eax]`, `[eax+4]`, `[eax+8]`, `[eax+0xc]`）、`0x6edf6b lea edi,[eax+ebp+0x25c]` で BlockA container を取り、`0x6edf87 call 0x552730`（転置）→ `0x552310`（スカラ倍）→ `0x551da0`（呼出側の行列へ加算）。BlockA 側は 2 本（`0x6edfed add edi,0x40`）。
  - **BlockC 密度 / BlockB / T+0xa54 派生行列**: `FUN_006ee270` が書くのみで、EXE 内に値を読む命令は静的走査では 0（T を取得できる全 5 箇所＋ctor/dtor と、`+0x4dc`/`+0xa54`/`+0x25c` 等の即値参照を全 .text 走査）[確定(命令)(negative)]。したがってこれらは現行 EXE の FaceGen 実行経路では未使用（データとしてロード・破棄されるだけ）と判断できる。将来の使用/外部ツール用途は [未確定]。

## 3. TRI の Md / Ms・重み供給・3頂点未満/縮退

### 3.1 Md / Ms の意味（既存 v942 の再確認＋命令） [確定(命令)]

- `.tri` ヘッダは `FRTRI003` + `V,T,Q,LV,LS,X,ext,Md,Ms,K` + reserved 16 B（64 B）。`FUN_006f4b50` が読み、`param_2+0x84`（stride 0x2c）に Md、`param_2+0x94`（stride 0x30）に Ms を構築する（`FUN_005586c0` が 0xa0 バイトの構造体を初期化、`0x5595ae call 0x5586c0`、`0x5595e3 call 0x6f4b50`）。
- **Md = differential morph**: ラベルごとに V 個の float3 差分（`scale * s16[3]`）を持つ。パーサは `0x6f5665 push 3; push 2` で s16×3 を読み、`0x6f56a1..0x6f56d0` で f32 scale（`[esp+0x40]`）を乗じて float3 として `param_2+0x84` 側の配列に格納。`FUN_0055a0c0`（vtable `0xa64c48`）が `+4` に V×12 B を確保。適用 `FUN_0055a3b0`（vtable+4）は `0x55a44d..0x55a477` で `delta * weight` を `vertex +=`（`0x55a477 fadd`、加算）。
- **Ms = statistical morph**: ラベルごとに `i32 L + i32 L[VtxIdxList]` を持ち、K 個の追加頂点の開始 index を `+0x1c` に保存（`FUN_006f4b50` → `FUN_0055a010` vtable `0xa64c58` は `+4`=VtxIdxList, `+8`=L, `+0xc`=K 追加頂点開始）。適用 `FUN_0055a800`（vtable+4）は `0x55a772..0x55a7ed`: 宛先 `idx = VtxIdxList[i]` の頂点へ、`source[Kstart+i] - source[idx]` を `* weight` して加算（`fsub`, `fmul`, `fadd`）。`0x55a6f0`（vtable+8）は同式の頂点バッファ直指定版。
- ファイル実測・ラベル分類は v942 / v928 の通り（Imperial Md=36, Ms=6, K=461、Khajiit 35/6/319、Argonian 35/8/1022、`sum(Ms.L)=K`、`FUN_0055b000` の 4 テーブル分類は v942 §5.1）。

### 3.2 重み引数の供給元 [確定(命令)]

```text
BSFaceGenNiNode (vtable 0xa64f5c):
  +0x9c = 0x55cef0: mov eax,[ecx+0xdc]; ret            ; animData getter
  +0xa0 = 0x55cf00: setter (refcount 付きで node+0xdc に格納)
  control 生成: FUN_0052ded0 0x52df2f..0x52df38 が 0x1e0 B を確保し 0x52df33 call 0x54caf0
               → vtable 0xa6424c の BSFaceGenAnimationData
  node へ設定: 0x52df86..0x52df8f (Biped) / 0x52dff1..0x52dff8 (Skinned) が vtable[+0xa0]
               (= 0x55cf00) を共有オブジェクトで呼ぶ

BSFaceGenAnimationData (vtable 0xa6424c, size 0x1e0; 0x54cb2c mov [esi],0xa6424c):
  getter slot / 実装         引数上限  内部配列 subobject (anim+offset)  count
  +0x54 / 0x54bec0            <13       anim+0x48                    13  (expression)
  +0x5c / 0x54bf10            <17       anim+0xa4                    17  (modifier)
  +0x68 / 0x54bf70            <16       anim+0x100                   16  (phoneme)
  +0x70 / 0x54bfe0            <1        anim+0x15c                    1  (custom/VampireMorph)
  各 getter は subobject の vtable+0x48 = 0x54ea70 を呼び、
  0x54ea70: index < [object+0x10] ? return *(float*)([object+0xc] + index*4) : return 0
  これら配列は 0x54caf0 の ctor が 0x54ea00(種別, count) で生成。
  値の書き込み関数: 0x54a3e0（slot+0x4c, index<count なら float を格納。0x54cdd0 内 0x54d1b9/0x54d1f1/0x54d234 から使用）。
  通常アニメーション更新側の書き込み経路の全容は未確認（後述）。
```

- 呼出側の重み検査と受渡し [確定(命令)]:
  - `FUN_0055d1b0` が各モデルへ `FUN_0055caa0`（音素、`0x55d3ae`）/ `FUN_0055c850`（表情、`0x55d3c3`）/ `FUN_0055c900`（修飾、`0x55d3cf`）/ `FUN_0055cb50`（custom、`0x55d3db`）を呼び、各関数は `node vtable+0x9c` → `animData vtable+0x68/+0x54/+0x5c/+0x70` の順で重みを取得する。
  - 範囲検査 `0 < w <= 1` を各ループで実施: 例 `FUN_0055c850` では `0x55c87b fldz; 0x55c87d fld [esp+0x10]; 0x55c881 fcom; ...; 0x55c88c fld1; 0x55c88e fcompp; 0x55c892 test ah,0x1; jne 0x55c8eb`（外れは skip）。
  - 適用関数への第4引数: `0x55c8ca fld DWORD PTR [esp+0x10]` → `0x55c8d3 push ecx; 0x55c8d7 fstp [esp]`（重み）→ `0x55c8da push [esi+0x14]` → `0x55c8de push [esi+0x18]` → `0x55c8e2 push lea esi+4` → `0x55c8e5 call edx`（morph vtable+4）。同様に `FUN_0055caa0` 0x55cb1a..0x55cb35、`FUN_0055c900` 0x55ca4d..0x55ca68。
  - 適用側も重みの範囲を再検査する（Md `FUN_0055a3b0`: `0x55a3cd..0x55a3eb`、Ms `FUN_0055a800`: `0x55a82c..0x55a83b`）。`FUN_0055d1b0` は顔アニメーション更新で、呼出元は `0x55d85f` と `0x669028` [確定(命令)]。
  - EGM スライダ形状経路（`FUN_00558840`）はこの animData や TRI Md/Ms を参照せず独立（v942 §5.3 の再確認）[確定(命令)]。

### 3.3 3 頂点未満・縮退の扱い [確定(命令)] / [確定(命令)(negative)]

- **TRI パーサには頂点数下限・三角形縮退の検査/除外が無い**:
  - `FUN_006f4b50` は T 三角形を `0x6f4c73..0x6f4c81` で `T` 個・1 要素 12 B の vector にリサイズし、`0x6f4d79..0x6f4d88` で `FUN_006f5d40(ptr, 0xc, T)` により生バイト一括読み（Q 四角形も `0x6f4da5..0x6f4db5` で `FUN_006f5d40(ptr, 0x10, Q)` の生読み）。T=0/Q=0 は `je` で単にスキップ。頂点 index の範囲チェック、重複 index（縮退三角形）、3 頂点未満の判定を行う分岐は無い。
  - `FUN_00559330` は TRI の T/Q 配列を参照しない（TRI parse 構造体の +4 頂点と Ms/Md のみ使用、後始末 `FUN_00557cf0`）。`0x5595f3..0x5595ff` で NIF shape の頂点数 `WORD [shape+0xb4+8]` を読み、`0x559605 call 0x556800`（`FUN_00556800`）の戻り（TRI の基準 V = `V+K` と Ms 各エントリ +0x1c の最小値。Ms がある実データでは V）と比較。`0x55960f jne 0x55967c` で不一致なら `bl=0` にし、`0x559691..0x559693 test bl,bl; je 0x5597f1` で morph 表構築を丸ごとスキップ（エラー表示なし）。頂点数が 3 未満でも同じ経路で特別扱いなし。
  - K 追加頂点は `0x559720..0x559748` で `K = FUN_006f1080() - shape_nv` を算出し、shape_nv < V+K のとき `0x559780..0x5597ef` で `FUN_006f10a0(FUN_00556800()+i)` から K 個コピー。K<=0 ではこのブロックを skip。
  - TRI の頂点 index や Ms の VtxIdxList は適用時に境界検査されるコードを持たない（Ms `0x55a883..0x55a8a8` は `VtxIdxList` の int をそのまま頂点配列アドレス計算に使用）。壊れた/範囲外 index は呼出側の事前検証なしに適用される [確定(命令)(negative)]。
- 参考（TRI 以外の NIF 幾何）: 既存 v941 の `0x732F80` は三角形の 3 index 中 2 つが同一なら面法線加算をスキップする（縮退除外）。これは汎用 NIF geometry 側であり、TRI の T/Q や Md/Ms 経路ではない [確定(命令)]（再導出せず引用）。
- したがって「3 頂点未満・縮退」の専用処理は TRI / FaceGen 経路には存在しない。形状は NIF 側の頂点/三角形が担い、TRI 側の V/Ms/Md の数値整合（shape nv == TRI V、K=V+K−shape_nv）だけがゲートになる。

## 4. 停止条件・未確認

- 停止条件の該当有無: **該当なし**。
  - FNAM/SNAM の読み手・書き手は一貫して 1 系統（NPC+0x1e0 / RACE+0x2fc）。読み手が 3 系統以上に割れる事実なし。
  - TRI の重み引数は animData の getter（0x54bec0/0x54bf10/0x54bf70/0x54bfe0）→配列（0x54ea70）→適用関数の第4引数まで追えた（3段以上の追跡不能なし）。
  - 実データは既存 v928/v937/v942 の ESM/BSA 抽出済み検体で足り、新規 BSA 検体不在はなし（本レポートは既存実測を参照し再導出しない）。
- 未確認 / 部分確定:
  - `FUN_0052c870` が SNAM を rand で更新する高水準の意味（どのゲーム機能・キャッシュ無効化のどの呼出元か）は、直接の呼出元が vtable/間接のため未確認 [部分確定]。
  - `BSFaceGenAnimationData` の配列値（anim+0x48/+0xa4/+0x100/+0x15c の float 配列）を通常の表情/音素アニメーション更新で書く経路の全体は未追跡。`0x54cdd0` の `0x54a3e0` 呼出（3 箇所）は確認したが、会話/瞬き/表情キーフレームからの更新関数は未確定 [部分確定]。
  - BlockA 要素の `+0x1c` の 4 B は f32 offset として `FUN_006edd30` が読む（実命令で確定）。BlockB エントリ `+0x34` の 4 B はファイルからそのまま格納されるが、読み手が見つからないため offset と推定 [推定]。
  - BlockC 密度・BlockB・派生行列 T+0xa54 の実行時用途は、本 EXE 内に読み手命令が見つからないため [未確定]（現行コードでは書き込みのみ）。既存 v937 の「tail 消費側未確認」を、読み手なし（少なくとも static 参照 0）まで進めた。
