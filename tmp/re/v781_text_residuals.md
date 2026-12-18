id: v781
title: v781 — テキスト描画の残差 4 点（`0x72A0F0` raster / vtable `0xA68A70` / `P+0x0C` / `0x5B0E70`・`0x5BACB0`）
claim: 判定語 [確定(アドレス)] / [部分確定] / [推測] / [未確定]。
status: confirmed
kind: 確定
targets: 0x72A0F0, 0xFCA, 0x5BACB0, 0x5B0E70, 0xA68A70, 0xFCB, 0x58f1ac, 0xFEF, 0xa2faa0, 0x592553, 0x592613, 0x592813
evidence: 部分確定, 推測, 未確定
created: 2026-12-18
split: none
claims:
  - {target: 0x72A0F0, status: hypothesis, text: "# v781 — テキスト描画の残差 4 点（`0x72A0F0` raster / vtable `0xA68A70` / `P+0x0C` / `0x5B0E70`・`0x5BACB0`）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。先頭で再確認済み。"}
  - {target: 0x72A0F0, status: hypothesis, text: "### 1. `0x72A0F0`（「最終 raster」）は UI 頂点の bounding-sphere 構築で、UV にも行列にも触れない `[確定(アドレス)]`"}
  - {target: 0x72a0f0, status: hypothesis, text: "- 関数境界（objdump 実バイト）: `0x72a0f0`（`83 ec 24 sub esp,0x24`）〜 `0x72a6ab`（`c2 08 00 ret 8`）。zword `function_at` も entry / extent `0x72a0f0..0x72a6b0` で一致。"}
  - {target: 0x2c, status: hypothesis, text: "- 呼び出し規約: `__thiscall`。`this=ecx`、arg1=`[esp+0x2c]`（count, int）、arg2=`[esp+0x3c]`（float 配列）、`ret 8`。出力は `this+0x00/0x04/0x08/0x0c` の 4 float。"}
  - {target: 0x30, status: hypothesis, text: "1. arg2 の配列を stride `0x30`（=12 float = 4 点×3D）で走査し、全点の min/max（`[esp+0x1c/0x20/0x24]`=min xyz、`[esp+0x10/0x14/0x18]`=max xyz）を求める（`0x72a170`〜`0x72a42c`）。"}
  - {target: 0x72a45f, status: hypothesis, text: "2. 中心 = `(max+min)×0.5`。`0x72a45f fld QWORD PTR ds:0xa2faa0`＋`fmul`（`0xa2faa0`=0.5 を実読）→ `this+0x00/0x04/0x08`（`0x72a46f`/`0x72a47c`/`0x72a48d`）。"}
  - {target: 0x72a694, status: hypothesis, text: "3. 中心からの最大二乗距離を求め、`0x72a694 call 0x982c30`（sqrtf）→ `this+0x0c`（`0x72a6a3`）。"}
  - {target: 0xa2faa0, status: hypothesis, text: "- 除算命令は **0 件**（`fdiv`/`fdivp`/`fdivr`/`fdivrp` なし）。`fmul` は 0.5 倍（`0xa2faa0`）と二乗（`fmulp st(2),st` / `fmulp st(3),st` / `fmul st(0),st`）のみ。"}
  - {target: 0x28, status: hypothesis, text: "- UV/texcoord を読む命令は **0 件**。読むのは 3D 頂点（12 float 単位）のみ。texcoord 配列（呼出側の `[node+0x28]`）は `0x72A0F0` に渡らない。"}
  - {target: 0x58f27a, status: hypothesis, text: "- 呼出元は `0x58f27a`（`FUN_0058E870` 内、9-slice UV 構築の直後）: `mov eax,[ebp+0xb4]` → `movzx ecx,WORD PTR [eax+0x8]`（arg1=count）＋`mov edx,[eax+0x1c]`（arg2=頂点配列）＋`push edx`＋`push ecx`＋`lea ecx,[eax+0xc]`（this=`node+0xc`）。"}
  - {target: 0x72A0F0, status: hypothesis, text: "- **→ `0x72A0F0` = bounding-sphere（中心+半径）構築関数**。`v755`/ledger の「最終 raster」は誤称 `[確定(アドレス)(negative)]`。`v721`/`v745` の「UV×行列」記述はこの関数には当たらない。"}
  - {target: 0058E870, status: hypothesis, text: "- crop 正規化は `FUN_0058E870` 内 `0x58f1ac`（`u0=cropx/filewidth` の `fdivp st(2),st`）〜 `0x58f25a` で完了し、4 texcoord が `[[ebp+0xb4]+0x28]` に格納される（`v755` §2）。"}
  - {target: 0x72A0F0, status: hypothesis, text: "- raster（`0x72A0F0`）はこの texcoord を引数に取らず、再除算もしない（fdiv 0 件）。"}
  - {target: 0x58F1FA, status: hypothesis, text: "- → **texcoord は crop 正規化済み（`0x58F1FA`〜`0x58F25A`）のまま下流へ渡り、raster 側で生 crop を割る経路は無い。crop 正規化は raster より「前」。**"}
  - {target: 0x58f1ac, status: hypothesis, text: "- E11b（`uMax=(0+800)/1024=0.781`）は、除算が上流 `0x58f1ac` にあることで成立。`0x72A0F0` では成立しない（除算が無い）。"}
  - {target: 0x72A0F0, status: hypothesis, text: "- E11a（TL/TR の UV が異なる）は、`cropx` が上流 UV 段にのみ効く（`v755` §1 の crop→matrix 12 float に `cropx` は無い）ことで成立。`0x72A0F0` は関与しない。"}
  - {target: 0x72A0F0, status: hypothesis, text: "- 「この順序で決まる」の答え: **正規化（crop÷filewidth）が先**。UV×行列の合成は `0x72A0F0` に存在しない。"}
  - {target: 0xA68A70, status: hypothesis, text: "### 2. vtable `0xA68A70` = `NiTList<class TextPage::FontManager *>`（MSVC RTTI） `[確定(アドレス)]`"}
  - {target: 0xa68a70, status: hypothesis, text: "| vtable | `0xa68a70` | slot0 `0x575780` / slot1 `0x46c0d0` / slot2 `0x573d00`（3 slot） |"}
  - {target: 0xac10c8, status: hypothesis, text: "| `[vt-4]` = CompleteObjectLocator | `0xac10c8` | sig=0 / offset=0x0 / cd=0x0 |"}
  - {target: 0x0C, status: hypothesis, text: "| COL `+0x0C` = TypeDescriptor | `0xb131c4` | TD vftable `0xaa3e80`（既知の TypeDescriptor vftable） |"}
  - {target: 0x08, status: hypothesis, text: "| TD `+0x08` = name | — | `.?AV?$NiTList@PAVTextPage@FontManager@@@@` |"}
  - {target: 0xa6aec4, status: hypothesis, text: "- リーダ検算（同一手法で既知 vtable を解決）: `0xa6aec4` → `.?AVTileText@@`（=`TileText`）。`v756`/`v757` の `TileText` と一致 → 手法は妥当。"}
  - {target: 0x577dd9, status: hypothesis, text: "- `0x577dd9`（`0x577dbb push 0x1c` → `0x401f00` malloc → `0x577dd9 c7 00 70 8a a6 00 mov DWORD PTR [eax],0xa68a70`）。"}
  - {target: 0x5789e6, status: hypothesis, text: "- `0x5789e6`（`0x5789c6 push 0x1c` → malloc → `0x5789e6 mov [eax],0xa68a70`、`0x5789f2 mov [eax+0x18],ecx`=pagenum）。"}
  - {target: 0x1c, status: hypothesis, text: "- いずれも確保 `0x1c` B、`+0x4/+0x8/+0xc=0`、`+0x10/+0x14/+0x18` に値を格納。"}
  - {target: 0x10, status: hypothesis, text: "- 注 `[部分確定]`: RTTI 名は Gamebryo の `NiTList<T>` テンプレート実体であり、`v756` がこの node に割り当てた「wrapwidth(`+0x10`)/wraplimit(`+0x14`)/pagenum(`+0x18`)」というフィールド解釈とは意味が噛み合わない。RTTI の解決は `[確定(アドレス)]`、フィールド解釈は `v756` の `[部分確定]` のまま（→ 未確認）。"}
  - {target: 0x0C, status: hypothesis, text: "### 3. `P+0x0C`（out1）の数値的意味 `[部分確定]`"}
  - {target: 00592390, status: hypothesis, text: "- 書き手: `FUN_00592390`（TileText::render）内の色正規化ブロック `0x592553`〜`0x592613` の第 2 出力。"}
  - {target: 0xFCC, status: hypothesis, text: "- ブロックは `HasTrait` ガード付きで red=`0xFCC`（`0x5924bb`）/ green=`0xFCD`（`0x5924db`）/ blue=`0xFCE`（`0x5924ff`）/ alpha=`0xFA7`（`0x592523`）をロード（不在は既定 0）し、定数 `255.0`（double `0xa3ddd8` / float `0xa40098`）で割る。"}
  - {target: 0x50, status: hypothesis, text: "- 出力 4 float は `[esp+0x50/0x58/0x5c/0x60]`（`0x5925ec`/`0x5925fb`/`0x59260a`/`0x592613`）に格納。呼出側が `0x592807/0x592813/0x592817/0x59282c` で `P+0x08/0x0C/0x10/0x14` へ転記（`P=esp+0x70`@`0x59285c`）。"}
  - {target: 0x08, status: hypothesis, text: "- 相対算術: ブロックの出力セルは `P+0x08/0x0C/0x10/0x14` に 1:1 対応（`esp@0x5927cf = esp@0x5925eb`）。→ **`P+0x0C = out1 = 第 2 出力**（`0x592813`）。"}
  - {target: 00578960, status: hypothesis, text: "- 読み手: `FUN_00578960`（layout ヘルパ）`0x578b6a mov eax,[ebp+0x0c]` → `0x578b6d mov [esi+0x2c],eax`（**`P+0x2C := P+0x0C`**）→ render 尾 `0x5928e5 fild [esp+0x98]`（=`P+0x2C`）→ `0x5928fe push 0xFEF` → `0x59290d SetFloat`（`0xFEF`=pagecount）。すなわち **pagecount = `P+0x2C` = `P+0x0C`**（`v758` と一致）。"}
  - {target: 0x592553, status: hypothesis, text: "- 数値（x87 スタック厳密シミュレーション、全チャネル非 0 の主経路）: 命令列 `0x592553`〜`0x592613` をスタックで模擬した結果、4 出力は"}
  - {target: 0xa3ddd8, status: hypothesis, text: "- out0 = `blue/alpha`、**out1 = `255.0`（定数 `0xa3ddd8`、入力非依存）**、out2 = `red`（生値）、out3 = `green/255`。"}
  - {target: 0x592560, status: hypothesis, text: "- 入力 (a,b,g,r) を変えても out1 は常に `255.0`（ブロックが `0x592560`/`0x59258a` で push した定数が `0x5925fb` まで残る）。`fdivrp st(3),st`（`0x5925db`）の解釈を `st3=st0/st3` / `st3=st3/st0` のいずれにしても out1 は `255.0`。"}
  - {target: 0x0C, status: hypothesis, text: "- → **`P+0x0C`（out1）= 定数 `255.0`**。`v758` の「out1 は green 系（`[未確定]`）」推定は本シミュレーションと不一致（`green/255` は out3 側）。"}
  - {target: 0x5B0E70, status: hypothesis, text: "### 4. `0x5B0E70`（`0xFCB`）と `0x5BACB0`（`0xFCA`）の各 site 用途 `[部分確定]`"}
  - {target: 0x5B0E70, status: hypothesis, text: "- `0x5B0E70`（`0x5b0e70` 開始、`83 ec 18 sub esp,0x18`）:"}
  - {target: 0x5b0f0c, status: hypothesis, text: "- `0x5b0f0c push 0xfcb` → `GetFloat`（`0x588bd0`）→ `f2i`（`0x9828c0`）→ `fdiv QWORD [0xa3f3f0]`（`0xa3f3f0`=`5.0` を実読）= **width/5**。"}
  - {target: 0xFAD, status: hypothesis, text: "- 同関数は `0xFAD`(x, `0x5b0ea1`) / `0xFAC`(y, `0x5b0edb`)、および `[esi+0x94]` から stride `0x28` の 5 ブロックのフラグ（`0x5b0f35`〜）を扱う。"}
  - {target: 0xFCB, status: hypothesis, text: "- 用途: **自要素の幅 `0xFCB` を 5 分割した水平量**（`0x5b0fa0` 以降のループで `(i+1)*(width/5)` の境界に使用）。"}
  - {target: 0x5b1281, status: hypothesis, text: "- 呼出: `0x5b1281`/`0x5b1291`/`0x5b12a1`/`0x5b12c9`（`0x5b1278 jmp [eax*4+0x5b13a0]`、`[esi+0x150]`=0..4 の dispatch）。"}
  - {target: 0x5BACB0, status: hypothesis, text: "- `0x5BACB0`（`0x5bacb0` 開始、extent `0x5bacb0..0x5bb210`）:"}
  - {target: 0x5bb0b7, status: hypothesis, text: "- `0x5bb0b7 push 0xfca` → `GetFloat` → `fadd DWORD [esp+0x14]`（行送りの累積 y）→ `f2i`（`0x9828c0`）= **行高（height＋累積 offset）**。HTML 行ループ（`0x5bb116 jne 0x5bae70`）内。"}
  - {target: 0x5bb127, status: hypothesis, text: "- 同関数は `0x5bb127 push 0xfca` 直後に `SetFloat`（`0x58ceb0`）を呼び、`0xFCA`(=height) を `[esp+0x14]` の値で**書き戻す**（read でなく write）。"}
  - {target: 0xFCA, status: hypothesis, text: "- 用途: **`0xFCA`(height) を行送りの行高として読む**（`v757` 型 IV「自寸法」の一員）。後段で `0xFCA` を再設定。"}
  - {target: 0x5bb204, status: hypothesis, text: "- 呼出: `0x5bb204`（自己再帰）/`0x5bb2a4`/`0x5bb2b4`/`0x5bbb06`/`0x5bbb90`/`0x5bbe6c`。"}
  - {target: 0x5BACB0, status: hypothesis, text: "- `v757` §4 表の「`0x5BACB0`: `0xFCA`=1」は read（`0x5bb0b7`）のみを数えたもの。`0x5bb127` の `push 0xfca` は `SetFloat`（write）である（本便で区別）。"}
  - {target: 0x72A0F0, status: hypothesis, text: "| 1 `0x72A0F0` の実体 | bounding-sphere（中心+半径）構築。UV/行列に触れない | `[確定(アドレス)]` |"}
  - {target: 0x58f1ac, status: hypothesis, text: "| 1' crop 正規化の位置 | **「前」**（上流 `0x58f1ac`）。raster に fdiv 0 件、texcoord は正規化済みをそのまま使用 | `[確定(アドレス)]` |"}
  - {target: 0xA68A70, status: hypothesis, text: "| 2 vtable `0xA68A70` クラス名 | `NiTList<class TextPage::FontManager *>`（`?.AV` 名 `.?AV?$NiTList@PAVTextPage@FontManager@@@@`） | `[確定(アドレス)]` |"}
  - {target: 0x0C, status: hypothesis, text: "| 3 `P+0x0C`（out1） | 色正規化ブロック（`0x592553`〜）の第 2 出力。書き手 `0x592813` / 読み手 `0x578b6a`→`P+0x2C`→`0xFEF`。値は定数 `255.0` | `[部分確定]` |"}
  - {target: 0x5B0E70, status: hypothesis, text: "| 4 `0x5B0E70` | `0xFCB`(width) を `0x5b0f0c` で read → `f2i`→`÷5.0`（水平 5 分割） | `[部分確定]` |"}
  - {target: 0x5BACB0, status: hypothesis, text: "| 4 `0x5BACB0` | `0xFCA`(height) を `0x5bb0b7` で read → ＋累積 offset → `f2i`（行高）。`0x5bb127` は `SetFloat(0xFCA)`（write） | `[部分確定]` |"}
  - {target: 0x72A0F0, status: hypothesis, text: "- **`0x72A0F0..0x72A6B0` に除算命令が 0 件**（「crop 正規化が raster 内で行われる」仮説の陰性）:"}
  - {target: 0x72a45f, status: hypothesis, text: "- `cat range_d_72a0f0*.txt | grep -nE \"fdiv|fmul|fdivp|fdivr\"` → 命中は `fmul`/`fmulp` のみ（`0x72a45f`/`0x72a472`/`0x72a47f`＝×0.5、`0x72a4df`〜`0x72a5e4`/`0x72a657`〜`0x72a661`＝二乗和）。**`fdiv` 系は 0 件**。"}
  - {target: 0x58f1ac, status: hypothesis, text: "- 除算は上流 `0x58f1ac`（`fdivp`）と `0x58f1c6`/`0x58f1d2`（`fdivrp`/`fdivr`）のみ。"}
  - {target: 0x72A0F0, status: hypothesis, text: "- → 「crop 正規化が raster（`0x72A0F0`）で行われる」仮説は否定。`0x72A0F0` は純粋に幾何（min/max/中心/半径）。"}
  - {target: 0xA68A70, status: hypothesis, text: "- vtable `0xA68A70` の node 意味: RTTI は `NiTList<class TextPage::FontManager *>` だが、確保 `0x1c` B・`+0x10/+0x14/+0x18` に wrapwidth/wraplimit/pagenum を入れる使われ方（`v756`）は `NiTList` のフィールドと噛み合わない。フィールド名の最終確定は別途。`[部分確定]`"}
  - {target: 0x0C, status: hypothesis, text: "- `P+0x0C` の厳密意味: 命令シミュレーションで out1=`255.0`（定数）だが、ブロックの 4 出力が「各チャネル÷255」にならない（out0=blue/alpha, out2=red 生値）。x87 の途中スタックに依存するため、色 4 成分の並びの意味付けは `[部分確定]`。"}
  - {target: 0x5B0E70, status: hypothesis, text: "- `0x5B0E70` の 5 分割の意味（列／ページ／タブ）と、`0x5B0E70` の所属クラス名。`[未確定]`"}
  - {target: 0x5BACB0, status: hypothesis, text: "- `0x5BACB0` の機能全体（HTML ページ／行レイアウト）と `0xFAE`(user0) dispatcher の意味。`[未確定]`"}
  - {target: 0x72a0f0, status: hypothesis, text: "- 主要アドレス: `0x72a0f0`（raster 実体=bounding sphere）/ `0x72a45f`（×0.5, `0xa2faa0`）/ `0x58f27a`（呼出）/ `0x58f1ac`（crop 正規化）/ `0xa68a70`（vtable）/ `0xac10c8`（COL）/ `0xb131c4`（TD）/ `0x577dd9`・`0x5789e6`（構築）/ `0x592553`〜`0x592613`（色正規化）/ `0x592813`（P+0x0C 書込）/ `0x578b6a`（P+0x0C 読）/ `0x5928fe`（SetFloat 0xFEF）/ `0x5b0e70`・`0x5b0f0c`（0xFCB, `0xa3f3f0`=5.0）/ `0x5bacb0`・`0x5bb0b7`・`0x5bb127`（0xFCA read/write）。"}
  - {target: 0xa2faa0, status: hypothesis, text: "- 定数実読: `0xa2faa0`=0.5 / `0xa3f3f0`=5.0 / `0xa3ddd8`=255.0 / `0xa40098`=255.0(float) / `0xa309f0`=100.0 / `0xa30e60`=4294967296.0。"}
  - {target: 0xFAD, status: hypothesis, text: "- trait 名（`trait_names.tsv`）: `0xFAD`=x / `0xFAC`=y / `0xFCA`=height / `0xFCB`=width / `0xFCC`=red / `0xFCD`=green / `0xFCE`=blue / `0xFA7`=alpha / `0xFAE`=user0 / `0xFEF`=pagecount。"}
値表: claims.tsv#43074-43140, targets.tsv

# v781 — テキスト描画の残差 4 点（`0x72A0F0` raster / vtable `0xA68A70` / `P+0x0C` / `0x5B0E70`・`0x5BACB0`）

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。先頭で再確認済み。
- 正典: `/mnt/d/re/objdump_text.txt`（2,278,001 行）＋ `/mnt/d/re/addr_index.tsv`（`0xVA<TAB>行`）。定数・文字列・RTTI は exe を PE セクションマップして実読。
- 補助: zword（`tools["zword"]`、`function_at`/`instructions_at`/`decompile`。対象 `/home/hirokikogarumai/zword/samples/Oblivion.exe` は同一 md5）。caller/関数境界は objdump を正、`xrefs` は 32-bit で `incomplete`。
- 関連（引用のみ）: `v721_text_draw_canon.md` / `v745a_d10_9slice_uv.md` §6' / `v755_9slice_uv.md` / `v756_pagenum.md` / `v757_fc_fca_readback.md` / `v758_pagecount.md`。
- 判定語 `[確定(アドレス)]` / `[部分確定]` / `[推測]` / `[未確定]`。

---

## 事実

### 1. `0x72A0F0`（「最終 raster」）は UI 頂点の bounding-sphere 構築で、UV にも行列にも触れない `[確定(アドレス)]`

- 関数境界（objdump 実バイト）: `0x72a0f0`（`83 ec 24 sub esp,0x24`）〜 `0x72a6ab`（`c2 08 00 ret 8`）。zword `function_at` も entry / extent `0x72a0f0..0x72a6b0` で一致。
- 呼び出し規約: `__thiscall`。`this=ecx`、arg1=`[esp+0x2c]`（count, int）、arg2=`[esp+0x3c]`（float 配列）、`ret 8`。出力は `this+0x00/0x04/0x08/0x0c` の 4 float。
- 動作 `[確定(アドレス)]`:
  1. arg2 の配列を stride `0x30`（=12 float = 4 点×3D）で走査し、全点の min/max（`[esp+0x1c/0x20/0x24]`=min xyz、`[esp+0x10/0x14/0x18]`=max xyz）を求める（`0x72a170`〜`0x72a42c`）。
  2. 中心 = `(max+min)×0.5`。`0x72a45f fld QWORD PTR ds:0xa2faa0`＋`fmul`（`0xa2faa0`=0.5 を実読）→ `this+0x00/0x04/0x08`（`0x72a46f`/`0x72a47c`/`0x72a48d`）。
  3. 中心からの最大二乗距離を求め、`0x72a694 call 0x982c30`（sqrtf）→ `this+0x0c`（`0x72a6a3`）。
- 除算命令は **0 件**（`fdiv`/`fdivp`/`fdivr`/`fdivrp` なし）。`fmul` は 0.5 倍（`0xa2faa0`）と二乗（`fmulp st(2),st` / `fmulp st(3),st` / `fmul st(0),st`）のみ。
- UV/texcoord を読む命令は **0 件**。読むのは 3D 頂点（12 float 単位）のみ。texcoord 配列（呼出側の `[node+0x28]`）は `0x72A0F0` に渡らない。
- 呼出元は `0x58f27a`（`FUN_0058E870` 内、9-slice UV 構築の直後）: `mov eax,[ebp+0xb4]` → `movzx ecx,WORD PTR [eax+0x8]`（arg1=count）＋`mov edx,[eax+0x1c]`（arg2=頂点配列）＋`push edx`＋`push ecx`＋`lea ecx,[eax+0xc]`（this=`node+0xc`）。
- **→ `0x72A0F0` = bounding-sphere（中心+半径）構築関数**。`v755`/ledger の「最終 raster」は誤称 `[確定(アドレス)(negative)]`。`v721`/`v745` の「UV×行列」記述はこの関数には当たらない。

#### UV 乗算（crop 正規化）の位置は **「前」** `[確定(アドレス)]`

- crop 正規化は `FUN_0058E870` 内 `0x58f1ac`（`u0=cropx/filewidth` の `fdivp st(2),st`）〜 `0x58f25a` で完了し、4 texcoord が `[[ebp+0xb4]+0x28]` に格納される（`v755` §2）。
- raster（`0x72A0F0`）はこの texcoord を引数に取らず、再除算もしない（fdiv 0 件）。
- → **texcoord は crop 正規化済み（`0x58F1FA`〜`0x58F25A`）のまま下流へ渡り、raster 側で生 crop を割る経路は無い。crop 正規化は raster より「前」。**
- E11 の反例（`v745` §6'）:
  - E11b（`uMax=(0+800)/1024=0.781`）は、除算が上流 `0x58f1ac` にあることで成立。`0x72A0F0` では成立しない（除算が無い）。
  - E11a（TL/TR の UV が異なる）は、`cropx` が上流 UV 段にのみ効く（`v755` §1 の crop→matrix 12 float に `cropx` は無い）ことで成立。`0x72A0F0` は関与しない。
  - 「この順序で決まる」の答え: **正規化（crop÷filewidth）が先**。UV×行列の合成は `0x72A0F0` に存在しない。

### 2. vtable `0xA68A70` = `NiTList<class TextPage::FontManager *>`（MSVC RTTI） `[確定(アドレス)]`

対象 exe の RTTI 3 段を実読（VA→セクション raw マップ）:

| 段 | VA | 値 |
|---|---|---|
| vtable | `0xa68a70` | slot0 `0x575780` / slot1 `0x46c0d0` / slot2 `0x573d00`（3 slot） |
| `[vt-4]` = CompleteObjectLocator | `0xac10c8` | sig=0 / offset=0x0 / cd=0x0 |
| COL `+0x0C` = TypeDescriptor | `0xb131c4` | TD vftable `0xaa3e80`（既知の TypeDescriptor vftable） |
| TD `+0x08` = name | — | `.?AV?$NiTList@PAVTextPage@FontManager@@@@` |

- demangle: `NiTList<class TextPage::FontManager *>`。
- リーダ検算（同一手法で既知 vtable を解決）: `0xa6aec4` → `.?AVTileText@@`（=`TileText`）。`v756`/`v757` の `TileText` と一致 → 手法は妥当。
- `v756` の構築 2 箇所も vtable 書込を再確認:
  - `0x577dd9`（`0x577dbb push 0x1c` → `0x401f00` malloc → `0x577dd9 c7 00 70 8a a6 00 mov DWORD PTR [eax],0xa68a70`）。
  - `0x5789e6`（`0x5789c6 push 0x1c` → malloc → `0x5789e6 mov [eax],0xa68a70`、`0x5789f2 mov [eax+0x18],ecx`=pagenum）。
  - いずれも確保 `0x1c` B、`+0x4/+0x8/+0xc=0`、`+0x10/+0x14/+0x18` に値を格納。
- 注 `[部分確定]`: RTTI 名は Gamebryo の `NiTList<T>` テンプレート実体であり、`v756` がこの node に割り当てた「wrapwidth(`+0x10`)/wraplimit(`+0x14`)/pagenum(`+0x18`)」というフィールド解釈とは意味が噛み合わない。RTTI の解決は `[確定(アドレス)]`、フィールド解釈は `v756` の `[部分確定]` のまま（→ 未確認）。

### 3. `P+0x0C`（out1）の数値的意味 `[部分確定]`

- 書き手: `FUN_00592390`（TileText::render）内の色正規化ブロック `0x592553`〜`0x592613` の第 2 出力。
  - ブロックは `HasTrait` ガード付きで red=`0xFCC`（`0x5924bb`）/ green=`0xFCD`（`0x5924db`）/ blue=`0xFCE`（`0x5924ff`）/ alpha=`0xFA7`（`0x592523`）をロード（不在は既定 0）し、定数 `255.0`（double `0xa3ddd8` / float `0xa40098`）で割る。
  - 出力 4 float は `[esp+0x50/0x58/0x5c/0x60]`（`0x5925ec`/`0x5925fb`/`0x59260a`/`0x592613`）に格納。呼出側が `0x592807/0x592813/0x592817/0x59282c` で `P+0x08/0x0C/0x10/0x14` へ転記（`P=esp+0x70`@`0x59285c`）。
  - 相対算術: ブロックの出力セルは `P+0x08/0x0C/0x10/0x14` に 1:1 対応（`esp@0x5927cf = esp@0x5925eb`）。→ **`P+0x0C = out1 = 第 2 出力**（`0x592813`）。
- 読み手: `FUN_00578960`（layout ヘルパ）`0x578b6a mov eax,[ebp+0x0c]` → `0x578b6d mov [esi+0x2c],eax`（**`P+0x2C := P+0x0C`**）→ render 尾 `0x5928e5 fild [esp+0x98]`（=`P+0x2C`）→ `0x5928fe push 0xFEF` → `0x59290d SetFloat`（`0xFEF`=pagecount）。すなわち **pagecount = `P+0x2C` = `P+0x0C`**（`v758` と一致）。
- 数値（x87 スタック厳密シミュレーション、全チャネル非 0 の主経路）: 命令列 `0x592553`〜`0x592613` をスタックで模擬した結果、4 出力は
  - out0 = `blue/alpha`、**out1 = `255.0`（定数 `0xa3ddd8`、入力非依存）**、out2 = `red`（生値）、out3 = `green/255`。
  - 入力 (a,b,g,r) を変えても out1 は常に `255.0`（ブロックが `0x592560`/`0x59258a` で push した定数が `0x5925fb` まで残る）。`fdivrp st(3),st`（`0x5925db`）の解釈を `st3=st0/st3` / `st3=st3/st0` のいずれにしても out1 は `255.0`。
- → **`P+0x0C`（out1）= 定数 `255.0`**。`v758` の「out1 は green 系（`[未確定]`）」推定は本シミュレーションと不一致（`green/255` は out3 側）。
- 注 `[部分確定]`: zword は 32-bit x87 を `__opaque` にするため pseudocode では確定できない。本判定は objdump 実バイト（`instructions_at` で二重確認）に対するスタック模擬に依る。

### 4. `0x5B0E70`（`0xFCB`）と `0x5BACB0`（`0xFCA`）の各 site 用途 `[部分確定]`

- `0x5B0E70`（`0x5b0e70` 開始、`83 ec 18 sub esp,0x18`）:
  - `0x5b0f0c push 0xfcb` → `GetFloat`（`0x588bd0`）→ `f2i`（`0x9828c0`）→ `fdiv QWORD [0xa3f3f0]`（`0xa3f3f0`=`5.0` を実読）= **width/5**。
  - 同関数は `0xFAD`(x, `0x5b0ea1`) / `0xFAC`(y, `0x5b0edb`)、および `[esi+0x94]` から stride `0x28` の 5 ブロックのフラグ（`0x5b0f35`〜）を扱う。
  - 用途: **自要素の幅 `0xFCB` を 5 分割した水平量**（`0x5b0fa0` 以降のループで `(i+1)*(width/5)` の境界に使用）。
  - 呼出: `0x5b1281`/`0x5b1291`/`0x5b12a1`/`0x5b12c9`（`0x5b1278 jmp [eax*4+0x5b13a0]`、`[esi+0x150]`=0..4 の dispatch）。
- `0x5BACB0`（`0x5bacb0` 開始、extent `0x5bacb0..0x5bb210`）:
  - `0x5bb0b7 push 0xfca` → `GetFloat` → `fadd DWORD [esp+0x14]`（行送りの累積 y）→ `f2i`（`0x9828c0`）= **行高（height＋累積 offset）**。HTML 行ループ（`0x5bb116 jne 0x5bae70`）内。
  - 同関数は `0x5bb127 push 0xfca` 直後に `SetFloat`（`0x58ceb0`）を呼び、`0xFCA`(=height) を `[esp+0x14]` の値で**書き戻す**（read でなく write）。
  - 用途: **`0xFCA`(height) を行送りの行高として読む**（`v757` 型 IV「自寸法」の一員）。後段で `0xFCA` を再設定。
  - 呼出: `0x5bb204`（自己再帰）/`0x5bb2a4`/`0x5bb2b4`/`0x5bbb06`/`0x5bbb90`/`0x5bbe6c`。
  - `v757` §4 表の「`0x5BACB0`: `0xFCA`=1」は read（`0x5bb0b7`）のみを数えたもの。`0x5bb127` の `push 0xfca` は `SetFloat`（write）である（本便で区別）。

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 `0x72A0F0` の実体 | bounding-sphere（中心+半径）構築。UV/行列に触れない | `[確定(アドレス)]` |
| 1' crop 正規化の位置 | **「前」**（上流 `0x58f1ac`）。raster に fdiv 0 件、texcoord は正規化済みをそのまま使用 | `[確定(アドレス)]` |
| 2 vtable `0xA68A70` クラス名 | `NiTList<class TextPage::FontManager *>`（`?.AV` 名 `.?AV?$NiTList@PAVTextPage@FontManager@@@@`） | `[確定(アドレス)]` |
| 3 `P+0x0C`（out1） | 色正規化ブロック（`0x592553`〜）の第 2 出力。書き手 `0x592813` / 読み手 `0x578b6a`→`P+0x2C`→`0xFEF`。値は定数 `255.0` | `[部分確定]` |
| 4 `0x5B0E70` | `0xFCB`(width) を `0x5b0f0c` で read → `f2i`→`÷5.0`（水平 5 分割） | `[部分確定]` |
| 4 `0x5BACB0` | `0xFCA`(height) を `0x5bb0b7` で read → ＋累積 offset → `f2i`（行高）。`0x5bb127` は `SetFloat(0xFCA)`（write） | `[部分確定]` |

---

## 陰性対照

- **`0x72A0F0..0x72A6B0` に除算命令が 0 件**（「crop 正規化が raster 内で行われる」仮説の陰性）:
  - `cat range_d_72a0f0*.txt | grep -nE "fdiv|fmul|fdivp|fdivr"` → 命中は `fmul`/`fmulp` のみ（`0x72a45f`/`0x72a472`/`0x72a47f`＝×0.5、`0x72a4df`〜`0x72a5e4`/`0x72a657`〜`0x72a661`＝二乗和）。**`fdiv` 系は 0 件**。
  - 除算は上流 `0x58f1ac`（`fdivp`）と `0x58f1c6`/`0x58f1d2`（`fdivrp`/`fdivr`）のみ。
  - → 「crop 正規化が raster（`0x72A0F0`）で行われる」仮説は否定。`0x72A0F0` は純粋に幾何（min/max/中心/半径）。

---

## 未確認

- vtable `0xA68A70` の node 意味: RTTI は `NiTList<class TextPage::FontManager *>` だが、確保 `0x1c` B・`+0x10/+0x14/+0x18` に wrapwidth/wraplimit/pagenum を入れる使われ方（`v756`）は `NiTList` のフィールドと噛み合わない。フィールド名の最終確定は別途。`[部分確定]`
- `P+0x0C` の厳密意味: 命令シミュレーションで out1=`255.0`（定数）だが、ブロックの 4 出力が「各チャネル÷255」にならない（out0=blue/alpha, out2=red 生値）。x87 の途中スタックに依存するため、色 4 成分の並びの意味付けは `[部分確定]`。
- `0x5B0E70` の 5 分割の意味（列／ページ／タブ）と、`0x5B0E70` の所属クラス名。`[未確定]`
- `0x5BACB0` の機能全体（HTML ページ／行レイアウト）と `0xFAE`(user0) dispatcher の意味。`[未確定]`

---

## 来歴

- 目的: `v781`（`00_longrun_state.md`）の残差 4 点。成果物は本ファイル 1 本。`app/` は読取のみ。commit しない。
- 手順: `md5` 再確認（`CDD2F0C5EFF198D4F26B7B5B54CE4930`）→ `addr_index.tsv` で行引き → objdump 実読（WSL `/mnt/d` 切断のため Windows `powershell.exe` で行スライス）。RTTI／定数／文字列は exe の PE セクションマップ（PowerShell `ReadAllBytes` ＋ セクション表）で実読。x87 スタックは自前シミュレータで厳密模擬。zword `function_at`/`instructions_at`/`decompile` で関数境界とデコードを二重確認。
- 主要アドレス: `0x72a0f0`（raster 実体=bounding sphere）/ `0x72a45f`（×0.5, `0xa2faa0`）/ `0x58f27a`（呼出）/ `0x58f1ac`（crop 正規化）/ `0xa68a70`（vtable）/ `0xac10c8`（COL）/ `0xb131c4`（TD）/ `0x577dd9`・`0x5789e6`（構築）/ `0x592553`〜`0x592613`（色正規化）/ `0x592813`（P+0x0C 書込）/ `0x578b6a`（P+0x0C 読）/ `0x5928fe`（SetFloat 0xFEF）/ `0x5b0e70`・`0x5b0f0c`（0xFCB, `0xa3f3f0`=5.0）/ `0x5bacb0`・`0x5bb0b7`・`0x5bb127`（0xFCA read/write）。
- 定数実読: `0xa2faa0`=0.5 / `0xa3f3f0`=5.0 / `0xa3ddd8`=255.0 / `0xa40098`=255.0(float) / `0xa309f0`=100.0 / `0xa30e60`=4294967296.0。
- trait 名（`trait_names.tsv`）: `0xFAD`=x / `0xFAC`=y / `0xFCA`=height / `0xFCB`=width / `0xFCC`=red / `0xFCD`=green / `0xFCE`=blue / `0xFA7`=alpha / `0xFAE`=user0 / `0xFEF`=pagecount。
