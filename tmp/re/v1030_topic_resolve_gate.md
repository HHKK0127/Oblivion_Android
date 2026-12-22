id: v1030
title: v1030 — 会話候補生成 0x52F010 の quest group gate・INFO bit1/bit5・TCLF/重複フィルタと 0x52F830 連鎖
claim: Oblivion.exe v1.2.0.416 の 0x52F010 は DIAL+0x28 のクエスト別グループを走査し、各グループの TESQuest+0x3C bit0（実行中）が立つ場合だけ INFO 配列を評価する。0x530830 通過後に TCLF フィルタ（前トピック DIAL 一致または FormID 0xD3、前トピック未指定時は TCLF 空または参照アクタがプレイヤー）を行い、0x52F206-0x52F23A で応答履歴（response wrapper +0xC の INFO 重複、TESQuest+0x3C mask 0x04（bit2）未設定時の同 quest/topic 再選択）を除外する。INFO+0x25 bit1 は保留リスト DAT_00B36510 へ append、bit5 は走査を打ち切る。0x52F830 は TCLT リスト（INFO+0x30+8）から rand()%count+1 で次トピックを選び、INFO+0x24 の nextSpeaker（0: swap / 2: rand&1 swap）を適用し、ローカル前トピックを更新して次周回へ渡す。現行 app の resolveDialogueForNpc はこの gate 群を実装していない。
status: confirmed
kind: 部分確定
targets: 0x52F010, 0x52F790, 0x52F830, 0x530830, 0x52F141, 0x52F1A3, 0x52F1C7, 0x52F206, 0x52F23E, 0x52F251, 0x52F269, 0x52F2D9, 0x52F955, 0x52F981, 0x52F995, 0x52F9E3, 0x530FB0, 0x4510E0, 0x67B1E0, 0x446CB0
evidence: 確定(命令), 確定(データ), 部分確定
created: 2026-12-22
split: none

# v1030 — 会話候補生成 0x52F010 の quest gate・TCLF・0x52F830 連鎖

計測日: 2026-12-22。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
根拠: PE 生バイトの capstone 5.0.7 逆アセンブル、`docs/Oblivion_decompiled.c`、`tmp/re/v1015_dialogue_ai.md`、`docs/evidence/esm_diff/INFO.md`。
記号: `[確定(命令)]` = 実命令、`[部分確定]` = 一部未追跡、`[未確定]` = 未確認。

## 1. 0x52F010 引数と全体像

`0x52F790`（__thiscall ecx=DIAL/topic）は 4 スタック引数 `(speaker, listener, previousTopic, responseList)` を受け取り、`0x52F010` を次の 6 引数で呼ぶ `[確定(命令)]`:

```text
0x52F010(ecx=topic,
         arg1=&outFlag,       // byte*
         arg2=speaker,        // 参照アクタ / 条件評価 subject
         arg3=listener/target,// 条件評価 target（DAT_00B333C4=player と比較される）
         arg4=1,              // TCLF フィルタ有効（0 は TCLF を飛ばす）
         arg5=previousTopic,  // 前トピックの DIAL ポインタ（初回は 0）
         arg6=responseList)   // 既応答 wrapper のリスト
```

- `0x52F010` は先頭で `outFlag=0` とし、`DIAL+0x08 bit5` が立っていれば即 0 を返す `[確定(命令)]`。
- `DIAL+0x28` はクエスト別グループのリンクリスト。ノードは `+0x00 = TESQuest*`、`+0x08 = INFO* 配列`、`+0x10 = 件数` `[確定(命令)]`。

## 2. グループ走査と quest running gate

```text
for group in DIAL+0x28 list:
  quest = group->quest                  // [node+0]
  if ((quest[+0x3c] & 1) == 0) skip     // 0x52F141 test byte [eax+0x3c],1
  count = group->infoCount              // [node+0x10]
  for i in 0..count-1:
    info = group->infos[i]              // [node+8] 配列
    if info == NULL: continue
    if (!0x530830(info, &out?, speaker, listener)): continue
    ... 以下の TCLF / bit / 応答履歴フィルタ ...
```

- クエスト実行中ビットは `TESQuest+0x3C bit0` のみ。グループが空・quest=0・bit0 なしは INFO を一切見ない `[確定(命令)]`。
- `0x530830` は INFO の form flags bit5・`+0x25 bit2 && +0x22 != 0` を先に拒否し、条件リスト `+0x18` を `0x56A510` で評価する（v1015 §2）。第 1 引数の out 相当（`local_11`）が 0 以外なら「候補」フラグを立てる経路がある `[確定(命令)]`。

## 3. TCLF フィルタ（0x52F1A3-0x52F1F5）

`arg4 != 0`（通常ラッパでは常に 1）のとき、INFO+0x30 の先頭側リスト（TCLF）をチェックする。

```text
tclfHead = INFO+0x30 (16B block の +0 側リストヘッド)
if (tclfHead == NULL): accept
else if (previousTopic == 0):
    if (list_empty(tclfHead) || arg3 == DAT_00B333C4 /* player */): accept
    else: reject
else:
    for entry in list:
        if (entry == previousTopic): accept
        if (*(int*)(entry + 0x0c) == 0xD3): accept   // DIAL FormID 0xD3 特例
    reject
```

- 0x52F1C7 が `entry+0x0c`（DIAL の FormID フィールド）を読むため、**実行時リスト要素は DIAL オブジェクトポインタ**として扱われる `[確定(命令)]`。一方 INFO ローダ `0x530FB0` は TCLF/TCLT の 4 B subrecord を `0x4510e0` で生読みして `0x67b1e0` でリストへ入れており、実行時ポインタへ変換する後処理の所在は未追跡 `[部分確定]`。
- `0xD3` は DIAL FormID（v1015 の DIAL カタログ参照）。`0xD2=HELLO` / `0xD4=GOODBYE` と同系統の特殊トピック。
- `previousTopic` は `0x52F830` の `local_8`。初回は 0、応答を処理した直後に `local_8 = current_topic`（`0x52F987: mov [esp+0x14], ebx`）へ更新され、次周回の `arg5` になる `[確定(命令)]`。

## 4. 応答履歴・追加一致フィルタ（0x52F206-0x52F23A）

TCLF 通過後、`arg6 = responseList`（`0x52F790` が生成する 0x1C B 応答 wrapper のリスト）を走査する。

```text
for race in responseList:
    if (race[+0x0c] == currentInfo): reject          // 同じ INFO を再使用しない
    quest = group->quest
    if ((quest[+0x3c] & 4) == 0 &&
        race[+0x14] == quest &&
        race[+0x10] == currentTopic): reject         // (quest[+0x3c] & 0x04)==0 なら同 quest/topic を再選択しない
accept
```

- response wrapper の `+0x0c` は INFO*（0x52F955 の追加時に確認）、`+0x10/+0x14` は topic/quest 相当との比較で確定 `[確定(命令)]`。quest+0x3c の mask 0x04（bit2）の正式名は未確認（挙動は再選択許可の例外）。QUST DATA flags に bit2 を含む値（0x4/0x5/0xd）が実在する `[確定(データ)]`。

## 5. INFO+0x25 bit1/bit5 と候補選択

受け入れ候補が出た後の処理:

```text
flags = *(uint8*)(info + 0x25)
if (flags & 0x20): stopScan = true                 // 0x52F1FF / 0x52F24C (bit5)
if (heldList empty && !(flags & 0x02)): return info // 0x52F251-0x52F267 (即時返却)
if (!(flags & 0x02)): stopScan = true; continue     // 0x52F2B8 (保留があるので走査停止)
if (flags & 0x02): append DAT_00B36510, info         // 0x52F26F -> 0x446CB0
```

- `DAT_00B36510` は 8 B の保留リスト（先頭セル {value,next}）。`0x446CB0` は先頭 push、`0x4526E0` はクリア `[確定(命令)]`。
- 走査終了後、保留リストが非空なら件数を数え `0x47DF80(0)`（亂数）`% count + 1` 番目を返す（0x52F2D9-0x52F326）`[確定(命令)]`。
- `INFO+0x25 bit1` は候補保留、bit5 は停止フラグ。優先度数値フィールドは DIAL/INFO に存在しない。

## 6. 0x52F830 の会話連鎖（TCLT/rand・nextSpeaker）

`0x52F830(speaker, listener, responseList, topicObj)`:

```text
clear responseList
if speaker == 0 || listener == 0: return 0
if initial topic == 0: initial = LookupForm(0xD2 /* HELLO */)
local_prev_topic = 0
loop up to 100 responses:
    response = 0x52F790(topic, speaker, listener, local_prev_topic, responseList)
    if response == 0: retry once; then fallback LookupForm(0xD4 /* GOODBYE */); if still 0 stop
    info = response[+0x0c]
    if ((info[+0x25] & 0x08) != 0): run result script (0x531470 -> 0x4FBE00), 0x5308D0
    append response to responseList (0x67B1E0)
    tcltHead = *(INFO+0x30) + 8; count non-null entries
    if count == 0: stop chain
    pick = rand() % count + 1; nextTopic = nth entry
    switch (INFO+0x24 /* DATA byte1 nextSpeaker */):
      0: swap(speaker, listener)
      2: if (rand() & 1) swap(speaker, listener)
    local_prev_topic = current_topic   // 0x52F987
    current_topic = nextTopic
```

- `TCLT` は INFO+0x30 の +8 側 16 B リストヘッド（`0x52F995 add esi,8`）。`TCLT` 要素も実行時 DIAL ポインタとして次トピックに使われる `[確定(命令)]`。
- 連鎖の停止は TCLT 空またはループ上限 100（`0x52F8EB cmp eax,0x64`）`[確定(命令)]`。

## 7. 現行 app（#342）との差分

- `app/src/main/cpp/dialogue/dialogue_ai_canon.cpp` の `matchNpcDialogueCandidates` は DIAL type 0 を平坦に走査し、各 INFO の CTDA 条件のみを評価する。以下は未実装 `[確定(ソース)]`:
  1. クエストグループ単位の `TESQuest+0x3C bit0` running gate（`DialogueTopicInput.questFormIDs` はあるが評価に未使用、`info.questFormID` も group として扱わない）。
  2. `0x530830` の INFO form flags bit5 / `info+0x25 bit2 && +0x22` early exit（`evaluateNpcDialogueInfoConditions` は条件式だけを見る）。
  3. TCLF 前トピック一致/0xD3 例外/初回 TCLF 空・player 例外（`linkFromFormIDs` は ESM parser に存在するが `NpcDialogueInfoInput` へ未運搬）。
  4. responseList の重複 INFO 除外と quest+0x3C mask 0x04 例外。
  5. INFO+0x25 bit1 保留/bit5 stop と乱数選択、および TCLT 次トピック・nextSpeaker の連鎖。
- 0x52F830 の TCLT 連鎖・result script 実行は `ConversationChainSession`（v1015 §3.2）に別実装があり、`resolveDialogueForNpc` のメニュー生成経路はそれと重複・分離している。

## 8. 検証・未確認（追補前の記録）

- 実命令: `0x52F010` 全体、`0x52F790` ラッパ、`0x52F830` 全体、`0x530830`、`0x52F1A3-0x52F275`、`0x52F955-0x52FA1A` を逆アセンブルし、v1015 のアドレス記述と照合した。
- ESM 実データ: INFO 19278 件中 TCLF 4141 / TCLT 9698、TCLF/TCLT は 4 B subrecord（例: `TCLF 04 00 DE 52 04 00` = 0x000452DE）。`[確定(データ)]`
- 解消済み（§9 追補）: TCLF/TCLT 変換は `0x5318F0`→`0x5314D0`、response wrapper `+0x10/+0x14` は topic/quest ポインタ、保留リストは 0x52F010 入口で毎回クリア、初期 running は QUST DATA byte0 の直接配置。
- precheck: `python3 scripts/precheck.py tmp/re/v1030_topic_resolve_gate.md` は OK。`app/`・`rust/` は未変更。


## 9. 追補（2026-12-22）: §8 未確認の解消

### 9.1 TCLF/TCLT raw FormID → 実行時ポインタ `[確定(命令)]`

- ローダ `0x530FB0` は TCLF/TCLT を `0x4510E0`（実体は `0x450C20` で 4 B 読み）→ `0x67B1E0` で `INFO+0x30` の 16 B ブロックへ raw 4 B FormID のまま append する。ブロック +0 = TCLF リスト、+8 = TCLT リスト。
- ロード後初期化 `0x5318F0`（TESTopicInfo vtable `0xA5568C` slot 27）が `INFO+0x28`（NAME リスト）の raw FormID を `0x46BB20`（マスター index 補正）→ `0x46B250`→`0x55E000`（FormID→TESForm ポインタ表 `0xB0613C`）で解決し、ノード値を実行時ポインタへ置換する。見つからない要素はノード削除＋`Unable to find topic` ログ。
- `INFO+0x30 != 0` のとき `0x5318F0`→`0x531AFB` で `0x5314D0(INFO+0x30, INFO)` を呼び、block+8（TCLT、ログは `'Link To'`）と block+0（TCLF、ログは `'Link From'`）の各ノード値を同じ `0x46BB20`+`0x46B250` 手順で実行時 TESForm（DIAL）ポインタへ置換する。したがって `0x52F1C7` の `[entry+0x0C]` は DIAL の TESForm base `+0x0C`（FormID）を読む。
- `0x5314D0` の直接 call は `0x531AFB` の 1 箇所。slot 27 の呼出元は間接呼び出しで未特定（`[部分確定]`）。

### 9.2 `TESQuest+0x3C` の初期 running と mask 0x04 `[確定(命令)]`

- QUST ローダ `0x52A570` の DATA ケースは `0x46BDA0(reader, quest+0xF, 2)` で DATA 2 B を `TESQuest+0x3C`（flags=DATA[0]）/`+0x3D`（priority=DATA[1]）へ直接コピーする。`0x529820`/`0x529840` は `+0x3C` の bit0（running）/bit1（completed）を更新する。したがって Start Game Enabled（DATA flags bit0）のクエストはロード時点で running bit が立ち、別の起動ループは不要。
- 実データ QUST 390 件の DATA flags は `0x0:158, 0x1:180, 0x4:18, 0x5:26, 0x8:6, 0x9:1, 0xD:1`。bit4（0x10）は 0 件、bit2（0x04）は 45 件（Generic `0x10602` は 0x05 で bit2 あり）。
- `0x52F224` は `test byte ptr [ecx+0x3C], 4`（mask **0x04**、bit2）。bit4（0x10）ではない。bit2 が立つと同 quest/topic 再選択の除外をスキップする。`.text` 内で TESQuest+0x3C の mask 0x04 を読むのはこの 1 箇所、書き込みは QUST DATA ロードと bit0/bit1 更新のみで、bit2 の正式名は未確認。

### 9.3 response wrapper のフィールド `[確定(命令)]`

- `0x52F790` は `0x401F00(0x1C)` で wrapper を確保し `0x6B80D0` を呼ぶ。`0x6B80D0` は `wrapper+0x0C = param4 = INFO*`、`+0x10 = param3 = topic DIAL*`、`+0x14 = param2 = quest TESQuest*`、`+0x18 = param5 = speaker*` を格納する（0x52F7F8-0x52F80B の引数並びと 0x52F222-0x52F236 の比較で確認）。
- `0x52F206-0x52F23A` は `wrapper+0x0C == currentInfo` なら除外、`(quest+0x3C & 0x04)==0 && wrapper+0x14 == quest && wrapper+0x10 == currentTopic` なら除外する。

### 9.4 `DAT_00B36510` 保留リストの境界 `[確定(命令)]`

- `0x52F010` 冒頭（0x52F038-0x52F065）で `DAT_00B36510` が非 0 なら `0x4526E0` を呼び、全ノードを解放して head=0 にする。0 なら 8 B を確保して {0,0} を格納。
- `0x52F0EE` の再帰呼出（`[player+0x116]` ガード、DIAL+0x24 が 2..4 または 6 のとき）も同じ `0x52F010` 入口を通るため保留リストをクリアする。つまり保留リストは 0x52F010 呼出ごとに独立で、外側呼出の保留は再帰中に失われる。

### 9.5 検証

- 上記は `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）の capstone 逆アセンブルと `/mnt/d/re/Oblivion.esm` の実データ走査による。`python3 scripts/precheck.py tmp/re/v1030_topic_resolve_gate.md` で OK を確認。
