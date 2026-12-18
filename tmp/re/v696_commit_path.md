id: v696
title: v696 — コミット経路 `FUN_005C28F0` の書き込み全列挙（#211 / #234）
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定]。全アドレスは 0xXXXXXX [capstone]。
status: confirmed
kind: 確定
targets: 0x184, 0x1DC, 0x5C28F0, 0x170, 0xB37D00, 0x104, 0x5C2ABC, 0xB3B5D8, 0x5C29F1, 0x5C2A01, 0xb333c4, 0x5C2959
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 原作 EXE: `Oblivion.exe` v1.2.0416（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`。`D:\\re\\Oblivion.exe` と同一）。"}
  - {target: 005C28F0, status: hypothesis, text: "- 関数境界: **`FUN_005C28F0` = `0x5C28F0..0x5C2B41`（163 命令、末尾 `0x5C2B41 ret` / `0x5C2B42 int3`）** `[確定(命令)]`。直後の head は `0x5C2B50`。"}
  - {target: 0xB37D00, status: hypothesis, text: "- 関連既存裁定: `tmp/re/v363_racesex_cancel_exit_ruling.md` §4.2（cb C の構造）／`v479_cell_list_ruling.md`・`v480_slot170_getter_ruling.md`（ガードと `0xB37D00`）／`v660_random_reset_eyes_race_ruling.md`（commit=`0x5C28F0` の正典化）／`v691_appearance_apply.md`（外見の live 適用）。"}
  - {target: 0xB3B5D8, status: hypothesis, text: "- `[0xB3B5D8] = 1`（byte、グローバル）"}
  - {target: 0x184, status: hypothesis, text: "- `[g_thePlayer + 0x184] = 0`（dword）"}
  - {target: 0x1DC, status: hypothesis, text: "- `[g_thePlayer + 0x1DC] = 0`（byte）"}
  - {target: 005cdef0, status: hypothesis, text: "- race / class / birthsign / name / hair / eyes / color / morph の**直接書込は 0 件**。外見は編集中に tick `FUN_005cdef0` が live 適用済み（v691 §6）、name は id10 経路 `FUN_005C30C0` が `[npc+0xA4]` へ適用済み（§5）。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- `0x5C28F0` の役割は「**menu 閉鎖＋gameplay 復元＋class 再適用**」であり、`docs/chargen_ui_spec.md` §10.2 の「commit = 確定→適用」という語は**外見適用ではなく class/derived reapply を指す**（v660 の正典化の含意を本裁定で精密化）。"}
  - {target: 0x5C28F0, status: hypothesis, text: "### 1. 書き込みの全列挙（`0x5C28F0..0x5C2B41`）"}
  - {target: 0x5C2918, status: hypothesis, text: "| `0x5C2918` | `mov dword ptr [esp+0x10], edi` | stack local | スタック退避（フィールドでない） |"}
  - {target: 0x5C2959, status: hypothesis, text: "| `0x5C2959` | `mov byte ptr [0xb3b5d8], 1` | グローバル `[0xB3B5D8]` | **フィールド書込** |"}
  - {target: 0x5C29F1, status: hypothesis, text: "| `0x5C29F1` | `mov dword ptr [ecx+0x184], 0` | `[g_thePlayer+0x184]` | **フィールド書込** |"}
  - {target: 0x5C2A01, status: hypothesis, text: "| `0x5C2A01` | `mov byte ptr [edx+0x1dc], 0` | `[g_thePlayer+0x1DC]` | **フィールド書込** |"}
  - {target: 0x5C2A80, status: hypothesis, text: "| `0x5C2A80` | `mov dword ptr [esp+0xc], eax` | stack local | スタック退避（フィールドでない） |"}
  - {target: 0x5C29F1, status: hypothesis, text: "- `0x5C29F1` の `ecx` は `0x5C29EB mov ecx,[0xb333c4]` 由来、`0x5C2A01` の `edx` は `0x5C29FB mov edx,[0xb333c4]` 由来 → いずれも **`g_thePlayer`（`[0xB333C4]`、PlayerCharacter actor）** `[確定(命令)]`。"}
  - {target: 0x5C2925, status: hypothesis, text: "- 上記以外のメモリ宛先は `push` 引数と `fstp dword ptr [esp]`（`0x5C2925/0x5C29D7/0x5C2A6B/0x5C2AE9/0x5C2B00`）＝**引数渡しのスタック書込**のみ。フィールドではない `[確定(命令)]`。"}
  - {target: 0xB3B5D8, status: hypothesis, text: "- `[0xB3B5D8]=1`（`0x5C2959`）: **無条件**（`0x5C293B..0x5C2943` の `[edi+0x864]!=0` 分岐は `0x5FAEA0` 呼出を挟むだけで、`0x5C2959` は両枝が合流して必ず実行）`[確定(命令)]`。"}
  - {target: 0x184, status: hypothesis, text: "- `[g_thePlayer+0x184]=0`（`0x5C29F1`）／`[g_thePlayer+0x1DC]=0`（`0x5C2A01`）: **条件付き**。ガード `0x5C2986 je 0x5C2ABC` の**非等値枝（fall-through `0x5C298C..0x5C2AB6`）でのみ**実行。等値時は `0x5C2ABC` へ飛び、この 2 書込を通らない `[確定(命令)]`。"}
  - {target: 0xB37D00, status: hypothesis, text: "### 3. ガードの実体（`[0xB37D00]` vs `[[npcBase+0x104]+0xC]`）"}
  - {target: 0x5C2960, status: hypothesis, text: "- `0x5C2960 mov ecx,[0xb333c4]` → `0x5C2966 mov eax,[ecx]`（vtable）→ `0x5C2968 mov edx,[eax+0x170]` → `0x5C296E call edx` → `0x5C2976 mov ebp,eax`（**`ebp = g_thePlayer→vfunc_0x170()`**）。"}
  - {target: 0x5C2970, status: hypothesis, text: "- `0x5C2970 mov ecx,[0xb333c4]` → `0x5C2978 call 0x5e3320` → `0x5C297D mov ecx,[0xb37d00]` → `0x5C2983 cmp ecx,[eax+0xc]` → `0x5C2986 je 0x5C2ABC` `[確定(命令)]`。"}
  - {target: 005E3320, status: hypothesis, text: "- **`FUN_005E3320(player)` の実体**（`v696_probe2`）: `mov esi,ecx` → `call 0x4d7f80`（false なら 0）→ `eax=[esi]` / `edx=[eax+0x170]` / `call edx` → 0 なら 0 → **`eax=[eax+0x104]` / `ret`**。すなわち **`FUN_005E3320(player) = [g_thePlayer→vfunc_0x170() + 0x104]`** `[確定(命令)]`。"}
  - {target: 0xB37D00, status: hypothesis, text: "- → ガード = **`[0xB37D00]  ==  [ [g_thePlayer→vfunc_0x170() + 0x104] + 0xC ]`**。`g_thePlayer→vfunc_0x170()` は NPC ベース（`TESNPC`、v691 §1）なので、命令列は `[0xB37D00]` vs `[[npcBase+0x104]+0xC]` と書ける `[確定(命令)]`。"}
  - {target: 0xB37D00, status: hypothesis, text: "- `[0xB37D00]` の正体（class singleton 等）は v479/v487 で `[部分確定/未確定]` のまま。本裁定では**比較対象の命令形のみ**確定する。"}
  - {target: 0x5C2ABC, status: hypothesis, text: "ガード等値（`je 0x5C2ABC`）で**スキップされる**範囲は `0x5C298C..0x5C2ABA`:"}
  - {target: 0x5C2994, status: hypothesis, text: "| リスト walk 1 | `0x5C2994..0x5C29CC` | `vfunc+0x268` の戻り `[+0x3C]` リストを歩き、要素ごとに `vfunc+0x2E0(elem)` |"}
  - {target: 0x5C29CE, status: hypothesis, text: "| カメラ | `0x5C29CE..0x5C29DD` | `0x6A2280(g_thePlayer+0x68, 0.0)` |"}
  - {target: 0x5C29F1, status: hypothesis, text: "| **player フラグ** | `0x5C29F1`/`0x5C2A01` | **`[player+0x184]=0` / `[player+0x1DC]=0`**（本裁定の主題） |"}
  - {target: 0x5C2A0E, status: hypothesis, text: "| 追加処理 | `0x5C2A0E`/`0x5C2A19` | `0x65FBB0` / `0x65D610` |"}
  - {target: 0x5C2A22, status: hypothesis, text: "| リスト walk 2 | `0x5C2A22..0x5C2A4C` | 同リストを `vfunc+0x2DC(elem)` で再走査 |"}
  - {target: 0x5C2A54, status: hypothesis, text: "| 保留適用ほか | `0x5C2A54..0x5C2AB1` | `0x66C200` / `0x57A7D0` / anim（`0x5F2530`・`0x5F1910(9)`・`0x5F25F0`）/ `0x6645C0` / **MagicMenu 再作成 `0x5B3760`** / **StatsMenu 再作成 `0x5DCB70`** |"}
  - {target: 0x5C2ABC, status: hypothesis, text: "- 等値枝（`0x5C2ABC..0x5C2AC0`）は **`FUN_005222D0(ebp,1)` のみ** `[確定(命令)]`。"}
  - {target: 0x5C29E6, status: hypothesis, text: "- 非等値枝も末尾 `0x5C29E6` で **`FUN_005222D0(ebp,1)`** を呼ぶ（共通尾は `0x5C2AC5` 以降）。→ **`FUN_005222D0(_,1)` は両枝で呼ばれる** `[確定(命令)]`。"}
  - {target: 005222D0, status: hypothesis, text: "- `FUN_005222D0` = class→derived attribute/skill の再適用（v406/v411: attr 段 `FUN_00468AD0`＋class 属性加算、skill 段 major/spec/race bonus → `[player+0xEC+idx]` byte 配列へ書込）`[確定(既存裁定)]`。"}
  - {target: 0x5C28F0, status: hypothesis, text: "### 5. 外見・name は 0x5C28F0 の外で適用済み（参照）"}
  - {target: 005cdef0, status: hypothesis, text: "- **外見（race/gender/style/hair/eyes/color/complexion/age/morph）**は、編集中の tick `FUN_005cdef0` が menu→NPC へ **live 適用**（`0x5CE542 call 0x5C5b00` で `[npc+0x1c8]` 等）。差し替えは apply と同一 tick（v691 §6）`[確定(既存裁定)]`。"}
  - {target: 005C30C0, status: hypothesis, text: "- **name** は id10 通知経路 `FUN_005C30C0`（`v696_probe2`）が `g_thePlayer→vfunc_0x170()`（NPC ベース）の **`[npc+0xA4]`** へ書く（`0x5C30FD lea ecx,[edi+0xa4]; call 0x4028d0`）＋ menu trait `0xFDE` へ SetString（`0x5C30D8 call 0x58ced0`）`[確定(命令)]`。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- → **Done の「適用」は編集中に完了しており、`0x5C28F0` は閉鎖時に class/derived を再計算し、player の 2 フラグと 1 グローバルを立てるだけ** `[確定(命令)]`。"}
  - {target: 0xB3B5D8, status: hypothesis, text: "| 書き込み先の全列挙 | `[0xB3B5D8]=1` / `[player+0x184]=0` / `[player+0x1DC]=0`（＋スタック 2 件）。他なし | §1（`0x5C2959`/`0x5C29F1`/`0x5C2A01`） | `[確定(命令)]` |"}
  - {target: 0x5C298C, status: hypothesis, text: "| ガードで `je` される範囲 | `0x5C298C..0x5C2ABA`（revert/camera/フラグ/メニュー再作成）。等値枝は `FUN_005222D0(1)` のみ | §4 | `[確定(命令)]` |"}
  - {target: 0xB3B5D8, status: hypothesis, text: "| 変更時のみか無条件か | `[0xB3B5D8]=1` は無条件。`[player+0x184]=0`/`[player+0x1DC]=0` は**非等値（変更時）のみ** | §2 | `[確定(命令)]` |"}
  - {target: 0xB37D00, status: hypothesis, text: "| ガードの命令形 | `[0xB37D00] == [[g_thePlayer→vfunc_0x170()+0x104]+0xC]`（`FUN_005E3320(player)` は `[npcBase+0x104]` を返す） | §3（`0x5C2978`/`0x5C2983`、`v696_probe2`） | `[確定(命令)]` |"}
  - {target: 0x5C2ABC, status: hypothesis, text: "- **変更していない項目が書かれない**: ガード等値（class 未変更）で `je 0x5C2ABC` し、`[player+0x184]=0`/`[player+0x1DC]=0` を含む revert 塊を丸ごとスキップ。→ **同じ入力でも分岐で書込有無が変わる**ことを命令列で確認 `[確定(命令)]`。判定: **PASS**。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- **外見を書かないことの対照**: `0x5C28F0` の宛先レジスタ・オフセットに `[npc+0x1C8]`(hair) / `[npc+0x1D0]`(eyes) / `[npc+0x1E8]`(color) / `[npc+0xA4]`(name) / `[npc+0xE8]`(race) が**出現しない**（出現するのは `[player+0x184]`/`[player+0x1DC]` のみ）。対照として `FUN_005C30C0` は `[npc+0xA4]` を書く（§5）。→ 両者は別関数 `[確定(命令)]`。判定: **PASS**。"}
  - {target: 005222D0, status: hypothesis, text: "- **`FUN_005222D0(_,1)` が両枝で呼ばれること**（等値でも class 再適用は起きる）: `0x5C29E6`（非等値尾）と `0x5C2AC0`（等値枝）の 2 サイト。→ 「class 未変更なら何もしない」仮説を否定 `[確定(命令)]`。判定: **PASS**（negative）。"}
  - {target: 0xB37D00, status: hypothesis, text: "- **`[0xB37D00]` の正体**（class singleton か・何の form か）。本裁定は比較の命令形のみ確定。v479/v487 の `[部分確定]` を継続（変化なし）。"}
  - {target: 0x184, status: hypothesis, text: "- **`[g_thePlayer+0x184]` / `[g_thePlayer+0x1DC]` の意味**: v406 は `+0x184`=`major 達成カウンタ`とするが `+0x1DC` は未同定。本裁定は書込（0）のみ確定し、意味は既存裁定に委ねる。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- **`0x5C28F0` を Done と Cancel のどちらが踏むか**: 本裁定は「cb C の書き込み」のみ。Done/Return の分岐（id90 user5 モード）とタイトル非遷移は v363 §4.5 の `[部分確定]` を継続。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- 訂正: 本裁定は v363 §4.2 の記述（cb C=`0x5C28F0` の構造）と矛盾しない。v660 の「commit=`0x5C28F0`」の語が**外見適用を意味しない**ことを精密化（§0/§5）。"}
値表: claims.tsv#38551-38599, targets.tsv

# v696 — コミット経路 `FUN_005C28F0` の書き込み全列挙（#211 / #234）

- 対象チケット: **#211**（外見適用）・**#234**（Done 経路）。`Done` で player に何が書かれるか。
- 対象アーティファクト:
  - 原作 EXE: `Oblivion.exe` v1.2.0416（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`。`D:\re\Oblivion.exe` と同一）。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`、`D:\re\v696_probe1.py` / `v696_probe2.py`、両方 **EXIT=0**）。**GhidraMCP は起動インスタンス無し**（`list_instances` → `{"instances":[],"note":"No running Ghidra instances found."}`）。**PE `.text` の aligned decode のみ**で取得（`tmp/re/cache/named_funcs.txt` は `005B/005C/005D` 域が欠落しており `find_head` が効かないため、境界は `int3` padding で確定）。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。全アドレスは `0xXXXXXX [capstone]`。
- 関数境界: **`FUN_005C28F0` = `0x5C28F0..0x5C2B41`（163 命令、末尾 `0x5C2B41 ret` / `0x5C2B42 int3`）** `[確定(命令)]`。直後の head は `0x5C2B50`。
- 関連既存裁定: `tmp/re/v363_racesex_cancel_exit_ruling.md` §4.2（cb C の構造）／`v479_cell_list_ruling.md`・`v480_slot170_getter_ruling.md`（ガードと `0xB37D00`）／`v660_random_reset_eyes_race_ruling.md`（commit=`0x5C28F0` の正典化）／`v691_appearance_apply.md`（外見の live 適用）。

---

## 事実

### 0. 結論の骨子

- **`FUN_005C28F0` は外見を 1 つも書かない**。書き込みは次の 3 件のみ `[確定(命令)]`:
  - `[0xB3B5D8] = 1`（byte、グローバル）
  - `[g_thePlayer + 0x184] = 0`（dword）
  - `[g_thePlayer + 0x1DC] = 0`（byte）
- race / class / birthsign / name / hair / eyes / color / morph の**直接書込は 0 件**。外見は編集中に tick `FUN_005cdef0` が live 適用済み（v691 §6）、name は id10 経路 `FUN_005C30C0` が `[npc+0xA4]` へ適用済み（§5）。
- `0x5C28F0` の役割は「**menu 閉鎖＋gameplay 復元＋class 再適用**」であり、`docs/chargen_ui_spec.md` §10.2 の「commit = 確定→適用」という語は**外見適用ではなく class/derived reapply を指す**（v660 の正典化の含意を本裁定で精密化）。

### 1. 書き込みの全列挙（`0x5C28F0..0x5C2B41`）

`v696_probe1` で全 163 命令を走査し、**メモリ宛先**の命令は次の 5 件 `[確定(命令)]`:

| アドレス | 命令 | 宛先 | 種別 |
|---|---|---|---|
| `0x5C2918` | `mov dword ptr [esp+0x10], edi` | stack local | スタック退避（フィールドでない） |
| `0x5C2959` | `mov byte ptr [0xb3b5d8], 1` | グローバル `[0xB3B5D8]` | **フィールド書込** |
| `0x5C29F1` | `mov dword ptr [ecx+0x184], 0` | `[g_thePlayer+0x184]` | **フィールド書込** |
| `0x5C2A01` | `mov byte ptr [edx+0x1dc], 0` | `[g_thePlayer+0x1DC]` | **フィールド書込** |
| `0x5C2A80` | `mov dword ptr [esp+0xc], eax` | stack local | スタック退避（フィールドでない） |

- `0x5C29F1` の `ecx` は `0x5C29EB mov ecx,[0xb333c4]` 由来、`0x5C2A01` の `edx` は `0x5C29FB mov edx,[0xb333c4]` 由来 → いずれも **`g_thePlayer`（`[0xB333C4]`、PlayerCharacter actor）** `[確定(命令)]`。
- 上記以外のメモリ宛先は `push` 引数と `fstp dword ptr [esp]`（`0x5C2925/0x5C29D7/0x5C2A6B/0x5C2AE9/0x5C2B00`）＝**引数渡しのスタック書込**のみ。フィールドではない `[確定(命令)]`。
- **race / class / birthsign / name / hair / eyes / color / morph を書く命令は 1 件も無い**（この 8 語に対応する宛先レジスタ・オフセットは出現しない）`[確定(命令)(negative)]`。

### 2. 条件的か無条件か

- `[0xB3B5D8]=1`（`0x5C2959`）: **無条件**（`0x5C293B..0x5C2943` の `[edi+0x864]!=0` 分岐は `0x5FAEA0` 呼出を挟むだけで、`0x5C2959` は両枝が合流して必ず実行）`[確定(命令)]`。
- `[g_thePlayer+0x184]=0`（`0x5C29F1`）／`[g_thePlayer+0x1DC]=0`（`0x5C2A01`）: **条件付き**。ガード `0x5C2986 je 0x5C2ABC` の**非等値枝（fall-through `0x5C298C..0x5C2AB6`）でのみ**実行。等値時は `0x5C2ABC` へ飛び、この 2 書込を通らない `[確定(命令)]`。

### 3. ガードの実体（`[0xB37D00]` vs `[[npcBase+0x104]+0xC]`）

- `0x5C2960 mov ecx,[0xb333c4]` → `0x5C2966 mov eax,[ecx]`（vtable）→ `0x5C2968 mov edx,[eax+0x170]` → `0x5C296E call edx` → `0x5C2976 mov ebp,eax`（**`ebp = g_thePlayer→vfunc_0x170()`**）。
- `0x5C2970 mov ecx,[0xb333c4]` → `0x5C2978 call 0x5e3320` → `0x5C297D mov ecx,[0xb37d00]` → `0x5C2983 cmp ecx,[eax+0xc]` → `0x5C2986 je 0x5C2ABC` `[確定(命令)]`。
- **`FUN_005E3320(player)` の実体**（`v696_probe2`）: `mov esi,ecx` → `call 0x4d7f80`（false なら 0）→ `eax=[esi]` / `edx=[eax+0x170]` / `call edx` → 0 なら 0 → **`eax=[eax+0x104]` / `ret`**。すなわち **`FUN_005E3320(player) = [g_thePlayer→vfunc_0x170() + 0x104]`** `[確定(命令)]`。
- → ガード = **`[0xB37D00]  ==  [ [g_thePlayer→vfunc_0x170() + 0x104] + 0xC ]`**。`g_thePlayer→vfunc_0x170()` は NPC ベース（`TESNPC`、v691 §1）なので、命令列は `[0xB37D00]` vs `[[npcBase+0x104]+0xC]` と書ける `[確定(命令)]`。
- `[0xB37D00]` の正体（class singleton 等）は v479/v487 で `[部分確定/未確定]` のまま。本裁定では**比較対象の命令形のみ**確定する。

### 4. je される範囲（等値時に何が書かれずに飛ぶか）

ガード等値（`je 0x5C2ABC`）で**スキップされる**範囲は `0x5C298C..0x5C2ABA`:

| 塊 | アドレス | 内容 |
|---|---|---|
| リスト walk 1 | `0x5C2994..0x5C29CC` | `vfunc+0x268` の戻り `[+0x3C]` リストを歩き、要素ごとに `vfunc+0x2E0(elem)` |
| カメラ | `0x5C29CE..0x5C29DD` | `0x6A2280(g_thePlayer+0x68, 0.0)` |
| **player フラグ** | `0x5C29F1`/`0x5C2A01` | **`[player+0x184]=0` / `[player+0x1DC]=0`**（本裁定の主題） |
| 追加処理 | `0x5C2A0E`/`0x5C2A19` | `0x65FBB0` / `0x65D610` |
| リスト walk 2 | `0x5C2A22..0x5C2A4C` | 同リストを `vfunc+0x2DC(elem)` で再走査 |
| 保留適用ほか | `0x5C2A54..0x5C2AB1` | `0x66C200` / `0x57A7D0` / anim（`0x5F2530`・`0x5F1910(9)`・`0x5F25F0`）/ `0x6645C0` / **MagicMenu 再作成 `0x5B3760`** / **StatsMenu 再作成 `0x5DCB70`** |

- 等値枝（`0x5C2ABC..0x5C2AC0`）は **`FUN_005222D0(ebp,1)` のみ** `[確定(命令)]`。
- 非等値枝も末尾 `0x5C29E6` で **`FUN_005222D0(ebp,1)`** を呼ぶ（共通尾は `0x5C2AC5` 以降）。→ **`FUN_005222D0(_,1)` は両枝で呼ばれる** `[確定(命令)]`。
- `FUN_005222D0` = class→derived attribute/skill の再適用（v406/v411: attr 段 `FUN_00468AD0`＋class 属性加算、skill 段 major/spec/race bonus → `[player+0xEC+idx]` byte 配列へ書込）`[確定(既存裁定)]`。

### 5. 外見・name は 0x5C28F0 の外で適用済み（参照）

- **外見（race/gender/style/hair/eyes/color/complexion/age/morph）**は、編集中の tick `FUN_005cdef0` が menu→NPC へ **live 適用**（`0x5CE542 call 0x5C5b00` で `[npc+0x1c8]` 等）。差し替えは apply と同一 tick（v691 §6）`[確定(既存裁定)]`。
- **name** は id10 通知経路 `FUN_005C30C0`（`v696_probe2`）が `g_thePlayer→vfunc_0x170()`（NPC ベース）の **`[npc+0xA4]`** へ書く（`0x5C30FD lea ecx,[edi+0xa4]; call 0x4028d0`）＋ menu trait `0xFDE` へ SetString（`0x5C30D8 call 0x58ced0`）`[確定(命令)]`。
- → **Done の「適用」は編集中に完了しており、`0x5C28F0` は閉鎖時に class/derived を再計算し、player の 2 フラグと 1 グローバルを立てるだけ** `[確定(命令)]`。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| 書き込み先の全列挙 | `[0xB3B5D8]=1` / `[player+0x184]=0` / `[player+0x1DC]=0`（＋スタック 2 件）。他なし | §1（`0x5C2959`/`0x5C29F1`/`0x5C2A01`） | `[確定(命令)]` |
| ガードで `je` される範囲 | `0x5C298C..0x5C2ABA`（revert/camera/フラグ/メニュー再作成）。等値枝は `FUN_005222D0(1)` のみ | §4 | `[確定(命令)]` |
| race/class/birthsign/name/hair/eyes/color/morph を含むか | **直接書込は 0**。外見は tick、name は id10 経路で適用済み | §1/§5 | `[確定(命令)(negative)]` |
| 変更時のみか無条件か | `[0xB3B5D8]=1` は無条件。`[player+0x184]=0`/`[player+0x1DC]=0` は**非等値（変更時）のみ** | §2 | `[確定(命令)]` |
| ガードの命令形 | `[0xB37D00] == [[g_thePlayer→vfunc_0x170()+0x104]+0xC]`（`FUN_005E3320(player)` は `[npcBase+0x104]` を返す） | §3（`0x5C2978`/`0x5C2983`、`v696_probe2`） | `[確定(命令)]` |

---

## 陰性対照

- **変更していない項目が書かれない**: ガード等値（class 未変更）で `je 0x5C2ABC` し、`[player+0x184]=0`/`[player+0x1DC]=0` を含む revert 塊を丸ごとスキップ。→ **同じ入力でも分岐で書込有無が変わる**ことを命令列で確認 `[確定(命令)]`。判定: **PASS**。
- **外見を書かないことの対照**: `0x5C28F0` の宛先レジスタ・オフセットに `[npc+0x1C8]`(hair) / `[npc+0x1D0]`(eyes) / `[npc+0x1E8]`(color) / `[npc+0xA4]`(name) / `[npc+0xE8]`(race) が**出現しない**（出現するのは `[player+0x184]`/`[player+0x1DC]` のみ）。対照として `FUN_005C30C0` は `[npc+0xA4]` を書く（§5）。→ 両者は別関数 `[確定(命令)]`。判定: **PASS**。
- **`FUN_005222D0(_,1)` が両枝で呼ばれること**（等値でも class 再適用は起きる）: `0x5C29E6`（非等値尾）と `0x5C2AC0`（等値枝）の 2 サイト。→ 「class 未変更なら何もしない」仮説を否定 `[確定(命令)]`。判定: **PASS**（negative）。

---

## 未確定

- **`[0xB37D00]` の正体**（class singleton か・何の form か）。本裁定は比較の命令形のみ確定。v479/v487 の `[部分確定]` を継続（変化なし）。
- **`[g_thePlayer+0x184]` / `[g_thePlayer+0x1DC]` の意味**: v406 は `+0x184`=`major 達成カウンタ`とするが `+0x1DC` は未同定。本裁定は書込（0）のみ確定し、意味は既存裁定に委ねる。
- **`0x5C28F0` を Done と Cancel のどちらが踏むか**: 本裁定は「cb C の書き込み」のみ。Done/Return の分岐（id90 user5 モード）とタイトル非遷移は v363 §4.5 の `[部分確定]` を継続。
- **外見の live 適用が Done 後の「確定」と等価か**（Cancel で巻き戻るか）は **v697** の主題。本裁定は踏まない。

## 来歴

- 2026-12-07 起票・取得。probe: `D:\re\v696_probe1.py`（`FUN_005C28F0` 全 163 命令＋書き込み抽出＋call 一覧）／`D:\re\v696_probe2.py`（`FUN_005E3320` 18 命令＋`FUN_005C30C0` 24 命令）。両方 `uv run --with capstone python`、**EXIT=0**。`%TEMP%` 不使用。
- GhidraMCP は起動インスタンス無し（`list_instances`）。`tmp/re/cache/named_funcs.txt` は `005B/005C/005D` 域欠落のため、関数境界は `int3` padding で確定。
- 訂正: 本裁定は v363 §4.2 の記述（cb C=`0x5C28F0` の構造）と矛盾しない。v660 の「commit=`0x5C28F0`」の語が**外見適用を意味しない**ことを精密化（§0/§5）。
