id: v1004
title: v1004 — #288 残: TESRace SNAM 再生成仮想関数の呼出不在と FaceGen 重み配列の per-frame 更新経路
claim: TESRace vtable+0xb8 (0x52c870) の SNAM 再生成は EXE .text 内に静的呼出元が無く、+0xb4 複製 (0x52c460, 0x52c849..0x52c853)・+0x24 保存 (0x52bf20)・+0x1c 読込 (0x52d800) のみが SNAM を扱う。BSFaceGenAnimationData の getter +0x54/+0x5c/+0x68/+0x70 が読む配列は ctor 0x54caf0 が 0x54ea00 経由で 12 本（13/17/16/1 floats × 3 系統）確保し、通常更新は BSFaceGenNiNode の NiNode::vtable+0x60 オーバーライド 0x55d4c0 から毎フレーム 0x54c090 (+0xdc) が keyframe 評価 (0x54ba90/0x54f170) と CopyFrom/blend (0x54e630/0x54ec30 → setter 0x54a3e0) で C 配列へ書き込む。getter 戻り値は 0x55c850/0x55c900/0x55caa0/0x55cb50/0x55d1b0/0x55d8c0/0x54a0b0 が読む。
status: confirmed
kind: 確定
targets: 0x52c870, 0x52c849, 0x52bf20, 0x52c460, 0x52d800, 0x46c360, 0x54a3e0, 0x54ade0, 0x54c090, 0x55d4c0, 0x55d1b0, 0x55c850, 0x55c900, 0x55caa0, 0x55cb50, 0x55d8c0, 0x54a0b0, 0x54ea00, 0x54e860, 0x54e630, 0x54ec30, 0x54f170, 0x54ba90, 0x549100
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-18
split: none

# v1004 — FaceGen 残件 (a) RACE SNAM 再生成の文脈 / (b) 重み配列の更新経路（read-only）

計測日: 2026-12-18。対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、PE ImageBase `0x400000`）。
記号: `[確定(命令)]` = 実命令/実データで確認、`[部分確定]` = 一部未確認、`[推定]` = 根拠弱、`[未確定]` = 未確認。
既存解析（再導出しない）: `tmp/re/v1002_facegen_remaining.md`、`docs/evidence/295/facegen_arrays.md`、`tmp/re/v937_si_ctl.md`、`tmp/re/v925_race_beast.md`、`tmp/re/v942_facegen_apply.md`。
probe / 中間物（repo 外）: `/tmp/opencode/v1004_pe.py`（PE/RTTI/vtable 走査）、`/tmp/opencode/v1004_get.py`（decompiled.c 関数抽出）、objdump テキスト `/mnt/d/re/objdump_text.txt` の全命令走査。

## 1. (a) FUN_0052c870 (TESRace vtable +0xb8) の高水準文脈

### 1.1 関数同定と vtable スロット [確定(命令)]

- RTTI / vtable: `0xa548fc` の直前 COL `0xabe8dc` の TypeDescriptor 名は `.?AVTESRace@@`（`0xb0532c` の TD 文字列 `. ?AVTESRace@@` を実読）。`0xa548fc` の全 55 エントリを読み、`+0xb4` (index 45) = `0x52c460`、`+0xb8` (index 46) = `0x52c870`、`+0x24` (index 9) = `0x52bf20`、`+0x1c` (index 7) = `0x52d800`。
- 実体の役割:
  - `+0x1c 0x52d800` = RACE ロード。SNAM 分岐は `0x52da69 83 bf 54 02 00 00 02 cmp DWORD PTR [edi+0x254],0x2` / `0x52da70 0f 82 d6 02 00 00 jb 0x52dd4c` / `0x52da76 8d 93 fc 02 00 00 lea edx,[ebx+0x2fc]` / `0x52da7f e8 6c 36 f2 ff call 0x4510f0`（2 B 読込; v1002 と同じ）。
  - ctor `0x52b840`: `0x52b8d0 66 89 9d fc 02 00 00 mov WORD PTR [ebp+0x2fc],bx`（ebx=0; SNAM=0 初期化）。
  - `+0x24 0x52bf20` = RACE セーブ。末尾 `0x52c429 8d 86 fc 02 00 00 lea eax,[esi+0x2fc]` / `0x52c430 68 53 4e 41 4d push 0x4d414e53` ("SNAM" LE) / `0x52c435 e8 06 ea f3 ff call 0x46ae40`（2 B 書込）。関数は `0x52c457 cc?` ではなく `0x52c457 c3 ret` で終わり、次は `0x52c460` 開始（int3 埋め `0x52c458..0x52c45f`）。
  - `+0xb4 0x52c460` = RACE 複製 (CopyForm override)。先頭の `0x52c460..0x52c479` で引数を TESRace に dynamic cast (`0x52c46a push 0xb0532c`, `0x52c479 call 0x9832e6`) し、末尾 `0x52c836..0x52c844` で係数ブロック +0x29c を `0x5528f0` でコピーした直後:
    - `0x52c849 66 8b 86 fc 02 00 00 mov ax,WORD PTR [esi+0x2fc]`
    - `0x52c850 83 c4 08 add esp,8`
    - `0x52c853 66 89 87 fc 02 00 00 mov WORD PTR [edi+0x2fc],ax`
    - `0x52c85f c2 04 00 ret 4`。**注: v1002 §1.2 はこの 0x52c849 を「FUN_0052bf20 末尾」と表記したが、実命令の関数境界は 0x52c460 開始（0x52c458..0x52c45f が int3 埋め、0x52c460 が先頭）である。0x52bf20 は 0x52c457 で ret するセーブ関数。** source=esi → dest=edi の SNAM 複製は形の上で正しい [確定(命令)]。
  - `+0xb8 0x52c870` = RACE 比較/再生成 (下記)。

### 1.2 0x52c870 の本体 [確定(命令)]（v1002 の再導出ではなく、レジスタ対応を確定）

- 入口: `0x52c870 83 ec 10`、`0x52c873 8b 44 24 14 mov eax,[esp+0x14]`（引数 other）、`0x52c885 8b f9 mov edi,ecx`（edi = this）、`0x52c88e e8 53 6a 45 00 call 0x9832e6`（other を TESRace へ dynamic cast、`push 0xb0532c`/`push 0xb02f9c`）。cast 失敗なら `0x52c8a1 b0 01 mov al,1` で true 返し。`0x52c8aa 55 push ebp` / `0x52c8ad e8 be e4 f3 ff call 0x46ad70`（TESForm 共通の事前比較ヘルパ; TESNPC 比較 0x522040 も同じ 0x46ad70 を 0x52206f で呼ぶ）。
- フィールド比較を通過した末尾（レジスタ確定）:
  - `0x52ca97 8b 4c 24 1c mov ecx,[esp+0x1c]`（cast 済み other, 保存スロット E-4）
  - `0x52cb03 8b 7c 24 10 mov edi,[esp+0x10]`（= this, 保存スロット E-0x10）
  - `0x52cb07 8b 5c 24 1c mov ebx,[esp+0x1c]`（= other）
  - `0x52cb8c 8d 87 9c 02 00 00 lea eax,[edi+0x29c]` / `0x52cb93 8d 8b 9c 02 00 00 lea ecx,[ebx+0x29c]` / `0x52cb9a e8 f1 4d 02 00 call 0x551990` — this+0x29c と other+0x29c の係数ブロック比較。`0x551990` は一致で 0 (al==0) を返す（v1002 再確認; `0x52cba2 84 c0 test al,al` / `0x52cba4 74 1d je 0x52cbc3`）。
  - 係数ブロック不一致 (al!=0) 経路: `0x52cba6 6a 00 push 0` / `0x52cba8 e8 d3 13 f5 ff call 0x47df80`（rand, 引数0）/ `0x52cbb0 66 89 87 fc 02 00 00 mov WORD PTR [edi+0x2fc],ax` — **this (edi) 側の SNAM のみ**を乱数下位16bitへ更新 / `0x52cbba b0 01 mov al,1` で true 返す。
  - 係数ブロック一致 (al==0) 経路: `0x52cbc3 66 8b 97 fc 02 00 00 mov dx,[edi+0x2fc]` / `0x52cbca 66 3b 93 fc 02 00 00 cmp dx,[ebx+0x2fc]` / `0x52cbd4 0f 95 c0 setne al` — **this.SNAM != other.SNAM を返す**（差分あり=true）。
- 意味（観測した契約）: slot +0xb8 は「this と other が異なるか」を返す virtual 比較。TESForm 既定 `0x46b7d0`（"Trying to compare form ..." を出す）、TESNPC `0x522040`、TESObjectREFR `0x4d6c40` が同じ +0xb8 を override しており、TESRace は係数ブロックが異なる場合に this の SNAM を再生成してから true を返す。SNAM は this の係数ブロック変更を検知させる 16-bit スタンプとして更新される設計と読める [推定: 設計意図]。

### 1.3 上位呼出・並行同期（SNAM の実更新はこの経路では起きない） [確定(命令)(negative)] / [部分確定]

- **EXE .text 内に 0x52c870 への直接 call/jmp は 0 件**: `.text` 全バイトの `e8`/`e9 rel32` を走査し target=0x52c870 は 0。ファイル全体で 0x52c870 の dword ポインタは `0x653bb4`（VA `0xa549b4` = TESRace vtable slot 46）の 1 個のみ。
- **slot +0xb8 の静的間接呼出 (mov reg,[vtable+0xb8]; call reg) は 33 箇所**を全列挙したが、いずれも receiver は TESForm/TESRace 系ではない:
  - FaceGen NiNode: `0x526015`, `0x5260c3` (FUN_00525a70), `0x528b43`, `0x528c4a` (FUN_00528a10), `0x52dfa3`, `0x52e00c` (FUN_0052ded0) — 引数 bool (1/0) の別クラス vtable。
  - FaceGen animData: `0x549439` (FUN_005490c0), `0x5498ec` (FUN_005498c0), `0x54bd26` (FUN_0054bce0) — animData vtable +0xb8=0x54ade0 等 (4 引数/ctor)。`0x5498ec` は `0x5498ea 8b 06`/`0x5498ec 8b 92 b8 00 00 00`/`0x5498f8 ff d2`。
  - Actor/Process 系: `0x512829` (FUN_00512540, [Actor+0x58] の process に Actor* を渡す), `0x5eb7e3` (FUN_005eb520, Actor vtable+0x1a8 のメソッド内で process 生成), `0x601c12` (FUN_00601b80, [Actor+0x58] process), `0x629ef6` (FUN_00629ee0; `0x629ee0` 自体が HighProcess/MiddleHighProcess vtable +0x194 に載る; 後に引数側 `+0x380` を呼ぶ), `0x5612c1` (FUN_005610c0 = BSTreeModel メソッド, 2 引数)。
  - その他: `0x707a55` (FUN_00707a40; NiAVObject/NiCamera 等の vtable +0x80 メソッド群), `0x7014d0` (FUN_007014c0; global `0xb3f928` の manager vtable 0xa7d6a4 +0xb8, caller 0x709677 は戻り値不使用), `0x769526`/`0x769732`/`0x77b7c8`/`0x780155`/`0x7af4d0`/`0x7b1883`/`0x7bfd51`/`0x7cc203`/`0x7f569b`/`0x8000ff`/`0x800acc`/`0x804675`/`0x804bcb`/`0x80945f`/`0x80b11f`/`0x80dbcf`/`0x810d3c` は 0 引数連続呼出しの別クラス interface (slot +0x84/+0xa8/+0xb4/+0xb8/+0x88 を連続で呼ぶ; shader/NiAVObject 系)。`0x8000ff` は `0x8000f0` が shader 系 vtable +0x8c に載る。
  - `call DWORD PTR [reg+0xb8]` 形式は `.text` に実在しない（raw scan の `0x95400b`/`0x954686` は `call 0x953130`/`call 0x953e10` の rel32 最終バイト + 次命令で生じた偽陽性）。
- 以上のとおり、Oblivion.exe の .text から 0x52c870 に到達する経路は見つからない。したがって **キャラ生成・種族変更・年齢変更・NPC 複製のいずれでも 0x52c870 の SNAM 再生成は走らない**。SNAM の値は (1) ESM ロード `0x52da69..0x52da7f`、(2) ctor 0 初期化 `0x52b8d0`、(3) RACE 複製 `0x52c849..0x52c853`、(4) セーブ `0x52c429..0x52c435` のみで決まる。RACE 複製経路の呼出は `0x46c360` (新規フォーム作成/複製) 内の `0x46c3c4 push esi` / `0x46c3d0 8b 07` / `0x46c3d2 8b 90 b4 00 00 00 mov edx,[eax+0xb4]` / `0x46c3d8 push esi` / `0x46c3db ff d2 call edx` であり、`0x46c3ce` で `vtable+0xd8` を呼んだ直後に新フォーム `edi` の CopyForm (+0xb4) を呼ぶ [確定(命令)]。
- NPC FNAM との同期（既存 v1002 の再確認・不変）: NPC+0x1e0 は `0x5232b9 66 8b 91 fc 02 00 00 mov dx,[ecx+0x2fc]` / `0x5232c0 66 89 96 e0 01 00 00 mov [esi+0x1e0],dx`（FUN_00523220）と `0x525f4f 0f b7 80 fc 02 00 00 movzx eax,WORD PTR [eax+0x2fc]` / `0x525f59 66 89 83 e0 01 00 00 mov [ebx+0x1e0],ax`（FUN_00525a70）で、いずれも `0x52ded0` (BSFaceGenNiNode作成) 直後に RACE SNAM をコピーする。RACE 側 SNAM が EXE 内で書き換わるのは slot +0xb4 複製時だけなので、NPC の FNAM は生成時点の RACE SNAM スナップショットで固定される [確定(命令)]（ただし外部モジュール/ConsoleSet 等が vtable を直接叩く可能性は EXE 外なので [未確定]）。
- 役割の推定: slot +0xb4/+0xb8 は 0x46c360 (CopyForm 呼出) と対になる仮想インタフェースで、+0xb8 は TES Construction Set/編集系の比較用 API と見られる [推定]。EXE 内 0x46c360 の直接呼出は 6 箇所 (`0x4bf0f5`, `0x4d56c7`, `0x4da1d0`, `0x4e4955`, `0x4e8755`, `0x4f125f`) で、いずれも新規フォーム複製系 [部分確定]。

## 2. (b) BSFaceGenAnimationData の重み配列 — 配置・確保・writer・reader・タイミング

### 2.1 オブジェクト配置と vtable [確定(命令)]

- vtable `0xa6424c` の RTTI は `.?AVBSFaceGenAnimationData@@`（COL `0xabff6c` → TD `0xb11f44`）。ctor `0x54caf0` は `0x54cb2c c7 06 4c 42 a6 00 mov [esi],0xa6424c`。
- ctor が生成する `BSFaceGenKeyframeMultiple`（vtable `0xa644fc`, RTTI `.?AVBSFaceGenKeyframeMultiple@@`, size 0x14）は 4 カテゴリ × 3 系統 = 12 個。ctor の `0x54ea00` 呼出し（`push count; push type; lea ecx,[esi+off]; call 0x54ea00`）と実測配置:

```text
カテゴリ      型  count  A subobj           list1(0x10)  B subobj           C subobj(getter元)   list2(0x10)
expression     1   13   +0x10  (54cb32)     +0x24        +0x34 (54cb54)     +0x48 (54cb65)       +0x5c
modifier       2   17   +0x6c  (54cb82)     +0x80        +0x90 (54cbae)     +0xa4 (54cbc2)       +0xb8
phoneme        0   16   +0xc8  (54cbed)     +0xdc        +0xec (54cc18)     +0x100 (54cc2b)      +0x114
custom         3    1   +0x124 (54cc57)     +0x138       +0x148 (54cc83)    +0x15c (54cc97)      (なし)
```

- list1/list2 オブジェクトは vtable `0xa6423c` (`NiTPointerList<BSFaceGenKeyframe>`)、`[esi+off]=0xa6423c` + 3 dwords 0 で ctor が初期化 (`0x54cb45` 等)。なお v1004 の実命令で確認した **C subobj の位置は v1002 の「anim+0x48/+0xa4/+0x100/+0x15c」と一致**。A/B/C はそれぞれ異なる役割で、getter は C のみを読む [確定(命令)]。
- 各カテゴリの count は ctor の即値で固定（13/17/16/1; 動的確保でないため停止条件「配列サイズが動的」に該当しない）[確定(命令)]。

### 2.2 getter / setter スロットの実命令 [確定(命令)]

- getter は vtable `0xa6424c` の +0x54/+0x5c/+0x68/+0x70:
  - `+0x54 0x54bec0`: `0x54bec4 83 f8 0d cmp eax,0xd` / `0x54bec9 8b 51 48 mov edx,[ecx+0x48]` / `0x54becc 83 c1 48 add ecx,0x48` / `0x54bed0 8b 42 48 mov eax,[edx+0x48]` / `0x54bed3 ff d0 call eax`（subobj getter `0x54ea70`）。index>=13 は `fldz`。
  - `+0x5c 0x54bf10`: limit `0x11`=17、`mov edx,[ecx+0xa4]`, `add ecx,0xa4`。
  - `+0x68 0x54bf70`: limit `0x10`=16、`mov edx,[ecx+0x100]`。
  - `+0x70 0x54bfe0`: limit 1、`mov edx,[ecx+0x15c]`。
  - subobj getter `0x54ea70`: `0x54ea74 3b 41 10 cmp eax,[ecx+0x10]` / `0x54ea77 73 11 jae` / `0x54ea79 8b 49 0c mov ecx,[ecx+0xc]` / `0x54ea7c d9 04 81 fld [ecx+eax*4]`。
- setter は A subobj を書く（C ではない）: `+0x58 0x54bef0` (anim+0x10, limit13), `+0x64 0x54bf50` (anim+0x6c, limit17), `+0x6c 0x54bfb0` (anim+0xc8, limit16), `+0x74 0x54c020` (anim+0x124, limit1)。各関数は `8b 42 4c mov eax,[edx+0x4c]`（subobj setter `0x54a3e0`）を呼ぶ。
- subobj setter `0x54a3e0`: `0x54a3e4 3b 41 10 cmp eax,[ecx+0x10]` / `0x54a3e7 73 23 jae` / `0x54a3e9 8b 49 0c mov ecx,[ecx+0xc]` / `0x54a3ef 8d 0c 81 lea ecx,[ecx+eax*4]` / 旧値比較 (`0x54a3f8..0x54a401`) / `0x54a403 d9 19 fstp DWORD PTR [ecx]` / `0x54a405 b0 01 mov al,1`（同値なら書かず al=0）。**配列への唯一の単一要素 store 命令**。
- その他の subobj vtable (0xa644fc): `+0x08 0x54e560` SetType, `+0x0c 0x54e970` GetDefault (fld [ecx+8]), `+0x10 0x54e580` SetDefault, `+0x14 0x54f350` list へ keyframe 追加, `+0x1c 0x54ec30` 補間/blend, `+0x20 0x54e5b0` reset/fill 補助, `+0x28 0x54e630` CopyFrom, `+0x2c 0x54e6c0` 全要素同一判定, `+0x30 0x54e770` 最大値, `+0x34 0x54e7c0`, `+0x38 0x54e800`, `+0x3c 0x54f170`、`+0x48 0x54ea70` getter、`+0x4c 0x54a3e0` setter、`+0x50 0x780d10` GetCount (`mov eax,[ecx+0x10]`)、`+0x58 0x54e860` resize/fill。

### 2.3 配列の確保箇所・サイズ [確定(命令)]

- ctor の 12 回の `0x54ea00(count, type)`（上表のアドレス）→ `0x54ea3a 6a 01 push 1` / `0x54ea3c 51 push ecx` (count) / `0x54ea4f e8 0c fe ff ff call 0x54e860`。
- `0x54e860` (subobj +0x58): `0x54e86d 3b 7d 10 cmp edi,[esi+0x10]`（同 count なら不変）、変更時 `0x54e87a call 0x401f20`（旧配列 free）、`0x54e894 mov edx,4; mul edx` で `count*4` を計算、`0x54e8a3 e8 58 36 eb ff call 0x401f00`（heap alloc / operator new[] 相当）、`0x54e8ae 89 46 0c mov [esi+0xc],eax` にデータポインタ保存、`0x54e8b1 call 0x54f630(ptr,count,flag)`。ctor は flag=1 なので `0x54f648..0x54f653` で `memset(ptr,0,count*4)`（`0x54f653 call 0x981630`）。flag=0 は `0x54f661..0x54f666` で `0x7f7fffff` (+FLT_MAX) を `rep stosd`。
- 確保サイズ:
  - expression: 13 floats = 52 B × 3 本 = 156 B
  - modifier: 17 floats = 68 B × 3 = 204 B
  - phoneme: 16 floats = 64 B × 3 = 192 B
  - custom: 1 float = 4 B × 3 = 12 B
  - 合計 12 配列 / 564 B（オブジェクト本体 0x1e0 B は 0x52df2f で `FUN_00401f00(0x1e0)` 後に `0x54caf0`; `0x52df33`）。
- クローン確保: `FUN_0054d2c0` は 0x1e0 B 確保→`0x54caf0` (0x54d30a) の後、12 subobject 全てを `0x54eaa0` で複製する（0x54d451, 0x54d4b3, 0x54d553, 0x54d5f6, 0x54d699, 0x54d743, 0x54d7ef, 0x54d897 等; 残りは 0x54d9xx-0x54dbxx）。`0x54eaa0` は対象 count で `0x54e860` (0x54eb31) を呼んで確保し、`0x54eb40..0x54eb79` で source の `+0x48` getter → dest の配列へ直接 store (`0x54eb6d d9 19 fstp [ecx]`)。呼出元は FUN_00525a70 の `0x525cc6` / `0x525efb`（NPC 頭部複製時）[確定(命令)]。
- 付随: 独立ターゲット `anim+0xc` は vtable +0xcc `0x549910` / +0xc8 `0x5499e0` が `0x54ea00(1,0xd)` で type1/count13 の BSFaceGenKeyframeMultiple を遅延確保する [確定(命令)]（`0x5499e0` 内 `call 0x54ea00`、`0x549910` も同様; これは A/B/C とは別の expression ターゲットで getter 配列ではない）。

### 2.4 getter 戻り値の読み手（全列挙） [確定(命令)]

- `FUN_0055d1b0` の 4 ヘルパ（BSFaceGenNiNode の per-frame 頂点モーフ適用）:
  - `FUN_0055c850`: `0x55c863 mov edx,[eax+0x9c]`（node animData getter）→ `0x55c869 call edx` → `0x55c871 8b 42 54 mov eax,[edx+0x54]` → `0x55c875 ff d0 call eax`（expression getter）。戻り float を `0x55c87b fldz` / `0x55c87d fld [esp+0x10]` 等で `0 < w <= 1` 判定し、morph 適用 (`vtable+4`) へ渡す [v1002 §3.2 と一致]。
  - `FUN_0055c900`: node+0x9c → `animData+0x5c` (modifier getter) を 5 箇所: `0x55c952` (`push 0xb` index11), `0x55c95e` (`push 0x8` index8)、`0x55c9ac`, `0x55c9bc`, `0x55c9f0`（`mov edx,[eax+0x5c]`）。17 要素のうち特定 index を直接読む枝と汎用ループ [確定(命令)]。
  - `FUN_0055caa0`: node+0x9c → `0x55cac1 8b 42 68 mov eax,[edx+0x68]` → call（phoneme getter）。16 要素。
  - `FUN_0055cb50`: node+0x9c → `0x55cb5f 8b 42 70 mov eax,[edx+0x70]` / `0x55cb62 6a 00 push 0` / call（custom getter index 0）。
  - `FUN_0055d1b0` 自身の直接読み: `0x55d3ae call 0x55caa0`, `0x55d3c3 call 0x55c850`, `0x55d3cf call 0x55c900`, `0x55d3db call 0x55cb50` の順で呼び、さらに `0x55d40d..0x55d420` で node+0x9c → `animData+0x5c` を index 0 で読み (`push 0; call`)、`0x55d422 fcomp DWORD PTR [0xa2faa8]` で閾値判定。`0x55d48b` では `animData+0x78` (`0x549100`) を `(float 0.0, 1,1,1,1,0)` で呼ぶ [確定(命令)]。
- `FUN_0055d8c0` (BSFaceGenNiNode vtable +0x18): node+0x9c → `0x55ddfa` / `0x55de19` で `animData+0x5c` を index 0..16 ループで読み、`0x55deb8` / `0x55ded7` で `animData+0x68` を index 0..15 ループで読む。値は `0xa3a5b0` の閾値と比較後 `0x70fb90` へ渡し、`0xb12028` (17 名) / `0xb12070` (16 名) の文字列テーブルを index して NiNode 側へ登録する経路。getter 戻り値の読み手 [確定(命令)]。
- `FUN_0054a0b0` (animData 内部; `0x54c6b0` から `0x55d4c0` が毎フレーム呼ぶ): `0x54a0c4 mov eax,[edi]` / `0x54a0c6 mov edx,[eax+0x54]` / `0x54a0cc call edx` を `i=-1..12` の 14 回ループし（-1 は getter 範囲外で 0）、`0 < w <= 1` の最大値 index を返す（expression getter 読み）。`0x54a0b0` は `0x54c6b0` の `call 0x54a0b0` (0x54c6c8) から、`0x54c6b0` は `0x55d4c0` の `0x55d7d3 call 0x54c6b0` から呼ばれる [確定(命令)]。
- getter 経由ではない C 配列の直接読:
  - `vtable +0x60 0x54a540`: `0x54a543 mov eax,[ecx+0xa4]` / `0x54a549 mov edx,[eax+0x48]` / `0x54a553 push 0x10` / `0x54a557 call edx`、同様に index `0xf` (`0x54a562 push 0xf` / `0x54a566 call edx`)、`0xe` (`0x54a571 push 0xe` / `0x54a575 call edx`) を subobj getter `0x54ea70` で読む（modifier C 上位3要素）。
- 除外確認: node+0x9c パターンで他に見つかった `0x75e092 (+0x54)`, `0x7f1d33 (+0x68)`, `0x9a224e (+0x68)` 等は receiver が別クラス（`0x75e040` は自 vtable+0x54 への tail jmp、0x7f1ce0 は自クラス +0x9c/+0x68/+0x98、0x9a21d0 も別クラス）で animData ではない [確定(命令)]。

### 2.5 getter 元配列 (C subobject) への store — writer 全列挙 [確定(命令)] / [部分確定]

- 通常 per-frame 更新: **`0x54c090` (BSFaceGenAnimationData vtable +0xdc)**
  - 呼出元: `0x55d4c0` (BSFaceGenNiNode の NiNode::vtable+0x60 オーバーライド) 内 `0x55d63b 8b 92 dc 00 00 00 mov edx,[edx+0xdc]` / `0x55d64f call edx`。dt は `0x55d615 mov ecx,[0xb39db0]` / `0x55d61b sub ecx,[0xb39db4]` / `0x55d62d jge` 補正 / `0x55d635 fmul qword ptr [0xa30e40]` で算出。実行条件: `[ebp+0x106]!=0` かつ `[anim+0x1d5]!=0`（`0x55d5d5..0x55d5eb`; ctor が `0x54cd37 c6 86 d5 01 00 00 01` で 1 初期化、`0x55d88c c6 ... d5 01 00 00 01` でも 1）。gate 不成立時は `animData +0x8c (0x54c050)` の flag を読むだけ [確定(命令)]。
  - `0x54c090` 内の書き込み:
    - expression C (`+0x48`): `0x54c123` で `anim+0x48.subobj.vtable+0x28 (=0x54e630 CopyFrom)` を A (`anim+0x10`) を引数に call; `0x54c13f` で `+0x1c (=0x54ec30 blend)` を B (`anim+0x34`) を引数に call; 別枝 `0x54c160` で `+0x28` を B に call。入力 A は `0x54c0cf` の `anim+0x10.vtable+0x3c (=0x54f170)` が `anim+0xc` から更新、B は `0x54c0e7 call 0x54ba90(time, list +0x24, B+0x34, 1)` が list+0x24 を評価して更新。`0x54f170` は `0x54f2fa call [vtable+0x4c]` で A 配列に書き込む。`0x54ba90` は `0x54bb69` で target の `+0x1c (0x54ec30)` を呼ぶ。
    - modifier C (`+0xa4`): `0x54c1c8` で `+0x28` を A (`anim+0x6c`) に、`0x54c1e3` で `+0x1c` を B (`anim+0x90`) に call; 別枝 `0x54c32b` で `+0x28` を B に call。入力 A は `0x54c17b call 0x54ba90(time, list+0x5c, A+0x6c, 0)`, B は `0x54c19f call 0x54ba90(time, list+0x80, B+0x90, 1)`。
    - phoneme C (`+0x100`): `0x54c24f` で `+0x28` を A (`anim+0xc8`) に、`0x54c26a` で `+0x1c` を B (`anim+0xec`) に call; 別枝 `0x54c350` で `+0x28` を B に call。入力 A は `0x54c202 call 0x54ba90(time, list+0xb8, A+0xc8, 0)`, B は `0x54c226 call 0x54ba90(time, list+0xdc, B+0xec, 1)`。
    - custom C (`+0x15c`): `0x54c2d7` で `+0x28` を A (`anim+0x124`) に、`0x54c2f2` で `+0x1c` を B (`anim+0x148`) に call; 別枝 `0x54c375` で `+0x28` を B に call。入力 A は `0x54c289 call 0x54ba90(time, list+0x114, A+0x124, 0)`, B は `0x54c2ab call 0x54ba90(time, list+0x138, B+0x148, 1)`。
    - `0x54e630` (CopyFrom) は `0x54e6af` で target の `vtable+0x4c` (`0x54a3e0`) を全 index について呼び、`0x54ec30` (blend) も `0x54edf3..0x54edfd` で `vtable+0x4c` を呼ぶ。最終的な配列 store はすべて `0x54a403 fstp DWORD PTR [ecx]`。
    - `0x54c090` の後半は自動 keyframe 注入も行う: `0x54c3c9..0x54c50e` で `0xb39ad0/d8/e0/e8` の時刻・乱数から blink 系 17 float を作り vtable `+0xa4` (`0x54a8a0`) を `0x54c494/0x54c4d0/0x54c50c` で呼ぶ; `0x54c565..0x54c5ae` で vtable `+0xb0` (`0x5498c0`) による list クリア + vtable `+0xc4` (`0x54abc0`) による custom keyframe 追加を行う [部分確定: 自動注入のゲーム的意味]。
- 初期化/リセット writer: **`0x549100` (vtable +0x78)**
  - 呼出: `0x55d48b` (`0x55d1b0` 内), `0x5495d1` / `0x54961d` (`0x549590` vtable +0x9c 内), `0x5261a3` (`FUN_00525a70` の animData 付替え直後)。
  - C subobject に対し `0x549177` で `vtable+0x10` (`0x54e580` SetDefault(0.0))、`0x549182` / `0x5491b1` で `vtable+0x20` (`0x54e5b0`) を呼ぶ。`0x54e5b0` は最終的に `vtable+0x58` (`0x54e860`) を呼び、flag=1 で `0x54f630` の `memset(...,0)` を再実行する（配列全消去）。modifier C はさらに `0x5491c9` と `0x5491da` で `vtable+0x4c` (`0x54a3e0`) を index 0, 1 に 1.0 で呼ぶ [確定(命令)]。
- 複製 writer: `FUN_0054d2c0` が 12 subobject を `0x54eaa0` で複製（`0x54eb6d` の直接 store）。呼出は `FUN_00525a70` の 2 箇所のみ [確定(命令)]。
- その他:
  - `0x54cdd0` (vtable +0xd8) は stack 上の一時 `BSFaceGenKeyframeMultiple` へ `0x54d1b9/0x54d1f1/0x54d234` で `0x54a3e0` を直接 call するが、対象は一時オブジェクトであり live な animData の C 配列ではない。文字列パース後 `0x54c9c0` (0x54d24e) で B/list 側へ反映する [確定(命令) / 部分確定: 入力文字列の用途]。
  - `0x54a6a0` (vtable +0xa0) は phoneme 16 floats を、`0x54a8a0` (vtable +0xa4) は modifier 17 floats を、それぞれ一時 `BSFaceGenKeyframeMultiple` に詰めて `0x54f350` で list (`+0xb8` / `+0x5c`) へ追加する writer。C を直接は書かず、次回 `0x54c090` 評価で C に反映される [確定(命令)]。
  - `0x54f170` (A 更新)、`0x54ba90` (B 更新)、`0x54ec30` (blend) はすべて subobj setter `0x54a3e0` 経由。A/B への別経路: `0x54e630` CopyFrom が A/B/C いずれにも使われ得るが、per-frame の `0x54c090` では C の更新にのみ使う [確定(命令)]。
- setter wrapper `+0x58/+0x64/+0x6c/+0x74` (A 書き込み) は EXE .text 内に直接 call 0 件。node+0x9c 経由の vtable dispatch も検出されず、呼出元は [部分確定]（未検出）。C の writer は上記 `0x54c090` / `0x549100` / clone `0x54eaa0` で全列挙できた [確定(命令)]。

### 2.6 更新タイミングの確定 [確定(命令)]

- `BSFaceGenNiNode` vtable `0xa64f5c` の slot `+0x60` は `0x55d4c0`、親 `NiNode` vtable `0xa7e38c` の同一 slot `+0x60` は `0x70a0d0`（`find_vt` で RTTI `. ?AVNiNode@@` / `.?AVBSFaceGenNiNode@@` を確認）。`0x55d4c0` は先頭で `[ebp+0x18]&1` を見て早期に `0x70a0d0` を呼ぶ分岐を持ち、`0x55d4c0` が `NiNode::vtable+0x60` のオーバーライドであることは確定。
- `0x55d4c0` は同ルーチン内で:
  1. `0x55d4f1..0x55d506`: animData の `+0x98` (`0x54c080`) を読む。
  2. `0x55d575..0x55d64f`: `node+0x106` と `anim+0x1d5` が真なら `anim+0x94` (`0x54c070` flag clear) を呼び、フレーム時間差から dt を作って **`animData.vtable+0xdc` (`0x54c090`) を毎回呼ぶ**。dt は `0x55d615..0x55d635` の `(0xb39db0 - 0xb39db4) * [0xa30e40]`。
  3. `0x55d70f..0x55d748`: animData の `+0x60` (`0x54a540`) 等を呼ぶ。
  4. `0x55d7d3 call 0x54c6b0`（`0x54a0b0`→expression getter +0x54 を読む head/eye 更新）。
  5. `0x55d810..0x55d85f`: 条件付きで `0x55d1b0`（getter 群を読んでモーフ適用）を呼ぶ。
  6. `0x55d879 call 0x70a0d0`（base NiNode Update）→ `0x55d88c mov byte [anim+0x1d5],1`。
- したがって **重み C 配列の通常更新は「毎フレーム」**。正確には「シーングラフが BSFaceGenNiNode の vtable+0x60 (NiNode Update スロット) を呼ぶたび」で、`0x55d4c0` 内の dt 付き `animData.vtable+0xdc` (`0x54c090`) 呼出が keyframe 評価 (list→A/B) と C 配列合成を行い、同じ `0x55d4c0` 末尾の `0x55d1b0` が getter 経由で適用する。`+0xa0/+0xa4/+0xa8/+0xac/+0xc4/+0xc8/+0xcc/+0xd0` は即時 C 書き込みではなく「keyframe list / expression target の投入」で、次フレームの `0x54c090` で反映される [確定(命令)]。
- ctor 直後は C 配列は 0 初期化 (`0x54f630` memset)。init 時に `0x549100` が resets/flag 設定を行う [確定(命令)]。

## 3. 停止条件・未確認

- 停止条件該当有無: **該当なし**。
  - (a): 0x52c870 の呼出元は静的走査で 0 件。同一フィールドの読み手は RACE SNAM/NPC FNAM で 1 系統、3 系統以上に割れない。
  - (b): getter 元配列は ctor 固定 count (13/17/16/1) の 12 配列で、サイズ動的でない。呼出チェーンは `NiNode::vtable+0x60 (0x55d4c0) → animData vtable+0xdc (0x54c090) → subobj setter (0x54a3e0)` と 3 段で到達し、それ以上追えなくなっていない。
- 部分確定 / 未確定:
  - animData の list 投入系 (`+0xa0 0x54a6a0`, `+0xa4 0x54a8a0`, `+0xa8 0x549640`, `+0xac 0x549750`, `+0xc4 0x54abc0`, `+0xc8 0x5499e0`, `+0xcc 0x549910`, `+0xd0 0x549b00`, `+0xd8 0x54cdd0`) の外部呼出元の全列挙は未実施 [部分確定]。本レポートでは C 配列への writer 経路として `0x54c090` / `0x549100` / clone を確定した。
  - setter wrapper `+0x58/+0x64/+0x6c/+0x74` (A 書き込み) の呼出元は node+0x9c 経路・直接 call では 0 件 [部分確定]。
  - `0x54e5b0` / `0x54ee30` の厳密な用途（reset/fill 補助・blend 詳細）の全分岐解析は一部 [部分確定]。
  - TESRace の比較 +0xb8 の設計意図 (Construction Set/編集用 API か) は [推定]。EXE 外モジュールからの vtable 呼出は [未確定]。
