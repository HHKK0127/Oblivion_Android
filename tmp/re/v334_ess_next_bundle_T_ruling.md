id: v334
title: #109 次束T — v328 ESS残件10件の再判定
claim: 判定語は [確定] / [部分確定] / [未確定] / [確定負] を分離する。推測を確定扱いにしない。
status: confirmed
kind: 裁定
targets: 0xB333A0, 0x8C0, 0x45E220, 0xB33A98, 0x45DE08, 0x45FB50, 0x461BCC, 0x462290, 0x4622D2, 0x462B20, 0x464B7F, 0x465717
evidence: 確定, 部分確定, 未確定
created: 2026-11-08
split: none
claims:
  - {target: 0x74, status: hypothesis, text: "| 2 | `[部分確定]` | writerは `[+0x74]+0xC` のcountを出力し、readerは同値をformIDとして再マップする。count/formID同値の正体は未確定。 |"}
  - {target: 0x94, status: hypothesis, text: "| 3 | `[未確定]` | `+0x94` の初回更新ゲートは確定だが、save#2で実際に凍結されるか未観測。 |"}
  - {target: 0xB333A0, status: hypothesis, text: "| 4 | `[部分確定]` | セクションの境界・呼出列・WorldSpace ID Arrayの供給は確定。`[0xB333A0]`の正式な全体身元とGLOB/GMSTの命名は未確定。 |"}
  - {target: 0xB33A98, status: hypothesis, text: "| 5 | `[未確定]` | `dir[0]` の値と書出位置は確定。`[0xB33A98]+0x8C0`への値の生成元は未確定。 |"}
  - {target: 0x1C, status: hypothesis, text: "| 10 | `[未確定]` | `Δ=0x1C`のload側直接対応は追加サンプルまたは動的再発行が必要。 |"}
  - {target: 0x465717, status: hypothesis, text: "- `0x465717 -> call 0x45E220`: `+0x74`配列と`+0x78`配列を出力するindex writer。"}
  - {target: 0x46571A, status: hypothesis, text: "- `0x46571A -> call 0x45FB50`: `[0xB3BD00] -> 679480 count -> u32書出＋buffer` のwriter候補。"}
  - {target: 0x45E220, status: hypothesis, text: "- `0x45E220`のfitは`@822,978`からのみ成立し、先頭countは0、次のcountは3,437。"}
  - {target: 0x4622D2, status: hypothesis, text: "- `[確定]` writer側は`0x4622D2`で`[0xB333A0]+0x74`配列の`+0xC`を出力。v320実測値は5,527でchange record数と一致。"}
  - {target: 0x462B20, status: hypothesis, text: "- `[確定]` reader側`0x462B20`は同じu32をmod byte3再マップ→GetFormへ流す。"}
  - {target: 0x464B7F, status: hypothesis, text: "- `[確定]` `0x464B7F`で`[this+0xA4]==0`のときだけ`GetSystemTime`を呼び、`+0x94`へ書く。"}
  - {target: 0x94, status: hypothesis, text: "- `[未確定]` 2回目保存で`+0x94`が更新されない（frozen）かは、save#2の実測がないため未決。"}
  - {target: 0xB333A0, status: hypothesis, text: "### item4 — P8/P9のセクションと`[0xB333A0]`"}
  - {target: 0xB333A0, status: hypothesis, text: "- `[部分確定]` `441000/4410D0`等を含む呼出列は確定しているが、表①/②の正式なGLOB/GMST分類、および`[0xB333A0]`の正式な全体身元は未決。"}
  - {target: 0x462290, status: hypothesis, text: "- `[確定]` `0x462290`で`[[0xB33A98]+0x8C0]`をdir[0]として書く。実値は822,982で、index開始位置と一致する。"}
  - {target: 0xFF000800, status: hypothesis, text: "- `[確定]` reader側のクランプ値`0xFF000800`もv328で確認済み。"}
  - {target: 0x8C0, status: hypothesis, text: "- `[未確定]` `+0x8C0`へ822,982相当を作る上流（45F0F0生成リスト等）の因果は未追跡。"}
  - {target: 0xFEFFFFFF, status: hypothesis, text: "- `[未確定]` 残り4要素の正式名と、P1で現れる`0xFEFFFFFF` Player特殊枠の意味は未決。"}
  - {target: 0x461BCC, status: hypothesis, text: "- `[確定]` `0x461BCC`付近に探索失敗時の`[ebx+0x14]=0`経路がある。"}
  - {target: 0x14, status: hypothesis, text: "- `[確定]` v328_19は`E0`基準で、size readのdst=`E0+0x14`、`0x45DE08`の返却参照（`[esp+0x10]`、return時esp=`E0+4`）も`E0+0x14`となることを独立追跡している。"}
  - {target: 0x1C, status: hypothesis, text: "### item10 — Δ=0x1Cのload側直接対応"}
値表: claims.tsv#24749-24769, targets.tsv

# #109 次束T — v328 ESS残件10件の再判定

## 1. 範囲・制約

- 対象: `tmp/re/v328_ess_phaseB_ruling.md` §6 の10残件。最優先は item1 の trailer 先頭6B。
- 照合元: `tmp/re/v320_ess_dynamic_phaseA.md`、`tmp/re/v328_ess_phaseB_ruling.md`、`docs/RE_EXE_REPORT.md`。
- 本束ではオリジナルEXE/ESM/.ess検体/解析原本、移植側ソースを変更していない。既存probeの再実行・検体の再取得も行っていない。
- 判定語は `[確定]` / `[部分確定]` / `[未確定]` / `[確定負]` を分離する。推測を確定扱いにしない。
- v328成果物に転記された証拠を現時点の観測事実として扱い、直接バイトを再取得できない箇所は「既存成果物依存」と明記する。

## 2. 結論一覧

| item | 判定 | 今回の結論 |
|---:|---|---|
| 1 | `[部分確定]` | `@822,976` の `u32=2` は `45FB50` のTemp Effects系writerのcountと整合。続く `00 00` の所有・型は未確定。 |
| 2 | `[部分確定]` | writerは `[+0x74]+0xC` のcountを出力し、readerは同値をformIDとして再マップする。count/formID同値の正体は未確定。 |
| 3 | `[未確定]` | `+0x94` の初回更新ゲートは確定だが、save#2で実際に凍結されるか未観測。 |
| 4 | `[部分確定]` | セクションの境界・呼出列・WorldSpace ID Arrayの供給は確定。`[0xB333A0]`の正式な全体身元とGLOB/GMSTの命名は未確定。 |
| 5 | `[未確定]` | `dir[0]` の値と書出位置は確定。`[0xB33A98]+0x8C0`への値の生成元は未確定。 |
| 6 | `[部分確定]` | 28B/44B/36Bがcreated位置・再接続用であることは確定。7×u32の個別要素名とPlayer特殊枠は未確定。 |
| 7 | `[未確定]` | `tail==0` 分岐の探索失敗後にentryをどう扱うかは未確定。 |
| 8 | `[未確定]` | 256×192 RGB24相当のサイズは確定。RGB/BGR順は静的証拠だけでは決められない。 |
| 9 | `[確定]` | v328_19の独立esp追跡でsize readのdstと返却slotが同一と確定。v328 §6-9の残件表記は旧記載。 |
| 10 | `[未確定]` | `Δ=0x1C`のload側直接対応は追加サンプルまたは動的再発行が必要。 |

## 3. 最優先: item1 trailer先頭6B

### 3.1 観測事実

- v320 §4-2の実測区間は次のとおり。
  - change record列: `[150,364, 822,976)`、5,527件、崩れ0。
  - trailer候補: `822,976..822,982`、6B = `02 00 00 00 00 00`。
  - index: `@822,982` の `u32=3,437`、続く3,437×u32がfooter開始`836,734`まで完全fit。
- v328 §2-3では、保存側の呼出列が次のように記録されている。
  - `0x465717 -> call 0x45E220`: `+0x74`配列と`+0x78`配列を出力するindex writer。
  - `0x46571A -> call 0x45FB50`: `[0xB3BD00] -> 679480 count -> u32書出＋buffer` のwriter候補。
  - `0x45E220`のfitは`@822,978`からのみ成立し、先頭countは0、次のcountは3,437。
- よって、位置関係だけは次の形が最も強い。

```text
@822,976  02 00 00 00       = 45FB50側のu32 count候補
@822,980  00 00             = 45FB50側buffer/空payload/境界パディング候補
@822,982  6d 0d 00 00       = u32 3437。45E220側の第2配列count
                               （45E220側の第1countは@822,978のu32 0）
```

> 注意: 上のレイアウト図は、既存成果物に記録されたwriter呼出順とfit結果を併記するためのもの。`45FB50`の内部でcount後に何バイトをbufferとして書くかを今回直接再ダンプしていないため、`@822,980`の2Bを確定命名しない。

### 3.2 判定

- `[部分確定]` `@822,976`の`u32=2`が45FB50呼出に対応するcountである可能性は、呼出列・位置・値の一致で強く支持される。
- `[未確定]` 残る2Bが「空bufferの長さ/内容」「writer固有の2B要素」「境界上の別writerの先頭」のいずれかは、45FB50のread/write契約を全文で再確認しないと決着しない。
- `[確定負]` trailer全体を`45E220`の先頭から読む解釈は、v328_17のfit走査で否定される。`45E220`のfit開始は`@822,978`に限定される。
- したがって、旧v320の候補B「`[u16 nTables=2][u32 0]`」を正式採用することはできない。`u32 count=2`を含むwriter境界の方が現証拠に整合するが、2Bの帰属は保留する。

### 3.3 決着に必要な証拠

1. `45FB50`の関数全文で、count書出し後のbuffer長・要素幅・終端を確認する。
2. `679480/679630`のcount/buffer契約を、既存の帯域制約内で再確認する。
3. save#2または別セル数の実検体で、`45FB50`領域のcountが変化するか確認する。

## 4. 残り9件の照合

### item2 — dir[1]=5,527の二重解釈

- `[確定]` writer側は`0x4622D2`で`[0xB333A0]+0x74`配列の`+0xC`を出力。v320実測値は5,527でchange record数と一致。
- `[確定]` reader側`0x462B20`は同じu32をmod byte3再マップ→GetFormへ流す。
- `[未確定]` 同値が「countをformIDとして使う」のか、両者が別表の偶然の同値なのかは、save#2/複数セル検体なしでは決められない。
- 判定は `[部分確定]`。旧v328の残件を維持する。

### item3 — P6の実効果

- `[確定]` `0x464B7F`で`[this+0xA4]==0`のときだけ`GetSystemTime`を呼び、`+0x94`へ書く。
- `[確定]` `GetLocalTime`側は保存ごとの書出経路として別に存在する。
- `[未確定]` 2回目保存で`+0x94`が更新されない（frozen）かは、save#2の実測がないため未決。

### item4 — P8/P9のセクションと`[0xB333A0]`

- `[確定]` 95件表の終端`148,555`、212件表の終端`150,364`、change列の開始が連続する。
- `[確定]` `45E220`の第2配列はログ文字列`WorldSpace ID Array`と対応し、実データの3,437件にfitする。
- `[部分確定]` `441000/4410D0`等を含む呼出列は確定しているが、表①/②の正式なGLOB/GMST分類、および`[0xB333A0]`の正式な全体身元は未決。

### item5 — dir[0]供給元

- `[確定]` `0x462290`で`[[0xB33A98]+0x8C0]`をdir[0]として書く。実値は822,982で、index開始位置と一致する。
- `[確定]` reader側のクランプ値`0xFF000800`もv328で確認済み。
- `[未確定]` `+0x8C0`へ822,982相当を作る上流（45F0F0生成リスト等）の因果は未追跡。

### item6 — Δの7×u32要素名とPlayer特殊枠

- `[確定]` pass2はcreated系で28B/44B/36Bを読み、`>>12`のグリッド変換、セル/配列解決、再発行tailからの除去へ進む。
- `[部分確定]` 7×u32の先頭側が位置(x,y,z)を含むことは命令列・変換・照合から支持される。
- `[未確定]` 残り4要素の正式名と、P1で現れる`0xFEFFFFFF` Player特殊枠の意味は未決。

### item7 — pass2 tail==0分岐

- `[確定]` `0x461BCC`付近に探索失敗時の`[ebx+0x14]=0`経路がある。
- `[未確定]` その後にentryが削除・無効化・別経路再発行されるか、最終ファイルに何が残るかは、該当entryを持つ動的サンプルがないため未決。
- `flags==8`単独187件が本検体に生存することは、一般化された「bit3単独は常に削除」を否定するが、tail==0分岐の全帰結までは決めない。

### item8 — thumb RGB/BGR

- `[確定]` v320実測はthumb size `8+256×192×3=147,464`、幅256、高さ192、24bpp相当。
- `[未確定]` RGB/BGRの順序は、保存側の`×3B`コピーとD3Dサーフェス形式だけからは決められない。
- 実機CON表示との色比較、または帯域制約を満たすD3D format ctor解析が必要。

### item9 — P5 size返却dst

- `[確定]` v328_19は`E0`基準で、size readのdst=`E0+0x14`、`0x45DE08`の返却参照（`[esp+0x10]`、return時esp=`E0+4`）も`E0+0x14`となることを独立追跡している。
- よって「readファンクタのcleanup規約次第でdst/gotが未分離」という旧残件は解消済み。`FUN_004302B0`の全意味を未解析でも、dstスロット同一性は確定できる。
- `[確定負]` 「sizeが返却されない」というv307旧記載は成立しない。

### item10 — Δ=0x1Cのload側直接対応

- `[確定]` pass2 writer側では28Bブロックがcreated位置/余剰として扱われ、再発行時に除去される。
- `[確定負]` 本検体ではbit31立ちが0件で、44B経路の実例は存在しない。
- `[未確定]` 28Bのload側直接対応が36B読取帯に包含されるか、created flags/type組合せで別経路になるかは、本検体から決められない。

## 5. 既存成果物・docsとの不一致

1. `v320_ess_dynamic_phaseA.md` §7-1 item2はtrailerを候補A/Bとして保留している。v328では`45FB50`と`45E220`のwriter境界が追加されたが、2Bの帰属までは解けていないため、候補Bを確定化しない。
2. `v328_ess_phaseB_ruling.md` §6 item9は`FUN_004302B0`未解析を理由にdst同一性を残件化している。しかし同文書§2-4およびv328_19の独立esp追跡はdstと返却slotの同一性を明示している。本報告ではitem9を`[確定]`へ更新する。
3. `docs/RE_EXE_REPORT.md`には本ESS trailer固有の該当記載を確認できなかったため、docs側の追加矛盾は認定しない。

## 6. 追加解析が必要な項目

- 必須: item1（45FB50内部のcount後2B契約）、item3（save#2）、item7/item10（再発行・tail==0/created組合せ）、item8（RGB/BGR実機またはD3D format）、item2/item4/item5（複数検体・上流writer）。
- 優先度中: item6の7×u32要素名、item4のGLOB/GMST正式命名。
- 追加解析不要（現証拠で閉じる）: item9。`FUN_004302B0`の意味全体を別途調べる価値はあるが、#109 item9のdst同一性判定には不要。

## 7. 成果物・件数

- 成果物: `tmp/re/v334_ess_next_bundle_T_ruling.md`
- 対象件数: 10件
- 判定内訳: `[確定]` 1件（item9）、`[部分確定]` 4件（item1/2/4/6）、`[未確定]` 5件（item3/5/7/8/10）、`[確定負]`は主判定なし（item1/7/10等の従属負証拠を本文に記録）。
- 変更禁止対象: オリジナルEXE、ESM、.ess検体、解析原本、移植側ソースは未変更。
