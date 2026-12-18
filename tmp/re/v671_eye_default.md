id: v671
title: v671 — ENAM 空時の EyeDefault フォールバック（出所と条件）
claim: 実体: **EYES レコード eyeDefault（formid 0x00027308, FULL Blue, ICON Characters\Eyes\EyeDefault.dds, DATA 0x01）**。GameSetting ではない（sEyeDefault 等は EXE/ESM に不在）。判定: 確定（デ
status: confirmed
kind: 確定
targets: 0x870, 0xb33a98, 0x1c8, 0x27308, 0xA549D8, 0x5c5200, 0x5c522e, 0x87c, 0x5C3E90, 0x5c3ebd, 0x5c5239, 0x5C86E7
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-03
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（image base `0x400000`）"}
  - {target: 0xA549D8, status: hypothesis, text: "- EXE `.rdata` の比較リテラルは `0xA549D8` = `\"Characters\\Eyes\\EyeDefault.dds\"`（30 バイト、`bytes_at(0xA549D8,64)`）。"}
  - {target: 0x1d9cc, status: hypothesis, text: "- `Oblivion.esm` に `\"EyeDefault\"` は 1 箇所（file off `0x1d9cc`）。そこは **EYES レコード**の EDID 値だった（`esm[0x1d9b2:...]`）:"}
  - {target: 0x48, status: hypothesis, text: "rec=b'EYES' size=0x48 flags=0x0 formid=0x00027308"}
  - {target: 0x1d9b2, status: hypothesis, text: "| record type | `EYES` | ESM @`0x1d9b2` |"}
  - {target: 0x00027308, status: hypothesis, text: "| formid | `0x00027308` | ESM @`0x1d9bc` |"}
  - {target: 0x1d9cc, status: hypothesis, text: "| EDID | `eyeDefault` | ESM @`0x1d9cc` |"}
  - {target: 0x01, status: hypothesis, text: "| DATA | `0x01`（1 バイト） | ESM |"}
  - {target: 0xA549D8, status: hypothesis, text: "比較リテラル `0xA549D8` は EXE 内で **2 命令**からのみ即値参照される（`\\xd8\\x49\\xa5\\x00` の全走査）:"}
  - {target: 005c7ba0, status: hypothesis, text: "| A | `FUN_005c7ba0` | `0x5C7E63` push `0xa549d8` | `0x5C7E69` call `0x98262d` | `[node+0x28]`（`0x5C7E57` `mov eax,[ebp+0x28]`） |"}
  - {target: 0052cd50, status: hypothesis, text: "| B | `FUN_0052cd50` | `0x52D0A2` push `0xa549d8` | `0x52D0A8` call `0x98262d` | `[node+0x28]`（`0x52D096` `mov eax,[edi+0x28]`） |"}
  - {target: 0x98262d, status: hypothesis, text: "`strcmp` 本体は `0x98262d`（呼び出し元 195 個のうち `0xA549D8` を積むのは上記 2 箇所のみ）。"}
  - {target: 0xA8, status: hypothesis, text: "### 3. 発動条件 = レースの EYES リスト `[race+0xA8]` が **空** のときだけ（命令で確認）"}
  - {target: 005c7ba0, status: hypothesis, text: "`FUN_005c7ba0`（site A、0x5C7BA0 先頭）:"}
  - {target: 005c7be3, status: hypothesis, text: "005c7be3  8b80e8000000   mov eax, dword ptr [eax + 0xe8]   ; actor -> race"}
  - {target: 005c7be9, status: hypothesis, text: "005c7be9  05a8000000     add eax, 0xa8                     ; race+0xA8 = EYES リスト"}
  - {target: 005c7bf5, status: hypothesis, text: "005c7bf5  3bc3           cmp eax, ebx"}
  - {target: 005c7bff, status: hypothesis, text: "005c7bff  899e7c080000   mov dword ptr [esi + 0x87c], ebx  ; 既定 0"}
  - {target: 005c7c05, status: hypothesis, text: "005c7c05  0f8432020000   je 0x5c7e3d"}
  - {target: 005c7c0b, status: hypothesis, text: "005c7c0b  395804         cmp dword ptr [eax + 4], ebx"}
  - {target: 005c7c0e, status: hypothesis, text: "005c7c0e  7508           jne 0x5c7c18"}
  - {target: 005c7c10, status: hypothesis, text: "005c7c10  3918           cmp dword ptr [eax], ebx"}
  - {target: 005c7c12, status: hypothesis, text: "005c7c12  0f8425020000   je 0x5c7e3d            ; リストが空 -> フォールバック"}
  - {target: 0052d062, status: hypothesis, text: "0052d062  837b6c00       cmp dword ptr [ebx + 0x6c], 0   ; EYES フィールド未設定?"}
  - {target: 0052d066, status: hypothesis, text: "0052d066  7558           jne 0x52d0c0"}
  - {target: 0052d068, status: hypothesis, text: "0052d068  8d81a8000000   lea eax, [ecx + 0xa8]           ; race+0xA8 = EYES リスト"}
  - {target: 0052d072, status: hypothesis, text: "0052d072  83780400       cmp dword ptr [eax + 4], 0"}
  - {target: 0052d076, status: hypothesis, text: "0052d076  7505           jne 0x52d07d"}
  - {target: 0052d078, status: hypothesis, text: "0052d078  833800         cmp dword ptr [eax], 0"}
  - {target: 0052d07b, status: hypothesis, text: "0052d07b  7407           je 0x52d084            ; 空 -> フォールバック"}
  - {target: 0052d07d, status: hypothesis, text: "0052d07d  8b08           mov ecx, dword ptr [eax]        ; 非空 -> 先頭ノードを採用"}
  - {target: 0052d07f, status: hypothesis, text: "0052d07f  894b6c         mov dword ptr [ebx + 0x6c], ecx"}
  - {target: 0x5C7E3D, status: hypothesis, text: "フォールバック本体（site B、`0x5C7E3D` と `0x52D084` は同型）:"}
  - {target: 0052d084, status: hypothesis, text: "0052d084  8b35983ab300   mov esi, dword ptr [0xb33a98]"}
  - {target: 0052d08a, status: hypothesis, text: "0052d08a  83c63c         add esi, 0x3c                     ; グローバルリスト +0x3C"}
  - {target: 0052d090, status: hypothesis, text: "0052d090  8b3e           mov edi, dword ptr [esi]          ; 先頭ノード"}
  - {target: 0052d096, status: hypothesis, text: "0052d096  8b4728         mov eax, dword ptr [edi + 0x28]   ; ノード ICON"}
  - {target: 0052d0a2, status: hypothesis, text: "0052d0a2  68d849a500     push 0xa549d8"}
  - {target: 0052d0a7, status: hypothesis, text: "0052d0a7  50             push eax"}
  - {target: 0052d0a8, status: hypothesis, text: "0052d0a8  e880554500     call 0x98262d                     ; strcmp(ICON, \"Characters\\Eyes\\EyeDefault.dds\")"}
  - {target: 0052d0b2, status: hypothesis, text: "0052d0b2  7409           je 0x52d0bd"}
  - {target: 0052d0b4, status: hypothesis, text: "0052d0b4  8b7604         mov esi, dword ptr [esi + 4]      ; 次ノード"}
  - {target: 0052d0bd, status: hypothesis, text: "0052d0bd  897b6c         mov dword ptr [ebx + 0x6c], edi   ; 一致ノードを採用"}
  - {target: 0xB33A98, status: hypothesis, text: "- `0xB33A98` は `.data` の実行時初期化グローバル（file 値 `0x99cc99` は有効ポインタでない → 起動時設定）。唯一の書込は `FUN_00441970` の `0x441B8A` `mov dword ptr [0xB33A98], eax`（`push 0xce0` で確保した 0xCE0 バイトのオブジェクトの ctor `0x446d80` の戻り値）。"}
  - {target: 0x3C, status: hypothesis, text: "- `+0x3C` は EYES ノードのリスト、`+0x44` は別リスト（同型ループが `0x5C80B8` `add eax, 0x44` に存在）。"}
  - {target: 0x6c, status: hypothesis, text: "- 数値 index ではない。**ICON 文字列一致**で `eyeDefault` ノードを探し、その**ノードポインタ**を採用する（site B: `[obj+0x6c]` に格納。site A: `[node+0x1c]`=FULL 名をラベルに表示）。"}
  - {target: 0x8C, status: hypothesis, text: "- HAIR リストは `[race+0x8C]`（EYES が `[race+0xA8]`）。空のときの分岐に **既定探索が無い**:"}
  - {target: 005c7ba0, status: hypothesis, text: "- `FUN_005c7ba0`: 空 → `0x5C86E7`（`0x5C8498`/`0x5C84A5` の `je 0x5c86e7`）。この先は UI 行を組むだけで `strcmp`/`0xA549D8` を含まない（probe6: `[0x5c86e7,0x5c8751)` に strcmp 無し）。"}
  - {target: 0052cd50, status: hypothesis, text: "- `FUN_0052cd50`: 空 → `0x52D052`〜`0x52D05B` で `[obj+0x60]` を設定せず通過。"}
  - {target: 0x00027308, status: hypothesis, text: "- **`ENAM` は `eyeDefault` の formid `0x00027308` を含む**（Nord/Breton/WoodElf/HighElf/Redguard/Imperial の `ENAM = [0x27306, 0x27308, 0x27309, 0x5fa43]`）。→ `[race+0xA8]` は ENAM 由来の EYES リストで確定。"}
  - {target: 0x8C, status: hypothesis, text: "- `HNAM` は HAIR の formid リスト（Nord `HNAM` = 18 エントリ等）。→ `[race+0x8C]` は HNAM 由来の HAIR リスト。"}
  - {target: 0x00027308, status: hypothesis, text: "- 実体: **EYES レコード `eyeDefault`（formid `0x00027308`, FULL `Blue`, ICON `Characters\\Eyes\\EyeDefault.dds`, DATA `0x01`）**。GameSetting ではない（`sEyeDefault` 等は EXE/ESM に不在）。判定: 確定（データで確認）。"}
  - {target: 0x5C7E63, status: hypothesis, text: "- 参照命令: `0x5C7E63`/`0x5C7E69`（`FUN_005c7ba0`）と `0x52D0A2`/`0x52D0A8`（`FUN_0052cd50`）の 2 箇所のみ。判定: 確定（命令で確認）。"}
  - {target: 0xA8, status: hypothesis, text: "- 発動条件: **レースの EYES リスト `[race+0xA8]` が空**。「全件不適格」では発動しない（site A は非空だが適格 0 件なら `0x5C7EFC` へ、site B は先頭ノードをそのまま採用）。site B はさらに `[obj+0x6c]==0` が前提。判定: 確定（命令で確認）。"}
  - {target: 0xB33A98, status: hypothesis, text: "- 効かない場合: グローバルリストが空（`0xB33A98+0x3C` の先頭が null）、または一致ノードが無いときは代入されない（site B の `[obj+0x6c]` は元の値のまま、未設定なら 0）。判定: 確定（命令で確認）。"}
  - {target: 005c7ba0, status: hypothesis, text: "- **ENAM に適格が 1 件以上ある race でフォールバックが発動しない**: `FUN_005c7ba0` で `[race+0xA8]` が非空なら `0x5C7C0B`/`0x5C7C10` の空判定が成立せず、`0x5C7C18` のループへ入る。`0x5C7E3D`（フォールバック）へは到達しない。→ 期待どおり。判定: PASS（命令で確認）。"}
  - {target: 0051ed80, status: hypothesis, text: "- **空だが全件不適格**: site A では適格フィルタ `FUN_0051ed80`（`[eyes+0x30]&1`）が全件不一致でも `ebp==0` のまま `0x5C7EFC` へ抜け、フォールバックしない。→ 「空のときだけ発動」を切り分け。判定: PASS（命令で確認）。"}
  - {target: 0x8C, status: hypothesis, text: "- **HAIR 非対称**: 同じ空判定を HAIR 側（`[race+0x8C]`）で行っても `strcmp`/既定リテラルに到達しない（probe6 で `[0x5c86e7,0x5c8751)` に strcmp 無し）。→ EYES 固有であることを確認。判定: PASS（命令で確認）。"}
  - {target: 0x27306, status: hypothesis, text: "- **実データの両例**（データで確認）: Nord の `ENAM = [0x27306, 0x27308, 0x27309, 0x5fa43]`（`0x27308` = `eyeDefault`）でリスト非空 → フォールバック不発。Sheogorath の `ENAM` は len 0（空）→ フォールバック発動条件に合致。判定: PASS。"}
  - {target: 0xA8, status: hypothesis, text: "- **具体 race 例**: `Sheogorath` は `ENAM` が空（len 0）→ `[race+0xA8]` 空 → フォールバック発動側。`Nord` は `ENAM = [0x27306, 0x27308, 0x27309, 0x5fa43]`（`0x27308` = `eyeDefault`）で非空 → フォールバックしない。判定: PASS（データで確認）。"}
  - {target: 0xB33A98, status: hypothesis, text: "- `0xB33A98` の型名・所有者。`.data` の実行時オブジェクト（`FUN_00441970` が 0xCE0 バイトを確保し ctor `0x446d80` の戻り値を格納、唯一の書込 `0x441B8A`）であることは確認。`+0x3C` が EYES ノードのリスト、`+0x44` が別リストであることは確認。クラス名は未確定。"}
  - {target: 0xA8, status: hypothesis, text: "- `ENAM`→`[race+0xA8]`、`HNAM`→`[race+0x8C]` の対応は formid 一致（`0x27308`）で強く裏付けられるが、RACE パーサが代入する命令そのものは未確認（データで確認まで）。"}
  - {target: 0x5C86E7, status: hypothesis, text: "- v670 の「ENAM 空判定の分岐 `0x5C86E7`→`0x5C8751`」は、実測では **HAIR（`[race+0x8C]`＝HNAM）側**の空分岐。EYES（ENAM）側のフォールバック分岐は `0x5C7E3D`。v670 メモとの不一致として記録。"}
  - {target: 0x27308, status: hypothesis, text: "- 2026-12-02 probe1–8（`D:\\re\\v671_probe*.py` / `*_out.txt`）。ESM で `EyeDefault` = EYES レコード（formid `0x27308`）と同定。EXE の参照 2 箇所・分岐条件・index・HAIR 非対称を確認。RACE `ENAM` が `0x27308` を含むことで `ENAM`→EYES を確定。"}
  - {target: 0x870, status: hypothesis, text: "- 問い: v669 の「走査失敗で `[+0x870]` 据え置き」なら前 race の index が残り、新 max を超えうる。参照側で max に clamp されるか。"}
  - {target: 0x5C87A8, status: hypothesis, text: "- **range 供給は現在値を clamp しない**: min = `0x5C87A8 fldz` → user4、max = `0x5C8811 mov edx,[esp+0x14]; add edx,-1` → `0x5C8826 push 0xfb3`（user5）。`[+0x870]` / tile user0 を読んで丸める命令はこの区間に無い。"}
  - {target: 0x870, status: hypothesis, text: "5c5b8e  fild dword [esi+0x870]     ; index（int→float）"}
  - {target: 0x14, status: hypothesis, text: "5c5b96  fstp qword [esp+0x14]"}
  - {target: 0x588bd0, status: hypothesis, text: "5c5b9a  call 0x588bd0              ; GetFloat(tile, 0xFAE=user0)"}
  - {target: 0x10, status: hypothesis, text: "5c5b9f  fcomp qword [esp+0x10]     ; index と tile 値を比較"}
  - {target: 0x44, status: hypothesis, text: "5c5ba5  test ah,0x44; jnp 0x5c5c11 ; 一致なら skip"}
  - {target: 0x870, status: hypothesis, text: "5c5baa  fild dword [esi+0x870]; …  ; 不一致なら index をそのまま適用"}
  - {target: 0x870, status: hypothesis, text: "`[+0x870]` を max と比較して丸める分岐は無い（`fild` してそのまま使う）。"}
  - {target: 0x1c8, status: hypothesis, text: "- ただし **据え置き自体の到達性**（DNAM の form が HNAM リストに無い、`[actor+0x1c8] != 0` かつ不一致）が vanilla で起きるかは未確認。起きないなら clamp の有無は観測不能。"}
  - {target: 0x870, status: hypothesis, text: "## 追補3（適用側 `[+0x870]` の歩行と範囲外・2026-12-03）"}
  - {target: 0x5C5B8E, status: hypothesis, text: "1. `0x5C5B8E fild dword [esi+0x870]` の後、その値で**ノード（hair リスト）をどう進めるか**（`[+0x870]` を添字にする探索ループの実体、`FUN_005c5b00` から呼ばれる関数も含む）。"}
  - {target: 0x870, status: hypothesis, text: "3. 件数 **0** で初回から NULL のとき、`[+0x870]` をどう扱うか。"}
  - {target: 0x870, status: hypothesis, text: "4. `[+0x870]` が max を超えているとき、配列/リストの範囲外を読むか。"}
  - {target: 0xB33A98, status: hypothesis, text: "- 付帯（別項目・そのまま残す）: グローバル `[0xB33A98]`（EYES リスト `+0x3C` の所有者）の型名。"}
  - {target: 005c5b00, status: hypothesis, text: "`FUN_005c5b00`（Style apply、`0x5C5B00`）は先頭で前提関数 `FUN_005c50a0` を **引数 `1`** で呼ぶ。この関数の中に `[+0x870]` を添字にする探索ループがある。"}
  - {target: 005c5b25, status: hypothesis, text: "005c5b25  mov  esi,ecx               ; esi = chargen オブジェクト"}
  - {target: 005c5b27, status: hypothesis, text: "005c5b27  push 1                     ; arg = 1"}
  - {target: 005c5b29, status: hypothesis, text: "005c5b29  call 0x5c50a0              ; ★ 探索＋actor hair 適用"}
  - {target: 005c5b2e, status: hypothesis, text: "005c5b2e  test al,al"}
  - {target: 005c5b30, status: hypothesis, text: "005c5b30  je   0x5c5c11             ; 失敗(0) なら即 return（tile を触らない）"}
  - {target: 005c5b89, status: hypothesis, text: "005c5b89  call 0x5c3440             ; tile 解決"}
  - {target: 005c5b8e, status: hypothesis, text: "005c5b8e  fild dword [esi+0x870]     ; index を float 化（tile user0 と比較して UI 反映）"}
  - {target: 005c50a0, status: hypothesis, text: "`FUN_005c50a0`（`0x5C50A0`）の歩行本体。`[esp+0xf8]` は引数（=1）で、`0x5C51D3 cmp byte [esp+0xf8],bl; je 0x5C5317` が偽なので下記ブロックが実行される。`ebx = 0`。"}
  - {target: 005c51e0, status: hypothesis, text: "005c51e0  mov  eax,[esp+0x18]        ; eax = actor（パスは v666 §0 の [0xB333C4]->vt[0x170]()）"}
  - {target: 005c51e4, status: hypothesis, text: "005c51e4  mov  esi,[eax+0xe8]        ; esi = actor->race"}
  - {target: 005c51ea, status: hypothesis, text: "005c51ea  add  esi,0x8c              ; ★ esi = &race->hnam（HAIR リスト先頭ノード, {form@+0, next@+4}）"}
  - {target: 005c51f0, status: hypothesis, text: "005c51f0  or   ebp,0xffffffff        ; ebp = -1（適格カウンタ）"}
  - {target: 005c51f3, status: hypothesis, text: "005c51f3  cmp  esi,ebx / je 0x5c515b"}
  - {target: 005c51fb, status: hypothesis, text: "005c51fb  jmp  0x5c5200"}
  - {target: 005c5200, status: hypothesis, text: "005c5200  cmp  ebp,[edi+0x870]       ; ★ カウンタ == 目標 index ?"}
  - {target: 005c5206, status: hypothesis, text: "005c5206  je   0x5c5242              ;   一致 -> 採用(0x5C5242)"}
  - {target: 005c5208, status: hypothesis, text: "005c5208  cmp  esi,ebx / je 0x5c522e ;   node==0 -> 数えずに進める判定へ"}
  - {target: 005c520c, status: hypothesis, text: "005c520c  mov  ecx,[esi]             ;   form"}
  - {target: 005c520e, status: hypothesis, text: "005c520e  cmp  ecx,ebx / je 0x5c522e ;   form==0 -> skip"}
  - {target: 005c5212, status: hypothesis, text: "005c5212  call 0x51fe80              ;   適格1: usable = [hair+0x48]&1"}
  - {target: 005c5217, status: hypothesis, text: "005c5217  test al,al / je 0x5c522e"}
  - {target: 005c521b, status: hypothesis, text: "005c521b  mov  edx,[esp+0x18]"}
  - {target: 005c521f, status: hypothesis, text: "005c521f  mov  ecx,[esi]"}
  - {target: 005c5221, status: hypothesis, text: "005c5221  push edx"}
  - {target: 005c5222, status: hypothesis, text: "005c5222  call 0x51ffd0              ;   適格2: 性別適格（actor の race HNAM 属否＋bit1/bit2）"}
  - {target: 005c5227, status: hypothesis, text: "005c5227  test al,al / je 0x5c522e"}
  - {target: 005c522b, status: hypothesis, text: "005c522b  add  ebp,1                 ; ★ 適格ノードだけカウント +1"}
  - {target: 005c522e, status: hypothesis, text: "005c522e  cmp  ebp,[edi+0x870]       ; カウンタ == 目標 index ?"}
  - {target: 005c5234, status: hypothesis, text: "005c5234  je   0x5c5239              ;   一致 -> esi を進めずに上へ"}
  - {target: 005c5236, status: hypothesis, text: "005c5236  mov  esi,[esi+4]           ; ★ 次ノード（next）"}
  - {target: 005c5239, status: hypothesis, text: "005c5239  cmp  esi,ebx"}
  - {target: 005c523b, status: hypothesis, text: "005c523b  jne  0x5c5200              ;   next!=0 -> ループ"}
  - {target: 005c523d, status: hypothesis, text: "005c523d  jmp  0x5c515b              ;   next==0 -> 失敗経路（al=0 で return）"}
  - {target: 0x870, status: hypothesis, text: "`ebp` は `-1` 始まりで、最初の適格ノードで `0` になる。よって **`[+0x870] = N` は「race の HAIR リストを ESM 記載順に走査し、適格（usable ∧ 性別）なノードを 0 起点で数えた N 番目」**を選ぶ（v670 §2 の適格母集団と同一）。"}
  - {target: 0x5C5242, status: hypothesis, text: "採用時（`0x5C5242`〜）:"}
  - {target: 005c5242, status: hypothesis, text: "005c5242  cmp  esi,ebx / je 0x5c515b ; ノードが 0 なら失敗"}
  - {target: 005c524a, status: hypothesis, text: "005c524a  mov  esi,[esi]             ; node->form"}
  - {target: 005c524c, status: hypothesis, text: "005c524c  cmp  esi,ebx / je 0x5c5367 ; form==0 なら失敗（後始末して al=0）"}
  - {target: 0x5C52A1, status: hypothesis, text: "...（ラベル user6 を書き、0x5C52A1/0x5C52FA call 0x5C3440 で tile 更新）"}
  - {target: 005c530c, status: hypothesis, text: "005c530c  mov  [eax+0x1c8],esi        ; ★ 成功時のみ actor->hair(0x1C8) = 採用 form"}
  - {target: 005c5312, status: hypothesis, text: "005c5312  call 0x5c34d0"}
  - {target: 005c9980, status: hypothesis, text: "- **Eyes も同型**（`FUN_005c9980`（Eyes apply）→ `FUN_005c3e10`、`0x5C3E10`）。`FUN_005c9980` は先頭で `FUN_005c3e10` を呼ぶ（v666 §0）。歩行は `0x5C3E90..0x5C3EBF` で、リストは `lea esi,[eax+0xa8]`（`0x5C3E81`、=`&race->enam`＝ENAM）、目標は `[edi+0x87c]`、適格述語は `0x51ED80`（`[eyes+0x30]&1` のみ・性別なし）:"}
  - {target: 005c3e7b, status: hypothesis, text: "005c3e7b  mov eax,[esi+0xe8]         ; race"}
  - {target: 005c3e81, status: hypothesis, text: "005c3e81  lea esi,[eax+0xa8]         ; ★ &race->enam（EYES リスト）"}
  - {target: 005c3e87, status: hypothesis, text: "005c3e87  or  ebp,0xffffffff"}
  - {target: 005c3e90, status: hypothesis, text: "005c3e90  cmp ebp,[edi+0x87c] / je 0x5c3f93"}
  - {target: 005c3e9c, status: hypothesis, text: "005c3e9c  cmp esi,ebx / je 0x5c3eb2"}
  - {target: 005c3ea0, status: hypothesis, text: "005c3ea0  mov ecx,[esi] / cmp ecx,ebx / je 0x5c3eb2"}
  - {target: 005c3ea6, status: hypothesis, text: "005c3ea6  call 0x51ed80              ; 適格: EYES usable"}
  - {target: 005c3eab, status: hypothesis, text: "005c3eab  test al,al / je 0x5c3eb2"}
  - {target: 005c3eaf, status: hypothesis, text: "005c3eaf  add ebp,1"}
  - {target: 005c3eb2, status: hypothesis, text: "005c3eb2  cmp ebp,[edi+0x87c] / je 0x5c3ebd"}
  - {target: 005c3eba, status: hypothesis, text: "005c3eba  mov esi,[esi+4]            ; next"}
  - {target: 005c3ebd, status: hypothesis, text: "005c3ebd  cmp esi,ebx / jne 0x5c3e90 ; next==0 で抜ける"}
  - {target: 0x5C3F93, status: hypothesis, text: "- Eyes の採用時は `0x5C3F93` に分岐し、`0x5C3F9B mov esi,[esi]`（form）→ `0x5C4011 mov [eax+0x1d0],esi`（**actor の Eyes フィールドは `+0x1D0`**。Style の hair は `+0x1C8`）。"}
  - {target: 0x870, status: hypothesis, text: "- `[+0x870]` / `[+0x87C]` を **配列の添字（`base + idx*size`）として読む命令は無い**。`[+0x870]` の読取は全 `.text` で `FUN_005c50a0`（`0x5C5200`/`0x5C522E` の `cmp`）／`FUN_005c5b00`（`0x5C5B8E`/`0x5C5BAA` の `fild`）／`FUN_005c7ba0`（`fild`）／`FUN_005cdef0`（`cmp`）のみ（v671_probe14 の全走査）。`[+0x87C]` も同様（`0x5C3E90`/`0x5C3EB2` の `cmp` 等）。**すべてカウンタ比較か float 化のみで、ポインタ演算に使われない**。"}
  - {target: 0x5C5239, status: hypothesis, text: "#### 2. 終端 `next == NULL`（`0x5C5239`／`0x5C3EBD`）— 止まる・参照しない"}
  - {target: 0x5C5236, status: hypothesis, text: "- Style: `0x5C5236 mov esi,[esi+4]`（有効ノードの next を読む）→ `0x5C5239 cmp esi,ebx` → `0x5C523B jne 0x5C5200`。`esi==0` なら `0x5C523D jmp 0x5C515B`（失敗）。**NULL の先を読む命令は無い**（`[esi+4]` は `esi` が 0 でないときだけ実行される）。"}
  - {target: 0x5C3EBA, status: hypothesis, text: "- Eyes: `0x5C3EBA mov esi,[esi+4]` → `0x5C3EBD cmp esi,ebx` → `0x5C3EBF jne 0x5C3E90`。同じく NULL でループを抜け、`0x5C3EC1` 以降へ。"}
  - {target: 0x5C515B, status: hypothesis, text: "- 失敗経路 `0x5C515B` は先頭で確保した文字列を解放し `0x5C51CC xor al,al; jmp 0x5C5ADE` で **`al=0` を返す**。"}
  - {target: 0x8c, status: hypothesis, text: "#### 3. 件数 0（初回から `[race+0x8c]`/`[race+0xa8]` の form が 0）"}
  - {target: 0x870, status: hypothesis, text: "- Style、`[+0x870] = k >= 0` のとき: `0x5C5200 cmp ebp(-1),k`（不一致）→ `0x5C5208`〜`0x5C5210` で `esi!=0` かつ `[esi]==0`（form 0）→ `0x5C522E` へ。`0x5C522E cmp ebp(-1),k`（不一致）→ `0x5C5236 mov esi,[esi+4]` = 0 → `0x5C5239`/`0x5C523B` で抜け → 失敗。**ノードを 1 つも数えず、`al=0` を返す**。"}
  - {target: 005c5b00, status: hypothesis, text: "- したがって `FUN_005c5b00` は `0x5C5B30 je 0x5C5C11` で即 return。`[+0x870]` は `FUN_005c50a0`／`FUN_005c5b00` では**読むだけ**（write は無い）ので**据え置き**。`[actor+0x1c8]` も書かれない（元値のまま）。tile user0 も更新されない。"}
  - {target: 0x870, status: hypothesis, text: "- 特別値 `[+0x870] == -1` のときは `0x5C5200` の初回比較が一致し `0x5C5242` へ行くが、`0x5C524A mov esi,[esi]` が 0 なら `0x5C524E je 0x5C5367` で失敗（`[+0x870]` は通常 0 起点で、-1 は起きない）。"}
  - {target: 0x870, status: hypothesis, text: "#### 4. `[+0x870] > max`（= 適格件数より大きい）"}
  - {target: 0x5C523D, status: hypothesis, text: "- 歩行は「適格カウンタが目標に一致したら採用、`next==NULL` で打ち切り」なので、**目標に到達しないまま末尾 NULL に達し、`0x5C523D`（Style）/`0x5C3EC1`（Eyes）で失敗**する。**配列の範囲外を読む命令は無い**（リストは `next` 連結で、固定配列ではない）。"}
  - {target: 0x1c8, status: hypothesis, text: "- 失敗時は `[actor+0x1c8]` を書かない（`0x5C530C` に到達しない）。元の hair のまま。**clamp もしないし、OOB もしない**。"}
  - {target: 0xB33A98, status: hypothesis, text: "#### 5. 付帯: グローバル `[0xB33A98]` の型名"}
  - {target: 0xA37B34, status: hypothesis, text: "- 型名 = **`TESDataHandler`**（グローバル名 `g_dataHandler`）。根拠: (a) `.rdata` `0xA37B34` の文字列 `\"TESDataHandler trying to create TESForm for unknown\"`（`bytes_at`、probe24）、(b) クロスチェック v611/v612 が `0xB33A98 = g_dataHandler`（xOBSE `GameAddresses.h`／OBNG）と一致、(c) `FUN_00446d80`（`ctor`）は `FUN_00441970`＝`TES::TES()` 内の `0x441B75` からのみ呼ばれ、戻りが `0x441B8A mov [0xB33A98],eax` で単一書込（v671_probe10）。"}
  - {target: 0x446d80, status: hypothesis, text: "- **RTTI/vtable では型名を取れない**: ctor `0x446d80` は `[esi]`（offset 0）に vtable を書かない。`0x446f5b mov [esi],eax` の `eax` は `0x446f32 call new(0x10)` → `0x446f4b call 0x4b23a0` の戻り（4 dword を 0 にするだけのデータオブジェクト）。よって `TESDataHandler` は**非多態（vtable 無し）**で、`[0xB33A98]` を vtable とする `.?AV...@@` は存在しない（`.?AVTESDataHandler@@` は `.rdata` に 0 件）。埋め込みメンバの RTTI は取れる: `+0xC0` の vtable `0xA37AB4` = `.?AV?$NiTLargeArray@PAVTESObjectCELL@@@@`、`+0xBC` に `0x4A62D0` が作る `.?AVTESRegionList@@`（vtable `0xA4034C`）。"}
  - {target: 0x870, status: hypothesis, text: "| `[+0x870]` を適用側が max に丸めるか | **丸めない**。min/max（user4/user5=`0xFB2`/`0xFB3`）を読む命令は apply 経路（`FUN_005c5b00`/`FUN_005c50a0`/`FUN_005c9980`/`FUN_005c3e10`）に無い | `0x5C5B8E`/`0x5C5BAA` は `fild` のみ、歩行 `0x5C5200`/`0x5C3E90` はカウンタ比較のみ |"}
  - {target: 0x870, status: hypothesis, text: "| 丸めない場合 OOB を読むか | **読まない**。`[+0x870]` は固定配列の添字ではなく、`next` 連結リストの**適格カウンタの目標値**。超過時は末尾 NULL で打ち切り、失敗（`0x5C523D`/`0x5C3EC1`） | §2, §4 |"}
  - {target: 0x5C5239, status: hypothesis, text: "| 終端 `next==NULL` で止まるか参照するか | **止まる**（`0x5C5239 cmp esi,ebx; jne loop`／`0x5C3EBD`）。NULL の先は読まない | §2 |"}
  - {target: 0x870, status: hypothesis, text: "| 件数 0 のとき `[+0x870]` をどうするか | **読むだけ（据え置き）、何も書かない**。`FUN_005c50a0` は `al=0` を返し、`FUN_005c5b00` は `0x5C5B30` で即 return | §3 |"}
  - {target: 0x1c8, status: hypothesis, text: "| 成功時に何を書くか | `[actor+0x1c8] = 採用ノードの form`（Style、`0x5C530C`）／`[actor+0x1d0] = 採用ノードの form`（Eyes、`0x5C4011`）。`[+0x870]` 自体は apply では書かない | §1 |"}
  - {target: 0x870, status: hypothesis, text: "- **#211 への含意**: 原作は「`[+0x870]` が範囲外」を **clamp でも OOB でもなく「その回の適用を no-op にする」** で処理する（`al=0` で return、`[actor+0x1c8]` 据え置き）。range 供給（min=0/max=適格件数−1、`FUN_005c7ba0`）と UI の `<mod>` wrap が通常運用で範囲内を保証する。port が `setToggleRange`/`render` で max に丸めているのは原作に無い処理（追補・v671_clamp の結論と同じ）。据え置き index が max を超えた場合、原作は**何も起きない**（クラッシュも OOB もしない）。"}
  - {target: 0x1c8, status: hypothesis, text: "- **非空・適格あり・index 範囲内では walk が成功し `[actor+0x1c8]` が書かれる**（正常経路の肯定）: 目標に到達すると `0x5C5242` に分岐し、`0x5C524A mov esi,[esi]`→`0x5C530C mov [eax+0x1c8],esi`。→ 歩行が「書かない」のではなく「範囲内なら書く」ことを切り分け。判定: PASS（命令で確認）。"}
  - {target: 0x870, status: hypothesis, text: "- **index を書くのは apply ではなく tick/builder**: `[+0x870]` の write は `FUN_005cdef0`（tick、`0x5CE53C mov [edi+0x870],eax` = `int(GetFloat(tile,user0))`）と `FUN_005c7ba0`（builder、`0x5C85AD`/`0x5C86AC`）。`FUN_005c50a0`/`FUN_005c5b00` は `[+0x870]` を書かない（read のみ）。判定: PASS（命令で確認）。"}
  - {target: 00446d80, status: hypothesis, text: "- **`FUN_00446d80` の呼出元は 1 件**: `callers_of(0x446d80)` = `0x441B75`（`FUN_00441970`）のみ。`[0xB33A98]` への write も `0x441B8A` の 1 件。→ 単一生成を確認。判定: PASS（命令で確認）。"}
  - {target: 0x5C3EBD, status: hypothesis, text: "- **Eyes 側が同じ「NULL で打ち切り」**: `0x5C3EBD cmp esi,ebx; jne 0x5C3E90` で、`next==0` なら失敗側へ抜ける。`[+0x87C]` も配列添字ではない。→ Style 固有でないことを確認。判定: PASS（命令で確認）。"}
  - {target: 005c5b00, status: hypothesis, text: "- 参照: `tmp/re/v666_hair_eye_apply_path.md`（構造的対 `FUN_005c5b00`/`FUN_005c9980`、範囲は UI wrap）・`tmp/re/v670_hair_list_build.md`（適格母集団・max=適格件数−1）・`tmp/re/v611_obng_crosscheck_ruling.md`（`0xB33A98=g_dataHandler`）。"}
  - {target: 0x5C84B2, status: hypothesis, text: "- 訂正: 依頼者が提示した `0x5C84B2 cmp ebp,ebx; je 0x5C86D6` / `0x5C86D2` 系（`FUN_005c7ba0`）は **構築側**の NULL 側で、clamp 判断には効かない（対象から除外）。適用側の NULL は `0x5C5239`/`0x5C3EBD`。"}
  - {target: 005c50a0, status: hypothesis, text: "- `FUN_005c50a0` の引数 `1` の意味（`[esp+0xf8]`）。`1` で walk ブロックが走ることは確認したが、`0` のときの用途（呼出元が 0 を渡す箇所の有無）は未追跡 `[部分確定]`。"}
  - {target: 005c50a0, status: hypothesis, text: "- `FUN_005c50a0` の walk 成功後に走る `0x5C5317` 以降（race リスト `[+0xb0]` を `[+0xb6]` 個まで配列参照する `0x5C53E8 mov eax,[edx+ebp*4]`）の意味・`ebp` の上限（`[+0xb6]` が件数由来であること）は本裁定の範囲外 `[未確定]`。"}
値表: claims.tsv#37156-37319, targets.tsv

# v671 — ENAM 空時の EyeDefault フォールバック（出所と条件）

チケット: #211。v670 で EYES に `EyeDefault` フォールバックがあると出た。port に無いので出所と条件が要る。

解析対象:
- EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（image base `0x400000`）
- ESM: `D:\re\Oblivion.esm`
- ハーネス: `D:\re\v307_common.py`（probe: `D:\re\v671_probe*.py` / `*_out.txt`）

知り方の凡例: 「命令で確認」= 逆アセンブル、「データで確認」= ESM/EXE バイト列、「推測」= 未確認の推定。

---

## 事実

### 1. `EyeDefault` の実体は GameSetting ではなく **EYES レコード**（データで確認）

- EXE `.rdata` の比較リテラルは `0xA549D8` = `"Characters\Eyes\EyeDefault.dds"`（30 バイト、`bytes_at(0xA549D8,64)`）。
- `Oblivion.esm` に `"EyeDefault"` は 1 箇所（file off `0x1d9cc`）。そこは **EYES レコード**の EDID 値だった（`esm[0x1d9b2:...]`）:

```
rec=b'EYES' size=0x48 flags=0x0 formid=0x00027308
payload: b'\x08\x1a\n\x00EDID\x0b\x00eyeDefault\x00FULL\x05\x00Blue\x00ICON\x1f\x00Characters\\Eyes\\EyeDefault.dds\x00DATA\x01\x00\x01'
```

| 項目 | 値 | 出所 |
|---|---|---|
| record type | `EYES` | ESM @`0x1d9b2` |
| formid | `0x00027308` | ESM @`0x1d9bc` |
| EDID | `eyeDefault` | ESM @`0x1d9cc` |
| FULL | `Blue` | ESM |
| ICON | `Characters\Eyes\EyeDefault.dds` | ESM |
| DATA | `0x01`（1 バイト） | ESM |

- ESM に `sEyeDefault` / `HairDefault` / `hairDefault` は **0 件**（`esm.lower().find` で確認）。`EyeDefault` を名前にもつ GameSetting は存在しない。

### 2. 参照命令（命令で確認）

比較リテラル `0xA549D8` は EXE 内で **2 命令**からのみ即値参照される（`\xd8\x49\xa5\x00` の全走査）:

| # | 関数 | push リテラル | strcmp | 比較対象 |
|---|---|---|---|---|
| A | `FUN_005c7ba0` | `0x5C7E63` push `0xa549d8` | `0x5C7E69` call `0x98262d` | `[node+0x28]`（`0x5C7E57` `mov eax,[ebp+0x28]`） |
| B | `FUN_0052cd50` | `0x52D0A2` push `0xa549d8` | `0x52D0A8` call `0x98262d` | `[node+0x28]`（`0x52D096` `mov eax,[edi+0x28]`） |

`strcmp` 本体は `0x98262d`（呼び出し元 195 個のうち `0xA549D8` を積むのは上記 2 箇所のみ）。

### 3. 発動条件 = レースの EYES リスト `[race+0xA8]` が **空** のときだけ（命令で確認）

`FUN_005c7ba0`（site A、0x5C7BA0 先頭）:

```
005c7be3  8b80e8000000   mov eax, dword ptr [eax + 0xe8]   ; actor -> race
005c7be9  05a8000000     add eax, 0xa8                     ; race+0xA8 = EYES リスト
005c7bf5  3bc3           cmp eax, ebx
005c7bff  899e7c080000   mov dword ptr [esi + 0x87c], ebx  ; 既定 0
005c7c05  0f8432020000   je 0x5c7e3d
005c7c0b  395804         cmp dword ptr [eax + 4], ebx
005c7c0e  7508           jne 0x5c7c18
005c7c10  3918           cmp dword ptr [eax], ebx
005c7c12  0f8425020000   je 0x5c7e3d            ; リストが空 -> フォールバック
```

`FUN_0052cd50`（site B、末尾）:

```
0052d062  837b6c00       cmp dword ptr [ebx + 0x6c], 0   ; EYES フィールド未設定?
0052d066  7558           jne 0x52d0c0
0052d068  8d81a8000000   lea eax, [ecx + 0xa8]           ; race+0xA8 = EYES リスト
0052d072  83780400       cmp dword ptr [eax + 4], 0
0052d076  7505           jne 0x52d07d
0052d078  833800         cmp dword ptr [eax], 0
0052d07b  7407           je 0x52d084            ; 空 -> フォールバック
0052d07d  8b08           mov ecx, dword ptr [eax]        ; 非空 -> 先頭ノードを採用
0052d07f  894b6c         mov dword ptr [ebx + 0x6c], ecx
```

フォールバック本体（site B、`0x5C7E3D` と `0x52D084` は同型）:

```
0052d084  8b35983ab300   mov esi, dword ptr [0xb33a98]
0052d08a  83c63c         add esi, 0x3c                     ; グローバルリスト +0x3C
0052d090  8b3e           mov edi, dword ptr [esi]          ; 先頭ノード
0052d096  8b4728         mov eax, dword ptr [edi + 0x28]   ; ノード ICON
0052d0a2  68d849a500     push 0xa549d8
0052d0a7  50             push eax
0052d0a8  e880554500     call 0x98262d                     ; strcmp(ICON, "Characters\Eyes\EyeDefault.dds")
0052d0b2  7409           je 0x52d0bd
0052d0b4  8b7604         mov esi, dword ptr [esi + 4]      ; 次ノード
0052d0bd  897b6c         mov dword ptr [ebx + 0x6c], edi   ; 一致ノードを採用
```

- `0xB33A98` は `.data` の実行時初期化グローバル（file 値 `0x99cc99` は有効ポインタでない → 起動時設定）。唯一の書込は `FUN_00441970` の `0x441B8A` `mov dword ptr [0xB33A98], eax`（`push 0xce0` で確保した 0xCE0 バイトのオブジェクトの ctor `0x446d80` の戻り値）。
- `+0x3C` は EYES ノードのリスト、`+0x44` は別リスト（同型ループが `0x5C80B8` `add eax, 0x44` に存在）。

### 4. index（命令で確認）

- 数値 index ではない。**ICON 文字列一致**で `eyeDefault` ノードを探し、その**ノードポインタ**を採用する（site B: `[obj+0x6c]` に格納。site A: `[node+0x1c]`=FULL 名をラベルに表示）。
- したがって「0 番固定」ではない。グローバル EYES リスト内で `eyeDefault` が何番目かとは無関係に、ICON が一致するノードが選ばれる。

### 5. HAIR 側は非対称（命令＋データで確認）

- `HairDefault` / `hairDefault` の文字列は EXE・ESM ともに 0 件。
- HAIR リストは `[race+0x8C]`（EYES が `[race+0xA8]`）。空のときの分岐に **既定探索が無い**:
  - `FUN_005c7ba0`: 空 → `0x5C86E7`（`0x5C8498`/`0x5C84A5` の `je 0x5c86e7`）。この先は UI 行を組むだけで `strcmp`/`0xA549D8` を含まない（probe6: `[0x5c86e7,0x5c8751)` に strcmp 無し）。
  - `FUN_0052cd50`: 空 → `0x52D052`〜`0x52D05B` で `[obj+0x60]` を設定せず通過。

### 6. レースの EYES/HAIR リストの出所 = `ENAM`/`HNAM`（データで確認）

- `Oblivion.esm` の RACE レコードは `ENAM`（EYES の formid リスト）と `HNAM`（HAIR の formid リスト）を持つ。RACE レコードのヘッダは **20 バイト**、サブレコードは `sig4 + len2 + data`。
- **`ENAM` は `eyeDefault` の formid `0x00027308` を含む**（Nord/Breton/WoodElf/HighElf/Redguard/Imperial の `ENAM = [0x27306, 0x27308, 0x27309, 0x5fa43]`）。→ `[race+0xA8]` は ENAM 由来の EYES リストで確定。
- `HNAM` は HAIR の formid リスト（Nord `HNAM` = 18 エントリ等）。→ `[race+0x8C]` は HNAM 由来の HAIR リスト。
- 例: `Sheogorath` は `ENAM` が空（0 バイト）。Nord 等は非空。

---

## 判定

- 実体: **EYES レコード `eyeDefault`（formid `0x00027308`, FULL `Blue`, ICON `Characters\Eyes\EyeDefault.dds`, DATA `0x01`）**。GameSetting ではない（`sEyeDefault` 等は EXE/ESM に不在）。判定: 確定（データで確認）。
- 参照命令: `0x5C7E63`/`0x5C7E69`（`FUN_005c7ba0`）と `0x52D0A2`/`0x52D0A8`（`FUN_0052cd50`）の 2 箇所のみ。判定: 確定（命令で確認）。
- 発動条件: **レースの EYES リスト `[race+0xA8]` が空**。「全件不適格」では発動しない（site A は非空だが適格 0 件なら `0x5C7EFC` へ、site B は先頭ノードをそのまま採用）。site B はさらに `[obj+0x6c]==0` が前提。判定: 確定（命令で確認）。
- index: 数値 index ではなく ICON 文字列一致で `eyeDefault` ノードを選択。判定: 確定（命令で確認）。
- 効かない場合: グローバルリストが空（`0xB33A98+0x3C` の先頭が null）、または一致ノードが無いときは代入されない（site B の `[obj+0x6c]` は元の値のまま、未設定なら 0）。判定: 確定（命令で確認）。
- HAIR: 対応する既定は無く、EYES のみフォールバックする非対称。判定: 確定（命令＋データで確認）。
- 「設定値が 0 のとき」: 数値設定が存在しないので該当しない。代わりに ICON 一致の失敗が「効かない」条件。判定: 確定。

---

## 陰性対照

- **ENAM に適格が 1 件以上ある race でフォールバックが発動しない**: `FUN_005c7ba0` で `[race+0xA8]` が非空なら `0x5C7C0B`/`0x5C7C10` の空判定が成立せず、`0x5C7C18` のループへ入る。`0x5C7E3D`（フォールバック）へは到達しない。→ 期待どおり。判定: PASS（命令で確認）。
- **空だが全件不適格**: site A では適格フィルタ `FUN_0051ed80`（`[eyes+0x30]&1`）が全件不一致でも `ebp==0` のまま `0x5C7EFC` へ抜け、フォールバックしない。→ 「空のときだけ発動」を切り分け。判定: PASS（命令で確認）。
- **`EyeDefault` が指す先（0 番か）**: グローバルリストの先頭ではなく ICON 一致ノードなので、「0 番固定」仮説は否定される（site B は一致ノード `edi` を格納、先頭 `[esi]` ではない）。判定: PASS（命令で確認）。
- **HAIR 非対称**: 同じ空判定を HAIR 側（`[race+0x8C]`）で行っても `strcmp`/既定リテラルに到達しない（probe6 で `[0x5c86e7,0x5c8751)` に strcmp 無し）。→ EYES 固有であることを確認。判定: PASS（命令で確認）。
- **実データの両例**（データで確認）: Nord の `ENAM = [0x27306, 0x27308, 0x27309, 0x5fa43]`（`0x27308` = `eyeDefault`）でリスト非空 → フォールバック不発。Sheogorath の `ENAM` は len 0（空）→ フォールバック発動条件に合致。判定: PASS。
- **具体 race 例**: `Sheogorath` は `ENAM` が空（len 0）→ `[race+0xA8]` 空 → フォールバック発動側。`Nord` は `ENAM = [0x27306, 0x27308, 0x27309, 0x5fa43]`（`0x27308` = `eyeDefault`）で非空 → フォールバックしない。判定: PASS（データで確認）。

---

## 未確定

- `0xB33A98` の型名・所有者。`.data` の実行時オブジェクト（`FUN_00441970` が 0xCE0 バイトを確保し ctor `0x446d80` の戻り値を格納、唯一の書込 `0x441B8A`）であることは確認。`+0x3C` が EYES ノードのリスト、`+0x44` が別リストであることは確認。クラス名は未確定。
- `ENAM`→`[race+0xA8]`、`HNAM`→`[race+0x8C]` の対応は formid 一致（`0x27308`）で強く裏付けられるが、RACE パーサが代入する命令そのものは未確認（データで確認まで）。
- v670 の「ENAM 空判定の分岐 `0x5C86E7`→`0x5C8751`」は、実測では **HAIR（`[race+0x8C]`＝HNAM）側**の空分岐。EYES（ENAM）側のフォールバック分岐は `0x5C7E3D`。v670 メモとの不一致として記録。

---

## 来歴

- 2026-12-02 起票。#211。骨子作成。
- 2026-12-02 probe1–8（`D:\re\v671_probe*.py` / `*_out.txt`）。ESM で `EyeDefault` = EYES レコード（formid `0x27308`）と同定。EXE の参照 2 箇所・分岐条件・index・HAIR 非対称を確認。RACE `ENAM` が `0x27308` を含むことで `ENAM`→EYES を確定。

---

## 追補（据え置き index の範囲外時の clamp・2026-12-03）

- probe: `D:\re\v671_clamp.py`（`uv run --with capstone python`、EXE 実読）。
- 問い: v669 の「走査失敗で `[+0x870]` 据え置き」なら前 race の index が残り、新 max を超えうる。参照側で max に clamp されるか。

### 事実 `[確定(命令)]`

- **range 供給は現在値を clamp しない**: min = `0x5C87A8 fldz` → user4、max = `0x5C8811 mov edx,[esp+0x14]; add edx,-1` → `0x5C8826 push 0xfb3`（user5）。`[+0x870]` / tile user0 を読んで丸める命令はこの区間に無い。
- **Style apply `FUN_005c5b00` も clamp しない**:
  ```
  5c5b8e  fild dword [esi+0x870]     ; index（int→float）
  5c5b96  fstp qword [esp+0x14]
  5c5b9a  call 0x588bd0              ; GetFloat(tile, 0xFAE=user0)
  5c5b9f  fcomp qword [esp+0x10]     ; index と tile 値を比較
  5c5ba5  test ah,0x44; jnp 0x5c5c11 ; 一致なら skip
  5c5baa  fild dword [esi+0x870]; …  ; 不一致なら index をそのまま適用
  ```
  `[+0x870]` を max と比較して丸める分岐は無い（`fild` してそのまま使う）。

### 判定 `[部分確定]`

- **原作に「据え置き値を max に丸める」命令は無い**。→ 原作は clamp しない。
- port は `setToggleRange`/`render` で clamp している → **原作非準拠**。
- ただし **据え置き自体の到達性**（DNAM の form が HNAM リストに無い、`[actor+0x1c8] != 0` かつ不一致）が vanilla で起きるかは未確認。起きないなら clamp の有無は観測不能。

### 未確定

- 据え置き値が実際に max を超える race/手順があるか（ESM 上で DNAM ⊄ HNAM の race を列挙すれば判定可能）。
- port の clamp を外すかは OOB の実害と人間判断（`#211`）。

---

## 追補3（適用側 `[+0x870]` の歩行と範囲外・2026-12-03）

- 対象訂正: clamp 判断に要るのは**適用側**の歩行。`FUN_005c7ba0` はリスト**構築**側なので NULL 側を見ても clamp 可否は出ない。適用側 = `FUN_005c5b00`（Style apply）とそこから呼ばれる探索。
- probe: `D:\re\v671_probe12.py` 以降（`uv run --with capstone python`、EXE 実読）。
- 問い:
  1. `0x5C5B8E fild dword [esi+0x870]` の後、その値で**ノード（hair リスト）をどう進めるか**（`[+0x870]` を添字にする探索ループの実体、`FUN_005c5b00` から呼ばれる関数も含む）。
  2. 終端 `next == NULL` で**止まるか、参照するか**。
  3. 件数 **0** で初回から NULL のとき、`[+0x870]` をどう扱うか。
  4. `[+0x870]` が max を超えているとき、配列/リストの範囲外を読むか。
- 付帯（別項目・そのまま残す）: グローバル `[0xB33A98]`（EYES リスト `+0x3C` の所有者）の型名。

### 事実 `[確定(命令)]`

#### 1. 適用側の歩行の実体（`FUN_005c5b00` → `FUN_005c50a0`）

`FUN_005c5b00`（Style apply、`0x5C5B00`）は先頭で前提関数 `FUN_005c50a0` を **引数 `1`** で呼ぶ。この関数の中に `[+0x870]` を添字にする探索ループがある。

```
005c5b25  mov  esi,ecx               ; esi = chargen オブジェクト
005c5b27  push 1                     ; arg = 1
005c5b29  call 0x5c50a0              ; ★ 探索＋actor hair 適用
005c5b2e  test al,al
005c5b30  je   0x5c5c11             ; 失敗(0) なら即 return（tile を触らない）
005c5b89  call 0x5c3440             ; tile 解決
005c5b8e  fild dword [esi+0x870]     ; index を float 化（tile user0 と比較して UI 反映）
```

`FUN_005c50a0`（`0x5C50A0`）の歩行本体。`[esp+0xf8]` は引数（=1）で、`0x5C51D3 cmp byte [esp+0xf8],bl; je 0x5C5317` が偽なので下記ブロックが実行される。`ebx = 0`。

```
005c51e0  mov  eax,[esp+0x18]        ; eax = actor（パスは v666 §0 の [0xB333C4]->vt[0x170]()）
005c51e4  mov  esi,[eax+0xe8]        ; esi = actor->race
005c51ea  add  esi,0x8c              ; ★ esi = &race->hnam（HAIR リスト先頭ノード, {form@+0, next@+4}）
005c51f0  or   ebp,0xffffffff        ; ebp = -1（適格カウンタ）
005c51f3  cmp  esi,ebx / je 0x5c515b
005c51fb  jmp  0x5c5200
005c5200  cmp  ebp,[edi+0x870]       ; ★ カウンタ == 目標 index ?
005c5206  je   0x5c5242              ;   一致 -> 採用(0x5C5242)
005c5208  cmp  esi,ebx / je 0x5c522e ;   node==0 -> 数えずに進める判定へ
005c520c  mov  ecx,[esi]             ;   form
005c520e  cmp  ecx,ebx / je 0x5c522e ;   form==0 -> skip
005c5212  call 0x51fe80              ;   適格1: usable = [hair+0x48]&1
005c5217  test al,al / je 0x5c522e
005c521b  mov  edx,[esp+0x18]
005c521f  mov  ecx,[esi]
005c5221  push edx
005c5222  call 0x51ffd0              ;   適格2: 性別適格（actor の race HNAM 属否＋bit1/bit2）
005c5227  test al,al / je 0x5c522e
005c522b  add  ebp,1                 ; ★ 適格ノードだけカウント +1
005c522e  cmp  ebp,[edi+0x870]       ; カウンタ == 目標 index ?
005c5234  je   0x5c5239              ;   一致 -> esi を進めずに上へ
005c5236  mov  esi,[esi+4]           ; ★ 次ノード（next）
005c5239  cmp  esi,ebx
005c523b  jne  0x5c5200              ;   next!=0 -> ループ
005c523d  jmp  0x5c515b              ;   next==0 -> 失敗経路（al=0 で return）
```

`ebp` は `-1` 始まりで、最初の適格ノードで `0` になる。よって **`[+0x870] = N` は「race の HAIR リストを ESM 記載順に走査し、適格（usable ∧ 性別）なノードを 0 起点で数えた N 番目」**を選ぶ（v670 §2 の適格母集団と同一）。

採用時（`0x5C5242`〜）:

```
005c5242  cmp  esi,ebx / je 0x5c515b ; ノードが 0 なら失敗
005c524a  mov  esi,[esi]             ; node->form
005c524c  cmp  esi,ebx / je 0x5c5367 ; form==0 なら失敗（後始末して al=0）
...（ラベル user6 を書き、0x5C52A1/0x5C52FA call 0x5C3440 で tile 更新）
005c530c  mov  [eax+0x1c8],esi        ; ★ 成功時のみ actor->hair(0x1C8) = 採用 form
005c5312  call 0x5c34d0
```

- **Eyes も同型**（`FUN_005c9980`（Eyes apply）→ `FUN_005c3e10`、`0x5C3E10`）。`FUN_005c9980` は先頭で `FUN_005c3e10` を呼ぶ（v666 §0）。歩行は `0x5C3E90..0x5C3EBF` で、リストは `lea esi,[eax+0xa8]`（`0x5C3E81`、=`&race->enam`＝ENAM）、目標は `[edi+0x87c]`、適格述語は `0x51ED80`（`[eyes+0x30]&1` のみ・性別なし）:

```
005c3e7b  mov eax,[esi+0xe8]         ; race
005c3e81  lea esi,[eax+0xa8]         ; ★ &race->enam（EYES リスト）
005c3e87  or  ebp,0xffffffff
005c3e90  cmp ebp,[edi+0x87c] / je 0x5c3f93
005c3e9c  cmp esi,ebx / je 0x5c3eb2
005c3ea0  mov ecx,[esi] / cmp ecx,ebx / je 0x5c3eb2
005c3ea6  call 0x51ed80              ; 適格: EYES usable
005c3eab  test al,al / je 0x5c3eb2
005c3eaf  add ebp,1
005c3eb2  cmp ebp,[edi+0x87c] / je 0x5c3ebd
005c3eba  mov esi,[esi+4]            ; next
005c3ebd  cmp esi,ebx / jne 0x5c3e90 ; next==0 で抜ける
```

- Eyes の採用時は `0x5C3F93` に分岐し、`0x5C3F9B mov esi,[esi]`（form）→ `0x5C4011 mov [eax+0x1d0],esi`（**actor の Eyes フィールドは `+0x1D0`**。Style の hair は `+0x1C8`）。

- `[+0x870]` / `[+0x87C]` を **配列の添字（`base + idx*size`）として読む命令は無い**。`[+0x870]` の読取は全 `.text` で `FUN_005c50a0`（`0x5C5200`/`0x5C522E` の `cmp`）／`FUN_005c5b00`（`0x5C5B8E`/`0x5C5BAA` の `fild`）／`FUN_005c7ba0`（`fild`）／`FUN_005cdef0`（`cmp`）のみ（v671_probe14 の全走査）。`[+0x87C]` も同様（`0x5C3E90`/`0x5C3EB2` の `cmp` 等）。**すべてカウンタ比較か float 化のみで、ポインタ演算に使われない**。

#### 2. 終端 `next == NULL`（`0x5C5239`／`0x5C3EBD`）— 止まる・参照しない

- Style: `0x5C5236 mov esi,[esi+4]`（有効ノードの next を読む）→ `0x5C5239 cmp esi,ebx` → `0x5C523B jne 0x5C5200`。`esi==0` なら `0x5C523D jmp 0x5C515B`（失敗）。**NULL の先を読む命令は無い**（`[esi+4]` は `esi` が 0 でないときだけ実行される）。
- Eyes: `0x5C3EBA mov esi,[esi+4]` → `0x5C3EBD cmp esi,ebx` → `0x5C3EBF jne 0x5C3E90`。同じく NULL でループを抜け、`0x5C3EC1` 以降へ。
- 失敗経路 `0x5C515B` は先頭で確保した文字列を解放し `0x5C51CC xor al,al; jmp 0x5C5ADE` で **`al=0` を返す**。

#### 3. 件数 0（初回から `[race+0x8c]`/`[race+0xa8]` の form が 0）

- Style、`[+0x870] = k >= 0` のとき: `0x5C5200 cmp ebp(-1),k`（不一致）→ `0x5C5208`〜`0x5C5210` で `esi!=0` かつ `[esi]==0`（form 0）→ `0x5C522E` へ。`0x5C522E cmp ebp(-1),k`（不一致）→ `0x5C5236 mov esi,[esi+4]` = 0 → `0x5C5239`/`0x5C523B` で抜け → 失敗。**ノードを 1 つも数えず、`al=0` を返す**。
- したがって `FUN_005c5b00` は `0x5C5B30 je 0x5C5C11` で即 return。`[+0x870]` は `FUN_005c50a0`／`FUN_005c5b00` では**読むだけ**（write は無い）ので**据え置き**。`[actor+0x1c8]` も書かれない（元値のまま）。tile user0 も更新されない。
- 特別値 `[+0x870] == -1` のときは `0x5C5200` の初回比較が一致し `0x5C5242` へ行くが、`0x5C524A mov esi,[esi]` が 0 なら `0x5C524E je 0x5C5367` で失敗（`[+0x870]` は通常 0 起点で、-1 は起きない）。

#### 4. `[+0x870] > max`（= 適格件数より大きい）

- 歩行は「適格カウンタが目標に一致したら採用、`next==NULL` で打ち切り」なので、**目標に到達しないまま末尾 NULL に達し、`0x5C523D`（Style）/`0x5C3EC1`（Eyes）で失敗**する。**配列の範囲外を読む命令は無い**（リストは `next` 連結で、固定配列ではない）。
- 失敗時は `[actor+0x1c8]` を書かない（`0x5C530C` に到達しない）。元の hair のまま。**clamp もしないし、OOB もしない**。

#### 5. 付帯: グローバル `[0xB33A98]` の型名

- 型名 = **`TESDataHandler`**（グローバル名 `g_dataHandler`）。根拠: (a) `.rdata` `0xA37B34` の文字列 `"TESDataHandler trying to create TESForm for unknown"`（`bytes_at`、probe24）、(b) クロスチェック v611/v612 が `0xB33A98 = g_dataHandler`（xOBSE `GameAddresses.h`／OBNG）と一致、(c) `FUN_00446d80`（`ctor`）は `FUN_00441970`＝`TES::TES()` 内の `0x441B75` からのみ呼ばれ、戻りが `0x441B8A mov [0xB33A98],eax` で単一書込（v671_probe10）。
- **RTTI/vtable では型名を取れない**: ctor `0x446d80` は `[esi]`（offset 0）に vtable を書かない。`0x446f5b mov [esi],eax` の `eax` は `0x446f32 call new(0x10)` → `0x446f4b call 0x4b23a0` の戻り（4 dword を 0 にするだけのデータオブジェクト）。よって `TESDataHandler` は**非多態（vtable 無し）**で、`[0xB33A98]` を vtable とする `.?AV...@@` は存在しない（`.?AVTESDataHandler@@` は `.rdata` に 0 件）。埋め込みメンバの RTTI は取れる: `+0xC0` の vtable `0xA37AB4` = `.?AV?$NiTLargeArray@PAVTESObjectCELL@@@@`、`+0xBC` に `0x4A62D0` が作る `.?AVTESRegionList@@`（vtable `0xA4034C`）。

### 判定 `[確定(命令)]`

| 問い | 答え | 根拠 |
|---|---|---|
| `[+0x870]` を適用側が max に丸めるか | **丸めない**。min/max（user4/user5=`0xFB2`/`0xFB3`）を読む命令は apply 経路（`FUN_005c5b00`/`FUN_005c50a0`/`FUN_005c9980`/`FUN_005c3e10`）に無い | `0x5C5B8E`/`0x5C5BAA` は `fild` のみ、歩行 `0x5C5200`/`0x5C3E90` はカウンタ比較のみ |
| 丸めない場合 OOB を読むか | **読まない**。`[+0x870]` は固定配列の添字ではなく、`next` 連結リストの**適格カウンタの目標値**。超過時は末尾 NULL で打ち切り、失敗（`0x5C523D`/`0x5C3EC1`） | §2, §4 |
| 終端 `next==NULL` で止まるか参照するか | **止まる**（`0x5C5239 cmp esi,ebx; jne loop`／`0x5C3EBD`）。NULL の先は読まない | §2 |
| 件数 0 のとき `[+0x870]` をどうするか | **読むだけ（据え置き）、何も書かない**。`FUN_005c50a0` は `al=0` を返し、`FUN_005c5b00` は `0x5C5B30` で即 return | §3 |
| 成功時に何を書くか | `[actor+0x1c8] = 採用ノードの form`（Style、`0x5C530C`）／`[actor+0x1d0] = 採用ノードの form`（Eyes、`0x5C4011`）。`[+0x870]` 自体は apply では書かない | §1 |
| index の母集団 | race の HNAM/ENAM を ESM 記載順に走査し、**適格（usable ∧ 性別）なノードを 0 起点で数えた N 番目**（Eyes は usable のみ）。v670 §2 と同一 | §1 |

- **#211 への含意**: 原作は「`[+0x870]` が範囲外」を **clamp でも OOB でもなく「その回の適用を no-op にする」** で処理する（`al=0` で return、`[actor+0x1c8]` 据え置き）。range 供給（min=0/max=適格件数−1、`FUN_005c7ba0`）と UI の `<mod>` wrap が通常運用で範囲内を保証する。port が `setToggleRange`/`render` で max に丸めているのは原作に無い処理（追補・v671_clamp の結論と同じ）。据え置き index が max を超えた場合、原作は**何も起きない**（クラッシュも OOB もしない）。

### 陰性対照

- **非空・適格あり・index 範囲内では walk が成功し `[actor+0x1c8]` が書かれる**（正常経路の肯定）: 目標に到達すると `0x5C5242` に分岐し、`0x5C524A mov esi,[esi]`→`0x5C530C mov [eax+0x1c8],esi`。→ 歩行が「書かない」のではなく「範囲内なら書く」ことを切り分け。判定: PASS（命令で確認）。
- **index を書くのは apply ではなく tick/builder**: `[+0x870]` の write は `FUN_005cdef0`（tick、`0x5CE53C mov [edi+0x870],eax` = `int(GetFloat(tile,user0))`）と `FUN_005c7ba0`（builder、`0x5C85AD`/`0x5C86AC`）。`FUN_005c50a0`/`FUN_005c5b00` は `[+0x870]` を書かない（read のみ）。判定: PASS（命令で確認）。
- **`FUN_00446d80` の呼出元は 1 件**: `callers_of(0x446d80)` = `0x441B75`（`FUN_00441970`）のみ。`[0xB33A98]` への write も `0x441B8A` の 1 件。→ 単一生成を確認。判定: PASS（命令で確認）。
- **Eyes 側が同じ「NULL で打ち切り」**: `0x5C3EBD cmp esi,ebx; jne 0x5C3E90` で、`next==0` なら失敗側へ抜ける。`[+0x87C]` も配列添字ではない。→ Style 固有でないことを確認。判定: PASS（命令で確認）。

### 来歴（追補3）

- 2026-12-03 起票。依頼 v671 追補3（依頼者が途中で対象を `FUN_005c7ba0`（構築側）から `FUN_005c5b00`（適用側）へ訂正）。骨子を先に保存してから probe。
- probe: `D:\re\v671_probe9.py`〜`v671_probe24.py`（`uv run --with capstone python`、capstone 5.0.7、EXE 実読）。出力は同名 `_out.txt`（`v671_probe16_out.txt`/`v671_probe17_out.txt` など）。
- 参照: `tmp/re/v666_hair_eye_apply_path.md`（構造的対 `FUN_005c5b00`/`FUN_005c9980`、範囲は UI wrap）・`tmp/re/v670_hair_list_build.md`（適格母集団・max=適格件数−1）・`tmp/re/v611_obng_crosscheck_ruling.md`（`0xB33A98=g_dataHandler`）。
- 訂正: 依頼者が提示した `0x5C84B2 cmp ebp,ebx; je 0x5C86D6` / `0x5C86D2` 系（`FUN_005c7ba0`）は **構築側**の NULL 側で、clamp 判断には効かない（対象から除外）。適用側の NULL は `0x5C5239`/`0x5C3EBD`。

### 未確定

- `FUN_005c50a0` の引数 `1` の意味（`[esp+0xf8]`）。`1` で walk ブロックが走ることは確認したが、`0` のときの用途（呼出元が 0 を渡す箇所の有無）は未追跡 `[部分確定]`。
- `FUN_005c50a0` の walk 成功後に走る `0x5C5317` 以降（race リスト `[+0xb0]` を `[+0xb6]` 個まで配列参照する `0x5C53E8 mov eax,[edx+ebp*4]`）の意味・`ebp` の上限（`[+0xb6]` が件数由来であること）は本裁定の範囲外 `[未確定]`。
- `TESDataHandler` に RTTI（`.?AVTESDataHandler@@`）が無い理由（非多態で確定か、RTTI ストリップか）。vtable が無いことは `[0]` の実測で確定。`[部分確定]`。
