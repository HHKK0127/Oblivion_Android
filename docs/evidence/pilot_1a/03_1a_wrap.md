# 1a 実測 — 横方向の画素折り返し（幅 510 XML / 実 px 637.50）

日付: 2026-12-11 / 端末 `G0011K0602760BPN` / `versionCode=1000`
ビルド: `assembleDebug` `BUILD SUCCESSFUL in 7m 11s` → `install -r` `Success`

対象: `app/src/main/cpp/ui/ui_book_reader.cpp`（`paginate` / `wrapText` のみ。
`render` は不可触）。`docs/evidence/pilot_1a/02_condition1_user4_user0.md` の
`user0=true → user4=510` を前提にする。

## 実装（1a で入れたもの）

1. 幅は `kBookPageWidthXml = 510.0f` を 1280x960 canvas で換算:
   `canvasScale = min(screenW/1280, screenH/960)`、`bodyWidth = 510 * canvasScale`。
2. 行数上限は無制限（ページ分割は 1a-2）。全行を 1 ページに連結。
3. 早期 return（幅 0）には理由ログ `paginate: no width (textRenderer=... bodyWidth=...)`。
4. 1 行 1 レコードの機械可読ログ:
   ```
   paginate: bodyChars=%zu bodyWidth=%.2f scale=%.2f font=%s screen=%dx%d canvasScale=%.4f linesPerPage=unlimited lines=%zu
   wrapline<TAB>%zu<TAB>%zu<TAB>%zu<TAB>%.2f     # index, startChar, endChar, width
   ```
5. `getLinesPerPage()` は 1a では未使用になったため宣言・定義とも削除（死コードを残さない）。

`renderBody` は `pages[page]` を `\n` で割って描くだけなので、折り返し結果をそのまま描く。
1a の比較は画素ではなく **改行文字インデックス**で行う（ページ境界は 1a-2 の別ゲート）。

## 実測値（ログ原文、`UIComponent` タグ）

端末ログの生行（`screen=1920x1200 canvasScale=1.2500` が幅の根拠）:

```
paginate: bodyChars=124 bodyWidth=637.50 scale=0.85 font=Tahoma Bold Small screen=1920x1200 canvasScale=1.2500 linesPerPage=unlimited lines=6
wrapline	0	0	55	613.87
wrapline	1	56	71	177.61
wrapline	2	72	73	21.51
wrapline	3	74	74	0.00
wrapline	4	75	76	21.51
wrapline	5	77	123	491.98
paginate: bodyChars=177 bodyWidth=637.50 scale=0.85 font=Tahoma Bold Small screen=1920x1200 canvasScale=1.2500 linesPerPage=unlimited lines=8
wrapline	0	0	54	616.51
wrapline	1	55	105	591.00
wrapline	2	106	156	588.75
wrapline	3	157	158	21.51
wrapline	4	159	159	0.00
wrapline	5	160	161	21.51
wrapline	6	162	162	0.00
wrapline	7	163	177	178.30
paginate: bodyChars=149 bodyWidth=637.50 scale=0.85 font=Tahoma Bold Small screen=1920x1200 canvasScale=1.2500 linesPerPage=unlimited lines=3
wrapline	0	0	50	594.22
wrapline	1	51	107	620.42
wrapline	2	108	149	473.01
```

- 幅 = `510 * 1.25 = 637.50`。全行 `width <= 637.50`。
- `font=Tahoma Bold Small` は `setBookStyle(true)` 後の `activeFont`（幅計測と描画が同じ顔）。

## 独立オラクルとの突合（`oracle_wrap.py`）

`oracle_wrap.py` は C++ を呼ばない独立実装:
`Oblivion.esm` の DESC 生バイト → `stripMarkup` 相当 → `tahoma_bold_small.fnt` の
グリフ前進幅（offset 344 / stride 56 / record i = cp i+1、space は `fontSize*0.35`）
→ 貪欲折り返し（`\n` は強制改行、語境界は最後の空白、無ければ文字単位）。

実行:

```
$ python3 docs/evidence/pilot_1a/oracle_wrap.py \
    /tmp/opencode/p1a_0x0008DC4A.txt /tmp/opencode/p1a_0x0006B5C0.txt /tmp/opencode/p1a_0x0006B5D3.txt
.fnt fontSize=22.000 glyphs=142
books with a log block: ['0x8dc4a', '0x6b5c0', '0x6b5d3']

=== 0x0008DC4A DESC=160B bodyChars oracle=124 device=124 maxWidth=637.50
  line 0: oracle[0,55) dev[0,55) width=613.87 dev 613.87 ok
  line 1: oracle[56,71) dev[56,71) width=177.61 dev 177.61 ok
  line 2: oracle[72,73) dev[72,73) width=-- dev 21.51 ok (cp not in .fnt -> CJK path, width not compared)
  line 3: oracle[74,74) dev[74,74) width=0.00 dev 0.00 ok
  line 4: oracle[75,76) dev[75,76) width=-- dev 21.51 ok (cp not in .fnt -> CJK path, width not compared)
  line 5: oracle[77,123) dev[77,123) width=491.98 dev 491.98 ok

=== 0x0006B5C0 DESC=215B bodyChars oracle=177 device=177 maxWidth=637.50
  line 0: oracle[0,54) dev[0,54) width=616.51 dev 616.51 ok
  line 1: oracle[55,105) dev[55,105) width=591.00 dev 591.00 ok
  line 2: oracle[106,156) dev[106,156) width=588.75 dev 588.75 ok
  line 3: oracle[157,158) dev[157,158) width=-- dev 21.51 ok (cp not in .fnt -> CJK path, width not compared)
  line 4: oracle[159,159) dev[159,159) width=0.00 dev 0.00 ok
  line 5: oracle[160,161) dev[160,161) width=-- dev 21.51 ok (cp not in .fnt -> CJK path, width not compared)
  line 6: oracle[162,162) dev[162,162) width=0.00 dev 0.00 ok
  line 7: oracle[163,177) dev[163,177) width=178.30 dev 178.30 ok

=== 0x0006B5D3 DESC=150B bodyChars oracle=149 device=149 maxWidth=637.50
  line 0: oracle[0,50) dev[0,50) width=594.22 dev 594.22 ok
  line 1: oracle[51,107) dev[51,107) width=620.42 dev 620.42 ok
  line 2: oracle[108,149) dev[108,149) width=473.01 dev 473.01 ok

fitted fontSizeMultiplier=1.1500000000000001
RESULT failures=0
```

- 3 冊・17 行すべてで `[startChar,endChar)` が一致。幅も 0.01 px 以内で一致。
  **この一致は「実装とオラクルの一致」であり、原作との一致ではない**（oracle は port の
  モデルを Python で再実装したもの）。原作側の根拠は `05_crlf_ruling.md` の命令
  （`0x58dd8a` の空バッファ判定と `0x58ddc8` のクリア＝連続区切りの畳み込み）で、
  `<br>`/LF の裁定後に原作一致を判定する。
- `fontSizeMultiplier` はログから **1.15** と逆算された。**ただしこの値は原作 XML 由来ではない**:
  `app/src/main/cpp/ui/text_renderer.h:251` の `float fontSizeMultiplier_ = 1.15f;` =
  **port が置いた定数**（`book_menu.xml` に `<scale>` は無い）。したがって
  **絶対幅の一致は port の規約に追従しているだけで独立ではない**。独立なのは行境界と、
  下の「スケール非依存の比」だけである。
  行境界が独立に効く理由: 境界はどのグリフが収まるか＝**前進幅の相対比**で決まる。
  `.fnt` のレコード stride / codepoint 対応（record i = cp i+1）を誤れば、
  スカラー倍では吸収できない形で境界がずれる。

### スケール非依存の比（絶対幅の主張を弱めるための確認）

各行の「`.fnt` 前進幅の総和（mult=1）」と実測幅の比を取る:

| FormID | line | raw(mult=1) | device | ratio |
|---|---:|---:|---:|---:|
| `0x0008DC4A` | 0 | 533.800 | 613.87 | 1.150000 |
| `0x0008DC4A` | 1 | 154.445 | 177.61 | 1.149989 |
| `0x0008DC4A` | 5 | 427.805 | 491.98 | 1.150010 |
| `0x0006B5C0` | 0 | 536.095 | 616.51 | 1.150001 |
| `0x0006B5C0` | 1 | 513.910 | 591.00 | 1.150007 |
| `0x0006B5C0` | 2 | 511.955 | 588.75 | 1.150003 |
| `0x0006B5C0` | 7 | 155.040 | 178.30 | 1.150026 |
| `0x0006B5D3` | 0 | 516.715 | 594.22 | 1.149996 |
| `0x0006B5D3` | 1 | 539.495 | 620.42 | 1.150001 |
| `0x0006B5D3` | 2 | 411.315 | 473.01 | 1.149995 |

比は 10 行で `1.149989..1.150026`（平均 1.150003）に収まり、**単一の大域スケール**
（`BODY_SCALE 0.85 × fontSizeMultiplier 1.15 = 0.9775`）で全行が説明できる。
行ごとの異常倍率は無い。ここまでが独立に言えることで、絶対 px の正しさは port 定数
（0.85 / 1.15 / `atlas.fontSize 22`）に依存する。


## 陰性対照（0 件主張の裏取り）

オラクルが「何も検査していない」わけではないことの確認。ログの
`bodyWidth=637.50` を `600.00` に改ざんして同じオラクルを通す:

```
$ sed 's/bodyWidth=637.50/bodyWidth=600.00/' p1a_0x0008DC4A.txt > p1a_negcontrol.txt
$ python3 docs/evidence/pilot_1a/oracle_wrap.py /tmp/opencode/p1a_negcontrol.txt
  line 1: oracle[51,71) dev[56,71) width=177.61 dev 177.61 FAIL
  ...
fitted fontSizeMultiplier=1.1500000000000001
RESULT failures=4
```

壊した入力で FAIL が出る（行境界が 51 と 56 で食い違う）。オラクルは空回りしていない。

## ホストテスト

```
$ OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh
--- SUITE: UIToggleTests ---
UIToggleTests: Total: 2 | Pass: 2 | Fail: 0
--- SUITE: RaceSexPanelTests ---
Total: 158 | Pass: 158 | Fail: 0
=== HOST RUNNER: ALL GREEN (0 suite(s) failed) ===
```

## 判定

- 1a の実装（幅 = XML 510 × 実スケール、行数無制限、1 行 1 レコードログ）: PASS。
  （スケール 1.25 自体の妥当性は未確認 — 下記「canvasScale=1.25 はバグの疑い」）
- 折り返し境界 == 独立オラクル（3 冊 17 行、`[startChar,endChar)` 一致）: PASS。
  幅は port 定数（0.85 / 1.15 / 22）に依存するため「境界が独立・絶対幅は port 規約」。
- 陰性対照（壊した幅で FAIL）: PASS。
- 退行なし（ホストテスト ALL GREEN）: PASS。

## 未確認 / 次へ送る所見

- **`canvasScale=1.25` はバグの疑い（未確認）**: アプリは `screenHeight=1200` で
  scale を取るが、`dumpsys window displays` の実サーフェスは `app=1920x1128`。
  アプリが nav bar の下まで描いているなら、footer の y（`cp.y + cs.y - 34` ≒ 1160）は
  nav に隠れる。**「1.25 が正しい」とは断定しない**。確認手順は
  `dumpsys window displays` をアプリ前面で取り直して `app=` を読み、前面スクショで
  footer が見えるかを 1 枚で見る。見えていれば「ディスプレイ寸法で scale を取る実装」と
  して記録、隠れていれば項目 4 の画素比較に効くので起票する。
  **2026-12-11 19:30 JST 時点で端末が adb から消えた**（`adb devices` が空、wifi
  `192.168.16.157:5555` は `offline`）ため、この確認は未実施。端末復帰後に最優先で行う。
- **`\r` 行**: **CR は改行でない**（どの走査にも `cmp ...,0x0D` が 0 件。menu テキスト
  走査 `0x58dbd0` は `0x58dcf7 cmp al,0x0A` で LF を行数に数えるだけ）。→ `stripMarkup`
  で CR を落とす実装を入れた。**行数は変わらない**（6→6 / 8→8 / 3→3。`\r` の 21.51px が
  同じ位置の LF 空行 0.00px に置き換わるだけ）。LF は保留のまま触らない。
  前稿の「`0x5769bd` が LF 比較」「`0x584f10` が book 経路」はどちらも誤り（前者は
  `80 3c 0a 00 cmp byte [edx+ecx],0` の誤検出、後者は別経路）。経路と実命令は
  `05_crlf_ruling.md` の「訂正」「追加測定」節。
- **`user4` の false 分岐（260）は 1a で未カバー**: 1a は 510 固定。`user0=false`
  （`DATA` bit0 = 0）の書物は 1 冊も通していない。**1b で `user4` を評価器から取る際、
  bit0=0 の書物を必ず 1 冊混ぜる**（落とすと 260 側が壊れていても気づけない）。
- `\r` の 21.51 px は `.fnt` にグリフが無いため CJK フォールバックの前進幅で決まる。
  オラクル側は Noto のメトリクスを持たないため幅比較の対象外（境界のみ比較）。
- ページ境界・`pagecount`(`0xFEF`) は 1a-2 以降。
