# docs/data — データ表 17 本の索引

`docs/data/` は corpus 索引（A 系 6 本）・値表（B 系 6 本）・グローバル表（追加 5 本）の計 **17 TSV** を置く正典データ置き場。指示文の「16 本」は 12+4 の数え方だが、出力指定の 5 ファイル（books/formids/pixel_runs/nif_blocks/sound_records）を追加したため実数は 17 本。
列・供給元・生成コマンドをこのファイルに固定する。`値表:` front-matter 行の対象は A/B 系 12 本のみで、
追加 5 本はグローバル表としてこの README を索引にする。

## 共通規約

- 文字コード UTF-8 / 改行 LF / 1 行目ヘッダ / タブ区切り。
- `formid` は **8 桁ゼロ埋め小文字 16 進（`0x` なし）**（例: `000c7b33`）。
- `flags` は `0x` 付き 16 進で保持（books は u8 2 桁、sound は u16 4 桁）。
- 出所列は空にしない（A/B 系は `source`/`evidence`、books/sound は `evidence`、formids は `source_file`、pixel_runs は `commit`/`note`）。
- 生成器は `--out PATH` と `--check` を持ち、`--check` は再生成バイトと既存ファイルを比較する。

## A 系（索引）6 本 — `python3 scripts/gen_data_tsv.py --out docs/data`

| ファイル | 列 | 供給元 |
|---|---|---|
| `corpus_index.tsv` | file_id, filename, kind, title, split, parent, created | `tmp/re/v*.md` / `tmp/re/x*.md` front-matter（precheck 共用） |
| `claims.tsv` | claim_uid, file_id, seq, target, status, text | 同 front-matter の claims 要素 |
| `targets.tsv` | target, target_kind, claim_uid | claims の target（`-` は `other`） |
| `evidence.tsv` | file_id, evidence_path, note | front-matter の evidence トークン |
| `ids_ledger.tsv` | id, filename, kind, state, owner, alias_of, created | `tmp/re/_ids/ledger.tsv` |
| `open_questions.tsv` | claim_uid, file_id, target, reason | refuted claims（hub 反証索引 / `v1001_refuted_detail.md`） |

## B 系（値表）6 本 — `python3 scripts/gen_value_tables.py`

| ファイル | 列 | 供給元 |
|---|---|---|
| `biped_slots.tsv` | slot, name, bmdt_bit, body_local_index, source | `tmp/re/v926_biped_slots.md` / `tmp/re/v936_attach_nodes.md` |
| `attach_slots.tsv` | slot, slot_name, bmdt_bit, attach_index, attach_node, human_node, beast_node, source | `tmp/re/v936_attach_nodes.md` |
| `anim_groups.tsv` | index, name, action_class, slot_index, category, note0, note1, note2, note3, note4, table_va, name_va, source | `tmp/re/v945_anim_groups.md` |
| `facegen_sliders.tsv` | slider_id, pane_slot, pane_name, kind, selector, control_index, label, source | `tmp/re/v980_facegen_struct_s1.md` |
| `user_traits.tsv` | trait, id_hex, set_sites, read_sites, primary_meaning, source | `tmp/re/v797_user_traits.md` |
| `gmst_names.tsv` | name, type, default_value, value_desc, slot_va, register, dynamic, source | `tmp/re/s50_gmst_rows3.json` |

## グローバル表 5 本（追加・F）

| ファイル | 列 | 供給元 | 生成 / 検証 |
|---|---|---|---|
| `books.tsv` | formid, editor_id, flags, class, pages, has_hr, img_count, is_scroll, font, first_line, evidence | `docs/evidence/271/06_scroll_flags.md`, `03_35_books.txt`, `08_scroll_layout.md`, `docs/evidence/pilot_1a/31_pages_racefixed_log.txt`, `57_img_land.md`, `tmp/re/v917_hr_coverage.md`, `tmp/re/v900_longrun_book_pilot.md`, `Oblivion.esm:BOOK` | `python3 scripts/gen_books_tsv.py` |
| `formids.tsv` | formid, record_type, editor_id, cell_or_worldspace, role, source_file | `docs/evidence/293/README.md`, `302/README.md`, `306/real_gpu_report.txt`, `docs/evidence/271/07_scroll_harness.md`, `tmp/re/v924_npc_record_matrix.md`, `tmp/re/v946_pack_residual.md`, `tmp/re/v919_page_round.md`, ESM 実測 | `python3 scripts/gen_formids_tsv.py` |
| `pixel_runs.tsv` | run_id, date, device, resolution, region, mean_abs_diff, pct_over_10, commit, note | `docs/evidence/303/pixel_report.txt`, `docs/evidence/306/retry18/pixel_report.txt` | `python3 scripts/gen_pixel_runs_tsv.py` |
| `nif_blocks.tsv` | type, blocks, files, parent_types, child_types, classification, known_out_of_corpus, representative_path, note | `tmp/re/v969_nif_block_census.tsv`（バイト同一コピー、sha256 `3edd82f23159745fb286b21b4f55cfe7a4336a83d973403ca306981cb3e4b3de`） | 移設コピー（生成なし、`scripts/test_f_data_tables.py` がハッシュ一致を検証） |
| `sound_records.tsv` | formid, editor_id, record_type, sndx_size, sndd_size, flags, path, sndx_hex, min_attenuation, max_attenuation, freq_adjust, unknown3, unknown6, static_attenuation, stop_time, start_time, evidence | `tmp/re/v970_sound_paths.md` §1-b 代表 SOUN 表 | `python3 scripts/gen_sound_records_tsv.py` |

### books.tsv の定義

- 35 冊（strict 25 / provisional 10）。`class` は IMG 無し strict / IMG あり provisional。
- `pages` は post-scroll/IMG-land の既知回帰値（scroll は全 20 冊 pages=1、650 画像の 2 冊 `00003aa3`/`000228f1` は pages=2、`<hr>` 4 冊は `000c7b33`/`0008209a`/`00003aa3`/`000228f1`）。
- `font` は book base font `Kingthings_Regular`（全冊共通）。
- `first_line` は ESM `DESC` を `stripMarkup` 相当で整形した最初の非空行（画像トークンのみの行は除外、画像のみの本は空）。長大な 1 行本文はその全文。
- `has_hr` / `is_scroll` は 0/1。`is_scroll = flags & 0x01`。

### pixel_runs.tsv の定義

- `run_id` 命名規則: `<チケット>-<device>-<round>`。`device` は `emu`（エミュレータ）または `real`（実機）、`round` は試行名（`1`, `retry17`, `retry18` 等）。
  例: `303-emu-1`, `306-real-retry17`, `306-real-retry18`。同一実行の領域別行は同じ `run_id` を共有し、主キーは `(run_id, region)`。
- `region`: `book_paper` / `book_full` / `native_full` / `npc_region`。
- `mean_abs_diff` / `pct_over_10` は pixel_report の実測値をそのまま保持し丸めない（`pct_over_10` の `%` 記号は除く）。
- `note` に比較相手（同一プロセス / 別プロセス）と baseline ファイル名を書く。NPC region は屋外 NPC の NavMesh 歩行による位置差を含む旨を明記する（303 は静的撮影で歩行差なしと明記）。

### sound_records.tsv の定義

- `tmp/re/v970_sound_paths.md` の代表 SOUN 表 4 件を転記（再解析しない）。`formid`/`editor_id`/`path` は MD の name/formid/FNAM。
- `sndx_size=12` / `sndd_size=0` は MD §1-b の SNDX 12 B・SNDD 8 B の構造と、代表 4 件が static/stop/start を持つ SNDX 側であることによる。`sndx_hex` は MD に SNDX バイト列がある 3 件のみ、`AMBRCricketsMania01` は MD に無いため空。
- `unknown3`/`unknown6` は MD に `unk`/`unk2` の記載がある行のみ値を持ち、他は空。MD に無い値は推定で埋めない。

### nif_blocks.tsv の扱い

- `tmp/re/v969_nif_block_census.tsv` と完全同一バイト（9 列 121 行）。**`v969` の正本は `tmp/re/v969_nif_block_census.tsv`、`docs/data/nif_blocks.tsv` は写し（コピー）**。二重管理だが、前者は corpus の証跡（v969 front-matter evidence 参照）、後者は `docs/data/` の供給表という役割の違いがあり、元ファイルは消さない。

### formids.tsv の補足

- `00023777` は ESM 上 `CELL`（CellChild GRUP label `0x00023777` の疑似 persistent cell、配下に persistent ACHR 224 体）。個々の persistent ACHR は `role` に従い ACHR 行で登録する。
- `role=test_subject` は現行の有効な被験体（VajhiraRef / HuntingTailRef と各 base NPC_）、`reference` は旧候補・参照先・BOOK/CELL/M'aiq などの検証参照。

## app 参照の一致テスト（#308 §2b）

B 系値表のうち app が参照する 3 本は、enum / 表を app 側に残したまま、ホストテストが `docs/data/*.tsv` を実行時に読み、app の値と一致することを検証する。テストは repo root を cwd にして実行する（`tools/host_tests/run_host_tests.sh` は `cd` 後に実行する）。TSV の行順・名前・ビットを変えると対応テストが落ちる。

| TSV | 一致テスト（`app/src/main/cpp/tests/`） | 突合内容 |
|---|---|---|
| `biped_slots.tsv` | `app_ref_consistency_tests.cpp`「biped_slots.tsv matches EquipSlot enum order and BMDT bits」 | 16 行の `slot` / `name` / `bmdt_bit` / `body_local_index` と `EquipSlot` 列挙順、`armorBipedToSlot(1<<slot)` |
| `anim_groups.tsv` | `animation_s234_tests.cpp` `S2_TableMatchesCanonicalTsv` | 43 行の `name` / `action_class` / `slot_index` / `category` / `note0..4` と `animGroupTable()` |
| `facegen_sliders.tsv` | `app_ref_consistency_tests.cpp`「facegen_sliders.tsv matches 90 slider bindings/panes/labels」 | 90 slider の builder 順、`pane_slot` / `pane_name`、`selector` / `control_index`（`chargenSliderBindings()`）、`non_morph` のラベル |

`item_factory` の BMDT ビットは `armorBipedToSlot` 経由なので `biped_slots.tsv` テストが同じマッピングを守る。
