id: v1022
title: v1022 — クエスト段階遷移・ジャーナル更新・SCRI/ICON の実行時経路と app 実装対応（#318 / W1）
claim: QUST の実行時は TESQuest 構造体（vtable 0xA541EC）に、+0x40 が段階エントリ（0xC バイト、+0 段階 byte・+1 実行フラグ・+4 ブロックリスト）、+0x48 が QSTA ターゲット、+0x50 がクエスト CTDA、+0x18 が TESScriptableForm（SCRI を +0x1c に解決）を持つ。段階遷移は SetStage 0x502CB0→0x529AC0 が段階一致時に 0x52B080→ブロック単位 0x52ADF0（CTDA 0x56A950 を通ったブロックのみ日付 +0x64 設定・QSDT bit0 で CompleteQuest 0x529840(1)・CNAM ありで 0x6697A0 通知・SCHR/SCDA を 0x4FBE00 で実行）へ進み、GetStage は byte[quest+0x5c]（到達最大段階）、GetStageDone は entry+1 を返す。ジャーナルはブロック（CNAM あり = +0x61）が player+0x5ec のリストへ入り、0x52A8A0 が選択中クエスト（player+0x5f4）と完了ビットで抽出、0x52AF40 が QUST レコードを再走査して QSDT 序数 +0x60 一致時の CNAM 本文を返す。MapMenu 0x3FF のログページ 0x5BACB0 が map_menu.xml の map_item_template に名前/日付/本文/アイコン/選択マークを流し、段階確定時は 0x6697A0 が HUD 通知と quest_added.xml を出す。SCRI は TESQuest+0x1c の Script*、ICON は TESQuest+0x28 のパス文字列で、読み手はそれぞれ 0x529860/0x529AA0 と 0x5BACB0/0x6697A0。app は SCRI/ICON の ESM 生読込自体は実装済み（v1021 TSV の「12/14」記述は古い）だが、QuestRecord への SCRI 引き渡し・SCPT ロード・クエストスクリプト実行・ジャーナル本文/日付/通知/アイコン UI・選択中クエストが未実装。
status: confirmed
kind: 確定
targets: 0x52A570, 0x52AC20, 0x52AC60, 0x52ACC0, 0x52ADF0, 0x52AF40, 0x52B080, 0x52B0C0, 0x52B160, 0x52B1F0, 0x529750, 0x529820, 0x529840, 0x529860, 0x5299B0, 0x529A20, 0x529AA0, 0x529AC0, 0x529B30, 0x502CB0, 0x502D30, 0x502D80, 0x502DD0, 0x46F020, 0x46B680, 0x4700E0, 0x5BACB0, 0x5BB1B0, 0x5BB210, 0x5BB880, 0x5B8FC0, 0x5B8D00, 0x52A8A0, 0x6697A0, 0x660450, 0x5120A0, 0x512220, 0x4402F0, 0x4FBE00, 0x4FBDC0, 0x4FBB60, 0x50E5A0, 0x50E600, 0x47D390, 0x47D400, 0x57ADD0, 0x57B370, 0x56A480, 0x56A510, 0x56A950, 0x56AC50, 0x56A3B0, 0x46ABF0, 0x46AC30, 0x45B670, 0x45B700, 0xA541EC
evidence: 確定(命令), 確定(データ), 確定(ソース), 部分確定, 未確定
created: 2026-12-20
split: none

# v1022 — クエスト段階遷移・ジャーナル更新・SCRI/ICON の実行時経路（#318 / W1）

- 計測日: 2026-12-20。read-only 解析。`app/`・`rust/` は編集せず、commit していない。
- 対象: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`docs/Oblivion_decompiled.c`、`tools/BSAFileExtractor/extracted/menus/main/map_menu.xml`、`.../generic/quest_added.xml`、現行 `app/src/main/cpp/`。
- 手法: PE 読み→capstone 5.0.7 で該当関数を直接逆アセンブル（`/tmp/opencode/pe_dis.py`）、`docs/Oblivion_decompiled.c` の部分読取、ESM 全数走査（`/tmp/opencode/v1022_esm_probe.py` → `/tmp/opencode/v1022_esm_probe.txt`）、app ソースは grep と行参照のみ。
- 表記: `[確定(命令)]` = 実命令確認、`[確定(データ)]` = ESM/XML 実測、`[確定(ソース)]` = app 現行ソース読取、`[部分確定]` = 一部未確認、`[未確定]` = 未確認。
- 既存資料との関係: `tmp/re/s58_quest.md` / `docs/RE_EXE_REPORT.md` §58.2 の SetStage/GetStage/開始/完了の要点は実命令で再確認した。本ノートは **段階フラグ・段階 index・完了/失敗分岐・CTDA/スクリプト接続・ジャーナル本体/通知/UI・SCRI/ICON** を実行時経路として確定し、v1021 TSV の QUST 行（SCRI/ICON 未実装の記述）の現行 app とのずれを明記する。

## 0. 結論サマリ

```text
項目                               結論                                                                        判定
------------------------------ ------------------------------- -------------------------------------------------------
段階遷移の主経路                   SetStage 0x502CB0 -> 0x529AC0 -> 0x52B080 -> 0x52ADF0                    [確定(命令)]
段階 index                         INDX 2B -> entry+0 lo byte。SetStage 引数は 1B。GetStage = byte[quest+0x5c]    [確定(命令)][確定(データ)]
実行済みフラグ                     entry+1 (0x52B080 が 1 を立てる)。GetStageDone 0x529B30 が返す               [確定(命令)]
完了条件                           QSDT bit0 のブロックが CTDA 通過後に 0x529840(quest,1)。別に CompleteQuest 経路  [確定(命令)][確定(データ)]
失敗条件                           TESQuest 段階経路に失敗フラグ/失敗遷移なし。StopQuest は bit0 を落とすだけ       [確定(命令)]（範囲限定）
CTDA 接続                          block+4 の CTDA(950) を 0x52ADF0 が 0x56A950 で評価。quest+0x50(719) は init で owner 束縛 [確定(命令)][確定(データ)]
ブロックスクリプト                 SCHR/SCDA -> block+0xc。0x52ADF0 が CTDA 通過後に 0x4FBE00 実行                 [確定(命令)]
ジャーナルエントリ                 CNAM あり block(+0x61) が player+0x5ec に入る。本文は 0x52AF40 が遅延読取       [確定(命令)]
ジャーナル更新通知                 0x52ADF0 -> 0x6697A0。HUD 通知(0x57ADD0) + quest_added.xml                       [確定(命令)]
ジャーナル表示                     MapMenu 0x3FF log page 0x5BACB0 -> map_menu.xml map_item_template            [確定(命令)][確定(データ)]
選択中クエスト                     player+0x5f4。[0x660450] で set/clear、0x5BB880 の選択操作からも更新              [確定(命令)]
SCRI フィールド                    QUST SCRI 4B FormID -> TESQuest+0x1c (TESScriptableForm)。255/255 が SCPT(Quest) [確定(データ)]
SCRI 実行                          0x529860(init) が 0x46F020 解決→ScriptEventList+0x58。0x529AA0 が 0x4FBE00 実行   [確定(命令)]
ICON フィールド                    QUST ICON zstring -> TESIcon(+0x24) 内 TESQuest+0x28                        [確定(データ)]
ICON 読み手                        0x5BACB0 (log 一覧 user4) と 0x6697A0 (通知/quest_added user4) の2系統         [確定(命令)]
app 段階遷移                       一部実装。条件評価・自動前進・完了判定・GetStageDone に EXE と差            [確定(ソース)]
app ジャーナル                     本文/日付/履歴/通知/選択/アイコン UI は未接続                              [確定(ソース)]
app SCRI                           ESM 生読込はあるが QuestRecord に渡らず、SCPT ロード・スクリプト実行も未接続    [確定(ソース)]
app ICON                           生読込はあるが、UI/通知の消費なし                                         [確定(ソース)]
停止条件                           該当なし（主経路は一意。副経路として console caqs の 0x52B080 直呼びを確認） [確定(命令)]
```

## 1. QUST ローダと TESQuest 実行時レイアウト（0x52A570）

QUST のサブレコードは 14 種で、ESM 実測は次のとおり `[確定(データ)]`（`/tmp/opencode/v1022_esm_probe.txt`）。レコード 390、抽出エラー 0。

```text
tag   occ    size(代表)   QUST ローダ/実行時の行き先
----  -----  -----------  ---------------------------------------------------------------
EDID    390  zstring      TESQuest vtable+0xd8 経由の editorID 設定
FULL    343  zstring      quest+0x30 の TESFullName サブオブジェクト -> 表示名 +0x34
DESC    390  zstring      （QUST ローダの分岐外。クエスト説明）
DATA    390  2B           0x46BDA0 で quest+0x3c 以降へ 2B 読取
ICON    283  zstring      quest+0x24 の TESIcon サブオブジェクト -> quest+0x28 へパス
SCRI    255  4B           quest+0x1c に FormID、0x46F020 で Script* へ解決
INDX   2516  2B           stage entry 0xC を malloc、0x52AC60 が +0/+1 へ 2B 読取
QSDT   2978  1B           block item 0x6C を malloc、0x52ACC0、+0x60 に QSDT 序数
SCHR   2978  20B          block item +0x24 へ 20B コピー（0x52B1F0）
SCDA   1701  bytes        block item +0xc の Script へ bytecode 追加（0x4F9DF0）
SCRO   6119  4B           block item +0x4c の参照リストへ追加（0x67B1E0）
SCTX   1881  zstring      block item +0xc の Script へ source（0x52B1F0）
CNAM   2338  zstring      current block の +0x61 を 1 に設定（本文は後で 0x52AF40 が遅延読取）
QSTA   1154  8B           target 0x14B を malloc、+4 リストへ追加（0x52B3F0）
CTDA   3784  24B          owner=quest 719 / block 950 / target 2115（stage owner 0）
```

- `0x52A570` は `0x4511C0(reader) == 0x3B` を確認し、サブレコードを順次分岐する `[確定(命令)]`。
- INDX は 2516 件すべて 2B、値域 0..255、高バイトは全件 0 `[確定(データ)]`。`0x52AC60` は 2B を entry の +0（下位）、+1（上位）へ書く `[確定(命令)]`。上位が常に 0 のため、後に +1 が実行済みフラグとして使われても実データで段階 index と衝突しない。
- QSDT は 2978 件すべて 1B、値は 0（2600）または 1（378）のみで bit0 以外は 0 `[確定(データ)]`。
- CNAM は 2338 件すべて空でなく、すべて QSDT ブロック直後に属する。CNAM を持たない QSDT ブロックは 640 件 `[確定(データ)]`。
- CTDA は quest 719 / block 950 / target 2115 で stage owner の CTDA は 0 件。app の `currentStage->conditions` 分岐に相当する実データは Oblivion.esm には無い `[確定(データ)]`。
- ステージは 2516、ブロックを持つステージは 2511、1 ステージ最大 11 ブロック、複数ブロックのステージは 276 `[確定(データ)]`。QUST 全体の QSDT 序数は最大 88 で、EXE の block+0x60 は **レコード全体の QSDT 序数**（ステージごとのリセットではない）`[確定(命令)]`。

TESQuest 実行時フィールドのうち本テーマで読んだもの `[確定(命令)]`:

```text
offset  内容                                             根拠
------  -----------------------------------------------  ------------------------------------------
+0x04   FormType 0x3B (QUST)                              0x52A5A7 cmp al,0x3B / 0x52AA A6
+0x18   TESScriptableForm サブオブジェクト (vt 0xA541D8)  0x52A6DA lea ecx,[ebx+0x18]
+0x1c   SCRI: 初期は FormID、0x46F020 後は Script*       0x52A6DD / 0x46F057..0x46F07F
+0x24   TESIcon サブオブジェクト (vt 0xA541BC)           0x52A769 lea eax,[ebx+0x24]
+0x28   ICON の zstring ポインタ                          0x5BAFFE / 0x66996F / 0x669A4B
+0x30   TESFullName サブオブジェクト (vt 0xA541A8)       0x52A6A5 lea eax,[ebx+0x30]
+0x34   FULL 表示名ポインタ                               0x52B194 / 0x5BAF83 等
+0x3c   runtime フラグ byte（bit0 running / bit1 completed / bit3 再実行許可） 0x529820/0x529840/0x529AC0/0x52B08E
+0x3d   未確認（DATA 2B のもう 1 バイト）                0x52AA7F、値は DATA 読取側
+0x40   段階エントリリスト（{entry, next} 連結）         0x529AC0 lea esi,[edi+0x40]
+0x48   QSTA ターゲットリスト                            0x52A678 lea ecx,[ebx+0x48]
+0x50   クエスト CTDA リスト                             0x52A84B lea ecx,[ebx+0x50]
+0x58   SCRI ScriptEventList*（0x4FBDC0 が生成）         0x529886 / 0x529AA9
+0x5c   GetStage 現在段階 byte（最大値のみ更新）         0x529750 movzx eax,byte[ecx+0x5c]
```

段階エントリ（0xC バイト）は ctor `0x52AC20` と読込 `0x52AC60` から `[確定(命令)]`:

- `+0x00`: INDX 下位 byte = 段階番号
- `+0x01`: INDX 上位 byte（実データは全 0）。段階解決で 0x52B080 が 1 を書き、GetStageDone の戻り値になる
- `+0x04`〜`+0x0B`: その段階に属する QSDT ブロック item のリスト（`0x52A7D8` で `0x67B1E0` により追加）

## 2. 段階遷移の実行時経路

### 2.1 入口: SetStage / CompleteQuest / StartQuest / StopQuest

スクリプト関数テーブルの実体 `[確定(命令)]`:

```text
関数            スクリプト id  impl        core / 動作
--------------  ------------  ----------  -------------------------------------------------------
StartQuest      0x1036        0x502D30    0x529820(quest, 1) を呼ぶ
StopQuest       0x1037        0x502D80    0x529820(quest, 0) を呼ぶ
SetStage        0x1039        0x502CB0    0x4FAE80 で引数解決後、0x529AC0(quest, stage byte)
GetStage        0x103A        0x502BE0    condfunc 0x4F4B70 -> 0x529750
GetStageDone    0x103B        0x502C40    condfunc 0x4F4BC0 -> 0x529B30
CompleteQuest   0x1071        0x502DD0    0x529840(quest, 1) を呼ぶ
```

- `0x529820(quest, bool)` は bool=1 で `quest+0x3c |= 1`（running）、0 で `&= ~1`。その後 `vtable+0x40` を引数 4 で呼ぶ（`0x46ABF0`→`0x45B670`、SaveManager への変更通知）`[確定(命令)]`。
- `0x529840(quest, bool)` は bool=1 で `quest+0x3c |= 2`（completed）、0 で `&= ~2`。同様に `vtable+0x40(4)` を呼ぶ `[確定(命令)]`。
- コンソールの `StartAllQuests`（impl 0x50E5A0）は `[0xB33A98]+0x84` のクエスト列に対し `0x529820(quest,1)` を呼ぶだけ `[確定(命令)]`。
- コンソールの `CompleteAllQuestStages` / `caqs`（impl 0x50E600）は同じクエスト列の各段階エントリに対し **`0x52B080(entry, quest)` を直接呼ぶ**（`0x529AC0` を経由しないので quest+0x5c の更新や `vtable+0x40(0x10000000)` 通知はしない）`[確定(命令)]`。これが段階解決の副経路だが、主経路 `SetStage→0x529AC0` と解決関数 `0x52B080` は共有されており、分岐が未確定に割れているわけではない。

### 2.2 SetStage: 0x529AC0

`0x529AC0(ecx=quest, arg=stage byte)` の実命令 [`0x529AC0..0x529B2C`] `[確定(命令)]`:

1. `quest+0x40` の段階エントリリストを先頭から線形走査し、`byte[entry+0] == stage` の最初のエントリを探す（`0x529AD0..0x529AE7`）。一致なしは `al=0` で帰る。
2. 一致時、`quest+0x3c` を読む（`0x529AEF..0x529AF8`）。
   - bit1 (0x02) == 0 **または** bit3 (0x08) != 0 なら、`quest+0x3c |= 1`（running）にして `vtable+0x40(4)`（SaveManager 通知）を呼ぶ（`0x529AFA..0x529B07`）。
   - bit1=1 かつ bit3=0 ならこの running 更新と通知を飛ばす。
3. `stage > byte[quest+0x5c]` なら `byte[quest+0x5c] = stage`（`0x529B09..0x529B0E`）。**現在段階は単調最大**で、小さい段階への SetStage は `quest+0x5c` を下げない。ただし後述のブロック解決は一致エントリに対して毎回行われる。
4. `ecx = entry`、`push quest` で `0x52B080(entry, quest)` を呼ぶ（`0x529B11..0x529B14`）。
5. `vtable+0x40(0x10000000)`（SaveManager 通知、`0x529B19..0x529B25`）を呼び、`al=1` を返す。

`GetStage` は `0x529750` の `movzx eax, byte ptr [ecx+0x5c]; ret` だけ `[確定(命令)]`。`GetStageDone` は `0x529B30` が `quest+0x40` を走査し、`byte[entry]==stage` のエントリの `byte[entry+1]` を返す（未一致は 0）`[確定(命令)]`。

### 2.3 段階解決: 0x52B080 → 0x52ADF0

`0x52B080(ecx=entry, arg=quest)` `[確定(命令)]`:

- 先頭で `byte[entry+1] == 0` **または** `(quest != 0 && (byte[quest+0x3c] & 8) != 0)` を判定する（`0x52B080..0x52B092`）。
  - 条件を満たさない（= 既に entry+1 が 1 で、quest が完了済みかつ bit3=0）場合は何もせず戻る。
  - 条件を満たす場合、`byte[entry+1] = 1` を立て（`0x52B09a`）、`entry+4` のブロックリストを走査して各ブロック item に対し `0x52ADF0(ecx=block)` を呼ぶ（`0x52B0a0..0x52B0b2`）。
- したがって `entry+1` は「SetStage で一度でも解決を試みた」フラグであり、その段階の **GetStageDone の値**。
- `entry+1` は Block の QSDT 条件やブロック内 CTDA の成否に関係なく 1 になる（CTDA が偽でも entry+1 は立つ）`[確定(命令)]`。
- `quest+0x3c` bit3 は「completed 後でも同じ段階エントリを再解決する」ゲート。bit2 は本経路の命令で参照されない `[未確定]`。

ブロック item（0x6C バイト）のフィールド `[確定(命令)]`:

```text
offset  内容                                                        根拠
------  ----------------------------------------------------------  ------------------------------------------
+0x00   QSDT byte（bit0=1 は CompleteQuest 合図）                   0x52B2DD / 0x52AEAB
+0x04   CTDA リスト（0x56A7B0 で追加、0x56A950 で評価）            0x52A84F / 0x52AE4F
+0x0c   Script オブジェクト（SCDA を 0x4F9DF0 で格納）              0x52A7A8 / 0x52B2A8
+0x24   SCHR 20B コピー                                            0x52B2B4
+0x4c   SCRO 参照リスト                                            0x52B273
+0x5c   QUST レコードのファイルオフセット（reader+0x25c）          0x52B2CF..0x52B2DA
+0x60   QUST レコード内 QSDT 序数（0 始まり）                      0x52A7CC..0x52A7D2
+0x61   CNAM ありフラグ（CNAM サブレコードで 1）                   0x52A719..0x52A721
+0x64   ジャーナル日付オブジェクト（0x47D390 の結果）               0x52AEAB..0x52AEB6
+0x68   親 TESQuest*（init で 0x52B0C0 が設定）                     0x52B151
```

`0x52ADF0(ecx=block)` `[確定(命令)]`:

1. `block+0x64 != 0 && block+0x68 != 0 && (quest+0x3c & 8) == 0` なら警告文字列 `"Trying to resolve a quest stage item that already has a log date."`（0xA542F0）を出して戻る（`0x52AE15..0x52AE46`）。日付の二重確定防止。quest bit3 が立っていれば再確定できる。
2. `block+4` の CTDA リストを `0x56A950(ecx=block+4, player, 0)` で評価する（`0x52AE47..0x52AE59`）。偽なら `0x52AF2D` へ飛び、**日付設定・CompleteQuest・通知・スクリプト実行のすべてを行わない**。
3. 条件が真なら:
   - `0x401F00(4)` で 4B 確保し、時計 `0xB332E0` の日付要素（`0x402B40/0x402B80/0x402BA0`）を `0x47D390` で詰めて `block+0x64` に保存（`0x52AE5F..0x52AEAB`）。
   - `byte[block+0x00] & 1`（QSDT bit0）なら `0x529840(quest, 1)` を呼ぶ（quest+0x3c bit1 完了 + save 通知 4）。`quest == [player+0x5f4]`（選択中クエスト）なら `0x660450(0)` で選択解除（`0x52AEAB..0x52AEE1`）。ここで `quest = block+0x68`。
   - `byte[block+0x61] != 0`（CNAM あり）なら `0x6697A0(player, block)` を呼ぶ（`0x52AEE7..0x52AEEE`）。これがジャーナル登録と HUD/quest_added 通知の入口（§3）。
   - スクリプト実行: `block+0xc` を Script として `0x4F9FA0()`（global byte `0xB09E25` を返すだけ）が真、かつ `[script+0x20] != 0` なら、`byte[script+0x28] = 0` を入れ、`player` と `0x41E920(player+0x44,0,1)` の戻り値を引数に `0x4FBE00(ecx=script, ...)` を呼ぶ（`0x52AEF3..0x52AF2C`）。
4. スクリプトは **CTDA 通過後**に走る。条件が偽ならジャーナルも完了もスクリプトも起きない。

### 2.4 完了・失敗条件と CTDA の接続

- **完了**: ① ブロックの QSDT bit0=1 が CTDA 通過後に `0x529840(quest,1)` を呼ぶ（`0x52AEAB..0x52AEC4`）。② スクリプト `CompleteQuest` 0x502DD0 が直接 `0x529840(quest,1)` を呼ぶ。どちらも `quest+0x3c |= 2` と SaveManager 通知 4 のみで、成功/失敗を分ける別フィールドは使わない `[確定(命令)]`。
- 完了済みクエストで同じ段階を再解決させたい場合は `quest+0x3c` bit3（0x08）がゲートになる（`0x529AF6..0x529AF8`、`0x52B086..0x52B092`）。これは ESM の QSDT/INDX ではなく実行時フラグ `quest+0x3c` 側にのみ存在する。
- **失敗**: 本経路の関数群（`0x529820/0x529840/0x529860/0x529AA0/0x529AC0/0x529B30/0x52ADF0/0x52B080`）に失敗フラグや失敗遷移は無い。`StopQuest` は `0x529820(quest,0)` で running bit0 を落とすだけ。`quest+0x3c` の本経路での参照ビットは bit0/bit1/bit3 のみ `[確定(命令)]`（確認範囲外の他関数の failure 表現は `[未確定]`）。
- **CTDA の所有者**: ESM 実測で quest 719 / block 950 / target 2115、stage owner 0 `[確定(データ)]`。
  - block CTDA は `0x52A838..0x52A84F` で QSDT ブロックの `+4` に追加され、`0x52ADF0` が `0x56A950` で評価する `[確定(命令)]`。
  - quest CTDA は DATA 後に quest+0x50 に追加される。quest 初期化 `0x529860` の `0x5298B3..0x5298BB` が `0x56A480(quest+0x50, quest)` を呼び、各 TESConditionItem に owner を束縛する（`0x56A480`→`0x56AE20`）`[確定(命令)]`。
  - target CTDA は QSTA の `+4` に追加され、`0x5299B0` がターゲットごとに `0x56A950` を呼ぶ経路を持つ `[確定(命令)]`（詳細は本ノートの主対象外）。
  - 条件評価器本体は `0x56A950`（リスト wrapper）→ `0x56A510`（リスト）→ `0x56AC50`（単一）→ `0x56A3B0`（operator 0..5 比較）で、CTDA の u16 関数 index は `0xB0C8C0` の関数帯 entry+0x20 を直接参照する（既存 `s58_quest.md` §1 の確定と一致）。
- **クエスト初期化 0x529860**（TESQuest vtable 0xA541EC +0x6c slot27）`[確定(命令)]`:
  1. `quest+8` bit3 をチェックし既初期化なら帰る（`0x529863..0x52986B`）。
  2. `quest+0x18`（TESScriptableForm）を `0x46F020` で解決し、`quest+0x1c` が Script* なら `0x4FBDC0` で ScriptEventList を生成して `quest+0x58` に保存し、`vtable+0x48(0x8000000)`（SaveManager 通知、`0x46AC30`→`0x45B700`）を呼ぶ（`0x529871..0x529899`）。
  3. global byte `0xB10CA0` が非0なら running bit0 を立てて `vtable+0x40(4)` 通知（`0x52989B..0x5298B1`）。
  4. quest+0x50 の CTDA に owner を束縛（`0x5298B3..0x5298BB`）。
  5. quest+0x40 の全段階エントリを `0x52B160(entry, quest)` で走査し、各ブロックを `0x52B0C0(block, quest, entry)` で初期化する（`0x5298C0..0x5298E0`）。`0x52B0C0` は `block+0xc` の Script を `0x4FBB60` で InitItem し、`0x9832E6` で親 TESQuest* を引いて `block+0x68` に保存する。失敗時文字列は `0xA54338` "Errors were encountered during InitItem for result script on quest stage %d, quest '%s' (%08X)"（`0x52B0C0..0x52B158`）。
  6. quest+0x48 の全ターゲットを `0x52B340(target, quest)` で初期化（`0x5298E2..0x529908`）し、`0x46AB80(quest,1)` を呼ぶ（`0x52990A..0x529913`）。
- スクリプト側から見た接続は別系統：SetStage/CompleteQuest/StartQuest/StopQuest はスクリプト impl が上記 core を直接呼び、GetStage/GetStageDone は condfunc が `0x529750/0x529B30` を呼ぶ。DIAL/INFO の `QSTI` と CTDA は別経路（既存 v1015）。

## 3. ジャーナル更新の実行時経路

### 3.1 エントリ生成と遅延本文読取

- ローダ `0x52A570` は CNAM を見つけると、現在のブロック item の `+0x61 = 1` を立てる（`0x52A719..0x52A721`）が、**CNAM 本文は block に保存しない** `[確定(命令)]`。QSDT ブロックにはレコード内 QSDT 序数 `+0x60` と QUST レコードのファイルオフセット `+0x5c`（reader+0x25c を保存）が入る（`0x52A7CC..0x52A7D2`, `0x52B2CF..0x52B2DA`）。
- 本文取得 `0x52AF40(ecx=block, arg=quest)` は、`0x46B680(quest,-1)`→`0x4520F0`→`0x451460(reader, block+0x5c)` で QUST レコード位置へ戻り、`0x4511C0` で FormType を照合した後、サブレコードを再走査する `[確定(命令)]`。
  - 各 QSDT サブレコードを数え、`block+0x60` と一致する QSDT の後に現れる CNAM のペイロード（length は reader+0x254）を読み出し、グローバル String `0xB36300` にコピーしてそのポインタを返す（`0x52AFE8..0x52B033`, `0x52B036..0x52B060`）。
  - 一致する CNAM が無ければ 0 を返す。キャッシュ `[0xB362FC]` は最後に読んだ block、グローバル String `0xB36300` は最後の本文を保持する。
  - `0x46B680(quest,-1)` が辿る `quest+0x10` のリスト本体の型名は `[部分確定]`（末尾要素を取り、そこからファイルリーダを得る動作のみ命令確認）。ただし `block+0x5c` のレコードオフセット再シーク→QSDT 序数照合→CNAM 取得の流れは `[確定(命令)]`。
- `0x47D390` は時計 `0xB332E0` から取った日付要素を 2 つの u16（通算日と年）に詰めて 4B オブジェクトを作る。`0x47D400` はその 4B 日付をロケール/月名付き文字列（`"%d%s of %s, 3E%d"` 形式、`0x47D330` の暦テーブル）へ変換する `[確定(命令)]`。

### 3.2 段階確定 → ジャーナル登録・通知（0x52ADF0 → 0x6697A0）

`0x52ADF0` で CTDA を通過したブロックのうち、`block+0x61 != 0`（CNAM あり）だけが `0x6697A0(player, block)` を呼ぶ `[確定(命令)]`。`0x6697A0` の流れ `[確定(命令)]`:

1. `player+0x5ec` のリストを走査する（`0x6697F5..0x66983A`）。
   - 同じ block が既にあり、かつ `quest+0x3c & 8 == 0` なら即 return（同じエントリの二重登録防止）。
   - 同じ quest に属する別 block が既にあれば `local_239=1`（新規クエストではなく更新）にする。
2. `player+0x5ec` へ block を追加する（`0x446CB0`、`0x669840..0x669841`）。これがジャーナル履歴リストの実体。
3. `0x4F9FA0()`（global byte `0xB09E25`）が偽なら UI 通知を飛ばす。真なら:
   - `block+0x00 & 1`（QSDT bit0）でメッセージ種別を決める。
     - bit0=1: 完了メッセージ。文字列は `[0xB382D0]` を `"%s: %s"` に当て、`local String` に `UIQuestUpdate`（0xA68F10）を設定（`0x6698AE..0x6698E2`）。`0x660450(player, 0)` で選択中クエストを解除。
     - bit0=0 かつ `local_239=0`: 新規クエスト。`[0xB382C8]` を当て、`UIQuestNew`（0xA68F20）を設定（`0x6698EC..0x66991D`）。選択中クエストが未設定なら `0x660450(player, quest)` を呼ぶ（`0x669922..0x669936`）。
     - bit0=0 かつ `local_239=1`: 更新。`[0xB382D8]` を当て、`UIQuestUpdate` を設定（`0x66993D..0x66996A`）。
   - クエスト名は `quest+0x34`、本文は `0x52AF40(block, quest)`、日付は `0x47D400(block+0x64)`、アイコンは `quest+0x28`。
   - `0x66996F..0x6699BF`: `quest+0x28` を `"Icons\\%s"` に整形し、`0x57ADD0(message, 10.0, iconPath, labelString)` を呼ぶ（`0x57ADD0` は HUD 系通知 `0x5A95C0` へ委譲）。ここで `UIQuestNew`/`UIQuestUpdate` の文字列が渡る。
   - `0x669A20..0x669CF0`: `quest_added.xml` の GenericMenu を `0x57B370` で生成する。3 分岐（新規 / 更新 / 完了）で `user0` メッセージ、`user1` クエスト名、`user2` 日付、`user3` CNAM 本文、`user4` `"Icons\\"+ICON` を設定し、`0x57DE50(9/10)` を呼ぶ。`quest_added.xml` 側は `QuestAddedMenu.user0..user4` をそれぞれ `qadd_quest_message` / `qadd_quest_name` / `qadd_quest_date` / `map_item_body` / `map_log_item_icon`（image の filename）へ結線する `[確定(データ)]`。
4. 戻り値は 1（`0x669CFE`）。

### 3.3 選択中クエストと一覧抽出

- `player+0x5f4` が選択中（トラッキング中）の TESQuest*。`0x660450(player, quest)` は現在値と比較し、変化があれば `player+0x5f4 = quest` を設定し `0x529A20(player+0x5f8)` を呼ぶ（`0x660450..0x660480`）。`quest==0` なら `0x4526E0` 経由のクリア処理 `[確定(命令)]`。
- `0x52A8A0(outList, selectedQuest, completedFlag, appendMode)` は `player+0x5ec` を走査してジャーナル一覧を作る `[確定(命令)]`:
  - 各項目 `block` の `block+0x68`（TESQuest*）が null なら飛ばす。
  - `selectedQuest != 0` のとき: `quest == selectedQuest` だけを通す（完了フィルタは適用しない）（`0x52A8E6..0x52A8F1`）。
  - `selectedQuest == 0` のとき: `(quest+0x3c >> 1) & 1`（completed bit1）と `completedFlag` を比較し、同じ quest の重複を除いて採用。
  - 採用候補は `block+0x64 != 0`（日付確定済み）かつ `0x52AF40(block, quest) != 0`（CNAM 本文あり）でなければならない（`0x52A918..0x52A928`）。
  - `appendMode` で出力リストの追加方法を切り替える（0 は 0x446CB0、非0 は 0x67B1E0）。

### 3.4 ジャーナル画面（MapMenu 0x3FF の log page）

Oblivion のクエストジャーナル画面は独立メニューではなく **MapMenu 0x3FF** の log ページ（`map_menu.xml`）である `[確定(命令)]`。`map_menu.xml` の `map_log_window` に `map_item_template` があり、`listindex`・`user1..user6` をコードが埋める `[確定(データ)]`:

```text
XML の参照                       trait ID  コード側の値（0x5BACB0）
------------------------------- ---------  ---------------------------------------------------------
listindex                       0xFAA      0x5BACB0 が iStack_348 (0,1,2...) を設定
user1  (entry's name)           0xFAF      クエスト名（quest+0x34）        0x5B8D00 と 0x5BAF80..0x5BAF9C
user2  (entry's date)           0xFB0      0x47D400(block+0x64) = 日付文字列 0x5BAFA1..0x5BAFC1
user3  (entry's body)           0xFB1      0x52AF40(block, quest) = CNAM 本文 0x5BAFDB..0x5BAFF9
user4  (entry's icon)           0xFB2      "Icons\\" + quest+0x28 (ICON)      0x5BAFFE..0x5BB052
user5  (entry's y)              0xFB3      local_350（一覧スクロール位置）  decompiled L324958..L324959
user6  (is active quest)        0xFB4      (quest == [player+0x5f4]) + 1     decompiled L324960..L324961
map_log_item_icon filename       -          parent().user4 をそのまま参照     map_menu.xml:887..895
map_item_body string             -          parent().user3                     map_menu.xml:871..885
```

- 呼び出し元は `0x5BB1B0` / `0x5BB210` / `0x5BB880` からの `0x5BACB0(param)`。`0x5BACB0` は `FUN_00589B70(0x3FF)`（MapMenu）を取得し、`FUN_005898F0()` のアクティブウィジェットを得る `[確定(命令)]`。
- `0x5BACB0` は page/状態（trait 0xFae=user0 の整数 `FUN_00588BD0(0xfae)`）を読み、選択中クエストが完了済みなら `0x660450(0)` で解除してから、`0x5B8FC0(pageCode)` を呼ぶ（`0x5BAD20..0x5BADA5`）。
- `0x5B8FC0(param)` は 4 つの GMST 文字列からタイトルを選ぶ `[確定(命令)]`:
  - `0x34` → `[0xB39468]` `sJournalTitleCompleted` ("Completed Quests")
  - `0x33` → `[0xB39460]` `sJournalTitleCurrent` ("Current Quests")
  - `0x36` → `[0xB39458]` `sJournalTitleActive` ("Active Quest")
  - `0x35` → `[0xB39470]` `sJournalTitleCompletedDetails` ("Completed Quest Detail")
  - 文字列を `0x58CED0(0xFAF, title)` に渡し、時計 `0xB332E0` から作った日付文字列を `0x58CED0(0xFB0, date)` に渡す（0x5B8FE6..0x5B90A9）。
- `0x5BACB0` の一覧取得は `0x52A8A0(&list, selectedQuest, page == 5, 1)`（`0x5BAE3C..0x5BAE5C`）。`page==3` のときは `selectedQuest = [player+0x5f4]` を使い、page 4/5 は全クエスト対象（5 が完了済みフィルタ）`[確定(命令)]`。
- `0x5BB880`（MapMenu の入力/イベント処理、param_2 はコマンド/キー定数）のうち、`0x33`/`0x34` 系の選択操作で `[player+0x5f4]` のクエストを走査し、`0x660450(quest)` を呼んで `0x5BACB0(0)` を再実行する（`0x5BBAC9..0x5BBBBB` 付近）。`0x2B`（選択/決定）では `0x5BB9DC..0x5BC0CB` で `0x5B8D00` の名前と page に応じて `0x5B8DC0` の確認メニューや `0x5B91E0` を分岐する `[確定(命令)]`。
- コンソール表示は別系統: `ShowQuestLog` impl 0x5120A0 と `ShowFullQuestLog` impl 0x512220 は `0x52A8A0` と `0x52AF40` を呼び、本文・日付・件数（`"%d of %s, %d"` 0xA4D4BC、区切り `"----"` 0xA4D4CC）をコンソールへ出力する（MapMenu や ICON は触らない）`[確定(命令)]`。`ShowFullQuestLog` はクエスト引数ありで `0x52A8A0` にその quest を渡し、`ShowQuestLog` は完了フラグ側の一覧を出す。

## 4. SCRI と ICON の確定

### 4.1 SCRI（クエスト添付スクリプト）

- **レコード**: QUST の `SCRI` サブレコードは 4B FormID。ESM 実測で 390 レコード中 255 件（distinct 255、0 なし）、すべて既存 SCPT レコードへ解決し、解決先 SCPT の SCHR scriptType は 255/255 が `1`（Quest）`[確定(データ)]`。
- **ローダ**: `0x52A570` の SCRI 分岐（`0x52A6C8..0x52A6E5`）が `0x4510E0` で 4B FormID を読み、`quest+0x1c` に保存して `quest+0x18`（TESScriptableForm）を `0x46F020` で解決する `[確定(命令)]`。`0x46F020` は FormID を `0x46B250`→`0x9832E6` で Script* に変換し、`quest+0x1c` を Script* に置き換える（失敗時 `"Unable to find script (%08X) on owner object ..."`）`[確定(命令)]`。
- **読み手・実行**:
  1. `0x529860`（TESQuest vtable +0x6c、quest 初期化）が `0x46F020` を呼んだ後、`quest+0x1c != 0` なら `0x4FBDC0` で ScriptEventList を生成して `quest+0x58` へ保存する（`0x529871..0x529899`）`[確定(命令)]`。`0x4FBDC0` は `[new] = ecx(Script*)` と `[new+0xc] = 0x4FA910()` の 0x14B オブジェクトを作る。
  2. `0x529AA0` は `quest+0x1c != 0` なら `ecx = quest+0x1c`（Script*）として `0x4FBE00` を呼び、スタック引数に `quest+0x58`（ScriptEventList）を渡す（`0x529AA0..0x529AB8`）`[確定(命令)]`。
  3. `0x529AA0` の唯一の直接呼出元は `0x4402F0` 内 `0x440333`。`0x4402F0` は `0x4F9FA0` が真のとき `[0xB33A98]+0x84` のクエストリストを走査し、`byte[quest+0x3c] & 1`（running）のクエストだけ `0x529AA0` を呼ぶ `[確定(命令)]`。
  4. `0x4FBE00` は `ecx` の Script オブジェクトの `+0x20` を確認し、`+0x28`（quest script フラグ）と `+0x38`/`+0x3c` の遅延時間を扱う `[確定(命令)]`。
- **app 実装に必要なこと**:
  - `QuestRecordParser::parse` は SCRI を未処理で、`QuestRecord` に `scriptFormID` フィールドが無い。`ESMFile::decodeQuest` は `qst.scriptFormID = rec.getFormID("SCRI")` を読んでいる（`app/src/main/cpp/assets/esm_reader.cpp:985`）が、`QuestRecord` へ渡らない。SCRI を `QuestRecord` に追加して `registerQuest`／`QuestFlowEntry` に保持する必要がある。
  - 実行側では `ScriptManager::loadScripts` / `ESMManager::getAllScripts` が実行時に一度も呼ばれておらず（app 内呼出はテストのみ）、SCPT スクリプトが `ScriptManager::scripts_` に載らない。ESM の `getAllScripts()` を ScriptManager へロードし、`quest.scriptFormID` から Script を解決してクエスト開始/停止・running フラグに連動して実行する経路が未実装。
  - `QuestFlowController` にはクエスト専用 ScriptEventList／`0x529AA0` 相当の毎フレーム実行がない。`QuestStageManager::triggerStageScripts` はブロックのインラインスクリプト（SCHR/SCDA）だけを起動しており、SCRI のクエストスクリプトは走らない。

### 4.2 ICON（クエストアイコン）

- **レコード**: QUST の `ICON` は zstring（NULL 終端）。ESM 実測で 390 レコード中 283 件、空 0、最大長 37、distinct 34 パス。内訳は `Quest\icon_*.dds` 系 20 種（計 230 件相当）と `Quests\iconSE*.dds` 系 14 種（計 53 件）で、大小文字・単複の両方の接頭辞が実データに現れる `[確定(データ)]`。
- **ローダ**: `0x52A570` の ICON 分岐（`0x52A765..0x52A787`）が `quest+0x24`（TESIcon、vtable 0xA541BC）を `0x4700E0` に渡す `[確定(命令)]`。`0x4700E0` は `0x450C20` で zstring を読み、サブオブジェクト `+4`（= `quest+0x28`）の String に `0x4028D0` で格納する。空サブレコード時は `+4` を free して 0 にする（`0x47013B..0x470152`）`[確定(命令)]`。
- **読み手（静的走査）**:
  1. `0x5BACB0`（MapMenu ジャーナル一覧）: `mov eax,[ebp+0x28]`（ebp=quest、`0x5BAFFE`）、空なら空文字列、非空なら `sprintf(local, "%s\\%s", "Icons", icon)` で整形し、アイテムウィジェットの trait `0xFB2`（user4）へ `0x58CED0`。`map_menu.xml` の `map_log_item_icon` が `parent().user4` を filename に使う `[確定(命令)][確定(データ)]`。
  2. `0x6697A0`（段階確定通知）: `quest+0x68`→quest、`mov eax,[eax+0x28]`（`0x66996F` と `0x669A48` の 2 箇所）、同様に `"Icons\\%s"` を作り、HUD 通知 `0x57ADD0` のアイコン引数および `quest_added.xml` の `user4`（`map_log_item_icon` image の filename）へ渡す `[確定(命令)][確定(データ)]`。
  - これ以外に `quest+0x28` を直接読む実行時消費は、`docs/Oblivion_decompiled.c` の `"Icons"` 消費箇所と `+0x28` 読取関数の走査で確認できなかった（`ShowQuestLog` 0x5120A0/0x512220 は ICON を読まない。他はアイテム/装備/フェイス等の別構造のアイコン）。`[確定(命令)]`（走査範囲: decompiled と既存 `s58_quest` 経路）
- **app 実装に必要なこと**:
  - ESM 生読込は既にある: `QuestRecordParser` が `ICON`（と legacy `SCRN`）を `outRecord.iconPath` に格納（`app/src/main/cpp/quest/quest_record.cpp:257-265`）、`ESMFile::decodeQuest` が `qst.iconPath = qst.questRecord.iconPath`（`esm_reader.cpp:1002`）。テスト `esm_layout_tests.cpp:2067-2076` は `icons == 283` と `0x00081DD5` の `Quests\iconSEMisc.dds` を実測値として固定している。
  - 不足は **UI 消費**: 現行 `QuestUI`（`ui/quest_ui.cpp`）と `UIQuestLog`（`ui/ui_quest_log.cpp`）はタイトル/状態/説明/目標/報酬のテキストだけで、アイコン画像の読込・描画を持たない。`iconPath` は `QuestRecord` に存在するが、`Quest`（`game/quest.h`）やジャーナル項目へ渡されず、`QuestFlowController` から UI への公開もされない。EXE の `"Icons\\" + icon` 規則と `map_item_template` の 64x64 画像表示、および `quest_added.xml` の `user4` 通知画像に相当する描画・パスの解決（既存 assets の `textures/ui/icons/menus/icons_quest__icon_*.png` 等との対応付け）が必要。

## 5. 現行 app との対応と未実装範囲

`app/src/main/cpp` の現状は次のとおり（すべて read-only 読取）`[確定(ソース)]`。

```text
項目                app の現状（ファイル:行）                                              EXE との差・未実装
------------------  --------------------------------------------------------------------  ------------------------------------------------------------
QUST デコード       decodeQuest esm_reader.cpp:978-1006; QuestRecordParser quest_record.cpp:94-276
  SCRI              qst.scriptFormID へ読む (esm_reader.cpp:985) が QuestRecord に無い       SCRI が実行経路へ届かない
  ICON              QuestRecordParser が iconPath へ読む (quest_record.cpp:257-265)         UI 消費なし。v1021 TSV の「SCRI/ICON 未実装」は生読込について古い
  INDX/QSDT/CNAM    stage/block 構築 (quest_record.cpp:147-225); scriptIndex はステージ毎に 0 リセット EXE の +0x60 はレコード全体 QSDT 序数
  CTDA owner        currentTarget/currentBlock/currentStage/quest (quest_record.cpp:241-256) 実データ owner は quest 719/block 950/target 2115/stage 0
SetStage           fnSetStage script_functions.cpp:634-656 -> QuestFlowController::setStage    core 0x529AC0 相当はあるが 0x52B080 の entry+1 フラグ無し
GetStage           fnGetStage script_functions.cpp:658-672 -> getCurrentStage               currentStages_ の int32。単調最大の保証は setStage 次第
GetStageDone       fnGetStageDone script_functions.cpp:2191-2193 -> fnIsQuestStageDone 1917  getCurrentStage >= stage の近似。EXE は entry+1 の完全一致 Flag
StartQuest          fnStartQuest script_functions.cpp:1833-1851 -> activateQuest             EXE は running bit0 + save 通知。app は初期段階を setStage して script 起動 (quest_flow_controller.cpp:233-240)
CompleteQuest       fnCompleteQuest script_functions.cpp:1853-1871 -> completeQuest         EXE 0x529840(1) 相当。app は QuestManager と flow の二重通知あり
StopQuest           fnStopQuest script_functions.cpp:1988-2009 -> stopQuest                 EXE は running bit0 クリア。app は REGISTERED へ戻す
段階条件の自動前進   QuestFlowController::update 112-123 と QuestStageManager::update 204-209  EXE に毎フレームの段階自動前進 CTDA スキャンは無い
                     evaluateStageConditions 280-308 が active/registered を走査
StageCondition       StageConditionEvaluator quest_stage_manager.cpp:11-158                  7 関数のみ、GetInCell/GetDistance は常に false、GetStage は state 比較
                     関数 index 56/58/59/46/47/67/1; evalGetStageDone は COMPLETED を返す
段階ブロック条件     QuestStageManager::triggerStageScripts 372-406 は block.conditions を評価   EXE は CTDA 通過時だけ日付/完了/通知/script を実行
完了判定             stageEntry->isCompletionStage() を遷移時に見る (stage_manager.cpp:260-268)  EXE は QSDT bit0 ブロックの CTDA 通過後に 0x529840(1)。app はブロック条件を無視し得る
                     checkCompletionStage 416-421 -> QuestManager::completeQuest
失敗判定             StageTransition::isFailure は初期値 false のまま (quest_stage_manager.h:41)  EXE 段階経路に失敗フラグなし。failQuest/checkFailStage は app 独自
ジャーナル本文       block.logText をパースするが StageTransition.logText (stage_manager.cpp:265)  EXE は CNAM を block+0x61 フラグで通知・遅延取得し 0x52A8A0 で一覧化
                     の消費者なし。UI は表示しない
ジャーナル日付       日付モデル・履歴リストなし                                                   EXE は 0x47D390 で日付を block+0x64 に保存
ジャーナル通知       なし                                                                     EXE は 0x6697A0 が HUD 通知(0x57ADD0) + quest_added.xml
ジャーナル選択       UI 内の一時 selectedQuest / selectedQuestIndex のみ (quest_ui.h:25, UiQuestLog:35) EXE は player+0x5f4 の選択中クエストを永続化
QUEST UI 配線        Renderer は QuestUI のみ生成・描画 (renderer.cpp:3102,6490,9399); UIQuestLog は CMake 登録のみで未使用  journal 画面/一覧/アイコン/通知の実体なし
QuestManager 連携    activateQuest が createQuest の戻り値 id を捨てて acceptQuest(questFormID) (quest_flow_controller.cpp:216-221)  FormID キーで create されない (createQuest は 1000 から連番 quest_manager.cpp:67-69,105-115)
 ScriptManager       loadScripts/getAllScripts の実行時呼出ゼロ。init は functions_.init のみ             SCRI/SCTX の SCPT スクリプトが実行に載らない
```

- v1021 TSV の QUST 行は「14 tags 中 SCRI/ICON の2を除く12を esm_reader が読む。解析 14/14・実装 12/14」となっているが、現行コードでは `ESMFile::decodeQuest` が SCRI を `QuestData::scriptFormID` へ読み、`QuestRecordParser` が ICON を `QuestRecord::iconPath` へ読み、`esm_layout_tests.cpp:2034-2076` が `scri==255` / `icons==283` / `0x00081DD5` の両フィールド値を実測 assert している。**「生読込が無い」という意味の 12/14 は現行コードと不一致**。実行時消費（SCRI スクリプト実行・ICON 描画／通知）が未実装であることは事実であり、分母 14 の数値を解析済みの根拠に流用しない。
- app には `QuestFlowController::saveQuestStates` / `loadQuestStates` の定義があるが（quest_flow_controller.cpp:518-617）、実行時の呼出元は見つからない（save_manager は QuestManager 側を別途保存）。ジャーナル履歴・日付・選択中クエストの保存復元も未モデル `[確定(ソース)]`。

## 6. 停止条件の確認と未確定

- **停止条件**: 該当なし。
  - 段階遷移の未確定な分岐割れなし。主経路 `SetStage 0x502CB0→0x529AC0→0x52B080→0x52ADF0` は一意。副経路としてコンソール `caqs` 0x50E600 が `0x52B080` を直接呼ぶことを確認したが、共有関数の既知の第二入口で、裁定不能な分岐ではない。
  - ジャーナル更新の入口は直接呼出しを確認（`0x52AEEE→0x6697A0`、`0x5BB204/0x5BB2A4/0x5BB2B4/0x5BBB06/0x5BBB90/0x5BBE6C→0x5BACB0`、`0x5BB1B0→0x5BACB0`）。3 段以上先の呼出元追跡に依存していない。
  - SCRI の読み手（0x52A570 ロード→0x46F020 解決→0x529860 init→0x529AA0 tick）、ICON の読み手（0x5BACB0, 0x6697A0）は静的走査で特定できた。
- **未確定・範囲外**:
  - `quest+0x3d` の意味（DATA 2B のうち flags 以外）と `quest+0x3c` bit2 の用途は本経路で参照されず `[未確定]`（既存 §58 R6 の残件）。
  - `0x52AF40` が使う `0x46B680(quest,-1)` の `quest+0x10` リストの型名は `[部分確定]`。ただしオフセット再シーク→QSDT 序数照合→CNAM 読取の実動作は命令で確認。
  - `QuestManager::FAILED`/`failQuest`/`StageTransition::isFailure` は app 独自の状態で、EXE のクエスト段階経路からは到達しない。他システム（ダイアログ/犯罪/コンソールの別経路）での失敗相当の扱いは本ノートの確認範囲外 `[未確定]`。
  - 実機動作・app への実装は未実施（read-only 解析のため）。既存 `app/` の動作確認・テスト実行はしていない。

## 7. 実行コマンドと証跡

- ESM 実測: `python3 /tmp/opencode/v1022_esm_probe.py > /tmp/opencode/v1022_esm_probe.txt`（出力の要点は §1・§4 に引用。`QUST_records 390`, `QUST_tags 14`, `parse_errors 0`, `MD5 1d276c84cbefb66cb420150801f49f3d`）。
- EXE 実命令: `python3 /tmp/opencode/pe_dis.py <start> <end>`（PE の `.text` を VA→file offset 変換し capstone 5.0.7 で線形逆アセンブル）。本ノートの `[確定(命令)]` はこの出力と `docs/Oblivion_decompiled.c` の該当関数（`FUN_0052a570`, `FUN_0052adf0`, `FUN_0052af40`, `FUN_0052b080`, `FUN_0052b0c0`, `FUN_0052b1f0`, `FUN_00529ac0`, `FUN_00529b30`, `FUN_00529820`, `FUN_00529840`, `FUN_00529860`, `FUN_00529aa0`, `FUN_0052a8a0`, `FUN_006697a0`, `FUN_005bacb0`, `FUN_005bb880`, `FUN_004402f0`, `FUN_005120a0`, `FUN_00512220`, `FUN_0046f020`, `FUN_004700e0` 等）を突合した。
- メニュー XML: `tools/BSAFileExtractor/extracted/menus/main/map_menu.xml:659-895`（log page / `map_item_template`）、`.../generic/quest_added.xml:1-135`（`QuestAddedMenu.user0..user4`）。
- app 確認: `app/src/main/cpp/quest/quest_record.cpp`, `quest_stage_manager.cpp`, `quest_flow_controller.cpp`, `app/src/main/cpp/assets/esm_reader.cpp`, `app/src/main/cpp/assets/esm_reader.h`, `app/src/main/cpp/script/script_functions.cpp`, `app/src/main/cpp/script/script_manager.cpp`, `app/src/main/cpp/ui/quest_ui.cpp`, `app/src/main/cpp/ui/ui_quest_log.cpp`, `app/src/main/cpp/game/quest_manager.cpp`, `app/src/main/cpp/engine/renderer.cpp`, `app/src/main/cpp/tests/esm_layout_tests.cpp`, `app/src/main/cpp/tests/esm_behavior_tests.cpp`。
