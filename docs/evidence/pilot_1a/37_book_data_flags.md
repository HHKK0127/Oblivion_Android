# 37 — BOOK DATA は 10 B（flags/teaches/value/weight）

計測日: 2026-12-13。一次資料 `tmp/re/v881_ah_book_flags_book_data_bits.md`。
実測スクリプト `list_take_books.py`（このディレクトリ、`/mnt/d/re/Oblivion.esm` を走査）。

## 1. レイアウト

```text
DATA (10 bytes, 887/887 records are exactly 10)
  @0  Flags   u8   bit0 = Scroll, bit1 = Can't be taken
  @1  Teaches s8   skill index 0..20, 0xFF = none
  @2  Value   u32
  @6  Weight  f32
```

- 旧 `decodeBook` は先頭 4 B を flags、+4 の 4 B を skill FormID として読んでいた。
  +4 は **Value の上位 16 bit + Weight の下位 16 bit** で、Teaches は +1 にある。
- エンジンが +0x88 にロードするのは先頭 2 B だけ（`0x4b54c1`: `push 2` / `lea [esi+0x88]`）。
- Teaches は FormID ではなくアクター値 index（`0x565be0(2, idx)` が `idx+0xC`）。

## 2. 実データ（flags bit1 = Can't be taken は 9 冊）

`python3 list_take_books.py /mnt/d/re/Oblivion.esm` の出力（原文）:

```text
books=887
0x0001F4C2 flags=0x03 teaches=-1 value=0 weight=0.100 SE30MadnessList | Madness Ore Materials List
0x0001F3C6 flags=0x03 teaches=-1 value=0 weight=0.100 SE30AmberList | Amber Materials List
0x000CAA9A flags=0x03 teaches=-1 value=0 weight=0.000 BlankSheet | Parchment
0x000C47BD flags=0x03 teaches=-1 value=0 weight=0.000 StoreHoursInns | Tavern Hours
0x000C4284 flags=0x03 teaches=-1 value=0 weight=0.000 StoreHours | Shop Hours
0x000738D8 flags=0x03 teaches=-1 value=0 weight=1.000 ClarabellaNote | Note from First Mate Filch
0x0008B60A flags=0x02 teaches=-1 value=0 weight=0.000 MQ06FakeMysteriumXarxes | Mysterium Xarxes
0x00071D50 flags=0x03 teaches=-1 value=0 weight=1.000 DarkClaudiusHouseNote | Public Notice
0x000982EF flags=0x03 teaches=-1 value=0 weight=0.000 TG01GrayFoxWantedPoster | Wanted Poster
```

flags の分布は v881 の実測（{0:280, 1:598, 2:1, 3:8}）と一致する。

- もっとも単純な検体は **0x0008B60A**（flags=0x02、Scroll ではない）。
  0x2 の本で `book_take` が消えることの陰性対照に使う。

## 3. コード

- `BookData` に `flags` / `teaches` を追加し、`value` / `weight` を実際に埋める。
  `teachesSkillID` / `teachesSkillLevel` は削除（旧値は +4 のゴミ）。
- `BookReader::resolveSkillName` は teaches index を `SKIL` の `SKDT[0]`（skillID）で引く。
- `book_take` の `<visible>` は `BookMenu.user3` で、`0x5960a5` が bit1 を見て設定する。
  port は `!(flags & 0x02)`。パースが取れない間は**隠す**（出せば必ず誤り）。

## 4. 未確認

- `book_take` / `book_exit` の描画・当たり判定（take/exit の UI 差分は
  `tmp/re/takeexit_ui.patch` に退避。#271 の IMG レーンが land してから当てる）。
- skill book の実機動作（teaches index → SKIL 解決）。ホストテストは未追加。
- 旧 `teachesSkillID` を参照する他レーンが無いことは grep で確認済み
  （`teachesSkillID|teachesSkillLevel` の残り 0 件）。
