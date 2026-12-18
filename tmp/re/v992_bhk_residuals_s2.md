id: v992
title: 判定 / 陰性対照 / 未確認 / 来歴
claim: 判定 / 陰性対照 / 未確認 / 来歴
status: hypothesis
kind: 裁定
targets: 0xe96070, 0x401000, 970a6238
evidence: 部分確定, 未確定, v954_claim_audit.tsv
parent: v779
split: none
created: 2026-12-18
claims:
  - {target: 0xe96070, status: hypothesis, text: "- **exe 文字列計器が生きた計器であること** `[確定(アドレス)]`: 同 `FindAll`/`findstr` で、存在する語 `NiNode` = FOUND、`bhkNiTriStripsShape` @VA `0xe96070` = FOUND。FO3+/Skyrim 専用 `bhkCompressedMeshShape` = ABSENT。捏造語 `bhkXXXNoSuchTypeZXQZ` = **0 件**（誤ヒットしない）。→ Oblivion 型 FOUND / FO3+ 型 ABSENT / 捏造語 0 の 3 値が揃うので、`bhkPackedNiTriStripsShape` FOUND は「常に FOUND を返す計器の陽性」ではない。"}
  - {target: 0x401000, status: hypothesis, text: "- exe: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（7,898,624 B）。`/mnt/d` の 9p が不安定なため exe 走査は Windows `powershell.exe`（`[System.IO.File]::ReadAllBytes` / `findstr`）。`objdump_text.txt`＝`.text` 逆アセンブル、`addr_index.tsv`＝`0x401000..0xa27c38` のアドレス索引。"}
  - {target: 970a6238, status: hypothesis, text: "- nifxml: `niftools/nifxml` @`970a6238`（`/tmp/opencode/nifxml/nif.xml`、md5 `47a04c9699d6003961b1703c32907329`）。参照: `verexpr` 5、`condexpr` 35、`#BSSTREAMHEADER#` 38、`verset` 41、`#BETHESDA#` 43、`bhkPackedNiTriStripsShape` 3193-3205、`hkPackedNiTriStripsData` 3958-3971。"}

## 判定

- **点1 = 要検体** `[確定(アドレス)]`。理由: nif.xml の版条件（`#BETHESDA#`, `nif.xml:43`）はコーパス版（`V10_0_1_2`〜`V20_0_0_5_OBL`）を**被覆**し、型を版で排除しない。加えて Oblivion.exe は実クラスを実装する（§2）。よって「この版/範囲では発生し得ない」条件は成立せず、0 件は**検体側の欠落**に帰せられる。`bhkPackedNiTriStripsShape` の `Num Sub Shapes`/`Sub Shapes` が `until="20.0.0.5"`（＝Oblivion Shivering Isles 版まで有効）であることも版域被覆と整合する。`app/` の walk は既に本 2 型のアームを持つ（v771 §4.1）ため実装要ではなく検体待ち。
- **点2 = 要検体** `[確定(アドレス)]`。必要検体は BSVER ≥ 83（2010、NIF 20.2.0.7／Skyrim 圏）または BSVER == 130（2014、FO4）。コーパス最大 BSVER = 11、該当 **0 件**（41 件中・8032 中とも 0）。したがって 212 B は nif.xml 算出のみ `[部分確定]`、バイト検証は検体待ちで閉じる。
- **点3 = 対象外** `[確定(アドレス)]`。`#BETHESDA#` は **verset**（`nif.xml:41/43`）で、condexpr（`#BSSTREAMHEADER#`, `nif.xml:38`）とは別トークン種。**「ヘッダ文字列の有無で分岐」は不要**（verset はバイトを持たず、フィールドの挿入/省略も起こさない）。パーサは型名表で型を選び `since`/`until`/`vercond` でフィールドを決めるため（nif-core に verset 依存 0）、`V10_0_1_0` が `#BETHESDA#` に無いことは実装差分を生まない。10.0.1.0 の 41 件は legacy 分岐で walk 済み（= 間接証拠）。→ 実装要ではない。**したがって 3 点は「点1・点2 = 要検体 / 点3 = 対象外」に振り分ける。**

## 陰性対照

- **exe 文字列計器が生きた計器であること** `[確定(アドレス)]`: 同 `FindAll`/`findstr` で、存在する語 `NiNode` = FOUND、`bhkNiTriStripsShape` @VA `0xe96070` = FOUND。FO3+/Skyrim 専用 `bhkCompressedMeshShape` = ABSENT。捏造語 `bhkXXXNoSuchTypeZXQZ` = **0 件**（誤ヒットしない）。→ Oblivion 型 FOUND / FO3+ 型 ABSENT / 捏造語 0 の 3 値が揃うので、`bhkPackedNiTriStripsShape` FOUND は「常に FOUND を返す計器の陽性」ではない。
- **コーパス計器** `[確定(アドレス)]`: `bhkNiTriStripsShape` = 4466（値が出る）に対し `bhkPackedNiTriStripsShape` = 0・`hkPackedNiTriStripsData` = 0。型名表 scan（`v779_scan.py`）と生バイト grep の 2 手法が同一値。→ 0 は「死んだ計器の 0」ではない。
- **点2 計器** `[確定(アドレス)]`: bsver ヒストグラムが `11:7411` を出せる（値域に値がある）一方 `>= 83` は 0。値域外の 0 ではなく、実測の 0。
- **点3 分岐の要否** `[確定(アドレス)]`: 同型の condexpr `#BSSTREAMHEADER#` は分岐を要した（v776: `skip_bs=False` で 41/8032 のみ解析、`skip_bs=True` で 8026/8032）。verset `#BETHESDA#` にはこの種の切替が存在しない（byte なし・挿入省略なし）ため、分岐要否が `#BSSTREAMHEADER#` と**異なる**ことを裏取りする。

## 未確認

- `[未確定]` Oblivion の他 BSA/DLC（Shivering Isles 等）は本抽出範囲に含まれない。Oblivion の**出荷メッシュが実際に** `bhkPackedNiTriStripsShape` を使うかは本範囲（`Oblivion - Meshes.bsa` 相当、8032 中 0）では観測されない。exe が実クラスを持つ（§2）ため「型が版で排除される」条件は満たさず、要検体に寄せた。
- `[部分確定]` 点1 の実装側: `walk.rs` の `bhkPackedNiTriStripsShape` は `hkSubPartData` を常に 12 B で読む（v771 §4.4）。`hkSubPartData` は 10.0.1.2 以下で 16 B のため、当該版検体が来れば 4 B ずれる可能性（検体 0 件で顕在化せず）。
- `[部分確定]` 点2 の 212 B は nif.xml 算出のみ（BSVER ≥ 83 検体 0 件、バイト検証不能）。
- `[未確定]` 点3 はゲーム側の型選択を直接実測していない（10.0.1.0 の 41 件が walk 成功という間接証拠まで）。verset の `V10_0_1_0` 欠落がゲームに与える影響は本範囲では 0。

## 来歴

- 解析日: 2026-12-09。lane N 相当（v771 残差 3 点の振り分け）。v750/v765/v771 は再走せず引用のみ。`app/` 編集なし。
- exe: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（7,898,624 B）。`/mnt/d` の 9p が不安定なため exe 走査は Windows `powershell.exe`（`[System.IO.File]::ReadAllBytes` / `findstr`）。`objdump_text.txt`＝`.text` 逆アセンブル、`addr_index.tsv`＝`0x401000..0xa27c38` のアドレス索引。
- nifxml: `niftools/nifxml` @`970a6238`（`/tmp/opencode/nifxml/nif.xml`、md5 `47a04c9699d6003961b1703c32907329`）。参照: `verexpr` 5、`condexpr` 35、`#BSSTREAMHEADER#` 38、`verset` 41、`#BETHESDA#` 43、`bhkPackedNiTriStripsShape` 3193-3205、`hkPackedNiTriStripsData` 3958-3971。
- 検体: `tools/BSAFileExtractor/extracted/meshes/` の NIF 8032 件。
- 手法と成果物（リポジトリ外）: 型名表縦断 `/tmp/opencode/v779_scan.py` ＋ `/tmp/opencode/v779_scan.txt`、生バイト grep（`grep -rl`）、walk は `nif-core` 直結プローブ `/tmp/opencode/v776_walkprobe`（本タスクで再走: `total=8032 / walked=8032 / walk_fail=0 / header_fail=0`）、exe 走査は powershell の `FindAll`/`findstr`。リポジトリに追加したのは本ファイルのみ。commit なし（メインが代行）。
