id: v774
title: v774 — `0x548020`〜`0x548200` 派生値計算関数の一族（`0x548030` の bool 分岐＝何の新式か）
claim: 関連裁定: tmp/re/v754_derived_recalc.md（FUN_00548020=HP 式）、tmp/re/v773_esm_gmst.md（ESM/EXE の GMST 実値）。
status: confirmed
kind: 確定
targets: 0x548030, 0x41BAE0, 0xB37670, 0x548020, 0x985B70, 0x5481C0, 0x663D1D, 0x9828C0, 0xB35464, 0xB37D90, 0x548037, 0x5480A0
evidence: 部分確定, 推測
created: 2026-12-09
split: none
claims:
  - {target: 0x548020, status: hypothesis, text: "# v774 — `0x548020`〜`0x548200` 派生値計算関数の一族（`0x548030` の bool 分岐＝何の新式か）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象アーティファクト: `/mnt/d/re/Oblivion.exe`、md5 **`cdd2f0c5eff198d4f26b7b5b54ce4930`**（先頭で再確認済み）、ImageBase `0x400000`、PE 32-bit（magic `0x10b`）。"}
  - {target: 0x548030, status: hypothesis, text: "- 起点チケット: tsumugi `#244`「`0x548030` の bool 分岐＝NewFormula 系候補（GMST `0xB37670/78/80`, `0xB37D90/98`）」。"}
  - {target: 0x548030, status: hypothesis, text: "- `0x548030` が読む 5 スロットの**全出現**（objdump 即値 grep、`0x…` 完全一致）は**各 3 件のみ**で、内訳は **(a) `0x548030` 内の read 1 件 ＋ (b) 登録ルーチンの `mov ecx,0x…`（=thiscall の this= スロット番地）1 件 ＋ (c) getter thunk の `mov ecx,0x…` 1 件**。**`mov DWORD PTR ds:0x…`／`mov [0x…]` 形の直接 store は 1 件も無い** `[確定(0x548037)(negative)]`。"}
  - {target: 0x548030, status: hypothesis, text: "| スロット | editorID（原文） | EXE 既定 | read（`0x548030` 内） | 登録 `mov ecx` | 登録 call | getter thunk |"}
  - {target: 0xB37670, status: hypothesis, text: "| `0xB37670` | `fSkillUseSpecMult` | 0.75 | `0x548037 fld ds:0xB37670` | `0x9EBAAF` | `0x41BAE0` | `0xA1F400` |"}
  - {target: 0xB37678, status: hypothesis, text: "| `0xB37678` | `fSkillUseMajorMult` | 0.75 | `0x54804C fld ds:0xB37678` | `0x9EBADF` | `0x41BAE0` | `0xA1F410` |"}
  - {target: 0xB37680, status: hypothesis, text: "| `0xB37680` | `fSkillUseMinorMult` | 1.25 | `0x548054 fld ds:0xB37680` | `0x9EBB0F` | `0x41BAE0` | `0xA1F420` |"}
  - {target: 0xB37D90, status: hypothesis, text: "| `0xB37D90` | `fSkillUseExp` | 1.0（`fld1`） | `0x548070 fld ds:0xB37D90` | `0x9EE176` | `0x41BAE0` | `0xA20240` |"}
  - {target: 0xB37D98, status: hypothesis, text: "| `0xB37D98` | `fSkillUseFactor` | 1.0（`fld1`） | `0x548062 fmul ds:0xB37D98` | `0x9EE1A6` | `0x41BAE0` | `0xA20250` |"}
  - {target: 0x41BAE0, status: hypothesis, text: "- **これは GMST キャッシュである** `[確定(0x41BAE0)]`。根拠: 登録ルーチン（例 `0x9EBAA0`）は `fld <既定 float>; push; fstp [esp]; push <editorID 文字列番地>; mov ecx,0xB37670; call 0x41BAE0` の形をとり、`0x41BAE0` の本体が `0x41BB10 fstp DWORD PTR [esi]`（`esi=ecx`）で**スロットへ既定値**を、`0x41BB12 mov [esi+0x4],eax` で**editorID 文字列番地**を書く（int 版は `0x419A70` の `0x419AA3 mov [esi],ecx`）。`0x981FB4` は thunk を 1 引数で受ける登録先（戻り 0/−1）。"}
  - {target: 0x548030, status: hypothesis, text: "- **editorID は GMST の名前そのもの**（`0x548030` の分岐は NewFormula 系ではない） `[確定(0x9EBAAF)(negative)]`。`fNewFormulaFatigueMult` 等の名前は EXE 文字列にも ESM にも存在しない（`v773` §3/§陰性対照: ESM バイト 0 件、EXE 未登録）。"}
  - {target: 0xB37670, status: hypothesis, text: "- スロットは 8 B 構造 `{値(4B); editorID 文字列番地(4B)}`（`0xB37670`→`0xB37678` が +8、`0xB375A0`→`0xB375B0` が +0x10=2 スロット分）。getter thunk は `mov ecx,スロット; jmp 0x4055E0`。"}
  - {target: 0x548020, status: hypothesis, text: "### 2. 関数表（`0x548020`〜`0x548200`、objdump `int3` 境界）"}
  - {target: 00548020, status: hypothesis, text: "| `FUN_00548020` | `0x548020`〜`0x54802E` | `0xB37720` = `fPCBaseHealthMult`(2.0) | **HP**（`v754` で `[Player+0x84]` に到達） | int（`jmp 0x9828C0`） |"}
  - {target: 00548030, status: hypothesis, text: "| `FUN_00548030` | `0x548030`〜`0x548093` | `fSkillUseSpec/Major/MinorMult` ＋ `fSkillUseExp/Factor` | **skill use（スキル使用 XP）**、後述 §5 | float（末尾 `0x548093 ret`、st0） |"}
  - {target: 005480A0, status: hypothesis, text: "| `FUN_005480A0` | `0x5480A0`〜`0x548123` | `iLevelUp01Mult`〜`iLevelUp10Mult`（`0xB37620`〜`0xB37668`） | **level-up 倍率の index 引き** | int（`[slot]`） |"}
  - {target: 00548130, status: hypothesis, text: "| `FUN_00548130` | `0x548130`〜`0x5481B0` | `fBarterHaggleBase/Curve/DispMult`（`0xB375C0/D0/98`） | **barter（haggle）の述語** | bool（`al`） |"}
  - {target: 005481C0, status: hypothesis, text: "| `FUN_005481C0` | `0x5481C0`〜`0x54823A` | `fBarterBuyBase/Mult`＋`fBarterDispBase`（`0xB375A0/B0/90`） | **barter 買値** | float（st0） |"}
  - {target: 0x548019, status: hypothesis, text: "- 各関数の範囲根拠: `0x548019..0x54801F` と `0x54802F` と `0x548094..0x54809F` と `0x5481B1..0x5481BF` が `int3` 埋め。`0x5481C0` の関数は `0x548200` を越えて `0x54823A ret` まで続く（**表の末尾関数が領域右端をまたぐ**）。"}
  - {target: 005480A0, status: hypothesis, text: "- `FUN_005480A0` の実体: `0x5480AF..0x5480F6` で 10 スロット番地を `[esp]..[esp+0x24]` に並べ、`0x5480FE cmp ecx,0xA` で上限 10 にクランプし `0x54810B mov ecx,[esp+ecx*4-0x4]; 0x54811E mov eax,[ecx]` で値を返す。スロット名は登録ルーチンから `0xB37620=iLevelUp01Mult` … `0xB37668=iLevelUp10Mult` `[確定(0x9EB967)]`。"}
  - {target: 00548020, status: hypothesis, text: "- `FUN_00548020` の read は `0x548024 fmul ds:0xB37720`、末尾 `0x548014 jmp 0x9828C0`。`0x9828C0` は `0x9828D5 cvttsd2si eax,QWORD PTR [esp]`＝**float→int の戻り変換**。"}
  - {target: 0x548030, status: hypothesis, text: "### 3. `0x548030` の実引数（呼び出し元 `0x663CF5`）"}
  - {target: 0x663CF5, status: hypothesis, text: "- 呼び出し元はただ 1 件 `0x663CF5`（objdump `call 0x548030` = 1 件）`[確定(0x663CF5)]`。所属関数は `0x663C50`〜`0x663D2A`（`0x663C50 mov eax,[esp+4]` 開始、`0x663D2A ret 4` 終端）。"}
  - {target: 0x663CF2, status: hypothesis, text: "- 呼び出し規約は cdecl（`0x663CF2 push ecx; 0x663CF3 push edx; 0x663CF4 push ebp; call`、callee は `ret`、caller が `0x663D00 add esp,0xC`）。callee 側で `[esp+4]=arg1`、`[esp+8]=arg2`、`[esp+0xC]=arg3`。"}
  - {target: 0x54805E, status: hypothesis, text: "| arg1（int, `[esp+4]`） | `0x54805E fild [esp+4]` | `ebp = 0x5F1910(actor, [form+0x2C])`（`0x663C99 call`→`0x663CA0 mov ebp,eax`） | **計算値**（skill use。`0x5F1910` は `0x9828C0` で int 化して返す） |"}
  - {target: 0x548030, status: hypothesis, text: "| arg2（bool, `[esp+8]`） | `0x548030 cmp BYTE [esp+8],0` | `0x663CD0 sete al`（`[class+0x40]`(=`0x6ECC80`) と `[form+0x34]` の一致） | **計算値**（skill が specialization か） |"}
  - {target: 0xC, status: hypothesis, text: "| arg3（bool, `[esp+0xC]`） | `0x548041 cmp BYTE [esp+0xC],0` | `0x5E3320`→`0x51C090(class, [form+0x2C])`（`0x663CE1 call`） | **計算値**（class の 7 要素 `[class+0x44+i*4]` に skill が含まれるか＝major か） |"}
  - {target: 0x663CD0, status: hypothesis, text: "- **どちらも GMST 値でも定数でもない** `[確定(0x663CD0)]`。既定経路（`0x663CB8 je 0x663CEA`、`[skillform+0xC]==[0xB37D00]`）は arg2=arg3=0 に落ちる。"}
  - {target: 0x5E3320, status: hypothesis, text: "- 補足: `0x5E3320` は `0x4D7F80` と仮想 `[vtbl+0x170]` を踏んで `[obj+0x104]`（=`v754` の class ポインタ）を返す。"}
  - {target: 0x985B70, status: hypothesis, text: "### 4. `0x985B70` の役割 = pow（冪）"}
  - {target: 0x985B70, status: hypothesis, text: "- `0x985B70` は `fyl2x` を使う x87 冪算ヘルパである `[確定(0x985C1A)]`。根拠: `0x985C1A fyl2x`（= `y·log2(x)`）→ `0x985C1C call 0x991B00` → `0x985C26 fchs` 経路、および `0x985B7C stmxcsr` / `0x985B91 fnstcw` の SSE/cw 分岐と `0x991B45` / `0x991AA0` / `0x991BE9` / `0x991B9E`（MSVC `pow` 内部）。**clamp でも丸めでもない**。"}
  - {target: 0x54806C, status: hypothesis, text: "- 呼び出され方: `0x54806C fld [esp+4](=t); 0x548070 fld ds:0xB37D90(fSkillUseExp); 0x548076 call 0x985B70` → st0=`t^fSkillUseExp`。`0x51C090` を「clamp」仮説にする根拠は無い。"}
  - {target: 0x548030, status: hypothesis, text: "### 5. `0x548030` の結果の格納先（疲労・マジカではない）"}
  - {target: 0x663D1D, status: hypothesis, text: "- 呼び出し元が結果を書く命令は `0x663D1D fstp DWORD PTR [edi+eax*4+0x7A4]`（`0x663D19 mov eax,[esp+0x10]` で index を取る）。`edi = ecx`（`0x663C58 mov edi,ecx`＝this=**actor**）、`eax = skillID-0xC`（`0x663C5A lea ecx,[eax-0xC]; 0x663C60 ja` で `[0xC,0x20]`＝**21 skill** に範囲制限）`[確定(0x663D1D)]`。"}
  - {target: 0xC, status: hypothesis, text: "- よって格納先は **`[actor + (skillID-0xC)*4 + 0x7A4]`**、すなわち **actor のスキル別 float 配列**。`0x548030` の計算は"}
  - {target: 0x663CFE, status: hypothesis, text: "で、`0x663CFE..0x663D15` の `fldz`／`fcomp` 分岐で `r==0` のとき `1.0` を入れる補正がある。"}
  - {target: 0x663D1D, status: hypothesis, text: "- → **疲労でもマジカでもない** `[確定(0x663D1D)(negative)]`。HP/Fatigue のフィールド（`[Player+0x84]`・`[Player+0x24+0xA]`、`v754`）とは別系統。"}
  - {target: 0x547EB0, status: hypothesis, text: "- **左隣（`0x547EB0`〜`0x548014`）= Fatigue 系** `[確定(0x547F24)]`: `0x547F24` は `fFatigueReturnMult`(`0xB37548`)、`0x547F40` は `fFatigueRunMult`(`0xB37558`)×x＋`fFatigueRunBase`(`0xB37550`)、`0x547F60` は `fFatigueJumpMult`(`0xB37568`)×x＋`fFatigueJumpBase`(`0xB37560`)、`0x547F80` は level スケール付き。`0xB37550=0xA5A098 fFatigueRunBase` 等は登録ルーチンから確定。"}
  - {target: 0x548240, status: hypothesis, text: "- **右隣（`0x548240`〜）**: `0x548240`＝barter 売値（`fBarterSellBase/Mult`＝`0xB375A8/B8`）、`0x5482B0`＝bool で `0xB37710`/`0xB37718` を選ぶ式、`0x5482F0`＝`0xB37998/A0/A8` を使う式。`0x5482B0` は `0x548030` と**同型の bool 分岐**だが**別 GMST 対**（この 2 つは §1 の 5 スロットとは別番地）。"}
  - {target: 0xB37670, status: hypothesis, text: "| 1. `0xB37670/78/80/90/98` は GMST キャッシュか | **YES**。各スロットは登録ルーチンが editorID で書く `{値; editorID}` 8 B | §1 | `[確定(0x41BAE0)]` |"}
  - {target: 0x548030, status: hypothesis, text: "| 1b. `0x548030` の分岐は NewFormula 系か | **NO**。editorID は `fSkillUseSpec/Major/MinorMult`＋`fSkillUseExp/Factor`。`fNewFormula*` は EXE/ESM とも不在 | §1 | `[確定(0x9EBAAF)(negative)]` |"}
  - {target: 0x548037, status: hypothesis, text: "| 1c. 直接 store 形の書き手は有るか | **無い**。全出現 各 3 件、store 形 0 件 | §1 | `[確定(0x548037)(negative)]` |"}
  - {target: 0x548020, status: hypothesis, text: "| 2. 領域の関数分割と各戻り値の素性 | HP=`0x548020`／skill use=`0x548030`／level-up 倍率=`0x5480A0`／barter haggle=`0x548130`／barter 買値=`0x5481C0` | §2 | `[確定(0x548020)]` |"}
  - {target: 0x548030, status: hypothesis, text: "| 3. `0x548030` の実引数（GMST か定数か） | いずれも**計算値**（skill use、specialization 述語、major 述語）。**GMST 由来でも定数でもない** | §3 | `[確定(0x663CD0)]` |"}
  - {target: 0x985B70, status: hypothesis, text: "| 4. `0x985B70` の役割 | **pow**（`fyl2x`） | §4 | `[確定(0x985C1A)]` |"}
  - {target: 0x548030, status: hypothesis, text: "| 5. `0x548030` の格納先は疲労/マジカか | **NO**。`[actor+(skillID-0xC)*4+0x7A4]` の skill 別 float | §5 | `[確定(0x663D1D)(negative)]` |"}
  - {target: 0x548030, status: hypothesis, text: "| 6. `#244` を「NewFormula 分岐の実在」に更新できるか | **できない**。1 は GMST キャッシュだが 5 が skill use のため、NewFormula 仮説は**否定**。`#244` は「`0x548030`＝SkillUse 式」として閉じる | §1・§5 | `[確定(0x548030)]` |"}
  - {target: 0xB35464, status: hypothesis, text: "- 正例: `0xB35464` を同じ即値 grep に掛けると `0x548113 mov DWORD PTR ds:0xB35464,ecx`、`0x403BE6 mov DWORD PTR ds:0xB35464,ecx`、`0x4AEBC0 fstp DWORD PTR ds:0xB35464` 等を返す（store 形を検出できる）。"}
  - {target: 0xB37554, status: hypothesis, text: "- 負例（未使用パディング `0xB37554`）: 全 0 件。"}
  - {target: 0xB37670, status: hypothesis, text: "- 判定: **PASS**。→「`0xB37670` 等に store 形が無い」は計測器が効いた上での不在であり、「無い」の根拠として有効。逆にこの NC が無ければ、grep の書式ミスを「store 無し」と誤読しうる。"}
  - {target: 0xB37670, status: hypothesis, text: "- **`0xB37670` 等への間接書込み**（`mov [reg+offs],…` で `reg` に `0xB376xx` を載せる形）は即値 grep では捕まらない。§1 の「直接 store 0 件」は**即値形のみ**の断定。間接形の存否は未確認（ただし登録ルーチンが `ecx`=スロット番地で `0x41BAE0` に渡す設計から、通常は登録経由）。"}
  - {target: 00548030, status: hypothesis, text: "- **`FUN_00548030` の呼び出し元関数（`0x663C50`）の正式名**は未確認（`Actor::UpdateSkillUse(skillID)` 相当と推定）。同関数の caller 集合も未確認。"}
  - {target: 0x548130, status: hypothesis, text: "- **`0x548130` / `0x5481C0` の入出力意味**（haggle 成立判定か価格かの細部）は未確認。呼び出し元（`0x5E1187` / `0x5E124D`）が vtable `+0x284` で AV 7・0x1D を引く barter 隣接であることは確認済み `[部分確定]`。"}
  - {target: 0x5480A0, status: hypothesis, text: "- **`iLevelUp01Mult`〜`08Mult` の個別既定値**は未読（`09Mult`/`10Mult` のみ editorID を確認）。`0x5480A0` が引くスロットが `01..10` であることは editorID から `[部分確定]`。"}
  - {target: 0x548030, status: hypothesis, text: "- 手順: GMST スロットの書き手全件（即値 grep）＋ editorID 文字列解決 → 領域の関数分割 → `0x548030` の caller 実引数 → `0x985B70` の素性 → 結果の格納先。"}
  - {target: 0x548030, status: hypothesis, text: "- 帰結: `0x548030` の bool 分岐は **`fSkillUseSpec/Major/MinorMult` を選ぶ SkillUse 式**であり、`#244` の NewFormula 仮説は否定。`app/` は未編集、commit なし（メインが代行）。"}
値表: claims.tsv#42852-42908, targets.tsv

# v774 — `0x548020`〜`0x548200` 派生値計算関数の一族（`0x548030` の bool 分岐＝何の新式か）

- 対象アーティファクト: `/mnt/d/re/Oblivion.exe`、md5 **`cdd2f0c5eff198d4f26b7b5b54ce4930`**（先頭で再確認済み）、ImageBase `0x400000`、PE 32-bit（magic `0x10b`）。
- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`。関数境界・caller 集合は objdump 正。
- 関連裁定: `tmp/re/v754_derived_recalc.md`（`FUN_00548020`=HP 式）、`tmp/re/v773_esm_gmst.md`（ESM/EXE の GMST 実値）。
- 起点チケット: tsumugi `#244`「`0x548030` の bool 分岐＝NewFormula 系候補（GMST `0xB37670/78/80`, `0xB37D90/98`）」。
- 判定語: `[確定(0x…)]` / `[確定(0x…)(negative)]` / `[部分確定]` / `[推測]`。「知り方」（命令で確認 / データで確認 / 推測）は散文のみ。`app/` は読むだけ。
- 註（環境）: 作業中に WSL の `D:` 9p マウント（`/mnt/d`）が切断（`No such device`）したため、以降の objdump 走査・文字列解決は Windows 側 `powershell.exe`（`Select-String` / `Get-Content` / `FileStream`）で行った。抽出した文字列・既定値は下記に原文で再掲する。

---

## 事実

### 1. GMST キャッシュの確認（書き手全件 ＋ editorID）

- `0x548030` が読む 5 スロットの**全出現**（objdump 即値 grep、`0x…` 完全一致）は**各 3 件のみ**で、内訳は **(a) `0x548030` 内の read 1 件 ＋ (b) 登録ルーチンの `mov ecx,0x…`（=thiscall の this= スロット番地）1 件 ＋ (c) getter thunk の `mov ecx,0x…` 1 件**。**`mov DWORD PTR ds:0x…`／`mov [0x…]` 形の直接 store は 1 件も無い** `[確定(0x548037)(negative)]`。

| スロット | editorID（原文） | EXE 既定 | read（`0x548030` 内） | 登録 `mov ecx` | 登録 call | getter thunk |
|---|---|---|---|---|---|---|
| `0xB37670` | `fSkillUseSpecMult` | 0.75 | `0x548037 fld ds:0xB37670` | `0x9EBAAF` | `0x41BAE0` | `0xA1F400` |
| `0xB37678` | `fSkillUseMajorMult` | 0.75 | `0x54804C fld ds:0xB37678` | `0x9EBADF` | `0x41BAE0` | `0xA1F410` |
| `0xB37680` | `fSkillUseMinorMult` | 1.25 | `0x548054 fld ds:0xB37680` | `0x9EBB0F` | `0x41BAE0` | `0xA1F420` |
| `0xB37D90` | `fSkillUseExp` | 1.0（`fld1`） | `0x548070 fld ds:0xB37D90` | `0x9EE176` | `0x41BAE0` | `0xA20240` |
| `0xB37D98` | `fSkillUseFactor` | 1.0（`fld1`） | `0x548062 fmul ds:0xB37D98` | `0x9EE1A6` | `0x41BAE0` | `0xA20250` |

- **これは GMST キャッシュである** `[確定(0x41BAE0)]`。根拠: 登録ルーチン（例 `0x9EBAA0`）は `fld <既定 float>; push; fstp [esp]; push <editorID 文字列番地>; mov ecx,0xB37670; call 0x41BAE0` の形をとり、`0x41BAE0` の本体が `0x41BB10 fstp DWORD PTR [esi]`（`esi=ecx`）で**スロットへ既定値**を、`0x41BB12 mov [esi+0x4],eax` で**editorID 文字列番地**を書く（int 版は `0x419A70` の `0x419AA3 mov [esi],ecx`）。`0x981FB4` は thunk を 1 引数で受ける登録先（戻り 0/−1）。
- **editorID は GMST の名前そのもの**（`0x548030` の分岐は NewFormula 系ではない） `[確定(0x9EBAAF)(negative)]`。`fNewFormulaFatigueMult` 等の名前は EXE 文字列にも ESM にも存在しない（`v773` §3/§陰性対照: ESM バイト 0 件、EXE 未登録）。
- スロットは 8 B 構造 `{値(4B); editorID 文字列番地(4B)}`（`0xB37670`→`0xB37678` が +8、`0xB375A0`→`0xB375B0` が +0x10=2 スロット分）。getter thunk は `mov ecx,スロット; jmp 0x4055E0`。

### 2. 関数表（`0x548020`〜`0x548200`、objdump `int3` 境界）

| 関数 | 範囲（半開） | 主な GMST | 戻り値の素性 | 戻り型 |
|---|---|---|---|---|
| `FUN_00548020` | `0x548020`〜`0x54802E` | `0xB37720` = `fPCBaseHealthMult`(2.0) | **HP**（`v754` で `[Player+0x84]` に到達） | int（`jmp 0x9828C0`） |
| `FUN_00548030` | `0x548030`〜`0x548093` | `fSkillUseSpec/Major/MinorMult` ＋ `fSkillUseExp/Factor` | **skill use（スキル使用 XP）**、後述 §5 | float（末尾 `0x548093 ret`、st0） |
| `FUN_005480A0` | `0x5480A0`〜`0x548123` | `iLevelUp01Mult`〜`iLevelUp10Mult`（`0xB37620`〜`0xB37668`） | **level-up 倍率の index 引き** | int（`[slot]`） |
| `FUN_00548130` | `0x548130`〜`0x5481B0` | `fBarterHaggleBase/Curve/DispMult`（`0xB375C0/D0/98`） | **barter（haggle）の述語** | bool（`al`） |
| `FUN_005481C0` | `0x5481C0`〜`0x54823A` | `fBarterBuyBase/Mult`＋`fBarterDispBase`（`0xB375A0/B0/90`） | **barter 買値** | float（st0） |

- 各関数の範囲根拠: `0x548019..0x54801F` と `0x54802F` と `0x548094..0x54809F` と `0x5481B1..0x5481BF` が `int3` 埋め。`0x5481C0` の関数は `0x548200` を越えて `0x54823A ret` まで続く（**表の末尾関数が領域右端をまたぐ**）。
- `FUN_005480A0` の実体: `0x5480AF..0x5480F6` で 10 スロット番地を `[esp]..[esp+0x24]` に並べ、`0x5480FE cmp ecx,0xA` で上限 10 にクランプし `0x54810B mov ecx,[esp+ecx*4-0x4]; 0x54811E mov eax,[ecx]` で値を返す。スロット名は登録ルーチンから `0xB37620=iLevelUp01Mult` … `0xB37668=iLevelUp10Mult` `[確定(0x9EB967)]`。
- **HP 以外に Magicka / Fatigue の関数はこの領域に無い**。Fatigue 系は領域の**左隣**（後述 §6）に固まっている。
- `FUN_00548020` の read は `0x548024 fmul ds:0xB37720`、末尾 `0x548014 jmp 0x9828C0`。`0x9828C0` は `0x9828D5 cvttsd2si eax,QWORD PTR [esp]`＝**float→int の戻り変換**。

### 3. `0x548030` の実引数（呼び出し元 `0x663CF5`）

- 呼び出し元はただ 1 件 `0x663CF5`（objdump `call 0x548030` = 1 件）`[確定(0x663CF5)]`。所属関数は `0x663C50`〜`0x663D2A`（`0x663C50 mov eax,[esp+4]` 開始、`0x663D2A ret 4` 終端）。
- 呼び出し規約は cdecl（`0x663CF2 push ecx; 0x663CF3 push edx; 0x663CF4 push ebp; call`、callee は `ret`、caller が `0x663D00 add esp,0xC`）。callee 側で `[esp+4]=arg1`、`[esp+8]=arg2`、`[esp+0xC]=arg3`。

| 実引数 | callee | 渡し元 | 素性 |
|---|---|---|---|
| arg1（int, `[esp+4]`） | `0x54805E fild [esp+4]` | `ebp = 0x5F1910(actor, [form+0x2C])`（`0x663C99 call`→`0x663CA0 mov ebp,eax`） | **計算値**（skill use。`0x5F1910` は `0x9828C0` で int 化して返す） |
| arg2（bool, `[esp+8]`） | `0x548030 cmp BYTE [esp+8],0` | `0x663CD0 sete al`（`[class+0x40]`(=`0x6ECC80`) と `[form+0x34]` の一致） | **計算値**（skill が specialization か） |
| arg3（bool, `[esp+0xC]`） | `0x548041 cmp BYTE [esp+0xC],0` | `0x5E3320`→`0x51C090(class, [form+0x2C])`（`0x663CE1 call`） | **計算値**（class の 7 要素 `[class+0x44+i*4]` に skill が含まれるか＝major か） |

- **どちらも GMST 値でも定数でもない** `[確定(0x663CD0)]`。既定経路（`0x663CB8 je 0x663CEA`、`[skillform+0xC]==[0xB37D00]`）は arg2=arg3=0 に落ちる。
- 補足: `0x5E3320` は `0x4D7F80` と仮想 `[vtbl+0x170]` を踏んで `[obj+0x104]`（=`v754` の class ポインタ）を返す。

### 4. `0x985B70` の役割 = pow（冪）

- `0x985B70` は `fyl2x` を使う x87 冪算ヘルパである `[確定(0x985C1A)]`。根拠: `0x985C1A fyl2x`（= `y·log2(x)`）→ `0x985C1C call 0x991B00` → `0x985C26 fchs` 経路、および `0x985B7C stmxcsr` / `0x985B91 fnstcw` の SSE/cw 分岐と `0x991B45` / `0x991AA0` / `0x991BE9` / `0x991B9E`（MSVC `pow` 内部）。**clamp でも丸めでもない**。
- 呼び出され方: `0x54806C fld [esp+4](=t); 0x548070 fld ds:0xB37D90(fSkillUseExp); 0x548076 call 0x985B70` → st0=`t^fSkillUseExp`。`0x51C090` を「clamp」仮説にする根拠は無い。

### 5. `0x548030` の結果の格納先（疲労・マジカではない）

- 呼び出し元が結果を書く命令は `0x663D1D fstp DWORD PTR [edi+eax*4+0x7A4]`（`0x663D19 mov eax,[esp+0x10]` で index を取る）。`edi = ecx`（`0x663C58 mov edi,ecx`＝this=**actor**）、`eax = skillID-0xC`（`0x663C5A lea ecx,[eax-0xC]; 0x663C60 ja` で `[0xC,0x20]`＝**21 skill** に範囲制限）`[確定(0x663D1D)]`。
- よって格納先は **`[actor + (skillID-0xC)*4 + 0x7A4]`**、すなわち **actor のスキル別 float 配列**。`0x548030` の計算は

  `r = pow( (float)arg1 * fSkillUseFactor, fSkillUseExp ) * (arg2 ? fSkillUseSpecMult : 1.0) * (arg3 ? fSkillUseMajorMult : fSkillUseMinorMult)`

  で、`0x663CFE..0x663D15` の `fldz`／`fcomp` 分岐で `r==0` のとき `1.0` を入れる補正がある。
- → **疲労でもマジカでもない** `[確定(0x663D1D)(negative)]`。HP/Fatigue のフィールド（`[Player+0x84]`・`[Player+0x24+0xA]`、`v754`）とは別系統。

### 6. 一族の広がり（前後、参考）

- **左隣（`0x547EB0`〜`0x548014`）= Fatigue 系** `[確定(0x547F24)]`: `0x547F24` は `fFatigueReturnMult`(`0xB37548`)、`0x547F40` は `fFatigueRunMult`(`0xB37558`)×x＋`fFatigueRunBase`(`0xB37550`)、`0x547F60` は `fFatigueJumpMult`(`0xB37568`)×x＋`fFatigueJumpBase`(`0xB37560`)、`0x547F80` は level スケール付き。`0xB37550=0xA5A098 fFatigueRunBase` 等は登録ルーチンから確定。
- **右隣（`0x548240`〜）**: `0x548240`＝barter 売値（`fBarterSellBase/Mult`＝`0xB375A8/B8`）、`0x5482B0`＝bool で `0xB37710`/`0xB37718` を選ぶ式、`0x5482F0`＝`0xB37998/A0/A8` を使う式。`0x5482B0` は `0x548030` と**同型の bool 分岐**だが**別 GMST 対**（この 2 つは §1 の 5 スロットとは別番地）。

---

## 判定

| 問い（受入） | 答え | 根拠 | ラベル |
|---|---|---|---|
| 1. `0xB37670/78/80/90/98` は GMST キャッシュか | **YES**。各スロットは登録ルーチンが editorID で書く `{値; editorID}` 8 B | §1 | `[確定(0x41BAE0)]` |
| 1b. `0x548030` の分岐は NewFormula 系か | **NO**。editorID は `fSkillUseSpec/Major/MinorMult`＋`fSkillUseExp/Factor`。`fNewFormula*` は EXE/ESM とも不在 | §1 | `[確定(0x9EBAAF)(negative)]` |
| 1c. 直接 store 形の書き手は有るか | **無い**。全出現 各 3 件、store 形 0 件 | §1 | `[確定(0x548037)(negative)]` |
| 2. 領域の関数分割と各戻り値の素性 | HP=`0x548020`／skill use=`0x548030`／level-up 倍率=`0x5480A0`／barter haggle=`0x548130`／barter 買値=`0x5481C0` | §2 | `[確定(0x548020)]` |
| 3. `0x548030` の実引数（GMST か定数か） | いずれも**計算値**（skill use、specialization 述語、major 述語）。**GMST 由来でも定数でもない** | §3 | `[確定(0x663CD0)]` |
| 4. `0x985B70` の役割 | **pow**（`fyl2x`） | §4 | `[確定(0x985C1A)]` |
| 5. `0x548030` の格納先は疲労/マジカか | **NO**。`[actor+(skillID-0xC)*4+0x7A4]` の skill 別 float | §5 | `[確定(0x663D1D)(negative)]` |
| 6. `#244` を「NewFormula 分岐の実在」に更新できるか | **できない**。1 は GMST キャッシュだが 5 が skill use のため、NewFormula 仮説は**否定**。`#244` は「`0x548030`＝SkillUse 式」として閉じる | §1・§5 | `[確定(0x548030)]` |

---

## 陰性対照

- **NC-1（即値 grep は実在する直接 store を拾えるか／不在主張の裏取り）**:
  - 正例: `0xB35464` を同じ即値 grep に掛けると `0x548113 mov DWORD PTR ds:0xB35464,ecx`、`0x403BE6 mov DWORD PTR ds:0xB35464,ecx`、`0x4AEBC0 fstp DWORD PTR ds:0xB35464` 等を返す（store 形を検出できる）。
  - 負例（未使用パディング `0xB37554`）: 全 0 件。
  - 判定: **PASS**。→「`0xB37670` 等に store 形が無い」は計測器が効いた上での不在であり、「無い」の根拠として有効。逆にこの NC が無ければ、grep の書式ミスを「store 無し」と誤読しうる。

---

## 未確認

- **`0xB37670` 等への間接書込み**（`mov [reg+offs],…` で `reg` に `0xB376xx` を載せる形）は即値 grep では捕まらない。§1 の「直接 store 0 件」は**即値形のみ**の断定。間接形の存否は未確認（ただし登録ルーチンが `ecx`=スロット番地で `0x41BAE0` に渡す設計から、通常は登録経由）。
- **`FUN_00548030` の呼び出し元関数（`0x663C50`）の正式名**は未確認（`Actor::UpdateSkillUse(skillID)` 相当と推定）。同関数の caller 集合も未確認。
- **`0x548130` / `0x5481C0` の入出力意味**（haggle 成立判定か価格かの細部）は未確認。呼び出し元（`0x5E1187` / `0x5E124D`）が vtable `+0x284` で AV 7・0x1D を引く barter 隣接であることは確認済み `[部分確定]`。
- **`iLevelUp01Mult`〜`08Mult` の個別既定値**は未読（`09Mult`/`10Mult` のみ editorID を確認）。`0x5480A0` が引くスロットが `01..10` であることは editorID から `[部分確定]`。
- `D:` マウント切断のため、以後の追加走査はすべて Windows 側ツールに依存した。抽出値は原文再掲済みだが、`objdump_text.txt` の行番号は環境差でずれうる（本ノートは VA を主キーにする）。

---

## 来歴

- 2026-12-09、`#244` の実体確定を目的に `RE` サブエージェント（v774）が作成。対象 md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` を先頭で再確認。
- 手順: GMST スロットの書き手全件（即値 grep）＋ editorID 文字列解決 → 領域の関数分割 → `0x548030` の caller 実引数 → `0x985B70` の素性 → 結果の格納先。
- 帰結: `0x548030` の bool 分岐は **`fSkillUseSpec/Major/MinorMult` を選ぶ SkillUse 式**であり、`#244` の NewFormula 仮説は否定。`app/` は未編集、commit なし（メインが代行）。
