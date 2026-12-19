# dialogueai エミュレータ確認手順（未実施）

状態: **未実施**（2026-12-20 時点で端末・エミュレータ未接続、実機受入完了ではない）。
対象: worktree branch `314-dialogue-ai` の console 追加コマンド `dialogueai`
（原作 console 表 131 件に無い検証用コマンド。app 独自差分）。

## 前提

- エミュレータは `1280x960 / 240dpi / rotation 1` 固定（AGENTS の受入条件）。
- APK は worktree の変更を含めてビルド・導入する。ESM は不要（`dialogueai` は合成入力）。
- `adb` は Windows 版 `adb.exe` を使う。serial は `adb devices` で確認して `<serial>` に置換する。

```bash
adb -s <serial> install -r app/build/outputs/apk/debug/app-debug.apk
adb -s <serial> shell am force-stop <pkg>
adb -s <serial> shell am start -n <pkg>/.MainActivity
adb -s <serial> shell pidof <pkg>
adb -s <serial> logcat -c
adb -s <serial> logcat --pid=<pid> -v time > /tmp/opencode/dialogueai_emulator.log &
```

## console を開く

`docs/agent/device_testing.md` の座標に従う:

```bash
# D ボタン (42,42) -> Debug Console (210,169)
adb -s <serial> shell input tap 42 42
adb -s <serial> shell input tap 210 169
```

`console_input_sink` が focus を取る。Enter は `keyevent 66`、閉じるのは `keyevent 111`。
`input text` の空白は `%s` で送る。

## 実行コマンドと期待出力

1. 空条件 INFO 評価（0x530830、参照アクタあり）:

```bash
adb -s <serial> shell input text 'dialogueai%sinfo'
adb -s <serial> shell input keyevent 66
```

期待: `info canUse=1 skipped=0`

2. Activate 経路 0x524660 -> 0x57AB00 -> 0x59ED30:

```bash
adb -s <serial> shell input text 'dialogueai%sactivate'
adb -s <serial> shell input keyevent 66
```

期待: `activate started=1 state9=0 menuId=1009 menuCreated=1 xml=Data\Menus\Dialog\dialog_menu.xml initOk=1`

3. Activate の state9 分岐（0x525030 は v1015 未記載のため拒否）:

```bash
adb -s <serial> shell input text 'dialogueai%sactivate%sstate9'
adb -s <serial> shell input keyevent 66
```

期待: `activate started=0 state9=1 menuId=1009 menuCreated=0 xml=- initOk=0 error=process state 9 takes 0x525030 (not described in v1015)`

4. AI DialoguePackage 経路 0x60EEE0 -> 0x6B7420（トピック指定）:

```bash
adb -s <serial> shell input text 'dialogueai%spackage%s0x1234'
adb -s <serial> shell input keyevent 66
```

期待: `package started=1 created=1 type=0x12 flagsOr6=6 topic=0x1234`

5. 自動挨拶 fAIMinGreetingDistance（distance=300, min=150）:

```bash
adb -s <serial> shell input text 'dialogueai%sgreet%s300%s150'
adb -s <serial> shell input keyevent 66
```

期待: `greet distance=300 min=150 v0=1/thr=300 v1=0/thr=150 v2=1/thr=300`

6. script StartConversation 0x1056 -> 0x50AE10 -> 0x5F1590:

```bash
adb -s <serial> shell input text 'dialogueai%sscript'
adb -s <serial> shell input keyevent 66
```

期待: `script started=1 forcedSwitch=1 v188=1`

7. DialogMenu ボタン >=0x64 の bit0 行処理:

```bash
adb -s <serial> shell input text 'dialogueai%schoose%s100'
adb -s <serial> shell input keyevent 66
```

期待: `choose id=100 handled=1 rebuilt=1 shown=0 fallback=0 flag88=1 globalB3B294=0x1234 globalB131F8=0`
注: choose の検証メニューはプロセス内 static で 1 回だけ初期化される。1 回目の 100 実行で
選択行はリセットされるが、`menu.menuFlag88` と `globalB3B294` はリセットされない。
同一プロセスで 2 回目を実行した実測は次のとおり（`flag88=1` のまま）:

```text
1st choose 100 => choose id=100 handled=1 rebuilt=1 shown=0 fallback=0 flag88=1 globalB3B294=0x1234 globalB131F8=0
2nd choose 100 => choose id=100 handled=1 rebuilt=1 shown=0 fallback=0 flag88=1 globalB3B294=0x1234 globalB131F8=0
```

初期状態から測るならアプリを再起動する。

8. DialogMenu ボタン 9（成功で 0xB131F8=2）:

```bash
adb -s <serial> shell input text 'dialogueai%schoose%s9'
adb -s <serial> shell input keyevent 66
```

期待（7 の 100 を同一プロセスで先に実行しない再起動直後）:
`choose id=9 handled=1 rebuilt=0 shown=1 fallback=0 flag88=0 globalB3B294=0x0 globalB131F8=2`

実測: `fresh choose 9 => choose id=9 handled=1 rebuilt=0 shown=1 fallback=0 flag88=0 globalB3B294=0x0 globalB131F8=2`
注: id 9 分岐は `globalB3B294` を設定しないため、`globalB3B294=0x1234` になるのは
step 7 を同一プロセスで先に実行した場合のみ（その時は `flag88=1` も残る。`globalB131F8=2` は設定される）。

9. DialogMenu ボタン 8 失敗 -> PersuasionMenu 0xFDD フォールバック:

```bash
adb -s <serial> shell input text 'dialogueai%schoose%s8%sfail'
adb -s <serial> shell input keyevent 66
```

期待（再起動直後）:
`choose id=8 handled=1 rebuilt=0 shown=0 fallback=1 flag88=0 globalB3B294=0x0 globalB131F8=0`
注: step 7 を同一プロセスで先に実行した場合のみ `flag88=1 globalB3B294=0x1234` が残る。
注: `fallback=1` は `fail` 指定により常に 1。`globalB131F8` は同一プロセスで先に step 8（id 9）を実行した場合のみ 2 が残る（再起動直後は 0）。

10. console を閉じる:

```bash
adb -s <serial> shell input keyevent 111
```

## 採取と復元

- logcat は上記 background 採取を停止し、`dialogueai` 出力行を `docs/evidence/314_dialogue_ai/` に保存する。
- 検証後はアプリを `am force-stop` し、エミュレータ設定（回転・サイズ等）を変更した場合は元へ戻す。
- 本ファイルは手順書であり、実行結果ではない。実機/エミュレータ受入は未完了。
