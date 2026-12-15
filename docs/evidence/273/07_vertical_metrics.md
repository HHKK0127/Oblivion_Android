# #278 — 本文の縦位置（行 y = acc + 35、baseline = 行 y）

計測日: 2026-12-15。emulator-5554、1920x1200 / 240dpi。ビルド apk_win8。

## 1. 変更

```text
ui_book_reader.cpp renderBody
  旧: baseline = y + getTextCapHeight(bodyScale_)   (= y + capBaseline(27)*1.25 = y + 33.75)
      renderText(run, x, y)                         (= 行 y がインク上端)
      imageTop = baseline - H
  新: linePitch = 35 * canvasScale (= 43.75)
      baseline  = y + linePitch                    (exe の z 面 = acc + 35 design)
      glyphTop  = baseline - 21 * canvasScale      (kingthings_regular.fnt 'A' g34 = 21)
      renderText(run, x, glyphTop)
      imageTop  = baseline - H                     (式は不変)
      y(acc)   += linePitch                         (ページ数・折返しは不変)
```

- getTextCapHeight への依存を削除。行高は `0xb12e08[face]` = 35 のまま。
- `kKingthingsGlyphTopXml = 21`（.fnt 'A'/'T'/'I' の +0x34）。非大文字グリフは従来どおり
  アトラスの baseline 揃え（capBaseline 27）で描かれる（[部分確定]、下の未確認参照）。

## 2. 予測と実測（device px）

```text
行 k のインク上端 = 158.75 + 43.75k、baseline = 185.0 + 43.75k、画像上端 = baseline - H*1.25
```

```text
90_after_vm_3aa3.png  0x3AA3（MS02Page01/02 490x650、行 0）
  baseline = 185.0（旧 175.0 → +10 device、受入の訂正どおり）
  MS02Page01 アート bbox 下端 texel 643 → 予測 176.25、実測 非紙の最終行 175（フェード）
  MS02Page02 は 167 でフェード（texel 636 付近、クロップ端 650 の手前）
  四角の下端 = baseline。画像の上端は画面外（不変）
91_after_vm_73a62.png 0x73A62（d_80x61、行 6）
  baseline = 141.25 + 7*43.75 = 447.5
  赤い D インク: 予測 371.5..447.5、実測 373..446
  本文 'uring the Skyrim' のインク: 予測上端 421.25、実測 422..459
  タイトル行（行 1）: 予測上端 202.5、実測 203..240
  次行（行 7）: 予測 465、実測 465..547
```

- 相対関係（原点に依存しない）:
  - 画像下端 == baseline（D の下端 446 / 四角下端 447.5、AA 1.5 px）
  - 本文インク上端 == baseline - 21*1.25 = baseline - 26.25（422 vs 421.25、AA 0.75 px）
- 絶対値は要素原点 = paper + 61（bodyTop）を仮定。Lane A（tmp/re/v909_elem_origin.md）で
  確認するまでは [部分確定]。

## 3. 判定

- 条件1 0x3AA3 アート下端 176 付近・上端は画面外: PASS（実測 175、予測 176.25）
- 条件2 0x73A62 の D 下端 447.5 付近・本文インク上端 421 付近: PASS（446 / 422）
- 条件3 画像下端 == baseline が両冊で成立: PASS（相対で一致。+10 device の移動も両冊）
- 条件4 本文インク上端 158.75 が紙の上端 65 より下: PASS（行 1 の 203、行 6 の 422）

## 4. 未確認

- 要素原点が paper + 61 か（Lane A v909）。不一致なら絶対値だけ動く
- 非大文字（'o', 'g', ',', "'" 等）の縦位置: port はアトラスの baseline 揃え（capBaseline 27）、
  原作は .fnt g34 に従う（例 "'" は g34=22, g28=11 で baseline - 22 から baseline - 11）。
  1 px 前後の差と、'' が baseline に落ちる点はこの変更の前から。別途詰める
- g28 - g34 + FontData[0] = 27-21+28 = 34 と実測行送り 35 の 1 の差（記録のみ、34 は採らない）
