id: v1045
title: v1045 — #254 bhkPackedNiTriStripsShape の engine 側 hkShapeCollection 生成経路（20.0.0.5 実検体）
claim: 20.0.0.5 の実検体 ruinsroomfloora01 / ruinshallnxfloora01 で、engine の hkPackedNiTriStripsData read（slot7 0x8C4ED0）は NumTriangles→Triangles→NumVertices→Vertices→NumSubShapes(ushort)→SubParts を版分岐なしで読み、data block 110B・shape block 56B として消費する（nif.xml/walker の data 96B + shape 70B とは帰属が異なるが合計 166B は同じ）。bhkPackedNiTriStripsShape の read（slot7 0x8C57E0）は helper（0x30B）を作り RadiusCopy/ScaleCopy を helper へ読み DataRef を queue、post-load（slot8 0x8C56E0）が Data を helper+4 に解決した後 base post-load 0x89D6C0 が slot28 0x8C5340(helper) を呼び、inner hkPackedNiTriStripsShape（vtable 0xA9940C、0x40B）を 0x8C48A0 で構築して [shape+8] に設定し helper を解放する。inner が hkShapeCollection 実装で、slot8=先頭 key 0、slot9 0x8C4A70=next key（(subpartIndex<<24)|triangleIndex）、slot10 0x8C4AD0=triangle から hkNormalTriangleShape（vtable 0xA99384）を生成、slot11 0x8C4C70=subpart の HavokFilter 参照、slot2=type 0x10、slot3 0x8C4CA0=AABB。save（slot10 0x8C5860）は 8A2610→89D7B0 で helper 生 0x20B（+4 が Data pointer、+0xC が未初期化）を書き、fixture の Unused01/Unused02 はその残りと整合する。
status: confirmed
kind: 確定
targets: 0x8C4ED0, 0x8C4840, 0x31D, 0x37D, 0x38B, 0x38F, 0x397, 0x3BF, 0x228, 0x288, 0x296, 0x14000005, 0xA993BC, 0x8C57E0, 0x8A25C0, 0x89D650, 0x7008A0, 0x8C53F0, 0x564C90, 0x8C5827, 0x8C56E0, 0x712A20, 0x7124A0, 0x75FA90, 0x89D6C0, 0x8A2600, 0x8C5340, 0x8C48A0, 0x89D730, 0x89D400, 0x8A26C0, 0x89D430, 0x89D720, 0x8C61A0, 0x8C5860, 0x8A2610, 0x89D7B0, 0xA9945C, 0xA9940C, 0xA99384, 0x8C4830, 0x8C4CA0, 0x8C4A70, 0x8C4AD0, 0x8C4C70, 0x6F7070, 0x8C5030, 0x8C5A70, 0x8A2950, 0x8A26F0, 0x8B6550, 0x8B5E20, 0x8C5300, 0x89D610, 0x8C5430, 0x8A2760, 0xBA7D74, 0xB258F4, 0xB2E988, 0xA7ED5C, 0x02EE6EA0, 0x02E9AFB8, 0xCDCDCDCD
evidence: 確定(命令), 確定(データ), 部分確定, 推測, 未確認
created: 2026-12-29
split: none
claims:
  - {target: 0x8C4ED0, status: hypothesis, text: "- `hkPackedNiTriStripsData` の read は vtable `0xA993BC` slot7 `0x8C4ED0`。`[data+8]` NumTriangles (u32) の直後に NumTriangles×20B の TriangleData、`[data+0xC]` NumVertices (u32) の直後に NumVertices×12B の頂点、`[data+0x10]` NumSubShapes (u16) の直後に NumSubShapes×12B の hkSubPartData を読む（版ゲートなし、subpart は常に 12B）。object は `8C4840` が 0x20B 確保し、各配列を `[data+0x14]`（Triangles）/`[data+0x18]`（Vertices）/`[data+0x1C]`（SubParts）へ格納する。`[確定(命令)]`"}
  - {target: 0x31D, status: hypothesis, text: "- 検体 `ruinsroomfloora01.nif`（version `0x14000005`、blocks 14、block3=`hkPackedNiTriStripsData`、block4=`bhkPackedNiTriStripsShape`）の data block は 0x31D 開始: NumTriangles=2（0x31D）、NumVertices=4（0x349）、NumSubShapes=1（0x37D の `01 00`）、subpart 0x37F..0x38A の 12B は `01 00 00 00 04 00 00 00 00 00 00 00`（HavokFilter=1 / NumVertices=4 / Material=0）、data は 0x38B で終わる（0x38B-0x31D=110B）。`[確定(データ)]`"}
  - {target: 0x38B, status: hypothesis, text: "- 同検体の shape block は 0x38B 開始の 56B（0x3C3 終端）: 0x38B UserData=0、0x38F Unused01=0x02EE6EA0、0x393 Radius=0.1、0x397 Unused02=0xCDCDCDCD、0x39B Scale=(1,1,1,0)、0x3AB RadiusCopy=0.1、0x3AF ScaleCopy=(1,1,1,0)、0x3BF DataRef=3（block3 の data を指す）。`ruinshallnxfloora01.nif` も同型: block2 data は 0x228 開始 110B（NumTriangles=2, NumVertices=4, NumSubShapes=1 at 0x288, subpart 0x28A..0x295）、block3 shape は 0x296 開始 56B、Unused01=0x02E9AFB8、Unused02=0xCDCDCDCD、DataRef=2。`[確定(データ)]`"}
  - {target: 0x14000005, status: hypothesis, text: "- engine の消費は data 110B + shape 56B で、nif.xml の `until=\"20.0.0.5\"` 前提（data 96B = NumSubShapes なし、shape 70B = 先頭に NumSubShapes+SubParts）とはバイトの帰属が異なる。両者合計は 166B で等しく、NIF 20.0.0.5 にブロック size 表はないため後続ブロック境界は一致する。`[確定(命令)][確定(データ)]`"}
  - {target: 0x8C57E0, status: hypothesis, text: "- `bhkPackedNiTriStripsShape` の read は vtable `0xA9945C` slot7 `0x8C57E0`。冒頭で slot29 `8C5640` により helper（0x30B、ctor `8C5580`）を取得して保持し、`8A25C0`（bhkShape base read）を呼ぶ。base read は `89D650` → `7008A0`（`[stream+0xD8]` が 0x05000006 以上 0x0A010072 未満のときだけ追加 4B を読む版ゲート。20.0.0.5 は skip）→ slot27 `8C53F0` の順。`[確定(命令)]`"}
  - {target: 0x8C53F0, status: hypothesis, text: "- slot26 `564C90` は 0x20 を返し、slot27 `8C53F0` は malloc(0x20) したバッファへ 0x20B read して free する（破棄）。20.0.0.5 では shape block 先頭 0x38B..0x3AA の UserData/Unused01/Radius/Unused02/Scale が読み捨てられる。`[確定(命令)]`"}
  - {target: 0x8A25C0, status: hypothesis, text: "- `8A25C0` は `89D650` の後、slot29 `8C5640` で helper を取得し、`helper[0] >= 0x1F` なら 0 に丸め、`[shape+0x10] = helper[0]`、`helper[0] = 0` を設定して終わる。20.0.0.5 では helper[0] は ctor `8C5580` の 0 のままなので `[shape+0x10]` は 0。`[確定(命令)]`"}
  - {target: 0x8C5827, status: hypothesis, text: "- `8C57E0` は `8A25C0` の後、helper があれば stream から 4B を `helper+8`（RadiusCopy）へ、16B を `helper+0x10`（ScaleCopy）へ読み、最後に `712A20(stream)` で 4B の DataRef を読み出して `[stream+0x224]` のキューへ積む。`[確定(命令)]`"}
  - {target: 0x8C56E0, status: hypothesis, text: "- slot8 `8C56E0`（post-load）は slot29 で helper を取得し、`7124A0(stream)` で DataRef キューから 1 件取り出して `[stream+0x1F0][idx]` の実体へ解決し、`75FA90(helper+4, resolved)` で helper+4 の参照付きポインタへ格納（旧値 release / 新値 AddRef）。その後 `8A2600`（jmp `89D6C0`）を呼ぶ。`[確定(命令)]`"}
  - {target: 0x89D6C0, status: hypothesis, text: "- base post-load `89D6C0` は `68F970`（`ret 4` スタブ）の後、`[this+0xC] != 0` なら `[this vtable+0x70]`（slot28）を引数 `[this+0xC]` で呼ぶ。これがロード経路での slot28 `8C5340` 呼び出し点（もう 1 つは copy 経路 `89D610`）。`[確定(命令)]`"}
  - {target: 0x8C5340, status: hypothesis, text: "- slot28 `8C5340(helper)` は helper が null なら即刻 return。非 null なら `[0xBA7D98]` の allocator vtable+0x10 で 0x40B を確保（word[+4]=0x40）、`8C48A0(inner, helper)` で inner `hkPackedNiTriStripsShape` を作り、slot19 `89D730` で `[shape+8]=inner` に設定する。`89D730`→`89D400` は旧 inner の slot20(0) 呼び出し→`[shape+8]=inner`→slot20(1) 呼び出しで、slot20 `8A26C0`→`89D430` が inner+8 の owner を shape にし inner+6 の refcount を加減する（ここで内部 refcount は 2 になる）。続いて `8C5340` は確保したローカル参照を 1 減らし（1 が残る）、slot31 `89D720`→slot25 `8C61A0(this, 1)` で helper を解放する（helper+4 の Data 参照解放、helper メモリ free、`[shape+0xC]=0`）。`[確定(命令)]`"}
  - {target: 0x8C48A0, status: hypothesis, text: "- inner ctor `8C48A0(inner, helper)` は `9156C0` で初期化（word[+6]=1、[+8]=0、byte[+0xC]=0）した後 vtable を `0xA9940C` に設定。helper から Data pointer（helper+4 → inner+0x10、refcount 管理付き）、Radius（float helper+8 → inner+0x30）、Scale（vec4 helper+0x10 → inner+0x20）をコピーする。`[確定(命令)]`"}
  - {target: 0xA9945C, status: hypothesis, text: "- `bhkPackedNiTriStripsShape`（vtable `0xA9945C`、RTTI `.?AVbhkPackedNiTriStripsShape@@`、ctor `8C5210` が 0x14 バイト確保）の field は +8 inner `hkPackedNiTriStripsShape*`、+0xC helper*、+0x10 bhkShape UserData。ロード完了後は `[shape+8]` に inner、+0xC は 0 になる。`[確定(命令)]`"}
  - {target: 0x8C5860, status: hypothesis, text: "- 保存は slot10 `8C5860`。`8A2610`→`89D7B0` が slot29 で helper を取り直し（inner があれば `8C5640` が `8C5110`→`8C4950` で helper を inner から再構築）、`[helper]=[shape+0x10]` を代入したうえで slot26（0x20）バイトを helper の生バイトとして stream へ書く。続けて `8C5860` が inner+0x30 の RadiusCopy 4B、inner+0x20 の ScaleCopy 16B、inner+0x10 の DataRef を書く。`[確定(命令)]`"}
  - {target: 0x89D7B0, status: hypothesis, text: "- helper 生バイト 0x20B の内訳は +0=[shape+0x10]、+4=Data object pointer、+8=Radius float、+0xC=未初期化 dword、+0x10=Scale vec4。`8C5580` は +0xC を初期化しない。`ruinsroomfloora01` の Unused01=0x02EE6EA0 / Unused02=0xCDCDCDCD、`ruinshallnxfloora01` の Unused01=0x02E9AFB8 / Unused02=0xCDCDCDCD は保存時生 helper 書出（+4 が実行時ヒープポインタ、+0xC が未初期化値 0xCDCDCDCD）と整合する。`[部分確定]`（実行時保存の直接観測は未実施）"}
  - {target: 0xA9940C, status: hypothesis, text: "- inner `hkPackedNiTriStripsShape`（vtable `0xA9940C`、RTTI `.?AVhkPackedNiTriStripsShape@@`）の vtable slot: 0 `8C5030`（削除 dtor→`8C49C0`）、2 `8C4830`（戻り値 0x10）、3 `8C4CA0`（AABB 計算）、8 `6F7070`（`xor eax,eax; ret` = 先頭 key 0）、9 `8C4A70`（next key）、10 `8C4AD0`（child shape 生成）、11 `8C4C70`（subpart 検索）。slot1 `9156A0` と 4-7 `9159D0/9156E0/915AE0/915670` は未解析。`[確定(命令)]`"}
  - {target: 0x8C4A70, status: hypothesis, text: "- inner slot9 `8C4A70(key)` は next key を返す。key は `(subpartIndex << 24) | triangleIndex`。`(key & 0xFFFFFF) + 1 >= [data+8]`（NumTriangles）なら `0xFFFFFFFF`。そうでなければ次 triangle の先頭 index（triangle+0 の u16）と `[data+0x1C]`（subpart 配列、stride 12B）の `+4` NumVertices の累計（subpart 0..current）を比較し、超えていれば subpartIndex を +1 する。`[確定(命令)]`"}
  - {target: 0x8C4AD0, status: hypothesis, text: "- inner slot10 `8C4AD0(key, out)` は child `hkNormalTriangleShape`（vtable `0xA99384`、RTTI `.?AVhkNormalTriangleShape@@`）を out に構築して返す。`[out+0]=0xA99384`、word[+6]=1、`[out+8]=0`、`f32[out+0xC]=f32[inner+0x30]`、`[out+0x10/+0x20/+0x30]` へ triangle の 3 頂点 index（triangle+0/+2/+4 の u16）で引いた data 頂点（`[data+0x18]`、stride 0xC）を 3 つ、`[out+0x40]` へ triangle の normal（triangle+8 の 12B）をコピーする。inner+0x20 の Scale.x が 1.0 でなければ 3 頂点に Scale vec4 を乗算する。`[確定(命令)]`"}
  - {target: 0x8C4C70, status: hypothesis, text: "- inner slot11 `8C4C70(key)` は `key>>24` を subpart index として `[data+0x10]`（NumSubShapes u16）と比較し、範囲内なら `[data+0x1C] + idx*12` の先頭 dword（HavokFilter）を返す。範囲外は 0。`[確定(命令)]`"}
  - {target: 0x8C4CA0, status: hypothesis, text: "- inner slot3 `8C4CA0(inner, extraRadius, aabbOut)` は `[data+0x18]` の頂点配列（NumVertices=`[data+0xC]`、stride 0xC）を inner+0x20 の Scale で乗算し、min/max を取る。最後に inner+0x30 の Radius と引数 extraRadius の和で AABB を全軸方向に膨張させる。初期値は `0xA99378`=+3.4e38 / `0xA3B888`=-3.4e38。`[確定(命令)]`"}
  - {target: 0x8C5A70, status: hypothesis, text: "- outer slot36 `8C5A70` は data の NumSubShapes（`[data+0x10]`）ごとに三角形/頂点から NiTriShape（ctor `7174B0`、vtable `0xA7ED5C`）を構築し、subpart の Material（subpart+8）を `8A2730` で色テーブル `0xB2E988` に引く。各生成物は slot38 `8A2950` と引数オブジェクトの slot33（vtable+0x84）へ渡され、デバッグ表示経路。`[確定(命令)]`"}
  - {target: 0x8A26F0, status: hypothesis, text: "- outer slot33 `8A26F0` は `[this+8]`（inner）が non-null なら `8B6550(inner, arg+4 の float, arg)` を呼び 0 を返す（inner なしは 1）。`8B6550` は `8B5E20`（vtable slot2 の type 0x10 を含む shape AABB 分岐）でサイズを取り、`[arg]` の float と `[arg+0x10..0x4F]` の 0x50B 構造体へ変換を書く。`[確定(命令)]`"}
  - {target: 0x89D610, status: hypothesis, text: "- base copy `89D610(this, dest, ...)` は `700770` の後、`this->slot29` の helper を `dest->slot28` に渡して dest の inner を構築し、`this->slot25(1)` で source helper を解放する。slot28 は post-load `89D6C0` とこの copy 経路の 2 系統から呼ばれる。`[確定(命令)]`"}
  - {target: 0x8A2950, status: hypothesis, text: "- outer slot38 `8A2950` は `[this+0x10]`（shape UserData、load 時 0..0x1E に clamp されるが 20.0.0.5 では 0）を `0xB2E988` の 3 float 色テーブル（31 色）へ 12B ストライドで引き、0x5C バイトのデバッグ表示オブジェクトを生成して引数へ `405680` で登録する。`[0xBA7D74]` が 0 なら即 return する。`[確定(命令)]`"}
  - {target: 0x8C5430, status: hypothesis, text: "- outer slot35 `8C5430` は `8A2760` へ jmp し、引数構造体の +0x10/+0x14/+0x18 の 3 float を `0xB258F4/F8/FC`（実測 1.0,1.0,1.0）と比較し、全て等しければ 1 を返す。`[確定(データ)][確定(命令)]`"}
  - {target: 0x8C4830, status: hypothesis, text: "- inner slot2 `8C4830` は 0x10 を返す（shape type 値）。`8B5E20` は vtable+8 の戻り値から 2..0x19 の jump table で AABB 計算分岐を選ぶ。`[確定(命令)]`"}
  - {target: 0x8C5030, status: hypothesis, text: "- inner deleting dtor `8C5030` は `8C49C0` を呼び、`[esi+4]` 非 0 のとき allocator `0xBA7D98` の vtable+0x14 で解放する。`8C49C0` は vtable を `0xA9940C` に戻し、inner+0x10 の Data 参照を release する。`[確定(命令)]`"}
  - {target: 0x8C56E0, status: hypothesis, text: "- 20.0.0.5 のロード順序まとめ: ①data `8C4ED0`（Triangles→Vertices→SubParts を 110B）→ ②shape slot7 `8C57E0`（helper 作成→base read で 0x20B 破棄→RadiusCopy/ScaleCopy を helper へ→DataRef を queue）→ ③shape slot8 `8C56E0`（DataRef を解決し helper+4 へ→`8A2600`）→ ④`89D6C0`→slot28 `8C5340(helper)`（inner 生成→`[shape+8]`、helper 解放）。`[確定(命令)]`"}
  - {target: 0x14000005, status: hypothesis, text: "- 既存 `rust/crates/nif-core/src/walk.rs:2096-2157` は 20.0.0.5 以下で `hkPackedNiTriStripsData` を 96B（SubParts なし）、`bhkPackedNiTriStripsShape` を 70B（先頭に NumSubShapes+SubParts）として計測する。engine の read 順は data に SubParts を含めるため、walker のコメント（`walk.rs:2098-2101`, `2140-2141`）および `nif.xml:3195-3196` / `3968-3969` の版境界の帰属は engine 実装と不一致。ブロック総長は一致するため後続オフセットは変わらないが、SubParts の帰属先を walker/block reader が読む場合は注意。`[確定(命令)]`"}
値表: claims.tsv#5909-5937, targets.tsv

# v1045 — #254 bhkPackedNiTriStripsShape の engine 側 hkShapeCollection 生成経路

計測日: 2026-12-29。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
検体: `docs/evidence/fixtures/havok/ruinsroomfloora01.nif`（1926B）、`docs/evidence/fixtures/havok/ruinshallnxfloora01.nif`（1773B）。どちらも `Gamebryo File Format, Version 20.0.0.5`、version u32 `0x14000005`、BSVER 11、blocks 14。
参照: `/tmp/opencode/objdump_text.txt`（`.text` 逆アセンブル）、`tmp/re/v779_bhk_residuals.md`、`tmp/re/w_havok_fixture_1070.md`、`tmp/re/v1043_combat_magic_formula_audit.md`、`rust/crates/nif-core/src/walk.rs:2096-2157`、`/mnt/d/re/nifxml/nif.xml`。

## 1. 結論

- 20.0.0.5 の実検体で、engine の `hkPackedNiTriStripsData` read（vtable `0xA993BC` slot7 `0x8C4ED0`）は **Triangles → Vertices → SubParts をすべて data block 側で読む**（110B）。`bhkPackedNiTriStripsShape` read（vtable `0xA9945C` slot7 `0x8C57E0`）は **UserData から始まる 56B** を読む。nif.xml / walker の `data 96B + shape 70B` とはバイトの帰属が異なるが、合計 166B と後続ブロック境界は一致する。
- ロードは `read`（slot7）と `post-load`（slot8）の 2 段: slot7 は helper（0x30B）に RadiusCopy/ScaleCopy を読み DataRef を queue し、slot8 が Data を解決した後、base post-load `0x89D6C0` が **slot28 `0x8C5340(helper)`** を呼んで inner `hkPackedNiTriStripsShape`（vtable `0xA9940C`、0x40B）を生成し `[shape+8]` に設定、helper を解放する。
- inner が engine の `hkShapeCollection` 実装本体: 先頭 key 0（slot8 `6F7070`）、next key（slot9 `8C4A70`）、child shape 生成（slot10 `8C4AD0` → child `hkNormalTriangleShape` vtable `0xA99384`）、subpart の HavokFilter 参照（slot11 `8C4C70`）、type 0x10（slot2 `8C4830`）、AABB 計算（slot3 `8C4CA0`）。
- save（slot10 `0x8C5860`）は `8A2610`→`89D7B0` で helper 生 0x20B を書く。fixture の `Unused01`（0x02EE6EA0 / 0x02E9AFB8）と `Unused02`（0xCDCDCDCD）は、helper+4 の Data ポインタと helper+0xC の未初期化値がそのまま漏出したものと整合する（`[部分確定]`）。

## 2. 検体の実バイト（data 110B / shape 56B）

`ruinsroomfloora01.nif` のヘッダ: `version=0x14000005`, endian=1, user=11, numBlocks=14, numBlockTypes=14, numGroups=0。ブロック列は `0:NiNode 1:BSXFlags 2:NiStringExtraData 3:hkPackedNiTriStripsData 4:bhkPackedNiTriStripsShape 5:bhkMoppBvTreeShape 6:bhkRigidBodyT 7:bhkCollisionObject ...`。

```text
ruinsroomfloora01.nif
  0x31D: 02 00 00 00        NumTriangles = 2
  0x321..0x348: 2 x TriangleData(20B)
      Triangle = u16 x3 (0x321: 03 00 02 00 01 00), Welding Info u16 (0x327: cd cd),
      Normal 12B (0x329: 00 00 00 00 00 00 00 00 ff ff 7f 3f)
  0x349: 04 00 00 00        NumVertices = 4
  0x34D..0x37C: 4 x Vector3(12B)
  0x37D: 01 00              NumSubShapes = 1
  0x37F..0x38A: hkSubPartData 12B = 01 00 00 00 | 04 00 00 00 | 00 00 00 00
      (HavokFilter=1, NumVertices=4, Material=0)
  0x38B: 00 00 00 00        UserData = 0
  0x38F: a0 6e ee 02        Unused01 = 0x02EE6EA0
  0x393: cd cc cc 3d        Radius = 0.1
  0x397: cd cd cd cd        Unused02 = 0xCDCDCDCD
  0x39B..0x3AA: Scale = (1,1,1,0)
  0x3AB: cd cc cc 3d        RadiusCopy = 0.1
  0x3AF..0x3BE: ScaleCopy = (1,1,1,0)
  0x3BF: 03 00 00 00        DataRef = 3 (block3 = hkPackedNiTriStripsData)
  0x3C3: 次ブロック開始
```

`ruinshallnxfloora01.nif` も同じ構造（data 0x228 開始 110B、NumSubShapes=1 は 0x288、subpart 0x28A..0x295、shape 0x296 開始 56B、Unused01=0x02E9AFB8、Unused02=0xCDCDCDCD、DataRef=2 = block2）。

engine の read 順（`8C4ED0` → `8C57E0`）と照合すると:

| ブロック | engine 開始 | engine 長 | nif.xml/walker 長 | 差の帰属 |
|---|---:|---:|---:|---|
| data | 0x31D | 110B | 96B | NumSubShapes(2B)+SubParts(12B) が data 末尾 |
| shape | 0x38B | 56B | 70B | 先頭 14B が nif.xml では shape 所属 |

両案とも合計は 166B で、次ブロックは 0x3C3 のまま。NIF 20.0.0.5 はブロック size 表を持たない（`rust/crates/nif-core/src/header.rs` のヘッダ読取は block type index と numGroups の直後が block0）ため、境界計算には影響しないが、**SubParts は engine では `hkPackedNiTriStripsData` のフィールド**（`[data+0x10]` u16、`[data+0x1C]` 配列）である。

## 3. ロード経路（slot7 → slot8 → slot28 → inner）

### 3.1 `hkPackedNiTriStripsData` read `0x8C4ED0`（vtable `0xA993BC` slot7）

`8C4840` が 0x20B を確保して ctor `7005D0` + vtable `0xA993BC` を設定。`8C4ED0` は:

1. `[data+8]` = u32 NumTriangles（`8C4F1F`）、`NumTriangles*20` を `401F00` で確保して `[data+0x14]` に保存し、`read(dest, NumTriangles*20)`（`8C4F3B..8C4F59`）。
2. `[data+0xC]` = u32 NumVertices（`8C4F7B`）、`NumVertices*12` を確保して `[data+0x18]`、`read(NumVertices*12)`（`8C4F9A..8C4FB8`）。
3. `[data+0x10]` = u16 NumSubShapes（`8C4FC0..8C4FD9`）、`NumSubShapes*12` を確保して `[data+0x1C]`、`read(NumSubShapes*12)`（`8C4FF5..8C5016`）。
4. 戻る（`8C5022 ret 4`）。版分岐は無い（20.0.0.5 でも subpart は 12B 固定）。

### 3.2 `bhkPackedNiTriStripsShape` read `0x8C57E0`（vtable `0xA9945C` slot7）

- `8C57E7..8C57F4`: `[vtable+0x74]` = slot29 `8C5640(this, &local)` を呼び、helper（0x30B）を作成/取得して保持する。ctor は `8C5580`（+0=0、+4=0、+8=0.0、+0x10..+0x1F=1.0、+0xC は未初期化）。
- `8C57FF`: `8A25C0(this, stream)`（bhkShape base read）:
  - `89D650` → `7008A0(this, stream)`: `[stream+0xD8]` を 0x05000006 と 0x0A010072 で比較し、その範囲の時だけ 4B を読んで `712550` で参照解決し slot18（vtable+0x48）へ渡す。20.0.0.5 の `0x14000005` は範囲外なので skip（`7008B4 jb` / `7008BB jae`）。
  - `89D650` → slot27 `8C53F0(this, stream)`: slot26 `564C90` が 0x20 を返し、malloc(0x20) → `read(0x20)` → free。**shape ブロック先頭 0x20B（UserData/Unused01/Radius/Unused02/Scale）は破棄**。
  - `8A25D2..8A25F5`: slot29 `8C5640` を再び呼び、helper があれば `helper[0] >= 0x1F` → 0、`[shape+0x10] = helper[0]`、`helper[0] = 0`。
- `8C5804..8C5844`: helper があれば reader vtable+4 で 4B → `helper+8`（RadiusCopy）、16B → `helper+0x10`（ScaleCopy）。
- `8C5849..8C584B`: `712A20(stream)` が stream から 4B DataRef を読み、`[stream+0x224]` の queue に積む（`712A20` は read 4B 後、`[stream+0x228]` と比較して容量拡張し `[stream+0x224] + count*4` に書き込む）。

### 3.3 slot8 `0x8C56E0`（post-load）→ base post-load `0x89D6C0` → slot28 `0x8C5340`

- `8C56E0`: slot29 で helper を取得（`8C56F2`）。helper があれば `7124A0(stream)`（queue から 1 件取り出し `[stream+0x1F0][idx]` で実体解決）→ `75FA90(helper+4, resolved)`（参照付きポインタ代入）。
- `8C5711`: `8A2600` を call。`8A2600` は `jmp 89D6C0`（`8A2600: e9 bb b0 ff ff`）。
- `89D6C0`: `68F970`（`ret 4`）の後、`[this+0xC]`（helper）≠ 0 なら `[this vtable+0x70]`（slot28）を helper を引数に呼ぶ。`89D6D7: mov eax,[edx+0x70]` → `89D6DC: call eax`。
- `8C5340(helper)`: helper が null なら return（`8C5369..8C536B`）。非 null:
  1. `[0xBA7D98]` の vtable+0x10 で 0x40 バイト確保（引数 `push 0x24`, `push 0x40`）、`word [eax+4]=0x40`。
  2. `8C48A0(inner, helper)` → inner 構築（下記）。
  3. slot19 `89D730(this, inner)` → `89D400`: 旧 inner があれば slot20 `8A26C0(this,0)`（旧 inner+8=0、旧 refcount--）、`[this+8]=inner`、slot20 `8A26C0(this,1)`（inner+8=this、inner+6 refcount++）。`8A26C0` は末で `89D430` に jmp し `word [inner+4] != 0` の時だけ `word [inner+6]` を加減する（0 で削除 dtor）。
  4. `8C53AC..8C53C9`: ローカル参照を 1 減（ctor で 1、slot19 で 2 → 1 に戻る）。0 なら削除 dtor。
  5. `8C53CB..8C53D3`: slot31 `89D720(this, helper)`。`89D720` は `[esp+4]` を 1 に上書きして `jmp [vtable+0x64]`（slot25 `8C61A0`）する。`8C61A0(this, 1)` は `[this+0xC]`（helper）があれば helper+4 の参照を解放、アロケータ `0xB02020` の `401E40` で helper メモリを free、`[this+0xC]=0`。
- `8C48A0(inner, helper)` の内容（`8C48A0..8C494B`）: `9156C0` が word[+6]=1、[+8]=0、byte[+0xC]=0、vtable `0xA9ABF4` を設定 → vtable `0xA9940C`。helper+4 の Data を inner+0x10 へ参照付きでコピー、`helper+8` f32 → `inner+0x30`、`helper+0x10` vec4 → `inner+0x20`。

### 3.4 copy 経路の slot28

`89D610(this, dest, ...)` は `700770` の後、`this->slot29` の helper を `dest->slot28` に渡して dest の inner を生成し、`this->slot25(1)` で source helper を解放する（`89D623..89D646`）。slot32 `8C5300` は helper の scale xyz（arg2+0x10..0x18）を更新して `8A2670`→`89D610` を呼ぶ。

## 4. inner `hkPackedNiTriStripsShape`（vtable `0xA9940C`）

### 4.1 vtable slot 一覧

| slot | offset | 関数 | 役割 |
|---:|---:|---|---|
| 0 | +0x00 | `8C5030` | 削除 dtor（`8C49C0` を呼び、`[+4]` 非0なら allocator vtable+0x14 で解放） |
| 1 | +0x04 | `9156A0` | 未解析 |
| 2 | +0x08 | `8C4830` | `mov eax,0x10; ret`（shape type 0x10） |
| 3 | +0x0C | `8C4CA0` | AABB（頂点×Scale、min/max、radius+extraRadius で膨張） |
| 4-7 | +0x10..+0x1C | `9159D0`, `9156E0`, `915AE0`, `915670` | 未解析 |
| 8 | +0x20 | `6F7070` | `xor eax,eax; ret`（先頭 key 0） |
| 9 | +0x24 | `8C4A70` | next key |
| 10 | +0x28 | `8C4AD0` | child `hkNormalTriangleShape` 生成 |
| 11 | +0x2C | `8C4C70` | subpart の HavokFilter を key>>24 で返す |

inner の layout: +0 vtable、+0x10 Data pointer、+0x20 Scale vec4、+0x30 Radius f32（+4 word は確保サイズ 0x40、+6 word は refcount、+8 dword は owner shape ポインタ）。

### 4.2 key と child shape

- key は `(subpartIndex << 24) | triangleIndex`。
- slot9 `8C4A70(key)`: `(key & 0xFFFFFF) + 1 >= [data+8]` なら `-1`。そうでなければ `subpartIndex` までの `subpart[0..i]` の NumVertices（subpart+4）を合算した値と、次 triangle の先頭頂点 index（triangle+0 の u16）を比較し、index >= 累計なら `subpartIndex++`。key の triangleIndex を +1 して返す。
- slot10 `8C4AD0(key, out)`: `out` に `hkNormalTriangleShape` を構築:
  - `[out+0] = 0xA99384`（`hkNormalTriangleShape`、`COL=0xAD321C`、vtable は 0xA99384..0xA993B4 の 13 slot）
  - word[out+6]=1、`[out+8]=0`
  - `f32[out+0xC] = f32[inner+0x30]`（radius）
  - triangle の 3 頂点 index（triangle+0,+2,+4）で `[data+0x18]` の頂点（stride 12B）を引き、`[out+0x10]`, `[out+0x20]`, `[out+0x30]` へ格納
  - `[out+0x40]` へ triangle の Normal（triangle+8..+0x13 の 12B）を格納
  - inner+0x20 の Scale.x が 1.0 でなければ 3 頂点に Scale vec4 を mulps で乗算（`8C4BEC..8C4C2C`）
- slot11 `8C4C70(key)`: `key>>24` が `[data+0x10]`（NumSubShapes u16）未満なら `[data+0x1C] + idx*12` の先頭 dword（HavokFilter、fixture では 1）を返し、範囲外は 0。
- slot3 `8C4CA0(this, extraRadius, out)`: 初期 min=+3.4e38（`0xA99378`）、max=-3.4e38（`0xA3B888`）。`[data+0x18]` の頂点を `[data+0xC]` 個、inner+0x20 の Scale と乗算して min/max を更新（`8C4D2B..8C4D91`）。最後に `inner+0x30 + extraRadius` の値で min を減算・max を加算（`8C4D93..8C4DBC`）。

## 5. outer の周辺 slot（参考）

- slot25 `8C61A0(this, flag)`（`8C61A0`）: flag=1 のとき helper+4 の Data 参照を解放し、helper を free、`[this+0xC]=0`。
- slot33 `8A26F0(this, arg)`: `[this+8]`（inner）が非 null なら `8B6550(inner, f32[arg+4], arg)` を呼び 0 を返す。`8B6550` は `8B5E20`（shape type の jump table）で AABB を取り、arg の 0x50B 構造体へ出力する（`[arg]` f32、`[arg+0x10..0x4F]`）。
- slot35 `8C5430` → `8A2760`: 引数 +0x10/+0x14/+0x18 の 3 float を `0xB258F4/F8/FC`（1.0,1.0,1.0）と比較し全一致で 1。
- slot36 `8C5A70`: data の NumSubShapes ごとに NiTriShape（vtable `0xA7ED5C`、ctor `7174B0`）を組み立てるデバッグ表示メッシュ生成。subpart の Material（subpart+8）を `8A2730`（色テーブル `0xB2E988`、31 色）で色に変換する。
- slot38 `8A2950(this, parent)`: `[0xBA7D74] == 0` なら return。非 0 なら `[this+0x10]`（shape UserData、load で 0..0x1E に clamp）を色テーブル `0xB2E988` の index として 0x5C バイトのデバッグ表示オブジェクトを作り `405680(parent, obj)` を呼ぶ。

## 6. 保存経路と fixture の Unused01 / Unused02

- slot10 `8C5860(this, stream)`:
  1. `8A2610(this, stream)` → 内部で slot29 `8C5640` を呼ぶ。helper が無ければ作り、inner があれば `8C5640` が `8C5110(this, helper)` を呼ぶ。`8C5110` は `8C4950(inner, helper)` で helper を inner から再構築（`seed helper+4 = inner+0x10`、`helper+8 = inner+0x30`、`helper+0x10 = inner+0x20`）し、`8CE4C0`（=`8A2690`）で helper+0 に inner+8（owner）を入れる。
  2. `8A2610` は `[helper] = [this+0x10]` を上書きし、`89D7B0(this, stream)` を呼ぶ。`89D7B0` は slot26（`564C90`=0x20）のサイズで helper の先頭 0x20 バイトを stream へ書く（writer vtable `[stream+0x220]` +8）。この 0x20 バイトは helper+0（UserData）、+4（Data ポインタ）、+8（Radius）、+0xC（未初期化）、+0x10（Scale vec4）。
  3. `8C5860` が `f32[inner+0x30]` を 4B、`[inner+0x20]` を 16B 書き、stream vtable+0x2C で `[inner+0x10]`（DataRef）を書く。
- よって disk 上の shape block は `[helper raw 0x20B][RadiusCopy 4B][ScaleCopy 16B][DataRef 4B]` = 56B になる。
- `ruinsroomfloora01.nif` の Unused01=0x02EE6EA0 と `ruinshallnxfloora01.nif` の Unused01=0x02E9AFB8 は 0x02xxxxxx のヒープ様ポインタで、helper+4（保存時の Data object pointer）と整合。Unused02 の 0xCDCDCDCD は `8C5580` が初期化しない helper+0xC の未初期化値（MSVC デバッグハイプの fill と同値）と整合する。`[部分確定]`（実行時保存の直接観測はなし）

## 7. 検証（再現コマンド）

```text
python3 - <<'EOF'
import struct
b=open('docs/evidence/fixtures/havok/ruinsroomfloora01.nif','rb').read()
for o,fmt in [(0x31d,'<I'),(0x349,'<I'),(0x37d,'<H'),(0x393,'<f'),(0x3ab,'<f'),(0x3bf,'<I')]:
    print(hex(o), struct.unpack_from(fmt,b,o)[0])
print('u32', b[0x38f:0x393].hex(), 'u32', b[0x397:0x39b].hex())
EOF
```

出力（実測）: `0x31d 2` / `0x349 4` / `0x37d 1` / `0x393 0.10000000149011612` / `0x3ab 0.10000000149011612` / `0x3bf 3` / Unused01=`a06eee02`（LE 0x02EE6EA0）/ Unused02=`cdcdcdcd`。

## 8. 未確認

- `[未確定]` inner slot1 `9156A0`、slot4-7 `9159D0/9156E0/915AE0/915670` の Havok 基底メソッド名（`9156E0` 等は register/destructor 系に見えるが本票では未確定）。
- `[未確定]` slot33 `8A26F0` の `arg` 構造体の呼び出し元と 0x50B 出力の最終利用先（`8B6550` の `8D2A60` 呼出後の値）。
- `[未確定]` `8C5A70` / `8A2950` のデバッグ表示経路を実際に有効化する条件（`[0xBA7D74]` を 1 にする設定元）。
- `[未確定]` 10.0.1.x 以前の `hkSubPartData` 16B 領域や 20.2.0.7 以降の圧縮頂点は本 engine の read（12B 固定・非圧縮）とどう整合するか。実検体は 20.0.0.5 のみ。
- `[部分確定]` fixture の Unused01/Unused02 が保存時 helper 生バイト由来であるのは、save 経路の disassembly と値の性質からの推論であり、実機保存のトレースは未取得。
