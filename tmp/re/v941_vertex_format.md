id: v941
title: v941 — Meshes BSA 体部・頭部メッシュの `NiTriShapeData` / `NiTriStripsData` 頂点フォーマット（Lane AH）
claim: [確定(命令)]（/tmp/opencode/v941_extract.py、/tmp/opencode/v941_scan_all2.txt、/tmp/opencode/v941_nifprobe/target/release/v941scan）。
status: confirmed
kind: 確定
targets: 0x0001, 0x732F80, 0x766880, 0x0000, 0x1000, 0x738110, 0x776880, 0x1001, 0x728280, 0x776DD0, 0x7774C0, 0x852470
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-16
split: none
claims:
  - {target: 0x787, status: hypothesis, text: "- `Oblivion - Meshes.bsa`（arch_flags `0x787` = 全エントリ zlib 圧縮）の全エントリ 20,182 件のうち `.nif` は **8,032 本**、全 8,032 本を展開し `nif-core` walker で走査した（PARSEERR/WALKERR/PANIC/BOUNDS **0 件**、`FILE` 8,032 行、GEOM 35,916 行）。"}
  - {target: 0x14000004, status: hypothesis, text: "- バージョン分布（8,032 本）: `0x14000004` (20.0.0.4) 7,282、`0x14000005` (20.0.0.5) 100、`0x0A020000` 490、`0x0A01006A` 82、`0x0A000100` 41、`0x0A000102` 23、`0x0A010065` 8、`0x04000002` 4、`0x04020100` 1、`0x0303000D` 1。**詳細パースは 20.0.0.4/5 の 7,382 本（GEOM 33,776 個）**、旧版 650 本はレイアウト差のため `nif-core` GEOM 概数のみ。"}
  - {target: 00729450, status: hypothesis, text: "[確定(命令)]（`nif.xml` と実データ、exe loader `FUN_00729450` (0x729450) / `FUN_00732E70` (0x732E70) の読み順に一致）。"}
  - {target: 0x0A010072, status: hypothesis, text: "1  Group ID                u32 / 4                version >= 10.1.0.114 (0x0A010072); 20.x は常に 0"}
  - {target: 0x1000, status: hypothesis, text: "7  Data Flags              u16 / 2                下位 6 bit = UV セット数 (0..63); bit12 (0x1000) = 接線/従法線あり（Has Normals と併用）"}
  - {target: 0xf000, status: hypothesis, text: "9  Normals[N(*F)]          Vector3 f32x3 LE / 12*N*F  Has Normals != 0。F=3 if (Data Flags & 0xf000)!=0 else 1（Normals+Tangents+Bitangents を連続。実データは bit12 のみ 0x1001）"}
  - {target: 0x709430, status: hypothesis, text: "10 Bounding Sphere         f32x3 + f32 / 16       center + radius（exe 0x709430 が center 12 B、0x716EA0 が radius 4 B を読む）"}
  - {target: 0x3f, status: hypothesis, text: "13 UV Sets[S][N]           TexCoord f32x2 LE / 8*S*N  S = Data Flags & 0x3f（セットごとに N 個連続）"}
  - {target: 0x0000, status: hypothesis, text: "14 Consistency Flags       u16 / 2                0x0000 / 0x4000 / 0x8000 を実測（下位 12 bit は実行時 dirty 用）"}
  - {target: 0xFFFFFFFF, status: hypothesis, text: "15 Additional Data         Ref u32 / 4            version >= 20.0.0.4; 実データ全件 0xFFFFFFFF（参照なし）"}
  - {target: 00000000, status: hypothesis, text: "4287..4291    4  Group ID               00000000"}
  - {target: 0x0001, status: hypothesis, text: "6036..6038    2  Data Flags             0100 (0x0001 -> UV set 1)"}
  - {target: 0x4000, status: hypothesis, text: "8956..8958    2  Consistency Flags      0040 (0x4000)"}
  - {target: ffffffff, status: hypothesis, text: "8958..8962    4  Additional Data        ffffffff"}
  - {target: e8020000, status: hypothesis, text: "8964..8968    4  Num Triangle Points    e8020000 (744)"}
  - {target: 00000000, status: hypothesis, text: "18940..18944   4  Group ID               00000000"}
  - {target: 0x0001, status: hypothesis, text: "25873..25875   2  Data Flags             0100 (0x0001)"}
  - {target: b5b4b43e, status: hypothesis, text: "32817..42049 9232 Vertex Colors           577*16 B; color0 hex b5b4b43e x3 + 0000803f = (0.3529412, 0.3529412, 0.3529412, 1.0)"}
  - {target: ffffffff, status: hypothesis, text: "46667..46671   4  Additional Data        ffffffff"}
  - {target: 0x0240, status: hypothesis, text: "- 属性欠落（UV）の実例: `middlechair01.nif` blk4（`NiTriStripsData`, abs 668..3952, nv=120, nt=179, ns=1, len=181）は `Data Flags=0x0240`（下位 6 bit=0 → **UV 0 セット**）、Has Normals=1（2120..3560, 1440 B）、Has Vertex Colors=0、Consistency 0x4000。この blk4 は shape から参照されず `bhkNiTriStripsShape` の衝突用データ（`strips_refs=[4]`）[確定(命令)]。"}
  - {target: 0x1000, status: hypothesis, text: "接線/従法線      Vector3 f32 x3 x2 LE       24 B          描画 shape 102 個が DataFlags bit12 (0x1000) を保持"}
  - {target: 0x00, status: hypothesis, text: "- **圧縮なし**: 描画 shape 33,776/33,776（および全 modern data 40,328/40,328）で `Compress Flags = 0x00`。`Keep Flags=0x33` が 69 shape にあるが形式は非圧縮のまま。浮動小数の量子化・独自圧縮・整数パックは 0 件。BSA の zlib はファイル外殻のみ。**停止条件「独自圧縮」非該当** [確定(命令)]。"}
  - {target: 0x1000, status: hypothesis, text: "- **接線/従法線**: `Data Flags & 0x1000` を持つ描画 shape は 102 個（`0x1001`、うち Has Normals=1 は 2 shape のみ: `meshes\\creatures\\xivilai\\xivilai.nif` blk8 nv=5194、`meshes\\creatures\\lich\\lich.nif` blk9 nv=4619）。この 2 件は normals の直後 12*nv B の Tangents + 12*nv B の Bitangents が実在（xivilai blk8: normals_off=188273、normals 終端 250601、+124,656 B → bound_off=375257 と一致 [確定(命令)]）。残り 100 shape は landscape LOD の `NiTriStripsData` で Has Normals=0 → 接線配列は存在しない（DataFlags bit12 単独では入らない。exe/nif.xml も Has Normals 内で判定）[確定(命令)]。現行 `nif-core/geometry.rs` の同判定はコード上一致するが、コメント「The 20.x meshes this port ships carry none」はコーパス実測（102 shape が bit 保持、2 shape に実配列）と不一致 [確定(命令)]。"}
  - {target: 00732F80, status: hypothesis, text: "- exe の strip 走査 `FUN_00732F80` (0x732F80, `NiTriStripsData` vtable +0x54、法線再計算処理) とアクセサ `FUN_00719D40` (0x719D40):"}
  - {target: 0x732F80, status: hypothesis, text: "- 3 頂点のうちいずれか 2 つが同 index の**縮退三角形は除外**（`0x732F80` は比較 3 回で縮退をスキップし面法線加算しない）。`FUN_00719D40` も同じ交互順で 3 頂点を返す。"}
  - {target: 00729450, status: hypothesis, text: "- ローダ `FUN_00729450` (0x729450) は欠落属性について配列を確保しない:"}
  - {target: 00729450, status: hypothesis, text: "- `Has Vertices=0` → vertices ポインタ未設定。`Has Normals=0` → normals ポインタ未設定（`FUN_00729450` 内に既定法線・再計算呼出なし）。`Has Vertex Colors=0` → colors ポインタ未設定。`Data Flags & 0x3f == 0` → UV ポインタ未設定（`0x729...` の UV alloc/read は uv_sets !=0 の分岐のみ）。"}
  - {target: 0x716EA0, status: hypothesis, text: "- `Bounding Sphere` は `0x716EA0` + `0x709430` で 16 B 読む。"}
  - {target: 00728280, status: hypothesis, text: "- `FUN_00728280` (0x728280) は `+0x20`（Normals ポインタ）が NULL なら `nv * (1 or 3 if DataFlags&0xf000) * 12` B を alloc し、引数 !=0 なら memset 0。`FUN_007282F0` (0x7282F0) は UV ポインタが NULL またはセット index が `Data Flags & 0x3f` 以上なら 0 を返す（ゼロ UV を返すのでなく NULL）。"}
  - {target: 0x54, status: hypothesis, text: "- `NiTriShapeData` vtable +0x54 = `FUN_00738110` (0x738110)、`NiTriStripsData` vtable +0x54 = `FUN_00732F80` (0x732F80) は面法線を累積して頂点法線を再計算し、`+0x2e` の dirty ビット 2 を立てる。先頭で `FUN_00728280(1)` を呼ぶため欠落法線なら確保＋ゼロクリアされる。ただし**ローダ `FUN_00729450` からの直接呼出はなく**、描画経路からの呼出も本レーンでは特定できなかった（`[部分確定]`）。"}
  - {target: 00766880, status: hypothesis, text: "- 描画 `FUN_00766880` (0x766880):"}
  - {target: 0x1c, status: hypothesis, text: "- geometry data の `+0x1c` (Vertices), `+0x20` (Normals), `+0x24` (Colors), `+0x28` (UV), `+0x2c` (DataFlags) を読み、UV が NULL なら FVF `0x2`/stride `0xC`、あれば FVF `0x102`/stride `0x14`、Colors が NULL でなければ FVF に `0x40` (D3DFVF_DIFFUSE) を OR し stride +4（`0x76692c..0x766999`）。`+0x20` は FVF ではなくシェーダ/宣言側の法線入力である。"}
  - {target: 0x20, status: hypothesis, text: "- すなわち欠落 UV/色を 0 や白で埋める配列生成はせず、**FVF からその成分を落とす**。`[geomData+0x20]` (Normals) も読み出しはするが FVF に法線ビットはなく、代わりに頂点シェーダ/宣言側の入力として扱われる。"}
  - {target: 0x1000, status: hypothesis, text: "- `rust/crates/nif-core/src/geometry.rs` の `read_geometry_data`: `Has Normals`/`Has Vertex Colors`/UV セット数が 0 なら各 Vec を空のまま返す（既定値補完も法線再計算もなし）。UV は先頭 1 セットのみ保持し残りを `skip`。接線/従法線は `Has Normals` 内で `(data_flags & 0x1000)` のとき 2 配列を `skip`（コードは exe/nif.xml と同義だがコメントの「20.x は接線なし」は実データと不一致）[確定(命令)]。"}
  - {target: 0xFFFFFFFF, status: hypothesis, text: "- body: name string（u32 len=0 → 4 B）、extra data array（u32 count=0 → 4 B）、controller u32 `0xFFFFFFFF`（4 B）、`Flags u16=0x0000`（2 B）、`Vertex Mode u32=2`（4 B）、`Lighting Mode u32=1`（4 B）。hex `00000000 00000000 ffffffff 0000 02000000 01000000`。"}
  - {target: 0x0000, status: hypothesis, text: "- modern 描画データ全体では `NiVertexColorProperty` ブロック **4,659 個 / 4,578 ファイル**、body 長 22 B 全件。ファイル上の `Flags` は全件 0x0000、`Vertex Mode`: 2=4,558 / 1=52 / 0=49、`Lighting Mode`: 1=4,554 / 0=105 [確定(命令)]。"}
  - {target: 00706690, status: hypothesis, text: "- ロード/セーブ: `FUN_00706690` (0x706690) が loader、`FUN_00706770` (0x706770) が saver、factory は `FUN_00706530` (0x706530)。loader は version < 20.1.0.2 で `Vertex Mode`/`Lighting Mode` の u32 を読み、実行時 flags u16 (+0x18) に `(vm<<4) | (lm<<3) | file_flags` を合成（既定 2/1 のランタイム flags は 0x0028）[確定(命令)]。"}
  - {target: 00776880, status: hypothesis, text: "- 固定機能マテリアルソース設定 `FUN_00776880` (0x776880):"}
  - {target: 0x18, status: hypothesis, text: "- 第 4 引数（NiVertexColorProperty）の `word [prop+0x18]` を読み、`vertex_mode=(flags>>4)&3`、`lighting_mode=(flags>>3)&1`。`0x7768c5` 付近で読み、`vtable+0x64` の render state wrapper（`NiDX9RenderState` スロット +0x64 = `FUN_0077B000`、v183 既測）を呼んで以下を設定 [確定(命令)]:"}
  - {target: 0x94, status: hypothesis, text: "- 既定 `vertex_mode=2, lighting_mode=1`: `D3DRS_EMISSIVEMATERIALSOURCE (0x94) = 0 (D3DMCS_MATERIAL)`、`D3DRS_AMBIENTMATERIALSOURCE (0x93) = 1 (D3DMCS_COLOR1)`、`D3DRS_DIFFUSEMATERIALSOURCE (0x91) = 1 (D3DMCS_COLOR1)`、`D3DRS_LIGHTING (0x89) = 1`。"}
  - {target: 007774C0, status: hypothesis, text: "- 描画 `FUN_007774C0` (0x7774C0) の GPU パック:"}
  - {target: 0x24, status: hypothesis, text: "- `[geomData+0x24]`（Colors ポインタ）が非 NULL のとき、各頂点の Color4 f32x4（16 B stride）を読み、各成分に `_DAT_00a3ddd8` = 255.0（`v941_exe_loaders`/メモリ読み `bytes 0000000000e06f40` = double 255.0）を掛けて `ROUND` し、u8 4 成分を `(a<<24)|(r<<16)|(g<<8)|b` = D3DCOLOR_ARGB(a,r,g,b) として 4 B/頂点で書き込む。クランプ処理は見当たらない。"}
  - {target: 00776DD0, status: hypothesis, text: "- 頂点レイアウト `FUN_00776DD0` (0x776DD0) は Colors ポインタ非 NULL でフラグ bit `0x40` と 4 B/頂点を確保、Normals 非 NULL で bit `0x10` + 12 B、UV セット数で `<<8` + 8 B/set を確保する。"}
  - {target: 00766880, status: hypothesis, text: "- 別描画経路 `FUN_00766880` (0x766880) も `[geomData+0x24]` 非 NULL のとき FVF に `0x40` (DIFFUSE) を立て 4 B/頂点を追加し、色を同式でパックする（`0x76692c..0x766999`, `0x766a65..`）[確定(命令)]。"}
  - {target: 00763130, status: hypothesis, text: "- 頂点フォーマット記述子 `FUN_00763130` (0x763130) / `FUN_007633D0` (0x7633D0): `[geomData+0x24] !=0` → `0x400000`、`[geomData+0x20] !=0` → `0x800000`、`uv_sets << 24` をフラグに立てる。同種の構築が `FUN_00767B40` (0x767B40) / `FUN_0077DA00` / `FUN_0077E2D0` [確定(命令)]。"}
  - {target: 00855240, status: hypothesis, text: "- シェーダ選択 `FUN_00855240` (0x855240) → `FUN_00852470` (0x852470):"}
  - {target: 00855240, status: hypothesis, text: "- `FUN_00855240` は `bVar33 = *(int *)(*(int *)(param_2 + 0xb4) + 0x24) != 0`（geometry data の Colors ポインタ有無）を算出し、`FUN_00852470` の引数（Vc フラグ）へ渡す。"}
  - {target: 00852470, status: hypothesis, text: "- `FUN_00852470` は Vc の有無で BSSM shader 種別を分岐する（同じ関数内に `\"SHADER ERROR : no shader to handle AMBDIFFTEX_...Vc (... vertexcolors )\"` が実在、例 `AMBDIFFTEX_FgVc` = 0x763565 付近）。Vc 対応シェーダ名は `AMBDIFFTEX_*_Vc`/`TEXTURE_*Vc` 等で `.rdata 0xA8DB80` の 321 名表に含まれる。ただし欠落組合せも存在し ERROR になる。"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\characters\\khajiit\\khajiittail.nif         shape1 'Tail' -> data6   145   248  1            1           0          1       0x0001     0"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\characters\\_male\\upperbody.nif             shape1/23 -> data6/25    410/475 714/846 1        1           0          1       0x0001     0"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\characters\\argonian\\tail.nif               shape1 -> data6          140   248  1            1           0          1       0x0001     0"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\characters\\imperial\\headhuman.nif          shape1 -> data5          1275  2402 1            1           0          1       0x0001     0"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\characters\\khajiit\\headkhajiit.nif         shape1 -> data5          1501  2608 1            1           0          1       0x0001     0"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\characters\\argonian\\headargonian.nif       shape1 -> data6          1918  2802 1            1           0          1       0x0001     0"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\characters\\orc\\headorc.nif                 shape1 -> data6          1486  2810 1            1           0          1       0x0001     0"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\armor\\iron\\m\\cuirass.nif                   全 5 shape -> data6/17/32/41/53  nv 198..1137  nt 322..1398  1  1  0  1  0x0001  0"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\armor\\steel\\m\\cuirass.nif                  shape28 'UpperBody'->data31 1093 1493 1       1           1          1       0x0001     17488"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\armor\\ebony\\m\\cuirass.nif                  全 3 shape -> data7/26/38 2844/2264/1038 2776/2136/1236 1 1 1 1     0x0001     45504/36224/16608"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\weapons\\glass\\dagger.nif                   shape17 'GlassDagger:0'->data20 1050 1828 1 1 1 1       0x0001     16800"}
  - {target: 0x0001, status: hypothesis, text: "meshes\\weapons\\glass\\dagger.nif                   shape11 'Scb:0'->data16  300   485  1            1           0          1       0x0001     0"}
  - {target: 0x0001, status: hypothesis, text: "- 体部 10 ファイル（male upperbody/lowerbody/hand/foot、female 4 種、KhajiitTail、ArgonianTail）の描画 shape 15 個は全て **NiTriShapeData / normals=1 / colors=0 / uv_sets=1 / DataFlags=0x0001** [確定(命令)]。"}
  - {target: 0000803f, status: hypothesis, text: "- 装備は同じ armor でも品目で差がある: `steel\\m\\cuirass.nif` は shape28 (data31) のみ colors=1（他 shape は 0）、`ebony\\m\\cuirass.nif` は 3 shape 全部 colors=1、`iron\\m\\cuirass.nif` は全 shape colors=0。 `steel\\m\\cuirass.nif` の色付きデータ hex 先頭 `0000803f 0000803f 0000803f 0000803f`（=1.0,1.0,1.0,1.0）、非 1 頂点は 20 個（0.03137255=0x3d008081）[確定(命令)]。"}
  - {target: 0x1001, status: hypothesis, text: "- 例: `landscape\\lod\\255242.00.-32.32.nif` shape0 data1（NiTriStripsData nv=15 nt=32, df=0x1001, has_normals=0, uv=1, colors=0）、`fire\\fireopensmallsmoke.nif` shape102 data132（NiTriShapeData nv=8 nt=4, has_normals=0, colors=1, uv=1）。"}
  - {target: 0x0000, status: hypothesis, text: "- **`uv_sets=0` の描画 shape は 302 個 / 143 ファイル**（内訳: arch 217、fire/fx 25、other 31、creatures 17、clutter 8、clothes 3、marker 1。体部・頭部・armor・weapons・hair・plants 0）。例 `fire\\fireopensmallsmoke.nif` shape13 data15 nv=5 nt=6 has_normals=1 colors=0 uv=0 df=0x0000；`middlechair01.nif` の描画 shape には uv=1 だが衝突用 blk4 は uv=0。"}
  - {target: 0x766880, status: hypothesis, text: "- **exe**: loader に既定値なし（欠落=NULL/未読）。描画 `0x766880` は欠落成分を FVF から落とす。法線再計算経路（`0x728280` alloc + `0x732F80`/`0x738110`）は別に存在するがロード時/描画時の呼出は未特定。UV は `0x7282F0` が NULL を返すだけ。"}
  - {target: 0x729450, status: hypothesis, text: "- 条件1（`NiTriShapeData`/`NiTriStripsData` のフィールド・属性格納形式・実測オフセット/サイズ）: **PASS**。20.0.0.4/5 の共通ヘッダ〜テールを `khajiittail.nif` blk6（abs 4287..10813, 6,526 B）と `middlechair01.nif` blk14（abs 18940..48782, 29,842 B）で全フィールド offset/size/hex 実測。exe loader VA（`0x729450`, `0x732E70`, `0x71FEC0`, `0x71A130`, `0x716EA0`, `0x709430`）付き。全 data ブロック `end_payload_diff=0`（0 WARN）。"}
  - {target: 0x00, status: hypothesis, text: "- 条件2（位置・法線・UV・頂点色の型/ビット幅・圧縮の有無）: **PASS**。f32×3 (12 B)、f32×3 (12 B、単位長)、Color4 f32×4 (16 B RGBA)、TexCoord f32×2 (8 B/set)、u16×3 三角形、u16 点列。全 33,776 描画 shape（全 40,328 modern data）で Compress Flags=0x00、量子化・独自圧縮 0 件。接線/従法線は 102 shape が bit12 を持ち、うち Has Normals=1 の 2 shape（xivilai blk8, lich blk9）で f32×3×2 配列 24 B/頂点の実在をオフセット一致で確認。"}
  - {target: 0x732F80, status: hypothesis, text: "- 条件3（`NiTriStrips` 復元・縮退頂点の区切り・向き・exe 読み手）: **PASS**。exe `0x732F80`/`0x719D40` の交互 winding（even `(p[j],p[j+1],p[j+2])` / odd `(p[j],p[j+2],p[j+1])`）と縮退スキップを命令/decompile で確認。実データで nif-core と exe の三角形が全非縮退で同一向き（cyclic-equal 179/179 等）、面法線 vs 頂点法線が正 64/0, 34/0, 8/0, 21/0。Points の連続同 index run による縮退（例 middlechair blk4: 179 中 115 縮退）、全 38,372 ブロックで `sum(L)==nt+2*ns`（100%）。"}
  - {target: 0x728280, status: hypothesis, text: "- 条件4（属性欠落時の既定値、exe と現行 port）: **PASS**。exe loader は欠落属性を NULL のままにし既定配列を供給しない（描画は FVF から成分を落とす）。exe に `0x728280` で alloc する法線再計算関数 `0x732F80`/`0x738110` が別途存在（ロード時/描画時呼出は未特定）。port は `nif-core` で空 Vec、`assets-core` で `DEFAULT_NORMAL=[0,0,1]` / `DEFAULT_TEX_COORD=[0,0]` / `DEFAULT_COLOR=[1,1,1]` を per-vertex 補完し、alpha を捨て、法線再計算はしない。実データには法線無し 247 shape / 143 ファイル、UV 無し 302 shape / 143 ファイルが存在する。"}
  - {target: 0x7774C0, status: hypothesis, text: "- 条件5（頂点色の使われ方・乗算/加算・exe のマテリアル/描画 VA）: **PASS（固定機能経路）**。`0x7774C0` / `0x766880` で Color4 f32×4 → `ROUND(c*255.0)` → D3DCOLOR_ARGB 4 B/頂点変換（255.0 は double 0xA3DDD8）、`0x776DD0` が FVF フラグ 0x40 と 4 B/頂点を割当、`0x776880` が VCP flags（+0x18）を読み既定 `vm=2,lm=1` で `D3DRS_EMISSIVEMATERIALSOURCE(0x94)=MATERIAL`, `AMBIENTMATERIALSOURCE(0x93)=COLOR1`, `DIFFUSEMATERIALSOURCE(0x91)=COLOR1`, `LIGHTING(0x89)=1` を設定する（= 頂点色を ambient+diffuse の material source に差替え、照明・テクスチャに乗算変調。加算 emissive ではない。mode1 は emissive 差替え、mode0 は無視）。描画/シェーダ分岐 `0x855240` は `colors ptr(+0x24)!=0` を Vc 引数として `0x852470` に渡し `..._Vc` シェーダを選ぶ。VCP は modern 4,659 ブロック（vm 2:4,558 /1:52 /0:49、lm 1:4,554 /0:105; Flags 全件0x0000）、色ありで VCP なし 885 ファイル（nif.xml 既定 2/1）。"}
  - {target: 0x776880, status: hypothesis, text: "- **頂点色演算が読めない: 非該当（停止せず）**。固定機能マテリアルソース設定 `0x776880`、D3DCOLOR パック `0x7774C0`/`0x766880`、FVF 構築 `0x776DD0`/`0x766880`、Vc シェーダ選択 `0x855240`→`0x852470` を VA と CFA で読めた。ただし SDP シェーダバイトコード内の乗算命令そのものは未確認（§未確認）。"}
  - {target: 0x738110, status: hypothesis, text: "- **法線再計算 `0x738110`/`0x732F80` の呼出元**: loader からの直接呼出はないことを確認したが、描画/衝突/アニメーションのどこから vtable +0x54 が呼ばれるか未特定。法線無し 247 shape が描画時に再計算されるのか、法線不要シェーダで描かれるのか未確認 [未確認]。"}
  - {target: 0x776880, status: hypothesis, text: "- **`0x776880` の第 3 引数プロパティの厳密クラス名**: flag bit3 / bits4-5 の読み方が `NiVertexColorProperty` と一致し、save/load とも整合するが、第 3 引数（`[prop+0x18]>>1 &7` を扱う別プロパティ）のクラス名は未同定 [部分確定]。"}
  - {target: 0x0A000110, status: hypothesis, text: "- **旧版の版境界**: exe の Keep/Compress 版境界は `0x0A000110`（条件 `0xa00010f < ver`）で nif.xml の `10.1.0.0` と食い違う。Has Triangles/Points の版境界を含め、実データに該当版がないため両方正しさは未検証 [部分確定]。"}
  - {target: 0x1000, status: hypothesis, text: "1. `NiTriShapeData` / `NiTriStripsData` の共通部は Group ID → Num Vertices → Keep/Compress → Has Vertices → Vertices → Data Flags → Has Normals → Normals(+Tangents/Bitangents if df&0x1000) → Bounding Sphere → Has Vertex Colors → Vertex Colors → UV Sets → Consistency → Additional Data の順で、テール型別に読む。`Data Flags & 0x3f` は UV セット数（描画データは 0/1 だが衝突データは 7 まで）、`& 0xf000` は normals 配列の 3 倍長条件。`Compress Flags` は全件 0 で圧縮解除不要。"}
  - {target: 0x732F80, status: hypothesis, text: "2. `NiTriStripsData` は `num_strips` を 1 と仮定せず、各 `Strip Lengths[ns]` を読み `sum(L)` 点を読む。三角形展開は exe `0x732F80`/`0x719D40` と同じ even `(p[j],p[j+1],p[j+2])` / odd `(p[j],p[j+2],p[j+1])` とし、**縮退三角形（同 index を 2 つ以上含む）はスキップ**することを推奨（現行 `nif-core::append_strip_triangles` は全 L-2 個を出すため、縮退除去分だけ index 数が減る。見た目同一・約 50% が縮退）。`Num Triangles` は暗黙三角形数で実非縮退数ではないので検証に使う場合は `nt + 2*ns == sum(L)` と `nondeg` を別に数える。"}
  - {target: 0x728280, status: hypothesis, text: "3. 属性型は f32 生値（pos/normal/color4/uv2）を保持し、現行 port の alpha 落とし（`mesh_builder.cpp` / `mesh.h`）と `DEFAULT_NORMAL=[0,0,1]` 固定に注意。exe は欠落属性を NULL とし描画側で成分を落とす／`0x728280`+`0x732F80`/`0x738110` の再計算関数を持つので、既定 (0,0,1) を使うか再計算するかは明示的な選択にする。法線無しは 247 shape/143 ファイル（fire/fx・LOD・arch 等）、UV 無しは 302 shape/143 ファイル実在（体部・頭部・装備は 0）。"}
  - {target: 0x18, status: hypothesis, text: "4. 頂点色は RGBA f32×4 を読み、GPU へは `(a<<24)|(r<<16)|(g<<8)|b`（×255 round）の 4 B D3DCOLOR 相当。描画では `NiVertexColorProperty`（flags u16 at +0x18、`vertex_mode=(flags>>4)&3`、`lighting_mode=(flags>>3)&1`）の既定 2/1 を「ambient+diffuse を頂点色に差替え（乗算変調）、emissive はマテリアル」と解釈して扱う。現行 port は VCP を未パース（`walk.rs` skip）で `skinning_shader.h` が常に `texColor.rgb*(ambient+diffuse)*vColor` で乗算しており、vm=0/1・lm=0 例外や非スキニング経路の整合は要検討。色ありで VCP なし 885 ファイルは既定 2/1 扱い。"}
  - {target: 0x1001, status: hypothesis, text: "5. 回帰テストの実データ候補: `khajiittail.nif` blk6（NiTriShapeData, nv145/nt248, normals/uv あり, colors なし, offsets §1.2）、`middlechair01.nif` blk14（NiTriStripsData, nv577/nt1050/L1052, colors+uv, 縮退494/非縮退556, offsets §1.3）と blk4（衝突用, uv_sets=0, 縮退115/非縮退64）、`steel\\m\\cuirass.nif` blk31（colors=1 1093×16 B + VCP blk30, vm2/lm1）、`headhuman.nif` blk5（colors=0, nv1275/nt2402）、`xivilai.nif` blk8（tangent bit 0x1001, nv5194, normals の後 124,656 B）、`landscape\\lod\\255242.00.-32.32.nif` blk1（has_normals=0, nv15/nt32）、`stonewallcurve01m.nif` blk3（ns=4, lens=[4,4,4,4]）。未参照の衝突用 `NiTriStripsData` 6,608 ブロックは描画対象に混ぜない。"}
  - {target: 0x00, status: hypothesis, text: "- **独自圧縮: 該当なし**（全 modern data で Compress Flags=0x00、生 f32/u16、量子化なし）。"}
  - {target: 0x776880, status: hypothesis, text: "- **頂点色演算が読めない: 該当なし（停止せず）**（exe 固定機能マテリアルソース設定 `0x776880`、D3DCOLOR パック `0x7774C0`/`0x766880`、FVF 構築 `0x776DD0`、Vc シェーダ選択 `0x855240`→`0x852470` を VA 付きで確認。SDP バイトコード命令列のみ未確認として §未確認に記載）。"}
値表: claims.tsv#48555-48635, targets.tsv

# v941 — Meshes BSA 体部・頭部メッシュの `NiTriShapeData` / `NiTriStripsData` 頂点フォーマット（Lane AH）

計測日: 2026-12-16。Lane AH（read-only RE。`app/`・`rust/`・`docs/` は不編集、端末/adb 不使用、commit なし）。

入力・正典（read-only）:
- `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）
- `/mnt/d/re/objdump_text.txt`（107 MB）、`docs/Oblivion_decompiled.c`、`/mnt/d/re/nifxml/nif.xml`
- `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion - Meshes.bsa`
- 既存: `tmp/re/v940_skin_struct.md`、`tmp/re/v936_attach_nodes.md`、`tmp/re/v930_asset_refs.md`、`tmp/re/v928_facegen_struct.md`、`tmp/re/s69_nif.md`
- 現行実装（read-only 確認）: `rust/crates/nif-core/src/{geometry.rs,walk.rs,lib.rs}`、`rust/crates/assets-core/src/mesh_builder.rs`、`app/src/main/cpp/assets/{nif_parser.cpp,mesh_builder.cpp,nif_types.h}`、`app/src/main/cpp/engine/skinning_shader.h`、`app/src/main/cpp/geometry/mesh.h`

probe / 抽出物（すべて `/tmp/opencode/v941_*`）:
- `/tmp/opencode/v941_extract.py` → `/tmp/opencode/v941_nif_meta.json`、`/tmp/opencode/v941_nifs/`（base Meshes BSA 全 NIF 8,032 本を展開。総展開長 1,204.8 MB）
- `/tmp/opencode/v941_nifprobe/`（`nif-core` のコピー + `v941scan` / `v941shape` bin）→ `/tmp/opencode/v941_scan_all2.txt`（152,318 行、GEOM 35,916 行）
- `/tmp/opencode/v941_analyze.py` / `v941_analyze2.py` / `v941_analyze3.py` → `/tmp/opencode/v941_stats*.txt` / `v941_analyze2_stdout.txt`
- `/tmp/opencode/v941_inspect.py` → `/tmp/opencode/v941_inspect_out.txt`、`/tmp/opencode/v941_strip.py` → `/tmp/opencode/v941_strip_out.txt`
- `/tmp/opencode/v941_exe_loaders.txt`、`/tmp/opencode/v941_exe_vcp.txt`

---

## 質問

1. `NiTriShapeData` / `NiTriStripsData` のフィールドと属性の格納形式（実 NIF を抽出してオフセット・サイズ実測）。
2. 位置・法線・UV・頂点色の型とビット幅、圧縮の有無。
3. `NiTriStripsData` のストリップ復元（縮退頂点の区切り、三角形の向き）を実データで示す。exe の読み手も添える。
4. 属性欠落時の既定値（法線再計算か UV 0 か、exe と現行 port の扱い）。
5. 頂点色の使われ方（乗算か加算か、何に使うか。exe のマテリアル/描画側 VA を添える）。

陰性対照（独立節）: 体部と装備・頭部で属性有無の差を実ファイル名・数値で示す。法線無しメッシュの有無と検索範囲。停止条件（独自圧縮／頂点色演算不明）は非該当か該当かを明記する。

---

## 事実

### 0. 走査範囲と検証

[確定(命令)]（`/tmp/opencode/v941_extract.py`、`/tmp/opencode/v941_scan_all2.txt`、`/tmp/opencode/v941_nifprobe/target/release/v941scan`）。

- `Oblivion - Meshes.bsa`（arch_flags `0x787` = 全エントリ zlib 圧縮）の全エントリ 20,182 件のうち `.nif` は **8,032 本**、全 8,032 本を展開し `nif-core` walker で走査した（PARSEERR/WALKERR/PANIC/BOUNDS **0 件**、`FILE` 8,032 行、GEOM 35,916 行）。
- バージョン分布（8,032 本）: `0x14000004` (20.0.0.4) 7,282、`0x14000005` (20.0.0.5) 100、`0x0A020000` 490、`0x0A01006A` 82、`0x0A000100` 41、`0x0A000102` 23、`0x0A010065` 8、`0x04000002` 4、`0x04020100` 1、`0x0303000D` 1。**詳細パースは 20.0.0.4/5 の 7,382 本（GEOM 33,776 個）**、旧版 650 本はレイアウト差のため `nif-core` GEOM 概数のみ。
- 20.0.0.4/5 の `NiTriShapeData`/`NiTriStripsData` ブロックは **40,328 個**（`NiTriShapeData` 1,956 / `NiTriStripsData` 38,372）。うち `NiTriShape`/`NiTriStrips` から参照される描画メッシュデータは **33,720 ブロック**（参照数 33,776、重複参照 56）、残り **6,608 ブロックは全件 `NiTriStripsData` でどの shape からも参照されない**（例: `middlechair01.nif` の blk4 は `bhkNiTriStripsShape` の `strips_refs=[4]` で参照＝衝突用データ。`v941shape` で確認 [確定(命令)]）。属性統計は主に「描画 shape が参照するデータ」で数える。
- パーサ検証: 20.0.0.4/5 の全 data ブロックで `end_payload_diff=0`（消費末尾 == walker block end、残差 0）、全 33,776 shape に GEOM が存在、`data_ref` と data 種別の不一致 0。`Num Triangle Points == 3 * Num Triangles` は 1,956/1,956、`sum(Strip Lengths) == Num Triangles + 2 * Num Strips` は 38,372/38,372（100%）[確定(命令)]。

### 1. フィールドレイアウト（20.0.0.4/5 実測）

#### 1.1 `NiGeometryData` / `NiTriBasedGeomData` 共通部（順序・サイズ）

[確定(命令)]（`nif.xml` と実データ、exe loader `FUN_00729450` (0x729450) / `FUN_00732E70` (0x732E70) の読み順に一致）。

```text
#  フィールド              型/サイズ              条件・備考
1  Group ID                u32 / 4                version >= 10.1.0.114 (0x0A010072); 20.x は常に 0
2  Num Vertices            u16 / 2
3  Keep Flags              u8 / 1                 version >= 10.1.0.0
4  Compress Flags          u8 / 1                 同上（実データ全件 0）
5  Has Vertices            u8 / 1
6  Vertices[N]             Vector3 f32x3 LE / 12*N  Has Vertices != 0
7  Data Flags              u16 / 2                下位 6 bit = UV セット数 (0..63); bit12 (0x1000) = 接線/従法線あり（Has Normals と併用）
8  Has Normals             u8 / 1
9  Normals[N(*F)]          Vector3 f32x3 LE / 12*N*F  Has Normals != 0。F=3 if (Data Flags & 0xf000)!=0 else 1（Normals+Tangents+Bitangents を連続。実データは bit12 のみ 0x1001）
10 Bounding Sphere         f32x3 + f32 / 16       center + radius（exe 0x709430 が center 12 B、0x716EA0 が radius 4 B を読む）
11 Has Vertex Colors       u8 / 1
12 Vertex Colors[N]        Color4 f32x4 LE / 16*N Has Vertex Colors != 0（R,G,B,A float、非量子化）
13 UV Sets[S][N]           TexCoord f32x2 LE / 8*S*N  S = Data Flags & 0x3f（セットごとに N 個連続）
14 Consistency Flags       u16 / 2                0x0000 / 0x4000 / 0x8000 を実測（下位 12 bit は実行時 dirty 用）
15 Additional Data         Ref u32 / 4            version >= 20.0.0.4; 実データ全件 0xFFFFFFFF（参照なし）
```

- `NiTriShapeData` テール: `Num Triangles u16` → `Num Triangle Points u32`（実測全件 `3*NumTriangles`）→ `Has Triangles u8` → `Triangles[NT]`（`u16[3]` × NT = `6*NT` B）→ `Num Match Groups u16` → 各 `MatchGroup { u16 count; u16 indices[count] }` の可変長配列 [確定(命令)]。
- `NiTriStripsData` テール: `Num Triangles u16` → `Num Strips u16` → `Strip Lengths[NS] u16[NS]` → `Has Points u8` → `Points[sum(L)] u16` [確定(命令)]。`Has Points` は version >= 10.1.0.3 で読む。

#### 1.2 実測オフセット 1: `khajiittail.nif` blk6 `NiTriShapeData`（nv=145, nt=248, abs 4287..10813, size 6526）

[確定(命令)]（`v941scan` 出力と生バイト照合、最終 `end_off=10813 == block end`）。

```text
off        size  field                  値 / 生 hex 先頭
4287..4291    4  Group ID               00000000
4291..4293    2  Num Vertices          9100 (145)
4293..4294    1  Keep Flags            00
4294..4295    1  Compress Flags        00
4295..4296    1  Has Vertices          01
4296..6036 1740  Vertices               145*12 B; vertex0 hex d480fe3fe990193b0ff018c0 = (1.9883065, 0.0023432, -2.3896520)
6036..6038    2  Data Flags             0100 (0x0001 -> UV set 1)
6038..6039    1  Has Normals            01
6039..7779 1740  Normals                145*12 B; normal0 hex 86907e3f2de2d53d822c883c = (0.9943928, 0.1044353, 0.0166228), 全長 1.0
7779..7795   16  Bounding Sphere        center (-0.0000,-7.1884,36.2012), radius 40.5862
7795..7796    1  Has Vertex Colors      00 (0 B)
7796..8956 1160  UV Sets                1*145*8 B; uv0 hex bb645f3f80790e3c = (0.8726308, 0.0086960)
8956..8958    2  Consistency Flags      0040 (0x4000)
8958..8962    4  Additional Data        ffffffff
8962..8964    2  Num Triangles          f800 (248)
8964..8968    4  Num Triangle Points    e8020000 (744)
8968..8969    1  Has Triangles          01
8969..10457 1488 Triangles              248*6 B; tri0 000001000200 = (0,1,2), tri1 (0,3,1)
10457..10459   2  Num Match Groups       9100 (145)
10459..10813  354 Match Groups          145 グループ可変長
```

#### 1.3 実測オフセット 2: `middlechair01.nif` blk14 `NiTriStripsData`（nv=577, nt=1050, ns=1, L=[1052], abs 18940..48782, size 29842）

[確定(命令)]（生バイト照合、`end_off=48782 == block end`）。

```text
off        size  field                  値 / 生 hex 先頭
18940..18944   4  Group ID               00000000
18944..18946   2  Num Vertices           4102 (577)
18946..18947   1  Keep Flags             00
18947..18948   1  Compress Flags         00
18948..18949   1  Has Vertices           01
18949..25873 6924 Vertices                577*12 B; vertex0 (10.86438, 14.34458, -46.54155)
25873..25875   2  Data Flags             0100 (0x0001)
25875..25876   1  Has Normals            01
25876..32800 6924 Normals                 577*12 B
32800..32816  16  Bounding Sphere        center (-0.0038,0,0), radius 50.9933
32816..32817   1  Has Vertex Colors      01
32817..42049 9232 Vertex Colors           577*16 B; color0 hex b5b4b43e x3 + 0000803f = (0.3529412, 0.3529412, 0.3529412, 1.0)
42049..46665 4616 UV Sets                 1*577*8 B
46665..46667   2  Consistency Flags      0000
46667..46671   4  Additional Data        ffffffff
46671..46673   2  Num Triangles          1a04 (1050)
46673..46675   2  Num Strips             0100 (1)
46675..46677   2  Strip Lengths          1c04 (1052)
46677..46678   1  Has Points             01
46678..48782 2104 Points                  1052 u16 = 0,1,2,2,3,3,3,4,5,5,6,6,...
```

- 属性欠落（UV）の実例: `middlechair01.nif` blk4（`NiTriStripsData`, abs 668..3952, nv=120, nt=179, ns=1, len=181）は `Data Flags=0x0240`（下位 6 bit=0 → **UV 0 セット**）、Has Normals=1（2120..3560, 1440 B）、Has Vertex Colors=0、Consistency 0x4000。この blk4 は shape から参照されず `bhkNiTriStripsShape` の衝突用データ（`strips_refs=[4]`）[確定(命令)]。

### 2. 属性の型・ビット幅・圧縮の有無（全 20.0.0.4/5 描画 shape 実測）

[確定(命令)]（`v941_analyze3.py`、`v941_inspect.py`、`v941_scan_all2.txt`）。

```text
属性             NIF 格納型                 1 頂点あたり  実測範囲・備考（描画 shape 33,776）
位置             Vector3 f32 x3 LE          12 B          bbox 正常、NaN 0
法線             Vector3 f32 x3 LE          12 B          単位長（例 khajiittail 145: min=max=1.0）
頂点色           Color4 f32 x4 LE (R,G,B,A) 16 B          alpha=1.0（サンプル 52,334 頂点で全員 1.0）、RGB はグレースケール調光/汚しが主（例 0.03137〜1.0）
UV               TexCoord f32 x2 LE        8 B / set     render shape の uv_sets は 0 または 1 のみ（33,474 / 302）
三角形           Triangle u16 x3 LE        6 B           参照外れ 0、退化三角形（同 index 三角形）0
ストリップ長     u16 LE                    2 B           num_strips 1〜多数（全 38,372 ブロックで sum(L)==nt+2*ns）
ストリップ点     u16 LE                    2 B           全点が nv 未満（bad 0）
接線/従法線      Vector3 f32 x3 x2 LE       24 B          描画 shape 102 個が DataFlags bit12 (0x1000) を保持
```

- **圧縮なし**: 描画 shape 33,776/33,776（および全 modern data 40,328/40,328）で `Compress Flags = 0x00`。`Keep Flags=0x33` が 69 shape にあるが形式は非圧縮のまま。浮動小数の量子化・独自圧縮・整数パックは 0 件。BSA の zlib はファイル外殻のみ。**停止条件「独自圧縮」非該当** [確定(命令)]。
- **Data Flags / UV セット**: 描画 shape で `uv_sets=1`: 33,474、`uv_sets=0`: 302。multi-UV (2〜7 sets) は描画 shape にはなく、未参照の衝突用 `NiTriStripsData` 6,608 ブロック側にのみ存在する（例 uv_sets=2: 3,719、3: 158、4: 23、5: 41、7: 8）[確定(命令)]。
- **接線/従法線**: `Data Flags & 0x1000` を持つ描画 shape は 102 個（`0x1001`、うち Has Normals=1 は 2 shape のみ: `meshes\creatures\xivilai\xivilai.nif` blk8 nv=5194、`meshes\creatures\lich\lich.nif` blk9 nv=4619）。この 2 件は normals の直後 12*nv B の Tangents + 12*nv B の Bitangents が実在（xivilai blk8: normals_off=188273、normals 終端 250601、+124,656 B → bound_off=375257 と一致 [確定(命令)]）。残り 100 shape は landscape LOD の `NiTriStripsData` で Has Normals=0 → 接線配列は存在しない（DataFlags bit12 単独では入らない。exe/nif.xml も Has Normals 内で判定）[確定(命令)]。現行 `nif-core/geometry.rs` の同判定はコード上一致するが、コメント「The 20.x meshes this port ships carry none」はコーパス実測（102 shape が bit 保持、2 shape に実配列）と不一致 [確定(命令)]。
- `nif-core` は UV を先頭 1 セットだけ保持し 2 セット目以降を skip、接線/従法線は読み飛ばして保持しない（現行は描画に未使用）[確定(命令)]。

### 3. `NiTriStripsData` のストリップ復元（実データ + exe 読み手）

[確定(命令)]（`v941_strip.py`、`v941_scan_all2.txt`、`docs/Oblivion_decompiled.c` の `FUN_00732F80` / `FUN_00719D40`）。

- exe の strip 走査 `FUN_00732F80` (0x732F80, `NiTriStripsData` vtable +0x54、法線再計算処理) とアクセサ `FUN_00719D40` (0x719D40):
  - strip 長 L に対し i=2..L-1、j=i-2。**j even**: `(p[j], p[j+1], p[j+2])`、**j odd**: `(p[j], p[j+2], p[j+1])`（奇数で巻き方向を反転する交互 winding）。
  - 3 頂点のうちいずれか 2 つが同 index の**縮退三角形は除外**（`0x732F80` は比較 3 回で縮退をスキップし面法線加算しない）。`FUN_00719D40` も同じ交互順で 3 頂点を返す。
  - 実測: `nif-core::append_strip_triangles`（`rust/crates/nif-core/src/geometry.rs:589-617`）の even `(p0,p1,p2)` / odd `(p1,p0,p2)` は exe の odd `(p0,p2,p1)` と**巡回順が同じで向きも一致**するが、nif-core は縮退三角形も全 L-2 個 push する。実データ照合で `nif-core` 三角形と exe 三角形は **全非縮退で同一向き**（cyclic-equal 179/179 in middlechair blk4、71/71 in obbrick03 blk3、8/8 in stonewallcurve01m blk3、21/21 in rockunderwater050 blk3）、面法線と頂点法線の内積は全非縮退で正（64/0、34/0、8/0、21/0）。[確定(命令)]
- 縮退の実例 `middlechair01.nif` blk4（strip_len=181, nt=179, nv=120）:
  - Points 先頭 20: `0,1,2,3,3,4,4,5,6,7,7,8,8,9,10,11,11,12,12,13,...`。連続同 index の run が 54 箇所（例 `[3,3]`, `[4,4]`, `[8,8]`, `[13,13]` など 2 個、obbrick03 では `[9,9,9]` の 3 個も）。
  - 暗黙三角形 179 のうち縮退 115（隣接同 index 105 + 両端同 index 10）、非縮退 64。全非縮退三角形で面法線 vs 頂点法線が正 64 / 負 0。反転なしの対照は正 0 / 負 64。
- 全体統計（20.0.0.4/5 の `NiTriStripsData` 38,372 ブロック、衝突用 6,608 を含む）:
  - 暗黙三角形総数 25,482,438、うち縮退 12,737,284（約 50.0%）、非縮退 12,745,154。縮退を含むブロック 36,488/38,372。`num_strips > 1` も多数（例 `stonewallcurve01m.nif` blk3: ns=4, lens=[4,4,4,4], points 16, nt=8, 縮退 0; `rockunderwater050.nif` blk3: ns=7, lens=[10,6,3,3,6,4,3], nt=21）。
  - **`Num Triangles` は暗黙三角形数（縮退込み）**であり、ユニークな実三角形数は `NumTriangles - 縮退数`（例 middlechair blk4: nt 179、非縮退 64）。全 38,372 ブロックで `sum(Strip Lengths) == nt + 2*ns`（100%）。
- 参考: `NiTriShapeData` 三角形の向きも実データで検証（khajiittail blk6: 248 三角形すべて面法線 vs 頂点法線が正 248 / 負 0、tri0=(0,1,2), tri1=(0,3,1)）[確定(命令)]。

### 4. 属性欠落時の既定値（exe と現行 port）

[確定(命令)]（exe: `FUN_00729450`, `FUN_00728280`, `FUN_007282F0`, `FUN_00732F80`, `FUN_00738110`, `FUN_00766880`；port: `nif-core/geometry.rs`, `assets-core/mesh_builder.rs`）。

#### 4.1 exe

- ローダ `FUN_00729450` (0x729450) は欠落属性について配列を確保しない:
  - `Has Vertices=0` → vertices ポインタ未設定。`Has Normals=0` → normals ポインタ未設定（`FUN_00729450` 内に既定法線・再計算呼出なし）。`Has Vertex Colors=0` → colors ポインタ未設定。`Data Flags & 0x3f == 0` → UV ポインタ未設定（`0x729...` の UV alloc/read は uv_sets !=0 の分岐のみ）。
  - `Bounding Sphere` は `0x716EA0` + `0x709430` で 16 B 読む。
- exe には欠落法線を埋める**別関数**がある:
  - `FUN_00728280` (0x728280) は `+0x20`（Normals ポインタ）が NULL なら `nv * (1 or 3 if DataFlags&0xf000) * 12` B を alloc し、引数 !=0 なら memset 0。`FUN_007282F0` (0x7282F0) は UV ポインタが NULL またはセット index が `Data Flags & 0x3f` 以上なら 0 を返す（ゼロ UV を返すのでなく NULL）。
  - `NiTriShapeData` vtable +0x54 = `FUN_00738110` (0x738110)、`NiTriStripsData` vtable +0x54 = `FUN_00732F80` (0x732F80) は面法線を累積して頂点法線を再計算し、`+0x2e` の dirty ビット 2 を立てる。先頭で `FUN_00728280(1)` を呼ぶため欠落法線なら確保＋ゼロクリアされる。ただし**ローダ `FUN_00729450` からの直接呼出はなく**、描画経路からの呼出も本レーンでは特定できなかった（`[部分確定]`）。
- 描画 `FUN_00766880` (0x766880):
  - geometry data の `+0x1c` (Vertices), `+0x20` (Normals), `+0x24` (Colors), `+0x28` (UV), `+0x2c` (DataFlags) を読み、UV が NULL なら FVF `0x2`/stride `0xC`、あれば FVF `0x102`/stride `0x14`、Colors が NULL でなければ FVF に `0x40` (D3DFVF_DIFFUSE) を OR し stride +4（`0x76692c..0x766999`）。`+0x20` は FVF ではなくシェーダ/宣言側の法線入力である。
  - すなわち欠落 UV/色を 0 や白で埋める配列生成はせず、**FVF からその成分を落とす**。`[geomData+0x20]` (Normals) も読み出しはするが FVF に法線ビットはなく、代わりに頂点シェーダ/宣言側の入力として扱われる。
- 実データの欠落（描画 shape 33,776、20.0.0.4/5）:
  - `Has Normals=0`: **247 shape / 143 ファイル**（33,776 中）。内訳: landscape/lod 100、fire/fx 54、arch/dungeon 等 83、その他 10。**体部 10 ファイル・頭部 4 ファイル・armor 761 shape・weapons 243 shape・clothes 863 shape・hair 49 shape・creatures 330 shape・plants 191 shape・clutter 2,687 shape は全て法線あり（0 件）**。
  - `uv_sets=0`: **302 shape / 143 ファイル**（arch 217、fire/fx 25、other 31、creatures 17、clutter 8、clothes 3、marker 1）。体部・頭部・armor・weapons・hair・plants は 0 件。
  - `Has Vertex Colors=0`: 5,599 shape（colors=1 は 28,177 shape / 5,347 ファイル）。
  - `Has Vertices=0`: 0 件。

#### 4.2 現行 port（read-only 確認）

- `rust/crates/nif-core/src/geometry.rs` の `read_geometry_data`: `Has Normals`/`Has Vertex Colors`/UV セット数が 0 なら各 Vec を空のまま返す（既定値補完も法線再計算もなし）。UV は先頭 1 セットのみ保持し残りを `skip`。接線/従法線は `Has Normals` 内で `(data_flags & 0x1000)` のとき 2 配列を `skip`（コードは exe/nif.xml と同義だがコメントの「20.x は接線なし」は実データと不一致）[確定(命令)]。
- `rust/crates/assets-core/src/mesh_builder.rs`:
  - `VERTEX_FLOATS = 11`（pos3 + normal3 + uv2 + color3）。
  - 欠落/不足頂点ごとに `DEFAULT_NORMAL=[0,0,1]`、`DEFAULT_TEX_COORD=[0,0]`、`DEFAULT_COLOR=[1,1,1]` を補完（`mesh_builder.rs:17-21, 91-96`）。**法線再計算は行わず常に (0,0,1)**。色の w (alpha) は破棄。
- `app/src/main/cpp/assets/mesh_builder.cpp:75-81` も `NIFVector4` の x,y,z のみ flatten して ABI に渡す。`app/src/main/cpp/geometry/mesh.h:13-20` の `Vertex` も `glm::vec3 color` で alpha なし、既定 normal `(0,0,1)`, color `(1,1,1)`。
- `app/src/main/cpp/engine/skinning_shader.h:78`: `vec3 litColor = texColor.rgb * (ambient + diffuse) * vColor;` で頂点色を乗算している（VCP の mode は未参照）。
- `rust/crates/nif-core/src/walk.rs:1316-1319`: `NiVertexColorProperty` は `Flags, Vertex Mode, Lighting Mode` をスキップするだけで保持・公開していない。現行 port は VCP を読まない [確定(命令)]。

### 5. 頂点色の使われ方（マテリアル/描画側 VA）

[確定(命令)]（`docs/Oblivion_decompiled.c`: `FUN_00706690`, `FUN_00706770`, `FUN_00776880`, `FUN_007774C0`, `FUN_00766880`, `FUN_00763130`, `FUN_007633D0`, `FUN_00855240`, `FUN_00852470`；`objdump_text.txt` 抜粋）。

- `NiVertexColorProperty` 実ブロック（20.0.0.4、22 B、例 `skull01.nif` blk8 abs 2557..2579）:
  - body: name string（u32 len=0 → 4 B）、extra data array（u32 count=0 → 4 B）、controller u32 `0xFFFFFFFF`（4 B）、`Flags u16=0x0000`（2 B）、`Vertex Mode u32=2`（4 B）、`Lighting Mode u32=1`（4 B）。hex `00000000 00000000 ffffffff 0000 02000000 01000000`。
  - modern 描画データ全体では `NiVertexColorProperty` ブロック **4,659 個 / 4,578 ファイル**、body 長 22 B 全件。ファイル上の `Flags` は全件 0x0000、`Vertex Mode`: 2=4,558 / 1=52 / 0=49、`Lighting Mode`: 1=4,554 / 0=105 [確定(命令)]。
  - 色ありファイル 5,347 のうち 4,462 に VCP があり、**885 ファイルは色ありでも VCP なし**（nif.xml の既定 `vertex_mode=2, lighting_mode=1` 扱い）；VCP ありで色なし 116 ファイル。
- ロード/セーブ: `FUN_00706690` (0x706690) が loader、`FUN_00706770` (0x706770) が saver、factory は `FUN_00706530` (0x706530)。loader は version < 20.1.0.2 で `Vertex Mode`/`Lighting Mode` の u32 を読み、実行時 flags u16 (+0x18) に `(vm<<4) | (lm<<3) | file_flags` を合成（既定 2/1 のランタイム flags は 0x0028）[確定(命令)]。
- 固定機能マテリアルソース設定 `FUN_00776880` (0x776880):
  - 第 4 引数（NiVertexColorProperty）の `word [prop+0x18]` を読み、`vertex_mode=(flags>>4)&3`、`lighting_mode=(flags>>3)&1`。`0x7768c5` 付近で読み、`vtable+0x64` の render state wrapper（`NiDX9RenderState` スロット +0x64 = `FUN_0077B000`、v183 既測）を呼んで以下を設定 [確定(命令)]:
    - 既定 `vertex_mode=2, lighting_mode=1`: `D3DRS_EMISSIVEMATERIALSOURCE (0x94) = 0 (D3DMCS_MATERIAL)`、`D3DRS_AMBIENTMATERIALSOURCE (0x93) = 1 (D3DMCS_COLOR1)`、`D3DRS_DIFFUSEMATERIALSOURCE (0x91) = 1 (D3DMCS_COLOR1)`、`D3DRS_LIGHTING (0x89) = 1`。
    - `vertex_mode=1`: emissive source=COLOR1、ambient/diffuse=MATERIAL。
    - `vertex_mode=0`: 3 source とも MATERIAL（頂点色を無視）。
    - `lighting_mode=0`: mode 1 は D3DRS_LIGHTING=0、その他は sources=0。
  - 意味: 既定モードは「頂点色をマテリアルの ambient+diffuse の供給源に差替える」＝ ライティング/テクスチャの乗算に頂点色を乗算変調する（加算 emissive ではない）。mode 1 のみ emissive ソース（加算寄り）になる [確定(命令)]。
- 描画 `FUN_007774C0` (0x7774C0) の GPU パック:
  - `[geomData+0x24]`（Colors ポインタ）が非 NULL のとき、各頂点の Color4 f32x4（16 B stride）を読み、各成分に `_DAT_00a3ddd8` = 255.0（`v941_exe_loaders`/メモリ読み `bytes 0000000000e06f40` = double 255.0）を掛けて `ROUND` し、u8 4 成分を `(a<<24)|(r<<16)|(g<<8)|b` = D3DCOLOR_ARGB(a,r,g,b) として 4 B/頂点で書き込む。クランプ処理は見当たらない。
  - 頂点レイアウト `FUN_00776DD0` (0x776DD0) は Colors ポインタ非 NULL でフラグ bit `0x40` と 4 B/頂点を確保、Normals 非 NULL で bit `0x10` + 12 B、UV セット数で `<<8` + 8 B/set を確保する。
- 別描画経路 `FUN_00766880` (0x766880) も `[geomData+0x24]` 非 NULL のとき FVF に `0x40` (DIFFUSE) を立て 4 B/頂点を追加し、色を同式でパックする（`0x76692c..0x766999`, `0x766a65..`）[確定(命令)]。
- 頂点フォーマット記述子 `FUN_00763130` (0x763130) / `FUN_007633D0` (0x7633D0): `[geomData+0x24] !=0` → `0x400000`、`[geomData+0x20] !=0` → `0x800000`、`uv_sets << 24` をフラグに立てる。同種の構築が `FUN_00767B40` (0x767B40) / `FUN_0077DA00` / `FUN_0077E2D0` [確定(命令)]。
- シェーダ選択 `FUN_00855240` (0x855240) → `FUN_00852470` (0x852470):
  - `FUN_00855240` は `bVar33 = *(int *)(*(int *)(param_2 + 0xb4) + 0x24) != 0`（geometry data の Colors ポインタ有無）を算出し、`FUN_00852470` の引数（Vc フラグ）へ渡す。
  - `FUN_00852470` は Vc の有無で BSSM shader 種別を分岐する（同じ関数内に `"SHADER ERROR : no shader to handle AMBDIFFTEX_...Vc (... vertexcolors )"` が実在、例 `AMBDIFFTEX_FgVc` = 0x763565 付近）。Vc 対応シェーダ名は `AMBDIFFTEX_*_Vc`/`TEXTURE_*Vc` 等で `.rdata 0xA8DB80` の 321 名表に含まれる。ただし欠落組合せも存在し ERROR になる。
- 色データの実測的使われ方:
  - 実データの Color4 は RGBA f32、alpha は全 1.0、RGB は 0..1 が主だが >1 もあり（サンプル 200 ブロック / 52,334 頂点で max 1.7169）、グレースケールの陰影/汚し値が多数（例 middlechair01 blk14 577/577 が R=G=B、0.3529〜1.0；steel cuirass blk31 は 1073 頂点 1.0、20 頂点 0.03137）。マテリアル色（例 skull01 NiMaterialProperty: ambient/diffuse=1,1,1, emissive=0, specular=0）を置き換える調光テクスチャとして乗算される使い方に整合する [確定(命令)（データ実測）+ 部分確定（シェーダ内式）]。

---

## 陰性対照

### NC-1 体部 vs 頭部・装備の属性有無差（base Meshes BSA、20.0.0.4）

[確定(命令)]（`v941_analyze3.py`、`v941_inspect.py`、`v941_scan_all2.txt`）。

```text
ファイル / 対象                                  shape / data              nv    nt   has_vertices has_normals has_colors uv_sets  data_flags 色 bytes
meshes\characters\khajiit\khajiittail.nif         shape1 'Tail' -> data6   145   248  1            1           0          1       0x0001     0
meshes\characters\_male\upperbody.nif             shape1/23 -> data6/25    410/475 714/846 1        1           0          1       0x0001     0
meshes\characters\argonian\tail.nif               shape1 -> data6          140   248  1            1           0          1       0x0001     0
meshes\characters\imperial\headhuman.nif          shape1 -> data5          1275  2402 1            1           0          1       0x0001     0
meshes\characters\khajiit\headkhajiit.nif         shape1 -> data5          1501  2608 1            1           0          1       0x0001     0
meshes\characters\argonian\headargonian.nif       shape1 -> data6          1918  2802 1            1           0          1       0x0001     0
meshes\characters\orc\headorc.nif                 shape1 -> data6          1486  2810 1            1           0          1       0x0001     0
meshes\armor\iron\m\cuirass.nif                   全 5 shape -> data6/17/32/41/53  nv 198..1137  nt 322..1398  1  1  0  1  0x0001  0
meshes\armor\steel\m\cuirass.nif                  shape28 'UpperBody'->data31 1093 1493 1       1           1          1       0x0001     17488
meshes\armor\ebony\m\cuirass.nif                  全 3 shape -> data7/26/38 2844/2264/1038 2776/2136/1236 1 1 1 1     0x0001     45504/36224/16608
meshes\weapons\glass\dagger.nif                   shape17 'GlassDagger:0'->data20 1050 1828 1 1 1 1       0x0001     16800
meshes\weapons\glass\dagger.nif                   shape11 'Scb:0'->data16  300   485  1            1           0          1       0x0001     0
```

- 体部 10 ファイル（male upperbody/lowerbody/hand/foot、female 4 種、KhajiitTail、ArgonianTail）の描画 shape 15 個は全て **NiTriShapeData / normals=1 / colors=0 / uv_sets=1 / DataFlags=0x0001** [確定(命令)]。
- 頭部 4 種（human/khajiit/argonian/orc）は全て **colors=0 / normals=1 / uv=1**。一方 `hair` や `imperialheadband.nif` 等装飾は colors=1 のものがある（例 `imperialheadband.nif` shape2 data8 nv=720 colors=1）[確定(命令)]。
- 装備は同じ armor でも品目で差がある: `steel\m\cuirass.nif` は shape28 (data31) のみ colors=1（他 shape は 0）、`ebony\m\cuirass.nif` は 3 shape 全部 colors=1、`iron\m\cuirass.nif` は全 shape colors=0。 `steel\m\cuirass.nif` の色付きデータ hex 先頭 `0000803f 0000803f 0000803f 0000803f`（=1.0,1.0,1.0,1.0）、非 1 頂点は 20 個（0.03137255=0x3d008081）[確定(命令)]。
- `steel\m\cuirass.nif` blk31 の色オフセット 112451..129939（1093*16=17,488 B）、続く uv_off=129939。近傍に `NiVertexColorProperty` blk30（86168..86190, flags 0, vm=2, lm=1）を持ち、props は `[30:NiVertexColorProperty, 3:NiTexturingProperty, 17:NiMaterialProperty]` [確定(命令)]。

### NC-2 法線無し・UV 無しメッシュの有無と検索範囲

[確定(命令)]（`v941_analyze3.py`、`v941_analyze2_stdout.txt`）。

- 検索範囲: **base `Oblivion - Meshes.bsa` の全 8,032 NIF**（うち 20.0.0.4/5 の 7,382 NIF、描画 shape 33,776）。旧版 650 NIF は詳細パース対象外（`nif-core` GEOM 概数では旧版に normals=0 が 28 個）。
- **`Has Normals=0` の描画 shape は 247 個 / 143 ファイル**（存在する。0 件ではない）:
  - 内訳: landscape/lod 100、fire/fx 54、arch/dungeon/other 83、other 10。**体部・頭部・armor・weapons・clothes・hair・creatures・plants・clutter には 0 件**。
  - 例: `landscape\lod\255242.00.-32.32.nif` shape0 data1（NiTriStripsData nv=15 nt=32, df=0x1001, has_normals=0, uv=1, colors=0）、`fire\fireopensmallsmoke.nif` shape102 data132（NiTriShapeData nv=8 nt=4, has_normals=0, colors=1, uv=1）。
- **`uv_sets=0` の描画 shape は 302 個 / 143 ファイル**（内訳: arch 217、fire/fx 25、other 31、creatures 17、clutter 8、clothes 3、marker 1。体部・頭部・armor・weapons・hair・plants 0）。例 `fire\fireopensmallsmoke.nif` shape13 data15 nv=5 nt=6 has_normals=1 colors=0 uv=0 df=0x0000；`middlechair01.nif` の描画 shape には uv=1 だが衝突用 blk4 は uv=0。
- 既定値の供給元:
  - **exe**: loader に既定値なし（欠落=NULL/未読）。描画 `0x766880` は欠落成分を FVF から落とす。法線再計算経路（`0x728280` alloc + `0x732F80`/`0x738110`）は別に存在するがロード時/描画時の呼出は未特定。UV は `0x7282F0` が NULL を返すだけ。
  - **現行 port**: nif-core は空 Vec、assets-core `merge_geometry` が per-vertex に `DEFAULT_NORMAL=[0,0,1]`, `DEFAULT_TEX_COORD=[0,0]`, `DEFAULT_COLOR=[1,1,1]` を注入（`mesh_builder.rs:17-21, 91-96`）。C++ `mesh.h` の Vertex 既定値も同じ。**法線再計算はしていない**。

### NC-3 描画データ vs 未参照（衝突用）`NiTriStripsData`

[確定(命令)]（`v941_analyze3.py`、`v941shape`）。

- 20.0.0.4/5 data ブロック 40,328 のうち shape 未参照 6,608 は**全件 `NiTriStripsData`**（shape 未参照の `NiTriShapeData` は 0）。これらは全て has_normals=1、has_colors=1 が 4,455、uv_sets 0〜7 が混在。描画 shape の属性統計（上記）には含めない。
- 例 `middlechair01.nif` blk4（nv=120, nt=179, ns=1, len=181, uv_sets=0, colors=0）は `bhkNiTriStripsShape` の参照先（`strips_refs=[4]`）で描画用ではない。描画用 strip は blk14（shape9 data_ref=14, colors=1, uv_sets=1）[確定(命令)]。

---

## 判定

- 条件1（`NiTriShapeData`/`NiTriStripsData` のフィールド・属性格納形式・実測オフセット/サイズ）: **PASS**。20.0.0.4/5 の共通ヘッダ〜テールを `khajiittail.nif` blk6（abs 4287..10813, 6,526 B）と `middlechair01.nif` blk14（abs 18940..48782, 29,842 B）で全フィールド offset/size/hex 実測。exe loader VA（`0x729450`, `0x732E70`, `0x71FEC0`, `0x71A130`, `0x716EA0`, `0x709430`）付き。全 data ブロック `end_payload_diff=0`（0 WARN）。
- 条件2（位置・法線・UV・頂点色の型/ビット幅・圧縮の有無）: **PASS**。f32×3 (12 B)、f32×3 (12 B、単位長)、Color4 f32×4 (16 B RGBA)、TexCoord f32×2 (8 B/set)、u16×3 三角形、u16 点列。全 33,776 描画 shape（全 40,328 modern data）で Compress Flags=0x00、量子化・独自圧縮 0 件。接線/従法線は 102 shape が bit12 を持ち、うち Has Normals=1 の 2 shape（xivilai blk8, lich blk9）で f32×3×2 配列 24 B/頂点の実在をオフセット一致で確認。
- 条件3（`NiTriStrips` 復元・縮退頂点の区切り・向き・exe 読み手）: **PASS**。exe `0x732F80`/`0x719D40` の交互 winding（even `(p[j],p[j+1],p[j+2])` / odd `(p[j],p[j+2],p[j+1])`）と縮退スキップを命令/decompile で確認。実データで nif-core と exe の三角形が全非縮退で同一向き（cyclic-equal 179/179 等）、面法線 vs 頂点法線が正 64/0, 34/0, 8/0, 21/0。Points の連続同 index run による縮退（例 middlechair blk4: 179 中 115 縮退）、全 38,372 ブロックで `sum(L)==nt+2*ns`（100%）。
- 条件4（属性欠落時の既定値、exe と現行 port）: **PASS**。exe loader は欠落属性を NULL のままにし既定配列を供給しない（描画は FVF から成分を落とす）。exe に `0x728280` で alloc する法線再計算関数 `0x732F80`/`0x738110` が別途存在（ロード時/描画時呼出は未特定）。port は `nif-core` で空 Vec、`assets-core` で `DEFAULT_NORMAL=[0,0,1]` / `DEFAULT_TEX_COORD=[0,0]` / `DEFAULT_COLOR=[1,1,1]` を per-vertex 補完し、alpha を捨て、法線再計算はしない。実データには法線無し 247 shape / 143 ファイル、UV 無し 302 shape / 143 ファイルが存在する。
- 条件5（頂点色の使われ方・乗算/加算・exe のマテリアル/描画 VA）: **PASS（固定機能経路）**。`0x7774C0` / `0x766880` で Color4 f32×4 → `ROUND(c*255.0)` → D3DCOLOR_ARGB 4 B/頂点変換（255.0 は double 0xA3DDD8）、`0x776DD0` が FVF フラグ 0x40 と 4 B/頂点を割当、`0x776880` が VCP flags（+0x18）を読み既定 `vm=2,lm=1` で `D3DRS_EMISSIVEMATERIALSOURCE(0x94)=MATERIAL`, `AMBIENTMATERIALSOURCE(0x93)=COLOR1`, `DIFFUSEMATERIALSOURCE(0x91)=COLOR1`, `LIGHTING(0x89)=1` を設定する（= 頂点色を ambient+diffuse の material source に差替え、照明・テクスチャに乗算変調。加算 emissive ではない。mode1 は emissive 差替え、mode0 は無視）。描画/シェーダ分岐 `0x855240` は `colors ptr(+0x24)!=0` を Vc 引数として `0x852470` に渡し `..._Vc` シェーダを選ぶ。VCP は modern 4,659 ブロック（vm 2:4,558 /1:52 /0:49、lm 1:4,554 /0:105; Flags 全件0x0000）、色ありで VCP なし 885 ファイル（nif.xml 既定 2/1）。
- 陰性対照: **PASS**。体部 10 ファイル全 15 shape（khajiittail 等）が colors=0 / normals=1 / uv=1 の `NiTriShapeData`、頭部 4 種も colors=0、装備 `steel\m\cuirass.nif` shape28 data31 は colors=1（17,488 B）+ VCP、`ebony\m\cuirass.nif` 全 shape colors=1、`iron\m\cuirass.nif` 全 shape colors=0。法線無し 247 shape/143 ファイル（体部・頭部・装備 0）、UV 無し 302 shape/143 ファイル（体部・頭部・装備 0）、未参照衝突用 `NiTriStripsData` 6,608 ブロックを実測・区別。
- 停止条件:
  - **独自圧縮: 非該当**。全 modern data（40,328 ブロック、うち描画 shape 33,776）で Compress Flags=0、生 f32/u16、量子化なし。独自圧縮の定義を書く必要はない。
  - **頂点色演算が読めない: 非該当（停止せず）**。固定機能マテリアルソース設定 `0x776880`、D3DCOLOR パック `0x7774C0`/`0x766880`、FVF 構築 `0x776DD0`/`0x766880`、Vc シェーダ選択 `0x855240`→`0x852470` を VA と CFA で読めた。ただし SDP シェーダバイトコード内の乗算命令そのものは未確認（§未確認）。

---

## 未確認

- **SDP シェーダ（.sdp）内の頂点色演算式**: exe の固定機能マテリアルソース設定、Vc シェーダ選択、D3DCOLOR パックは確定だが、`Data\Shaders\shaderpackage001..019.sdp` の DX9 シェーダバイトコードを逆アセンブルして `mul`/`add` 命令を直接確認していない [未確認]。exe 側の D3DRS 設定と port GLSL（`skinning_shader.h:78` の乗算）で演算は推定可能だが、シェーダ命令列の一次証拠は未取得。
- **法線再計算 `0x738110`/`0x732F80` の呼出元**: loader からの直接呼出はないことを確認したが、描画/衝突/アニメーションのどこから vtable +0x54 が呼ばれるか未特定。法線無し 247 shape が描画時に再計算されるのか、法線不要シェーダで描かれるのか未確認 [未確認]。
- **`0x776880` の第 3 引数プロパティの厳密クラス名**: flag bit3 / bits4-5 の読み方が `NiVertexColorProperty` と一致し、save/load とも整合するが、第 3 引数（`[prop+0x18]>>1 &7` を扱う別プロパティ）のクラス名は未同定 [部分確定]。
- **旧版 650 NIF の詳細属性**: version 10.x/4.x はレイアウト差（prefix=4、Keep/Compress なし等）のため本詳細走査から除外。旧版の法線無し等は `nif-core` GEOM 概数（normals=0 28 個）のみ [部分確定]。
- **`NiVertexColorProperty` の mode 例外 105 ブロックの描画差**: vm=0/1、lm=0 が実在するが、その見た目・シェーダ経路への影響は未検証 [未確認]。
- **exe が色 >1.0 をクランプしない件**: `FUN_007774C0` にクランプが見当たらないため、>1 の頂点色で 8-bit オーバーフローし得るが、実機描画結果は未検証 [推測]。
- **旧版の版境界**: exe の Keep/Compress 版境界は `0x0A000110`（条件 `0xa00010f < ver`）で nif.xml の `10.1.0.0` と食い違う。Has Triangles/Points の版境界を含め、実データに該当版がないため両方正しさは未検証 [部分確定]。

---

## 次

- **#293 以降の読み込み実装への示唆**（本レーンは read-only のため実装しない）:
  1. `NiTriShapeData` / `NiTriStripsData` の共通部は Group ID → Num Vertices → Keep/Compress → Has Vertices → Vertices → Data Flags → Has Normals → Normals(+Tangents/Bitangents if df&0x1000) → Bounding Sphere → Has Vertex Colors → Vertex Colors → UV Sets → Consistency → Additional Data の順で、テール型別に読む。`Data Flags & 0x3f` は UV セット数（描画データは 0/1 だが衝突データは 7 まで）、`& 0xf000` は normals 配列の 3 倍長条件。`Compress Flags` は全件 0 で圧縮解除不要。
  2. `NiTriStripsData` は `num_strips` を 1 と仮定せず、各 `Strip Lengths[ns]` を読み `sum(L)` 点を読む。三角形展開は exe `0x732F80`/`0x719D40` と同じ even `(p[j],p[j+1],p[j+2])` / odd `(p[j],p[j+2],p[j+1])` とし、**縮退三角形（同 index を 2 つ以上含む）はスキップ**することを推奨（現行 `nif-core::append_strip_triangles` は全 L-2 個を出すため、縮退除去分だけ index 数が減る。見た目同一・約 50% が縮退）。`Num Triangles` は暗黙三角形数で実非縮退数ではないので検証に使う場合は `nt + 2*ns == sum(L)` と `nondeg` を別に数える。
  3. 属性型は f32 生値（pos/normal/color4/uv2）を保持し、現行 port の alpha 落とし（`mesh_builder.cpp` / `mesh.h`）と `DEFAULT_NORMAL=[0,0,1]` 固定に注意。exe は欠落属性を NULL とし描画側で成分を落とす／`0x728280`+`0x732F80`/`0x738110` の再計算関数を持つので、既定 (0,0,1) を使うか再計算するかは明示的な選択にする。法線無しは 247 shape/143 ファイル（fire/fx・LOD・arch 等）、UV 無しは 302 shape/143 ファイル実在（体部・頭部・装備は 0）。
  4. 頂点色は RGBA f32×4 を読み、GPU へは `(a<<24)|(r<<16)|(g<<8)|b`（×255 round）の 4 B D3DCOLOR 相当。描画では `NiVertexColorProperty`（flags u16 at +0x18、`vertex_mode=(flags>>4)&3`、`lighting_mode=(flags>>3)&1`）の既定 2/1 を「ambient+diffuse を頂点色に差替え（乗算変調）、emissive はマテリアル」と解釈して扱う。現行 port は VCP を未パース（`walk.rs` skip）で `skinning_shader.h` が常に `texColor.rgb*(ambient+diffuse)*vColor` で乗算しており、vm=0/1・lm=0 例外や非スキニング経路の整合は要検討。色ありで VCP なし 885 ファイルは既定 2/1 扱い。
  5. 回帰テストの実データ候補: `khajiittail.nif` blk6（NiTriShapeData, nv145/nt248, normals/uv あり, colors なし, offsets §1.2）、`middlechair01.nif` blk14（NiTriStripsData, nv577/nt1050/L1052, colors+uv, 縮退494/非縮退556, offsets §1.3）と blk4（衝突用, uv_sets=0, 縮退115/非縮退64）、`steel\m\cuirass.nif` blk31（colors=1 1093×16 B + VCP blk30, vm2/lm1）、`headhuman.nif` blk5（colors=0, nv1275/nt2402）、`xivilai.nif` blk8（tangent bit 0x1001, nv5194, normals の後 124,656 B）、`landscape\lod\255242.00.-32.32.nif` blk1（has_normals=0, nv15/nt32）、`stonewallcurve01m.nif` blk3（ns=4, lens=[4,4,4,4]）。未参照の衝突用 `NiTriStripsData` 6,608 ブロックは描画対象に混ぜない。
  6. 旧版 NIF を扱う場合は `prefix=4`、Group ID/Additional Data/Keep・Compress/Has Triangles・Has Points の版分岐を実装すること（詳細レイアウトは本レーンの 20.x 測定をそのまま適用できない）。

---

## 停止条件の該当

- **独自圧縮: 該当なし**（全 modern data で Compress Flags=0x00、生 f32/u16、量子化なし）。
- **頂点色演算が読めない: 該当なし（停止せず）**（exe 固定機能マテリアルソース設定 `0x776880`、D3DCOLOR パック `0x7774C0`/`0x766880`、FVF 構築 `0x776DD0`、Vc シェーダ選択 `0x855240`→`0x852470` を VA 付きで確認。SDP バイトコード命令列のみ未確認として §未確認に記載）。
