# longrun_state — 長時間キューの再開点（追跡下の正本）

- 取得: 2026-12-10 15:40 JST 時点の `tmp/re/00_longrun_state.md` の写し。
- `tmp/re/00_longrun_state.md` は `.gitignore:81`（`/tmp/re/*`）で追跡外のため、セッションが落ちると復元できない。本ファイルを再開点の正本とする。
- 以後の更新は本ファイルに行う。`tmp/re` 側は RE 走行レーンの作業用スクラッチで、正本ではない。
- 内容は取得時点の snapshot。RE レーンが v801 以降を進めた場合は、その裁定ファイル（`tmp/re/*.md`）を正として本ファイルへ追記する。
- `tmp/re` の走行中レーンが専有するファイルには触らない（この写しの取得時点で v793〜v800 は完了・`HEAD==origin==81212636`）。

---

## L2 enable（2026-12-10）— `v784` 起動

- **L2 enable（人間承認、2026-12-10）**。`app/` の編集禁止を解除。適用順は `v784`（`t#235` → 前後比較 → `#234⑤` → J → Part B D10 先頭）。
- **編集可**: `app/src/main/cpp/engine/renderer.cpp` と `v784` 表の対象（`ui_draw_helper.h`/`ui_draw_helper.cpp`/`race_sex_panel.cpp`/`loading_screen.cpp`/`ui_inventory_panel.cpp`）。
- **触らない**: `rust/`・`tools/`（実装セッションの持ち物）、`app/src/main/cpp/assets/esm_reader.cpp`。上記以外の `app/` は必要時に個別確認。
- **適用規約**: ①直前に `git apply --check`（`v784` §0）②`grep '^@@'` で 3 ハンクが `onTouchEvent` 内か確認③`git status --porcelain` で `renderer.cpp` 未変更確認④前後比較は**必ずペア**⑤commit はパス列挙で `renderer.cpp` 単独（`git add -A` 禁止）⑥巻き戻しは `git checkout -- <file>`（`git checkout .` 禁止）⑦commit 前に `git fetch`＋`HEAD==origin`。
- **state 更新は専用 commit**（裁定 3）。この記録の `HEAD_before_this_commit=349d507d`。
- デバイス: `emulator-5554` 無し、実機 2 台（`G0011K0602760BPN`=KFMAWI / `192.168.16.157:5555`=Echo Show 5）。`t#235` はコード差分で足りる。実機確認段（`#234⑤` 以降）は空き確認の上で後段に置く。

---

## L2 適用 landing（2026-12-10）

- **S（`t#235`）**: `454d3c5f` — `renderer.cpp` 単独（3 ハンク、57+/2−）。`Renderer::onTouchEvent` に gesture owner ラッチ（DOWN で panel 矩形/title を判定 → MOVE/UP/CANCEL は保持、UP/CANCEL/BACK で解除）。証拠 `docs/evidence/t235/t235_applied.diff`。ビルド OK（`gradlew.bat assembleDebug` 21m47s）。
- **`#234⑤`**: `af248175` — `UIDrawHelper::canvasScale(W,H)=min(W/1280,H/960)`（**cap 無し**、非正→`1.0`）を `ui_draw_helper.h/.cpp` に新設、`RaceSexPanel::layoutScale()` を委譲。机上一致 1920×1200→`1.25` / 1280×960→`1.0` / ガード→`1.0`。証拠 `docs/evidence/234/canvasScale_234_5.diff`。ビルド OK（15m13s）。
- **J**: `16fc1aee` — `loading_screen.cpp`（`render`/`renderSymbol`/`renderProgressBar`/`renderMessage` の 4 サイト）＋ `ui_inventory_panel.cpp`（`onScreenResize` 1 サイト）を `canvasScale` へ。証拠 `docs/evidence/234/j_canvasScale.diff`。ビルド OK（1m57s）。
- **`#234⑤` 注記**: `c539f11a` — `canvasScale` のガード後三項が防御専用（死分岐）と 1 行注記。
- **Part B D10**: `891bbe8b` — `drawGenericBackground` の辺の長さ軸 UV を `1.0f` → `length/fileAxis`（top/bottom uMax, left/right vMax）へ。既定パネルで top/bottom u=`800/1024`=`0.781`、left/right v=`500/1024`=`0.488`。隅・center は不変。証拠 `docs/evidence/234/d10_9slice_uv.diff`。
  - **設計（`v745`）からの逸脱**: 設計は `glGetTexLevelParameteriv(GL_TEXTURE_WIDTH)` で寸法取得だが、`GLES3/gl3.h` に `GL_TEXTURE_WIDTH`/`GL_TEXTURE_HEIGHT` が無く**ビルド不能**（トークンは `gl31.h`/`gl32.h` のみ）。→ 既存の `TextureLoader::getTextureSize`（アップロード時登録の寸法キャッシュ、`ui_component.cpp:240` 等と同型）へ適応。UI スライスは `loadTextureFromAsset` 経由で登録済み。未登録は `0..1` フォールバック。
  - ビルド OK（1m4s）／ホストテスト **ALL GREEN**（`RaceSexPanelTests` 158/158）。
  - **条件 follow-up**: `222aecbb` — `textureAxis` ヘルパ抽出（挙動不変）。**条件 1（GL 二次手段）は未達**: `gl3.h` に `glGetTexLevelParameteriv` と `GL_TEXTURE_WIDTH/HEIGHT` の両方が無く、host スタブ `gl31.h` は空・`host_gl_stubs.cpp` に no-op 無し（`tools/` 範囲外）。→ 一次=`TextureLoader::getTextureSize`、二次=`0..1`。条件 2/3/4/6 を `v745` 追補 2 に記録（9 スライスは別ファイル／`[esi+0x40]` 定数は現行 caller で妥当／`reloadAllAssets` は `s_textureSizes` を消さない＝失効漏れの余地あり（`[未確定]`）／caller 15 件）。
- **未確認（実機）**: S の受入 3 点（①押下 marker ②パネル外 title ③owner 一貫）、`#234⑤`/J の実機一致（1920×1200 で `s`==1.25 / 1280×960 で `s`==1.0）、D10 の画素差（E11a/b/c）。`v784` §3 に従い `pm clear` から既定経路 3 run、`adb shell wm size`＋inset を `docs/evidence/` に残す。ホスト緑を完了と呼ばない。
- **次**: Part B D1〜D9（D10 は landing 済み）。

---

# 00_longrun_state — 長時間キュー 再開点（唯一の resume point）

最終更新: 2026-12-09（静的事項フェーズ終了・L2 待ち）。**次に読む者はここから始める。**

## 運用
- 単一オーケストレータ（メイン）が `## キュー` を上から順に消化。独立項目はサブレーンに最大 6 本まで並行。
- 1 項目完了ごとに: 裁定ファイル → `python3 scripts/precheck.py <files>` → 台帳追記 → `git commit -m ... -- <paths>`（パス列挙のみ）→ push → `HEAD==origin` 確認。
- 迷ったら `## 分岐の既定` に従う。既定が無い分岐だけ `tmp/re/HALT.md` に書いてその項目を飛ばす。
- 進捗は本ファイルに 1 行ずつ追記。

## 分岐の既定
- trait 読み手 0 件 → `[確定(命令)(negative)]` を書いて次へ。
- 関数 0x800 超 → `instruction_address` で中心を切り `next_call` で分割。
- 同一項目 3 回失敗 → `[未確定]`＋探した範囲を書いて閉じ、次へ。
- 数値が 2 通り → 両方残して `[未確定]`。
- 既存 canon と矛盾 → 「矛盾」と書き、既存側を書き換えず両論併記で次へ。
- `index.lock` 衝突 → 数秒待って 1 回だけ再試行。

## 禁止
- `app/` `rust/` `tools/` 編集。端末/エミュレータ使用。原本 exe/ESM/BSA 上書き。
- `xrefs` 0 件を「無い」の根拠にしない。`partial` を「存在しない」と読まない。
- task-id 一括書換（全レーン 0 本になってから）。走行レーン範囲（下記専有）には触らない。

## 走行中レーン（専有・終わるまで触らない）
| レーン | 専有ファイル | 状態 |
|---|---|---|
| N (#236) | `tmp/re/v750_bhk_legacy.md` | 走行中 |
| item4 (#16) | `tmp/re/v752_class_cmp.md` | 走行中 |
| item5 (#20) | `tmp/re/v753_b39440_cmp.md` | 走行中 |
| item6 (v714) | `tmp/re/v754_derived_recalc.md` | 走行中 |
| K (#入力名) | `tmp/re/v749_input_names.md` | **完了** commit `9f8aaf0e` |
| M (task-id) | `docs/task_id_map.md` | **完了** commit `5b8ddedd` |
| L (Part B) | `tmp/re/v745b_partb_scope.md` | **完了** commit `22b3b0dc` |
| O (#225) | `tmp/re/v751_pressed_order.md` | **完了** commit `55bdc583` |

## キュー（上から順・走行レーンが空いたら起動）
| # | 項目 | ファイル | 状態 |
|---|---|---|---|
| v755 | 9-slice crop/UV 確定 | `tmp/re/v755_9slice_uv.md` | 未着手 |
| v756 | `0xFD7`(pagenum) consumer | `tmp/re/v756_pagenum.md` | 未着手 |
| v757 | `0xFCA`/`0xFCB` 書戻し消費者 | `tmp/re/v757_fc_fca_readback.md` | 未着手 |
| v758 | `0xFEF`(pagecount) producer/consumer | `tmp/re/v758_pagecount.md` | 未着手 |
| v759 | `0x57E7C0` 外側ループ | `tmp/re/v759_frame_loop.md` | 未着手 |
| v762 | クランプ上下限の由来 | `tmp/re/v762_clamp_bounds.md` | 未着手 |
| v769 | 名前の「変更なし」判定（#20） | `tmp/re/v769_name_unchanged.md` | 完了 `211ab257` |
| v770 | MAG の onClick false 原因（#4） | `tmp/re/v770_mag_null.md` | 完了 `5276eec0` |
| v771 | bhk 全表 | `tmp/re/v771_bhk_table.md` | 完了 `91be0ee7`+`0c17e6ad` |
| v772 | コーパス補完（4 FAIL＋GMST＋NewFormula） | `tmp/re/v772_research_gmst.md` | 完了 `47689fe1` |
| v773 | ESM GMST 実値 | `tmp/re/v773_esm_gmst.md` | 完了 `6c1656fb` |
| v774 | 派生値関数の一族（#244→close） | `tmp/re/v774_derived_family.md` | 完了 `739b589f` |
| v775 | crop 消費側 | `tmp/re/v775_crop_consumer.md` | 完了 `72f64724` |
| v776 | `#BSSTREAMHEADER#` 見直し | `tmp/re/v776_bsstreamheader.md` | 完了 `296eb580` |
| v777 | A4 XML traits 文書 | `tmp/re/v777_xml_traits.md` | 完了 `43da4476` |
| canon | trait id 訂正（crop 4 値 vs filewidth/fileheight）＋D10 zoom/[esi+0x40] 保持 | `tmp/re/v723_9slice_consumer.md`/`v745a_d10_9slice_uv.md`/`v745b_partb_scope.md`/`v755_9slice_uv.md` | 完了 `aa73e244` |
| v778 | 文書⇔コード乖離の一覧（wraplimit/depth/pagecount/HAIR bit3） | `tmp/re/v778_doc_code_divergence.md` | 完了 |
| v779 | bhk 残差の振り分け（対象外/要検体/実装要） | `tmp/re/v779_bhk_residuals.md` | 完了 `b3d0fda1` |
| v780 | GMST キャッシュ表（global→editorID→値） | `tmp/re/v780_gmst_cache.md` | 完了 |
| v781 | テキスト描画の残差 4 点（raster/vtable 0xA68A70/out1/0x5B0E70） | `tmp/re/v781_text_residuals.md` | 完了 |
| v782 | scan 経路で落ちる 6 件（#236 残差） | `tmp/re/v782_nif_scan_gap.md` | 完了 |
| v783 | `0x522303 cmp [edi+0xc],0x7` と `0x5E3320 vfunc_0x170` の同定 | `tmp/re/v783_class_flag.md` | 完了 |
| v786 | `0x588C10` の母体クラス名（RTTI） | `tmp/re/v786_tree_class.md` | 完了 |
| v787 | GMST 不一致 226 件の一覧（#780 の運用規則） | `tmp/re/v787_gmst_mismatch.md` | 完了 |
| v788 | depth→y の波及と C の実体 | `tmp/re/v788_depth_parent.md` | 完了 |
| v789 | canon 整合監査（訂正残骸の一掃） | `tmp/re/v789_canon_consistency.md` | 完了 |
| v790 | trait 消費の 2 経路（即値 vs XML 名前解決） | `tmp/re/v790_trait_consumer_paths.md` | 完了 |
| v791 | 残る census 盲点（click/repeat/line/returnvalue） | `tmp/re/v791_click_line_repeat.md` | 完了 |
| v792 | メニュー cmd と clicked ゲート | `tmp/re/v792_menu_cmd_clicked.md` | 完了 |
| v784 | L2 適用ランブック | `tmp/re/v784_l2_runbook.md` | 完了 `42ecb090` |
| v785 | `+0x58`(y) の供給元 / `0x57E3F0`・`0x57E390` | `tmp/re/v785_y_value.md` | 完了 |

- v760（入力 5 成分名）/ v761（AttachChild 名）は **K（v749）完了により充足** → スキップ。

## メイン作業（キュー前後）
- [x] v723 canon 追記（port 要件）→ commit `b1183b63`
- [x] tsumugi #225 に v751 根拠の note 追記（#225 は既 archived・note 追加済み）
- [x] lane L D9（`TextMeasurer`）の production 明示を `v745` に追記 → commit `fde7774f`

## チェックポイント
- 2026-12-08T00:00 `init` — キュー開始・state 作成。走行 4 本（N/item4/item5/item6）。
- 2026-12-08T00:10 v723 canon 追記（port 要件）→ commit `b1183b63`（STATE はローカル追跡外）。
- 2026-12-08T00:10 lane K（v749）→ `9f8aaf0e` / lane M（`docs/task_id_map.md`）→ `5b8ddedd` / lane L（v745 追補）→ `22b3b0dc` / lane O（v751）→ `55bdc583` / lane P（v753）→ `8ec9e4f9`。
- 2026-12-08T00:15 v755 / v756 / v757 起動。走行 6 本（N/item4/item6/v755/v756/v757）＝上限。
- 2026-12-08T00:25 item4（v752_class_cmp, #16）→ `c8045418`。v758 起動。走行 6 本（N/item6/v755/v756/v757/v758）。
- 2026-12-08T00:35 item6（v754_derived_recalc）→ `52109255`。v759 起動。走行 6 本（N/v755/v756/v757/v758/v759）。残キュー: v762 のみ。
- 2026-12-08T00:45 lane N（v750_bhk_legacy, #236）→ `61ccb7d3`。v762 起動。**全キュー項目起動済み**。走行 6 本（v755/v756/v757/v758/v759/v762）。
- 2026-12-08T01:00 q v757（0xFCA/0xFCB readback）→ `5fde9e9b`。
- 2026-12-08T01:10 q v755（9-slice crop/UV）→ `664decb4`。**矛盾: 原作は 1:1、v723 port 要件2（0..1 伸縮）と不一致 → tsumugi #240 起票（両論併記・人間判断）**。走行 4 本（v756/v758/v759/v762）。
- 2026-12-08T01:20 q v756（pagenum）→ `fc639138`。
- 2026-12-08T01:30 q v758（pagecount）→ `2993cb10`。
- 2026-12-08T01:40 q v762（clamp bounds、**v748 §3 訂正**）→ `cad8acc0`。走行 1 本（v759）。
- 後: `## 総括` を追記し、未 commit が 0 であることを確認して停止（task-id 一括書換は次回・人間ゲート）。

## 第2波（2026-12-09）
- v767（`#234⑤` canvasScale）→ `5c4effab`＋lane U 追補 `06b3012d`（`s`＝`canvasScale`・**cap 外す最終裁定**）。
- v768（v763 追補）→ `d0ecb216`（`0x592755` は条件付き・別オブジェクト → **D6 は `parallax_x_` を残す**。v763 訂正）。
- v766（task-id 手作業）→ `f6be69da`＋`33bac9df`（regex 確認・除外追加）。
- メモリ: imozuru 調査＋訂正 `25216e71`/`dcd58f88`。
- v771〜v774 landing（bhk 全表 / コーパス / ESM GMST / 派生値一族）。**#244 close**（SkillUse 式）。
- v745 D6（x 状態）→ `05533329`（v768 で `parallax_x_` 残置に訂正）。v723 要件2 是正 → `81dc43f3`。
- 走行 5 本（2026-12-09）: v769（#20 名前変更なし判定）/ v770（#4 MAG null）/ v775（crop 消費側）/ v776（`#BSSTREAMHEADER#`）/ v777（A4 XML traits）。

---

## 総括（2026-12-08 キュー完走）

- **完走**: v755 / v756 / v757 / v758 / v759 / v762 の 6 項すべて landing。v760（入力名）/ v761（AttachChild）は **K（v749）完了で充足** → スキップ。
- **landing commit（本 run）**: v723 `ea852ee7`+`b1183b63` / v745 L `22b3b0dc`+D9 `fde7774f` / v749 K `9f8aaf0e` / v750 N `61ccb7d3` / v751 O `55bdc583` / v752 item4 `c8045418` / v753 P `8ec9e4f9` / v754 item6 `52109255` / v755 `664decb4` / v756 `fc639138` / v757 `5fde9e9b` / v758 `2993cb10` / v759 `8889a90a` / v762 `cad8acc0` / task_id_map `5b8ddedd`。
- **要人間判断**: tsumugi **#240**（9-slice 長さ軸 UV: 原作は 1:1、v723 port 要件2 は 0..1 伸縮）。
- **訂正**: **v748 §3 を v762 が `[確定(命令)(negative)]` 訂正**（`[esp+0x8]`/`[esp+0x18]` は x クランプの値）。
- **未確定（持ち越し）**:
  - 9-slice: `[esi+0x40]` を 1.0 以外にする経路、最終 raster `0x72A0F0`。
  - pagenum/pagecount: node+0x18 スキップ到達性、vtable `0xA68A70` クラス名、`P+0x0C` の意味。
  - `0xFCA`/`0xFCB`: 同一/次フレームの別、`0x5B0E70`/`0x5BACB0` 用途。
  - `0x57E7C0`: `FUN_4949E0` が毎フレームか（x32dbg 要）、node flag bit 体系。
  - clamp: offset（x:−2.0, z:+1.0）の由来、`+0x58`(y) の値。
  - bhk: 168B CInfo 末尾 16B、`2010`/`2014` 未バイト検証。
  - #16: `0x522303 cmp [edi+0xc],0x7`、`0x5E3320 vfunc_0x170` 名。 #20: `0x588C10` 木の母体クラス、`0xB39440` 実行時書換。
- **task-id 一括書換ドライラン（読み取り専用・未書き込み）**: 提案コマンドで **tokens=4973 / lines=3109 / files=561**。上位 = `STATE.md` 1903 / `docs/task_id_map.md` 292（**自己一致＝除外漏れ**）/ `tmp/re/v311_label_dispatch_crosscheck.md` 131 / `tmp/re/v236…` 57 / …。
  - **除外リストの不足**: `docs/task_id_map.md` 自身を除外に追加要。`#192`/`#193`→`t#78` 衝突未解決。→ **除外が揃っていないため書換本体は次回・人間ゲート**。
- **未 commit（追跡対象・私の成果ではない）**: `tmp/re/v738_depth_apply.md`（M）・`docs/agent/AGENTS.local.md`・`docs/gotchas.md`（他セッション）。`docs/evidence/230|234` の未追跡 PNG/logcat（他レーン）。私の v*.md 成果は全 commit 済み。`tmp/re/00_longrun_state.md` は .gitignore で**追跡外（ローカル）**。

## 追記（2026-12-09）— 統合指示の処理（v763-v766 / R/S/T）

- v763（`806ef22e`）: `0x57E7C0` は tile render より**前** → layout 勝ち。
- v764（`589e3be8`）: `t#235` パッチ（`renderer.cpp` 59 行・3 ハンク、`git apply --check` OK、基準 `806ef22e`）。
- v765（`d46d297f`）: bhk CInfo 末尾 16B（Motion/Deact/Solver/Quality＋Unused 12）。2010/2014 検体 0。
- v745 D10（`6ee9ad06`）: 9-slice crop 副矩形 UV パッチ設計（辺のみ。隅は既に crop）。E11 は `f6be69da`。
- v766（`f6be69da`）: task-id 手作業 3 件（#192/#193→t#78 衝突が実判断）。
- v738_depth_apply（`a5883f41`）/ supermemory sm doc（`4c0c9941`）も landing。
- #238/#239 削除・#16/#20/#227/#236/#241/#242 note・#240 close。
- **L2 到着後**: `t#235` 適用（v764）→ 比較 → `#234⑤` → J → Part B（**D10 先頭**、R の設計）。task-id 書換本体は人間承認後（3 分割）。

## 追記（2026-12-09 後半）— v769/v770/v775/v776/v777 完了＋canon 訂正

- v769（`211ab257`）: 名前確定は**無条件書込み**（`5CC272`）。「変更なし」比較は**プレースホルダ**（`0xB39440`="Enter character name."）用のエラーゲート。→ `#20` は「port は毎回書く」。
- v770（`5276eec0`）: MAG onClick ガード false は**既定経路で unreachable**（HUD 到達＝init 成功＝4 項 non-null）。**初期化順の欠陥でも未初期化でもない**。→ `#4` 前提（既定経路で null）は否定。実症状は別（`playerSpells.empty()` 等）。
- v775（`72f64724`）: crop 供給元=XML trait、`0x58F1AC` は命令×`FUN_0058E870`（1 呼び出し=1 区画）。
- v776（`296eb580`）: `BSStreamHeader` は実装済み・**walk 8032/8032** → 差し戻し不要。
- v777（`43da4476`）: `wraplimit`/`wraplines` 文書⇔コード乖離（コード正）。
- **canon 訂正（`aa73e244`）**: `0xFDA`/`0xFD9`=`cropx`/`cropy`（≠ filewidth/fileheight）。`filewidth`=`0xFE7`/`fileheight`=`0xFE8`/`zoom`=`0xFD2`。UV 分母=`texW×(zoom/100)÷[esi+0x40]`。D10 に zoom/[esi+0x40] 保持を追加。
- 走行 0 本。`HEAD==origin==aa73e244`。

## 静的事項フェーズ 終了（2026-12-09）

- **静的キューはここで尽きた**: v778（本便 landing）+ v789（canon 整合監査、**10 パターン**）で静的フェーズ終了。以降は **L2 待ち**。
- **再開方法**: `## キュー` は消化済み。L2 が来たら `tmp/re/v784_l2_runbook.md` の順（`t#235` → 前後比較 → `#234⑤` → J → Part B **D10 先頭**）。
- **L2 後の最初の作業**: `app/src/main/cpp` に v789 の 10 パターン走査（`tmp/re/v789_canon_consistency.md` §5）。コード内コメントの古い断定を先に掃く。
- **持ち越し（L2 外・検体/実機待ち）**: `#236` の `bhkPackedNiTriStripsShape` / `hkPackedNiTriStripsData`（検体 **0** → **検体が入ったら再受入**。「退行なし」に丸めない）、`#246`（MAG 実症状 → 実機ログ待ち）。
- **追加の静的依頼が来たら**: 「L2 後に回すか、独立か」を**先に判定**する。独立でないものを L2 適用中に積むと canon が動いて陳腐化する（ユーザー指示 2026-12-09）。
- **pagecount の確認（v790 で確定）**: `book_menu.xml:60/65/241` が `trait="pagecount"` で消費（XML consumer 3）。名前解決経路を命令で確認（登録 `0x58ABC6` → compile で id 化しノード `+0x18` → eval `0x58BEE0`→`0x58B220(this,id)` が slot 解決 → `copy` `0x58C381` / `lt` `0x58C595`）。**一般則**: 「即値 census の 0 は (a) C++ 即値読みの否定にすぎない（(b) XML 名前解決を測るまで consumer 無しと言えない）」を `v721`/`v777` に 1 行。`tmp/re/v790_trait_consumer_paths.md`。
- **v790 完了**（`v758`/`v756`/`v777`/`v721` 書き換え済み）、**v791 完了**（`v777` 追記。`clickedfunc` はボタン発火の中心ではなく **`id`(0xFA8) → メニュー cmd テーブル（vtable `+0xC`/`+0x10`）** が実体。`tmp/re/v791_click_line_repeat.md`）。**v792 完了**（`ebp`=`[TileMenu+0x44]`=**`Menu`**、click=**per-menu 仮想 `[vtable+0xC]`**、`[vtable+0x10]`=同 vtable 別スロット、`clicked`=**1/0 の数値パルス**。`tmp/re/v792_menu_cmd_clicked.md`）。

## 第3波（2026-12-09）— キュー v793〜v799（click / menu / selector）

- 運用: 単一オーケストレータ、独立はサブレーン最大 4。1 項目ごと 裁定 → `precheck` → 台帳 → パス列挙 commit → push → `HEAD==origin`。**L2 到着でキューを止め `v784` ランブックへ切替**（走行は landing まで待ち、新規起動しない）。
- 禁止: `app/`/`rust/`/`tools/` 編集、実装セッション持ち物の commit、原本上書き、`xrefs` 0 を「無い」の根拠、即値 census 0 を「consumer 無し」断定（v790）。
- 既定: trait C++ reader 0 → XML 名で 3 値分類（set-only は consumer 扱いしない）／既存 canon 矛盾 → 両論併記＋negative／同一項目 3 回失敗 → `[未確定]`。

| 項目 | 内容 | ファイル | 状態 |
|---|---|---|---|
| v793 | RaceSexMenu の click id と `me()` | `tmp/re/v793_racesex_click.md` | 完了 `7e74428d` |
| v794 | 残り 44 メニューの click id 集合 | `tmp/re/v794_menu_click_ids.md` | 完了（候補抽出） |
| v795 | class id とファクトリ（`0x587D20` / `0x587B20`） | `tmp/re/v795_class_factory.md` | 完了 |
| v796 | セレクタ群（`me()`/`this()`/`parent()`…） | `tmp/re/v796_selectors.md` | 完了 |
| v797 | `user0..user9` の全 XML site 分類 | `tmp/re/v797_user_traits.md` | 完了 |
| v798 | `xdefault`(0xFF0) 経路 | `tmp/re/v798_xdefault.md` | 完了 |
| v799 | `clicked` の書き手と加算式（全件） | `tmp/re/v799_clicked_writers.md` | 完了 |
| v800 | `user3` の書き手（永続化）と RaceSex commit | `tmp/re/v800_user3_persistence.md` | 完了 |

- HALT 条件: md5 不一致 / `precheck` 2 連続失敗 / 索引破壊 / L2 到着（切替）。md5 確認済: exe `cdd2f0c5eff198d4f26b7b5b54ce4930` / objdump `e32d8669108dab85c334ce1a8d6f9f7c`。

## 総括（2026-12-09 キュー第3波 v793〜v799 完走）

- **完走**: v793 `7e74428d` / v794 `131878a5` / v795+v796 `070b3cb1` / v797 `fa2935aa` / v798 `154c6f09` / v799 `11f319f7`。すべて landing・push 済（`HEAD==origin==154c6f09`）。
- **飛ばした項目**: なし（HALT なし、md5 一致）。v794 の 44 件実読は「候補抽出＋分割 A/B/C 提示」で部分完了（`[部分確定]`）。
- **未確定一覧**:
  - v794: 各 menu の真の button id（arg1 レジスタ同定）＝ 44 件の実読が未完（分割 A/B/C）。
  - v793: id 10/90/98 分岐の詳細効果（呼び先本体未読）。
  - v795: `0xB13970`（51 スロット配列）の読出経路、`0x582160` singleton クラス名。
  - v796: `sibling()` 空引数の wrap、`last()` の `[menu+0x44]` 意味、`0x138b` 未登録穴。
  - v797: 全 2733 site の逐行未読（代表 3 経路）。
  - v798: `&false;` の float 評価、`this`(`[esi+0x88]`) クラス名。
  - v799: `[esi+0x98]` の意味、`0x580xxx` 6 site の入力種別。
  - `#236` 0 型（`bhkPackedNiTriStrips*`、検体 0・再受入待ち）/ `#246`（MAG 実症状・実機ログ待ち）。
- **実装に効く確定**（L2 後の `app/` 走査観点に追加）: `clicked`=**float(1/0) の数値パルス**（bool 不可、v792/v799）/ `clickedfunc` は **dead**（v791）/ per-menu 仮想 click（v792）/ trait の **2 経路**（v790）/ `user0`=汎用・`user1..9`=scroll 束（v797）/ セレクタ `me()`=self（v796）。
- **L2 到着でこのキューは停止**。切替は `v784` ランブック（`t#235` → 前後比較 → `#234⑤` → J → Part B D10 先頭）。

## 追記（2026-12-10）— v800（`user3` の書き手）

- **`user3`(0xFB1) は C++ が書く**（`SetFloat`=131 site。XML は静的置値＋読みのみ）。RaceSex 帯の書込は **reset**（`user3 := -user0`→`:=0`。`0x5C472D`/`0x5C6F74`/`0x5C2B50`）と **sentinel**（`[0xA6D2D8]`=-2147483648.0）。**`user3 := user0`（retain）は 0 件** → 「`user3` 追従で永続化」は確認できず。トリガ = item 構築/更新（`0x5CC107` 16-item ループ）。→ port は `user0=clicked+user3` を毎フレーム再計算、恒久 index は menu 側で保持。
- **port に XML 式評価器あり**: `app/src/main/cpp/ui/menu_xml_interpreter.{cpp,h}`（`MenuExpressionEvaluator`、セレクタ/演算子対応）。→ **「評価器の要否」の起票は不要**。`last()` の意味に乖離 1 件（L2 後の走査対象）。
- 訂正: `0x5C30C0`=`0xFDE`(string) / `0x5C2730`=`0xFD3`/`0xFD4`（`0xFD8` ではない）。
- 詳細 `tmp/re/v800_user3_persistence.md`。`HEAD==origin==b887d2ff`。
- **v800 追試 A〜F 済**（v800 §追記）: **A**=HEAD 矛盾なし（`7203bb9c` は `b887d2ff` の**祖先**）/ **B**=item build(`0x5CA010`) は **RaceSexMenu open/生成時**（`GetMenuByID(0x40C)`、毎フレームではない）/ **C**=`[0xA6D2D8]` の比較 consumer 0 件 → 「sentinel」は `[部分確定]` に降格 / **D**=正の retain は **全 exe 0 件**（3 site すべて `fchs`）/ **E**=writer 131 のうち **帯外 80**（user3 は RaceSex 専用ではない）/ **F**=`0x5C28F0` の LE 絶対出現 **0 件**（negative 維持）。
- **L2 後の `app/` 走査基点 SHA = `b887d2ff`**（`7203bb9c` は `rust/crates/nif-core` のみで `app/src/main/cpp` 非接触）。**`#236` は `bhkPackedNiTriStrips*` 検体 0 で `blocked_on_fixture` 維持**（`7203bb9c` の `bhkMeshShape` ゲートでは閉じない）。
- **追補 1〜7 完了**（v800 §追補、`86f3e2ec`）: **1**=`user3 := -user0` は **click dispatch 配下にない**（到達元 `0x5CA010`=open/build と RaceSexMenu slot11 `0x5CE570`）→ B の結論「open/refresh 時」維持 / **2**=`0x57B7E0` の `[+0x68]`=MenuRoot（別オブジェクト）/ **3**=INT_MIN は直後に上書き（clamp 否定）/ **4**=関数共存 44・直接ペア 3（fchs）/ **5**=帯外 80 の user0 由来 0 / **6**=A 文言訂正 / **7**=LE 陽性対照成立。
- **静的キュー閉幕（2026-12-10）**: v793〜v800（+ 追補 1〜7・追補2 1〜3・追補3〜6 canon 衛生）完了、HALT なし。**追補2**: B=**(c) 確定**（`0x5C472D`/`0x5C4751` 同一基本ブロックで `-user0` は死書込み、実効 `user3:=0`、**発振なし**）/ SetFloat 受け手=**別タイル**（`race_template_toggle`/item tile、`this` でない）/ INT_MIN も死書込み（実効 0.0）。**追補3〜6（canon 衛生）**: `user3` を **2 母集団**（(A) scroll/slider=静値 step / (B) item/template=実効 0）として `v797` §user3 に反映、XML 読み 3 site は `:315`/`:422`=item/template (B)、**`:644`=slider (A)**（親=`race_template_slider` rect、bar の **`user5`** を書く）、`0xA6D318`=`const char*`（trait id ではない）。**追補5（A〜D）**: A=`0x5C4630`-`0x5C472D` の `ljmp`/`jmpq`/`loop(e|ne|z|nz)`/`jecxz`=**0 件**＋範囲内 `ret`=**0 件** → **C 完全に閉**（`user3 := 0` は無条件、条件付きと読む余地なし）`[確定(命令)(negative)]` / B=`bar.user7` 供給元・`slider.user0` consumer は L2 後 / C=`user0` は owner 別義（menu=状態 / tile=押下インジケータ）/ D=bar の `user0` は生成されるが未消費。**v784 ランブック起動可**（`t#235` → 前後比較 → `#234⑤` → J → Part B D10 先頭、走査リストは `v784` §8）。`HEAD==origin==81212636`（追補3〜6 canon 衛生）。

## 裁定（2026-12-10）— 状態ファイルの正本と運用（E）

- **裁定**: `docs/agent/longrun_state.md` を**再開点の正本**とする（`d2e29468` の宣言を採用）。`tmp/re/00_longrun_state.md` は `.gitignore:81`（`/tmp/re/*`）で追跡外の**作業用スクラッチ**であり、正本ではない。
- **運用（方式 (b)）**: 状態ファイルは**内容 commit に混ぜず、専用 commit**（`docs(agent): longrun_state 更新（<内容> landing, HEAD=<sha>）`）で更新する。理由: state は landing commit の SHA を記録するため、内容 commit と同時に含めると SHA が自己参照で確定できない。専用 commit なら記録済み SHA が既に landed で整合する。
- 旧 canon「state は `tmp/re/00_longrun_state.md`、commit から除外（裁定 #64）」は**本裁定で失効**（`d2e29468` で追跡下に入ったため）。
- **3. 更新主体 / commit 種別**: 正本 `docs/agent/longrun_state.md` は**どちらのセッションも書いてよい**。commit は **state 専用 commit に限る**（内容 commit・パス列挙に混ぜない）。commit 前に `git fetch` して `HEAD==origin` を確認し、`git status --porcelain` で対象パスが `docs/agent/longrun_state.md` **単独**であることを確認する。**push は人間承認**。同時編集が見えたら origin 側を優先し、自分の分を再適用する。
- **4. 優先順位**: `tmp/re/00_longrun_state.md` は「**正本の写し＋未 landing の作業メモ**」に限定する。**再開点の判断は必ず正本（docs）を見る**（古いスクラッチを真実として読む事故を防ぐ）。
- **5. `HEAD=` フィールド**: state commit の message/本体の `HEAD=` は**その commit 直前の HEAD** を示す（自己参照回避のため常に1つ古い）。読む側は `HEAD_before_this_commit` と読み替える。祖先判定に使うときは現在 HEAD と混同しない。
- **6. スクラッチへの写し**: 正本の更新内容は `tmp/re/00_longrun_state.md` にも反映する（スクラッチ＝正本の写し＋未 landing メモ。片方だけ更新すると、古い裁定で動く側が出る）。
- **7. message のフィールド名**: state commit の message は `HEAD=` ではなく **`HEAD_before_this_commit=`** に統一する（`HEAD=` を見た側が現在 HEAD と誤認するため）。

## 追記（2026-12-10）— #236 Phase 1（NiTriStripsData 生ストリップ dump）

- **landing**: `1ed8f606`（push 済み）。`nif-core` に `TriStripsData` / `parse_tri_strips_data(index)`、`nif-ffi` に `nif_tri_strips_data`（48B/36B）と `nif_parse_tri_strips_data`、`nif_parser.h/.cpp` に `parseTriStripsData`、`dump.cpp` に `stripdata[<idx>]` 節。
- **規則**: on-disk 順、`%.9g`、索引は型タグではなくブロック番号、配列は 64 要素以下で全件・超えたら先頭16/末尾16＋全配列 sha1（`vertices_sha1` / `lengths_sha1` / `points_sha1`）。ストリップは**展開前**の生値（`triangle_count` は Num Triangles）。
- **検証**: `cargo test --offline --workspace` 200 passed / 31 suites、`c_abi_check` all assertions passed、`nif_oracle_check` 104 same / 0 diff、rust と orig の dump は 104 本すべて `cmp` 一致。期待値は `dump_orig` で再生成（差分 72 本、32 本は `NiTriStripsData` 無しで不変）。
- **未確認**: Android 実機ビルドは未実施（ホスト `dump_rust` が `nif_parser.cpp` を含めてコンパイル済みなだけ）。
- **次**: Phase 2（`parse_shape_at` の未対応 3 型）→ Phase 3（合成バイトの閾値境界）→ Phase 4（legacy 15 本の分類）→ Phase 5（`#246` MAG 実機ログ）。

## 追記（2026-12-10）— #236 Phase 2（bhkTransformShape / bhkMultiSphereShape）

- **landing**: `26c26e85`（push 済み）。`ShapeType` に `Transform = 8` / `MultiSphere = 9` を追記（既存番号不変、`nif_ffi.h` / `nif_types.h` も同番号）。`read_transform_shape` / `read_multi_sphere_shape` を `parse_shape_at` の match に追加。`dump.cpp` に両型の出力分岐、`orig_src` に同リーダー。
- **bhkTransformShape**: `Shape(Ref) | Material | Radius | Unused 01[8] | Transform(Matrix44=64B)`。10.0.1.x / 10.1.0.x は参照が per-block prefix 語 → `body-4` から読む（`read_mopp_bv_tree_shape` と同型）。Transform 64B は C にフィールドが無いため消費のみ。body = 88B(prefix 族) / 84B(20.0.0.x)。
- **bhkMultiSphereShape**: `Material(4) | Shape Property(12) | Num Spheres(4) | NiBound[N](center12+radius4)`。centers → `vertices`、最大 NiBound radius → `radius`。nif.xml range 1:8 の外は error。
- **prefix 族の material 幅**: nif.xml は HavokMaterial の Unknown Int を `until=10.0.1.2` と宣言するが、walker は 10.1.0.106 まで prefix を付け `bhkRigidBody` も余分な語を要求する。bhkTransformShape も prefix 族は material 8B（10.1.0.0 合成で 88B を確認）。
- **検体**: bhkTransformShape 4 本（handscythe01×8 / oar01×2 / artrapspikepit01 / trigzone02）、bhkMultiSphereShape 1 本（apparatusalembicnovice）。いずれも collision object の shape にはならないため 104 dumps は不変（`nif_oracle_check` 104 same / 0 diff、期待どおり）。
- **bhkCylinderShape は実装しない**: 検体 0 かつ `walk.rs` に skip 表が無い（リーダーが到達不能・未検証）。合成バイトで walk を通せず実ファイルの陰性対照が取れないため。理由を `#236` に note 済み。
- **検証**: `cargo test --offline --workspace` 204 passed / 31 suites（`transform_shape_*` 3 経路 + `multi_sphere_*` を追加）、`c_abi_check` all assertions passed、`nif_oracle_check` 104 same / 0 diff、precheck OK。
- **未確認**: 10.2.0.0 / 10.1.0.x の bhkTransformShape 実ファイル（fixture 0 本）＝合成テストのみ。0x0A000200（10.0.2.0）は 9470 NIF 中 0 件。Android 実機ビルドは未実施。
- **次**: Phase 3（`bhkPackedNiTriStripsShape` / `bhkMeshShape` 現代レイアウト / `NiTriStripsData` 閾値 64/65 を合成バイトで読ませる）→ Phase 4（legacy 15 本の分類）→ Phase 5（`#246` MAG 実機ログ）。

## 追記（2026-12-10）— #236 Phase 3（合成バイトの単体テスト）

- **landing**: `86d6188e`（push 済み）。`rust/crates/nif-core/src/lib.rs` のテストのみ（fixture 不変）。
- **bhkPackedNiTriStripsShape / hkPackedNiTriStripsData**: 合成ファイルが walk 成功し、walker が ruinsonroomfloora01 で実測した 96B / 70B と一致。shape 読みは `complete=false`（原作も `parseBhkShapeAt` に case が無く `seekToAnyBlockOfType` リストにも無い → 両者一致）。fixture 0 本のため合成バイトが唯一の被覆。→ **reader は追加しない**（原作が読まないので、追加すると parity が崩れる）。
- **NiTriStripsData**: 64 / 65 要素の vertex / strip / point 配列を丸ごと保持。
- **print window 境界の実測**: 合成 NIF（`/tmp/opencode/p3boundary`、fixture ではない）を dump_rust / dump_orig の両方で実行。64 → middle 行 0・全 64 要素、65 → middle 行 2（vertices=33 / points=33）・先頭16＋末尾16。stdout は rust==orig で 1 バイト一致。
- **検証**: `cargo test --offline --workspace` 206 passed / 31 suites、`c_abi_check` all assertions passed、`nif_oracle_check` 104 same / 0 diff、precheck OK。
- **bhkMeshShape**: 現代レイアウトの版ゲート（`mesh_shape_is_rejected_on_modern_headers`）と 10.0.1.0 合成読み（`mesh_shape_reads_the_ten_bit_layout_and_keeps_the_strips_refs`）は Phase 0-1 で既存 → 追加なし。

## 追記（2026-12-10）— #236 Phase 4（legacy 15 本の分類）

- **結論**: version < 0x0A010000 の 15 本のうち rigid body が読めない 11 本は、**すべて `bhkCollisionObject` ブロックを持たない**（bhk* ブロック 0、読取失敗ではない）。「持つが rigid body 無し」は 0 件。
- **内訳**: 4 本（ungrdltraphingedoor / handscythe01 / oar01 / floorplane01、すべて 10.0.1.0）は collision も rigid body も読めた。11 本（marker_radius / marker_arrow / marker_divine / marker_temple / marker_travel / marker_map / target / targetsafezone / minotaurold / editorlandplane / marker_prison）は bhk* ブロック 0。
- **根拠**: oracle 期待値 104 本を集計。`bt[..]=bhkCollisionObject` を持つファイルで `collision=none` は 0、`rigid_body_index=none` は 0、`bt[..]=bhkRigidBody*` を持つのに `rigid_body=none` も 0。
- **含意**: 10.0.1.x の prefix 族でも collision object → rigid body の解決は成功しており legacy 読みの穴は無い。`collision=none` は「データが無い」。詳細は `#236` note。
- **次**: Phase 5（`#246` MAG 実機ログ）。

## 追記（2026-12-10）— #236 Phase 5（#246 MAG 実機ログ・分岐特定）

- **ゲームデータ欠落を解消**: デバイスに ESM が無く chargen が races を見つけられなかったため、`D:\re\Oblivion.esm`（277,504,985 B）を push し `run-as` で `files/data/Oblivion.esm` に配置 → New Game で HUD 到達。
- **分岐特定**: MAG 押下で `Cast spell button pressed` → `Player equippedSpells count: 0, knownSpells count: 3` → `Opened spell selection panel with 3 spells`。**`renderer.cpp:422` のパネル表示分岐**が走り、`:417` の `playerSpells.empty()` 早期 return は未到達（spells 3 件）。「MAG が何も起きない」は spells を持つプレイヤーでは再現しない。
- **罠 1（LOGD 抑制）**: デバイス既定ログレベルで `D/` 行が出ない。`setprop log.tag.Renderer DEBUG` / `log.tag.UISystem DEBUG` で初めて見える。以前の「実機ログ未取得」の一因。
- **罠 2（当たり判定の重なり）**: MAG ボタン矩形 (1764,733)-(1897,866) の左半分は仮想コントローラ右スティック円（中心 (1735,840) 半径 115.6）に覆われ、UISystem 到達前に消費される。`(1885,745)` は円外で届く。
- **証拠**: `/tmp/opencode/p5/246_mag_onclick.txt` / `26_spellpanel.png`。詳細は `#246` note。
- **未確認**: 2026-12-08 ビルドでの観測（現 master のビルドでは未確認）。MAG onClick の文字列と分岐順はバイナリ内文字列・ログでソース一致を確認済み。

## 追記（2026-12-10 後半）— Part B 進行・並行レーン・起票

- **Part B D1/D2/D4/D5**: `90e47b38` — `text_wrap.cpp` に `~` 候補（折返しで `-`、非折返しは不可視）、候補なしの `-` 挿入、`wrapText` の `maxLines`（wraplines 停止・超過破棄）、タブ 75px ストップ（1 codepoint ずつ積算）。ビルド OK（4m12s）／ホストテスト ALL GREEN。
- **D10 条件 1〜6 完了**: `cbfac3ca`（item4 clearCache）／`6c8e32a4`（item1 warn）／`6aed94b6`（last コメント＋warn クリア）／`b30436ac`（wrapwidth 0xFD4 確定）／`ca878e7a`（last() docs）。GL フォールバックは `glGetTexLevelParameteriv` が **GLES 3.1**（アプリは ES 3.0）のため不採用 → `TextureLoader::getTextureSize`＋`0..1`＋warn。
- **並行レーン**: Q=`a2a6a03d`（XML 評価器スタックは live 未配線・全 dead）、R=`9fb99567`（user0 writer 5 site・2.0 単一 site・id 3 件・slot11=frame・user7 は engine 書込）。S/U/T/X/V は走行中。
- **tsumugi**: #250（VC 矩形）、#251（#246 本体 RE）、#252（SpellSelect）、#253（HavokMaterial fixture）、#254（bhkPackedNiTriStrips 保留）。#246 に「HUD は HUDMainMenu で Tile→TileMenu→Menu 系譜／blocked_on_RE」note。
- **A-0 の 3 件**（click 永続化＝menu.user0 が選択 id 保持／user3 retain＝実効 0／last() docs）は canon で解決済み（v820/v800/`ca878e7a`）。
- **パイロット前提（未決）**: pane は `race_sex_menu.xml:275` に `<user0> 0 </user0>` literal を持ち、canon の `user0 = clicked + user3` は pane で成立しない疑い。式の基数（`:=` か `+=`）はレーン S/X が確認中。**確定までパイロットに入らない**。

## 追記（2026-12-10 夜）— #246 Phase 5 現 master 再確認＋パッチ landing

- **現 master ビルドで Phase 5 再確認**（APK mtime 2026-12-10 19:39:40、install -r、データ保持）。結果は旧ビルドと同一: `Cast spell button pressed` → `Player equippedSpells count: 0, knownSpells count: 3` → `Opened spell selection panel with 3 spells`。**`:422` 到達 / `:417` 未到達**。
- **`#246` パッチ landing**: `5333edfa` — `renderer.cpp` の MAG onClick から `playerSpells.empty()` 早期 return を削除（1 箇所、4 行）。`git apply --check` → apply → precheck OK。差分は `docs/evidence/246/mag_empty_panel.diff`。**実機未確認**（次ビルドで MAG 0 件時も開くことを確認する）。
- **RE 起票の重複整理**: RE レーンが #250〜#254 を起票。本セッションの #249（MAG が VC 右スティック円に覆われる）と #250（VC 右スティック矩形を実測に合わせる）は同一欠陥の別面 → 相互に cross-ref note。#249 の実測（MAG 矩形 1764..1897/733..866、円 中心(1735,840) r=115.6、tap (1885,745) のみ到達）を #250 に転記。
- **端末後始末**: `files/data/Oblivion.esm` と `/sdcard/Download/Oblivion.esm` を削除（`files/data` は空）。`setprop log.tag.Renderer ""` / `log.tag.UISystem ""` で戻し、`svc power stayon false`。**`settings put system screen_off_timeout 1800000` は変更したまま**（元値不明、実害なし）。
- **罠（記録）**: `pgrep -f 'gradlew.bat assembleDebug'` は監視スクリプト自身のコマンドラインにマッチして無限ループする。ビルド完了待ちは `pgrep` の自己除外、または PID 直指定で行う。

## 追記（2026-12-11）— #246 実機確認（ビルド→3 件 PASS、0 件は到達不可）

- **ビルド**: `gradlew.bat assembleDebug` が `BUILD SUCCESSFUL in 4m 52s`（APK mtime 2026-12-11 14:30:55）。`install -r` Success。**パッチはコンパイル可**（未確認だった「コンパイル未確認の renderer.cpp」は解消）。
- **ビルド前チェック（空リスト経路）**: `playerSpells[0]` なし・除算なし・0 件の早期 return なし（`spell_selection_panel.cpp:64-126` は `for (i < spells.size())` のみ、`UIPanel` は減算のみ、`renderer.cpp:430` の `selectedSpell` は到達不能）。→ パッチ差し替え不要。
- **3 件ケース PASS（回帰）**: 実 ESM、`New→chargen→Done→Yes→HUD→MAG` で `equippedSpells 0, knownSpells 3` → `Opened spell selection panel with 3 spells`。画面に 3 行。**ただしパッチ前後で同一**（playerSpells=3 で早期 return を踏まない）＝回帰確認であって修正の証明ではない。
- **0 件ケースは到達不可**: `renderer.cpp:3441` が `(race.flags & 1u) == 0 → continue` で playable 種族のみ列挙、全 playable 種族が racial spell を持つ、コンソールに呪文削除コマンドなし、`applyRace`（`player.cpp:227-244`）が必ず付与。Race ページのスライダーで race 変更は可（Argonian→Imperial を実機確認）だが提示は playable のみ。→ **0 件分岐はコード読解でのみ確認**。受入を実機で測るにはテスト用フック（例 `clearspells`）が要る（`ui/game_console.*` 凍結＋`renderer.cpp` に refs 1 本）→ 人間判断待ち。
- **起票・整理**: `#259`（空リストのプレースホルダ、`#246` 残件・`#246` は閉じない）。`#250` に修正規則「**UI 矩形 > 仮想スティック円**」を記載し `#249` から参照（両 close は修正後）。`device_testing.md` に罠 2 件（`pgrep` 自己マッチ／設定の後始末）→ `fcc77691`。
- **後始末**: ESM 削除（`files/data` 空）、`log.tag` 空、`stayon false`。

## 追記（2026-12-11 16:13）— clearspells 実装・#246 実機確定

- **test hook `clearspells` を実装**: `ui/game_console.h`（`GameSystemRefs::clearSpells` ＋ `cmdClearSpells` 宣言）、`ui/game_console.cpp`（`registerCommand("clearspells")` ＋ 実装）、`engine/renderer.cpp` は ref 1 行（known/equipped を clear し `console clearspells: known=%zu equipped=%zu` を LOGI）。commit `8b710ec3`（push 済み）。起票 `#260`（close 済み）。`#259` の受入を更新（空でも開き「呪文なし」相当の 1 行を出す／空箱は不可／原作文言は未取得のため仮テキスト可）。
- **実機確認（2 ビルド、before/after 対）**:
  - after（パッチ済み）: `console clearspells: known=3 equipped=0` → MAG で `Opened spell selection panel with 0 spells`（空パネルが開く）。画面 `docs/evidence/246/02_after_0spell_empty_panel.png`。
  - before（早期 return を一時的に戻したビルド）: MAG で `No spells available for player`（パネル開かず）。画面 `03_before_0spell_nothing.png`。
  - 3 件回帰: `Opened spell selection panel with 3 spells`。画面 `01_after_3spell_panel.png`。
- → **`#246` の受入「0 件で MAG がパネルを開く」は実機で証明済み**。残件は `#259`（空箱のプレースホルダ）。
- **コンソールの開き方（実機手順）**: `D`(42,42) → `Debug Console`(210,169) → `input text clearspells` → `keyevent 66` → `keyevent 111`(ESC) → `D` でパネルを閉じる。`uiautomator dump` の bounds は 1920x1128（nav 72px）。`btn_debug_console` bounds `[15,142][405,196]`。
- **後始末**: ESM 削除、`log.tag.Renderer`/`UISystem`/`ConsoleInputBridge` 空、`stayon false`。端末の APK は after ビルド（sha256 `0f0533a07c09675716cd02905389c9197f363645ff9eb71307b1b33e9e5d08a2`）。**古い `app/build/outputs/apk/debug/app-debug.apk`（before ビルド）は削除**（ソースと不一致のため。次回は要ビルド）。
- **注意（並行レーン）**: ローカル HEAD は並行 RE セッションの commit `27433d19`（`tmp/re/evt_model_design.md`）が 1 つ先行している（本作業分 `8b710ec3` は push 済み）。

---

## 2026-12-13 — book pilot longrun（v900）

- **現在ステージ**: 0（前提 RE）。正本は `tmp/re/v900_longrun_book_pilot.md`。
- **次の一歩**: 0.2 `[esp+0x2c]` の供給元 / 0.3 `0x98(%esp)` の丸め / 0.5 他書体 3 冊。
- **0.1 (261.2.6)**: IMG は行幅 0（`0x577c10..0x579000` に `0xE0/0xE4` の読み 0 件、
  WIDTH/HEIGHT は `0x57834B/0x57837C` で parse のみ。描画は stage 2）。
- **0.4**: `f12 → +0x24` はループ `0x5745AA..0x57477E` の外で 1 回。space record
  （`0x828+0x30`）だけで、他グリフの `+0x30` は残る（前進式は不変）。
- **0.5 結果（2/3、1 件 FAIL）**: 0x43F76 は 162/162、0x185934 は 54/54 で一致。
  0xC7B33 は実測 1067 chars / 29 lines、oracle 1069 / 31 で不一致。
  アプリは **English**（LocalizationManager ログ `Current Language: English`）で、翻訳経路ではない。
  ESM reader の `book.description = getString("DESC")` は NUL までで、Python の DESC と同長の想定。
  Python で strip を再現すると 1069 になり、実測だけ 2 文字短い。tag 列は `<p> <br> <font> <p> <p> <br> <p> <font> <hr>...`。
  **原因未特定**: 次の一手は `paginate` 直前で `body.size()` と先頭 40 文字を一時ログに出す
  （ESM reader の raw か strip か切り分け）。他書体の f12 は book では効かない（Tahoma 固定）。
- **HEAD_before_this_commit**: `5f6e8cdb`（push は人間承認待ち）。

---

## 2026-12-13 — STOP: book の base font は Kingthings_Regular（user5=1）

- `book_menu.xml:20` は `<user5> 1 </user5> <!-- font -->`。**全書物共通**（書物ごとの差はない）。
- font table は `0xB12E1C` のポインタ列:
  `[0] Kingthings_Regular / [1] Kingthings_Shadowed / [2] Tahoma / [3] Daedric / [4] Handwritten`。
- `<font face=4>` が Daedric を指す（`jpwiki_localization.tsv` の "Daedric Font" 行）→ **face は 1-based**。
  よって `user5=1` = **Kingthings_Regular**（fontSize 28、space f12=11）。
- port の book reader は `setBookStyle(true)` 後の active font が **Tahoma Bold Small**（fontSize 22、space 8）。
  **原作の book base font ではない**。
- 影響: 1a / 1a-2 の 19 冊の行数は Tahoma 22 の値で、原作の Kingthings 28 とは一致しない。
  `261.2.4` の f12=8 も Tahoma の値。book の base は **11**。
- 次: book の base font を `FontType::KingthingsRegular` にし、19 冊を再測。inline `<font face=N>` は stage 2。
- 0.5 の `0xC7B33` 差（1067/29 vs 1069/31）は **本文の別問題**（raw/strip）。diag log は
  `ui_book_reader.cpp` に未コミットで入っている（`bookraw` / `bookstrip` の codepoint hex）。
- **HEAD_before_this_commit**: `d22d7b5a`（push は人間承認待ち）。

---

## 2026-12-13 — STOP 2: BOOK DATA bit0 は Scroll、1a の user0 は 1.0/2.0

- UESP `Oblivion Mod:Mod File Format/BOOK`（`sources/uesp-mff-book.md`）と xEdit:
  `DATA` は 10B = **Flags 1B / Teaches 1B / Value 4B / Weight 4B**。
  Flags: **0x01 = Scroll**, **0x02 = Can't be taken**。
- **1a の「bit0=1 は book」は逆**。bit0=1 は **Scroll**。
- 1a evidence `02_condition1_user4_user0.md` の `0xA379B4` は **2.0**（`00000040`）。
  同ファイルは「-> 0.0」と誤記。exe は bit0 set → **1.0**、clear → **2.0**。
- **[解決] `onlyifnot` は NOT ノード**: 文字列 `0xA6A5F8` は `0x58A89C` で token **0x7E6**
  （`onlyif` は 0x7E5）に登録される。子の trait 条件は**非0が真**。exe の user0=1.0 (Scroll) /
  2.0 (book) は**両方 true** → `book_menu.xml:16` の `<copy>260</copy>` は適用されず、
  **book も Scroll も 510**。1a の「scroll 770」は `0xA379B4` を 0.0 と誤記したため。
  **幅 510 は両方で正しい**（4 冊の 510 も正しい。770 の再測は不要）。
  残る差は **bit0 のラベル**（0x1=Scroll）と **font**（Tahoma vs Kingthings_Regular）。
- port の BOOK DATA パースは誤り: `Teaches` は **+1 の 1B**（0xFF=none、スキル index）、
  `Value` +2、`Weight` +6。port は +4 を 4B 読んで `teachesSkillID` にしており、値は Value/Weight の断片。
- `.fnt` ヘッダ: 全 5 書体で **76..295 は 0**。glyph 数はヘッダに無く、
  `296 + 256*56 = 14,632` で暗黙に 256。port の 296 固定は正しい（変更不要）。
  fontSize は先頭 4B（22/28/35/55/57）。
- `https://cs.uesp.net/wiki/Font` は **404**（外部にヘッダ仕様なし）。
- **HEAD_before_this_commit**: `73d54510`（push は人間承認待ち）。

---

## 2026-12-13 — STOP 3: 行数差の真因は倍率（canvasScale）、missing glyph 説は否定

- **裁定**: body の実効倍率は `fontSizeMultiplier_ = 1.000`（logcat）で、
  app の fontScale は `0.85 * (28/22) * 1.0 = 1.0818`。oracle を missing=0/11 で
  回すと全冊同数、mult=1.0 で **26/27 冊一致**（1.15 は 8/27）。→ missing glyph は
  行数差の原因ではない（1a の見立てを否定）。
- **根拠**: `.fnt` advance は設計キャンバス px（Kingthings 'A' ink 27px/em28、
  Tahoma 18px/em22）。実機 screen=1920x1200、`canvasScale=min(1920/1280,1200/960)=1.25`。
  原寸の画面再現は **fontScale == canvasScale == 1.25**（画面 em 35px、ページ幅 637.5px）。
  修正前は 30.3px で 13% 小 → 行が少ない（0x1C162 152 vs 173）。
- **実装**: `bodyScale = canvasScale*22/28/mult`（wrap/draw 共通の `bodyScale_`）、
  `LINE_H * menuScale()` = 40 screen px、book のみ `setBookStrictGlyphs` で
  空 glyph 0 幅・非描画（0x577120、CJK は従来）。
- **訂正（STOP 4）**: `/mult` は廃止。最終形は `bodyScale_ = canvasScale*22/28`
  （mult は renderer が掛け、本は 1.15 固定）。本文上端も 76.25（100.25 ではない）。
- **title**: `book_menu.xml` に題名 text 無し（user2=本文、book_page_1_num=頁番号）。
  port `bookTitle` は拡張。本文上端は原作 76.25 screen px、port 100.25。比較は y<110 除外。
  詳細: `docs/evidence/pilot_1a/25_title_scale_body_top.md`。
- **Alyssa 0x8209A**: DESC 2950B は実在（ASCII、Rust CLI で確認）。ARMO commit は BOOK 非接触。
  `book_reader.cpp::getBookDescription` に一時 diag（edid/full/desc/modl/teaches + 重複列挙）。
- **user8**: #268 で起票（#263 は既存の別チケット）。
- **状態**: 未 commit（text_renderer.h/.cpp, ui_book_reader.*, book_reader.cpp,
  oracle_wrap.py, evidence 25, runbook, この節）。HEAD=`d23c946a`。
- **次**: ビルド → ESM 完了待ち → 35 冊 + 0xC7B33 2 回読み + bookdesc。oracle(fontScale=1.25) と突合。

---

## 2026-12-13 — STOP 4: 35 冊の行区切り一致（commit 85c15ce2）

- **結果**: 35 冊で `failures=0` / `scale_invariance_mismatch=0`。chars・行数・
  **wrapline の start/end まで** oracle と一致。`font=Kingthings` 35/35、
  `fontScale=1.4375` 35/35、`WRONG_FONT` / `SCALE_INVARIANT_BROKEN` は 0。
- 代表: 0x1C162 4467 chars / 205 行、0x38B2F 3536 / 152、0x8DCCB 2958 / 149、
  **0x8209A 2743 / 134**（Alyssa 復活）。
- 0xC7B33 の 2 文字差は **oracle の `<p>` バグ**（`"\n\n"` を 1 要素で積み、直後の
  `<hr>` が末尾改行を消せない）。app は正しく、oracle を修正して 1067 で一致。
- 空本文ガードは asset レーンの `eb010217`（renderer.cpp 一括 commit）に巻き込まれた。
  ガード自体は HEAD に存在（`openBook: ... has no text yet`）。
- HEAD = `85c15ce2`（book 本体 + evidence 25〜28 + state + runbook）。**push は未**。
- 次: verifier、AK/AM の結果、1a-2（縦上限 680 virtual = 850 screen）、title を消すか。

---

## 2026-12-13 — STOP 5: 2 スロット見開き・紙基準・touch 配送（commit 761bcef7）

- **紙 bbox 実測 = x[240,1679] y[65,1134]**（実効 240..1680 / 65..1135 device）。
  s=1.25（screen 1920×1200）、正規化 1536×960 の中央寄せ。1110/1.15625 ではない。
- `book_page_1_window` 等は `book_background` の子。座標は紙基準で張り出し 0。
  panel=紙、本文 paperY+61、footer paperY+765、左右 paperX+45/600。枠線 0（XML に無い）。
- **2 スロット**: 0x8209A の sp2 で左 p3 本文・右 p4 空・右 num「4」・prev 表示・
  next 非表示を実機確認。`pages=` は不変（0x8209A=3、0x38B2F=1、0x1C162=1）。
- **touch 欠落**: renderer が book に配送しておらず prev/next/close が死んでいた。
  GameConsole 分岐の後に配送を追加して解決。
- **0x38B2F**: 本文が紙下端 1135 を越え画面下端 1200 まで続く（no clip、immersive）。
  AP の「book は clip しない」と一致。SCISSORTESTENABLE は 174（178 は MINTESSELLATION）。
- **マーカー**: `29_pages_log.txt` に WRONG_FONT / SCALE_INVARIANT_BROKEN の実発火
  （Tahoma 競合）。現行は explicit face のため WRONG_FONT は構造的に発火しない。
  意図的な発火 run は未実施（必要なら一時ビルド）。
- HEAD = `761bcef7`（origin より 1 先行、push は承認待ち）。
