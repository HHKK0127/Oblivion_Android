id: v926
title: v926 — RACE INDX が指す biped slot テーブルの正体
claim: 19 要素の単一 biped slot テーブルは EXE に存在しない** [確定(命令)(negative)]。RACE の INDX は名前テーブルを引かず、TESRace 内の **head 9 要素配列**と **body 2 性別×5 要素配列**へ **添字をそのまま使って直接格納/参照される**（0x5
status: confirmed
kind: 確定
targets: 0xb06588, 0x1b8, 0x224, 0xb06574, 0xb10ca8, 0xb065c8, 0x8000, 0x469380, 0x47ac0b, 0x52be80, 0x0010, 0x1000
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-16
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "入力 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B、ImageBase `0x400000`）。"}
  - {target: 0x400, status: hypothesis, text: "セクション対応: `.text` file `0x400`→VA `0x401000`、`.rdata` file `0x627200`→VA `0xa28000`、`.data` file `0x700c00`→VA `0xb02000`（RAW 範囲は `.data` `0x700c00..0x731800`）。"}
  - {target: 0x01, status: hypothesis, text: "4. armor/clothing BMDT biped flags（現行コメントの `0x01 head, 0x08 body...`）との対応（global biped slot 番号）を表にする。"}
  - {target: 0x000223C7, status: hypothesis, text: "5. Khajiit `0x000223C7` の INDX 19 個とテーブル要素の対応例を 1 つ出す。"}
  - {target: 0x52dd9f, status: hypothesis, text: "- **19 要素の単一 biped slot テーブルは EXE に存在しない** [確定(命令)(negative)]。RACE の INDX は名前テーブルを引かず、`TESRace` 内の **head 9 要素配列**と **body 2 性別×5 要素配列**へ **添字をそのまま使って直接格納/参照される**（`0x52dd9f`〜`0x52ddfc`）[確定(命令)]。"}
  - {target: 0x52c0cb, status: hypothesis, text: "- 「19」は RACE レコード内の INDX サブレコード総数（head 9 + male 5 + female 5）であって、テーブル長ではない。EXE 側の serialization も 9 → 2×5 に分けて書き出す（`0x52c0cb: cmp edi,0x9`、`0x52c152: cmp edi,0x5`、`0x52c15d: cmp eax,0x2`）[確定(命令)]。"}
  - {target: 0xb06588, status: hypothesis, text: "- 名前付きテーブルとして実在するのは **16 要素の global biped slot 名テーブル `0xb06588`**（`Head`..`Tail`）であり、これは BMDT の bit 0..15 と 1:1 対応する。RACE INDX の head 0..8 はこのテーブルの添字ではない（陰性対照参照）[確定(命令)]。"}
  - {target: 0xb10ca8, status: hypothesis, text: "- RACE の head 9 スロットの名前は別の **9 要素 FaceGen パーツ名テーブル `0xb10ca8`** が持つ [確定(命令)]。body 5 スロットは global biped slot `{2,3,4,5,15}` に対応する [確定(命令)]。"}
  - {target: 0xb06588, status: hypothesis, text: "#### 1.1 global biped slot 名テーブル `0xb06588`（16 要素、各 4B 文字列ポインタ）"}
  - {target: 0x524493, status: confirmed, text: "`0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`、ループ終端 `0x5244c0: cmp esi,0x10`（`esi=0..15`）で参照される [確定(命令)]。"}
  - {target: 0x47ac0b, status: confirmed, text: "`0x47ac0b: cmp esi,0xb06588` は直前の 5 要素リスト `0xb06574` の終端比較 [確定(命令)]。"}
  - {target: 0xb06588, status: hypothesis, text: "即値 `0xb06588` の参照は `.text` 内で `0x47a9a6` / `0x47ac0b` / `0x47ae1c` / `0x47c2f5` / `0x524493` の 5 箇所のみ（RACE loader `0x52d800` には無い）[確定(命令)]。"}
  - {target: 0xb06588, status: confirmed, text: "0      0xb06588   0xa3cc08   0xa3cc08    Head           0x0001"}
  - {target: 0xb0658c, status: confirmed, text: "1      0xb0658c   0xa3cc00   0xa3cc00    Hair           0x0002"}
  - {target: 0xb06590, status: confirmed, text: "2      0xb06590   0xa3cbf4   0xa3cbf4    UpperBody      0x0004"}
  - {target: 0xb06594, status: confirmed, text: "3      0xb06594   0xa3cbe8   0xa3cbe8    LowerBody      0x0008"}
  - {target: 0xb06598, status: confirmed, text: "4      0xb06598   0xa3cbe0   0xa3cbe0    Hand           0x0010"}
  - {target: 0xb0659c, status: confirmed, text: "5      0xb0659c   0xa3cbd8   0xa3cbd8    Foot           0x0020"}
  - {target: 0xb065a0, status: confirmed, text: "6      0xb065a0   0xa3cbcc   0xa3cbcc    RightRing      0x0040"}
  - {target: 0xb065a4, status: confirmed, text: "7      0xb065a4   0xa3cbc0   0xa3cbc0    LeftRing       0x0080"}
  - {target: 0xb065a8, status: confirmed, text: "8      0xb065a8   0xa3cbb8   0xa3cbb8    Amulet         0x0100"}
  - {target: 0xb065ac, status: confirmed, text: "9      0xb065ac   0xa348dc   0xa348dc    Weapon         0x0200"}
  - {target: 0xb065b0, status: confirmed, text: "10     0xb065b0   0xa3cc24   0xa3cc24    BackWeapon     0x0400"}
  - {target: 0xb065b4, status: confirmed, text: "11     0xb065b4   0xa3cc18   0xa3cc18    SideWeapon     0x0800"}
  - {target: 0xb065b8, status: confirmed, text: "12     0xb065b8   0xa3cc10   0xa3cc10    Quiver         0x1000"}
  - {target: 0xb065bc, status: confirmed, text: "13     0xb065bc   0xa33bfc   0xa33bfc    Shield         0x2000"}
  - {target: 0xb065c0, status: confirmed, text: "14     0xb065c0   0xa3cab8   0xa3cab8    Torch          0x4000"}
  - {target: 0xb065c4, status: confirmed, text: "15     0xb065c4   0xa3cbb0   0xa3cbb0    Tail           0x8000"}
  - {target: 0xb065c8, status: hypothesis, text: "#### 1.2 `0xb065c8`（16 要素 int、global biped slot → 付属インデックス/-1）"}
  - {target: 0x47abe2, status: hypothesis, text: "`0x47abe2: mov ecx,DWORD PTR [eax*4+0xb065c8]`、`0x4795eb`、`0x479a41`、`0x47a8a5`、`0x47bf14` で参照 [確定(命令)]。"}
  - {target: 0xb06574, status: hypothesis, text: "#### 1.3 `0xb06574`（5 要素 int、RACE body が使う global biped slot 番号）"}
  - {target: 0x47abdb, status: hypothesis, text: "`0x47abdb: mov esi,0xb06574`、`0x47ac08: add esi,0x4`、`0x47ac0b: cmp esi,0xb06588` のループで参照 [確定(命令)]。"}
  - {target: 0x52be80, status: hypothesis, text: "各要素が `0x52be80` に渡される（`0x47abfa: call 0x52be80`）[確定(命令)]。"}
  - {target: 0xb06574, status: confirmed, text: "0xb06574 value:    2    3    4    5    15"}
  - {target: 0x0004, status: hypothesis, text: "BMDT bit:          0x0004     0x0008     0x0010 0x0020 0x8000"}
  - {target: 0xb06550, status: hypothesis, text: "#### 1.4 `0xb06550`（9 要素ポインタ、biped 付属ボーン名。RACE INDX とは無関係）"}
  - {target: 0x47a9a6, status: hypothesis, text: "`0x47a9a6` 等で `0xb06588` と並ぶ別テーブル。`0xb065c8` の 0..8 がこのテーブルの添字になる [確定(命令)]（`0xb06550..0xb06570` の 9 本、終端 `0xb06574`）[部分確定]。"}
  - {target: 0xa3caac, status: hypothesis, text: "値: `Bip01 Head` (`0xa3caac`) / `Bip01 R Finger1` (`0xa3cc40`) / `Bip01 L Finger1` (`0xa3cc30`) / `Weapon` (`0xa348dc`) / `BackWeapon` (`0xa3cc24`) / `SideWeapon` (`0xa3cc18`) / `Quiver` (`0xa3cc10`) / `Bip01 L ForearmTwist` (`0xa3cac0`) / `Torch` (`0xa3cab8`)。"}
  - {target: 0xb10ca8, status: hypothesis, text: "#### 1.5 head 9 パーツ名テーブル `0xb10ca8`（9 要素、FaceGen ノード名）"}
  - {target: 0x52ce18, status: hypothesis, text: "`0x52ce18`〜`0x52ce8f` の同一ループ添字 `[esp+0x14]` を `0x52bc50`（head model getter）と `0x52bd00`（head icon getter）に渡し、`0x52cf05: mov ebp,DWORD PTR [ebp*4+0xb10ca8]` で名前を引く [確定(命令)]。"}
  - {target: 0xb10ca8, status: hypothesis, text: "0          0xb10ca8  0xa5478c     FaceGenFace"}
  - {target: 0xb10cac, status: hypothesis, text: "1          0xb10cac  0xa53f14     FaceGenEars"}
  - {target: 0xb10cb0, status: hypothesis, text: "2          0xb10cb0  0xa53f14     FaceGenEars"}
  - {target: 0xb10cb4, status: hypothesis, text: "3          0xb10cb4  0xa5477c     FaceGenMouth"}
  - {target: 0xb10cb8, status: hypothesis, text: "4          0xb10cb8  0xa54768     FaceGenTeethLower"}
  - {target: 0xb10cbc, status: hypothesis, text: "5          0xb10cbc  0xa54754     FaceGenTeethUpper"}
  - {target: 0xb10cc0, status: hypothesis, text: "6          0xb10cc0  0xa54744     FaceGenTongue"}
  - {target: 0xb10cc4, status: hypothesis, text: "7          0xb10cc4  0xa53c58     FaceGenEyeLeft"}
  - {target: 0xb10cc8, status: hypothesis, text: "8          0xb10cc8  0xa53c48     FaceGenEyeRight"}
  - {target: 0xb10ccc, status: hypothesis, text: "既定値配列 `0xb10ccc`（head MODL 9）・`0xb10cf0`（head ICON 9）・`0xb10d14`（body ICON 2×5）は `0x52b840` 内で参照される [確定(命令)]。"}
  - {target: 0x52b8e3, status: hypothesis, text: "- head ループ: `0x52b8e3`〜`0x52b920`。`0x52b8eb: mov ecx,[ebx+0xb10ccc]`（モデル）、`0x52b903: mov eax,[ebx+0xb10cf0]`（アイコン）、`0x52b914: add ebx,4`、`0x52b917: add esi,0x18`（+0xe0 配列）、`0x52b91a: add edi,0xc`（+0x1b8 配列）、`0x52b91d: cmp ebx,0x24` / `0x52b920: jb` → **9 回** [確定(命令)]。"}
  - {target: 0x52b928, status: hypothesis, text: "- body ループ: `0x52b928: mov edi,0xb10d14`、`[esp+0x14]=2` (`0x52b937`)、内側 `ebx=5` (`0x52b940`)、`0x52b95d: add esi,0xc`（+0x224 配列）、`0x52b960: sub ebx,1` / `0x52b963: jne` → **5 回**、外側 `0x52b971: add ebx,0x18`（+0xb0 配列）、`0x52b974: sub [esp+0x14],1` / `0x52b97d: jne` → **2 回（性別）** [確定(命令)]。"}
  - {target: 0xb10ccc, status: hypothesis, text: "head MODL 0xb10ccc (9):"}
  - {target: 0xa54720, status: hypothesis, text: "0 Characters\\Imperial\\HeadHuman.nif (0xa54720)"}
  - {target: 0xa546fc, status: hypothesis, text: "1 Characters\\Imperial\\EarsHuman.nif (0xa546fc)"}
  - {target: 0xa546fc, status: hypothesis, text: "2 Characters\\Imperial\\EarsHuman.nif (0xa546fc)"}
  - {target: 0xa546d8, status: hypothesis, text: "3 Characters\\Imperial\\MouthHuman.nif (0xa546d8)"}
  - {target: 0xa546b0, status: hypothesis, text: "4 Characters\\Imperial\\TeethLowerHuman.nif (0xa546b0)"}
  - {target: 0xa54688, status: hypothesis, text: "5 Characters\\Imperial\\TeethUpperHuman.nif (0xa54688)"}
  - {target: 0xa54664, status: hypothesis, text: "6 Characters\\Imperial\\TongueHuman.nif (0xa54664)"}
  - {target: 0xa5463c, status: hypothesis, text: "7 Characters\\Imperial\\EyeLeftHuman.nif (0xa5463c)"}
  - {target: 0xa54614, status: hypothesis, text: "8 Characters\\Imperial\\EyeRightHuman.nif (0xa54614)"}
  - {target: 0xb10cf0, status: hypothesis, text: "head ICON 0xb10cf0 (9):"}
  - {target: 0xa545f0, status: hypothesis, text: "0 Characters\\Imperial\\HeadHuman.dds (0xa545f0)"}
  - {target: 0xa545cc, status: hypothesis, text: "1 Characters\\Imperial\\EarsHuman.dds (0xa545cc)"}
  - {target: 0xa545cc, status: hypothesis, text: "2 Characters\\Imperial\\EarsHuman.dds (0xa545cc)"}
  - {target: 0xa545a8, status: hypothesis, text: "3 Characters\\Imperial\\MouthHuman.dds (0xa545a8)"}
  - {target: 0xa54580, status: hypothesis, text: "4 Characters\\Imperial\\TeethLowerHuman.dds (0xa54580)"}
  - {target: 0xa54558, status: hypothesis, text: "5 Characters\\Imperial\\TeethUpperHuman.dds (0xa54558)"}
  - {target: 0xa54534, status: hypothesis, text: "6 Characters\\Imperial\\TongueHuman.dds (0xa54534)"}
  - {target: 0x0, status: hypothesis, text: "7 0x0 (null)"}
  - {target: 0x0, status: hypothesis, text: "8 0x0 (null)"}
  - {target: 0xb10d14, status: hypothesis, text: "body ICON 0xb10d14 (2×5 = 10):"}
  - {target: 0xa54508, status: hypothesis, text: "0 (male 0)   Characters\\Imperial\\Male\\UpperBodyMale.dds (0xa54508)"}
  - {target: 0xa544e0, status: hypothesis, text: "1 (male 1)   Characters\\Imperial\\Male\\LegMale.dds (0xa544e0)"}
  - {target: 0xa544b8, status: hypothesis, text: "2 (male 2)   Characters\\Imperial\\Male\\HandMale.dds (0xa544b8)"}
  - {target: 0xa544b8, status: hypothesis, text: "3 (male 3)   Characters\\Imperial\\Male\\HandMale.dds (0xa544b8)   ※slot2 と同一ポインタ"}
  - {target: 0x0, status: hypothesis, text: "4 (male 4)   0x0 (null)"}
  - {target: 0xa54488, status: hypothesis, text: "5 (female 0) Characters\\Imperial\\Female\\UpperBodyFemale.dds (0xa54488)"}
  - {target: 0xa5445c, status: hypothesis, text: "6 (female 1) Characters\\Imperial\\Female\\LegFemale.dds (0xa5445c)"}
  - {target: 0xa54430, status: hypothesis, text: "7 (female 2) Characters\\Imperial\\Female\\HandFemale.dds (0xa54430)"}
  - {target: 0xa54430, status: hypothesis, text: "8 (female 3) Characters\\Imperial\\Female\\HandFemale.dds (0xa54430) ※slot2 と同一ポインタ"}
  - {target: 0x0, status: hypothesis, text: "9 (female 4) 0x0 (null)"}
  - {target: 0x52d800, status: hypothesis, text: "### 2. RACE loader `0x52d800` の INDX 処理（命令列）"}
  - {target: 0x52d872, status: hypothesis, text: "- タグ分岐: `NAM0` → `0x52d872: cmp esi,0x304d414e` / `0x52d878: je 0x52d8a3` → `0x52d8a3: mov BYTE [ebp-0x5],1`。`NAM1` → `0x52d87a: cmp esi,0x314d414e` / `0x52d880: je 0x52d89a` → `0x52d89a: mov BYTE [ebp-0x5],0` [確定(命令)]。"}
  - {target: 0x52de80, status: hypothesis, text: "- 性別マーカー: ジャンプテーブル `0x52de80`/`0x52deac` 経由。`MNAM`（index 9 → handler `0x52da5d`）で `0x52da5d: mov DWORD [ebp-0x1c],0`（male）、`FNAM`（index 2 → handler `0x52da51`）で `0x52da51: mov DWORD [ebp-0x1c],1`（female）[確定(命令)]。"}
  - {target: 0x52dd80, status: hypothesis, text: "- INDX 本体: `0x52dd80: cmp esi,0x58444e49` / `0x52dd86: je 0x52de36`。`0x52de36`〜`0x52de3c: call 0x4510e0` が 4B を `[ebp-0x18]` に読む [確定(命令)]。"}
  - {target: 0x52de41, status: hypothesis, text: "- head 判定: `0x52de41: cmp BYTE [ebp-0x5],0` / `0x52de45: je 0x52dd4c`（body ではここで旧スロット破棄を飛ばす）。head 時は `0x52de4b`〜`0x52de79` で同じインデックスの既存オブジェクトを破棄/初期化する（`+0xe0 + idx*0x18` と `+0x1b8 + idx*0xc`）[確定(命令)]。"}
  - {target: 0x52dd95, status: hypothesis, text: "- head/body 分岐: `0x52dd95: cmp BYTE [ebp-0x5],0` / `0x52dd99: je 0x52dde1` [確定(命令)]。"}
  - {target: 0x52dd8c, status: hypothesis, text: "- `0x52dd8c: call 0x46ff00` はタグ == `0x4e4f4349` (`ICON`) 判定（`FUN_0046ff00`: `return param_1 == 0x4E4F4349`）[確定(命令)]。"}
  - {target: 0x52dd9f, status: hypothesis, text: "- ICON: `0x52dd9f: mov eax,[ebp-0x18]` → `0x52dda2: lea edx,[eax+eax*2]` → `0x52dda5: lea eax,[ebx+edx*4+0x1b8]` → `0x52ddae: call 0x4700e0`。**`TESRace+0x1b8 + idx*0xc`** [確定(命令)]。"}
  - {target: 0x52ddb8, status: hypothesis, text: "- MODL/MODB/MODT: `0x52ddb8: call 0x46d3d0`（`FUN_0046d3d0` は `0x42444f4d`/`0x4c444f4d`/`0x54444f4d` 判定）→ `0x52ddc5: mov eax,[ebp-0x18]` → `0x52ddc8: lea ecx,[eax+eax*2]` → `0x52ddcb: lea edx,[ebx+ecx*8+0xe0]` → `0x52ddd4: call 0x46db00`。**`TESRace+0xe0 + idx*0x18`** [確定(命令)]。"}
  - {target: 0x52dde5, status: hypothesis, text: "- ICON: `0x52dde5: mov ecx,[ebp-0x1c]`（sex）→ `0x52dde8: mov eax,[ebp-0x18]`（idx）→ `0x52ddeb: lea eax,[eax+ecx*4]` → `0x52ddee: add eax,ecx`（**idx + 5*sex**）→ `0x52ddf0: lea ecx,[eax+eax*2]` → `0x52ddf3: lea edx,[ebx+ecx*4+0x224]` → `0x52ddfc: call 0x4700e0`。**`TESRace+0x224 + (idx + 5*sex)*0xc`** [確定(命令)]。"}
  - {target: 0x52de09, status: hypothesis, text: "- MODL/MODB/MODT: `0x52de09: call 0x46d3d0` → `0x52de1a: mov eax,[ebp-0x1c]`（sex）→ `0x52de1d: lea eax,[eax+eax*2]` → `0x52de20: lea ecx,[ebx+eax*8+0xb0]` → `0x52de29: call 0x46db00`。**`TESRace+0xb0 + sex*0x18`**（male=`+0xb0`, female=`+0xc8`）。**body の MODL には INDX が使われない**（性別ごとに 1 本）[確定(命令)]。"}
  - {target: 0052bc50, status: hypothesis, text: "- head MODL getter `FUN_0052bc50`（`0x52bc50`）: `0x52bc55: cmp edi,0x8` / `0x52bc58: ja 0x52bcee`（0 返却）、通常経路 `0x52bcdf: lea eax,[edi+edi*2]` → `0x52bce3: lea eax,[ecx+eax*8+0xe0]`（+idx*0x18）。slot1/2（Ears 左右）は空なら互いのスロット（`+0x110`/`+0xf8`、`0x52bc95`/`0x52bcd5`）へフォールバック [確定(命令)]。"}
  - {target: 0052bd00, status: hypothesis, text: "- head ICON getter `FUN_0052bd00`（`0x52bd00`）: `0x52bd05: cmp edi,0x8` / `0x52bd08: ja 0x52bd9e`（0 返却）、通常経路 `0x52bd8f: lea eax,[edi+edi*2]` → `0x52bd93: lea eax,[ecx+eax*4+0x1b8]`（+idx*0xc）。slot1/2 は空なら `+0x1d0`/`+0x1c4` へフォールバック [確定(命令)]。"}
  - {target: 0052bdb0, status: hypothesis, text: "- body MODL getter `FUN_0052bdb0`（`0x52bdb0`）: `0x52bdb4`/`0x52bdb8` で sex が 0/1 以外なら 0 返却、`0x52bdc2`〜`0x52bdc6` で `sex*0x18`、`0x52bdc9`/`0x52bdd0` で `[+0xb8]==0xffff` なら NUL 長、`0x52bdf5` で `+0xb0` 返却、空なら male `0x52be29: +0xb0` → female `0x52be64: +0xc8` → 無ければ `0x52be6e: xor eax,eax` [確定(命令)]。"}
  - {target: 0052be80, status: hypothesis, text: "- `FUN_0052be80`（`0x52be80`）: `0x52be84: cmp eax,0xf` / `0x52be87: je 0x52bf0d`（Tail は `0x52bf12: call 0x52bdb0` で body MODL を返す）。それ以外は `0x52be8e: lea esi,[eax-0x2]` / `0x52be91: cmp esi,0x4` / `0x52be94: jbe 0x52be99` で local index = slot-2（range check は 0..4 すなわち slot 2..6）。global キャッシュ配列 `0xb36380`（`0x52beb1`）と `0xb363f8`（`0x52bee4`）[確定(命令)]。"}
  - {target: 0052d2c0, status: hypothesis, text: "- `FUN_0052d2c0`（`0x52d2c0`）も同じ変換: `0x52d321: cmp ecx,0xf` / `0x52d328: lea eax,[ecx-0x2]` / `0x52d32d: mov eax,0x4`（Tail→4）/ `0x52d33c: cmp eax,0x5` / `0x52d33f: jge` で invalid。本体は `0x52d43b`〜`0x52d448` で `esi = local + sex*5`、`0x52d4a8: lea edx,[esi+esi*2]` → `0x52d4ab: lea eax,[edi+edx*4+0x224]` で body ICON を読む [確定(命令)]。"}
  - {target: 0xb06574, status: hypothesis, text: "- 実運用の 5 スロットは `0xb06574` の `2,3,4,5,15` のみ（`0x47abdb`〜`0x47ac0b`）。slot 6 を渡した場合も範囲式は通って local 4（Tail 側）に aliasing するが、`0xb06574` には 6 が無いため RACE body 経路では使われない [確定(命令)]。"}
  - {target: 0x47b090, status: hypothesis, text: "- 0x47b090 のスキン文字列→global slot 変換: `UpperBody`/`Arms`→2、`LowerBody`→3、`Hand`→4、`Foot`→5、`Tail`→15（`0x47ad1b` のローカル配列 `0xa3cbf4`=`UpperBody`, `0xa3cbe8`=`LowerBody`, `0xa3cbe0`=`Hand`, `0xa3cbd8`=`Foot`, `0xa3cf54`=`Arms`, `0xa3cbb0`=`Tail` と switch）[確定(命令)]。"}
  - {target: 0x469380, status: hypothesis, text: "#### 2.5 0x469380 の確認"}
  - {target: 00469380, status: hypothesis, text: "`FUN_00469380`（`0x469380`）は `param_1 + (param_2*3+0x1b)*4` の文字列長を測り、`param_1 + param_2*0xc + 0x6c` のポインタを返す文字列 getter で、slot テーブル `0xb06588`/`0xb065c8`/`0xb06574` への参照を持たない（即値スキャンでも `0x469380` からの該当 xref なし）。`TESBipedModelForm` の文字列取得系（callers: `0x469440` の `0x4694a0` 経路、`0x5c0c50` のアイコン解決等）であり、RACE INDX のテーブルではない [確定(命令)(negative)]。"}
  - {target: 0xe0, status: hypothesis, text: "- **head INDX 0..8**: `TESRace+0xe0 + idx*0x18`（MODL）と `TESRace+0x1b8 + idx*0xc`（ICON）に **idx をそのまま乗算**（減算なし）。命令: `0x52dd9f`〜`0x52dda5`、`0x52ddc5`〜`0x52ddcb`、`0x52bc55`/`0x52bcdf`〜`0x52bce3`、`0x52bd05`/`0x52bd8f`〜`0x52bd93` [確定(命令)]。"}
  - {target: 0x52ddeb, status: hypothesis, text: "- **body INDX 0..4**: local index をそのまま使い、性別オフセット `+5*sex` のみ加える（male=0..4, female=5..9）。命令: `0x52ddeb`〜`0x52ddf3`、`0x52d2c0` の `0x52d43b`〜`0x52d4ab` [確定(命令)]。MODL は INDX を使わず性別 1 本（`+0xb0`/`+0xc8`）[確定(命令)]。"}
  - {target: 0xf, status: hypothesis, text: "- **global biped slot との対応**には変換が要る: body local `0..4` → global slot `{2,3,4,5,15}`（local `i=0..3` は `+2`、local 4=0xf は特殊で Tail。`0x52be8e`〜`0x52be94`、`0x52d321`〜`0x52d33f`）[確定(命令)]。"}
  - {target: 0x50, status: hypothesis, text: "+0x50  DATA 36B"}
  - {target: 0x8c, status: hypothesis, text: "+0x8c  HNAM 4B リスト (hair)"}
  - {target: 0xa8, status: hypothesis, text: "+0xa8  ENAM 4B リスト (eyes)"}
  - {target: 0xb0, status: hypothesis, text: "+0xb0  body MODL[0] (male)  0x18B"}
  - {target: 0xc8, status: hypothesis, text: "+0xc8  body MODL[1] (female) 0x18B"}
  - {target: 0xe0, status: hypothesis, text: "+0xe0  head MODL[9]  (stride 0x18, 0xe0..0x1b7)"}
  - {target: 0x1b8, status: hypothesis, text: "+0x1b8 head ICON[9]  (stride 0x0c, 0x1b8..0x223)"}
  - {target: 0x224, status: hypothesis, text: "+0x224 body ICON[2×5] (stride 0x0c, 0x224..0x29b; sex*5+idx)"}
  - {target: 0x52bc55, status: hypothesis, text: "- 9 を直接確認: `0x52bc55`/`0x52bd05` の `cmp edi,0x8`、`0x52c0cb: cmp edi,0x9`、ctor `0x52b91d: cmp ebx,0x24`（4B 刻みで 9 回）[確定(命令)]。"}
  - {target: 0x52c152, status: hypothesis, text: "- 5×2 を直接確認: `0x52c152: cmp edi,0x5`、`0x52c15d: cmp eax,0x2`、ctor `0x52b940: mov ebx,0x5` / `0x52b937: [esp+0x14]=2` [確定(命令)]。"}
  - {target: 0x52c090, status: hypothesis, text: "- serialization `0x52c090`〜`0x52c163` も `NAM0` で head 9 を書き、`NAM1` 後に `MNAM`/`FNAM` を交互に `sex=0/1` で 5 本ずつ書く [確定(命令)]。"}
  - {target: 0x4691b0, status: hypothesis, text: "BMDT は ARMO/CLOT の `TESBipedModelForm` コンポーネント（`0x4691b0` が ARMO なら `obj+0x64`、CLOT なら `obj+0x5c` を返す）の `+4` の 16-bit に置かれる [確定(命令)]（BMDT コピー先: ARMO `param_1+0x1a` = `+0x68`、CLOT `param_1+0x18` = `+0x60`、`docs/Oblivion_decompiled.c:142839`, `:143454`）。"}
  - {target: 00468ff0, status: hypothesis, text: "ビット判定 `FUN_00468ff0`（`0x468ff0`）: `0x46900c: movzx eax,WORD PTR [eax+0x4]`、`0x469010: mov edx,1`、`0x469015: shl edx,cl`、`0x469017: test edx,eax`、`0x469019: setne al`。**引数 = global biped slot 番号 = bit 位置** [確定(命令)]。"}
  - {target: 0xb06588, status: hypothesis, text: "名前表 `0xb06588` との対応は `0x524280` の `param_3=0..15` ループ（`0x5244bd`/`0x5244c0`）で `FUN_00486790(param_3)`→`FUN_00468ff0(param_2,0)` を呼び、エラー文字列に `[esi*4+0xb06588]`（`0x524493`）を使うことで結合している [確定(命令)]。"}
  - {target: 0x0001, status: hypothesis, text: "0            0x0001     Head         なし（head INDX 0 は FaceGenFace。BMDT の Head とは別）"}
  - {target: 0x0002, status: hypothesis, text: "1            0x0002     Hair         なし（RACE head INDX 1/2 は Ears 左右）"}
  - {target: 0x0004, status: hypothesis, text: "2            0x0004     UpperBody    body local 0（male/female 共通 INDX 0）"}
  - {target: 0x0008, status: hypothesis, text: "3            0x0008     LowerBody    body local 1（INDX 1）"}
  - {target: 0x0010, status: hypothesis, text: "4            0x0010     Hand         body local 2（INDX 2）"}
  - {target: 0x0020, status: hypothesis, text: "5            0x0020     Foot         body local 3（INDX 3）"}
  - {target: 0x0040, status: hypothesis, text: "6            0x0040     RightRing    なし"}
  - {target: 0x0080, status: hypothesis, text: "7            0x0080     LeftRing     なし"}
  - {target: 0x0100, status: hypothesis, text: "8            0x0100     Amulet       なし"}
  - {target: 0x0200, status: hypothesis, text: "9            0x0200     Weapon       なし"}
  - {target: 0x0400, status: hypothesis, text: "10           0x0400     BackWeapon   なし"}
  - {target: 0x0800, status: hypothesis, text: "11           0x0800     SideWeapon   なし"}
  - {target: 0x1000, status: hypothesis, text: "12           0x1000     Quiver       なし"}
  - {target: 0x2000, status: hypothesis, text: "13           0x2000     Shield       なし"}
  - {target: 0x4000, status: hypothesis, text: "14           0x4000     Torch        なし"}
  - {target: 0x8000, status: hypothesis, text: "15           0x8000     Tail         body local 4（INDX 4）"}
  - {target: 0x04, status: hypothesis, text: "- **既存コードとの不一致** [確定(命令)]: `app/src/main/cpp/inventory/item_factory.cpp:17-20` のコメント/switch は `0x04=amulet, 0x08=body/upper, 0x10=lower, 0x20=hand, 0x40=foot, ... 0x1000=tail, 0x2000=weapon` としているが、EXE の `0xb06588` 順序と `0x468ff0` の bit テストでは `0x04=UpperBody, 0x08=LowerBody, 0x10=Hand, 0x20=Foot, 0x40=RightRing, 0x80=LeftRing, 0x100=Amulet, 0x200=Weapon, 0x400=BackWeapon, 0x800=SideWeapon, 0x1000=Quiver, 0x2000=Shield, 0x4000=Torch, 0x8000=Tail`。`app/` は編集禁止のため本レポートでは記録のみ。"}
  - {target: 0x000223C7, status: hypothesis, text: "#### Q5. Khajiit `0x000223C7` の 19 INDX 対応例"}
  - {target: 0x2297C, status: hypothesis, text: "ESM 実測（レコード off `0x2297C`、rawlen `0x9bf`、FormID `0x223c7`）。RACE のサブレコード順は `NAM0` → head（INDX 0..8）→ `NAM1` → `MNAM` → male body（MODL 1 + INDX 0..4）→ `FNAM` → female body（MODL 1 + INDX 0..4）。全 19 個の INDX 値は head が `0,1,2,3,4,5,6,7,8`、body male/female が各 `0,1,2,3,4` [確定(命令)]。"}
  - {target: 0xe0, status: hypothesis, text: "head      0     +0xe0 + 0*0x18 / +0x1b8 + 0*0xc    FaceGenFace             Characters\\Khajiit\\HeadKhajiit.NIF / Characters\\Khajiit\\HeadKhajiit.dds"}
  - {target: 0xe0, status: hypothesis, text: "head      1     +0xe0 + 1*0x18 / +0x1b8 + 1*0xc    FaceGenEars (左)        Characters\\Khajiit\\EarsKhajiit.NIF / Characters\\Khajiit\\EarKhajiit.dds"}
  - {target: 0xe0, status: hypothesis, text: "head      2     +0xe0 + 2*0x18 / +0x1b8 + 2*0xc    FaceGenEars (右)        Characters\\Khajiit\\EarsKhajiit.NIF / Characters\\Khajiit\\EarKhajiit.dds"}
  - {target: 0xe0, status: hypothesis, text: "head      3     +0xe0 + 3*0x18 / +0x1b8 + 3*0xc    FaceGenMouth            Characters\\Khajiit\\KhajiitMouth.NIF / Characters\\Imperial\\MouthHuman.dds"}
  - {target: 0xe0, status: hypothesis, text: "head      4     +0xe0 + 4*0x18 / +0x1b8 + 4*0xc    FaceGenTeethLower       Characters\\Khajiit\\KhajiitTeethLower.NIF / Characters\\Khajiit\\TeethKhajiit.dds"}
  - {target: 0xe0, status: hypothesis, text: "head      5     +0xe0 + 5*0x18 / +0x1b8 + 5*0xc    FaceGenTeethUpper       Characters\\Khajiit\\KhajiitTeethUpper.NIF / Characters\\Khajiit\\TeethKhajiit.dds"}
  - {target: 0xe0, status: hypothesis, text: "head      6     +0xe0 + 6*0x18 / +0x1b8 + 6*0xc    FaceGenTongue           Characters\\Khajiit\\KhajiitTongue.NIF / Characters\\Imperial\\TongueHuman.dds"}
  - {target: 0xe0, status: hypothesis, text: "head      7     +0xe0 + 7*0x18 / +0x1b8 + 7*0xc    FaceGenEyeLeft          Characters\\Imperial\\EyeLeftHuman.nif / (なし)"}
  - {target: 0xe0, status: hypothesis, text: "head      8     +0xe0 + 8*0x18 / +0x1b8 + 8*0xc    FaceGenEyeRight         Characters\\Imperial\\EyeRightHuman.nif / (なし)"}
  - {target: 0x224, status: hypothesis, text: "male body 0     +0x224 + (0+5*0)*0xc               UpperBody / slot 2 (0x04)   (MODL: Characters\\Khajiit\\KhajiitTail.NIF は +0xb0、INDX 非使用) / Characters\\Khajiit\\Male\\UpperBodyMale.dds"}
  - {target: 0x224, status: hypothesis, text: "male body 1     +0x224 + (1+5*0)*0xc               LowerBody / slot 3 (0x08)   / Characters\\Khajiit\\Male\\LegMale.dds"}
  - {target: 0x224, status: hypothesis, text: "male body 2     +0x224 + (2+5*0)*0xc               Hand / slot 4 (0x10)        / Characters\\Khajiit\\Male\\HandMale.dds"}
  - {target: 0x224, status: hypothesis, text: "male body 3     +0x224 + (3+5*0)*0xc               Foot / slot 5 (0x20)        / Characters\\Khajiit\\Male\\FootMale.dds"}
  - {target: 0x224, status: hypothesis, text: "male body 4     +0x224 + (4+5*0)*0xc               Tail / slot 15 (0x8000)     / Characters\\Khajiit\\Female\\tail.dds"}
  - {target: 0x224, status: hypothesis, text: "female body 0   +0x224 + (0+5*1)*0xc               UpperBody / slot 2 (0x04)   (MODL: Characters\\Khajiit\\KhajiitTail.NIF は +0xc8) / Characters\\Khajiit\\Female\\UpperBodyFemale.dds"}
  - {target: 0x224, status: hypothesis, text: "female body 1   +0x224 + (1+5*1)*0xc               LowerBody / slot 3 (0x08)   / Characters\\Khajiit\\Female\\LegFemale.dds"}
  - {target: 0x224, status: hypothesis, text: "female body 2   +0x224 + (2+5*1)*0xc               Hand / slot 4 (0x10)        / Characters\\Khajiit\\Female\\HandFemale.dds"}
  - {target: 0x224, status: hypothesis, text: "female body 3   +0x224 + (3+5*1)*0xc               Foot / slot 5 (0x20)        / Characters\\Khajiit\\Male\\FootMale.dds"}
  - {target: 0x224, status: hypothesis, text: "female body 4   +0x224 + (4+5*1)*0xc               Tail / slot 15 (0x8000)     / Characters\\Khajiit\\Female\\tail.dds"}
  - {target: 0xb06588, status: hypothesis, text: "1. **RACE head INDX は global biped 名テーブルを引かない** [確定(命令)]: Khajiit の head INDX 4 は `KhajiitTeethLower.NIF` / FaceGen `FaceGenTeethLower` になるが、`0xb06588[4]` は `Hand`（BMDT bit `0x0010`）。もし head INDX が `0xb06588` 添字なら 4 は Hand を意味してしまう。実際の格納は `TESRace+0xe0 + 4*0x18`（`0x52ddc5`〜`0x52ddcb`）と `0xb10ca8[4]`（`0x52cf05`）[確定(命令)]。"}
  - {target: 0xb06588, status: hypothesis, text: "2. **RACE loader から `0xb06588` 等への xref なし** [確定(命令)(negative)]: `0x52d800` の命令列に `0xb06588` / `0xb06574` / `0xb065c8` / `0xb10ca8` の即値は出現しない。`0xb06588` の `.text` 即値は `0x47a9a6` / `0x47ac0b` / `0x47ae1c` / `0x47c2f5` / `0x524493` のみ、`0xb06574` は `0x478136` / `0x47abdb`、`0xb10ca8` は `0x5285cf` / `0x52890c` / `0x52cf05`。"}
  - {target: 0xb06588, status: hypothesis, text: "3. **19 要素ポインタ配列の不在** [確定(命令)(negative)]: `.rdata`/`.data` の初期化データを走査し、文字列ポインタが連続 5 本以上並ぶ箇所を列挙した結果、biped 名を含むのは `0xb06588` の 16 本（`Head`..`Tail`）だけで、19 本の名前配列は無い。TESRace の配列も 9/9/2/10 の別配列（1.6）。"}
  - {target: 0x469380, status: hypothesis, text: "4. **`0x469380` は biped スロット表の所有者ではない** [確定(命令)(negative)]: `0x469380` は `+0x6c` 系の文字列 getter で、`0xb06588` / `0xb065c8` / `0xb06574` への参照を持たない。"}
  - {target: 0xb06550, status: hypothesis, text: "5. **`0xb06550` の 9 本は RACE head INDX 用ではない** [確定(命令)]: 0xb065c8 の付属インデックス 0..8 経由で使われるボーン/付属キー名で、RACE の head 9 本（`0xb10ca8` の `FaceGenFace`..`FaceGenEyeRight`）とは別物。両者の添字 0 の文字列も `Bip01 Head` vs `FaceGenFace` で異なる。"}
  - {target: 0xb06588, status: hypothesis, text: "**該当（停止）** — 目的の「19 要素の biped slot テーブル」は見つからず、実体は **9 head + 2×5 body の分割配列**と**16 要素 global biped 名テーブル `0xb06588`** だった。追加の推測探索は行わずここで停止する。"}
  - {target: 0x52d800, status: hypothesis, text: "探索範囲: `/mnt/d/re/Oblivion.exe` 全 `.rdata`/`.data` の文字列・ポインタ配列走査、`/mnt/d/re/objdump_text.txt` の `0x52d800` 全命令と `0x52b000`〜`0x52dfff` 帯、`0x47a000`〜`0x47c400` 帯、`0x524280`/`0x524100` 帯、`0x486790`/`0x468ff0`/`0x4691b0`/`0x469380`、`docs/Oblivion_decompiled.c` の該当関数、`/mnt/d/re/Oblivion.esm` の Khajiit `0x000223c7` 再パース。"}
  - {target: 0xb36380, status: hypothesis, text: "- `0xb36380` / `0xb363f8`（ランタイム BSS の 5+5 × 0x18B オブジェクト配列、`0x52be80` の非 Tail body スロット経路、`0xb36380` 初期化/破棄は `0x52b6a0` 付近）の完全な初期化元と役割。RACE INDX の格納先 `TESRace+0xe0/+0x224` との関係は本レポートでは未追跡 [部分確定]。"}
  - {target: 0x52be80, status: hypothesis, text: "- `0x52be80` / `0x52d2c0` が global slot 6（RightRing）も local 4 として通す range check の意図（実運用 `0xb06574={2,3,4,5,15}` では 6 は渡されない）。レガシー/バグの可能性は [推測]。"}
  - {target: 0x52cf05, status: hypothesis, text: "- FaceGen ノード名 `FaceGenFace`..`FaceGenEyeRight` の各パーツの実際の生成処理（`0x52cf05` のテーブル参照は確認、ノード生成側の完全な消費経路は本件対象外）[部分確定]。"}
  - {target: 0xb065c8, status: hypothesis, text: "- `0xb065c8` の値（0..8/-1）が指す付属処理の完全な意味（`0x47a9a6` 等の利用先は文字列組み立て/付属ボーン選択で、RACE INDX との直接関係なし）[部分確定]。"}
  - {target: 0xb10ca8, status: hypothesis, text: "1. 親レーン: 実装判断として、RACE INDX を「19 要素テーブル」として扱わず、head 9 は FaceGen パーツ配列（`0xb10ca8` 相当の順序）、body 5 は global biped slot `{2,3,4,5,15}` 対応（BMDT bit `0x04,0x08,0x10,0x20,0x8000`）で実装する方針を起票する。"}
  - {target: 0xb36380, status: hypothesis, text: "3. `0xb36380`/`0xb363f8` と剰余 quirk（slot 6 の aliasing）を必要なら追加の RE チケットにする。"}
値表: claims.tsv#47150-47320, targets.tsv, biped_slots.tsv

# v926 — RACE INDX が指す biped slot テーブルの正体

計測日: 2026-12-16。制約: `app/` 編集なし・端末/adb 不使用・commit なし・正典 read-only（`/mnt/d/re/Oblivion.exe`、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`）。
入力 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B、ImageBase `0x400000`）。
セクション対応: `.text` file `0x400`→VA `0x401000`、`.rdata` file `0x627200`→VA `0xa28000`、`.data` file `0x700c00`→VA `0xb02000`（RAW 範囲は `.data` `0x700c00..0x731800`）。

## 質問

1. RACE INDX の 4B 値（head 0..8、male body 0..4、female body 0..4）が参照する 19 要素の biped slot テーブル（名前文字列または slot 番号）のアドレスと全要素を列挙する。
2. INDX の添字がテーブルに直接対応するか、オフセット/基点が要るかを命令で示す。
3. head 9 / body 5 の区切りがテーブル上でも 9 で割れているか、1 本の 19 要素テーブルか複数テーブルかを明示する。
4. armor/clothing BMDT biped flags（現行コメントの `0x01 head, 0x08 body...`）との対応（global biped slot 番号）を表にする。
5. Khajiit `0x000223C7` の INDX 19 個とテーブル要素の対応例を 1 つ出す。

## 事実

### 0. 結論先出し

- **19 要素の単一 biped slot テーブルは EXE に存在しない** [確定(命令)(negative)]。RACE の INDX は名前テーブルを引かず、`TESRace` 内の **head 9 要素配列**と **body 2 性別×5 要素配列**へ **添字をそのまま使って直接格納/参照される**（`0x52dd9f`〜`0x52ddfc`）[確定(命令)]。
- 「19」は RACE レコード内の INDX サブレコード総数（head 9 + male 5 + female 5）であって、テーブル長ではない。EXE 側の serialization も 9 → 2×5 に分けて書き出す（`0x52c0cb: cmp edi,0x9`、`0x52c152: cmp edi,0x5`、`0x52c15d: cmp eax,0x2`）[確定(命令)]。
- 名前付きテーブルとして実在するのは **16 要素の global biped slot 名テーブル `0xb06588`**（`Head`..`Tail`）であり、これは BMDT の bit 0..15 と 1:1 対応する。RACE INDX の head 0..8 はこのテーブルの添字ではない（陰性対照参照）[確定(命令)]。
- RACE の head 9 スロットの名前は別の **9 要素 FaceGen パーツ名テーブル `0xb10ca8`** が持つ [確定(命令)]。body 5 スロットは global biped slot `{2,3,4,5,15}` に対応する [確定(命令)]。

### 1. 発見したテーブル群（全要素）

#### 1.1 global biped slot 名テーブル `0xb06588`（16 要素、各 4B 文字列ポインタ）

`0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`、ループ終端 `0x5244c0: cmp esi,0x10`（`esi=0..15`）で参照される [確定(命令)]。
`0x47ac0b: cmp esi,0xb06588` は直前の 5 要素リスト `0xb06574` の終端比較 [確定(命令)]。
即値 `0xb06588` の参照は `.text` 内で `0x47a9a6` / `0x47ac0b` / `0x47ae1c` / `0x47c2f5` / `0x524493` の 5 箇所のみ（RACE loader `0x52d800` には無い）[確定(命令)]。

```text
index  table VA   ptr value  string VA    string         BMDT bit (1<<index)
0      0xb06588   0xa3cc08   0xa3cc08    Head           0x0001
1      0xb0658c   0xa3cc00   0xa3cc00    Hair           0x0002
2      0xb06590   0xa3cbf4   0xa3cbf4    UpperBody      0x0004
3      0xb06594   0xa3cbe8   0xa3cbe8    LowerBody      0x0008
4      0xb06598   0xa3cbe0   0xa3cbe0    Hand           0x0010
5      0xb0659c   0xa3cbd8   0xa3cbd8    Foot           0x0020
6      0xb065a0   0xa3cbcc   0xa3cbcc    RightRing      0x0040
7      0xb065a4   0xa3cbc0   0xa3cbc0    LeftRing       0x0080
8      0xb065a8   0xa3cbb8   0xa3cbb8    Amulet         0x0100
9      0xb065ac   0xa348dc   0xa348dc    Weapon         0x0200
10     0xb065b0   0xa3cc24   0xa3cc24    BackWeapon     0x0400
11     0xb065b4   0xa3cc18   0xa3cc18    SideWeapon     0x0800
12     0xb065b8   0xa3cc10   0xa3cc10    Quiver         0x1000
13     0xb065bc   0xa33bfc   0xa33bfc    Shield         0x2000
14     0xb065c0   0xa3cab8   0xa3cab8    Torch          0x4000
15     0xb065c4   0xa3cbb0   0xa3cbb0    Tail           0x8000
```

#### 1.2 `0xb065c8`（16 要素 int、global biped slot → 付属インデックス/-1）

`0x47abe2: mov ecx,DWORD PTR [eax*4+0xb065c8]`、`0x4795eb`、`0x479a41`、`0x47a8a5`、`0x47bf14` で参照 [確定(命令)]。

```text
slot:   0   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15
value:  0   0  -1  -1  -1  -1   1   2  -1   3   4   5   6   7   8  -1
```

#### 1.3 `0xb06574`（5 要素 int、RACE body が使う global biped slot 番号）

`0x47abdb: mov esi,0xb06574`、`0x47ac08: add esi,0x4`、`0x47ac0b: cmp esi,0xb06588` のループで参照 [確定(命令)]。
各要素が `0x52be80` に渡される（`0x47abfa: call 0x52be80`）[確定(命令)]。

```text
local body index:  0    1    2    3    4
0xb06574 value:    2    3    4    5    15
global name:       UpperBody  LowerBody  Hand  Foot  Tail
BMDT bit:          0x0004     0x0008     0x0010 0x0020 0x8000
```

#### 1.4 `0xb06550`（9 要素ポインタ、biped 付属ボーン名。RACE INDX とは無関係）

`0x47a9a6` 等で `0xb06588` と並ぶ別テーブル。`0xb065c8` の 0..8 がこのテーブルの添字になる [確定(命令)]（`0xb06550..0xb06570` の 9 本、終端 `0xb06574`）[部分確定]。
値: `Bip01 Head` (`0xa3caac`) / `Bip01 R Finger1` (`0xa3cc40`) / `Bip01 L Finger1` (`0xa3cc30`) / `Weapon` (`0xa348dc`) / `BackWeapon` (`0xa3cc24`) / `SideWeapon` (`0xa3cc18`) / `Quiver` (`0xa3cc10`) / `Bip01 L ForearmTwist` (`0xa3cac0`) / `Torch` (`0xa3cab8`)。

#### 1.5 head 9 パーツ名テーブル `0xb10ca8`（9 要素、FaceGen ノード名）

`0x52ce18`〜`0x52ce8f` の同一ループ添字 `[esp+0x14]` を `0x52bc50`（head model getter）と `0x52bd00`（head icon getter）に渡し、`0x52cf05: mov ebp,DWORD PTR [ebp*4+0xb10ca8]` で名前を引く [確定(命令)]。

```text
head INDX  ptr VA    string VA    FaceGen node name
0          0xb10ca8  0xa5478c     FaceGenFace
1          0xb10cac  0xa53f14     FaceGenEars
2          0xb10cb0  0xa53f14     FaceGenEars
3          0xb10cb4  0xa5477c     FaceGenMouth
4          0xb10cb8  0xa54768     FaceGenTeethLower
5          0xb10cbc  0xa54754     FaceGenTeethUpper
6          0xb10cc0  0xa54744     FaceGenTongue
7          0xb10cc4  0xa53c58     FaceGenEyeLeft
8          0xb10cc8  0xa53c48     FaceGenEyeRight
```

#### 1.6 `TESRace` の配列寸法（ctor 既定値で 9 と 2×5 を直接裏付け）

既定値配列 `0xb10ccc`（head MODL 9）・`0xb10cf0`（head ICON 9）・`0xb10d14`（body ICON 2×5）は `0x52b840` 内で参照される [確定(命令)]。

- head ループ: `0x52b8e3`〜`0x52b920`。`0x52b8eb: mov ecx,[ebx+0xb10ccc]`（モデル）、`0x52b903: mov eax,[ebx+0xb10cf0]`（アイコン）、`0x52b914: add ebx,4`、`0x52b917: add esi,0x18`（+0xe0 配列）、`0x52b91a: add edi,0xc`（+0x1b8 配列）、`0x52b91d: cmp ebx,0x24` / `0x52b920: jb` → **9 回** [確定(命令)]。
- body ループ: `0x52b928: mov edi,0xb10d14`、`[esp+0x14]=2` (`0x52b937`)、内側 `ebx=5` (`0x52b940`)、`0x52b95d: add esi,0xc`（+0x224 配列）、`0x52b960: sub ebx,1` / `0x52b963: jne` → **5 回**、外側 `0x52b971: add ebx,0x18`（+0xb0 配列）、`0x52b974: sub [esp+0x14],1` / `0x52b97d: jne` → **2 回（性別）** [確定(命令)]。

既定値の全要素（文字列原文）[確定(命令)]:

```text
head MODL 0xb10ccc (9):
 0 Characters\Imperial\HeadHuman.nif (0xa54720)
 1 Characters\Imperial\EarsHuman.nif (0xa546fc)
 2 Characters\Imperial\EarsHuman.nif (0xa546fc)
 3 Characters\Imperial\MouthHuman.nif (0xa546d8)
 4 Characters\Imperial\TeethLowerHuman.nif (0xa546b0)
 5 Characters\Imperial\TeethUpperHuman.nif (0xa54688)
 6 Characters\Imperial\TongueHuman.nif (0xa54664)
 7 Characters\Imperial\EyeLeftHuman.nif (0xa5463c)
 8 Characters\Imperial\EyeRightHuman.nif (0xa54614)

head ICON 0xb10cf0 (9):
 0 Characters\Imperial\HeadHuman.dds (0xa545f0)
 1 Characters\Imperial\EarsHuman.dds (0xa545cc)
 2 Characters\Imperial\EarsHuman.dds (0xa545cc)
 3 Characters\Imperial\MouthHuman.dds (0xa545a8)
 4 Characters\Imperial\TeethLowerHuman.dds (0xa54580)
 5 Characters\Imperial\TeethUpperHuman.dds (0xa54558)
 6 Characters\Imperial\TongueHuman.dds (0xa54534)
 7 0x0 (null)
 8 0x0 (null)

body ICON 0xb10d14 (2×5 = 10):
 0 (male 0)   Characters\Imperial\Male\UpperBodyMale.dds (0xa54508)
 1 (male 1)   Characters\Imperial\Male\LegMale.dds (0xa544e0)
 2 (male 2)   Characters\Imperial\Male\HandMale.dds (0xa544b8)
 3 (male 3)   Characters\Imperial\Male\HandMale.dds (0xa544b8)   ※slot2 と同一ポインタ
 4 (male 4)   0x0 (null)
 5 (female 0) Characters\Imperial\Female\UpperBodyFemale.dds (0xa54488)
 6 (female 1) Characters\Imperial\Female\LegFemale.dds (0xa5445c)
 7 (female 2) Characters\Imperial\Female\HandFemale.dds (0xa54430)
 8 (female 3) Characters\Imperial\Female\HandFemale.dds (0xa54430) ※slot2 と同一ポインタ
 9 (female 4) 0x0 (null)
```

注: 既定値の `slot3` が Foot ではなく Hand の複製、`slot4` が null なのはファイル上の実値そのまま [確定(命令)]。ESM の Imperial 実レコードは slot3 に `FootMale.dds` を持つため既定値と実レコードは一致しない（理由は未確認）。

### 2. RACE loader `0x52d800` の INDX 処理（命令列）

- タグ分岐: `NAM0` → `0x52d872: cmp esi,0x304d414e` / `0x52d878: je 0x52d8a3` → `0x52d8a3: mov BYTE [ebp-0x5],1`。`NAM1` → `0x52d87a: cmp esi,0x314d414e` / `0x52d880: je 0x52d89a` → `0x52d89a: mov BYTE [ebp-0x5],0` [確定(命令)]。
- 性別マーカー: ジャンプテーブル `0x52de80`/`0x52deac` 経由。`MNAM`（index 9 → handler `0x52da5d`）で `0x52da5d: mov DWORD [ebp-0x1c],0`（male）、`FNAM`（index 2 → handler `0x52da51`）で `0x52da51: mov DWORD [ebp-0x1c],1`（female）[確定(命令)]。
- INDX 本体: `0x52dd80: cmp esi,0x58444e49` / `0x52dd86: je 0x52de36`。`0x52de36`〜`0x52de3c: call 0x4510e0` が 4B を `[ebp-0x18]` に読む [確定(命令)]。
- head 判定: `0x52de41: cmp BYTE [ebp-0x5],0` / `0x52de45: je 0x52dd4c`（body ではここで旧スロット破棄を飛ばす）。head 時は `0x52de4b`〜`0x52de79` で同じインデックスの既存オブジェクトを破棄/初期化する（`+0xe0 + idx*0x18` と `+0x1b8 + idx*0xc`）[確定(命令)]。
- head/body 分岐: `0x52dd95: cmp BYTE [ebp-0x5],0` / `0x52dd99: je 0x52dde1` [確定(命令)]。

#### 2.1 head（`bVar2=1`）の格納先

- `0x52dd8c: call 0x46ff00` はタグ == `0x4e4f4349` (`ICON`) 判定（`FUN_0046ff00`: `return param_1 == 0x4E4F4349`）[確定(命令)]。
- ICON: `0x52dd9f: mov eax,[ebp-0x18]` → `0x52dda2: lea edx,[eax+eax*2]` → `0x52dda5: lea eax,[ebx+edx*4+0x1b8]` → `0x52ddae: call 0x4700e0`。**`TESRace+0x1b8 + idx*0xc`** [確定(命令)]。
- MODL/MODB/MODT: `0x52ddb8: call 0x46d3d0`（`FUN_0046d3d0` は `0x42444f4d`/`0x4c444f4d`/`0x54444f4d` 判定）→ `0x52ddc5: mov eax,[ebp-0x18]` → `0x52ddc8: lea ecx,[eax+eax*2]` → `0x52ddcb: lea edx,[ebx+ecx*8+0xe0]` → `0x52ddd4: call 0x46db00`。**`TESRace+0xe0 + idx*0x18`** [確定(命令)]。

#### 2.2 body（`bVar2=0`）の格納先

- ICON: `0x52dde5: mov ecx,[ebp-0x1c]`（sex）→ `0x52dde8: mov eax,[ebp-0x18]`（idx）→ `0x52ddeb: lea eax,[eax+ecx*4]` → `0x52ddee: add eax,ecx`（**idx + 5*sex**）→ `0x52ddf0: lea ecx,[eax+eax*2]` → `0x52ddf3: lea edx,[ebx+ecx*4+0x224]` → `0x52ddfc: call 0x4700e0`。**`TESRace+0x224 + (idx + 5*sex)*0xc`** [確定(命令)]。
- MODL/MODB/MODT: `0x52de09: call 0x46d3d0` → `0x52de1a: mov eax,[ebp-0x1c]`（sex）→ `0x52de1d: lea eax,[eax+eax*2]` → `0x52de20: lea ecx,[ebx+eax*8+0xb0]` → `0x52de29: call 0x46db00`。**`TESRace+0xb0 + sex*0x18`**（male=`+0xb0`, female=`+0xc8`）。**body の MODL には INDX が使われない**（性別ごとに 1 本）[確定(命令)]。

#### 2.3 getter 側の境界（9 と 0..8）

- head MODL getter `FUN_0052bc50`（`0x52bc50`）: `0x52bc55: cmp edi,0x8` / `0x52bc58: ja 0x52bcee`（0 返却）、通常経路 `0x52bcdf: lea eax,[edi+edi*2]` → `0x52bce3: lea eax,[ecx+eax*8+0xe0]`（+idx*0x18）。slot1/2（Ears 左右）は空なら互いのスロット（`+0x110`/`+0xf8`、`0x52bc95`/`0x52bcd5`）へフォールバック [確定(命令)]。
- head ICON getter `FUN_0052bd00`（`0x52bd00`）: `0x52bd05: cmp edi,0x8` / `0x52bd08: ja 0x52bd9e`（0 返却）、通常経路 `0x52bd8f: lea eax,[edi+edi*2]` → `0x52bd93: lea eax,[ecx+eax*4+0x1b8]`（+idx*0xc）。slot1/2 は空なら `+0x1d0`/`+0x1c4` へフォールバック [確定(命令)]。
- body MODL getter `FUN_0052bdb0`（`0x52bdb0`）: `0x52bdb4`/`0x52bdb8` で sex が 0/1 以外なら 0 返却、`0x52bdc2`〜`0x52bdc6` で `sex*0x18`、`0x52bdc9`/`0x52bdd0` で `[+0xb8]==0xffff` なら NUL 長、`0x52bdf5` で `+0xb0` 返却、空なら male `0x52be29: +0xb0` → female `0x52be64: +0xc8` → 無ければ `0x52be6e: xor eax,eax` [確定(命令)]。

#### 2.4 body local index ↔ global biped slot 変換

- `FUN_0052be80`（`0x52be80`）: `0x52be84: cmp eax,0xf` / `0x52be87: je 0x52bf0d`（Tail は `0x52bf12: call 0x52bdb0` で body MODL を返す）。それ以外は `0x52be8e: lea esi,[eax-0x2]` / `0x52be91: cmp esi,0x4` / `0x52be94: jbe 0x52be99` で local index = slot-2（range check は 0..4 すなわち slot 2..6）。global キャッシュ配列 `0xb36380`（`0x52beb1`）と `0xb363f8`（`0x52bee4`）[確定(命令)]。
- `FUN_0052d2c0`（`0x52d2c0`）も同じ変換: `0x52d321: cmp ecx,0xf` / `0x52d328: lea eax,[ecx-0x2]` / `0x52d32d: mov eax,0x4`（Tail→4）/ `0x52d33c: cmp eax,0x5` / `0x52d33f: jge` で invalid。本体は `0x52d43b`〜`0x52d448` で `esi = local + sex*5`、`0x52d4a8: lea edx,[esi+esi*2]` → `0x52d4ab: lea eax,[edi+edx*4+0x224]` で body ICON を読む [確定(命令)]。
- 実運用の 5 スロットは `0xb06574` の `2,3,4,5,15` のみ（`0x47abdb`〜`0x47ac0b`）。slot 6 を渡した場合も範囲式は通って local 4（Tail 側）に aliasing するが、`0xb06574` には 6 が無いため RACE body 経路では使われない [確定(命令)]。
- 0x47b090 のスキン文字列→global slot 変換: `UpperBody`/`Arms`→2、`LowerBody`→3、`Hand`→4、`Foot`→5、`Tail`→15（`0x47ad1b` のローカル配列 `0xa3cbf4`=`UpperBody`, `0xa3cbe8`=`LowerBody`, `0xa3cbe0`=`Hand`, `0xa3cbd8`=`Foot`, `0xa3cf54`=`Arms`, `0xa3cbb0`=`Tail` と switch）[確定(命令)]。

#### 2.5 0x469380 の確認

`FUN_00469380`（`0x469380`）は `param_1 + (param_2*3+0x1b)*4` の文字列長を測り、`param_1 + param_2*0xc + 0x6c` のポインタを返す文字列 getter で、slot テーブル `0xb06588`/`0xb065c8`/`0xb06574` への参照を持たない（即値スキャンでも `0x469380` からの該当 xref なし）。`TESBipedModelForm` の文字列取得系（callers: `0x469440` の `0x4694a0` 経路、`0x5c0c50` のアイコン解決等）であり、RACE INDX のテーブルではない [確定(命令)(negative)]。

### 3. 質問別の回答

#### Q1. 19 要素テーブルのアドレスと全要素

**存在しない** [確定(命令)(negative)]。代わりに上記 1.1〜1.6 の複数テーブル/配列がある。探索範囲は後述の「停止条件判定」を参照。

#### Q2. 添字は直接かオフセットか

- **head INDX 0..8**: `TESRace+0xe0 + idx*0x18`（MODL）と `TESRace+0x1b8 + idx*0xc`（ICON）に **idx をそのまま乗算**（減算なし）。命令: `0x52dd9f`〜`0x52dda5`、`0x52ddc5`〜`0x52ddcb`、`0x52bc55`/`0x52bcdf`〜`0x52bce3`、`0x52bd05`/`0x52bd8f`〜`0x52bd93` [確定(命令)]。
- **body INDX 0..4**: local index をそのまま使い、性別オフセット `+5*sex` のみ加える（male=0..4, female=5..9）。命令: `0x52ddeb`〜`0x52ddf3`、`0x52d2c0` の `0x52d43b`〜`0x52d4ab` [確定(命令)]。MODL は INDX を使わず性別 1 本（`+0xb0`/`+0xc8`）[確定(命令)]。
- **global biped slot との対応**には変換が要る: body local `0..4` → global slot `{2,3,4,5,15}`（local `i=0..3` は `+2`、local 4=0xf は特殊で Tail。`0x52be8e`〜`0x52be94`、`0x52d321`〜`0x52d33f`）[確定(命令)]。

#### Q3. head 9 / body 5 の区切り

**1 本の 19 要素テーブルではなく、9 と 2×5 に分かれた別配列** [確定(命令)]。

```text
TESRace 構造（判明分）:
  +0x50  DATA 36B
  +0x8c  HNAM 4B リスト (hair)
  +0xa8  ENAM 4B リスト (eyes)
  +0xb0  body MODL[0] (male)  0x18B
  +0xc8  body MODL[1] (female) 0x18B
  +0xe0  head MODL[9]  (stride 0x18, 0xe0..0x1b7)
  +0x1b8 head ICON[9]  (stride 0x0c, 0x1b8..0x223)
  +0x224 body ICON[2×5] (stride 0x0c, 0x224..0x29b; sex*5+idx)
```

- 9 を直接確認: `0x52bc55`/`0x52bd05` の `cmp edi,0x8`、`0x52c0cb: cmp edi,0x9`、ctor `0x52b91d: cmp ebx,0x24`（4B 刻みで 9 回）[確定(命令)]。
- 5×2 を直接確認: `0x52c152: cmp edi,0x5`、`0x52c15d: cmp eax,0x2`、ctor `0x52b940: mov ebx,0x5` / `0x52b937: [esp+0x14]=2` [確定(命令)]。
- serialization `0x52c090`〜`0x52c163` も `NAM0` で head 9 を書き、`NAM1` 後に `MNAM`/`FNAM` を交互に `sex=0/1` で 5 本ずつ書く [確定(命令)]。

#### Q4. armor/clothing BMDT biped flags との対応

BMDT は ARMO/CLOT の `TESBipedModelForm` コンポーネント（`0x4691b0` が ARMO なら `obj+0x64`、CLOT なら `obj+0x5c` を返す）の `+4` の 16-bit に置かれる [確定(命令)]（BMDT コピー先: ARMO `param_1+0x1a` = `+0x68`、CLOT `param_1+0x18` = `+0x60`、`docs/Oblivion_decompiled.c:142839`, `:143454`）。
ビット判定 `FUN_00468ff0`（`0x468ff0`）: `0x46900c: movzx eax,WORD PTR [eax+0x4]`、`0x469010: mov edx,1`、`0x469015: shl edx,cl`、`0x469017: test edx,eax`、`0x469019: setne al`。**引数 = global biped slot 番号 = bit 位置** [確定(命令)]。
名前表 `0xb06588` との対応は `0x524280` の `param_3=0..15` ループ（`0x5244bd`/`0x5244c0`）で `FUN_00486790(param_3)`→`FUN_00468ff0(param_2,0)` を呼び、エラー文字列に `[esi*4+0xb06588]`（`0x524493`）を使うことで結合している [確定(命令)]。

```text
global slot  BMDT bit   name         RACE 側の対応
0            0x0001     Head         なし（head INDX 0 は FaceGenFace。BMDT の Head とは別）
1            0x0002     Hair         なし（RACE head INDX 1/2 は Ears 左右）
2            0x0004     UpperBody    body local 0（male/female 共通 INDX 0）
3            0x0008     LowerBody    body local 1（INDX 1）
4            0x0010     Hand         body local 2（INDX 2）
5            0x0020     Foot         body local 3（INDX 3）
6            0x0040     RightRing    なし
7            0x0080     LeftRing     なし
8            0x0100     Amulet       なし
9            0x0200     Weapon       なし
10           0x0400     BackWeapon   なし
11           0x0800     SideWeapon   なし
12           0x1000     Quiver       なし
13           0x2000     Shield       なし
14           0x4000     Torch        なし
15           0x8000     Tail         body local 4（INDX 4）
```

- **既存コードとの不一致** [確定(命令)]: `app/src/main/cpp/inventory/item_factory.cpp:17-20` のコメント/switch は `0x04=amulet, 0x08=body/upper, 0x10=lower, 0x20=hand, 0x40=foot, ... 0x1000=tail, 0x2000=weapon` としているが、EXE の `0xb06588` 順序と `0x468ff0` の bit テストでは `0x04=UpperBody, 0x08=LowerBody, 0x10=Hand, 0x20=Foot, 0x40=RightRing, 0x80=LeftRing, 0x100=Amulet, 0x200=Weapon, 0x400=BackWeapon, 0x800=SideWeapon, 0x1000=Quiver, 0x2000=Shield, 0x4000=Torch, 0x8000=Tail`。`app/` は編集禁止のため本レポートでは記録のみ。
- 既存 `docs/evidence/esm_diff/CLOT.md:10` の「u16 biped flags + u8 general flags + 1 pad」は EXE の低 16-bit マスクと一致 [確定(命令)]。`docs/evidence/esm_diff/RACE.md` の「body/face part の INDX+MODL+MODB+ICON 構造」は未実装記録のため、本件は EXE 実測の追記材料。

#### Q5. Khajiit `0x000223C7` の 19 INDX 対応例

ESM 実測（レコード off `0x2297C`、rawlen `0x9bf`、FormID `0x223c7`）。RACE のサブレコード順は `NAM0` → head（INDX 0..8）→ `NAM1` → `MNAM` → male body（MODL 1 + INDX 0..4）→ `FNAM` → female body（MODL 1 + INDX 0..4）。全 19 個の INDX 値は head が `0,1,2,3,4,5,6,7,8`、body male/female が各 `0,1,2,3,4` [確定(命令)]。

```text
section   INDX  TESRace 格納（式）                 名前/global slot        Khajiit MODL / ICON
head      0     +0xe0 + 0*0x18 / +0x1b8 + 0*0xc    FaceGenFace             Characters\Khajiit\HeadKhajiit.NIF / Characters\Khajiit\HeadKhajiit.dds
head      1     +0xe0 + 1*0x18 / +0x1b8 + 1*0xc    FaceGenEars (左)        Characters\Khajiit\EarsKhajiit.NIF / Characters\Khajiit\EarKhajiit.dds
head      2     +0xe0 + 2*0x18 / +0x1b8 + 2*0xc    FaceGenEars (右)        Characters\Khajiit\EarsKhajiit.NIF / Characters\Khajiit\EarKhajiit.dds
head      3     +0xe0 + 3*0x18 / +0x1b8 + 3*0xc    FaceGenMouth            Characters\Khajiit\KhajiitMouth.NIF / Characters\Imperial\MouthHuman.dds
head      4     +0xe0 + 4*0x18 / +0x1b8 + 4*0xc    FaceGenTeethLower       Characters\Khajiit\KhajiitTeethLower.NIF / Characters\Khajiit\TeethKhajiit.dds
head      5     +0xe0 + 5*0x18 / +0x1b8 + 5*0xc    FaceGenTeethUpper       Characters\Khajiit\KhajiitTeethUpper.NIF / Characters\Khajiit\TeethKhajiit.dds
head      6     +0xe0 + 6*0x18 / +0x1b8 + 6*0xc    FaceGenTongue           Characters\Khajiit\KhajiitTongue.NIF / Characters\Imperial\TongueHuman.dds
head      7     +0xe0 + 7*0x18 / +0x1b8 + 7*0xc    FaceGenEyeLeft          Characters\Imperial\EyeLeftHuman.nif / (なし)
head      8     +0xe0 + 8*0x18 / +0x1b8 + 8*0xc    FaceGenEyeRight         Characters\Imperial\EyeRightHuman.nif / (なし)
male body 0     +0x224 + (0+5*0)*0xc               UpperBody / slot 2 (0x04)   (MODL: Characters\Khajiit\KhajiitTail.NIF は +0xb0、INDX 非使用) / Characters\Khajiit\Male\UpperBodyMale.dds
male body 1     +0x224 + (1+5*0)*0xc               LowerBody / slot 3 (0x08)   / Characters\Khajiit\Male\LegMale.dds
male body 2     +0x224 + (2+5*0)*0xc               Hand / slot 4 (0x10)        / Characters\Khajiit\Male\HandMale.dds
male body 3     +0x224 + (3+5*0)*0xc               Foot / slot 5 (0x20)        / Characters\Khajiit\Male\FootMale.dds
male body 4     +0x224 + (4+5*0)*0xc               Tail / slot 15 (0x8000)     / Characters\Khajiit\Female\tail.dds
female body 0   +0x224 + (0+5*1)*0xc               UpperBody / slot 2 (0x04)   (MODL: Characters\Khajiit\KhajiitTail.NIF は +0xc8) / Characters\Khajiit\Female\UpperBodyFemale.dds
female body 1   +0x224 + (1+5*1)*0xc               LowerBody / slot 3 (0x08)   / Characters\Khajiit\Female\LegFemale.dds
female body 2   +0x224 + (2+5*1)*0xc               Hand / slot 4 (0x10)        / Characters\Khajiit\Female\HandFemale.dds
female body 3   +0x224 + (3+5*1)*0xc               Foot / slot 5 (0x20)        / Characters\Khajiit\Male\FootMale.dds
female body 4   +0x224 + (4+5*1)*0xc               Tail / slot 15 (0x8000)     / Characters\Khajiit\Female\tail.dds
```

- Khajiit の `MODL` は head 9 本 + body male/female 各 1 本 = 11 本。body の INDX 4 は ICON が tail.dds、MODL は `KhajiitTail.NIF`（MODL は INDX ではなく性別 `MNAM`/`FNAM` 直後に 1 本だけ格納）[確定(命令)]。
- 値・パスは v925 の ESM 実測（`tmp/re/v925_race_beast.md:180-202`）と再パースで一致 [確定(命令)]。

## 陰性対照

1. **RACE head INDX は global biped 名テーブルを引かない** [確定(命令)]: Khajiit の head INDX 4 は `KhajiitTeethLower.NIF` / FaceGen `FaceGenTeethLower` になるが、`0xb06588[4]` は `Hand`（BMDT bit `0x0010`）。もし head INDX が `0xb06588` 添字なら 4 は Hand を意味してしまう。実際の格納は `TESRace+0xe0 + 4*0x18`（`0x52ddc5`〜`0x52ddcb`）と `0xb10ca8[4]`（`0x52cf05`）[確定(命令)]。
2. **RACE loader から `0xb06588` 等への xref なし** [確定(命令)(negative)]: `0x52d800` の命令列に `0xb06588` / `0xb06574` / `0xb065c8` / `0xb10ca8` の即値は出現しない。`0xb06588` の `.text` 即値は `0x47a9a6` / `0x47ac0b` / `0x47ae1c` / `0x47c2f5` / `0x524493` のみ、`0xb06574` は `0x478136` / `0x47abdb`、`0xb10ca8` は `0x5285cf` / `0x52890c` / `0x52cf05`。
3. **19 要素ポインタ配列の不在** [確定(命令)(negative)]: `.rdata`/`.data` の初期化データを走査し、文字列ポインタが連続 5 本以上並ぶ箇所を列挙した結果、biped 名を含むのは `0xb06588` の 16 本（`Head`..`Tail`）だけで、19 本の名前配列は無い。TESRace の配列も 9/9/2/10 の別配列（1.6）。
4. **`0x469380` は biped スロット表の所有者ではない** [確定(命令)(negative)]: `0x469380` は `+0x6c` 系の文字列 getter で、`0xb06588` / `0xb065c8` / `0xb06574` への参照を持たない。
5. **`0xb06550` の 9 本は RACE head INDX 用ではない** [確定(命令)]: 0xb065c8 の付属インデックス 0..8 経由で使われるボーン/付属キー名で、RACE の head 9 本（`0xb10ca8` の `FaceGenFace`..`FaceGenEyeRight`）とは別物。両者の添字 0 の文字列も `Bip01 Head` vs `FaceGenFace` で異なる。

## 停止条件判定

**該当（停止）** — 目的の「19 要素の biped slot テーブル」は見つからず、実体は **9 head + 2×5 body の分割配列**と**16 要素 global biped 名テーブル `0xb06588`** だった。追加の推測探索は行わずここで停止する。
探索範囲: `/mnt/d/re/Oblivion.exe` 全 `.rdata`/`.data` の文字列・ポインタ配列走査、`/mnt/d/re/objdump_text.txt` の `0x52d800` 全命令と `0x52b000`〜`0x52dfff` 帯、`0x47a000`〜`0x47c400` 帯、`0x524280`/`0x524100` 帯、`0x486790`/`0x468ff0`/`0x4691b0`/`0x469380`、`docs/Oblivion_decompiled.c` の該当関数、`/mnt/d/re/Oblivion.esm` の Khajiit `0x000223c7` 再パース。

## 未確認

- `0xb36380` / `0xb363f8`（ランタイム BSS の 5+5 × 0x18B オブジェクト配列、`0x52be80` の非 Tail body スロット経路、`0xb36380` 初期化/破棄は `0x52b6a0` 付近）の完全な初期化元と役割。RACE INDX の格納先 `TESRace+0xe0/+0x224` との関係は本レポートでは未追跡 [部分確定]。
- `0x52be80` / `0x52d2c0` が global slot 6（RightRing）も local 4 として通す range check の意図（実運用 `0xb06574={2,3,4,5,15}` では 6 は渡されない）。レガシー/バグの可能性は [推測]。
- FaceGen ノード名 `FaceGenFace`..`FaceGenEyeRight` の各パーツの実際の生成処理（`0x52cf05` のテーブル参照は確認、ノード生成側の完全な消費経路は本件対象外）[部分確定]。
- 1.6 の既定 body ICON `slot3` が Hand 複製・`slot4` が null である理由、および Imperial ESM 実値との差分理由。
- `0xb065c8` の値（0..8/-1）が指す付属処理の完全な意味（`0x47a9a6` 等の利用先は文字列組み立て/付属ボーン選択で、RACE INDX との直接関係なし）[部分確定]。

## 次

1. 親レーン: 実装判断として、RACE INDX を「19 要素テーブル」として扱わず、head 9 は FaceGen パーツ配列（`0xb10ca8` 相当の順序）、body 5 は global biped slot `{2,3,4,5,15}` 対応（BMDT bit `0x04,0x08,0x10,0x20,0x8000`）で実装する方針を起票する。
2. `app/src/main/cpp/inventory/item_factory.cpp:17-20` の BMDT ビット対応表の不一致を別チケットで修正する（本レポートでは `app/` 未編集）。
3. `0xb36380`/`0xb363f8` と剰余 quirk（slot 6 の aliasing）を必要なら追加の RE チケットにする。
