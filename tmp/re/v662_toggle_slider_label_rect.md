id: v662
title: v662 裁定書 — chargen toggle/slider のラベル文字とラベル矩形（#217 A / R1）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。
status: confirmed
kind: 裁定
targets: 0xFB0, 0xBBA, 0x158, 0xFD1, 0x58CED0, 0xFAD, 0x128, 0x57677D, 0x58A0A0, 0xA6A48C, 0xB12E1C, 0xB12E2C
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-02
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `D:\\re\\race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe`、CRLF、705 行 — 正典一致 `[XML]`）と `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、image base `0x400000`）。"}
  - {target: 0xFB0, status: hypothesis, text: "- **ラベル文字列は EXE 側**。EXE が `SetString(tile, 0xFB0=user2, label)` で書き、XML の `<text>` は `<copy src=\"parent()\" trait=\"user2\"/>` で参照するだけ。XML にラベル実文字列（\"Style\"/\"Eyes\"/…）は無い `[確定(命令)+XML]`。"}
  - {target: 0xFD1, status: hypothesis, text: "- **整列 trait = `<justify>` → trait id `0xFD1`**、値域 `{left=1, center=2, right=4}`、既定 `0`（ラベルは `<justify>` 無指定）`[確定(命令)]`。"}
  - {target: 0xFB0, status: hypothesis, text: "**(b) EXE が user2(0xFB0) に書く。** 行 builder が `SetString(tile, 0xFB0, label)` を呼ぶ:"}
  - {target: 005c4630, status: hypothesis, text: "| toggle `FUN_005c4630` | `0x5C4720 push ebp; 0x5C4721 push 0xFB0; 0x5C4728 call 0x58CED0` |"}
  - {target: 005c93f0, status: hypothesis, text: "| slider `FUN_005c93f0` | `0x5C94ED push ecx; 0x5C94EE push 0xFB0; 0x5C94F5 call 0x58CED0` |"}
  - {target: 005c4480, status: hypothesis, text: "| button `FUN_005c4480` | `0x5C4586 push 0xFB0; 0x5C458B call 0x58CED0` |"}
  - {target: 005ca010, status: hypothesis, text: "- label 引数は builder 呼出元（chargen builder `FUN_005ca010`）が渡す **GameSetting の表示値**（例 \"Eyes\" = `sEyes` `0xB38F90`、`tmp/re/v635` §4.2 / `v610` §2.2）。→ **文字列の実体は EXE の GameSetting**。"}
  - {target: 0xBBA, status: hypothesis, text: "- 参考: `Tile::name`（trait `0xBBA`、`this+8`、`SetName 0x58A020`）は tile の editor id で、ラベル `<text>` が読む `user2`(0xFB0) とは別系統（`docs/chargen_ui_spec.md:103`）。"}
  - {target: 0058a1c0, status: hypothesis, text: "trait 名レジストリ `FUN_0058a1c0`（`0x58A1C0`）は `push <id>; push <name>; mov ecx,esi; call 0x58A0A0` の形で tag→id を登録する:"}
  - {target: 0xA6A48C, status: hypothesis, text: "- **`justify`（`0xA6A48C`）→ id `0xFD1`**: `0x58AB4F push 0xFD1; 0x58AB54 push 0xA6A48C; 0x58AB5B call 0x58A0A0`。"}
  - {target: 0xFD4, status: hypothesis, text: "- 同レジストリの近傍: `wrapwidth`→`0xFD4`（`0x58AE7F`）、`wraplines`→`0xFD6`（`0x58AE6E`）、`font`→`0xFD3`（`0x58AAFA`）、`string`→`0xFDE`（`0x58AC4E`）、`id`→`0xFA8`（`0x58AB2D`）、`height`→`0xFCA`（`0x58AB1C`）、`listindex`→`0xFAA`（`0x58AB82`）。"}
  - {target: 0x58A1EB, status: hypothesis, text: "| `&left;` | **1** | `0x58A1EB push 1; 0x58A1ED push 0xA6AAC8` |"}
  - {target: 0x58A1F9, status: hypothesis, text: "| `&center;` | **2** | `0x58A1F9 push 2; 0x58A1FB push 0xA6AABC` |"}
  - {target: 0x58A207, status: hypothesis, text: "| `&right;` | **4** | `0x58A207 push 4; 0x58A209 push 0xA6AAB4` |"}
  - {target: 0x58A1DD, status: hypothesis, text: "| `&true;` / `&false;` | 2 / 1 | `0x58A1DD` / `0x58A1CF` |"}
  - {target: 0xFB0, status: hypothesis, text: "| ラベル文字列は XML `<text>` 由来か EXE 由来か | **EXE 由来**。EXE が `SetString(tile, 0xFB0=user2, label)` で書き、XML `<text>` は `<copy src=\"parent()\" trait=\"user2\"/>` で参照するだけ | [確定(命令)+XML] |"}
  - {target: 0xB38F90, status: hypothesis, text: "| ラベル文字列の id と配置元 | 文字列 = EXE の GameSetting 表示値（例 `sEyes=0xB38F90`）。配置 = XML `<text>`（行 rect の子、offset (0,0)、font 3） | [確定(命令)+XML] |"}
  - {target: 0xFD1, status: hypothesis, text: "| 整列 trait の id・値域・既定 | id **`0xFD1`**、値域 **{left=1, center=2, right=4}**、既定 **0**（ラベルは無指定） | [確定(命令)] |"}
  - {target: 0xBBA, status: hypothesis, text: "- **U-3**: `docs/chargen_ui_spec.md:103` の「label は `Tile::name`（`0xBBA`）」と、XML/EXE の `user2`(`0xFB0`) の関係。両者は別用途（`name` = editor id、`user2` = 表示文字列）と推定されるが、spec の記述との整合は未確認。"}
  - {target: 0xA6AAAC, status: hypothesis, text: "- **U-4**: `&scale;`（値 -1、`0xA6AAAC`）の用途と、ラベル矩形の scale への関与。port 側の `layoutScale()`（`docs/chargen_ui_spec.md:378`）との対応は未確認。"}
  - {target: 0xA6A48C, status: hypothesis, text: "- データ/文字列: `0xA6A48C`(\"justify\")→`0xFD1`, `0xA6A4B0`(\"font\")→`0xFD3`, `0xA6A2CC`(\"wrapwidth\")→`0xFD4`, `0xA6A3D8`(\"string\")→`0xFDE`, `0xA6AAC8`(\"&left;\")=1, `0xA6AABC`(\"&center;\")=2, `0xA6AAB4`(\"&right;\")=4。"}
  - {target: 0x3928, status: hypothesis, text: "- 補足: `D:\\re\\fnt\\*.fnt` は 5 個とも **0 byte**（プレースホルダ）。フォント実体は `C:\\Users\\hiroki.kogarumai\\Oblivion_Android\\tmp\\oblivion_fonts\\*.fnt`（各 **14632 B = 0x3928**、v368 と一致）を使用。"}
  - {target: 0xFAD, status: hypothesis, text: "- x / y の trait id は **`x = 0xFAD`**（登録 `0x58AFA0`）/ **`y = 0xFAC`**（登録 `0x58AFB1`）。読み出しは `FUN_00588BD0(this,key)`（float getter）。"}
  - {target: 0x588C54, status: hypothesis, text: "- `0x588C54 push 0xFAD; call 0x588BD0` → 自分の x。"}
  - {target: 0x588C64, status: hypothesis, text: "- `0x588C64 mov esi,[esi+0x10]` → **祖先リンク**。0 なら自分の x を返す（`0x588CDD`）。"}
  - {target: 0x18, status: hypothesis, text: "- 親がある間、`[parent+0x18]`（プロパティ木）を key **`0xFA6`(=locus)** でゲートしつつ親の x を **加算**（`0x588CCB fadd [esp+8]`）→ 次の祖先へ（`0x588CD3 mov esi,[esi+0x10]`）。y 版も同型（`0x588D6B fadd [esp+8]`、key `0xFAC`）。"}
  - {target: 0x10, status: hypothesis, text: "- → **子 tile の x/y は局所（親相対）で保持され、絶対座標は `[obj+0x10]` の祖先連鎖を合算して得る**（offset 伝播）。"}
  - {target: 00593370, status: hypothesis, text: "- 呼出例 `FUN_00593370`（layout）: `0x593436 mov ecx,edi; 0x59343C call 0x588C50`（edi = tile。直前 `0x5933FD`/`0x59341A` が edi の `0xFCB`=width / `0xFCA`=height を読む）→ **`this` は tile**。"}
  - {target: 0x5C4000, status: hypothesis, text: "- 座標は builder が書かない: builder 領域 `[0x5C4000,0x5CA000)` に `push 0xFAD`(x)/`0xFCA`(height)/`0xFCB`(width) は **0 件**。座標は XML template のみが与える。"}
  - {target: 0x576745, status: hypothesis, text: "- `0x576745 mov eax,[esp+0x88]`（justify 値）、`0x57669F xor ebx,ebx`〜`0x576751 mov [esp+0x74],ebx`（既定 offset = ebx = **0**）。"}
  - {target: 0x57674E, status: hypothesis, text: "- `0x57674E cmp eax,4` → 等なら `0x576757 mov ecx,[esp+0x5c]; neg ecx; mov [esp+0x74],ecx`（**right = −幅**）。"}
  - {target: 0x576763, status: hypothesis, text: "- `0x576763 cmp eax,2` → 等なら `call 0x573D20`（幅測定）→ `sar 1; neg` → `mov [esp+0x74],eax`（**center = −幅/2**）。"}
  - {target: 0x57677D, status: hypothesis, text: "- それ以外（**0, 1, 3, 5, …**）は **`0x57677D` へフォールスルーで offset = 0**。"}
  - {target: 0x57677D, status: hypothesis, text: "- → **justify 0 = offset 0 = 左寄せ**（= 1 と同じ）。**分岐先は `0x57677D`**（0x576783 `fild [esp+0x74]`）。"}
  - {target: 0x59243A, status: hypothesis, text: "- `0x59243A push 0xFD3; call 0x588BD0`（font 値, float）→ `0x59246D fsub qword [0xA2F928]`（**= double 1.0**、実測 bytes `00 00 00 00 00 00 F0 3F`）→ `0x592473 call 0x9828C0`（cvttsd2si）→ `edi` → `0x59247A call 0x576A30`（font table）→ **`0x59247F mov ebp,[eax+edi*4]`**。"}
  - {target: 00576420, status: hypothesis, text: "- **5 フォント配置**（`FUN_00576420`、`[capstone]`）: `[esi+0]=[0xB12E1C]=sFontFile_1`（id=1 push `0x576468`）、`[esi+4]=[0xB12E24]=sFontFile_2`（id=2）、`[esi+8]=[0xB12E2C]=sFontFile_3`（id=3, `0x5764D8`）、`[esi+0xC]=[0xB12E34]=sFontFile_4`（id=4）、`[esi+0x10]=[0xB12E3C]=sFontFile_5`（各 FontEntry ctor `0x5757A0`）。"}
  - {target: 0xB12E1C, status: hypothesis, text: "| `0xB12E1C` | sFontFile_1 | `Data\\Fonts\\Kingthings_Regular.fnt` |"}
  - {target: 0xB12E24, status: hypothesis, text: "| `0xB12E24` | sFontFile_2 | `Data\\Fonts\\Kingthings_Shadowed.fnt` |"}
  - {target: 0xB12E2C, status: hypothesis, text: "| `0xB12E2C` | sFontFile_3 | **`Data\\Fonts\\Tahoma_Bold_Small.fnt`** |"}
  - {target: 0xB12E34, status: hypothesis, text: "| `0xB12E34` | sFontFile_4 | `Data\\Fonts\\Daedric_Font.fnt` |"}
  - {target: 0xB12E3C, status: hypothesis, text: "| `0xB12E3C` | sFontFile_5 | `Data\\Fonts\\Handwritten.fnt` |"}
  - {target: 0x000, status: hypothesis, text: "- ヘッダ `+0x000` size float = **22.0**（em サイズ。テクスチャ名 `Tahoma_Bold_Small_0_Lod_A`）。"}
  - {target: 00576670, status: hypothesis, text: "- 縦計算での使用（`FUN_00576670`、`[capstone]`）: `0x576799 fld [edi+0x2C]`（fontObj+0x2C）／`0x57679C mov edx,[edi+0x38]`（glyph バッファ）／**`0x57679F fsub dword [edx]`（− `[glyphbase+0]` = −size(22.0)）**。→ `[font_table+0]`（glyph バッファ +0）= size float が行高計算に参加。"}
  - {target: 0x38, status: hypothesis, text: "- **glyph メトリクスの出所 = `[fontObj+0x38]`**（glyph レコード表の基点）。EXE のアドレシングは `[fontObj+0x38] + code*56 + 0x128`（v368 §2.1 の 3 サイト `0x576CDF`/`0x576961`/`0x575A91` と同一、既存 V-368-1）。"}
  - {target: 0x158, status: hypothesis, text: "- ファイル実測: レコードは file offset **`0x158`(344) から 56 B × 255**（`0x158..0x3920`）。レコード1個 = `<14f>`: `f[0]`=bearing, `f[1]`=?, `f[2]`=0, `f[3..10]`=UV4隅（`u0=f3=f7, v0=f4=f6, u1=f5=f9, v1=f8=f10`）, **`f[11]`=幅px=advance**, `f[12]`=高px, `f[13]`=0。"}
  - {target: 0xA62800, status: hypothesis, text: "- ラベル文字列の出所（`[capstone]`+`[rdata]`）: chargen のラベル文字列テーブルは `.rdata` `0xA62800..0xA64000`（GMST の `sXxx` + 表示値の対）。例: `sCheekbonesshallow`(0xA62CB0)+`Cheekbones shallow/pronounced`(0xA62CC0)、`sComplexion`(0xA62998)+`Complexion`(0xA629A4)、`sHairColor`(0xA638D0)+`Hair Color`(0xA638D8)、`sStyle`(0xA629E8)+`Style`(0xA629F0)、`sEyes`(0xA62984)。"}
  - {target: 0xBBA, status: hypothesis, text: "#### C. 0xBBA vs user2（gap 3）"}
  - {target: 0058A1C0, status: hypothesis, text: "trait 名↔id 表（`FUN_0058A1C0`、`[capstone]`。`push id; push nameptr; mov ecx,esi; call 0x58A0A0` を全走査、**203 件**検出）:"}
  - {target: 0x0BBA, status: hypothesis, text: "| **`name`** | 0x0BBA (3002) | `0x58A90D` | `0xA6A5D0` → `\"name\"` |"}
  - {target: 0x0FB0, status: hypothesis, text: "| **`user2`** | 0x0FB0 (4016) | `0x58ACA3` | `0xA6A3B0` → `\"user2\"` |"}
  - {target: 0x0FAD, status: hypothesis, text: "| `x` | 0x0FAD (4013) | `0x58AFA0` | `\"x\"` |"}
  - {target: 0x0FAC, status: hypothesis, text: "| `y` | 0x0FAC (4012) | `0x58AFB1` | `\"y\"` |"}
  - {target: 0xFB0, status: hypothesis, text: "- `0xFB0` = `0xFAE + 2`（`userN = 0xFAE + N`、既存 s56 と一致）。"}
  - {target: 0xBBA, status: hypothesis, text: "- `name`(0xBBA): `FUN_0058A020`（SetName）が **`this+8`** に文字列を書く（`0x58A047 add ecx,8` → `0x58A053 call 0x4028D0`）。tile の editor id。"}
  - {target: 0xFB0, status: hypothesis, text: "- `user2`(0xFB0): `FUN_0058CED0`（SetString(id, value)）が `FUN_0058B220(id)`（プロパティ木探索）→ `FUN_0058CA50`（文字列書き込み）で別ストレージに書く。"}
  - {target: 005C4630, status: hypothesis, text: "- **builder が書くのは user2 のみ**: toggle `FUN_005C4630` = `0x5C4720 push ebp(label); 0x5C4721 push 0xFB0; 0x5C4728 call 0x58CED0`（SetString(tile, user2, label)）。slider `FUN_005C93F0` = `0x5C94EE push 0xFB0`。button `FUN_005C4480` = `0x5C4586 push 0xFB0`。**`push 0xBBA` は EXE 全域で 1 件（= 登録 site のみ）**、builder 領域 0 件。"}
  - {target: 0xBBA, status: hypothesis, text: "- XML のラベル `<text>` は `<string><copy src=\"parent()\" trait=\"user2\"/></string>`（L465 等）で **user2 を読む**。`name`(0xBBA) 側は `<template name>`/`<rect name>` の属性として XML interpreter が `FUN_0058A020` 経由で設定（name→slot 表 `0x5C3110` の callers 31 が使用）。"}
  - {target: 0x58A020, status: hypothesis, text: "- → `docs/chargen_ui_spec.md:103` の「label は SetName(`0x58A020`) → `Tile::name`(trait `0xBBA`)、`user2` ではない」は**誤り**（実行証跡と矛盾）。"}
  - {target: 00588C50, status: hypothesis, text: "| 兄弟 tile の x/y は相対か絶対か | **相対（親相対）**。XML の子 x/y は `parent()` 参照式、行 rect y=`listindex*93`。EXE は局所値を保持し、絶対座標 getter（`FUN_00588C50`/`FUN_00588CF0`）が `[obj+0x10]` 祖先連鎖を合算。builder は座標を書かない | [確定(XML)+部分確定(命令)] |"}
  - {target: 0x10, status: hypothesis, text: "| addChild 時の offset 伝播 | 子 tile は祖先リンク `[obj+0x10]` を持ち、x/y(`0xFAD`/`0xFAC`) は親原点基準。絶対 = 祖先の和（`0x588CCB`/`0x588D6B fadd`） | [部分確定(命令)] |"}
  - {target: 0x57677D, status: hypothesis, text: "| justify 0 の意味 | **offset 0 = 左寄せ**（1 と同じ）。分岐先 `0x57677D`。0 と 1 の区別なし（4=right のみ negate、2=center のみ −幅/2） | [確定(命令)] |"}
  - {target: 0x38, status: hypothesis, text: "| font3 実寸 | **22.0**（`Tahoma_Bold_Small.fnt` の em size float）。行高計算は `[fontObj+0x38]+0` の size を使用 | [確定(命令)+確定(fnt)] |"}
  - {target: 0x38, status: hypothesis, text: "| font3 の glyph メトリクス出所 | `[fontObj+0x38]`（glyph 表基点）+ `code*56 + 0x128`。ファイルは file offset `0x158 + (ASCII−1)*56`、`f[11]`=advance、`f[12]`=高 | [確定(fnt)+部分確定(命令)] |"}
  - {target: 0xBBA, status: hypothesis, text: "| `0xBBA` の登録名 | **`\"name\"`**（id 3002） | [確定(命令)] |"}
  - {target: 0xFB0, status: hypothesis, text: "| `0xFB0` の登録名 | **`\"user2\"`**（id 4016） | [確定(命令)] |"}
  - {target: 0xBBA, status: hypothesis, text: "| `0xBBA` と `0xFB0` は同じ矩形/文字位置か | **別レイヤー**（name=editor id=this+8、user2=表示文字列=プロパティ木 node）。ラベル `<text>` は user2 を描画 | [確定(命令)+確定(XML)] |"}
  - {target: 0xB12E2C, status: hypothesis, text: "- **font index**: `sFontFile_3` を Daedric（`s76_strings.md`）とすると config global `[0xB12E2C]` の実測 `Data\\Fonts\\Tahoma_Bold_Small.fnt` と矛盾。global 実測が正。"}
  - {target: 0xBBA, status: hypothesis, text: "- **0xBBA vs 0xFB0**: `push 0xBBA`/`push 0xFB0` の即値 site を確認 → 0xBBA の nameptr は `\"name\"`、0xFB0 は `\"user2\"`（別々の文字列）。両者が同一 storage なら登録は 1 つで足りるはず。"}
  - {target: 00588C50, status: hypothesis, text: "- **絶対/相対**: もし x が絶対なら `FUN_00588C50` が祖先連鎖 `[obj+0x10]` を辿る必要がない。getter が祖先を合算すること自体が相対の証拠。"}
  - {target: 0x10, status: hypothesis, text: "- **U-5**: `[obj+0x10]` が厳密に「親 tile」か（struct フィールド名）。`[obj+0x18]` をプロパティ木として読む（`FUN_0058B220`）が、`name` も `this+8` に書かれ（v635）、+8 の型（char* か std::string か）が未確定のためレイアウトの完全確定は未。"}
  - {target: 0x128, status: hypothesis, text: "- **U-7**: glyph レコードの `+0x128`（EXE）と `0x158`（ファイル）の `0x30` 差（v368 V-368-1）。`[fontObj+0x38]` の実ポインタ（buf or buf+0x30）未確認。"}
  - {target: 0xFA6, status: hypothesis, text: "- **U-8**: `locus`(`0xFA6`) ゲートの意味（親の x をどの条件で加算するか）。`FUN_00588C50` の `fcom`/`jnp` ゲートの正確な意味を未 decode。"}
  - {target: 0xA2F928, status: hypothesis, text: "- データ/即値: `0xA2F928`=double 1.0, `0xB12E1C..0xB12E3C`（sFontFile_1..5）, `0xA6A5D0`=\"name\", `0xA6A3B0`=\"user2\", `0xA6A220`=\"x\", `0xA6A21C`=\"y\", `.rdata` `0xA62800..0xA64000`（chargen ラベル文字列表）。"}
  - {target: 0x158, status: hypothesis, text: "- ファイル: `tmp\\oblivion_fonts\\tahoma_bold_small.fnt`（14632 B、records @0x158, stride 56, ASCII−1）。"}
値表: claims.tsv#36226-36300, targets.tsv

# v662 裁定書 — chargen toggle/slider のラベル文字とラベル矩形（#217 A / R1）

- 対象: `D:\re\race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe`、CRLF、705 行 — 正典一致 `[XML]`）と `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、image base `0x400000`）。
- 取得手段: GhidraMCP は 8089/8080 とも ECONNREFUSED（不使用）。EXE 根拠は **capstone 5.0.9** による `.text` 逆アセンブル＋即値走査で取得し `0xXXXXXX [capstone]` と付記。XML は `[XML]`。
- probe: `D:\re\v662_probe.py`〜`v662_8.py`（すべて **EXIT=0**）。`%TEMP%` に成果物なし。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 0. 結論の骨子

- **ラベル文字列は EXE 側**。EXE が `SetString(tile, 0xFB0=user2, label)` で書き、XML の `<text>` は `<copy src="parent()" trait="user2"/>` で参照するだけ。XML にラベル実文字列（"Style"/"Eyes"/…）は無い `[確定(命令)+XML]`。
- **ラベル矩形は XML `<text>`** が与える（行 `<rect>` の子要素、行 rect 相対 offset = **(0, 0)**、font 3）`[確定(XML)]`。
- **行 rect とラベル矩形は別要素**（行 = `<rect>` id 102/103、ラベル = その子 `<text>`）`[確定(XML)]`。
- **整列 trait = `<justify>` → trait id `0xFD1`**、値域 `{left=1, center=2, right=4}`、既定 `0`（ラベルは `<justify>` 無指定）`[確定(命令)]`。

### 1. XML の template（`[XML]`）

`D:\re\race_sex_menu.xml` の `<template>` は 5 個（`v625` と一致）:

| template | id | 行 rect |
|---|---|---|
| `race_template_pane` | 100 | `<rect name="race_pane">` |
| `race_template_button` | 101 | `<rect name="race_template_button_layout">` |
| **`race_template_toggle`** | **102** | `<rect name="race_template_toggle">` |
| **`race_template_slider`** | **103** | `<rect name="race_template_slider">` |
| `race_template_text` | 104 | **無し**（`<text>` が最上位） |

- 行 rect（102/103）: `<height> 93 </height>`、`<x> 0 </x>`、`<y><copy src="me()" trait="listindex"/><mul> 93 </mul></y>`、`<width><copy src="parent()" trait="width"/></width>`。

### 2. ラベル文字列の由来 = EXE 側 `[確定(命令)+XML]`

**(a) XML は実文字列を持たない。** ラベル `<text>` の `<string>` は参照式:

```
<text name="race_template_toggle_label">      (L464)
  <string> <copy src="parent()" trait="user2"/> </string>
  <font> 3 </font>  <x> 0 </x>  <y> 0 </y>  <depth> 2 </depth>  <clips> &true; </clips>
</text>
```
`race_template_slider_label`（L615）・`race_template_button_label`（L339）も同型（`parent() user2`、font 3、x=0、y=0）。XML 全文に `Style`/`Hair Color`/`Eyes`/`Face`/`Hair`/`Age`/`Complexion`/`Gender`/`Red`/… の実文字列は 0 件（`Race` の 4 件は `RaceSexMenu` 等の部分文字列）。

**(b) EXE が user2(0xFB0) に書く。** 行 builder が `SetString(tile, 0xFB0, label)` を呼ぶ:

| builder | 命令 |
|---|---|
| toggle `FUN_005c4630` | `0x5C4720 push ebp; 0x5C4721 push 0xFB0; 0x5C4728 call 0x58CED0` |
| slider `FUN_005c93f0` | `0x5C94ED push ecx; 0x5C94EE push 0xFB0; 0x5C94F5 call 0x58CED0` |
| button `FUN_005c4480` | `0x5C4586 push 0xFB0; 0x5C458B call 0x58CED0` |

- label 引数は builder 呼出元（chargen builder `FUN_005ca010`）が渡す **GameSetting の表示値**（例 "Eyes" = `sEyes` `0xB38F90`、`tmp/re/v635` §4.2 / `v610` §2.2）。→ **文字列の実体は EXE の GameSetting**。
- 参考: `Tile::name`（trait `0xBBA`、`this+8`、`SetName 0x58A020`）は tile の editor id で、ラベル `<text>` が読む `user2`(0xFB0) とは別系統（`docs/chargen_ui_spec.md:103`）。

### 3. text の x/y と行 rect 相対オフセット `[確定(XML)]`

XML の全 `<text>` の実測:

| text（行番号） | string | font | justify | x | y | depth |
|---|---|---|---|---|---|---|
| `race_template_button_label` (L339) | parent user2 | **3** | なし | **0** | **0** | 2 |
| `race_template_toggle_label` (L464) | parent user2 | **3** | なし | **0** | **0** | 2 |
| `race_template_slider_label` (L615) | parent user2 | **3** | なし | **0** | **0** | 3 |
| `race_template_button_text` (L347) | parent user6 | なし | center | parent.width/2 | 25 | 4 |
| `race_template_toggle_value` (L490) | parent user6 | なし | center | parent.width/2 | (parent.height−me.height)/2+5 | 5 |
| `race_template_text` (L686) | me user6 | 1 | なし | 0 | listindex*93+20 | 2 |

- → **toggle/slider のラベル text の行 rect 相対オフセット = (x, y) = (0, 0)**、font 3。ラベル text に `<width>`/`<height>` の指定は無い（テキスト実測）。

### 4. 整列 trait の id・値域・既定 `[確定(命令)]`

trait 名レジストリ `FUN_0058a1c0`（`0x58A1C0`）は `push <id>; push <name>; mov ecx,esi; call 0x58A0A0` の形で tag→id を登録する:

- **`justify`（`0xA6A48C`）→ id `0xFD1`**: `0x58AB4F push 0xFD1; 0x58AB54 push 0xA6A48C; 0x58AB5B call 0x58A0A0`。
- 同レジストリの近傍: `wrapwidth`→`0xFD4`（`0x58AE7F`）、`wraplines`→`0xFD6`（`0x58AE6E`）、`font`→`0xFD3`（`0x58AAFA`）、`string`→`0xFDE`（`0x58AC4E`）、`id`→`0xFA8`（`0x58AB2D`）、`height`→`0xFCA`（`0x58AB1C`）、`listindex`→`0xFAA`（`0x58AB82`）。

`<justify>` の値は XML エンティティ（`&left;` 等）で与えられ、エンティティレジストリ `FUN_0058a1c0` 先頭が数値へ変換する:

| entity | 値 | 命令 |
|---|---|---|
| `&left;` | **1** | `0x58A1EB push 1; 0x58A1ED push 0xA6AAC8` |
| `&center;` | **2** | `0x58A1F9 push 2; 0x58A1FB push 0xA6AABC` |
| `&right;` | **4** | `0x58A207 push 4; 0x58A209 push 0xA6AAB4` |
| `&true;` / `&false;` | 2 / 1 | `0x58A1DD` / `0x58A1CF` |

- → **justify 値域 = {1, 2, 4} = {left, center, right}**。**既定 = 0**（ラベル text は `<justify>` を持たない）。`&center;` を使うのは `race_name`(L52) / `race_template_button_text`(L349) / `race_template_toggle_value`(L492) の 3 箇所のみで、**ラベル text は 0 件** `[確定(XML)]`。

### 5. 行 rect とラベル矩形は別要素 `[確定(XML)]`

- toggle(102): 行 = `<rect name="race_template_toggle">`、ラベル = 子 `<text name="race_template_toggle_label">`。
- slider(103): 行 = `<rect name="race_template_slider">`、ラベル = 子 `<text name="race_template_slider_label">`。
- → ラベル矩形は行 rect の**子要素**であり、座標は行 rect 原点からの相対 (0, 0)。幅/高さはテキスト実測（XML 未指定）。

### 6. ラベル以外の text（値/ボタン本文）

- toggle の値 text（user6）と button の本文 text（user6）は `<justify> &center; </justify>` で中央寄せ、x = parent.width/2、y は値が「(行高−自高)/2+5」・ボタンが 25。ラベル (0,0) とは別座標 `[確定(XML)]`。

---

## 判定

| 問い | 答え | ラベル |
|---|---|---|
| ラベル文字列は XML `<text>` 由来か EXE 由来か | **EXE 由来**。EXE が `SetString(tile, 0xFB0=user2, label)` で書き、XML `<text>` は `<copy src="parent()" trait="user2"/>` で参照するだけ | [確定(命令)+XML] |
| ラベル文字列の id と配置元 | 文字列 = EXE の GameSetting 表示値（例 `sEyes=0xB38F90`）。配置 = XML `<text>`（行 rect の子、offset (0,0)、font 3） | [確定(命令)+XML] |
| text の x/y と行 rect 相対オフセット | **x=0, y=0 → オフセット (0, 0)**、font 3。幅/高さはテキスト実測 | [確定(XML)] |
| 整列 trait の id・値域・既定 | id **`0xFD1`**、値域 **{left=1, center=2, right=4}**、既定 **0**（ラベルは無指定） | [確定(命令)] |
| 行 rect とラベル矩形は同一要素か別要素か | **別要素**（行 `<rect>` id 102/103 の子 `<text>`） | [確定(XML)] |

- port 実装への含意: 行 rect は既存（`docs/chargen_ui_spec.md:371` の item rect）で足りる。**ラベル矩形は行 rect と同一原点 (0,0)・font 3・左寄せ**で、テキスト実測幅/高さを使う。`label` 文字列は `Element::label`（descriptor）を `UIToggle`/`UISlider` のラベル widget に流すだけでよい（EXE の user2 書込に相当）。

---

## 陰性対照

- **A. 行 rect を持たない template（固定座標の text）**: `race_template_text`（id 104、L685-702）。これは `<rect>` を持たず、最上位が `<text name="race_template_text">`（L686）で、座標は `<x>0</x>` / `<y>listindex*93+20</y>` の**絶対式**（行 rect 相対ではない）。→ 行 rect 相対 (0,0) は toggle/slider/button の「行 rect を持つ」template に限られる `[確定(XML)]`。
- **B. button の `<text>` はオフセットが異なる**: button template（id 101）の本文 text `race_template_button_text`（L347）は x = `parent.width/2`、y = 25（justify center）。toggle/slider のラベル (0,0) と**異なる**。同じ button template の `race_template_button_label`（L339）は (0,0) だが、これは user2（ラベル）側であり、本文（user6）側のオフセットは (parent.width/2, 25) `[確定(XML)]`。※ 依頼の「button 100」は id 100 = pane（`race_template_pane`）で `<text>` を持たないため、`<text>` を持つ button は id 101 の `race_template_button`。

---

## 未確定

- **U-1**: ラベル text の幅/高さ。XML に `<width>`/`<height>` が無く、テキスト実測（font 3 の実寸）に依存。font 3 の px サイズは本裁定で未特定。
- **U-2**: `justify = 0`（無指定）の実挙動（左寄せか、直前値の保持か）。値域 {1,2,4} は確定だが、0 の意味は命令未確認。
- **U-3**: `docs/chargen_ui_spec.md:103` の「label は `Tile::name`（`0xBBA`）」と、XML/EXE の `user2`(`0xFB0`) の関係。両者は別用途（`name` = editor id、`user2` = 表示文字列）と推定されるが、spec の記述との整合は未確認。
- **U-4**: `&scale;`（値 -1、`0xA6AAAC`）の用途と、ラベル矩形の scale への関与。port 側の `layoutScale()`（`docs/chargen_ui_spec.md:378`）との対応は未確認。

### 参照（capstone / XML）

- 関数: `FUN_0058a1c0`（trait/entity レジストリ）, `FUN_0058a0a0`（登録 API）, `FUN_005c4630`（toggle builder）, `FUN_005c93f0`（slider builder）, `FUN_005c4480`（button builder）, `FUN_005ca010`（chargen builder）。
- データ/文字列: `0xA6A48C`("justify")→`0xFD1`, `0xA6A4B0`("font")→`0xFD3`, `0xA6A2CC`("wrapwidth")→`0xFD4`, `0xA6A3D8`("string")→`0xFDE`, `0xA6AAC8`("&left;")=1, `0xA6AABC`("&center;")=2, `0xA6AAB4`("&right;")=4。
- XML: `D:\re\race_sex_menu.xml`（L247-702 = templates、L339/464/615 = ラベル text、L347/490 = 値 text、L686 = 行 rect なし text）。

---

## 追補（v662b, 2026-12-02）— R1 の 3 点穴埋め（既存本文は不変）

- 対象・手法は既存 v662 と同一（capstone 5.0.9 の `.text` 逆アセンブル、XML 正典 `D:\re\race_sex_menu.xml`）。EXE 根拠は `0xXXXXXX [capstone]`、`.fnt` 実データは `[fnt]`、XML は `[XML]`。
- probe: `D:\re\v662b_1.py`〜`v662b_9.py`（すべて **EXIT=0**。`%TEMP%` に成果物なし）。出力 `D:\re\v662b_<n>_out.txt`。
- 補足: `D:\re\fnt\*.fnt` は 5 個とも **0 byte**（プレースホルダ）。フォント実体は `C:\Users\hiroki.kogarumai\Oblivion_Android\tmp\oblivion_fonts\*.fnt`（各 **14632 B = 0x3928**、v368 と一致）を使用。

### 事実

#### A. 兄弟 widget の x,y（gap 1）

- **行 rect の座標** `[XML]`: `race_template_toggle`（L402, `<id>102</id>`）と `race_template_slider`（L563, `<id>103</id>`）は共通で `<width>=parent.width</width>`、`<height>93</height>`、`<x>0</x>`、`<y>=me.listindex*93</y>`。→ 行は**親（リスト pane）原点からの相対**で、兄弟行は `listindex*93` だけ違う。
- **行 rect の子（＝兄弟）の x/y** `[XML]`:

| template | 子 tile（行番号） | x | y |
|---|---|---|---|
| toggle 102 | `race_template_toggle_label` (L464) | 0 | 0 |
| | `race_template_toggle_left` image (L473) | 0 | 35 |
| | `race_template_toggle_value` text (L490) | `parent.width/2` | `(parent.height−me.height)/2+5` |
| | `race_template_toggle_right` image (L508) | `parent.width−me.width` | 35 |
| | `race_template_toggle_marker` image (L529) | −10 | 25 |
| | `race_template_toggle_marker_2` image (L541) | `parent.width+15−me.width` | 25 |
| slider 103 | `race_template_slider_label` (L615) | 0 | 0 |
| | `race_template_slider_bar` image (L624) | `child(horizontal_scroll_left).width` | 45 |
| | `race_template_slider_marker` (L650) | −10 | 25 |
| | `race_template_slider_marker_2` (L665) | `parent.width+15−me.width` | 25 |

- → 子の x/y は `parent()` の width/height を参照する式で、**親（行 rect）原点からの相対**。負リテラル（marker の `-10`）も相対オフセット。行 rect 自身の y = `listindex*93` も親リスト原点からの相対。
- **EXE** `[capstone]`:
  - x / y の trait id は **`x = 0xFAD`**（登録 `0x58AFA0`）/ **`y = 0xFAC`**（登録 `0x58AFB1`）。読み出しは `FUN_00588BD0(this,key)`（float getter）。
  - 絶対座標 getter: **`FUN_00588C50`（x）/ `FUN_00588CF0`（y）**:
    - `0x588C54 push 0xFAD; call 0x588BD0` → 自分の x。
    - `0x588C64 mov esi,[esi+0x10]` → **祖先リンク**。0 なら自分の x を返す（`0x588CDD`）。
    - 親がある間、`[parent+0x18]`（プロパティ木）を key **`0xFA6`(=locus)** でゲートしつつ親の x を **加算**（`0x588CCB fadd [esp+8]`）→ 次の祖先へ（`0x588CD3 mov esi,[esi+0x10]`）。y 版も同型（`0x588D6B fadd [esp+8]`、key `0xFAC`）。
    - → **子 tile の x/y は局所（親相対）で保持され、絶対座標は `[obj+0x10]` の祖先連鎖を合算して得る**（offset 伝播）。
  - 呼出例 `FUN_00593370`（layout）: `0x593436 mov ecx,edi; 0x59343C call 0x588C50`（edi = tile。直前 `0x5933FD`/`0x59341A` が edi の `0xFCB`=width / `0xFCA`=height を読む）→ **`this` は tile**。
  - 座標は builder が書かない: builder 領域 `[0x5C4000,0x5CA000)` に `push 0xFAD`(x)/`0xFCA`(height)/`0xFCB`(width) は **0 件**。座標は XML template のみが与える。

#### B. justify=0 と font3 実寸（gap 2）

- **justify 分岐**（`FUN_00576670` 内、`[capstone]`）:
  - `0x576745 mov eax,[esp+0x88]`（justify 値）、`0x57669F xor ebx,ebx`〜`0x576751 mov [esp+0x74],ebx`（既定 offset = ebx = **0**）。
  - `0x57674E cmp eax,4` → 等なら `0x576757 mov ecx,[esp+0x5c]; neg ecx; mov [esp+0x74],ecx`（**right = −幅**）。
  - `0x576763 cmp eax,2` → 等なら `call 0x573D20`（幅測定）→ `sar 1; neg` → `mov [esp+0x74],eax`（**center = −幅/2**）。
  - それ以外（**0, 1, 3, 5, …**）は **`0x57677D` へフォールスルーで offset = 0**。
  - → **justify 0 = offset 0 = 左寄せ**（= 1 と同じ）。**分岐先は `0x57677D`**（0x576783 `fild [esp+0x74]`）。
- **font trait → font index**（`FUN_00592390`、`[capstone]`）:
  - `0x59243A push 0xFD3; call 0x588BD0`（font 値, float）→ `0x59246D fsub qword [0xA2F928]`（**= double 1.0**、実測 bytes `00 00 00 00 00 00 F0 3F`）→ `0x592473 call 0x9828C0`（cvttsd2si）→ `edi` → `0x59247A call 0x576A30`（font table）→ **`0x59247F mov ebp,[eax+edi*4]`**。
  - → **font index = (font 値 − 1)**。**font 3 → table[2]**。
- **5 フォント配置**（`FUN_00576420`、`[capstone]`）: `[esi+0]=[0xB12E1C]=sFontFile_1`（id=1 push `0x576468`）、`[esi+4]=[0xB12E24]=sFontFile_2`（id=2）、`[esi+8]=[0xB12E2C]=sFontFile_3`（id=3, `0x5764D8`）、`[esi+0xC]=[0xB12E34]=sFontFile_4`（id=4）、`[esi+0x10]=[0xB12E3C]=sFontFile_5`（各 FontEntry ctor `0x5757A0`）。
- **config globals 実測**（`D:\re`、DWORD→文字列）:

| global | INI キー | path |
|---|---|---|
| `0xB12E1C` | sFontFile_1 | `Data\Fonts\Kingthings_Regular.fnt` |
| `0xB12E24` | sFontFile_2 | `Data\Fonts\Kingthings_Shadowed.fnt` |
| `0xB12E2C` | sFontFile_3 | **`Data\Fonts\Tahoma_Bold_Small.fnt`** |
| `0xB12E34` | sFontFile_4 | `Data\Fonts\Daedric_Font.fnt` |
| `0xB12E3C` | sFontFile_5 | `Data\Fonts\Handwritten.fnt` |

- → **font 3 = `Tahoma_Bold_Small.fnt`**（既存 `s76_strings.md` の「sFontFile_3=Daedric_Font」は誤り。port `oblivion_ini_defaults.cpp` の既定＝本実測と一致）。
- **font 3 の実寸** `[fnt]`（`tahoma_bold_small.fnt`, 14632 B）:
  - ヘッダ `+0x000` size float = **22.0**（em サイズ。テクスチャ名 `Tahoma_Bold_Small_0_Lod_A`）。
  - 縦計算での使用（`FUN_00576670`、`[capstone]`）: `0x576799 fld [edi+0x2C]`（fontObj+0x2C）／`0x57679C mov edx,[edi+0x38]`（glyph バッファ）／**`0x57679F fsub dword [edx]`（− `[glyphbase+0]` = −size(22.0)）**。→ `[font_table+0]`（glyph バッファ +0）= size float が行高計算に参加。
  - **glyph メトリクスの出所 = `[fontObj+0x38]`**（glyph レコード表の基点）。EXE のアドレシングは `[fontObj+0x38] + code*56 + 0x128`（v368 §2.1 の 3 サイト `0x576CDF`/`0x576961`/`0x575A91` と同一、既存 V-368-1）。
  - ファイル実測: レコードは file offset **`0x158`(344) から 56 B × 255**（`0x158..0x3920`）。レコード1個 = `<14f>`: `f[0]`=bearing, `f[1]`=?, `f[2]`=0, `f[3..10]`=UV4隅（`u0=f3=f7, v0=f4=f6, u1=f5=f9, v1=f8=f10`）, **`f[11]`=幅px=advance**, `f[12]`=高px, `f[13]`=0。
  - **レコード index = ASCII − 1**（`rec 32 = '!'`。`f[0]` が例外値 8 を持つ唯一のレコード = rec 32 で、port の「f[0] は `'!'` 以外 −1」と一致。rec 33.. = f[0]=−1）。
  - 幅 = Σ `f[11]`（advance）。space（ASCII 32）にレコードが無く（rec 31 = 全0）、port は `fontSize*0.35`（= 7.7）を合成（U-6 参照）。
- **最長ラベル幅**（font 3、`[fnt]` 実測 + port の space 合成）:

| label | px | ch |
|---|---:|---:|
| `Cheekbones shallow/pronounced` | 382.7 | 29 |
| `Face forehead/sellion/nose ratio` | 378.4 | 32 |
| `Nose sellion lower shallow/deep` | 372.1 | 31 |
| `Mouth-Chin distance short/long` | 364.4 | 30 |
| `Mouth lips puckered/retracted` | 353.4 | 29 |

- 短い行ラベル（toggle/button/page 名）の最大: `Race Description`=194.7 / `General(Face)`=163.0 / `General(Skin)`=156.0 / `Nose shades`=143.7 / `Mouth(Lips)`=137.0 / `Complexion`=135.0。
- → **最長ラベル幅 ≈ 383 px**（`Cheekbones shallow/pronounced`、font 3, size 22）。space を 0 とすれば 372 px。
- ラベル文字列の出所（`[capstone]`+`[rdata]`）: chargen のラベル文字列テーブルは `.rdata` `0xA62800..0xA64000`（GMST の `sXxx` + 表示値の対）。例: `sCheekbonesshallow`(0xA62CB0)+`Cheekbones shallow/pronounced`(0xA62CC0)、`sComplexion`(0xA62998)+`Complexion`(0xA629A4)、`sHairColor`(0xA638D0)+`Hair Color`(0xA638D8)、`sStyle`(0xA629E8)+`Style`(0xA629F0)、`sEyes`(0xA62984)。

#### C. 0xBBA vs user2（gap 3）

trait 名↔id 表（`FUN_0058A1C0`、`[capstone]`。`push id; push nameptr; mov ecx,esi; call 0x58A0A0` を全走査、**203 件**検出）:

| trait | id | 登録 site | nameptr→文字列 |
|---|---|---|---|
| **`name`** | 0x0BBA (3002) | `0x58A90D` | `0xA6A5D0` → `"name"` |
| **`user2`** | 0x0FB0 (4016) | `0x58ACA3` | `0xA6A3B0` → `"user2"` |
| `x` | 0x0FAD (4013) | `0x58AFA0` | `"x"` |
| `y` | 0x0FAC (4012) | `0x58AFB1` | `"y"` |

- `0xFB0` = `0xFAE + 2`（`userN = 0xFAE + N`、既存 s56 と一致）。
- → **両者は別レイヤー**。
  - `name`(0xBBA): `FUN_0058A020`（SetName）が **`this+8`** に文字列を書く（`0x58A047 add ecx,8` → `0x58A053 call 0x4028D0`）。tile の editor id。
  - `user2`(0xFB0): `FUN_0058CED0`（SetString(id, value)）が `FUN_0058B220(id)`（プロパティ木探索）→ `FUN_0058CA50`（文字列書き込み）で別ストレージに書く。
- **builder が書くのは user2 のみ**: toggle `FUN_005C4630` = `0x5C4720 push ebp(label); 0x5C4721 push 0xFB0; 0x5C4728 call 0x58CED0`（SetString(tile, user2, label)）。slider `FUN_005C93F0` = `0x5C94EE push 0xFB0`。button `FUN_005C4480` = `0x5C4586 push 0xFB0`。**`push 0xBBA` は EXE 全域で 1 件（= 登録 site のみ）**、builder 領域 0 件。
- XML のラベル `<text>` は `<string><copy src="parent()" trait="user2"/></string>`（L465 等）で **user2 を読む**。`name`(0xBBA) 側は `<template name>`/`<rect name>` の属性として XML interpreter が `FUN_0058A020` 経由で設定（name→slot 表 `0x5C3110` の callers 31 が使用）。
- → **同じ矩形/文字位置ではなく別レイヤー**。`name` = tile の editor id（identity）、`user2` = 表示ラベル文字列。ラベル `<text>` が描画するのは `user2`。
- → `docs/chargen_ui_spec.md:103` の「label は SetName(`0x58A020`) → `Tile::name`(trait `0xBBA`)、`user2` ではない」は**誤り**（実行証跡と矛盾）。

### 判定

| 問い | 答え | ラベル |
|---|---|---|
| 兄弟 tile の x/y は相対か絶対か | **相対（親相対）**。XML の子 x/y は `parent()` 参照式、行 rect y=`listindex*93`。EXE は局所値を保持し、絶対座標 getter（`FUN_00588C50`/`FUN_00588CF0`）が `[obj+0x10]` 祖先連鎖を合算。builder は座標を書かない | [確定(XML)+部分確定(命令)] |
| addChild 時の offset 伝播 | 子 tile は祖先リンク `[obj+0x10]` を持ち、x/y(`0xFAD`/`0xFAC`) は親原点基準。絶対 = 祖先の和（`0x588CCB`/`0x588D6B fadd`） | [部分確定(命令)] |
| justify 0 の意味 | **offset 0 = 左寄せ**（1 と同じ）。分岐先 `0x57677D`。0 と 1 の区別なし（4=right のみ negate、2=center のみ −幅/2） | [確定(命令)] |
| font3 実寸 | **22.0**（`Tahoma_Bold_Small.fnt` の em size float）。行高計算は `[fontObj+0x38]+0` の size を使用 | [確定(命令)+確定(fnt)] |
| font3 の glyph メトリクス出所 | `[fontObj+0x38]`（glyph 表基点）+ `code*56 + 0x128`。ファイルは file offset `0x158 + (ASCII−1)*56`、`f[11]`=advance、`f[12]`=高 | [確定(fnt)+部分確定(命令)] |
| 最長ラベル幅 | ≈ **383 px**（`Cheekbones shallow/pronounced`, font 3） | [部分確定] |
| `0xBBA` の登録名 | **`"name"`**（id 3002） | [確定(命令)] |
| `0xFB0` の登録名 | **`"user2"`**（id 4016） | [確定(命令)] |
| `0xBBA` と `0xFB0` は同じ矩形/文字位置か | **別レイヤー**（name=editor id=this+8、user2=表示文字列=プロパティ木 node）。ラベル `<text>` は user2 を描画 | [確定(命令)+確定(XML)] |

- port 実装への含意（追補）: 行ラベルの描画は `user2` 一系統で足りる（`Element::label` を label widget に流す）。`name`(editor id) は identity キーで描画に無関係。ラベル幅の上限は **≈383 px**（font 3, size 22）で、pane 幅（`parent.width`）に収まるかは行ごとに判定。

### 陰性対照

- **font index**: `sFontFile_3` を Daedric（`s76_strings.md`）とすると config global `[0xB12E2C]` の実測 `Data\Fonts\Tahoma_Bold_Small.fnt` と矛盾。global 実測が正。
- **record index**: index=ASCII とすると space(32)=rec32 は `f[12]=18`（インク高 18）となり空白として不可能。index=ASCII−1 とすると rec32=`!`（6×18、`f[0]=8` の唯一例外）で整合。
- **justify**: 分岐は `cmp 4` / `cmp 2` の 2 つだけ。値 3/5 等も 0 と同じフォールスルー（= 左）。「{1,2,4} 以外は不定」ではない。
- **0xBBA vs 0xFB0**: `push 0xBBA`/`push 0xFB0` の即値 site を確認 → 0xBBA の nameptr は `"name"`、0xFB0 は `"user2"`（別々の文字列）。両者が同一 storage なら登録は 1 つで足りるはず。
- **絶対/相対**: もし x が絶対なら `FUN_00588C50` が祖先連鎖 `[obj+0x10]` を辿る必要がない。getter が祖先を合算すること自体が相対の証拠。

### 未確定

- **U-5**: `[obj+0x10]` が厳密に「親 tile」か（struct フィールド名）。`[obj+0x18]` をプロパティ木として読む（`FUN_0058B220`）が、`name` も `this+8` に書かれ（v635）、+8 の型（char* か std::string か）が未確定のためレイアウトの完全確定は未。
- **U-6**: space（ASCII 32）の advance。.fnt にレコードが無く、EXE の空白処理（合成 or 0）を命令で未確認。幅は space 数 × ~7.7 px ぶれる（上限 383 / 下限 372）。
- **U-7**: glyph レコードの `+0x128`（EXE）と `0x158`（ファイル）の `0x30` 差（v368 V-368-1）。`[fontObj+0x38]` の実ポインタ（buf or buf+0x30）未確認。
- **U-8**: `locus`(`0xFA6`) ゲートの意味（親の x をどの条件で加算するか）。`FUN_00588C50` の `fcom`/`jnp` ゲートの正確な意味を未 decode。
- **U-9**: 最長ラベル 383 px は port の space 合成に依存。実機の空白幅または EXE の space 処理が判明したら再計算。

### 追補の参照

- 関数: `FUN_00588C50`（absX）, `FUN_00588CF0`（absY）, `FUN_00588BD0`（float getter）, `FUN_00576670`（layout/justify）, `FUN_00592390`（TileText slot/font index）, `FUN_00576420`（5-font init）, `FUN_005757A0`（FontEntry ctor）, `FUN_0058A020`（SetName=this+8）, `FUN_0058CED0`（SetString）, `FUN_0058B220`（node find）, `FUN_0058A1C0`（trait/entity 登録）, `FUN_00593370`（layout 呼出例）。
- データ/即値: `0xA2F928`=double 1.0, `0xB12E1C..0xB12E3C`（sFontFile_1..5）, `0xA6A5D0`="name", `0xA6A3B0`="user2", `0xA6A220`="x", `0xA6A21C`="y", `.rdata` `0xA62800..0xA64000`（chargen ラベル文字列表）。
- ファイル: `tmp\oblivion_fonts\tahoma_bold_small.fnt`（14632 B、records @0x158, stride 56, ASCII−1）。
- probe: `D:\re\v662b_1.py`〜`v662b_9.py`（EXIT=0）、`D:\re\v662b_<n>_out.txt`。
