id: v664
title: v664 — ラベル色とキャンバス変換（色値と変換規則）
claim: ラベル文字色（RGB）= **(255,255,255)、alpha 255（不透明の白）**。判定: 確定（命令＋データで確認）。
status: confirmed
kind: 確定
targets: 0x387, 0xFA7, 0x58CEB0, 0xFCC, 0xFCD, 0xFCE, 0x5905F0, 0xa40098, 0x385, 0x480, 0x960, 0xA6AEC4
evidence: 確定(データ)
created: 2026-12-03
split: none
claims:
  - {target: -, status: hypothesis, text: "併せて 960x480 で `layoutScale=0.439` になる変換規則を確定する。"}
  - {target: -, status: hypothesis, text: "- EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（7,898,624 B、image base `0x400000`）"}
  - {target: -, status: hypothesis, text: "属性名↔ID 表は `FUN_0058A1C0`（223 エントリ、各 `push id; push name; mov ecx,esi; call 0x58A0A0`）。色に関係する行（`D:\\re\\v664_probe4.py` / `v664_p4out.txt`）:"}
  - {target: -, status: hypothesis, text: "| `alpha` | `0xFA7` | `red` | `0xFCC` |"}
  - {target: -, status: hypothesis, text: "| `green` | `0xFCD` | `blue` | `0xFCE` |"}
  - {target: -, status: hypothesis, text: "| `font` | `0xFD3` | `depth` | `0xFAB` |"}
  - {target: -, status: hypothesis, text: "チケットの仮説 `0xFB7`/`0xFB8`/`0xFB9` は誤り（表ではそれぞれ `user9`/`user10`/`user11`）。色は `0xFCC`/`0xFCD`/`0xFCE`（RGB）＋ `0xFA7`（alpha）。"}
  - {target: -, status: hypothesis, text: "`red`/`green`/`blue`/`alpha` は float の trait で、下限 0・上限 255。同種の色は LoadingMenu で `RGB(117,59,33)`（既存 memory `STATE.md:4521`）のように 0..255 で書かれる。trait setter は `0x58CEB0`（float, `push id; push value; mov ecx,obj; call`）と `0x58CED0`（string）。"}
  - {target: -, status: confirmed, text: "00582029 d9059800a400 fld dword ptr [0xa40098] ; = 255.0f"}
  - {target: -, status: hypothesis, text: "00582030 68a70f0000 push 0xfa7 ; alpha"}
  - {target: -, status: hypothesis, text: "0058203a e871ae0000 call 0x58ceb0 ; SetTraitF(alpha, 255.0)"}
  - {target: -, status: hypothesis, text: "0058203f d9059800a400 fld dword ptr [0xa40098]"}
  - {target: -, status: hypothesis, text: "00582049 68cc0f0000 push 0xfcc ; red"}
  - {target: -, status: hypothesis, text: "00582050 call 0x58ceb0 ; SetTraitF(red, 255.0)"}
  - {target: -, status: hypothesis, text: "0058205f 68cd0f0000 push 0xfcd ; green"}
  - {target: -, status: hypothesis, text: "00582066 call 0x58ceb0 ; SetTraitF(green, 255.0)"}
  - {target: -, status: hypothesis, text: "00582075 68ce0f0000 push 0xfce ; blue"}
  - {target: -, status: hypothesis, text: "0058207c call 0x58ceb0 ; SetTraitF(blue, 255.0)"}
  - {target: -, status: confirmed, text: "- `0xA40098` = `00007f43` = **255.0f**。→ 既定は `red=green=blue=alpha=255.0`（不透明の白）。"}
  - {target: -, status: hypothesis, text: "- 同 ctor は `visible=1.0`（`0xFA1`）、`x=y=0`（`0xFAD`/`0xFAC`）、`depth=[0xA342A0]`、`width=height=[0xA56670]`、`filename=\"…\"`（`0xFE6`）も同時に設定する。＝**定数による既定**で、親からの継承ではない。"}
  - {target: -, status: hypothesis, text: "- 色 trait の id = `red`=`0xFCC` / `green`=`0xFCD` / `blue`=`0xFCE` / `alpha`=`0xFA7`。値域 = 0..255。判定: 確定（命令＋データで確認）。"}
  - {target: -, status: hypothesis, text: "- 未指定時のフォールバック = **定数 255（`0xA40098`）**。親継承ではない（`FUN_00581CC0` が生成時に設定）。判定: 確定（命令で確認）。"}
  - {target: -, status: hypothesis, text: "- **`alpha` と色の混同回避**: template 102 の `image`（L484）の `alpha` は要素不透明度で、ラベル色ではない。→ 別 trait であることを確認（`alpha`=`0xFA7` は要素にもテキストにも付く汎用 trait）。判定: PASS（命令で確認）。"}
  - {target: -, status: hypothesis, text: "- 1280x960 → `layoutScale=1`、origin `(100,195)`。"}
  - {target: -, status: hypothesis, text: "- 1920x1080 → `layoutScale=1.125`、letterbox x offset `240`、origin `(352.5, 219.375)`。"}
  - {target: -, status: hypothesis, text: "**(d) EXE 側に 1280x960 を倍率の基準とする定数は見当たらない（データで確認）**"}
  - {target: -, status: hypothesis, text: "`v664_probe2` の全走査: f32 `1280.0`（`0000a044`）と `960.0`（`00007044`）はともに **コード即値（`.text`）として 0 件**（.data に 1 件ずつのみ）。`0xA40098=255.0` のような描画定数はあるが、1280/960 は UI 倍率の基準として即値参照されない。メニュー XML は絶対 px（`<x>70</x>` 等）＋ `screen()`（`0x138E`）で配置され、基準解像度そのものは EXE に定数として無い。"}
  - {target: -, status: hypothesis, text: "- 基準解像度 = **1280x960**。出所 = port の定数（`race_sex_panel.h:393-394`）で、アプリ既存規約（`ui_inventory_panel`、spec §9.5、`docs/chargen_ui_spec.md:242` `[確定(データ)]`）に追従。INI/GMST/EXE 定数由来ではない。判定: 確定（ソースで確認）。"}
  - {target: -, status: hypothesis, text: "- 960x480 の算出 = `min(960/1280, 480/960) = min(0.75, 0.5) = 0.5`。判定: 確定（算出）。"}
  - {target: -, status: hypothesis, text: "- 1280x960（4:3、基準と同じ）→ `0.75` と `1.0` のどちらも拘束せず `1.0`。"}
  - {target: -, status: hypothesis, text: "- 1920x1080（16:9、横長）→ `min(1.5, 1.125) = 1.125`。横 `1.5` > 縦 `1.125` なので**縦（height）基準**で、x に letterbox offset `(1920-1280*1.125)/2 = 240` が乗る。"}
  - {target: -, status: hypothesis, text: "- **0.439 の算出式は未確定**。port の規則で 960x480 は `0.5` になり、`0.439` は `min(960/1280, 480/960)` では出ない。候補（いずれも裏付けなしの算術メモ）:"}
  - {target: -, status: hypothesis, text: "- リポジトリ・EXE のいずれにも `0.439` を layoutScale として生む式・定数は見つからない（`D:\\re` と repo 全走査）。「960x480 → 0.439」は port の現行規則と一致しない。判定: **未確定**（0.439 の出所が repo/EXE に無い）。"}
  - {target: -, status: hypothesis, text: "`D:\\re\\v664_probe11.py` / `v664_p11out.txt`: 全 `SetTraitF`（`0x58CEB0`）呼び出し 1767 サイトを走査し、直前に push された trait id が `red`(`0xFCC`)/`green`(`0xFCD`)/`blue`(`0xFCE`) のものを列挙した。ヒットする関数は以下のみ:"}
  - {target: -, status: hypothesis, text: "| red/green/blue/alpha | `FUN_00581CC0` | `0x582050/66/7C`, `0x58203A` | **カーソル** 'Cursor'（`Menus\\Misc\\cursor.dds`）の既定 = 255 |"}
  - {target: -, status: hypothesis, text: "| red | `0x5905F0`(TileText vt+0x2C) | `0x59061A` | 255（後述） |"}
  - {target: -, status: hypothesis, text: "| red/green/blue | `FUN_00591D40`(TileRect vt+0x04) | `0x591D6A/80/96` | 255, alpha=0 |"}
  - {target: -, status: hypothesis, text: "| red/green/blue | `FUN_00592250`(TileText vt+0x04) | `0x59228B/A1/B7` | **117/59/33**, alpha=255 |"}
  - {target: -, status: hypothesis, text: "すべて生成時定数。`mouseover`/`enabled`/`disabled`/`user13` を条件に RGB を設定するサイトは 0。状態変化（`mouseover`・`user13`）で書き換わる色系 trait は **`alpha`(`0xFA7`) のみ**。"}
  - {target: -, status: hypothesis, text: "`D:\\re\\v664_probe7.py` / `v664_p7out.txt`（`FUN_00592390` 全 0x592390..0x592A70 を walk）。色の取り出しは次の一箇所だけ:"}
  - {target: -, status: hypothesis, text: "005924BB push 0xfcc ; call 0x588b80 ; HasTrait(red)"}
  - {target: -, status: hypothesis, text: "005924CB push 0xfcc ; call 0x588bd0 ; GetTraitF(red) (無ければ fldz=0)"}
  - {target: -, status: hypothesis, text: "005924DB push 0xfcd / 005924FF push 0xfce / 00592523 push 0xfa7 ; 同型で green/blue/alpha"}
  - {target: -, status: hypothesis, text: "00592541 push 0xfa7 ; call 0x588bd0 ; alpha（後段で RGB との比演算に使う）"}
  - {target: -, status: hypothesis, text: "同関数が読む状態系 trait は `clips`(`0xFC8`→`[esi+0x2c]|=0x200`)、`ishtml`(`0xFD8`)、`visible`(`0xFA1`)、`pagenum`(`0xFD7`)/`pagecount`(`0xFEF`) のみで、いずれも RGB/alpha に乗算・加算しない。`mouseover`(`0xFDD`) は `FUN_00592390` に現れない（後述 (e)）。→ ラベル色は element 自身の `red`/`green`/`blue`/`alpha` trait のみで決まる。状態の入力は無い。"}
  - {target: -, status: hypothesis, text: "`<text>`（typecode `0x387`）の生成連鎖は一意:"}
  - {target: -, status: hypothesis, text: "FUN_00590330 (0x590369) → FUN_005902A0 (0x5902EB) → FUN_0058FEC0 (0x58FEFF) → FUN_0058FD90 ; TileText ctor"}
  - {target: -, status: hypothesis, text: "00590377 mov edx, dword ptr [esi] ; esi = 生成した要素"}
  - {target: -, status: hypothesis, text: "00590379 mov eax, dword ptr [edx + 4] ; slot +4"}
  - {target: -, status: hypothesis, text: "0059037C push 0 / 0059037E push 0 / 00590380 push ebp"}
  - {target: -, status: hypothesis, text: "00590381 mov ecx, esi"}
  - {target: -, status: hypothesis, text: "00590383 call eax ; ← 既定値設定"}
  - {target: -, status: hypothesis, text: "`TileText` の vtable は `0xA6AEC4`（RTTI 実測 `.?AVTileText@@`、`v664_probe15.py`）。slot+4 = `FUN_00592250`（`0x592250`）。この本体（`v664_p9out.txt`）:"}
  - {target: -, status: hypothesis, text: "00592269 push 0xa36430 (\" \"); push 0xfde(string); call 0x58ced0 ; SetString(\" \")"}
  - {target: -, status: hypothesis, text: "0059227A fld [0xa6b1a0]=117 ; push 0xfcc ; call 0x58ceb0 ; red = 117"}
  - {target: -, status: hypothesis, text: "00592290 fld [0xa6b19c]=59 ; push 0xfcd ; call 0x58ceb0 ; green = 59"}
  - {target: -, status: hypothesis, text: "005922A6 fld [0xa6b198]=33 ; push 0xfce ; call 0x58ceb0 ; blue = 33"}
  - {target: -, status: hypothesis, text: "005922BC fld [0xa40098]=255 ; push 0xfa7 ; call 0x58ceb0 ; alpha = 255"}
  - {target: -, status: hypothesis, text: "**節1(c) の `FUN_00581CC0` は誤同定**。同関数は `'Cursor'` タイル（`Menus\\Misc\\cursor.dds`、`v664_p6out.txt` 0x581F91/0x581FE7）を作るカーソル初期化で、テキストではない。節1(c) の「text tile ctor = FUN_00581CC0 → 既定 255」は根拠不成立。"}
  - {target: -, status: hypothesis, text: "- `mouseover`(`0xFDD`) の使用関数はメニュー固有群のみ（`v664_probe8.py`: `FUN_0057D730`/`FUN_0057F9F0`/`FUN_00580BA0`/`FUN_005821F0`/`0x5821F0` …）。汎用タイル layout `FUN_00592390` には現れない。"}
  - {target: -, status: hypothesis, text: "- `disablefade`(`0xFA9`) は `FUN_0057EA20` のみ。同関数はフェード中に `visible`(`0xFA1`) と `alpha`(`0xFA7`) を操作し、RGB は触らない（`v664_probe8.py`）。"}
  - {target: -, status: hypothesis, text: "`FUN_00592390` の後段（`0x592523`-`0x592617`）は D=255.0（`[0xa3ddd8]` 実測 f64=255.0）と alpha を係数に RGB を再構成する（`fdiv` 連鎖）。alpha=255 では恒等（0x5925E0 付近の出力は入力 RGB のまま）。**状態値はこの計算の入力に一切ならない**。"}
  - {target: -, status: hypothesis, text: "EXE 内の色名文字列を全走査（`v664_probe` 経由）: メニュー汎用の `iTextColor*` 等は存在しない。あるのは `rDebugTextColor:Menu`（INI 登録、ファイルオフセット 6715972、既定 `0xFFFBE9FF` = デバッグテキスト専用、`tmp/re/v209_rdebugtextcolor.md`）。メニュー文字色は element trait（無指定時は (c) の既定 (117,59,33)）で決まる。"}
  - {target: -, status: hypothesis, text: "- TileText vtable+0x2C = `0x5905F0` も RGB/alpha=255 を設定する（fact (a) 表）。生成経路（+0x04）とは別の白設定メソッドで、呼び出し元は静的検索で 0 件。用途（サブクラス／特定メニュー／リセット）は**未確定**。"}
  - {target: -, status: hypothesis, text: "- alpha → RGB の厳密式（premultiply `R·α/255` か unpremultiply `R·255/α` か）は未確定（`0x592523`-`0x592617` の x87 スタックを静的追跡で確定できず。`v664_probe25.py` の模擬は不一致）。ただし **alpha=255 では恒等**なので本追補の結論（既定色・コントラスト）には影響しない。"}
  - {target: -, status: hypothesis, text: "- fact (a) の走査は `SetTraitF` 直前に push された **即値/即値ロード** の色 id（`0xFCC/0xFCD/0xFCE`）を対象とする。trait id・値を完全に実行時計算する色書込み（例: テーブル経由）は静的に捕捉できない（該当サイトは今回未検出）。"}
  - {target: -, status: hypothesis, text: "- この `<image>` に `<red>/<green>/<blue>/<alpha>` は無い → 既定（白 tint）。→ 背景色は**絵柄自身の画素**で決まる。TileImage の既定値メソッド（vtable+4 = `FUN_00590F80`）は rgb/α を `[0xA40098]`=255.0 に設定する（`v664_p36out.txt`）。"}
  - {target: -, status: hypothesis, text: "- `label-region-compare.png`（680x160）を復号して集計（本 probe）。支配色は `(61,61,73)` で左 28240/43776 = 64.5 %、右 28112/43776 = 64.2 %。勾配の無い**単一色**。"}
  - {target: -, status: hypothesis, text: "**(c) `<text>` 全件の ctor 経路 ＝ 7/7 が `text`→0x387→TileText の唯一経路（命令＋データで確認）**"}
  - {target: -, status: hypothesis, text: "| `rect` | `0x385` | `3d` / `nif` | `0x388` |"}
  - {target: -, status: hypothesis, text: "| `image` | `0x386` | `window` | `0x38b` |"}
  - {target: -, status: hypothesis, text: "| **`text`** | **`0x387`** | `template` | `0x3e7` |"}
  - {target: -, status: hypothesis, text: "名前解決は同一のグローバル記号表: 登録 `FUN_0058A0A0(name, code)`（bucket `0xb3b0b0`/`0xb3b0b4`、先頭文字で振り分け）と参照 `FUN_00588EF0(name)`（同じ bucket を `__mbsicmp` で照合し `[edi]` を返す）が同一表を使う（`v664_p35out.txt`）。→ パーサはこの表でタグ名→code を引く。"}
  - {target: -, status: hypothesis, text: "型コード→クラスのファクトリ `FUN_005902A0`（`v664_p26out.txt`）: `eax=code-0x385; if(eax>6) return 0; jmp jump[0x590314+eax*4]`。jump table（`v664_p27out.txt`）:"}
  - {target: -, status: hypothesis, text: "| `0x387` | `FUN_0058FEC0` → `FUN_0058FD90`（TileText ctor、`[esi]=0xA6AEC4`） |"}
  - {target: -, status: hypothesis, text: "| `0x385` | `FUN_00590070`（rect 系） |"}
  - {target: -, status: hypothesis, text: "| `0x386` | `FUN_00590000`（TileImage） |"}
  - {target: -, status: hypothesis, text: "| `0x388` | `0x58FF50`（Tile3D） |"}
  - {target: -, status: hypothesis, text: "- `race_sex_menu.xml` の `<text>` は **7 件**（L48 `race_name` / L339 `button_label` / L347 `button_text` / L464 `toggle_label` / L490 `toggle_value` / L615 `slider_label` / L686 `race_template_text`）。全件タグ `text` → code `0x387` → **TileText の唯一経路**。"}
  - {target: -, status: hypothesis, text: "- 生成直後に `FUN_00590330` が vtable+4 を呼ぶ（0x590377 `mov eax,[edx+4]; call eax`）→ TileText slot+4 = `FUN_00592250`（既定 `(117,59,33)`/α255）。**全 7 件に通る**。"}
  - {target: -, status: hypothesis, text: "- `TileRect` vt+0x04 = `FUN_00591D40` が担うのは code `0x385`（`rect`）のみ。`<text>` は `0x387` なので `FUN_00591D40` には到達しない。"}
  - {target: -, status: hypothesis, text: "トグル矢印の `<alpha>`（`race_sex_menu.xml` L484-488 / L522-526）= `copy 128 → onlyif(user13) → add 128`。演算子 id（`FUN_0058A1C0` 登録、`v664_p34out.txt`）: `copy`=`0x7D1` / `add`=`0x7D2` / `onlyif`=`0x7E5` / `onlyifnot`=`0x7E6`。"}
  - {target: -, status: hypothesis, text: "**(e) `vt+0x2C = 0x5905F0` ＝ 隣の Tile3D vtable の slot+0x04（命令で確認）**"}
  - {target: -, status: hypothesis, text: "TileText vtable `0xA6AEC4` は **7 slot（+0x00..+0x18）**で終わり、直後 +0x1C はクラス名文字列 `\"TEXT\"`（`0xA6AEE0`、slot+0x10 の getter `FUN_0058FE40` が返す）（`v664_p26out.txt`）。"}
  - {target: -, status: hypothesis, text: "- `0x5905F0` は `0xA6AEC4+0x2C = 0xA6AEF0` ＝ **隣の vtable `0xA6AEEC`（RTTI `.?AVTile3D@@`）の slot+0x04**。`0x5905F0` を格納する dword は `0xA6AEF0` の 1 箇所のみ（`v664_p26out.txt` 末尾）。"}
  - {target: -, status: hypothesis, text: "- → 「vt+0x2C」は vtable の外（隣の vtable）を読んだ誤り。Tile3D（code `0x388`）の既定値メソッドであって、TileText のメソッドではない。`<text>`（`0x387`）が `0x5905F0` を通る経路は存在しない。TileText の既定値は vtable+4 の `FUN_00592250` で確定。"}
  - {target: -, status: hypothesis, text: "- `<text>` 網羅: **7/7** が `text`→`0x387`→TileText の唯一経路、既定 `(117,59,33)`。TileRect / `0x5905F0` は通らない。確定（命令＋データで確認）。"}
  - {target: -, status: hypothesis, text: "- **明示色メニューが既定を上書きする**: ContainerMenu カテゴリ見出しは `<red>51</red><green>79</green><blue>142</blue>`（追補の引用、`container_menu.xml` L693-695）。タグは同じ `text`→`0x387`→TileText（既定 117,59,33 を先に設定）で、XML の SetTraitF が後から上書きする。→ ctor は変わらず、値だけ置換。判定: PASS（データ＋命令で確認）。"}
  - {target: -, status: hypothesis, text: "- **`text` と `rect` の取り違えなし**: 名前表は `text`=`0x387` / `rect`=`0x385` を別 code に割当て、ファクトリも別経路（TileText / rect 系）。`<text>` に TileRect 既定（`FUN_00591D40`。rgb=255,α=0）が入る余地は無い。判定: PASS（データ＋命令で確認）。"}
  - {target: -, status: hypothesis, text: "- **`onlyif`（id `0x7E5`）の EXE 演算子実装の直接逆アセンブルは未完**。本節の意味論は「名前表で onlyif=0x7E5 を確認」＋「port interpreter の RE 記述（累算器ゲート）とゲームの『無効矢印は半透明』挙動」による。演算子本体の静的トレースは別途。"}
  - {target: -, status: hypothesis, text: "- `label-region-compare.png` の crop は 680x160（左右＋中央赤帯）で、device.md の計測矩形 `x=340..420, y=200..240` とは寸法が一致しない。median の絶対値は crop 依存。本節は「median が背景支配」という**切り分け**を示すもので、絶対値の一致は主張しない。"}
  - {target: -, status: hypothesis, text: "- 2026-12-02 probe1–6（`D:\\re\\v664_probe*.py` / `*_out.txt`）。色系 trait（`red`=`0xFCC`/`green`=`0xFCD`/`blue`=`0xFCE`/`alpha`=`0xFA7`）と text 既定色（`FUN_00581CC0`→`0xA40098`=255.0f）を同定。port の変換規則（`min(sw/1280, sh/960)`、letterbox、float、共通）を確認。0.439 は未確定。"}
  - {target: -, status: hypothesis, text: "- 2026-12-03 追補節を追加。状態別色上書きを描画命令側で確認/反証（probe7–25、`D:\\re\\v664_probe*.py`）。RGB は状態で変わらず alpha のみ状態依存、かつ `<text>` 既定色は白でなく `RGB(117,59,33)`（TileText vt+0x04 = `FUN_00592250`、生成 `FUN_00590330` が呼ぶ）と確定。節1(c) の `FUN_00581CC0` は誤同定（カーソル）。"}
  - {target: -, status: hypothesis, text: "- 2026-12-03 追補2 を追加（probe26–36、`D:\\re\\v664_probe2[6-9].py` / `v664_probe3[0-6].py`）。背景の出所（原作 = `Menus\\GenericBackground\\center_background.dds`、実機 `(62,62,73)` は port の solid／PNG 復号）、グリフ直下コントラスト（原作 7.19:1、port 1.41:1、median は背景支配）、`<text>` 全 7 件の唯一経路（`text`→`0x387`→TileText、名前表と factory jump table）、alpha 無効時 128、`0x5905F0` = 隣の Tile3D vtable slot+0x04 を確定。追補の 1.21:1 を訂正。"}
値表: claims.tsv#36320-36413, targets.tsv

# v664 — ラベル色とキャンバス変換（色値と変換規則）

チケット: #217。ラベル色が spec に無い。golden は暗色ラベルを検出できない（ed27414）ため実測で埋める。
併せて 960x480 で `layoutScale=0.439` になる変換規則を確定する。

解析対象:
- EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B、image base `0x400000`）
- XML: `D:\re\race_sex_menu.xml`（md5 `d367341334fa89101ba4fc077edb52fe`、22156B、CRLF、705 行）
- port 側（読むだけ・変更禁止）: `app/src/main/cpp/ui/ui_draw_helper.cpp`、`app/src/main/cpp/engine/renderer.cpp`、`app/src/main/cpp/ui/race_sex_panel.cpp|.h`

知り方の凡例: 「命令で確認」= 逆アセンブル、「データで確認」= XML/EXE/ESM バイト列、「推測」= 未確認の推定。

---

## 節1: 色（色系 trait と template 102/103 の子 `<text>` の色継承）

### 事実

**(a) 色系 trait の id は `red`/`green`/`blue`/`alpha`（命令＋データで確認）**

属性名↔ID 表は `FUN_0058A1C0`（223 エントリ、各 `push id; push name; mov ecx,esi; call 0x58A0A0`）。色に関係する行（`D:\re\v664_probe4.py` / `v664_p4out.txt`）:

| 名前 | id | 名前 | id |
|---|---|---|---|
| `alpha` | `0xFA7` | `red` | `0xFCC` |
| `green` | `0xFCD` | `blue` | `0xFCE` |
| `font` | `0xFD3` | `depth` | `0xFAB` |

チケットの仮説 `0xFB7`/`0xFB8`/`0xFB9` は誤り（表ではそれぞれ `user9`/`user10`/`user11`）。色は `0xFCC`/`0xFCD`/`0xFCE`（RGB）＋ `0xFA7`（alpha）。

**(b) 値域 = 0..255（データで確認）**

`red`/`green`/`blue`/`alpha` は float の trait で、下限 0・上限 255。同種の色は LoadingMenu で `RGB(117,59,33)`（既存 memory `STATE.md:4521`）のように 0..255 で書かれる。trait setter は `0x58CEB0`（float, `push id; push value; mov ecx,obj; call`）と `0x58CED0`（string）。

**(c) 未指定時の既定値 = 255（＝不透明の白）。親継承ではなく**定数**（命令＋データで確認）**

テキストタイルの生成 `FUN_00581CC0` が全 `<text>` に既定 trait を設定する（`D:\re\v664_probe6.py` / `v664_p6out.txt`）:

```
00582029  d9059800a400   fld dword ptr [0xa40098]   ; = 255.0f
00582030  68a70f0000     push 0xfa7                 ; alpha
0058203a  e871ae0000     call 0x58ceb0              ; SetTraitF(alpha, 255.0)
0058203f  d9059800a400   fld dword ptr [0xa40098]
00582049  68cc0f0000     push 0xfcc                 ; red
00582050  call 0x58ceb0                              ; SetTraitF(red, 255.0)
0058205f  68cd0f0000     push 0xfcd                 ; green
00582066  call 0x58ceb0                              ; SetTraitF(green, 255.0)
00582075  68ce0f0000     push 0xfce                 ; blue
0058207c  call 0x58ceb0                              ; SetTraitF(blue, 255.0)
```

- `0xA40098` = `00007f43` = **255.0f**。→ 既定は `red=green=blue=alpha=255.0`（不透明の白）。
- 同 ctor は `visible=1.0`（`0xFA1`）、`x=y=0`（`0xFAD`/`0xFAC`）、`depth=[0xA342A0]`、`width=height=[0xA56670]`、`filename="…"`（`0xFE6`）も同時に設定する。＝**定数による既定**で、親からの継承ではない。

**(d) template 102/103 の子 `<text>` は色を一切指定しない（データで確認）**

`race_sex_menu.xml` の該当 `<text>`:

| 行 | 要素 | 指定 trait |
|---|---|---|
| L339-346 | `race_template_button_label`（template 101 button） | `<string>` `<font>3` `<x>` `<y>` `<depth>` `<clips>` |
| L464-471 | `race_template_toggle_label`（template 102 toggle） | `<string>`（parent user2）`<font>3` `<x>0` `<y>0` `<depth>2` `<clips>` |
| L490-507 | `race_template_toggle_value`（102） | `<string>`（parent user6）`<justify>` `<wrapwidth>250` `<clicksound>` `<x>` `<y>` `<depth>5` `<clips>` |
| L615-622 | `race_template_slider_label`（template 103 slider） | `<string>`（parent user2）`<font>3` `<x>0` `<y>0` `<depth>3` `<clips>` |

`<red>`/`<green>`/`<blue>`/`<alpha>` はいずれにも無い。→ 既定の白（255,255,255,255）が使われる。

### 判定

- ラベル文字色（RGB）= **`(255,255,255)`、alpha `255`（不透明の白）**。判定: 確定（命令＋データで確認）。
- 色 trait の id = `red`=`0xFCC` / `green`=`0xFCD` / `blue`=`0xFCE` / `alpha`=`0xFA7`。値域 = 0..255。判定: 確定（命令＋データで確認）。
- 未指定時のフォールバック = **定数 255（`0xA40098`）**。親継承ではない（`FUN_00581CC0` が生成時に設定）。判定: 確定（命令で確認）。
- 状態（通常/選択/無効）ごとの色差 = **無し**。template 102/103 の `<text>` に状態依存の色 trait が無いため、通常/選択/無効で同一の白。無効（`user13=false`）は子 `image` の `alpha`（`128`→`0`、L484-488/L522-526）を、選択（`_mouseover_any`）は marker の `alpha`（L531-534）を変えるだけで、ラベルの RGB は変えない。判定: 確定（データで確認）。

### 陰性対照

- **同一メニュー内で状態だけ違う 2 サンプル**: `race_template_toggle_label`（L464、有効/無効は `user13`）と `race_template_slider_label`（L615、`user13`）はいずれも色指定が皆無で、既定の白のみ。→ 状態差は無い。判定: PASS（データで確認）。
- **色を明示した他メニューとの比較**: LoadingMenu の `load_loading` は `RGB(117,59,33)` を明示（既存 memory）→ 指定があれば既定の白を上書きする。→ 「未指定＝白」が正しいことの対照。判定: PASS（データで確認）。
- **`alpha` と色の混同回避**: template 102 の `image`（L484）の `alpha` は要素不透明度で、ラベル色ではない。→ 別 trait であることを確認（`alpha`=`0xFA7` は要素にもテキストにも付く汎用 trait）。判定: PASS（命令で確認）。

### 未確定

- エンジンが「無効/選択」時に色を暗くする追加処理の有無（XML 外）。`FUN_00581CC0` の既定設定に状態分岐は無いが、描画時に `user13`/`mouseover` で RGB を変える経路は本調査では追えていない。
- port 側の `race_sex_panel_instantiator.cpp:26` は `kLabelColor = (0.72,0.64,0.49)`（`title_screen.h` の `COLOR_PARCHMENT`）をラベルに使う。これは port の独自選択で、原作の既定（白）と異なる（差分として記録）。
- `race_name`（id 10）等、他要素の既定色は本節の範囲外。

---

## 節2: キャンバス→端末の変換（letterbox/stretch、layoutScale 0.439）

### 事実

**(a) port の変換規則（ソースで確認。読むだけ）**

`app/src/main/cpp/ui/race_sex_panel.cpp:589-606`:

```cpp
float RaceSexPanel::layoutScale() const {
    const float sw = static_cast<float>(screenWidth);
    const float sh = static_cast<float>(screenHeight);
    if (sw <= 0.0f || sh <= 0.0f) return 1.0f;
    const float s = std::min(sw / CANVAS_WIDTH, sh / CANVAS_HEIGHT);
    return s > 0.0f ? s : 1.0f;
}
float RaceSexPanel::panelOriginX() const {
    const float s = layoutScale();
    return (screenWidth - CANVAS_WIDTH * s) * 0.5f + PANEL_CANVAS_X * s;
}
float RaceSexPanel::panelOriginY() const {
    const float s = layoutScale();
    return (screenHeight - CANVAS_HEIGHT * s) * 0.5f + PANEL_CANVAS_Y * s;
}
```

定数（`app/src/main/cpp/ui/race_sex_panel.h:393-396`）: `CANVAS_WIDTH = 1280.0f`、`CANVAS_HEIGHT = 960.0f`、`PANEL_CANVAS_X = 100.0f`、`PANEL_CANVAS_Y = 195.0f`。

**(b) `UIDrawHelper::drawColoredQuad` は端末解像度そのままの ortho（ソースで確認）**

`app/src/main/cpp/ui/ui_draw_helper.cpp:343-381`: `left=0, right=screenW, top=0, bottom=screenH` の ortho（`2/(right-left)`, `-2/(bottom-top)`）。**追加のスケールは無し**。キャンバス→端末の倍率はパネル側の `layoutScale` が担う。

**(c) 実測値（port テストで確認）**

`app/src/main/cpp/tests/race_sex_panel_tests.cpp:1438-1454`:
- 1280x960 → `layoutScale=1`、origin `(100,195)`。
- 1920x1080 → `layoutScale=1.125`、letterbox x offset `240`、origin `(352.5, 219.375)`。

**(d) EXE 側に 1280x960 を倍率の基準とする定数は見当たらない（データで確認）**

`v664_probe2` の全走査: f32 `1280.0`（`0000a044`）と `960.0`（`00007044`）はともに **コード即値（`.text`）として 0 件**（.data に 1 件ずつのみ）。`0xA40098=255.0` のような描画定数はあるが、1280/960 は UI 倍率の基準として即値参照されない。メニュー XML は絶対 px（`<x>70</x>` 等）＋ `screen()`（`0x138E`）で配置され、基準解像度そのものは EXE に定数として無い。

### 判定

- 基準解像度 = **1280x960**。出所 = port の定数（`race_sex_panel.h:393-394`）で、アプリ既存規約（`ui_inventory_panel`、spec §9.5、`docs/chargen_ui_spec.md:242` `[確定(データ)]`）に追従。INI/GMST/EXE 定数由来ではない。判定: 確定（ソースで確認）。
- letterbox か stretch = **letterbox**（`min(sw/W, sh/H)` の共通倍率＋中央寄せ origin）。判定: 確定（ソース＋テストで確認）。
- 倍率の丸め = **丸めなし**（float のまま。`s > 0.0f ? s : 1.0f` のガードのみ）。判定: 確定（ソースで確認）。
- 縦横で倍率が独立か共通 = **共通**（`std::min(sw/W, sh/H)` の単一倍率を両軸に適用）。判定: 確定（ソースで確認）。
- 960x480 の算出 = `min(960/1280, 480/960) = min(0.75, 0.5) = 0.5`。判定: 確定（算出）。

### 陰性対照

- **アスペクト別の 2 例で縦基準/横基準を切り分け**（テストで確認）:
  - 1280x960（4:3、基準と同じ）→ `0.75` と `1.0` のどちらも拘束せず `1.0`。
  - 1920x1080（16:9、横長）→ `min(1.5, 1.125) = 1.125`。横 `1.5` > 縦 `1.125` なので**縦（height）基準**で、x に letterbox offset `(1920-1280*1.125)/2 = 240` が乗る。
  - → 拘束する軸はアスペクト依存で、常に `min`（＝両方が候補）。判定: PASS（テストで確認）。

### 未確定

- **0.439 の算出式は未確定**。port の規則で 960x480 は `0.5` になり、`0.439` は `min(960/1280, 480/960)` では出ない。候補（いずれも裏付けなしの算術メモ）:
  - `480 / 1092.5 ≈ 0.4392`（EXE に f32 `1092.0` が 2 箇所あるが、参照元は `FUN_007693e0`/`FUN_00769700` = 描画系で UI 倍率ではない）。
  - `562.5 / 1280 = 0.43906`（`1280*0.439` の逆算で根拠なし）。
  - リポジトリ・EXE のいずれにも `0.439` を layoutScale として生む式・定数は見つからない（`D:\re` と repo 全走査）。「960x480 → 0.439」は port の現行規則と一致しない。判定: **未確定**（0.439 の出所が repo/EXE に無い）。
- EXE 側の UI 倍率そのもの（メニューを解像度差でどうスケールするか）。1280/960 は EXE のコード即値に無く、XML は絶対 px 配置のため、原作は「基準解像度で一様スケール」以外の方式（ネイティブ px 描画）の可能性がある。本調査では確定できていない。

---

## 追補: ラベル色の状態別上書き（通常/選択/無効）

節1の暫定結論「状態で色は変わらない（XML に状態依存の色 trait が無い）」を、**描画側の命令**で確認または反証する。対象: テキストタイルの色が `enabled`/`mouseover`（無効/選択）で変調される経路の有無、変調があるなら状態→RGB/alpha の対応、パネル背景色とラベル実効色のコントラスト（port `race_sex_panel_instantiator.cpp:26 kLabelColor=(0.72,0.64,0.49)` との比較）。

### 事実

**(a) RGB を書く命令はコンストラクタだけ。状態ハンドラに色の書き込みは 1 件も無い（命令で確認）**

`D:\re\v664_probe11.py` / `v664_p11out.txt`: 全 `SetTraitF`（`0x58CEB0`）呼び出し 1767 サイトを走査し、直前に push された trait id が `red`(`0xFCC`)/`green`(`0xFCD`)/`blue`(`0xFCE`) のものを列挙した。ヒットする関数は以下のみ:

| trait | 関数 | サイト | 内容 |
|---|---|---|---|
| red/green/blue/alpha | `FUN_00581CC0` | `0x582050/66/7C`, `0x58203A` | **カーソル** 'Cursor'（`Menus\Misc\cursor.dds`）の既定 = 255 |
| red | `0x5905F0`(TileText vt+0x2C) | `0x59061A` | 255（後述） |
| red/green/blue | `FUN_00591D40`(TileRect vt+0x04) | `0x591D6A/80/96` | 255, alpha=0 |
| red/green/blue | `FUN_00592250`(TileText vt+0x04) | `0x59228B/A1/B7` | **117/59/33**, alpha=255 |
| red/green/blue | `FUN_0059BA40` / `FUN_0059E680` | — | 他クラス ctor |
| red/blue | `FUN_0059C3F0` | — | 他クラス ctor |

すべて生成時定数。`mouseover`/`enabled`/`disabled`/`user13` を条件に RGB を設定するサイトは 0。状態変化（`mouseover`・`user13`）で書き換わる色系 trait は **`alpha`(`0xFA7`) のみ**。

**(b) テキストタイルの実 update = `FUN_00592390` は RGB を状態から取らない（命令で確認）**

`D:\re\v664_probe7.py` / `v664_p7out.txt`（`FUN_00592390` 全 0x592390..0x592A70 を walk）。色の取り出しは次の一箇所だけ:

```
005924BB  push 0xfcc ; call 0x588b80  ; HasTrait(red)
005924CB  push 0xfcc ; call 0x588bd0  ; GetTraitF(red)  (無ければ fldz=0)
005924DB  push 0xfcd / 005924FF push 0xfce / 00592523 push 0xfa7   ; 同型で green/blue/alpha
00592541  push 0xfa7 ; call 0x588bd0  ; alpha（後段で RGB との比演算に使う）
```

同関数が読む状態系 trait は `clips`(`0xFC8`→`[esi+0x2c]|=0x200`)、`ishtml`(`0xFD8`)、`visible`(`0xFA1`)、`pagenum`(`0xFD7`)/`pagecount`(`0xFEF`) のみで、いずれも RGB/alpha に乗算・加算しない。`mouseover`(`0xFDD`) は `FUN_00592390` に現れない（後述 (e)）。→ ラベル色は element 自身の `red`/`green`/`blue`/`alpha` trait のみで決まる。状態の入力は無い。

**(c) 既定色の重大訂正: `<text>` の既定は白ではなく `RGB(117,59,33)`（命令で確認）**

`<text>`（typecode `0x387`）の生成連鎖は一意:

```
FUN_00590330 (0x590369) → FUN_005902A0 (0x5902EB) → FUN_0058FEC0 (0x58FEFF) → FUN_0058FD90  ; TileText ctor
```

各関数の呼び出し元はそれぞれ 1 件のみ（`v664_probe20.py`）。`FUN_00590330` は生成直後に **vtable+4 を呼ぶ**（`v664_probe22.py` 呼び出し元、`v664_p18out.txt`）:

```
00590377  mov edx, dword ptr [esi]     ; esi = 生成した要素
00590379  mov eax, dword ptr [edx + 4] ; slot +4
0059037C  push 0 / 0059037E push 0 / 00590380 push ebp
00590381  mov ecx, esi
00590383  call eax                     ; ← 既定値設定
```

`TileText` の vtable は `0xA6AEC4`（RTTI 実測 `.?AVTileText@@`、`v664_probe15.py`）。slot+4 = `FUN_00592250`（`0x592250`）。この本体（`v664_p9out.txt`）:

```
00592269  push 0xa36430 (" "); push 0xfde(string); call 0x58ced0  ; SetString(" ")
0059227A  fld [0xa6b1a0]=117 ; push 0xfcc ; call 0x58ceb0         ; red   = 117
00592290  fld [0xa6b19c]=59  ; push 0xfcd ; call 0x58ceb0         ; green = 59
005922A6  fld [0xa6b198]=33  ; push 0xfce ; call 0x58ceb0         ; blue  = 33
005922BC  fld [0xa40098]=255 ; push 0xfa7 ; call 0x58ceb0         ; alpha = 255
```

→ **生成された全 TileText は `RGB(117,59,33)`/alpha 255 を持つ**（XML に色指定が無いものはこの値のまま）。

補強: port は原作の文字色を実測して `RGB(117,59,33)` としている（`app/src/main/cpp/ui/title_screen.h:206,332` `COLOR_MENU_TEXT = (0.459,0.231,0.129)`、`:315`「button_floating.xml で宣言」）。`docs/RE_EXE_REPORT.md:2174`「全画面共通のテキスト色は `rgb(117,59,33)`」。

**節1(c) の `FUN_00581CC0` は誤同定**。同関数は `'Cursor'` タイル（`Menus\Misc\cursor.dds`、`v664_p6out.txt` 0x581F91/0x581FE7）を作るカーソル初期化で、テキストではない。節1(c) の「text tile ctor = FUN_00581CC0 → 既定 255」は根拠不成立。

**(d) 状態系 trait の実体（命令＋データで確認）**

- `mouseover`(`0xFDD`) の使用関数はメニュー固有群のみ（`v664_probe8.py`: `FUN_0057D730`/`FUN_0057F9F0`/`FUN_00580BA0`/`FUN_005821F0`/`0x5821F0` …）。汎用タイル layout `FUN_00592390` には現れない。
- `disablefade`(`0xFA9`) は `FUN_0057EA20` のみ。同関数はフェード中に `visible`(`0xFA1`) と `alpha`(`0xFA7`) を操作し、RGB は触らない（`v664_probe8.py`）。
- `race_sex_menu.xml`（`/mnt/d/re/race_sex_menu.xml`）: ラベルの `<text>`（L464-471 toggle label / L490-507 toggle value / L615-622 slider label）は `<string>`/`<font>`/`<x>`/`<y>`/`<depth>`/`<clips>` のみで色 trait なし。無効=`user13`（L437）は子 `image` の `<alpha>`（L484-488 / L522-526、`128 + onlyif(user13)` = 有効128/無効0）を、選択=`_mouseover_any`（L438-444）は marker `image` の `<alpha>`（L531-534）を変えるだけ。**テキスト RGB は不変**。
- メニュー全体は `RaceSexMenu` root `<alpha> 0 </alpha>`＋`<explorefade> 0.25 </explorefade>`（L9-10）でフェードインする。これは alpha による減光で、RGB の書き換えではない。

**(e) alpha は有効色の計算に入るが、状態の入力は無い（命令で確認）**

`FUN_00592390` の後段（`0x592523`-`0x592617`）は D=255.0（`[0xa3ddd8]` 実測 f64=255.0）と alpha を係数に RGB を再構成する（`fdiv` 連鎖）。alpha=255 では恒等（0x5925E0 付近の出力は入力 RGB のまま）。**状態値はこの計算の入力に一切ならない**。

**(f) GameSetting / INI に汎用メニュー文字色は無い（データで確認）**

EXE 内の色名文字列を全走査（`v664_probe` 経由）: メニュー汎用の `iTextColor*` 等は存在しない。あるのは `rDebugTextColor:Menu`（INI 登録、ファイルオフセット 6715972、既定 `0xFFFBE9FF` = デバッグテキスト専用、`tmp/re/v209_rdebugtextcolor.md`）。メニュー文字色は element trait（無指定時は (c) の既定 (117,59,33)）で決まる。

### 判定

- **状態（通常/選択/無効）でラベル RGB は変わらない**: 確定（命令＋データで確認）。RGB を書くのは生成時 ctor のみ（fact (a)）、layout は element 自身の trait からのみ色を取る（fact (b)）、状態は XML でも engine でも `alpha` を動かす（fact (d)）。
- **状態で変わるのは alpha**: 確定（命令＋データで確認）。`user13`/`_mouseover_any` → 子 image `<alpha>`（データ）、`disablefade` → フェードの `alpha`（命令）。
- **`<text>` の既定色 = `RGB(117,59,33)` / alpha 255（不透明の茶）**: 確定（命令で確認）。節1(c) の「既定 = 白 (255,255,255)」は**反証**（誤同定 `FUN_00581CC0`=カーソル）。
- **状態 → 色の対応表**: RGB 側は「全状態で同一 = 既定 (117,59,33)（または XML 指定値）」。alpha 側のみ状態依存（下記）。→ 「状態で色が変わるか」= **RGB は変わらない／alpha は変わる**。

| 状態 | 変化する trait | 変化量（race_sex_menu 実データ） | RGB への影響 |
|---|---|---|---|
| 通常（有効・非選択） | — | — | 既定/指定 RGB のまま |
| 無効（`user13=false`） | 子 image の `alpha` | 128→0（L484-488/L522-526） | 無し |
| 選択（`_mouseover_any`） | marker image の `alpha` | 0→255（L531-534） | 無し |
| メニュー開直後（フェード中） | menu root `alpha` | 0→1（L9, explorefade 0.25） | ブレンドで実効減光（RGB 値は不変） |

### 陰性対照

- **同一 `<text>` の有効/無効**: ラベル要素（L464/L490/L615）は色 trait を持たず、無効化は兄弟 `image` の alpha のみを変える。→ 状態でラベル RGB は同一。判定: PASS（データで確認）。命令側も `FUN_00592390` に `user13` 分岐が無い（fact (b)）。
- **色を明示したメニューとの比較（明示＝既定を上書きする）**:

| メニュー / 要素 | 宣言色 | 既定 (117,59,33) との差 | 出所 |
|---|---|---|---|
| RaceSexMenu の各 `<text>` | 無指定 | 0（既定を使用） | `race_sex_menu.xml` L464/L490/L615 |
| LoadingMenu `load_loading` | `<red>117</red><green>59</green><blue>33</blue>` | **0（同値）** | `loading_menu.xml` L159-161 |
| ContainerMenu カテゴリ見出し | `<red>51</red><green>79</green><blue>142</blue>` | (66,20,109) | `container_menu.xml` L693-695 |

  → 明示があれば既定を上書きする。LoadingMenu は既定と同値のため「明示色と既定色の差は 0」。判定: PASS（データで確認）。
- **パネル背景色とラベル実効色のコントラスト**（WCAG 比。背景 `(62,62,73)` は実機 `docs/evidence/210` の実測中央値）:

| ラベル色 | 相対輝度 | 背景 `(62,62,73)` 比 |
|---|---:|---:|
| 原作既定 `(117,59,33)` | 0.0702 | **1.21:1** |
| port `kLabelColor=(0.72,0.64,0.49)`=`(184,163,125)` | 0.3787 | 4.31:1 |
| 節1 の想定・白 `(255,255,255)` | 1.0000 | 10.55:1 |
| 実機中央値 `(65,65,65)` | 0.0529 | 1.03:1 |
| 背景 `(62,62,73)` | 0.0495 | 1.00:1 |

  → 原作既定の茶 `(117,59,33)` は暗背景に対し CR≈1.2 で、原色でも低コントラスト。実機 median 65 はこれと同水準（ただし median は背景画素に支配され得る）。port の parchment は原作既定より明るい独自値。判定: PASS（算出）。

### 未確定

- **`FUN_00592250` が「生成直後の既定」であることは確認した**（`FUN_00590330` の vtable+4 呼び出し＋生成連鎖の一意性）。ただし XML パーサ `FUN_0058DBD0` の返すノード木が全 `<text>`（ネスト・テンプレート展開後）を `FUN_00590330` の走査に載せることの全数トレースは未完（標本ではなく原理の確認に留まる）。
- TileText vtable+0x2C = `0x5905F0` も RGB/alpha=255 を設定する（fact (a) 表）。生成経路（+0x04）とは別の白設定メソッドで、呼び出し元は静的検索で 0 件。用途（サブクラス／特定メニュー／リセット）は**未確定**。
- alpha → RGB の厳密式（premultiply `R·α/255` か unpremultiply `R·255/α` か）は未確定（`0x592523`-`0x592617` の x87 スタックを静的追跡で確定できず。`v664_probe25.py` の模擬は不一致）。ただし **alpha=255 では恒等**なので本追補の結論（既定色・コントラスト）には影響しない。
- 実機で原作 chargen ラベルが `(117,59,33)` として描かれることの画素直接確認は**未実施**（実機/エミュレータ未使用）。
- `docs/evidence/210` の median 65 が「ラベルが暗い」ことを示すかは、crop 内の背景画素比率に依存する（median は背景に支配され得る）。この測定の妥当性は本追補の範囲外。
- fact (a) の走査は `SetTraitF` 直前に push された **即値/即値ロード** の色 id（`0xFCC/0xFCD/0xFCE`）を対象とする。trait id・値を完全に実行時計算する色書込み（例: テーブル経由）は静的に捕捉できない（該当サイトは今回未検出）。

---

## 追補2: 背景の出所とグリフ直下コントラスト／`<text>` 網羅と alpha 向き

追補の「既定色 `(117,59,33)` 対 背景 `(62,62,73)` = 1.21:1」は、背景の出所を確かめずに port の暗背景を原作背景と同一視した値だった。本節で背景の出所を確定し、グリフ直下の実値を測り、`<text>` の全数経路と alpha の向きを潰す。probe: `D:\re\v664_probe26..36.py` / `v664_p26..36out.txt`。

### 事実

**(a) 背景 `(62,62,73)` の出所 ＝ 原作はテクスチャ、実機値は port の solid（データ＋算出で確認）**

原作の chargen パネル背景は**テクスチャ**で、単色でも XML 色 trait でもない:

- `race_sex_menu.xml` L19-35 の `race_background`（`<id>&generic;`）が `<include src="generic_background.xml"/>` を取り込む。
- `menus\prefabs\generic_background.xml` は `Oblivion - Misc.bsa` の `offset=5955939 size=4828 compressed=0`（`tmp/bsa_oracle/orig_Oblivion___Misc_bsa.txt:54`、抽出は `tmp/opencode/generic_background.xml`）。9-slice で、内側を埋める tile は:

```
<image name="Background_Center">
  <filename>Menus\GenericBackground\center_background.dds</filename>
  <zoom> -1 </zoom>
  <depth> 2 </depth>
</image>
```

- この `<image>` に `<red>/<green>/<blue>/<alpha>` は無い → 既定（白 tint）。→ 背景色は**絵柄自身の画素**で決まる。TileImage の既定値メソッド（vtable+4 = `FUN_00590F80`）は rgb/α を `[0xA40098]`=255.0 に設定する（`v664_p36out.txt`）。
- `center_background.dds`（`tmp/extracted_menus_full/menus/genericbackground__center_background.png`、1024x1024、RGBA、alpha 全 255）の実画素: 中心モード `(247,231,206)`、四隅 `(178,146,107)` 前後の**淡い羊皮紙色**（RE_UI_TEXTURE_REPORT.md:158 の平均輝度 213.0 と整合）。`docs/RE_EXE_REPORT.md:2183` も generic_background が `Menus\GenericBackground\{edge_corners, edge_horizontal, edge_vertical, center_background}.dds` の 4 枚構成と記載し整合。

実機 `(62,62,73)`（`docs/evidence/210`）は port のスクリーンショット側:

- `label-region-compare.png`（680x160）を復号して集計（本 probe）。支配色は `(61,61,73)` で左 28240/43776 = 64.5 %、右 28112/43776 = 64.2 %。勾配の無い**単一色**。
- → `(62,62,73)` は** solid 塗り**であって、原作 `center_background.dds`（羊皮紙）の平均でも特定画素でもない。
- port で `center_background` を使うのは options 系 UI のみ（`audio_options_ui.cpp:151` / `controls_options_ui.cpp:258` / `gameplay_options_ui.cpp:146` の `genericbackground__center_background.png`）。chargen の `race_sex_panel.cpp` には `drawGenericBackground` 参照が 0 件。`RaceSexPanel` は `UIPanel::initialize()` の既定背景 `(0.1f,0.1f,0.12f,0.9f)`（`ui_panel.cpp:28`、`RaceSexPanel` は `initialize()` を上書きしない）を `renderBackground()`（`ui_component.cpp:202`）で描く。
- 色相の傍証: `(62,62,73)` のチャンネル比 `62:62:73` = `0.833:0.849` は `(0.1,0.1,0.12)` の比 `0.100:0.100:0.120` = `0.833:1.000` とほぼ一致する（R:G:B が同系）。絶対値だけが約 2.4 倍（`62/25.5`、`73/30.6`）で、[0,1] の 8bit 変換 `0.1*255=25.5` とは合わない。

**(b) グリフ直下のコントラスト ＝ median(65) は「背景画素」、原作は 7.2:1（PNG 復号＋算出で確認）**

`label-region-compare.png` の色分析（純 python で PNG を復号）:

| 区分 | 色（代表） | 輝度 | 画素比(左) | 内容 |
|---|---|---|---|---|
| 背景モード | `(61,61,73)` | 61.9 | 64.5 % | 単一色の背景 |
| 暗帯 | `(32,34,44)`/`(33,36,45)` | 34.5 | 21.1 % | crop 外縁（パネル外/影） |
| グリフ | `(71,71,82)`..`(83,83,94)` | 72..83.8 | 数 % | 文字ストローク（背景より明るい） |

- → **median(65) は背景モード（輝度 61.9）に支配される**。グリフ画素は少数派で、しかも背景より約 20 明るいだけ。median は「文字が描かれた画素」ではなく「文字位置の背景（＋暗帯）」の値。

グリフ直下（文字色 × その背後の実色）の WCAG コントラスト:

| 系 | 文字色 (L) | 背景 (L) | コントラスト |
|---|---|---|---|
| 原作 | `(117,59,33)` (0.0702) | `center_background` 中心 `(247,231,206)` (0.814) | **7.19:1** |
| 実機 port | グリフ `(83,83,94)` (0.0884) | `(61,61,73)` (0.0481) | **1.41:1** |

- → 追補の **1.21:1 は誤り**。原作ラベルは**明るい羊皮紙の上に暗い茶**で 7.2:1（良好）。1.21:1 は port の暗背景に原作色を載せた仮想値だった。

**(c) `<text>` 全件の ctor 経路 ＝ 7/7 が `text`→0x387→TileText の唯一経路（命令＋データで確認）**

タグ名→型コード表（`FUN_0058A1C0` 内、`push code; push name; mov ecx,esi; call FUN_0058A0A0`、`v664_p34out.txt`）:

| tag | code | tag | code |
|---|---|---|---|
| `rect` | `0x385` | `3d` / `nif` | `0x388` |
| `image` | `0x386` | `window` | `0x38b` |
| **`text`** | **`0x387`** | `template` | `0x3e7` |

名前解決は同一のグローバル記号表: 登録 `FUN_0058A0A0(name, code)`（bucket `0xb3b0b0`/`0xb3b0b4`、先頭文字で振り分け）と参照 `FUN_00588EF0(name)`（同じ bucket を `__mbsicmp` で照合し `[edi]` を返す）が同一表を使う（`v664_p35out.txt`）。→ パーサはこの表でタグ名→code を引く。

型コード→クラスのファクトリ `FUN_005902A0`（`v664_p26out.txt`）: `eax=code-0x385; if(eax>6) return 0; jmp jump[0x590314+eax*4]`。jump table（`v664_p27out.txt`）:

| code | 生成先 |
|---|---|
| `0x387` | `FUN_0058FEC0` → `FUN_0058FD90`（TileText ctor、`[esi]=0xA6AEC4`） |
| `0x385` | `FUN_00590070`（rect 系） |
| `0x386` | `FUN_00590000`（TileImage） |
| `0x388` | `0x58FF50`（Tile3D） |

- `FUN_005902A0` の呼出元は **`FUN_00590330` の 1 件のみ**。`FUN_0058FEC0` の呼出元も **`FUN_005902A0` の 1 件のみ**（`v664_p27out.txt`）。
- `race_sex_menu.xml` の `<text>` は **7 件**（L48 `race_name` / L339 `button_label` / L347 `button_text` / L464 `toggle_label` / L490 `toggle_value` / L615 `slider_label` / L686 `race_template_text`）。全件タグ `text` → code `0x387` → **TileText の唯一経路**。
- 生成直後に `FUN_00590330` が vtable+4 を呼ぶ（0x590377 `mov eax,[edx+4]; call eax`）→ TileText slot+4 = `FUN_00592250`（既定 `(117,59,33)`/α255）。**全 7 件に通る**。
- `TileRect` vt+0x04 = `FUN_00591D40` が担うのは code `0x385`（`rect`）のみ。`<text>` は `0x387` なので `FUN_00591D40` には到達しない。

**(d) alpha の厳密値と向き ＝ 無効時 128 で止まる（XML＋意味論で確認）**

トグル矢印の `<alpha>`（`race_sex_menu.xml` L484-488 / L522-526）= `copy 128 → onlyif(user13) → add 128`。演算子 id（`FUN_0058A1C0` 登録、`v664_p34out.txt`）: `copy`=`0x7D1` / `add`=`0x7D2` / `onlyif`=`0x7E5` / `onlyifnot`=`0x7E6`。

`onlyif` の意味論（port interpreter、RE 由来、`menu_xml_interpreter.cpp:254-258`）: 偽の `<onlyif>` は**累算器を 0 にする**（次の要素ではなく）。`<add>` は無条件。

- 有効（`user13=true`）= `128 + 128` = **256**（描画で 255 に clamp）。
- 無効（`user13=false`）= `0 + 128` = **128**。
- → 無効時 alpha は **128 で止まる（0 まで落ちない）**。向きは有効→無効で **255 → 128**。「0 から 128」「128 から 0」のどちらでもない。
- 選択マーカ alpha（L531-534）= `copy 255; mul(_mouseover_any)` → 非選択 0 / 選択 255（0↔255）。

**(e) `vt+0x2C = 0x5905F0` ＝ 隣の Tile3D vtable の slot+0x04（命令で確認）**

TileText vtable `0xA6AEC4` は **7 slot（+0x00..+0x18）**で終わり、直後 +0x1C はクラス名文字列 `"TEXT"`（`0xA6AEE0`、slot+0x10 の getter `FUN_0058FE40` が返す）（`v664_p26out.txt`）。

- `0x5905F0` は `0xA6AEC4+0x2C = 0xA6AEF0` ＝ **隣の vtable `0xA6AEEC`（RTTI `.?AVTile3D@@`）の slot+0x04**。`0x5905F0` を格納する dword は `0xA6AEF0` の 1 箇所のみ（`v664_p26out.txt` 末尾）。
- → 「vt+0x2C」は vtable の外（隣の vtable）を読んだ誤り。Tile3D（code `0x388`）の既定値メソッドであって、TileText のメソッドではない。`<text>`（`0x387`）が `0x5905F0` を通る経路は存在しない。TileText の既定値は vtable+4 の `FUN_00592250` で確定。

### 判定

- 背景の出所: 原作 = **テクスチャ `Menus\GenericBackground\center_background.dds`**（9-slice 内側、白 tint、中心 `(247,231,206)`）。実機 `(62,62,73)` = port の **solid**（原作テクスチャではない）。確定（データ＋ソースで確認）。port の合成実式のみ未確定。
- グリフ直下コントラスト: 原作 `(117,59,33)` on 羊皮紙 = **7.19:1**、実機 port = **1.41:1**。median(65) = **背景画素**。確定（PNG 復号＋算出）。追補の 1.21:1 は背景取り違えのため**訂正**。
- `<text>` 網羅: **7/7** が `text`→`0x387`→TileText の唯一経路、既定 `(117,59,33)`。TileRect / `0x5905F0` は通らない。確定（命令＋データで確認）。
- alpha: 無効時 **128**（0 でない）、有効 255。確定（XML＋意味論で確認）。

### 陰性対照

- **明示色メニューが既定を上書きする**: ContainerMenu カテゴリ見出しは `<red>51</red><green>79</green><blue>142</blue>`（追補の引用、`container_menu.xml` L693-695）。タグは同じ `text`→`0x387`→TileText（既定 117,59,33 を先に設定）で、XML の SetTraitF が後から上書きする。→ ctor は変わらず、値だけ置換。判定: PASS（データ＋命令で確認）。
- **色 trait 省略 vs 明示で ctor が変わるか**: 変わらない（同一タグ名→同一 code→同一 ctor。変わるのは trait 値のみ）。判定: PASS（命令で確認）。
- **`text` と `rect` の取り違えなし**: 名前表は `text`=`0x387` / `rect`=`0x385` を別 code に割当て、ファクトリも別経路（TileText / rect 系）。`<text>` に TileRect 既定（`FUN_00591D40`。rgb=255,α=0）が入る余地は無い。判定: PASS（データ＋命令で確認）。

### 未確定

- **port が `(62,62,73)` を出す合成実式**。`UIPanel` 既定 `(0.1,0.1,0.12,0.9)` を背景 `(0.05,0.05,0.06)`（`renderer.cpp:5427` フォールバック clear）に重ねても `(24,24,29)` にしかならず、`(62,62,73)` にならない。device 上の描画 trace は未実施。
- **原作ラベルが実機で `(117,59,33)` として描かれる画素直接確認**は未実施（実機/エミュレータ未使用）。本節のコントラストは「XML 既定色 × テクスチャ画素」の算出値。
- **`onlyif`（id `0x7E5`）の EXE 演算子実装の直接逆アセンブルは未完**。本節の意味論は「名前表で onlyif=0x7E5 を確認」＋「port interpreter の RE 記述（累算器ゲート）とゲームの『無効矢印は半透明』挙動」による。演算子本体の静的トレースは別途。
- `label-region-compare.png` の crop は 680x160（左右＋中央赤帯）で、device.md の計測矩形 `x=340..420, y=200..240` とは寸法が一致しない。median の絶対値は crop 依存。本節は「median が背景支配」という**切り分け**を示すもので、絶対値の一致は主張しない。

---

## 来歴

- 2026-12-02 起票。#217。骨子作成。
- 2026-12-02 probe1–6（`D:\re\v664_probe*.py` / `*_out.txt`）。色系 trait（`red`=`0xFCC`/`green`=`0xFCD`/`blue`=`0xFCE`/`alpha`=`0xFA7`）と text 既定色（`FUN_00581CC0`→`0xA40098`=255.0f）を同定。port の変換規則（`min(sw/1280, sh/960)`、letterbox、float、共通）を確認。0.439 は未確定。
- 2026-12-03 追補節を追加。状態別色上書きを描画命令側で確認/反証（probe7–25、`D:\re\v664_probe*.py`）。RGB は状態で変わらず alpha のみ状態依存、かつ `<text>` 既定色は白でなく `RGB(117,59,33)`（TileText vt+0x04 = `FUN_00592250`、生成 `FUN_00590330` が呼ぶ）と確定。節1(c) の `FUN_00581CC0` は誤同定（カーソル）。
- 2026-12-03 追補2 を追加（probe26–36、`D:\re\v664_probe2[6-9].py` / `v664_probe3[0-6].py`）。背景の出所（原作 = `Menus\GenericBackground\center_background.dds`、実機 `(62,62,73)` は port の solid／PNG 復号）、グリフ直下コントラスト（原作 7.19:1、port 1.41:1、median は背景支配）、`<text>` 全 7 件の唯一経路（`text`→`0x387`→TileText、名前表と factory jump table）、alpha 無効時 128、`0x5905F0` = 隣の Tile3D vtable slot+0x04 を確定。追補の 1.21:1 を訂正。
