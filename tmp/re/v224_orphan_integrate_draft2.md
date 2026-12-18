id: v224
title: v224 — 孤児統合ドラフト第2批（V168非管轄 残り52件の節マッピング検証＋追記文面＋工数再見積）
claim: 本批でも v220 の裁定を踏襲する:
status: confirmed
kind: 確定
targets: 0x5072B0, 0x154, 0x108, 0x250, 0x254, 0x36C, 0x40D800, 0x40EB00, 0x40F3EA, 0x4B3750, 0x5071D0, 0x5E0
evidence: 確定
created: 2026-11-01
split: none
claims:
  - {target: 0x5071D0, status: hypothesis, text: "| 22 | `b20_impl_5071d0.md` | 41,353 | **§67.6.1「台帳 impl とデコンパイル本文の突合可否」（L11409）への追記ブロック** | 検証済。idx496 `0x5071D0` impl 本文解析＋隣接 `0x5072B0`（§67.9 既載 GetButtonPressed）の同ギャップ確認。GT §2 ラベル欠落行への追加（0x5072B0）は **GT 管轄外のため本批には含めない**（別途軽承認） |"}
  - {target: 0x40EB00, status: hypothesis, text: "| 23 | `v128_winmain_tail.md` | 41,251 | **§64.6 新設**「WinMain 後半（0x40EB00–0x40F3EA）の初期化順序とフレームループ」 | 検証済。§64 は 64.0–64.5（証跡 L10529–10532）。§64.5 証跡節の後に §64.6 を追加（章末追加・v090 の CFG 数値 1,536/1,445 と一致を確認） |"}
  - {target: 0x36C, status: hypothesis, text: "| 26 | `v163_gt_slot_semantics.md` | 39,341 | **§17.12 新設**「slot メソッド語義の確定群（b14/b22/b27/v163 統合）」 | 検証済。§17.11 の後（L1495–1593 群の末尾・`## 18.` L1595 の前）に挿入。slot +8=CopyFormAttrs 確定・GetFormID 否定・0x36C=状態。**GT §4.1.1 への反映は V168 後の別枠**（本批は docs 分のみ） |"}
  - {target: 0xB07AD8, status: hypothesis, text: "| 27 | `v130_ini_residuals.md` | 38,766 | **§12.5 新設**「INI ノード機構の残点 6 件（v130）」 | 検証済。v220 の §12.4（v160）の直後。型判定 2 段ディスパッチ復元・lpDefault・動的ノード 2 個（ノード総数 637）・0xB07AD8 死蔵・path +0x108 衝突・s60 差 20 解消 |"}
  - {target: 0x980000, status: hypothesis, text: "| 30 | `v156_tail_band_identity.md` | 36,297 | **§70.16 に (4g) 新設**「tail 帯域（0x980000+）Cat-3 の正体同定（v156）」 | 検証済。tail 6,874 の 99.1% を 4 系統分類（EH funclet 665 / GameSetting 初期化 832 / XCU スタブ 3,166+1,498）。`v127_labelless_cat3.md`（#52）が土台・`v132_exception_dispatcher.md`（#40）は EH 系で近接 → (4g) 内に小見出しで合筆案 |"}
  - {target: 0xEC, status: hypothesis, text: "| 31 | `b27_slot_residuals.md` | 34,704 | **§17.12 に統合**（b14/b22/v163 と合同） | 検証済。+0xEC スケール/一時ノード（b14 の +0x154 行誤りを訂正）・0x5E33B0 this+0xB0=死亡状態・+0x250/+0x254 crime getter/setter・castType 0=82.4% |"}
  - {target: 0x980EA4, status: hypothesis, text: "| 40 | `v132_exception_dispatcher.md` | 30,701 | §70.16 (4g) に小見出しで合筆（EH 帯） | [案] v156 の EH funclet 帯（0x980EA4 周辺）と直結の可能性。要実読で (4g-2) とするか §71 へ振り分け |"}
  - {target: 0x4000E0, status: hypothesis, text: "| 209 | V209 | INI/文書整備束第3（v218: §43 訂正ドラフト5件・registries 補遺等） | **[x] 完了 (2026-11-01)**。成果物 `v218_ini_docs_bundle3.md`。docs への適用は未実施（承認待ち） | **順序依存（軽）**。§43 訂正（fGlobalTimeMultiplier:General の再分類・CALL 0x4000E0→0x4040E0 誤記）は §12 系（本批 v130/v173 INI 分）と**章が別で行衝突なし**。ただし v218 (3)「未参照17件の INI 読込パス＝v051/v160 系と接続」は v173 の INI 残点と論理的に関連 → **v218 docs 訂正の後に本批バッチE を適用**する推奨順 |"}
  - {target: 0x5072B0, status: hypothesis, text: "| GT §4.1.1 / §2 | v171 確定4行・v177 ドラフト4点・v166 R4・v164 N8 | v163 の GT 反映部分・b20 の GT §2 追加（0x5072B0） | **本批は GT 非編集**。docs 分のみ適用し、GT 反映分は V168 完了後の別枠（再起票） |"}
  - {target: 0x51755E, status: hypothesis, text: "caller1 0x51755E が PC へ加算してブロック全体を飛ばす。上位 consumer なし＝v157「行番号」説を否定。"}
  - {target: 0x24, status: hypothesis, text: "- **+0x24 列デッドカラムの理由**: オペコード表領域（0xB0AF48..0xB0F2E8）は実行時書手 0 件の"}
  - {target: 0x24, status: hypothesis, text: "PE 静的データで、+0x24 は予約/区分列（+0x25 のみが executor 0x517295 で消費）。"}
  - {target: 0x517810, status: hypothesis, text: "- **RunScript ラッパー（0x517810）8 引数は caller1 へ恒等写像**（W8=float パラメータ）。"}
  - {target: 0x14, status: hypothesis, text: "再入管理は [frame+0x14] の非 0 チェックで第 2 フレームを new。"}
  - {target: 0x3D, status: hypothesis, text: "- **type0x3D の本命用途 = crime gold**（writer 0x4269E0）。IsSneaking/IsRunning は extra 非使用で"}
  - {target: 0x4F5200, status: hypothesis, text: "v158 の 4 opcode 帰属は誤りと訂正。帯 0x4F5200-0x4F6100 は 34 独立関数だが台帳 5 件＝"}
  - {target: 0x5071D0, status: hypothesis, text: "**追記（2026-10-25/26, V116/b20）**: idx496 impl `0x5071D0`（EssentialDeathReload）は"}
  - {target: 0x4FAE80, status: hypothesis, text: "「`0x4FAE80` 8引数デコード → `FUN_00579C10`（message_menu.xml ダイアログ）→ 成功=1」の正当な impl [確定]。"}
  - {target: 0x65DC00, status: hypothesis, text: "分岐A callback `0x65DC00` = load_menu を開く（=リロード）、分岐B `0x662ED0` = グローバル +1 フラグ設定"}
  - {target: 0xB33398, status: hypothesis, text: "（`[0xB33398]`）。ボタン結果チャネル（0xB09E24）は経由しない（MessageBox 系との差異）。"}
  - {target: 0x5072B0, status: hypothesis, text: "隣接 `0x5072B0` = GetButtonPressed impl（§67.9 既載）も同一の decompiled ギャップ"}
  - {target: 0x5071C6, status: hypothesis, text: "（`0x5071C6..0x50731F`・int3 境界で両側確定）。GT §2 ラベル欠落行への `0x5072B0` 追加は別途（GT 管轄）。"}
  - {target: 0x40EB00, status: hypothesis, text: "### §64.6 WinMain 後半（0x40EB00–0x40F3EA）の初期化順序とフレームループ（v128・2026-10-26）"}
  - {target: 0x40EAAC, status: hypothesis, text: "RT 群生成（0x40EAAC）以降の到達可能 call 列 32 項を台帳同定で確定した [確定]。"}
  - {target: 0x40E2C6, status: hypothesis, text: "- 早期 return 3 本（0x40E2C6 / 0x40E37B / 0x40E3AC）の到達不能レンジ（151B / 187B）と"}
  - {target: 0x40F270, status: hypothesis, text: "- `0x40F270 call 0x40D800`（= §64.4 PerFrameUpdate）が 1 フレーム処理の唯一経路。"}
  - {target: 0xB3341C, status: hypothesis, text: "one-shot フラグ `[0xB3341C]` が初回ブロック実行を駆動。終了経路は `0x40F488..0x40F61D`"}
  - {target: 0x497B50, status: hypothesis, text: "（`0x497B50(1)` → `FUN_00747BE0` → epilog）。"}
  - {target: 0x40DF80, status: hypothesis, text: "- 台帳 gap 3 箇所: WinMain 本体（`0x40DF80`、5,816B）、`0x40D800`、`0x6632A0`（ret+int3 分離）。"}
  - {target: 0x40EBB9, status: hypothesis, text: "- 開始セル解決（0x40EBB9–0x40EE78）は INI 由来 4 文字列の長さ判定で、既定は全て共有空文字"}
  - {target: 0xA2F7EC, status: hypothesis, text: "0xA2F7EC ためエラー系は不発。"}
  - {target: 0x45D4, status: hypothesis, text: "0x45D4xx / 0x498A84 は head（0x40E710）以降の安全系。追加 cookie abort なし。"}
  - {target: 0x4A8040, status: hypothesis, text: "- ESM GMST 適用経路: slot9 `0x4A8040` は lookup のみ（未命中 insert なし）→ キー集合 2,304 は"}
  - {target: 0x5E0, status: hypothesis, text: "### §62.9 シェーダ factory 28 クラス表と +0x5E0 flags（v129・2026-10-26）"}
  - {target: 007B4290, status: hypothesis, text: "`FUN_007B4290`（27 ケース・ジャンプテーブル 0x7B44A8）の factory→ctor→vtable(RTTI) を"}
  - {target: 0xB42F48, status: hypothesis, text: "`[0xB42F48] >= 2`（Lighting30 は `[0xB42EA5]`）の gate で系統分岐し、clear path でも NULL 化しない。"}
  - {target: 0xB43070, status: hypothesis, text: "HDR は `[0xB43070]`。SpeedTreeBranch は arg0=1 を自再帰で先行確保。"}
  - {target: 0x5E0, status: hypothesis, text: "- レンダラ +0x5E0 フラグ集合・`[state+0xFF8]` の語義も併せて確定（§62.7（v190）の"}
  - {target: 0x46B800, status: hypothesis, text: "- **slot +8 は GetFormID ではなくフォーム属性同期ヘルパ `CopyFormAttrs`（0x46B800, ret 4）**。"}
  - {target: 0xB4, status: hypothesis, text: "コピー/比較警告（+0xB4/+0xB8）・`IsDifferent`（+0x0C）と同一ブロック。呼出し 843 は全クラス第 3"}
  - {target: 0xC, status: hypothesis, text: "- **GetFormID は仮想関数ではない**（formID = TESForm+0xC の直接フィールド）。文字列化は"}
  - {target: 0x47E190, status: hypothesis, text: "未登録関数 `0x47E190`（FormIDToString 警告の唯一参照先）。"}
  - {target: 0x36C, status: hypothesis, text: "- `0x36C` は**状態**（ゲート値 {0,4,9} が書込値に実在）で「種別」説を否定。`0x2D0`（Actor 版"}
  - {target: 0x5E4440, status: hypothesis, text: "`0x5E4440`）はアイテム使用系アクションの起動（TESObjectBOOK 実測・イベントマスク 4 送出）。"}
  - {target: 0xF8, status: hypothesis, text: "`0xF8` = EDL extra 0x14 保存セッター／`0x188` = REFR 述語 vs Process 時間積算の二重意味／"}
  - {target: 0x2E4, status: hypothesis, text: "`0x2E4` = process byte +0x11C 状態取得＋Actor float 更新。"}
  - {target: 004A78D0, status: hypothesis, text: "- 型判定 `FUN_004A78D0`（name[0]−'S' → byte 表 0x4A7954 → jump 表 0x4A792C）の 2 段ディスパッチを"}
  - {target: 0x404850, status: hypothesis, text: "- 動的ノード 2 個（0x404850 / 0x444060、各 1 回 once-guard）はヒープではなく **.bss 静的**"}
  - {target: 0x80, status: hypothesis, text: "（`fAlpha:Water`=0.5 / `uSurfaceTextureSize:Water`=0x80）。実行時ノード総数 = 637。"}
  - {target: 0xB07AD8, status: hypothesis, text: "- `0xB07AD8` = `.?AVLipSynchroSettingCollection@@` 静的インスタンス（登録ノード 0・"}
  - {target: 0x108, status: hypothesis, text: "- path バッファ +0x108 は**衝突可**（全コピー 8 箇所が境界検査なし。フルパス ≥264B で head(+0x10C) 破壊、トリガーは folder ≥243 文字）。"}
  - {target: 0x700A9A, status: hypothesis, text: "call-origin 150（known 147 + unknown 3）/ 未知帯 0x700A9A–0x700F06（IAT 3 件）/ 抑制率 −79.9%。"}
  - {target: 0x980000, status: hypothesis, text: "#### (4g) tail 帯域（0x980000+）Cat-3 の正体同定（V156・2026-10-27）"}
  - {target: 0x9A9D50, status: hypothesis, text: "- **[0x9A9D50, 0x9D8020) 189KB = MSVC C++ 例外処理 funclet 帯（665/665）**。参照先は全て .rdata の"}
  - {target: 0x19930522, status: hypothesis, text: "EH 構造体で、参照 site 隣接に magic `0x19930522`。共通 tail-jmp 先 `0x980EA4` ="}
  - {target: 0x52, status: hypothesis, text: "`_UnwindNestedFrames+0x52`（CRT EH ランタイム内部）。**「D3DX 関数群」説は否定**"}
  - {target: 0x9E, status: hypothesis, text: "- 0x9E/0x9F 帯 = **GameSetting 初期化関数帯**（832、x87 695）。0xA0–0xA2 帯 ="}
  - {target: 0xA2EFF0, status: hypothesis, text: "pushcall の文字列 = NiRTTI/Havok クラス名＝起動時登録）。XCU テーブル 0xA2EFF0 267 のうち"}
  - {target: 0xEC, status: hypothesis, text: "**§17.12 追記（2026-10-26, V124/b27）**: slot `+0xEC`（`0x4B3750`）は「スケール検証/適用＋"}
  - {target: 0x154, status: hypothesis, text: "<model path>, scale×K)` の key 構築。**b14 §1.2 の「+0x154 も 0x4B3750」は全 vtable 実測で誤り**"}
  - {target: 0xEC, status: hypothesis, text: "（TESForm 系 30 クラスの登録は +0xEC のみ。唯一 range 内の TESGrass +0x154 = `0x4AED00`）。"}
  - {target: 0x5E33B0, status: hypothesis, text: "`0x5E33B0` の `this+0xB0` = **死亡状態**（1=死亡中 / 2=死亡済 / 6=擬似死亡、遷移 1→setter(2) を実測）。"}
  - {target: 0x60FBC0, status: hypothesis, text: "`0x60FBC0` / `0x60FC20` = **crime getter(+0x250, 0 引数 [0,1] clamp) / setter(+0x254, ret 4)**、"}
  - {target: 0x10000, status: hypothesis, text: "mask 0x10000..0x80000 は隣接 `FUN_0060F250`（4 引数イベント送信）側。cast 表 castType ="}
値表: claims.tsv#15050-15113, targets.tsv

# v224 — 孤児統合ドラフト第2批（V168非管轄 残り52件の節マッピング検証＋追記文面＋工数再見積）

- 作成: 2026-11-01（分析専任サブエージェント / TODO serial 218 / V218・低優先）
- 出典: `tmp/re/v220_orphan_integrate_draft.md`（V211。上位20件のマッピング・§71 新設裁定を**全踏襲**）＋ `tmp/re/v212_orphan_integration_policy.md` §1.3（(a) 80件の3分類）
- 入力（読取専用）: `%TEMP%\opencode\v212_orphans2.txt`（(a) 80件 実測リスト＝v212 scan 出力の再利用）、`%TEMP%\opencode\v220_headings.txt`（正本見出し索引。**正本 mtime 2026-10-31 22:01 以降無変更を確認**して再利用）、`tmp/re/TODO_re49.md`（L581=V168 / L703=V209 / L705=V211 / L708=V214 / L712=V218）、残余上位10件の成果物冒頭 60–70 行
- **本ファイルはドラフトのみ。docs/・GT・TODO・session-memory・既存 tmp/re ファイルへの適用は行っていない（新規作成は本 1 ファイルのみ）。**

---

## §0. 残り52件の算出（検証済み）

v212 §1.2 の (a) 80件（再計算 189 件ベース）から、v220 が処理したものと V168 管轄を除く。

| 除外区分 | 件数 | 対象 |
|---|---|---|
| v220（serial 211）がマッピング済み（上位20件全部。うち16件が V168非管轄の処理対象: b13/v161/v126/v157/v139/b23/v158/b21/v134/v190/v138/v159/b26/v160/v183/v162。v121/v164/v184/v177 は据え置き判定） | 20 | インデックス #1–#20 |
| V168 管轄（v212 §1.3 の V168 14件のうち (a) 80 に含まれる 12件 − 上位20と重複する v183/v164/v184/v177 = 残り 8件） | 8 | v171(#28) / v181(#36) / v186(#41) / v176(#44) / v182(#48) / v188(#51) / v175(#60) / v187(#61) |
| **合計除外** | **28** | — |
| **本批の残余** | **52** | 80 − 28 = 52（v220 が「約52件」と明記した残余と**過不足一致**） |

補足事実（v212 の V168 14件リストとの差異）: v166・v170 は (a) 80件に含まれない（(b) 一次資料側）→ V168 管轄の (a) 実数は 12件。

本批でも v220 の裁定を踏襲する:
- **§53 欠番・番号再利用禁止**（新設は §71 以降・既存章末尾のみ）
- **§71 新設**（§70 は L11845 で v060〜v076 と範囲宣言済み。「§70.x 新設」は原則不採用。ただし **§70.16 の (4b)/(4c) 型トピック直系の続報**（v140/v156/v127/v174 等）は v220 が v134→(4d)/v162→(4e) と同じ先例を認めたため、(4f) 以降を許容する）
- **§30 近傍への追記禁止**（H1 見出しの表記ゆれ・アンカー誤爆回避）
- v164（RE_ESM_REPORT 未作成）は本批でも対象外

---

## §1. 残余52件 → 正本節マッピング表

凡例: **検証済** = 成果物冒頭実読＋正本見出し索引でアンカー確認済 / **[案]** = 見出し索引とファイル名・TODO 出典からの節番号案（適用時に要実読）。

### §1.1 上位10件（見出し索引＋成果物冒頭で検証済み）

| # | ファイル | size(B) | 最終マッピング | 検証結果・挿入アンカー |
|---|---|---|---|---|
| 21 | `v172_runtime_residuals2.md` | 41,931 | **§71.3 新設**「opcode 実行時残差束 第2弾（v172）」 | 検証済。v157=§71.1 の続報（O-a..O-e + V-158a..g 計12件）。§71 は v220 バッチD がヘッダ新設するため**その適用後**に追加 |
| 22 | `b20_impl_5071d0.md` | 41,353 | **§67.6.1「台帳 impl とデコンパイル本文の突合可否」（L11409）への追記ブロック** | 検証済。idx496 `0x5071D0` impl 本文解析＋隣接 `0x5072B0`（§67.9 既載 GetButtonPressed）の同ギャップ確認。GT §2 ラベル欠落行への追加（0x5072B0）は **GT 管轄外のため本批には含めない**（別途軽承認） |
| 23 | `v128_winmain_tail.md` | 41,251 | **§64.6 新設**「WinMain 後半（0x40EB00–0x40F3EA）の初期化順序とフレームループ」 | 検証済。§64 は 64.0–64.5（証跡 L10529–10532）。§64.5 証跡節の後に §64.6 を追加（章末追加・v090 の CFG 数値 1,536/1,445 と一致を確認） |
| 24 | `v173_small_residuals2.md` | 40,358 | **3分割**: INI 4件 → **§12.6 新設** / quest 4件 → **§58.10 新設** / renderer 5件 → **§62.8 新設** | 検証済。§12 は v220 で §12.4（v160）追加予定 → その次。§58 は §58.9（v161・v220）の次。§62 は §62.7（v190・v220）の次。**v220 バッチA/B 適用後の行番号で再アンカー必須** |
| 25 | `v129_shader_slot_residuals.md` | 40,347 | **§62.9 新設**「シェーダ factory 28 クラス表（v129）」 | 検証済。FUN_007B4290 27 case＋RTTI 2 系同定。**注意**: V168 の v183 §11-4 訂正と §11/§61 章を共有（v220 と同型の注意）。行衝突なし・serial は V168+1 以降 |
| 26 | `v163_gt_slot_semantics.md` | 39,341 | **§17.12 新設**「slot メソッド語義の確定群（b14/b22/b27/v163 統合）」 | 検証済。§17.11 の後（L1495–1593 群の末尾・`## 18.` L1595 の前）に挿入。slot +8=CopyFormAttrs 確定・GetFormID 否定・0x36C=状態。**GT §4.1.1 への反映は V168 後の別枠**（本批は docs 分のみ） |
| 27 | `v130_ini_residuals.md` | 38,766 | **§12.5 新設**「INI ノード機構の残点 6 件（v130）」 | 検証済。v220 の §12.4（v160）の直後。型判定 2 段ディスパッチ復元・lpDefault・動的ノード 2 個（ノード総数 637）・0xB07AD8 死蔵・path +0x108 衝突・s60 差 20 解消 |
| 29 | `v140_e8_66_finalization.md` | 36,310 | **§70.16 に (4f) 新設**「台帳外 E8 新規 66 件の確定絞り込み（v140・v165 訂正）」 | 検証済。本ファイル自体が「§70.16 (5)-4」と題字を持つ＝(4d)/(4e)（v220）と同じ系譜。(4e) の後、`#### (5) 残作業` の前。(4g) と連続配置。**`v165_v140_recompute.md`（#57）と必須合筆**（read_ptr バグ訂正のため） |
| 30 | `v156_tail_band_identity.md` | 36,297 | **§70.16 に (4g) 新設**「tail 帯域（0x980000+）Cat-3 の正体同定（v156）」 | 検証済。tail 6,874 の 99.1% を 4 系統分類（EH funclet 665 / GameSetting 初期化 832 / XCU スタブ 3,166+1,498）。`v127_labelless_cat3.md`（#52）が土台・`v132_exception_dispatcher.md`（#40）は EH 系で近接 → (4g) 内に小見出しで合筆案 |
| 31 | `b27_slot_residuals.md` | 34,704 | **§17.12 に統合**（b14/b22/v163 と合同） | 検証済。+0xEC スケール/一時ノード（b14 の +0x154 行誤りを訂正）・0x5E33B0 this+0xB0=死亡状態・+0x250/+0x254 crime getter/setter・castType 0=82.4% |

### §1.2 中位22件（既存節への追記・束マッピング）

| # | ファイル | size(B) | 最終マッピング | 根拠・注記 |
|---|---|---|---|---|
| 32 | `v178_runtime_residuals3.md` | 34,701 | §71.3 に v172 と**合筆**（第2弾の第2部） | [案] 同系統（opcode 実行時残点第3束）。§71.1(v157)→§71.3(v172+v178) の 2 構成に整理 |
| 33 | `b25_cc_residuals.md` | 34,228 | **§71.5 新設**「CombatController フィールド残点束（b18/b25）」 | [案] b18 と同テーマ。CC フィールドは §59（戦闘）/§66（魔法）に跨るため受け皿束が安全 |
| 34 | `v185_gameplay_residuals56.md` | 33,297 | **§71.6 新設**「gameplay 残点束（v185+v191）」 | [案] v56 系 gameplay 残点。§56.8 残件リストとの関連は適用時に要確認 |
| 35 | `v135_tree_residuals.md` | 32,167 | **§61.8 新設**（SpeedTree/レンダラ残点） | [案] §61 は v220 で §61.7（v159+v183）追加予定 → 次番。章共有注意（V168 v183） |
| 37 | `v131_impl18_arrival.md` | 31,844 | §71.1（v157）の**追補ブロック**（cross-ref 付き） | [案] v157 が「v131/v132/v134 の残点 8 件を裁定」と明記 → v131 本体は大半吸収済みの可能性。適用時に残余の有無を確認し、残余ゼロなら正本統合せず (b) へ回す |
| 38 | `v191_engine_gameplay_residuals.md` | 31,596 | §71.6 に v185 と合筆 | [案] engine/gameplay 小残点 |
| 39 | `b22_getter_types.md` | 30,912 | **§17.12 に統合**（getter 語義として） | [案] slot getter 型束 |
| 40 | `v132_exception_dispatcher.md` | 30,701 | §70.16 (4g) に小見出しで合筆（EH 帯） | [案] v156 の EH funclet 帯（0x980EA4 周辺）と直結の可能性。要実読で (4g-2) とするか §71 へ振り分け |
| 42 | `b14_slot_method_map.md` | 29,913 | **§17.12 に統合**（slot 対応表の土台） | [案] b27/v163 が訂正対象とする原本。訂正後表を掲載 |
| 43 | `v141_b19_quest_residuals.md` | 29,226 | **§58.10 新設**「quest 残点束（b19+v141+v173 quest 分割）」 | [案] §58.2 クエスト・対話の系譜。§58.9（v161・v220）の次 |
| 45 | `b28_push_caller_residuals.md` | 27,995 | §70.16 (4b)（派生 B: E8 ターゲット全列挙）への**追記行＋§71.3 cross-ref** | [案] push caller 残点 = E8 呼出し元系 |
| 46 | `v090_b350d8_triangle.md` | 27,139 | **§64.6（v128）に cross-ref 1 行**（本体は §71.x へ） | [案] v128 の出典元（CFG 数値一致を確認済）。v090 本体は v9x 期ノートのため §71 側に束ね、§64.6 から参照 |
| 47 | `v174_gap_residuals2.md` | 26,724 | §70.16 (4e)（v162・v220）の**後続追記**（(4e)-2 相当） | [案・**依存あり**] V168 (A) の台帳追記（v174 xcu 1,199）と領域が重なる → **V168 台帳反映後の残余のみ**を docs へ |
| 49 | `b15_push_datatype_flows.md` | 26,141 | **§8.4「ブロックパラメータ解析」への追記**（§70.13 (V84) 38 型分岐へ cross-ref） | [案] push datatype フロー = コンパイラ側。§8.4 本体が適所 |
| 50 | `b19_quest_byte_writer.md` | 25,970 | §58.10 に統合（v141 と合同） | [案] quest byte writer |
| 52 | `v127_labelless_cat3.md` | 24,126 | §70.16 (4g)（v156）の**土台節**として合筆 | [案] Cat-3 10,261 分類の原本。v156 の帯域表が v127 JSON を入力にしている |
| 53 | `b18_cc_field_semantics.md` | 22,800 | §71.5 に b25 と合筆 | [案] CC フィールド語義 |
| 54 | `b16_alarm_masks.md` | 22,681 | §59.3 残余の**吸収確認のみ**（v138・v220 が担当） | [案] v138 が b16 残余の裁定済み（mask 突合等）。b16 本体の未吸収分が残れば §59.3 追記。**重複チェック優先度: 高** |
| 55 | `b17_table2_identity.md` | 22,205 | §70.13 への追記（v139・v220 と**重複確認必須**） | [案] v139 が b17 Table2 残点の裁定者。b17 本体の未吸収分のみ |
| 57 | `v165_v140_recompute.md` | 20,832 | §70.16 (4f) に v140 と**必須合筆** | read_ptr バグ訂正の正値。v140 単体適用は禁止 |
| 58 | `b24_misc_residuals.md` | 20,786 | **§71.x「misc 残点束」**（§71.6 内に小節） | [案] 要実読 |
| 59 | `v142_s7010_residuals.md` | 20,765 | **§70.10「未解決疑問点（主要）」（L11990）への追記** | [案] 題字どおり §70.10 直系の続報 |
| 56 | `v167_v144_apply_log.md` | 20,988 | **再分類候補 (b)/(c)** — 正本統合対象外 | 適用ログ＝v212 §1.1 (b)② の典型（V144 適用の証跡）。§1.4 参照 |
| 62 | `v168_v143_apply_log.md` | 14,148 | 再分類候補 (b)/(c) | 同上（V143 適用ログ） |
| 63 | `v169_v140_correction_log.md` | 6,678 | 再分類候補 (b)/(c) | v140 訂正記録（v165 の前身） |
| 64 | `v956_dup_verification.md` | 5,084 | **据え置き（V168 v184 付属）** | v184 重複検証＝V168 (B)② の v184 訂正12件と一体 |
| 75 | `v206_ci_host_tests_gap.md` | 19,768 | 再分類候補 (b)（audit/verify 系命名 = §1.1 (b)① 該当） | CI ギャップ解析。正本統合より証跡保持が適切 [案] |

### §1.3 §71 受け皿束（v9x–v20x 期残差・残り16件）

§71 は v220 §1.3 の裁定（バッチごとに §71.1 以降を増設）に従い、下記の束を追加小節として新設する。**v220 が初期配置する §71.1（v157）/§71.2（v184 残余）に続き、§71.3 以降を本批が確定する。**

| 小節案 | 内容 | 対象成果物（size B） |
|---|---|---|
| §71.3 | opcode 実行時残差束 第2弾（上位10件に記載のとおり） | `v172_runtime_residuals2.md` (41,931) + `v178_runtime_residuals3.md` (34,701) |
| §71.5 | CombatController フィールド残点束 | `b25_cc_residuals.md` (34,228) + `b18_cc_field_semantics.md` (22,800) |
| §71.6 | gameplay/engine 残点束 | `v185_gameplay_residuals56.md` (33,297) + `v191_engine_gameplay_residuals.md` (31,596) + `b24_misc_residuals.md` (20,786) |
| §71.7 | opcode/GT 残点束（v19x–v20x） | `v193a_opcode_gt_residuals.md` (19,359) + `v193b_opid29_supplement.md` (37,451) + `v198_opcode_gt_residuals2.md` (21,834) + `v201_opcode_gt_residuals3.md` (23,186) |
| §71.8 | magic 残点束（v19x–v20x） | `v192_havok_magic_residuals.md` (30,306) + `v197_magic_residuals2.md` (19,766) + `v202_magic_residuals3.md` (22,706) |
| §71.9 | ESM/alarm 残点束 | `v199_esm_alarm_residuals.md` (22,407) + `v203_esm_alarm_residuals2.md` (29,676) |
| §71.10 | process 残点束 | `v200_process_list_residuals.md` (25,226) + `v204_process_residuals2.md` (23,969) |
| §71.11 | pick/pathing 残点 | `v195_pick_pathing_residuals.md` (22,480) |
| §71.12 | INI/Havok/GMST 命名・混合名残点束 | `v196_avoidance_ini_residuals.md` (16,051) + `v205_havok_ini_naming.md` (9,579) + `v208_gmst_mixed_names.md` (14,773) |

※ 小節番号 §71.4 は v131 追補（§71.1 内）と残余確認待ちの b16/b17 追記分を確保するため**空ける**。各小節は「出典成果物 + 裁定サマリ + 証跡」の 3 構成（v220 規約）とする。§71.7 以降の 9 小節は**適用時に 1 小節 30–40 行**に収める（超える場合は分割）。

### §1.4 再分類候補（(a) 誤分類の疑い・4件）

| ファイル | 提案分類 | 理由 |
|---|---|---|
| `v167_v144_apply_log.md` | (b)② 現状維持 | V144 適用ログ。v212 §1.1 (b)②「適用バッチのノート＝証跡保持」に該当 |
| `v168_v143_apply_log.md` | (b)② 現状維持 | V143 適用ログ。同上 |
| `v169_v140_correction_log.md` | (b)② 現状維持 | v140 訂正記録。本体統合は v140+v165（(4f)）で実施施済み扱い |
| `v206_ci_host_tests_gap.md` | (b)① audit/verify 系 | CI ギャップ解析。正本への知見追加より監査証跡として保持が適切 |

→ 再分類が承認されれば、本批の docs 実適用は **47件**（52 − 4（再分類）− 1（v956_dup_verification 据え置き））になる。

---

## §2. 重複・依存関係チェック（V168 / serial 209 / 211 / 214）

### §2.1 serial 一覧と現在の状態

| serial | V番号 | 内容 | 状態（TODO L581/L703/L705/L708/L712 実測） | 本批との関係 |
|---|---|---|---|---|
| 168 | V168 | 台帳追記反映バッチ（12,000行超）＋GT/docs 反映第2バッチ（高優先） | **[ ] 未完了**（承認待ち） | **前提条件**。本批の適用は V168 完了後（§11/§61 章の行ズレ回避・GT 反映の二重起票回避） |
| 209 | V209 | INI/文書整備束第3（v218: §43 訂正ドラフト5件・registries 補遺等） | **[x] 完了 (2026-11-01)**。成果物 `v218_ini_docs_bundle3.md`。docs への適用は未実施（承認待ち） | **順序依存（軽）**。§43 訂正（fGlobalTimeMultiplier:General の再分類・CALL 0x4000E0→0x4040E0 誤記）は §12 系（本批 v130/v173 INI 分）と**章が別で行衝突なし**。ただし v218 (3)「未参照17件の INI 読込パス＝v051/v160 系と接続」は v173 の INI 残点と論理的に関連 → **v218 docs 訂正の後に本批バッチE を適用**する推奨順 |
| 211 | V211 | v220 孤児統合ドラフト第1批（上位20件・Step A–D ≒ 0.75人日） | **[x] 完了 (2026-11-01)**。docs 適用は未実施（承認待ち） | **直前提**。§12.4/§58.9/§61.7/§62.7/§67.10/§70.16(4d)(4e)/§71 ヘッダ+§71.1+§71.2 はすべて v220 範囲。本批は **v220 Step A–D の適用完了後**に接続（新設小節の次番号が本批の挿入位置になる） |
| 214 | V214 | L917 ESM 総数口径注記（v226）＋§70 帯数値4点の一致確認 | **[x] 完了 (2026-11-01)**。成果物 `v226_esm_count_caliber_draft.md`。docs 適用は未実施（承認待ち） | **依存なし〜軽**。L917（§14.1）の口径注記追記は本批の挿入位置（§12/§17/§58/§62/§64/§67/§70.16/§71）と**重ならない**。§70 帯数値4点は再調査不要と確認済み → 本批の (4f)/(4g) 追記とも数値矛盾なし。serial 214 は本批より前後どちらでも可 |

### §2.2 本批52件と V168 の領域重複（v220 §3.1 の更新）

v220 が検証した「14件（16件）と V168 の行単位重複なし」に加え、本批側の重複・共有を実測した。

| 領域 | V168 の対象 | 本批の対象 | 判定 |
|---|---|---|---|
| docs §11/§61 章 | v183 §11-4(s61/s81/v129) の**既存行訂正** | v129→§62.9（新設）・v135→§61.8（新設）・v173 renderer→§62.8（新設） | **章共有・行非衝突**（v220 と同型の注意。serial は V168+1 以降） |
| GT §4.1.1 / §2 | v171 確定4行・v177 ドラフト4点・v166 R4・v164 N8 | v163 の GT 反映部分・b20 の GT §2 追加（0x5072B0） | **本批は GT 非編集**。docs 分のみ適用し、GT 反映分は V168 完了後の別枠（再起票） |
| docs §41.3 | v171 訂正4行 | なし（本批は §17.12 新設のみ。§41.3 には触れない） | 排他 ✓ |
| 台帳 CSV 本体 | v170 CSV 10,870 + v174 xcu 1,199（H1–H7 裁定待ち） | `v174_gap_residuals2.md`（#47）の**docs 部分のみ** | **依存**: v174 の台帳関連は V168 管轄のまま。docs へ出すのは V168 台帳反映後の残余 |
| docs §4 + s60 系 | v184 §4 訂正12件 | `v956_dup_verification.md`（#64）は**据え置き追加** | 排他 ✓（V168 v184 に付属） |
| docs §43 | なし（V168 には §43 なし） | なし（本批の INI は §12 系） | v209/v218 の §43 訂正と非衝突 ✓ |
| docs §14.1 L917 | なし | なし（v226 の注記のみ） | ✓ |

結論: **本批52件は V168・serial 209・serial 214 と行単位で重複しない**。共有は §11/§61 章（新設小節 vs 既存行訂正）と v174（台帳/ docs 分離）のみで、いずれも順序と serial 管理で回避可能。b16/b17 は v138/v199（v220）との**内容重複確認**をバッチE の事前チェックに含める（重複があれば (b) へ回す）。

### §2.3 適用順序上の制約（まとめ）

1. **V168（serial 168）完了** → 2. **v220 Step 0–D 適用**（§71 ヘッダ+§71.1+§71.2 含む）→ 3. **v218 §43 訂正＋v226 L917 注記の docs 適用**（任意順・本批より前）→ 4. **本批 バッチE→F→G→H→I**。
- 本批の serial は **V168 連番+1 かつ v220 適用ログ serial+1 以降**を確保。
- どのステップも親承認（docs 編集）が前提。未承認のステップが先に来ても、**本批は行番号が未確定になるためアンカー assert が必須**（v220 §4 と同じ手順）。

---

## §3. 追記文面サンプル（上位10件・v220 サンプル1–5 の残余群）

適用時にそのまま貼れる形（v220 の表記規約 [確定]/[推定]・`tmp\re\` 表記・`FUN_00xxxxxx` 形式に合わせる）。

### サンプル1: v172 → §71.3

```markdown
### §71.3 opcode 実行時残差束 第2弾（v172・2026-10-28）

§71.1（v157）の続報として、新規残点 O-a..O-e と V-158a..g の計 12 点を裁定した [確定]。

- **Begin ブロック u32 = 本文バイトコード長（PC 加算スキップ量）**。executor が文長へ加算し
  caller1 0x51755E が PC へ加算してブロック全体を飛ばす。上位 consumer なし＝v157「行番号」説を否定。
- **+0x24 列デッドカラムの理由**: オペコード表領域（0xB0AF48..0xB0F2E8）は実行時書手 0 件の
  PE 静的データで、+0x24 は予約/区分列（+0x25 のみが executor 0x517295 で消費）。
- **RunScript ラッパー（0x517810）8 引数は caller1 へ恒等写像**（W8=float パラメータ）。
  再入管理は [frame+0x14] の非 0 チェックで第 2 フレームを new。
- **type0x3D の本命用途 = crime gold**（writer 0x4269E0）。IsSneaking/IsRunning は extra 非使用で
  v158 の 4 opcode 帰属は誤りと訂正。帯 0x4F5200-0x4F6100 は 34 独立関数だが台帳 5 件＝
  「ラベル側のみ」の粗い帰属（最大 15:1）が誤帰属の原因。
証跡: `tmp\re\v172_runtime_residuals2.md`
```

### サンプル2: b20 → §67.6.1 追記

```markdown
**追記（2026-10-25/26, V116/b20）**: idx496 impl `0x5071D0`（EssentialDeathReload）は
「`0x4FAE80` 8引数デコード → `FUN_00579C10`（message_menu.xml ダイアログ）→ 成功=1」の正当な impl [確定]。
分岐A callback `0x65DC00` = load_menu を開く（=リロード）、分岐B `0x662ED0` = グローバル +1 フラグ設定
（`[0xB33398]`）。ボタン結果チャネル（0xB09E24）は経由しない（MessageBox 系との差異）。
隣接 `0x5072B0` = GetButtonPressed impl（§67.9 既載）も同一の decompiled ギャップ
（`0x5071C6..0x50731F`・int3 境界で両側確定）。GT §2 ラベル欠落行への `0x5072B0` 追加は別途（GT 管轄）。
```

### サンプル3: v128 → §64.6

```markdown
### §64.6 WinMain 後半（0x40EB00–0x40F3EA）の初期化順序とフレームループ（v128・2026-10-26）

RT 群生成（0x40EAAC）以降の到達可能 call 列 32 項を台帳同定で確定した [確定]。

- 早期 return 3 本（0x40E2C6 / 0x40E37B / 0x40E3AC）の到達不能レンジ（151B / 187B）と
  CFG 数値（線形 1,536 / 到達 1,445 / 到達不能 91）は v090 と完全一致。エピローグ入辺は 4 本。
- `0x40F270 call 0x40D800`（= §64.4 PerFrameUpdate）が 1 フレーム処理の唯一経路。
  one-shot フラグ `[0xB3341C]` が初回ブロック実行を駆動。終了経路は `0x40F488..0x40F61D`
  （`0x497B50(1)` → `FUN_00747BE0` → epilog）。
- 台帳 gap 3 箇所: WinMain 本体（`0x40DF80`、5,816B）、`0x40D800`、`0x6632A0`（ret+int3 分離）。
- 開始セル解決（0x40EBB9–0x40EE78）は INI 由来 4 文字列の長さ判定で、既定は全て共有空文字
  0xA2F7EC ためエラー系は不発。
証跡: `tmp\re\v128_winmain_tail.md`
```

### サンプル4: v173 → §12.6（分割サンプル・INI 分のみ）

```markdown
### §12.6 INI/ログ小残点 4 件の裁定（v173 分割・2026-10-28）

v159/v160/v161 由来の残点 13 件のうち INI 系 4 件を裁定した [確定]。

- bss パス読手の残余: byte コピー 2 箇所とも bss NUL 終端＋終端境界検査済みで溢れない。
  0x45D4xx / 0x498A84 は head（0x40E710）以降の安全系。追加 cookie abort なし。
- ESM GMST 適用経路: slot9 `0x4A8040` は lookup のみ（未命中 insert なし）→ キー集合 2,304 は
  実行時固定。fDifficultyMinValue は ESM 同値で上書き発生・値不変。
- 'S' タグは GameSetting 専用（9 caller すべて Setting 対象）で INI へ流出なし。
  `FUN_0059C5E0` の実行時到達経路なし＝登録データ不在（台帳 vtable 1,715 行全スロット走査 0 件）。
（残り 9 件は §58.10（quest 4 件）・§62.8（renderer 5 件）へ分割して掲載）
証跡: `tmp\re\v173_small_residuals2.md`
```

### サンプル5: v129 → §62.9

```markdown
### §62.9 シェーダ factory 28 クラス表と +0x5E0 flags（v129・2026-10-26）

`FUN_007B4290`（27 ケース・ジャンプテーブル 0x7B44A8）の factory→ctor→vtable(RTTI) を
2 系の独立手法で照合し、28 クラス対応表を確定した [確定]。

- arg0=0 は factory なし＝常に NULL。Blur / Gethit / Refraction / Map / Lighting30 は
  `[0xB42F48] >= 2`（Lighting30 は `[0xB42EA5]`）の gate で系統分岐し、clear path でも NULL 化しない。
  HDR は `[0xB43070]`。SpeedTreeBranch は arg0=1 を自再帰で先行確保。
- レンダラ +0x5E0 フラグ集合・`[state+0xFF8]` の語義も併せて確定（§62.7（v190）の
  CreateDevice/inner vtable 系と対をなす）。
証跡: `tmp\re\v129_shader_slot_residuals.md`
```

### サンプル6: v163 → §17.12（統合見出し冒頭）

```markdown
### §17.12 slot メソッド語義の確定群（b14/b22/b27/v163 統合・2026-10-26/28 追記）

§17.2 の slot 表に対する残点束を裁定した [確定]。

- **slot +8 は GetFormID ではなくフォーム属性同期ヘルパ `CopyFormAttrs`（0x46B800, ret 4）**。
  コピー/比較警告（+0xB4/+0xB8）・`IsDifferent`（+0x0C）と同一ブロック。呼出し 843 は全クラス第 3
  仮想関数の総数上限で、1 引数形 217 が TESForm 系の上限。
- **GetFormID は仮想関数ではない**（formID = TESForm+0xC の直接フィールド）。文字列化は
  未登録関数 `0x47E190`（FormIDToString 警告の唯一参照先）。
- `0x36C` は**状態**（ゲート値 {0,4,9} が書込値に実在）で「種別」説を否定。`0x2D0`（Actor 版
  `0x5E4440`）はアイテム使用系アクションの起動（TESObjectBOOK 実測・イベントマスク 4 送出）。
  `0xF8` = EDL extra 0x14 保存セッター／`0x188` = REFR 述語 vs Process 時間積算の二重意味／
  `0x2E4` = process byte +0x11C 状態取得＋Actor float 更新。
証跡: `tmp\re\v163_gt_slot_semantics.md`（GT §4.1.1 への反映は V168 完了後の別枠）
```

### サンプル7: v130 → §12.5

```markdown
### §12.5 INI ノード機構の残点 6 件（v130・2026-10-26）

- 型判定 `FUN_004A78D0`（name[0]−'S' → byte 表 0x4A7954 → jump 表 0x4A792C）の 2 段ディスパッチを
  全復元。type 1(c)/2(h)/8(a) の実体を 10 消費者で確定（**語源 (h) のみ未解明** [未特定]）。
- **LoadOne の lpDefault は現行 `node->value`**（型別変換済み文字列/整数）。専用の静的既定文字列は
  存在せず、INI 未設定キーでは値が不変。
- 動的ノード 2 個（0x404850 / 0x444060、各 1 回 once-guard）はヒープではなく **.bss 静的**
  （`fAlpha:Water`=0.5 / `uSurfaceTextureSize:Water`=0x80）。実行時ノード総数 = 637。
- `0xB07AD8` = `.?AVLipSynchroSettingCollection@@` 静的インスタンス（登録ノード 0・
  参照は atexit 経由 dtor のみ）＝**死蔵**。
- path バッファ +0x108 は**衝突可**（全コピー 8 箇所が境界検査なし。フルパス ≥264B で head(+0x10C) 破壊、トリガーは folder ≥243 文字）。
- s60 615 キーとの差 20 を全数式で解消（= 21 白名簿外 + 6 純漏れ + 4 境界汚染 + 4 重複 − 4 相殺 − 2 動的 − 1 偽キー）。
証跡: `tmp\re\v130_ini_residuals.md`
```

### サンプル8: v140+v165 → §70.16 (4f)

```markdown
#### (4f) 台帳外 E8 新規 66 件の確定絞り込み（V140・2026-10-27 / v165 訂正 2026-10-28）

v096 台帳 565 行から「実呼出しサイト ∧ accept=ok ∧ 非 fall-through ∧ class ∈ {GAP, MID-INSN} ∧
A 節非属」で 66 件を抽出し（GAP 54 / MID-INSN 12）、terminator 隣接で**確定 60 / パディング内保留 6**、
除外 0 と全数判定した [確定]。宿主外 51（確定 45 + 保留 6）／宿主内 15（アウトライン/Internal ヘルパー）。
- **v165 read_ptr バグ訂正後の正値**: P2 候補 111,305 / P3 候補 58,989 / P3 未ラベル 40,778 /
  call-origin 150（known 147 + unknown 3）/ 未知帯 0x700A9A–0x700F06（IAT 3 件）/ 抑制率 −79.9%。
  **判定 60/6・GT ゼロ損失・coverage 78.10% は不変**（v165 で再実測一致）。
証跡: `tmp\re\v140_e8_66_finalization.md` + `tmp\re\v165_v140_recompute.md`（必須合筆）
```

### サンプル9: v156 → §70.16 (4g)

```markdown
#### (4g) tail 帯域（0x980000+）Cat-3 の正体同定（V156・2026-10-27）

tail 6,874 エントリの **99.1%（6,812 件）を 4 系統 + CRT 残片へ分類**した [確定]。

- **[0x9A9D50, 0x9D8020) 189KB = MSVC C++ 例外処理 funclet 帯（665/665）**。参照先は全て .rdata の
  EH 構造体で、参照 site 隣接に magic `0x19930522`。共通 tail-jmp 先 `0x980EA4` =
  `_UnwindNestedFrames+0x52`（CRT EH ランタイム内部）。**「D3DX 関数群」説は否定**
  （前置きは 6B import thunk `D3DXVec4Transform`）。
- 0x9E/0x9F 帯 = **GameSetting 初期化関数帯**（832、x87 695）。0xA0–0xA2 帯 =
  **.CRT$XCU 静的初期化スタブ**（callstore 3,166 + pushcall 1,498、参照配列 計 ~4,300 ポインタ。
  pushcall の文字列 = NiRTTI/Havok クラス名＝起動時登録）。XCU テーブル 0xA2EFF0 267 のうち
  台帳登録は 45 のみ。
- v127 の Cat-3 口径差 215 件・tail 1 件差は JSON/公式の生成系差（定性「tail 6 割超集中」は維持）。
証跡: `tmp\re\v156_tail_band_identity.md`（土台: `tmp\re\v127_labelless_cat3.md`）
```

### サンプル10: b27 → §17.12 追記ブロック

```markdown
**§17.12 追記（2026-10-26, V124/b27）**: slot `+0xEC`（`0x4B3750`）は「スケール検証/適用＋
path-key キャッシュ付き一時 3D ノード生成・取得」[確定]。260B バッファ = `sprintf("%s%i",
<model path>, scale×K)` の key 構築。**b14 §1.2 の「+0x154 も 0x4B3750」は全 vtable 実測で誤り**
（TESForm 系 30 クラスの登録は +0xEC のみ。唯一 range 内の TESGrass +0x154 = `0x4AED00`）。
`0x5E33B0` の `this+0xB0` = **死亡状態**（1=死亡中 / 2=死亡済 / 6=擬似死亡、遷移 1→setter(2) を実測）。
`0x60FBC0` / `0x60FC20` = **crime getter(+0x250, 0 引数 [0,1] clamp) / setter(+0x254, ret 4)**、
mask 0x10000..0x80000 は隣接 `FUN_0060F250`（4 引数イベント送信）側。cast 表 castType =
0 が 1,498（82.4%）・1/2 は 0 件（「静的キャスト」は存在しない。復元不能 320 の根因は
capstone の 10 進表示）。
```

---

## §4. 適用順序の再見積（v220 Step A–D への追加配分）

### §4.1 v220（第1批）の実績前提

| Step | 内容 | 規模（v220 見積） |
|---|---|---|
| 0 | V168 状況確認 | 0.02人日 |
| A | 既存節・新設小節 4 件（§20.5/§51.15/§44.4/§12.4） | 0.15人日 |
| B | Wave 節追記 4 件（§58.9+§69.5/§59.3/§61.7/§62.7+§11.7） | 0.20人日 |
| C | §70 拡張 4 件（(4d)/(4e)/§70.13-14/§67.10） | 0.15人日 |
| D | §71 新設（ヘッダ+§71.1+§71.2） | 0.13人日 |
| 検証 | アンカー assert・CRLF・索引 diff・round_verify | 0.10人日 |
| **計** | **16 件処理** | **0.75人日**（1 件あたり ≒ 0.047 人日） |

### §4.2 本批（第2批）の追加配分

再分類候補4件＋据え置き1件（v956_dup_verification）を除いた **47件**（うち文面サンプル整備済み上位10件）を 5 バッチに分割する。

| Step | バッチ | 内容 | 件数 | 規模 | 承認 |
|---|---|---|---|---|---|
| E | 既存節・新設小節 | §12.5（v130）→ §12.6+§58.10+§62.8 分割（v173）→ §58.10 合筆（b19+v141）→ §17.12 統合（b14+b22+b27+v163）→ §64.6（v128+v090 cross-ref）→ §67.6.1 追記（b20）→ §8.4 追記（b15）→ §70.10 追記（v142）＋ b16/b17 の v138/v139 重複確認（重複検出時は (b) へ回す） | 15 | 0.25人日 | **要承認**（docs 編集） |
| F | renderer/shader | §62.9（v129）→ §61.8（v135）（v173 renderer 分は E の分割で処理） | 2 | 0.07人日 | 要承認 |
| G | §70.16 拡張 | (4f)（v140+v165 合筆）→ (4g)（v127+v156+v132 合筆）→ (4e)-2 相当（v174 残余・V168 後）→ (4b) 追補（b28） | 7 | 0.15人日 | 要承認 |
| H | §71 追加小節 | §71.3（v172+v178）→ §71.5（b25+b18）→ §71.6（v185+v191+b24）→ §71.7（v193+v193b+v198+v201）→ §71.8（v192+v197+v202）→ §71.9（v199+v203）→ §71.10（v200+v204）→ §71.11（v195）→ §71.12（v196+v205+v208）＋ v131 の §71.1 追補確認（残余ゼロなら (b) へ） | 23 | 0.28人日 | 要承認 |
| I | 仕上げ | 再分類4件の (b) 宣言（§1.4。tmp/re 軽承認）＋ アンカー assert・CRLF 検査・見出し索引 diff・round_verify・適用ログ（v956_dup_verification は V168 据え置きのまま） | 4 | 0.10人日 | 一部不要 |
| **計** | — | 適用 47 + 宣言 4 = 51（残 1 件は据え置き） | **51** | **0.85人日** | — |

### §4.3 総工数と前提関係

- **総工数 = v220 0.75 + 本批 0.85 = 約 1.6人日**（v212 §3 の当初想定「0.7人日・2–3 バッチ」を
  (a) 80件全部の統合コストまで含めると、実質 **1.6人日・6–7 バッチ**。1 件あたり ≒ 0.033 人日
  = サンプル整備済み・束化（合筆）による規模逓減を反映）。
- 適用順序（再掲）: **V168 完了 → v220 Step 0–D → v218/v226 docs 訂正（任意順）→ 本批 E→F→G→H→I**。
- 未確定リスクへの配分: b16/b17 の重複確認（E 内・0.03人日相当）と v131 残余確認（H 内）に
  **中断ポイント**を設け、重複検出時は該当件を (b) へ回してバッチを縮小する。
- .bak 排番: v220 が bak21–24 を消費するため、本批は **bak25–29**（バッチ 1 = 1 .bak）。

---

## §5. 制約・既知の限界

- 本ドラフトのマッピング検証は **上位10件が見出し索引＋成果物冒頭 60–70 行の実読**、残り 42 件が
  ファイル名・TODO 出典・v212 備考からの節番号案（[案]）である。[案] 部分は適用バッチごとに
  冒頭サマリの実読を先行させる（v220 §5 と同じ限界）。
- §1.2 の b16/b17/v131 は「v220 処理分（v138/v139/v157）との内容重複」が未確認。バッチE/H の事前
  チックで重複なら (b) へ回す [未確認]。
- §71 の小節番号案（§71.3・§71.5–§71.12）は v220 §1.3 の「バッチごとに増設」方針に基づく設計値。
  §71.4 空け（v131 追補枠）は適用時の状況で詰め替えてよい（§53 欠番とは異なり新設節内なので
  番号の空白は許容）。
- v174 は V168 (A) の台帳反映と領域が重なる唯一の件。**V168 未適用のまま本批だけ先行適用する場合は
  (4e)-2 を適用対象から除外する**（除外時: 47件・0.83人日）。
- 正本は 12,351 行 / 1,038,603 B / CRLF（v220 実測・2026-10-31 22:01 以降無変更を本日再確認）。
  v220 適用後の行数は増分するため、**本批のアンカー行番号は v220 適用後に再抽出して確定する**
  （見出し索引スクリプトは v220 の `v220_extract_headings.py` 相当を再実行）。
- 本ファイルは新規作成のみ。docs・GT・TODO・session-memory・handover・既存 tmp/re への書き込みは
  行っていない（本ファイル以外の作成は `%TEMP%\opencode/` 配下のスクリプト・中間出力のみ）。

— 以上。承認後、親セッションが V168 → v220 → 本批 E–I の順で適用すること。
