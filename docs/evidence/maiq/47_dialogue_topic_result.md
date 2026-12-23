# #354 会話トピック選択 → INFO result script → クエスト段階 → ジャーナル（device: emulator、2026-12-23）

- `device: emulator`（`emulator-5554`、`wm size` 1920x1200 / density 240 / rotation 0、Pixel_API34 x86_64）。実機 `G0011K0602760BPN` は `adb devices` に表示されていたが未使用（実機受入の代替ではない）。
- 対象: branch `354-dialogue-result`（base `4033795f`、#353 マージ済み `b8efb8d4` 上）。修正 commit: `e5371249`。
- ビルド: Windows 側で `gradlew.bat :app:assembleDebug -Pandroid.injected.build.abi=x86_64 -Poblivion.rust.dir=C:/Users/hiroki.kogarumai/Oblivion_wt_341/rust -Poblivion.rust.offline=true --console=plain`（`local.properties` は `/mnt/c/Users/hiroki.kogarumai/Oblivion_wt_353/local.properties` をコピー、gitignore 対象）。修正後の再ビルドは incremental で `BUILD SUCCESSFUL in 1m 20s`。
- 最終 APK: `app/build/intermediates/apk/debug/app-debug.apk`、141,984,183 B、md5 `32dd20d6d49bf83e4ac4d4fa05570315`、sha256 `46490efc2f8aa36bd8c875a652e4f95ba78d3ff494b36aa25c212b1c4b6f312c`。
- install: `adb -s emulator-5554 install -r -t <APK>` → `Success`。端末側 `/data/app/~~lhckInQ2Z461E2qVRg23hQ==/com.example.oblivion-t_dIu8J2Y4X1ZIU8lVZxnA==/base.apk` の md5 は `32dd20d6d49bf83e4ac4d4fa05570315` で一致（`versionCode=1000` / `versionName=0.1.0`、`lastUpdateTime=2026-12-23 08:04:23`）。
- 手順: `am start -n com.example.oblivion/.MainActivity` → New Game → CharGen Done → 確認 Yes → OK → 左上 `D` → Debug Control Panel の `Debug Console` → console 入力。
- 一次ログ: 同ディレクトリ `47_dialogue_topic_result_log.txt`。

## 対象 NPC / トピックの選択理由

- ムアイク（NPC_ `0x000C47EC`、20 topics）の全 20 トピックを `talk 804844` → `selecttopic 0..19` で選択し、`DialogueTopicResult` のログで確認したところ全件 `SCDA bytes=0`（result script 無し）で、段階を変えるトピックを持たない（`/tmp/opencode/354_maiq_topics_scan.txt`）。ムアイクは休眠/テスト用トピックのみで、関連クエストの段階変更トピックは無かった。
- 実 ESM `/mnt/d/re/Oblivion.esm` 全走査: `INFO+0x25 bit3` かつ SCDA に SetStage (`0x1039`) を持つ INFO は 12 件あるが、すべて DIAL type 1（`HELLO` 5 / `INFOGENERAL` 6 / `DANocturnalConvo1` 1）で、アプリの `resolveDialogueForNpc` が選ぶ DIAL type 0（Topic）には存在しない。
- 一方、選択可能な DIAL type 0（GREETING 以外）で SCDA SetStage を持つトピック INFO は 1,303 件あり、**すべて `INFO+0x25 bit3 == 0`**。元 EXE の response-line 側 `FUN_006b7c30`（`docs/Oblivion_decompiled.c`）は bit3==0 で `0x531470` を呼ぶのに対し、0x52F830 チェーンは bit3==1 で呼ぶ（v1015 §3.2）。このため従来の bit3-only gate では選択可能な topic の result script が一切走らなかった。selection 経路では SCDA bytecode がある INFO を実行するよう最小修正した（`fix commit` 参照）。
- そのため、ムアイクではなく、選択可能な段階変更トピックを持つクエスト NPC **Jauffre**（NPC_ `0x00023999` / `talk 145817`）を選択した。Jauffre の topic index 13 は DIAL `MQ07SpiesResponse` / INFO `0x00020076`、SCTX `setstage MQ07 20`、SCDA 14 B（`0x1039` SetStage、SCRO `[0x0001E729]`）、対象 QUST `0x0001E729`（editorID `MQ07` / fullName `Spies`）の stage 20 は CNAM を持つ。

## 修正前（旧 APK md5 `66edabaad98631952d38e8c194acb2d9` = commit `c66e54c` + base）

- `talk 145817` → `resolveDialogueForNpc: NPC 0x00023999 'Jauffre' matched=53 topics=52`
- `selecttopic 13` → `DialogueTopicResult: no result script info=0x00020076 bit3=0 bytes=14`
- 段階は 0 のまま（`quest state quest=0x0001E729 running=0 completed=0 stage=0->0 changed=0` 相当）。修正前ログは `47_dialogue_topic_result_log.txt` 先頭に抜粋。

## 修正後（最終 APK md5 `32dd20d6d49bf83e4ac4d4fa05570315`）

- `talk 145817`:
  - `resolveDialogueForNpc: NPC 0x00023999 'Jauffre' matched=53 topics=52 greeting=I'm Brother Jauffre. What do you want?`
  - `Dialogue opened with NPC 0x00023999 'Jauffre' (52 topics)`
- `selecttopic 13`（topic `MQ07SpiesResponse` / INFO `0x00020076`）の該当ログ（原文）:

```text
12-23 08:08:32.064  8148  8148 I ConsoleInputBridge: Console command: selecttopic 13
12-23 08:08:32.065  8148  8148 I DialogueTopicResult: run result script info=0x00020076 bytes=14
12-23 08:08:32.066  8148  8148 I PlayerController: Quest flag update: quest=0x0001E729 running=1 completed=0
12-23 08:08:32.069  8148  8148 I PlayerController: Quest stage changed: quest=0x0001E729 from=0 to=20
12-23 08:08:32.069  8148  8148 I PlayerController: Selected quest: 0x0001E729
12-23 08:08:32.069  8148  8148 I PlayerController: Quest journal update: quest=0x0001E729 stage=20 block=3 type=0 date=1st of Morning Star, 3E427 icon=Icons\Quest\icon_bruma.dds body=Jauffre told me that strangers have been sighted near Cloud Ruler Temple. He suspects they are Mythic Dawn spies based out of Bruma. He suggested that Captain Burd of the Bruma Guard might know of any strangers in town. Steffan of the Blades can tell me where he has seen the suspected spies.
12-23 08:08:32.069  8148  8148 I PlayerController: CNAM notify: quest=0x0001E729 stage=20 block=3 text=Jauffre told me that strangers have been sighted near Cloud Ruler Temple. He suspects they are Mythic Dawn spies based out of Bruma. He suggested that Captain Burd of the Bruma Guard might know of any strangers in town. Steffan of the Blades can tell me where he has seen the suspected spies.
12-23 08:08:32.071  8148  8148 I DialogueTopicResult: result script done info=0x00020076 ok=1
12-23 08:08:32.071  8148  8148 I DialogueTopicResult: flag update info=0x00020076 INFO+0x22=1
12-23 08:08:32.073  8148  8148 I DialogueTopicResult: quest state quest=0x0001E729 running=1 completed=0 stage=0->20 changed=1
12-23 08:08:32.074  8148  8148 I DialogueManager: DialogueTopicResult: done info=0x00020076 script=1/1 flag=1 stage=0->20 journal_step=1
12-23 08:08:32.077  8148  8148 I Renderer: Voice resolved for topic 'MQ07SpiesResponse': sound\voice\oblivion.esm\breton\m\mq07_mq07spiesresponse_00020076_1.mp3
12-23 08:08:32.084  8148  8148 I Renderer: Lip-sync started for topic 'MQ07SpiesResponse' (0 frames, 4554 bytes)
```

- 確認結果（PASS）:
  - result script 実行: `run result script info=0x00020076 bytes=14` → `result script done ... ok=1`。
  - クエストフラグ更新: `running=0 → 1`（`Quest flag update`）。
  - クエスト段階更新: `quest=0x0001E729 from=0 to=20`。
  - ジャーナル更新: `type=0`（NEW_QUEST）、`stage=20 block=3`、日付 `1st of Morning Star, 3E427`、icon `Icons\Quest\icon_bruma.dds`、本文（CNAM 原文）。
  - CNAM 通知: `CNAM notify: ...` と `Renderer: Quest journal update: type=0 quest=0x0001E729 name=Spies ...`、`Selected quest: 0x0001E729`。
  - `INFO+0x22=1`（bit4=0 の flag 更新）と vtable 通知ログ。
  - 応答文・音声・lip-sync は従来どおり（Voice resolved / Lip-sync started）。
  - 安定性: 選択後も `pidof com.example.oblivion` = `8148`、`logcat -b crash` 0 行、最終 logcat の `Fatal signal` / `SIGSEGV` / `FATAL EXCEPTION` 0 件。

## 判定

| 項目 | 判定 | 根拠 |
|---|---|---|
| トピック選択から result script 実行 | PASS | `DialogueTopicResult: run result script` / `result script done ok=1` |
| クエストフラグ更新 | PASS | `Quest flag update ... running=1` |
| クエスト段階変化 | PASS | `Quest stage changed ... from=0 to=20` |
| ジャーナル更新 + CNAM 通知 | PASS | `Quest journal update` / `CNAM notify` / `Renderer: Quest journal update` |
| 応答文・音声・lip-sync 回帰なし | PASS | `Voice resolved` / `Lip-sync started` |
| 実機受入 | 未実施（device: emulator のみ） | 本ファイル冒頭 |
