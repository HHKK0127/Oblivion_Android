id: v902
title: v902 — depth の「手前」方向に依存する裁定の全数洗い出し（Lane 2・read-only）
claim: 5 tmp/re/v639_id_semantics_text_labels_ruling.md:77 click_past は depth の stackingtype 比較でヒット制御 結論（depth がヒットに効く）は生存、方向は再導出 なし
status: confirmed
kind: 裁定
targets: 0xFAB, 0x57E8C3, 0x592764, 0xFA5
evidence: 確定, 部分確定, 未確定
created: 2026-12-14
split: none
claims:
  - {target: 0xFAB, status: hypothesis, text: "`app/` は編集しない。検索語: `depth` / `0xFAB` / `translate.y` / `-0.008` / `z` / `手前` / `奥`。"}
  - {target: 0xFA5, status: hypothesis, text: "6  tmp/re/v624_trait_ids_haircolor_array_pane_creator_ruling.md:29  stackingtype(0xFA5)→depth(0xFAB) の z オーダー後処理  生存（方向を明言していない）  なし"}
  - {target: 0x5c, status: hypothesis, text: "tmp/re/v744_e7c0_fidiv.md:61,73             depth の直接寄与の証拠なし、描画順は幾何 z（+0x5c）       否定 [部分確定]"}
  - {target: 0xFAB, status: hypothesis, text: "+ | depth（訂正 2026-12-14） | `0xFAB` は translate.y に `-0.008×depth` で入る（0x592764 / 0x57E8C3）。"}
値表: claims.tsv#45894-45897, targets.tsv

# v902 — depth の「手前」方向に依存する裁定の全数洗い出し（Lane 2・read-only）

対象: `docs/RE_EXE_REPORT.md` と `tmp/re/*.md`（`tmp/re/00_numbering_ledger.md` は台帳なので別扱い）。
`app/` は編集しない。検索語: `depth` / `0xFAB` / `translate.y` / `-0.008` / `z` / `手前` / `奥`。

## 1. 前提が「値が大きいほど手前」の裁定

```text
#  場所                              内容                                                  (a) 小さい=手前に変えたとき        (b) land 済み app/ の依存
1  docs/RE_EXE_REPORT.md:4049        「depth | 描画深度。値が大きいほど手前」               反転する（定義そのもの）            なし
2  tmp/re/v674_background_occlusion.md:100  4049 を引用して depth を解釈                     引用元が反転                       なし
3  tmp/re/v674_background_occlusion.md:115  背景 rect=1 に内容 3〜10 を重ねる＝内容が上          **生存しない**（1 が最前面になり背景が内容を覆う）  なし
4  tmp/re/v688_scroll_marker.md:154  「depth=6（root 1 / top-bottom 4）で矢印の上・他要素の下」  **反転**（root 1 が top/bottom 4 より手前）  なし
5  tmp/re/v639_id_semantics_text_labels_ruling.md:77  click_past は depth の stackingtype 比較でヒット制御  結論（depth がヒットに効く）は生存、方向は再導出  なし
6  tmp/re/v624_trait_ids_haircolor_array_pane_creator_ruling.md:29  stackingtype(0xFA5)→depth(0xFAB) の z オーダー後処理  生存（方向を明言していない）  なし
7  tmp/re/v270_menu_params_bundle.md:143  −0.008d = depth→z（奥行き）オフセット [確定]        生存（方向を明言していない）        なし
```

## 2. 逆向き（depth は描画順に寄与しない）の裁定

```text
場所                                        内容                                                     判定
tmp/re/v738_depth_apply.md:223              depth は translate.y（視線軸）→ z バッファで前後が決まる   z バッファ肯定 [部分確定]
tmp/re/v744_e7c0_fidiv.md:61,73             depth の直接寄与の証拠なし、描画順は幾何 z（+0x5c）       否定 [部分確定]
tmp/re/v746a_depth_order.md:37               寄与する証拠は無い（別軸の視差）。否定                     [部分確定]（UI カメラ向き未読）
tmp/re/v721_text_draw_canon.md:643          depth は描画順に寄与しない（別軸視差）                    [部分確定]
tmp/re/00_numbering_ledger.md:209,235,630   v738/v746/v785 の要約（depth は順序に効かない）          台帳
```

→ **canon は 2 方向に割れている**。v738 は「z バッファに入るので前後が決まる」、v744/v746/v721/v785 は
「寄与しない」。どちらも `[部分確定]` で、決め手は **UI カメラの向き（未読）**。

## 3. land 済みコードの依存

```text
rg -n "\bdepth\b" app/src/main/cpp/ui/ app/src/main/cpp/engine/
→ ui/ は 0 件。engine/ のヒットは 3D の depth buffer（occlusion_culler / batch_renderer / retro_filter）で UI 無関係。
```

- UI の depth を読むコードは **無い**。旧方向に依存した land 済みコードは **0 件**。
- 依存があるのは、いま未 commit の z 順変更（`render()` の footer→body 入れ替え）だけ。

## 4. 陰性対照（4 値で観測遮蔽を再現できるか）

```text
depth: paper 30 / window 1 / body text 2 / footer 6
「小さい=手前」: 本文(2) が footer(6) より手前、footer が紙(30) より手前 → 46/48 の
                  「quad の内側に本文インク」と整合
「大きい=手前」: 紙(30) が最前面 → 紙が本文も footer も覆い、画面が成立しない
                  → 同じ画像（紙が見え、本文と footer も見える）と矛盾
```

- 後者は画像の内容と矛盾するので、**「大きい=手前」は成立しない**。
- ただし 46/48 は port の描画結果であり、原作の z 順の直接証拠ではない。port では text の batch が
  quad より後になるため、depth を使わなくても本文が quad の上に出る。**原作の順序は depth の
  向き（未確定）に依存する**。

## 5. 4049 の訂正文案（置換ではなく追記）

```text
| depth | 描画深度 `<depth>`。値が大きいほど手前 |
+ | depth（訂正 2026-12-14） | `0xFAB` は translate.y に `-0.008×depth` で入る（0x592764 / 0x57E8C3）。
+   描画順への寄与は [未確定]: v738 は「z バッファで前後が決まる」、v744/v746/v721/v785 は
+   「寄与しない（別軸の視差）」。決め手は UI カメラの向き（未読）。book_menu の 4 値
+   （紙 30 / 窓 1 / 本文 2 / footer 6）は「小さい方が手前」を意図した配置と整合する。
+   旧記述「値が大きいほど手前」は、紙 30 が最前面になるため原文のままでは成立しない。 |
```

## 6. 停止条件の判定

- 旧方向に依存する land 済み app/ コード: **0 件**（§3）。修正は不要。
- 未 commit の z 順変更だけが依存。裁定（小さい=手前）を採るならそのまま commit、
  canon の「寄与しない」を採るなら revert。
- `docs/RE_EXE_REPORT.md:4049` の訂正は本稿では行わない（列挙のみ）。

## 7. 収束（2026-12-14 裁定）

- book の 3 要素では 2 解釈が同じ結果に落ちる:
  - 「小さい方が手前」: 本文 2 < footer 6 → 本文が手前
  - 「depth は寄与しない（document 順）」: footer(150..276) は window(75..148) より後に append → 本文が手前
- したがって z 順 commit は**未決の向きに依存しない**（outcome-invariant）。根拠は document 順
  （v738 の AttachChild append、ソートキー否定）で、XML の子順から直接読める。
- `docs/RE_EXE_REPORT.md:4049` の訂正は**保留**。向き自体は UI カメラの向きが読めるまで未決。
- 反転で生存しない 2 件は「depth を根拠にしない」方向で書き換え候補に積む:
  - `tmp/re/v674_background_occlusion.md:115`（背景 1 に内容 3〜10 を重ねる＝内容が上）
  - `tmp/re/v688_scroll_marker.md:154`（root 1 / top-bottom 4 / marker 6 の順）
