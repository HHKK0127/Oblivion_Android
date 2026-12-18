id: v784
title: v784 — L2 適用ランブック（t#235 → #234⑤ → J → Part B）
claim: 判定語: [確定(アドレス)] / [確定(コード)] / [部分確定] / [推測]。
status: confirmed
kind: 確定
targets: 0x960, 0x1200, 0x5C4630, 0x5C472D
evidence: 部分確定, 推測
created: 2026-12-09
split: none
claims:
  - {target: b3d0fda1, status: hypothesis, text: "- 最終更新: 2026-12-09（HEAD `b3d0fda1`。陳腐化チェック時点 `3ad04c6e`）。"}
  - {target: 806ef22e, status: hypothesis, text: "git log --oneline 806ef22e..HEAD -- \\"}
  - {target: 806ef22e, status: hypothesis, text: "- 2026-12-09 記録: S=`git apply --check` **OK**、両ファイル `806ef22e` 以降 変更 **0 件** → 陳腐化なし（`v764` / `v745_d10` ヘッダに「最終検証」記録済み）。"}
  - {target: 0x960, status: hypothesis, text: "- 実機/エミュレータは `pm clear` から**既定経路 3 run**。エミュレータは **1280x960 / 240dpi / rotation 1 固定**。"}
  - {target: 0x1200, status: hypothesis, text: "| 1920x1200 | 1.50000 | 1.25000 | 1.25000 | **1.25000** |"}
  - {target: 0x960, status: hypothesis, text: "| 1280x960 | 1.00000 | 1.00000 | 1.00000 | **1.00000** |"}
  - {target: 0x0, status: hypothesis, text: "| 0x0 | 0.00000 | 0.00000 | 0.00000 | 1.00000 |"}
  - {target: 0x1200, status: hypothesis, text: "- 受入: 1920x1200 で `s`==1.25、1280x960 で `s`==1.0（机上一致）。実機は §3 と同条件で確認。"}
  - {target: b887d2ff, status: hypothesis, text: "基点 SHA = `b887d2ff`。`app/` を触る最初の commit の前に、下記を上から消化する。"}
  - {target: 0x5C4630, status: hypothesis, text: "| 6 | **A**: `jmp`/`loop`/`jecxz` census（`0x5C4630`-`0x5C472D`）＝ 0 件で C 閉（済、`v800` 追補5） | `v800_user3_persistence.md` |"}
  - {target: 806ef22e, status: hypothesis, text: "- 陳腐化チェック: S=`git apply --check` OK、`renderer.cpp`/`ui_draw_helper.cpp` とも `806ef22e` 以降 変更 0 件（HEAD `3ad04c6e`）。"}
値表: claims.tsv#43250-43260, targets.tsv

# v784 — L2 適用ランブック（t#235 → #234⑤ → J → Part B）

- 目的: **L2（実装許可）到着後に迷わず適用する**ための手順を 1 ファイルに固定する。**L1 中は実行しない**（本書は report-only の計画）。
- 前提: `app/` は L1 中は編集禁止。パッチ・設計は `tmp/re/` に置く（`v764` / `v767` / `v745_d10`）。
- 最終更新: 2026-12-09（HEAD `b3d0fda1`。陳腐化チェック時点 `3ad04c6e`）。
- 判定語: `[確定(アドレス)]` / `[確定(コード)]` / `[部分確定]` / `[推測]`。

---

## 0. 陳腐化チェック（適用の直前に必ず再実行）

```bash
# S（t#235）: パッチ本文の diff フェンス（v764:88-191）を抽出して check
sed -n '88,191p' tmp/re/v764_t235_patch.md > /tmp/opencode/v764_t235.patch
git apply --check /tmp/opencode/v764_t235.patch

# 対象ファイルが基準以降で動いていないか
git log --oneline 806ef22e..HEAD -- \
  app/src/main/cpp/engine/renderer.cpp \
  app/src/main/cpp/ui/ui_draw_helper.cpp
```

- 落ちたら**基準 commit から作り直す**（手直しで済ませない）。
- 2026-12-09 記録: S=`git apply --check` **OK**、両ファイル `806ef22e` 以降 変更 **0 件** → 陳腐化なし（`v764` / `v745_d10` ヘッダに「最終検証」記録済み）。
- D10 は統一 diff でなく C++ 断片のため `git apply` 対象外。前提行（`kGenericBorder`=`ui_draw_helper.cpp:444` / `drawGenericBackground`=`452` / `cleanup`=`336` / 匿名名前空間=`9-35`）の一致で検査する。

---

## 1. 適用順（1 段 = 1 コミット、混ぜない）

| 段 | 内容 | 対象 | 検証 |
|---|---|---|---|
| S | `t#235` パッチ（v764、3 ハンク） | `app/src/main/cpp/engine/renderer.cpp` | 受入 3 点（§2） |
| — | 前後比較（S） | 実機/エミュレータ | §3 |
| #234⑤ | `UIDrawHelper::canvasScale` 新設＋`s` の定義点を canvasScale へ（cap 無し） | `ui_draw_helper.h` / `ui_draw_helper.cpp` / `race_sex_panel.cpp:602` | §4 |
| J | 残り 5 行を canvasScale へ | `loading_screen.cpp:119/170/188/222` ＋ `ui_inventory_panel.cpp:374` | §4 |
| Part B | D1〜D10（**D10 を先頭**に単独適用） | `ui_draw_helper.cpp` 他（v745） | E1〜E11（§5） |

- S の適用: `git apply /tmp/opencode/v764_t235.patch`。
- #234⑤＋J = **一様 `min` の全 6 出現**（`race_sex_panel.cpp:602` 1 ＋ `loading_screen.cpp` 4 ＋ `ui_inventory_panel.cpp:374` 1）。**cap 4.0 は外す**（最終裁定）。**軸別の `1280*sx` は device 維持**（`ui_container_menu`/`ui_sleep_wait_menu` は J から落下）。
- Part B の D10 は手で `ui_draw_helper.cpp` に当てる。**D10 を最初に当てて単独検証**（他の D と独立）。

---

## 2. S（t#235）の受入 3 点

- ① 押下で marker が出る。
- ② パネル外の title タッチが title に届く。
- ③ gesture owner が一貫（同一 gesture 中に owner が切り替わらない）。
- 参照: `v764` §判定（条件1〜3）。**§未確認「実機未確認」を解消してから PASS**（ホスト緑を完了と呼ばない）。

---

## 3. 前後比較（S / #234⑤）

- 実機/エミュレータは `pm clear` から**既定経路 3 run**。エミュレータは **1280x960 / 240dpi / rotation 1 固定**。
- before/after は**同一構図・同一条件**。証拠は `docs/evidence/235/`（修正前 repro あり）／`docs/evidence/234/`。
- 画面寸法を扱うので `adb shell wm size` と `adb shell dumpsys window | grep -i inset` の出力を `docs/evidence/<ticket>/` に残す（nav bar 控除で `layoutScale` が変わる）。

---

## 4. #234⑤ / J の机上一致

- 定義: `UIDrawHelper::canvasScale(W,H) = min(W/1280, H/960)`（`ui_draw_helper.h`）。非正入力は `1.0`。
- 検算（v767 F5, python3 実測を引用）:

| 入力 | sx | sy | `min` | `canvasScale` |
|---|---:|---:|---:|---:|
| 1920x1200 | 1.50000 | 1.25000 | 1.25000 | **1.25000** |
| 1280x960 | 1.00000 | 1.00000 | 1.00000 | **1.00000** |
| 0x0 | 0.00000 | 0.00000 | 0.00000 | 1.00000 |
| -1x100 | -0.00078 | 0.10417 | -0.00078 | 1.00000 |

- J は各 site の `std::min(scaleX, scaleY)` / `std::min(w/kCanvasWidth, h/kCanvasHeight)` を `UIDrawHelper::canvasScale(...)` に置換する（**5 行**。`race_sex_panel.cpp:602` は #234⑤ 側）。
- 受入: 1920x1200 で `s`==1.25、1280x960 で `s`==1.0（机上一致）。実機は §3 と同条件で確認。

---

## 5. Part B の E1〜E11

- E1〜E11 は `v745b_partb_scope.md` §E。E7/E8/E8'（wrap/ishtml）、E9/E10（`subtitle_system`/`ui_message_box` 回帰）、**E11a/E11b（D10 9-slice UV）**。
- D10 の期待値: E11a=TL/TR で UV が異なる、E11b=`width/filewidth`=`800/1024`=`0.781`（`0..1` でない）。
- D1/D2/D4/D5 は `text_wrap.cpp` を変更 → E9/E10 を**必ず前後比較**（`ui_message_box` 側のコードは触らない）。

---

## 6. ロールバック

```bash
git checkout -- app/src/main/cpp/engine/renderer.cpp
git checkout -- app/src/main/cpp/ui/ui_draw_helper.cpp app/src/main/cpp/ui/ui_draw_helper.h
git checkout -- app/src/main/cpp/ui/loading_screen.cpp
git checkout -- app/src/main/cpp/ui/ui_inventory_panel.cpp
git checkout -- app/src/main/cpp/ui/race_sex_panel.cpp
```

- 各段は**適用前に commit 済み**の状態から始める。段が落ちたら上記で戻し、**その段だけ**やり直す（他段を巻き込まない）。
- 段ごとに commit（`git add` はパス列挙、`precheck && commit`）。`git add -A` 禁止。

---

## 7. 禁止・注意

- **比較（before/after）中は `app/` を動かさない**（ビルド中に編集すると after が混ざる）。
- 共有ファイル `engine/renderer.cpp` は**S のみ**が触る。Panel レーンの関数（`race_sex_panel*` / `ui_toggle*` / `chargen_commit*`）と同時に触らない。
- **通すために検証を弱めない**（アサーション緩和・スコープ縮小・skip・snapshot 再基準化で緑にしない）。弱めたら「弱めた」と書く。
- 実機未確認の項目は「実機未確認」と明記し、確認するか壊れている前提で扱う。

---

## 8. L2 後の走査リスト（`app/src/main/cpp`、最初の commit 前に実行）

基点 SHA = `b887d2ff`。`app/` を触る最初の commit の前に、下記を上から消化する。

| # | 項目 | 出典 |
|---|---|---|
| 1 | v789 の 10 パターン走査（古い断定コメントを先に掃く） | `v789_canon_consistency.md` §1 |
| 2 | v790 trait 消費の 2 経路（即値 + XML 名前解決） | `v790_trait_consumer_paths.md` |
| 3 | v792 per-menu 仮想 click / `clicked`=数値パルス（bool 不可） | `v792_menu_cmd_clicked.md` |
| 4 | v791 `clickedfunc` dead（発火は `id`→menu cmd） | `v791_click_line_repeat.md` |
| 5 | v800 `user3` 2 母集団 / `user0` owner 別義（追補5 C/D） | `v800_user3_persistence.md` |
| 6 | **A**: `jmp`/`loop`/`jecxz` census（`0x5C4630`-`0x5C472D`）＝ 0 件で C 閉（済、`v800` 追補5） | `v800_user3_persistence.md` |
| 7 | **B**: `bar.user7` の供給元と `slider.user0` の XML consumer → step 0.04 の流れ先 | `v800_user3_persistence.md` 追補5 B |
| 8 | `last()` の意味の乖離（`menu_xml_interpreter.{cpp,h}`） | `v800_user3_persistence.md` §未確認 |

- 5 の `user0` 再計算元（退避先の存在）は `click 結果の永続化` 項で**未検証のまま**維持。

---

## 来歴

- 目的: L2 到着時の適用を 1 ファイルで固定（ユーザー指示 2026-12-09）。S=`v764`（`t#235`）／#234⑤=`v767`（canvasScale）／J=`v767` F2 の残り 5 行／Part B=`v745b_partb_scope`・`v745_d10`。
- 陳腐化チェック: S=`git apply --check` OK、`renderer.cpp`/`ui_draw_helper.cpp` とも `806ef22e` 以降 変更 0 件（HEAD `3ad04c6e`）。
- **L1（report-only）**: 本書は計画のみ。`app/` 未編集・非ビルド。
