id: v884
title: v884 AK — Book pagecount の丸め（task 261.2.2）
claim: v884 AK — Book pagecount の丸め（task 261.2.2）
status: confirmed
kind: 確定
targets: 0xFEF, 0x577C10, 0x578C10, 0x578960, 0x578881, 0x592390, 0x5928E5, 0xa68a70, 0x577B40, 0x578867, 0x58ceb0, 0x5928FE
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "Read-only RE レーン AK。対象: `/home/hirokikogarumai/zword/samples/Oblivion.exe`（1.2.0.416 相当の 32-bit PE、ImageBase 0x400000、以降のアドレスは VA）。"}
  - {target: -, status: hypothesis, text: "チケットの 0x592390 は **TileText の仮想関数**である（直接 call は 0 件。vtable 経由でのみ呼ばれる）。"}
  - {target: -, status: hypothesis, text: "vtable 0xA6AEC4 [-4]=0xAC1D00(COL) [0]=0x58FF30 [1]=0x592250 [2]=0x592390"}
  - {target: -, status: hypothesis, text: "COL 0xAC1D00: sig=0 off=0 cd=0 pTypeDescriptor=0xB13DDC pClassDescriptor=0xAC1D14"}
  - {target: -, status: hypothesis, text: "TD 0xB13DDC: vftable=0xAA3E80 spare=0 name=\".?AVTileText@@\""}
  - {target: -, status: hypothesis, text: "- `objdump -d … --start-address=0x592390 --stop-address=0x592A60` の先頭は"}
  - {target: -, status: hypothesis, text: "`592390: 6a ff push $0xffffffff` / `68 c5 fc 9b 00 push $0x9bfcc5` の SEH プロローグ。"}
  - {target: -, status: hypothesis, text: "- フレーム: `sub $0x98,%esp`（0x59239E）＋ 4 レジスタ＋cookie の push。"}
  - {target: -, status: hypothesis, text: "- エピローグ 0x592A46 `mov 0xac(%esp),%ecx` → 0x592A54 `pop`×4 → `add $0xa4,%esp` → `ret`（0x592A5F）で、"}
  - {target: -, status: hypothesis, text: "**プロローグ直後の esp を E とすると E = entry-0xB8**、ローカルは E+0x00..E+0x97。"}
  - {target: -, status: hypothesis, text: "### 2. S 構造体の base は E+0x6C（見かけの 0x70 ではない）"}
  - {target: -, status: hypothesis, text: "呼び出し側は 4 dword 引数で 0x578C10 を呼ぶ（`ret $0x10`）。"}
  - {target: -, status: hypothesis, text: "59285c: 8d 44 24 70 lea 0x70(%esp),%eax <- ここでは esp=E-4"}
  - {target: -, status: hypothesis, text: "592861: 83 ec 08 sub $0x8,%esp <- 4 dword 分の引数（計 0x10）を積み終わる"}
  - {target: -, status: hypothesis, text: "592888: e8 43 00 e7 ff call 0x4028d0 (ret $0x8 で 2 引数だけ畳む)"}
  - {target: -, status: hypothesis, text: "5928a4: e8 67 63 fe ff call 0x578c10 (ret $0x10)"}
  - {target: -, status: hypothesis, text: "- `lea` は 0x592850 の push の後なので、実効アドレスは **(E-4)+0x70 = E+0x6C**。これが S。"}
  - {target: -, status: hypothesis, text: "- 0x578C10 の arg3（`mov 0x34(%esp),%ebx`）が S。0x578C60 `push %ebx` → 0x578C6D `call 0x578960`（arg2=S）。"}
  - {target: -, status: hypothesis, text: "0x5789B7 `push %esi` → 0x5789B9 `call 0x577C10`（arg2=S）。"}
  - {target: -, status: hypothesis, text: "- 0x592861 の `sub $0x8` で積んだ 8 byte は空の BSString（0x592878 `mov %ebx,(%ecx)` ほか）。"}
  - {target: -, status: hypothesis, text: "- S のフィールドを読むのは 0x578960（`mov 0x1c(%esi),%eax` 0x57899E / `cmpl $0x2,0x20(%esi)` 0x5789AE）と"}
  - {target: -, status: hypothesis, text: "0x577C10（S+0x1C/0x20/0x24）だけ。0x578C10 自身は S のフィールドを読まず、arg3 をそのまま下方へ渡す。"}
  - {target: -, status: hypothesis, text: "S+0x00 5927eb mov %edi,0x6c(%esp) ← edi = ftol(trait 0xFD3 font − 1.0) の 0 基点フォント番号（int）"}
  - {target: -, status: hypothesis, text: "S+0x04 59280b mov %ecx,0x70(%esp) ← E+0x34 = ftol(trait 0xFD1 justify)"}
  - {target: -, status: hypothesis, text: "S+0x08 592828 mov %edx,0x74(%esp) ← E+0x48 = -y"}
  - {target: -, status: hypothesis, text: "S+0x0c 592813 mov %ecx,0x78(%esp) ← E+0x50（色の比）"}
  - {target: -, status: hypothesis, text: "S+0x10 592830 mov %edx,0x7c(%esp) ← E+0x54（色の比）"}
  - {target: -, status: hypothesis, text: "S+0x14 59281b mov %ecx,0x80(%esp) ← E+0x58（色の比）"}
  - {target: -, status: hypothesis, text: "S+0x1c 5927ef mov %ecx,0x88(%esp) ← E+0x1c = ftol(trait 0xFD4 wrapwidth)（0 なら 0x7fffffff）"}
  - {target: -, status: hypothesis, text: "S+0x20 592834 mov %ecx,0x8c(%esp) ← E+0x2c = ftol(trait 0xFD5 wraplimit)（0 なら 0x7fffffff）"}
  - {target: -, status: hypothesis, text: "S+0x24 592851 mov %edx,0x94(%esp) ← E+0x30 = ftol(trait 0xFD7 pagenum)"}
  - {target: -, status: hypothesis, text: "S+0x28 592864 mov %ecx,0xa4(%esp) ← E+0x28 = ftol(trait 0xFD6 wraplines)"}
  - {target: -, status: hypothesis, text: "S+0x2c 5927cf mov %ebx,0x98(%esp) ← 0 初期化（ebx=0, 0x5924a9 xor %ebx,%ebx）→ 出力 pagecount"}
  - {target: -, status: hypothesis, text: "S+0x30 5927d6 mov %ebx,0x9c(%esp) ← 0 初期化 → 出力（後述の第 2 カウント）"}
  - {target: -, status: hypothesis, text: "trait id の名前は exe 内の登録テーブル（`push $id; push $文字列; call 0x58A0A0`）で確定:"}
  - {target: -, status: hypothesis, text: "0xFA7 alpha 0xFAB depth 0xFAC y 0xFD1 justify 0xFD3 font"}
  - {target: -, status: hypothesis, text: "0xFD4 wrapwidth 0xFD5 wraplimit 0xFD6 wraplines 0xFD7 pagenum 0xFD8 ishtml"}
  - {target: -, status: hypothesis, text: "0xFCA height 0xFCB width 0xFD1 justify 0xFD7 pagenum 0xFDE string"}
  - {target: -, status: hypothesis, text: "0xFEE linecount 0xFEF pagecount"}
  - {target: -, status: hypothesis, text: "例: 58abc6: 68 ef 0f 00 00 push $0xfef"}
  - {target: -, status: hypothesis, text: "58abcb: 68 3c a4 a6 00 push $0xa6a43c ; \"pagecount\""}
  - {target: -, status: hypothesis, text: "### 3. [esp+0x98] に書く命令（0x5927CF〜0x5928FE 区間の全列挙）"}
  - {target: -, status: hypothesis, text: "区間内で `0x98(%esp)` を書く命令は **1 個だけ**（直接書き込み）。加えて、呼び出し先が S 経由で"}
  - {target: -, status: hypothesis, text: "(1) 5927cf: 89 9c 24 98 00 00 00 mov %ebx,0x98(%esp) ; 0 初期化（ebx=0）"}
  - {target: -, status: hypothesis, text: "(2) 578881: 89 46 2c mov %eax,0x2c(%esi) ; 0x577C10 内。esi=S、S+0x2c=E+0x98=0x98(%esp)"}
  - {target: -, status: hypothesis, text: "`esi` は 0x577DA8 / 0x578860 の `mov 0xc(%ebp),%esi` で arg2=S に固定され、"}
  - {target: -, status: hypothesis, text: "`S+0x2c` は `E+0x6c+0x2c = E+0x98` で、0x5927CF の `0x98(%esp)` と同一スロット。"}
  - {target: -, status: hypothesis, text: "区間内の他の中間書き込みは **0x94 と 0x90 で、0x98 ではない**（esp がずれているため）:"}
  - {target: -, status: hypothesis, text: "592864: 89 8c 24 a4 00 00 00 mov %ecx,0xa4(%esp) ; esp=E-0x10 → E+0x94 = S+0x28"}
  - {target: -, status: hypothesis, text: "592851: 89 94 24 94 00 00 00 mov %edx,0x94(%esp) ; esp=E-0x04 → E+0x90 = S+0x24"}
  - {target: -, status: hypothesis, text: "読み出しは 0x5928E5 の 1 回だけ:"}
  - {target: -, status: hypothesis, text: "5928e5: db 84 24 98 00 00 00 fildl 0x98(%esp) ; ← チケットの「0x5928FE の fildl」はここ"}
  - {target: -, status: hypothesis, text: "5928fe: 68 ef 0f 00 00 push $0xfef ; ← 0x5928FE は push であって fildl ではない"}
  - {target: -, status: hypothesis, text: "59290d: e8 9e a5 ff ff call 0x58ceb0 ; ecx=this, arg1=id(0xfef), arg2=float"}
  - {target: -, status: hypothesis, text: "`0x58CEB0` は `mov 0x4(%esp),%eax`（arg1 = trait id）→ `call 0x58B220`（id で trait ノード検索）→"}
  - {target: -, status: hypothesis, text: "`flds 0x8(%esp)`（arg2 = float）→ `0x58CA00`（float 格納）。呼び出し列は"}
  - {target: -, status: hypothesis, text: "`push %ecx`（float の置き場）→ `push $0xfef` なので、スタック上は [esp]=id、[esp+4]=float。"}
  - {target: -, status: hypothesis, text: "### 4. [esp+0x70] の書き手・読み手"}
  - {target: -, status: hypothesis, text: "`0x70(%esp)` は関数内で 4 回しか出てこない:"}
  - {target: -, status: hypothesis, text: "592767: d9 5c 24 70 fstps 0x70(%esp) ; 別分岐（html 側）。esp=E-8 なので実効 E+0x68"}
  - {target: -, status: hypothesis, text: "59276b: 8b 44 24 70 mov 0x70(%esp),%eax ; 上と対（S のスロットには触れない）"}
  - {target: -, status: hypothesis, text: "59280b: 89 4c 24 70 mov %ecx,0x70(%esp) ; ← S+0x04 の唯一の実書き込み（esp=E）"}
  - {target: -, status: hypothesis, text: "59285c: 8d 44 24 70 lea 0x70(%esp),%eax; ← 実効 &S（=E+0x6C）。アウトパラメータではなく S の先頭"}
  - {target: -, status: hypothesis, text: "- 0x59280B の値は 0x592803 `mov 0x34(%esp),%ecx` = E+0x34。"}
  - {target: -, status: hypothesis, text: "E+0x34 は 0x592441 `mov %eax,0x38(%esp)`（esp=E-4）で入り、その eax は 0x592435 `call 0x9828C0`（ftol）の戻り、"}
  - {target: -, status: hypothesis, text: "その入力は 0x592425 `push $0xfd1` → 0x592430 `call 0x588BD0`（trait float 取得）= **justify**。"}
  - {target: -, status: hypothesis, text: "- 読み手: 0x578C10 / 0x578960 / 0x577C10 のいずれも S+0x04 を読まない。"}
  - {target: -, status: hypothesis, text: "0x577C10 の S フィールド参照は次だけ（`0x1c(%esi)` のうち 0x5788B2/0x5788DE は書き込み）:"}
  - {target: -, status: hypothesis, text: "`mov 0x1c(%esi)` 0x577DCD / 0x5788D0、`mov 0x20(%esi)` 0x577DCA / 0x5788CD、"}
  - {target: -, status: hypothesis, text: "`mov 0x24(%esi)` 0x577DC7、`0x20(%edx)` 0x578807（edx=S）。"}
  - {target: -, status: hypothesis, text: "- よって 0x59285C の lea は「S のアドレス渡し（in/out）」、0x59280B は「S+0x04=justify の in 値」であり、"}
  - {target: -, status: hypothesis, text: "チケットの「out-param」は **base を 0x70 と誤認したもの**。out は S+0x2C（pagecount）と S+0x30。"}
  - {target: -, status: hypothesis, text: "`S+0x2C` の値は「ページリストの要素数」であり、除算ではない。"}
  - {target: -, status: hypothesis, text: "577db9: 6a 1c push $0x1c"}
  - {target: -, status: hypothesis, text: "577dbb: e8 40 a1 e8 ff call 0x401f00 ; operator new(0x1c)"}
  - {target: -, status: hypothesis, text: "577dd0: 89 58 0c mov %ebx,0xc(%eax) ; +0x0c = 0（カウンタ初期化）"}
  - {target: -, status: hypothesis, text: "577dd3: 89 58 04 mov %ebx,0x4(%eax) ; +0x04 = first"}
  - {target: -, status: hypothesis, text: "577dd6: 89 58 08 mov %ebx,0x8(%eax) ; +0x08 = last"}
  - {target: -, status: hypothesis, text: "577dd9: c7 00 70 8a a6 00 movl $0xa68a70,(%eax) ; vtable = NiTList<TextPage*>"}
  - {target: -, status: hypothesis, text: "577ddf: 89 70 10 mov %esi,0x10(%eax) ; +0x10 = S+0x1c (wrapwidth)"}
  - {target: -, status: hypothesis, text: "577de2: 89 50 14 mov %edx,0x14(%eax) ; +0x14 = S+0x20 (wraplimit)"}
  - {target: -, status: hypothesis, text: "577de5: 89 48 18 mov %ecx,0x18(%eax) ; +0x18 = S+0x24 (pagenum)"}
  - {target: -, status: hypothesis, text: "577dec: 89 44 24 4c mov %eax,0x4c(%esp) ; リストをローカルにも保持"}
  - {target: -, status: hypothesis, text: "577df0: 89 44 24 38 mov %eax,0x38(%esp) ; ← 0x578881 で読むローカル"}
  - {target: -, status: hypothesis, text: "577d95: 89 5c 24 58 mov %ebx,0x58(%esp) ; esp=E-0x20 → E+0x38 = 0（事前のゼロ初期化）"}
  - {target: -, status: hypothesis, text: "vtable 0xA68A70 の RTTI: `COL 0xAC10C8 → TD 0xB131C4 → \".?AV?$NiTList@PAVTextPage@FontManager@@@@\"`。"}
  - {target: -, status: hypothesis, text: "追加は汎用リスト追加関数 0x577B40（`ret $0xc`）で、その末尾が"}
  - {target: -, status: hypothesis, text: "577bf3: 83 46 0c 01 addl $0x1,0xc(%esi) ; ページ 1 枚ごとに +1"}
  - {target: -, status: hypothesis, text: "577bf7: 89 46 08 mov %eax,0x8(%esi)"}
  - {target: -, status: hypothesis, text: "呼び出しは 0x577E9E（初回ページ）、0x577F20（本文ループ）、0x5783DD（色/フォントタグ処理）の 3 箇所。"}
  - {target: -, status: hypothesis, text: "`this` は 0x577E99 `mov 0x54(%esp),%ecx` で、"}
  - {target: -, status: hypothesis, text: "直前に cdecl の 0x577060（末尾 0x57711C `ret`、0x577E94 で 2 引数を積んだまま）を呼んでいるため"}
  - {target: -, status: hypothesis, text: "esp=E-8 → **`0x54(%esp)` = E+0x4C = ページリスト**（0x577DEC で 0x4C と 0x38 に同じポインタ）。"}
  - {target: -, status: hypothesis, text: "578872: 8b 7c 24 38 mov 0x38(%esp),%edi ; ページリスト"}
  - {target: -, status: hypothesis, text: "578878: 74 73 je 0x5788ed ; NULL なら pagecount 0 のまま"}
  - {target: -, status: hypothesis, text: "57887a: c6 46 34 01 movb $0x1,0x34(%esi) ; S+0x34 = hasText"}
  - {target: -, status: hypothesis, text: "57887e: 8b 47 0c mov 0xc(%edi),%eax ; ← pagecount の実体"}
  - {target: -, status: hypothesis, text: "578881: 89 46 2c mov %eax,0x2c(%esi) ; → S+0x2c = 0x98(%esp)"}
  - {target: -, status: hypothesis, text: "578884: 39 5f 0c cmp %ebx,0xc(%edi) ; 0 件を明示的に扱う"}
  - {target: -, status: hypothesis, text: "578887: 74 64 je 0x5788ed"}
  - {target: -, status: hypothesis, text: "`0x577C10`〜`0x578960` に存在する fdiv / fidiv / fadd / fistp 系命令は **3 個だけ**で、"}
  - {target: -, status: hypothesis, text: "578740: dc f9 fdivr %st,%st(1) ; 255.0 (0xA3DDD8) を使う"}
  - {target: -, status: hypothesis, text: "578774: da 7c 24 74 fidivrl 0x74(%esp)"}
  - {target: -, status: hypothesis, text: "- 3 命令はすべて「COLOR」判定（0x578544 `push $0xa68aa4` + `call 0x98262d`）後の hex 6 桁パース"}
  - {target: -, status: hypothesis, text: "（0x57858B / 0x57861A / 0x57864E）の直後にあり、各成分を 0..0xFF にクランプ（0x578607 `cmp $0xff,%eax`"}
  - {target: -, status: hypothesis, text: "と 0x578695 の同型）してから 255.0 で正規化する。pagecount とは無関係。"}
  - {target: -, status: hypothesis, text: "- pagecount 側の変換は **`fildl`（0x5928E5）だけ**。int→float の変換で丸めは発生しない（|n|<2^31）。"}
  - {target: -, status: hypothesis, text: "すべて `0x9828C0` を通る。これは MSVC の `_ftol2`（**0 方向切り捨て**）:"}
  - {target: -, status: hypothesis, text: "9828c0: 83 3d e0 ab ba 00 00 cmpl $0x0,0xbaabe0 ; SSE2 フラグ（CPUID で設定: 0x99CB3C a3 e0 ab ba 00）"}
  - {target: -, status: hypothesis, text: "982905: df 7c 24 10 fistpll 0x10(%esp) ; x87 経路。CW は変更せず、その後の補正で切り捨てに揃える"}
  - {target: -, status: hypothesis, text: "- `fistp` の直前に CW を触るのは 0x402F08（`or $0xc00` = round-toward-zero を明示）だが、これは"}
  - {target: -, status: hypothesis, text: "0x402E30 側の \"%0.f\" 整形（`push $0xa6b1a4` = \"%0.f\"）であり、pagecount の経路ではない。"}
  - {target: -, status: hypothesis, text: "- 0x577C10 側に **fadd 0.5 は無い**。exe 全体で 0.5 定数と fadd 系が同居するのは"}
  - {target: -, status: hypothesis, text: "`faddl 0xa2faa0` 13 箇所（0x497CAC, 0x4B1D41, 0x549072, 0x5CED30, 0x5D09D0, 0x5D2F40, 0x5D7B33,"}
  - {target: -, status: hypothesis, text: "0x5D9F92, 0x69983A, 0x702B34, 0x702DC6, 0x7843D1, 0x792751）と `fadds 0xa3d65c` 2 箇所"}
  - {target: -, status: hypothesis, text: "（0x8F264F, 0x8F2773）のみで、**0x570000〜0x5AFFFF には fadd×0.5 は 1 個も無い**。"}
  - {target: -, status: hypothesis, text: "- set 側（0x5928E5〜0x59290D）にクランプ命令は無い。`fildl` → `fstps` → `push $0xfef` → `call 0x58CEB0` だけ。"}
  - {target: -, status: hypothesis, text: "- 0x5928A9 `cmp %bl,%al` / 0x5928AB `jne 0x5928e5` は「0x578C10 が非 0 を返したときだけ書く」ゲートだが、"}
  - {target: -, status: hypothesis, text: "0x578CA8 `b0 01 mov $0x1,%al` で **常に 1** を返すため、pagecount は常に書かれる。"}
  - {target: -, status: hypothesis, text: "- 空リストを弾くガードは 0x578876（NULL）と 0x578884（0 件）で、いずれも **0 を許容**する（1 に丸めない）。"}
  - {target: -, status: hypothesis, text: "- クランプに相当するのは幅・高さ側だけ: 0x57899E〜0x5789B4 `cmp $0x2,%eax` → `mov $0x7fffffff`（S+0x1C/S+0x20）。"}
  - {target: -, status: hypothesis, text: "- 呼び出し側の初期化も 0x5927F8 `movl $0x7fffffff,0x88(%esp)`（S+0x1C）と 0x59283D（S+0x20）のみ。"}
  - {target: -, status: hypothesis, text: "577d99: e8 62 d0 ff ff call 0x574e00 ; 先頭 1 文字を分類し、arg6（=E'+0x14）に書く"}
  - {target: -, status: hypothesis, text: "577dae: 83 7c 24 14 01 cmpl $0x1,0x14(%esp)"}
  - {target: -, status: hypothesis, text: "577db3: 0f 85 ae 0a 00 jne 0x578867 ; class != 1 → ページリストを作らず末尾へ"}
  - {target: -, status: hypothesis, text: "- char class は 0x573760（`movzbl 0x5737cc(%eax),%eax; jmp *0x5737b4(,%eax,4)`）。"}
  - {target: -, status: hypothesis, text: "class 表 0x5737CC の先頭バイトは 0x00（実測 `00 05 05 05 …`）→ jt[0]=0x57377A → `mov $0x20,%eax; ret $4`。"}
  - {target: -, status: hypothesis, text: "つまり **'\\0' の class は 0x20**。"}
  - {target: -, status: hypothesis, text: "- 0x574E9B `test $0x20,%al` → 0x574F13 `movl $0x20,(%ecx)`（arg6 へ）。0x20 ≠ 1 → 0x578867 へ飛ぶ。"}
  - {target: -, status: hypothesis, text: "- 0x578867 以降は解放と末尾のみ。E'+0x38 は 0x577D95 `mov %ebx,0x58(%esp)`（esp=E'-0x20）で"}
  - {target: -, status: hypothesis, text: "先に 0 に初期化されており、class==1 のときだけ 0x577DF0 でページリストに差し替わる。"}
  - {target: -, status: hypothesis, text: "したがって 0x578872 `mov 0x38(%esp),%edi` は 0 → 0x578878 `je 0x5788ed`。"}
  - {target: -, status: hypothesis, text: "- したがって **空文字列（0 行）では S+0x2C = 0 のまま**、trait にも 0.0 が書かれる。"}
  - {target: -, status: hypothesis, text: "条件1 [esp+0x98] の書き手を全列挙 : PASS 直接 1 個（0x5927CF）"}
  - {target: -, status: hypothesis, text: "＋ 呼び出し先 1 個（0x578881 の S+0x2C）"}
  - {target: -, status: hypothesis, text: "条件2 [esp+0x70] の書き手・読み手を特定 : PASS base は E+0x6C（lea 0x70(%esp) は push 後）。"}
  - {target: -, status: hypothesis, text: "S+0x04=justify を 0x59280B が書き、"}
  - {target: -, status: hypothesis, text: "0x578C10/0x578960/0x577C10 は読まない"}
  - {target: -, status: hypothesis, text: "(0x578881)を整数コピーするだけ。0x577C10 内の"}
  - {target: -, status: hypothesis, text: "fadd 0.5 は 0x570000〜0x5AFFFF に 0 個。"}
  - {target: -, status: hypothesis, text: "根拠: class('\\0')=0x20 ≠ 1 → 0x577DB3 が 0x578867 へ、"}
  - {target: -, status: hypothesis, text: "E'+0x38 は 0x577D95 で 0 初期化済み → 追加なし"}
  - {target: -, status: hypothesis, text: "それは 0x577BF3 `addl $0x1,0xc(%esi)` の積み上げの帰結であって、式として丸めているのではない。"}
  - {target: -, status: hypothesis, text: "（ページ分割の契機が「高さ超過」か「HTML タグ」かは 0x577B40 の第 3 引数フラグ依存で、未確認。）"}
  - {target: -, status: hypothesis, text: "S+0x2c = 0"}
  - {target: -, status: hypothesis, text: "for each append(TextPage) by 0x577B40: ; 0x577BF3"}
  - {target: -, status: hypothesis, text: "if list != NULL: S+0x2c = m_uiCount(list) ; 0x578881"}
  - {target: -, status: hypothesis, text: "trait[0xFEF \"pagecount\"] = (float)S+0x2c ; 0x5928E5 fildl → 0x58CEB0"}
  - {target: -, status: hypothesis, text: "1. 変位ヒストグラム（関数全体 0x592390〜0x592A60 を `grep -c \"0xNN(%esp)\"`）:"}
  - {target: -, status: hypothesis, text: "0x6c:3 0x70:4 0x74:1 0x78:1 0x7c:1 0x80:1 0x88:3 0x8c:3"}
  - {target: -, status: hypothesis, text: "0x90:0 0x94:1 0x98:2 0x9c:1 0xa4:4"}
  - {target: -, status: hypothesis, text: "0x98(%esp) は 2 件だけ:"}
  - {target: -, status: hypothesis, text: "5927cf mov %ebx,0x98(%esp) (初期化)"}
  - {target: -, status: hypothesis, text: "5928e5 fildl 0x98(%esp) (読み出し)"}
  - {target: -, status: hypothesis, text: "0x88/0x8c(%esp) は S+0x1C/S+0x20 で、0x5928EC/0x5928F3 でも読まれる（pagecount とは別スロット）。"}
  - {target: -, status: hypothesis, text: "0x6c(%esp) の 3 件のうち 2 件（0x592758/0x59275C）は別分岐のスクラッチ、S+0x00 は 0x5927EB の 1 件。"}
  - {target: -, status: hypothesis, text: "S+0x24 は `0x94(%esp)`、S+0x28 は `0xa4(%esp)` として現れる（push/sub で esp が動くため）。"}
  - {target: -, status: hypothesis, text: "**「0x98 を探す」だけでは書き手 1 個を見落とす**ので、S 経由の 0x578881 を別途突き合わせた。"}
  - {target: -, status: hypothesis, text: "$ grep -n \"push \\$0xfef\" ak_full.asm"}
  - {target: -, status: hypothesis, text: "572731: 58abc6: 68 ef 0f 00 00 push $0xfef ; 登録テーブル（\"pagecount\" 0xA6A43C）"}
  - {target: -, status: hypothesis, text: "583418: 5928fe: 68 ef 0f 00 00 push $0xfef ; 本命の書き込み"}
  - {target: -, status: hypothesis, text: "→ 0xFEF の即値参照は 2 件のみ。他の書き手は存在しない。"}
  - {target: -, status: hypothesis, text: "$ grep -n \"push \\$0xfee\" → 58ab60 の 1 件のみ（linecount は設定側が無い）"}
  - {target: -, status: hypothesis, text: "3. NiTList<TextPage*> の生成箇所（vtable 0xA68A70 の格納は exe 全体で 2 件）:"}
  - {target: -, status: hypothesis, text: "577dd9: c7 00 70 8a a6 00 movl $0xa68a70,(%eax) ; 本経路のページリスト"}
  - {target: -, status: hypothesis, text: "5789e6: c7 00 70 8a a6 00 movl $0xa68a70,(%eax) ; 0x578960 側"}
  - {target: -, status: hypothesis, text: "4. 0.5 定数の fadd 参照（exe 全体、f32 0x3F000000 / f64 0x3FE0000000000000 の全アドレスを機械照合）:"}
  - {target: -, status: hypothesis, text: "faddl 0xa2faa0 : 13 箇所（0x497CAC 0x4B1D41 0x549072 0x5CED30 0x5D09D0 0x5D2F40 0x5D7B33"}
  - {target: -, status: hypothesis, text: "0x5D9F92 0x69983A 0x702B34 0x702DC6 0x7843D1 0x792751）"}
  - {target: -, status: hypothesis, text: "fadds 0xa3d65c : 2 箇所（0x8F264F, 0x8F2773）"}
  - {target: -, status: hypothesis, text: "0x570000〜0x5AFFFF の fadd×0.5: 0 件"}
  - {target: -, status: hypothesis, text: "5. 「0x5928FE は fildl」という前提の否定:"}
  - {target: -, status: hypothesis, text: "5928e5: db 84 24 98 00 00 00 fildl 0x98(%esp)"}
  - {target: -, status: hypothesis, text: "5928fe: 68 ef 0f 00 00 push $0xfef"}
  - {target: -, status: hypothesis, text: "- ページ分割の契機（高さ超過か、HTML の `<div>` か）。0x577B40 の第 3 引数（`cmpb $0x0,0x24(%esp)`）が"}
  - {target: -, status: hypothesis, text: "「新ページ強制」フラグで、その由来は 0x577060 の戻り値の下位バイト。0x577840（既存ページへ行追加）の"}
  - {target: -, status: hypothesis, text: "- S+0x24（pagenum）が 0x577C10 内でレイアウトオブジェクト +0x18 に渡った後の使われ方（0x574E00 内は未追跡）。"}
  - {target: -, status: hypothesis, text: "- pagecount trait（0xFEF）の C++ 側の読み手は見つからない（即値参照が登録と書き込みの 2 件のみ）。"}
  - {target: -, status: hypothesis, text: "BookMenu が XML/スクリプト経由で読むかは未確認。BookMenu の vtable は 0xA6B334（COL 0xAC1ECC → TD 0xB13330"}
  - {target: -, status: hypothesis, text: "- 実行による確認はしていない（静的解析のみ）。空ページ = 0 は「class('\\0')=0x20 → 0x577DAE で弾かれる」"}
  - {target: -, status: hypothesis, text: "- 0x592390（TileText の仮想関数）を実際に呼ぶメニューは vtable 経由のため未特定。"}
  - {target: -, status: hypothesis, text: "即値参照は vtable 0xA6AECC の 1 件のみで、直接 call は 0 件。"}
  - {target: -, status: hypothesis, text: "1. 0x577840 / 0x577A10 を読み、ページ確定条件（高さ・行数・タグ）と S+0x24（pagenum）の使われ方を確定する。"}
  - {target: -, status: hypothesis, text: "2. BookMenu（vtable 0xA6B334、本体 0x595C00〜0x596100）で pagenum をどう進め、pagecount をどこから得るかを追う。"}
  - {target: -, status: hypothesis, text: "必要なら `push $0xfd7` / `push $0xfef` 以外の経路（trait ツリー直読み）を探す。"}
値表: claims.tsv#44846-45030, targets.tsv

# v884 AK — Book pagecount の丸め（task 261.2.2）

Read-only RE レーン AK。対象: `/home/hirokikogarumai/zword/samples/Oblivion.exe`（1.2.0.416 相当の 32-bit PE、ImageBase 0x400000、以降のアドレスは VA）。
一次資料は `objdump -d --start-address=… --stop-address=…` の出力のみ。実行はしていない（静的解析のみ）。

## 事実

### 1. 対象関数の同定（命令で確認）

チケットの 0x592390 は **TileText の仮想関数**である（直接 call は 0 件。vtable 経由でのみ呼ばれる）。

```text
vtable 0xA6AEC4  [-4]=0xAC1D00(COL)  [0]=0x58FF30  [1]=0x592250  [2]=0x592390
COL 0xAC1D00: sig=0 off=0 cd=0 pTypeDescriptor=0xB13DDC pClassDescriptor=0xAC1D14
TD  0xB13DDC: vftable=0xAA3E80 spare=0 name=".?AVTileText@@"
```

- `objdump -d … --start-address=0x592390 --stop-address=0x592A60` の先頭は
  `592390: 6a ff push $0xffffffff` / `68 c5 fc 9b 00 push $0x9bfcc5` の SEH プロローグ。
- フレーム: `sub $0x98,%esp`（0x59239E）＋ 4 レジスタ＋cookie の push。
- エピローグ 0x592A46 `mov 0xac(%esp),%ecx` → 0x592A54 `pop`×4 → `add $0xa4,%esp` → `ret`（0x592A5F）で、
  **プロローグ直後の esp を E とすると E = entry-0xB8**、ローカルは E+0x00..E+0x97。

### 2. S 構造体の base は E+0x6C（見かけの 0x70 ではない）

呼び出し側は 4 dword 引数で 0x578C10 を呼ぶ（`ret $0x10`）。

```text
592850: 50              push   %eax            <- 4 byte
59285c: 8d 44 24 70     lea    0x70(%esp),%eax <- ここでは esp=E-4
592860: 50              push   %eax            <- 4 byte
592861: 83 ec 08        sub    $0x8,%esp       <- 4 dword 分の引数（計 0x10）を積み終わる
592888: e8 43 00 e7 ff  call   0x4028d0        (ret $0x8 で 2 引数だけ畳む)
5928a4: e8 67 63 fe ff  call   0x578c10        (ret $0x10)
```

- `lea` は 0x592850 の push の後なので、実効アドレスは **(E-4)+0x70 = E+0x6C**。これが S。
- 0x578C10 の arg3（`mov 0x34(%esp),%ebx`）が S。0x578C60 `push %ebx` → 0x578C6D `call 0x578960`（arg2=S）。
  0x5789B7 `push %esi` → 0x5789B9 `call 0x577C10`（arg2=S）。
- 0x592861 の `sub $0x8` で積んだ 8 byte は空の BSString（0x592878 `mov %ebx,(%ecx)` ほか）。
- S のフィールドを読むのは 0x578960（`mov 0x1c(%esi),%eax` 0x57899E / `cmpl $0x2,0x20(%esi)` 0x5789AE）と
  0x577C10（S+0x1C/0x20/0x24）だけ。0x578C10 自身は S のフィールドを読まず、arg3 をそのまま下方へ渡す。

S のフィールド（書き込み命令 → trait 読み出し元）:

```text
S+0x00 5927eb mov %edi,0x6c(%esp)    ← edi = ftol(trait 0xFD3 font − 1.0) の 0 基点フォント番号（int）
S+0x04 59280b mov %ecx,0x70(%esp)    ← E+0x34 = ftol(trait 0xFD1 justify)
S+0x08 592828 mov %edx,0x74(%esp)    ← E+0x48 = -y
S+0x0c 592813 mov %ecx,0x78(%esp)    ← E+0x50（色の比）
S+0x10 592830 mov %edx,0x7c(%esp)    ← E+0x54（色の比）
S+0x14 59281b mov %ecx,0x80(%esp)    ← E+0x58（色の比）
S+0x1c 5927ef mov %ecx,0x88(%esp)    ← E+0x1c = ftol(trait 0xFD4 wrapwidth)（0 なら 0x7fffffff）
S+0x20 592834 mov %ecx,0x8c(%esp)    ← E+0x2c = ftol(trait 0xFD5 wraplimit)（0 なら 0x7fffffff）
S+0x24 592851 mov %edx,0x94(%esp)    ← E+0x30 = ftol(trait 0xFD7 pagenum)
S+0x28 592864 mov %ecx,0xa4(%esp)    ← E+0x28 = ftol(trait 0xFD6 wraplines)
S+0x2c 5927cf mov %ebx,0x98(%esp)    ← 0 初期化（ebx=0, 0x5924a9 xor %ebx,%ebx）→ 出力 pagecount
S+0x30 5927d6 mov %ebx,0x9c(%esp)    ← 0 初期化 → 出力（後述の第 2 カウント）
```

trait id の名前は exe 内の登録テーブル（`push $id; push $文字列; call 0x58A0A0`）で確定:

```text
0xFA7 alpha      0xFAB depth     0xFAC y         0xFD1 justify   0xFD3 font
0xFD4 wrapwidth  0xFD5 wraplimit 0xFD6 wraplines 0xFD7 pagenum  0xFD8 ishtml
0xFCA height     0xFCB width     0xFD1 justify   0xFD7 pagenum  0xFDE string
0xFEE linecount  0xFEF pagecount
例: 58abc6: 68 ef 0f 00 00  push $0xfef
    58abcb: 68 3c a4 a6 00  push $0xa6a43c   ; "pagecount"
```

### 3. [esp+0x98] に書く命令（0x5927CF〜0x5928FE 区間の全列挙）

区間内で `0x98(%esp)` を書く命令は **1 個だけ**（直接書き込み）。加えて、呼び出し先が S 経由で
同じスロットに **1 回** 書く。

```text
(1) 5927cf: 89 9c 24 98 00 00 00  mov %ebx,0x98(%esp)      ; 0 初期化（ebx=0）
(2) 578881: 89 46 2c              mov %eax,0x2c(%esi)     ; 0x577C10 内。esi=S、S+0x2c=E+0x98=0x98(%esp)
```

(2) の根拠:
`esi` は 0x577DA8 / 0x578860 の `mov 0xc(%ebp),%esi` で arg2=S に固定され、
`S+0x2c` は `E+0x6c+0x2c = E+0x98` で、0x5927CF の `0x98(%esp)` と同一スロット。

区間内の他の中間書き込みは **0x94 と 0x90 で、0x98 ではない**（esp がずれているため）:

```text
592864: 89 8c 24 a4 00 00 00  mov %ecx,0xa4(%esp)   ; esp=E-0x10 → E+0x94 = S+0x28
592851: 89 94 24 94 00 00 00  mov %edx,0x94(%esp)   ; esp=E-0x04 → E+0x90 = S+0x24
```

読み出しは 0x5928E5 の 1 回だけ:

```text
5928e5: db 84 24 98 00 00 00  fildl 0x98(%esp)      ; ← チケットの「0x5928FE の fildl」はここ
5928fb: d9 1c 24              fstps (%esp)
5928fe: 68 ef 0f 00 00        push $0xfef            ; ← 0x5928FE は push であって fildl ではない
59290d: e8 9e a5 ff ff        call 0x58ceb0          ; ecx=this, arg1=id(0xfef), arg2=float
```

`0x58CEB0` は `mov 0x4(%esp),%eax`（arg1 = trait id）→ `call 0x58B220`（id で trait ノード検索）→
`flds 0x8(%esp)`（arg2 = float）→ `0x58CA00`（float 格納）。呼び出し列は
`push %ecx`（float の置き場）→ `push $0xfef` なので、スタック上は [esp]=id、[esp+4]=float。

### 4. [esp+0x70] の書き手・読み手

`0x70(%esp)` は関数内で 4 回しか出てこない:

```text
592767: d9 5c 24 70  fstps 0x70(%esp)      ; 別分岐（html 側）。esp=E-8 なので実効 E+0x68
59276b: 8b 44 24 70  mov   0x70(%esp),%eax ; 上と対（S のスロットには触れない）
59280b: 89 4c 24 70  mov   %ecx,0x70(%esp) ; ← S+0x04 の唯一の実書き込み（esp=E）
59285c: 8d 44 24 70  lea   0x70(%esp),%eax; ← 実効 &S（=E+0x6C）。アウトパラメータではなく S の先頭
```

- 0x59280B の値は 0x592803 `mov 0x34(%esp),%ecx` = E+0x34。
  E+0x34 は 0x592441 `mov %eax,0x38(%esp)`（esp=E-4）で入り、その eax は 0x592435 `call 0x9828C0`（ftol）の戻り、
  その入力は 0x592425 `push $0xfd1` → 0x592430 `call 0x588BD0`（trait float 取得）= **justify**。
- 読み手: 0x578C10 / 0x578960 / 0x577C10 のいずれも S+0x04 を読まない。
  0x577C10 の S フィールド参照は次だけ（`0x1c(%esi)` のうち 0x5788B2/0x5788DE は書き込み）:
  `mov 0x1c(%esi)` 0x577DCD / 0x5788D0、`mov 0x20(%esi)` 0x577DCA / 0x5788CD、
  `mov 0x24(%esi)` 0x577DC7、`0x20(%edx)` 0x578807（edx=S）。
- よって 0x59285C の lea は「S のアドレス渡し（in/out）」、0x59280B は「S+0x04=justify の in 値」であり、
  チケットの「out-param」は **base を 0x70 と誤認したもの**。out は S+0x2C（pagecount）と S+0x30。

### 5. pagecount の実体（そこに至る命令列）

`S+0x2C` の値は「ページリストの要素数」であり、除算ではない。

```text
577db9: 6a 1c                 push $0x1c
577dbb: e8 40 a1 e8 ff        call 0x401f00          ; operator new(0x1c)
577dd0: 89 58 0c              mov %ebx,0xc(%eax)     ; +0x0c = 0（カウンタ初期化）
577dd3: 89 58 04              mov %ebx,0x4(%eax)     ; +0x04 = first
577dd6: 89 58 08              mov %ebx,0x8(%eax)     ; +0x08 = last
577dd9: c7 00 70 8a a6 00     movl $0xa68a70,(%eax)  ; vtable = NiTList<TextPage*>
577ddf: 89 70 10              mov %esi,0x10(%eax)    ; +0x10 = S+0x1c (wrapwidth)
577de2: 89 50 14              mov %edx,0x14(%eax)    ; +0x14 = S+0x20 (wraplimit)
577de5: 89 48 18              mov %ecx,0x18(%eax)    ; +0x18 = S+0x24 (pagenum)
577dec: 89 44 24 4c           mov %eax,0x4c(%esp)    ; リストをローカルにも保持
577df0: 89 44 24 38           mov %eax,0x38(%esp)    ; ← 0x578881 で読むローカル
577d95: 89 5c 24 58           mov %ebx,0x58(%esp)    ; esp=E-0x20 → E+0x38 = 0（事前のゼロ初期化）
```

vtable 0xA68A70 の RTTI: `COL 0xAC10C8 → TD 0xB131C4 → ".?AV?$NiTList@PAVTextPage@FontManager@@@@"`。

追加は汎用リスト追加関数 0x577B40（`ret $0xc`）で、その末尾が

```text
577bf3: 83 46 0c 01  addl $0x1,0xc(%esi)   ; ページ 1 枚ごとに +1
577bf7: 89 46 08     mov  %eax,0x8(%esi)
```

呼び出しは 0x577E9E（初回ページ）、0x577F20（本文ループ）、0x5783DD（色/フォントタグ処理）の 3 箇所。
`this` は 0x577E99 `mov 0x54(%esp),%ecx` で、
直前に cdecl の 0x577060（末尾 0x57711C `ret`、0x577E94 で 2 引数を積んだまま）を呼んでいるため
esp=E-8 → **`0x54(%esp)` = E+0x4C = ページリスト**（0x577DEC で 0x4C と 0x38 に同じポインタ）。

読み出し:

```text
578872: 8b 7c 24 38     mov 0x38(%esp),%edi     ; ページリスト
578876: 3b fb           cmp %ebx,%edi
578878: 74 73           je  0x5788ed             ; NULL なら pagecount 0 のまま
57887a: c6 46 34 01     movb $0x1,0x34(%esi)    ; S+0x34 = hasText
57887e: 8b 47 0c        mov 0xc(%edi),%eax      ; ← pagecount の実体
578881: 89 46 2c        mov %eax,0x2c(%esi)     ; → S+0x2c = 0x98(%esp)
578884: 39 5f 0c        cmp %ebx,0xc(%edi)      ; 0 件を明示的に扱う
578887: 74 64           je  0x5788ed
```

### 6. 浮動小数の演算（除算・丸めの実体）

`0x577C10`〜`0x578960` に存在する fdiv / fidiv / fadd / fistp 系命令は **3 個だけ**で、
すべて `<color>`/`<face>` タグ処理（255.0 正規化）の中にある。pagecount には関与しない。

```text
578740: dc f9           fdivr  %st,%st(1)      ; 255.0 (0xA3DDD8) を使う
57875d: d8 f1           fdiv   %st(1),%st
578774: da 7c 24 74     fidivrl 0x74(%esp)
```

- 3 命令はすべて「COLOR」判定（0x578544 `push $0xa68aa4` + `call 0x98262d`）後の hex 6 桁パース
  （0x57858B / 0x57861A / 0x57864E）の直後にあり、各成分を 0..0xFF にクランプ（0x578607 `cmp $0xff,%eax`
  と 0x578695 の同型）してから 255.0 で正規化する。pagecount とは無関係。
- pagecount 側の変換は **`fildl`（0x5928E5）だけ**。int→float の変換で丸めは発生しない（|n|<2^31）。
- float→int 変換が存在するのは trait の入力値だけ（font / wrapwidth / wraplimit / wraplines / pagenum / justify）で、
  すべて `0x9828C0` を通る。これは MSVC の `_ftol2`（**0 方向切り捨て**）:

```text
9828c0: 83 3d e0 ab ba 00 00  cmpl $0x0,0xbaabe0     ; SSE2 フラグ（CPUID で設定: 0x99CB3C a3 e0 ab ba 00）
9828d5: f2 0f 2c 04 24        cvttsd2si (%esp),%eax   ; SSE2 経路 = truncate
982905: df 7c 24 10           fistpll 0x10(%esp)      ; x87 経路。CW は変更せず、その後の補正で切り捨てに揃える
```

- `fistp` の直前に CW を触るのは 0x402F08（`or $0xc00` = round-toward-zero を明示）だが、これは
  0x402E30 側の "%0.f" 整形（`push $0xa6b1a4` = "%0.f"）であり、pagecount の経路ではない。
- 0x577C10 側に **fadd 0.5 は無い**。exe 全体で 0.5 定数と fadd 系が同居するのは
  `faddl 0xa2faa0` 13 箇所（0x497CAC, 0x4B1D41, 0x549072, 0x5CED30, 0x5D09D0, 0x5D2F40, 0x5D7B33,
  0x5D9F92, 0x69983A, 0x702B34, 0x702DC6, 0x7843D1, 0x792751）と `fadds 0xa3d65c` 2 箇所
  （0x8F264F, 0x8F2773）のみで、**0x570000〜0x5AFFFF には fadd×0.5 は 1 個も無い**。

### 7. 下限クランプ

- set 側（0x5928E5〜0x59290D）にクランプ命令は無い。`fildl` → `fstps` → `push $0xfef` → `call 0x58CEB0` だけ。
- 0x5928A9 `cmp %bl,%al` / 0x5928AB `jne 0x5928e5` は「0x578C10 が非 0 を返したときだけ書く」ゲートだが、
  0x578CA8 `b0 01 mov $0x1,%al` で **常に 1** を返すため、pagecount は常に書かれる。
- 空リストを弾くガードは 0x578876（NULL）と 0x578884（0 件）で、いずれも **0 を許容**する（1 に丸めない）。
- クランプに相当するのは幅・高さ側だけ: 0x57899E〜0x5789B4 `cmp $0x2,%eax` → `mov $0x7fffffff`（S+0x1C/S+0x20）。
- 呼び出し側の初期化も 0x5927F8 `movl $0x7fffffff,0x88(%esp)`（S+0x1C）と 0x59283D（S+0x20）のみ。

### 8. 空ページ（0 行）の値

ページング自体が「テキストの先頭が `<`（char class 1）」でしか走らない。

```text
577d99: e8 62 d0 ff ff  call 0x574e00     ; 先頭 1 文字を分類し、arg6（=E'+0x14）に書く
577dae: 83 7c 24 14 01  cmpl $0x1,0x14(%esp)
577db3: 0f 85 ae 0a 00  jne  0x578867      ; class != 1 → ページリストを作らず末尾へ
```

- char class は 0x573760（`movzbl 0x5737cc(%eax),%eax; jmp *0x5737b4(,%eax,4)`）。
  class 表 0x5737CC の先頭バイトは 0x00（実測 `00 05 05 05 …`）→ jt[0]=0x57377A → `mov $0x20,%eax; ret $4`。
  つまり **'\0' の class は 0x20**。
- 0x574E9B `test $0x20,%al` → 0x574F13 `movl $0x20,(%ecx)`（arg6 へ）。0x20 ≠ 1 → 0x578867 へ飛ぶ。
- 0x578867 以降は解放と末尾のみ。E'+0x38 は 0x577D95 `mov %ebx,0x58(%esp)`（esp=E'-0x20）で
  先に 0 に初期化されており、class==1 のときだけ 0x577DF0 でページリストに差し替わる。
  したがって 0x578872 `mov 0x38(%esp),%edi` は 0 → 0x578878 `je 0x5788ed`。
- したがって **空文字列（0 行）では S+0x2C = 0 のまま**、trait にも 0.0 が書かれる。
  同じガードにより、`<`（または `{`）で始まらないプレーンテキストもページングされず pagecount 0 になる
  （＝ pagecount は HTML タグ付きテキスト専用の出力）。

## 判定

```text
条件1 [esp+0x98] の書き手を全列挙            : PASS  直接 1 個（0x5927CF）
                                               ＋ 呼び出し先 1 個（0x578881 の S+0x2C）
条件2 [esp+0x70] の書き手・読み手を特定      : PASS  base は E+0x6C（lea 0x70(%esp) は push 後）。
                                               S+0x04=justify を 0x59280B が書き、
                                               0x578C10/0x578960/0x577C10 は読まない
条件3 行数→ページ数の除算と丸めを命令で特定  : PASS（＝除算は存在しない）
                                               pagecount は NiTList<TextPage*> の m_uiCount
                                               (0x578881)を整数コピーするだけ。0x577C10 内の
                                               fdiv/fidiv 3 個は色タグの 255.0 正規化。
                                               fadd 0.5 は 0x570000〜0x5AFFFF に 0 個。
条件4 pagecount >= 1 の下限クランプ          : FAIL（クランプは無い。0 がそのまま通る）
条件5 空ページ（0 行）の値                   : 0（pagecount）
                                              根拠: class('\0')=0x20 ≠ 1 → 0x577DB3 が 0x578867 へ、
                                              E'+0x38 は 0x577D95 で 0 初期化済み → 追加なし
```

丸めの種類（設問の ceil / floor / round への回答）:
**どれも当てはまらない。除算による丸めは存在せず、ページは 1 枚ずつ append されて +1 される。**
最後の半端ページも「行が 1 行でも入った時点でページが作られる」ため結果は ceil 相当になるが、
それは 0x577BF3 `addl $0x1,0xc(%esi)` の積み上げの帰結であって、式として丸めているのではない。
（ページ分割の契機が「高さ超過」か「HTML タグ」かは 0x577B40 の第 3 引数フラグ依存で、未確認。）

pagecount の式（命令から書ける形）:

```text
S+0x2c = 0
for each append(TextPage) by 0x577B40:  ; 0x577BF3
    m_uiCount(list) += 1
if list != NULL: S+0x2c = m_uiCount(list)      ; 0x578881
trait[0xFEF "pagecount"] = (float)S+0x2c       ; 0x5928E5 fildl → 0x58CEB0
```

## 陰性対照

「grep の取りこぼしではない」ことの確認。

1. 変位ヒストグラム（関数全体 0x592390〜0x592A60 を `grep -c "0xNN(%esp)"`）:

```text
0x6c:3  0x70:4  0x74:1  0x78:1  0x7c:1  0x80:1  0x88:3  0x8c:3
0x90:0  0x94:1  0x98:2  0x9c:1  0xa4:4
0x98(%esp) は 2 件だけ:
  5927cf mov %ebx,0x98(%esp)      (初期化)
  5928e5 fildl 0x98(%esp)         (読み出し)
0x88/0x8c(%esp) は S+0x1C/S+0x20 で、0x5928EC/0x5928F3 でも読まれる（pagecount とは別スロット）。
0x6c(%esp) の 3 件のうち 2 件（0x592758/0x59275C）は別分岐のスクラッチ、S+0x00 は 0x5927EB の 1 件。
```

S+0x24 は `0x94(%esp)`、S+0x28 は `0xa4(%esp)` として現れる（push/sub で esp が動くため）。
**「0x98 を探す」だけでは書き手 1 個を見落とす**ので、S 経由の 0x578881 を別途突き合わせた。

2. pagecount trait の全参照（exe 全体）:

```text
$ grep -n "push   \$0xfef" ak_full.asm
572731:  58abc6: 68 ef 0f 00 00  push $0xfef   ; 登録テーブル（"pagecount" 0xA6A43C）
583418:  5928fe: 68 ef 0f 00 00  push $0xfef   ; 本命の書き込み
→ 0xFEF の即値参照は 2 件のみ。他の書き手は存在しない。
$ grep -n "push   \$0xfee"  → 58ab60 の 1 件のみ（linecount は設定側が無い）
```

3. NiTList<TextPage*> の生成箇所（vtable 0xA68A70 の格納は exe 全体で 2 件）:

```text
577dd9: c7 00 70 8a a6 00  movl $0xa68a70,(%eax)   ; 本経路のページリスト
5789e6: c7 00 70 8a a6 00  movl $0xa68a70,(%eax)   ; 0x578960 側
```

4. 0.5 定数の fadd 参照（exe 全体、f32 0x3F000000 / f64 0x3FE0000000000000 の全アドレスを機械照合）:

```text
faddl 0xa2faa0 : 13 箇所（0x497CAC 0x4B1D41 0x549072 0x5CED30 0x5D09D0 0x5D2F40 0x5D7B33
                        0x5D9F92 0x69983A 0x702B34 0x702DC6 0x7843D1 0x792751）
fadds 0xa3d65c :  2 箇所（0x8F264F, 0x8F2773）
0x570000〜0x5AFFFF の fadd×0.5: 0 件
```

5. 「0x5928FE は fildl」という前提の否定:

```text
5928e5: db 84 24 98 00 00 00  fildl  0x98(%esp)
5928fe: 68 ef 0f 00 00        push   $0xfef
```

## 未確認

- ページ分割の契機（高さ超過か、HTML の `<div>` か）。0x577B40 の第 3 引数（`cmpb $0x0,0x24(%esp)`）が
  「新ページ強制」フラグで、その由来は 0x577060 の戻り値の下位バイト。0x577840（既存ページへ行追加）の
  中身は追っていない。
- S+0x24（pagenum）が 0x577C10 内でレイアウトオブジェクト +0x18 に渡った後の使われ方（0x574E00 内は未追跡）。
  したがって「全ページを数える」のか「pagenum までで止める」のかは未確認。
- pagecount trait（0xFEF）の C++ 側の読み手は見つからない（即値参照が登録と書き込みの 2 件のみ）。
  BookMenu が XML/スクリプト経由で読むかは未確認。BookMenu の vtable は 0xA6B334（COL 0xAC1ECC → TD 0xB13330
  ".?AVBookMenu@@"）まで同定したが、pagecount 参照は無い。
- 実行による確認はしていない（静的解析のみ）。空ページ = 0 は「class('\0')=0x20 → 0x577DAE で弾かれる」
  という命令レベルの結論で、実機/エミュレータでの観測ではない。
- 0x592390（TileText の仮想関数）を実際に呼ぶメニューは vtable 経由のため未特定。
  即値参照は vtable 0xA6AECC の 1 件のみで、直接 call は 0 件。

## 次

1. 0x577840 / 0x577A10 を読み、ページ確定条件（高さ・行数・タグ）と S+0x24（pagenum）の使われ方を確定する。
2. BookMenu（vtable 0xA6B334、本体 0x595C00〜0x596100）で pagenum をどう進め、pagecount をどこから得るかを追う。
   必要なら `push $0xfd7` / `push $0xfef` 以外の経路（trait ツリー直読み）を探す。
3. 実機で「空文字列 → pagecount」と「1 ページ分を超える本文 → pagecount」を観測し、本報告の 0 を裏取りする。
