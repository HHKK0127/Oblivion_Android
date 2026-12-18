id: v947
title: v947 — BSA アーカイブ探索の sticky キャッシュと重複キー解決順（#298 / Oblivion.exe 命令）
claim: #298 の結論: **原作にも sticky がある（0xB338E4）**。app の asset_manager / archive_list の回転実装は原作の規則と整合するため、追加修正は不要（コード変更なし）。
status: confirmed
kind: 確定
targets: 0xB338E4, 0x67b1e0, 0xB338E0, 0x42e800, 0x42e8e0, 0x42ea60, 0x174, 0x42de, 0x42ea4d, 0x42be27, 0x42be58, 0x42e9d4
evidence: 確定(命令)
created: 2026-12-17
split: none
claims:
  - {target: 0xB338E4, status: hypothesis, text: "### 1. sticky グローバル `0xB338E4` と一覧 `0xB338E0` [確定(命令)]"}
  - {target: 0xB338E0, status: hypothesis, text: "- アーカイブ一覧は `0xB338E0` が指す 8 バイトのリスト先頭（+0=最初の BSArchive*、+4=以降の 8 バイトノード `{BSArchive*, next*}` 先頭）。挿入関数 `0x67b1e0` はリストの**末尾**へ追加する（ノードを `[esi+4]` に繋ぐ。`0x67b1e0` の `0x67b1f5..0x67b22b`）。BSArchive 生成は `0x42ee80`、一覧への追加は `0x42f5c2` の `call 0x67b1e0`。"}
  - {target: 0xB338E4, status: hypothesis, text: "- `0xB338E4` は「最後にファイル取得に成功した BSArchive*」を保持する sticky ポインタ。0 は未設定。"}
  - {target: 0x42e8e0, status: hypothesis, text: "- 検索関数 `0x42e8e0`（ファイル読込系。引数: パス、出力、ファイル種別マスク u16）:"}
  - {target: 0x42e96b, status: hypothesis, text: "- `0x42e96b: mov ebx, DWORD PTR ds:0xb338e4` — sticky を読む。0 でなければ `0x42e980: test WORD PTR [ebx+0x174], ax`（アーカイブのファイル種別マスク）を確認して **sticky を最初に**試す（`0x42e989..0x42e9cd` の `0x42ce40`→`0x42d000`→`0x42e070`）。"}
  - {target: 0x42e9d4, status: hypothesis, text: "- sticky が無い/種別不一致/ミスなら `0x42e9d4: mov ebx, DWORD PTR ds:0xb338e0` から一覧を先頭（挿入順）へ辿る。ループ内 `0x42e9e6: cmp esi, [esp+0x14]` で既に試した sticky をスキップ。"}
  - {target: 0x42ea4d, status: hypothesis, text: "- フォールバック先でヒットすると `0x42ea4d: mov DWORD PTR ds:0xb338e4, esi` で **sticky をヒットしたアーカイブへ更新**して返る（`0x42ea53: call 0x42e070`）。ミスを続けた場合は `0x42ea33: xor eax,eax` で sticky を変えない。"}
  - {target: 0x42e9cd, status: hypothesis, text: "- sticky でヒットした場合は `0x42e9cd` から直接 return し、sticky は同じアーカイブのまま。"}
  - {target: 0x42ea60, status: hypothesis, text: "- 並列の検索関数 `0x42ea60` も同じ規則: `0x42eaeb: mov esi, ds:0xb338e4` で sticky を先に試し、フォールバックは `0x42eb29: mov ebx, ds:0xb338e0` から先頭走査、成功時に `0x42eb8f: mov ds:0xb338e4, esi` で更新。"}
  - {target: 0x42de, status: hypothesis, text: "- `0x42de??` 系（別の読込経路）も `0x42de89` で sticky を読み、一覧先頭走査のヒット時に `0x42df29: mov ds:0xb338e4, edi` で更新する。"}
  - {target: 0x42e800, status: hypothesis, text: "- **非 sticky の経路**: `0x42e800` は `0xB338E4` を一切参照せず、`0x42e85f: mov edi, ds:0xb338e0` から毎回一覧先頭を走査して最初のヒットを返す。呼び出し元は `0x801a66` と `0x802254` の 2 箇所のみ（0x42e8e0 系の 4 箇所・0x42ea60 系の 2 箇所とは別系統）。したがって全検索が sticky とは限らないが、**sticky は存在し、主要なファイル読込経路 0x42e8e0 / 0x42ea60 / 0x42de系 が使用する**。"}
  - {target: 0x42be10, status: hypothesis, text: "- **リセット**: `0x42be10` とその内部（`0x42be27` / `0x42be58: mov DWORD PTR ds:0xb338e4, 0`）で sticky を 0 に戻す（アーカイブのアンロード/列挙解除の関数。該当アーカイブの種別キャッシュ `0xB338E8`/`0xB3390C` もクリア）。`close/cleanup` に相当する経路で未設定に戻る。"}
  - {target: 0xB338E0, status: hypothesis, text: "- フォールバックの一覧走査は `0xB338E0` の先頭（最初に挿入されたアーカイブ）から `next` へ進み、最初のヒットで return する（`0x42e9d4..0x42ea31`、`0x42eb29..`）。よって **静的優先はロード順の先頭勝ち**（末尾勝ちではない）。"}
  - {target: 0x42ea4d, status: hypothesis, text: "- sticky == B だが B にそのパスが無い: 一覧先頭へフォールバックして A が勝ち、成功時に sticky は A に更新される（`0x42ea4d`）。"}
  - {target: 0x42ea4d, status: hypothesis, text: "- sticky の更新契機は「フォールバック成功時に、直前の sticky とは別のアーカイブが返ったとき」（0x42ea4d / 0x42eb8f / 0x42df29）。ミスだけの検索では変化しない。ファイル種別マスク（`archive+0x174`）に合わないアーカイブは sticky でも試されない。"}
  - {target: 0x42e800, status: hypothesis, text: "- `0x42e800` 系統は sticky を更新しないため、常に先頭勝ち（base 版）。"}
  - {target: 0x42f4c0, status: hypothesis, text: "- BSArchive を生成して一覧末尾へ追加する関数は `0x42f4c0` 系（`0x42ee80` で構築し `0x42f5c2: call 0x67b1e0`）。`0x42f610`（master archive ロード）は `sArchiveList` を取り込み、プラグイン行を走査して `0x42f95f: call 0x42f4c0` でプラグイン BSA を追加する。追加は `0x67b1e0` の末尾 append なので、**`sArchiveList` の順が先頭側、プラグイン/DLC BSA が末尾側**の一覧順になる。"}
  - {target: 0x42e800, status: hypothesis, text: "- `0x42e800` を検索経路に使うケースでは `0xB338E4` の読み書きが 0 件（objdump 上、`0x42e800..0x42e8df` 内に `b338e4` 参照なし）→ sticky は全経路共通の必須要素ではないことの対照。"}
  - {target: 0x42be27, status: hypothesis, text: "- `0x42be27`/`0x42be58` の 0 代入を確認（未設定リセットの対照）。"}
  - {target: 0xB338E4, status: hypothesis, text: "- 条件1（sticky の存在・格納先・参照・更新・リセットを命令で確定）: **PASS**（`0xB338E4`、`0x42e96b`/`0x42e9d4`/`0x42e9e6`/`0x42ea4d`、`0x42eaeb`/`0x42eb8f`、`0x42be27`/`0x42be58`）"}
  - {target: 0x67b1e0, status: hypothesis, text: "- 条件3（挿入順）: **PASS**（`0x67b1e0` 末尾 append、`0x42f5c2`/`0x42f95f`、`sArchiveList` 先行・プラグイン BSA 後行）"}
  - {target: 0x42e800, status: hypothesis, text: "- 条件4（app との一致）: **PASS（実効一致）**。app の `m_lastHitArchiveIndex` は「最後にヒットしたアーカイブを先頭へ回転し、ヒット時のみ更新・`closeAllArchives()` で -1」で exe の sticky 規則と一致する（sticky が当たった場合は同じ index を再設定するだけで実効差なし。`0x42e800` 系統の非 sticky 経路を app は区別しないが、主要なファイル読込経路 0x42e8e0/0x42ea60/0x42de系 は一致）。"}
  - {target: 0x42e8e0, status: hypothesis, text: "- `0x42e8e0` / `0x42ea60` / `0x42de??` の各々がどの上位サブシステム（メッシュ/テクスチャ/サウンド等）から呼ばれるかは上位関数の名前解決をしていない（呼び出し元アドレスは 0x430faf/0x43467b/0x4394d6/0x439a17、0x42ebaa/0x431624）。ファイル種別マスク `+0x174` のビット定義（拡張子種別との対応）は未確定。"}
  - {target: 0xB338E4, status: hypothesis, text: "- #298 の結論: **原作にも sticky がある（0xB338E4）**。app の `asset_manager` / `archive_list` の回転実装は原作の規則と整合するため、追加修正は不要（コード変更なし）。"}
  - {target: 0x174, status: hypothesis, text: "- 実機での重複キー順確認は端末レーンで行う（未確認）。ファイル種別マスク `+0x174` のビット対応と各検索経路の上位呼び出し先は必要なら追加 RE。"}
値表: claims.tsv#49468-49492, targets.tsv

# v947 — BSA アーカイブ探索の sticky キャッシュと重複キー解決順（#298 / Oblivion.exe 命令）

計測日: 2026-12-17。解析レーン（read-only、`app/`・`rust/`・端末・commit 不使用。正典 `tmp/re/v935_si_bsa_order.md` / `tmp/re/s60_io.md` と `/mnt/d/re/objdump_text.txt`、`Oblivion.exe` PE セクション実読）。
出力: 本ファイル。入力: `Oblivion.exe` の `.text` objdump（既存 `objdump_text.txt`）、v930/v935 の BSA 実測。

## 質問

1. 原作 Oblivion.exe の BSA 検索に「最後にヒットしたアーカイブ」sticky キャッシュは存在するか。存在する場合、格納先・参照・更新・リセットの命令はどれか。
2. アーカイブの探索順・優先方向は何か（ロード順先勝ちか末尾勝ちか）。複数アーカイブに同一パスがあるとき、sticky の有無でどちらが返るか。
3. アーカイブ一覧の挿入順は何か（`sArchiveList` とプラグイン BSA の関係）。
4. app の既存実装（`asset_manager.cpp` の `m_lastHitArchiveIndex` + `archiveSearchOrder` 回転）は原作と一致するか。base 6 本と SI 2 本の重複 146 キーの期待解決順を確定する。

## 事実

### 1. sticky グローバル `0xB338E4` と一覧 `0xB338E0` [確定(命令)]

- アーカイブ一覧は `0xB338E0` が指す 8 バイトのリスト先頭（+0=最初の BSArchive*、+4=以降の 8 バイトノード `{BSArchive*, next*}` 先頭）。挿入関数 `0x67b1e0` はリストの**末尾**へ追加する（ノードを `[esi+4]` に繋ぐ。`0x67b1e0` の `0x67b1f5..0x67b22b`）。BSArchive 生成は `0x42ee80`、一覧への追加は `0x42f5c2` の `call 0x67b1e0`。
- `0xB338E4` は「最後にファイル取得に成功した BSArchive*」を保持する sticky ポインタ。0 は未設定。
- 検索関数 `0x42e8e0`（ファイル読込系。引数: パス、出力、ファイル種別マスク u16）:
  - `0x42e96b: mov ebx, DWORD PTR ds:0xb338e4` — sticky を読む。0 でなければ `0x42e980: test WORD PTR [ebx+0x174], ax`（アーカイブのファイル種別マスク）を確認して **sticky を最初に**試す（`0x42e989..0x42e9cd` の `0x42ce40`→`0x42d000`→`0x42e070`）。
  - sticky が無い/種別不一致/ミスなら `0x42e9d4: mov ebx, DWORD PTR ds:0xb338e0` から一覧を先頭（挿入順）へ辿る。ループ内 `0x42e9e6: cmp esi, [esp+0x14]` で既に試した sticky をスキップ。
  - フォールバック先でヒットすると `0x42ea4d: mov DWORD PTR ds:0xb338e4, esi` で **sticky をヒットしたアーカイブへ更新**して返る（`0x42ea53: call 0x42e070`）。ミスを続けた場合は `0x42ea33: xor eax,eax` で sticky を変えない。
  - sticky でヒットした場合は `0x42e9cd` から直接 return し、sticky は同じアーカイブのまま。
- 並列の検索関数 `0x42ea60` も同じ規則: `0x42eaeb: mov esi, ds:0xb338e4` で sticky を先に試し、フォールバックは `0x42eb29: mov ebx, ds:0xb338e0` から先頭走査、成功時に `0x42eb8f: mov ds:0xb338e4, esi` で更新。
- `0x42de??` 系（別の読込経路）も `0x42de89` で sticky を読み、一覧先頭走査のヒット時に `0x42df29: mov ds:0xb338e4, edi` で更新する。
- **非 sticky の経路**: `0x42e800` は `0xB338E4` を一切参照せず、`0x42e85f: mov edi, ds:0xb338e0` から毎回一覧先頭を走査して最初のヒットを返す。呼び出し元は `0x801a66` と `0x802254` の 2 箇所のみ（0x42e8e0 系の 4 箇所・0x42ea60 系の 2 箇所とは別系統）。したがって全検索が sticky とは限らないが、**sticky は存在し、主要なファイル読込経路 0x42e8e0 / 0x42ea60 / 0x42de系 が使用する**。
- **リセット**: `0x42be10` とその内部（`0x42be27` / `0x42be58: mov DWORD PTR ds:0xb338e4, 0`）で sticky を 0 に戻す（アーカイブのアンロード/列挙解除の関数。該当アーカイブの種別キャッシュ `0xB338E8`/`0xB3390C` もクリア）。`close/cleanup` に相当する経路で未設定に戻る。

### 2. 探索方向と重複キーの勝者 [確定(命令)]

- フォールバックの一覧走査は `0xB338E0` の先頭（最初に挿入されたアーカイブ）から `next` へ進み、最初のヒットで return する（`0x42e9d4..0x42ea31`、`0x42eb29..`）。よって **静的優先はロード順の先頭勝ち**（末尾勝ちではない）。
- sticky が立っているときは、その 1 本が種別マスク一致なら先に試される。すなわち同じパスを A/B が持つとき:
  - sticky 未設定/0: 先頭（ロード順で先）のアーカイブが勝つ。
  - sticky == B（B が直前の成功で選ばれた）: B が先に試され B が勝つ。sticky は B のまま。
  - sticky == B だが B にそのパスが無い: 一覧先頭へフォールバックして A が勝ち、成功時に sticky は A に更新される（`0x42ea4d`）。
  - sticky == A で A にパスが無く B が返る: 成功時に sticky は B に更新される。
- sticky の更新契機は「フォールバック成功時に、直前の sticky とは別のアーカイブが返ったとき」（0x42ea4d / 0x42eb8f / 0x42df29）。ミスだけの検索では変化しない。ファイル種別マスク（`archive+0x174`）に合わないアーカイブは sticky でも試されない。
- 重複 146 キー（Meshes 141 / Textures 5。v935 実測）は、この規則のとおり:
  - 新規セッション（sticky=0）や直前ヒットが base 側: base 版（`Oblivion - Meshes.bsa` / `Oblivion - Textures - Compressed.bsa`）が勝つ。
  - 直前に SI Meshes/Textures の別ファイルがヒットし sticky が SI 側を指している: 同じパスを持つ重複キーは SI 版（`DLCShiveringIsles - Meshes.bsa` / `- Textures.bsa`）が勝つ。その後の base 専用パス検索で base にヒットすると sticky は base に戻る。
- `0x42e800` 系統は sticky を更新しないため、常に先頭勝ち（base 版）。

### 3. 一覧挿入順（master とプラグイン BSA） [確定(命令/既存解析)]

- BSArchive を生成して一覧末尾へ追加する関数は `0x42f4c0` 系（`0x42ee80` で構築し `0x42f5c2: call 0x67b1e0`）。`0x42f610`（master archive ロード）は `sArchiveList` を取り込み、プラグイン行を走査して `0x42f95f: call 0x42f4c0` でプラグイン BSA を追加する。追加は `0x67b1e0` の末尾 append なので、**`sArchiveList` の順が先頭側、プラグイン/DLC BSA が末尾側**の一覧順になる。
- base 6 本（Meshes, Textures - Compressed, Sounds, Voices1, Voices2, Misc）→ その後に SI Meshes → SI Textures の順で入る構成では、静的には base が前半、SI が後半（app の index 0/1 と 6/7 と同じ関係）。

## 陰性対照

- `0x42e800` を検索経路に使うケースでは `0xB338E4` の読み書きが 0 件（objdump 上、`0x42e800..0x42e8df` 内に `b338e4` 参照なし）→ sticky は全経路共通の必須要素ではないことの対照。
- `0x42be27`/`0x42be58` の 0 代入を確認（未設定リセットの対照）。
- base 専用パス（例: `meshes/characters/imperial/headhuman.nif`、v935 陰性対照）は SI に存在しないため、sticky が SI を指していても SI ミス→先頭フォールバックで base が勝つ（v935 の机上解決と一致）。

## 判定

- 条件1（sticky の存在・格納先・参照・更新・リセットを命令で確定）: **PASS**（`0xB338E4`、`0x42e96b`/`0x42e9d4`/`0x42e9e6`/`0x42ea4d`、`0x42eaeb`/`0x42eb8f`、`0x42be27`/`0x42be58`）
- 条件2（探索方向と重複キーの解決順）: **PASS**（一覧は末尾 append・先頭から先勝ち。sticky があるアーカイブを先に試し、フォールバック成功で sticky 更新。146 キーは sticky 状態で base/SI どちらも勝者になり得る）
- 条件3（挿入順）: **PASS**（`0x67b1e0` 末尾 append、`0x42f5c2`/`0x42f95f`、`sArchiveList` 先行・プラグイン BSA 後行）
- 条件4（app との一致）: **PASS（実効一致）**。app の `m_lastHitArchiveIndex` は「最後にヒットしたアーカイブを先頭へ回転し、ヒット時のみ更新・`closeAllArchives()` で -1」で exe の sticky 規則と一致する（sticky が当たった場合は同じ index を再設定するだけで実効差なし。`0x42e800` 系統の非 sticky 経路を app は区別しないが、主要なファイル読込経路 0x42e8e0/0x42ea60/0x42de系 は一致）。

## 未確認

- `0x42e8e0` / `0x42ea60` / `0x42de??` の各々がどの上位サブシステム（メッシュ/テクスチャ/サウンド等）から呼ばれるかは上位関数の名前解決をしていない（呼び出し元アドレスは 0x430faf/0x43467b/0x4394d6/0x439a17、0x42ebaa/0x431624）。ファイル種別マスク `+0x174` のビット定義（拡張子種別との対応）は未確定。
- DLC BSA の実ファイル名解決（`.esp`→`*.bsa` 変換や `DLCShiveringIsles - Meshes.bsa` のような複数 BSA 名の原作での扱い）は exe の該当分岐を今回逆アセンブルしていない。v935 §1 の app 側 `kDlcArchives` は port 補完の仮定のまま。
- 実機での sticky 観測（同一 146 キーを実機で連続 lookup し、winner をログで取る）は未実施（本レーンは端末禁止）。

## 次

- #298 の結論: **原作にも sticky がある（0xB338E4）**。app の `asset_manager` / `archive_list` の回転実装は原作の規則と整合するため、追加修正は不要（コード変更なし）。
- 実機での重複キー順確認は端末レーンで行う（未確認）。ファイル種別マスク `+0x174` のビット対応と各検索経路の上位呼び出し先は必要なら追加 RE。
