id: v322
title: v322 — 次束I（#84）静的・実ファイル照合統合
claim: 判定: [確定] / [部分確定] / [推定] / [未確定] / [確定負]
status: confirmed
kind: 確定
targets: 0x2000, 0x4000, 0xD000, 0x5D8FD0, 0xB38720, 0x11000, 0x13000, 0x200, 0x3F5, 0x40F, 0x45BA00, 0x45F7F0
evidence: 確定, 部分確定, 未確定
created: 2026-11-12
split: none
claims:
  - {target: 0x18, status: hypothesis, text: "| 1 | dry 発火経路 / dry→real 2パス | [部分確定] | SaveGame+0x18 bit9を操作する命令は静的未検出。動的2パスは未確定 |"}
  - {target: 0x44, status: hypothesis, text: "| 2 | `+0x44/+0x48` | [確定] / [未確定] | ctorでは未初期化。用途は未確定 |"}
  - {target: 0xB38720, status: hypothesis, text: "| 3 | `[0xB38720]` | [未確定] | BSS動的初期化のため静的値・実検体から確定不能 |"}
  - {target: 0x5D8FD0, status: hypothesis, text: "| 6 | compare `0x5D8FD0` | [部分確定] | compare候補として列挙済み。対象フィールドの正式意味は未確定 |"}
  - {target: 0xD000, status: hypothesis, text: "| 7 | seekレイアウト | **[確定(本サンプル)]**（→§9 訂正） | 静的 SET `0xD000` / CUR `0x4000,0x2000` ＋ **実検体で該当定数は全て thumb pixels（~103..147,559）内部・構造切替なし ＝ PC .ess は CON seek 非該当**（最終版 v320 §4-3 の委任分が確定。旧「実検体位置は未一致」は探索前提＝レコード/画像マーカーの誤り） |"}
  - {target: 0x3F5, status: hypothesis, text: "| 8 | menu ID `{0,3,0x3F5,0x40F}` | [部分確定] | 集合・判定契約は静的確認。表示名は未確定 |"}
  - {target: 0x74, status: hypothesis, text: "| 9 | `[+0x74]` formID解決テーブル投入元 | [確定] | `FUN_0045DE30`内のfind-or-add経路 |"}
  - {target: 0x45BA00, status: hypothesis, text: "| 11 | `0x45BA00/0x45F7F0` 所属 | [部分確定] | 保存一覧/保存処理周辺への所属は確認。正式責務は未確定 |"}
  - {target: 0x26, status: hypothesis, text: "- `u32@0x26 = 1`"}
  - {target: 0x2B, status: hypothesis, text: "- printable候補 `None` at `0x2B`"}
  - {target: 0x33, status: hypothesis, text: "- printable候補 `Imperial Prison` at `0x33`"}
  - {target: 0x26, status: hypothesis, text: "- literal `38 + u32@0x26 == file_length` は不成立"}
  - {target: 0xD000, status: hypothesis, text: "- `0xD000`/`0x4000`/`0x2000`位置に共通レコード・画像signatureなし"}
  - {target: 0x18, status: hypothesis, text: "v316の完全カタログでは、`[reg+0x18]`への`or/and/xor/bts/add/sub`で`0x200`/`0xFFFFFDFF`を扱う命令が0件。SaveGame+0x18のsetter系は複数あるが、bit9の直接操作はない。"}
  - {target: 0x6FF9C0, status: hypothesis, text: "- `BSX`は`0x6FF9C0`の名前キー検索に渡され、対象extra探索へ進む。"}
  - {target: 0x6FFAC0, status: hypothesis, text: "- `REF`は`0x6FFAC0`を介した参照解放/refcount処理へ進む。"}
  - {target: 0xD000, status: hypothesis, text: "初回: SEEK_SET 0xD000"}
  - {target: 0x4000, status: hypothesis, text: "後続: SEEK_CUR 0x4000 または 0x2000"}
  - {target: 0xB38720, status: hypothesis, text: "2. `[0xB38720]`の初期化元。"}
  - {target: 0x5D8FD0, status: hypothesis, text: "5. `0x5D8FD0`の比較対象フィールド。"}
  - {target: 0xD000, status: hypothesis, text: "1. **項目7 seek＝[部分確定]→[確定(本サンプル)]**: v320 §4-3 の委任分が `0xD000/0x4000/0x2000（+0x11000/0x13000）を全て thumb pixels（~103..147,559）内部・構造切替なし` を確定。旧「実検体位置は未一致」は探索前提（レコード/画像マーカー）の誤り。帰結: **PC .ess は CON seek 帯非該当**（CON 分岐と無関係）。"}
  - {target: 0xB38720, status: hypothesis, text: "- 項目3 [0xB38720]: 現状[未確定]で正しいが「初期化元の静的特定」は未着手の救済余地（残件2 保持）。"}
  - {target: 0x5D8FD0, status: hypothesis, text: "- 項目6 0x5D8FD0: [部分確定] はやや甘い（候補列挙のみ＝[未確定]寄り）。害は小さく現状維持。"}
値表: claims.tsv#23912-23934, targets.tsv

# v322 — 次束I（#84）静的・実ファイル照合統合

- 対象: Oblivion Steam 1.2.0416 と実 `.ess` 1件
- 静的出典: `tmp/re/v316_v313_residuals.md`
- 動的出典: `tmp/re/v320_ess_dynamic_phaseA.md`
- 判定: `[確定] / [部分確定] / [推定] / [未確定] / [確定負]`
- 本成果物は既存証跡の統合。EXE、実 `.ess` 原本、`tmp/re/re_util.py`、ソースは変更しない。

## 1. 判定表

| # | 項目 | 判定 | 結論 |
|---|---|---|---|
| 1 | dry 発火経路 / dry→real 2パス | [部分確定] | SaveGame+0x18 bit9を操作する命令は静的未検出。動的2パスは未確定 |
| 2 | `+0x44/+0x48` | [確定] / [未確定] | ctorでは未初期化。用途は未確定 |
| 3 | `[0xB38720]` | [未確定] | BSS動的初期化のため静的値・実検体から確定不能 |
| 4 | `FUN_004610F0` / thumbnail受け先 | [部分確定] | thumb読取caller候補は確認。通常LoadGameはarg10=0でthumbを読まない |
| 5 | `BSX` / `REF` | [部分確定] | 名前キー検索・refcount解放の2経路は確定。実体名・クラスは未確定 |
| 6 | compare `0x5D8FD0` | [部分確定] | compare候補として列挙済み。対象フィールドの正式意味は未確定 |
| 7 | seekレイアウト | **[確定(本サンプル)]**（→§9 訂正） | 静的 SET `0xD000` / CUR `0x4000,0x2000` ＋ **実検体で該当定数は全て thumb pixels（~103..147,559）内部・構造切替なし ＝ PC .ess は CON seek 非該当**（最終版 v320 §4-3 の委任分が確定。旧「実検体位置は未一致」は探索前提＝レコード/画像マーカーの誤り） |
| 8 | menu ID `{0,3,0x3F5,0x40F}` | [部分確定] | 集合・判定契約は静的確認。表示名は未確定 |
| 9 | `[+0x74]` formID解決テーブル投入元 | [確定] | `FUN_0045DE30`内のfind-or-add経路 |
| 10 | name2語彙 | [部分確定] | 実検体で`Imperial Prison`を確認。語彙の一般分類は未確定 |
| 11 | `0x45BA00/0x45F7F0` 所属 | [部分確定] | 保存一覧/保存処理周辺への所属は確認。正式責務は未確定 |

## 2. 実 `.ess` との照合結果

v320の実検体は以下を確定した。

- size `836742` bytes
- version `125`
- `u32@0x26 = 1`
- printable候補 `None` at `0x2B`
- printable候補 `Imperial Prison` at `0x33`
- literal `38 + u32@0x26 == file_length` は不成立
- `78 xx` 43候補はzlib/raw-deflate完全復号0件
- PNG/JPEG/DDSは未検出
- `0xD000`/`0x4000`/`0x2000`位置に共通レコード・画像signatureなし

従って、実検体はname2の実語彙を確認できたが、seek値を実ファイル上のChange Form/thumbnail境界へ割り当てる証拠にはならなかった。

## 3. 主要根拠

### 3.1 dry

v316の完全カタログでは、`[reg+0x18]`への`or/and/xor/bts/add/sub`で`0x200`/`0xFFFFFDFF`を扱う命令が0件。SaveGame+0x18のsetter系は複数あるが、bit9の直接操作はない。

これは「dry経路が存在しない」の確定ではなく、別オブジェクトsetter、間接call、実行時初期化を除外できないため、dry→realの実行序列は未確定とする。

### 3.2 thumbnail

v316では`FUN_0045D5F0`のarg10がthumb読取フラグとして働き、通常LoadGame窓ではarg10=0。`FUN_004610F0`側にthumb読取caller候補が1件あるが、受け先型は確定していない。

v320実検体でもPNG/JPEG/DDS/BMP有効ヘッダは確認できなかったため、thumbnailの実形式・物理位置は未確定である。【訂正 →§9: 最終版 v320 §4-1 で thumbnail 実形式=**raw 8+256×192×3（w=256/h=192/pixels@103）**・物理位置=ヘッダブロック内に**確定済み**（v313 の thumb tail も[部分確定]→[確定]昇格）。無圧縮 raw なので画像署名が無いのは当然であり、本節の「未確定」は作成時点の旧ドラフト由来】

### 3.3 `BSX` / `REF`

- `BSX`は`0x6FF9C0`の名前キー検索に渡され、対象extra探索へ進む。
- `REF`は`0x6FFAC0`を介した参照解放/refcount処理へ進む。

文字列だけから正式クラス名を確定せず、現時点は部分確定に留める。

### 3.4 seek

静的命令列:

```text
初回: SEEK_SET 0xD000
後続: SEEK_CUR 0x4000 または 0x2000
```

実検体の同位置は一般バイト列で、レコード先頭・画像先頭・既知markerとの一致を示さなかった。よって静的seek契約とファイル内意味を分離して扱う。【訂正 →§9: 上記「不一致」の前提（レコード/画像マーカー）が誤り — 最終版 v320 §4-3 が該当定数を全て thumb pixels 内に特定し「構造を持たない」ことを**確定**。= seek 帯は構造的意味を持たないという裁定で、静的契約と実ファイルは矛盾しない】

## 4. 残件

1. dry bit9の間接setterと実行時発火条件。
2. `[0xB38720]`の初期化元。
3. `FUN_004610F0`の受け先型とthumbnail writerとの対応。
4. `BSX`/`REF`対象のRTTI・vtable。
5. `0x5D8FD0`の比較対象フィールド。
6. menu IDの表示名。
7. seek値と実レコード境界の対応。

## 5. 再現性

静的結論はv316 probe群、実ファイル結論はv320 probe群から再現可能。v320 probeは同一入力2回で同一MD5、exit 0。原本`.ess`は読み取り専用で扱い、変更していない。


## 9. 親による訂正と評価（2026-11-07・統合前突合）

本報告は作成時点（15:14:47）に親 lane の最終成果物 **v320（15:18:55 完成）より 4 分早くドラフトから合成**されたため、以下を**訂正**する（旧記述は inline の【訂正】マーカーで残置・削除なし）:

1. **項目7 seek＝[部分確定]→[確定(本サンプル)]**: v320 §4-3 の委任分が `0xD000/0x4000/0x2000（+0x11000/0x13000）を全て thumb pixels（~103..147,559）内部・構造切替なし` を確定。旧「実検体位置は未一致」は探索前提（レコード/画像マーカー）の誤り。帰結: **PC .ess は CON seek 帯非該当**（CON 分岐と無関係）。
2. **§3.2 thumbnail の「実形式・物理位置未確定」→ 確定済みに差替**: 形式=**raw 8+256x192x3（w=256/h=192/pixels@103）**・位置=ヘッダブロック内（v313 thumb tail の[確定]昇格を含む）。無圧縮 raw のため PNG/JPEG 署名なしは非事実。

### 所見（訂正不要・次束へ申し送り）

- 項目3 [0xB38720]: 現状[未確定]で正しいが「初期化元の静的特定」は未着手の救済余地（残件2 保持）。
- 項目6 0x5D8FD0: [部分確定] はやや甘い（候補列挙のみ＝[未確定]寄り）。害は小さく現状維持。
- 項目9・5・8・10 は親側成果物（v319/v320）と独立整合（項目9 は v319 の find-or-add 解決を正しく吸収）。

### 総合評価

- 現状のまま妥当: 8 項（1,2,3,5,8,9,10,11）/ 訂正で解消: 2 項（4=§3.2, 7）/ 軽微: 1 項（6）。**訂正後は #84 の統合採用に耐える**。
