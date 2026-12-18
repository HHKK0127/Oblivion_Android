id: v940
title: v940 — 体部 NIF の NiSkinInstance / NiSkinData / NiSkinPartition 構造とボーン索引・bind pose（Lane AG）
claim: [確定(命令)]（python3 から v928_bsa.extract で抽出、全 10 ファイルが Gamebryo 20.0.0.4 / BSVER 11）。
status: confirmed
kind: 確定
targets: 0x74A390, 0x72C420, 0x72D860, 0x74A2D0, 0x74B220, 0x74C770, 0x7124A0, 0x72BD10, 0x72BDB0, 0x72CAA0, 0x72ED50, 0x72F210
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-16
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）"}
  - {target: 0x00010ede, status: hypothesis, text: "upperbody         meshes\\characters\\_male\\upperbody.nif       403563570   0x00010ede  69342   103031    5c199a3edc4804ddf02dca2647f5cdd201092f2b1465a332c076f68775f0bbc0"}
  - {target: 0x0000bb89, status: hypothesis, text: "lowerbody         meshes\\characters\\_male\\lowerbody.nif       398976175   0x0000bb89  48009    84154     a123cf2c1ce0d6d6547f55de9ce2beb506b26bdd2c95586dbdfedc3496726d45"}
  - {target: 0x00017d0c, status: hypothesis, text: "hand              meshes\\characters\\_male\\hand.nif            398065144   0x00017d0c  97548   182623    387eeed0193bba3a74f02074d2e050d82d7fcd82b58d3c859b91471ebf478d41"}
  - {target: 0x00007377, status: hypothesis, text: "foot              meshes\\characters\\_male\\foot.nif            398035585   0x00007377  29559    49123    5182e29c4afe5b1e20f92667cc0a36926ca8160b017ba009f5f1cbe521ecf6cd"}
  - {target: 0x00017575, status: hypothesis, text: "femaleupperbody   meshes\\characters\\_male\\femaleupperbody.nif 397939980   0x00017575  95605   151391    fb0f331247bfa67bf9996044b7f0c807b69ff1665e8cd5f94cffbe0416bedf13"}
  - {target: 0x0000ae36, status: hypothesis, text: "femalelowerbody   meshes\\characters\\_male\\femalelowerbody.nif 397895382   0x0000ae36  44598    76848    1a0eddd5f3d9aec4deadd4e8c72131ba23754ac0bf1d67ede79533213d0fcb56"}
  - {target: 0x0001879f, status: hypothesis, text: "femalehand        meshes\\characters\\_male\\femalehand.nif     397795127   0x0001879f 100255   188651    b2ce46e1ccfdbfa0b80c27ebc11fc7fa13c83e1ca8579f4032a8d6af2d90943a"}
  - {target: 0x00006db5, status: hypothesis, text: "femalefoot        meshes\\characters\\_male\\femalefoot.nif     397767042   0x00006db5  28085    49061    4dd588fb290aa7d1c83f330ee5255738e6c5b6f6c8cfbaddea161baed2f63151"}
  - {target: 0x00002a4e, status: hypothesis, text: "khajiittail       meshes\\characters\\khajiit\\khajiittail.nif   382673335   0x00002a4e  10830    17828    e49aa6fabb2c52bb8a5185dd83630581d3d5a7f48a331eb77a5b0207c0e0c05f"}
  - {target: 0x00002c24, status: hypothesis, text: "argonian_tail     meshes\\characters\\argonian\\tail.nif          338562882   0x00002c24  11300    17823    27eb77de8c01ea49d8fd9f9054dc89a18cb25595a5e471ba25496366ec392702"}
  - {target: 0x14000004, status: hypothesis, text: "- 全ファイル `Gamebryo File Format, Version 20.0.0.4`（ver `0x14000004`）、`bsver=11`。"}
  - {target: 0x00, status: hypothesis, text: "0x00     4     Ref (u32)        Data                     abs 10813 = 8 (NiSkinData block)"}
  - {target: 0x04, status: hypothesis, text: "0x04     4     Ref (u32)        Skin Partition           abs 10817 = 9 (NiSkinPartition block; since 10.1.0.101)"}
  - {target: 0x08, status: hypothesis, text: "0x08     4     Ptr (u32)        Skeleton Root            abs 10821 = 0 (NiNode 'Scene Root')"}
  - {target: 0x0c, status: hypothesis, text: "0x0c     4     u32              Num Bones                abs 10825 = 9"}
  - {target: 0x10, status: hypothesis, text: "0x10     4*N   Ptr[Num Bones]   Bones                    abs 10829..10865 = [10,11,12,13,14,15,16,17,18]（同 NIF の NiNode block index）"}
  - {target: 0x00, status: hypothesis, text: "0x00     52       NiTransform             Skin Transform（root skin transform）: rotation f32[3][3] 36 B + translation f32[3] 12 B + scale f32 4 B"}
  - {target: 0x34, status: hypothesis, text: "0x34     4        u32                     Num Bones（KhajiitTail abs 10917 = 9）"}
  - {target: 0x38, status: hypothesis, text: "0x38     1        bool (u8)               Has Vertex Weights（abs 10921 = 1）"}
  - {target: 0x39, status: hypothesis, text: "0x39     var      BoneData[Num Bones]     各エントリ:"}
  - {target: 0x00, status: hypothesis, text: "+0x00  52       NiTransform             Skin Transform（rotation 36 + translation 12 + scale 4）"}
  - {target: 0x34, status: hypothesis, text: "+0x34  16       NiBound                 Bounding Sphere: center f32[3] + radius f32（絶対 10974..10990）"}
  - {target: 0x44, status: hypothesis, text: "+0x44  2        u16                     Num Vertices（絶対 10990 = 9）"}
  - {target: 0x46, status: hypothesis, text: "+0x46  6*N      BoneVertData[NumVertices]  各 { u16 Vertex Index; f32 Weight } = 6 B（10992..11046）"}
  - {target: 0x00, status: hypothesis, text: "0x00         4           u32                     Num Partitions（abs 13112 = 1）"}
  - {target: 0x04, status: hypothesis, text: "0x04         var         SkinPartition[NumPartitions]  各エントリ（KhajiitTail entry_off=13116）:"}
  - {target: 0x00, status: hypothesis, text: "+0x00      2           u16                     Num Vertices（13116 = 145）"}
  - {target: 0x02, status: hypothesis, text: "+0x02      2           u16                     Num Triangles（13118 = 315）"}
  - {target: 0x04, status: hypothesis, text: "+0x04      2           u16                     Num Bones（13120 = 9）"}
  - {target: 0x06, status: hypothesis, text: "+0x06      2           u16                     Num Strips（13122 = 1）"}
  - {target: 0x08, status: hypothesis, text: "+0x08      2           u16                     Num Weights Per Vertex（13124 = 4）"}
  - {target: 0x0a, status: hypothesis, text: "+0x0a      2*NumBones  u16[NumBones]           Bones（palette; index into NiSkinData bone index; 13126..13144 = [0..8]）"}
  - {target: 05000000, status: hypothesis, text: "- **NiSkinData 側**: `BoneVertData { u16 vertex_index; f32 weight }` = 6 B/項目、bone ごとの疎リスト（`BoneData[i].NumVertices` 個）。値は IEEE-754 little-endian f32、範囲は全スキンで最小非ゼロ `0.05000000`（実際の f32 は例 `0.05000000074505806`）〜最大 `1.00000000`、整数への量子化は無い。非ゼロ weight の分布は頂点ごとに 1〜4 本（`nz_per_vertex_dist` は全スキンで最大 4、5 本以上 0）。"}
  - {target: 9604645e, status: hypothesis, text: "- **正規化**: partition の各頂点行の重み和は 8,173 行すべてで `1.0` に対し最大誤差 `5.960464477539063e-08`（f32 丸め）、min `0.999999940`、max `1.000000037`。NiSkinData 側も頂点和は 1.0（同じ頂点集合）、partition の重みは NiSkinData の同 vertex/bone と比較して最大差 `0`〜`5.9604645e-08`（全 bone-set mismatches = 0）[確定(命令)]。"}
  - {target: 0x74A4B7, status: hypothesis, text: "- **0 の意味**: 重み `0.0` は「そのスロットは無効（各頂点の影響ボーンは最大 4、非ゼロは 1〜4 本）」を表すパディング。全 17 partition で `weight==0.0` のスロットの bone index は必ず `0`（`zero-w with nonzero bi = 0`、`min nonzero weight = 0.0500`）。頂点に非ゼロ重みが 0 本の行は 0 件 [確定(命令)]。`boneIndices` が無い場合の EXE 側読み手（0x74A4B7 の分岐）は `palette[k]` を直接使うが、今回の全 partition は `Has Bone Indices=1`。"}
  - {target: 0x74A2D0, status: hypothesis, text: "- EXE のフォールバック生成（`0x74A2D0`）は partition が無い場合 `NiSkinData` から `0x72ED50` で partition を作り、`maxBonesPerVertex=4`、`maxBonesPerPartition=max(4, NiSkinData.NumBones)` を渡している（0x74A30F..0x74A349）[確定(命令)]。"}
  - {target: 0x72F210, status: hypothesis, text: "- クラス登録/allocator: `NiSkinData` `0x72F210`（size 0x48, vtable `0xA80424`）、`NiSkinInstance` `0x72BD10`（size 0x2c, vtable `0xA684CC`）、`NiSkinPartition` `0x72CAA0`（size 0x10, vtable `0xA80384`）、`NiSkinPartition::Partition` ctor `0x72C420`（size 0x2c, vtable `0xA80378`）。"}
  - {target: 0x731073, status: hypothesis, text: "- 登録呼び出し: `0x731073 push 0x72f210` / `0x731082 push 0x72bd10` / `0x731091 push 0x72caa0`。"}
  - {target: 0x72BDB0, status: hypothesis, text: "- `NiSkinInstance` フィールドローダ **`0x72BDB0`**（vtable +0x20）: `0x72BE01 cmp DWORD PTR [ebp+0xd8],0xa010065`、`0x72BE0D..0x72BE18` で 10.1.0.101 以降は Skin Partition Ref (=+0x0c) を `0x7124A0`+`0x75FA90` でリンク、`0x72BDB0..0x72BE01` で Data Ref (=+0x08) を `0x7124A0` で読込（旧版の +0x0c は後述 `0x72BE70` 側で Data の partition から補完）、`0x72BE1D..0x72BE26` Skeleton Root (=+0x10)、`0x72BE29..0x72BE64` Num Bones (`0x7124D0`) と Bones ポインタ配列 (=+0x14) を alloc/fill。"}
  - {target: 0x72F420, status: hypothesis, text: "- `NiSkinData` フィールドローダ **`0x72F420`**（vtable +0x1c）: `0x72F46E..0x72F472 [ebx+0xc]` に Skin Transform を `0x718B70` でロード、`0x72F47D..0x72F496` Num Bones (=+0x40)、`0x72F498..0x72F4D8` BoneData 配列 (+0x44, stride 0x4c, alloc 0x4c*N, ctor `0x72EF90`)、`0x72F4DF..0x72F536` Has Vertex Weights (version >= 0x0401000d), `0x72F7D5..` 各 BoneData: `0x718BB0` (+0x00 Skin Transform), `0x716EE0` (+0x34 Bounding Sphere), `0x72F7F0..` u16 Num Vertices (+0x48), weights 配列 (+0x44 ptr, 8 B/entry)。"}
  - {target: 0x72F290, status: hypothesis, text: "- `NiSkinData` 旧版 Skin Partition Ref ローダ **`0x72F290`**（vtable +0x20）: version `0x04000001 <= v < 0x0A010065` のときだけ `0x7124A0`→`0x75FA90` で +0x08 に Ref を読む。"}
  - {target: 0x72E010, status: hypothesis, text: "- `NiSkinPartition` フィールドローダ **`0x72E010`**（vtable +0x1c）: `0x72E043..0x72E062` stream `[edi+0x21c]` vtable+4 で u32 Num Partitions を `[esi+0x8]` に読む、`0x72E064..0x72E0B6` `0x2c*N` 要素配列を alloc (`0x984BCF`, ctor `0x72C420`/dtor `0x72C450`) して `[esi+0xc]` に格納、`0x72E0C6..0x72E0DD` 各要素を **`0x72D860`** で読む。"}
  - {target: 0x72D860, status: hypothesis, text: "- `0x72D860`（partition 1 要素の読み手）のファイル→ランタイム対応:"}
  - {target: 0x1c, status: hypothesis, text: "- 5×u16 → `+0x1c`(NumVertices), `+0x1e`(NumTriangles), `+0x20`(NumBones), `+0x22`(NumStrips), `+0x24`(NumWeightsPerVertex)（`0x72D883..0x72D90A`）。"}
  - {target: 0x04, status: hypothesis, text: "- `u16[NumBones]` → `+0x04` pointer（`0x72D90C..0x72D94A`）。"}
  - {target: 0x0c, status: hypothesis, text: "- HasVertexMap + `u16[NumVertices]` → `+0x0c` pointer（`0x72D94F..0x72D9C9`）。"}
  - {target: 0x08, status: hypothesis, text: "- HasVertexWeights + f32[NumVertices*nwpv] → `+0x08` pointer（`0x72D9CC..0x72DA55`）。"}
  - {target: 0x18, status: hypothesis, text: "- Strip Lengths → `+0x18` pointer、faces/indices → `+0x14` pointer（`0x72DA58..0x72DB55`）。"}
  - {target: 0x10, status: hypothesis, text: "- HasBoneIndices + u8[NumVertices*nwpv] → `+0x10` pointer（`0x72DB58..0x72DBA3`）。"}
  - {target: 0x220, status: hypothesis, text: "- 別ストリーム（`[stream+0x220]`）用の並行 reader として `0x72E100` / `0x72DBC0` がある（役割は NIF load とは別経路。詳細未確認）[部分確定]。"}
  - {target: 0x74A390, status: hypothesis, text: "- **`0x74A390`**（per-vertex CPU skinning 本体、arg: NiSkinInstance*, partition*, ...）:"}
  - {target: 0x08, status: hypothesis, text: "- NiSkinInstance +0x08 → NiSkinData (`0x74A39E`)、+0x10 Skeleton Root +0x64 world を `0x718A80` (`0x74A3AC..0x74A3B2`)、NiSkinData +0x0c root skin transform を `0x53D7A0` (`0x74A3C4..0x74A3C7`)、+0x44 bone_data array (`0x74A3E7`)。"}
  - {target: 0x0c, status: hypothesis, text: "- partition +0x0c の vertex_map から元頂点 index を取得 (`0x74A42D..0x74A434`)、shape data `[+0xb4]` の positions/normals (`+0x1c`/`+0x20`) を読む (`0x74A412..0x74A451`)。"}
  - {target: 0x24, status: hypothesis, text: "- ループ回数 = partition +0x24 NumWeightsPerVertex (`0x74A487`, `0x74A66E`)。"}
  - {target: 0x10, status: hypothesis, text: "- bone index: partition +0x10 BoneIndices があれば `[vertexIndex*nwpv + k]` (`0x74A4B7..0x74A4C3`)、無ければ palette[k] (`0x74A4D0..0x74A4D3`) → palette `partition+0x04` (`0x74A4C7..0x74A4CA`) → global bone index。"}
  - {target: 0x14, status: hypothesis, text: "- bone 行列: `NiSkinInstance+0x14` Bones 配列の node pointer (`0x74A4D7..0x74A4E4`)、node+0x64 world 行列と `boneData + globalBoneIndex*0x4c` の skin transform (`0x74A4E7..0x74A50A`) を合成し、weight は partition +0x08 の float 配列を `vertexIndex*16 + k*4` で読む (`0x74A49D..0x74A4A9`, `0x74A53F..0x74A546`)。"}
  - {target: 0x74A390, status: hypothesis, text: "- この `0x74A390` を呼ぶ 3 関数: **`0x74B220`**（`0x74B22E` 呼出）、**`0x74B3C0`**（`0x74B523`/`0x74B53C`/`0x74B555` 呼出）、**`0x74B7A0`**（`0x74B91F`/`0x74B938` 呼出）。いずれも partition array を `idx * 0x2c + [partitionObj+0xc]` で参照し（`0x74B2B4`, `0x74B44D`, `0x74B836`）、`+0x1c` NumVertices、`+0x1e` NumTriangles、`+0x22` NumStrips、`+0x14` faces/indices を読む（`0x74B44D..0x74B52C`）[確定(命令)]。"}
  - {target: 0x74C770, status: hypothesis, text: "- これらは **`0x74C770`** から呼ばれる。`0x74C770` は `[esi+0x5c]` 個の配列から `0x9859DD`（MSVC `rand()`: `(state*0x343fd+0x269ec3)>>16 & 0x7fff`）で index を選び、`[edi+0xb8]` が非 NULL なら `0x74C83D`(→`0x74B3C0`) / `0x74C87A`(→`0x74B7A0`) / `0x74C8B7`(→`0x74B220`) へ分岐、スキン無しなら `0x74C85E`→`0x74BCD0` / `0x74C89B`→`0x74AE30` / `0x74C8D8`→`0x74AD30` へ分岐する（`0x74C7F7..0x74C8EA`）。`0x74A390` は 3 頂点分呼ばれ（`0x74B523/53C/555` 等）、ランダム三角形のサンプリング/位置計算に使われる。**rand を使い 1 回の呼び出しで 1 三角形だけ処理するため、これは全メッシュ描画ではなくスキン付きメッシュのランダムサンプル経路（スキン付きパーティクル等）と見られる** [部分確定]。"}
  - {target: 0x74C81F, status: hypothesis, text: "- スキン付きコンテキストの partition 未生成時は `0x74C81F`→`0x74A2D0` が `NiSkinData` から partition を生成して `+0x8` に `0x75FA90` で保持する（`0x74A2D0..0x74A36F`、`0x72C980` で size 0x10 / vtable `0xA80384` の NiSkinPartition を初期化、`0x72ED50` で構築）[確定(命令)]。"}
  - {target: 0x00, status: hypothesis, text: "- `NiSkinData` 先頭の **root Skin Transform S**（52 B、offset 0x00）は `NiSkinData` の `+0x0c` にあり、`NiSkinInstance` の `Bones` 配列が指す各 NiNode の bind world 行列 `W_i` と組み合わせて、`BoneData[i]` の 52 B Skin Transform `B_i` を次の関係で決める:"}
  - {target: 0x00002a4e, status: hypothesis, text: "BSA offset / size_field       382673335 / 0x00002a4e                     403563570 / 0x00010ede"}
  - {target: 0x72E010, status: hypothesis, text: "- 条件4（NiSkinPartition の分裂の意味と EXE 読み手/実行時消費 VA）: **PASS**。partition は bone palette 制限付き submesh（hand のみ 2 分割、他は 1）、strip 1 本で `NumTriangles=strip_len-2`（非縮退は shape data と一致）、`vertex_map` はローカル→元頂点。読み手 VA `0x72E010`→`0x72D860`、`NiSkinInstance` `0x72BDB0`、`NiSkinData` `0x72F420`/`0x72F290`、allocator `0x72BD10`/`0x72F210`/`0x72CAA0`/`0x72C420`、実行時 skinning 消費 `0x74A390` と呼出元 `0x74B220`/`0x74B3C0`/`0x74B7A0`/`0x74C770`、フォールバック構築 `0x74A2D0`→`0x72ED50` を VA 付きで記載。"}
  - {target: 0x00, status: hypothesis, text: "- 条件5（bind pose の決定要素）: **PASS**。`NiSkinData` root Skin Transform S（offset 0x00, 52 B）+ 骨格/同梱 NiNode world W_i から `BoneData[i].Skin Transform B_i = inverse(S∘W_i)`（全 15 スキン最大残差 3.87e-5）、`v_world = S^-1 v_mesh` を bbox/座標で実測、S 無視時の不一致（最大 112.05）も提示。"}
  - {target: 0x74A390, status: hypothesis, text: "- **GPU キャラクター描画経路の `NiSkinPartition` 消費関数**: 本レーンで特定した実行時消費は `0x74A390`（CPU スキニング頂点計算）と、`rand()` でメッシュ/三角形を選ぶ `0x74C770`→`0x74B220/B3C0/B7A0` 経路（スキン付きメッシュのサンプリング、スキン付きパーティクル等と推定 [推測]）。通常のキャラクター全メッシュ描画が GPU シェーダ `Bones` パレット/頂点属性をどの VA で構築するか（`SkinModelViewProj`/`Bones` 定数、NiGeometry 側の skin ポインタ経路）は確定できていない [未確認]。"}
  - {target: 0x72E100, status: hypothesis, text: "- `0x72E100` / `0x72DBC0`（stream `+0x220` 経路）および `0x72F750`（同経路の NiSkinData 版）の実行時用途（別ストリームでのロード/複製/セーブのどれか）は未確定 [部分確定]。"}
  - {target: 0x26, status: hypothesis, text: "- `NiSkinPartition::Partition` の `+0x26` / `+0x28` の実行時フィールドの意味（ctor `0x72C420` が +0x28 を 0 初期化、loader `0x72D860` では未設定）は未追跡 [未確認]。"}
  - {target: 0x18, status: hypothesis, text: "- `NiSkinInstance` ランタイムの `+0x18`〜`+0x28` フィールド（allocator が `+0x18=-1` その他 0 初期化）の役割は本レーンでは未追跡 [未確認]。"}
値表: claims.tsv#48487-48554, targets.tsv

# v940 — 体部 NIF の NiSkinInstance / NiSkinData / NiSkinPartition 構造とボーン索引・bind pose（Lane AG）

計測日: 2026-12-16。Lane AG（read-only RE。`app/`・`rust/`・`docs/` は不編集、端末/adb 不使用、commit なし）。

入力・正典（read-only）:
- `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）
- `/mnt/d/re/objdump_text.txt`（107 MB、objdump テキスト）
- `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion - Meshes.bsa` / `DLCShiveringIsles - Meshes.bsa`
- `/mnt/d/re/nifxml/nif.xml`
- 既存: `tmp/re/v936_attach_nodes.md`、`tmp/re/v930_asset_refs.md`、`tmp/re/v928_facegen_struct.md`、`tmp/re/s69_nif.md`

probe / 抽出物:
- 抽出 NIF: `/tmp/opencode/v940_upperbody.nif`、`v940_lowerbody.nif`、`v940_hand.nif`、`v940_foot.nif`、`v940_femaleupperbody.nif`、`v940_femalelowerbody.nif`、`v940_femalehand.nif`、`v940_femalefoot.nif`、`v940_khajiittail.nif`、`v940_argonian_tail.nif`
- 骨格: `/tmp/opencode/v936_base_skeleton.nif`、`/tmp/opencode/v936_base_skeletonbeast.nif`
- walker ダンプ: `/tmp/opencode/v940_nifprobe/`（`rust/crates/nif-core` をコピーして bin `v940dump` を追加。リポジトリは不変更）、出力 `/tmp/opencode/v940_dump_all.txt`
- パーサ・解析: `/tmp/opencode/v940_parse.py` → `/tmp/opencode/v940_parsed.json` / `/tmp/opencode/v940_parse_out.txt`、`/tmp/opencode/v940_analyze.py` → `/tmp/opencode/v940_analyze_out.txt`

---

## 質問

1. `NiSkinInstance` / `NiSkinData` / `NiSkinPartition` の構造と各フィールドの意味を、実 NIF のバイト/オフセット実測・クラスブロックの型/サイズ/リンク付きで示す。
2. ボーン索引が骨格ノードの何順に並ぶか（NiNode 子順か別表か）。`Skeleton.NIF` / `SkeletonBeast.NIF` と照合して実測で示す。
3. ウェイトの格納形式（正規化・バイト幅・1 頂点あたり最大本数、0 の意味）を示す。
4. `NiSkinPartition` の分割の意味と描画時の使い方（exe の読み手/描画関数 VA を添える）。
5. bind pose がどのブロックのどの値で決まるか（NiSkinData の skinTransform、bone transforms、vertex positions 等）を示す。

陰性対照: Khajiit の Tail と Imperial の UpperBody でボーン数・ウェイト本数・分割数などの差を示す。スキンを持たない体部メッシュの有無を確認する。

---

## 事実

### 0. 入力検証と BSA 抽出（Oblivion - Meshes.bsa）

[確定(命令)]（`python3` から `v928_bsa.extract` で抽出、全 10 ファイルが Gamebryo 20.0.0.4 / BSVER 11）。

```text
tag               key (Meshes BSA 小文字)                    off         size_field  stored  body_len  sha256
upperbody         meshes\characters\_male\upperbody.nif       403563570   0x00010ede  69342   103031    5c199a3edc4804ddf02dca2647f5cdd201092f2b1465a332c076f68775f0bbc0
lowerbody         meshes\characters\_male\lowerbody.nif       398976175   0x0000bb89  48009    84154     a123cf2c1ce0d6d6547f55de9ce2beb506b26bdd2c95586dbdfedc3496726d45
hand              meshes\characters\_male\hand.nif            398065144   0x00017d0c  97548   182623    387eeed0193bba3a74f02074d2e050d82d7fcd82b58d3c859b91471ebf478d41
foot              meshes\characters\_male\foot.nif            398035585   0x00007377  29559    49123    5182e29c4afe5b1e20f92667cc0a36926ca8160b017ba009f5f1cbe521ecf6cd
femaleupperbody   meshes\characters\_male\femaleupperbody.nif 397939980   0x00017575  95605   151391    fb0f331247bfa67bf9996044b7f0c807b69ff1665e8cd5f94cffbe0416bedf13
femalelowerbody   meshes\characters\_male\femalelowerbody.nif 397895382   0x0000ae36  44598    76848    1a0eddd5f3d9aec4deadd4e8c72131ba23754ac0bf1d67ede79533213d0fcb56
femalehand        meshes\characters\_male\femalehand.nif     397795127   0x0001879f 100255   188651    b2ce46e1ccfdbfa0b80c27ebc11fc7fa13c83e1ca8579f4032a8d6af2d90943a
femalefoot        meshes\characters\_male\femalefoot.nif     397767042   0x00006db5  28085    49061    4dd588fb290aa7d1c83f330ee5255738e6c5b6f6c8cfbaddea161baed2f63151
khajiittail       meshes\characters\khajiit\khajiittail.nif   382673335   0x00002a4e  10830    17828    e49aa6fabb2c52bb8a5185dd83630581d3d5a7f48a331eb77a5b0207c0e0c05f
argonian_tail     meshes\characters\argonian\tail.nif          338562882   0x00002c24  11300    17823    27eb77de8c01ea49d8fd9f9054dc89a18cb25595a5e471ba25496366ec392702
```

- 全ファイル `Gamebryo File Format, Version 20.0.0.4`（ver `0x14000004`）、`bsver=11`。
- ブロック範囲は `/tmp/opencode/v940_nifprobe/target/release/v940dump`（`nif-core` walker のコピー）で取得し、`python3 /tmp/opencode/v940_parse.py` が対象ブロック（NiNode / NiTriShape / NiTriShapeData / NiSkinInstance / NiSkinData / NiSkinPartition）を再パースして全ブロックで消費位置 == walker の block end を確認（WARN 0 件）[確定(命令)]。

### 1. クラスブロックの配置と型/サイズ/リンク（実測）

#### 1.1 KhajiitTail.NIF（`v940_khajiittail.nif`, body_len=17828, 19 blocks）

[確定(命令)]（`/tmp/opencode/v940_parse_out.txt` と `v940_parse.py` 実測）。

```text
abs range          size   block  type               内容 / link
328..460             132   [0]   NiNode             'Scene Root' children=[1, 10, 11, 12, 13, 14, 15, 16, 17, 18]
460..559              99   [1]   NiTriShape         name='Tail', data_ref=6, skin_ref=7
559..4089           3530   [2]   NiBinaryExtraData
4089..4137            48   [3]   NiTexturingProperty
4137..4215            78   [4]   NiSourceTexture
4215..4287            72   [5]   NiMaterialProperty
4287..10813         6526   [6]   NiTriShapeData    num_vertices=145, num_triangles=248
10813..10865          52   [7]   NiSkinInstance    data_index=8, partition_index=9, skeleton_root=0, num_bones=9
10865..13112        2247   [8]   NiSkinData        root_skin_transform, num_bones=9, has_vertex_weights=1
13112..16974        3862   [9]   NiSkinPartition   num_partitions=1 (entry nv=145, nt=315, nb=9, ns=1, nwpv=4)
16974..17820          94 x9 [10..18] NiNode         'Bip01 Pelvis','Bip01 Tail01'..'Bip01 Tail08'（全て Scene Root の子、子なし）
```

#### 1.2 UpperBody.NIF（`v940_upperbody.nif`, body_len=103031, 34 blocks）のスキン 2 系統

[確定(命令)]（`/tmp/opencode/v940_dump_all.txt` / `v940_parse_out.txt`）。

```text
shape          NiTriShape              NiTriShapeData              NiSkinInstance            NiSkinData                NiSkinPartition
'Arms'         [1]  528..627    99     [6]  10723..29367 18644     [7] 29367..29435    68    [8] 29435..35418   5983  [9] 35418..46670    11252
'UpperBody'    [23] 47948..48052 104    [25] 59502..80832 21330    [26] 80832..80896   64    [27] 80896..89371  8475  [28] 89371..102557  13186
```
- 体部ノード [10..22] と [29..33] は全て root `[0] 'Scene Root'`（children=[1,23,10..22,29..33]）の直下 NiNode。`Arms` は 13 ボーン、`UpperBody` は 12 ボーン [確定(命令)]。

#### 1.3 Hand.NIF（`v940_hand.nif`, 46 blocks）は 1 shape / 2 partitions

[確定(命令)]。
- `[1] NiTriShape 'Hand'`（data_ref=6, skin_ref=7）、`[6] NiTriShapeData` num_vertices=1646, num_triangles=2746、`[7] NiSkinInstance` 114022..114182 (160 B, 36 bones)、`[8] NiSkinData` 114182..134123 (19941 B, 36 bones)、`[9] NiSkinPartition` 134123..179099 (44976 B, num_partitions=2)。
- partition[0] entry_off=134127 (nv=823, nt=2162, nb=18, ns=1, nwpv=4, palette=`[18..35]`)、partition[1] entry_off=156613 (nv=823, nt=2162, nb=18, ns=1, nwpv=4, palette=`[0..17]`)。`femalehand.nif` も同様に 1 shape / 2 partitions（nv=1708, palettes 18..35 / 0..17, nv=854 each）[確定(命令)]。

### 2. 各ブロックのフィールド型・サイズ・オフセット（20.0.0.4 実測）

#### 2.1 NiSkinInstance（52 B @ 10813..10865 in KhajiitTail.NIF）

[確定(命令)]。ファイルは NiObject の派生で vtable/ヘッダなし、先頭から下記の順。

```text
rel_off  size  type             field                    KhajiitTail abs / value
0x00     4     Ref (u32)        Data                     abs 10813 = 8 (NiSkinData block)
0x04     4     Ref (u32)        Skin Partition           abs 10817 = 9 (NiSkinPartition block; since 10.1.0.101)
0x08     4     Ptr (u32)        Skeleton Root            abs 10821 = 0 (NiNode 'Scene Root')
0x0c     4     u32              Num Bones                abs 10825 = 9
0x10     4*N   Ptr[Num Bones]   Bones                    abs 10829..10865 = [10,11,12,13,14,15,16,17,18]（同 NIF の NiNode block index）
```

- `UpperBody` shape [23] の例: `Si[26]` 80832..80896（64 B）、data=27, partition=28, root=0, num_bones=12, `bones_off=80848`、Bones=`[29,10,14,15,30,31,16,20,21,32,33,22]` [確定(命令)]。
- `Hand` の例: `Si[7]` 114022..114182（160 B）、num_bones=36、`bones_off=114038`、Bones=`[10..45]` [確定(命令)]。

#### 2.2 NiSkinData（2247 B @ 10865..13112 in KhajiitTail.NIF）

[確定(命令)]。

```text
rel_off  size     type                    field
0x00     52       NiTransform             Skin Transform（root skin transform）: rotation f32[3][3] 36 B + translation f32[3] 12 B + scale f32 4 B
0x34     4        u32                     Num Bones（KhajiitTail abs 10917 = 9）
0x38     1        bool (u8)               Has Vertex Weights（abs 10921 = 1）
0x39     var      BoneData[Num Bones]     各エントリ:
  +0x00  52       NiTransform             Skin Transform（rotation 36 + translation 12 + scale 4）
  +0x34  16       NiBound                 Bounding Sphere: center f32[3] + radius f32（絶対 10974..10990）
  +0x44  2        u16                     Num Vertices（絶対 10990 = 9）
  +0x46  6*N      BoneVertData[NumVertices]  各 { u16 Vertex Index; f32 Weight } = 6 B（10992..11046）
```

- KhajiitTail の BoneData 先頭オフセット: `[10922, 11046, 11254, 11540, 11874, 12154, 12386, 12612, 12838]`、num_vertices=`[9, 23, 36, 44, 35, 27, 26, 26, 34]`、末尾は 13112 で block end と一致 [確定(命令)]。
- `UpperBody` [27]: bone entry offsets `[80953, 81695, 82365, 82459, 82865, 83523, 83731, 84401, 84489, 84895, 85535, 86751]`、num_vertices=`[112, 100, 4, 56, 98, 23, 100, 3, 56, 95, 191, 425]`、末尾 89371 = block end [確定(命令)]。
- `BoneData[i]` の i は `NiSkinInstance.Bones[i]` と 1 対 1 の並列 [確定(命令)]。

#### 2.3 NiSkinPartition（3862 B @ 13112..16974 in KhajiitTail.NIF）

[確定(命令)]。

```text
rel_off      size        type                    field
0x00         4           u32                     Num Partitions（abs 13112 = 1）
0x04         var         SkinPartition[NumPartitions]  各エントリ（KhajiitTail entry_off=13116）:
  +0x00      2           u16                     Num Vertices（13116 = 145）
  +0x02      2           u16                     Num Triangles（13118 = 315）
  +0x04      2           u16                     Num Bones（13120 = 9）
  +0x06      2           u16                     Num Strips（13122 = 1）
  +0x08      2           u16                     Num Weights Per Vertex（13124 = 4）
  +0x0a      2*NumBones  u16[NumBones]           Bones（palette; index into NiSkinData bone index; 13126..13144 = [0..8]）
  next       1           u8 (bool)               Has Vertex Map（13144 = 1）
             2*N         u16[NumVertices]        Vertex Map（13145..13435: 145 値、0..144 の置換）
  next       1           u8 (bool)               Has Vertex Weights（13435 = 1）
             4*N*nwpv    f32[NumVertices][nwpv]  Vertex Weights（13436..15756: 145*4 f32 = 2320 B）
  next       2*NumStrips u16[NumStrips]          Strip Lengths（15756..15758 = [317]）
  next       1           u8 (bool)               Has Faces（15758 = 1）
             2*total     u16[...]                Strip indices（NumStrips!=0 のとき sum(strip_lengths)=317 個、15759..16393）
                                                  NumStrips==0 のとき 3*NumTriangles 個（triangle list）
  next       1           u8 (bool)               Has Bone Indices（16393 = 1）
             N*nwpv      u8[NumVertices][nwpv]   Bone Indices（16394..16974: 145*4 = 580 B; 値は palette の index）
```

- 末尾 16974 == block end、全 17 partition で全フィールドの消費位置が block end と一致 [確定(命令)]。
- `UpperBody` [28] の absolute offsets: entry_off=89375, bones_off=89385, has_vertex_map_off=89409, vertex_map 89410..90360, has_vertex_weights_off=90360, weights 90361..97961, strip_lengths_off=97961, has_faces_off=97963, faces 97964..100656, has_bone_indices_off=100656, bone_indices 100657..102557 [確定(命令)]。

### 3. ボーン索引の順序（質問 2）

[確定(命令)]（`v940_parsed.json` の `NiSkinInstance.Bones` を同 NIF の NiNode 名に解決し、`v936` の `Skeleton.NIF` / `SkeletonBeast.NIF` の (a) block index 昇順、(b) root からの NiNode children 順 DFS preorder、(c) 名前辞書順 と比較）。

- `NiSkinInstance.Bones[i]` は**同 NIF の block table index**（u32）の明示配列であり、骨格ノードの NiNode 子順（DFS preorder）でも block index 順でも骨格ファイル側の何順でもない。`NiSkinData.BoneData[i]` も同じ i の並列。したがって **vertex weight の bone index i は `Bones[i]` → NiNode（名前）→ 骨格側の同名ノードへ対応**する。
- 具体例（不一致の実測）:

```text
NIF / shape     Bones 名の順序（先頭）                                                      vs Skeleton DFS preorder で同名のみ抽出
upperbody Arms  Bip01 L Clavicle, L Forearm, L ForearmTwist, ... (alphabetical)            先頭は Bip01 Spine2 → 順序不一致（index0 で不一致）
upperbody UpperBody Bip01 Head, L Clavicle, L UpperArm, ... (alphabetical)                 先頭は Bip01 Pelvis → 不一致
lowerbody :0    Bip01 L Calf, L Foot, L Thigh, Pelvis, R Calf, R Thigh (alphabetical)      先頭 Pelvis → 不一致
hand            L Finger0, L Finger1, L Finger01, L Finger2, L Finger02, L Finger3, ...   先頭 L Forearm → 不一致（alphabetical でもない: sorted(names)==False）
khajiittail     Bip01 Pelvis, Bip01 Tail01, Tail02, ..., Tail08                             SkeletonBeast DFS は一致（TailRoot を除く抽出で一致）、Skeleton には Pelvis 以外 8 本が無い
foot/femalefoot L Calf, L Foot, L Toe0, R Calf, R Foot, R Toe0                            たまたま Skeleton DFS / block 順と一致（2 ファイルのみ）
```

- 全 15 スキンのうち、Skeleton（human）DFS preorder に一致したのは `foot` / `femalefoot` の 2 件のみ。`khajiittail` / `argonian_tail` は SkeletonBeast DFS にのみ一致（ human 骨格には Tail 鎖が無い、`human=1/9` は Pelvis のみ、beast=9/9）[確定(命令)]。
- **対応表の所在**: `NiSkinInstance` ブロックの `Bones` 配列（例: KhajiitTail は絶対 `10829..10865`、upperbody shape [23] は絶対 `80848..80896`、hand は絶対 `114038..114182`）。index i の名前解決は同 NIF の `NiNode` block の Name（body NIF 内の bone NiNode は全て Scene Root の直下）。骨格ファイルとの対応は名前一致で行う必要がある（`SkeletonBeast` の Tail 名と Tail NIF の bone 名が一致）。`NiSkinInstance.Bones` の順序はファイルごとに異なり、upperbody/lowerbody/foot/female 系は名前昇順、hand は body NIF の block order（例: `L Finger0, L Finger1, L Finger01, ...`）[確定(命令)]。

### 4. ウェイトの格納形式（質問 3）

[確定(命令)]（`python3 /tmp/opencode/v940_analyze.py`、全 15 スキン / 17 partition の 8,173 頂点行分の partition weight と NiSkinData BoneVertData を実測）。

- **NiSkinData 側**: `BoneVertData { u16 vertex_index; f32 weight }` = 6 B/項目、bone ごとの疎リスト（`BoneData[i].NumVertices` 個）。値は IEEE-754 little-endian f32、範囲は全スキンで最小非ゼロ `0.05000000`（実際の f32 は例 `0.05000000074505806`）〜最大 `1.00000000`、整数への量子化は無い。非ゼロ weight の分布は頂点ごとに 1〜4 本（`nz_per_vertex_dist` は全スキンで最大 4、5 本以上 0）。
- **NiSkinPartition 側**: 頂点ごとに `NumWeightsPerVertex` 個（全 17 partition で 4）の f32 重み配列と、対応する u8 bone index 配列（4 スロット）。`Bones` palette の index に写像され、さらに `palette[bi]` が NiSkinData の bone index（0..NumBones-1）になる。全 partition で `NumWeightsPerVertex=4`、`NumStrips=1`、`HasVertexMap/Weights/Faces/BoneIndices` は全て 1。
- **正規化**: partition の各頂点行の重み和は 8,173 行すべてで `1.0` に対し最大誤差 `5.960464477539063e-08`（f32 丸め）、min `0.999999940`、max `1.000000037`。NiSkinData 側も頂点和は 1.0（同じ頂点集合）、partition の重みは NiSkinData の同 vertex/bone と比較して最大差 `0`〜`5.9604645e-08`（全 bone-set mismatches = 0）[確定(命令)]。
- **量子化の有無**: 非ゼロ 16,170 weight サンプルに対する整数グリッド残差（`x*denom - round(x*denom)` の最大値）: denom 255 → 0.500000、65535 → 0.500000、4096 → 0.499512、10000 → 0.499999、1,000,000 → 0.499760。平均残差は ~0.25 で一様（量子化なら残差 ~0）。**量子化なし、f32 そのまま** [確定(命令)(negative)]。
- **0 の意味**: 重み `0.0` は「そのスロットは無効（各頂点の影響ボーンは最大 4、非ゼロは 1〜4 本）」を表すパディング。全 17 partition で `weight==0.0` のスロットの bone index は必ず `0`（`zero-w with nonzero bi = 0`、`min nonzero weight = 0.0500`）。頂点に非ゼロ重みが 0 本の行は 0 件 [確定(命令)]。`boneIndices` が無い場合の EXE 側読み手（0x74A4B7 の分岐）は `palette[k]` を直接使うが、今回の全 partition は `Has Bone Indices=1`。
- **1 頂点あたり最大本数**: ファイル上の `NumWeightsPerVertex=4`。実際の非ゼロ本数分布（全 17 partition 合計）は 1本/2本/3本/4本が混在し 4 本超 0。`VertexMap` は partition local vertex → shape data の元頂点番号への写像（単一 partition では 0..nv-1 の置換、hand 2 partitions では 0..822 と 823..1645、femalehand では 0..853 と 854..1707 の互いに素な置換）[確定(命令)]。
- **手動例（KhajiitTail）**: partition nv=145, nz 分布 `{1:36, 2:103, 3:6, 4:0}`、非ゼロ weight 260 本。shape data 248 三角形 = partition strip から非縮退抽出した 248 三角形と集合一致（`equal_shape_tri_set=True`）。

### 5. NiSkinPartition の分割の意味と EXE の読み手/実行時消費（質問 4）

#### 5.1 分割の意味（データ実測）

[確定(命令)]。
- 全 17 partition で `NumStrips=1`。`NumTriangles` はファイルに明示値があり、`NumStrips=1` のとき `Strip Length - 2` に一致する（KhajiitTail: strip_len 317 → nt 315、non-degenerate 248 == NiTriShapeData 248）。`UpperBody[23]`: strip_len 1346 → nt 1344、non-degenerate 846 == shape data 846。`Arms`: 1093 → 1091、non-degenerate 714 == shape data 714。`hand` 各 partition: 2164 → 2162、non-degenerate 1373。`hand` 2 partition の非縮退三角形集合は重複 0、和集合 == shape data 2746 三角形 [確定(命令)]。
- つまり `NumTriangles`（ファイル値）は strip の暗黙三角形数（連結用の縮退三角形を含む）であり、実メッシュの一意三角形数は `NiTriShapeData.Num Triangles` と一致する。
- 分割は「骨 palette を制限した submesh」: 単一 shape を 1〜複数の partition に分ける。今回の体部 10 ファイルでは、8 ファイルが 1 partition、`hand.nif` / `femalehand.nif` が 2 partitions（左右の手で palette 0..17 / 18..35、頂点範囲も 0..822 / 823..1645 と完全に分離）。`vertex_map` は partition 内のローカル頂点配列 → 元の `NiTriShapeData` 頂点番号。重み・bone index・index buffer は partition ごとに独立して持つ。
- EXE のフォールバック生成（`0x74A2D0`）は partition が無い場合 `NiSkinData` から `0x72ED50` で partition を作り、`maxBonesPerVertex=4`、`maxBonesPerPartition=max(4, NiSkinData.NumBones)` を渡している（0x74A30F..0x74A349）[確定(命令)]。

#### 5.2 EXE の読み手 VA（NIF ロード）

[確定(命令)]（objdump `objdump_text.txt` の VA 命令実測。s69 の allocator 表とも一致）。
- クラス登録/allocator: `NiSkinData` `0x72F210`（size 0x48, vtable `0xA80424`）、`NiSkinInstance` `0x72BD10`（size 0x2c, vtable `0xA684CC`）、`NiSkinPartition` `0x72CAA0`（size 0x10, vtable `0xA80384`）、`NiSkinPartition::Partition` ctor `0x72C420`（size 0x2c, vtable `0xA80378`）。
- 登録呼び出し: `0x731073 push 0x72f210` / `0x731082 push 0x72bd10` / `0x731091 push 0x72caa0`。
- `NiSkinInstance` フィールドローダ **`0x72BDB0`**（vtable +0x20）: `0x72BE01 cmp DWORD PTR [ebp+0xd8],0xa010065`、`0x72BE0D..0x72BE18` で 10.1.0.101 以降は Skin Partition Ref (=+0x0c) を `0x7124A0`+`0x75FA90` でリンク、`0x72BDB0..0x72BE01` で Data Ref (=+0x08) を `0x7124A0` で読込（旧版の +0x0c は後述 `0x72BE70` 側で Data の partition から補完）、`0x72BE1D..0x72BE26` Skeleton Root (=+0x10)、`0x72BE29..0x72BE64` Num Bones (`0x7124D0`) と Bones ポインタ配列 (=+0x14) を alloc/fill。
- `NiSkinData` フィールドローダ **`0x72F420`**（vtable +0x1c）: `0x72F46E..0x72F472 [ebx+0xc]` に Skin Transform を `0x718B70` でロード、`0x72F47D..0x72F496` Num Bones (=+0x40)、`0x72F498..0x72F4D8` BoneData 配列 (+0x44, stride 0x4c, alloc 0x4c*N, ctor `0x72EF90`)、`0x72F4DF..0x72F536` Has Vertex Weights (version >= 0x0401000d), `0x72F7D5..` 各 BoneData: `0x718BB0` (+0x00 Skin Transform), `0x716EE0` (+0x34 Bounding Sphere), `0x72F7F0..` u16 Num Vertices (+0x48), weights 配列 (+0x44 ptr, 8 B/entry)。
- `NiSkinData` 旧版 Skin Partition Ref ローダ **`0x72F290`**（vtable +0x20）: version `0x04000001 <= v < 0x0A010065` のときだけ `0x7124A0`→`0x75FA90` で +0x08 に Ref を読む。
- `NiSkinPartition` フィールドローダ **`0x72E010`**（vtable +0x1c）: `0x72E043..0x72E062` stream `[edi+0x21c]` vtable+4 で u32 Num Partitions を `[esi+0x8]` に読む、`0x72E064..0x72E0B6` `0x2c*N` 要素配列を alloc (`0x984BCF`, ctor `0x72C420`/dtor `0x72C450`) して `[esi+0xc]` に格納、`0x72E0C6..0x72E0DD` 各要素を **`0x72D860`** で読む。
- `0x72D860`（partition 1 要素の読み手）のファイル→ランタイム対応:
  - 5×u16 → `+0x1c`(NumVertices), `+0x1e`(NumTriangles), `+0x20`(NumBones), `+0x22`(NumStrips), `+0x24`(NumWeightsPerVertex)（`0x72D883..0x72D90A`）。
  - `u16[NumBones]` → `+0x04` pointer（`0x72D90C..0x72D94A`）。
  - HasVertexMap + `u16[NumVertices]` → `+0x0c` pointer（`0x72D94F..0x72D9C9`）。
  - HasVertexWeights + f32[NumVertices*nwpv] → `+0x08` pointer（`0x72D9CC..0x72DA55`）。
  - Strip Lengths → `+0x18` pointer、faces/indices → `+0x14` pointer（`0x72DA58..0x72DB55`）。
  - HasBoneIndices + u8[NumVertices*nwpv] → `+0x10` pointer（`0x72DB58..0x72DBA3`）。
- 別ストリーム（`[stream+0x220]`）用の並行 reader として `0x72E100` / `0x72DBC0` がある（役割は NIF load とは別経路。詳細未確認）[部分確定]。

#### 5.3 EXE の実行時消費（描画/スキニング関数）

[確定(命令)]（命令列の実測）。直接 `NiSkinPartition` の `vertex_map/weights/bone_indices/palette/faces` を読む実行時関数は、本レーンで特定できた範囲では以下。

- **`0x74A390`**（per-vertex CPU skinning 本体、arg: NiSkinInstance*, partition*, ...）:
  - NiSkinInstance +0x08 → NiSkinData (`0x74A39E`)、+0x10 Skeleton Root +0x64 world を `0x718A80` (`0x74A3AC..0x74A3B2`)、NiSkinData +0x0c root skin transform を `0x53D7A0` (`0x74A3C4..0x74A3C7`)、+0x44 bone_data array (`0x74A3E7`)。
  - partition +0x0c の vertex_map から元頂点 index を取得 (`0x74A42D..0x74A434`)、shape data `[+0xb4]` の positions/normals (`+0x1c`/`+0x20`) を読む (`0x74A412..0x74A451`)。
  - ループ回数 = partition +0x24 NumWeightsPerVertex (`0x74A487`, `0x74A66E`)。
  - bone index: partition +0x10 BoneIndices があれば `[vertexIndex*nwpv + k]` (`0x74A4B7..0x74A4C3`)、無ければ palette[k] (`0x74A4D0..0x74A4D3`) → palette `partition+0x04` (`0x74A4C7..0x74A4CA`) → global bone index。
  - bone 行列: `NiSkinInstance+0x14` Bones 配列の node pointer (`0x74A4D7..0x74A4E4`)、node+0x64 world 行列と `boneData + globalBoneIndex*0x4c` の skin transform (`0x74A4E7..0x74A50A`) を合成し、weight は partition +0x08 の float 配列を `vertexIndex*16 + k*4` で読む (`0x74A49D..0x74A4A9`, `0x74A53F..0x74A546`)。
- この `0x74A390` を呼ぶ 3 関数: **`0x74B220`**（`0x74B22E` 呼出）、**`0x74B3C0`**（`0x74B523`/`0x74B53C`/`0x74B555` 呼出）、**`0x74B7A0`**（`0x74B91F`/`0x74B938` 呼出）。いずれも partition array を `idx * 0x2c + [partitionObj+0xc]` で参照し（`0x74B2B4`, `0x74B44D`, `0x74B836`）、`+0x1c` NumVertices、`+0x1e` NumTriangles、`+0x22` NumStrips、`+0x14` faces/indices を読む（`0x74B44D..0x74B52C`）[確定(命令)]。
- これらは **`0x74C770`** から呼ばれる。`0x74C770` は `[esi+0x5c]` 個の配列から `0x9859DD`（MSVC `rand()`: `(state*0x343fd+0x269ec3)>>16 & 0x7fff`）で index を選び、`[edi+0xb8]` が非 NULL なら `0x74C83D`(→`0x74B3C0`) / `0x74C87A`(→`0x74B7A0`) / `0x74C8B7`(→`0x74B220`) へ分岐、スキン無しなら `0x74C85E`→`0x74BCD0` / `0x74C89B`→`0x74AE30` / `0x74C8D8`→`0x74AD30` へ分岐する（`0x74C7F7..0x74C8EA`）。`0x74A390` は 3 頂点分呼ばれ（`0x74B523/53C/555` 等）、ランダム三角形のサンプリング/位置計算に使われる。**rand を使い 1 回の呼び出しで 1 三角形だけ処理するため、これは全メッシュ描画ではなくスキン付きメッシュのランダムサンプル経路（スキン付きパーティクル等）と見られる** [部分確定]。
- スキン付きコンテキストの partition 未生成時は `0x74C81F`→`0x74A2D0` が `NiSkinData` から partition を生成して `+0x8` に `0x75FA90` で保持する（`0x74A2D0..0x74A36F`、`0x72C980` で size 0x10 / vtable `0xA80384` の NiSkinPartition を初期化、`0x72ED50` で構築）[確定(命令)]。

- **GPU キャラクター描画側の NiSkinPartition 消費**（Bones パレット定数/頂点属性の構築）は、今回の objdump 走査では特定の VA を確定できなかった（後述「未確認」）。

### 6. bind pose の決定要素（質問 5）

[確定(命令)]（`v940_parsed.json` の数値計算。行列は NIF の 3x3 rotation を column-vector 用 `v' = R v + t`、合成 `(S∘W)` は W を適用後 S を適用と定義）。

- `NiSkinData` 先頭の **root Skin Transform S**（52 B、offset 0x00）は `NiSkinData` の `+0x0c` にあり、`NiSkinInstance` の `Bones` 配列が指す各 NiNode の bind world 行列 `W_i` と組み合わせて、`BoneData[i]` の 52 B Skin Transform `B_i` を次の関係で決める:

```text
B_i = inverse( S ∘ W_i )          （全 15 スキン・全ボーンで最大残差 3.87e-05 [確定(命令)]）
```

- `W_i` は NIF 内の NiNode 階層（root→children の local transform）から合成した world 行列。体部 NIF の NiNode は Scene Root 直下にフラット配置され、bind world を直接持つ（例: `khajiittail.nif` の `Bip01 Tail01..08` の translation `(0,-8.26,69.41)`…`(0,-50.66,19.42)` は `SkeletonBeast.NIF` の同じノードの world と最大差 9.28e-05、`argonian_tail.nif` は最大差 0.0100、`upperbody.nif` は最大差 0.0632 @ `Bip01 Neck1`・他は <=0.0078 units）[確定(命令)]。
- `S` は体重メッシュの座標系を骨格空間へ写す補正で、ファイルによって非自明:
  - `upperbody/lowerbody/hand/femalehand` は root R=identity, T≈0（例: `upperbody.nif` Arms は T `[2.47e-06, 1.87e-08, 0]`）。
  - `foot.nif` は T=`[-0, -1.1755, -4.9388]`、`femaleupperbody.nif` は T=`[0, 1.187, -112.441]`、`femalelowerbody.nif` は T=`[0,-1.7873,-92.052]`、`femalefoot.nif` は R=`diag(-1,-1,1)` T=`[0,0.0572,-57.162]`。
  - `khajiittail.nif` は R=`[[1,~0,~0],[~0,-0.61582,0.787887],[~0,-0.787887,-0.61582]]`, T=`[-0.000112,-59.986317,36.991108]`。`argonian_tail.nif` は R=identity, T=`[0,7.79595,-70.0423]`。
- `S` を無視すると `B_i` と `inverse(W_i)` の差が最大 112.05（femaleupperbody）、92.05（femalelowerbody）、70.04（tail 2 本）、57.16（femalefoot）になり一致しない。`B_i` の算出に `S` が必須 [確定(命令)]。
- ジオメトリ頂点は `NiTriShapeData` に格納され、bind pose では `v_world = S^-1 * v_mesh` に相当する: 実測で `khajiittail` の頂点 bbox `x[-2.35,2.35] y[-16.55,2.17] z[-3.29,75.69]` を `S^-1` 変換すると `y[-60.55,-5.29] z[13.34,73.78]`、`argonian_tail` は `S^-1` 後 `z[18.0,73.86]` となり、`SkeletonBeast` の Tail01..Tail08 world 位置（z 69.4→19.4, y -8.3→-50.7）と重なる。`upperbody` は S=identity で頂点 bbox がそのまま骨格 world（z 74..113）と一致 [確定(命令)]。
- したがって bind pose は「NiSkinData root Skin Transform (S)」「NiNode bind world (W_i)」「BoneData[i].Skin Transform (B_i)」「NiTriShapeData vertices（mesh-space）」の 4 つで決まり、Bounding Sphere / vertex weights / partition は形を変えずスキニング行列の重み付けに使われる。スキニングは `v' = Sigma_i w_i * W_i(current) ∘ B_i (v)`、bind pose（`W_i(current)=W_i(bind)`）では `W_i ∘ B_i = S^-1` になる [確定(命令)]。

### 7. 全 15 スキンの実測サマリ（ファイル / shape / bones / partition）

[確定(命令)]（`/tmp/opencode/v940_parse_out.txt` と `v940_analyze_out.txt`）。

```text
file              shape          data_nv data_nt  skin_bones  parts  root_T                         root_R_dev  res(isolated S)  shapeノード world vs skeleton
upperbody         Arms           410     714      13          1      [0,0,0]                       0           2.83e-05         18 nodes, max 0.0632
upperbody         UpperBody      475     846      12          1      [0,-0,0]                      0           1.23e-05         (同上)
lowerbody         LowerBody:0    404     704       6          1      [0,0,0]                       0           1.06e-05         8 nodes, max 1.39e-05
lowerbody         LowerBody:1    356     448       5          1      [0,0,0]                       0           1.06e-05         (同上)
hand              Hand          1646    2746      36          2      [0,0,0]                       0           3.87e-05         36 nodes, max 1.04e-05
foot              Foot           440     626       6          1      [0,-1.1755,-4.9388]          0           7.03e-06         6 nodes, max 1.60e-05
femaleupperbody   UpperBody:0    463     770      12          1      [0,1.187,-112.441]            0           2.07e-05         18 nodes, max 0.0632
femaleupperbody   UpperBody:1    409     718       9          1      [0,1.187,-112.441]            0           2.07e-05         (同上)
femaleupperbody   Arms           444     772      13          1      [0,1.187,-112.441]            0           2.57e-05         (同上)
femalelowerbody   LowerBody:0    490     846       8          1      [0,-1.7873,-92.052]           0           9.53e-06         8 nodes, max 1.39e-05
femalelowerbody   LowerBody:1    203     328       4          1      [0,-1.7873,-92.052]           0           9.53e-06         (同上)
femalehand        Hand          1708    2806      36          2      [0,0,0]                       0           2.96e-05         36 nodes, max 8.77e-06
femalefoot        Foot           440     626       6          1      [0,0.0572,-57.162]            2.0         7.37e-06         6 nodes, max 1.60e-05
khajiittail       Tail           145     248       9          1      [-0.0001,-59.9863,36.9911]    1.62        1.21e-05         9 nodes, max 9.28e-05
argonian_tail     Tail           140     248       9          1      [0,7.79595,-70.0423]          0           9.11e-06         9 nodes, max 0.0100
```
- `root_R_dev` は root rotation と identity の最大差、`res` は `B_i` vs `inverse(S∘W_i)` の最大残差。`shapeノード world vs skeleton` は body NIF の NiNode（Scene Root 直下）から合成した world と `Skeleton.NIF`/`SkeletonBeast.NIF` の同名ノード world の最大差。

### 8. 既存実装が NiSkin を読む範囲（read-only 確認）

[確定(命令)]（ソース読み。`app/`・`rust/` は不編集）。
- `rust/crates/nif-core/src/block.rs`: `NiSkinInstance`（`parse_skin_instance`）、`NiSkinData`（`parse_skin_data`/`parse_skin_data_at`、root transform 52 B、BoneData の skin transform + bound + vertex weights）、`NiSkinPartition`（`parse_skin_partition`/`parse_skin_partition_at`、5 u16 header、palette、vertex weights f32、bone indices u8、indices u16）を実装済み。ただし公開 API は**最初の 1 ブロックのみ**（`seek_to_block_of_type`）。`MAX_WEIGHTS_PER_VERTEX=4` で 4 超はエラー、vertex_map はスキップして捨てる、strip_lengths は読むが構造体に保持せず indices のみ保持、strip/リスト区別や `has_bones` 等のフラグは保持しない。`parse_skin_partition_at` の重み格納は `packed_weights` に f32 を先頭 4 個まで、bone indices も先頭 4 個まで。`geometry.rs` は NiTriShape の末尾で Skin Instance ref 4 B をスキップするのみで、skin と頂点の関連付けをしない。
- `app/src/main/cpp/assets/nif_parser.cpp`: `parseNiSkinInstance` / `parseNiSkinData` / `parseNiSkinPartition` が Rust FFI (`nif_parse_skin_instance` 等) に委譲し、`NIFSkinInstance` / `NIFSkinData` / `NIFSkinPartition`（`nif_types.h:305..`）へコピー。やはり最初の 1 ブロックのみ、vertex_map/strip_lengths は保持しない。`NIFSkinPartition::Partition` は `packedWeights`（4 スロット f32 + u8 boneIndices）と `triangles` を持つ。
- `app/src/main/cpp/assets/mesh_loader.cpp:239..250`: 頂点 `MeshVertex` の `boneWeights` / `boneIndices` は常に `boneWeights[0]=1.0, boneIndices[0]=0` に固定され、NIF の partition/skinData を読んでいない。
- `app/src/main/cpp/geometry/skin_partition_packer.cpp`: `NIFSkinData` から partition を再構築する補助はあるが、`vertexIndex` を bone index として使う分岐など実 NIF の bone 索引解決とは未接続（呼び出しはテストのみ）。
- `app/src/main/cpp/animation/skeleton.cpp:31..85`: `buildFromNIF` は `skinData.boneData[i].skinTransform` を local transform として使い、`nodes[i]` を bone 名にしている（`skinInstance.boneNodeIndices` を使っていない）。実 NIF の並びとの不一致は本レーンで未修正（既存コードの読み取り範囲として報告）。

---

## 陰性対照

### NC-1 Khajiit Tail vs Imperial UpperBody（実ファイル名・数値）

[確定(命令)]（抽出ファイルと `v940_analyze_out.txt`、Imperial は RACE に body MODL が無いため共通人体メッシュ `meshes\characters\_male\upperbody.nif` を対象。v936 §3.3 で Imperial body MODL なしを確認）。

```text
項目                          KhajiitTail.NIF (khajiittail.nif)          UpperBody.NIF (upperbody.nif, Imperial 用共通)
BSA offset / size_field       382673335 / 0x00002a4e                     403563570 / 0x00010ede
body_len                      17828                                     103031
shapes (NiTriShape)           1 ('Tail')                                2 ('Arms', 'UpperBody')
NiSkinInstance 数             1 ([7], 52 B)                             2 ([7] 68 B, [26] 64 B)
NiSkinData 数                 1 ([8], 2247 B)                           2 ([8] 5983 B, [27] 8475 B)
NiSkinPartition 数            1 ([9], 3862 B, partitions=1)             2 ([9] 11252 B, [28] 13186 B; 各 partitions=1)
bones (NiSkinInstance)        9 ('Bip01 Pelvis' + Tail01..08)           13 (Arms) / 12 (UpperBody); 合計別々
Skeleton 照合                 SkeletonBeast 9/9、Skeleton 1/9           両 Skeleton 13/13・12/12
shape vertices                145                                       410 (Arms) / 475 (UpperBody)
shape triangles               248                                       714 / 846
partition: nv / nt / nb / ns  145 / 315 / 9 / 1                         410 / 1091 / 13 / 1（Arms）、475 / 1344 / 12 / 1（UpperBody）
strip length / nondeg tris    317 / 248 (== shape data 248)             1093 / 714 == shape data、1346 / 846 == shape data
weights per vertex (nwpv)     4                                         4 / 4
nonzero weights total         260                                       836 (Arms) / 1263 (UpperBody)
nonzero per vertex dist       {1:36, 2:103, 3:6, 4:0}                   Arms {1:78,2:240,3:90,4:2}, UpperBody {1:52,2:157,3:167,4:99}
max nonzero influences        3                                         4 / 4
root skin transform S         R=[[1,~0,~0],[~0,-0.61582,0.787887],[~0,-0.787887,-0.61582]] T=[-0.000112,-59.9863,36.9911]   R=I, T≈[2.47e-06,1.87e-08,0]
vertex_map                    145 (0..144 の置換)                       410 / 475（各 0..nv-1 の置換）
bone palette                  [0..8]                                    [0..12] / [0..11]
```

- 差分の要点: Tail は 9 ボーン・145 頂点・1 partition・最大 3 本/頂点・非自明な root S（回転 + 並進）、UpperBody は人体骨格の 2 サブメッシュ（12/13 ボーン、合計 885 頂点）・2 partitions・最大 4 本/頂点・S≈identity。Tail のボーン名は `SkeletonBeast.NIF` の尾鎖に 9/9 一致するが `Skeleton.NIF` には Pelvis 以外存在しない [確定(命令)]。

### NC-2 スキンを持たない体部メッシュの有無

[確定(命令)]（base `Oblivion - Meshes.bsa` の `meshes\characters\` 配下 118 NIF、および SI `DLCShiveringIsles - Meshes.bsa` の 4 NIF のヘッダ block type 表を読み、`NiSkinInstance` の有無を走査）。
- 体部メッシュの範囲を「`_male` の 8 体部メッシュ（upperbody/lowerbody/hand/foot の male/female）+ RACE body の Tail 2 ファイル（`khajiit\khajiittail.nif`, `argonian\tail.nif`）」と定義すると、**全 10 件すべてが `NiSkinInstance` / `NiSkinData` / `NiSkinPartition` を持つ（スキン無し 0 件）**。
- `_male` の体部 8 ファイルは全て `NiSkinInstance` 1〜2 個、Tail 2 ファイルは各 1 個。`khajiittail.nif` も `NiSkinInstance`/`Data`/`Partition` あり（検証済み）。
- 参考: `meshes\characters\` 配下で `NiSkinInstance` を持たない 102 ファイルは、skeleton 2（`_male\skeleton.nif`, `_male\skeletonbeast.nif`）、head 顔パーツ（teeth/mouth/tongue/ears/eye 等）、hair 約 90、`racetextures*.nif` 5、`_1stperson\skeleton.nif`。SI の 4 NIF は全て `NiSkinInstance` なし（`_male\skeleton.nif`, `_male\skeletonbeast.nif`, `_male\skeletonsesheogorath.nif`, `sheogorath\beard.nif`）。これらは体部メッシュ定義外。
- したがって「スキンを持たない体部メッシュ」は **0 件**（体部 10 ファイル中 10 ファイルがスキン持ち）。ただし `NiSkinInstance` の Bones が Skeleton に無い Tail 系（human Skeleton との照合）は別問題で、Tail は SkeletonBeast 前提 [確定(命令)]。

---

## 判定

- 条件1（NiSkinInstance/Data/Partition の構造・フィールド・実測オフセット・型/サイズ/リンク）: **PASS**。KhajiitTail/NIF、UpperBody の実ブロック範囲と全フィールド offset/size、相互リンク (`data_index=8`, `partition_index=9`, `bones=[10..18]` 等)、walker の block end 一致 0 WARN を提示。
- 条件2（ボーン索引の並びと骨格照合）: **FAIL（停止条件該当）**。`NiSkinInstance.Bones` は同 NIF の block index 明示配列であり、Skeleton の NiNode 子順（DFS preorder）ではない（upperbody/lowerbody/hand 等で不一致、foot 2 件のみ偶然一致）。対応表の所在（`NiSkinInstance.Bones` 配列 offset と `NiSkinData.BoneData[i]` 並列、名前は同 NIF の NiNode Name、Skeleton は名前一致）を明記した。
- 条件3（ウェイト形式・正規化・最大本数・0 の意味）: **PASS**。f32 LE（量子化なし）、NiSkinData は 6 B の `{u16 vertex_index, f32 weight}`、partition は 4 本固定スロットの f32 + u8 palette index、和 1.0（最大誤差 5.96e-8）、非ゼロ最大 4 本、0 はパディング（bone index 0 固定）、partition と NiSkinData の重み一致を実測。
- 条件4（NiSkinPartition の分裂の意味と EXE 読み手/実行時消費 VA）: **PASS**。partition は bone palette 制限付き submesh（hand のみ 2 分割、他は 1）、strip 1 本で `NumTriangles=strip_len-2`（非縮退は shape data と一致）、`vertex_map` はローカル→元頂点。読み手 VA `0x72E010`→`0x72D860`、`NiSkinInstance` `0x72BDB0`、`NiSkinData` `0x72F420`/`0x72F290`、allocator `0x72BD10`/`0x72F210`/`0x72CAA0`/`0x72C420`、実行時 skinning 消費 `0x74A390` と呼出元 `0x74B220`/`0x74B3C0`/`0x74B7A0`/`0x74C770`、フォールバック構築 `0x74A2D0`→`0x72ED50` を VA 付きで記載。
- 条件5（bind pose の決定要素）: **PASS**。`NiSkinData` root Skin Transform S（offset 0x00, 52 B）+ 骨格/同梱 NiNode world W_i から `BoneData[i].Skin Transform B_i = inverse(S∘W_i)`（全 15 スキン最大残差 3.87e-5）、`v_world = S^-1 v_mesh` を bbox/座標で実測、S 無視時の不一致（最大 112.05）も提示。
- 陰性対照: **PASS**。Tail vs UpperBody の比較表（9 vs 12/13 bones、145 vs 885 頂点、1 vs 2 partitions、最大 3 vs 4 weights/vertex、root S の差、SkeletonBeast/Skeleton 照合差）と、体部メッシュ 10/10 スキンあり（スキン無し 0 件）を提示。
- 停止条件: **該当（停止）**。ボーン索引が Skeleton の NiNode 子順ではなく明示配列 `NiSkinInstance.Bones` であるため、対応表の所在を書いてここで停止する（条件2）。ウェイト量子化には該当しない（f32 非量子化）。

---

## 未確認

- **GPU キャラクター描画経路の `NiSkinPartition` 消費関数**: 本レーンで特定した実行時消費は `0x74A390`（CPU スキニング頂点計算）と、`rand()` でメッシュ/三角形を選ぶ `0x74C770`→`0x74B220/B3C0/B7A0` 経路（スキン付きメッシュのサンプリング、スキン付きパーティクル等と推定 [推測]）。通常のキャラクター全メッシュ描画が GPU シェーダ `Bones` パレット/頂点属性をどの VA で構築するか（`SkinModelViewProj`/`Bones` 定数、NiGeometry 側の skin ポインタ経路）は確定できていない [未確認]。
- `0x72E100` / `0x72DBC0`（stream `+0x220` 経路）および `0x72F750`（同経路の NiSkinData 版）の実行時用途（別ストリームでのロード/複製/セーブのどれか）は未確定 [部分確定]。
- `NiSkinPartition::Partition` の `+0x26` / `+0x28` の実行時フィールドの意味（ctor `0x72C420` が +0x28 を 0 初期化、loader `0x72D860` では未設定）は未追跡 [未確認]。
- `NiSkinInstance` ランタイムの `+0x18`〜`+0x28` フィールド（allocator が `+0x18=-1` その他 0 初期化）の役割は本レーンでは未追跡 [未確認]。
- `NiTriShapeData` と partition の `vertex_map` を使って EXE が実際に GPU 頂点バッファを構築する関数の有無（NIF ロード後キャッシュ構築か描画時か）は未確認。
- 既存 Rust/C++ 実装の正確性（`Skeleton::buildFromNIF` が `skinInstance.boneNodeIndices` ではなく配列 index i を使っている点、`mesh_loader.cpp` が bone weight を固定 1@0 にしている点）は本レーンの対象外（read-only 観察のみ、修正なし）。

---

## 次

- **停止条件（ボーン索引が NiNode 子順でない）に該当したため、本レーンはここで停止し、先へ進まない。** 実装・修正・派生調査は行わない。
- 人間の裁定が必要な点: `NiSkinInstance.Bones` の明示配列と `NiSkinData.BoneData` の並列 index を前提に、既存 Rust/C++ 側の bone 索引解決（`skinInstance.boneNodeIndices[i]` → NiNode 名 → Skeleton 名一致）へどう対応するか。および GPU 描画経路の調査を別チケットで続けるか。

---

## 停止条件の該当

- **該当（停止）**: ボーン索引は骨格 NiNode 子順ではなく、`NiSkinInstance.Bones` の明示配列（同 NIF の NiNode block index 列；例 KhajiitTail `10829..10865`、UpperBody shape[23] `80848..80896`、Hand `114038..114182`）である。対応表の所在を本レポート §3 と §2.1 に明記したため停止する。
- ウェイト量子化: **該当しない**（f32 LE、非量子化。§4 の残差実測）。
