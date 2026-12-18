id: v220
title: v220 — 孤児統合(a)件の正本反映ドラフト（上位20件の節マッピング検証＋追記文面＋適用計画）
claim: 裁定: 「新設 §70.x」は採用せず、新トップレベル節 §71 を新設して v9x–v20x 期の残差束を収める。**
status: confirmed
kind: 確定
targets: 0x981C6B, 0x98769C, 0x0098787C, 0x134, 0x26c, 0x318, 0x4F4760, 0x4F47AA, 0x4F5730, 0x4FAB20, 0x50D020, 0x51717F
evidence: 確定
created: 2026-11-01
split: none
claims:
  - {target: 0x12, status: hypothesis, text: "| 12 | `v138_b16_alarm_residuals.md` (45KB) | §59.3 残余 | **§59.3 末尾に追記ブロック**（新小節番号なし・箇条書き追加） | OK。§59.3 の最終行 L10131「残 4 (中 2: R5・R8 / 低 2: R9・R10)」の後に追記。§59.4（L10133）の前。OnActivate 訂正 2 件は V144 で適用済み（L10125 に反映済みを実測確認）→ 残余（mask 突合・22/77 対応表・0x12 衝突解消）のみ追記 |"}
  - {target: 005febf0, status: hypothesis, text: "| 4 | `v121_gt_corrections.md` (62KB) | §41.3 残余 + GT §4.1.1 | **据え置き（V168）**。補足検証: §41.3（L7463）は「近接経路 FUN_005febf0 の適用順序」章で、表中に `(vtable+0x26c)()` 等の slot 呼出しを含む（L7469–7474 実測）→ v121 §0 の「slot を直接示す行は §17.2 / §41.3 のみ」という記述と整合。GT 側（`GT_CHEATSHEET.md` §4.1）への追記は V168 の (B) に含まれる |"}
  - {target: 0x24, status: hypothesis, text: "7 スロットは文字列データの誤検出〔log/gte・tan/cos/sin・pow/exp、書込は [ebp-0x24)]）。142 件は"}
  - {target: 0x1, status: hypothesis, text: "（collision filter 4 + hkCharacterProxy + visual debugger viewer 3）。CHD bit0x1 = 「階層が単純"}
  - {target: 0xB3A6E0, status: hypothesis, text: "- **SysWindow** = `0xB3A6E0` 単一トン（size 0x134・非多相）。ctor に vtable ストアが無いのは"}
  - {target: 0xB06150, status: hypothesis, text: "- **bit14 名称の最終確定**: save 除外判定では**ない**（[0xB06150] 参照 6 件に save 系 0、読手 62 件に"}
  - {target: 004dc270, status: hypothesis, text: "- `FUN_004dc270`（選択→フォーム解決）: 鎖(+0x1C) を後ろから走査 → スロット1列に `0xB35ACC` を含む"}
  - {target: 0xC, status: hypothesis, text: "要素 1 つ → +0xC を GetBaseForm 検証、formType `0x22`(AMMO) のときだけ再帰。"}
  - {target: 0x5D0, status: hypothesis, text: "`x == [player+0x5D0]` なら player を返す。"}
  - {target: 0x2C, status: hypothesis, text: "- Script 残フィールド: `+0x2C` = ソース文字列 / `+0x30` = バイト列（長さ +0x20）/ `+0x34..+0x3C` ="}
  - {target: 0x40, status: hypothesis, text: "quest delay 浮動小数（`fQuestDelayTime`）/ `+0x40`・`+0x44` = 参照オブジェクトリスト"}
  - {target: 0x44, status: hypothesis, text: "（**+0x44 は BaseExtraList でない**）。"}
  - {target: 0x12, status: hypothesis, text: "- extra 0x12 の `+0xC` 初回書手 = `FUN_0041f090`（19 呼出し）+ ctor `FUN_00429f20`、値は"}
  - {target: 0x4, status: hypothesis, text: "`TESScriptableForm+0x4`（Script*）。RTTI TD 名解決不能 57 件は**台帳欠落 0 件**（100B キャップ由来の誤認）。"}
  - {target: 0x34, status: hypothesis, text: "`Script+0x34..+0x3C` = quest delay 浮動小数（slot5 リセット / slot27 使用）と `+0x44` の非 BaseExtraList"}
  - {target: 0x7AF2ED, status: hypothesis, text: "AddressOfEntryPoint（RVA 0x7AF2ED → VA 0xBAF2ED、`.bind` セクション内）は暗号化ブートストラップ"}
  - {target: 0xBB097D, status: hypothesis, text: "（`0xBB097D: jmp eax`）で CRT startup へ接続する [確定]。"}
  - {target: 0xC03168, status: hypothesis, text: "`0xC03168+0x318` に格納された `0x0098787C`（= エントリスタブ。`call __security_init_cookie"}
  - {target: 0x997BE3, status: hypothesis, text: "(0x997BE3); jmp 0x98769C`）。全探索で 0 件だった理由はこの経路の形式にある。"}
  - {target: 0x98769C, status: hypothesis, text: "- **WinMainCRTStartup 本体 = `0x98769C`**。prologue は `6A 60 / 68 D8 FA AF 00 / E8 … call 0x98C5A0`"}
  - {target: 0x60, status: hypothesis, text: "（= `__SEH_prolog(0x60, 0xAFFAD8)`）形で `55 8B EC` が無い理由を解消（§44.1 の CRT ヘルパ帯と同系統）。"}
  - {target: 0xA28860, status: hypothesis, text: "- §70.10 の初期化配列 `0xA28860..0xA2D184`（4,681 スロット全数 .text）を走査するのは"}
  - {target: 0x981C6B, status: hypothesis, text: "`0x981C6B` のインラインループ（`0x981CC5..0x981CD4`、範囲 `[0xA283D0, 0xA2F77C)`）。"}
  - {target: 0x981F78, status: hypothesis, text: "`0x981F78` = `_onexit`（登録本体・SEH prolog）、`0x981FB4` = `atexit` ラッパ（成功 0 / 失敗 -1）。"}
  - {target: 0x981C6B, status: hypothesis, text: "- 一部残点: `0x981C6B` 第1引数 = `ebx = 1`（`0x987769: xor ebx,ebx; inc ebx`）→ `[0xAA3E84] ="}
  - {target: 0x982897, status: hypothesis, text: "0x982897`（FP 精度初期化フック）へ転送。`[0xBABC18]` は全セクションで書手 0 件・初期値 0（起動時"}
  - {target: 0x51717F, status: hypothesis, text: "- executor の **arg8≠0 tail 経路（0x51717F–0x517293）は v1.2.0416 で完全到達不能（デッドコード）**。"}
  - {target: 0x517330, status: hypothesis, text: "- **arg9 = 0 / 1 の意味論**: 0（caller1 `0x517330`）= 全文実行パス（Begin ブロック＋通常文）。"}
  - {target: 0x517640, status: hypothesis, text: "1（caller2 `0x517640`）= イベントディスパッチパス（opcode≠0x10 は即 return、Begin ブロックのみ）。"}
  - {target: 0x517810, status: hypothesis, text: "上位 caller は `0x517810`（8 引数「RunScript」→ caller1）と `0x517950`（3 引数「FireEvent」→ caller2）。"}
  - {target: 004FEF80, status: hypothesis, text: "- **%変数バイト列は emit ⇔ consume がバイトレベルで対**: emit（FUN_004FEF80）`'G' → [0x47][u16 id]`"}
  - {target: 0x72, status: hypothesis, text: "（3B）/ 非 'G' → `[0x72][u16 id][type-char][u16 val]`（6B）、consume（0x4FAB20）は同形式を逆順読取。"}
  - {target: 0x10, status: hypothesis, text: "- **flagA(+0x10 下位) = \"requires reference\" の執行時裏付け**: ebx = arg3 = ref 解決結果。"}
  - {target: 0x24, status: hypothesis, text: "- entry+0x24 列は実行時・コンパイル時の消費者皆無 = **デッドカラム**（v094 アンカー 0x60D90F/0x7BF16A は"}
  - {target: 0x50D020, status: hypothesis, text: "両方バイト重なり偽陽性）。0x50D020 のループカウンタ = argdesc \"Amount\"（FAE80 出力スロット A）。"}
  - {target: 0x20, status: hypothesis, text: "**cond(+0x20) != 0 = 169 行（166 ユニーク VA）**の `size` 列は、Ghidra 台帳の関数境界"}
  - {target: 0x4F5730, status: hypothesis, text: "- **修正 165/166 VA**（方向: 過大 165 / 過小 0）。**最大誤差 1,799 B**（IsSpellTarget 0x4F5730:"}
  - {target: 0x4F4760, status: hypothesis, text: "- **GetLocked（0x4F4760）正しい size = 75 B**（ret@0x4F47AA、CC×5）。b06 の 400 B は GetLockLevel 〜"}
  - {target: 0x980EA4, status: hypothesis, text: "| (B) v166 R4（0x980EA4 訂正） | GT/docs 該当行 | 本ドラフト 14件に該当節なし | 排他 ✓ |"}
値表: claims.tsv#14735-14773, targets.tsv

# v220 — 孤児統合(a)件の正本反映ドラフト（上位20件の節マッピング検証＋追記文面＋適用計画）

- 作成: 2026-11-01（分析専任サブエージェント / TODO serial 211 / V211・低優先）
- 出典: `tmp/re/v212_orphan_integration_policy.md` §1.3（v212 裁定: (a) 80件のうち 14件は V168 管轄で合流させない → 残 66件が対象）
- 入力（読取専用）: `docs/RE_EXE_REPORT.md`（見出し索引全抽出 + 該当節冒頭部の実読）、`tmp/re/v212_orphan_integration_policy.md` 本体、`tmp/re/TODO_re49.md`（V168 行 L581 detail）、上位20成果物の冒頭 40 行
- 検証スクリプト: `%TEMP%\opencode\v220_extract_headings.py` / `v220_extract_artifact_heads.py` / `v220_verify.py` / `v220_anchors.py`（出力: `v220_headings.txt` / `v220_artifact_heads.txt` / `v220_anchors.txt`）
- **本ファイルはドラフトのみ。docs/・GT・TODO・session-memory・既存 tmp/re ファイルへの適用は行っていない（新規作成は本 1 ファイルのみ）。**

---

## §0. 検証結果サマリ（v212 §1.3 との突き合わせで判明した重要事実）

正本 `docs/RE_EXE_REPORT.md`（1,038,603 B / 12,351 行 / **完全 CRLF** — CRLF 12,351・LF-only 0 件を実測）の見出し索引を全抽出して v212 §1.3 の節番号案と照合した結果、以下の 5 点が追加判明した。

| # | 事実 | 影響 |
|---|---|---|
| 1 | **`docs/RE_ESM_REPORT.md` は実在しない**（`docs/` 全 36 ファイルを実測確認）。`RE_ANALYSIS_ROADMAP.md` L42 / L123 は Phase 3 の**予定成果物**として言及しているだけ | v164（v212 順位14）の統合先は「未作成の予定ファイル」＝ **ESM 解禁（Phase 3 開始）まで適用不可**。V168 の N8 分（台帳2行+慣例注記）も同様。本ドラフトでは v164 を対象外とする |
| 2 | **§53 が欠番**（H2 節番号は 1–70 のうち 53 のみ不在。§52 → §54 へ直行） | §53 を再利用しないこと（再番号は正本改編にあたるため禁止）。新設は §71 以降のみ |
| 3 | **§30 の見出しが H1**（L3126 `# 30. 追加解析依頼…`）で他章の H2 規約から外れる。加えて H2「## 30.x」が 6 個並列 | 既存の表記ゆれ。本ドラフトでは触らないが、§30 近傍への追記は行わない（アンカー誤爆回避） |
| 4 | **live `tmp/re/` に `round_verify.py` / `probe_harness.py` が不在**（実体は `tmp/re/handover_20261025/scripts/` のみ生存 = v212 §2.2 の 13 件リストと一致） | 適用チェックリストの round_verify 手順は「handover 内パスで実行」または「V203 Step 6 の復元と併行」を明記する必要あり |
| 5 | `.bak` 排番の実態: `docs/RE_EXE_REPORT.md.bak15`〜`.bak20`（連番、`bak1`〜`bak14` は不在）。次番号は **bak21** | チェックリストの .bak 手順を実番号で記載できる |

§70 は「v060〜v076 の統合節」として明示された範囲（§70 ヘッダ L11845）を持ち、最終小節 (5) 残作業は L12342–12351（ファイル末尾）。**§71 以降は不在**を実測確認。

---

## §1. 成果物 → 正本節の最終マッピング表（上位20件・検証済み）

v212 §1.3 の節番号案を、正本の実際の見出し構成（上記索引）に照らして最終化する。凡例: **OK** = v212 案どおり適用可 / **変更** = v212 案から修正（理由付き）/ **据え置き** = V168 管轄。

### §1.1 本ドラフト対象（V168 非管轄）14件

| # | ファイル | v212 節番号案 | 最終マッピング（検証済み） | 検証結果・挿入アンカー |
|---|---|---|---|---|
| 1 | `b13_nonrtti_vtable_classes.md` (83KB) | §20 新小節 | **§20.5 新設**「非 RTTI クラスの vtable 同定表」 | OK。§20 は 20.1–20.4（末尾 L1690–1691「未解決（動的トレース待ち）」）。20.4 節末 L1691 と `## 21.`（L1693）の間に挿入。#9 b21 / #15 b26 と同一トピックなので **§20.5 に 3 件統合**（§20.6 は b21 用に分離する案も可） |
| 9 | `b21_speculative_backing.md` (48KB) | §20 | **§20.5 に統合**（b13 と合筆） | OK。上記と同じアンカー。D類35件の裏付け表として §20.5 内に小見出しを取る |
| 15 | `b26_nontt_class_names.md` (43KB) | §20／§23 | **§20.5 に統合**（§23 側への追記は不要） | OK。§23 はメニュー RTTI（TypeDescriptor）章であり非 RTTI Havok 系とは主題が異なる → §20 に一元化。v212 の「§20／§23」二択は §20 に一本化 |
| 2 | `v161_quest_extra_residuals.md` (79KB) | §58 + §69.5 | **§58.9 新設**（クエスト追補）+ **§69.5 に追補ブロック** | OK。§58 は 58.0–58.8（末尾 L10089–10092 証跡）。§58.8 の後に §58.9 を挿入。§69.5 は「全11件解決（V98–V108）」の表（L11825–11837）の後に「2026-10-27 追補」として追加。アンカー: L11837 表末 + L11839 `### §69.6 証跡` の前 |
| 3 | `v126_bind_crt_bootstrap.md` (66KB) | §44 新小節 or §70.17 | **§44.4 新設**（既存節優先を裁定） | 変更（择一の裁定）。§44 は 44.1–44.3（末尾 L7984–7986「§41.7 の残り…は引き続き未確定」）。44.3 節末 L7986 と `---`（L7988）の間に挿入。§44 本体が CRT 数値ヘルパ章であり .bind/CRT startup 起動系と主題が連続するため。§70.17 案は §71 新設（§2.1）へ振り替え |
| 17 | `v160_ini_log_residuals.md` (42KB) | §12 | **§12.4 新設** | OK。§12 は 12.1–12.3（末尾 L820–821「未確認」2 行）。L821 と `## 13.`（L823）の間に挿入 |
| 7 | `b23_evaluator_sizes.md` (51KB) | §9 / §51–§52 | **§51.15 新設**（§51 に一本化） | 変更（一本化）。§9.4 は「エンジン側の解析は完了」（L656）と宣言済みで追記と不整合。evaluator 仕様の正本は §51–§52 なので §51.14「残件」（L9270）の後、`## §52`（L9284）の前に §51.15 を挿入。§52 側は変更なし（§52.9 は main 反論への応答節であり関係薄） |
| 6 | `v139_b17_table2_residuals.md` (53KB) | §70.13 / §70.14 | **§70.13 に (V139) 追記行 + §70.14 (4c) 周辺に追記** | OK。§70.13（L12047）/§70.14（L12086）は既存。小追記（表への行追加・注記追加）にとどめ、大部は §70.16 (4d) から cross-reference |
| 8 | `v158_slot_opcode_map.md` (48KB) | §67 / §70.14 | **§67.10 新設**（slot–opcode 双方向マップの文書化分のみ） | OK。§67 は 67.0–67.9（末尾 L11474 監査全文行）。L11474 と `---`（L11476）の間に §67.10 を挿入。**台帳反映（H1–H7・CSV 本体）は V168 管轄のため本件には含めない**（v212 §1.3 備考どおり） |
| 10 | `v134_forwarder_residuals.md` (46KB) | §70.16 | **§70.16 に (4d) 新設**「forwarder 族残件（v134）」 | OK。§70.16 は (1)–(4c)→(5) 構成。(4c) 節末 L12340（V140 突合行）と `#### (5) 残作業`（L12342）の間に (4d) を挿入。アンカー: L12342 見出し行を assert |
| 19 | `v162_gap_residuals.md` (42KB) | §70.16 (4c) 周辺 | **§70.16 に (4e) 新設**「E8・台帳ギャップ残点（v162）」 | OK（v134 の (4d) と同様の位置に連続配置）。(4c) は「無名 gap 新实例 10 件」の台帳突合節であり v162 の gap 残点と主題が連続。(4d)/(4e) の順で挿入し、(5) はそのまま末尾に残す |
| 11 | `v190_graphics_residuals.md` (45KB) | §11 / §62 | **§62.7 新設**（主）+ **§11.7 新設**（シェーダ定数部分のみ、cross-ref 付き） | OK。§11 は 11.1–11.6（末尾 L777–778 結論）。L778 と `## 12.`（L780）の間に §11.7。§62 は 62.0–62.6（末尾 L13081–13087 移植対応表）。`---`（L13089）の前に §62.7。描画パイプライン本体（CreateDevice / inner vtable / SkyShader）は §62.7、シェーダ定数 slot38/39 は §11.7 に分割 |
| 12 | `v138_b16_alarm_residuals.md` (45KB) | §59.3 残余 | **§59.3 末尾に追記ブロック**（新小節番号なし・箇条書き追加） | OK。§59.3 の最終行 L10131「残 4 (中 2: R5・R8 / 低 2: R9・R10)」の後に追記。§59.4（L10133）の前。OnActivate 訂正 2 件は V144 で適用済み（L10125 に反映済みを実測確認）→ 残余（mask 突合・22/77 対応表・0x12 衝突解消）のみ追記 |
| 13 | `v159_renderer_residuals.md` (43KB) | §61 / §62 | **§61.7 新設**（レンダラ残差 16 件） | OK。§61 は 61.0–61.6（末尾 L13024–13025 証跡）。L13025 と `---`（L13027）の間に §61.7。v183（#18）残余と同節にまとめてもよい（§61.7 を v159+v183 合同にする案を §1.2 に記載） |
| 18 | `v183_renderer_stream_residuals.md` (42KB) | §61（ストリーミング） | **§61.7 に統合**（v159 と合同）または §61.8 分割 | OK。§61.3 ストリーミング節（L13005–13013）が土台。**§11-4(s61/s81/v129) の訂正分は V168 管轄**（v212 備考どおり）→ 本件は O1/O2 残点の裁定結果のみを §61.7/§61.8 へ |

### §1.2 V168 管轄（据え置き）6件（上位20件中）

| # | ファイル | v212 節番号案 | 本ドラフトでの扱い |
|---|---|---|---|
| 4 | `v121_gt_corrections.md` (62KB) | §41.3 残余 + GT §4.1.1 | **据え置き（V168）**。補足検証: §41.3（L7463）は「近接経路 FUN_005febf0 の適用順序」章で、表中に `(vtable+0x26c)()` 等の slot 呼出しを含む（L7469–7474 実測）→ v121 §0 の「slot を直接示す行は §17.2 / §41.3 のみ」という記述と整合。GT 側（`GT_CHEATSHEET.md` §4.1）への追記は V168 の (B) に含まれる |
| 14 | `v164_esm_gate_spec.md` (43KB) | `docs/RE_ESM_REPORT.md` | **適用不可（先に §0-1）**。統合先ファイルが未作成。ESM 解禁（Phase 3）時に新規作成するファイルへの初出として使うのが自然。N8 台帳2行+慣例注記12箇所は V168 管轄 |
| 16 | `v184a_engine_small_residuals.md` (43KB) | §70.x or §70.18 | **据え置き（§4 訂正12件は V168）+ 残余のみ §71.2 へ**（§2.1 の裁定）。v184 は 19 項目中 18 解明（音響7+入力6+s81残6）だが、既存節（§56.2/§60 系）への訂正は V168 の (B)② が担当するため、本ドラフトは「残余+新規残点10件」を §71.2 に束ねる |
| 20 | `v177_gt_slot_residuals2.md` (42KB) | GT §4.1.1 / §2 + docs §41.3 | **据え置き（V168）**。GT ドラフト4点は V168 (B)② に含まれる（TODO L581 追記②と一致） |
| 5 | `v157_runtime_residuals.md` (53KB) | 新設 §70.17 | **§71.1 新設へ変更**（§2.1 の裁定。下記） |
| 16(v184) | （上記と重複表記のため除外） | — | — |

※上表のうち v157/v184 の「新設 §70.17/§70.18」案は §2.1 で **§71 新設へ統一**する。

### §1.3 §70.17 以降・§71 新設の可否裁定

**裁定: 「新設 §70.x」は採用せず、新トップレベル節 `§71` を新設して v9x–v20x 期の残差束を収める。**

理由（実測に基づく）:
1. §70 ヘッダ（L11845）は「opencode 解析ノート **v060〜v076** の統合」と範囲を明示している。v157（v13x–v15x 系残点）や v184（v18x）を §70.17/§70.18 に置くと節の範囲宣言と矛盾し、将来の「v076 以前の追補」と混同される。
2. §53 欠番（§0-2）があるため、番号の再利用・詰め替えは行わない。新設は末尾追加のみが安全。
3. §71 は「v9x–v20x 残差統合」の受け皿として、バッチごとに §71.1 / §71.2 … と増設できる。v212 §3 の「§71 新設（v9x–v20x 統合節）」案と一致する。

§71 の初期構成案（本ドラフトで確定する範囲）:

| 小節 | 内容 | 出典成果物 |
|---|---|---|
| `## §71 v9x–v20x 解析ノートの残差統合（2026-11-）` | 節趣旨（§70 が v060–v076 専用であるための受け皿）と対象バッチの一覧 | 新設 |
| `### §71.1 opcode 実行時残差束` | executor arg8/arg9・Begin ペイロード・%変数バイト列・flagA 等 8 点 | `v157_runtime_residuals.md` |
| `### §71.2 音響・入力・CRT・I/O 少数残件束` | F2 音響7 + O4 入力6 + s81 残6 = 19 項目（18 解明+1 部分）+ 新規残点10 | `v184a_engine_small_residuals.md`（残余分） |
| （以降の追加枠） | v13x–v19x 期の残差（v162 の大部は §70.16 (4e) に置くため、§71 側は v184/v157 のみを初期配置） | — |

§71 ヘッダは `## §71 …`（H2）とし、L12351（現行ファイル末尾行「(未確定): `adjacent` 拡張時…」）の後に CRLF 付きで追加する。

---

## §2. 追記文面サンプル（上位5件）

以下は各成果物の §0 サマリ（判定表）から自然に書いた「追記見出し案 + 本文冒頭」のサンプル。適用時にそのまま貼れる形（正本の表記規約 [確定]/[推定]、`tmp\re\` 表記、`FUN_00xxxxxx` 形式に合わせる）。

### サンプル1: b13 → §20.5（+ b21 / b26 を合筆）

```markdown
### 20.5 非 RTTI クラスの vtable 同定表（b13/b21/b26 統合・2026-10-25/26 追記）

§20.1–20.4 の全体スキャンは RTTI（COL 検証可能）な vtable 1,715 本を対象としたが、
`u32[block-4]` が有効な CompleteObjectLocator を指さない残りは本節で扱う。

- **真の非 RTTI vtable = 142 ブロック / 1,934 スロット**（vptr_hits 148/1,944 のうち 3 ブロック
  7 スロットは文字列データの誤検出〔log/gte・tan/cos/sin・pow/exp、書込は [ebp-0x24)]）。142 件は
  全スロットが命令開始で、近傍 RTTI vtable が hk*/bhk* 系であることが 142/142。クラス名同定 51 件
  （レジストリ 45 + vtable 直後文字列 6）は RTTI 索引と重複 0 → **全 142 件が Havok（hk/hkp/bhk）系、
  Gamebryo/その他 0** [確定]。
- 二次 vtable **234/234 本で親子復元**（BCD.mdisp == COL.offset、欠落 0）。CHD {sig, flags, n, pba} /
  BCD {pTD, depth, mdisp, pdisp, attrs}(20B) の実測レイアウト、depth = 推定基底数が 7,060/7,060 一致、
  pdisp = -1 が 9,004/9,007 [確定]。上位基底は TESFullName 30 / TESModel 24 / TESScriptableForm 22。
- TD 65 型は「階層の base としてのみ出現し .text 参照ゼロ」61 / 参照あり 3 / 階層外参照 1
  （TESTerrainLODQuadRoot、到達不能ブロック 3 箇所）。非0 mdisp 9 クラスの ctor を実査し該当位置への
  vptr 書込皆無 = **非多態 base**。NiProperty は自身の vftable 発行なし（抽象・未インスタンス）で
  vtable 検出の取りこぼしではない [確定]。
- D類 35 件（b21）: ESM SCDA 実在（2,393 スクリプト/65,628 命令/141 distinct）+ 頻度 + デコンパイル本文の
  3 軸で裏取り。[確定]/[準確定]/[推定] を区分。
- 非 RTTI 未命名 91 ブロック（b26）: [reg+disp] のみ 17 ブロックを全数解析し 8/17 をクラス名同定
  （collision filter 4 + hkCharacterProxy + visual debugger viewer 3）。CHD bit0x1 = 「階層が単純
  チェーンでない（多重継承）」が 1,482/1,482 EXACT [確定]。
証跡: `tmp\re\b13_nonrtti_vtable_classes.md` / `b21_speculative_backing.md` / `b26_nontt_class_names.md`
```

（挿入位置: L1691「- これらの vtable の各スロット実装が…」の後、`## 21.` の前）

### サンプル2: v161 → §58.9 + §69.5 追補

```markdown
### §58.9 クエスト/Script/extra 残点 16 点の裁定（v161 追補・2026-10-27）

§58.2 の残 8 件（R1–R8）とは別系統の、v141/v139/v142 系残点 16 点を v161 で裁定した [確定]。

- **SysWindow** = `0xB3A6E0` 単一トン（size 0x134・非多相）。ctor に vtable ストアが無いのは
  構造上の必然で RTTI は不要（§23.5 の対応表には影響しない）。
- **bit14 名称の最終確定**: save 除外判定では**ない**（[0xB06150] 参照 6 件に save 系 0、読手 62 件に
  save/writ 系 0 を独立再計測）。名称 = **「管理外/一時（unmanaged / not-in-world）」**。`Deleted` 説・
  `save gate` 説はともに棄却。
- `FUN_004dc270`（選択→フォーム解決）: 鎖(+0x1C) を後ろから走査 → スロット1列に `0xB35ACC` を含む
  要素 1 つ → +0xC を GetBaseForm 検証、formType `0x22`(AMMO) のときだけ再帰。
  `x == [player+0x5D0]` なら player を返す。
- Script 残フィールド: `+0x2C` = ソース文字列 / `+0x30` = バイト列（長さ +0x20）/ `+0x34..+0x3C` =
  quest delay 浮動小数（`fQuestDelayTime`）/ `+0x40`・`+0x44` = 参照オブジェクトリスト
  （**+0x44 は BaseExtraList でない**）。
- extra 0x12 の `+0xC` 初回書手 = `FUN_0041f090`（19 呼出し）+ ctor `FUN_00429f20`、値は
  `TESScriptableForm+0x4`（Script*）。RTTI TD 名解決不能 57 件は**台帳欠落 0 件**（100B キャップ由来の誤認）。
証跡: `tmp\re\v161_quest_extra_residuals.md`
```

§69.5 側への追補（L11837 表末の後）:

```markdown
**追補（2026-10-27, v161）**: 上記とは別系統の quest/Script/extra 残点 16 点を裁定（§58.9 に統合）。
`Script+0x34..+0x3C` = quest delay 浮動小数（slot5 リセット / slot27 使用）と `+0x44` の非 BaseExtraList
性は本件の新確定。RTTI TD 欠落疑い 57 件は欠落なしと訂正。
```

### サンプル3: v126 → §44.4

```markdown
### 44.4 .bind 複号ブートストラップと CRT startup 接続（v126 追補・2026-10-26）

AddressOfEntryPoint（RVA 0x7AF2ED → VA 0xBAF2ED、`.bind` セクション内）は暗号化ブートストラップ
であり、E8/E9/imm32/TLS/ポインタテーブルを使わない **レジスタ経由の tail-jump**
（`0xBB097D: jmp eax`）で CRT startup へ接続する [確定]。

- eax = 手動マッピングした **steamdrm.dll export `start()` の戻り値**。その値は暗号化ヘッダ
  `0xC03168+0x318` に格納された `0x0098787C`（= エントリスタブ。`call __security_init_cookie
  (0x997BE3); jmp 0x98769C`）。全探索で 0 件だった理由はこの経路の形式にある。
- **WinMainCRTStartup 本体 = `0x98769C`**。prologue は `6A 60 / 68 D8 FA AF 00 / E8 … call 0x98C5A0`
  （= `__SEH_prolog(0x60, 0xAFFAD8)`）形で `55 8B EC` が無い理由を解消（§44.1 の CRT ヘルパ帯と同系統）。
- §70.10 の初期化配列 `0xA28860..0xA2D184`（4,681 スロット全数 .text）を走査するのは
  `0x981C6B` のインラインループ（`0x981CC5..0x981CD4`、範囲 `[0xA283D0, 0xA2F77C)`）。
  `0x981F78` = `_onexit`（登録本体・SEH prolog）、`0x981FB4` = `atexit` ラッパ（成功 0 / 失敗 -1）。
  → §35.5 で確定した atexit 対応表との接続点がここにある（V144 適用済み訂正の残余にあたる）。
- 一部残点: `0x981C6B` 第1引数 = `ebx = 1`（`0x987769: xor ebx,ebx; inc ebx`）→ `[0xAA3E84] =
  0x982897`（FP 精度初期化フック）へ転送。`[0xBABC18]` は全セクションで書手 0 件・初期値 0（起動時
  未呼出し、呼び出し形 `cb(0,2,0)`）。正体は残点 [未解明]。
証跡: `tmp\re\v126_bind_crt_bootstrap.md`
```

（挿入位置: L7986「…は引き続き未確定。」の後、`---` の前）

### サンプル4: v157 → §71.1（新設節の冒頭）

```markdown
## §71 v9x–v20x 解析ノートの残差統合（2026-11-）

§70 が v060〜v076 統合節（範囲宣言 L11845）であるのに対し、v9x–v20x 期ノートの残差は
既存節への個別追記では出所が散逸するため本節を新設する。バッチごとに §71.1 以降を増設し、
各小節は「出典成果物 + 裁定サマリ + 証跡」の 3 構成とする。

### §71.1 opcode 実行時残差束（v157・2026-10-27）

v131/v132/v134 の残点 8 件（N-a..N-i / P-a..P-e / i）を裁定した [確定]。

- executor の **arg8≠0 tail 経路（0x51717F–0x517293）は v1.2.0416 で完全到達不能（デッドコード）**。
  E8 呼出し 2 件とも arg8=0、imm32 参照 0 件。「メッセージ系コマンドの tail を別パスで評価する機構」
  の設計残骸。
- **arg9 = 0 / 1 の意味論**: 0（caller1 `0x517330`）= 全文実行パス（Begin ブロック＋通常文）。
  1（caller2 `0x517640`）= イベントディスパッチパス（opcode≠0x10 は即 return、Begin ブロックのみ）。
  上位 caller は `0x517810`（8 引数「RunScript」→ caller1）と `0x517950`（3 引数「FireEvent」→ caller2）。
- **%変数バイト列は emit ⇔ consume がバイトレベルで対**: emit（FUN_004FEF80）`'G' → [0x47][u16 id]`
  （3B）/ 非 'G' → `[0x72][u16 id][type-char][u16 val]`（6B）、consume（0x4FAB20）は同形式を逆順読取。
- **flagA(+0x10 下位) = "requires reference" の執行時裏付け**: ebx = arg3 = ref 解決結果。
  flagA=1 かつ ebx==NULL なら "Null for a required ref pointer." / "Function '%s' requires a
  reference."。b03 の裁定に完全一致。
- entry+0x24 列は実行時・コンパイル時の消費者皆無 = **デッドカラム**（v094 アンカー 0x60D90F/0x7BF16A は
  両方バイト重なり偽陽性）。0x50D020 のループカウンタ = argdesc "Amount"（FAE80 出力スロット A）。
証跡: `tmp\re\v157_runtime_residuals.md`
```

（挿入位置: L12351 末尾の後。ファイル末尾 CRLF を維持して追加）

### サンプル5: b23 → §51.15

```markdown
### §51.15 evaluator 関数サイズの正典（b23 再決定・2026-10-27）

§51.1（演算子トークン）で同定した evaluator 群のうち、`cache/opcode_table.json` の
**cond(+0x20) != 0 = 169 行（166 ユニーク VA）**の `size` 列は、Ghidra 台帳の関数境界
（= 隣接 evaluator を含む統合境界）由来の系統的過大値だった。`ret` + `int3` パディング規則で
全 169 行を再決定した [確定]。

- **修正 165/166 VA**（方向: 過大 165 / 過小 0）。**最大誤差 1,799 B**（IsSpellTarget 0x4F5730:
  1904 → 105）。新 size 範囲 14–774 B（旧 16–1,904 B）。
- 終端判定: p1 = 最初の `ret` 直後 CC ラン ≥2（134 件）/ p2 = jump table 密着型（25 件）/
  p3 = thunk jmp 型（7 件）。失敗 0。
- **GetLocked（0x4F4760）正しい size = 75 B**（ret@0x4F47AA、CC×5）。b06 の 400 B は GetLockLevel 〜
  GetItemCount への到達距離。b10 §11-7 の「実体 43 B」は再現不能（43 相当の境界が存在しない）。
- **b06 §3.3 表の size 列は今後再利用禁止**。移植実装では本節の新 size を正とする。
証跡: `tmp\re\b23_evaluator_sizes.md`（§3 に全 169 件表）
```

（挿入位置: §51.14「残件（次節以降）」L9270 節の後、`## §52` L9284 の前。§51.14 の最終行をアンカーとする）

---

## §3. 適用順序と工数見積（V168 と競合しない適用経路）

### §3.1 V168 重複チェック（適用対象の排他確認）

V168（TODO L581）が docs/GT/台帳へ反映する対象と本ドラフト 66 件の重複を、V168 detail の (A)(B)①②③ に対応させて実測した。

| V168 の反映対象 | 編集先 | 本ドラフトとの重複 | 経路 |
|---|---|---|---|
| (B) v171 GT §4.1.1→確定4行 + **docs §41.3 訂正4行** | `GT_CHEATSHEET.md` / `RE_EXE_REPORT.md` §41.3 | v121/v177（本ドラフトでは据え置き） | 排他 ✓ |
| (B) v166 R4（0x980EA4 訂正） | GT/docs 該当行 | 本ドラフト 14件に該当節なし | 排他 ✓ |
| (B) v177 GT ドラフト4点 | GT | 据え置き | 排他 ✓ |
| (B) v184 §4 訂正12件 | docs §4 + s60 系反映 | v184 残余は §71.2（新設節のみ） | 排他 ✓（節が別） |
| (B) v183 §11-4(s61/s81/v129) | docs §61/§11 周辺の訂正行 | v183 残余は §61.7（新設小節のみ）、v190 は §62.7/§11.7 | **要注意**: 同一章（§11/§61）内で V168 は既存行の訂正、本ドラフトは新設小節の追加 → 章は共有するが行単位の衝突なし。serial は必ず V168 連番+1 以降とする |
| (B) v187 N1 / v188 R-6 / v186 誤帰属3件 | GT/docs 訂正 | 本ドラフト 14件に該当なし | 排他 ✓ |
| (B) v181 ESM 統合 / v182 アセット統合 docs 転記 | docs（新設見出し想定） | 本ドラフト 14件に該当なし（v164 は対象外） | 排他 ✓ |
| (A) 台帳 H1–H7（v170 CSV 10,870 + v174 1,199） | 台帳 CSV 本体（func_list 相当） | 本ドラフトは台帳に一切触れない。§67.10 は docs 文書化のみ | 排他 ✓ |
| (B) v164 N8（台帳2行+慣例注記12箇所） | GT/docs + 台帳 | v164 本体は対象外（RE_ESM_REPORT 未作成） | 排他 ✓ |

結論: **本ドラフト 14 件は V168 の反映対象と行単位で重複しない**（唯一の共有は §11/§61 章。ここでも V168=既存行訂正 / 本ドラフト=新設小節で分離）。v121・v164・v177・v184・v183 の訂正分・v158 台帳分は V168 管轄のまま据え置く。

### §3.2 適用順序（serial 連番を V168 以降で確保）

| Step | バッチ | 内容（マッピング順） | 規模 | 承認 |
|---|---|---|---|---|
| 0 | 前提 | V168 の適用状況確認。適用済み → 本バッチ serial は自由。未適用 → V168 serial+1 以降を確保し、**V168 適用後**に実施（§11/§61 の行ズレ回避） | 0.02人日 | 親セッション判断 |
| 1 | バッチA（既存節・新設小節） | §20.5（b13+b21+b26 合筆）→ §51.15（b23）→ §44.4（v126）→ §12.4（v160） | 0.15人日 | **要承認**（docs 編集） |
| 2 | バッチB（Wave 節追記） | §58.9 + §69.5 追補（v161）→ §59.3 追記（v138）→ §61.7（v159+v183 残余）→ §62.7 + §11.7（v190） | 0.20人日 | 要承認 |
| 3 | バッチC（§70 拡張） | §70.16 (4d)（v134）→ (4e)（v162）→ §70.13/§70.14 追記（v139）→ §67.10（v158 文書化分） | 0.15人日 | 要承認 |
| 4 | バッチD（§71 新設） | `## §71` ヘッダ + §71.1（v157）+ §71.2（v184 残余） | 0.13人日 | 要承認 |
| 5 | 検証 | アンカー assert・CRLF 検査・見出し索引再抽出の差分・round_verify・適用ログ | 0.10人日 | 不要（自動） |

合計: 約 **0.75人日**（v212 §3 の「0.7人日・1バッチ 20–30件、2–3 バッチ分割」の枠内。本ドラフトは 14 件分 4 バッチ = 1 バッチあたり 3–5 件で、1 件あたり約 0.05 人日 = 文面サンプル整備済みの想定）。対象外の残り約 52 件（V168 14件を除く (a) 66 件のうち上位20件に含まれない 46件 + 上位20件中の V168 据え置き分）は本ドラフトの対象外であり、§71 追加バッチとして別途起票する（1 バッチ 15–20 件で 2–3 バッチ）。

---

## §4. 適用チェックリスト（docs 編集時の手順）

適用は親セッションの承認後に、**バッチ A → B → C → D の順**で以下を各バッチ実行する。

1. **事前確認**
   - [ ] V168 の適用状況を TODO L581 で確認（`[x]` 完了済みか）。未完了なら Step 0 のとおり後ろ倒し
   - [ ] `docs/RE_EXE_REPORT.md` の現在の行数・サイズを記録（本ドラフト時点: 12,351 行 / 1,038,603 B）
   - [ ] `tmp/re/handover_20261025/scripts/probe_harness.py` が実行可能か確認（`selftest` → 4/4 PASS）。不可なら V203 Step 6 の復元を先行（要承認）
2. **.bak 排番**
   - [ ] 編集直前に `Copy-Item docs\RE_EXE_REPORT.md docs\RE_EXE_REPORT.md.bak21`（現行最大 .bak20 の次番号。1 バッチ = 1 .bak。以降 bak22, bak23, bak24 を各バッチに割当）
   - [ ] .bak 作成は編集スクリプトの先頭で必ず実行（途中失敗時の復旧点）
3. **編集（Python スクリプト / `%TEMP%\opencode\vXXX_apply_*.py`）**
   - [ ] ファイルは bytes または `newline=''` で開く。**CRLF 維持**（実測: CRLF 12,351 / LF-only 0 件。`\n` での書込禁止、追加行は `\r\n` 明示）
   - [ ] **アンカー assert**: 各挿入位置で「直前アンカー行」の単一一致を assert してから挿入する。使用アンカーは §1 表の行番号（例: §20.5 = L1691 の本文 + 次行 `## 21.`、§44.4 = L7986 + 次行 `---`、§71 = L12351 ファイル末尾）。複数一致・0 一致なら**中断して親へ報告**（正本改編での行ずれ）
   - [ ] 見出しレベルは周辺に合わせる（§44 冒頭は `## §44` だが小節は `### 44.x`。§58 系は `### §58.x`。§71 ヘッダのみ `## §71`）
4. **検証**
   - [ ] `python "%TEMP%\opencode\probe_harness.py" selftest` → 4/4 PASS（適用後）
   - [ ] `round_verify`: live に実体がないため `tmp\re\handover_20261025\scripts\round_verify.py` を直接実行、または probe_harness 復元と併せて round_verify.py も `tmp\re/` へ復元（V203 Step 6 同様に要承認）してから実行。**ALL OK** を記録
   - [ ] 見出し索引の再抽出（`v220_extract_headings.py` 相当）→ 追加した節が想定行に出現し、既存節番号（§1–§70、欠番 §53 を含む構成）が変化していないことを diff 確認
   - [ ] CRLF 再検査（LF-only 0 件を維持）
   - [ ] 行数増分がバッチ計画どおりか（例: バッチA ≈ +60 行）
5. **記録**
   - [ ] 適用ログを TODO detail に追記（V168 の形式に合わせる）: 追加節番号・.bak 名・行番号・verify 結果・serial
   - [ ] 成果物ファイルの冒頭に「正本反映: §XX.X（YYYY-MM-DD、serial NNN）」の 1 行を追記（tmp/re 配下のため軽承認可）
6. **禁止事項の再確認**
   - [ ] ESM 再スキャンなし / git 不使用 / `GT_CHEATSHEET.md` 触らない（V168 管轄）/ session-memory・plan 不変 / 既存 tmp/re 上書きなし（v220 系の新規と、対象成果物冒頭 1 行追記のみ）

---

## §5. 制約・既知の限界

- 本ドラフトのマッピング検証は**見出し構成と冒頭 40 行の実読**に基づく。上位20件の本文後半（表データ・詳細論証）は未読のため、適用時に「成果物の要点を正本の表記規約へ正規化する」作業が別途必要（文面サンプル 5 件は例外で §0 サマリから十分な密度で作成済み）。
- v121/v164/v177/v183/v184 の「V168 据え置き」判定は v212 §1.3・§4 および TODO L581 detail に依拠する [推定]。V168 が別経路で解消した場合、残余分のみ本ドラフト側へ繰り上げる。
- §61.7 の v159/v183 合同案は適用時に分割可能（§61.7 = v159 / §61.8 = v183 とする改案）。行数が 40 行を超える場合は分割を推奨。
- §71 の初期構成は v157/v184 の 2 小節のみ。残り約 52 件の統合は本ドラフトのスコープ外で、別途起票が前提。
- 本ファイルは新規作成のみ。docs・GT・TODO・session-memory・handover・既存 tmp/re への書き込みは行っていない（スクリプトは `%TEMP%\opencode/`）。

— 以上。承認後、親セッションが Step 0 → バッチ A–D の順で適用すること。
