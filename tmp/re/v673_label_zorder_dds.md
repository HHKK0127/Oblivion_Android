id: v673
title: v673 — ラベル下の描画スタック（Z 順）と DDS デコーダ実現性
claim: v673 — ラベル下の描画スタック（Z 順）と DDS デコーダ実現性
status: hypothesis
kind: 推測
targets: 0x558
evidence: 本文参照
created: 2026-12-03
split: none
claims:
  - {target: -, status: hypothesis, text: "- 原作 `race_window`（500x558）が `race_background` を不透明 quad で覆うか（EXE のメニュー描画順）。"}
値表: claims.tsv#37343-37343, targets.tsv

# v673 — ラベル下の描画スタック（Z 順）と DDS デコーダ実現性

- チケット: `#217` / `#230`。v664 追補2 の「原作 `(117,59,33)` × 羊皮紙 = 7.19:1」は**ラベルが羊皮紙の直上にある前提**。port でラベルが何の上にあるか、DDS 実装コストを見る。
- 注: 委譲 subagent は無応答で成果物なし。当方が直接調査（コード読みのみ、変更なし）。

---

## 事実

**(a) DDS デコーダは既存 `[コード]`**

- `app/src/main/cpp/assets/dds_loader.cpp:5` = "parsing, **DXT1/3/5/RXGB block decoding and uncompressed mask extraction**"、`GL_COMPRESSED_RGBA_S3TC_DXT1_EXT/DXT3/DXT5_EXT`（`:28-35`）。
- `app/src/main/cpp/assets/asset_manager.cpp:80-82` が `DDSLoader` を初期化、`:700 loadDDSTexture` が `uploadCompressedToGPU()` → 失敗時 `decompressTexture()`。
- → **`center_background.dds`（1024x1024 RGBA）を読める。新規デコーダは不要**。

**(b) Z 順 = panel の不透明背景がラベルの下にある `[コード]`**

- `app/src/main/cpp/ui/race_sex_panel.cpp:884-888` `RaceSexPanel::render()` → `UIPanel::render()`（コメント「the panel background and every child widget」）。ラベルは `:905 e.label_widget->render()`。
- device 実測 `(62,62,73)` はこの panel 背景。`UIPanel` 既定 `(0.1,0.1,0.12,0.9)` 単体では `(24,24,29)`（v664 追補2 の未確定。実測は約 2.4 倍）。
- `renderer.cpp:5427 glClearColor(0.05,0.05,0.06)`（interior fallback）は `(62,62,73)` ではない。

---

## 判定 `[コード]`

- **port のラベルは羊皮紙の直上に無い**（間に `UIPanel` の不透明背景 quad がある）。
- → **`(117,59,33)` を既定にしても、背景を羊皮紙テクスチャに変えなければ 1.21:1 に戻る**（v664 追補2 の警告どおり）。
- **正しい修正はセット**: ①panel 背景を `center_background.dds`（羊皮紙）に、②ラベルを `(117,59,33)` に。**DDS デコーダは既存なので追加コストなし**。

---

## 陰性対照

- 羊皮紙の直上 → `(117,59,33)` = **7.19:1**。
- port の panel 背景上 → `(117,59,33)` = **1.21:1** / parchment `(184,163,125)` = **4.31:1**。
- device 実測（グリフ `(83,83,94)`） = **1.41:1**（ラベルが parchment で描かれていない）。

---

## 未確定

- 原作 `race_window`（500x558）が `race_background` を不透明 quad で覆うか（EXE のメニュー描画順）。
- `generic_background.xml` を使う他メニューの重なり方（共有背景の影響範囲）。before/after を 1 枚採る対象。
- port の `UIPanel` 背景色の合成実式（`(62,62,73)` の出所）。
