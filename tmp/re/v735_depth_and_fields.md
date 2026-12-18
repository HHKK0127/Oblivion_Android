id: v735
title: v735 — A-8 訂正（`0xFAB`=depth）・`+0x54/+0x58/+0x5c` 三欄・locus 鎖・B-1d base
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0xFAB, 0xFD5, 0x589390, 0xa68fd0, 0x4028d0, 0x5763CA, 0x576670, 0x57E7C0, 0x588D90, 0x588bd0, 0xFA6, 0xb06c4c
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0xFAB, status: hypothesis, text: "# v735 — A-8 訂正（`0xFAB`=depth）・`+0x54/+0x58/+0x5c` 三欄・locus 鎖・B-1d base"}
  - {target: 00592390, status: hypothesis, text: "- 対象: `FUN_00592390`（TileText render/update）、`0x576670`（layout）、`0x575B40`（分割/窓）、`0x588D90`（depth 累積）、`0x589390`（祖先鎖末端）。"}
  - {target: 0xFAB, status: hypothesis, text: "- 前提（v733 で確定）: `0xFAB`=`depth` / `0xFA6`=`locus` / `0xFD7`=`pagenum`（バイナリ文字列が根拠）。"}
  - {target: 0x59272A, status: hypothesis, text: "### 1. `0x59272A` ブロックの実読（`0x592714`〜`0x59277F`）"}
  - {target: 0x576670, status: hypothesis, text: "592714: call 0x576670            ; layout → eax"}
  - {target: 0x54, status: hypothesis, text: "59271b: mov ecx,[edi+0x54] ; mov [esi+0x44],ecx   ; 元の 3 欄を esi+44/48/4c へ退避"}
  - {target: 0x58, status: hypothesis, text: "592721: mov edx,[edi+0x58] ; mov [esi+0x48],edx"}
  - {target: 0x5c, status: hypothesis, text: "592727: mov eax,[edi+0x5c] ; mov [esi+0x4c],eax"}
  - {target: 0xfab, status: hypothesis, text: "59272a: push 0xfab                 ; depth"}
  - {target: 0x588bd0, status: hypothesis, text: "592734: call 0x588bd0              ; GetFloat(0xFAB)"}
  - {target: 0xa68fd0, status: hypothesis, text: "592739: fmul QWORD PTR ds:0xa68fd0 ; × (-0.008)"}
  - {target: 0x3c, status: hypothesis, text: "592741: fstp DWORD PTR [esp+0x3c]  ; depth*-0.008"}
  - {target: 0x64, status: hypothesis, text: "592745: fld  DWORD PTR [esp+0x64]  ; A"}
  - {target: 0x54, status: hypothesis, text: "592755: mov  [edi+0x54],ecx        ; edi+0x54 = A"}
  - {target: 0x50, status: hypothesis, text: "592760: fld  DWORD PTR [esp+0x50]  ; B"}
  - {target: 0x58, status: hypothesis, text: "592764: mov  [edi+0x58],edx        ; edi+0x58 = depth*-0.008"}
  - {target: 0x5c, status: hypothesis, text: "59276f: mov  [edi+0x5c],eax        ; edi+0x5c = B"}
  - {target: 0x24, status: hypothesis, text: "59277d: call eax                   ; [esi+0x24]->vtable+0x84(ebx,edi)"}
  - {target: 0x64, status: hypothesis, text: "- `A` は `[esp+0x64]`、`B` は `[esp+0x50]`（この時点の esp は push 済みで 8 バイト下がっている）。`[確定(命令)]`"}
  - {target: 0x576670, status: hypothesis, text: "### 2. layout `0x576670` 自身の三欄初期値（`0x5767C3`〜`0x5767F8`）"}
  - {target: 0x24, status: hypothesis, text: "5767c3: fldz ; fst [esp+0x24]      ; 0"}
  - {target: 0x28, status: hypothesis, text: "5767cf: fst [esp+0x28]             ; 0"}
  - {target: 0x38, status: hypothesis, text: "5767d3: fld [esp+0x38]             ; 縦オフセット"}
  - {target: 0x54, status: hypothesis, text: "5767db: mov [ebp+0x54],edx         ; +0x54 = 0"}
  - {target: 0x58, status: hypothesis, text: "5767e6: mov [ebp+0x58],eax         ; +0x58 = 0"}
  - {target: 0x5c, status: hypothesis, text: "5767f8: mov [ebp+0x5c],ecx         ; +0x5c = [esp+0x38]（縦オフセット）"}
  - {target: 0x54, status: hypothesis, text: "- layout 既定は **`+0x54=0` / `+0x58=0` / `+0x5c=縦オフセット`**。`[確定(命令)]`"}
  - {target: 0x592755, status: hypothesis, text: "- 呼び出し元（`0x592755/764/76f`）が 3 欄とも上書きする。"}
  - {target: 0x57E7C0, status: hypothesis, text: "### 3. 同型の第 2 実装 `0x57E7C0`（`0x57E82A`〜`0x57E8C3`）"}
  - {target: 0x24, status: hypothesis, text: "57e827: mov eax,[edi+0x24]"}
  - {target: 0x54, status: hypothesis, text: "57e82a: mov edx,[eax+0x54] ; mov [esp+0x2c],edx"}
  - {target: 0x58, status: hypothesis, text: "57e82d: mov ecx,[eax+0x58] ; mov [esp+0x30],ecx"}
  - {target: 0x5c, status: hypothesis, text: "57e834: mov edx,[eax+0x5c] ; mov [esp+0x34],edx"}
  - {target: 0x588bd0, status: hypothesis, text: "57e8b8: call 0x588bd0              ; GetFloat(0xFAB) = depth"}
  - {target: 0xa68fd0, status: hypothesis, text: "57e8bd: fmul QWORD PTR ds:0xa68fd0 ; × (-0.008)"}
  - {target: 0x30, status: hypothesis, text: "57e8c3: fstp DWORD PTR [esp+0x30]  ; +0x58 のコピーを depth*-0.008 で上書き"}
  - {target: 0x58, status: hypothesis, text: "- 別経路でも **`+0x58` のスロットだけが depth×-0.008 で置換**される。`[確定(命令)]`"}
  - {target: 0xA68FD0, status: hypothesis, text: "### 4. `-0.008`（`0xA68FD0`）の使われ方"}
  - {target: 0xA68FD0, status: hypothesis, text: "- `0xA68FD0`(8B) = `00 00 00 e0 4d 62 80 bf` = **double `-0.008`**（v721 で確定済み）。"}
  - {target: 0xA68FD0, status: hypothesis, text: "- `fmul [0xA68FD0]` は `.text` に **8 site**: `0x57E8BD` / `0x57E9CC` / `0x57F743` / `0x584ABC` / `0x58F3AE` / `0x58F49D` / `0x5920C1` / `0x592739`。いずれも直前に `push 0xFAB; call 0x588BD0`（depth）を伴う。`[確定(命令)]`"}
  - {target: 0x57E8E3, status: hypothesis, text: "- `0x57E8E3` 以降は `fidiv DWORD PTR ds:0xb06c50`（viewport 縦）→ `fimul [esp+0x14]` → `fsubr [esp+0x20]` と座標へ落とす。"}
  - {target: 0xb06c4c, status: hypothesis, text: "- `0xb06c4c` / `0xb06c50` は `0x4983AC`/`0x4983B2` で `0xb06c5c`/`0xb06c64` から代入され、直後に D3D の viewport 設定（`call DWORD PTR ds:0xa28270` へ `0xb06c4c/50` を push）で使われる。→ **viewport の幅/高さ**。`[部分確定]`（ラベルは D3D 設定関数経由の同定）"}
  - {target: 0x588D90, status: hypothesis, text: "### 5. `0x588D90` の走査（locus 鎖）"}
  - {target: 0xfab, status: hypothesis, text: "588d95: push 0xfab ; call 0x588bd0 ; fstp [esp+8]   ; acc = 自身の depth"}
  - {target: 0x10, status: hypothesis, text: "588da5: mov edi,[esi+0x10]                          ; edi = 親"}
  - {target: 0x18, status: hypothesis, text: "588db0: mov eax,[edi+0x18]                          ; 祖先の子リスト先頭"}
  - {target: 0x18, status: hypothesis, text: "588dc6: movzx ecx,WORD [edx+0x18] ; cmp cx,0xfa6     ; 子の type == locus ?"}
  - {target: 0x4, status: hypothesis, text: "588ddb: fld [edx+0x4] ; fld [0xa379b4] ; fcomp ...  ; locus 値 と 2.0 を比較"}
  - {target: 0xfab, status: hypothesis, text: "588e07: ... 子リストを type == 0xfab で走査"}
  - {target: 0x10, status: hypothesis, text: "588e3b: mov edi,[edi+0x10] ; jne 0x588db0           ; さらに親へ"}
  - {target: 0x10, status: hypothesis, text: "- `+0x10`（親）を遡り、各祖先の子リストを `locus(0xFA6)` でゲートして `depth(0xFAB)` を加算する。`[確定(命令)]`"}
  - {target: 0xA379B4, status: hypothesis, text: "- ゲート定数 `0xA379B4` は float **2.0**（v721 A-6 で同定済み）。`[確定(命令)]`"}
  - {target: 0x10, status: hypothesis, text: "- したがって v721 の「`[esi+0x10]` を子リスト探索」は **`[esi+0x10]`=親、探索対象は親の子リスト** が正しい。呼称「locus 鎖」は機構として妥当。`[確定(命令)]`"}
  - {target: 0x589390, status: hypothesis, text: "### 6. `0x589390` の走査（locus 鎖末端）"}
  - {target: 0x10, status: hypothesis, text: "589396: mov ecx,[eax+0x10]        ; 親"}
  - {target: 0x10, status: hypothesis, text: "58939d: cmp [ecx+0x10],0x0        ; 親の親 == null ?"}
  - {target: 0x5893a9, status: hypothesis, text: "5893a1: je 0x5893a9               ; なら eax を返す"}
  - {target: 0x589396, status: hypothesis, text: "5893a3: mov eax,ecx ; jne 0x589396 ; そうでなければ親へ"}
  - {target: 0x10, status: hypothesis, text: "- `+0x10`（親）を、**親の親が null になるまで**遡り、その直前ノードを返す。＝ **ルート直下の祖先（鎖の末端）**。`[確定(命令)]`"}
  - {target: 0x5763CA, status: hypothesis, text: "### 7. B-1d 残件 — `0x5763CA` の `ebx`"}
  - {target: 0x1c, status: hypothesis, text: "57639f: mov ebx,[esp+0x1c]        ; ebx = オブジェクト"}
  - {target: 0x0, status: hypothesis, text: "5763a3: push 0x0"}
  - {target: 0x4028d0, status: hypothesis, text: "5763a6: mov ecx,ebx ; call 0x4028d0   ; *ebx(+0) へ BSString 代入"}
  - {target: 0x8, status: hypothesis, text: "5763bd: mov [ebx+0x8],ecx"}
  - {target: 0xc, status: hypothesis, text: "5763ca: mov [ebx+0xc],edx         ; 0xFD5 欄"}
  - {target: 0x10, status: hypothesis, text: "5763cd: mov [ebx+0x10],0x0"}
  - {target: 0x14, status: hypothesis, text: "5763d4: mov [ebx+0x14],eax"}
  - {target: 0x18, status: hypothesis, text: "5763d7: mov [ebx+0x18],esi"}
  - {target: 0x4028D0, status: hypothesis, text: "- `0x4028D0` は `ecx`=this の `+0`（BSString: `+0`=data, `+6`=cap）へ文字列を代入する（`0x4028FA movzx eax,[edi+6]` / `0x40290A mov ecx,[edi]`）。`[確定(命令)]`"}
  - {target: 0x5762E1, status: hypothesis, text: "- **base 同一性**: `0x5762E1`（`mov edx,[esp+0x1c]`）→ `0x5762E5 cmp ecx,[edx+0x10]` / `[edx+0x14]` の窓比較と、`0x57639F` の `[esp+0x1c]` は同一絶対スロット。間の `0x9828C0`（`ret 0`）は esp 不変、`0x401F00` は `0x576376 add esp,4` で push と対 → **esp は不変**。したがって `ebx` は窓比較の ctor と同一 base。`[確定(命令)]`"}
  - {target: 0xc, status: hypothesis, text: "- `ebx+0` に BSString、`ebx+8/+0xc/+0x10/+0x14/+0x18` に int 列 → **`+8=0xFD4 / +0xc=0xFD5 / +0x10=窓開始 / +0x14=0xFD6 / +0x18` を持つ ctor 構造体**と一致（B-1b）。`[確定(命令)]`"}
  - {target: 0xFD5, status: hypothesis, text: "- 一方 `arg3`（`0xFD5`）の実体は render 局所 `E−0x8C` の **1 dword**（`0x576743 mov [esi],eax` で書く）。構造体ではない。"}
  - {target: 0xFD4, status: hypothesis, text: "- → `0xFD4`/`0xFD5` は ctor 入口で clamp 正規化（`<=0→INT_MAX`）された後、layout tail（`0x5763BD-d7`）が計算値で上書きし、戻り後に `0x576740`/`0x576743` が *arg2/*arg3（render ローカル E−0x9C/E−0x8C）へ書き戻す（実行順: `0x5763CA` → `0x576740/0x576743`）。`0xFD5`（=高さ）は SetFloat(0xFD5) が無く render も E−0x8C を読まないため、tile の trait は入力のまま（実質 dead output）。詳細 `tmp/re/v737_wrap_stop_trim.md`。`[確定(命令)]` **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: 「render も `E−0x8C` を読まない（実質 dead output）」は**誤り**。v739 の機械列挙で `E−0x8C` の値 read = **2 件**（`0x592822` 0→INT_MAX / `0x592947 fild`→`push 0xFCA`）。正: **render は `E−0x8C`（=分岐 A は layout 高さ / 分岐 B は `f2i(0xFD5)`）を `0xFCA` へ書き出す**。`0xFD5` が `0xFCA` に入るのは **分岐 B（`ishtml>0` または `fontflag!=0`）のときだけ**（v740）。"}
  - {target: 0x58, status: hypothesis, text: "- `+0x58` = **変換後深度値**（`GetFloat(0xFAB) × -0.008`）。`[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "- `+0x54` = 座標 A（非深度。layout 既定 0、呼び出し元が上書き）。`[部分確定]`（軸名 x は consumer 未読）"}
  - {target: 0x5c, status: hypothesis, text: "- `+0x5c` = 座標 B（非深度。layout 既定 = 縦オフセット、呼び出し元が上書き）。`[部分確定]`（軸名 y は consumer 未読）"}
  - {target: 0x58, status: hypothesis, text: "- → 「depth 値 / 深度変換座標」は `+0x58` の 1 欄だけ。`+0x54`/`+0x5c` は別用途ではなく座標。`[確定(命令)]`"}
  - {target: 0x57E7C0, status: hypothesis, text: "- **問2（`-0.008` の単位）**: depth を **座標空間へ落とす固定スケール**（depth 1 単位 = −0.008 座標単位）。8 site 共通。`0x57E7C0` では `+1.0`(0xA2F928) 加算後に viewport 次元（`0xb06c4c/50`）で割って画素へ落とす。`[部分確定]`（layout 座標が px か正規化かは font メトリクス由来の推定）"}
  - {target: 0x588D90, status: hypothesis, text: "- **問3（locus 鎖）**: `0x588D90` は `+0x10` 親鎖を遡り、各祖先の `locus(0xFA6)==2.0` ゲートで `depth(0xFAB)` を累積。「locus 鎖の走査」で整合。`0x589390` は同じ `+0x10` 鎖をルート直下まで遡る **鎖末端**（最深子ではない）。`[確定(命令)]`"}
  - {target: 0xFAB, status: hypothesis, text: "- **問4（A-8-1 撤回）**: 「`0xFAB`=水平オフセット」を **`[確定(命令)(negative)]` として撤回**。`0xFAB`=depth、適用先は `+0x58`（深度成分）。C-0 は「`0xFAB`(depth) の適用点」。`[確定(命令)]`"}
  - {target: 0x5763CA, status: hypothesis, text: "- **問5（B-1d base）**: `0x5763CA` の `ebx` = **ctor**（arg3 先ではない）。`0xFD5` は描画で 1 回書かれる純出力。`[確定(命令)]`"}
  - {target: 0x58, status: hypothesis, text: "- 三欄のうち depth 由来が `+0x58` だけである陰性: `+0x54`/`+0x5c` は layout で `0`/縦オフセットに初期化され、呼び出し元も depth を掛けない（`fld [esp+0x64]`/`fld [esp+0x50]` は depth getter を経由しない）。`0x57E7C0` でも `+0x58` のコピーだけが depth で上書きされる（`+0x54`/`+0x5c` はそのまま）。"}
  - {target: 0x5763CA, status: hypothesis, text: "- `0x5763CA` が ctor である陰性: arg3 先は 1 dword であり、`+0` の BSString 代入（`0x4028D0`）も `+8..+0x18` の int 列も置けない。もし arg3 先なら `0x5763A6` の `call 0x4028D0` が 1 dword を BSString として扱い破壊する。→ ctor 側が成立。"}
  - {target: 0x589390, status: hypothesis, text: "- `0x589390` が「最深子」でない陰性: 走査は `[eax+0x10]`（親）のみで、子リスト `[+0x18]` を一切辿らない。→ 子方向の「最深」ではない。"}
  - {target: 0x54, status: hypothesis, text: "- `+0x54`/`+0x5c` の軸名（x / y）の最終確定。consumer は `[esi+0x24]` の vtable `+0x84`（`0x59277D`）で、その実装を未読。"}
  - {target: 0xb06c4c, status: hypothesis, text: "- `0xb06c4c`/`0xb06c50` が「viewport 幅/高さ」である直接ラベル。`0x4983AC` の D3D viewport 設定経由の同定で、グローバル名は未取得。"}
  - {target: 0x64, status: hypothesis, text: "- `A`（`[esp+0x64]`）と `B`（`[esp+0x50]`）の render ローカル供給元（絶対番地 E−0x5C / E−0x70）と trait 対応。"}
  - {target: 0xFD7, status: hypothesis, text: "- `0xFD7`(pagenum) の最終 consumer は t#227 持ち越しのまま（本便の対象外）。"}
  - {target: 0x592390, status: hypothesis, text: "- 逆アセンブル: `/mnt/d/re/objdump_text.txt`、索引 `/mnt/d/re/addr_index.tsv`（`0x592390`→583016 / `0x576670`→544309 / `0x575B40`→543405 / `0x588D90`→569975 / `0x589390`→570543 / `0x57E7C0`→555978）。"}
  - {target: 0xFD4, status: hypothesis, text: "- 本便は B-2 以降（`0xFD4` の分割ループ接続）に進んでいない。"}
値表: claims.tsv#40393-40482, targets.tsv

# v735 — A-8 訂正（`0xFAB`=depth）・`+0x54/+0x58/+0x5c` 三欄・locus 鎖・B-1d base

- 対象: `FUN_00592390`（TileText render/update）、`0x576670`（layout）、`0x575B40`（分割/窓）、`0x588D90`（depth 累積）、`0x589390`（祖先鎖末端）。
- 根拠: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`（VA→行）。md5 索引は v733 と同一。
- 前提（v733 で確定）: `0xFAB`=`depth` / `0xFA6`=`locus` / `0xFD7`=`pagenum`（バイナリ文字列が根拠）。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 1. `0x59272A` ブロックの実読（`0x592714`〜`0x59277F`）

```
592714: call 0x576670            ; layout → eax
592719: mov edi,eax
59271b: mov ecx,[edi+0x54] ; mov [esi+0x44],ecx   ; 元の 3 欄を esi+44/48/4c へ退避
592721: mov edx,[edi+0x58] ; mov [esi+0x48],edx
592727: mov eax,[edi+0x5c] ; mov [esi+0x4c],eax
59272a: push 0xfab                 ; depth
592734: call 0x588bd0              ; GetFloat(0xFAB)
592739: fmul QWORD PTR ds:0xa68fd0 ; × (-0.008)
59273f: push ebx
592740: push edi
592741: fstp DWORD PTR [esp+0x3c]  ; depth*-0.008
592745: fld  DWORD PTR [esp+0x64]  ; A
592755: mov  [edi+0x54],ecx        ; edi+0x54 = A
592760: fld  DWORD PTR [esp+0x50]  ; B
592764: mov  [edi+0x58],edx        ; edi+0x58 = depth*-0.008
59276f: mov  [edi+0x5c],eax        ; edi+0x5c = B
59277d: call eax                   ; [esi+0x24]->vtable+0x84(ebx,edi)
```

- **三欄は `(A, depth×-0.008, B)` で上書きされる**。`[確定(命令)]`
- `A` は `[esp+0x64]`、`B` は `[esp+0x50]`（この時点の esp は push 済みで 8 バイト下がっている）。`[確定(命令)]`

### 2. layout `0x576670` 自身の三欄初期値（`0x5767C3`〜`0x5767F8`）

```
5767c3: fldz ; fst [esp+0x24]      ; 0
5767cf: fst [esp+0x28]             ; 0
5767d3: fld [esp+0x38]             ; 縦オフセット
5767db: mov [ebp+0x54],edx         ; +0x54 = 0
5767e6: mov [ebp+0x58],eax         ; +0x58 = 0
5767f8: mov [ebp+0x5c],ecx         ; +0x5c = [esp+0x38]（縦オフセット）
```

- layout 既定は **`+0x54=0` / `+0x58=0` / `+0x5c=縦オフセット`**。`[確定(命令)]`
- 呼び出し元（`0x592755/764/76f`）が 3 欄とも上書きする。

### 3. 同型の第 2 実装 `0x57E7C0`（`0x57E82A`〜`0x57E8C3`）

```
57e827: mov eax,[edi+0x24]
57e82a: mov edx,[eax+0x54] ; mov [esp+0x2c],edx
57e82d: mov ecx,[eax+0x58] ; mov [esp+0x30],ecx
57e834: mov edx,[eax+0x5c] ; mov [esp+0x34],edx
...
57e8b8: call 0x588bd0              ; GetFloat(0xFAB) = depth
57e8bd: fmul QWORD PTR ds:0xa68fd0 ; × (-0.008)
57e8c3: fstp DWORD PTR [esp+0x30]  ; +0x58 のコピーを depth*-0.008 で上書き
```

- 別経路でも **`+0x58` のスロットだけが depth×-0.008 で置換**される。`[確定(命令)]`

### 4. `-0.008`（`0xA68FD0`）の使われ方

- `0xA68FD0`(8B) = `00 00 00 e0 4d 62 80 bf` = **double `-0.008`**（v721 で確定済み）。
- `fmul [0xA68FD0]` は `.text` に **8 site**: `0x57E8BD` / `0x57E9CC` / `0x57F743` / `0x584ABC` / `0x58F3AE` / `0x58F49D` / `0x5920C1` / `0x592739`。いずれも直前に `push 0xFAB; call 0x588BD0`（depth）を伴う。`[確定(命令)]`
- `0x57E8E3` 以降は `fidiv DWORD PTR ds:0xb06c50`（viewport 縦）→ `fimul [esp+0x14]` → `fsubr [esp+0x20]` と座標へ落とす。
- `0xb06c4c` / `0xb06c50` は `0x4983AC`/`0x4983B2` で `0xb06c5c`/`0xb06c64` から代入され、直後に D3D の viewport 設定（`call DWORD PTR ds:0xa28270` へ `0xb06c4c/50` を push）で使われる。→ **viewport の幅/高さ**。`[部分確定]`（ラベルは D3D 設定関数経由の同定）

### 5. `0x588D90` の走査（locus 鎖）

```
588d95: push 0xfab ; call 0x588bd0 ; fstp [esp+8]   ; acc = 自身の depth
588da5: mov edi,[esi+0x10]                          ; edi = 親
588db0: mov eax,[edi+0x18]                          ; 祖先の子リスト先頭
588dc6: movzx ecx,WORD [edx+0x18] ; cmp cx,0xfa6     ; 子の type == locus ?
588ddb: fld [edx+0x4] ; fld [0xa379b4] ; fcomp ...  ; locus 値 と 2.0 を比較
588e07: ... 子リストを type == 0xfab で走査
588e33: fadd [esp+8]                                ; depth を acc に加算
588e3b: mov edi,[edi+0x10] ; jne 0x588db0           ; さらに親へ
```

- `+0x10`（親）を遡り、各祖先の子リストを `locus(0xFA6)` でゲートして `depth(0xFAB)` を加算する。`[確定(命令)]`
- ゲート定数 `0xA379B4` は float **2.0**（v721 A-6 で同定済み）。`[確定(命令)]`
- したがって v721 の「`[esi+0x10]` を子リスト探索」は **`[esi+0x10]`=親、探索対象は親の子リスト** が正しい。呼称「locus 鎖」は機構として妥当。`[確定(命令)]`

### 6. `0x589390` の走査（locus 鎖末端）

```
589390: mov eax,ecx
589396: mov ecx,[eax+0x10]        ; 親
58939d: cmp [ecx+0x10],0x0        ; 親の親 == null ?
5893a1: je 0x5893a9               ; なら eax を返す
5893a3: mov eax,ecx ; jne 0x589396 ; そうでなければ親へ
5893a9: ret
```

- `+0x10`（親）を、**親の親が null になるまで**遡り、その直前ノードを返す。＝ **ルート直下の祖先（鎖の末端）**。`[確定(命令)]`
- 「最深子」ではない（子方向ではなく親方向）。`[確定(命令)(negative)]`

### 7. B-1d 残件 — `0x5763CA` の `ebx`

```
57639f: mov ebx,[esp+0x1c]        ; ebx = オブジェクト
5763a3: push 0x0
5763a5: push edi
5763a6: mov ecx,ebx ; call 0x4028d0   ; *ebx(+0) へ BSString 代入
5763bd: mov [ebx+0x8],ecx
5763ca: mov [ebx+0xc],edx         ; 0xFD5 欄
5763cd: mov [ebx+0x10],0x0
5763d4: mov [ebx+0x14],eax
5763d7: mov [ebx+0x18],esi
```

- `0x4028D0` は `ecx`=this の `+0`（BSString: `+0`=data, `+6`=cap）へ文字列を代入する（`0x4028FA movzx eax,[edi+6]` / `0x40290A mov ecx,[edi]`）。`[確定(命令)]`
- **base 同一性**: `0x5762E1`（`mov edx,[esp+0x1c]`）→ `0x5762E5 cmp ecx,[edx+0x10]` / `[edx+0x14]` の窓比較と、`0x57639F` の `[esp+0x1c]` は同一絶対スロット。間の `0x9828C0`（`ret 0`）は esp 不変、`0x401F00` は `0x576376 add esp,4` で push と対 → **esp は不変**。したがって `ebx` は窓比較の ctor と同一 base。`[確定(命令)]`
- `ebx+0` に BSString、`ebx+8/+0xc/+0x10/+0x14/+0x18` に int 列 → **`+8=0xFD4 / +0xc=0xFD5 / +0x10=窓開始 / +0x14=0xFD6 / +0x18` を持つ ctor 構造体**と一致（B-1b）。`[確定(命令)]`
- 一方 `arg3`（`0xFD5`）の実体は render 局所 `E−0x8C` の **1 dword**（`0x576743 mov [esi],eax` で書く）。構造体ではない。
- → **`ebx` = ctor（構造体側）であって arg3 先ではない**。`[確定(命令)]`
- → `0xFD4`/`0xFD5` は ctor 入口で clamp 正規化（`<=0→INT_MAX`）された後、layout tail（`0x5763BD-d7`）が計算値で上書きし、戻り後に `0x576740`/`0x576743` が *arg2/*arg3（render ローカル E−0x9C/E−0x8C）へ書き戻す（実行順: `0x5763CA` → `0x576740/0x576743`）。`0xFD5`（=高さ）は SetFloat(0xFD5) が無く render も E−0x8C を読まないため、tile の trait は入力のまま（実質 dead output）。詳細 `tmp/re/v737_wrap_stop_trim.md`。`[確定(命令)]` **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: 「render も `E−0x8C` を読まない（実質 dead output）」は**誤り**。v739 の機械列挙で `E−0x8C` の値 read = **2 件**（`0x592822` 0→INT_MAX / `0x592947 fild`→`push 0xFCA`）。正: **render は `E−0x8C`（=分岐 A は layout 高さ / 分岐 B は `f2i(0xFD5)`）を `0xFCA` へ書き出す**。`0xFD5` が `0xFCA` に入るのは **分岐 B（`ishtml>0` または `fontflag!=0`）のときだけ**（v740）。

---

## 判定

- **問1（三欄の個別同定）**:
  - `+0x58` = **変換後深度値**（`GetFloat(0xFAB) × -0.008`）。`[確定(命令)]`
  - `+0x54` = 座標 A（非深度。layout 既定 0、呼び出し元が上書き）。`[部分確定]`（軸名 x は consumer 未読）
  - `+0x5c` = 座標 B（非深度。layout 既定 = 縦オフセット、呼び出し元が上書き）。`[部分確定]`（軸名 y は consumer 未読）
  - → 「depth 値 / 深度変換座標」は `+0x58` の 1 欄だけ。`+0x54`/`+0x5c` は別用途ではなく座標。`[確定(命令)]`
- **問2（`-0.008` の単位）**: depth を **座標空間へ落とす固定スケール**（depth 1 単位 = −0.008 座標単位）。8 site 共通。`0x57E7C0` では `+1.0`(0xA2F928) 加算後に viewport 次元（`0xb06c4c/50`）で割って画素へ落とす。`[部分確定]`（layout 座標が px か正規化かは font メトリクス由来の推定）
- **問3（locus 鎖）**: `0x588D90` は `+0x10` 親鎖を遡り、各祖先の `locus(0xFA6)==2.0` ゲートで `depth(0xFAB)` を累積。「locus 鎖の走査」で整合。`0x589390` は同じ `+0x10` 鎖をルート直下まで遡る **鎖末端**（最深子ではない）。`[確定(命令)]`
- **問4（A-8-1 撤回）**: 「`0xFAB`=水平オフセット」を **`[確定(命令)(negative)]` として撤回**。`0xFAB`=depth、適用先は `+0x58`（深度成分）。C-0 は「`0xFAB`(depth) の適用点」。`[確定(命令)]`
- **問5（B-1d base）**: `0x5763CA` の `ebx` = **ctor**（arg3 先ではない）。`0xFD5` は描画で 1 回書かれる純出力。`[確定(命令)]`

---

## 陰性対照

- 三欄のうち depth 由来が `+0x58` だけである陰性: `+0x54`/`+0x5c` は layout で `0`/縦オフセットに初期化され、呼び出し元も depth を掛けない（`fld [esp+0x64]`/`fld [esp+0x50]` は depth getter を経由しない）。`0x57E7C0` でも `+0x58` のコピーだけが depth で上書きされる（`+0x54`/`+0x5c` はそのまま）。
- `0x5763CA` が ctor である陰性: arg3 先は 1 dword であり、`+0` の BSString 代入（`0x4028D0`）も `+8..+0x18` の int 列も置けない。もし arg3 先なら `0x5763A6` の `call 0x4028D0` が 1 dword を BSString として扱い破壊する。→ ctor 側が成立。
- `0x589390` が「最深子」でない陰性: 走査は `[eax+0x10]`（親）のみで、子リスト `[+0x18]` を一切辿らない。→ 子方向の「最深」ではない。

---

## 未確認

- `+0x54`/`+0x5c` の軸名（x / y）の最終確定。consumer は `[esi+0x24]` の vtable `+0x84`（`0x59277D`）で、その実装を未読。
- `0xb06c4c`/`0xb06c50` が「viewport 幅/高さ」である直接ラベル。`0x4983AC` の D3D viewport 設定経由の同定で、グローバル名は未取得。
- `A`（`[esp+0x64]`）と `B`（`[esp+0x50]`）の render ローカル供給元（絶対番地 E−0x5C / E−0x70）と trait 対応。
- `0xFD7`(pagenum) の最終 consumer は t#227 持ち越しのまま（本便の対象外）。

---

## 再生成・参照

- 逆アセンブル: `/mnt/d/re/objdump_text.txt`、索引 `/mnt/d/re/addr_index.tsv`（`0x592390`→583016 / `0x576670`→544309 / `0x575B40`→543405 / `0x588D90`→569975 / `0x589390`→570543 / `0x57E7C0`→555978）。
- 本便は B-2 以降（`0xFD4` の分割ループ接続）に進んでいない。
