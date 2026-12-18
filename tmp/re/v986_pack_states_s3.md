id: v986
title: 判定
claim: 判定
status: hypothesis
kind: 裁定
targets: 0x569020, 0x11D, 0x655011, 0x5f1590, 0x64b650, 0x5e0340, 0x9761C
evidence: v954_claim_audit.tsv
parent: v944
split: none
created: 2026-12-18
claims:
  - {target: 0x569020, status: hypothesis, text: "条件2 0x569020 の判定順・フラグ/時間/CTDA・+0x11D との関係"}
  - {target: 0x569020, status: hypothesis, text: "→ PASS（§2.3、§2.1。0x569020 は +0x11D 非参照でパッケージ選択のみ）"}
  - {target: 0x11D, status: hypothesis, text: "条件3 状態 +0x11D の全数と遷移（0..10、遷移元/先、setter、プリアクション、正規化、保存/復元）"}
  - {target: 0x655011, status: hypothesis, text: "→ PASS（§4.1-4.2、0x655011/0x655e95/0x655ea9、0x567561（type21→分類21）/0x567579（type23→分類24））"}
  - {target: 0x5f1590, status: hypothesis, text: "条件5 中断・再開（bit11 割り込み、bit9 PC 近傍継続、0x5f1590 切替、+0x11D 非リセット、save/load 1B 復元、clone コピー）"}
  - {target: 0x64b650, status: hypothesis, text: "→ PASS（§5.1-5.2。ただし 0x64b650 呼出し元・0x5f1590 呼出し元の個別用途は部分確定）"}
  - {target: 0x5e0340, status: hypothesis, text: "→ PASS（§6.1-6.2。0x5e0340/0x5692e0 の通常更新での起動契機は部分確定）"}
  - {target: 0x569020, status: hypothesis, text: "条件7 0x569020 が状態機械入口でない旨と正しい入口（0x629b70/0x650030/0x654d00/0x654f10/0x655590/0x655bf0/0x656c90）"}
  - {target: 0x9761C, status: hypothesis, text: "条件8 陰性対照（Wander 0x9761C vs Travel 0x970E2 の action 列と状態書込み差、件数0型 12..32、不正型、CTDA 空の真返し）"}
  - {target: 0x569020, status: hypothesis, text: "- 既存 v932 との差: v932 は PKDT flags/PKDT type 分布と 0x569020 の大枠・ゲート 0x629b70 の state 0/4/9・状態値の一部即値（0/1/4/6/9）まで。本調査は (a) 0x11D の全数 0..10 と全 setter 呼出し、(b) `0x650030`/`0x654f10`/`0x655590`/`0x655bf0`/`0x656c90` のジャンプ表実測、(c) 状態 5 の 3 書込箇所と type21/23 への帰着、(d) save 1B 復元と clone コピー、(e) PKID 末尾 append による first-match、(f) 型 12..32 の分類・不正型警告文字列、を追加した。[確定(命令)＋部分確定]"}
値表: claims.tsv#50733-50742, targets.tsv

## 判定

```text
条件1 PKDT 型 0..11 分布 + 代表 FormID 3 件/型（実 ESM、v932 一致）
      → PASS（§1、/tmp/opencode/v944_probe_out.txt、7209 件、未知長 0、型 0..11 のみ）
条件2 0x569020 の判定順・フラグ/時間/CTDA・+0x11D との関係
      → PASS（§2.3、§2.1。0x569020 は +0x11D 非参照でパッケージ選択のみ）
条件3 状態 +0x11D の全数と遷移（0..10、遷移元/先、setter、プリアクション、正規化、保存/復元）
      → PASS（§3.1-3.7、0..10 の全値確認、16 超なし）
条件4 状態 5 の生成条件とパッケージ型（全 3 書込箇所、type 21/23、ESM 0 件）
      → PASS（§4.1-4.2、0x655011/0x655e95/0x655ea9、0x567561（type21→分類21）/0x567579（type23→分類24））
条件5 中断・再開（bit11 割り込み、bit9 PC 近傍継続、0x5f1590 切替、+0x11D 非リセット、save/load 1B 復元、clone コピー）
      → PASS（§5.1-5.2。ただし 0x64b650 呼出し元・0x5f1590 呼出し元の個別用途は部分確定）
条件6 優先順位（PKID append 順 first-match、優先度フィールドなし、スケジュールはフィルタ）
      → PASS（§6.1-6.2。0x5e0340/0x5692e0 の通常更新での起動契機は部分確定）
条件7 0x569020 が状態機械入口でない旨と正しい入口（0x629b70/0x650030/0x654d00/0x654f10/0x655590/0x655bf0/0x656c90）
      → PASS（§2.2）
条件8 陰性対照（Wander 0x9761C vs Travel 0x970E2 の action 列と状態書込み差、件数0型 12..32、不正型、CTDA 空の真返し）
      → PASS（陰性対照 1・2）
```

- 既存 v932 との差: v932 は PKDT flags/PKDT type 分布と 0x569020 の大枠・ゲート 0x629b70 の state 0/4/9・状態値の一部即値（0/1/4/6/9）まで。本調査は (a) 0x11D の全数 0..10 と全 setter 呼出し、(b) `0x650030`/`0x654f10`/`0x655590`/`0x655bf0`/`0x656c90` のジャンプ表実測、(c) 状態 5 の 3 書込箇所と type21/23 への帰着、(d) save 1B 復元と clone コピー、(e) PKID 末尾 append による first-match、(f) 型 12..32 の分類・不正型警告文字列、を追加した。[確定(命令)＋部分確定]

---

