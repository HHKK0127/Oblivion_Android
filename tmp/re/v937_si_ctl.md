id: v937
title: v937 — FaceGen\si.ctl の全構造・55 Shape / 29 Tone 全表・50/30/50 吸収箇所（Lane AE）
claim: 記号: [確定(命令)] = EXE 命令列/実測値で確認、[確定(データ)] = ESM/BSA/XML 実データで確認、[部分確定] = 一部未確認、[推測] = 根拠弱、[未確認] = 未確定。
status: confirmed
kind: 確定
targets: 0x3226, 0x5ec1, 0x5ec5, 0x416e, 0x3064, 0x3145, 0x4172, 0x4252, 0x4330, 0x4cb30, 0x5cfb, 0x5de0
evidence: 確定(命令), 確定(データ), 確定(XML), 部分確定, 推測
created: 2026-12-16
split: none
claims:
  - {target: 0x529f5, status: hypothesis, text: "entry size = 0x529f5 = 338421 B（compressed フラグなし）, BSA offset = 6708535 = 0x665d37, BSA flags = 0x703"}
  - {target: 0x0000, status: hypothesis, text: "0x0000        0x20       ヘッダ（magic + 6 dword）"}
  - {target: 0x0020, status: hypothesis, text: "0x0020        0x3206       group0: u32 count=56（4 B）+ 56 レコード（12,802 B）  [0x0020..0x3226)"}
  - {target: 0x3226, status: hypothesis, text: "0x3226        0x0f48       group1: u32 count=26（4 B）+ 26 レコード（3,908 B）  [0x3226..0x416e)"}
  - {target: 0x416e, status: hypothesis, text: "0x416e        0x1d53       group2: u32 count=33（4 B）+ 33 レコード（7,503 B）  [0x416e..0x5ec1)"}
  - {target: 0x5ec1, status: hypothesis, text: "0x5ec1        0x0004       group3: u32 count=0（4 B）                           [0x5ec1..0x5ec5)"}
  - {target: 0x5ec5, status: hypothesis, text: "0x5ec5        0x4cb30      tail 314,160 B（FUN_006ee270 が読む。§1.4）"}
  - {target: 0x20, status: hypothesis, text: "合計: 0x20 + (0x3206+0xf48+0x1d53+4) + 0x4cb30 = 32 + 24,229 + 314,160 = 338,421 B"}
  - {target: 0x00, status: hypothesis, text: "#### 1.2 ヘッダ（0x00..0x1f、6 dword は `FUN_006ed850` が読む） [確定(命令)]"}
  - {target: 0x00, status: hypothesis, text: "0x00    char[8]     \"FRCTL001\"            0x6ed8df..0x6ed8e8: FUN_00414500 で文字列生成 → 0x6f6110 で照合"}
  - {target: 0x08, status: hypothesis, text: "0x08    u32         0x7745c425 (=2001060901) Geometry Basis Version（EGM の version=2001060901 と一致）。FUN_006ed850: 0x18 B リード後 obj+0x00 へ（0x6ed972..0x6ed97e）"}
  - {target: 0x0c, status: hypothesis, text: "0x0c    u32         0x00000051 (=81)       Texture Basis Version（EGT の TextureBasisVersion=81 と一致）。同 obj+0x04 へ（0x6ed980..0x6ed988）"}
  - {target: 0x10, status: hypothesis, text: "0x10    u32         50 (0x32)             group0 の重み数 M0 / obj+0xd9c"}
  - {target: 0x14, status: hypothesis, text: "0x14    u32         30 (0x1e)             group1 の重み数 M1 / obj+0xda0"}
  - {target: 0x18, status: hypothesis, text: "0x18    u32         50 (0x32)             group2 の重み数 M2 / obj+0xda4"}
  - {target: 0x1c, status: hypothesis, text: "0x1c    u32         0                      group3 の重み数 M3 / obj+0xda8"}
  - {target: 0x20, status: hypothesis, text: "0x20    u32         56 (0x38)             group0 control 数（直後から 56 レコード）"}
  - {target: 00553140, status: hypothesis, text: "- パーサ経路: `FUN_00553140`（0x553140）が 0x5531b6 で長さ 0xe・文字列ポインタ `0xa64898`（\"FaceGen\\\\si.ctl\"）を用意し、0x5531f3 `call 0x6ed850`（0x6ed850）へ渡す。0x6ed850 は 0x6ed8e8 `FUN_006f6110` で \"FRCTL001\" を構築し、0x6ed937..0x6ed944 で 0x18 B をリード（`push 0x18; push 1` → `FUN_006f5e50`）、0x6ed9ab `call 0x6ef020` で 4 グループを読み、0x6ed9c2 `call 0x6ee270` で tail を読む。結果のオブジェクトは 0x55359e `mov ds:0xb39b80,eax` でグローバル `DAT_00b39b80` に格納（遅延初期化は `FUN_00553550` @0x553550、0x553599 `call 0x553140`）。 [確定(命令)]"}
  - {target: 006ef020, status: hypothesis, text: "- パーサ `FUN_006ef020`（0x6ef020）:"}
  - {target: 0x6ef03e, status: hypothesis, text: "- グループ先頭で u32 count を 4 B リード（0x6ef03e..0x6ef047）。count 回ループ（0x6ef0ea）。"}
  - {target: 0x6ef1a9, status: hypothesis, text: "- レコードごとに: **u32 count の直後から `M_g` 個の f32 LE**（M は §1.2 の group ごとのモード数）をベクタへリード（0x6ef1a9: `push M; push 4; push data`）。続いて **u32 label_len** を 4 B リード（0x6ef1bd..0x6ef1cb）、**label_len バイトのラベル文字列**をリード（0x6ef24f 以降）。NUL 終端なし。"}
  - {target: 0x34, status: hypothesis, text: "- ランタイム entry は 0x34 B（`0x54f6f0: imul eax,eax,0x34`、`0x54f6ad` の除算マジックも /0x34）。entry+0x00=1、entry+0x04=M_g、entry+0x0c..+0x17=重み vector<float>（12 B）、entry+0x18..=std::string（0x1c B）。 [確定(命令)]"}
  - {target: 0x0020, status: hypothesis, text: "0      0x0020     56     50   0x0024     0x3226   12,802 B      220..238（avg 228.607）         16..34"}
  - {target: 0x3226, status: hypothesis, text: "1      0x3226     26     30   0x322a     0x416e    3,908 B      143..157（avg 150.308）         19..33"}
  - {target: 0x416e, status: hypothesis, text: "2      0x416e     33     50   0x4172     0x5ec1    7,503 B      219..234（avg 227.364）         15..30"}
  - {target: 0x5ec1, status: hypothesis, text: "3      0x5ec1      0      0   0x5ec5     0x5ec5        0 B      -                               -"}
  - {target: 006ed850, status: hypothesis, text: "`FUN_006ed850` は group3 の後、0x6ed9c2 で `FUN_006ee270`（0x6ee270）を呼び、引数 `param_3` に obj+0xd9c のモード数配列（[50,30,50,0]）を渡す。`FUN_006ee270` は **モード数 [0]=50 と [2]=50 だけを使い**、tail を次の 3 ブロックで読み切る（`param_1` 側の配列へ格納）。これは `facegen-sdk-fileformats.md` の CTL 節（27-150 行）にある「<PrtOffLinCtrls>×5」「<OffLinCtrl>×20」「<density>×5」のサイズ・フィールド構成と 1 B の残りもなく一致する。 [確定(命令)]（読込・サイズ・パーサ）/ [確定(仕様照合)]（フィールド意味）"}
  - {target: 0x6ee2ba, status: hypothesis, text: "→ 20 × 204 = 4,080 B（0x6ee2ba..0x6ee39d の 5×2×2 ループ）"}
  - {target: 0x6ee3a1, status: hypothesis, text: "→ 20 × 404 = 8,080 B（0x6ee3a1..0x6ee4a6 の 5 ループ）"}
  - {target: 0x6ee4a6, status: hypothesis, text: "→ 5 × 60,400 = 302,000 B（0x6ee4a6.. の 5 ループ、iVar4 = 50+50 = 100）"}
  - {target: 0x4cb30, status: hypothesis, text: "合計: 4,080 + 8,080 + 302,000 = 314,160 B（= 0x4cb30、ファイル末尾 0x5ec5+0x4cb30=0x529f5 に厳密一致）"}
  - {target: 00553140, status: hypothesis, text: "- tail は `FUN_00553140` の初期化で読み込まれ、`FUN_006ee270` がオブジェクト内の配列（+0x268/+0x4e8/+0x50c/+0x510 等）へ格納する。各配列の実行時消費関数（どの関数がこの密度分布を引くか）は本レーンでは未確認（§未確認）。 [確定(命令)]（読込事実）/ [未確認]（実行時消費）"}
  - {target: 0x5ec5, status: hypothesis, text: "- 陰性対照として、tail を無視した長さ 0x5ec5 ではファイル全長 338,421 B に 314,160 B 不足する。逆に tail を 4 B×整数と見るだけでは 50/100 の多重配列を説明できない。 [確定(命令)]"}
  - {target: 005c93f0, status: hypothesis, text: "- 注: `FUN_005c93f0` は morph slider（control index != -1）で `FUN_005c6860` を呼び、アクターの現在の顔係数から初期値をシードする（固定既定値ではない）。`user1` 開始値は `FUN_005c93f0` が 0.0 を書く（0x5c94d7 `fldz` → 0x5c94e4 SetFloat 0xfaf）。 [確定(命令)]"}
  - {target: 0xFF0, status: hypothesis, text: "- **xdefault（trait 0xFF0）**: builder 呼び出しの `param_7=1` の行に限り `FUN_005c93f0` が `0xFF0 = 2.0`（EXE `[0xa379b4]` = `0x40000000` = 2.0f）を書く（0x5c9602..0x5c9619）。これは 0..1 の外側の値。該当は **15 本**（Shape 9 ペインの先頭 + Tone 6 ペインの先頭）。v928 の「12 件」は実測 15 件に訂正。 [確定(命令)]"}
  - {target: 005c6390, status: hypothesis, text: "- Tone の UI→係数変換（`FUN_005c6390`）は `((user0-0)/1)*20.0 - 10.0`（EXE `[0xa46e48]` = double 20.0、`[0xa3f3e8]` = double 10.0）で、**Tone の目標係数は -10..+10**。Shape は `RACE+0xa0`/`+0xa4` の clamp 値を使う分岐で、0..1 固定ではない。 [確定(命令)]（定数実測）/ [部分確定]（RACE clamp 細部は v928 記載）"}
  - {target: 0x5cacca, status: hypothesis, text: "| 1 | 0x5cacca | General(Face) | 19 | 0x110a (231) | 2.0 | Face - brow-nose-chin ratio | sFacebrow | Face brow/nose/chin ratio | -0.697708..0.282981 |"}
  - {target: 0x5cacf0, status: hypothesis, text: "| 2 | 0x5cacf0 | General(Face) | 20 | 0x11f1 (238) | - | Face - forehead-sellion-nose ratio | sFaceforehead | Face forehead/sellion/nose ratio | -0.360177..0.247045 |"}
  - {target: 0x5cad16, status: hypothesis, text: "| 3 | 0x5cad16 | General(Face) | 21 | 0x12df (224) | - | Face - heavy / light | sFaceheavy | Face heavy/light | -0.685220..0.650037 |"}
  - {target: 0x5cad3c, status: hypothesis, text: "| 4 | 0x5cad3c | General(Face) | 22 | 0x13bf (224) | - | Face - round / gaunt | sFaceround | Face round/gaunt | -0.246051..0.384174 |"}
  - {target: 0x5cad62, status: hypothesis, text: "| 5 | 0x5cad62 | General(Face) | 23 | 0x149f (222) | - | Face - thin / wide | sFacethin | Face thin/wide | -0.676163..0.256761 |"}
  - {target: 0x5cadad, status: hypothesis, text: "| 6 | 0x5cadad | Brow | 0 | 0x24 (227) | 2.0 | Brow Ridge - high / low | sBrowRidge | Brow Ridge high/low | -0.461466..0.318547 |"}
  - {target: 0x5cadd3, status: hypothesis, text: "| 7 | 0x5cadd3 | Brow | 1 | 0x107 (232) | - | Brow Ridge Inner - up / down | sBrowRidgeInner | Brow Ridge Inner up/down | -0.362246..0.556108 |"}
  - {target: 0x5cadf9, status: hypothesis, text: "| 8 | 0x5cadf9 | Brow | 2 | 0x1ef (232) | - | Brow Ridge Outer - up / down | sBrowRidgeOuter | Brow Ridge Outer up/down | -0.433383..0.510457 |"}
  - {target: 0x5cae44, status: hypothesis, text: "| 9 | 0x5cae44 | Cheeks | 3 | 0x2d7 (227) | 2.0 | Cheekbones - low / high | sCheekboneslow | Cheekbones low/high | -0.305583..0.333043 |"}
  - {target: 0x5cae6a, status: hypothesis, text: "| 10 | 0x5cae6a | Cheeks | 4 | 0x3ba (237) | - | Cheekbones - shallow / pronounced | sCheekbonesshallow | Cheekbones shallow/pronounced | -0.357444..0.428350 |"}
  - {target: 0x5cae90, status: hypothesis, text: "| 11 | 0x5cae90 | Cheeks | 5 | 0x4a7 (228) | - | Cheekbones - thin / wide | sCheekbonesthin | Cheekbones thin/wide | -0.394289..0.592740 |"}
  - {target: 0x5caeb6, status: hypothesis, text: "| 12 | 0x5caeb6 | Cheeks | 6 | 0x58b (229) | - | Cheeks - concave / convex | sCheeksconcave | Cheeks concave/convex | -0.439605..0.383055 |"}
  - {target: 0x5caedc, status: hypothesis, text: "| 13 | 0x5caedc | Cheeks | 7 | 0x670 (226) | - | Cheeks - round / gaunt | sCheeksround | Cheeks round/gaunt | -0.350628..0.338740 |"}
  - {target: 0x5caf27, status: hypothesis, text: "| 14 | 0x5caf27 | Chin | 8 | 0x752 (229) | 2.0 | Chin - forward / backward | sChinforward | Chin forward/backward | -0.260445..0.437894 |"}
  - {target: 0x5caf4d, status: hypothesis, text: "| 15 | 0x5caf4d | Chin | 9 | 0x837 (232) | - | Chin - pronounced / recessed | sChinpronounced | Chin pronounced/recessed | -0.267772..0.451869 |"}
  - {target: 0x5caf73, status: hypothesis, text: "| 16 | 0x5caf73 | Chin | 10 | 0x91f (230) | - | Chin - retracted / jutting | sChinretracted | Chin retracted/jutting | -0.266864..0.402314 |"}
  - {target: 0x5caf99, status: hypothesis, text: "| 17 | 0x5caf99 | Chin | 11 | 0xa05 (225) | - | Chin - shallow / deep | sChinshallow | Chin shallow/deep | -0.244144..0.440117 |"}
  - {target: 0x5cafbf, status: hypothesis, text: "| 18 | 0x5cafbf | Chin | 12 | 0xae6 (224) | - | Chin - small / large | sChinsmall | Chin small/large | -0.366275..0.285880 |"}
  - {target: 0x5cafe5, status: hypothesis, text: "| 19 | 0x5cafe5 | Chin | 13 | 0xbc6 (223) | - | Chin - tall / short | sChintall | Chin tall/short | -0.300711..0.301843 |"}
  - {target: 0x5cb00b, status: hypothesis, text: "| 20 | 0x5cb00b | Chin | 14 | 0xca5 (222) | - | Chin - wide / thin | sChinwide | Chin wide/thin | -0.232297..0.566238 |"}
  - {target: 0x5cb056, status: hypothesis, text: "| 21 | 0x5cb056 | Eyes | 15 | 0xd83 (220) | 2.0 | Eyes - down / up | sEyesdown | Eyes down/up | -0.349813..0.412419 |"}
  - {target: 0x5cb07c, status: hypothesis, text: "| 22 | 0x5cb07c | Eyes | 16 | 0xe5f (224) | - | Eyes - small / large | sEyessmall | Eyes small/large | -0.237015..0.493974 |"}
  - {target: 0x5cb0a2, status: hypothesis, text: "| 23 | 0x5cb0a2 | Eyes | 17 | 0xf3f (232) | - | Eyes - tilt inward / outward | sEyestilt | Eyes tilt inward/outward | -0.496927..0.266898 |"}
  - {target: 0x5cb0c8, status: hypothesis, text: "| 24 | 0x5cb0c8 | Eyes | 18 | 0x1027 (227) | - | Eyes - together / apart | sEyestogether | Eyes together/apart | -0.271391..0.516672 |"}
  - {target: 0x5cb113, status: hypothesis, text: "| 25 | 0x5cb113 | Forehead | 24 | 0x157d (228) | 2.0 | Forehead - small / large | sForeheadsmall | Forehead small/large | -0.449847..0.513012 |"}
  - {target: 0x5cb139, status: hypothesis, text: "| 26 | 0x5cb139 | Forehead | 25 | 0x1661 (227) | - | Forehead - tall / short | sForeheadtall | Forehead tall/short | -0.315538..0.379828 |"}
  - {target: 0x5cb15f, status: hypothesis, text: "| 27 | 0x5cb15f | Forehead | 26 | 0x1744 (234) | - | Forehead - tilt forward / back | sForeheadtilt | Forehead tilt forward/back | -0.193907..0.535865 |"}
  - {target: 0x5cb1aa, status: hypothesis, text: "| 28 | 0x5cb1aa | Jaw | 27 | 0x182e (229) | 2.0 | Jaw - retracted / jutting | sJawretracted | Jaw retracted/jutting | -0.266864..0.402314 |"}
  - {target: 0x5cb1d0, status: hypothesis, text: "| 29 | 0x5cb1d0 | Jaw | 28 | 0x1913 (221) | - | Jaw - wide / thin | sJawwide | Jaw wide/thin | -0.217941..0.375242 |"}
  - {target: 0x5cb1f6, status: hypothesis, text: "| 30 | 0x5cb1f6 | Jaw | 29 | 0x19f0 (229) | - | Jaw-Neck slope high / low | sJawNeck | Jaw-Neck slope high/low | -0.365286..0.582950 |"}
  - {target: 0x5cb21c, status: hypothesis, text: "| 31 | 0x5cb21c | Jaw | 30 | 0x1ad5 (230) | - | Jawline - concave / convex | sJawline | Jawline concave/convex | -0.335302..0.395447 |"}
  - {target: 0x5cb267, status: hypothesis, text: "| 32 | 0x5cb267 | Mouth | 31 | 0x1bbb (226) | 2.0 | Mouth - drawn / pursed | sMouthdrawn | Mouth drawn/pursed | -0.264819..0.253036 |"}
  - {target: 0x5cb28d, status: hypothesis, text: "| 33 | 0x5cb28d | Mouth | 32 | 0x1c9d (223) | - | Mouth - happy / sad | sMouthhappy | Mouth happy/sad | -0.245039..0.555537 |"}
  - {target: 0x5cb2b3, status: hypothesis, text: "| 34 | 0x5cb2b3 | Mouth | 33 | 0x1d7c (222) | - | Mouth - high / low | sMouthhigh | Mouth high/low | -0.319668..0.390310 |"}
  - {target: 0x5cb2d9, status: hypothesis, text: "| 35 | 0x5cb2d9 | Mouth | 34 | 0x1e5a (236) | - | Mouth - Lips deflated / inflated | sMouthlipsdeflated | Mouth lips deflated/inflated | -0.359420..0.318850 |"}
  - {target: 0x5cb2ff, status: hypothesis, text: "| 36 | 0x5cb2ff | Mouth | 35 | 0x1f46 (230) | - | Mouth - Lips large / small | sMouthlipslarge | Mouth lips large/small | -0.338444..0.287067 |"}
  - {target: 0x5cb325, status: hypothesis, text: "| 37 | 0x5cb325 | Mouth | 36 | 0x202c (237) | - | Mouth - lips puckered / retracted | sMouthlipspuckered | Mouth lips puckered/retracted | -0.283866..0.342754 |"}
  - {target: 0x5cb34b, status: hypothesis, text: "| 38 | 0x5cb34b | Mouth | 37 | 0x2119 (234) | - | Mouth - protruding / retracted | sMouthprotruding | Mouth protruding/retracted | -0.397339..0.337736 |"}
  - {target: 0x5cb371, status: hypothesis, text: "| 39 | 0x5cb371 | Mouth | 38 | 0x2203 (226) | - | Mouth - tilt up / down | sMouthtilt | Mouth tilt up/down | -0.364107..0.371367 |"}
  - {target: 0x5cb397, status: hypothesis, text: "| 40 | 0x5cb397 | Mouth | 39 | 0x22e5 (232) | - | Mouth - underbite / overbite | sMouthunderbite | Mouth underbite/overbite | -0.345267..0.368549 |"}
  - {target: 0x5cb3bd, status: hypothesis, text: "| 41 | 0x5cb3bd | Mouth | 40 | 0x23cd (238) | - | Mouth-Chin distance - short / long | sMouthChin | Mouth-Chin distance short/long | -0.483899..0.282700 |"}
  - {target: 0x5cb408, status: hypothesis, text: "| 42 | 0x5cb408 | Nose | 41 | 0x24bb (232) | 2.0 | Nose - bridge shallow / deep | sNosebridgeshallow | Nose bridge shallow/deep | -0.368954..0.338034 |"}
  - {target: 0x5cb42e, status: hypothesis, text: "| 43 | 0x5cb42e | Nose | 42 | 0x25a3 (230) | - | Nose - bridge short / long | sNosebridgeshort | Nose bridge short/long | -0.414199..0.356508 |"}
  - {target: 0x5cb454, status: hypothesis, text: "| 44 | 0x5cb454 | Nose | 43 | 0x2689 (220) | - | Nose - down / up | sNosedown | Nose down/up | -0.234390..0.482928 |"}
  - {target: 0x5cb47a, status: hypothesis, text: "| 45 | 0x5cb47a | Nose | 44 | 0x2765 (225) | - | Nose - flat / pointed | sNoseflat | Nose flat/pointed | -0.419811..0.253232 |"}
  - {target: 0x5cb4a0, status: hypothesis, text: "| 46 | 0x5cb4a0 | Nose | 45 | 0x2846 (233) | - | Nose - nostril tilt down / up | sNosenostriltilt | Nose nostril tilt down/up | -0.383506..0.318772 |"}
  - {target: 0x5cb4c6, status: hypothesis, text: "| 47 | 0x5cb4c6 | Nose | 46 | 0x292f (233) | - | Nose - nostrils small / large | sNosenostrilssmall | Nose nostrils small/large | -0.292452..0.376343 |"}
  - {target: 0x5cb4ec, status: hypothesis, text: "| 48 | 0x5cb4ec | Nose | 47 | 0x2a18 (231) | - | Nose - nostrils wide / thin | sNosenostrilswide | Nose nostrils wide/thin | -0.388527..0.322873 |"}
  - {target: 0x5cb512, status: hypothesis, text: "| 49 | 0x5cb512 | Nose | 48 | 0x2aff (234) | - | Nose - region concave / convex | sNoseregion | Nose region concave/convex | -0.291826..0.339815 |"}
  - {target: 0x5cb538, status: hypothesis, text: "| 50 | 0x5cb538 | Nose | 49 | 0x2be9 (228) | - | Nose - sellion down / up | sNoseselliondown | Nose sellion down/up | -0.354621..0.387687 |"}
  - {target: 0x5cb55e, status: hypothesis, text: "| 51 | 0x5cb55e | Nose | 50 | 0x2ccd (233) | - | Nose - sellion shallow / deep | sNosesellionshallow | Nose sellion shallow/deep | -0.345158..0.327785 |"}
  - {target: 0x5cb584, status: hypothesis, text: "| 52 | 0x5cb584 | Nose | 51 | 0x2db6 (233) | - | Nose - sellion shallow / deep | sNosesellionlower | Nose sellion lower shallow/deep | -0.402672..0.246884 |"}
  - {target: 0x5cb5aa, status: hypothesis, text: "| 53 | 0x5cb5aa | Nose | 52 | 0x2e9f (230) | - | Nose - sellion thin / wide | sNosesellionthin | Nose sellion thin/wide | -0.279485..0.372434 |"}
  - {target: 0x5cb5d0, status: hypothesis, text: "| 54 | 0x5cb5d0 | Nose | 53 | 0x2f85 (223) | - | Nose - short / long | sNoseshort | Nose short/long | -0.311899..0.362724 |"}
  - {target: 0x5cb5f6, status: hypothesis, text: "| 55 | 0x5cb5f6 | Nose | 54 | 0x3064 (225) | - | Nose - tilt down / up | sNosetilt | Nose tilt down/up | -0.352719..0.351922 |"}
  - {target: 0x3145, status: hypothesis, text: "- 未使用: `g0[55]` off=0x3145 size=225 label='Temples - thin / wide' wmin=-0.296188 wmax=0.278377（`Temples - thin / wide`。group0 は 56 本中 55 本だけ UI 使用）。"}
  - {target: 0x5cb641, status: hypothesis, text: "| 1 | 0x5cb641 | General(Skin) | 28 | 0x5a56 (223) | 2.0 | Skin Flushed / Pale | sSkinflushed | Skin flushed/pale | -0.291082..0.281079 |"}
  - {target: 0x5cb667, status: hypothesis, text: "| 2 | 0x5cb667 | General(Skin) | 29 | 0x5b35 (227) | - | Skin Shade Dark / Light | sSkinshade | Skin shade dark/light | 0.000000..1.000000 |"}
  - {target: 0x5cb68d, status: hypothesis, text: "| 3 | 0x5cb68d | General(Skin) | 30 | 0x5c18 (227) | - | Skin Tint Orange / Blue | sSkintintorange | Skin tint orange/blue | -0.292106..0.324118 |"}
  - {target: 0x5cb6b3, status: hypothesis, text: "| 4 | 0x5cb6b3 | General(Skin) | 31 | 0x5cfb (229) | - | Skin Tint Purple / Yellow | sSkintintpurple | Skin tint purple/yellow | -0.396448..0.313563 |"}
  - {target: 0x5cb6d9, status: hypothesis, text: "| 5 | 0x5cb6d9 | General(Skin) | 6 | 0x46c7 (227) | - | Cheek Blush Light / Red | sCheekblush | Cheek blush light/red | -0.301952..0.344945 |"}
  - {target: 0x5cb72a, status: hypothesis, text: "| 6 | 0x5cb72a | Beard | 0 | 0x4172 (224) | 2.0 | Beard Flushed / Pale | sBeardflushed | Beard flushed/pale | -0.404142..0.411144 |"}
  - {target: 0x5cb753, status: hypothesis, text: "| 7 | 0x5cb753 | Beard | 1 | 0x4252 (222) | - | Beard Light / Dark | sBeardlight | Beard light/dark | -0.238031..0.581075 |"}
  - {target: 0x5cb77c, status: hypothesis, text: "| 8 | 0x5cb77c | Beard | 2 | 0x4330 (229) | - | Beard Cheeks Light / Dark | sBeardcheeks | Beard cheeks light/dark | -0.363078..0.310067 |"}
  - {target: 0x5cb7a5, status: hypothesis, text: "| 9 | 0x5cb7a5 | Beard | 3 | 0x4415 (229) | - | Beard Circle Light / Dark | sBeardcircle | Beard circle light/dark | -0.348926..0.348926 |"}
  - {target: 0x5cb7ce, status: hypothesis, text: "| 10 | 0x5cb7ce | Beard | 4 | 0x44fa (229) | - | Beard Goatee Light / Dark | sBeardgoatee | Beard goatee light/dark | -0.249963..0.406940 |"}
  - {target: 0x5cb7f7, status: hypothesis, text: "| 11 | 0x5cb7f7 | Beard | 5 | 0x45df (232) | - | Beard Moustache Light / Dark | sBeardmoustache | Beard moustache light/dark | -0.376230..0.381233 |"}
  - {target: 0x5cb848, status: hypothesis, text: "| 12 | 0x5cb848 | Eye shades | 7 | 0x47aa (232) | 2.0 | Eye Sockets Bruised / Bright | sEyesocketsbruised | Eye sockets bruised/bright | -0.150931..0.835617 |"}
  - {target: 0x5cb871, status: hypothesis, text: "| 13 | 0x5cb871 | Eye shades | 8 | 0x4892 (228) | - | Eye Sockets Dark / Light | sEyesocketsdark | Eye sockets dark/light | -0.462162..0.421147 |"}
  - {target: 0x5cb89a, status: hypothesis, text: "| 14 | 0x5cb89a | Eye shades | 16 | 0x4fb2 (224) | - | Eyelids Light / Dark | sEyelidslight | Eyelids light/dark | -0.127168..0.842112 |"}
  - {target: 0x5cb8c3, status: hypothesis, text: "| 15 | 0x5cb8c3 | Eye shades | 17 | 0x5092 (222) | - | Eyelids Pale / Red | sEyelidspale | Eyelids pale/red | -0.423122..0.499144 |"}
  - {target: 0x5cb8ec, status: hypothesis, text: "| 16 | 0x5cb8ec | Eye shades | 18 | 0x5170 (225) | - | Eyeliner Light / Dark | sEyeliner | Eyeliner light/dark | -0.463925..0.194969 |"}
  - {target: 0x5cb915, status: hypothesis, text: "| 17 | 0x5cb915 | Eye shades | 19 | 0x5251 (226) | - | Eyeshadow Light / Dark | sEyeshadow | Eyeshadow light/dark | -0.305849..0.279862 |"}
  - {target: 0x5cb966, status: hypothesis, text: "| 18 | 0x5cb966 | Eyebrows | 9 | 0x4976 (225) | 2.0 | Eyebrows Dark / Light | sEyebrowsdark | Eyebrows dark/light | -0.603165..0.381104 |"}
  - {target: 0x5cb98f, status: hypothesis, text: "| 19 | 0x5cb98f | Eyebrows | 10 | 0x4a57 (223) | - | Eyebrows Low / High | sEyebrowslow | Eyebrows low/high | -0.248048..0.434085 |"}
  - {target: 0x5cb9b8, status: hypothesis, text: "| 20 | 0x5cb9b8 | Eyebrows | 11 | 0x4b36 (225) | - | Eyebrows Thick / Thin | sEyebrowsthick | Eyebrows thick/thin | -0.251921..0.770760 |"}
  - {target: 0x5cb9e1, status: hypothesis, text: "| 21 | 0x5cb9e1 | Eyebrows | 12 | 0x4c17 (230) | - | Eyebrows Very Thin / Thick | sEyebrowsvery | Eyebrows very thin/thick | -0.136997..0.863980 |"}
  - {target: 0x5cba0a, status: hypothesis, text: "| 22 | 0x5cba0a | Eyebrows | 13 | 0x4cfd (231) | - | Eyebrows Lower Light / Dark | sEyebrowslower | Eyebrows lower light/dark | -0.415932..0.541912 |"}
  - {target: 0x5cba33, status: hypothesis, text: "| 23 | 0x5cba33 | Eyebrows | 14 | 0x4de4 (231) | - | Eyebrows Outer Light / Dark | sEyebrowsouter | Eyebrows outer light/dark | -0.238018..0.738055 |"}
  - {target: 0x5cba5c, status: hypothesis, text: "| 24 | 0x5cba5c | Eyebrows | 15 | 0x4ecb (231) | - | Eyebrows Upper Dark / Light | sEyebrowsuppert | Eyebrows upper dark/light | -0.428199..0.338157 |"}
  - {target: 0x5cbaad, status: hypothesis, text: "| 25 | 0x5cbaad | Mouth(Lips) | 22 | 0x54ff (223) | 2.0 | Lips Flushed / Pale | sLipsflushed | Lips flushed/pale | -0.350259..0.301223 |"}
  - {target: 0x5cbad6, status: hypothesis, text: "| 26 | 0x5cbad6 | Mouth(Lips) | 23 | 0x55de (234) | - | Lipstick Dark Red / Light Blue | sLipstickdarkred | Lipstick dark red/light blue | -0.324742..0.311752 |"}
  - {target: 0x5cbaff, status: hypothesis, text: "| 27 | 0x5cbaff | Mouth(Lips) | 24 | 0x56c8 (234) | - | Lipstick Dark Blue / Light Red | sLipstickdarkblue | Lipstick dark blue/light red | -0.223817..0.468617 |"}
  - {target: 0x5cbb50, status: hypothesis, text: "| 28 | 0x5cbb50 | Nose shades | 25 | 0x57b2 (234) | 2.0 | Naso Labial Lines Light / Dark | sNasolabiallines | Naso labial lines light/dark | -0.443659..0.393698 |"}
  - {target: 0x5cbb79, status: hypothesis, text: "| 29 | 0x5cbb79 | Nose shades | 26 | 0x589c (223) | - | Nares Small / Large | sNares | Nares small/large | -0.464055..0.349041 |"}
  - {target: 0x5333, status: hypothesis, text: "g2[20] off=0x5333 size=232 label='Eyes Dark Brown / Light Blue' wmin=-0.324932 wmax=0.397916"}
  - {target: 0x541b, status: hypothesis, text: "g2[21] off=0x541b size=228 label='Eyes Whites Dim / Bright' wmin=-0.498035 wmax=0.400028"}
  - {target: 0x597b, status: hypothesis, text: "g2[27] off=0x597b size=219 label='Nose Pale / Red' wmin=-0.397787 wmax=0.250866"}
  - {target: 0x5de0, status: hypothesis, text: "g2[32] off=0x5de0 size=225 label='Skin Tint Red / Green' wmin=-0.444099 wmax=0.232052"}
  - {target: 0x5b35, status: hypothesis, text: "- 重みの疎らさ（実測）: `g2[29]`（Skin Shade Dark / Light, off=0x5b35）は **w[0]=1.0 のみ・他 49 個 0.0**（FGTS 要素 0 への one-hot）。group1 の `g1[8]`（Face - coronal shear, off=0x36d1）は w[1]=1.0 のみ、`g1[21]`（Nose - transverse shift, off=0x3e79）は w[0]=1.0 のみ。group0 は全 50 重みが非 0（one-hot なし）。 [確定(命令)]"}
  - {target: 0x322a, status: hypothesis, text: "g1[ 0] off=0x322a size=155 label='Brow Ridge - forward axis twist' wmin=-0.395501 wmax=0.302605"}
  - {target: 0x32c5, status: hypothesis, text: "g1[ 1] off=0x32c5 size=157 label='Cheekbones - protrusion asymmetry' wmin=-0.376405 wmax=0.488949"}
  - {target: 0x3362, status: hypothesis, text: "g1[ 2] off=0x3362 size=146 label='Chin - chin axis twist' wmin=-0.356983 wmax=0.407904"}
  - {target: 0x33f4, status: hypothesis, text: "g1[ 3] off=0x33f4 size=149 label='Chin - forward axis twist' wmin=-0.380744 wmax=0.399335"}
  - {target: 0x3489, status: hypothesis, text: "g1[ 4] off=0x3489 size=147 label='Chin - transverse shift' wmin=-0.456563 wmax=0.358031"}
  - {target: 0x351c, status: hypothesis, text: "g1[ 5] off=0x351c size=147 label='Eyes - height disparity' wmin=-0.466179 wmax=0.350974"}
  - {target: 0x35af, status: hypothesis, text: "g1[ 6] off=0x35af size=147 label='Eyes - transverse shift' wmin=-0.311973 wmax=0.470683"}
  - {target: 0x3642, status: hypothesis, text: "g1[ 7] off=0x3642 size=143 label='Face - coronal bend' wmin=-0.304684 wmax=0.386047"}
  - {target: 0x36d1, status: hypothesis, text: "g1[ 8] off=0x36d1 size=144 label='Face - coronal shear' wmin=0.000000 wmax=1.000000"}
  - {target: 0x3761, status: hypothesis, text: "g1[ 9] off=0x3761 size=150 label='Face - vertical axis twist' wmin=-0.336161 wmax=0.526710"}
  - {target: 0x37f7, status: hypothesis, text: "g1[10] off=0x37f7 size=153 label='Forehead - forward axis twist' wmin=-0.309217 wmax=0.437437"}
  - {target: 0x3890, status: hypothesis, text: "g1[11] off=0x3890 size=156 label='Mouth - corners transverse shift' wmin=-0.291303 wmax=0.603104"}
  - {target: 0x392c, status: hypothesis, text: "g1[12] off=0x392c size=150 label='Mouth - forward axis twist' wmin=-0.469252 wmax=0.354326"}
  - {target: 0x39c2, status: hypothesis, text: "g1[13] off=0x39c2 size=148 label='Mouth - transverse shift' wmin=-0.316665 wmax=0.656414"}
  - {target: 0x3a56, status: hypothesis, text: "g1[14] off=0x3a56 size=147 label='Mouth - twist and shift' wmin=-0.335913 wmax=0.408859"}
  - {target: 0x3ae9, status: hypothesis, text: "g1[15] off=0x3ae9 size=150 label='Mouth-Nose - coronal shear' wmin=-0.375885 wmax=0.427753"}
  - {target: 0x3b7f, status: hypothesis, text: "g1[16] off=0x3b7f size=153 label='Mouth-Nose - transverse shift' wmin=-0.158466 wmax=0.390731"}
  - {target: 0x3c18, status: hypothesis, text: "g1[17] off=0x3c18 size=154 label='Nose - bridge transverse shift' wmin=-0.260302 wmax=0.450146"}
  - {target: 0x3cb2, status: hypothesis, text: "g1[18] off=0x3cb2 size=149 label='Nose - frontal axis twist' wmin=-0.513862 wmax=0.452889"}
  - {target: 0x3d47, status: hypothesis, text: "g1[19] off=0x3d47 size=155 label='Nose - sellion transverse shift' wmin=-0.313492 wmax=0.401850"}
  - {target: 0x3de2, status: hypothesis, text: "g1[20] off=0x3de2 size=151 label='Nose - tip transverse shift' wmin=-0.456201 wmax=0.308829"}
  - {target: 0x3e79, status: hypothesis, text: "g1[21] off=0x3e79 size=147 label='Nose - transverse shift' wmin=0.000000 wmax=1.000000"}
  - {target: 0x3f0c, status: hypothesis, text: "g1[22] off=0x3f0c size=150 label='Nose - vertical axis twist' wmin=-0.379173 wmax=0.404368"}
  - {target: 0x3fa2, status: hypothesis, text: "g1[23] off=0x3fa2 size=156 label='Nose Region - frontal axis twist' wmin=-0.368488 wmax=0.392289"}
  - {target: 0x403e, status: hypothesis, text: "g1[24] off=0x403e size=153 label='Nostrils - frontal axis twist' wmin=-0.402836 wmax=0.437706"}
  - {target: 0x40d7, status: hypothesis, text: "g1[25] off=0x40d7 size=151 label='Nostrils - transverse shift' wmin=-0.466193 wmax=0.446066"}
  - {target: 0x5ca55e, status: hypothesis, text: "0     0x5ca55e   Main    b38f98       sAge            Age"}
  - {target: 0x5ca582, status: hypothesis, text: "1     0x5ca582   Main    b38fa0       sComplexion     Complexion"}
  - {target: 0x5ca698, status: hypothesis, text: "2     0x5ca698   Hair    b38fc0       sRed            Red"}
  - {target: 0x5ca6bc, status: hypothesis, text: "3     0x5ca6bc   Hair    b38fc8       sGreen          Green"}
  - {target: 0x5ca6e0, status: hypothesis, text: "4     0x5ca6e0   Hair    b38fd0       sBlue           Blue"}
  - {target: 0x5ca704, status: hypothesis, text: "5     0x5ca704   Hair    b38fd8       sLength         Length"}
  - {target: 005ca010, status: hypothesis, text: "1. Builder `FUN_005ca010`: 90 回の `call 0x5c93f0`。push 順は `param_7`（xdefault フラグ）、`param_6`（selector）、`param_5`（control index）。`FUN_005c93f0` は `user6(0xFB4)` に row id、`user7(0xFB5)` に `param_5+1`、`user8(0xFB6)` に `param_6` を書く（v928 の範囲と一致、ただし抽出した 90 call の全即値は本稿 §2 が実測）。"}
  - {target: 005c9ab0, status: hypothesis, text: "2. `FUN_005c9ab0` → `FUN_005c6390` が `user7-1` を整数化して control index、`user8` を selector として `FUN_005539e0(block, selector, 0, controlIndex, target)` を呼ぶ（0x5c65c0 `call 0x5539e0`）。"}
  - {target: 005539e0, status: hypothesis, text: "3. `FUN_005539e0`（0x5539e0）: `k = selector*2 + param3`（0x553a2f `lea edi,[ebp+eax*2+0]`）。param3=0 なので **Shape(selector 0) → k=0、Tone(selector 1) → k=2**。"}
  - {target: 0054f6c0, status: hypothesis, text: "- `FUN_0054f6c0`（0x54f6c0）で group k の `entry[controlIndex]` を取得（entry 0x34 B）。"}
  - {target: 005538f0, status: hypothesis, text: "- `FUN_005538f0` で現在値、`FUN_005523c0` で重みベクトル×係数、`FUN_00552310` / `FUN_00551da0` で差分を係数コンテナへ加算（0x553a79〜0x553ae4）。係数コンテナは `block + k*0x18` で、TESNPC 側の FGGS（k=0, 50 f32） / FGGA（k=1, 30 f32） / FGTS（k=2, 50 f32）に対応する。"}
  - {target: 0xB38F98, status: hypothesis, text: "- **UI ラベルは EXE 側の文字列**: 90 スライダのラベルは builder が `0xB38F98..0xB39318` のグローバル（`mov edx, ds:0xb3xxxx` → `0x419b10` → `FUN_005c93f0` の `user2(0xFB0)`）から設定する。付随表 `tmp/re/v780_gmst_cache.md` の global→EDID→表示値と突合し、90 本すべての EDID 文字列と表示文字列が `/mnt/d/re/Oblivion.exe` の実バイトに存在することを確認（90/90）。 [確定(命令)]"}
  - {target: 0x419A70, status: hypothesis, text: "- **ESM には無い**: `Oblivion.esm` の GMST レコードは 382 件（全レコード 1,161,073 走査、4 B リード）で、90 本の EDID（`sAge`, `sFacebrow`, `sBrowRidge` など）は **ESM に 1 件も無い**（EDID 完全一致 0/90）。これらは EXE の static init thunk（`0x419A70`/`0x41BAE0` 登録、v780 の別表側 1926 件）が起動時に登録する既定値で、ESM の GMST ではない。 [確定(データ)(negative)]"}
  - {target: 0x5cb584, status: hypothesis, text: "- 唯一の意味的不一致: **Shape control 51**（`call 0x5cb584`, si.ctl `g0[51]` off=0x2db6 size=233）"}
  - {target: 0xB39208, status: hypothesis, text: "- UI (GMST `sNosesellionlower`, `0xB39208`): `Nose sellion lower shallow/deep`（si.ctl 側に \"lower\" が無い）"}
  - {target: 0x3226, status: hypothesis, text: "- 対象は group0 (Shape) と group2 (Tone) の先頭 3 本・末尾 3 本。生バイトは `/tmp/opencode/v937_si.ctl` から直接 `struct.unpack` した。`off` はグループ先頭の count 直後からの絶対ファイルオフセット、`size` は `200 + 4 + len`（group0/group2 とも M=50）。各行の次のレコード offset が `off+size` に一致し、末尾レコードの次が group 境界（g0 末尾 → 0x3226 = group1 count、g2 末尾 → 0x5ec1 = group3 count）に一致する。"}
  - {target: 0x0024, status: hypothesis, text: "g0[ 0] off=0x0024 size=227 | w[0..1] bytes 28 80 d0 bb 17 77 52 3c -> -0.0063629337, 0.0128457760 | w[48..49] bytes e9 29 eb bc 1a 37 bf 3c -> -0.0287065078, 0.0233417042 | len@00ec = 17 00 00 00 = 23 | label bytes 42726f77205269646765202d2068696768202f206c6f77 = 'Brow Ridge - high / low'"}
  - {target: 0x0107, status: hypothesis, text: "g0[ 1] off=0x0107 size=232 | w[0..1] bytes 4a 46 9e ba d5 6f d2 3c -> -0.0012075391, 0.0256880913 | w[48..49] bytes 4f 1d c2 3c 75 0e 72 bc -> 0.0236956161, -0.0147739546 | len@01cf = 1c 00 00 00 = 28 | label bytes 42726f7720526964676520496e6e6572202d207570202f20646f776e = 'Brow Ridge Inner - up / down'"}
  - {target: 0x01ef, status: hypothesis, text: "g0[ 2] off=0x01ef size=232 | w[0..1] bytes bd 6d 17 3c f2 3b 15 3d -> 0.0092424722, 0.0364341214 | w[48..49] bytes 0b 5b 1e bc 6c 98 e1 3b -> -0.0096652610, 0.0068846252 | len@02b7 = 1c 00 00 00 = 28 | label bytes 42726f77205269646765204f75746572202d207570202f20646f776e = 'Brow Ridge Outer - up / down'"}
  - {target: 0x2f85, status: hypothesis, text: "g0[53] off=0x2f85 size=223 | w[0..1] bytes 79 0a 3d 3c 84 de eb 3c -> 0.0115381414, 0.0287926272 | w[48..49] bytes 22 bf fa 3d 92 a3 db bd -> 0.1224348694, -0.1072455794 | len@304d = 13 00 00 00 = 19 | label bytes 4e6f7365202d2073686f7274202f206c6f6e67 = 'Nose - short / long'"}
  - {target: 0x3064, status: hypothesis, text: "g0[54] off=0x3064 size=225 | w[0..1] bytes d0 ff 04 3d e1 a3 a3 3b -> 0.0324705243, 0.0049939011 | w[48..49] bytes cc c6 b9 bd 7c c3 b5 3d -> -0.0907112062, 0.0887517631 | len@312c = 15 00 00 00 = 21 | label bytes 4e6f7365202d2074696c7420646f776e202f207570 = 'Nose - tilt down / up'"}
  - {target: 0x3145, status: hypothesis, text: "g0[55] off=0x3145 size=225 | w[0..1] bytes 0e db 3e bd 4b de 42 bd -> -0.0465956256, -0.0475752763 | w[48..49] bytes b6 64 f4 3c f0 d8 09 3d -> 0.0298331790, 0.0336541533 | len@320d = 15 00 00 00 = 21 | label bytes 54656d706c6573202d207468696e202f2077696465 = 'Temples - thin / wide'"}
  - {target: 0x4172, status: hypothesis, text: "g2[ 0] off=0x4172 size=224 | w[0..1] bytes a5 d8 75 3d 37 1e 03 bb -> 0.0600210615, -0.0020007023 | w[48..49] bytes ed 5b 61 3d 18 11 55 bc -> 0.0550193079, -0.0130045637 | len@423a = 14 00 00 00 = 20 | label bytes 426561726420466c7573686564202f2050616c65 = 'Beard Flushed / Pale'"}
  - {target: 0x4252, status: hypothesis, text: "g2[ 1] off=0x4252 size=222 | w[0..1] bytes e7 60 8f bd ab 61 64 3e -> -0.0700090453, 0.2230288237 | w[48..49] bytes 56 be 73 be e7 60 0f 3d -> -0.2380307615, 0.0350045227 | len@431a = 12 00 00 00 = 18 | label bytes 4265617264204c69676874202f204461726b = 'Beard Light / Dark'"}
  - {target: 0x4330, status: hypothesis, text: "g2[ 2] off=0x4330 size=229 | w[0..1] bytes 75 ae 1b bd 0c 26 85 3d -> -0.0380081721, 0.0650139749 | w[48..49] bytes 0f e0 23 bd 12 7b 3d be -> -0.0400086008, -0.1850397885 | len@43f8 = 19 00 00 00 = 25 | label bytes 426561726420436865656b73204c69676874202f204461726b = 'Beard Cheeks Light / Dark'"}
  - {target: 0x5c18, status: hypothesis, text: "g2[30] off=0x5c18 size=227 | w[0..1] bytes 1d 69 e3 3d 65 56 60 3e -> 0.1110403314, 0.2190795690 | w[48..49] bytes d4 5c 37 3e 98 75 e5 bd -> 0.1790650487, -0.1120406985 | len@5ce0 = 17 00 00 00 = 23 | label bytes 536b696e2054696e74204f72616e6765202f20426c7565 = 'Skin Tint Orange / Blue'"}
  - {target: 0x5cfb, status: hypothesis, text: "g2[31] off=0x5cfb size=229 | w[0..1] bytes f0 53 71 3d 1d b2 d4 bc -> 0.0589179397, -0.0259638373 | w[48..49] bytes c3 e3 82 bd 4b 10 b8 3d -> -0.0639109835, 0.0898748264 | len@5dc3 = 19 00 00 00 = 25 | label bytes 536b696e2054696e7420507572706c65202f2059656c6c6f77 = 'Skin Tint Purple / Yellow'"}
  - {target: 0x5de0, status: hypothesis, text: "g2[32] off=0x5de0 size=225 | w[0..1] bytes 00 00 00 00 a1 43 34 3e -> 0.0000000000, 0.1760392338 | w[48..49] bytes ea 19 83 3a 7d d8 cc 3d -> 0.0010002230, 0.1000222936 | len@5ea8 = 15 00 00 00 = 21 | label bytes 536b696e2054696e7420526564202f20477265656e = 'Skin Tint Red / Green'"}
  - {target: 0xec, status: hypothesis, text: "- `g0[0]` の先頭 8 B `28 80 d0 bb 17 77 52 3c` を f32 LE 2 個として読むと `-0.0063629337, 0.0128457760`（表の control 0 の重み範囲 [-0.461466, 0.318547] の内側）。`off+200 = 0xec` の 4 B `17 00 00 00` = 23 が label_len、続く 23 B `42 72 6f 77 ...` = `Brow Ridge - high / low`。size = 200+4+23 = 227、0x24+227 = 0x107（=g0[1] off）。"}
  - {target: 0x107, status: hypothesis, text: "- `g0[1]` off=0x107 size=232、`len=28`（0x1c）、label=`Brow Ridge Inner - up / down`、次 off=0x1ef（=g0[2]）。"}
  - {target: 0x1ef, status: hypothesis, text: "- `g0[2]` off=0x1ef size=232、`len=28`、label=`Brow Ridge Outer - up / down`。"}
  - {target: 0x2f85, status: hypothesis, text: "- `g0[53]` off=0x2f85 size=223、`len=19`、label=`Nose - short / long`、次 off=0x3064（=g0[54]）。"}
  - {target: 0x3064, status: hypothesis, text: "- `g0[54]` off=0x3064 size=225、`len=21`、label=`Nose - tilt down / up`、次 off=0x3145（=g0[55]）。"}
  - {target: 0x3145, status: hypothesis, text: "- `g0[55]` off=0x3145 size=225、`len=21`、label=`Temples - thin / wide`、end 0x3226（=group1 count 位置）。"}
  - {target: 0x4172, status: hypothesis, text: "- `g2[0]` off=0x4172 size=224、`len=20`、label=`Beard Flushed / Pale`、次 off=0x4252（=g2[1]）。"}
  - {target: 0x4252, status: hypothesis, text: "- `g2[1]` off=0x4252 size=222、`len=18`、label=`Beard Light / Dark`、次 off=0x4330（=g2[2]）。"}
  - {target: 0x4330, status: hypothesis, text: "- `g2[2]` off=0x4330 size=229、`len=25`、label=`Beard Cheeks Light / Dark`。"}
  - {target: 0x5c18, status: hypothesis, text: "- `g2[30]` off=0x5c18 size=227、`len=23`、label=`Skin Tint Orange / Blue`、次 off=0x5cfb（=g2[31]）。"}
  - {target: 0x5cfb, status: hypothesis, text: "- `g2[31]` off=0x5cfb size=229、`len=25`、label=`Skin Tint Purple / Yellow`、次 off=0x5de0（=g2[32]）。"}
  - {target: 0x5de0, status: hypothesis, text: "- `g2[32]` off=0x5de0 size=225、`len=21`、label=`Skin Tint Red / Green`、end 0x5ec1（=group3 count 位置, count=0）。"}
  - {target: 0xFF0, status: hypothesis, text: "- UI スライダの値域は XML テンプレートで 0..1（min=0, max=1, step=0.04 / Xbox 0.05, jump=0.1）。ただし **xdefault=2.0（0xFF0）が 15 本の先頭スライダで設定され、0..1 の外**（EXE `[0xa379b4]` = 2.0f、`0x5c9602..0x5c9619`）。Tone の目標係数は `20*user0 - 10` で -10..+10（EXE `[0xa46e48]`=20.0 double, `[0xa3f3e8]`=10.0 double）。シード値は `FUN_005c6860` 依存で固定値ではない。 [確定(命令)] / [確定(XML)]"}
  - {target: 0x20, status: hypothesis, text: "→ PASS。338,421 B = header 0x20 + 4 groups 24,229 B + tail 314,160 B。"}
  - {target: 0x20, status: hypothesis, text: "ヘッダ 0x20 B、group0/1/2/3 = 56/26/33/0 件、record = f32[50/30/50/0] + u32 len + label[len]（可変長・式で一意）。"}
  - {target: 00553140, status: hypothesis, text: "FUN_00553140→0x6ed850→0x6ef020→0x6ee270、entry 0x34 B。tail 314,160 B は FUN_006ee270 が読む（v928 の未使用記述を訂正）。"}
  - {target: 0x18, status: hypothesis, text: "- `si.ctl` のラベル文字列（entry+0x18 の std::string）の UI 以外の参照先（デバッグ/編集用途）。chargen UI の表示は GMST 側を使う。"}
  - {target: 005c93f0, status: hypothesis, text: "- `FUN_005c93f0` の `0xfb1`（user3）に対する -2147483648.0 / シード値 / 0.0 の 3 連 SetFloat の意図（既定値・manual set 値の初期化詳細）。"}
値表: claims.tsv#48201-48398, targets.tsv

# v937 — FaceGen\si.ctl の全構造・55 Shape / 29 Tone 全表・50/30/50 吸収箇所（Lane AE）

- 計測日: 2026-12-16。Lane AE（read-only RE。`app/` / `rust/` / `docs/` 不編集、commit なし、端末/adb 不使用）。
- 正典: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/d/re/objdump_text.txt`、ゲームデータ `Data\*.bsa`（read-only）。仕様照合: `~/research/oblivion-game-spec/sources/facegen-sdk-fileformats.md`（CTL/EGM/EGT 節、read-only）。
- 出力: 本ファイルのみ。probe/抽出物は `/tmp/opencode/v937_*`。
- 記号: `[確定(命令)]` = EXE 命令列/実測値で確認、`[確定(データ)]` = ESM/BSA/XML 実データで確認、`[部分確定]` = 一部未確認、`[推測]` = 根拠弱、`[未確認]` = 未確定。

## 質問

1. `Menus\FaceGen\si.ctl` の全長・レコード構造・1 本あたりのバイト数を示す。EXE の読み手（`FUN_00553140` 等）を追って、ヘッダ・レコード数・各フィールドのオフセット/型/サイズを確定する。
2. 55 本（Shape）と 29 本（Tone）のラベル・範囲・既定値・順序を全件表にする。必要なら GMST ラベル名を ESM から引く。90 本（Shape 55 + Tone 29 + 非モーフ 6）との関係も示す。
3. 記録側 50/30/50（FGGS/FGGA/FGTS の float 数）との差の吸収箇所を、順序の突き合わせ（index → slider/control）で示す。どの UI スライダがどの記録要素・どの順序に対応するか、差分（55-50=5、29-30=-1）がどこで落ちる/重複するかを書く。
4. ラベルが UI 表示名と一致するか（GMST 名・実表示文字列）。一致しないなら対応関係を書く。
- 陰性対照: 先頭 3 本と末尾 3 本を生バイトから手で読み表と一致させる。0..1 以外の範囲があれば明記する（既定値含む）。

## 事実

### 0. 取得元・ハッシュ・検証コマンド

```text
BSA 走査: Data 配下の全 *.bsa を parse_dir（/tmp/opencode/v916_fastbsa.py）で列挙
  → 唯一の一致: Oblivion - Misc.bsa  entry="facegen\si.ctl"
    entry size = 0x529f5 = 338421 B（compressed フラグなし）, BSA offset = 6708535 = 0x665d37, BSA flags = 0x703
抽出: /tmp/opencode/v937_si.ctl（338421 B）
  sha256 = 4f3f63d3e0dde33247613753c386c0aaa987affc44f65578336d22e621939964
  md5    = ecbedb8508409b78f33a24431f7d8b9a
既存抽出物 tools/BSAFileExtractor/extracted/facegen/si.ctl と sha256 一致。
Oblivion.esm: 277504985 B, md5 1d276c84cbefb66cb420150801f49f3d（スクリプトで再計算）
```

- 実行スクリプト: `/tmp/opencode/v937_parse_si_ctl.py`（全パース・表生成・ランク計算）、`/tmp/opencode/v937_esm_gmst.py`（ESM GMST 走査）、`/tmp/opencode/v937_make_report.py`。中間: `/tmp/opencode/v937_parsed.json`、`/tmp/opencode/v937_summary.txt`、`/tmp/opencode/v937_gmst.json`、`/tmp/opencode/v937_dis_*.txt`。 [確定(命令)]

### 1. ファイル全体のレイアウトとパーサ

#### 1.1 全体（338,421 B） [確定(命令)]

```text
offset        size       内容
0x0000        0x20       ヘッダ（magic + 6 dword）
0x0020        0x3206       group0: u32 count=56（4 B）+ 56 レコード（12,802 B）  [0x0020..0x3226)
0x3226        0x0f48       group1: u32 count=26（4 B）+ 26 レコード（3,908 B）  [0x3226..0x416e)
0x416e        0x1d53       group2: u32 count=33（4 B）+ 33 レコード（7,503 B）  [0x416e..0x5ec1)
0x5ec1        0x0004       group3: u32 count=0（4 B）                           [0x5ec1..0x5ec5)
0x5ec5        0x4cb30      tail 314,160 B（FUN_006ee270 が読む。§1.4）
合計: 0x20 + (0x3206+0xf48+0x1d53+4) + 0x4cb30 = 32 + 24,229 + 314,160 = 338,421 B
```

#### 1.2 ヘッダ（0x00..0x1f、6 dword は `FUN_006ed850` が読む） [確定(命令)]

```text
off     type/size   値                    読み手 / 格納先
0x00    char[8]     "FRCTL001"            0x6ed8df..0x6ed8e8: FUN_00414500 で文字列生成 → 0x6f6110 で照合
0x08    u32         0x7745c425 (=2001060901) Geometry Basis Version（EGM の version=2001060901 と一致）。FUN_006ed850: 0x18 B リード後 obj+0x00 へ（0x6ed972..0x6ed97e）
0x0c    u32         0x00000051 (=81)       Texture Basis Version（EGT の TextureBasisVersion=81 と一致）。同 obj+0x04 へ（0x6ed980..0x6ed988）
0x10    u32         50 (0x32)             group0 の重み数 M0 / obj+0xd9c
0x14    u32         30 (0x1e)             group1 の重み数 M1 / obj+0xda0
0x18    u32         50 (0x32)             group2 の重み数 M2 / obj+0xda4
0x1c    u32         0                      group3 の重み数 M3 / obj+0xda8
0x20    u32         56 (0x38)             group0 control 数（直後から 56 レコード）
```

- パーサ経路: `FUN_00553140`（0x553140）が 0x5531b6 で長さ 0xe・文字列ポインタ `0xa64898`（"FaceGen\\si.ctl"）を用意し、0x5531f3 `call 0x6ed850`（0x6ed850）へ渡す。0x6ed850 は 0x6ed8e8 `FUN_006f6110` で "FRCTL001" を構築し、0x6ed937..0x6ed944 で 0x18 B をリード（`push 0x18; push 1` → `FUN_006f5e50`）、0x6ed9ab `call 0x6ef020` で 4 グループを読み、0x6ed9c2 `call 0x6ee270` で tail を読む。結果のオブジェクトは 0x55359e `mov ds:0xb39b80,eax` でグローバル `DAT_00b39b80` に格納（遅延初期化は `FUN_00553550` @0x553550、0x553599 `call 0x553140`）。 [確定(命令)]

#### 1.3 グループとレコード構造（可変長・1 本の式は固定）

- パーサ `FUN_006ef020`（0x6ef020）:
  - グループ先頭で u32 count を 4 B リード（0x6ef03e..0x6ef047）。count 回ループ（0x6ef0ea）。
  - レコードごとに: **u32 count の直後から `M_g` 個の f32 LE**（M は §1.2 の group ごとのモード数）をベクタへリード（0x6ef1a9: `push M; push 4; push data`）。続いて **u32 label_len** を 4 B リード（0x6ef1bd..0x6ef1cb）、**label_len バイトのラベル文字列**をリード（0x6ef24f 以降）。NUL 終端なし。
  - ランタイム entry は 0x34 B（`0x54f6f0: imul eax,eax,0x34`、`0x54f6ad` の除算マジックも /0x34）。entry+0x00=1、entry+0x04=M_g、entry+0x0c..+0x17=重み vector<float>（12 B）、entry+0x18..=std::string（0x1c B）。 [確定(命令)]
- したがってファイル上の 1 レコードのバイト数は **`4*M_g + 4 + label_len`** で、ラベル長により可変。重み部分は固定（M=50 → 200 B、M=30 → 120 B）、続く 4 B の長さフィールドで境界が一意に決まり、全レコードが連続して EOF まで隙間なく合う（1 本ごとの長さは「定まらない」のではなく、`M_g` と `label_len` から一意に計算可能）。 [確定(命令)]

```text
group  count_off  count  M_g  recs_off   rec_end  レコード領域  rec 1本の bytes（min..max, avg）  label_len(min..max)
0      0x0020     56     50   0x0024     0x3226   12,802 B      220..238（avg 228.607）         16..34
1      0x3226     26     30   0x322a     0x416e    3,908 B      143..157（avg 150.308）         19..33
2      0x416e     33     50   0x4172     0x5ec1    7,503 B      219..234（avg 227.364）         15..30
3      0x5ec1      0      0   0x5ec5     0x5ec5        0 B      -                               -
重み値の範囲: group0 [-0.697708, 0.650037]（2800 個, 0 値 0 個）
             group1 [-0.513862, 1.000000]（780 個, 0 値 58 個）
             group2 [-0.603165, 1.000000]（1650 個, 0 値 59 個）
```

#### 1.4 tail 314,160 B（v928 の「未解読・未使用」を訂正。SDK 仕様の偏移線形制御・密度分布と解析一致） [確定(命令)]

`FUN_006ed850` は group3 の後、0x6ed9c2 で `FUN_006ee270`（0x6ee270）を呼び、引数 `param_3` に obj+0xd9c のモード数配列（[50,30,50,0]）を渡す。`FUN_006ee270` は **モード数 [0]=50 と [2]=50 だけを使い**、tail を次の 3 ブロックで読み切る（`param_1` 側の配列へ格納）。これは `facegen-sdk-fileformats.md` の CTL 節（27-150 行）にある「<PrtOffLinCtrls>×5」「<OffLinCtrl>×20」「<density>×5」のサイズ・フィールド構成と 1 B の残りもなく一致する。 [確定(命令)]（読込・サイズ・パーサ）/ [確定(仕様照合)]（フィールド意味）

```text
ブロックA: 5 × 2 × 2 = 20 要素。各要素 = f32×50（200 B）+ f32×1（4 B）= 204 B
           → 20 × 204 = 4,080 B（0x6ee2ba..0x6ee39d の 5×2×2 ループ）
           SDK: <PrtOffLinCtrls>*5（5 race: All/Afro/Asia/Eind/Euro）、各 PrtOffLinCtrl*2、
                PrtOffLinCtrl = (float*GS=50 + offset), (float*TS=50 + offset)
ブロックB: 5×5 の非対角 = 20 要素（対角 5 はスキップ）。各要素 = f32×50×2（400 B）+ f32×1（4 B）= 404 B
           → 20 × 404 = 8,080 B（0x6ee3a1..0x6ee4a6 の 5 ループ）
           SDK: <OffLinCtrl>*(5^2-5=20)（race morphing offset linear controls、All-{Afro,Asia,Eind,Euro} 等）、
                OffLinCtrl = (float*GS=50, float*TS=50, offset)
ブロックC: 5 要素。各要素 = mean f32×100（GS+TS=100 floats, 400 B）+ col f32×100×100（40,000 B）
           + geo f32×50×50（10,000 B）+ tex f32×50×50（10,000 B）= 60,400 B
           → 5 × 60,400 = 302,000 B（0x6ee4a6.. の 5 ループ、iVar4 = 50+50 = 100）
           SDK: <density>*5 = combined density（mean=float*(GS+TS), col=float*(GS+TS) の 100×100）
                + geo density（float*GS*GS = 50×50）+ tex density（float*TS*TS = 50×50）
合計: 4,080 + 8,080 + 302,000 = 314,160 B（= 0x4cb30、ファイル末尾 0x5ec5+0x4cb30=0x529f5 に厳密一致）
```

- SDK 仕様の "NEWER VERSION ONLY: <combined density>×2（male/female 分離）" の追加分は本ファイルには無い（ブロックC 5 個分の直後がファイル末尾、残余 0 B）。 [確定(命令)]
- tail は `FUN_00553140` の初期化で読み込まれ、`FUN_006ee270` がオブジェクト内の配列（+0x268/+0x4e8/+0x50c/+0x510 等）へ格納する。各配列の実行時消費関数（どの関数がこの密度分布を引くか）は本レーンでは未確認（§未確認）。 [確定(命令)]（読込事実）/ [未確認]（実行時消費）
- 陰性対照として、tail を無視した長さ 0x5ec5 ではファイル全長 338,421 B に 314,160 B 不足する。逆に tail を 4 B×整数と見るだけでは 50/100 の多重配列を説明できない。 [確定(命令)]

### 2. 55 Shape / 29 Tone の全件表

#### 2.1 共通仕様（範囲・既定値・順序） [確定(命令)] / [確定(XML)]

- **si.ctl 側**: 各レコードが持つのは「重み f32 × M_g」と「ラベル文字列」だけ。**範囲フィールド・既定値フィールドは si.ctl に存在しない**。下の表の「重み min..max」は各レコードの 50 個の重みの実測最小/最大。
- **UI スライダの範囲**: `race_sex_menu.xml` の `race_template_slider_bar` が `user1=0`（min）、`user2=1`（max）、`user3=0.04`（step、Xbox は `+0.01` で 0.05）、`user4=0.1`（jump）。したがって UI のスライダ値は **0..1**。 [確定(XML)（docs/chargen_ui_spec.md §5 と XML L636-643 の実測）]
  - 注: `FUN_005c93f0` は morph slider（control index != -1）で `FUN_005c6860` を呼び、アクターの現在の顔係数から初期値をシードする（固定既定値ではない）。`user1` 開始値は `FUN_005c93f0` が 0.0 を書く（0x5c94d7 `fldz` → 0x5c94e4 SetFloat 0xfaf）。 [確定(命令)]
  - **xdefault（trait 0xFF0）**: builder 呼び出しの `param_7=1` の行に限り `FUN_005c93f0` が `0xFF0 = 2.0`（EXE `[0xa379b4]` = `0x40000000` = 2.0f）を書く（0x5c9602..0x5c9619）。これは 0..1 の外側の値。該当は **15 本**（Shape 9 ペインの先頭 + Tone 6 ペインの先頭）。v928 の「12 件」は実測 15 件に訂正。 [確定(命令)]
  - Tone の UI→係数変換（`FUN_005c6390`）は `((user0-0)/1)*20.0 - 10.0`（EXE `[0xa46e48]` = double 20.0、`[0xa3f3e8]` = double 10.0）で、**Tone の目標係数は -10..+10**。Shape は `RACE+0xa0`/`+0xa4` の clamp 値を使う分岐で、0..1 固定ではない。 [確定(命令)]（定数実測）/ [部分確定]（RACE clamp 細部は v928 記載）
- **重みの範囲**: 全 5,230 重みのうち **2,434 個が 0..1 の外**（負値または 1 超）。group0 は全 2800 個が非 0 かつ [-0.697708, 0.650037]、group1/group2 は 0 と 1.0 を含む（§1.3）。 [確定(命令)]
- **順序**:
  - si.ctl group0 のレコード順は 0..55 の連番（0..54 が Shape UI の 55 本、55 は未使用）。
  - UI の Shape 生成順（`FUN_005ca010` の call 6..60）は **General(Face) の 5 本（ctl 19..23）が先頭**、その後 Brow(0..2) → Cheeks(3..7) → Chin(8..14) → Eyes(15..18) → Forehead(24..26) → Jaw(27..30) → Mouth(31..40) → Nose(41..54)。つまり UI 順の control index 列は `19 20 21 22 23 | 0 1 2 | 3 4 5 6 7 | 8..14 | 15..18 | 24..26 | 27..30 | 31..40 | 41..54`。
  - UI の Tone 生成順（call 61..89）の control index 列は `28 29 30 31 6 | 0..5 | 7 8 16 17 18 19 | 9..15 | 22 23 24 | 25 26`（si.ctl group2 の 0..32 順とは非連続）。
  - 非モーフ 6 本は call 0..5（Main の Age/Complexion、Hair の Red/Green/Blue/Length）で control index=-1、selector=-1（si.ctl 非参照）。

#### 2.2 Shape 55 本（selector=0 → si.ctl group0、各 50 重み） [確定(命令)]

| UI順 | spawn@ | pane | ctl=rec_idx | rec off (size) | xdef | si.ctl label | GMST EDID | UI 表示値 (GMST) | 重み min..max |
|---:|---|---|---:|---|---:|---|---|---|---|
| 1 | 0x5cacca | General(Face) | 19 | 0x110a (231) | 2.0 | Face - brow-nose-chin ratio | sFacebrow | Face brow/nose/chin ratio | -0.697708..0.282981 |
| 2 | 0x5cacf0 | General(Face) | 20 | 0x11f1 (238) | - | Face - forehead-sellion-nose ratio | sFaceforehead | Face forehead/sellion/nose ratio | -0.360177..0.247045 |
| 3 | 0x5cad16 | General(Face) | 21 | 0x12df (224) | - | Face - heavy / light | sFaceheavy | Face heavy/light | -0.685220..0.650037 |
| 4 | 0x5cad3c | General(Face) | 22 | 0x13bf (224) | - | Face - round / gaunt | sFaceround | Face round/gaunt | -0.246051..0.384174 |
| 5 | 0x5cad62 | General(Face) | 23 | 0x149f (222) | - | Face - thin / wide | sFacethin | Face thin/wide | -0.676163..0.256761 |
| 6 | 0x5cadad | Brow | 0 | 0x24 (227) | 2.0 | Brow Ridge - high / low | sBrowRidge | Brow Ridge high/low | -0.461466..0.318547 |
| 7 | 0x5cadd3 | Brow | 1 | 0x107 (232) | - | Brow Ridge Inner - up / down | sBrowRidgeInner | Brow Ridge Inner up/down | -0.362246..0.556108 |
| 8 | 0x5cadf9 | Brow | 2 | 0x1ef (232) | - | Brow Ridge Outer - up / down | sBrowRidgeOuter | Brow Ridge Outer up/down | -0.433383..0.510457 |
| 9 | 0x5cae44 | Cheeks | 3 | 0x2d7 (227) | 2.0 | Cheekbones - low / high | sCheekboneslow | Cheekbones low/high | -0.305583..0.333043 |
| 10 | 0x5cae6a | Cheeks | 4 | 0x3ba (237) | - | Cheekbones - shallow / pronounced | sCheekbonesshallow | Cheekbones shallow/pronounced | -0.357444..0.428350 |
| 11 | 0x5cae90 | Cheeks | 5 | 0x4a7 (228) | - | Cheekbones - thin / wide | sCheekbonesthin | Cheekbones thin/wide | -0.394289..0.592740 |
| 12 | 0x5caeb6 | Cheeks | 6 | 0x58b (229) | - | Cheeks - concave / convex | sCheeksconcave | Cheeks concave/convex | -0.439605..0.383055 |
| 13 | 0x5caedc | Cheeks | 7 | 0x670 (226) | - | Cheeks - round / gaunt | sCheeksround | Cheeks round/gaunt | -0.350628..0.338740 |
| 14 | 0x5caf27 | Chin | 8 | 0x752 (229) | 2.0 | Chin - forward / backward | sChinforward | Chin forward/backward | -0.260445..0.437894 |
| 15 | 0x5caf4d | Chin | 9 | 0x837 (232) | - | Chin - pronounced / recessed | sChinpronounced | Chin pronounced/recessed | -0.267772..0.451869 |
| 16 | 0x5caf73 | Chin | 10 | 0x91f (230) | - | Chin - retracted / jutting | sChinretracted | Chin retracted/jutting | -0.266864..0.402314 |
| 17 | 0x5caf99 | Chin | 11 | 0xa05 (225) | - | Chin - shallow / deep | sChinshallow | Chin shallow/deep | -0.244144..0.440117 |
| 18 | 0x5cafbf | Chin | 12 | 0xae6 (224) | - | Chin - small / large | sChinsmall | Chin small/large | -0.366275..0.285880 |
| 19 | 0x5cafe5 | Chin | 13 | 0xbc6 (223) | - | Chin - tall / short | sChintall | Chin tall/short | -0.300711..0.301843 |
| 20 | 0x5cb00b | Chin | 14 | 0xca5 (222) | - | Chin - wide / thin | sChinwide | Chin wide/thin | -0.232297..0.566238 |
| 21 | 0x5cb056 | Eyes | 15 | 0xd83 (220) | 2.0 | Eyes - down / up | sEyesdown | Eyes down/up | -0.349813..0.412419 |
| 22 | 0x5cb07c | Eyes | 16 | 0xe5f (224) | - | Eyes - small / large | sEyessmall | Eyes small/large | -0.237015..0.493974 |
| 23 | 0x5cb0a2 | Eyes | 17 | 0xf3f (232) | - | Eyes - tilt inward / outward | sEyestilt | Eyes tilt inward/outward | -0.496927..0.266898 |
| 24 | 0x5cb0c8 | Eyes | 18 | 0x1027 (227) | - | Eyes - together / apart | sEyestogether | Eyes together/apart | -0.271391..0.516672 |
| 25 | 0x5cb113 | Forehead | 24 | 0x157d (228) | 2.0 | Forehead - small / large | sForeheadsmall | Forehead small/large | -0.449847..0.513012 |
| 26 | 0x5cb139 | Forehead | 25 | 0x1661 (227) | - | Forehead - tall / short | sForeheadtall | Forehead tall/short | -0.315538..0.379828 |
| 27 | 0x5cb15f | Forehead | 26 | 0x1744 (234) | - | Forehead - tilt forward / back | sForeheadtilt | Forehead tilt forward/back | -0.193907..0.535865 |
| 28 | 0x5cb1aa | Jaw | 27 | 0x182e (229) | 2.0 | Jaw - retracted / jutting | sJawretracted | Jaw retracted/jutting | -0.266864..0.402314 |
| 29 | 0x5cb1d0 | Jaw | 28 | 0x1913 (221) | - | Jaw - wide / thin | sJawwide | Jaw wide/thin | -0.217941..0.375242 |
| 30 | 0x5cb1f6 | Jaw | 29 | 0x19f0 (229) | - | Jaw-Neck slope high / low | sJawNeck | Jaw-Neck slope high/low | -0.365286..0.582950 |
| 31 | 0x5cb21c | Jaw | 30 | 0x1ad5 (230) | - | Jawline - concave / convex | sJawline | Jawline concave/convex | -0.335302..0.395447 |
| 32 | 0x5cb267 | Mouth | 31 | 0x1bbb (226) | 2.0 | Mouth - drawn / pursed | sMouthdrawn | Mouth drawn/pursed | -0.264819..0.253036 |
| 33 | 0x5cb28d | Mouth | 32 | 0x1c9d (223) | - | Mouth - happy / sad | sMouthhappy | Mouth happy/sad | -0.245039..0.555537 |
| 34 | 0x5cb2b3 | Mouth | 33 | 0x1d7c (222) | - | Mouth - high / low | sMouthhigh | Mouth high/low | -0.319668..0.390310 |
| 35 | 0x5cb2d9 | Mouth | 34 | 0x1e5a (236) | - | Mouth - Lips deflated / inflated | sMouthlipsdeflated | Mouth lips deflated/inflated | -0.359420..0.318850 |
| 36 | 0x5cb2ff | Mouth | 35 | 0x1f46 (230) | - | Mouth - Lips large / small | sMouthlipslarge | Mouth lips large/small | -0.338444..0.287067 |
| 37 | 0x5cb325 | Mouth | 36 | 0x202c (237) | - | Mouth - lips puckered / retracted | sMouthlipspuckered | Mouth lips puckered/retracted | -0.283866..0.342754 |
| 38 | 0x5cb34b | Mouth | 37 | 0x2119 (234) | - | Mouth - protruding / retracted | sMouthprotruding | Mouth protruding/retracted | -0.397339..0.337736 |
| 39 | 0x5cb371 | Mouth | 38 | 0x2203 (226) | - | Mouth - tilt up / down | sMouthtilt | Mouth tilt up/down | -0.364107..0.371367 |
| 40 | 0x5cb397 | Mouth | 39 | 0x22e5 (232) | - | Mouth - underbite / overbite | sMouthunderbite | Mouth underbite/overbite | -0.345267..0.368549 |
| 41 | 0x5cb3bd | Mouth | 40 | 0x23cd (238) | - | Mouth-Chin distance - short / long | sMouthChin | Mouth-Chin distance short/long | -0.483899..0.282700 |
| 42 | 0x5cb408 | Nose | 41 | 0x24bb (232) | 2.0 | Nose - bridge shallow / deep | sNosebridgeshallow | Nose bridge shallow/deep | -0.368954..0.338034 |
| 43 | 0x5cb42e | Nose | 42 | 0x25a3 (230) | - | Nose - bridge short / long | sNosebridgeshort | Nose bridge short/long | -0.414199..0.356508 |
| 44 | 0x5cb454 | Nose | 43 | 0x2689 (220) | - | Nose - down / up | sNosedown | Nose down/up | -0.234390..0.482928 |
| 45 | 0x5cb47a | Nose | 44 | 0x2765 (225) | - | Nose - flat / pointed | sNoseflat | Nose flat/pointed | -0.419811..0.253232 |
| 46 | 0x5cb4a0 | Nose | 45 | 0x2846 (233) | - | Nose - nostril tilt down / up | sNosenostriltilt | Nose nostril tilt down/up | -0.383506..0.318772 |
| 47 | 0x5cb4c6 | Nose | 46 | 0x292f (233) | - | Nose - nostrils small / large | sNosenostrilssmall | Nose nostrils small/large | -0.292452..0.376343 |
| 48 | 0x5cb4ec | Nose | 47 | 0x2a18 (231) | - | Nose - nostrils wide / thin | sNosenostrilswide | Nose nostrils wide/thin | -0.388527..0.322873 |
| 49 | 0x5cb512 | Nose | 48 | 0x2aff (234) | - | Nose - region concave / convex | sNoseregion | Nose region concave/convex | -0.291826..0.339815 |
| 50 | 0x5cb538 | Nose | 49 | 0x2be9 (228) | - | Nose - sellion down / up | sNoseselliondown | Nose sellion down/up | -0.354621..0.387687 |
| 51 | 0x5cb55e | Nose | 50 | 0x2ccd (233) | - | Nose - sellion shallow / deep | sNosesellionshallow | Nose sellion shallow/deep | -0.345158..0.327785 |
| 52 | 0x5cb584 | Nose | 51 | 0x2db6 (233) | - | Nose - sellion shallow / deep | sNosesellionlower | Nose sellion lower shallow/deep | -0.402672..0.246884 |
| 53 | 0x5cb5aa | Nose | 52 | 0x2e9f (230) | - | Nose - sellion thin / wide | sNosesellionthin | Nose sellion thin/wide | -0.279485..0.372434 |
| 54 | 0x5cb5d0 | Nose | 53 | 0x2f85 (223) | - | Nose - short / long | sNoseshort | Nose short/long | -0.311899..0.362724 |
| 55 | 0x5cb5f6 | Nose | 54 | 0x3064 (225) | - | Nose - tilt down / up | sNosetilt | Nose tilt down/up | -0.352719..0.351922 |

- 未使用: `g0[55]` off=0x3145 size=225 label='Temples - thin / wide' wmin=-0.296188 wmax=0.278377（`Temples - thin / wide`。group0 は 56 本中 55 本だけ UI 使用）。

#### 2.3 Tone 29 本（selector=1 → si.ctl group2、各 50 重み） [確定(命令)]

| UI順 | spawn@ | pane | ctl=rec_idx | rec off (size) | xdef | si.ctl label | GMST EDID | UI 表示値 (GMST) | 重み min..max |
|---:|---|---|---:|---|---:|---|---|---|---|
| 1 | 0x5cb641 | General(Skin) | 28 | 0x5a56 (223) | 2.0 | Skin Flushed / Pale | sSkinflushed | Skin flushed/pale | -0.291082..0.281079 |
| 2 | 0x5cb667 | General(Skin) | 29 | 0x5b35 (227) | - | Skin Shade Dark / Light | sSkinshade | Skin shade dark/light | 0.000000..1.000000 |
| 3 | 0x5cb68d | General(Skin) | 30 | 0x5c18 (227) | - | Skin Tint Orange / Blue | sSkintintorange | Skin tint orange/blue | -0.292106..0.324118 |
| 4 | 0x5cb6b3 | General(Skin) | 31 | 0x5cfb (229) | - | Skin Tint Purple / Yellow | sSkintintpurple | Skin tint purple/yellow | -0.396448..0.313563 |
| 5 | 0x5cb6d9 | General(Skin) | 6 | 0x46c7 (227) | - | Cheek Blush Light / Red | sCheekblush | Cheek blush light/red | -0.301952..0.344945 |
| 6 | 0x5cb72a | Beard | 0 | 0x4172 (224) | 2.0 | Beard Flushed / Pale | sBeardflushed | Beard flushed/pale | -0.404142..0.411144 |
| 7 | 0x5cb753 | Beard | 1 | 0x4252 (222) | - | Beard Light / Dark | sBeardlight | Beard light/dark | -0.238031..0.581075 |
| 8 | 0x5cb77c | Beard | 2 | 0x4330 (229) | - | Beard Cheeks Light / Dark | sBeardcheeks | Beard cheeks light/dark | -0.363078..0.310067 |
| 9 | 0x5cb7a5 | Beard | 3 | 0x4415 (229) | - | Beard Circle Light / Dark | sBeardcircle | Beard circle light/dark | -0.348926..0.348926 |
| 10 | 0x5cb7ce | Beard | 4 | 0x44fa (229) | - | Beard Goatee Light / Dark | sBeardgoatee | Beard goatee light/dark | -0.249963..0.406940 |
| 11 | 0x5cb7f7 | Beard | 5 | 0x45df (232) | - | Beard Moustache Light / Dark | sBeardmoustache | Beard moustache light/dark | -0.376230..0.381233 |
| 12 | 0x5cb848 | Eye shades | 7 | 0x47aa (232) | 2.0 | Eye Sockets Bruised / Bright | sEyesocketsbruised | Eye sockets bruised/bright | -0.150931..0.835617 |
| 13 | 0x5cb871 | Eye shades | 8 | 0x4892 (228) | - | Eye Sockets Dark / Light | sEyesocketsdark | Eye sockets dark/light | -0.462162..0.421147 |
| 14 | 0x5cb89a | Eye shades | 16 | 0x4fb2 (224) | - | Eyelids Light / Dark | sEyelidslight | Eyelids light/dark | -0.127168..0.842112 |
| 15 | 0x5cb8c3 | Eye shades | 17 | 0x5092 (222) | - | Eyelids Pale / Red | sEyelidspale | Eyelids pale/red | -0.423122..0.499144 |
| 16 | 0x5cb8ec | Eye shades | 18 | 0x5170 (225) | - | Eyeliner Light / Dark | sEyeliner | Eyeliner light/dark | -0.463925..0.194969 |
| 17 | 0x5cb915 | Eye shades | 19 | 0x5251 (226) | - | Eyeshadow Light / Dark | sEyeshadow | Eyeshadow light/dark | -0.305849..0.279862 |
| 18 | 0x5cb966 | Eyebrows | 9 | 0x4976 (225) | 2.0 | Eyebrows Dark / Light | sEyebrowsdark | Eyebrows dark/light | -0.603165..0.381104 |
| 19 | 0x5cb98f | Eyebrows | 10 | 0x4a57 (223) | - | Eyebrows Low / High | sEyebrowslow | Eyebrows low/high | -0.248048..0.434085 |
| 20 | 0x5cb9b8 | Eyebrows | 11 | 0x4b36 (225) | - | Eyebrows Thick / Thin | sEyebrowsthick | Eyebrows thick/thin | -0.251921..0.770760 |
| 21 | 0x5cb9e1 | Eyebrows | 12 | 0x4c17 (230) | - | Eyebrows Very Thin / Thick | sEyebrowsvery | Eyebrows very thin/thick | -0.136997..0.863980 |
| 22 | 0x5cba0a | Eyebrows | 13 | 0x4cfd (231) | - | Eyebrows Lower Light / Dark | sEyebrowslower | Eyebrows lower light/dark | -0.415932..0.541912 |
| 23 | 0x5cba33 | Eyebrows | 14 | 0x4de4 (231) | - | Eyebrows Outer Light / Dark | sEyebrowsouter | Eyebrows outer light/dark | -0.238018..0.738055 |
| 24 | 0x5cba5c | Eyebrows | 15 | 0x4ecb (231) | - | Eyebrows Upper Dark / Light | sEyebrowsuppert | Eyebrows upper dark/light | -0.428199..0.338157 |
| 25 | 0x5cbaad | Mouth(Lips) | 22 | 0x54ff (223) | 2.0 | Lips Flushed / Pale | sLipsflushed | Lips flushed/pale | -0.350259..0.301223 |
| 26 | 0x5cbad6 | Mouth(Lips) | 23 | 0x55de (234) | - | Lipstick Dark Red / Light Blue | sLipstickdarkred | Lipstick dark red/light blue | -0.324742..0.311752 |
| 27 | 0x5cbaff | Mouth(Lips) | 24 | 0x56c8 (234) | - | Lipstick Dark Blue / Light Red | sLipstickdarkblue | Lipstick dark blue/light red | -0.223817..0.468617 |
| 28 | 0x5cbb50 | Nose shades | 25 | 0x57b2 (234) | 2.0 | Naso Labial Lines Light / Dark | sNasolabiallines | Naso labial lines light/dark | -0.443659..0.393698 |
| 29 | 0x5cbb79 | Nose shades | 26 | 0x589c (223) | - | Nares Small / Large | sNares | Nares small/large | -0.464055..0.349041 |

- 未使用（group2 33 本中 4 本）:
```text
g2[20] off=0x5333 size=232 label='Eyes Dark Brown / Light Blue' wmin=-0.324932 wmax=0.397916
g2[21] off=0x541b size=228 label='Eyes Whites Dim / Bright' wmin=-0.498035 wmax=0.400028
g2[27] off=0x597b size=219 label='Nose Pale / Red' wmin=-0.397787 wmax=0.250866
g2[32] off=0x5de0 size=225 label='Skin Tint Red / Green' wmin=-0.444099 wmax=0.232052
```

- 重みの疎らさ（実測）: `g2[29]`（Skin Shade Dark / Light, off=0x5b35）は **w[0]=1.0 のみ・他 49 個 0.0**（FGTS 要素 0 への one-hot）。group1 の `g1[8]`（Face - coronal shear, off=0x36d1）は w[1]=1.0 のみ、`g1[21]`（Nose - transverse shift, off=0x3e79）は w[0]=1.0 のみ。group0 は全 50 重みが非 0（one-hot なし）。 [確定(命令)]

- **group1（26 本, 各 30 重み）は UI のどのスライダからも参照されない**（UI の selector は 0/1、`FUN_005539e0` の k=selector*2+param3（param3=0）で k=0 か k=2 のみ。k=1 の group1 は選ばれない）。参考として全 26 本:
```text
g1[ 0] off=0x322a size=155 label='Brow Ridge - forward axis twist' wmin=-0.395501 wmax=0.302605
g1[ 1] off=0x32c5 size=157 label='Cheekbones - protrusion asymmetry' wmin=-0.376405 wmax=0.488949
g1[ 2] off=0x3362 size=146 label='Chin - chin axis twist' wmin=-0.356983 wmax=0.407904
g1[ 3] off=0x33f4 size=149 label='Chin - forward axis twist' wmin=-0.380744 wmax=0.399335
g1[ 4] off=0x3489 size=147 label='Chin - transverse shift' wmin=-0.456563 wmax=0.358031
g1[ 5] off=0x351c size=147 label='Eyes - height disparity' wmin=-0.466179 wmax=0.350974
g1[ 6] off=0x35af size=147 label='Eyes - transverse shift' wmin=-0.311973 wmax=0.470683
g1[ 7] off=0x3642 size=143 label='Face - coronal bend' wmin=-0.304684 wmax=0.386047
g1[ 8] off=0x36d1 size=144 label='Face - coronal shear' wmin=0.000000 wmax=1.000000
g1[ 9] off=0x3761 size=150 label='Face - vertical axis twist' wmin=-0.336161 wmax=0.526710
g1[10] off=0x37f7 size=153 label='Forehead - forward axis twist' wmin=-0.309217 wmax=0.437437
g1[11] off=0x3890 size=156 label='Mouth - corners transverse shift' wmin=-0.291303 wmax=0.603104
g1[12] off=0x392c size=150 label='Mouth - forward axis twist' wmin=-0.469252 wmax=0.354326
g1[13] off=0x39c2 size=148 label='Mouth - transverse shift' wmin=-0.316665 wmax=0.656414
g1[14] off=0x3a56 size=147 label='Mouth - twist and shift' wmin=-0.335913 wmax=0.408859
g1[15] off=0x3ae9 size=150 label='Mouth-Nose - coronal shear' wmin=-0.375885 wmax=0.427753
g1[16] off=0x3b7f size=153 label='Mouth-Nose - transverse shift' wmin=-0.158466 wmax=0.390731
g1[17] off=0x3c18 size=154 label='Nose - bridge transverse shift' wmin=-0.260302 wmax=0.450146
g1[18] off=0x3cb2 size=149 label='Nose - frontal axis twist' wmin=-0.513862 wmax=0.452889
g1[19] off=0x3d47 size=155 label='Nose - sellion transverse shift' wmin=-0.313492 wmax=0.401850
g1[20] off=0x3de2 size=151 label='Nose - tip transverse shift' wmin=-0.456201 wmax=0.308829
g1[21] off=0x3e79 size=147 label='Nose - transverse shift' wmin=0.000000 wmax=1.000000
g1[22] off=0x3f0c size=150 label='Nose - vertical axis twist' wmin=-0.379173 wmax=0.404368
g1[23] off=0x3fa2 size=156 label='Nose Region - frontal axis twist' wmin=-0.368488 wmax=0.392289
g1[24] off=0x403e size=153 label='Nostrils - frontal axis twist' wmin=-0.402836 wmax=0.437706
g1[25] off=0x40d7 size=151 label='Nostrils - transverse shift' wmin=-0.466193 wmax=0.446066
```

#### 2.4 非モーフ 6 本（control=-1 / selector=-1、si.ctl 非参照） [確定(命令)]

```text
call  spawn@     pane    va=GMST      GMST EDID       UI 表示
0     0x5ca55e   Main    b38f98       sAge            Age
1     0x5ca582   Main    b38fa0       sComplexion     Complexion
2     0x5ca698   Hair    b38fc0       sRed            Red
3     0x5ca6bc   Hair    b38fc8       sGreen          Green
4     0x5ca6e0   Hair    b38fd0       sBlue           Blue
5     0x5ca704   Hair    b38fd8       sLength         Length
```

### 3. 記録側 50/30/50 との対応・差の吸収

#### 3.1 実行時経路（index → control → 記録要素） [確定(命令)]

1. Builder `FUN_005ca010`: 90 回の `call 0x5c93f0`。push 順は `param_7`（xdefault フラグ）、`param_6`（selector）、`param_5`（control index）。`FUN_005c93f0` は `user6(0xFB4)` に row id、`user7(0xFB5)` に `param_5+1`、`user8(0xFB6)` に `param_6` を書く（v928 の範囲と一致、ただし抽出した 90 call の全即値は本稿 §2 が実測）。
2. `FUN_005c9ab0` → `FUN_005c6390` が `user7-1` を整数化して control index、`user8` を selector として `FUN_005539e0(block, selector, 0, controlIndex, target)` を呼ぶ（0x5c65c0 `call 0x5539e0`）。
3. `FUN_005539e0`（0x5539e0）: `k = selector*2 + param3`（0x553a2f `lea edi,[ebp+eax*2+0]`）。param3=0 なので **Shape(selector 0) → k=0、Tone(selector 1) → k=2**。
   - `FUN_0054f6c0`（0x54f6c0）で group k の `entry[controlIndex]` を取得（entry 0x34 B）。
   - `FUN_005538f0` で現在値、`FUN_005523c0` で重みベクトル×係数、`FUN_00552310` / `FUN_00551da0` で差分を係数コンテナへ加算（0x553a79〜0x553ae4）。係数コンテナは `block + k*0x18` で、TESNPC 側の FGGS（k=0, 50 f32） / FGGA（k=1, 30 f32） / FGTS（k=2, 50 f32）に対応する。
4. したがって **UI スライダ → 記録要素は 1:1 ではなく、`entry[controlIndex].weights[M]`（1×M 行）による線形写像**。Shape は group0 の 50 重み行 → FGGS 50 要素、Tone は group2 の 50 重み行 → FGTS 50 要素。

#### 3.2 差分 55-50=5 / 29-30=-1 の落ち先 [確定(命令)]（数値はスクリプトで検算）

- **Shape: 55 UI スライダ vs FGGS 50 要素**
  - 55 UI スライダは group0 の control 0..54 に **1 対 1 で重複なく**対応する（重複なし・欠落なし）。`FUN_005539e0` は各 control の **50 重み行**を 50 要素の FGGS に作用させる。
  - group0 の行列は 56×50（UI 使用分は 55×50）。浮動小数ガウス消去で **rank=50**（55×50 の行空間は 50 次元、**行の線形従属が 5 本分**）。つまり 55-50=5 は「5 本のスライダが記録から落ちる」のではなく、55 本のスライダ方向が 50 個の EGM/FGGS 基底に対して **5 次元の冗長性（線形従属）** を持つ形で吸収される。個別の 5 本が欠落するのではなく、全 55 本がそれぞれ 50 要素を更新できる。
  - なお group0 には UI 未使用の control 55（`Temples - thin / wide`）が 1 本余分にある（56 - 55 = 1）。これは 55-50=5 とは別の「レコード数と UI 本数の差」。
- **Tone: 29 UI スライダ vs 50 要素（FGTS）。「29-30=-1」は 30 要素記録（FGGA）との誤対応**
  - Tone スライダは selector=1 → k=2 → **group2（33 controls × 50 weights）** と **FGTS（50 f32）** を使う。group2 の 29 本使用行の行列は 29×50、**rank=29**（使用行に重複なし、29 本は独立）。残り 21 列分のモード方向は UI からは張られない（ただし全列に非 0 重みは存在）。
  - group2 の 33 本のうち UI 未使用は 4 本（20,21,27,32）。29 と 33 の差は 4。
  - **30 要素の記録は FGGA（geometry asymmetric, M=30）であり、対応する si.ctl は group1（26 controls × 30 weights）**。UI の selector は 0/1 かつ param3=0 なので k=0/2 しか選ばず、group1 と FGGA は chargen UI のスライダ経路からは一切呼ばれない（`FUN_005539e0` の k 式と 90 call の即値で確認）。したがって **「29-30=-1」は Tone スライダと FGGA 30 要素を 1:1 で比べたことによる見かけの差**であり、Tone の更新経路（29 → group2 33×50 → FGTS 50）には -1 の落ち先・重複は存在しない。 [確定(命令)(negative)]
  - Tone 内の実際の差は、UI 29 本 vs group2 33 本の未使用 4 本（20,21,27,32）と、29 行が 50 次元のうち 29 次元しか張らない点。

### 4. ラベルと UI 表示名の対応

- **UI ラベルは EXE 側の文字列**: 90 スライダのラベルは builder が `0xB38F98..0xB39318` のグローバル（`mov edx, ds:0xb3xxxx` → `0x419b10` → `FUN_005c93f0` の `user2(0xFB0)`）から設定する。付随表 `tmp/re/v780_gmst_cache.md` の global→EDID→表示値と突合し、90 本すべての EDID 文字列と表示文字列が `/mnt/d/re/Oblivion.exe` の実バイトに存在することを確認（90/90）。 [確定(命令)]
- **ESM には無い**: `Oblivion.esm` の GMST レコードは 382 件（全レコード 1,161,073 走査、4 B リード）で、90 本の EDID（`sAge`, `sFacebrow`, `sBrowRidge` など）は **ESM に 1 件も無い**（EDID 完全一致 0/90）。これらは EXE の static init thunk（`0x419A70`/`0x41BAE0` 登録、v780 の別表側 1926 件）が起動時に登録する既定値で、ESM の GMST ではない。 [確定(データ)(negative)]
- **一致比較**: 84 本の morph スライダについて si.ctl ラベル文字列と UI 表示文字列を比較。
  - 完全一致: **0 / 84**（si.ctl は `Group - ...` / Title Case、UI は GMST 既定の表記）。
  - 句読点・空白・大小文字を除いた正規化後一致: **83 / 84**。1 件だけ語の欠落あり。
  - 唯一の意味的不一致: **Shape control 51**（`call 0x5cb584`, si.ctl `g0[51]` off=0x2db6 size=233）
    - si.ctl: `Nose - sellion shallow / deep`
    - UI (GMST `sNosesellionlower`, `0xB39208`): `Nose sellion lower shallow/deep`（si.ctl 側に "lower" が無い）
  - それ以外は dash/スラッシュ周囲の空白・大小文字の差のみ。表の各行の「si.ctl label」と「UI 表示値」を並べて全件の対応を示す。UI 実行時は si.ctl ラベルではなく GMST 表示値が使われるため、si.ctl 側の表記差・1 件の "lower" 欠落は UI 表示に影響しない（si.ctl の該当レコードは control 51 として weights を使う）。 [確定(命令)] / [部分確定]（si.ctl ラベル文字列の実行時参照先は UI builder 以外を未確認）

## 陰性対照

### NC-1: 先頭 3 本・末尾 3 本の生バイト手読み [確定(命令)]

- 対象は group0 (Shape) と group2 (Tone) の先頭 3 本・末尾 3 本。生バイトは `/tmp/opencode/v937_si.ctl` から直接 `struct.unpack` した。`off` はグループ先頭の count 直後からの絶対ファイルオフセット、`size` は `200 + 4 + len`（group0/group2 とも M=50）。各行の次のレコード offset が `off+size` に一致し、末尾レコードの次が group 境界（g0 末尾 → 0x3226 = group1 count、g2 末尾 → 0x5ec1 = group3 count）に一致する。

```text
g0[ 0] off=0x0024 size=227 | w[0..1] bytes 28 80 d0 bb 17 77 52 3c -> -0.0063629337, 0.0128457760 | w[48..49] bytes e9 29 eb bc 1a 37 bf 3c -> -0.0287065078, 0.0233417042 | len@00ec = 17 00 00 00 = 23 | label bytes 42726f77205269646765202d2068696768202f206c6f77 = 'Brow Ridge - high / low'
g0[ 1] off=0x0107 size=232 | w[0..1] bytes 4a 46 9e ba d5 6f d2 3c -> -0.0012075391, 0.0256880913 | w[48..49] bytes 4f 1d c2 3c 75 0e 72 bc -> 0.0236956161, -0.0147739546 | len@01cf = 1c 00 00 00 = 28 | label bytes 42726f7720526964676520496e6e6572202d207570202f20646f776e = 'Brow Ridge Inner - up / down'
g0[ 2] off=0x01ef size=232 | w[0..1] bytes bd 6d 17 3c f2 3b 15 3d -> 0.0092424722, 0.0364341214 | w[48..49] bytes 0b 5b 1e bc 6c 98 e1 3b -> -0.0096652610, 0.0068846252 | len@02b7 = 1c 00 00 00 = 28 | label bytes 42726f77205269646765204f75746572202d207570202f20646f776e = 'Brow Ridge Outer - up / down'
g0[53] off=0x2f85 size=223 | w[0..1] bytes 79 0a 3d 3c 84 de eb 3c -> 0.0115381414, 0.0287926272 | w[48..49] bytes 22 bf fa 3d 92 a3 db bd -> 0.1224348694, -0.1072455794 | len@304d = 13 00 00 00 = 19 | label bytes 4e6f7365202d2073686f7274202f206c6f6e67 = 'Nose - short / long'
g0[54] off=0x3064 size=225 | w[0..1] bytes d0 ff 04 3d e1 a3 a3 3b -> 0.0324705243, 0.0049939011 | w[48..49] bytes cc c6 b9 bd 7c c3 b5 3d -> -0.0907112062, 0.0887517631 | len@312c = 15 00 00 00 = 21 | label bytes 4e6f7365202d2074696c7420646f776e202f207570 = 'Nose - tilt down / up'
g0[55] off=0x3145 size=225 | w[0..1] bytes 0e db 3e bd 4b de 42 bd -> -0.0465956256, -0.0475752763 | w[48..49] bytes b6 64 f4 3c f0 d8 09 3d -> 0.0298331790, 0.0336541533 | len@320d = 15 00 00 00 = 21 | label bytes 54656d706c6573202d207468696e202f2077696465 = 'Temples - thin / wide'
g2[ 0] off=0x4172 size=224 | w[0..1] bytes a5 d8 75 3d 37 1e 03 bb -> 0.0600210615, -0.0020007023 | w[48..49] bytes ed 5b 61 3d 18 11 55 bc -> 0.0550193079, -0.0130045637 | len@423a = 14 00 00 00 = 20 | label bytes 426561726420466c7573686564202f2050616c65 = 'Beard Flushed / Pale'
g2[ 1] off=0x4252 size=222 | w[0..1] bytes e7 60 8f bd ab 61 64 3e -> -0.0700090453, 0.2230288237 | w[48..49] bytes 56 be 73 be e7 60 0f 3d -> -0.2380307615, 0.0350045227 | len@431a = 12 00 00 00 = 18 | label bytes 4265617264204c69676874202f204461726b = 'Beard Light / Dark'
g2[ 2] off=0x4330 size=229 | w[0..1] bytes 75 ae 1b bd 0c 26 85 3d -> -0.0380081721, 0.0650139749 | w[48..49] bytes 0f e0 23 bd 12 7b 3d be -> -0.0400086008, -0.1850397885 | len@43f8 = 19 00 00 00 = 25 | label bytes 426561726420436865656b73204c69676874202f204461726b = 'Beard Cheeks Light / Dark'
g2[30] off=0x5c18 size=227 | w[0..1] bytes 1d 69 e3 3d 65 56 60 3e -> 0.1110403314, 0.2190795690 | w[48..49] bytes d4 5c 37 3e 98 75 e5 bd -> 0.1790650487, -0.1120406985 | len@5ce0 = 17 00 00 00 = 23 | label bytes 536b696e2054696e74204f72616e6765202f20426c7565 = 'Skin Tint Orange / Blue'
g2[31] off=0x5cfb size=229 | w[0..1] bytes f0 53 71 3d 1d b2 d4 bc -> 0.0589179397, -0.0259638373 | w[48..49] bytes c3 e3 82 bd 4b 10 b8 3d -> -0.0639109835, 0.0898748264 | len@5dc3 = 19 00 00 00 = 25 | label bytes 536b696e2054696e7420507572706c65202f2059656c6c6f77 = 'Skin Tint Purple / Yellow'
g2[32] off=0x5de0 size=225 | w[0..1] bytes 00 00 00 00 a1 43 34 3e -> 0.0000000000, 0.1760392338 | w[48..49] bytes ea 19 83 3a 7d d8 cc 3d -> 0.0010002230, 0.1000222936 | len@5ea8 = 15 00 00 00 = 21 | label bytes 536b696e2054696e7420526564202f20477265656e = 'Skin Tint Red / Green'
```

- 手読み結果と表の一致:
  - `g0[0]` の先頭 8 B `28 80 d0 bb 17 77 52 3c` を f32 LE 2 個として読むと `-0.0063629337, 0.0128457760`（表の control 0 の重み範囲 [-0.461466, 0.318547] の内側）。`off+200 = 0xec` の 4 B `17 00 00 00` = 23 が label_len、続く 23 B `42 72 6f 77 ...` = `Brow Ridge - high / low`。size = 200+4+23 = 227、0x24+227 = 0x107（=g0[1] off）。
  - `g0[1]` off=0x107 size=232、`len=28`（0x1c）、label=`Brow Ridge Inner - up / down`、次 off=0x1ef（=g0[2]）。
  - `g0[2]` off=0x1ef size=232、`len=28`、label=`Brow Ridge Outer - up / down`。
  - `g0[53]` off=0x2f85 size=223、`len=19`、label=`Nose - short / long`、次 off=0x3064（=g0[54]）。
  - `g0[54]` off=0x3064 size=225、`len=21`、label=`Nose - tilt down / up`、次 off=0x3145（=g0[55]）。
  - `g0[55]` off=0x3145 size=225、`len=21`、label=`Temples - thin / wide`、end 0x3226（=group1 count 位置）。
  - `g2[0]` off=0x4172 size=224、`len=20`、label=`Beard Flushed / Pale`、次 off=0x4252（=g2[1]）。
  - `g2[1]` off=0x4252 size=222、`len=18`、label=`Beard Light / Dark`、次 off=0x4330（=g2[2]）。
  - `g2[2]` off=0x4330 size=229、`len=25`、label=`Beard Cheeks Light / Dark`。
  - `g2[30]` off=0x5c18 size=227、`len=23`、label=`Skin Tint Orange / Blue`、次 off=0x5cfb（=g2[31]）。
  - `g2[31]` off=0x5cfb size=229、`len=25`、label=`Skin Tint Purple / Yellow`、次 off=0x5de0（=g2[32]）。
  - `g2[32]` off=0x5de0 size=225、`len=21`、label=`Skin Tint Red / Green`、end 0x5ec1（=group3 count 位置, count=0）。
- したがって「1 レコード = 200 B 重み + 4 B len + len B ラベル」の手読みが表・パーサ出力と全 12 点で一致。末尾側 6 本も同じ式・連続オフセットで閉じる。 [確定(命令)]

### NC-2: 0..1 以外の範囲と既定値 [確定(命令)]

- si.ctl の重みは 0..1 に収まらない: 全 5,230 重み中 2,434 個が 0..1 外。実測最小/最大は group0 `-0.6977078319 / 0.6500365734`、group1 `-0.5138621926 / 1.0`、group2 `-0.6031646729 / 1.0`（0.0 を含む行あり; group0 は 0 値なし）。「重みは 0..1」という仮説は否定。 [確定(命令)(negative)]
- UI スライダの値域は XML テンプレートで 0..1（min=0, max=1, step=0.04 / Xbox 0.05, jump=0.1）。ただし **xdefault=2.0（0xFF0）が 15 本の先頭スライダで設定され、0..1 の外**（EXE `[0xa379b4]` = 2.0f、`0x5c9602..0x5c9619`）。Tone の目標係数は `20*user0 - 10` で -10..+10（EXE `[0xa46e48]`=20.0 double, `[0xa3f3e8]`=10.0 double）。シード値は `FUN_005c6860` 依存で固定値ではない。 [確定(命令)] / [確定(XML)]
- 「55 Shape と 29 Tone のラベルは si.ctl 上で UI 表示名と完全一致する」という仮説は否定（完全一致 0/84、正規化一致 83/84、1 件は "lower" 欠落）。「si.ctl のラベルは ESM の GMST にある」という仮説も否定（ESM GMST 382 件中 0 件、EXE 側 init thunk 登録）。 [確定(命令)(negative)] / [確定(データ)(negative)]

## 判定

```text
条件1  si.ctl の全長・レコード構造・1本のバイト数・ヘッダ・レコード数・フィールドをパーサ付きで確定
       → PASS。338,421 B = header 0x20 + 4 groups 24,229 B + tail 314,160 B。
       ヘッダ 0x20 B、group0/1/2/3 = 56/26/33/0 件、record = f32[50/30/50/0] + u32 len + label[len]（可変長・式で一意）。
       FUN_00553140→0x6ed850→0x6ef020→0x6ee270、entry 0x34 B。tail 314,160 B は FUN_006ee270 が読む（v928 の未使用記述を訂正）。
       tail の 3 ブロックは SDK CTL 仕様の PrtOffLinCtrls×5 / OffLinCtrl×20 / density×5 とサイズ・構成一致。
条件2  55 Shape + 29 Tone のラベル・範囲・既定値・順序を全件表・90 本との関係
       → PASS。55+29+6=90 を全件表化（spawn@/ctl/rec offset/size/xdef/si label/GMST EDID/UI表示/重み範囲）。
       si.ctl に範囲・既定値フィールドは無く、UI 範囲 0..1（XML）・xdefault=2.0（15 本）・Tone 目標 -10..10・初期値は FUN_005c6860 シード。
       未使用 = g0[55] 1 本 + g1[26 本] + g2[20,21,27,32] 4 本。
条件3  50/30/50 との差の吸収箇所（index→slider/control、55-50=5、29-30=-1）
       → PASS。Shape 55→group0(56×50) の 55×50 行列（rank=50、5 本分は線形従属として吸収、個別欠落なし）。
       Tone 29→group2(33×50) の 29×50 行列（rank=29、未使用 4 本）。30 要素 FGGA は group1(26×30) で UI 非参照、
       「29-30=-1」は別配列との見かけの差で、実経路に落ち先/重複なし。
条件4  ラベルと UI 表示名の一致/不一致・対応
       → PASS。完全一致 0/84、正規化一致 83/84、唯一の意味差は Shape ctl51（si: "Nose - sellion shallow / deep" / UI: "Nose sellion lower shallow/deep", sNosesellionlower）。
       UI 表示は EXE static init GMST（ESM GMST 382 件には 0/90）、si.ctl ラベルは UI 表示に不使用（表示は GMST）。
陰性対照 NC-1（先頭3/末尾3 生バイト手読み）→ PASS（g0[0..2], g0[53..55], g2[0..2], g2[30..32] の 12 点で式・境界・ラベル一致）。
陰性対照 NC-2（0..1 外の範囲・既定値）→ PASS（重み 2434/5230 が 0..1 外、xdefault=2.0 が 15 本、Tone 目標 -10..10）。
停止条件: 可変長だが 1 本の長さは 4*M+4+len で一意に定まり全件境界一致（停止条件1 非該当）。
          ラベルは ID でなく英字文字列（停止条件2 非該当）。
```

## 未確認

- tail 314,160 B の各配列（PrtOffLinCtrls/OffLinCtrl/density）を実行時に読む関数・計算式。読込構造・サイズ・SDK 仕様との対応は §1.4 で確定済みだが、消費側の利用は本レーン未確認（v928 U-3 の未解読範囲を読込構造と仕様対応まで確定した）。
- `si.ctl` のラベル文字列（entry+0x18 の std::string）の UI 以外の参照先（デバッグ/編集用途）。chargen UI の表示は GMST 側を使う。
- `FUN_005c93f0` の `0xfb1`（user3）に対する -2147483648.0 / シード値 / 0.0 の 3 連 SetFloat の意図（既定値・manual set 値の初期化詳細）。
- group1 26 本（30 重み）と FGGA 30 要素を実際に使う経路（chargen RaceSexMenu 外。別チケットで追う想定）。

## 次

1. #295 へ進んでよい（AE ゲート: 停止条件非該当、条件1..4 と陰性対照 NC-1/NC-2 を満たす）。
2. `FNAM`/`RACE.SNAM`・TRI `Md`/`Ms`・`FUN_005c7800` の Tone 時呼び出しは v928 の「次」1-3 のまま別チケットで追う。
3. si.ctl tail の統計行列の消費側（`FUN_006ee270` 格納先の参照関数）は #295 の残 RE として扱う。
