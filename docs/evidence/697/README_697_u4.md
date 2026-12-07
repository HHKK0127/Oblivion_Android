# v697 U-4 実機観測（#211）

- device: emulator-5554 / SDK 34 / wm size 1920x1200 / focus com.example.oblivion/MainActivity
- fixture: 単一テストレース "A test race (A)"。chargen は Race ページ（Gender / Race / Done）のみ。
- 操作: `input tap 172 322`（Gender コントロール）→ `01`。`input keyevent 4`（ESC/back）→ `02`。
- 結果: `00`=open / `01`=00 と同一（Gender タップ無反応）/ `02`=00 と同一（back で chargen は閉じない）。
- 判定: **外見ウィジェット（Hair/Eyes/Color）が無い fixture のため「外見を変えて中断」を観測できない**。U-4 は未完了（完全な chargen fixture が必要）。
