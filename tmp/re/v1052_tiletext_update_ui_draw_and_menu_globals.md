id: v1052
title: v1052 — #227 最終残点（0x707370 更新ラッパ・P+0x34 consumer・UI 描画順・id90 globals・0x57E7C0 呼出・factory 欠番）
claim: 0x707370 は NiNode vtable[+0x60] (0x70A0D0) と parent vtable[+0x94] (0x709EC0) を呼ぶ更新ラッパ。P+0x34 は TileText+0x50 へ転記され plain text 幾何スキップに使う。0x70B000 は描画ループでは使われず UI 描画は frame loop 0x579CF0→0x57F170→0x58E870 の子配列 index 順。id90 候補 19 件は FormID ではなく 8B の key/display 文字列設定グローバル。0x57E7C0 は frame loop 内 (state 2/5) で毎反復呼ばれる。factory 欠番 4 件のうち 0x405 は名前登録のみ残存、他 3 件は理由未確認。
status: confirmed
kind: 確定
targets: 0x707370, 0x592919, 0x70b000, 0x40fa20, 0x57e7c0, 0xb38f70, 0x5c4340, 0x58a5ff, 0x58e870
evidence: 確定(命令), 部分確定, 未確認
created: 2026-12-31
split: none
claims:
  - {target: 0x707370, status: confirmed, text: "0x707370 は this->vtable[+0x60](arg1 float, arg2 int) を呼び、[this+0x1c] (parent) が非0なら parent->vtable[+0x94]() を呼ぶラッパ (ret 8)。NiNode vtable 0xA7E38C (RTTI .?AVNiNode@@) では +0x60=0x70A0D0、+0x94=0x709EC0。0x70A0D0 は 0x47C930 で controller/effect を更新し、0x70C120 で parent+0x64 と local+0x30 から world +0x64 (13 dword) を計算、子配列 +0xB0/+0xB6 を再帰的に vtable+0x60 で更新して bound +0x20..+0x2C を統合する。0x709EC0 は vtable+0x78=0x70A360 で bound を再計算し parent +0x94 へ伝播する。0x57E7C0 は 0x57EA06..0x57EA14 で node に (float=0.0f, int=1) で呼ぶ (v1050 の (node,1,0.0) は引数順の表記を訂正)。`[確定(命令)]`"}
  - {target: 0x592919, status: confirmed, text: "P+0x34 は 0x578960 が 0x578B58 で 0、0x577C10 が node 生成時 0x57887A で 1 を書く byte。render は 0x592919 mov cl,[esp+0xa0] で読み 0x592921 mov [esi+0x50],cl で TileText+0x50 に保存する (ctor 0x58FE0D は 0 初期化)。唯一の読み手は 0x58E870/0x58E876 の 0x58F9F9 で、class id 0x387 (TileText) かつ [tile+0x50]!=0 のとき plain text 幾何ブロック 0x58F9FF..0x58FA54 を skip する (jne 0x58FA59)。`[確定(命令)]`"}
  - {target: 0x70b000, status: confirmed, text: "0x70B000 の E8 呼出は 0x70B868 (NiNode dtor 0x70B810 の子解放) と 0x72414A (0x724110 の子 index 取得) の 2 件のみ。描画走査では使われず、update/描画の子配列走査は +0xB0/+0xB6 のインラインループ (0x70A110..、0x58F8E2..、0x4A144D..)。`[確定(命令)]`"}
  - {target: 0x40fa20, status: confirmed, text: "0x40FA20 (2D quad pass、caller 0x410790 in 0x4106C0) は D3DRS_ZENABLE(7)=0 (0x40FA3E/0x40FA41)、ZWRITEENABLE(14)=0 (0x40FA4F/0x40FA52)、ALPHATESTENABLE(0xA8)=0xF (0x40FA60/0x40FA66) を設定し 0x40F970 (ALPHABLENDENABLE 0x1B=0 等) を呼ぶ。描画後 0x40FC4B..0x40FC8D で ZENABLE=1/ZWRITEENABLE=1/ALPHABLENDENABLE=1/SetTexture(0,0) に戻す。0x40F760 は FVF 0x104 (XYZRHW|TEX1) で quad を描く。3D 側は 0x772CD0 経由の ZENABLE/ZWRITE 設定が多数ある。`[確定(命令)]`"}
  - {target: 0x57e7c0, status: confirmed, text: "0x57E7C0 の直接呼出は 3 件: 0x5799AA (0x579970、caller 0x494D17)、0x582100 (0x581CC0、singleton ctor 0x582160 の 0x5821CC から 1 回)、0x582360 (0x5821F0、frame loop 0x579CF0 の 0x579EC4 から)。frame loop は 0x579E00..0x579F6C の do-while で、0x5821F0 は [menu+8] が 2/5 のとき (0x58231A..0x582320)、render 0x57F170 の前 (0x579F39) に呼ばれる。0x5821F0 は他に 0x579210 jmp/0x5ABB2D/0x5B8F91 からも呼ばれる。`[確定(命令)]`"}
  - {target: 0xb38f70, status: confirmed, text: "0xB38F70.. は 0x419A70 が初期化する 8B の名前付き設定グローバル (key/display)。0x9F67FF: 0xB38F70='sMain'/'Main' (0xA62964/0xA2FC44)、0xB38F78='sRace'/'Race'、0xB38F80='sFace'/'Face'、0xB38FE0='sShape'/'Shape'、0xB38FE8='sTone'/'Tone'、0xB39008='sBrow'/'Brow' 等。0x5C3110 は 0x98539F で key を比較し [RaceSexMenu+0x40..0x90] の section root を返す。各 root は 0x5CA010 が 0x5C4340 で template race_template_pane (0xA6D2DC) から生成し、name を 0x58A020 で設定、id (0xFA8) と user0 (0xFAE) を引数 (sMain=0、他は -1→0xB3B5D4 カウンタ) で上書きする (0x5C43EB..0x5C443A)。`[確定(命令)]`"}
  - {target: 0x5c4340, status: confirmed, text: "race_sex_menu.xml に sMain/sShape 等の tile name は存在せず、候補 19 件が共通して対応する XML は template race_template_pane (<rect name=\"race_pane\">、id 100、<user0>0</user0>、:247-275) のみ。XML の user0 literal 0 は 0x5C4340 が引数値で上書きするため、候補 tile の実 user0 は静的固定値ではなく実行時の 0xB3B5D4 連番 (0x5C4381..0x5C439B)。`[確定(命令)]`"}
  - {target: 0x58a5ff, status: confirmed, text: "factory 0x587D20 の default 4 件のうち 0x405(1029) は名前登録 0x58A0A0 に &BirthSignMenu; として登録される (0x58A5FF push 0x405、0x58A604 push 0xA6A774) が factory jump table は default 0x588794 を指し、EXE に birthsign_menu.xml のパス文字列も生成関数も無い (§59.4)。0x407(1031)/0x409(1033)/0x41A(1050) は名前登録 push が objdump 全体で 0 件、factory target も無く、XML パスも無い。4 件の欠番理由は未確認 (1029 のみ名前登録だけ残存まで確定)。`[確定(命令)]`"}
  - {target: 0x58e870, status: hypothesis, text: "UI render 0x57F170 (frame loop 0x579F39) は 0x57F36E で 0x58FBA0 → 0x58FC3E で 0x58E870/0x58E876 を呼び、0x58E870 は子配列 +0xB0/+0xB6 を index 0..N-1 で走査 (0x58F8E2..0x58F901) し TileText (class id 0x387) の vtable+8 (0x592390) を呼ぶ。同一メニュー内の描画順は子配列 index 順。メニュー横断順・3D シーンとの前後・UI の Z ステート/near-far は未確認。`[部分確定]`"}
値表: claims.tsv#5929-5937, targets.tsv

# v1052 — #227 最終残点（更新ラッパ・P+0x34・UI 描画順・globals・0x57E7C0・factory 欠番）

計測日: 2026-12-31。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
詳細解析: `/tmp/opencode/analysis/227_residuals_next3.md`（369 行）。

## 1. 0x707370 更新ラッパと NiNode

- `0x707370`: `vtable[+0x60](this, float, int)` → parent（`[this+0x1c]`）が非 0 なら `parent->vtable[+0x94]()`。NiNode（vtable `0xA7E38C`, RTTI `.?AVNiNode@@`）で `+0x60=0x70A0D0`、`+0x94=0x709EC0`。
- `0x70A0D0` は `0x47C930` で controller/effect を更新、`0x70C120` で `parent+0x64` と `local+0x30` から world `+0x64`（13 dword）を計算、子配列 `+0xB0/+0xB6` を再帰更新し bound `+0x20..+0x2C` を統合。`0x709EC0` は bound を再計算し parent `+0x94` へ伝播。
- `0x57E7C0` の呼出は `0x57EA06..0x57EA14` で `0x707370(node, 0.0f, 1)`（v1050 の `(node,1,0.0)` 表記を引数順で訂正）。

## 2. P+0x34 と TileText+0x50

- `P+0x34`: `0x578960` は `0x578B58` で 0、`0x577C10` は node 生成時 `0x57887A` で 1。render `0x592919` で読み `0x592921` で `TileText+0x50` へ転記（ctor `0x58FE0D` は 0 初期化）。
- 読み手は `0x58F9F9` のみ: class id `0x387`（TileText）かつ `+0x50!=0` なら plain text 幾何ブロック `0x58F9FF..0x58FA54` を skip（`jne 0x58FA59`）。複雑レイアウト node 生成フラグ。

## 3. UI 描画順・2D Z ステート

- `0x70B000` の call は `0x70B868`（NiNode dtor の子解放）と `0x72414A`（子 index 取得）のみ。
- UI 描画は frame loop `0x579CF0` → `0x57F170` → `0x58FBA0` → `0x58E870` で子配列 `+0xB0/+0xB6` を index 0..N-1 順に走査。TileText は `vtable+8` (`0x592390`)。
- 2D quad pass `0x40FA20` は `ZENABLE=0`・`ZWRITEENABLE=0`・`ALPHATESTENABLE=0xF` を設定し `0x40FC4B..0x40FC8D` で戻す。3D 側は `0x772CD0` 経由の Z 設定が多数。UI 最終 Z/near-far・メニュー横断順は未確認。

## 4. id90 globals と XML

- `0xB38F70..` は `0x419A70` が初期化する 8B の key/display 文字列ペア（`sMain/Main`、`sRace/Race`、`sShape/Shape` 等）。FormID ではなく `0x5C3110` が key 比較で `[RaceSexMenu+0x40..0x90]` の section root を返す。
- XML に `sMain` 等の tile name は無く、共通 template `race_template_pane`（`:247-275`、id 100、literal `user0=0`）だけ。`0x5C4340` が引数で id/user0 を上書き（`sMain=0`、他は `-1`→`0xB3B5D4` 連番）。

## 5. 0x57E7C0 呼出と factory 欠番

- `0x57E7C0` の直接呼出は 3 件（`0x5799AA` / `0x582100` / `0x582360`）。`0x582360` は frame loop `0x579CF0` の `0x579EC4` から `0x5821F0` 経由、`[menu+8]` state 2/5 のとき（`0x58231A..0x582320`）に render `0x57F170` の前（`0x579F39`）で呼ばれる。
- factory default 4 件: `0x405`(1029) は名前登録 `0x58A5FF` の `&BirthSignMenu;` のみ残存。`0x407`(1031)/`0x409`(1033)/`0x41A`(1050) は名前登録・factory target・XML パスすべて 0 件。欠番理由は未確認。

## 6. 未確認

- メニュー横断順・3D シーンとの前後・UI の最終 Z/near-far。
- 候補 tile の実行時 user0 連番の固定値、factory default 4 件の欠番理由、`0x57E7C0` の実行時毎フレーム確認。
