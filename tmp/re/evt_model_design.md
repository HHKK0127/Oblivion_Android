# 評価モデル設計（書込同期・イベント駆動）— port イベント化の前提（2026-12-11）

- 出典: lane S/X/Y（v840/v890/v990）＋ 本便の objdump 実読。`app/` 非接触（設計のみ）。
- 目的: パイロット項目 3（`clicked` パルス・`user3`=0）を通すための評価器イベント化の仕様。

## CANON（凍結 2026-12-11）

評価モデルの RE はここで凍結。以下を `[確定(命令)]` 群として扱う（根拠は下節＋追補 v1〜v5）。

- 式評価は **trait 書込に同期**。**per-frame 評価は無い**（`call 0x58bee0` の呼出元 8 件＝値 setter 2・依存/観測登録 3・teardown flush 1・batch 1、フレームループ 0）。
- 評価は **per-tile**。再入は `0x58bad0`（100 要素**全走査**スタック、既評価中 skip）。port は 101 スロット・深さ上限 64・上限 WARN。
- バッチ抑制 `[0xb3b0a1]`＋解除後一括。`0xFA2`=`class` は常時伝播（抑制中も評価、一括から除外）。
- `+0x1a` = **bIsNum**（1=number/0=string）。**SetFloat** eval = 同値スキップ（`fucompp`）＋ `0xFDE` 例外（console 限定）。**SetString** eval = **型反転 OR 内容変化**、既 string かつ同一は完全 no-op。
- `<min>`=小さい方=**上限** / `<max>`=大きい方=**下限**（jump table `0x58c998`、handler `0x58c5c3`/`0x58c5eb`）。
- `0xFDE`(string) の SetFloat は **console `set trait`（`0x586000`）のみ**。通常プレイ経路 0。

## バックログ（モデル外・単独小項目）

- `0xb3b0b0` の bucket 配列: index は名前先頭文字ハッシュ（`sub 0x20`/`cmp 0x1a`）、bucket0 は catch-all。teardown `0x58bd50` が bucket0 のみ drain する理由は未確定。Z（`0x585410`/`xdefault`/open-close）とは混ぜない。

## 原作モデル（確定）

- **式評価は trait 書込に同期**。`call 0x58bee0` の呼出元 8 件の内訳は次の通り（**値 setter 2・依存/観測登録 3・flush・batch**）。**per-frame 評価は無い**。`[確定(命令)]`
  - `0x58ca40` = **SetFloat**（`0x58ca00`、`[esi+4]` に float 書込→ eval。**同値ならスキップ、ただし trait `0xFDE` は例外で常時 eval**）
  - `0x58cb48` = **SetString**（`0x58ca50` 内部、`[esi+8]` に文字列書込→ eval。**旧 bIsNum==1（数値→文字列の型反転）または文字列内容が変化したときだけ**）
  - `0x58cbcf` = **AddDependency v1**（`0x58cb70`、`[this+0x10]` の依存リストに 0x18 ノード追加→ eval）
  - `0x58cc35`/`0x58cc4a` = **AddDependency v2**（`0x58cbe0`、float 付きノード追加。alloc 成功/失敗の 2 分岐）
  - `0x58cd15` = **AddObserver/Ref**（`0x58cc60`、trait id `>=0xFA1` を対象 `[+0x14]` 観測リストへリンク→ eval）
  - `0x58beca` = **flush ループの内部ラベル**（関数 head は `0x58bd50`。後述）
  - `0x58cfc2` = **抑制解除後の一括評価**

- **`0x58beca` は wrapper 関数ではない**。関数 head は `0x58bd50`（`push ebx/ebp/esi/edi; mov ebp,0xb3b0bc`）で、`0xb3b0bc` のグローバル観測キュー（head 実体 `0xb3b0b0`）を flush するループ。**呼出元は `0x581b7d` の 1 件のみ**で、`[ebp+0x108]` の free・グローバル clear を伴う**破棄/teardown 経路**（フレームループではない）。→ **per-frame 経路 0**。`[確定(命令)]`
- **書込経路**: `SetFloat` → 依存 relink（`0x588930` = `[ebx+0x10]`→`[edi+4]` のリンク張替え）→ 当該タイル評価（`0x58bee0`）。
- **再入ガード**: `0x58bad0`（100 要素のグローバルタイルスタック `0xb3af10` / count `0xb3b0ac`、**全 100 要素走査**、既評価中なら TRUE→評価器 skip、末尾 `0x58c93b`/`0x58c947` で pop）。A→B→A も検出。`[確定(命令)]`
- **溢れ**: push は `count` を使い**境界チェック無し**。深さ 100 で `0xb3b0a0`（`[0xb3b0a1]` 抑制フラグ隣接）へ OOB。実用上未到達。`[確定(命令)]`
- **バッチ抑制**: `[0xb3b0a1]`（立っていると trait `0xFA2`=`class` 以外 skip）。解除 `0x58cf97` 後、`[ebp+0x18]` の依存リストを歩いて一括評価（`0xFA2` は除外）。`0xFA2` = `class`（TileMenu SetTrait `0x591C50` が factory `0x587D20` 用に設定。v792）。`[確定(命令)]`
- **型タグ `[esi+0x1a]` = `bIsNum`（xOBSE 由来。1=number / 0=string）**: `dirty` ではない。**SetFloat `0x58ca06` で 1、SetString `0x58ca88` で 0**（無条件）。SetString は `mov bl,[esi+0x1a]`（`0x58ca7d`）で**旧 bIsNum を保存**し、`mov BYTE [esi+0x1a],0`（`0x58ca88`）で string に落とし、`test bl,bl; jne 0x58cb2e`（`0x58cae7`）で**型反転（数値→文字列）を分岐**する。`0x588b80` = **Has**（`bIsNum!=0 || [+4]!=0`）、`0x588c10` = **GetString**（`[trait+8]` を返す）。`[確定(命令)]`（旧 canon の「dirty/modified」表記は撤回し bIsNum に統一）
- **SetString の評価条件（実バイトで精密化）**: `0x58ca50` は旧 bIsNum==1 なら型反転として `0x58cb2e`（代入→`[+4]=0`→relink→eval）。旧 bIsNum==0 なら `[esi+8]`（現在文字列）と新文字列を **strcmp**（`0x58caef`〜`0x58cb2a`）し、**一致→`0x58cb4d`（代入なし・評価なしの完全 no-op）／不一致→`0x58cb2e`（代入＋eval）**。→ **eval = 型反転 OR 内容変化**。「型反転時のみ」ではない点に注意。`[確定(命令)]`

## port 実装項目

1. **依存逆引き**: key = `(tile, trait)` → 消費者ノード列。`SetFloat` で relink（依存追加順を保存＝評価順）。
2. **書込経路**: `SetFloat`/`SetString` → relink → 依存評価。再入スタックで既評価中は skip。
3. **再入スタック**: 全走査、配列 **101**（フラグ隣接 OOB 回避）、深さ上限 **64**、上限時 **WARN**（黙って通すと式の循環で値が固まる）。
4. **バッチ抑制フラグ＋解除後一括**。`0xFA2`(`class`) は常時伝播（抑制中も評価、一括から除外）。
5. **自己参照式**（`user0`/`user7` 型）はイベント駆動で自然に 1 回。**per-frame フォールバックを併用しない**（併用すると二重加算）。
6. **bIsNum（旧 dirty）は SetString で型反転判定に使われる**（`0x58ca50` の save→clear→`test bl,bl` 分岐）。**SetString も評価器を呼ぶ**（`0x58cb48`）が、条件は**型反転 OR 内容変化**で、既に string かつ同一内容なら完全 no-op。名前欄（trait `0xFDE`="string"）は `0x588c10`（GetString=`[+8]`）で直接引け、書込時は変化時のみ eval。実装時に SetString の全呼出へ無条件 eval を付けないこと。
7. **評価順**は依存追加順（relink 順）。順序依存の式があるかは未確定なので順序を保存する。

## パイロットへの含意

- 項目 3（`clicked` パルス・`user3`=0）は「評価器のイベント化（1〜4）」が前提。per-frame のまま回すと `user0`/`user7` は動かない。
- 項目 1・2・4（ページ分割一致／`pagecount` ESM 由来／退行なし）は評価モデルと独立に着手可。

## 未確認

- 行 `user0` の C++ consumer（XML consumer 0 は確定済み。exe 側の読み手は未走査）。
- `min`/`max` の XML 演算子ハンドラ（標準 fmin/fmax と v762 の clamp 式から「`min`=上限 / `max`=下限」で [部分確定]、XML ハンドラ自体は未逆アセンブル）。

## 追補（本便で確定/解決）

- `0xFA2` の文字列 `0xa628d8` = **`"class"`**（exe `.rdata` fileoff `0x661ad8`、imagebase `0x400000`、RVA `0x6628d8`）。`[確定(データ)]`
- `93` = **button `<height>`（行ピッチ）**。pane の `<y>` = `child(race_scroll_bar).user7 * 93`（`race_sex_menu.xml:267-268`）で、button template の `<height> 93 </height>`（`:302`）と一致。pane 自身の height は `558`（`:151`）で別。`[確定(XML)]`
- SetString の read 経路 = `0x588c10`（GetTrait、`push <id>; mov ecx,this; call 0x588c10`）。name(`0xfde`) は `0x592304`/`0x592314` で取得→`0x98539f` 比較。`[確定(命令)]`
- 同時押しは「2 回の評価で差 0」（別イベントでも同じ）。物理同時押しに依らない。`[部分確定]`

## 追補 v2（bIsNum 精密化・本便）

- **`+0x1A` = `bIsNum`**（1=number / 0=string、xOBSE 準拠）。SetFloat が 1、SetString が 0 を書く型タグ。旧 canon の `dirty`/`modified` はこの別名ではなく**誤称**なので bIsNum に統一。
- **評価条件（確定）**:
  - `SetFloat 0x58ca00`: `fucompp; fnstsw ax; test ah,0x44; jp 0x58ca1f`（`0x58ca0e`）で**同値ならスキップ**、`cmp WORD [esi+0x18],0xfde; jne 0x58ca45` で **trait `0xFDE`（"string"）だけ常時 eval**。
  - `SetString 0x58ca50`: 旧 bIsNum==1（型反転）または strcmp 不一致（内容変化）で eval。一致＋既 string は**完全 no-op**。
- **`0x58ca50` の追加 3 呼出元は frame でない**: `0x58d09c`/`0x58d0bb` はバッチ copy 関数 `0x58ce30`（`[0xb3b0a1]` 抑制フラグと同じ関数）内、`0x5a420a` はコマンド解釈器 `0x5a3ff0`（`:0x5a401c` で `[esp+0x28]=0xfae`、trait id 表 0xfbb..0xfc2 を初期化）内。いずれも build/command 経路。`[部分確定]`（caller 連鎖の全数は未走査）
- **`0xb3b0bc`（flush キュー）への直接 store = 0 件**。`mov ebp,0xb3b0bc`（`0x58bd54`）は読取のみ。base `0xb3b0b0` は 16 バイト entry のハッシュ表（`0x6aa320` 挿入、`[eax*16+0xb3b0b4]`）。flush `0x58bd50` は teardown 専用で、**リストが実際に populate される経路は未確認 → 実質デッドの可能性大**。`[部分確定]`
- **trait id**: `0xFAE`=`"user0"`（`0xa6a3c0`）、`0xFDE`=`"string"`（`0xa6a3d8`）。`push 0xfae` は 322 site で大半が汎用 XML trait 操作。行 user0 の C++ 専用 reader は未特定（リスト位置の実体は `race_scroll_bar.user7`）。`[部分確定]`
- **min/max**: `fmin`/`fmax`/`minss`/`maxss` の呼出 **0 件**（x87 inline）。標準意味論（`min`=小さい方=上限 / `max`=大きい方=下限）と v762 の clamp 式で [部分確定]。XML 演算子ハンドラ本体は未逆アセンブル。

## 追補 v3（0xFDE 例外・型混在・0xb3b0bc 訂正・本便）

- **`SetFloat 0x58ca00` の評価条件（確定）**: `fucompp; fnstsw ax; test ah,0x44; jp 0x58ca1f`（`0x58ca0e`）で **同値ならスキップ**、`cmp WORD [esi+0x18],0xfde; jne 0x58ca45` で **trait `0xFDE` だけ同値でも常時 eval**。設計にこの 2 点（同値スキップ＋`0xFDE` 例外）を明記しないと port が「全部 eval」を実装する。
- **`0xFDE` は SetFloat される経路が 0（literal `push 0xfde` 163 site の内訳）**: `0x58ced0`(SetString)=140 / `0x588c10`(GetString)=21 / `0x58a0a0`(登録)=1 / `0x588bd0`(GetFloat、type-aware getter の分岐)=1。**`0x58ceb0`/SetFloat は 0**。→ 名前欄は数値で汚染されず、`0xFDE` の SetFloat 例外は literal id では**未到達（防御的）**。`[確定(データ)]`（computed id の範囲代入は未走査）
- **type-aware getter（`0x5926xx`、`0xFDE` 用）**: `GetString(0xfde)` が非 null かつ先頭≠0（非空）なら**文字列**、空/null なら `GetFloat(0xfde)` を書式化（`0x402e30`）。→ 同一 trait に string と float が両方あると、**非空文字列が勝ち float は無視される**（stale 露出）。`[確定(命令)]`
- **型混在は trait id 単位で存在**: `push 0xfae`(user0) 322 site = `0x588bd0`(GetFloat)=125 / `0x58ceb0`(SetFloat)=121 / `0x58ced0`(SetString)=35 / `0x4028d0`(文字列代入内部)=31 / `0x589980`=5 / `0x419b10`=4 / 登録=1。→ **user0 は数値でも文字列でも書かれる**（メニュー横断）。同一メニュー内で同一 instance が両型に書かれるかの列挙は未実施。`[部分確定]`
- **`0xb3b0bc` は dead ではない（前便訂正）**: `0x6aa320`（intrusive list push）が `0x6aa349: add DWORD PTR [esi+0xc],0x1` で **`+0xc` に store する**。`0x58a193: add ecx,0xb3b0b0; ...; call 0x6aa320` で `esi` は bucket 先頭（`bucket[index]=0xb3b0b0+index*16`）。`+0xc`=**count**、`+4`=head。flush `0x58bd50` は bucket0 の count(`0xb3b0bc`)と head(`0xb3b0b4`)を読み、teardown で pop する。→ **store あり＝remnant 扱いを撤回**。runtime に bucket0 が「pending」を意味するかは未確定。`[部分確定]`
- **min/max [確定(命令)]**: 演算子登録 `0x58a0a0` で `min`=`0x7DD`（`0x58a824`）/ `max`=`0x7DE`（`0x58a813`）。dispatch は **`0x58c420: jmp DWORD PTR [eax*4+0x58c998]`**（`eax = op-0x7d2`）。表エントリ: `0x7DD`→`0x58c5c3`、`0x7DE`→`0x58c5eb`。min handler = `fcom st(1); test ah,0x41; jne` で**小さい方**を残す。max handler = `test ah,0x5; jp` で**大きい方**を残す。→ **`<min>`=小さい方（上限）/ `<max>`=大きい方（下限）**。`_value_scrolled_to` の `<min>(user2-user1)` / `<max>0` は上限/下限クランプで確定。

## 追補 v4（0xFDE 計算 id・user0 tile・0xb3b0b0 帰属・本便）

- **`0x58ceb0`(SetFloat) の id は即値 1757 / 非即値 9**: 非即値はすべて `mov reg,[esp+..]` の**引数由来 generic setter**（`0x578edd`/`0x57d31b`/`0x57fb57`/`0x586afa`/`0x596d50`/`0x5a43ae` 等）。→ **`0xFDE` の SetFloat 例外は「literal 未到達」だが「計算 id で到達可能」**。「防御的」とは言い切れない。`[部分確定]`
- **XML 側の `trait="string"` は 39 件、すべて読み/初期化**: `<string> <copy src="parent()" trait="string"/></string>`（string→string）または `<string></string>`（空 init）。**数値式を string trait へ書く箇所は 0 件**。race_sex_menu の `race_name` は `<string></string>` 初期化のみ。→ 具体経路では 0xFDE 汚染なし。`[部分確定]`（計算 id generic setter の全 caller は未走査）
- **user0 の型混在は「同一 builder 関数」だが「別 tile」**: 11 関数が user0 を SetFloat と SetString の両方で書く（例 `0x5b4e10`）。ただし SetString の receiver（`ecx=[esi+0x2c]` 等）と SetFloat の receiver（`ecx=ebx` 等）は**別 tile**。同関数内に GetFloat(user0) は 0。→ 同一 tile の数値 consumer が 0 を見る経路は未観測。`[部分確定]`
- **`0xb3b0b0` は name registry ではない公算（ユーザー仮説を一部否定）**: `0xb3b0b0` は **16 バイト bucket のハッシュ表**（`this=0xb3b0b0+hash*16`、`0x6aa320` は汎用 container push で**全 23 呼出**）。trait **名前登録は別 map `0xb13bc4`**（`0x58a158: mov ecx,0xb13bc4; call 0x42d800`）。`0xb3b0bc` = bucket[0] の count（`0x6aa349 add [esi+0xc],1`）。teardown `0x58bd50` は bucket0 を drain し `0x58bee0` を呼ぶ（評価）。→ 「name registry の bucket0」ではなく、**bucket 配列の 0 番を teardown で drain する構造**。name か pending かは未決。`[部分確定]`

## 追補 v5（0xFDE 汚染の最終判定・本便）

- **trait 名**: `0xFDD`="mouseover"、`0xFDE`="string"、`0xFE1`="clicked"、`0xFAE`="user0"。
- **非即値 SetFloat 9 件の id を全数確定**:
  - `0x578ed0` caller = 即値 `0xFF0`(2)/`0xFBB`(4)。`0x57d300` caller = `0xFF0`/`0xFE7`/`0xFE8`/`0xFCB`/`0xFCA`。
  - `0x57f9f0`（#3）= `0xFDD`(mouseover)/`0xFE1`(clicked) のみ。
  - `0x596cf0`（#5）= `ebx+0xFB9`（0xFB9..0xFBF）。
  - `0x5a4247`（#6/7/8）= id 表 `0xfa1,0xfa5,0xfab,0xfae..0xfc2`（0xFDE 無し）。
  - `0x5ddea0`（#9）= `0xFB3`（`push ecx` は値スロット pre-alloc）。
  - **`0x586000`（#4）だけが名前→id 解決 `0x588ef0` を通す**。format `0xa69db4`="set trait %s %s %f" → コンソール/debug コマンド。
- → `0xFDE` の SetFloat は「コンソール `set trait ... string ...`」でのみ到達。通常 XML/ゲームプレイ経路は 0。`0xFDE` 例外は gameplay では実質不要、console では到達可能。`[確定(命令)]`
- **user0 の tile**: `0x5b5034` は `call 0x402e30`(sprintf) 直後に `[esi+0x2c]`（テキスト tile）へ SetString(user0)、`0x5b5049` は別 tile `ebx`（リスト pane）へ SetFloat(user0)。→ 同一 tile に両型は来ない。`[部分確定]`
- **`0xb3b0b0` bucket0**: index（`esi*16`）の導出と「bucket0 のみ drain」の理由は未確定（teardown `0x58bd50` は bucket0 固定）。`[部分確定]`
- **GetFloat(user0) 125 site の receiver**: item tile か menu か未分類。`[部分確定]`

## trait id 表（実測・登録解決 2026-12-11）

`0x58A0A0` 登録列を文字列へ解決して確定:
- `0xFCA`=**height**、`0xFCB`=width、`0xFD2`=zoom、`0xFD3`=font、`0xFD4`=wrapwidth、`0xFD5`=wraplimit（**dead**）、`0xFD6`=wraplines、`0xFD8`=**ishtml**、`0xFDE`=string、`0xFEF`=**pagecount**、`0xFF0`=xdefault、`0xFAE`=user0、`0xFE1`=clicked、`0xFDD`=mouseover。
- **訂正**: 旧記述「0xFCA=ishtml」は誤り。**0xFCA=height、0xFD8=ishtml**。

## パイロット入力（AA 実測）

- `BOOK.DESC` はマークアップ有り（先頭 200 件中 129 件、`<br`=1583）。→ ishtml 分岐は**実装対象**。
- ishtml reader = 単一 site `0x592493`（getTraitFloat 0xFD8）→ false=`0x576670`(plain) / true=`0x578c10`(HTML)。`<br>` 強制改行 = **0x0A 挿入**（`0x585156`）。
- 折り返し: `0x58E870` に高さ引数なし。height(0xFCA) は内部 read、height/width/pagecount は**出力**（`0x592951`/`0x59293d`/`0x5928fe`）。縦制約は `wraplines`(0xFD6)。`book_menu.xml` は wraplines 未設定・`<height> 600`(window)・`<ishtml> true`。
- font(0xFD3) は **1-based id** → `int(font-1)` を `0x576a30`（font manager）`[eax+edi*4]` で解決。描画は font 再解決しない（組版時のみ）。
