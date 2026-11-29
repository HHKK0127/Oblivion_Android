# #197 実機確認 — maxHealth = 2 × Endurance（Nord 100 / Argonian 60）

- **日付**: 2026-11-29
- **端末**: emulator-5554（`sdk_gphone64_x86_64`）
- **画面**: `wm size` 実出力 = `Physical size: 1920x1200` / `Override size: 1280x960`。`wm density` = `Physical density: 240`。`user_rotation` = `1`。＝ #195/#204 と同じ変換（`s=0.90625` / origin=(150.625,176.719)）。
- **APK の鮮度**: `app/build/outputs/apk/debug/app-debug.apk` の mtime = `2026/11/29 15:43:42`（ビルド開始 `2026-11-29 15:36:38` より後。`BUILD SUCCESSFUL in 7m 3s`）。`adb install -r` = `Success`。
- **ゲームデータ**: 実 `Oblivion.esm`（fallback 経路。logcat `Loading ESM game data (fallback, no plugins.txt)`）。
- **ログの時刻**: 端末は UTC。ホスト JST 15:48 ≒ 端末 06:48。

## 手順（座標は device px。描画矩形は #209 でズレるため当たり判定座標を使う）

| 操作 | 座標 |
|---|---|
| タイトル New | (485, 682) |
| Main → Race | (377, 219) |
| Race 右半分（Nord 選択。説明文が Argonian→Nord に変化） | (490, 303) |
| Done（Race→Main） | (523, 732) |
| Done（Main→確認ダイアログ） | (523, 732) |
| ダイアログ Yes | (640, 452) |

Argonian は既定 index 0 なので race トグルを押さない。**2 run の間で `am force-stop com.example.oblivion`** を挟む（プロセスが生きていると `player.raceFormID` が残り、Argonian の run で Nord が復元される）。

## 結果（`adb logcat`、`NpcManager`）

### run 1 — Nord（race 右 1 回）

```
11-29 06:48:20.041 24365 24365 I NpcManager: Race applied to player: Nord (skillBonuses=6, spells=3, attrs=ATTR)
11-29 06:48:20.041 24365 24365 I NpcManager: chargen commit applied: race=0x000224FD hp=100/100 str=50 end=50 gender=0
```

### run 2 — Argonian（race トグル無し＝既定 index 0、fresh プロセス）

```
11-29 06:50:51.225 24706 24706 I NpcManager: Race applied to player: Argonian (skillBonuses=7, spells=3, attrs=ATTR)
11-29 06:50:51.225 24706 24706 I NpcManager: chargen commit applied: race=0x00023FE9 hp=60/60 str=40 end=30 gender=0
```

- Nord: `end=50` → `hp=100/100`（2 × 50）。
- Argonian: `end=30` → `hp=60/60`（2 × 30）。`str=40` も併せて確認（ATTR が Endurance=30 で入った裏取り）。
- 2 run の `race=` は別 formID（`0x000224FD` ≠ `0x00023FE9`）。

## 合格条件との対応

| 条件 | 結果 |
|---|---|
| Nord で maxHealth 100 / health 100 | ✓ `hp=100/100` |
| Argonian で maxHealth 60 / health 60 | ✓ `hp=60/60` |
| Argonian の Endurance が 30 で入る | ✓ `end=30`（＋`str=40`） |
| 2 run が別 formID | ✓ `0x000224FD` / `0x00023FE9` |

## 限界（#204 device.md と同じ）

- **Nord→Argonian の 1 セッション内切替（health 100 → 60 の追従）は実機で踏めない。** chargen は commit 後に `setChargenUi(None)` で閉じ、console の文字入力 JNI が無いため adb から `chargenpanel` を開き直せない。
- 切替時の追従（`refill=true` で health が新 max へ全快）は **host テスト**が押さえる: `race_sex_panel_tests.cpp` の `health: Endurance 50 -> 30 refills health to the new max`（100→60）と `health: Endurance 30 -> 50 raises maxHealth and health (60 -> 100)`。
- 生スクショは Bethesda アセットを含むためコミットしない（`docs/evidence/README.md`）。raw logcat は `artifacts/197-device/`（`/artifacts/` は gitignore）。
