# #273 — y 上向きの実機確認

計測日: 2026-12-15。emulator-5554、1920x1200 / 240dpi。実装は `baseline = 行 y + getTextCapHeight(bodyScale_)`、
画像上端 = baseline - tagH * canvasScale、下端 = baseline（`05_img_y_anchor.md`）。

## 1. 基準値（実測）

```text
bodyTop = 65 + 61*1.25 = 141.25 device、行送り = 35*1.25 = 43.75
capHeight = 35.0 device（0x73a62 行 1 'T' のインク 186..220、行 y=185。getTextCapHeight = 28*1.25）
→ 行 0 の baseline = 176.25 device（推定の 167 ではなく capHeight 35 で計算される）
```

## 2. 4 冊の画素

```text
80_after_yup_3aa3.png    0x00003AA3 Tome of Unlife（MS02Page01/02 490x650 が行 0）
  画像四角: 上端 176.25-812.5 = -636.25、下端 176.25（上端は画面外）
  ms02page01 のアート bbox y 5..643 → 下端予測 = 176.25 - (650-644)*1.25 = 168.75
  実測: 左ページの非紙の最終行 = 166、右ページ = 157（AA と画像側の透明縁）
  → 下端は baseline 付近。上端は画面外（上端が見えているなら下向き）

81_after_yup_185377.png  0x00185377 Lithnilian's Research Notes
  ESM は本文 18 行 + 画像行 → 19*35 = 665、画像行 +35 で 700 > 680 → 画像は 2 ページ目の行 0
  （1 ページ目の 11 行の後ではない。前の行を覆う検体にはならない）
  sq04sketches01 のアート bbox y 88..628 → 下端予測 = 176.25 - 812.5 + 628*1.25 = 148.75
  実測: 右ページの非紙の最終行 = 150 → 一致

82_after_yup_73a62.png   0x00073A62 The Legendary Sancre Tor（d_80x61 タグ 80x61）
  DESC 先頭に <DIV align=center> の改行があり、画像行は行 6（y = 403.75、baseline = 438.75）
  予測: 上端 438.75-76.25 = 362.5、下端 438.75
  実測: 赤い D のインク bbox y 366..437（上端の AA とアート行 1..61）、
        本文 'uring the Skyrim' のインク 404..442 と同一行 → 下端 = baseline
        （下向きなら四角は 403.75..480 になる。実測は 366..437 で一致しない）

83_after_yup_8dcca.png   0x0008DCCA 16 Accords of Madness, v. IX（v_63x62、タグ 63x62）
  画像行 'aermina,s Tale' の前の行 'Volume IX' に重なる
  実測: 赤い V のインク y 406..479 / 'Volume IX' のインク 390..441
        → V の上端 406 は前の行の帯（390..441）の中。画像は後から描かれるので前の行の上に出る
        （旧 stretch 時に見えていた 'Volume IX' の V の上に赤い V が被る）
```

## 3. 判定

- 条件1 0x3AA3 の画像下端が baseline 付近・上端が画面外: PASS（166/157 と予測 168.75）
- 条件2 0x185377 のアート下端が予測 148.75 に一致: PASS（実測 150）
- 条件3 画像が前の本文行の上に描かれる（0x8DCCA）: PASS（V 406..479 が 'Volume IX' 390..441 に重なる）
- 条件4 0x73A62 の D が baseline を下端に上へ伸びる: PASS（366..437、下向き予測 403.75..480 と不一致）

## 4. 未確認

- 0x185377 の「本文 11 行が画像に覆われる」絵は存在しない（画像が 2 ページ目の行 0 に落ちるため）。
  覆いの検体は 0x8DCCA に差し替えた。
- `ds:0xb3f9b0` = 0 の検算は静的（`05_img_y_anchor.md` §3）。
