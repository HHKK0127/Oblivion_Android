id: v911
title: v911 — scroll slider（bar / marker / roller の trait、drag 換算、height 供給、user7 xref）
claim: XML 正典: tools/BSAFileExtractor/extracted/menus/book_menu.xml（md5 df24acaa2a0724482e538e574b7b3833、475 行）、include 先 menus/prefabs/vertical_scroll.xml（md5 ebd9690
status: confirmed
kind: 確定
targets: 0x595c70, 0xFB5, 0xFCA, 0x588bd0, 0x595C00, 0x595cd0, 0x9828c0, 0x578813, 0x595DA0, 0x58C5EB, 0x595BE0, 0x7fffffff
evidence: 確定(命令), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x595c70, status: hypothesis, text: "2. `0x595c70` と `0x595cd0` のドラッグ経路を読み、px → value の換算、クランプ（min/max）、つまみ外クリックの jump 処理を命令で示す。Lane B の `Δpx × range / 501` と `marker.user8 = 501/range` を検算する（定数 501 の出所、user8 の計算元）。"}
  - {target: 0x578813, status: hypothesis, text: "5. 追加: scroll の `<hr>` は `0x578813` で改行 +2（`<p>` と同じ、改ページなし）。`max = text.height - window.height + 30` の陰性対照に `<hr>` の行高押し上げ分（2 行 × 行高）が正しく乗ることを数値で含める。"}
  - {target: 0xA2FAA0, status: hypothesis, text: "0xA2FAA0 = double 0.5              ; cursorY 式の半分"}
  - {target: 0xA6B1F0, status: hypothesis, text: "0xA6B1F0 = float  -1000000000.0    ; drag の accumulator reset sentinel (-1e9)"}
  - {target: 0xA2F948, status: hypothesis, text: "0xA2F948 = float  1.0              ; BookMenu.user0 == &false; (Scroll) 判定"}
  - {target: 0xA53954, status: hypothesis, text: "0xA53954 = float  -2.0             ; book 分岐 solo"}
  - {target: 0xA379B4, status: hypothesis, text: "0xA379B4 = float  2.0              ; &true;"}
  - {target: 0xA6B328, status: hypothesis, text: "0xA6B328 = float  -99999.0         ; 596020 の user6 reset pulse"}
  - {target: 0xA6B324, status: hypothesis, text: "0xA6B324 = float  80.0             ; 別クラスの初期化値（BookMenu 非使用）"}
  - {target: 0xA6A4A0, status: hypothesis, text: "0xA6A4A0 = \"height\"  (0xFCA の名前登録 0x58AB1C)"}
  - {target: 0xA6A388, status: hypothesis, text: "0xA6A388 = \"user7\"   (0xFB5 の名前登録 0x58ACF8)"}
  - {target: 0xA68A94, status: hypothesis, text: "0xA68A94 = \"/FONT\", 0xA68A9C = \"HR\", 0xA61EB4 = \"P\", 0xA68AA0 = \"BR\""}
  - {target: 0xA6B334, status: hypothesis, text: "- BookMenu vtable `0xA6B334`（ctor `0x595BE0` が `mov [esi],0xA6B334`）:"}
  - {target: 0x595C40, status: hypothesis, text: "slot0  0x595C40 (scalar deleting dtor)"}
  - {target: 0x595C00, status: hypothesis, text: "slot1  0x595C00 (id→ptr キャッシュ: 0xB→[esi+0x28]=bar, 0xC→[esi+0x2C]=marker)"}
  - {target: 0x595C70, status: hypothesis, text: "slot2  0x595C70 (drag start)"}
  - {target: 0x595FC0, status: hypothesis, text: "slot3  0x595FC0 (event 0x1F/0x20)"}
  - {target: 0x595CD0, status: hypothesis, text: "slot8  0x595CD0 (drag update)"}
  - {target: 0x595DA0, status: hypothesis, text: "slot10 0x595DA0 (tick: ホイール pulse / 変化検知)"}
  - {target: 0x595FA0, status: hypothesis, text: "slot12 0x595FA0 (event 0x20)"}
  - {target: 0x595C30, status: hypothesis, text: "slot13 0x595C30 (ret 0x402)"}
  - {target: 0x725DA0, status: hypothesis, text: "slot14 0x725DA0"}
  - {target: 0x595C00, status: hypothesis, text: "- `<include>` なし。`id` が無いので BookMenu C++ から参照できない（`0x595C00` は id 11/12 のみ）。`[確定(命令)]`＋`[部分確定]`"}
  - {target: 0x595DA0, status: hypothesis, text: "手動/ホイール     user9        down.clicked-up.clicked（:368-372） marker.user10 が copy（:157）／marker.user9 は wheel pulse 0x595DA0"}
  - {target: 0xA379B4, status: hypothesis, text: "- `&false;=1.0` / `&true;=2.0`（v910 §0、`0xA379B4=2.0`）。`[部分確定]`"}
  - {target: 0x595C70, status: hypothesis, text: "### 2. drag 経路（`0x595C70` / `0x595CD0`）"}
  - {target: 0x595C70, status: hypothesis, text: "#### 2-a. 入口条件と slot2 `0x595C70`（drag start offset）"}
  - {target: 0xc, status: hypothesis, text: "595c73  cmp DWORD PTR [esp+0xc],0xc    ; 先頭 stack 引数（sub esp,8 後）== 0xC = marker id 12 のときだけ"}
  - {target: 0x595cc0, status: hypothesis, text: "595c7b  jne 0x595cc0"}
  - {target: 0x582160, status: hypothesis, text: "595c82  call 0x582160                  ; InterfaceManager 取得 (push 0,1)"}
  - {target: 0x57d7f0, status: hypothesis, text: "595c8c  call 0x57d7f0                  ; 仮想画面高 H（globals 0xb06c4c/0xb06c50 の比×1280.0、0 時 960.0）"}
  - {target: 0xa2faa0, status: hypothesis, text: "595c9a  fmul QWORD [0xa2faa0]          ; * 0.5"}
  - {target: 0x28, status: hypothesis, text: "595ca0  fadd DWORD [edi+0x28]          ; + InterfaceManager.cursorY（0x57f490 が input から複写）"}
  - {target: 0x8, status: hypothesis, text: "595ca3  fsubr QWORD [esp+0x8]          ; H - (0.5H + cursorY) = 0.5H - cursorY"}
  - {target: 0x9828c0, status: hypothesis, text: "595ca7  call 0x9828c0                  ; ftol（cvttsd2si、切り捨て）→ cursorY(int)"}
  - {target: 0x2c, status: hypothesis, text: "595cac  mov ecx,[esi+0x2c]             ; marker（[+0x2c] は 0x595C00 が id 0xC で格納）"}
  - {target: 0x588cf0, status: hypothesis, text: "595cb3  call 0x588cf0                  ; absY(marker)"}
  - {target: 0x14, status: hypothesis, text: "595cb8  fisub [esp+0x14]               ; absY(marker) - cursorY"}
  - {target: 0x38, status: hypothesis, text: "595cbd  fstp DWORD [esi+0x38]          ; drag offset を保存"}
  - {target: 0xC, status: hypothesis, text: "- 入口条件の 0xC はイベントコードではなく要素 id 12（`0x595C00`: `sub eax,0xB` で `[ecx+0x28]`=arg1、さらに `sub eax,1` で `[ecx+0x2c]`=arg1。bar id=11、marker id=12）。v910 の「arg1==0xC」は stack 引数位置の表記揺れで、実体は先頭 stack 引数。`[確定(命令)]`"}
  - {target: 0x595CD0, status: hypothesis, text: "#### 2-b. slot8 `0x595CD0`（drag update・px→value・書込）"}
  - {target: 0xc, status: hypothesis, text: "595cd3  cmp [esp+0xc],0xc ; jne 595d91        ; marker id 12 のときだけ"}
  - {target: 0x582160, status: hypothesis, text: "595ce6  call 0x582160 ; 595cf0..595d0b        ; 2-a と同じ cursorY(int) を再計算"}
  - {target: 0x38, status: hypothesis, text: "595d10  fld [esi+0x38] ; 595d1a fiadd [esp+0x14] ; fstp [esp+0x8]"}
  - {target: 0x28, status: hypothesis, text: "595d13  mov ecx,[esi+0x28]                    ; bar"}
  - {target: 0x588cf0, status: hypothesis, text: "595d22  call 0x588cf0                         ; absY(bar)"}
  - {target: 0x8, status: hypothesis, text: "595d27  fsubr [esp+0x8]                       ; desiredMarkerOffset = newOffset - absY(bar)"}
  - {target: 0x2c, status: hypothesis, text: "595d2b  mov ecx,[esi+0x2c]                    ; marker"}
  - {target: 0xfb6, status: hypothesis, text: "595d2e  push 0xfb6 ; 595d37 call 0x588bd0     ; GetFloat(marker, user8)"}
  - {target: 0x8, status: hypothesis, text: "595d3c  fdivr [esp+0x8]                       ; value = desiredMarkerOffset / marker.user8"}
  - {target: 0x18, status: hypothesis, text: "595d44  fstp DWORD [esp+0x18]                 ; float 保存"}
  - {target: 0xa6b1f0, status: hypothesis, text: "595d48  fld DWORD [0xa6b1f0]                  ; -1e9"}
  - {target: 0xfb3, status: hypothesis, text: "595d4e..595d56 SetFloat(bar, 0xfb3=user5, -1e9)"}
  - {target: 0x14, status: hypothesis, text: "595d5b  fld [esp+0x14] ; 595d5f call 0x9828c0 ; ftol(切り捨て) → int"}
  - {target: 0x14, status: hypothesis, text: "595d64  mov [esp+0x14],eax ; 595d68 fild      ; int→float"}
  - {target: 0xfb3, status: hypothesis, text: "595d6c..595d78 SetFloat(bar, 0xfb3=user5, trunc(value))"}
  - {target: 0xfb3, status: hypothesis, text: "595d7d  fldz ; 595d7f..595d8b SetFloat(bar, 0xfb3=user5, 0.0)"}
  - {target: 0x588BD0, status: hypothesis, text: "- 換算式: `value = (cursorY + dragOffset - absY(bar)) / user8`。まばたきの増分は `Δvalue = ΔcursorY / user8`。`user8` は `0x588BD0(marker, 0xFB6)` の戻り float。`[確定(命令)]`"}
  - {target: 0x9828C0, status: hypothesis, text: "- この関数内に clamp の比較/分岐は無い（`[確定(命令)(negative)]`）。`value` は `0x9828C0` で切り捨て整数化した後、bar.user5 に 3 回書くだけ。"}
  - {target: 0x58C5C3, status: hypothesis, text: "- 上限制限 `min: parent.user2 - parent.user1`（`:145-148`）→ 演算子 `0x58C5C3`"}
  - {target: 0x58C5EB, status: hypothesis, text: "- 下限制限 `max: 0`（`:149`）→ 演算子 `0x58C5EB`"}
  - {target: 0x58C5EB, status: hypothesis, text: "- range 自身 `_scrollable_range = max(user2 - user1, 0)`（`:40-44`）も `0x58C5EB`"}
  - {target: 0x58C427, status: hypothesis, text: "- 加算/減算/乗算は `0x58C427` (add) / `0x58C438` (sub) / `0x58C449` (mul)"}
  - {target: 0x595C00, status: hypothesis, text: "- つまみ外クリックの jump 処理: 専用 C++ ハンドラなし。`vertical_scroll_topside` / `vertical_scroll_bottomside` は `target=true`・`id=&generic;` の rect（prefab:47-76）で、clicked が立つと `_value_scrolled_to` の第 2 項 `(bottomside.clicked - topside.clicked) * parent().user4`（`:133-137`）が `±1 × 588` を加算する。BookMenu の `0x595C00` は id 0xB/0xC しか受けない。`[確定(命令)]`（C++ 側の受け口が無いこと）＋`[部分確定]`（clicked→式評価の配線は既存 canon）"}
  - {target: 0x9828C0, status: hypothesis, text: "- 検算上の注意: `bar.user5` に入る値は `0x9828C0` で切り捨てた整数（`0x595D68` で fild して float 化）なので、微小 drag でも 1 px で約 4.286e6 単位飛ぶのは v910 の計算どおり。`[確定(命令)]`"}
  - {target: 0x58AB1C, status: hypothesis, text: "- XML の `height` 属性名は `0x58AB1C` で trait `0xFCA` に名前登録されている（`push 0xfca; push 0xa6a4a0(\"height\"); call 0x58a0a0`）。したがって 148 は XML 評価で tile の `0xFCA` に入る。`[確定(命令)]`＋`[部分確定]`"}
  - {target: 0x595BE0, status: hypothesis, text: "- BookMenu の C++ コード（`0x595BE0`〜`0x5964xx`）に `push 0xfca` は 0 件、roller への参照（id や直接ポインタ）も 0 件（`0x5962C0` が必須チェックするのは `[ebx+0x28]`=bar と `[ebx+0x2c]`=marker のみ）。`[確定(命令)(negative)]`"}
  - {target: 0xfb5, status: hypothesis, text: "- 即値 `push 0xfb5` は exe 全体で **110 件**。うち BookMenu のコード帯（`0x595BE0`〜`0x596500`）は **2 件**で、いずれも `0x595DA0`（tick, slot10）内の `0x588BD0`（GetFloat, read）:"}
  - {target: 0xfb5, status: hypothesis, text: "595dd6  push 0xfb5 ; call 0x588bd0   ; GetFloat([esi+0x28]=bar, user7) → 0x9828c0 で int 化し [esp+0xc] に保存"}
  - {target: 0xfb5, status: hypothesis, text: "595e39  push 0xfb5 ; call 0x588bd0   ; 同じく GetFloat(bar, user7)。0x595e32 fild [esp+0xc] と fucompp 比較"}
  - {target: 0x595f20, status: hypothesis, text: "595e4b  fucompp ; 595e52 jnp 0x595f20 ; 変化が無ければ終了。変化時のみ [vtable+0x14] と 0x57d730 を呼ぶ"}
  - {target: 0xfb5, status: hypothesis, text: "- BookMenu 以外の `push 0xfb5` の内訳（読者全数確認のため分類）:"}
  - {target: 0x58ACF8, status: hypothesis, text: "- `0x58ACF8`: `0x58A0A0` による trait 名登録 `\"user7\"(0xA6A388) ↔ 0xFB5`。値 read ではない。`[確定(命令)]`"}
  - {target: 0x5935D6, status: hypothesis, text: "- `0x5935D6`, `0x593641`: 別クラス `0x5935C0`（vtable は `0x5934F0` と同居する Alchemy 系。BookMenu vtable `0xA6B334` ではない）の tick。`[部分確定]`"}
  - {target: 0x595A33, status: hypothesis, text: "- `0x595A33`, `0x595A45`, `0x595A5B`, `0x595A71`, `0x595A87`: 別クラス `0x595A20`（vtable `0xA6B2C8` 系。BookMenu ではない）が 5 個の bar オブジェクトの user7 を読む。`[部分確定]`"}
  - {target: 0x595DA0, status: hypothesis, text: "- 結論: `book_scroll_bar.user7` の読み手は XML の `book_scroll_text.y = -bar.user7`（`book_menu.xml:418`）が唯一の座標消費者で、exe では BookMenu tick `0x595DA0` の変化検知（`0x595DD6`/`0x595E39`）だけが読む。これ以外の使用は無い（`book_scroll_pane.y` の `vertical_scroll` 参照は別名で未解決）。`[部分確定]`"}
  - {target: 0x98262D, status: hypothesis, text: "5787bd..5787d4  0x98262D(str, \"BR\"=0xa68aa0) 一致 → 5787cf [esp+0x18] += 1   ; <br> は改行 +1"}
  - {target: 0x98262D, status: hypothesis, text: "5787d9..5787f0  0x98262D(str, \"P\" =0xa61eb4) 一致 → 5787eb [esp+0x18] += 2   ; <p> は改行 +2"}
  - {target: 0x98262D, status: hypothesis, text: "5787f5..578805  0x98262D(str, \"HR\"=0xa68a9c) 一致 →"}
  - {target: 0xc, status: hypothesis, text: "578807  mov edx,[ebp+0xc]"}
  - {target: 0x20, status: hypothesis, text: "57880a  cmp DWORD PTR [edx+0x20],0x7fffffff"}
  - {target: 0x57881d, status: hypothesis, text: "578811  jne 0x57881d                  ; != INT_MAX のときだけ改ページ"}
  - {target: 0x18, status: hypothesis, text: "578813  add DWORD PTR [esp+0x18],0x2  ; == INT_MAX のときは改行 +2（<p> と同じ、改ページなし）"}
  - {target: 0x577df8, status: hypothesis, text: "578818  jmp 0x577df8"}
  - {target: 0x34, status: hypothesis, text: "57881d  mov BYTE PTR [esp+0x34],1      ; 改ページフラグ"}
  - {target: 0x18, status: hypothesis, text: "578822  mov DWORD PTR [esp+0x18],ebx   ; 保留改行 0"}
  - {target: 0x7fffffff, status: hypothesis, text: "- scroll の `book_scroll_text` は `ishtml=true`（`book_menu.xml:413`）で `wraplimit` は未設定→ `0x7fffffff`（INT_MAX）に正規化される経路（v910 §3）。したがって `[edx+0x20]==0x7fffffff` 側に落ち、`0x578813` で改行が **+2** される（`<p>` と同じ）。`[部分確定]`"}
  - {target: 0xB12E08, status: hypothesis, text: "- 行高は book の実測で 35 design（`0xB12E08[font]` 表 `{35,35,30,60,60}`、v900/v908）。したがって `<hr>` 1 個は論理行を 2 本増やし、`text.height` を **+2×35 = +70 design** 押し上げる（行送りは 35。`user7=32` ではない）。`[確定(命令)]`（分岐）＋`[部分確定]`（+70 の算術）"}
  - {target: 0x578813, status: hypothesis, text: "<hr> の寄与 = 2 行 × 35 = +70 design（0x578813 の改行 +2、行高 35）"}
  - {target: 0x1C162, status: hypothesis, text: "- 参考（別例: 短い実測 `0x1C162` は論理 19 行、v900）: `<hr>` 1 個で 19+2=21 行、`height=21×35=735`、`max=735-623+30=142>0`、max 時の最終行下端は同じく `167+593=760`（紙下端 751 に対し +9、window 下端 790 に対し 30 余裕）。`[部分確定]`（v900 の行数は既存 canon、`<hr>` を合成した算術）"}
  - {target: 0x58c5eb, status: hypothesis, text: "bar.user7 = clamp 下限 0（vertical_scroll.xml:149 の max 0、演算子 0x58c5eb）"}
  - {target: 0xfca, status: hypothesis, text: "- **条件1（roller.height が 209 でない場合、供給元を書いて止まる）: 該当（停止）**。`book_scroll_roller.height` は `book_menu.xml:313` のリテラル **148**。計算式・上書き・C++ 書き込み（BookMenu 帯に `push 0xfca` 0 件）・テクスチャ寸法（2048×256）のいずれにも 209 は無い。209 の由来は推測せず、供給元 `book_menu.xml:313` を示して停止する。"}
  - {target: 0x595c70, status: hypothesis, text: "- **条件2（0x595c70 の換算が 501 以外の定数を使う場合、その値と根拠を書いて止まる）: 不発**。`0x595c70` は drag offset の計算のみで、値換算の定数は持たない（ファイル内即値は `0xC` の id 判定と `0.5` の cursorY 換算 `0xA2FAA0`）。値換算は `0x595cd0` の `fdivr`（除数 `marker.user8`、即値定数なし、sentinel `-1e9`=`0xA6B1F0`）。501 は exe の定数ではなく XML 式の `bar.height - marker.height = 543 - 42`（`book_menu.xml:346-349` / `vertical_scroll.xml:115`）から出る幾何値。Lane B の `Δpx × range / 501`、`user8 = 501/range` は一致。"}
  - {target: 0x578813, status: hypothesis, text: "- `<hr>` の `0x578813` 分岐が scroll text の実行経路に実際に通るか（v910 の ishtml 分岐 B との接続）は、既存 canon と命令の整合のみで、実機観測は未実施。`[部分確定]`"}
  - {target: 0x57d7f0, status: hypothesis, text: "- `0x57d7f0` が返す「仮想高 H」の実動作値（globals 0xb06c4c/0xb06c50 の実行時値）と、`InterfaceManager+0x28` のカーソル座標系は命令と既存 canon の範囲。`[部分確定]`"}
  - {target: 0x1C162, status: hypothesis, text: "3. `<hr>` の +2 行（+70 design）と `max` の +70 を、実 BOOK データ（`0x1C162` 等）で実測行数に当てて oracle と突合する。"}
値表: claims.tsv#46543-46638, targets.tsv

# v911 — scroll slider（bar / marker / roller の trait、drag 換算、height 供給、user7 xref）

計測日: 2026-12-15。レーン C（RE 専任。`app/` 編集なし・端末なし・commit なし）。

## 質問

1. `book_scroll_bar` / `book_scroll_marker`（実名 `vertical_scroll_marker`）/ `book_scroll_roller` の全 trait を XML 行番号付きで列挙し、min / max / step / jump / user1..user9 の割り当てを表にする。
2. `0x595c70` と `0x595cd0` のドラッグ経路を読み、px → value の換算、クランプ（min/max）、つまみ外クリックの jump 処理を命令で示す。Lane B の `Δpx × range / 501` と `marker.user8 = 501/range` を検算する（定数 501 の出所、user8 の計算元）。
3. `roller.height` の供給元を読む（209 がどこから来るか: XML の height 値か、計算か）。thumb（marker）の大きさとの関係も。
4. `bar.user7` の読み手を全数挙げ、`text.y = -bar.user7` 以外に使われていないことを示す（xref を全部）。
5. 追加: scroll の `<hr>` は `0x578813` で改行 +2（`<p>` と同じ、改ページなし）。`max = text.height - window.height + 30` の陰性対照に `<hr>` の行高押し上げ分（2 行 × 行高）が正しく乗ることを数値で含める。

## 事実

### 0. 正典・検体・定数

- XML 正典: `tools/BSAFileExtractor/extracted/menus/book_menu.xml`（md5 `df24acaa2a0724482e538e574b7b3833`、475 行）、include 先 `menus/prefabs/vertical_scroll.xml`（md5 `ebd9690769a84663261e369c1cff3d05`、160 行）。`[部分確定]`（XML 実読）
- exe: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、逆アセンブル `/mnt/d/re/objdump_text.txt`。`[確定(命令)]`
- 参照定数（PE 実読、VA→file offset 変換で取得）:

```text
0xA2FAA0 = double 0.5              ; cursorY 式の半分
0xA6B1F0 = float  -1000000000.0    ; drag の accumulator reset sentinel (-1e9)
0xA2F948 = float  1.0              ; BookMenu.user0 == &false; (Scroll) 判定
0xA53954 = float  -2.0             ; book 分岐 solo
0xA379B4 = float  2.0              ; &true;
0xA6B328 = float  -99999.0         ; 596020 の user6 reset pulse
0xA6B324 = float  80.0             ; 別クラスの初期化値（BookMenu 非使用）
0xA6A4A0 = "height"  (0xFCA の名前登録 0x58AB1C)
0xA6A388 = "user7"   (0xFB5 の名前登録 0x58ACF8)
0xA68A94 = "/FONT", 0xA68A9C = "HR", 0xA61EB4 = "P", 0xA68AA0 = "BR"
```

- BookMenu vtable `0xA6B334`（ctor `0x595BE0` が `mov [esi],0xA6B334`）:

```text
slot0  0x595C40 (scalar deleting dtor)
slot1  0x595C00 (id→ptr キャッシュ: 0xB→[esi+0x28]=bar, 0xC→[esi+0x2C]=marker)
slot2  0x595C70 (drag start)
slot3  0x595FC0 (event 0x1F/0x20)
slot8  0x595CD0 (drag update)
slot10 0x595DA0 (tick: ホイール pulse / 変化検知)
slot12 0x595FA0 (event 0x20)
slot13 0x595C30 (ret 0x402)
slot14 0x725DA0
```

`[確定(命令)]`

### 1. trait 一覧（XML 行番号）

`[部分確定]`（XML 実読。include は `book_menu.xml:338` の位置に展開され、同 trait の後出現が上書きする前提は v910 と同じ）

#### 1-a. `book_scroll_roller`（`image`、`book_menu.xml:310-319`、親 `book_background_scroll`）

```text
trait      行          値
filename   311         Menus\Book\scroll_roll.dds
width      312         1171
height     313         148（リテラル。計算ではない）
x          314         -111
y          315-318     copy parent().height - 1   ; parent=background height 740 → 739
その他     —           id / depth / target / visible / locus / crop / user* / clips はタグ無し
```

- `<include>` なし。`id` が無いので BookMenu C++ から参照できない（`0x595C00` は id 11/12 のみ）。`[確定(命令)]`＋`[部分確定]`

#### 1-b. `book_scroll_bar`（`image`、`book_menu.xml:337-373` ＋ `vertical_scroll.xml:1-160` を 338 で include）

```text
trait              既定/prefab 行        book_menu 上書き行    実効値（design 960）
id                 prefab:4  &generic;   book:339  11          11
filename           prefab:5              上書きなし             Menus\Shared\all_general_scrollbar.dds
cropx              prefab:6 32           上書きなし            32
width              prefab:7 20           上書きなし            20
height             prefab:8 300          book:346-349          book_scroll_window.height - 80 = 543
locus              prefab:9 &true;       上書きなし            &true;
depth              prefab:10 1           book:340 5           5
x                  prefab:12 0           book:341-344          book_scroll_window.width + 32 = 562
y                  prefab:13 0           book:345 32          32
user1 (min)        prefab:14 1           book:351 0           0
user2 (max)        prefab:15-17 100      book:352-356          copy text.height - parent().height + 30
user3 (step)       prefab:18 1           book:357-359          35
user4 (jump)       prefab:19 10          book:360-363          parent().height - 35 = 588
user5 (開始値)     prefab:20 0           book:364 0            0
user6 (marker id)  prefab:21 -1          book:365 12           12
user7 (現在値)     prefab:22-24 copy child(vertical_scroll_marker)._value_scrolled_to
                                         上書きなし            現在値（読み取り専用）
user8              prefab:25 5           book:367 &false;      &false;（=1.0。可視条件用）
user9 (手動step)   prefab:26 0           book:368-372          parent().user0 + down.clicked - up.clicked
user10 (reserved)  prefab:27 空          上書きなし            空（式なし）
visible            prefab:30-38         上書きなし            (me.user2 + me.user8) > me.user8
_scrollable_range  prefab:40-44         上書きなし            max(me.user2 - me.user1, 0)
```

子要素（include 展開、`book_menu.xml:338`）:

```text
vertical_scroll_topside   rect   prefab:47-58  id=&generic; target=true depth=3 h=sibling(marker).y w=20 x=0 y=0 clicksound=3
vertical_scroll_bottomside rect  prefab:60-76  id=&generic; target=true depth=2 h=parent.h-topside.h-marker.h w=20 x=0 y=topside.h+marker.h clicksound=3
vertical_scroll_top       image  prefab:78-91  id=&generic; target=true filename同上 depth=4 w=20 h=32 x=0 y=0-me.h clicksound=3
vertical_scroll_bottom    image  prefab:93-106 id=&generic; target=true filename同上 cropy=98 depth=4 w=20 h=32 x=0 y=parent.h clicksound=3
vertical_scroll_marker    image  prefab:108-159（次表）
```

`[部分確定]`

#### 1-c. `book_scroll_marker`（実名 `vertical_scroll_marker`、`vertical_scroll.xml:108-159`、親 = bar）

```text
trait            行            値
id               109           copy parent().user6  → 12
target           110           &true;
filename         111           Menus\Shared\all_general_scrollbar.dds
cropy            112           32
depth            113           6
width            114           20
height           115           42（リテラル）
x                116           0
y                117-125       (parent().height - me().height) * ((me()._value_scrolled_to - parent().user1) / parent()._scrollable_range)
_value_scrolled_to 126-150     (1) (bottom.clicked - top.clicked) * parent().user3
                                  + (2) (bottomside.clicked - topside.clicked) * parent().user4
                                  + (3) (me().user9 + me().user10) * parent().user3
                                  + (4) parent().user5
                                  + (5) parent().user10
                                  → min(parent().user2 - parent().user1) → max(0)
user8            151-155       (parent().height - me().height) / parent()._scrollable_range  ; drag interval
user9            156           0
user10           157           copy parent().user9
clicksound       158           3
```

- 表記の注意: `book_menu.xml` に `book_scroll_marker` という名前の要素は無い。include された prefab の要素名は `vertical_scroll_marker`（参照は `vertical_scroll.xml:23` の `child(vertical_scroll_marker)` と bar.user7）。`[部分確定]`

#### 1-d. min / max / step / jump / user1..user9 の割り当て（まとめ）

```text
役割             trait        bar 実値 / 式                     marker 側の扱い
min              user1        0（book_menu:351）                clamp 下 = max(0)（vertical_scroll:149）
max              user2        text.height - window.h + 30        clamp 上 = parent.user2 - parent.user1（:145-148）
step             user3        35（:357-359）                    wheel: (me.user9+me.user10)*user3（:138-142 / :157）
jump             user4        588（parent.h - 35、:360-363）    bottomside/topside click * user4（:133-137）
開始値           user5        0（:364）                         _value_scrolled_to の加算項（:143）
marker id        user6        12（:365）                         marker.id = parent.user6（:109）
現在値           user7        copy marker._value_scrolled_to    bar.user7 の定義（:22-24）
可視用/その他     user8        &false;=1.0（:367）                marker.user8 = drag interval（:151-155）
手動/ホイール     user9        down.clicked-up.clicked（:368-372） marker.user10 が copy（:157）／marker.user9 は wheel pulse 0x595DA0
reserved         user10       空（prefab:27）                    marker が parent().user10 を加算（:144）
```

- `&false;=1.0` / `&true;=2.0`（v910 §0、`0xA379B4=2.0`）。`[部分確定]`

### 2. drag 経路（`0x595C70` / `0x595CD0`）

`[確定(命令)]`（objdump 実読）

#### 2-a. 入口条件と slot2 `0x595C70`（drag start offset）

```text
595c73  cmp DWORD PTR [esp+0xc],0xc    ; 先頭 stack 引数（sub esp,8 後）== 0xC = marker id 12 のときだけ
595c7b  jne 0x595cc0
595c82  call 0x582160                  ; InterfaceManager 取得 (push 0,1)
595c8c  call 0x57d7f0                  ; 仮想画面高 H（globals 0xb06c4c/0xb06c50 の比×1280.0、0 時 960.0）
595c9a  fmul QWORD [0xa2faa0]          ; * 0.5
595ca0  fadd DWORD [edi+0x28]          ; + InterfaceManager.cursorY（0x57f490 が input から複写）
595ca3  fsubr QWORD [esp+0x8]          ; H - (0.5H + cursorY) = 0.5H - cursorY
595ca7  call 0x9828c0                  ; ftol（cvttsd2si、切り捨て）→ cursorY(int)
595cac  mov ecx,[esi+0x2c]             ; marker（[+0x2c] は 0x595C00 が id 0xC で格納）
595cb3  call 0x588cf0                  ; absY(marker)
595cb8  fisub [esp+0x14]               ; absY(marker) - cursorY
595cbd  fstp DWORD [esi+0x38]          ; drag offset を保存
```

- 入口条件の 0xC はイベントコードではなく要素 id 12（`0x595C00`: `sub eax,0xB` で `[ecx+0x28]`=arg1、さらに `sub eax,1` で `[ecx+0x2c]`=arg1。bar id=11、marker id=12）。v910 の「arg1==0xC」は stack 引数位置の表記揺れで、実体は先頭 stack 引数。`[確定(命令)]`

#### 2-b. slot8 `0x595CD0`（drag update・px→value・書込）

```text
595cd3  cmp [esp+0xc],0xc ; jne 595d91        ; marker id 12 のときだけ
595ce6  call 0x582160 ; 595cf0..595d0b        ; 2-a と同じ cursorY(int) を再計算
595d10  fld [esi+0x38] ; 595d1a fiadd [esp+0x14] ; fstp [esp+0x8]
                                              ; newOffset = dragStartOffset + cursorY
595d13  mov ecx,[esi+0x28]                    ; bar
595d22  call 0x588cf0                         ; absY(bar)
595d27  fsubr [esp+0x8]                       ; desiredMarkerOffset = newOffset - absY(bar)
595d2b  mov ecx,[esi+0x2c]                    ; marker
595d2e  push 0xfb6 ; 595d37 call 0x588bd0     ; GetFloat(marker, user8)
595d3c  fdivr [esp+0x8]                       ; value = desiredMarkerOffset / marker.user8
595d44  fstp DWORD [esp+0x18]                 ; float 保存
595d48  fld DWORD [0xa6b1f0]                  ; -1e9
595d4e..595d56 SetFloat(bar, 0xfb3=user5, -1e9)
595d5b  fld [esp+0x14] ; 595d5f call 0x9828c0 ; ftol(切り捨て) → int
595d64  mov [esp+0x14],eax ; 595d68 fild      ; int→float
595d6c..595d78 SetFloat(bar, 0xfb3=user5, trunc(value))
595d7d  fldz ; 595d7f..595d8b SetFloat(bar, 0xfb3=user5, 0.0)
```

- 換算式: `value = (cursorY + dragOffset - absY(bar)) / user8`。まばたきの増分は `Δvalue = ΔcursorY / user8`。`user8` は `0x588BD0(marker, 0xFB6)` の戻り float。`[確定(命令)]`
- この関数内に clamp の比較/分岐は無い（`[確定(命令)(negative)]`）。`value` は `0x9828C0` で切り捨て整数化した後、bar.user5 に 3 回書くだけ。
- 3 回書く意味: `user5` は `_value_scrolled_to` の加算項（`vertical_scroll.xml:143`）。`-1e9` で `old + (-1e9)` を `max(0)`（`:149`）に当てて 0 に戻し、次の実値で `value` を作り、最後の `0` は加算を閉じる（v910 の sentinel 説明と一致）。`[部分確定]`

#### 2-c. clamp（min/max）と jump の所在

- clamp は C++ ではなく XML 式 `_value_scrolled_to`（`vertical_scroll.xml:126-150`）の評価演算子:
  - 上限制限 `min: parent.user2 - parent.user1`（`:145-148`）→ 演算子 `0x58C5C3`
  - 下限制限 `max: 0`（`:149`）→ 演算子 `0x58C5EB`
  - range 自身 `_scrollable_range = max(user2 - user1, 0)`（`:40-44`）も `0x58C5EB`
  - 加算/減算/乗算は `0x58C427` (add) / `0x58C438` (sub) / `0x58C449` (mul)
  `[確定(命令)]`
- つまみ外クリックの jump 処理: 専用 C++ ハンドラなし。`vertical_scroll_topside` / `vertical_scroll_bottomside` は `target=true`・`id=&generic;` の rect（prefab:47-76）で、clicked が立つと `_value_scrolled_to` の第 2 項 `(bottomside.clicked - topside.clicked) * parent().user4`（`:133-137`）が `±1 × 588` を加算する。BookMenu の `0x595C00` は id 0xB/0xC しか受けない。`[確定(命令)]`（C++ 側の受け口が無いこと）＋`[部分確定]`（clicked→式評価の配線は既存 canon）

#### 2-d. Lane B の `Δpx × range / 501` と `marker.user8 = 501/range` の検算

- `marker.user8` の計算元（`vertical_scroll.xml:151-155`）: `user8 = (parent().height - me().height) / parent()._scrollable_range`。`parent`=bar、`me`=marker。`[部分確定]`（XML）
- `_scrollable_range = max(bar.user2 - bar.user1, 0)`（prefab:40-44）。book は `user1=0`。`[部分確定]`
- 定数 501 は exe に存在しない。`501 = bar.height - marker.height = 543 - 42`:
  - `roller.height = 148`（book_menu:313）
  - `background.height = 740`（:291）
  - `roller.y = parent.height - 1 = 739`（:315-318）
  - `window.height = roller.y - 116 = 623`（:328-331）
  - `bar.height = window.height - 80 = 543`（:346-349）
  - `marker.height = 42`（vertical_scroll:115）
  - `543 - 42 = 501`
  `[部分確定]`（XML 式の算術）
- よって `user8 = 501 / range`、`Δvalue = Δcursor_px / user8 = Δcursor_px * range / 501`。Lane B の式は一致。また `marker.y = 501 * ((value-user1)/range)`（prefab:117-125）なので、`value` が 0..range を動くとき marker は track 501 を動き、marker 下端は最大 `501+42=543=bar.height` に収まる。`[部分確定]`
- 実数（v910 の実値 `text.height=2147483648.0` → `bar.user2` の float32 丸め `2147483008.0`）:

```text
range        = 2147483008.0
user8        = 501 / 2147483008 = 2.3329637447e-07  (float32)
1 design px  → Δvalue = range / 501 = 4286393.23    (整数化で 4286393)
```

`[部分確定]`（float32 丸めと算術）

- 検算上の注意: `bar.user5` に入る値は `0x9828C0` で切り捨てた整数（`0x595D68` で fild して float 化）なので、微小 drag でも 1 px で約 4.286e6 単位飛ぶのは v910 の計算どおり。`[確定(命令)]`

### 3. `roller.height` の供給元と marker との関係

- 供給元は `book_menu.xml:313` のリテラル `<height> 148 </height>` のみ。`book_scroll_roller` に計算式・include・上書きは無い。`[部分確定]`（XML）
- XML の `height` 属性名は `0x58AB1C` で trait `0xFCA` に名前登録されている（`push 0xfca; push 0xa6a4a0("height"); call 0x58a0a0`）。したがって 148 は XML 評価で tile の `0xFCA` に入る。`[確定(命令)]`＋`[部分確定]`
- BookMenu の C++ コード（`0x595BE0`〜`0x5964xx`）に `push 0xfca` は 0 件、roller への参照（id や直接ポインタ）も 0 件（`0x5962C0` が必須チェックするのは `[ebx+0x28]`=bar と `[ebx+0x2c]`=marker のみ）。`[確定(命令)(negative)]`
- テクスチャ `scroll_roll.dds` の抽出 PNG は `2048x256`（`tmp/extracted_menus/textures_menus_book__scroll_roll.png`）で、148 でも 209 でもない。画像寸法からの上書き経路は見ていない。`[部分確定]`
- **209 の供給元は存在しない**: XML（book_menu / vertical_scroll）・BookMenu C++・テクスチャのいずれにも 209 は無く、roller.height は **148**。よって停止条件に該当（§停止条件の判定）。
- marker（thumb）の大きさ: `vertical_scroll_marker.height = 42`（`vertical_scroll.xml:115` のリテラル）、`width = 20`、`cropy = 32`（:114/:112）。roller の 148 とも 1171 とも無関係。
- roller.height の実際の効き先は `book_background_scroll.y` の式（`book_menu.xml:297-303`、`(screen.h - 740 - roller.height)/2 - 25`）だけ。roller **y**（=parent.height-1=739、別 trait）が `window.height`（:329）→ `bar.height`（:347）→ track 501 に入る。roller.height 自身は track 501 には入らない。`[部分確定]`（XML）

### 4. `bar.user7` の読み手（xref 全数）

#### 4-a. XML 側

```text
book_menu.xml:418   <sub src="book_scroll_bar" trait="user7"/>    ; book_scroll_text.y = 0 - book_scroll_bar.user7
book_menu.xml:406   <sub src="vertical_scroll" trait="user7"/>    ; book_scroll_pane.y = 0 - vertical_scroll.user7 * 33
```

- `bar.user7` を名指しで読むのは `book_menu.xml:418` のみ（`text.y = -bar.user7`）。`src="vertical_scroll"` という名前の要素は book_menu に存在しない（prefab 冒頭のコメント `<!-- image name="vertical_scroll" -->` のみ）ため、これは `book_scroll_bar` の確認済み読み手ではない。解決した場合は pane.y に `-user7*33` でもう 1 か所効くので `[部分確定]` として残す。
- `vertical_scroll.xml` 内に `parent().user7` を読む式は無い（user7 は `:22-24` の定義のみ）。
- 抽出 menu 全体で `book_scroll_bar` を参照する行は `book_menu.xml:337`（定義）と `:418` のみ。`master_menu_file.txt:2598/2679` は抽出集約ファイル内の同一内容の複製。`[部分確定]`

#### 4-b. exe 側（BookMenu vtable メソッド内）

- 即値 `push 0xfb5` は exe 全体で **110 件**。うち BookMenu のコード帯（`0x595BE0`〜`0x596500`）は **2 件**で、いずれも `0x595DA0`（tick, slot10）内の `0x588BD0`（GetFloat, read）:

```text
595dd6  push 0xfb5 ; call 0x588bd0   ; GetFloat([esi+0x28]=bar, user7) → 0x9828c0 で int 化し [esp+0xc] に保存
595e39  push 0xfb5 ; call 0x588bd0   ; 同じく GetFloat(bar, user7)。0x595e32 fild [esp+0xc] と fucompp 比較
595e4b  fucompp ; 595e52 jnp 0x595f20 ; 変化が無ければ終了。変化時のみ [vtable+0x14] と 0x57d730 を呼ぶ
```

- この 2 件はホイール/step pulse 後の**変化検知**用の読みで、座標計算には使っていない。BookMenu 帯に `SetFloat(bar, user7)` は 0 件（書き手は XML 式の copy `vertical_scroll.xml:22-24` の依存再評価側）。`[確定(命令)]`
- BookMenu 以外の `push 0xfb5` の内訳（読者全数確認のため分類）:
  - `0x58ACF8`: `0x58A0A0` による trait 名登録 `"user7"(0xA6A388) ↔ 0xFB5`。値 read ではない。`[確定(命令)]`
  - `0x5935D6`, `0x593641`: 別クラス `0x5935C0`（vtable は `0x5934F0` と同居する Alchemy 系。BookMenu vtable `0xA6B334` ではない）の tick。`[部分確定]`
  - `0x595A33`, `0x595A45`, `0x595A5B`, `0x595A71`, `0x595A87`: 別クラス `0x595A20`（vtable `0xA6B2C8` 系。BookMenu ではない）が 5 個の bar オブジェクトの user7 を読む。`[部分確定]`
  - 残りは他メニュー（RaceSex スライダー、Stats、Container 等）の user7 read/write。BookMenu の bar を指すものではない。`[部分確定]`

- 結論: `book_scroll_bar.user7` の読み手は XML の `book_scroll_text.y = -bar.user7`（`book_menu.xml:418`）が唯一の座標消費者で、exe では BookMenu tick `0x595DA0` の変化検知（`0x595DD6`/`0x595E39`）だけが読む。これ以外の使用は無い（`book_scroll_pane.y` の `vertical_scroll` 参照は別名で未解決）。`[部分確定]`

### 5. 追加: scroll の `<hr>`（改行 +2、改ページなし）

`[確定(命令)]`（objdump 実読）＋`[部分確定]`（行高換算）

```text
5787bd..5787d4  0x98262D(str, "BR"=0xa68aa0) 一致 → 5787cf [esp+0x18] += 1   ; <br> は改行 +1
5787d9..5787f0  0x98262D(str, "P" =0xa61eb4) 一致 → 5787eb [esp+0x18] += 2   ; <p> は改行 +2
5787f5..578805  0x98262D(str, "HR"=0xa68a9c) 一致 →
578807  mov edx,[ebp+0xc]
57880a  cmp DWORD PTR [edx+0x20],0x7fffffff
578811  jne 0x57881d                  ; != INT_MAX のときだけ改ページ
578813  add DWORD PTR [esp+0x18],0x2  ; == INT_MAX のときは改行 +2（<p> と同じ、改ページなし）
578818  jmp 0x577df8
57881d  mov BYTE PTR [esp+0x34],1      ; 改ページフラグ
578822  mov DWORD PTR [esp+0x18],ebx   ; 保留改行 0
```

- scroll の `book_scroll_text` は `ishtml=true`（`book_menu.xml:413`）で `wraplimit` は未設定→ `0x7fffffff`（INT_MAX）に正規化される経路（v910 §3）。したがって `[edx+0x20]==0x7fffffff` 側に落ち、`0x578813` で改行が **+2** される（`<p>` と同じ）。`[部分確定]`
- 行高は book の実測で 35 design（`0xB12E08[font]` 表 `{35,35,30,60,60}`、v900/v908）。したがって `<hr>` 1 個は論理行を 2 本増やし、`text.height` を **+2×35 = +70 design** 押し上げる（行送りは 35。`user7=32` ではない）。`[確定(命令)]`（分岐）＋`[部分確定]`（+70 の算術）
- `max = text.height - window.height + 30` では `text.height` が +70 されれば `max` も同じ +70 される（window.height=623 は不変）。よって max 到達時の「最終行下端 = text 原点 + (text.height - max)」は `text.height` の項が相殺して `window.height - 30 = 623 - 30 = 593` のまま不変。`[部分確定]`

## 陰性対照

### A. 実テキスト 213 行（`<hr>` なし）と `<hr>` あり

前提: paper（`book_background_scroll`）は 990×740、画面 design 960 での absolute y = `((960-740-148)/2)-25 = 11`（`book_menu.xml:290-303`）。`window.y=156`（:333）、`book_scroll_pane.y=0`（:404-408 の `vertical_scroll` 参照が未解決→0 と仮定、[部分確定]）、text の x=10（:415）、y = `-bar.user7`（:416-419）。text 絶対原点 = `11 + 156 = 167`（y）、x は紙左端 -15 から +125（紙内）。`[部分確定]`

#### A-1. 基本（213 行 × 35 = 7455）

```text
text.height = 213 × 35 = 7455 design
window.height = 623（roller.y 739 - 116）
max = text.height - window.height + 30 = 7455 - 623 + 30 = 6862   > 0  → PASS
```

- `user7` が clamp 上限 `max=6862` のとき `text.y = -6862`。
- 最終行（213 行目、相対 [212×35, 213×35) = [7420, 7455)）の下端:
  - 相対 text 原点: `-6862 + 7455 = 593`
  - 絶対（原点 167）: `167 + 593 = 760`
- 紙下端 = `11 + 740 = 751`。`760 > 751` なので**紙の下端を 9 design 越える**（紙ローカルでも `156 + 593 = 749 > 740` で +9）。一方 window の clip 下端 = `167 + 623 = 790` に対しては `760 ≤ 790` で **30 design の余裕**（`+30` は window に対する余裕で、紙 740 の下端に対しては足りない）。`[部分確定]`（XML 式の算術）
- 注意: 上式の「紙下端を越えない」は **window 下端基準では成立、paper 990×740 の下端基準では成立しない（9 design はみ出す）**。もし text 原点を紙上端に置く簡略化なら `11 + 593 = 604 ≤ 751` で通るが、XML 実座標は window y=156 を含むため 9 はみ出す。`[部分確定]`

#### A-2. `<hr>` を 1 個入れた場合（213 行 + 改行 2 本 = 215 行相当）

```text
<hr> の寄与 = 2 行 × 35 = +70 design（0x578813 の改行 +2、行高 35）
text.height = 7455 + 70 = 7525
max = 7525 - 623 + 30 = 6932     （+70 が正しく乗る。6862 + 70 = 6932）  > 0 → PASS
max 時の最終行下端（相対 text 原点） = 7525 - 6932 = 593  （不変）
max 時の最終行下端（絶対）          = 167 + 593 = 760
紙下端 751 との差 = +9（window 下端 790 に対しては -30 の余裕）
```

- `<hr>` は `text.height` を +70 押し上げ、`max` も同じ +70 押し上げる。max 到達時の最終行位置は `H - max = H - (H - 623 + 30) = 593` で一定になるため、穴あき（`<hr>`）を含む実高でも整合する。`[部分確定]`
- 参考（別例: 短い実測 `0x1C162` は論理 19 行、v900）: `<hr>` 1 個で 19+2=21 行、`height=21×35=735`、`max=735-623+30=142>0`、max 時の最終行下端は同じく `167+593=760`（紙下端 751 に対し +9、window 下端 790 に対し 30 余裕）。`[部分確定]`（v900 の行数は既存 canon、`<hr>` を合成した算術）

#### A-3. min=0（先頭行）

```text
bar.user7 = clamp 下限 0（vertical_scroll.xml:149 の max 0、演算子 0x58c5eb）
text.y = -bar.user7 = 0
text 絶対原点 y = 11 + 156 + 0 = 167
先頭行（1 行目、相対 [0,35)）の上端 = 167、紙上端 = 11
167 > 11（差 156。紙ローカルでも 156 > 0）→ 先頭行は紙の上端より下 → PASS
```

- pane.y が 0 でない場合（`vertical_scroll.user7` が解決して `-user7*33` を持つ場合）は値が変わるが、現 XML の名前解決では未解決（v910 §未確認）。`[部分確定]`

### B. 陰性対照まとめ

```text
項目                                          結果
max > 0（213行, hr なし）                     6862 > 0         PASS
max > 0（213行 + hr 1個）                     6932 > 0         PASS
hr の height 増分と max 増分の一致             +70 と +70       PASS（7525-7455 = 6932-6862 = 70）
max 時の最終行 vs window clip 下端(790)        760 ≤ 790        PASS（余裕 30）
max 時の最終行 vs paper 下端(751)              760 > 751        FAIL（9 design はみ出す）
min=0 の先頭行 vs paper 上端(11)               167 > 11         PASS（下に 156）
```

## 停止条件の判定

- **条件1（roller.height が 209 でない場合、供給元を書いて止まる）: 該当（停止）**。`book_scroll_roller.height` は `book_menu.xml:313` のリテラル **148**。計算式・上書き・C++ 書き込み（BookMenu 帯に `push 0xfca` 0 件）・テクスチャ寸法（2048×256）のいずれにも 209 は無い。209 の由来は推測せず、供給元 `book_menu.xml:313` を示して停止する。
- **条件2（0x595c70 の換算が 501 以外の定数を使う場合、その値と根拠を書いて止まる）: 不発**。`0x595c70` は drag offset の計算のみで、値換算の定数は持たない（ファイル内即値は `0xC` の id 判定と `0.5` の cursorY 換算 `0xA2FAA0`）。値換算は `0x595cd0` の `fdivr`（除数 `marker.user8`、即値定数なし、sentinel `-1e9`=`0xA6B1F0`）。501 は exe の定数ではなく XML 式の `bar.height - marker.height = 543 - 42`（`book_menu.xml:346-349` / `vertical_scroll.xml:115`）から出る幾何値。Lane B の `Δpx × range / 501`、`user8 = 501/range` は一致。

## 未確認

- `book_scroll_pane.y` の `src="vertical_scroll" trait="user7"` の実行時解決値（別名なら pane.y = -user7*33 でもう一つの読み手になる）。`[部分確定]`
- `book_scroll_pane.height = child(book_page_1_text).height` が NULL のときの評価値、および pane.y が非 0 のときの text 原点（陰性対照は pane.y=0 仮定）。`[部分確定]`
- 実テキストの 213 行 / `<hr>` は合成値。実 BOOK データの論理行数と `<hr>` 個数別の画素確認は端末なしのため未確認。`[部分確定]`
- `<hr>` の `0x578813` 分岐が scroll text の実行経路に実際に通るか（v910 の ishtml 分岐 B との接続）は、既存 canon と命令の整合のみで、実機観測は未実施。`[部分確定]`
- `0x57d7f0` が返す「仮想高 H」の実動作値（globals 0xb06c4c/0xb06c50 の実行時値）と、`InterfaceManager+0x28` のカーソル座標系は命令と既存 canon の範囲。`[部分確定]`
- 209 の出所（どの文書・どの推測か）は本便の範囲内に一次資料がなく未確認。推測で補わない。

## 次

1. §停止条件の条件1により、`roller.height=209` を前提にした記述があれば `book_menu.xml:313` の 148 に訂正する（RE 台帳・STATE 側の更新は親レーン）。
2. scroll の text 最終行が paper 下端（990×740, y=11）を 9 design はみ出す件を、移植側で clipwindow（window 下端 790）と paper 下端 751 のどちらに合わせるか裁定する（陰性対照の fail 点）。
3. `<hr>` の +2 行（+70 design）と `max` の +70 を、実 BOOK データ（`0x1C162` 等）で実測行数に当てて oracle と突合する。
