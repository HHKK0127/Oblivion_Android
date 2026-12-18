id: v727
title: v727 — LoadingMenu エンジン（採番 v727 / レーン G）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0x5ad980, 0x440af0, 0x5adec0, 0x5ad780, 0x578e10, 0x58ceb0, 0x58ced0, 0x5adcf0, 0xb3b72a, 0x3ef, 0x57b97f, 0x590420
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`、確認済み）。"}
  - {target: 0x592390, status: hypothesis, text: "- 触れていない: `0x592390..0x592A60`（レーン D）、`0x575B40..0x576402`、`0x576670`、`0x57E7C0` 周辺、`0x4983AC` 周辺。chargen 側は再読していない。"}
  - {target: 0x5add2d, status: hypothesis, text: "- `0x5add2d`: `68 6c 9b a6 00` = `push 0xa69b6c` → `0x5add32`: `e8 e9 26 fe ff` = `call 0x590420`。"}
  - {target: 0xa69b6c, status: hypothesis, text: "- `0xa69b6c` の実体は `Data\\Menus\\loading_menu.xml`（`0xa69b77` は `loading_menu.xml`）。`0x590420` はメニュー XML をパス指定で読む関数。"}
  - {target: 0x3ef, status: hypothesis, text: "- `<menu name=\"LoadingMenu\">`、`<class> &LoadingMenu; </class>`、menu id は `0x3ef`（`trait_names.tsv` の `1007(0x3EF) &LoadingMenu;`）。"}
  - {target: 0x58ceb0, status: hypothesis, text: "`0x58ceb0` = `SetTileFloat(ecx=Menu, arg1=trait, arg2=float)`（内部 `0x58b220` で tile 解決 → `0x58ca00`）。"}
  - {target: 0x58ced0, status: hypothesis, text: "`0x58ced0` = `SetTileString(ecx=Menu, arg1=trait, arg2=char*)`（内部 `0x58b220` → `0x58ca50`）。"}
  - {target: 0xfb1, status: hypothesis, text: "| user3 (0xfb1) | `0x5ada89` `68 b1 0f 00 00` / `0x5ada8e` `e8 1d f4 fd ff` | `0x58ceb0` | `0x5ad980` | `[esi+0x60]`（整数 %、0..100） |"}
  - {target: 0xfb0, status: hypothesis, text: "| user2 (0xfb0) | `0x5ad906` `68 b0 0f 00 00` / `0x5ad90b` `e8 c0 f5 fd ff` | `0x58ced0` | `0x5ad780` | セクションの `DESC` 文字列 |"}
  - {target: 0xfaf, status: hypothesis, text: "| user1 (0xfaf) | `0x5ad88e` `68 af 0f 00 00` / `0x5ad893` `e8 38 f6 fd ff` | `0x58ced0` | `0x5ad780` | 背景画像パス |"}
  - {target: 0xfae, status: hypothesis, text: "| user0 (0xfae) | `0x5ad934` `68 ae 0f 00 00` / `0x5ad939` `e8 72 f5 fd ff` | `0x58ceb0` | `0x5ad780` | user0 + 1（次スライド） |"}
  - {target: 0xfae, status: hypothesis, text: "| user0 (0xfae) | `0x5ad457` `68 ae 0f 00 00` / `0x5ad45c` `e8 4f fa fd ff` | `0x58ceb0` | `0x5ad440` | `0.0`（ゲームデータ無し時のリセット） |"}
  - {target: 0xfb3, status: hypothesis, text: "| user5 (0xfb3) | `0x5ade1a` `68 b3 0f 00 00` / `0x5ade21` `e8 aa f0 fd ff` | `0x58ced0` | `0x5adcf0` | `0xa36430` = `\" \"`（空白で消す） |"}
  - {target: 0xfb2, status: hypothesis, text: "| user4 (0xfb2) | なし | — | — | XML 既定 `100` のまま |"}
  - {target: 0xfb2, status: hypothesis, text: "- 0xfb2（user4）の push は `0x5ad000..0x5ae1ff` に 0 件（exe 全体では 117 件＝他メニューの user4）。`[確定(命令)(negative)]`"}
  - {target: 0x57b950, status: hypothesis, text: "- ロード側の入口: `0x57b950(section:int, pct:float)` → `0x57b97f` `e8 3c 25 03 00` = `call 0x5adec0`（`0x5adec0` が実体）。"}
  - {target: 0x5adec2, status: hypothesis, text: "- `0x5adec2` `68 ef 03 00 00` = `push 0x3ef`（LoadingMenu 取得）。"}
  - {target: 0x5adec0, status: hypothesis, text: "- `0x5adec0` は `[esi+section*4+0x2c]` に 0..100 を格納し、4 セクションの重み付き和を計算:"}
  - {target: 0x5ae008, status: hypothesis, text: "- `0x5ae008` `fild [ecx]`、`0x5ae015` `d8 48 fc` = `fmul [eax-4]`、`0x5ae018` `fadd`。"}
  - {target: 0xb3b3dc, status: hypothesis, text: "- 重みは `0xb3b3dc..0xb3b3e8`（= `[LoadingBar] fPercentageOfBar0..3`）。"}
  - {target: 0x5ae02d, status: hypothesis, text: "- `0x5ae02d` `89 46 3c` = `mov [esi+0x3c],eax`（目標 %）。"}
  - {target: 0x5ad980, status: hypothesis, text: "- 表示の追従は `0x5ad980`:"}
  - {target: 0x5ad9b9, status: hypothesis, text: "- `0x5ad9b9` `ff 15 d0 80 a2 00` = `call DWORD PTR ds:0xa280d0`（`GetTickCount` import）。"}
  - {target: 0x5ad9cf, status: hypothesis, text: "- `0x5ad9cf` `2b 4e 68` = `sub eax,[esi+0x68]`（前回増分からの経過 ms）。"}
  - {target: 0xb14160, status: hypothesis, text: "- 経過 ms を `0xb14160` / `0xb14168` / `0xb14170` と比較し、`[esi+0x64]` を 1 ずつ増やす（上限 `[esi+0x3c]`）。"}
  - {target: 0x5ada89, status: hypothesis, text: "- `0x5ada89` で user3 に `[esi+0x60]` を書く。"}
  - {target: 0x66b7, status: hypothesis, text: "- ini キー（文字列は `0x66b7xx` 付近）: `fLoadingSlideDelay`→`0xb14158`、`iMoveBarMaxMilliseconds`→`0xb14160`、`iMoveBarChaseMilliseconds`→`0xb14168`、`iMoveBarWaitingMilliseconds`→`0xb14170`。静的初期化は `0x9c0740` / `0x9c0770` / `0x9c07a0` / `0x9c07d0`（`b9 58 41 b1 00` 等 → `jmp 0x403bc0`）。"}
  - {target: 0x5adec0, status: hypothesis, text: "- 結論: **目標値の供給元はロード処理のセクション進捗**（`0x5adec0` に渡る section 0..3 と 0..100）。**経過時間は表示の追従速度**（1% 刻み）。「経過時間だけ」でも「カウンタだけ」でもない。"}
  - {target: 0x440af0, status: hypothesis, text: "- 開閉の共通入口 `0x440af0`:"}
  - {target: 0x440af0, status: hypothesis, text: "- `0x440af0` `83 ec 10`、`0x440af3` `80 7c 24 14 00` = `cmp BYTE PTR [esp+0x14],0`（第 1 引数 = show）。"}
  - {target: 0x440b01, status: hypothesis, text: "- show≠0: `0x440b01` `68 ef 03 00 00` = `push 0x3ef` → `0x589b70` で既開判定。未開なら `0x540590` 等を経て `0x440bdb` `e8 30 82 13 00` = `call 0x578e10`（open）→ `0x440c03` `call 0x578e90`。"}
  - {target: 0x440c17, status: hypothesis, text: "- show=0: `0x440c17` `call 0x578e30`（close）。"}
  - {target: 0x578e10, status: hypothesis, text: "- `0x578e10` は未開のときだけ開く: `0x578e10` `68 ef 03 00 00` → `0x578e21` `e9 ca 4e 03 00` = `jmp 0x5adcf0`（Show）。"}
  - {target: 0x5adcf0, status: hypothesis, text: "- `0x5adcf0`（Show）: `0x5adcf1` `68 ef 03 00 00` で既存 LoadingMenu を破棄、`0x5ade63` `68 f4 03 00 00` で `0x3f4`（= `&SleepWaitMenu;`）を破棄、`0x5add2d` で `Data\\Menus\\loading_menu.xml` をロード、`0x5ade1a` で user5=`\" \"`、`0x5ade2c` でセクション設定、`0x5ade34` でスライド前進。"}
  - {target: 0x40df10, status: hypothesis, text: "- `0x40df10` `38 1d 2a b7 b3 00` = `cmp BYTE PTR ds:0xb3b72a,bl`。"}
  - {target: 0x40df23, status: hypothesis, text: "- 非 0 なら `0x40df23` `88 1d 2a b7 b3 00` でクリアし、`0x40df29` `e8 c2 2b 03 00` = `call 0x440af0(1,1,0)`。"}
  - {target: 0xb3b72a, status: hypothesis, text: "- `0xb3b72a` を 1 にするのは `0x5d69ca` `c6 05 2a b7 b3 00 01` の 1 箇所のみ。これは id `0x3f4` = `&SleepWaitMenu;` のクラス（vtable `0xa6d7c4`、`0x5d6950` が `mov eax,0x3f4; ret`）のコンストラクタ内。"}
  - {target: 0x440af0, status: hypothesis, text: "- `0x440af0` 自体は 16 箇所から呼ばれる（door 遷移・ロードゲーム等）。第 2/第 3 引数の意味は `[未確定]`。"}
  - {target: 0x5ad980, status: hypothesis, text: "- 唯一の毎フレーム更新はプログレスバー（`0x5ad980`）で、`GetTickCount`（`0xa280d0`）の差分による**タイマ駆動**。`0x462dc4` / `0x462dd5` から毎フレーム呼ばれる。"}
  - {target: 0x5ad980, status: hypothesis, text: "- スライド（背景・チップ文言）の切替も `0x5ad980` → `0x5ad780`（`0x5adaae`）で、`fLoadingSlideDelay`（`0xb14158`）の経過で進むタイマ駆動。"}
  - {target: 0x5add2d, status: hypothesis, text: "- 条件1 XML パス: PASS — `0x5add2d` `68 6c 9b a6 00`（`0xa69b6c` = `Data\\Menus\\loading_menu.xml`）→ `0x5add32` `call 0x590420`。抽出物は `tools/BSAFileExtractor/extracted/menus/loading_menu.xml`。"}
  - {target: 0x5ada89, status: hypothesis, text: "- 条件3 書込み元: PASS — user3=`0x5ada89`、user2=`0x5ad906`、user1=`0x5ad88e`、user0=`0x5ad934` と `0x5ad457`、user5=`0x5ade1a`、user4=なし。"}
  - {target: 0x5adec0, status: hypothesis, text: "- 条件4 供給元: PASS — 目標値は `0x5adec0`（`0x57b97f` から呼ばれるセクション進捗、`0x5ae02d` で `[esi+0x3c]`）、表示は `0x5ad980` の `GetTickCount` 差分で追従。"}
  - {target: 0x40df10, status: hypothesis, text: "- 条件5 開閉条件: PASS — `0x40df10` の `0xb3b72a` ゲート → `0x40df29` `call 0x440af0(1,1,0)` → `0x578e10` → `0x5adcf0`。`0xb3b72a` の設定は `0x5d69ca`（SleepWaitMenu コンストラクタ）1 箇所。"}
  - {target: 0xfb2, status: hypothesis, text: "- `push 0xfb2`（user4）の範囲走査: `0x5ad000..0x5ae1ff` に **0 件**、exe 全体で 117 件。→ LoadingMenu 側に user4 の書込み元は無い（XML 既定 100 が正）。"}
  - {target: 0xFEC, status: hypothesis, text: "- `loading_menu.xml` に `rotate` / `animation` は 0 件（`grep -rn -i`）。`trait_names.tsv` の trait 224 種にも `rotate` は無い（`animation` は `0xFEC` で NIF 用）。"}
  - {target: 0x5adec0, status: hypothesis, text: "- `0x5adec0` の呼出しは `0x57b97f` の 1 箇所のみ（`call 0x57b950` は 11 箇所だが、すべてこのラッパー経由）。→ 供給経路は単一。"}
  - {target: 0x5ad980, status: hypothesis, text: "- `0x5ad980` の `[esi+0x70]`（force フラグ）を 1 にする箇所は未確認。"}
  - {target: 0x440af0, status: hypothesis, text: "- `0x440af0` の第 2・第 3 引数の意味（`ret 0xc` の残り 2 つ）は未確認。"}
  - {target: 0x5ad780, status: hypothesis, text: "- `0x5ad780` が読むセクションリスト `[edi+0x4c]` の構築元（`0x5ad440` が `[esi+0x44]` から組むところまで）は未確認。"}
  - {target: 0x462d, status: hypothesis, text: "- `0x462dxx` の更新関数の正式名（ゲームループ内のどの段か）は未確認。"}
  - {target: 0x592390, status: hypothesis, text: "- 2026-12-08: 初版。`objdump_text.txt`（2,278,001 行）、`addr_index.tsv`、`trait_names.tsv`、`tools/BSAFileExtractor/extracted/menus/loading_menu.xml`、`tmp/re/v721_text_draw_canon.md`（参照のみ）を読んだ。grep → read のみで、禁止範囲（`0x592390..0x592A60` / `0x575B40..0x576402` / `0x576670` / `0x57E7C0` 周辺 / `0x4983AC` 周辺）には触れていない。台帳・git・precheck は未実行。"}
  - {target: 0x5add2d, status: hypothesis, text: "- 台帳追記用: `v727 LoadingMenu: XML=Data\\Menus\\loading_menu.xml (0x5add2d push 0xa69b6c→0x590420); user3 writer=0x5ada89(push 0xfb1)/0x58ceb0 in 0x5ad980; user2=0x5ad906/0x58ced0 in 0x5ad780; user4 writer なし; 供給=0x5adec0(0x57b97f)で目標[esi+0x3c]→0x5ad980がGetTickCount差分で1%追従; 開=0x40df10(0xb3b72a, set 0x5d69ca SleepWaitMenu)→0x40df29 call 0x440af0(1,1,0)→0x578e10→0x5adcf0; 回転アイコンなし。`"}
値表: claims.tsv#40069-40121, targets.tsv

# v727 — LoadingMenu エンジン（採番 v727 / レーン G）

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`、確認済み）。
- 目的: LoadingMenu の XML・tile・書込み元・進捗供給元・開閉条件・駆動方式。
- 手法: `objdump_text.txt`（2,278,001 行）と `addr_index.tsv` の `grep -n` → `read` offset/limit のみ。`objdump_text.txt` / `addr_index.tsv` / `trait_names.tsv` は読み取り専用。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。
- 触れていない: `0x592390..0x592A60`（レーン D）、`0x575B40..0x576402`、`0x576670`、`0x57E7C0` 周辺、`0x4983AC` 周辺。chargen 側は再読していない。

---

## 事実

### 1. XML パス `[確定(命令)]`

- `0x5add2d`: `68 6c 9b a6 00` = `push 0xa69b6c` → `0x5add32`: `e8 e9 26 fe ff` = `call 0x590420`。
- `0xa69b6c` の実体は `Data\Menus\loading_menu.xml`（`0xa69b77` は `loading_menu.xml`）。`0x590420` はメニュー XML をパス指定で読む関数。
- 抽出物: `tools/BSAFileExtractor/extracted/menus/loading_menu.xml`（4856 B / 186 行、CRLF）。
- `<menu name="LoadingMenu">`、`<class> &LoadingMenu; </class>`、menu id は `0x3ef`（`trait_names.tsv` の `1007(0x3EF) &LoadingMenu;`）。
- エンジンは `loading_ingame_menu.xml` / `loading_bar_ingame_menu.xml` を文字列として持たない（exe 内 0 件）。実ロードは `Data\Menus\loading_menu.xml` のみ `[確定(命令)(negative)]`。

### 2. tile 特定 `[確定(XML)]`

| 役割 | tile | XML 行 | 根拠 |
|---|---|---|---|
| プログレスバー | `load_progress_ribbon` | 129–137 | `width` = `user3` / `user4` × 180、`max 1` |
| チップ文言 | `load_text` | 90–92 | `<string> <copy src="LoadingMenu" trait="user2"/>` |
| 回転アイコン | なし（`load_symbol` は静止画） | 46–59 | `user` 参照なし、`rotate` / `animation` trait なし |

- user 定義: `user0` L11（スライド番号）、`user1` L12（背景画像）、`user2` L13（表示文字列）、`user3` L14（現在値）、`user4` L15（最大値=100）、`user5` L16（デバッグ文字列）。
- `load_symbol`（`Menus\Loading\loading_symbol.dds`）は `load_title_page` の子で、`visible` は `user0 == 0`（タイトルページ）のみ。回転・角度の trait は XML に存在しない。

### 3. 書込み元 `[確定(命令)]`

`0x58ceb0` = `SetTileFloat(ecx=Menu, arg1=trait, arg2=float)`（内部 `0x58b220` で tile 解決 → `0x58ca00`）。
`0x58ced0` = `SetTileString(ecx=Menu, arg1=trait, arg2=char*)`（内部 `0x58b220` → `0x58ca50`）。

| trait | 書込み命令（生バイト） | setter | 所属関数 | 書く値 |
|---|---|---|---|---|
| user3 (0xfb1) | `0x5ada89` `68 b1 0f 00 00` / `0x5ada8e` `e8 1d f4 fd ff` | `0x58ceb0` | `0x5ad980` | `[esi+0x60]`（整数 %、0..100） |
| user2 (0xfb0) | `0x5ad906` `68 b0 0f 00 00` / `0x5ad90b` `e8 c0 f5 fd ff` | `0x58ced0` | `0x5ad780` | セクションの `DESC` 文字列 |
| user1 (0xfaf) | `0x5ad88e` `68 af 0f 00 00` / `0x5ad893` `e8 38 f6 fd ff` | `0x58ced0` | `0x5ad780` | 背景画像パス |
| user0 (0xfae) | `0x5ad934` `68 ae 0f 00 00` / `0x5ad939` `e8 72 f5 fd ff` | `0x58ceb0` | `0x5ad780` | user0 + 1（次スライド） |
| user0 (0xfae) | `0x5ad457` `68 ae 0f 00 00` / `0x5ad45c` `e8 4f fa fd ff` | `0x58ceb0` | `0x5ad440` | `0.0`（ゲームデータ無し時のリセット） |
| user5 (0xfb3) | `0x5ade1a` `68 b3 0f 00 00` / `0x5ade21` `e8 aa f0 fd ff` | `0x58ced0` | `0x5adcf0` | `0xa36430` = `" "`（空白で消す） |
| user4 (0xfb2) | なし | — | — | XML 既定 `100` のまま |

- 0xfb2（user4）の push は `0x5ad000..0x5ae1ff` に 0 件（exe 全体では 117 件＝他メニューの user4）。`[確定(命令)(negative)]`

### 4. 進捗値の供給元 `[確定(命令)]`

- ロード側の入口: `0x57b950(section:int, pct:float)` → `0x57b97f` `e8 3c 25 03 00` = `call 0x5adec0`（`0x5adec0` が実体）。
- `0x5adec2` `68 ef 03 00 00` = `push 0x3ef`（LoadingMenu 取得）。
- `0x5adec0` は `[esi+section*4+0x2c]` に 0..100 を格納し、4 セクションの重み付き和を計算:
  - `0x5ae008` `fild [ecx]`、`0x5ae015` `d8 48 fc` = `fmul [eax-4]`、`0x5ae018` `fadd`。
  - 重みは `0xb3b3dc..0xb3b3e8`（= `[LoadingBar] fPercentageOfBar0..3`）。
  - `0x5ae02d` `89 46 3c` = `mov [esi+0x3c],eax`（目標 %）。
- 表示の追従は `0x5ad980`:
  - `0x5ad9b9` `ff 15 d0 80 a2 00` = `call DWORD PTR ds:0xa280d0`（`GetTickCount` import）。
  - `0x5ad9cf` `2b 4e 68` = `sub eax,[esi+0x68]`（前回増分からの経過 ms）。
  - 経過 ms を `0xb14160` / `0xb14168` / `0xb14170` と比較し、`[esi+0x64]` を 1 ずつ増やす（上限 `[esi+0x3c]`）。
  - `0x5ada89` で user3 に `[esi+0x60]` を書く。
- ini キー（文字列は `0x66b7xx` 付近）: `fLoadingSlideDelay`→`0xb14158`、`iMoveBarMaxMilliseconds`→`0xb14160`、`iMoveBarChaseMilliseconds`→`0xb14168`、`iMoveBarWaitingMilliseconds`→`0xb14170`。静的初期化は `0x9c0740` / `0x9c0770` / `0x9c07a0` / `0x9c07d0`（`b9 58 41 b1 00` 等 → `jmp 0x403bc0`）。
- 結論: **目標値の供給元はロード処理のセクション進捗**（`0x5adec0` に渡る section 0..3 と 0..100）。**経過時間は表示の追従速度**（1% 刻み）。「経過時間だけ」でも「カウンタだけ」でもない。

### 5. 開閉条件 `[確定(命令)]`

- 開閉の共通入口 `0x440af0`:
  - `0x440af0` `83 ec 10`、`0x440af3` `80 7c 24 14 00` = `cmp BYTE PTR [esp+0x14],0`（第 1 引数 = show）。
  - show≠0: `0x440b01` `68 ef 03 00 00` = `push 0x3ef` → `0x589b70` で既開判定。未開なら `0x540590` 等を経て `0x440bdb` `e8 30 82 13 00` = `call 0x578e10`（open）→ `0x440c03` `call 0x578e90`。
  - show=0: `0x440c17` `call 0x578e30`（close）。
- `0x578e10` は未開のときだけ開く: `0x578e10` `68 ef 03 00 00` → `0x578e21` `e9 ca 4e 03 00` = `jmp 0x5adcf0`（Show）。
- `0x5adcf0`（Show）: `0x5adcf1` `68 ef 03 00 00` で既存 LoadingMenu を破棄、`0x5ade63` `68 f4 03 00 00` で `0x3f4`（= `&SleepWaitMenu;`）を破棄、`0x5add2d` で `Data\Menus\loading_menu.xml` をロード、`0x5ade1a` で user5=`" "`、`0x5ade2c` でセクション設定、`0x5ade34` でスライド前進。
- 開くトリガの 1 箇所（メインループ）:
  - `0x40df10` `38 1d 2a b7 b3 00` = `cmp BYTE PTR ds:0xb3b72a,bl`。
  - 非 0 なら `0x40df23` `88 1d 2a b7 b3 00` でクリアし、`0x40df29` `e8 c2 2b 03 00` = `call 0x440af0(1,1,0)`。
  - `0xb3b72a` を 1 にするのは `0x5d69ca` `c6 05 2a b7 b3 00 01` の 1 箇所のみ。これは id `0x3f4` = `&SleepWaitMenu;` のクラス（vtable `0xa6d7c4`、`0x5d6950` が `mov eax,0x3f4; ret`）のコンストラクタ内。
  - よって確認できたロード種別の 1 例は **睡眠／待機（SleepWaitMenu 確定）で LoadingMenu が開く**。
- `0x440af0` 自体は 16 箇所から呼ばれる（door 遷移・ロードゲーム等）。第 2/第 3 引数の意味は `[未確定]`。

### 6. 回転アイコンの駆動方式 `[確定(命令)(negative)]`

- LoadingMenu に回転アイコンは無い。`load_symbol` は静止画で、エンジンからの書込みも `user0..3` / `user5` の 5 種のみ。角度更新は存在しない。
- 唯一の毎フレーム更新はプログレスバー（`0x5ad980`）で、`GetTickCount`（`0xa280d0`）の差分による**タイマ駆動**。`0x462dc4` / `0x462dd5` から毎フレーム呼ばれる。
- スライド（背景・チップ文言）の切替も `0x5ad980` → `0x5ad780`（`0x5adaae`）で、`fLoadingSlideDelay`（`0xb14158`）の経過で進むタイマ駆動。

---

## 判定

- 条件1 XML パス: PASS — `0x5add2d` `68 6c 9b a6 00`（`0xa69b6c` = `Data\Menus\loading_menu.xml`）→ `0x5add32` `call 0x590420`。抽出物は `tools/BSAFileExtractor/extracted/menus/loading_menu.xml`。
- 条件2 tile: PASS — プログレスバー `load_progress_ribbon`（L129–137、`user3`/`user4`）、チップ文言 `load_text`（L90–92、`user2`）、回転アイコンは無し（`load_symbol` L46–59 は静止画）。
- 条件3 書込み元: PASS — user3=`0x5ada89`、user2=`0x5ad906`、user1=`0x5ad88e`、user0=`0x5ad934` と `0x5ad457`、user5=`0x5ade1a`、user4=なし。
- 条件4 供給元: PASS — 目標値は `0x5adec0`（`0x57b97f` から呼ばれるセクション進捗、`0x5ae02d` で `[esi+0x3c]`）、表示は `0x5ad980` の `GetTickCount` 差分で追従。
- 条件5 開閉条件: PASS — `0x40df10` の `0xb3b72a` ゲート → `0x40df29` `call 0x440af0(1,1,0)` → `0x578e10` → `0x5adcf0`。`0xb3b72a` の設定は `0x5d69ca`（SleepWaitMenu コンストラクタ）1 箇所。
- 条件6 駆動方式: PASS（negative 込み） — 回転アイコン無し。毎フレーム更新はプログレスバーのみで、`GetTickCount` 差分のタイマ駆動。

---

## 陰性対照

- `push 0xfb2`（user4）の範囲走査: `0x5ad000..0x5ae1ff` に **0 件**、exe 全体で 117 件。→ LoadingMenu 側に user4 の書込み元は無い（XML 既定 100 が正）。
- `loading_menu.xml` に `rotate` / `animation` は 0 件（`grep -rn -i`）。`trait_names.tsv` の trait 224 種にも `rotate` は無い（`animation` は `0xFEC` で NIF 用）。
- exe に `load_progress` / `load_symbol` / `load_text` の文字列は 0 件（python 全走査）。→ tile は名前ではなく trait id で書かれる（名前逆引きは不可）。
- `0x5adec0` の呼出しは `0x57b97f` の 1 箇所のみ（`call 0x57b950` は 11 箇所だが、すべてこのラッパー経由）。→ 供給経路は単一。

---

## 未確定

- `0x5ad980` の `[esi+0x70]`（force フラグ）を 1 にする箇所は未確認。
- `0x440af0` の第 2・第 3 引数の意味（`ret 0xc` の残り 2 つ）は未確認。
- `0x5ad780` が読むセクションリスト `[edi+0x4c]` の構築元（`0x5ad440` が `[esi+0x44]` から組むところまで）は未確認。
- チップ文言の元データ形式（`Textures\Menus\Loading\` の loadscreen データ）は未確認。
- `0x462dxx` の更新関数の正式名（ゲームループ内のどの段か）は未確認。

---

## 来歴

- 2026-12-08: 初版。`objdump_text.txt`（2,278,001 行）、`addr_index.tsv`、`trait_names.tsv`、`tools/BSAFileExtractor/extracted/menus/loading_menu.xml`、`tmp/re/v721_text_draw_canon.md`（参照のみ）を読んだ。grep → read のみで、禁止範囲（`0x592390..0x592A60` / `0x575B40..0x576402` / `0x576670` / `0x57E7C0` 周辺 / `0x4983AC` 周辺）には触れていない。台帳・git・precheck は未実行。

- 台帳追記用: `v727 LoadingMenu: XML=Data\Menus\loading_menu.xml (0x5add2d push 0xa69b6c→0x590420); user3 writer=0x5ada89(push 0xfb1)/0x58ceb0 in 0x5ad980; user2=0x5ad906/0x58ced0 in 0x5ad780; user4 writer なし; 供給=0x5adec0(0x57b97f)で目標[esi+0x3c]→0x5ad980がGetTickCount差分で1%追従; 開=0x40df10(0xb3b72a, set 0x5d69ca SleepWaitMenu)→0x40df29 call 0x440af0(1,1,0)→0x578e10→0x5adcf0; 回転アイコンなし。`
