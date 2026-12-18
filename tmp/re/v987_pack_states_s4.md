id: v987
title: 未確認
claim: 未確認
status: hypothesis
kind: 裁定
targets: 0x136, 0x685530, 0x602b60, 0x5e02e0, 0x5e0340, 0x4fbf90, 0x5f1590, 0x18, 0x64b650
evidence: 推測, v954_claim_audit.tsv
parent: v944
split: none
created: 2026-12-18
claims:
  - {target: 0x136, status: hypothesis, text: "- 状態 1..10 の高レベル名称（「GetUp from Chair/Bed」「Mount/Dismount」等は分類・action からの対応付けで、状態番号自体に文字列名は付いていない）。特に `bl = ([this+0x136] < 10)` のペア {1..5}/{6..10} の意味は未確定（`[this+0x136]` は家具/アニメのインデックスと思われる: 文字列 `0xa72c28 = \"Missing furniture dynamic idle for marker %d in the editor's idle manager.\"` と `0x650214` の呼出しが根拠。ただし `[推測]` を含む）。"}
  - {target: 0x685530, status: hypothesis, text: "- `0x685530` / `0x683d80` / `0x4aebe0` の厳密な数式（距離・角度・アニメ時間のどれか）は引数構造までで、意味名は未確認。`0xb36c18` は .data の実行時初期化グローバル（静的ファイル値は `0xba6ba9a4` で、実行時に何へ書かれるか未確認）。"}
  - {target: 0x602b60, status: hypothesis, text: "- `0x602b60` の変数 state 引数 `ebx`（対象オブジェクト vtable `+0x18c` の戻り値）の値域は未確認。state 値全数を 0..10 としたのは setter 即値・直接書込み・分岐表に基づく。"}
  - {target: 0x5e02e0, status: hypothesis, text: "- `0x5e02e0(actor,1)` / `0x5e02e0(actor,0)` が返すオブジェクトの厳密なクラス名（base の `+0x68+0x10` が PKID リスト保持先であることはローダ側 `0x51de47`/`0x528029` の `0x468380` 呼出しと `0x67b1e0` append で確認、クラス名は未確定）。"}
  - {target: 0x5e0340, status: hypothesis, text: "- `0x5e0340`（`0x64a380` から呼ぶ `0x5692e0` 経由の PSDT 比較・並べ替え）が通常の `0x569020` 選択より先に走るか後か、および `0x5f1590` の全呼出し元 34 箇所のうちどれが会話/スクリプト/パッケージ更新由来かの分類は未確認。"}
  - {target: 0x4fbf90, status: hypothesis, text: "- `0x4fbf90` の event code `0x800` / `0x200` の意味（イベント名）はイベント配送先 `0x4fb580` の内部まで未追跡。"}
  - {target: 0x5f1590, status: hypothesis, text: "- `0x5f1590` の引数 `[esp+0x14]`（bl）・`[esp+0x18]` の呼出し側での意味は一部未確認。"}
  - {target: 0x18, status: hypothesis, text: "- 型 0（Find）の分類 `+0x18` は PLDT/PTDT の型により 0..3,22,26 等へ分岐する複雑経路（`0x5672e7-0x567603`）で、本報告では代表 3 件の個別分類値は算出していない。type 0..11 の分類完全表は未作成。"}
  - {target: 0x64b650, status: hypothesis, text: "- `0x64b650`（clone copy）の呼出し元と、セーブ復元後の再開時に `0x650030`/`0x649340` が復元状態 4/9/5/10 をどう処理するかの実機確認は未実施。"}

## 未確認

- 状態 1..10 の高レベル名称（「GetUp from Chair/Bed」「Mount/Dismount」等は分類・action からの対応付けで、状態番号自体に文字列名は付いていない）。特に `bl = ([this+0x136] < 10)` のペア {1..5}/{6..10} の意味は未確定（`[this+0x136]` は家具/アニメのインデックスと思われる: 文字列 `0xa72c28 = "Missing furniture dynamic idle for marker %d in the editor's idle manager."` と `0x650214` の呼出しが根拠。ただし `[推測]` を含む）。
- `0x685530` / `0x683d80` / `0x4aebe0` の厳密な数式（距離・角度・アニメ時間のどれか）は引数構造までで、意味名は未確認。`0xb36c18` は .data の実行時初期化グローバル（静的ファイル値は `0xba6ba9a4` で、実行時に何へ書かれるか未確認）。
- `0x602b60` の変数 state 引数 `ebx`（対象オブジェクト vtable `+0x18c` の戻り値）の値域は未確認。state 値全数を 0..10 としたのは setter 即値・直接書込み・分岐表に基づく。
- `0x5e02e0(actor,1)` / `0x5e02e0(actor,0)` が返すオブジェクトの厳密なクラス名（base の `+0x68+0x10` が PKID リスト保持先であることはローダ側 `0x51de47`/`0x528029` の `0x468380` 呼出しと `0x67b1e0` append で確認、クラス名は未確定）。
- `0x5e0340`（`0x64a380` から呼ぶ `0x5692e0` 経由の PSDT 比較・並べ替え）が通常の `0x569020` 選択より先に走るか後か、および `0x5f1590` の全呼出し元 34 箇所のうちどれが会話/スクリプト/パッケージ更新由来かの分類は未確認。
- `0x4fbf90` の event code `0x800` / `0x200` の意味（イベント名）はイベント配送先 `0x4fb580` の内部まで未追跡。
- `0x5f1590` の引数 `[esp+0x14]`（bl）・`[esp+0x18]` の呼出し側での意味は一部未確認。
- 型 0（Find）の分類 `+0x18` は PLDT/PTDT の型により 0..3,22,26 等へ分岐する複雑経路（`0x5672e7-0x567603`）で、本報告では代表 3 件の個別分類値は算出していない。type 0..11 の分類完全表は未作成。
- `0x64b650`（clone copy）の呼出し元と、セーブ復元後の再開時に `0x650030`/`0x649340` が復元状態 4/9/5/10 をどう処理するかの実機確認は未実施。

---

