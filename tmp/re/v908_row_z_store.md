id: v908
title: v908 — 行 z の store（acc か acc + 35 か）と .fnt の縦メトリクス
claim: ページ判定の acc（別物）:
status: confirmed
kind: 記録
targets: 0x577373, 0x573f10, 0x576d44, 0x577337, 0x577710, 0xb12e08, 0xb3f9b0
evidence: 本文参照
created: 2026-12-15
split: none
claims:
  - {target: -, status: hypothesis, text: "576bdc mov [esp+0x28],edx ; edx = ds:0xb3f9b0（.data 0 埋め末尾、書き込み 0 件で 0）"}
  - {target: -, status: hypothesis, text: "576c4b mov eax,[ecx+0x20] ; 行ノード +0x20（本文では 0。ctor 0x577710 が 0 初期化）"}
  - {target: -, status: hypothesis, text: "576c52 add eax,[ecx+0x18] ; + 行の高さ（本文 35: 0x577373 が 0xb12e08[face] を代入）"}
  - {target: -, status: hypothesis, text: "576c5e mov [esp+0x1c],eax"}
  - {target: -, status: hypothesis, text: "576c62 fisub [esp+0x1c] ; z -= (0 + 35)"}
  - {target: -, status: hypothesis, text: "576c66 fstp [esp+0x28] ; z を保存"}
  - {target: -, status: hypothesis, text: "576c70 mov ebx,[esp+0x28] ; この行は新しい z で描かれる（0x576d44 で vec[2] に ebx）"}
  - {target: -, status: hypothesis, text: "577943 eax = [line+0x18] + [page+0x14] + [line+0x20] ; 680 と比較"}
  - {target: -, status: hypothesis, text: "5779ab [page+0x14] += [line+0x18] + [line+0x20]"}
  - {target: -, status: hypothesis, text: "[line+0x18] は 0x577373（行ノード生成 0x577337 の直後）で全行に設定される（行 0 も含む）。"}
  - {target: -, status: hypothesis, text: "## 2. グリフの縦位置（0x573f10）と実 .fnt"}
  - {target: -, status: hypothesis, text: "573f6a fld [ecx+0x34] ; glyph +0x34 = 縦オフセット（実 .fnt の f[13]）"}
  - {target: -, status: hypothesis, text: "573fb0..573fb6 fld [ecx+0x34] + [edx+0x8] - [ecx+0x28] ; v1.z、+0x28 = インク高（f[10]）"}
  - {target: -, status: hypothesis, text: "'A' ink w=27 h(+0x28)=27 lsb=0 rsb=-1 vert(+0x34)=21"}
値表: claims.tsv#46272-46285, targets.tsv

# v908 — 行 z の store（acc か acc + 35 か）と .fnt の縦メトリクス

計測日: 2026-12-15。入力: `/mnt/d/re/Oblivion.exe`（objdump_text.txt）、`Oblivion - Misc.bsa` の
`fonts/kingthings_regular.fnt`（14632 B、抽出して /tmp/opencode/kingthings_regular.fnt）。

## 1. 行 z の作り方（命令）

```text
行カーソル z:
  576bdc  mov [esp+0x28],edx        ; edx = ds:0xb3f9b0（.data 0 埋め末尾、書き込み 0 件で 0）
行ループ（1 行ごとに、描画の前に減算する）:
  576c4b  mov eax,[ecx+0x20]        ; 行ノード +0x20（本文では 0。ctor 0x577710 が 0 初期化）
  576c52  add eax,[ecx+0x18]        ; + 行の高さ（本文 35: 0x577373 が 0xb12e08[face] を代入）
  576c5e  mov [esp+0x1c],eax
  576c62  fisub [esp+0x1c]          ; z -= (0 + 35)
  576c66  fstp [esp+0x28]           ; z を保存
  576c70  mov ebx,[esp+0x28]        ; この行は新しい z で描かれる（0x576d44 で vec[2] に ebx）
ページ判定の acc（別物）:
  577943  eax = [line+0x18] + [page+0x14] + [line+0x20] ; 680 と比較
  5779ab  [page+0x14] += [line+0x18] + [line+0x20]
→ 行 0 から z = -35。行 k の z = -35*(k+1) = -(acc_before + 35)。描画 z は acc ではなく acc + 35。
  [line+0x18] は 0x577373（行ノード生成 0x577337 の直後）で全行に設定される（行 0 も含む）。
```

## 2. グリフの縦位置（0x573f10）と実 .fnt

```text
573f6a  fld [ecx+0x34]            ; glyph +0x34 = 縦オフセット（実 .fnt の f[13]）
573fb0..573fb6  fld [ecx+0x34] + [edx+0x8] - [ecx+0x28]   ; v1.z、+0x28 = インク高（f[10]）
```

`kingthings_regular.fnt`（fontSize 28.0、glyph record 296 + cp*56、14 float）の実測:

```text
'A'  ink w=27  h(+0x28)=27  lsb=0  rsb=-1  vert(+0x34)=21
'T'  ink w=23  h=27         vert=21
'I'  ink w=11  h=27         vert=21
'o'  ink w=20  h=19         vert=13
'g'  ink w=21  h=25         vert=14
'\'' ink w=10  h=11         vert=22
```

## 3. 帰結（裁定: acc + 35 の枝）

```text
行 k の z 面（画面 y、要素原点から下へ） = acc + 35 = 35(k+1)
グリフ 'A' のインク上端 = 35(k+1) - 21 = 35k + 14、下端 = 35k + 41（高さ 27）
画像の下端 = z 面 = 35(k+1)（＝ port の baseline = 行 y + capHeight 35 と一致）
```

- 裁定の枝では「acc + 35 → port の本文はほぼ正しく、画像も現状のままで正しい」なので、
  本文の開始位置と画像下端は**変更しない**（commit なし）。
- 残る未決（新規タスクへ）: 要素原点（テキスト要素の z=0 面）が port の line 0 の y（bodyTop 61 design）
  と同じか。原点 = bodyTop と仮定すると、原作のインク上端は `bodyTop + 35k + 14`、port は
  `bodyTop + 35k` で 14 design（17.5 device）の差が出る。原点が 47〜48 なら port と一致する。
- 参考: v900 の行高式 `f2i(g28 - g34 + FontData[0])` は 'A' で 27-21+28 = 34 だが、実測の行送りは 35。
  1 の差の出所は新規タスクで詰める。
