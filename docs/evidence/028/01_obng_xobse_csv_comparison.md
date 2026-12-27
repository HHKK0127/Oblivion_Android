# #358 OBNG `re/symbols/xobse.csv` と `tmp/re/cache/named_funcs.txt` の比較（#28 判断材料）

- 実施日: 2026-12-27
- 目的: `#28`（OBNG の `re/symbols/xobse.csv` を我々の `tmp/re/cache/named_funcs.txt` へ取り込むか）の判断材料として、現物の件数・内訳・一致率・衝突・ライセンスを読み取り専用で実測する。**取込・ファイル更新は行っていない。**
- 対象タスク: `#358`（親: `#28`）
- **数値の正本**: `docs/evidence/028/obng_xobse_stats.json`（`scripts/obng_xobse_stats.py` が生成。`--check` で再計算と完全一致を検査できる。下表はその JSON の抜粋）。

## 入力（実測）

| 入力 | 取得元 / パス | 版 | 行数 / 内容 | sha256 |
|---|---|---|---:|---|
| OBNG `re/symbols/xobse.csv` | `https://raw.githubusercontent.com/Naragorn/OBNG/main/re/symbols/xobse.csv` | OBNG main commit `dccbe6833a0eab4c84fe25fac744b3454f5af9c9`（2026-12-22） | 2005 行（ヘッダ 1 + データ **2004**） | `441929d97b31d57f57a6559cca2161b300c1fa3f7e7961eef1e45afe49766999` |
| `tmp/re/cache/named_funcs.txt`（主ツリー） | `Oblivion_Android/tmp/re/cache/named_funcs.txt` | 作業ツリーは `.gitignore:81` で cache を持たないため主ツリーの同一ファイルを読取専用参照 | **21,597** 行（`00401000,FUN_00401000` 形式） | `2313708b915fcc6e33098a732f13b35501501c3235c86d1f9c4d6cee99eddf27` |

- OBNG CSV の列: `address,name,kind,confidence,conflict,source,xobse_commit`。
- 全 2004 行の `xobse_commit` は `5ad9b4a287a27801e6d01f22769e84d851509595`（xOBSE 側 commit。GitHub API で存在を確認: 2026-10-25 "update changelog"）。
- 既存メモ `tmp/re/v611_obng_crosscheck_ruling.md` は OBNG clone（commit `b9526a6`）で `xobse.csv` 2004 件を確認している。今回の main は版が進んでいる（`dccbe683`）。

## OBNG xobse.csv の内訳

| kind | 行数 | 一意アドレス数 |
|---|---:|---:|
| `rtti_type_descriptor` | 999 | 999 |
| `ni_rtti` | 404 | 404 |
| `function` | 245 | 230 |
| `hook_site` | 162 | 160 |
| `code_ref` | 88 | 88 |
| `global` | 77 | 75 |
| `vtable` | 29 | 29 |
| **合計** | **2,004** | **1,980**（延べとの差 24 = 同一アドレスの複数行 22 アドレス） |

- `confidence`: `named` 1,802 / `inferred` 202。
- `conflict=1`: 46 行（`function` 34・`hook_site` 7・`global` 5）。同一アドレスに別名が並ぶ例:
  - `0x00469690`: `kTESContainer_CtorAddr` と `TESContainer::Constructor`
  - `0x004fbe00`: `kScript_RunAddr` / `kScript_ExecuteFnAddr` / `ScriptInfo::Execute`（3 行）
  - `0x0066c580`: `EventManager::kChargenCallAddr` と `PlayerCharacter::TogglePOV`（kind はどちらも function）
- 名前の完全重複は 0（2004 行すべて別名）。

## `named_funcs.txt` との照合結果

- 一致: **219 一意アドレス**（238 行）。うち:
  - `function`: 227 行 / **212 一意アドレス**（`named` 121 + `inferred` 93、両方に重複 2）
  - `hook_site`: 10 行 / 10 アドレス
  - `code_ref`: 1 行 / 1 アドレス
- カバー率: `named_funcs.txt` 21,597 アドレスに対して **1.01%**（219/21,597）。OBNG 側一意アドレス 1,980 に対して **11.06%**。
- `named_funcs.txt` は全 21,597 行のうち **767 行が既に非 `FUN_` 名**（他ソース由来の名前）。OBNG 名との文字列完全一致は **0**。
- 既存名と衝突する一致（使用者確認が必要）:
  - `0x00588890` — OBNG `InterfaceManager::GetDepth`（function, inferred） / 既存 `thunk_FUN_00584980`
  - `0x00748100` — OBNG `kLoadFile_CallAddr`（function, named） / 既存 `thunk_FUN_00748110`
  - どちらも既存は `thunk_...` なので、同名衝突ではなく「既存 thunk 名を上書きしてよいか」の確認事項。
- OBNG `function` のうち `named_funcs.txt` に無い一意アドレス: **18**（自動追加はしない。関数先頭かフック/データ混在かの確認が要る）:

```text
0x00401AA7 kMemoryHeap_Allocate_Addr (named)   obse/obse/Hooks_Memory.cpp:30
0x00401D46 kMemoryHeap_Free_Addr (named)       obse/obse/Hooks_Memory.cpp:31
0x0042BD20 BSAEntry::Constructor (named)       obse/obse/GameData.h:117
0x004447F0 ToggleGlobalCollision (named)       obse/obse/Commands_Game.cpp:326
0x004FBB30 DisableRef (named)                  obse/obse/GameObjects.cpp:365
0x005003E0 ShowMessageBox_Callback (named)     obse/obse/GameAPI.cpp:116
0x0051757B kScriptRunner_CommandResult (named) obse/obse/Hooks_Script.cpp:43
0x00578DC0 MissingContentCallback (named)      obse/obse/Commands_Menu.cpp:27
0x00579B9B Console_Print (named)               obse/obse/GameAPI.cpp:107
0x0057C200 InterfaceManager::ToggleDebugText (inferred) obse/obse/GameAPI.cpp:1446
0x00597B10 ContainerMenuCallback (named)       obse/obse/Commands_Menu.cpp:22
0x005AE190 LoadGameCallback (named)            obse/obse/Commands_Menu.cpp:26
0x005D3390 OverwriteSaveGameCallback (named)   obse/obse/Commands_Menu.cpp:25
0x005D9730 SpellPurchaseCallback (named)       obse/obse/Commands_Menu.cpp:23
0x005E0E30 Actor::IsAlerted (inferred)         obse/obse/GameObjects.cpp:582
0x00666890 PoisonConfirmCallback (named)       obse/obse/Commands_Menu.cpp:24
0x0066B120 EventManager::s_PlayerCharacter_SetVampireHasFed_OriginalFn (named) obse/obse/EventManager.cpp:162
0x00B33800 BSExtraDataSection (named)          obse/obse/GameBSExtraData.cpp:5
```

- これ以外の kind（`rtti_type_descriptor` 999 / `ni_rtti` 404 / `vtable` 29 / `global` 77 / `hook_site` 残り / `code_ref` 残り）は `named_funcs.txt` の対象外。
  - 参考: `vtable` 29 アドレスは `tmp/re/cache/vtable_index.tsv` に 29/29 存在。`rtti_type_descriptor` 999 件中 952 件は同ファイルの vtable/col/typedesc アドレス集合に存在。`ni_rtti` 404 件は同ファイルに 0 件。

## ライセンス・出所の確認（2026-12-27 時点）

| 対象 | 確認結果 | 証拠 |
|---|---|---|
| `Naragorn/OBNG` | **GPL-3.0** | リポジトリ `LICENSE` は GNU GPL v3 本文。GitHub API の license spdx = `GPL-3.0` |
| `llde/xOBSE` | **明示ライセンスを確認できず** | GitHub API license = null。ルートに `LICENSE` / `COPYING` なし（API contents とローカル `~/xobse` で確認）。README にライセンス節なし。`~/xobse` は shallow かつ HEAD `99930e1`（`5ad9b4a2` はローカルに無い） |
| `xobse.csv` の `source` | xOBSE のファイルパス:行（例 `obse/obse/GameTiles.cpp:126`） | CSV 全 2004 行。`xobse_commit` は全行 `5ad9b4a2…` |

- 注意: 既存裁定 `v611` は「xOBSE は GPL」と記録している（`v612` は Naragorn/OBVR を GPL-3.0 と記載）。今回の直接確認では xOBSE リポジトリ自体に明示ライセンス表示を確認できなかった。**OBNG リポジトリのファイルとしての配布条件は GPL-3.0**。xOBSE 由来部分の再配布条件は人間の法務確認事項として残す。
- `xobse.csv` を我々のリポジトリへ一括コピーするかは未決。`tmp/re/cache/` は gitignore された内部キャッシュ（`v612` の既存整理と同じ扱い）。

## #28 の取込方針（候補）

| 案 | 内容 | 量 | 長所 | 短所 / 条件 |
|---|---|---:|---|---|
| **A（限定取込）** | `kind=function` かつ `named_funcs.txt` に既存のアドレスのみ、`FUN_` 名を OBNG 名へ差し替え。衝突 2 件（named 1・inferred 1）と `inferred` は別扱い | 212 一意（named 121 / inferred 93、重複 2。このうち衝突 2 件を除き、`inferred` を除いた named は **120**） | 既存の関数台帳に矛盾なく載る。`named` 120 件から開始 | GPL-3.0 の内部利用条件を人間が確認する必要。名前の正しさは未検証（read-only の参考名） |
| **B（広めに取込）** | A に加え、`hook_site` 等や `named_funcs` 未登録の `function` 18 件も別索引として持つ | 219 一意 + 未登録 18 | フック地点・別名も引ける | `named_funcs.txt` は「関数先頭」台帳なので kind 混在は別ファイルへ分離が必要。18 件は関数先頭か要確認 |
| **C（参照のみ）** | ファイルはリポジトリへ取り込まず、必要な名前だけを都度 `sources/` の OBNG 一次資料・`~/research/re-analysis-methods/` から引く | 0 | ライセンス・汚染リスク最小 | 検索性は低い。既に v611 で 353 件（全 symbols）を参照した実績あり |

- 推奨（提案）: **A を基本線。`named` 121 件のうち既存名と衝突する 1 件（`0x00748100`）を保留した 120 件から開始し、`inferred` 93 件は別扱い**。ただし実行前に「xOBSE 由来部分のライセンス」と「`tmp/re/cache` への取込可否」を人間が決める。衝突 2 件は上書きせず保留、未登録 18 件はバイト確認の別タスク。
- 取り込む場合も、値（名前）は「参考名」であり `[確定(命令)]` の根拠にはしない（xOBSE 単独では証拠にしない、`v746b` の方針）。アドレス→名前は逆アセンブル/使用箇所で裏取りする。

## 未確認

- xOBSE 本体のライセンス（明示ファイルなし。上流 OBSE のライセンス継承の有無は未確認）。
- 未登録 `function` 18 件のうち何件が真の関数先頭か（Ghidra FunctionManager に無い理由は未確認）。
- `inferred` 202 行の信頼度の根拠（OBNG の生成スクリプトは未取得）。

## 再現手順（読み取りのみ）

```sh
curl -sL https://raw.githubusercontent.com/Naragorn/OBNG/main/re/symbols/xobse.csv -o /tmp/opencode/obng_xobse.csv
sha256sum /tmp/opencode/obng_xobse.csv
# 比較は csv.DictReader で読み、address の 0x を除いて
# Oblivion_Android/tmp/re/cache/named_funcs.txt の 8 桁 hex と突き合わせる。
# OBNG main commit: GitHub API /repos/Naragorn/OBNG/commits/main
```
