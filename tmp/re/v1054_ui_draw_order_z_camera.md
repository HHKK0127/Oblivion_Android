id: v1054
title: v1054 — #227 UI 描画順・movie overlay Z ステート・Interface 2D camera near/far（v596 訂正）
claim: 0x57F170 は 3DMenu シーン→UI タイル木→movie overlay→Interface 2D シーンの順で、World シーンは描画しない。0x40FA20 は movie overlay 専用 2D quad pass でメニュー UI からは呼ばれない。メニュー root は MenuManager+0x68 の Menus Root 配下に 0x6AA320 で +0x34 側へ挿入され、0x58FBA0 が +0x34→node+0 方向へ再帰描画する（同一親は後着優先）。0x57E7C0 は投影行列ビルダではなく Cursor/MenuManager のスカラ更新であり v596 の直交投影記述は誤読。Interface 2D camera は near=10.0 / far=20480.0 / FOV 75°。
status: confirmed
kind: 確定
targets: 0x40fa20, 0x57f170, 0x5903e0, 0x58fba0, 0x6aa320, 0x590420, 0x57e7c0, 0x411160
evidence: 確定(命令), 部分確定, 未確認
created: 2027-01-01
split: none
claims:
  - {target: 0x40fa20, status: confirmed, text: "0x40FA20 は movie overlay 専用の 2D quad pass。直接 caller は 0x410790 (0x4106C0 内) のみで、0x410810 は 0x57F3BC から [0xB33428]!=0 かつ [movie+0x20]==2 のときだけ呼ばれる。0x40FA20 は SetRenderState(7 ZENABLE,0)@0x40FA3E/41、SetRenderState(14 ZWRITEENABLE,0)@0x40FA4F/52、SetRenderState(0xA8 ALPHATESTENABLE,0xF)@0x40FA60/66 を設定し 0x40F970 で ALPHABLENDENABLE(0x1B)=0 等を設定、0x40F760 を FVF 0x104 で呼び、0x40FC4B..0x40FC8D で ZENABLE=1/ZWRITEENABLE=1/ALPHABLENDENABLE=1/SetTexture(0,0) に戻す。メニュー UI の 0x58FBA0/0x58E870/0x592390 は 0x40FA20 を呼ばない。`[確定(命令)]`"}
  - {target: 0x57f170, status: confirmed, text: "0x57F170 の描画順は、0x57F2C3 で 3DMenu シーン (MenuManager+4、scene+0x2C!=0) を 0x70C0B0 に渡して処理 → 0x57F358..0x57F376 で UI タイル木 (0x58FBA0 または 0x5903E0) → 0x57F3A0 で Interface 2D camera を 0x701970 に SetCameraData → 0x57F3BC で movie overlay 0x410810 → 0x57F3F3 で Interface 2D シーンを 0x70E0A0 に渡して描画。World シーン 0xB3339C は 0x57F170 内では描画されない。`[確定(命令)]`"}
  - {target: 0x5903e0, status: confirmed, text: "0x5903E0 は MenuManager+0x68 ('Menus Root' TileRect) が非 0 のとき 0x58FBA0(0) を呼ぶ。0x57F170 は word [0xB1397A]>6 かつ動的メニュー配列 (0xB13974)[6] (id 0x3EF=LoadingMenu) が非 0 のときは 0x5903E0 ではなく LoadingMenu のタイルだけを 0x58FBA0 で描く。`[確定(命令)]`"}
  - {target: 0x58fba0, status: confirmed, text: "0x58FBA0 は 1 tile を 0x58E870 で描画後、子リスト [tile+0x34] の node を [node+0] 方向へ走査して 0x58FD30 で再帰描画する (親→子、tile+0x34 側の先頭から node+0 方向)。子の描画条件は ancestor の [node+0x24]+0x18 bit0 が全て 0 かつ (trait 0xFA1==1.0 または trait 0xFA3==2.0)。Menus Root 直下では trait 0xFA5 の 102.0→6006.0、103.0→6007.0 正規化を行う。`[確定(命令)]`"}
  - {target: 0x6aa320, status: confirmed, text: "0x6AA320 は親 tile の埋め込みリスト (+0x30、[+0x34] が先頭側、[+0x38] が反対端、[+0x3C] が count) の [+0x34] 側へ新 node を挿入する (new->[0]=old +0x34、old->[1]=new、list[+0x34]=new; node+8=要素)。0x58D1C0 は anchor=0 のとき 0x6AA320 を呼ぶため、0x58FBA0 の [tile+0x34]→node+0 走査は同じ親では新しく接続された子を先に描く。`[確定(命令)]`"}
  - {target: 0x590420, status: confirmed, text: "0x590420 (XML メニュー生成) は代表 call site (0x57D9E1、0x581E74、0x59387E、0x5953B6、0x596301、0x5965E6 等) で ecx=[MenuManager+0x68] (Menus Root) を親に取り、0x58DBD0→0x590330→tile の vtable slot1 0x58DA00→0x58D1C0→0x6AA320 で親の子リストへ root タイルを接続する。RaceSexMenu 等も同経路のため専用描画順分岐は 0x57F170/0x58FBA0/0x5903E0 に無い。`[確定(命令)]`"}
  - {target: 0x57e7c0, status: confirmed, text: "0x57E7C0 は投影行列ビルダではない。Cursor タイルの NiNode +0x54/+0x58/+0x5C (x/y/z) を仮想解像度と実解像度でクランプし +0x54/+0x5C へ戻し (0x57E956..0x57E95B)、+0x58 に GetFloat(0xFAB)*-0.008 を入れ (0x57E8C3)、MenuManager +0x20..+0x34 にスカラ 6 個を保存して (0x57E982..0x57E988、0x57E9C4/9D2/EA03)、0x57EA14 で Cursor node に 0x707370 を呼ぶだけ。camera/レンダラ投影行列の設定は無い。v596 §2.4/V-596-3 の直交投影 ±仮想/2 はこの関数の誤読。`[確定(命令)]`"}
  - {target: 0x411160, status: confirmed, text: "Interface 2D シーン 'Menu' (0x405B80、scene+0xE8=1) の camera は 0x4114E0→0x70D590 で生成され、0x411160(75.0,1) で frustum を設定する。half-FOV=75°*π/180*0.5、tan(37.5°)=0.7673 を 0x983AF0 で計算し、scene+0xE8=1 分岐は左右 ±tan、上下 ±tan*(H/W)。0x70C190 が camera+0xFC(near)=10.0 (_DAT_00b03134)、camera+0x100(far)=20480.0 (_DAT_00a31bac; 0x410EE0 は scene+0xE8!=0 で同値返却)、camera+0x104(flag)=0 (0x70DE60(0))、camera+0x10C=2048.0、camera+0x120=1.0 を保存する。scene+0xE8=0 の 3DMenu は 0.75/aspect 系分岐で far は可変。最終 projection matrix 式と clip z は未確定。`[確定(命令)]`"}
値表: claims.tsv#5938-5945, targets.tsv

# v1054 — #227 UI 描画順・movie overlay Z ステート・Interface 2D camera near/far

計測日: 2027-01-01。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
詳細解析: `/tmp/opencode/analysis/227_ui_draw_order_z.md`（115 行）。

## 1. 描画順と D3D ステート

- `0x57F170`: `0x57F2C3` 3DMenu シーン → `0x57F358..0x57F376` UI タイル木（LoadingMenu 特例または `0x5903E0`）→ `0x57F3A0` Interface 2D camera SetCameraData → `0x57F3BC` movie overlay `0x410810`（`0x40FA20`）→ `0x57F3F3` Interface 2D シーン `0x70E0A0`。World シーン `0xB3339C` は `0x57F170` 内では描画しない。
- `0x40FA20` は movie overlay 用 2D quad pass（`ZENABLE=0`/`ZWRITEENABLE=0`/`ALPHATESTENABLE=0xF`/`ALPHABLENDENABLE=0`、FVF `0x104`、終了時復帰）。メニュー UI の `0x58FBA0`/`0x58E870`/`0x592390` からは呼ばれない。
- `0x772CD0` は汎用 key-value リスト挿入であり D3D SetRenderState 呼出ではない（v1052 の記述は根拠不十分）。UI の実際の D3D 状態は `0x70E0A0` 経由の NiDX9RenderState が担い、静的特定は未確認。

## 2. メニュー横断描画順

- MenuManager `+0x68` = Menus Root。全メニュー root は `0x590420` → `0x58DBD0` → `0x590330` → `0x58DA00` → `0x58D1C0` → `0x6AA320` で Menus Root の子リスト `+0x34` 側先頭へ挿入。
- `0x58FBA0` は自身の `0x58E870` の後、`node=[tile+0x34]` から `node+0` 方向へ `0x58FD30` 再帰描画（親→子、同一親は後着優先）。可視条件は ancestor の `[node+0x24]+0x18` bit0 が 0、trait `0xFA1==1.0` または `0xFA3==2.0`、Menus Root 直下の `0xFA5` 102→6006 / 103→6007 正規化。
- `0x57F170` は LoadingMenu（id `0x3EF`）が動的配列 index 6 に居るときだけ LoadingMenu 単独で `0x58FBA0` を呼ぶ。RaceSexMenu 等の専用描画順分岐は無い。

## 3. Interface 2D camera と v596 訂正

- `0x57E7C0` は投影行列ビルダではなく Cursor node の translate クランプ、`0x58` に `0xFAB*-0.008`、MenuManager `+0x20..+0x34` のスカラ保存、`0x707370` 呼出のみ。v596 の「直交投影 ±仮想/2」は誤読。
- Interface 2D シーン "Menu"（`0x405B80`、`scene+0xE8=1`）の camera は `0x4114E0`→`0x70D590`。`0x411160(75.0,1)`、`0x70C190` が near=10.0 (`_DAT_00b03134`)、far=20480.0 (`_DAT_00a31bac`)、flag=0、`+0x10C=2048.0`、`+0x120=1.0` を保存。3DMenu (`scene+0xE8=0`) の far は可変。

## 4. 未確認

- Interface 2D の最終 projection matrix（perspective/ortho 確定）と camera world transform、`camera+0x104=0` の意味。
- UI 描画時の実際の D3D ステート（NiDX9RenderState 経由）、World 3D と Interface 2D の同一フレーム最終順序、実行時 `0xFAB` depth の clip-space 寄与、複数メニュー同時 open の実 attach 順。
