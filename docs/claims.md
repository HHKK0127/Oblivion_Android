# docs/claims.md — 占有の宣言（WIP 上限）

## なぜ必要か

エージェントは書くのが速いので「書くコスト」はほぼゼロに見える。だから同じ機能を 2 回書くことも、
ブランチを滞留させたまま次を始めることも「タダ」に見える。しかし本当に高い資源は
**人間の注意とマージ帯域**で、そこは 1 本のまま。

2026-11 の実例: chargen を 2 レーン（手書き21ページ／widget 化）で別々に実装し、片方は 21 コミット
滞留した。さらに 2026-11-24 には、当方が作った修正が**渡す前に**並行レーンへ landing 済みだった
（同一作業ツリーの同時編集）。

## ルール

1. **作業を始める前に `git log --oneline -20` と `git status` で master を確認する。**
   これで「作ってから気づく」が「見てから決める」になる。
2. **着手前に宣言する。** 新しい作業を始める前に、下の表へ 1 行足す（lane / owner / paths / branch）。
3. **WIP 上限**: 未マージブランチは **レーンあたり 1 本、全体で 3 本**まで。
4. **新しい作業はマージ後にしか始めない。** 上限に達しているときは、まずマージかクローズを決める。
5. **同じ paths を 2 レーンが宣言しない。** 重複が必要なら、先に統合順を決めて片方を閉じる。
6. **完了の定義**は「ホスト緑＋verifier 承認」ではなく「**実機で確認済み＋master にマージ済み**」。
   ホストテストは完了条件の一部であって、完了そのものではない。
7. **claim には開いている項目だけを書く。** 済んだ項目を残すと初日で嘘の文書になる。
8. **CI の `wip-limit` は当面 warn-only**（`continue-on-error: true`、`check_wip_limit.py` は既定で exit 0）。
   滞留が上限内（3 本以下）に収まった時点で `continue-on-error` を外し `--strict` で blocking にする。

機械チェック: `python scripts/check_wip_limit.py --overlap`
（未マージ本数が上限を超えたら警告。`--strict` で終了コード 1。CI は
`.github/workflows/android.yml` の `wip-limit` ジョブで実行する。）

## 宣言の書式

| lane | owner | paths（glob） | branch | status |
|---|---|---|---|---|
| （機能名） | （セッション） | （触るパス） | （ブランチ） | active / blocked / superseded / merged |

## 現在の占有

| lane | owner | paths（glob） | branch | status |
|---|---|---|---|---|
| chargen-panel | 並行セッション | `app/src/main/cpp/game/chargen_commit*`（`renderer.cpp` の chargen 配線は t#87 行へ、`race_sex_panel*` は 2026-12-02 に t#60 行へ、`ui_toggle*` は 2026-12-03 に t#56 行へ引き渡し済み） | master 済み | active（下記の残のみ） |
| t#83 名前入力 | 本セッション | `app/src/main/cpp/ui/race_sex_panel*`, `app/src/main/cpp/ui/text_renderer.{h,cpp}`, `app/src/main/cpp/engine/renderer.{h,cpp}`, `app/src/main/cpp/tests/race_sex_panel_tests.cpp`, `app/src/main/cpp/jni_bridge.cpp`, `app/src/main/java/com/example/oblivion/{GameRenderer,CharacterNameBridge}.kt` | 済（master） | merged（2026-12-02 に `race_sex_panel*` を t#60 行へ移管）。**単一レーン。landing まで `race_sex_panel*` / `renderer.cpp` / `tests/race_sex_panel_tests.cpp` は並行不可触**。2026-11-29 に並行レーンとの同一ツリー同時編集が発生し HEAD がコンパイル不能になった（ヘッダ差分の巻き込み）→ 人間承認のパラメータ形（`trySetPlayerName(name, measured_width)`）に揃えて修復し、以後は本レーンが単一で持つ |
| ci-gates / golden | 本セッション→並行レーンが landing | `scripts/**`, `docs/evidence/**`, `docs/smoke-tests/**`, `.github/workflows/**`, `docs/claims.md` | master 済み | merged |
| re | RE セッション | `tmp/re/**`, `D:\re\**` | —（成果は master へ `re vXXX:` コミット） | active |
| real-data-gates | 本セッション | `scripts/run_fixture_gates.sh`, `.github/workflows/real-data-gates.yml`, `tools/host_tests/{make_fixture_dds.py,make_fixture_nif.py,make_fixture_bsa.py,fixture_parse_main.cpp,run_fixture_parse.sh}`, `docs/evidence/fixtures/minimal.{dds,nif,bsa}` | **済（d765ab2c）** | **ローカル検証済み＋CI green**（`real-data-gates` success）。陽性: DDS 16x16/mips1/DXT1/128B・NIF blocks=2/vertices=3/triangles=1・BSA→NIF opened/files=1/found/extracted/nifBlocks=2/vertices=3。**陰性 4 件**（DDS/NIF magic・NIF 型差し替え・BSA magic）が期待の落ち方で落ちる。NIF 生成器は `nif-core` の承認テストと **SHA256 一致**（`7EE12A60…`）。**Panel レーンの `make_fixture_esm.py`/`newgame_smoke.cpp`/`run_smoke.sh`/`android.yml` は触らない**。`run_host_tests.sh` には本レーンが 2 行（`build_host_rust.sh` 呼出＋`-lsynchronization`）を入れた（Panel 非干渉）。**限界**: 合成はパーサ挙動の固定のみ・実データ互換は証明しない |
| t#87-loadbsa | 本セッション | `app/src/main/cpp/engine/renderer.cpp`, `renderer.h`（`loadBSAArchives()`/`maybeRetryGameDataLoad()`/`seedChargenRaces()` ＋ `setChargenUi()`/`setOnCommit()`）＋ `game/chargen_commit.cpp`（commit の HP/属性ログ 1 行のみ） | master（269e594c） | **済**。実機 3 run 検証済み（emulator-5554）: ①ESM のみ＝`Loaded 0/22`・`Extracted Oblivion.esm`・`RACE=15`・`Record 1112136`、Done→Yes で `Race applied to player: Argonian (skillBonuses=7, spells=3)`・`chargen commit applied: race=0x00023FE9 hp=100/100 str=40 end=40`・`startGame`＋世界/UI。②ESM+`Oblivion - Meshes.bsa`＝`Loaded 1/22`・`Extracted`・`Loaded file from BSA *.nif`×5・`Mesh uploaded`×3。③`pm clear`＝ハングせず・`Oblivion.esm not found`＋`Retrying game data load`・ダイアログ1回・`chargen commit blocked`・`startGame` 出ず。`str/end=40`・`hp=100` は base（t#68 以降は `str/end` が race `ATTR` の性別行に変わる）。late-load 固有の残点は t#87 note（NPC/クエスト重複・リトライ上限後の復帰・`gameDataMissing_` リセット時期）。Panel レーンの欠陥は t#20/t#83/t#54 に起票 |
| t#86-fix / late-load / 版番号 | 本セッション | `scripts/build_host_rust.sh`, `app/src/main/cpp/engine/renderer.cpp`（late-load 重複）, `app/build.gradle`, `README.md`, `CHANGELOG.md`, `RELEASE_NOTES.md`, `.github/workflows/android.yml`, `AGENTS.md`, `docs/gotchas.md`, `STATE.md` | **済** | t#86（`.a` 再ビルドの E0463＝HOME 不一致で RUSTC 未設定＋scoop cargo）＝`31685060`、ゲート 2 回 exit 0。late-load 重複＝実機 A/B PASS（再入で重複なし・ESM 常在でテスト NPC 生成スキップ・NPC 2→105）。版番号＝`0.1.0`/`1000`＋CI 整合ゲートを導出等価から floor へ。AGENTS に §0〜§6＋`docs/gotchas.md` |
| t#82 golden 再採取 | 本セッション | `scripts/compare_golden.py`, `docs/smoke-tests/newgame.sh`, `docs/evidence/golden/newgame-no-esm-prefix.json` | **済（`8a8ca792`・2026-11-27）** | **この行は `8c33a1b6` の記録（ESM 条件で採取・10.4%・t#87 後で想定どおり）を置き換える。`8c33a1b6` は履歴に残す（誤記録の経緯ごと `git log` で追えるように）。** 並行レーンの未コミット WIP 3 ファイル（mtime 31h・停滞）を `wip/golden-lane`（`1f575195`）に保全し、退行（CI 依存の JSON 比較経路の欠落）を復元して feature を `22a295df` で着地。**いったん ESM 有りで採取（`2c46b359`）が条件違い（golden の前提は no-ESM）と判明→revert（`4d64da15`）**。原因は条件が golden にも CLI にも無かったこと。恒久対策: `newgame.sh --no-esm`（ゲームデータを run-as で一時退避・復元・ログ検証）＋`compare_golden.py` の `meta.esm`／`--require esm=absent`（`f076d198`）。no-ESM で採り直し（`8a8ca792`）: 旧 golden（`ee256c96`・t#87 前）との差 508/576 (88.2%) は `269e594c`（t#87）が `seedChargenRaces` に足した「Game data was not found」ダイアログが主因（「t#87 ではなく startGame/Unchanged」という前提は不正確）。run 2・run 3 とも `mean=0.00/0.01 changed=0/576` の 2 run 連続一致、`--require esm=absent` 通過。実機 emulator-5554 / 1280x960 / 240dpi / rotation 1 / Git Bash。終了コードも規約どおり（`c7802781`: ゲート失敗=2 / ツール異常=1）。**限界**: `Default path smoke` は CI で skip（hypervisor 無し）なので 2 run 一致はローカル証拠のみ |

| t#63 host-runner 並列化 | 本セッション | `tools/host_tests/run_host_tests.sh`（t#63 の compile 並列ブロックのみ）, `docs/claims.md`, `docs/evidence/215/**` | master | active（並列化は着地済み。陰性対照 2 つ＋緑＋wall time 384.9 s を取得。`run_host_tests.sh` は 2026-12-02 に別レーンの編集再開で一旦引き渡し） |
| t#60 panel 表示 spec 整合 | 本セッション | `app/src/main/cpp/ui/race_sex_panel*`, `docs/chargen_ui_spec.md`, `docs/evidence/217/**`（`ui_toggle.*` / `ui_slider.*` は文字を描かないため不要と判明。`ui_button.*` は共用だが色はパネル側から既存の `setLabelColor` で設定するので変更しない） | master | active（`chargen-panel` と `t#83` から `race_sex_panel*` を移管。`renderer.cpp` は t#87 行のまま）。A（Toggle/Slider 行ラベル、font 3/parchment/行 rect (0,0)）実装・エミュレータ確認済み（Main/Race/Hair）。**矢印 x は正典 XML で行相対 0（`race_template_toggle_left` は `<x>0</x><y>35</y>` 124×36、ラベルは `<x>0</x><y>0</y>`）なので動かさない**。ラベルと矢印/トラックの重なりは、現行 `ui_toggle.cpp:39-47` が矢印を縦中央に 0.8×行高で描くため（上端 `abs.y+0.1H`、行高 93 で `abs.y+9.3`）。形状補正は `ui_toggle.*` の別チケット（h=36/y=35/w=124 をインスタンス上書き） |

| t#56 toggle 矢印形状 | 本セッション | `app/src/main/cpp/ui/ui_toggle.*`, `app/src/main/cpp/ui/race_sex_panel_instantiator.cpp`, `docs/evidence/225/**` | master | active（正典 XML `race_template_toggle_left/right` = x=0 / parent.width−me.width, **y=35, h=36, w=124/121** に合わせる。既定式は据え置き、インスタンス側 `setArrowGeometry` で上書きして他画面のトグルに影響を出さない。**矢印 x は正典 0 のため動かさない**。マーカー（`dialog_selection_full.dds` w=parent.width h=64 y=25）は XML 上 hover ハイライトで、port の動く青セルは XML 根拠が無い → 別途裁定） |

| t#7 背景テクスチャ | 本セッション | `app/src/main/cpp/ui/race_sex_panel_instantiator.cpp`（背景 9 スライスの load/draw のみ）。読み取りのみ `ui_draw_helper.*` / `texture_loader.*` / `app/src/main/assets/textures/ui/menus/genericbackground__*.png`（**`race_sex_panel*` は t#60 行から引き継ぎ済み**。この行は instantiator への背景追加だけ） | worktree | active（正典: `race_background` = `generic_background.xml` include、`user0`=width 560 / `user1`=height 740 / `x=70` / `y=(screenH−740)/2`。user0/user1 は negotiate/levelup/message の背景で **width/height** と一貫。alpha trait 無し→1.0。描画は `RaceSexPanel::render()` 先頭・children より前。9 スライスは既存 PNG を `AssetManager` 経由で読み、**失敗時は現行の単色 (0.1,0.1,0.12,0.9) へ退避**。before は `docs/evidence/225/after_race.png`） |

| t#49 toggle 矢印 DDS | 本セッション | （済。`ui_toggle.*` は下の t#8 行へ引き渡し） | 済（6e0c7848） | landed（矢印を色クワッド→テクスチャへ。before/after＋陰性対照はコミット本文） |

| t#8 toggle/slider 行の正典合わせ | 本セッション | `app/src/main/cpp/ui/ui_toggle.*`, `app/src/main/cpp/ui/ui_slider.*`, `app/src/main/cpp/ui/race_sex_panel_instantiator.cpp`, `docs/evidence/227/**` | worktree | active（トラック → checkbox → 値テキスト → マーカー、1 項目 1 コミット。checkbox は XML に無い発明＝残す/撤去の裁定待ち。**`ui_toggle.*` は t#49 から引き継ぎ**） |

| t#4 button 行の押下マーカー（`UIButton`） | 本セッション | `app/src/main/cpp/ui/ui_button.*`, `app/src/main/cpp/ui/race_sex_panel_instantiator.cpp`, `app/src/main/assets/textures/ui/menus/dialog__dialog_selection_full.png`, `docs/evidence/234/**` | worktree | active（`UIButton` 塗りの既定を alpha 0 に＋`dialog__dialog_selection_full.png` を押下マーカーとして描く（white、alpha=`isPressed()?1:0`、最小表示 120ms、marker はラベルの下）。テクスチャ欠落時は**何も描かない**。HUD の 4 箇所（renderer.cpp）は before/after で要否を判定。**`ui_button.*` は t#60 が『変更しない』と書いたが本チケットで変更する**） |

| t#2 chargen の dx（水平中央寄せ）撤去 | 本セッション | `app/src/main/cpp/ui/race_sex_panel.cpp` の **`canvasOriginX`** のみ（`docs/evidence/237/**`） | worktree | active（`v675`: 原版は原点 (0,0) で絶対 x は `ui·s`。port の `(W−1280·s)/2` は divergence。`canvasOriginY` は不変更） |

| t#59 / t#57 NEW と launcher の安定 | 本セッション | `app/src/main/cpp/engine/renderer.cpp` の **`Renderer::render`** のみ（`t#59` = title 内の New Game ゲート L5141-5176／`t#57` = launcher 内の auto-skip L4862-4902）。`renderer.h` は触らない（`static bool` ローカルで足りる） | master | active（**`t#87` 行が持つ `loadBSAArchives` / `seedChargenRaces` / `onGameDataLoaded` / `ensureScenarioBuilt` / `setChargenUi` には触らない**。`race_sex_panel*` / `ui_toggle*` / `ui_slider*` にも触らない。読み取りのみ: `assetManager->getDataPath()` / `std::ifstream(path + "/Oblivion.esm").good()` / `TitleScreen::isGameStarted`。**`Renderer::maybeRetryGameDataLoad`（L3405）は不変更と裁定（2026-12-03）**: 初回失敗で止める案は L3406-3410 のコメントが示す「登録後に抽出が済むまで待つ」経路を壊す。データ欠落時のユーザーフィードバックは既に `gameDataMissing_` かつゲート開放（L3324-3325）→ chargen 到達 → `seedChargenRaces` の `showMessage`（L3458-3462）が担う） |

| t#58 size 伝播 | 本セッション | `app/src/main/cpp/ui/ui_component.*`（**済。`ui_component.*` は共有へ戻す**）, `app/src/main/cpp/tests/race_sex_panel_tests.cpp`, `docs/evidence/222/**` | **済（c941292c）** | 完了。`addChild` が親の `screenWidth`/`screenHeight` を子へ伝播。host テスト 3 本＋陰性対照（①③ FAIL / ② 仕様上 PASS）。`t#60` の `instantiate()` 呼び出しは belt and braces として残置。限界: `launcher_screen` / `settings_ui` は auto-skip で到達不能、`title_screen` は動画背景で画素比較不能 |

### Panel レーンに残っている項目（当方は `race_sex_panel*` / `ui_toggle*` / `chargen_commit*` を触らない。`renderer.cpp` は t#87 行が担当）

| 区分 | 項目 |
|---|---|
| **残** | `V-664-3`: `on_commit_`（共有 `game/chargen_commit.cpp`）で Legacy と同順に **race 由来の health** を適用する（`V-664-3` の式は v636 で確定＝level 1 の maxHealth は 2 × Endurance、**実装済み t#74**）。**属性・skill・HP/MP/SP の base 適用は t#68 で `applyRace` が実施済み**（属性は RACE `ATTR` の性別行を代入。`V-664-2` close）。**`startGame()` は t#87 行が `renderer.cpp` の `setOnCommit`（Panel 経路）に入れた＝landed。Panel レーンは同じ 1 行を書かないこと（二重実装の回避）**。完了条件は実機でセル侵入まで到達し、その画面で golden #2 を採取（golden #1 は V-664 完了後に再採取して `newgame-no-esm.json` へ改名） |
| **一部済 / 残** | **`UIToggle` のクリック処理**（`ui_toggle.cpp` は 31 行で `render()` のみ）。**実装済み**: **bool 反転 = 210 Gender のみ**（2026-11-27・`RaceSexPanel::handleClick`。host テスト＋実機 probe。`CommitInput.gender` → `Player::gender` まで通した）／**index 巡回（wrap）= 204 Eyes / 211 Race / 214 Style / 215 Hair Color**（**204 は t#72 で bool→index に訂正**。`[+0x87C]` が配列添字、範囲は暫定 0..1＝max = 眼リスト件数−1。チケット `t#66`。`t#76` 本体 landed・`b8e51e00`。`Element.index` を真実に、`render()` は `toggleDisplayIndex/Count` 経由、端は wrap＝`V-654-3` close。実機でマーカー追従を画素実測）。**範囲（min/max）= `t#67` で確定**（コード供給。`FUN_005c7ba0` が `Tile::UpdateFloat(0xFB2=user4, min)`/`(0xFB3=user5, max)` で XML 既定を上書き。INI/ESM から直接読まない）: **215 = 0..15（定数。16 色パレット `iHairColor00..15`）＝実装済み**、**214 = 0..(race の hair リスト長 − 1)（ESM `HNAM`。未 parse のため port は暫定 0..1＝チケット `t#66`）**。**適用先** `[+0x870]`/`[+0x88C]`/`[+0x8F0]` の actor 受け皿は無い＝チケット `t#13`（`t#72` の Eyes `[+0x87C]` と相互参照）。**215 は範囲 16 でも色未適用のため見た目は変わらない（マーカーが 16 セル動くだけ。色はチケット `t#13` 待ち）**。`handleClick` は 210 だけ反転する（204/211/214/215 は index 巡回へ回るので二重処理にならない）。完了条件: 実機で Eyes/Gender を押して画素変化が出ること／211・214/215 が二重処理にならないこと |
| **済** | `initialize()` の無描画修正（landed 済み・`2e550a68`） |
| **済** | `bad_weak_ptr` クラッシュ（`shared_ptr` 所有・landed 済み・`0e9b8aef`） |

## 環境の罠（再発防止・2026-11-25 実測）

**症状**: ホスト Rust を GNU で組むと
`error[E0786]: found invalid metadata files for crate 'thiserror_impl'`（`invalid metadata version found: ...\build\thiserror-impl\<hash>\thiserror_impl-<hash>.dll`）。
**原因**: 共有 `target/` に**別ツールチェーン**（scoop=MSVC）の proc-macro 成果物が残っていた。
アーティファクトの種類ではなく **target ディレクトリの混在**が原因。`--target` を付けても
proc-macro は `target/<dir>/release` 側に出るため、同じ dir を共有すると再発する。

**対処**: `scripts/build_host_rust.sh` に集約（toolchain/RUSTC を rustup の GNU 実体へ固定・
`--target x86_64-pc-windows-gnu`・`CARGO_TARGET_DIR=target/gnu`・ビルド前にその dir だけ clean）。
既に `lib*_ffi.a` があれば作り直さない。

**規則**: 既定の `target/` を GNU ホストビルドに使わない（MSVC と同じ dir を共有しない）。

**症状 2（MinGW のリンク）**: ホストのリンクが
`undefined reference to 'WaitOnAddress' / 'WakeByAddressSingle'`（約 50 件）で落ちる。
**原因**: Rust std の Windows 同期プリミティブは MinGW では `libkernel32.a` ではなく
**`libsynchronization.a`** にある。`run_host_tests.sh` の `EXTRA_LIBS` に入っていなかった。
**対処**: MinGW の `EXTRA_LIBS` に **`-lsynchronization`** を追加（実測 2026-11-25:
追加前 308 undefined → 追加後 0、`dds-ffi 0.1.0` が起動）。

**配線（本レーンが実装・Panel 非干渉）**: `tools/host_tests/run_host_tests.sh` に
(1) アーカイブ探索の前に `bash scripts/build_host_rust.sh >&2`（`OBLIVION_RUST_SKIP_BUILD` で無効化可）、
(2) `EXTRA_LIBS` へ `-lsynchronization`。`run_fixture_parse.sh` からも同スクリプトを呼ぶ。

## 滞留の棚卸し（この表を縮めるのが最優先の仕事）

未マージブランチの棚卸しは `python scripts/check_wip_limit.py --overlap` が列挙する。
