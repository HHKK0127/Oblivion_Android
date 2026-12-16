# #295 FaceGen 配列の意味確定（FGGS / FGGA / FGTS）

計測日: 2026-12-16。正典: `Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`Oblivion.exe` 1.2.0.416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`Oblivion - Misc.bsa` の `facegen\si.ctl`。
根拠: `tmp/re/v928_facegen_struct.md`（Lane R）、`tmp/re/v937_si_ctl.md`（Lane AE）、`tmp/re/v938_egm_targets.md`（Lane AB）。

## 3 配列の割り当て（受入）

| 配列 | バイト長 | 要素 | 形状/テクスチャ | 対称/非対称 | 対応スライダ番号 | si.ctl 供給元 | 差の吸収 |
|---|---:|---:|---|---|---|---|---|
| `FGGS` | 200 B | f32 × 50 | 形状（geometry） | 対称（symmetric） | Shape 1..55（UI 順、control 0..54） | group0（56 controls × 50 weights、55×50 使用） | rank 50。55−50=5 は 55 本の線形従属として吸収（個別欠落なし）。group0[55] は UI 未使用 |
| `FGGA` | 120 B | f32 × 30 | 形状（geometry） | 非対称（asymmetric） | なし（0 本。UI 非参照） | group1（26 controls × 30 weights、26×30） | UI selector は 0/1・param3=0 で k=0/2 のみ。FGGA(k=1) と group1 は chargen UI 経路から呼ばれない |
| `FGTS` | 200 B | f32 × 50 | テクスチャ（texture） | 対称（symmetric） | Tone 1..29（UI 順、control `{0..19,22..26,28..31}`） | group2（33 controls × 50 weights、29×50 使用） | rank 29。未使用 4 本（20,21,27,32）。「29−30=−1」は FGGA 30 要素との誤対応で、実経路に落ち先なし |

- 全 2482 NPC_ で `FGGS` 200 B / `FGGA` 120 B / `FGTS` 200 B / `FNAM` 2 B。`FCLR` は ESM 全走査で 0 件（存在しない）。 [確定(命令)]
- 形状/テクスチャの割り当ては si.ctl の mode 数（50/30/50/0）・`FUN_005539e0` の `k = selector*2 + param3`（Shape selector 0 → k=0 = FGGS、Tone selector 1 → k=2 = FGTS）・EGM/EGT ヘッダ（S=50/A=30、S=50/A=0）の一致による。 [確定(命令)]
- UI スライダ 90 本は Shape 55 + Tone 29 + 非モーフ 6（Age/Complexion/Red/Green/Blue/Length、配列に対応しない）。Shape/Tone とも UI スライダ 1 本が 1 レコードではなく si.ctl entry の重み行による 1×50 の線形写像。 [確定(命令)]
- Shape の 55 本は group0 の control 0..54 に重複なく対応。group0 行列（56×50、UI 使用 55×50）の rank は 50。Tone の 29 本は group2 の control 集合 `{0..19,22..26,28..31}` に対応し rank 29。 [確定(命令)]
- 数列の範囲: si.ctl の重みは 0..1 に収まらない（5230 個中 2434 個が範囲外）。スライダ UI の値域は XML で 0..1、xdefault=2.0 が 15 本、Tone の目標係数は `20*user0 - 10`（-10..+10）。 [確定(命令)]

## 関連フィールド

- `FNAM`（NPC_、2 B、u16 LE）: 全 2482 件。RACE の `SNAM`（u16）と同系統で、2103/2482 が RACE 既定値と一致する（例: Khajiit `0x5B54`、Imperial `0x358E`）。読み書き箇所は `0x52829c` / `0x525a49` / `0x5232c0` / `0x525f59`。値の意味（顔色/肌トーン等）は未確定。 [部分確定]
- `SNAM`（NPC_ 側）は 8 B の faction/rank であり、RACE 側の 2 B `SNAM` とは別物。 [確定(命令)]
- `TRI`: ヘッダ `V,T,Q,LV,LS,X,ext,Md,Ms,K`。Imperial/Khajiit/Argonian で `Md`=36/35/35、`Ms`=6/6/8、`K`=461/319/1022。`Md` は表情・口形ラベル（`DispAnger1`..`VampireMorph` 等）、`Ms` は `BlinkLeft` 等の stat モーフ。`Ms` の `L` 合計は `K` に一致。ロードは `FUN_00559330`、stat 頂点は `FUN_00556800`。 [確定(命令)]
- 頂点変位の重み引数: `FUN_00558840` の `fVar4 = coeff[idx*stride] * param_4 * EGM_scale`。`param_4` は 1.0 経路あり。Shape は RACE+0xa0/+0xa4 の clamp、Tone は `20*user0 - 10`。 [部分確定]
- EGM/EGT/TRI の対象指定はヘッダに無くファイル名（NIF パス `.nif` を `.egm/.egt/.tri` に置換、`Meshes\` 前置）のみ。詳細は `tmp/re/v938_egm_targets.md`。 [確定(命令)]

## 未確認（#295 の範囲外として残る点）

- `FNAM` / RACE `SNAM` u16 の厳密な意味と head 生成時の上書き規則。
- `si.ctl` tail 314,160 B の数値的用途（構造は v937 で確定）。
- `FUN_00558840` の `param_4`/`param_5` の全呼び出し元での重み・アルファ値、`FUN_005c7800` の Tone 変更時呼び出しの描画理由。
