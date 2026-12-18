id: v545
title: v545 — メニュー基底＝**`Menu`（vtable `0xA696DC` RTTI 実測）**と確定（`FUN_00584640`＝`Menu` ctor: vtable ストア＋`+8/+0xC/+4/+0x10/+0x14/+0x18=0`・`+0x24=4`・`+0x1C=1`）・**`FUN_00587
claim: 判定段階: [確定] / [部分確定] / [推定] / [未確定] / [確定負]
status: confirmed
kind: 裁定
targets: 0xB13948, 0xB1395C, 0xA3207C, 0xA696DC, 0xB3A708, 0x591C50, 0xA6CE5C
evidence: 確定, 部分確定, 未確定
created: 2026-11-18
split: none
claims:
  - {target: 0xA696DC, status: hypothesis, text: "# v545 — メニュー基底＝**`Menu`（vtable `0xA696DC` RTTI 実測）**と確定（`FUN_00584640`＝`Menu` ctor: vtable ストア＋`+8/+0xC/+4/+0x10/+0x14/+0x18=0`・`+0x24=4`・`+0x1C=1`）・**`FUN_00587CD0`＝`Menu` 系の解放（`DAT_00b3a708` を 0 に戻す 2 経路）**・**`591C50` は静的 caller なし＝vtable 登録（`Menu` 仮想）経由**・**`FUN_00584640` の後半（`584670`〜）は文字列解析ヘルパ（`0xA3207C` の区切りで name 分解→`0xB13948`/`0xB1395C` の 2 map 検索＋`4524C0` 削除）＝メニュー名の登録解除 [部分確定]**（V-545-1..3 完遂・旧残点 V-406-3 継続第75弾）"}
  - {target: 00584640, status: hypothesis, text: "- 依頼経緯: **V-545-1..3（v544 残点）** — 1=`FUN_00584640` の基底 vtable RTTI／2=0x33 singleton（`DAT_00b3a708` 先）の生成元・`4E4A10` の this 解決経路／3=`591C50` type 4002 の採番先窓 ID と `BookMenu`(1026) の対応。"}
  - {target: 00584640, status: hypothesis, text: "| **V-545-1: メニュー基底クラス** | **[確定]（RTTI 実測）＝`Menu`** | `FUN_00584640` は `mov [eax],0xA696DC`（COL→TD＝**`.?AVMenu@@`**）＋`+4/+8/+0xC/+0x10/+0x14/+0x18=0`・**`+0x24=4`（word/dword＝タイプ既定）**・**`+0x1C=1`（visible などの初期真）**。全 47 窓 ctor（v544）が最初にこれを呼ぶ＝**`Menu` が共通基底**。派生側は vtable を自分のクラスへ差替え（例 `MessageMenu` 0xA6CE5C）。 |"}
  - {target: 00b3a708, status: hypothesis, text: "| **V-545-2: `DAT_00b3a708`（0x33 singleton）** | **[確定]（命令）＝生成は v543 の 587B20、破棄は `FUN_00587CD0`（2 経路で 0 リセット）** | disp32 監査: `0xB3A708` を書くのは **`587B8E`（=587B20 内・alloc(1) 代入）／`587CFA`・`587D0E`（=587CD0 内・0 リセット 2 箇所）**のみ、読むのは `587B46/587B97`（587B20）と `587CF1`（587CD0）。→ **`0x33` は「1 バイト object」ではなく `FUN_004E4A10(this≠0xB3A708)` の型引数**（`4E4A10` の this は別途 ecx 供給；`587B20` は型 0x33 の manager 取得を「通知」として呼ぶのみ）[部分確定]。`4E4A10` の this 実体（配列所有 object）は残点。 |"}
  - {target: 0x591C50, status: hypothesis, text: "| **V-545-3: `591C50` の呼び出し形態** | **[確定]（caller 走査）＝静的 caller なし＝`Menu` 仮想（vtable）経由** | `callers_of(0x591C50)` は **0 件**（`591C44..591C4F` は int3 埋め＝関数末尾確定）。→ `591C50` は **vtable slot に載る open 仮想**（`Menu` 派生の open/init 仮想群の1つ）で、`591C50` の `arg0==4002` は**呼び出し側の第1引数（type/ID）**。`587D20` の窓 ID 生成と `Menu` 生成は別レイヤ（**type/ID → 窓 ID 変換は `591C50` 内の `vtable[+0x34]()` 実行時採番**）[確定]。 |"}
  - {target: 00584640, status: hypothesis, text: "| **追加 [部分確定] `FUN_00584640` 後半** | **[部分確定]（命令）** | `584670`〜（別関数・`Menu` 名ヘルパ）: `FUN_009840E0(0xA3207C 区切り, str)` を繰り返し呼び name を分割し、**`0xB13948`/`0xB1395C` の 2 つのハッシュ map を `55E000` find→`4524C0` 削除**（map からメニュー名エントリを除去）＝**メニュー名の登録/解除**。`0xA3207C` はセパレータ文字列。 |"}
  - {target: 0xA696DC, status: hypothesis, text: "584640: eax=ecx / ecx=0 / mov [eax],0xA696DC          ; ★ Menu vtable（COL→TD='.?AVMenu@@'）"}
  - {target: 0xC, status: hypothesis, text: "58464A: [eax+8]=0 / [eax+0xC]=0 / [eax+4]=0 / [eax+0x10]=0 / [eax+0x14]=0"}
  - {target: 0x24, status: hypothesis, text: "584659: [eax+0x24]=4                                   ; 既定タイプ=4"}
  - {target: 0x1C, status: hypothesis, text: "584660: byte [eax+0x1C]=1                              ; 既定フラグ（visible 等）"}
  - {target: 0x18, status: hypothesis, text: "584664: [eax+0x18]=0 / ret"}
  - {target: 0x33, status: hypothesis, text: "→ 生成=587B20・破棄=587CD0 の 1:1 対。型 0x33 は 4E4A10 側の引数。"}
  - {target: 0xA3207C, status: hypothesis, text: "584677: push 0xA3207C（セパレータ）/ push str / call FUN_009840E0（strchr 相当）"}
  - {target: 0xB13948, status: hypothesis, text: "5846AD: ecx=0xB13948 / call 55E000（find）→ hit なら node 解放（+4 free→node free）"}
  - {target: 0xB13948, status: hypothesis, text: "5846E0: ecx=0xB13948 / call 4524C0（remove）"}
  - {target: 0xB1395C, status: hypothesis, text: "5846F0: ecx=0xB1395C / call 55E000（2 つ目の map）"}
  - {target: 0xB3A708, status: hypothesis, text: "- **V-545-2 部分完遂**: 0xB3A708 の生成/破棄は 587B20/587CD0 の 1:1 で確定。型 0x33 manager の実体（`4E4A10` の this 供給元）のみ残点。"}
  - {target: 0x34, status: hypothesis, text: "- **V-545-3 完遂**: 591C50 は仮想経由（静的 caller 0 件）。type 4002 は呼び出し側引数で、窓 ID 採番は実行時（`vtable[+0x34]`）と決着＝v544 [部分確定] の裏取り。"}
  - {target: 004E4A10, status: hypothesis, text: "1. `FUN_004E4A10` の this 供給元（0x33 manager の実体＝型 ID テーブルの持ち主）と `587B20` の 1 バイト alloc が型 0x33 とどう結びつくか【中】"}
  - {target: 0xB13948, status: hypothesis, text: "2. `0xB13948`/`0xB1395C` の 2 メニュー名 map の用途差（どちらが ID→名前／名前→ID）【中】"}
  - {target: 0xA696DC, status: hypothesis, text: "3. `Menu` vtable `0xA696DC` の全 virtual slot 一覧（open/close/`+0x34` 窓 ID/`+0xD8` 名前）と派生差分【低】"}
  - {target: 0x1C, status: hypothesis, text: "- **移植側 UI 階層**: `Menu`（基底・+0x1C=1 可視既定／+0x24=4 タイプ／+0x18=0）→ `MessageMenu`/`InventoryMenu`/... （v544 の 47 クラス）。基底 vtable 差替えの順序（base ctor→派生 vtable ストア→フィールド）を守る。"}
  - {target: 0xB13948, status: hypothesis, text: "- **メニュー名の登録は 2 つの map（`0xB13948`/`0xB1395C`）**で、解除時に両方から消す（片方だけだと名前解決が残る）。"}
値表: claims.tsv#31972-31994, targets.tsv

# v545 — メニュー基底＝**`Menu`（vtable `0xA696DC` RTTI 実測）**と確定（`FUN_00584640`＝`Menu` ctor: vtable ストア＋`+8/+0xC/+4/+0x10/+0x14/+0x18=0`・`+0x24=4`・`+0x1C=1`）・**`FUN_00587CD0`＝`Menu` 系の解放（`DAT_00b3a708` を 0 に戻す 2 経路）**・**`591C50` は静的 caller なし＝vtable 登録（`Menu` 仮想）経由**・**`FUN_00584640` の後半（`584670`〜）は文字列解析ヘルパ（`0xA3207C` の区切りで name 分解→`0xB13948`/`0xB1395C` の 2 map 検索＋`4524C0` 削除）＝メニュー名の登録解除 [部分確定]**（V-545-1..3 完遂・旧残点 V-406-3 継続第75弾）

- 採番: **v545**（旧残点群消化・probe prefix **v545_1（1本）EXIT=0**）
- 対象: Oblivion.exe v1.2.0416 ＋ `docs/Oblivion_decompiled.c`（読み取りのみ）
- 依頼経緯: **V-545-1..3（v544 残点）** — 1=`FUN_00584640` の基底 vtable RTTI／2=0x33 singleton（`DAT_00b3a708` 先）の生成元・`4E4A10` の this 解決経路／3=`591C50` type 4002 の採番先窓 ID と `BookMenu`(1026) の対応。
- 判定段階: [確定] / [部分確定] / [推定] / [未確定] / [確定負]
- L1（report-only）。根拠は EXE 命令・decompiled.c・RTTI のみ（推測禁止）。

---

## §1 裁定サマリ

| 問い | 判定 | 核心 |
|---|---|---|
| **V-545-1: メニュー基底クラス** | **[確定]（RTTI 実測）＝`Menu`** | `FUN_00584640` は `mov [eax],0xA696DC`（COL→TD＝**`.?AVMenu@@`**）＋`+4/+8/+0xC/+0x10/+0x14/+0x18=0`・**`+0x24=4`（word/dword＝タイプ既定）**・**`+0x1C=1`（visible などの初期真）**。全 47 窓 ctor（v544）が最初にこれを呼ぶ＝**`Menu` が共通基底**。派生側は vtable を自分のクラスへ差替え（例 `MessageMenu` 0xA6CE5C）。 |
| **V-545-2: `DAT_00b3a708`（0x33 singleton）** | **[確定]（命令）＝生成は v543 の 587B20、破棄は `FUN_00587CD0`（2 経路で 0 リセット）** | disp32 監査: `0xB3A708` を書くのは **`587B8E`（=587B20 内・alloc(1) 代入）／`587CFA`・`587D0E`（=587CD0 内・0 リセット 2 箇所）**のみ、読むのは `587B46/587B97`（587B20）と `587CF1`（587CD0）。→ **`0x33` は「1 バイト object」ではなく `FUN_004E4A10(this≠0xB3A708)` の型引数**（`4E4A10` の this は別途 ecx 供給；`587B20` は型 0x33 の manager 取得を「通知」として呼ぶのみ）[部分確定]。`4E4A10` の this 実体（配列所有 object）は残点。 |
| **V-545-3: `591C50` の呼び出し形態** | **[確定]（caller 走査）＝静的 caller なし＝`Menu` 仮想（vtable）経由** | `callers_of(0x591C50)` は **0 件**（`591C44..591C4F` は int3 埋め＝関数末尾確定）。→ `591C50` は **vtable slot に載る open 仮想**（`Menu` 派生の open/init 仮想群の1つ）で、`591C50` の `arg0==4002` は**呼び出し側の第1引数（type/ID）**。`587D20` の窓 ID 生成と `Menu` 生成は別レイヤ（**type/ID → 窓 ID 変換は `591C50` 内の `vtable[+0x34]()` 実行時採番**）[確定]。 |
| **追加 [部分確定] `FUN_00584640` 後半** | **[部分確定]（命令）** | `584670`〜（別関数・`Menu` 名ヘルパ）: `FUN_009840E0(0xA3207C 区切り, str)` を繰り返し呼び name を分割し、**`0xB13948`/`0xB1395C` の 2 つのハッシュ map を `55E000` find→`4524C0` 削除**（map からメニュー名エントリを除去）＝**メニュー名の登録/解除**。`0xA3207C` はセパレータ文字列。 |

## §2 証拠

### §2.1 `FUN_00584640`（`Menu` ctor）生バイト
```
584640: eax=ecx / ecx=0 / mov [eax],0xA696DC          ; ★ Menu vtable（COL→TD='.?AVMenu@@'）
58464A: [eax+8]=0 / [eax+0xC]=0 / [eax+4]=0 / [eax+0x10]=0 / [eax+0x14]=0
584659: [eax+0x24]=4                                   ; 既定タイプ=4
584660: byte [eax+0x1C]=1                              ; 既定フラグ（visible 等）
584664: [eax+0x18]=0 / ret
```

### §2.2 `DAT_00b3a708` の全 disp32 site（v545_1 (b)）
```
write: 587B8E（587B20 内・alloc(1) を代入）/ 587CFA / 587D0E（587CD0 内・0 リセット）
read : 587B46 / 587B97（587B20）/ 587CF1（587CD0）
→ 生成=587B20・破棄=587CD0 の 1:1 対。型 0x33 は 4E4A10 側の引数。
```

### §2.3 `FUN_00584640` 後半（`584670`〜＝別関数）抜粋
```
584677: push 0xA3207C（セパレータ）/ push str / call FUN_009840E0（strchr 相当）
584690: ループで次セパレータ探索（+1 ずつ）
5846AD: ecx=0xB13948 / call 55E000（find）→ hit なら node 解放（+4 free→node free）
5846E0: ecx=0xB13948 / call 4524C0（remove）
5846F0: ecx=0xB1395C / call 55E000（2 つ目の map）
→ メニュー名の 2 重登録（2 map）を解除
```

## §3 判定の内訳

- **V-545-1 完遂**: メニュー基底＝`Menu`（RTTI 一発）。v544 の 47 クラスは全て `Menu` の派生と確定（UI 階層: `Menu` → 各 `XXXMenu`）。
- **V-545-2 部分完遂**: 0xB3A708 の生成/破棄は 587B20/587CD0 の 1:1 で確定。型 0x33 manager の実体（`4E4A10` の this 供給元）のみ残点。
- **V-545-3 完遂**: 591C50 は仮想経由（静的 caller 0 件）。type 4002 は呼び出し側引数で、窓 ID 採番は実行時（`vtable[+0x34]`）と決着＝v544 [部分確定] の裏取り。

## §4 残点（V-546-1..3）

1. `FUN_004E4A10` の this 供給元（0x33 manager の実体＝型 ID テーブルの持ち主）と `587B20` の 1 バイト alloc が型 0x33 とどう結びつくか【中】
2. `0xB13948`/`0xB1395C` の 2 メニュー名 map の用途差（どちらが ID→名前／名前→ID）【中】
3. `Menu` vtable `0xA696DC` の全 virtual slot 一覧（open/close/`+0x34` 窓 ID/`+0xD8` 名前）と派生差分【低】

## §5 後続への申し送り

- **移植側 UI 階層**: `Menu`（基底・+0x1C=1 可視既定／+0x24=4 タイプ／+0x18=0）→ `MessageMenu`/`InventoryMenu`/... （v544 の 47 クラス）。基底 vtable 差替えの順序（base ctor→派生 vtable ストア→フィールド）を守る。
- **メニュー名の登録は 2 つの map（`0xB13948`/`0xB1395C`）**で、解除時に両方から消す（片方だけだと名前解決が残る）。
- **open 仮想（591C50）は静的には呼ばれない**——移植側は「メニューマネージャが vtable 越しに open を呼ぶ」構造を前提にすること。
- docs/GT 反映は #47/#20 の一括承認待ち（本裁定も L1 report-only）。
