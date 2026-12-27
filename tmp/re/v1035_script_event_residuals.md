id: v1035
title: v1035 — #328 スクリプトイベント残件: OnActivate extra 0x13 ラッチ、OnAlarm 種別ビット、イベントリストクリア、無ゲート種別、0x001E Return、fQuestDelayTime 再読
claim: OnActivate は ExtraAction(type 0x13) の flags byte を 0x4D8260 で test bit1(0x2) し、成立時だけ結果 1.0、参照があれば無条件に 0x4D82E0(1) と (2) で bit0/bit1 を clear する（Activate impl 0x507650 が事前に 0x4D8270(1),(2) で set）。OnAlarm は Crime Type 引数 1..6 を 0x10000..0x200000（既定 0x10000）へ写像し 0x4FB5F0(eventList, formKey, mask) でゲートする。イベントリストクリアの実体は 0x4FA0E0 で [event+4]=0 の一括リセット（ノード削除なし）、呼出しは 0x51758D の 1 箇所で 0x517330 param_6==0 かつ文実行失敗なしのときだけ実行される。0x4FBE00 のスタック第 4 引数（0/1）が skip フラグで、20 呼出し中 3 箇所（0x4FBF43 / 0x52AF28 / 0x5314A7）だけ 1、残り 17 と 0x4F9F00/0x4F9F30/0x4F9F60 ラッパは 0。イベント mask ゲートを持たない block は OnActivate（extra 0x13）、GameMode（!IsMenuMode）、MenuMode（IsMenuMode または menu 種別引数判定）、ScriptEffectStart/Finish/Update（effect 側 byte フラグ）で、残り 22 種は 0x4FB5F0 で 0x4FBF90 送出 mask（77 箇所）と突合する。0x001E Return は通常ランナー 0x517330 が 0x51751D（opcode==0x1E）で 0x5169A0 を呼ぶ前に break し、0x51757B のクリア判定へ合流する（0x5169A0 の case 0x1E は param_9 が両呼出元とも 0 で到達しない）。fQuestDelayTime は実行後に 0x4FAA90 で毎回名前検索し 0x4FA110 で event list 値を読む（>0 ならその値、無効なら 0xB09E28=5.0 を timer に加算）。
status: confirmed
kind: 部分確定
targets: 0x5169A0, 0x517028, 0x5172D3, 0x517330, 0x51751D, 0x51757B, 0x51758D, 0x517640, 0x5177C6, 0x4FA0E0, 0x4FBE00, 0x4FBE91, 0x4FAA90, 0x4FA110, 0x4FB430, 0x4FBF90, 0x4FB5F0, 0x4FB580, 0x4F9EC0, 0x4D8260, 0x4D8270, 0x4D82E0, 0x41F830, 0x423DF0, 0x423E50, 0x503F90, 0x504310, 0x50B3E0, 0x5022D0, 0x502270, 0x5022F0, 0x502320, 0x50A120, 0x507650, 0x50C495, 0x578F60, 0x4F4570, 0x57C140, 0xB09E28, 0xA2FAA8, 0xA49E80
evidence: 確定(命令), 確定(表), 確定(データ), 部分確定, 未確定
created: 2026-12-24
split: none

# v1035 — #328 スクリプトイベント残件の裁定

計測日: 2026-12-24。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
根拠: capstone / objdump 逆アセンブル、`docs/Oblivion_decompiled.c`、`docs/RE_EXE_REPORT.md`、`tmp/re/v1013_script_vm.md`、`tmp/re/v138_b16_alarm_residuals.md`、`tmp/re/v158_slot_opcode_map.md`、`tmp/re/v017_scripteffect_noop_report.md`、`/mnt/d/re/Oblivion.esm` 再走査。
probe（repo 外）: `/tmp/opencode/v1035_*.py`。成果物は本ファイルのみ。

## 1. #328(1) OnActivate の extra type 0x13 ラッチ

- **extra 0x13 = `ExtraAction`**: `0x41F830`（TEST）/ `0x423DF0`（SET）/ `0x423E50`（CLEAR）はいずれも `BaseExtraList::GetExtraData(0x13)` = `0x41E210` の返すノードの `+0xC` byte（flags）を読み書きする `[確定(命令)+v158]`。
  - `0x41F830`: ノード無しなら実効 flags=1 として `test arg, 1; setne al`。ノード有りなら `movzx eax,byte [node+0xC]; test arg,eax; setne al`。つまり `test(ref, mask) = (flags & mask) != 0`、ノード無しの既定値は 1。
  - `0x4D8260` = `add ecx,0x44; jmp 0x41F830`（TEST thunk）。
  - `0x4D8270` / `0x4D82E0` は `arg==4` のときだけ form flag `0x40000` と vtable `+0x40/+0x44` を経由する door 特殊枝を持ち、それ以外はそれぞれ `0x423DF0`（SET）/ `0x423E50`（CLEAR）へ進む。
- **OnActivate impl `0x503F90`**（blockType 2）:
  - 先頭で結果 double を `0.0` に初期化（`0x503F94 fldz` / `0x503FA8 fstp qword [edi]`）し、`0x4FAE80` で引数（`Actor (optional)`）を評価。`al==0` ならそのまま return。
  - 参照 `esi` が非 0 のとき: `0x503FDD push 2; call 0x4D8260` で **bit1 (0x2)** を test。成立時のみ `fld1; fstp qword [edi]` で結果 **1.0**（不成立なら 0.0 のまま）。
  - 直後に無条件で `0x503FEE push 1; call 0x4D82E0`（bit0 clear）→ `0x503FF7 push 2; call 0x4D82E0`（bit1 clear）。最後に `0x504001 mov al,1; ret`（引数評価成功なら常に成功）。
  - `esi==0` のときは 0.0 のまま `0x504000` へ飛び、clear は呼ばない。
- **set 元（0x4D8270 caller 7 箇所の区分）** `[確定(命令)]`:
  - **bit0/bit1 の set は Activate impl `0x507650` のみ**: `0x5076E4 push 1; mov ecx,esi; call 0x4D8270` → `0x5076EF push 2; ... call 0x4D8270`。その後 `0x507705 call 0x4DD260`（アクチベーション実行）→ `0x50770E push 2; call 0x4D82E0` → `0x507717 push 1; call 0x4D82E0` で自らも clear する（OnActivate 側の clear と合わせて二重消費）。
  - **bit2 (0x4) の set/clear は engine 内 4 箇所**: `0x4B92A6`, `0x4B94DD`, `0x4DA4B4`, `0x4DE499`（いずれも直前に `push 4` で `0x4D8260` または `0x4D82E0` と対で分岐）。`arg==4` 特殊枝はこの door 開閉状態用。
  - **bit3 (0x8) は `0x50C495` のみ**: `SetDoorDefaultOpen` impl `0x50C430` 内。`push 8` で `0x4D8260` により test し、引数 bool に応じ `0x4D8270`（set）または `0x4D82E0`（clear）へ分岐する。
- **意味**: OnActivate は「bit1 が立っていれば 1.0、その後 bit0/bit1 を必ず落とす」one-shot。bit0 はアクティベーション処理中のラッチ、bit1 は OnActivate 条件ビット。bit2/bit3 は door 用で OnActivate のゲートには使わない。

## 2. #328(2) OnAlarm の種別ビット

- ブロック表 `0xB0AF48` idx 13 の argdesc は `Crime Type`（type 0x1C = 符号拡張 int）+ `Actor (optional)`（type 6 = 参照キー）`[確定(表)]`。
- impl `0x504310` のゲート:
  - `0x504352 call 0x4FAE80` で引数評価。`al==0` なら return。
  - `0x504364 mov ecx,[esp+8]; add ecx,-2; cmp ecx,4; mov eax,0x10000; ja 0x50439D; jmp [ecx*4+0x5043CC]`。
  - jump table `0x5043CC` の 5 エントリは `0x50437C / 0x504383 / 0x50438A / 0x504391 / 0x504398`、各 case の即値は `0x20000 / 0x40000 / 0x80000 / 0x100000 / 0x200000`。既定 `0x10000`。
  - したがって Crime Type 値 `1` または範囲外/0 → `0x10000`、`2..6` → `0x10000<<(v-1)`（`0x20000..0x200000`）。
  - 対象参照と eventList が非 0 のとき `0x5043B6 call 0x4FB5F0(eventList, formKey, mask)` を呼び、真なら結果 **1.0**、偽なら 0.0。常に `al=1` で return。
- emit 側 `0x60F250` は crime 実行時 type `t=0..5` に対し emit1=`0x10000<<t`、emit2=`0x400000<<t`（v138 §2-4(a)、7 呼出し）で、OnAlarm の `v=1..6 → 0x10000..0x200000` と 1:1 に対応する `[確定(命令)+v138]`。
- `OnAlarmVictim`（idx 14, impl `0x50B3E0`）は `0x50B434..0x50B447` で `0x507010`（整数指数の冪）に base `[0xA4CAE0]` と `v+1` を渡し、結果を `fistp`/下位 dword で mask にする。式の帰結（v=-1→1、v=0→0x400000、v>=1→0 の engine bug）と emit2 との対応は v138 §2-1(d) の裁定に依る。

## 3. #328(3) イベントリストのクリア実体

- **`0x4FA0E0(eventList)` が本体** `[確定(命令)]`:
  - `mov eax,[ecx+8]`（`eventList+8` = イベントノードリスト先頭）。ループ各段で `ecx=[eax]`（イベントエントリ）、`eax=[eax+4]`（次ノード）、`mov dword [ecx+4],0`。
  - つまり各エントリの `{+0 key(u32 formID), +4 mask(u32)}` の **mask を 0 にするだけ**。ノードのリンク除去・free はしない。
  - ノードリストの要素は `0x4FB580`（OR 加算） / `0x4FB5F0`（テスト）が走査するのと同じ `[eventList+8]`。ノードが無い状態で `0x4FB5F0` を呼ぶと `0x4FB510` がノードを遅延生成する。
- **呼出し箇所は 1 つだけ**: `0x51758D call 0x4FA0E0`（E8 スキャンで 0x4FA0E0 の caller = 1）。
  - 実行条件は `0x51757B: cmp byte [esp+0x780], bl`（`FUN_00517330` のスタック第 5 引数 param_6 = skip-clear フラグ）が 0 かつ `0x517584: cmp byte [esp+0x16], bl`（文実行失敗フラグ cStack_756）が 0 のとき。
  - `ecx` は `0x51758A mov ecx,[esi+8]` = frame+8 = この実行の eventList。
- **skip フラグの供給元**:
  - `0x4FBE00` のスタック第 4 引数（`param_5`、実体は 0/1）が `0x4FBE5F push ecx` → `0x517810` の第 5 引数 → `0x517330` の `param_6` へそのまま渡る。
  - `0x4FBE00` の caller 20 箇所を capstone で直前 push 4 個から機械判定: 第 4 引数（最初の push）が **1 なのは 3 箇所だけ** = `0x4FBF43`（`FUN_004fbf00` 内、`push 1`）、`0x52AF28`（`push 1`、player を form に渡す経路）、`0x5314A7`（`push 1`、`0x531470` 内）。残り 17 箇所は **0**（`0x46A19F / 0x48E192 / 0x48E2A3 / 0x48E3B5 / 0x48E563 / 0x48E679 / 0x48E6FC / 0x48E89B / 0x491FF8 / 0x492144 / 0x492212 / 0x492816 / 0x4929A9 / 0x492AA8 / 0x4AE394 / 0x4D720A / 0x529AB3`）。
  - `0x517810` を直接呼ぶラッパ `0x4F9F00 / 0x4F9F30 / 0x4F9F60` はいずれも `param_6 = 0` を渡す。
- **`FUN_00517640`（`0x517640`）との関係**:
  - `0x4F9EC0`（object 初期化系、caller 5）は `0x41E920(obj)` の `[eventList+8] == 0` のとき `0x517950 → 0x517640` を呼ぶ。
  - `0x5177C6` の `0x5169A0` 呼出しは第 9 引数（`[esp+0x780]`）に **1** を渡す。`0x516B55` はこれを見て非 `0x10` opcode を即 `al=1` で返し、`0x10 Begin` 側も `double==0 || param_10!=0` でブロック長を必ず加算する（`0x516B09`）ため、**本文を飛ばして各 Begin ハンドラだけ実行し、`0x4FB5F0→0x4FB510` でイベントノードを遅延生成する初期化パス**になる。以後 `[eventList+8] != 0` なので再実行されない。
  - 一方 `0x4FBE00` 経由の本実行は `0x517330`（param_10=0）で全 opcode を実行し、終了時に前述の条件で event mask をクリアする。

## 4. #328(4) ゲート要否（OnActivate / OnAlarm / GameMode / MenuMode / ScriptEffect）

`0xB0AF48` idx 0..30 の block 型一覧（`cstr` 実読）と `0x4FB5F0` 呼出し 22 箇所の対応:

- **event mask ゲート有り（22 種、0x4FB5F0 caller 22 と 1:1）**:
  - OnAdd(3) `0x1`、OnSell(23) `0x4000`、OnEquip(4)/OnActorEquip(28) `0x2`（共有 impl `0x503E10`）、OnUnequip(5)/OnActorUnequip(29) `0x8`（共有 impl `0x503E90`）、OnDrop(6) `0x4`、OnHit(8) `0x80`、OnHitWith(9) `0x100`、OnDeath(10) `0x10`、OnStartCombat(25) `0x8000`、OnMurder(11) `0x20`、OnKnockout(12) `0x40`、OnPackageStart(15) `0x200`、OnPackageDone(16) `0x400`、OnPackageChange(20) `0x800`、OnLoad(21) `0x1000`、OnReset(30) `0x80000000`、OnMagicEffectHit(22) `0x2000`、OnTrigger(24) `0x10000000`、OnTriggerActor(26) `0x20000000`、OnTriggerMob(27) `0x40000000`（呼出し site は各 impl 先頭の固定 `push imm; ... call 0x4FB5F0`）。
  - OnAlarm(13) は §2 の通り Crime Type から合成した mask（`0x10000..0x200000`）。
  - OnAlarmVictim(14) は §2 末尾の合成 mask。
- **event mask ゲート無し（7 種）**:
  - **OnActivate(2) `0x503F90`**: `0x4D8260(ref,2)` の extra 0x13 bit1 test（§1）。`0x4FB5F0` は呼ばない。
  - **GameMode(0) `0x5022D0`**: `0x5022D1 call 0x578F60`（`IsMenuMode`: menu manager が存在し `[mgr+0x1C]!=0` かつ `[mgr+8]!=1` で 1）の結果を反転（`neg al; sbb eax,eax; add eax,1`）して double 化。引数なし。`IsMenuMode==0` のとき 1.0。
  - **MenuMode(1) `0x502270`**: 任意引数 `Integer (Optional)` を `0x4FAE80` で評価した後 `0x4F4570` を呼ぶ。`0x4F4570` は引数が 0/未指定なら `0x578F60`（IsMenuMode）、非 0 なら `0x57C140(arg)`（メニュー種別判定）の結果を 1.0/0.0 で返す。常に `al=1`。
  - **ScriptEffectStart(17) `0x5022F0`**: arg6 のオブジェクトが非 0 かつ `[obj+0x10]` 非 0 かつその先頭 byte（start フラグ）非 0 なら 1.0、それ以外 0.0。`al=1` 固定。
  - **ScriptEffectFinish(18) `0x502320`**: 同型で `[ptr+1]`（finish フラグ）を見る。
  - **ScriptEffectUpdate(19) `0x50A120`**: arg5 オブジェクトが非 0 かつ `[obj+0x29]` byte 非 0 なら 1.0、それ以外 0.0。`al=1` 固定。
  - **OnYield_unused(7) `0x504010`**: 引数評価 `0x4FAE80` の成否を `setne al` で返すだけ（結果 double 書き込みなし）。vanilla ESM で出現 0。
- 付記: block 表の flag byte（+0x10, `flagA`）は GameMode/MenuMode のみ 0、残り 29 block が 1。`0x4FF918: cmp byte [eax+0x10],0; je 0x4FF950` は flag 非 0 かつ `0x4FF91E: cmp byte [edi+0x38],0` 非 0 のとき文字列 `0xA4B524` の「Invalid block type for quest script.」エラーへ入る（quest script は GameMode/MenuMode のみ許容）`[確定(命令)]`。

## 5. #328(5) 0x001E Return の条件と実処理

- **実処理は外側ランナー `0x517330` にある** `[確定(命令)]`:
  - 文ループ先頭で `0x516830` が現在オフセットの opcode を `local_734`（`[esp+0x38]`）へ返す。
  - `0x51750C cmp ebp,ebx; je 0x517519`（ebp = if スキップカウンタ iStack_74c、ebx=0）。スキップ中でなければ `0x517519 mov ecx,[esp+0x38]; 0x51751D cmp ecx,0x1e; 0x517520 je 0x51757B`。
  - `0x51757B` はループ終了後の共通後処理（§3 の event mask クリア判定、temp eventList の解放、失敗フラグ処理）。**Return は `0x5169A0` へ渡らずにここで script 実行を打ち切る**。エラーメッセージは出ない。
- **`0x5169A0` の switch case 0x1E は通常実行では到達しない**:
  - case 6 のハンドラ `0x517028: 80 bc 24 7c 07 00 00 00 cmp byte [esp+0x77c],0` / `0x517030: 0f 85 9d 02 00 00 jne 0x5172d3`。
  - `[esp+0x77C]` は `0x5169A0` のスタック第 8 引数（`param_9`）。`param_9 != 0` なら `0x5172D3 mov al,1; ret` で即成功 return。`param_9 == 0` なら fall-through して `0x517036` の関数表検索へ入り、`0x4FCA30(0x1E)` は 0 を返すため「Unable to find function definition for command 30 in script '%s'.」経路（`0x5170C2 xor al,al` で AL=0）に落ちる。
  - しかし `0x5169A0` の E8/E9 caller は `0x51754D` と `0x5177C6` の 2 つのみ（絶対 dword 参照も 0 件）。`0x51754D` は先頭 2 push が `ebx,ebx`（ebx=0）で第 8/第 9 引数とも 0、`0x5177C6` は `push 1; push 0` で第 9 引数=1・第 8 引数=0（`FUN_00517640` は `0x516B55` の `param_10!=0` で先に early return）。よって **両経路とも 0x1E は 0x5169A0 に届かず、case 0x1E の条件枝は死コード**。
- **実データ根拠**: ESM の SCPT 2,393 本を再走査し SCDA 合計 807,893 B・命令 65,628 を再確認。`0x001E` は 191 回 / 152 script に出現。`MG18FilledSoulGemScript` の SCTX は `Begin OnEquip` 直下に `return` のみを持ち、`SQ06Script` は `if ( GetStage SQ06 < 10 ) Return endif` を持つ。前者は装備時に必ず Return に到達する実在スクリプトで、エラーではなく正常終了する必要がある（上記外側 break と整合）。
- **v1013 記述の精緻化**: v1013 の「0x001E handler = 0x517028」はジャンプテーブル上は正しいが、通常の文実行は `0x517330` の `0x51751D` が先在に捕捉する。`0x5169A0` の `case 0x1E` は `param_9 != 0` 用の予備経路であり、本 EXE の 2 呼出し元は両方 `param_9=0` なので実際には使われない。

## 6. #328(6) fQuestDelayTime の実行時再読

`0x4FBE00`（ecx=Script*, スタック引数 param_2=form, param_3=eventList, param_4=?, param_5=flags）の実行部 `[確定(命令)]`:

- 実行前判定: `0x4FBE03` で `param_5` の下位 byte が 0 かつ `[Script+0x20] <= 4` なら即 return 0（`[Script+0x20]` は Script+0x18 にコピーされた SCHR の `+0x08` compiledLength、v1013 §1/§3.2。4 B 以下 = Prologue のみの空スクリプト）。
- 遅延カウントダウン: `[Script+0x28]`（SCHR+0x10 の scriptType、非 0 = quest/effect）が非 0 かつ `[Script+0x38] > 0` のとき、`[0xB33E9C]`（フレーム delta float）を `[Script+0x38]` から引き `[Script+0x3C]` へ加算。まだ `[0x38] > 0` なら return 0。
- 実行本体 `0x4FBE6F call 0x517810`（`0x517330`）の後に、**毎回**以下を実行:
  - `0x4FBE90 push edx`（出力 var index ポインタ）、`0x4FBE91 push 0xA49E80`（`"fQuestDelayTime"`）、`0x4FBE98 call 0x4FAA90` で Script+0x48 の変数リストを名前検索し、見つかれば var index を `[esp+0x20]` へ返す（`0x4FAA90` は node+0x18 の名前を `0x98262D` で比較し、node[0] を index 出力、型 byte から `'f'`(0x66)/`'s'`(0x73) を返す）。
  - 見つからない（`al==0`）→ `0x4FBEDA` で `[Script+0x38] + [0xB09E28]`（`fQuestScriptDelayTime` 既定 5.0）。
  - 見つかった場合: `0x4FBEA5 push 0; 0x4FBEA7 push varID; mov ecx,edi(eventList); call 0x4FA110`（eventList ローカル値取得）→ float 化して `0.0f` (`[0xA2FAA8]`) と比較。`<= 0.0f` なら既定 5.0 加算へ。
  - `> 0.0f` なら `0x4FBEC4 push esi(Script); push varID; call 0x4FA110` で再度値を取得し `[Script+0x38] += value`。
  - いずれも `0x4FBEE3` で `[Script+0x38] = 次回時刻`、`0x4FBEE7 fldz; 0x4FBEE9 fstp [Script+0x3C]` で `+0x3C` を 0 に戻す。
- 最後に `0x4FBEEC call 0x4FB430`（Script+0x40 の参照リストを走査し `[node+0xC]!=0` なら `[node+8]=0`、参照キャッシュのクリア）。
- **結論**: `fQuestDelayTime` は起動時キャッシュではなく **`0x517330` 実行のたびに `0x4FAA90` で変数名検索し、`0x4FA110` で現在値を読む**。スクリプト内の `set fQuestDelayTime to X` はその実行後のこの処理で即反映される。変数が無い/0 以下なら既定 `[0xB09E28]=5.0` にフォールバックする。

## 7. 0x4FBF90（イベント送出）77 箇所との対応整理

- `0x4FBF90(ref/form, mask, ...)` は `0x41E920` で `ScriptEventList` を得て `0x4FB580(eventList, key, mask)` で `(key, mask)` を OR 蓄積するだけ（実行はしない）。E8 スキャンで caller = **77**、`0x4FB5F0` caller = **22**。
- 22 ゲート handler と mask/emit 数の対応は v138 §2-6 の表が正（本セッションで caller 数の 77/22 と mask 即値列を再計数）:
  - OnAdd 0x1→4、OnEquip+OnActorEquip 0x2→9、OnDrop 0x4→3、OnUnequip+OnActorUnequip 0x8→5、OnDeath 0x10→1、OnMurder 0x20→1、OnKnockout 0x40→2、OnHit 0x80→2、OnHitWith 0x100→5、OnPackageStart 0x200→3、OnPackageDone 0x400→13、OnPackageChange 0x800→3、OnLoad 0x1000→3、OnMagicEffectHit 0x2000→1、OnSell 0x4000→5、OnStartCombat 0x8000→1、OnAlarm（0x10000..0x200000）→7、OnAlarmVictim（0x400000 等）→2、OnTrigger 0x10000000→4、OnTriggerActor 0x20000000→1、OnTriggerMob 0x40000000→1、OnReset 0x80000000→1。合計 **77**。
- 0x4FBF90 の caller を持たない block 型は OnActivate / GameMode / MenuMode / ScriptEffectStart / ScriptEffectFinish / ScriptEffectUpdate / OnYield_unused（§4 の無ゲート群）。OnActivate は extra 0x13 bit1、GameMode/MenuMode は query ゲート、ScriptEffect* は effect byte フラグで判定する。

## 8. 検証（実行コマンドと結果）

- ESM 再走査（`python3 /tmp/opencode/v1035_esm.py` / `v1035_scan1e.py`）: `records parsed 2393`、`SCDA total 807893`、`scripts 2393 insns 65628 fail 0 op1e 191 scripts_with_1e 152`。
- E8 スキャン（`python3 -` 実行）: `0x5169a0 2 ['0x51754d','0x5177c6']`、`0x4fbe00 20 [...]`、`0x4fbf90 77 [...]`、`0x4fb5f0 22 [...]`、`0x4fa0e0 1 ['0x51758d']`、`0x4d8260 9 / 0x4d8270 7 / 0x4d82e0 9`。
- W5 分類（`python3 /tmp/opencode/v1035_w5b.py`）: 20 caller のうち第 4 引数 1 は `0x4fbf43 / 0x52af28 / 0x5314a7` の 3 件、残り 17 件は 0。
- `objdump` 実読: `0x517028..0x517036`（case 0x1E）、`0x51750c..0x517592`（Return break と clear 条件）、`0x4fa0e0`、`0x4fbe00..0x4fbf00`（timer 更新）、`0x503f90`、`0x507650`、`0x504310`、`0x5022d0`、`0x502270`、`0x5022f0`、`0x502320`、`0x50a120`、`0x41f830`、`0x423df0`、`0x423e50`、`0x4faa90`、`0x4fa110`。
- 文書検査: `python3 scripts/precheck.py tmp/re/v1035_script_event_residuals.md` → `precheck: OK`（RC=0）、`python3 scripts/precheck.py` → `precheck: OK`（RC=0）、`git diff --check` → 0、`python3 scripts/test_data_tsv.py` → `DATA TSV INTEGRITY: ALL PASS`（RC=0）。再生成 TSV は `docs/data/corpus_index.tsv` と `docs/data/evidence.tsv` の 2 点（`gen_data_tsv.py --check` は本ファイル追加前は失敗、再生成後 OK）。

## 9. 未確認・残点

- `0x52AF28` と `0x5314A7` が skip-clear=1 を渡す意図（`0x4FBF43` は `FUN_004fbf00` の一時実行経路）は、周辺の呼出し文脈から「一時 eventList / 初期化直後のためクリア不要」と読めるが、関数名・上位 caller の完全特定までは行っていない `[部分確定]`。
- `0x57C140`（MenuMode の引数付き分岐）の内部が「特定 menu の open 判定」である点は呼出し形と v612 の MenuType 情報に基づく `[推定]`。引数値ごとの動作表は本票では作っていない。
- `OnAlarmVictim` の数式バグと emit2 の対応は v138 §2-1(d) の既存裁定を引用しており、本セッションでは `0x50B3E0` 冒頭の `0x507010` 呼出しと `0x4FB5F0` 呼出しのみ再確認した。
- `0x4FBE00` の第 3 引数（stack arg #3, `param_4`）の用途は本票の範囲外（`0x517330 param_5` として frame[0] に保存される）。`0x4FBE00` caller の 77 送出元との実行順・周期はエンジン側の更新ループ依存で、本票では深掘りしていない。
