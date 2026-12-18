# 裁定 9 併合ログ（8 主張未満の子を 1 回転で畳む）

計測日: 2026-12-18。対象 8 hub の子 28 → 20、void 8。CI ゲート: `51e55bcb` の Android CI run 825 success / Real-data gates run 364 success を確認後に実施・commit。

## 併合前後（partition 子数）

```text
hub                          before  after  void (alias_of)          active children claims (after)
v904_img_rules.md               8      7    v973 -> v972             v972=15, v974=17, v975=14, v976=13, v977=21, v978=13, v979=11
v928_facegen_struct.md          4      4    -                        v980=84, v981=10, v982=8, v983=11
v944_pack_states.md             5      4    v988 -> v987             v984=377, v985=23, v986=10, v987=15
v521_registry_map_ruling.md     2      1    v990 -> v989             v989=17
v779_bhk_residuals.md           2      1    v992 -> v991             v991=10
v284_v61_headless_relabel.md    3      1    v993 -> v994, v995 -> v994  v994=9
v347_bundle_BB_ruling.md        2      1    v997 -> v996             v996=9
v349_n5b_final_ruling.md        2      1    v999 -> v998             v998=8
---------------------------------------------------------------
合計                           28     20    8 void
```

- 裁定 9 の列挙 6 件（v990/v992/v993/v995/v997/v999）に加え、同じ条件（8 主張未満）の **v973(4) と v988(6) も追加検出**して併合。v991(7) は v992(3) を吸収して 10 主張。
- v993 は先頭子で直前兄弟が無いため、隣接する後続の v994 へ併合（本文順 v993→v994→v995 を保持）。
- 併合後の子 claims 最小 8、最大 377（v984 は元々 >60 の既存子で併合なし）。併合対象の結果は最大 17 主張（<=60 の据え置き条件に非該当）。
- 各 hub の `children` を更新、refuted 索引表の子 id を張り替え（行数一致 1/1/2/0/0/0/0/0）。void id は台帳 state: void、alias_of に併合先。void ファイルは削除。
- 本文パーティション総バイト一致（併合後の生存子を元順で連結 == 分割前本文）:
  v904 9542 / v928 30227 / v944 53004 / v521 6745 / v779 8364 / v284 7874 / v347 3811 / v349 3644 B。

## 裁定 10 台帳

- `tmp/re/_ids/ledger.tsv` 列: `id, filename, kind, state, owner, alias_of, created`（824 行）。
- `created` は各 current path の最初の commit 日時（`git log -n 20000 --reverse --name-only --no-renames -- tmp/re` の ISO 8601）。欠落 0 行。void 8 行は state=void / alias_of 設定。
- `tmp/re/_ids/next.txt` は `v1000` / `x006`（4 桁 id をそのまま使用、3 桁既存は維持）。

## 受入ログ

- `docs/evidence/308/ruling9_merge_acceptance.log`: 8 hub body 再構成一致・void 不在・active 子 claims>=8・rd 索引行数一致・ledger 7 列/824 行/void 8/created 欠落 0・corpus 814 件 fm failures 0・all_ok True。
- `docs/evidence/308/ruling9_merge_precheck.log`: `python3 scripts/precheck.py` → `precheck: OK (1 warning(s))` EXIT=0（WARN は他レーン `renderer.cpp` のみ）。
- `tmp/re/v971_split_plan.tsv`: 対象 8 行の planned_children を最終子数（7/4/4/1/1/1/1/1）へ更新。
