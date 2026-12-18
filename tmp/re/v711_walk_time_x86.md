id: v711
title: v711 — `walkRecordsComplete` の所要（x86）と 50 ms 閾値
claim: 判定語彙: [確定(実行)] / [確定(コード)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0x1200
evidence: 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 0x1200, status: hypothesis, text: "- emulator の `wm size` = **1920x1200**（Physical）。chargen は開いていない（アプリは launcher 表示）。"}
  - {target: 0x1200, status: hypothesis, text: "- 2026-12-07 起票。使い捨て harness（repo 外、port 非変更）で host x86_64 計測。emulator は `wm size 1920x1200`・chargen 非表示を記録。実 ESM は `/data/local/tmp` に既存。"}
値表: claims.tsv#38786-38787, targets.tsv

# v711 — `walkRecordsComplete` の所要（x86）と 50 ms 閾値

- 対象チケット: **#18**（loose ESM の完全性検証・landed）／**#4** の「walk 時間」束。
- 対象関数: `app/src/main/cpp/assets/esm_integrity.h::walkRecordsComplete`（inline、`asset_manager.cpp:319` が呼ぶ）。
- 手段: **使い捨て harness**（`/tmp/opencode/walk_time_x86.cpp`・`walk_count_x86.cpp`、repo 外＝**port コード非変更**）。`g++ -O2 -std=c++17`。ESM = `/mnt/d/re/Oblivion.esm`（**277,504,985 B**、md5 `1d276c84cbefb66cb420150801f49f3d`）。
- 判定語彙: `[確定(実行)]` / `[確定(コード)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. 実測値（x86_64 host / WSL, Intel Core Ultra 7 165H）`[確定(実行)]`

| run | walk 時間 |
|---|---|
| 1 | 0.096 ms |
| 2 | 0.002 ms |
| 3 | 0.001 ms |
| （2 回目呼び出し系）r1 | 0.029 ms |
| （同）r2/r3 | 0.001 / 0.001 ms |
| （3 回目呼び出し系）r1 | 0.031 ms |
| （同）r2/r3 | 0.001 / 0.001 ms |

- 結果 `ok=1`（構造完全）を全 run で確認。**中央値 ≈ 0.001 ms（1 回目のみ 0.03〜0.10 ms のコールド効果）**。
- **要素数**: トップレベルは **57 要素のみ**（`count` harness 実測: 1 record = TES4 ヘッダ、56 group）。`total=57, reachEOF=1`。

### 2. なぜ µs か（コード）`[確定(コード)]`

- `walkRecordsComplete` は **トップレベル flat walk**: `isGroupTag` のとき `pos += groupSize` で**グループ内部へ降下しない**（`esm_integrity.h:96-112`）。record は `pos += 20 + dataSize`。
- → 触るのは**先頭 TES4 record + 56 top-level GRUP のヘッダ（各 20 B）だけ**。277 MB の本体は読まない（バッファは既に RAM 上、`out.data()`）。要素は 57 で、ファイル長に依存しない `[確定(コード)]`。
- ヘッダコメントの「1,167,017 records / 85,079 groups」は**ネストを含む総数**（flat walk の訪問数ではない）。

### 3. 計測環境の記録

- **emulator の `/data/local/tmp` には既に実 ESM 277,504,985 B が存在**（prior session の push 済み、`ls -la /data/local/tmp/Oblivion.esm`）。新規 push は不要（容量: `/data` 26G 空き）。
- emulator の `wm size` = **1920x1200**（Physical）。chargen は開いていない（アプリは launcher 表示）。
- **実測は emulator ではなく host x86_64 で実施**（下記の理由）。`walkRecordsComplete` はヘッダのみの inline 関数で、x86_64 の ISA・キャッシュ特性は共通。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| walk 所要（x86） | **中央値 ≈ 0.001 ms**（コールド 0.03〜0.10 ms）。57 要素 | §1 | `[確定(実行)]` |
| 訪問要素数 | **57**（1 record + 56 group）。ファイル長非依存 | §1/§2 | `[確定(コード)]` |
| 50 ms 閾値の妥当性 | 実測 ~0.001 ms に対し **約 5 万倍**。閾値は極端に保守的 | §1 | `[部分確定]` |
| emulator（device x86_64）値 | **未取得**（下記） | §3 | `[未確定]` |
| ARM 値 | **未取得** | — | `[未確定]` |

- **含意**: `walkRecordsComplete` は「GRUP 内部を降下しない」ため **O(トップレベル要素)=57** で、277 MB でも µs。50 ms は安全側に大きすぎるが、**実害はない**（1 回/ロード）。閾値の根拠を「walk が重い」に置くのは誤りで、**正しい根拠は「57 ヘッダの走査」**。

## 陰性対照

- **NC-1（構造欠落は false）** `[確定(テスト)]`: `esm_integrity_tests.cpp` の切り詰め fixture（末尾 32 B 欠落・GRUP 途中切断）で `walkRecordsComplete==false`（既存テストが担保）。
- **NC-2（ファイル長非依存）** `[部分確定]`: 訪問要素 57 で、`pos += groupSize`（スキップ）なので dataSize が巨大でも走査コストは同じ。→ 「277 MB だから重い」の反証。
- **NC-3（host と emulator の差）** `[未確定]`: 同一 ISA だが emulator 未計測。emulator が遅くても 57 ヘッダ程度なら ms 未満の見込み。

## 未確定

- **emulator（device x86_64）と ARM の実測値**。`walkRecordsComplete` の時間ログは port に無く（`asset_manager.cpp` はエラーログのみ）、**コード変更禁止**のため in-app 計測は不可。emulator 計測には Android harness のビルド＋`adb shell` 実行が要る（本便では未実施）。→ 「x86 単独では 50 ms 閾値の根拠として弱い」（ユーザ指摘）はその通りで、device 値は未取得。
- 初回（コールド）の 0.03〜0.10 ms はページフォルト由来か、`std::vector` 確保の都合か未切り分け。

## 来歴

- 2026-12-07 起票。使い捨て harness（repo 外、port 非変更）で host x86_64 計測。emulator は `wm size 1920x1200`・chargen 非表示を記録。実 ESM は `/data/local/tmp` に既存。
- 効くチケット: **#18**（検証コストの根拠）・**#4** 束。device/ARM 値は未取得。
