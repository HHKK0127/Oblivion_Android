# #273 — IMG の UV（crop）と bbox 原点の確認

計測日: 2026-12-15。Lane 1 の CSV `tmp/re/v905_img_pixels.csv` と
`/tmp/opencode/bookdds`（menus 58 件）から算出。対象は `menus` バケット（描画に使う系統）。

## 1. bbox 原点（alpha>0 の外接矩形）

```text
menus タグ付き 51 / タグ無し 7
bbox 原点が (0,0) でない   42 / 51
bbox がタグ矩形 [0,w_esm)x[0,h_esm) に収まる   20 / 51
bbox がタグ矩形の外へ出る   31 / 51
```

- 非ゼロ原点の大半は 1〜12 px の透明余白（例 birthsign: x0=12 / y0=10〜12、
  fancy_font: x0=1〜2 / y0=0〜1）。アートはタグ矩形の内側にあり、**原点オフセットを
  UV に足す必要はない**（余白は作者が画像内に持ったもの）。
- タグ矩形の外へ出る 31 件の内訳:

```text
fancy_font 19 件     1〜2 px のはみ出し（滲み）
birthsign 4 件       the ritual/thief/tower/warrior の下端 3〜51 px
ms02page01           右 x=490..512（22 px、alpha=255 4070 画素）
ms02page02           右 1 px + 下 25 px
mapgrathams          右 x=735..1024（289 px、alpha>0 48055 / alpha>=128 1941）
umbacanosketch       右 x=732..877（145 px、alpha>0 1011 / alpha>=128 23）
wantedposter         下 7 px
mysteriumxarxespg1/2 右 7〜14 px + 下 1 px
ms12akaviridiary01/02 下 y=650..1024 の**黒帯**（alpha=255、90.81%）。bbox 内だがタグ外
```

## 2. 原作の UV（命令で確認）

`0x575000` は BookIMG のクワッド生成で、呼び出しは `0x576d63` の 1 件だけ（Lane 2）。

```text
575358: fld [esp+0x14]        ; 1.0（fld1 の保存先、5751f5）
57535c: fmul [esp+0x24]       ; × W（0x576d1f push [esi+0x24]）
575362: mov edx,[eax+0x50]    ; vtable+0x50 = テクスチャ幅
57537d: fdivr                 ; UV u_max = W / texW
5753a1: fld [esp+0x14] → fmul [esp+0x2c] → fdivr / vtable+0x4c (高さ)
                              ; UV v_max = H / texH
```

- したがって **UV は 0..tag/tex（左上原点の crop）**。ストレッチ 0..1 ではない。
  クランプ用の min 命令は無く、比が 1 を超える場合は GL の CLAMP_TO_EDGE に任せる形。
- タグ矩形の外にあるアートは原作でも切れる（上表の 31 件）。bbox を UV に足さない。
- 例外 `i_51x61`（タグ 78 > テクスチャ 64）は UV が 78/64 = 1.219 になるので、
  クワッドが端テクセルで埋まる（引き伸ばし）。

## 3. 状態

- 紙（book_background）は別途 `docs/evidence/273/01_img_draw.md` と 02 で扱う。
- IMG の crop 実装は `ui_book_reader.cpp` の `drawBookImage`（テクスチャ寸法を UV に使う）。
