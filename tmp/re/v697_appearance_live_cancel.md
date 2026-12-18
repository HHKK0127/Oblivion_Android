id: v697
title: v697 — 外見の live 適用と「中断で戻るか」（#211 / v696 の続き）
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定]（[確定(negative)] を含む）．範囲は半開区間。
status: confirmed
kind: 確定
targets: 0xB3B5D8, 0xB3B4C8, 0x5C9FC0, 0x170, 0x579C10, 0x5C2C16, 0x5C5063, 0x5C9CD0, 0x5CA001, 0x5CE5B6, 0x868, 0x870
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。read-only。"}
  - {target: 0xB3B5D8, status: hypothesis, text: "### 1. `[0xB3B5D8]` の書き手・読み手（全 4 参照）`[確定(命令)]`"}
  - {target: 0x5C2959, status: hypothesis, text: "| `0x5C2959` | `FUN_005c28f0` | **書: `mov byte [0xB3B5D8], 1`**（commit cb、v696 §1 の 3 書の 1 つ） |"}
  - {target: 0x5C2C16, status: hypothesis, text: "| `0x5C2C16` | `FUN_005c2bf0` | **読: `cmp byte [0xB3B5D8], 0; jne 0x5C2EFE`**（＝非 0 なら即 return） |"}
  - {target: 0x5C5063, status: hypothesis, text: "| `0x5C5063` | `FUN_005c4e40`（ctor） | **書: `mov byte [0xB3B5D8], bl`（bl=0）**＝開時にクリア |"}
  - {target: 0x5CE5B6, status: hypothesis, text: "| `0x5CE5B6` | `FUN_005cdef0`（tick） | **読: `cmp byte [0xB3B5D8], 0; jne 0x5CE611`**（＝非 0 なら後段を skip） |"}
  - {target: 0xB3B5D8, status: hypothesis, text: "- → `[0xB3B5D8]` = **「RaceSexMenu が commit 済み（閉じた）」ラッチ**。編集中 0 / Done 後 1。読む 2 箇所はどちらも「1 なら live 更新を止める」ガードであり、**復元（restore）ではない** `[確定(命令)]`。"}
  - {target: 005c2bf0, status: hypothesis, text: "- `FUN_005c2bf0` は `[0xB3B5D8]==0` のときだけ走る関数（`0x5C2C23` 以降、`[ecx+0x8A4]` の vec3 とカメラ `0x70FDD0`/`0x7101F0` を扱う）。"}
  - {target: 0x5CDEF0, status: hypothesis, text: "- tick 全 484 命令（`0x5CDEF0..0x5CE5xx`）の**メモリ宛先ストア**を列挙（`v697_probe1` のストア抽出）:"}
  - {target: 0x5CDF17, status: hypothesis, text: "- `edi`（=RaceSexMenu 自身、`0x5CDF17 mov edi,ecx`）へのフィールド: `[edi+0x88C]`(hair color index, `0x5CE240`)・`[edi+0x86C]`(`0x5CE2B9`)・`[edi+0x868]`(byte, `0x5CE33A`)・`[edi+0x880]`(`0x5CE42F`)・`[edi+0x884]`(`0x5CE437`)・`[edi+0x87C]`(`0x5CE4C5`)・`[edi+0x870]`(`0x5CE53C`)。"}
  - {target: 0x5CDF39, status: hypothesis, text: "- **`[ebp+...]` への書込は 0 件**（`ebp` = `0x5CDF39 mov ebp,eax`＝`g_thePlayer→vfunc_0x170()`＝player NPC base）。tick は `[ebp+0x1E8]`(color)・`[ebp+0x1CC]` を**読む**だけ（`0x5CE0DF`/`0x5CE146`）。"}
  - {target: 0x5C5C30, status: hypothesis, text: "- 実際の actor 適用は **helper へ委譲**: tick は `0x5C5C30`（色合成）・`0x5C5F00`（hair color 適用）・`0x5C5B00`（style）・`0x5CDA30`・`0x5C9770`・`0x5C62D0` を呼ぶ（`0x5CE0EB`/`0x5CE1D9`/`0x5CE542` 等）。"}
  - {target: 0x1c8, status: hypothesis, text: "- → **tick 自身は menu 状態を更新するだけで、actor への書込は委譲先の helper が行う**（v671: helper が `mov [actor+0x1c8], esi` 形で actor フィールドを書く）。**「player を書かない」ではなく「直接は書かず委譲する」**が正確。live 適用の事実（v691）はこの委譲先 helper による。"}
  - {target: 005c4e40, status: hypothesis, text: "- ctor `FUN_005c4e40`（`0x5C4E40..0x5C5096`、`int3` で閉じる）の書き込み（`v697_probe3`）:"}
  - {target: 0x868, status: hypothesis, text: "- `[esi+0x868]=1`（`0x5C4FEC`）・`[esi+0x86C]=0`・`[esi+0x870]=0`・`[esi+0x878]=0`・`[esi+0x87C]=0`（`0x5C4FF9/5005/500B/5011`）・`[esi+0x880]/[esi+0x884]/[esi+0x874]=fst`・`[esi+0x864]=0`・`[esi+0x8EC]=eax`。"}
  - {target: 0xB3B4C9, status: hypothesis, text: "- グローバル: `[0xB3B4C9]=0`(`0x5C5057`)・`[0xB3B4C8]=0`(`0x5C505D`)・`[0xB3B5D8]=0`(`0x5C5063`)。"}
  - {target: 0x58847A, status: hypothesis, text: "- ctor の呼び元は `0x58847A`（`FUN_00587d20`）。`FUN_00587d20` は**メニュー生成ディスパッチャ**（`0x587D52 jmp dword ptr [eax*4+0x5887B8]`）で、RaceSexMenu のケース（`0x588457`〜）は **`push 0x9B0; call 0x401F00`（alloc）→ `call 0x5C4E40`（ctor）→ `ret 4` のみ**。**ここに NPC→menu のコピーは無い** `[確定(命令)]`。"}
  - {target: 005ca010, status: hypothesis, text: "- **シード（現在値の取り込み）は init builder 側にある** `[確定(命令)]`: `FUN_005ca010`（RaceSexMenu init、21 pane 生成）が `0x5C93F0`（slider 生成）を約 90 回呼び、その `arg4=1` 枝（`0x5C9597`）が **`FUN_005c6860`**（seed）へ入る。`FUN_005c6860` は `g_thePlayer→vfunc_0x170()`（player NPC base）を読み（`[edi+0xE8]`(race)・`[edi+0xA0]`/`[edi+0xA4]`）、その値を slider に初期設定する（`0x5C68BB`〜`0x5C6925` で値比較し `0xFB6`(user8) 等を設定）。"}
  - {target: 005cc200, status: hypothesis, text: "- HandleClick `FUN_005cc200`（vtable `0xA6D38C` +0x0C）は `ebx=[ebp+8]`（id）で分岐。`id==0x5A`(90) が主経路（`0x5CC277 cmp ebx,0x5A`）。"}
  - {target: 0x5A, status: hypothesis, text: "- `id!=0x5A` 枝（`0x5CC8BA`）は `0x5CC93C cmp byte [0xB3B4C8],0; jne 0x5CCBE5` を通り、**確認ダイアログ `0x579C10`（callback `0x5C9FC0`）** を出す（`0x5CC960 push 0x5C9FC0; 0x5CC966 call 0x579C10`）。"}
  - {target: 005c9fc0, status: hypothesis, text: "- **confirm callback `FUN_005c9fc0`**（`v697_probe6`）: menu `0x40C` を取得 → RTTI cast → **`0x5C9FF3 call 0x578D70`（stage バイト消費）→ `cmp al,2`** →"}
  - {target: 0x5C9CD0, status: hypothesis, text: "- `al==2`: **`jmp 0x5C9CD0`（commit 本体）**。"}
  - {target: 0x5CA001, status: hypothesis, text: "- else: `0x5CA001 mov byte [0xB3B4C8], 0` で戻る（何も適用しない）。"}
  - {target: 005c9cd0, status: hypothesis, text: "- **commit 本体 `FUN_005c9cd0`**（`v697_probe7`）: menu `0x40C` 取得 → player NPC base（`vfunc_0x170`）→ `call 0x5273A0`・`call 0x5C91E0` → `0x553B30` で値を計算し `[esi+0x880]` へ → 要素 trait `user3`(0xFB1) を設定。→ **適用/再構築であり、退避値を書き戻す復元ではない** `[確定(命令)]`。"}
  - {target: 005cc200, status: hypothesis, text: "- HandleClick `FUN_005cc200` の `id!=0x5A` 枝 → 確認ダイアログ `0x579C10`（cb `0x5C9FC0`）→ stage `0x578D70`==2 → **commit `FUN_005c9cd0`**。"}
  - {target: 005c28f0, status: hypothesis, text: "- commit のコア `FUN_005c28f0` は `[0xB3B5D8]=1` を立てるだけ（v696: 外見は書かない）。"}
  - {target: 005c28f0, status: hypothesis, text: "- `FUN_005c28f0` / `FUN_005c9cd0` への **E8 参照は `0x5CCBE5` の 1 件のみ**（＝ commit の起動元）。両者は「閉じる/確定」の本体で、actor への復元書込を含まない（§1〜§4）。"}
  - {target: 0xA6D38C, status: hypothesis, text: "- vtable `0xA6D38C` の非クリック/非 tick スロット（+0x04=`0x5C26D0` setter / +0x08=`0x5C2790` layout / +0x28=`0x5C2870` trait 更新）に **cancel は無い**。"}
  - {target: 0xB3B5D8, status: hypothesis, text: "- `[0xB3B5D8]` の読み手（tick / `FUN_005c2bf0`）はどちらも「止める」だけで復元しない（§1）。"}
  - {target: 0xB3B5D8, status: hypothesis, text: "| `[0xB3B5D8]` の読み手 | `FUN_005c2bf0`（`0x5C2C16` 早期 return）と tick `FUN_005cdef0`（`0x5CE5B6` 後段 skip）。書き手は ctor（0）/ commit（1） | §1 | `[確定(命令)]` |"}
  - {target: 0xB3B5D8, status: hypothesis, text: "| `[0xB3B5D8]` の意味 | 「commit 済み」ラッチ。1 で live 更新を止める。**復元ではない** | §1 | `[確定(命令)]` |"}
  - {target: 0x868, status: hypothesis, text: "| tick は actor を直接書くか | **直接は書かない（helper に委譲）**。tick のストアは menu フィールド（`edi+0x868/86C/870/87C/880/884/88C`）のみ、`[ebp+..]` 書込 0。actor への書込は委譲先 helper が行う（`0x5C5C30`/`0x5C5F00`/`0x5C5B00`…、v671） | §2 | `[確定(命令)]` |"}
  - {target: 0x5C9FC0, status: hypothesis, text: "| 確定/中断の実体 | confirm callback `0x5C9FC0`（stage==2）→ commit `0x5C9CD0`。stage≠2 は無適用 | §4 | `[確定(命令)]` |"}
  - {target: 005ca010, status: hypothesis, text: "- **含意（#211）**: 原作 RaceSexMenu は**編集を live で actor に適用し、中断（cancel）経路そのものが無い**（close = Done のみ、復元関数 0）。**port にスナップショットも cancel 復元も不要**。逆に **開くときは actor の現在値でシード必須**（`FUN_005ca010`→`0x5C93F0`→`FUN_005c6860`、§3）。"}
  - {target: 005c4e40, status: hypothesis, text: "- **NC-1（スナップショット否定）** `[確定(命令)]`: ctor `FUN_005c4e40` は `[esi+0x870]/[+0x878]/[+0x87C]` を **0 で書く**（`0x5C5005/500B/5011`）＝ player からコピーしない。もし退避するなら NPC 由来の値を書くはずで、0 初期化はスナップショットの対偶。判定: **PASS**。"}
  - {target: 0x5C530C, status: hypothesis, text: "- **NC-2（tick は actor を直接書かない＝helper 委譲）** `[確定(命令)]`: tick の `[ebp+..]` ストア 0 件。対照として actor の hair は `0x5C530C` 等の helper が書く（v691/v671: `mov [actor+0x1c8], esi`）。→ 書込の当事者は helper であり、tick は呼ぶだけ。判定: **PASS**。"}
  - {target: 0xB3B5D8, status: hypothesis, text: "- **NC-3（`[0xB3B5D8]` は復元でない）** `[確定(命令)]`: 読む 2 箇所は共に「1 なら live 更新を止める」ガードで、NPC へ値を書く命令を含まない。判定: **PASS**。"}
  - {target: 0xB3B4C8, status: hypothesis, text: "- **NC-4（stage≠2 は無適用）** `[確定(命令)]`: confirm cb は `al!=2` で `[0xB3B4C8]=0` のみ（`0x5CA001`）＝ commit 本体 `0x5C9CD0` を呼ばない。→ 「確認をキャンセルしたら何も適用しない」の対照。判定: **PASS**。"}
  - {target: 005c9cd0, status: hypothesis, text: "- **U-2**: `FUN_005c9cd0`（commit）が race 変更後に player 外見を**再適用**する範囲と `call 0x5273A0`/`0x5C91E0`/`0x553B30` の役割 `[部分確定]`。"}
  - {target: 0xB3B4C8, status: hypothesis, text: "- **U-3**: `[0xB3B4C8]` / `[0xB3B4C9]` の意味（chargen 系フラグ、本裁定では writer の値のみ）。"}
  - {target: 0xB3B5D8, status: hypothesis, text: "- 2026-12-07 起票。capstone probe 7 本（`v697_probe1`〜`7`, EXIT=0）。`[0xB3B5D8]` 全 4 参照、tick 全ストア列挙、ctor 全ストア、confirm/commit 経路を実読。v696 の §未確定を本裁定で前進（戻さない方向で [部分確定]）。"}
  - {target: 005c28f0, status: hypothesis, text: "- 引用: `FUN_005c28f0`(`0x5C2959`)／`FUN_005c2bf0`(`0x5C2C16`)／`FUN_005c4e40`(`0x5C5063` 他)／`FUN_005cdef0`(`0x5CE5B6`, ストア群)／`FUN_005cc200`(`0x5CC277`, `0x5CC960`)／`FUN_005c9fc0`(`0x5C9FF3`/`0x5CA001`)／`FUN_005c9cd0`。vtable `0xA6D38C`(+0x0C=`0x5CC200`, +0x2C=`0x5CE570`)。"}
値表: claims.tsv#38600-38641, targets.tsv

# v697 — 外見の live 適用と「中断で戻るか」（#211 / v696 の続き）

- 対象チケット: **#211**（外見適用）。v696 §未確定「外見の live 適用が Done 後の確定と等価か（Cancel で巻き戻るか）」の主題。
- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。read-only。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`、probe `D:\re\v697_probe1.py`〜`probe7.py`、全 **EXIT=0**、出力 `D:\re\out\v697_probe{,1..7}.txt`）。GhidraMCP は起動インスタンス無し。`%TEMP%` 不使用。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`（`[確定(negative)]` を含む）．範囲は半開区間。
- 関連: `v691_appearance_apply.md`（live 適用の実測）・`v696_commit_path.md`（commit cb の書き込み）・`v363_racesex_cancel_exit_ruling.md`（cb 構造）。

---

## 事実

### 1. `[0xB3B5D8]` の書き手・読み手（全 4 参照）`[確定(命令)]`

- 参照は `.text` 全体で **4 件のみ**（`v697_probe1`）:

| アドレス | head | 役割 |
|---|---|---|
| `0x5C2959` | `FUN_005c28f0` | **書: `mov byte [0xB3B5D8], 1`**（commit cb、v696 §1 の 3 書の 1 つ） |
| `0x5C2C16` | `FUN_005c2bf0` | **読: `cmp byte [0xB3B5D8], 0; jne 0x5C2EFE`**（＝非 0 なら即 return） |
| `0x5C5063` | `FUN_005c4e40`（ctor） | **書: `mov byte [0xB3B5D8], bl`（bl=0）**＝開時にクリア |
| `0x5CE5B6` | `FUN_005cdef0`（tick） | **読: `cmp byte [0xB3B5D8], 0; jne 0x5CE611`**（＝非 0 なら後段を skip） |

- → `[0xB3B5D8]` = **「RaceSexMenu が commit 済み（閉じた）」ラッチ**。編集中 0 / Done 後 1。読む 2 箇所はどちらも「1 なら live 更新を止める」ガードであり、**復元（restore）ではない** `[確定(命令)]`。
- `FUN_005c2bf0` は `[0xB3B5D8]==0` のときだけ走る関数（`0x5C2C23` 以降、`[ecx+0x8A4]` の vec3 とカメラ `0x70FDD0`/`0x7101F0` を扱う）。

### 2. tick `FUN_005cdef0` は actor を直接書かず、helper に委譲する `[確定(命令)]`

- tick 全 484 命令（`0x5CDEF0..0x5CE5xx`）の**メモリ宛先ストア**を列挙（`v697_probe1` のストア抽出）:
  - `edi`（=RaceSexMenu 自身、`0x5CDF17 mov edi,ecx`）へのフィールド: `[edi+0x88C]`(hair color index, `0x5CE240`)・`[edi+0x86C]`(`0x5CE2B9`)・`[edi+0x868]`(byte, `0x5CE33A`)・`[edi+0x880]`(`0x5CE42F`)・`[edi+0x884]`(`0x5CE437`)・`[edi+0x87C]`(`0x5CE4C5`)・`[edi+0x870]`(`0x5CE53C`)。
  - それ以外は **スタック退避**（`[esp+..]`, `[ecx]` 文字列 temp）のみ。
- **`[ebp+...]` への書込は 0 件**（`ebp` = `0x5CDF39 mov ebp,eax`＝`g_thePlayer→vfunc_0x170()`＝player NPC base）。tick は `[ebp+0x1E8]`(color)・`[ebp+0x1CC]` を**読む**だけ（`0x5CE0DF`/`0x5CE146`）。
- 実際の actor 適用は **helper へ委譲**: tick は `0x5C5C30`（色合成）・`0x5C5F00`（hair color 適用）・`0x5C5B00`（style）・`0x5CDA30`・`0x5C9770`・`0x5C62D0` を呼ぶ（`0x5CE0EB`/`0x5CE1D9`/`0x5CE542` 等）。
- → **tick 自身は menu 状態を更新するだけで、actor への書込は委譲先の helper が行う**（v671: helper が `mov [actor+0x1c8], esi` 形で actor フィールドを書く）。**「player を書かない」ではなく「直接は書かず委譲する」**が正確。live 適用の事実（v691）はこの委譲先 helper による。

### 3. open（ctor）にスナップショットは無い `[確定(命令)]`

- ctor `FUN_005c4e40`（`0x5C4E40..0x5C5096`、`int3` で閉じる）の書き込み（`v697_probe3`）:
  - `[esi+0x868]=1`（`0x5C4FEC`）・`[esi+0x86C]=0`・`[esi+0x870]=0`・`[esi+0x878]=0`・`[esi+0x87C]=0`（`0x5C4FF9/5005/500B/5011`）・`[esi+0x880]/[esi+0x884]/[esi+0x874]=fst`・`[esi+0x864]=0`・`[esi+0x8EC]=eax`。
  - グローバル: `[0xB3B4C9]=0`(`0x5C5057`)・`[0xB3B4C8]=0`(`0x5C505D`)・`[0xB3B5D8]=0`(`0x5C5063`)。
- → **menu は player NPC の外見をコピーしない**（自分の外見フィールドを 0 で初期化するだけ）。**open 時のスナップショット（元値の退避）は ctor には存在しない** `[確定(命令)]`。
- ctor の呼び元は `0x58847A`（`FUN_00587d20`）。`FUN_00587d20` は**メニュー生成ディスパッチャ**（`0x587D52 jmp dword ptr [eax*4+0x5887B8]`）で、RaceSexMenu のケース（`0x588457`〜）は **`push 0x9B0; call 0x401F00`（alloc）→ `call 0x5C4E40`（ctor）→ `ret 4` のみ**。**ここに NPC→menu のコピーは無い** `[確定(命令)]`。
- **シード（現在値の取り込み）は init builder 側にある** `[確定(命令)]`: `FUN_005ca010`（RaceSexMenu init、21 pane 生成）が `0x5C93F0`（slider 生成）を約 90 回呼び、その `arg4=1` 枝（`0x5C9597`）が **`FUN_005c6860`**（seed）へ入る。`FUN_005c6860` は `g_thePlayer→vfunc_0x170()`（player NPC base）を読み（`[edi+0xE8]`(race)・`[edi+0xA0]`/`[edi+0xA4]`）、その値を slider に初期設定する（`0x5C68BB`〜`0x5C6925` で値比較し `0xFB6`(user8) 等を設定）。
  - → **メニューは開くたび actor の現在値でシードされる**（「全項目 0 から始まる」わけではない）。ただし**元値の退避コピーではない**（編集可能な slider を現在値で埋めるだけ。close 後に戻す機構ではない）。

### 4. 確定/中断の流れ（confirm 経由）`[確定(命令)]`

- HandleClick `FUN_005cc200`（vtable `0xA6D38C` +0x0C）は `ebx=[ebp+8]`（id）で分岐。`id==0x5A`(90) が主経路（`0x5CC277 cmp ebx,0x5A`）。
- `id!=0x5A` 枝（`0x5CC8BA`）は `0x5CC93C cmp byte [0xB3B4C8],0; jne 0x5CCBE5` を通り、**確認ダイアログ `0x579C10`（callback `0x5C9FC0`）** を出す（`0x5CC960 push 0x5C9FC0; 0x5CC966 call 0x579C10`）。
- **confirm callback `FUN_005c9fc0`**（`v697_probe6`）: menu `0x40C` を取得 → RTTI cast → **`0x5C9FF3 call 0x578D70`（stage バイト消費）→ `cmp al,2`** →
  - `al==2`: **`jmp 0x5C9CD0`（commit 本体）**。
  - else: `0x5CA001 mov byte [0xB3B4C8], 0` で戻る（何も適用しない）。
- **commit 本体 `FUN_005c9cd0`**（`v697_probe7`）: menu `0x40C` 取得 → player NPC base（`vfunc_0x170`）→ `call 0x5273A0`・`call 0x5C91E0` → `0x553B30` で値を計算し `[esi+0x880]` へ → 要素 trait `user3`(0xFB1) を設定。→ **適用/再構築であり、退避値を書き戻す復元ではない** `[確定(命令)]`。

### 5. 原作の終了は Done（commit）のみ ― 「中断」経路は無い `[確定(命令)]`

- RaceSexMenu の終了は **Done（commit）経路のみ**:
  - HandleClick `FUN_005cc200` の `id!=0x5A` 枝 → 確認ダイアログ `0x579C10`（cb `0x5C9FC0`）→ stage `0x578D70`==2 → **commit `FUN_005c9cd0`**。
  - commit のコア `FUN_005c28f0` は `[0xB3B5D8]=1` を立てるだけ（v696: 外見は書かない）。
- **復元（rollback）を行う関数は存在しない** `[確定(命令)(negative)]`:
  - `FUN_005c28f0` / `FUN_005c9cd0` への **E8 参照は `0x5CCBE5` の 1 件のみ**（＝ commit の起動元）。両者は「閉じる/確定」の本体で、actor への復元書込を含まない（§1〜§4）。
  - vtable `0xA6D38C` の非クリック/非 tick スロット（+0x04=`0x5C26D0` setter / +0x08=`0x5C2790` layout / +0x28=`0x5C2870` trait 更新）に **cancel は無い**。
  - `[0xB3B5D8]` の読み手（tick / `FUN_005c2bf0`）はどちらも「止める」だけで復元しない（§1）。
- → **原作の chargen に「編集を破棄して戻す」経路は無い**。Q4「中断で戻るか」は **「そもそもそのような経路が存在しない」**（戻る/戻らない以前）`[確定(命令)]`。
- **ポート側** `[確定(コード)]`: `renderer.cpp:9969-9971` は chargen 中の back を **consume するだけ**（`LOGI("handleBackKey: Character creation - back consumed (cancel behavior pending RE #130)")`）で状態を変えない。＝ポートにも cancel/復元は無い（原作と一致）。実測: `emulator-5554` で `keyevent 4` が chargen を即閉じない（`docs/evidence/697/02_after_back.png`）。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| `[0xB3B5D8]` の読み手 | `FUN_005c2bf0`（`0x5C2C16` 早期 return）と tick `FUN_005cdef0`（`0x5CE5B6` 後段 skip）。書き手は ctor（0）/ commit（1） | §1 | `[確定(命令)]` |
| `[0xB3B5D8]` の意味 | 「commit 済み」ラッチ。1 で live 更新を止める。**復元ではない** | §1 | `[確定(命令)]` |
| tick は actor を直接書くか | **直接は書かない（helper に委譲）**。tick のストアは menu フィールド（`edi+0x868/86C/870/87C/880/884/88C`）のみ、`[ebp+..]` 書込 0。actor への書込は委譲先 helper が行う（`0x5C5C30`/`0x5C5F00`/`0x5C5B00`…、v671） | §2 | `[確定(命令)]` |
| open 時のスナップショット | **無い**（ctor は menu 外見フィールドをゼロ初期化、NPC コピー無し） | §3 | `[確定(命令)(negative)]` |
| 確定/中断の実体 | confirm callback `0x5C9FC0`（stage==2）→ commit `0x5C9CD0`。stage≠2 は無適用 | §4 | `[確定(命令)]` |
| 中断で戻るか | **中断経路が存在しない**（close は Done/commit のみ）。復元関数は 0 件 | §5 | `[確定(命令)]` |

- **含意（#211）**: 原作 RaceSexMenu は**編集を live で actor に適用し、中断（cancel）経路そのものが無い**（close = Done のみ、復元関数 0）。**port にスナップショットも cancel 復元も不要**。逆に **開くときは actor の現在値でシード必須**（`FUN_005ca010`→`0x5C93F0`→`FUN_005c6860`、§3）。

## 陰性対照

- **NC-1（スナップショット否定）** `[確定(命令)]`: ctor `FUN_005c4e40` は `[esi+0x870]/[+0x878]/[+0x87C]` を **0 で書く**（`0x5C5005/500B/5011`）＝ player からコピーしない。もし退避するなら NPC 由来の値を書くはずで、0 初期化はスナップショットの対偶。判定: **PASS**。
- **NC-2（tick は actor を直接書かない＝helper 委譲）** `[確定(命令)]`: tick の `[ebp+..]` ストア 0 件。対照として actor の hair は `0x5C530C` 等の helper が書く（v691/v671: `mov [actor+0x1c8], esi`）。→ 書込の当事者は helper であり、tick は呼ぶだけ。判定: **PASS**。
- **NC-3（`[0xB3B5D8]` は復元でない）** `[確定(命令)]`: 読む 2 箇所は共に「1 なら live 更新を止める」ガードで、NPC へ値を書く命令を含まない。判定: **PASS**。
- **NC-4（stage≠2 は無適用）** `[確定(命令)]`: confirm cb は `al!=2` で `[0xB3B4C8]=0` のみ（`0x5CA001`）＝ commit 本体 `0x5C9CD0` を呼ばない。→ 「確認をキャンセルしたら何も適用しない」の対照。判定: **PASS**。

## 未確定

- **U-1（解消）**: open 経路は `FUN_00587d20`（factory, **alloc+ctor のみ**）→ ctor（外見フィールド 0 初期化）→ `FUN_005ca010`（init, slider を **actor 現在値でシード**）。**NPC→menu の「退避」コピーは無い**が、**現在値のシードはある** `[確定(命令)]`（§3）。
- **U-2**: `FUN_005c9cd0`（commit）が race 変更後に player 外見を**再適用**する範囲と `call 0x5273A0`/`0x5C91E0`/`0x553B30` の役割 `[部分確定]`。
- **U-3**: `[0xB3B4C8]` / `[0xB3B4C9]` の意味（chargen 系フラグ、本裁定では writer の値のみ）。
- **U-4（解消）**: 原作に中断（cancel/復元）経路が無いことを命令で確定（§5）。よって「外見を変えて中断→残存」の実機観測は**不要**（そもそも中断が無い）。ポートも back を consume するだけ（`renderer.cpp:9969-9971`）。なお emulator fixture は外見ウィジェットを持たず（`docs/evidence/697/`）、将来 Hair/Eyes/Color を検証するには完全な chargen fixture が要る（別チケット）。

## 来歴

- 2026-12-07 起票。capstone probe 7 本（`v697_probe1`〜`7`, EXIT=0）。`[0xB3B5D8]` 全 4 参照、tick 全ストア列挙、ctor 全ストア、confirm/commit 経路を実読。v696 の §未確定を本裁定で前進（戻さない方向で [部分確定]）。
- 引用: `FUN_005c28f0`(`0x5C2959`)／`FUN_005c2bf0`(`0x5C2C16`)／`FUN_005c4e40`(`0x5C5063` 他)／`FUN_005cdef0`(`0x5CE5B6`, ストア群)／`FUN_005cc200`(`0x5CC277`, `0x5CC960`)／`FUN_005c9fc0`(`0x5C9FF3`/`0x5CA001`)／`FUN_005c9cd0`。vtable `0xA6D38C`(+0x0C=`0x5CC200`, +0x2C=`0x5CE570`)。

## 効くチケット

- **#211**（外見適用）: 原作は live 適用＋非復元。port の「中断で戻す」は原作に無い挙動 → 実装しない。確定には `FUN_00587d20`（open 本体）精査が残る。
- 関連: `v691`（live 適用）・`v696`（commit cb）・`v363`（Done/Return 構造）。
