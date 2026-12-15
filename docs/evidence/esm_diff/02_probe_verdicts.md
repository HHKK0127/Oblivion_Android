# CLAS / SPEL / BOOK / ACTI 実 ESM 実測（2026-12-15）

コマンド: `python3 docs/evidence/esm_diff/probe_clas_spel_book_acti.py`
（スクリプトは `probe_clas_spel_book_acti.py`、ESM は Steam 版 `Oblivion.esm` を読み取り専用で使用）。

## CLAS

```text
CLAS records=111 DATA_sizes={52: 80, 48: 31}
flags_u32@0x28: [(0, 84), (1, 21), (2, 6)]
flags bytes 0x29..0x2B nonzero counts: {}
services@0x2c: [(0, 93), (4, 1), (8, 1), (8208, 1), (8464, 1), (13471, 2),
                (13727, 1), (15775, 1), (16384, 7), (30108, 1), (132227, 1), (147459, 1)]
teaches@0x30: [(0, 72), (1, 1), (3, 1), (8, 1), (9, 1), (10, 1), (17, 1), (18, 1), (19, 1)]
max@0x31: [(0, 79), (40, 1)]
attr0 values: 0:41 1:18 2:6 3:18 4:6 5:1 6:13 7:8
attr1 values: 0:6 1:22 2:17 3:14 4:9 5:34 6:6 7:3
bytes +1..+3, +5..+7 nonzero counts: 0 / 0
```

- `@0..+3`（Primary Attribute 1）、`@4..+7`（Primary Attribute 2）、`@0x28..+3`（Flags）はいずれも
  値が 0..7 / 0..2 に収まり、`+1..+3` は 111 件すべて 0。u8(+pad) と u32 は同一バイト列で判別不能。
  既存の読み（attrs u32 / flags u8）は同じ値を返すため変更せず、規約に従い u8(+pad) と記録。
- `services` (+0x2C) は 0x24003 (147459) や 0x20483 があり 4 バイト幅で確定 → u32 を実装。
- `teaches` (+0x30) は s8、`max training level` (+0x31) は u8 で確定 → 実装（52 B のみ。48 B は 0 のまま）。
  代表: `0x0000CF06 SorcererTrainer` services=0x4000 teaches=9 max=40。

## SPEL

```text
SPEL records=1137
SPIT sizes={16: 1137}  types 0..4  levels 0..4 (1135) + garbage 2
SPIT flags@12: 28 distinct, max 251 ; bytes 13..15 nonzero: 593 / 599 / 582
SPIT bytes@13..15 patterns: 000000(497), cdcdcd(246), 00803f(18), 010000(10), ...
SCIT sizes={16: 80, 12: 4, 4: 5} ; every SCIT preceded by EFIT, followed by FULL
SCIT per spell: 0:1048, 1:89
EFIT sizes={24: 1856}
```

- SPIT `@0` type は 0..4（`@1..@3` 全 0）→ 現行の byte0 読みで一致。
- SPIT `@8` level は 0..4 だが 2 件だけ `@9..@11` が非ゼロ
  （`0x000018D2 TrappableSpell` = `00 a2 23 2f`、`0x000018D3 UntrappableSpell` = `00 f8 78 7a`）。
  低バイト `@8` は 0 で、`@9..@11` は未初期化パディング → u8 読み（現行）を裏付け。
- SPIT `@12` flags は 0..251（28 種）で有効な 8-bit フラグ組合せ。`@13..@15` は `cdcdcd` 等の
  未初期化ゴミが入る → flags は `@12` の u8 で確定 → 実装（`spell.flags`）。
  代表: `0x00096FF6 SELpScalonInvisibility` SPIT=`03000000 0a000000 00000000 0bcdcdcd` → flags=0x0B。
- SCIT 16 B: `+0..3` script FormID, `+4..7` magic school u32, `+8..11` visual effect code char4,
  `+12` hostile u8, `+13..15` unused（ゴミ）。12 B は hostile 以降なし、4 B は FormID のみ。
  代表: `0x00081A56 SE32BatGroOrkulSpell` SCIT=`571a0800 00000000 50415241 00 465600`
  → script=0x00081A57 school=0 code="PARA" hostile=0。
  `0x00083EA6` → script=0x000948DF school=2 code=`\0\0\0\0` hostile=1。
- 未決: cost (+4) は 2 件だけ高バイト非ゼロ（`0x0000CCBB`=0x08BFC0D0, `0x00092282`=0x29541）で
  不自然だが、122 件で byte5 非ゼロ（>=256）のため u16+pad とも確定不能。両資料 u32 のまま。

## BOOK

```text
BOOK records=887
ICON n=884  sizes 21..33, NUL-terminated 884/884
SCRI n=112  sizes {4: 112}
ENAM n=307  sizes {4: 307}
ANAM n=17   sizes {2: 17}
combos: ICON only 465 / ENAM+ICON 290 / ICON+SCRI 112 / ANAM+ENAM+ICON 17 / none 3
```

- ICON は zstring、SCRI は 4 B FormID、ENAM は 4 B FormID で確定 → 実装。
  代表: `0x0008D2FE` ICON=`Clutter\IconNote.dds` SCRI=0x0008D301 ENAM=0。
  `0x0009190F` ICON=`Clutter\IconScroll1.dds` ENAM=0x00091910 SCRI=0。
- ANAM (17 件, 2 B, 全 17 件が値 1) も u16 で確定 → 実装（`enchantmentPoints`）。
- MODT は未実装のまま（消費側未接続）。

## ACTI

```text
ACTI records=1252
SCRI n=927 sizes {4: 927}
SNAM n=50  sizes {4: 50}
SNAM targets existing in SOUN: 50/50 (11 unique)
```

- SNAM は 4 B SOUN FormID で確定 → 実装。
  代表: `0x00079AA5 TorchTall01NOSCRIPT` SNAM=0x00097FC9。

## 実装とテスト

- `esm_reader.{h,cpp}`: ClassData に services/teaches/maxTrainingLevel、SpellData に flags と
  SCIT フィールド、BookData に iconPath/scriptFormID/enchantmentFormID、ActivatorData に soundFormID。
- `tests/esm_layout_tests.cpp`: 上記代表レコードの値を実 ESM 条件付きで pin。
  `EsmLayoutTests: Total 57 | Pass 57 | Fail 0`、`HOST RUNNER: ALL GREEN`。
