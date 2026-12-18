id: v690
title: v690 裁定書 — `disablefade`(0xfa9) の既定・適用と `_mouseover_any` の供給（#234 ③ / #227）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。各結論に「知り方」を散文で付す。
status: confirmed
kind: 裁定
targets: 0xfdd, 0x58ceb0, 0xfa9, 0xfe1, 0x57eb38, 0x57eba5, 0x582434, 0x588bd0, 0xfa1, 0x57eabc, 0x581390, 0x588bf6
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0xfa9, status: hypothesis, text: "# v690 裁定書 — `disablefade`(0xfa9) の既定・適用と `_mouseover_any` の供給（#234 ③ / #227）"}
  - {target: 0xfa9, status: hypothesis, text: "- 対象: `disablefade`(`0xfa9`) の唯一の読者 `FUN_0057EA20`、`mouseover`(`0xfdd`) の書き手、`_mouseover_any` の供給源（XML 動的 trait）。"}
  - {target: 0x400000, status: hypothesis, text: "- 原作 EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。`D:\\re\\Oblivion.exe` は同一 md5。"}
  - {target: 0xfa7, status: hypothesis, text: "- **適用される alpha の式**（`disablefade` 無効時）: `mult = alpha(0xfa7) / 255.0`、要素の描画バッチ alpha に `clamp(mult * fade, 0, mult)`（`|fade| < 1e-4` なら 0）を書く。`fade = param_2`（メニュー開閉の進行度。呼び元は `fld1`/`fldz` と可変値を渡す。`disablefade` 判定の `|param_2| < 1.0` から 0..1 想定） `[確定(命令)]`＋`[python]`。"}
  - {target: 0xfdd, status: hypothesis, text: "- **`_mouseover_any` に直接代入する命令は無い**（文字列 `_mouseover_any` は EXE に 0 件、v683 §1）。入力は engine が毎フレーム書く `mouseover`(`0xfdd`) のみで、`_mouseover_any` は XML の `<add>…<gt>0</gt><sub>1</sub>` 式として評価される `[確定(命令)+確定(XML)]`。"}
  - {target: 0xfe1, status: hypothesis, text: "- **押下は `clicked`(`0xfe1`) の一時パルス**（同関数内で 1 → 0）。`mouseover` とは別概念 `[部分確定]`。"}
  - {target: 0xfa9, status: hypothesis, text: "`push 0xfa9` の `.text` 全走査（probe `v690_1`）＝ 2 サイトのみ: `0x57EA7C`（reader）と `0x58AA0C`（trait registry `FUN_0058A1C0`）。読者は `FUN_0057EA20` **1 関数のみ** `[確定(命令)]`。"}
  - {target: 0057ea7c, status: hypothesis, text: "0057ea7c  68a90f0000             push     0xfa9"}
  - {target: 0057ea81, status: hypothesis, text: "0057ea81  8bcd                   mov      ecx, ebp"}
  - {target: 0057ea83, status: hypothesis, text: "0057ea83  e848a10000             call     0x588bd0            ; GetTraitF(tile, 0xfa9)"}
  - {target: 0057ea88, status: hypothesis, text: "0057ea88  d905b479a300           fld      dword ptr [0xa379b4] ; = 2.0"}
  - {target: 0057ea8e, status: hypothesis, text: "0057ea8e  dde1                   fucom    st(1)"}
  - {target: 0057ea90, status: hypothesis, text: "0057ea90  dfe0                   fnstsw   ax"}
  - {target: 0057ea92, status: hypothesis, text: "0057ea92  ddd9                   fstp     st(1)"}
  - {target: 0057ea94, status: hypothesis, text: "0057ea94  f6c444                 test     ah, 0x44"}
  - {target: 0057ea97, status: hypothesis, text: "0057ea97  7a4c                   jp       0x57eae5            ; != 2.0 -> fade 適用パス"}
  - {target: 0xfa1, status: hypothesis, text: "- 等しい（`disablefade == 2.0`）側は `visible`(`0xfa1`) を強制して即 return:"}
  - {target: 0x57eabc, status: hypothesis, text: "- `0x57eabc  68a10f0000  push 0xfa1` → `0x57eac1  call 0x58ceb0`（SetFloat）。値は `|param_2| < 1.0` で **1.0**（`0x57eab7` 側）、そうでなければ **2.0**（`_DAT_00a379b4`、`0x57eace` 側）。"}
  - {target: 0x57eae5, status: hypothesis, text: "- `0x57eae5  68a70f0000  push 0xfa7`（alpha）→ `0x57eaee  call 0x588bd0`（GetTraitF）→ `0x57eaf3  dc35d8dda300  fdiv qword ptr [0xa3ddd8]`（÷255.0）→ `0x57eaf9  fstp [esp+0x18]`（= `mult`）`[確定(命令)]`。"}
  - {target: 00a379b4, status: hypothesis, text: "| `_DAT_00a379b4` | `0xA379B4` | f32 `2.0`（`0x40000000`） | `disablefade`/`visible`/`target` の真値 |"}
  - {target: 00a3ddd8, status: hypothesis, text: "| `_DAT_00a3ddd8` | `0xA3DDD8` | f64 `255.0` | alpha 正規化の除数 |"}
  - {target: 00a68fe0, status: hypothesis, text: "| `_DAT_00a68fe0` | `0xA68FE0` | f64 `9.999999747378752e-05` | fade の 0 判定 epsilon |"}
  - {target: 00a68fd8, status: hypothesis, text: "| `_DAT_00a68fd8` | `0xA68FD8` | f32 `9000.0` | 再帰スキップ判定（id `0xfa8` と比較） |"}
  - {target: 0x57eb36, status: hypothesis, text: "`disablefade != 2.0` のときの書き込み（`D:\\re\\v690_1_out.txt` 原文、`0x57eb36`〜`0x57eba5`）は、`mult` と `fade`(`param_2`) から"}
  - {target: 0x57eb38, status: hypothesis, text: "(( 0x57eb38 add ecx,0xc ; 0x57eb3b fabs ; ... )"}
  - {target: 0x10, status: hypothesis, text: "*pfVar14 = out ; pfVar14 += 4   ; stride 0x10 (=4 floats) -> alpha スロット"}
  - {target: 00560920, status: hypothesis, text: "- `iVar11 = FUN_00560920(&DAT_00b3fcd4, tile)`（タイルがある管理体 `0xB3FCD4` に属せば）:"}
  - {target: 0xb4, status: hypothesis, text: "- `iVar2 = *(*(iVar11+0xb4)+0x24)`（描画バッチのデータ先頭）、`uVar12 = *(*(iVar11+0xb4)+8)`（個数）。"}
  - {target: 0xc, status: hypothesis, text: "- `pfVar14 = (float*)(iVar2+0xc)`、`*pfVar14 = applied; pfVar14 += 4`（stride `0x10` = 4 float の alpha スロット）を `uVar12` 回。`(*puVar1) |= 4` で dirty フラグ。"}
  - {target: 00707530, status: hypothesis, text: "- 属さないときは `iVar9 = FUN_00707530(tile, 2)`（タイルの描画ノード種別 2）の `*(iVar9+0x50)` に単一 alpha を書く。"}
  - {target: 0x57ec12, status: hypothesis, text: "→ フェードは **タイルの描画バッチ alpha**（その要素が描く quad/グリフ）を直接スケールする。**テキスト専用でも背景専用でもない**。さらに `0x57ec12` 以降で子タイル（`[edi+0xb0]` 配列・`[edi+0xb6]` 個数）へ再帰する（id `0xfa8` が `9000.0` のときはスキップ）`[確定(命令)]`。"}
  - {target: 00588bd0, status: hypothesis, text: "- `GetTraitF`（`FUN_00588bd0`, `0x588BD0`）は **未宣言 trait に `fldz`(0.0) を返す**（`0x588bf6 fldz`、v686 §f）。したがって `disablefade` 未指定の既定は **0.0**。読者は厳密一致 `== 2.0` のみを真とするので、未指定（0.0）と `<disablefade>0</disablefade>`（0.0）は **同一挙動** `[確定(命令)]`。"}
  - {target: 0xfdd, status: hypothesis, text: "### (e) `mouseover`(`0xfdd`) の書き手すべて（33 サイト）"}
  - {target: 0xfdd, status: hypothesis, text: "`push 0xfdd` の `.text` 全走査（probe `v690_2`）で 33 サイト。head 関数別:"}
  - {target: 0x0058A1C0, status: hypothesis, text: "`0x0058A1C0` は trait registry（`push 0xfdd; push \"mouseover\"` の登録）なので書込ではない。**33 サイトすべてが定数 0.0 または 1.0 の書き込み**（v683 §5）`[確定(命令)]`。"}
  - {target: 0058242e, status: hypothesis, text: "0058242e  d9ee                   fldz"}
  - {target: 00582430, status: hypothesis, text: "00582430  51                     push     ecx                  ; 旧 hover タイル [esi+0x88]"}
  - {target: 00582431, status: hypothesis, text: "00582431  d91c24                 fstp     dword ptr [esp]"}
  - {target: 00582434, status: hypothesis, text: "00582434  68dd0f0000             push     0xfdd"}
  - {target: 00582439, status: hypothesis, text: "00582439  e872aa0000             call     0x58ceb0             ; SetFloat(旧,0x fdd, 0.0)"}
  - {target: 005826f3, status: hypothesis, text: "005826f3  d9e8                   fld1"}
  - {target: 005826f5, status: hypothesis, text: "005826f5  51                     push     ecx                  ; 新 hover タイル [esi+0x98]"}
  - {target: 005826f6, status: hypothesis, text: "005826f6  d91c24                 fstp     dword ptr [esp]"}
  - {target: 005826f9, status: hypothesis, text: "005826f9  68dd0f0000             push     0xfdd"}
  - {target: 005826fe, status: hypothesis, text: "005826fe  898e88000000           mov      dword ptr [esi + 0x88], ecx"}
  - {target: 00582704, status: hypothesis, text: "00582704  e8a7a70000             call     0x58ceb0             ; SetFloat(新,0xfdd, 1.0)"}
  - {target: 0x582406, status: hypothesis, text: "- 新 hover タイルは `0x582406  call 0x581390`（カーソル hit-test、`ecx=menu, arg=0`）で取得。`0x581390` の呼び元は `FUN_00579970` と `FUN_005821F0` の 2 箇所のみ（v683 §5）`[部分確定]`。"}
  - {target: 0xfe1, status: hypothesis, text: "### (f) 押下は `clicked`(`0xfe1`) の一時パルス（`mouseover` と別）"}
  - {target: 005825ac, status: hypothesis, text: "005825ac  68e20f0000             push     0xfe2                ; clickcountbefore"}
  - {target: 005825b1, status: hypothesis, text: "005825b1  e81a660000             call     0x588bd0"}
  - {target: 005825b6, status: hypothesis, text: "005825b6  dc0528f9a200           fadd     qword ptr [0xa2f928]"}
  - {target: 005825ce, status: hypothesis, text: "005825ce  68e30f0000             push     0xfe3                ; clickcountafter"}
  - {target: 005825d3, status: hypothesis, text: "005825d3  e8d8a80000             call     0x58ceb0             ; +1"}
  - {target: 005825d8, status: hypothesis, text: "005825d8  d9e8                   fld1"}
  - {target: 005825e4, status: hypothesis, text: "005825e4  68e10f0000             push     0xfe1                ; clicked"}
  - {target: 005825e9, status: hypothesis, text: "005825e9  e8c2a80000             call     0x58ceb0             ; SetFloat(clicked,1.0)"}
  - {target: 005825ee, status: hypothesis, text: "005825ee  d9ee                   fldz"}
  - {target: 005825fa, status: hypothesis, text: "005825fa  68e10f0000             push     0xfe1"}
  - {target: 005825ff, status: hypothesis, text: "005825ff  e8aca80000             call     0x58ceb0             ; SetFloat(clicked,0.0)"}
  - {target: 00582604, status: hypothesis, text: "00582604  ...                                          ; id(0xfa8)取得 -> vtable+0xc 呼出（コマンド送出）"}
  - {target: 0x582434, status: hypothesis, text: "- **押下中にポインタが行外へ出た場合**: カーソルが外れた時点で `mouseover=0`（`0x582434` の旧 hover クリア経路）→ `_mouseover_any=0` → マーカー消灯。**離上を待たない** `[確定(命令)]`。"}
  - {target: 0x588bf6, status: hypothesis, text: "| 1 | `disablefade` の既定値 | **0.0**（GetTraitF 未宣言=`fldz`）。`<disablefade>0</disablefade>` も 0.0 で同一 | `0x588bf6 fldz`＋`0x57ea88` | [確定(命令)] |"}
  - {target: 0xfa7, status: hypothesis, text: "| 2 | 適用される alpha の式 | `mult=alpha(0xfa7)/255`。`applied=clamp(mult×fade,0,mult)`（`\\|fade\\|<1e-4`→0） | `0x57eae5`-`0x57eba5`＋python | [確定(命令)] |"}
  - {target: 0x57eb38, status: hypothesis, text: "| 4 | フェードする対象 | 要素の**描画バッチ vertex alpha**（要素全体）。子へ再帰 | `0x57eb38`-`0x57eba5`／`0x57ec12` | [確定(命令)] |"}
  - {target: 0xfa1, status: hypothesis, text: "| 5 | `disablefade=2.0` の効果 | `visible(0xfa1)` を 1.0（`\\|fade\\|<1`）/2.0 に強制して return。alpha は触らない | `0x57eabc`/`0x57eace` | [確定(命令)] |"}
  - {target: 005821F0, status: hypothesis, text: "| 7 | 入力（`mouseover`）の書き手 | 33 サイト、定数 0.0/1.0。代表 `FUN_005821F0` が cursor hit-test で旧0/新1 | `0x582434`/`0x5826f9` | [確定(命令)] |"}
  - {target: 0x582406, status: hypothesis, text: "| 10 | touch の写像 | 原作はカーソル。touch は「指がタイル上にある間」= hover 相当。押下/離上とは別 | `0x582406`/`0x582434` | [確定(命令)] |"}
  - {target: 0x58242e, status: hypothesis, text: "| 11 | 押下中に行外 | 外れた時点で `mouseover=0`→`_mouseover_any=0`→消灯（離上を待たない） | `0x58242e`-`0x582434` | [確定(命令)] |"}
  - {target: 0xfe1, status: hypothesis, text: "| 12 | 押下と hover は別か | 別。押下=`clicked`(`0xfe1`)、hover=`mouseover`(`0xfdd`) | `0x5825e4` vs `0x5826f9` | [確定(命令)] |"}
  - {target: 005821F0, status: hypothesis, text: "- **NC-1（ポインタの無い行で `_mouseover_any` は立たない）** `[確定(命令)]`: `_mouseover_any` の全項が `mouseover`。`FUN_005821F0` は hover から外れたタイルに `0x582434 push 0xfdd`（直前 `0x58242e fldz`）で **0.0** を書く。したがってカーソルが無い行は全項 0 → 和 0 → `gt 0` 不成立（handler `0x58C4DD` が 1.0）→ `sub 1` → **0.0**（marker alpha 0）。→ 「立たない」が式と書込の両方で示せる。"}
  - {target: 0x5826f9, status: hypothesis, text: "- **NC-2（`mouseover` は立つが押下していない要素がある）** `[確定(命令)]`: `mouseover`（`0x5826f9`）と `clicked`（`0x5825e4`/`0x5825fa`）は別 trait で別サイト。hover-only の要素は `mouseover=1, clicked=0`。両者を混同しないことの対照。"}
  - {target: 0x588bf6, status: hypothesis, text: "- **NC-3（`disablefade` 0 と既定で disabled 要素の alpha は変わらない ＝ 前提の反証）** `[確定(命令)]`: 未宣言は `0x588bf6 fldz`=0.0、`<disablefade>0</disablefade>` も 0.0。読者は `== 2.0` のみ真（`0x57ea88`/`0x57ea94`）なので両者は同一パス（alpha 適用）に入る。→ 「disablefade を 0 と既定で同じ disabled 要素の alpha が変わる」は **起きない**。128 の源は `user13`（別 trait）であり、`disablefade` は disabled の alpha を決めていない。"}
  - {target: 0xfa1, status: hypothesis, text: "- **NC-4（`disablefade` 2.0 と 0 では挙動が違う ＝ 実効果の対照）** `[確定(命令)]`: `== 2.0`（`&true;`）は `visible`(`0xfa1`) を強制して return（`0x57eabc`、値 1.0/2.0）、`!= 2.0` は alpha に `clamp(mult×fade,0,mult)` を書く（`0x57eb38`-`0x57eba5`）。→ `disablefade` は「フェードで消えない」ためのフラグであって「無効色を alpha に置換」のトークンではないことの対照。"}
  - {target: 0x581390, status: hypothesis, text: "- **`0x581390`（hit-test）が読むカーソル座標のグローバル**。`FUN_009828c0`/`FUN_0070d300`/`FUN_00959d60` を経る点まで確認、座標源の特定は未了（v683 §5 の [部分確定] を継承）。`[未確定]`"}
  - {target: 0xB3FCD4, status: hypothesis, text: "- **`0xB3FCD4` 管理体と `FUN_00707530(tile,2)` の描画ノードの別**（2 つのフェード対象の役割分担）。フェードが要素の描画 alpha にかかることは確定。`[未確定]`"}
  - {target: 0xc, status: hypothesis, text: "- **書込先 float スロット `+0xc`（stride `0x10`）が alpha であること**。RGBA 配列なら `+0xc` が A になる想定だが、バッファ要素の先頭レイアウト（先頭 3 dword の正体）は未確認。`0x57eb38 add ecx,0xc` が「4 float 中の 4 番目を書く」ことは確定。`[部分確定]`"}
  - {target: 0xA379B4, status: hypothesis, text: "| `D:\\re\\v690_1.py` | `v690_1_out.txt` | 定数（`0xA379B4`=2.0 ほか）、`FUN_0057EA20` 全 disasm、`push 0xfa9` サイト、callers、helper heads |"}
  - {target: 0xfdd, status: hypothesis, text: "| `D:\\re\\v690_2.py` | `v690_2_out.txt` | `push 0xfdd`(33)/`push 0xfe1`(11) サイト、`FUN_005821F0` の hover/click 領域、呼び元 ctx |"}
  - {target: 0x40000000, status: hypothesis, text: "| `D:\\re\\v690_5.py` | `v690_5_out.txt` | 2.0f(`0x40000000`) push の 0x57xxxx-0x58xxxx 走査（0 件） |"}
  - {target: 0057EA20, status: hypothesis, text: "- 主要アドレス: reader `FUN_0057EA20`(`0x57EA20`)、disablefade 判定 `0x57EA88`/`0x57EA94`、alpha 正規化 `0x57EAF3`、visible 強制 `0x57EABC`/`0x57EACE`、alpha 書込 `0x57EB38`-`0x57EBA5`、子再帰 `0x57EC12`-`0x57EC9B`、hover 更新 `FUN_005821F0`(`0x5821F0`)、hit-test `FUN_00581390`(`0x581390`)、GetTraitF `0x588BD0`(`0x588BF6 fldz`)、SetFloat `0x58CEB0`、registry `FUN_0058A1C0`(`0x58AA0C`)。"}
  - {target: 0xfa9, status: hypothesis, text: "- データ: `disablefade`=`0xfa9`、`visible`=`0xfa1`、`alpha`=`0xfa7`、`id`=`0xfa8`、`mouseover`=`0xfdd`、`clicked`=`0xfe1`、`clickcountbefore/after`=`0xfe2`/`0xfe3`、`clicksound`=`0xfe5`、`target`=`0xfc9`、`locus`=`0xfc8`。定数 `0xA379B4`=2.0f / `0xA3DDD8`=255.0(f64) / `0xA68FE0`=9.99999e-05(f64) / `0xA68FD8`=9000.0f。"}
値表: claims.tsv#38237-38317, targets.tsv

# v690 裁定書 — `disablefade`(0xfa9) の既定・適用と `_mouseover_any` の供給（#234 ③ / #227）

- 対象チケット: **#234 ③**（button 行の無効を「色」から「alpha」へ。`disablefade` の既定とテキスト側 128 の関係）／**#227**（toggle/slider マーカーを `_mouseover_any` で駆動）。
- 対象: `disablefade`(`0xfa9`) の唯一の読者 `FUN_0057EA20`、`mouseover`(`0xfdd`) の書き手、`_mouseover_any` の供給源（XML 動的 trait）。
- 対象アーティファクト:
  - 原作 EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。`D:\re\Oblivion.exe` は同一 md5。
  - XML 正典: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe`、CRLF、705 行 — v676/v683/v686 正典一致）。
  - `disablefade` の実利用: `menus/main/map_menu.xml` L1389（`map_local_map`）、`menus/master_menu_file.txt` L22883（複製）。
  - port（**読むだけ**）: `app/src/main/cpp/ui/ui_button.cpp` / `menu_xml_interpreter.cpp` / `race_sex_panel_instantiator.cpp`。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`）。Ghidra MCP は停止中（`list_instances` → `{"instances":[],"note":"No running Ghidra instances found."}`）。補助として `docs/Oblivion_decompiled.c`（Ghidra 出力、読み取りのみ）を参照。
- probe: `D:\re\v690_1.py`〜`v690_5.py`（出力 `D:\re\v690_<n>_out.txt`）。`%TEMP%` に成果物なし。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。各結論に「知り方」を散文で付す。
- 来歴: XML は `[XML]`、EXE は `0xXXXXXX [capstone]`、python 検算は `[python]`、port は `[code]`。
- 関連既存裁定: `tmp/re/v683_mouseover_any.md`（`_mouseover_any` の式・評価器）／`tmp/re/v664_label_color_and_scale.md`（無効 alpha 128 = `user13`）／`tmp/re/v686_button_feedback.md`（button 無地・hover 画像・`disablefade` 移管節）。

---

## 事実

### 0. 結論の骨子

- **`disablefade` は「無効（disabled）」の機構ではない。** 唯一の読者 `FUN_0057EA20` は、メニュー開閉フェード中にその要素の `visible` を強制し、フェードの alpha スケールを止める **フェード除外フラグ**である。既定は **0.0**、有効化は値 **2.0**（= `&true;` の内部値）との厳密一致 `[確定(命令)]`。
- **適用される alpha の式**（`disablefade` 無効時）: `mult = alpha(0xfa7) / 255.0`、要素の描画バッチ alpha に `clamp(mult * fade, 0, mult)`（`|fade| < 1e-4` なら 0）を書く。`fade = param_2`（メニュー開閉の進行度。呼び元は `fld1`/`fldz` と可変値を渡す。`disablefade` 判定の `|param_2| < 1.0` から 0..1 想定） `[確定(命令)]`＋`[python]`。
- **フェード対象 = 要素の描画バッチの vertex alpha**（タイルの quad/グリフ alpha）。文字だけでも背景 quad でもなく、その要素が描くもの全体。子タイルへ再帰する `[確定(命令)]`。
- **テキスト側で観測した 128 との関係 = 無い。** 128 は `user13`（enabled/disabled）が駆動する子 `image` の `<alpha>`（`race_sex_menu.xml` L484-488 / L522-526）であり、`disablefade` とは別系統。`disablefade` 既定 0.0 のとき、その 128 はフェードで `128/255 × fade` にスケールされる `[確定(XML)]`（v664 §d）＋`[確定(命令)]`。
- **`_mouseover_any` に直接代入する命令は無い**（文字列 `_mouseover_any` は EXE に 0 件、v683 §1）。入力は engine が毎フレーム書く `mouseover`(`0xfdd`) のみで、`_mouseover_any` は XML の `<add>…<gt>0</gt><sub>1</sub>` 式として評価される `[確定(命令)+確定(XML)]`。
- **`mouseover` の書き手は 33 サイト、すべて定数 0.0/1.0**。代表 `FUN_005821F0` はカーソル hit-test の旧 hover タイルに 0、新 hover タイルに 1 を書く。**マウス押下とは独立**（押下は別 trait `clicked`）`[確定(命令)]`。
- **押下は `clicked`(`0xfe1`) の一時パルス**（同関数内で 1 → 0）。`mouseover` とは別概念 `[部分確定]`。
- **touch 写像**: 原作に touch は無く、`mouseover` は「ポインタ（カーソル）がそのタイル/子の上にある間」立つ。押下で立つ／離上で落ちる、ではない。**押下中に行外へ出た場合は、カーソルが外れた時点で `mouseover=0` → `_mouseover_any=0` → マーカー消灯**（離上を待たない）`[確定(命令)]`。

### (a) `disablefade` の唯一の読者 = `FUN_0057EA20`（命令）

`push 0xfa9` の `.text` 全走査（probe `v690_1`）＝ 2 サイトのみ: `0x57EA7C`（reader）と `0x58AA0C`（trait registry `FUN_0058A1C0`）。読者は `FUN_0057EA20` **1 関数のみ** `[確定(命令)]`。

disablefade 判定部（`D:\re\v690_1_out.txt`、原文）:

```
0057ea7c  68a90f0000             push     0xfa9
0057ea81  8bcd                   mov      ecx, ebp
0057ea83  e848a10000             call     0x588bd0            ; GetTraitF(tile, 0xfa9)
0057ea88  d905b479a300           fld      dword ptr [0xa379b4] ; = 2.0
0057ea8e  dde1                   fucom    st(1)
0057ea90  dfe0                   fnstsw   ax
0057ea92  ddd9                   fstp     st(1)
0057ea94  f6c444                 test     ah, 0x44
0057ea97  7a4c                   jp       0x57eae5            ; != 2.0 -> fade 適用パス
```

- 等しい（`disablefade == 2.0`）側は `visible`(`0xfa1`) を強制して即 return:
  - `0x57eabc  68a10f0000  push 0xfa1` → `0x57eac1  call 0x58ceb0`（SetFloat）。値は `|param_2| < 1.0` で **1.0**（`0x57eab7` 側）、そうでなければ **2.0**（`_DAT_00a379b4`、`0x57eace` 側）。
  - つまり「フェード中も `visible` を立てたままにする」= フェードで消えない `[確定(命令)]`。
- 等しくない（既定 0.0 ほか）側は alpha を読む:
  - `0x57eae5  68a70f0000  push 0xfa7`（alpha）→ `0x57eaee  call 0x588bd0`（GetTraitF）→ `0x57eaf3  dc35d8dda300  fdiv qword ptr [0xa3ddd8]`（÷255.0）→ `0x57eaf9  fstp [esp+0x18]`（= `mult`）`[確定(命令)]`。

定数（probe `v690_1` / `v690_2` 原文）:

| 記号 | アドレス | 値 | 用途 |
|---|---|---:|---|
| `_DAT_00a379b4` | `0xA379B4` | f32 `2.0`（`0x40000000`） | `disablefade`/`visible`/`target` の真値 |
| `_DAT_00a3ddd8` | `0xA3DDD8` | f64 `255.0` | alpha 正規化の除数 |
| `_DAT_00a68fe0` | `0xA68FE0` | f64 `9.999999747378752e-05` | fade の 0 判定 epsilon |
| `_DAT_00a68fd8` | `0xA68FD8` | f32 `9000.0` | 再帰スキップ判定（id `0xfa8` と比較） |

### (b) 適用される alpha の式（命令 + python 検算）

`disablefade != 2.0` のときの書き込み（`D:\re\v690_1_out.txt` 原文、`0x57eb36`〜`0x57eba5`）は、`mult` と `fade`(`param_2`) から

```
(( 0x57eb38 add ecx,0xc ; 0x57eb3b fabs ; ... )
 if |fade| >= eps:
     t = mult * fade
     if 0 <= t <= mult: out = t
     elif t > mult:     out = mult
     else:              out = 0
 else:                  out = 0
 *pfVar14 = out ; pfVar14 += 4   ; stride 0x10 (=4 floats) -> alpha スロット
```

`[python]` 検算（同式を python で再現）:

```
mult=0.500000 fade=1.000 -> 0.500000
mult=0.500000 fade=0.500 -> 0.250000
mult=0.500000 fade=0.000 -> 0.000000
mult=0.500000 fade=1.500 -> 0.500000
mult=0.501961 fade=1.000 -> 0.501961   # 128/255
128/255 = 0.5019607843137255
0.5*255 = 127.5
```

→ **`applied = clamp(alpha_trait/255 × fade, 0, alpha_trait/255)`**。`fade=1`（開き切った状態）で `applied = alpha_trait/255`、`fade=0` で 0。`disablefade==2.0` のときはこのパスに入らず `visible` のみ強制 `[確定(命令)]`。

### (c) フェードする対象（要素全体 / 描画バッチ）

`FUN_0057EA20` の alpha 書込先（decompiled `docs/Oblivion_decompiled.c:286275-286329`＋disasm）:

- `iVar11 = FUN_00560920(&DAT_00b3fcd4, tile)`（タイルがある管理体 `0xB3FCD4` に属せば）:
  - `iVar2 = *(*(iVar11+0xb4)+0x24)`（描画バッチのデータ先頭）、`uVar12 = *(*(iVar11+0xb4)+8)`（個数）。
  - `pfVar14 = (float*)(iVar2+0xc)`、`*pfVar14 = applied; pfVar14 += 4`（stride `0x10` = 4 float の alpha スロット）を `uVar12` 回。`(*puVar1) |= 4` で dirty フラグ。
- 属さないときは `iVar9 = FUN_00707530(tile, 2)`（タイルの描画ノード種別 2）の `*(iVar9+0x50)` に単一 alpha を書く。

→ フェードは **タイルの描画バッチ alpha**（その要素が描く quad/グリフ）を直接スケールする。**テキスト専用でも背景専用でもない**。さらに `0x57ec12` 以降で子タイル（`[edi+0xb0]` 配列・`[edi+0xb6]` 個数）へ再帰する（id `0xfa8` が `9000.0` のときはスキップ）`[確定(命令)]`。

### (d) `disablefade` の既定値と bool の内部値

- `GetTraitF`（`FUN_00588bd0`, `0x588BD0`）は **未宣言 trait に `fldz`(0.0) を返す**（`0x588bf6 fldz`、v686 §f）。したがって `disablefade` 未指定の既定は **0.0**。読者は厳密一致 `== 2.0` のみを真とするので、未指定（0.0）と `<disablefade>0</disablefade>`（0.0）は **同一挙動** `[確定(命令)]`。
- `2.0` は Oblivion XML の bool 真の内部表現。実利用 XML は `<disablefade> &true; </disablefade>`（`map_menu.xml` L1389）。読者側の比較相手 `_DAT_00a379b4` が `2.0` であることと、`<sub> 1 </sub>` で {2,1}→{1,0} に正規化する既存 `gt` 慣約（v676/v683）と整合する `[確定(XML)+部分確定(命令)]`。
- 出荷 XML での `disablefade` は **2 箇所のみ**（`menus/main/map_menu.xml:1389` と `master_menu_file.txt:22883`、後者は複製）。`chargen/race_sex_menu.xml` には **0 件**（v686 §e と一致）`[XML]`。対象は `map_local_map`（`<alpha> 0 </alpha>` ＋ `<locus>` ＋ `<disablefade>&true;</disablefade>`）＝コードが描くローカルマップ rect で、メニューフェード中も消えないようにしている `[確定(XML)]`。

### (e) `mouseover`(`0xfdd`) の書き手すべて（33 サイト）

`push 0xfdd` の `.text` 全走査（probe `v690_2`）で 33 サイト。head 関数別:

| # | 書き手（head） | 個数 |
|---:|---|---:|
| 1 | `FUN_0057D730` | 1 |
| 2 | `FUN_0057F9F0` | 3 |
| 3 | `FUN_0057FD60` | 1 |
| 4 | `FUN_00580BA0` | 1 |
| 5 | **`FUN_005821F0`** | **3** |
| 6 | `FUN_00584740` | 1 |
| 7 | `FUN_00584880` | 1 |
| 8 | `FUN_00585190` | 1 |
| 9 | `FUN_0058A1C0`（registry, 書込でない） | 1 |
| 10 | `FUN_00597D00` | 1 |
| 11 | `FUN_0059A400` | 1 |
| 12 | `FUN_0059BD80` | 2 |
| 13 | `FUN_0059DAA0` | 1 |
| 14 | `FUN_0059ED30` | 6 |
| 15 | `FUN_005A4510` | 1 |
| 16 | `FUN_005A9C40` | 1 |
| 17 | `FUN_005AEA60` | 1 |
| 18 | `FUN_005B1A40` | 1 |
| 19 | `FUN_005B2060` | 1 |
| 20 | `FUN_005D22C0` | 1 |
| 21 | `FUN_005DDEA0` | 3 |
| | 計 | **33** |

`0x0058A1C0` は trait registry（`push 0xfdd; push "mouseover"` の登録）なので書込ではない。**33 サイトすべてが定数 0.0 または 1.0 の書き込み**（v683 §5）`[確定(命令)]`。

代表 `FUN_005821F0`（カーソル hover 更新。`D:\re\v690_2_out.txt` 原文）:

```
0058242e  d9ee                   fldz
00582430  51                     push     ecx                  ; 旧 hover タイル [esi+0x88]
00582431  d91c24                 fstp     dword ptr [esp]
00582434  68dd0f0000             push     0xfdd
00582439  e872aa0000             call     0x58ceb0             ; SetFloat(旧,0x fdd, 0.0)
...
005826f3  d9e8                   fld1
005826f5  51                     push     ecx                  ; 新 hover タイル [esi+0x98]
005826f6  d91c24                 fstp     dword ptr [esp]
005826f9  68dd0f0000             push     0xfdd
005826fe  898e88000000           mov      dword ptr [esi + 0x88], ecx
00582704  e8a7a70000             call     0x58ceb0             ; SetFloat(新,0xfdd, 1.0)
```

- 新 hover タイルは `0x582406  call 0x581390`（カーソル hit-test、`ecx=menu, arg=0`）で取得。`0x581390` の呼び元は `FUN_00579970` と `FUN_005821F0` の 2 箇所のみ（v683 §5）`[部分確定]`。
- `FUN_005821F0` の呼び元は `FUN_00579CF0` / `FUN_005AB980` / `FUN_005B8DC0`（probe `v690_3`）。同時に `FUN_00583F40`（フェード駆動）もこれらから呼ばれる ＝ menu の per-frame 更新に同居する `[部分確定]`。

### (f) 押下は `clicked`(`0xfe1`) の一時パルス（`mouseover` と別）

同じ `FUN_005821F0` のクリック処理（`D:\re\v690_2_out.txt` 原文）:

```
005825ac  68e20f0000             push     0xfe2                ; clickcountbefore
005825b1  e81a660000             call     0x588bd0
005825b6  dc0528f9a200           fadd     qword ptr [0xa2f928]
005825ce  68e30f0000             push     0xfe3                ; clickcountafter
005825d3  e8d8a80000             call     0x58ceb0             ; +1
005825d8  d9e8                   fld1
005825e4  68e10f0000             push     0xfe1                ; clicked
005825e9  e8c2a80000             call     0x58ceb0             ; SetFloat(clicked,1.0)
005825ee  d9ee                   fldz
005825fa  68e10f0000             push     0xfe1
005825ff  e8aca80000             call     0x58ceb0             ; SetFloat(clicked,0.0)
00582604  ...                                          ; id(0xfa8)取得 -> vtable+0xc 呼出（コマンド送出）
```

- `clicked` は 1 → 0 と同一経路で続けて書かれる（分岐なし）。1 の状態が次フレームまで残らない一時パルス `[部分確定]`（到達経路の合流点は v686 §未確定 と同じく未確定）。
- `clicked` の消費者は XML の入力束縛（`race_sex_menu.xml:15` の `<xbuttonb trait="clicked">`）と `user0` index（同 L314）のみで、**alpha/色/テクスチャには 1 つも入らない**（v686 §d）`[確定(XML)]`。
- → **押下と hover は別概念**。押下は `clicked`（コマンド送出・index 前進・`clicksound`）、hover は `mouseover`（マーカー alpha）。

### (g) `_mouseover_any` の供給と親の集約（tick）

- `_mouseover_any` に代入する命令は EXE に無い（文字列 0 件、v683 §1）。供給は XML の動的 trait 定義 5 箇所（`race_sex_menu.xml:438-444` toggle / `:590-595` slider / `prefabs/horiz_floating_scroll.xml:45-53` / `prefabs/horizontal_scroll.xml:25-33` / `master_menu_file.txt:1705-1713`）`[確定(XML)]`。
- 式は **すべて `mouseover` 系**（`copy`/`add`/`sub`/`gt` のみ、`and`/`or`/`not`/`onlyif`/`min` は 0）。
  - toggle: `me().mouseover ＋ child(left).mouseover ＋ child(right).mouseover > 0`（3 項）。
  - slider: `me().mouseover ＋ child(bar)._mouseover_any > 0`（bar 側は 5 子の `mouseover`）。
  - **親の集約は `add` の直列**（専用の親ループではなく XML 式）。
- 評価は trait 値変化時（`FUN_0058CA00` の変化検出 → 評価器 `FUN_0058BEE0`）。`mouseover` は menu update が毎フレーム書き直すので、`_mouseover_any` は hover の変化に追従（≒毎フレーム）。**マウスボタンイベントには結び付かない**（v683 §7）`[部分確定]`。
- → **「子の any を親が集約」は成立するが、集約するのは engine の固定コードではなく XML 式**。`mouseover`（engine が毎フレーム書く）→ XML 式 → `_mouseover_any`、という 2 段。

### (h) touch 入力の写像 / 行外の扱い

- 原作は PC のカーソルであり touch は無い。`mouseover` は「カーソルがそのタイル（または子）の上にある間 1、外れたら 0」で、**押下に依存しない**。`FUN_00581390` はスクリーン点からタイルを引く hit-test で、その結果が hover タイルになる `[確定(命令)+部分確定]`。
- したがって touch を「指位置 → カーソル」と写像するなら、立つ/落ちるの境界は **指がタイル上にあるか**であって、押下/離上ではない。
- **押下中にポインタが行外へ出た場合**: カーソルが外れた時点で `mouseover=0`（`0x582434` の旧 hover クリア経路）→ `_mouseover_any=0` → マーカー消灯。**離上を待たない** `[確定(命令)]`。
- 参考（port、読むだけ）: `UIButton::onEvent`（`ui_button.cpp:130-136`）は座標が外れたとき `pressed=false` にするのは `TOUCH_UP` のときだけで、`TOUCH_MOVE` が外れても `pressed` を保持する。→ **押下を `mouseover` に流用するなら、行外 move で消灯させる処理が現状無い**（#234 ③ 実装時の注意）`[code]`。

### (i) port の現状（読むだけ）

- `UIButton` は状態を**色**で表す: `normalColor(0.25,0.25,0.3,0.9)` / `pressedColor(0.15,0.15,0.18,1.0)` / `hoverColor(0.35,0.35,0.4,0.95)` / `disabledColor(0.15,0.15,0.15,0.5)`（`ui_button.cpp:23-26`）、`updateVisualState()`（`ui_button.cpp:191-201`）で `setBackgroundColor`。`disabledColor.a=0.5`（=255×0.5=**127.5**）は原作の無効 alpha **128** とほぼ同値だが、それは色クワッドの塗りに対する値で、原作の「無効=子 image の alpha 128」とは機構が違う `[code]`。
- `_mouseover_any` / `mouseover` を供給する port コードは存在しない（grep で `mouseover` は `menu_xml_interpreter` の trait 名扱いのみ、`disablefade` はテストと `.h` コメントのみ）。→ マーカーの hover 駆動は未実装 `[code]`。
- `menu_xml_interpreter.cpp:663-682` は bool を `1.0`(偽)/`2.0`(真) へ写す（`EvalValue::toNumber`）。`&true;` → 2.0 はこの port モデルで既に表現されている `[code]`。

---

## 判定

| # | 取りたい値（依頼） | 答え | 知り方 | ラベル |
|---:|---|---|---|---|
| 1 | `disablefade` の既定値 | **0.0**（GetTraitF 未宣言=`fldz`）。`<disablefade>0</disablefade>` も 0.0 で同一 | `0x588bf6 fldz`＋`0x57ea88` | [確定(命令)] |
| 2 | 適用される alpha の式 | `mult=alpha(0xfa7)/255`。`applied=clamp(mult×fade,0,mult)`（`\|fade\|<1e-4`→0） | `0x57eae5`-`0x57eba5`＋python | [確定(命令)] |
| 3 | テキスト側 128 との関係 | **無関係**。128 は `user13`→子 image `<alpha>`（v664 §d）。disablefade はフェード除外 | XML L484-488/L522-526＋式 | [確定(XML)] |
| 4 | フェードする対象 | 要素の**描画バッチ vertex alpha**（要素全体）。子へ再帰 | `0x57eb38`-`0x57eba5`／`0x57ec12` | [確定(命令)] |
| 5 | `disablefade=2.0` の効果 | `visible(0xfa1)` を 1.0（`\|fade\|<1`）/2.0 に強制して return。alpha は触らない | `0x57eabc`/`0x57eace` | [確定(命令)] |
| 6 | `_mouseover_any` の書き込み元 | EXE 固定コードに無し（文字列 0 件）。XML 動的 trait 5 定義 | v683 §1＋XML | [確定(命令)+確定(XML)] |
| 7 | 入力（`mouseover`）の書き手 | 33 サイト、定数 0.0/1.0。代表 `FUN_005821F0` が cursor hit-test で旧0/新1 | `0x582434`/`0x5826f9` | [確定(命令)] |
| 8 | 親の集約 | XML の `add` 直列 → `gt 0` → `sub 1`（toggle 3 項 / slider 6 項）。固定親ループではない | XML＋v683 §4 | [確定(XML)] |
| 9 | tick（評価時期） | `mouseover` を毎フレーム書く → `_mouseover_any` は hover 変化に追従。押下イベント非依存 | v683 §7 | [部分確定] |
| 10 | touch の写像 | 原作はカーソル。touch は「指がタイル上にある間」= hover 相当。押下/離上とは別 | `0x582406`/`0x582434` | [確定(命令)] |
| 11 | 押下中に行外 | 外れた時点で `mouseover=0`→`_mouseover_any=0`→消灯（離上を待たない） | `0x58242e`-`0x582434` | [確定(命令)] |
| 12 | 押下と hover は別か | 別。押下=`clicked`(`0xfe1`)、hover=`mouseover`(`0xfdd`) | `0x5825e4` vs `0x5826f9` | [確定(命令)] |
| 13 | #234 ③ の前提（無効=disablefade） | **誤り**。無効 alpha の源は `user13`、disablefade はフェード除外 | 総合 | [確定(命令)+確定(XML)] |

---

## 陰性対照

- **NC-1（ポインタの無い行で `_mouseover_any` は立たない）** `[確定(命令)]`: `_mouseover_any` の全項が `mouseover`。`FUN_005821F0` は hover から外れたタイルに `0x582434 push 0xfdd`（直前 `0x58242e fldz`）で **0.0** を書く。したがってカーソルが無い行は全項 0 → 和 0 → `gt 0` 不成立（handler `0x58C4DD` が 1.0）→ `sub 1` → **0.0**（marker alpha 0）。→ 「立たない」が式と書込の両方で示せる。
- **NC-2（`mouseover` は立つが押下していない要素がある）** `[確定(命令)]`: `mouseover`（`0x5826f9`）と `clicked`（`0x5825e4`/`0x5825fa`）は別 trait で別サイト。hover-only の要素は `mouseover=1, clicked=0`。両者を混同しないことの対照。
- **NC-3（`disablefade` 0 と既定で disabled 要素の alpha は変わらない ＝ 前提の反証）** `[確定(命令)]`: 未宣言は `0x588bf6 fldz`=0.0、`<disablefade>0</disablefade>` も 0.0。読者は `== 2.0` のみ真（`0x57ea88`/`0x57ea94`）なので両者は同一パス（alpha 適用）に入る。→ 「disablefade を 0 と既定で同じ disabled 要素の alpha が変わる」は **起きない**。128 の源は `user13`（別 trait）であり、`disablefade` は disabled の alpha を決めていない。
- **NC-4（`disablefade` 2.0 と 0 では挙動が違う ＝ 実効果の対照）** `[確定(命令)]`: `== 2.0`（`&true;`）は `visible`(`0xfa1`) を強制して return（`0x57eabc`、値 1.0/2.0）、`!= 2.0` は alpha に `clamp(mult×fade,0,mult)` を書く（`0x57eb38`-`0x57eba5`）。→ `disablefade` は「フェードで消えない」ためのフラグであって「無効色を alpha に置換」のトークンではないことの対照。
- **NC-5（`mouseover` の書き手はすべて定数 0/1。式や選択状態を混ぜない）** `[確定(命令)]`: 33 サイトは `fldz`/`fld1`（v683 §5、probe `v690_2`）。`listindex`/`user0`/`clicked` を `mouseover` に書くサイトは 0。→ 選択/押下が hover に混入しないことの対照。

---

## 未確定

- **`<disablefade> &true; </disablefade>` が engine 内で f32 `2.0` として格納される厳密経路**。読者 `FUN_0057EA20` が `== 2.0` を真とする事実と、出荷 XML が `&true;` を使う事実から「2.0 で格納される」ことは機能的に導かれるが、entity→float 変換関数の直接逆アセンブルは未実施（port `menu_xml_interpreter.cpp:663-682` の 1.0/2.0 モデルは根拠の裏付けであり証明ではない）。`[未確定]`
- **`0x581390`（hit-test）が読むカーソル座標のグローバル**。`FUN_009828c0`/`FUN_0070d300`/`FUN_00959d60` を経る点まで確認、座標源の特定は未了（v683 §5 の [部分確定] を継承）。`[未確定]`
- **`FUN_0057EA20` の `param_3`（第 2 の乗数）の供給元**。呼び元 `FUN_00583F40` 等で `fld1`/`fldz` と可変値が混在し、`disablefade` 分岐に入らないときの既定値がどの経路で決まるかの全数は未精査。`[未確定]`
- **`clicked=1→0` の 1 が consumer に観測されるか**（変化検出 `FUN_0058CA00` 経由で 1 の評価が走るのか、単なるパルスか）。視覚非接続（事実 (f)）の結論には影響しない。`[未確定]`（v686 §未確定 を継承）
- **`0xB3FCD4` 管理体と `FUN_00707530(tile,2)` の描画ノードの別**（2 つのフェード対象の役割分担）。フェードが要素の描画 alpha にかかることは確定。`[未確定]`
- **書込先 float スロット `+0xc`（stride `0x10`）が alpha であること**。RGBA 配列なら `+0xc` が A になる想定だが、バッファ要素の先頭レイアウト（先頭 3 dword の正体）は未確認。`0x57eb38 add ecx,0xc` が「4 float 中の 4 番目を書く」ことは確定。`[部分確定]`
- 原作 PC の実画面で `disablefade` がフェードを止めることの画素確認は未実施。`[未確認]`

---

## 来歴

| probe | 出力 | 内容 |
|---|---|---|
| `D:\re\v690_1.py` | `v690_1_out.txt` | 定数（`0xA379B4`=2.0 ほか）、`FUN_0057EA20` 全 disasm、`push 0xfa9` サイト、callers、helper heads |
| `D:\re\v690_2.py` | `v690_2_out.txt` | `push 0xfdd`(33)/`push 0xfe1`(11) サイト、`FUN_005821F0` の hover/click 領域、呼び元 ctx |
| `D:\re\v690_3.py` | `v690_3_out.txt` | `FUN_005821F0`/`FUN_00583F40`/hit-test の callers、`true`/`false` 文字列 xrefs |
| `D:\re\v690_4.py` | `v690_4_out.txt` | `FUN_00577c10` の bool('true') 分岐、`FUN_009828c0` head |
| `D:\re\v690_5.py` | `v690_5_out.txt` | 2.0f(`0x40000000`) push の 0x57xxxx-0x58xxxx 走査（0 件） |
| `[python]` | 本文 (b) | alpha クランプ式の再現検算 |

- 主要アドレス: reader `FUN_0057EA20`(`0x57EA20`)、disablefade 判定 `0x57EA88`/`0x57EA94`、alpha 正規化 `0x57EAF3`、visible 強制 `0x57EABC`/`0x57EACE`、alpha 書込 `0x57EB38`-`0x57EBA5`、子再帰 `0x57EC12`-`0x57EC9B`、hover 更新 `FUN_005821F0`(`0x5821F0`)、hit-test `FUN_00581390`(`0x581390`)、GetTraitF `0x588BD0`(`0x588BF6 fldz`)、SetFloat `0x58CEB0`、registry `FUN_0058A1C0`(`0x58AA0C`)。
- データ: `disablefade`=`0xfa9`、`visible`=`0xfa1`、`alpha`=`0xfa7`、`id`=`0xfa8`、`mouseover`=`0xfdd`、`clicked`=`0xfe1`、`clickcountbefore/after`=`0xfe2`/`0xfe3`、`clicksound`=`0xfe5`、`target`=`0xfc9`、`locus`=`0xfc8`。定数 `0xA379B4`=2.0f / `0xA3DDD8`=255.0(f64) / `0xA68FE0`=9.99999e-05(f64) / `0xA68FD8`=9000.0f。
- XML: `chargen/race_sex_menu.xml`（L437 user13 / L484-488・L522-526 arrow alpha / L438-444 toggle `_mouseover_any` / L531-534 marker alpha / L295-396 button template）、`main/map_menu.xml:1383-1392`、`master_menu_file.txt:22879-22885`。
- port: `app/src/main/cpp/ui/ui_button.cpp:23-26,130-136,191-201`、`app/src/main/cpp/ui/menu_xml_interpreter.cpp:663-682`、`app/src/main/cpp/tests/menu_xml_tests.cpp:825-860`。

## 効くチケット

| チケット | 本裁定の効き方 |
|---|---|
| **#234 ③** | **前提の訂正**: 「無効=disablefade」ではなく「無効 alpha 128 の源は `user13`」。`disablefade` はフェード除外フラグ（既定 0.0、`&true;`=2.0）。無効表現を色→alpha へ置換する裁定自体は維持できるが、値の根拠は `user13` の `<alpha>`（128/255）であって `disablefade` ではない。port の色変化（`disabledColor` 等）を alpha 表現へ移す際の正準 alpha は **128**。 |
| **#227** | `_mouseover_any` は hover 専用（`mouseover` のみ、選択/押下の項なし）。「押下中のみ alpha 255」の供給は原作一致でなく touch 代替の意図的逸脱。押下中に行外へ出たら消灯（原作はカーソル外れで 0）。port は `TOUCH_MOVE` 行外で `pressed` を保持するため、実装時に「外れ=off」を明示する必要がある。 |
