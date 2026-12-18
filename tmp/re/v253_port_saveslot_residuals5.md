id: v253
title: v253_port_saveslot_residuals5.md — 移植セーブ経路残点第5束（R-1..R-3 裁定＋v248 訂正ドラフト2件）
claim: 判定: 【解明】slot5 = 「マップノード割当フック（AllocateNode）」、slot6 = 「マップノード回収フック（DeallocateNode）」。
status: confirmed
kind: 裁定
targets: 0x310, 0x30C, 0xFA5, 0xFAB, 0x5024A4, 0x4F0F60, 0x502435, 0xA69768, 0xA69778, 0xfa2, 0x44D810, 0x44D880
evidence: 確定, 未確定
created: 2026-11-03
split: none
claims:
  - {target: 0x4F0F60, status: hypothesis, text: "削除／デストラクタ走査でノードを返す口（slot6）が純粋仮想化されており、具象側の 0x4F0F60/0x4B2ED0 は"}
  - {target: 0xB33EAC, status: hypothesis, text: "エンジン共通の **12B ノードプール**（グローバルフリーリスト `[0xB33EAC]`、CS `0xB33F00`、"}
  - {target: 0xC, status: hypothesis, text: "一括補充 2048 ノード = `new(0xC*0x800)`）への pop / push として実装されている。"}
  - {target: 0x452730, status: hypothesis, text: "1. slot1 hash（`call [vtable+4]`）→ slot2 keyeq でチェーン走査（`0x452730..0x452747`）。"}
  - {target: 0x45274B, status: hypothesis, text: "2. 未登録時 **`0x45274B: mov edx,[eax+0x14]` → `0x452750: call edx` ＝ slot5 呼び**（引数ゼロ、ecx=this）。"}
  - {target: 0x45275B, status: hypothesis, text: "3. **`0x45275B: mov edx,[eax+0xC]` → push 値／ノード／キー → `call edx` ＝ slot3 setter**（`ret 0xC`）で"}
  - {target: 0xC, status: hypothesis, text: "`node+4=key, node+8=data` を書かせ、`[node]=旧バケット頭; bucket[hash]=node; [this+0xC]++`（要素数）。"}
  - {target: 007C2A40, status: hypothesis, text: "- **map dtor `FUN_007C2A40`**（vtable_B slot0 の 0x584470 が呼ぶ汎用クリア）:"}
  - {target: 0x7C2A6F, status: hypothesis, text: "バケット全走査で各ノードに対し **`0x7C2A6F: call [eax+0x10]`＝slot4 cleanup（POD では `ret 4` の no-op）** の後、"}
  - {target: 0x7C2A79, status: hypothesis, text: "**`0x7C2A79: mov edx,[eax+0x18]` → `0x7C2A7F: call edx` ＝ slot6 呼び**（push ノード）。最後に `[this+0xC]=0`。"}
  - {target: 0x4F0F60, status: hypothesis, text: "- slot5 thunk `0x4F0F60`: `add ecx,0xC; jmp 0x44D810`（int3 パディング付きのコンパイラ生成 thunk）。"}
  - {target: 0x4B2ED0, status: hypothesis, text: "- slot6 thunk `0x4B2ED0`: `mov eax,[esp+4]; mov dword[eax+8],0; mov [esp+4],eax; add ecx,0xC; jmp 0x44D880`"}
  - {target: 0x44D810, status: hypothesis, text: "- プール割当 `0x44D810`: `EnterCriticalSection(0xB33F00)` → `GetCurrentThreadId()` を `[0xB33F78]`、再入計数を"}
  - {target: 0xB33F7C, status: hypothesis, text: "`[0xB33F7C]` に記録 → フリーリスト頭 `esi=[0xB33EAC]`。空なら **補充 `0x44D770`**（`[0xB0686C]=0x800`=2048 ノード"}
  - {target: 0x6000, status: hypothesis, text: "× 12B を 1 ブロック `new(0x6000)` で確保し 12B 刻みで next を直結、旧ブロック群は `[0xB33EA8]` 連鎖で保持。"}
  - {target: 0x44D880, status: hypothesis, text: "- プール回収 `0x44D880`: 引数ノードの `node[1]=0; node[0]=旧頭; [0xB33EAC]=node` ＝ **先頭へ push**。"}
  - {target: 0xC, status: hypothesis, text: "- 両関数とも**調整後の ecx（this+0xC）は一切読まない**（グローバルプールのみ使用）。`add ecx,0xC` は"}
  - {target: 0xC, status: hypothesis, text: "テンプレート由来の習慣的 this 調整で動作上 inert（NiTMapBase の +0xC は要素数フィールドであり、"}
  - {target: 0x7ABDED, status: hypothesis, text: "- プールの直接共有者（E8 走査で各 1 箇所）: `0x7ABDED`（ intrusive な 12B ノード生成側）と"}
  - {target: 0x7C31C7, status: hypothesis, text: "`0x7C31C7`（`lea ecx,[ebx+0xC]` で同プール回収を直呼び）— 他コンテナも同一 12B ノードプールを使う"}
  - {target: 0x4F0F60, status: hypothesis, text: "- .rdata 全体で dword `0x4F0F60` を含むスロットは **176 箇所**、`0x4B2ED0` は **132 箇所**"}
  - {target: 0xA3840C, status: hypothesis, text: "（例 `0xA3840C/0xA38D20/0xA3A280../0xA3AAAC/0xA3BDEC..`）。つまり **NiTMapBase 系 vtable の大半が同一の"}
  - {target: 0xA3904C, status: hypothesis, text: "- 抽象側（`0xA3904C`/`0xA69688`/`0xA696A8`）の slot5/6 が `_purecall` を置換できないことと、"}
  - {target: 0xA3AA98, status: hypothesis, text: "具象側（`0xA3AA98` を含む 176 系）が必ずこのペアを持つことは表裏一体。v250 §4 の「呼べば R6025 で abort」は"}
  - {target: 0xB13948, status: hypothesis, text: "**Insert/dtor が実際にこの2本を呼ぶ**ことを示す本節で補強完了（基底名義の静的オブジェクト 0xB13948/0xB1395C が"}
  - {target: 0x6A9060, status: hypothesis, text: "- 7 スロットの意味名（機能名・裁定）: `[0]` dtor / `[1]` hash（**ポインタ値そのものの mod**。char* 版 0x6A9060 も"}
  - {target: 0x763E80, status: hypothesis, text: "文字列比較でなくポインタ同一の keyeq 0x763E80 と対になっており、キーは文字列内容ではなくポインタ値で管理）/"}
  - {target: 0xA69768, status: hypothesis, text: "**判定: 【解明（名称の実体はデータファイル側のみ残る）】qword `0xA69768`/`0xA69778` は double の **103.0 / 102.0**"}
  - {target: 0xFA5, status: hypothesis, text: "（実測）であり、`0xFA5(4005)`/`0xFAB(4011)` は「代替 ID」ではなく **TileMenu+0x18 の設定パラメータツリーの u16 キー"}
  - {target: 0x14, status: hypothesis, text: "**値 ≤ 103.0 のときだけ** ②内部メニューの slot13（ID）を `[inner+0x14]` へミラーし、③`FUN_00584980` が算出した"}
  - {target: 0xFA5, status: hypothesis, text: "v250 §1-3 の「ID を 0xFA5/0xFAB 系の代替 ID へ補正」は誤りで、**「しきいゲート付きのパラメータ 4011 書込」**"}
  - {target: 0xA69768, status: hypothesis, text: "- qword 実測: `[0xA69768] = 103.0d`、`[0xA69778] = 102.0d`。近傍に float `6006.0f@0xA69770` / `6007.0f@0xA69764`"}
  - {target: 0xA69758, status: hypothesis, text: "直前 0xA69758 は文字列 `'menu.xml'`（0xA69748 `'harGen\\race_sex_menu.xml'` の末尾部分）— **この定数群は"}
  - {target: 00588BD0, status: hypothesis, text: "- ゲッター `FUN_00588BD0(code)`（ecx=this）: `[this+0x18]` を根とする探索木を歩き、ノード `entry+0x18`（u16 code）で"}
  - {target: 0058B220, status: hypothesis, text: "- 探索/生成 `FUN_0058B220(code)`（呼出し 19 箇所・0x58C2xx〜0x58E7xx のパラメータアクセサ帯に集中）:"}
  - {target: 0x1C, status: hypothesis, text: "無ければ `new(0x1C)` エントリを木へ挿入。**エントリ = 28B = {+0 子ポインタ, +4 float 値, +8 名前行,"}
  - {target: 0x18, status: hypothesis, text: "+0x18 u16 code, +0x1A dirty byte}**。"}
  - {target: 0xFDE, status: hypothesis, text: "（値書込 + dirty 化 + code≠0xFDE のとき変更通知 `0x588930`/再適用 `0x58BEE0`。code 0xFDE=4062 は例外扱い）。"}
  - {target: 0x591CB6, status: hypothesis, text: "- `0x591CB6..CC5`: `push 0xfa5; call 0x588bd0; fcomp qword[0xa69778]; test ah,0x44; jnp → 0x591CEB`"}
  - {target: 0x591CD2, status: hypothesis, text: "- `0x591CD2..CE9`: 再取得し `fcomp qword[0xa69768]; jp → 0x591D0F` — **val > 103.0/NaN** で書込スキップ、"}
  - {target: 0x591CEB, status: hypothesis, text: "- 書込経路 `0x591CEB..`: `[edi+0x20]=ID` の後に続き **`mov [edi+0x14],eax`**（ID ミラー）→"}
  - {target: 0x584980, status: hypothesis, text: "`call 0x584980` → `push 0xfab; call 0x58ceb0`（パラメータ 4011 へ float 保存）→ 0x591D0F の通常登録へ合流。"}
  - {target: 0x591D0F, status: hypothesis, text: "- 合流後 `0x591D0F..`: `SetAt(ebx−0x3E9, &esi)` ＝ v250 §1 の登録本体（**ebx はゲートで変化しない**）。"}
  - {target: 00584980, status: hypothesis, text: "- `FUN_00584980`（レイアウト float 算出、`v253_scan4` D / `v253_scan5` B）: `0x582160(0,1)` の UI ルート子列表を"}
  - {target: 0x400, status: hypothesis, text: "walk し、スロット 13 の ID が **0x400(1024)** の窓の子範囲を max 採集 → 末尾 `call 0x9828C0`（float→int）→"}
  - {target: 0xA3F3E8, status: hypothesis, text: "**`fcom double[0xA3F3E8]=10.0` で下限クランプ（未満なら float `[0xA31C80]=10.0f` へ差替え）→"}
  - {target: 0xA309F0, status: hypothesis, text: "`fadd double[0xA309F0]=100.0`** ＝ 「コンテンツ max 範囲(下限10) + 余白100」の px 値。"}
  - {target: 0xFA5, status: hypothesis, text: "- **[確定]** 0xFA5/0xFAB はメニュー ID 空間（999..1049）や type code（4001..4014 の `push 0xfa2` 引数）とは別系列の"}
  - {target: 0xA69740, status: hypothesis, text: "（`Menus\\...\\menu.xml`, `CharGen\\race_sex_menu.xml` — 0xA69740 帯の文字列が同機構の存在を裏付け）に依存。"}
  - {target: 0xfa2, status: hypothesis, text: "- 補足（副次観測・[確定]）: 2 つ目の `push 0xfa2` 呼出点 0x58A9A6 は TileMenu ctor 系の **メニュー項目テーブル"}
  - {target: 0xA6A5EC, status: hypothesis, text: "登録関数**（`push 0xA6A5EC 文字列; push 0x7D6(2006) → call 0x58A0A0` を多数並べた後）で、項目 ID 群（2006/2027/3002..）"}
  - {target: 0x42703E, status: hypothesis, text: "の登録後に type 4002 設定を slot5 経路で適用している。0x42703E の `0xFA2` 出现は `jmp 0x427FE4` の相対オフセット"}
  - {target: 0xFA2, status: hypothesis, text: "（`E9 A2 0F 00 00`）の誤検出であり、push 形の 0xFA2 使用箇所は **2 箇所のみ**（0x58A9A6 / 0x591C54 の cmp）。"}
  - {target: 005023D0, status: hypothesis, text: "save ハンドラ `FUN_005023D0` では `esp0−0x310`（`sub esp,0x310` 直後のフレーム先頭スロット、＝ 0x5024A4 の"}
  - {target: 0x10, status: hypothesis, text: "`cmp dword[esp+0x10],0` の対象）、load ハンドラ `FUN_00502500` では `esp0−0x30C`（0x5025D4 の `cmp [esp+0x14],0` の対象）。"}
  - {target: 0x4FAEA8, status: hypothesis, text: "`0x4FAEA8: lea esi,[esp+0x48]` ＝ **エントリ SP+0x20（＝ param_8 スロット）**。`&stack0x00000020`（decompiled :194611）の"}
  - {target: 0x310, status: hypothesis, text: "save は &esp0−0x310、load は &esp0−0x30C を push している（§3-1）。"}
  - {target: 0x310, status: hypothesis, text: "`sub esp,0x310` 後、プロローグ push 4 個で esp_B = esp0−0x320。以降の参照はすべて同一スロットを向く:"}
  - {target: 0x50241D, status: hypothesis, text: "1. `0x50241D: lea ebp,[esp_B+0x10]` → **ebp = esp0−0x310**、`0x502421: push ebp` ＝ 第9引数（param_9）。"}
  - {target: 0x502435, status: hypothesis, text: "2. `0x502435: mov dword[esp_E+0x34],0`（9 push 後 esp_E=esp0−0x334）→ **esp0−0x310 をゼロクリア**。"}
  - {target: 0x10C, status: hypothesis, text: "3. パーサ: 1 個目 String → `*(&param_8スロット)`＝esp0−…+0x10C の 288B 文字列バッファへ memcpy"}
  - {target: 0x502422, status: hypothesis, text: "（`0x502422: lea ebp,[esp+0x120]` の push が param_8）。2 個目 Integer → `*(u32*)*puVar12`（:194641）で"}
  - {target: 0x310, status: hypothesis, text: "**`*(&param_9スロット)` = esp0−0x310 の dword に float→int 値**（`0x9828C0` 経由）。"}
  - {target: 0x5024A4, status: hypothesis, text: "4. `0x5024A4: cmp dword[esp_B+0x10],0 / 0x5024AD: setne cl` → 同一スロット（esp0−0x310）を param_4 として消費。"}
  - {target: 0x4FAE90, status: hypothesis, text: "`movzx edx,word[cursor+base]` は 0x4FAE90..0x4FAEA4 で実測）。**トークン 1 個（`save foo`）なら"}
  - {target: 0x50254D, status: hypothesis, text: "- `0x50254D: lea ebx,[esp+0x14]`（= esp0−0x30C）→ `0x502551: push ebx`（param_9）。"}
  - {target: 0x502565, status: hypothesis, text: "- `0x502565: mov dword[esp+0x38],0` → 同一スロットをゼロクリア。`call 0x4fae80`。"}
  - {target: 0x5025D4, status: hypothesis, text: "- `0x5025D4: cmp dword[esp+0x14],0` → 同一スロット。save と違うのはスロット位置が +4 スライドした点のみ"}
  - {target: 0x30C, status: hypothesis, text: "（esp0−0x30C。esp0−0x310 側には 0x502549 でディスパッチャ引数の写しが置かれ、こちらは parse 配列と無関係）。"}
  - {target: 0x00000020, status: hypothesis, text: "バッファ群（288B 名前一線）とは別。`&stack0x00000020` の意味論的実体（＝push 引数スロット列を配列として"}
  - {target: 0x310, status: hypothesis, text: "（同節 :203-204「`esp0-0x310` は引数解析 `FUN_004FAE80` の out 領域。⇒ 正常に引数が 1 個解釈されれば **1**」を含む）"}
  - {target: 00466BE0, status: hypothesis, text: "> (1) **TestAllCells 定期保存**（`FUN_00466BE0` の `0x466D21` が `push 1` **固定**。50 セルごとに"}
  - {target: 0x310, status: hypothesis, text: "> 根拠: out 領域 `esp0−0x310` は「解釈成功カウンタ」ではなく **Integer の out スロットそのもの**で、"}
  - {target: 0x502435, status: hypothesis, text: "> `0x502435` でゼロクリア → パーサ 2 番目の書き込み先 → `0x5024A4 cmp / 0x5024AD setne` が同一 dword を読む"}
  - {target: 00502500, status: hypothesis, text: "> (3) **console load**（`FUN_00502500` の `0x5025F7`）— 同一条件（out スロット `esp0−0x30C`、v253 §3-2）。」"}
  - {target: 0x585330, status: hypothesis, text: "> 「要素型名と格納実体（後述 0x585330 が vptr `0xA696DC` = `Menu` を設定する）の対応は本項の範囲外 → 新規残点 N-37」"}
  - {target: 00585330, status: hypothesis, text: "> （§6-2: 「**登録側** `FUN_00585330` は vptr `0xA696DC`（RTTI `Menu`）のオブジェクトを渡す」）"}
  - {target: 00585330, status: hypothesis, text: "> 「`FUN_00585330` は**登録側ではなく `Menu::~Menu()`（退会側）**。関数内の `mov dword[esi],0xA696DC`"}
  - {target: 0x58533D, status: hypothesis, text: "> （@0x58533D `C7 06 DC 96 A6 00`）は要素の vptr 上書きではなく **MSVC デストラクタ定型の vptr"}
  - {target: 0x20, status: hypothesis, text: "> ダウンキャスト（ダイシング）書換**で、続いて `SetAt(this[+0x20]−999, &NULL)` により自己 ID のスロットを"}
  - {target: 0x591D20, status: hypothesis, text: "> `SetAt(id−999, &this)` に **TileMenu の this** を格納する（@0x591D20 `89 74 24 18` の stack 算術で格納値=this 確定）。"}
  - {target: 0x44, status: hypothesis, text: "> 基底なしルートクラスで**配列要素ではない**（`TileMenu+0x44` の所有内部 Menu、ID は内部 +0x20）。"}
  - {target: 0xFA5, status: hypothesis, text: "1. v250 §1-3 step5／§5-2 R-2「ID を 0xFA5/0xFAB 系の**代替 ID へ補正**」→ **「しきいゲート（param4005≤103.0d）付の"}
  - {target: 0x14, status: hypothesis, text: "パラメータ 4011 書込＋ID の +0x14 ミラー。登録 ID・index は不変」**に読替え（v253 §2）。"}
  - {target: 0x44D810, status: hypothesis, text: "| R-1 | **解明** | slot5/6 = マップノード割当／回収フック（12B ノード {next,key,data} のエンジン共通プール pop/push。`0x44D810` は CS 保護下でフリーリスト頭をゼロクリアして返すだけ／`0x44D880` は先頭 push。Insert `0x45274B` が slot5、dtor `0x7C2A40` が slot6 を呼ぶ。thunk 共有 176/132 箇所） | 不要（意味名だけ反映） |"}
  - {target: 0xFA5, status: hypothesis, text: "| R-2 | **解明** | qword は **103.0/102.0 のしきい double**。0xFA5/0xFAB は代替 ID ではなく **menu.xml 系 float パラメータキー**（`TileMenu+0x18` のツリー、ゲッター 0x588BD0／セッター経路 0x58B220→0x58CA00）。登録 index・格納 this は不変で、`param4005 ≤ 103.0` のときだけ ID を +0x14 にミラーし、窓 1024 のレイアウト寸法（`max(子範囲,10.0)+100.0`）を param4011 へ保存 | 任意（UI 寸法補正。省略可） |"}
  - {target: 0x310, status: hypothesis, text: "| R-3 | **解明** | out スロットは save のローカル dword **esp0−0x310**（0x5024A4 cmp と同一・0x502435 でゼロクリア・param_9 として push）、load は **esp0−0x30C**。パーサ out 配列＝push 引数スロット列そのもの（base=entry+0x20、`lea esi,[esp+0x48]`@0x4FAEA8 実測）。**非ゼロ性のみ param_4（詳細表ゲート）として消費**される — 「完全 inert」から厳密化 | 要（診断保存フラグの意味確定） |"}
  - {target: 0xA69740, status: hypothesis, text: "| R-4 | menu.xml 系 float パラメータ（4005/4011/4061/4062..）の**業務名称と値域**。名称文字列は EXE 内に存在せずディスク XML 側（`Menus\\...\\menu.xml`／`CharGen\\race_sex_menu.xml` — 0xA69740 帯が同機構の存在を裏付け）。4005 の値が 102/103/6006/6007 しきいで分岐する意味（コード参照説）は未確定 | 低 |"}
  - {target: 00584980, status: hypothesis, text: "| R-5 | `FUN_00584980` が辿る「UI 窓 ID **1024**（0x400）」の具象身元（どのダイアログコンテナか）と、返り値（+100 余白付き寸法）の表示系での読み手一覧 | 低 |"}
  - {target: 0x45274B, status: hypothesis, text: "- §1: `8B 50 14 / 8B CE / FF D2` @0x45274B..（Insert の slot5 呼出）、`8B 50 18 / 57 / 8B CE / FF D2`"}
  - {target: 0x7C2A79, status: hypothesis, text: "@0x7C2A79..（dtor の slot6 呼出）、`83 C1 0C E9 A8 C8 F5 FF` @0x4F0F60、"}
  - {target: 0x44D822, status: hypothesis, text: "`8B 35 AC 3E B3 00` @0x44D822（フリーリスト頭）、`BA 0C 00 00 00 / F7 E2` @0x44D777（補充 12B 換算）。"}
  - {target: 0x591CC5, status: hypothesis, text: "- §2: `DC 1D 78 97 A6 00` @0x591CC5（fcomp 102.0）、`DC 1D 68 97 A6 00` @0x591CDE（fcomp 103.0）、"}
  - {target: 0x591CB6, status: hypothesis, text: "`68 A5 0F 00 00` @0x591CB6/0x591CD2、`68 AB 0F 00 00` @0x591D03、`0x4059C00000000000`@0xA69768=103.0d、"}
  - {target: 0x40598000, status: hypothesis, text: "`0x4059800000000000`@0xA69778=102.0d、`DC 1D F0 09 A3 00` 帯（+100.0）@0x584A88 付近。"}
  - {target: 0x4FAEA8, status: hypothesis, text: "- §3: `8D 74 24 48` @0x4FAEA8（out 配列 base=&entry+0x20）、`8D 6C 24 10 / 55` @0x50241D（&esp0−0x310 push）、"}
  - {target: 0x502435, status: hypothesis, text: "`C7 44 24 34 00 00 00 00` @0x502435（ゼロクリア）、`83 7C 24 10 00` @0x5024A4（同一スロット cmp）、"}
  - {target: 0x50254D, status: hypothesis, text: "`8D 5C 24 14` @0x50254D / `C7 44 24 38` @0x502565 / `83 7C 24 14 00` @0x5025D4（load 側 triple）。"}
値表: claims.tsv#17610-17707, targets.tsv

# v253_port_saveslot_residuals5.md — 移植セーブ経路残点第5束（R-1..R-3 裁定＋v248 訂正ドラフト2件）

- 作成: 2026-11-03 / TODO serial 246（V246・低）/ **分析専任（docs/GT/TODO/ソース無編集・EXE 読取のみ）**
- 出典本体: `tmp/re/v250_port_saveslot_residuals4.md` §5-2 新規残点 R-1..R-3（本体は読取のみ・無編集）。
- 入力（読取のみ）: `tmp/re/v250_port_saveslot_residuals4.md`, `tmp/re/v248_port_saveslot_residuals3.md`,
  `tmp/re/v246_port_saveslot_residuals2.md`, `tmp/re/cache/vtable_index.tsv`, `tmp/re/cache/named_funcs`,
  `tmp/re/cache/call_targets`, `tmp/re/cache/opcode_table.json`, `docs/Oblivion_decompiled.c`（部分検索）。
- 手法: capstone 5.0.7 再逆アセンブル＋PE 手動解析（v250_scan1 と同じ va2off/rd32/cstr 枠を再利用）。
  ESM 本体は未アクセス。git 不使用。新規スクリプトは `%TEMP%\opencode\v253_*.py`。
- selftest: 着手時 `python "%TEMP%\opencode\probe_harness.py" selftest` → **ALL PASS (4/4)**（完了時も再実行し **ALL PASS (4/4)**）。
- 状態: **完了**（§1〜§5 を各項目終了のたびに即時追記）。

---

## §1 項目1（R-1）: `NiTMapBase` slot5/slot6 の純粋仮想2本の意味名

**判定: 【解明】slot5 = 「マップノード割当フック（AllocateNode）」、slot6 = 「マップノード回収フック（DeallocateNode）」。
NiTMapBase の汎用コードが新規挿入時にノード（12B = `{next, key, data}`）を作る口（slot5）と、
削除／デストラクタ走査でノードを返す口（slot6）が純粋仮想化されており、具象側の 0x4F0F60/0x4B2ED0 は
エンジン共通の **12B ノードプール**（グローバルフリーリスト `[0xB33EAC]`、CS `0xB33F00`、
一括補充 2048 ノード = `new(0xC*0x800)`）への pop / push として実装されている。
呼び出し文脈（Insert ＝ slot5、map dtor ＝ slot6）から機能名確定。RTTI 上的な関数名は非掲載なので機能名で裁定。**
（なお名は本分析による機能名であって、エンジン原典のシンボル名ではない点に留意。）

### §1-1 汎用コードからの呼び出し実測（`v253_scan1` A）

- **Insert `FUN_00452710`**（`thiscall(this, key, value)`、`ret 8`）:
  1. slot1 hash（`call [vtable+4]`）→ slot2 keyeq でチェーン走査（`0x452730..0x452747`）。
  2. 未登録時 **`0x45274B: mov edx,[eax+0x14]` → `0x452750: call edx` ＝ slot5 呼び**（引数ゼロ、ecx=this）。
     返値 edi = 新規ノード。
  3. **`0x45275B: mov edx,[eax+0xC]` → push 値／ノード／キー → `call edx` ＝ slot3 setter**（`ret 0xC`）で
     `node+4=key, node+8=data` を書かせ、`[node]=旧バケット頭; bucket[hash]=node; [this+0xC]++`（要素数）。
- **map dtor `FUN_007C2A40`**（vtable_B slot0 の 0x584470 が呼ぶ汎用クリア）:
  バケット全走査で各ノードに対し **`0x7C2A6F: call [eax+0x10]`＝slot4 cleanup（POD では `ret 4` の no-op）** の後、
  **`0x7C2A79: mov edx,[eax+0x18]` → `0x7C2A7F: call edx` ＝ slot6 呼び**（push ノード）。最後に `[this+0xC]=0`。
- Find `FUN_004527A0` は slot1/slot2 のみ（割当不要）＝ slot5/6 に触れない — 役割の非対称性も一致。

### §1-2 具象 thunk とプール実体の対応（`v253_scan1` B、`v253_scan2` C/E）

- slot5 thunk `0x4F0F60`: `add ecx,0xC; jmp 0x44D810`（int3 パディング付きのコンパイラ生成 thunk）。
- slot6 thunk `0x4B2ED0`: `mov eax,[esp+4]; mov dword[eax+8],0; mov [esp+4],eax; add ecx,0xC; jmp 0x44D880`
  — **ノードの data（+8）をゼロクリアしてから回収**する前処理付き。
- プール割当 `0x44D810`: `EnterCriticalSection(0xB33F00)` → `GetCurrentThreadId()` を `[0xB33F78]`、再入計数を
  `[0xB33F7C]` に記録 → フリーリスト頭 `esi=[0xB33EAC]`。空なら **補充 `0x44D770`**（`[0xB0686C]=0x800`=2048 ノード
  × 12B を 1 ブロック `new(0x6000)` で確保し 12B 刻みで next を直結、旧ブロック群は `[0xB33EA8]` 連鎖で保持。
  ブロック自体は解放されず arena 式）→ 頭を pop し **`*node=node[1]=node[2]=0`（12B ゼロクリア）で返す**。
- プール回収 `0x44D880`: 引数ノードの `node[1]=0; node[0]=旧頭; [0xB33EAC]=node` ＝ **先頭へ push**。
- 両関数とも**調整後の ecx（this+0xC）は一切読まない**（グローバルプールのみ使用）。`add ecx,0xC` は
  テンプレート由来の習慣的 this 調整で動作上 inert（NiTMapBase の +0xC は要素数フィールドであり、
  カウントとの重なりは意味を持たない）。
- プールの直接共有者（E8 走査で各 1 箇所）: `0x7ABDED`（ intrusive な 12B ノード生成側）と
  `0x7C31C7`（`lea ecx,[ebx+0xC]` で同プール回収を直呼び）— 他コンテナも同一 12B ノードプールを使う
  エンジン共通機構であることを裏付け。

### §1-3 共有範囲＝テンプレート一群の証左（`v253_scan2` D）

- .rdata 全体で dword `0x4F0F60` を含むスロットは **176 箇所**、`0x4B2ED0` は **132 箇所**
  （例 `0xA3840C/0xA38D20/0xA3A280../0xA3AAAC/0xA3BDEC..`）。つまり **NiTMapBase 系 vtable の大半が同一の
  ノード割当／回収 thunk を slot5/6 に持つ** — 「純粋仮想2本＝ノードアロケータフック」の解釈が
  キー型（u8 / char const*）・値型を問わず一貫する。
- 抽象側（`0xA3904C`/`0xA69688`/`0xA696A8`）の slot5/6 が `_purecall` を置換できないことと、
  具象側（`0xA3AA98` を含む 176 系）が必ずこのペアを持つことは表裏一体。v250 §4 の「呼べば R6025 で abort」は
  **Insert/dtor が実際にこの2本を呼ぶ**ことを示す本節で補強完了（基底名義の静的オブジェクト 0xB13948/0xB1395C が
  Insert/dtor されれば abort する構造だった、とも説明がつく）。
- 7 スロットの意味名（機能名・裁定）: `[0]` dtor / `[1]` hash（**ポインタ値そのものの mod**。char* 版 0x6A9060 も
  文字列比較でなくポインタ同一の keyeq 0x763E80 と対になっており、キーは文字列内容ではなくポインタ値で管理）/
  `[2]` keyeq / `[3]` set_key_data / `[4]` cleanup_node（POD no-op）/ `[5]` **allocate_node** / `[6]` **deallocate_node**。

### §1-4 [PORT] 含意

- 移植側は slot5/6 を「ノードプール割当／回収」のフック 2 本として実装すれば意味が閉じる（NiTMapBase の
  Insert/erase/dtor がノード生命周期でこの2本を呼ぶ設計自体は保持）。エンジン共通 12B プールの
  CriticalSection／arena 補充は移植不要で、普通の `new/delete` をフック内に置いても外部挙動は同等
  （retail でこの2スロットが purecall のまま呼ばれた経路は無い）。
- R-1 は**消滅**。新規残点なし（この項目からは発生しない）。

---

## §2 項目2（R-2）: TileMenu 登録時の「ID しきい補正」の実体

**判定: 【解明（名称の実体はデータファイル側のみ残る）】qword `0xA69768`/`0xA69778` は double の **103.0 / 102.0**
（実測）であり、`0xFA5(4005)`/`0xFAB(4011)` は「代替 ID」ではなく **TileMenu+0x18 の設定パラメータツリーの u16 キー
（menu.xml 系 float パラメータ番号）**。登録関数 `FUN_00591C50` の末尾で
(1) `FUN_00588BD0(this, 4005)` が読んだ **パラメータ 4005 の float 値**を 102.0→103.0 の順に fcomp し、
**値 ≤ 103.0 のときだけ** ②内部メニューの slot13（ID）を `[inner+0x14]` へミラーし、③`FUN_00584980` が算出した
**レイアウト float（UI コンテナ窓 ID 1024 の子範囲 max、下限 10.0、+100.0 の余白）を `FUN_0058CEB0(4011, value)`
でパラメータ 4011 に保存**する。値 > 103.0（または NaN 系）なら ②③をスキップ。
**登録インデックス `ebx−999` と格納値（TileMenu this）はこのゲートの内外で一切変化しない** —
v250 §1-3 の「ID を 0xFA5/0xFAB 系の代替 ID へ補正」は誤りで、**「しきいゲート付きのパラメータ 4011 書込」**
が正しい（v250 自身の残点 R-2 解消を兼ねる訂正）。**

### §2-1 実測値・機構（`v253_scan3` A/B/C、`v253_scan4` A/B/C）

- qword 実測: `[0xA69768] = 103.0d`、`[0xA69778] = 102.0d`。近傍に float `6006.0f@0xA69770` / `6007.0f@0xA69764`
  （`FUN_00584880` の拡張版ゲートが同一パラメータ 4005 を 102/6006/103/6007 の順で比較するのに使用）。
  直前 0xA69758 は文字列 `'menu.xml'`（0xA69748 `'harGen\race_sex_menu.xml'` の末尾部分）— **この定数群は
  menu.xml 系 UI パラメータ機構の定数プール**である位置的裏付け。
- ゲッター `FUN_00588BD0(code)`（ecx=this）: `[this+0x18]` を根とする探索木を歩き、ノード `entry+0x18`（u16 code）で
  一致判定、見つかれば `fld dword[entry+4]`（float 値）、無ければ `fldz`（既定 0.0）。
- 探索/生成 `FUN_0058B220(code)`（呼出し 19 箇所・0x58C2xx〜0x58E7xx のパラメータアクセサ帯に集中）:
  無ければ `new(0x1C)` エントリを木へ挿入。**エントリ = 28B = {+0 子ポインタ, +4 float 値, +8 名前行,
  +0x18 u16 code, +0x1A dirty byte}**。
- セッター経路 `FUN_0058CEB0(code, float)`: `FUN_0058B220(code)` → エントリ存在時 `FUN_0058CA00(entry, value)`
  （値書込 + dirty 化 + code≠0xFDE のとき変更通知 `0x588930`/再適用 `0x58BEE0`。code 0xFDE=4062 は例外扱い）。
- `FUN_00591C50` の分岐（`v253_scan3` A 全文字）:
  - `0x591CB6..CC5`: `push 0xfa5; call 0x588bd0; fcomp qword[0xa69778]; test ah,0x44; jnp → 0x591CEB`
    — **val ≤ 102.0**（C3,C2 の片側だけ立つ＝小なり/等号）で書込経路へ。
  - `0x591CD2..CE9`: 再取得し `fcomp qword[0xa69768]; jp → 0x591D0F` — **val > 103.0/NaN** で書込スキップ、
    それ以外（102<val≤103）は書込経路。**帰結: 書込は val ≤ 103.0 と同値**。
  - 書込経路 `0x591CEB..`: `[edi+0x20]=ID` の後に続き **`mov [edi+0x14],eax`**（ID ミラー）→
    `call 0x584980` → `push 0xfab; call 0x58ceb0`（パラメータ 4011 へ float 保存）→ 0x591D0F の通常登録へ合流。
  - 合流後 `0x591D0F..`: `SetAt(ebx−0x3E9, &esi)` ＝ v250 §1 の登録本体（**ebx はゲートで変化しない**）。
- `FUN_00584980`（レイアウト float 算出、`v253_scan4` D / `v253_scan5` B）: `0x582160(0,1)` の UI ルート子列表を
  walk し、スロット 13 の ID が **0x400(1024)** の窓の子範囲を max 採集 → 末尾 `call 0x9828C0`（float→int）→
  **`fcom double[0xA3F3E8]=10.0` で下限クランプ（未満なら float `[0xA31C80]=10.0f` へ差替え）→
  `fadd double[0xA309F0]=100.0`** ＝ 「コンテンツ max 範囲(下限10) + 余白100」の px 値。
  → パラメータ 4011 に書かれる値は **パネル高さ様レイアウト寸法**と機能裁定。

### §2-2 業務的意味（裁定）

- **[確定]** 0xFA5/0xFAB はメニュー ID 空間（999..1049）や type code（4001..4014 の `push 0xfa2` 引数）とは別系列の
  **UI 設定パラメータ番号**で、retail 全体で `FUN_00588BD0` 98 箇所 / `FUN_0058CEB0` 1767 箇所の読取／書込が
  集中する「パラメータ accessor 機構」の一部。type 4002 の TileMenu 登録時にだけ、パラメータ 4005（バインディング
  値と見てよい数値）が 103.0 以下なら「窓 1024 のレイアウト寸法を参数 4011 へ伝搬＋ID ミラー」を行う。
- **[推定]** 業務的役割は **ロード/セーブ系メニューのパネル寸法・表示位置の自動補正**（QA や MOD で無効化
  できるしきい 102/103 付きのレイアウト propagation）。保存データの意味論（スロット番号・ファイル内容）には
  **一切影響しない** — 登録 index・格納 this は不変のため、v248/v250 のセーブスロット結論を揺るがすものではない。
- **[未確定]** パラメータ 4005/4011/4061/4062 の**名称**は EXE 内に存在せず、ディスク側の menu.xml 系 XML
  （`Menus\...\menu.xml`, `CharGen\race_sex_menu.xml` — 0xA69740 帯の文字列が同機構の存在を裏付け）に依存。
  名称特定はデータファイル解析の範疇として R-2b 新残点に落とす（低・移植不要）。
- 補足（副次観測・[確定]）: 2 つ目の `push 0xfa2` 呼出点 0x58A9A6 は TileMenu ctor 系の **メニュー項目テーブル
  登録関数**（`push 0xA6A5EC 文字列; push 0x7D6(2006) → call 0x58A0A0` を多数並べた後）で、項目 ID 群（2006/2027/3002..）
  の登録後に type 4002 設定を slot5 経路で適用している。0x42703E の `0xFA2` 出现は `jmp 0x427FE4` の相対オフセット
  （`E9 A2 0F 00 00`）の誤検出であり、push 形の 0xFA2 使用箇所は **2 箇所のみ**（0x58A9A6 / 0x591C54 の cmp）。
- [PORT]: 移植では「type 4002 登録後に `param4005 ≤ 103.0` なら `param4011 ← max(窓1024 子範囲,10)+100` を書く
  **UI レイアウト後処理 1 本**」として実装または省略可（省略時は寸法補正が起きないだけでスロット動作は同一）。
  現物互換を取るならしきい定数（102.0/103.0）と 4011 の意味（+100 余白の px 高さ）だけ保持すること。

---

## §3 項目3（R-3）: parser が optional Integer を書き込む out スロットの実位置

**判定: 【解明（＋不変条件の微修正あり）】out スロットは専用バッファではなく、ハンドラのローカル dword そのもの。
save ハンドラ `FUN_005023D0` では `esp0−0x310`（`sub esp,0x310` 直後のフレーム先頭スロット、＝ 0x5024A4 の
`cmp dword[esp+0x10],0` の対象）、load ハンドラ `FUN_00502500` では `esp0−0x30C`（0x5025D4 の `cmp [esp+0x14],0` の対象）。
パーサ `FUN_004FAE80` の out ポインタ配列は「引数スロット自身」で、ベースは先頭命令群の実測
`0x4FAEA8: lea esi,[esp+0x48]` ＝ **エントリ SP+0x20（＝ param_8 スロット）**。`&stack0x00000020`（decompiled :194611）の
実体確認。パラメータ1個消費ごとに +4 進むので、2 番目の引数（optional Integer）は
**param_9 スロットの値（＝ハンドラが push した dword のアドレス）が指す先**に書かれる —
save は &esp0−0x310、load は &esp0−0x30C を push している（§3-1）。
さらに本項目の副産物として、**その dword は読まれている**：まさに同じスロットが `cmp→setne` で
`FUN_00465130` の param_4（詳細診断表ゲート）になる。よって「第2引数は inert」は
**「値の大きさは捨てられるが、非ゼロ性だけ消費される」に厳密化**（`save foo` だけなら param_4=0、
`save foo 5` で 1、`save foo 0` は 0）。**

### §3-1 save ハンドラ側の四点同期（`v250_scan8` P1 の実文字列、アドレスは本節で機械検証）

`sub esp,0x310` 後、プロローグ push 4 個で esp_B = esp0−0x320。以降の参照はすべて同一スロットを向く:
1. `0x50241D: lea ebp,[esp_B+0x10]` → **ebp = esp0−0x310**、`0x502421: push ebp` ＝ 第9引数（param_9）。
2. `0x502435: mov dword[esp_E+0x34],0`（9 push 後 esp_E=esp0−0x334）→ **esp0−0x310 をゼロクリア**。
3. パーサ: 1 個目 String → `*(&param_8スロット)`＝esp0−…+0x10C の 288B 文字列バッファへ memcpy
   （`0x502422: lea ebp,[esp+0x120]` の push が param_8）。2 個目 Integer → `*(u32*)*puVar12`（:194641）で
   **`*(&param_9スロット)` = esp0−0x310 の dword に float→int 値**（`0x9828C0` 経由）。
4. `0x5024A4: cmp dword[esp_B+0x10],0 / 0x5024AD: setne cl` → 同一スロット（esp0−0x310）を param_4 として消費。
- ループ回数はストリーム内 u16 トークン数（`local_18+1 < local_c`、decompiled :194849-194852、
  `movzx edx,word[cursor+base]` は 0x4FAE90..0x4FAEA4 で実測）。**トークン 1 個（`save foo`）なら
  Integer 分岐自体が実行されず、スロットはゼロクリアされたまま → param_4=0**。

### §3-2 load ハンドラ側（`FUN_00502500`、v250 §3-3 の「同一構造」を位置まで特定）

- `0x50254D: lea ebx,[esp+0x14]`（= esp0−0x30C）→ `0x502551: push ebx`（param_9）。
- `0x502565: mov dword[esp+0x38],0` → 同一スロットをゼロクリア。`call 0x4fae80`。
- `0x5025D4: cmp dword[esp+0x14],0` → 同一スロット。save と違うのはスロット位置が +4 スライドした点のみ
  （esp0−0x30C。esp0−0x310 側には 0x502549 でディスパッチャ引数の写しが置かれ、こちらは parse 配列と無関係）。

### §3-3 裁定と v250/v248 への含意

- **位置（本題）**: [確定] 上記の 2 アドレス。所有は「ハンドラのローカルフレーム」で、ディスパッチャ由来の
  バッファ群（288B 名前一線）とは別。`&stack0x00000020` の意味論的実体（＝push 引数スロット列を配列として
  歩かせる設計）も [確定]。
- **消費の厳密化（不変条件との緊張点）**: タスク前提の「handler 未読」は *値の識別*（5 と 7 の区別）に
  ついては真だが、*非ゼロ性* は param_4 ゲートとして読まれる。v250 §3-3「整数用のスロットは読まれない」
  ／§2-1「console save param_4=1（通常）」／v248 §3-4「正常に引数が 1 個解釈されれば 1」は、
  いずれも**「第2引数として非ゼロ Integer が与えられたとき 1」に訂正**（スロット同一性の機械証明が本節の新規事実）。
  3 QA 経路という呼出点集合は不変（TAC の `push 1` は固定値で無条件、console 2 経路は引数依存）。
- 由来自体は §3-1 の機構で説明が付き、v250 §3-5 の「将来用プレースホルダ」推測は不要になる:
  optional Integer は **`/diagnostic-save` フラグとして設計された**と読むのが整合的（console 限定）。
- [PORT]: console `save`/`load` の移植仕様は「argc=2、2 番目 = optional Integer、**非ゼロなら詳細診断表を
  有効化**（保存バイト列自体は同一）」。1 個目だけの通常運用で詳細表が立たない点は実測どおりに再現すること。

---

## §4 項目4: v248 への訂正ドラフト 2 件（before→after・**v248 本体は無編集**、承認後に別セッションで適用）

適用形式は v248 §6-3「v246 記述の訂正点」同様の追記が想定。以下はドラフト文面であり、本束では v248 を編集しない。

### §4-1 訂正ドラフト A（v248 §3-4「param_4=console のみ」→ 3 QA 経路＋発動条件の厳密化）

- **before（v248 §3-4 現行、:201-206 の結論行）**:
  > 「⇒ **console 経路のみ 1**、他は常に 0。したがって console 保存だけが LoadFormHeader 表とレコード配置ログを持つ。」
  （同節 :203-204「`esp0-0x310` は引数解析 `FUN_004FAE80` の out 領域。⇒ 正常に引数が 1 個解釈されれば **1**」を含む）
- **after（ドラフト）**:
  > 「⇒ param_4=1 は次の **3 QA 経路**に限られる（quicksave/autosave/SaveMenu は常に 0 のまま不変）。
  > (1) **TestAllCells 定期保存**（`FUN_00466BE0` の `0x466D21` が `push 1` **固定**。50 セルごとに
  > `"Test All Cells %i.ess"` を保存）— 唯一の無条件経路。
  > (2) **console save**（`FUN_005023D0`）— ただし**第2 optional Integer 引数が存在し非ゼロのときだけ** 1。
  > 根拠: out 領域 `esp0−0x310` は「解釈成功カウンタ」ではなく **Integer の out スロットそのもの**で、
  > `0x502435` でゼロクリア → パーサ 2 番目の書き込み先 → `0x5024A4 cmp / 0x5024AD setne` が同一 dword を読む
  > （v253 §3-1 四点同期の機械検証）。したがって **通常入力 `save foo` では表は作られず、`save foo <非ゼロ>` で
  > 詳細診断表が有効化**される。v248 §3-4「正常に引数が 1 個解釈されれば 1」および v250 §2-1
  > 「console save param_4=1（通常）」は本記述に置換。
  > (3) **console load**（`FUN_00502500` の `0x5025F7`）— 同一条件（out スロット `esp0−0x30C`、v253 §3-2）。」
- 出典: v250 §2-1/§2-2（TAC 経路の新規発見）、v253 §3（スロット同一性）。

### §4-2 訂正ドラフト B（v248 §2-1「登録側 FUN_00585330」→ 実体 ~Menu＝退会側、真の登録側 FUN_00591C50）

- **before（v248 §2-1 末尾 bullets + §6-2 N-37 行の前提文）**:
  > 「要素型名と格納実体（後述 0x585330 が vptr `0xA696DC` = `Menu` を設定する）の対応は本項の範囲外 → 新規残点 N-37」
  > （§6-2: 「**登録側** `FUN_00585330` は vptr `0xA696DC`（RTTI `Menu`）のオブジェクトを渡す」）
- **after（ドラフト）**:
  > 「`FUN_00585330` は**登録側ではなく `Menu::~Menu()`（退会側）**。関数内の `mov dword[esi],0xA696DC`
  > （@0x58533D `C7 06 DC 96 A6 00`）は要素の vptr 上書きではなく **MSVC デストラクタ定型の vptr
  > ダウンキャスト（ダイシング）書換**で、続いて `SetAt(this[+0x20]−999, &NULL)` により自己 ID のスロットを
  > クリアする（退会）。**真の登録側は `FUN_00591C50`**（TileMenu vtable slot5、`TileMenu : TileRect : Tile`）で、
  > `SetAt(id−999, &this)` に **TileMenu の this** を格納する（@0x591D20 `89 74 24 18` の stack 算術で格納値=this 確定）。
  > 要素型名の対応（旧 N-37）は解消済み: RTTI チェーンは primary base 連鎖・mdisp 全 0 のため
  > `TileMenu*`＝`Tile*` 同一値が `NiTArray<PAVTile>` にそのまま入る正当な基底ポインタ格納。`Menu` は
  > 基底なしルートクラスで**配列要素ではない**（`TileMenu+0x44` の所有内部 Menu、ID は内部 +0x20）。
  > 読み手は `FUN_00589B70`（`base[id−999]`、境界 0..50）。詳細は v250 §1、v253 §2。」
- 出典: v250 §1-1〜§1-5（本訂正の本体）・v253 §2（しきいゲート＝パラメータ機構と判明、登録 index 不変の再確認）。

### §4-3 派生する v250 向け注記（同セッションでの一括反映を推奨・v250 本体も無編集）

1. v250 §1-3 step5／§5-2 R-2「ID を 0xFA5/0xFAB 系の**代替 ID へ補正**」→ **「しきいゲート（param4005≤103.0d）付の
   パラメータ 4011 書込＋ID の +0x14 ミラー。登録 ID・index は不変」**に読替え（v253 §2）。
2. v250 §3-3「整数用のスロットは読まれない」／§3-5「inert・死んだスロット」→
   **「非ゼロ性のみ param_4 として読まれる（詳細保存フラグ）。値の大きさは破棄」**に厳密化（v253 §3）。
   第2引数の意味（N-39 の『由来之推測』）は本裁定で閉じる: **診断保存のイネーブラ**。

---

## §5 まとめ・新規残点・自己検証

### §5-1 R-1..R-3 の裁定まとめ（＋訂正ドラフト）

| ID | 判定 | 要点 | 実装要否 |
|---|---|---|---|
| R-1 | **解明** | slot5/6 = マップノード割当／回収フック（12B ノード {next,key,data} のエンジン共通プール pop/push。`0x44D810` は CS 保護下でフリーリスト頭をゼロクリアして返すだけ／`0x44D880` は先頭 push。Insert `0x45274B` が slot5、dtor `0x7C2A40` が slot6 を呼ぶ。thunk 共有 176/132 箇所） | 不要（意味名だけ反映） |
| R-2 | **解明** | qword は **103.0/102.0 のしきい double**。0xFA5/0xFAB は代替 ID ではなく **menu.xml 系 float パラメータキー**（`TileMenu+0x18` のツリー、ゲッター 0x588BD0／セッター経路 0x58B220→0x58CA00）。登録 index・格納 this は不変で、`param4005 ≤ 103.0` のときだけ ID を +0x14 にミラーし、窓 1024 のレイアウト寸法（`max(子範囲,10.0)+100.0`）を param4011 へ保存 | 任意（UI 寸法補正。省略可） |
| R-3 | **解明** | out スロットは save のローカル dword **esp0−0x310**（0x5024A4 cmp と同一・0x502435 でゼロクリア・param_9 として push）、load は **esp0−0x30C**。パーサ out 配列＝push 引数スロット列そのもの（base=entry+0x20、`lea esi,[esp+0x48]`@0x4FAEA8 実測）。**非ゼロ性のみ param_4（詳細表ゲート）として消費**される — 「完全 inert」から厳密化 | 要（診断保存フラグの意味確定） |
| 訂正A/B | ドラフト済 | v248 §3-4 →「TAC 無条件 1／console 2 経路は Integer≠0 のとき 1」の 3 QA 経路。v248 §2-1/§6-2 →「FUN_00585330=退会側 ~Menu／登録側=FUN_00591C50、N-37 解消」。v248 本体は無編集（§4 引用文备好） | 反映は次セッション |

### §5-2 新規残点（本束で発生。すべて低）

| ID | 内容 | 優先度 |
|---|---|---|
| R-4 | menu.xml 系 float パラメータ（4005/4011/4061/4062..）の**業務名称と値域**。名称文字列は EXE 内に存在せずディスク XML 側（`Menus\...\menu.xml`／`CharGen\race_sex_menu.xml` — 0xA69740 帯が同機構の存在を裏付け）。4005 の値が 102/103/6006/6007 しきいで分岐する意味（コード参照説）は未確定 | 低 |
| R-5 | `FUN_00584980` が辿る「UI 窓 ID **1024**（0x400）」の具象身元（どのダイアログコンテナか）と、返り値（+100 余白付き寸法）の表示系での読み手一覧 | 低 |

### §5-3 自己検証

- **selftest**: 着手時／完了時の 2 回実行、いずれも **ALL PASS (4/4)**（`probe_harness.py selftest`）。
- **手法**: capstone 5.0.7 再逆アセンブル＋PE 手動解析（v250_scan1 と同一の va2off/rd32/cstr 枠を再利用）＋
  `docs/Oblivion_decompiled.c` 部分読取＋`tmp/re/cache/` 突合。ESM 本体は未アクセス。git 不使用。
- **機械語アンカー（再現可能）**:
  - §1: `8B 50 14 / 8B CE / FF D2` @0x45274B..（Insert の slot5 呼出）、`8B 50 18 / 57 / 8B CE / FF D2`
    @0x7C2A79..（dtor の slot6 呼出）、`83 C1 0C E9 A8 C8 F5 FF` @0x4F0F60、
    `8B 35 AC 3E B3 00` @0x44D822（フリーリスト頭）、`BA 0C 00 00 00 / F7 E2` @0x44D777（補充 12B 換算）。
  - §2: `DC 1D 78 97 A6 00` @0x591CC5（fcomp 102.0）、`DC 1D 68 97 A6 00` @0x591CDE（fcomp 103.0）、
    `68 A5 0F 00 00` @0x591CB6/0x591CD2、`68 AB 0F 00 00` @0x591D03、`0x4059C00000000000`@0xA69768=103.0d、
    `0x4059800000000000`@0xA69778=102.0d、`DC 1D F0 09 A3 00` 帯（+100.0）@0x584A88 付近。
  - §3: `8D 74 24 48` @0x4FAEA8（out 配列 base=&entry+0x20）、`8D 6C 24 10 / 55` @0x50241D（&esp0−0x310 push）、
    `C7 44 24 34 00 00 00 00` @0x502435（ゼロクリア）、`83 7C 24 10 00` @0x5024A4（同一スロット cmp）、
    `8D 5C 24 14` @0x50254D / `C7 44 24 38` @0x502565 / `83 7C 24 14 00` @0x5025D4（load 側 triple）。
- **中断対策実跡**: §1→§2→§3→§4→§5 を各完了直後に順次追記（書き溜めなし）。新規スクリプトは
  `%TEMP%\opencode\v253_scan1..7.py`（`_out.txt` 付き 7 本）。既存中間物 `v250_scan8_out.txt`（ハンドラ全文字）を
  再利用し、パーサ先頭のみ `v253_scan7` で補完。

### §5-4 不変条件の再確認

- ESM 本体は未アクセス。git 不使用。**docs/GT/TODO/session-memory/plan/cache/ソースの編集なし**。
- 既存 `tmp/re` の上書きなし（v250/v248/v246 は読取のみ）。**新規に書いたのは本ファイル（v253）のみ**。
- v248/v250 への訂正は §4 の**ドラフト提示にとどめ**、本体ファイルは未編集。
