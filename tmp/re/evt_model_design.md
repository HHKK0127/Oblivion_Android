# 評価モデル設計（書込同期・イベント駆動）— port イベント化の前提（2026-12-11）

- 出典: lane S/X/Y（v840/v890/v990）＋ 本便の objdump 実読。`app/` 非接触（設計のみ）。
- 目的: パイロット項目 3（`clicked` パルス・`user3`=0）を通すための評価器イベント化の仕様。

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
