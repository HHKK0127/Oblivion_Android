# #273 — 紙（book_background）の A4R4G4B4 描画

計測日: 2026-12-15。emulator-5554、1920x1200 / 240dpi。

## 1. 入力（Lane 1 の実測と一致）

```text
book_background.dds  2048x1024 A4R4G4B4(masks 0f00/00f0/000f/f000)
  alpha>0 bbox 1150x854 @ (1,0)、右 897 / 下 170 は透明、画布の 53.41% が alpha==0
  dds_decode_a4r4g4b4.h で再デコード → ok=1 2048x1024 bbox 1150x854 @ (1,0)（一致）
book_mark.dds        128x1024、bbox 70x840 @ (0,0)（栞、描画は未接続）
```

## 2. 実装

```text
assets/dds_decode_a4r4g4b4.h   A4R4G4B4 専用（DXT3/DXT5 と分岐を共有しない）
                                16bit を (A4,R4,G4,B4) → ×17 の straight RGBA
ui/book_image_texture.h        DXT デコーダで落ちたときだけ A4R4G4B4 を試す
ui_book_reader.h/.cpp          paperTexture_（LRU 外、8MB を実バイトで保持）を遅延生成し、
                                クワッドを UV bbox で描く。失敗時は旧単色クワッド
UV                              (1/2048, 0) .. (1151/2048, 854/1024) = (0.000488, 0) .. (0.562012, 0.8340)
矩形                             design 1152x856 @ (192,52) → device 240/65/1680/1135（不変）
```

## 3. 実機（1 枚）

```text
logcat: book paper: Book/book_background.dds -> texture 211 (2048x1024, 8388608 bytes)
保存:   50_after_paper.png（0x0008DCCB '16 Accords of Madness, v. VI'）
```

画素の境界（before = 30_before_8DCCB.png の単色クワッド 240/65/1680/1135 と比較）:

```text
左   x=239 は scene (74,101,58)、x=240 は本 (138,99,63)      → 左端 240 一致
右   x=1679 は本 (53,30,19)、x=1680 は scene (82,109,58)     → 右端 1680 一致（排他）
上   x=600  y=65 は sky と本の混色 (126,144,170)、y=66.. 本  → 上端 65 一致（テクスチャ上端が半透明縁）
      x=900/1500 でも y=66 から本、x=300/350 は y=67 から本（上端の曲線）
下   紙の下端 1135 以深は HUD/黒帯。x=1500 では y=1128..1134 が本の革の下端（旧は 1134 まで単色）
      → 矩形は旧と同じ 1135 で、テクスチャの下端数行が半透明の縁
```

- 紙は**等倍（1.0017 倍）のクロップ**で描かれ、旧 240/65/1680/1135 の矩形から動いていない。
- UV を bbox 端にしたのは透明 2px を混ぜないため（矩形比 1152/2048・856/1024 だと右・下に透明が出る）。

## 4. 未確認

- book_mark.dds（栞）の描画位置（XML から別途）。
- menu の `<image>` 要素一般の描画（今回の Book の紙のみ）。
