id: v1053
title: v1053 — #284/T1 セーブロードの Player[+0x1C] 保持と FormID 7 ACBS level 復元（changeFlags bit 0x10）
claim: セーブロード FUN_00465860 に Player[+0x1C] 再設定は無く、ロード末尾 FUN_00464440(1) は byte[0xB33398]+4==0 分岐で Player をスキップするため起動時の FormID 7 TESNPC* を保持する。FormID 7 の ACBS level 復元は changeFlags bit 0x10 (Base Data) 経由のみで、FUN_00467CA0 が 16B ACBS を TESActorBaseData+4 へ memcpy し、FUN_00467AF0 が対称に保存する。FUN_00467270 は level 書込後に bit 0x10 を立てる。実 .ess 検体の FormID 7 は changeFlags 0x10000228 で bit 0x10 が無く level 1 のまま。
status: confirmed
kind: 確定
targets: 0x6c5420, 0x464778, 0x467ca0, 0x467af0, 0x467270, 0x465c88
evidence: 確定(命令), 確定(データ), 部分確定, 未確認
created: 2027-01-01
split: none
claims:
  - {target: 0x6c5420, status: confirmed, text: "FUN_006C5420 (mov [ecx+0x1C],eax; ret 4) への E8 call は .text 全体で 15 件。ecx=[0xB333C4] (Player) は 0x40680E (起動時 FormID 7 TESNPC*) と 0x5284FF (NPC_ ローダ末尾、[esi+0xC]==7 かつ Player!=0 かつ Player vt+0x170()==0 のときだけ) の 2 件のみ。セーブロード FUN_00465860 (0x465860..0x466AD0) 内に call 0x6C5420 は 0 件、同ロード loop が呼ぶ FUN_004603E0 内の 2 件 (0x460510/0x46068B) は新規生成オブジェクト宛て。Player ctor 0x66A740 の E8 caller は 0x406793 と 0x46453C の 2 件、[0xB333C4] への直接ストアは 0x4067A7/0x4497AB/0x464554 の 3 件。`[確定(命令)]`"}
  - {target: 0x464778, status: confirmed, text: "ロード FUN_00465860 は末尾 0x466889 で FUN_00464440(1) を呼ぶ。FUN_00464440 は byte [0xB33398]+4==0 のとき 0x464689 分岐を実行し、0x464778 の cmp eax,[0xB333C4]; je で Player をスキップする (Player を削除・再生成しない)。Player 再生成 (new(0x804)+call 0x66A740 at 0x46453C) は byte[0xB33398]+4 != 0 の分岐のみで、同分岐は 0x4644EF で FUN_004492E0 (全フォーム消去、0x4497AB で Player 破棄) を呼ぶ。byte[0xB33398]+4 の静的書込は ctor 0x404A3B と WinMain 0x40F47F の 2 件がいずれも 0 (非 0 書込は未発見)。よってセーブロードで Player[+0x1C] は再設定されず、起動 0x40680E の FormID 7 TESNPC* を保持する。`[確定(命令)]` (非0書込不在は [部分確定])"}
  - {target: 0x467ca0, status: confirmed, text: "TESActorBaseData の change data load FUN_00467CA0 は第1引数 changeFlags の bit 0x10 が立つとき (0x467D5F test bl,0x10) 0x467D64-0x467D70 で 0x4534D0(dst=this+4, 0x10) を呼び、16 バイトを TESActorBaseData+4..+0x13 へ memcpy する。この 16B は ACBS ブロックで level s16 は +0xE (= NPC+0x32)、calcMin/calcMax は +0x10/+0x12。ロード loop は 0x4666A7 で TESNPC primary vtable 0xA53DD4 +0x54 = 0x525380 を (arg1=raw changeFlags) 呼び、0x525380 -> 0x51A6F0 -> 0x467CA0 へ raw changeFlags が渡る。bit 0x10 は formatter 0x45821B test dl,0x10 -> 0x458272 'Base Data' (0xA392D4)。したがって FormID 7 の NPC_ change レコードに bit 0x10 があれば ACBS level はセーブから復元される。`[確定(命令)]`"}
  - {target: 0x467af0, status: confirmed, text: "セーブ側 TESActorBaseData change data save FUN_00467AF0 は flags bit 0x10 のとき (0x467B4C test bl,0x10) 0x467B51-0x467B5D で 0x45B9A0(src=this+4, 0x10) を呼び 16 バイト ACBS ブロックを保存バッファへ書く。対で FUN_00467CA0 が同じ 16B を読み戻す。チェーンは 0x523370 (TESNPC change data save, vtable+0x50) -> 0x51A520 -> 0x467AF0、ロードは 0x525380 (vtable+0x54) -> 0x51A6F0 -> 0x467CA0。`[確定(命令)]`"}
  - {target: 0x467270, status: confirmed, text: "FUN_00467270 は word[ecx+0xE]=ax (0x467277) の後、vtable+0x50 (= TESActorBaseData サブオブジェクト vtable 0xA53D6C+0x50 = 0x4672F0) を 0x10 引数で tail-call する (0x46727B..0x467287)。0x4672F0 は __RTDynamicCast(TESActorBaseData TD 0xB05D6C -> TESForm TD 0xB02F9C) の戻りから TESNPC primary vtable 0xA53DD4+0x40 = 0x46ABF0 を jmp し、0x46ABF0 -> 0x45B670(form,0x10) -> 0x452C20(form,0x10) で formID 別 changeFlags に 0x10 を OR する (0x45B670 のゲート: TLS+0x185!=0, TLS+0x184==0, DAT_0B33A98+0xCD4==0, form flags+8 bit14==0)。FUN_00467270 の E8 caller は 0x66C47B (level-up FUN_0066C3E0), 0x50CE09 (SetLevel opcode 0x1133), 0x50AB6A (DuplicateNPCStats)。レベルアップ/SetLevel 後のセーブは FormID 7 に bit 0x10 を付ける。`[確定(命令)]`"}
  - {target: 0x465c88, status: confirmed, text: "実 .ess 検体 (md5 fc32efaeb90d26141d3dc4a325ac10e7) を v1024 の境界 150364..822976 で再歩行 (5,527 件)。FormID 7 レコードは file offset 0x25660、header `07000000 23 28020010 7d 3b00` = type 0x23 NPC_ / changeFlags 0x10000228 (bit 0x10 = 0) / version 0x7d / tail 59B。bit 0x10 が無いのでロード時 0x467CA0 は 16B ACBS を読まず、FormID 7 level は ESM 初期値/メモリ既存値 (新規起動なら 1) のまま。一方 1679 件の NPC_ は changeFlags 0x21C (bit 0x10 あり) で、例 FormID 0x34E71 (offset 0x25BDA, tail 49B) の tail[8:24] に 16B ACBS `980010007300de0005000a0000000000` (level +0xA = 10, calcMin/Max=0) を含む。`[確定(データ+命令)]`"}
値表: claims.tsv#5949-5954, targets.tsv

# v1053 — #284/T1 セーブロードの Player[+0x1C] 保持と FormID 7 ACBS level 復元

計測日: 2027-01-01（解析実施 2026-12-31）。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
対象 .ess: `Save 1 - None - Imperial Prison, Level 1, Playing Time 00.01.11.ess`（md5 `fc32efaeb90d26141d3dc4a325ac10e7`、836,742 B、v1024 と同一検体）。
詳細解析: `/tmp/opencode/analysis/284_t1_save_restore.md`（206 行）。

## 1. セーブロード時の Player[+0x1C]

- ロード `FUN_00465860` (`0x465860..0x466AD0`) 内に `call 0x6C5420` も `[Player+0x1C]` 直接ストアも無い。ロード loop が呼ぶ `FUN_004603E0` の 2 件（`0x460510`/`0x46068B`）は新規生成オブジェクト宛て。
- ロード末尾 `0x466889` の `FUN_00464440(1)` は `byte[0xB33398]+4 == 0` 分岐（`0x464689`）へ落ち、`0x464778` で Player をスキップする。Player 再生成分岐（`new(0x804)` + `0x66A740` at `0x46453C`）は `+4 != 0` のみで、静的書込は ctor `0x404A3B` と WinMain `0x40F47F` がいずれも 0。
- よって `Player[+0x1C]` は起動 `0x40680E` の FormID 7 `TESNPC*` を保持する（`call 0x6C5420` 15 件中 Player 宛ては `0x40680E` と `0x5284FF` の 2 件のみ）。

## 2. FormID 7 ACBS level の復元（changeFlags bit 0x10）

- `FUN_00467CA0` は第1引数 changeFlags の bit 0x10（`0x467D5F test bl,0x10`）で `0x4534D0(dst=this+4, 0x10)` を呼び、16B ACBS を `TESActorBaseData+4..+0x13` へ memcpy する。level は `+0xE`、calcMin/calcMax は `+0x10/+0x12`。
- ロード鎖: `0x4666A7` → TESNPC primary vtable `0xA53DD4+0x54 = 0x525380` → `0x51A6F0` → `0x467CA0`。bit 0x10 は formatter `0x45821B` の `"Base Data"` (`0xA392D4`)。
- セーブ鎖: `0x523370` → `0x51A520` → `0x467AF0`（`0x467B4C test bl,0x10` → `0x45B9A0` で `this+4` 16B を保存）。
- `FUN_00467270` は level 書込（`0x467277 word[ecx+0xE]=ax`）の後、`0x4672F0` → `0x46ABF0` → `0x45B670` → `0x452C20` で changeFlags bit 0x10 を立てる。caller は level-up `0x66C47B` / SetLevel `0x50CE09` / DuplicateNPCStats `0x50AB6A`。

## 3. 実 .ess 検体の実測

- 5,527 件を再歩行。FormID 7 レコード（offset `0x25660`）header `07000000 23 28020010 7d 3b00` → changeFlags `0x10000228`（bit 0x10=0）、tail 59B。bit 0x10 なしのため ACBS は読まれず level は初期値/メモリ既存値（新規起動なら ESM/ctor の 1）のまま。
- 同一検体の NPC_ 1679 件は changeFlags `0x21C`（bit 0x10 あり）。例: FormID `0x34E71` の tail[8:24] に 16B ACBS `980010007300de0005000a0000000000`（level=10、calcMin/calcMax=0）。

## 4. 未確認

- レベルアップ/SetLevel 後の実セーブで FormID 7 に bit 0x10 が実際に付くかは Level 1 検体 1 件のみで未観測。
- 同一プロセスでレベル変更後に bit 0x10 の無い古いセーブをロードした場合、FormID 7 level がメモリ既存値のまま残るかは実測未実施。
- `byte[0xB33398]+4` に非 0 を書く動的経路の不在は部分確定（静的走査のみ）。CREA 側 change レコードの実例は検体に 0 件。
