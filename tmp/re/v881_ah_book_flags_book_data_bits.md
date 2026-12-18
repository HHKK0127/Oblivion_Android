id: v881
title: v881 レーン AH — BOOK DATA フラグ全ビット調査（read-only）
claim: v881 レーン AH — BOOK DATA フラグ全ビット調査（read-only）
status: hypothesis
kind: 推測
targets: 0x596067, 0xb084f0, 0x565be0, 0x5e9832, 0x46bda0, 0x596020, 0x5e4440, 0x5e9830, 0x646600, 0xFAE, 0xFB1, 0xa6e344
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "UESP MFF（`uesp-mff-book.md` DATA 節）: `DATA required: Book data (10 bytes)` / `Flags 1 (byte)` `0x0001 = Scroll` `0x0002 = Can't be taken` / `Teaches 1 (byte)` `Set to 0xFF if no skill is taught` / `Value 4` / `Weight 4 (float)`。"}
  - {target: -, status: hypothesis, text: "teaches values: 0..20 と 255 の 22 種（skill books 110、残り 777 が 0xFF）"}
  - {target: -, status: hypothesis, text: "bit 8..15 Teaches（符号付き 1 B、0xFF=none）"}
  - {target: -, status: hypothesis, text: "### 2. クラス同定（+0x88 が BOOK の DATA flags である根拠）"}
  - {target: -, status: hypothesis, text: "- RTTI: `.data` 0xb084f0+8 = `. ?AVTESObjectBOOK@@`（type descriptor 本体が 0xb084f0）。`push 0xb084f0` は `TESObjectBOOK` への `__RTDynamicCast`（0x9832e6）で 24 箇所。"}
  - {target: -, status: hypothesis, text: "- record type enum: `.data` 0xb05e00 以降の {id, nameptr, 0} 12 B 表で `0x15 = BOOK`。ランタイムのフォーム型 byte（`[form+4]`）も `0x15`（0x5c2256 `cmp eax,0x15` → 直後に TESObjectBOOK キャスト）。"}
  - {target: -, status: hypothesis, text: "- BOOK クラス本体（0x4b5xxx クラスタ）:"}
  - {target: -, status: hypothesis, text: "- ctor `0x4b59f0`: `mov BYTE PTR [esi+4],0x15`（0x4b5ad9）→ `mov WORD PTR [esi+0x88],di`（di=0, 0x4b5add）→ `mov BYTE PTR [esi+0x89],0xff`（0x4b5ae6）。"}
  - {target: -, status: hypothesis, text: "- dtor `0x4b58c0` / deleting dtor `0x4b5b10`。"}
  - {target: -, status: hypothesis, text: "- Clear `0x4b53b0`: `mov WORD PTR [esi+0x88],0x0`（0x4b53b3）、`[esi+0x89]=0xff`（0x4b53bc）。"}
  - {target: -, status: hypothesis, text: "- Load `0x4b5440`（primary vtable 0xa44454 slot 7）: DATA は `push 0x2` / `lea eax,[esi+0x88]` / `call 0x46bda0`（0x4b54c1-0x4b54cd）。helper 0x46bda0 は subrecord 長と count の min を memcpy するので、**エンジンが +0x88 に取るのは DATA 先頭 2 B（Flags, Teaches）だけ**。"}
  - {target: -, status: hypothesis, text: "- Copy `0x4b5640`: `mov ax,WORD PTR [esi+0x88]` → `mov WORD PTR [edi+0x88],ax`（WORD 単位）。"}
  - {target: -, status: hypothesis, text: "- Compare `0x4b5690`: `movzx eax,BYTE PTR [edi+0x88]` vs `[esi+0x88]`、次に `+0x89` を比較（flags→teaches の順）。"}
  - {target: -, status: hypothesis, text: "- Init `0x4b5260`: `push 0x2 / lea eax,[esi+0x88] / call 0x46bbb0`（2 B フィールド登録）。"}
  - {target: -, status: hypothesis, text: "`test BYTE PTR [reg+0x88], …` の全数（バイナリの LE 検索: `f6 {80,81,82,83,85,86,87} 88 00 00 00 imm8`）:"}
  - {target: -, status: hypothesis, text: "imm ヒストグラム: {0x1: 13, 0x2: 3} 計 16（imm 4/8/16/32/64/128 は 0）"}
  - {target: -, status: hypothesis, text: "別途 `test BYTE PTR [esi+0x88],bl`（bl=1）が 1 件（0x5e9832）= bit0"}
  - {target: -, status: hypothesis, text: "4b5743 test [esi+0x88],1 BOOK 本体 0x4b5720（vtable 0xa44520） Activate: Scroll かつ ENAM(+0x64)!=0 → 魔法巻物分岐"}
  - {target: -, status: hypothesis, text: "595f79 test [eax+0x88],1 ; eax=[edi+0x34] BookMenu（+0x34 は 0x596320 でブックを格納） UI イベント 0x1a/0x1c の分岐"}
  - {target: -, status: hypothesis, text: "59604d test [ebp+0x88],1 BookMenu::Open 0x596020 の book 引数 trait 0xFAE に 1.0/2.0（画面モード）"}
  - {target: -, status: hypothesis, text: "5960a5 test [ebp+0x88],2 同上（bit1） trait 0xFB1 に 1.0/2.0"}
  - {target: -, status: hypothesis, text: "5963df test [edx+0x88],1 ; edx=[ebx+0x34] BookMenu UI イベント 0x19/0x1b の分岐"}
  - {target: -, status: hypothesis, text: "598012 test [eax+0x88],1 cast<TESObjectBOOK> @0x597f5c 価値計算: Scroll+ENAM で魔法扱い"}
  - {target: -, status: hypothesis, text: "5a9f03 test [ebp+0x88],1 cast<TESObjectBOOK> @0x5a9eaa 同上（別 UI 経路）"}
  - {target: -, status: hypothesis, text: "5b2ccd test [eax+0x88],1 cast<TESObjectBOOK> @0x5b2cbd プレイヤー所持品走査"}
  - {target: -, status: hypothesis, text: "5b3a79 test [eax+0x88],1 cast<TESObjectBOOK> @0x5b3a60 一覧走査 → 0x5c25c0(book)"}
  - {target: -, status: hypothesis, text: "5c1b29 test [eax+0x88],1 cast<TESObjectBOOK> @0x5c1b1d 所持品フィルタ"}
  - {target: -, status: hypothesis, text: "5c1e15 test [eax+0x88],1 cast<TESObjectBOOK> @0x5c1e05 型 0x15 分岐内"}
  - {target: -, status: hypothesis, text: "5c2276 test [eax+0x88],1 cast<TESObjectBOOK> @0x5c226a 所持品処理"}
  - {target: -, status: hypothesis, text: "5e444c test [edi+0x88],1 関数 0x5e4440（vtable 0xa6e344/0xa6ff6c/0xa713c4） 使用/装備系: Scroll+ENAM"}
  - {target: -, status: hypothesis, text: "5e9832 test [esi+0x88],bl（bl=1） 関数 0x5e96e0 の form type 0x15 ケース（jump table 0x5e997c index 2 → 0x5e9830） 起動時テキスト分岐"}
  - {target: -, status: hypothesis, text: "4b587b test [esi+0x88],2 BOOK 本体（上記 Activate の続き） Can't be taken なら取得/消去処理を飛ばす"}
  - {target: -, status: hypothesis, text: "5960a5 test [ebp+0x88],2 BookMenu::Open 0x596020 trait 0xFB1 に 1.0/2.0"}
  - {target: -, status: hypothesis, text: "646717 test [eax+0x88],2 関数 0x646600、直前に [eax+4]==0x15 比較 ドロップ/取り出し可否（0 を代入）"}
  - {target: -, status: hypothesis, text: "4b52b1/4b54c3 lea [esi+0x88]（2 B 登録/ロード）"}
  - {target: -, status: hypothesis, text: "4b53b3 mov WORD [esi+0x88],0"}
  - {target: -, status: hypothesis, text: "4b566e/4b5675 mov ax,WORD [..+0x88] → mov WORD [..+0x88],ax（CopyData）"}
  - {target: -, status: hypothesis, text: "4b5add mov WORD [esi+0x88],di（di=0、ctor）"}
  - {target: -, status: hypothesis, text: "### 4. Teaches（+0x89）を読む site と範囲"}
  - {target: -, status: hypothesis, text: "mov al,BYTE [ecx+0x89] / cmp al,0xff / je → return -1"}
  - {target: -, status: hypothesis, text: "else 0x565be0(2, al) … 戻り値はアクター値 index"}
  - {target: -, status: hypothesis, text: "4b53ff Load 直後の正規化（0x4b53e0 内）"}
  - {target: -, status: hypothesis, text: "movzx eax,BYTE [esi+0x89] / cmp al,0xff / je skip"}
  - {target: -, status: hypothesis, text: "0x565be0(2, al) → eax、cmp eax,0xc / jl → [esi+0x89]=0xff"}
  - {target: -, status: hypothesis, text: "cmp eax,0x21 / jle ok / else [esi+0x89]=0xff"}
  - {target: -, status: hypothesis, text: "4b5330/4b5370 &[esi+0x89] を 0x45b9a0 / 0x4534d0 へ渡す（変更通知）"}
  - {target: -, status: hypothesis, text: "4b53b3/4b541f/4b5869/4b5ae6 0xff を書く（Clear / 正規化 / Activate / ctor）"}
  - {target: -, status: hypothesis, text: "`0x565be0(arg0, idx)` はアクター値変換で、case 2 のみ `movsx eax,BYTE [esp+8]` + `add eax,0xc`（0x565bff-0x565c07）。つまり **teaches は符号付き 1 B のスキル番号（0..20）で、actor value 12..32 に写像**。0xFF は -1 → 11 になり 0xc 未満なので正規化で 0xFF に戻る。エンジンが受理するのは AV 0xC..0x21（＝ teaches 0..21）だが、実データは 0..20 と 0xFF のみ（110 冊が 0..20）。"}
  - {target: -, status: hypothesis, text: "if (flags & 0x01 && data->size() >= 8) {"}
  - {target: -, status: hypothesis, text: "- 実測: `+4` 読みが 0 でないレコードは 548/887。例: weight 0.1 の書物は `read@+4 = 0xCCCD0000`（Value=0 の上位 0x0000 + float 0x3DCCCCCD の下位 0xCCCD）。"}
  - {target: -, status: hypothesis, text: "- 結果: Scroll（flags bit0=1、598 件）だけが `teachesSkillID` に無意味な値を得て、skill book（flags=0、teaches=0x00..0x14）は `teachesSkillID` を読まない。"}
  - {target: -, status: hypothesis, text: "`v191_engine_gameplay_residuals.md:175` の「**0x596067**: `test byte [ebp+0x88],1`」は site の取り違え。実命令は **0x59604d** が `test BYTE PTR [ebp+0x88],0x1`、**0x596067** は同じ基本ブロックの `push 0xfae`（`SetTraitFloat` の trait id）。0x5960a5 が bit1。"}
  - {target: -, status: hypothesis, text: "- 条件2「0x1 と 0x2 を読む site を実命令で。0x596067 以外にあるか」: **PASS**（bit0 13 件、bit1 3 件を上表に列挙。0x596067 はテストではない）"}
  - {target: -, status: hypothesis, text: "- 条件3「Teaches を読む site とスキル index の範囲」: **PASS**（0x4b52d0 / 0x4b53ff、teaches 0..20 + 0xFF、AV 12..33 受理）"}
  - {target: -, status: hypothesis, text: "2. 同型命令の別クラス混入: `0x4191b6 test BYTE PTR [eax+0x88],0x1` は直前の `push 0xb036dc` が `. ?AVTESBipedModelForm@@` へのキャストで、BOOK ではない。同じ +0x88 でもクラスが違えば別メンバーであり、動的キャスト/型 byte 0x15 で BOOK と区別できている（BOOK 13 件のうち 12 件は 0xb084f0 キャストまたは BOOK クラスタ内、残り 0x5e9832 は form type 0x15 の jump table ケース）。"}
  - {target: -, status: hypothesis, text: "3. `0x5e9832` は imm ではなく `bl` マスクなので imm ヒストグラムには現れない。jump table（0x5e99a8 の byte 表、index 2 = type 0x15 → 0x5e9830）で BOOK ケースと確認した。"}
  - {target: -, status: hypothesis, text: "- メモリ上で Value/Weight がどの基本クラス subobject（+0x70/+0x78）に入るかは、GetValue 0x4b52f0 が +0x70 を参照するところまで確認。base class の Load 関数が DATA offset 2/6 を読む命令列は未特定（ファイル上のレイアウトは 887 件で確認済み）。"}
  - {target: -, status: hypothesis, text: "- `0x5e4440` の 3 vtable（0xa6e344/0xa6ff6c/0xa713c4）の所有クラス名は未特定。+0x88,1 と +0x64 の組み合わせからの BOOK 判定。"}
  - {target: -, status: hypothesis, text: "- `0x646717` の関数 0x646600 の上位呼び出し（ドロップ/取出し UI のどこか）は未特定。"}
  - {target: -, status: hypothesis, text: "- port 修正（別チケット・実装レーン）: `decodeBook` を `flags=DATA[0]`, `teaches=DATA[1]`（0xFF=none）, `value=u32@2`, `weight=f32@6` に直し、skill book 判定を `teaches != 0xFF` にする。`+4` 読みと `flags&1` 判定を削除。"}
  - {target: -, status: hypothesis, text: "- `docs/gotchas.md` 候補: 「TES4 BOOK の DATA は 10 B（Flags u8 / Teaches s8 / Value u32 / Weight f32）。エンジンは +0x88 に先頭 2 B だけを取る。+4 は Value 上位 + Weight 下位」。"}
値表: claims.tsv#44650-44710, targets.tsv

# v881 レーン AH — BOOK DATA フラグ全ビット調査（read-only）

対象: `Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` / dump `objdump_text.txt` md5 `e32d8669108dab85c334ce1a8d6f9f7c`（再生成なし）
一次資料: `uesp-mff-book.md`、`xedit-wbdefinitions-tes4.md`
port 参照のみ: `app/src/main/cpp/assets/esm_reader.cpp:1737`（編集なし）

## 事実

### 1. DATA の意味（一次資料 + 実データ）

xEdit（`wbDefinitionsTES4.pas` 相当、`xedit-wbdefinitions-tes4.md:2502-2515` 引用）:

```text
wbRecord(BOOK, 'Book', [
  ...
  wbStruct(DATA, '', [
    wbInteger('Flags', itU8, wbFlags(['Scroll', 'Can''t be taken'])),
    wbInteger('Teaches', itS8, wbSkillEnum),
    wbInteger('Value', itU32),
    wbFloat('Weight')
  ], cpNormal, True)
]);
```

UESP MFF（`uesp-mff-book.md` DATA 節）: `DATA required: Book data (10 bytes)` / `Flags 1 (byte)` `0x0001 = Scroll` `0x0002 = Can't be taken` / `Teaches 1 (byte)` `Set to 0xFF if no skill is taught` / `Value 4` / `Weight 4 (float)`。

実測（`/mnt/d/re/Oblivion.esm` を先頭から `BOOK` 4CC で走査し、record header 20 B 前提で subrecord をパース）:

```text
records 887
parsed with DATA: 887 DATA sizes: {10: 887}
flag byte counts {0: 280, 1: 598, 2: 1, 3: 8}
teaches values: 0..20 と 255 の 22 種（skill books 110、残り 777 が 0xFF）
```

DATA 実例（EDID, hex）:

```text
SE09RelmynaLog4       01 ff 00 00 00 00 cd cc cc 3d   flags=01 teaches=ff value=0  weight=0.1
SEBook16AccordsofMadnessV6  00 ff 05 00 00 00 00 00 80 3f   flags=00 teaches=ff value=5  weight=1.0
SKLxMysticism5        00 0c 19 00 00 00 00 00 80 3f   flags=00 teaches=0c value=25 weight=1.0
```

32 ビット読み（port の `flags` 4 B）で意味を持つのは次のとおり。値は byte 0..3。

```text
bit 0      Flags bit0 = Scroll             （実データ 598/887 で 1）
bit 1      Flags bit1 = Can't be taken     （実データ 1+8=9 件で 1）
bit 2..7   Flags bit2..7 = 未使用/未命名   （実データで 0 のみ。exe にテスト 0 件）
bit 8..15  Teaches（符号付き 1 B、0xFF=none）
bit 16..31 Value の下位 16 ビット（Value は offset 2 の u32）
```

### 2. クラス同定（+0x88 が BOOK の DATA flags である根拠）

- RTTI: `.data` 0xb084f0+8 = `. ?AVTESObjectBOOK@@`（type descriptor 本体が 0xb084f0）。`push 0xb084f0` は `TESObjectBOOK` への `__RTDynamicCast`（0x9832e6）で 24 箇所。
- record type enum: `.data` 0xb05e00 以降の {id, nameptr, 0} 12 B 表で `0x15 = BOOK`。ランタイムのフォーム型 byte（`[form+4]`）も `0x15`（0x5c2256 `cmp eax,0x15` → 直後に TESObjectBOOK キャスト）。
- BOOK クラス本体（0x4b5xxx クラスタ）:
  - ctor `0x4b59f0`: `mov BYTE PTR [esi+4],0x15`（0x4b5ad9）→ `mov WORD PTR [esi+0x88],di`（di=0, 0x4b5add）→ `mov BYTE PTR [esi+0x89],0xff`（0x4b5ae6）。
  - dtor `0x4b58c0` / deleting dtor `0x4b5b10`。
  - Clear `0x4b53b0`: `mov WORD PTR [esi+0x88],0x0`（0x4b53b3）、`[esi+0x89]=0xff`（0x4b53bc）。
  - Load `0x4b5440`（primary vtable 0xa44454 slot 7）: DATA は `push 0x2` / `lea eax,[esi+0x88]` / `call 0x46bda0`（0x4b54c1-0x4b54cd）。helper 0x46bda0 は subrecord 長と count の min を memcpy するので、**エンジンが +0x88 に取るのは DATA 先頭 2 B（Flags, Teaches）だけ**。
  - Copy `0x4b5640`: `mov ax,WORD PTR [esi+0x88]` → `mov WORD PTR [edi+0x88],ax`（WORD 単位）。
  - Compare `0x4b5690`: `movzx eax,BYTE PTR [edi+0x88]` vs `[esi+0x88]`、次に `+0x89` を比較（flags→teaches の順）。
  - Init `0x4b5260`: `push 0x2 / lea eax,[esi+0x88] / call 0x46bbb0`（2 B フィールド登録）。

`test BYTE PTR [reg+0x88], …` の全数（バイナリの LE 検索: `f6 {80,81,82,83,85,86,87} 88 00 00 00 imm8`）:

```text
imm ヒストグラム: {0x1: 13, 0x2: 3}  計 16（imm 4/8/16/32/64/128 は 0）
別途 `test BYTE PTR [esi+0x88],bl`（bl=1）が 1 件（0x5e9832）= bit0
```

### 3. ビットごとの site と用途

bit0 = Scroll（BOOK 13 件）

```text
site     命令                                        同定根拠                                   用途
4b5743   test [esi+0x88],1                          BOOK 本体 0x4b5720（vtable 0xa44520）      Activate: Scroll かつ ENAM(+0x64)!=0 → 魔法巻物分岐
595f79   test [eax+0x88],1 ; eax=[edi+0x34]         BookMenu（+0x34 は 0x596320 でブックを格納） UI イベント 0x1a/0x1c の分岐
59604d   test [ebp+0x88],1                          BookMenu::Open 0x596020 の book 引数        trait 0xFAE に 1.0/2.0（画面モード）
5960a5   test [ebp+0x88],2                          同上（bit1）                                trait 0xFB1 に 1.0/2.0
5963df   test [edx+0x88],1 ; edx=[ebx+0x34]         BookMenu                                    UI イベント 0x19/0x1b の分岐
598012   test [eax+0x88],1                          cast<TESObjectBOOK> @0x597f5c               価値計算: Scroll+ENAM で魔法扱い
5a9f03   test [ebp+0x88],1                          cast<TESObjectBOOK> @0x5a9eaa               同上（別 UI 経路）
5b2ccd   test [eax+0x88],1                          cast<TESObjectBOOK> @0x5b2cbd               プレイヤー所持品走査
5b3a79   test [eax+0x88],1                          cast<TESObjectBOOK> @0x5b3a60               一覧走査 → 0x5c25c0(book)
5c1b29   test [eax+0x88],1                          cast<TESObjectBOOK> @0x5c1b1d               所持品フィルタ
5c1e15   test [eax+0x88],1                          cast<TESObjectBOOK> @0x5c1e05               型 0x15 分岐内
5c2276   test [eax+0x88],1                          cast<TESObjectBOOK> @0x5c226a               所持品処理
5e444c   test [edi+0x88],1                          関数 0x5e4440（vtable 0xa6e344/0xa6ff6c/0xa713c4） 使用/装備系: Scroll+ENAM
5e9832   test [esi+0x88],bl（bl=1）                  関数 0x5e96e0 の form type 0x15 ケース（jump table 0x5e997c index 2 → 0x5e9830） 起動時テキスト分岐
```

bit1 = Can't be taken（BOOK 3 件）

```text
site     命令                     同定根拠                                 用途
4b587b   test [esi+0x88],2        BOOK 本体（上記 Activate の続き）         Can't be taken なら取得/消去処理を飛ばす
5960a5   test [ebp+0x88],2        BookMenu::Open 0x596020                   trait 0xFB1 に 1.0/2.0
646717   test [eax+0x88],2        関数 0x646600、直前に [eax+4]==0x15 比較    ドロップ/取り出し可否（0 を代入）
```

フィールド単位（ビットではなく 2 B 全体）のアクセス:

```text
4b52b1/4b54c3  lea [esi+0x88]（2 B 登録/ロード）
4b53b3         mov WORD [esi+0x88],0
4b566e/4b5675  mov ax,WORD [..+0x88] → mov WORD [..+0x88],ax（CopyData）
4b56c8/4b56cf/4b56da  movzx byte（CompareData。flags→teaches の順）
4b5add         mov WORD [esi+0x88],di（di=0、ctor）
```

### 4. Teaches（+0x89）を読む site と範囲

```text
4b52d0  TESObjectBOOK::GetTeachesSkill
        mov al,BYTE [ecx+0x89] / cmp al,0xff / je → return -1
        else 0x565be0(2, al)          … 戻り値はアクター値 index
4b53ff  Load 直後の正規化（0x4b53e0 内）
        movzx eax,BYTE [esi+0x89] / cmp al,0xff / je skip
        0x565be0(2, al) → eax、cmp eax,0xc / jl → [esi+0x89]=0xff
        cmp eax,0x21 / jle ok / else [esi+0x89]=0xff
4b5330/4b5370  &[esi+0x89] を 0x45b9a0 / 0x4534d0 へ渡す（変更通知）
4b53b3/4b541f/4b5869/4b5ae6  0xff を書く（Clear / 正規化 / Activate / ctor）
```

`0x565be0(arg0, idx)` はアクター値変換で、case 2 のみ `movsx eax,BYTE [esp+8]` + `add eax,0xc`（0x565bff-0x565c07）。つまり **teaches は符号付き 1 B のスキル番号（0..20）で、actor value 12..32 に写像**。0xFF は -1 → 11 になり 0xc 未満なので正規化で 0xFF に戻る。エンジンが受理するのは AV 0xC..0x21（＝ teaches 0..21）だが、実データは 0..20 と 0xFF のみ（110 冊が 0..20）。

### 5. port `decodeBook` の +4 4 B 読みの同定

`esm_reader.cpp:1745-1757`（引用）:

```cpp
// DATA: book data (flags 4 bytes + teachesSkill 4 bytes)
auto* data = rec.findSubRecord("DATA");
if (data && data->size() >= 4) {
    uint32_t flags;
    std::memcpy(&flags, data->data.data(), 4);
    if (flags & 0x01 && data->size() >= 8) {
        // Bit 0 set = skill book; teachesSkill is the skill FormID
        uint32_t teachesSkill;
        std::memcpy(&teachesSkill, data->data.data() + 4, 4);
        book.teachesSkillID = teachesSkill;
        book.teachesSkillLevel = 1;
    }
}
```

同定（実データで確認）:

- `flags` の 4 B 読み = DATA[0..3] = `Flags(1B) | Teaches(1B) | Value 下位 16 bit`。bit0 は **Scroll** で、コメントの「skill book」は誤り。
- `+4` の 4 B 読み = DATA[4..7] = **Value の上位 16 bit（byte 4..5）＋ Weight(float) の下位 16 bit（byte 6..7）**。Teaches は offset 1 にあり、+4 には無い。
- 実測: `+4` 読みが 0 でないレコードは 548/887。例: weight 0.1 の書物は `read@+4 = 0xCCCD0000`（Value=0 の上位 0x0000 + float 0x3DCCCCCD の下位 0xCCCD）。
- `BookData.value` / `BookData.weight` は `decodeBook` で一度も代入されない（`esm_reader.h:659-669` にフィールドはある）。
- 結果: Scroll（flags bit0=1、598 件）だけが `teachesSkillID` に無意味な値を得て、skill book（flags=0、teaches=0x00..0x14）は `teachesSkillID` を読まない。

### 事実（訂正）

`v191_engine_gameplay_residuals.md:175` の「**0x596067**: `test byte [ebp+0x88],1`」は site の取り違え。実命令は **0x59604d** が `test BYTE PTR [ebp+0x88],0x1`、**0x596067** は同じ基本ブロックの `push 0xfae`（`SetTraitFloat` の trait id）。0x5960a5 が bit1。

## 判定

- 条件1「ビットごとの site。0 件のビットは未使用」: **PASS**（bit0=13、bit1=3、bit2..7=0。バイナリ LE 検索の imm ヒストグラム {1:13, 2:3} と一致）
- 条件2「0x1 と 0x2 を読む site を実命令で。0x596067 以外にあるか」: **PASS**（bit0 13 件、bit1 3 件を上表に列挙。0x596067 はテストではない）
- 条件3「Teaches を読む site とスキル index の範囲」: **PASS**（0x4b52d0 / 0x4b53ff、teaches 0..20 + 0xFF、AV 12..33 受理）
- 条件4「port の +4 4 B 読みの同定」: **PASS**（Value 上位 16 bit + Weight 下位 16 bit。Teaches は +1）
- 条件5「出力は tmp/re/v881_ah_book_flags_*.md のみ」: **PASS**（本ファイルのみ作成。app/rust/tools/esm_reader.cpp は未編集）

## 陰性対照

1. grep が「0 件」を出していないことの確認: 同じ grep で bit0 は 13 件、bit1 は 3 件当たる。bit2..7 は dump grep でもバイナリ LE 検索でも 0 件で、これは「パターンが拾えない」のではなく「存在しない」。
2. 同型命令の別クラス混入: `0x4191b6 test BYTE PTR [eax+0x88],0x1` は直前の `push 0xb036dc` が `. ?AVTESBipedModelForm@@` へのキャストで、BOOK ではない。同じ +0x88 でもクラスが違えば別メンバーであり、動的キャスト/型 byte 0x15 で BOOK と区別できている（BOOK 13 件のうち 12 件は 0xb084f0 キャストまたは BOOK クラスタ内、残り 0x5e9832 は form type 0x15 の jump table ケース）。
3. `0x5e9832` は imm ではなく `bl` マスクなので imm ヒストグラムには現れない。jump table（0x5e99a8 の byte 表、index 2 = type 0x15 → 0x5e9830）で BOOK ケースと確認した。

## 未確認

- メモリ上で Value/Weight がどの基本クラス subobject（+0x70/+0x78）に入るかは、GetValue 0x4b52f0 が +0x70 を参照するところまで確認。base class の Load 関数が DATA offset 2/6 を読む命令列は未特定（ファイル上のレイアウトは 887 件で確認済み）。
- `0x5e4440` の 3 vtable（0xa6e344/0xa6ff6c/0xa713c4）の所有クラス名は未特定。+0x88,1 と +0x64 の組み合わせからの BOOK 判定。
- `0x646717` の関数 0x646600 の上位呼び出し（ドロップ/取出し UI のどこか）は未特定。

## 次

- port 修正（別チケット・実装レーン）: `decodeBook` を `flags=DATA[0]`, `teaches=DATA[1]`（0xFF=none）, `value=u32@2`, `weight=f32@6` に直し、skill book 判定を `teaches != 0xFF` にする。`+4` 読みと `flags&1` 判定を削除。
- `docs/gotchas.md` 候補: 「TES4 BOOK の DATA は 10 B（Flags u8 / Teaches s8 / Value u32 / Weight f32）。エンジンは +0x88 に先頭 2 B だけを取る。+4 は Value 上位 + Weight 下位」。
