# #306 実機 G0011K0602760BPN 実 GPU 検証（2026-12-18）

状態: **STOP（ANR）**。BSAs 18/18 配置・APK 導入・ベースライン 2 領域は完了。最初の 640x360 遷移で ANR を検出したため 3 往復を中断した。

2026-12-18 追記: 裁定 14 の再試行は起動時 PID 9285 の許容外 ANR（`14:38:40.657 am_anr`）で停止。停止判定後に誤って PID 9445 で `wm size 640x360` を 1 回実施したが不採用（ANR なし・Activity 再生成、`0x501=0`）。端末設定は復元済み。詳細は `real_gpu_report.txt` と `retry14/`。

- 詳細: `real_gpu_report.txt`
- 事前手順: `runbook.md`
- APK/ビルド: `apk_install.log` / `build.log`
- 転送: `bsa_transfer.log`
- 監視: `adb_watch.log`
- ベースライン: `baseline_npc_10_2.png` / `baseline_book.png`
- ANR 証跡: `recreate1_640x360_excerpt.txt` / `recreate1_640x360_full.log` / `anr_640x360.png`
- 再試行（裁定 14）: `retry14/`（`startup_anr_excerpt.txt`、`retry_stop_full.log`、`round1_now.png`、`cleanup.txt`）

端末設定（一時無効化パッケージ・lmkd・wm size・screen_off_timeout）は停止後に復元済み。BSAs は `/sdcard/OblivionData` とアプリ `files/data` に残留。


2026-12-18 追記（裁定 17）: 改訂版の再試行は往復 1（native 1920x1200 → 640x360 → native、PID 10644 同一、ANR=0、0x501=0）を完了後、往復 2 の `wm size 640x360` で入力ディスパッチ ANR（15:42:45.826、`Waited 5000ms for FocusEvent`）→ `am_kill ... user request after error`（15:42:48.987）→ PID 10644 終了（15:42:52.152）。停止条件「PID 変化」で停止。端末設定は復元済み。証跡は `retry17/` と `real_gpu_report.txt` 追記。

2026-12-18 追記（裁定 18）: 往復 2〜3 を新プロセス PID 14626 で完了（往復 1 既受入は保持）。`hide_error_dialogs` 不使用、全期間 ANR=0 / 0x501=0 / GL error=0 / Fatal=0、PID 14626 同一、Activity 再生成 9 回（`wm size`・`user_rotation`・復帰再起動を含む）。`after3_native.png` / `after3_book_native.png` と画素比較 `retry18/pixel_report.txt` を保存し、端末復元済み。詳細 `retry18/summary.md`。