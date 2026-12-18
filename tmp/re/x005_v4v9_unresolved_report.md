id: x005
title: V4 + V9 報告 — 抽出ノイズ行と間接呼出専用行の分類 (Oblivion.exe v1.2.0416)
claim: fldz で結果スロットに **0.0 既定**を fstp [ecx] で書いた後、**状態バイトを判定**
status: confirmed
kind: legacy
targets: 0x400, 0x977C50, 0x24cd158d, 0x0011, 0x0141, 0x1160, 0x24CD198D, 0x4d8a30, 0x509030, 0x65a2c0, 0x88d370, 0x9832e6
evidence: 本文参照
created: 2026-10-23
split: none

# V4 + V9 報告 — 抽出ノイズ行と間接呼出専用行の分類 (Oblivion.exe v1.2.0416)

> 作成日: 2026-10-23
> 対象: `docs\RE_EXE_REPORT.md` (11,630行) / `tmp\re\svm_495_miss_addrs.md` (505行)
> マッピング: ImageBase=0x400000, .text RVA=0x1000, PointerToRawData=0x400
> `VA = 0x400C00 + file_off` / .text 画像範囲 `0x401000`〜`0xA27C39`

---

## 1. セルフテスト 4/4 PASS

| # | 検証内容 | 実測値 | 期待値 | 結果 |
|---|---------|--------|--------|------|
| 1 | `bytes@0x504050` | `518b4c24188b5424` | `518b4c24188b5424` | PASS |
| 2 | `bytes@0x4FB580` | `578b7908` | `578b7908` | PASS |
| 3 | `string@0xA7035C` | `.\AI\CombatController.cpp` | `.\AI\CombatController.cpp` | PASS |
| 4 | テーブル532件 + opid 0x0015 impl | `0x504560` | `0x504560` | PASS |

- オペコードテーブル: 基底 `0xB0AF48`, エントリ長 `0x28`, 532件, `+0x08`=u16 opid, `+0x18`=u32 impl
- GT生成規則 (`regen2.py::gt_calls`): impl から capstone 線形デコード → `int3` で停止 /
  `ret` 直後が `0xCC` なら停止 → **in-.text の直接 E8 を先頭5件**

---

## 2. V9 — 直接E8呼出ゼロの行の分類（20件）

### 2.1 対象の内訳（実測で確定）

| 区分 | 件数 | opid |
|------|------|------|
| 台帳の空欄行（外部呼出セルが空） | **12** | 0x0011, 0x0012, 0x0013, 0x011A, 0x0124, 0x0152, 0x015A, 0x0161, 0x0165, 0x016B, 0x10BA, 0x10BC |
| タスク想定だが**台帳に行として存在しない** | **8** | 0x0141, 0x0173, 0x101F, 0x10DC, 0x110C, 0x114A, 0x115F, 0x1160 |
| 台帳中で impl=0x977C50 の行 | **0** | （該当7 opid はいずれも台帳非掲載） |

**修正**: タスク記載の「impl=0x977C50 を共有する opid 6件」は誤り。実測では **7件**
（0x0141 / 0x0173 / 0x10DC / 0x110C / 0x114A / 0x115F / 0x1160）。0x0141〜0x1160 の
台帳非掲載8件のうち 0x101F のみ別 impl。

### 2.2 分類結果 — K1=8 / K2=1 / K3=0 / K4=11

#### K1 極小定数返しスタブ（8件）

| opid | 名称 | impl | size | 実体 (hex / 命令) |
|------|------|------|------|-------------------|
| 0x0141 | TestCode | 0x977C50 | 3B | `b001c3` = `mov al,1; ret` |
| 0x0173 | BeginTrace | 0x977C50 | 3B | 同上 |
| 0x10DC | ShowNameMenu | 0x977C50 | 3B | 同上 |
| 0x110C | TrapUpdate | 0x977C50 | 3B | 同上 |
| 0x114A | AddAchievement | 0x977C50 | 3B | 同上 |
| 0x115F | StartMasterFileSeekData | 0x977C50 | 3B | 同上 |
| 0x1160 | DumpMasterFileSeekData | 0x977C50 | 3B | 同上 |
| 0x0152 | ShowRenderPasses | 0x500820 | 8B | `b001a2d82cb400c3` = `mov al,1; mov byte [0xb42cd8],al; ret` |

`0x977C50` は常に真を返すスタブ（`cc×4` 前置、E8 呼出103件）。空欄の理由:
**本体に1つも call を持たない**。

#### K2 間接呼出のみ（1件）

| opid | 名称 | impl | size |
|------|------|------|------|
| 0x0165 | SaveIniFiles | 0x513B60 | 70B |

| 呼出位置 | 命令 | ソース（後方トレース） | オフセット |
|----------|------|------------------------|-----------|
| 0x513B7F | `call edx` | `0x513B75: mov edx, dword ptr [eax+0x14]` | +0x14 |
| 0x513B92 | `call edx` | `0x513B8A: mov edx, dword ptr [eax+0x1c]` | +0x1C |
| 0x513BA1 | `call edx` | `0x513B99: mov edx, dword ptr [eax+0x18]` | +0x18 |

`+0x14 / +0x18 / +0x1C` は C++ vtable オフセット（スロット 5 / 6 / 7）だが、取得元が
`[eax+disp]` の**素の関数ポインタ欄**であり RTTI vtable (`vtable_map.txt`) との
突合は行わず（基底 `eax` の型が未特定）、**スロット・オフセットとトレース元のみ特定**。

**vtable 照合できた具体例（別セッションの V3 由来・生バイト検証済み）**:
`0x4AE990` は `mov edx,[ecx]` → `mov eax,[edx+0x354]` → `call eax`。
オフセット `0x354` = スロット `0xD5` (213) で、RTTI vtable の大規模クラス
（n_methods > 214）のみが候補となる vt+0x354 呼出として文書と一致。

#### K3 空関数（0件）

即 `ret` / `int3` のみの関数は **0件**。

#### K4 その他 — call を1つも持たない完全インライン処理（11件）

> **⚠️ 訂正（2026-10-23, V17）**: 下表の ScriptEffect 4件（`0x0011`/`0x0012`/`0x0013`/`0x10BA`）の記述
> 「`fldz` + null チェック → 0.0 返却」は**不完全で、no-op でもない**。実際は:
> `fldz` で結果スロットに **0.0 既定**を `fstp [ecx]` で書いた後、**状態バイトを判定**
> （Start=`byte0` / Finish=`byte1` / Update=`obj+0x29`）し、**成立時は `fld1`（1.0）で上書き**する。
> `Elapsed` は `[eax+4]` の実経過秒。**戻り値は全件 `mov al,1`**。call が0件なのは完全インライン実装のためであり、
> 「引数を読んで何もしない」状態ではない。**移植で no-op 化は不可。**
> また ディスパッチャは **`0x5169A0`（イベント系）/ `0x4FCA30` GetOpcodeEntry 経由（汎用系）/ `0x4FAB20`（カーソル系）**
> の3経路、+0x1C は既定 `0x4FDE30`・+0x20 は0（代替経路なし）。
> 詳細: `tmp\re\v017_scripteffect_noop_report.md`（417行）。下表の残り7件（Toggle 系/Get系）も V17 で全件**実処理**と確認済み（no-op 0件）。

| opid | 名称 | impl | size | 挙動（先頭命令） |
|------|------|------|------|------------------|
| 0x0011 | ScriptEffectStart | 0x5022F0 | 38B | `fldz` + null チェック → 0.0 返却 |
| 0x0012 | ScriptEffectFinish | 0x502320 | 39B | 同型 |
| 0x0013 | ScriptEffectUpdate | 0x50A120 | 39B | 同型 |
| 0x10BA | ScriptEffectElapsedSeconds | 0x502350 | 31B | `fldz` 系 |
| 0x011A | ToggleGrassUpdate | 0x501A60 | 18B | `cmp byte[0xb09ae4],0; sete al` フラグ反転 |
| 0x0124 | ToggleShadowVolumes | 0x5087A0 | 18B | `mov al,1; cmp` 系 |
| 0x015A | ToggleRefractionDebug | 0x508180 | 45B | 3条件のフラグ分岐 |
| 0x0161 | ToggleHDRDebug | 0x503CE0 | 46B | 同型 |
| 0x016B | ToggleWaterRadius | 0x50D8C0 | 17B | `cmp byte[0xb0703c],0` |
| 0x101F | GetButtonPressed | 0x5072B0 | 104B | ビットテスト (`shr`/`and` 1bit) |
| 0x10BC | GetPCSleepHours | 0x50BAA0 | 20B | `mov eax,[0xb333c4]; fild` |

いずれも **in-.text 直接 E8 を0件**（= 空欄セルと GT が完全一致）。
バイト列は `ret` 後の `0xCC` パディングで終端しており、GT 規則の停止条件とも整合。

---

## 3. V4 — opid 0x1078 のノイズ生成経路（裏取り完了）

### 3.1 現状のセル（修正前）

`tmp\re\svm_495_miss_addrs.md` L352 / `docs\RE_EXE_REPORT.md` L11112:

```
| 328 | 0x1078 | Op1078 | 0x00508C30 | 160B | - | - | 0x24cd158d, 0x4d8a30, 0x9832e6, 0x65a2c0, 0x88d370 |
```

`0x24cd158d` は 32bit 画像外（`.text` は `0x401000`〜`0xA27C39`）。

### 3.2 判明した生成経路（生バイトで確定）

| # | 事実 | エビデンス |
|---|------|-----------|
| 1 | impl `0x508C30` の**正しい境界デコード**の頭5 call は `0x4FAE80, 0x4EFE80, 0x4BE5A0, 0x4BD980, 0x4F1630` | capstone 線形デコード（`int3` 終端、in-.text） |
| 2 | 旧抽出は**窓先頭 `0x509030` = impl+0x400**（命令境界ずれ）からデコードしていた | 文字列 `E8 58 89 7C 24` が **ちょうど `0x509030`（impl+1024）** に存在 |
| 3 | その窓の頭5 call = `0x24CD198D, 0x4D8A30, 0x9832E6, 0x65A2C0, 0x88D370` | `0x509030` から線形デコード（先頭命令が `call 0x24cd198d`） |
| 4 | `.bak` の旧セル = ③の各値 **−0x400**（`rawptr 0x800` バグ） | `0x24CD198D−0x400=0x24CD158D` ✓ / `0x4D8A30−0x400=0x4D8630` ✓ / `0x9832E6−0x400=0x982EE6` ✓ / `0x65A2C0−0x400=0x659EC0` ✓ / `0x88D370−0x400=0x88CF70` ✓（**5/5 完全一致**） |
| 5 | +0x400 補正キャンペーンは画像内4件のみ復元、`0x24cd158d` は画像外ガードで除外 | 修正前のセル = ②の値（1件だけ −0x400 のまま） |
| 6 | V1 再生成は `purelist`（6桁hexのみ許可）ガードで**この行をスキップ** | `regen2.py` L73/L96-97: 8桁セルは `purelist.fullmatch` 失敗 → `skip(guard)` |

**結論**: `0x24cd158d` は「窓先頭 `impl+0x400` の境界ずれデコード値 `0x24CD198D`」に
「0x400-low マッピングバグ」が重なった2層ノイズ。TODO_re49 の仮説
（窓先頭 0x509030 / `E8 58 89 7C 24`）は**窓とバイト列まで正確に一致**し、
記録値のみ −0x400 ずれていた（＝仮説は実質的に正しい）。
**この1行が3つの補正キャンペーンを全て生き残った唯一の残存ノイズ**。

### 3.3 修正内容（適用済み・`.bak9` 作成）

| ファイル | 行 | 修正前 → 修正後 |
|----------|----|-----------------|
| `tmp\re\svm_495_miss_addrs.md` | L352 | `0x24cd158d, 0x4d8a30, 0x9832e6, 0x65a2c0, 0x88d370` → `0x4fae80, 0x4efe80, 0x4be5a0, 0x4bd980, 0x4f1630` |
| `docs\RE_EXE_REPORT.md` | L11112 | 同上 |

- バックアップ: 両ファイルとも `.bak9`
- 改行数: 504 / 11,629（**変更なし**）、CRLF / BOM 構成も維持

### 3.4 全480行（両ファイル 1,010行）スキャン結果

| 項目 | 修正前 | 修正後 |
|------|--------|--------|
| 解析行数 | 1,010（480 + 530の複製含む） | 1,010 |
| GT一致 | 1,008 | **1,010** |
| 画像外アドレス | 2（同一行の複製） | **0** |
| 8桁hex | 2 | **0** |
| GT不一致 | 2 | **0** |
| ガード行（非hexセル） | 0 | 0 |
| impl不一致（台帳 vs テーブル） | 0 | 0 |
| **残存ノイズ** | **1行（2箇所）** | **0件** |

---

## 4. 判定できなかった項目

1. **K2 の基底型未特定**: `SaveIniFiles` の `eax`（`[eax+0x14/0x18/0x1C]` の基底）が
   どの型のインスタンスかは未確定。RTTI vtable への突合は保留
   （スロット・オフセット・トレース元のみ特定済み）。
2. **台帳の Size 列と実関数長の乖離**: 例 `0x0011` は Size `160B` だが実デコードは
   38B で `int3` 終端。Size 列の出所（次関数までのパディング長の可能性）は未調査。
   呼出リスト抽出には影響なし（GT は `int3` 終端）。
3. **台帳非掲載8 opid の位置付け**: なぜ480行の MISS 表から除外されているか
   （annotate_db 登録済み等）は未確認。

---

## 5. 使用スクリプト

- `%TEMP%\opencode\vv_v4v9.py` — セルフテスト + V9分類 + V4単発解析
- `%TEMP%\opencode\vv_v4_scan.py` — 全行スキャン（`gt_calls` を regen2.py から完全移植）
- `%TEMP%\opencode\vv_fix_1078.py` — 修正適用（occurrence=1 検証 / 行数不変 / .bak9）
