# 前進 = `+0x24 + 0x2c + 0x30`（tahoma はほぼ幅−1）— 実装と 8 冊再測

日付: 2026-12-12 / 端末 `emulator-5554`（1920x1200, 240dpi, `canvasScale=1.25`）
コード: `app/src/main/cpp/ui/text_renderer.cpp` の `.fnt` ローダ、`oracle_wrap.py` の `load_advances`。

## 1. 命令

`0x577120`（1 文字の前進を計算）:

```
577155  lea  ecx,[edx+ecx*8+0x128]   ; record = [font+0x38] + 0x128 + char*0x38
57715c  fcomps [ecx+0x24]            ; 0 と record+0x24
577164  jnp  0x57716e                ; 等しい → 0 幅
577166  flds [ecx+0x30]              ; 非 0 → +0x30
577169  fadds [ecx+0x2c]             ;        +0x2c
57716e  fldz                         ; 等しい場合の 0
577170  fadds [ecx+0x24]             ;        +0x24
577173  call 0x9828c0                ; float → int（丸め）
57717a  mov  [esi+0x24], eax         ; run の幅
```

→ 前進 = `record+0x24 + record+0x2c + record+0x30`（`+0x24 == 0` の record だけ 0）。

## 2. record の実体

全 5 フォントが `296 + 256*56 = 14,632` バイト（ヘッダ 296、56B×256、codepoint そのもの）。
14 float の並び（UV 4 隅の実値で確認）:

```
[0]      padding
[1..8]   UV quad: u0,v0, u1,v0, u0,v1, u1,v1
[9]      ink width
[10]     ink height
[11]     left side bearing
[12]     right side bearing
[13]     vertical offset（前進には使われない）
```

- tahoma の `tahoma_bold_small.fnt`: 非空 141 record 中 **140 が `(+0x2c,+0x30)=(0,-1)`**。
  'A' は w=17、bearings 0/-1 → **前進 16**（port の旧値 17）。
- 例外 1 件: **cp=236 `ì`**、w=8、bearings -1/-1 → 前進 **6**。特別扱い不要（同じ式）。
- フォントごとに実値が違う: `handwritten` の 'A' は (34,-4,-2) → 28、
  `daedric_font` の 'A' は (25,0,0) → 25。`kingthings_shadowed` は (35,0,-4) → 31。
- 最小前進は tahoma 4（`'`）、handwritten 2、daedric 1。負値は 0 件。
- 旧ローダで `f[0]` が常に -1 に見えたのは、8 バイトずらして読んでいたため
  （`f[0]` = 前 record の `+0x30` = -1）。今回 base 296・codepoint 索引に直した。

## 3. 実装

- `text_renderer.cpp`: `GLYPH_START_OFFSET=296`、`GLYPH_COUNT=256`、索引は codepoint。
  `advance = f[9] + f[11] + f[12]`。UV は `f[1],f[2],f[3],f[6]`、幅 `f[9]`、高さ `f[10]`。
- 旧実装との差は前進だけで、UV・幅・高さは 141 record すべて同値（python で全数比較、diff 0）。
- 影響は Oblivion フォント（`FontType != Roboto`）の全 UI テキスト。TTF 側は不変。

## 4. 実測（8 冊、`paginate:` ログ）

```
書物                              adv=w (旧)   adv=w+a+b (新)
---------------------------------------------------------------
0x0008DC4A Crumpled Piece of Paper      4            4
0x0006B5C0 Letter                       6            6
0x0006B5D3 Handbill                     3            3
0x00071D50 Public Notice                5            5
0x0008DCCB 16 Accords of Madness v.VI  75           71
0x000B162F House Upper Wall Hangings    6            5
0x00185934 Ancotar's Journal           57           55
0x0008209A Alyssa's Journal            78           73
```

- 新モデルでオラクルと **8 冊すべて chars・lines・境界一致、`RESULT failures= 0`**。
- 生ログは `16_advance_log.txt`。
- 変化は長い本だけ（2958 字で −4 行）。1px/字 × 約 3000 字を 71 行で割ると
  約 42px/行で、637px 行の 6.6%。オーダーが合う。

## 5. 陰性対照（旧モデルで判別できるか）

同じログを `adv=w` で突合:

```
0x0006B5C0 lines 6/6 ok
0x0006B5D3 lines 3/3 ok
0x00071D50 lines 5/5 ok
0x0008209A lines 78/73 MISMATCH
0x0008DC4A lines 4/4 ok
0x0008DCCB lines 75/71 MISMATCH
0x000B162F lines 6/5 MISMATCH
0x00185934 lines 57/55 MISMATCH
negative-control mismatches: 4
```

- 短い 3 冊は両モデルで同じ、長い 4 冊だけ旧モデルが落ちる。
  → −1 の実装が行数に効いており、測定は両モデルを判別している。

## 未確認（261.2.4 / 261.2.5）

- space（cp=32）の record は空。port は `fontSize*0.35` を合成したままで、
  原作の空白幅の出所は未確定。
- `<br>` 直後の先頭空白は port が保持している。原作が落とすかは未確定
  （`<br> + space` は 887 冊で 35 件、`<br> + CR` は 14,175 件）。
- この 2 点が閉じるまで 1a-2 のページ境界は確定しない（`261.2` の blocker）。
- 他の UI（メニュー等）の文字間隔は RaceSex の 1 画面だけ確認した（§7）。inventory 等は未確認。

## 6. 符号と件数（指摘対応）

- 符号: `.fnt` の `+0x24 / +0x2c / +0x30` は 4 バイト IEEE float。cp=236 の実バイトは
  8.0 = `00000041`、-1.0 = `000080bf`、-1.0 = `000080bf`。exe も
  `flds [ecx+0x30]` / `fadds [ecx+0x2c]` / `fadds [ecx+0x24]`（0x577166..0x577170）で
  float として読む。port の宣言は `const float* f`（`text_renderer.cpp:949`）、
  `advance = f[9] + f[11] + f[12]`。**signed char ではないので 255 にならない**。
- 件数: 全 5 フォントが **14,632 B = 296 + 256×56（1 フォントあたり）**。合計 73,160 B。
  非空 record は tahoma 141 / kingthings_regular 141 / kingthings_shadowed 141 /
  handwritten 140 / daedric 56。**141 は tahoma の非空数**で、ローダの上限ではない。
- ローダ: `GLYPH_COUNT=256` を回し、`off + GLYPH_STRIDE > fntSize` で break
  （`text_renderer.cpp:947`）。ファイル長から件数を出し、256 で頭打ち。141 決め打ちは無い。
- `f[10]`（40 バイト目）は **ink height** で `g.height` に使う（`text_renderer.cpp:966`）。
  前進には入らないだけで、飛ばしているわけではない。

## 7. menu 1 画面（回帰確認）

`17_menu_racesex_adv.png`（`emulator-5554`、1920x1200、新 APK）。RaceSex の
Player / Race / Face / Hair / Eyes / Age / Complexion / Done が重なり・切れなく読める。
前進 −1 で詰まるが、ラベルの重なりは見えない。before は未撮影（旧 APK の再ビルドが必要）
なので、画素差分ではなく目視の回帰確認。inventory 等の他画面は未確認。

## 8. 空 record の実値（指摘対応）

- 空 record は 3 フィールドとも 0 ではない。tahoma の cp=0..5 は
  `f9=f10=f11=0, f12=2.0`（bytes `00000000000000000000000000000040`）。
- space (cp=32) は `f9=f10=f11=0`、`f12` がフォントごとに
  **8.0 (tahoma) / 11.0 (kingthings_regular) / 14.0 (kingthings_shadowed) /
  17.0 (handwritten) / 19.0 (daedric)**。
- ローダは `f1==f2==f3==f9==0` でスキップ済み。exe も `0x577120` の
  `fcomps [record+0x24]` が 0 なら 0 幅（0x57716E）。よって未使用コードポイントが
  幅を持つことはない。**スキップ条件の追加は不要**。
- `f12` が space だけ大きいのは、空 record の既定値（2.0）とは別の意味を持つ可能性がある。
  これが空白幅の候補（§9）。

## 9. 空白幅（261.2.4・未決）

- cp=32 の record 実バイト（tahoma）: `f9=0, f10=0, f11=0, f12=8.0`
  （`+0x24..+0x30` = `00000000 00000000 00000000 00000040`）。
- 前進を計算する 2 箇所はどちらも space で 0:
  - `0x577120`（`0x57715C`）: `+0x24==0` → 0。
  - `0x576F30`（`0x576FFA`）: `2*+0x24==0` → 0。
- `0x576AB0`（行レイアウト）が読む float 定数 `0xA68A7C/80/84` は
  0.1294 / 0.2314 / 0.4588 で、RGB 色（青系）であり空白幅ではない。
- port の `fontSize * 0.35f`（`text_renderer.cpp:973`）は**この 1 箇所だけ**で、
  コメント・出典なし。tahoma では 7.7 で、record の `f12=8.0` と 0.3px 差。
- 未決: 空白の実幅を layout 側（語間ギャップ）が持つのか、font オブジェクトの
  既定値なのか。`f12` を空白幅として採用する根拠はまだ命令で取れていない。
  **推測で 0.35 を置き換えない**（261.2.4 は open のまま）。
- 追加の探索（2026-12-12）:
  - テキスト帯の `cmp $0x20` は `0x578B18`（0x20 未満を捨てる）だけ。
  - `0x574E00` の `test $0x20,%al` はタグのフラグビットで、空白文字ではない。
  - `0x59106E` はファイル名検証（先頭が NUL/空白なら return）、
    `0x5850A0/CF/E2` はタグのトークナイザ（`<` `>` `/`）。
  - `0x592390..0x593500` と `0x576AB0..0x578960` に空白専用の `cmp 0x20` は無い。
  - float 定数 `0xA379B4=2.0 / 0xA40098=255.0 / 0xA6B1F0=-1e9 / 0xA2FAA0=0.0` は
    空白幅ではない。
  - `book_menu.xml` の `book_page_1_text` は `wrapwidth` / `wraplimit` / `font` だけで、
    `spacing` / `spacewidth` / `kerning` を持たない（`<user7>=32` は lineheight）。
  - → 空白幅の供給経路はまだ特定できていない。残る候補は font オブジェクトの
    既定値か、font loader が `f12` を space 用に退避している経路。
    `0x828`（cp=32 の record）の直接参照は 0 件。
  - **0.35 は置き換えない**: f12=8.0 は候補だが、採用を裏付ける命令が無い。
    7.7 との差は 0.3px で、19 冊の行数は現状で一致している。261.2.4 は open。
  - **[解決 2026-12-12]** `0x57478E`/`0x574794` が space record の `+0x30`（0x858）を
    `+0x24`（0x84C）へ移していた。供給経路は `[確定(命令)]`。`f12` を採用し、
    19 冊を再測（16 Accords 71→73 / Alyssa 73→75、failures=0）。詳細は
    `21_space_f12.md`。261.2.4 は close。


## 10. `<br>` 直後の先頭空白（261.2.5・確定）

```
5787CF  add dword [esp+18h],1   ; BR は保留改行を +1 するだけ
5787D4  jmp 0x577DF8            ; バッファ長・空フラグのリセットは無い
```

- `0x577B40`（保留改行を消費して run を追加）の範囲に `cmp ...,0x20` は 0 件。
- → `<br>` はバッファを空にしない。直後の空白は run として残る。
  port の「先頭空白を保持」は原作と一致（` Volume VI` はそのまま）。
- 887 冊の `<br> + space` は 35 件だけなので、見た目への影響は限定的。

## 11. inventory（dense 画面の目視）

- `18_menu_inventory_adv.png`（`openmenu inventory` で開く）。
- `Leather Helm30` / `5 Health Potion15` のように、アイテム名と数値列が接触して見える。
  固定 x の列レイアウト由来に見えるが、**旧 `adv=w` の before を撮っていない**ため
  前進変更との因果は未確認。前進 −1 は文字を狭くする方向なので、旧モデルなら
  接触はさらに悪化するはず（推定）。
- 文字そのものの重なり（グリフ同士）は見えない。列接触は別チケット（inventory レイアウト）。
