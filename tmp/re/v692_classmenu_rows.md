id: v692
title: v692 ClassMenu（`0x406`）の行定義（R9 / 採番 v692 / 効くチケット: **#224**）
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定]。各結論に「知り方」を散文で添える。範囲は半開区間。算術は python で検算（§8）。
status: confirmed
kind: 確定
targets: 0x406, 0xB33A98, 0xfaf, 0xfaa, 0xfb0, 0xfc3, 0x578d70, 0x597340, 0xA6B49C, 0xFB9, 0x596cf0, 0x5973F0
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-05
split: none
claims:
  - {target: 0x406, status: hypothesis, text: "# v692 ClassMenu（`0x406`）の行定義（R9 / 採番 v692 / 効くチケット: **#224**）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0xFA5, status: hypothesis, text: "- `[report]` = `docs/RE_EXE_REPORT.md` §3.2（trait 名→ID）/ §32.3（chargen メニュー widget 表）/ §34.3（menu id 表）/ §24.11 系（0xFA5 版数検査の型）。"}
  - {target: 0x60, status: hypothesis, text: "- `[prior]` = `tmp/re/v261_clas_service_flags.md`（`CLAS+0x60` bit0/bit1）/ `tmp/re/v277_re_port_bridge_map.md`（CLAS フィールド）/ `tmp/re/TODO_re49.md`（v538 の `0x597340` referrer 集計）/ `tmp/re/v661_attribute_skill_rows.md` / `tmp/re/v668_skillsmenu_scope.md`。"}
  - {target: 0x406, status: hypothesis, text: "- ClassMenu = menu id **`0x406`**、XML **`Data\\Menus\\Chargen\\class_menu.xml`**、vtable **`0xA6B49C`**、getID **`FUN_00596CE0`**（`mov eax, 0x406; ret`）。"}
  - {target: 0xB33A98, status: hypothesis, text: "- クラス一覧の行は **一覧リスト `[TESDataHandler 0xB33A98]+0x54`** を走査して作る（`FUN_00597340`）。1 行 = テンプレート **`class_template`**（`0xA6B4E0`、XML `<id> 99`）を実体化した **`rect`（list item）**。行の**ラベルはクラス名（データ由来・静的テーブルではない）**。"}
  - {target: 0x408, status: hypothesis, text: "- ClassMenu は **選択 UI（Done / Create）＋ウィザード本体**であり、**属性割り振り画面そのものは SkillsMenu（0x408）**。Create 押下 → step 1〜3 で **SkillsMenu の mode 2（特化）→ mode 1（属性 8）→ mode 0（技能 21）**を順に開き、step 4 = クラス名入力（TextEditMenu 0x41B）、step 5 = 確認。"}
  - {target: 00596CE0, status: hypothesis, text: "| getID | `FUN_00596CE0`（`0x596CE0`）: `mov eax, 0x406; ret` | `[capstone]` |"}
  - {target: 0xA6B49C, status: hypothesis, text: "| vtable | `0xA6B49C`（ctor `0x596F20: mov dword ptr [esi], 0xa6b49c`、dtor `0x596C94`） | `[capstone]` |"}
  - {target: 00596EF0, status: hypothesis, text: "| ctor | `FUN_00596EF0`（`0x596EF0`、`0x584640` 基底 init 後） | `[capstone]` |"}
  - {target: 0xA6B53C, status: hypothesis, text: "| XML パス | `Data\\Menus\\Chargen\\class_menu.xml`（文字列 `0xA6B53C`、push `0x597578`） | `[capstone]` |"}
  - {target: 0x59757D, status: hypothesis, text: "| XML ロード | `0x59757D call 0x590420`（`FUN_00597540` 内、`ecx=[ui+0x68]`） | `[capstone]` |"}
  - {target: 0xA6B4F0, status: hypothesis, text: "| 失敗メッセージ | `Class Menu Creation Failed... Are your menu and art resources up to date?`（`0xA6B4F0`、push `0x5975F4`） | `[capstone]` |"}
  - {target: 0x59759C, status: hypothesis, text: "| 種別検証 | `0x59759C call [edx+0x34]` → `0x59759E cmp eax, 0x406` | `[capstone]` |"}
  - {target: 0x5975E2, status: hypothesis, text: "| 必須タイル検査 | `0x5975E2`〜`0x5975F2`: `[edi+0x28]` / `[edi+0x2c]` / `[edi+0x30]` が 0 なら失敗表示 | `[capstone]` |"}
  - {target: 0x597608, status: hypothesis, text: "| 版数検査 | `0x597608 push 0xfa5`（stacking）を `fcomp [0xA69770]`(=6006.0f) と `fcomp [0xA69778]`(=102.0d) で照合 | `[capstone]` |"}
  - {target: 00597540, status: hypothesis, text: "- 起動経路は **`FUN_00597540`（ShowClassMenu 実体）**。`0x57AA20`（ShowClassMenu ラッパ = `jmp 0x597540`）が `[0x505810]` から呼ばれる `[prior/s56]`。`0x5975B9`/`0x5975D8` の `0x9832e6` は RTTI cast（Tile / 0x406 型）。"}
  - {target: 005974E0, status: hypothesis, text: "- もう 1 つの入口 `FUN_005974E0`（`0x5974E0`）: 既存 menu 取得 → `0x5898f0` 実体化 → `0x578d70()` が `1` のときだけ builder `FUN_005973F0` を呼ぶ。`0x597526 mov dword ptr [esi+0x58], 0`（step リセット）。"}
  - {target: 0xA6B49C, status: hypothesis, text: "- vtable 0xA6B49C の実スロット（probe3 実読。`vt+0x3C` 以降は文字列 `\"%s %s?\"`＝vtable は 15 slot で終端）:"}
  - {target: 0x00, status: hypothesis, text: "| +0x00 | `0x596FC0` | scalar deleting dtor |"}
  - {target: 0x04, status: hypothesis, text: "| +0x04 | `0x5966B0` | （基底ハンドラ） |"}
  - {target: 0x0C, status: hypothesis, text: "| +0x0C | `0x596FE0` | **イベント: id 4(Done) / 0x63(99=行選択) / 5(Create)** |"}
  - {target: 0x10, status: hypothesis, text: "| +0x10 | `0x597170` | 同系（id≥0x63 / 4 / 5） |"}
  - {target: 0x14, status: hypothesis, text: "| +0x14 | `0x5971C0` | 同系（id≥0x63 → 詳細） |"}
  - {target: 0x28, status: hypothesis, text: "| +0x28 | `0x596900` | — |"}
  - {target: 0x2C, status: hypothesis, text: "| **+0x2C** | **`0x5976B0`** | **ウィザード本体（step 分岐。§5）** |"}
  - {target: 0x34, status: hypothesis, text: "| +0x34 | `0x596CE0` | **getID（0x406）** |"}
  - {target: 0x38, status: hypothesis, text: "| +0x38 | `0x596980` | — |"}
  - {target: 0xB33A98, status: hypothesis, text: "- 一覧ソースは **`[0xB33A98]+0x54`**（TESDataHandler のサブリスト）。`0x59734E mov eax, dword ptr [0xb33a98]` → `0x597357 add eax, 0x54`。"}
  - {target: 00597340, status: hypothesis, text: "- **一覧再構築 `FUN_00597340`（`0x597340`）**（callers = `0x5974CA`, `0x597679`）:"}
  - {target: 0x597346, status: hypothesis, text: "- `0x597346 mov ecx, [edi+0x28]; call 0x5893f0` → `class_list_pane` タイルの子を全破棄（`0x5893F0` = child list 走査→`vt[0](1)` destroy）。"}
  - {target: 0x59736B, status: hypothesis, text: "- `0x59736B mov esi,[eax]`（チェーン先頭）〜 `0x5973B3 mov eax,[edx+4]`（next）でチェーンを走査。"}
  - {target: 0x597373, status: hypothesis, text: "- 有効判定 `0x597373 call 0x51bec0`（= `[node+0x60] & 1`）→ `test al; je skip`。**bit0 の立つノードだけが行になる**。"}
  - {target: 0x1c, status: hypothesis, text: "- ラベル = `[node+0x1c]`（`0x59737C mov eax, [esi+0x1c]`、0 なら `0xA2F7EC`=空文字）。"}
  - {target: 0x597388, status: hypothesis, text: "- 選択フラグ = `0x597388 cmp esi, [edi+0x3c]; setne cl; sub ecx,1; and ecx,2` → **選択行なら `2`、他は `0`**。"}
  - {target: 0x59739C, status: hypothesis, text: "- 行生成 `0x59739C call 0x5971e0`（引数 = 名前, node, idx, sel）。`ebx` が行 index（`0x5973A1 add ebx,1`）。"}
  - {target: 005971E0, status: hypothesis, text: "- **単一行 builder `FUN_005971E0`（`0x5971E0`、4 引数 `ret 0x10`）**:"}
  - {target: 0x59720C, status: hypothesis, text: "- `0x59720C push 0xa6b4e0` + `0x597218 call 0x585410` → **`class_template` を実体化**（`0x585410` はテンプレート名を `strcmp 0x98262d` で正引き）。失敗（`esi==0`）は `0x59731A xor eax,eax` で 0 を返す。"}
  - {target: 0x4028d0, status: hypothesis, text: "- タイル名を `0x4028d0` で設定（`0x59722A`〜`0x597251` で **空白 `0x20` → `_` 0x5f 変換**、上限 0x100）。"}
  - {target: 00596BC0, status: hypothesis, text: "- **index → form 逆引き `FUN_00596BC0`（`0x596BC0`、呼び元 `0x5970F1`/`0x597181`）**: `0x596BC8 push 0xfaa; call 0x588bd0`（行の listindex を取得）→ `0x596BD2 call 0x9828c0`（float→int）→ `0x596BE1` からチェーンを走査し、**有効（`0x51bec0`）ノードを数えて `ebx == index` のノードを返す**（`0x596BE8`〜`0x596C07`）。"}
  - {target: 0x596C20, status: hypothesis, text: "- **順序 = クラス名でソート済み**: 挿入 comparator `0x596C20`（`0x416650` の第 4 引数、`0x5974A9 push 0x596c20`）は両ノードの `[node+0x1c]`（0 なら `0xA2F7EC`）を取り `0x596C48 jmp 0x9836c9`（= `strcmp`）する。つまり **+0x54 は名前昇順リスト**。"}
  - {target: 005973F0, status: hypothesis, text: "- 親 `FUN_005973F0`（`0x5973F0`）は選択クラスを `player+0x654` に書き（`0x5973FA mov eax,[esi+0x3c]; 0x5973FD mov [ecx+0x654], eax`）、いったん `0x65C620` で +0x54 から外して `0x416650` で再挿入し（再ソート）、`0x5974C1 call 0x596cf0` → `0x5974CA call 0x597340(1)` で再構築する。caller は `0x597521` のみ。"}
  - {target: 0x54, status: hypothesis, text: "> **注（index → ラベル id）**: SkillsMenu の行ラベルは静的な AV 名テーブル（v678 §5）だったが、**ClassMenu の行ラベルは TESClass の名前（データ）**であり、**EXE に index→名前の固定テーブルは存在しない**。index は「+0x54 の**有効ノード**（`+0x60` bit0）を名前昇順に数えた位置」で、名前は `[node+0x1c]` から来る。`[esm]` で `Oblivion.esm` の CLAS レコードは **111 件**（`v692_esm.txt`）だが、一覧に出るのはその部分集合（bit0 フィルタ）。→ **移植では「ロード済みクラスを名前に NULL 終端 strcmp でソートし、`+0x60` bit0 相当のフラグで絞る」を再現する**（名前の並びは静的定数にできない）。"}
  - {target: 005971E0, status: hypothesis, text: "`FUN_005971E0` が設定する trait（`0x588BD0`=float get / `0x58CEB0`=float set / `0x58CED0`=string set。`[report §3.2]` の `userN = 0xFAE + N` を使用）:"}
  - {target: 0x597277, status: hypothesis, text: "| `0x597277 push 0xfaa` | `0xFAA` | `listindex` | 行 index（`arg3`）。`0x59726A fild` |"}
  - {target: 0x597282, status: hypothesis, text: "| `0x597282 push 0xfaf` | `0xFAF` | `user1` | **クラス名**（`arg1`、＝`[node+0x1c]`） |"}
  - {target: 0x5972B1, status: hypothesis, text: "| `0x5972B1 push 0xff0` | `0xFF0` | **`xdefault`**（userN ではない） | 選択行で `2.0`、他で `1.0`（`0x597303 fld1`） |"}
  - {target: 0x5972C5, status: hypothesis, text: "| `0x5972C5 push 0xfb0` | `0xFB0` | `user2` | **selected**（選択行 `2.0` / 他 `1.0`） |"}
  - {target: 0x5972E5, status: hypothesis, text: "| `0x5972E5 push 0xfc3` | `0xFC3` | `user21` | **class の画像パス** `[node+0x30]`（選択行のみ設定、0 なら空） |"}
  - {target: 0x597292, status: hypothesis, text: "- `0x597292 cmp edi, [ebx+0x40]` で「その行が現在のクラス（`[menu+0x40]`）か」を判定し、一致すると `0x597297 mov [ebx+0x34], esi`（選択行タイルを `menu+0x34` に保存）。"}
  - {target: 00596CF0, status: hypothesis, text: "選択クラスの内訳（特化 + 得意属性 2 + 主要技能 7）を出す builder が **`FUN_00596CF0`（`0x596CF0`、1 引数。0 なら `[menu+0x3c]` を使う）**。callers = `0x597121`（クリック）, `0x597189`, `0x5971C9`, `0x5974C1`（builder）, `0x597682`。"}
  - {target: 0x596D23, status: hypothesis, text: "| `0x596D23 lea ecx,[ebp-0xa]`+`0x596D26 push ecx`（ebp=0xFB9+i → 0xFAF+i、i=0..6） | `0xFAF..0xFB5` | user1..7 | **主要技能 7 の名前** | `0x51bf00(class,i)`→`0x52e800(av)` |"}
  - {target: 0x596D4F, status: hypothesis, text: "| `0x596D4F push 0xfb9+i`（ebp=0xFB9+i） | `0xFB9..0xFBF` | user11..17 | **主要技能 7 の AV 値** | `0x51bf00(class,i)`（float） |"}
  - {target: 0x596D71, status: hypothesis, text: "| `0x596D71 push 0xfb6` | `0xFB6` | user8 | **特化名** | `0x6ecc80(class)`→`0x52e7e0` |"}
  - {target: 0x596D95, status: hypothesis, text: "| `0x596D95 push 0xfc0` | `0xFC0` | user18 | 特化値 | `0x6ecc80(class)`（float） |"}
  - {target: 0x596DB3, status: hypothesis, text: "| `0x596DB3 push 0xfb7` | `0xFB7` | user9 | **得意属性 1 の名前** | `0x780f70(class)`→`0x51be50` |"}
  - {target: 0x596DD7, status: hypothesis, text: "| `0x596DD7 push 0xfc1` | `0xFC1` | user19 | 得意属性 1 の値 | `0x780f70(class)`（float） |"}
  - {target: 0x596DF5, status: hypothesis, text: "| `0x596DF5 push 0xfb8` | `0xFB8` | user10 | **得意属性 2 の名前** | `0x422de0(class)`→`0x51be50` |"}
  - {target: 0x596E19, status: hypothesis, text: "| `0x596E19 push 0xfc2` | `0xFC2` | user20 | 得意属性 2 の値 | `0x422de0(class)`（float） |"}
  - {target: 0x596E34, status: hypothesis, text: "| `0x596E34 push 0xfc3` | `0xFC3` | user21 | **画像パス** | `[class+0x30]`（0 なら `0xA2F7EC`） |"}
  - {target: 0x596E3E, status: hypothesis, text: "- その後 `0x596E3E mov eax,[edi+0x28]`（=`class_list_pane`）→ `0x596E41 mov ebx,[eax+0x34]`（子リスト）を走査し、各 class 行タイルの `0xFB0`(user2, selected) を、`[edi+0x44]`（選択 index）と一致する行だけ `2.0`（`0x596E7C`）／他 `1.0`（`0x596EC9`）に更新する（＝クリック後の選択マーカー更新）。"}
  - {target: 0x51BF00, status: hypothesis, text: "- **主要技能の供給元**: `0x51BF00(class, i)` = `class+0x44+i*4` の AV 値、`0x51C0F0(class, i, av)` = その書き込み（`0x51C0F0: mov [ecx+edx*4+0x44], eax`、`0x51C0F7 lea edx,[eax-0xc]; cmp edx,0x14; ja skip` → **AV は 0x0C..0x20（21 技能）のみ受理**）。"}
  - {target: 00596FE0, status: hypothesis, text: "- **行クリック** → handler `FUN_00596FE0`（vtable +0x0C）の `id == 0x63`（99 = 行テンプレ rect id）分岐:"}
  - {target: 0x5970D4, status: hypothesis, text: "- `0x5970D4 fld [0xa379b4]`(=2.0) → `0x5970E2 push 0xfb0`（クリック行の user2=2.0）。"}
  - {target: 0x5970EE, status: hypothesis, text: "- `0x5970EE push edi; mov ecx,esi; call 0x596bc0` → **行の listindex からクラス form を逆引き**。"}
  - {target: 0x57de50, status: hypothesis, text: "- `ebx`（クラス）≠0 のとき: 効果音 `0x57de50(0xb)` → `0x597106 push 0xfaa`（listindex）→ `0x597112 call 0x9828c0`（ftol）→ **`0x59711B mov [esi+0x44], eax`（選択 index）**、**`0x59711E mov [esi+0x3c], ebx`（選択クラス form）**、`0x597121 call 0x596cf0`（詳細再描画）。"}
  - {target: 00596FE0, status: hypothesis, text: "- **Done ボタン（id 4）** → `FUN_00596FE0` の `id==4` 分岐（`0x59700F jne` の else）:"}
  - {target: 0x402e30, status: hypothesis, text: "- 確認文字列を `0x402e30` で `\"%s %s?\"`（`0xA6B4D8`）に整形（冠詞は `0xB38660`/`0xB38668`、先頭が母音 `a/e/i/o/u` なら後者）。"}
  - {target: 0x5970AC, status: hypothesis, text: "- `0x5970AC call 0x579c10`（`arg = 0x596a00` コールバック、`arg=1`）。→ 確定 OK で **`FUN_00596A00`（`0x596A00`）が選択クラスを適用**:"}
  - {target: 0x596A3B, status: hypothesis, text: "- `0x596A3B call 0x578d70`（stage バイト消費）が `2` のときだけ進む（`0x596A40 cmp al,2; jne return`）。"}
  - {target: 0x596A48, status: hypothesis, text: "- `0x596A48 cmp [esi+0x3c], 0; je` → **未選択なら適用せず終了**。"}
  - {target: 0x596AD8, status: hypothesis, text: "- `0x596AD8 mov ecx,[esi+0x3c]; 0x596ADB mov [ebp+0x104], ecx`（プレイヤーへ選択クラス設定）、`0x5222d0`・`0x65fbb0`・`0x65d610`・`0x66c200` 等で確定処理、近接メニューを再構成（`0x5b3760` = MagicMenu, `0x5dcb70` = StatsMenu）。"}
  - {target: 00596FE0, status: hypothesis, text: "- **Create ボタン（id 5）** → `FUN_00596FE0` の `id==5` 分岐（`0x59713B`）: 効果音 `0x57de50(1)` → **`0x59714C mov [esi+0x58], 1`（step=1）** → `0x597153 call 0x584740`（メニュー表示/活性化ヘルパ）。"}
  - {target: 00597170, status: hypothesis, text: "- **マウスオーバー系** `FUN_00597170`（+0x10）: `id >= 0x63` で詳細更新＋音、`id∈{4,5}` で音。`FUN_005971C0`（+0x14）: `id >= 0x63` で `FUN_00596cf0(0)`。"}
  - {target: 0x578d70, status: hypothesis, text: "- **確定の二重経路の切り分け** = `0x578d70()` の返り値: `0x578D70` は `[0x582160(0,1)+0xB0]` のバイトを読み、`0xFF` に**消費**して返す（stage バイト）。Done 経路は `==2`、Create 完了経路 `FUN_005974E0` は `==1` を見る。→ **「既存クラスを選ぶ（Done）」と「自作クラスを作る（Create→ウィザード）」がこの stage で分岐**。"}
  - {target: 005976B0, status: hypothesis, text: "### 6. ウィザード `FUN_005976B0`（vtable +0x2C）と属性割り振り接続 `[確定(命令)]`"}
  - {target: 0x58, status: hypothesis, text: "- step 保存 = `[esi+0x58]`。分岐 `0x59776A mov eax,[esi+0x58]; add eax,-1; cmp eax,4; ja 0x5978a4; jmp [eax*4+0x5978b8]`。"}
  - {target: 0x5978B8, status: hypothesis, text: "- **jump table `0x5978B8`（5 dword、実読）**: `[0x597780, 0x5977A2, 0x5977C4, 0x5977E5, 0x59781A]`。"}
  - {target: 0x597780, status: hypothesis, text: "| **1** | `0x597780 mov eax,[esi+0x50]; push 2; push eax; call 0x5d6390` | **SkillsMenu mode 2（特化 3）**、context = `[esi+0x50]` |"}
  - {target: 0x5977A2, status: hypothesis, text: "| **2** | `0x5977A2 mov ecx,[esi+0x4c]; push 1; push ecx; call 0x5d6390` | **SkillsMenu mode 1（属性 8）**、context = `[esi+0x4c]` |"}
  - {target: 0x5977C4, status: hypothesis, text: "| **3** | `0x5977C4 mov edx,[esi+0x48]; push 0; push edx; call 0x5d6390` | **SkillsMenu mode 0（技能 21）**、context = `[esi+0x48]` |"}
  - {target: 0x5977E5, status: hypothesis, text: "| **4** | `0x5977E5 ... push esi([esi+0x40]+0x18 name); push [0xb38658]; call 0x5dcf20` | **TextEditMenu（0x41B）= クラス名入力** |"}
  - {target: 0x59781A, status: hypothesis, text: "| **5** | `0x59781A ... call 0x579c10`（`arg=0x5974e0` コールバック） | **確認ダイアログ**。OK → `FUN_005974E0` が `FUN_005973F0` でクラス確定 |"}
  - {target: 0x5d6390, status: hypothesis, text: "- **属性割り振りとの接続**: Create（id 5）で `step=1` になり、次の入力から step 1/2/3 が **`0x5d6390`（SkillsMenu builder）** を mode 2/1/0 で呼ぶ。SkillsMenu 側の行集合（特化 3 / 属性 8 / 技能 21）と AV 添字は v678 §1・§5 のとおり。→ **ClassMenu は「クラス一覧＋詳細＋ウィザード進行」を持ち、属性/技能の選択そのものは SkillsMenu に委譲**。"}
  - {target: 0x597761, status: hypothesis, text: "- step の前進/後退は同 handler 内: `0x597761 add dword ptr [esi+0x58], 1`（前進。TextEditMenu から戻って名前 `[0xB3B738]` が非空のとき）／`0x597767 add dword ptr [esi+0x58], edi`（edi=-1。名前が空のとき戻す）。TextEditMenu 活性中は `0x5976E5 mov byte ptr [0xb3b274], 1` を立てて return。"}
  - {target: 005973F0, status: hypothesis, text: "- クラス確定 `FUN_005973F0`（`0x5973F0`）が自作クラス form `[esi+0x40]` に書き込む内容:"}
  - {target: 0x59741A, status: hypothesis, text: "- `0x59741A`〜`0x597435`: `[esi+0x40]+0x30` = `[選択+0x30]`（画像）／`0x59746D`: `[esi+0x40]+0x1c` = `[esi+0x84]`（**入力したクラス名**）／`0x597440 call 0x60e0d0`（`[esi+0x5c]`）／`0x59744D call 0x51c0d0`（`[esi+0x60]`）／`0x597459 call 0x51c0e0`（`[esi+0x64]`）＝特化＋得意属性 2。"}
  - {target: 0x597477, status: hypothesis, text: "- `0x597477`〜`0x59748C` の 7 回ループ: `0x51c0f0([esi+0x40], edi, [esi+0x68+edi*4])` ＝ **主要技能 7 を class+0x44 配列へ**（`[esi+0x68..0x80]`）。"}
  - {target: 0x597492, status: hypothesis, text: "- `0x597492 call 0x65c620`（+0x54 から除去）→ `0x5974B2 call 0x416650`（名前順再挿入）→ `0x5974B7 [esi+0x3c]=[esi+0x40]` → `0x5974C1 call 0x596cf0`（詳細）→ `0x5974CA call 0x597340`（再構築）。"}
  - {target: 00597340, status: hypothesis, text: "- **クラス一覧が空のとき**: `FUN_00597340` のチェーン走査が 1 回も成立せず**行 0 件**（`0x59736D test esi,esi; je`）。このとき `[menu+0x3c]`=0（未選択）となり、`FUN_00596CF0` は arg=0→`[menu+0x3c]`=0 で内訳が空、`FUN_00596A00` は `0x596A48 cmp [esi+0x3c],0; je` で**適用せず return**（クラッシュしない）。"}
  - {target: 0xFAE, status: hypothesis, text: "userN = 0xFAE + N : 0xFAF=user1 / 0xFB0=user2 / 0xFB6=user8 / 0xFC3=user21 (一致, 0xFF0=xdefault は user 域外)"}
  - {target: 0x5978B8, status: hypothesis, text: "jump table 0x5978B8: [0x597780,0x5977A2,0x5977C4,0x5977E5,0x59781A] (5 entries = step1..5)"}
  - {target: 0x60, status: hypothesis, text: "ESM CLAS total = 111 ; ClassMenu rows = subset passing [class+0x60] bit0"}
  - {target: 0x406, status: hypothesis, text: "| ClassMenu の menu id / vtable / XML | `0x406` / `0xA6B49C` / `Data\\Menus\\Chargen\\class_menu.xml` | `[capstone]` |"}
  - {target: 005973F0, status: hypothesis, text: "| builder / getID | builder `FUN_005973F0`（`0x5973F0`）、getID `FUN_00596CE0`（`0x406`） | `[capstone]` |"}
  - {target: 0xB33A98, status: hypothesis, text: "| クラス行のソース | `[0xB33A98]+0x54` の有効ノード（`[node+0x60]` bit0）、名前昇順 | `[capstone/prior]` |"}
  - {target: 0xFAA, status: hypothesis, text: "| index → ラベル id | `0xFAA`(listindex) → 行 index、`0xFAF`(user1) → クラス名。**固定テーブル無し**（データ由来） | `[capstone/esm]` |"}
  - {target: 00596BC0, status: hypothesis, text: "| index → form 逆引き | `FUN_00596BC0`: listindex を `0x9828c0` で int 化し、有効ノードを数えて一致ノードを返す | `[capstone]` |"}
  - {target: 0xFB0, status: hypothesis, text: "| 選択行の識別 | 選択行 = `0xFB0`(user2)=2.0、他=1.0。選択 index は `[menu+0x44]`、選択 form は `[menu+0x3c]` | `[capstone/XML]` |"}
  - {target: 0x2C, status: hypothesis, text: "| ウィザード位置 | vtable +0x2C = `FUN_005976B0`。step1/2/3 → SkillsMenu mode 2/1/0、step4=名前、step5=確認 | `[capstone/v661/v678]` |"}
  - {target: 0xA6B4E0, status: hypothesis, text: "- 行テンプレートが別: ClassMenu 行 = **`class_template`（`0xA6B4E0`。imm32 参照は `0x59720C` の 1 件のみ）**、SkillsMenu 行 = **`chargen_skill_template`（`0xA6D758`。参照は `0x5D6295` の 1 件のみ）**。両者は別文字列・別 `<template name>`（`class_menu.xml` L478 / `skills_menu.xml` L522）。"}
  - {target: 0xB33A98, status: hypothesis, text: "- データ源が別: ClassMenu = `[0xB33A98]+0x54`（クラス一覧）、SkillsMenu = AV 添字（`0x0C..0x20` / `0x00..0x07`）と星座 `[0xB33A98]+0x8C`。"}
  - {target: 0xFAA, status: hypothesis, text: "- 行 trait が別: ClassMenu 行 = `0xFAA`/`0xFAF`/`0xFB0`/`0xFF0`/`0xFC3`、SkillsMenu 行 = `0xFAA`/`0xFAF`/`0xFB0`(=AV 添字)/`0xFB1`(selected)。→ 同一メニューの行集合ではない。"}
  - {target: 00597340, status: hypothesis, text: "- **N2（クラス一覧が空のときの表示）** `[確定(命令)]`: 一覧チェーンが空なら `FUN_00597340` は行を 1 つも作らず（`0x59736D test esi,esi; je 0x5973be`）、`FUN_00596CF0` は arg=0→`[menu+0x3c]`=0 で空、`FUN_00596A00` は `0x596A48 cmp [esi+0x3c],0; je` で**適用せず return**。→ **空一覧・未選択でもクラッシュせず、行 0 件 + 適用なし**。これは SkillsMenu の「mode で行数固定（21/8/3）」とは対照的（ClassMenu の行数はデータ依存）。"}
  - {target: 0xB0A1A8, status: hypothesis, text: "- **N3（index→名前が静的でない）** `[確定(esm)]`: SkillsMenu は AV 名テーブル `0xB0A1A8` 由来の固定 21 名だが、`Oblivion.esm` の CLAS は **111 件**で、ClassMenu は `[node+0x60]` bit0 で絞る部分集合。→ **EXE に固定 index→クラス名テーブルは無い**（データ駆動であることの陰性対照）。"}
  - {target: 0x597608, status: hypothesis, text: "- **N4（版数検査の型が ContainerMenu と同一）** `[確定(命令)+report]`: `0x597608 push 0xfa5` を `fcomp [0xA69770]`(6006.0f) と `fcomp [0xA69778]`(102.0d) で照合する形は `§24.11`（ContainerMenu 等）と同型の「stacking 版数ゲート」。→ ClassMenu も同一 versioning 機構に乗る。"}
  - {target: 0x5c, status: hypothesis, text: "- **U-1**: `[esi+0x5c]` / `[esi+0x60]` / `[esi+0x64]` / `[esi+0x68..0x80]`（自作クラスの特化・得意属性 2・主要技能 7 の供給元）を**書き込む**命令を本稿では特定していない（ctor では -1 初期化のみ。`0x596F8A`〜`0x596F9C`）。SkillsMenu ウィザードの戻り（context `[esi+0x48/0x4c/0x50]`）経由と推定するが、書き込み site の実読は未実施。`[部分確定]`"}
  - {target: 0x60, status: hypothesis, text: "- **U-2**: `[node+0x60]` bit0 の意味。`[prior/v261]` は「Autocalcs 系フラグ（bit0）／Guard クラスフラグ（bit1）」とし、bit0 の名称は未確定とする。本稿は「bit0 が立つノードだけが一覧に出る」という**機械的事実**だけ確定している。bit0 の命名・ロード時の設定 site は `[未確定]`。"}
  - {target: 0xB33A98, status: hypothesis, text: "- **U-3**: `[0xB33A98]+0x54` が「TESDataHandler の全クラスリスト」か「プレイヤー選択可クラス専用リスト」かの区別。`[prior/v538]` の包装サイト表は `+0x54: 416650×1, 65C620×1`（すべて ClassMenu 側 referrer）で、外部からの充填 site は本稿では見つけていない。`[部分確定]`"}
  - {target: 0x578d70, status: hypothesis, text: "- **U-4**: `0x578d70` の stage バイト `[0x582160(0,1)+0xB0]` を `1`/`2` に設定する実体（Create 完了 / Done 経路の識別子）。`0x578D70` は読み＋`0xFF` リセットのみ実読。設定元は未追跡。`[未確定]`"}
  - {target: 00596A00, status: hypothesis, text: "- **U-5**: 自作クラス確定後 `FUN_00596A00` が呼ぶ `0x5222d0` / `0x65fbb0` / `0x65d610` / `0x66c200` の役割（クラス適用＋関連システム再構成）の詳細。`[部分確定]`"}
  - {target: 00596CE0, status: hypothesis, text: "- 関数: getID `FUN_00596CE0`（`0x596CE0`）、ctor `FUN_00596EF0`（`0x596EF0`）、dtor `FUN_00596C70`/`FUN_00596FC0`、ShowClassMenu `FUN_00597540`（`0x597540`）、入口 `FUN_005974E0`（`0x5974E0`）、builder `FUN_005973F0`（`0x5973F0`）、一覧再構築 `FUN_00597340`（`0x597340`）、行 builder `FUN_005971E0`（`0x5971E0`）、詳細 `FUN_00596CF0`（`0x596CF0`）、index 逆引き `FUN_00596BC0`（`0x596BC0`）、クリック/Done/Create handler `FUN_00596FE0`（`0x596FE0`）、適用 `FUN_00596A00`（`0x596A00`）、ウィザード `FUN_005976B0`（`0x5976B0`）、comparator `0x596C20`、テンプレ正引き `0x585410`（`strcmp 0x98262d`）、trait 述語 `0x51BEC0`（bit0）/`0x51BEF0`（bit1）/`0x51BED0`（bit0 set）、クラス主要技能 get/set `0x51BF00`/`0x51C0F0`、特化/属性 get `0x6ECC80`/`0x780F70`/`0x422DE0`。"}
  - {target: 0x588BD0, status: hypothesis, text: "- trait: `0x588BD0`（float get）/`0x58CEB0`（float set）/`0x58CED0`（string set）、`0xFAA`=listindex、`0xFAF..0xFB5`=user1..7、`0xFB6`=user8、`0xFB7`=user9、`0xFB8`=user10、`0xFB9..0xFBF`=user11..17、`0xFC0..0xFC2`=user18..20、`0xFC3`=user21、`0xFF0`=xdefault。"}
  - {target: 0xA6B49C, status: hypothesis, text: "- データ/文字列: `0xA6B49C`（vtable）、`0xA6B53C`（`Data\\Menus\\Chargen\\class_menu.xml`）、`0xA6B4E0`（`class_template`）、`0xA6B4F0`（失敗メッセージ）、`0xA6B4D8`（`\"%s %s?\"`）、`0xA6B560`（`\"%s %s %s?\"`）、`0xA2F7EC`（空文字列）、`0xA379B4`（float 2.0）、`0xA69770`（float 6006.0）/`0xA69778`（double 102.0）、`0xB33A98`（データハンドラルート）、`0xB333C4`（player）、`0xB38628`/`0xB38648`/`0xB38650`/`0xB38658`/`0xB38660`/`0xB38668`（GMST スロット、BSS）、`0xB37C88`（README: 既定クラス formID スロット）、`0xB3B274`（TextEditMenu フラグ）/`0xB3B738`（入力文字列）。"}
  - {target: 0x5978B8, status: hypothesis, text: "- jump table: `0x5978B8`（5 dword = step1..5）。"}
  - {target: 0x406, status: hypothesis, text: "- report: `docs/RE_EXE_REPORT.md` §3.2（trait 名→ID）/ §32.3（ClassMenu widget 表）/ §34.3（menu id 0x406 = ClassMenu, vtable 00a6b49c）。"}
  - {target: 00596cf0, status: hypothesis, text: "- prior: `tmp/re/v661_attribute_skill_rows.md`（`FUN_00596cf0` の `0xFB9..0xFBF`）/ `tmp/re/v668_skillsmenu_scope.md`（ClassMenu ウィザード `0x5976B0` → SkillsMenu mode）/ `tmp/re/v678_skillsmenu_rows.md`（SkillsMenu 行）/ `tmp/re/v261_clas_service_flags.md`（`CLAS+0x60` bit0/bit1）/ `tmp/re/v277_re_port_bridge_map.md`（CLAS フィールド）/ `tmp/re/TODO_re49.md`（v538: `0x597340`↔`0x5973F0` の referrer 集計）。"}
  - {target: 0xB33A98, status: hypothesis, text: "- **#224**（SkillsMenu + ClassMenu ウィザードの移植 / `#RE` `#UI` `#chargen` `#spec`）: 本稿は ClassMenu の menu 定義・クラス行（ソース `[0xB33A98]+0x54`・名前昇順・`+0x60` bit0 フィルタ・テンプレート `class_template`・rect 50/250）・選択 UI（Done/Create）・ウィザード step 1..5 → SkillsMenu mode 2/1/0 の接続を与える。**行ラベルはデータ駆動のため、SkillsMenu のような固定 index→名前テーブルは存在しない**（移植時はクラス一覧を名前ソートして供給する）。U-1（自作クラスの特化/属性/技能の供給元）と U-2（`+0x60` bit0 の命名）の解決を先行させること。"}
値表: claims.tsv#38396-38513, targets.tsv

# v692 ClassMenu（`0x406`）の行定義（R9 / 採番 v692 / 効くチケット: **#224**）

- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 目的: `#224`（SkillsMenu + ClassMenu ウィザードの移植）。ClassMenu のメニュー定義・**クラス一覧の行**・選択 UI・ウィザード step と属性割り振り（SkillsMenu）の接続を EXE 命令から固定する。SkillsMenu 側は v678（`tmp/re/v678_skillsmenu_rows.md`）参照のみ。
- 来歴:
  - `[capstone]` = capstone 5.0.7（`uv run --with capstone python`）による PE `.text` 線形逆アセンブル＋生 E8/imm32 走査。probe `D:\re\v692_probe.py` / `v692_probe2.py` / `v692_probe3.py`（全 EXIT=0）、出力 `D:\re\out\v692_probe{,2,3}.txt`。本稿の EXE アドレスはすべてこれ。
  - `[esm]` = `D:\re\Oblivion.esm` 走査（読み取りのみ）。probe `D:\re\v692_esm.py` / `v692_esm2.py`、出力 `D:\re\out\v692_esm{,2}.txt`。
  - `[XML]` = BSA 抽出 `tools/BSAFileExtractor/extracted/menus/chargen/class_menu.xml`（591 行）。`D:\re\classes\` には未配置のため repo 側を正とした。
  - `[report]` = `docs/RE_EXE_REPORT.md` §3.2（trait 名→ID）/ §32.3（chargen メニュー widget 表）/ §34.3（menu id 表）/ §24.11 系（0xFA5 版数検査の型）。
  - `[prior]` = `tmp/re/v261_clas_service_flags.md`（`CLAS+0x60` bit0/bit1）/ `tmp/re/v277_re_port_bridge_map.md`（CLAS フィールド）/ `tmp/re/TODO_re49.md`（v538 の `0x597340` referrer 集計）/ `tmp/re/v661_attribute_skill_rows.md` / `tmp/re/v668_skillsmenu_scope.md`。
  - `[Ghidra:不可]` = 本セッションで GhidraMCP は未使用。**Ghidra 由来の根拠は 0 件**、全根拠 capstone＋ESM＋XML。
  - `%TEMP%` に成果物なし（probe・出力とも `D:\re\`）。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。各結論に「知り方」を散文で添える。範囲は半開区間。算術は python で検算（§8）。

---

## 事実

### 0. 骨子

- ClassMenu = menu id **`0x406`**、XML **`Data\Menus\Chargen\class_menu.xml`**、vtable **`0xA6B49C`**、getID **`FUN_00596CE0`**（`mov eax, 0x406; ret`）。
- クラス一覧の行は **一覧リスト `[TESDataHandler 0xB33A98]+0x54`** を走査して作る（`FUN_00597340`）。1 行 = テンプレート **`class_template`**（`0xA6B4E0`、XML `<id> 99`）を実体化した **`rect`（list item）**。行の**ラベルはクラス名（データ由来・静的テーブルではない）**。
- ClassMenu は **選択 UI（Done / Create）＋ウィザード本体**であり、**属性割り振り画面そのものは SkillsMenu（0x408）**。Create 押下 → step 1〜3 で **SkillsMenu の mode 2（特化）→ mode 1（属性 8）→ mode 0（技能 21）**を順に開き、step 4 = クラス名入力（TextEditMenu 0x41B）、step 5 = 確認。
- **属性/技能の行（v678）と ClassMenu のクラス行は別テンプレート・別 trait・別リストで、重複しない**（§陰性対照 N1）。

### 1. メニュー定義 `[確定(命令)+XML]`

| 項目 | 値 | 根拠 |
|---|---|---|
| getID | `FUN_00596CE0`（`0x596CE0`）: `mov eax, 0x406; ret` | `[capstone]` |
| vtable | `0xA6B49C`（ctor `0x596F20: mov dword ptr [esi], 0xa6b49c`、dtor `0x596C94`） | `[capstone]` |
| ctor | `FUN_00596EF0`（`0x596EF0`、`0x584640` 基底 init 後） | `[capstone]` |
| XML パス | `Data\Menus\Chargen\class_menu.xml`（文字列 `0xA6B53C`、push `0x597578`） | `[capstone]` |
| XML ロード | `0x59757D call 0x590420`（`FUN_00597540` 内、`ecx=[ui+0x68]`） | `[capstone]` |
| 失敗メッセージ | `Class Menu Creation Failed... Are your menu and art resources up to date?`（`0xA6B4F0`、push `0x5975F4`） | `[capstone]` |
| 種別検証 | `0x59759C call [edx+0x34]` → `0x59759E cmp eax, 0x406` | `[capstone]` |
| 必須タイル検査 | `0x5975E2`〜`0x5975F2`: `[edi+0x28]` / `[edi+0x2c]` / `[edi+0x30]` が 0 なら失敗表示 | `[capstone]` |
| 版数検査 | `0x597608 push 0xfa5`（stacking）を `fcomp [0xA69770]`(=6006.0f) と `fcomp [0xA69778]`(=102.0d) で照合 | `[capstone]` |

- 起動経路は **`FUN_00597540`（ShowClassMenu 実体）**。`0x57AA20`（ShowClassMenu ラッパ = `jmp 0x597540`）が `[0x505810]` から呼ばれる `[prior/s56]`。`0x5975B9`/`0x5975D8` の `0x9832e6` は RTTI cast（Tile / 0x406 型）。
- もう 1 つの入口 `FUN_005974E0`（`0x5974E0`）: 既存 menu 取得 → `0x5898f0` 実体化 → `0x578d70()` が `1` のときだけ builder `FUN_005973F0` を呼ぶ。`0x597526 mov dword ptr [esi+0x58], 0`（step リセット）。
- vtable 0xA6B49C の実スロット（probe3 実読。`vt+0x3C` 以降は文字列 `"%s %s?"`＝vtable は 15 slot で終端）:

| slot | 実体 | 役割 |
|---|---|---|
| +0x00 | `0x596FC0` | scalar deleting dtor |
| +0x04 | `0x5966B0` | （基底ハンドラ） |
| +0x0C | `0x596FE0` | **イベント: id 4(Done) / 0x63(99=行選択) / 5(Create)** |
| +0x10 | `0x597170` | 同系（id≥0x63 / 4 / 5） |
| +0x14 | `0x5971C0` | 同系（id≥0x63 → 詳細） |
| +0x28 | `0x596900` | — |
| **+0x2C** | **`0x5976B0`** | **ウィザード本体（step 分岐。§5）** |
| +0x34 | `0x596CE0` | **getID（0x406）** |
| +0x38 | `0x596980` | — |

### 2. クラス一覧の行（生成・ソース・順序・index→form）`[確定(命令)+esm]`

- 一覧ソースは **`[0xB33A98]+0x54`**（TESDataHandler のサブリスト）。`0x59734E mov eax, dword ptr [0xb33a98]` → `0x597357 add eax, 0x54`。
- **一覧再構築 `FUN_00597340`（`0x597340`）**（callers = `0x5974CA`, `0x597679`）:
  - `0x597346 mov ecx, [edi+0x28]; call 0x5893f0` → `class_list_pane` タイルの子を全破棄（`0x5893F0` = child list 走査→`vt[0](1)` destroy）。
  - `0x59736B mov esi,[eax]`（チェーン先頭）〜 `0x5973B3 mov eax,[edx+4]`（next）でチェーンを走査。
  - 有効判定 `0x597373 call 0x51bec0`（= `[node+0x60] & 1`）→ `test al; je skip`。**bit0 の立つノードだけが行になる**。
  - ラベル = `[node+0x1c]`（`0x59737C mov eax, [esi+0x1c]`、0 なら `0xA2F7EC`=空文字）。
  - 選択フラグ = `0x597388 cmp esi, [edi+0x3c]; setne cl; sub ecx,1; and ecx,2` → **選択行なら `2`、他は `0`**。
  - 行生成 `0x59739C call 0x5971e0`（引数 = 名前, node, idx, sel）。`ebx` が行 index（`0x5973A1 add ebx,1`）。
- **単一行 builder `FUN_005971E0`（`0x5971E0`、4 引数 `ret 0x10`）**:
  - `0x59720C push 0xa6b4e0` + `0x597218 call 0x585410` → **`class_template` を実体化**（`0x585410` はテンプレート名を `strcmp 0x98262d` で正引き）。失敗（`esi==0`）は `0x59731A xor eax,eax` で 0 を返す。
  - タイル名を `0x4028d0` で設定（`0x59722A`〜`0x597251` で **空白 `0x20` → `_` 0x5f 変換**、上限 0x100）。
  - trait 設定（§3）。
- **index → form 逆引き `FUN_00596BC0`（`0x596BC0`、呼び元 `0x5970F1`/`0x597181`）**: `0x596BC8 push 0xfaa; call 0x588bd0`（行の listindex を取得）→ `0x596BD2 call 0x9828c0`（float→int）→ `0x596BE1` からチェーンを走査し、**有効（`0x51bec0`）ノードを数えて `ebx == index` のノードを返す**（`0x596BE8`〜`0x596C07`）。
- **順序 = クラス名でソート済み**: 挿入 comparator `0x596C20`（`0x416650` の第 4 引数、`0x5974A9 push 0x596c20`）は両ノードの `[node+0x1c]`（0 なら `0xA2F7EC`）を取り `0x596C48 jmp 0x9836c9`（= `strcmp`）する。つまり **+0x54 は名前昇順リスト**。
- 親 `FUN_005973F0`（`0x5973F0`）は選択クラスを `player+0x654` に書き（`0x5973FA mov eax,[esi+0x3c]; 0x5973FD mov [ecx+0x654], eax`）、いったん `0x65C620` で +0x54 から外して `0x416650` で再挿入し（再ソート）、`0x5974C1 call 0x596cf0` → `0x5974CA call 0x597340(1)` で再構築する。caller は `0x597521` のみ。

> **注（index → ラベル id）**: SkillsMenu の行ラベルは静的な AV 名テーブル（v678 §5）だったが、**ClassMenu の行ラベルは TESClass の名前（データ）**であり、**EXE に index→名前の固定テーブルは存在しない**。index は「+0x54 の**有効ノード**（`+0x60` bit0）を名前昇順に数えた位置」で、名前は `[node+0x1c]` から来る。`[esm]` で `Oblivion.esm` の CLAS レコードは **111 件**（`v692_esm.txt`）だが、一覧に出るのはその部分集合（bit0 フィルタ）。→ **移植では「ロード済みクラスを名前に NULL 終端 strcmp でソートし、`+0x60` bit0 相当のフラグで絞る」を再現する**（名前の並びは静的定数にできない）。

### 3. クラス行の trait 全対応と rect `[確定(命令)+XML]`

`FUN_005971E0` が設定する trait（`0x588BD0`=float get / `0x58CEB0`=float set / `0x58CED0`=string set。`[report §3.2]` の `userN = 0xFAE + N` を使用）:

| 命令 | trait | 意味 | 値 |
|---|---|---|---|
| `0x597277 push 0xfaa` | `0xFAA` | `listindex` | 行 index（`arg3`）。`0x59726A fild` |
| `0x597282 push 0xfaf` | `0xFAF` | `user1` | **クラス名**（`arg1`、＝`[node+0x1c]`） |
| `0x5972B1 push 0xff0` | `0xFF0` | **`xdefault`**（userN ではない） | 選択行で `2.0`、他で `1.0`（`0x597303 fld1`） |
| `0x5972C5 push 0xfb0` | `0xFB0` | `user2` | **selected**（選択行 `2.0` / 他 `1.0`） |
| `0x5972E5 push 0xfc3` | `0xFC3` | `user21` | **class の画像パス** `[node+0x30]`（選択行のみ設定、0 なら空） |

- `0x597292 cmp edi, [ebx+0x40]` で「その行が現在のクラス（`[menu+0x40]`）か」を判定し、一致すると `0x597297 mov [ebx+0x34], esi`（選択行タイルを `menu+0x34` に保存）。
- 行の rect `[XML]`（`<template name="class_template">` → `<rect name="class_template">`）:

| 項目 | 値 |
|---|---|
| id | `99` |
| target / locus / clips | `true` / `true` / `true` |
| repeatvertical | `true` |
| width | `parent().width`（= `class_list_window` の 250） |
| height | `50` |
| x | `0` |
| y | `me().listindex * 50` |
| 入力 | `xdefault true` / `xlist xitem` / `xup prev` / `xdown next` / `xscroll = listindex − ceil(user8/2) + 1` |
| user1 / user2 | 名前 / selected |

- 行の子 `[XML]`: `class_template_name`（text、`string = parent().user1`、font 1、x=10、wrapwidth = parent.width−10、色 rgb(0,34,120)）、`class_selected`（image `Menus\Inventory\inv_equiped_marker_1.dds`、`visible = parent().user2`）、`class_mouseover_marker` / `_2`（`Menus\dialog\dialog_selection_full.dds` / `dialog\dialog_selection_cut.dds`）。
- **行 widget = `rect`（list item）で button / toggle / slider ではない**（SkillsMenu 行と同じく `rect`）。クラス行に checkbox/toggle は無い。

### 4. 詳細パネル（同一ページ右側）の trait 全対応＝**index → ラベル id の静的対応** `[確定(命令)+XML]`

選択クラスの内訳（特化 + 得意属性 2 + 主要技能 7）を出す builder が **`FUN_00596CF0`（`0x596CF0`、1 引数。0 なら `[menu+0x3c]` を使う）**。callers = `0x597121`（クリック）, `0x597189`, `0x5971C9`, `0x5974C1`（builder）, `0x597682`。

| 命令 | trait | userN | 内容 | 供給元 |
|---|---|---|---|---|
| `0x596D23 lea ecx,[ebp-0xa]`+`0x596D26 push ecx`（ebp=0xFB9+i → 0xFAF+i、i=0..6） | `0xFAF..0xFB5` | user1..7 | **主要技能 7 の名前** | `0x51bf00(class,i)`→`0x52e800(av)` |
| `0x596D4F push 0xfb9+i`（ebp=0xFB9+i） | `0xFB9..0xFBF` | user11..17 | **主要技能 7 の AV 値** | `0x51bf00(class,i)`（float） |
| `0x596D71 push 0xfb6` | `0xFB6` | user8 | **特化名** | `0x6ecc80(class)`→`0x52e7e0` |
| `0x596D95 push 0xfc0` | `0xFC0` | user18 | 特化値 | `0x6ecc80(class)`（float） |
| `0x596DB3 push 0xfb7` | `0xFB7` | user9 | **得意属性 1 の名前** | `0x780f70(class)`→`0x51be50` |
| `0x596DD7 push 0xfc1` | `0xFC1` | user19 | 得意属性 1 の値 | `0x780f70(class)`（float） |
| `0x596DF5 push 0xfb8` | `0xFB8` | user10 | **得意属性 2 の名前** | `0x422de0(class)`→`0x51be50` |
| `0x596E19 push 0xfc2` | `0xFC2` | user20 | 得意属性 2 の値 | `0x422de0(class)`（float） |
| `0x596E34 push 0xfc3` | `0xFC3` | user21 | **画像パス** | `[class+0x30]`（0 なら `0xA2F7EC`） |

- 上記は XML の `<user11>..<user20> <!-- corresponding actor values for user 1-10 -->`（L22–31）と一致。`class_data_layout` の `*_text` は `ClassMenu.user1..user10`、`class_picture` は `ClassMenu.user21` を表示する `[XML]`。
- その後 `0x596E3E mov eax,[edi+0x28]`（=`class_list_pane`）→ `0x596E41 mov ebx,[eax+0x34]`（子リスト）を走査し、各 class 行タイルの `0xFB0`(user2, selected) を、`[edi+0x44]`（選択 index）と一致する行だけ `2.0`（`0x596E7C`）／他 `1.0`（`0x596EC9`）に更新する（＝クリック後の選択マーカー更新）。
- **主要技能の供給元**: `0x51BF00(class, i)` = `class+0x44+i*4` の AV 値、`0x51C0F0(class, i, av)` = その書き込み（`0x51C0F0: mov [ecx+edx*4+0x44], eax`、`0x51C0F7 lea edx,[eax-0xc]; cmp edx,0x14; ja skip` → **AV は 0x0C..0x20（21 技能）のみ受理**）。

### 5. 選択 UI と確定 `[確定(命令)]`

- **行クリック** → handler `FUN_00596FE0`（vtable +0x0C）の `id == 0x63`（99 = 行テンプレ rect id）分岐:
  - `0x5970D4 fld [0xa379b4]`(=2.0) → `0x5970E2 push 0xfb0`（クリック行の user2=2.0）。
  - `0x5970EE push edi; mov ecx,esi; call 0x596bc0` → **行の listindex からクラス form を逆引き**。
  - `ebx`（クラス）≠0 のとき: 効果音 `0x57de50(0xb)` → `0x597106 push 0xfaa`（listindex）→ `0x597112 call 0x9828c0`（ftol）→ **`0x59711B mov [esi+0x44], eax`（選択 index）**、**`0x59711E mov [esi+0x3c], ebx`（選択クラス form）**、`0x597121 call 0x596cf0`（詳細再描画）。
- **Done ボタン（id 4）** → `FUN_00596FE0` の `id==4` 分岐（`0x59700F jne` の else）:
  - 確認文字列を `0x402e30` で `"%s %s?"`（`0xA6B4D8`）に整形（冠詞は `0xB38660`/`0xB38668`、先頭が母音 `a/e/i/o/u` なら後者）。
  - `0x5970AC call 0x579c10`（`arg = 0x596a00` コールバック、`arg=1`）。→ 確定 OK で **`FUN_00596A00`（`0x596A00`）が選択クラスを適用**:
    - `0x596A3B call 0x578d70`（stage バイト消費）が `2` のときだけ進む（`0x596A40 cmp al,2; jne return`）。
    - `0x596A48 cmp [esi+0x3c], 0; je` → **未選択なら適用せず終了**。
    - `0x596AD8 mov ecx,[esi+0x3c]; 0x596ADB mov [ebp+0x104], ecx`（プレイヤーへ選択クラス設定）、`0x5222d0`・`0x65fbb0`・`0x65d610`・`0x66c200` 等で確定処理、近接メニューを再構成（`0x5b3760` = MagicMenu, `0x5dcb70` = StatsMenu）。
- **Create ボタン（id 5）** → `FUN_00596FE0` の `id==5` 分岐（`0x59713B`）: 効果音 `0x57de50(1)` → **`0x59714C mov [esi+0x58], 1`（step=1）** → `0x597153 call 0x584740`（メニュー表示/活性化ヘルパ）。
- **マウスオーバー系** `FUN_00597170`（+0x10）: `id >= 0x63` で詳細更新＋音、`id∈{4,5}` で音。`FUN_005971C0`（+0x14）: `id >= 0x63` で `FUN_00596cf0(0)`。
- **確定の二重経路の切り分け** = `0x578d70()` の返り値: `0x578D70` は `[0x582160(0,1)+0xB0]` のバイトを読み、`0xFF` に**消費**して返す（stage バイト）。Done 経路は `==2`、Create 完了経路 `FUN_005974E0` は `==1` を見る。→ **「既存クラスを選ぶ（Done）」と「自作クラスを作る（Create→ウィザード）」がこの stage で分岐**。

### 6. ウィザード `FUN_005976B0`（vtable +0x2C）と属性割り振り接続 `[確定(命令)]`

- step 保存 = `[esi+0x58]`。分岐 `0x59776A mov eax,[esi+0x58]; add eax,-1; cmp eax,4; ja 0x5978a4; jmp [eax*4+0x5978b8]`。
- **jump table `0x5978B8`（5 dword、実読）**: `[0x597780, 0x5977A2, 0x5977C4, 0x5977E5, 0x59781A]`。

| step | 命令 | 動作 |
|---|---|---|
| 0 | （`add eax,-1` → `ja`） | クラス一覧ページ（ウィザード前） |
| **1** | `0x597780 mov eax,[esi+0x50]; push 2; push eax; call 0x5d6390` | **SkillsMenu mode 2（特化 3）**、context = `[esi+0x50]` |
| **2** | `0x5977A2 mov ecx,[esi+0x4c]; push 1; push ecx; call 0x5d6390` | **SkillsMenu mode 1（属性 8）**、context = `[esi+0x4c]` |
| **3** | `0x5977C4 mov edx,[esi+0x48]; push 0; push edx; call 0x5d6390` | **SkillsMenu mode 0（技能 21）**、context = `[esi+0x48]` |
| **4** | `0x5977E5 ... push esi([esi+0x40]+0x18 name); push [0xb38658]; call 0x5dcf20` | **TextEditMenu（0x41B）= クラス名入力** |
| **5** | `0x59781A ... call 0x579c10`（`arg=0x5974e0` コールバック） | **確認ダイアログ**。OK → `FUN_005974E0` が `FUN_005973F0` でクラス確定 |

- **属性割り振りとの接続**: Create（id 5）で `step=1` になり、次の入力から step 1/2/3 が **`0x5d6390`（SkillsMenu builder）** を mode 2/1/0 で呼ぶ。SkillsMenu 側の行集合（特化 3 / 属性 8 / 技能 21）と AV 添字は v678 §1・§5 のとおり。→ **ClassMenu は「クラス一覧＋詳細＋ウィザード進行」を持ち、属性/技能の選択そのものは SkillsMenu に委譲**。
- step の前進/後退は同 handler 内: `0x597761 add dword ptr [esi+0x58], 1`（前進。TextEditMenu から戻って名前 `[0xB3B738]` が非空のとき）／`0x597767 add dword ptr [esi+0x58], edi`（edi=-1。名前が空のとき戻す）。TextEditMenu 活性中は `0x5976E5 mov byte ptr [0xb3b274], 1` を立てて return。
- クラス確定 `FUN_005973F0`（`0x5973F0`）が自作クラス form `[esi+0x40]` に書き込む内容:
  - `0x59741A`〜`0x597435`: `[esi+0x40]+0x30` = `[選択+0x30]`（画像）／`0x59746D`: `[esi+0x40]+0x1c` = `[esi+0x84]`（**入力したクラス名**）／`0x597440 call 0x60e0d0`（`[esi+0x5c]`）／`0x59744D call 0x51c0d0`（`[esi+0x60]`）／`0x597459 call 0x51c0e0`（`[esi+0x64]`）＝特化＋得意属性 2。
  - `0x597477`〜`0x59748C` の 7 回ループ: `0x51c0f0([esi+0x40], edi, [esi+0x68+edi*4])` ＝ **主要技能 7 を class+0x44 配列へ**（`[esi+0x68..0x80]`）。
  - `0x597492 call 0x65c620`（+0x54 から除去）→ `0x5974B2 call 0x416650`（名前順再挿入）→ `0x5974B7 [esi+0x3c]=[esi+0x40]` → `0x5974C1 call 0x596cf0`（詳細）→ `0x5974CA call 0x597340`（再構築）。

### 7. ページ送りと境界 `[確定(命令)+XML]`

- **ページ送り = ウィザード step**（§6）。ClassMenu 自身にタブは無い（SkillsMenu も同様。v678 §8）。
- **一覧は縦スクロール**: `[XML]` `class_list_window.height = 600`、行 `class_template.height = 50`。`class_list_scroll_bar`（id 2、`vertical_scroll.xml` include）:

| 値 | XML | 計算（python 検算 §8） |
|---|---|---|
| 同時表示行数 | `user8 = 12` | `600 / 50 = 12` |
| 最大スクロール | `user2 = class_list_pane.childcount − 12` | `childcount − 12` |
| 矢印ステップ | `user3 = 1` | 1 行 |
| バー ステップ | `user4 = 11` | 11 行 |
| 行 i の y | `y = me().listindex * 50` | `i × 50`（i=11 で 550） |

- リストの行数上限は一覧（有効クラス数）で可変。区切り行・見出し行は持たない（テンプレートは 1 種 `class_template` のみ）。詳細パネルはリストではなく固定 text（`class_data_layout`）。
- **クラス一覧が空のとき**: `FUN_00597340` のチェーン走査が 1 回も成立せず**行 0 件**（`0x59736D test esi,esi; je`）。このとき `[menu+0x3c]`=0（未選択）となり、`FUN_00596CF0` は arg=0→`[menu+0x3c]`=0 で内訳が空、`FUN_00596A00` は `0x596A48 cmp [esi+0x3c],0; je` で**適用せず return**（クラッシュしない）。

### 8. 検算（python）

```
userN = 0xFAE + N : 0xFAF=user1 / 0xFB0=user2 / 0xFB6=user8 / 0xFC3=user21 (一致, 0xFF0=xdefault は user 域外)
class_list_window.height/row.height = 600/50 = 12.0 -> visible=12
scroll max = childcount - 12 ; row y = i*50 (i=11 -> 550)
jump table 0x5978B8: [0x597780,0x5977A2,0x5977C4,0x5977E5,0x59781A] (5 entries = step1..5)
ESM CLAS total = 111 ; ClassMenu rows = subset passing [class+0x60] bit0
```

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| ClassMenu の menu id / vtable / XML | `0x406` / `0xA6B49C` / `Data\Menus\Chargen\class_menu.xml` | `[capstone]` |
| builder / getID | builder `FUN_005973F0`（`0x5973F0`）、getID `FUN_00596CE0`（`0x406`） | `[capstone]` |
| クラス行のソース | `[0xB33A98]+0x54` の有効ノード（`[node+0x60]` bit0）、名前昇順 | `[capstone/prior]` |
| クラス行の widget 種類 | `rect`（list item、id 99、target=true）。button/toggle/slider ではない | `[XML/capstone]` |
| クラス行の rect | height 50 / width 250 / y = listindex×50 / id 99 | `[XML]` |
| index → ラベル id | `0xFAA`(listindex) → 行 index、`0xFAF`(user1) → クラス名。**固定テーブル無し**（データ由来） | `[capstone/esm]` |
| index → form 逆引き | `FUN_00596BC0`: listindex を `0x9828c0` で int 化し、有効ノードを数えて一致ノードを返す | `[capstone]` |
| 選択行の識別 | 選択行 = `0xFB0`(user2)=2.0、他=1.0。選択 index は `[menu+0x44]`、選択 form は `[menu+0x3c]` | `[capstone/XML]` |
| 選択の確定 | Done（id4）→ `"%s %s?"` 確認→`FUN_00596A00`（stage==2）／Create（id5）→ step=1 でウィザード | `[capstone]` |
| 詳細パネル | user1..7=主要技能名、user8=特化、user9-10=得意属性、user11-20=対応 AV、user21=画像 | `[capstone/report §3.2]` |
| ウィザード位置 | vtable +0x2C = `FUN_005976B0`。step1/2/3 → SkillsMenu mode 2/1/0、step4=名前、step5=確認 | `[capstone/v661/v678]` |
| ページ送り | ウィザード step。ClassMenu 内タブ無し | `[capstone]` |
| 一覧の送り | 縦スクロールのみ。同時 12 行、max = childcount−12 | `[XML]` + python |

---

## 陰性対照

- **N1（ClassMenu のクラス行と v678 の技能行が重複しない）** `[確定(命令)]`:
  - 行テンプレートが別: ClassMenu 行 = **`class_template`（`0xA6B4E0`。imm32 参照は `0x59720C` の 1 件のみ）**、SkillsMenu 行 = **`chargen_skill_template`（`0xA6D758`。参照は `0x5D6295` の 1 件のみ）**。両者は別文字列・別 `<template name>`（`class_menu.xml` L478 / `skills_menu.xml` L522）。
  - 行ラベルが別: ClassMenu = **クラス名**（TESClass、動的）、SkillsMenu = **AV 名**（`Armorer..Speechcraft` / `Strength..Luck`）。集合として重複 0 件。
  - データ源が別: ClassMenu = `[0xB33A98]+0x54`（クラス一覧）、SkillsMenu = AV 添字（`0x0C..0x20` / `0x00..0x07`）と星座 `[0xB33A98]+0x8C`。
  - 行 trait が別: ClassMenu 行 = `0xFAA`/`0xFAF`/`0xFB0`/`0xFF0`/`0xFC3`、SkillsMenu 行 = `0xFAA`/`0xFAF`/`0xFB0`(=AV 添字)/`0xFB1`(selected)。→ 同一メニューの行集合ではない。
- **N2（クラス一覧が空のときの表示）** `[確定(命令)]`: 一覧チェーンが空なら `FUN_00597340` は行を 1 つも作らず（`0x59736D test esi,esi; je 0x5973be`）、`FUN_00596CF0` は arg=0→`[menu+0x3c]`=0 で空、`FUN_00596A00` は `0x596A48 cmp [esi+0x3c],0; je` で**適用せず return**。→ **空一覧・未選択でもクラッシュせず、行 0 件 + 適用なし**。これは SkillsMenu の「mode で行数固定（21/8/3）」とは対照的（ClassMenu の行数はデータ依存）。
- **N3（index→名前が静的でない）** `[確定(esm)]`: SkillsMenu は AV 名テーブル `0xB0A1A8` 由来の固定 21 名だが、`Oblivion.esm` の CLAS は **111 件**で、ClassMenu は `[node+0x60]` bit0 で絞る部分集合。→ **EXE に固定 index→クラス名テーブルは無い**（データ駆動であることの陰性対照）。
- **N4（版数検査の型が ContainerMenu と同一）** `[確定(命令)+report]`: `0x597608 push 0xfa5` を `fcomp [0xA69770]`(6006.0f) と `fcomp [0xA69778]`(102.0d) で照合する形は `§24.11`（ContainerMenu 等）と同型の「stacking 版数ゲート」。→ ClassMenu も同一 versioning 機構に乗る。

---

## 未確定

- **U-1**: `[esi+0x5c]` / `[esi+0x60]` / `[esi+0x64]` / `[esi+0x68..0x80]`（自作クラスの特化・得意属性 2・主要技能 7 の供給元）を**書き込む**命令を本稿では特定していない（ctor では -1 初期化のみ。`0x596F8A`〜`0x596F9C`）。SkillsMenu ウィザードの戻り（context `[esi+0x48/0x4c/0x50]`）経由と推定するが、書き込み site の実読は未実施。`[部分確定]`
- **U-2**: `[node+0x60]` bit0 の意味。`[prior/v261]` は「Autocalcs 系フラグ（bit0）／Guard クラスフラグ（bit1）」とし、bit0 の名称は未確定とする。本稿は「bit0 が立つノードだけが一覧に出る」という**機械的事実**だけ確定している。bit0 の命名・ロード時の設定 site は `[未確定]`。
- **U-3**: `[0xB33A98]+0x54` が「TESDataHandler の全クラスリスト」か「プレイヤー選択可クラス専用リスト」かの区別。`[prior/v538]` の包装サイト表は `+0x54: 416650×1, 65C620×1`（すべて ClassMenu 側 referrer）で、外部からの充填 site は本稿では見つけていない。`[部分確定]`
- **U-4**: `0x578d70` の stage バイト `[0x582160(0,1)+0xB0]` を `1`/`2` に設定する実体（Create 完了 / Done 経路の識別子）。`0x578D70` は読み＋`0xFF` リセットのみ実読。設定元は未追跡。`[未確定]`
- **U-5**: 自作クラス確定後 `FUN_00596A00` が呼ぶ `0x5222d0` / `0x65fbb0` / `0x65d610` / `0x66c200` の役割（クラス適用＋関連システム再構成）の詳細。`[部分確定]`

---

## 参照（capstone 実読／XML／ESM／report／prior）

- 関数: getID `FUN_00596CE0`（`0x596CE0`）、ctor `FUN_00596EF0`（`0x596EF0`）、dtor `FUN_00596C70`/`FUN_00596FC0`、ShowClassMenu `FUN_00597540`（`0x597540`）、入口 `FUN_005974E0`（`0x5974E0`）、builder `FUN_005973F0`（`0x5973F0`）、一覧再構築 `FUN_00597340`（`0x597340`）、行 builder `FUN_005971E0`（`0x5971E0`）、詳細 `FUN_00596CF0`（`0x596CF0`）、index 逆引き `FUN_00596BC0`（`0x596BC0`）、クリック/Done/Create handler `FUN_00596FE0`（`0x596FE0`）、適用 `FUN_00596A00`（`0x596A00`）、ウィザード `FUN_005976B0`（`0x5976B0`）、comparator `0x596C20`、テンプレ正引き `0x585410`（`strcmp 0x98262d`）、trait 述語 `0x51BEC0`（bit0）/`0x51BEF0`（bit1）/`0x51BED0`（bit0 set）、クラス主要技能 get/set `0x51BF00`/`0x51C0F0`、特化/属性 get `0x6ECC80`/`0x780F70`/`0x422DE0`。
- trait: `0x588BD0`（float get）/`0x58CEB0`（float set）/`0x58CED0`（string set）、`0xFAA`=listindex、`0xFAF..0xFB5`=user1..7、`0xFB6`=user8、`0xFB7`=user9、`0xFB8`=user10、`0xFB9..0xFBF`=user11..17、`0xFC0..0xFC2`=user18..20、`0xFC3`=user21、`0xFF0`=xdefault。
- データ/文字列: `0xA6B49C`（vtable）、`0xA6B53C`（`Data\Menus\Chargen\class_menu.xml`）、`0xA6B4E0`（`class_template`）、`0xA6B4F0`（失敗メッセージ）、`0xA6B4D8`（`"%s %s?"`）、`0xA6B560`（`"%s %s %s?"`）、`0xA2F7EC`（空文字列）、`0xA379B4`（float 2.0）、`0xA69770`（float 6006.0）/`0xA69778`（double 102.0）、`0xB33A98`（データハンドラルート）、`0xB333C4`（player）、`0xB38628`/`0xB38648`/`0xB38650`/`0xB38658`/`0xB38660`/`0xB38668`（GMST スロット、BSS）、`0xB37C88`（README: 既定クラス formID スロット）、`0xB3B274`（TextEditMenu フラグ）/`0xB3B738`（入力文字列）。
- jump table: `0x5978B8`（5 dword = step1..5）。
- probe/出力: `D:\re\v692_probe.py`→`out\v692_probe.txt`、`v692_probe2.py`→`out\v692_probe2.txt`、`v692_probe3.py`→`out\v692_probe3.txt`、`v692_esm.py`→`out\v692_esm.txt`、`v692_esm2.py`→`out\v692_esm2.txt`。
- XML: `tools/BSAFileExtractor/extracted/menus/chargen/class_menu.xml`（591 行。`class_template` L478-590、`class_list_window` L104-146、`class_list_scroll_bar` L70-100、`class_data_layout` L170-418）。
- ESM: `D:\re\Oblivion.esm`（CLAS 111 件、名前一覧 `out\v692_esm.txt` / `out\v692_esm2.txt`）。
- report: `docs/RE_EXE_REPORT.md` §3.2（trait 名→ID）/ §32.3（ClassMenu widget 表）/ §34.3（menu id 0x406 = ClassMenu, vtable 00a6b49c）。
- prior: `tmp/re/v661_attribute_skill_rows.md`（`FUN_00596cf0` の `0xFB9..0xFBF`）/ `tmp/re/v668_skillsmenu_scope.md`（ClassMenu ウィザード `0x5976B0` → SkillsMenu mode）/ `tmp/re/v678_skillsmenu_rows.md`（SkillsMenu 行）/ `tmp/re/v261_clas_service_flags.md`（`CLAS+0x60` bit0/bit1）/ `tmp/re/v277_re_port_bridge_map.md`（CLAS フィールド）/ `tmp/re/TODO_re49.md`（v538: `0x597340`↔`0x5973F0` の referrer 集計）。

### 効くチケット

- **#224**（SkillsMenu + ClassMenu ウィザードの移植 / `#RE` `#UI` `#chargen` `#spec`）: 本稿は ClassMenu の menu 定義・クラス行（ソース `[0xB33A98]+0x54`・名前昇順・`+0x60` bit0 フィルタ・テンプレート `class_template`・rect 50/250）・選択 UI（Done/Create）・ウィザード step 1..5 → SkillsMenu mode 2/1/0 の接続を与える。**行ラベルはデータ駆動のため、SkillsMenu のような固定 index→名前テーブルは存在しない**（移植時はクラス一覧を名前ソートして供給する）。U-1（自作クラスの特化/属性/技能の供給元）と U-2（`+0x60` bit0 の命名）の解決を先行させること。
- 前提: `#217` + `v661` / `v668` / `v678`（SkillsMenu 行）。
