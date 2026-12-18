# tmp/re/ 採番台帳（used numbers）

- 目的: 番号衝突（例: `v663` を R6 に切ろうとして既存 Random/Reset 裁定と衝突）を防ぐ。**依頼を切る前に本ファイルで空きを確認し、採番したらここに追記してから投入する。**
- 更新日: 2026-12-02。基準: `tmp/re/*.md` の実ファイル名（`v<num>_*.md`）。
- 判定語彙: 使用中 = 実ファイルあり / 予約 = 依頼済みで出力待ち / 空き = 未使用。

## 使用中（実ファイルあり）

| 番号 | 主なファイル | 備考 |
|---|---|---|
| v600–v649 | `v600_*`〜`v649_*` | 連番（`v650` は欠番） |
| v651 | `v651_precheck_all_baseline_ruling.md` | |
| v660 | `v660_random_reset_eyes_race_ruling.md` | |
| v661 | `v661_attribute_skill_rows.md` | R2 属性/技能行（SkillsMenu `0x408`） |
| v662 | `v662_toggle_slider_label_rect.md` | R1 トグル/スライダ label（`[部分確定]`） |
| v663 | `v663_random_reset_impl_ruling.md` | Random/Reset 実装 |
| v666 | `v666_hair_eye_apply_path.md` | R4 hair/eye 適用経路（追補・追補2・追補3） |
| v667 | `v667_wrap_break_rule.md` | R6 折返し規則（追補・追補2・追補3 で算術を閉じた） |
| v668 | `v668_skillsmenu_scope.md` | R2 SkillsMenu スコープ（vtable 訂正 C-1） |
| v669 | `v669_race_dnam.md` | RACE.DNAM のサブレコード処理 |
| v670 | `v670_hair_list_build.md` | hair リスト構築（適格フィルタ・max 式・0/−1 縮退） |
| v665 | `v665_bsa_ui_data_locations.md` | BSA と UI データの所在 |
| v664 | `v664_label_color_and_scale.md` | ラベル色（白）とキャンバス変換（0.439 は未確定） |
| v671 | `v671_eye_default.md` | ENAM 空時の EyeDefault フォールバック |

## 予約（依頼済み・出力待ち）

| 番号 | 用途 | 状態 |
|---|---|---|
| — | なし | 次は v672 |

## landed（本便）

- v662 R1 追補: `tmp/re/v662_toggle_slider_label_rect.md` 133 → **275 行**（追補節のみ追加、2026-12-02 16:26）。`precheck.py` OK。
- v666 R4 追補 §A〜§G: 2026-12-02 16:03 統合済み（U-1〜U-5 と陰性対照 A〜E は残存）。
- v667 R6 追補＋追補2: 2026-12-02 追記（既存本文不変）。

## 空き

- `v650`, `v652`–`v659`, `v664`（予約）, `v665`（予約）, `v668`（予約）, `v669`（予約）, `v670`（予約）
- **次に切るなら `v671`**。

## 注意

- 過去に同一番号へ複数ファイルが付いた例がある（`v635_*`×2、`v636_*`×2、`v637_*`×2、`v638_*`×3、`v640_*`×2）。**新規は 1 番号 1 ファイル**とし、追補は既存ファイルへ節を足す（上書きしない）。
- 本表は `tmp/re/` 内の裁定書のみを対象とする。`D:\re\` の probe（`v667_verify*.py` 等）は本表の対象外だが、裁定書の probe 欄に必ず列挙する。

## 追記（2026-12-04）

| 番号 | 主なファイル | 備考 |
|---|---|---|
| v677 | `v677_toggle_value_text.md` | R7: toggle/slider 値テキスト（user6）の供給元（#227） |
| v678 | `v678_skillsmenu_rows.md` | （別レーン） |
| v679 | `v679_wrap_rules.md` | （別レーン） |

- v677 は `FUN_005c7ba0`／`FUN_005c5f00`／`FUN_005c5c30` の `push 0xFB4`（value, user6）と `push 0xFB0`（label, user2）を分離。空 Hair の値は GMST `sBald`="Bald"（v670 §3 の「空文字」を訂正）。

## 追記（2026-12-07）

| 番号 | 主なファイル | 備考 |
|---|---|---|
| v694 | `v694_hud_buttons.md` | HUD の UIButton 4 サイトは port 独自・全テクスチャ無し・塗りのみ（#234 ③） |
| v696 | `v696_commit_path.md` | `FUN_005C28F0`（commit/close）の書き込みは 3 件のみ・外見は書かない（#211/#234） |
| v701 | `v701_click_timing.md` | `clicked` は per-frame パルス・送出は同一フレーム。DOWN/UP のエッジ方向は [未確定]（#234 ③） |
| v704 | `v704_duplicate_triage.md` | #032/#033/#034 の重複判定。直撃 = v610 / v559 / v562+v566。推奨 close / close / close+残項目 |
| v702 | `v702_done_rect_marker_clip.md` | Done は `button_long.xml`(177x44) の専用 rect。原作 Done に marker 無し＝clip は port stopgap（v701 追補で DOWN/UP=UP 確定） |
| v705 | `v705_button_template_hover.md` | marker 系=101/102/103+button_floating、texture `*_on` 系=button_long/short/xtralong、なし=button_no_background。Done の hover は button_long_on |
| v681 | `v681_rect_alpha_border.md` | 未指定 `<alpha>` は原作 0（不可視）で port 1.0 は逆／枠厚 44 は canvas（port は device 直書き）。④ 前確認: generic 経路は**テスト専用（live 未配線）**、rect 未指定 317/439。⑤ 受入: s 倍で emulator 44→55 |
| v706 | `v706_button_long_on_crop.md` | button_long_on = shared_button_long_on.dds 256x64、crop(0,0,176,51)、UV 0.6875/0.796875。button_floating_2/3 も marker 系 |
| v698 | `v698_user13_writer.md` | `user13`(0xFBB enabled) の書き手 35 サイト（chargen=FUN_005C34D0 動的7/FUN_005CA010 初期化5）。無効=矢印/バー alpha 128（marker 非依存）。V-616-3 を閉じ（個数のみ [部分確定]） |
| v714 | `v714_attr_layout.md` | RACE `ATTR`=16B（8×int8 male + 8×int8 female 属性デルタ、[+0x74]/[+0x80]）。HP=Endurance×2.0、base=40（#179） |
| v712 | `v712_scroll_input.md` | scroll 入力の意味論: arrow±user3/bar±user4/manual user9×user3、clamp[0,user2-user1]、慣性なし、**drag は原作にもある**（[確定負]）。wheel 実量は [未確定]（V-652-3） |
| v713 | `v713_scroll_consume.md` | scroll 消費: 値=items・行原点=値×行高、`0x5C3BE0`(vtable+0x20) は pane の user8/user9 を更新（[部分確定]） |
| v697 | `v697_appearance_live_cancel.md` | 外見の live 適用と「中断で戻るか」（#211）。`[0xB3B5D8]`=commit ラッチ（読: FUN_005c2bf0/tick）。tick は player 直接書込0（menu フィールドのみ＋helper）。ctor にスナップショット無し。→ **中断で戻さない** [部分確定] |
| v715 | `v715_statsmenu_values.md` | StatsMenu p3 の値列 `stat_item_value`（`#224`/`t#021`）: **id なし**・x555/y20・wrap 250・center・`<string>`=`parent().user3`（`0xFB1`=skill current, `fild dword`）・色=user3 vs user7 の under(208,0,0)/even(51,79,142)/over(0,128,0)。**整形=グローバル `%0.f`（整数・小数なし、per-tile format 無し）**＝v687 U-4 解消。render `FUN_00592390`（vtable 0xA6AEC4 slot+08）。loader の float/string は [部分確定] |
| v716 | `v716_clas_bsgn.md` | CLAS/BSGN の実データ（`#224`/`t#021`）: **CLAS=111 件・選択可否=DATA+0x28 bit0（`form+0x60`=`0x51BEC0`）・選択可=21 標準クラス / 不可=90**（v261 の bit0「Autocalcs」を「選択可(playable)」へ実データ相関で更新）。**BSGN=13 件・フラグ無し**（DATA 0 B）。BirthSignMenu XML は単一表示（一覧 template なし）で選択機構は [未確定] |
| v717 | `v717_name_field.md` | 名前欄（race_name id10）の入力と検証（`#224`/`t#021`）: **最大長=文字数でなく描画幅 `editor+0xC`=420 px**（`0x57DE00` の `width<=+0xC`、入力時のみ）。**禁止文字なし**（空/全スペースのみ拒否）。拒否=メッセージ `0x579c10` で "You must first enter a valid name."（`[0xB39438]`=sNoNameCharacter）。受理=母音で a/an。**caret=`0x7F`**（`0x5801CA add bl,0x7f`）。保存先=`[obj+0xA4]`（v352） |
| v718 | `v718_label_indent.md` | 行ラベルの x インデント（`#217`/`#224`）: 行テンプレート 101/102/103 のラベル（`user2`, font 3）は**全種 x=0・y=0**（pane.x=0＋row.x=0）＝**インデントなし**。**button 行のみ表示名 `user6` が中央寄せ**（`race_template_button_text`, x=width/2）＝別扱い。port は left/center を再現（`instantiator.cpp:149` / `ui_button.cpp:339`）。実画面ラベル開始 x は `[部分確定]` |
| v719 | `v719_b37d00.md` | `[0xB37D00]` の正体（`#224`/`#211`/`#16`）: **INI 設定 `iClassCharactergenClass` の値 = formID `0x230E6`（CharactergenClass）**。書き手 = static init `0x9EDEAB` の 1 件のみ、読み手 = 5 件（`0x51C090`/`0x5222D0`/`0x5C28F0`/`0x662750`/`0x663C50`、全て `cmp [class+0xC]`）。→ **race formID の線は [確定負]**（CLAS の chargen 基底クラス判定） |
| v720 | `v720_player_fields.md` | `[player+0x184]` / `[player+0x1DC]`（`#224`/`#211`）: **`+0x184`=major(クラス)技能の上昇カウンタ**（増分 `0x50D1BA +=edi` は `isClassSkill` ゲート付き＝**v406 裏取り**、リセット `0x5C29F1`）。`+0x184`>=10（`iLevelUpSkillCount`）で **`+0x1DC`=1**（`0x50D2B1`）＝**レベルアップ可能フラグ**、commit で `0x5C2A01`=0。offset は多数オブジェクトに同名（`+0x184`=171/`+0x1DC`=26 site）で player は base=`[0xB333C4]` で選別 |
| v721 | `v721_text_draw_canon.md` | メニュー文字描画の正典（`t#227`）**第一版**: TileText vtable `0xA6AEC4`（slot+08=`FUN_00592390` render、slot+04=既定色 `0x592250`）。**`<font>`(`0xFD3`, 1-based)→`fontTable[f2i(font-1)]`（`0x576A30()`）**、色=`0xFCC/FCD/FCE`+`0xFA7`、`<string>`(`0xFDE`)=非空文字列 or `%0.f`、描画=`0x590580`→`0x6FF8A0`。justify(`0xFD1`)/wrap/描画順の本体は次便 |

- **未収録の欠落**: 本表には `v683`〜`v696` が**未反映**（ファイルは実在: `v683_mouseover_any`/`v684_slider_drag`/`v685_description_block`/`v686_button_feedback`/`v687_skill_value_column`/`v688_scroll_marker`/`v689_esm_special_chars`/`v690_disablefade_mouseover`/`v691_appearance_apply`/`v692_classmenu_rows`/`v693_preview_face_shape`/`v694_hud_buttons`/`v696_commit_path`）。`tmp/re/v680*`/`v682*`/`v695*`/`v697*`/`v699*`/`v700*`/`v703*` は **ファイルが存在しない**（生死確認の結果・2026-12-07）。
- v694 は XML 正典（`menus/main/hud_main_menu.xml`）＋ port ソースの読みのみ。**バイナリ命令は踏まず**、Ghidra 停止（`list_instances` = instances 0）のため EXE は md5 同定にのみ使用。

## 追記（2026-12-08）— v680 の close

- **`v680`（行ラベルの x インデントの調査）は `v718` で決着 → close**。根拠: `v718_label_indent.md`（行テンプレート 101/102/103 のラベルは全種 x=0・y=0、button の表示名のみ user6 中央）。`v680` はファイルを作らず（`tmp/re/v680*` 不在）、session-memory の「優先度を下げられる」記述のみだったため **`v718` に統合**して閉じる。
- **`#235`（= tsumugi `#49`、Toggle/Slider 矢印の DDS 描画）は既に archived**（arrow landed commit `6e0c7848`）。追加操作なし。

## 追記（2026-12-08）— v733 / v734

| 番号 | ファイル | 内容 |
|---|---|---|
| v733 | `v733_disasm_index.md` | `.text` 線形索引（2,277,975 行）と trait 名登録表の全 223 件。`0x58A0A0` は名前→id 登録器（`ret 8`、関数本体 `0x58A1C0..0x58B03A`）。`0xFD4`=wrapwidth / `0xFD5`=wraplimit / `0xFD6`=wraplines / `0xFAB`=depth / `0xFA6`=locus / `0xFD7`=pagenum。索引再生成コマンドを本文に固定 |
| v734 | `v734_wraplimit_enforce.md` | `push 0xFD5` は 2 site（登録器 + render getter）のみ、`cmp esi,0xFD5` は 1 site（setter の再レイアウト分岐）。render 内に `cmp ...,0xA` は 0 件。行数上限としての強制点は `.text` に無い → `[確定(命令)(negative)]`。`0xFD5` は inout メトリクス扱いで B-2 の入力を外す |

- 作業ディレクトリ: probe は `D:\re\`（`v733_probe2..5.py` / `v734_probe1..2.py`、`trait_names.tsv`）。裁定は `tmp/re/`。
- `trait_names.tsv` は `D:\re\` に置いた作業物で、リポジトリには含めない（PROBE/抽出物の置き場ルール）。

## 追記（2026-12-08）— v735

| 番号 | ファイル | 内容 |
|---|---|---|
| v735 | `v735_depth_and_fields.md` | A-8 訂正（depth 化）。`0x59272A` の 3 store は `edi+0x54`=座標A / **`edi+0x58`=GetFloat(0xFAB)×-0.008（変換後深度）** / `edi+0x5c`=座標B。`0x576670` 既定 `+0x54=0/+0x58=0/+0x5c=縦オフセット`。`-0.008`(0xA68FD0) は 8 site 共通の depth→座標スケール、0x57E7C0 で viewport 次元（0xb06c4c/50）へ。`0x588D90`=親鎖(+0x10)を `locus(0xFA6)==2.0` ゲートで depth 累積、`0x589390`=親鎖をルート直下まで遡る **locus 鎖末端**（最深子ではない）。B-1d: `0x5763CA` の `ebx`=ctor（arg3 先ではない）→ `0xFD4`/`0xFD5` は clamp 正規化後 tail が上書きし `0x576740/0x576743` が render ローカル（E−0x9C/E−0x8C）へ書き戻す。`0xFD5` は SetFloat されず render も E−0x8C を読まないため trait は入力のまま（実質 dead output）。 |

- v721 側に「第四次 追補 v735」を追記し、A-8-1 の「0xFAB=水平オフセット」を `[確定(命令)(negative)]` 撤回。`0x589390` の「最深子」を「locus 鎖末端」に訂正。C-0 の表題を「0xFAB(depth) の適用点」に変更（`tmp/re/v721_text_draw_canon.md`）。
- tsumugi `#227` に v735 訂正 note（version 12）。
- 未確認: `+0x54/+0x5c` の軸名（x/y）、`A`/`B` の render ローカル供給元（E−0x5C / E−0x70）、`0xb06c4c/50` の直接ラベル。B-2 以降は未着手。

## 追記（2026-12-08）— v736（B-2 折返しの適用点）

| 番号 | ファイル | 内容 |
|---|---|---|
| v736 | `v736_wrap_split.md` | `FUN_00575B40` の折返し適用点。閾値 `0x576019 cmp ebx,[eax+8]`（`+8`=0xFD4 wrapwidth）→ `jle 0x576226`=分割しない。fall-through で 3 分岐: 空白=`0x5760E7` で空白を改行に置換 / `~`=`0x576075/79` で `"-\n"` 挿入 / 候補なし=`0x576176/7a` で `-`＋`\n` の文字分割。明示改行（ctor+0x1c=0x0a）は `0x575EFA` で幅判定より先。**分割器は行数 > `+0x14`(0xFD6 wraplines) で `0x57625E`→`0x57628A` 停止（trim）**。送り幅は `0x9828c0`(f2i) of グリフ表 `[font+0x38]+0x128+char*0x38`。 |

- **B-2 の結論**: 「`0xFD5`(wraplimit) は無効」でも、**分割器は `0xFD6`(wraplines, +0x14) では止まる**（`0x57625E`、slot E−1160 = `0x575C10` の stash と同一）。したがって行数制限は「コピー段の窓だけ」ではない。B-3 で停止/trim（`0x57628A` の逆走査）と窓の関係を詰める。
- 未確認: `0x57628A` trim の終端条件、render が渡す `0xFD6` の実数値（B-3 域）、`0x9854C0` の引数順、`0x401E60` の realloc 契約。

## 追記（2026-12-08）— v737（B-3 停止と trim ＋ 0xFD5 escape）

| 番号 | ファイル | 内容 |
|---|---|---|
| v737 | `v737_wrap_stop_trim.md` | `0x57625E` の停止は `[esp+0x5c]`=上限（ctor+0x14, `0x575C10` stash, slot E−1160）/`[esp+0x2c]`=行カウンタ。条件は「行数 > 上限（厳密超過・signed）かつ出力長 > 0」（`0x576269 jle`/`0x576271 ja`）。trim は `0x57628A` で最後の改行まで逆走査→改行位置を NUL（`0x5762B0`）、バッファ=出力 `edi`、記号なし、残テキスト破棄。ctor+0xc=`[esp+0x24]`=trim 後高さ（行高を減算 `0x5762BD/0x5762C4`）。`0xFD5` は arg3=&E−140 へ書き戻すが SetFloat(0xFD5) 無し＋E−140 非読のため trait は入力のまま（実質 dead output）。 |

- **A-2**: `[esp+0x24]` = 縦方向の累積高さ（px）。行数は `[esp+0x2c]`。`0xFD5` は高さ、`0xFD6` は行数。 **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: この「`0xFD5` = 高さ」は **trait の用途ラベル**に過ぎない。`wraplimit` が高さとして効くのは **分岐 B（`ishtml>0` または `fontflag!=0`）のときだけ**（通常経路は layout 高さ。v740/v741）。行数上限としては完全不活性（v737）。
- **B-3 閉止**。v724 の canon 転記はレーン A/B/C 報告後にまとめる。
- 未確認: E−140 の read 全列挙（既存 probe は store のみ）、ctor+0x18（結果長）の他経路 read。
- **追補（`[esp+0x24]` 初期化）**: 初期化は `0x575BC4 mov [esp+0x1c],eax`＝`f2i(font+0x38->+0x850)`（slot E−1216）。ctor+0xc は値ロード 0 件（cmp/mov-INT_MAX/mov-tail のみ）で初期化元になり得ない。`[esp+0x24]` は `cmp` に現れない（`0x575F51` の cmp は E−1212 の別 slot）。→ **wraplimit(0xFD5) は完全に不活性、clamp も dead**。port は `0xFD5` を不活性 trait として扱う。`[確定(命令)(negative)]`
- **v721 B 節（統合 2026-12-08）**: `tmp/re/v721_text_draw_canon.md` に B-1（arg2=0xFD4/arg3=0xFD5/arg5=0xFD6/arg6=0xFD1、絶対番地 E−0x9C/−0x8C/−0x90/−0x84）・B-2（空白→改行置換 / `~`→`"-\n"` / 候補なし→`-`＋改行 / 明示改行最優先 / タブ候補外）・B-3（wraplines 停止 `0x57625E`→`0x57628A` trim、最後の改行まで NUL、記号なし、残テキスト破棄）・B-4（`0xFD5` 完全不活性、clamp dead、`[esp+0x24]` init=font+0x850）・B-5（持ち越し 5 件）・port 最終行を転記。

## 追記（2026-12-08）— レーン A/B/C/D（v722/v724/v725/v739）

| 番号 | ファイル | 内容 |
|---|---|---|
| v722 | `v722_showmessage.md` | showMessage = `FUN_00579C10`（cdecl 可変長、text,cb,flag,btn1,...,NULL→`0x5BC8B0`/`0x5BCC00`）。call site 90（即値 0 / GMST 66 / 可変 20 / 間接 3 / 戻値 1）。**非ブロッキング**（直後 add esp）。chargen 名検証 = `FUN_005CC200` id 0x5A → `0x5CCA77` → site `0x5CCBC8`。XML `menus/message_menu.xml`。 |
| v724 | `v724_font_table.md` | `0x576A30`=font-table lazy singleton（引数0・`ret c3`×2・0x18B・ctor `0x576420`）。表 5×ptr(4B)、索引 `f2i(0xFD3-1.0)`@`0x9828C0`、**範囲チェック無し（OOB）**。fontobject 0x3C / FontData `0x3928=0x128+256*0x38` / glyph `0x38`。**送り幅=`entry+0x30+entry+0x24`、行高=`FontData+0x850`（=`glyph[0x20=space]+0x28`）**、`[0xB24/0xB30]`=ハイフングリフ。既定 font=3。 |
| v725 | `v725_clas_hair_eyes.md` | CLAS playable bit0 は getter `0x51BEC0` の **7 site** に集約。21/111 選別は `FUN_00597340`（ClassMenu 0x406）の `0x59737A je`。**HAIR.DATA は 1 byte(`+0x48`)、bit3 は色名ラベル抑制のみ（候補除外なし）**。EYES.DATA は `+0x30` bit0、グローバル EYES リストは `0x44D950` 型8→`lea [edi+0x3c]` で構築（v691 U-2 訂正）。 |
| v739 | `v739_render_reads.md` | `FUN_00592390` D₀=E−184（ret で 0 閉合）。値 read 41 / lea 9 / store 68。**E−0x8C(0xFD5) の値 read=2**（`0x592822` 0判定 / `0x592947 fild`→`0x592951 push 0xFCA`→`0x58CEB0`）+ lea 1（`0x5926FC`=0x576670 arg3）+ 再 store 1（`0x592909`）。E−0x5C←0xFAD=`x`、E−0x70←`fchs(0xFAC)`=`−y`。`edi+0x54←E−0x5C`、`edi+0x5c←E−0x70`。検算 0x592441=E−0x84=0xFD1 / 0x592417=E−0x8C=0xFD5 / 0x5926F6=E−0x90。 |

- **canon B-4 更新（v739 反映）**: `E−0x8C` の値 read = 2 件（`0x592822` 0→INT_MAX / `0x592947`→`0xFCA`）。→ **0xFD5 スロット（layout 高さ）は `0xFCA` に消費される**。「出力未消費」は撤回。port は 0xFD5 を入力として保持しつつ、`0xFCB←0xFD4`（幅）/`0xFCA←0xFD5`（高さ）を実装する。`[確定(命令)]` **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: 「`0xFCA←0xFD5`（高さ）を実装する」は**無条件では誤り**（v740 が後続で訂正）。`0xFD5` が `0xFCA` に入るのは **分岐 B（`ishtml>0` または `fontflag!=0`）のときだけ**。通常経路（分岐 A）の `0xFCA` は **layout 高さ**（`0x576743` writeback）で `0xFD5` は不関与。`0xFCB←f2i(0xFD4)` は両経路共通。
- 未確定: v722 arg2 consumer / v724 `font+0x0C` 等 / v725 `0xB33A98` RTTI / v739 分岐A/B の「生値 vs 正規化」区別・`0x58CEB0`=UpdateFloat の再検証。

## 追記（2026-12-08）— v740（分岐条件と 0xFCA/0xFCB）

| 番号 | ファイル | 内容 |
|---|---|---|
| v740 | `v740_fca_fcb.md` | `0x5926A4`/`0x5926B3` の分岐（`[esp+0x17]`=`0xFD8` 由来、fontflag=`0x576A30()[+0x14]`）。**分岐 A（条件=両 0、`0x576670` を呼ぶ）**: `0x576743` writeback で E−0x8C ← layout 高さ → `0xFCA`←layout 高さ。**分岐 B（呼ばない）**: `0x592822`→`0x592909` で E−0x8C ← 正規化 `f2i(0xFD5)`（0→INT_MAX）→ `0xFCA`←正規化値。合流 `0x592933 fild [E−0x9C]→push 0xFCB`（`0xFCB`←`f2i(0xFD4)`）/ `0x592947 fild [E−0x8C]→push 0xFCA`。`0x58CEB0`=素の SetFloat（`ret 8`、既存値 read/clamp 無し）。 |

- **結論**: `wraplimit` は「layout をスキップする条件下でのみ」`0xFCA`（高さ）に効く。通常経路は layout 高さ。canon B-4/port を改訂。分岐 B は `0x578C10==0` で早期終了（書かない）。
- 未確定: `[0xA2FAA8]` 値、fontflag `[+0x14]` の意味、`0x58CA00` 内部 clamp、`0x578C10` 判定の意味。

## 追記（2026-12-08）— v741（分岐の構成要素）

| 番号 | ファイル | 内容 |
|---|---|---|
| v741 | `v741_branch_closure.md` | `0xFD8`=**ishtml**（`0x58AB3E`）、`0xA2FAA8`=**float 0.0**、`[esp+0x17]=(ishtml>0)`。font 表 `+0x14`=byte フラグ（v724、意味未確定）。`0x578C10`=**常に AL=1**（`0x578CBD ret 0x10`）→ 分岐 B の早期終了は**死コード**。`0x58CA00`=変更検出のみ、**clamp 無し**。`0xFCB`=width / `0xFCA`=height / `0xFEF`=pagecount。|

- **非対称の正規化**: height(E−0x8C) の 0→INT_MAX は分岐 B のみ / width(E−0x9C) の <1→aspect（`0x592680`→`0x57D7A0`）は分岐前で両分岐。→ **分岐 B では `0xFD4` slot が `>=1` のとき `0xFCB`(width) に生値で入る**。
- 分岐 B = 「ishtml>0 または fontflag!=0」＝計測せず宣言値（`0xFCA=height←0xFD5`）採用。canon B-4/port 改訂。
- 未確定: font `+0x14` の writer/意味、`0x57D7A0` の定数値、`0x58CA00` 内 `0x588930`/`0x58bee0` の意味。

## 追記（2026-12-08）— v742（残り 3 穴）

| 番号 | ファイル | 内容 |
|---|---|---|
| v742 | `v742_residuals.md` | `0xB3A6BC` アクセスは 5 件のみ（getter load/store `0x576A51/7B/92`、cleanup `0x577270/8B`）→ グローバル経由の `[+0x14]` writer は **0 件**。`0xa68d70`=960.0 / `0xa688a8`=float 1280.0 / `0xa688a0`=1280.0。`0x57D7A0()=0xb06c4c/0xb06c50×960`（順序なし 1280）。`0x588930`=リスト破棄（unlink+free）/ `0x58BEE0`=型(`+0x18`)/値(`+4`) の変更適用 dispatcher。`+0x1a` 読み手は offset 非一意（166 件）で未特定。writer=`0x58CA06`(1)/`0x58CA88`(0)。 |

- **canon 訂正**: `0x58CEB0`/`0x58CA00` を「clamp 無し／既存値比較で modified(`+0x1a`) を立てる」に。旧「素の SetFloat、既存値 read 無し」を `[確定(命令)(negative)]` 撤回。port に「差分時のみ modified」を追記。
- 未確定: font `+0x14` writer/意味、`0x57D7A0` の px 妥当性、`0x58BEE0` の引数 1、`+0x1a` 読み手と commit 連携。

## 追記（2026-12-08）— レーン J（t#232 canvasScale, report-only）

- 専有 `tmp/re/232_canvas_scale.md`（**L1 のため `app/` 未編集・非ビルド**。置換案スニペットと机上数値のみ、適用は L2 待ち）。
- `UIDrawHelper::canvasScale(screenW,screenH)` = **生 device px・base 1280x960・一様 `min`**（`docs/todo.md:95`）。ただし**実装は現行ツリーに無い**（`grep` 一致は `docs/todo.md` のみ、`git log -S "canvasScale" -- app/` = 0 件）→ **docs と code の食い違い**。
- 4 site 分類: ①`UIInventoryPanel::onScreenResize`（min・生 device）②`loading_screen`（min・生 device、4 重複）③`ui_container_menu`（軸別・生 device）④`ui_sleep_wait_menu`（軸別・生 device）。既スケール値は ③ の `1280*sx` のみ。
- 机上一致: ① ② は `canvasScale` 置換で `1.25`/`1.0` 一致。③ ④ は潰すと `1920` vs `1600`（Δ320）で非一致 → **現行維持**、枠厚のみ `canvasScale`。
- port 要件/適用: **L2 明示後**に ① ② を drop-in、③ ④ は維持（要件判断待ち）。

## 追記（2026-12-08）— レーン I（v731/v732 変更検出と race guard）

| 番号 | ファイル | 内容 |
|---|---|---|
| v731/v732 | `v731_changecheck_guard.md` | v731 `FUN_005C28F0` の変化ガード `0x5C2986 je 0x5C2ABC`。比較 = `[0xB37D00]`（CharactergenClass）vs `[[g_thePlayer→vfunc_170()+0x104]+0xC]`（`0x5C2983`）。不変時は **revert 塊（`0x5C29F1/0x5C2A01` の `[player+0x184]/[player+0x1DC]=0` 含む）を飛ばすだけで早期 return せず**、`0x5222D0`（class 再適用）と共通尾 `0x5C2AC5` は両枝実行。`[player+0x184]/[player+0x1DC]` は読取 0・書 2。v732 `[0xB37D00]` 参照 7 件 = 値読取 5（`FUN_0051C090`/`0x5222D0`/`0x5C28F0`/`FUN_00662750`/`FUN_00663C50`）＋ addr 2（init/dtor）、書 0。不一致でメッセージ無し。port 差分: `chargen_commit.cpp:40` の `player.raceFormID`（race=0 参照）→ class-vs-CharactergenClass。 |

- 未確認: `FUN_005222D0` の `[esp+0x6]` フラグ消費、port `Player` の class formID フィールド名。

## 追記（2026-12-08）— レーン F/G/H（v726/v727/v729-v730）

| 番号 | ファイル | 内容 |
|---|---|---|
| v726 | `v726_race_strings.md` | ESM md5 `1d276c84cbefb66cb420150801f49f3d`。RACE 総数 15。**FULL 14/15**（欠落= `0x000019` VampireRace、空 0）。consumer `0x5C80EE` が `[TESRace+0x1C]`（TESFullName BSString）を `0xFB4` へ SetString（builder `0x5CA010`→`0x5CBC8F call 0x5C7BA0`）。**DESC 15/15**（空 5、本文 10=playable 10）。consumer `0x5C81E5`（'DESC'）。改行 `0x0D0A` 2 件のみ。 |
| v727 | `v727_loadingmenu.md` | LoadingMenu XML=`Data\Menus\loading_menu.xml`（`0x5ADD2D push 0xa69b6c`→`0x590420`）。user3 writer=`0x5ADA89`(`0x58CEB0`) / user2=`0x5AD906`(`0x58CED0`) / **user4 writer なし**。供給=`0x5ADEC0`（`0x57B97F`）→`0x5AD980` が `GetTickCount` 差分 1% 追従（タイマ駆動）。開=`0x40DF10`(`0xB3B72A`、set `0x5D69CA` SleepWaitMenu)→`0x440AF0(1,1,0)`。**回転アイコンなし**（negative）。 |
| v729/v730 | `v729_random_reset.md` | Random/Reset = runtime id **227**（`0x5CA7F5`）/ **228**（`0x5CA839`）、XML は template 101 のみ。発火=**UP（`FUN_004031E0(0,2)`、v701 整合）**。Random: `RaceSexMenu[+0x880]`(age)/`[+0x884]`(complexion)＋trait `0xFB1`、乱数源=CRT `rand()`（`0x47DF80`、raw `rand()/32767*50+15`∈[15,65]）。Reset: actor 既定テンプレ `0x5528F0`→`0x552880` 0.0 上書き（実効 raw 0.0）。**両本体は commit `0x5C28F0` を呼ばない**（negative）。新規 V-729-1（Random=全スライダーは未裏付け、[部分確定]）。 |

## 追記（2026-12-08）— v743（font +0x14 / +0x1a / 0x58BEE0 / 0x57D7A0）

| 番号 | ファイル | 内容 |
|---|---|---|
| v743 | `v743_fontflag_mod1a.md` | `call 0x576a30`=27（全て戻りポインタを読むだけ、`[table+0x14]` を書く site **0 件**）。`0x576A7B`/`0x576A92` は **global ポインタ代入**（`+0x14` ではない）。ctor `0x576420` が `0x576556` で `+0x14=0` 初期化。→ **`+0x14` 非 0 writer なし（実質常に 0）**。trait slot `+0x1a` の読み手=`0x588BAC`（`0x588B80` Has/set 判定 `modified||value!=0`）。`0x58BEE0` 引数=bool（1=適用/0=解除）。`0x57D7A0` 呼び出し元 38（汎用寸法ヘルパ）。 |

- **統合**: `+0x1a` は trait set-flag（`0x588B80` が消費）で **commit `0x5C28F0` と独立** → v731 は独立に閉じる。分岐 B は実質 `ishtml>0` のみで決まる（`+0x14` 常に 0）。
- 未確認: font `+0x14` の非 0 経路、`0x58BEE0` 内部の arg 0/1 動作、`0x57D7A0` の px 単位整合。

## 追記（2026-12-08）— レーン E（v738 depth 適用点）

| 番号 | ファイル | 内容 |
|---|---|---|
| v738 | `v738_depth_apply.md` | `[esi+0x24]`=NiNode（vtable `0xA7E38C`、RTTI `.?AVNiNode@@`）、`vtable+0x84`=`0x70AF00`=**NiNode::AttachChild**（子配列 `+0xac` append、`+0x54/58/5c` 非読）。`+0x54/58/5c`=NiTransform translate **x/y/z**。depth=`+0x58`=`GetFloat(0xFAB)×-0.008`（`0x57E8C3`）。`0x57E8E3 fidiv [0xb06c50]` は `+0x5c`(-y) 由来の縦座標（depth 非介在、`[確定(命令)(negative)]`）、`+1.0` は clamp 上下限。`0xb06c4c/50`=viewport w/h（`0x4983AC/B2`）。`0xFD7` pagenum=`E−0x28`（`0x578C10` argv）で depth 非読。`0xFD4` は `0x576670` 引数→幅比較のみ。描画順=**z バッファ寄与 / ソートキー否定**（AttachChild append）。 |

- **v735 との突き合わせ（要検証）**: v735 は `-0.008` を depth→座標スケール、v738 は `fidiv[0xb06c50]`/`+1.0` を `+0x5c`(-y) 側と結論。`+0x58=depth` は両者一致。差は `0x57E7C0` の `fidiv` 系列の帰属で、L2 前に verifier で詰める候補。
- 未確認: UI カメラ投影 near/far と `ZENABLE`/`ZWRITEENABLE` state、`0x403190` の意味、`+0x58` 二重加算、layout 子の vtable。

## 追記（2026-12-08）— v744（`0x57E7C0` の fidiv 帰属決着）

| 番号 | ファイル | 内容 |
|---|---|---|
| v744 | `v744_e7c0_fidiv.md` | `0x57E7C0` 全域実読。**`0x57E8E3 fidiv [0xb06c50]` の被除数 = `0x57D7F0()`（aspect）の戻り（レジスタ）で depth ではない**。結果は `0x57E940 fstp`→`0x57E95B` で **`+0x5c`（z）**へ。depth は `GetFloat(0xFAB)×-0.008`（`0x57E8BD`/`0x57E8C3`→`0x57E958`）で **`+0x58`（y）に直接**。`+0x54`=入力 x のまま。第 1 の `0x57E853 fidiv [0xb06c4c]` 結果は `[esp+0x30]` 上書きで tile 非出力。 |

- **決着**: **v738 が正しく、v735 の「fidiv は depth をクリップ z へ」は誤り（`[確定(命令)(negative)]` 撤回）**。depth=`+0x58`(y) / 座標=`+0x5c`(z) で別スロット・別系列。canon C 節を新設し E 分を転記（fidiv は v744 で解決）。`0x588B80` を「明示設定 or 非 0」に注記。
- 未確認: 第 1 fidiv(÷W) の生存、aspect 戻りの最終用途、depth(y) が間接的に clip z へ写るか。

## 追記（2026-12-08）— v745（Part B 棚卸し、読取りのみ）

| 番号 | ファイル | 内容 |
|---|---|---|
| v745 | `v745b_partb_scope.md` | port 現行: `text_wrap.{h,cpp}`（空白のみ候補・排他閾値・`~` 無し・行数上限無し・タブ除去）／`MenuTextComponent::render` は **1 行描画で wrap 未実装**（`menu_text_component.h:47`）。canon B 節との差分 D1〜D8（候補に `~` 追加 / `~`→`"-\n"`・候補なし→`-`＋改行 / wraplines(+0x14) 停止＋trim / タブ 75px / 複数行描画 / `wraplines`+`ishtml` 配線 / 幅正規化）。D3（排他閾値）は現行一致。除外=#234⑤（chargen/options/message_box/dialogue）。 |

- **Part B 書換は L2 待ち。本便は棚卸しのみ（`app/` 未編集・非ビルド）。**

## 追記（2026-12-08）— v746（depth/順序・zword 校正・Part B パッチ計画）

| 番号 | ファイル | 内容 |
|---|---|---|
| v746 | `v746a_depth_order.md` | `+0x5c` の供給元 = **対象自身の前回 `+0x5c` − `aspect2/H×[esp+0x14]`**（自己参照派生、`0x57E834`/`0x57E8ED`/`0x57E95B`）。**depth(`+0x58`) は描画順に寄与しない（別軸視差、Δ=−0.008×depth は微小）** `[部分確定]`。第 1 `fidiv`(÷W, `0x57E853`) は `[esp+0x30]`/`[esp+0x20]` 上書きで **dead** `[確定(命令)(negative)]`。`text_wrap` 呼び出し元 = **`subtitle_system.cpp:60` / `ui_message_box.cpp:172`**（+ `ui_book_reader` の同名別関数）。 |
| v746 zword 校正 | `v746c_zword_calib.md` | `Oblivion.exe` を `~/zword/samples/` へコピー（md5 一致、binary_id `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6`）。**C1(`0x588BAC`)/C2(`0x5926E5`) はバイト完全一致**（C2 は旧 capstone が落とした `0x5926EF push ecx` も含む）。**C3(`0x576A30`) の関数境界は不一致**（`partial`、extent=next_indexed_start）。`callers` も `partial`。→ **命令読みは zword 採用可、関数境界・caller 集合は objdump 正**。 |
| v745 追補 | `v745b_partb_scope.md` | Part B **パッチ計画**（D1/D2/D4/D5/D6/D7/D8 の差分案・対象ファイル・前後断片・D6 両案比較）。**未適用（L2 待ち）**。 |

- canon C 節に「depth は描画順に寄与しない」を追記。v679-3 追補（実効幅=wrapwidth）も canon に残置（v736/v737 と整合）。

## 追記（2026-12-08）— v746 xOBSE 参照・Part B 適合テスト・slot 検算スクリプト

| 番号 | ファイル | 内容 |
|---|---|---|
| v746 xOBSE | `v746b_xobse_ref.md` | xOBSE（`~/xobse`、1.2.0416）を参照。**trait 名は自前 `trait_names.tsv` と全一致**（locus/depth/wrapwidth/wraplimit/wraplines/pagenum/ishtml/width/height/pagecount/justify/font…）。`NiObjects.h` **`m_localTranslate // 054`** が v738/v744 の `+0x54/58/5c`=x/y/z を裏取り。`Tile::unk24 // NiNode *` が v738 を裏取り。**訂正: `Value::+0x1A` = `bIsNum`（0=string/1=number）**（v743 の「modified」は誤り、`0x58CA06`=1/`0x58CA88`=0 と整合）。`AttachChild` の名前は xOBSE に無し（裏取り不能）。 |
| v745 追補 | `v745b_partb_scope.md` | Part B **適合テスト期待値表**（E1〜E8）＋ `menu_xml_tests.cpp` 追加テストの**パッチ**（未適用）。 |
| 検算スクリプト | `D:\re\verify_slot.py`（repo 外） | E 相対 slot 検算。`--func/--at/--slot/--raw`。検算: `0x5926e5`=E−132 / `0x592417`=E−140 / `0x5926f6`=E−144 の 3 例 OK、誤値 `--slot -140` は FAIL（反証可能）。**`call` の net は `+retN`**（callee の `ret N` が引数を後始末）。 |

- canon `0x588B80` 注記を「`bIsNum(!=0) または値!=0`」に訂正（`+0x1A`=bIsNum）。以後 slot を主張する裁定は `verify_slot.py` の出力を添える。
- 未確認: `AttachChild` の名前（xOBSE 無し）、zword の `partial` 影響、E7/E8（`MenuTextComponent` 側）テスト。

## 追記（2026-12-08）— v747（`+0x5c` 累積）

| 番号 | ファイル | 内容 |
|---|---|---|
| v747 | `v747_z_cumulative.md` | `[esp+0x14]`=`0x403190(2)`=`[inputMgr+0x1b24]`（入力軸値）。`+0x5c` の read 元 = **tile の NiNode `[[tile+0x1c]+0x24]+0x5c`**（毎回読み直し）。更新 = `z_new = clamp(z_old − (aspect2/H)·input2)`、**クランプ付き・非単調**（入力駆動）。`0x57E7C0` 呼び出し元 3 件（`0x5799AA`/`0x582100`/`0x582360`）。|

- **含意**: 原作の描画は tile 状態（`+0x5c`/`0xFCB`/`0xFCA`）を毎フレーム書き換える → **port の描画は純関数にできない**（v745 に注記追記）。
- v745 適合テストに **E7/E8（`MenuTextComponent`）** と **E9/E10（`subtitle_system`/`ui_message_box` 回帰）** を追加。`text_wrap` 変更は 2 呼び出し元の前後比較必須。
- canon C 節に `+0x5c` 累積（式）・`bIsNum` 訂正・`AttachChild` は xOBSE 無しを反映。
- 未確認: `inputMgr+0x1b20/24/28` の厳密意味、クランプ上下限の由来、`0x57E7C0` が毎フレームか（要れば x32dbg）。

## 追記（2026-12-08）— v748（`0x403190` 索引・入力フィールド）

| 番号 | ファイル | 内容 |
|---|---|---|
| v748 | `v748_input_fields.md` | `0x403190` = **1 始まり getter**（`sub 1`×3、`ret 4`）。`push 2` → **`[ecx+0x1b24]`**（v747 訂正不要、ユーザの 0 始まり仮説は生バイトで否定）。input manager `[+0x1b20..0x1b30]`=current 入力軸（5 dword、poll が `esi=&0x1b20` 経由で更新、init は `0x40433C..`）→ `[+0x1b34..0x1b44]`=previous へフレーム冒頭でスナップショット。クランプ上下限 `[esp+0x8]`=`+0x1b20`（入力）/`[esp+0x18]`=aspect1−const/`[esp+0x20]`=`z_old`＝**動的**。`z_new=clamp(z_old − (aspect2/H)·[+0x1b24])` 変更なし。呼び出し元は render/update パス（毎フレーム相当）。 |

- Part B に **入力依存**（Δz が `+0x1b24`、上下限が動的）を明記。canon C 節の v747 行に「1 始まり getter」を追記。
- 未確認: current 5 成分の名称（マウス X/Y/W 等）、poll のデバイス読み、最上位フレームループ。

## 追記（2026-12-08）— v723（9-slice consumer）

| 番号 | ファイル | 内容 |
|---|---|---|
| v723 | `v723_9slice_consumer.md` | **9-slice は engine ロジックではなく prefab データ**（`generic_background.xml` の 9 個の `<image>` 子要素）。`border`/`thickness`/`slice` trait は **0 件**（trait 表 224 行・`.text` 全体）。`_border_thickness`=44 は prefab カスタム trait。分割規則=角 44×44（crop 64 グリッド C0/64）、辺 W/H×44、center のみ `zoom−1`/`depth2`。clamp 無し（小矩形は重なり）。値は canvas 単位（v596 の仮想 1280×960 + ortho）。crop=`0xFDA`/`0xFD9`（getter `0x588BD0`）、`filewidth/height`=`0xFE7`/`0xFE8` 実行時計算（`FUN_0058E870` `0x58ED64`/`0x58EE0A`）。TileImage vt `0xA69110` slot[2]=`0x591600` render。 |

- port 差分: `kGenericBorder 44` = `_border_thickness` で一致。ただし port は (1) bottom/right に影 span（52/51）を含む（prefab は 44）、(2) 長さ軸 UV 0..1 伸縮（prefab は 1:1 最有力）、(3) center に zoom 無し、(4) 描画順が center 先（prefab は TL,T,TR,LC,C,RC,BL,B,BR）。
- 未確認: crop→UV の 1:1 vs length stretch（`0x58EEEC` matrix 全読で閉じる候補）、`<tile>`(0xFCF) 既定、DDS shadow 幅。
- **canon 追記（port 要件, 2026-12-08 裁定 / 2026-12-09 是正）**: bottom/right span=`52/51`（一律 44 にしない）/ **UV は crop 副矩形の正規化**（`u0=cropx/filewidth`・`du=width/filewidth`。全体 `0..1` ではない。`filewidth`(0xFE7)/`fileheight`(0xFE8) を保持）/ center に `zoom−1`＋`depth2` / center 先描き / clamp 無し / 構造差（原作=XML 9 分割, port=engine）明記。方針=engine 実装を維持し数値と規則を原作へ合わせる。**(訂正)**: 当初の「要件2 = 長さ軸 `0..1` 伸縮」は**裁定文の書き方の誤り**。当初 v723 事実「差2（横伸縮）」が正（撤回を**再撤回**）。**差4（順序）のみ撤回**（center 先描きは port 側が正しい）。→ **#240 close**。

## 追記（2026-12-08）— レーン O（v751, #225）

| 番号 | ファイル | 内容 |
|---|---|---|
| v751 | `v751_pressed_order.md` | chargen タブ行タップの「ページ遷移」と `onTouchDown` の順序。**遷移が先**（pre-#225 の DOWN で `handleClick` が先行し行を `setVisible(false)` に落とす）。→ **`#225`（UP へ寄せる）で解決**（描画順ではない）。切替は `onTouchDown` の外（`RaceSexPanel` 側の兄弟呼び出し）。現行 `6c5bb29f` で DOWN=`onTouchDown` / UP=`handleClick` に分離済み。遮断は `ui_button.cpp:87 !isVisible()`（`137-140` の marker 到達前）。 |

- 陰性対照: `target==-1` 行（Random 227 / Reset 228）は `current_page_` 不変 → `isElementVisible` 真 → marker は出る。既存実測 `docs/evidence/234/17` vs `20`（DOWN 保持）/ `17` vs `21`（UP 遷移）と整合。
- 未確認: FAMILY/CHAIN 全行の id 対応、現行ビルドの実機 marker 再測。`#235` は禁止により未読。

## 追記（2026-12-08）— レーン L（v745 追補, Part B パッチ適用可能化）

| 番号 | ファイル | 内容 |
|---|---|---|
| v745 追補 | `v745b_partb_scope.md`（`:312-`） | Part B **パッチ適用可能化**（約 850 行）。D1/D2/D4/D5/D6/D7/D8 の**完全断片**（変更前後・`...` 不使用）、D8=`normalizeWrapWidth`＋`text_renderer.h` viewport getter、D7=builder(`menu_ui_builder.cpp`)/instantiator、**E1〜E10 期待値表**、`menu_xml_tests.cpp` 追加テスト断片、**適用順**、ロールバック 1 ブロック。**新規発見 D9（`TextMeasurer` 継ぎ目）**: `TextRenderer::getTextWidth` が非 `virtual` のため `FakeMetrics : TextRenderer` が静的束縛で効かず host がリンク不能 → D9 で解決（既存 D 番号不変）。`ui/text_wrap.cpp` を host `SOURCES` に追加。**E2 の `W=35` は誤り → `W=45`** に訂正。状態性: D6 に `parallax_depth_`（`+0x5c` 相当）と入力値（`+0x1b24`）/上下限（`+0x1b20`）をメンバ保持、`updateParallax` がフレーム更新・`render` は読むだけ（純関数で組まない）。 |

- E 対応: D1→E2 / D2→E1・E2・E3 / D3→変更なし（回帰のみ）/ D4→E6 / D5→E5 / D6→E1〜E5＋E7/E8（部分）/ D7→E6・E8 / D8→E7・E8。E9/E10 は「`~` を含まず空白で折れる入力での回帰」に限定。
- 陰性対照: 現行 port は E2/E3/E6 を満たさない（パッチ後に pass）。`/tmp/opencode/wrapsim.py` で E1〜E6 一致。`wrapText("AB",45)=={"AB"}` / `wrapText("A~B",1000)=={"AB"}` を追加陰性対照として固定。
- 未確認: D9 継ぎ目の要裁定、E7 の 0 分岐（canon=viewport aspect vs 既存=無制限）、行頭タブの空行、`~` 分割の行数 +2 と `resize` の 1 行差、D8 の非対称（`0xFCA`/`0xFCB` 未保持）。
- **メイン裁定（D9 の production/test-only）**: `TextMeasurer`（`std::function`）を **production 経路にも通す**（`appendWrappedParagraph`/`wrapText` の引数化、呼び出し元 `subtitle_system.cpp:60`/`ui_message_box.cpp:172` が `renderer->getTextWidth` を包む lambda を渡す）。**D6 にも影響**（`MenuTextComponent` の wrap 経路も `measure` を渡す）。`ui/text_wrap.cpp` の host `SOURCES` 追加は**テスト基盤の変更→単独 commit**。test-only 差し替えは採らない。

## 追記（2026-12-08）— レーン K（v749, 入力成分名/poll/AttachChild）

| 番号 | ファイル | 内容 |
|---|---|---|
| v749 | `v749_input_names.md` | poll `0x4046A0` の `[ecx+0x24]`(GetDeviceState) は 3 件: `0x40470F`(Joystick 0x50→`[ebx+0x30+i*0xa0]`)/`0x404788`(Keyboard 0x100→`[ebx+0x18f4]`)/**`0x40482A`(Mouse 0x14→`[ebx+0x1b20]`)**。→ `[+0x1b20..0x1b30]` を書くのは**マウス 1 呼び出しのみ**。名称=DIMOUSESTATE2 順: `+0x1b20`=マウスX / `+0x1b24`=マウスY / `+0x1b28`=ホイール / `+0x1b2c`・`+0x1b30`=ボタン。**`input2=[+0x1b24]`=マウス Y**（v747/v748 訂正不要）。previous はボタンのエッジ検出（`0x4031E0`: `+0x1b40`(prev) XOR `+0x1b2c`(cur)）にのみ使い、軸成分は読まない。`AttachChild` = xOBSE に **0 件**、`+0x84` スロット名は `AddObject`（`0x70AF00`: `0x70AF59 lea ecx,[ebx+0xac]`＋`0x7074B0` が子 `+0x1c` に親を書く）。ctor `0x404150`: `GUID_SysKeyboard`/`GUID_SysMouse`/`IID_IDirectInput8A`/c_dfDIMouse2(`0x14`)/c_dfDIKeyboard(`0x100`)/c_dfDIJoystick(`0x50`)（`.rdata` 実読）。 |

- 未確認: c_dfDIMouse2 `dwFlags=0x2`(RELAXIS) の実行観測、`0x4031E0` arg1 の特殊値 8/9、A/B バッファの消費者、`0x57E7C0` 最上位ループ。

## 追記（2026-12-08）— lane P（v753, #20 `0xB39440` の比較相手）

| 番号 | ファイル | 内容 |
|---|---|---|
| v753 | `v753_b39440_cmp.md` | `0xB39440` の LE 絶対 `40 94 B3 00` は **4 件のみ**（objdump grep 一致）。**4 件は同一相手ではない**: `0x5CBC60 mov ecx,[0xB39440]`→`call 0x58CED0`（UI 要素 `0xFDE` へ文字列設定）/ `0x5CCAE2 mov edi,[0xB39440]`→`call 0x98539F`=`strcmp(GetString([esi+0x30],0xFDE), 値)` / `0x9F7B3A mov ecx,0xB39440`→`call 0x419A70` this（arg1=`"sEnterName"`/arg2=`"Enter character name."`）/ `0xA22FA0 mov ecx,0xB39440`→`jmp 0x4055E0` this（破棄）。値は空文字ではない（`0x9F7B3F`→`0x419A70` が `"Enter character name."`=`0xA63B00` を書く）。**空文字代用は canon ではない**。領域=8B ストライド `0xB393E0…`（`sEnterName` 等）、書き手=`0x419A70`。 |

- **`#20` への含意**: 比較相手は実行時 UI 要素 `0xFDE` の文字列で、`0xB39440` 側の canon 値は `"Enter character name."`（`0xA63B00`）。port の空文字代用は canon に置換える余地。
- 陰性対照: 4 参照は値読み 2 / アドレス読み 2 に分裂 → 単一の比較相手は無い。値読み 2 件のみが同一対象（UI 要素 `0xFDE`）。
- 未確認: `0x588C10` 木の母体クラス名、`0xB39440` が名前マップ `0xB35574` 経由で実行時書換されるか、`0x419A70`/`0x4055E0`/`0x981FB4` の関数名。

## 追記（2026-12-08）— item4（v752, #16 class 比較の実体）

| 番号 | ファイル | 内容 |
|---|---|---|
| v752 | `v752_class_cmp.md` | 5 site（`0x51C097`/`0x522321`/`0x5C297F`/`0x66275D`/`0x663CB4`）の比較相手は**全件同一の `[[npcBase+0x104]+0xC]`**（TESNPC::npcClass `+0x104` の formID `+0xC`。xOBSE 照合）。差は npcBase 取得法（`0x5E3320`=`[this->vfunc_0x170()+0x104]` / `[edi+0x104]` 直読み / helper 引数）と INI 値の左右辺のみ。`0xB37D00` の**唯一の値書込=static init `0x419AA3`**（値 `0x230E6`、`0x419A70` 呼出、name `0xA5B4A8`=`"iClassCharactgenClass"`）。**commit 直前（`0x5C2986` 周辺）の書込=0**。絶対ストア（`89 05`/`a3`）=0。 |

- **`#16` への含意**: commit ガードは「NPC の class formID `[[npcBase+0x104]+0xC]`」対「INI `iClassCharactgenClass`」。actor class 経路=`[[npcBase+0x104]+0xC]`。
- 陰性対照: 5 site の相手は同一 1 種（ばらばらでない）。commit が設定値を書き戻す経路は無い（`[確定(命令)(negative)]`）。
- 未確認: `0x522303 cmp [edi+0xc],0x7` の意味、`0x5E3320` の `vfunc_0x170` 名、`0x419A70` の他呼び元。

## 追記（2026-12-08）— item6（v754, 派生値再計算の発火）

| 番号 | ファイル | 内容 |
|---|---|---|
| v754 | `v754_derived_recalc.md` | HP 計算 = `FUN_00548020`（`FILD [esp+8]; FMUL [0xB37720]=2.0`）。再計算本体 = `FUN_005222D0`（呼び元 **8 件**）。**発火 = 確定時（commit / Yes cb）**、slider handler `0x5C3BE0` と click handler `0x5CC200` は 8 件に**不在**。別枠: **load**=`0x447300` sweep（param0, derived 書込）/ **commit**=`FUN_005C28F0`・`0x596A00`（ClassMenu cb, param1）/ **levelup**=`FUN_0066C200`→`FUN_00519C50`（`FUN_005222D0` 非経由）。属性 8＋skill 21 は常時、derived 3 値は `param_2==0` のみ（`0x522684 cmp [esp+0x30],0`）。**ATTR デルタ→再計算は跨ぎ**（再計算は属性 byte を読むだけ）。 |

- 陰性対照: 8 件網羅（`0x5222D0` のデータ間接呼び=0）、`param_2` 差分実在、slider 経路なし。
- 未確認: `0x523F40` 正式名、RACE ATTR デルタ**適用** site、`FUN_0066C200`/`FUN_00519C10` identity、`[player+0x84]` の種別、Ghidra と objdump の境界差 4 箇所（`0x50AAA0`/`0x50C6E0`/`0x523F40`/`0x596A00`、objdump を正とした）。

## 追記（2026-12-08）— lane N（v750, #236 legacy bhk）

| 番号 | ファイル | 内容 |
|---|---|---|
| v750 | `v750_bhk_legacy.md` | `handscythe01`/`oar01` の NIF ヘッダ = **`10.0.1.0`**（`0x0A000100`、BSVER 0）。`nif.xml`（`niftools/nifxml` @`970a6238`）の `bhkRigidBody` は `Rigid Body Info` を vercond **3 分岐**（`550_660`/`2010`/`2014`）。**判別子 = NIF ヘッダバージョン**。境界: BSVER **≤34/≥83/=130**、CInfo `196↔168` は NIF 版 **10.1.0.0**、`Unknown Int` は **10.0.1.2**。該当定義 = `bhkRigidBodyCInfo550_660` の **168B 変種**、Shape 参照 = block **+0**（実測 26 = `bhkListShape`）。パーサ失敗 = **196B 固定読みで 168B の 28B 超読み** → body 未完 → shape 未解決。 |

- 陰性対照: CInfo を 196B 固定にすると block27 = 240B・`trailer at 2090` 非着地（168B を裏取り）。20.0.0.4 は解決（一律故障でない）。
- 未確認: 168B CInfo 末尾 16B の内訳（`70 3f` が範囲外）、`2010`/`2014` の 212B は算出のみ未バイト検証、10.0.1.0 の剛体付き検体は 41 件中 3 件のみ walk 成功。

## 追記（2026-12-08）— q v757（`0xFCA`/`0xFCB` の後読み消費者）

| 番号 | ファイル | 内容 |
|---|---|---|
| v757 | `v757_fc_fca_readback.md` | `push 0xFCA`=73 / `push 0xFCB`=57 件（全文）。call 先分類: GetFloat `0x588BD0`=83 / SetFloat `0x58CEB0`=41 / trait 名登録 `0x58A0A0`=2 / `0x57D300`(SetFloat write)=4。**読み手=83 site / 37 関数**（`0xFCA` 49＋`0xFCB` 34）。用途 3 系: スクロール範囲（`fca` を分母に `fdivr`・[0,1] clamp→`0xFB3`/`0xFB7`）**10** / 兄弟・親サイズ伝播・マージン控除 **20**（`0x597D00`/`0x5A9C40`/`0x5B1660` は v721 の justify==2 consumer）/ 自矩形・scale **6**（`0x591DC0`=RECT / `0x592A70`=WINDOW render）/ measure 積算 `0x58E870` 1。writer=`FUN_00592390`（TileText render）末尾 `0x59293D`/`0x592951`、**自己読み 0**。`[確定(命令)(negative)]` |

- port 要件: `0xFCA`/`0xFCB` は **per-element 公開 trait として状態保持必須**（write 側も TEXT 以外に 42 site）。writer は計測結果を自身へ書き戻すのみで同一呼び出し内に自己消費なし、layout/scroll 消費者が後段で読む構造。
- 未確認: 同一フレーム/次フレーム（vtable dispatch で走査順が静的解析に出ず**断定不可**。推定: container/scroll=次フレーム / 後続兄弟=同一フレーム）、site ごとの読取元が TileText か、`0x5B0E70`/`0x5BACB0` の用途。

## 追記（2026-12-08）— q v755（9-slice crop/UV 確定）

| 番号 | ファイル | 内容 |
|---|---|---|
| v755 | `v755_9slice_uv.md` | 9-slice の crop→dest は **1:1 px**（matrix 段 `0x58EEEC`〜`0x58EF7D` に `fdiv`/`fmul` **0 件**、格納 12 float は `0`/`±w`(`0xFCB`)/`−h`(`0xFCA`) のみで `cropx` を含まない）。**UV 正規化は有り**（`0x58F191`〜`0x58F1D6`: `u0=cropx/filewidth`, `v0=cropy/fileheight`, `du=width/filewidth`, `dv=height/fileheight` → 4 texcoord を `[[ebp+0xb4]+0x28]` へ）。`filewidth=texW×(zoom/100)÷[esi+0x40]`（既定 `zoom=100`(0xFD2)/`[esi+0x40]=1.0` → `filewidth=texW`）。**実測**: crop grid **64** / bevel **45** / bottom span **52** / right span **51**（PNG alpha 実測。`edge_corners`=128²・`edge_horizontal`=1024×128・`edge_vertical`=128×1024・`center_background`=1024²）。 |

- **(解決 / 2026-12-09)**: 当初 v723 addendum の port 要件2「長さ軸 UV `0..1` 伸縮」は**裁定文の書き方の誤り**（依頼者の誤り）。正典は **UV = crop 副矩形の正規化**（`0x58F1AC`: `u0=cropx/filewidth`, `du=width/filewidth`; `width=800`/`filewidth=1024`→`0.781`）。争点は「UV 範囲が **crop か全体か**」。**決定: port を crop 副矩形 UV に直す＋`filewidth`/`fileheight` を保持**（tsumugi #240 close。実装は Part B）。
- 陰性対照: region B（`0x58EEEC`、43 命令）に除算・乗算 0 件。角で `0..1` を仮定すると TL(cropx=0)/TR(cropx=64) が同一 UV になり破綻。cropx は UV 段にのみ出現（matrix に cropx なし）。
- 未確認: **UV 分母のスケール**（`[esi+0x40]` を `1.0` 以外に上書きする経路＝scale 系 trait。`filewidth=texW×(zoom/100)÷[esi+0x40]` の分母項）、`[esp+NN]` 完全スロット対応（objdump 手読み）、最終 raster `0x72A0F0`（UV×行列合成）未読。

## 追記（2026-12-08）— q v756（`0xFD7` pagenum consumer）

| 番号 | ファイル | 内容 |
|---|---|---|
| v756 | `v756_pagenum.md` | `0xFD7` の即値 site は **3 件のみ**: 登録 `0x58ABD7`（`push 0xA6A434`→`0x58A0A0`）/ getter `0x592482`（`0x588BD0`→`0x9828C0`, `FUN_00592390` TileText render 内, 値 `E−0x88`）/ その他 `0x58B34B`（`FUN_0058B2F0` の `0xFD3`〜`0xFD8` 一括分岐→`or [edi+0x2c],2`）。**ページ送り比較ロジック = 0**（`[確定(命令)(negative)]`）。値は layout node（vtable `0xA68A70`）`+0x18` に入り、唯一の読み `0x578B7A mov ecx,[ebp+0x18]` で**デクリメント付きスキップカウンタ**（next リンクを pagenum 回たどる索引）。分岐 A では pagenum 破棄（`E−0x88` 上書き）、分岐 B で `E−0x28` 退避→layout 段（`0x578960`）。`0xFEF`(pagecount) は render 尾 `0x5928FE push 0xFEF`→`0x59290D SetFloat` の**出力**。両者比較命令なし。 |

- 陰性対照: render の push 列（`0xFD4`/`0xFD5`/`0xFD6`/`0xFD1`/`0xFD7`/`0xFD8`）は各 1・混在なし。`xrefs`(32-bit incomplete) は根拠にしていない。
- 未確認: node+0x18 スキップの到達性 `[部分確定]`（gate 充填経路未追跡）、vtable `0xA68A70` クラス名、pagecount(0xFEF) の出所（v758 領域）。

## 追記（2026-12-08）— q v758（`0xFEF` pagecount producer/consumer）

| 番号 | ファイル | 内容 |
|---|---|---|
| v758 | `v758_pagecount.md` | `push 0xFEF` は**全域 2 件のみ**: 登録 `0x58ABC6`（`push 0xA6A43C`→`0x58A0A0`）と**唯一の SetFloat** `0x5928FE`（`FUN_00592390` TileText render 尾; `0x5928E5 fild [esp+0x98]`）。固定 offset 直書き 0。**reader = 0**（`0x588BD0`/`0x588C10`/`0x588B80` 前置 0 件, negative）。書込値の経路: `[esp+0x98]`＝`P+0x2C`（`P`=`0x59285C lea [esp+0x70]`）、`0x578960` が **`P+0x2C := P+0x0C`** と転記（`P+0x0C`=正規化ブロック `0x592553..` の out1）。実行条件= `ishtml!=0 || fontflag!=0` の `0x592784` 側のみ。**行数/`0xFD6`/`0xFCA`/`0xFCB`/子要素数のいずれでもない**（転記のみ）。`[部分確定]` |

- 対比: pagenum(`0xFD7`)=render の**入力**、pagecount(`0xFEF`)=render の**出力**（プロトコル上は対、consumer 0）。
- 陰性対照: 外部 producer 否定（値書込=render 内 1 件の自己設定）。自己 read-back 否定（`0xFEF` 再 GetFloat site 0）。wraplines 計数仮説否定（`0xFD6`→`P+0x20`、`0xFEF`→`P+0x2C`）。
- 未確認: `P+0x0C`（out1）の数値的意味、id を計算で作って `0xFEF` を読み書きする経路、`0x578C10` の他 caller での `P+0x2C` 用途。

## 追記（2026-12-08）— q v762（クランプ上下限の由来、**v748 §3 訂正**）

| 番号 | ファイル | 内容 |
|---|---|---|
| v762 | `v762_clamp_bounds.md` | `0x57E330()`=`virtW/2`（`0x57E370 fmul 0xA2FAA0=0.5`）。`0xA3D0C0`=**2.0**(double)。`0x57E7C0` は **x と z の 2 クランプ**を持ち、**z クランプ**（`+0x5c`）= `max(min(z_new, +virtH/2+1.0), −virtH/2+1.0)`。3 スロット割当: `[esp+0x8]`=**上限**（`0x57E3F0()+1.0`）/ `[esp+0x20]`=**自己値** `z_new` / `[esp+0x18]`=**中間値** `min(自己値,上限)`。下限は inline（`0x57E390()+1.0`）。 |

- **[確定(命令)(negative)] v748 §3 訂正**: `[esp+0x8]`/`[esp+0x18]` は**ブロック1 = x クランプ**の値（z ではない）。x クランプ=`max(min(x_new, virtW/2−2.0), −virtW/2−2.0)`。マウス X/Y は **Δドライバであり限界値ではない**。4:3(1280×960) で x上限638/下限−642、z上限481/下限−479。v748 §3 は旧記述を残し negative 注記を追加。
- 陰性対照: min 段の自己値は保持側 (st1) で誤認なし。max 段の下限は inline（3 スロット外）。
- 未確認: `+0x58`(y) に書く値、縦方向格納先が `+0x5c`(z) である座標規約、offset（x:−2.0, z:+1.0）の由来、`0x57E7C0` 最上位フレームループ。

## 追記（2026-12-09）— q v763（`0x57E7C0` と render の前後、`+0x54` の最終 writer）

| 番号 | ファイル | 内容 |
|---|---|---|
| v763 | `v763_update_order.md` | `call 0x57E7C0` は 3 件のみ（直接呼び）。`FUN_579CF0` の do-while 内で **`0x579EC4 call 0x5821F0`（更新→`0x582360 call 0x57E7C0`）が `0x579F39 call 0x57F170`（render）より前**。render 経路: `0x57F170`→`0x58FBA0`(R)→`0x58FC3E call 0x58E870`→`0x58E93C call [edx+8]`(tile vt slot2=`0x592390`)→`0x592755`。`+0x54` 書込み 2 site: **入力 x=`0x57E956 mov [eax],ecx`** / **layout=`0x592755 mov [edi+0x54],ecx`**（`fld [esp+0x64]`）。**render が `+0x54` の最後の writer → layout 勝ち**（parallax は layout に上書き）。 **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: 「同一欄・layout 勝ち」は**誤り**（v768 訂正）。`+0x54` は**別オブジェクト**（parallax=`[[menu+0x1c]+0x24]`=NiNode C の `+0x54` / render=`edi`=layout 子（vt `0xA3FC04`）の `+0x54`）で、store は**条件付き**（`[esp+0x17]==0 && [[0x576a30()]+0x14]==0`）。→ D6 は `parallax_x_` を残す。 |

- port 更新順: 入力 x 適用（`0x57E7C0`）→ **その後に** layout 由来 x 適用。**render を最後の writer にする**。
- 陰性対照: `0x579EC4` が `0x579F39` より前に出現・間にループバック無し。`call 0x592390` は `.text` **0 件**（vtable 経由のみ、唯一の caller は `0x58E870`）。
- 未確認: `0x5821F0` の `0x57E7C0` 呼び出しは状態 2/5 枝・render は非依存 → 同一フレームで両者が走る状態遷移の具体値。`0x592755` の供給 `[esp+0x64]` が trait `0xFAD` か。`[menu+0x1c]`(更新対象) と `[menu+0x68]`(render root) が同一 tile か。

## 追記（2026-12-09）— v766（task-id 手作業リスト・読むだけ）

| 番号 | ファイル | 内容 |
|---|---|---|
| v766 | `v766_taskid_manual.md` | `#NNN`→`t#N` の**手作業対象 3 件**: (a) `STATE.md:258` = `#192`/`#193`→`t#78` 衝突（同一 commit `cc556a80`、重複。どちらを残すか人間判断）/ (b) `skills/loop-triage/SKILL.md:43` = 例示 `PR #1234`（置換しない）/ (c) `tmp/re/v243/v245/v249` = Havok `BUILD#20090216`/`#20070919`（8 桁日付、置換しない）。許可パスに `#2007`/`#2009` の真のチケット出現なし。**書換 3 分割**（app+rust+tools → docs → tmp/re・各段 precheck→diff→commit）。**#238/#239 事後確認**: note 0・リンク 0、誤作成仮説=`docs/task_id_map.md` 追加時の docs 取り込み。 |

- D10/E11 を `v745` に追加（E11 メイン設計）。`#241`=D10 追跡、`#242`=書換の入れ物。

## 追記（2026-12-09）— v764（`t#235` 修正パッチ）

| 番号 | ファイル | 内容 |
|---|---|---|
| v764 | `v764_t235_patch.md` | `t#235` の修正パッチ（基準 commit `806ef22e`、`renderer.cpp` のみ **59 行・3 ハンク**、`git apply --check`=**OK**）。title 枝（`:8424-8430 return`）が chargen ゲート（`:8434 legacy` / `:8440 panel`）へ届かない問題に、**DOWN で owner をラッチ**（`enum class TitleChargenOwner{None,Title,ChargenPanel}`）＋パネル実矩形判定（定数焼きなし）を追加。title 枝内で owner ラッチ後、パネル所有なら既存 `:8440` ゲートへ**フォールスルー**（複製なし）、矩形外は `titleScreen->onTouchEvent`。UP/CANCEL で解除。受入 3 点を差分コメントに明記。 |

- 矩形導出: `hitTestScreen`（`race_sex_panel.cpp:627-632`）と同一変換（`panelOriginX()`/`layoutScale()`/`WINDOW_WIDTH`/`NAME_Y`/`DONE_Y+DONE_HEIGHT`）。検算 1280×960→x`[100,600)` y`[130,830)`、1920×1200→x`[125,750)` y`[162.5,1037.5)`。repro 実測面板 `x=127..748` と整合。
- 陰性対照: panel 外 `(1750,200)`=inside False → title 維持。既定ラッチ None → 旧挙動（回帰なし）。
- 未確認: ビルド/実機未実行（L1。修正後 marker の実行観測なし）、`#160` 合成時の優先、マルチタッチ owner（単一・pointerId 非保持）、name/Done を矩形端に使う境界の妥当性。

## 追記（2026-12-09）— v745 D10（9-slice crop 副矩形 UV パッチ設計, lane R）

| 番号 | ファイル | 内容 |
|---|---|---|
| v745 D10 | `v745a_d10_9slice_uv.md` | Part B **D10** の設計（基準 commit `806ef22e`、`app/` 未編集）。修正対象 = **4 辺（top/bottom/left/right）の長さ軸 UV のみ**（現行 `uMax/vMax=1.0`。4 隅は既に crop、center は `0..1` が正しい）。UV を `crop 副矩形 / filewidth`（`u0=cropx/filewidth`, `du=width/filewidth`, `0x58f1ac`）へ。`filewidth`/`fileheight` は**原作実行時計算**（`texW×(zoom/100)÷[esi+0x40]`、既定 `filewidth=texW`; `0x58f092/0x58f0bb`）。**特殊分岐**: `tile(0xFCF)==-1.0` または `zoom<0` で `filewidth=width` になり UV が結果的に `0..1`（prefab は未設定→既定は crop）。crop 表 = 44 グリッド・64 間隔・bevel 45・span bottom 52 / right 51 / 他 44。**D10 は独立・先頭**。E11a/E11b の反例つき。**更新（2026-12-09）**: §3' に **9 枚の実値表**（`depth`=Center `2`/他 `0`、`zoom`=Center `−1`/他 `100`、crop、span 44/bottom 52/right 51、bevel 45）。**`zoom=-1` = center 分岐（`0x58EFDF`/`0x58F006` で `filewidth:=width` → `0..1`）の条件そのもの**（XML 実値とコード分岐が一致）。**depth→y と z は per-image**（Center のみ `-0.016` canvas。v788）。**E11c（Center=`0..1`＋`-0.016`、辺と別期待値）** を追加。 |

- port の `filewidth`/`fileheight` の実体 = 各**分割テクスチャ**の寸法（edge は 1024×64、隅は 64×64）。`[部分確定]`。
- 受入: 保持設計 / crop 表 / 差分 / 反例 2 件（詳細はファイル）。

## 追記（2026-12-09）— v765（bhk CInfo 末尾 16B・2010/2014, lane T）

| 番号 | ファイル | 内容 |
|---|---|---|
| v765 | `v765_bhk_cinfo_tail.md` | `nif.xml:2837-2841` の `bhkRigidBodyCInfo550_660` 末尾 16B = `Motion System`(1) + `Deactivator Type`(1) + `Solver Deactivation`(1) + `Quality Type`(1) + `Unused 05`(12)（CInfo 相対 **`+152..+167`**）。enum 値域 Motion 0..9 / Deactivator 0..2 / Solver 0..5 / Quality 0..9。**実測**: `handscythe01`/`oar01` 末尾 `04 02 70 3f …` → Motion=04 BOX / Deact=02 SPATIAL / **Solver=`0x70`(112)・Quality=`0x3f`(63) は値域外**（v750 の `70 3f` = CInfo+154/+155）。`floorplane01`=07 FIXED/01 NEVER、`ungrdltraphingedoor`=06 KEYFRAMED/02 SPATIAL、`scythe01`(196 変種)=02 LOW/04 MOVING（全妥当）。**`2010`/`2014`(212B) の検体=0 件**（コーパス最大 BSVER=11）。分岐仕様: ① NIF<10.1.0.0(BSVER≤34)→`550_660` **168B** / ② NIF≥10.1.0.0→**196B** / ③ BSVER≥83→`2010` **212B**, BSVER=130→`2014`。移植パーサは①②のみ（`walk.rs:1927`）、③未実装。 |

- 陰性対照: 5 検体 trailer 厳密着地。`scythe01`(196) は nif.xml 通り全妥当（裏取り）。`handscythe01`/`oar01` の +154/+155 は値域外＝逸脱。
- 未確認: +154..+167 が意味値か未初期化残留か（当該 168 剛体 4 件のみ）、168 変種 bytes[2..15] の正確な境界、`2010`/`2014` のバイト検証（検体 0）。

## 追記（2026-12-09）— v767（`#234⑤` canvasScale 実装パッチ）

| 番号 | ファイル | 内容 |
|---|---|---|
| v767 | `v767_canvas_scale_impl.md` | `#234⑤` パッチ（基準 `d46d297f`、`app/` 未編集）。`canvasScale` は**未実装**（`docs/todo.md:95` のみ）。実装位置=共通ヘッダ `ui_draw_helper.h`（宣言）＋`ui_draw_helper.cpp`（定義）。`static float canvasScale(int screenW, int screenH)` = `min(W/1280, H/960)`、cap **4.0**（`kMaxCanvasScale`）、非正値→`1.0f`、`#include <algorithm>` 追加。壊上 `min(W/1280,H/960)` の実体は **6 行・3 ファイル**（`loading_screen.cpp` の 4 行=`:119/170/188/222` が「4 箇所」に一致。軸別 2=`ui_container_menu.cpp:278-279`/`ui_sleep_wait_menu.cpp:293/297`）。**机上検算**: 1920×1200→`1.5/1.25→1.25` 一致、1280×960→`1.0` 一致。順序 **`#234⑤`→J（置換）**。 |

- 陰性対照: 1280×960 で `44*s=44`（不変）、1920×1200 で `55`（`1.5` を捨てる＝min の向き正）。7680×4320→cap 4.0。0/負→1.0。
- 未確認: `cap 4.0` の根拠（`app/`・`docs/`・`tmp/re/` 0 件、task 指示の sanity 上限）、「`s` 乗算を内包」の語の一意化（本稿は戻り値=乗数、`44*s` は参考へ分離）、軸別 2 サイトを min へ潰すかは人間裁定（#232 と同一）。
- **追補（lane U, 2026-12-09）— `s`＝`canvasScale` 一本化**: canonical `s`=`RaceSexPanel::layoutScale()`（`race_sex_panel.cpp:598-604`）の return を **`UIDrawHelper::canvasScale(screenWidth, screenHeight)`** へ置換（`#234⑤` の本体）。drop-in= `ui_inventory_panel.cpp:366-380` / `loading_screen.cpp:117-119/168-170/186-188/220-222`。**cap 4.0 は外す推奨**（現行 `s` に上限なし。cap は `W>5120 && H>3840` のみ作用＝実機非到達の死定数。`5120×3840`=4.0 不変、`5760×4320` で `4.5→4.0`）。**J 本体=2 ファイル 5 行**（`loading_screen.cpp:119/170/188/222`＋`ui_inventory_panel.cpp:374`。`race_sex_panel.cpp:602` は `s` 定義そのもの）。**`ui_container_menu`/`ui_sleep_wait_menu` は軸別（`min` 0 件）→ J から落下**。`ui_container_menu.cpp:750-754` の `1280*sx` は **device 維持**（`sx` を落とさない。全 15 呼び出し元の契約を変えない）。**同一性検算**: 1920×1200(1.25)/1480×1200(1.15625)/1280×960(1.0)/960×421(0.43854) で `s`==`canvasScale`（`eq=True`）。
- **cap 4.0 = 外す（最終裁定, 2026-12-09）**: `s` に上限なし・実機非到達（dead constant）。`#234⑤` の実装は **`s`→`canvasScale`（cap 無し）**。将来必要なら `s` の定義点に置く。 |

## 追記（2026-12-09）— v768（v763 追補: `0x592755` の条件性・base 同一性）

| 番号 | ファイル | 内容 |
|---|---|---|
| v768 | `v768_lastwriter_cond.md` | `0x592755 mov [edi+0x54],ecx` は**条件付き**（`0x5926A4/A6B6` の 2 つの `jne 0x592784`: `[esp+0x17]==0 && [[0x576a30()]+0x14]==0` のときのみ Path A で実行。Path B に `+0x54` store 0）。**base は別オブジェクト**: parallax=`[[menu+0x1c]+0x24]`=NiNode C（vt `0xA7E38C`、render が `[esi+0x24]` に格納する C）の `+0x54`、render=`edi`=layout 子（vt `0xA3FC04`、`0x576670`→`0x574200` 戻り、malloc 0xD0）の `+0x54`。`edi` は C の子（`call [vt+0x84]`=AttachChild）→ 同一 struct.field ではない。→ **D6 は `parallax_x_` を残す**（別スロット＋条件付きで両方生きる）。**v763 の「同一欄・layout 勝ち」は誤り**（v768 訂正）。 |

- 陰性対照: 無条件なら `0x592755` を飛ばす分岐なし。しかし flag 成立側は Path B→`0x592933` 合流で `0x592755` を通らない。Path B 区間に `+0x54` store 0。
- 未確認: 位相をまたぐ同一 tile インスタンス（state 1 枝 vs 2/5 枝、`[menu+0x1c]` が `[menu+0x68]` 根に含まれるか）は `[部分確定]`。Path A/B の意味・flag trait `0xFD8`/`[0x576a30()+0x14]` 名称未確定。

## 追記（2026-12-09）— v773（ESM GMST 実値）

| 番号 | ファイル | 内容 |
|---|---|---|
| v773 | `v773_esm_gmst.md` | `Oblivion.esm`（277,504,985 B, md5 `1d276c84cbefb66cb420150801f49f3d`, read-only）から **GMST 382 件**（f=243/i=31/s=108）。レコード/GRUP ヘッダ **20 B**、TES4 `dataSize`=744、TES4 直後の `GRUP`=**764**、GMST=`EDID`+`DATA`、型=editorID 接頭辞。優先実値: `fPCBaseMagickaMult`=**1.0** / `fNPCBaseMagickaMult`=1.5 / `fSkillUseFactor`=**0.35** / `fSkillUseExp`=**1.5**。HP 関連: `fNPCAttributeHealthMult`=0.5 / `iNPCBasePerLevelHealthMult`=4 / `fLowLevelNPCBaseHealthMult`=0.4 / `iLowLevelNPCMaxLevel`=4 / `fStatsHealthStartMult`=1.0。**`fPCBaseHealthMult`/`fNPCHealth*` は ESM 不在**。EXE 登録既定層との突合=一致 2/不一致 7/未登録 6（ESM を正。例 `fSkillUseFactor` 0.35 vs 1.0）。**`fNewFormulaFatigueMult` は ESM にも EXE にも無い（Oblivion 非存在）**。 |

- **`#244` への含意**: UESP 由来の `NewFormulaFatigueMult` は **Oblivion に存在しない**（ESM/EXE 0 件）。→ `0x548030` の分岐が NewFormula でない可能性が高い（v774 の GMST キャッシュ判定で確定）。
- 陰性対照: 16 B ヘッダで先頭即エラー / 20 B で 0 errors（全 1,167,016 records）。不在主張の生バイト走査（`fPCBaseHealthMult`/`fNewFormulaFatigueMult`/`fSkillUseMinorMult`/`MajorMult`/`SpecMult`/`fNPCHealthMult`=0 件）。独立測定 `tmp/re/s50_gmst_esm2.txt` と **378/378 一致**。
- 未確認: CS 既定そのもの未取得（v772 不在）、HP の `+40` に相当する単独 GMST なし、ESM 未登録キーの実行挙動。

## 追記（2026-12-09）— v771（bhk 全表）

| 番号 | ファイル | 内容 |
|---|---|---|
| v771 | `v771_bhk_table.md` | `nif.xml` @`970a6238`（md5 `47a04c96…`）の `bhk`/`hk` 全定義 **105 件**（niobject 64/struct 29/enum 10/bitfield 1/bitflags 1）。版域: BSVER **34** で CInfo `550_660→2010`、**83** で 2010、**130** で 2014。NIF **10.1.0.0** で 550_660 が **168→196 B**、**10.0.1.2** で `Unknown Int`/`HavokMaterial` 除去。CInfo サイズ `550_660`=168/196・`2010`/`2014`=212。剛体ブロック **212 B**(10.0.1.0)／**236 B**(20.0.0.4)＝v750/v765 と一致。コーパス 8032 NIF 中 8026 解析、bhk 出現 **25 型**。**Bethesda ストリームは `Num Blocks` と `Num Block Types` の間に `BSStreamHeader`（`#BSSTREAMHEADER#`）**が入る（無視すると 10.0.1.0 の **41 件のみ**解析、正常 8026）。**`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: `#BSSTREAMHEADER#` は **nif.xml の condexpr トークン（ファイルにバイト無し）**。「挿入を無視すると 41 件」は**誤り**（正: condexpr 分岐で通過数が決まる。`skip_bs=False`→41 は独立再現。v771 doc `:49/:345`・v776）。 |

- 陰性対照: CInfo フィールド算術が v750/v765 のバイト着地（`trailer remain 8`）を再現。`BSStreamHeader` 無視で 41 vs 正常 8026。
- **更新（2026-12-09）**: 版別 bhk 内訳（§4.3）を追加。**10.1.0.x（10.1.0.101/106、計 90）は bhk 0 件** → box 等の 4 B 差（per-block prefix 由来）はコーパスで**顕在化しない**（10.0.1.0=36/36、10.2.0.0・20.0.0.4=32/32 一致）。`hkSubPartData` 16 B 変種も packed 形状 0 件で実害なし。→ 当該 `[未確定]` を「検体不存在のため対象外」に確定置換。
- 未確認: `bhkPackedNiTriStrips*` コーパス 0 件の理由（20.0.0.5 も bhk 0）、2010/2014 の 212 B（BSVER≥83 検体 0）、`#BETHESDA#` が 10.0.1.0 を含まない件のゲーム側扱い。

## 追記（2026-12-09）— v774（派生値関数の一族・#244 実体確定）

| 番号 | ファイル | 内容 |
|---|---|---|
| v774 | `v774_derived_family.md` | `0x548030` が読む 5 スロットは **GMST キャッシュ**（登録 `0x41BAE0` が editorID で書く。`0x41BB10 fstp [esi]`）: `0xB37670`=`fSkillUseSpecMult`(0.75) / `0xB37678`=`fSkillUseMajorMult`(0.75) / `0xB37680`=`fSkillUseMinorMult`(1.25) / `0xB37D90`=`fSkillUseExp`(1.0) / `0xB37D98`=`fSkillUseFactor`(1.0)。関数表 `0x548020`〜: `0x548020`=HP / `0x548030`=**skill use** / `0x5480A0`=level-up 倍率 index / `0x548130`=barter haggle / `0x5481C0`=barter 買値。`0x548030` の実引数（caller `0x663CF5`）= `0x5F1910(actor,skill)`（計算値）/ `[class+0x40]==[form+0x34]`(sete) / `0x51C090(class,skill)`（major 述語）＝**GMST 由来でも定数でもない**。`0x985B70`=**pow**（`0x985C1A fyl2x`）。格納先=`0x663D1D fstp [edi+eax*4+0x7A4]`＝**actor の skill 別 float 配列**。 |

- **`#244` = 否定（close）**: `0x548030` は `fSkillUseSpec/Major/MinorMult` を選ぶ **SkillUse 式**（UESP Increasing Skills 側）で **NewFormula ではない**（`NewFormula` は 2006 非在＝v772/v773 と整合）。→「別用途（SkillUse）の分岐」として閉じる。
- **canon（SkillUse 式, 2026-12-09）**: `SkillUseExp = ( 0x5F1910(actor,skill) × fSkillUseFactor ) ^ fSkillUseExp × fSkillUse{Spec|Major|Minor}Mult`。bool 選択: `[esp+8]`=`fSkillUseSpecMult`(0.75) or 1.0、`[esp+0xc]`=`fSkillUseMinorMult`(1.25) or `fSkillUseMajorMult`(0.75)。`0x985B70`=pow（`0x985C1A fyl2x`）。実引数は `0x663CF5` から（`0x5F1910`/`sete`/`0x51C090`）。
- 陰性対照: 同じ即値 grep が `0xB35464` で直接 store を検出（`0x548113 mov ds:0xB35464,ecx`）、未使用パディング `0xB37554` は 0 件。
- 未確認: 間接形 store は即値 grep で捕捉不能、caller `0x663C50` 正式名、`0x548130/0x5481C0` の細部、`iLevelUp01..08Mult` 個別既定値。

## 追記（2026-12-09）— v777（A4: XML trait 文書定義・乖離）

| 番号 | ファイル | 内容 |
|---|---|---|
| v777 | `v777_xml_traits.md` | UESP `Oblivion_Mod:Oblivion_XML/Traits`（`sources/uesp-oblivion-xml-traits.md`, 38,878 字）＋ cs.uesp.net `List_of_Element_Codes`（5644 字）取得。**乖離（コードを正）**: 文書は `wraplimit`(`0xFD5`)=行数制限・`wraplines`(`0xFD6`)=その alias とするが、**コードは逆**（`wraplines`=実効上限、`wraplimit`=行数比較 **0 件**の dead）。`isHTML`(`0xFD8`)=非 0 で計測スキップ・宣言サイズ採用（コード）＝文書「HTML parse」と**整合（補強止まり）**。`wrapwidth`(`0xFD4`)=<1 で **viewport 比**（文書「画面幅」と概ね整合）。 |

- 陰性対照: 文書 `Unused` 節（`:591-603`）は `clickedfunc`/`linecount`/`repeat*`/`returnvalue` を dead と明記するが **`wraplimit` は含まない** → 文書は dead trait を検出できる＝「`wraplimit` が定義として引ける」ことは grep 漏れでなく文書が**使用中と分類している証拠**（正の対照）。
- 未確認: `ishtml` の HTML タグ処理器の所在、`wraplimit` の**二面性**（行数は不活性だが分岐 B で `0xFCA←f2i(0xFD5)` の高さ入力＝v740/v741）、`[0xA2FAA8]` の設計意図。

## 追記（2026-12-09）— v775（crop 消費側, 依頼4）

| 番号 | ファイル | 内容 |
|---|---|---|
| v775 | `v775_crop_consumer.md` | `0x58F1AC`=`fdivp st(2),st`（**命令**、関数入口でない）。`call 0x58F1AC`=0。内包関数=`FUN_0058E870`（`0x58E870`〜`0x58FBA0`）。**caller=12 関数 / 13 箇所**。**供給元=XML trait**（計算でない）: getter `0x588BD0` で `cropx`(`0xFDA`)/`cropy`(`0xFD9`)/`width`(`0xFCB`)/`height`(`0xFCA`)。登録表 `FUN_0058A020` で `cropx`=`cropoffsetx`=0xFDA・`cropy`=`cropoffsety`=0xFD9。**代入順**: `0x58F1AC` u0=cropx/fw → `0x58F1BE` v0=cropy/fh → `0x58F1CA` du=width/fw → `0x58F1D2` dv=height/fh。`fw=texW×(zoom/100)÷[esi+0x40]`（`0xA309F0`=100.0、既定 `[esi+0x40]`=1.0 → `fw=texW`）。**9 区画=prefab の 9 `<image>`、`FUN_0058E870` は 1 呼び出し=1 区画（区画セレクタ/ループなし）**。 |

- **D10 に必要な trait id**: `cropx`=`0xFDA` / `cropy`=`0xFD9` / `width`=`0xFCB` / `height`=`0xFCA` / `filewidth`=`0xFE7` / `fileheight`=`0xFE8`（すべて XML trait、port は保持が要る）。
- 陰性対照: `FUN_0058E870` 全域の FP 除算/正規化=**4 本のみ**（1 ブロック `0x58F1AC`/`BE`/`CA`/`D2` に集中）。slice 番号分岐・9 回ループ **0 件**（「UV が複数区画を切り替える」は不成立）。
- 未確認: `[esi+0x40]` を `1.0` 以外にする経路（v755 継続）、texture 不在分岐（`0x58EF82 je 0x58F191`）、XML parser→trait setter（`0x58CEB0`/`0x57D300`）経路、9 要素の object 共有。

## 追記（2026-12-08）— q v759（`0x57E7C0` の外側ループ）

| 番号 | ファイル | 内容 |
|---|---|---|
| v759 | `v759_frame_loop.md` | `0x57E7C0` の call は 3 件のみ（直接呼び、vtable 非経由）。level-1: `0x5799AA`→`FUN_579970`←`0x494D17`(MessageHandler vtable[9]) / `0x582100`→`FUN_581CC0`←`0x5821CC`(`FUN_582160`) / `0x582360`→`FUN_5821F0`←`0x579EC4`(`FUN_579CF0`)。**`FUN_579CF0` は do-while（`PeekMessageA` ポンプ＋更新、後方分岐 `0x579F6C je 0x579E00`）**。→ **UI 更新ループの各反復（毎フレーム相当）で呼ばれる**（site C）。site B（`0x582100`）= singleton 遅延生成の **1 回のみ**（毎フレームでない）。ゲート: site C=`[singleton+0x8]∈{2,5}` / site A=`[0xB06B16]!=0` かつ `al==0xFF`。`or WORD [node+0x18],1`(`0x58210B`)=node dirty マーク（入口 `0x57E7F3` でクリア）。RTTI: `0xA69110`=TileImage / `0xA6AEC4`=TileText / `0xA69138`=TileRect / `0xA3DA08`=MessageHandler。 |

- 総合: 「無条件ではなく menu 状態でゲート」の意味で `[部分確定]`。
- 陰性対照: 毎フレーム経路（`0x579E00`→PeekMessageA→`0x579EC4 call 0x5821F0`→`0x582360 call 0x57E7C0`、後方分岐で閉合）。非毎フレーム（`0x5821CC` は null 判定内・global 書込 `0x5821C7` のみ）。
- 未確認: `FUN_4949E0`（site A level-2）が毎フレームか（x32dbg `0x494D17` ブレーク実測要）、`FUN_579CF0` の 3 caller が毎フレームか、node フラグ語 bit 体系。

## canon 補完（2026-12-09）— trait id（filewidth/fileheight の id と UV 分母）`[確定(命令)]`

- **趣旨（補完）**: v723 は crop=`0xFDA`/`0xFD9`・`filewidth`/`fileheight`=実行時計算と**正しく**記述しており、ラベル混同は無い。欠けていたのは**実行時計算の分母の id が trait `0xFE7`/`0xFE8`** という点。`0xFDA`/`0xFD9` を filewidth/fileheight とする読みは**誤り**（`[確定(命令)(negative)]`。repo 全体 grep で該当 0 件）。
- **正**: crop 4 値 = `cropx`(`0xFDA`=`cropoffsetx`) / `cropy`(`0xFD9`=`cropoffsety`) / `width`(`0xFCB`) / `height`(`0xFCA`)。UV 分母 = `filewidth`(**`0xFE7`**) / `fileheight`(**`0xFE8`**)。`zoom`=`0xFD2`。エイリアスは v596（`cropx`=`cropoffsetx`=0xFDA・`cropy`=`cropoffsety`=0xFD9）。
- **UV 分母 = `texW × (zoom/100) ÷ [esi+0x40]`**: `0xFDA`/`0xFD9` は分母に入らない。`[esi+0x40]`=TileImage ctor `0x581882`（既定 `1.0f`）＝**UV 分母のスケール**。既定で `filewidth=texW`、center の `zoom=-1` で `filewidth:=width`（`0x58EFDF`/`0x58F006`）→ center のみ `0..1`。
- **D10 へ反映**: `zoom`/`[esi+0x40]` を named constant（`kGenericTextureZoom=100.0f` / `kGenericTileScale=1.0f`）で保持。`v745a_d10_9slice_uv.md` §6・断片 (a)/(c)、`v745b_partb_scope.md` E11、`v723_9slice_consumer.md` 訂正追記、`v755_9slice_uv.md` 未確認へ反映済。
- **構造差**: 原作 = prefab 9 `<image>`（engine に 9-slice ロジックなし。`FUN_0058E870`=1 呼び出し/1 区画、v775）/ port = engine が 9 区画 crop を合成。

## 追記（2026-12-09）— v776 / v769 / v770

| 番号 | ファイル | 内容 |
|---|---|---|
| v776 | `v776_bsstreamheader.md` | `BS Header`（`#BSSTREAMHEADER#`）は **nif.xml condexpr トークン**（ファイルにバイト無し、grep 0 件）。port は `rust/crates/nif-core/src/header.rs:138-163` のバージョン分岐で等価実装（legacy=`VERSION_10_0_1_2` のみ `BS Version(u32)`＋`ExportString`×3／Gamebryo=全版）。**通過数=8032/8032**（walked、`header_fail=0`）。陰性: `skip_bs=False`→**41 件**（10.0.1.0）独立再現。→ **BSStreamHeader は差し戻し不要**。`065f1f4e` の CInfo 168 B も walk 緑。 |
| v769 | `v769_name_unchanged.md` | 名前確定ハンドラ=`FUN_005CC200` id `0x5A`→`5CCA77`。名前書込=**無条件**（`5CC272`→`0x5C30C0`→`5C30FD lea ecx,[edi+0xA4]`/`5C3103 call 0x4028D0`、`[player vfunc+0x170()]+0xA4`=TESFullName.name）。**「変更なし」判定は存在するが比較相手=`[0xB39440]`=sEnterName「Enter character name.」（プレースホルダ）**（`5CCAF4 call 0x98539F`=strcmp）でエラー通知ゲート。**保存名との比較ではない**、書込みのゲートでもない。→ **書込みは毎回**（`5CC272` `[確定(negative)]`）。 |
| v770 | `v770_mag_null.md` | MAG onClick ガード 4 項は **`Renderer`/`PlayerController` 所有メンバ＋`getPlayer()` メソッド**（singleton getter 0）。代入順 `spellManager`→`combatManager`→`playerController`→`player`（ガード順一致）。**HUD 到達＝`init()` 成功＝4 項とも non-null** → 既定経路で false は **unreachable**（`[確定(ソース)(negative)]`）。**初期化順の欠陥でも未初期化でもない**。exe に対応 4 経路なし（文字列 0 件）。「MAG が何もしない」実症状は別（`playerSpells.empty()`/`spellSelectionPanel`）`[推測]`。 |

- **残差（scan 経路の 6 件）**: walk は 8032/8032 だが **scan は 8026/8032（6 未解析）**。6 件＝pre-5.0.0.1 marker（`4.0.0.2`×4 / `4.2.1.0`×1 / `3.3.0.13`×1）で、型名表前提の scan が落とす分。port は `has_block_type_table=false` 経路で通す（v776）。→ **`#236` に残差として保持**（walk の緑で閉じない）。
- precheck OK。`app/` 非接触（v776/v770 は読むだけ、v769 は objdump）。

## 追記（2026-12-09）— v779（bhk 残差 3 点の振り分け）

| 点 | 内容 | 振り分け | 確度 |
|---|---|---|---|
| 1 | `bhkPackedNiTriStripsShape` / `hkPackedNiTriStripsData` 0 件 | **要検体** | `[確定(アドレス)]` |
| 2 | `bhkRigidBodyCInfo2010` / `2014` 212 B | **要検体** | `[確定(アドレス)]` |
| 3 | `#BETHESDA#` が 10.0.1.0 を含まない | **対象外** | `[確定(アドレス)]` |

- **訂正**: `#BETHESDA#` は **verset**（`nif.xml:41/43`）で **condexpr ではない**（`#BSSTREAMHEADER#`=`nif.xml:35/38`）。verset はバイトを持たずフィールド挿入/省略を起こさない → 点 3 は**対象外**（ヘッダ文字列の有無で分岐不要）。v779 起票時の「condexpr」前提は誤り（v779 が訂正）。
- 点 1 根拠: nif.xml 版条件（verset）はコーパス版を被覆＋ exe が実クラス保持（`.?AVbhkPackedNiTriStripsShape@@` @`0xf2f348` / `.?AVhkPackedNiTriStripsData@@`）＋コーパス 0 件（`bhkNiTriStripsShape`=4466 が常陽性対照）。walk 8032/8032 再走。
- 点 2 根拠: 必要検体 BSVER≥83（2010、NIF 20.2.0.7/Skyrim 圏）or BSVER==130（2014、FO4）。コーパス最大 BSVER=11、41 件/8032 中 0。
- 陰性: exe 文字列計器（捏造語=0 / `NiNode`=FOUND / FO3+専用 `bhkCompressedMeshShape`=ABSENT）。
- 未確認: Oblivion 他 BSA/DLC 未抽出（点1）、212 B は nif.xml 算出のみ（点2）、型選択は間接証拠まで（点3）。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v782（scan 経路で落ちる 6 件）

| 番号 | ファイル | 内容 |
|---|---|---|
| v782 | `v782_nif_scan_gap.md` | 6 件＝`meshes/marker_*.nif`（arrow/divine/map/radius/temple/travel）。版 `4.0.0.2`×4 / `4.2.1.0`×1 / `3.3.0.13`×1、落ちた位置 `0x32`/`0x33`（ブロック0 のインライン型名長 u32 を `Num Block Types` と誤読、値 `0x694E0000`）。**scan 固有**（`header.rs:128-136` の pre-5.0.0.1 分岐を scan が持たない）。walk 6/6 `walked=true`（`walk_error=""`・`pos==len`）＝**walk は壊れていない**。形式差（Morrowind 期、型名がインライン）で破損でない。本体(rust) は pre-5.0.0.1 経路を既に持つ→**修正不要**。方針推奨=(b) 6 件は walk 固定。 |

- 陰性: scan に pre-5.0.0.1 分岐を足すと `8026/6`→`8032/0`。切詰入力（`0x28`/`0x20` B・`num_objects=0`）で落ちる（無条件受理でない）。
- 未確認: 6 件の geometry 個別突合、Morrowind 帰属は版域推定、`D:` 切断で md5 は v776 記載値を引用。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v780（GMST キャッシュ表 global→editorID→値）

| 番号 | ファイル | 内容 |
|---|---|---|
| v780 | `v780_gmst_cache.md` | 初期化ルーチン=共有 ctor 2 本（int/str `0x419A70`・float `0x41BAE0`）。ctor 呼出 992+1312=**2304**（=`s50_gmst_full.txt` 行数）。スロット 8B `{値(4B); editorID 文字列番地(4B)}`。editorID 再抽出で global/editorID 不一致 0。**ESM(v773) 382 と突合 → 主表 378 / 別表 1926**。ESM 在で EXE 未登録=4（`fRegionGenTex*`）。値一致 44 / **不一致 226**（v773 §4 と一致）。 |

- **別表（EXE が焼くが ESM に無い＝EXE 既定の幻。port に写さない）**の代表: `fSkillUseMinorMult`(`b37680`)=1.25 / `fSkillUseMajorMult`(`b37678`)=0.75 / `fSkillUseSpecMult`(`b37670`)=0.75 / `fPCBaseHealthMult`(`b37720`)=2.0 / `fEnchantPettyLimit`(`b39534`,DYN)=15.0 / `iMagicMaxSummonedCreatureTypes`(`b33554`)=10。
- 陰性: 架空 ctor（`0x41BAE1`/`0x419A71`）=0 件、代表スロットへの直接 store（`mov ds:0xB37670,…`）=0 件（v774 §1 と独立整合）。
- 未確認: `0x981FB4` thunk 全 2944 のうち ctor 直後でない 888 件の素性、別表 1926 の意味分類は人間裁定、DYN 形 248 件の間接は実機未観測。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v783（`0x522303` と `0x5E3320` の同定）

| 番号 | ファイル | 内容 |
|---|---|---|
| v783 | `v783_class_flag.md` | `0x522303 cmp [edi+0xc],7` の `edi`=**TESNPC**（`FUN_005222D0` の this）、`+0xc`=**`TESForm::refID`**。`7`=**プレイヤーNPC formID `0x00000007`** との同一性（`cmp`+`jne` の等値のみ、**フラグ/列挙でない**）。`[reg+0xc]` の imm 比較は全 350 件、`==7` は 8 件（NPC 領域 7 件）。`0x5E3320` の `this`=Character（g_thePlayer `0xB333C4`）、vtable `0xA73A0C`、slot `0x170`=`[0xA73B7C]`=`0x4D9B40`=**`mov eax,[ecx+0x1c]; ret`（baseForm getter）** → 戻り `TESForm*`。`+0x104`=**TESNPC**（npcClass）。**`#16` の `[[npcBase+0x104]+0xC]` 経路と整合**。 |

- 陰性: 対象物体の `+0xc` に `test`/`and`/`bt` 0 件（**flag 仮説却下**）、NPC 領域で `+0xc` の等値は `==7` のみ（**enum 仮説却下**）。
- 未確認: `0x5E3320` の this クラス名（PDB 不在で名前断定不可）、`0x52E082`/`FUN_005222D0` の下流。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v781（テキスト描画の残差 4 点）

| 番号 | ファイル | 内容 |
|---|---|---|
| v781 | `v781_text_residuals.md` | **UV 乗算は「前」**: `0x72A0F0`（raster, `0x72A0F0`〜`0x72A6AB`）は UI 頂点の bounding-sphere（中心+半径）で **UV/行列に触れない**（texcoord 参照 0・`fdiv` 0・`fmul` は ×0.5 と二乗のみ）。crop 正規化は上流 `FUN_0058E870` の `0x58F1AC`〜`0x58F25A` で完了。**raster で生 crop を割る経路なし** → E11 反例は `0x72A0F0` では成立せず上流で成立。vtable `0xA68A70`=**`NiTList<class TextPage::FontManager *>`（RTTI）**（構築 `0x577DD9`/`0x5789E6`）。`P+0x0C`(out1)=色正規化ブロックの第2出力=**定数 255.0**（writer `0x592813`、reader `0x578B6A`→`P+0x2C`→`pagecount(0xFEF)`）。`0x5B0E70`=`0xFCB`/5 の水平 5 分割、`0x5BACB0`=`0xFCA`＋累積 offset の行高（HTML 行ループ。`0x5BB127` は `SetFloat`=write）。 |

- 未確認: `0xA68A70` node の `+0x10/+0x14/+0x18`（`NiTList` と不整合）、`P+0x0C` の色成分並び、`0x5B0E70` の 5 分割の意味・所属クラス。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v786（`0x588C10` の母体クラス）

| 番号 | ファイル | 内容 |
|---|---|---|
| v786 | `v786_tree_class.md` | `0x588C10`=**基底 `Tile` の非仮想 getter**（`[this+0x18]`=trait リスト head を線形探索し `entry+8` の文字列を返す。不一致時 `0xA2F7EC`＝空文字列）。RTTI: `TileImage`=`0xA69110`（`.?AVTileImage@@`）/ `TileRect`=`0xA69138`（`.?AVTileRect@@`）/ `Tile` 基底=`0xA690E8`（`.?AVTile@@`）。9 `<image>` の親=`<rect>`=`TileRect`（`class_menu.xml:35`/`negotiate_menu.xml:17`）。traps: **COL フィールドは image_base 加算済み VA**（RVA で辿ると外す）。 |

- 陰性: `.rdata` 1466 vtable 走査で `0x588C10`/`0x588BD0` は **0 件**（非仮想基底メソッド）。
- 未確認: `[+0x10]` の意味、v769 の名 tile（`0x5CCA86`）の具体 vtable、既定空文字列 `0xA2F7EC`。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v788（depth→y の波及と C の実体）

| 番号 | ファイル | 内容 |
|---|---|---|
| v788 | `v788_depth_parent.md` | **C の実体**=`[単体+0x1C]`=**カーソル `TileImage`（`Menus\Misc\cursor.dds`）**、C=その `NiNode`（親=単体 scene-root `[単体+0x58]`。`581F80 call 0x581810`=`TileImage` ct。`5820AD call [edx+0x84]`=`NiNode::AttachChild`）。**9 `<image>` の親ではない**（9 の scene 親= `<rect>`=`TileRect` の `NiNode [rect+0x24]`、`5894D0` は `[+0x10]` 上方向）。**depth→y は「グループ親で 1 回」ではない**: `58E870`@`58F435` が render 中の tile **自身の `0xFAB`** を、その tile の**自ジオメトリ子ノード**（`NiTriShape`/`BSScissorTriShape`）へ書く（`-0.008`）。だから `TileImage::render`(`0x591600`) に `+0x58` が無い。**含意（訂正）**: 「グループ親で 1 回適用すれば等価」は**成り立たない**。`generic_background.xml` 実読で 9 `<image>` の `<depth>` は一致しない（**Center のみ `<depth>2</depth>`、他 8 枚は未設定`0`**、親 rect も未設定）→ 親 1 回では代表 1 値に潰れる。z(`+0x5c`) も per-tile 累積。→ **port は depth-y/z を各 `<image>` ごとに適用**（近似で親 1 回にしない）。v785 の括弧「TileText render 由来」を訂正（`5926F3` は TileText 自身の node）。 |

- 陰性: 単体生存期の `mov [reg+0x1C],reg` は **2 件のみ**（ctor `5803F8`=0 / カーソル `5820FD`）。C が rect なら vtable は `0xA69138` だが実際は `TileImage`(`0xA69110`)+`cursor.dds`（vtable が異なる）。
- 未確認: `0xB3FCD4` の静的値（実行時グローバル）、`58F435` が 9 枚すべて/center のみか（`[部分確定]`）、共有 transform `0xB3F9A8/B0` の設定元。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v787（GMST 不一致 226 件の一覧）

| 番号 | ファイル | 内容 |
|---|---|---|
| v787 | `v787_gmst_mismatch.md` | 226 不一致の全列（`global/editorID/ESM値/EXE既定値`）。内訳: f=198（ESM>EXE 105 / <EXE 93）、i=28（>11 / <17）、計 >116 / <110。EXE 既定の出所: `f32`=134 / `fld1`=24 / `fldz`=40 / `int`=28。**独立検算で主表 378 → 226 集合が完全一致（missing/extra/重複 0）**。ESM-only 4 件=`fRegionGenTexGenMatch`=1.100000023841858 / `...GenNotMatch`=0.949999988079071 / `...PlacedMatch`=1.0 / `...PlacedNotMatch`=1.0（EXE に名前 0）。**port 要件: `v787` の 226 件は ESM 値を読む。1926 件（別表）は読まない**。 |

- 陰性: 一致＋不一致=270=主表の f/i 行数で過不足 0。式を緩めると不一致 0、厳しくすると `s` 型まで拾って 226 超。
- 未確認: 226 が実効値=ESM であることの実機未観測（`[部分確定]`）、ESM-only 4 件の mod 参照有無、`s` 型 108 の表記差。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v785（`+0x58` の供給元）

| 番号 | ファイル | 内容 |
|---|---|---|
| v785 | `v785_y_value.md` | `+0x58`（`m_localTranslate.y`）の供給元 = 全 6 サイトで `GetFloat(0xFAB)` × `[0xA68FD0]`(-0.008): `57E958`（入力/ortho `57E7C0`）/`584ADD`/`58F435`（`58E870`、累算 `[部分確定]`）/`5920EF`（TileRect::render）/`592764`（TileText::render）/`592D24`（TileWindow::render）。**`-0.008×depth` は必ず `+0x58`(y) に入り、`+0x54`(x)/`+0x5c`(画面縦) には入らない**（v778 と一致）。`0x57E3F0`=**+virtH/2** / `0x57E390`=**-virtH/2**（`57D7F0` virtH を再計算×0.5、`57E7C0` の**画面縦クリップ境界**）。**ノード z(画面縦) に ±virtH/2、ノード y は depth 専用**。→ **座標系 canon を `v721_text_draw_canon.md` 冒頭に明記**（`+0x54`=x / `+0x58`=y=奥行き / `+0x5c`=z=画面縦。UI 平面=x-z、z バッファ順=画面縦順、depth は順序に効かない）。 |

- 陰性: `fmul [0xA68FD0]` 全 9 サイト中 `+0x54`/`+0x5c` store に至るもの **0 件**。
- 未確認: `TileImage::render`(`0x591600`) 本体に `+0x58` store **0 件**（9-slice の depth→y が親 C 由来か別経路か未確定）、`58F435` の軸対応（`[部分確定]`）、共有 transform `0xB3F9A8/B0` の設定元。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v778（文書⇔コード乖離の一覧）

| 番号 | ファイル | 内容 |
|---|---|---|
| v778 | `v778_doc_code_divergence.md` | UESP XML traits 文書 vs 実装の乖離一覧（方針=**食い違えば実装を正**、文書一致は補強止まり＝`[確定(アドレス)]` に上げない）。4 項: (1) `wraplimit`(`0xFD5`)=文書「行数制限」/実装=行数比較 **0 件 dead**（実効上限は `wraplines`=`0xFD6`）。(2) `depth`(`0xFAB`)=文書「描画順（深度ソート）」/実装=`+0x58`(y) へ `-0.008×depth` の**視差**（明示ソート 0、前後は z バッファ）。文書 `-0.008` 数値は一致（補強止まり）。(3) `pagecount`(`0xFEF`)=文書「HR で自動設定」/実装=writer 1 件（`0x5928FE`、値=色正規化候補 out1）・reader 即値 **0**（v758）。(4) HAIR.DATA `bit3`=文書**未記載**（片側欠落）/実装=**髪色名ラベルの抑制のみ**（候補除外なし、v725）。 |

- 陰性: `push 0xfab`=**89 件**（depth、census 生存確認）/ `0xfd5`・`0xfd6`・`0xfef`・`0xfd7`=各 2（登録＋読取）。文書の `Unused` 分類器（`:591-603`）は動作（`wraplimit` は含まれない＝文書が実際に行数制限と分類している証拠）。
- 未確認: HAIR.DATA `bit3` の UESP/CS ページ不在（片側欠落）、`depth`「2 units 間隔」定数 `0xA379B4` の二文脈区別、`pagecount` の**データ駆動 reader 経路**（`book_menu.xml` が消費するため存在する蓋然性が高い。同 file の pagecount 行に注記、v758 追記参照）。
- precheck OK。`app/` 非接触。commit はメインで実施。

## 追記（2026-12-09）— v789（canon 整合監査）

| 番号 | ファイル | 内容 |
|---|---|---|
| v789 | `v789_canon_consistency.md` | 静的フェーズ締めの canon 矛盾走査。**10 種パターン**（depth 水平 / `0xFDA`・`0xFD9`=file / `+0x54`・`+0x5c` 同一欄 / `0xFAB`=x 加算 / 親 1 回等価 / `#BSSTREAMHEADER#` バイト / `wraplimit` 行数制限 / `wraplimit` 高さ / `pagecount` consumer / 9-slice UV `0..1` 全体）を `tmp/re/*.md`＋`docs/*.md` で grep。**残骸 3 件（第 1 便）＋5 件（第 2 便）に `[確定(命令)(negative)]` をその場に付与**（削除せず）。`docs/` はほぼ 0（パターン 9 の例示 1 件のみ＝実データと整合）。`app/` は L1 対象外のため **L2 後に同一 10 パターンを `app/src/main/cpp` へ走査**（§5）。 |

- 陰性: 走査器は生存（パターン 3/5/6/8/10 を検出、1/2/4/7/9 は 0 または正しい negative/文書主張）。
- 未確認: `pagecount` のデータ駆動 reader（v758 追記）、L2 後の `app/` 走査（未実施）。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v790（trait 消費の 2 経路）

| 番号 | ファイル | 内容 |
|---|---|---|
| v790 | `v790_trait_consumer_paths.md` | 「即値 census で reader 0」の総ざらい（v789 パターン 9 の一般化）。**一般則**: trait の消費は **(a) C++ 即値読み**と **(b) XML 名前解決**の 2 経路。**即値 census の 0 は (a) の否定にすぎない**。実測: `pagecount`(0xFEF)=C++ 即値 reader **0** / XML consumer **3**（`book_menu.xml:60/65 <copy>`、`:241 <lt>`）。`wraplimit`(0xFD5)=C++ 行数比較 0・XML **set 6 / read 0**（dead のまま）。`pagenum`(0xFD7)=C++ reader 1・XML set 2 / read 0。`childcount`/`child_count`=XML copy 読 40/36。`returnvalue`/`repeat*`=XML set のみ、`linecount`/`clickedfunc`=XML 不在。**名前解決経路の確認**（1 本）: 登録 `0x58ABC6` → compile で id 化しノード `+0x18`（`copy` `0x58C381` が `[edi+0x18]` を id 比較）→ eval `0x58BEE0`→`0x58B220(this,id)` が slot 解決 → `copy`(`0x58C381`)/`lt`(`0x58C595`)。 |

- 反映: `v758`（§7/判定 row2/port 要件/追記を「即値 site 0。XML consumer は 3 件」へ）、`v756`（pagenum の XML set 2/read 0）、`v777`・`v721`（一般則 1 行）。
- 陰性: `pagecount` read 3 を検出、`wraplimit`/`pagenum`（read 0）/`linecount`/`clickedfunc`（XML 不在）を 0 として観測。`master_menu_file.txt` 除外でも `book_menu.xml` 単体で pagecount 3 site。
- 未確認: name→id lookup 関数本体（eval 側 `+0x18` で確認、lookup は `[部分確定]`）、`returnvalue`/`repeat*`/`linecount`/`clickedfunc` の C++ reader 数。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v791（残る census 盲点の分類）

| 番号 | ファイル | 内容 |
|---|---|---|
| v791 | `v791_click_line_repeat.md` | click/repeat/line/returnvalue 系の 3 値分類。`clickedfunc`(0xFE4)=**C++ 0（登録のみ）/ XML 0 → 両方 0（dead）**、`linecount`(0xFEE)=両方 0。`returnvalue`(0xFEB)=C++ 0 / XML **set 2 のみ（read 0）**。`repeatvertical`(0xFE9)/`repeathorizontal`(0xFEA)=C++ 0 / XML **set 48/27 のみ（read 0）** → **XML set-only は consumer としない**。`repeat`/`repeatcount`/`repeatinterval` は **trait 不在**。`clicked`(0xFE1)=C++ 10 / XML read **218**（`ref`/`copy`）→ consumer あり。**ボタン発火の経路**: `clickedfunc` ではなく **`id`(0xFA8)** を引数に**メニュー cmd テーブル（vtable `+0xC`/`+0x10`）を呼ぶ**（`0x57FC27`〜 / `0x57FBF1`〜。clicksound/clickcountbefore 読み・clickcountafter/clicked 書き）。→ **`clickedfunc` は発火の中心ではなく dead**。eval 演算子 27 種を列挙（`0x7D1`〜`0x7EB`、`copy` `0x58C381` / `lt` `0x58C595` / `ref` `0x7EB` 等）。`linecount` と `0x591600` は **接続なし**。**文書 `Unused` 5 件とコードは一致**（乖離なし）。 |

- 反映: `v777`（`Unused` 5 件のコード一致を追記）。
- 陰性: `clickedfunc`/`linecount`（XML 0・即値 1=登録）を 0、`clicked`（read 218）/`clicksound`（C++ 5）を非 0 として観測。`0x588BD0`/`0x58B220` の id 一致は v790 と同機構。
- 未確認: メニュー cmd テーブルの id ハンドラ一覧、`0x5898F0` の戻りのクラス名。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— v792（メニュー cmd と clicked ゲート）

| 番号 | ファイル | 内容 |
|---|---|---|
| v792 | `v792_menu_cmd_clicked.md` | `0x5898F0` の戻り `ebp` = **`[TileMenu+0x44]` = `Menu` オブジェクト**（設定元 = TileMenu SetTrait `0x591C50` が `class`(0xFA2) を `f2i` → factory `0x587D20` で生成・格納。基底 RTTI `.?AVMenu@@` vtable `0xA696DC`）。**メニュー class ファクトリ** `0x587D20`（class id `0x3E9..0x41B`=1001..1051 の **51 件** jump table `0x5887B8`。default 4 件=1029/1031/1033/1050）。**click dispatch = `[Menu vtable+0xC]` は class ごとの仮想 1 本**（フラットな id→handler 表ではない。47 メニューの slot3/4 を列挙。no-op stub=`0x60CF60 ret 8`）。代表 3: BookMenu `0x595FC0`（id 0x1F/0x20 分岐）/ StatsMenu `0x5DCD70`（mode）/ GenericMenu `0x5A3D80`。`[vtable+0x10]`（`0x57FBF1`）= **同オブジェクト・同 vtable の別スロット**。**XML `clicked`**: 1=押下/0=非押下の**数値パルス**（直前演算子 `ref` 184 / `copy` 15 / `sub` 13 / `add` 6、`onlyif` は 0）。3 例= `book_menu.xml:26`（ref 伝播）/`:370-371`（scroll step）/`race_sex_menu.xml:314`（index++）。 |

- 反映: port 要件 2 行（id→メニュー別ハンドラ、`clicked` は数値パルス）。
- 陰性: `0x60CF60`（`ret 8`）を stub 識別、factory 51 エントリ読み切り、`clicked` の `onlyif`=0。
- 未確認: 各メニューが扱う id の全集合（代表 3 のみ実読）、`0x587B20` の探索範囲。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— キュー第3波 v793（RaceSexMenu click id と `me()`）

| 番号 | ファイル | 内容 |
|---|---|---|
| v793 | `v793_racesex_click.md` | RaceSexMenu slot3(`+0xC`)=`0x5CC200`（大小 1762 命令）。**id 分岐は `cmp ebx,imm` の 3 本のみ = `0x0A`(10)/`0x5A`(90)/`0x62`(98)**（＋汎用フォールスルー `0x5CC8BA`）。XML の id 100..104（race/class ボタン）は slot3 で分岐されず XML 式が処理。`me()`=**式を持つ要素自身**（self）。`race_sex_menu.xml:314` の `user0`=`me().clicked + me().user3`、`<max>0</max>`=**下限 0 クランプ**、**毎フレーム再計算（level、アキュムレータではない）** → `clicked`=1 の間だけ +1。`user3`=**"manual set value"（基点）**、`user1`=starting value / `user2`=text label / `user6`=button name。要素はリスト項目で未処理コマンドを親へ委譲（`xlist`=`&xitem;`）。 |

- 陰性: slot3 を `cmp ebx,imm` で走査し 3 本を検出（slot2/slot5 等は非該当）。XML site は `chargen/race_sex_menu.xml` 単体で確認。
- 未確認: id 10/90/98 各分岐の詳細効果（呼び先本体未読）、`me()` の C++ 解決コード（v796）。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— キュー第3波 v794（メニュー click id 集合）

| 番号 | ファイル | 内容 |
|---|---|---|
| v794 | `v794_menu_click_ids.md` | 47 メニュー slot3(`+0xC`) の `cmp reg,imm`（imm<0x1000）を機械抽出。**8 stub**（BreathMenu/CreditsMenu/HUDInfoMenu/HUDSubtitleMenu/LoadingMenu/LockPickMenu/MagicPopupMenu/QuickKeysMenu = `0x60CF60 ret 8`）、39 が実ハンドラ。id 候補は menu ごとに reg が異なる（`eax`/`edi`/`ebx` 等）ため **候補**（`[部分確定]`）。小さい値=button id、`0x3E8`/`0x3E9`/`0x414`=**メニュー class id**（button id ではない）。確定実読 = BookMenu(0x1F/0x20)/GenericMenu(id 分岐なし)/StatsMenu(0..4 clamp)/RaceSexMenu(0xA/0x5A/0x62)。44 件は分割 A/B/C の作業単位を提示（実読未完）。 |

- 陰性: 8 stub を識別、既知の実読値（BookMenu 0x1F / RaceSexMenu 0x5A）が候補列に含まれる。
- 未確認: 各 menu の真の button id（arg1 レジスタ同定）、44 件の実読。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— キュー第3波 v799（`clicked` の書き手と加算式）

| 番号 | ファイル | 内容 |
|---|---|---|
| v799 | `v799_clicked_writers.md` | `push 0xFE1` 11 件（1 登録＋**10 SetFloat**）。write site は `0x57FC80`/`0x57FC92` 以外に **`0x580EC1`/`0x580ED3`/`0x580FB5`/`0x580FC7`/`0x58110B`/`0x58111D`（`fld1`/`fldz`）＋`0x5825E4`/`0x5825FA`（`[esi+0x98]`）**。値 = 1×4 / 0×4 / `[esi+0x98]`×2。**`GetFloat(0xFE1)`=0 → `clicked` は C++ write-only**。XML の `add`(6)/`sub`(13) は全 site が **scroll/index の ±1 ステップ**、`mul`=0。→ port は `clicked` を **float(1/0)** で保持（bool 不可）。 |

- 陰性: 11 件を call 分類（登録 1/SetFloat 10）、`GetFloat(0xFE1)`=0、XML の `mul`=0。
- 未確認: `[esi+0x98]` の意味、`0x580xxx` 6 site の入力種別。
- precheck OK。`app/` 非接触。

## 追記（2026-12-09）— キュー第3波 v797（`user0..user9` の全 XML site 分類）

| 番号 | ファイル | 内容 |
|---|---|---|
| v797 | `v797_user_traits.md` | `user0..user9` の全 XML site **2733 行**を抽出し分類。**canonical 束 = scroll prefab**（`prefabs/vertical_scroll.xml:14-26` / `horizontal_scroll.xml`）: user1=min / user2=max / user3=step / user4=jump / user5=start / user6=marker id / user7=current（**読み専用 `DO NOT SET`**）/ user8=可視 item 数 / user9=manual step。**`user0` は scroll 束の外＝汎用スロット**（tab / 行 index / 文字列 / 状態）。同一 index がメニューごとに別義（stats/container/inventory の表）。site 数: user0 292/385 / user1 209/234 / … / user7 が読み 158>設定 33。 |

- 陰性: 集約コピー `master_menu_file.txt`（63/89 本）を除いても site 2733 残存。設定タグ数が非一様（user0=292 / user7=33 / user25=1）＝分類に意味がある。
- 未確認: 全 2733 site の逐行は未読（代表 3 経路で確定）、`user10..25` は対象外。
- precheck OK。`app/` 非接触。（サブレーン v797 の成果をメインが landing）

## 追記（2026-12-09）— キュー第3波 v795（class ファクトリ 51 件）/ v796（セレクタ群）

| 番号 | ファイル | 内容 |
|---|---|---|
| v795 | `v795_class_factory.md` | `0x587D20` jump table `0x5887B8` の**全 51 件**（class id `0x3E9..0x41B`=1001..1051）→ target/size/ctor/Menu(RTTI)/vtable を exe 直読で列挙。**default 4 件=1029/1031/1033/1050**。**訂正**: `0x587B20` は「find by class id」ではなく **bool 1 個の lazy-init**（`0xB13970`(NiTArray) を SetSize(51)）。class id → menu 索引は **固定 51 スロット配列 `0xB13970[classid-0x3E9]`**（書込のみ）。開いているメニューの探索は **`0x5878B0`(bool)/`0x5877D0`(Menu*)** のリンクリスト線形走査（`[menu vtable+0x34]()`==classid）。→ `v792` に negative 注記済。 |
| v796 | `v796_selectors.md` | XML `src=` セレクタ全件: `parent`(2809)/`me`(2703)/`strings`(764)/`screen`(673)/`child`(420)/`sibling`(178)/`last`(6)。`root()`/`this()` は**非存在**（陰性対照）。返り値: `me()`=自己 / `parent()`=親 `[self+0x10]` / `child(NAME)`=子孫名前一致（深さ優先）/ `sibling(NAME)`=兄弟名前一致 / `screen()`=global manager `+0x68`(MenuRoot) / `strings()`=manager `+0x6c`(strings.xml) / `last()`=`0x5898F0(self)+0x10`。名前→ID 登録（`0x58AFC2-0x58B034`）: parent 0x1389/me 0x138a/sibling 0x138c/child 0x138d/screen 0x138e/strings 0x138f（0x138b 未登録）。解決関数 `0x58B800`＋jump table `0x58BAB4`。 |

- 陰性: v795 = BookMenu vtable 0xA6B334 ↔ class 1026 一致、v792 独立表と 46/46 vtable 一致。v796 = `root`/`this(` は src 0 件＋名前表非登録。
- 未確認: `0xB13970` の読出経路、`0x582160` singleton クラス名、`last()` の `[menu+0x44]` 意味。
- precheck OK。`app/` 非接触。（サブレーン v795/v796 をメインが landing）

## 追記（2026-12-09）— キュー第3波 v798（`xdefault` 経路）

| 番号 | ファイル | 内容 |
|---|---|---|
| v798 | `v798_xdefault.md` | `<xdefault>`(0xFF0) の site = **238 / 39 ファイル**（`master_menu_file.txt` は concat 開発用＝非対象）。クリック帯 `0x57FB8C-0x57FC10` の唯一分岐: `GetFloat(child,0xFF0)` を **float 0.0**（`[0xA2FAA8]`=`00000000`）と `fcomp` → **`xdefault > 0` のときだけ**カウンタ `[esi+0x8c]+=1` して `0x57D300(child,0xFF0,counter)` で書き戻し。`<=0`/NaN は `0x57FBC9`。合流後 `child.mouseover(0xFDD)=1` → **slot4 `[Menu vtable+0x10](Menu*, id, Tile*)`** 呼び出し。`0x57FBF1` は `push 0xFA8`（分岐命令ではない）。xdefault=0xFF0 登録 `0x58AF29`。 |

- 陰性: slot4=vtable+0x10 を exe 直読で v792 §2.2 と 7/7 一致。clicked 帯（`test ah,0x44`/`jnp`）と本帯（`test ah,0x41`/`jne`）で条件が異なる。実値に `>0`（true/xboxhint/正数）と `<=0`（`-1`×4）が混在＝両分岐が到達可能。
- 未確認: `&false;`/`&true;`/`&xboxhint;` の float 評価（`&false;`=1 なら「>0」を満たす＝除外にならない）、`this`(`[esi+0x88]`) のクラス名、残りメニューの slot4 id 集合。
- precheck OK。`app/` 非接触。（サブレーン v798 をメインが landing）

## 追記（2026-12-10）— v800（`user3` の書き手と RaceSex commit）

| 番号 | ファイル | 内容 |
|---|---|---|
| v800 | `v800_user3_persistence.md` | **`user3`(0xFB1) の書き手**: XML は静的值のみ（`race_sex_menu.xml:320/433/580` `<user3> 0 </user3>` ＋読み `:315/422/644`、動的書込 0）。**C++ が書く**（`push 0xFB1`=189、`SetFloat`=**131 writer**）。RaceSex 帯の書込は **`user3 := -user0`（`fchs`）＋ `:=0/arg/sentinel` の reset**（`0x5C472D`/`0x5C6F74`/`0x5C2B50`、`0x5C8AF9`=`[0xA6D2D8]`=-2147483648.0）。**`user3 := user0`（正の retain）は 0 件** → 「`user3` 追従で永続化」は確認できず（`[部分確定]`）。トリガ = **item 構築/更新**（`0x5CC107` の 16-item ループ、DOWN/UP ではない）。id `0x62`(`0x5C91E0`)=確定（`0x5C2F20`=sex toggle 経由）。`0x5C28F0` の直接 caller 0。**訂正**: `0x5C30C0` は `0xFDE`(string)、`0x5C2730` は `0xFD3`/`0xFD4`（`0xFD8` ではない）。**port に評価器あり**（`ui/menu_xml_interpreter.{cpp,h}`）＝新規起票不要、`last()` の意味に乖離 1 件。 |

- 陰性: `push 0xFB1` 189 件を call 分類、`user0→user3` は `fchs` 付きのみ、`call 0x5C28F0`=0 件、port 評価器の実体確認。
- 未確認: click 結果の永続化の実体（menu 側の保持先）、`0x5C28F0` の呼出経路、port の `clicked`/`user3` 配線。
- precheck OK。`app/` 非接触（読み取りのみ）。
- **追試 A〜F（2026-12-10）**: A=HEAD 矛盾なし（`7203bb9c` は `b887d2ff` の**祖先**）/ B=item build `0x5CA010` は **RaceSexMenu open/生成時**（`GetMenuByID(0x40C)`、毎フレームではない）/ C=`[0xA6D2D8]` の比較 consumer **0 件** → 「sentinel」は `[部分確定]` に**降格** / D=正の retain **全 exe 0 件**（3 site すべて `fchs`）/ E=writer 131 のうち **帯外 80**（`user3` は RaceSex 専用でない）/ F=`0x5C28F0` の LE 絶対出現 **0 件**（negative 維持）。走査基点 SHA=`b887d2ff`（`7203bb9c` は `rust/nif-core` のみ）。**追補 1〜7**: 1=`user3 := -user0` は **click dispatch(slot3) 配下にない**（到達元 = `0x5CA010`(open/build) と RaceSexMenu slot11 `0x5CE570`。dispatch 範囲からの直接 caller 0）/ 2=`0x57B7E0` の `[+0x68]` = **MenuRoot**（別オブジェクトの user0）/ 3=INT_MIN は直後に `[esp+X]`→0 で**上書き**（clamp 用の確定値ではない）/ 4=関数共存 44・直接ペア 3（すべて `fchs`）/ 5=帯外 writer 80 の `GetFloat(0xFAE)` 由来 **0** / 6=A 文言訂正（`7203bb9c` は landing 時点で履歴内）/ 7=LE 陽性対照 `0x5CC200`→1 件・`0x595FC0`→1 件（検索器生存）。**追補2（1〜3、最終）**: 1=slot11 は engine **23 site（間接）**から呼ばれ、`0x5C472D`/`0x5C4751` は**同一基本ブロック**で `-user0` は**死書込み**（実効 `:=0`）→ **(c) 確定**（発振しない）/ 2=SetFloat の受け手は**別タイル**（`0x5C4630`=`race_template_toggle`(名前検索 `0x585410`)、`0x5C6EA0`/`0x5C8AF9`/`0x5C2B50`=item tile）で `this` ではない → scroll の step user3 とは別 / 3=INT_MIN 3 サイトも**同一基本ブロック**で INT_MIN は死書込み（実効 0.0）。**追補3（canon 衛生 1〜4）**: 1=`user3` は **2 母集団**（(A) scroll/slider=静値 step / (B) item/template=**実効 0**、`user0 = clicked` に縮退）を `v797` §user3 に反映 / 2=XML 読み 3 site の内訳 = `:315`(button, (B))/`:422`(toggle, (B))/ **`:644`(slider, (A)、親は `race_template_slider` rect で toggle ではない)**（訂正: 「3 site とも実効 0」は誤り） / 3=slot3(click)=input 経路・slot11=engine、**順序は非拘束**（open）/ 4=`0xA6D318`=`const char*`（`"race_template_toggle"`、**trait id ではない**、v790 (b) 経路の実例）。INT_MIN 3 site に `[確定(命令)(negative)]`。**追補4（1〜5、最終）**: 1=`:644` は bar の **`user5`**（user3 でない。`parent()`=slider の user3=0 を user5 へ）→ bar の step user3=0.04 **不変**（B 維持）/ 2=文言訂正（読み 3 site の**値はすべて 0**、分類のみ訂正）/ 3=唯一の jcc `0x5C47A8` は write 列の**後方** → write は**無条件**（C 維持）/ 4=`:251` は **pane の user0**（`race_pane` rect、bar は user0 を持たない）/ 5=`vertical_scroll.xml:18`=`<user3>1</user3>`（**非 0**、既定 step 1、prefab 7 件）。**追補5（A〜D、最終）**: A=`0x5C4630`-`0x5C472D` の `ljmp`/`jmpq`/`loop*`/`jecxz` = **0 件**＋`ret` = **0 件** → write 列へ飛ぶ経路なし、**C 完全に閉**（`user3 := 0` 無条件、`[確定(命令)(negative)]`）/ B=`bar.user7` 供給元と `slider.user0` consumer は L2 後の `user7` 項（step 0.04 の流れ先）/ C=`user0` は owner 別義（menu=状態 / tile=押下インジケータ、`v797` §user0 に反映）/ D=bar の `user0` は**生成されるが未消費**（最適化禁止）。


## 並行レーン採番（2026-12-10）— main レーンが反映

| # | ファイル | 内容 |
|---|---|---|
| v840 | `tmp/re/s_pane_user0_840.md` | pane user0=static 0（`:275`）／button 行=`max(clicked+user3,0)`（`:313-317`）／`0x5CBBAE`=menu root へ `GetSectionTile("sMain").id`／`0x62→0x57FC27`=0 件・XML `<id>98</id>`=0／`[+0x68].user0` は 2.0 のみ（初回ガード）／user0..13 すべて engine SetFloat writer・`0xFB1..0xFBB`=user3..user13 |
| v850 | `tmp/re/u_port_scroll_850.md` | port scroll 全数（12 系統＋`UIButton::pressed`）／`_value_scrolled_to` 相当なし／race 一覧=左右半分タップ cycler・ドラッグ不可／user1/2/4/9 メンバなし／XML prefab・`UIScrollBar` 0 |
| v861 | `tmp/re/t_ps3_assets_861.md` | E:=物理 USB 光学ドライブ（`OBLIVION GOTY`、`BLJS10034`）／`EBOOT`・`INI` 暗号化／`.ird`/`.dkey`/`ps3dec`/PS3 ISO すべて 0 件 → **P 保留** |
| v890 | `tmp/re/x_scroll_visible_890.md` | **`0x5B6CC4`=MapMenu slot4（マップアイコン click）**、scroll 前提を反証（R の `0x5B6040`/scroll は誤帰属）／pane `<visible>`=`menu.user0==pane.id`（builder が `pane.user0:=index` も書く）、周期=ページ変化時／`0x5C3110`=名前→section／**`user0` 再計算は `+=`（基数=現在値）**、`:=` は誤り |

| v862 | `tmp/re/v862_aa_book_wrap.md` | AA: BOOK 縦の制約は `wraplines`(`0xFD6`)、`height`(`0xFCA`) は出力、`pagecount`(`0xFEF`) は組版戻り値（行数算定式は [部分確定]）、font は `int(font-1.0)` で `0x576a30->fonts[]` [確定(命令)] |
| v863 | `tmp/re/v863_ab_misc.md` | AB: manager singleton 解除=`0x583E30`（dtor `0x581A50` が `ds:0xb3a6e0` を null）／`0x582160` は lazy getter／`0x588BD0` 1073 site の直前 push は `0xFAE` 系／item tile 実体は [部分確定] |
| v864 | `tmp/re/v864_ac_ps3.md` | AC: PS3 BLJS10034 復号成功（70 ファイル / 5,988,149,355 B）／ESM は LE（`HEDR` float 1.0）／BSA v103・LE、flags は PS3 `0x73f`/`0x73b` vs PC `0x703`／APP_VER 02.00 の鍵が IRD と一致 [確定(実行で観測)] |
| v891 | `tmp/re/v891_af_book_tags_port.md` | AF（旧 v870）: 原作 IMG は `SRC`/`WIDTH`/`HEIGHT` を解釈、port は画像配置なし／閉じタグは除去のみ（`/` を保持して比較）／`<br>` は `strcmp`（大小区別）で port は `tolower`／末尾の保留改行は可視文字で 0 に戻る [確定(アドレス/命令)]。引用符内 `>` は [未確定] |
| v871 | `tmp/re/v871_ad_hud_magic.md` | AD: HUD magic はクリック（cover id **11**）と詠唱キー（action 7 = 既定 C）で別ハンドラ／slot3 は id 9/10/11/12 の 4 分岐／0 件時は空メニュー [確定(命令)] |
| v872 | `tmp/re/v872_ae_scroll.md` | AE: slot3 に渡るのはクリック tile の id（`0xFA8`）を ftol した整数、アローは id=-1 で専用ハンドラ無し／`GetFloat(0xFE1)` 0 件／キー・ホイールは `user5` pulse、累積は XML `<add>`／移動は行高×`user7` の y シフト [確定(命令/XML)] |
| 注記 | — | v870 は 2 系統あった（commit 済み `x004_spell_870.md` = HUD magic と、AF の book タグ調査）。後者を **v891 に改名**（台帳最終 v890 の次）。以降の AF 連番は v891 系を使う。 |
