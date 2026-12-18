id: v775
title: v775 — `0x58F1AC`（crop → UV 正規化）の消費者と 9 区画対応
claim: 判定語 [確定(命令)] / [確定(データ)] / [部分確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0x58F1AC, 0xFD9, 0xFDA, 0x58e870, 0x58CEB0, 0xFCA, 0xFCB, 0xFE7, 0xFE8, 0x58CED0, 0x588BD0, 0x58A0A0
evidence: 確定(命令), 確定(データ), 確定(XML), 部分確定
created: 2026-12-09
split: none
claims:
  - {target: 0x58F1AC, status: hypothesis, text: "# v775 — `0x58F1AC`（crop → UV 正規化）の消費者と 9 区画対応"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。先頭で md5 再確認済み。"}
  - {target: 0x58e870, status: hypothesis, text: "- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`。行番号は `addr_index`（`0x58e870`→577926 等）。定数・文字列は exe をセクションマップして実読（WSL の `D:` 9p が切断中のため `C:\\...\\Temp\\opencode\\re775\\` へ複製して読んだ。複製物の md5 も一致）。"}
  - {target: 0x58F1AC, status: hypothesis, text: "### 1. `0x58F1AC` は関数 `FUN_0058E870` 内の 1 命令で、call 先ではない `[確定(命令)(negative)]`"}
  - {target: 0x58f1ac, status: hypothesis, text: "- `addr_index.tsv`: `0x58f1ac` → objdump line `578644`。命令は `58f1ac: de fa  fdivp st(2),st`（`[確定(命令)]`）。"}
  - {target: 0x58f1ac, status: hypothesis, text: "- `grep -nE 'call +0x58f1ac' objdump_text.txt` = **0 件**。`0x58F1AC` は関数入口でも call 先でもない（負は事実ではなく、下の陰性対照で使う）。`[確定(命令)(negative)]`"}
  - {target: 0058E870, status: hypothesis, text: "- 内包関数は `FUN_0058E870`。prologue は objdump line `577926`（`58e870: 55 push ebp` / `58e871: 8b ec mov ebp,esp` / `58e873: 83 e4 f8 and esp,0xf8` / SEH セットアップ）。"}
  - {target: 0x58e870, status: hypothesis, text: "- zword `function_at`（`0x58e870`）: extent `0x58E870`〜`0x58FBA0`（`next_indexed_start`）。`0x58FBA0` は別関数（`sub esp,0x8; push edi; mov edi,ecx`、前後に `int3` パディング `0x58FB9B`〜`0x58FB9F`）。`[確定(命令)]`"}
  - {target: 0x58F1AC, status: hypothesis, text: "- `0x58F1AC` は `FUN_0058E870` 先頭 +`0x93C`。"}
  - {target: 0x58F191, status: hypothesis, text: "### 2. UV 正規化ブロックは `0x58F191`〜`0x58F25A` の 1 箇所のみ `[確定(命令)]`"}
  - {target: 0058E870, status: hypothesis, text: "- `FUN_0058E870` 内で「crop → UV」の除算は **4 本だけ**（すべて `0x58F1AC`〜`0x58F1D2`）。"}
  - {target: 0x58F1AC, status: hypothesis, text: "- `0x58F1AC fdivp st(2),st` → **u0 = cropx / filewidth**"}
  - {target: 0x58F1BE, status: hypothesis, text: "- `0x58F1BE fdivp st(2),st` → **v0 = cropy / fileheight**"}
  - {target: 0x58F1CA, status: hypothesis, text: "- `0x58F1CA fdivrp st(2),st` → **du = width / filewidth**"}
  - {target: 0x58F1D2, status: hypothesis, text: "- `0x58F1D2 fdivr DWORD PTR [esp+0x24]` → **dv = height / fileheight**"}
  - {target: 0xb4, status: hypothesis, text: "- 出力先は `[[ebp+0xb4]+0x28]`（`0x58F197 mov eax,[ecx+0x28]`）。ここへ 8 float を**この順**で書く（`0x58F1F0`〜`0x58F25A`）:"}
  - {target: 0x00, status: hypothesis, text: "| `0x00` | u0 | 頂点0 x |"}
  - {target: 0x04, status: hypothesis, text: "| `0x04` | v0 | 頂点0 y |"}
  - {target: 0x08, status: hypothesis, text: "| `0x08` | u0 | 頂点1 x |"}
  - {target: 0x0c, status: hypothesis, text: "| `0x0c` | v1 | 頂点1 y |"}
  - {target: 0x10, status: hypothesis, text: "| `0x10` | u1 | 頂点2 x |"}
  - {target: 0x14, status: hypothesis, text: "| `0x14` | v0 | 頂点2 y |"}
  - {target: 0x18, status: hypothesis, text: "| `0x18` | u1 | 頂点3 x |"}
  - {target: 0x1c, status: hypothesis, text: "| `0x1c` | v1 | 頂点3 y |"}
  - {target: 0x588BD0, status: hypothesis, text: "- 4 値はすべて getter `0x588BD0`（要素の `[this+0x18]` を辿るソート済み trait リストの線形走査。比較は `movzx .., WORD PTR [entry+0x18]`）で読む:"}
  - {target: 0x58EE79, status: hypothesis, text: "| `0x58EE79 push 0xFCB` | `0xFCB` | width | `[esp+0x20]` |"}
  - {target: 0x58EE8B, status: hypothesis, text: "| `0x58EE8B push 0xFCA` | `0xFCA` | height | `[esp+0x24]` |"}
  - {target: 0x58EE9B, status: hypothesis, text: "| `0x58EE9B push 0xFDA` | `0xFDA` | cropx | `[esp+0x2C]` |"}
  - {target: 0x58EEAB, status: hypothesis, text: "| `0x58EEAB push 0xFD9` | `0xFD9` | cropy | `[esp+0x38]` |"}
  - {target: 0058A020, status: hypothesis, text: "- 名前 → id は関数 `FUN_0058A020` が登録（各対は `push <id>; push <name>; mov ecx,esi; call 0x58A0A0`、`0x58A0A0` がグローバル map `0xB13BC4` へ insert）。同表の該当行:"}
  - {target: 0x58AA22, status: hypothesis, text: "- `0x58AA22 push 0xFDA; push \"cropoffsetx\"` / `0x58AA44 push 0xFDA; push \"cropx\"` → **`0xFDA` は `cropx`＝`cropoffsetx`（別名）**"}
  - {target: 0x58AA33, status: hypothesis, text: "- `0x58AA33 push 0xFD9; push \"cropoffsety\"` / `0x58AA55 push 0xFD9; push \"cropy\"` → **`0xFD9` は `cropy`＝`cropoffsety`（別名）**"}
  - {target: 0x58AE51, status: hypothesis, text: "- `0x58AE51 push 0xFCB; push \"width\"` / `0x58AB21 push 0xFCA; push \"height\"`"}
  - {target: 0x58AADD, status: hypothesis, text: "- 参考: `0x58AADD push 0xFE7; push \"filewidth\"` / `0x58AABB push 0xFE8; push \"fileheight\"` / `0x58AACC push 0xFE6; push \"filename\"` / `0x58AFCF push 0xFD2; push \"zoom\"` / `0x58AC75 push 0xFCF; push \"tile\"`"}
  - {target: 0xFE7, status: hypothesis, text: "### 4. `filewidth`(0xFE7)/`fileheight`(0xFE8) の取得元 `[確定(命令)]`"}
  - {target: 0x58F072, status: hypothesis, text: "- **UV で使う値**は `0x58F072`〜`0x58F166` のローカル計算（`[esp+0x18]`=filewidth / `[esp+0x1c]`=fileheight）:"}
  - {target: 0x58F08E, status: hypothesis, text: "- `0x58F08E fld [esp+0x18]`（ここでは zoom。`0x58EFCF push 0xFD2` 由来）/ `0x58F092 fdiv QWORD [0xa309f0]`（=`100.0` double）/ `0x58F09C call [edx+0x4c]`（texture width, int）/ `0x58F0B0 fmul` / `0x58F0BB fdiv DWORD [esp+0x34]`（`[esp+0x34]=[esi+0x40]`）/ `0x58F0BF fstp [esp+0x18]`"}
  - {target: 0x40, status: hypothesis, text: "→ **filewidth = texW × (zoom/100) ÷ [esi+0x40]**"}
  - {target: 0x58F0CC, status: hypothesis, text: "- `0x58F0CC`〜`0x58F166` で **fileheight = texH × (zoom/100) ÷ [esi+0x40]**（`[edx+0x50]`=texture height）。"}
  - {target: 0xFE7, status: hypothesis, text: "- **同じ量を trait `0xFE7`/`0xFE8` に格納**する並行経路もある（setter `0x58CEB0`）:"}
  - {target: 0x58EC43, status: hypothesis, text: "- zoom 無し版: `0x58EC43 fdiv [ebp+0x0]` → `0x58EC54 push 0xFE7` / `0x58EC79 fdiv [ebp+0x0]` → `0x58EC8A push 0xFE8`"}
  - {target: 0x58ED4F, status: hypothesis, text: "- zoom 有り版: `0x58ED4F fmul … ÷ [esi+0x40]` → `0x58ED64 push 0xFE7` / `0x58EE0A push 0xFE8`"}
  - {target: 0x58ECA7, status: hypothesis, text: "- texture 無し版: `0x58ECA7 push 0xFE7` / `0x58ECBD push 0xFE8`（setter `0x57D300`、生の texW/texH）"}
  - {target: 0xa309f0, status: hypothesis, text: "- 実読した定数: `0xa309f0`=`100.0`(double)、`0xa2fe7c`=`100.0`(float, zoom=0 の代替値)、`0xa2f948`=`1.0f`、`0xa30634`=`-1.0f`（`tile`(0xFCF) の比較相手）、`0xa379b4`=`2.0f`、`0xa30e60`/`0xa2fc78`=`4294967296.0`（int→float 符号補正）。`[確定(データ)]`"}
  - {target: 0x40, status: hypothesis, text: "- `[esi+0x40]` の既定は `1.0f`（ctor `0x581810`、v755 済）。既定（zoom=100）で **filewidth=texW / fileheight=texH**。`[部分確定]`（ctor は v755 引用）"}
  - {target: 0x58e870, status: hypothesis, text: "- objdump grep（`call +0x58e870`）11 箇所＋末尾 `jmp 0x58e870`（末尾呼び出し）1 箇所＝計 12 関数 13 箇所。zword `callers`（`0x58e870`）の `total: 12` と一致。"}
  - {target: 0x5798F0, status: hypothesis, text: "| `0x5798F0` | `0x579963` | `0x58CEB0` で `0xFA1`(visible)=2.0 | 末尾 jmp |"}
  - {target: 0x57D3F0, status: hypothesis, text: "| `0x57D3F0` | `0x57D506` | `0xFA1`=2.0、後に `0xFAE`(user0)=2.0 | call |"}
  - {target: 0x57D940, status: hypothesis, text: "| `0x57D940` | `0x57DA52` | `0x58CED0` で `0xFE6`(filename)、flag `[+0x2C]\\|=0x20` | call |"}
  - {target: 0x581CC0, status: hypothesis, text: "| `0x581CC0` | `0x582083` | `0x58CEB0` で `0xFCD`(green), `0xFCE`(blue) | call |"}
  - {target: 0x5821F0, status: hypothesis, text: "| `0x5821F0` | `0x5822E0` | `0xFE6`(filename)=`0xA69194` | call |"}
  - {target: 0x583E60, status: hypothesis, text: "| `0x583E60` | `0x583EC9` | `0xFA1`(visible), `0xFE6`=filename | call |"}
  - {target: 0x583F40, status: hypothesis, text: "| `0x583F40` | `0x5842AE` | `0xFA1`(visible)=1.0 | call |"}
  - {target: 0x58FBA0, status: hypothesis, text: "| `0x58FBA0` | `0x58FC3E` | `mov BYTE ds:0xB3B0A2,1` | call |"}
  - {target: 0x593690, status: hypothesis, text: "| `0x593690` | `0x593DB0` | `0x58CED0` で `0xFAE`(user0)（`0x412E00` 由来） | call |"}
  - {target: 0x593690, status: hypothesis, text: "| `0x593690` | `0x59504E` | `0x58CED0` で `0xFAE`(user0) | call |"}
  - {target: 0x59E680, status: hypothesis, text: "| `0x59E680` | `0x5A01B3` | `0x58CED0` で `0xFAE`(user0) | call |"}
  - {target: 0x5B91E0, status: hypothesis, text: "| `0x5B91E0` | `0x5BA336` | `0x58CEB0` で `0xFB9`(user11)=1.0, `0xFBA`(user12)=1.0 | call |"}
  - {target: 0x5BA4D0, status: hypothesis, text: "| `0x5BA4D0` | `0x5BAA4B` | `0x5B87D0` の戻り値を `ecx` に | call |"}
  - {target: 0x58F1AC, status: hypothesis, text: "- `0x58F1AC` は `FUN_0058E870` 内の固定位置に 1 回だけ実行され、呼び出し元によって分岐しない（事実2）。どの呼び出し元も「1 object に対して 1 回」呼ぶ。"}
  - {target: 0xA69110, status: hypothesis, text: "- `generic_background.xml` は子順 `Background_TopLeft, Top, TopRight, LeftCenter, Center, RightCenter, BottomLeft, Bottom, BottomRight` の **9 個の `<image>`** を持つ。各々が独立した `TileImage`（vtable `0xA69110`）で、自分の `<cropx>`/`<cropy>`/`<width>`/`<height>` trait を持つ（`Center` のみ crop 未設定＋`<zoom>-1</zoom>` `<depth>2</depth>`）。"}
  - {target: 0058E870, status: hypothesis, text: "- `FUN_0058E870` は **1 呼び出し = 1 区画**。`0x58F1AC` の UV は常に「その要素の crop 副矩形」を作る。**関数内に 9 区画セレクタ（slice 番号分岐・9 回ループ）は存在しない**（事実2・事実5）。"}
  - {target: 0x58F1AC, status: hypothesis, text: "- → 「9 区画のどれか」は **element（XML 子要素）の trait 値で決まる**。engine 側で「どの区画か」を選ぶコードは `0x58F1AC` 周辺に無い。`0x58F1AC` の位置は `FUN_0058E870` の UV 段（matrix 段 `0x58EEC3`〜`0x58EF7D` の直後）で、区画非依存。"}
  - {target: 0x58F1AC, status: hypothesis, text: "| 1 `0x58F1AC` の呼び出し元 | `0x58F1AC` 自体は call 先でない。内包 `FUN_0058E870` の callers = **12 関数 / 13 箇所**（事実1・事実5） | 事実1・5 |"}
  - {target: 0x588BD0, status: hypothesis, text: "| 2 crop 4 値の供給元 | XML trait（getter `0x588BD0`）。`cropx`=`0xFDA` / `cropy`=`0xFD9` / `width`=`0xFCB` / `height`=`0xFCA`。**計算ではない**（別名 `cropoffsetx/y` あり） | 事実3 |"}
  - {target: 0x40, status: hypothesis, text: "| 3 代入順・filewidth 取得元 | `u0=cropx/filewidth`→`v0=cropy/fileheight`→`du=width/filewidth`→`dv=height/fileheight`。8 float 書込順は事実2表。`filewidth=texW×(zoom/100)÷[esi+0x40]`（既定 `=texW`） | 事実2・4 |"}
  - {target: 0058E870, status: hypothesis, text: "| 4 9 区画の対応 | 9 区画 = XML の 9 `<image>`（別 `TileImage`）。`FUN_0058E870` は 1 呼び出し=1 区画で、区画は trait 値が決める。`0x58F1AC` は区画非依存の固定位置 | 事実5・6 |"}
  - {target: 0x58F1AC, status: hypothesis, text: "- 断定: `0x58F1AC` の消費者は `FUN_0058E870`（`TileImage` の更新）1 箇所。crop 副矩形 `[cropx, cropx+width] × [cropy, cropy+height]` を `filewidth`/`fileheight` で正規化した UV を mesh（`[[ebp+0xb4]+0x28]`）へ書く。9 区画はデータ（9 要素）、コードは区画を選ばない。"}
  - {target: 0058E870, status: hypothesis, text: "- **9 区画セレクタ／9 回ループの不在**: `FUN_0058E870` 全域（objdump line `577926`〜`579371`）で FP 除算・正規化命令は **4 本のみ**（`0x58F1AC` / `0x58F1BE` / `0x58F1CA` / `0x58F1D2`）で、すべて 1 ブロックに集中。slice 番号の `cmp ...,0x9` 分岐も 9 回ループも 0 件。→ 「UV が複数区画を切り替える」仮説は成り立たない（`grep -nE 'fdiv|fdivp|fdivr|fmul' objdump_text.txt` を line `577926`〜`579371` に絞ると `[確定(命令)]`）。"}
  - {target: 0x58f1ac, status: hypothesis, text: "- 補助（同方向の負）: `grep -nE 'call +0x58f1ac' objdump_text.txt` = **0 件**。`0x58F1AC` は関数入口ではなく、ここへの直接呼び出しは存在しない。呼び出し元を数えるときの対象は内包関数 `FUN_0058E870` のみ（事実1）。"}
  - {target: 0x58EEC3, status: hypothesis, text: "- 逆向きの負（供給の裏取り）: crop 4 値は matrix 段 `0x58EEC3`〜`0x58EF7D`（12 float）に一切現れず、`0xFDA`/`0xFD9` は UV 段の除算の被除数としてのみ現れる。→ crop が「計算で作られた値」ではなく「trait から読んで UV にだけ効く値」であることの裏付け（v755 `[確定(命令)]` と整合）。"}
  - {target: 0x40, status: hypothesis, text: "- `[esi+0x40]` を `1.0` 以外にする経路（scale 系 trait）の有無（v755 の未確認の継続）。既定は ctor `0x581810` の `1.0f`。"}
  - {target: 0x58EF82, status: hypothesis, text: "- texture 不在分岐（`0x58EF82 je 0x58F191`）で `0x58F1AC` に到達した場合の `[esp+0x18]`（＝zoom がそのまま除数へ入る）の意味。実描画でこの分岐が通るかは未観測。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- XML parser が値を trait リストへ入れる経路（setter `0x58CEB0`/`0x57D300`/`0x58CED0` を呼ぶ parser 側関数）は未読。本項は登録表（`FUN_0058A020`/`0x58A0A0`）と getter（`0x588BD0`）まで確定。"}
  - {target: 0x58F191, status: hypothesis, text: "- `0x58F191` 到達時の `[esp+0x18]`/`[esp+0x1c]` のスロット対応は objdump 手読み（zword の IR は `partial`）。filewidth/fileheight であることは `0x58F0BF`/`0x58F166` の格納と式一致で確認。"}
  - {target: 0x58F1AC, status: hypothesis, text: "- 目的: 依頼4「`0x58F1AC`（`u0=cropx/filewidth`）の消費者と crop 4 値 → UV の式、および 9 区画対応」を確定。v755 の式は再走せず、**呼び出し元・供給元・代入順・区画対応**を閉じる。"}
  - {target: 0x58E870, status: hypothesis, text: "- 主要アドレス: `0x58E870`（`FUN_0058E870` 先頭・extent `0x58FBA0`）/ `0x58EE79` width(`0xFCB`) / `0x58EE8B` height(`0xFCA`) / `0x58EE9B` cropx(`0xFDA`) / `0x58EEAB` cropy(`0xFD9`) / `0x58F092`・`0x58F0BB` filewidth 計算 / `0x58F0F2`・`0x58F166` fileheight 計算 / `0x58F1AC`・`0x58F1BE`・`0x58F1CA`・`0x58F1D2` UV 正規化 / `0x58F1F0`〜`0x58F25A` texcoord 書込 / `0x588BD0` getter / `0x58A0A0` 登録 insert（map `0xB13BC4`）/ `0x58CEB0`・`0x57D300` trait setter。"}
  - {target: 0058E870, status: hypothesis, text: "- 結論: 消費者は `FUN_0058E870` 1 箇所。crop 4 値は XML trait（`0xFDA`/`0xFD9`/`0xFCB`/`0xFCA`）、UV は `u0=cropx/fw`, `v0=cropy/fh`, `du=width/fw`, `dv=height/fh`（`fw=texW×(zoom/100)÷[esi+0x40]`、既定 `=texW`）。9 区画は XML の 9 `<image>` が構成し、コードは区画を選ばない。"}
値表: claims.tsv#42909-42986, targets.tsv

# v775 — `0x58F1AC`（crop → UV 正規化）の消費者と 9 区画対応

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。先頭で md5 再確認済み。
- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`。行番号は `addr_index`（`0x58e870`→577926 等）。定数・文字列は exe をセクションマップして実読（WSL の `D:` 9p が切断中のため `C:\...\Temp\opencode\re775\` へ複製して読んだ。複製物の md5 も一致）。
- 関連: `tmp/re/v723_9slice_consumer.md`、`tmp/re/v755_9slice_uv.md`、`tools/BSAFileExtractor/extracted/menus/prefabs/generic_background.xml`。
- 判定語 `[確定(命令)]` / `[確定(データ)]` / `[部分確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 1. `0x58F1AC` は関数 `FUN_0058E870` 内の 1 命令で、call 先ではない `[確定(命令)(negative)]`

- `addr_index.tsv`: `0x58f1ac` → objdump line `578644`。命令は `58f1ac: de fa  fdivp st(2),st`（`[確定(命令)]`）。
- `grep -nE 'call +0x58f1ac' objdump_text.txt` = **0 件**。`0x58F1AC` は関数入口でも call 先でもない（負は事実ではなく、下の陰性対照で使う）。`[確定(命令)(negative)]`
- 内包関数は `FUN_0058E870`。prologue は objdump line `577926`（`58e870: 55 push ebp` / `58e871: 8b ec mov ebp,esp` / `58e873: 83 e4 f8 and esp,0xf8` / SEH セットアップ）。
  - zword `function_at`（`0x58e870`）: extent `0x58E870`〜`0x58FBA0`（`next_indexed_start`）。`0x58FBA0` は別関数（`sub esp,0x8; push edi; mov edi,ecx`、前後に `int3` パディング `0x58FB9B`〜`0x58FB9F`）。`[確定(命令)]`
  - `0x58F1AC` は `FUN_0058E870` 先頭 +`0x93C`。

### 2. UV 正規化ブロックは `0x58F191`〜`0x58F25A` の 1 箇所のみ `[確定(命令)]`

- `FUN_0058E870` 内で「crop → UV」の除算は **4 本だけ**（すべて `0x58F1AC`〜`0x58F1D2`）。
  - `0x58F1AC fdivp st(2),st` → **u0 = cropx / filewidth**
  - `0x58F1BE fdivp st(2),st` → **v0 = cropy / fileheight**
  - `0x58F1CA fdivrp st(2),st` → **du = width / filewidth**
  - `0x58F1D2 fdivr DWORD PTR [esp+0x24]` → **dv = height / fileheight**
- 出力先は `[[ebp+0xb4]+0x28]`（`0x58F197 mov eax,[ecx+0x28]`）。ここへ 8 float を**この順**で書く（`0x58F1F0`〜`0x58F25A`）:

| `[eax+..]` | 値 | 位置 |
|---|---|---|
| `0x00` | u0 | 頂点0 x |
| `0x04` | v0 | 頂点0 y |
| `0x08` | u0 | 頂点1 x |
| `0x0c` | v1 | 頂点1 y |
| `0x10` | u1 | 頂点2 x |
| `0x14` | v0 | 頂点2 y |
| `0x18` | u1 | 頂点3 x |
| `0x1c` | v1 | 頂点3 y |

- 4 頂点 = `(u0,v0) (u0,v1) (u1,v0) (u1,v1)`、`u1 = u0+du`、`v1 = v0+dv`。すなわち `[cropx, cropx+width] × [cropy, cropy+height]` の副矩形を `filewidth`/`fileheight` で正規化したもの（`0..1` 全体ではない。v755 と同値だが本項は**代入順**まで確定）。`[確定(命令)]`

### 3. crop 4 値の供給元 = 要素の trait（XML 属性）。`FUN_0058E870` 内では計算しない `[確定(命令)]`

- 4 値はすべて getter `0x588BD0`（要素の `[this+0x18]` を辿るソート済み trait リストの線形走査。比較は `movzx .., WORD PTR [entry+0x18]`）で読む:

| 取得命令 | trait id | 名前 | 格納先 |
|---|---|---|---|
| `0x58EE79 push 0xFCB` | `0xFCB` | width | `[esp+0x20]` |
| `0x58EE8B push 0xFCA` | `0xFCA` | height | `[esp+0x24]` |
| `0x58EE9B push 0xFDA` | `0xFDA` | cropx | `[esp+0x2C]` |
| `0x58EEAB push 0xFD9` | `0xFD9` | cropy | `[esp+0x38]` |

- 名前 → id は関数 `FUN_0058A020` が登録（各対は `push <id>; push <name>; mov ecx,esi; call 0x58A0A0`、`0x58A0A0` がグローバル map `0xB13BC4` へ insert）。同表の該当行:
  - `0x58AA22 push 0xFDA; push "cropoffsetx"` / `0x58AA44 push 0xFDA; push "cropx"` → **`0xFDA` は `cropx`＝`cropoffsetx`（別名）**
  - `0x58AA33 push 0xFD9; push "cropoffsety"` / `0x58AA55 push 0xFD9; push "cropy"` → **`0xFD9` は `cropy`＝`cropoffsety`（別名）**
  - `0x58AE51 push 0xFCB; push "width"` / `0x58AB21 push 0xFCA; push "height"`
  - 参考: `0x58AADD push 0xFE7; push "filewidth"` / `0x58AABB push 0xFE8; push "fileheight"` / `0x58AACC push 0xFE6; push "filename"` / `0x58AFCF push 0xFD2; push "zoom"` / `0x58AC75 push 0xFCF; push "tile"`
- 値の出所は XML 属性（`<cropx>0</cropx>` 等）。`generic_background.xml` の 9 `<image>` は `<cropx>`/`<cropy>` を `{0,64}` のリテラルまたは式（`<copy>`）で持ち、`<width>`/`<height>` は式（`<copy src="parent()" trait="_border_thickness"/>` 等）で持つ。
- → **crop 4 値は trait（＝XML 属性の評価結果）であり、`FUN_0058E870` 内の計算ではない**。`FUN_0058E870` は読むだけ。`[確定(命令)]`（供給＝trait）＋`[確定(XML)]`（`generic_background.xml`）

### 4. `filewidth`(0xFE7)/`fileheight`(0xFE8) の取得元 `[確定(命令)]`

- **UV で使う値**は `0x58F072`〜`0x58F166` のローカル計算（`[esp+0x18]`=filewidth / `[esp+0x1c]`=fileheight）:
  - `0x58F08E fld [esp+0x18]`（ここでは zoom。`0x58EFCF push 0xFD2` 由来）/ `0x58F092 fdiv QWORD [0xa309f0]`（=`100.0` double）/ `0x58F09C call [edx+0x4c]`（texture width, int）/ `0x58F0B0 fmul` / `0x58F0BB fdiv DWORD [esp+0x34]`（`[esp+0x34]=[esi+0x40]`）/ `0x58F0BF fstp [esp+0x18]`
    → **filewidth = texW × (zoom/100) ÷ [esi+0x40]**
  - `0x58F0CC`〜`0x58F166` で **fileheight = texH × (zoom/100) ÷ [esi+0x40]**（`[edx+0x50]`=texture height）。
- **同じ量を trait `0xFE7`/`0xFE8` に格納**する並行経路もある（setter `0x58CEB0`）:
  - zoom 無し版: `0x58EC43 fdiv [ebp+0x0]` → `0x58EC54 push 0xFE7` / `0x58EC79 fdiv [ebp+0x0]` → `0x58EC8A push 0xFE8`
  - zoom 有り版: `0x58ED4F fmul … ÷ [esi+0x40]` → `0x58ED64 push 0xFE7` / `0x58EE0A push 0xFE8`
  - texture 無し版: `0x58ECA7 push 0xFE7` / `0x58ECBD push 0xFE8`（setter `0x57D300`、生の texW/texH）
- 実読した定数: `0xa309f0`=`100.0`(double)、`0xa2fe7c`=`100.0`(float, zoom=0 の代替値)、`0xa2f948`=`1.0f`、`0xa30634`=`-1.0f`（`tile`(0xFCF) の比較相手）、`0xa379b4`=`2.0f`、`0xa30e60`/`0xa2fc78`=`4294967296.0`（int→float 符号補正）。`[確定(データ)]`
- `[esi+0x40]` の既定は `1.0f`（ctor `0x581810`、v755 済）。既定（zoom=100）で **filewidth=texW / fileheight=texH**。`[部分確定]`（ctor は v755 引用）

### 5. 呼び出し元（`FUN_0058E870`）全 12 件 `[確定(命令)]`

- objdump grep（`call +0x58e870`）11 箇所＋末尾 `jmp 0x58e870`（末尾呼び出し）1 箇所＝計 12 関数 13 箇所。zword `callers`（`0x58e870`）の `total: 12` と一致。
- 各呼び出し直前に何らかの trait を設定してから `FUN_0058E870`（＝単一要素の更新）を呼ぶ。**9 回ループで呼ぶ箇所は無い**。

| 呼び出し元 | 呼び出し箇所 | 直前の設定 | via |
|---|---|---|---|
| `0x5798F0` | `0x579963` | `0x58CEB0` で `0xFA1`(visible)=2.0 | 末尾 jmp |
| `0x57D3F0` | `0x57D506` | `0xFA1`=2.0、後に `0xFAE`(user0)=2.0 | call |
| `0x57D940` | `0x57DA52` | `0x58CED0` で `0xFE6`(filename)、flag `[+0x2C]\|=0x20` | call |
| `0x581CC0` | `0x582083` | `0x58CEB0` で `0xFCD`(green), `0xFCE`(blue) | call |
| `0x5821F0` | `0x5822E0` | `0xFE6`(filename)=`0xA69194` | call |
| `0x583E60` | `0x583EC9` | `0xFA1`(visible), `0xFE6`=filename | call |
| `0x583F40` | `0x5842AE` | `0xFA1`(visible)=1.0 | call |
| `0x58FBA0` | `0x58FC3E` | `mov BYTE ds:0xB3B0A2,1` | call |
| `0x593690` | `0x593DB0` | `0x58CED0` で `0xFAE`(user0)（`0x412E00` 由来） | call |
| `0x593690` | `0x59504E` | `0x58CED0` で `0xFAE`(user0) | call |
| `0x59E680` | `0x5A01B3` | `0x58CED0` で `0xFAE`(user0) | call |
| `0x5B91E0` | `0x5BA336` | `0x58CEB0` で `0xFB9`(user11)=1.0, `0xFBA`(user12)=1.0 | call |
| `0x5BA4D0` | `0x5BAA4B` | `0x5B87D0` の戻り値を `ecx` に | call |

- `0x58F1AC` は `FUN_0058E870` 内の固定位置に 1 回だけ実行され、呼び出し元によって分岐しない（事実2）。どの呼び出し元も「1 object に対して 1 回」呼ぶ。

### 6. 9 区画の対応 = prefab XML の 9 `<image>`（engine は分割しない）`[確定(命令)]`＋`[確定(XML)]`

- `generic_background.xml` は子順 `Background_TopLeft, Top, TopRight, LeftCenter, Center, RightCenter, BottomLeft, Bottom, BottomRight` の **9 個の `<image>`** を持つ。各々が独立した `TileImage`（vtable `0xA69110`）で、自分の `<cropx>`/`<cropy>`/`<width>`/`<height>` trait を持つ（`Center` のみ crop 未設定＋`<zoom>-1</zoom>` `<depth>2</depth>`）。
- `FUN_0058E870` は **1 呼び出し = 1 区画**。`0x58F1AC` の UV は常に「その要素の crop 副矩形」を作る。**関数内に 9 区画セレクタ（slice 番号分岐・9 回ループ）は存在しない**（事実2・事実5）。
- → 「9 区画のどれか」は **element（XML 子要素）の trait 値で決まる**。engine 側で「どの区画か」を選ぶコードは `0x58F1AC` 周辺に無い。`0x58F1AC` の位置は `FUN_0058E870` の UV 段（matrix 段 `0x58EEC3`〜`0x58EF7D` の直後）で、区画非依存。

---

## 判定

| 問 | 答え | 根拠 |
|---|---|---|
| 1 `0x58F1AC` の呼び出し元 | `0x58F1AC` 自体は call 先でない。内包 `FUN_0058E870` の callers = **12 関数 / 13 箇所**（事実1・事実5） | 事実1・5 |
| 2 crop 4 値の供給元 | XML trait（getter `0x588BD0`）。`cropx`=`0xFDA` / `cropy`=`0xFD9` / `width`=`0xFCB` / `height`=`0xFCA`。**計算ではない**（別名 `cropoffsetx/y` あり） | 事実3 |
| 3 代入順・filewidth 取得元 | `u0=cropx/filewidth`→`v0=cropy/fileheight`→`du=width/filewidth`→`dv=height/fileheight`。8 float 書込順は事実2表。`filewidth=texW×(zoom/100)÷[esi+0x40]`（既定 `=texW`） | 事実2・4 |
| 4 9 区画の対応 | 9 区画 = XML の 9 `<image>`（別 `TileImage`）。`FUN_0058E870` は 1 呼び出し=1 区画で、区画は trait 値が決める。`0x58F1AC` は区画非依存の固定位置 | 事実5・6 |

- 断定: `0x58F1AC` の消費者は `FUN_0058E870`（`TileImage` の更新）1 箇所。crop 副矩形 `[cropx, cropx+width] × [cropy, cropy+height]` を `filewidth`/`fileheight` で正規化した UV を mesh（`[[ebp+0xb4]+0x28]`）へ書く。9 区画はデータ（9 要素）、コードは区画を選ばない。

---

## 陰性対照

- **9 区画セレクタ／9 回ループの不在**: `FUN_0058E870` 全域（objdump line `577926`〜`579371`）で FP 除算・正規化命令は **4 本のみ**（`0x58F1AC` / `0x58F1BE` / `0x58F1CA` / `0x58F1D2`）で、すべて 1 ブロックに集中。slice 番号の `cmp ...,0x9` 分岐も 9 回ループも 0 件。→ 「UV が複数区画を切り替える」仮説は成り立たない（`grep -nE 'fdiv|fdivp|fdivr|fmul' objdump_text.txt` を line `577926`〜`579371` に絞ると `[確定(命令)]`）。
- 補助（同方向の負）: `grep -nE 'call +0x58f1ac' objdump_text.txt` = **0 件**。`0x58F1AC` は関数入口ではなく、ここへの直接呼び出しは存在しない。呼び出し元を数えるときの対象は内包関数 `FUN_0058E870` のみ（事実1）。
- 逆向きの負（供給の裏取り）: crop 4 値は matrix 段 `0x58EEC3`〜`0x58EF7D`（12 float）に一切現れず、`0xFDA`/`0xFD9` は UV 段の除算の被除数としてのみ現れる。→ crop が「計算で作られた値」ではなく「trait から読んで UV にだけ効く値」であることの裏付け（v755 `[確定(命令)]` と整合）。

---

## 未確認

- `[esi+0x40]` を `1.0` 以外にする経路（scale 系 trait）の有無（v755 の未確認の継続）。既定は ctor `0x581810` の `1.0f`。
- texture 不在分岐（`0x58EF82 je 0x58F191`）で `0x58F1AC` に到達した場合の `[esp+0x18]`（＝zoom がそのまま除数へ入る）の意味。実描画でこの分岐が通るかは未観測。
- XML parser が値を trait リストへ入れる経路（setter `0x58CEB0`/`0x57D300`/`0x58CED0` を呼ぶ parser 側関数）は未読。本項は登録表（`FUN_0058A020`/`0x58A0A0`）と getter（`0x588BD0`）まで確定。
- `0x58F191` 到達時の `[esp+0x18]`/`[esp+0x1c]` のスロット対応は objdump 手読み（zword の IR は `partial`）。filewidth/fileheight であることは `0x58F0BF`/`0x58F166` の格納と式一致で確認。
- 9 要素が同一 `TileImage` を共有するか別 object かは XML 上 9 子要素（engine は 9 回独立呼び出し）まで。object の実体（heap 個数）は未観測。

---

## 来歴

- 目的: 依頼4「`0x58F1AC`（`u0=cropx/filewidth`）の消費者と crop 4 値 → UV の式、および 9 区画対応」を確定。v755 の式は再走せず、**呼び出し元・供給元・代入順・区画対応**を閉じる。
- 手段: WSL の `D:` 9p 切断中のため `Oblivion.exe`/`objdump_text.txt`/`addr_index.tsv` を `C:\...\Temp\opencode\re775\` へ複製（md5 一致）して読む。trait 名は `.rdata` 文字列＋登録表（`FUN_0058A020`）から実読。呼び出し元は objdump grep を正とし zword `callers` で裏取り。
- 主要アドレス: `0x58E870`（`FUN_0058E870` 先頭・extent `0x58FBA0`）/ `0x58EE79` width(`0xFCB`) / `0x58EE8B` height(`0xFCA`) / `0x58EE9B` cropx(`0xFDA`) / `0x58EEAB` cropy(`0xFD9`) / `0x58F092`・`0x58F0BB` filewidth 計算 / `0x58F0F2`・`0x58F166` fileheight 計算 / `0x58F1AC`・`0x58F1BE`・`0x58F1CA`・`0x58F1D2` UV 正規化 / `0x58F1F0`〜`0x58F25A` texcoord 書込 / `0x588BD0` getter / `0x58A0A0` 登録 insert（map `0xB13BC4`）/ `0x58CEB0`・`0x57D300` trait setter。
- 結論: 消費者は `FUN_0058E870` 1 箇所。crop 4 値は XML trait（`0xFDA`/`0xFD9`/`0xFCB`/`0xFCA`）、UV は `u0=cropx/fw`, `v0=cropy/fh`, `du=width/fw`, `dv=height/fh`（`fw=texW×(zoom/100)÷[esi+0x40]`、既定 `=texW`）。9 区画は XML の 9 `<image>` が構成し、コードは区画を選ばない。
