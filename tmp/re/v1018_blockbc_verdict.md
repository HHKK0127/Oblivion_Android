id: v1018
title: v1018 — BlockB +0x34 と BlockC 密度の要否判定（#295 残差 (c)(d)、S2/S6/S7/head[1..8] には不要）
claim: si.ctl tail の BlockB +0x34（4 B）と BlockC 密度は、v1012 が確定した FaceGen 残段 S2 / S6 / S7 / head[1..8] のいずれからも消費されない。S2 は si.ctl tail を使わず（v1012 §3.2）、S6 は FGTS x_2・EGT ファイル・head[0] ICON 由来 DDS パス・gender/age のみ、S7 は TRI Md/Ms・animData C 配列・メッシュ頂点のみ、head[1..8] は RACE head section の INDX/MODL/ICON とサイドカー MODL のみを入力とする。EXE 側でも BlockB/BlockC 密度の読み手は静的走査で 0（書込のみ）であり（v1002 §2.3、v1007 §4）、#295 の残差 (c) BlockB +0x34 と (d) BlockC 密度・BlockB・T+0xa54 は残段実装に不要。
status: confirmed
kind: 記録
targets: 0x5539e0, 0x558840, 0x5551c0, 0x555a80, 0x55d4c0, 0x5551c0, 0x6ee270, 0x6ee458
evidence: tmp/re/v1012_facegen_stages.md, tmp/re/v1002_facegen_remaining.md, tmp/re/v1007_288_design.md
created: 2026-12-19
split: none

# v1018 — BlockB +0x34 と BlockC 密度の要否判定（裁定 T2）

計測日: 2026-12-19。read-only（`app/`・`rust/` は未編集、commit なし）。正典は `tmp/re/v1012_facegen_stages.md`、`tmp/re/v1002_facegen_remaining.md`、`tmp/re/v1007_288_design.md`。

## 判定

**BlockB +0x34（4 B）と BlockC 密度は不要。** FaceGen 残段（S2 / S6 / S7 / head[1..8]）の入力表（v1012 §1）に si.ctl tail の BlockB / BlockC は現れず、tail を参照するのは BlockA 経由の S4/S6 age 系のみで、S2 は tail を使わない（v1012 §3.2）。`v1002 §2.3` の「BlockC 密度 / BlockB / T+0xa54 派生行列は `FUN_006ee270` が書くのみで EXE 内の読み手は静的走査 0」[確定(命令)(negative)]、`v1007 §4` の不要判定とも一致する。

## 根拠（1 行）

S2 は係数ブロックと EGM/EGT 再適用のみ、S6 は FGTS/EGT/head ICON DDS/gender/age のみ、S7 は TRI Md/Ms と animData C 配列とメッシュ頂点のみ、head[1..8] は RACE head の INDX+MODL+ICON とスロット別サイドカーのみを読み、tail BlockB +0x34 および BlockC 密度を読む段が無い（v1012 §1・§3.2、v1002 §2.3）。

## 帰結

- 追加の実命令確定は行わない（裁定 T2「不要なら解析しない」）。
- tsumugi `#295` は **done 提案**: 残差 (c) BlockB +0x34 の 4 B と (d) BlockC 密度・BlockB・T+0xa54 の用途は、FaceGen 残段（S2/S6/S7/head[1..8]）には不要。将来の外部ツール用途は [未確定] のまま残るが、本再実装の残段スコープ外。
