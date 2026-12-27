# #28 実施記録: OBNG `xobse.csv` の関数名を `named_funcs.txt` へ取込（2026-12-27）

- 決定: 2026-12-27 のユーザー指示「取り込むべきですよね」を受け、`#358` の比較結果に基づき **関数名の安全な部分集合だけ**を内部キャッシュへ取り込んだ。**追跡ファイル（git 管理下）は変更していない。**
- 入力:
  - OBNG `re/symbols/xobse.csv`（main `dccbe683`、2,004 行、sha256 `441929d9…`）
  - `Oblivion_Android/tmp/re/cache/named_funcs.txt`（21,597 行、旧 sha256 `2313708b915fcc6e33098a732f13b35501501c3235c86d1f9c4d6cee99eddf27`）
  - バックアップ: `/tmp/opencode/named_funcs.txt.bak-20261227`（旧ファイルとバイト一致）
- 出力:
  - `Oblivion_Android/tmp/re/cache/named_funcs.txt`（新 sha256 `59159469997d9aa3cba42cba392c224d46f338baae08c3570d14f175b6d655a4`、**21,597 行のまま、111 行だけ変更**）
  - `Oblivion_Android/tmp/re/cache/obng_xobse_functions.tsv`（kind=function 全 245 行。列: `address,name,confidence,conflict,source,xobse_commit,action`）

## 取込ポリシー

取り込んだのは次を **すべて** 満たすアドレスだけ:

1. `kind=function` かつ `named_funcs.txt` に同じアドレスが存在する
2. `named_funcs.txt` の既存名が `FUN_...`（既存の実名・thunk 名を上書きしない）
3. そのアドレスに `confidence=named` の名前が **ちょうど 1 つ**
4. 名前が `,` / 改行を含まない

## 件数（`#358` の一致 212 一意アドレスの内訳）

```text
取込（imported）                 111
保留: 複数の named 別名あり       9
保留: 既存が非 FUN_ 名と衝突       2  (0x00588890, 0x00748100)
保留: inferred のみ               90
保留: named_funcs に未登録         18
--------------------------------------
一致した function 一意アドレス    212
```

- 複数 named 別名で保留した 9 アドレス: `0x0042c910`（`Archive::CheckDelete` / `Archive::DecRef`）、`0x00469690`、`0x0046a010`、`0x0046cde0`、`0x004ca9c0`、`0x004debf0`、`0x004fbe00`（3 名）、`0x006ae0a0`、`0x006ff9c0`
- 取込例: `0x00401F00` → `FormHeap_Allocate`、`0x00401F20` → `FormHeap_Free`、`0x00402F50` → `OSInputGlobals::GetJoystickAxisMovement`
- 未登録 18 件は `#358` の一覧どおり据え置き（関数先頭かを実命令で確認してから）。

## 検証

- `named_funcs.txt` の行数: 取込前後とも **21,597**
- 変更行: **111**（すべて `FUN_...` → 一意な OBNG 名。他の行はバイト同一）
- 取込後の読み戻しで 111 アドレスすべてが意図した名前に一致
- `obng_xobse_functions.tsv` は 245 データ行 + ヘッダ。action は `imported` / `hold_alias` / `hold_existing_name` / `hold_multi_named` / `hold_inferred` / `hold_unmatched`
- `tmp/re/cache/` は gitignore 済み。`git status` 上、追跡ファイルへの変更なし。

## ライセンス・注意

- OBNG リポジトリは GPL-3.0、`llde/xOBSE` は明示ライセンスを確認できていない（`#28` / `#358`）。今回の取込は **gitignore された内部キャッシュへの事実（アドレス→名前）参照**であり、追跡リポジトリへ CSV をコピーしていない。
- 名前は「参考名」であり `[確定(命令)]` の根拠にはしない（`v746b` の方針）。必要なら実命令・使用箇所で裏取りする。
- 残る判断: 複数別名 9 件の正典名、inferred 90 件の扱い、既存衝突 2 件の上書き可否、未登録 18 件の関数先頭確認。
