# y_apply_name_990 — RaceSex OK 適用（X-3: 6 関数）と名前検証（X-4: 0x5CCA77→0x5CCBC8）

- 対象: `Oblivion.exe` 1.2.0.416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`、read-only）。
- dump: `/tmp/opencode/objdump_text.txt`（md5 `e32d8669108dab85c334ce1a8d6f9f7c`、再生成なし）。probe: `/tmp/opencode/y/y_probe1.py`, `/tmp/opencode/y/y_probe2.py`。zword（同一 md5 の `zword/samples/Oblivion.exe`）は範囲確認と decompile の補助のみ。`app/` 非接触・読み取りのみ。
- 採番: **v990**（台帳 `tmp/re/00_numbering_ledger.md` の最終 v890 + 100）。成果物 `tmp/re/y_apply_name_990.md`。
- 判定語: `[確定(命令)]` / `[確定(アドレス)(negative)]` / `[部分確定]` / `[未確定]`。
- 範囲は半開区間。

---

## 事実

### X-3-0 呼出鎖（id 0x62 = Done 確定）

- id `0x62`(98) は `0x5CCBF4: cmp ebx,0x62` / `0x5CCBF7: jne 0x5CCC1C`。真なら `0x5CCBF9`:
  `Player=[0xB333C4]` → `[vtable+0x170]`(=`0x4D9B40` GetBaseForm) → `0x526F00(base Npc)` → `0x5C91E0(menu)`。
- `0x5C91E0` = **`0x5C91E0..0x5C93F0`**（zword `list_functions` extent）。call 列（objdump 実読）:

| site | call |
|---|---|
| `0x5C9280` / `0x5C92DD` | `0x716620` |
| `0x5C934A` | `0x525A70` |
| `0x5C9353` | `0x527C90` |
| `0x5C936F` | `0x52CD50` |
| `0x5C938C` / `0x5C93AC` | `0x5551C0` |
| `0x5C93B4` | `0x5C2F20` |
| `0x5C93C8` | `0x526CE0` |

- **6 関数は `0x5C91E0` の callee** であり、`0x5C2F20` は列の最後（`0x5C93B4`）で呼ばれ、その後 `0x526CE0`（temp 破棄）で終わる。`0x5C91E0` の caller は `0x5C9A97` / `0x5C9CBF` / `0x5C9D55` / `0x5CCC12` の 4 件（`0x5C9Axx`/`0x5C9Cxx`/`0x5C9Dxx` は id 0x62 以外の経路）。
- id `0x62` 経路は **名前を書かない**。名前書込 `0x5C30C0` の caller は `FUN_005CC200` 内 2 件（`0x5CC272` 前置 / `0x5CC8B5` = id `0x0A`）で、`0x5C91E0`/`0x5C2F20` の外にある。

### X-3-1 各関数の効果

| 関数 | extent | 同定 | モデル差替え | ステータス再計算 | 名前再設定 |
|---|---|---|---|---|---|
| `0x716620` | `0x716620..0x716690` | パレット登録解除 walker | 一部（旧モデルノード名の解除） | 無 | 無 |
| `0x525A70` | `0x525A70..0x5263B0` | NPC 頭部生成（FaceGen） | **有** | 無 | 無 |
| `0x527C90` | `0x527C90..0x527E40` | temp FaceGen 構造の ctor | 無 | 無 | 無 |
| `0x52CD50` | `0x52CD50..0x52D100` | NPC 外見データの収集 | 無 | 無 | 無 |
| `0x5551C0` | `0x5551C0..0x555A00` | FaceGen 目/髪ノード生成 | **有** | 無 | 無 |
| `0x526CE0` | `0x526CE0..0x526DAC` | temp FaceGen 構造の dtor | 無 | 無 | 無 |

根拠（命令）:

- `0x716620`（`0x716620..0x716690`、112 B）: `0x716632: mov eax,[esi+8]`（node 名）→ `0x716639: mov edx,[ebx]`（palette）→ `0x71663B: push 0` / `0x71663E: mov eax,[edx+0x50]` / `0x716643: call eax` = **palette の `[+0x50](name, 0)` = 名前の remove**。続いて `0x716645: mov edx,[esi]` / `0x71664B: call [edx+8]`（子ルート取得）→ `0x716655..0x716689` で子（`+0xb6` 個 / `+0xb0` 配列）を再帰。`v461` L558418 の `FUN_00716620`（unregister walker）と同一形。
- `0x525A70`: `0xA53BC0` = `"Cannot create a head for an NPC (%d) (no race or bad race data)."` を `0x525F87` で push、`0xA53B78` = `"Could not correctly handle skinning for duplicate NPC \"%s\" (%08X)."` を `0x5261F1`、`0xA53B28` = `"Cannot create a head for an NPC (%d) that does not have a biped-head node."` を `0x526207` で push（いずれも関数内 extent 内）。**登録側 walker `0x7165B0` を `0x52607D`/`0x526144` で呼ぶ**（`0x716620` の対）。第 1 引数 `edi = [Player vtable+0x170]` の戻り（NPC base、`ecx=edi`）。
- `0x527C90`: temp 構造（`+0x74`/`+0x84`/`+0x94`/`+0xa4` に `0xA5395C`/`0xA53964`/`0xA3640C`/`0xA539BC` を vtable として store、`+0x78`/`+0x88`/`+0x98`/`+0xa8` を TArray 状に初期化）。文字列参照 0、外部効果 0。`0x526CE0` の対。
- `0x52CD50`: `ecx = [edi+0xE8]`（`edi` = NPC base。`[NPC+0xE8]` = race。`0x5EA720` が `[base+0xE8]` の TESFullName 名を返すのと同系）、`arg1 = NPC`、`arg2 = &temp`。`0x5221C0(race, npc)` の後、`NPC+0x1C8`/`+0x1CC`/`+0x1E8`/`+0x1D0` を `temp+0x60`/`+0x68`/`+0x64`/`+0x6C`、`0x519D20(NPC)` の結果（性別ビット）を `temp+0x70` に格納。`0x52D0A2` で `0xA549D8` = `"Characters\Eyes\EyeDefault.dds"`（既定目）。temp の 4 配列（`+0x74`/`+0x84`/`+0x94`/`+0xa4`）を埋める。 = 外見データ収集。命令列そのものはモデルを触らない。
- `0x5551C0`: `0xA53C58` = `"FaceGenEyeLeft"`（`0x555703`）、`0xA53C48` = `"FaceGenEyeRight"`（`0x555757`）、`0xA53ABC` = `"FaceGenHair"`（`0x5557AB`）のノードを組み、`0x7B8940`（シーン attach 系）と `0x707530`/`0x551140` で接続。`arg1=&temp`、`arg2=model`。 = 目/髪ノードの生成・attach。
- `0x526CE0`: `+0xa4`/`+0x94`/`+0x84`/`+0x74` に vtable を戻し、`+0xa8`/`+0x98`/`+0x88`/`+0x78` を `0x401F20` で free。 = temp の dtor。

### X-3-2 `0x5C2F20`（`0x5C2F20..0x5C30C0`）の効果

call 列（objdump 実読）:

- `0x5C2F5D: call 0x550240`（引数 = `[GetBaseForm(Player)+0xC]` = formID）。`v365`: `0x550240` は `"%08X"` + `ModBody`/`ModUpperBodyMale`/`ModUpperBodyFemale` を `[0xB35300]` に登録 = **ボディモデルのノード名**。
- `[Player+0x58]`（process）vtable `+0x5C`（`0x5C2F79`）/ `+0x31C`(1)（`0x5C2F8E`）/ `+0x318`(Player)（`0x5C2FA1`）。`v365`: `+0x5C` impl `0x602A70` は NPC formType と `[npc+0x104]` でゲートする live 適用。
- `0x5C2FD9: call 0x5E02E0`、`0x5C3013: call 0x6600D0(Player,0)` = `[Player+0x104]`、`0x5C304C: call 0x660110(Player,1)` = `[Player+0x5D0]`。
- `0x5C3067..0x5C3098`: `0xB26DC4` の 9 dword = **単位行列**（`1,0,0, 0,1,0, 0,0,1`、実読）を、`0x660110(Player,1)` の戻りの先頭子ノード `+0x30` へコピー（= ノード変換のリセット）。
- `0x5C3089: call 0x4D7C50`（`[Player+0x1C]` = NPC base で `[+4]==0x23` と `[+0xE8]!=0` をゲートする外見更新。`0x4D7C50` は `0x519D20` と `0x4D6BC0`/`0x4D6B90`（arg<=1 のフラグ処理）を呼ぶ）。
- `0x5C30A2: call 0x434020([0xB33A10], 5)`。

→ **モデル/外見の適用**（ボディ名・process 適用・ノード変換・race 外見）。範囲内に `push 0xFDE` = 0、`[reg+0xA4]` への名前書込 = 0、AV/属性 writer 呼出（`0x5F1910`/`0x5F1970`/`0x5F1A60`/`0x51C0F0`/`0x65FCA0`/`0x65D270`）= 0（probe2）。**名前再設定なし、直接のステータス再計算なし**。

### X-4-1 検証規則（`0x5CCA77` → `0x5CCBC8`、`FUN_005CC200` 内）

到達条件（実読）:

- `0x5CC277: cmp ebx,0x5A` / `0x5CC27A: jne 0x5CC8BA` → id `0x5A`(90)。
- `0x5CC2D0: jnp 0x5CCA77`（`[menu+4].user0` と選択タイル `.user0` の float 比較が等しい = Main ページ）。**名検証は id 90 かつ Main ページのみ**。

アルゴリズム（`0x5CCA77`..`0x5CCBC8`、すべて objdump 実読）:

```
0x5CCA7A  push 0xFDE                     ; GetString([menu+0x30], 0xFDE)
0x5CCA80  [esp+0x16] = 1                 ; flag（非空白なし=1）
0x5CCA90..0x5CCA99  strlen
0x5CCA9B  je 0x5CCADF                    ; 長さ 0
0x5CCAA0..0x5CCADD  各文字 cmp byte [eax+edi],0x20   ; スペース比較
0x5CCAB3  [esp+0x12] = bl (0)            ; 非スペース発見で flag=0
0x5CCADF  strcmp(name, [0xB39440])   (0x98539F)
0x5CCAFE  je 0x5CCBB7                    ; == sEnterName → 拒否
0x5CCB04  cmp [esp+0x12],bl / 0x5CCB08 jne 0x5CCBB7  ; flag!=0（空/全空白）→ 拒否
0x5CCB0E  受理
```

- `0xB39440` = `sEnterName` = `"Enter character name."`（実体 `0xA63B00`）。
- 拒否パス `0x5CCBB7`: `[0xB39438]` = `sNoNameCharacter` = `"You must first enter a valid name."`（実体 `0xA63AD0`）を `0x579C10`（メッセージボックス）で表示（`0x5CCBC8: call 0x579C10`）。
- 受理パス `0x5CCB0E`: `0x5CCB26: call 0x5E32F0(Player)` = `[Player vtable+0x170]` = NPC base → `[base+0xE8]` = **race**。`+0x18`(TESFullName) `[+4]` = **race 名**。`0x5CCB3C: mov al,[ecx]`（race 名の頭 1 文字）を `0x5CCB3E..0x5CCB62` で `a e i o u A E I O U` と比較 → 母音 `[0xB38668]` / 非母音 `[0xB38660]` を冠詞に、`"%s %s?"`（`0xA6B4D8`）を `0x402E30` で sprintf → `0x579C10`（callback `0x5C2BA0`）で確認ダイアログ。

### X-4-2 許可/拒否（Done の規則、1 文字種ずつ）

| 条件 | 判定 | 根拠 |
|---|---|---|
| 空（0 byte） | **拒否** | `0x5CCA9B`→`0x5CCADF`（flag=1）→ `0x5CCB08 jne` |
| 空白のみ（例 `"   "`） | **拒否** | `0x5CCAA3` の `cmp ... ,0x20` が全一致 → flag 維持 → `0x5CCB08 jne` |
| 空白を含む（非空白が 1 文字以上、placeholder 以外。例 `"Bendu Olo"`, `"a b"`） | **許可** | `0x5CCAB3` flag=0 → `0x5CCB04` 通過 → `0x5CCB0E` |
| 空白 1 文字 `" "` | **拒否**（空白のみ扱い） | 全スペース |
| 英字 / 数字 / 記号 / 句読点 | **許可**（非空白扱い） | `0x5CCAAD` は `0x20` のみ比較 |
| TAB(0x09) / 制御(0x00-0x1F, 0x7F) / 高位バイト(0x80-0xFF) | Done では **許可**（非空白扱い）。入力欄が挿入できるかは未確認 | `0x5CCAAD` は `0x20` のみ比較 |
| ちょうど `"Enter character name."`（sEnterName、バイト一致） | **拒否** | `0x5CCAF4` `strcmp` → `0x5CCAFE je 0x5CCBB7` |
| `"Enter character name. "`（末尾空白）/ 大小違い / 一字違い | **許可** | `0x98539F` はバイト比較（大小同一視の call なし）で不一致 |
| 長さ上限 | **Done には無い**。実効上限は入力時の描画幅 | `0x583DDA: add eax,0xFFFFFFFB`（wrapwidth − 5）→ `editor+0xC`、`0x57DE40: cmp eax,[esi+0xC]`（幅 <= 上限で受理） |
| 重複判定（保存名・他 NPC 名との一致） | **無し** | `FUN_005CC200` 内 `call 0x4DA2A0`（保存名 getter）= 0、`call 0x98539F` = 1（相手は `[0xB39440]` のみ） |
| プレースホルダ一致 | **拒否** | 上記 sEnterName 行 |

- 幅上限の元値: XML `race_sex_menu.xml:53` `<wrapwidth> 425 </wrapwidth>`。`editor+0xC = 425 − 5 = 420`（`0x583DDA` の `+0xFFFFFFFB`）。文字数上限（XML `maxlength`）は 0 件。
- **書込と検証は別サイト**: `0x5CC272: call 0x5C30C0` は editor active のとき Done の dispatch 前に走り、`0x5C30C0` が `0x58CED0`（tile `0xFDE`）と `lea ecx,[edi+0xA4]; call 0x4028D0`（`0x5C30FD`/`0x5C3103`、`[player vfunc+0x170]+0xA4`）を **無条件** に実行する。検証（`0x5CCA77`）はこの後。→ 拒否（空/placeholder）でも、その時点でフィールド文字列は player 名へ書かれている。
- 初期表示（別関数、`0x5CBC00` 近傍）: `0x4DA2A0`（player 名）と `0xB3B4D0` / `"Bendu Olo"`（実体 `0xA6D3E8`）を `0x98539F` で比較し、既定名なら `0xFDE` に `sEnterName` を `0x58CED0` で SetString（`0x5CBC0B`/`0x5CBC28`/`0x5CBC60`）。→ 未設定時はフィールドに placeholder が出て、Done で拒否される。

### X-4-3 port（`race_sex_panel`）との差分（修正はしない）

| # | 差分 | exe | port | 根拠 |
|---|---|---|---|---|
| D1 | 空白の扱い | 内部空白は許可（全空白のみ拒否） | `' '`/`\t` を含めば `HasSpace` で拒否 | `app/src/main/cpp/ui/race_sex_panel.cpp:1017-1023` |
| D2 | 「変更なし」判定 | フィールド文字列と **定数 placeholder `sEnterName`** のバイト一致 | `name == current_name_`。renderer が `current_name_` を空で seed するため実質不発 | `race_sex_panel.cpp:1022`, `engine/renderer.cpp:9320` |
| D3 | placeholder | 一致で **拒否** | placeholder の概念なし。初期値を `"Adventurer"` にしており、`"Enter character name."` を入力しても許可 | `engine/renderer.cpp:9318`, `race_sex_panel.cpp:1017-1023` |
| D4 | 拒否メッセージ | 全拒否で `sNoNameCharacter` `"You must first enter a valid name."` の 1 本 | `"You must enter a name."` / `"Names cannot contain spaces."` / `"That is already your name."` の 3 本 | `race_sex_panel.cpp:1045-1047` |
| D5 | 確認文の主語 | **race 名**（`0x5E32F0`→`[base+0xE8]`(race)→`+0x18`→名）と、その頭文字で a/an | `articleFor(player_name_)` + `player_name_`（入力名） | `race_sex_panel.cpp:1026-1036`, `1054-1055` |
| D6 | 名前書込のタイミング | Done クリック時（editor active）に検証・確認の**前**に player 名へ書く | Yes の後 `chargen::commit` で書く | `chargen_commit.cpp:45-46`, `renderer.cpp:9292` |
| D7 | コメント/契約 | — | ヘッダの「empty, contains a space, or is unchanged from the current one (0x5CCA77)」は exe と不一致 | `app/src/main/cpp/ui/race_sex_panel.h:318-320` |
| D8 | 適用内容（モデル） | 頭部生成 `0x525A70`、FaceGen 目/髪 `0x5551C0`、パレット解除 `0x716620`、ボディ名 `0x550240` を適用 | モデル/頭部/FaceGen/パレットの適用なし | 上記 X-3 と `npc_manager.cpp:394-425`, `player.cpp:200-` |
| D9 | 適用内容（ステータス） | id 0x62 経路に AV/属性 writer なし | race の ATTR・スキルボーナス・spell を `Player::applyRace` で適用 | `player.cpp:200-`, `chargen_commit.cpp:20-42` |
| D10 | 適用の条件 | `0x5C91E0` は id 0x62 で無条件 | race 変更 or 性別変更のときだけ `applyRaceToPlayer` | `chargen_commit.cpp:32-42` |
| D11 | caret 表示 | `0x7F`（`FUN_00580120` の `add bl,0x7f`） | `'_'` | `race_sex_panel.cpp:1010-1014` |

---

## 判定

- X-3-a `0x716620` = パレット unregister walker（旧ノード名の解除）: PASS。`[確定(命令)]`（v461 と一致）
- X-3-b `0x525A70` = NPC 頭部生成: PASS（`[確定(命令)]`）。モデル=有 / ステータス=無 / 名前=無。
- X-3-c `0x527C90` = temp ctor: PASS。モデル/ステータス/名前 すべて無。`[確定(命令)]`
- X-3-d `0x52CD50` = 外見データ収集: PASS。モデル/ステータス/名前 すべて無（データ準備のみ）。`[確定(命令)]`
- X-3-e `0x5551C0` = FaceGen 目/髪生成・attach: PASS。モデル=有 / ステータス=無 / 名前=無。`[確定(命令)]`
- X-3-f `0x526CE0` = temp dtor: PASS。すべて無。`[確定(命令)]`
- X-3-g `0x5C2F20` = ボディ/外見の適用（モデル差替え系）: PASS。直接のステータス writer = 0、名前書込 = 0。`[確定(命令)(negative)]`（indirect vfunc 内部の再計算は不可知 = `[部分確定]`）
- X-4-a 到達条件（id 0x5A かつ Main）: PASS。`[確定(命令)]`
- X-4-b 許可/拒否（D1..D8 の表）: PASS。`[確定(命令)]`
- X-4-c **プレースホルダ一致は拒否**: PASS（`0x5CCAFE je 0x5CCBB7` → `sNoNameCharacter`）。`[確定(命令)]`
- X-4-d 長さ上限は Done に無く、入力時のみ幅 420px: PASS（`0x583DDA`/`0x57DE40`、XML wrapwidth 425）。`[確定(命令)]`
- X-4-e 重複判定なし: PASS。`[確定(アドレス)(negative)]`
- port 突合: 差分 11 件（上表 D1..D11）。D1/D2/D5 は **規則の不一致**、D3 は placeholder の欠落、D6/D9/D10 は適用時点・内容の不一致。`[確定(命令)]`（port 側はソース実読）

---

## 陰性対照

- **LE 絶対（search_bytes）**: exe 内 `struct.pack('<I', VA)` の出現 = `0x5C2F20` **0** / `0x716620` **0** / `0x525A70` **0** / `0x527C90` **0** / `0x52CD50` **0** / `0x5551C0` **0**。call は rel32 のため LE 絶対は 0（0 件は objdump の `call 0x...` で裏取り済み）。
- **検索器生存（陽性）**: 同じ方法で `0x5CC200` = **1**（RaceSexMenu vtable slot3 `0xA6D398`、v820 と同値）。→ LE 探索は盲目ではない。`[確定(アドレス)(negative)]`
- **X-4 の一意性**: `FUN_005CC200`（`0x5CC200..0x5CEB70`）内で `call 0x98539F` = **1**（`0x5CCAF4`）、`ds:0xB39440` 読取 = **1**（`0x5CCAE2`）、`call 0x4DA2A0`（保存名 getter）= **0**、`call 0x58CED0`（SetString）= **0**。→ 名前比較は placeholder 1 件のみ、保存名比較・重複判定は無い。
- **適用範囲の否定**: `0x5C91E0..0x5C93F0` と `0x5C2F20..0x5C30C0` で `push 0xFDE` = 0、`[reg+0xA4]` への `mov DWORD PTR`（temp vtable 以外）= 0、AV writer call = 0。
- **誤検出の除外**: `0x527C90`/`0x526CE0` の `mov DWORD PTR [esi+0xA4],0xA539BC` は **temp 構造の vtable store**（`0x526D19`/`0x527CFC` 近傍）であり player 名 `+0xA4`（`lea ecx,[edi+0xA4]` + `0x4028D0`）ではない。

---

## 未確認

- `0x5C2F20` の indirect call（process `+0x5C`/`+0x31C`/`+0x318`、`0x434020`）の内部が属性/スキルを再計算するか。直接の AV writer は範囲内 0 だが、`0x602A70` 等の下流は未走査。
- 確認ダイアログの冠詞実体 `[0xB38660]`/`[0xB38668]`、ボタン文字列 `[0xB38CF0]`/`[0xB38CF8]`/`[0xB38D00]` の実値（静的像では未初期化、実行時充填）。
- editor が TAB/制御文字/高位バイトを挿入できるか（Done 判定の外。`0x57FF50` に文字種フィルタは見えないが網羅走査はしていない）。
- `0x5CBC00` 近傍の race_name builder 関数の正確な head（`list_functions` の index に現れない）。
- `git fetch` は WSL から `ssh.exe` 不在で失敗。`HEAD == origin/master == 01ab1415` はローカル ref で一致（fetch による確認は未実施）。

---

## 次

- `0x602A70` と `0x434020` の本体を読み、`0x5C2F20` の indirect 経路にステータス再計算が含まれるかを確定する（残点 X-3-g の [部分確定] を閉じる）。
- `[0xB38660]`/`[0xB38668]` の実行時値を GMST 登録 site から特定する（冠詞 a/an の一次確認）。
- port 差分 D1..D11 をチケット化する（本便は列挙のみ、修正しない）。

## 来歴

- 2026-12-10 起票（RE 並行レーン Y・read-only）。dump `/tmp/opencode/objdump_text.txt`（再生成なし）+ exe 直読 + zword（同一 md5）。probe `/tmp/opencode/y/y_probe1.py`・`y_probe2.py`。採番 v990（v890 + 100）。先行: `v717`（名前欄）、`v769`（名前 unchanged）、`v585`（sEnterName/sNoNameCharacter）、`v820`（id 0x62 と 0x5C2F20）、`v365`（0x550240/0x5C2F20 保存先）、`v461`（0x716620 unregister walker）、`b14`（vtable slot）。`app/` 非接触。
