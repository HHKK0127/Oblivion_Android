# 台帳の欠落（RE セッションが idle になったら `00_numbering_ledger.md` へ畳む）

2026-12-08 時点の `tmp/re/00_numbering_ledger.md` と `tmp/re/` の実ファイルを突合した結果。
RE セッションが台帳を live 編集しているため、**本ファイルは新規作成のみ**。台帳本体は read-only とする。
畳んだらこのファイルは削除する。

## 台帳に行が無い（ファイルは実在・コミット済み）

| 番号 | ファイル | 備考 |
|---|---|---|
| v708b | `v708b_marker_hold_check.md` | 押下中 marker の画素差 0 の切り分け（#234 ③ / t#228）。tail 単独・CHAIN/FAMILY 前消費・widgetForId・Legacy・canvas/device 座標系・`isVisible` 非対称の各仮説を [確定負]。残候補は「タップ→行の対応」or 別 APK。[未確定] |
| v709 | `v709_save_name_and_race0_guard.md` | 保存名 `[0xB39440]`（#20）と race=0 ガード（#16） |
| v710 | `v710_marker_vs_rowheight.md` | 押下 marker の寸法 vs 行高 93 / Done 44（t#228 / #234 ③） |
| v711 | `v711_walk_time_x86.md` | `walkRecordsComplete` の x86 所要。トップレベル 57 要素、中央値 ≈0.001 ms（#18 と独立一致） |

## 訂正: 「v697* は存在しない」は古い

台帳末尾の「`tmp/re/v680*`/`v682*`/`v695*`/`v697*`/`v699*`/`v700*`/`v703*` はファイルが存在しない」のうち、**v697 は該当しない**。`tmp/re/v697_appearance_live_cancel.md` は実在し、台帳にも行がある（v697）。

## 再確認: 実在しない番号（2026-12-08）

`v680` / `v682` / `v695` / `v699` / `v700` / `v703`（`ls tmp/re/<番号>*` が空）。

## 未収録（台帳自身が明記済み）

`v683`〜`v696` は台帳末尾に「未反映」と明記されている（未解消）。本ファイルでは重複して列挙しない。
