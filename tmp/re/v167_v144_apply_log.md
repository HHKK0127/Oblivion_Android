id: v167
title: v167_v144_apply_log.md — V144【要承認】訂正束14件 + V136 (4c) の適用ログ
claim: 1. **§70.10「3 項目の除去」の解釈**: relmap C12/R4 の「3 項目」を、V126 が決着させた **3 問** = ①0xA28860..0xA2D184 初期化配列を走査する起動コード（v126 §5: 走査者は 0x981C6B）②0x981FB4（=atexit）③0x981F78（=
status: confirmed
kind: 確定
targets: 0x100, 0x4fbf90, 0x981F78, 0x981FB4, 0x154, 0x400000, 0x4B3750, 0x981C6B, 0xA28860, 0xA2D184, 0x0015, 0x00981FB4
evidence: 本文参照
created: 2026-10-28
split: none
claims:
  - {target: -, status: hypothesis, text: "- 着手時儀式: `python \"%TEMP%\\opencode\\probe_harness.py\" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015 impl）。"}
  - {target: -, status: hypothesis, text: "| D2 | §35.5 行 5798（コード内コメント） | 1 | `CALL 0x00981FB4 ; 初期化完了通知／登録` → `; atexit 登録（第1引数=終了時関数。V126 訂正）` | v126 §10-4 | OK |"}
  - {target: -, status: hypothesis, text: "| D1 | §35.5 行 5817–5818（箇条書き 2 行） | 1 | `FUN_00981FB4 = **初期化完了通知／登録関数**（第1引数=動的初期化テーブル領域のエントリ VA…）` → **`atexit` ラッパ**（第1引数=終了時に呼ぶ関数/destructor thunk、戻り値 0=成功/-1=失敗、登録本体 `FUN_00981F78=_onexit`、引数領域 0x00A220E0〜0x00A22150）+ 「旧記述は誤り・初期化テーブル走査は FUN_00981C6B」の訂正注記 | v126 §6/§10-4 | OK |"}
  - {target: -, status: hypothesis, text: "| D3a | §70.10 行 11987（一覧） | 1 | 項目「`0xA28860..0xA2D184` 初期化配列を走査する起動コード / 」を**除去**（V126 で決着: 走査者は 0x981C6B のインラインループ） | relmap C12/R4, v126 §5 | OK |"}
  - {target: -, status: hypothesis, text: "| D3b | §70.10 行 11987（一覧） | 1 | 項目「`0x981FB4`・`0x981F78` の役割 / 」を**除去**（＝指定の「3 項目」= ①A28860 走査起動コード ②0x981FB4 ③0x981F78。docs 上は2 サラ区切りエントリ、本 2 操作で 3 問を除去） | relmap R4, v126 §10-4 | OK |"}
  - {target: -, status: hypothesis, text: "| D4 | §70.15 (6)-3 行 12235 の直後（新行 12236） | 1 | 末尾へ「→ **V137 で解決（本項はクローズ）**: `FUN_0050FF70 → FUN_00441850` 経路は存在しない。実呼出しは `FUN_005101E0`（opid 0x118 `SetLightingPasses`）内の 0x5103EB。dec_index 欠落（1,132 の一例）による直前ヘッダ誤帰属が v080 の前提 = 帰属バイアスの誤り。svs 同定（+0x18=0x50FF70）自体は正しい」を**追記**（(6)-4 既存のクローズ表記に同型） | v137 §2 | OK |"}
  - {target: -, status: hypothesis, text: "| D5 | §59.3 行 10120 | 1 | `obj+0x44 のフラグビットを直接 test/set` → **test=0x4D8260（→0x41F830、extra type 0x13 の node+0xC）/ clear=0x4D82E0（→0x423E50）、OnActivate は test→clear×2、set=0x4D8270（→0x423DF0、呼出しなし）、格納先は extra 0x13 ノード** の訂正注記付きに置換 | v138 §3 行260 | OK |"}
  - {target: -, status: hypothesis, text: "- SHA256: 事前 `1B9E3DFF…40627` → **事後 `f7f09ffecb569898186eb943c07909f1c8948f0947e3d2195688cd3f3dbbb770`**（変更内容 = 上記 7 操作のみ。difflib 突合でハング 6 件以外の差分 0 を確認）。"}
  - {target: -, status: hypothesis, text: "| B14-1 | `b14_slot_method_map.md` §1.2 行 99（0x154 行内） | 1 | `TESForm 系(30) → 0x4B3750（上記モデルパス系 [未同定]）` → 「**訂正: 0x4B3750 は +0x154 に不在**（登録は +0xEC のみ 30 件、+0x154 は 30 中 29 が oor。唯一 range 内の TESGrass = 0x4AED00 は既述）」 | b27 V-27b | OK |"}
  - {target: -, status: hypothesis, text: "| B14-2 | 同 §5-6 行 269 | 1 | `静的キャスト（castType=1）の分布は未計測` → 「**訂正: castType=0 = 1,499 / castType=1 = 0 件 / 復元不能 320（母数 1,819）**。旧見立ては capstone 10 進表示 bug の錯覚。`call 0x9832E6` の 1,819 vs 1,818 も skipdata×チャンク境界で解明済」 | b27 V-27g/§9.1 | OK |"}
  - {target: -, status: hypothesis, text: "| B04-1 | `b04_list_push_callers.md` §8-2 行 372 | 1 | `コンテナ入手経路が 45 件未特定` → 「**訂正: 45 は再現計測のない過大値、正 = 当時実測 33 件 → b15 再測で残 1 件（0x4B0906 OOM）。以降 45 は引用しない**」（後続の +0x40/ラッパ文は不変） | b28 §5 | OK |"}
  - {target: -, status: hypothesis, text: "| B15-1 | `b15_push_datatype_flows.md` §7-4 行 196 | 1 | `no-local-def→param 判定 3 件は裏取り未実施` → 「**訂正: 1 件誤り・2 件は引数番号訂正** — 0x67D021=誤り（実体ローカル entry−4）/ 0x6802CA=正当・**arg4**（旧 arg17 は誤り）/ 0x4416C3=正当・**arg0**（旧 arg1 は誤り）。根因 = 別パスの ret で線形 esp 追跡が失効」 | b28 §2–3 | OK |"}
  - {target: -, status: hypothesis, text: "| B12-4 | 同 未分類表 行 259 | 1 | `外部呼出の証拠が存在せず裏取り不可` → 「**外部呼出の証拠はないが実行時挙動は確定**（impl 0x977C50 = `mov al,1; ret` の no-op）。意味論未確定・b09「未分類」は維持。旧「裏取り不可」は撤回」 | b21 §5 | OK |"}
  - {target: -, status: hypothesis, text: "| B13-1 | `b13_nonrtti_vtable_classes.md` §6-3（残留 3）行 730 | 1 | 「`I@` はレジストリ固有の接頭辞・suffix 共有の可能性で未確認」→「**訂正（b26 §4）: I@ = float π 定数（0x40490FDB の bytes `49 40`）混入の錯覚で実名は +2 偏移の plain name / Khk = float 0x4B800000 末尾 `4B` 混入で実名 `hkMoppBvTreeShape` / HK_DISPLAY_PLANE は実在の大文字リテラル。suffix 共有仮説は誤り**」 | b26 §4.1–4.2/§4.5 | OK |"}
  - {target: -, status: hypothesis, text: "| B16-1 | `b16_alarm_masks.md` §2-4 行 149 | 1 | `0x41e920 はグローバル種別 0x12 のエントリを引く解決ルーチン` → 「**訂正: `BaseExtraList::GetExtraData(0x12)`（this=form+0x44、per-TLS キャッシュ + presence bitmap + リンクリスト）。グローバルレジストリではない**」+ wrapper 群注記 | v138 §3 行257 | OK |"}
  - {target: -, status: hypothesis, text: "| B16-2 | 同 §2-5 行 157（asm コメント） | 1 | `push 0x100 ; ← vcall の第2引数` → `; 0x4fbf90 の arg3 = mask（訂正: vcall の引数ではない）` | v138 §3 行258 | OK |"}
  - {target: -, status: hypothesis, text: "| B16-3 | 同 §2-5 行 158（asm コメント） | 1 | `push eax ; vcall の第1引数` → `; 0x4fbf90 の arg2 = container（訂正: vcall の引数ではない）` | v138 §3 行258 | OK |"}
  - {target: -, status: hypothesis, text: "| B16-4 | 同 §2-5 行 165 | 1 | `push 0x100 が vcall を介してスタックに残り…` → 「**訂正: push 2 個は vcall より先に積む 0x4FBF90 の arg3/arg2、vcall 自体は 0 引数（add esp,0xc は emit の 3 引数分）。mask=0x100 結論は維持**」 | v138 §3 行258 | OK |"}
  - {target: -, status: hypothesis, text: "| B16-5 | 同 §2-5 行 167 | 1 | `mask 0x100 は vcall +0x170 の第2引数としても共通` → `mask 0x100 は 0x4FBF90 の arg3 であり vcall の引数ではない（vcall は 0 引数）` | v138 §3 行258 | OK |"}
  - {target: -, status: hypothesis, text: "| B16-6 | 同 §4-1 行 201 | 1 | `2..6 が「警報の関係種別」を指すと解される…local_10 の解釈未確定` → 「**訂正: arg1 = \"Crime Type\"（argdesc 実測）、2..6 = 実行時 crime type 0..5（1-based）。local_10 の 1/0x400000/0/0 は式 2^(22*(v+1)) の帰結（v=-1→1, v=0→0x400000, v≥1→u32 0）で v≥1 は構造上死**。残は enum 基底（V-138b）等」 | v138 §3 行259 | OK |"}
  - {target: -, status: hypothesis, text: "| FT-3 | 同 行 78（表 #76） | 1 | 推定クラス `不明` → `` `hkBsdSocket` ``（確度 `中` → `中〜高`、vtable `0xaa28fc` = Y の primary） | b26 §4.5/§4-D | OK |"}
  - {target: -, status: hypothesis, text: "1. **§70.10「3 項目の除去」の解釈**: relmap C12/R4 の「3 項目」を、V126 が決着させた **3 問** = ①`0xA28860..0xA2D184` 初期化配列を走査する起動コード（v126 §5: 走査者は 0x981C6B）②`0x981FB4`（=atexit）③`0x981F78`（=_onexit）と裁定。docs 上は②③が「`0x981FB4`・`0x981F78` の役割」の 1 エントリに合体しているため、**2 サラ区切りエントリを除去 = 3 問除去**（D3a+D3b）。V142 が言及する「AV コード名テーブル」は出典が v142/v094（本件の出典 v126 §10-4 の範囲外）のため**除外**。"}
  - {target: -, status: hypothesis, text: "| S2 | R1: GT slot 5語（+8/0xA0/0x2D0/0x36C/0x190）→ GT §4.1 + RE_EXE_REPORT §17.2/§41.3 | GT_CHEATSHEET は**編集禁止（V143 担当）**。report 側（§17.2/§41.3）は V143 バッチ（TODO row 143「slot 5件」）の対象かつ、本タスクの指定ドラフト元（v121）に入力リストとして含まれない | V143（row 143） |"}
  - {target: -, status: hypothesis, text: "| S5 | R13: GT §2 のラベル欠落に `0x5072B0` 不在 | 反映先 = GT_CHEATSHEET §2 = **編集禁止（V143 担当）** | V143 |"}
  - {target: -, status: hypothesis, text: "| S6 | R14: v081 の `0x7B14BE`（2B 差）/ V5 表見出し `opid` / `cc×8` 飽和 | ドラフト元（v096 残1 / v094 §e R-f/R-g）が本タスクの指定ドラフトリスト外、対象ファイル（`v081_shader_ini_residual.md` / `v005_ghidra_gaps_report.md`）も B グループ対象外 → 「不明ならスキップ」に該当。**部分的カバー**: `0x7B14C0`（正値）は本タスクで docs へ挿入した (4c) 表 I6 行に反映済み | 親セッションで可否裁定（v096/v094 ドラフトを明示した再タスク） |"}
  - {target: -, status: hypothesis, text: "| S8 | b16 §4-3（行 203）の「種別 0x12 の**グローバルレジストリ**（[0xba9de4]…）から引く」表現 | v138 §3 訂正表の対象は §2-4 / §2-5 / §4-1 の 3 行のみで §4-3 は明示されていない（訂正表外のため未編集） | 次ラウンドで v138 §3 の追記対象に含めるか裁定 |"}
  - {target: -, status: hypothesis, text: "| docs SHA256 | `1B9E3DFF…40627` → **`f7f09ffecb569898186eb943c07909f1c8948f0947e3d2195688cd3f3dbbb770`**。bak16 との difflib 突合で **差分ハング = 予定 6 件のみ**（予定外差分 0） |"}
値表: claims.tsv#10298-10324, targets.tsv

# v167_v144_apply_log.md — V144【要承認】訂正束14件 + V136 (4c) の適用ログ

- 適用日: 2026-10-28 / 担当: 訂正適用担当サブエージェント（承認済み: TODO serial 144 / V144、ユーザー承認 2026-10-28 得済）。
- 作業内容: `tmp/re/x001_data_relmap.md` §2.3(b) の「誤り確定済・未反映」束 + 入力で指定されたドラフト元の訂正を、**既存文書へ機械反映のみ**（新規分析ゼロ・行順入れ替え/再フォーマットなし・置換/挿入のみ）。
- 着手時儀式: `python "%TEMP%\opencode\probe_harness.py" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015 impl）。
- 禁止事項遵守: git 無 / `TODO_re49.md`・`session-memory.json`・`plan.md` 無変更 / **`GT_CHEATSHEET.md` 無変更（V143 管轄）** / ESM 再スキャン無 / 新規分析無 / `handover_20261025` 系無変更（relmap に当該ファイル編集の指示なし）。
- ベースライン: `round_verify.py` 着手前 = ALL OK、docs 事前 SHA256 `1B9E3DFFA550478587031E4495A7EE7AF01145F1C3B4771A2E40E75C3FD40627`（v136 §1 の記載値と実測一致）。

---

## 1. バックアップ一覧

| 対象 | バックアップ | 事前サイズ | 採番根拠 |
|---|---|---:|---|
| `docs/RE_EXE_REPORT.md` | **`RE_EXE_REPORT.md.bak16`** | 1,029,892 B | 既存は `.bak15` のみ（実測）→ 最大番号+1 = 16 |
| `tmp/re/b14_slot_method_map.md` | `b14_slot_method_map.md.bak_apply1` | 29,283 B | B グループ規定（.bak_apply1） |
| `tmp/re/b04_list_push_callers.md` | `b04_list_push_callers.md.bak_apply1` | 36,019 B | 同 |
| `tmp/re/b15_push_datatype_flows.md` | `b15_push_datatype_flows.md.bak_apply1` | 25,518 B | 同 |
| `tmp/re/b09_opcode_categories.md` | `b09_opcode_categories.md.bak_apply1` | 95,442 B | 同 |
| `tmp/re/b12_command_types.md` | `b12_command_types.md.bak_apply1` | 32,393 B | 同 |
| `tmp/re/b13_nonrtti_vtable_classes.md` | `b13_nonrtti_vtable_classes.md.bak_apply1` | 82,532 B | 同 |
| `tmp/re/b16_alarm_masks.md` | `b16_alarm_masks.md.bak_apply1` | 21,237 B | 同 |
| `%TEMP%\opencode\b13_final_table.md` | `b13_final_table.md.bak_apply1` | 21,979 B | **relmap R7 が明示した反映先**のため .bak 付与で適用（裁定 §3 参照） |

- 全 9 件とも事前コピー済み。途中崩壊時の復元先 = 上記（本ラウンドでは**復元発生なし**）。

---

## 2. 適用表（全 30 操作 / 全件成功・skip 0）

### 2.1 `docs/RE_EXE_REPORT.md`（CRLF 維持・bare LF 0、7 操作）

| # | 箇所（適用後行） | アンカー実測 | before → after 摘要 | 出典 | 結果 |
|---|---|---:|---|---|---|
| D2 | §35.5 行 5798（コード内コメント） | 1 | `CALL 0x00981FB4 ; 初期化完了通知／登録` → `; atexit 登録（第1引数=終了時関数。V126 訂正）` | v126 §10-4 | OK |
| D1 | §35.5 行 5817–5818（箇条書き 2 行） | 1 | `FUN_00981FB4 = **初期化完了通知／登録関数**（第1引数=動的初期化テーブル領域のエントリ VA…）` → **`atexit` ラッパ**（第1引数=終了時に呼ぶ関数/destructor thunk、戻り値 0=成功/-1=失敗、登録本体 `FUN_00981F78=_onexit`、引数領域 0x00A220E0〜0x00A22150）+ 「旧記述は誤り・初期化テーブル走査は FUN_00981C6B」の訂正注記 | v126 §6/§10-4 | OK |
| D3a | §70.10 行 11987（一覧） | 1 | 項目「`0xA28860..0xA2D184` 初期化配列を走査する起動コード / 」を**除去**（V126 で決着: 走査者は 0x981C6B のインラインループ） | relmap C12/R4, v126 §5 | OK |
| D3b | §70.10 行 11987（一覧） | 1 | 項目「`0x981FB4`・`0x981F78` の役割 / 」を**除去**（＝指定の「3 項目」= ①A28860 走査起動コード ②0x981FB4 ③0x981F78。docs 上は2 サラ区切りエントリ、本 2 操作で 3 問を除去） | relmap R4, v126 §10-4 | OK |
| D4 | §70.15 (6)-3 行 12235 の直後（新行 12236） | 1 | 末尾へ「→ **V137 で解決（本項はクローズ）**: `FUN_0050FF70 → FUN_00441850` 経路は存在しない。実呼出しは `FUN_005101E0`（opid 0x118 `SetLightingPasses`）内の 0x5103EB。dec_index 欠落（1,132 の一例）による直前ヘッダ誤帰属が v080 の前提 = 帰属バイアスの誤り。svs 同定（+0x18=0x50FF70）自体は正しい」を**追記**（(6)-4 既存のクローズ表記に同型） | v137 §2 | OK |
| D5 | §59.3 行 10120 | 1 | `obj+0x44 のフラグビットを直接 test/set` → **test=0x4D8260（→0x41F830、extra type 0x13 の node+0xC）/ clear=0x4D82E0（→0x423E50）、OnActivate は test→clear×2、set=0x4D8270（→0x423DF0、呼出しなし）、格納先は extra 0x13 ノード** の訂正注記付きに置換 | v138 §3 行260 | OK |
| D6 | §70.16 行 12310–12336（(4c) 見出し=12310 / 末尾空行=12336 / `#### (5) 残作業`=12337） | 1（`(4c)` 事前 0） | anchor `#### (5) 残作業` 直前へ **(4c) 全文 26 行＋空行 1 行 = 27 行**を挿入。挿入後 assert: `(4c)`=1 / `#### (4c) 無名 gap 新实例`=1 / anchor=1 / 行数増分 +27。**注**: 初回挿入は末尾空行の付与が不足（+26）だったため、直後に空行を補正して v136 §2 仕様（27 行）へ一致 | v136 §2/§5 | OK（補正込み） |

- docs 構造検証（適用後）: **1,036,051 B / 12,347 行 / CRLF・bare LF 0**、事前 1,029,892 B / 12,319 行 から **+28 行（D4 +1, D6 +27）**、旧誤記文の残存 = 0（`初期化完了通知／登録関数（第1引数…` 0 / §70.10 除去 2 項目 0 / `フラグビットを直接 test/set する` 0）。
- SHA256: 事前 `1B9E3DFF…40627` → **事後 `f7f09ffecb569898186eb943c07909f1c8948f0947e3d2195688cd3f3dbbb770`**（変更内容 = 上記 7 操作のみ。difflib 突合でハング 6 件以外の差分 0 を確認）。

### 2.2 b 系文書（LF 維持、23 操作）

| # | 文書・行 | アンカー実測 | before → after 摘要 | 出典 | 結果 |
|---|---|---:|---|---|---|
| B14-1 | `b14_slot_method_map.md` §1.2 行 99（0x154 行内） | 1 | `TESForm 系(30) → 0x4B3750（上記モデルパス系 [未同定]）` → 「**訂正: 0x4B3750 は +0x154 に不在**（登録は +0xEC のみ 30 件、+0x154 は 30 中 29 が oor。唯一 range 内の TESGrass = 0x4AED00 は既述）」 | b27 V-27b | OK |
| B14-2 | 同 §5-6 行 269 | 1 | `静的キャスト（castType=1）の分布は未計測` → 「**訂正: castType=0 = 1,499 / castType=1 = 0 件 / 復元不能 320（母数 1,819）**。旧見立ては capstone 10 進表示 bug の錯覚。`call 0x9832E6` の 1,819 vs 1,818 も skipdata×チャンク境界で解明済」 | b27 V-27g/§9.1 | OK |
| B04-1 | `b04_list_push_callers.md` §8-2 行 372 | 1 | `コンテナ入手経路が 45 件未特定` → 「**訂正: 45 は再現計測のない過大値、正 = 当時実測 33 件 → b15 再測で残 1 件（0x4B0906 OOM）。以降 45 は引用しない**」（後続の +0x40/ラッパ文は不変） | b28 §5 | OK |
| B15-1 | `b15_push_datatype_flows.md` §7-4 行 196 | 1 | `no-local-def→param 判定 3 件は裏取り未実施` → 「**訂正: 1 件誤り・2 件は引数番号訂正** — 0x67D021=誤り（実体ローカル entry−4）/ 0x6802CA=正当・**arg4**（旧 arg17 は誤り）/ 0x4416C3=正当・**arg0**（旧 arg1 は誤り）。根因 = 別パスの ret で線形 esp 追跡が失効」 | b28 §2–3 | OK |
| B15-2 | 同 §7-7 行 199 | 1 | 末尾へ「→ **V144 で b04 §8-2 を 33→1 へ訂正し 45 を撤回済み**（b28 §5）」を**追記**（b04 と矛盾しないよう内部整合を確保） | b28 §5 | OK |
| B09-1 | `b09_opcode_categories.md` 行 619 | 1 | `確度内訳: 確定 326 / 推定 174 / 未分類 1` + 訂正注記「**47 件が確定昇格（帯内 47 = A1 22 + 3軸 25）→ 残 127（純推定 112 + 準確定 9 + コンソール帯 6）。修正後 = 確定 373 / 準確定 9 / 推定 118 / 未分類 1（計 501）**」 | b21 §3 | OK |
| B09-2 | 同 行 690 | 1 | `確度は確定 326 / 推定 174 / 未分類 1` に同一訂正注記を**追記** | b21 §3 | OK |
| B12-1 | `b12_command_types.md` §4 行 237 | 1 | 帯確度 `確定 200 / 推定 168 / 未分類 1` → 「**訂正: 確定 247 / 準確定 9 / 推定 112 / 未分類 1**（変化前 200/168/1、計 369 ✓）」 | b21 §3 帯表 | OK |
| B12-2 | 同 §4 表 D 行 247 | 1 | `→ 裏取り不可（b09 の「推定」を維持）` → 「**訂正: 34/35 解消 — 25 確定 / 9 準確定（ドメイン実証）/ 維持は DropMe 1 件のみ**」 | b21 §3 | OK |
| B12-3 | 同 行 252 | 1 | `D の 35 件（裏取り不可・b09 推定のまま）:` → 「D の 35 件（**訂正: 34/35 解消…旧「裏取り不可」は撤回**。以下は D 判定時の 35 件一覧）:」（一覧本体は不変） | b21 §3 | OK |
| B12-4 | 同 未分類表 行 259 | 1 | `外部呼出の証拠が存在せず裏取り不可` → 「**外部呼出の証拠はないが実行時挙動は確定**（impl 0x977C50 = `mov al,1; ret` の no-op）。意味論未確定・b09「未分類」は維持。旧「裏取り不可」は撤回」 | b21 §5 | OK |
| B12-5 | 同 §5 結論 3 行 267 | 1 | `22 件は確定へ昇格可、111 件は実装パターンのみ確定、35 件は不可、TrapUpdate は裏取り不可` → 「22 件（A1）は**確定昇格**、111 件（A2）は実装パターンのみ確定、**D35 = 25 確定 / 9 準確定 / 1（DropMe）維持**、TrapUpdate は**実行時 no-op が確定**（意味論未確定）」+ 訂正注記 | b21 §3/§5 | OK |
| B13-1 | `b13_nonrtti_vtable_classes.md` §6-3（残留 3）行 730 | 1 | 「`I@` はレジストリ固有の接頭辞・suffix 共有の可能性で未確認」→「**訂正（b26 §4）: I@ = float π 定数（0x40490FDB の bytes `49 40`）混入の錯覚で実名は +2 偏移の plain name / Khk = float 0x4B800000 末尾 `4B` 混入で実名 `hkMoppBvTreeShape` / HK_DISPLAY_PLANE は実在の大文字リテラル。suffix 共有仮説は誤り**」 | b26 §4.1–4.2/§4.5 | OK |
| B13-2 | 同 §3.4 行 106（ICF 記述） | 1 | `不一致はすべて /OPT:ICF 統合…（GT §6 の既知罠と同型）` → 「不一致は filter 系 4 件 + hkBaseObject。**訂正（b26 §3.3-A）: ICF 統合による不一致と解した旧記は誤り（base phase の RTTI 書込を primary と誤認した検証側の罠）、{name,fn} 対応は 4 件とも妥当**」 | relmap R7 + b26 §3.3-A（裁定 §3） | OK |
| B16-1 | `b16_alarm_masks.md` §2-4 行 149 | 1 | `0x41e920 はグローバル種別 0x12 のエントリを引く解決ルーチン` → 「**訂正: `BaseExtraList::GetExtraData(0x12)`（this=form+0x44、per-TLS キャッシュ + presence bitmap + リンクリスト）。グローバルレジストリではない**」+ wrapper 群注記 | v138 §3 行257 | OK |
| B16-2 | 同 §2-5 行 157（asm コメント） | 1 | `push 0x100 ; ← vcall の第2引数` → `; 0x4fbf90 の arg3 = mask（訂正: vcall の引数ではない）` | v138 §3 行258 | OK |
| B16-3 | 同 §2-5 行 158（asm コメント） | 1 | `push eax ; vcall の第1引数` → `; 0x4fbf90 の arg2 = container（訂正: vcall の引数ではない）` | v138 §3 行258 | OK |
| B16-4 | 同 §2-5 行 165 | 1 | `push 0x100 が vcall を介してスタックに残り…` → 「**訂正: push 2 個は vcall より先に積む 0x4FBF90 の arg3/arg2、vcall 自体は 0 引数（add esp,0xc は emit の 3 引数分）。mask=0x100 結論は維持**」 | v138 §3 行258 | OK |
| B16-5 | 同 §2-5 行 167 | 1 | `mask 0x100 は vcall +0x170 の第2引数としても共通` → `mask 0x100 は 0x4FBF90 の arg3 であり vcall の引数ではない（vcall は 0 引数）` | v138 §3 行258 | OK |
| B16-6 | 同 §4-1 行 201 | 1 | `2..6 が「警報の関係種別」を指すと解される…local_10 の解釈未確定` → 「**訂正: arg1 = "Crime Type"（argdesc 実測）、2..6 = 実行時 crime type 0..5（1-based）。local_10 の 1/0x400000/0/0 は式 2^(22*(v+1)) の帰結（v=-1→1, v=0→0x400000, v≥1→u32 0）で v≥1 は構造上死**。残は enum 基底（V-138b）等」 | v138 §3 行259 | OK |
| FT-1 | `%TEMP%\opencode\b13_final_table.md` 行 3（表 #1） | 1 | `` `I@hkSphereMotion` `` → `` `hkSphereMotion` `` | b26 §4.5 | OK |
| FT-2 | 同 行 76（表 #74） | 1 | `` `KhkMoppBvTreeShape` `` → `` `hkMoppBvTreeShape` `` | b26 §4.5 | OK |
| FT-3 | 同 行 78（表 #76） | 1 | 推定クラス `不明` → `` `hkBsdSocket` ``（確度 `中` → `中〜高`、vtable `0xaa28fc` = Y の primary） | b26 §4.5/§4-D | OK |

- 全 23 件ともアンカー出現回数実測 **== 1** でのみ置換。行順入れ替え・再フォーマットなし（全件 1 行置換、行数変化 0。difflib 差分 = 各ファイルとも置換ハングのみ）。
- 適用後サイズ: b04 36,558 / b09 95,874 / b12 33,142 / b13 83,348 / b14 29,913 / b15 26,141 / b16 22,039 / b13_final_table 21,989 B（いずれも **CRLF 0 = LF 維持**、UTF-8 再読込 OK）。

---

## 3. 裁定（relmap と突合した適用可否判断）

1. **§70.10「3 項目の除去」の解釈**: relmap C12/R4 の「3 項目」を、V126 が決着させた **3 問** = ①`0xA28860..0xA2D184` 初期化配列を走査する起動コード（v126 §5: 走査者は 0x981C6B）②`0x981FB4`（=atexit）③`0x981F78`（=_onexit）と裁定。docs 上は②③が「`0x981FB4`・`0x981F78` の役割」の 1 エントリに合体しているため、**2 サラ区切りエントリを除去 = 3 問除去**（D3a+D3b）。V142 が言及する「AV コード名テーブル」は出典が v142/v094（本件の出典 v126 §10-4 の範囲外）のため**除外**。
2. **b13 の ICF 訂正の適用先**: relmap R7 の反映先は「b13 §6-3」だが、b13 の §6-3（残留 3・行 730）には suffix 仮説のみが記載され、**ICF 主張の実体は §3.4 行 106 に実在**（b26 §3.3-A もこれを「b13 §6-3」と呼んでいる）。同一の誤り確定項目として行 106 へ適用（B13-2）。
3. **b13_final_table.md の適用可否**: B グループ対象は tmp/re の b 系だが、relmap R7 が反映先として**明示**しているため、「relmap の指示がある場合のみ .bak 付きで」の例外規定に該当と裁定 → `.bak_apply1` 付与のうえ適用（FT-1〜3）。
4. **b15 の arg17**: b15 本文に `arg17` の字面は**不在**（判定は §7 の残留 4 に集約）。同項目行を b28 §2–3 の訂正文で置換して反映（B15-1）。
5. **b16 の適用**: relmap R リストに b16 行は無いが、タスク入力が v138 §3 訂正表（b16 3 行 + report §59.3）を明示し、B グループ対象リストにも b16 を明記しているため適用（B16-1〜6 = 3 訂正行を 6 置換で反映）。

---

## 4. スキップ一覧（適用せず・理由付き、全 11 グループ）

| # | 項目（relmap/入力） | スキップ理由 | 残置先 |
|---|---|---|---|
| S1 | **15 件目: 名前付きヘッダ件数 684→767 / 21,149→21,232**（v155） | `docs/RE_EXE_REPORT.md`（および `docs/` 全体）に**該当表記が存在しない**（`684` の件数表記 0 / `21,149`・`21149`・`名前付きヘッダ 684` すべて出現 0。`684` の生ヒット 7 件はすべてアドレス `FUN_005a6840` 等）。置換先が存在しないため適用不可 | 該当表記の実在箇所は `tmp/re/v090_b350d8_triangle.md` L20/L243 のみ = **編集対象リスト外**のため未編集。v155 S1 の「docs 等の該当表記」の前提は要再確認（親セッション判断） |
| S2 | R1: GT slot 5語（+8/0xA0/0x2D0/0x36C/0x190）→ GT §4.1 + RE_EXE_REPORT §17.2/§41.3 | GT_CHEATSHEET は**編集禁止（V143 担当）**。report 側（§17.2/§41.3）は V143 バッチ（TODO row 143「slot 5件」）の対象かつ、本タスクの指定ドラフト元（v121）に入力リストとして含まれない | V143（row 143） |
| S3 | R2: GT 新規不整合 A–F（report L7503 vs L1669/L1071 等） | relmap 上「**裁定待ち**」= 誤り内容自体が未裁定（V144 対象の「誤り確定済み」に該当しない） | 親セッションの裁定 → 後続タスク |
| S4 | R12: handover `session_B_summary.md` L43/44/49 の slot 記載 | relmap の反映先は **GT_CHEATSHEET §7 注記 = V143 管轄（GT 編集禁止）**。handover ファイル自体を書き換える指示は relmap になし（出典は v121 §4 で「GT §7 への注記」提案） | V143 / F5 |
| S5 | R13: GT §2 のラベル欠落に `0x5072B0` 不在 | 反映先 = GT_CHEATSHEET §2 = **編集禁止（V143 担当）** | V143 |
| S6 | R14: v081 の `0x7B14BE`（2B 差）/ V5 表見出し `opid` / `cc×8` 飽和 | ドラフト元（v096 残1 / v094 §e R-f/R-g）が本タスクの指定ドラフトリスト外、対象ファイル（`v081_shader_ini_residual.md` / `v005_ghidra_gaps_report.md`）も B グループ対象外 → 「不明ならスキップ」に該当。**部分的カバー**: `0x7B14C0`（正値）は本タスクで docs へ挿入した (4c) 表 I6 行に反映済み | 親セッションで可否裁定（v096/v094 ドラフトを明示した再タスク） |
| S7 | v138 §3 表の **b11 行 2 件**（Appendix の mask2 行ずれ / §3.1 histogram「mask 1: 2 件」→ 4 件） | `b11_event_bit_setters.md` は B グループ対象リスト（b14/b04/b15/b09/b12/b13/b16）外かつ relmap R リスト外 | 親セッションで対象追加の要否裁定 |
| S8 | b16 §4-3（行 203）の「種別 0x12 の**グローバルレジストリ**（[0xba9de4]…）から引く」表現 | v138 §3 訂正表の対象は §2-4 / §2-5 / §4-1 の 3 行のみで §4-3 は明示されていない（訂正表外のため未編集） | 次ラウンドで v138 §3 の追記対象に含めるか裁定 |
| S9 | b10（入力 B リストの「b10?」） | relmap §2 に対応する「誤り確定」項目が**存在しない**（該当なし） | — |
| S10 | `GT_CHEATSHEET.md` 全体 | **編集禁止（V143 の担当）** → 無変更（A2 の「訂正適用待ち 11 件」は未着手のまま） | V143 |
| S11 | `TODO_re49.md` / `session-memory.json` / `plan.md` / git / ESM / func_list_new.txt | 本タスクの禁止事項 → 全て無変更（round_verify の TODO 検査も 570 行のまま ALL OK） | — |

---

## 5. 検証結果

| 検証 | 結果 |
|---|---|
| `probe_harness.py selftest`（着手時） | **4/4 PASS** |
| `python "%TEMP%\opencode\round_verify.py"`（全適用後・最終実行） | **`== RESULT: ALL OK ==`**（docs lines=12347 / crlf=True / baks=2、TODO 570 行、他 docs 4 件 OK） |
| docs CRLF 構成 | **bare LF = 0**（事前・事後とも。書込は毎回テンポリ経由のアトマス替 + 検証） |
| docs 行数増分 | 12,319 → **12,347（+28 = D4 +1 / D6 +27）**。v136 §5 の「(4c) 挿入 = 27 行」と一致 |
| docs SHA256 | `1B9E3DFF…40627` → **`f7f09ffecb569898186eb943c07909f1c8948f0947e3d2195688cd3f3dbbb770`**。bak16 との difflib 突合で **差分ハング = 予定 6 件のみ**（予定外差分 0） |
| 適用/スキップ突合 | **適用 30 操作成功（docs 7 + b 系 23）/ スキップ 11 グループ（上表 S1–S11、全件理由付き）**。アンカー ==1 以外での失敗・スキップは 0 |
| relmap §2.3(b) 14 件の消化 | 適用 9 件（R3, R4, R5, R6, R7, R8, R9, R10, R11）/ スキップ 5 件（R1, R2, R12, R13, R14 = 上表 S2–S6）。**加えて**指定ドラフト由来: report §59.3（v138）、b16 3 訂正行（v138）、V136 (4c)、15 件目（S1=スキップ）を処理 |
| b 系改行コード | 全 8 ファイル **CRLF 0 = LF 維持**、UTF-8 再デコード OK、行順入れ替え・行数変化なし |
| 復元発生 | **なし**（途中崩壊なし。`.bak16` / `.bak_apply1` ×8 は保持） |

---

## 6. 成果物・証跡

| 種別 | パス |
|---|---|
| 本ログ（新規） | `C:\Users\hiroki.kogarumai\Oblivion_Android\tmp\re\v167_v144_apply_log.md` |
| docs 適用スクリプト（新規・%TEMP%） | `%TEMP%\opencode\v167_apply_docs.py` → `%TEMP%\opencode\v167_docs_log.json` |
| b 系適用スクリプト（新規・%TEMP%） | `%TEMP%\opencode\v167_apply_bfiles.py` → `%TEMP%\opencode\v167_bfiles_log.json` |
| docs 事後チェックスクリプト | `%TEMP%\opencode\v167_docs_postcheck.py` |
| 事前バックアップ | `docs/RE_EXE_REPORT.md.bak16`（1,029,892 B）+ 各 `.bak_apply1` ×8 |
| 読取のみ | `tmp/re/x001_data_relmap.md`, `v126_bind_crt_bootstrap.md`, `v137_v80_global_residuals.md`, `v138_b16_alarm_residuals.md`, `b27_slot_residuals.md`, `b28_push_caller_residuals.md`, `b21_speculative_backing.md`, `b26_nontt_class_names.md`, `v155_label_ledger_union.md`, `v136_doc_append.md`, `TODO_re49.md`（serial 144 行・読取のみ） |
