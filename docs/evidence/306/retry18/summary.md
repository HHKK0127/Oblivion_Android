# #306 裁定 18 再試行サマリ（実機 G0011K0602760BPN、2026-12-18）

- 往復 1（既受入・retry17）: PID 10644。native 1920x1200 → 640x360 → native、ANR=0 / 0x501=0 / GL error=0 / Fatal=0。既受入のまま保持。
- 往復 2〜3（本再試行）: 新プロセス **PID 14626**、native 1920x1200。
  - `hide_error_dialogs` は設定しない（終始 null）。`user_rotation 1` は往復の復帰手順として使用。
  - 往復 2: `round2_down`（640x360: Activity 再生成 1、ANR=0、0x501=0、GL error=0、Fatal=0）→ `round2_up`（`wm size reset`: 1200x750 で再生成 1 → `user_rotation 1`: 1920x1200 で再生成 1 → 予期せぬ `Exit requested` で Activity 終了、同一 PID のまま `am start` で再起動 1）。native で再ナビゲート・5 コマンド・readbook/closebook。
  - 往復 3: `round3_down`（640x360: 再生成 1、ANR=0、0x501=0、GL error=0、Fatal=0）→ `round3_up`（`wm size reset`: 1200x750 再生成 1 → `user_rotation 1`: 1920x1200 再生成 1 → 回転が 0 に戻り 1200x750 再生成 1 → 最終 `user_rotation 1`: 1920x1200 再生成 1）。native で再ナビゲート・5 コマンド・readbook/closebook。
  - 往復 2〜3 合計: Activity 再生成 **9 回**（起動時 onCreate を除く）。全期間 PID **14626** 同一。全ログで **0x501=0 / GL error=0 / Fatal signal=0 / FATAL EXCEPTION=0 / ANR=0 / am_kill=0 / am_proc_died=0**。
  - ANR が 0 件のため Wait ダイアログ・タップ・スタックは発生せず（採取対象なし）。
  - 予期せぬ `Exit requested`（16:04:51.963）: 画面回転待機中に `GLSurfaceView touch DOWN at (846.5596, 1001.166)` があり、Launcher の Exit に該当して Activity 終了。PID 14626 は生存で、`am start` により同一 PID で再開。停止条件（PID 変化 / am_kill / 0x501 / GL error / Fatal）には該当しない。同様の画面端タッチが複数回記録された（`round2_up_relevant.log` / `round3_up_finalize_relevant.log`）。
  - 撮影: `after3_native.png` / `after3_book_native.png`（1920x1200、PID 14626）。baseline は既受入 `docs/evidence/306/retry17/baseline_native.png` / `baseline_book_native.png` と、同プロセス基準の `baseline_run2_native.png` / `baseline_run2_book.png`（1920x1200）。
  - 画素比較（`pixel_report.txt`）:
    - 既受入 baseline vs after3_native: full mean_abs_diff=2.056 / diff>10=3.575%、NPC region=8.067 / 17.038%（屋外 NPC が NavMesh で歩行するため位置差あり）。
    - 既受入 baseline_book_native vs after3_book_native: full 20.332 / 43.220%、paper region 0.490 / 0.623%。
    - 同プロセス baseline_run2_native vs after3_native: full 1.729 / 3.461%、NPC region 6.196 / 13.998%。
    - 同プロセス baseline_run2_book vs after3_book_native: full 0.105 / 0.095%、paper region **0.000 / 0.000%**（630,000 px 中 diff>10 0）。
- 端末復元: `am force-stop`、`wm size reset`（1200x1920）、`hide_error_dialogs` null、`user_rotation 0`、`screen_off_timeout 60000`、`stay_on_while_plugged_in 15`、9 パッケージ enabled、`lmkd` start、アプリ停止（`cleanup.txt`）。
