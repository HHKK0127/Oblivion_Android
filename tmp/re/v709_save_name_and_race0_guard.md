id: v709
title: v709 — 保存名 `[0xB39440]`（#20）と race=0 ガード（#16）
claim: 判定語彙: [確定(命令)] / [確定(コード)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0xB39440, 0xFDE, 0x5222D0, 0x5CCAE2, 0x4055E0, 0x419A70, 0x5C29E6, 0x5C2AC0, 0x5C91E0, 0x5CBC60, 0x9F7B3B, 0x5C30FD
evidence: 確定(命令), 確定, 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 0xB39440, status: hypothesis, text: "# v709 — 保存名 `[0xB39440]`（#20）と race=0 ガード（#16）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0xB39440, status: hypothesis, text: "## 第1節: `#20` — 保存名 `[0xB39440]` と「変更なし」判定"}
  - {target: 0xB39440, status: hypothesis, text: "- **`[0xB39440]` はグローバル文字列オブジェクト**（`BSStringT`）`[確定(命令)]`:"}
  - {target: 0x9F7B3B, status: hypothesis, text: "- static init `0x9F7B3B`: `mov ecx, 0xB39440; call 0x419A70`（`0x419A70` = 文字列 ctor、v634）。"}
  - {target: 0xA22FA0, status: hypothesis, text: "- static atexit `0xA22FA0`: `mov ecx, 0xB39440; jmp 0x4055E0`（`0x4055E0` = 文字列 dtor）。"}
  - {target: 0xB39438, status: hypothesis, text: "- 隣接に `0xB39438`（`0xA22F90`）・`0xB39448`（`0x9F7B5A`）等も同型の文字列。"}
  - {target: 0x5CBC60, status: hypothesis, text: "| 0 | `0x5CBC60` | `FUN_005ca010`（chargen init） | `mov ecx,[0xB39440]` → `push` → `SetStr(0xFDE)` | **読み** |"}
  - {target: 0x5CCAE2, status: hypothesis, text: "| 1 | `0x5CCAE2` | `FUN_005cc200`（HandleClick） | `mov edi,[0xB39440]` → `strcmp(GetStr(0xFDE), edi)` | **読み** |"}
  - {target: 0x9F7B3B, status: hypothesis, text: "| 2 | `0x9F7B3B` | static init | `mov ecx,0xB39440; call ctor` | ctor 引数 |"}
  - {target: 0xA22FA1, status: hypothesis, text: "| 3 | `0xA22FA1` | static atexit | `mov ecx,0xB39440; jmp dtor` | dtor 引数 |"}
  - {target: 005cc200, status: hypothesis, text: "- **V-653-1 の比較命令** `[確定(命令)]`（`FUN_005cc200` @ `0x5CCAE2`〜）:"}
  - {target: 0x5CCAE2, status: hypothesis, text: "- `0x5CCAE2 mov edi, dword ptr [0xB39440]`（保存名）"}
  - {target: 0x5CCAE8, status: hypothesis, text: "- `0x5CCAE8 push 0xFDE`（trait string）→ `0x5CCAED call 0x588C10`（GetString → UI の現在名）"}
  - {target: 0x5CCAF2, status: hypothesis, text: "- `0x5CCAF2 push edi` / `push eax` → `0x5CCAF4 call 0x98539F`（**`strcmp`**）"}
  - {target: 0x5CCAF9, status: hypothesis, text: "- `0x5CCAF9 add esp,8` / `0x5CCAFC test eax,eax` / `0x5CCAFE je 0x5CCBB7`（**等しい → 「変更なし」分岐へ**）。"}
  - {target: 0xFDE, status: hypothesis, text: "- → 「変更なし」判定 = **`strcmp(現在名(0xFDE), [0xB39440]) == 0`**。"}
  - {target: 005ca010, status: hypothesis, text: "- **保存名の生成元**: `FUN_005ca010`（@ `0x5CBC42`〜）は `call 0x4DA2A0`（player 名取得）→ 結果を `0xB3B4D0`（char バッファ）へ 1 文字ずつコピー（`0x5CBC52`〜`0x5CBC5E`）し、**`0xB39440` を `SetStr(0xFDE)` に渡す**（`0x5CBC60`〜）。→ `[0xB39440]` は**読み出し専用**で、UI 名の初期値に使われる。"}
  - {target: 005C30C0, status: hypothesis, text: "- **name 適用** `FUN_005C30C0`（id10 通知経路）`[確定(命令)]`: `0x580120`/`0x438DB0` で UI 名を取得 → `0x5C30FD lea ecx,[edi+0xa4]; call 0x4028d0`（**`[npc+0xA4]` へ書込**）＋ `SetStr(0xFDE)`。**`[0xB39440]` は書かない**。"}
  - {target: 0xB39440, status: hypothesis, text: "| `[0xB39440]` の実体 | グローバル文字列（保存名）。ctor `0x419A70` / dtor `0x4055E0` | 0x9F7B3B / 0xA22FA1 | `[確定(命令)]` |"}
  - {target: 005ca010, status: hypothesis, text: "| 読み手 | `FUN_005ca010`（UI 名の初期化）と `FUN_005cc200`（変更なし判定の strcmp） | 0x5CBC60 / 0x5CCAE2 | `[確定(命令)]` |"}
  - {target: 0xFDE, status: hypothesis, text: "| V-653-1 の比較 | `strcmp(GetStr(0xFDE), [0xB39440]) == 0` | 0x5CCAF2-0x5CCAFE | `[確定(命令)]` |"}
  - {target: 0xB39440, status: hypothesis, text: "| 空/未設定時 | **`[0xB39440]` は書かれない＝常に空のまま** → 比較は「現在名が空か」に近い | 書き手 0 件 | `[部分確定]` |"}
  - {target: 0xB39440, status: hypothesis, text: "- **含意（#20）**: port が「比較相手を空文字で代用」（`renderer.cpp`）しているのは、**原作の `[0xB39440]` が実際に空（書き手 0 件）**であることと整合。→ port の空文字代用は**逸脱ではなく canon の可能性が高い**。ただし「保存名を書く経路が別（セーブ/ロードの memcpy 等）に存在する」可能性は残る `[部分確定]`。"}
  - {target: 0xB39440, status: hypothesis, text: "- **NC-1（空でない保存名で比較成立）**: **不能**。`[0xB39440]` の書き手が 0 件のため、非空の保存名を注入できない（＝停止条件「`[0xB39440]` の書き手が 0 件」に該当）。"}
  - {target: 005C30C0, status: hypothesis, text: "- **NC-2（name 適用は別関数）**: `FUN_005C30C0` は `[npc+0xA4]` を書き、`[0xB39440]` は書かない（0x5C30FD vs refs 4 件）。→ 「保存名」と「NPC 名」は別 `[確定(命令)]`。"}
  - {target: 005c28f0, status: hypothesis, text: "- chargen commit 経路を全読み（`FUN_005c28f0` `0x5C28F0..0x5C2B41`、`FUN_005c9cd0` `0x5C9CD0..0x5C9F54`）`[確定(命令)]`。"}
  - {target: 005c28f0, status: hypothesis, text: "- `FUN_005c28f0`（commit cb）: 書込は `[0xB3B5D8]=1`・`[player+0x184]=0`・`[player+0x1DC]=0`（v696）。class 再適用は **両枝で `0x5222D0(ebp,1)`** を無条件に呼ぶ（`0x5C29E6` 非等値尾 / `0x5C2AC0` 等値枝）。**race formID==0 を判定する `cmp` は無い**。"}
  - {target: 005c9cd0, status: hypothesis, text: "- `FUN_005c9cd0`（confirm-stage2 commit）: `0x5273A0(edi=playerNPC)`・`0x5C91E0` を呼び、`0x553B30`/`0x5221C0` で値を計算し `[esi+0x880]` 等へ。**race==0 の `cmp`／早期 return は無い**。"}
  - {target: 0x5222D0, status: hypothesis, text: "| 0 のとき何が起きるか（原作） | 判別なし＝無条件に class 再適用（`0x5222D0`）へ進む | 0x5C29E6 / 0x5C2AC0 | `[部分確定]` |"}
  - {target: 0x5222D0, status: hypothesis, text: "- ただし「0 を適用した結果どうなるか（クラッシュ/クランプ）」は apply 先 `0x5222D0`/`0x5C91E0` の内部に依存し、本裁定では踏んでいない `[未確定]`。"}
  - {target: 005c28f0, status: hypothesis, text: "- **NC-4（class 再適用は両枝）**: `FUN_005c28f0` の等値/非等値どちらの枝でも `0x5222D0` を呼ぶ（0x5C29E6 / 0x5C2AC0）。→ 「class 未変更なら class を適用しない」仮説を否定 `[確定(命令)]`。"}
  - {target: 0xB39440, status: hypothesis, text: "- **#20**: `[0xB39440]` を書く経路が別（セーブ/ロードの一括コピー等）に存在するか。本裁定は `.text` の直接参照のみ。→ 「保存名は常に空」が結論だが、間接書込は未踏。"}
  - {target: 0x5222D0, status: hypothesis, text: "- **#16**: race=0 を実際に適用したときの `0x5222D0`/`0x5C91E0` 内部挙動（クラッシュ/クランプ）。"}
  - {target: 0x98539F, status: hypothesis, text: "- `0x98539F` が `strcmp` であることは既知の stdcall パターン（`push a; push b; call; add esp,8`）からの同定で、内部未読 `[部分確定]`。"}
  - {target: 0xB39440, status: hypothesis, text: "- 2026-12-07 起票。capstone probe 4 本（`v709_probe1`〜`4`, EXIT=0）。`[0xB39440]` は 4 参照（読み2/ctor/dtor）、書き手 0 → 停止条件。commit 経路 2 関数を全読み。"}
  - {target: 0xB39440, status: hypothesis, text: "- 停止条件に該当: **`[0xB39440]` の書き手が 0 件**（第1節）。第2節は独立に完遂。"}
値表: claims.tsv#38747-38783, targets.tsv

# v709 — 保存名 `[0xB39440]`（#20）と race=0 ガード（#16）

- 対象チケット: **#20**（V-653-1 本体・Panel chargen の「変更なし」判定）・**#16**（chargen::commit の race 適用ガード）。
- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 取得: capstone 5.0.7（`uv run --with capstone python`、`D:\re\v709_probe1.py`〜`probe4.py`、全 EXIT=0、出力 `out\v709_probe{1..4}.txt`）。**読み取りのみ（コード変更なし）**。
- 判定語彙: `[確定(命令)]` / `[確定(コード)]` / `[部分確定]` / `[未確定]`。

---

## 第1節: `#20` — 保存名 `[0xB39440]` と「変更なし」判定

### 事実

- **`[0xB39440]` はグローバル文字列オブジェクト**（`BSStringT`）`[確定(命令)]`:
  - static init `0x9F7B3B`: `mov ecx, 0xB39440; call 0x419A70`（`0x419A70` = 文字列 ctor、v634）。
  - static atexit `0xA22FA0`: `mov ecx, 0xB39440; jmp 0x4055E0`（`0x4055E0` = 文字列 dtor）。
  - 隣接に `0xB39438`（`0xA22F90`）・`0xB39448`（`0x9F7B5A`）等も同型の文字列。
- **`.text` 内の参照は 4 件のみ**（`40 94 B3 00` の全出現）`[確定(命令)]`:

| # | VA | 所属 | 命令 | 種別 |
|---|---|---|---|---|
| 0 | `0x5CBC60` | `FUN_005ca010`（chargen init） | `mov ecx,[0xB39440]` → `push` → `SetStr(0xFDE)` | **読み** |
| 1 | `0x5CCAE2` | `FUN_005cc200`（HandleClick） | `mov edi,[0xB39440]` → `strcmp(GetStr(0xFDE), edi)` | **読み** |
| 2 | `0x9F7B3B` | static init | `mov ecx,0xB39440; call ctor` | ctor 引数 |
| 3 | `0xA22FA1` | static atexit | `mov ecx,0xB39440; jmp dtor` | dtor 引数 |

- **V-653-1 の比較命令** `[確定(命令)]`（`FUN_005cc200` @ `0x5CCAE2`〜）:
  - `0x5CCAE2 mov edi, dword ptr [0xB39440]`（保存名）
  - `0x5CCAE8 push 0xFDE`（trait string）→ `0x5CCAED call 0x588C10`（GetString → UI の現在名）
  - `0x5CCAF2 push edi` / `push eax` → `0x5CCAF4 call 0x98539F`（**`strcmp`**）
  - `0x5CCAF9 add esp,8` / `0x5CCAFC test eax,eax` / `0x5CCAFE je 0x5CCBB7`（**等しい → 「変更なし」分岐へ**）。
  - → 「変更なし」判定 = **`strcmp(現在名(0xFDE), [0xB39440]) == 0`**。
- **保存名の生成元**: `FUN_005ca010`（@ `0x5CBC42`〜）は `call 0x4DA2A0`（player 名取得）→ 結果を `0xB3B4D0`（char バッファ）へ 1 文字ずつコピー（`0x5CBC52`〜`0x5CBC5E`）し、**`0xB39440` を `SetStr(0xFDE)` に渡す**（`0x5CBC60`〜）。→ `[0xB39440]` は**読み出し専用**で、UI 名の初期値に使われる。
- **name 適用** `FUN_005C30C0`（id10 通知経路）`[確定(命令)]`: `0x580120`/`0x438DB0` で UI 名を取得 → `0x5C30FD lea ecx,[edi+0xa4]; call 0x4028d0`（**`[npc+0xA4]` へ書込**）＋ `SetStr(0xFDE)`。**`[0xB39440]` は書かない**。

### 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| `[0xB39440]` の実体 | グローバル文字列（保存名）。ctor `0x419A70` / dtor `0x4055E0` | 0x9F7B3B / 0xA22FA1 | `[確定(命令)]` |
| 書き手 | **0 件**（`.text` 全走査で書き込み命令なし） | refs 4 件は全て読み/ctor/dtor | `[確定(命令)(negative)]` |
| 読み手 | `FUN_005ca010`（UI 名の初期化）と `FUN_005cc200`（変更なし判定の strcmp） | 0x5CBC60 / 0x5CCAE2 | `[確定(命令)]` |
| V-653-1 の比較 | `strcmp(GetStr(0xFDE), [0xB39440]) == 0` | 0x5CCAF2-0x5CCAFE | `[確定(命令)]` |
| 空/未設定時 | **`[0xB39440]` は書かれない＝常に空のまま** → 比較は「現在名が空か」に近い | 書き手 0 件 | `[部分確定]` |

- **含意（#20）**: port が「比較相手を空文字で代用」（`renderer.cpp`）しているのは、**原作の `[0xB39440]` が実際に空（書き手 0 件）**であることと整合。→ port の空文字代用は**逸脱ではなく canon の可能性が高い**。ただし「保存名を書く経路が別（セーブ/ロードの memcpy 等）に存在する」可能性は残る `[部分確定]`。

### 陰性対照

- **NC-1（空でない保存名で比較成立）**: **不能**。`[0xB39440]` の書き手が 0 件のため、非空の保存名を注入できない（＝停止条件「`[0xB39440]` の書き手が 0 件」に該当）。
- **NC-2（name 適用は別関数）**: `FUN_005C30C0` は `[npc+0xA4]` を書き、`[0xB39440]` は書かない（0x5C30FD vs refs 4 件）。→ 「保存名」と「NPC 名」は別 `[確定(命令)]`。

---

## 第2節: `#16` — race=0 ガード

### 事実

- chargen commit 経路を全読み（`FUN_005c28f0` `0x5C28F0..0x5C2B41`、`FUN_005c9cd0` `0x5C9CD0..0x5C9F54`）`[確定(命令)]`。
- `FUN_005c28f0`（commit cb）: 書込は `[0xB3B5D8]=1`・`[player+0x184]=0`・`[player+0x1DC]=0`（v696）。class 再適用は **両枝で `0x5222D0(ebp,1)`** を無条件に呼ぶ（`0x5C29E6` 非等値尾 / `0x5C2AC0` 等値枝）。**race formID==0 を判定する `cmp` は無い**。
- `FUN_005c9cd0`（confirm-stage2 commit）: `0x5273A0(edi=playerNPC)`・`0x5C91E0` を呼び、`0x553B30`/`0x5221C0` で値を計算し `[esi+0x880]` 等へ。**race==0 の `cmp`／早期 return は無い**。
- → **原作の commit 経路に race=0 ガードは存在しない**。`#16` の `npcMgr && player.raceFormID` は **port 独自のガード**（`renderer.cpp` 系）`[確定(コード)]`。

### 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| race=0 ガードの位置（原作） | **存在しない**（commit 経路に `cmp race,0` なし） | §2 全読み | `[確定(命令)(negative)]` |
| 0 のとき何が起きるか（原作） | 判別なし＝無条件に class 再適用（`0x5222D0`）へ進む | 0x5C29E6 / 0x5C2AC0 | `[部分確定]` |
| ガードが効く呼び出し元 | port 側のみ（原作に対応なし） | `[確定(コード)]` | `[確定]` |

- **含意（#16）**: 原作は race 未選択（0）でも commit を止めない。port の `raceFormID` ガードは**原作に無い分岐**で、「race を 0 に戻す」操作を原作は拒まない。→ port のガードは要見直し（原作挙動に寄せるなら、0 でも適用経路を通す）。
  - ただし「0 を適用した結果どうなるか（クラッシュ/クランプ）」は apply 先 `0x5222D0`/`0x5C91E0` の内部に依存し、本裁定では踏んでいない `[未確定]`。

### 陰性対照

- **NC-3（非 0 でガードを通らない）**: 原作にガードが無いので「ガードを通らない」は自明（`cmp` 不存在）`[確定(命令)]`。port 側は `player.raceFormID != 0` でガードを抜ける（`[確定(コード)]`）。
- **NC-4（class 再適用は両枝）**: `FUN_005c28f0` の等値/非等値どちらの枝でも `0x5222D0` を呼ぶ（0x5C29E6 / 0x5C2AC0）。→ 「class 未変更なら class を適用しない」仮説を否定 `[確定(命令)]`。

---

## 未確定

- **#20**: `[0xB39440]` を書く経路が別（セーブ/ロードの一括コピー等）に存在するか。本裁定は `.text` の直接参照のみ。→ 「保存名は常に空」が結論だが、間接書込は未踏。
- **#16**: race=0 を実際に適用したときの `0x5222D0`/`0x5C91E0` 内部挙動（クラッシュ/クランプ）。
- `0x98539F` が `strcmp` であることは既知の stdcall パターン（`push a; push b; call; add esp,8`）からの同定で、内部未読 `[部分確定]`。

## 来歴

- 2026-12-07 起票。capstone probe 4 本（`v709_probe1`〜`4`, EXIT=0）。`[0xB39440]` は 4 参照（読み2/ctor/dtor）、書き手 0 → 停止条件。commit 経路 2 関数を全読み。
- 効くチケット: **#20**（保存名の「変更なし」判定・空文字代用の canon 性）・**#16**（race=0 ガードは port 独自＝原作は止めない）。
- 停止条件に該当: **`[0xB39440]` の書き手が 0 件**（第1節）。第2節は独立に完遂。
