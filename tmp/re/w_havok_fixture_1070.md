# w_havok_fixture_1070 — SI BSA の Havok 検体抽出（レーン W）

- 取得日時: 2026-12-10 20:37 JST（`date '+%Y-%m-%d %H:%M %Z'`）。
- 入力（読取専用原本）:
  - `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Data\DLCShiveringIsles - Meshes.bsa` = 122,339,871 B
  - `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Data\Oblivion - Meshes.bsa`（base・走査のみ。既存展開 `tools/BSAFileExtractor/extracted/meshes/` を使用）
- D: は WSL から未マウント（`ls /mnt/d` → `No such device`）。読取は Windows `powershell.exe` の `Copy-Item` で `%TEMP%` へ写し、WSL 側 `/mnt/c/.../Temp` から解析。**原本は書換なし**。
- 来歴の裏取り: `%TEMP%\si_havok\SI-Meshes.bsa`（D: 写し）の sha256 = `dfbab7476b280ea96da2b76e5b97e7b3ead996856279fb60aba648ae32f925f0`。**独立ツリー** `C:\Program Files (x86)\Steam\steamapps\common\Oblivion\Data\DLCShiveringIsles - Meshes.bsa` も同 sha256 で一致（同一市販ファイル）。base 側も `C:\...\Steam\...\Oblivion - Meshes.bsa` = `d05bb62f933856105536beb06c26bcdf5fa37f685152a39ece587e7f26b4e99b`（640.3 MB）。
- 採番: 台帳の最終番号 = `990`（`tmp/re/y_apply_name_990.md`）＋80 = **1070**。本ファイル `tmp/re/w_havok_fixture_1070.md`。

## 事実

### 1. 抽出器（CLI）は SI BSA で壊れている（停止条件に該当・回避抽出）
- コマンド: `cd tools/BSAFileExtractor && python.exe BSAFileExtractor.py "SI-Meshes.bsa" -i ".../si_havok" -o ".../si_havok/ex3" -v "ruinshallwbridgeextension.nif"`
- 出力（原文）: `Program error : Error -3 while decompressing data: incorrect header check`
- 原因（実測）: `BSAArchive.iter_files`（`bethesda_structs/archive/bsa.py:240-258`）が `file_struct` を**ループ間で保持**し、`size==0` でも compression bit が立っていないレコードでも直前の compressed 構造を引きずる。SI BSA は **3017 レコード中 3 件が非圧縮**（`meshes\clothes\sezealot\upperbody.obj` / `hand.obj` / `arms.obj`）で、これらが圧縮レコード（idx 2695 まで）の直後に来るため zlib が生 OBJ バイトを読んで落ちる。
  - 実測: `tryextract.py` = `can_handle True` → 2694 件 yield → `FAIL at 2695 Error -3 ...`。同ライブラリで**レコードごとに struct を選び直す**と 3017 件すべて成功（`findfail.py`: `total 3017 bad 0`）。
- 回避抽出（**tools/ は非改変**）: `BSAArchive.parse_file` の `compressed_file_struct` / 生スライスを**レコード単位で選択**して NIF 1438 件を `%TEMP%\si_havok\nifs\` へ展開（`si_extract.py`: `nif_total 1438 wrote 1438`）。本レーンはこの回避物を検体の実体とする（原本バイトは BSA のまま）。
- 参考（対照）: 同じ CLI は `python.exe BSAFileExtractor.py "Oblivion - Misc.bsa" -o ".../misc_ex"` で `115` ファイルを正常展開（`Archive has been successfully extracted`）。→ 抽出器は一般に動く。SI BSA の非圧縮混在が引き金。

### 2. 走査件数と版内訳（`scripts/nif_coverage.py` の `block_types` を import・非改変）
- `SI - Meshes.bsa` 展開 NIF: **1438 件 / エラー 0**。版内訳は単一:
  | 版 | ファイル数 |
  |---|---:|
  | `0x14000005`（20.0.0.5） | 1438 |
- `Oblivion - Meshes.bsa`（既存展開 8032 件・エラー 0）:
  | 版 | ファイル数 |
  |---|---:|
  | `0x14000004`（20.0.0.4） | 7282 |
  | `0xA020000`（10.2.0.0） | 490 |
  | `0x14000005`（20.0.0.5） | 100 |
  | `0xA01006A`（10.1.0.106） | 82 |
  | `0xA000100`（10.0.1.0） | 41 |
  | `0xA000102`（10.0.1.2） | 23 |
  | `0xA010065`（10.1.0.101） | 8 |
  | `0x4000002` / `0x4020100` / `0x303000d` | 4 / 1 / 1 |
- **合計走査 = 8032 + 1438 = 9470 件**。
- **10.1.0.x の総数 = 82（`0xA01006A`）+ 8（`0xA010065`）= 90、うち SI は 0 件**。

### 3. SI の Havok ブロック型（22 種・ファイル数）
- 実ファイルを持つ型（SI 1438 件中）:
  | 型 | ファイル数 |
  |---|---:|
  | `bhkCollisionObject` | 1081 |
  | `bhkMoppBvTreeShape` | 762 |
  | `bhkPackedNiTriStripsShape` | 762 |
  | `hkPackedNiTriStripsData` | 762 |
  | `bhkRigidBody` | 683 |
  | `bhkRigidBodyT` | 414 |
  | `bhkConvexVerticesShape` | 231 |
  | `bhkBoxShape` | 78 |
  | `bhkCapsuleShape` | 39 |
  | `bhkLimitedHingeConstraint` | 39 |
  | `bhkListShape` | 28 |
  | `bhkNiTriStripsShape` | 26 |
  | `bhkBlendCollisionObject` / `bhkBlendController` / `bhkRagdollConstraint` / `bhkSphereShape` | 各 14 |
  | `bhkSPCollisionObject` / `bhkSimpleShapePhantom` | 各 13 |
  | `bhkConvexTransformShape` | 8 |
  | `bhkPrismaticConstraint` | 8 |
  | `bhkMalleableConstraint` | 7 |
- **`bhkTransformShape` は SI に 1 件も無い（0 / 1438）**。近似の `bhkConvexTransformShape` は 8 件（別ブロック）。
- 型表の実バイト（`ruinsroomfloora01.nif`、`numBlockTypes` u16@`0x74` = 14、型名は SizedString）:
  ```
  009a  74 72 61 44 61 74 61 17 00 00 00 68 6b 50 61 63  traData....hkPac
  00aa  6b 65 64 4e 69 54 72 69 53 74 72 69 70 73 44 61  kedNiTriStripsDa
  00ba  74 61 19 00 00 00 62 68 6b 50 61 63 6b 65 64 4e  ta....bhkPackedN
  00ca  69 54 72 69 53 74 72 69 70 73 53 68 61 70 65 12  iTriStripsShape.
  00da  00 00 00 62 68 6b 4d 6f 70 70 42 76 54 72 65 65  ...bhkMoppBvTree
  ```
  - `hkPackedNiTriStripsData` 実体オフセット `0xA5`（len `0x17`=23 @`0xA1`）、`bhkPackedNiTriStripsShape` `0xC0`（len `0x19`=25 @`0xBC`）。

### 4. 配置した検体（実ファイル・すべて SI BSA 由来）
| 配置先 | 元パス（SI BSA 内） | B | sha256 |
|---|---|---:|---|
| `docs/evidence/havok/ruinsroomfloora01.nif` | `meshes\dungeons\ruininteriors\rooms\ruinsroomfloora01.nif` | 1926 | `c2c4b92d123a603b0798b061fd8199b7eebd25109230676b1203b0d25bf34731` |
| `docs/evidence/havok/ruinshallnxfloora01.nif` | `meshes\dungeons\ruininteriors\hallsnarrow\ruinshallnxfloora01.nif` | 1773 | `42ab05b4bd4e918ad7e62f6f053ffbaf4847e1cd88df50ec44ec8b062f0b2c3c` |
| `docs/evidence/havok/waraxe.nif` | `meshes\weapons\darkseducer\waraxe.nif` | 45230 | `82099dfd4e4aa3f893eb603efcf451f81cf978bea4295d2239364ae696bb1afd` |
- `ruinsroomfloora01.nif`: `hkPackedNiTriStripsData` + `bhkPackedNiTriStripsShape` + `bhkMoppBvTreeShape` + `bhkRigidBodyT` + `bhkCollisionObject`。**`#236` Phase 3 が「walker が ruinsonroomfloora01 で実測した 96B / 70B」と名指した当該ファイル**（fixture 不在だった）。
- `ruinshallnxfloora01.nif`: 同型で rigid body が `bhkRigidBody`（T 無し）＝ 署名差の幅。
- `waraxe.nif`: `bhkConvexTransformShape` + `bhkListShape` + `bhkBoxShape` + `bhkCapsuleShape`（transform 族の実検体。`bhkTransformShape` の代替ではなく別型）。
- 元 BSA 写しの sha256: `dfbab7476b280ea96da2b76e5b97e7b3ead996856279fb60aba648ae32f925f0`（`SI-Meshes.bsa`）。

## 判定

- 条件1「SI BSA に NIF ヘッダ版 `10.1.0.x` かつ `bhkTransformShape` を持つ検体」: **0 件（陰性）**。SI 全 1438 件が `0x14000005`（20.0.0.5）で、`10.1.0.x` は 0、`bhkTransformShape` も 0（根拠 §2・§3）。
- 条件2「`bhkPackedNiTriStripsShape` / `hkPackedNiTriStripsData` を持つ検体の登録」（タスク3）: **PASS**。SI に各 762 件。実ファイル 3 本を `docs/evidence/havok/` へ配置（§4、`block_types` で型を再確認済）。
- 条件3「抽出は実ファイル、0 件主張に走査総数」: **PASS**。総走査 9470 件・エラー 0（§2）。
- 条件4（追加）「base `Oblivion - Meshes.bsa` の `10.1.0.x` 90 件に `bhkTransformShape`」: **0 件（陰性）**。→ `docs/agent/longrun_state.md` の `#236` 未確認「`10.1.0.x` の bhkTransformShape 実ファイル（fixture 0 本）＝合成テストのみ」は**全コーパスで真に 0** と確認（サンプリング欠落ではない）。
- 抽出器: SI BSA で**壊れている**（停止条件に該当）。回避抽出のうえ、バグ修正を要起票（§次）。

## 陰性対照

- 陽性対照（スキャナが型を見る）: `block_types("clutter/farm/handscythe01.nif")` → `bhkTransformShape=True`、havok=`['bhkBoxShape','bhkConvexSweepShape','bhkTransformShape','bhkListShape','bhkRigidBodyT','bhkCollisionObject']`。→ 「SI に型が無い」はスキャナの取りこぼしではない。
- 陽性対照2（SI 検体でも型を検出）: `block_types("docs/evidence/havok/ruinsroomfloora01.nif")` → `bhkPackedNiTriStripsShape=True` / `hkPackedNiTriStripsData=True`。
- 壊した入力1（切り詰め 120B）: `block_types` → `EOFError truncated`。
- 壊した入力2（`numBlockTypes` を `0x7FFF` に改ざん）: `block_types` → `ValueError implausible block type count`。
  → 測れない計測器ではない（壊れた入力で落ちる）。
- 抽出器の対照: 同 CLI が `Oblivion - Misc.bsa` を 115 ファイル正常展開。→ 全 BSA 共通の破損ではなく SI の非圧縮混在が引き金。

## 未確認

- `bhkPackedNiTriStripsShape` ブロックの**生バイト範囲（開始/終了オフセット）は未取得**。Oblivion NiHeader にブロックサイズ表が無く、当該型はリーダーが意図的に非解釈（`#236` Phase 3）のため、前段ブロックを歩かないと境界が出ない。→ HavokMaterial 前後の hex 提示（タスク2）は `bhkTransformShape` 不在のため対象外、packed 側も未実施。
- `10.2.0.0` の実検体: base に 3 本実在（`arswingblade01.nif` / `artraplongspikes01.nif` / `trigzone02.nif`、`bhkTransformShape` 含む）。`0x0A000200`（10.0.2.0）は 9470 NIF 中 0 件（実在 0）。旧 `docs/agent/longrun_state.md` の「10.0.2.0 … fixture 0 本」は、実測により解消（3 本は 10.2.0.0、10.0.2.0 は 0 件）。
- 方針の矛盾（人間裁定待ち）: `.gitignore:22` の `*.nif` により `docs/evidence/havok/*.nif` は既定で無視される（例外は `docs/evidence/fixtures/**` のみ）。本 commit は `git add -f` で強制追跡した（`.gitignore` は**非改変**）。持続化するなら `!docs/evidence/havok/**/*.nif` の追加が必要だが、これは config 変更のため人間判断。
- AGENTS.md「`docs/evidence/fixtures/` 以外にバイナリ（BSA/ESM/DDS/NIF）を置かない」と、本タスクの配置先指示（`docs/evidence/havok/`）が食い違う。本レーンはタスク指示を採用（両論併記・未裁定）。
- `git fetch` は WSL で失敗（`cannot exec 'C:/WINDOWS/System32/OpenSSH/ssh.exe'`）。commit 時点は `HEAD==origin==61c46918`（ローカル ref の比較のみ）。

## 次

- `tools/BSAFileExtractor/bethesda_structs/.../bsa.py` の `iter_files` sticky `file_struct` を起票して修正（非圧縮混在 BSA で抽出不能）。修正条件: SI BSA 3017 件すべて抽出成功。
- `#253`（HavokMaterial fixture）/`#254`（`bhkPackedNiTriStrips` 保留）/`#236` Phase 3 は `docs/evidence/havok/{ruinsroomfloora01,ruinshallnxfloora01}.nif` を実検体として参照可（`blocked_on_fixture` の解除材料）。
- `10.1.0.x` の `bhkTransformShape` は 9470 件走査で真に 0。合成テストのみで進める結論を確定してよい（`#236` 未確認欄の更新は人間裁定）。
