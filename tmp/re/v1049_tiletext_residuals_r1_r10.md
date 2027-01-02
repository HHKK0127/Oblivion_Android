id: v1049
title: v1049 — #227 TileText 残点 R1〜R8・R10 の追加確定（font未設定OOB・送り式・fontフラグwriter・色式・clicked訂正）
claim: 追加の objdump 実読で、XML ローダは <font> 未指定時に 0xFD3 を注入せず font 解決は [singleton-4] OOB を読むこと、plain 描画送りは 0x573F10 の 3 項式で 2 項式は折返し幅計測専用、font 表 +0x14 writer は new/old fonts の 2 件、色正規化は R/G/B/A 各 /255、clicked 書込は全て 1.0/0.0 で [esi+0x98] は Tile* であることを確定した。v724/v781/v799 の誤読を訂正する。
status: confirmed
kind: 確定
targets: 0x58cf40, 0x59247f, 0x573f10, 0x586bf4, 0xa68a70, 0x592553, 0x588bac, 0x9854c0, 0x401e60, 0x58bee0, 0x5825e4, 0x588794
evidence: 確定(命令), 部分確定, 未確認
created: 2026-12-30
split: none
claims:
  - {target: 0x58cf40, status: confirmed, text: "メニュー XML ロード経路 0x590420→0x58DBD0→0x590330→0x58CF40 は <font> 未指定時に trait 0xFD3 を注入しない。0x58CF40 は存在する type 0x32 ノードだけを 0x58B220→0x58CA00/0x58CA50 で適用し、TileText ctor 0x58FD90・trait slot ctor 0x589DF0 にも既定値テーブルは無い。`[確定(命令)]`"}
  - {target: 0x59247f, status: confirmed, text: "TileText render の font 未設定は GetFloat(0xFD3)=0 → f2i(0-1.0)=-1 → 0x59247F mov ebp,[eax+edi*4] で eax (0x576A30 が返す 0x18B heap singleton) の 4B 手前 [singleton-4] を読む OOB。旧 v724 の ds:0xB3A6B8 は base の取り違え。実行時の OOB 先の値は未確定。`[確定(命令)]`"}
  - {target: 0x573f10, status: confirmed, text: "plain 経路の実グリフ送りは 0x573F10 で、入口 +0x2c 加算 (0x573F14..0x573F1B) + 出口 +0x24 + (+0x24!=0 なら +0x30) 加算 (0x5741CA..0x5741E8)。ink あり文字では 3 項式で 0x577120 と同式。0x575FD4 の 2 項式 (+0x30 + +0x24) は 0x575B40 の折返し幅計測専用。`[確定(命令)]`"}
  - {target: 0x586bf4, status: confirmed, text: "font 表 +0x14 byte フラグの非 0 writer は 0x586BF4 mov BYTE [eax+0x14],1 (文字列 'new fonts' 一致時) と 0x586C2C mov BYTE [eax+0x14],0 ('old fonts' 一致時) の 2 件のみ。0x5926B3 の分岐 B は ishtml>0 に加えこのフラグで発動する。`[確定(命令)]`"}
  - {target: 0xa68a70, status: hypothesis, text: "pagenum(0xFD7) を運ぶ layout node は 0x1C B で、+0x10=wrapwidth(P+0x1c)、+0x14=wraplimit(P+0x20)、+0x18=pagenum(P+0x24)、vtable 0xA68A70 (RTTI は NiTList<TextPage::FontManager*>、slots 0x575780/0x46C0D0/0x573D00)。RTTI 名とフィールド意味の不一致は残る。`[部分確定]`"}
  - {target: 0x592553, status: confirmed, text: "TileText 色正規化 0x592553..0x592613 の 4 出力は R/255, G/255, B/255, A/255 (alpha 未設定は 255→1.0、alpha==0 は 0 で分岐、0 チャネルは除算省略)。P への転記は P+0x08=R/255, P+0x0C=G/255, P+0x10=B/255, P+0x14=A/255。v781 の out1=255.0 は esp オフセット誤りで撤回。`[確定(命令)]`"}
  - {target: 0x588bac, status: confirmed, text: "trait slot +0x1A は bIsNum。ctor 0x589E8E と SetFloat 0x58CA06 が 1、SetString 0x58CA88 が 0 を書き、確定読み手は 0x588B80 内の 0x588BAC cmp BYTE [edx+0x1A],0 のみ (bIsNum!=0 || value(+4)!=0 で true)。SetString は旧 +0x1A を bl に退避し数値→文字列変換時に強制更新する。`[確定(命令)]`"}
  - {target: 0x9854c0, status: confirmed, text: "0x9854C0 は memmove(dst,src,len) ([ebp+8]=dst, [ebp+0xc]=src, [ebp+0x10]=len、overlap 判定と前方/後方 rep movsd)。0x576068 は memmove(ebp+2, ebp, len) の 2B 右シフト後に '-' と LF を置く。`[確定(命令)]`"}
  - {target: 0x401e60, status: confirmed, text: "0x401E60 は pool 0xB02020 の realloc ラッパで、第2引数は新サイズ (バイト)。最低 8B かつ pool ブロック単位へ切り上げ、0x401AA0 で確保→0x9812C0 で min(old,new) コピー→0x401D40 で旧解放。`[確定(命令)]`"}
  - {target: 0x58bee0, status: confirmed, text: "0x58BEE0(slot, force) の arg は force フラグ。値が旧値と等しく 0x589770()==0 のとき arg=0 なら 0x58C93B へスキップ、arg=1 なら 0x58C8F8 の適用処理を実行する。`[確定(命令)]`"}
  - {target: 0x5825e4, status: confirmed, text: "0x5825E4/0x5825FA は [esi+0x98] (Tile*) を this として SetFloat(0xFE1) に 1.0→0.0 を書く (push ecx はスロット確保で fstp [esp] が値に置換)。[esi+0x98] は float 値ではなく tile ポインタ。C++ の clicked 書込 10 site は全て 1.0/0.0。`[確定(命令)]`"}
  - {target: 0x588794, status: confirmed, text: "class factory 0x587D20 の default 4 件 (id 1029/1031/1033/1050) は 0x588794 で文字列 'Unknown menu class!' を 0x4A7A60 に出し、xor eax,eax で NULL を返す。`[確定(命令)]`"}
値表: claims.tsv#5914-5925, targets.tsv

# v1049 — #227 TileText 残点 R1〜R8・R10 の追加確定

計測日: 2026-12-30。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
逆アセンブル: `/tmp/opencode/objdump_text.txt`。参照: `tmp/re/v1047_tiletext_menu_residuals.md`、`v721_text_draw_canon.md`、`v724_font_table.md`、`v743_fontflag_mod1a.md`、`v781_text_residuals.md`、`v793_racesex_click.md`、`v799_clicked_writers.md`、`v756_pagenum.md`。詳細解析: `/tmp/opencode/analysis/227_residuals_next.md`。

## 1. R1 font 未指定

- XML ロード経路 `0x590420→0x58DBD0→0x590330→0x58CF40` は存在する type `0x32` ノードだけを適用し、`<font>` 不在でも trait `0xFD3` を注入しない。TileText ctor `0x58FD90`・trait slot ctor `0x589DF0` にも既定値テーブル無し。`[確定(命令)]`
- よって未指定時は `GetFloat(0xFD3)=0 → f2i(0-1.0)=-1`。`0x59247F mov ebp,[eax+edi*4]` は `eax = 0x576A30()`（0x18B heap singleton）の `[singleton-4]` を読む OOB。旧 v724 の `ds:0xB3A6B8` は base 取り違え。OOB 先の実行時値は未確定。`[確定(命令)]`

## 2. R2・R3 送り式と font フラグ

- plain 描画の実送りは `0x573F10`（入口 `+0x2c` 加算、出口 `+0x24`、`+0x24!=0` なら `+0x30`）で 3 項式。`0x575FD4` の 2 項式は `0x575B40` の折返し幅計測専用。`[確定(命令)]`
- font 表 `+0x14` byte フラグの writer は `0x586BF4` (=1, `"new fonts"`) と `0x586C2C` (=0, `"old fonts"`) の 2 件を発見。`[確定(命令)]`

## 3. R4・R5 描画出口と pagenum node

- `0x6FF8A0` は描画でなく `0x6FF570` による文字列リスト append 補助。`[確定(参照)]`
- `0xFD7` node は `+0x10=wrapwidth`、`+0x14=wraplimit`、`+0x18=pagenum` を確定。vtable `0xA68A70` の 3 slot と RTTI `NiTList<FontManager*>` の不一致は継続。`[部分確定]`

## 4. R6・R7 色式と bIsNum

- 色正規化出力は `(R/255, G/255, B/255, A/255)`。`P+0x08..P+0x14` へ転記。v781 の `out1=255.0` は esp ずれで撤回。`[確定(命令)]`
- `+0x1A` は `bIsNum`（ctor/SetFloat=1、SetString=0、読み手は `0x588BAC` の判定のみ）。`[確定(命令)]`

## 5. R8・R10 周辺とメニュー操作

- `0x9854C0=memmove(dst,src,len)`、`0x401E60=realloc(pool,old,newSize)`、`0x58BEE0 arg=1 は強制適用`。`[確定(命令)]`
- `0x5B0E70=LockPickMenu`、`0x5BACB0=MapMenu`。`[確定(参照)]`
- `clicked` writer の `[esi+0x98]` は `Tile*` で、1.0→0.0 パルス（v799 の `[esi+0x98]` を float 値とする記述を訂正）。`0x580xxx` 6 site は XInput/ゲームパッド経路。factory default 4 件は `"Unknown menu class!"` を出して NULL 返却。`[確定(命令)]`

## 6. 未確認

- OOB `[singleton-4]` の実行時値、port の wrap 計測式と実機折返し比較。
- メニューバッチ横断の最終描画順・UI カメラ向き、RTTI 不一致の意味、P+0x2C 書込 site。
- ctor+0x18 の読み手、0x57D7A0 の他 37 呼出単位、id90 全 block、XInput 11 以降、factory default 4 件の欠番理由。
