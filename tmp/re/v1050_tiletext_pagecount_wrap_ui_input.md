id: v1050
title: v1050 — #227 TileText 残点追加確定（pagecount 転記・WrapParams+0x18・0x57D7A0 単位・id90 遷移・XInput・UI 投影）
claim: P+0x2c は layout node+0x0c のページ数コピー（v758 の P+0x0C 説を訂正）、0x577c10 の引数と node 生成を確定、WrapParams+0x18 の読み手は 0x5767b6 のみ、0x57D7A0 は全 38 caller が仮想 UI px、id90 は 19 候補の 0xFAE 等値連鎖、XInput は 1..16 と 5 の trait 対応、0x57E7C0 は UI 子ノードの translate 3 float 更新で 4x4 行列ではないことを確定した。
status: confirmed
kind: 確定
targets: 0x578b6d, 0x577c10, 0x5767b6, 0x57d7a0, 0x57e7c0, 0x5cc280, 0x5c9650, 0x580ba0
evidence: 確定(命令), 部分確定, 未確認
created: 2026-12-31
split: none
claims:
  - {target: 0x578b6d, status: confirmed, text: "P+0x2c (render の pagecount) は layout node (vtable 0xA68A70) の +0x0c のコピー。ページ数は 0x577b40 が 0x577bf3 add [esi+0xc],1 で増やし 0x577aa0 が 0x577af8 add [esi+0xc],-1 で減らす。0x578960 は 0x578b5c で 0 初期化後 0x578b6d mov [esi+0x2c],eax (eax=node+0x0c)、0x577c10 も 0x578881 で同値を転記する。render は 0x5927cf で 0 初期化し 0x5928e5 で読み 0x5928fe/0x59290d で 0xFEF(pagecount) に SetFloat。v758 の P+0x2C := P+0x0C は誤り (正は node+0x0C)。`[確定(命令)]`"}
  - {target: 0x577c10, status: confirmed, text: "0x577c10 は ecx=fontmgr, arg1=BSString* text ([ebp+8]), arg2=P* ([ebp+0xc]) を取り layout node* (vtable 0xA68A70、0x1c B、+0x10=P+0x1c/+0x14=P+0x20/+0x18=P+0x24) を返す。node は 0x577dc3..0x577dec 生成、0x577ec9..0x577f30 で 0x577120→0x577060→0x577b40 によりページを追加、戻り値は 0x578946 mov eax,edi (失敗 0)。node 生成時 P+0x34=1 (0x57887a)、P+0x2c=node+0x0c (0x578881)、P+0x1c/+0x20/+0x30 をページ集計で更新。`[確定(命令)]`"}
  - {target: 0x5767b6, status: confirmed, text: "WrapParams (ctor 0x575610、stack-local、破棄 0x5756a0) の +0x18 (出力長、書込 0x5763d7) の唯一の読み手は 0x5767b6 mov ecx,[esp+0x54]。その値を 0x5767bb push ecx で 0x574200(font, count, arg2) の第1引数に渡し、0x574200 は count*4*0xc バイトを 0x401f00 で確保する (0x57422b..0x574249)。他の読みは 0x575b40/0x576670 内に 0 件。`[確定(命令)]`"}
  - {target: 0x57d7a0, status: confirmed, text: "0x57d7a0 は仮想 UI 座標系の幅 (W>H: 960*W/H、それ以外 1280.0) を返す。全 38 call site の直後は 24 件が ×0.5 (0xA2FAA0=0.5d) + [obj+0x20/+0x2c]、0x57e84e/0x57e9a4 が /iSizeW、0x592687 が wrap 既定値、0x583ddf がタイル既定幅、0x6b981a が ×0.8 (0xA46B08=80.0d / 0xA309F0=100.0d) で、生実画面 px として使う caller は 0 件。単位は仮想座標 px で screen() と同一。`[確定(命令)]`"}
  - {target: 0x57e7c0, status: confirmed, text: "0x57e7c0 はカーソル位置 0x403190(1)/(2) を virtW/iSizeW・virtH/iSizeH で変換し、UI ノード [[MenuRoot+0x1c]+0x24] の +0x54/+0x58/+0x5c (3 float translate) を ±virtW/2 (0x57e330/0x57e2d0)・±virtH/2 (0x57e3f0/0x57e390) 範囲へクランプして書く。同時に MenuRoot+0x20..0x28、+0x2c ((iSizeW/virtW)*originX + cursorX*0.5)、+0x30 (0xFAB * -0.0078125)、+0x34 を更新し [esi+0xb9]=1、最後に 0x707370(node,1,0.0) を呼ぶ。書かれるのは 4x4 行列ではなく 3 float translate。`[確定(命令)]`"}
  - {target: 0x5cc280, status: confirmed, text: "RaceSexMenu クリックハンドラ 0x5CC200..0x5CDA23 の id=90 分岐は、クリック tile の 0xFAE(user0) を候補 19 件と順に比較し、等値で 0x5CCA77/0x5CCA09/0x5CC9C4/0x5CC97F、全不一致で 0x5CC816 の fallthrough へ分岐する。fallthrough は [esi+0x3c] の 0xFB3=1.0 を書き、クリック tile の 0xFAE/0xFAF を候補 0xB38F70 の値で更新して 0x5CD9C5 へ抜ける。`[確定(命令)]`"}
  - {target: 0x5c9650, status: confirmed, text: "0x5c9650 (ret 0x14、5 引数) の唯一の呼出は 0x5CCFCC。arg3 の名前を 0x5c3110 で tile 解決し、[esi+0x3c] の tile に 0xFB3=2.0 (0xA379B4=2.0f)、クリック tile [esi+4] に候補の 0xFA8(id)→0xFAE、0xFD0→0xFAF を SetFloat する。arg5 byte が非 0 なら 0x5c6af0(esi, tile, 0) を呼び、[esi+0x34] の tile に 0xFB7=-999999.0 (0xA6906C)→0.0 を書く。メニュー遷移そのものではなく選択適用ヘルパ。`[確定(命令)]`"}
  - {target: 0x580ba0, status: confirmed, text: "0x580BA0 (XInput/ゲームパッド入力、呼出元 0x58367A) のコマンド→trait は 1→0xFF1(xup)、2→0xFF2(xdown)、4→0xFF3(xleft)、3→0xFF4(xright)、9→0xFF7(xbuttona)、10→0xFF8(xbuttonb)、11→0xFF9(xbuttonx)、12→0xFFA(xbuttony)、13→0xFFB(xbuttonlt)、14→0xFFC(xbuttonrt)、15→0xFFD(xbuttonlb)、16→0xFFE(xbuttonrb)、5→0x1001(xbuttonstart)。名前は登録会 0x58A0A0 (0x58AE90..0x58AF24) の文字列で確定し、0xFFF/0x1000 は不使用。0xFFFFFFFE は menu tile 自身を xbuttona(9) として扱う (0x580E12..0x580E19)。`[確定(命令)]`"}
値表: claims.tsv#5935-5942, targets.tsv

# v1050 — #227 TileText 残点追加確定（v1049 後続）

計測日: 2026-12-31。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
逆アセンブル: `/tmp/opencode/objdump_text.txt`。詳細解析: `/tmp/opencode/analysis/227_residuals_next2.md`（312 行）。

## 1. P+0x2c（pagecount）の充填経路（v758 訂正）

- render の `P` は `0x59285c` で `T+0x6c`、`P+0x2c=T+0x98`。`0x5927cf` で 0 初期化、`0x5928e5 fild [esp+0x98]` の後 `0x5928fe push 0xfef` → `0x59290d` で `SetFloat(0xFEF, pagecount)`。
- 書込は `0x578b5c`/`0x578b6d`（`0x578960`）と `0x578881`（`0x577c10`）で、いずれも `P+0x2c := node+0x0c`。`0x57887e mov eax,[edi+0xc]`。v758 の「`P+0x2C := P+0x0C`」は誤り。
- `node+0x0c` はページ数: 増分 `0x577b40` の `0x577bf3 add [esi+0xc],1`、減分 `0x577aa0` の `0x577af8 add [esi+0xc],-1`。
- node は 0x1c B（`0x577dc3..0x577dec`、`0x5789c6..0x5789f5`）で `+0x00=0xA68A70`、`+0x04/+0x08=head/tail`、`+0x0c=count`、`+0x10=wrapwidth`、`+0x14=wraplimit`、`+0x18=pagenum`。

## 2. 0x577c10 の引数・出力

`ecx=fontmgr, arg1=[ebp+8]=BSString* text, arg2=[ebp+0xc]=P*`（`ret 8`）。arg1 は `[ecx]=char*`、`word [ecx+4]=len`（0xFFFF は strlen）、`word [ecx+6]=cap`。node を `+0x10=P+0x1c`・`+0x14=P+0x20`・`+0x18=P+0x24` で生成し、ページ追加ループ `0x577ec9..0x577f30`（`0x577120` 幅 → `0x577060` 新ページ → `0x577b40`）を回す。戻り値は `0x578946 mov eax,edi`、失敗 0。副出力として `P+0x34=1`、`P+0x2c=node+0x0c`、`P+0x1c/P+0x20/P+0x30` の集計更新。

## 3. WrapParams+0x18 の読み手

- ctor `0x575610`（`ret 0x14`）の stack-local、`0x57567a` で `+0x18=0`、`0x5763d7` で出力長を書く。破棄は `0x5756a0`（`0x5769f4`）。
- 唯一の読み手 `0x5767b6 mov ecx,[esp+0x54]` → `0x5767bb push ecx` → `0x574200(font, count, arg2)`。`0x574200` は `count*4*0xc` を `0x401f00` で確保（`0x57422b..0x574249`）。他読み 0。

## 4. 0x57D7A0 の単位と 0x57E7C0 の UI 投影

- `0x57d7a0` は仮想 UI 幅（W>H: `960*W/H`、else `1280.0`）。全 38 call site で一貫し生実画面 px の caller は 0。24 件が `×0.5 + [obj+0x20/+0x2c]`、`0x57e84e/0x57e9a4` は `/iSizeW`、`0x592687` は wrap 既定値、`0x583ddf` はタイル既定幅、`0x6b981a` は `×0.8`。
- `0x57e7c0` はカーソル `0x403190(1)/(2)` を `virtW/iSizeW`・`virtH/iSizeH` し、UI ノード `[[MenuRoot+0x1c]+0x24]` の `+0x54/+0x58/+0x5c`（3 float translate）を `±virtW/2`・`±virtH/2` にクランプ。`MenuRoot+0x20..0x34` を更新し `[esi+0xb9]=1`、最後に `0x707370(node,1,0.0)`。4x4 行列ではなく 3 float translate。子配列は `+0xac` ヘッダ・`+0xb0` 配列・`+0xb6` word 個数。

## 5. RaceSexMenu id90 と XInput

- id90 はクリック tile の `0xFAE`(user0) を候補 19 件と比較し、等値で `0x5CCA77`/`0x5CCA09`/`0x5CC9C4`/`0x5CC97F`、不一致 fallthrough は `0x5CC816`。`0x5c9650` は `0x5CCFCC` 唯一呼出の選択適用ヘルパ。
- XInput は 1..4→`0xFF1..0xFF4`、9..16→`0xFF7..0xFFE`、5→`0x1001`。登録名は `xup/xdown/xleft/xright/xbuttona..xbuttonrb/xbuttonstart`。`0xFFF/0x1000` は不使用。`0xFFFFFFFE` は menu tile を xbuttona 扱い。

## 6. 未確認

- メニューバッチ横断の最終描画順・ZENABLE/ZWRITE 設定 site、`0x707370` 転送先、id90 候補 tile の XML 名対応、factory default 4 件（1029/1031/1033/1050）の欠番理由、`P+0x34` の consumer、`0x57e7c0` の毎フレーム実行（実行時観測）。
