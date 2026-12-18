id: v691
title: v691 — 外見適用の残り（#211）
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定]。各結論に知り方（命令で確認／データで確認／観測／推測）を散文で添える。
status: confirmed
kind: 確定
targets: 0x1C8, 0x88C, 0x87C, 0xB33A98, 0x8F0, 0x5551C0, 0x870, 0x1e8, 0x930, 0xB39338, 0xB393B8, 0x878
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-05
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、image base `0x400000`）と `Oblivion.esm`（`D:\\re\\Oblivion.esm`、277,504,985 B）。"}
  - {target: 0xA6D38C, status: hypothesis, text: "- probe: `D:\\re\\v691_probe1.py`〜`v691_probe11.py`（すべて `uv run --with capstone python`、**EXIT=0**。`v691_probe11.py` のみ RTTI 読みで例外終了＝出力は `vtable 0xA6D38C [-4]=COL=...` の行のみ有効）。出力は同名 `_out.txt`。`%TEMP%` 不使用。"}
  - {target: 005cdef0, status: hypothesis, text: "- 適用経路 = tick `FUN_005cdef0` が menu tile user0 を actor 側へコピー → apply を呼ぶ（v666 §0）／範囲外は no-op、clamp も OOB もしない（v671 追補3）／0 件は min/max = 0/−1 で常時描画（v666 §10）／`DNAM[gender]` 再導出（v666 §3）／eyeCount は性別で絞らない（v666 §9）／`0x23`=NPC_（v666 §7）`[確定(命令)]`。"}
  - {target: 0xB33A98, status: hypothesis, text: "- `0xB33A98` = `TESDataHandler`（v671 追補3 §5）／`[+0x88C]` = hair color index・`[+0x878]` = packed color 値・`[+0x8F0+idx*4]` = 色テーブル（v666 §5/§6）／`HairColor` の 3 チャネル行き先は描画系でなく UI（v666 §6、U-3）`[確定(命令)]`。"}
  - {target: 0x1C8, status: hypothesis, text: "### 1. hair form の実体は `[npc+0x1C8]`（TESHair*）。mesh は ESM `MODL`"}
  - {target: 0x23, status: hypothesis, text: "- **対象オブジェクト = プレイヤの NPC ベース（`TESNPC`、type `0x23`）**。全 apply が `[0xB333C4]` → `vt[0x170]()` の戻り（`0x5C4951`/`0x5C6ED1`/`0x5CDF21` 等）を使う。RTTI `.?AVTESNPC@@`（file `0x701BBC`）`[確定(命令)]`。"}
  - {target: 0x1C8, status: hypothesis, text: "- **hair フィールド = `[npc+0x1C8]`（`TESHair*`）**。write 命令（chargen 帯 4 件）`[確定(命令)]`:"}
  - {target: 0x5C530C, status: hypothesis, text: "| `0x5C530C` | `mov [eax+0x1c8],esi` | `FUN_005c50a0` walk 成功（`eax`=npc, `esi`=採用 form） |"}
  - {target: 0x5C6F09, status: hypothesis, text: "| `0x5C6F09` | `mov [ebx+0x1c8],eax` | `FUN_005c6ea0` race 既定（`eax`=`FUN_0052b490(race,gender)`） |"}
  - {target: 0x5C4989, status: hypothesis, text: "| `0x5C4989` | `mov [ebp+0x1c8],eax` | `FUN_005c4920` gender 変更（新 gender の DNAM） |"}
  - {target: 0x5C4BCA, status: hypothesis, text: "| `0x5C4BCA` | `mov [ebp+0x1c8],edx` | `FUN_005c4920` 末尾（`edx`=`[edi]`=walk 採用 form） |"}
  - {target: 0x000C4821, status: hypothesis, text: "- **mesh 実体は TESHair の `MODL`（NIF）**。ESM 実測 `[ESM]`: HAIR レコードは `EDID/FULL/MODL/MODB/ICON/DATA` を持ち、例 `0x000C4821 EDID=KhajiitWisps MODL=Characters\\Hair\\KhajiitWisps.NIF ICON=Characters\\Hair\\Mane.dds DATA=0x08`、`0x000690C1 MODL=Characters\\Hair\\HighElfFemaleBun.NIF`。**EYES は `EDID/FULL/ICON/DATA` のみで `MODL` を持たない**（例 `0x0003E91E ICON=Characters\\Eyes\\EyeArgonian.dds`）。→ **mesh を持てるのは hair だけ**。RTTI `.?AVTESHair@@`（file `0x70403C`）/ `.?AVTESEyes@@`（`0x704024`）`[確定(ESM)]`／`[確定(命令)]`。"}
  - {target: 0x1C8, status: hypothesis, text: "- **`[npc+0x1C8]` の読み手（命令）**:"}
  - {target: 0x52CD91, status: hypothesis, text: "- `0x52CD91 mov eax,[esi+0x1c8]` → `0x52CD97 mov [ebp+0x60],eax`（`FUN_0052cd50`。`esi`=TESNPC が source、`ebp`=外見データ）。source は `0x52CDCD call 0x519d20`（`[esi+4]==0x23` ガード）で NPC_ と確認される。"}
  - {target: 0x5C619D, status: hypothesis, text: "- `0x5C619D`（`FUN_005c5f00`）・`0x5C5E2B`（`FUN_005c5c30`）: `[hair+0x48]` bit3（`FUN_0051fe90`）をラベル分岐に使う。"}
  - {target: 0x5C3509, status: hypothesis, text: "- `0x5C3509`（`FUN_005c34d0`）・`0x5C545B`/`0x5C553F`（`FUN_005c50a0`）・`0x5C84BE`/`0x5C85BC`（`FUN_005c7ba0`）・`0x5CBCB0`（`FUN_005ca010`）: chargen UI/label/walk。"}
  - {target: 0x60, status: hypothesis, text: "- **描画側の mesh 生成**は外見データ `[+0x60]`（hair form）を `FUN_0052cd50` で受け、`0x5551C0`（face モデル構築）へ渡す経路に入る。`0x5551C0` 自身は `[+0x70]`(gender)・`[+0x78]`/`[+0x88]`/`[+0x98]`/`[+0xa8]`(morph 配列) を読む（`0x5552F4`/`0x555303`/`0x555448`）。hair の `[+0x60]` を NIF ロードへ渡す最終消費は本裁定ではピンできず `[部分確定]`。RTTI に `.?AVBSFaceGenMorphDataHair@@`（`0x71108C`）/`.?AVHairShader@@`（`0x72CCE0`）/`.?AVHairShaderProperty@@`（`0x72CEA8`）が存在する `[確定(命令)]`。"}
  - {target: 0x88C, status: hypothesis, text: "### 2. `[+0x88C]` の消費側は chargen UI のみ。3 成分の行き先は「3 スライダ」で描画系ではない"}
  - {target: 0x88C, status: hypothesis, text: "- **`[+0x88C]`（hair color index）を持つのは `RaceSexMenu` オブジェクト**。`.text` の `[reg+0x88c]` 参照 10 件のうち chargen 帯は 3 件のみ `[確定(命令)]`:"}
  - {target: 0x5C8A56, status: hypothesis, text: "| `0x5C8A56` | `mov [esi+0x88c],eax` | builder `FUN_005c7ba0`（既定値の書込） |"}
  - {target: 0x5CE1C8, status: hypothesis, text: "| `0x5CE1C8` | `fild [edi+0x88c]` | tick `FUN_005cdef0`（前回適用値との比較） |"}
  - {target: 0x5CE240, status: hypothesis, text: "| `0x5CE240` | `mov [edi+0x88c],eax` | tick（`0x9828c0` = float→int した tile user0 を格納） |"}
  - {target: 0x88C, status: hypothesis, text: "→ `[+0x88C]` は「**最後に適用した色 index のキャッシュ**」。描画側に `[+0x88C]` を読む命令は無い（残り 7 件は `0x76xxxx` の別クラスとスタック変数）。"}
  - {target: 0x5CE1C3, status: hypothesis, text: "- `HairColor` tile の `user0` が真の入力。tick は `0x5CE1C3 GetFloat(tile,0xFAE)`（`0x588bd0`）→ `0x5CE1C8 fild [edi+0x88c]` と比較 → 不一致なら `0x5CE1D9 call 0x5C5f00`（apply）→ `0x5CE240` キャッシュ更新 `[確定(命令)]`。"}
  - {target: 0x5C5F87, status: hypothesis, text: "- `0x5C5F87 call 0x9828c0`（float→int index）→ `0x5C5F8C mov eax,[esi+eax*4+0x8f0]`（色テーブル）→ `0x5C5FA3 mov [esi+0x878],eax`（packed 値）。"}
  - {target: 0x5C5F93, status: hypothesis, text: "- R=`al`（`0x5C5F93`）→ tile `0xB38FC0`（`0x5C5FA9`）、G=`[esi+0x879]`（`0x5C603D`）→ `0xB38FC8`（`0x5C6048`）、B=`[esi+0x87a]`（`0x5C60E5`）→ `0xB38FD0`（`0x5C60F0`）。各成分は `/255.0`（`0xA3DDD8`=`255.0`）して `0x58CEB0`（SetFloat）で `user3=0xFB1` に 3 連書（定数 → 成分 → `0`）。"}
  - {target: 0x5C62AA, status: hypothesis, text: "- `0x5C62AA call 0x5C5c30`（combine）→ `0x5C5ED4 mov [ebp+0x1e8],ecx`（packed `R|G<<8|B<<16` を **`[npc+0x1E8]`** へ）。"}
  - {target: 0xB38FC0, status: hypothesis, text: "- → **3 成分の行き先は UI スライダ 3 個（tile `0xB38FC0`/`0xB38FC8`/`0xB38FD0`）であり、「頂点色 / マテリアル / シェーダ定数」ではない**。`0x58CEB0`=SetFloat、`0x588BD0`=GetFloat。chargen 帯に vertex color / material / shader-constant を書く命令は無い `[確定(命令)]`（U-3 の否定を確定）。"}
  - {target: 0x8F0, status: hypothesis, text: "### 3. `[+0x8F0+idx*4]` 色テーブルと `[+0x930+idx*8]` 名テーブルの構築元"}
  - {target: 005ca010, status: hypothesis, text: "- 構築は builder `FUN_005ca010`（`Test race sex menu` 側。`0x5CA065 push 0xA6973C`＝文字列 `\"Data\\Menus\\CharGen\\race_sex_menu.xml\"`）`[確定(命令)]`:"}
  - {target: 0x5CA1DE, status: hypothesis, text: "- 色: `0x5CA1DE mov ecx,[0xB393B8]` → `0x5CA1E4 lea ebx,[esi+0x8f0]; 0x5CA1EA mov [ebx],ecx`、以降 `0x5CA20A`(`+0x8F4`)…`0x5CA408`(`+0x92C`) と **計 16 件**（`[+0x8F0+i*4]`, i=0..15 = `0x8F0..0x92C`）。ソースは `[0xB393B8 + i*8]`（`0xB393B8..0xB39430`）。"}
  - {target: 0x5CA1F3, status: hypothesis, text: "- 名: `0x5CA1F3 lea eax,[esi+0x930]; push [0xB39338+i*8]; push 0xA2F864; push eax; call 0x402e30`。`0xA2F864 = \"%s\"` なので **`sprintf(dest, \"%s\", src)`**、dest = `[+0x930+i*8]`（`0x930..0x9A8`）。ソース = `[0xB39338+i*8]`（`0xB39338..0xB393B0`）。"}
  - {target: 0xB393B8, status: hypothesis, text: "- → 色ソース `0xB393B8+i*8` と 名ソース `0xB39338+i*8` は **同一 32 スロット `.data` 配列（名 i=0..15 / 色 i=16..31）**。ファイル上の値はポインタでない（例 `[0xB39330]=0xADC0B8D0`）＝起動時設定（v671 の `0xB33A98` と同じ性質）`[部分確定]`。"}
  - {target: 005c5f00, status: hypothesis, text: "- 消費: apply `FUN_005c5f00` の `0x5C5F8C mov eax,[esi+eax*4+0x8f0]`、label 名は `0x5C6212 lea eax,[esi+eax*8+0x930]`（`0x5C6219 mov eax,[eax]`）。名前の由来（16 色 = `iHairColor00..15`）は v638 §3。"}
  - {target: 0xB33A98, status: hypothesis, text: "### 4. グローバル eyes リスト `[0xB33A98]+0x3C`（v671 U-4）"}
  - {target: 0x28, status: hypothesis, text: "- **実体 = `TESDataHandler` の EYES ノードリスト**。リストは `{form@+0, next@+4}` 連結、ノードの `[+0x28]`=ICON 文字列、`[+0x1c]`=FULL 名 `[確定(命令)]`。"}
  - {target: 0x5C7E3D, status: hypothesis, text: "- `0x5C7E3D mov eax,[0xB33A98]; 0x5C7E42 add eax,0x3c; 0x5C7E51 mov ebp,[eax]` … `0x5C7E57 mov eax,[ebp+0x28]; 0x5C7E63 push 0xa549d8; 0x5C7E69 call 0x98262d`（`stricmp(ICON, \"Characters\\Eyes\\EyeDefault.dds\")`）。`FUN_005c7ba0`（chargen eyes フォールバック）。"}
  - {target: 0x52D084, status: hypothesis, text: "- `0x52D084 mov esi,[0xB33A98]; 0x52D08A add esi,0x3c` … `0x52D0BD mov [ebx+0x6c],edi`（`FUN_0052cd50`）。"}
  - {target: 0x5C7E42, status: hypothesis, text: "- **構築元**: 本裁定の範囲では**書込み命令をピンできず** `[未確定]`。`0x5C7E42`/`0x52D08A` が `add reg,0x3c` の全 `.text` 2 件（`0xB33A98` 近傍）で、いずれも **read**。`TESDataHandler` ctor `FUN_00446d80` は `[+4]..[+0xb8]` を 46 dword 0 クリア（`0x446daf`〜`0x446e60`）するのみで、populate しない `[確定(命令)]`。"}
  - {target: 00441970, status: hypothesis, text: "- **寿命**: `TESDataHandler` は `FUN_00441970`（`TES::TES()`）内の `0x441B8A mov [0xB33A98],eax` で 1 回だけ生成され（v671 追補3 §5）、明示的な破棄命令は本裁定で見つからない → **プロセス寿命のシングルトン** `[部分確定]`。"}
  - {target: 0x44, status: hypothesis, text: "- **v671 の訂正**: v671 §3 は「`+0x44` は別リスト（`0x5C80B8 add eax,0x44`）」と書くが、`FUN_005c7ba0` の `0x5C7F10..0x5C8760` に `[reg+0x44]` 命令は **1 件も無く**（`[esp+0x44]` のみ）、`.text` 全体でも `0xB33A98` 近傍の `add reg,0x44` は **0 件**。**HAIR 側にグローバル既定探索は無い**（v671 §5 の非対称は維持、根拠を訂正）。"}
  - {target: 0x87C, status: hypothesis, text: "### 5. Player / NPC のフィールド形。`[+0x87C]` は menu 専用で NPC と共有しない"}
  - {target: 005c4e40, status: hypothesis, text: "| `RaceSexMenu`（menu） | tick の `edi`／builder の `esi`（ctor `FUN_005c4e40` の `esi`。vtable `0xA6D38C` を `0x5C4E8C` で設定） | `[+0x868]` gender(bool) `[+0x86C]` race(idx) `[+0x870]` style idx `[+0x874]` `[+0x878]` packed color `[+0x87C]` eyes idx `[+0x880]` age `[+0x884]` complexion `[+0x88C]` color idx `[+0x8F0+i*4]` 色表 `[+0x930+i*8]` 名表 |"}
  - {target: 0x23, status: hypothesis, text: "| `TESNPC`（player NPC base, type `0x23`） | `[0xB333C4]`→`vt[0x170]()` | `[+0x28]` flags(gender bit0) `[+0xE8]` race `[+0x1C8]` hair `[+0x1CC]` float `[+0x1D0]` eyes `[+0x1E8]` packed color |"}
  - {target: 0x87C, status: hypothesis, text: "- **`[+0x87C]` は menu 側のみ**。`.text` の `[reg+0x87c]` 参照 37 件のうち chargen 帯は `0x5C3E90`/`0x5C3EB2`（`FUN_005c3e10` eyes walk、`edi`=menu）・`0x5C5011`・`0x5C7BFF`/`0x5C7D84`/`0x5C7E0F`・`0x5C8033`/`0x5C804F`・`0x5C9A0C`/`0x5C9A28`（eyes apply、`esi`=menu）・`0x5CE4B9`/`0x5CE4C5`（tick、`edi`=menu）。残りは `0x76xxxx` の別クラス。**NPC に `[+0x87C]` は存在しない**（NPC は解決済みの `TESEyes*` を `[+0x1D0]` に持つ）`[確定(命令)]`。"}
  - {target: 005cdef0, status: hypothesis, text: "- tick は menu と NPC を同時に保持する: `FUN_005cdef0` の `0x5CDF17 mov edi,ecx`（menu）と `0x5CDF19 mov ecx,[0xB333C4]; 0x5CDF27 call vt[0x170]; 0x5CDF39 mov ebp,eax`（NPC）。`0x5CE4B9 cmp eax,[edi+0x87c]`（menu の index）→ `0x5CE4CB call 0x5C9980`（apply は NPC を書く）。→ **`[+0x87C]` は Player と NPC で共有しない（別オブジェクトの別フィールド）**。"}
  - {target: 0xA6D38C, status: hypothesis, text: "- `RaceSexMenu` の vtable `0xA6D38C` は `+0x2C` に `0x5CE570`（`0x5CE613 call 0x5CDEF0` = tick ラッパ）を持つ。RTTI `.?AVRaceSexMenu@@`（file `0x711F50`）が存在する。両者の直接リンクは `.data`/RTTI が読めず `[部分確定]`（ctor の vtable 設定＋tick 構造から RaceSexMenu と読む）。"}
  - {target: 0x5CE0DF, status: hypothesis, text: "1. R/G/B スライダ → `0x5CE0DF cmp eax,[ebp+0x1e8]` 不一致で `0x5CE0EB call 0x5C5c30`。"}
  - {target: 0x880, status: hypothesis, text: "2. `[+0x880]` age → `0x5CE166 call 0x5C62d0`（complexion）。"}
  - {target: 0x88C, status: hypothesis, text: "3. `[+0x88C]` color index → `0x5CE1D9 call 0x5C5f00` → `0x5CE240` 更新。"}
  - {target: 0x86C, status: hypothesis, text: "4. `[+0x86C]` race → `0x5CE2B4 call 0x5Cda30` → `0x5CE2B9` 更新。"}
  - {target: 0x868, status: hypothesis, text: "5. `[+0x868]` gender → `0x5CE330 call 0x5C9770` → `0x5CE33A` 更新。"}
  - {target: 0x87C, status: hypothesis, text: "6. `[+0x87C]` eyes → `0x5CE4C5` 更新 → `0x5CE4CB call 0x5C9980`（Eyes apply）。"}
  - {target: 0x870, status: hypothesis, text: "7. `[+0x870]` style → `0x5CE53C` 更新 → `0x5CE542 call 0x5C5b00`（Style apply → `FUN_005c50a0` が `[npc+0x1c8]` を書く）。"}
  - {target: 0x5CE547, status: hypothesis, text: "8. `0x5CE547 call 0x5C9ba0`（**tick 末尾**）。"}
  - {target: 005c9ba0, status: hypothesis, text: "- `FUN_005c9ba0` は menu の toggle/slider 群（`[+0x40]`,`[+0x58]`…`[+0x90]`）を `FUN_005c9ab0` で走査し、tile の `user0`(0xFAE) と `user8`(0xFB8) の差＝変化を検出したら `0x5C9B67 call 0x5C7800` を呼ぶ `[確定(命令)]`:"}
  - {target: 005c7800, status: hypothesis, text: "- `FUN_005c7800` → `0x5551C0`（face モデル再構築）＋ `FUN_0052cd50`（外見コピー）。callers_of(`0x5551C0`) は 15 件、chargen 帯は `0x5C7740`/`0x5C7763`（`FUN_005c7070`）・`0x5C7AE1`/`0x5C7B04`（`FUN_005c7800`）・`0x5C938C`/`0x5C93AC`（`FUN_005c91e0`）。"}
  - {target: 0x5CE547, status: hypothesis, text: "- → **フィールド書込み（apply）はその tick 内で同期。プレビュー 3D 再構築も同一 tick の末尾（`0x5CE547`）で走る**。次フレーム待ちは無い `[確定(命令)]`。"}
  - {target: 0x5C9A97, status: hypothesis, text: "- 補足: Eyes は apply 内でも `0x5C9A97 call 0x5C91e0`（→`0x5551C0`）で即再構築する。Style は apply 内では再構築せず、末尾の `FUN_005c9ba0` 側で拾われる（差は無い: 同一 tick）。"}
  - {target: 0x1C8, status: hypothesis, text: "| hair formID → mesh の実体 | hair form を **`[npc+0x1C8]`（TESHair*）** に格納。mesh NIF は **TESHair の `MODL`**（EYES は MODL 無し）。読み手は `FUN_0052cd50`（→外見 `[+0x60]`）と chargen UI/walk。最終 NIF ロード消費は `[部分確定]` | §1（`0x5C530C`/`0x5C6F09`/`0x5C4989`/`0x5C4BCA`、`0x52CD91`, ESM MODL） | `[確定(命令)]`（フィールド）／`[部分確定]`（ロード消費） |"}
  - {target: 0x88C, status: hypothesis, text: "| `[+0x88C]` の消費側 | chargen UI のみ（builder `0x5C8A56` / tick `0x5CE1C8`・`0x5CE240`）。描画側に無い。tile user0 の適用 index キャッシュ | §2 | `[確定(命令)]` |"}
  - {target: 0xB38FC0, status: hypothesis, text: "| 分解 3 成分の行き先 | **UI スライダ 3 個**（`0xB38FC0`/`0xB38FC8`/`0xB38FD0`、`0x58CEB0`=SetFloat）。頂点色/マテリアル/シェーダ定数では**ない**（chargen 帯に無し）。packed は `[+0x878]`/`[npc+0x1E8]` | §2 | `[確定(命令)]`（否定を含む） |"}
  - {target: 0x8F0, status: hypothesis, text: "| `[+0x8F0+idx*4]` 色テーブル構築元 | builder `FUN_005ca010`。16 件、ソース = `.data` 32 配列 `[0xB393B8+i*8]`（名は `[0xB39338+i*8]`、`sprintf(dest,\"%s\",src)`）。起動時設定 | §3 | `[確定(命令)]`／`[部分確定]`（値の由来） |"}
  - {target: 0x3C, status: hypothesis, text: "| グローバル eyes リスト | `TESDataHandler` の EYES ノードリスト（`+0x3C`）。消費は chargen eyes フォールバック（`0x5C7E3D`）と `FUN_0052cd50`（`0x52D084`）の 2 箇所。構築元は未ピン。寿命 = プロセス寿命 | §4 | `[部分確定]`／構築元 `[未確定]` |"}
  - {target: 0x87C, status: hypothesis, text: "| `[+0x87C]` を Player と NPC で共有するか | **共有しない**。`[+0x870]`/`[+0x87C]`/`[+0x88C]` は `RaceSexMenu`、解決済み form は `TESNPC`（`[+0x1C8]`/`[+0x1D0]`/`[+0x1E8]`）。別オブジェクト | §5 | `[確定(命令)]` |"}
  - {target: 0x5CE542, status: hypothesis, text: "| 差し替えタイミング | apply と**同一 tick**でフィールド書込み、同 tick 末尾でプレビュー再構築。次フレーム待ちなし | §6（`0x5CE542` → `0x5CE547` → `FUN_005c9ba0` → `0x5C7800`） | `[確定(命令)]` |"}
  - {target: 0x1c8, status: hypothesis, text: "- **#211 への含意**: port が hair mesh を差し替えるなら、原作のアンカーは「`TESHair*` 1 個（`[npc+0x1c8]` 相当）＋その `MODL`」であって、メッシュ用の別フィールドは無い。eyes は mesh を持たず `TESEyes*`（ICON のみ）。hair color は「3 成分スライダ + packed 値」で、描画系へ直接分解しない。"}
  - {target: 0x1c8, status: hypothesis, text: "- **A. hair 0 件の race で apply しても `[npc+0x1c8]` は変わらない**（`[確定(命令)]`）: `FUN_005c5b00` は先頭で `0x5C5B29 call 0x5C50a0`（arg 1）。walk は `&race->hnam`（`0x5C51EA add esi,0x8c`）を適格カウンタで歩き、目標 `[+0x870]` に到達しないまま `next==NULL` で失敗（`0x5C523D jmp 0x5C515B`、`al=0`）。`0x5C5B30 je 0x5C5C11` で即 return し、`[npc+0x1c8]` を書く `0x5C530C` に到達しない。HAIR 適格 0 の実 race = `VampireRace 0x000019`（HNAM=0）/ `Dremora 0x038010`（HNAM=3, usable 0）/ `Sheogorath 0x05308E`（HNAM=0）（v666 追補 C）。→ 期待どおり（mesh form は据え置き）。判定: **PASS**。"}
  - {target: 0x88C, status: hypothesis, text: "- **B. `[+0x88C]` を変えず `[+0x870]` だけ変えると mesh（hair form）が変わる**（`[確定(命令)]`）: `FUN_005c5b00` は `0x5C5B8E fild [esi+0x870]` を目標に walk し、成功時 `0x5C530C mov [eax+0x1c8],esi` で採用 form を書く。一方 `HairColor` apply `FUN_005c5f00` は tile user0（色 index）を読み `[+0x878]`/`[npc+0x1e8]` を書くのみで、`[npc+0x1c8]` を変更しない（`0x5C62AA call 0x5C5c30` 経由の `FUN_005c50a0` は同じ `[+0x870]` を再歩行するので同一 form に留まる）。→ mesh は `[+0x870]` 由来、色は `[+0x88C]` 由来で独立。判定: **PASS**。"}
  - {target: 005c5f00, status: hypothesis, text: "- **C. 3 成分が「頂点色/マテリアル/シェーダ定数」に行かない**（`[確定(命令)]`）: `FUN_005c5f00` の 3 チャネル書込み先は `0x58CEB0`（SetFloat）で tile `0xB38FC0`/`0xB38FC8`/`0xB38FD0` の `user3=0xFB1`。chargen 帯（`0x5Cxxxx`）にメッシュ/マテリアル/シェーダ定数を書く命令は無い。→ 仮説を否定。判定: **PASS**（negative）。"}
  - {target: 0x87C, status: hypothesis, text: "- **D. `[+0x87C]` は NPC に無い**（`[確定(命令)]`）: `FUN_005cdef0` の Eyes ブロックは `0x5CE4B9 cmp eax,[edi+0x87c]`（`edi`=menu）で、NPC（`ebp`）には一切 `[+0x87c]` を掛けない。`.text` の `[reg+0x87c]` 37 件に NPC/actor 側の読みは無い。判定: **PASS**。"}
  - {target: 0052cd50, status: hypothesis, text: "- **U-1**: chargen の hair/eyes が最終的にメッシュ NIF をロードする命令のピン（`FUN_0052cd50`→外見 `[+0x60]`→`0x5551C0` 以降）。`0x5551C0` は `[+0x60]` を読まない（`[+0x70]`/morph 配列のみ）。`BSFaceGenMorphDataHair`/`HairShader` が関与する可能性は高いが命令では未同定 `[部分確定]`。"}
  - {target: 0xB33A98, status: hypothesis, text: "- **U-2**: `[0xB33A98]+0x3C`（EYES リスト）の populate 命令。ctor `FUN_00446d80` は 0 クリアのみ。`add reg,0x3c` は read 2 件のみ。登録関数は実行時オフセット計算の可能性 `[未確定]`。"}
  - {target: 0xB39338, status: hypothesis, text: "- **U-3**: `.data` `0xB39338`/`0xB393B8` 配列の値がファイル上で非ポインタ（例 `0xADC0B8D0`）である理由（起動時設定か、Steam DRM による暗号化か）。RTTI の COL 読みも空を返した（`v691_probe11`）`[未確定]`。"}
  - {target: 0x1CC, status: hypothesis, text: "- **U-4**: `[npc+0x1CC]`（float）の意味。`FUN_0052cd50` が外見 `[+0x68]` へコピーするのみ。`[+0x9C]`（race 既定 hair color byte）との関係は未確定 `[部分確定]`。"}
  - {target: 0xA6D38C, status: hypothesis, text: "- **U-5**: `RaceSexMenu` vtable `0xA6D38C` の RTTI リンク（`.?AVRaceSexMenu@@` との対応）。ctor/tick 構造から `RaceSexMenu` と読むが RTTI 直接確認は未 `[部分確定]`。"}
  - {target: 0xB33A98, status: hypothesis, text: "- probe（`uv run --with capstone python`, EXIT=0）: `v691_probe1.py`（`[reg+disp]` 全走査 22 オフセット）/ `v691_probe2.py`（chargen 11 関数 全逆アセンブル）/ `v691_probe3.py`（ESM HAIR/EYES/RACE サブレコード dump）/ `v691_probe4.py`（callers 7 本＋`0xB33A98` 即値参照）/ `v691_probe5.py`（外見コピー呼出元・TESDataHandler ctor 他）/ `v691_probe6.py`（colour table・`0x5551C0`・tick 全命令）/ `v691_probe7.py`（eyes フォールバック・文字列・`.data`）/ `v691_probe8.py`（hair builder 全域・vtable・RTTI）/ `v691_probe9.py`（`FUN_005c9ba0`/`0x5C9ab0`）/ `v691_probe10.py`（色テーブル 16 件の確認）。出力は同名 `_out.txt`。"}
  - {target: 0x44, status: hypothesis, text: "- 訂正: v671 §3 の「`+0x44` は別リスト（`0x5C80B8 add eax,0x44`）」は本実測で確認できず（`FUN_005c7ba0` に `[reg+0x44]` 命令 0 件）。§4 に記録。"}
値表: claims.tsv#38318-38395, targets.tsv

# v691 — 外見適用の残り（#211）

- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、image base `0x400000`）と `Oblivion.esm`（`D:\re\Oblivion.esm`、277,504,985 B）。
- 取得手段: **GhidraMCP は起動インスタンス無し**（`list_instances` = `{"instances":[],"note":"No running Ghidra instances found."}`）。全根拠は **capstone 5.0.7** の PE `.text` 線形逆アセンブル＋即値・文字列走査。根拠は `0xXXXXXX [capstone]`、ESM は `[ESM]`。
- probe: `D:\re\v691_probe1.py`〜`v691_probe11.py`（すべて `uv run --with capstone python`、**EXIT=0**。`v691_probe11.py` のみ RTTI 読みで例外終了＝出力は `vtable 0xA6D38C [-4]=COL=...` の行のみ有効）。出力は同名 `_out.txt`。`%TEMP%` 不使用。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。各結論に知り方（命令で確認／データで確認／観測／推測）を散文で添える。
- **#211** の CHAR 外見（Style / Eyes / Hair Color）適用の「残り」のみを取る。v666/v671 で確定済みの項目は §0 で 1 行参照し再導出しない。

---

## 事実

### 0. 確定済み（v666/v671）— 参照のみ

- 適用経路 = tick `FUN_005cdef0` が menu tile user0 を actor 側へコピー → apply を呼ぶ（v666 §0）／範囲外は no-op、clamp も OOB もしない（v671 追補3）／0 件は min/max = 0/−1 で常時描画（v666 §10）／`DNAM[gender]` 再導出（v666 §3）／eyeCount は性別で絞らない（v666 §9）／`0x23`=NPC_（v666 §7）`[確定(命令)]`。
- `0xB33A98` = `TESDataHandler`（v671 追補3 §5）／`[+0x88C]` = hair color index・`[+0x878]` = packed color 値・`[+0x8F0+idx*4]` = 色テーブル（v666 §5/§6）／`HairColor` の 3 チャネル行き先は描画系でなく UI（v666 §6、U-3）`[確定(命令)]`。

### 1. hair form の実体は `[npc+0x1C8]`（TESHair*）。mesh は ESM `MODL`

- **対象オブジェクト = プレイヤの NPC ベース（`TESNPC`、type `0x23`）**。全 apply が `[0xB333C4]` → `vt[0x170]()` の戻り（`0x5C4951`/`0x5C6ED1`/`0x5CDF21` 等）を使う。RTTI `.?AVTESNPC@@`（file `0x701BBC`）`[確定(命令)]`。
- **hair フィールド = `[npc+0x1C8]`（`TESHair*`）**。write 命令（chargen 帯 4 件）`[確定(命令)]`:

| アドレス | 命令 | 出所 |
|---|---|---|
| `0x5C530C` | `mov [eax+0x1c8],esi` | `FUN_005c50a0` walk 成功（`eax`=npc, `esi`=採用 form） |
| `0x5C6F09` | `mov [ebx+0x1c8],eax` | `FUN_005c6ea0` race 既定（`eax`=`FUN_0052b490(race,gender)`） |
| `0x5C4989` | `mov [ebp+0x1c8],eax` | `FUN_005c4920` gender 変更（新 gender の DNAM） |
| `0x5C4BCA` | `mov [ebp+0x1c8],edx` | `FUN_005c4920` 末尾（`edx`=`[edi]`=walk 採用 form） |

- **mesh 実体は TESHair の `MODL`（NIF）**。ESM 実測 `[ESM]`: HAIR レコードは `EDID/FULL/MODL/MODB/ICON/DATA` を持ち、例 `0x000C4821 EDID=KhajiitWisps MODL=Characters\Hair\KhajiitWisps.NIF ICON=Characters\Hair\Mane.dds DATA=0x08`、`0x000690C1 MODL=Characters\Hair\HighElfFemaleBun.NIF`。**EYES は `EDID/FULL/ICON/DATA` のみで `MODL` を持たない**（例 `0x0003E91E ICON=Characters\Eyes\EyeArgonian.dds`）。→ **mesh を持てるのは hair だけ**。RTTI `.?AVTESHair@@`（file `0x70403C`）/ `.?AVTESEyes@@`（`0x704024`）`[確定(ESM)]`／`[確定(命令)]`。
- **`[npc+0x1C8]` の読み手（命令）**:
  - `0x52CD91 mov eax,[esi+0x1c8]` → `0x52CD97 mov [ebp+0x60],eax`（`FUN_0052cd50`。`esi`=TESNPC が source、`ebp`=外見データ）。source は `0x52CDCD call 0x519d20`（`[esi+4]==0x23` ガード）で NPC_ と確認される。
  - `0x5C619D`（`FUN_005c5f00`）・`0x5C5E2B`（`FUN_005c5c30`）: `[hair+0x48]` bit3（`FUN_0051fe90`）をラベル分岐に使う。
  - `0x5C3509`（`FUN_005c34d0`）・`0x5C545B`/`0x5C553F`（`FUN_005c50a0`）・`0x5C84BE`/`0x5C85BC`（`FUN_005c7ba0`）・`0x5CBCB0`（`FUN_005ca010`）: chargen UI/label/walk。
- **描画側の mesh 生成**は外見データ `[+0x60]`（hair form）を `FUN_0052cd50` で受け、`0x5551C0`（face モデル構築）へ渡す経路に入る。`0x5551C0` 自身は `[+0x70]`(gender)・`[+0x78]`/`[+0x88]`/`[+0x98]`/`[+0xa8]`(morph 配列) を読む（`0x5552F4`/`0x555303`/`0x555448`）。hair の `[+0x60]` を NIF ロードへ渡す最終消費は本裁定ではピンできず `[部分確定]`。RTTI に `.?AVBSFaceGenMorphDataHair@@`（`0x71108C`）/`.?AVHairShader@@`（`0x72CCE0`）/`.?AVHairShaderProperty@@`（`0x72CEA8`）が存在する `[確定(命令)]`。

### 2. `[+0x88C]` の消費側は chargen UI のみ。3 成分の行き先は「3 スライダ」で描画系ではない

- **`[+0x88C]`（hair color index）を持つのは `RaceSexMenu` オブジェクト**。`.text` の `[reg+0x88c]` 参照 10 件のうち chargen 帯は 3 件のみ `[確定(命令)]`:

| アドレス | 命令 | 役割 |
|---|---|---|
| `0x5C8A56` | `mov [esi+0x88c],eax` | builder `FUN_005c7ba0`（既定値の書込） |
| `0x5CE1C8` | `fild [edi+0x88c]` | tick `FUN_005cdef0`（前回適用値との比較） |
| `0x5CE240` | `mov [edi+0x88c],eax` | tick（`0x9828c0` = float→int した tile user0 を格納） |

  → `[+0x88C]` は「**最後に適用した色 index のキャッシュ**」。描画側に `[+0x88C]` を読む命令は無い（残り 7 件は `0x76xxxx` の別クラスとスタック変数）。
- `HairColor` tile の `user0` が真の入力。tick は `0x5CE1C3 GetFloat(tile,0xFAE)`（`0x588bd0`）→ `0x5CE1C8 fild [edi+0x88c]` と比較 → 不一致なら `0x5CE1D9 call 0x5C5f00`（apply）→ `0x5CE240` キャッシュ更新 `[確定(命令)]`。
- **apply `FUN_005c5f00` の 3 成分の行き先**（v666 §6 を命令で再確認）:
  - `0x5C5F87 call 0x9828c0`（float→int index）→ `0x5C5F8C mov eax,[esi+eax*4+0x8f0]`（色テーブル）→ `0x5C5FA3 mov [esi+0x878],eax`（packed 値）。
  - R=`al`（`0x5C5F93`）→ tile `0xB38FC0`（`0x5C5FA9`）、G=`[esi+0x879]`（`0x5C603D`）→ `0xB38FC8`（`0x5C6048`）、B=`[esi+0x87a]`（`0x5C60E5`）→ `0xB38FD0`（`0x5C60F0`）。各成分は `/255.0`（`0xA3DDD8`=`255.0`）して `0x58CEB0`（SetFloat）で `user3=0xFB1` に 3 連書（定数 → 成分 → `0`）。
  - `0x5C62AA call 0x5C5c30`（combine）→ `0x5C5ED4 mov [ebp+0x1e8],ecx`（packed `R|G<<8|B<<16` を **`[npc+0x1E8]`** へ）。
  - → **3 成分の行き先は UI スライダ 3 個（tile `0xB38FC0`/`0xB38FC8`/`0xB38FD0`）であり、「頂点色 / マテリアル / シェーダ定数」ではない**。`0x58CEB0`=SetFloat、`0x588BD0`=GetFloat。chargen 帯に vertex color / material / shader-constant を書く命令は無い `[確定(命令)]`（U-3 の否定を確定）。

### 3. `[+0x8F0+idx*4]` 色テーブルと `[+0x930+idx*8]` 名テーブルの構築元

- 構築は builder `FUN_005ca010`（`Test race sex menu` 側。`0x5CA065 push 0xA6973C`＝文字列 `"Data\Menus\CharGen\race_sex_menu.xml"`）`[確定(命令)]`:
  - 色: `0x5CA1DE mov ecx,[0xB393B8]` → `0x5CA1E4 lea ebx,[esi+0x8f0]; 0x5CA1EA mov [ebx],ecx`、以降 `0x5CA20A`(`+0x8F4`)…`0x5CA408`(`+0x92C`) と **計 16 件**（`[+0x8F0+i*4]`, i=0..15 = `0x8F0..0x92C`）。ソースは `[0xB393B8 + i*8]`（`0xB393B8..0xB39430`）。
  - 名: `0x5CA1F3 lea eax,[esi+0x930]; push [0xB39338+i*8]; push 0xA2F864; push eax; call 0x402e30`。`0xA2F864 = "%s"` なので **`sprintf(dest, "%s", src)`**、dest = `[+0x930+i*8]`（`0x930..0x9A8`）。ソース = `[0xB39338+i*8]`（`0xB39338..0xB393B0`）。
  - → 色ソース `0xB393B8+i*8` と 名ソース `0xB39338+i*8` は **同一 32 スロット `.data` 配列（名 i=0..15 / 色 i=16..31）**。ファイル上の値はポインタでない（例 `[0xB39330]=0xADC0B8D0`）＝起動時設定（v671 の `0xB33A98` と同じ性質）`[部分確定]`。
- 消費: apply `FUN_005c5f00` の `0x5C5F8C mov eax,[esi+eax*4+0x8f0]`、label 名は `0x5C6212 lea eax,[esi+eax*8+0x930]`（`0x5C6219 mov eax,[eax]`）。名前の由来（16 色 = `iHairColor00..15`）は v638 §3。

### 4. グローバル eyes リスト `[0xB33A98]+0x3C`（v671 U-4）

- **実体 = `TESDataHandler` の EYES ノードリスト**。リストは `{form@+0, next@+4}` 連結、ノードの `[+0x28]`=ICON 文字列、`[+0x1c]`=FULL 名 `[確定(命令)]`。
- **消費側は 2 箇所のみ** `[確定(命令)]`:
  - `0x5C7E3D mov eax,[0xB33A98]; 0x5C7E42 add eax,0x3c; 0x5C7E51 mov ebp,[eax]` … `0x5C7E57 mov eax,[ebp+0x28]; 0x5C7E63 push 0xa549d8; 0x5C7E69 call 0x98262d`（`stricmp(ICON, "Characters\Eyes\EyeDefault.dds")`）。`FUN_005c7ba0`（chargen eyes フォールバック）。
  - `0x52D084 mov esi,[0xB33A98]; 0x52D08A add esi,0x3c` … `0x52D0BD mov [ebx+0x6c],edi`（`FUN_0052cd50`）。
- **構築元**: 本裁定の範囲では**書込み命令をピンできず** `[未確定]`。`0x5C7E42`/`0x52D08A` が `add reg,0x3c` の全 `.text` 2 件（`0xB33A98` 近傍）で、いずれも **read**。`TESDataHandler` ctor `FUN_00446d80` は `[+4]..[+0xb8]` を 46 dword 0 クリア（`0x446daf`〜`0x446e60`）するのみで、populate しない `[確定(命令)]`。
- **寿命**: `TESDataHandler` は `FUN_00441970`（`TES::TES()`）内の `0x441B8A mov [0xB33A98],eax` で 1 回だけ生成され（v671 追補3 §5）、明示的な破棄命令は本裁定で見つからない → **プロセス寿命のシングルトン** `[部分確定]`。
- **v671 の訂正**: v671 §3 は「`+0x44` は別リスト（`0x5C80B8 add eax,0x44`）」と書くが、`FUN_005c7ba0` の `0x5C7F10..0x5C8760` に `[reg+0x44]` 命令は **1 件も無く**（`[esp+0x44]` のみ）、`.text` 全体でも `0xB33A98` 近傍の `add reg,0x44` は **0 件**。**HAIR 側にグローバル既定探索は無い**（v671 §5 の非対称は維持、根拠を訂正）。

### 5. Player / NPC のフィールド形。`[+0x87C]` は menu 専用で NPC と共有しない

- フィールドは **2 つの別オブジェクト**に分かれる `[確定(命令)]`:

| オブジェクト | 取得 | フィールド |
|---|---|---|
| `RaceSexMenu`（menu） | tick の `edi`／builder の `esi`（ctor `FUN_005c4e40` の `esi`。vtable `0xA6D38C` を `0x5C4E8C` で設定） | `[+0x868]` gender(bool) `[+0x86C]` race(idx) `[+0x870]` style idx `[+0x874]` `[+0x878]` packed color `[+0x87C]` eyes idx `[+0x880]` age `[+0x884]` complexion `[+0x88C]` color idx `[+0x8F0+i*4]` 色表 `[+0x930+i*8]` 名表 |
| `TESNPC`（player NPC base, type `0x23`） | `[0xB333C4]`→`vt[0x170]()` | `[+0x28]` flags(gender bit0) `[+0xE8]` race `[+0x1C8]` hair `[+0x1CC]` float `[+0x1D0]` eyes `[+0x1E8]` packed color |

- **`[+0x87C]` は menu 側のみ**。`.text` の `[reg+0x87c]` 参照 37 件のうち chargen 帯は `0x5C3E90`/`0x5C3EB2`（`FUN_005c3e10` eyes walk、`edi`=menu）・`0x5C5011`・`0x5C7BFF`/`0x5C7D84`/`0x5C7E0F`・`0x5C8033`/`0x5C804F`・`0x5C9A0C`/`0x5C9A28`（eyes apply、`esi`=menu）・`0x5CE4B9`/`0x5CE4C5`（tick、`edi`=menu）。残りは `0x76xxxx` の別クラス。**NPC に `[+0x87C]` は存在しない**（NPC は解決済みの `TESEyes*` を `[+0x1D0]` に持つ）`[確定(命令)]`。
- tick は menu と NPC を同時に保持する: `FUN_005cdef0` の `0x5CDF17 mov edi,ecx`（menu）と `0x5CDF19 mov ecx,[0xB333C4]; 0x5CDF27 call vt[0x170]; 0x5CDF39 mov ebp,eax`（NPC）。`0x5CE4B9 cmp eax,[edi+0x87c]`（menu の index）→ `0x5CE4CB call 0x5C9980`（apply は NPC を書く）。→ **`[+0x87C]` は Player と NPC で共有しない（別オブジェクトの別フィールド）**。
- `RaceSexMenu` の vtable `0xA6D38C` は `+0x2C` に `0x5CE570`（`0x5CE613 call 0x5CDEF0` = tick ラッパ）を持つ。RTTI `.?AVRaceSexMenu@@`（file `0x711F50`）が存在する。両者の直接リンクは `.data`/RTTI が読めず `[部分確定]`（ctor の vtable 設定＋tick 構造から RaceSexMenu と読む）。

### 6. 差し替えタイミング = apply と同一 tick（次フレームではない）

- 順序（`FUN_005cdef0`, `edi`=menu, `ebp`=NPC）`[確定(命令)]`:
  1. R/G/B スライダ → `0x5CE0DF cmp eax,[ebp+0x1e8]` 不一致で `0x5CE0EB call 0x5C5c30`。
  2. `[+0x880]` age → `0x5CE166 call 0x5C62d0`（complexion）。
  3. `[+0x88C]` color index → `0x5CE1D9 call 0x5C5f00` → `0x5CE240` 更新。
  4. `[+0x86C]` race → `0x5CE2B4 call 0x5Cda30` → `0x5CE2B9` 更新。
  5. `[+0x868]` gender → `0x5CE330 call 0x5C9770` → `0x5CE33A` 更新。
  6. `[+0x87C]` eyes → `0x5CE4C5` 更新 → `0x5CE4CB call 0x5C9980`（Eyes apply）。
  7. `[+0x870]` style → `0x5CE53C` 更新 → `0x5CE542 call 0x5C5b00`（Style apply → `FUN_005c50a0` が `[npc+0x1c8]` を書く）。
  8. `0x5CE547 call 0x5C9ba0`（**tick 末尾**）。
- `FUN_005c9ba0` は menu の toggle/slider 群（`[+0x40]`,`[+0x58]`…`[+0x90]`）を `FUN_005c9ab0` で走査し、tile の `user0`(0xFAE) と `user8`(0xFB8) の差＝変化を検出したら `0x5C9B67 call 0x5C7800` を呼ぶ `[確定(命令)]`:
  - `FUN_005c7800` → `0x5551C0`（face モデル再構築）＋ `FUN_0052cd50`（外見コピー）。callers_of(`0x5551C0`) は 15 件、chargen 帯は `0x5C7740`/`0x5C7763`（`FUN_005c7070`）・`0x5C7AE1`/`0x5C7B04`（`FUN_005c7800`）・`0x5C938C`/`0x5C93AC`（`FUN_005c91e0`）。
- → **フィールド書込み（apply）はその tick 内で同期。プレビュー 3D 再構築も同一 tick の末尾（`0x5CE547`）で走る**。次フレーム待ちは無い `[確定(命令)]`。
- 補足: Eyes は apply 内でも `0x5C9A97 call 0x5C91e0`（→`0x5551C0`）で即再構築する。Style は apply 内では再構築せず、末尾の `FUN_005c9ba0` 側で拾われる（差は無い: 同一 tick）。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| hair formID → mesh の実体 | hair form を **`[npc+0x1C8]`（TESHair*）** に格納。mesh NIF は **TESHair の `MODL`**（EYES は MODL 無し）。読み手は `FUN_0052cd50`（→外見 `[+0x60]`）と chargen UI/walk。最終 NIF ロード消費は `[部分確定]` | §1（`0x5C530C`/`0x5C6F09`/`0x5C4989`/`0x5C4BCA`、`0x52CD91`, ESM MODL） | `[確定(命令)]`（フィールド）／`[部分確定]`（ロード消費） |
| `[+0x88C]` の消費側 | chargen UI のみ（builder `0x5C8A56` / tick `0x5CE1C8`・`0x5CE240`）。描画側に無い。tile user0 の適用 index キャッシュ | §2 | `[確定(命令)]` |
| 分解 3 成分の行き先 | **UI スライダ 3 個**（`0xB38FC0`/`0xB38FC8`/`0xB38FD0`、`0x58CEB0`=SetFloat）。頂点色/マテリアル/シェーダ定数では**ない**（chargen 帯に無し）。packed は `[+0x878]`/`[npc+0x1E8]` | §2 | `[確定(命令)]`（否定を含む） |
| `[+0x8F0+idx*4]` 色テーブル構築元 | builder `FUN_005ca010`。16 件、ソース = `.data` 32 配列 `[0xB393B8+i*8]`（名は `[0xB39338+i*8]`、`sprintf(dest,"%s",src)`）。起動時設定 | §3 | `[確定(命令)]`／`[部分確定]`（値の由来） |
| グローバル eyes リスト | `TESDataHandler` の EYES ノードリスト（`+0x3C`）。消費は chargen eyes フォールバック（`0x5C7E3D`）と `FUN_0052cd50`（`0x52D084`）の 2 箇所。構築元は未ピン。寿命 = プロセス寿命 | §4 | `[部分確定]`／構築元 `[未確定]` |
| `[+0x87C]` を Player と NPC で共有するか | **共有しない**。`[+0x870]`/`[+0x87C]`/`[+0x88C]` は `RaceSexMenu`、解決済み form は `TESNPC`（`[+0x1C8]`/`[+0x1D0]`/`[+0x1E8]`）。別オブジェクト | §5 | `[確定(命令)]` |
| 差し替えタイミング | apply と**同一 tick**でフィールド書込み、同 tick 末尾でプレビュー再構築。次フレーム待ちなし | §6（`0x5CE542` → `0x5CE547` → `FUN_005c9ba0` → `0x5C7800`） | `[確定(命令)]` |

- **#211 への含意**: port が hair mesh を差し替えるなら、原作のアンカーは「`TESHair*` 1 個（`[npc+0x1c8]` 相当）＋その `MODL`」であって、メッシュ用の別フィールドは無い。eyes は mesh を持たず `TESEyes*`（ICON のみ）。hair color は「3 成分スライダ + packed 値」で、描画系へ直接分解しない。

---

## 陰性対照

- **A. hair 0 件の race で apply しても `[npc+0x1c8]` は変わらない**（`[確定(命令)]`）: `FUN_005c5b00` は先頭で `0x5C5B29 call 0x5C50a0`（arg 1）。walk は `&race->hnam`（`0x5C51EA add esi,0x8c`）を適格カウンタで歩き、目標 `[+0x870]` に到達しないまま `next==NULL` で失敗（`0x5C523D jmp 0x5C515B`、`al=0`）。`0x5C5B30 je 0x5C5C11` で即 return し、`[npc+0x1c8]` を書く `0x5C530C` に到達しない。HAIR 適格 0 の実 race = `VampireRace 0x000019`（HNAM=0）/ `Dremora 0x038010`（HNAM=3, usable 0）/ `Sheogorath 0x05308E`（HNAM=0）（v666 追補 C）。→ 期待どおり（mesh form は据え置き）。判定: **PASS**。
- **B. `[+0x88C]` を変えず `[+0x870]` だけ変えると mesh（hair form）が変わる**（`[確定(命令)]`）: `FUN_005c5b00` は `0x5C5B8E fild [esi+0x870]` を目標に walk し、成功時 `0x5C530C mov [eax+0x1c8],esi` で採用 form を書く。一方 `HairColor` apply `FUN_005c5f00` は tile user0（色 index）を読み `[+0x878]`/`[npc+0x1e8]` を書くのみで、`[npc+0x1c8]` を変更しない（`0x5C62AA call 0x5C5c30` 経由の `FUN_005c50a0` は同じ `[+0x870]` を再歩行するので同一 form に留まる）。→ mesh は `[+0x870]` 由来、色は `[+0x88C]` 由来で独立。判定: **PASS**。
- **C. 3 成分が「頂点色/マテリアル/シェーダ定数」に行かない**（`[確定(命令)]`）: `FUN_005c5f00` の 3 チャネル書込み先は `0x58CEB0`（SetFloat）で tile `0xB38FC0`/`0xB38FC8`/`0xB38FD0` の `user3=0xFB1`。chargen 帯（`0x5Cxxxx`）にメッシュ/マテリアル/シェーダ定数を書く命令は無い。→ 仮説を否定。判定: **PASS**（negative）。
- **D. `[+0x87C]` は NPC に無い**（`[確定(命令)]`）: `FUN_005cdef0` の Eyes ブロックは `0x5CE4B9 cmp eax,[edi+0x87c]`（`edi`=menu）で、NPC（`ebp`）には一切 `[+0x87c]` を掛けない。`.text` の `[reg+0x87c]` 37 件に NPC/actor 側の読みは無い。判定: **PASS**。

---

## 未確定

- **U-1**: chargen の hair/eyes が最終的にメッシュ NIF をロードする命令のピン（`FUN_0052cd50`→外見 `[+0x60]`→`0x5551C0` 以降）。`0x5551C0` は `[+0x60]` を読まない（`[+0x70]`/morph 配列のみ）。`BSFaceGenMorphDataHair`/`HairShader` が関与する可能性は高いが命令では未同定 `[部分確定]`。
- **U-2**: `[0xB33A98]+0x3C`（EYES リスト）の populate 命令。ctor `FUN_00446d80` は 0 クリアのみ。`add reg,0x3c` は read 2 件のみ。登録関数は実行時オフセット計算の可能性 `[未確定]`。
- **U-3**: `.data` `0xB39338`/`0xB393B8` 配列の値がファイル上で非ポインタ（例 `0xADC0B8D0`）である理由（起動時設定か、Steam DRM による暗号化か）。RTTI の COL 読みも空を返した（`v691_probe11`）`[未確定]`。
- **U-4**: `[npc+0x1CC]`（float）の意味。`FUN_0052cd50` が外見 `[+0x68]` へコピーするのみ。`[+0x9C]`（race 既定 hair color byte）との関係は未確定 `[部分確定]`。
- **U-5**: `RaceSexMenu` vtable `0xA6D38C` の RTTI リンク（`.?AVRaceSexMenu@@` との対応）。ctor/tick 構造から `RaceSexMenu` と読むが RTTI 直接確認は未 `[部分確定]`。

---

## 来歴

- 2026-12-05 起票。`#211`。骨子を先に保存（`tmp/re/v691_appearance_apply.md`）。
- 参照: `tmp/re/v666_hair_eye_apply_path.md`（§0/§5/§6/§7/§10/追補2/追補3）・`tmp/re/v671_eye_default.md`（§2/§3/§5/追補3）。**確定済みは再導出せず §0 で参照のみ**。
- GhidraMCP は起動インスタンス無し（`list_instances`）→ capstone 5.0.7 で全取得。
- probe（`uv run --with capstone python`, EXIT=0）: `v691_probe1.py`（`[reg+disp]` 全走査 22 オフセット）/ `v691_probe2.py`（chargen 11 関数 全逆アセンブル）/ `v691_probe3.py`（ESM HAIR/EYES/RACE サブレコード dump）/ `v691_probe4.py`（callers 7 本＋`0xB33A98` 即値参照）/ `v691_probe5.py`（外見コピー呼出元・TESDataHandler ctor 他）/ `v691_probe6.py`（colour table・`0x5551C0`・tick 全命令）/ `v691_probe7.py`（eyes フォールバック・文字列・`.data`）/ `v691_probe8.py`（hair builder 全域・vtable・RTTI）/ `v691_probe9.py`（`FUN_005c9ba0`/`0x5C9ab0`）/ `v691_probe10.py`（色テーブル 16 件の確認）。出力は同名 `_out.txt`。
- 訂正: v671 §3 の「`+0x44` は別リスト（`0x5C80B8 add eax,0x44`）」は本実測で確認できず（`FUN_005c7ba0` に `[reg+0x44]` 命令 0 件）。§4 に記録。
