id: v1047
title: v1047 — #227 TileText 経路の静的確定（送り幅 3 項/2 項・justify・font 解決）と残点・#137 非再現の範囲
claim: TileText 経路の描画は v721 系で大半が確定済みで、今回 objdump 実読により 0x577120 の送り幅 3 項式・0x575FD4 の 2 項式・0x59243A の font 解決に既定フォールバックが無いこと・0x57674E の justify 分岐を確定した。残点は R1..R10 として整理し、0xFA6 は locus として旧未確定を閉じる。#137 左上彩色ブロックは根因修正が HEAD に到達済みで既知 2 機序の解消は静的に確定できるが、実機での非再現証明は実行観測が必要。
status: confirmed
kind: 確定
targets: 0x577120, 0x575fd4, 0x59243a, 0x57674e, 0xfa6, 0x576a30, 0x578b7a, 0x6ff8a0, 0x5825e4
evidence: 確定(命令), 確定(XML), 確定(コード), 部分確定, 未確定
created: 2026-12-29
split: none
claims:
  - {target: 0x577120, status: confirmed, text: "0x577120 の送り幅は 0x57715c..0x577173 で f2i((glyph[+0x24]==0 ? 0 : glyph[+0x30]+glyph[+0x2c]) + glyph[+0x24]) を [esi+0x24] に書く。同じ関数で 0x577188 が FontData+0x00 の行高を f2i して [esi+0x28] へ、0x57719c..0x5771a6 が font+0x30 を fchs して f2i し [esi+0x2c] へ入れる。`[確定(命令)]`"}
  - {target: 0x575fd4, status: hypothesis, text: "TileText layout 0x575B40 の累積幅は 0x575fd4..0x575fda で f2i(glyph[+0x30] + glyph[+0x24]) の 2 項式（+0x2c なし）。0x574B79 も同型。0x577120 の 3 項式とは別式で、TileText の計測と描画でどちらを使うかの接続は未確定。`[部分確定]`"}
  - {target: 0x59243a, status: hypothesis, text: "TileText render の font 解決は 0x59243a の push 0xfd3 → 0x588BD0 GetFloat → f2i(font-1.0) → 0x576A30 の 5 要素表 → [eax+edi*4]。未設定を既定 3 へ補正する分岐は無く、0.0→-1→表[-1](ds:0xB3A6B8=0) で NULL になる。出荷 race_sex_menu.xml の text 7 件中 3 件に font が無く、ローダ側既定注入の有無は未確定。`[部分確定]`"}
  - {target: 0x57674e, status: confirmed, text: "justify(0xFD1) は 0x57674e の cmp eax,4; jne で 4=right（offset=-width）、0x576763 の cmp eax,2; jne で 2=center（幅/2 を引く）を選び、それ以外（0,1,3,負,5+）は left(offset=0)。0xFD1 不在は GetFloat 0→f2i 0 で left。`[確定(命令)]`"}
  - {target: 0xfa6, status: confirmed, text: "trait 0xFA6 の名前は locus（docs/RE_EXE_REPORT.md:56、tmp/re/trait_reg.txt:35、/mnt/d/re/trait_names.tsv:125、v910_scroll_layout.md:13）。v721 A-7 の未登録は FUN_0058a1c0 に push 0xFA6 が無いことだけを見た誤認で、ここで閉じる。`[確定(命令)]`"}
  - {target: 0x576a30, status: hypothesis, text: "font 表の byte フラグ [table+0x14] は ctor 0x576556 が 0 初期化するのみで非 0 writer は 0x.. の走査範囲で 0 件。よって render 分岐 B は実質 ishtml>0 のみで成立する。`[部分確定]`"}
  - {target: 0x578b7a, status: hypothesis, text: "pagenum(0xFD7) は 0x578C10→0x578960 の node+0x18 に入り、0x578B7A でデクリメントされるスキップカウンタ。大小比較命令は 0 件。node vtable 0xA68A70 の RTTI は NiTList<class TextPage::FontManager*> で、フィールド解釈の不一致は部分確定。`[部分確定]`"}
  - {target: 0x6ff8a0, status: hypothesis, text: "TileText の描画出口は 0x590580（ノード構築）→0x6FF8A0（描画）。depth(0xFAB) は translate.y に -0.008*depth で入る別軸視差でソートキーではなく、子は vtable 0xA7E38C の +0x84=0x70AF00 で append される。TileText 自身は背景/子→自テキストの順。メニューバッチ横断の最終順と UI カメラ向きは未確定。`[部分確定]`"}
  - {target: 0x5825e4, status: confirmed, text: "clicked(0xFE1) は C++ 側では write-only で、push 0xFE1 は登録 1 + SetFloat 10 の 11 site、GetFloat は 0。値は fld1(1) 4 site / fldz(0) 4 site / [esi+0x98] 2 site。XML 側は add/sub の ±1 ステップのみで mul 0。`[確定(命令)][確定(XML)]`"}
値表: claims.tsv#5909-5917, targets.tsv

# v1047 — #227 TileText 経路の静的確定と残点・#137 非再現の範囲

計測日: 2026-12-29。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
参照正典: `tmp/re/v721_text_draw_canon.md`、`tmp/re/v724_font_table.md`、`tmp/re/v738_depth_apply.md`、`tmp/re/v739_render_reads.md`、`tmp/re/v742_residuals.md`、`tmp/re/v743_fontflag_mod1a.md`、`tmp/re/v746a_depth_order.md`、`tmp/re/v756_pagenum.md`、`tmp/re/v781_text_residuals.md`、`tmp/re/v793_racesex_click.md`、`tmp/re/v799_clicked_writers.md`、`tmp/re/v887_an_face_draw_scale.md`、`tmp/re/v664_label_color_and_scale.md`、`tmp/re/v690_disablefade_mouseover.md`、`docs/RE_EXE_REPORT.md:2174`。
逆アセンブル: `/tmp/opencode/objdump_text.txt`。記号: `[確定(命令)]` / `[確定(XML)]` / `[確定(コード)]` / `[部分確定]` / `[未確定]`。

---

## 1. 今回の実読で追加確定した点

### 1.1 0x577120 の送り幅は 3 項式（条件付き）

`0x577120`（CharData 寸法計算）の実命令（`577120..5771a6`）:

```text
577139: mov edi,[esi]
57713b: call 0x576a30              ; font table 取得
577140: fldz
577142: mov edx,[eax+edi*4]        ; FontData*
577149: mov edx,[edx+0x38]         ; glyph 配列 base
57715c: fcomp DWORD PTR [ecx+0x24] ; 左ベアリングと 0 比較
577166: fld DWORD PTR [ecx+0x30]
577169: fadd DWORD PTR [ecx+0x2c]
57716e: fldz                       ; (==0 の枝)
577170: fadd DWORD PTR [ecx+0x24]
577173: call 0x9828c0              ; f2i
57717a: mov [esi+0x24],eax         ; 送り幅
577188: fld DWORD PTR [ecx]        ; FontData+0x00 行高
57718a: call 0x9828c0
577191: mov [esi+0x28],eax
57719c: fld DWORD PTR [edx+0x30]   ; font+0x30
57719f: fchs
5771a1: call 0x9828c0
5771a6: mov [esi+0x2c],eax
```

- 式: `advance = f2i( (glyph[+0x24]==0 ? 0 : glyph[+0x30]+glyph[+0x2c]) + glyph[+0x24] )`。`[確定(命令)]`
- 行高 `f2i(FontData+0x00)`、下端 `f2i(-font+0x30)` も同一関数で確認。

### 1.2 0x575FD4 は 2 項式（別式）

`575fd4: fld DWORD PTR [eax+0x30]` / `575fd7: fadd DWORD PTR [eax+0x24]` / `575fda: call 0x9828c0` → `f2i(glyph[+0x30] + glyph[+0x24])`。`+0x2c` は加えない。`0x574B79` も同型（v724:439-448）。`0x577120` の 3 項式との適用範囲の接続は `[未確定]`。

### 1.3 0x59243A の font 解決に既定フォールバックは無い

- `0x59243a push 0xfd3` → `0x588bd0 GetFloat` → `fld1; fcom; ...`（`0x59244a..592455`）→ `f2i(font-1.0)` → `0x576A30` の 5 要素表 → `[eax+edi*4]`。
- 0.0 → -1 → `ds:0xB3A6B8`（0）で NULL。既定 3 への分岐は無い。
- 出荷 `race_sex_menu.xml` の `<text>` 7 件中 3 件（`race_name` L48、`button_text` L347、`toggle_value` L490）に `<font>` が無い。XML ローダ側が既定値を注入するかは `[未確定]`（R1）。

### 1.4 justify 分岐

`0x57674e cmp eax,4; jne 0x576763` → 4=right（`neg` width）、`0x576763 cmp eax,2; jne 0x57677d` → 2=center（`0x573D20` で幅取得し /2 して負へ）。それ以外（0,1,3,負,5+）は left(offset=0)。`0xFD1` 不在は 0.0→f2i 0→left。`[確定(命令)]`

---

## 2. 残点一覧（R1..R10）

```text
ID   残点                                              現状・次の一手
---- -------------------------------------------------- ------------------------------------------------------------
R1   font 未指定時の実挙動と既定フォント               GetFloat(0xFD3)=0 → -1 → table[-1]=NULL、フォールバック無し。XML ローダの既定注入有無が未確定
R2   送り幅 2 項式(0x575FD4) vs 3 項式(0x577120)       別式。TileText の計測と描画でどちらを使うかの接続が未確定
R3   font 表 +0x14 byte フラグの writer               ctor 0x576556 が 0 初期化のみ。非 0 writer は走査範囲で 0 件
R4   メニュー全体の描画順・UI カメラ向き               TileText 自身は背景/子→本文。バッチ横断の最終順と 0x6FF8A0 本体は未読
R5   0xFD7 pagenum node の意味と RTTI 不一致          vtable 0xA68A70 の RTTI NiTList<TextPage::FontManager*> と解釈が一致しない
R6   色正規化の厳密式                                 0x592553..0x592613 の x87 出力・premultiply の意味は部分確定
R7   0x58CEB0/0x58CA00 の +0x1A 読み手の最終形        +0x1A は bIsNum と訂正済み、差分比較との相互作用が残る
R8   周辺の未読残点                                    ctor+0x18 read、0x9854C0 引数順、0x401E60 契約、0x57D7A0 px 単位、0x58BEE0 arg=1、0x5B0E70/0x5BACB0 等
R9   0xFA6 旧未登録の扱い                              locus で確定。閉じる
R10  メニュー操作側の残点 (v793..v799)                 id 10/90/98 分岐詳細、clicked 書込 2 site の [esi+0x98]、class factory default 4 件
```

---

## 3. #137（左上彩色ブロック）の非再現確認の範囲

- 「左上彩色ブロック #137」の実体は tsumugi `#34`（`ai-todo:#156`）系統。`tsumugi 137` は別タスク（archived な RE タスク）で無関係。
- 根因修正 `8c35a1c8`→merge `a2f4ded2` は HEAD の祖先（`git merge-base --is-ancestor` exit 0）。現行 `app/src/main/cpp/ui/text_renderer.cpp:81-84` に `enableTextBlending()`（`glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)`）があり、`:422-435` の `renderText` 両オーバーロード先頭で呼ぶ。もう 1 機序 `UICharacterCreation` の `size=(0,0)` は `ui_character_creation.h:35-43` の `setScreenSize(w,h)` と `renderer.cpp:1243` の呼出で解消。`[確定(コード)]`
- ただし「実機・実 APK で 1 フレームも再現しない」ことの証明は実行観測（`pm clear` 後 3 run、タイトル/chargen/ゲーム内/ポーズメニューのスクショと GL_BLEND 状態確認）が必要。修正前もフレームによって消える GL 状態依存であり（`STATE.md:4329`）、静的読解だけでは全描画パス・全フレームの GL 状態を網羅できない。`[未確定(実機)]`

---

## 4. 停止条件・未確認

- 停止条件: 該当なし（静的 RE の新規確定と残点整理まで完了）。
- 未確認: 上記 R1..R10、#137 の実機非再現。実装変更は本 canon の範囲外。
