id: v936
title: v936 — 骨格 NIF のノード木・RACE 19 部品・ARMO biped slot のアタッチ先（Lane AC）
claim: [確定(命令)]（/tmp/opencode/v936_verify.py 実測、出力 /tmp/opencode/v936_verify_out.txt）。
status: confirmed
kind: 確定
targets: 0xb065c8, 0xb06550, 0xb10ca8, 0x8000, 0xb06574, 0xb06588, 0x468ff0, 0xa53f14, 0x0004, 0x0008, 0x0010, 0x0020
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）、`/mnt/d/re/objdump_text.txt`、`/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data` の base Meshes BSA と SI Meshes BSA。"}
  - {target: 0x8000, status: hypothesis, text: "2. 19 部品（RACE の head[9] + male/female body[5]）の付与先ノードを 16 要素スロット表から導く。Tail は slot15 (`0x8000`) と尾ノード。Khajiit `0x223C7` / Argonian `0x23FE9` / Imperial `0x907` の MODL 名と照合する。"}
  - {target: 0x000025BB, status: hypothesis, text: "base_skeleton        Oblivion - Meshes.bsa           meshes\\characters\\_male\\skeleton.nif          408171103   0x000025BB   9659    True   28856     43de349062d2f57b1e581353f1907f8f70bcd3c92b4fe3bd049989b93572d435"}
  - {target: 0x00002B0A, status: hypothesis, text: "base_skeletonbeast   Oblivion - Meshes.bsa           meshes\\characters\\_male\\skeletonbeast.nif     408180762   0x00002B0A   11018   True   34404     f7c889f6a0c42b493c312fbd8dc0e0e84d74a6710647190dae15f9408783d92c"}
  - {target: 0x40002544, status: hypothesis, text: "si_skeleton          DLCShiveringIsles - Meshes.bsa  meshes\\characters\\_male\\skeleton.nif          122097469   0x40002544   9540    True   28856     b822b6b9ec5959f076bd35b58f83b67f28ea3477d05d6095fe6a6122998a4ad9"}
  - {target: 0x40002A5E, status: hypothesis, text: "si_skeletonbeast     DLCShiveringIsles - Meshes.bsa  meshes\\characters\\_male\\skeletonbeast.nif     122116582   0x40002A5E   10846   True   34404     b94ace6f72d256f65c91162dfa9d8688bd1e137a9f0d367701d4c5ef36c6078a"}
  - {target: 0x14000004, status: hypothesis, text: "- **ヘッダ差** [確定(命令)]: base 2 本は `Gamebryo File Format, Version 20.0.0.4`（`ver=0x14000004`）、SI 2 本は `Gamebryo File Format, Version 20.0.0.5`（`ver=0x14000005`）。`bsver=11`・`num_objects` は同一（skeleton 370、skeletonbeast 426）。"}
  - {target: 0x400000, status: hypothesis, text: "[確定(命令)]（`/mnt/d/re/Oblivion.exe` PE セクションから VA 直読み、ImageBase 0x400000。`/mnt/d/re/objdump_text.txt` の参照命令付き）。"}
  - {target: 0xb06588, status: hypothesis, text: "- `0xb06588`: 16 要素の global biped slot 名ポインタ配列（`0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`、`0x47a9a6` 他）。"}
  - {target: 0xb065c8, status: hypothesis, text: "- `0xb065c8`: 16 要素 int、global slot → 付属インデックス（`-1` は付属ノード無し）。`0x4795eb: mov eax,DWORD PTR [edi*4+0xb065c8]` → `0x4795f2: cmp eax,0xffffffff` → `0x4795f7: mov ecx,DWORD PTR [eax*4+0xb06550]`。兄弟参照 `0x47a8a5` / `0x47bf14` / `0x47abe2`。"}
  - {target: 0xb06550, status: hypothesis, text: "- `0xb06550`: 9 要素の付属ボーン/ノード名ポインタ配列。"}
  - {target: 0xb06574, status: hypothesis, text: "- `0xb06574`: 5 要素 int `(2,3,4,5,15)`（RACE body local 0..4 → global slot。`0x47abdb: mov esi,0xb06574`、`0x47ac0b: cmp esi,0xb06588`）。"}
  - {target: 0xb10ca8, status: hypothesis, text: "- `0xb10ca8`: 9 要素の FaceGen 部品名ポインタ配列（`0x52cf05: mov ebp,DWORD PTR [ebp*4+0xb10ca8]`）。"}
  - {target: 0x468ff0, status: hypothesis, text: "- BMDT ビット試験: `0x468ff0` の `0x46900c: movzx eax,WORD PTR [eax+0x4]` / `0x469010: mov edx,1` / `0x469015: shl edx,cl` / `0x469017: test edx,eax` / `0x469019: setne al`。**引数 `cl` は global slot 番号（bit 位置）** [確定(命令)]。"}
  - {target: 0xb06588, status: hypothesis, text: "0xb06588[0..15]:"}
  - {target: 0xb065c8, status: hypothesis, text: "0xb065c8[0..15]:"}
  - {target: 0xb06550, status: hypothesis, text: "0xb06550[0..8]:"}
  - {target: 0xb06574, status: hypothesis, text: "0xb06574[0..4]:"}
  - {target: 0xb065c8, status: hypothesis, text: "slot  slot名       BMDT bit  0xb065c8  0xb06550 の target     target は骨格 NiNode に実在"}
  - {target: 0x0001, status: hypothesis, text: "0    Head         0x0001    0         'Bip01 Head'            human True / beast True"}
  - {target: 0x0002, status: hypothesis, text: "1    Hair         0x0002    0         'Bip01 Head'            human True / beast True"}
  - {target: 0x0004, status: hypothesis, text: "2    UpperBody    0x0004   -1         (なし)                  -"}
  - {target: 0x0008, status: hypothesis, text: "3    LowerBody    0x0008   -1         (なし)                  -"}
  - {target: 0x0010, status: hypothesis, text: "4    Hand         0x0010   -1         (なし)                  -"}
  - {target: 0x0020, status: hypothesis, text: "5    Foot         0x0020   -1         (なし)                  -"}
  - {target: 0x0040, status: hypothesis, text: "6    RightRing    0x0040    1         'Bip01 R Finger1'       human True / beast True"}
  - {target: 0x0080, status: hypothesis, text: "7    LeftRing     0x0080    2         'Bip01 L Finger1'       human True / beast True"}
  - {target: 0x0100, status: hypothesis, text: "8    Amulet       0x0100   -1         (なし)                  -"}
  - {target: 0x0200, status: hypothesis, text: "9    Weapon       0x0200    3         'Weapon'                human True / beast True"}
  - {target: 0x0400, status: hypothesis, text: "10    BackWeapon   0x0400    4         'BackWeapon'            human True / beast True"}
  - {target: 0x0800, status: hypothesis, text: "11    SideWeapon   0x0800    5         'SideWeapon'            human True / beast True"}
  - {target: 0x1000, status: hypothesis, text: "12    Quiver       0x1000    6         'Quiver'                human True / beast True"}
  - {target: 0x2000, status: hypothesis, text: "13    Shield       0x2000    7         'Bip01 L ForearmTwist'  human True / beast True"}
  - {target: 0x4000, status: hypothesis, text: "14    Torch        0x4000    8         'Torch'                 human True / beast True"}
  - {target: 0x8000, status: hypothesis, text: "15    Tail         0x8000   -1         (なし)                  -"}
  - {target: 0xb06550, status: hypothesis, text: "- `0xb06550` の 9 名は両骨格とも 9/9 が verbatim の NiNode 名として実在する [確定(命令)]。"}
  - {target: 0xb065c8, status: hypothesis, text: "- `0xb065c8 = -1` の 6 slot（`UpperBody`, `LowerBody`, `Hand`, `Foot`, `Amulet`, `Tail`）は 0xb06550 経由のアタッチ先を持たない [確定(命令)]。"}
  - {target: 0x8000, status: hypothesis, text: "- `Tail` は slot15 `0x8000` / 0xb065c8 `-1`。骨格側に `Tail` という名の NiNode は無いが、獣人 `SkeletonBeast.NIF` のみ `Bip01 TailRoot`→`Bip01 Tail01`..`Tail08` の尾鎖を持つ（`Skeleton.NIF` には無い）[確定(命令)]。"}
  - {target: 0x0, status: hypothesis, text: "[確定(命令)]（`/tmp/opencode/v936_verify.py`、ESM 無圧縮 RACE レコードを直接パース。3 件とも `flags=0x0`、EDID/FormID/サブレコード数は下記）。"}
  - {target: 0x2297C, status: hypothesis, text: "Khajiit    0x2297C   0x9BF   0x223C7   'Khajiit'   79"}
  - {target: 0x20409, status: hypothesis, text: "Argonian   0x20409   0x909   0x23FE9   'Argonian'  73"}
  - {target: 0x259BF, status: hypothesis, text: "Imperial   0x259BF   0x931   0x907     'Imperial'  71"}
  - {target: 0xe0, status: hypothesis, text: "- v926 実測のとおり、RACE の 19 INDX は **head 9（`TESRace+0xe0 + idx*0x18` MODL / `+0x1b8 + idx*0xc` ICON、名前は `0xb10ca8` の FaceGen 9 部品）** と **male/female body 各 5（ICON は `+0x224 + (idx+5*sex)*0xc`）** に分かれ、body INDX 4 の global slot は `0xb06574[4]=15`（Tail、`0x8000`）[確定(命令)]。body の MODL は INDX ではなく性別セクションに 1 本（`KhajiitTail.NIF` / `Tail.NIF`）[確定(命令)]。"}
  - {target: 0xb10ca8, status: hypothesis, text: "- `0xb10ca8` の 9 要素 [確定(命令)]:"}
  - {target: 0xa5478c, status: hypothesis, text: "0          0xa5478c  FaceGenFace"}
  - {target: 0xa53f14, status: hypothesis, text: "1          0xa53f14  FaceGenEars"}
  - {target: 0xa53f14, status: hypothesis, text: "2          0xa53f14  FaceGenEars"}
  - {target: 0xa5477c, status: hypothesis, text: "3          0xa5477c  FaceGenMouth"}
  - {target: 0xa54768, status: hypothesis, text: "4          0xa54768  FaceGenTeethLower"}
  - {target: 0xa54754, status: hypothesis, text: "5          0xa54754  FaceGenTeethUpper"}
  - {target: 0xa54744, status: hypothesis, text: "6          0xa54744  FaceGenTongue"}
  - {target: 0xa53c58, status: hypothesis, text: "7          0xa53c58  FaceGenEyeLeft"}
  - {target: 0xa53c48, status: hypothesis, text: "8          0xa53c48  FaceGenEyeRight"}
  - {target: 0x0004, status: hypothesis, text: "0           slot2        0x0004    UpperBody   KhajiitTail.NIF / KhajiitTail.NIF     Tail.NIF / Tail.NIF                  なし（ICON のみ）"}
  - {target: 0x0008, status: hypothesis, text: "1           slot3        0x0008    LowerBody   〃                                     〃                                    なし（ICON のみ）"}
  - {target: 0x0010, status: hypothesis, text: "2           slot4        0x0010    Hand        〃                                     〃                                    なし（ICON のみ）"}
  - {target: 0x0020, status: hypothesis, text: "3           slot5        0x0020    Foot        〃                                     〃                                    なし（ICON のみ）"}
  - {target: 0x8000, status: hypothesis, text: "4           slot15       0x8000    Tail        〃                                     〃                                    なし（ICON も slot4 無し）"}
  - {target: 0xb065c8, status: hypothesis, text: "- body[0..3]（UpperBody/LowerBody/Hand/Foot）: 16 要素表で `0xb065c8=-1`、骨格に同名 NiNode なし。MODL は body section-level（Tail NIF が代表）で、各スロット固有の MODL は無し。"}
  - {target: 0x8000, status: hypothesis, text: "- body[4]（Tail, slot15/0x8000）: 尾ノード `Bip01 TailRoot`→`Bip01 Tail01`..`Tail08`（beast のみ）。Tail NIF は `Bip01 Tail01`..`Tail08` + `Bip01 Pelvis` に skin。"}
  - {target: 0xb10ca8, status: hypothesis, text: "[確定(命令)]（骨格 NiNode 名、23 パーツ NIF の NiNode 名、`0xb10ca8` の 9 文字列を突合）。"}
  - {target: 0xb10ca8, status: hypothesis, text: "- `0xb10ca8` の 9 名（8 distinct、`FaceGenEars` は index1/2 で同一ポインタ `0xa53f14`）と、両骨格の NiNode 名（human 71 / beast 80）の交差は **0 件**。`FaceGen` を部分文字列に含む NiNode は骨格・パーツ NIF とも **0 件** [確定(命令)]。"}
  - {target: 0x468ff0, status: hypothesis, text: "[確定(命令)]（`0x468ff0` の `1<<slot` テスト、`0xb06588` / `0xb065c8` / `0xb06550` 実測）。"}
  - {target: 0xb065c8, status: hypothesis, text: "- ARMO/CLOT の BMDT 16-bit の各 bit は、上記 slot 番号の `0xb065c8`→`0xb06550` 写像をそのまま使う。同じ slot は human/beast で同じアタッチ先（`0xb06550` は race 非依存の静的 9 名、両骨格に 9/9 実在）[確定(命令)]。"}
  - {target: 0x2000, status: hypothesis, text: "- 装備側の例: Shield=slot13 (`0x2000`) → `0xb065c8[13]=7` → `0xb06550[7]='Bip01 L ForearmTwist'`、Torch=slot14 (`0x4000`) → 8 → `'Torch'`、BackWeapon=slot10 (`0x0400`) → 4 → `'BackWeapon'`、SideWeapon=slot11 (`0x0800`) → 5 → `'SideWeapon'`、Quiver=slot12 (`0x1000`) → 6 → `'Quiver'`、RightRing=slot6 (`0x0040`) → 1 → `'Bip01 R Finger1'`、LeftRing=slot7 (`0x0080`) → 2 → `'Bip01 L Finger1'`、Amulet=slot8 (`0x0100`) → `-1`（付属ノード無し）[確定(命令)]。"}
  - {target: 0xb065c8, status: hypothesis, text: "- ただし slot 名と同名の NiNode があるのは 5/16 のみで、残りは別名ボーンへ写像される。`0xb065c8=-1` の 6 slot はこの経路ではアタッチ先を持たない（別経路の有無は本レーン未追跡）[確定(命令)] + [部分確定]。"}
  - {target: 0xb065c8, status: hypothesis, text: "1. **同一 slot の human/beast 並置** [確定(命令)]（§4 の表）: `Head` は両方 `Bip01 Head`、`Hand`/`Foot` は両方該当ノード無し（`0xb065c8=-1`）、`Tail` は human なし / beast `Bip01 TailRoot` + `Bip01 Tail01`..`Tail08`。slot 名が明示ノードになるのは両骨格とも 5/16、Tail 系 9 ノードは beast のみ。"}
  - {target: 0xb06550, status: hypothesis, text: "- 個数: **11 個 / 16**（両骨格で同数。`Hair`/`RightRing`/`LeftRing`/`Shield` 等は 0xb06550 の別名ボーンへ写像されるが、slot 名そのままの NiNode は無い）。"}
  - {target: 0xb065c8, status: hypothesis, text: "3. **アタッチ先が全く無い slot（`0xb065c8=-1` かつ同名ノード無し）**: **6 個** = `UpperBody`, `LowerBody`, `Hand`, `Foot`, `Amulet`, `Tail`（`Tail` は beast に尾ノード鎖はあるが 0xb065c8 は -1）。"}
  - {target: 0xb06550, status: hypothesis, text: "4. **検出器の空振り防止** [確定(命令)]: `0xb06550` の 9 名（`Bip01 Head`, `Bip01 R Finger1`, `Bip01 L Finger1`, `Weapon`, `BackWeapon`, `SideWeapon`, `Quiver`, `Bip01 L ForearmTwist`, `Torch`）は両骨格で 9/9 ヒットを確認、`FaceGen*` は両骨格・23 パーツ NIF とも 0 件を確認。1 件も該当しない検査系ではなく、陽性（9/9）と陰性（0 件）の両方を実測。"}
  - {target: 0xb065c8, status: hypothesis, text: "- 条件2（19 部品の付与先と 3 RACE の MODL 照合）: **PASS**。slot 表 16 要素・0xb065c8・0xb06550・0xb06574 を VA 命令付きで実測し、Khajiit/Argonian/Imperial の head 9 MODL・body MODL を ESM 実読。Tail は slot15 `0x8000` / `0xb065c8=-1`、beast の `Bip01 TailRoot`→`Tail01..08`、Tail NIF の skin bones と照合。23 パーツ NIF の sha/off/size も再検証済み。"}
  - {target: 0xb10ca8, status: hypothesis, text: "- 条件3（FaceGen 9 部品の専用アタッチ点）: **PASS**。`0xb10ca8` 9 名は骨格 NiNode・パーツ NiNode のいずれにも 0 件、専用点なし → **Head 直付け**。head[0] は `Bip01 Head` 含む skin bones 5 本。"}
  - {target: 0x468ff0, status: hypothesis, text: "- 条件5（ARMO BMDT 16-bit とノード対応）: **PASS**。`0x468ff0` の `1<<slot` テストと `0xb065c8`→`0xb06550` の写像を実測し、Shield=slot13→`Bip01 L ForearmTwist`、Torch=slot14→`Torch`、BackWeapon/SideWeapon/Quiver、rings→finger1、Amulet=-1 を表にした。"}
  - {target: 0xb06550, status: hypothesis, text: "- 陰性対照: **PASS**。同一 slot 並置、骨格に無い slot 名 11/16、アタッチ先なし 6/16、陽性/陰性の検出確認（0xb06550 9/9、FaceGen 0 件）。"}
  - {target: 0xb065c8, status: hypothesis, text: "- **停止条件: 該当（停止）**。骨格に無い slot 名が **11 個（>3）** で停止条件に当たる（`0xb065c8=-1` の slot も 6 個 >3）。一覧は「陰性対照」§2/§3 に全出しした。FaceGen のアタッチ名は 9 要素（8 distinct、`FaceGenEars` 重複）で専用ノード無しを全名列挙済み。"}
  - {target: 0xb065c8, status: hypothesis, text: "- `0xb065c8=-1` の 6 slot（UpperBody/LowerBody/Hand/Foot/Amulet/Tail）が別経路（別テーブル・スケルトンボーン直参照等）でアタッチされるかは本レーンで追跡していない。本レポートの「アタッチ先なし」は 0xb065c8/0xb06550 経路に限定 [部分確定]。"}
  - {target: 0x52ce18, status: hypothesis, text: "- FaceGen 部品の実行時の組付処理（`0x52ce18`〜`0x52d004` の 9 回ループと `0xb10ca8` 参照）の完全な消費経路は追跡していない [部分確定]。"}
  - {target: 0xb36380, status: hypothesis, text: "- `0xb36380` / `0xb363f8` のランタイム body キャッシュ配列と 19 部品の関係は本レーンで未追跡 [部分確定]。"}
  - {target: 0xb065c8, status: hypothesis, text: "- **#293 へ進んでよいか（AC ゲート判定）: 不可（停止）**。停止条件「骨格に無い slot が 3 つ超」に該当し、骨格に無い slot 名 11/16（`Head`, `Hair`, `UpperBody`, `LowerBody`, `Hand`, `Foot`, `RightRing`, `LeftRing`, `Amulet`, `Shield`, `Tail`）を一覧化した時点で停止する。`0xb065c8=-1` の 6 slot も同様に >3。"}
  - {target: 0xb065c8, status: hypothesis, text: "- 次工程に進む場合、まず上記 11 slot の扱い（別名ボーン写像 / -1 / Tail 鎖）を人間が裁定する必要がある。調査を続けるなら `0xb065c8=-1` の 6 slot の別経路を新規 RE チケットで追う。"}
  - {target: 0xb065c8, status: hypothesis, text: "**該当（停止）**。骨格（両方とも）に NiNode 名として存在しない biped slot 名は **11 個**（`Head`, `Hair`, `UpperBody`, `LowerBody`, `Hand`, `Foot`, `RightRing`, `LeftRing`, `Amulet`, `Shield`, `Tail`）で 3 つ超。加えて 0xb065c8=-1 の slot は 6 個で 3 つ超。全一覧を本節上部の陰性対照に示したため、ここで停止し先へ進まない。"}
値表: claims.tsv#48120-48200, targets.tsv, attach_slots.tsv, biped_slots.tsv

# v936 — 骨格 NIF のノード木・RACE 19 部品・ARMO biped slot のアタッチ先（Lane AC）

計測日: 2026-12-16。Lane AC（read-only: `app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし）。
入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）、`/mnt/d/re/objdump_text.txt`、`/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data` の base Meshes BSA と SI Meshes BSA。
probe/抽出物: `/tmp/opencode/v936_extract.py`、`/tmp/opencode/v936_base_skeleton.nif`、`/tmp/opencode/v936_base_skeletonbeast.nif`、`/tmp/opencode/v936_si_skeleton.nif`、`/tmp/opencode/v936_si_skeletonbeast.nif`、`/tmp/opencode/v936_nifprobe`（nif-core walker `v936dump`）、`/tmp/opencode/v936_nodes.py`→`/tmp/opencode/v936_nodes.json`、`/tmp/opencode/v936_tree.py`→`/tmp/opencode/v936_tree_out.txt`、`/tmp/opencode/v936_parts.py`→`/tmp/opencode/v936_parts/`・`/tmp/opencode/v936_parts_meta.json`、`/tmp/opencode/v936_parts_nodes.py`→`/tmp/opencode/v936_parts_nodes.json`、`/tmp/opencode/v936_verify.py`→`/tmp/opencode/v936_verify_out.txt`。
既存参照: `tmp/re/v926_biped_slots.md`、`tmp/re/v935_si_bsa_order.md`、`tmp/re/v930_asset_refs.md`、`tmp/re/v933_crea_matrix.md`、`tmp/re/v925_race_beast.md`。

## 質問

1. 両骨格（`Characters\_Male\Skeleton.NIF` / `SkeletonBeast.NIF`）の全ノード名と階層を木で出す。base と SI の重複ファイルの有無と差分も明記する。
2. 19 部品（RACE の head[9] + male/female body[5]）の付与先ノードを 16 要素スロット表から導く。Tail は slot15 (`0x8000`) と尾ノード。Khajiit `0x223C7` / Argonian `0x23FE9` / Imperial `0x907` の MODL 名と照合する。
3. head 9 の FaceGen 部品（`FaceGenFace` 等）に専用アタッチ点（`Head` ノード等）があるか。無ければ「Head 直付け」。
4. 人間と獣人で同一 slot のノード名が変わるか対比する（UpperBody/LowerBody/Hand/Foot/Tail 等）。
5. ARMO の `bipedModelID`（BMDT 16 ビット、EXE は `1<<slot` テスト）が同じノードを使うか。装備側 biped slot → ノード名を対応づける（Shield=slot13、Torch=slot14、BackWeapon/SideWeapon/Quiver、rings/amulet）。

## 事実

### 0. 入力検証と BSA 抽出（base / SI 重複）

[確定(命令)]（`/tmp/opencode/v936_verify.py` 実測、出力 `/tmp/opencode/v936_verify_out.txt`）。

- `/mnt/d/re/Oblivion.esm`: `len=277504985 md5=1d276c84cbefb66cb420150801f49f3d`。
- 骨格 4 ファイルはいずれも BSA から再抽出し、伸長後 body の SHA-256 が `/tmp/opencode/v936_*.nif` と一致（4/4）。ファイルは 1 本も編集していない。

```text
tag                  BSA                             key                                           off         size_field   stored  comp   body_len  sha256
base_skeleton        Oblivion - Meshes.bsa           meshes\characters\_male\skeleton.nif          408171103   0x000025BB   9659    True   28856     43de349062d2f57b1e581353f1907f8f70bcd3c92b4fe3bd049989b93572d435
base_skeletonbeast   Oblivion - Meshes.bsa           meshes\characters\_male\skeletonbeast.nif     408180762   0x00002B0A   11018   True   34404     f7c889f6a0c42b493c312fbd8dc0e0e84d74a6710647190dae15f9408783d92c
si_skeleton          DLCShiveringIsles - Meshes.bsa  meshes\characters\_male\skeleton.nif          122097469   0x40002544   9540    True   28856     b822b6b9ec5959f076bd35b58f83b67f28ea3477d05d6095fe6a6122998a4ad9
si_skeletonbeast     DLCShiveringIsles - Meshes.bsa  meshes\characters\_male\skeletonbeast.nif     122116582   0x40002A5E   10846   True   34404     b94ace6f72d256f65c91162dfa9d8688bd1e137a9f0d367701d4c5ef36c6078a
```

- **重複の有無**: `skeleton.nif` と `skeletonbeast.nif` はともに base `Oblivion - Meshes.bsa` と `DLCShiveringIsles - Meshes.bsa` の双方に実在する（v930/v935 の重複 2 骨格と一致）[確定(命令)]。
- **ヘッダ差** [確定(命令)]: base 2 本は `Gamebryo File Format, Version 20.0.0.4`（`ver=0x14000004`）、SI 2 本は `Gamebryo File Format, Version 20.0.0.5`（`ver=0x14000005`）。`bsver=11`・`num_objects` は同一（skeleton 370、skeletonbeast 426）。
- **base vs SI の構造差** [確定(命令)]（`/tmp/opencode/v936_tree_out.txt` 末尾の比較）:

```text
対象            blocks  block size diffs  NiNode 名(順序)一致  children 一致  flags 差分   rotation 差分  translation/scale/extra_refs/controller/collision_object/property_refs 差
skeleton        370     0                 71/71 True            True             70/71        37/71          0
skeletonbeast   426     0                 80/80 True            True             79/80        44/80          0
NiStringExtraData の内容差分: 0（両方）
```

- SI 版も NiNode 名・階層は base と完全一致（差分は version と NiNode の flags/rotation のみ）。実行時のどちらを引くかは既存 `tmp/re/v935_si_bsa_order.md`（既定は base 先勝ち、sticky で SI が勝ち得る）に従い、本レーンでは実行時選択を再検証していない。

### 1. 両骨格の全ノード名と階層（base = SI で同一。節点は台帳 [block index]）

- パース方法 [確定(命令)]: `nif-core` walker（`/tmp/opencode/v936_nifprobe/target/release/v936dump`）が全ブロックの開始/終了 offset を出し（`/tmp/opencode/v936_ranges.tsv`）、`/tmp/opencode/v936_nodes.py` が `NiNode` / `NiStringExtraData` / `NiBSBoneLODController` を再パースして全ブロック終端一致を確認（`walked=true`、WARN なし）。`/tmp/opencode/v936_nodes.json` の `children` から木を構成。
- `Skeleton.NIF`（base/si 共通）: `NiNode=71`、`NiStringExtraData=69`、名前重複 0、root は `[0] 'Scene Root'` のみ。

```text
[0] 'Scene Root'
  [3] 'Bip01'
    [8] 'Bip01 NonAccum'
      [14] 'Bip01 Pelvis'
        [18] 'Bip01 Spine'
          [27] 'Bip01 Spine1'
            [36] 'Bip01 Spine2'
              [45] 'Bip01 Neck'
                [49] 'Bip01 Neck1'
                  [53] 'Bip01 Head'
                    [62] 'Camera01'
                [65] 'Bip01 L Clavicle'
                  [69] 'Bip01 L UpperArm'
                    [78] 'Bip01 L Forearm'
                      [87] 'Bip01 L Hand'
                        [96] 'Bip01 L Finger0'
                          [100] 'Bip01 L Finger01'
                            [104] 'Bip01 L Finger02'
                        [108] 'Bip01 L Finger1'
                          [112] 'Bip01 L Finger11'
                            [116] 'Bip01 L Finger12'
                        [120] 'Bip01 L Finger2'
                          [124] 'Bip01 L Finger21'
                            [128] 'Bip01 L Finger22'
                        [132] 'Bip01 L Finger3'
                          [136] 'Bip01 L Finger31'
                            [140] 'Bip01 L Finger32'
                        [144] 'Bip01 L Finger4'
                          [148] 'Bip01 L Finger41'
                            [152] 'Bip01 L Finger42'
                        [156] 'Bip01 L Wrist Helper'
                        [160] 'Torch'
                      [164] 'Bip01 L ForearmTwist'
                    [168] 'Bip01 L UpperArmTwist'
                  [172] 'Bip01 L Shoulder Helper'
                [176] 'Bip01 R Clavicle'
                  [180] 'Bip01 R UpperArm'
                    [189] 'Bip01 R Forearm'
                      [198] 'Bip01 R Hand'
                        [207] 'Bip01 R Finger0'
                          [211] 'Bip01 R Finger01'
                            [215] 'Bip01 R Finger02'
                        [219] 'Bip01 R Finger1'
                          [223] 'Bip01 R Finger11'
                            [227] 'Bip01 R Finger12'
                        [231] 'Bip01 R Finger2'
                          [235] 'Bip01 R Finger21'
                            [239] 'Bip01 R Finger22'
                        [243] 'Bip01 R Finger3'
                          [247] 'Bip01 R Finger31'
                            [251] 'Bip01 R Finger32'
                        [255] 'Bip01 R Finger4'
                          [259] 'Bip01 R Finger41'
                            [263] 'Bip01 R Finger42'
                        [267] 'Bip01 R Wrist Helper'
                        [271] 'Weapon'
                      [275] 'Bip01 R ForearmTwist'
                    [279] 'Bip01 R UpperArmTwist'
                  [283] 'Bip01 R Shoulder Helper'
              [287] 'BackWeapon'
              [291] 'Quiver'
              [295] 'magicNode'
        [299] 'Bip01 L Thigh'
          [308] 'Bip01 L Calf'
            [317] 'Bip01 L Foot'
              [326] 'Bip01 L Toe0'
        [330] 'Bip01 R Thigh'
          [339] 'Bip01 R Calf'
            [348] 'Bip01 R Foot'
              [357] 'Bip01 R Toe0'
        [361] 'SideWeapon'
```

- `SkeletonBeast.NIF`（base/si 共通）: `NiNode=80`、`NiStringExtraData=78`、名前重複 0。`Skeleton.NIF` の 71 ノードに `Bip01 TailRoot` + `Bip01 Tail01`..`Bip01 Tail08` の 9 ノードを追加した構造で、追加分は `[14] 'Bip01 Pelvis'` の子 `[370]` の 1 本鎖として付く。human-only ノードは 0。

```text
[0] 'Scene Root'
  [3] 'Bip01'
    [8] 'Bip01 NonAccum'
      [14] 'Bip01 Pelvis'
        [18] 'Bip01 Spine'
          [27] 'Bip01 Spine1'
            [36] 'Bip01 Spine2'
              [45] 'Bip01 Neck'
                [49] 'Bip01 Neck1'
                  [53] 'Bip01 Head'
                    [62] 'Camera01'
                [65] 'Bip01 L Clavicle'
                  [69] 'Bip01 L UpperArm'
                    [78] 'Bip01 L Forearm'
                      [87] 'Bip01 L Hand'
                        [96] 'Bip01 L Finger0'
                          [100] 'Bip01 L Finger01'
                            [104] 'Bip01 L Finger02'
                        [108] 'Bip01 L Finger1'
                          [112] 'Bip01 L Finger11'
                            [116] 'Bip01 L Finger12'
                        [120] 'Bip01 L Finger2'
                          [124] 'Bip01 L Finger21'
                            [128] 'Bip01 L Finger22'
                        [132] 'Bip01 L Finger3'
                          [136] 'Bip01 L Finger31'
                            [140] 'Bip01 L Finger32'
                        [144] 'Bip01 L Finger4'
                          [148] 'Bip01 L Finger41'
                            [152] 'Bip01 L Finger42'
                        [156] 'Bip01 L Wrist Helper'
                        [160] 'Torch'
                      [164] 'Bip01 L ForearmTwist'
                    [168] 'Bip01 L UpperArmTwist'
                  [172] 'Bip01 L Shoulder Helper'
                [176] 'Bip01 R Clavicle'
                  [180] 'Bip01 R UpperArm'
                    [189] 'Bip01 R Forearm'
                      [198] 'Bip01 R Hand'
                        [207] 'Bip01 R Finger0'
                          [211] 'Bip01 R Finger01'
                            [215] 'Bip01 R Finger02'
                        [219] 'Bip01 R Finger1'
                          [223] 'Bip01 R Finger11'
                            [227] 'Bip01 R Finger12'
                        [231] 'Bip01 R Finger2'
                          [235] 'Bip01 R Finger21'
                            [239] 'Bip01 R Finger22'
                        [243] 'Bip01 R Finger3'
                          [247] 'Bip01 R Finger31'
                            [251] 'Bip01 R Finger32'
                        [255] 'Bip01 R Finger4'
                          [259] 'Bip01 R Finger41'
                            [263] 'Bip01 R Finger42'
                        [267] 'Bip01 R Wrist Helper'
                        [271] 'Weapon'
                      [275] 'Bip01 R ForearmTwist'
                    [279] 'Bip01 R UpperArmTwist'
                  [283] 'Bip01 R Shoulder Helper'
              [287] 'BackWeapon'
              [291] 'Quiver'
              [295] 'magicNode'
        [299] 'Bip01 L Thigh'
          [308] 'Bip01 L Calf'
            [317] 'Bip01 L Foot'
              [326] 'Bip01 L Toe0'
        [330] 'Bip01 R Thigh'
          [339] 'Bip01 R Calf'
            [348] 'Bip01 R Foot'
              [357] 'Bip01 R Toe0'
        [361] 'SideWeapon'
        [370] 'Bip01 TailRoot'
          [374] 'Bip01 Tail01'
            [383] 'Bip01 Tail02'
              [387] 'Bip01 Tail03'
                [396] 'Bip01 Tail04'
                  [400] 'Bip01 Tail05'
                    [409] 'Bip01 Tail06'
                      [413] 'Bip01 Tail07'
                        [422] 'Bip01 Tail08'
```

- human vs beast の集合差分 [確定(命令)]: 共通 71、beast-only 9 = `['Bip01 Tail01','Bip01 Tail02','Bip01 Tail03','Bip01 Tail04','Bip01 Tail05','Bip01 Tail06','Bip01 Tail07','Bip01 Tail08','Bip01 TailRoot']`、human-only 0。child 名リストが異なる共通ノードは `Bip01 Pelvis` のみ（human: `['Bip01 Spine','Bip01 L Thigh','Bip01 R Thigh','SideWeapon']` → beast: 同 + 末尾 `'Bip01 TailRoot'`）。

### 2. EXE のスロット表・アタッチ表（実測）

[確定(命令)]（`/mnt/d/re/Oblivion.exe` PE セクションから VA 直読み、ImageBase 0x400000。`/mnt/d/re/objdump_text.txt` の参照命令付き）。

- `0xb06588`: 16 要素の global biped slot 名ポインタ配列（`0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`、`0x47a9a6` 他）。
- `0xb065c8`: 16 要素 int、global slot → 付属インデックス（`-1` は付属ノード無し）。`0x4795eb: mov eax,DWORD PTR [edi*4+0xb065c8]` → `0x4795f2: cmp eax,0xffffffff` → `0x4795f7: mov ecx,DWORD PTR [eax*4+0xb06550]`。兄弟参照 `0x47a8a5` / `0x47bf14` / `0x47abe2`。
- `0xb06550`: 9 要素の付属ボーン/ノード名ポインタ配列。
- `0xb06574`: 5 要素 int `(2,3,4,5,15)`（RACE body local 0..4 → global slot。`0x47abdb: mov esi,0xb06574`、`0x47ac0b: cmp esi,0xb06588`）。
- `0xb10ca8`: 9 要素の FaceGen 部品名ポインタ配列（`0x52cf05: mov ebp,DWORD PTR [ebp*4+0xb10ca8]`）。
- BMDT ビット試験: `0x468ff0` の `0x46900c: movzx eax,WORD PTR [eax+0x4]` / `0x469010: mov edx,1` / `0x469015: shl edx,cl` / `0x469017: test edx,eax` / `0x469019: setne al`。**引数 `cl` は global slot 番号（bit 位置）** [確定(命令)]。

```text
0xb06588[0..15]:
 0 Head, 1 Hair, 2 UpperBody, 3 LowerBody, 4 Hand, 5 Foot, 6 RightRing, 7 LeftRing,
 8 Amulet, 9 Weapon, 10 BackWeapon, 11 SideWeapon, 12 Quiver, 13 Shield, 14 Torch, 15 Tail

0xb065c8[0..15]:
 0, 0, -1, -1, -1, -1, 1, 2, -1, 3, 4, 5, 6, 7, 8, -1

0xb06550[0..8]:
 0 'Bip01 Head', 1 'Bip01 R Finger1', 2 'Bip01 L Finger1', 3 'Weapon', 4 'BackWeapon',
 5 'SideWeapon', 6 'Quiver', 7 'Bip01 L ForearmTwist', 8 'Torch'

0xb06574[0..4]:
 2 (UpperBody), 3 (LowerBody), 4 (Hand), 5 (Foot), 15 (Tail)
```

#### 2.1 global slot → アタッチ先ノード（human / beast の骨格実物と突合） [確定(命令)]

```text
slot  slot名       BMDT bit  0xb065c8  0xb06550 の target     target は骨格 NiNode に実在
 0    Head         0x0001    0         'Bip01 Head'            human True / beast True
 1    Hair         0x0002    0         'Bip01 Head'            human True / beast True
 2    UpperBody    0x0004   -1         (なし)                  -
 3    LowerBody    0x0008   -1         (なし)                  -
 4    Hand         0x0010   -1         (なし)                  -
 5    Foot         0x0020   -1         (なし)                  -
 6    RightRing    0x0040    1         'Bip01 R Finger1'       human True / beast True
 7    LeftRing     0x0080    2         'Bip01 L Finger1'       human True / beast True
 8    Amulet       0x0100   -1         (なし)                  -
 9    Weapon       0x0200    3         'Weapon'                human True / beast True
10    BackWeapon   0x0400    4         'BackWeapon'            human True / beast True
11    SideWeapon   0x0800    5         'SideWeapon'            human True / beast True
12    Quiver       0x1000    6         'Quiver'                human True / beast True
13    Shield       0x2000    7         'Bip01 L ForearmTwist'  human True / beast True
14    Torch        0x4000    8         'Torch'                 human True / beast True
15    Tail         0x8000   -1         (なし)                  -
```

- `0xb06550` の 9 名は両骨格とも 9/9 が verbatim の NiNode 名として実在する [確定(命令)]。
- slot 名と同名の NiNode があるのは **5/16**（`Weapon`, `BackWeapon`, `SideWeapon`, `Quiver`, `Torch`）のみ。`Head`/`Hair` は `Bip01 Head`、`RightRing`/`LeftRing` は指ボーン、`Shield` は `Bip01 L ForearmTwist` へ写像される。slot 名 `Hair`/`RightRing` 等そのままのノードは無い [確定(命令)]。
- `0xb065c8 = -1` の 6 slot（`UpperBody`, `LowerBody`, `Hand`, `Foot`, `Amulet`, `Tail`）は 0xb06550 経由のアタッチ先を持たない [確定(命令)]。
- `Tail` は slot15 `0x8000` / 0xb065c8 `-1`。骨格側に `Tail` という名の NiNode は無いが、獣人 `SkeletonBeast.NIF` のみ `Bip01 TailRoot`→`Bip01 Tail01`..`Tail08` の尾鎖を持つ（`Skeleton.NIF` には無い）[確定(命令)]。

### 3. RACE 19 部品と MODL 名の照合（ESM 実読）

[確定(命令)]（`/tmp/opencode/v936_verify.py`、ESM 無圧縮 RACE レコードを直接パース。3 件とも `flags=0x0`、EDID/FormID/サブレコード数は下記）。

```text
RACE       off       size    FormID    EDID       nsubs
Khajiit    0x2297C   0x9BF   0x223C7   'Khajiit'   79
Argonian   0x20409   0x909   0x23FE9   'Argonian'  73
Imperial   0x259BF   0x931   0x907     'Imperial'  71
```

#### 3.1 RACE の 19 スロットの構造

- v926 実測のとおり、RACE の 19 INDX は **head 9（`TESRace+0xe0 + idx*0x18` MODL / `+0x1b8 + idx*0xc` ICON、名前は `0xb10ca8` の FaceGen 9 部品）** と **male/female body 各 5（ICON は `+0x224 + (idx+5*sex)*0xc`）** に分かれ、body INDX 4 の global slot は `0xb06574[4]=15`（Tail、`0x8000`）[確定(命令)]。body の MODL は INDX ではなく性別セクションに 1 本（`KhajiitTail.NIF` / `Tail.NIF`）[確定(命令)]。
- `0xb10ca8` の 9 要素 [確定(命令)]:

```text
head INDX  ptr VA    string
0          0xa5478c  FaceGenFace
1          0xa53f14  FaceGenEars
2          0xa53f14  FaceGenEars
3          0xa5477c  FaceGenMouth
4          0xa54768  FaceGenTeethLower
5          0xa54754  FaceGenTeethUpper
6          0xa54744  FaceGenTongue
7          0xa53c58  FaceGenEyeLeft
8          0xa53c48  FaceGenEyeRight
```

#### 3.2 head 9 の MODL 名・パーツ NIF のノード名（照合結果）

23 パーツ NIF は base `Oblivion - Meshes.bsa` から抽出（`/tmp/opencode/v936_parts/`）。`/tmp/opencode/v936_verify.py` で 23/23 の SHA-256・offset・size フィールド一致を再確認 [確定(命令)]。各 NIF の NiNode ルート名と skin bones は `/tmp/opencode/v936_parts_nodes.json` 実測 [確定(命令)]。

```text
head INDX / FaceGen名    Imperial MODL (root NiNode)                      Khajiit MODL (root NiNode)                              Argonian MODL (root NiNode)
0 FaceGenFace            HeadHuman.nif (Scene Root / skin bones 5)        HeadKhajiit.NIF (Scene Root / skin bones 5)              HeadArgonian.NIF (Scene Root / skin bones 5)
1 FaceGenEars            EarsHuman.nif ('EarsHuman')                     EarsKhajiit.NIF ('_KhajiitEar')                          (MODL なし)
2 FaceGenEars            EarsHuman.nif ('EarsHuman')                     EarsKhajiit.NIF ('_KhajiitEar')                          (MODL なし)
3 FaceGenMouth           MouthHuman.nif ('_MedNeutralMouth')             KhajiitMouth.NIF ('_KhajiitNeutralMouth')                MouthArgonian.NIF ('_ArgonianNeutralMouth')
4 FaceGenTeethLower      TeethLowerHuman.nif ('_MedNeutralteethLower')   KhajiitTeethLower.NIF ('_KhajiitNeutralTeethLower')      TeethLowerArgonian.NIF ('_ArgonianNeutralTeethLower')
5 FaceGenTeethUpper      TeethUpperHuman.nif ('HumanTeethUpper')         KhajiitTeethUpper.NIF ('_KhajiitNeutralTeethUpper')      TeethUpperArgonian.NIF ('_ArgonianTeethUpper')
6 FaceGenTongue          TongueHuman.nif ('_MedNeutraltongue')           KhajiitTongue.NIF ('_KhajiitNeutralTongue')              TongueArgonian.NIF ('_ArgonianNeutralTongue')
7 FaceGenEyeLeft         EyeLeftHuman.nif ('EyeLeftHuman')               EyeLeftHuman.nif ('EyeLeftHuman')（共通）                EyeLeftArgonian.NIF ('EyeLeftArgonian')
8 FaceGenEyeRight        EyeRightHuman.nif ('EyeRightHuman')             EyeRightHuman.nif ('EyeRightHuman')（共通）              EyeRightArgonian.NIF ('EyeRightArgonian')
```

- head[0] の 3 種（HeadHuman / HeadKhajiit / HeadArgonian）は 6 NiNode（`Scene Root`, `Bip01 Head`, `Bip01 L Clavicle`, `Bip01 Neck1`, `Bip01 R Clavicle`, `Bip01 Spine2`）で、skin bones 5 本は `Bip01 Head`, `Bip01 L Clavicle`, `Bip01 Neck1`, `Bip01 R Clavicle`, `Bip01 Spine2` [確定(命令)]。
- 実パス原文（ESM 実測、抜粋）: Khajiit head = `Characters\Khajiit\HeadKhajiit.NIF` 他、Argonian head = `Characters\Argonian\HeadArgonian.NIF` 他、Imperial head = `Characters\Imperial\HeadHuman.nif` 他。body: Khajiit male/female `Characters\Khajiit\KhajiitTail.NIF`、Argonian male/female `Characters\Argonian\Tail.NIF`、Imperial body MODL なし [確定(命令)]。

#### 3.3 body 5（male/female）の MODL/ICON と付与先

```text
body local  global slot  BMDT bit  slot名      Khajiit male/female MODL (section)    Argonian male/female MODL (section)  Imperial MODL
0           slot2        0x0004    UpperBody   KhajiitTail.NIF / KhajiitTail.NIF     Tail.NIF / Tail.NIF                  なし（ICON のみ）
1           slot3        0x0008    LowerBody   〃                                     〃                                    なし（ICON のみ）
2           slot4        0x0010    Hand        〃                                     〃                                    なし（ICON のみ）
3           slot5        0x0020    Foot        〃                                     〃                                    なし（ICON のみ）
4           slot15       0x8000    Tail        〃                                     〃                                    なし（ICON も slot4 無し）
```

- body INDX 0..4 は各 RACE で ICON を持ち、MODL は性別ごとに 1 本のセクション-level（Khajiit/Argonian のみ Tail NIF、Imperial は body MODL 無し）[確定(命令)]。ICON 原文例: Khajiit `Characters\Khajiit\Male\UpperBodyMale.dds` 等、`male_body[4]`=`Characters\Khajiit\Female\tail.dds`、Argonian `Characters\Argonian\Tail.NIF`、Imperial body ICON 8 本。
- Tail NIF の構造 [確定(命令)]: `KhajiitTail.NIF` と `Tail.NIF` はともに行 10 の NiNode `Scene Root`, `Bip01 Pelvis`, `Bip01 Tail01`..`Bip01 Tail08`、skin bones 9 本 `Bip01 Pelvis` + `Bip01 Tail01`..`Tail08`。獣人 `SkeletonBeast.NIF` の `Bip01 Pelvis` / `Bip01 Tail01`..`Tail08`（さらに `Bip01 TailRoot`）と名前が一致し、人間 `Skeleton.NIF` には Tail 系ノードが 0 本 [確定(命令)]。
- 19 部品の付与先まとめ（slot/骨格実物から導出）[確定(命令)]:
  - head[0..8]: 専用アタッチ点は無く Head 直付け（後述 §5）。head[0] は `Bip01 Head` を含む 5 ボーンに skin される。
  - body[0..3]（UpperBody/LowerBody/Hand/Foot）: 16 要素表で `0xb065c8=-1`、骨格に同名 NiNode なし。MODL は body section-level（Tail NIF が代表）で、各スロット固有の MODL は無し。
  - body[4]（Tail, slot15/0x8000）: 尾ノード `Bip01 TailRoot`→`Bip01 Tail01`..`Tail08`（beast のみ）。Tail NIF は `Bip01 Tail01`..`Tail08` + `Bip01 Pelvis` に skin。

### 4. 人間 vs 獣人の同一 slot 対比

[確定(命令)]（骨格 NiNode 実測、§1 の木と §2 の表から）。

```text
slot          human Skeleton.NIF                   beast SkeletonBeast.NIF                  差分
Head(0)       'Bip01 Head' あり                     'Bip01 Head' あり                        同じ
Hair(1)       'Bip01 Head' あり（Hair ノード無し）   'Bip01 Head' あり（Hair ノード無し）      同じ
UpperBody(2)  該当 NiNode 無し（-1）                 該当 NiNode 無し（-1）                    同じ（両方無し）
LowerBody(3)  該当 NiNode 無し（-1）                 該当 NiNode 無し（-1）                    同じ（両方無し）
Hand(4)       該当 NiNode 無し（-1）                 該当 NiNode 無し（-1）                    同じ（両方無し）
Foot(5)       該当 NiNode 無し（-1）                 該当 NiNode 無し（-1）                    同じ（両方無し）
RightRing(6)  'Bip01 R Finger1'                    'Bip01 R Finger1'                        同じ
LeftRing(7)   'Bip01 L Finger1'                    'Bip01 L Finger1'                        同じ
Amulet(8)     該当 NiNode 無し（-1）                 該当 NiNode 無し（-1）                    同じ（両方無し）
Weapon(9)     'Weapon'                            'Weapon'                                 同じ
BackWeapon(10)'BackWeapon'                        'BackWeapon'                             同じ
SideWeapon(11)'SideWeapon'                        'SideWeapon'                             同じ
Quiver(12)    'Quiver'                            'Quiver'                                 同じ
Shield(13)    'Bip01 L ForearmTwist'               'Bip01 L ForearmTwist'                   同じ
Torch(14)     'Torch'                             'Torch'                                  同じ
Tail(15)      なし（Tail 系ノード 0）               'Bip01 TailRoot' + 'Bip01 Tail01'..'Tail08' 異なる（beast のみ 9 ノード）
```

- 共通 71 ノードはすべて同名・同階層（差分は `Bip01 Pelvis` の子に `Bip01 TailRoot` が加わる点と、追加 9 ノードのみ）。slot 名ベースでノード名が変わるのは **Tail のみ** [確定(命令)]。

### 5. FaceGen 9 部品の専用アタッチ点の有無

[確定(命令)]（骨格 NiNode 名、23 パーツ NIF の NiNode 名、`0xb10ca8` の 9 文字列を突合）。

- `0xb10ca8` の 9 名（8 distinct、`FaceGenEars` は index1/2 で同一ポインタ `0xa53f14`）と、両骨格の NiNode 名（human 71 / beast 80）の交差は **0 件**。`FaceGen` を部分文字列に含む NiNode は骨格・パーツ NIF とも **0 件** [確定(命令)]。
- パーツ NIF のルート NiNode 名は `EarsHuman` / `_KhajiitEar` / `_MedNeutralMouth` / `_KhajiitNeutralMouth` / `_ArgonianNeutralMouth` / 歯・舌・眼の各名で、`FaceGen*` 名ではない。頭部本体 3 種（HeadHuman / HeadKhajiit / HeadArgonian）は `Bip01 Head` を含む skin bones を持つ [確定(命令)]。
- したがって head 9 の FaceGen 部品に専用アタッチ点（`Head` 等のノード）は無く、**Head 直付け**（骨格外の追加アタッチ点なし。頭部本体は `Bip01 Head` へ skin、歯・舌・目・耳は単一ルートの静的部品）[確定(命令)]。

#### 5.1 ARMO BMDT との対応（質問 5）

[確定(命令)]（`0x468ff0` の `1<<slot` テスト、`0xb06588` / `0xb065c8` / `0xb06550` 実測）。

- ARMO/CLOT の BMDT 16-bit の各 bit は、上記 slot 番号の `0xb065c8`→`0xb06550` 写像をそのまま使う。同じ slot は human/beast で同じアタッチ先（`0xb06550` は race 非依存の静的 9 名、両骨格に 9/9 実在）[確定(命令)]。
- 装備側の例: Shield=slot13 (`0x2000`) → `0xb065c8[13]=7` → `0xb06550[7]='Bip01 L ForearmTwist'`、Torch=slot14 (`0x4000`) → 8 → `'Torch'`、BackWeapon=slot10 (`0x0400`) → 4 → `'BackWeapon'`、SideWeapon=slot11 (`0x0800`) → 5 → `'SideWeapon'`、Quiver=slot12 (`0x1000`) → 6 → `'Quiver'`、RightRing=slot6 (`0x0040`) → 1 → `'Bip01 R Finger1'`、LeftRing=slot7 (`0x0080`) → 2 → `'Bip01 L Finger1'`、Amulet=slot8 (`0x0100`) → `-1`（付属ノード無し）[確定(命令)]。
- ただし slot 名と同名の NiNode があるのは 5/16 のみで、残りは別名ボーンへ写像される。`0xb065c8=-1` の 6 slot はこの経路ではアタッチ先を持たない（別経路の有無は本レーン未追跡）[確定(命令)] + [部分確定]。

## 陰性対照

1. **同一 slot の human/beast 並置** [確定(命令)]（§4 の表）: `Head` は両方 `Bip01 Head`、`Hand`/`Foot` は両方該当ノード無し（`0xb065c8=-1`）、`Tail` は human なし / beast `Bip01 TailRoot` + `Bip01 Tail01`..`Tail08`。slot 名が明示ノードになるのは両骨格とも 5/16、Tail 系 9 ノードは beast のみ。
2. **骨格に無い slot 名（16 名 vs NiNode 名の完全一致）の全一覧** [確定(命令)]:
   - 存在する 5: `Weapon`, `BackWeapon`, `SideWeapon`, `Quiver`, `Torch`。
   - **存在しない 11**: `Head`, `Hair`, `UpperBody`, `LowerBody`, `Hand`, `Foot`, `RightRing`, `LeftRing`, `Amulet`, `Shield`, `Tail`。
   - 個数: **11 個 / 16**（両骨格で同数。`Hair`/`RightRing`/`LeftRing`/`Shield` 等は 0xb06550 の別名ボーンへ写像されるが、slot 名そのままの NiNode は無い）。
3. **アタッチ先が全く無い slot（`0xb065c8=-1` かつ同名ノード無し）**: **6 個** = `UpperBody`, `LowerBody`, `Hand`, `Foot`, `Amulet`, `Tail`（`Tail` は beast に尾ノード鎖はあるが 0xb065c8 は -1）。
4. **検出器の空振り防止** [確定(命令)]: `0xb06550` の 9 名（`Bip01 Head`, `Bip01 R Finger1`, `Bip01 L Finger1`, `Weapon`, `BackWeapon`, `SideWeapon`, `Quiver`, `Bip01 L ForearmTwist`, `Torch`）は両骨格で 9/9 ヒットを確認、`FaceGen*` は両骨格・23 パーツ NIF とも 0 件を確認。1 件も該当しない検査系ではなく、陽性（9/9）と陰性（0 件）の両方を実測。

## 判定

- 条件1（両骨格の全ノード名・階層、base/SI 重複と差分）: **PASS**。human 71 NiNode / beast 80 NiNode の木を verbatim で出し、base/SI 重複 4 本の offset/size/sha と差分（header 20.0.0.4 vs .5、flags 70/71・rotation 37/71、beast flags 79/80・rotation 44/80、名前・children は完全一致）を確認。
- 条件2（19 部品の付与先と 3 RACE の MODL 照合）: **PASS**。slot 表 16 要素・0xb065c8・0xb06550・0xb06574 を VA 命令付きで実測し、Khajiit/Argonian/Imperial の head 9 MODL・body MODL を ESM 実読。Tail は slot15 `0x8000` / `0xb065c8=-1`、beast の `Bip01 TailRoot`→`Tail01..08`、Tail NIF の skin bones と照合。23 パーツ NIF の sha/off/size も再検証済み。
- 条件3（FaceGen 9 部品の専用アタッチ点）: **PASS**。`0xb10ca8` 9 名は骨格 NiNode・パーツ NiNode のいずれにも 0 件、専用点なし → **Head 直付け**。head[0] は `Bip01 Head` 含む skin bones 5 本。
- 条件4（human vs beast 同一 slot 対比）: **PASS**。共通 71 ノードは同名同階層、beast のみ Tail 系 9 ノード追加、slot 単位で変わるのは Tail のみ。
- 条件5（ARMO BMDT 16-bit とノード対応）: **PASS**。`0x468ff0` の `1<<slot` テストと `0xb065c8`→`0xb06550` の写像を実測し、Shield=slot13→`Bip01 L ForearmTwist`、Torch=slot14→`Torch`、BackWeapon/SideWeapon/Quiver、rings→finger1、Amulet=-1 を表にした。
- 陰性対照: **PASS**。同一 slot 並置、骨格に無い slot 名 11/16、アタッチ先なし 6/16、陽性/陰性の検出確認（0xb06550 9/9、FaceGen 0 件）。
- **停止条件: 該当（停止）**。骨格に無い slot 名が **11 個（>3）** で停止条件に当たる（`0xb065c8=-1` の slot も 6 個 >3）。一覧は「陰性対照」§2/§3 に全出しした。FaceGen のアタッチ名は 9 要素（8 distinct、`FaceGenEars` 重複）で専用ノード無しを全名列挙済み。

## 未確認

- `0xb065c8=-1` の 6 slot（UpperBody/LowerBody/Hand/Foot/Amulet/Tail）が別経路（別テーブル・スケルトンボーン直参照等）でアタッチされるかは本レーンで追跡していない。本レポートの「アタッチ先なし」は 0xb065c8/0xb06550 経路に限定 [部分確定]。
- 実行時に base と SI のどちらの骨格ファイルが読まれるか（sticky 回転含む）は `/tmp/re/v935_si_bsa_order.md` の既存結論に依拠し、本レーンでは実行・端末検証していない（端末/adb 禁止）[部分確定]。
- `NiBSBoneLODController` の `lod` / `node_sets` の意味と描画側消費は本レーンの対象外（walk とブロック終端一致のみ確認）[部分確定]。
- FaceGen 部品の実行時の組付処理（`0x52ce18`〜`0x52d004` の 9 回ループと `0xb10ca8` 参照）の完全な消費経路は追跡していない [部分確定]。
- `0xb36380` / `0xb363f8` のランタイム body キャッシュ配列と 19 部品の関係は本レーンで未追跡 [部分確定]。

## 次

- **#293 へ進んでよいか（AC ゲート判定）: 不可（停止）**。停止条件「骨格に無い slot が 3 つ超」に該当し、骨格に無い slot 名 11/16（`Head`, `Hair`, `UpperBody`, `LowerBody`, `Hand`, `Foot`, `RightRing`, `LeftRing`, `Amulet`, `Shield`, `Tail`）を一覧化した時点で停止する。`0xb065c8=-1` の 6 slot も同様に >3。
- 次工程に進む場合、まず上記 11 slot の扱い（別名ボーン写像 / -1 / Tail 鎖）を人間が裁定する必要がある。調査を続けるなら `0xb065c8=-1` の 6 slot の別経路を新規 RE チケットで追う。

## 停止条件の該当

**該当（停止）**。骨格（両方とも）に NiNode 名として存在しない biped slot 名は **11 個**（`Head`, `Hair`, `UpperBody`, `LowerBody`, `Hand`, `Foot`, `RightRing`, `LeftRing`, `Amulet`, `Shield`, `Tail`）で 3 つ超。加えて 0xb065c8=-1 の slot は 6 個で 3 つ超。全一覧を本節上部の陰性対照に示したため、ここで停止し先へ進まない。
