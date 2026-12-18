id: v883
title: v883 AJ — `0x592390` の per-page line cap 入力（`[esp+0x2c]` / `[esp+0x1c]`）
claim: v883 AJ — `0x592390` の per-page line cap 入力（`[esp+0x2c]` / `[esp+0x1c]`）
status: confirmed
kind: 確定
targets: 0x592390, 0xFCB, 0xFCA, 0xFD6, 0xfd4, 0x588BD0, 0x9828C0, 0xFD5, 0x7fffffff, 0x576670, 0x57d7a0, 0x592A5F
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "# v883 AJ — `0x592390` の per-page line cap 入力（`[esp+0x2c]` / `[esp+0x1c]`）"}
  - {target: -, status: hypothesis, text: "- 対象 exe: `/home/hirokikogarumai/zword/samples/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B、PE32 i386、image base `0x400000`）。v739 記録の md5 と一致。"}
  - {target: -, status: hypothesis, text: "- セクション: `.text` VA `0x401000` / file `0x400` / size `0x626C39`（VA→file は `-0x400C00`）。`.rdata` VA `0xA28000` / file `0x627200`。`.bind` VA `0xBAF000` / file `0x733200` / size `0x55400`。"}
  - {target: -, status: hypothesis, text: "- 手法: `objdump -d --no-show-raw-insn --start-address/--stop-address` の線形読み + prologue からの `D = esp - E` 積算（`0x592A5F` の `ret` で D が 0 に閉じることを自己検証）。E8 全走査はスクリプトで `.text`（`0x401000..0xA27C39`）と `.bind`（`0xBAF000`+`0x55400`）を対象。"}
  - {target: -, status: hypothesis, text: "- 本章の `E` は関数 entry の esp（戻りアドレスを指す）。`D₀ = E−184`（`0xB8`）。"}
  - {target: -, status: hypothesis, text: "- `0x592390..0x592A5F` が 1 関数（終端は `0x592A5F: c3 ret`）。`0x592A60` は別関数（`xor eax,eax; ret $0xc`）。"}
  - {target: -, status: hypothesis, text: "- `.rdata` の vtable `0xA6AEC4` の実体（4 byte 読み）:"}
  - {target: -, status: hypothesis, text: "0xA6AEC4: 0x0058FF30 slot0"}
  - {target: -, status: hypothesis, text: "0xA6AEC8: 0x00592250 slot1"}
  - {target: -, status: hypothesis, text: "0xA6AECC: 0x00592390 slot2 ← 対象"}
  - {target: -, status: hypothesis, text: "0xA6AED0: 0x0058FE30 slot3"}
  - {target: -, status: hypothesis, text: "0xA6AED4: 0x0058FE40 slot4"}
  - {target: -, status: hypothesis, text: "0xA6AED8: 0x005922E0 slot5"}
  - {target: -, status: hypothesis, text: "0xA6AEDC: 0x00589D60 slot6"}
  - {target: -, status: hypothesis, text: "0xA6AEC0: 0x00AC1D00 CompleteObjectLocator"}
  - {target: -, status: hypothesis, text: "- `0xAC1D00`（COL）→ TypeDescriptor `0xB13DDC` = `.?AVTileText@@`（`+8` が名前。`+0`=`0x00AA3E80`, `+4`=0）。隣の `0xA6AEE8` 側は `.?AVTile3D@@`。"}
  - {target: -, status: hypothesis, text: "- クラス名文字列 `0xA6AEE0` = `TEXT` を slot4 `0x58FE40: b8 e0 ae a6 00 mov $0xa6aee0,%eax` が返す。slot3 `0x58FE30: b8 87 03 00 00 mov $0x387,%eax`（クラス id `0x387`）。"}
  - {target: -, status: hypothesis, text: "- ctor は `0x58FDFC: c7 06 c4 ae a6 00 movl $0xa6aec4,(%esi)` で vtable を入れる。"}
  - {target: -, status: hypothesis, text: "- ⇒ `0x592390` は **TileText の仮想メソッド slot2**。呼び出し規約は `this`=`ecx` のみ（`0x5923BD: 8b f1 mov %ecx,%esi`）。"}
  - {target: -, status: hypothesis, text: "### 1. prologue と `[esp+0x1c]` / `[esp+0x2c]` の実体（引数ではなくローカル計算）"}
  - {target: -, status: hypothesis, text: "592390 6a ff push $0xffffffff -4"}
  - {target: -, status: hypothesis, text: "592392 68 c5 fc 9b 00 push $0x9bfcc5 -8 ; SEH handler"}
  - {target: -, status: hypothesis, text: "592397 64 a1 00 00 00 00 mov %fs:0x0,%eax -8"}
  - {target: -, status: hypothesis, text: "59239d 50 push %eax -12 ; 旧 fs:[0] → E-0x0C"}
  - {target: -, status: hypothesis, text: "59239e 81 ec 98 00 00 00 sub $0x98,%esp -164 ; ローカル 152B"}
  - {target: -, status: hypothesis, text: "5923a8 a1 ac 0a b3 00 mov 0xb30aac,%eax -180 ; cookie"}
  - {target: -, status: hypothesis, text: "5923b0 8d 84 24 ac 00 00 00 lea 0xac(%esp),%eax -184 ; = E-0x0C"}
  - {target: -, status: hypothesis, text: "5923b7 64 a3 00 00 00 00 mov %eax,%fs:0x0 -184"}
  - {target: -, status: hypothesis, text: "5923bf e8 ... call 0x5894d0 -184"}
  - {target: -, status: hypothesis, text: "引数読みは **0 件**。本文の `[esp+X]` アクセスで最も高い絶対番地は `E−0x04`（`0x592623: 89 5c 24 b8 mov %ebx,0xb8(%esp)`、try level）で、`E+4` 以降（第1引数以降）を読む命令は無い。`ret` は `0x592A5F: c3`（`ret 4` ではない）。"}
  - {target: -, status: hypothesis, text: "4 つの値は「直前の `GetFloat`（`0x588BD0`）→ `f2i`（`0x9828C0`）」の戻り値をその場で積む。**push された trait index がまだスタックに残っている瞬間に store する**ため、D は `-188` になり、リテラル変位は `0x1c`/`0x2c` ではなく `0x20`/`0x30` になる。"}
  - {target: -, status: hypothesis, text: "5923e6 68 d4 0f 00 00 push $0xfd4 -188"}
  - {target: -, status: hypothesis, text: "5923f1 e8 da 67 ff ff call 0x588bd0 -188 GetFloat(0xFD4)"}
  - {target: -, status: hypothesis, text: "5923f6 e8 c5 04 3f 00 call 0x9828c0 -188 f2i"}
  - {target: -, status: hypothesis, text: "592402 89 44 24 20 mov %eax,0x20(%esp) -188 E-0x9C ← f2i(0xFD4)"}
  - {target: -, status: hypothesis, text: "592406 e8 c5 67 ff ff call 0x588bd0 -188 GetFloat(0xFD5)"}
  - {target: -, status: hypothesis, text: "59240b e8 b0 04 3f 00 call 0x9828c0 -188 f2i"}
  - {target: -, status: hypothesis, text: "592417 89 44 24 30 mov %eax,0x30(%esp) -188 E-0x8C ← f2i(0xFD5)"}
  - {target: -, status: hypothesis, text: "59241b e8 b0 67 ff ff call 0x588bd0 -188 GetFloat(0xFD6)"}
  - {target: -, status: hypothesis, text: "592420 e8 9b 04 3f 00 call 0x9828c0 -188 f2i"}
  - {target: -, status: hypothesis, text: "59242c 89 44 24 2c mov %eax,0x2c(%esp) -188 E-0x90 ← f2i(0xFD6)"}
  - {target: -, status: hypothesis, text: "592430 e8 9b 67 ff ff call 0x588bd0 -188 GetFloat(0xFD1)"}
  - {target: -, status: hypothesis, text: "592435 e8 86 04 3f 00 call 0x9828c0 -188 f2i"}
  - {target: -, status: hypothesis, text: "592441 89 44 24 38 mov %eax,0x38(%esp) -188 E-0x84 ← f2i(0xFD1)"}
  - {target: -, status: hypothesis, text: "- `0x588BD0` は「tile の trait map を 16bit キーで引く」getter（`0x588BE6: 0f b7 4a 18 movzwl 0x18(%edx),%ecx` / 見つからなければ `0x588BF6: d9 ee fldz`、`0x588BF9: c2 04 00 ret $0x4`）。"}
  - {target: -, status: hypothesis, text: "- `0x9828C0` は float→int（`0x9828D5: f2 0f 2c 04 24 cvttsd2si (%esp),%eax` / `0x9828DB: c9 leave` / `ret`）。"}
  - {target: -, status: hypothesis, text: "- trait 名の対応は exe 内の登録列で確定（`push index` → `push name` → `call 0x58A0A0` の並び）:"}
  - {target: -, status: hypothesis, text: "0xFD4 ← 0x58AE7F push $0xfd4 / 0xA6A2CC \"wrapwidth\""}
  - {target: -, status: hypothesis, text: "0xFD5 ← 0x58AE5D push $0xfd5 / 0xA6A2E4 \"wraplimit\""}
  - {target: -, status: hypothesis, text: "0xFD6 ← 0x58AE6E push $0xfd6 / 0xA6A2D8 \"wraplines\""}
  - {target: -, status: hypothesis, text: "0xFD1 ← 0x58AB4F push $0xfd1 / 0xA6A48C \"justify\""}
  - {target: -, status: hypothesis, text: "0xFCA ← 0x58AB1C push $0xfca / 0xA6A4A0 \"height\""}
  - {target: -, status: hypothesis, text: "0xFCB ← 0x58AE4C push $0xfcb / 0xA6A2F0 \"width\""}
  - {target: -, status: hypothesis, text: "0xFD7 ← 0x58ABD7 push $0xfd7 / 0xA6A434 \"pagenum\""}
  - {target: -, status: hypothesis, text: "0xFD8 ← 0x58AB3E push $0xfd8 / 0xA6A494 \"ishtml\""}
  - {target: -, status: hypothesis, text: "0xFEF ← 0x58ABC6 push $0xfef / 0xA6A43C \"pagecount\""}
  - {target: -, status: hypothesis, text: "0xFB5 ← 0x58ACF8 push $0xfb5 / 0xA6A388 \"user7\""}
  - {target: -, status: hypothesis, text: "- 依頼文の `[esp+0x1c]` = **E−0x9C**（D=−184 の文脈 `0x592680: 83 7c 24 1c 01 cmpl $0x1,0x1c(%esp)`）、`[esp+0x2c]` = **E−0x8C**（`0x592947: db 44 24 2c fildl 0x2c(%esp)`）。どちらもローカル領域 `[E−0xA4, E−0x0D)` の内側で、**引数ではない**。"}
  - {target: -, status: hypothesis, text: "| E−0x9C (`[esp+0x1c]`) | `0x592402` f2i(wrapwidth) | `0x592687 call 0x57d7a0`→`0x592691 mov %eax,0x1c(%esp)`（<1 のとき） | `0x592680` cmp / `0x5927DD` / `0x592701` lea→arg2 / `0x592933` fildl | trait `0xFCB` \"width\" |"}
  - {target: -, status: hypothesis, text: "| E−0x8C (`[esp+0x2c]`) | `0x592417` f2i(wraplimit) | 分岐B: `0x592822`→`0x592826 cmp %ebx,%ecx`→`0x59283D movl $0x7fffffff,0x8c(%esp)`（0 のとき） | `0x5926FC` lea→arg3 / `0x592822` / `0x592947` fildl | trait `0xFCA` \"height\" |"}
  - {target: -, status: hypothesis, text: "| E−0x90 (`[esp+0x28]`) | `0x59242c` f2i(wraplines) | `0x592695 cmpl $0x1` / `0x59269c movl $0x7fffffff,0x28(%esp)` | `0x59284C` / `0x5926F6`→arg5 | （layout へ） |"}
  - {target: -, status: hypothesis, text: "| E−0x84 (`[esp+0x38]`) | `0x592441` f2i(justify) | なし | `0x5926E5` / `0x592803` | arg6 と `0xFC8`(clips) 判定 |"}
  - {target: -, status: hypothesis, text: "### 2. 縦 cap は `[esp+0x2c]` 側（`[esp+0x1c]` は横）"}
  - {target: -, status: hypothesis, text: "- `[esp+0x1c]`(E−0x9C) の既定値生成は `0x592687: e8 14 b1 fe ff call 0x57d7a0` → `0x59268c: e8 2f 02 3f 00 call 0x9828c0` → `0x592691: 89 44 24 1c mov %eax,0x1c(%esp)`。"}
  - {target: -, status: hypothesis, text: "- `0x57D7A0` の実体（`0x57D7A0..0x57D7E7`）:"}
  - {target: -, status: hypothesis, text: "57d7a3: db 05 4c 6c 06 00 fildl 0xb06c4c ; 640 (int)"}
  - {target: -, status: hypothesis, text: "57d7ac: db 05 50 6c 06 00 fildl 0xb06c50 ; 480 (int)"}
  - {target: -, status: hypothesis, text: "57d7c1: a9 05 00 00 00 test $0x5,%ah"}
  - {target: -, status: hypothesis, text: "57d7c4: 7a 14 jp 0x57d7da ; H>W または順序なし → 1280"}
  - {target: -, status: hypothesis, text: "57d7c8: d8 0d 70 8d a6 00 fmull 0xa68d70 ; double 960.0"}
  - {target: -, status: hypothesis, text: "57d7de: d9 05 a8 88 a6 00 flds 0xa688a8 ; float 1280.0（fallback）"}
  - {target: -, status: hypothesis, text: "- ⇒ 既定値 = **W/H × 960.0**（`0xA68D70` は double `960.0`、`0xA688A8` は float `1280.0`）。**1000.0 ではない**。4:3 では `640/480×960 = 1280`。"}
  - {target: -, status: hypothesis, text: "- 用途は「比較」— `0x592680: 83 7c 24 1c 01 cmpl $0x1,0x1c(%esp)` / `0x592685: 7d 0e jge 0x592695`。消費側に除算は無く、`0x592933: db 44 24 1c fildl 0x1c(%esp)` → `0x59293a: d9 1c 24 fstps (%esp)` → `0x59293d: 68 cb 0f 00 00 push $0xfcb` → `0x592942: e8 69 a5 ff ff call 0x58ceb0`（`ret $0x8`）で trait `0xFCB`（\"width\"）に書くだけ。"}
  - {target: -, status: hypothesis, text: "- `[esp+0x2c]`(E−0x8C) 側が縦 cap:"}
  - {target: -, status: hypothesis, text: "592947: db 44 24 2c fildl 0x2c(%esp) ; f2i(wraplimit)"}
  - {target: -, status: hypothesis, text: "592951: 68 ca 0f 00 00 push $0xfca ; \"height\""}
  - {target: -, status: hypothesis, text: "592956: e8 55 a5 ff ff call 0x58ceb0 ; SetFloat"}
  - {target: -, status: hypothesis, text: "- 0 正規化は「比較」— `0x592822: 8b 4c 24 2c mov 0x2c(%esp),%ecx` / `0x592826: 39 d9 cmp %ebx,%ecx`（ebx=0）/ `0x59283b: 75 0b jne 0x592848` / `0x59283d: c7 84 24 8c 00 00 00 ff ff ff 7f movl $0x7fffffff,0x8c(%esp)`。"}
  - {target: -, status: hypothesis, text: "- 併せて両スロットは `0x576670`（layout、`ret $0x24` = 9 引数）に**ポインタで**渡る: `0x5926FC: 8d 4c 24 44 lea 0x44(%esp),%ecx`(=E−0x8C)→`0x592700: 51 push %ecx`（第3引数）、`0x592701: 8d 54 24 38 lea 0x38(%esp),%edx`(=E−0x9C)→`0x592705: 52 push %edx`（第2引数）、`0x592714: e8 57 3f fe ff call 0x576670`。"}
  - {target: -, status: hypothesis, text: "### 3. `0x592390` の呼び出し元（直接 0 件 / vtable 1 件）"}
  - {target: -, status: hypothesis, text: "- `E8`（`call rel32`）で `0x592390` を狙う命令: **`.text` 0 件 / `.bind` 0 件**（`.text` の E8 は 153,164 個、distinct target 29,687）。"}
  - {target: -, status: hypothesis, text: "- `E9`/`EB`（尾 jump）で `0x592390` を狙う命令: **0 件**。"}
  - {target: -, status: hypothesis, text: "- ファイル全体（7,898,624 B）で dword `0x00592390` の出現: **1 件のみ**、file offset `0x66A0CC` = `.rdata` VA `0xA6AECC`（= TileText vtable slot2）。他セクション・他テーブルに参照は無い。"}
  - {target: -, status: hypothesis, text: "- 動的経路で実測確認できた dispatch は 1 site（tile 仮想呼び出しの総称ループ、`0x58E870` 内）:"}
  - {target: -, status: hypothesis, text: "58e93c: 8b 42 08 mov 0x8(%edx),%eax ; slot2"}
  - {target: -, status: hypothesis, text: "- したがって「各呼び出し元が `[esp+0x2c]` / `[esp+0x1c]` に何を渡すか」の答えは **「誰も何も渡さない」**。両スロットは callee 内で `GetFloat`→`f2i` から作るローカルで、caller は `this` 以外の情報を与えない。"}
  - {target: -, status: hypothesis, text: "caller 種別 site 渡す [esp+0x2c] 渡す [esp+0x1c]"}
  - {target: -, status: hypothesis, text: "vtable slot2 経由 0x58E941 call *%eax callee 内計算 callee 内計算"}
  - {target: -, status: hypothesis, text: "（データ参照） .rdata 0xA6AECC — —"}
  - {target: -, status: hypothesis, text: "### 4. 行追加を止める比較（`0x592390` の内側には無い）"}
  - {target: -, status: hypothesis, text: "- `0x592390..0x592A5F` に**後方分岐 0 件**（＝ループ無し）。`0xFD6`（wraplines）は `0x592410: 68 d6 0f 00 00 push $0xfd6` の 1 回だけ読まれ、比較は既定値ゲート `0x592695` のみ。"}
  - {target: -, status: hypothesis, text: "- 実際の停止は `0x575B40`（`0x576670` から `0x576724: e8 17 f4 ff ff call 0x575b40` で呼ばれる分割器）。`0x5c(%esp)` が wraplines スロット（`+0x14`）であることは v736 の slot 算術（E−1160、`0x575C10` と `0x57625E` の 2 か所一致）に依拠し、本レーンでは再積算していない:"}
  - {target: -, status: hypothesis, text: "57625e: 83 7c 24 5c 00 cmpl $0x0,0x5c(%esp) ; wraplines (+0x14) スロット"}
  - {target: -, status: hypothesis, text: "576263: 7e 0e jle 0x576273 ; <=0 なら上限なし"}
  - {target: -, status: hypothesis, text: "576265: 8b 54 24 5c mov 0x5c(%esp),%edx"}
  - {target: -, status: hypothesis, text: "576269: 39 54 24 2c cmp %edx,0x2c(%esp) ; 行数 vs wraplines"}
  - {target: -, status: hypothesis, text: "57626d: 7e 04 jle 0x576273"}
  - {target: -, status: hypothesis, text: "576271: 77 17 ja 0x57628a ; 行数 > wraplines → 停止(trim)"}
  - {target: -, status: hypothesis, text: "- 幅の折返し判定は `0x576019: 39 43 08 cmp 0x8(%eax),%ebx` / `0x57601c: 7e 08 jle 0x576226`（`+8` = ctor の wrapwidth）。"}
  - {target: -, status: hypothesis, text: "- `0x592390` に入る値（`<text>` 要素 = TileText、クラス名 `TEXT`、id `0x387`）:"}
  - {target: -, status: hypothesis, text: "trait 0xFD4 wrapwidth = 510 → E-0x9C → 0xFCB \"width\" = 510"}
  - {target: -, status: hypothesis, text: "trait 0xFD5 wraplimit = 680 → E-0x8C → 0xFCA \"height\" = 680"}
  - {target: -, status: hypothesis, text: "trait 0xFD6 wraplines 記載なし → GetFloat=0 → f2i=0 → 0x59269C movl $0x7fffffff = 上限なし"}
  - {target: -, status: hypothesis, text: "trait 0xFD8 ishtml = 1 → 0x5926A4 cmp %bl,0x17(%esp) / 0x5926A8 jne 0x592784（分岐B）"}
  - {target: -, status: hypothesis, text: "- 分岐B は `0x576670`（実測 layout）を**呼ばない**ので、`0xFCA` は補正されず `wraplimit=680` の素値が入る。`0xFCB` も同様に `510`。"}
  - {target: -, status: hypothesis, text: "- `user7`(=`0xFB5`) は `0x592390` の push 即値一覧に**存在しない**（後述の全即値）。したがって lineheight=32 は本関数の入力ではなく、`0x592390` は行数を計算しない。`680 / 32 = 21.25` という算術関係は成り立つが、両者を結ぶ除算命令は本レーンでは見つかっていない（下記「未確認」）。"}
  - {target: -, status: hypothesis, text: "`0x592390` が push する即値の全数（28 種）:"}
  - {target: -, status: hypothesis, text: "0x1 0x14 0x9BFCC5 0xA 0xA36430 0xA6B1A4 0xDC"}
  - {target: -, status: hypothesis, text: "0xFA1 0xFA7 0xFAB 0xFAC 0xFAD 0xFC8 0xFCA 0xFCB 0xFCC 0xFCD 0xFCE"}
  - {target: -, status: hypothesis, text: "0xFD1 0xFD3 0xFD4 0xFD5 0xFD6 0xFD7 0xFD8 0xFDE 0xFEF 0xFFFFFFFF"}
  - {target: -, status: hypothesis, text: "（`0xFB5`=user7、`0xFB3`/`0xFB4`/`0xFB6` 等は無い。`0xFCA`/`0xFCB` は 0x592951/0x59293D の**書き込み**。）"}
  - {target: -, status: hypothesis, text: "- **条件1（item 1: 実命令）: PASS** — prologue は `0x592390: 6a ff push $0xffffffff`〜`0x5923AF: 50 push %eax`（D₀=E−184）。`[esp+0x1c]`=E−0x9C は `0x592402: 89 44 24 20 mov %eax,0x20(%esp)`（＝`call 0x588bd0`(0xFD4)+`call 0x9828c0` の戻り値）、`[esp+0x2c]`=E−0x8C は `0x592417: 89 44 24 30 mov %eax,0x30(%esp)`（＝`GetFloat(0xFD5)`+`f2i`）。**引数ではなくローカル計算**（引数域 `E+4` 以降の読み 0 件、`ret` は `c3`）。"}
  - {target: -, status: hypothesis, text: "- **条件2（item 2: 縦 cap の使われ方）: PASS（ただし前提の入れ替わりを訂正）** — 縦 cap は `[esp+0x1c]` ではなく **`[esp+0x2c]`=E−0x8C=wraplimit**。比較（`0x592826 cmp %ebx,%ecx`）で 0 を `0x7fffffff` に正規化し、`0x592947 fildl` → `0x592951 push $0xfca` → `0x592956 call 0x58ceb0`。除算は無い。`[esp+0x1c]`=E−0x9C は**横**（wrapwidth→`0xFCB`）で、比較 `0x592680 cmpl $0x1` により <1 なら `0x57D7A0`（W/H×960.0、fallback 1280.0）を既定にする。"}
  - {target: -, status: hypothesis, text: "- **条件3（item 3: 呼び出し元の実命令）: PASS** — 直接呼び 0 件、データ参照 1 件（`.rdata 0xA6AECC`）、dispatch `0x58E941: ff d0 call *%eax`（`this` のみ、push 0 個）。"}
  - {target: -, status: hypothesis, text: "- **条件4（item 4: 停止条件 1 行）: PASS（所在は 0x592390 の外）** — 「行数 (`[esp+0x2c]`) が wraplines (`[esp+0x5c]`、`+0x14`=`0xFD6`) を超えたら `0x576271: 77 17 ja 0x57628a` で停止（直前の改行まで trim）」。`0x592390` 自身は `0xFCA`=680 を置くだけで行数を数えない（後方分岐 0 件）。"}
  - {target: -, status: hypothesis, text: "- **条件5（item 5: book 供給値）: PASS** — `wrapwidth=510` / `wraplimit=680` / `wraplines` 無し（→上限 `0x7FFFFFFF`）/ `ishtml=1`（分岐B）⇒ `0xFCA(height)=680`、`0xFCB(width)=510`。`user7=32` は本関数の入力ではない。"}
  - {target: -, status: hypothesis, text: "- **アドレスの同定: 一致**（別ルーチンではない）。ただし依頼文の「`[esp+0x1c]` が縦 cap」「既定は ×1000.0」の 2 点は実命令と食い違う（×960.0、縦は `[esp+0x2c]`）。"}
  - {target: -, status: hypothesis, text: "- 参考: v739 の frame 算術（D₀=E−184、ret で 0 閉合）と本レーンの独立積算は一致した。v740 の「`0xFCB←f2i(0xFD4)` は両経路共通」は分岐A の writeback（下記 未確認）と両立しない可能性がある。"}
  - {target: -, status: hypothesis, text: "1. **E8 ヒストグラム**: `0x592300..0x592AFF` を target にする E8 は **0 件**。同走査器で `0x592714` の E8 は `0x576670` に落ちる（生バイト `e8 57 3f fe ff`、`0x592714+5 = 0x592719`、`0x592719 − 0x1C0A9 = 0x576670` を手計算で照合）。`0x57D7A0` へは 38 件。⇒ 走査器はこのアドレス帯で機能しており、「0 件」は偽陰性ではない。"}
  - {target: -, status: hypothesis, text: "2. **対照群**: 同じ TileText vtable の他スロット `0x592250`(slot1) / `0x5922E0`(slot5) / `0x589D60`(slot6) / `0x58FF30`(slot0)、および隣接関数 `0x592A70` も直接呼び **0 件**（＝仮想関数は E8 を持たない、という説明と整合）。"}
  - {target: -, status: hypothesis, text: "3. **データ参照の一意性**: dword `0x00592390` はファイル内 1 件（`0x66A0CC`）だけ。もし直接呼びや関数ポインタ設定があれば追加出現するはず。"}
  - {target: -, status: hypothesis, text: "4. **ループ否定の対照**: `0x592390` 内の条件分岐は全て前方（後方ターゲット 0 件）。ループがあれば `jcc` の後方ターゲットが出る。"}
  - {target: -, status: hypothesis, text: "5. **即値の単独性**: `push 0xFD5` は全域 2 件（登録 `0x58AE5D` と読み `0x5923FB`）、`push 0xFD6` も 2 件（`0x58AE6E` と `0x592410`）。⇒ wraplimit/wraplines を読む関数は `0x592390` だけ、という主張は全数走査に基づく。"}
  - {target: -, status: hypothesis, text: "- 分岐A（`ishtml==0` かつ `font!=0`）で `*arg2`/`*arg3` に書かれる値の由来。`ebp=arg2`/`esi=arg3` は `0x5766FC: 8b 6c 24 78 mov 0x78(%esp),%ebp`（E+8）と `0x5766BA: 8b 74 24 7c mov 0x7c(%esp),%esi`（E+C）で確認した。しかし `0x576738: 8b 54 24 44 mov 0x44(%esp),%edx` / `0x57673C: 8b 44 24 48 mov 0x48(%esp),%eax` / `0x576740: 89 55 00 mov %edx,0x0(%ebp)` / `0x576743: 89 06 mov %eax,(%esi)` が入れる edx/eax が「分割結果の測定幅・測定高」なのかは本レーンで未追跡。ここが確定すると「分岐A の `0xFCB` は `f2i(0xFD4)` か測定幅か」が決まる。"}
  - {target: -, status: hypothesis, text: "- `0xFD6`(wraplines) の tile 既定値。XML に `<wraplines>` が無い場合 `0x588BD0` は `0x588BF6 fldz` を返す（＝0）と読めるが、tile の trait map に別経路で非 0 既定が入る可能性は否定していない。`<1` なら結果は同じ `0x7FFFFFFF`。"}
  - {target: -, status: hypothesis, text: "- `0x592390` に到達する動的呼び出しの全数。`call *0x8(reg)` は 6,562 件、`mov r,[obj+8]; call *r` の候補は 804 件あり、型（TileText か）を静的に解決できない。"}
  - {target: -, status: hypothesis, text: "- `user7`(0xFB5) の消費者。`0x592390` は読まない。`680/32 = 21.25` を行数化する除算命令は本レーンでは未発見。"}
  - {target: -, status: hypothesis, text: "- `0x575B40` 側の `0x5c(%esp)`(=wraplines) と `0x2c(%esp)`(=行数) の slot 同一性は v736 の算術の引用であり、本レーンで独立に再積算していない（命令そのものは `0x57625E`〜`0x576271` で実読）。"}
  - {target: -, status: hypothesis, text: "- image base 相対（`0x192390` 等）で関数アドレスを持つ表があるかは未走査（絶対 VA のみ走査）。"}
  - {target: -, status: hypothesis, text: "- 0x592390 の slot 番号の「意味」（エンジン内の関数名）。`0x387`/`TEXT` 以上の名前は取れていない。"}
  - {target: -, status: hypothesis, text: "1. `0x576700..0x576745` の D 追跡で分岐A の writeback 値（測定幅／測定高）を確定し、v740 の「`0xFCB←f2i(0xFD4)` 両経路共通」を訂正するか裁定する。"}
  - {target: -, status: hypothesis, text: "2. book の per-page 行数は「`0xFCA`=680（高さ）× `user7`=32（lineheight）」の消費側（HTML/`<text>` レイアウト）を別レーンで追う。本レーンの結論は「0x592390 は 680 を入れるだけで行数を出さない」。"}
  - {target: -, status: hypothesis, text: "3. 261.2.1 の実装前提として、`wrapwidth`/`wraplimit`/`wraplines` の 3 値と `ishtml` 分岐（`0x5926A8`）を port の入力仕様に固定する。"}
値表: claims.tsv#44713-44845, targets.tsv

# v883 AJ — `0x592390` の per-page line cap 入力（`[esp+0x2c]` / `[esp+0x1c]`）

- 対象 exe: `/home/hirokikogarumai/zword/samples/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B、PE32 i386、image base `0x400000`）。v739 記録の md5 と一致。
- セクション: `.text` VA `0x401000` / file `0x400` / size `0x626C39`（VA→file は `-0x400C00`）。`.rdata` VA `0xA28000` / file `0x627200`。`.bind` VA `0xBAF000` / file `0x733200` / size `0x55400`。
- 手法: `objdump -d --no-show-raw-insn --start-address/--stop-address` の線形読み + prologue からの `D = esp - E` 積算（`0x592A5F` の `ret` で D が 0 に閉じることを自己検証）。E8 全走査はスクリプトで `.text`（`0x401000..0xA27C39`）と `.bind`（`0xBAF000`+`0x55400`）を対象。
- 本章の `E` は関数 entry の esp（戻りアドレスを指す）。`D₀ = E−184`（`0xB8`）。
- ESM（`/mnt/d/re/Oblivion.esm`）は今回**未使用**。対象は GMST ではなく UI の trait 名登録表（exe 内 `.rdata`）で解決した。

---

## 事実

### 0. アドレスの同定（別ルーチンではない / ただし依頼の前提が 2 点ずれる）

- `0x592390..0x592A5F` が 1 関数（終端は `0x592A5F: c3 ret`）。`0x592A60` は別関数（`xor eax,eax; ret $0xc`）。
- `.rdata` の vtable `0xA6AEC4` の実体（4 byte 読み）:

```text
0xA6AEC4: 0x0058FF30   slot0
0xA6AEC8: 0x00592250   slot1
0xA6AECC: 0x00592390   slot2  ← 対象
0xA6AED0: 0x0058FE30   slot3
0xA6AED4: 0x0058FE40   slot4
0xA6AED8: 0x005922E0   slot5
0xA6AEDC: 0x00589D60   slot6
0xA6AEC0: 0x00AC1D00   CompleteObjectLocator
```

- `0xAC1D00`（COL）→ TypeDescriptor `0xB13DDC` = `.?AVTileText@@`（`+8` が名前。`+0`=`0x00AA3E80`, `+4`=0）。隣の `0xA6AEE8` 側は `.?AVTile3D@@`。
- クラス名文字列 `0xA6AEE0` = `TEXT` を slot4 `0x58FE40: b8 e0 ae a6 00 mov $0xa6aee0,%eax` が返す。slot3 `0x58FE30: b8 87 03 00 00 mov $0x387,%eax`（クラス id `0x387`）。
- ctor は `0x58FDFC: c7 06 c4 ae a6 00 movl $0xa6aec4,(%esi)` で vtable を入れる。
- ⇒ `0x592390` は **TileText の仮想メソッド slot2**。呼び出し規約は `this`=`ecx` のみ（`0x5923BD: 8b f1 mov %ecx,%esi`）。

### 1. prologue と `[esp+0x1c]` / `[esp+0x2c]` の実体（引数ではなくローカル計算）

```text
addr      raw bytes               instruction            D
592390    6a ff                  push $0xffffffff       -4
592392    68 c5 fc 9b 00         push $0x9bfcc5         -8      ; SEH handler
592397    64 a1 00 00 00 00      mov %fs:0x0,%eax       -8
59239d    50                     push %eax              -12     ; 旧 fs:[0] → E-0x0C
59239e    81 ec 98 00 00 00      sub $0x98,%esp         -164    ; ローカル 152B
5923a4    53                     push %ebx              -168
5923a5    55                     push %ebp              -172
5923a6    56                     push %esi              -176
5923a7    57                     push %edi              -180
5923a8    a1 ac 0a b3 00         mov 0xb30aac,%eax      -180    ; cookie
5923ad    33 c4                  xor %esp,%eax          -180
5923af    50                     push %eax              -184    ; D0 = E-184
5923b0    8d 84 24 ac 00 00 00   lea 0xac(%esp),%eax    -184    ; = E-0x0C
5923b7    64 a3 00 00 00 00      mov %eax,%fs:0x0       -184
5923bd    8b f1                  mov %ecx,%esi          -184    ; this
5923bf    e8 ...                 call 0x5894d0          -184
```

引数読みは **0 件**。本文の `[esp+X]` アクセスで最も高い絶対番地は `E−0x04`（`0x592623: 89 5c 24 b8 mov %ebx,0xb8(%esp)`、try level）で、`E+4` 以降（第1引数以降）を読む命令は無い。`ret` は `0x592A5F: c3`（`ret 4` ではない）。

4 つの値は「直前の `GetFloat`（`0x588BD0`）→ `f2i`（`0x9828C0`）」の戻り値をその場で積む。**push された trait index がまだスタックに残っている瞬間に store する**ため、D は `-188` になり、リテラル変位は `0x1c`/`0x2c` ではなく `0x20`/`0x30` になる。

```text
addr      raw bytes             instruction          D    絶対
5923e6    68 d4 0f 00 00        push $0xfd4          -188
5923f1    e8 da 67 ff ff        call 0x588bd0        -188  GetFloat(0xFD4)
5923f6    e8 c5 04 3f 00        call 0x9828c0        -188  f2i
592402    89 44 24 20           mov %eax,0x20(%esp)  -188  E-0x9C  ← f2i(0xFD4)
592406    e8 c5 67 ff ff        call 0x588bd0        -188  GetFloat(0xFD5)
59240b    e8 b0 04 3f 00        call 0x9828c0        -188  f2i
592417    89 44 24 30           mov %eax,0x30(%esp)  -188  E-0x8C  ← f2i(0xFD5)
59241b    e8 b0 67 ff ff        call 0x588bd0        -188  GetFloat(0xFD6)
592420    e8 9b 04 3f 00        call 0x9828c0        -188  f2i
59242c    89 44 24 2c           mov %eax,0x2c(%esp)  -188  E-0x90  ← f2i(0xFD6)
592430    e8 9b 67 ff ff        call 0x588bd0        -188  GetFloat(0xFD1)
592435    e8 86 04 3f 00        call 0x9828c0        -188  f2i
592441    89 44 24 38           mov %eax,0x38(%esp)  -188  E-0x84  ← f2i(0xFD1)
```

- `0x588BD0` は「tile の trait map を 16bit キーで引く」getter（`0x588BE6: 0f b7 4a 18 movzwl 0x18(%edx),%ecx` / 見つからなければ `0x588BF6: d9 ee fldz`、`0x588BF9: c2 04 00 ret $0x4`）。
- `0x9828C0` は float→int（`0x9828D5: f2 0f 2c 04 24 cvttsd2si (%esp),%eax` / `0x9828DB: c9 leave` / `ret`）。
- trait 名の対応は exe 内の登録列で確定（`push index` → `push name` → `call 0x58A0A0` の並び）:

```text
0xFD4 ← 0x58AE7F push $0xfd4 / 0xA6A2CC "wrapwidth"
0xFD5 ← 0x58AE5D push $0xfd5 / 0xA6A2E4 "wraplimit"
0xFD6 ← 0x58AE6E push $0xfd6 / 0xA6A2D8 "wraplines"
0xFD1 ← 0x58AB4F push $0xfd1 / 0xA6A48C "justify"
0xFCA ← 0x58AB1C push $0xfca / 0xA6A4A0 "height"
0xFCB ← 0x58AE4C push $0xfcb / 0xA6A2F0 "width"
0xFD7 ← 0x58ABD7 push $0xfd7 / 0xA6A434 "pagenum"
0xFD8 ← 0x58AB3E push $0xfd8 / 0xA6A494 "ishtml"
0xFEF ← 0x58ABC6 push $0xfef / 0xA6A43C "pagecount"
0xFB5 ← 0x58ACF8 push $0xfb5 / 0xA6A388 "user7"
```

- 依頼文の `[esp+0x1c]` = **E−0x9C**（D=−184 の文脈 `0x592680: 83 7c 24 1c 01 cmpl $0x1,0x1c(%esp)`）、`[esp+0x2c]` = **E−0x8C**（`0x592947: db 44 24 2c fildl 0x2c(%esp)`）。どちらもローカル領域 `[E−0xA4, E−0x0D)` の内側で、**引数ではない**。

| スロット | 初回 store | 既定値 / 正規化 | 読み | 最終出力 |
|---|---|---|---|---|
| E−0x9C (`[esp+0x1c]`) | `0x592402` f2i(wrapwidth) | `0x592687 call 0x57d7a0`→`0x592691 mov %eax,0x1c(%esp)`（<1 のとき） | `0x592680` cmp / `0x5927DD` / `0x592701` lea→arg2 / `0x592933` fildl | trait `0xFCB` "width" |
| E−0x8C (`[esp+0x2c]`) | `0x592417` f2i(wraplimit) | 分岐B: `0x592822`→`0x592826 cmp %ebx,%ecx`→`0x59283D movl $0x7fffffff,0x8c(%esp)`（0 のとき） | `0x5926FC` lea→arg3 / `0x592822` / `0x592947` fildl | trait `0xFCA` "height" |
| E−0x90 (`[esp+0x28]`) | `0x59242c` f2i(wraplines) | `0x592695 cmpl $0x1` / `0x59269c movl $0x7fffffff,0x28(%esp)` | `0x59284C` / `0x5926F6`→arg5 | （layout へ） |
| E−0x84 (`[esp+0x38]`) | `0x592441` f2i(justify) | なし | `0x5926E5` / `0x592803` | arg6 と `0xFC8`(clips) 判定 |

### 2. 縦 cap は `[esp+0x2c]` 側（`[esp+0x1c]` は横）

- `[esp+0x1c]`(E−0x9C) の既定値生成は `0x592687: e8 14 b1 fe ff call 0x57d7a0` → `0x59268c: e8 2f 02 3f 00 call 0x9828c0` → `0x592691: 89 44 24 1c mov %eax,0x1c(%esp)`。
- `0x57D7A0` の実体（`0x57D7A0..0x57D7E7`）:

```text
57d7a3: db 05 4c 6c 06 00   fildl 0xb06c4c      ; 640 (int)
57d7ac: db 05 50 6c 06 00   fildl 0xb06c50      ; 480 (int)
57d7bd: d8 d1               fcom %st(1)
57d7c1: a9 05 00 00 00      test $0x5,%ah
57d7c4: 7a 14               jp 0x57d7da         ; H>W または順序なし → 1280
57d7c6: de f1               fdivrp %st,%st(1)   ; ST1 = 640/480
57d7c8: d8 0d 70 8d a6 00   fmull 0xa68d70      ; double 960.0
57d7de: d9 05 a8 88 a6 00   flds 0xa688a8       ; float 1280.0（fallback）
```

- ⇒ 既定値 = **W/H × 960.0**（`0xA68D70` は double `960.0`、`0xA688A8` は float `1280.0`）。**1000.0 ではない**。4:3 では `640/480×960 = 1280`。
- 用途は「比較」— `0x592680: 83 7c 24 1c 01 cmpl $0x1,0x1c(%esp)` / `0x592685: 7d 0e jge 0x592695`。消費側に除算は無く、`0x592933: db 44 24 1c fildl 0x1c(%esp)` → `0x59293a: d9 1c 24 fstps (%esp)` → `0x59293d: 68 cb 0f 00 00 push $0xfcb` → `0x592942: e8 69 a5 ff ff call 0x58ceb0`（`ret $0x8`）で trait `0xFCB`（"width"）に書くだけ。
- `[esp+0x2c]`(E−0x8C) 側が縦 cap:

```text
592947: db 44 24 2c        fildl 0x2c(%esp)     ; f2i(wraplimit)
59294b: 51                 push %ecx
59294c: 8b ce              mov %esi,%ecx
59294e: d9 1c 24           fstps (%esp)
592951: 68 ca 0f 00 00     push $0xfca          ; "height"
592956: e8 55 a5 ff ff     call 0x58ceb0        ; SetFloat
```

- 0 正規化は「比較」— `0x592822: 8b 4c 24 2c mov 0x2c(%esp),%ecx` / `0x592826: 39 d9 cmp %ebx,%ecx`（ebx=0）/ `0x59283b: 75 0b jne 0x592848` / `0x59283d: c7 84 24 8c 00 00 00 ff ff ff 7f movl $0x7fffffff,0x8c(%esp)`。
- 併せて両スロットは `0x576670`（layout、`ret $0x24` = 9 引数）に**ポインタで**渡る: `0x5926FC: 8d 4c 24 44 lea 0x44(%esp),%ecx`(=E−0x8C)→`0x592700: 51 push %ecx`（第3引数）、`0x592701: 8d 54 24 38 lea 0x38(%esp),%edx`(=E−0x9C)→`0x592705: 52 push %edx`（第2引数）、`0x592714: e8 57 3f fe ff call 0x576670`。

### 3. `0x592390` の呼び出し元（直接 0 件 / vtable 1 件）

- `E8`（`call rel32`）で `0x592390` を狙う命令: **`.text` 0 件 / `.bind` 0 件**（`.text` の E8 は 153,164 個、distinct target 29,687）。
- `E9`/`EB`（尾 jump）で `0x592390` を狙う命令: **0 件**。
- ファイル全体（7,898,624 B）で dword `0x00592390` の出現: **1 件のみ**、file offset `0x66A0CC` = `.rdata` VA `0xA6AECC`（= TileText vtable slot2）。他セクション・他テーブルに参照は無い。
- 動的経路で実測確認できた dispatch は 1 site（tile 仮想呼び出しの総称ループ、`0x58E870` 内）:

```text
58e93a: 8b 16              mov (%esi),%edx        ; edx = this->vtable
58e93c: 8b 42 08           mov 0x8(%edx),%eax     ; slot2
58e93f: 8b ce              mov %esi,%ecx          ; this
58e941: ff d0              call *%eax             ; push 0 個 = スタック引数 0
```

- したがって「各呼び出し元が `[esp+0x2c]` / `[esp+0x1c]` に何を渡すか」の答えは **「誰も何も渡さない」**。両スロットは callee 内で `GetFloat`→`f2i` から作るローカルで、caller は `this` 以外の情報を与えない。

```text
caller 種別             site                          渡す [esp+0x2c]  渡す [esp+0x1c]
直接 call rel32         なし（0 件）                   —                —
尾 jmp                  なし（0 件）                   —                —
vtable slot2 経由       0x58E941 call *%eax            callee 内計算     callee 内計算
（データ参照）          .rdata 0xA6AECC                —                —
```

### 4. 行追加を止める比較（`0x592390` の内側には無い）

- `0x592390..0x592A5F` に**後方分岐 0 件**（＝ループ無し）。`0xFD6`（wraplines）は `0x592410: 68 d6 0f 00 00 push $0xfd6` の 1 回だけ読まれ、比較は既定値ゲート `0x592695` のみ。
- 実際の停止は `0x575B40`（`0x576670` から `0x576724: e8 17 f4 ff ff call 0x575b40` で呼ばれる分割器）。`0x5c(%esp)` が wraplines スロット（`+0x14`）であることは v736 の slot 算術（E−1160、`0x575C10` と `0x57625E` の 2 か所一致）に依拠し、本レーンでは再積算していない:

```text
57625e: 83 7c 24 5c 00      cmpl $0x0,0x5c(%esp)   ; wraplines (+0x14) スロット
576263: 7e 0e               jle 0x576273           ; <=0 なら上限なし
576265: 8b 54 24 5c         mov 0x5c(%esp),%edx
576269: 39 54 24 2c         cmp %edx,0x2c(%esp)    ; 行数 vs wraplines
57626d: 7e 04               jle 0x576273
57626f: 85 f6               test %esi,%esi
576271: 77 17               ja 0x57628a           ; 行数 > wraplines → 停止(trim)
```

- 幅の折返し判定は `0x576019: 39 43 08 cmp 0x8(%eax),%ebx` / `0x57601c: 7e 08 jle 0x576226`（`+8` = ctor の wrapwidth）。

### 5. book（`book_page_1_text`）の供給値

- `book_menu.xml` の `book_page_1_text`（`docs/evidence/pilot_1a/01_1a_inert.md` の転記。原典は BSA 内 `menus/book_menu.xml`）: `ishtml=true` / `wrapwidth = BookMenu.user4 = 510` / `wraplimit = 680` / `font = BookMenu.user5 = 1` / `wraplines` の記載なし / `user7 = 32`。
- `0x592390` に入る値（`<text>` 要素 = TileText、クラス名 `TEXT`、id `0x387`）:

```text
trait 0xFD4 wrapwidth = 510 → E-0x9C → 0xFCB "width"  = 510
trait 0xFD5 wraplimit = 680 → E-0x8C → 0xFCA "height" = 680
trait 0xFD6 wraplines       記載なし → GetFloat=0 → f2i=0 → 0x59269C movl $0x7fffffff = 上限なし
trait 0xFD8 ishtml   = 1    → 0x5926A4 cmp %bl,0x17(%esp) / 0x5926A8 jne 0x592784（分岐B）
```

- 分岐B は `0x576670`（実測 layout）を**呼ばない**ので、`0xFCA` は補正されず `wraplimit=680` の素値が入る。`0xFCB` も同様に `510`。
- `user7`(=`0xFB5`) は `0x592390` の push 即値一覧に**存在しない**（後述の全即値）。したがって lineheight=32 は本関数の入力ではなく、`0x592390` は行数を計算しない。`680 / 32 = 21.25` という算術関係は成り立つが、両者を結ぶ除算命令は本レーンでは見つかっていない（下記「未確認」）。

`0x592390` が push する即値の全数（28 種）:

```text
0x1 0x14 0x9BFCC5 0xA 0xA36430 0xA6B1A4 0xDC
0xFA1 0xFA7 0xFAB 0xFAC 0xFAD 0xFC8 0xFCA 0xFCB 0xFCC 0xFCD 0xFCE
0xFD1 0xFD3 0xFD4 0xFD5 0xFD6 0xFD7 0xFD8 0xFDE 0xFEF 0xFFFFFFFF
```

（`0xFB5`=user7、`0xFB3`/`0xFB4`/`0xFB6` 等は無い。`0xFCA`/`0xFCB` は 0x592951/0x59293D の**書き込み**。）

---

## 判定

- **条件1（item 1: 実命令）: PASS** — prologue は `0x592390: 6a ff push $0xffffffff`〜`0x5923AF: 50 push %eax`（D₀=E−184）。`[esp+0x1c]`=E−0x9C は `0x592402: 89 44 24 20 mov %eax,0x20(%esp)`（＝`call 0x588bd0`(0xFD4)+`call 0x9828c0` の戻り値）、`[esp+0x2c]`=E−0x8C は `0x592417: 89 44 24 30 mov %eax,0x30(%esp)`（＝`GetFloat(0xFD5)`+`f2i`）。**引数ではなくローカル計算**（引数域 `E+4` 以降の読み 0 件、`ret` は `c3`）。
- **条件2（item 2: 縦 cap の使われ方）: PASS（ただし前提の入れ替わりを訂正）** — 縦 cap は `[esp+0x1c]` ではなく **`[esp+0x2c]`=E−0x8C=wraplimit**。比較（`0x592826 cmp %ebx,%ecx`）で 0 を `0x7fffffff` に正規化し、`0x592947 fildl` → `0x592951 push $0xfca` → `0x592956 call 0x58ceb0`。除算は無い。`[esp+0x1c]`=E−0x9C は**横**（wrapwidth→`0xFCB`）で、比較 `0x592680 cmpl $0x1` により <1 なら `0x57D7A0`（W/H×960.0、fallback 1280.0）を既定にする。
- **条件3（item 3: 呼び出し元の実命令）: PASS** — 直接呼び 0 件、データ参照 1 件（`.rdata 0xA6AECC`）、dispatch `0x58E941: ff d0 call *%eax`（`this` のみ、push 0 個）。
- **条件4（item 4: 停止条件 1 行）: PASS（所在は 0x592390 の外）** — 「行数 (`[esp+0x2c]`) が wraplines (`[esp+0x5c]`、`+0x14`=`0xFD6`) を超えたら `0x576271: 77 17 ja 0x57628a` で停止（直前の改行まで trim）」。`0x592390` 自身は `0xFCA`=680 を置くだけで行数を数えない（後方分岐 0 件）。
- **条件5（item 5: book 供給値）: PASS** — `wrapwidth=510` / `wraplimit=680` / `wraplines` 無し（→上限 `0x7FFFFFFF`）/ `ishtml=1`（分岐B）⇒ `0xFCA(height)=680`、`0xFCB(width)=510`。`user7=32` は本関数の入力ではない。
- **アドレスの同定: 一致**（別ルーチンではない）。ただし依頼文の「`[esp+0x1c]` が縦 cap」「既定は ×1000.0」の 2 点は実命令と食い違う（×960.0、縦は `[esp+0x2c]`）。
- 参考: v739 の frame 算術（D₀=E−184、ret で 0 閉合）と本レーンの独立積算は一致した。v740 の「`0xFCB←f2i(0xFD4)` は両経路共通」は分岐A の writeback（下記 未確認）と両立しない可能性がある。

---

## 陰性対照

1. **E8 ヒストグラム**: `0x592300..0x592AFF` を target にする E8 は **0 件**。同走査器で `0x592714` の E8 は `0x576670` に落ちる（生バイト `e8 57 3f fe ff`、`0x592714+5 = 0x592719`、`0x592719 − 0x1C0A9 = 0x576670` を手計算で照合）。`0x57D7A0` へは 38 件。⇒ 走査器はこのアドレス帯で機能しており、「0 件」は偽陰性ではない。
2. **対照群**: 同じ TileText vtable の他スロット `0x592250`(slot1) / `0x5922E0`(slot5) / `0x589D60`(slot6) / `0x58FF30`(slot0)、および隣接関数 `0x592A70` も直接呼び **0 件**（＝仮想関数は E8 を持たない、という説明と整合）。
3. **データ参照の一意性**: dword `0x00592390` はファイル内 1 件（`0x66A0CC`）だけ。もし直接呼びや関数ポインタ設定があれば追加出現するはず。
4. **ループ否定の対照**: `0x592390` 内の条件分岐は全て前方（後方ターゲット 0 件）。ループがあれば `jcc` の後方ターゲットが出る。
5. **即値の単独性**: `push 0xFD5` は全域 2 件（登録 `0x58AE5D` と読み `0x5923FB`）、`push 0xFD6` も 2 件（`0x58AE6E` と `0x592410`）。⇒ wraplimit/wraplines を読む関数は `0x592390` だけ、という主張は全数走査に基づく。

---

## 未確認

- 分岐A（`ishtml==0` かつ `font!=0`）で `*arg2`/`*arg3` に書かれる値の由来。`ebp=arg2`/`esi=arg3` は `0x5766FC: 8b 6c 24 78 mov 0x78(%esp),%ebp`（E+8）と `0x5766BA: 8b 74 24 7c mov 0x7c(%esp),%esi`（E+C）で確認した。しかし `0x576738: 8b 54 24 44 mov 0x44(%esp),%edx` / `0x57673C: 8b 44 24 48 mov 0x48(%esp),%eax` / `0x576740: 89 55 00 mov %edx,0x0(%ebp)` / `0x576743: 89 06 mov %eax,(%esi)` が入れる edx/eax が「分割結果の測定幅・測定高」なのかは本レーンで未追跡。ここが確定すると「分岐A の `0xFCB` は `f2i(0xFD4)` か測定幅か」が決まる。
- `0xFD6`(wraplines) の tile 既定値。XML に `<wraplines>` が無い場合 `0x588BD0` は `0x588BF6 fldz` を返す（＝0）と読めるが、tile の trait map に別経路で非 0 既定が入る可能性は否定していない。`<1` なら結果は同じ `0x7FFFFFFF`。
- `0x592390` に到達する動的呼び出しの全数。`call *0x8(reg)` は 6,562 件、`mov r,[obj+8]; call *r` の候補は 804 件あり、型（TileText か）を静的に解決できない。
- `user7`(0xFB5) の消費者。`0x592390` は読まない。`680/32 = 21.25` を行数化する除算命令は本レーンでは未発見。
- `0x575B40` 側の `0x5c(%esp)`(=wraplines) と `0x2c(%esp)`(=行数) の slot 同一性は v736 の算術の引用であり、本レーンで独立に再積算していない（命令そのものは `0x57625E`〜`0x576271` で実読）。
- image base 相対（`0x192390` 等）で関数アドレスを持つ表があるかは未走査（絶対 VA のみ走査）。
- 0x592390 の slot 番号の「意味」（エンジン内の関数名）。`0x387`/`TEXT` 以上の名前は取れていない。

---

## 次

1. `0x576700..0x576745` の D 追跡で分岐A の writeback 値（測定幅／測定高）を確定し、v740 の「`0xFCB←f2i(0xFD4)` 両経路共通」を訂正するか裁定する。
2. book の per-page 行数は「`0xFCA`=680（高さ）× `user7`=32（lineheight）」の消費側（HTML/`<text>` レイアウト）を別レーンで追う。本レーンの結論は「0x592390 は 680 を入れるだけで行数を出さない」。
3. 261.2.1 の実装前提として、`wrapwidth`/`wraplimit`/`wraplines` の 3 値と `ishtml` 分岐（`0x5926A8`）を port の入力仕様に固定する。
