# #273 — IMG の UV crop（実機確認）

計測日: 2026-12-15。emulator-5554、1920x1200 / 240dpi。同一ビルド（紙 + crop）。

## 1. 実装

```text
ui/book_image_uv.h    bookImageUvMax(tagW, tagH, texW, texH) = min(1, tag/tex)
ui_book_reader.cpp    drawBookImage はテクスチャ実寸（imageTextureDims_）を UV に使い、
                      UV = (0,0)..(uMax,vMax)。矩形はタグ寸法 × canvasScale のまま
                      （ストレッチ前の 0..1 は削除）
```

- 根拠: 原作の `0x575000`（BookIMG クワッド）が `W / getWidth`、`H / getHeight` を UV に使う
  （`0x575358..0x575381`、`0x5753a1..0x5753ce`、vtable+0x50/+0x4c）。詳細は
  `docs/evidence/273/02_img_uv_and_bbox.md`。

## 2. 検体

```text
60_after_mysticism_m65x62.png   0x0002458B 'Mysticism'
  logcat: book IMG: Book/fancy_font/m_65x62.dds -> texture 214 (128x64, 32768 bytes)
  tag 65x62 / テクスチャ 128x64 → UV = 65/128 x 62/64 = 0.5078 x 0.9688
  画素: 段落頭の赤い M は 1:1 の大きさで、タグ 65 幅の枠いっぱいに見える。
        ストレッチ時代なら 128 幅全体が 65 に潰れて字幅 33px になるはずだった。
        後続の本文は M の右から同じ行で続く（"Mysticism is the school..." の残り）。

70_after_elytra_i51x61.png    0x00069876 "An Elytra's Life"
  logcat: book IMG: Book/fancy_font/i_51x61.dds -> texture 216 (64x64, 16384 bytes)
  tag 78x61 / テクスチャ 64x64 → UV = min(1, 78/64)=1.0 x 61/64 = 1.0 x 0.9531
  画素: 頭の赤い I は 64px のテクスチャが 78 幅の枠へ横に引き伸ばされて
        枠を埋める（クランプが効いている）。後続は "t is a strange life"。
```

## 3. 判定

- 条件1 crop（UV=tag/tex）が効き、ストレッチの潰れ（m_65x62 の 0.508 倍）が消えた: PASS
- 条件2 例外タグ 78 > 64 が 1.0 でクランプされ、枠を埋める: PASS
- 条件3 レイアウト不変（トークンの advance はタグ寸法のまま、行の続きの位置が同じ）: PASS

## 4. 未確認

- y の向き（Lane 3 `tmp/re/v907_img_y_axis.md` 待ち）
