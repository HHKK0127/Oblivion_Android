id: v968
title: 独立結論 2 件以上の corpus ファイル一覧（§1.3 multiclaim 入力・4 件以上で停止）
claim: 独立結論が 2 つ以上の corpus ファイルは 621 件、うち 4 主張以上は 595 件であり §1.3 の停止条件に該当する
status: confirmed
kind: 記録
targets: none
evidence: 本文参照
created: 2026-12-18
split: none

# v968 — multiclaim 一覧（§1.1 step 3 / §1.3 入力）

- 計測日: 2026-12-18。対象: `tmp/re/v*.md` と `xNNN_*` の corpus 791 件（v954 監査・本ファイルを除く）。
- 方法: 本文（front-matter 除く）の確定系マーカー `[確定(...)]` / `【確定...】` / `[部分確定]` 等の出現数 `markers` と、`##`〜`####` 見出し区間のうちマーカーを含む区間数 `sections` を機械計数。独立した結論 2 件以上を `markers >= 2` で一覧化。
- **§1.3 停止条件該当**: 4 主張以上のファイルが `595` 件（markers>=4 または sections>=4）。§1.3（1 ファイル 1 主張への分割）はこの一覧を出して停止した。分割は行っていない（元ファイル削除・superseded 付与なし）。
- 内訳: 一覧 621 件 / markers>=4 595 件 / sections>=4 345 件 / markers 上位は `v316_v313_residuals.md` (168) 等。

## 一覧（markers 降順）

| file | id | markers | sections | 4+ (停止条件) |
|---|---|---:|---:|---|
| `tmp/re/v316_v313_residuals.md` | v316 | 168 | 15 | YES |
| `tmp/re/v721_text_draw_canon.md` | v721 | 141 | 49 | YES |
| `tmp/re/v313_save_ess_boundary_followup.md` | v313 | 118 | 16 | YES |
| `tmp/re/v910_scroll_layout.md` | v910 | 110 | 23 | YES |
| `tmp/re/v311_label_dispatch_crosscheck.md` | v311 | 94 | 8 | YES |
| `tmp/re/v317_v315_residuals.md` | v317 | 93 | 16 | YES |
| `tmp/re/v863_ab_misc.md` | v863 | 92 | 19 | YES |
| `tmp/re/v309_saveheader_followup.md` | v309 | 92 | 15 | YES |
| `tmp/re/v939_crea_tag_triage.md` | v939 | 88 | 10 | YES |
| `tmp/re/v129_shader_slot_residuals.md` | v129 | 85 | 26 | YES |
| `tmp/re/v942_facegen_apply.md` | v942 | 83 | 17 | YES |
| `tmp/re/v933_crea_matrix.md` | v933 | 82 | 13 | YES |
| `tmp/re/v159_renderer_residuals.md` | v159 | 80 | 17 | YES |
| `tmp/re/v319_v317_static_residuals.md` | v319 | 79 | 11 | YES |
| `tmp/re/v314_v310_residuals.md` | v314 | 76 | 6 | YES |
| `tmp/re/v312_phase2_gate_verification.md` | v312 | 74 | 17 | YES |
| `tmp/re/v927_anim_struct.md` | v927 | 70 | 10 | YES |
| `tmp/re/v327_v324_residuals_ruling.md` | v327 | 69 | 19 | YES |
| `tmp/re/v666_hair_eye_apply_path.md` | v666 | 66 | 30 | YES |
| `tmp/re/v323_v319_residuals_ruling.md` | v323 | 66 | 14 | YES |
| `tmp/re/v926_biped_slots.md` | v926 | 64 | 20 | YES |
| `tmp/re/v670_hair_list_build.md` | v670 | 60 | 10 | YES |
| `tmp/re/v943_xesp_xrgd.md` | v943 | 59 | 16 | YES |
| `tmp/re/v315_v312_residuals.md` | v315 | 59 | 13 | YES |
| `tmp/re/v911_scroll_slider.md` | v911 | 55 | 20 | YES |
| `tmp/re/v318_v314_residuals.md` | v318 | 54 | 8 | YES |
| `tmp/re/v677_toggle_value_text.md` | v677 | 51 | 10 | YES |
| `tmp/re/v679_wrap_rules.md` | v679 | 49 | 23 | YES |
| `tmp/re/v185_gameplay_residuals56.md` | v185 | 49 | 18 | YES |
| `tmp/re/v325_v318_residuals.md` | v325 | 49 | 11 | YES |
| `tmp/re/v729_random_reset.md` | v729 | 48 | 12 | YES |
| `tmp/re/v934_bmdt_census.md` | v934 | 48 | 11 | YES |
| `tmp/re/v310_warnings_flush_residuals.md` | v310 | 48 | 7 | YES |
| `tmp/re/v749_input_names.md` | v749 | 48 | 7 | YES |
| `tmp/re/v940_skin_struct.md` | v940 | 47 | 18 | YES |
| `tmp/re/v945_anim_groups.md` | v945 | 47 | 11 | YES |
| `tmp/re/v203_esm_alarm_residuals2.md` | v203 | 46 | 8 | YES |
| `tmp/re/v924_npc_record_matrix.md` | v924 | 45 | 14 | YES |
| `tmp/re/v683_mouseover_any.md` | v683 | 45 | 11 | YES |
| `tmp/re/v936_attach_nodes.md` | v936 | 44 | 13 | YES |
| `tmp/re/v690_disablefade_mouseover.md` | v690 | 44 | 12 | YES |
| `tmp/re/v320_ess_dynamic_phaseA.md` | v320 | 44 | 8 | YES |
| `tmp/re/v745a_d10_9slice_uv.md` | v745a | 43 | 14 | YES |
| `tmp/re/v368_font_vertical_ruling.md` | v368 | 43 | 7 | YES |
| `tmp/re/v191_engine_gameplay_residuals.md` | v191 | 42 | 18 | YES |
| `tmp/re/v173_small_residuals2.md` | v173 | 42 | 14 | YES |
| `tmp/re/v343_bundle_X_ruling.md` | v343 | 42 | 10 | YES |
| `tmp/re/v691_appearance_apply.md` | v691 | 42 | 10 | YES |
| `tmp/re/v328_ess_phaseB_ruling.md` | v328 | 42 | 6 | YES |
| `tmp/re/v800_user3_persistence.md` | v800 | 41 | 18 | YES |
| `tmp/re/v363_racesex_cancel_exit_ruling.md` | v363 | 41 | 15 | YES |
| `tmp/re/v937_si_ctl.md` | v937 | 41 | 14 | YES |
| `tmp/re/v941_vertex_format.md` | v941 | 41 | 14 | YES |
| `tmp/re/v405_storetargets_resolve_ruling.md` | v405 | 41 | 5 | YES |
| `tmp/re/v364_stats_credits_supply_ruling.md` | v364 | 40 | 13 | YES |
| `tmp/re/v925_race_beast.md` | v925 | 40 | 12 | YES |
| `tmp/re/v307_saveheader_residuals.md` | v307 | 40 | 10 | YES |
| `tmp/re/v914_scroll_traits.md` | v914 | 40 | 8 | YES |
| `tmp/re/v771_bhk_table.md` | v771 | 38 | 16 | YES |
| `tmp/re/v190_graphics_residuals.md` | v190 | 37 | 20 | YES |
| `tmp/re/v255a_object_lod_structure.md` | v255a | 37 | 12 | YES |
| `tmp/re/v918_pageturn_sound.md` | v918 | 37 | 12 | YES |
| `tmp/re/v341_v337_v339_next_bundle_W_ruling.md` | v341 | 37 | 11 | YES |
| `tmp/re/v271_misc_residuals.md` | v271 | 36 | 27 | YES |
| `tmp/re/v183_renderer_stream_residuals.md` | v183 | 36 | 23 | YES |
| `tmp/re/v667_wrap_break_rule.md` | v667 | 36 | 20 | YES |
| `tmp/re/v759_frame_loop.md` | v759 | 36 | 10 | YES |
| `tmp/re/v917_hr_coverage.md` | v917 | 36 | 8 | YES |
| `tmp/re/v919_page_round.md` | v919 | 36 | 7 | YES |
| `tmp/re/v354_v350_residuals_ruling.md` | v354 | 35 | 15 | YES |
| `tmp/re/v685_description_block.md` | v685 | 35 | 11 | YES |
| `tmp/re/v929_bmdt_audit.md` | v929 | 35 | 11 | YES |
| `tmp/re/v367_racesex_layout_dimensions_ruling.md` | v367 | 35 | 5 | YES |
| `tmp/re/v269_lod_havok_bundle.md` | v269 | 34 | 20 | YES |
| `tmp/re/v528_tesform_vtable_residual_ruling.md` | v528 | 34 | 2 | YES |
| `tmp/re/v276_ui_ini_residuals.md` | v276 | 33 | 28 | YES |
| `tmp/re/v352b_race_sex_name_flow.md` | v352b | 33 | 16 | YES |
| `tmp/re/v358_bundle5_bss_nidx9_ruling.md` | v358 | 33 | 12 | YES |
| `tmp/re/v676_toggle_parts.md` | v676 | 33 | 9 | YES |
| `tmp/re/v357_named5_ruling.md` | v357 | 32 | 17 | YES |
| `tmp/re/v928_facegen_struct.md` | v928 | 32 | 15 | YES |
| `tmp/re/v717_name_field.md` | v717 | 32 | 10 | YES |
| `tmp/re/v439_handler_diff_ruling.md` | v439 | 32 | 3 | YES |
| `tmp/re/v946_pack_residual.md` | v946 | 31 | 13 | YES |
| `tmp/re/v932_pack_struct.md` | v932 | 31 | 12 | YES |
| `tmp/re/v930_asset_refs.md` | v930 | 31 | 11 | YES |
| `tmp/re/v785_y_value.md` | v785 | 31 | 9 | YES |
| `tmp/re/v529_save_pipeline_ruling.md` | v529 | 31 | 2 | YES |
| `tmp/re/v944_pack_states.md` | v944 | 30 | 18 | YES |
| `tmp/re/v731_changecheck_guard.md` | v731 | 30 | 12 | YES |
| `tmp/re/v684_slider_drag.md` | v684 | 30 | 10 | YES |
| `tmp/re/v916_dlc_img3.md` | v916 | 30 | 7 | YES |
| `tmp/re/v184a_engine_small_residuals.md` | v184a | 29 | 18 | YES |
| `tmp/re/v338_plus_residuals_ruling.md` | v338 | 29 | 17 | YES |
| `tmp/re/v931_achr_unread.md` | v931 | 29 | 16 | YES |
| `tmp/re/v355_r4_null_slot_ruling.md` | v355 | 29 | 11 | YES |
| `tmp/re/v686_button_feedback.md` | v686 | 29 | 11 | YES |
| `tmp/re/v725_clas_hair_eyes.md` | v725 | 29 | 11 | YES |
| `tmp/re/v696_commit_path.md` | v696 | 29 | 9 | YES |
| `tmp/re/v697_appearance_live_cancel.md` | v697 | 29 | 9 | YES |
| `tmp/re/v735_depth_and_fields.md` | v735 | 29 | 8 | YES |
| `tmp/re/v693_preview_face_shape.md` | v693 | 29 | 7 | YES |
| `tmp/re/v202_magic_residuals3.md` | v202 | 29 | 6 | YES |
| `tmp/re/v280_slg_attr_mask_bundle.md` | v280 | 28 | 14 | YES |
| `tmp/re/v938_egm_targets.md` | v938 | 28 | 13 | YES |
| `tmp/re/v362_lowresiduals_bundle_ruling.md` | v362 | 28 | 6 | YES |
| `tmp/re/v421_type_identity_ruling.md` | v421 | 28 | 5 | YES |
| `tmp/re/v920_book_outer_backlog.md` | v920 | 28 | 5 | YES |
| `tmp/re/v406_clas_specialization_ruling.md` | v406 | 28 | 4 | YES |
| `tmp/re/v184b_engine_small_residuals_completed_1200.md` | v184b | 27 | 17 | YES |
| `tmp/re/v334_ess_next_bundle_T_ruling.md` | v334 | 27 | 14 | YES |
| `tmp/re/v779_bhk_residuals.md` | v779 | 27 | 8 | YES |
| `tmp/re/v197_magic_residuals2.md` | v197 | 27 | 7 | YES |
| `tmp/re/v340_v329_next_bundle_P2_ruling.md` | v340 | 27 | 3 | YES |
| `tmp/re/v441_formtype_ruling.md` | v441 | 27 | 3 | YES |
| `tmp/re/v272_opcode_gt_names16.md` | v272 | 26 | 19 | YES |
| `tmp/re/v767_canvas_scale_impl.md` | v767 | 26 | 17 | YES |
| `tmp/re/v353b_racsex_page_slider.md` | v353b | 26 | 13 | YES |
| `tmp/re/v723_9slice_consumer.md` | v723 | 26 | 11 | YES |
| `tmp/re/v570_racenotify_dispatch_ruling.md` | v570 | 26 | 9 | YES |
| `tmp/re/v762_clamp_bounds.md` | v762 | 26 | 9 | YES |
| `tmp/re/v764_t235_patch.md` | v764 | 26 | 8 | YES |
| `tmp/re/v744_e7c0_fidiv.md` | v744 | 26 | 7 | YES |
| `tmp/re/v788_depth_parent.md` | v788 | 26 | 7 | YES |
| `tmp/re/v199_esm_alarm_residuals.md` | v199 | 26 | 5 | YES |
| `tmp/re/v737_wrap_stop_trim.md` | v737 | 26 | 5 | YES |
| `tmp/re/v360_writer_flags_tail_ruling.md` | v360 | 25 | 13 | YES |
| `tmp/re/v359_gridcellarray_ruling.md` | v359 | 25 | 12 | YES |
| `tmp/re/v356_pass2_tail0_loadside_ruling.md` | v356 | 25 | 11 | YES |
| `tmp/re/v258a_object_lod_residuals.md` | v258a | 25 | 10 | YES |
| `tmp/re/v726_race_strings.md` | v726 | 25 | 10 | YES |
| `tmp/re/v913_scroll_textures.md` | v913 | 25 | 9 | YES |
| `tmp/re/v326_v322_residuals.md` | v326 | 25 | 7 | YES |
| `tmp/re/v366_credits_unlock_esc_ruling.md` | v366 | 25 | 6 | YES |
| `tmp/re/v694_hud_buttons.md` | v694 | 25 | 6 | YES |
| `tmp/re/v274_opcode_gt_names17.md` | v274 | 24 | 12 | YES |
| `tmp/re/v757_fc_fca_readback.md` | v757 | 24 | 10 | YES |
| `tmp/re/v964_menu_field_slots_ruling.md` | v964 | 24 | 9 | YES |
| `tmp/re/v709_save_name_and_race0_guard.md` | v709 | 24 | 7 | YES |
| `tmp/re/v722_showmessage.md` | v722 | 24 | 7 | YES |
| `tmp/re/v915_book_mark.md` | v915 | 24 | 7 | YES |
| `tmp/re/v372_nif_resolve_residuals_ruling.md` | v372 | 24 | 6 | YES |
| `tmp/re/v092_shader_renderer_bundle.md` | v092 | 23 | 12 | YES |
| `tmp/re/v324_crash_rootcause.md` | v324 | 23 | 10 | YES |
| `tmp/re/v698_user13_writer.md` | v698 | 23 | 9 | YES |
| `tmp/re/v782_nif_scan_gap.md` | v782 | 23 | 9 | YES |
| `tmp/re/v305_ess_record_evidence.md` | v305 | 23 | 8 | YES |
| `tmp/re/v774_derived_family.md` | v774 | 23 | 8 | YES |
| `tmp/re/v965_94_owner_main_setfield_ruling.md` | v965 | 23 | 7 | YES |
| `tmp/re/v715_statsmenu_values.md` | v715 | 23 | 6 | YES |
| `tmp/re/v748_input_fields.md` | v748 | 23 | 6 | YES |
| `tmp/re/v669_race_dnam.md` | v669 | 23 | 5 | YES |
| `tmp/re/v531_group_membership_ruling.md` | v531 | 23 | 2 | YES |
| `tmp/re/v275_ui_residuals2.md` | v275 | 22 | 18 | YES |
| `tmp/re/v634_pane_names_global_ruling.md` | v634 | 22 | 17 | YES |
| `tmp/re/v192_havok_magic_residuals.md` | v192 | 22 | 14 | YES |
| `tmp/re/v350_n5b_load_ruling.md` | v350 | 22 | 13 | YES |
| `tmp/re/v195_pick_pathing_residuals.md` | v195 | 22 | 12 | YES |
| `tmp/re/v264_bundle_residuals.md` | v264 | 22 | 11 | YES |
| `tmp/re/v736_wrap_split.md` | v736 | 22 | 10 | YES |
| `tmp/re/v770_mag_null.md` | v770 | 22 | 6 | YES |
| `tmp/re/v371_nif_resolve_ruling.md` | v371 | 22 | 4 | YES |
| `tmp/re/v442_allowlist_ruling.md` | v442 | 22 | 3 | YES |
| `tmp/re/v435_record_layout_ruling.md` | v435 | 22 | 2 | YES |
| `tmp/re/v525_cell_cast_component_table_ruling.md` | v525 | 22 | 2 | YES |
| `tmp/re/v530_group_close_ruling.md` | v530 | 22 | 2 | YES |
| `tmp/re/v281_slg_cleanup_bundle.md` | v281 | 21 | 13 | YES |
| `tmp/re/v661_attribute_skill_rows.md` | v661 | 21 | 12 | YES |
| `tmp/re/v336_next_bundle_U_ruling.md` | v336 | 21 | 8 | YES |
| `tmp/re/v662_toggle_slider_label_rect.md` | v662 | 21 | 8 | YES |
| `tmp/re/v337_v326_next_bundle_S_ruling.md` | v337 | 21 | 7 | YES |
| `tmp/re/v716_clas_bsgn.md` | v716 | 21 | 7 | YES |
| `tmp/re/v775_crop_consumer.md` | v775 | 21 | 7 | YES |
| `tmp/re/v781_text_residuals.md` | v781 | 21 | 7 | YES |
| `tmp/re/v949_ci_recovery_side_effects.md` | v949 | 21 | 2 | YES |
| `tmp/re/v296_v283_v288_approval_materials.md` | v296 | 20 | 11 | YES |
| `tmp/re/v688_scroll_marker.md` | v688 | 20 | 8 | YES |
| `tmp/re/v738_depth_apply.md` | v738 | 20 | 8 | YES |
| `tmp/re/v768_lastwriter_cond.md` | v768 | 20 | 7 | YES |
| `tmp/re/v871_ad_hud_magic.md` | v871 | 20 | 7 | YES |
| `tmp/re/v687_skill_value_column.md` | v687 | 20 | 6 | YES |
| `tmp/re/v434_event_table_ruling.md` | v434 | 20 | 4 | YES |
| `tmp/re/v440_type_byte_ruling.md` | v440 | 20 | 3 | YES |
| `tmp/re/v444_case_index_ruling.md` | v444 | 20 | 1 | YES |
| `tmp/re/v660_random_reset_eyes_race_ruling.md` | v660 | 19 | 11 | YES |
| `tmp/re/v283_slg_model_tail_bundle.md` | v283 | 19 | 9 | YES |
| `tmp/re/v739_render_reads.md` | v739 | 19 | 8 | YES |
| `tmp/re/v763_update_order.md` | v763 | 19 | 8 | YES |
| `tmp/re/v571_race_id_allocation_ruling.md` | v571 | 19 | 7 | YES |
| `tmp/re/v720_player_fields.md` | v720 | 19 | 7 | YES |
| `tmp/re/v752_class_cmp.md` | v752 | 19 | 7 | YES |
| `tmp/re/v754_derived_recalc.md` | v754 | 19 | 7 | YES |
| `tmp/re/x004_spell_870.md` | x004 | 19 | 7 | YES |
| `tmp/re/v330_v325_next_bundle_Q_ruling.md` | v330 | 19 | 6 | YES |
| `tmp/re/v370_name_validation_ruling.md` | v370 | 19 | 5 | YES |
| `tmp/re/v504_version_getextradata_ruling.md` | v504 | 19 | 4 | YES |
| `tmp/re/v780_gmst_cache.md` | v780 | 19 | 4 | YES |
| `tmp/re/v448_level_bonus_ruling.md` | v448 | 19 | 3 | YES |
| `tmp/re/v306_warnings_path_evidence.md` | v306 | 19 | 2 | YES |
| `tmp/re/v443_formtype14_ruling.md` | v443 | 19 | 2 | YES |
| `tmp/re/v526_tesform_vtable_ruling.md` | v526 | 19 | 2 | YES |
| `tmp/re/v527_tesform_component_virtuals_ruling.md` | v527 | 19 | 2 | YES |
| `tmp/re/v273_ui_misc_residuals.md` | v273 | 18 | 16 | YES |
| `tmp/re/v610_racesexmenu_page_rows_ruling.md` | v610 | 18 | 15 | YES |
| `tmp/re/v797_user_traits.md` | v797 | 18 | 12 | YES |
| `tmp/re/v186_havok_ray_pathing.md` | v186 | 18 | 11 | YES |
| `tmp/re/v260_lod_matrix_consumer.md` | v260 | 18 | 11 | YES |
| `tmp/re/v278_slg_residuals_bundle.md` | v278 | 18 | 11 | YES |
| `tmp/re/v909_elem_origin.md` | v909 | 18 | 11 | YES |
| `tmp/re/v708a_tail_frames.md` | v708a | 18 | 7 | YES |
| `tmp/re/v339_ess_next_bundle_V_ruling.md` | v339 | 18 | 5 | YES |
| `tmp/re/v522_hash_compare_ruling.md` | v522 | 18 | 5 | YES |
| `tmp/re/v322_v316_v320_next_bundle_I.md` | v322 | 18 | 4 | YES |
| `tmp/re/v352a_chargen_name_ruling.md` | v352a | 18 | 4 | YES |
| `tmp/re/v433_table_records_ruling.md` | v433 | 18 | 2 | YES |
| `tmp/re/v470_stat_singleton_ruling.md` | v470 | 18 | 1 | YES |
| `tmp/re/v188_magic_wave3_residuals.md` | v188 | 17 | 13 | YES |
| `tmp/re/v638a_hair_eye_source_ruling.md` | v638a | 17 | 12 | YES |
| `tmp/re/v967_menu_slot_usage_order_ruling.md` | v967 | 17 | 11 | YES |
| `tmp/re/v569_p3_p5_rows_ruling.md` | v569 | 17 | 9 | YES |
| `tmp/re/v635_style_haircolor_ruling.md` | v635 | 17 | 9 | YES |
| `tmp/re/v266_object_lod_residuals2.md` | v266 | 17 | 8 | YES |
| `tmp/re/v361_nidx9_deviceflag_ruling.md` | v361 | 17 | 7 | YES |
| `tmp/re/v135_tree_residuals.md` | v135 | 17 | 6 | YES |
| `tmp/re/v718_label_indent.md` | v718 | 17 | 6 | YES |
| `tmp/re/v776_bsstreamheader.md` | v776 | 17 | 6 | YES |
| `tmp/re/v795_class_factory.md` | v795 | 17 | 6 | YES |
| `tmp/re/v746a_depth_order.md` | v746a | 17 | 5 | YES |
| `tmp/re/v921_scrollbar_9slice.md` | v921 | 17 | 5 | YES |
| `tmp/re/v479_cell_list_ruling.md` | v479 | 17 | 2 | YES |
| `tmp/re/v447_av_level_ruling.md` | v447 | 17 | 1 | YES |
| `tmp/re/v708b_marker_hold_check.md` | v708b | 16 | 12 | YES |
| `tmp/re/v611_obng_crosscheck_ruling.md` | v611 | 16 | 10 | YES |
| `tmp/re/v613_v612_review_corrections_ruling.md` | v613 | 16 | 7 | YES |
| `tmp/re/v706_button_long_on_crop.md` | v706 | 16 | 7 | YES |
| `tmp/re/v783_class_flag.md` | v783 | 16 | 6 | YES |
| `tmp/re/v891_af_book_tags_port.md` | v891 | 16 | 6 | YES |
| `tmp/re/v712_scroll_input.md` | v712 | 16 | 5 | YES |
| `tmp/re/v798_xdefault.md` | v798 | 16 | 5 | YES |
| `tmp/re/v502_rtti_writer_ruling.md` | v502 | 16 | 4 | YES |
| `tmp/re/v862_aa_book_wrap.md` | v862 | 16 | 4 | YES |
| `tmp/re/v450_loadgame_av_ruling.md` | v450 | 16 | 2 | YES |
| `tmp/re/v606_menu_open_notify_residuals_ruling.md` | v606 | 16 | 2 | YES |
| `tmp/re/v329_v323_residuals.md` | v329 | 16 | 1 | YES |
| `tmp/re/v193a_opcode_gt_residuals.md` | v193a | 15 | 9 | YES |
| `tmp/re/v265_opcode_gt_names14.md` | v265 | 15 | 9 | YES |
| `tmp/re/v639_id_semantics_text_labels_ruling.md` | v639 | 15 | 7 | YES |
| `tmp/re/v740_fca_fcb.md` | v740 | 15 | 7 | YES |
| `tmp/re/v950_followup_303.md` | v950 | 15 | 6 | YES |
| `tmp/re/v681_rect_alpha_border.md` | v681 | 15 | 5 | YES |
| `tmp/re/v374_interpolator_array_build_ruling.md` | v374 | 15 | 4 | YES |
| `tmp/re/v499_lock_pair_ruling.md` | v499 | 15 | 4 | YES |
| `tmp/re/v572_skill_grouping_predicate_ruling.md` | v572 | 15 | 4 | YES |
| `tmp/re/v923_analysis_gap.md` | v923 | 15 | 4 | YES |
| `tmp/re/v500_release_count_ruling.md` | v500 | 15 | 3 | YES |
| `tmp/re/v787_gmst_mismatch.md` | v787 | 15 | 3 | YES |
| `tmp/re/v436_flag_consumer_ruling.md` | v436 | 15 | 2 | YES |
| `tmp/re/v485_data_chunk_map_ruling.md` | v485 | 15 | 2 | YES |
| `tmp/re/v476_getter_predicate_ruling.md` | v476 | 15 | 1 | YES |
| `tmp/re/v532_refr_builder_ruling.md` | v532 | 15 | 1 | YES |
| `tmp/re/v270_menu_params_bundle.md` | v270 | 14 | 9 | YES |
| `tmp/re/v351_chargen_structure_survey.md` | v351 | 14 | 8 | YES |
| `tmp/re/v640b_registry_labels_text_ruling.md` | v640b | 14 | 7 | YES |
| `tmp/re/v719_b37d00.md` | v719 | 14 | 6 | YES |
| `tmp/re/v701_click_timing.md` | v701 | 14 | 5 | YES |
| `tmp/re/v793_racesex_click.md` | v793 | 14 | 5 | YES |
| `tmp/re/v393_state34_ruling.md` | v393 | 14 | 4 | YES |
| `tmp/re/v675_scaling_rule.md` | v675 | 14 | 4 | YES |
| `tmp/re/v501_havok_map_ruling.md` | v501 | 14 | 3 | YES |
| `tmp/re/v503_player_byte7c_ruling.md` | v503 | 14 | 3 | YES |
| `tmp/re/v449_player_writer_ruling.md` | v449 | 14 | 2 | YES |
| `tmp/re/v457_controller_vtable_ruling.md` | v457 | 14 | 2 | YES |
| `tmp/re/v488_thunk_census_ruling.md` | v488 | 14 | 2 | YES |
| `tmp/re/v536_formid_pool_ruling.md` | v536 | 14 | 2 | YES |
| `tmp/re/v603_low_priority_residuals_bundle_ruling.md` | v603 | 14 | 2 | YES |
| `tmp/re/v451_disp_census_ruling.md` | v451 | 14 | 1 | YES |
| `tmp/re/v456_store_targets_ruling.md` | v456 | 14 | 1 | YES |
| `tmp/re/v539_staged_topic_ruling.md` | v539 | 14 | 1 | YES |
| `tmp/re/v796_selectors.md` | v796 | 14 | 1 | YES |
| `tmp/re/v566_u9_left_top_blocks_ruling.md` | v566 | 13 | 7 | YES |
| `tmp/re/v095_tree_map_owner.md` | v095 | 13 | 7 | YES |
| `tmp/re/v198_opcode_gt_residuals2.md` | v198 | 13 | 6 | YES |
| `tmp/re/v331_v327_residuals_ruling.md` | v331 | 13 | 6 | YES |
| `tmp/re/v612_obvr_compendium_crosscheck_ruling.md` | v612 | 13 | 6 | YES |
| `tmp/re/v713_scroll_consume.md` | v713 | 13 | 6 | YES |
| `tmp/re/v746b_xobse_ref.md` | v746b | 13 | 6 | YES |
| `tmp/re/v559_statsmenu_tabs_ruling.md` | v559 | 13 | 5 | YES |
| `tmp/re/v710_marker_vs_rowheight.md` | v710 | 13 | 5 | YES |
| `tmp/re/v747_z_cumulative.md` | v747 | 13 | 5 | YES |
| `tmp/re/v966_generic_entity_idx21_ruling.md` | v966 | 13 | 5 | YES |
| `tmp/re/v379_activate_flag_ruling.md` | v379 | 13 | 4 | YES |
| `tmp/re/v411_attr_bonus_ruling.md` | v411 | 13 | 4 | YES |
| `tmp/re/v423_node_layout_ruling.md` | v423 | 13 | 4 | YES |
| `tmp/re/v497_player_flags_ruling.md` | v497 | 13 | 4 | YES |
| `tmp/re/v321_v318_next_bundle_H.md` | v321 | 13 | 3 | YES |
| `tmp/re/v342_bundle_Q2R2_ruling.md` | v342 | 13 | 3 | YES |
| `tmp/re/v348_n5b_recheck_ruling.md` | v348 | 13 | 3 | YES |
| `tmp/re/v489_bit5_iclass_ruling.md` | v489 | 13 | 3 | YES |
| `tmp/re/v521_registry_map_ruling.md` | v521 | 13 | 3 | YES |
| `tmp/re/v453_reader_script_ruling.md` | v453 | 13 | 2 | YES |
| `tmp/re/v460_stringmap_ruling.md` | v460 | 13 | 2 | YES |
| `tmp/re/v477_form64_lineage_ruling.md` | v477 | 13 | 2 | YES |
| `tmp/re/v482_validate_donor_ruling.md` | v482 | 13 | 2 | YES |
| `tmp/re/v602_mid_residuals_bundle_ruling.md` | v602 | 13 | 2 | YES |
| `tmp/re/v471_singletons_setter_ruling.md` | v471 | 13 | 1 | YES |
| `tmp/re/v474_elem_machine_ruling.md` | v474 | 13 | 1 | YES |
| `tmp/re/v257_opcode_gt_names13.md` | v257 | 12 | 7 | YES |
| `tmp/re/v365_racesex_save_side_ruling.md` | v365 | 12 | 7 | YES |
| `tmp/re/v638b_hair_eye_esm_counts_supplement.md` | v638b | 12 | 7 | YES |
| `tmp/re/v645_esp1c_alias_resolution_ruling.md` | v645 | 12 | 7 | YES |
| `tmp/re/v741_branch_closure.md` | v741 | 12 | 7 | YES |
| `tmp/re/v614_v613_review_range_slot11_ruling.md` | v614 | 12 | 6 | YES |
| `tmp/re/v727_loadingmenu.md` | v727 | 12 | 6 | YES |
| `tmp/re/v743_fontflag_mod1a.md` | v743 | 12 | 6 | YES |
| `tmp/re/v615_builder_slot11_recount_projects_ruling.md` | v615 | 12 | 5 | YES |
| `tmp/re/v642_handleclick_arg1_trait_ruling.md` | v642 | 12 | 5 | YES |
| `tmp/re/v382_s3s4_weight_path_ruling.md` | v382 | 12 | 4 | YES |
| `tmp/re/v383_activate_flag_trigger_ruling.md` | v383 | 12 | 4 | YES |
| `tmp/re/v557_title_video_ruling.md` | v557 | 12 | 4 | YES |
| `tmp/re/v705_button_template_hover.md` | v705 | 12 | 4 | YES |
| `tmp/re/v714_attr_layout.md` | v714 | 12 | 4 | YES |
| `tmp/re/v377_deactivate_state_ruling.md` | v377 | 12 | 3 | YES |
| `tmp/re/v424_ptr1c_setter_ruling.md` | v424 | 12 | 3 | YES |
| `tmp/re/v517_ctor_complete_ruling.md` | v517 | 12 | 3 | YES |
| `tmp/re/v524_deleteform_ruling.md` | v524 | 12 | 3 | YES |
| `tmp/re/v395_manager_update_ruling.md` | v395 | 12 | 2 | YES |
| `tmp/re/v404_seq54_ruling.md` | v404 | 12 | 2 | YES |
| `tmp/re/v437_type_table_ruling.md` | v437 | 12 | 2 | YES |
| `tmp/re/v458_sequence_ptr_ruling.md` | v458 | 12 | 2 | YES |
| `tmp/re/v486_record_reader_ruling.md` | v486 | 12 | 2 | YES |
| `tmp/re/v487_gamesetting_refr_ruling.md` | v487 | 12 | 2 | YES |
| `tmp/re/v511_set_replace_iat_ruling.md` | v511 | 12 | 2 | YES |
| `tmp/re/v541_stat_ctor_namemap_ruling.md` | v541 | 12 | 2 | YES |
| `tmp/re/v574_hud_open_path_ruling.md` | v574 | 12 | 2 | YES |
| `tmp/re/v599_u10_u11_u12_residuals_ruling.md` | v599 | 12 | 2 | YES |
| `tmp/re/v097_forwarder_family_map.md` | v097 | 12 | 2 | YES |
| `tmp/re/v438_type_consumer_ruling.md` | v438 | 12 | 1 | YES |
| `tmp/re/v475_elem_class_byte69_ruling.md` | v475 | 12 | 1 | YES |
| `tmp/re/v478_northmarker_ruling.md` | v478 | 12 | 1 | YES |
| `tmp/re/v490_key_table_ruling.md` | v490 | 12 | 1 | YES |
| `tmp/re/v495_mask_callers_ruling.md` | v495 | 12 | 1 | YES |
| `tmp/re/v533_nextform_ruling.md` | v533 | 12 | 1 | YES |
| `tmp/re/v140_e8_66_finalization.md` | v140 | 11 | 11 | YES |
| `tmp/re/v304_ref_change_state_evidence.md` | v304 | 11 | 10 | YES |
| `tmp/re/v221_opcode_gt_names8.md` | v221 | 11 | 9 | YES |
| `tmp/re/v288_misc_residuals.md` | v288 | 11 | 9 | YES |
| `tmp/re/v285_v72_b333c4_residuals.md` | v285 | 11 | 8 | YES |
| `tmp/re/v196_avoidance_ini_residuals.md` | v196 | 11 | 7 | YES |
| `tmp/re/v216_opcode_gt_names7.md` | v216 | 11 | 7 | YES |
| `tmp/re/v678_skillsmenu_rows.md` | v678 | 11 | 7 | YES |
| `tmp/re/v750_bhk_legacy.md` | v750 | 11 | 6 | YES |
| `tmp/re/v872_ae_scroll.md` | v872 | 11 | 6 | YES |
| `tmp/re/v353a_chargen_page_ruling.md` | v353a | 11 | 5 | YES |
| `tmp/re/v373_registry_identity_ruling.md` | v373 | 11 | 5 | YES |
| `tmp/re/v558_racesexmenu_pages_ruling.md` | v558 | 11 | 5 | YES |
| `tmp/re/v778_doc_code_divergence.md` | v778 | 11 | 5 | YES |
| `tmp/re/v583_third_path_firing_ruling.md` | v583 | 11 | 4 | YES |
| `tmp/re/v711_walk_time_x86.md` | v711 | 11 | 4 | YES |
| `tmp/re/v388_seq_fields_ruling.md` | v388 | 11 | 3 | YES |
| `tmp/re/v422_property_reader_ruling.md` | v422 | 11 | 3 | YES |
| `tmp/re/v523_effectsetting_dtor_ruling.md` | v523 | 11 | 3 | YES |
| `tmp/re/v335_v317_stage2_static.md` | v335 | 11 | 2 | YES |
| `tmp/re/v403_offset_formula_ruling.md` | v403 | 11 | 2 | YES |
| `tmp/re/v445_ad60_owner_ruling.md` | v445 | 11 | 2 | YES |
| `tmp/re/v446_ffsplit_ruling.md` | v446 | 11 | 2 | YES |
| `tmp/re/v462_derived_av_ruling.md` | v462 | 11 | 2 | YES |
| `tmp/re/v498_bit24_lock_ruling.md` | v498 | 11 | 2 | YES |
| `tmp/re/v538_hash_init_ruling.md` | v538 | 11 | 2 | YES |
| `tmp/re/v545_menu_base_ruling.md` | v545 | 11 | 2 | YES |
| `tmp/re/v597_u11_loadingmenu_trait_suppliers_ruling.md` | v597 | 11 | 2 | YES |
| `tmp/re/v604_low_priority_residuals_bundle2_ruling.md` | v604 | 11 | 2 | YES |
| `tmp/re/v605_low_priority_residuals_bundle3_ruling.md` | v605 | 11 | 2 | YES |
| `tmp/re/v418_b3cd7c_type_ruling.md` | v418 | 11 | 1 | YES |
| `tmp/re/v473_gate_byte69_ruling.md` | v473 | 11 | 1 | YES |
| `tmp/re/v481_linked104_ruling.md` | v481 | 11 | 1 | YES |
| `tmp/re/v509_reset_verdict_ruling.md` | v509 | 11 | 1 | YES |
| `tmp/re/v534_load_internals_ruling.md` | v534 | 11 | 1 | YES |
| `tmp/re/v963_wrapper_ledger_ruling.md` | v963 | 11 | 1 | YES |
| `tmp/re/v224_orphan_integrate_draft2.md` | v224 | 10 | 10 | YES |
| `tmp/re/v126_bind_crt_bootstrap.md` | v126 | 10 | 9 | YES |
| `tmp/re/v268_opcode_gt_names15.md` | v268 | 10 | 7 | YES |
| `tmp/re/v220_orphan_integrate_draft.md` | v220 | 10 | 6 | YES |
| `tmp/re/v623_user_handleclick_xmlids_nametable_ruling.md` | v623 | 10 | 6 | YES |
| `tmp/re/v912_glyph_h_metrics.md` | v912 | 10 | 6 | YES |
| `tmp/re/v180_letter_rows_audit.md` | v180 | 10 | 5 | YES |
| `tmp/re/v618_review_8points_fcomp_setter_names_ruling.md` | v618 | 10 | 5 | YES |
| `tmp/re/v369_race_playable_flag_ruling.md` | v369 | 10 | 4 | YES |
| `tmp/re/v584_chargen_gate_ruling.md` | v584 | 10 | 4 | YES |
| `tmp/re/v692_classmenu_rows.md` | v692 | 10 | 4 | YES |
| `tmp/re/v375_singleton_vs_global_ruling.md` | v375 | 10 | 3 | YES |
| `tmp/re/v400_blockflag_supply_ruling.md` | v400 | 10 | 3 | YES |
| `tmp/re/v415_epilogue_args_ruling.md` | v415 | 10 | 3 | YES |
| `tmp/re/v419_b3cd7c_descriptor_ruling.md` | v419 | 10 | 3 | YES |
| `tmp/re/v520_removeextra_ruling.md` | v520 | 10 | 3 | YES |
| `tmp/re/v587_dialog_response_writer_ruling.md` | v587 | 10 | 3 | YES |
| `tmp/re/v758_pagecount.md` | v758 | 10 | 3 | YES |
| `tmp/re/v344_bundle_Y_ruling.md` | v344 | 10 | 2 | YES |
| `tmp/re/v386_blockflag_priority_ruling.md` | v386 | 10 | 2 | YES |
| `tmp/re/v396_playgroup_ruling.md` | v396 | 10 | 2 | YES |
| `tmp/re/v401_block_ctor_ruling.md` | v401 | 10 | 2 | YES |
| `tmp/re/v402_sequence_dump_ruling.md` | v402 | 10 | 2 | YES |
| `tmp/re/v420_palette_stream_ruling.md` | v420 | 10 | 2 | YES |
| `tmp/re/v425_attach_virtual_ruling.md` | v425 | 10 | 2 | YES |
| `tmp/re/v512_ffid_bit14_ruling.md` | v512 | 10 | 2 | YES |
| `tmp/re/v543_menu_factory_ruling.md` | v543 | 10 | 2 | YES |
| `tmp/re/v544_menu_classes_ruling.md` | v544 | 10 | 2 | YES |
| `tmp/re/v578_open_negative_seven_systems_ruling.md` | v578 | 10 | 2 | YES |
| `tmp/re/v581_third_path_ruling.md` | v581 | 10 | 2 | YES |
| `tmp/re/v954_claim_audit.md` | v954 | 10 | 2 | YES |
| `tmp/re/v461_palette_unreg_ruling.md` | v461 | 10 | 1 | YES |
| `tmp/re/v465_idlookup_ruling.md` | v465 | 10 | 1 | YES |
| `tmp/re/v466_id4c_float_ruling.md` | v466 | 10 | 1 | YES |
| `tmp/re/v469_coeff_singleton_ruling.md` | v469 | 10 | 1 | YES |
| `tmp/re/v535_form_ctor_ruling.md` | v535 | 10 | 1 | YES |
| `tmp/re/v547_time_noop_typeenum_ruling.md` | v547 | 10 | 1 | YES |
| `tmp/re/v282_slg_tail_bundle.md` | v282 | 9 | 8 | YES |
| `tmp/re/v286_v75_annotation_residuals.md` | v286 | 9 | 7 | YES |
| `tmp/re/v904_img_rules.md` | v904 | 9 | 7 | YES |
| `tmp/re/v556_stringclass_niarray_ruling.md` | v556 | 9 | 6 | YES |
| `tmp/re/v646_page_switch_commit_ruling.md` | v646 | 9 | 6 | YES |
| `tmp/re/v756_pagenum.md` | v756 | 9 | 6 | YES |
| `tmp/re/v201_opcode_gt_residuals3.md` | v201 | 9 | 5 | YES |
| `tmp/re/v624_trait_ids_haircolor_array_pane_creator_ruling.md` | v624 | 9 | 5 | YES |
| `tmp/re/v647_commit_panex_group_ruling.md` | v647 | 9 | 5 | YES |
| `tmp/re/v755_9slice_uv.md` | v755 | 9 | 5 | YES |
| `tmp/re/v255b_docs_re_exe_report_draft.md` | v255b | 9 | 4 | YES |
| `tmp/re/v385_clone_load_paths_ruling.md` | v385 | 9 | 4 | YES |
| `tmp/re/v637_name_input_ruling.md` | v637 | 9 | 4 | YES |
| `tmp/re/v702_done_rect_marker_clip.md` | v702 | 9 | 4 | YES |
| `tmp/re/v742_residuals.md` | v742 | 9 | 4 | YES |
| `tmp/re/v765_bhk_cinfo_tail.md` | v765 | 9 | 4 | YES |
| `tmp/re/v455_subobject_race_ruling.md` | v455 | 9 | 3 | YES |
| `tmp/re/v567_u2_page_order_ruling.md` | v567 | 9 | 3 | YES |
| `tmp/re/v586_laneC_reconcile_ruling.md` | v586 | 9 | 3 | YES |
| `tmp/re/v598_u12_intro_movie_playback_ruling.md` | v598 | 9 | 3 | YES |
| `tmp/re/v392_blend_bridge_ruling.md` | v392 | 9 | 2 | YES |
| `tmp/re/v394_element_copy_ruling.md` | v394 | 9 | 2 | YES |
| `tmp/re/v412_iVar10_source_ruling.md` | v412 | 9 | 2 | YES |
| `tmp/re/v416_map_lookup_ruling.md` | v416 | 9 | 2 | YES |
| `tmp/re/v428_av_table_ext_ruling.md` | v428 | 9 | 2 | YES |
| `tmp/re/v452_gap_census_ruling.md` | v452 | 9 | 2 | YES |
| `tmp/re/v459_singleton_spell_ruling.md` | v459 | 9 | 2 | YES |
| `tmp/re/v496_list_lookup_ruling.md` | v496 | 9 | 2 | YES |
| `tmp/re/v513_id_correspondence_ruling.md` | v513 | 9 | 2 | YES |
| `tmp/re/v519_allocator_mask_ruling.md` | v519 | 9 | 2 | YES |
| `tmp/re/v542_book_tiles_ruling.md` | v542 | 9 | 2 | YES |
| `tmp/re/v550_safezone_tilemenu_ruling.md` | v550 | 9 | 2 | YES |
| `tmp/re/v592_dialog_flag_origin_ruling.md` | v592 | 9 | 2 | YES |
| `tmp/re/v596_u10_screen_virtual_resolution_ruling.md` | v596 | 9 | 2 | YES |
| `tmp/re/v689_esm_special_chars.md` | v689 | 9 | 2 | YES |
| `tmp/re/v789_canon_consistency.md` | v789 | 9 | 2 | YES |
| `tmp/re/v427_av_table_ruling.md` | v427 | 9 | 1 | YES |
| `tmp/re/v468_id4c_set_ruling.md` | v468 | 9 | 1 | YES |
| `tmp/re/v480_slot170_getter_ruling.md` | v480 | 9 | 1 | YES |
| `tmp/re/v494_map_node_site_ruling.md` | v494 | 9 | 1 | YES |
| `tmp/re/v507_node_bits_ruling.md` | v507 | 9 | 1 | YES |
| `tmp/re/v951_context_id_and_pixel.md` | v951 | 9 | 1 | YES |
| `tmp/re/v935_si_bsa_order.md` | v935 | 8 | 7 | YES |
| `tmp/re/v258b_docs_re_exe_report_draft2.md` | v258b | 8 | 6 | YES |
| `tmp/re/v284_v61_headless_relabel.md` | v284 | 8 | 6 | YES |
| `tmp/re/v287_v76_data_map_residuals.md` | v287 | 8 | 6 | YES |
| `tmp/re/v633_pane_slots_attribution_init_clear_ruling.md` | v633 | 8 | 6 | YES |
| `tmp/re/v651_precheck_all_baseline_ruling.md` | v651 | 8 | 6 | YES |
| `tmp/re/v734_wraplimit_enforce.md` | v734 | 8 | 6 | YES |
| `tmp/re/v308_warnings_residuals.md` | v308 | 8 | 5 | YES |
| `tmp/re/v625_range_depth_21panes_templates_ruling.md` | v625 | 8 | 5 | YES |
| `tmp/re/v631_v630_1_index_sources_94_readers_ruling.md` | v631 | 8 | 5 | YES |
| `tmp/re/v565_u8_name_validation_adjudication.md` | v565 | 8 | 4 | YES |
| `tmp/re/v617_v616_1_user0_writers_ruling.md` | v617 | 8 | 4 | YES |
| `tmp/re/v376_storetargets_residuals_ruling.md` | v376 | 8 | 3 | YES |
| `tmp/re/v381_s1_priority_ruling.md` | v381 | 8 | 3 | YES |
| `tmp/re/v607_u_handoffA_movie_fit_geometry_ruling.md` | v607 | 8 | 3 | YES |
| `tmp/re/v378_state25_activate_ruling.md` | v378 | 8 | 2 | YES |
| `tmp/re/v389_setadd_ruling.md` | v389 | 8 | 2 | YES |
| `tmp/re/v399_base_copy_ruling.md` | v399 | 8 | 2 | YES |
| `tmp/re/v431_keyword_consumer_ruling.md` | v431 | 8 | 2 | YES |
| `tmp/re/v510_iat_math_table_ruling.md` | v510 | 8 | 2 | YES |
| `tmp/re/v575_common_open_noop_ruling.md` | v575 | 8 | 2 | YES |
| `tmp/re/v593_dialog_notify_earlyreturn_ruling.md` | v593 | 8 | 2 | YES |
| `tmp/re/v594_residual_low_priority_ruling.md` | v594 | 8 | 2 | YES |
| `tmp/re/v347_bundle_BB_ruling.md` | v347 | 8 | 1 | YES |
| `tmp/re/v397_sweep_this_ruling.md` | v397 | 8 | 1 | YES |
| `tmp/re/v429_av_table_end_ruling.md` | v429 | 8 | 1 | YES |
| `tmp/re/v432_keyword_lookup_ruling.md` | v432 | 8 | 1 | YES |
| `tmp/re/v467_id4c_consumer_ruling.md` | v467 | 8 | 1 | YES |
| `tmp/re/v484_setting_map_ruling.md` | v484 | 8 | 1 | YES |
| `tmp/re/v493_lazy_bit_node_ruling.md` | v493 | 8 | 1 | YES |
| `tmp/re/v505_version_gate_ruling.md` | v505 | 8 | 1 | YES |
| `tmp/re/v506_node_layout_ruling.md` | v506 | 8 | 1 | YES |
| `tmp/re/v514_slot_d4_reset_ruling.md` | v514 | 8 | 1 | YES |
| `tmp/re/v537_topic_register_ruling.md` | v537 | 8 | 1 | YES |
| `tmp/re/v540_static_maps_ruling.md` | v540 | 8 | 1 | YES |
| `tmp/re/v864_ac_ps3.md` | v864 | 8 | 1 | YES |
| `tmp/re/v957_port_saveslot_residuals6.md` | v957 | 7 | 6 | YES |
| `tmp/re/v622_v621_1_to_5_and_v619_1_ruling.md` | v622 | 7 | 5 | YES |
| `tmp/re/v630_generator_increments_90_94_sweep_ruling.md` | v630 | 7 | 5 | YES |
| `tmp/re/v648_individual_handlers_family_ruling.md` | v648 | 7 | 5 | YES |
| `tmp/re/v256_opcode_gt_names12.md` | v256 | 7 | 4 | YES |
| `tmp/re/v297_changeflags_ledger_bundle.md` | v297 | 7 | 4 | YES |
| `tmp/re/v632_pane_attribution_arg1_94_readers_ruling.md` | v632 | 7 | 4 | YES |
| `tmp/re/v643_esp1c_id98_ruling.md` | v643 | 7 | 4 | YES |
| `tmp/re/v704_duplicate_triage.md` | v704 | 7 | 4 | YES |
| `tmp/re/v263_video_settings_labels.md` | v263 | 7 | 3 | YES |
| `tmp/re/v568_bink_residuals_ruling.md` | v568 | 7 | 3 | YES |
| `tmp/re/v573_id98_source_survey_ruling.md` | v573 | 7 | 3 | YES |
| `tmp/re/v641_handleclick_sites_ruling.md` | v641 | 7 | 3 | YES |
| `tmp/re/v777_xml_traits.md` | v777 | 7 | 3 | YES |
| `tmp/re/v384_manager_notify_ruling.md` | v384 | 7 | 2 | YES |
| `tmp/re/v548_ui_attr_table_ruling.md` | v548 | 7 | 2 | YES |
| `tmp/re/v555_ninode_property_ruling.md` | v555 | 7 | 2 | YES |
| `tmp/re/v579_587b20_floatid_ruling.md` | v579 | 7 | 2 | YES |
| `tmp/re/v608_u_handoffB_loadingmenu_loader_ruling.md` | v608 | 7 | 2 | YES |
| `tmp/re/v345_bundle_Z_ruling.md` | v345 | 7 | 1 | YES |
| `tmp/re/v346_bundle_AA_ruling.md` | v346 | 7 | 1 | YES |
| `tmp/re/v387_offset_field_ruling.md` | v387 | 7 | 1 | YES |
| `tmp/re/v410_skill_writers_ruling.md` | v410 | 7 | 1 | YES |
| `tmp/re/v414_actorbasedata_ruling.md` | v414 | 7 | 1 | YES |
| `tmp/re/v454_constellation_ruling.md` | v454 | 7 | 1 | YES |
| `tmp/re/v464_clas_recv_ruling.md` | v464 | 7 | 1 | YES |
| `tmp/re/v483_3float_init_ruling.md` | v483 | 7 | 1 | YES |
| `tmp/re/v492_gated_body_ruling.md` | v492 | 7 | 1 | YES |
| `tmp/re/v508_dtor_candidate_ruling.md` | v508 | 7 | 1 | YES |
| `tmp/re/v515_ctor_revival_ruling.md` | v515 | 7 | 1 | YES |
| `tmp/re/v516_tesform_once_ruling.md` | v516 | 7 | 1 | YES |
| `tmp/re/v582_command_chain_ruling.md` | v582 | 7 | 1 | YES |
| `tmp/re/v769_name_unchanged.md` | v769 | 7 | 1 | YES |
| `tmp/re/v301_micro_residuals_bundle.md` | v301 | 6 | 5 | YES |
| `tmp/re/v671_eye_default.md` | v671 | 6 | 5 | YES |
| `tmp/re/v733_disasm_index.md` | v733 | 6 | 4 | YES |
| `tmp/re/v589_laneB_notify_dispatch_ruling.md` | v589 | 6 | 3 | YES |
| `tmp/re/v609_u_handoffC_racesexmenu_input_ruling.md` | v609 | 6 | 3 | YES |
| `tmp/re/v644_rizin_migration_ruling.md` | v644 | 6 | 3 | YES |
| `tmp/re/v792_menu_cmd_clicked.md` | v792 | 6 | 3 | YES |
| `tmp/re/v390_timeremap_ruling.md` | v390 | 6 | 2 | YES |
| `tmp/re/v417_b3cd7c_ruling.md` | v417 | 6 | 2 | YES |
| `tmp/re/v426_wrapper_ctor_ruling.md` | v426 | 6 | 2 | YES |
| `tmp/re/v553_bst_typeid_ruling.md` | v553 | 6 | 2 | YES |
| `tmp/re/v585_racename_constants_ruling.md` | v585 | 6 | 2 | YES |
| `tmp/re/v595_messagemenu_init_idtrait_callers_ruling.md` | v595 | 6 | 2 | YES |
| `tmp/re/v600_input_state_mouse_renderbuf_ruling.md` | v600 | 6 | 2 | YES |
| `tmp/re/v902_depth_census.md` | v902 | 6 | 2 | YES |
| `tmp/re/v380_activate_s1s2_ruling.md` | v380 | 6 | 1 | YES |
| `tmp/re/v391_morph_flag_ruling.md` | v391 | 6 | 1 | YES |
| `tmp/re/v408_lockdepth_ruling.md` | v408 | 6 | 1 | YES |
| `tmp/re/v409_increment_api_ruling.md` | v409 | 6 | 1 | YES |
| `tmp/re/v413_av_dispatch_ruling.md` | v413 | 6 | 1 | YES |
| `tmp/re/v463_predicate_ruling.md` | v463 | 6 | 1 | YES |
| `tmp/re/v472_bit11_flag_ruling.md` | v472 | 6 | 1 | YES |
| `tmp/re/v518_current_id_ruling.md` | v518 | 6 | 1 | YES |
| `tmp/re/v546_name_caches_ruling.md` | v546 | 6 | 1 | YES |
| `tmp/re/v549_console_offset_ruling.md` | v549 | 6 | 1 | YES |
| `tmp/re/v551_attr_buckets_ruling.md` | v551 | 6 | 1 | YES |
| `tmp/re/v552_bucket_map_ruling.md` | v552 | 6 | 1 | YES |
| `tmp/re/v561_u5_done_button_ruling.md` | v561 | 6 | 1 | YES |
| `tmp/re/v786_tree_class.md` | v786 | 6 | 1 | YES |
| `tmp/re/v298_ini_registration_bundle.md` | v298 | 5 | 5 | YES |
| `tmp/re/v299_pending_mask_setter.md` | v299 | 5 | 4 | YES |
| `tmp/re/v663_random_reset_impl_ruling.md` | v663 | 5 | 4 | YES |
| `tmp/re/v922_hr_consecutive_collapse.md` | v922 | 5 | 4 | YES |
| `tmp/re/v961_v62_residuals4.md` | v961 | 5 | 4 | YES |
| `tmp/re/v259_process_havok_residuals13.md` | v259 | 5 | 3 | YES |
| `tmp/re/v619_user0_writers_155_and_2p0_sites_ruling.md` | v619 | 5 | 3 | YES |
| `tmp/re/v620_user0_155_confirmed_fld_form_ruling.md` | v620 | 5 | 3 | YES |
| `tmp/re/v621_589980_delete_and_5c3440_gettile_ruling.md` | v621 | 5 | 3 | YES |
| `tmp/re/v627_pane_index_names_items_ruling.md` | v627 | 5 | 3 | YES |
| `tmp/re/v628_v625_1_arg_mapping_ruling.md` | v628 | 5 | 3 | YES |
| `tmp/re/v674_background_occlusion.md` | v674 | 5 | 3 | YES |
| `tmp/re/v799_clicked_writers.md` | v799 | 5 | 3 | YES |
| `tmp/re/v032_esm_efid_report.md` | v032 | 5 | 2 | YES |
| `tmp/re/v562_u6_u4_assets_topleft_ruling.md` | v562 | 5 | 2 | YES |
| `tmp/re/v588_messagemenu_notify_ruling.md` | v588 | 5 | 2 | YES |
| `tmp/re/v601_dinput_device_kinds_ruling.md` | v601 | 5 | 2 | YES |
| `tmp/re/v626_139_dynamic_depth_gate_counter200_ruling.md` | v626 | 5 | 2 | YES |
| `tmp/re/v398_slot6_clone_ruling.md` | v398 | 5 | 1 | YES |
| `tmp/re/v430_keyword_table_ruling.md` | v430 | 5 | 1 | YES |
| `tmp/re/v554_tile_value_list_ruling.md` | v554 | 5 | 1 | YES |
| `tmp/re/v560_u1_residuals_ruling.md` | v560 | 5 | 1 | YES |
| `tmp/re/v576_entity_mechanism_and_open_contradiction_ruling.md` | v576 | 5 | 1 | YES |
| `tmp/re/v580_open_eighth_system_ruling.md` | v580 | 5 | 1 | YES |
| `tmp/re/v649_family_sites_constants_chain_ruling.md` | v649 | 5 | 1 | YES |
| `tmp/re/v134_forwarder_residuals.md` | v134 | 4 | 4 | YES |
| `tmp/re/v161_quest_extra_residuals.md` | v161 | 4 | 4 | YES |
| `tmp/re/v289_extra_space_bundle.md` | v289 | 4 | 4 | YES |
| `tmp/re/v291_getter_thunk_scope.md` | v291 | 4 | 4 | YES |
| `tmp/re/v302_array_index_domain.md` | v302 | 4 | 4 | YES |
| `tmp/re/v746c_zword_calib.md` | v746c | 4 | 4 | YES |
| `tmp/re/v616_v615_self_correction_user0_read_ruling.md` | v616 | 4 | 3 | YES |
| `tmp/re/v253_port_saveslot_residuals5.md` | v253 | 4 | 2 | YES |
| `tmp/re/v267_process_havok_residuals14.md` | v267 | 4 | 2 | YES |
| `tmp/re/v277_re_port_bridge_map.md` | v277 | 4 | 2 | YES |
| `tmp/re/v591_notify_heuristic_negative_ruling.md` | v591 | 4 | 2 | YES |
| `tmp/re/v629_v628_1_pane_id_ruling.md` | v629 | 4 | 2 | YES |
| `tmp/re/v349_n5b_final_ruling.md` | v349 | 4 | 1 | YES |
| `tmp/re/v563_u2_page_switch_ruling.md` | v563 | 4 | 1 | YES |
| `tmp/re/v577_fa2_jmp_and_ff2_complete_ruling.md` | v577 | 4 | 1 | YES |
| `tmp/re/v176_esm_gate_spec2.md` | v176 | 3 | 3 | no |
| `tmp/re/v262_barter_pricing.md` | v262 | 3 | 3 | no |
| `tmp/re/v064_section7_remaining.md` | v064 | 3 | 3 | no |
| `tmp/re/v081_shader_ini_residual.md` | v081 | 3 | 3 | no |
| `tmp/re/v090_b350d8_triangle.md` | v090 | 3 | 3 | no |
| `tmp/re/v093_gmst_gt_residuals.md` | v093 | 3 | 3 | no |
| `tmp/re/v947_bsa_sticky_exe.md` | v947 | 3 | 3 | no |
| `tmp/re/v300_ini_three_layer_bundle.md` | v300 | 3 | 2 | no |
| `tmp/re/v590_id98_loop_survey_ruling.md` | v590 | 3 | 2 | no |
| `tmp/re/v724_font_table.md` | v724 | 3 | 2 | no |
| `tmp/re/v279_barter_formula_ledger_corrections.md` | v279 | 3 | 1 | no |
| `tmp/re/v407_st1_origin_ruling.md` | v407 | 3 | 1 | no |
| `tmp/re/v889_ap_scissor_clip.md` | v889 | 3 | 1 | no |
| `tmp/re/v948_status_report.md` | v948 | 3 | 1 | no |
| `tmp/re/v952_corpus_prep_blockers.md` | v952 | 3 | 1 | no |
| `tmp/re/v784_l2_runbook.md` | v784 | 3 | 0 | no |
| `tmp/re/v128_winmain_tail.md` | v128 | 2 | 2 | no |
| `tmp/re/v171_gt_candidates.md` | v171 | 2 | 2 | no |
| `tmp/re/v205_havok_ini_naming.md` | v205 | 2 | 2 | no |
| `tmp/re/v227_opcode_gt_names9.md` | v227 | 2 | 2 | no |
| `tmp/re/v962_tail_payload_bundle.md` | v962 | 2 | 2 | no |
| `tmp/re/v121_gt_corrections.md` | v121 | 2 | 1 | no |
| `tmp/re/v177_gt_slot_residuals2.md` | v177 | 2 | 1 | no |
| `tmp/re/v254_process_havok_residuals12.md` | v254 | 2 | 1 | no |
| `tmp/re/v794_menu_click_ids.md` | v794 | 2 | 1 | no |
| `tmp/re/v668_skillsmenu_scope.md` | v668 | 2 | 0 | no |

## 4 主張以上の先頭 50 件（停止条件の根拠）

```text
tmp/re/v316_v313_residuals.md markers=168 sections=15
tmp/re/v721_text_draw_canon.md markers=141 sections=49
tmp/re/v313_save_ess_boundary_followup.md markers=118 sections=16
tmp/re/v910_scroll_layout.md markers=110 sections=23
tmp/re/v311_label_dispatch_crosscheck.md markers=94 sections=8
tmp/re/v317_v315_residuals.md markers=93 sections=16
tmp/re/v863_ab_misc.md markers=92 sections=19
tmp/re/v309_saveheader_followup.md markers=92 sections=15
tmp/re/v939_crea_tag_triage.md markers=88 sections=10
tmp/re/v129_shader_slot_residuals.md markers=85 sections=26
tmp/re/v942_facegen_apply.md markers=83 sections=17
tmp/re/v933_crea_matrix.md markers=82 sections=13
tmp/re/v159_renderer_residuals.md markers=80 sections=17
tmp/re/v319_v317_static_residuals.md markers=79 sections=11
tmp/re/v314_v310_residuals.md markers=76 sections=6
tmp/re/v312_phase2_gate_verification.md markers=74 sections=17
tmp/re/v927_anim_struct.md markers=70 sections=10
tmp/re/v327_v324_residuals_ruling.md markers=69 sections=19
tmp/re/v666_hair_eye_apply_path.md markers=66 sections=30
tmp/re/v323_v319_residuals_ruling.md markers=66 sections=14
tmp/re/v926_biped_slots.md markers=64 sections=20
tmp/re/v670_hair_list_build.md markers=60 sections=10
tmp/re/v943_xesp_xrgd.md markers=59 sections=16
tmp/re/v315_v312_residuals.md markers=59 sections=13
tmp/re/v911_scroll_slider.md markers=55 sections=20
tmp/re/v318_v314_residuals.md markers=54 sections=8
tmp/re/v677_toggle_value_text.md markers=51 sections=10
tmp/re/v679_wrap_rules.md markers=49 sections=23
tmp/re/v185_gameplay_residuals56.md markers=49 sections=18
tmp/re/v325_v318_residuals.md markers=49 sections=11
tmp/re/v729_random_reset.md markers=48 sections=12
tmp/re/v934_bmdt_census.md markers=48 sections=11
tmp/re/v310_warnings_flush_residuals.md markers=48 sections=7
tmp/re/v749_input_names.md markers=48 sections=7
tmp/re/v940_skin_struct.md markers=47 sections=18
tmp/re/v945_anim_groups.md markers=47 sections=11
tmp/re/v203_esm_alarm_residuals2.md markers=46 sections=8
tmp/re/v924_npc_record_matrix.md markers=45 sections=14
tmp/re/v683_mouseover_any.md markers=45 sections=11
tmp/re/v936_attach_nodes.md markers=44 sections=13
tmp/re/v690_disablefade_mouseover.md markers=44 sections=12
tmp/re/v320_ess_dynamic_phaseA.md markers=44 sections=8
tmp/re/v745a_d10_9slice_uv.md markers=43 sections=14
tmp/re/v368_font_vertical_ruling.md markers=43 sections=7
tmp/re/v191_engine_gameplay_residuals.md markers=42 sections=18
tmp/re/v173_small_residuals2.md markers=42 sections=14
tmp/re/v343_bundle_X_ruling.md markers=42 sections=10
tmp/re/v691_appearance_apply.md markers=42 sections=10
tmp/re/v328_ess_phaseB_ruling.md markers=42 sections=6
tmp/re/v800_user3_persistence.md markers=41 sections=18
```
