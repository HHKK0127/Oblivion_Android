id: v954
title: AJ 主張監査（refuted / unverifiable 詳細）
claim: tmp/re/v*.md の主張を実命令・実データで再検証した監査結果
status: confirmed
kind: 記録
targets: tmp/re/v*.md
evidence: v954_claim_audit.tsv
created: 2026-12-18
split: none
claims: []

# v954 — AJ 主張監査（refuted / unverifiable 詳細）

抽出: `tmp/re/v954_claim_audit.tsv`（50757 行、UTF-8、ヘッダ付き）/ 対象スナップショット: tmp/re/v*.md 785 件。

## 事実

- 正典確認: `Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、`Oblivion.esm` md5 `1d276c84cbefb66cb420150801f49f3d`、`objdump_text.txt` md5 `e32d8669108dab85c334ce1a8d6f9f7c`（2,278,001 行）。3 値すべて前提と一致。
- スナップショット: 開始直後の `ls tmp/re/v*.md` は 790 件、並行改名と新規 v9xx 追加を経て、監査対象に固定したスナップショットコピー（`/tmp/opencode/aj_snapshot`）は 785 件。TSV の file 列はこのスナップショット時点の basename。
- 抽出: 行内に `0x...` または 8 桁 hex（FormID 等）を含む行を 1 主張として採用。50757 行、kind 内訳は instruction+formid=15241 / formid=23068 / instruction=3419 / offset=5365 / constant=3664。
- 優先対象: docs/app/rust から参照される vNNN（v953_idmap 経由で改名後ファイルへ解決）と v900 以降を優先群とした（348 ファイル、26308 主張）。残りは機械抽出のみ。
- 再検証した件数: confirmed=127 / refuted=8 / unverifiable=50622。
- 4 分類（confirmed を除く 50,630 行）: 矛盾=3 / アドレス不成立=5 / 失効疑い=981 / 所出不明=49,641。
- 再検証方法: (1) `objdump_text.txt` のアドレス直読と exe 実バイト列確認（命令・分岐・文字列）、(2) exe `.data/.rdata` の直接読み出し、(3) ESM 全走査の独立再実装による再計算（records 1,167,016・zlib 41,789、XESP/XRGD/PACK/ARMO/CLOT/NPC_ を再集計）。既存 v*.md の結論は根拠にしていない。

## 判定

### refuted（8 件）

| id | file:line | 分類 | 元主張（抜粋） | 反証命令アドレス・差分 |
|---|---|---|---|---|
| v954-024002 | `v423_node_layout_ruling.md:16` | 矛盾 | \| **`[+0xC]`（fallback walk の bucket）の書手構造** \| **[確定]（構造）＋[未確定]（attach 元）** \| **direct store は ctor の0クリアのみ [確定(否定側)]**（Ni band 0x707000..0x713000 の `[esi+0xc]` 書手7件... | 0x6C0B80/0x6C0BF0/0x6C1FC0 は single-line setter `mov [ecx+0xc],eax; ret` ではなく構造体コピー（v426 の撤回が正しい）。0x6C0B80 は 0x6c0b80〜0x6c0bea で f32/dword を +0x00..+0x1c へコピーして ret。0x6C0BF0 は 0x6c0c18 call 0x714f80 の後 16B コピー、0x6C1FC0 は fcomp 条件付きで 4 dword コピー。E8=0 と .rdata/.data への直接ポインタ 0 件は一致（出現は .text 内 0x6c13eb 等の即値のみ）。 / objdump 0x6c0b80 (8b 44 24 08 ...), 0x6c0bf0 (call 0x714f80), 0x6c1fc0 (fcomp/fnstsw); E8 走査 0 件 |
| v954-024360 | `v435_record_layout_ruling.md:26` | 矛盾 | \| **V-435-3: `FUN_00407AE0` identity** \| **[確定]（実文字列）＋[推定高]（呼び出し元）** \| **debug dump fn** — body 内 string push 実読: `'FPS %d (Type %d)'`/`'Actor Loc: Interior/World/U... | FUN_0040d4d0 は console command handler ではなく TestCameraPath 連番ディレクトリ作成の debug tick（v436 の撤回が正しい）。0x40d74a が globals 0xB02D50(TestCameraPath 文字列)/0xB02D58(連番) を読み、0x40d762 push 0xa30060("%s%03d"), 0x40d76e call 0x98208b(sprintf), 0x40d77c call DWORD PTR ds:0xa280d8(CreateDirectoryA IAT)。0x977c50 は b0 01 c3 (mov al,1; ret) のスタブ。 / objdump 0x40d4d0..0x40d7ff; 0x977c50: b0 01 c3; exe strings file 0x62f260 "%s%03d", 0x63070c "TestCameraPath" |
| v954-024773 | `v444_case_index_ruling.md:18` | 矛盾 | \| **V-444-2: `FUN_0056ad60` 呼出（`0x56A464`）の case** \| **[部分確定]** \| **`FUN_0056a3b0` に FF/4 jump table は無い → switch は cmp/jcc linear chain 形式 [確定(否定側)]**。`0x56A464` へ... | FUN_0056a3b0 に FF/4 jump table は実在する（v445 の撤回が正しい）。0x56a3b4 cmp eax,0x5; 0x56a3b9 ff 24 85 38 a4 56 00 jmp DWORD PTR [eax*4+0x56a438]（6 cases）。 / objdump 0x56a3b4, 0x56a3b9; table base 0x56a438 |
| v954-044358 | `v891_af_book_tags_port.md:137` | アドレス不成立 | 546603    0x578144   0xa68af4    "IMG"     タグ名。0x57815a で画像フラグ [esp+0x13]=1 | v904 と同じアドレスずれ。0x57815a は 8b 7c 24 3c (mov edi,[esp+0x3c])、フラグ書込 mov BYTE [esp+0x13],1 は 0x578160。差分: +6 B。 / objdump 0x57815a, 0x578160; 注: 同ファイル 0x578144=push 0xa68af4("IMG") は一致 |
| v954-044525 | `v904_img_rules.md:16` | アドレス不成立 | 0x57815a  mov BYTE [esp+0x13],1                          IMG フラグ | 0x57815a の実命令は 8b 7c 24 3c (mov edi,[esp+0x3c])。主張の mov BYTE [esp+0x13],1 (c6 44 24 13 01) は 0x578160。差分: 0x57815a→0x578160 (+6 B)。 / objdump 0x57815a: 8b 7c 24 3c; 0x578160: c6 44 24 13 01 |
| v954-046357 | `v928_facegen_struct.md:67` | アドレス不成立 | - FGGS → `NPC+0x108`（index 11 × 24 B）。比較 `0x5282dc`、分岐 `0x52838a`/`0x5283da`、サイズ計算 `0x5283f7 shr eax,2`、データコピー `0x52843d..0x52847d`。 | 0x5283f7 の実命令は 89 45 e0 (mov [ebp-0x20],eax)。shr eax,2 は 0x5283fa (c1 e8 02)。差分: 0x5283f7→0x5283fa (+3 B)。同行の 0x5282dc / 0x52838a / 0x5283da / 0x52843d..47d は一致。 / objdump 0x5283f7: 89 45 e0; 0x5283fa: c1 e8 02 |
| v954-048448 | `v944_pack_states.md:34` | アドレス不成立 | - **[確定(命令)] 状態バイト `[process+0x11d]` の全数は 0..10 の 11 値。** 16 超の定義状態なし（停止条件「状態値が 16 超」は非該当）。setter 呼出しの即値は 0..10 を全て含む（0..10 のうち 5 は `0x655011` / `0x655e95` / `0x655ea9... | push 0x5 の実アドレスは 0x655011 / 0x655e9f / 0x655eb3。0x655e95 と 0x655ea9 は 8b 90 70 03 00 00 (mov edx,[eax+0x370]) で即値 push ではない。差分: 0x655e95→0x655e9f, 0x655ea9→0x655eb3 (各 +0xa)。 / objdump 0x655e95: 8b 90 70 03 00 00; 0x655e9f: 6a 05; 0x655ea9: 8b 90 70 03 00 00; 0x655eb3: 6a 05 |
| v954-048449 | `v944_pack_states.md:36` | アドレス不成立 | - `0x655009: 6a 05 ...`（`0x655011: push 0x5` → `0x654d00` 呼出し、関数 `0x654f10` 内） | 0x655009 の実バイト列は 8b 80 70 03 00 00 (mov eax,[eax+0x370]) で 6a 05 ではない。push 0x5 は 0x655011 (6a 05)。差分: 0x655009→0x655011 (+8 B)。同行の括弧内 0x655011 は一致。 / objdump 0x655009: 8b 80 70 03 00 00; 0x655011: 6a 05 |

### unverifiable の詳細

#### 優先対象内で明示的に unverifiable にした行

- v954-047456 `v935_si_bsa_order.md:75`: exe 部分 0x42F610 / [0xB04458] / 0x42F734 コピーループ / 0x42F567 call 0x42EE80 は再確認した。一方、探索順の先勝ち・sticky の原典命令は既存 docs/s60_io.md 依存で本監査では再逆アセンブルしておらず、未検証。 証拠: objdump 0x42f610, 0x42f734, 0x42f567; 不足前提: 探索順検索命令の objdump 再読

#### 失効疑い（981 行 / 301 ファイル）

行内に「撤回・失効・superseded・旧版・訂正」の注記があるが、差し替え先との整合を個別検証していない行。既知の撤回 3 件（v423/v435/v444）は個別に反証して refuted/矛盾 に置いており、ここには入らない。

```text
file	count	先頭 id
v075b_findings.md	3	v954-000052
v121_gt_corrections.md	16	v954-000096
v126_bind_crt_bootstrap.md	2	v954-000313
v128_winmain_tail.md	2	v954-000824
v129_shader_slot_residuals.md	1	v954-001012
v130_ini_residuals.md	1	v954-001178
v131_impl18_arrival.md	4	v954-001345
v132_exception_dispatcher.md	4	v954-001478
v134_forwarder_residuals.md	3	v954-001885
v135_tree_residuals.md	4	v954-002045
v138_b16_alarm_residuals.md	8	v954-002305
v139_b17_table2_residuals.md	9	v954-002511
v140_e8_66_finalization.md	3	v954-002770
v141_b19_quest_residuals.md	1	v954-002924
v156_tail_band_identity.md	2	v954-003136
v157_runtime_residuals.md	18	v954-003211
v159_renderer_residuals.md	4	v954-003654
v015_v20_v22_ledger_audit.md	1	v954-003821
v160_ini_log_residuals.md	2	v954-003878
v161_quest_extra_residuals.md	9	v954-004036
v162_gap_residuals.md	3	v954-004301
v163_gt_slot_semantics.md	6	v954-004386
v165_v140_recompute.md	1	v954-004569
v166_eh_funclet_ledger.md	3	v954-004588
v167_v144_apply_log.md	15	v954-004633
v168_v143_apply_log.md	10	v954-004660
v171_gt_candidates.md	11	v954-004700
v172_runtime_residuals2.md	4	v954-004850
v173_small_residuals2.md	2	v954-005032
v174_gap_residuals2.md	1	v954-005163
v175_v144_skips.md	10	v954-005209
v177_gt_slot_residuals2.md	8	v954-005287
v178_runtime_residuals3.md	2	v954-005412
v017_scripteffect_noop_report.md	1	v954-005596
v180_letter_rows_audit.md	2	v954-005838
v183_renderer_stream_residuals.md	5	v954-005972
v184a_engine_small_residuals.md	14	v954-006145
v184b_engine_small_residuals_completed_1200.md	11	v954-006299
v185_gameplay_residuals56.md	1	v954-006439
v186_havok_ray_pathing.md	7	v954-006608
v187_anim_residuals.md	5	v954-006767
v188_magic_wave3_residuals.md	2	v954-006884
v190_graphics_residuals.md	8	v954-007155
v191_engine_gameplay_residuals.md	7	v954-007346
v192_havok_magic_residuals.md	4	v954-007476
v193b_opid29_supplement.md	6	v954-007684
v195_pick_pathing_residuals.md	4	v954-007899
v197_magic_residuals2.md	5	v954-008052
v198_opcode_gt_residuals2.md	7	v954-008122
v199_esm_alarm_residuals.md	2	v954-008208
v200_process_list_residuals.md	6	v954-008300
v201_opcode_gt_residuals3.md	4	v954-008396
v202_magic_residuals3.md	3	v954-008472
v203_esm_alarm_residuals2.md	1	v954-008542
v204_process_residuals2.md	3	v954-008654
v205_havok_ini_naming.md	2	v954-008748
v207_ledger_re_backfill.md	3	v954-008786
v208_gmst_mixed_names.md	1	v954-008792
v209_rdebugtextcolor.md	1	v954-008824
v214_ledger_corrections.md	1	v954-008947
v216_opcode_gt_names7.md	4	v954-008955
v217_process_havok_residuals2.md	2	v954-009051
v218_ini_docs_bundle3.md	4	v954-009182
v219_color_residuals.md	1	v954-009289
v220_orphan_integrate_draft.md	2	v954-009346
v221_opcode_gt_names8.md	6	v954-009385
v222_process_havok_residuals3.md	6	v954-009482
v223_ini_docs_bundle4.md	2	v954-009616
v224_orphan_integrate_draft2.md	3	v954-009661
v227_opcode_gt_names9.md	8	v954-009726
v228_process_havok_residuals4.md	2	v954-009809
v231_opcode_gt_names10.md	6	v954-009963
v234_process_havok_residuals5.md	3	v954-010251
v235_port_alchemy_settings_residuals.md	1	v954-010359
v236_port_mgef_settings_residuals2.md	2	v954-010409
v237_port_mgef_settings_residuals3.md	1	v954-010535
v238_port_mgef_residuals4.md	1	v954-010620
v241_port_mgef_residuals6.md	3	v954-010815
v242_opcode_gt_names11.md	6	v954-010859
v243_process_havok_residuals7.md	6	v954-011146
v244_port_saveslot_residuals.md	6	v954-011231
v245_process_havok_residuals8.md	2	v954-011334
v248_port_saveslot_residuals3.md	1	v954-011650
v254_process_havok_residuals12.md	2	v954-012360
v256_opcode_gt_names12.md	5	v954-012588
v257_opcode_gt_names13.md	7	v954-012793
v259_process_havok_residuals13.md	7	v954-013121
v260_lod_matrix_consumer.md	1	v954-013380
v264_bundle_residuals.md	7	v954-013687
v265_opcode_gt_names14.md	13	v954-013772
v266_object_lod_residuals2.md	3	v954-014008
v267_process_havok_residuals14.md	8	v954-014079
v268_opcode_gt_names15.md	9	v954-014202
v269_lod_havok_bundle.md	7	v954-014324
v271_misc_residuals.md	6	v954-014570
v272_opcode_gt_names16.md	5	v954-014675
v273_ui_misc_residuals.md	1	v954-014794
v274_opcode_gt_names17.md	1	v954-014908
v275_ui_residuals2.md	5	v954-014986
v276_ui_ini_residuals.md	4	v954-015061
v277_re_port_bridge_map.md	8	v954-015161
v278_slg_residuals_bundle.md	3	v954-015206
v279_barter_formula_ledger_corrections.md	4	v954-015264
v280_slg_attr_mask_bundle.md	1	v954-015336
v281_slg_cleanup_bundle.md	5	v954-015430
v282_slg_tail_bundle.md	3	v954-015487
v283_slg_model_tail_bundle.md	1	v954-015548
v289_extra_space_bundle.md	3	v954-015827
v290_copilot_bundle_v2_proposal.md	1	v954-015938
v291_getter_thunk_scope.md	1	v954-015951
v292_v220_residual_check.md	7	v954-015990
v293_v219_residual_check.md	1	v954-016011
v296_v283_v288_approval_materials.md	5	v954-016024
v299_pending_mask_setter.md	2	v954-016140
v301_micro_residuals_bundle.md	4	v954-016253
v304_ref_change_state_evidence.md	2	v954-016311
v305_ess_record_evidence.md	1	v954-016365
v306_warnings_path_evidence.md	4	v954-016533
v307_saveheader_residuals.md	3	v954-016643
v309_saveheader_followup.md	5	v954-016801
v310_warnings_flush_residuals.md	1	v954-017023
v311_label_dispatch_crosscheck.md	10	v954-017144
v312_phase2_gate_verification.md	12	v954-017287
v313_save_ess_boundary_followup.md	12	v954-017437
v314_v310_residuals.md	3	v954-017673
v315_v312_residuals.md	8	v954-017773
v316_v313_residuals.md	7	v954-017896
v317_v315_residuals.md	4	v954-018170
v318_v314_residuals.md	7	v954-018373
v319_v317_static_residuals.md	6	v954-018458
v320_ess_dynamic_phaseA.md	1	v954-018657
v321_v318_next_bundle_H.md	4	v954-018708
v322_v316_v320_next_bundle_I.md	1	v954-018746
v323_v319_residuals_ruling.md	10	v954-018769
v325_v318_residuals.md	2	v954-019090
v326_v322_residuals.md	1	v954-019203
v328_ess_phaseB_ruling.md	3	v954-019380
v329_v323_residuals.md	2	v954-019495
v032_esm_efid_report.md	2	v954-019528
v330_v325_next_bundle_Q_ruling.md	1	v954-019553
v335_v317_stage2_static.md	2	v954-019629
v336_next_bundle_U_ruling.md	4	v954-019660
v339_ess_next_bundle_V_ruling.md	4	v954-019859
v340_v329_next_bundle_P2_ruling.md	2	v954-019945
v341_v337_v339_next_bundle_W_ruling.md	4	v954-019982
v342_bundle_Q2R2_ruling.md	2	v954-020037
v343_bundle_X_ruling.md	3	v954-020059
v344_bundle_Y_ruling.md	6	v954-020206
v345_bundle_Z_ruling.md	3	v954-020228
v346_bundle_AA_ruling.md	1	v954-020241
v354_v350_residuals_ruling.md	7	v954-020697
v356_pass2_tail0_loadside_ruling.md	4	v954-020877
v358_bundle5_bss_nidx9_ruling.md	1	v954-021026
v359_gridcellarray_ruling.md	3	v954-021138
v035_mgef_code_report.md	1	v954-021218
v360_writer_flags_tail_ruling.md	2	v954-021289
v361_nidx9_deviceflag_ruling.md	2	v954-021342
v362_lowresiduals_bundle_ruling.md	2	v954-021388
v364_stats_credits_supply_ruling.md	2	v954-021523
v370_name_validation_ruling.md	2	v954-021774
v383_activate_flag_trigger_ruling.md	3	v954-022225
v387_offset_field_ruling.md	1	v954-022358
v003_audit_report.md	1	v954-023124
v405_storetargets_resolve_ruling.md	2	v954-023302
v406_clas_specialization_ruling.md	5	v954-023361
v410_skill_writers_ruling.md	1	v954-023654
v041_effect_display_name_spec.md	1	v954-023871
v421_type_identity_ruling.md	1	v954-023941
v424_ptr1c_setter_ruling.md	3	v954-024027
v426_wrapper_ctor_ruling.md	5	v954-024075
v431_keyword_consumer_ruling.md	1	v954-024191
v432_keyword_lookup_ruling.md	1	v954-024207
v434_event_table_ruling.md	2	v954-024265
v436_flag_consumer_ruling.md	3	v954-024425
v437_type_table_ruling.md	2	v954-024474
v438_type_consumer_ruling.md	2	v954-024522
v439_handler_diff_ruling.md	1	v954-024556
v442_allowlist_ruling.md	2	v954-024710
v445_ad60_owner_ruling.md	3	v954-024798
v446_ffsplit_ruling.md	1	v954-024818
v447_av_level_ruling.md	2	v954-024833
v448_level_bonus_ruling.md	3	v954-024869
v449_player_writer_ruling.md	1	v954-024901
v461_palette_unreg_ruling.md	2	v954-025390
v468_id4c_set_ruling.md	2	v954-025550
v474_elem_machine_ruling.md	4	v954-025669
v475_elem_class_byte69_ruling.md	1	v954-025714
v476_getter_predicate_ruling.md	6	v954-025751
v477_form64_lineage_ruling.md	1	v954-025779
v486_record_reader_ruling.md	4	v954-026083
v487_gamesetting_refr_ruling.md	1	v954-026105
v048_av_names_initializer.md	1	v954-026180
v490_key_table_ruling.md	3	v954-026263
v491_gamesettings_table.md	1	v954-026283
v504_version_getextradata_ruling.md	4	v954-026749
v505_version_gate_ruling.md	2	v954-026780
v508_dtor_candidate_ruling.md	3	v954-026854
v509_reset_verdict_ruling.md	7	v954-026878
v510_iat_math_table_ruling.md	2	v954-027172
v511_set_replace_iat_ruling.md	2	v954-027199
v515_ctor_revival_ruling.md	1	v954-027289
v051_inisettings_spec.md	2	v954-027391
v520_removeextra_ruling.md	2	v954-027625
v525_cell_cast_component_table_ruling.md	1	v954-027673
v529_save_pipeline_ruling.md	3	v954-027809
v530_group_close_ruling.md	3	v954-027886
v532_refr_builder_ruling.md	2	v954-028047
v534_load_internals_ruling.md	1	v954-028134
v535_form_ctor_ruling.md	1	v954-028172
v536_formid_pool_ruling.md	4	v954-028206
v538_hash_init_ruling.md	4	v954-028271
v542_book_tiles_ruling.md	2	v954-028402
v543_menu_factory_ruling.md	2	v954-028433
v544_menu_classes_ruling.md	3	v954-028454
v546_name_caches_ruling.md	3	v954-028498
v548_ui_attr_table_ruling.md	4	v954-028540
v549_console_offset_ruling.md	2	v954-028570
v554_tile_value_list_ruling.md	2	v954-028723
v555_ninode_property_ruling.md	3	v954-028752
v559_statsmenu_tabs_ruling.md	1	v954-028999
v055_gmst_override_path.md	1	v954-029045
v565_u8_name_validation_adjudication.md	1	v954-029170
v567_u2_page_order_ruling.md	1	v954-029218
v575_common_open_noop_ruling.md	2	v954-029569
v586_laneC_reconcile_ruling.md	3	v954-029890
v589_laneB_notify_dispatch_ruling.md	2	v954-029968
v058_ledger_generator_recovery.md	1	v954-029993
v592_dialog_flag_origin_ruling.md	3	v954-030135
v593_dialog_notify_earlyreturn_ruling.md	1	v954-030166
v059_key_count_diff.md	1	v954-030507
v608_u_handoffB_loadingmenu_loader_ruling.md	3	v954-031312
v609_u_handoffC_racesexmenu_input_ruling.md	4	v954-031350
v613_v612_review_corrections_ruling.md	1	v954-031597
v615_builder_slot11_recount_projects_ruling.md	3	v954-031710
v616_v615_self_correction_user0_read_ruling.md	4	v954-031769
v617_v616_1_user0_writers_ruling.md	1	v954-031804
v618_review_8points_fcomp_setter_names_ruling.md	1	v954-031843
v061_headless_relabel.md	1	v954-031892
v631_v630_1_index_sources_94_readers_ruling.md	1	v954-032450
v632_pane_attribution_arg1_94_readers_ruling.md	2	v954-032486
v637_name_input_ruling.md	2	v954-032735
v063_settings_vtable_attribution.md	5	v954-033048
v642_handleclick_arg1_trait_ruling.md	1	v954-033372
v660_random_reset_eyes_race_ruling.md	2	v954-033864
v664_label_color_and_scale.md	1	v954-034071
v666_hair_eye_apply_path.md	7	v954-034180
v667_wrap_break_rule.md	2	v954-034495
v668_skillsmenu_scope.md	2	v954-034632
v670_hair_list_build.md	1	v954-034848
v671_eye_default.md	1	v954-034952
v677_toggle_value_text.md	3	v954-035291
v679_wrap_rules.md	2	v954-035521
v691_appearance_apply.md	2	v954-036123
v696_commit_path.md	1	v954-036356
v069_show1stperson_link.md	1	v954-036475
v704_duplicate_triage.md	1	v954-036761
v716_clas_bsgn.md	1	v954-036898
v719_b37d00.md	1	v954-036983
v721_text_draw_canon.md	17	v954-037072
v723_9slice_consumer.md	1	v954-037620
v724_font_table.md	2	v954-037646
v725_clas_hair_eyes.md	2	v954-037858
v726_race_strings.md	1	v954-038023
v733_disasm_index.md	1	v954-038422
v735_depth_and_fields.md	2	v954-038513
v737_wrap_stop_trim.md	2	v954-038699
v738_depth_apply.md	1	v954-038766
v739_render_reads.md	1	v954-038913
v741_branch_closure.md	1	v954-039093
v742_residuals.md	1	v954-039151
v744_e7c0_fidiv.md	2	v954-039223
v745b_partb_scope.md	1	v954-039314
v746b_xobse_ref.md	6	v954-039415
v748_input_fields.md	3	v954-039481
v749_input_names.md	1	v954-039531
v762_clamp_bounds.md	1	v954-040247
v076_data_relationship_map.md	5	v954-040565
v788_depth_parent.md	2	v954-041614
v789_canon_consistency.md	4	v954-041694
v792_menu_cmd_clicked.md	2	v954-041787
v798_xdefault.md	2	v954-042122
v800_user3_persistence.md	3	v954-042356
v083_col14_meaning.md	3	v954-042646
v863_ab_misc.md	2	v954-042799
v883_aj_vertical_cap.md	2	v954-043326
v886_am_font_face_persist.md	1	v954-043665
v900_longrun_book_pilot.md	1	v954-044406
v902_depth_census.md	1	v954-044507
v906_img_run_y.md	1	v954-044652
v090_b350d8_triangle.md	2	v954-045148
v917_hr_coverage.md	1	v954-045606
v918_pageturn_sound.md	1	v954-045662
v092_shader_renderer_bundle.md	1	v954-046561
v937_si_ctl.md	2	v954-047560
v940_skin_struct.md	2	v954-047962
v941_vertex_format.md	2	v954-048030
v946_pack_residual.md	1	v954-049093
v095_tree_map_owner.md	3	v954-049759
v961_v62_residuals4.md	1	v954-049947
v964_menu_field_slots_ruling.md	1	v954-050064
v965_94_owner_main_setfield_ruling.md	1	v954-050132
```

#### 所出不明（49,641 行）

個別再検証を実施していない行。優先対象かどうかで不足前提が異なる:

- 優先対象（docs/app/rust 参照または v9xx）: 命令列・実データの独立再読を未実施。外部 `decompiled.c`・probe 出力・実機ログ等の元前提を本監査では確認していない。
- 優先対象外: 機械抽出のみ。命令列・実データの独立再読を未実施。

優先対象ファイル別の未検証件数（confirmed/refuted 済みを除く行はすべて所出不明または失効疑い）:

```text
file	total	confirmed	refuted	unverifiable(所出不明)	unverifiable(失効疑い)
v075a_findings.md	51	0	0	51	0
v075b_findings.md	44	0	0	41	3
v121_gt_corrections.md	217	0	0	201	16
v129_shader_slot_residuals.md	166	0	0	165	1
v135_tree_residuals.md	107	0	0	103	4
v136_doc_append.md	41	0	0	41	0
v137_v80_global_residuals.md	112	0	0	112	0
v139_b17_table2_residuals.md	175	0	0	166	9
v158_slot_opcode_map.md	190	0	0	190	0
v159_renderer_residuals.md	167	0	0	163	4
v015_v20_v22_ledger_audit.md	57	0	0	56	1
v177_gt_slot_residuals2.md	125	0	0	117	8
v193b_opid29_supplement.md	215	0	0	209	6
v201_opcode_gt_residuals3.md	76	0	0	72	4
v204_process_residuals2.md	94	0	0	91	3
v205_havok_ini_naming.md	36	0	0	34	2
v218_ini_docs_bundle3.md	107	0	0	103	4
v221_opcode_gt_names8.md	97	0	0	91	6
v229_data_relationship_map.md	20	0	0	20	0
v230_relationship_residuals.md	26	0	0	26	0
v236_port_mgef_settings_residuals2.md	126	0	0	124	2
v242_opcode_gt_names11.md	287	0	0	281	6
v244_port_saveslot_residuals.md	103	0	0	97	6
v246_port_saveslot_residuals2.md	136	0	0	136	0
v248_port_saveslot_residuals3.md	198	0	0	197	1
v250_port_saveslot_residuals4.md	139	0	0	139	0
v251_process_havok_residuals11.md	108	0	0	108	0
v253_port_saveslot_residuals5.md	98	0	0	98	0
v254_process_havok_residuals12.md	111	0	0	109	2
v255a_object_lod_structure.md	88	0	0	88	0
v256_opcode_gt_names12.md	205	0	0	200	5
v257_opcode_gt_names13.md	166	0	0	159	7
v258a_object_lod_residuals.md	118	0	0	118	0
v258b_docs_re_exe_report_draft2.md	44	0	0	44	0
v259_process_havok_residuals13.md	150	0	0	143	7
v260_lod_matrix_consumer.md	112	0	0	111	1
v261_clas_service_flags.md	60	0	0	60	0
v262_barter_pricing.md	101	0	0	101	0
v263_video_settings_labels.md	34	0	0	34	0
v264_bundle_residuals.md	85	0	0	78	7
v265_opcode_gt_names14.md	236	0	0	223	13
v266_object_lod_residuals2.md	71	0	0	68	3
v267_process_havok_residuals14.md	123	0	0	115	8
v268_opcode_gt_names15.md	122	0	0	113	9
v269_lod_havok_bundle.md	112	0	0	105	7
v275_ui_residuals2.md	75	0	0	70	5
v281_slg_cleanup_bundle.md	57	0	0	52	5
v283_slg_model_tail_bundle.md	60	0	0	59	1
v284_v61_headless_relabel.md	9	0	0	9	0
v285_v72_b333c4_residuals.md	65	0	0	65	0
v286_v75_annotation_residuals.md	22	0	0	22	0
v287_v76_data_map_residuals.md	83	0	0	83	0
v288_misc_residuals.md	40	0	0	40	0
v289_extra_space_bundle.md	111	0	0	108	3
v291_getter_thunk_scope.md	39	0	0	38	1
v296_v283_v288_approval_materials.md	58	0	0	53	5
v297_changeflags_ledger_bundle.md	32	0	0	32	0
v298_ini_registration_bundle.md	26	0	0	26	0
v299_pending_mask_setter.md	22	0	0	20	2
v300_ini_three_layer_bundle.md	27	0	0	27	0
v301_micro_residuals_bundle.md	30	0	0	26	4
v302_array_index_domain.md	26	0	0	26	0
v303_ref_change_state_assessment.md	2	0	0	2	0
v304_ref_change_state_evidence.md	54	0	0	52	2
v305_ess_record_evidence.md	168	0	0	167	1
v306_warnings_path_evidence.md	110	0	0	106	4
v307_saveheader_residuals.md	130	0	0	127	3
v308_warnings_residuals.md	28	0	0	28	0
v309_saveheader_followup.md	222	0	0	217	5
v310_warnings_flush_residuals.md	121	0	0	120	1
v311_label_dispatch_crosscheck.md	143	0	0	133	10
v312_phase2_gate_verification.md	150	0	0	138	12
v313_save_ess_boundary_followup.md	236	0	0	224	12
v314_v310_residuals.md	100	0	0	97	3
v315_v312_residuals.md	123	0	0	115	8
v316_v313_residuals.md	274	0	0	267	7
v317_v315_residuals.md	203	0	0	199	4
v318_v314_residuals.md	85	0	0	78	7
v319_v317_static_residuals.md	190	0	0	184	6
v031_medt_deadcode.md	9	0	0	9	0
v320_ess_dynamic_phaseA.md	51	0	0	50	1
v321_v318_next_bundle_H.md	38	0	0	34	4
v322_v316_v320_next_bundle_I.md	23	0	0	22	1
v323_v319_residuals_ruling.md	164	0	0	154	10
v324_crash_rootcause.md	157	0	0	157	0
v325_v318_residuals.md	113	0	0	111	2
v326_v322_residuals.md	58	0	0	57	1
v327_v324_residuals_ruling.md	119	0	0	119	0
v328_ess_phaseB_ruling.md	115	0	0	112	3
v329_v323_residuals.md	33	0	0	31	2
v032_esm_efid_report.md	25	0	0	23	2
v330_v325_next_bundle_Q_ruling.md	29	0	0	28	1
v331_v327_residuals_ruling.md	26	0	0	26	0
v334_ess_next_bundle_T_ruling.md	21	0	0	21	0
v335_v317_stage2_static.md	31	0	0	29	2
v336_next_bundle_U_ruling.md	71	0	0	67	4
v337_v326_next_bundle_S_ruling.md	68	0	0	68	0
v338_plus_residuals_ruling.md	60	0	0	60	0
v339_ess_next_bundle_V_ruling.md	86	0	0	82	4
v340_v329_next_bundle_P2_ruling.md	37	0	0	35	2
v341_v337_v339_next_bundle_W_ruling.md	55	0	0	51	4
v342_bundle_Q2R2_ruling.md	22	0	0	20	2
v343_bundle_X_ruling.md	147	0	0	144	3
v344_bundle_Y_ruling.md	22	0	0	16	6
v345_bundle_Z_ruling.md	13	0	0	10	3
v346_bundle_AA_ruling.md	16	0	0	15	1
v347_bundle_BB_ruling.md	9	0	0	9	0
v348_n5b_recheck_ruling.md	20	0	0	20	0
v349_n5b_final_ruling.md	8	0	0	8	0
v350_n5b_load_ruling.md	83	0	0	83	0
v351_chargen_structure_survey.md	23	0	0	23	0
v354_v350_residuals_ruling.md	116	0	0	109	7
v355_r4_null_slot_ruling.md	64	0	0	64	0
v356_pass2_tail0_loadside_ruling.md	62	0	0	58	4
v357_named5_ruling.md	87	0	0	87	0
v358_bundle5_bss_nidx9_ruling.md	112	0	0	111	1
v359_gridcellarray_ruling.md	80	0	0	77	3
v035_mgef_code_report.md	71	0	0	70	1
v364_stats_credits_supply_ruling.md	64	0	0	62	2
v365_racesex_save_side_ruling.md	64	0	0	64	0
v366_credits_unlock_esc_ruling.md	43	0	0	43	0
v368_font_vertical_ruling.md	27	0	0	27	0
v369_race_playable_flag_ruling.md	45	0	0	45	0
v370_name_validation_ruling.md	36	8	0	26	2
v371_nif_resolve_ruling.md	45	0	0	45	0
v372_nif_resolve_residuals_ruling.md	56	0	0	56	0
v373_registry_identity_ruling.md	35	0	0	35	0
v381_s1_priority_ruling.md	28	0	0	28	0
v382_s3s4_weight_path_ruling.md	46	0	0	46	0
v389_setadd_ruling.md	25	0	0	25	0
v390_timeremap_ruling.md	40	0	0	40	0
v042_register_thresholds.md	32	0	0	32	0
v561_u5_done_button_ruling.md	27	0	0	27	0
v567_u2_page_order_ruling.md	27	0	0	26	1
v570_racenotify_dispatch_ruling.md	85	0	0	85	0
v057_settings_unified_spec.md	138	0	0	138	0
v058_ledger_generator_recovery.md	94	0	0	93	1
v598_u12_intro_movie_playback_ruling.md	63	0	0	63	0
v059_key_count_diff.md	90	0	0	89	1
v607_u_handoffA_movie_fit_geometry_ruling.md	25	0	0	25	0
v060_esm_only_keys.md	49	0	0	49	0
v610_racesexmenu_page_rows_ruling.md	41	0	0	41	0
v611_obng_crosscheck_ruling.md	65	0	0	65	0
v612_obvr_compendium_crosscheck_ruling.md	57	0	0	57	0
v613_v612_review_corrections_ruling.md	53	0	0	52	1
v615_builder_slot11_recount_projects_ruling.md	59	0	0	56	3
v061_headless_relabel.md	11	0	0	10	1
v623_user_handleclick_xmlids_nametable_ruling.md	68	0	0	68	0
v629_v628_1_pane_id_ruling.md	41	0	0	41	0
v062_v59_residuals.md	87	0	0	87	0
v631_v630_1_index_sources_94_readers_ruling.md	36	0	0	35	1
v632_pane_attribution_arg1_94_readers_ruling.md	24	0	0	22	2
v634_pane_names_global_ruling.md	103	0	0	103	0
v635_style_haircolor_ruling.md	68	0	0	68	0
v636_health_formula_ruling.md	11	0	0	11	0
v063_settings_vtable_attribution.md	141	0	0	136	5
v649_family_sites_constants_chain_ruling.md	15	0	0	15	0
v064_section7_remaining.md	121	0	0	121	0
v660_random_reset_eyes_race_ruling.md	47	0	0	45	2
v661_attribute_skill_rows.md	66	0	0	66	0
v662_toggle_slider_label_rect.md	75	0	0	75	0
v663_random_reset_impl_ruling.md	19	0	0	19	0
v664_label_color_and_scale.md	94	2	0	91	1
v666_hair_eye_apply_path.md	315	0	0	308	7
v668_skillsmenu_scope.md	62	0	0	60	2
v066_v68_findings.md	45	0	0	45	0
v670_hair_list_build.md	104	0	0	103	1
v672_scale_0439.md	23	0	0	23	0
v674_background_occlusion.md	16	0	0	16	0
v675_scaling_rule.md	104	0	0	104	0
v676_toggle_parts.md	31	0	0	31	0
v677_toggle_value_text.md	90	0	0	87	3
v067_v74_memory_api_findings.md	9	0	0	9	0
v681_rect_alpha_border.md	5	0	0	5	0
v684_slider_drag.md	49	0	0	49	0
v686_button_feedback.md	34	0	0	34	0
v687_skill_value_column.md	42	0	0	42	0
v690_disablefade_mouseover.md	81	0	0	81	0
v691_appearance_apply.md	78	0	0	76	2
v697_appearance_live_cancel.md	42	0	0	42	0
v069_show1stperson_link.md	225	0	0	224	1
v701_click_timing.md	60	0	0	60	0
v702_done_rect_marker_clip.md	1	0	0	1	0
v704_duplicate_triage.md	9	0	0	8	1
v706_button_long_on_crop.md	2	0	0	2	0
v708b_marker_hold_check.md	4	0	0	4	0
v710_marker_vs_rowheight.md	2	0	0	2	0
v714_attr_layout.md	15	0	0	15	0
v715_statsmenu_values.md	43	0	0	43	0
v716_clas_bsgn.md	31	0	0	30	1
v717_name_field.md	53	0	0	53	0
v718_label_indent.md	1	0	0	1	0
v719_b37d00.md	36	0	0	35	1
v720_player_fields.md	53	0	0	53	0
v721_text_draw_canon.md	409	0	0	392	17
v722_showmessage.md	139	0	0	139	0
v723_9slice_consumer.md	26	0	0	25	1
v724_font_table.md	212	0	0	210	2
v725_clas_hair_eyes.md	165	0	0	163	2
v726_race_strings.md	83	0	0	82	1
v727_loadingmenu.md	53	0	0	53	0
v729_random_reset.md	73	0	0	73	0
v072_global_b333c4_map.md	83	0	0	83	0
v733_disasm_index.md	28	0	0	27	1
v735_depth_and_fields.md	90	0	0	88	2
v736_wrap_split.md	96	0	0	96	0
v738_depth_apply.md	147	0	0	146	1
v740_fca_fcb.md	63	0	0	63	0
v741_branch_closure.md	58	0	0	57	1
v745a_d10_9slice_uv.md	41	0	0	41	0
v745b_partb_scope.md	57	0	0	56	1
v748_input_fields.md	50	0	0	47	3
v749_input_names.md	71	0	0	70	1
v750_bhk_legacy.md	7	0	0	7	0
v751_pressed_order.md	7	0	0	7	0
v752_class_cmp.md	104	0	0	104	0
v753_b39440_cmp.md	74	0	0	74	0
v754_derived_recalc.md	47	0	0	47	0
v755_9slice_uv.md	42	0	0	42	0
v756_pagenum.md	69	0	0	69	0
v757_fc_fca_readback.md	117	0	0	117	0
v758_pagecount.md	87	0	0	87	0
v759_frame_loop.md	91	0	0	91	0
v762_clamp_bounds.md	115	0	0	114	1
v763_update_order.md	59	0	0	59	0
v764_t235_patch.md	11	0	0	11	0
v765_bhk_cinfo_tail.md	10	0	0	10	0
v766_taskid_manual.md	7	0	0	7	0
v767_canvas_scale_impl.md	15	0	0	15	0
v768_lastwriter_cond.md	69	0	0	69	0
v769_name_unchanged.md	32	0	0	32	0
v076_data_relationship_map.md	100	0	0	95	5
v770_mag_null.md	9	0	0	9	0
v771_bhk_table.md	13	0	0	13	0
v772_research_gmst.md	2	0	0	2	0
v773_esm_gmst.md	383	0	0	383	0
v774_derived_family.md	57	0	0	57	0
v775_crop_consumer.md	78	0	0	78	0
v776_bsstreamheader.md	11	0	0	11	0
v777_xml_traits.md	16	0	0	16	0
v778_doc_code_divergence.md	20	0	0	20	0
v779_bhk_residuals.md	10	0	0	10	0
v780_gmst_cache.md	30	0	0	30	0
v781_text_residuals.md	67	0	0	67	0
v782_nif_scan_gap.md	32	0	0	32	0
v783_class_flag.md	77	0	0	77	0
v784_l2_runbook.md	11	0	0	11	0
v785_y_value.md	81	0	0	81	0
v786_tree_class.md	51	0	0	51	0
v787_gmst_mismatch.md	1	0	0	1	0
v788_depth_parent.md	80	0	0	78	2
v789_canon_consistency.md	13	0	0	9	4
v790_trait_consumer_paths.md	13	0	0	13	0
v791_click_line_repeat.md	67	0	0	67	0
v792_menu_cmd_clicked.md	80	0	0	78	2
v793_racesex_click.md	14	0	0	14	0
v794_menu_click_ids.md	55	0	0	55	0
v795_class_factory.md	129	0	0	129	0
v796_selectors.md	44	0	0	44	0
v797_user_traits.md	13	0	0	13	0
v798_xdefault.md	78	0	0	76	2
v799_clicked_writers.md	22	0	0	22	0
v079_absorbed_tracking.md	134	0	0	134	0
v800_user3_persistence.md	100	0	0	97	3
v080_partB_globals.md	55	0	0	55	0
v081_shader_ini_residual.md	135	0	0	135	0
v083_col14_meaning.md	65	0	0	62	3
v864_ac_ps3.md	20	0	0	20	0
v880_ag_book_select_set.md	28	0	0	28	0
v881_ah_book_flags_book_data_bits.md	61	0	0	61	0
v883_aj_vertical_cap.md	133	0	0	131	2
v888_ao_page_split.md	241	0	0	241	0
v889_ap_scissor_clip.md	114	0	0	114	0
v900_longrun_book_pilot.md	77	0	0	76	1
v901_img_census.md	24	0	0	24	0
v902_depth_census.md	4	0	0	3	1
v903_pages_baseline_split.md	12	0	0	12	0
v904_img_rules.md	104	9	1	94	0
v905_img_pixels.md	25	0	0	25	0
v906_img_run_y.md	214	0	0	213	1
v907_img_y_axis.md	123	0	0	123	0
v908_row_z_store.md	14	0	0	14	0
v909_elem_origin.md	145	0	0	145	0
v090_b350d8_triangle.md	121	0	0	119	2
v910_scroll_layout.md	112	0	0	112	0
v911_scroll_slider.md	96	0	0	96	0
v912_glyph_h_metrics.md	49	0	0	49	0
v913_scroll_textures.md	23	0	0	23	0
v914_scroll_traits.md	29	0	0	29	0
v915_book_mark.md	11	0	0	11	0
v916_dlc_img3.md	17	0	0	17	0
v917_hr_coverage.md	56	0	0	55	1
v918_pageturn_sound.md	50	0	0	49	1
v919_page_round.md	59	0	0	59	0
v920_book_outer_backlog.md	22	0	0	22	0
v921_scrollbar_9slice.md	9	0	0	9	0
v922_hr_consecutive_collapse.md	45	0	0	45	0
v923_analysis_gap.md	2	0	0	2	0
v924_npc_record_matrix.md	40	0	0	40	0
v925_race_beast.md	99	1	0	98	0
v926_biped_slots.md	171	19	0	152	0
v927_anim_struct.md	82	0	0	82	0
v928_facegen_struct.md	113	4	1	108	0
v929_bmdt_audit.md	99	19	0	80	0
v092_shader_renderer_bundle.md	300	0	0	299	1
v930_asset_refs.md	59	0	0	59	0
v931_achr_unread.md	180	0	0	180	0
v932_pack_struct.md	115	3	0	112	0
v933_crea_matrix.md	51	0	0	51	0
v934_bmdt_census.md	189	49	0	140	0
v935_si_bsa_order.md	24	0	0	24	0
v936_attach_nodes.md	81	0	0	81	0
v937_si_ctl.md	198	0	0	196	2
v938_egm_targets.md	14	4	0	10	0
v939_crea_tag_triage.md	74	0	0	74	0
v093_gmst_gt_residuals.md	116	0	0	116	0
v940_skin_struct.md	68	0	0	66	2
v941_vertex_format.md	81	0	0	79	2
v942_facegen_apply.md	118	0	0	118	0
v943_xesp_xrgd.md	215	6	0	209	0
v944_pack_states.md	425	3	2	420	0
v945_anim_groups.md	224	0	0	224	0
v946_pack_residual.md	275	0	0	274	1
v947_bsa_sticky_exe.md	25	0	0	25	0
v948_status_report.md	31	0	0	31	0
v949_ci_recovery_side_effects.md	24	0	0	24	0
v950_followup_303.md	24	0	0	24	0
v951_context_id_and_pixel.md	12	0	0	12	0
v952_corpus_prep_blockers.md	1	0	0	1	0
v955_duplicate_override_note.md	2	0	0	2	0
v956_dup_verification.md	5	0	0	5	0
v957_port_saveslot_residuals6.md	106	0	0	106	0
v958_sSpecialization_gmst_count.md	20	0	0	20	0
v959_gap_caller_winmain.md	27	0	0	27	0
v095_tree_map_owner.md	145	0	0	142	3
v960_crt_init_table_walker.md	43	0	0	43	0
v961_v62_residuals4.md	91	0	0	90	1
v962_tail_payload_bundle.md	20	0	0	20	0
v963_wrapper_ledger_ruling.md	6	0	0	6	0
v964_menu_field_slots_ruling.md	68	0	0	67	1
v965_94_owner_main_setfield_ruling.md	52	0	0	51	1
v966_generic_entity_idx21_ruling.md	23	0	0	23	0
v967_menu_slot_usage_order_ruling.md	68	0	0	68	0
v096_gap_instances_crosscheck.md	139	0	0	139	0
```

- 優先対象外（433 ファイル / 24449 行）は全件 unverifiable（内訳: 所出不明 23924, 失効疑い 521）。行単位の全文は `v954_claim_audit.tsv` を参照。

### confirmed（127 件、再検証済み）

| id | file:line | 主張（抜粋） | 根拠（実命令・実データ） |
|---|---|---|---|
| v954-021782 | `v370_name_validation_ruling.md:28` | 5CCA7F: mov byte [esp+0x16], 1        ; ★フラグ初期化=1（push直後＝基準esp+0x12） | objdump 0x5cca7f c6 44 24 16 01 mov byte [esp+0x16],1 |
| v954-021783 | `v370_name_validation_ruling.md:30` | 5CCA86: call 0x588C10                 ; get 0xFDE 文字列 | objdump 0x5cca86 e8 85 c1 fb ff call 0x588c10 |
| v954-021784 | `v370_name_validation_ruling.md:32` | 5CCA9B: je 0x5CCADF      ; ★空文字 → ループを飛ばして strcmp/flag 検査へ | objdump 0x5cca9b 74 42 je 0x5ccadf |
| v954-021786 | `v370_name_validation_ruling.md:34` | 5CCAAD: cmp byte [eax+edi], 0x20 | objdump 0x5ccaad 80 3c 38 20 cmp byte [eax+edi*1],0x20 |
| v954-021787 | `v370_name_validation_ruling.md:35` | 5CCAB1: je  0x5CCAB7                ; スペース → store スキップ | objdump 0x5ccab1 74 04 je 0x5ccab7 |
| v954-021788 | `v370_name_validation_ruling.md:36` | 5CCAB3: mov byte [esp+0x12], bl     ; ★非スペース発見 → フラグ=0 (bl=0) | objdump 0x5ccab3 88 5c 24 12 mov byte [esp+0x12],bl |
| v954-021789 | `v370_name_validation_ruling.md:38` | 5CCADF: edi=[0xB39440]; strcmp(name, edi); test eax,eax; je 0x5CCBB7  ; ★一致=エラー | 例外: ブロック 0x5ccadf 内の実命令は 0x5ccae2 mov edi,[0xb39440]、0x5ccaf4 call 0x98539f(strcmp)、0x5ccafc test eax,eax、0x5ccafe je 0x5ccbb7。ブロック起点表記として意味列は一致。 |
| v954-021790 | `v370_name_validation_ruling.md:39` | 5CCB04: cmp byte [esp+0x12], bl(0); jne 0x5CCBB7 ; ★フラグ1残存(=非スペース無し) → エラー | objdump 0x5ccb04 38 5c 24 12 cmp byte [esp+0x12],bl; 0x5ccb08 jne 0x5ccbb7 |
| v954-034079 | `v664_label_color_and_scale.md:40` | 00582029  d9059800a400   fld dword ptr [0xa40098]   ; = 255.0f | objdump 0x582029; exe .rdata 0xa40098 |
| v954-034089 | `v664_label_color_and_scale.md:52` | - `0xA40098` = `00007f43` = **255.0f**。→ 既定は `red=green=blue=alpha=255.0`（不透明の白）。 | exe file offset 0x62f200+0x40098? -> .rdata VA 0xa40098 |
| v954-044523 | `v904_img_rules.md:14` | 0x57834b  "WIDTH"  → 0x98629e(("%i"), 値, &[esp+0xe0])   画像幅を数値化 | objdump 0x57834b push 0xa68ae8("WIDTH"); 0x578351 call 0x98262d; 0x57836f call 0x98629e("%i" @0xa300d4) |
| v954-044524 | `v904_img_rules.md:15` | 0x57837c  "HEIGHT" → 0x98629e(("%i"), 値, &[esp+0xe4])   画像高を数値化 | objdump 0x57837c push 0xa68ae0("HEIGHT"); 0x578382 call 0x98262d; 0x5783a0 call 0x98629e("%i" @0xa300d4) |
| v954-044526 | `v904_img_rules.md:17` | 0x5783b1  cmp BYTE [esp+0x13],bl / je                    フラグ時のみ画像ランを生成 | objdump 0x5783b1 cmp byte [esp+0x13],bl; 0x5783b5 je 0x5783fc |
| v954-044527 | `v904_img_rules.md:18` | 0x5783d3  call 0x577060                                 画像ラン生成 | objdump 0x5783d3 e8 88 ec ff ff call 0x577060 |
| v954-044528 | `v904_img_rules.md:19` | 0x5783dd  call 0x577b40                                 ランをページへ追加 | objdump 0x5783dd e8 5e f7 ff ff call 0x577b40 |
| v954-044529 | `v904_img_rules.md:20` | 0x577943  add eax,[ebx+0x20]                             ★ ランの高さを加算 | objdump 0x577943 03 43 20 add eax,[ebx+0x20] |
| v954-044530 | `v904_img_rules.md:21` | 0x577946  cmp eax,[edi+0x1c] (680) / jle                 ★ 同じ 680 判定 | objdump 0x577946 3b 47 1c cmp eax,[edi+0x1c]; 0x577949 7e 51 jle 0x57799c |
| v954-044539 | `v904_img_rules.md:77` | 0x577943  add eax,[ebx+0x20]   ; ページ判定は +0x18 と +0x20 の両方を加算 | objdump 0x577943 03 43 20 add eax,[ebx+0x20] |
| v954-044540 | `v904_img_rules.md:78` | 0x577946  cmp eax,[edi+0x1c]   ; 680 | objdump 0x577946 3b 47 1c cmp eax,[edi+0x1c]; 0x577949 7e 51 jle 0x57799c |
| v954-045998 | `v925_race_beast.md:22` | - トップレベル GRUP を再帰走査: レコード総数 1,167,017、`RACE` 15 件。RACE 15/15 はフラグ `0x00000000`（無圧縮）。既存 `docs/evidence/esm_d... | 独立 ESM 走査 (records 1167016, compressed 41789, RACE 15) |
| v954-046105 | `v926_biped_slots.md:28` | `0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`、ループ終端 `0x5244c0: cmp esi,0x10`（`esi=0..15`）で参照される [確定(命令)]。 | objdump 0x524493, 0x5244bd, 0x5244c0 |
| v954-046106 | `v926_biped_slots.md:29` | `0x47ac0b: cmp esi,0xb06588` は直前の 5 要素リスト `0xb06574` の終端比較 [確定(命令)]。 | objdump 0x47ac08, 0x47ac0b |
| v954-046108 | `v926_biped_slots.md:34` | 0      0xb06588   0xa3cc08   0xa3cc08    Head           0x0001 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046109 | `v926_biped_slots.md:35` | 1      0xb0658c   0xa3cc00   0xa3cc00    Hair           0x0002 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046110 | `v926_biped_slots.md:36` | 2      0xb06590   0xa3cbf4   0xa3cbf4    UpperBody      0x0004 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046111 | `v926_biped_slots.md:37` | 3      0xb06594   0xa3cbe8   0xa3cbe8    LowerBody      0x0008 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046112 | `v926_biped_slots.md:38` | 4      0xb06598   0xa3cbe0   0xa3cbe0    Hand           0x0010 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046113 | `v926_biped_slots.md:39` | 5      0xb0659c   0xa3cbd8   0xa3cbd8    Foot           0x0020 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046114 | `v926_biped_slots.md:40` | 6      0xb065a0   0xa3cbcc   0xa3cbcc    RightRing      0x0040 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046115 | `v926_biped_slots.md:41` | 7      0xb065a4   0xa3cbc0   0xa3cbc0    LeftRing       0x0080 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046116 | `v926_biped_slots.md:42` | 8      0xb065a8   0xa3cbb8   0xa3cbb8    Amulet         0x0100 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046117 | `v926_biped_slots.md:43` | 9      0xb065ac   0xa348dc   0xa348dc    Weapon         0x0200 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046118 | `v926_biped_slots.md:44` | 10     0xb065b0   0xa3cc24   0xa3cc24    BackWeapon     0x0400 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046119 | `v926_biped_slots.md:45` | 11     0xb065b4   0xa3cc18   0xa3cc18    SideWeapon     0x0800 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046120 | `v926_biped_slots.md:46` | 12     0xb065b8   0xa3cc10   0xa3cc10    Quiver         0x1000 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046121 | `v926_biped_slots.md:47` | 13     0xb065bc   0xa33bfc   0xa33bfc    Shield         0x2000 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046122 | `v926_biped_slots.md:48` | 14     0xb065c0   0xa3cab8   0xa3cab8    Torch          0x4000 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046123 | `v926_biped_slots.md:49` | 15     0xb065c4   0xa3cbb0   0xa3cbb0    Tail           0x8000 | exe .data 0xb06588: pointers -> .rdata strings Head..Tail |
| v954-046129 | `v926_biped_slots.md:68` | 0xb06574 value:    2    3    4    5    15 | exe file offset 0x705188 系; struct.unpack 0xb06574 |
| v954-046358 | `v928_facegen_struct.md:68` | - FGGA → `NPC+0x120`（index 12 × 24 B）。比較 `0x527f1e`、`ecx=0, edx=1` で `0x5283e1`。 | objdump 0x527f1e cmp eax,0x41474746; xor ecx; mov edx,1; jmp 0x5283e1 (index 12) |
| v954-046359 | `v928_facegen_struct.md:69` | - FGTS → `NPC+0x138`（index 13 × 24 B）。比較 `0x52839f` → `0x5283da ecx=1, edx=0` → `0x5283e1`。 | objdump 0x52839f cmp eax,0x53544746; je 0x5283da (ecx=1, edx=0); 0x5283e1 (index 13) |
| v954-046360 | `v928_facegen_struct.md:70` | - FNAM → `NPC+0x1e0`（2 B）。`0x52829c cmp [ebx+0x254],2`（payload 長 >=2）→ `0x5282a9 lea ecx,[esi+0x1e0]` → `0x... | objdump 0x52829c cmp [ebx+0x254],2; 0x5282a9 lea ecx,[esi+0x1e0]; call 0x4510f0 |
| v954-046361 | `v928_facegen_struct.md:71` | - 3 配列を読み終えた直後 `0x528480 lea eax,[esi+0x168]; push eax; 0x528487 lea ecx,[esi+0x108]; push ecx; call 0x5528... | objdump 0x528480 lea eax,[esi+0x168]; 0x528486 push eax; 0x528487 lea ecx,[esi+0x108]; 0x52848d push ecx; 0x52848e call 0x5528f0 |
| v954-046473 | `v929_bmdt_audit.md:54` | 0    0xb06588   0xa3cc08  Head         0x0001 | exe .data 0xb06588 (file 0x705188) |
| v954-046474 | `v929_bmdt_audit.md:55` | 1    0xb0658c   0xa3cc00  Hair         0x0002 | exe .data 0xb06588 (file 0x705188) |
| v954-046475 | `v929_bmdt_audit.md:56` | 2    0xb06590   0xa3cbf4  UpperBody    0x0004 | exe .data 0xb06588 (file 0x705188) |
| v954-046476 | `v929_bmdt_audit.md:57` | 3    0xb06594   0xa3cbe8  LowerBody    0x0008 | exe .data 0xb06588 (file 0x705188) |
| v954-046477 | `v929_bmdt_audit.md:58` | 4    0xb06598   0xa3cbe0  Hand         0x0010 | exe .data 0xb06588 (file 0x705188) |
| v954-046478 | `v929_bmdt_audit.md:59` | 5    0xb0659c   0xa3cbd8  Foot         0x0020 | exe .data 0xb06588 (file 0x705188) |
| v954-046479 | `v929_bmdt_audit.md:60` | 6    0xb065a0   0xa3cbcc  RightRing    0x0040 | exe .data 0xb06588 (file 0x705188) |
| v954-046480 | `v929_bmdt_audit.md:61` | 7    0xb065a4   0xa3cbc0  LeftRing     0x0080 | exe .data 0xb06588 (file 0x705188) |
| v954-046481 | `v929_bmdt_audit.md:62` | 8    0xb065a8   0xa3cbb8  Amulet       0x0100 | exe .data 0xb06588 (file 0x705188) |
| v954-046482 | `v929_bmdt_audit.md:63` | 9    0xb065ac   0xa348dc  Weapon       0x0200 | exe .data 0xb06588 (file 0x705188) |
| v954-046483 | `v929_bmdt_audit.md:64` | 10   0xb065b0   0xa3cc24  BackWeapon   0x0400 | exe .data 0xb06588 (file 0x705188) |
| v954-046484 | `v929_bmdt_audit.md:65` | 11   0xb065b4   0xa3cc18  SideWeapon   0x0800 | exe .data 0xb06588 (file 0x705188) |
| v954-046485 | `v929_bmdt_audit.md:66` | 12   0xb065b8   0xa3cc10  Quiver       0x1000 | exe .data 0xb06588 (file 0x705188) |
| v954-046486 | `v929_bmdt_audit.md:67` | 13   0xb065bc   0xa33bfc  Shield       0x2000 | exe .data 0xb06588 (file 0x705188) |
| v954-046487 | `v929_bmdt_audit.md:68` | 14   0xb065c0   0xa3cab8  Torch        0x4000 | exe .data 0xb06588 (file 0x705188) |
| v954-046488 | `v929_bmdt_audit.md:69` | 15   0xb065c4   0xa3cbb0  Tail         0x8000 | exe .data 0xb06588 (file 0x705188) |
| v954-046489 | `v929_bmdt_audit.md:72` | - `0xb06574`（body local→global）: `[2, 3, 4, 5, 15]`、`0xb065c8`: `[0, 0, -1, -1, -1, -1, 1, 2, -1, 3, 4, 5, ... | exe .data 0xb06574 / 0xb065c8 |
| v954-046490 | `v929_bmdt_audit.md:73` | - EXE のビット判定 `FUN_00468ff0`（`0x468ff0`、`objdump_text.txt:150980-150996`）: `0x46900c: movzx eax,WORD PTR [ea... | objdump 0x46900c..0x469019 |
| v954-046491 | `v929_bmdt_audit.md:74` | - 名前表とビット位置の結合は `0x524280` 側: `0x524493: mov ecx,DWORD PTR [esi*4+0xb06588]`（`objdump_text.txt:427864`）、ループ... | objdump 0x524493, 0x5244bd, 0x5244c0 |
| v954-047102 | `v932_pack_struct.md:38` | - exe 側ローダ `0x566530` のタグ分岐（命令実測）: `cmp eax,0x54444c50`(PLDT)→`0x5666bb`、`0x41445443`(CTDA)→`0x566763`、`0x4... | objdump 0x566560..0x56678f |
| v954-047104 | `v932_pack_struct.md:44` | - 8B: `[edi+0x254]` が 8 のとき `0x5665fc` で 8B 読み込み → `0x566609 mov ecx,[ebp-0x1c]`（=raw+0 の u32）を `[esi+0x1c]... | objdump 0x5665f4..0x56661b |
| v954-047105 | `v932_pack_struct.md:45` | - 4B: `0x5665c4` で 4B 読み込み → `0x5665d7 movzx ecx,word [ebp-0x14]`（=raw+0 の u16）を `[esi+0x1c]` へ（上位 16bit は ... | objdump 0x5665b9..0x5665e5 |
| v954-047268 | `v934_bmdt_census.md:22` | - レコードフラグは ARMO `0x0` 973 / `0x400` 23、CLOT `0x0` 570 / `0x400` 34。`0x400` はクエストアイテム [確定(命令)]。 | 独立 ESM 走査 (1167016 records, 41789 compressed) |
| v954-047269 | `v934_bmdt_census.md:23` | - 16 要素表 `0xb06588` を EXE の `.data`（file offset `0x705188`）から直接読み直し、v926 の 16 要素と一致した [確定(命令)]: | exe .data 0xb06588 |
| v954-047270 | `v934_bmdt_census.md:27` | 0   0xb06588   0xa3cc08  Head         0x0001 | exe .data 0xb06588 (file 0x705188) |
| v954-047271 | `v934_bmdt_census.md:28` | 1   0xb0658c   0xa3cc00  Hair         0x0002 | exe .data 0xb06588 (file 0x705188) |
| v954-047272 | `v934_bmdt_census.md:29` | 2   0xb06590   0xa3cbf4  UpperBody    0x0004 | exe .data 0xb06588 (file 0x705188) |
| v954-047273 | `v934_bmdt_census.md:30` | 3   0xb06594   0xa3cbe8  LowerBody    0x0008 | exe .data 0xb06588 (file 0x705188) |
| v954-047274 | `v934_bmdt_census.md:31` | 4   0xb06598   0xa3cbe0  Hand         0x0010 | exe .data 0xb06588 (file 0x705188) |
| v954-047275 | `v934_bmdt_census.md:32` | 5   0xb0659c   0xa3cbd8  Foot         0x0020 | exe .data 0xb06588 (file 0x705188) |
| v954-047276 | `v934_bmdt_census.md:33` | 6   0xb065a0   0xa3cbcc  RightRing    0x0040 | exe .data 0xb06588 (file 0x705188) |
| v954-047277 | `v934_bmdt_census.md:34` | 7   0xb065a4   0xa3cbc0  LeftRing     0x0080 | exe .data 0xb06588 (file 0x705188) |
| v954-047278 | `v934_bmdt_census.md:35` | 8   0xb065a8   0xa3cbb8  Amulet       0x0100 | exe .data 0xb06588 (file 0x705188) |
| v954-047279 | `v934_bmdt_census.md:36` | 9   0xb065ac   0xa348dc  Weapon       0x0200 | exe .data 0xb06588 (file 0x705188) |
| v954-047280 | `v934_bmdt_census.md:37` | 10  0xb065b0   0xa3cc24  BackWeapon   0x0400 | exe .data 0xb06588 (file 0x705188) |
| v954-047281 | `v934_bmdt_census.md:38` | 11  0xb065b4   0xa3cc18  SideWeapon   0x0800 | exe .data 0xb06588 (file 0x705188) |
| v954-047282 | `v934_bmdt_census.md:39` | 12  0xb065b8   0xa3cc10  Quiver       0x1000 | exe .data 0xb06588 (file 0x705188) |
| v954-047283 | `v934_bmdt_census.md:40` | 13  0xb065bc   0xa33bfc  Shield       0x2000 | exe .data 0xb06588 (file 0x705188) |
| v954-047284 | `v934_bmdt_census.md:41` | 14  0xb065c0   0xa3cab8  Torch        0x4000 | exe .data 0xb06588 (file 0x705188) |
| v954-047285 | `v934_bmdt_census.md:42` | 15  0xb065c4   0xa3cbb0  Tail         0x8000 | exe .data 0xb06588 (file 0x705188) |
| v954-047286 | `v934_bmdt_census.md:53` | 0x0002  171 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047287 | `v934_bmdt_census.md:54` | 0x0003   42 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047288 | `v934_bmdt_census.md:55` | 0x0004  152 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047289 | `v934_bmdt_census.md:56` | 0x0008  119 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047290 | `v934_bmdt_census.md:57` | 0x000C    7 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047291 | `v934_bmdt_census.md:58` | 0x0010  135 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047292 | `v934_bmdt_census.md:59` | 0x0020  119 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047293 | `v934_bmdt_census.md:60` | 0x003C   36 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047294 | `v934_bmdt_census.md:61` | 0x003D    7 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047295 | `v934_bmdt_census.md:62` | 0x0100    1 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047296 | `v934_bmdt_census.md:63` | 0x2000  205 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047297 | `v934_bmdt_census.md:64` | 0x8004    1 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047298 | `v934_bmdt_census.md:65` | 0xA000    1 | 独立 ESM 走査: ARMO 996 件 BMDT 4B 全数 |
| v954-047299 | `v934_bmdt_census.md:73` | 0x0002   21 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047300 | `v934_bmdt_census.md:74` | 0x0003    1 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047301 | `v934_bmdt_census.md:75` | 0x0004   51 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047302 | `v934_bmdt_census.md:76` | 0x0008   32 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047303 | `v934_bmdt_census.md:77` | 0x000C   64 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047304 | `v934_bmdt_census.md:78` | 0x0010    3 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047305 | `v934_bmdt_census.md:79` | 0x0014    2 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047306 | `v934_bmdt_census.md:80` | 0x001C    2 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047307 | `v934_bmdt_census.md:81` | 0x0020   30 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047308 | `v934_bmdt_census.md:82` | 0x002C    2 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047309 | `v934_bmdt_census.md:83` | 0x003C   27 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047310 | `v934_bmdt_census.md:84` | 0x0040  217 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047311 | `v934_bmdt_census.md:85` | 0x007C    2 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047312 | `v934_bmdt_census.md:86` | 0x0080   43 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047313 | `v934_bmdt_census.md:87` | 0x00C0    1 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047314 | `v934_bmdt_census.md:88` | 0x0100  106 | 独立 ESM 走査: CLOT 604 件 BMDT 4B 全数 |
| v954-047330 | `v934_bmdt_census.md:111` | 15  0x8000 Tail               2               0           0                0 | 独立 ESM 走査: ARMO Tail 2 件 |
| v954-047331 | `v934_bmdt_census.md:115` | - **bit0 Head の単一ビットレコードは ARMO/CLOT とも 0 件**。ARMO の Head 49 件は `0x0003`（Head+Hair、42 件）と `0x003D`（Head+Uppe... | 独立 ESM 走査 low16 分布 |
| v954-047759 | `v938_egm_targets.md:77` | - `FUN_0054feb0 @ 0x54feb0`（`.egm`）: 入力パスをコピーし `strrchr(path, '.')` で最後の `.` を切り、`sprintf("%s.egm")`。命令: `0... | objdump 0x54ff20 push 0xa64764; 0x54ff21? 0xa64764="%s.egm"; 0x54ff29 call 0x98208b |
| v954-047760 | `v938_egm_targets.md:78` | - `FUN_0054ff60 @ 0x54ff60`（`.nif`）: 同型で `0x54ffd0 push 0xa6476c`（`"%s.nif"` @ `0xa6476c`）。decompiled `:249... | objdump 0x54ffd0 push 0xa6476c; 0xa6476c="%s.nif" |
| v954-047761 | `v938_egm_targets.md:79` | - `FUN_00550010 @ 0x550010`（`.tri`）: `0x550080 push 0xa64774`（`"%s.tri"` @ `0xa64774`）。decompiled `:249680-... | objdump 0x550080 push 0xa64774; 0xa64774="%s.tri" |
| v954-047762 | `v938_egm_targets.md:80` | - `FUN_005500c0 @ 0x5500c0`（`.egt`）: `0x550130 push 0xa6477c`（`"%s.egt"` @ `0xa6477c`）。decompiled `:249715-... | objdump 0x550130 push 0xa6477c; 0xa6477c="%s.egt" |
| v954-048233 | `v943_xesp_xrgd.md:42` | 425fc8: 3d 58 45 53 50        cmp    eax,0x50534558              ; XESP | objdump 0x425fc8: 3d 58 45 53 50 cmp eax,0x50534558 |
| v954-048234 | `v943_xesp_xrgd.md:43` | 425fcd: 0f 84 f3 00 00 00     je     0x4260c6 | objdump 0x425fcd: 0f 84 f3 00 00 00 je 0x4260c6 |
| v954-048247 | `v943_xesp_xrgd.md:67` | 42038b: 8a 4c 24 04           mov    cl,BYTE PTR [esp+0x4]       ; dword1 の最下位 byte のみ | objdump 0x42038b: 8a 4c 24 04 mov cl,[esp+0x4] |
| v954-048248 | `v943_xesp_xrgd.md:68` | 42038f: 88 48 10              mov    BYTE PTR [eax+0x10],cl | objdump 0x42038f: 88 48 10 mov [eax+0x10],cl |
| v954-048300 | `v943_xesp_xrgd.md:170` | byte4 (flags byte) values: {'0x0': 8036, '0x1': 1625} | 独立 ESM 走査: XESP 9661 件 (REFR 9157/ACRE 146/ACHR 358), bit0 1625 |
| v954-048302 | `v943_xesp_xrgd.md:175` | dword1 == 0x00000000: 5116 / dword1 == 0x00000001: 989 | 独立 ESM 走査 XESP dword1 分布 |
| v954-048450 | `v944_pack_states.md:37` | - `0x655e95: ... push 0x5`（`0x655e9f`、関数 `0x655bf0` 内） | objdump 0x655e95..0x655ea4 |
| v954-048451 | `v944_pack_states.md:38` | - `0x655ea9: ... push 0x5`（`0x655eb3`、関数 `0x655bf0` 内） | objdump 0x655ea9..0x655eb8 |
| v954-048692 | `v944_pack_states.md:443` | 655e9f: push 0x5                  ; state 5 (対象 process) | objdump 0x655e9f |

## 陰性対照

- 既知の撤回 3 件は「失効疑い」に入らず、いずれも refuted/矛盾 に判定:
  - v954-024002 `v423_node_layout_ruling.md:16`: verdict=refuted, cat=矛盾（0x6C0B80/0x6C0BF0/0x6C1FC0 virtual setter）
  - v954-024360 `v435_record_layout_ruling.md:26`: verdict=refuted, cat=矛盾（FUN_0040d4d0 console handler）
  - v954-024773 `v444_case_index_ruling.md:18`: verdict=refuted, cat=矛盾（FUN_0056a3b0 jump table なし）
- 既知の正しい主張 3 件は「矛盾」に入らず confirmed:
  - v954-046105 `v926_biped_slots.md:28`: verdict=confirmed, cat=一致
  - v954-048247 `v943_xesp_xrgd.md:67`: verdict=confirmed, cat=一致
  - v954-047270 `v934_bmdt_census.md:27`: verdict=confirmed, cat=一致

## 停止条件

- 同一主張で confirmed と refuted の両立: なし。
- 対象アドレスが objdump_text.txt と exe で食い違い: なし（確認した範囲で byte 列一致。例 0x42038b の objdump は 8a 4c 24 04）。誤りは objdump ではなく v*.md 側のアドレス記載ずれとして refuted にした。
- 1 主張の検証に 30 分超: なし。

## 未確認

- unverifiable 50,622 行の個別再検証は未実施（うち優先対象の機械抽出は TSV の file/line から追跡可能）。
- ESM の一部の親 FormID 解決型・実機ログ・decompiled.c 依存の主張は本監査の入力外。
- 抽出は行単位で、1 行に複数主張が混在する場合は 1 行として扱った（判定も行単位）。



## 付記（2026-12-18 整備列）: アドレス不成立 5 件の app/ 依存確認

- 対象 5 件のアドレス群（大小無視）: `0x57815a` / `0x578160`（v904/v891）、`0x5283f7` / `0x5283fa`（v928）、`0x655011` / `0x655e9f` / `0x655eb3` / `0x655009` / `0x655e95` / `0x655ea9`（v944）。
- 確認コマンド: `rg -i -n '57815a|578160|5283f7|5283fa|655011|655e9f|655eb3|655009|655e95|655ea9' app/ rust/` → ヒット 0。`rg -i -l '0x...' app/` → 0 ファイル。
- 判定: `app/` のコードは当該アドレスに依存していない。実装バグの起票は不要。監査記録のみで閉じる（[確定(命令)]）。
