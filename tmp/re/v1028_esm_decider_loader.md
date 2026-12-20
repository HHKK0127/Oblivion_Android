id: v1028
title: v1028 — ESM decider 残 4 点のローダ／消費命令確定（LIGH 24B末尾・CLAS flags幅・INGR/ALCH/KEYM Value符号・RACE SNAM）
claim: Oblivion.exe v1.2.0.416 の実命令から、ESM 実データでは判別不能な #279 残 4 点を確定した。LIGH DATA 24 B の末尾 8 B は TESObjectLIGH ロード 0x4B0D10 → 0x46BDA0 が @16 を Falloff f32（obj+0x80）、@20 を FOV f32（obj+0x84）として読み、0 のとき 1.0 / 90.0 を入れる既定ブロック（0x4B0EA0..）があり、xEdit 解釈が正で UESP／現行 app の @16/@20=Value/Weight 解釈は誤り。CLAS DATA +0x28 は loader が 52 B ブロックを生コピーするが、消費側は byte [form+0x60] の 1 バイトだけを 0x01 と shr 1 + 0x01 の 8-bit マスクで参照し、+0x29..+0x2B を読む命令は 0 件（実効 u8 + 3 B padding）。INGR/ALCH の ENIT Value（obj+0x78）と KEYM の DATA Value（TESValueForm+4）はローダが符号拡張なしの raw 32-bit を格納し、消費側は 0x412A80 の fild DWORD と 0x470520 経由の signed jl / fild / 0xFFFFFFFF センチネルで signed int32 として扱う。RACE SNAM（RACE+0x2FC、2 B）は読み手が 2 箇所の NPC FNAM コピー（0x5232B9 / 0x525F4F）と TESRace 仮想比較 0x52C870（等値比較、係数ブロック不一致時は rand 下位 16 bit 書込み）に存在し、描画数値としての読み手は 0 件。FNAM コピーは RACE 由来の 16-bit 等値スタンプとして比較に使われる（0x522174 の NPC 比較が不一致で早期 return）。
status: confirmed
kind: 確定
targets: 0x4B0D10, 0x46BDA0, 0x4B0EA0, 0x4B0C30, 0x4B0F10, 0x4D8050, 0x4D80C0, 0x51C210, 0x51C289, 0x51BEC0, 0x51BED0, 0x51BEF0, 0x41B5B0, 0x419730, 0x419740, 0x419750, 0x419760, 0x412A80, 0x470520, 0x4B9600, 0x4703C0, 0x52B840, 0x52D800, 0x52BF20, 0x52C460, 0x52C870, 0x5232B9, 0x525F4F, 0x522040
evidence: 確定(命令), 確定(データ), 部分確定, 推定
created: 2026-12-20
split: none

# v1028 — ESM decider 残 4 点のローダ／消費命令確定（LIGH 24B末尾・CLAS flags幅・INGR/ALCH/KEYM Value符号・RACE SNAM）

計測日: 2026-12-20。read-only 解析。`app/`・`rust/` は編集していない。原本 `Oblivion.exe` / `Oblivion.esm` も未変更。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
対象 ESM: `/mnt/d/re/Oblivion.esm`（277,504,985 B、md5 `1d276c84cbefb66cb420150801f49f3d`）。
命令根拠: `/mnt/d/re/objdump_text.txt`（`objdump -d` 出力、md5 `e32d8669108dab85c334ce1a8d6f9f7c`）と PE 生バイトの直接読取。オフセットは ImageBase 込み VA。
データ根拠: `/tmp/opencode/v1028_probe.py`（ESM 全 1,167,016 レコード走査の read-only probe）、`/tmp/opencode/v1028_ligh_sim.py`（LIGH ローダ手順シミュレーション）。成果物 TSV: `tmp/re/v1028_esm_decider_loader.tsv`。
記号: `[確定(命令)]` = 実命令で確認、`[確定(データ)]` = 実 ESM 計測で一致、`[部分確定]` = 一部未確認、`[推定]` = 設計意図などの推定。

## 結論サマリ

| 点 | 対象 | 判定 | 根拠アドレス（要約） |
|---|---|---|---|
| 1 | LIGH DATA 24 B 末尾 8 B | **@16 = Falloff f32（obj+0x80）、@20 = FOV f32（obj+0x84）**。0 のとき Falloff=1.0 / FOV=90.0 を格納。xEdit が正、UESP と現行 app の [inferred] が誤り。`[確定(命令)]` | loader `0x4B0D10` → `0x46BDA0`、default `0x4B0EA0..0x4B0ECA`、const `0xA430CC`、consumer `0x4D80C0` |
| 2 | CLAS DATA +0x28 flags | loader は DATA を 52 B ブロックで生コピー。消費側は **byte [form+0x60] のみ**（bit0: `and 0x01`、bit1: `shr 1; and 0x01`）。`+0x29..+0x2B` の読み手は 0 件 → **実効 u8 + 3 B padding**。`[確定(命令)]` | loader `0x51C210`/`0x51C289`、accessor `0x51BEC0`/`0x51BED0`/`0x51BEF0` |
| 3 | INGR / ALCH / KEYM Value | ローダは raw 32-bit 格納（符号拡張・clamp なし）。消費側は **signed int32**（`0x412A80` の `fild DWORD`、`0x470520` 呼出後の `jl` / `fild` / `0xFFFFFFFF` 比較）→ **s32**。`[確定(命令)]` | INGR/ALCH `0x41B5B0`/`0x419760`/`0x412A80`、KEYM `0x4B9600`/`0x4703C0`/`0x470520` |
| 4 | RACE SNAM（2 B） | **読み手は 0 件ではない**。NPC FNAM へのコピー 2 箇所（`0x5232B9` / `0x525F4F`）と TESRace 比較 `0x52C870`（等値比較・不一致時 rand 書込み）がある。描画の数値としては未読。FNAM 経由の NPC 比較（`0x522174`）の等値判定に使われる 16-bit スタンプ。`[確定(命令)]`（高水準の名前・設計意図は `[部分確定]` / `[推定]`） | load `0x52D800`、save `0x52BF20`、copy `0x52C460`、compare `0x52C870`、FNAM copy `0x5232B9` / `0x525F4F`、NPC compare `0x522040` |

## 1. LIGH DATA 24 B の末尾 8 B（@16..@23）

### 1.1 ローダの同定

- TESObjectLIGH main vtable `0xA4319C` の slot +0x1C（ReadRecord）= `0x4B0D10`（.rdata の vtable 実読）。関数冒頭で `0x4B0D2A call 0x4511C0`（subrecord 反復・formType 取得）→ `0x4B0D2F cmp al,0x1A`（TESObjectLIGH の formType）を確認する。`[確定(命令)]`
- 初期化: `0x4B0D4B fldz` → `0x4B0D4D fst DWORD PTR [edi+0x84]` / `0x4B0D55 fstp DWORD PTR [edi+0x80]`（Falloff/FOV フィールドを 0 で初期化）。`[確定(命令)]`
- DATA 分岐: `0x4B0D8E cmp esi,0x41544144`（"DATA"）→ `0x4B0DA7`:
  ```asm
  4b0da7: 6a 18                 push   0x18
  4b0da9: 8d 47 70              lea    eax,[edi+0x70]
  4b0dac: 50                    push   eax
  4b0dad: 53                    push   ebx
  4b0dae: 8b cf                 mov    ecx,edi
  4b0db0: e8 eb af fb ff        call   0x46bda0
  ```
  → DATA 全体の先頭 24 B を `[obj+0x70..+0x87]` へコピーし、残りを component 読み手へ渡す。`[確定(命令)]`

### 1.2 0x46BDA0 の実際の読み方（24 B / 32 B 分岐）

- 0x46BDA0 は subrecord 長 `word [rec+0x254]` を読み、payload をスタックへ読出した後、`min(len, requested)` を `dest` へ memcpy する（`0x46BDB3 movzx eax,WORD PTR [eax+0x254]`、`0x46BDD7..0x46BDF8 call 0x9812C0`）。LIGH の requested=0x18 なので、**コピー先 `[obj+0x70..+0x87]` には常に先頭 24 B だけが入る**。`[確定(命令)]`
- その後は `0x46BDC3 movzx edi,WORD PTR [ebp+0x10]`（=要求値 0x18 = コンポーネント読取の開始オフセット）を起点に、dynamic_cast した各 BaseFormComponent が payload から順に読む：
  - `0x46BE0C` TESUsesForm（`0xB05C40`）→ LIGH には無いので null。オフセットは 0x18 のまま。
  - `0x46BE23` TESValueForm（`0xB05C24`）→ `0x46BECC cmp di,dx`（オフセット < subrecord 長のときだけ）→ `0x46BED4 mov eax,[edx+ebx]` で payload @0x18 の DWORD を読み `0x46BEE1 call 0x4703C0`（TESValueForm+4 へ raw store）。24 B では `di(0x18) >= len(0x18)` のため読まない。`[確定(命令)]`
  - `0x46BE3A` TESHealthForm（無い）→ null。
  - `0x46BE54` TESWeightForm（`0xB0333C`）→ `0x46BF13..0x46BF2E` で payload @0x1C の f32 を読んで `[weightForm+4]` へ store。24 B では同様に読まない。`[確定(命令)]`
  - 残りの TESQualityForm / TESAttackDamageForm / TESAttributes は LIGH に無いのでスキップ。
- したがって 32 B DATA は `@24` → Value（TESValueForm）、`@28` → Weight（TESWeightForm）であり、24 B DATA はその 2 フィールドを持たない。`@16/@20` はサイズに関係なく `[obj+0x80]/[obj+0x84]` に入る。`[確定(命令)]`

### 1.3 既定値（1.0 / 90.0）を入れる実命令

- DATA 処理後の共通チェック `0x4B0E98 cmp esi,0x41544144` に続くブロック：
  ```asm
  4b0ea0: d9 ee                 fldz
  4b0ea2: d8 97 84 00 00 00     fcom   DWORD PTR [edi+0x84]
  4b0ea8: df e0                 fnstsw ax
  4b0eaa: f6 c4 44              test   ah,0x44
  4b0ead: 7a 0c                 jp     0x4b0ebb
  4b0eaf: d9 05 cc 30 a4 00     fld    DWORD PTR ds:0xa430cc   ; 0x42b40000 = 90.0f
  4b0eb5: d9 9f 84 00 00 00     fstp   DWORD PTR [edi+0x84]
  4b0ebb: d8 9f 80 00 00 00     fcomp  DWORD PTR [edi+0x80]
  4b0ec3: f6 c4 44              test   ah,0x44
  4b0ec6: 7a 08                 jp     0x4b0ed0
  4b0ec8: d9 e8                 fld1
  4b0eca: d9 9f 80 00 00 00     fstp   DWORD PTR [edi+0x80]
  ```
  - 0xA430CC の PE 生バイトは `00 00 b4 42` = **90.0f**（実読）。
  - `[obj+0x84] == 0` のとき 90.0f、`[obj+0x80] == 0` のとき 1.0f（fld1）を格納する。`[確定(命令)]`
- ctor/リセット `0x4B0C30` も `0x4B0C52 fld [0xa430cc]` → `0x4B0C58 fstp [ecx+0x84]`（FOV=90.0）を設定し、`0x4B0C46 mov [ecx+0x80],eax(0)`→ DATA 後に上記既定で 1.0 になる。`0x4B0C30 fld1`→`0x4B0C4C fstp [ecx+0x88]` は FNAM fade=1.0 であり Falloff ではない（取り違え注意）。`[確定(命令)]`
- 参考（書き手）: `0x4B0F10`（WriteRecord）は `0x4B0F63 push 0x18` で `[esi+0x70]` から 24 B の DATA を書く。つまり engine の writer は 24 B を書き、32 B DATA は外部（CS 等）が書き込んだレイアウトだが loader は両方を読める。`[確定(命令)]`

### 1.4 照明消費側（falloff / FOV の使用先）

- `0x4D8050` は base form を vtable +0x170 で取得し `0x4D8070 cmp byte [eax+0x4],0x1a` で TESObjectLIGH だけを通す。`0x4D8091 call 0x4B22E0`（LIGH のライト登録系）へ渡す。`[確定(命令)]`
- `0x4D80C0` はライト対象の base form を取得した後：
  ```asm
  4d8130: d9 87 80 00 00 00     fld    DWORD PTR [edi+0x80]    ; Falloff
  4d8136: d9 9e 28 01 00 00     fstp   DWORD PTR [esi+0x128]
  4d813c: d9 87 84 00 00 00     fld    DWORD PTR [edi+0x84]    ; FOV
  4d8142: d9 9e 24 01 00 00     fstp   DWORD PTR [esi+0x124]
  ```
  → LIGH の `+0x80`（Falloff）と `+0x84`（FOV）がランタイムのライトオブジェクト `+0x128` / `+0x124` へコピーされる。`[確定(命令)]`
- `0x4B0B40` / `0x4B0B70` / `0x4B0B90` は TESObjectLIGH の TESValueForm（`+0x68`）に対する getter/copy であり、`+0x80/+0x84` は上記 `0x4D80C0` とローダ／コピー `0x4B0FD0` 系以外の数値消費を確認しなかった。`[確定(命令)]`

### 1.5 判定と ESM 実測整合

- **判定: 24 B DATA は `@16 = Falloff f32`（→ obj+0x80）、`@20 = FOV f32`（→ obj+0x84）。`@16/@20` が 0 なら Falloff=1.0 / FOV=90.0 を入れる。`[確定(命令)]`**
- 実 ESM 1,625 件: DATA 32 B=1064、24 B=561。24 B の `@16..@23` は **561/561 が全 0** で、loader では 1.0 / 90.0 に置換される（`v1028_ligh_sim.py`: `24B defaulted {24: 561}`）。32 B の `@16` Falloff は 1064/1064 非 0（1.4e-45..4.0）、`@20` FOV も 1064/1064 非 0（1.0..100.0、90 は 1015 件）、`@24/@28` の Value/Weight は 1064/1064 が 0 で、loader の読取先と矛盾しない。`[確定(データ)]`
- 現行 app の `LightData` は 24 B を「@16=value u32, @20=weight f32, falloff=1.0/fov=90.0 は UESP 既定の [inferred]」として読むが、**loader の実命令は xEdit の Falloff/FOV 配置を示す**。全 561 件は末尾 0 のため現行実装でも偶然同じ数値（falloff=1.0/fov=90.0/value=0/weight=0）になるが、非ゼロの 24 B が来た場合に解釈が逆転する。今回の作業では app は触らない。`[確定(命令)]`

### 1.6 陰性対照

- **(a) 32 B 既知検体 0x000948E5**（`RootGreenBright0650`）: DATA 32 B =
  `ffffffff 8a020000 36746600 00040000 9a99193f 0000c842 00000000 00000000`。
  `@16=9a99193f` = 0.6f、`@20=0000c842` = 100.0f。ローダ手順（先頭 24 B を obj+0x70 にコピー → +0x84=@20=100.0、+0x80=@16=0.6）で、どちらも非 0 のため既定ブロックは飛ばされ、`falloff=0.600000 / fov=100.000000` を再現。`value@24=0 / weight@28=0` も一致（`v1028_ligh_sim.py` 出力）。
- **(b) 32 B と 24 B の分岐整合**: 24 B 検体 `0x000CA213`（DATA 24 B = `ffffffff a4010000 9bbbc100 00000000 00000000 00000000`）は `@16=0/@20=0` → loader の既定ブロックで `falloff=1.0 / fov=90.0`。32 B の `0x0007FF56` は `@16=3f800000 (1.0)` / `@20=42b40000 (90.0)` → 既定ブロックを通らず同じ値。32 B 検体の `@16/@20` はすべて非 0、24 B の `@16/@20` はすべて 0 という分布は、24 B が Falloff/FOV を持たず 0 埋め→既定値投入、32 B が実値を持つという loader 分岐と完全に整合する。`[確定(データ)]`

## 2. CLAS DATA +0x28 の flags（u8 か u32 か）

### 2.1 ローダ転送幅

- TESClass main vtable `0xA52C6C` の slot +0x1C = `0x51C210`（ReadRecord）。`0x51C226 call 0x4511C0` → `0x51C22D cmp eax,5`（CLAS formType）確認。`[確定(命令)]`
- DATA 分岐 `0x51C259 cmp eax,0x41544144` → `0x51C289`:
  ```asm
  51c289: 6a 34                 push   0x34
  51c28b: 8d 46 38              lea    eax,[esi+0x38]
  51c28e: 50                    push   eax
  51c28f: 53                    push   ebx
  51c290: 8b ce                 mov    ecx,esi
  51c292: e8 09 fb f4 ff        call   0x46bda0
  ```
  `0x46BDA0` は `min(subrecord長, 0x34)` バイトを `form+0x38` へ生コピーする（CLAS DATA は 52 B=0x34 または 48 B）。DATA+0x28 の flags スロットは 4 バイト（obj+0x60..+0x63）としてそのまま運ばれるが、loader に型付きの u8/u32 変換は無い。`[確定(命令)]`
- CLAS は TESValueForm/TESWeightForm 等の component を持たないため、`0x46BDA0` 後段の component 読取（offset 0x34 以降）は発生しない。48 B DATA では obj+0x60..+0x63 まで（DATA+0x28..+0x2B）がコピーされ、+0x64..+0x67（teaches/max）は ctor が 0 初期化したまま。`[確定(命令)]`

### 2.2 消費側の参照幅（bit 判定のマスク幅）

- CLAS クラス内（`0x51BE70..0x51C680`）で `+0x60` を参照する命令は次の 4 者のみ（全数走査）:
  - `0x51BEC0`: `8a 41 60 mov al,BYTE PTR [ecx+0x60]` / `24 01 and al,0x1` / `c3 ret` → **bit0、8-bit load + mask 0x01**。
  - `0x51BED0`: `80 7c 24 04 00 cmp BYTE PTR [esp+0x4],0x0` / `74 07 je` / `80 49 60 01 or BYTE PTR [ecx+0x60],0x1` / `80 61 60 fe and BYTE PTR [ecx+0x60],0xfe` → **byte 単位の RMW、bit0 のみ**。
  - `0x51BEF0`: `0f b6 41 60 movzx eax,BYTE PTR [ecx+0x60]` / `d1 e8 shr eax,1` / `24 01 and al,0x1` / `c3 ret` → **bit1、8-bit load + shr 1 + mask 0x01**。
- 呼出元も accessor 経由（例: `0x44D16A`, `0x505824`, `0x596BF6`, `0x597373`, `0x597407`, `0x597651`, `0x5DC138` → `0x51BEC0`; `0x4F7BD0`, `0x60F451`, `0x60F529`, `0x60F6C9`, `0x60F7FE`, `0x60F87E`, `0x611073`, `0x62FCA8`, `0x6458D6`, `0x64F42D` → `0x51BEF0`; `0x597415`, `0x66D10F` → `0x51BED0`）。`[確定(命令)]`
- `+0x61..+0x63` を読む命令、および `[ecx+0x60]` を DWORD で読む consumer 命令は 0 件。`[確定(命令)]`
- ESM 実測: CLAS 111 件（DATA 52 B=80、48 B=31）。flags u32 値は `{0:84, 1:21, 2:6}`、バイト列は `(00,00,00,00) 84 / (01,00,00,00) 21 / (02,00,00,00) 6` で **+0x29..+0x2B は全件 0**。`[確定(データ)]`

### 2.3 判定

- **CLAS DATA+0x28 の flags は u8（bit0 / bit1 を使用する 8-bit bitfield）として消費され、上位 3 バイトは padding（未参照）。loader の転送は 52 B ブロックの生コピーなので幅を強制しないが、u32 として読む経路は無い。データだけでは u8+pad と u32 は区別不能だが、consumer の命令幅（byte アクセス + 8-bit mask）で一意に定まる。`[確定(命令)]`**

## 3. INGR / ALCH / KEYM の Value 符号

### 3.1 INGR / ALCH（ENIT @0 → obj+0x78）

- ReadRecord は両者共有 `0x41B5B0`（IngredientItem vtable `0xA33F5C` / AlchemyItem `0xA3217C` の slot +0x1C）。サブレコード分岐は EDID / EFID / FULL 以外を `esi=obj+0x24` の MagicItem サブオブジェクトの vtable（`0xA32134` / `0xA33F14`）へ委譲する。`[確定(命令)]`
- ENIT の型情報は MagicItem vtable の固定スロット：
  - `+0x24` = `0x419730`: `b8 45 4e 54 00 mov eax,0x54494E45`（"ENIT"）`c3 ret`
  - `+0x2c` = `0x419750`: `b8 08 00 00 00 mov eax,0x8; c3 ret`
  - `+0x28` = `0x419740`: `8d 41 54 lea eax,[ecx+0x54]; c3 ret`（ecx=obj+0x24 → **obj+0x78**）
  - `+0x3c` = `0x419760`: MODL/DATA/MODB/SCRI/ICON/MODT ハンドラで、ENIT では何もしない。
- `0x41B5B0` の汎用読取（`0x41B6AE..0x41B6F0`）は、fourcc が `0x419730` の返す "ENIT" と一致した場合、サイズ `0x419750`（8）とポインタ `0x419740`（obj+0x78）を取得し、`0x41B6D0 call 0x981630`（memset 0）→ `0x41B6E9..0x41B6EE`:
  ```asm
  41b6e1: 8b 16                 mov    edx,DWORD PTR [esi]
  41b6e3: 50                    push   eax
  41b6e4: 8b 42 28              mov    eax,DWORD PTR [edx+0x28]
  41b6e7: 8b ce                 mov    ecx,esi
  41b6e9: ff d0                 call   eax
  41b6eb: 50                    push   eax
  41b6ec: 8b cb                 mov    ecx,ebx
  41b6ee: e8 2d 55 03 00        call   0x450c20
  ```
  → `TESFile::Read(rec, obj+0x78, 8)` の **8 バイト生読出**。Value は obj+0x78 の DWORD、flags は obj+0x7c の byte、+0x7d..+0x7f は padding。符号拡張・clamp・型変換は無い。`[確定(命令)]`
- 消費側: generic value helper `0x470520` は TESValueForm cast が失敗すると MagicItem cast（`0xB03280`）へ進み、`0x470560 lea ecx,[eax+0xc]`（obj+0x30 = EffectItemList サブオブジェクト）の vtable slot 0 を呼ぶ。その実体 `0x412A80`:
  ```asm
  412a80: f6 41 4c 01           test   BYTE PTR [ecx+0x4c],0x1   ; ecx=obj+0x30 → obj+0x7c = ENIT flags bit0
  412a84: 74 06                 je     0x412a8c
  412a86: db 41 48              fild   DWORD PTR [ecx+0x48]      ; ecx+0x48 = obj+0x78 = ENIT Value
  412a89: c2 04 00              ret    0x4
  ...
  412a8c: ... jmp 0x4151c0
  ```
  → flags bit0=1（"No Auto-Calculate" 系の手動値）のとき **`fild DWORD PTR [obj+0x78]` = signed 32-bit int を float 化**。bit0=0 のときは `0x4151C0`（効果リスト由来の計算）へ飛び、保存 Value を読まない。`0x470520` は戻り float を `0x9828C0`（`cvttsd2si` 系の double→int）で整数へ戻す。`[確定(命令)]`
- ESM 実測: INGR 173 件 ENIT 8 B 全一致、Value 0..300、flags bit0=1 は 167（flags {0:6,1:121,3:46}）。ALCH 253 件 ENIT 8 B、Value 0..1055、flags bit0=1 は 26（flags {0:227,1:8,3:18}）。全件非負のためデータ単独では signed/unsigned を判別不能。`[確定(データ)]`

### 3.2 KEYM（DATA @0 → TESValueForm+4）

- TESKey main vtable `0xA42A4C` slot +0x1C = `0x4B9600`（ReadRecord）。DATA 分岐 `0x4B965A..0x4B9678`:
  ```asm
  4b9671: 6a 00                 push   0x0
  4b9673: 6a 00                 push   0x0
  4b9675: 53                    push   ebx
  4b9676: 8b ce                 mov    ecx,esi
  4b9678: e8 23 27 fb ff        call   0x46bda0
  ```
  `0x46BDA0` の第 3 引数（要求値）が **0** なので、生コピー `min(len,0)=0`、dest=0 は実質バッファ無し。component 読取は offset 0 から始まる。`[確定(命令)]`
- TESKey は TESUsesForm を持たないため TESUsesForm cast は null（offset 0 消費なし）。TESValueForm（`0xB05C24`、obj+0x60）が non-null で payload @0 の DWORD を読む：
  ```asm
  46bed1: 0f b7 d7              movzx  edx,di
  46bed4: 8b 04 1a              mov    eax,DWORD PTR [edx+ebx*1]   ; payload @0
  46bed7: 89 45 f4              mov    DWORD PTR [ebp-0xc],eax
  46beda: 8b 55 f4              mov    edx,DWORD PTR [ebp-0xc]
  46bedd: 52                    push   edx
  46bede: 83 c7 04              add    edi,0x4
  46bee1: e8 da 44 00 00        call   0x4703c0                  ; ecx=TESValueForm*, [ecx+4]=edx
  ```
  `0x4703C0` は `0x4703D3 mov [ecx+4],eax` で raw DWORD を格納する（TESKey の TESValueForm は obj+0x60、その field は **obj+0x64**）。続く TESWeightForm（obj+0x68）は payload @4 の f32 を weightForm+4（**obj+0x6c**）へ格納する。符号拡張・clamp は無い。`[確定(命令)]`
- 消費側: `0x470520` の先頭は TESValueForm cast 成功時に `0x470540 mov eax,DWORD PTR [eax+4]` をそのまま返す（int32 戻り値）。呼出側の代表例：
  - `0x488166..0x488175`: 呼出後 `0x488170 cmp ebp,0xffffffff` / `je`（-1 センチネル）、`test ebp,ebp` / `je`。
  - `0x6359FD..0x635A10`: 呼出後 `0x635A0E cmp eax,ebx` / `0x635A10 jl 0x635A47`（**signed less**）。
  - `0x605F86..0x605FA6`: 呼出後 `0x605FA3 fild DWORD PTR [esp]`（int32 signed→float）。
  - `0x49306F..0x493087`: `0x493074 imul eax,ebx`、`0x493087 fadd` 系の価格計算。
  - `0x64FEBE..0x64FECC`: `imul edx,eax` の価格計算、`0x62EC76..0x62EC7F`: `imul eax,[ebx+0x10]`。
  これらは int32 を signed として扱う系統で、unsigned 専用の比較・除算経路は今回の走査では確認されない。`[確定(命令)]`
- ESM 実測: KEYM 464 件すべて DATA 8 B、Value は全件 0（non-zero 0 件）、Weight は 0.0..1.0。`[確定(データ)]`

### 3.3 判定

- **INGR / ALCH の ENIT Value（obj+0x78）と KEYM の DATA Value（TESValueForm+4）は、ローダでは raw 32-bit 保存（符号拡張なし）だが、消費側は signed int32 として扱う（`fild DWORD` / `jl` / `imul` / -1 sentinel）。→ 意味型は s32。`[確定(命令)]`**
- データは INGR/ALCH が全非負、KEYM が全 0 であり、データ相関だけでは符号を決められない（この点は #279 の従来記録どおり）。実装型を `uint32_t` から `int32_t` に変えるかは後続の実装判断（今回は read-only で app を変更しない）。`[確定(データ)]`

## 4. RACE SNAM（2 B）の意味と供給・消費経路

### 4.1 実測値と書込経路（確認）

- RACE 15/15 に SNAM 2 B。値（LE u16）: Sheogorath 0x2B98、GoldenSaint 0x4626、DarkSeducer 0x55DF、VampireRace 0x4477、Dremora 0x32BF、Argonian 0x3CDC、Nord 0x03B6、Breton 0x1D48、WoodElf 0x4A2E、Khajiit 0x5B54、DarkElf 0x5472、Orc 0x0974、HighElf 0x21E6、Redguard 0x61A9、Imperial 0x358E。`[確定(データ)]`
- 書込・複製経路（実命令で再確認）:
  - ctor `0x52B840` の `0x52B8D0 mov WORD PTR [ebp+0x2fc],bx`（bx=0）→ 0 初期化。
  - load `0x52D800` の `0x52DA69 cmp DWORD PTR [edi+0x254],0x2` / `0x52DA70 jb` / `0x52DA76 lea edx,[ebx+0x2fc]` / `0x52DA7F call 0x4510F0`（2 B 読み）。
  - save `0x52BF20` の `0x52C427 push 0x2` / `0x52C429 lea eax,[esi+0x2fc]` / `0x52C430 push 0x4D414E53`（"SNAM"） / `0x52C435 call 0x46AE40`（2 B 書き）。
  - copy `0x52C460` 末尾の `0x52C849 mov ax,WORD PTR [esi+0x2fc]` / `0x52C853 mov WORD PTR [edi+0x2fc],ax`。`[確定(命令)]`

### 4.2 読み手・分岐利用（全数走査）

- `.text` の `+0x2fc]` 変位命令 46 件を走査し、TESRace 文脈の読み手は以下：
  1. **NPC FNAM へのコピー（RACE SNAM の直接読み手）**  
     - `0x5232B9`（`FUN_00523220` 末尾付近、`0x52DED0` の BSFaceGenNiNode 生成直後）:
       ```asm
       523295: 8b 8e e8 00 00 00     mov    ecx,DWORD PTR [esi+0xe8]    ; NPC の RACE (RNAM)
       5232b9: 66 8b 91 fc 02 00 00  mov    dx,WORD PTR [ecx+0x2fc]     ; RACE SNAM
       5232c0: 66 89 96 e0 01 00 00  mov    WORD PTR [esi+0x1e0],dx     ; NPC FNAM へコピー
       ```
     - `0x525F4F`（`FUN_00525A70` 内、`0x52DED0` 直後）:
       ```asm
       525f45: 8b 83 e8 00 00 00     mov    eax,DWORD PTR [ebx+0xe8]    ; RACE
       525f4f: 0f b7 80 fc 02 00 00  movzx  eax,WORD PTR [eax+0x2fc]    ; RACE SNAM
       525f59: 66 89 83 e0 01 00 00  mov    WORD PTR [ebx+0x1e0],ax     ; NPC FNAM
       ```
       いずれも値への演算・分岐はなく、単なる 2 B コピー。`[確定(命令)]`
  2. **TESRace 仮想比較（等値判定）**  
     関数 `0x52C870` は TESRace main vtable `0xA548FC` の slot +0xB8（rdata `0xA549B4` の dword = `0x0052C870`、ポインタ 1 件のみ）。係数ブロック比較（`0x52CB9A call 0x551990` の戻り al）で：
     ```asm
     52cba2: 84 c0                 test   al,al
     52cba4: 74 1d                 je     0x52cbc3
     52cba6: 6a 00                 push   0x0
     52cba8: e8 d3 13 f5 ff        call   0x47df80              ; rand（引数 0）
     52cbb0: 66 89 87 fc 02 00 00  mov    WORD PTR [edi+0x2fc],ax ; this.SNAM = rand & 0xFFFF
     ...
     52cbc3: 66 8b 97 fc 02 00 00  mov    dx,WORD PTR [edi+0x2fc]
     52cbca: 66 3b 93 fc 02 00 00  cmp    dx,WORD PTR [ebx+0x2fc]
     52cbd4: 0f 95 c0              setne  al                     ; SNAM 不一致=true
     ```
     係数ブロック不一致時は this の SNAM を乱数下位 16 bit で更新して true を返し、一致時は SNAM の等値で差分を返す 16-bit 比較トークン。`[確定(命令)]`
  3. **FNAM 経由の NPC 比較（分岐利用）**  
     `0x522040`（TESNPC 比較）の `0x522174`:
     ```asm
     522174: 66 8b 83 e0 01 00 00  mov    ax,WORD PTR [ebx+0x1e0]   ; NPC FNAM
     52217b: 66 3b 87 e0 01 00 00  cmp    ax,WORD PTR [edi+0x1e0]
     522182: 74 09                 je     0x52218d
     522184: ...                   ; 不一致なら al=1（別個体）で返る
     ```
     NPC の FNAM（RACE SNAM のコピー）が不一致なら即「別」と判定する分岐に使われる。`[確定(命令)]`
- 静的到達性: `.text` 全バイトの `E8`/`E9 rel32` を走査して target=0x52C870 は **0 件**。`.rdata` 全体の dword ポインタも `0xA549B4`（vtable slot）の 1 件のみ。したがって通常の EXE 内コードから 0x52C870 を直接呼ぶ経路は無く、実運用で作用する読み手は FNAM コピー 2 箇所とその後の NPC 比較。`[確定(命令)]`
- 描画/数値消費の有無: RACE+0x2fc を形状・色・座標・倍率として演算する命令は見つからない（`+0x2fc]` の 46 件のうち他は別クラスのフィールドやスタック参照。例: `0x6ACD51` は `+0x2e8/+0x2ec/+0x2f4..+0x2fc` を持つ別オブジェクト）。`[確定(命令)]`

### 4.3 判定

- **RACE SNAM は「読み手 0 の負の結果」ではなく、RACE ロード／保存／複製と、FaceGen モデル生成直後の NPC FNAM への複製（2 箇所）・TESRace 仮想比較（等値、係数ブロック変更時は rand 下位 16 bit）・NPC FNAM 比較の早期不一致分岐に使われる 16-bit 等値スタンプである。形状・色・テクスチャ等の数値としては読まれない。`[確定(命令)]`**
- フィールドの公式名・高水準の設計意図（例: FaceGen 係数ブロックのバージョンスタンプ）は文字列・外部仕様からの裏付けが無く、`[部分確定]`（設計意図の推定は `[推定]`）。ただし読み手のアドレス・命令列・分岐はすべて命令で確定。`[確定(命令)]`

## 5. 影響・後続（今回は未編集）

- `docs/evidence/esm_diff/LIGH.md` と `INDEX.md` の「LIGH 24 B 末尾は [推測]（UESP 既定 1/90）」および `app/src/main/cpp/assets/esm_reader.h` の `LightData` 24 B 実装（@16 value / @20 weight）は、本結果では xEdit 解釈（@16 Falloff / @20 FOV、0→1.0/90.0）が正。実装変更は別タスク（今回の禁止事項により app/ は触らない）。なお 0x000CA213 など既存 24 B 561 件は末尾 0 のため、現行実装の数値出力は偶然一致している。
- `esm_reader.h` の `ClassData.flags` u8 は consumer の実効型と一致（変更不要）。`IngredientData/AlchemyData/KeyData.value` の `uint32_t` はレイアウト互換だが、signed 扱いが必要（将来の負値・価格計算）。`RaceData.snam` raw uint16_t は保持のみで既存どおり。
- 実データ検証コマンド（再現）:
  ```text
  python3 /tmp/opencode/v1028_probe.py
  python3 /tmp/opencode/v1028_ligh_sim.py
  ```
  - `v1028_probe.py` の主要出力: `LIGH count 1625 sizes {32:1064,24:561}`、`24B tail ... (0.0,0.0): 561`、`32B falloff min/max/nonzero: 1.401298e-45 4.0 1064`、`32B fov min/max/nonzero: 1.0 100.0 1064 (fov==90 1015)`、`CLAS 111 flags_u32 {0:84,1:21,2:6} flags bytes (x,0,0,0)`、`INGR 173 val 0..300 flags{0:6,1:121,3:46}`、`ALCH 253 val 0..1055 flags{0:227,1:8,3:18}`、`KEYM 464 val 0..0 weight 0.0..1.0`、RACE 15 SNAM 全 2 B。
  - `v1028_ligh_sim.py` の主要出力: `default fov const @0xa430cc = 90.0`、`0x000948E5 loader -> falloff=0.600000 fov=100.000000 value=0 weight=0.000000`、`0x000CA213 loader -> falloff=1.000000 fov=90.000000 value=0 weight=0.000000`、`0x0007FF56 loader -> falloff=1.000000 fov=90.000000 value=0 weight=0.000000`、`counts {24:561,32:1064} 24B defaulted {24:561} 24B tail nonzero 0 32B falloff/fov zero 0 32B value/weight nonzero 0`。
- 残る未確定（本 4 点の範囲外）: なし（4 点はいずれも命令で一意に確定）。SNAM の高水準名のみ `[部分確定]`。

## 6. 参照

- `docs/evidence/esm_diff/LIGH.md`、`docs/evidence/esm_diff/CLAS.md`、`docs/evidence/esm_diff/INGR.md`、`docs/evidence/esm_diff/ALCH.md`、`docs/evidence/esm_diff/KEYM.md`、`docs/evidence/esm_diff/RACE.md`、`docs/evidence/esm_diff/INDEX.md`（#279 判別不能の背景）。
- `tmp/re/v1002_facegen_remaining.md`、`tmp/re/v1004_facegen_residual_ab.md`（SNAM の書込経路と FNAM 同期の既存整理）。
- `tmp/re/v261_clas_service_flags.md`（CLAS ReadRecord / accessor の既存整理）。
- PE: `/mnt/d/re/Oblivion.exe` raw bytes（const `0xA430CC` = `00 00 b4 42`）。
