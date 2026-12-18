id: v928
title: v928 — FaceGen 構造（NPC_ FGGS/FGGA/FGTS/FNAM・EGM/EGT/TRI・EXE 消費経路）（Lane R）
claim: 停止条件: BSA に EGM/EGT/TRI のいずれかが無い場合。**3 形式とも BSA に存在したため停止条件は非該当**（§判定）。
status: confirmed
kind: 確定
targets: 0x108, 0x168, 0x5c93f0, 0x1e0, 0x358E, 0x52829c, 0x5283e1, 0x5B54, 0x5C6390, 0x5C9AB0, 0x5c9ba0, 0x2fc
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x223C7, status: hypothesis, text: "4. beast 種族（Khajiit `0x223C7` / Argonian `0x23FE9`）と人間種族（Imperial `0x907` 等）でスライダ本数・対象が違うかを対比する。"}
  - {target: 0x40000, status: hypothesis, text: "走査方法: ESM の GRUP を再帰走査（レコードヘッダ 20 B、GRUP 20 B）。フラグ bit `0x40000` のレコードは先頭 4 B の非圧縮サイズ + zlib で展開。NPC_ 2482 件・全レコード 1,167,017 件を走査した（`/tmp/opencode/v928_esm2.py`、全サブレコード走査は最終スキャン）。"}
  - {target: 0x0002FB2B, status: hypothesis, text: "AdamusPhillida  0x0002FB2B  Imperial   0x00000907  13710=0x358E 0x00C0C0C0  200/120/200 B"}
  - {target: 0x000389B8, status: hypothesis, text: "Abhuki          0x000389B8  Khajiit    0x000223C7  23380=0x5B54 0x0019324B  200/120/200 B"}
  - {target: 0x0003563B, status: hypothesis, text: "Amusei          0x0003563B  Argonian   0x00023FE9  15580=0x3CDC 0x0019324B  200/120/200 B"}
  - {target: 0x0001FC54, status: hypothesis, text: "Agarmir         0x0001FC54  Nord       0x000224FD  13438=0x347E 0x0041727A  200/120/200 B"}
  - {target: 0x0002950A, status: hypothesis, text: "AdrienneBerene  0x0002950A  Breton     0x000224FC  32581=0x7F45 0x0036495C  200/120/200 B"}
  - {target: 00527e40, status: hypothesis, text: "- メモリ配置（`FUN_00527e40`、0x527E40。TESNPC サブレコードローダ）:"}
  - {target: 0x108, status: refuted, text: "- FGGS → `NPC+0x108`（index 11 × 24 B）。比較 `0x5282dc`、分岐 `0x52838a`/`0x5283da`、サイズ計算 `0x5283f7 shr eax,2`、データコピー `0x52843d..0x52847d`。"}
  - {target: 0x120, status: confirmed, text: "- FGGA → `NPC+0x120`（index 12 × 24 B）。比較 `0x527f1e`、`ecx=0, edx=1` で `0x5283e1`。"}
  - {target: 0x138, status: confirmed, text: "- FGTS → `NPC+0x138`（index 13 × 24 B）。比較 `0x52839f` → `0x5283da ecx=1, edx=0` → `0x5283e1`。"}
  - {target: 0x1e0, status: confirmed, text: "- FNAM → `NPC+0x1e0`（2 B）。`0x52829c cmp [ebx+0x254],2`（payload 長 >=2）→ `0x5282a9 lea ecx,[esi+0x1e0]` → `0x4510f0`（2 B 読取）。"}
  - {target: 0x528480, status: confirmed, text: "- 3 配列を読み終えた直後 `0x528480 lea eax,[esi+0x168]; push eax; 0x528487 lea ecx,[esi+0x108]; push ecx; call 0x5528f0` で `NPC+0x108` の 4 コンテナを `NPC+0x168` へ複製する。"}
  - {target: 00552880, status: hypothesis, text: "- ローダは「可変長（サブレコード長/4）」で読む。ただし実データは全 2482 件が固定長で、後段の係数ブロック初期化 `FUN_00552880`（0x552880）が **50 / 30 / 50 / 0**（`0x32` / `0x1e` / `0x32` / `0`）をハードコードしており、実質固定（50/30/50 要素）である。要素数は ESM のサブレコード長、EGM/EGT ヘッダ、`si.ctl` ヘッダの 50/30/50/0 の三か所で一致している。 [確定(命令)]"}
  - {target: 0x2fc, status: hypothesis, text: "- FNAM の 2 B は LE u16 として読まれる。RACE 側の SNAM（RACE+0x2fc、RACE ローダ `FUN_0052d800` の SNAM 分岐 `0x52da69..0x52da7f`、v925）と同じ型で、**NPC_ の 2482 件中 2103 件が所属 RACE の SNAM 値と一致**（Khajiit 95/95、Argonian 108/111、Imperial 772/812 など）。残り 379 件は RACE 既定と異なる値（例: Breton `32581=0x7F45` 161 件、Nord `13438=0x347E` 62 件、Imperial `0` 30 件、`255` 9 件）。 [確定(命令)]（意味は §未確認）"}
  - {target: 0x787, status: hypothesis, text: "抽出した実ファイル（`/tmp/opencode/v928_bsa/`。BSA エントリは flags `0x787` で compressed、zlib 展開後のサイズを表示）:"}
  - {target: 00559330, status: hypothesis, text: "- 末尾の `K` 頂点は stat morph（Blink/Look/Squint）用の追加頂点で、`Ms` の VtxIdxList が指す（`FUN_00559330` が TRI 読込時に `V` を `FUN_00556800` と比較し、差分 `K` を `model+0x18` に保存、`0x559...` のループで stat 頂点をコピー）。 [確定(命令)]"}
  - {target: 00558840, status: hypothesis, text: "消費関数          FUN_00558840 (0x558840)     FUN_00557e60 (0x557e60)       FUN_00559330 (0x559330) でロード"}
  - {target: 00527e40, status: hypothesis, text: "- **NPC_ サブレコードローダ `FUN_00527e40`（0x527E40）** が FGGS/FGGA/FGTS/FNAM を読む。"}
  - {target: 0x527f1e, status: hypothesis, text: "- FGGA: `0x527f1e cmp eax,0x41474746` → `0x527f29 xor ecx,ecx; 0x527f2b mov edx,1; jmp 0x5283e1` → index `= edx + ecx*2 + 0xb = 12` → `NPC+0x120`。"}
  - {target: 0x5282dc, status: hypothesis, text: "- FGGS: `0x5282dc cmp eax,0x53474746` → `0x52838a xor ecx,ecx; jmp 0x5283df`（`edx=0`）→ index `= 11` → `NPC+0x108`。"}
  - {target: 0x52839f, status: hypothesis, text: "- FGTS: `0x52839f cmp eax,0x53544746` → `0x5283da mov ecx,1` → index `= 13` → `NPC+0x138`。"}
  - {target: 0x5283e1, status: hypothesis, text: "- 共通処理 `0x5283e1..0x528498`: `eax = [ebx+0x254]`（サブレコード長）、`eax >>= 2`（要素数）、`FUN_00527160(count, 0)` でスカラ/ベック確保、`FUN_00450c20` で生バイト読込、`0x52843d..0x52847d` で 4 B ずつ f32 として vector にコピー。最後に `0x528480..0x52848e` で `FUN_005528f0(NPC+0x108, NPC+0x168)` を呼び 4 本の vector を複製。"}
  - {target: 0x52829c, status: hypothesis, text: "- **FNAM: `0x52829c cmp [ebx+0x254],2; jb ...; 0x5282a9 lea ecx,[esi+0x1e0]; push ecx; call 0x4510f0`**（`0x4510f0` は `0x450c20(ptr,2)` の 2 B リード）。"}
  - {target: 0x52590f, status: hypothesis, text: "- 保存側の対称処理（参考）: `0x52590f` から FGGS/FGGA/FGTS/FNAM を順に書く（`0x525a49 movzx eax,WORD PTR [esi+0x1e0]` → `push 0x4d414e46` FNAM）。 [確定(命令)]"}
  - {target: 00521a10, status: hypothesis, text: "- TESNPC の現在係数ブロック取得は **`FUN_00521a10`（0x521A10）**: `vt[0x128](0x45)` が 0 なら `NPC+0x108`、非 0 なら `NPC+0x168` を返す（`FUN_005c6390`・`FUN_005c7800`・`FUN_005c6860` 等が使用）。 [確定(命令)]"}
  - {target: 005221c0, status: hypothesis, text: "- 係数ブロックの生成・合成: `FUN_005221c0`（0x5221C0）が `FUN_00552880` で 50/30/50/0 の初期化後、RACE の係数ブロック `RACE+0x29c` と NPC の係数ブロックを **`FUN_00552990`（0x552990）** で合成する。`FUN_005528f0`（0x5528F0）は 4 ファイル（2×2 コンテナ）を `count*stride` で複製。 [確定(命令)]"}
  - {target: 005ca010, status: hypothesis, text: "結論: **UI スライダの位置・対象・種類は静的配列でも GMST でもなく、ビルダー `FUN_005ca010` の 90 個の `call 0x5c93f0` 即値引数にハードコードされている。文字列ラベルだけが GMST（GameSetting）由来。実際のモーフ制御カタログ（名前・重み）は `FaceGen\\si.ctl` を実行時ロードしたグローバル `DAT_00b39b80` にある。**"}
  - {target: 005ca010, status: hypothesis, text: "- **ビルダー `FUN_005ca010`（0x5CA010）** は 21 ページを作り、その中で **90 回** `FUN_005c93f0`（0x5C93F0、スライダ行生成、`ret 0x18` = 6 引数）を呼ぶ（objdump の `call 0x5c93f0` を数えると 90 件）。各呼び出し直前の即値 3 個（先頭 push が param_7、次が param_6、最後が param_5）がそのまま："}
  - {target: 0xFB4, status: hypothesis, text: "- `user6 (0xFB4)` = 生成時の行 id（先頭カウンタ +1）"}
  - {target: 0xFB5, status: hypothesis, text: "- `user7 (0xFB5)` = **param_5 + 1**（ハンドラで `-1.0` 後に整数化し、`si.ctl` の control index として使用）"}
  - {target: 0xFB6, status: hypothesis, text: "- `user8 (0xFB6)` = **param_6**（selector: 0 = geometry symmetric、1 = texture symmetric）"}
  - {target: 0xFF0, status: hypothesis, text: "- `param_7` が 1 のとき先頭要素に `user0` ではなく trait `xdefault (0xFF0) = 2.0` を書く（各グループ先頭 1 本 = `push 1` 12 件）。"}
  - {target: 005c93f0, status: hypothesis, text: "- `FUN_005c93f0` 内の実書き込み: `0x5c94a1 push 0xfa8`（id）+ `iVar1`、`0x5c94dd push 0xfaf`（user1=0）、`0x5c94ee push 0xfb0`（user2=label）、`0x5c953e push 0xfb4`（user6=行 id）、`0x5c955d push 0xfb5`（user7 = param_5+1）、`0x5c9571 push 0xfb6`（user8 = param_6）。"}
  - {target: 0x5c93f0, status: hypothesis, text: "- **配置表（`call 0x5c93f0` の即値 (param_7, param_6, param_5)）**:"}
  - {target: 0x40, status: hypothesis, text: "Main +0x40     Main            2      -1                -1                Age, Complexion（非モーフ）"}
  - {target: 0x48, status: hypothesis, text: "Hair +0x48     Hair            4      -1                -1                Red, Green, Blue, Length（非モーフ）"}
  - {target: 0x58, status: hypothesis, text: "GeneralFace +0x58 General(Face) 5      0                 19..23            Shape"}
  - {target: 0x5c, status: hypothesis, text: "Brow +0x5c     Brow            3      0                 0..2              Shape"}
  - {target: 0x60, status: hypothesis, text: "Cheeks +0x60   Cheeks          5      0                 3..7              Shape"}
  - {target: 0x64, status: hypothesis, text: "Chin +0x64     Chin            7      0                 8..14             Shape"}
  - {target: 0x68, status: hypothesis, text: "Eyes +0x68     Eyes            4      0                 15..18            Shape"}
  - {target: 0x6c, status: hypothesis, text: "Forehead +0x6c Forehead        3      0                 24..26            Shape"}
  - {target: 0x70, status: hypothesis, text: "Jaw +0x70      Jaw             4      0                 27..30            Shape"}
  - {target: 0x74, status: hypothesis, text: "Mouth +0x74    Mouth          10      0                 31..40            Shape"}
  - {target: 0x78, status: hypothesis, text: "Nose +0x78     Nose           14      0                 41..54            Shape"}
  - {target: 0x7c, status: hypothesis, text: "GeneralSkin +0x7c General(Skin) 5     1                 6,28,29,30,31     Tone"}
  - {target: 0x80, status: hypothesis, text: "Beard +0x80    Beard           6      1                 0..5              Tone"}
  - {target: 0x84, status: hypothesis, text: "EyShades +0x84 Eye shades      6      1                 7,8,16,17,18,19   Tone"}
  - {target: 0x88, status: hypothesis, text: "Eyebrows +0x88 Eyebrows        7      1                 9..15             Tone"}
  - {target: 0x8c, status: hypothesis, text: "MouthLips +0x8c Mouth(Lips)    3      1                 22..24            Tone"}
  - {target: 0x90, status: hypothesis, text: "NoseShades +0x90 Nose shades   2      1                 25..26            Tone"}
  - {target: 0xB38F, status: hypothesis, text: "- **ラベル**: 各スライダのラベルは GameSetting の文字列 node。ビルダーは `0xB38Fxx`〜`0xB393xx` のアドレス（実行時初期化される GMST scalar node）から文字列を読み、`FUN_005c93f0` が `user2 (0xFB0)` に格納する（例: `0xB38F98` = sAge、`0xB39000` = sGeneralFace、v634/v640/v693）。**この GMST は表示名だけであり、本数・対象モーフ番号は供給しない**。"}
  - {target: 00553140, status: hypothesis, text: "- **モーフ control カタログ = `FaceGen\\si.ctl`**: `Oblivion - Misc.bsa` 内 `facegen\\si.ctl`（抽出物 `tools/BSAFileExtractor/extracted/facegen/si.ctl`、338,421 B、sha256 先頭 `4f3f63d3e0dde332`）を `FUN_00553140`（0x553140）が文字列 `\"FaceGen\\\\si.ctl\"` で `FUN_006ed850` に渡して読み、グローバル `DAT_00b39b80`（0xB39B80）へ格納する。`FUN_00553550`（0x553550）が必要時 lazy 初期化。"}
  - {target: 0x00, status: hypothesis, text: "- `si.ctl` ヘッダ: `magic \"FRCTL001\"`（0x00）、`0x7745C425`（0x08）、`0x51`（0x0c=81）、mode 数 `50,30,50,0`（0x10..0x1c）、group0 control 数 `56`（0x20）。"}
  - {target: 00b39b80, status: hypothesis, text: "- 実行時構造: global `DAT_00b39b80` の `+0x8c/+0x90` に selector（`param_2*2+param_3`、0/1/2/3）ごとの control 配列先頭/末尾があり、1 entry = **0x34 B**（offset `C*0x34`）。`FUN_0054f6c0`（0x54F6C0）が `C` 番目の entry を返し、`FUN_005523c0`（0x5523C0）が entry の重みベクトルと係数コンテナの積（行列ベクトル積）を計算する。 [確定(命令)]（group の重み数と境界は実ファイルで全件パース一致）"}
  - {target: 005cdef0, status: hypothesis, text: "- 毎 tick の chargen 処理 `FUN_005cdef0`（0x5CDEF0）は末尾 `0x5ce547 mov ecx,edi; 0x5ce549 call 0x5c9ba0` で `FUN_005c9ba0`（0x5C9BA0）を呼び、16 pane（`menu+0x40..+0x90`）に対し `FUN_005c9ab0`（0x5C9AB0）を実行する。"}
  - {target: 005c9ab0, status: hypothesis, text: "- `FUN_005c9ab0`（0x5C9AB0）は pane の子リストを走査し、`GetFloat(tile,0xFC2) == 1.0 (0xA2F948)` の行（スライダ）で `user0 (0xFAE)` と `user10 (0xFB8)` を比較。**不一致なら** `user6 (0xFB4)` を丸めて `FUN_005c6390(menu, tileId)` を呼ぶ（`0x5c9b17..0x5c9b2b`）。さらに `user8 (0xFB6) == 1.0` ならフラグを立てて `0x5c9b67 call 0x5c7800` + `0x5c9b6c call 0x5c2f20`、最後に `0x5c9b80 call 0x5c6af0` で連動する他スライダの値を更新する。"}
  - {target: 005c6390, status: hypothesis, text: "- **`FUN_005c6390`（0x5C6390）**（スライダ変更の適用本体）:"}
  - {target: 00521a10, status: hypothesis, text: "1. プレイヤ NPC の現在係数ブロックを `FUN_00521a10` で取得し、`FUN_00552990(race+0x29c, ...)` で RACE 既定との合成ブロックをローカルに作る（`0x5c6415..0x5c6442`）。"}
  - {target: 0x5c64e7, status: hypothesis, text: "2. `user0`（0..1 の UI 値）を制御値へ変換: selector `user8` を読む（`0x5c64e7..0x5c6504`）。`user8 == 0`（Shape）は RACE+0xa0 / RACE+0xa4 の clamp 値を使う分岐（`0x5c64f6 jne` の fallthrough）、`user8 != 0`（Tone）は `((user0-0)/1)*20.0 - 10.0`（定数 `0xA46E48=20.0`, `0xA3F3E8=10.0`）。"}
  - {target: 0xFB5, status: hypothesis, text: "3. `user7 (0xFB5) - 1.0` を整数化した control index、`user8` を selector、`0` を第3引数として **`FUN_005539e0(localBlock, selector, 0, controlIndex, targetValue)`** を呼ぶ（`0x5c65a1..0x5c65c0`）。"}
  - {target: 005221c0, status: hypothesis, text: "4. 変更後のローカルブロックを NPC の係数ブロックへ書き戻す（`FUN_005221c0` / `FUN_00552c10` / `FUN_00552990` 経由、`0x5c65e3..0x5c6633`）。続いて `user8 == 0` のとき actor の顔モデルノード（`FaceGenHair` 名を含む 2 モデル）へ `FUN_00558840` を呼んで EGM 頂点変位を即時適用する（`0x5c6390` 内 `0x...` 逆コンパイル行 331600 の `FUN_00558840`）。最後に `user10 (0xFB8)` を更新する（同関数末尾の `GetFloat`/`SetFloat`）。"}
  - {target: 005539e0, status: hypothesis, text: "- **`FUN_005539e0`（0x5539E0）**（係数ブロックの更新）:"}
  - {target: 005538f0, status: hypothesis, text: "- 現在値 `FUN_005538f0(block, selector, 0, index)`（0x5538F0）: `FUN_0054f6c0(global+0x88+k*0x10, index)` で `si.ctl` の control entry を取り、`FUN_005523c0(entry, block+k*0x18)` で control の現在値を得る。`si.ctl` の group 数（56/33）で index を範囲チェック。"}
  - {target: 00552310, status: hypothesis, text: "- 差分 `param_5 - current` を作り、`FUN_00552310`（0x552310、vector × delta）→ `FUN_00551da0`（0x551DA0、加算）で係数コンテナを更新する。 [部分確定(線形代数の細部は逆コンパイル引数の一部を objdump で補完)]"}
  - {target: 005c3be0, status: hypothesis, text: "0    RaceSexMenu スライダ UI        ドラッグ: FUN_005c3be0 (0x5c3be0) が marker の user9 を書き、"}
  - {target: 005cdef0, status: hypothesis, text: "1    FUN_005cdef0 (0x5cdef0)        毎 tick 末尾 0x5ce547 で FUN_005c9ba0 を呼ぶ"}
  - {target: 005c9ba0, status: hypothesis, text: "2    FUN_005c9ba0 (0x5c9ba0)        16 pane を順に FUN_005c9ab0 に渡す"}
  - {target: 005c9ab0, status: hypothesis, text: "3    FUN_005c9ab0 (0x5c9ab0)        user0 != user10 を検出。user6 を丸めて tile を引き、"}
  - {target: 005c6390, status: hypothesis, text: "FUN_005c6390(menu, tileId) 呼出。user8==1 で FUN_005c7800/0x5c2f20。"}
  - {target: 005c6390, status: hypothesis, text: "4    FUN_005c6390 (0x5c6390)        NPC 係数ブロック生成 (FUN_005221c0/FUN_00552990)、"}
  - {target: 0xa0, status: hypothesis, text: "UI 値→制御値変換（Shape: RACE+0xa0/+0xa4 clamp、Tone: 20x-10）、"}
  - {target: 005539e0, status: hypothesis, text: "5    FUN_005539e0 (0x5539e0)        si.ctl control entry の現在値 (FUN_005538f0→FUN_0054f6c0"}
  - {target: 00558840, status: hypothesis, text: "6    FUN_00558840 (0x558840)        EGM 頂点変位適用。EGM の mode 配列を走査し、"}
  - {target: 00558770, status: hypothesis, text: "EGM 未ロードなら FUN_00558770→FUN_006f0a00 (0x6f0a00) で遅延ロード。"}
  - {target: 00557e60, status: hypothesis, text: "7    (テクスチャ側) FUN_00557e60 (0x557e60)  EGT の 50 mode × s8 RGB を係数で合成し顔テクスチャ画素へ反映。"}
  - {target: 00557bb0, status: hypothesis, text: "EGT 遅延ロードは FUN_00557bb0→FUN_006efa20 (0x6efa20)。"}
  - {target: 00559330, status: hypothesis, text: "(メッシュ側) FUN_00559330 (0x559330)    TRI を FUN_006f4b50 (0x6f4b50) で読み、V/Q/T/Md/Ms/K と"}
  - {target: 005c7800, status: hypothesis, text: "(プレビュー再構築) FUN_005c7800 (0x5c7800) → FUN_005551c0 (0x5551c0) →"}
  - {target: 0x3f800000, status: hypothesis, text: "- `fVar4 = coeff_data[idx*stride] * param_4 * EGM_entry_scale`（`0x3f800000=1.0` が `param_4` に渡る経路: `FUN_00559870`/`FUN_005c...`）。"}
  - {target: 0x10, status: hypothesis, text: "- EGM の mode 配列は `model+8` の先頭構造にあり、`uStack_50=0,1` / `uStack_74=0,0x10` の 2×2 ループで対象スロットを走査する（`local_6c` 個の頂点）。 [確定(命令)]"}
  - {target: 00558770, status: hypothesis, text: "- EGM ローダ `FUN_00558770`（0x558770、内部 `0x558806 call 0x6f0a00`）は `FUN_00558840`（未ロード時）と `FUN_00559190` から呼ばれる。EGT ローダ `FUN_00557bb0`（0x557bb0、内部 `0x557c46 call 0x6efa20`）は `FUN_00557c80` から。TRI ローダ `FUN_00559330` は `0x5595e3 call 0x6f4b50`。 [確定(命令)]"}
  - {target: 005c7070, status: hypothesis, text: "- 補助: `FUN_005c7070`（0x5c7070、Age/Complexion 適用）は `FUN_00553b30`/`FUN_00555a00` で係数ブロックの 2×2 セルを更新し、`FUN_005551c0` と `FUN_00558840` で再適用する。`FUN_005c7800` は係数ブロックを RACE+NPC から再構成し `FUN_005551c0` で顔モデルを再構築する経路（呼出元は `FUN_005c9ab0` の `user8==1` 検出）。 [確定(命令)]"}
  - {target: 0x0002FB2B, status: hypothesis, text: "対象 = AdamusPhillida `0x0002FB2B`（Imperial）の 1 体。 [確定(命令)]"}
  - {target: 0x10, status: hypothesis, text: "FGGS: EGM S=50, si.ctl header 0x10=50 → 50*4 = 200 B  一致 PASS"}
  - {target: 0x14, status: hypothesis, text: "FGGA: EGM A=30, si.ctl header 0x14=30 → 30*4 = 120 B  一致 PASS"}
  - {target: 0x18, status: hypothesis, text: "FGTS: EGT S=50, si.ctl header 0x18=50 → 50*4 = 200 B  一致 PASS"}
  - {target: 0x000389B8, status: hypothesis, text: "対象: Khajiit Abhuki `0x000389B8` と Imperial AdamusPhillida `0x0002FB2B`。 [確定(命令)]"}
  - {target: 0x389B8, status: hypothesis, text: "項目            Khajiit Abhuki 0x389B8        Imperial AdamusPhillida 0x2FB2B"}
  - {target: 0x000223C7, status: hypothesis, text: "RNAM           0x000223C7 (Khajiit)            0x00000907 (Imperial)"}
  - {target: 0x5B54, status: hypothesis, text: "FNAM           23380 = 0x5B54                  13710 = 0x358E"}
  - {target: 0x5B54, status: hypothesis, text: "RACE SNAM      0x5B54 (Khajiit 0x223C7)        0x358E (Imperial 0x907)"}
  - {target: 0x5B54, status: hypothesis, text: "- 判定: FNAM は Khajiit と Imperial で異なり、それぞれの RACE SNAM と一致する（`0x5B54` vs `0x358E`）。FGTS は両者とも 200 B / 50 f32 で長さは同じだが、中身の **50/50 要素がすべて異なる**（差は係数値であり、配列長の差ではない）。陰性対照として「FNAM と FGTS は種族で同一」という仮説は**否定**された。 [確定(命令)(negative)]"}
  - {target: 00527e40, status: hypothesis, text: "→ PASS。読手 FUN_00527e40 (0x52829c/0x5282dc/0x527f1e/0x52839f/0x528480)。"}
  - {target: 0x5cdef0, status: hypothesis, text: "→ PASS（段 0..7、0x5cdef0→0x5c9ba0/0x5c9ab0→0x5c6390→0x5539e0→0x558840、"}
  - {target: 0x5B54, status: hypothesis, text: "→ PASS（FNAM 0x5B54 vs 0x358E、FGTS は 50/50 要素すべて不一致、最大差 4.222020）。"}
  - {target: 0xB38F, status: hypothesis, text: "- **§3.2 のスライダ表の答案**: 「GMST か静的配列か VA」→ **どれでもない**。ラベル文字列は GMST（実行時 node `0xB38Fxx`〜`0xB393xx`）、スライダの control index/selector はビルダー `FUN_005ca010` の即値、実際の重み行列と control 数 56/26/33 は実行時ロードの `DAT_00b39b80`（`si.ctl`）が供給する。モード数 50/30/50/0 は EGM/EGT と `si.ctl` 両方で一致。 [確定(命令)]"}
  - {target: 0x1e0, status: hypothesis, text: "- **U-1**: `FNAM`（NPC+0x1e0, u16）の意味。読み書きは `0x52829c` / `0x5282a9`（ロード）、`0x525a49`（セーブ）、`0x5232c0`→`race+0x2fc`、`0x525f59`→`race+0x2fc` コピー、`0x522174` 比較まで確認。RACE SNAM（RACE+0x2fc。値は 15 種のみ、上記の通り）と同じ型で、NPC 2103/2482 が RACE 既定と一致する。ただし head 生成経路で RACE 値に上書きされる版の位置づけと、0x00/0xFF 等の非既定値の意味は未確定。"}
  - {target: 00553140, status: hypothesis, text: "- **U-3**: `si.ctl` 末尾の 314,160 B（4 group の後）の未解読領域。今回の chargen スライダ経路（FUN_00553140 の `+0x8c/+0x90` テーブル）では参照されないことをコード上確認したが、別機能（統計/相関行列等）の可能性は未検証。"}
  - {target: 005c6390, status: hypothesis, text: "- **U-4**: `FUN_005c6390` の逆コンパイルで引数が省略された一部呼び出し（`FUN_005221c0` / `FUN_00552c10` / `FUN_00552990` の書戻し順、および `FUN_005539e0` 内の `FUN_0054f6c0`/`FUN_00552730` の完全な引数）は objdump のレジスタ追跡で概ね補完したが、書戻し先が `NPC+0x108` と `NPC+0x168` のどちらを最終更新するかの厳密な分岐（`FUN_00521a10` の `vt[0x128](0x45)` の戻り値に依存）は `[部分確定]`。"}
  - {target: 0x5c7800, status: hypothesis, text: "- **U-6**: `0x5c7800` が Texture (user8=1 / Tone) の変更でも呼ばれる理由（顔テクスチャ再合成の一部か、顔モデル全体の再構築か）。`FUN_005c9ab0` の `user8==1.0` 条件（`0xA2F948=1.0`）は実測したが、downstream の描画用途は未確認。"}
  - {target: 00527e40, status: hypothesis, text: "FUN_00527e40 0x527e40 (TESNPC ローダ): 0x527f1e FGGA / 0x5282dc FGGS / 0x52839f FGTS /"}
  - {target: 0x52829c, status: hypothesis, text: "0x52829c FNAM / 0x5283e1 サイズ>>2 / 0x528480 FUN_005528f0(NPC+0x108→+0x168)"}
  - {target: 00521a10, status: hypothesis, text: "FUN_00521a10 0x521a10、FUN_005221c0 0x5221c0、FUN_00552990 0x552990"}
  - {target: 00553140, status: hypothesis, text: "FUN_00553140 0x553140 (si.ctl ロード、global DAT_00b39b80=0xB39B80)、FUN_00553550 0x553550"}
  - {target: 0054f6c0, status: hypothesis, text: "FUN_0054f6c0 0x54f6c0、FUN_005523c0 0x5523c0、FUN_00552310 0x552310、FUN_00551da0 0x551da0"}
  - {target: 005538f0, status: hypothesis, text: "FUN_005538f0 0x5538f0、FUN_005539e0 0x5539e0、FUN_00558840 0x558840"}
  - {target: 00558770, status: hypothesis, text: "FUN_00558770 0x558770 (EGM→0x6f0a00)、FUN_00557bb0 0x557bb0 (EGT→0x6efa20)、"}
  - {target: 00557e60, status: hypothesis, text: "FUN_00557e60 0x557e60、FUN_00559330 0x559330 (TRI→0x6f4b50)"}
  - {target: 005ca010, status: hypothesis, text: "FUN_005ca010 0x5ca010 (90 sliders / 90 calls to 0x5c93f0)、FUN_005c93f0 0x5c93f0"}
  - {target: 005cdef0, status: hypothesis, text: "FUN_005cdef0 0x5cdef0、FUN_005c9ba0 0x5c9ba0、FUN_005c9ab0 0x5c9ab0、FUN_005c6390 0x5c6390"}
  - {target: 005c6af0, status: hypothesis, text: "FUN_005c6af0 0x5c6af0、FUN_005c7070 0x5c7070、FUN_005c7800 0x5c7800、FUN_005551c0 0x5551c0"}

# v928 — FaceGen 構造（NPC_ FGGS/FGGA/FGTS/FNAM・EGM/EGT/TRI・EXE 消費経路）（Lane R）

計測日: 2026-12-16。Lane R（read-only RE。`app/`・`rust/`・`docs/` は不編集、commit なし、正典 read-only）。

## 質問

1. `FGGS` / `FGGA` / `FGTS` / `FCLR` / `FNAM` のバイト長と構造を実例 5 体で示す。可変長か固定長か、要素数は何で決まるか。
2. `EGM` / `EGT` / `TRI` のヘッダを読み、マジック・版・レコード数・モーフ対象の並びを書く。BSA 内から実ファイルを抽出して確認する。3 形式の違いを表にする。
3. EXE 側の消費経路を追う。`FGGS` / `FGGA` の読み手（関数アドレス）、スライダ表の所在（GMST か静的配列か VA）、スライダ本数の供給元を書く。
4. beast 種族（Khajiit `0x223C7` / Argonian `0x23FE9`）と人間種族（Imperial `0x907` 等）でスライダ本数・対象が違うかを対比する。
5. スライダ値から頂点変位までの段数を関数単位で列挙する。

停止条件: BSA に EGM/EGT/TRI のいずれかが無い場合。**3 形式とも BSA に存在したため停止条件は非該当**（§判定）。

入力・正典:
- `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）
- `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B）
- `/mnt/d/re/objdump_text.txt`（107 MB テキスト）と `docs/Oblivion_decompiled.c`（Ghidra 逆コンパイル、read-only）
- BSA: `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/*.bsa`
- probe / 抽出物: `/tmp/opencode/v928_esm.py`、`/tmp/opencode/v928_esm2.py`、`/tmp/opencode/v928_bsa.py`、`/tmp/opencode/v928_bsa_out.txt`、`/tmp/opencode/v928_npc.pkl`、`/tmp/opencode/v928_npc5.txt`、`/tmp/opencode/v928_bsa/`

---

## 事実

### 1. NPC_ の FGGS / FGGA / FGTS / FCLR / FNAM（ESM 実測） [確定(命令)]

走査方法: ESM の GRUP を再帰走査（レコードヘッダ 20 B、GRUP 20 B）。フラグ bit `0x40000` のレコードは先頭 4 B の非圧縮サイズ + zlib で展開。NPC_ 2482 件・全レコード 1,167,017 件を走査した（`/tmp/opencode/v928_esm2.py`、全サブレコード走査は最終スキャン）。

```text
tag   出現レコード数        サイズ（全件）              備考
FGGS  2482/2482 (NPC_)     200 B ×2482                50 × f32 LE
FGGA  2482/2482 (NPC_)     120 B ×2482                30 × f32 LE
FGTS  2482/2482 (NPC_)     200 B ×2482                50 × f32 LE
FNAM  2482/2482 (NPC_)       2 B ×2482                u16 LE
HCLR  2482/2482 (NPC_)       4 B ×2482                packed color（参考。FCLR ではない）
FCLR     0（ESM 全体）       -                        全 1,167,017 records のサブレコード走査で 0 件
```

- ESM 全体のサブレコード出現数（圧縮展開含む全 record 走査）: `FCLR=0`、`FGGS=2497`、`FGGA=2497`、`FGTS=2497`。2497 = NPC_ 2482 + RACE 15（RACE も 15/15 が 200 B / 120 B / 200 B、v925 と一致）。`FNAM=6537` は他レコード種別の同名タグを含む値で、NPC_ 内は 2482 件。 [確定(命令)]
- `FCLR` は `Oblivion.esm` に 1 件も存在しない。`HCLR` は 4 B（2482/2482）。xEdit TES4 定義にも NPC_ 側の FCLR は無い（`xedit-tes4-defs.md` の FNAM は NPC_ では `wbByteArray(FNAM, 'Unknown', 2, cpBenign)`、RACE 側 SNAM は 2 B）。 [確定(命令)]

#### 5 体の実例（Imperial / Khajiit / Argonian / Nord / Breton を含む）

```text
名前(EDID)      FormID      race EDID  RNAM      FNAM          HCLR        FGGS/FGGA/FGTS
AdamusPhillida  0x0002FB2B  Imperial   0x00000907  13710=0x358E 0x00C0C0C0  200/120/200 B
Abhuki          0x000389B8  Khajiit    0x000223C7  23380=0x5B54 0x0019324B  200/120/200 B
Amusei          0x0003563B  Argonian   0x00023FE9  15580=0x3CDC 0x0019324B  200/120/200 B
Agarmir         0x0001FC54  Nord       0x000224FD  13438=0x347E 0x0041727A  200/120/200 B
AdrienneBerene  0x0002950A  Breton     0x000224FC  32581=0x7F45 0x0036495C  200/120/200 B
```

各実例の先頭 3 要素と min/max（全 50/30/50 要素は `/tmp/opencode/v928_npc5.txt` に保存）:

```text
NPC             FGGS[0..2]                         FGGS min/max      FGGA[0..2]                        FGGA min/max      FGTS[0..2]                          FGTS min/max
AdamusPhillida  -0.482817 0.728797 -0.061579      -3.1568 / 3.5116  0.804752 -1.999167 -0.346994     -1.9992 / 2.0352  -1.262023 -1.794820 -1.651039      -2.3067 / 4.0208
Abhuki          -0.602076 0.962397 -0.526373      -2.8558 / 2.3519  0.562962 0.432850 0.633354       -1.0582 / 1.0713   2.959997 -0.670646 1.168406        -3.3596 / 2.9600
Amusei           3.092390 -0.078326 1.653223      -4.4013 / 3.0924  0.425444 1.904028 0.384559       -1.0000 / 2.0873  -0.884450 -0.546098 -2.547164      -2.5472 / 3.0604
Agarmir          0.465792 1.160574 0.343289      -2.1270 / 2.2002  0.842957 0.117566 -1.376910     -1.5914 / 1.3689  -0.798923 -0.395444 -0.083694      -2.4939 / 1.1707
AdrienneBerene  -0.033955 0.505594 -0.319169      -3.9779 / 2.9718  0.062562 -1.175952 0.756841     -1.3428 / 1.5173  -0.157970 -0.962000 1.912510        -2.0630 / 2.0875
```

- 構造: 3 タグとも **f32 LE の単純配列**（ヘッダ・区切りなし）。FGGS/FGGA/FGTS のローダはサブレコード長を 4 で割った数を要素数とし、1 要素 4 B を stride 1 のベクタ（24 B のコンテナ `{count, stride=1, ..., data, end}`）へコピーする。長さが 4 の倍数でない場合の端数チェックは無い（`shr eax,2` + 4 B コピー）。
- メモリ配置（`FUN_00527e40`、0x527E40。TESNPC サブレコードローダ）:
  - FGGS → `NPC+0x108`（index 11 × 24 B）。比較 `0x5282dc`、分岐 `0x52838a`/`0x5283da`、サイズ計算 `0x5283f7 shr eax,2`、データコピー `0x52843d..0x52847d`。
  - FGGA → `NPC+0x120`（index 12 × 24 B）。比較 `0x527f1e`、`ecx=0, edx=1` で `0x5283e1`。
  - FGTS → `NPC+0x138`（index 13 × 24 B）。比較 `0x52839f` → `0x5283da ecx=1, edx=0` → `0x5283e1`。
  - FNAM → `NPC+0x1e0`（2 B）。`0x52829c cmp [ebx+0x254],2`（payload 長 >=2）→ `0x5282a9 lea ecx,[esi+0x1e0]` → `0x4510f0`（2 B 読取）。
  - 3 配列を読み終えた直後 `0x528480 lea eax,[esi+0x168]; push eax; 0x528487 lea ecx,[esi+0x108]; push ecx; call 0x5528f0` で `NPC+0x108` の 4 コンテナを `NPC+0x168` へ複製する。
- ローダは「可変長（サブレコード長/4）」で読む。ただし実データは全 2482 件が固定長で、後段の係数ブロック初期化 `FUN_00552880`（0x552880）が **50 / 30 / 50 / 0**（`0x32` / `0x1e` / `0x32` / `0`）をハードコードしており、実質固定（50/30/50 要素）である。要素数は ESM のサブレコード長、EGM/EGT ヘッダ、`si.ctl` ヘッダの 50/30/50/0 の三か所で一致している。 [確定(命令)]
- FNAM の 2 B は LE u16 として読まれる。RACE 側の SNAM（RACE+0x2fc、RACE ローダ `FUN_0052d800` の SNAM 分岐 `0x52da69..0x52da7f`、v925）と同じ型で、**NPC_ の 2482 件中 2103 件が所属 RACE の SNAM 値と一致**（Khajiit 95/95、Argonian 108/111、Imperial 772/812 など）。残り 379 件は RACE 既定と異なる値（例: Breton `32581=0x7F45` 161 件、Nord `13438=0x347E` 62 件、Imperial `0` 30 件、`255` 9 件）。 [確定(命令)]（意味は §未確認）

---

### 2. EGM / EGT / TRI（BSA から抽出してヘッダ実測） [確定(命令)]

BSA 一覧（`/tmp/opencode/v928_bsa.py`、BSA ディレクトリ一覧は `v916_fastbsa.parse_dir` を利用）:

```text
BSA                             形式   件数
Oblivion - Meshes.bsa           EGM     141
                                EGT      20
                                TRI      85
DLCShiveringIsles - Meshes.bsa  EGM      13
                                EGT       0
                                TRI       1
（他の BSA には .egm/.egt/.tri なし）
```

抽出した実ファイル（`/tmp/opencode/v928_bsa/`。BSA エントリは flags `0x787` で compressed、zlib 展開後のサイズを表示）:

```text
race_head      形式  展開後bytes  sha256(先頭16桁)  BSA内エントリサイズ / offset
Imperial/HeadHuman   EGM   833,664    95a768f51bf2ba4a   780,642 / 369,083,459
Imperial/HeadHuman   EGT 9,830,664    a2b7a2239f2127fb 3,084,994 / 369,864,101
Imperial/HeadHuman   TRI   366,644    3f14fec816dc1395   143,836 / 373,003,269
Khajiit/HeadKhajiit  EGM   873,984    3669e0c9ff514aba   782,702 / 378,517,352
Khajiit/HeadKhajiit  EGT 9,830,664    b2495cdabb01a7b0 3,093,550 / 379,300,054
Khajiit/HeadKhajiit  TRI   413,625    b499e5192be97076   128,484 / 382,453,227
Argonian/HeadArgonian EGM 1,411,584  1dea452fcec5462d 1,191,181 / 334,116,768
Argonian/HeadArgonian EGT 9,830,664  ab306cba4e1ab1ad 2,918,852 / 335,307,949
Argonian/HeadArgonian TRI   525,474  89e1f7004b56c301   145,627 / 338,328,179
```

パーサは各ファイルで末尾オフセット = ファイル長を確認（残余 0 B）。形式仕様は `facegen-sdk-fileformats.md`（`~/research/oblivion-game-spec/sources/`）と実データで一致。

#### 2.1 EGM（形状モーフ）

ヘッダ 64 B: `magic[8] "FREGM002"` / `u32 V` / `u32 S` / `u32 A` / `u32 GeometryBasisVersion` / `char[40] reserved`。本体: `S` 個の対称モード → `A` 個の非対称モード。各モード = `f32 scale` + `V × 3 × s16 delta (x,y,z)`。モードに名前は無い。

```text
race_head      magic     V     S   A  geometry_basis_version  mode0_scale        mode0_vertex0_delta   len 式
Imperial       FREGM002  1736 50  30  2001060901              9.5960940598e-06  (-5298,-5584,-2761)   64+80*(4+1736*6)=833,664
Khajiit        FREGM002  1820 50  30  2001060901              9.5960940598e-06  (-6038,-5500,-2513)   64+80*(4+1820*6)=873,984
Argonian       FREGM002  2940 50  30  2001060901              7.5504940469e-06  (-182,4939,3556)      64+80*(4+2940*6)=1,411,584
```

- `V` は TRI の `V + K` と一致（Imperial 1275+461=1736、Khajiit 1501+319=1820、Argonian 1918+1022=2940）。
- 非対称最初のモード（offset `64+S*(4+V*6)`）の scale: Imperial `2.5274489417e-06`、Khajiit `2.5767440093e-06`、Argonian `2.7020823836e-06`。 [確定(命令)]

#### 2.2 EGT（テクスチャ統計モーフ）

ヘッダ 64 B: `magic[8] "FREGT003"` / `u32 R` / `u32 C` / `u32 S` / `u32 A` / `u32 TextureBasisVersion` / `char[36] reserved`。本体: `S+A` 個のモード。各モード = `f32 scale` + `R×C×3 × s8`（RGB を左→右、上→下）。モードに名前は無い。

```text
race_head  magic     R    C    S   A  texture_basis_version  mode0_scale       mode0 first RGB  len 式
Imperial   FREGT003  256  256  50  0  81                     0.22287401557    (80,80,80,...)   64+50*(4+256*256*3)=9,830,664
Khajiit    FREGT003  256  256  50  0  81                     0.22245424986    (80,80,80,...)   64+50*(4+256*256*3)=9,830,664
Argonian   FREGT003  256  256  50  0  81                     0.22291694582    (73,73,73,...)   64+50*(4+256*256*3)=9,830,664
```

- 3 頭部メッシュとも EGT の `R,C,S,A,version` は同一（256,256,50,0,81）。モード 1 の scale は 3 者とも `0.17677870392799377`（ただし画素データ・モード 0 scale は異なる）。 [確定(命令)]

#### 2.3 TRI（三角形・表情ラベル・stat モーフ）

ヘッダ 64 B: `magic[8] "FRTRI003"` / `V,T,Q,LV,LS,X,ext,Md,Ms,K`（各 i32、計 10 個）+ `char[16] reserved`。続いて `(V+K)` 頂点（f32×3）、`T` 三角形（i32×3）、`Q` 四角形（i32×4）、ラベル、`ext&1` ならテクスチャ座標（X=per-facet のとき `X` 個の f32×2 + `T` 個の ttInd i32×3 + `Q` 個の qtInd）、`Md` 個の labelled difference morph、`Ms` 個の labelled stat morph。3 ファイルとも `Q=0, LV=0, LS=0, X=V, ext=1`。

```text
race_head  magic     V     T     Q LV LS X     ext Md Ms K    len  末尾残余
Imperial   FRTRI003  1275  2402  0 0  0  1275  1   36  6 461  366,644  0 B
Khajiit    FRTRI003  1501  2608  0 0  0  1501  1   35  6 319  413,625  0 B
Argonian   FRTRI003  1918  2802  0 0  0  1918  1   35  8 1022 525,474  0 B
```

- `Ms` の `L` 合計は `K` に一致: Imperial `34+33+82+108+102+102=461`、Khajiit `42+44+70+82+44+37=319`、Argonian `43+43+240+158+158+256+62+62=1022`。 [確定(命令)]
- 末尾の `K` 頂点は stat morph（Blink/Look/Squint）用の追加頂点で、`Ms` の VtxIdxList が指す（`FUN_00559330` が TRI 読込時に `V` を `FUN_00556800` と比較し、差分 `K` を `model+0x18` に保存、`0x559...` のループで stat 頂点をコピー）。 [確定(命令)]
- `Md`（labelled difference morph）の並びは 3 者で共通の表情・口形ラベルを主体とするが **完全同一ではない**。Imperial の 36 ラベル順:

```text
DispAnger1, DispAnger2, DispAnger3, DispAnger4,
DispHappy1, DispHappy2, DispHappy3, DispHappy4,
Anger, Fear, Happy, Sad, Surprise,
BrowDownLeft, BrowDownRight, BrowInLeft, BrowInRight, BrowUpLeft, BrowUpRight,
Aah, BigAah, BMP, ChJSh, DST, Eee, Eh, FV, I, K, N, Oh, OohQ, R, Th, W, VampireMorph
```

- 差分: Khajiit / Argonian は Imperial から `VampireMorph` が無い（Md=35）。Khajiit は順序も異なり `BigAah` が末尾にある（Imperial は `Aah` の次）。`Ms` は Imperial/Khajiit とも `[BlinkLeft, BlinkRight, LookDown, LookUp, SquintLeft, SquintRight]`、Argonian はこれに `LookLeft, LookRight` が加わり 8 個（`LookDown` 付近に挿入）。 [確定(命令)]

#### 2.4 3 形式の違い

```text
項目              EGM                         EGT                           TRI
役割              形状（頂点変位）の基底       テクスチャ色の統計           メッシュ位相・表情/stat ラベル
マジック/版       FREGM002 / ver=2001060901   FREGT003 / ver=81             FRTRI003（版はマジック内）
主データ          V 頂点 ×3 s16 + f32 scale   R×C×3 s8 RGB + f32 scale      (V+K) f32×3 頂点 + T 三角形 + テクスチャ座標
モード数          50 S + 30 A                 50 S + 0 A                    Md=36/35/35, Ms=6/6/8, K=461/319/1022
長さ              ~0.8–1.4 MB                 ~9.8 MB ×3（同一寸法）        ~0.36–0.53 MB
モーフ対象の並び  対称 0..49 → 非対称 0..29    対称 0..49（画素は左上→右下） 頂点 0..V-1 → stat 頂点 V..V+K-1; Md/Ms は別テーブル
名前（ラベル）    なし                        なし                          Md/Ms にラベル文字列あり
消費関数          FUN_00558840 (0x558840)     FUN_00557e60 (0x557e60)       FUN_00559330 (0x559330) でロード
```

---

### 3. EXE 側の消費経路（objdump / 逆コンパイル実測） [確定(命令)]（一部 [部分確定]）

#### 3.1 FGGS / FGGA / FGTS / FNAM の読み手

- **NPC_ サブレコードローダ `FUN_00527e40`（0x527E40）** が FGGS/FGGA/FGTS/FNAM を読む。
  - FGGA: `0x527f1e cmp eax,0x41474746` → `0x527f29 xor ecx,ecx; 0x527f2b mov edx,1; jmp 0x5283e1` → index `= edx + ecx*2 + 0xb = 12` → `NPC+0x120`。
  - FGGS: `0x5282dc cmp eax,0x53474746` → `0x52838a xor ecx,ecx; jmp 0x5283df`（`edx=0`）→ index `= 11` → `NPC+0x108`。
  - FGTS: `0x52839f cmp eax,0x53544746` → `0x5283da mov ecx,1` → index `= 13` → `NPC+0x138`。
  - 共通処理 `0x5283e1..0x528498`: `eax = [ebx+0x254]`（サブレコード長）、`eax >>= 2`（要素数）、`FUN_00527160(count, 0)` でスカラ/ベック確保、`FUN_00450c20` で生バイト読込、`0x52843d..0x52847d` で 4 B ずつ f32 として vector にコピー。最後に `0x528480..0x52848e` で `FUN_005528f0(NPC+0x108, NPC+0x168)` を呼び 4 本の vector を複製。
  - **FNAM: `0x52829c cmp [ebx+0x254],2; jb ...; 0x5282a9 lea ecx,[esi+0x1e0]; push ecx; call 0x4510f0`**（`0x4510f0` は `0x450c20(ptr,2)` の 2 B リード）。
  - 保存側の対称処理（参考）: `0x52590f` から FGGS/FGGA/FGTS/FNAM を順に書く（`0x525a49 movzx eax,WORD PTR [esi+0x1e0]` → `push 0x4d414e46` FNAM）。 [確定(命令)]
- TESNPC の現在係数ブロック取得は **`FUN_00521a10`（0x521A10）**: `vt[0x128](0x45)` が 0 なら `NPC+0x108`、非 0 なら `NPC+0x168` を返す（`FUN_005c6390`・`FUN_005c7800`・`FUN_005c6860` 等が使用）。 [確定(命令)]
- 係数ブロックの生成・合成: `FUN_005221c0`（0x5221C0）が `FUN_00552880` で 50/30/50/0 の初期化後、RACE の係数ブロック `RACE+0x29c` と NPC の係数ブロックを **`FUN_00552990`（0x552990）** で合成する。`FUN_005528f0`（0x5528F0）は 4 ファイル（2×2 コンテナ）を `count*stride` で複製。 [確定(命令)]

#### 3.2 スライダ表の所在（GMST / 静的配列 / VA）と本数の供給元

結論: **UI スライダの位置・対象・種類は静的配列でも GMST でもなく、ビルダー `FUN_005ca010` の 90 個の `call 0x5c93f0` 即値引数にハードコードされている。文字列ラベルだけが GMST（GameSetting）由来。実際のモーフ制御カタログ（名前・重み）は `FaceGen\si.ctl` を実行時ロードしたグローバル `DAT_00b39b80` にある。**

- **ビルダー `FUN_005ca010`（0x5CA010）** は 21 ページを作り、その中で **90 回** `FUN_005c93f0`（0x5C93F0、スライダ行生成、`ret 0x18` = 6 引数）を呼ぶ（objdump の `call 0x5c93f0` を数えると 90 件）。各呼び出し直前の即値 3 個（先頭 push が param_7、次が param_6、最後が param_5）がそのまま：
  - `user6 (0xFB4)` = 生成時の行 id（先頭カウンタ +1）
  - `user7 (0xFB5)` = **param_5 + 1**（ハンドラで `-1.0` 後に整数化し、`si.ctl` の control index として使用）
  - `user8 (0xFB6)` = **param_6**（selector: 0 = geometry symmetric、1 = texture symmetric）
  - `param_7` が 1 のとき先頭要素に `user0` ではなく trait `xdefault (0xFF0) = 2.0` を書く（各グループ先頭 1 本 = `push 1` 12 件）。
  - `FUN_005c93f0` 内の実書き込み: `0x5c94a1 push 0xfa8`（id）+ `iVar1`、`0x5c94dd push 0xfaf`（user1=0）、`0x5c94ee push 0xfb0`（user2=label）、`0x5c953e push 0xfb4`（user6=行 id）、`0x5c955d push 0xfb5`（user7 = param_5+1）、`0x5c9571 push 0xfb6`（user8 = param_6）。
- **配置表（`call 0x5c93f0` の即値 (param_7, param_6, param_5)）**:

```text
pane (slot)    pane名        本数  param_6(selector)  param_5(control index) 備考
Main +0x40     Main            2      -1                -1                Age, Complexion（非モーフ）
Hair +0x48     Hair            4      -1                -1                Red, Green, Blue, Length（非モーフ）
GeneralFace +0x58 General(Face) 5      0                 19..23            Shape
Brow +0x5c     Brow            3      0                 0..2              Shape
Cheeks +0x60   Cheeks          5      0                 3..7              Shape
Chin +0x64     Chin            7      0                 8..14             Shape
Eyes +0x68     Eyes            4      0                 15..18            Shape
Forehead +0x6c Forehead        3      0                 24..26            Shape
Jaw +0x70      Jaw             4      0                 27..30            Shape
Mouth +0x74    Mouth          10      0                 31..40            Shape
Nose +0x78     Nose           14      0                 41..54            Shape
GeneralSkin +0x7c General(Skin) 5     1                 6,28,29,30,31     Tone
Beard +0x80    Beard           6      1                 0..5              Tone
EyShades +0x84 Eye shades      6      1                 7,8,16,17,18,19   Tone
Eyebrows +0x88 Eyebrows        7      1                 9..15             Tone
MouthLips +0x8c Mouth(Lips)    3      1                 22..24            Tone
NoseShades +0x90 Nose shades   2      1                 25..26            Tone
合計                           90      Shape 55 + Tone 29 + 非モーフ 6
```

  Shape 55 本は `param_6=0`（selector 0 → 後述の `FUN_005539e0` で container 0 = FGGS 用）、control index は 0..54 を全て被覆する（順序は Brow 0..2, Cheeks 3..7, Chin 8..14, Eyes 15..18, GeneralFace 19..23, Forehead 24..26, Jaw 27..30, Mouth 31..40, Nose 41..54）。Tone 29 本は `param_6=1`（selector 2 → container 2 = FGTS 用）、control index は `{0..19,22..26,28..31}`（欠番 20,21,27）。 [確定(命令)]

- **ラベル**: 各スライダのラベルは GameSetting の文字列 node。ビルダーは `0xB38Fxx`〜`0xB393xx` のアドレス（実行時初期化される GMST scalar node）から文字列を読み、`FUN_005c93f0` が `user2 (0xFB0)` に格納する（例: `0xB38F98` = sAge、`0xB39000` = sGeneralFace、v634/v640/v693）。**この GMST は表示名だけであり、本数・対象モーフ番号は供給しない**。
- **モーフ control カタログ = `FaceGen\si.ctl`**: `Oblivion - Misc.bsa` 内 `facegen\si.ctl`（抽出物 `tools/BSAFileExtractor/extracted/facegen/si.ctl`、338,421 B、sha256 先頭 `4f3f63d3e0dde332`）を `FUN_00553140`（0x553140）が文字列 `"FaceGen\\si.ctl"` で `FUN_006ed850` に渡して読み、グローバル `DAT_00b39b80`（0xB39B80）へ格納する。`FUN_00553550`（0x553550）が必要時 lazy 初期化。
  - `si.ctl` ヘッダ: `magic "FRCTL001"`（0x00）、`0x7745C425`（0x08）、`0x51`（0x0c=81）、mode 数 `50,30,50,0`（0x10..0x1c）、group0 control 数 `56`（0x20）。
  - レコード列（実測で全グループ境界一致）:
    - group0: 56 controls × (50 f32 weights + length + label)。0..54 が Shape UI の 55 sliders に対応、55 `"Temples - thin / wide"` は UI 未使用。
    - group1: 26 controls × (30 f32 weights + label)。**UI からは全く参照されない**（geometry asymmetric 用）。
    - group2: 33 controls × (50 f32 weights + label)。UI Tone 29 本が index `{0..19,22..26,28..31}` を使用、未使用は `20 "Eyes Dark Brown / Light Blue"`, `21 "Eyes Whites Dim / Bright"`, `27 "Nose Pale / Red"`, `32 "Skin Tint Red / Green"`。
    - group3: count 0（texture asymmetric）。この直後に 314,160 B の追記データあり（本解析では未解読・未使用）。
  - 実行時構造: global `DAT_00b39b80` の `+0x8c/+0x90` に selector（`param_2*2+param_3`、0/1/2/3）ごとの control 配列先頭/末尾があり、1 entry = **0x34 B**（offset `C*0x34`）。`FUN_0054f6c0`（0x54F6C0）が `C` 番目の entry を返し、`FUN_005523c0`（0x5523C0）が entry の重みベクトルと係数コンテナの積（行列ベクトル積）を計算する。 [確定(命令)]（group の重み数と境界は実ファイルで全件パース一致）
- **本数の供給元のまとめ**: UI スライダ 90 本（うちモーフ有効 84 本 = Shape 55 + Tone 29）はビルダー `FUN_005ca010` の 90 call site が供給。モーフ配列の要素数 50/30/50/0 は EGM/EGT ヘッダと `si.ctl` ヘッダ、モーフ control 数 56/26/33 は `si.ctl` が供給。GMST はラベル文字列のみ。 [確定(命令)]

#### 3.3 スライダ適用の入り口（実関数）

- 毎 tick の chargen 処理 `FUN_005cdef0`（0x5CDEF0）は末尾 `0x5ce547 mov ecx,edi; 0x5ce549 call 0x5c9ba0` で `FUN_005c9ba0`（0x5C9BA0）を呼び、16 pane（`menu+0x40..+0x90`）に対し `FUN_005c9ab0`（0x5C9AB0）を実行する。
- `FUN_005c9ab0`（0x5C9AB0）は pane の子リストを走査し、`GetFloat(tile,0xFC2) == 1.0 (0xA2F948)` の行（スライダ）で `user0 (0xFAE)` と `user10 (0xFB8)` を比較。**不一致なら** `user6 (0xFB4)` を丸めて `FUN_005c6390(menu, tileId)` を呼ぶ（`0x5c9b17..0x5c9b2b`）。さらに `user8 (0xFB6) == 1.0` ならフラグを立てて `0x5c9b67 call 0x5c7800` + `0x5c9b6c call 0x5c2f20`、最後に `0x5c9b80 call 0x5c6af0` で連動する他スライダの値を更新する。
- **`FUN_005c6390`（0x5C6390）**（スライダ変更の適用本体）:
  1. プレイヤ NPC の現在係数ブロックを `FUN_00521a10` で取得し、`FUN_00552990(race+0x29c, ...)` で RACE 既定との合成ブロックをローカルに作る（`0x5c6415..0x5c6442`）。
  2. `user0`（0..1 の UI 値）を制御値へ変換: selector `user8` を読む（`0x5c64e7..0x5c6504`）。`user8 == 0`（Shape）は RACE+0xa0 / RACE+0xa4 の clamp 値を使う分岐（`0x5c64f6 jne` の fallthrough）、`user8 != 0`（Tone）は `((user0-0)/1)*20.0 - 10.0`（定数 `0xA46E48=20.0`, `0xA3F3E8=10.0`）。
  3. `user7 (0xFB5) - 1.0` を整数化した control index、`user8` を selector、`0` を第3引数として **`FUN_005539e0(localBlock, selector, 0, controlIndex, targetValue)`** を呼ぶ（`0x5c65a1..0x5c65c0`）。
  4. 変更後のローカルブロックを NPC の係数ブロックへ書き戻す（`FUN_005221c0` / `FUN_00552c10` / `FUN_00552990` 経由、`0x5c65e3..0x5c6633`）。続いて `user8 == 0` のとき actor の顔モデルノード（`FaceGenHair` 名を含む 2 モデル）へ `FUN_00558840` を呼んで EGM 頂点変位を即時適用する（`0x5c6390` 内 `0x...` 逆コンパイル行 331600 の `FUN_00558840`）。最後に `user10 (0xFB8)` を更新する（同関数末尾の `GetFloat`/`SetFloat`）。
- **`FUN_005539e0`（0x5539E0）**（係数ブロックの更新）:
  - `param_1`=係数ブロック（4×24 B コンテナ）、`param_2`=selector（0=Shape, 1=Tone）、`param_3`=0、`param_4`=`controlIndex`、`param_5`=`targetValue`。
  - 実コンテナ index `k = param_3 + param_2*2`（Shape 0 = FGGS 用コンテナ 0、Tone 2 = FGTS 用コンテナ 2）。
  - 現在値 `FUN_005538f0(block, selector, 0, index)`（0x5538F0）: `FUN_0054f6c0(global+0x88+k*0x10, index)` で `si.ctl` の control entry を取り、`FUN_005523c0(entry, block+k*0x18)` で control の現在値を得る。`si.ctl` の group 数（56/33）で index を範囲チェック。
  - 差分 `param_5 - current` を作り、`FUN_00552310`（0x552310、vector × delta）→ `FUN_00551da0`（0x551DA0、加算）で係数コンテナを更新する。 [部分確定(線形代数の細部は逆コンパイル引数の一部を objdump で補完)]

---

### 4. スライダ値から頂点変位までの段数（関数単位） [確定(命令)] / [部分確定]

```text
段   関数(addr)                     役割
0    RaceSexMenu スライダ UI        ドラッグ: FUN_005c3be0 (0x5c3be0) が marker の user9 を書き、
     (XML horiz_floating_scroll)    XML _value_scrolled_to が bar.user7 → item.user0 を計算（v684 既測）
1    FUN_005cdef0 (0x5cdef0)        毎 tick 末尾 0x5ce547 で FUN_005c9ba0 を呼ぶ
2    FUN_005c9ba0 (0x5c9ba0)        16 pane を順に FUN_005c9ab0 に渡す
3    FUN_005c9ab0 (0x5c9ab0)        user0 != user10 を検出。user6 を丸めて tile を引き、
                                   FUN_005c6390(menu, tileId) 呼出。user8==1 で FUN_005c7800/0x5c2f20。
4    FUN_005c6390 (0x5c6390)        NPC 係数ブロック生成 (FUN_005221c0/FUN_00552990)、
                                   UI 値→制御値変換（Shape: RACE+0xa0/+0xa4 clamp、Tone: 20x-10）、
                                   user7/user8 から control index/selector を取り FUN_005539e0 呼出、
                                   結果を NPC ブロックへ書戻し、Shape は FUN_00558840 を直接呼ぶ
5    FUN_005539e0 (0x5539e0)        si.ctl control entry の現在値 (FUN_005538f0→FUN_0054f6c0
                                   + FUN_005523c0) と target の差分を FUN_00552310/FUN_00551da0 で
                                   係数コンテナ (FGGS/FGGA/FGTS 相当) に加算
6    FUN_00558840 (0x558840)        EGM 頂点変位適用。EGM の mode 配列を走査し、
                                   fVar4 = coeff[slot] * param_4 * EGM mode scale;
                                   vertex += int16_delta[x,y,z] * fVar4（0x...逆コンパイル 256969..257012）。
                                   EGM 未ロードなら FUN_00558770→FUN_006f0a00 (0x6f0a00) で遅延ロード。
7    (テクスチャ側) FUN_00557e60 (0x557e60)  EGT の 50 mode × s8 RGB を係数で合成し顔テクスチャ画素へ反映。
                                   EGT 遅延ロードは FUN_00557bb0→FUN_006efa20 (0x6efa20)。
     (メッシュ側) FUN_00559330 (0x559330)    TRI を FUN_006f4b50 (0x6f4b50) で読み、V/Q/T/Md/Ms/K と
                                   stat 頂点 (FUN_00556800 / FUN_006f1080 / FUN_006f10a0) を構築。
     (プレビュー再構築) FUN_005c7800 (0x5c7800) → FUN_005551c0 (0x5551c0) →
                                   EGM パーツごとに FUN_00558840、テクスチャは FUN_00557e60。
```

- 係数→頂点変位の式（`FUN_00558840` の逆コンパイル実測、`docs/Oblivion_decompiled.c:256969-257012`）:
  - `fVar4 = coeff_data[idx*stride] * param_4 * EGM_entry_scale`（`0x3f800000=1.0` が `param_4` に渡る経路: `FUN_00559870`/`FUN_005c...`）。
  - `vertex.x += (float)(int16)delta.x * fVar4`、`y += delta.y * fVar4`、`z += delta.z * fVar4`（`psVar18[0..2]` は s16 3 連）。
  - EGM の mode 配列は `model+8` の先頭構造にあり、`uStack_50=0,1` / `uStack_74=0,0x10` の 2×2 ループで対象スロットを走査する（`local_6c` 個の頂点）。 [確定(命令)]
- EGM ローダ `FUN_00558770`（0x558770、内部 `0x558806 call 0x6f0a00`）は `FUN_00558840`（未ロード時）と `FUN_00559190` から呼ばれる。EGT ローダ `FUN_00557bb0`（0x557bb0、内部 `0x557c46 call 0x6efa20`）は `FUN_00557c80` から。TRI ローダ `FUN_00559330` は `0x5595e3 call 0x6f4b50`。 [確定(命令)]
- 補助: `FUN_005c7070`（0x5c7070、Age/Complexion 適用）は `FUN_00553b30`/`FUN_00555a00` で係数ブロックの 2×2 セルを更新し、`FUN_005551c0` と `FUN_00558840` で再適用する。`FUN_005c7800` は係数ブロックを RACE+NPC から再構成し `FUN_005551c0` で顔モデルを再構築する経路（呼出元は `FUN_005c9ab0` の `user8==1` 検出）。 [確定(命令)]

---

## 陰性対照

### NC-1: FGGS/FGGA のバイト長 vs スライダ（モード/コントロール）本数 × 要素サイズ

対象 = AdamusPhillida `0x0002FB2B`（Imperial）の 1 体。 [確定(命令)]

```text
タグ   実バイト長  要素サイズ  実要素数  実バイト長/4
FGGS       200 B      4 B        50        50
FGGA       120 B      4 B        30        30
FGTS       200 B      4 B        50        50

突き合わせ A（FaceGen モード数 × 4B）:
  FGGS: EGM S=50, si.ctl header 0x10=50 → 50*4 = 200 B  一致 PASS
  FGGA: EGM A=30, si.ctl header 0x14=30 → 30*4 = 120 B  一致 PASS
  FGTS: EGT S=50, si.ctl header 0x18=50 → 50*4 = 200 B  一致 PASS

突き合わせ B（chargen UI スライダ本数 × 4B）:
  Shape スライダ 55 本 → 55*4 = 220 B ≠ 200 B（FGGS）  不一致
  Tone スライダ 29 本  → 29*4 = 116 B ≠ 200 B（FGTS）  不一致
  (UI モーフ有効 84 本 = 55+29 → 84*4 = 336 B ≠ 200/120/200)

突き合わせ C（si.ctl control 本数 × 4B）:
  group0 control 56 本 → 56*4 = 224 B ≠ 200 B
  group1 control 26 本 → 26*4 = 104 B ≠ 120 B
  group2 control 33 本 → 33*4 = 132 B ≠ 200 B
```

- 判定: **実バイト長は「モード数 × 4B」に一致し、「chargen スライダ本数 × 4B」にも「si.ctl control 本数 × 4B」にも一致しない**。FGGS/FGGA/FGTS は 50/30/50 本の FaceGen **基底モード係数**の配列であり、UI の 55/29 本は `si.ctl` control 行列を通じてモード係数へ写される（1 対 1 ではない）。各式の `arth` は python で検算（`50*4=200`, `30*4=120`, `55*4=220`, `29*4=116`, `56*4=224`, `26*4=104`, `33*4=132`）。陰性対照として、FGGS/FGGA の長さを UI スライダ本数と誤って同一視する仮説は**否定**された。 [確定(命令)(negative)]

### NC-2: Khajiit 1 体と Imperial 1 体の FNAM / FGTS 差

対象: Khajiit Abhuki `0x000389B8` と Imperial AdamusPhillida `0x0002FB2B`。 [確定(命令)]

```text
項目            Khajiit Abhuki 0x389B8        Imperial AdamusPhillida 0x2FB2B
RNAM           0x000223C7 (Khajiit)            0x00000907 (Imperial)
FNAM           23380 = 0x5B54                  13710 = 0x358E
RACE SNAM      0x5B54 (Khajiit 0x223C7)        0x358E (Imperial 0x907)
FGTS 長さ       200 B / 50 floats                200 B / 50 floats
FGTS 先頭4値    2.959997 -0.670646 1.168406 -3.359558   -1.262023 -1.794820 -1.651039 -0.363639
FGTS min/max   -3.3596 / 2.9600                -2.3067 / 4.0208
FGTS 差        50/50 要素が |差|>1e-6（最大差 4.222020）で不一致（同一値ではない）
（参考）FGGS   50/50 要素差>1e-6（最大差 4.294047） / 50 floats
（参考）FGGA   30/30 要素差>1e-6（最大差 2.432017） / 30 floats
```

- 判定: FNAM は Khajiit と Imperial で異なり、それぞれの RACE SNAM と一致する（`0x5B54` vs `0x358E`）。FGTS は両者とも 200 B / 50 f32 で長さは同じだが、中身の **50/50 要素がすべて異なる**（差は係数値であり、配列長の差ではない）。陰性対照として「FNAM と FGTS は種族で同一」という仮説は**否定**された。 [確定(命令)(negative)]

---

## 判定

```text
条件1  FGGS/FGGA/FGTS/FNAM の長さ・構造を 5 体（Imperial/Khajiit/Argonian 含む）で提示
       → PASS。全 2482 件が 200/120/200/2 B、f32/f32/f32/u16 LE。FCLR は ESM 全体 0 件（不存在）。
条件2  EGM/EGT/TRI を BSA から抽出し、マジック・版・件数・モーフ順序を実測、3 形式差を表化
       → PASS。3 形式とも Oblivion - Meshes.bsa に存在（Oblivion 141/20/85、DLC SI 13/0/1）。
         各ヘッダ値と余長 0 B を実測。モード数 50/30/50/0 と TRI ラベル順を記載。
条件3  EXE の FGGS/FGGA 読み手、スライダ表所在、本数供給元をアドレス付きで提示
       → PASS。読手 FUN_00527e40 (0x52829c/0x5282dc/0x527f1e/0x52839f/0x528480)。
         ラベル=GMST、mapping=ビルダー FUN_005ca010 の 90 call site 即値、control カタログ=si.ctl
         (FUN_00553140→DAT_00b39b80)。UI 90 本（Shape55+Tone29+非モーフ6）。
条件4  beast 種族と人間種族のスライダ本数・対象の対比
       → PASS（差の形を特定）。UI スライダ本数/配置は全種族共通 90 本（ビルダーに race 分岐なし）。
         RACE 変更 FUN_005cda30 は beast 判定 FUN_0052bdb0 を GMST 文字列選択にのみ使用。
         対象は race の head メッシュ/EGM/EGT/TRI で異なる（HeadHuman/HeadKhajiit/HeadArgonian）。
条件5  スライダ値→頂点変位を関数単位で列挙
       → PASS（段 0..7、0x5cdef0→0x5c9ba0/0x5c9ab0→0x5c6390→0x5539e0→0x558840、
         式 vertex += int16_delta * coeff * EGM_scale * param_4）。
陰性対照1  FGGS/FGGA 200/120 B を本数×4 と突合
       → PASS（モード数 50/30×4=200/120 に一致、UI スライダ 55/29×4=220/116 には不一致、
         si.ctl control 56/26×4=224/104 にも不一致。UI と配列は 1:1 でない）。
陰性対照2  Khajiit vs Imperial の FNAM/FGTS 差
       → PASS（FNAM 0x5B54 vs 0x358E、FGTS は 50/50 要素すべて不一致、最大差 4.222020）。
停止条件    BSA に EGM/EGT/TRI の欠落なし → 非該当（全 3 形式を BSA から抽出・検証済み）。
```

- **§3.2 のスライダ表の答案**: 「GMST か静的配列か VA」→ **どれでもない**。ラベル文字列は GMST（実行時 node `0xB38Fxx`〜`0xB393xx`）、スライダの control index/selector はビルダー `FUN_005ca010` の即値、実際の重み行列と control 数 56/26/33 は実行時ロードの `DAT_00b39b80`（`si.ctl`）が供給する。モード数 50/30/50/0 は EGM/EGT と `si.ctl` 両方で一致。 [確定(命令)]
- **§4 の beast 対比**: Khajiit/Argonian と Imperial で **スライダ本数・control index 配置は同一**。異なるのは参照する head メッシュ/EGM/EGT/TRI（頂点数 V、TRI の K/T/Md/Ms、EGM/EGT の基底データ）、RACE.SNAM/FNAM 既定値、各 NPC の FGGS/FGGA/FGTS 係数である。 [確定(命令)]

---

## 未確認

- **U-1**: `FNAM`（NPC+0x1e0, u16）の意味。読み書きは `0x52829c` / `0x5282a9`（ロード）、`0x525a49`（セーブ）、`0x5232c0`→`race+0x2fc`、`0x525f59`→`race+0x2fc` コピー、`0x522174` 比較まで確認。RACE SNAM（RACE+0x2fc。値は 15 種のみ、上記の通り）と同じ型で、NPC 2103/2482 が RACE 既定と一致する。ただし head 生成経路で RACE 値に上書きされる版の位置づけと、0x00/0xFF 等の非既定値の意味は未確定。
- **U-2**: `FCLR` は ESM 全体に 0 件。存在しないタグのため構造は「無し」。もしかすると別ゲーム/別バージョンのタグ（例 Fallout/Skyrim 系）との混同だが、本 ESM には存在しない。
- **U-3**: `si.ctl` 末尾の 314,160 B（4 group の後）の未解読領域。今回の chargen スライダ経路（FUN_00553140 の `+0x8c/+0x90` テーブル）では参照されないことをコード上確認したが、別機能（統計/相関行列等）の可能性は未検証。
- **U-4**: `FUN_005c6390` の逆コンパイルで引数が省略された一部呼び出し（`FUN_005221c0` / `FUN_00552c10` / `FUN_00552990` の書戻し順、および `FUN_005539e0` 内の `FUN_0054f6c0`/`FUN_00552730` の完全な引数）は objdump のレジスタ追跡で概ね補完したが、書戻し先が `NPC+0x108` と `NPC+0x168` のどちらを最終更新するかの厳密な分岐（`FUN_00521a10` の `vt[0x128](0x45)` の戻り値に依存）は `[部分確定]`。
- **U-5**: 非モーフ 6 スライダ（Age, Complexion, Red, Green, Blue, Length）の `FUN_005c93f0` 呼び出しは `param_5=-1, param_6=-1` で渡され、スライダ生成後の `user7`/`user8` は -1+1=0/-1 になる。これらは `FUN_005539e0` を通らず、Age/Complexion は `FUN_005c7070`、Hair RGB は `FUN_005c5c30`、Length は `FUN_005c50a0`/関連側で処理される（v666/v684 既測の一部）。本裁定では chargen の FaceGen モーフ経路に限定した。
- **U-6**: `0x5c7800` が Texture (user8=1 / Tone) の変更でも呼ばれる理由（顔テクスチャ再合成の一部か、顔モデル全体の再構築か）。`FUN_005c9ab0` の `user8==1.0` 条件（`0xA2F948=1.0`）は実測したが、downstream の描画用途は未確認。

---

## 次

1. `FNAM`/RACE `SNAM` u16 の意味（顔色/肌トーン/顔テクスチャ種別等）を、消費側の `FUN_00525a70` / `FUN_0052cd50` / `FUN_00523220` の呼び出し文脈から別チケットで確定する。
2. `si.ctl` 末尾 314,160 B の構造と、TRI `Md`/`Ms`（表情・視線）の実行時適用経路（`BSFaceGenMorphDataHead/Hair` 系）を別チケットで追う。
3. `FUN_005c7800` の Tone 変更時呼び出しの描画上の理由と、`FUN_00558840` の `param_4`/`param_5` の各呼び出し元（`FUN_005c6390` / `FUN_005c7070` / `FUN_00527860`）での重み・アルファ値を確定する。

---

### 付録: 実行コマンドと出力の所在

```text
python3 /tmp/opencode/v928_esm2.py
  → NPC_ 2482、FGGS 200/2482、FGGA 120/2482、FGTS 200/2482、FCLR 0、FNAM 2/2482 を確認。
  出力: /tmp/opencode/v928_npc.pkl

python3 /tmp/opencode/v928_bsa.py | tee /tmp/opencode/v928_bsa_out.txt
  → Oblivion - Meshes.bsa から 3 種族の EGM/EGT/TRI を /tmp/opencode/v928_bsa/ へ抽出、
    ヘッダ・V/S/A/R/C/T/Q/Md/Ms/K・末尾残余 0 B を検証。

python3 - <<'EOF' (抽出ファイルの sha256・先頭値確認)
  → 上記 §2 の表の sha256 先頭 16 桁、mode0_scale / first RGB / V+K 一致を確認。

objdump_text.txt / docs/Oblivion_decompiled.c の参照:
  FUN_00527e40 0x527e40 (TESNPC ローダ): 0x527f1e FGGA / 0x5282dc FGGS / 0x52839f FGTS /
    0x52829c FNAM / 0x5283e1 サイズ>>2 / 0x528480 FUN_005528f0(NPC+0x108→+0x168)
  FUN_00521a10 0x521a10、FUN_005221c0 0x5221c0、FUN_00552990 0x552990
  FUN_00553140 0x553140 (si.ctl ロード、global DAT_00b39b80=0xB39B80)、FUN_00553550 0x553550
  FUN_0054f6c0 0x54f6c0、FUN_005523c0 0x5523c0、FUN_00552310 0x552310、FUN_00551da0 0x551da0
  FUN_005538f0 0x5538f0、FUN_005539e0 0x5539e0、FUN_00558840 0x558840
  FUN_00558770 0x558770 (EGM→0x6f0a00)、FUN_00557bb0 0x557bb0 (EGT→0x6efa20)、
  FUN_00557e60 0x557e60、FUN_00559330 0x559330 (TRI→0x6f4b50)
  FUN_005ca010 0x5ca010 (90 sliders / 90 calls to 0x5c93f0)、FUN_005c93f0 0x5c93f0
  FUN_005cdef0 0x5cdef0、FUN_005c9ba0 0x5c9ba0、FUN_005c9ab0 0x5c9ab0、FUN_005c6390 0x5c6390
  FUN_005c6af0 0x5c6af0、FUN_005c7070 0x5c7070、FUN_005c7800 0x5c7800、FUN_005551c0 0x5551c0
```
