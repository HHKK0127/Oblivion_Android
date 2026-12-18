id: v670
title: v670 裁定書 — chargen hair リストの構築（適格フィルタ・並び順・0 件縮退・range 供給）
claim: 依頼元: #211（判定表 行1「生添字」／行3「常時描画・0/−1 縮退」の実装に必要な、リストの作り方と UI に渡る max の出所）
status: confirmed
kind: 裁定
targets: 0x52DA89, 0x519d20, 0x51fe80, 0x51ffd0, 0x52DB56, 0x67b1e0, 0xFB2, 0xFB3, 0x401f00, 0x520017, 0x52b550, 0x52b610
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-02
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe` v1.2.0416（7,898,624 B, image base `0x400000`）／`Oblivion.esm`（277,504,985 B, read-only）"}
  - {target: 0x52B520, status: hypothesis, text: "- レイアウト（`0x52B520` の読取と `0x52DA89` の書込の両方から）: **`[race+0x8C]`=先頭 form / `[race+0x90]`=next**（HNAM）、**`[race+0xA8]`=先頭 form / `[race+0xAC]`=next**（ENAM）。ノードは `{form@+0, next@+4}`。"}
  - {target: 0x52DA89, status: hypothesis, text: "- HNAM ローダ = **`0x52DA89`**（`FUN_0052d800` の差分テーブル slot3 経由）、ENAM ローダ = **`0x52DB56`**（slot1）。両者は同型。`[確定(命令)]`"}
  - {target: 0x52DA89, status: hypothesis, text: "HNAM ローダ本体（`0x52DA89`〜`0x52DB51`）`[確定(命令)]`:"}
  - {target: 0052da89, status: hypothesis, text: "0052da89  mov  eax,[edi+0x254]     ; edi = TESFile リーダ。サブレコード長"}
  - {target: 0052da8f, status: hypothesis, text: "0052da8f  test al,3"}
  - {target: 0052da94, status: hypothesis, text: "0052da94  jne  0x52dd4c            ; 下位 2 bit 立 (=圧縮/特殊) は処理しない"}
  - {target: 0052da9a, status: hypothesis, text: "0052da9a  shr  eax,2               ; count = 長/4"}
  - {target: 0052daa0, status: hypothesis, text: "0052daa0  je   0x52dd4c            ; count==0 はスキップ"}
  - {target: 0052dab7, status: hypothesis, text: "0052dab7  call 0x401f00            ; operator new(count*4)  … 確保"}
  - {target: 0052dace, status: hypothesis, text: "0052dace  call 0x450c20            ; 生 formID 配列を temp バッファへ読み取り"}
  - {target: 0052dae2, status: hypothesis, text: "0052dae2  call 0x46bb20            ; formID を master index 補正（in-place, 要素 [esi]）"}
  - {target: 0052db07, status: hypothesis, text: "0052db07  call 0x9832e6            ; formID → form 解決（lookup）"}
  - {target: 0052db16, status: hypothesis, text: "0052db16  call 0x52b550            ; ★ 解決できたら race+0x8C へ append"}
  - {target: 0052db1d, status: hypothesis, text: "0052db1d  ...  push 0xa54a74 ... call 0x4a7a60   ; 解決失敗ログ"}
  - {target: 0052db3c, status: hypothesis, text: "0052db3c  add  esi,4 / sub [ebp-0xc],1 / jne 0x52dae0   ; 次の formID"}
  - {target: 0052db49, status: hypothesis, text: "0052db49  call 0x401f20            ; バッファ解放"}
  - {target: 0x52DB56, status: hypothesis, text: "- ENAM ローダ（`0x52DB56`）は同型で append 先が `0x52b610`（→ `race+0xA8`）、失敗ログは `0xa54a40`。`[確定(命令)]`"}
  - {target: 0x52b550, status: hypothesis, text: "append ヘルパ `0x52b550`（HNAM）/ `0x52b610`（ENAM）`[確定(命令)]`:"}
  - {target: 0052b550, status: hypothesis, text: "0052b550  ... add ecx,0x8c        ; ecx = &race->hnam（list head 構造体）"}
  - {target: 0052b560, status: hypothesis, text: "0052b560  mov esi,[edi+0xc]       ; esi = form->formID"}
  - {target: 0052b567, status: hypothesis, text: "0052b567  mov edx,[eax] ; cmp [edx+0xc],esi ; je 0x52b584   ; 既存 formID は重複除外"}
  - {target: 0052b57a, status: hypothesis, text: "0052b57a  call 0x67b1e0           ; （重複なしのとき）append"}
  - {target: 0x67b1e0, status: hypothesis, text: "実 append **`0x67b1e0`** `[確定(命令)]`:"}
  - {target: 0067b1e0, status: hypothesis, text: "0067b1e0  mov edi,[esp+8]         ; edi = form"}
  - {target: 0067b1f5, status: hypothesis, text: "0067b1f5  mov esi,[eax] ; cmp [esi+4],0 ; jne 0x67b1f5   ; 末尾ノードまで辿る"}
  - {target: 0067b207, status: hypothesis, text: "0067b207  call 0x401f00           ; 8 B ノード確保"}
  - {target: 0067b213, status: hypothesis, text: "0067b213  mov [eax],edi           ; node->form = form"}
  - {target: 0067b215, status: hypothesis, text: "0067b215  mov [eax+4],0"}
  - {target: 0067b21c, status: hypothesis, text: "0067b21c  mov [esi+4],eax         ; ★ 末尾の next に繋ぐ（tail append）"}
  - {target: 005c7ba0, status: hypothesis, text: "弾く場所は **挿入時ではなく、リストを消費して件数・ラベル・index を求める `FUN_005c7ba0` の hair ループ（`0x5C84B0`〜`0x5C86DF`）**。raw リスト自体は §1 のとおり無フィルタ。`[確定(命令)]`"}
  - {target: 0x5c86d6, status: hypothesis, text: "5c84b2  cmp  ebp,ebx / je 0x5c86d6   ; form==0 は次へ"}
  - {target: 0x51fe80, status: hypothesis, text: "5c84ca  mov  ecx,ebp ; call 0x51fe80 ; ★判定1: usable = [hair+0x48]&1"}
  - {target: 0x5c85b8, status: hypothesis, text: "5c84d3  je   0x5c85b8"}
  - {target: 0x18, status: hypothesis, text: "5c84d9  mov  ecx,[esp+0x18] ; push ecx   ; actor"}
  - {target: 0x51ffd0, status: hypothesis, text: "5c84de  mov  ecx,ebp ; call 0x51ffd0 ; ★判定2: 性別適格"}
  - {target: 0x5c85b8, status: hypothesis, text: "5c84e7  je   0x5c85b8"}
  - {target: 0x51fe80, status: hypothesis, text: "5c86b2  mov  ecx,ebp ; call 0x51fe80"}
  - {target: 0x5c86d2, status: hypothesis, text: "5c86b9  je   0x5c86d2"}
  - {target: 0x18, status: hypothesis, text: "5c86c1  push [esp+0x18] / mov ecx,ebp ; call 0x51ffd0"}
  - {target: 0x5c86d2, status: hypothesis, text: "5c86cb  je   0x5c86d2"}
  - {target: 0x14, status: hypothesis, text: "5c86cd  add  dword [esp+0x14],1    ; ★適格カウンタ +1"}
  - {target: 0051fe80, status: hypothesis, text: "- **判定順 = ① `bit0`（usable）→ ② 性別ビット**。`bit0` は `FUN_0051fe80` = `mov al,[ecx+0x48]; and al,1`。`[確定(命令)]`"}
  - {target: 0051ffd0, status: hypothesis, text: "- 性別判定 `FUN_0051ffd0`（`0x51FFD0`〜`0x520023`）`[確定(命令)]`:"}
  - {target: 0xc, status: hypothesis, text: "51ffd4  mov ecx,[esp+0xc]        ; ecx = actor（第1引数）"}
  - {target: 0xe8, status: hypothesis, text: "51ffde  mov eax,[ecx+0xe8]       ; actor->race"}
  - {target: 0x8c, status: hypothesis, text: "51ffe8  add eax,0x8c             ; race->hnam 先頭"}
  - {target: 0x520002, status: hypothesis, text: "51fff0  cmp [eax],esi ; je 0x520002   ; ★hair が actor の race HNAM に属するか線形走査"}
  - {target: 0x519d20, status: hypothesis, text: "520002  call 0x519d20            ; gender(actor) : 0=male / 1=female / -1=unknown"}
  - {target: 0x520017, status: hypothesis, text: "520007  sub eax,0 ; je 0x520017  ; male   → test [hair+0x48],2  (not-male)"}
  - {target: 0x52001f, status: hypothesis, text: "52000c  sub eax,1 ; jne 0x52001f ; その他 → 不適格"}
  - {target: 0x48, status: hypothesis, text: "520011  test [hair+0x48],4        ; female → test bit2 (not-female)"}
  - {target: 0x48, status: hypothesis, text: "520017  test [hair+0x48],2"}
  - {target: 0x52001f, status: hypothesis, text: "52001b  jne 0x52001f             ; bit 立 → 除外"}
  - {target: 0x2, status: hypothesis, text: "- **弾くビット = `bit1(0x2)=not-male`（male のとき）/ `bit2(0x4)=not-female`（female のとき）**。`bit0` は前段で判定済み。`[確定(命令)]`"}
  - {target: 0x519D20, status: hypothesis, text: "- **actor 性別の読み出し元 = `0x519D20`**: `cmp byte [ecx+4],0x23`（型 = NPC_）→ `[ecx+0x28]&1`（0=male / 1=female）、非 NPC_ は `-1`。actor は `[0xB333C4]->vt[0x170]()`（`0x5C7BCF`〜`0x5C7BDD` で取得し `[esp+0x18]` に保存）。`[確定(命令)]`"}
  - {target: 0051ffd0, status: hypothesis, text: "- **`FUN_0051ffd0` は「actor の race HNAM に属すること」も要求する**（`0x51FFF0` の線形走査）。`FUN_005c7ba0` のループは同じリストを辿るので常に成立するが、他の呼出元では実質フィルタになる。`[確定(命令)]`"}
  - {target: 0x8, status: hypothesis, text: "- `bit3(0x8)` は `FUN_0051fe90`（`movzx eax,[ecx+0x48]; shr eax,3; and al,1`）で読まれるが、用途は Hair Color ラベル分岐（`0x5C5E31`/`0x5C61A3`/`0x5CBCB6`）のみで適格判定には使わない。**`bit4` を読む命令は存在しない**（§7）。`[確定(命令)]`"}
  - {target: 0xB38FB8, status: hypothesis, text: "range は Style トグル tile（要素 `sStyle`=`0xB38FB8`、頁 `sHair`=`0xB38F88`）に `SetFloat`（`0x58CEB0`）で供給される。「setToggleRange 呼び出し」の実体。`[確定(命令)]`"}
  - {target: 0xFB2, status: hypothesis, text: "| min（user4=`0xFB2`） | `0x5C87A8` `fldz` → `0x5C87AE` `push 0xfb2` → `0x5C87B5 call 0x58ceb0` | **0.0（常に）** |"}
  - {target: 0xFB3, status: hypothesis, text: "| max（user5=`0xFB3`） | `0x5C8811` `mov edx,[esp+0x14]` / `0x5C8815` `add edx,-1` / `0x5C881C fild` / `0x5C8826 push 0xfb3` → `0x5C882B call 0x58ceb0` | **適格件数 − 1** |"}
  - {target: 0x14, status: hypothesis, text: "- **max の式 = 「適格件数（`bit0` ∧ 性別適格）− 1」**。`[esp+0x14]` は §2 のループで増える適格カウンタ（`0x5C86CD`）。`[actor+0x1C8]` の index も同じカウンタから採る（`0x5C86AC mov [esi+0x870],edx`）ので、index と max は同一母集団。`[確定(命令)]`"}
  - {target: 0x5C8498, status: hypothesis, text: "- **0 件時も縮退値で必ず供給する（skip しない）**。リスト空（`0x5C8498 je 0x5C86E7`）のとき `[esp+0x14]=0`（`0x5C8494 mov [esp+0x14],ebx`, `ebx=0`）なので、`0x5C8811 add edx,-1` で **max = −1**、min は同経路の `0x5C87A8` で **0**。→ **range = `[0, −1]`**。`[確定(命令)]`"}
  - {target: 0x5C86E7, status: hypothesis, text: "- 空リスト分岐 `0x5C86E7` は Hair 要素（`sHair`）の user6（`0xFB4`）に空文字 `[0xB38B80]` を書いてから `0x5C8751`（min/max 設定）へ落ちる。**行を隠す分岐は無い**（v666 §10 を追認）。`[確定(命令)]`"}
  - {target: 0xB38F78, status: hypothesis, text: "- Race トグル（要素 `sRace`=`0xB38F78`、頁 `sMain`=`0xB38F70`）も同一機構: min=`0x5C8316`（`fldz`→`0x5C831C push 0xfb2`）/ max=`0x5C837F` `mov ecx,[esp+0x14]; add ecx,-1`→`0x5C8394 push 0xfb3`。こちらは適格件数 = 後述 §6 の playable race 数。`[確定(命令)]`"}
  - {target: 0x000D43, status: hypothesis, text: "- Redguard `0x000D43`: `formid_sorted=False`（HNAM 内で formID が昇順でない）。"}
  - {target: 0x0191C0, status: hypothesis, text: "- Orc `0x0191C0`: `['OrcBraids','OrcBun','OrcPlaits','OrcHeadband','OrcRomantic','OrcStubs','OrcTopknot','OrcOneBraid','OrcTwoBraids','OrcUpdo']`（`OrcTopknot` の後に `OrcOneBraid` → 非アルファベット）。"}
  - {target: 0x0223C7, status: hypothesis, text: "- Khajiit `0x0223C7`: `['KhajiitCommon','KhajiitBraids','KhajiitDreds','KhajiitFeathers','KhajiitHeadBand','KhajiitJeweled','KhajiitMane','KhajiitEarrings','KhajiitWisps']`（非アルファベット）。"}
  - {target: 0x023FE9, status: hypothesis, text: "- Argonian `0x023FE9`: `['ArgonianFins','ArgonianDecoratedSpikes',...]`（非アルファベット）。"}
  - {target: 0x8C, status: hypothesis, text: "- **リスト（`race+0x8C`/`+0xA8`）は RACE フォームの所有物**で、ESM ロード時のサブレコードローダ（§1）が一度構築する。以後 `race` が破棄されるまで存続する。**メニュー構築ごとに push し直すのではなくキャッシュ**。`[確定(命令)]`"}
  - {target: 005c7ba0, status: hypothesis, text: "- `FUN_005c7ba0` は **リストを再構築しない**。ラベル（user6）・min/max・`[+0x870]`/`[+0x87C]` index を毎回読み直して設定するだけ。呼出元: `[確定(命令)]`"}
  - {target: 005ca010, status: hypothesis, text: "- builder `FUN_005ca010`（`0x5CBC8F`）＝ Hair ページ構築時に 1 回"}
  - {target: 005c9770, status: hypothesis, text: "- 性別変更 `FUN_005c9770`（`0x5C9955`）"}
  - {target: 005c9c70, status: hypothesis, text: "- `FUN_005c9c70`（`0x5C9CC8`）"}
  - {target: 005cda30, status: hypothesis, text: "- race 変更 `FUN_005cda30`（`0x5CDED2`）"}
  - {target: 005c6ea0, status: hypothesis, text: "- **race 変更時にリストは再構築されない**。`FUN_005c6ea0`/`FUN_005c4920` 系が `[actor+0x1C8]`（hair form）を新 race の既定へ差し替え、`FUN_005c7ba0` が**新 race の既存 HNAM を読み直して** index と min/max を再導出する（v666 §2, v669 §5）。`[確定(命令)]`"}
  - {target: 0xA8, status: hypothesis, text: "- リスト = `race+0xA8`（ENAM）。ループは `FUN_005c7ba0` の `0x5C7CE1`〜`0x5C7E32`。`[確定(命令)]`"}
  - {target: 0051ed80, status: hypothesis, text: "- 述語 = `FUN_0051ed80`（`0x51ED80`, 6 B）= `mov al,[eyes+0x30]; and al,1; ret`。**bit0 のみ**。`[確定(命令)]`"}
  - {target: 0x519D20, status: hypothesis, text: "- **性別フィルタが無い**。`0x519D20` を呼ばず、`[+0x28]`/`bit1`/`bit2` を参照しない。ESM `EYES.DATA` も 1 B で値は `0x00`/`0x01` のみ（性別ビット無し）。`[確定(命令)]`／`[確定(ESM)]`"}
  - {target: 0x5C7F53, status: hypothesis, text: "- range: min=0（`0x5C7F53` `fldz`→`0x5C7F59 push 0xfb2`）/ max=適格件数−1（`0x5C7FBC add ebp,-1`→`0x5C7FCD push 0xfb3`）。`[確定(命令)]`"}
  - {target: 0x5C7BF5, status: hypothesis, text: "- **HAIR に無いフォールバック**: ENAM が空（`0x5C7BF5 je 0x5C7E3D`）のとき、グローバル `[0xB33A98]+0x3C` を辿り `[+0x28]` が `\"Characters\\\\Eyes\\\\EyeDefault.dds\"`（`0xA549D8`）の要素を採用。見つからなければ件数 0 → max=−1。`[確定(命令)]`"}
  - {target: 0x48, status: hypothesis, text: "### 7. `[+0x48]` のビット使用（bit4 は否定）"}
  - {target: 0x48, status: hypothesis, text: "`.text` の `and/test byte [reg+0x48], imm8`（mod=01 disp8）を全走査した結果、ビット即値サイトは 3 件のみ `[確定(命令)]`:"}
  - {target: 0x520011, status: hypothesis, text: "| `0x520011` | `test byte [esi+0x48], 0x04` | hair: not-female（`FUN_0051ffd0`） |"}
  - {target: 0x520017, status: hypothesis, text: "| `0x520017` | `test byte [esi+0x48], 0x02` | hair: not-male（`FUN_0051ffd0`） |"}
  - {target: 0x004C8921, status: hypothesis, text: "| `0x004C8921` | `and byte [eax+0x48], 0x04` | 別オブジェクト（hair の適格判定ではない） |"}
  - {target: 0x51FE80, status: hypothesis, text: "- `bit0`（`0x51FE80`）と `bit3`（`0x51FE90`）は `mov al/movzx` ＋ レジスタ内 `and` で、メモリ即値テストではない。"}
  - {target: 0x8C, status: hypothesis, text: "| リストの実体 | RACE フォームの埋込リンクリスト。`[race+0x8C]`=HNAM, `[race+0xA8]`=ENAM（`{form,next}` ノード） | `[確定(命令)]` |"}
  - {target: 0x52DA89, status: hypothesis, text: "| 確保・push 関数 | HNAM=`0x52DA89` / ENAM=`0x52DB56`（`new 0x401f00`→`read 0x450c20`→`fixup 0x46bb20`→`resolve 0x9832e6`→append `0x52b550`/`0x52b610`→`0x67b1e0`） | `[確定(命令)]` |"}
  - {target: 005c7ba0, status: hypothesis, text: "| 挿入時に弾くか | **弾かない**。フィルタは消費側 `FUN_005c7ba0`（`0x5C84B0`〜`0x5C86DF`） | `[確定(命令)]` |"}
  - {target: 0x51fe80, status: hypothesis, text: "| 弾くビットと順序 | **① `bit0`(usable, `0x51fe80`) → ② `bit1`=not-male / `bit2`=not-female**（性別で選択, `0x51ffd0`）。bit3 は別用途、**bit4 は不使用** | `[確定(命令)]` |"}
  - {target: 0x519d20, status: hypothesis, text: "| actor 性別の読み出し元 | `0x519d20(actor)` = `[actor+4]==0x23`(NPC_) なら `[actor+0x28]&1`（0=male/1=female）、非 NPC_ は −1。actor は `[0xB333C4]->vt[0x170]()` | `[確定(命令)]` |"}
  - {target: 0x5C8811, status: hypothesis, text: "| max の式 | **適格件数 − 1**（`0x5C8811 add edx,-1`）。HNAM 生値−1 ではない | `[確定(命令)]`／`[確定(ESM)]` |"}
  - {target: 0x5C86E7, status: hypothesis, text: "| 0 件時の range | **min=0 / max=−1**（`[0,−1]`）。設定を飛ばさない（空分岐 `0x5C86E7`→`0x5C8751`） | `[確定(命令)]` |"}
  - {target: 0x30, status: hypothesis, text: "| EYES の差分 | 型は同一。フィルタが `[+0x30]&1` のみ（性別無し）。ENAM 空時のグローバル `EyeDefault` フォールバックが HAIR に無い | `[確定(命令)]` |"}
  - {target: 0x52DA89, status: hypothesis, text: "- **A. 無フィルタのリスト構築（bit 判定が無い）**: HNAM ローダ `0x52DA89` は `count` 個の formID を無条件に push する。ループ内に `test`/`and` のビット判定は 1 件も無い（§1 の全命令）。同じく ENAM ローダ `0x52DB56` も無条件。→ 「挿入時に弾く」という前提は成立せず、フィルタは消費側である。`[確定(命令)]`"}
  - {target: 005c7ba0, status: hypothesis, text: "- 補足（依頼文の例の訂正）: `FUN_005c7ba0` 内の **race 分岐**（`0x5C80B8`〜`0x5C82B9`）は無フィルタではなく、`0x5C82A5 test byte [ebp+0x70],1`（playable）で 1 ビットだけ絞る。ただし `[+0x48]` の `bit0/1/2` も性別も判定しない点で hair の適格判定とは別物。"}
  - {target: 0x064210, status: hypothesis, text: "- **B. `bit0` は通るが性別ビットで落ちるレコード** `[確定(ESM)]`: **`RedguardCoil 0x064210 DATA=0x03`**（`bit0`=usable 立、`bit1`=not-male 立）。male では `0x520017` の `test [hair+0x48],2` に掛かって除外され、female では適格。→ **`bit0` だけでは適格は決まらない**。対で `DarkElfMohawk 0x06420D DATA=0x05`（usable＋not-female）は male のみ適格。"}
  - {target: 0x0690BB, status: hypothesis, text: "- さらに `bit0` 欠落で性別以前に落ちる例: `DarkElfTopknot 0x0690BB DATA=0x02`（`bit0`=0, `bit1`=1）、`KhajiitWisps 0x0C4821 DATA=0x08`（`bit0`=0, `bit3`=1）、`dremoraHair 0x03832E DATA=0x00`。"}
  - {target: 0x000907, status: hypothesis, text: "- **C. 0 件にならない race の range** `[確定(ESM)]`: **Imperial `0x000907`**（HNAM raw=18）。適格 male=12 → **max=11（range `[0,11]`）**、female=13 → max=12（range `[0,12]`）。raw 18 と適格 12 の差（Blindfold/`0x177861` `bit0`=0、DarkElfTopknot `bit0`=0、DarkElfFringe/HumanFringes/PonytailTwist/RedguardCoil の性別ビット等）が、max が適格件数由来であることを示す。→ **`0/−1` は 0 件時のみ**（VampireRace `0x000019` HNAM=0 / Sheogorath `0x05308E` HNAM=0 / Dremora `0x038010` HNAM=3 だが適格 0 → いずれも `[0,−1]`）。"}
  - {target: 0x67B21C, status: hypothesis, text: "- **D. 並び順が sort でない** `[確定(ESM)]`: Orc の HNAM は `OrcTopknot` の直後に `OrcOneBraid`（非アルファベット）、Redguard は formID 非昇順。tail append（`0x67B21C mov [esi+4],eax`）で入力順を保つので、ソート処理は無い。"}
  - {target: 0x8C, status: hypothesis, text: "- **U-1**: リスト先頭は `{[race+0x8C]=form, [race+0x90]=next}` として race フォームに直置きされ、2 件目以降は `0x67B1E0` が確保した `{form,next}` ノードが繋がる（`race+0x8C`/`+0x90` がそのまま先頭ノード）。この「先頭だけインライン」の設計意図（空判定簡略化か）は未深掘り。挙動には影響しない。`[部分確定]`"}
  - {target: 0x52DA8F, status: hypothesis, text: "- **U-2**: 空サブレコード長の下位 2 bit ガード（`0x52DA8F test al,3`）の語義（圧縮フラグか、他用途か）。`[部分確定]`"}
  - {target: 0x9832E6, status: hypothesis, text: "- **U-3**: `0x9832E6`（formID→form lookup）のキー構築 `0x4471A0` の第2/3引数（`0xb02f9c`/`0xb05434`）の詳細は v666 U-7 のまま未確定。`[部分確定]`"}
値表: claims.tsv#37052-37155, targets.tsv

# v670 裁定書 — chargen hair リストの構築（適格フィルタ・並び順・0 件縮退・range 供給）

- 対象: `Oblivion.exe` v1.2.0416（7,898,624 B, image base `0x400000`）／`Oblivion.esm`（277,504,985 B, read-only）
- 依頼元: #211（判定表 行1「生添字」／行3「常時描画・0/−1 縮退」の実装に必要な、リストの作り方と UI に渡る max の出所）
- 取得手段: **capstone 5.0.9**（PE `.text` 断片逆アセンブル）＋自作 ESM パーサ。GhidraMCP 不使用。
- 来歴凡例: `[Ghidra]`=named_funcs キャッシュ head / `[capstone]`=逆アセンブル実読 / `[ESM]`=ESM 実測 / `[確定(命令)]` `[確定(ESM)]` `[部分確定]` `[未確定]`
- probe（`D:\re\`, すべて `$env:PYTHONUTF8='1'` で EXIT=0）: `v670_probe.py` `v670_probe2.py` `v670_probe3.py` `v670_probe4.py` `v670_probe5.py` `v670_probe6.py` `v670_probe7.py` `v670_esm.py`。出力は同名 `_out.txt`。`%TEMP%` は不使用。
- 先行: `tmp/re/v666_hair_eye_apply_path.md`（述語・0 件時・性別絞り）, `tmp/re/v669_race_dnam.md`（DNAM と index 再導出）, `tmp/re/v635_style_haircolor_ruling.md`（toggle 式・min/max はコード供給）

---

## 事実

### 1. リストの実体と「確保・push」

hair / eyes の「リスト」は **RACE フォームに埋め込まれたリンクリスト**で、ESM の `HNAM`（hair）／`ENAM`（eyes）サブレコードから一度だけ構築される。`[確定(命令)]`

- レイアウト（`0x52B520` の読取と `0x52DA89` の書込の両方から）: **`[race+0x8C]`=先頭 form / `[race+0x90]`=next**（HNAM）、**`[race+0xA8]`=先頭 form / `[race+0xAC]`=next**（ENAM）。ノードは `{form@+0, next@+4}`。
- HNAM ローダ = **`0x52DA89`**（`FUN_0052d800` の差分テーブル slot3 経由）、ENAM ローダ = **`0x52DB56`**（slot1）。両者は同型。`[確定(命令)]`

HNAM ローダ本体（`0x52DA89`〜`0x52DB51`）`[確定(命令)]`:

```
0052da89  mov  eax,[edi+0x254]     ; edi = TESFile リーダ。サブレコード長
0052da8f  test al,3
0052da94  jne  0x52dd4c            ; 下位 2 bit 立 (=圧縮/特殊) は処理しない
0052da9a  shr  eax,2               ; count = 長/4
0052daa0  je   0x52dd4c            ; count==0 はスキップ
0052dab7  call 0x401f00            ; operator new(count*4)  … 確保
0052dace  call 0x450c20            ; 生 formID 配列を temp バッファへ読み取り
0052dae2  call 0x46bb20            ; formID を master index 補正（in-place, 要素 [esi]）
0052db07  call 0x9832e6            ; formID → form 解決（lookup）
0052db16  call 0x52b550            ; ★ 解決できたら race+0x8C へ append
0052db1d  ...  push 0xa54a74 ... call 0x4a7a60   ; 解決失敗ログ
0052db3c  add  esi,4 / sub [ebp-0xc],1 / jne 0x52dae0   ; 次の formID
0052db49  call 0x401f20            ; バッファ解放
```

- **ループの反復範囲 = サブレコード内の全 formID（`count = 長>>2`）**。この時点で **適格判定 / ビット判定は一切無い**（全 form を無条件に push）。`[確定(命令)]`
- ENAM ローダ（`0x52DB56`）は同型で append 先が `0x52b610`（→ `race+0xA8`）、失敗ログは `0xa54a40`。`[確定(命令)]`

append ヘルパ `0x52b550`（HNAM）/ `0x52b610`（ENAM）`[確定(命令)]`:

```
0052b550  ... add ecx,0x8c        ; ecx = &race->hnam（list head 構造体）
0052b560  mov esi,[edi+0xc]       ; esi = form->formID
0052b567  mov edx,[eax] ; cmp [edx+0xc],esi ; je 0x52b584   ; 既存 formID は重複除外
0052b57a  call 0x67b1e0           ; （重複なしのとき）append
```

実 append **`0x67b1e0`** `[確定(命令)]`:

```
0067b1e0  mov edi,[esp+8]         ; edi = form
0067b1f5  mov esi,[eax] ; cmp [esi+4],0 ; jne 0x67b1f5   ; 末尾ノードまで辿る
0067b207  call 0x401f00           ; 8 B ノード確保
0067b213  mov [eax],edi           ; node->form = form
0067b215  mov [eax+4],0
0067b21c  mov [esi+4],eax         ; ★ 末尾の next に繋ぐ（tail append）
```

→ **push は末尾追加**。入力順（＝HNAM サブレコード記載順）がそのままリスト順になる。`[確定(命令)]`

### 2. 適格フィルタ（弾くビットと順序）— 消費側で適用

弾く場所は **挿入時ではなく、リストを消費して件数・ラベル・index を求める `FUN_005c7ba0` の hair ループ（`0x5C84B0`〜`0x5C86DF`）**。raw リスト自体は §1 のとおり無フィルタ。`[確定(命令)]`

```
5c84b0  mov  ebp,[eax]            ; ebp = node->form
5c84b2  cmp  ebp,ebx / je 0x5c86d6   ; form==0 は次へ
5c84ca  mov  ecx,ebp ; call 0x51fe80 ; ★判定1: usable = [hair+0x48]&1
5c84d3  je   0x5c85b8
5c84d9  mov  ecx,[esp+0x18] ; push ecx   ; actor
5c84de  mov  ecx,ebp ; call 0x51ffd0 ; ★判定2: 性別適格
5c84e7  je   0x5c85b8
...
5c86b2  mov  ecx,ebp ; call 0x51fe80
5c86b9  je   0x5c86d2
5c86c1  push [esp+0x18] / mov ecx,ebp ; call 0x51ffd0
5c86cb  je   0x5c86d2
5c86cd  add  dword [esp+0x14],1    ; ★適格カウンタ +1
```

- **判定順 = ① `bit0`（usable）→ ② 性別ビット**。`bit0` は `FUN_0051fe80` = `mov al,[ecx+0x48]; and al,1`。`[確定(命令)]`
- 性別判定 `FUN_0051ffd0`（`0x51FFD0`〜`0x520023`）`[確定(命令)]`:

```
51ffd0  mov esi,ecx              ; esi = hair node
51ffd4  mov ecx,[esp+0xc]        ; ecx = actor（第1引数）
51ffde  mov eax,[ecx+0xe8]       ; actor->race
51ffe8  add eax,0x8c             ; race->hnam 先頭
51fff0  cmp [eax],esi ; je 0x520002   ; ★hair が actor の race HNAM に属するか線形走査
51fff2  ...
520002  call 0x519d20            ; gender(actor) : 0=male / 1=female / -1=unknown
520007  sub eax,0 ; je 0x520017  ; male   → test [hair+0x48],2  (not-male)
52000c  sub eax,1 ; jne 0x52001f ; その他 → 不適格
520011  test [hair+0x48],4        ; female → test bit2 (not-female)
520017  test [hair+0x48],2
52001b  jne 0x52001f             ; bit 立 → 除外
52001d  mov bl,1                 ; 適格
```

- **弾くビット = `bit1(0x2)=not-male`（male のとき）/ `bit2(0x4)=not-female`（female のとき）**。`bit0` は前段で判定済み。`[確定(命令)]`
- **actor 性別の読み出し元 = `0x519D20`**: `cmp byte [ecx+4],0x23`（型 = NPC_）→ `[ecx+0x28]&1`（0=male / 1=female）、非 NPC_ は `-1`。actor は `[0xB333C4]->vt[0x170]()`（`0x5C7BCF`〜`0x5C7BDD` で取得し `[esp+0x18]` に保存）。`[確定(命令)]`
- **`FUN_0051ffd0` は「actor の race HNAM に属すること」も要求する**（`0x51FFF0` の線形走査）。`FUN_005c7ba0` のループは同じリストを辿るので常に成立するが、他の呼出元では実質フィルタになる。`[確定(命令)]`
- `bit3(0x8)` は `FUN_0051fe90`（`movzx eax,[ecx+0x48]; shr eax,3; and al,1`）で読まれるが、用途は Hair Color ラベル分岐（`0x5C5E31`/`0x5C61A3`/`0x5CBCB6`）のみで適格判定には使わない。**`bit4` を読む命令は存在しない**（§7）。`[確定(命令)]`

### 3. range 供給（min/max）と 0 件縮退

range は Style トグル tile（要素 `sStyle`=`0xB38FB8`、頁 `sHair`=`0xB38F88`）に `SetFloat`（`0x58CEB0`）で供給される。「setToggleRange 呼び出し」の実体。`[確定(命令)]`

| 項目 | アドレス | 値 |
|---|---|---|
| min（user4=`0xFB2`） | `0x5C87A8` `fldz` → `0x5C87AE` `push 0xfb2` → `0x5C87B5 call 0x58ceb0` | **0.0（常に）** |
| max（user5=`0xFB3`） | `0x5C8811` `mov edx,[esp+0x14]` / `0x5C8815` `add edx,-1` / `0x5C881C fild` / `0x5C8826 push 0xfb3` → `0x5C882B call 0x58ceb0` | **適格件数 − 1** |

- **max の式 = 「適格件数（`bit0` ∧ 性別適格）− 1」**。`[esp+0x14]` は §2 のループで増える適格カウンタ（`0x5C86CD`）。`[actor+0x1C8]` の index も同じカウンタから採る（`0x5C86AC mov [esi+0x870],edx`）ので、index と max は同一母集団。`[確定(命令)]`
- **HNAM 生値−1 ではない**。raw 件数（例: Imperial male の raw 18 に対し適格 12）ではなく、フィルタ後の適格件数が入る。`[確定(ESM)]`
- **0 件時も縮退値で必ず供給する（skip しない）**。リスト空（`0x5C8498 je 0x5C86E7`）のとき `[esp+0x14]=0`（`0x5C8494 mov [esp+0x14],ebx`, `ebx=0`）なので、`0x5C8811 add edx,-1` で **max = −1**、min は同経路の `0x5C87A8` で **0**。→ **range = `[0, −1]`**。`[確定(命令)]`
- 空リスト分岐 `0x5C86E7` は Hair 要素（`sHair`）の user6（`0xFB4`）に空文字 `[0xB38B80]` を書いてから `0x5C8751`（min/max 設定）へ落ちる。**行を隠す分岐は無い**（v666 §10 を追認）。`[確定(命令)]`
- Race トグル（要素 `sRace`=`0xB38F78`、頁 `sMain`=`0xB38F70`）も同一機構: min=`0x5C8316`（`fldz`→`0x5C831C push 0xfb2`）/ max=`0x5C837F` `mov ecx,[esp+0x14]; add ecx,-1`→`0x5C8394 push 0xfb3`。こちらは適格件数 = 後述 §6 の playable race 数。`[確定(命令)]`

### 4. 並び順

- **ESM の HNAM サブレコード記載順**（＝push された順＝リスト辿り順）。コードは **sort しない**（tail append のみ、§1）。`[確定(命令)]`／`[確定(ESM)]`
- formID 昇順でもアルファベット順でもない。`[ESM]` 実測:
  - Redguard `0x000D43`: `formid_sorted=False`（HNAM 内で formID が昇順でない）。
  - Orc `0x0191C0`: `['OrcBraids','OrcBun','OrcPlaits','OrcHeadband','OrcRomantic','OrcStubs','OrcTopknot','OrcOneBraid','OrcTwoBraids','OrcUpdo']`（`OrcTopknot` の後に `OrcOneBraid` → 非アルファベット）。
  - Khajiit `0x0223C7`: `['KhajiitCommon','KhajiitBraids','KhajiitDreds','KhajiitFeathers','KhajiitHeadBand','KhajiitJeweled','KhajiitMane','KhajiitEarrings','KhajiitWisps']`（非アルファベット）。
  - Argonian `0x023FE9`: `['ArgonianFins','ArgonianDecoratedSpikes',...]`（非アルファベット）。
  - （vanilla の多くは結果的に EDID 昇順だが、コードの性質ではなくデータ側の並び。）
- 適格 index は「HNAM 順に走査し、適格な要素だけを 0 起点で数えた位置」`[確定(命令)]`（Imperial の実測は 陰性対照 C）

### 5. 寿命（作り直し / キャッシュ）

- **リスト（`race+0x8C`/`+0xA8`）は RACE フォームの所有物**で、ESM ロード時のサブレコードローダ（§1）が一度構築する。以後 `race` が破棄されるまで存続する。**メニュー構築ごとに push し直すのではなくキャッシュ**。`[確定(命令)]`
- `FUN_005c7ba0` は **リストを再構築しない**。ラベル（user6）・min/max・`[+0x870]`/`[+0x87C]` index を毎回読み直して設定するだけ。呼出元: `[確定(命令)]`
  - builder `FUN_005ca010`（`0x5CBC8F`）＝ Hair ページ構築時に 1 回
  - 性別変更 `FUN_005c9770`（`0x5C9955`）
  - `FUN_005c9c70`（`0x5C9CC8`）
  - race 変更 `FUN_005cda30`（`0x5CDED2`）
- **race 変更時にリストは再構築されない**。`FUN_005c6ea0`/`FUN_005c4920` 系が `[actor+0x1C8]`（hair form）を新 race の既定へ差し替え、`FUN_005c7ba0` が**新 race の既存 HNAM を読み直して** index と min/max を再導出する（v666 §2, v669 §5）。`[確定(命令)]`

### 6. EYES 側の差分

- リスト = `race+0xA8`（ENAM）。ループは `FUN_005c7ba0` の `0x5C7CE1`〜`0x5C7E32`。`[確定(命令)]`
- 述語 = `FUN_0051ed80`（`0x51ED80`, 6 B）= `mov al,[eyes+0x30]; and al,1; ret`。**bit0 のみ**。`[確定(命令)]`
- **性別フィルタが無い**。`0x519D20` を呼ばず、`[+0x28]`/`bit1`/`bit2` を参照しない。ESM `EYES.DATA` も 1 B で値は `0x00`/`0x01` のみ（性別ビット無し）。`[確定(命令)]`／`[確定(ESM)]`
- range: min=0（`0x5C7F53` `fldz`→`0x5C7F59 push 0xfb2`）/ max=適格件数−1（`0x5C7FBC add ebp,-1`→`0x5C7FCD push 0xfb3`）。`[確定(命令)]`
- **HAIR に無いフォールバック**: ENAM が空（`0x5C7BF5 je 0x5C7E3D`）のとき、グローバル `[0xB33A98]+0x3C` を辿り `[+0x28]` が `"Characters\\Eyes\\EyeDefault.dds"`（`0xA549D8`）の要素を採用。見つからなければ件数 0 → max=−1。`[確定(命令)]`
- → 構築の型（raw リストは無フィルタで確保・push、消費時にフィルタ、min=0/max=適格件数−1、0 件は 0/−1）は **HAIR と同一**。差分は「フィルタが `bit0` のみで性別無し」「グローバル eye フォールバックがある」の 2 点。`[確定(命令)]`

### 7. `[+0x48]` のビット使用（bit4 は否定）

`.text` の `and/test byte [reg+0x48], imm8`（mod=01 disp8）を全走査した結果、ビット即値サイトは 3 件のみ `[確定(命令)]`:

| アドレス | 命令 | 用途 |
|---|---|---|
| `0x520011` | `test byte [esi+0x48], 0x04` | hair: not-female（`FUN_0051ffd0`） |
| `0x520017` | `test byte [esi+0x48], 0x02` | hair: not-male（`FUN_0051ffd0`） |
| `0x004C8921` | `and byte [eax+0x48], 0x04` | 別オブジェクト（hair の適格判定ではない） |

- `bit0`（`0x51FE80`）と `bit3`（`0x51FE90`）は `mov al/movzx` ＋ レジスタ内 `and` で、メモリ即値テストではない。
- **`bit4` を読む命令は hair/eyes 経路に 0 件**。依頼の候補 `bit0/1/2/4` のうち **`bit4` は適格判定に使われない**。`[確定(命令)]`

---

## 判定

| 決定 | 答え | ラベル |
|---|---|---|
| リストの実体 | RACE フォームの埋込リンクリスト。`[race+0x8C]`=HNAM, `[race+0xA8]`=ENAM（`{form,next}` ノード） | `[確定(命令)]` |
| 確保・push 関数 | HNAM=`0x52DA89` / ENAM=`0x52DB56`（`new 0x401f00`→`read 0x450c20`→`fixup 0x46bb20`→`resolve 0x9832e6`→append `0x52b550`/`0x52b610`→`0x67b1e0`） | `[確定(命令)]` |
| ループ反復範囲 | サブレコード全 formID（`count = 長>>2`）。挿入時フィルタ無し | `[確定(命令)]` |
| 挿入時に弾くか | **弾かない**。フィルタは消費側 `FUN_005c7ba0`（`0x5C84B0`〜`0x5C86DF`） | `[確定(命令)]` |
| 弾くビットと順序 | **① `bit0`(usable, `0x51fe80`) → ② `bit1`=not-male / `bit2`=not-female**（性別で選択, `0x51ffd0`）。bit3 は別用途、**bit4 は不使用** | `[確定(命令)]` |
| actor 性別の読み出し元 | `0x519d20(actor)` = `[actor+4]==0x23`(NPC_) なら `[actor+0x28]&1`（0=male/1=female）、非 NPC_ は −1。actor は `[0xB333C4]->vt[0x170]()` | `[確定(命令)]` |
| max の式 | **適格件数 − 1**（`0x5C8811 add edx,-1`）。HNAM 生値−1 ではない | `[確定(命令)]`／`[確定(ESM)]` |
| 0 件時の range | **min=0 / max=−1**（`[0,−1]`）。設定を飛ばさない（空分岐 `0x5C86E7`→`0x5C8751`） | `[確定(命令)]` |
| リストの並び順 | **ESM HNAM サブレコード記載順**（tail append、コードは sort しない）。formID 順でもアルファベット順でもない | `[確定(命令)]`／`[確定(ESM)]` |
| リストの寿命 | RACE フォーム所有の**キャッシュ**（ESM ロード時 1 回構築）。`FUN_005c7ba0` は再構築せず読み直しのみ | `[確定(命令)]` |
| race 変更時の再構築 | **しない**。既存 HNAM を読み直して index/min/max を再導出 | `[確定(命令)]` |
| EYES の差分 | 型は同一。フィルタが `[+0x30]&1` のみ（性別無し）。ENAM 空時のグローバル `EyeDefault` フォールバックが HAIR に無い | `[確定(命令)]` |

---

## 陰性対照

- **A. 無フィルタのリスト構築（bit 判定が無い）**: HNAM ローダ `0x52DA89` は `count` 個の formID を無条件に push する。ループ内に `test`/`and` のビット判定は 1 件も無い（§1 の全命令）。同じく ENAM ローダ `0x52DB56` も無条件。→ 「挿入時に弾く」という前提は成立せず、フィルタは消費側である。`[確定(命令)]`
  - 補足（依頼文の例の訂正）: `FUN_005c7ba0` 内の **race 分岐**（`0x5C80B8`〜`0x5C82B9`）は無フィルタではなく、`0x5C82A5 test byte [ebp+0x70],1`（playable）で 1 ビットだけ絞る。ただし `[+0x48]` の `bit0/1/2` も性別も判定しない点で hair の適格判定とは別物。
- **B. `bit0` は通るが性別ビットで落ちるレコード** `[確定(ESM)]`: **`RedguardCoil 0x064210 DATA=0x03`**（`bit0`=usable 立、`bit1`=not-male 立）。male では `0x520017` の `test [hair+0x48],2` に掛かって除外され、female では適格。→ **`bit0` だけでは適格は決まらない**。対で `DarkElfMohawk 0x06420D DATA=0x05`（usable＋not-female）は male のみ適格。
  - さらに `bit0` 欠落で性別以前に落ちる例: `DarkElfTopknot 0x0690BB DATA=0x02`（`bit0`=0, `bit1`=1）、`KhajiitWisps 0x0C4821 DATA=0x08`（`bit0`=0, `bit3`=1）、`dremoraHair 0x03832E DATA=0x00`。
- **C. 0 件にならない race の range** `[確定(ESM)]`: **Imperial `0x000907`**（HNAM raw=18）。適格 male=12 → **max=11（range `[0,11]`）**、female=13 → max=12（range `[0,12]`）。raw 18 と適格 12 の差（Blindfold/`0x177861` `bit0`=0、DarkElfTopknot `bit0`=0、DarkElfFringe/HumanFringes/PonytailTwist/RedguardCoil の性別ビット等）が、max が適格件数由来であることを示す。→ **`0/−1` は 0 件時のみ**（VampireRace `0x000019` HNAM=0 / Sheogorath `0x05308E` HNAM=0 / Dremora `0x038010` HNAM=3 だが適格 0 → いずれも `[0,−1]`）。
- **D. 並び順が sort でない** `[確定(ESM)]`: Orc の HNAM は `OrcTopknot` の直後に `OrcOneBraid`（非アルファベット）、Redguard は formID 非昇順。tail append（`0x67B21C mov [esi+4],eax`）で入力順を保つので、ソート処理は無い。

---

## 未確定

- **U-1**: リスト先頭は `{[race+0x8C]=form, [race+0x90]=next}` として race フォームに直置きされ、2 件目以降は `0x67B1E0` が確保した `{form,next}` ノードが繋がる（`race+0x8C`/`+0x90` がそのまま先頭ノード）。この「先頭だけインライン」の設計意図（空判定簡略化か）は未深掘り。挙動には影響しない。`[部分確定]`
- **U-2**: 空サブレコード長の下位 2 bit ガード（`0x52DA8F test al,3`）の語義（圧縮フラグか、他用途か）。`[部分確定]`
- **U-3**: `0x9832E6`（formID→form lookup）のキー構築 `0x4471A0` の第2/3引数（`0xb02f9c`/`0xb05434`）の詳細は v666 U-7 のまま未確定。`[部分確定]`

---

## port（#211）への含意

- リストは ESM ロード時に `RACE.HNAM`（hair）/ `RACE.ENAM`（eyes）から **無フィルタで** 構築し、**ESM 記載順**を保持する。
- Style トグルの母集団・順序: 当該 race の HNAM を順に走査し、`bit0`(usable) ∧ 性別適格（male: `!bit1`、female: `!bit2`）の要素だけを 0 起点で数える。index も max もこの母集団。
- range: min=0、**max = 適格件数 − 1**。**0 件でも min=0/max=−1 を必ず供給**（行は隠さない）。
- Eyes は同じだが性別で絞らず（`EYES.DATA & 1` のみ）、ENAM 空時は `EyeDefault` フォールバック。
