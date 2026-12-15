# #273 — BookIMG の y アンカー（上向き）と本文の位置

計測日: 2026-12-15。RE: `tmp/re/v906_img_run_y.md` / `tmp/re/v907_img_y_axis.md`（Lane 2 / Lane 3）。

## 1. 原作の命令（確定）

```text
0x575000  BookIMG のクワッド（xref は 0x576d63 の 1 件。menu <image> は TileImage 0x591600 で別経路）
  v0 = (x,   0, z+H)  UV (0,      0      )   ← テクスチャ上端
  v1 = (x,   0, z  )  UV (0,      H/texH )
  v2 = (x+W, 0, z+H)  UV (W/texW, 0      )
  v3 = (x+W, 0, z  )  UV (W/texW, H/texH )
  UV = W/texW, H/texH（0x575358..0x5753ce）        → crop（前項）
  z は行カーソル。行送りは 0x576c62 fisub（1 行ごとに減算）
  +z が画面の上: TileText 0x5923e4 fchs（trait y → node z = -y）、
                TileImage 0x58eefd fchs（高さを -h にして下向き）
  グリフ 0x573f10 は v0.z = z + g34（'A' は g34=21, g28=27）で z がベースライン
→ 画像は z（ベースライン）を下端に、上へ H だけ伸びる: [baseline - H, baseline]
```

## 2. port への写像

```text
port の renderText の y は cap 上端（text_renderer.cpp:568 のコメント）
baseline(画面 y) = 行 y + TextRenderer::getTextCapHeight(bodyScale_)
画像の上端       = baseline - token.height * canvasScale
画像の下端       = baseline
```

- 画像の下（本文の次の行）は従来どおり y += 35 * canvasScale（画像の高さは acc に載らない）。
- よって画像は直前の行の上へ重なり、下行は画像の下にそのまま続く。

## 3. 行カーソル初期値 `ds:0xb3f9b0` の検算

```text
0xb3f9b0 は 0xb3f9a8 から始まる 3 float（x/y/z）の z（0x48b15e が [eax],[eax+4],[eax+8] を読む）
.ex の .data セクション: vsz 0xa9c1c / raw size 0x30c00、0xb3f9b0 は raw の外（offset 0x3d9b0）
  → ローダが 0 で埋める .data 末尾（未初期化）
書き込み命令 0 件: 0xb3f9a8 / ac / b0 への mov [mem] は objdump 全体で 0
  参照 407（0xb3f9a8 系）はすべてロード。アドレスを取る命令も
  `mov eax,0xb3f9a8`（getter 0x4d7721、直接 call 0 件）と `push 0xb3f9a8`（0x442ec2 / 0x4818e4 で
  0x959d60 の引数 = 読み取り専用の既定ベクトル）だけ
→ 実行時の値は 0（定数）。予測値の定数ずれは無い
```

## 4. 予測値（実機確認の前に置く）

```text
行 0 の baseline = bodyTop(141.25) + capHeight(≈25.75) ≈ 167 device
650 の画像: 上端 167-812.5 = -645.5、下端 167 → 見えるのは下端 167 device（20%）
1024 の画像: 上端 167-1280 = -1113、下端 167 → 見えるのは下端 167 device（167/1280 = 13%）
10 行進んだ位置の画像 (0x185377 は 11 行後): baseline ≈ 648 → 上端 -164、80% が見える
→ 0x3AA3 は最悪ケース。0x185377 を代表の 2 本目に撮る
```

## 5. 未確認

- 実機の画素確認は本変更のビルド後（0x3AA3 と 0x185377）。

## 6. 行 z の store（acc か acc + 35 か）の決着

`tmp/re/v908_row_z_store.md` の実命令:

```text
576bdc  [esp+0x28] = ds:0xb3f9b0 (0)
576c4b  eax = [line+0x20] (本文 0)
576c52  add eax,[line+0x18] (行高 35。0x577373 が全行に設定、行 0 も含む)
576c62  fisub [esp+0x1c]       ; z -= 35（描画の前）
576c66  fstp [esp+0x28]        ; 行 k の z = -35(k+1) = -(acc_before + 35)
```

- **acc + 35 の枝**。z 面は行 k で 35(k+1)（要素原点から）。画像の下端 = z 面 = port の
  `baseline = 行 y + capHeight(35 design)` と一致 → 画像・本文の位置は**変更しない**。
- 実 .fnt（Misc BSA の `fonts/kingthings_regular.fnt`、fontSize 28.0）: 'A' は
  ink w=27 / h(+0x28)=27 / vert(+0x34)=21。よって原作のインク上端は `35k + 14`（原点基準）。
  port は `35k`（bodyTop 基準）なので、要素原点と bodyTop の対応（14 design の差）が残る未決。
  これは新規タスク「テキスト縦メトリクス」で詰める。
