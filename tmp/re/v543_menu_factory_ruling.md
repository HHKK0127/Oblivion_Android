id: v543
title: v543 — メニューシステム確定（**`FUN_00587B20`＝singleton `DAT_00b3a708` の lazy getter（alloc(1)+4E4A10(0x33)）**／**`FUN_00587D20`＝窓 ID 1001..1051 の巨大 switch メニューファクトリ（47 case
claim: 判定段階: [確定] / [部分確定] / [推定] / [未確定] / [確定負]
status: confirmed
kind: 裁定
targets: 0x134, 0x100, 0xB0613C, 0x3E9, 0x406, 0x41B, 0x55e000, 0xB13970, 0xB3A6E0, 0xFA8
evidence: 確定, 部分確定, 未確定
created: 2026-11-18
split: none
claims:
  - {target: 00587B20, status: hypothesis, text: "# v543 — メニューシステム確定（**`FUN_00587B20`＝singleton `DAT_00b3a708` の lazy getter（alloc(1)+4E4A10(0x33)）**／**`FUN_00587D20`＝窓 ID 1001..1051 の巨大 switch メニューファクトリ（47 case・case ごと `alloc(size)`→専属 ctor 呼び＝登録テーブルは存在せず switch そのもの）**／**`DAT_00b3a6e0`（582160 singleton）＝`FUN_005802B0` が `alloc(0x134)` 後に ctor 実行する UI マネージャ lazy 生成**）・**v542 注記: AC20 の `call 55E000` は引数順 (0x1A, &arr) が見えており docs 2 引数仕様の bulk 解釈は [未確定] に格下げ（26 エントリ・受けた配列は [確定]）**（V-543-1..2 完遂・V-543-3 追跡継続・旧残点 V-406-3 継続第73弾）"}
  - {target: 00587B20, status: hypothesis, text: "| **V-543-1: `FUN_00587B20`** | **[確定]（命令＋docs L292808）＝singleton `DAT_00b3a708` の lazy getter** | `if (create && DAT_00b3a708==0) { p=FUN_00401F00(1); DAT_00b3a708 = p（alloc 結果そのもの）; FUN_004E4A10(0x33)（型 0x33=51 の生成通知系を後追い） }` ＝**1 バイト object を作り、生成後に `FUN_004E4A10(0x33)` を呼ぶ薄いラッパ**。591C50（v542）の第1引数 1 は「create=true」。クラス名なし（1 バイト singleton）。 |"}
  - {target: 00587D20, status: hypothesis, text: "| **V-543-1: `FUN_00587D20`（メニュークラス登録）** | **[確定]（命令＋docs L292936）＝窓 ID ごとの巨大 switch ファクトリ。別テーブルは無い [確定負]** | `switch(windowID)` **case 0x3E9(1001)..0x41B(1051)**（47 case・欠番 1029/1031/1033/1050 ほか）: 各 case は **`FUN_00401F00(size)`→成功時 `FUN_005XXXX0()`（窓別専属 ctor・thiscall 化して menu 返却）**。size 例: 1001=0x100→`5BC450`／1004=0x94→`5A6780`／1007=0x74→`5AD0D0`（close ゲート 1004/1007 の実体）／1030=0x406→`596EF0`（v536 の `588BD0(0xFA8)` 近傍クラスタ）／1051→`5879C0`。→ **「menu class registry」はコード内 switch そのもの**（\"Cant find menu class\" は 587B20 側の singleton 不在時に 591C50 が出す）。窓 ID↔ctor 対応表（47 組）を v543_2 (a) に機械抽出済み（台帳 row へ転記）。 |"}
  - {target: 00b3a6e0, status: hypothesis, text: "| **V-543-2: `DAT_00b3a6e0`（`582160` singleton）の生成元** | **[確定]（命令＋docs L288691..704）** | `582160(create, arg2)` 内: **`if (create && DAT_00b3a6e0==0) { p=FUN_00401F00(0x134); DAT_00b3a6e0 = p ? FUN_005802B0(p) : 0; }` ＋ `FUN_00581CC0(arg2)` 追撃**。`5802B0`＝**size 0x134 の UI マネージャ ctor**（+0x74/+0x78/+0x54..0x70/+0xc8..0xdc 群を 0/fldz 初期化＝窓スタック／hover／ドラッグ状態らしきレイアウト）。vtable store はこの窓に無く基底/後続 call 側 [部分確定]。クラス名は一次証拠なし（[未確定]、生成元・size・初期化フィールドは確定）。 |"}
  - {target: 0x14, status: hypothesis, text: "| **V-543-3: AC20 の 26 エントリ** | **[部分確定]→注記訂正** | 実バイト: `lea eax,[esp+0x14]; push eax; push 0x1A; mov ecx,0xB0613C; call 55E000`＝**push 順が (0x1A, &arr)** で docs の `55E000(map,&keyslot)` 2 引数と噛み合わない。**v542 の「26 エントリ検索」は「引数 0x1A（=26）と受ける配列 [esp+0x14..] が AC20 に存在」まで [確定]、55E000 のバリアント/ループ機構は [未確定]**。キー値の列挙（[esp+0x14] の事前書込み）も AC20 窓内に対応命令が見つからず（＝0 クリアのみ）→「0 始まり 26 個の formID スロット配列」と解釈するのが整合（base game 低 formID 群）だが [推定]。 |"}
  - {target: 004e4a10, status: hypothesis, text: "else        FUN_004e4a10(0x33);       // 生成通知（型 0x33=51）"}
  - {target: 004e4a10, status: hypothesis, text: "FUN_004e4a10(0x33);                   // 設定後にもう一度"}
  - {target: 0x100, status: hypothesis, text: "1001->5BC450(0x100) 1002->5A9B00(0x58) 1003->5D9AD0(0xB4) 1004->5A6780(0x94) 1005->5A4660(0x5C)"}
  - {target: 0x28, status: hypothesis, text: "1006->5A7FE0(0x28) 1007->5AD0D0(0x74) 1008->597A90(0x68) 1009->59E4E0(0x98) 1010->5A8DF0(0x44)"}
  - {target: 0x38, status: hypothesis, text: "1011->5A3BE0(0x38) 1012->5D6870(0x50) 1013->5BD960 1014->5AF310 1015->5BD580 1016->5C04F0"}
  - {target: 00401f00, status: hypothesis, text: "p = FUN_00401f00(0x134);"}
  - {target: 0x14, status: hypothesis, text: "44AC51 lea eax,[esp+0x14] / 44AC55 push eax / 44AC56 push 0x1a / 44AC58 mov ecx,0xb0613c"}
  - {target: 0x1c, status: hypothesis, text: "44ACDF mov [esp+0x1c],ebx(=0) / 44ACDF call 0x55e000"}
  - {target: 0x1A, status: hypothesis, text: "→ push 順が (0x1A, &arr)。docs の 55E000 は (map,&keyslot) 2 引数で、この窓の呼び出し規約と一致しない"}
  - {target: 0x33, status: hypothesis, text: "- **V-543-1 完遂**: メニュー登録機構は「switch の中身がそのまま ctor 対応表」（47 窓）。`587B20` は 1 バイト singleton＋型 0x33 manager 取得のラッパと確定。"}
  - {target: 0xB3A6E0, status: hypothesis, text: "- **V-543-2 完遂（生成元）**: `0xB3A6E0`＝size 0x134 UI マネージャ（`5802B0` ctor、+0x74=0/fldz 等初期化レイアウト確認）。クラス名の一次証拠は無く [未確定] のまま。"}
  - {target: 0x14, status: hypothesis, text: "- **V-543-3 格下げ**: v542 の [確定] 表現を「件数 26・配列 [esp+0x14..] 受信は確定／機構は未確定」に訂正（推測排除）。"}
  - {target: 0x14, status: hypothesis, text: "2. AC20 の `call 55E000` 規約の決着（55E000 の複数プロトタイプ有無＝docs を関数先頭から全行読む／あるいはこの call が別関数か）＋キー配列 [esp+0x14] の書込み元【中】"}
  - {target: 004E4A10, status: hypothesis, text: "3. `FUN_004E4A10(0x33)`＝型 manager 取得 API の本体（type→manager テーブル）【低】"}
  - {target: 0xB13970, status: hypothesis, text: "- **移植側 UI**: メニュー窓は「ID 1001..1051 の switch ファクトリ＋窓ごとの ctor（サイズ指定 alloc）」で生成。本文（tile）配列は v542 の `NiTArray<Tile*>`（0xB13970）に **id−1001** インデックスで積まれる（両者は同一 ID 空間）。"}
  - {target: 0xB0, status: hypothesis, text: "- **582160(0,1) の +0xB0 pending バイト（v540）は 0x134 マネージャのフィールド**と判明（5802B0 窓で +0xdc byte 等を初期化しているレイアウトに含む）。"}
値表: claims.tsv#31930-31950, targets.tsv

# v543 — メニューシステム確定（**`FUN_00587B20`＝singleton `DAT_00b3a708` の lazy getter（alloc(1)+4E4A10(0x33)）**／**`FUN_00587D20`＝窓 ID 1001..1051 の巨大 switch メニューファクトリ（47 case・case ごと `alloc(size)`→専属 ctor 呼び＝登録テーブルは存在せず switch そのもの）**／**`DAT_00b3a6e0`（582160 singleton）＝`FUN_005802B0` が `alloc(0x134)` 後に ctor 実行する UI マネージャ lazy 生成**）・**v542 注記: AC20 の `call 55E000` は引数順 (0x1A, &arr) が見えており docs 2 引数仕様の bulk 解釈は [未確定] に格下げ（26 エントリ・受けた配列は [確定]）**（V-543-1..2 完遂・V-543-3 追跡継続・旧残点 V-406-3 継続第73弾）

- 採番: **v543**（旧残点群消化・probe prefix **v543_1..2 全2本 EXIT=0**）
- 対象: Oblivion.exe v1.2.0416 ＋ `docs/Oblivion_decompiled.c`（読み取りのみ）
- 依頼経緯: **V-543-1..3（v542 残点）** — 1=`587B20`/`587D20` 本体＋メニュークラス登録テーブル／2=`DAT_00b3a6e0`（582160 singleton）のクラス名・生成元／3=AC20 の 26 エントリキー一覧。
- 判定段階: [確定] / [部分確定] / [推定] / [未確定] / [確定負]
- L1（report-only）。根拠は EXE 命令・decompiled.c・実文字列のみ（推測禁止）。

---

## §1 裁定サマリ

| 問い | 判定 | 核心 |
|---|---|---|
| **V-543-1: `FUN_00587B20`** | **[確定]（命令＋docs L292808）＝singleton `DAT_00b3a708` の lazy getter** | `if (create && DAT_00b3a708==0) { p=FUN_00401F00(1); DAT_00b3a708 = p（alloc 結果そのもの）; FUN_004E4A10(0x33)（型 0x33=51 の生成通知系を後追い） }` ＝**1 バイト object を作り、生成後に `FUN_004E4A10(0x33)` を呼ぶ薄いラッパ**。591C50（v542）の第1引数 1 は「create=true」。クラス名なし（1 バイト singleton）。 |
| **V-543-1: `FUN_00587D20`（メニュークラス登録）** | **[確定]（命令＋docs L292936）＝窓 ID ごとの巨大 switch ファクトリ。別テーブルは無い [確定負]** | `switch(windowID)` **case 0x3E9(1001)..0x41B(1051)**（47 case・欠番 1029/1031/1033/1050 ほか）: 各 case は **`FUN_00401F00(size)`→成功時 `FUN_005XXXX0()`（窓別専属 ctor・thiscall 化して menu 返却）**。size 例: 1001=0x100→`5BC450`／1004=0x94→`5A6780`／1007=0x74→`5AD0D0`（close ゲート 1004/1007 の実体）／1030=0x406→`596EF0`（v536 の `588BD0(0xFA8)` 近傍クラスタ）／1051→`5879C0`。→ **「menu class registry」はコード内 switch そのもの**（"Cant find menu class" は 587B20 側の singleton 不在時に 591C50 が出す）。窓 ID↔ctor 対応表（47 組）を v543_2 (a) に機械抽出済み（台帳 row へ転記）。 |
| **V-543-2: `DAT_00b3a6e0`（`582160` singleton）の生成元** | **[確定]（命令＋docs L288691..704）** | `582160(create, arg2)` 内: **`if (create && DAT_00b3a6e0==0) { p=FUN_00401F00(0x134); DAT_00b3a6e0 = p ? FUN_005802B0(p) : 0; }` ＋ `FUN_00581CC0(arg2)` 追撃**。`5802B0`＝**size 0x134 の UI マネージャ ctor**（+0x74/+0x78/+0x54..0x70/+0xc8..0xdc 群を 0/fldz 初期化＝窓スタック／hover／ドラッグ状態らしきレイアウト）。vtable store はこの窓に無く基底/後続 call 側 [部分確定]。クラス名は一次証拠なし（[未確定]、生成元・size・初期化フィールドは確定）。 |
| **V-543-3: AC20 の 26 エントリ** | **[部分確定]→注記訂正** | 実バイト: `lea eax,[esp+0x14]; push eax; push 0x1A; mov ecx,0xB0613C; call 55E000`＝**push 順が (0x1A, &arr)** で docs の `55E000(map,&keyslot)` 2 引数と噛み合わない。**v542 の「26 エントリ検索」は「引数 0x1A（=26）と受ける配列 [esp+0x14..] が AC20 に存在」まで [確定]、55E000 のバリアント/ループ機構は [未確定]**。キー値の列挙（[esp+0x14] の事前書込み）も AC20 窓内に対応命令が見つからず（＝0 クリアのみ）→「0 始まり 26 個の formID スロット配列」と解釈するのが整合（base game 低 formID 群）だが [推定]。 |

## §2 証拠

### §2.1 `587B20`（docs L292808 逐語）
```c
int FUN_00587b20(char create) {           // SEH スタックガード付き
  iVar2 = DAT_00b3a708;
  if (create && DAT_00b3a708 == 0) {
    iVar2 = FUN_00401f00(1);              // 1 バイト alloc
    if (iVar2 == 0) iVar2 = 0;
    else        FUN_004e4a10(0x33);       // 生成通知（型 0x33=51）
    DAT_00b3a708 = iVar2;                 // ★ singleton = alloc 結果そのもの
    FUN_004e4a10(0x33);                   // 設定後にもう一度
    iVar2 = DAT_00b3a708;
  }
  DAT_00b3a708 = iVar2;
  return DAT_00b3a708;
}
```

### §2.2 `587D20` switch（v543_2 (a) 機械抽出・全47 case）
```
1001->5BC450(0x100) 1002->5A9B00(0x58) 1003->5D9AD0(0xB4) 1004->5A6780(0x94) 1005->5A4660(0x5C)
1006->5A7FE0(0x28) 1007->5AD0D0(0x74) 1008->597A90(0x68) 1009->59E4E0(0x98) 1010->5A8DF0(0x44)
1011->5A3BE0(0x38) 1012->5D6870(0x50) 1013->5BD960 1014->5AF310 1015->5BD580 1016->5C04F0
1017->595150 1018->587BC0 1019->5DD960 1020->5A3310 1021->5874A0 1022->5B1F20 1023->5B7360
1024->5B3D30 1025->5BCE40 1026->595BE0 1027->5AC550 1028->5DD200 [1029欠] 1030->596EF0 [1031欠]
1032->5D5610 [1033欠] 1034->5BDFF0 1035->5D1000 1036->5C4E40 1037->5D8900 1038->5AE450
1039->5D3290 1040->593050 1041->5D73C0 1042->5A1390 1043->59F9B0 1044->5B5F20 1045->596420
1046->5C0B50 1047->59C960 1048->5D3EB0 1049->5CE680 [1050欠] 1051->5879C0
```

### §2.3 `582160`（docs L288675 要約）
```c
int FUN_00582160(char create, u4 arg2) {
  r = DAT_00b3a6e0;
  if (create && DAT_00b3a6e0 == 0) {
    p = FUN_00401f00(0x134);
    DAT_00b3a6e0 = p ? FUN_005802b0() /*this=p*/ : 0;
    FUN_00581cc0(arg2);
  }
  return DAT_00b3a6e0;
}
```

### §2.4 AC20 の該当窓（v542_1）
```
44AC51 lea eax,[esp+0x14] / 44AC55 push eax / 44AC56 push 0x1a / 44AC58 mov ecx,0xb0613c
44ACDF mov [esp+0x1c],ebx(=0) / 44ACDF call 0x55e000
→ push 順が (0x1A, &arr)。docs の 55E000 は (map,&keyslot) 2 引数で、この窓の呼び出し規約と一致しない
  （Ghidra プロトタイプの引数落ち可能性あり）。キー配列の事前書込み命令は AC20 窓内で未発見（0 クリアのみ）。
```

## §3 判定の内訳

- **V-543-1 完遂**: メニュー登録機構は「switch の中身がそのまま ctor 対応表」（47 窓）。`587B20` は 1 バイト singleton＋型 0x33 manager 取得のラッパと確定。
- **V-543-2 完遂（生成元）**: `0xB3A6E0`＝size 0x134 UI マネージャ（`5802B0` ctor、+0x74=0/fldz 等初期化レイアウト確認）。クラス名の一次証拠は無く [未確定] のまま。
- **V-543-3 格下げ**: v542 の [確定] 表現を「件数 26・配列 [esp+0x14..] 受信は確定／機構は未確定」に訂正（推測排除）。

## §4 残点（V-544-1..3）

1. `587D20` の各 ctor がストアする vtable の RTTI クラス名を数件サンプル（1001/1004/1007/1030）して「menu window クラスタ」の正体（MessageBox/Inventory/Book 等 UI 窓）を 1 つずつ確定【中】
2. AC20 の `call 55E000` 規約の決着（55E000 の複数プロトタイプ有無＝docs を関数先頭から全行読む／あるいはこの call が別関数か）＋キー配列 [esp+0x14] の書込み元【中】
3. `FUN_004E4A10(0x33)`＝型 manager 取得 API の本体（type→manager テーブル）【低】

## §5 後続への申し送り

- **移植側 UI**: メニュー窓は「ID 1001..1051 の switch ファクトリ＋窓ごとの ctor（サイズ指定 alloc）」で生成。本文（tile）配列は v542 の `NiTArray<Tile*>`（0xB13970）に **id−1001** インデックスで積まれる（両者は同一 ID 空間）。
- **582160(0,1) の +0xB0 pending バイト（v540）は 0x134 マネージャのフィールド**と判明（5802B0 窓で +0xdc byte 等を初期化しているレイアウトに含む）。
- **`587B20`/`582160` は「create フラグ付き lazy singleton」**。移植側は初期化順序（マネージャ→メニュー）で二重生成を防ぐ。
- docs/GT 反映は #47/#20 の一括承認待ち（本裁定も L1 report-only）。
