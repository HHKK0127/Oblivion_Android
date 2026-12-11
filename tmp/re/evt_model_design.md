# 評価モデル設計（書込同期・イベント駆動）— port イベント化の前提（2026-12-11）

- 出典: lane S/X/Y（v840/v890/v990）＋ 本便の objdump 実読。`app/` 非接触（設計のみ）。
- 目的: パイロット項目 3（`clicked` パルス・`user3`=0）を通すための評価器イベント化の仕様。

## 原作モデル（確定）

- **式評価は trait 書込に同期**。`SetFloat`/`SetString` 系（`0x58ca40`/`0x58cb48`/`0x58cbcf`/`0x58cc35`/`0x58cc4a`/`0x58cd15`）が `0x58bee0` を call。**per-frame 評価は無い**（`call 0x58bee0` の呼出元 8 件 = setter 7 ＋ batch 1、フレームループ 0）。`[確定(命令)]`
- **書込経路**: `SetFloat` → 依存 relink（`0x588930` = `[ebx+0x10]`→`[edi+4]` のリンク張替え）→ 当該タイル評価（`0x58bee0`）。
- **再入ガード**: `0x58bad0`（100 要素のグローバルタイルスタック `0xb3af10` / count `0xb3b0ac`、**全 100 要素走査**、既評価中なら TRUE→評価器 skip、末尾 `0x58c93b`/`0x58c947` で pop）。A→B→A も検出。`[確定(命令)]`
- **溢れ**: push は `count` を使い**境界チェック無し**。深さ 100 で `0xb3b0a0`（`[0xb3b0a1]` 抑制フラグ隣接）へ OOB。実用上未到達。`[確定(命令)]`
- **バッチ抑制**: `[0xb3b0a1]`（立っていると trait `0xFA2`=`class` 以外 skip）。解除 `0x58cf97` 後、`[ebp+0x18]` の依存リストを歩いて一括評価（`0xFA2` は除外）。`0xFA2` = `class`（TileMenu SetTrait `0x591C50` が factory `0x587D20` 用に設定。v792）。`[確定(命令)]`
- **dirty `[esi+0x1a]`**: `0x58ca06` で SetFloat 毎に立つ。**SetString 内部 `0x58ca50` が `mov bl,[esi+0x1a]` で読み、`mov BYTE [esi+0x1a],0` でクリア**（save/clear）。→ **未使用ではなく、文字列 setter で消費される**。`[確定(命令)]`（前便の「vestigial」は狭すぎる検索で誤り。撤回）
- **SetString は評価器を呼ばない**: `0x58ced0` → `0x58ca50` に `call 0x58bee0` が **0 件**。文字列 trait は Float の同期評価経路に乗らない（名前欄は直接 read と推定）。`[確定(命令)]`

## port 実装項目

1. **依存逆引き**: key = `(tile, trait)` → 消費者ノード列。`SetFloat` で relink（依存追加順を保存＝評価順）。
2. **書込経路**: `SetFloat`/`SetString` → relink → 依存評価。再入スタックで既評価中は skip。
3. **再入スタック**: 全走査、配列 **101**（フラグ隣接 OOB 回避）、深さ上限 **64**、上限時 **WARN**（黙って通すと式の循環で値が固まる）。
4. **バッチ抑制フラグ＋解除後一括**。`0xFA2`(`class`) は常時伝播（抑制中も評価、一括から除外）。
5. **自己参照式**（`user0`/`user7` 型）はイベント駆動で自然に 1 回。**per-frame フォールバックを併用しない**（併用すると二重加算）。
6. **dirty は SetString で使われる**（`0x58ca50` の save/clear）。Float 経路では未使用。文字列の伝播を実装するなら `[tile+0x1a]` 相当（save/clear）を残す。Float だけなら不要。**SetString は評価器を呼ばない**（`0x58bee0` 0 件）ので、名前欄は直接 read で扱う。
7. **評価順**は依存追加順（relink 順）。順序依存の式があるかは未確定なので順序を保存する。

## パイロットへの含意

- 項目 3（`clicked` パルス・`user3`=0）は「評価器のイベント化（1〜4）」が前提。per-frame のまま回すと `user0`/`user7` は動かない。
- 項目 1・2・4（ページ分割一致／`pagecount` ESM 由来／退行なし）は評価モデルと独立に着手可。

## 未確認

- `0xFA2` の文字列（`0xa628d8`）の実読（canon の `class` を exe で裏取り）。
- tile `+0x1a` の読み手（135 件のうち tile か）。
- 前便 4〜8: 行 `user0` の C++ consumer／`93` の由来／同時押し理由／`SetString` 同期評価／`min`/`max` 向き。
