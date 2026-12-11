# 評価モデル設計（書込同期・イベント駆動）— port イベント化の前提（2026-12-11）

- 出典: lane S/X/Y（v840/v890/v990）＋ 本便の objdump 実読。`app/` 非接触（設計のみ）。
- 目的: パイロット項目 3（`clicked` パルス・`user3`=0）を通すための評価器イベント化の仕様。

## 原作モデル（確定）

- **式評価は trait 書込に同期**。`call 0x58bee0` の呼出元 8 件の内訳は次の通り（**値 setter 2・依存/観測登録 3・flush・batch**）。**per-frame 評価は無い**。`[確定(命令)]`
  - `0x58ca40` = **SetFloat**（`0x58ca00`、`[esi+4]` に float 書込→ eval）
  - `0x58cb48` = **SetString**（`0x58ca50` 内部、`[esi+8]` に文字列書込→ eval。**dirty!=0 または文字列変化のときだけ**）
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
- **dirty `[esi+0x1a]`**: `0x58ca06` で SetFloat 毎に立つ。**SetString 内部 `0x58ca50` が `mov bl,[esi+0x1a]` で読み（`0x58ca7d`）、`mov BYTE [esi+0x1a],0` で無条件クリア（`0x58ca88`）、直後に `test bl,bl; jne 0x58cb2e`（`0x58cae7`）で分岐**。→ **未使用ではなく、分岐に使われる**（save→clear→分岐）。`[確定(命令)]`（前便の「vestigial」は狭すぎる検索で誤り。撤回）
- **SetString は評価器を呼ぶ（前便撤回）**: `0x58ced0`(SetString) → `0x58ca50` は、**dirty!=0 または文字列が変化したとき** `0x58cb48: call 0x58bee0` を実行する。前便「0 件」は呼出元 `0x58ced0` 側だけを見て、**callee `0x58ca50` 内部の call を見落とした誤り**。→ 文字列 trait も Float と同じ書込同期評価に乗る。`[確定(命令)]`

## port 実装項目

1. **依存逆引き**: key = `(tile, trait)` → 消費者ノード列。`SetFloat` で relink（依存追加順を保存＝評価順）。
2. **書込経路**: `SetFloat`/`SetString` → relink → 依存評価。再入スタックで既評価中は skip。
3. **再入スタック**: 全走査、配列 **101**（フラグ隣接 OOB 回避）、深さ上限 **64**、上限時 **WARN**（黙って通すと式の循環で値が固まる）。
4. **バッチ抑制フラグ＋解除後一括**。`0xFA2`(`class`) は常時伝播（抑制中も評価、一括から除外）。
5. **自己参照式**（`user0`/`user7` 型）はイベント駆動で自然に 1 回。**per-frame フォールバックを併用しない**（併用すると二重加算）。
6. **dirty は SetString で使われる**（`0x58ca50` の save→clear→`test bl,bl` 分岐）。Float 経路では未使用。文字列の伝播を実装するなら `[tile+0x1a]` 相当（save/clear/branch）を残す。**SetString も評価器を呼ぶ**（`0x58cb48`、変化時のみ）ので、名前欄もイベント駆動で更新される。加えて name の read は `0x588c10`（GetTrait）で直接引ける場合がある（`0x592304`/`0x592314` が `push 0xfde; call 0x588c10` で値取得→比較）。`[確定(命令)]`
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
