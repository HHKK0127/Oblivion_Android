id: v925
title: v925 — RACE レコードと獣人骨格（Lane Q）
claim: サブレコード切り出しエラー（truncated / trailing）は 0 件。全 15 件でサブレコード列がレコード payload 長と完全一致。 [確定(命令)]
status: confirmed
kind: 確定
targets: 0x00000001, 0x52bdb0, 0xb38b68, 0xb38b70, 0x00000000, 0x000223C7, 0x5293c1, 0x5cdc16, 0x662f81, 0x00000907, 0x2fc, 0x00023FE9
evidence: 確定(命令), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x000223C7, status: hypothesis, text: "陰性対照: Khajiit `0x000223C7` と Imperial `0x00000907` の beast ビット／MODL 差。獣人ビットが立つのに SkeletonBeast を使わない種族の列挙。"}
  - {target: 0x00000000, status: confirmed, text: "- トップレベル GRUP を再帰走査: レコード総数 1,167,017、`RACE` 15 件。RACE 15/15 はフラグ `0x00000000`（無圧縮）。既存 `docs/evidence/esm_diff/RACE.md` と RACE は無圧縮である点が一致。"}
  - {target: 0005308E, status: hypothesis, text: "Sheogorath    0005308E  0x1DADB   2039    70"}
  - {target: 0001208F, status: hypothesis, text: "GoldenSaint   0001208F  0x1E2E6   2159    71"}
  - {target: 0001208E, status: hypothesis, text: "DarkSeducer   0001208E  0x1EB69   2181    71"}
  - {target: 00000019, status: hypothesis, text: "VampireRace   00000019  0x1F402   2015    67"}
  - {target: 00038010, status: hypothesis, text: "Dremora       00038010  0x1FBF5   2048    69"}
  - {target: 00023FE9, status: hypothesis, text: "Argonian      00023FE9  0x20409   2313    73"}
  - {target: 000224FD, status: hypothesis, text: "Nord          000224FD  0x20D26   2341    75"}
  - {target: 000224FC, status: hypothesis, text: "Breton        000224FC  0x2165F   2396    76"}
  - {target: 000223C8, status: hypothesis, text: "WoodElf       000223C8  0x21FCF   2457    75"}
  - {target: 000223C7, status: hypothesis, text: "Khajiit       000223C7  0x2297C   2495    79"}
  - {target: 000191C1, status: hypothesis, text: "DarkElf       000191C1  0x2334F   2534    82"}
  - {target: 000191C0, status: hypothesis, text: "Orc           000191C0  0x23D49   2327    82"}
  - {target: 00019204, status: hypothesis, text: "HighElf       00019204  0x24674   2490    80"}
  - {target: 00000D43, status: hypothesis, text: "Redguard      00000D43  0x25042   2409    75"}
  - {target: 00000907, status: hypothesis, text: "Imperial      00000907  0x259BF   2353    71"}
  - {target: 00000019, status: hypothesis, text: "FULL  14       14    4..13B（欠落 1 = VampireRace 00000019）"}
  - {target: 0x52d800, status: hypothesis, text: "- `NAM0` は head パート開始、`NAM1` は head パート終了、`MNAM` は male body 開始、`FNAM` は female body 開始の 0B マーカー。EXE の RACE loader `0x52d800` でも `NAM0` で `bVar2=1`（`0x52d8a3: mov BYTE [ebp-0x5],1`）、`NAM1` で `bVar2=0`（`0x52d89a: mov BYTE [ebp-0x5],0`）、`MNAM` で性別添字 0（`0x52da5d`）、`FNAM` で性別添字 1（`0x52da51`）を設定している。 [確定(命令)]"}
  - {target: 0x52d8ac, status: hypothesis, text: "- `DATA` は全 15 件 36 B。`+0..13` スキル 7 組、`+14..15` 予約、`+16..31` 4 floats、`+32..35` u32 flags（`app/src/main/cpp/assets/esm_reader.cpp:2329-2348`）。EXE では `0x52d8ac` の `push 0x24; lea eax,[ebx+0x50]; call 0x46bda0` で DATA 36 B を `[TESRace+0x50..0x73]` に丸ごとコピーし、`+32` が `[TESRace+0x70]` に載る（既存 `tmp/re/v369_race_playable_flag_ruling.md` と一致）。"}
  - {target: 0x00000000, status: hypothesis, text: "- 実データの flags 値は **`0x00000000` と `0x00000001` の 2 値のみ**。"}
  - {target: 0x00000000, status: hypothesis, text: "値   全 15 件で 0（出現なし）    0x00000000: 5 件 / 0x00000001: 10 件"}
  - {target: 00023FE9, status: hypothesis, text: "- **bit0 = playable** [確定(命令)]。bit0=1 の 10 件: `Argonian 00023FE9 / Nord 000224FD / Breton 000224FC / WoodElf 000223C8 / Khajiit 000223C7 / DarkElf 000191C1 / Orc 000191C0 / HighElf 00019204 / Redguard 00000D43 / Imperial 00000907`。"}
  - {target: 0005308E, status: hypothesis, text: "- bit0=0 の 5 件: `Sheogorath 0005308E / GoldenSaint 0001208F / DarkSeducer 0001208E / VampireRace 00000019 / Dremora 00038010`。"}
  - {target: 0x00000001, status: hypothesis, text: "- **獣人（beast）ビットは DATA flags に存在しない** [確定(命令)(negative)]。Khajiit と Argonian の flags も人間種族と同じ `0x00000001`（bit0 のみ）で、bit1..31 は全 15 件で 0。EXE の RACE loader 自体も DATA をフラグ解釈せず 36 B memcpy するだけ。したがって「beast ビットで列挙」はデータ上できない。 [確定(命令)]"}
  - {target: 0x2B98, status: hypothesis, text: "- 補助: `SNAM` は全 15 件 2 B（`0x2B98`〜`0x61A9` の 15 種、例 Khajiit `0x5B54` / Argonian `0x3CDC` / Imperial `0x358E`）。loader は `0x52da69..0x52da7f` でサイズ >=2 のとき `call 0x4510f0` により `[TESRace+0x2fc]` へ u16 を読み、`0x52c849`/`0x52c853` で複製、`0x52cbc3`/`0x52cbca` で比較される。beast 判定には使われていない（[未確認] 用途）。 [確定(命令)]"}
  - {target: 0005308E, status: hypothesis, text: "| Sheogorath | 0005308E | 0x00000000 | 0 | 0 |"}
  - {target: 0001208F, status: hypothesis, text: "| GoldenSaint | 0001208F | 0x00000000 | 0 | 0 |"}
  - {target: 0001208E, status: hypothesis, text: "| DarkSeducer | 0001208E | 0x00000000 | 0 | 0 |"}
  - {target: 00000019, status: hypothesis, text: "| VampireRace | 00000019 | 0x00000000 | 0 | 0 |"}
  - {target: 00038010, status: hypothesis, text: "| Dremora | 00038010 | 0x00000000 | 0 | 0 |"}
  - {target: 00023FE9, status: hypothesis, text: "| Argonian | 00023FE9 | 0x00000001 | 1 | 0 |"}
  - {target: 000224FD, status: hypothesis, text: "| Nord | 000224FD | 0x00000001 | 1 | 0 |"}
  - {target: 000224FC, status: hypothesis, text: "| Breton | 000224FC | 0x00000001 | 1 | 0 |"}
  - {target: 000223C8, status: hypothesis, text: "| WoodElf | 000223C8 | 0x00000001 | 1 | 0 |"}
  - {target: 000223C7, status: hypothesis, text: "| Khajiit | 000223C7 | 0x00000001 | 1 | 0 |"}
  - {target: 000191C1, status: hypothesis, text: "| DarkElf | 000191C1 | 0x00000001 | 1 | 0 |"}
  - {target: 000191C0, status: hypothesis, text: "| Orc | 000191C0 | 0x00000001 | 1 | 0 |"}
  - {target: 00019204, status: hypothesis, text: "| HighElf | 00019204 | 0x00000001 | 1 | 0 |"}
  - {target: 00000D43, status: hypothesis, text: "| Redguard | 00000D43 | 0x00000001 | 1 | 0 |"}
  - {target: 00000907, status: hypothesis, text: "| Imperial | 00000907 | 0x00000001 | 1 | 0 |"}
  - {target: 0x5c504d, status: hypothesis, text: "- `0x5c504d: push 0xa6d368` → `0x5c5069: call 0x439eb0`（文字列 VA `0xa6d368` = `Characters\\_Male\\Skeleton.nif`）"}
  - {target: 0x5c5078, status: hypothesis, text: "- `0x5c5078: push 0xa6d344` → `0x5c507d: call 0x439eb0`（文字列 VA `0xa6d344` = `Characters\\_Male\\SkeletonBeast.nif`）"}
  - {target: 0x5c4db3, status: hypothesis, text: "- dtor: `0x5c4db3` / `0x5c4dc7` が同 VA を `call 0x4384e0`。"}
  - {target: 0xb38b68, status: hypothesis, text: "- 実行時の骨格パスは GMST スロット `0xb38b68`（`sNPCModelBeast` = `Characters\\_Male\\SkeletonBeast.NIF`）と `0xb38b70`（`sNPCModel` = `Characters\\_Male\\Skeleton.NIF`）から引く（`tmp/re/v780_gmst_cache.md:1676-1677`、`tmp/re/v772_research_gmst.md:2070-2071`。EXE の生文字列にも `sNPCModelBeast` / `SkeletonBeast.NIF` が存在: grep ファイルオフセット 6683040 / 6683073）。 [確定(命令)]"}
  - {target: 0052bdb0, status: hypothesis, text: "- `FUN_0052bdb0(ecx=TESRace*, arg=gender 0/1)`（`0x52bdb0`、デコンパイル `docs/Oblivion_decompiled.c:223019-223079`）は、性別添字を `lea eax,[eax+eax*2]; lea esi,[ecx+eax*8]`（`0x52bdc2`/`0x52bdc6`、1 性別 = 0x18 B）で選び、`[esi+0xb8]` の長さ（0xFFFF なら `[esi+0xb4]` の NUL 終端文字列長）が 0 でなければ `[esi+0xb0]` を返す（`0x52bdf1`〜`0x52bdfc`）。空なら male `+0xb0`（`0x52bdff`〜`0x52be30`）、さらに female `+0xc8`（`0x52be33`〜`0x52be6b`）をフォールバックし、両方空なら 0 を返す（`0x52be6e`）。 [確定(命令)]"}
  - {target: 0xb0, status: hypothesis, text: "- `TESRace+0xb0` / `+0xc8` は RACE loader `0x52d800` の body セクション MODL 先（`MNAM` 後 = male、`FNAM` 後 = female）が格納される場所。loader の該当分岐:"}
  - {target: 0x52dde1, status: hypothesis, text: "- `0x52dde1: test al,al; je 0x52de09` → body かつ MODL 系で、`0x52de1a..0x52de2e` が `index=[ebp-0x1c]`（0=male / 1=female）から `lea ecx,[ebx+eax*8+0xb0]` を計算し `call 0x46db00` で BSString を書く。 [確定(命令)]"}
  - {target: 0xe0, status: hypothesis, text: "- 逆に head セクションの MODL は `+0xe0 + idx*0x18` 側（`0x52dd9f..0x52ddb6`）へ入り、body MODL とは別枠。"}
  - {target: 0x000223C7, status: hypothesis, text: "- したがって EXE の beast 判定は「RACE の body MODL（tail メッシュ）が存在するか」で、これは ESM 上は Khajiit と Argonian の 2 種だけが満たす。 [確定(命令)]（ESM 実測: body MODL 非空は Khajiit `0x000223C7` と Argonian `0x00023FE9` のみ。15 件中 2 件。）"}
  - {target: 0x5cdc55, status: hypothesis, text: "- `0x5cdc55: call 0x52bdb0`（ecx=選択種族、直前に `0x5cdc3b: mov edi,[ecx]` の race）で戻り値 ≠0 を beast byte に保存（`setne` → `uStack_1a`）。"}
  - {target: 0x5cdc16, status: hypothesis, text: "- `0x5cdc16: cmp BYTE PTR [esp+0x16],bl` / `0x5cdc1a: je 0x5cde4a`。"}
  - {target: 0x5cdc22, status: hypothesis, text: "- beast 側: `0x5cdc22: mov edx,DWORD PTR ds:0xb38b68` → `0x5cdc2c: call eax`（`[vtable+0x18]` に文字列を渡す）。"}
  - {target: 0x5cde4c, status: hypothesis, text: "- 非 beast 側: `0x5cde4c: mov eax,ds:0xb38b70` → `0x5cde55: call edx`。"}
  - {target: 0x5cdc50, status: hypothesis, text: "- 参照: `0x5cdc50` と `0x5cddee` にも `call 0x52bdb0` がある（旧 race / 現 race の判定）。 [確定(命令)]"}
  - {target: 00528d90, status: hypothesis, text: "2. `FUN_00528d90`（`docs/Oblivion_decompiled.c:220496`〜、`0x528d90`）:"}
  - {target: 0x528fa5, status: hypothesis, text: "- `0x528fa5: call 0x52bdb0`（ecx=取得した race）→ `0x528fac: setne BYTE [esp+0x16]`。"}
  - {target: 0x5293c1, status: hypothesis, text: "- `0x5293c1: cmp BYTE PTR [esp+0x16],0` / `0x5293cc: je 0x5293de`。"}
  - {target: 0x5293d0, status: hypothesis, text: "- beast 側: `0x5293d0: mov edx,DWORD PTR ds:0xb38b68` → `0x5293da: call eax`。"}
  - {target: 0x5293e0, status: hypothesis, text: "- 非 beast 側: `0x5293e0: mov eax,ds:0xb38b70` → `0x5293e9: call edx`。"}
  - {target: 0x528efc, status: hypothesis, text: "- 旧 race 用の `0x528efc: call 0x52bdb0` → `0x529187: cmp BYTE [esp+0x15],al` もあり、変化時のみ再適用。 [確定(命令)]"}
  - {target: 00662f60, status: hypothesis, text: "3. `FUN_00662f60`（`docs/Oblivion_decompiled.c:425975`〜、`0x662f60`）:"}
  - {target: 0x662f70, status: hypothesis, text: "- `0x662f70: mov ecx,DWORD PTR [ebp+0xe8]`（race）→ `0x662f7c: call 0x52bdb0` → `0x662f81: test eax,eax; je 0x662f9f`。"}
  - {target: 0x662f8b, status: hypothesis, text: "- beast 側: `0x662f8b: mov edx,DWORD PTR ds:0xb38b68` → `0x662f9b: call eax`。"}
  - {target: 0x662fa5, status: hypothesis, text: "- 非 beast 側: `0x662fa5: mov eax,ds:0xb38b70` → `0x662fb4: call edx`。 [確定(命令)]"}
  - {target: 0052c870, status: hypothesis, text: "- 補助: `FUN_0052c870` 内 `0x52c6aa` / `0x52c6b8` も `call 0x52bdb0` を呼び、戻り値があれば body MODL BSString の vtable+0x14（文字列取得）を呼ぶだけ。骨格の選択・適用は上記 3 経路。 [確定(命令)]"}
  - {target: 0052bdb0, status: hypothesis, text: "**結論（停止条件該当）**: 骨格は RACE の MODL ではなく、C++ 側の `FUN_0052bdb0` が RACE body MODL の有無から beast を導出し、`TESRace` の `+0x70` フラグ（bit0=playable のみ）は見ずに GMST `0xb38b68` / `0xb38b70` を選ぶ分岐（`0x5cdc16`・`0x5293c1`・`0x662f81`）で決まる。NPC_ 側は NPC_ レコード自身の MODL 文字列が骨格パスを持つ。 [確定(命令)]"}
  - {target: 0x000223C7, status: hypothesis, text: "- Khajiit `0x000223C7`（レコード off `0x2297C`、payload offsets: DATA `0x22a9d`、NAM0 `0x22b00`、NAM1 `0x22e5f`、MNAM `0x22e65`、FNAM `0x22fa9`、SNAM `0x23347`）。全 79 サブレコード。"}
  - {target: 0x00000907, status: hypothesis, text: "- 人間代表 Imperial `0x00000907`（off `0x259BF`、payload offsets: DATA `0x25ae0`、NAM0 `0x25b35`、NAM1 `0x25e94`、MNAM `0x25e9a`、FNAM `0x25f86`、SNAM `0x262fc`）との差:"}
  - {target: 000223C7, status: hypothesis, text: "| 項目 | Khajiit 000223C7 | Imperial 00000907 |"}
  - {target: 0x00000001, status: hypothesis, text: "| DATA flags | 0x00000001（bit0 のみ） | 0x00000001（bit0 のみ） |"}
  - {target: 0x5B54, status: hypothesis, text: "| SNAM u16 | 0x5B54 | 0x358E |"}
  - {target: 0052bdb0, status: hypothesis, text: "| EXE beast 判定（FUN_0052bdb0） | 非空（tail）→ beast 側 0xb38b68 を選択 | 空 → 非 beast 側 0xb38b70 を選択 |"}
  - {target: 0x00023FE9, status: hypothesis, text: "- Argonian `0x00023FE9`（beast 2 例目）: head は INDX 1/2（耳）に MODL/ICON が無く、head MODL 7 + tail 2 = 9、body MODL は male/female とも `Characters\\Argonian\\Tail.NIF`、body slot4 ICON は male `Argonian\\Male\\tail.dds` / female `Argonian\\Female\\tail.dds`。body MODL 非空。 [確定(命令)]"}
  - {target: 0x000223C7, status: hypothesis, text: "- **Khajiit 0x000223C7 vs Imperial 0x00000907（DATA flags）**: 両者とも `0x00000001`（bit0 playable のみ、bit1..31=0）。DATA flags の差は **0**（beast ビットは存在しない）。「beast ビットが立つ/立たない」で両者を分けることはできない。 [確定(命令)(negative)]"}
  - {target: 0x0001559E, status: hypothesis, text: "- `0x0001559E` Imperial `SEUnaArmina` — `Characters\\_Male\\SkeletonBeast.NIF`"}
  - {target: 0x0001558D, status: hypothesis, text: "- `0x0001558D` DarkElf `SEErverDevani` — 同"}
  - {target: 0x0001559D, status: hypothesis, text: "- `0x0001559D` Orc `SEDumagGraBonk` — 同"}
  - {target: 0x0001558C, status: hypothesis, text: "- `0x0001558C` Orc `SEDulphumphGroUrgash` — 同"}
  - {target: 0x0005308E, status: hypothesis, text: "- 別枠: Sheogorath `0x0005308E` の NPC_ 1 件が `Characters\\_Male\\skeletonSESheogorath.nif` を使用。"}
  - {target: 0xb0, status: hypothesis, text: "対象: TESRace+0xb0 (male body MODL BSString) / TESRace+0xc8 (female body MODL BSString)"}
  - {target: 0x52bdf1, status: hypothesis, text: "非空ならポインタ返却 (0x52bdf1-0x52bdfc, 0x52be25-0x52be30, 0x52be60-0x52be6b)、両方空なら 0 (0x52be6e)"}
  - {target: 0x5cdc55, status: hypothesis, text: "0x5cdc55 call 0x52bdb0 -> 0x5cdc16 cmp BYTE [esp+0x16],bl / 0x5cdc1a je 0x5cde4a"}
  - {target: 0x5cdc22, status: hypothesis, text: "beast: 0x5cdc22 0xb38b68 -> 0x5cdc2c call [vtable+0x18]"}
  - {target: 0x5cde4c, status: hypothesis, text: "通常:  0x5cde4c 0xb38b70 -> 0x5cde55 call edx"}
  - {target: 0x528fa5, status: hypothesis, text: "0x528fa5 call 0x52bdb0 -> 0x528fac setne [esp+0x16]"}
  - {target: 0x5293c1, status: hypothesis, text: "0x5293c1 cmp BYTE [esp+0x16],0 / 0x5293cc je 0x5293de"}
  - {target: 0x5293d0, status: hypothesis, text: "beast: 0x5293d0 0xb38b68 -> 0x5293da call eax"}
  - {target: 0x5293e0, status: hypothesis, text: "通常:  0x5293e0 0xb38b70 -> 0x5293e9 call edx"}
  - {target: 0x662f7c, status: hypothesis, text: "0x662f7c call 0x52bdb0 -> 0x662f81 test eax,eax / 0x662f83 je 0x662f9f"}
  - {target: 0x662f8b, status: hypothesis, text: "beast: 0x662f8b 0xb38b68 -> 0x662f9b call eax"}
  - {target: 0x662fa5, status: hypothesis, text: "通常:  0x662fa5 0xb38b70 -> 0x662fb4 call edx"}
  - {target: 0x2fc, status: hypothesis, text: "- `SNAM` u16（TESRace+0x2fc）の意味。loader 読込 `0x52da69..0x52da7f`、複製 `0x52c849/0x52c853`、比較 `0x52cbc3/0x52cbca` までは確認したが、用途は未確認。"}
  - {target: 0x2fc, status: hypothesis, text: "3. `SNAM`（TESRace+0x2fc）の意味と、`FUN_00528d90`/`FUN_00662f60` の役割名を必要なら #RE で追加調査する。"}
  - {target: 0xb0, status: hypothesis, text: "- `DATA` に beast ビットは無い。**RACE body MODL（male `+0xb0` / female `+0xc8`）が"}
  - {target: 0xb38b68, status: hypothesis, text: "非空なら beast** と導出し、GMST `sNPCModelBeast`（`0xb38b68`）/ `sNPCModel`（`0xb38b70`）"}
  - {target: 0052bdb0, status: hypothesis, text: "で骨格を選ぶ（`FUN_0052bdb0`、分岐 `0x5cdc16` / `0x5293c1` / `0x662f81`）。"}
  - {target: 0x1559E, status: hypothesis, text: "- 非 beast なのに `SkeletonBeast.NIF` を使う NPC_ 4 件（0x1559E / 0x1558D / 0x1559D /"}
  - {target: 0x1558C, status: hypothesis, text: "0x1558C）は NPC_ 自身の MODL が明示的にそうなっているだけで、種族判定は RACE 側"}
値表: claims.tsv#47051-47149, targets.tsv

# v925 — RACE レコードと獣人骨格（Lane Q）

計測日: 2026-12-15。Lane Q（`app/` 編集なし・端末/adb 不使用・commit なし・正典 read-only・`docs/` へバイナリ配置なし）。
入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）。probe は `/tmp/opencode/v925_probe.py` / `/tmp/opencode/v925_full.py`、生出力は `/tmp/opencode/v925_summary.txt` / `/tmp/opencode/v925_dump.txt` / `/tmp/opencode/v925_full.txt`、JSON は `/tmp/opencode/v925_races.json`。
EXE は `/mnt/d/re/Oblivion.exe`（逆アセンブル `/mnt/d/re/objdump_text.txt`、デコンパイル `docs/Oblivion_decompiled.c`）。

## 質問

1. RACE 15 件のサブレコード種別を全件集計する（DATA / MODL / RGOB / HDPT / NAM0 / NAM1 等）。
2. DATA のフラグ語を全ビット書き、獣人（beast）ビットの位置を特定し、該当種族を全件列挙する。
3. 獣人種族の MODL（SkeletonBeast.NIF 等）と人間種族の MODL を対比し、骨格選択が RACE の MODL か C++ ハードコードかを命令アドレスで切り分ける。
4. Khajiit の体部（足首・尾）と HDPT 一覧を出し、人間種族との差を表にする。
5. 性別ごとの体部差（male/female のサブレコード対）を出す。
陰性対照: Khajiit `0x000223C7` と Imperial `0x00000907` の beast ビット／MODL 差。獣人ビットが立つのに SkeletonBeast を使わない種族の列挙。
停止条件: 骨格が MODL でなく C++ 側にある場合、その関数と分岐を出して止まる。

## 事実

### 0. 走査と入力検証 [確定(命令)]（ESM 実測）

- `/mnt/d/re/Oblivion.esm`: md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B。
- トップレベル GRUP を再帰走査: レコード総数 1,167,017、`RACE` 15 件。RACE 15/15 はフラグ `0x00000000`（無圧縮）。既存 `docs/evidence/esm_diff/RACE.md` と RACE は無圧縮である点が一致。
- RACE 15 件の FormID / レコード先頭ファイルオフセット（`/tmp/opencode/v925_full.py` 実測）:

```text
EDID          FormID    off       rawlen  nsubs
Sheogorath    0005308E  0x1DADB   2039    70
GoldenSaint   0001208F  0x1E2E6   2159    71
DarkSeducer   0001208E  0x1EB69   2181    71
VampireRace   00000019  0x1F402   2015    67
Dremora       00038010  0x1FBF5   2048    69
Argonian      00023FE9  0x20409   2313    73
Nord          000224FD  0x20D26   2341    75
Breton        000224FC  0x2165F   2396    76
WoodElf       000223C8  0x21FCF   2457    75
Khajiit       000223C7  0x2297C   2495    79
DarkElf       000191C1  0x2334F   2534    82
Orc           000191C0  0x23D49   2327    82
HighElf       00019204  0x24674   2490    80
Redguard      00000D43  0x25042   2409    75
Imperial      00000907  0x259BF   2353    71
```

- サブレコード切り出しエラー（truncated / trailing）は 0 件。全 15 件でサブレコード列がレコード payload 長と完全一致。 [確定(命令)]

### 1. RACE サブレコード種別の全件集計 [確定(命令)]

15 件合計。`recs` はタグを持つレコード数、`subs` は出現回数、`sizes` は payload 長（B）。RACE に `RGOB` は 0 回、`HDPT` は 0 回。ESM 全体にも `HDPT` レコード・`RGOB` レコードは 0 件（別途、`HAIR` 57 件・`EYES` 13 件が存在）。

```text
tag   recs/15  subs  sizes / 備考
EDID  15       15    4..12B（15 種）
FULL  14       14    4..13B（欠落 1 = VampireRace 00000019）
DESC  15       15    1B:5（空）, 161..248B:10
DATA  15       15    36B ×15
CNAM  15       15    1B ×15
PNAM   7        7    4B ×7
UNAM   7        7    4B ×7
ATTR  15       15    16B ×15
VNAM   5        5    8B ×5
DNAM  12       12    8B ×12
SPLO  11       26    4B ×26
HNAM  15       15    0B:2, 12..88B:13（4 の倍数）
ENAM  15       15    0B:1, 4B:7, 8B:1, 12B:3, 16B:3
NAM0  15       15    0B マーカー ×15
NAM1  15       15    0B マーカー ×15
MNAM  15       15    0B マーカー ×15
FNAM  15       15    0B マーカー ×15
SNAM  15       15    2B ×15
INDX  15      285    4B ×285（15 件とも 19 個 = head 9 + male 5 + female 5）
MODL  15      137    NUL 終端パス文字列
MODB  15      137    4B ×137
ICON  15      227    NUL 終端パス文字列
FGGS  15       15    200B ×15
FGGA  15       15    120B ×15
FGTS  15       15    200B ×15
XNAM   9       34    8B ×34
RGOB   0        0    出現なし
HDPT   0        0    出現なし（ESM 全体でも 0 レコード）
```

- 既存 `docs/evidence/esm_diff/RACE.md` §2 の件数（EDID15/FULL14/DESC15/DATA15/CNAM15/PNAM7/UNAM7/ATTR15/VNAM5/DNAM12/SPLO26/HNAM15/ENAM15/SNAM15/INDX285/MODL137/MODB137/ICON227/FGGS15/FGGA15/FGTS15/XNAM34/NAM0・NAM1・MNAM・FNAM15）と全数一致。 [確定(命令)]
- `NAM0` は head パート開始、`NAM1` は head パート終了、`MNAM` は male body 開始、`FNAM` は female body 開始の 0B マーカー。EXE の RACE loader `0x52d800` でも `NAM0` で `bVar2=1`（`0x52d8a3: mov BYTE [ebp-0x5],1`）、`NAM1` で `bVar2=0`（`0x52d89a: mov BYTE [ebp-0x5],0`）、`MNAM` で性別添字 0（`0x52da5d`）、`FNAM` で性別添字 1（`0x52da51`）を設定している。 [確定(命令)]

### 2. DATA フラグ語の全ビット [確定(命令)]

- `DATA` は全 15 件 36 B。`+0..13` スキル 7 組、`+14..15` 予約、`+16..31` 4 floats、`+32..35` u32 flags（`app/src/main/cpp/assets/esm_reader.cpp:2329-2348`）。EXE では `0x52d8ac` の `push 0x24; lea eax,[ebx+0x50]; call 0x46bda0` で DATA 36 B を `[TESRace+0x50..0x73]` に丸ごとコピーし、`+32` が `[TESRace+0x70]` に載る（既存 `tmp/re/v369_race_playable_flag_ruling.md` と一致）。
- 実データの flags 値は **`0x00000000` と `0x00000001` の 2 値のみ**。

```text
bit  31..1                     bit 0
値   全 15 件で 0（出現なし）    0x00000000: 5 件 / 0x00000001: 10 件
```

- **bit0 = playable** [確定(命令)]。bit0=1 の 10 件: `Argonian 00023FE9 / Nord 000224FD / Breton 000224FC / WoodElf 000223C8 / Khajiit 000223C7 / DarkElf 000191C1 / Orc 000191C0 / HighElf 00019204 / Redguard 00000D43 / Imperial 00000907`。
- bit0=0 の 5 件: `Sheogorath 0005308E / GoldenSaint 0001208F / DarkSeducer 0001208E / VampireRace 00000019 / Dremora 00038010`。
- **獣人（beast）ビットは DATA flags に存在しない** [確定(命令)(negative)]。Khajiit と Argonian の flags も人間種族と同じ `0x00000001`（bit0 のみ）で、bit1..31 は全 15 件で 0。EXE の RACE loader 自体も DATA をフラグ解釈せず 36 B memcpy するだけ。したがって「beast ビットで列挙」はデータ上できない。 [確定(命令)]
- 補助: `SNAM` は全 15 件 2 B（`0x2B98`〜`0x61A9` の 15 種、例 Khajiit `0x5B54` / Argonian `0x3CDC` / Imperial `0x358E`）。loader は `0x52da69..0x52da7f` でサイズ >=2 のとき `call 0x4510f0` により `[TESRace+0x2fc]` へ u16 を読み、`0x52c849`/`0x52c853` で複製、`0x52cbc3`/`0x52cbca` で比較される。beast 判定には使われていない（[未確認] 用途）。 [確定(命令)]

| 種族 | FormID | DATA flags | bit0 | bit1..31 |
|---|---|---:|---:|---|
| Sheogorath | 0005308E | 0x00000000 | 0 | 0 |
| GoldenSaint | 0001208F | 0x00000000 | 0 | 0 |
| DarkSeducer | 0001208E | 0x00000000 | 0 | 0 |
| VampireRace | 00000019 | 0x00000000 | 0 | 0 |
| Dremora | 00038010 | 0x00000000 | 0 | 0 |
| Argonian | 00023FE9 | 0x00000001 | 1 | 0 |
| Nord | 000224FD | 0x00000001 | 1 | 0 |
| Breton | 000224FC | 0x00000001 | 1 | 0 |
| WoodElf | 000223C8 | 0x00000001 | 1 | 0 |
| Khajiit | 000223C7 | 0x00000001 | 1 | 0 |
| DarkElf | 000191C1 | 0x00000001 | 1 | 0 |
| Orc | 000191C0 | 0x00000001 | 1 | 0 |
| HighElf | 00019204 | 0x00000001 | 1 | 0 |
| Redguard | 00000D43 | 0x00000001 | 1 | 0 |
| Imperial | 00000907 | 0x00000001 | 1 | 0 |

### 3. 骨格（Skeleton）選択の切り分け — RACE MODL ではなく C++ 分岐 [確定(命令)]

#### 3.1 RACE の MODL に Skeleton は 0 件

- RACE の MODL 137 個のうち `Skeleton` を含む文字列は **0 個**。RACE MODL は head パート 9 スロットのメッシュ（`HeadHuman.nif` / `EarsHuman.nif` / `MouthHuman.nif` 等）と、Khajiit/Argonian だけの male/female body 用 tail MODL（`KhajiitTail.NIF` / `Tail.NIF`）である。 [確定(命令)]
- 対して NPC_ 2482 件の `MODL` は骨格そのもの（`Characters\_Male\Skeleton.nif` / `Skeleton.NIF` / `SkeletonBeast.NIF` 等）。NPC_ の MODL は種族単位ではなく NPC レコードごとの文字列で、Khajiit 95/95 と Argonian 111/111 が `SkeletonBeast.NIF`、他種族は 2272 件中 2268 件が通常 `Skeleton` 系、4 件が `SkeletonBeast.NIF`、Sheogorath 1 件が `skeletonSESheogorath.nif`（下表）。 [確定(命令)]

```text
RACE EDID    NPC_数  NPC_ MODL 内訳
Khajiit       95     SkeletonBeast.NIF 95
Argonian     111     SkeletonBeast.NIF 111
Imperial     812     skeleton/Skeleton.nif/Skeleton.NIF 811, SkeletonBeast.NIF 1
DarkElf      187     skeleton系 186, SkeletonBeast.NIF 1
Orc          106     skeleton系 104, SkeletonBeast.NIF 2
Sheogorath     3     skeleton.NIF 2, skeletonSESheogorath.nif 1
その他9種   1168     skeleton 系 1168
```

#### 3.2 骨格文字列の供給元

- EXE 内の骨格文字列: `RaceSexMenu` ctor `FUN_005c4e40` で 2 本をプリロードし、dtor `FUN_005c4bf0` でアンロードする。 [確定(命令)]
  - `0x5c504d: push 0xa6d368` → `0x5c5069: call 0x439eb0`（文字列 VA `0xa6d368` = `Characters\_Male\Skeleton.nif`）
  - `0x5c5078: push 0xa6d344` → `0x5c507d: call 0x439eb0`（文字列 VA `0xa6d344` = `Characters\_Male\SkeletonBeast.nif`）
  - dtor: `0x5c4db3` / `0x5c4dc7` が同 VA を `call 0x4384e0`。
  - デコンパイル該当行: `docs/Oblivion_decompiled.c:330768-330769`（`FUN_004384e0` 2 本）と `:330894-330895`（`FUN_00439eb0` 2 本）。
- 実行時の骨格パスは GMST スロット `0xb38b68`（`sNPCModelBeast` = `Characters\_Male\SkeletonBeast.NIF`）と `0xb38b70`（`sNPCModel` = `Characters\_Male\Skeleton.NIF`）から引く（`tmp/re/v780_gmst_cache.md:1676-1677`、`tmp/re/v772_research_gmst.md:2070-2071`。EXE の生文字列にも `sNPCModelBeast` / `SkeletonBeast.NIF` が存在: grep ファイルオフセット 6683040 / 6683073）。 [確定(命令)]

#### 3.3 beast 判定は「RACE の body セクション MODL が非空か」— ビットではない

- `FUN_0052bdb0(ecx=TESRace*, arg=gender 0/1)`（`0x52bdb0`、デコンパイル `docs/Oblivion_decompiled.c:223019-223079`）は、性別添字を `lea eax,[eax+eax*2]; lea esi,[ecx+eax*8]`（`0x52bdc2`/`0x52bdc6`、1 性別 = 0x18 B）で選び、`[esi+0xb8]` の長さ（0xFFFF なら `[esi+0xb4]` の NUL 終端文字列長）が 0 でなければ `[esi+0xb0]` を返す（`0x52bdf1`〜`0x52bdfc`）。空なら male `+0xb0`（`0x52bdff`〜`0x52be30`）、さらに female `+0xc8`（`0x52be33`〜`0x52be6b`）をフォールバックし、両方空なら 0 を返す（`0x52be6e`）。 [確定(命令)]
- `TESRace+0xb0` / `+0xc8` は RACE loader `0x52d800` の body セクション MODL 先（`MNAM` 後 = male、`FNAM` 後 = female）が格納される場所。loader の該当分岐:
  - `0x52dde1: test al,al; je 0x52de09` → body かつ MODL 系で、`0x52de1a..0x52de2e` が `index=[ebp-0x1c]`（0=male / 1=female）から `lea ecx,[ebx+eax*8+0xb0]` を計算し `call 0x46db00` で BSString を書く。 [確定(命令)]
  - 逆に head セクションの MODL は `+0xe0 + idx*0x18` 側（`0x52dd9f..0x52ddb6`）へ入り、body MODL とは別枠。
- したがって EXE の beast 判定は「RACE の body MODL（tail メッシュ）が存在するか」で、これは ESM 上は Khajiit と Argonian の 2 種だけが満たす。 [確定(命令)]（ESM 実測: body MODL 非空は Khajiit `0x000223C7` と Argonian `0x00023FE9` のみ。15 件中 2 件。）

#### 3.4 骨格分岐の実アドレス（全 3 経路）

1. `FUN_005cda30`（RaceSexMenu の race 変更処理、`docs/Oblivion_decompiled.c:334707-334975`）:
   - `0x5cdc55: call 0x52bdb0`（ecx=選択種族、直前に `0x5cdc3b: mov edi,[ecx]` の race）で戻り値 ≠0 を beast byte に保存（`setne` → `uStack_1a`）。
   - `0x5cdc16: cmp BYTE PTR [esp+0x16],bl` / `0x5cdc1a: je 0x5cde4a`。
   - beast 側: `0x5cdc22: mov edx,DWORD PTR ds:0xb38b68` → `0x5cdc2c: call eax`（`[vtable+0x18]` に文字列を渡す）。
   - 非 beast 側: `0x5cde4c: mov eax,ds:0xb38b70` → `0x5cde55: call edx`。
   - 参照: `0x5cdc50` と `0x5cddee` にも `call 0x52bdb0` がある（旧 race / 現 race の判定）。 [確定(命令)]

2. `FUN_00528d90`（`docs/Oblivion_decompiled.c:220496`〜、`0x528d90`）:
   - `0x528fa5: call 0x52bdb0`（ecx=取得した race）→ `0x528fac: setne BYTE [esp+0x16]`。
   - `0x5293c1: cmp BYTE PTR [esp+0x16],0` / `0x5293cc: je 0x5293de`。
   - beast 側: `0x5293d0: mov edx,DWORD PTR ds:0xb38b68` → `0x5293da: call eax`。
   - 非 beast 側: `0x5293e0: mov eax,ds:0xb38b70` → `0x5293e9: call edx`。
   - 旧 race 用の `0x528efc: call 0x52bdb0` → `0x529187: cmp BYTE [esp+0x15],al` もあり、変化時のみ再適用。 [確定(命令)]

3. `FUN_00662f60`（`docs/Oblivion_decompiled.c:425975`〜、`0x662f60`）:
   - `0x662f70: mov ecx,DWORD PTR [ebp+0xe8]`（race）→ `0x662f7c: call 0x52bdb0` → `0x662f81: test eax,eax; je 0x662f9f`。
   - beast 側: `0x662f8b: mov edx,DWORD PTR ds:0xb38b68` → `0x662f9b: call eax`。
   - 非 beast 側: `0x662fa5: mov eax,ds:0xb38b70` → `0x662fb4: call edx`。 [確定(命令)]

- 補助: `FUN_0052c870` 内 `0x52c6aa` / `0x52c6b8` も `call 0x52bdb0` を呼び、戻り値があれば body MODL BSString の vtable+0x14（文字列取得）を呼ぶだけ。骨格の選択・適用は上記 3 経路。 [確定(命令)]

**結論（停止条件該当）**: 骨格は RACE の MODL ではなく、C++ 側の `FUN_0052bdb0` が RACE body MODL の有無から beast を導出し、`TESRace` の `+0x70` フラグ（bit0=playable のみ）は見ずに GMST `0xb38b68` / `0xb38b70` を選ぶ分岐（`0x5cdc16`・`0x5293c1`・`0x662f81`）で決まる。NPC_ 側は NPC_ レコード自身の MODL 文字列が骨格パスを持つ。 [確定(命令)]

### 4. Khajiit の体部（足首・尾）と HDPT [確定(命令)]（ESM 実測、スロット名はファイル名からの帰属 [部分確定]）

- Khajiit `0x000223C7`（レコード off `0x2297C`、payload offsets: DATA `0x22a9d`、NAM0 `0x22b00`、NAM1 `0x22e5f`、MNAM `0x22e65`、FNAM `0x22fa9`、SNAM `0x23347`）。全 79 サブレコード。
- Khajiit head スロット（INDX 0..8、`/tmp/opencode/v925_dump.txt:697-796` の連番 11..45）:
  - INDX 0: `Characters\Khajiit\HeadKhajiit.NIF`
  - INDX 1/2: `Characters\Khajiit\EarsKhajiit.NIF`（左右耳。ICON は `EarKhajiit.dds`）
  - INDX 3: `Characters\Khajiit\KhajiitMouth.NIF`（ICON は `Characters\Imperial\MouthHuman.dds`）
  - INDX 4/5: `KhajiitTeethLower.NIF` / `KhajiitTeethUpper.NIF`
  - INDX 6: `KhajiitTongue.NIF`（ICON は `Characters\Imperial\TongueHuman.dds`）
  - INDX 7/8: `Characters\Imperial\EyeLeftHuman.nif` / `EyeRightHuman.nif`（ICON なし）
- Khajiit body（MNAM/FNAM 後、INDX 0..4 = UpperBody / Leg / Hand / Foot / Tail。5 スロット）:

```text
性別   体部 MODL（MNAM/FNAM 直後）       INDX  ICON
male   Characters\Khajiit\KhajiitTail.NIF  0    Characters\Khajiit\Male\UpperBodyMale.dds
                                            1    Characters\Khajiit\Male\LegMale.dds
                                            2    Characters\Khajiit\Male\HandMale.dds
                                            3    Characters\Khajiit\Male\FootMale.dds        ← 足首/Foot
                                            4    Characters\Khajiit\Female\tail.dds         ← 尾（male なのに female パス）
female Characters\Khajiit\KhajiitTail.NIF  0    Characters\Khajiit\Female\UpperBodyFemale.dds
                                            1    Characters\Khajiit\Female\LegFemale.dds
                                            2    Characters\Khajiit\Female\HandFemale.dds
                                            3    Characters\Khajiit\Male\FootMale.dds        ← 足首/Foot（male パスと共用）
                                            4    Characters\Khajiit\Female\tail.dds         ← 尾
```

- **HDPT**: RACE のサブレコードにも ESM 全体のレコード種別にも `HDPT` は 0 件。Oblivion.esm にあるのは `HAIR` 57 件・`EYES` 13 件で、RACE は hair/eye を `HNAM`/`ENAM` の FormID 配列で参照する。HDPT 一覧は正典 ESM に存在しない [確定(命令)(negative)]。
- 人間代表 Imperial `0x00000907`（off `0x259BF`、payload offsets: DATA `0x25ae0`、NAM0 `0x25b35`、NAM1 `0x25e94`、MNAM `0x25e9a`、FNAM `0x25f86`、SNAM `0x262fc`）との差:

| 項目 | Khajiit 000223C7 | Imperial 00000907 |
|---|---|---|
| DATA flags | 0x00000001（bit0 のみ） | 0x00000001（bit0 のみ） |
| SNAM u16 | 0x5B54 | 0x358E |
| head INDX | 0..8、9 個すべて MODL/ICON あり（eye は ICON なし） | 0..8、9 個すべて MODL/ICON あり（eye は ICON なし） |
| head MODL | HeadKhajiit / EarsKhajiit / KhajiitMouth / KhajiitTeethLower/Upper / KhajiitTongue / Imperial Eye*Human | HeadHuman / EarsHuman / MouthHuman / TeethLower/UpperHuman / TongueHuman / Eye*Human |
| body MODL（male/female） | `KhajiitTail.NIF` 両性 | なし（0 バイト、MODL サブレコード自体が male/female 双方に無い） |
| body INDX 数 | 5（0..4、slot4 = tail） | 5（0..4、slot4 は ICON なし） |
| body slot 3（Foot/足首） | male/female とも `Khajiit\Male\FootMale.dds` | male `Imperial\Male\FootMale.dds` / female `Imperial\Female\FootFemale.dds` |
| body slot 4（Tail/尾） | male/female とも `Khajiit\Female\tail.dds` | なし |
| RACE MODL 総数 | 11（head 9 + tail 2） | 9（head のみ） |
| EXE beast 判定（FUN_0052bdb0） | 非空（tail）→ beast 側 0xb38b68 を選択 | 空 → 非 beast 側 0xb38b70 を選択 |
| NPC_ MODL | 95/95 `SkeletonBeast.NIF` | 811/812 通常 Skeleton、1/812 `SkeletonBeast.NIF` |

- Argonian `0x00023FE9`（beast 2 例目）: head は INDX 1/2（耳）に MODL/ICON が無く、head MODL 7 + tail 2 = 9、body MODL は male/female とも `Characters\Argonian\Tail.NIF`、body slot4 ICON は male `Argonian\Male\tail.dds` / female `Argonian\Female\tail.dds`。body MODL 非空。 [確定(命令)]

### 5. 性別ごとの体部差（male/female サブレコード対） [確定(命令)]

- RACE の構造は全 15 件で共通: `NAM0` → head（INDX 9 + MODL/MODB/ICON）→ `NAM1` → `MNAM` → male body → `FNAM` → female body。INDX は head 9 + male 5 + female 5 = 19 個（15 件 ×19 = 285、実測と一致）。 [確定(命令)]
- non-beast 13 種（Sheogorath 等含む）: male/female とも body MODL なし。body ICON は slot 0..3 の 4 枚（4 番目の slot4 は INDX のみで ICON/MODL なし）。male/female の差は ICON のフォルダ名（`\Male\...Male.dds` vs `\Female\...Female.dds`）のみ。 [確定(命令)]
- Khajiit: male/female とも body MODL `KhajiitTail.NIF` 1 本。INDX 0..4 の 5 スロット。ICON は slot0..2 が性別別、slot3 は両性とも `\Male\FootMale.dds`、slot4 は両性とも `\Female\tail.dds`（性別で分かれていない）。 [確定(命令)]
- Argonian: male/female とも body MODL `Argonian\Tail.NIF` 1 本。INDX 0..4 の 5 スロット、ICON は slot0..4 すべて性別別（male `Argonian\Male\*`、female `Argonian\Female\*`、tail 含む）。 [確定(命令)]
- head は性別分割なし（NAM0〜NAM1 間は共通 9 スロット、male/female の head サブレコード対は存在しない）。male/female 差は MNAM 以降の body セクションのみ。 [確定(命令)]

## 陰性対照

- **Khajiit 0x000223C7 vs Imperial 0x00000907（DATA flags）**: 両者とも `0x00000001`（bit0 playable のみ、bit1..31=0）。DATA flags の差は **0**（beast ビットは存在しない）。「beast ビットが立つ/立たない」で両者を分けることはできない。 [確定(命令)(negative)]
- **同 2 件（MODL）**: Khajiit は RACE body MODL が `KhajiitTail.NIF`（male/female 各 1、RACE MODL 合計 11）、Imperial は body MODL が無く RACE MODL 合計 9（head のみ）。両者とも RACE MODL に Skeleton 文字列はない。骨格は NPC_ MODL（Khajiit 95/95 SkeletonBeast、Imperial 811/812 通常 Skeleton + 1 件 SkeletonBeast）と C++ の `FUN_0052bdb0` 由来分岐で決まる。 [確定(命令)]
- **獣人ビットが立つのに SkeletonBeast を使わない種族**: DATA に beast ビットがないため該当 0 件 [確定(命令)(negative)]。代替の beast 判定（body MODL 非空 = Khajiit/Argonian）で数えても、Khajiit 95/95・Argonian 111/111 が SkeletonBeast で、使わない beast 種族は 0 件 [確定(命令)]。
- **逆方向の陰性対照（非 beast 種族なのに SkeletonBeast を使う NPC_）**: 4 件 [確定(命令)]。
  - `0x0001559E` Imperial `SEUnaArmina` — `Characters\_Male\SkeletonBeast.NIF`
  - `0x0001558D` DarkElf `SEErverDevani` — 同
  - `0x0001559D` Orc `SEDumagGraBonk` — 同
  - `0x0001558C` Orc `SEDulphumphGroUrgash` — 同
  - 別枠: Sheogorath `0x0005308E` の NPC_ 1 件が `Characters\_Male\skeletonSESheogorath.nif` を使用。
- **HDPT/RGOB の陰性対照**: RACE サブレコード 0 件、ESM レコード 0 件（`HAIR` 57 / `EYES` 13 のみ）。HDPT を RACE の一部として探す前提自体が実データと不一致。 [確定(命令)(negative)]

## 停止条件判定

**該当（停止）**。骨格選択は RACE の MODL ではなく C++ 側にある。関数と分岐は以下。

```text
判定関数: FUN_0052bdb0(ecx=TESRace*, arg=0/1)
  対象: TESRace+0xb0 (male body MODL BSString) / TESRace+0xc8 (female body MODL BSString)
  非空ならポインタ返却 (0x52bdf1-0x52bdfc, 0x52be25-0x52be30, 0x52be60-0x52be6b)、両方空なら 0 (0x52be6e)

分岐1: FUN_005cda30 (RaceSexMenu race 変更)
  0x5cdc55 call 0x52bdb0 -> 0x5cdc16 cmp BYTE [esp+0x16],bl / 0x5cdc1a je 0x5cde4a
  beast: 0x5cdc22 0xb38b68 -> 0x5cdc2c call [vtable+0x18]
  通常:  0x5cde4c 0xb38b70 -> 0x5cde55 call edx

分岐2: FUN_00528d90
  0x528fa5 call 0x52bdb0 -> 0x528fac setne [esp+0x16]
  0x5293c1 cmp BYTE [esp+0x16],0 / 0x5293cc je 0x5293de
  beast: 0x5293d0 0xb38b68 -> 0x5293da call eax
  通常:  0x5293e0 0xb38b70 -> 0x5293e9 call edx

分岐3: FUN_00662f60
  0x662f7c call 0x52bdb0 -> 0x662f81 test eax,eax / 0x662f83 je 0x662f9f
  beast: 0x662f8b 0xb38b68 -> 0x662f9b call eax
  通常:  0x662fa5 0xb38b70 -> 0x662fb4 call edx
```

上記のとおり停止条件に該当したため、ここで停止する（移植実装・C++ 側のさらなる消費先解析は行わない）。

## 未確認

- `SNAM` u16（TESRace+0x2fc）の意味。loader 読込 `0x52da69..0x52da7f`、複製 `0x52c849/0x52c853`、比較 `0x52cbc3/0x52cbca` までは確認したが、用途は未確認。
- `FUN_00528d90` / `FUN_00662f60` / `FUN_0052c870` の高水準の役割名（アドレスと分岐のみ確認、関数名の同定は未実施）。
- head/body の INDX スロット番号→部位名の対応はファイル名（Head/Mouth/Teeth/Tongue/Eye/Tail/Foot 等）からの帰属であり、レコード内に明示名はない（[部分確定]）。
- `MNAM`/`FNAM` は実データで全 15 件 0 B のマーカーだが、現行 `decodeRace`（`app/src/main/cpp/assets/esm_reader.cpp:2245-2269`）は `MNAM`/`FNAM` をモデルパス文字列として読み、空なら先頭 2 個の MODL（head/ear）を maleModelPath/femaleModelPath に代入している。これは既存 `docs/evidence/esm_diff/RACE.md` の指摘どおりだが、`app/` は編集禁止のため本レポートでは差分の記録に留める（実データの MNAM/FNAM は 0 B）。
- HDPT の中身一覧: 正典 ESM に HDPT が存在しないため出力不能（別プラグイン/別ゲームのレコード種別の可能性）。HAIR/EYES の個別一覧は本レーン対象外のため未集計。

## 次

1. 実装側（メイン判断）: beast をフラグビットで読む前提を捨て、EXE と同じ「male/female body MODL のいずれかが非空」という導出にするか、RACE パーサに body MODL 保持を追加するチケットを起票する。
2. 現行 `decodeRace` の `MNAM`/`FNAM`→モデルパス扱い（`app/src/main/cpp/assets/esm_reader.cpp:2239-2269`）と、RACE body MODL 未保持の扱いを別チケットで検討する（本レーンでは `app/` 未編集）。
3. `SNAM`（TESRace+0x2fc）の意味と、`FUN_00528d90`/`FUN_00662f60` の役割名を必要なら #RE で追加調査する。


## 裁定（親レーン、2026-12-16）— 骨格規則

- `DATA` に beast ビットは無い。**RACE body MODL（male `+0xb0` / female `+0xc8`）が
  非空なら beast** と導出し、GMST `sNPCModelBeast`（`0xb38b68`）/ `sNPCModel`（`0xb38b70`）
  で骨格を選ぶ（`FUN_0052bdb0`、分岐 `0x5cdc16` / `0x5293c1` / `0x662f81`）。
  これは「尾がある種族＝獣人骨格」という body MODL に基づく導出であり、フラグビットではない。
- body MODL が非空なのは Khajiit（`KhajiitTail.NIF`）と Argonian（`Tail.NIF`）の 2 種だけ。
- 非 beast なのに `SkeletonBeast.NIF` を使う NPC_ 4 件（0x1559E / 0x1558D / 0x1559D /
  0x1558C）は NPC_ 自身の MODL が明示的にそうなっているだけで、種族判定は RACE 側
  （body MODL 非空）だけで足りる。実装では DATA bit を探さない。
