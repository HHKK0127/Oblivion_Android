id: v907
title: v907 — BookIMG クワッドの画面方向（+z が上か下か）
claim: 先行: tmp/re/v906_img_run_y.md（結論は一致。矛盾は無い。本稿は v906 が未確定にした
status: hypothesis
kind: 推測
targets: 0x575000, 0xb3f9b0, 0x401f00, 0x576d63, 0x128, 0x576ab0, 0xFAC, 0x4028d0, 0x573f10, 0x591600, 0xb3f9a8, 0x386
evidence: 本文参照
created: 2026-12-15
split: none
claims:
  - {target: -, status: hypothesis, text: "対象: `/mnt/d/re/Oblivion.exe`（VA は image base 0x400000 込み）、`/mnt/d/re/objdump_text.txt`、"}
  - {target: -, status: hypothesis, text: "`0xb3f9b0` の供給元と、0x575000 の esp 会計・UV 代入順を命令で詰めたもの）。"}
  - {target: -, status: hypothesis, text: "### 1. 呼び出し元 0x576d63 のスタックと 0x575000 の引数"}
  - {target: -, status: hypothesis, text: "0x576ab0 の esp（576c97 時点）を `S` とする。0x576cf8〜0x576d63:"}
  - {target: -, status: hypothesis, text: "576d0e: 03 46 28 add eax,DWORD PTR [esi+0x28] ; eax = run+0x2c + run+0x28 = H'"}
  - {target: -, status: hypothesis, text: "576d13: 50 push eax ; S-0x04 = H'"}
  - {target: -, status: hypothesis, text: "576d1f: 50 push eax ; S-0x08 = W (eax=[esi+0x24])"}
  - {target: -, status: hypothesis, text: "576d20: 83 ec 0c sub esp,0xc ; S-0x14..S-0x09 = vec 12B"}
  - {target: -, status: hypothesis, text: "576d2a: 89 48 04 mov [eax+0x4],ecx ; vec.y = [esp+0x24] = 0"}
  - {target: -, status: hypothesis, text: "576d44: 89 50 08 mov [eax+0x8],edx ; vec.z = ebx (z カーソル)"}
  - {target: -, status: hypothesis, text: "576d25: 83 ec 08 sub esp,0x8 ; S-0x1c..S-0x15 = path 8B 構造"}
  - {target: -, status: hypothesis, text: "576d47: e8 84 bb e8 ff call 0x4028d0 ; ret 8 (0x4028d0 は ret 8 で終わる)"}
  - {target: -, status: hypothesis, text: "576d63: e8 98 e2 ff ff call 0x575000"}
  - {target: -, status: hypothesis, text: "`0x575000` の入口 esp を `E` とすると、`E = S - 0x20`（0x576d63 の call が戻りアドレスを積む）。"}
  - {target: -, status: hypothesis, text: "E+0x04 arg1 = path のデータ ptr (S-0x1c)"}
  - {target: -, status: hypothesis, text: "E+0x08 arg2 = path の長さ/flag (S-0x18)"}
  - {target: -, status: hypothesis, text: "E+0x0c arg3 = vec.x = x + runX (S-0x14)"}
  - {target: -, status: hypothesis, text: "E+0x10 arg4 = vec.y = 0（depth） (S-0x10)"}
  - {target: -, status: hypothesis, text: "E+0x14 arg5 = vec.z = ebx（z カーソル）(S-0x0c)"}
  - {target: -, status: hypothesis, text: "E+0x18 arg6 = W（run+0x24） (S-0x08)"}
  - {target: -, status: hypothesis, text: "E+0x1c arg7 = H'（run+0x2c+run+0x28） (S-0x04)"}
  - {target: -, status: hypothesis, text: "裏付け: `0x5755c6: c2 1c 00 ret 0x1c`（7 個の dword 引数 = 0x1c B を自分で捨てる）。"}
  - {target: -, status: hypothesis, text: "arg1/arg2 は 0x575258 で `[esp+0x48]` を文字列 ptr、0x57524d で `[esp+0x4c]` の word を長さとして読む。"}
  - {target: -, status: hypothesis, text: "### 2. 0x575000 の esp 会計と [esp+0x48..0x64] の対応"}
  - {target: -, status: hypothesis, text: "575000: push -1 E-0x04"}
  - {target: -, status: hypothesis, text: "575002: push 0x9be301 E-0x08"}
  - {target: -, status: hypothesis, text: "57500d: push eax(fs:0) E-0x0c"}
  - {target: -, status: hypothesis, text: "57500e: sub esp,0x24 E-0x30"}
  - {target: -, status: hypothesis, text: "575011..014: push ebx,ebp,esi,edi E-0x40"}
  - {target: -, status: hypothesis, text: "57501c: push eax(cookie) E-0x44"}
  - {target: -, status: hypothesis, text: "575027: push 0x30 / call 0x401f00 ; E-0x48（cdecl: 0x401f11 ret）"}
  - {target: -, status: hypothesis, text: "575036: push 0x30 / call 0x401f00 ; E-0x4c"}
  - {target: -, status: hypothesis, text: "57503f: push 0x20 / call 0x401f00 ; E-0x50"}
  - {target: -, status: hypothesis, text: "575048: push 0x40 / call 0x401f00 ; E-0x54"}
  - {target: -, status: hypothesis, text: "575053: add esp,0x10 E-0x44"}
  - {target: -, status: hypothesis, text: "575063..06d: 4 push / call 0x401080 ; 0x4010af ret 0x10 で回収 → E-0x44"}
  - {target: -, status: hypothesis, text: "575076: push 0xc / call 0x401f00 ; E-0x48（この push はまだ残る）"}
  - {target: -, status: hypothesis, text: "よって 575082 時点の esp = `E - 0x48`、5750a5 の `add esp,4` 以降は esp = `E - 0x44`。"}
  - {target: -, status: hypothesis, text: "575082 時点 (esp=E-0x48):"}
  - {target: -, status: hypothesis, text: "[esp+0x54] = E+0x0c = arg3 = vec.x (575082 fld)"}
  - {target: -, status: hypothesis, text: "[esp+0x58] = E+0x10 = arg4 = vec.y (57508c fld)"}
  - {target: -, status: hypothesis, text: "[esp+0x5c] = E+0x14 = arg5 = vec.z (5750f1 fild; 下記の esp 復元後の参照)"}
  - {target: -, status: hypothesis, text: "[esp+0x60] = E+0x18 = arg6 = W (同上)"}
  - {target: -, status: hypothesis, text: "[esp+0x64] = E+0x1c = arg7 = H' (57509c fild)"}
  - {target: -, status: hypothesis, text: "5750a5 add esp,4 後 (esp=E-0x44):"}
  - {target: -, status: hypothesis, text: "[esp+0x48] = E+0x04 = arg1 (path ptr)"}
  - {target: -, status: hypothesis, text: "[esp+0x4c] = E+0x08 = arg2 (path len/flag)"}
  - {target: -, status: hypothesis, text: "[esp+0x50] = E+0x0c = arg3 (x) ; 後で作業用に再利用"}
  - {target: -, status: hypothesis, text: "[esp+0x54] = E+0x10 = arg4 (y) ; 同上"}
  - {target: -, status: hypothesis, text: "[esp+0x58] = E+0x14 = arg5 (z) (5750b0 fld)"}
  - {target: -, status: hypothesis, text: "[esp+0x5c] = E+0x18 = arg6 (W) (5750f1 fild)"}
  - {target: -, status: hypothesis, text: "[esp+0x60] = E+0x1c = arg7 (H') ; 575245 以降は 0/tex ポインタで上書き"}
  - {target: -, status: hypothesis, text: "引数スロット `[esp+0x50..0x60]` は 5750cf 以降、局所作業スロットとしても再利用される"}
  - {target: -, status: hypothesis, text: "（例: 575245 `mov [esp+0x60],0`、575301 `mov [esp+0x7c],eax` 後に texture ptr を保持）。"}
  - {target: -, status: hypothesis, text: "### 3. 0x575000 の 4 頂点（[edi+0..0x2c]、各 3 float）"}
  - {target: -, status: hypothesis, text: "割当: 575027→edi(0x30)=位置、575036→ebp(0x30)=法線、57503f→ebx(0x20)=UV、575048→esi(0x40)=色。"}
  - {target: -, status: hypothesis, text: "5750ba fstp [esp+0x60] ; z+H"}
  - {target: -, status: hypothesis, text: "5750e9 fst [esp+0x58] ; z"}
  - {target: -, status: hypothesis, text: "5750f5 mov [edi+0x14],edx ; v1.z = z"}
  - {target: -, status: hypothesis, text: "575112 mov [edi+0x18],eax ; v2.x = x+W"}
  - {target: -, status: hypothesis, text: "57511f mov [edi+0x1c],edx ; v2.y = y"}
  - {target: -, status: hypothesis, text: "57512a mov [edi+0x20],eax ; v2.z = z+H"}
  - {target: -, status: hypothesis, text: "575137 mov [edi+0x24],edx ; v3.x = x+W"}
  - {target: -, status: hypothesis, text: "575142 mov [edi+0x28],eax ; v3.y = y"}
  - {target: -, status: hypothesis, text: "57514f mov [edi+0x2c],edx ; v3.z = z"}
  - {target: -, status: hypothesis, text: "0x575082〜0x575150 に `fsub` / `fchs` は 0 件（`fld/fst/fstp/fadd/faddp/fxch/fild` のみ）。"}
  - {target: -, status: hypothesis, text: "v0 = (x, y, z+H) [edi+0x00..0x08]"}
  - {target: -, status: hypothesis, text: "v1 = (x, y, z) [edi+0x0c..0x14]"}
  - {target: -, status: hypothesis, text: "v2 = (x+W, y, z+H) [edi+0x18..0x20]"}
  - {target: -, status: hypothesis, text: "v3 = (x+W, y, z) [edi+0x24..0x2c]"}
  - {target: -, status: hypothesis, text: "ここで第 2 成分 y は呼び出し元の `[esp+0x24]` = `0.0`（`576c4e fst [esp+0x24]`、st0 は 576bc1 の `fldz` 由来）で"}
  - {target: -, status: hypothesis, text: "`H' = [run+0x2c] + [run+0x28]`。BookIMG の run+0x2c は spec で 0（0x5783a8 / 0x5770f6）なので `H' = HEIGHT`。"}
  - {target: -, status: hypothesis, text: "### 4. UV 配列（[ebx] 側、0x57533d..0x57545b）の頂点対応"}
  - {target: -, status: hypothesis, text: "テクスチャ読込後、57533d 以降で実際の値に上書きされる。`[esp+0x14]` は 5751f5 `fld1` → 57529e"}
  - {target: -, status: hypothesis, text: "`fstp [esp+0x14]` で 1.0。`[esp+0x24]` は 5750a8 の H の double、`[esp+0x2c]` は 5750f8 の W の double。"}
  - {target: -, status: hypothesis, text: "575358..57539e: H*1.0 -> call [tex+0x50] -> H/texH ; UV[1] = (0, H/texH)"}
  - {target: -, status: hypothesis, text: "mov [ebx+8],0 / mov [ebx+0xc],H/texH"}
  - {target: -, status: hypothesis, text: "5753a1..5753e7: W*1.0 -> call [tex+0x4c] -> W/texW ; UV[2] = (W/texW, 0)"}
  - {target: -, status: hypothesis, text: "mov [ebx+0x10],W/texW / mov [ebx+0x14],0"}
  - {target: -, status: hypothesis, text: "5753ea..57545b: UV[3] = (W/texW, H/texH) ; [ebx+0x18],[ebx+0x1c]"}
  - {target: -, status: hypothesis, text: "`+0x50` がテクスチャ高、`+0x4c` がテクスチャ幅（v755 §3: 0x58F09C が `[edx+0x4c]`=幅、0x58F0CC 系が `[edx+0x50]`=高）。"}
  - {target: -, status: hypothesis, text: "0x576ab0 の先頭（576bbc〜576bdc）:"}
  - {target: -, status: hypothesis, text: "576bbc: a1 a8 f9 b3 00 mov eax,ds:0xb3f9a8"}
  - {target: -, status: hypothesis, text: "576bc3: 8b 0d ac f9 b3 00 mov ecx,ds:0xb3f9ac"}
  - {target: -, status: hypothesis, text: "576bc9: 8b 15 b0 f9 b3 00 mov edx,ds:0xb3f9b0"}
  - {target: -, status: hypothesis, text: "576bcf: 89 44 24 20 mov [esp+0x20],eax ; x 初期"}
  - {target: -, status: hypothesis, text: "576bd8: 89 4c 24 24 mov [esp+0x24],ecx ; y 初期"}
  - {target: -, status: hypothesis, text: "576bdc: 89 54 24 28 mov [esp+0x28],edx ; z 初期 = ds:0xb3f9b0"}
  - {target: -, status: hypothesis, text: "- `[esp+0x28]` の初期値は `ds:0xb3f9b0`（共有 transform 3-float `0xb3f9a8/9ac/9b0` の z）。"}
  - {target: -, status: hypothesis, text: "同 3-float は NiTransform の identity 初期化 `0x718a50` でも translate x/y/z として読まれる（v738）。"}
  - {target: -, status: hypothesis, text: "ロード時は `.data` raw 範囲外（RVA 0x73f9a8 > raw 終端）の BSS なので 0 埋め（v738）。"}
  - {target: -, status: hypothesis, text: "0x578c10 / 0x578c80 から 0x576ab0 を呼ぶ間にこの値を書き換える命令は無い。"}
  - {target: -, status: hypothesis, text: "- ループ内で x と y は 0 にリセットされる（576bff `fst [esp+0x20]`、576c4e `fst [esp+0x24]`、いずれも st0=0）。"}
  - {target: -, status: hypothesis, text: "z は 576c55 `fld [esp+0x28]` → 576c62 `fisub [esp+0x1c]` → 576c66 `fstp [esp+0x28]` で"}
  - {target: -, status: hypothesis, text: "行ごとに `line+0x20 + line+0x18` を**減算**する。その値が 576c70 `mov ebx,[esp+0x28]` → 画像 576d11"}
  - {target: -, status: hypothesis, text: "`mov edx,ebx` → vec.z、テキスト 576cea `mov [esp+0x48],ebx` → pos.z に入る。"}
  - {target: -, status: hypothesis, text: "### 6. グリフ 0x573f10 の z 式と実データ照合"}
  - {target: -, status: hypothesis, text: "0x573f10 の引数: arg1(ecx) = グリフレコード（font+0x38 の先頭 + 0x128 + char*0x38）、"}
  - {target: -, status: hypothesis, text: "arg4(edx) = pos `{x, y, z}`（576ccb `lea edi,[esp+0x30]`、576cf8 呼び出し側で pos.y=0・pos.z=ebx）。"}
  - {target: -, status: hypothesis, text: "573f14: fld [ecx+0x2c] ; 573f1b fadd [edx] ; 573f2b fstp [edx] ; pos.x += g2c(左ベアリング)"}
  - {target: -, status: hypothesis, text: "573f6a: fld [ecx+0x34] ; 573f6e fadd [edx+8] ; 573f7a fstp [esp+0x14] ; v0.z = z + g34"}
  - {target: -, status: hypothesis, text: "573fb0: fld [ecx+0x34] ; 573fb3 fadd [edx+8] ; 573fb6 fsub [ecx+0x28] ; v1.z = z + g34 - g28"}
  - {target: -, status: hypothesis, text: "573fe2: fld [ecx+0x34] ; 573fe5 fadd [edx+8] ; ... ; v2.z = z + g34"}
  - {target: -, status: hypothesis, text: "574011: fld [ecx+0x34] ; 574014 fadd [edx+8] ; 574017 fsub [ecx+0x28] ; v3.z = z + g34 - g28"}
  - {target: -, status: hypothesis, text: "`[edx+0x8]` は pos.z = 行の z カーソル（ベースライン）。実 `.fnt`（`kingthings_regular.fnt`、ヘッダ 0x128、"}
  - {target: -, status: hypothesis, text: "実ファイル長 14632 = 296 + 256×56、エンジン 0x576cdd は `+0x128`（=296）と `char*0x38`、"}
  - {target: -, status: hypothesis, text: "- menu の `<image>` タグ = type 0x386 = **TileImage**（vtable 0xA69110、v273）。"}
  - {target: -, status: hypothesis, text: "render は **0x591600**（vtable+2、v723）、更新/UV は **FUN_0058E870**。"}
  - {target: -, status: hypothesis, text: "`0x575000` の xref は 0x576d63 の 1 件のみ（再確認済み）なので、**TileImage は 0x575000 を通らない別関数**。"}
  - {target: -, status: hypothesis, text: "- TileImage の y（0xFAC）は描画時に `fchs` で負にして z に入れる:"}
  - {target: -, status: hypothesis, text: "5923d8: push 0xfac ; call 0x588bd0（GetFloat y）"}
  - {target: -, status: hypothesis, text: "5923eb: fstp [esp+0x4c] ; ← 後に TileText の +0x5c へ（59276f mov [edi+0x5c],eax）"}
  - {target: -, status: hypothesis, text: "TileText/TileImage 共通で画面縦は node の +0x5c(z) であり、XML y は **-z** として入る（v738/v785）。"}
  - {target: -, status: hypothesis, text: "- TileImage の高さ（0xFCA）は 58ee8b で取得し `[esp+0x24]` へ。58eeec..58ef06 で `fchs` して `-h` を作り、"}
  - {target: -, status: hypothesis, text: "頂点バッファ `[[tile+0xb4]+0x1c]` の 12 float に `v0=(0,0,0), v1=(0,0,-h), v2=(w,0,0), v3=(w,0,-h)`"}
  - {target: -, status: hypothesis, text: "**BookIMG（0x575000）は z カーソル位置から +z 側（z .. z+H）へ伸び、+z が画面の上なので、"}
  - {target: -, status: hypothesis, text: "- 同じ座標系の TileText: 5923d8..5923eb が trait y(0xFAC) を `fchs` して node z(+0x5c) に入れる。"}
  - {target: -, status: hypothesis, text: "- menu `<image>` は別関数（TileImage 0x591600 / 0x58E870）で、z を 0→-h に減らして**下**へ伸ばす。"}
  - {target: -, status: hypothesis, text: "0x575000 とは共有でなく、向きも z 符号が逆（BookIMG は z→z+H で上、TileImage は 0→-h で下）。"}
  - {target: -, status: hypothesis, text: "- 実行時 `ds:0xb3f9b0` の書き手。絶対アドレスストアは静的 0 件。decompiled 802451-802453 の"}
  - {target: -, status: hypothesis, text: "- 画像だけの行の行ステップ（line+0x18=0 / line+0x20=(n-1)*35、v904 追記5 の読み）で"}
  - {target: -, status: hypothesis, text: "- `0x575000` が描くメッシュのノード変換（font renderer 経由）に追加の反転が無いことは"}
  - {target: -, status: hypothesis, text: "3. `0xb3f9b0` の実行時書き手（共有 transform）を必要なら別件で追う（本質問の判定には不要）。"}
値表: claims.tsv#46149-46271, targets.tsv

# v907 — BookIMG クワッドの画面方向（+z が上か下か）

対象: `/mnt/d/re/Oblivion.exe`（VA は image base 0x400000 込み）、`/mnt/d/re/objdump_text.txt`、
`docs/Oblivion_decompiled.c`、`app/src/main/assets/fonts/kingthings_regular.fnt`。
先行: `tmp/re/v906_img_run_y.md`（結論は一致。矛盾は無い。本稿は v906 が未確定にした
`0xb3f9b0` の供給元と、0x575000 の esp 会計・UV 代入順を命令で詰めたもの）。

---

## 質問

BookIMG（画像ラン）のクワッドは画面のどちら向きに伸びるか（下向き `[y0, y0+H]` / 上向き `[y0-H, y0]`）と、
その根拠。決めるのは「+z が画面の上か下か」と「y0（z カーソル）がテキスト領域の上端起点か下端起点か」。

---

## 事実

### 1. 呼び出し元 0x576d63 のスタックと 0x575000 の引数

0x576ab0 の esp（576c97 時点）を `S` とする。0x576cf8〜0x576d63:

```text
576d0e: 03 46 28        add  eax,DWORD PTR [esi+0x28]  ; eax = run+0x2c + run+0x28 = H'
576d13: 50              push eax                   ; S-0x04 = H'
576d1f: 50              push eax                   ; S-0x08 = W (eax=[esi+0x24])
576d20: 83 ec 0c        sub  esp,0xc               ; S-0x14..S-0x09 = vec 12B
576d28: 89 38           mov  [eax],edi             ; vec.x = x + runX
576d2a: 89 48 04        mov  [eax+0x4],ecx         ; vec.y = [esp+0x24] = 0
576d44: 89 50 08        mov  [eax+0x8],edx         ; vec.z = ebx (z カーソル)
576d25: 83 ec 08        sub  esp,0x8               ; S-0x1c..S-0x15 = path 8B 構造
576d47: e8 84 bb e8 ff  call 0x4028d0              ; ret 8 (0x4028d0 は ret 8 で終わる)
576d63: e8 98 e2 ff ff  call 0x575000
```

`0x575000` の入口 esp を `E` とすると、`E = S - 0x20`（0x576d63 の call が戻りアドレスを積む）。
したがって引数は:

```text
E+0x04 arg1 = path のデータ ptr        (S-0x1c)
E+0x08 arg2 = path の長さ/flag         (S-0x18)
E+0x0c arg3 = vec.x = x + runX         (S-0x14)
E+0x10 arg4 = vec.y = 0（depth）       (S-0x10)
E+0x14 arg5 = vec.z = ebx（z カーソル）(S-0x0c)
E+0x18 arg6 = W（run+0x24）            (S-0x08)
E+0x1c arg7 = H'（run+0x2c+run+0x28） (S-0x04)
```

裏付け: `0x5755c6: c2 1c 00 ret 0x1c`（7 個の dword 引数 = 0x1c B を自分で捨てる）。
arg1/arg2 は 0x575258 で `[esp+0x48]` を文字列 ptr、0x57524d で `[esp+0x4c]` の word を長さとして読む。

### 2. 0x575000 の esp 会計と [esp+0x48..0x64] の対応

```text
575000: push -1            E-0x04
575002: push 0x9be301      E-0x08
57500d: push eax(fs:0)     E-0x0c
57500e: sub esp,0x24       E-0x30
575011..014: push ebx,ebp,esi,edi   E-0x40
57501c: push eax(cookie)   E-0x44
575027: push 0x30 / call 0x401f00   ; E-0x48（cdecl: 0x401f11 ret）
575036: push 0x30 / call 0x401f00   ; E-0x4c
57503f: push 0x20 / call 0x401f00   ; E-0x50
575048: push 0x40 / call 0x401f00   ; E-0x54
575053: add esp,0x10       E-0x44
575063..06d: 4 push / call 0x401080 ; 0x4010af ret 0x10 で回収 → E-0x44
575076: push 0xc / call 0x401f00    ; E-0x48（この push はまだ残る）
```

よって 575082 時点の esp = `E - 0x48`、5750a5 の `add esp,4` 以降は esp = `E - 0x44`。

```text
575082 時点 (esp=E-0x48):
  [esp+0x54] = E+0x0c = arg3 = vec.x    (575082 fld)
  [esp+0x58] = E+0x10 = arg4 = vec.y    (57508c fld)
  [esp+0x5c] = E+0x14 = arg5 = vec.z    (5750f1 fild; 下記の esp 復元後の参照)
  [esp+0x60] = E+0x18 = arg6 = W        (同上)
  [esp+0x64] = E+0x1c = arg7 = H'       (57509c fild)

5750a5 add esp,4 後 (esp=E-0x44):
  [esp+0x48] = E+0x04 = arg1 (path ptr)
  [esp+0x4c] = E+0x08 = arg2 (path len/flag)
  [esp+0x50] = E+0x0c = arg3 (x)        ; 後で作業用に再利用
  [esp+0x54] = E+0x10 = arg4 (y)        ; 同上
  [esp+0x58] = E+0x14 = arg5 (z)        (5750b0 fld)
  [esp+0x5c] = E+0x18 = arg6 (W)        (5750f1 fild)
  [esp+0x60] = E+0x1c = arg7 (H')       ; 575245 以降は 0/tex ポインタで上書き
```

引数スロット `[esp+0x50..0x60]` は 5750cf 以降、局所作業スロットとしても再利用される
（例: 575245 `mov [esp+0x60],0`、575301 `mov [esp+0x7c],eax` 後に texture ptr を保持）。
引数の読み出しは上書き前に行われている。

### 3. 0x575000 の 4 頂点（[edi+0..0x2c]、各 3 float）

割当: 575027→edi(0x30)=位置、575036→ebp(0x30)=法線、57503f→ebx(0x20)=UV、575048→esi(0x40)=色。
FPU 追跡（x=`arg3`, y=`arg4`=0, z=`arg5`, W=`arg6`, H=`arg7`）:

```text
575082 fld  arg3(x)    / 57508c fld arg4(y) / 57509c fild arg7(H)
5750a0 mov  [edi],eax      ; v0.x = x
5750a2 mov  [edi+4],edx    ; v0.y = y
5750b0 fld  arg5(z) / 5750b4 fld st0 / 5750b6 faddp st(2),st   ; z + H
5750ba fstp [esp+0x60]     ; z+H
5750cc mov  [edi+8],eax    ; v0.z = z+H
5750e9 fst  [esp+0x58]     ; z
5750f5 mov  [edi+0x14],edx ; v1.z = z
5750fc faddp st(3),st      ; x + W
575112 mov  [edi+0x18],eax ; v2.x = x+W
57511f mov  [edi+0x1c],edx ; v2.y = y
57512a mov  [edi+0x20],eax ; v2.z = z+H
575137 mov  [edi+0x24],edx ; v3.x = x+W
575142 mov  [edi+0x28],eax ; v3.y = y
57514f mov  [edi+0x2c],edx ; v3.z = z
```

0x575082〜0x575150 に `fsub` / `fchs` は 0 件（`fld/fst/fstp/fadd/faddp/fxch/fild` のみ）。
結果:

```text
v0 = (x,   y, z+H)   [edi+0x00..0x08]
v1 = (x,   y, z)     [edi+0x0c..0x14]
v2 = (x+W, y, z+H)   [edi+0x18..0x20]
v3 = (x+W, y, z)     [edi+0x24..0x2c]
```

ここで第 2 成分 y は呼び出し元の `[esp+0x24]` = `0.0`（`576c4e fst [esp+0x24]`、st0 は 576bc1 の `fldz` 由来）で
depth 軸。画面縦は第 3 成分 z（v721 の座標系節: UI 平面 x-z、y=depth）。
`H' = [run+0x2c] + [run+0x28]`。BookIMG の run+0x2c は spec で 0（0x5783a8 / 0x5770f6）なので `H' = HEIGHT`。

逆コンパイルも一致（`docs/Oblivion_decompiled.c:277896-277907`: `pfVar5[2]=param_5+H`, `pfVar5[5]=param_5`,
`pfVar5[6]=W+param_3`, `pfVar5[8]=param_5+H`, `pfVar5[9]=W+param_3`, `pfVar5[11]=param_5`）。

### 4. UV 配列（[ebx] 側、0x57533d..0x57545b）の頂点対応

初期化（テクスチャ読込前の既定値、5751f5〜575242）は
`(0,0) (0,1) (1,0) (1,1)`（ebx+0,4 / +8,c / +10,14 / +18,1c）。
テクスチャ読込後、57533d 以降で実際の値に上書きされる。`[esp+0x14]` は 5751f5 `fld1` → 57529e
`fstp [esp+0x14]` で 1.0。`[esp+0x24]` は 5750a8 の H の double、`[esp+0x2c]` は 5750f8 の W の double。

```text
57533d..575355: UV[0] = (0, 0)                          ; [ebx],[ebx+4]
575358..57539e: H*1.0 -> call [tex+0x50] -> H/texH      ; UV[1] = (0, H/texH)
                 mov [ebx+8],0 / mov [ebx+0xc],H/texH
5753a1..5753e7: W*1.0 -> call [tex+0x4c] -> W/texW      ; UV[2] = (W/texW, 0)
                 mov [ebx+0x10],W/texW / mov [ebx+0x14],0
5753ea..57545b: UV[3] = (W/texW, H/texH)                ; [ebx+0x18],[ebx+0x1c]
```

`+0x50` がテクスチャ高、`+0x4c` がテクスチャ幅（v755 §3: 0x58F09C が `[edx+0x4c]`=幅、0x58F0CC 系が `[edx+0x50]`=高）。
頂点対応:

```text
v0 (z+H) : (0, 0)
v1 (z)   : (0, V)   V = H / texH
v2 (z+H) : (U, 0)   U = W / texW
v3 (z)   : (U, V)
```

**v=0 は z+H 側**（v0, v2）、v=V は z 側（v1, v3）。同様に u=0 は x 側、u=U は x+W 側。
D3D の UV は v=0 が画像上端（v905 の crop も cropy=0 が上端）。したがって **z+H 側が画像の上端**。

### 5. z カーソル初期値 y0 の供給元と符号

0x576ab0 の先頭（576bbc〜576bdc）:

```text
576bbc: a1 a8 f9 b3 00   mov eax,ds:0xb3f9a8
576bc1: d9 ee            fldz
576bc3: 8b 0d ac f9 b3 00 mov ecx,ds:0xb3f9ac
576bc9: 8b 15 b0 f9 b3 00 mov edx,ds:0xb3f9b0
576bcf: 89 44 24 20      mov [esp+0x20],eax   ; x 初期
576bd8: 89 4c 24 24      mov [esp+0x24],ecx   ; y 初期
576bdc: 89 54 24 28      mov [esp+0x28],edx   ; z 初期 = ds:0xb3f9b0
```

- `[esp+0x28]` の初期値は `ds:0xb3f9b0`（共有 transform 3-float `0xb3f9a8/9ac/9b0` の z）。
  同 3-float は NiTransform の identity 初期化 `0x718a50` でも translate x/y/z として読まれる（v738）。
  ロード時は `.data` raw 範囲外（RVA 0x73f9a8 > raw 終端）の BSS なので 0 埋め（v738）。
  0x578c10 / 0x578c80 から 0x576ab0 を呼ぶ間にこの値を書き換える命令は無い。
  実行時の書き手は静的ストア 0 件（絶対アドレスへの `mov`/`fstp` 検索で 0 件）。decompiled の
  `FUN_00895190`（802451-802453）に代入形があるが、同関数の実命令に絶対アドレスストアは無い
  （ポインタ経由か未確認。ここは方向判定に不要）。
- ループ内で x と y は 0 にリセットされる（576bff `fst [esp+0x20]`、576c4e `fst [esp+0x24]`、いずれも st0=0）。
  z は 576c55 `fld [esp+0x28]` → 576c62 `fisub [esp+0x1c]` → 576c66 `fstp [esp+0x28]` で
  行ごとに `line+0x20 + line+0x18` を**減算**する。その値が 576c70 `mov ebx,[esp+0x28]` → 画像 576d11
  `mov edx,ebx` → vec.z、テキスト 576cea `mov [esp+0x48],ebx` → pos.z に入る。
- テキスト行は上から下へ進む（wrapline の順、book ページ送り）。行送りは z を減らすので、
  **z の減少 = 画面 y の増加（下）**、つまり **+z = 画面の上**。
- y0（初期 z0）は行送りで下へ減っていく前の**上端側の基準**（上端起点）。下端起点ではない。

### 6. グリフ 0x573f10 の z 式と実データ照合

0x573f10 の引数: arg1(ecx) = グリフレコード（font+0x38 の先頭 + 0x128 + char*0x38）、
arg4(edx) = pos `{x, y, z}`（576ccb `lea edi,[esp+0x30]`、576cf8 呼び出し側で pos.y=0・pos.z=ebx）。

```text
573f14: fld [ecx+0x2c] ; 573f1b fadd [edx] ; 573f2b fstp [edx]  ; pos.x += g2c(左ベアリング)
573f6a: fld [ecx+0x34] ; 573f6e fadd [edx+8] ; 573f7a fstp [esp+0x14] ; v0.z = z + g34
573fb0: fld [ecx+0x34] ; 573fb3 fadd [edx+8] ; 573fb6 fsub [ecx+0x28] ; v1.z = z + g34 - g28
573fe2: fld [ecx+0x34] ; 573fe5 fadd [edx+8] ; ...              ; v2.z = z + g34
574011: fld [ecx+0x34] ; 574014 fadd [edx+8] ; 574017 fsub [ecx+0x28] ; v3.z = z + g34 - g28
```

`[edx+0x8]` は pos.z = 行の z カーソル（ベースライン）。実 `.fnt`（`kingthings_regular.fnt`、ヘッダ 0x128、
レコード 56 B、char 65='A'）で g24=27 (幅), g28=27 (高さ), g2c=0, g34=21（ベースライン上の上端）:
'A' は `[z-6, z+21]`、'g'(103) は g28=25, g34=14 → `[z-11, z+14]`、'_'(95) は g28=6, g34=1 → `[z-5, z+1]`。
つまり g34 は**グリフ上端のベースライン上オフセット**、g28 は**グリフ高さ**、`g34-g28` は負の下げ幅（descent）。
インクは z より上に伸びる → z はベースライン、**+z が上**。UV 節（v=0 が z+H 側 = 画像上端）とも矛盾しない。

（注: `docs/RE_FONT_REPORT.md` §4 は「グリフ開始 344」「レコード=ASCII-1」と書くが、
実ファイル長 14632 = 296 + 256×56、エンジン 0x576cdd は `+0x128`（=296）と `char*0x38`、
v882 §F7 も offset 296 / cp=32 が f[12]=11 と実測。文書側が古い/誤り。）

### 7. menu の `<image>`（TileImage）の経路と y 表現

- menu の `<image>` タグ = type 0x386 = **TileImage**（vtable 0xA69110、v273）。
  render は **0x591600**（vtable+2、v723）、更新/UV は **FUN_0058E870**。
  `0x575000` の xref は 0x576d63 の 1 件のみ（再確認済み）なので、**TileImage は 0x575000 を通らない別関数**。
- TileImage の y（0xFAC）は描画時に `fchs` で負にして z に入れる:

```text
5923d8: push 0xfac ; call 0x588bd0（GetFloat y）
5923e4: fchs
5923eb: fstp [esp+0x4c]          ; ← 後に TileText の +0x5c へ（59276f mov [edi+0x5c],eax）
```

  TileText/TileImage 共通で画面縦は node の +0x5c(z) であり、XML y は **-z** として入る（v738/v785）。
- TileImage の高さ（0xFCA）は 58ee8b で取得し `[esp+0x24]` へ。58eeec..58ef06 で `fchs` して `-h` を作り、
  頂点バッファ `[[tile+0xb4]+0x1c]` の 12 float に `v0=(0,0,0), v1=(0,0,-h), v2=(w,0,0), v3=(w,0,-h)`
  の形で書く（M5/M11 = -h、v755 §1）。すなわち TileImage は **z を 0 から -h へ減らす = 画面下へ h 伸びる**
  ＝ y は上端で下向き。
- 既測の紙 `book_background` 1152x856 が design y52 から 908 へ下へ伸びるのはこの経路（TileImage）の話。

---

## 判定

**BookIMG（0x575000）は z カーソル位置から +z 側（z .. z+H）へ伸び、+z が画面の上なので、
画面では上向き `[y0-H, y0]` に伸びる。**（y0 は z カーソルの画面 y。z カーソルはテキスト領域の上端側の基準で、
行送りは z を減らして画面下へ進む。）

- 四角: v0/v2 の z が `z+H`、v1/v3 が `z`。v=0 が `z+H` 側（画像上端）で、v は `z` 側で V=H/texH。
- したがって画面上端 = ベースライン z の画面 y0 から −H（上）。下端 = y0。上端 = y0 - H。
- v906 の結論「z .. z+H、+z が上、上端 = ベースライン − H」と一致。訂正なし。

---

## 陰性対照

- 同じ座標系の TileText: 5923d8..5923eb が trait y(0xFAC) を `fchs` して node z(+0x5c) に入れる。
  実測の紙 y52→908 も TileImage の `-h`（z を 0→-h）と整合し、**画面 y = -z + const**（画面下 = -z 方向）。
- テキスト行の既測: 行送りは 576c62 `fisub` で z を 35 ずつ引く。z が減る = 画面 y が +35 増える（下）。
  既測の wrapline / book ページ送りは上→下なので一致。
- 逆の読み（+z が下）が成立しない理由: それだと行送りで z を引くほど次の行が画面で**上へ**進み、
  既測の上→下の行順・グリフの上端（g34>0 を z に加算）と矛盾する。UV も v=0(上端)が z+H に来て画像が上下逆転する。
- menu `<image>` は別関数（TileImage 0x591600 / 0x58E870）で、z を 0→-h に減らして**下**へ伸ばす。
  0x575000 とは共有でなく、向きも z 符号が逆（BookIMG は z→z+H で上、TileImage は 0→-h で下）。
  したがって menu の紙の下向きは BookIMG の補強材料にはならない（座標系の符号確認には使える）。

---

## 未確認

- 実行時 `ds:0xb3f9b0` の書き手。絶対アドレスストアは静的 0 件。decompiled 802451-802453 の
  `FUN_00895190` の代入は実命令に対応する絶対ストアが見当たらず（ポインタ経由か未確認）。
  ただし符号の結論はこれに依存しない（初期値が何であれ行送りは z を減らし、四角は z→z+H）。
- 画像だけの行の行ステップ（line+0x18=0 / line+0x20=(n-1)*35、v904 追記5 の読み）で
  先頭行の z が 0 のままになる件。これにより先頭画像の y 原点が top 0 になり、
  1024 画像は上へ完全に抜けることになる（方向は変わらないが、実機画素での確認は未実施）。
- `0x575000` が描くメッシュのノード変換（font renderer 経由）に追加の反転が無いことは
  v738/v721 の座標系と TileText の y 反転から整合と判断したが、描画 API 最終段の画素確認は未実施。

---

## 次

1. 人間裁定: port の BookIMG は `imageTop = baselineScreenY - H`（上へ伸びる）で固定してよいか。
   `58_img_dds.md` §5 の「下へ伸びる」記述の撤回は v906 の通り。
2. 上記「画像先頭行の z=0」の帰結（1024 画像が画面上へ抜ける）を原作 PC のスクショ 1 枚で確認。
3. `0xb3f9b0` の実行時書き手（共有 transform）を必要なら別件で追う（本質問の判定には不要）。
