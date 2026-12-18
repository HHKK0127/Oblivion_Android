id: v912
title: v912 — グリフ水平メトリクス（クワッド幅・前進・.fnt 14 float）
claim: クワッド幅 = [ecx+0x24] = f[9]（インク幅）**。前進幅ではない [確定(命令)]。
status: confirmed
kind: 確定
targets: 0x573f10, 0x576c97, 0x1200, 0x128, 0x576972, 0x577120, 0x9828c0
evidence: 確定(命令), 確定(データ), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x573f10, status: hypothesis, text: "1. グリフ描画 `0x573f10` と呼び出し元 `0x576c97` 付近で、クワッドの幅はどのフィールドから来るか"}
  - {target: 0x24, status: hypothesis, text: "（インク幅 `+0x24 = f[9]` か、前進か）。UV の u 範囲（u0..u1）の作り方。"}
  - {target: 0x573f10, status: hypothesis, text: "### 1. 原作 `0x573f10` のクワッド幅と UV [確定(命令)]"}
  - {target: 0x576c97, status: hypothesis, text: "レコードポインタは `0x576c97` 経路では `576cd1..576ce2`、"}
  - {target: 0x576972, status: hypothesis, text: "`0x576972` 経路では `57694d..576961` が同じ式で作る:"}
  - {target: 0x0, status: hypothesis, text: "576cd6  lea   edx,[eax*8+0x0]"}
  - {target: 0x38, status: hypothesis, text: "576cdf  mov   eax,DWORD PTR [ecx+0x38]  ; フォントデータ基底"}
  - {target: 0x128, status: hypothesis, text: "576ce2  lea   edx,[eax+edx*8+0x128]     ; base + 296 + 56*cp = レコード先頭（f[0]）"}
  - {target: 0x573f10, status: hypothesis, text: "576cee  call  0x573f10"}
  - {target: 0x573f10, status: hypothesis, text: "`0x573f10` の引数1（`ecx`）はそのレコード先頭。幅・高さの読み取り:"}
  - {target: 0x2c, status: hypothesis, text: "573f14  fld   DWORD PTR [ecx+0x2c]      ; f[11] = lsb"}
  - {target: 0x34, status: hypothesis, text: "573f6a  fld   DWORD PTR [ecx+0x34]      ; f[13] = vertical offset"}
  - {target: 0x8, status: hypothesis, text: "573f6e  fadd  DWORD PTR [edx+0x8]       ; z + f[13]"}
  - {target: 0x34, status: hypothesis, text: "573fb0  fld   DWORD PTR [ecx+0x34]"}
  - {target: 0x8, status: hypothesis, text: "573fb3  fadd  DWORD PTR [edx+0x8]"}
  - {target: 0x28, status: hypothesis, text: "573fb6  fsub  DWORD PTR [ecx+0x28]      ; - f[10] = ink height"}
  - {target: 0x24, status: hypothesis, text: "573fce  fld   DWORD PTR [ecx+0x24]      ; f[9] = ink width"}
  - {target: 0x28, status: hypothesis, text: "574017  fsub  DWORD PTR [ecx+0x28]      ; - f[10]"}
  - {target: 0x24, status: hypothesis, text: "- **クワッド幅 = `[ecx+0x24] = f[9]`（インク幅）**。前進幅ではない [確定(命令)]。"}
  - {target: 0x24, status: hypothesis, text: "（`5741ca fcom [ecx+0x24]`、`f9>0` のとき `5741da fld [ecx+0x30]=f[12]`）。"}
  - {target: 0x577120, status: hypothesis, text: "- `0x577120`（行幅・カーソルの前進）も同じ [確定(命令)]:"}
  - {target: 0x24, status: hypothesis, text: "`57715c fcomp [ecx+0x24]`、`f[9]!=0` なら `fld [ecx+0x30]` + `fadd [ecx+0x2c]`、"}
  - {target: 0x24, status: hypothesis, text: "その後に `fadd [ecx+0x24]`、`577173 call 0x9828c0`（整数化）で"}
  - {target: 0x28, status: hypothesis, text: "UV の書き込みは `573f14` ではなく `574120..574194`（配列 `[render+0x28]`、4 頂点 × 2 float）:"}
  - {target: 0x04, status: hypothesis, text: "574120  fld [ecx+0x04] -> +0x00   (v0.u = f[1])"}
  - {target: 0x08, status: hypothesis, text: "57412a  fld [ecx+0x08] -> +0x04   (v0.v = f[2])"}
  - {target: 0x14, status: hypothesis, text: "574140  fld [ecx+0x14] -> +0x08   (v1.u = f[5])"}
  - {target: 0x18, status: hypothesis, text: "57414a  fld [ecx+0x18] -> +0x0c   (v1.v = f[6])"}
  - {target: 0x0c, status: hypothesis, text: "57415f  fld [ecx+0x0c] -> +0x10   (v2.u = f[3])"}
  - {target: 0x10, status: hypothesis, text: "574166  fld [ecx+0x10] -> +0x14   (v2.v = f[4])"}
  - {target: 0x1c, status: hypothesis, text: "57417b  fld [ecx+0x1c] -> +0x18   (v3.u = f[7])"}
  - {target: 0x20, status: hypothesis, text: "574186  fld [ecx+0x20] -> +0x1c   (v3.v = f[8])"}
  - {target: 0x04, status: hypothesis, text: "ヘッダ 296 B、レコード `296 + cp*56`（14 float）。`+0x04..+0x34` の対応:"}
  - {target: 0x00, status: hypothesis, text: "+0x00     f[0]   0（全件）"}
  - {target: 0x04, status: hypothesis, text: "+0x04     f[1]   u0"}
  - {target: 0x08, status: hypothesis, text: "+0x08     f[2]   v0"}
  - {target: 0x0c, status: hypothesis, text: "+0x0c     f[3]   u1"}
  - {target: 0x10, status: hypothesis, text: "+0x10     f[4]   v0（= f[2]）"}
  - {target: 0x14, status: hypothesis, text: "+0x14     f[5]   u0（= f[1]）"}
  - {target: 0x18, status: hypothesis, text: "+0x18     f[6]   v1"}
  - {target: 0x1c, status: hypothesis, text: "+0x1c     f[7]   u1（= f[3]）"}
  - {target: 0x20, status: hypothesis, text: "+0x20     f[8]   v1（= f[6]）"}
  - {target: 0x24, status: hypothesis, text: "+0x24     f[9]   ink width   （6..38、27 種）"}
  - {target: 0x28, status: hypothesis, text: "+0x28     f[10]  ink height  （6..38、25 種）"}
  - {target: 0x2c, status: hypothesis, text: "+0x2c     f[11]  lsb         （全件 0）"}
  - {target: 0x30, status: hypothesis, text: "+0x30     f[12]  rsb         （全件 -1。space cp=32 のみ 11）"}
  - {target: 0x34, status: hypothesis, text: "+0x34     f[13]  vertical offset（1..26、15 種）"}
  - {target: 0x1200, status: hypothesis, text: "1920x1200、fontScale 1.4375、左ページ行 4 \"Sixteen Accords of\"（baseline 360）。"}
  - {target: 0x573f10, status: hypothesis, text: "- 原作の `0x573f10` 内 `5741ca` の分岐は `f[9] == 0` / `f[9] < 0` を含む形だが、"}
値表: claims.tsv#46639-46687, targets.tsv

# v912 — グリフ水平メトリクス（クワッド幅・前進・.fnt 14 float）

計測日: 2026-12-15。Lane D（RE + .fnt 解析）。`app/` は編集せず、端末・commit も使っていない。
入力: `/mnt/d/re/objdump_text.txt`、`/mnt/d/re/Oblivion.exe`、
`app/src/main/assets/fonts/kingthings_regular.fnt`（14632 B）、
`docs/evidence/273/92_after_glyph_metrics_8dccb.png`。

## 質問

1. グリフ描画 `0x573f10` と呼び出し元 `0x576c97` 付近で、クワッドの幅はどのフィールドから来るか
   （インク幅 `+0x24 = f[9]` か、前進か）。UV の u 範囲（u0..u1）の作り方。
2. `.fnt` レコード（14 float）の幅相当フィールドを全部同定する。前進はインク幅と別か。
3. 非空全グリフの前進・インク幅と比（advance / width）の分布。
4. port が前進幅でクワッドを描いているなら、横に伸びるグリフの件数と代表。

## 事実

### 1. 原作 `0x573f10` のクワッド幅と UV [確定(命令)]

レコードポインタは `0x576c97` 経路では `576cd1..576ce2`、
`0x576972` 経路では `57694d..576961` が同じ式で作る:

```text
576cd1  movzx eax,BYTE PTR [esi+4]      ; cp（フォント番号は [esi]）
576cd6  lea   edx,[eax*8+0x0]
576cdd  sub   edx,eax                   ; edx = 7*cp
576cdf  mov   eax,DWORD PTR [ecx+0x38]  ; フォントデータ基底
576ce2  lea   edx,[eax+edx*8+0x128]     ; base + 296 + 56*cp = レコード先頭（f[0]）
576cee  call  0x573f10
```

`0x573f10` の引数1（`ecx`）はそのレコード先頭。幅・高さの読み取り:

```text
573f14  fld   DWORD PTR [ecx+0x2c]      ; f[11] = lsb
573f1b  fadd  DWORD PTR [edx]           ; pos.x += f[11]
573f2b  fstp  DWORD PTR [edx]

573f6a  fld   DWORD PTR [ecx+0x34]      ; f[13] = vertical offset
573f6e  fadd  DWORD PTR [edx+0x8]       ; z + f[13]
573fb0  fld   DWORD PTR [ecx+0x34]
573fb3  fadd  DWORD PTR [edx+0x8]
573fb6  fsub  DWORD PTR [ecx+0x28]      ; - f[10] = ink height
573fce  fld   DWORD PTR [ecx+0x24]      ; f[9] = ink width
573fd1  fadd  DWORD PTR [edx]           ; pos.x + f[9]
574017  fsub  DWORD PTR [ecx+0x28]      ; - f[10]
```

4 頂点の位置（`573f8a..57402c`）:

```text
v0 = (pos.x+f11, pos.y, pos.z+f13)
v1 = (pos.x+f11, pos.y, pos.z+f13-f10)
v2 = (pos.x+f11+f9, pos.y, pos.z+f13)
v3 = (pos.x+f11+f9, pos.y, pos.z+f13-f10)
```

- **クワッド幅 = `[ecx+0x24] = f[9]`（インク幅）**。前進幅ではない [確定(命令)]。
- 前進は末尾 `5741ca..5741ea` で `pos.x += f[9] + (f[9] > 0 ? f[12] : 0)`
  （`5741ca fcom [ecx+0x24]`、`f9>0` のとき `5741da fld [ecx+0x30]=f[12]`）。
  冒頭の `f[11]` と合わせ、1 グリフの `pos.x` 増分は `f[9]+f[11]+f[12]`。
- `0x577120`（行幅・カーソルの前進）も同じ [確定(命令)]:
  `57715c fcomp [ecx+0x24]`、`f[9]!=0` なら `fld [ecx+0x30]` + `fadd [ecx+0x2c]`、
  その後に `fadd [ecx+0x24]`、`577173 call 0x9828c0`（整数化）で
  `f[9]+f[11]+f[12]`（kingthings は常に整数なので丸め誤差なし）。

UV の書き込みは `573f14` ではなく `574120..574194`（配列 `[render+0x28]`、4 頂点 × 2 float）:

```text
574120  fld [ecx+0x04] -> +0x00   (v0.u = f[1])
57412a  fld [ecx+0x08] -> +0x04   (v0.v = f[2])
574140  fld [ecx+0x14] -> +0x08   (v1.u = f[5])
57414a  fld [ecx+0x18] -> +0x0c   (v1.v = f[6])
57415f  fld [ecx+0x0c] -> +0x10   (v2.u = f[3])
574166  fld [ecx+0x10] -> +0x14   (v2.v = f[4])
57417b  fld [ecx+0x1c] -> +0x18   (v3.u = f[7])
574186  fld [ecx+0x20] -> +0x1c   (v3.v = f[8])
```

実 .fnt の 141 レコード全部で `f[4]=f[2]`、`f[5]=f[1]`、`f[7]=f[3]`、`f[8]=f[6]`
（不一致 0 件）[確定(実データ)]。したがって u 範囲は `u0=f[1] .. u1=f[3]`、
v 範囲は `v0=f[2] .. v1=f[6]`。インデックスは `5741b0..5741c6` で
`(v0,v1,v2), (v2,v1,v3)`。

### 2. `.fnt` レコードのフィールド [確定(実データ)]

ヘッダ 296 B、レコード `296 + cp*56`（14 float）。`+0x04..+0x34` の対応:

```text
byte off  float  kingthings_regular の値（非空 141 件）
+0x00     f[0]   0（全件）
+0x04     f[1]   u0
+0x08     f[2]   v0
+0x0c     f[3]   u1
+0x10     f[4]   v0（= f[2]）
+0x14     f[5]   u0（= f[1]）
+0x18     f[6]   v1
+0x1c     f[7]   u1（= f[3]）
+0x20     f[8]   v1（= f[6]）
+0x24     f[9]   ink width   （6..38、27 種）
+0x28     f[10]  ink height  （6..38、25 種）
+0x2c     f[11]  lsb         （全件 0）
+0x30     f[12]  rsb         （全件 -1。space cp=32 のみ 11）
+0x34     f[13]  vertical offset（1..26、15 種）
```

- 非空レコード: 141 / 256。内訳は ASCII 33..126 の 94 件と Latin-1 の 47 件
  （`À..ü`、欠番は空レコード）。空 115 件（0..32、127..191、および未使用の拡張）。
- **前進 `f[9]+f[11]+f[12]` とインク幅 `f[9]` は別** [確定(実データ)]。
  kingthings では全 141 件で `f[11]=0, f[12]=-1` なので
  `advance = f[9] - 1`（インク幅より 1 design px 小さい）。差は常に -1。
- 代表レコード:

```text
cp  char  f9(ink) f10(h) f11(lsb) f12(rsb) advance  ratio=adv/f9
73  'i'   11      26     0        -1        10       0.9091
109 'm'   33      19     0        -1        32       0.9697
65  'A'   27      27     0        -1        26       0.9630
124 '|'    6      30     0        -1         5       0.8333
198 'Æ'   38      27     0        -1        37       0.9737
```

### 3. 前進 / インク幅の分布（非空 141 件）[確定(データ)]

`ratio = advance / width = (f9-1)/f9`:

```text
件数         141
最小         0.833333  （5/6、'|'）
最大         0.973684  （37/38、'Æ'）
中央値       0.952381  （20/21）
平均         0.943811
|1-ratio|最小 0.026316  （1/38）
|1-ratio|中央 0.047619  （1/21）
|1-ratio|最大 0.166667  （1/6）
ratio > 1.2  0 件
ratio < 0.8  0 件
ratio == 1.0 0 件
ratio < 1.0  141 件
ratio > 1.0  0 件
```

```text
区間           件数
[0.80, 0.85)   1
[0.85, 0.90)   3
[0.90, 0.95)   54
[0.95, 1.00)   83
[1.00, 1.20)   0
[1.20, ...)    0
```

`ratio < 0.90` の 4 件（すべて 1 px の bearing 差で、比が外れる幅の小さい記号）:

```text
'|'  ink 6  advance 5  ratio 0.8333
'!'  ink 8  advance 7  ratio 0.8750
'['  ink 8  advance 7  ratio 0.8750
'}'  ink 9  advance 8  ratio 0.8889
```

### 4. port のクワッド幅と前進の式（`app/src/main/cpp/ui/text_renderer.cpp`）

```text
565  float gw = g.width * fontScale;
566  float gh = g.height * fontScale;
567  float posX = currentX + g.bearing_x * fontScale;
580..587  posX..posX+gw, posY..posY+gh のクワッドを張り、UV は u0,v0..u1,v1
590  currentX += g.advance * fontScale;

loader:
984  g.bearing_x = 0.0f;
985  g.advance   = f[9] + f[11] + f[12];
986  g.u0 = f[1]; g.v0 = f[2]; g.u1 = f[3]; g.v1 = f[6];
990  g.width     = f[9];
991  g.height    = f[10];
993  g.vertical_offset = f[13];
```

- port のクワッド幅 `gw` は **`g.width = f[9]`**（インク幅）。前進幅は使っていない。
  `advance` は原作と同じ `f[9]+f[11]+f[12]`。
- よって「前進幅でクワッドを描いている場合に横に伸びるグリフ」は **0 件**（該当なし）。
  仮に前進幅をクワッド幅に使ったとしても、全 141 件で `advance <= width`（差 -1）なので
  伸びるのではなく 1 design px 縮む（代表: `'i'` 11→10、`'m'` 33→32、`'|'` 6→5）。
  port はその式になっていないので修正不要。

## 陰性対照

### (a) `'i'` と `'m'` の前進とインク幅

```text
char  ink(f9)  advance  ratio   一致か
'i'   11       10       0.9091  advance = ink - 1
'm'   33       32       0.9697  advance = ink - 1
```

一致はしない（両者とも rsb=-1 で前進が 1 px 小さい）。ただしこれはフォント全体の
一様な bearing `f[12]=-1` であり、原作の**クワッド幅は f[9]、前進は f[9]-1**。
port も同じ（`gw=f[9]*scale`、`advance=(f[9]-1)*scale`）。
`'i'` と `'m'` の比が別なのは `1 - 1/f9` の幅依存のためで、伸縮の差ではない。

### (b) 実機スクショ `92_after_glyph_metrics_8dccb.png` の `'i'` 実測

1920x1200、fontScale 1.4375、左ページ行 4 "Sixteen Accords of"（baseline 360）。
`RGB 平均`、背景中央値 215.3、しきい値 `<110` の列ラン:

```text
glyph  x 範囲      w(px)  y 範囲      h(px)  atlas active cols        active*1.4375
'S'    297..324     28    331..364     34    19 / 21（col 0,20 透明） 27.31 -> 28
'i'    327..339     13    331..366     36    9 / 11（col 0,10 透明）  12.94 -> 13
'x'    341..370     30    341..364     24    21 / 23（col 0,22 透明） 30.19 -> 30
```

- `width*fontScale`（クワッド幅）: `'i'` は `11 * 1.4375 = 15.8125 device px`。
  実測の可視インク幅は **13 device px**（差 -2.81 px）。
- 差の原因は atlas 側の透明端列: `kingthings_regular_0_lod_a.png`（512x512）の
  `'i'` セルは `(74,0)-(85,26)` の 11x26 px だが、alpha>0 の列は内側 9 列（col 1..9）だけ。
  `9 * 1.4375 = 12.9375 ≈ 13 px` で実測と一致。
  クワッド自体は 15.8125 px に張られ、その中の透明 2 列が可視インクを細く見せている。
  `'S'`（active 19→27.31 vs 実測 28）と `'x'`（active 21→30.19 vs 実測 30）も同様に一致。
- 位置の検算: `'S'` の advance は `20 * 1.4375 = 28.75 px`。
  `'S'` col1 の可視開始 x297 から `'i'` col2 の濃い開始 x327 まで 30 px。
  予測 `(28.75) + (2-1)*1.4375 = 30.1875 px` と一致（advance=f9-1）。
  もし advance が `f9=21` なら 31.6 px になり 1 px 以上ずれる [部分確定]（AA 1 px 量子化あり）。
- 結論: 実測インク幅 13 px は `width*scale = 15.81` のクワッド中の透明端を除いた
  12.94 px と一致し、縦横の引き伸ばしは無い。

## 判定（port は正しいか）

- 条件1 クワッド幅は原作 `f[9]`（インク幅）: PASS [確定(命令)]
  （原作 `573fce`/`573fd1`/`574000`、port `gw = g.width*fontScale`、`g.width=f[9]`）。
- 条件2 UV の u/v 範囲は `f[1]..f[3]` / `f[2]..f[6]`: PASS [確定(命令) + 実データ]
  （原作 `574120..574194`、port `u0=f[1], v0=f[2], u1=f[3], v1=f[6]`）。
- 条件3 前進は `f[9]+f[11]+f[12]`: PASS [確定(命令) + 実データ]
  （原作 `5741ca..5741ea` と `57715c..577173`、port loader 985）。
- 条件4 停止条件（クワッド幅が前進幅、かつ比が 1.0 から大きく外れるグリフ多数）:
  **非該当**。クワッド幅はインク幅であり、比は 0.833..0.974、`>1.2` 0 件・`<0.8` 0 件。
  `#280` と同型の修正項目にはならない。
- 条件5 陰性対照: PASS（`'i'`/`'m'` の差は全グリフ共通の rsb=-1、実機 `'i'` 13 px は
  atlas 透明端を除く active 9 px × 1.4375 = 12.94 px と一致）。
- port の描画は kingthings_regular について原作と一致しており、**修正不要** [確定(命令)+実測]。

文書とコードの不一致（実装はコード優先、コメントは古い）:
`app/src/main/cpp/ui/text_renderer.h:135-138` のコメントは
`advance = cell width`、`u0,v0 = f[3],f[4]`、`u1,v1 = f[5],f[8]`、`width,height = f[11],f[12]`
と書いているが、実コード（`text_renderer.cpp:985-991`）と RE の正は
`advance = f[9]+f[11]+f[12]`、`u0,v0 = f[1],f[2]`、`u1,v1 = f[3],f[6]`、`width,height = f[9],f[10]`。
ヘッダコメントが間違っている（コードは正しい）。

## 未確認

- `f[11]`（lsb）を原作は `573f14` で `pos.x` に加算するが、port は `g.bearing_x = 0.0`
  固定。kingthings_regular は全 141 件 `f[11]=0` なので差は 0 だが、
  `handwritten.fnt` は `f[11]` に -28.. の非零値があり、`kingthings_shadowed.fnt` は
  `f[12]=-4`（同 .fnt で比が 1.0 から大きく外れるグリフが 23 件）、`tahoma_bold_small.fnt` は
  `f[11]=-1` の例外がある。これらのフォントを port の同じ描画経路が使う場合の挙動は
  本タスクの対象外で未確認（今回は kingthings_regular のみ裁定）。
- 実機スクショの `'i'` 可視幅 13 px はしきい値 `<110` と AA 1 px 量子化を含む。
  atlas active 列からの予測 12.94 px とは 0.06 px 差で一致しているが、厳密な画素面積の
  比較ではなく [部分確定]。
- 原作の `0x573f10` 内 `5741ca` の分岐は `f[9] == 0` / `f[9] < 0` を含む形だが、
  kingthings の非空グリフはすべて `f[9] > 0` なので、非空グリフについては確定。
  `f[9] = 0`（空レコード）の経路は本来描画されないため未検証。

## 次

- なし（Lane D の裁定は完了。`#280` 同型の追加修正は不要と判定）。
- 他フォント（`handwritten.fnt` / `kingthings_shadowed.fnt` / `tahoma_bold_small.fnt`）の
  `f[11]` bearing と前進比を扱うなら、別チケットで port の `bearing_x = 0` 固定が
  それらのフォントの描画で問題になるか確認する（必要なら起票のみ）。
