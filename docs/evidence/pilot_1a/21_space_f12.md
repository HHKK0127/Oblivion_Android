# 空白幅 = space record の `+0x30`（font loader が `+0x24` へ移す）

日付: 2026-12-12 / 端末 `emulator-5554`（1920x1200, 240dpi）

## 1. 供給経路（命令）

`0x574784..0x5747AA`（font loader / font merge）:

```
574784  flds  0x84C(%edx)   ; space record +0x24（width）= 0
57478A  fstps 0x18(%esp)    ; save 0
57478E  flds  0x858(%edx)   ; space record +0x30（f12）= 8
574794  fstps 0x84C(%edx)   ; width := 8
57479A  mov   %ecx,[esi+38h] ; dest record base
57479D  flds  0x18(%esp)    ; 0
5747A1  fstps 0x858(%ecx)   ; f12 := 0
5747AA  flds  0x850(%edx)   ; height
```

- `0x828 = 0x128 + 0x20*0x38`（cp=32 の record）。
- `+0x24 = 0x84C`、`+0x30 = 0x858`。つまり **space の `+0x30` を `+0x24` に移す**。
- 以後 `0x577120` の前進 = `+0x24 + 0x2c + 0x30` = `8 + 0 + 0 = 8`。
- 0.35 は不要。**空白幅はフォントデータの `f12`**。

## 2. フォント別の値

```
フォント              fontSize   f12（採用）   0.35*fontSize   差
------------------------------------------------------------------
tahoma_bold_small        22.0       8.0          7.70        +0.30
kingthings_regular       28.0      11.0          9.80        +1.20
kingthings_shadowed      35.0      14.0         12.25        +1.75
handwritten              57.0      17.0         19.95        -2.95
daedric_font             55.0      19.0         19.25        -0.25
```

- 差の向きは書体で変わる（0.35 が常に不足とは限らない）。
  重要なのは「定数ではなくフォントデータ」であること。

## 3. 実装

- `text_renderer.cpp`: cp=32 の record `f[12]` を `spaceAdvance` に保存し、
  space の合成に使う（0 以下なら従来の `fontSize*0.35f`）。
- `oracle_wrap.py`: `adv[32] = space_adv`（同値）。
- 影響は Oblivion フォントの全 UI。Tahoma の本では 7.7 → 8.0。

## 4. 実測（19 冊、`paginate:` ログ）

```
書物                              space=7.7   space=8.0
---------------------------------------------------------
16 Accords of Madness v.VI           71          73
Alyssa's Journal                     73          75
Ancotar's Journal                    54          54
他 16 冊                             不変        不変
```

- 19 冊すべてオラクル（space=8）と chars・lines・境界一致、`failures=0`。
- 長い本は 0.3px/空白 の差で折返し境界が 2 本動いた（無視できない）。
- 生ログは `21_spacef12_log.txt`。

## 判定

- 供給経路: **[確定(命令)]**（`0x57478E`/`0x574794` が `+0x30` → `+0x24`）。
- 実装・19 冊: PASS（failures=0）。

## 未確認

- font merge がどのタイミングで走るか（起動時 / フォント切替時）。本の描画時には
  すでに反映されている前提。
- 他書体（kingthings/handwritten/daedric）を使う本の実測は未実施。
