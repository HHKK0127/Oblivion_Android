id: v168
title: v168_v143_apply_log.md — V143【要承認】GT 反映バッチ（GT_CHEATSHEET + RE_EXE_REPORT）適用ログ
claim: 1. **初回実行（バグ）**: 適用スクリプトの insert_after がアンカー行判定を欠いており、payload を**全行の直後**へ挿入していた（＋ G5 アンカー末尾の 。 欠落）。結果 docs が 25,883,366 B / 98,792 行、GT が 5,880,550 B / 8,262 行へ
status: confirmed
kind: 確定
targets: 0x36C, 0x5072B0, 0x11D, 0x190, 0x20000, 0x2D0, 0x5071D0, 0x0015, 0x101F, 0x164, 0x170, 0x174
evidence: 本文参照
created: 2026-10-28
split: none
claims:
  - {target: -, status: hypothesis, text: "- 着手時儀式: `python \"%TEMP%\\opencode\\probe_harness.py\" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015 impl=0x504560）。"}
  - {target: -, status: hypothesis, text: "| `docs/RE_EXE_REPORT.md` | **`RE_EXE_REPORT.md.bak17`** | 1,036,051 B | `F7F09FFE…40627` | 既存は `.bak15` / `.bak16`（実測）→ 最大番号+1 = **17**（タスク想定どおり） |"}
  - {target: -, status: hypothesis, text: "| `tmp/re/GT_CHEATSHEET.md` | **`GT_CHEATSHEET.md.bak_apply1`** | 11,458 B | `AAEF504D…32F95` | 既存 .bak 0 件（実測）→ 規定どおり **.bak_apply1** |"}
  - {target: -, status: hypothesis, text: "| G1 | L4 ヘッダ（substr 置換） | 1 | `最終更新: 2026-10-25（…V90〜V120 ラウンド）。` → `最終更新: 2026-10-28（V121/V143 適用: §4.1 新設・vtable slot 5 件訂正・§2 ラベル欠落へ 0x5072B0 追補。前回: 2026-10-25…）。` | v121 §3-C | OK |"}
  - {target: -, status: hypothesis, text: "| G2 | §2 ラベル欠落行（substr 置換） | 1 | リスト `…, 0x5071D0, 0x617930, …` に **`0x5072B0`（GetButtonPressed idx194/opid 0x101F の impl・int3 `cc×8` 境界で独立エントリを実証。report §67.9 は既掲載＝本行のみ欠落 = b20 §2.1/§6-5）** を `0x5071D0` の直後へ挿入 | **R13**（v167 S5）/ b20 §2.1 | OK |"}
  - {target: -, status: hypothesis, text: "| G3 | §4「### クラス / vtable」末尾（L115 索引行の直後）へ行挿入 | 1 | **§4.1「vtable slot 主要対応（系統別・V121/V143/V163 込み）」を新設**（+26 行）: ①正本宣言（handover L43 非参照）②訂正 5 行（`+0x08`=**CopyFormAttrs**（v163 確定名称）/ `+0xA0`=flags `0x20000` setter / `+0x2D0`=アイテム使用系アクション起動 / `+0x36C`=process 状態バイト（v163 で「状態」確定）/ `+0x190`=IsActor のみ）③GetFormID 仮想関数不存在＝`TESForm+0xC` 直接の訂正注記 ④**§4.1.1 不整合候補 A–F 表**（E=確定 v163 / F=反映済 / A–D=裁定待ちを明記、裁定待ちは候補のまま・GT は断定しない） | v121 §1 + v163 §1/§2/§3/§4/§5/§6 | OK |"}
  - {target: -, status: hypothesis, text: "| G4 | §5 訂正履歴の最終行（L131）直後へ行挿入 | 1 | **`2026-10-28 \\| V121/V143: …` 行を 1 行追加**（slot 5 件訂正・§4.1 新設・0x5072B0 追補・E 確定・report `.bak17` 反映内容を 1 行に集約） | v121 §3-D テンプレ + v163 §8.3 | OK |"}
  - {target: -, status: hypothesis, text: "| D1 | §17.2 行 1070（1 行丸ごと置換） | 1 | `+8` レベル取得（0=高 / 1=中 / 2=低）→ **（0=高 / 1=中高 / 2=中低 / 3=低、Base=0。【訂正 2026-10-28 (V143)】旧「0/1/2」は 3(Low) を欠いた記載）**（＝候補 F）。加えて `+0x36c` 種別取得 → **`状態バイト取得`**（【訂正】旧「種別取得」および旧 GT 名「GetFormType」は誤り — `[process+0x11D]` の状態バイト、値 0/1/4/5/6/9・セーブ保存・ゲート 0/4/9、formType は `TESForm+4` の非仮想 byte）。行内他スロット記載（`+0x18`…`+0x594`）は不変 | v121 §2.2 (a)(b) + v163 §4 | OK |"}
  - {target: -, status: hypothesis, text: "| D2 | §41.3「Actor vtable オフセット一覧」`+0x78` 行（1 行 → 3 行へ置換、挿入位置はオフセット昇順） | 1 | `\\| +0x08 \\| **CopyFormAttrs**…GetFormID は仮想関数なし＝TESForm+0xC 直接フィールド（V121/V163 訂正 2026-10-28） \\|` を表頭直後（`+0x78` の前）へ**追加**し、`+0x78` 行は維持、直後に `\\| +0xa0 \\| flags bit 0x20000 の bool setter…RemoveFromList ではない…（V121 訂正） \\|` を**追加** | v121 §1.1/§1.2 | OK |"}
  - {target: -, status: hypothesis, text: "| D3 | §41.3 `+0x174` 行の直後へ 1 行挿入 | 1 | `\\| +0x190 \\| **IsActor**（0x977C50=1 / plain REFR 0x69D990=0）。IsReference 表記は誤り…（V121 訂正） \\|` を**追加** | v121 §1.5 | OK |"}
  - {target: -, status: hypothesis, text: "| D4 | §41.3 `+0x2c8` 行の直後へ 1 行挿入 | 1 | `\\| +0x2d0 \\| **アイテム使用系アクションの起動**（0x5E4440／0x666820…GetFormTypeID ではない。process 版は状態照会で別物…（V121/V163 訂正） \\|` を**追加** | v121 §1.3 + v163 §3 | OK |"}
  - {target: -, status: hypothesis, text: "| D5 | §41.3 `+0x34c` 行の直後へ 1 行挿入 | 1 | `\\| +0x36c \\| **process 状態バイト**（[+0x11D]、0x64B090…GetFormType ではない…（V121/V163 訂正） \\|` を**追加** | v121 §1.4 + v163 §4 | OK |"}
  - {target: -, status: hypothesis, text: "| D6 | §41.3 `+0xf8` 行（1 行置換） | 1 | `\\| +0xf8 \\| 死亡状態取得 \\|` → `**訂正 2026-10-28 (V163)**: EDL extra 0x14 の位置+回転保存セッター（REFR 系 0x4DD1A0、3 float 引数・ret 0xC。+0xF0/+0xF4 三兄弟）。旧「死亡状態取得」は誤り（死亡述語ではない）`（＝候補 **E（v163 で確定）**） | v163 §5.1 | OK |"}
  - {target: -, status: hypothesis, text: "- 旧記述の残存 = 0: `- プロセス vtable…（0=高 / 1=中 / 2=低）` 0 / `` `+0x36c` 種別取得 `` 0 / `| +0xf8 | 死亡状態取得 |` 0。"}
  - {target: -, status: hypothesis, text: "3. **復元**: 作成済みバックアップの SHA256 を事前ハッシュ（docs `F7F09FFE…40627` / GT `AAEF504D…32F95`）と**1 対 1 照合**してから本体へコピー復元。復元後の SHA が事前値と完全一致することを確認（= 残留差分 0）。**バックアップの再作成はせず同一 2 本を再利用**。"}
  - {target: -, status: hypothesis, text: "| SHA256 事前→事後 | docs `F7F09FFE…40627` → `18E4EA0E…35D34` / GT `AAEF504D…32F95` → `B0DA8185…6685`。バックアップは事前値のまま保持 |"}
  - {target: -, status: hypothesis, text: "| A | `+0x170`（report §41.3「種別」vs GetBaseForm `0x4D9B40`） | GT §4.1.1 に**候補として記載のみ**（docs は無変更） | **裁定待ち**（V144 relmap R2 のスキップ分そのまま） |"}
  - {target: -, status: hypothesis, text: "| B | `+0x164`（「戦闘状態」vs GetParentCell `0x4D8370`） | 同上（候補記載のみ） | **裁定待ち** |"}
  - {target: -, status: hypothesis, text: "| C | `+0xEC`（「レベル／HP 係数」vs GetScale `0x4D7260` [有力]） | 同上（候補記載のみ） | **裁定待ち**（[有力]・要深掘） |"}
  - {target: -, status: hypothesis, text: "| D | `+0x2C0`（「HP 更新通知」vs 系統別 3 通り） | 同上（候補記載のみ） | **裁定待ち**（系統別に書く旨のみ GT 側で明記） |"}
  - {target: -, status: hypothesis, text: "| E | `+0xF8`（EDL extra 0x14 位置+回転保存セッター） | **確定扱いで反映済**: GT §4.1.1 に確定記載 + docs §41.3 行を訂正（D6） | 残なし（正式名 [要深掘] = V-163b） |"}
  - {target: -, status: hypothesis, text: "- V144 がスキップした GT 管轄 3 件（v167 S2/S4/S5 = relmap **R1/R12/R13**）はすべて本タスクで回収済み: R1 = GT §4.1 + docs §17.2/§41.3（G3/D1–D5）、R12 = GT §6 運用ルール + §7 注記（G5/G6）、R13 = GT §2 `0x5072B0`（G2）。"}
値表: claims.tsv#10325-10346, targets.tsv

# v168_v143_apply_log.md — V143【要承認】GT 反映バッチ（GT_CHEATSHEET + RE_EXE_REPORT）適用ログ

- 適用日: 2026-10-28 / 担当: GT 反映担当サブエージェント（承認済み: TODO serial 143 / V143、ユーザー承認 2026-10-28 得済）。
- 作業内容: ドラフト（`v121_gt_corrections.md` §1/§2/§4 + `v163_gt_slot_semantics.md` + `b20_impl_5071d0.md` + `v167_v144_apply_log.md` の GT 管轄スキップ R1/R12/R13）を **既存 2 文書へ機械反映のみ**（新規分析ゼロ・行順入れ替え/再フォーマットなし・置換/挿入のみ）。
- 着手時儀式: `python "%TEMP%\opencode\probe_harness.py" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015 impl=0x504560）。
- 禁止事項遵守: git 無 / `TODO_re49.md`・`session-memory.json`・`plan.md` 無変更 / b 系・v 系成果物は読取のみ / ESM 無 / handover ファイル自体は無変更（GT §7 へ注記する形で回収）。
- ベースライン: `round_verify.py` 着手前 = ALL OK。docs 事前 SHA256 `F7F09FFECB569898186EB943C07909F1C8948F0947E3D2195688CD3F3DBBB770`（V144 適用済み・v167 §5 の事後値と実測一致）/ GT 事前 SHA256 `AAEF504DBED88B3D4D099EB57C411BC5F318BB90AD26C811B5FD4CE9D9B32F95`（11,458 B / 152行 / LF）。

---

## 1. バックアップ一覧

| 対象 | バックアップ | 事前サイズ | 事前 SHA256 | 採番根拠 |
|---|---|---:|---|---|
| `docs/RE_EXE_REPORT.md` | **`RE_EXE_REPORT.md.bak17`** | 1,036,051 B | `F7F09FFE…40627` | 既存は `.bak15` / `.bak16`（実測）→ 最大番号+1 = **17**（タスク想定どおり） |
| `tmp/re/GT_CHEATSHEET.md` | **`GT_CHEATSHEET.md.bak_apply1`** | 11,458 B | `AAEF504D…32F95` | 既存 .bak 0 件（実測）→ 規定どおり **.bak_apply1** |

- 両バックアップは事前ハッシュを復元照合に使用（§4 事故欄参照）。既存 .bak の上書き = 0 件。
- `round_verify` 適用後の docs `baks=3`（.bak15/16/17）を確認。

---

## 2. 適用表 A: `tmp/re/GT_CHEATSHEET.md`（LF 維持・7 操作 + 表記微修正 1 件、skip 0）

| # | 箇所 | アンカー実測 | before → after 摘要 | 出典 | 結果 |
|---|---|---:|---|---|---|
| G1 | L4 ヘッダ（substr 置換） | 1 | `最終更新: 2026-10-25（…V90〜V120 ラウンド）。` → `最終更新: 2026-10-28（V121/V143 適用: §4.1 新設・vtable slot 5 件訂正・§2 ラベル欠落へ 0x5072B0 追補。前回: 2026-10-25…）。` | v121 §3-C | OK |
| G2 | §2 ラベル欠落行（substr 置換） | 1 | リスト `…, 0x5071D0, 0x617930, …` に **`0x5072B0`（GetButtonPressed idx194/opid 0x101F の impl・int3 `cc×8` 境界で独立エントリを実証。report §67.9 は既掲載＝本行のみ欠落 = b20 §2.1/§6-5）** を `0x5071D0` の直後へ挿入 | **R13**（v167 S5）/ b20 §2.1 | OK |
| G3 | §4「### クラス / vtable」末尾（L115 索引行の直後）へ行挿入 | 1 | **§4.1「vtable slot 主要対応（系統別・V121/V143/V163 込み）」を新設**（+26 行）: ①正本宣言（handover L43 非参照）②訂正 5 行（`+0x08`=**CopyFormAttrs**（v163 確定名称）/ `+0xA0`=flags `0x20000` setter / `+0x2D0`=アイテム使用系アクション起動 / `+0x36C`=process 状態バイト（v163 で「状態」確定）/ `+0x190`=IsActor のみ）③GetFormID 仮想関数不存在＝`TESForm+0xC` 直接の訂正注記 ④**§4.1.1 不整合候補 A–F 表**（E=確定 v163 / F=反映済 / A–D=裁定待ちを明記、裁定待ちは候補のまま・GT は断定しない） | v121 §1 + v163 §1/§2/§3/§4/§5/§6 | OK |
| G4 | §5 訂正履歴の最終行（L131）直後へ行挿入 | 1 | **`2026-10-28 \| V121/V143: …` 行を 1 行追加**（slot 5 件訂正・§4.1 新設・0x5072B0 追補・E 確定・report `.bak17` 反映内容を 1 行に集約） | v121 §3-D テンプレ + v163 §8.3 | OK |
| G5 | §6 作業ルールの `Blocked` 行（L140）直後へ行挿入 | 1（初回 0 → アンカー補正後に 1） | **運用ルール 1 行を追記**: 「slot 名は §4.1 経由で only（handover `session_B_summary.md:43` は旧記載＝参照禁止 / 新 slot 確定時は §4.1 追記＋§5 に 1 行 / 同一 offset は 1 行 1 系統 / 詳細 = v163 §6）」 | v163 §6.3（**R12 系・V144 skip 分**） | OK（初回スキップ → 修正後 APPLIED） |
| G6 | §7 handover 行（substr 置換） | 1 | `…MANIFEST + サマリ2件` → 末尾に `（注意: session_B_summary.md:43 の slot map は旧記載＝V121 で 4 件訂正済・参照禁止。slot 正本は §4.1）` を追記 | **R12**（v167 S4）/ v121 §2.1 | OK |
| G7 | §7 docs 行（substr 置換、行数は docs 適用後実測を埋込） | 1 | `正本レポート（12,319行 / CRLF / .bak15）` → `正本レポート（12,352行 / CRLF / .bak17。V143 で §17.2/§41.3 を訂正・追記）`（行数は round_verify 基準 `count(\n)+1`。既存行と同じ採例で 12,351(readlines) → 表記 **12,352** に確定） | v121 §2.1 L150 | OK（+ 表記微修正 1 件、いずれもアンカー 1 で置換） |

- 適用後 GT: **19,734 B / 180 行（152 → 180 = +28 = §4.1 ブロック 26 + §5 1 + §6 1）/ CR 0 = LF 維持 / BOM なし / SHA256 `B0DA8185A61DAC6A9F66A815C675081CA1F532FFC9D2700C93532479D9686685`**。
- 旧語の新規混入なし: `GetFormID`/`RemoveFromList`/`GetFormTypeID`/`GetFormType` はいずれも**否定了表記のみ**（"≠"/"ではない"/"旧…は誤り"）で肯定断定 0 件（postcheck で確認）。

---

## 3. 適用表 B: `docs/RE_EXE_REPORT.md`（CRLF 維持・bare LF 0、6 操作、skip 0）

| # | 箇所（適用後行） | アンカー実測 | before → after 摘要 | 出典 | 結果 |
|---|---|---:|---|---|---|
| D1 | §17.2 行 1070（1 行丸ごと置換） | 1 | `+8` レベル取得（0=高 / 1=中 / 2=低）→ **（0=高 / 1=中高 / 2=中低 / 3=低、Base=0。【訂正 2026-10-28 (V143)】旧「0/1/2」は 3(Low) を欠いた記載）**（＝候補 F）。加えて `+0x36c` 種別取得 → **`状態バイト取得`**（【訂正】旧「種別取得」および旧 GT 名「GetFormType」は誤り — `[process+0x11D]` の状態バイト、値 0/1/4/5/6/9・セーブ保存・ゲート 0/4/9、formType は `TESForm+4` の非仮想 byte）。行内他スロット記載（`+0x18`…`+0x594`）は不変 | v121 §2.2 (a)(b) + v163 §4 | OK |
| D2 | §41.3「Actor vtable オフセット一覧」`+0x78` 行（1 行 → 3 行へ置換、挿入位置はオフセット昇順） | 1 | `\| +0x08 \| **CopyFormAttrs**…GetFormID は仮想関数なし＝TESForm+0xC 直接フィールド（V121/V163 訂正 2026-10-28） \|` を表頭直後（`+0x78` の前）へ**追加**し、`+0x78` 行は維持、直後に `\| +0xa0 \| flags bit 0x20000 の bool setter…RemoveFromList ではない…（V121 訂正） \|` を**追加** | v121 §1.1/§1.2 | OK |
| D3 | §41.3 `+0x174` 行の直後へ 1 行挿入 | 1 | `\| +0x190 \| **IsActor**（0x977C50=1 / plain REFR 0x69D990=0）。IsReference 表記は誤り…（V121 訂正） \|` を**追加** | v121 §1.5 | OK |
| D4 | §41.3 `+0x2c8` 行の直後へ 1 行挿入 | 1 | `\| +0x2d0 \| **アイテム使用系アクションの起動**（0x5E4440／0x666820…GetFormTypeID ではない。process 版は状態照会で別物…（V121/V163 訂正） \|` を**追加** | v121 §1.3 + v163 §3 | OK |
| D5 | §41.3 `+0x34c` 行の直後へ 1 行挿入 | 1 | `\| +0x36c \| **process 状態バイト**（[+0x11D]、0x64B090…GetFormType ではない…（V121/V163 訂正） \|` を**追加** | v121 §1.4 + v163 §4 | OK |
| D6 | §41.3 `+0xf8` 行（1 行置換） | 1 | `\| +0xf8 \| 死亡状態取得 \|` → `**訂正 2026-10-28 (V163)**: EDL extra 0x14 の位置+回転保存セッター（REFR 系 0x4DD1A0、3 float 引数・ret 0xC。+0xF0/+0xF4 三兄弟）。旧「死亡状態取得」は誤り（死亡述語ではない）`（＝候補 **E（v163 で確定）**） | v163 §5.1 | OK |

- 適用後 docs: **1,038,004 B / 12,351 行（readlines 基準）= 12,352（round_verify 基準、事前 12,347 から +5 = 挿入 5 行）/ CRLF 12,351・bare LF 0・BOM なし / SHA256 `18E4EA0E6DFF912766860A543E3A4DE852D07A71B4E92346249F764D03C35D34`**。
- §41.3 表は既存 28 行 → **33 行**（+5）。postcheck のオフセット列抽出で**行順入れ替え 0**（旧行は昇順のまま、新行のみ挿入位置に配置）を機械確認。
- 旧記述の残存 = 0: `- プロセス vtable…（0=高 / 1=中 / 2=低）` 0 / `` `+0x36c` 種別取得 `` 0 / `| +0xf8 | 死亡状態取得 |` 0。
- 挿入行以外の diff = 0（difflib 突合は全差分が「D1/D6 置換 2 件 + D2 置換 1 件 + 挿入 5 行」に一致）。

---

## 4. 事故と復元（経緯の正直な記録）

1. **初回実行（バグ）**: 適用スクリプトの `insert_after` がアンカー行判定を欠いており、payload を**全行の直後**へ挿入していた（＋ G5 アンカー末尾の `。` 欠落）。結果 docs が 25,883,366 B / 98,792 行、GT が 5,880,550 B / 8,262 行へ破壊。
2. **検知**: 適用直後のサイズ/行数出力の想定外値（docs 事前 12,346 行・GT 152 行から乖離）で即検知。アンカーカウント表示から原因（insert の全行挿入 + G5 count=0）を特定。
3. **復元**: 作成済みバックアップの SHA256 を事前ハッシュ（docs `F7F09FFE…40627` / GT `AAEF504D…32F95`）と**1 対 1 照合**してから本体へコピー復元。復元後の SHA が事前値と完全一致することを確認（= 残留差分 0）。**バックアップの再作成はせず同一 2 本を再利用**。
4. **修正**: `insert_after` にアンカー一致時のみ挿入するガード（`assert hit == 1`）を追加、G5 アンカーへ `。` 補正 → **再実行は 13 操作全 APPLIED / skip 0**。
5. **その後の微修正 2 件**（いずれも本タスクで新規に書いた行内・アンカー 1 で置換）: ①G7 の行数表記 `12351行` → `12,351行` → **`12,352行`**（既存行・round_verify 同一基準 `count(\n)+1` に統一）。
6. 検証（§5）はすべて復元後の状態に対して実施しており、事故時のバイト列は現在の成果物に一切残っていない。

---

## 5. 検証結果

| 検証 | 結果 |
|---|---|
| `probe_harness.py selftest`（着手時） | **4/4 PASS** |
| `python "%TEMP%\opencode\round_verify.py"`（全適用後・最終実行） | **`== RESULT: ALL OK ==`**（docs lines=**12352** / crlf=True / **baks=3**、RE_ANALYSIS_ROADMAP OK、TODO 570 行・V-table total=42 open=5、svm OK） |
| docs 改行コード | **CRLF 12,351 / bare LF 0 / CR 総数=CRLF 数**（事前・事後とも。書込はテンポリ経由のアトミック替＋毎回アサート） |
| GT 改行コード | **CR 0 = LF 維持 / BOM なし**（事前・事後ともアサート） |
| ポストチェック（`v168_postcheck.py`） | **ALL ASSERTIONS PASS**: 適用行は各 1 件のみ・旧記述 0 件・行順入れ替え 0・バックアップ在・§4.1/§5/§6/§7 記載 1 件ずつ |
| 適用/スキップ突合 | **適用 14 操作成功**（GT 7 + docs 6 + GT 表記微修正 1）/ **スキップ 0**（初回の G5 count=0 は §4 のとおり修正のうえ再実行で APPLIED。未処理アンカーなし） |
| SHA256 事前→事後 | docs `F7F09FFE…40627` → `18E4EA0E…35D34` / GT `AAEF504D…32F95` → `B0DA8185…6685`。バックアップは事前値のまま保持 |
| 復元発生 | **1 回**（§4。復元先 2 本は再利用のため .bak 番号に影響なし） |

---

## 6. 残る裁定待ち一覧（A–F の内訳）

| # | 対象 | 本タスクでの扱い | 残り |
|---|---|---|---|
| A | `+0x170`（report §41.3「種別」vs GetBaseForm `0x4D9B40`） | GT §4.1.1 に**候補として記載のみ**（docs は無変更） | **裁定待ち**（V144 relmap R2 のスキップ分そのまま） |
| B | `+0x164`（「戦闘状態」vs GetParentCell `0x4D8370`） | 同上（候補記載のみ） | **裁定待ち** |
| C | `+0xEC`（「レベル／HP 係数」vs GetScale `0x4D7260` [有力]） | 同上（候補記載のみ） | **裁定待ち**（[有力]・要深掘） |
| D | `+0x2C0`（「HP 更新通知」vs 系統別 3 通り） | 同上（候補記載のみ） | **裁定待ち**（系統別に書く旨のみ GT 側で明記） |
| E | `+0xF8`（EDL extra 0x14 位置+回転保存セッター） | **確定扱いで反映済**: GT §4.1.1 に確定記載 + docs §41.3 行を訂正（D6） | 残なし（正式名 [要深掘] = V-163b） |
| F | process `+8` レベル列挙（3 の欠落） | **反映済**: docs §17.2 を 4 値に訂正（D1） | 残なし |

- V144 がスキップした GT 管轄 3 件（v167 S2/S4/S5 = relmap **R1/R12/R13**）はすべて本タスクで回収済み: R1 = GT §4.1 + docs §17.2/§41.3（G3/D1–D5）、R12 = GT §6 運用ルール + §7 注記（G5/G6）、R13 = GT §2 `0x5072B0`（G2）。
- 未回収の他スキップ（S1/S6/S7/S8 ほか）は **GT 管轄外**のため本タスク対象外（親セッション判断の残件）。

---

## 7. 成果物・証跡

| 種別 | パス |
|---|---|
| 本ログ（新規） | `C:\Users\hiroki.kogarumai\Oblivion_Android\tmp\re\v168_v143_apply_log.md` |
| 適用スクリプト（新規・%TEMP%） | `%TEMP%\opencode\v168_apply.py` → `%TEMP%\opencode\v168_apply_log.json`（操作ごとの anchor_count/status 全記録） |
| 検証スクリプト（新規・%TEMP%） | `%TEMP%\opencode\v168_postcheck.py`（全アサート通過） / `%TEMP%\opencode\v168_fix_gt_lines.py`（行数表記微修正） |
| 事前バックアップ | `docs/RE_EXE_REPORT.md.bak17`（1,036,051 B） / `tmp/re/GT_CHEATSHEET.md.bak_apply1`（11,458 B） |
| 読取のみ（入力） | `tmp/re/v121_gt_corrections.md`, `tmp/re/v163_gt_slot_semantics.md`, `tmp/re/b20_impl_5071d0.md`, `tmp/re/v167_v144_apply_log.md`, `tmp/re/GT_CHEATSHEET.md`(事前), `docs/RE_EXE_REPORT.md`(該当行) |
