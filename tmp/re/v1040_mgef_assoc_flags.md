id: v1040
title: v1040 — #282 MGEF DATA+8 (Assoc Item) の actorValue / FormID 分岐規則
claim: 原作 EffectSetting の assoc@8（ESM DATA+8 → EffectSetting+0x60）は値の大小ではなく MGEF DATA flags で決まる。FormID 扱いは finalize FUN_00415960 が `(flags & 0x70000) != 0 && (flags & 0x180000) == 0`（bits16/17/18 のいずれか、かつ bits19/20 でない）のとき +0x60 を formID としてリマップする（0x415975 test 0x70000 / 0x41597C test 0x180000）。ActorValue 扱いは EffectItem 構築 FUN_00413130 が bit24 (0x01000000) のとき +0x60 を [EffectItem+0x14] へコピーする（0x4131B7 test 0x1180000 = bits24|20|19 / 0x4131C1 shr 24 + test cl,1）。両者は独立条件で、bit16-18+bit24 併記なら両方発火し得る。bit19/20 のみ・無ビットは +0x60 を formID にも AV にも使わない。実 ESM 145 MGEF で bit16=13(全 WEAP) / bit17=9(ARMO 8 + 0 が1) / bit18=39(CREA 33 + LVLC 2 + NPC_ 4) / bit24=59(assoc は 6..70 の観測) / bit19=3・bit20=5・bits16-20/24 無し=17(すべて assoc=0)、複数ビット該当=0。xEdit wbMGEFFAssocItemDecider も flags の bit16/17/18/24 で union を選び、実データでは原作と一致する（bit名は xEdit 名。UESP は bit20 を Use actor value、bit24 は unnamed で名称差あり）。現行 port の `av <= 200` 閾値は誤りで flags 判定へ置換が必要。なお runtime の flags は 0x416100 の所有権マスク merge 後で raw ESM と差があり得る。
status: confirmed
kind: 確定
targets: 0x415960, 0x415972, 0x415975, 0x41597C, 0x4131B4, 0x4131B7, 0x4131C1, 0x4131C9, 0x416100, 0x416870, 0x41CAC0, 0x00413130
evidence: 確定(命令), 確定(データ), 確定(資料)
created: 2026-12-24
split: none

# v1040 — #282 MGEF assoc@8 (actorValue / FormID) 分岐規則

計測日: 2026-12-24。read-only 解析。`app/`・`rust/`・`tools/` 非編集。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。
対象 ESM: `/mnt/d/re/Oblivion.esm`（277,504,985 B、MGEF 145 件）。
参照: `docs/evidence/esm_diff/MGEF.md`、`tmp/re/v242_opcode_gt_names11.md` §1/§7、`tmp/re/v256_opcode_gt_names12.md` §5.5、`tmp/re/v265_opcode_gt_names14.md` §7（UESP flags 19 名 + unnamed）、xEdit `Core/wbDefinitionsTES4.pas`（branch `dev-4.1.6`、`wbMGEFFAssocItemDecider`）。

## 1. 原作の規則（実命令）

ビット名は以下 **xEdit 名**（bit16 Use weapon / 17 Use armor / 18 Use creature / 19 Use skill / 20 Use attribute / 24 Use actor value）。UESP は **bit20 を Use actor value、bit24 は unnamed** とする名称差がある（v265 §7）。判定はビット番号で記述する。

レコード読込 `FUN_00416100` は ESM `DATA`（64B が 144 件、36B が DARK の 1 件）を `EffectSetting+0x58` に読み（DATA+0 → flags=`+0x58`、DATA+8 → assoc=`+0x60`）、さらに v242 §7.2/§7.5 の**フラグ所有権マスク merge** を行う: bits10-13/27 はファイル値（table1 used=1）、bits21-26 はファイル値（table2）、bits0-9/14/15-20 は old 値保持（used=0）、bit21 は常時クリア、oldBit24 が立っていれば bit24 と旧 AV（+0x60）を復元。したがって runtime の flags(+0x58) は raw ESM flags と差があり得、fresh 個体（登録 flags=0）では bits16-20 が立たないため FormID remap は登録オブジェクトに既に入っていた場合のみ到達する（v242 §7.5）。

### 1-a. FormID 扱い — finalize `FUN_00415960`

```text
415972: mov eax,[esi+0x58]      ; MGEF flags
415975: test eax,0x70000        ; bits16|17|18
41597a: je 0x415997             ; 無ければ formID 経路なし
41597c: test eax,0x180000       ; bits19|20
415981: jne 0x415997            ; いずれか立っていれば formID 経路なし
415983: push -1 / call 0x46b680 ; フォーム保留 formID
41598b: lea ecx,[esi+0x60]      ; ★ assoc フィールド
41598f: call 0x46bb20           ; formID リマップ（ポインタ化はしない）
```

→ **`(flags & 0x70000) != 0 && (flags & 0x180000) == 0`** のとき `+0x60` は **FormID**（WEAP/ARMO/CREA 等の参照）。
`0x41CAC0` は `test eax,0x70000` のみで `0x180000` を見ないため、`FUN_004471A0(+0x60)` で都度解決する経路との整合は **vanilla の相互排他（bits16-20/24 の複数該当 0）前提**（v242 §1.2）。

### 1-b. ActorValue 扱い — EffectItem 構築 `FUN_00413130`

```text
4131b4: mov edi,[eax+0x58]      ; MGEF flags
4131b7: test edi,0x1180000      ; bits24|20|19 ゲート（0x4131B7〜）
4131bf: mov ecx,edi
4131c1: shr ecx,0x18
4131c4: test cl,0x1             ; ★ bit24 (0x01000000) 単独検査
4131c7: je skip
4131c9: mov edx,[eax+0x60]      ; ★ MGEF+0x60 = assoc
4131cc: mov [esi+0x14],edx      ; EffectItem+0x14 へ AV としてコピー
```

→ **bit24 (0x01000000)** のとき `+0x60` を **ActorValue**（整数）として EffectItem に引き渡す。

### 1-c. 条件の独立性・どちらにも当たらない場合

- finalize の FormID 条件と bit24 の AV コピーは**独立**に評価される。bit16-18 と bit24 が併記された個体では、finalize が +0x60 を formID としてリマップしつつ、`FUN_00413130` が同じ +0x60 を AV として EffectItem+0x14 へコピーし得る（vanilla には複数該当 0）。
- bit19（Use skill）・bit20（Use attribute）のみの個体、および flags bits16-20/24 が全て 0 の個体は、finalize の FormID リマップも EffectItem の AV コピーも実行されない。→ assoc 値は formID にも AV にも解釈されない。
- `FUN_00413130` の `test edi,0x1180000` は **bit24|20|19** の合成マスクだが、直後の `shr 24; test cl,1` が bit24 単独を要求するため、実効条件は bit24（xEdit 名 Use actor value / UESP では unnamed）のみ。

## 2. 実 ESM 145 MGEF での検証

`Oblivion.esm` から MGEF レコード 145 件を全パースし、DATA flags bit と assoc@8 を実測:

```text
bit16 Use weapon    : 13 件  assoc は全て FormID → WEAP 13/13 一致
bit17 Use armor     :  9 件  assoc は ARMO 8/8 一致 + REAN(0x3a86a) のみ 0（assoc=0）
bit18 Use creature  : 39 件  assoc は CREA 33 / LVLC 2 / NPC_ 4 に全一致
bit19 Use skill     :  3 件  全て assoc=0（ABSK/DRSK/FOSK）
bit20 Use attribute :  5 件  全て assoc=0（ABAT/DGAT/DRAT/FOAT/REAT）
bit24 (Use actor value): 59 件 assoc は 6..70（観測範囲、0 なし。xEdit ActorValueEnum は -1 と 0..71）
bits16-20/24 無し    : 17 件  全て assoc=0（LOCK/OPEN/DIAR/DIWE/SUDG 等。bit23 のみ立つ POSN を含む）
複数ビット該当      :  0 件（bits16/17/18/19/20/24 は相互排他）
```

- bit16/17/18 の非 0 assoc 計 60 件は、その formID のレコード種別がすべて期待型（WEAP/ARMO/CREA/LVLC/NPC_）と一致。
- bit24 の assoc は 59 件すべて 6..70（**vanilla での観測範囲**。enum 全体は -1 と 0..71）。**`<=200` のような閾値ではなくビットが由来**。
- 例: BABO(0x91f) flags=0x22912（bit17）assoc=156266=0x2626A→ARMO、BWAX(0x1853) flags=0x12912（bit16）assoc=156278=0x26276→WEAP、Z001(0x3a86b) flags=0x42112（bit18）assoc=1531743=0x175F5F→CREA、Z004(0x3a86e) assoc=0x459AA→LVLC、REHE(0x188c) flags=0x1000870（bit24）assoc=8。

## 3. xEdit `wbMGEFFAssocItemDecider` との対応

xEdit `Core/wbDefinitionsTES4.pas`（branch `dev-4.1.6`）の関数:

```text
s := Container.ElementByName['Flags'].SortKey[False];
if s[17] = '1' then Result := 1      // Use weapon   → wbFormIDCk WEAP
else if s[18] = '1' then Result := 2 // Use armor    → wbFormIDCk ARMO
else if s[19] = '1' then Result := 3 // Use creature → wbFormIDCk CREA/LVLC/NPC_
else if s[25] = '1' then Result := 4 // Use actor value → itS32 ActorValueEnum
```

- 1-based `SortKey` 位置 17/18/19/25 はそれぞれ flags bit16/17/18/24 に対応（bit0 が先頭）。union 0 は `wbByteArray('Unknown',4)`。xEdit のビット名は bit20=Use attribute / bit24=Use actor value（UESP は bit20=Use actor value / bit24 unnamed）。
- したがって **xEdit も flags ビットで FormID/ActorValue を選ぶ**。実 ESM は上表の通り相互排他なので、原作規則と xEdit の判定は 145/145 一致する。
- 相違し得るのは mod が複数ビットを併記した場合:
  1. bit16-18 + bit19/20: xEdit は bit16/17/18 を優先して FormID 扱いにするが、原作 finalize は bit19/20 が立つと FormID 経路を止める。
  2. bit16-18 + bit24: xEdit の union は 1 選択（FormID）だけだが、原作は finalize の FormID リマップと `FUN_00413130` の AV コピーを独立に実行し得る。
- 原作基準の分類は独立 2 条件: FormID = `(bits16|17|18) && !(bits19|20)`、AV = `bit24`（両方成立し得る）。

## 4. 現行 port への含意（編集はしていない）

`app/src/main/cpp/assets/esm_reader.cpp:decodeMagicEffect` の `av <= 200` 分岐は **閾値が誤り**。flags で判定する必要がある:

```text
assocIsFormID = ((flags & 0x00070000) != 0) && ((flags & 0x00180000) == 0);
if (assocIsFormID)
    linkedFormID = assoc;          // FormID（vanilla は WEAP/ARMO/CREA/LVLC/NPC_）
if ((flags & 0x01000000) != 0)
    actorValue = assoc;            // ActorValue（vanilla の観測範囲 6..70）
// どちらも偽（bit19/20 のみ・無ビット）: vanilla は assoc=0 で formID/AV のどちらにも入れない
```

- 上記 2 条件は**独立した if**（`else if` にしない）: 原作では bit16-18 と bit24 が併記されると FormID リマップと AV コピーが両方発火し得る。vanilla 145 件は複数ビット 0 なので観測上は排他。
- **runtime flags の注意**: 原作の `FUN_00416100` は raw ESM flags をそのまま採用せず、所有権マスク merge を行う（bits16-20 は used=0 で登録オブジェクトの旧値を保持、bits21-26 はファイル値、oldBit24 なら bit24 と旧 AV を復元、bit21 常時クリア）。fresh 個体では bits16-20 が 0 のため FormID 経路に到達しない。port が raw ESM を読む段では raw flags で上記分類し、runtime 同一挙動が必要なら登録 flags との merge を別途再現する。
- `REAN`（bit17 かつ assoc=0）は linkedFormID=0 のまま（現行 `av<=200` では actorValue=0 になっていた点も訂正対象）。
- `av <= 200` は小さい FormID（≤200）を AV に誤判定し、将来 AV>200 のデータも取りこぼすため採用しない。

## 5. 判定表

```text
条件                                                         判定   根拠
-----------------------------------------------------------  -----  ---------------------------------------
1 FormID 条件が flags 由来（0x70000 && !0x180000）            PASS   §1-a（0x415972..0x41598F）
2 ActorValue 条件が bit24 由来                                PASS   §1-b（0x4131B4..0x4131CC）
3 実 ESM 145 件で分類が全件整合（multi=0, 非整合=0）          PASS   §2（bit16/17/18/24/19/20/なし）
4 xEdit decider と実データで一致、差分条件を明示              PASS   §3（SortKey s17/18/19/25、相違は mod のビット併記時のみ）
5 port の av<=200 が誤りであることの指摘と独立条件           PASS   §4
6 runtime は 0x416100 の flags merge 後で raw ESM と差あり得る PASS   §1 注記・§4（v242 §7.2/7.5）
```

## 6. 未確認・残点

- bit19（Use skill）/bit20（Use attribute）の assoc は vanilla 全件 0 なので、runtime の使い道は実データで区別できない。原作の 2 主要経路（finalize と EffectItem 構築）には乗らないことのみ確定。
- 登録オブジェクト（built-in EffectSetting 161 件）の flags と ESM 145 件の対応（ownership merge 後の実効 flags）は、本便の ESM 単体パース範囲外。v242 §7.2/§7.5 の merge 記述を引用。
- 広域の他の +0x60 読み手（UI/tooltip 等）が bit19/20 を特別扱いするかは、v242/v256 の走査範囲（EffectSetting メソッド+magic band）では 0。全 UI 帯の再走査は未実施。

## 7. 次

- 移植レーンで `decodeMagicEffect` を flags 判定（上記 2 独立 if）へ更新する。`#282` の範囲は解析裁定まででコード編集は本票外。
- runtime merge（bits16-20 の登録値保持・oldBit24 復元）を port で再現するかは別途判断。
- 証拠ドキュメント `docs/evidence/esm_diff/MGEF.md` の「`av<=200` 維持・境界未検証」は本票の裁定で置換対象。
