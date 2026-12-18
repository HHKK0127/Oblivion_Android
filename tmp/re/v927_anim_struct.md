id: v927
title: v927 — KFF/KF・アニメーショングループ・ブレンド・骨格ノード対応（Lane S）
claim: KFFZ の実体は **NUL 区切り .kf ファイル名リスト**（文字列バッファ）。時間・回転・移動の triple は KFFZ には無い。[確定(命令)]
status: confirmed
kind: 確定
targets: 0x51AC70, 0xB102E0, 0x520200, 0x5a46464b, 0x6cd0f0, 0x14000004, 0x6c6dc0, 0x6ca950, 0xB10290, 0xB102B8, 0xB102C8, 0x0007B7EE
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x6371e, status: hypothesis, text: "NPC 0x6371e (SEJyggalagVoice) KFFZ 94 hex:"}
  - {target: 0x56028, status: hypothesis, text: "NPC 0x56028 (SE01GateVoice1) KFFZ 94（同一バイト列）"}
  - {target: 0x13640, status: hypothesis, text: "NPC 0x13640 (SESheogorath)  KFFZ 94（同一バイト列）"}
  - {target: 0x9661a, status: hypothesis, text: "例 0x9661a SEUncleLeo: 305B"}
  - {target: 0x7929a, status: hypothesis, text: "例 0x7929a: 17B 'forward_wolf.kf\\0\\0'"}
  - {target: 0x78c56, status: hypothesis, text: "例 0x78c56: 14B 'CastTouch.kf\\0\\0'"}
  - {target: 004688d0, status: hypothesis, text: "- ローダ `FUN_004688d0 @ 0x4688d0`（`objdump_text.txt` 0x4688e0 付近 `cmp eax,0x5a46464b`、decompiled.c:82264）は `FUN_004510b0()` のタグが `0x5a46464b`（\"KFFZ\" LE）のときだけ、サブレコード先頭からサイズ分をコピーし NUL 区切り文字列を `FUN_00468860` でリストへ登録する。NPC/CREA 側コールサイト: `0x5284ad`（NPC ローダ側 `FUN_00527e40`）と `0x51e10d` 付近（CREA ローダ側 `FUN_0051dd00`）、フィールドはレコード＋`0x94`（`param_1 + 0x25` int*）。[確定(命令)]"}
  - {target: 004688d0, status: hypothesis, text: "- 既定の `FUN_004688d0` は `0x468810`（既存チェック）/`0x468860`（追加）/`0x4688b0`（非空判定）と同居。decompiled.c:82274 で `cmp ... 0x5a46464b`。[確定(命令)]"}
  - {target: 0x14000004, status: hypothesis, text: "meshes\\characters\\_male\\idle.kf                              25817 B      84    Gamebryo ... 20.0.0.4 (0x14000004) 11/11  Idle"}
  - {target: 0x14000004, status: hypothesis, text: "- `.kf` はテキストではなく **Gamebryo NIF バイナリ 20.0.0.4**。ヘッダは magic 行 → `u32 version` → `u8 endian(=1)` → `u32 user_version` → `u32 num_blocks` → `u32 BS version (user_version2)` → 3 本の BzString → `u16 num_block_types` → 型名文字列 → `num_blocks` 個の `u16` block type index → `u32 num_groups` → block 0。[確定(命令)]（`nif-core/src/header.rs` のレイアウトと実測バイト列一致。idle.kf: `04 00 00 14` = 0x14000004, endian=1, uv=11, num_blocks=84, uv2=11, nbt=10, block0 offset 0x1ce）"}
  - {target: 0xB102E0, status: hypothesis, text: "- `Oblivion.exe` PE VA **0xB102E0** から **43 件 × stride 0x24 (36B)** のレコード表。各レコードは `+0x00 = char* name`、以降 8 個の int フィールド（`+0x04..+0x20`）。終端は 0xB102E0 + 43*0x24 = 0xB108EC（ここから別の sequence group / text key 文字列ポインタ表が続く）。[確定(命令)]（PE バイト実読、decompiled.c 211527 の `(&PTR_DAT_00b102e0)[idx*9]`、objdump 0x4722c5 `lea eax,[eax+eax*8]; mov ecx,[eax*4+0xb102e0]`）"}
  - {target: 0xB102E0, status: hypothesis, text: "- **グループ ID 0..42 の名前表**（`0xB102E0`）:"}
  - {target: 0x20, status: hypothesis, text: "- 生フィールド（`+4..+0x20`、43 件）は実測で例: Idle `(0,0,1,0,1,-1,0,0)`、SpecialIdle `(0,4,0,0,1,-1,0,0)`、Equip `(0,3,2,0,1,2,-1,0)`、AttackLeft `(1,3,4,0,1,2,3,-1)`、AttackBow `(0,3,7,0,1,2,3,4)`、Death `(1,5,0,0,1,-1,0,0)`。`+0x0C` は `0x51AC80`（4/5/6/7 で true）と `0x51ACC0`（==5 で true）が参照し、`+0x08 == 1` は `0x5EFFD0`（line 356576）と KF note 検証が参照する。他のフィールド意味は未確定。[部分確定]"}
  - {target: 0xB10290, status: hypothesis, text: "- **20 エントリの補助名表 `0xB10290`**（4B ポインタ×20）:"}
  - {target: 0xB102B8, status: hypothesis, text: "idx 10..13: \"\", Sneak, Swim, Fly                  （基数 0xB102B8、getter 0x51AC50 の 0..3 に対応）"}
  - {target: 0xB102C8, status: hypothesis, text: "idx 14..19: \"\", HandToHand, OneHand, TwoHand, Staff, Bow（基数 0xB102C8、getter 0x51AC60 の 0..5 に対応）"}
  - {target: 0x08, status: hypothesis, text: "- **TESAnimGroup オブジェクトの packed word (`+0x08` u16)** [確定(命令)]:"}
  - {target: 0x51AC70, status: hypothesis, text: "- `0x51AC70`: `byte[obj+8]` = グループ ID（0..42、上記 43 表の添字）"}
  - {target: 0x51AC60, status: hypothesis, text: "- `0x51AC60`: `(word[obj+8] >> 8) & 0xF` = weapon type（0..5 → 0xB102C8）"}
  - {target: 0x51AC50, status: hypothesis, text: "- `0x51AC50`: `word[obj+8] >> 12` = movement/state type（0..3 → 0xB102B8）"}
  - {target: 0051AA10, status: hypothesis, text: "- setter/ctor: `FUN_0051AA10 @ 0x51aa10` が `*(short*)(obj+8) = arg`（line 210837）、`FUN_0051AB30 @ 0x51ab30` が vtable `0xA529CC` を貼り `FUN_0051AA10(param_2)` を呼ぶ。"}
  - {target: 0051B490, status: hypothesis, text: "- KF ロード時 `FUN_0051B490 @ 0x51b490`（decompiled.c:211558）が `FUN_0051AB30((state*0x10 + weapon)*0x100 + groupID)` を構築。`groupID` は KF sequence 名（`*(char**)(seq+8)`）を 43 表名と `__stricmp` 照合して決定（line 211527）。`SpecialIdle` のみ `FUN_0051AB30(2)`（line 211552）。`state` は KF ファイル名の Sneak/Swim/Fly 接頭辞（0xB102B8[1..3]）、`weapon` は HandToHand/OneHand/TwoHand/Staff/Bow 接頭辞（0xB102C8[1..5]）を `0x51b770`/`0x51b792` で抽出。[確定(命令)]"}
  - {target: 0x38, status: hypothesis, text: "- **IDLE レコードの `ANAM` 1B** は上記 packed word ではなく IDLE 固有の 1 バイトフィールドで、IDLE オブジェクト `+0x38` に格納される（`FUN_00520970 @ 0x520970` line 215436 `FUN_00450c20(param_1+0xe,1)` = offset 0x38）。[確定(命令)]"}
  - {target: 005201e0, status: hypothesis, text: "- コンストラクタ `FUN_005201e0 @ 0x5201e0`（line 214768）と `FUN_00520290`（line 214868）が既定値 **4** を書く。"}
  - {target: 00520200, status: hypothesis, text: "- `FUN_00520200 @ 0x520200` は `byte[+0x38] & 0x7f`、`FUN_00520210 @ 0x520210` は `byte[+0x38] >> 7` を返す。`FUN_00520220 @ 0x520220` はモデルパス末尾が `.kf`（文字列 0xA3CB20）かを返す。"}
  - {target: 005206b0, status: hypothesis, text: "- IDLE 選択 `FUN_005206b0 @ 0x5206b0` は条件 `FUN_0056a950(param_2,param_3)` と `(byte & 0x80)!=0 || モデルが .kf` で候補を返し、`+0x3c` の子チェーンを再帰。`FUN_00521450 @ 0x521450` は末尾で「bit7 が立っていて .kf でない IDLE」を棄却（line 216045-216047）。"}
  - {target: 0x04, status: hypothesis, text: "byte 0x04 (low7=4, bit7=0): 460"}
  - {target: 0x05, status: hypothesis, text: "byte 0x05 (low7=5, bit7=0): 155"}
  - {target: 0x84, status: hypothesis, text: "byte 0x84 (low7=4, bit7=1):  20"}
  - {target: 0x00, status: hypothesis, text: "byte 0x00:                    7"}
  - {target: 0x06, status: hypothesis, text: "byte 0x06:                    3"}
  - {target: 0x03, status: hypothesis, text: "byte 0x03:                    3"}
  - {target: 0x83, status: hypothesis, text: "byte 0x83 (low7=3, bit7=1):   1  (0x000C56CF MQ13BattleSpeechIdle)"}
  - {target: 0x85, status: hypothesis, text: "byte 0x85 (low7=5, bit7=1):   1  (0x0007B7EE SwimDeer)"}
  - {target: 00475300, status: hypothesis, text: "- `FUN_00475300 @ 0x475300` は IDLE の low7（`0x520200` の戻り）を pending idle 要求の `+0x0C` に渡し、既存要求の `+0xC` が 5→0, 6→3 に読み替えられる（objdump 0x47533a-0x475344）。low7 の 0..6 が 43 表のどれに当たるかを直接 index するコードは IDLE getter 側に無く、意味付けの一部は未確認。[部分確定]"}
  - {target: 0051B490, status: hypothesis, text: "- **グループ ID の生成は KF ロード期**の `FUN_0051B490`（`FUN_00436DA0 @ 0x436da0` から呼ばれ、decompiled.c:41389）で、KF の sequence 名 + ファイル名接尾辞（state/weapon）から packed word を作る。ランタイムは「既にロードされたグループ ID」を読んで現在状態に応じて分岐する。[確定(命令)]"}
  - {target: 0x51ac70, status: hypothesis, text: "- **グループ ID を読む実行時消費者**（`call 0x51ac70` は全 29 箇所、うち実行時判断 13 箇所）:"}
  - {target: 005ec180, status: hypothesis, text: "FUN_005ec180    0x5ec1ad           group-0x28 < 3（JumpStart/Loop/Land）→ 1。"}
  - {target: 0x5ec180, status: hypothesis, text: "0x5ec180                         他に FUN_0088d370()==2 でも 1。"}
  - {target: 005effd0, status: hypothesis, text: "FUN_005effd0    0x5f0020, 0x5f0035  actor vt+0x2d0 が 3/5/6 のとき: group==0x1d(BlockAttack)"}
  - {target: 0x08, status: hypothesis, text: "または 43表 +0x08==1 または param_2==6 で分岐。"}
  - {target: 005f43e0, status: hypothesis, text: "FUN_005f43e0    0x5f4409           group ∈ {0x14,0x15,0x16,0x22..0x27}"}
  - {target: 005fcab0, status: hypothesis, text: "FUN_005fcab0    0x5fcc15, 0x5fd7c9, group==0x29/0x2a/0x28（JumpLoop/Land/Start）、"}
  - {target: 0x5fd896, status: hypothesis, text: "0x5fd896, 0x5fd990, 43表 +0x08==1 / +0x0C 参照、FUN_0088d370() 0/1/2、"}
  - {target: 0x5fd9af, status: hypothesis, text: "0x5fd9af, 0x5fd9bc, 武器/装備の参照を交えた巨大状態機械。"}
  - {target: 0x5fe239, status: hypothesis, text: "0x5fe239"}
  - {target: 00634d10, status: hypothesis, text: "FUN_00634d10    0x634d4b           actor vt+0x2d0 が 2/4/5 かつ [this+0x17c]!=0 のとき"}
  - {target: 0x22, status: hypothesis, text: "group-0x22 < 6（CastSelf..CastTargetAlt）を判定。"}
  - {target: 0063cfb0, status: hypothesis, text: "FUN_0063cfb0    0x63d054           group==0x20(Death) かつ [this+0x17c]!=0 のとき"}
  - {target: 0x4040, status: hypothesis, text: "時刻差（0x4040xxx の回転/時計比較）で死亡処理。"}
  - {target: 0x51ac70, status: hypothesis, text: "- これらの分岐は **AI / 戦闘状態（攻撃・詠唱・ブロック・ジャンプ・死亡）と actor 状態フラグ**が主体で、移動速度の数値そのものを比較する単一関数は `0x51ac70` 呼出 29 箇所の範囲では見つからなかった。移動系は group 3..10（Forward/Backward/Left/Right/FastForward..FastRight）と state bits（Sneak/Swim/Fly）に分けて保持され、速度差は別グループとして KF ファイル名に固定されている。[部分確定]"}
  - {target: 005107a0, status: hypothesis, text: "- **再生 API 側の選択**: `FUN_005107a0 @ 0x5107a0`（\"PlayGroup Error: No 3d or controllers found...\" / \"Sequence '%s' not found...\" 文字列、decompiled.c:204446-204551）は group ID を 43 表の名前（`(&PTR_DAT_00b102e0)[group*9]`）に変換し、`FUN_004715a0(name)`（文字列→シーケンスのマップ検索、`FUN_0055e000` 経由、0x4715a0）で見つかった sequence を再生/停止する。既存の同名シーケンスを `FUN_006C9CB0` で止めてから起動する。[確定(命令)]"}
  - {target: 006C4200, status: hypothesis, text: "- **更新経路**: `FUN_006C4200 @ 0x6c4200`（manager Update、Active bit3 が立っているとき `+0x4c`/`+0x54` の sequence 配列を `FUN_006CA950` へ渡し、`+0x44==0` の sequence を末尾スワップで除去、decompiled.c:493925）→ `FUN_006CA950 @ 0x6ca950`（sequence 状態機械 `+0x44`: 1=active, 2/3=線形フェード, 4=残時間減衰, 5=フェードイン, 6=サイクル同期。`+0x4c`/`+0x50` の開始・終了時刻から `local_4`/`local_8` ramp を計算）→ `FUN_006C6DC0 @ 0x6c6dc0`（`m_fWeight(+0x1C) * local_4` を target interpolator の blend unit の weight `+4`、ease/phase を `+0x10`/`+0x14` に書き込み、キャッシュを `-FLT_MAX`・再計算フラグ bit2 を立てる、decompiled.c:496636）。[確定(命令)]"}
  - {target: 006CC5C0, status: hypothesis, text: "- **レジスタ/解除**: `FUN_006CC5C0 @ 0x6cc5c0`（空き unit 探索 → interp/weight/priority/ease 格納、`m_ucInterpCount(+0xE)++`、min/max priority 更新、満杯時 vcall `+0xA4` で拡張 or `0xFF`）、`FUN_006CC6E0 @ 0x6cc6e0`（unit クリア・残 unit から min/max 再計算・interpcount==1 で singleIdx 再設定）、`FUN_006CC3A0 @ 0x6cc3a0`（interpcount==1 → `FUN_006CBDF0` 単体、2 以上 → `FUN_006CD0F0` 正規化 + `FUN_006CBEE0` multi 合成）。[確定(命令)]"}
  - {target: 0x0C, status: hypothesis, text: "- **NiBlendInterpolator レイアウト**: flags `+0x0C`（bit0 ManagerControlled / bit1 OnlyUseHighestWeight / bit2 再計算要求）、`+0x0D` array size、`+0x0E` interp count、`+0x0F` single idx、`+0x10` max priority？（実装上は数値の大きい優先度側）、`+0x11` min priority、`+0x14` units（stride 0x18: +0 interp, +4 weight, +8 normalized weight, +0xC priority byte, +0x10 easeSpinner, +0x14 phase）、`+0x18` single interp、`+0x1C` weight threshold、`+0x20` total weight、`+0x24/28/2C` cache。[確定(命令)]（decompiled.c:501610-501755 と v187/v190 のテキストセーブ名から。フィールド名の一部は前回成果物の名前付けを踏襲）"}
  - {target: 006CD0F0, status: hypothesis, text: "- **正規化重み `FUN_006CD0F0 @ 0x6cd0f0`**（decompiled.c:501610-501755 実読）[確定(命令)]:"}
  - {target: 0x24, status: hypothesis, text: "- cache `+0x24` が `-FLT_MAX` なら再集計。各 unit で `w = unit.weight(+4) * unit.easeSpinner(+0x10)`。"}
  - {target: 0x10, status: hypothesis, text: "- priority == `+0x10` の群: `sumHigh(+0x24) += w`、最大 ease を `+0x2C` に記録、個数 `iVar7`。"}
  - {target: 0x11, status: hypothesis, text: "- priority == `+0x11` の群: `sumLow(+0x28) += w`。"}
  - {target: 0x1C, status: hypothesis, text: "- threshold `+0x1C > 0`: `normalized < threshold` を 0 にし、残りの合計が 1 でなければ `1/sum` を掛けて再正規化（合計<=0 なら全 0）。"}
  - {target: 006CBEE0, status: hypothesis, text: "- **Transform 合成**: `FUN_006CBEE0 @ 0x6cbee0` は各 unit の time で vcall `interp+0x4C` を呼び、スカラは weighted sum、クォータニオンは成分加重和＋内積が閾値 `0xA2FAAA8` 未満なら `FUN_00714CC0` で半球反転、失敗 unit は減算分母補正。`FUN_006CCBC0` は target へ per-unit `vcall +0x38` で適用。シェーダではなく CPU 側 Gamebryo NiBlend 系実装。[確定(命令)]（v190 §11-2 の再確認）"}
  - {target: 0x6c9590, status: hypothesis, text: "- KF の各 ControlledBlock は `StringPalette` のオフセットで **ターゲットノード名**（`Node Name` offset）、`Controller Type`（例: `NiTransformController`）、`Controller ID`、`Interpolator ID` を持つ。`NiControllerSequence::StoreTargets @ 0x6c9590` がターゲット名を骨格（NiNode 名）に照合し、失敗時は `\"NiControllerSequence::StoreTargets '%s'failed to resolve dependencies...\"` / `\"...failed to find target...\"` を出す（decompiled.c:498610-498833）。[確定(命令)]"}
  - {target: 0x00013640, status: hypothesis, text: "KFFZ あり: 0x00013640 SESheogorath / FULL \"Sheogorath\""}
  - {target: 0x6371E, status: hypothesis, text: "NPC_ KFFZ 3 件のうち最大（3 ファイル）。他の 2 件 0x6371E SEJyggalagVoice, 0x56028 SE01GateVoice1 も同一 94B。"}
  - {target: 0x000C47EC, status: hypothesis, text: "KFFZ 0 件: 0x000C47EC Maiqtheliar / FULL \"M'aiq the Liar\""}
  - {target: 00668D00, status: hypothesis, text: "1. `FUN_00668D00 @ 0x668d00`（decompiled.c:429542-429614）がモデルパスからディレクトリを取り、`Data\\Meshes\\<dir>\\Idle.KF` と `\\Death.KF` を組み立て、さらに 0xB102CC..0xB102DC の 5 武器名（HandToHand/OneHand/TwoHand/Staff/Bow）で `<weapon>Idle.KF` と `<weapon>TorchIdle.KF` を走査する。[確定(命令)]"}
  - {target: 004E3490, status: hypothesis, text: "2. `FUN_004E3490 @ 0x4e3490`（decompiled.c:178580-178638）も同じく `s_Meshes_00a3ca70 = \"Meshes\"` と `\\Idle.KF`（0xA370DC）/`\\Death.KF`（0xA370D0）からパスを作り `FUN_00434850` / `FUN_00475D80` でロード。欠落時は `\"Bad InitAnimation for NPC '%s' (%08X). Missing 'Idle' animation.\"` / Creature 版を出す。[確定(命令)]"}
  - {target: 005206b0, status: hypothesis, text: "4. ESM の IDLE 650 件は条件（CTDA 合計 1627）と親子/前後チェーンを持ち、ランタイムは `FUN_005206b0`/`FUN_00521450`/`FUN_00521450` 経由で条件を満たす IDLE フォームを選ぶ。IDLE MODL は 559 件が `.kf` で、558/559 の basename が BSA に存在（欠落 1: 0x00035668 MinotaurYieldDefault `Creatures\\Minotaur\\IdleAnims\\TwoHandYield.kf`）。ANAM 既定値 4 は 460 件。[部分確定]"}
  - {target: 00476080, status: hypothesis, text: "5. KFFZ の追加分は `FUN_00476080 @ 0x476080`（decompiled.c:94095-94125）が `\"%s\\\\%s\\\\%s\"` に `\"SpecialAnims\"` を挟んで `SpecialAnims\\<name>` をロードし、失敗時 `\"Failed to load animation file '%s'.\"` を出す。Sheogorath の 3 ファイルは BSA の `meshes\\characters\\_male\\specialanims\\forward_sheogorathwithcane.kf` / `turnleft_...` / `turnright_...`（DLCShiveringIsles - Meshes.bsa）に実在し、seq 名はそれぞれ `Forward_SheogorathWith_Cane` / `TurnLeft` / `TurnRight`。[確定(命令)] + [部分確定]"}
  - {target: 0x0009661A, status: hypothesis, text: "- CREA 914 件中 114 件が KFFZ を持つ（12.47%）。879 ファイル名、重複 payload 25 種。代表: `0x0009661A SEUncleLeo` MODL `Creatures\\Zombie\\Skeleton.NIF`、KFFZ 305B（`HandToHandAttackLeft.kf`, `HandToHandAttackLeftPower.kf`, `Walk03LeanBack.kf` 等 12 本）。[部分確定]"}
  - {target: 0051DD00, status: hypothesis, text: "- CREA 側ローダ `FUN_0051DD00 @ 0x51dd00` の KFFZ 分岐（decompiled.c:213076-213082、objdump 0x51e10c `cmp eax,0x5a46464b`）は NPC 側 `FUN_00527E40 @ 0x527e40`（decompiled.c:220164-220165、objdump 0x5284ac）と同じ `FUN_004688D0(record+0x94, subrec)` を呼ぶ。同じ NUL 区切りリスト形式。[確定(命令)]"}
  - {target: 0xB102E0, status: hypothesis, text: "- グループ番号の意味は **アクター種別に依存しない静止テーブル 0xB102E0** と TESAnimGroup オブジェクト（vtable 0xA529CC、+8 packed word）で決まり、CREA/NPC で別テーブルは存在しない。CREA 側の KF `HandToHandAttackLeft.kf` は seq 名 `AttackLeft` → 43 表 index 20（NPC の `Sh` 用 KF と同じ `AttackLeft`）に対応する。[確定(命令)]（表・KF 抽出で確認）"}
  - {target: 0x0007B7ED, status: hypothesis, text: "- CREA 用 IDLE フォーム（例: `0x0007B7ED Swim` ANAM=0x84, MODL `Creatures\\Bear\\IdleAnims`、`0x0006E2D4 SwimIdle` ANAM=0x84、`0x0002AD2B CreaturesDaedrothIdleAnimsSearch` ANAM=0x06、`0x0007B7EE SwimDeer` ANAM=0x85）も同じ IDLE ローダ `FUN_00520970`・同じ ANAM バイト規約（low7/bit7）を使う。全 IDLE 中 236 件が `Creatures` パスの MODL を持つ。[部分確定]"}
  - {target: 0x14000004, status: hypothesis, text: "- 条件1b（BSA `.kf` のヘッダ・版）：2457 本を走査、2448 本が `Gamebryo File Format, Version 20.0.0.4`（8 本 10.2.0.0、1 本 10.1.0.106）。サンプル抽出・ブロック走査で sequence 名・version 0x14000004・endian=1・uv=11 を確認。PASS（[部分確定]）。"}
  - {target: 0xB102E0, status: hypothesis, text: "- 条件2（グループ番号表の特定）：0xB102E0 の 43 件×0x24 表（0..42 の全名称を列挙）、補助 20 名表 0xB10290、packed word getter 0x51AC70/60/50、IDLE ANAM getter 0x520200/210/0x520970 を特定。PASS（[確定(命令)]）。IDLE ANAM low7 の名称対応の一部は未確認。"}
  - {target: 0x6CA950, status: hypothesis, text: "- 条件4（ブレンド・優先度）：0x6CA950 状態機械 → 0x6C6DC0 → 0x6CD0F0 正規化式・priority 抑制・threshold・OnlyUseHighestWeight・0x6CBDF0/0x6CBEE0 経路を実読。PASS（[確定(命令)]）。"}
  - {target: 0x4688d0, status: hypothesis, text: "- 陰性対照B（CREA 同一グループ意味）：CREA 114 KFFZ、同じローダ 0x4688d0、同じ 43 表・packed word・IDLE ANAM。CREA 用 IDLE 236 件確認。PASS（[部分確定]）。"}
  - {target: 0x520200, status: hypothesis, text: "- IDLE `ANAM` low7（0..6）が 20 名補助表のどの意味名に当たるかを直接 index するコードは確認できなかった（`0x520200` の戻りは pending idle 要求 `+0x0C` に渡され、`0x47533a-0x475344` で 5→0, 6→3 の読み替えのみ確認）。CREA 側の Swim IDLE が 0x84 なのに SwimDeer が 0x85（low7=5）となる理由も未確定。"}
  - {target: 0x51AC70, status: hypothesis, text: "- 移動速度の数値から Forward(3) / FastForward(7) を選ぶ関数（速度比較または velocity 使用箇所）は、`0x51AC70` 呼出 29 箇所と `PlayGroup` 経路の範囲では見つからなかった。GMST `fMoveCharWalkMin`/`fMoveCharWalkMax` は ESM に存在（4B float）だが、本レーンで exe の読手を追っていない。"}
  - {target: 0x51AC70, status: hypothesis, text: "- 実行時 group 選択の残り: actor 移動アニメーション更新関数（速度→group 3..10 / 0x51AC70 呼出以外の選択経路）と KF ControlledBlock Priority → blend unit priority の写像を追う。"}
  - {target: 0x84, status: hypothesis, text: "- IDLE ANAM low7 の 20 名表との対応、および bit7 の実運用（0x84 のディレクトリ MODL が 0x521450 で棄却されない理由）を IDLE 条件/親子チェーン経路で追う。"}
  - {target: 0xB102E0, status: hypothesis, text: "**非該当。** グループ番号表（0xB102E0 43 件 + 0xB10290 20 件）、消費関数（0x51AC70 他 13 実行時サイト、0x51B490、0x5107A0）、ブレンド規則（0x6CA950/0x6C6DC0/0x6CD0F0）、骨格対応（StoreTargets 0x6C9590 + 実測）、陰性対照 2 件まで到達した。探索範囲: `/mnt/d/re/Oblivion.esm` 全走査（NPC_/CREA/IDLE/ANIO/GMST）、`Oblivion.exe` PE VA 0xA370C0-0xA3CB60・0xB06000-0xB108EC、`objdump_text.txt` 0x40A200-0x4753E7 / 0x4E3490-0x4E3F06 / 0x51A120-0x51BE64 / 0x5201E0-0x5216A0 / 0x5EC180-0x5FEAxx / 0x634D10-0x63D054 / 0x668D00-0x669690 / 0x6C4200-0x6CD0F0、BSA `Oblivion - Meshes.bsa` と `DLCShiveringIsles - Meshes.bsa` の .kf 抽出・メタデータ。"}
値表: claims.tsv#47321-47402, targets.tsv

# v927 — KFF/KF・アニメーショングループ・ブレンド・骨格ノード対応（Lane S）

計測日: 2026-12-16。read-only レーン（`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし）。
入力: `/mnt/d/re/Oblivion.exe`（1.2.0.416, md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`（read-only 参照）、`Oblivion - Meshes.bsa` / `DLCShiveringIsles - Meshes.bsa`。
probe/抽出物: `/tmp/opencode/v927_*`（`v927_esm.py`, `v927_bsa.py`, `v927_kfparse.py`, `v927_kf/`, `v927_idle_dump.txt`, `v927_anio_dump.txt`, `v927_kf_list.tsv`）。

## 質問

1. KFF（実際のタグ・構造）と BSA 内 `.kf` のヘッダ・版を確認する。
2. アニメーショングループ番号表（IDLE / 移動 / 攻撃等）の所在と中身を特定する。
3. グループ選択の主体（AI 状態 / 移動速度 / 戦闘フラグ）と exe の消費関数を追う。
4. ブレンドと優先度（同時再生時の重み・割り込み）の規則を読む。
5. 骨格ノード名とアニメーション対象ノードの対応規則を書く。
陰性対照: KFFZ あり NPC と KFFZ 0 件 NPC の対比（既定 idle の供給元）、CREA でも同じグループ番号が同じ意味か。

## 事実

### 1. 実際のタグは `KFFZ`（ESM 内に `KFF` / `KF` レコードは 0 件）[部分確定]

コマンド: `python3 /tmp/opencode/v927_esm.py`（出力 `/tmp/opencode/v927_esm_out.txt`、IDLE/ANIO ダンプ `/tmp/opencode/v927_idle_dump.txt` / `v927_anio_dump.txt`）

```text
counts: NPC_ 2482, CREA 914, IDLE 650, ANIO 34, GMST 382, RACE 15
KFFZ NPC_: 3
 NPC 0x6371e (SEJyggalagVoice) KFFZ 94 hex:
  466f72776172645f5368656f676f726174685769746843616e652e6b6600
  5475726e4c6566745f5368656f676f726174685769746843616e652e6b6600
  5475726e52696768745f5368656f676f726174685769746843616e652e6b660000
 NPC 0x56028 (SE01GateVoice1) KFFZ 94（同一バイト列）
 NPC 0x13640 (SESheogorath)  KFFZ 94（同一バイト列）
KFFZ CREA: 114 レコード / 879 名前 / 重複 payload 25 種
 例 0x9661a SEUncleLeo: 305B
  HandToHandAttackLeft.kf\0HandToHandAttackLeftA.kf\0...\0Walk03LeanBack.kf\0\0
 例 0x7929a: 17B 'forward_wolf.kf\0\0'
 例 0x78c56: 14B 'CastTouch.kf\0\0'
NPC_ 側で `KFF` タグ・`KF` レコード・`KFM` レコードは 0 件。
NPC_ KFFZ は 3 件すべて 3 ファイル（最大 3 件）。CREA は 1〜12 ファイル（最大 305B 級）。
KFFZ 47 種の distinct ファイル名はすべて BSA の .kf basename に存在（欠落 0）。
```

- `KFFZ` の実体は **NUL 区切り `.kf` ファイル名リスト**（文字列バッファ）。時間・回転・移動の triple は KFFZ には無い。[確定(命令)]
  - ローダ `FUN_004688d0 @ 0x4688d0`（`objdump_text.txt` 0x4688e0 付近 `cmp eax,0x5a46464b`、decompiled.c:82264）は `FUN_004510b0()` のタグが `0x5a46464b`（"KFFZ" LE）のときだけ、サブレコード先頭からサイズ分をコピーし NUL 区切り文字列を `FUN_00468860` でリストへ登録する。NPC/CREA 側コールサイト: `0x5284ad`（NPC ローダ側 `FUN_00527e40`）と `0x51e10d` 付近（CREA ローダ側 `FUN_0051dd00`）、フィールドはレコード＋`0x94`（`param_1 + 0x25` int*）。[確定(命令)]
  - 既定の `FUN_004688d0` は `0x468810`（既存チェック）/`0x468860`（追加）/`0x4688b0`（非空判定）と同居。decompiled.c:82274 で `cmp ... 0x5a46464b`。[確定(命令)]
  - `docs/evidence/esm_diff` や v924 が「FaceGen」分類していた KFFZ は、中身が `.kf` 再生ファイル名リストであり、時間/回転/移動キーではない（文書と実データの食い違い）。[部分確定]

### 2. BSA 内 `.kf` の抽出・ヘッダ・版 [部分確定]

コマンド: `python3 /tmp/opencode/v927_bsa.py list`、`python3 /tmp/opencode/v927_bsa.py sample ...`、`python3 /tmp/opencode/v927_kfparse.py /tmp/opencode/v927_kf/*.kf`

```text
total kf 2457  compressed 2457  uncompressed 0
by archive {'DLCShiveringIsles - Meshes.bsa': 614, 'Oblivion - Meshes.bsa': 1843}
folders 96（上位: meshes\characters\_male\idleanims 341, meshes\characters\_male 323,
            meshes\characters\_1stperson 322, meshes\creatures\skeleton 80）
ヘッダ行の全数集計（2457 件）:
  Gamebryo File Format, Version 20.0.0.4 : 2448
  Gamebryo File Format, Version 10.2.0.0 :    8
  Gamebryo File Format, Version 10.1.0.106:    1
```

- 抽出したサンプル（`/tmp/opencode/v927_kf/`）:

```text
file                                                       extracted  blocks  magic/version                 userVer/uv2  seq name
meshes\characters\_male\idle.kf                              25817 B      84    Gamebryo ... 20.0.0.4 (0x14000004) 11/11  Idle
meshes\characters\_male\bowattack.kf                         72722 B     131    20.0.0.4                       11/11  AttackBow
meshes\characters\_male\handtohandattackleft.kf              20734 B     111    20.0.0.4                       11/11  AttackLeft
meshes\characters\_male\sneakidle.kf                         30174 B     145    20.0.0.4                       11/11  Idle
meshes\characters\_male\swimidle.kf                          28423 B     120    20.0.0.4                       11/11  Idle
meshes\characters\_male\specialanims\forward_sheogorathwithcane.kf 21999 B  97    20.0.0.4                       11/11  Forward_SheogorathWith_Cane
meshes\characters\_male\specialanims\turnleft_sheogorathwithcane.kf 25048 B 106   20.0.0.4                       11/11  TurnLeft
meshes\creatures\dog\specialanims\forward_wolf.kf             15967 B      58    20.0.0.4                       10/11  Forward
```

- `.kf` はテキストではなく **Gamebryo NIF バイナリ 20.0.0.4**。ヘッダは magic 行 → `u32 version` → `u8 endian(=1)` → `u32 user_version` → `u32 num_blocks` → `u32 BS version (user_version2)` → 3 本の BzString → `u16 num_block_types` → 型名文字列 → `num_blocks` 個の `u16` block type index → `u32 num_groups` → block 0。[確定(命令)]（`nif-core/src/header.rs` のレイアウトと実測バイト列一致。idle.kf: `04 00 00 14` = 0x14000004, endian=1, uv=11, num_blocks=84, uv2=11, nbt=10, block0 offset 0x1ce）
- 代表ブロック型列（idle.kf）: `NiControllerSequence, NiTransformInterpolator, NiStringPalette, NiBSplineCompTransformInterpolator, NiBSplineData, NiBSplineBasisData, NiTransformData, NiFloatInterpolator, NiFloatData, NiTextKeyExtraData`。[部分確定]
- 10.2.0.0 / 10.1.0.106 の 9 件: deer/idleanims 4, dog/idleanims 1, boxtest 1, endgame 2, sheep/idleanims 1。[部分確定]

#### KF の本体構造（時間・回転・移動の組）[確定(命令)]（実測は [部分確定]）

- Block 0 `NiControllerSequence`:
  - `Name`（SizedString: u32 長 + bytes）、`Num Controlled Blocks` u32、`Array Grow By` u32、
  - `ControlledBlock[N]` 各 **33 B**: `Interpolator index` u32 / `Controller index` i32 / `Priority` u8 / `StringPalette index` u32 / 5×u32 offsets（Node Name, Property Type, Controller Type, Controller ID, Interpolator ID）
  - `Weight` f32 / `Text Keys` block index u32 / `Cycle Type` u32 / `Frequency` f32 / `Start Time` f32 / `Stop Time` f32 / `Manager` ref i32 / `Accum Root Name` string / `String Palette` ref u32
  - 実測 idle.kf: ncb=75, grow=1, weight=1.0, cycle=0, freq=1.0, start=0.0, stop=6.0000005, manager=-1, root=`Bip01`, textkey block=83, palette block=2、先頭 cb: interp=1, ctrl=-1, prio=20, pal=2, offsets `[0, -1, 6, -1, -1]`。[部分確定]
  - `NiTextKeyExtraData`: `name` string + `count` u32 + `(time f32, value string)` 配列。idle.kf は `[(0.0,"start"),(6.0000005,"end")]`、bowattack.kf は `start, Sound: WPNBowDraw, Attach, Hold, Release, Sound: bowShoot, end`、handtohandattackleft.kf は `start, Hit, a:R, end`。[部分確定]
- 時間・回転・移動の組は **interpolator → data block** 側にある:
  - `NiTransformInterpolator`: 32B の初期 TRS（translation vec3 / rotation quat / scale float）+ `Data` ref u32。`Data=-1` なら静的ポーズ（idle.kf は 50 個中 48 個が `-1`）。[確定(命令)]（decompiled/walk.rs の `NiTransformInterpolator` = skip(32)+skip(4)）
  - `NiTransformData` / `NiKeyframeData`: `Num Rotation Keys` u32 → 非0なら `Rotation Type` u32 → QuatKey（time f32 + quat x,y,z,w = 20B、type3 は TBC 12B 追加、type4 は QuatKey 無しで XYZ Euler 3 KeyGroup）→ Translations KeyGroup（time f32 + xyz f32、interp 0/1/2/3）→ Scales KeyGroup（time f32 + float）。[確定(命令)]
    - 実測 idle.kf: NiTransformData は 2 個。`#35: rot_keys=3, rot_type=1, trans_keys=0, scale_keys=0`、`#82: rot_keys=124, rot_type=1, trans_keys=181, trans_interp=1, scale_keys=0`。[部分確定]
    - 実測 bowattack.kf: NiTransformData 50 個、rot_keys 34..60、trans_keys 0/7/18/30/34/38/60、scale_keys 0。handtohandattackleft.kf: rot_keys 0/2/9/21、trans_keys 0/16/21。[部分確定]
  - `NiBSplineCompTransformInterpolator`: `Start Time, Stop Time, Spline Data ref, Basis Data ref, Transform 32B, 3 handles, 6 offset/half-range floats`。idle.kf は 23 個が block #4 の `NiBSplineData`（`nfloat=0, ncompact=6174`）と basis #5(nctrl=128)/#7(nctrl=37) を共有。[部分確定]
  - `NiFloatInterpolator`（value f32 + Data ref）: idle.kf に 2 個。cb#53/54 は target `Bow:0`、controller type `NiGeomMorpherController`、interpolator id `Base`/`BowMorph`、#54 が `NiFloatData`（nkeys=2, interp=2）を参照。idle.kf の 75 cb = 73 骨格 transform track + 2 morph float track。[部分確定]
  - `NiStringPalette`: u32 len + NUL 区切り文字列ブロブ + u32 declared_len（idle.kf: len=1151, declared=1151、79 文字列）。[確定(命令)]

### 3. グループ番号表（静的テーブル、レコード内でも GMST でもない）[確定(命令)]

- `Oblivion.exe` PE VA **0xB102E0** から **43 件 × stride 0x24 (36B)** のレコード表。各レコードは `+0x00 = char* name`、以降 8 個の int フィールド（`+0x04..+0x20`）。終端は 0xB102E0 + 43*0x24 = 0xB108EC（ここから別の sequence group / text key 文字列ポインタ表が続く）。[確定(命令)]（PE バイト実読、decompiled.c 211527 の `(&PTR_DAT_00b102e0)[idx*9]`、objdump 0x4722c5 `lea eax,[eax+eax*8]; mov ecx,[eax*4+0xb102e0]`）
- **グループ ID 0..42 の名前表**（`0xB102E0`）:

```text
0 Idle                 1 DynamicIdle          2 SpecialIdle
3 Forward              4 Backward             5 Left
6 Right                7 FastForward          8 FastBackward
9 FastLeft             10 FastRight           11 DodgeForward
12 DodgeBack           13 DodgeLeft           14 DodgeRight
15 TurnLeft            16 TurnRight           17 Equip
18 Unequip             19 AttackBow           20 AttackLeft
21 AttackRight         22 AttackPower         23 AttackForwardPower
24 AttackBackPower     25 AttackLeftPower     26 AttackRightPower
27 BlockIdle           28 BlockHit            29 BlockAttack
30 Recoil              31 Stagger             32 Death
33 TorchIdle           34 CastSelf            35 CastTouch
36 CastTarget          37 CastSelfAlt         38 CastTouchAlt
39 CastTargetAlt       40 JumpStart           41 JumpLoop
42 JumpLand
```

- 生フィールド（`+4..+0x20`、43 件）は実測で例: Idle `(0,0,1,0,1,-1,0,0)`、SpecialIdle `(0,4,0,0,1,-1,0,0)`、Equip `(0,3,2,0,1,2,-1,0)`、AttackLeft `(1,3,4,0,1,2,3,-1)`、AttackBow `(0,3,7,0,1,2,3,4)`、Death `(1,5,0,0,1,-1,0,0)`。`+0x0C` は `0x51AC80`（4/5/6/7 で true）と `0x51ACC0`（==5 で true）が参照し、`+0x08 == 1` は `0x5EFFD0`（line 356576）と KF note 検証が参照する。他のフィールド意味は未確定。[部分確定]
- **20 エントリの補助名表 `0xB10290`**（4B ポインタ×20）:

```text
idx 0..9 : Left Foot, Right Foot, Left Back Foot, Right Back Foot, Idle, Aware, Attack, Hit, Death, Weapon
idx 10..13: "", Sneak, Swim, Fly                  （基数 0xB102B8、getter 0x51AC50 の 0..3 に対応）
idx 14..19: "", HandToHand, OneHand, TwoHand, Staff, Bow（基数 0xB102C8、getter 0x51AC60 の 0..5 に対応）
```

- **TESAnimGroup オブジェクトの packed word (`+0x08` u16)** [確定(命令)]:
  - `0x51AC70`: `byte[obj+8]` = グループ ID（0..42、上記 43 表の添字）
  - `0x51AC60`: `(word[obj+8] >> 8) & 0xF` = weapon type（0..5 → 0xB102C8）
  - `0x51AC50`: `word[obj+8] >> 12` = movement/state type（0..3 → 0xB102B8）
  - setter/ctor: `FUN_0051AA10 @ 0x51aa10` が `*(short*)(obj+8) = arg`（line 210837）、`FUN_0051AB30 @ 0x51ab30` が vtable `0xA529CC` を貼り `FUN_0051AA10(param_2)` を呼ぶ。
  - KF ロード時 `FUN_0051B490 @ 0x51b490`（decompiled.c:211558）が `FUN_0051AB30((state*0x10 + weapon)*0x100 + groupID)` を構築。`groupID` は KF sequence 名（`*(char**)(seq+8)`）を 43 表名と `__stricmp` 照合して決定（line 211527）。`SpecialIdle` のみ `FUN_0051AB30(2)`（line 211552）。`state` は KF ファイル名の Sneak/Swim/Fly 接頭辞（0xB102B8[1..3]）、`weapon` は HandToHand/OneHand/TwoHand/Staff/Bow 接頭辞（0xB102C8[1..5]）を `0x51b770`/`0x51b792` で抽出。[確定(命令)]
- **IDLE レコードの `ANAM` 1B** は上記 packed word ではなく IDLE 固有の 1 バイトフィールドで、IDLE オブジェクト `+0x38` に格納される（`FUN_00520970 @ 0x520970` line 215436 `FUN_00450c20(param_1+0xe,1)` = offset 0x38）。[確定(命令)]
  - コンストラクタ `FUN_005201e0 @ 0x5201e0`（line 214768）と `FUN_00520290`（line 214868）が既定値 **4** を書く。
  - `FUN_00520200 @ 0x520200` は `byte[+0x38] & 0x7f`、`FUN_00520210 @ 0x520210` は `byte[+0x38] >> 7` を返す。`FUN_00520220 @ 0x520220` はモデルパス末尾が `.kf`（文字列 0xA3CB20）かを返す。
  - IDLE 選択 `FUN_005206b0 @ 0x5206b0` は条件 `FUN_0056a950(param_2,param_3)` と `(byte & 0x80)!=0 || モデルが .kf` で候補を返し、`+0x3c` の子チェーンを再帰。`FUN_00521450 @ 0x521450` は末尾で「bit7 が立っていて .kf でない IDLE」を棄却（line 216045-216047）。
  - 実測 ESM `IDLE` 650 件の ANAM（byte）:

```text
byte 0x04 (low7=4, bit7=0): 460
byte 0x05 (low7=5, bit7=0): 155
byte 0x84 (low7=4, bit7=1):  20
byte 0x00:                    7
byte 0x06:                    3
byte 0x03:                    3
byte 0x83 (low7=3, bit7=1):   1  (0x000C56CF MQ13BattleSpeechIdle)
byte 0x85 (low7=5, bit7=1):   1  (0x0007B7EE SwimDeer)
```

  - `FUN_00475300 @ 0x475300` は IDLE の low7（`0x520200` の戻り）を pending idle 要求の `+0x0C` に渡し、既存要求の `+0xC` が 5→0, 6→3 に読み替えられる（objdump 0x47533a-0x475344）。low7 の 0..6 が 43 表のどれに当たるかを直接 index するコードは IDLE getter 側に無く、意味付けの一部は未確認。[部分確定]

### 4. グループ選択の主体と消費関数 [確定(命令)]（一部 [部分確定]）

- **グループ ID の生成は KF ロード期**の `FUN_0051B490`（`FUN_00436DA0 @ 0x436da0` から呼ばれ、decompiled.c:41389）で、KF の sequence 名 + ファイル名接尾辞（state/weapon）から packed word を作る。ランタイムは「既にロードされたグループ ID」を読んで現在状態に応じて分岐する。[確定(命令)]
- **グループ ID を読む実行時消費者**（`call 0x51ac70` は全 29 箇所、うち実行時判断 13 箇所）:

```text
関数(VA)        コールサイト        Reads/checks
FUN_005ec180    0x5ec1ad           group-0x28 < 3（JumpStart/Loop/Land）→ 1。
  0x5ec180                         他に FUN_0088d370()==2 でも 1。
FUN_005effd0    0x5f0020, 0x5f0035  actor vt+0x2d0 が 3/5/6 のとき: group==0x1d(BlockAttack)
                                  または 43表 +0x08==1 または param_2==6 で分岐。
FUN_005f43e0    0x5f4409           group ∈ {0x14,0x15,0x16,0x22..0x27}
                                  (AttackLeft/Right/Power, CastSelf..CastTargetAlt) で switch。
FUN_005fcab0    0x5fcc15, 0x5fd7c9, group==0x29/0x2a/0x28（JumpLoop/Land/Start）、
                0x5fd896, 0x5fd990, 43表 +0x08==1 / +0x0C 参照、FUN_0088d370() 0/1/2、
                0x5fd9af, 0x5fd9bc, 武器/装備の参照を交えた巨大状態機械。
                0x5fe239
FUN_00634d10    0x634d4b           actor vt+0x2d0 が 2/4/5 かつ [this+0x17c]!=0 のとき
                                  group-0x22 < 6（CastSelf..CastTargetAlt）を判定。
FUN_0063cfb0    0x63d054           group==0x20(Death) かつ [this+0x17c]!=0 のとき
                                  時刻差（0x4040xxx の回転/時計比較）で死亡処理。
```

- これらの分岐は **AI / 戦闘状態（攻撃・詠唱・ブロック・ジャンプ・死亡）と actor 状態フラグ**が主体で、移動速度の数値そのものを比較する単一関数は `0x51ac70` 呼出 29 箇所の範囲では見つからなかった。移動系は group 3..10（Forward/Backward/Left/Right/FastForward..FastRight）と state bits（Sneak/Swim/Fly）に分けて保持され、速度差は別グループとして KF ファイル名に固定されている。[部分確定]
- **再生 API 側の選択**: `FUN_005107a0 @ 0x5107a0`（"PlayGroup Error: No 3d or controllers found..." / "Sequence '%s' not found..." 文字列、decompiled.c:204446-204551）は group ID を 43 表の名前（`(&PTR_DAT_00b102e0)[group*9]`）に変換し、`FUN_004715a0(name)`（文字列→シーケンスのマップ検索、`FUN_0055e000` 経由、0x4715a0）で見つかった sequence を再生/停止する。既存の同名シーケンスを `FUN_006C9CB0` で止めてから起動する。[確定(命令)]
- 名前直接指定の特殊 idle: `FUN_004715a0("SpecialIdle_Cast")` / `SpecialIdle_HitEffect` / `SpecialIdle_AreaEffect` / `SpecialIdle_Projectile` / `Unequip` 等が AI/魔法/装備処理から参照される（decompiled.c:462646, 468142, 171788-171789, 178833-178834 等）。[確定(命令)]

### 5. ブレンドと優先度 [確定(命令)]

- **更新経路**: `FUN_006C4200 @ 0x6c4200`（manager Update、Active bit3 が立っているとき `+0x4c`/`+0x54` の sequence 配列を `FUN_006CA950` へ渡し、`+0x44==0` の sequence を末尾スワップで除去、decompiled.c:493925）→ `FUN_006CA950 @ 0x6ca950`（sequence 状態機械 `+0x44`: 1=active, 2/3=線形フェード, 4=残時間減衰, 5=フェードイン, 6=サイクル同期。`+0x4c`/`+0x50` の開始・終了時刻から `local_4`/`local_8` ramp を計算）→ `FUN_006C6DC0 @ 0x6c6dc0`（`m_fWeight(+0x1C) * local_4` を target interpolator の blend unit の weight `+4`、ease/phase を `+0x10`/`+0x14` に書き込み、キャッシュを `-FLT_MAX`・再計算フラグ bit2 を立てる、decompiled.c:496636）。[確定(命令)]
- **レジスタ/解除**: `FUN_006CC5C0 @ 0x6cc5c0`（空き unit 探索 → interp/weight/priority/ease 格納、`m_ucInterpCount(+0xE)++`、min/max priority 更新、満杯時 vcall `+0xA4` で拡張 or `0xFF`）、`FUN_006CC6E0 @ 0x6cc6e0`（unit クリア・残 unit から min/max 再計算・interpcount==1 で singleIdx 再設定）、`FUN_006CC3A0 @ 0x6cc3a0`（interpcount==1 → `FUN_006CBDF0` 単体、2 以上 → `FUN_006CD0F0` 正規化 + `FUN_006CBEE0` multi 合成）。[確定(命令)]
- **NiBlendInterpolator レイアウト**: flags `+0x0C`（bit0 ManagerControlled / bit1 OnlyUseHighestWeight / bit2 再計算要求）、`+0x0D` array size、`+0x0E` interp count、`+0x0F` single idx、`+0x10` max priority？（実装上は数値の大きい優先度側）、`+0x11` min priority、`+0x14` units（stride 0x18: +0 interp, +4 weight, +8 normalized weight, +0xC priority byte, +0x10 easeSpinner, +0x14 phase）、`+0x18` single interp、`+0x1C` weight threshold、`+0x20` total weight、`+0x24/28/2C` cache。[確定(命令)]（decompiled.c:501610-501755 と v187/v190 のテキストセーブ名から。フィールド名の一部は前回成果物の名前付けを踏襲）
- **正規化重み `FUN_006CD0F0 @ 0x6cd0f0`**（decompiled.c:501610-501755 実読）[確定(命令)]:
  - `flags & 4` が立っていなければ即 return。clear bit2。
  - interpcount==1 → `unit[singleIdx].normalized = 1.0f`、終了。
  - interpcount==2 → `FUN_006CC900` 2 体高速経路。
  - multi（>=3）:
    - cache `+0x24` が `-FLT_MAX` なら再集計。各 unit で `w = unit.weight(+4) * unit.easeSpinner(+0x10)`。
    - priority == `+0x10` の群: `sumHigh(+0x24) += w`、最大 ease を `+0x2C` に記録、個数 `iVar7`。
    - priority == `+0x11` の群: `sumLow(+0x28) += w`。
    - **`if (iVar7 > 1 && sumHigh != 0) sumLow = 0;`**（高優先度群が 2 体以上あり高優先度側の重みが非ゼロなら低優先度群を抑制）
    - `denom = sumHigh * maxEase + (1 - maxEase) * sumLow`、`recip = denom <= 0 ? 0 : 1/denom`。
    - 高優先度 unit: `normalized(+8) = weight * maxEase * easeSpinner * recip`
    - 低優先度 unit（sumLow != 0 のとき）: `normalized = weight * (1 - maxEase) * easeSpinner * recip`
    - それ以外の priority: `normalized = 0`。
  - threshold `+0x1C > 0`: `normalized < threshold` を 0 にし、残りの合計が 1 でなければ `1/sum` を掛けて再正規化（合計<=0 なら全 0）。
  - `flags & 2`（OnlyUseHighestWeight）が立っていれば、最終的に最大 normalized の unit を 1 体だけ 1.0f にし、他の全 unit を 0.0f にする（decompiled.c:501734-501753）。
- **Transform 合成**: `FUN_006CBEE0 @ 0x6cbee0` は各 unit の time で vcall `interp+0x4C` を呼び、スカラは weighted sum、クォータニオンは成分加重和＋内積が閾値 `0xA2FAAA8` 未満なら `FUN_00714CC0` で半球反転、失敗 unit は減算分母補正。`FUN_006CCBC0` は target へ per-unit `vcall +0x38` で適用。シェーダではなく CPU 側 Gamebryo NiBlend 系実装。[確定(命令)]（v190 §11-2 の再確認）
- KF ControlledBlock の `Priority` byte は実測で idle.kf 全 75 件 = 20、bowattack.kf = 25(20)/55(56)/95(1)、sneakidle.kf = 28(21)/20(53)/55(1)、forward_sheogorathwithcane.kf = 39(56)、forward_wolf.kf = 30(49)/255(1)。この byte と runtime blend unit priority の対応関数は本レーンでは未追跡。[部分確定]

### 6. 骨格ノード名とアニメーション対象ノードの対応 [確定(命令)]（実測 [部分確定]）

- KF の各 ControlledBlock は `StringPalette` のオフセットで **ターゲットノード名**（`Node Name` offset）、`Controller Type`（例: `NiTransformController`）、`Controller ID`、`Interpolator ID` を持つ。`NiControllerSequence::StoreTargets @ 0x6c9590` がターゲット名を骨格（NiNode 名）に照合し、失敗時は `"NiControllerSequence::StoreTargets '%s'failed to resolve dependencies..."` / `"...failed to find target..."` を出す（decompiled.c:498610-498833）。[確定(命令)]
- 名前照合は完全一致の文字列（例: KF palette の `Bip01`, `Bip01 Pelvis`, ..., `Bip01 NonAccum`、`Bow:0` などの morph 名）。`NiTextKeyExtraData` の `start`/`end`/`Hit` 等は時間イベントで、骨格ノード名ではない。[部分確定]
- 抽出した `skeleton.nif`（BSA `meshes\characters\_male\skeleton.nif`, 28,856 B, 20.0.0.4, 370 blocks）、`skeletonbeast.nif`（34,404 B, 20.0.0.4, 426 blocks）、`skeletonsesheogorath.nif`（28,956 B, 20.0.0.5, 370 blocks）と KF palette の照合結果:

```text
idle.kf (75 cbs / 73 bone transform + 2 Bow morph float):
  palette 1151B / 79 strings（空文字含む）。ターゲット名 74 種（Bone 73 + Bow:0）
  sequence accum root = "Bip01"; "Bip01 NonAccum" target あり
  human skeleton.nif の Bip01* 63 名に対して、idle.kf の Bip01* 68 名のうち
    9 名（Bip01 TailRoot, Bip01 Tail01..Tail08）が skeleton.nif に無い
    同じ 9 名は skeletonbeast.nif（Bip01* 72 名）には存在（欠落 0）
bowattack.kf:
  75 bone targets。human に無いのは Tail 9 名 + ArrowBone, ArrowHelper01（11）
  beast に無いのは ArrowBone, ArrowHelper01（2）
forward_sheogorathwithcane.kf:
  palette Bip01* 55 名、human/sheo skeleton に欠落 0（Tail 無し）。sequence 名に _Cane 付き
```

- つまり **KF は骨格非依存の共通トラックを含み、ノード名一致で解決できるノードだけが駆動される**。人型骨格に無い Tail トラックや、弓用の ArrowBone/ArrowHelper01 は該当骨格では解決されない（StoreTargets の依存解決失敗/無視。実機ログの個別確認はしていない）。[部分確定]

## 陰性対照

### A. KFFZ あり NPC vs KFFZ 0 件 NPC（既定 idle の供給元）[部分確定]

- 対象 NPC（ESM 実測）:

```text
KFFZ あり: 0x00013640 SESheogorath / FULL "Sheogorath"
  MODL = Characters\_Male\skeletonSESheogorath.nif
  KFFZ = 94B: Forward_SheogorathWithCane.kf / TurnLeft_SheogorathWithCane.kf / TurnRight_SheogorathWithCane.kf
  NPC_ KFFZ 3 件のうち最大（3 ファイル）。他の 2 件 0x6371E SEJyggalagVoice, 0x56028 SE01GateVoice1 も同一 94B。
KFFZ 0 件: 0x000C47EC Maiqtheliar / FULL "M'aiq the Liar"
  MODL = Characters\_Male\SkeletonBeast.NIF
  KFFZ なし（サブレコード 23 種、KFFZ 0 回）
```

- 既定 idle の供給元は KFFZ ではなく、**モデルパス規約 + BSA 内 `Idle.KF` + ESM の IDLE フォーム**:
  1. `FUN_00668D00 @ 0x668d00`（decompiled.c:429542-429614）がモデルパスからディレクトリを取り、`Data\Meshes\<dir>\Idle.KF` と `\Death.KF` を組み立て、さらに 0xB102CC..0xB102DC の 5 武器名（HandToHand/OneHand/TwoHand/Staff/Bow）で `<weapon>Idle.KF` と `<weapon>TorchIdle.KF` を走査する。[確定(命令)]
  2. `FUN_004E3490 @ 0x4e3490`（decompiled.c:178580-178638）も同じく `s_Meshes_00a3ca70 = "Meshes"` と `\Idle.KF`（0xA370DC）/`\Death.KF`（0xA370D0）からパスを作り `FUN_00434850` / `FUN_00475D80` でロード。欠落時は `"Bad InitAnimation for NPC '%s' (%08X). Missing 'Idle' animation."` / Creature 版を出す。[確定(命令)]
  3. BSA 実測: `Oblivion - Meshes.bsa` に `meshes\characters\_male\idle.kf`（15,889B 格納、展開 25,817B、seq 名 `Idle`）が存在。Sheogorath も M'aiq も MODL は同じ `Characters\_Male\` ディレクトリなので、既定 `Idle.KF` は同じ BSA ファイルから供給される。[部分確定]
  4. ESM の IDLE 650 件は条件（CTDA 合計 1627）と親子/前後チェーンを持ち、ランタイムは `FUN_005206b0`/`FUN_00521450`/`FUN_00521450` 経由で条件を満たす IDLE フォームを選ぶ。IDLE MODL は 559 件が `.kf` で、558/559 の basename が BSA に存在（欠落 1: 0x00035668 MinotaurYieldDefault `Creatures\Minotaur\IdleAnims\TwoHandYield.kf`）。ANAM 既定値 4 は 460 件。[部分確定]
  5. KFFZ の追加分は `FUN_00476080 @ 0x476080`（decompiled.c:94095-94125）が `"%s\\%s\\%s"` に `"SpecialAnims"` を挟んで `SpecialAnims\<name>` をロードし、失敗時 `"Failed to load animation file '%s'."` を出す。Sheogorath の 3 ファイルは BSA の `meshes\characters\_male\specialanims\forward_sheogorathwithcane.kf` / `turnleft_...` / `turnright_...`（DLCShiveringIsles - Meshes.bsa）に実在し、seq 名はそれぞれ `Forward_SheogorathWith_Cane` / `TurnLeft` / `TurnRight`。[確定(命令)] + [部分確定]
- 対比の結論: M'aiq（KFFZ 0）の既定 idle は `Characters\_Male\Idle.KF` + IDLE フォーム/条件の供給。Sheogorath（KFFZ 3）も既定 idle は同じ経路で、KFFZ は `SpecialAnims` の 3 ファイル（前進・左旋回・右旋回の個別上書き）を足すだけ。[部分確定]

### B. CREA でも同じグループ番号は同じ意味か [部分確定]

- CREA 914 件中 114 件が KFFZ を持つ（12.47%）。879 ファイル名、重複 payload 25 種。代表: `0x0009661A SEUncleLeo` MODL `Creatures\Zombie\Skeleton.NIF`、KFFZ 305B（`HandToHandAttackLeft.kf`, `HandToHandAttackLeftPower.kf`, `Walk03LeanBack.kf` 等 12 本）。[部分確定]
- CREA 側ローダ `FUN_0051DD00 @ 0x51dd00` の KFFZ 分岐（decompiled.c:213076-213082、objdump 0x51e10c `cmp eax,0x5a46464b`）は NPC 側 `FUN_00527E40 @ 0x527e40`（decompiled.c:220164-220165、objdump 0x5284ac）と同じ `FUN_004688D0(record+0x94, subrec)` を呼ぶ。同じ NUL 区切りリスト形式。[確定(命令)]
- グループ番号の意味は **アクター種別に依存しない静止テーブル 0xB102E0** と TESAnimGroup オブジェクト（vtable 0xA529CC、+8 packed word）で決まり、CREA/NPC で別テーブルは存在しない。CREA 側の KF `HandToHandAttackLeft.kf` は seq 名 `AttackLeft` → 43 表 index 20（NPC の `Sh` 用 KF と同じ `AttackLeft`）に対応する。[確定(命令)]（表・KF 抽出で確認）
- CREA 用 IDLE フォーム（例: `0x0007B7ED Swim` ANAM=0x84, MODL `Creatures\Bear\IdleAnims`、`0x0006E2D4 SwimIdle` ANAM=0x84、`0x0002AD2B CreaturesDaedrothIdleAnimsSearch` ANAM=0x06、`0x0007B7EE SwimDeer` ANAM=0x85）も同じ IDLE ローダ `FUN_00520970`・同じ ANAM バイト規約（low7/bit7）を使う。全 IDLE 中 236 件が `Creatures` パスの MODL を持つ。[部分確定]
- 結論: **CREA も同じグループ番号・同じ packed word・同じ 43 表・同じ IDLE ANAM 規約を使う**。ただし KFFZ のファイル名だけがクリーチャー個別の上書き（例: `forward_wolf.kf` は Dog 用、`HandToHandAttackRight_LeftArm.kf` 等の部位欠損用）になる。[部分確定]

## 判定

- 条件1（KFF の実タグ・構造）：`KFFZ` が実タグ。NPC_ 3 件 / CREA 114 件、NUL 区切り `.kf` 名リストで、時間・回転・移動の triple は持たない。triple は KF 内 `NiTransformInterpolator → NiTransformData`（または `NiBSplineCompTransformInterpolator → NiBSplineData`）にある。PASS（[確定(命令)] + [部分確定]）。
- 条件1b（BSA `.kf` のヘッダ・版）：2457 本を走査、2448 本が `Gamebryo File Format, Version 20.0.0.4`（8 本 10.2.0.0、1 本 10.1.0.106）。サンプル抽出・ブロック走査で sequence 名・version 0x14000004・endian=1・uv=11 を確認。PASS（[部分確定]）。
- 条件2（グループ番号表の特定）：0xB102E0 の 43 件×0x24 表（0..42 の全名称を列挙）、補助 20 名表 0xB10290、packed word getter 0x51AC70/60/50、IDLE ANAM getter 0x520200/210/0x520970 を特定。PASS（[確定(命令)]）。IDLE ANAM low7 の名称対応の一部は未確認。
- 条件3（選択主体と消費関数）：実行時 13 サイト/6 関数の group ID 消費と、KF ロード時の group ID 生成（FUN_0051B490）/再生 API（FUN_005107A0）を特定。選択主体は AI/戦闘/actor 状態機械で、速度→Forward/FastForward の直接比較関数は未確認。部分 PASS（[確定(命令)] + [部分確定]）。
- 条件4（ブレンド・優先度）：0x6CA950 状態機械 → 0x6C6DC0 → 0x6CD0F0 正規化式・priority 抑制・threshold・OnlyUseHighestWeight・0x6CBDF0/0x6CBEE0 経路を実読。PASS（[確定(命令)]）。
- 条件5（骨格ノード対応）：palette の Node Name offset → StoreTargets の名前照合。human/beast/sheo skeleton と実測照合し、Tail/Arrow の未解決を確認。PASS（[確定(命令)] + [部分確定]）。
- 陰性対照A（KFFZ あり vs 0、既定 idle 供給元）：SESheogorath（KFFZ 3）と M'aiq（KFFZ 0）を対比。既定 idle は `Idle.KF` パス規約 + IDLE フォーム/条件で供給、KFFZ は `SpecialAnims` 上書き。PASS（[部分確定]）。
- 陰性対照B（CREA 同一グループ意味）：CREA 114 KFFZ、同じローダ 0x4688d0、同じ 43 表・packed word・IDLE ANAM。CREA 用 IDLE 236 件確認。PASS（[部分確定]）。

## 未確認

- IDLE `ANAM` low7（0..6）が 20 名補助表のどの意味名に当たるかを直接 index するコードは確認できなかった（`0x520200` の戻りは pending idle 要求 `+0x0C` に渡され、`0x47533a-0x475344` で 5→0, 6→3 の読み替えのみ確認）。CREA 側の Swim IDLE が 0x84 なのに SwimDeer が 0x85（low7=5）となる理由も未確定。
- 移動速度の数値から Forward(3) / FastForward(7) を選ぶ関数（速度比較または velocity 使用箇所）は、`0x51AC70` 呼出 29 箇所と `PlayGroup` 経路の範囲では見つからなかった。GMST `fMoveCharWalkMin`/`fMoveCharWalkMax` は ESM に存在（4B float）だが、本レーンで exe の読手を追っていない。
- KF ControlledBlock の `Priority` byte（実測 20/25/30/39/55/95/255 等）が runtime blend unit の priority (`m_cPriority`) にどう写るかは未追跡。
- KF 9 本（10.2.0.0 / 10.1.0.106）の内部構造はヘッダ行のみ確認し、20.0.0.4 用 parser での完全走査は未実施。また 2457 本中 2155 本だけ Python walker が全ブロック解析成功（残り 302 本は NiBoolInterpolator 等の未実装ブロック型で停止、ヘッダは読めている）。
- 実機（端末/adb）での KF 再生・StoreTargets 失敗ログ・ブレンド重みの実測は禁止事項のため未実施。

## 次

- 実行時 group 選択の残り: actor 移動アニメーション更新関数（速度→group 3..10 / 0x51AC70 呼出以外の選択経路）と KF ControlledBlock Priority → blend unit priority の写像を追う。
- IDLE ANAM low7 の 20 名表との対応、および bit7 の実運用（0x84 のディレクトリ MODL が 0x521450 で棄却されない理由）を IDLE 条件/親子チェーン経路で追う。
- 必要なら 10.2.0.0 / 10.1.0.106 の 9 本を個別にヘッダ/ブロック解析。

## 停止条件

**非該当。** グループ番号表（0xB102E0 43 件 + 0xB10290 20 件）、消費関数（0x51AC70 他 13 実行時サイト、0x51B490、0x5107A0）、ブレンド規則（0x6CA950/0x6C6DC0/0x6CD0F0）、骨格対応（StoreTargets 0x6C9590 + 実測）、陰性対照 2 件まで到達した。探索範囲: `/mnt/d/re/Oblivion.esm` 全走査（NPC_/CREA/IDLE/ANIO/GMST）、`Oblivion.exe` PE VA 0xA370C0-0xA3CB60・0xB06000-0xB108EC、`objdump_text.txt` 0x40A200-0x4753E7 / 0x4E3490-0x4E3F06 / 0x51A120-0x51BE64 / 0x5201E0-0x5216A0 / 0x5EC180-0x5FEAxx / 0x634D10-0x63D054 / 0x668D00-0x669690 / 0x6C4200-0x6CD0F0、BSA `Oblivion - Meshes.bsa` と `DLCShiveringIsles - Meshes.bsa` の .kf 抽出・メタデータ。
