id: v946
title: v946 — PACK PKDT 残ビット（bit24 / bit11 / bit14 / bit15）・状態値 5・CTDA 関数 index 0x35
claim: v932 §1.2 のビット別件数（bit0..24）と 7209 件・308 種・最大ビット24・bit25..31=0 は完全一致した。[部分確定]
status: confirmed
kind: 確定
targets: 0x11d, 0x292A7, 0x4f6710, 0xb0c8c0, 0x62a010, 0xfc82, 0x656c90, 0x8000, 0x10000000, 0x1035, 0x171, 0x5660e0
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x35, status: hypothesis, text: "# v946 — PACK PKDT 残ビット（bit24 / bit11 / bit14 / bit15）・状態値 5・CTDA 関数 index 0x35"}
  - {target: 0x292A7, status: hypothesis, text: "- `/tmp/opencode/v946_probe.py` → `/tmp/opencode/v946_probe_out.txt`（PACK PKDT ビット全数、0x292A7 実体、PACK CTDA index 全数、index 0x35 実例・参照先解決）"}
  - {target: 0xb0c8c0, status: hypothesis, text: "- `/tmp/opencode/v946_ctda_table.py` → `/tmp/opencode/v946_ctda_table.txt`（CTDA 関数表 0xb0c8c0 の直接読み）"}
  - {target: 0x292A7, status: hypothesis, text: "- `/tmp/opencode/v946_summary.txt`（0x292A7 生バイトからのビット抽出）"}
  - {target: 0x000292A7, status: hypothesis, text: "1. PKDT flags の残ビット（bit24 と bit11/14/15）の意味を exe の読み手から確定する。bit24 は v932 で UESP 名のみ（exe xref 未検出）とされた。bits11/14/15 は 1 件のみ出現（PACK 0x000292A7）とされるが、その PACK の型・全サブレコード・フラグ実値を示す。読めないビットは探索範囲を明記。"}
  - {target: 0x655011, status: hypothesis, text: "2. 状態値 5 の生成条件と入る型（v944: type21/23、書込み 0x655011/0x655e95/0x655ea9）を再確認し、状態値 5 に関連する PKDT フラグビットとの関係を確定する。状態値 5 が ESM 上で到達不能であることも確認。"}
  - {target: 0x35, status: hypothesis, text: "3. CTDA 関数 index 0x35（10進53）の意味・名前・引数・比較式を exe（condition function table）から確定する。ESM の PACK CTDA で index 0x35 の出現件数・実例も示す。"}
  - {target: 0x35, status: hypothesis, text: "- CTDA index 0x35 の対照として別 index・未出現 index を挙げ、表引き位置のずれでないことを示す。"}
  - {target: 0x292A7, status: hypothesis, text: "- 0x292A7 の PKDT 生バイトから bits11/14/15 を直接抽出して示す。"}
  - {target: 0xcb41, status: hypothesis, text: "bit24 recs: [('0xcb41','0x1400000',6,'8','0000400106000000'), ('0x14f38','0x1480000',6,'8','0000480106000000'), ('0x14f37','0x1480000',6,'8','0000480106000000'), ('0xcba7b','0x1001000',6,'8','0010000106000000'), ('0x7baa0','0x1301002',6,'8','0210300106617373'), ('0x22e89','0x1001404',0,'8','0414000100aab20e'), ('0x22e76','0x1201000',6,'8','0010200106000000')]"}
  - {target: 0x292a7, status: hypothesis, text: "bit11/14/15 recs: [('0x292a7','0xfc82',6,'4','82fc0600')]"}
  - {target: 0x01000000, status: hypothesis, text: "#### 1.1 bit24 (0x01000000): HighProcess vtable +0x48 の 0x62a010 内で `[pkg+0x1f] & 1` を直接テスト（v932 の未検出を訂正）[確定(命令) + 部分確定]"}
  - {target: 0x1c, status: hypothesis, text: "- v932 は 32bit の `[reg+0x1c]` に対するシフト/マスクだけを探索したため見落としていた。実体は **パッケージポインタ +0x1f（フラグ第 4 バイト）の bit0** を直接テストしている。"}
  - {target: 0xa71814, status: hypothesis, text: "- HighProcess vtable `0xa71814` のスロット `+0x48` のポインタは `0xa7185c` に `0x62a010`（PE 読出し実測: `0xa7185c -> 0x62a010`）。base `0xa72684` / player `0xa72d64` の同スロットは `0x68f970`（stub `ret 4`）。"}
  - {target: 0x5e0380, status: hypothesis, text: "62a05e: e8 1d 63 fb ff        call   0x5e0380          ; actor -> 現在パッケージ（process vtable+0x184）"}
  - {target: 0x62a074, status: hypothesis, text: "62a065: 74 0d                 je     0x62a074"}
  - {target: 0x5e0380, status: hypothesis, text: "62a069: e8 12 63 fb ff        call   0x5e0380"}
  - {target: 0x1f, status: hypothesis, text: "62a06e: f6 40 1f 01           test   BYTE PTR [eax+0x1f],0x1   ; PKDT flags bit24"}
  - {target: 0x62a0cf, status: hypothesis, text: "62a072: 75 5b                 jne    0x62a0cf          ; bit24=1 なら early return"}
  - {target: 0x5e0380, status: hypothesis, text: "- `0x5e0380`（decompiled 該当）は `actor+0x58` のプロセス vtable `+0x184` を呼び、現在パッケージを返す getter。`0x62a06e` の `eax` はその戻り値 = 現在パッケージ（flags は `pkg+0x1c`、`+0x1f` はその第 4 バイト）。"}
  - {target: 0x62a010, status: hypothesis, text: "- `0x62a010` の本体はこのガードの後、`0x521450(0xb362c0, actor, process vtable+0xcc()の戻り値)` → `0x520200` → `0x477db0`（`0x474c50` で 0x2c B のオブジェクトを作り `[ebx+0xd0]` に格納）を実行する。"}
  - {target: 0x521450, status: hypothesis, text: "- `0x521450` は `0x46d3f0`（モデル/パス取得）→ `0x521370` を呼び、`0x521370` は文字列 `0xa538d0`（`\"IdleAnims\"`）を `0x5213d7: call 0x9840e0`（`_strstr`）で検索して idle アニメーションディレクトリを切り出す（`0x5213cd` 以降、decompiled `FUN_00521370` に `_strstr(local_108,\"IdleAnims\")` と `_strrchr(local_108,0x5c)` を実測）。したがって本ルーチンは idle アニメーション設定系で、bit24=1 はこれを抑止する。UESP 名 `No idle anims` と整合。[確定(命令)＋部分確定（高レベル名は呼出し先の \"IdleAnims\" 文字列と 0x477db0 のオブジェクト生成からの同定）]"}
  - {target: 0x1f, status: hypothesis, text: "- 探索範囲: 全 objdump の `[reg+0x1f]` テストで `test BYTE PTR [*.+0x1f],0x1` は 0x62a06e の 1 件のみ（他は `[esp+0x1f]` や構造体コピー）。`shr ...,0x18` かつ直近に `[reg+0x1c]` 読取は 0x699f95（別構造体 `[ecx+0x58]`、パッケージではない）。即値 `0x1000000` の `test` は 0x4257db の `[esp+0x1c]` のみ。bit25..31 は同様のテスト/直近シフトが 0 件。"}
  - {target: 0x00000800, status: hypothesis, text: "#### 1.2 bit11 (0x00000800): 実行時生成（FormID >= 0xFF000000）パッケージ用マーカー／破棄対象 [確定(命令)＋部分確定]"}
  - {target: 0x5660a0, status: hypothesis, text: "- getter `0x5660a0`:"}
  - {target: 0x1c, status: hypothesis, text: "5660a0: 8b 41 1c              mov    eax,DWORD PTR [ecx+0x1c]"}
  - {target: 0xb, status: hypothesis, text: "5660a3: c1 e8 0b              shr    eax,0xb"}
  - {target: 0x1, status: hypothesis, text: "5660a6: 24 01                 and    al,0x1"}
  - {target: 0x568d38, status: hypothesis, text: "- インライン読取 `0x568d38`（`0x568bb0` 内）: `f7 43 1c 00 08 00 00  test DWORD PTR [ebx+0x1c],0x800` → `jne 0x568e00`（bit11=1 ならターゲット処理を飛ばす）。"}
  - {target: 0x566830, status: hypothesis, text: "- setter `0x566830`:"}
  - {target: 0x1c, status: hypothesis, text: "56684d: 81 4e 1c 00 08 00 00  or     DWORD PTR [esi+0x1c],0x800"}
  - {target: 0x1c, status: hypothesis, text: "566858: 81 66 1c ff f7 ff ff  and    DWORD PTR [esi+0x1c],0xfffff7ff"}
  - {target: 0xc, status: hypothesis, text: "入口で `[esi+0xc]`（TESForm FormID）を `0x446b80` に渡す。`0x446b80`（decompiled `FUN_00446b80`）は `return 0xfeffffff < param_1;` すなわち **FormID >= 0xFF000000（実行時動的 FormID）のときだけ true**。false なら setter は何も書かずに戻る。"}
  - {target: 0x1, status: hypothesis, text: "- setter 呼出しは 6 箇所すべて `push 0x1`（set）: `0x424706`, `0x42a23f`, `0x5f169f`, `0x5fa001`, `0x627608`, `0x67b64d`。clear（push 0）の呼出しは無い。"}
  - {target: 0x568730, status: hypothesis, text: "- コンストラクタ `0x568730` は `FUN_00446b80([pkg+0xc])` が true なら `flags &= ~0x800`（bit11 clear）で初期化する実測（decompiled `FUN_00568730`）。"}
  - {target: 0x5660a0, status: hypothesis, text: "- getter 0x5660a0 の呼出しは 47 箇所。代表消費:"}
  - {target: 0x649591, status: hypothesis, text: "- `0x649591`（`0x649340` パッケージ更新）: 現行パッケージ bit11=1 なら `0x5eae70(actor)` で終了 → 旧パッケージ `vtable+0x10(1)` → 新パッケージ選択へ。"}
  - {target: 0x5eb0b9, status: hypothesis, text: "- `0x5eb0b9`（`0x5eae70` パッケージ終了処理）: bit11=1 なら `0x45a500`（セーブ/ロード状態）を見て、true なら `0x45c7a0(DeleteForm)`、false なら `pkg vtable+0x10(1)` を実行。"}
  - {target: 0x5f1785, status: hypothesis, text: "- `0x5f1785`（`0x5f1590` 強制切替）、`0x5f1c66`（`0x5f1b50`）、`0x638d64`、`0x63b792`、`0x648d01`、`0x64a1a3`、`0x6583dd`、`0x679f20` 等でも bit11=1 を「終了/破棄対象」として分岐。"}
  - {target: 0xFF, status: hypothesis, text: "- 含意: bit11 は FormID が `0xFF......` の実行時生成パッケージにだけ設定/変更できる「一時パッケージ（終了時に破棄・削除する）」マーカー。ESM の 0x292A7 は非動的 FormID なのに静的 bit11=1 だが、setter の対象外なので静的フラグとして読まれる。[確定(命令)＋部分確定（名称はコード上の明示文字列なし）]"}
  - {target: 0x00004000, status: hypothesis, text: "#### 1.3 bit14 (0x00004000): AddScriptPackage で強制付与されたパッケージを保持/保護するマーカー [確定(命令)＋部分確定]"}
  - {target: 0x5660b0, status: hypothesis, text: "- getter `0x5660b0`:"}
  - {target: 0x1c, status: hypothesis, text: "5660b0: 8b 41 1c              mov    eax,DWORD PTR [ecx+0x1c]"}
  - {target: 0xe, status: hypothesis, text: "5660b3: c1 e8 0e              shr    eax,0xe"}
  - {target: 0x1, status: hypothesis, text: "5660b6: 24 01                 and    al,0x1"}
  - {target: 0x5660c0, status: hypothesis, text: "- setter `0x5660c0`:"}
  - {target: 0x4, status: hypothesis, text: "5660c0: 80 7c 24 04 00        cmp    BYTE PTR [esp+0x4],0x0"}
  - {target: 0x1c, status: hypothesis, text: "5660c7: 81 49 1c 00 40 00 00  or     DWORD PTR [ecx+0x1c],0x4000"}
  - {target: 0x1c, status: hypothesis, text: "5660d1: 81 61 1c ff bf ff ff  and    DWORD PTR [ecx+0x1c],0xffffbfff"}
  - {target: 0x51249a, status: hypothesis, text: "- setter 呼出しは **0x51249a の 1 箇所のみ**: `0x512498 push 0x1` → `0x51249a call 0x5660c0`。親関数 `0x5123a0` は script command テーブル `.data 0xb0e060`（function id `0x1097`、handler `0x5123a0`）の **AddScriptPackage**（`docs/SCRIPT_OPCODE_TABLE.md:418` の行 314 と一致）。直後に `0x5124a8/0x5124aa call 0x5f1590` で新パッケージへ強制切替、前後に旧/新パッケージへ event 0x800 / 0x200 を送出（`0x51243c`, `0x512452`）。"}
  - {target: 0x601d35, status: hypothesis, text: "- `0x601d35`（`0x601b80`）: `0x5eae70` 後、現行パッケージが存在し bit14=1 なら `[process+8]` をクリアせず保持。bit14=0 なら `0x601d41: mov DWORD PTR [edx+0x8],0` でクリア。"}
  - {target: 0x64a3c6, status: hypothesis, text: "- `0x64a3c6`（`0x64a380`）: 入口ガードで現行パッケージの bit2 / bit14 / bit1 がすべて 0 のときだけパッケージ評価・切替ブロックを実行。bit14=1 なら `jne 0x64a878` でブロックを飛ばす（自動再評価・置換を抑止）。"}
  - {target: 0x649586, status: hypothesis, text: "- `0x649586`（`0x649340`）: `[esp+0x20]!=0` の枝で現行パッケージ bit14=1 なら `jne 0x649536` で return（新パッケージ選択へ進まない）。bit14=0 なら `0x64958f`（bit11 判定・選択）へ。"}
  - {target: 0x00008000, status: hypothesis, text: "#### 1.4 bit15 (0x00008000): 実行時「PTDT ターゲット死亡（IsDead）」マーカー [確定(命令)＋部分確定]"}
  - {target: 0x5660e0, status: hypothesis, text: "- getter `0x5660e0`:"}
  - {target: 0x1c, status: hypothesis, text: "5660e0: 8b 41 1c              mov    eax,DWORD PTR [ecx+0x1c]"}
  - {target: 0xf, status: hypothesis, text: "5660e3: c1 e8 0f              shr    eax,0xf"}
  - {target: 0x1, status: hypothesis, text: "5660e6: 24 01                 and    al,0x1"}
  - {target: 0x566870, status: hypothesis, text: "- 実行時 setter `0x566870`: `0x566890 or DWORD PTR [esi+0x1c],0x8000` / `0x5668b8 and DWORD PTR [esi+0x1c],0xffff7fff`。PTDT オブジェクト `[pkg+0x28]` の type0 値 `0x569e60` が第 2 引数ポインタと一致するときだけ bit15 を設定/クリア。パッケージ FormID が動的（>=0xFF000000）でない場合はさらに `pkg vtable+0x40`（= `0x46abf0` → `0x45b670` → `0x452c20` で record flag `0x10000000` を変更フォーム記録へ登録）を呼ぶ。"}
  - {target: 0x1, status: hypothesis, text: "- setter 呼出しは 20 箇所すべて `push 0x1`（set、clear なし）。代表:"}
  - {target: 0x648f1d, status: hypothesis, text: "- `0x648f1d-0x648f38`（`0x648ed0`）: PTDT type0 オブジェクトの `vtable+0x198(1)` を呼び、真なら `0x566870([process+8], [process+0x2c], 1)`。"}
  - {target: 0x62cbb8, status: hypothesis, text: "- `0x62cbb8`, `0x62d724`, `0x62e4b9`, `0x630e06`, `0x63102b`, `0x6370a1`, `0x637f21`, `0x638483`, `0x639c48`, `0x639c83`, `0x63afca`, `0x63b214`, `0x63c374`, `0x63c3a6`, `0x647abc`, `0x647afa`, `0x64dfd0` も同様に `push 0x1`。"}
  - {target: 0x198, status: hypothesis, text: "- `vtable+0x198` の実装:"}
  - {target: 0xa6e074, status: hypothesis, text: "- Actor vtable `0xa6e074` の `+0x198` = `0x5e33b0`: 第 1 引数 true のとき `[ecx+0xb0]`（DeathState、getter `0x5e0dc0`、setter `0x5e6680`）が `1` または `2` なら true（`5e33bd cmp eax,0x2 / je; 5e33c2 cmp eax,0x1 / jne`）。既存 `tmp/re/b27_slot_residuals.md:16,84` は 1=死亡中 / 2=死亡済、`0x5e33b0` を Actor::IsDead と整理。"}
  - {target: 0xa46c44, status: hypothesis, text: "- TESObjectREFR vtable `0xa46c44` の `+0x198` = `0x4d7dd0`: `vtable+0x190` が真で `[this+0xc] != 7` のとき、`vtable+0x170` の FormID を `0x46ca20`（TESHealthForm キャスト）で取得した値の比較で true を返す（ヘルス値 <= 0 相当の判定）。base REFR の `+0x190` は `0x69d990`（`xor al,al; ret`）なので base REFR では false。"}
  - {target: 0xa6743c, status: hypothesis, text: "- その他の書き手: package vtable `0xa6743c` の `+0x54 = 0x566110` が引数 mask に `0x10000000` があれば `0x56612b or [esi+0x1c],0x8000`、`+0x60 = 0x566150` が `0x10000000` であれば `0x566166 and [esi+0x1c],~0x8000`。同じ関数で `0x08000000` は bit16 を set/clear。"}
  - {target: 0x569080, status: hypothesis, text: "- `0x569080`（`0x569020` パッケージ選択）: bit15=1 かつ bit10（Once per day、getter `0x565df0`）=0 なら `je 0x5691e5` で除外。bit15=1 かつ bit10=1 なら bit10=1 単独時と同じく `0x4200c0(actor+0x44, pkg)` を確認し真なら除外。"}
  - {target: 0x63a6b2, status: hypothesis, text: "- `0x63a6b2`（`0x63a210`）: 現行パッケージの bit15 を読み `[esp+0x18]` に保持し、`0x63a6e9` 付近で `vtable+0x18`（`0x629b70`）の第 2 引数として渡す。`0x629b70` では `bl=arg2` が 1 のとき、恒例の時間間引ぎ（`[esi+0x90]` と `GameHour` 比較）を飛ばして `0x629c58 call 0x649340` を実行し、`[esi+0xc0]` がある場合も bit15=1 なら type != 0x15 で `vtable+0x178(0)` を実行する。"}
  - {target: 0x4268de, status: hypothesis, text: "- `0x4268de`（`0x4268b0`）: bit15=1 なら `jne 0x4269c6` で登録処理をスキップ（同関数は bit11=1 かつ type!=1、type==0x13/0x11 でもスキップ）。"}
  - {target: 0x292A7, status: hypothesis, text: "- 含意: bit15 は PTDT ターゲットの IsDead(1)（Actor DeathState 1/2）で実行時に立ち、パッケージ選択での除外と更新ゲートの強制更新/抑止に使われる。ESM では 0x292A7 の 1 件のみ。[確定(命令)＋部分確定（DeathState 1/2 の名称は既存 b27 と 0x5e6680 系の挙動に基づく）]"}
  - {target: 0x000292A7, status: hypothesis, text: "### 2. PACK 0x000292A7（bits11/14/15 の唯一の実例）"}
  - {target: 0x00000000, status: hypothesis, text: "- 実体（`/tmp/opencode/v946_probe_out.txt`、レコード種別 `PACK`、ヘッダ flags `0x00000000`、payload 68 B、サブレコード切出しエラーなし）[部分確定]:"}
  - {target: 0x000292A7, status: hypothesis, text: "PACK 0x000292A7 flags=0x0 bodylen=68 ok=True"}
  - {target: 0xFC82, status: hypothesis, text: "PKDT flags (u16@0) = 0xFC82 = 0b1111110010000010"}
  - {target: 0x00, status: hypothesis, text: "raw+3 = 0x00"}
  - {target: 0xFF, status: hypothesis, text: "PSDT: month=0xFF, dow=0xFF, date=0, time=8, duration=0"}
  - {target: 82fc0600, status: hypothesis, text: "PKDT_292A7_raw=82fc0600"}
  - {target: 0xFC82, status: hypothesis, text: "flags_u16=0xFC82 bits=[1, 7, 10, 11, 12, 13, 14, 15] type=6"}
  - {target: 0x800, status: hypothesis, text: "bit11 mask=0x800 292A7=1"}
  - {target: 0x4000, status: hypothesis, text: "bit14 mask=0x4000 292A7=1"}
  - {target: 0x8000, status: hypothesis, text: "bit15 mask=0x8000 292A7=1"}
  - {target: 0x5672a0, status: hypothesis, text: "- このレコードは type=6（Travel）なので `0x5672a0` の分類は 0（`0x5672db mov [esi+0x18],0`）、行動列は `0xb152b0[0] = [0, 44]`（action 0 のみ）。action22/24 を含まないため状態 5 経路には入らない。[確定(命令)＋部分確定]"}
  - {target: 0x11d, status: hypothesis, text: "- `+0x11d` への書込み全走査（objdump 全体の `mov ... [reg+0x11d],`）は以下 13 箇所:"}
  - {target: 0x64b536, status: hypothesis, text: "0x64b536 fn 0x64b400  mov BYTE PTR [esi+0x11d],bl        ; ctor/reset (bl=0)"}
  - {target: 0x64b894, status: hypothesis, text: "0x64b894 fn 0x64b650  mov BYTE PTR [edi+0x11d],al        ; clone copy"}
  - {target: 0x650279, status: hypothesis, text: "0x650279 fn 0x650030  mov BYTE PTR [esi+0x11d],al        ; state=0 direct (al=0)"}
  - {target: 0x654e7e, status: hypothesis, text: "0x654e7e fn 0x654d00  mov BYTE PTR [esi+0x11d],bl        ; setter (arg2)"}
  - {target: 0x6553b5, status: hypothesis, text: "0x6553b5 fn 0x654f10  mov BYTE PTR [esi+0x11d],bl        ; fallback 4/9 normalizer"}
  - {target: 0x656f20, status: hypothesis, text: "0x656f20 fn 0x656c90  mov BYTE PTR [esi+0x11d],0x1       ; normalize 1..4 -> 1"}
  - {target: 0x656f29, status: hypothesis, text: "0x656f29 fn 0x656c90  mov BYTE PTR [esi+0x11d],0x6       ; normalize 6..9 -> 6"}
  - {target: 0x656fc6, status: hypothesis, text: "0x656fc6 fn 0x656c90  mov BYTE PTR [esi+0x11d],bl        ; restore"}
  - {target: 0x657169, status: hypothesis, text: "0x657169 fn 0x656c90  mov BYTE PTR [esi+0x11d],0x0       ; temp clear"}
  - {target: 0x6571c3, status: hypothesis, text: "0x6571c3 fn 0x656c90  mov BYTE PTR [esi+0x11d],bl        ; restore"}
  - {target: 0x657246, status: hypothesis, text: "0x657246 fn 0x656c90  mov BYTE PTR [esi+0x11d],al        ; clear (al=0)"}
  - {target: 0x6572f8, status: hypothesis, text: "0x6572f8 fn 0x656c90  mov BYTE PTR [esi+0x11d],0x0       ; clear"}
  - {target: 0x98f7a9, status: hypothesis, text: "(0x98f7a9/0x98f7b2 は別構造体の配列 [esi+eax+0x11d])"}
  - {target: 0x5, status: hypothesis, text: "- 状態 5 を渡す即値 `push 0x5` は **3 箇所のみ**:"}
  - {target: 0x655011, status: hypothesis, text: "- `0x655011`（`0x654f10` 内、action22 / GetUp from Chair/Bed）:"}
  - {target: 0x370, status: hypothesis, text: "655009: 8b 80 70 03 00 00     mov    eax,DWORD PTR [eax+0x370]   ; setter 0x654d00"}
  - {target: 0x124, status: hypothesis, text: "65500f: 51                    push   ecx                           ; byte [esi+0x124]"}
  - {target: 0x120, status: hypothesis, text: "655010: 52                    push   edx                           ; [esi+0x120]"}
  - {target: 0x5, status: hypothesis, text: "655011: 6a 05                 push   0x5"}
  - {target: 0x655e9f, status: hypothesis, text: "- `0x655e9f` / `0x655eb3`（`0x655bf0` 内、action24 / Dis-mount Horse、対象プロセスと自プロセスの両方）:"}
  - {target: 0x370, status: hypothesis, text: "655e95: 8b 90 70 03 00 00     mov    edx,DWORD PTR [eax+0x370]"}
  - {target: 0x7f, status: hypothesis, text: "655e9b: 6a 7f                 push   0x7f"}
  - {target: 0x0, status: hypothesis, text: "655e9d: 6a 00                 push   0x0"}
  - {target: 0x5, status: hypothesis, text: "655e9f: 6a 05                 push   0x5"}
  - {target: 0x0, status: hypothesis, text: "655ea6: 8b 45 00              mov    eax,DWORD PTR [ebp+0x0]"}
  - {target: 0x370, status: hypothesis, text: "655ea9: 8b 90 70 03 00 00     mov    edx,DWORD PTR [eax+0x370]"}
  - {target: 0x7f, status: hypothesis, text: "655eaf: 6a 7f                 push   0x7f"}
  - {target: 0x0, status: hypothesis, text: "655eb1: 6a 00                 push   0x0"}
  - {target: 0x5, status: hypothesis, text: "655eb3: 6a 05                 push   0x5"}
  - {target: 0x6558d3, status: hypothesis, text: "- 参考: `0x6558d3 push 0x5`（`0x655590` / action23）は `0x470fc0` への引数であり状態 setter ではない。"}
  - {target: 0x11d, status: hypothesis, text: "- 状態値の定義域は 0..10 の 11 値（v944 §3.1 の setter 呼出し即値 0..10 全値を再確認）。`+0x11d` 書込みに 16 超の定数は無い。停止条件「状態値が 16 超」は **非該当**。[確定(命令)]"}
  - {target: 0x15, status: hypothesis, text: "- 入り得る型は type 21（GetUp from Chair/Bed）→ 分類 0x15（21）、行動列 `[22, 44]`、および type 23（Dis-mount Horse）→ 分類 0x18（24）、行動列 `[24, 44]`。`FUN_5672a0` の switch 実測: `case 0x15 (type21) -> [pkg+0x18]=0x15`、`case 0x17 (type23) -> [pkg+0x18]=0x18`。type21/23 は ESM に 0 件。[確定(命令)＋部分確定]"}
  - {target: 0xb152b0, status: hypothesis, text: "- 行動列テーブル `0xb152b0` の 40 行（44 終端。`/tmp/opencode/v946_probe` の exe 読み出し）を全走査すると、action 22 を含む行は行 21 `[22,44]` のみ、action 24 を含む行は行 24 `[24,44]` のみ。[確定(命令)]"}
  - {target: 005672a0, status: hypothesis, text: "- `FUN_5672a0` の type→分類 switch（decompiled `FUN_005672a0` 実測）で分類 21 に写るのは type21 のみ、分類 24 に写るのは type23 のみ。ESM の type 0..11 が写る分類は 0,1,2,3,4,5,7,8,9,10,0x1d,0x1e,0x20,0x22,0x23 等で、21/24 は含まれない。[確定(命令)＋部分確定]"}
  - {target: 0x655011, status: hypothesis, text: "- したがって ESM の PACK だけからは action22/24 は呼ばれず、状態 5 の書込み 0x655011/0x655e9f/0x655eb3 にも到達しない。0x292A7 は type6（分類 0、行 [0,44]）で該当しない。[部分確定]"}
  - {target: 0x654f10, status: hypothesis, text: "- 状態 5 を書く `0x654f10`（action22）と `0x655bf0`（action24）の関数範囲に、PKDT flags `[pkg+0x1c]` を読む命令（`+0x1c]` の非 esp 参照）および package flag getter（0x565da0/0x565db0/0x565dc0/0x565dd0/0x565de0/0x565df0/0x5660a0/0x5660b0/0x5660e0）の呼出しは 0 件。`0x655590`（action23）も同様に 0 件。"}
  - {target: 0x654f10, status: hypothesis, text: "- `0x654f10` 内の `0x655132: mov eax,DWORD PTR [eax+0x1c]` は、状態 5/10 処理の後片付けで現行パッケージ（`vtable+0x184`）の bit20/21（Armor/Weapons unequipped, `shr ...0x14`/`0x15`）を読むもので、状態 5 の生成条件ではない。"}
  - {target: 0x136, status: hypothesis, text: "- 状態 5 生成は PKDT フラグビットではなく、パッケージ型（21/23 → action22/24）、actor 状態、`[this+0x136]` の家具/アニメ index と `0x4ae5d0(<=10?)`、`[this+0x120]`（対象）の有無、`0x521450` の戻り値等のみで決まる。[確定(命令)]"}
  - {target: 0x292A7, status: hypothesis, text: "- 0x292A7 の bit11/14/15/10 等のビットも状態 5 生成には関与しない（type6 のため action22/24 に到達しない）。[確定(命令)＋部分確定]"}
  - {target: 0x35, status: hypothesis, text: "### 4. CTDA 関数 index 0x35 = `GetScriptVariable`"}
  - {target: 0xb0c8c0, status: hypothesis, text: "#### 4.1 condition function table（0xb0c8c0）の構造と index 0x35 の引解決 [確定(命令)]"}
  - {target: 0x28, status: hypothesis, text: "- テーブルは 1 エントリ 0x28 B（40 B）、有効 index 0..0x170（0x171 は番兵 `\"ADD NEW FUNCTIONS BEFORE THIS ONE!!!\"`）。ベース `0xb0c8c0`。"}
  - {target: 0x00, status: hypothesis, text: "- `+0x00` name 文字列ポインタ"}
  - {target: 0x12, status: hypothesis, text: "- `+0x12` u16 パラメータ数"}
  - {target: 0x14, status: hypothesis, text: "- `+0x14` パラメータ記述子配列ポインタ（各 0xc B: `+0` name, `+4` type, `+8` optional フラグ）"}
  - {target: 0x20, status: hypothesis, text: "- `+0x20` 評価関数ポインタ（FUN_56ac50 が使用）"}
  - {target: 0x1c, status: hypothesis, text: "- `+0x1c` パラメータ初期化/検証関数（`0x4fde30` 等）"}
  - {target: 0x35, status: hypothesis, text: "- index 0x35 のエントリ VA = `0xb0c8c0 + 0x35*0x28 = 0xb0d108`（`0x35*0x28=0x848`）、評価関数ポインタ位置 = `0xb0c8e0 + 0x848 = 0xb0d128`。"}
  - {target: 0x35, status: hypothesis, text: "0x35 entry_va 0xb0d108 name 'GetScriptVariable' pc 2 fn 0x4f6710 params [('ObjectReferenceID', 4, 0), ('Variable Name', 22, 0)]"}
  - {target: 0xa4f918, status: hypothesis, text: "name ptr 0xa4f918 -> \"GetScriptVariable\"; param desc ptr 0xb0aa08:"}
  - {target: 0xa51b2c, status: hypothesis, text: "param0 name 0xa51b2c \"ObjectReferenceID\" type=0x4  optional=0"}
  - {target: 0xa51aa0, status: hypothesis, text: "param1 name 0xa51aa0 \"Variable Name\"     type=0x16 optional=0"}
  - {target: 0x4f6710, status: hypothesis, text: "eval fn ptr 0x4f6710"}
  - {target: 0x8, status: hypothesis, text: "56ac9a: 0f b7 46 08           movzx  eax,WORD PTR [esi+0x8]          ; CTDA func index (u16)"}
  - {target: 0xb0c8e0, status: hypothesis, text: "56aca5: 8b 8c 00 e0 c8 b0 00  mov    ecx,DWORD PTR [eax+eax*1+0xb0c8e0] ; entry[idx]+0x20"}
  - {target: 0x56ad49, status: hypothesis, text: "56acb0: 0f 84 93 00 00 00     je     0x56ad49"}
  - {target: 0xb0c8d0, status: hypothesis, text: "56acb6: 80 b8 d0 c8 b0 00 00  cmp    BYTE PTR [eax+0xb0c8d0],0x0  ; entry[idx]+0x10"}
  - {target: 0x10, status: hypothesis, text: "56acc7: 8b 46 10              mov    eax,DWORD PTR [esi+0x10]      ; CTDA param2"}
  - {target: 0x4f6710, status: hypothesis, text: "56acd2: ff d1                 call   ecx                           ; → 0x4f6710 for idx 0x35"}
  - {target: 0x35, status: hypothesis, text: "実測: index=0x35 の `0x56aca5` が読む `[0xb0c8e0+0x35*0x28] = [0xb0d128]` = `0x4f6710`。`0x56ac9a` の直前に index は `[esi+8]`（条件オブジェクト +8 u16）から取得される。"}
  - {target: 0x1000, status: hypothesis, text: "- `FUN_56a9c0` には `param_2 - 0x1000 < 0x171` なら `param_2 -= 0x1000` する正規化があり、`0x1035` は `0x35` に正規化される。ESM PACK の CTDA に `0x1035` は 0 件（すべて `0x35`）。"}
  - {target: 0x46bb20, status: hypothesis, text: "- param0 は type 4（form 系）。`FUN_56b1d0` が「type==4 or 6」を form 系と判定し、`FUN_56b2e0` がロード時に FormID を `0x46bb20`/`0x46b250` で TESForm ポインタへ解決して条件オブジェクト +0xc に格納する（param desc name \"ObjectReferenceID\"、例: 0xAA5B → ACHR `MaiqREF`）。"}
  - {target: 0x16, status: hypothesis, text: "- param1 は type 0x16（22）。`FUN_56b2e0` の type==0x16 特別分岐が「script 上の variableID」として `FUN_56b220`/`FUN_4fa840` で検証し、失敗時 `\"Unable to find variableID %d on script '%s' in TESConditionItem Parameter Init for %s.\"` を出す。値は文字列ではなく 4B の variableID（実データでは 1..32）。"}
  - {target: 0x4f6710, status: hypothesis, text: "- 実装 `0x4f6710`（GetScriptVariable）:"}
  - {target: 0x14, status: hypothesis, text: "4f6713: 8b 5c 24 14           mov    ebx,DWORD PTR [esp+0x14]   ; arg3 = double* result"}
  - {target: 0x10, status: hypothesis, text: "4f671a: 8b 74 24 10           mov    esi,DWORD PTR [esp+0x10]   ; arg1 = param0 TESObjectREFR*"}
  - {target: 0x4, status: hypothesis, text: "4f6722: 0f b6 46 04           movzx  eax,BYTE PTR [esi+0x4]    ; form type 分岐"}
  - {target: 0x31, status: hypothesis, text: "4f6726: 83 f8 31              cmp    eax,0x31"}
  - {target: 0x4f6798, status: hypothesis, text: "4f6729: 7c 6d                 jl     0x4f6798"}
  - {target: 0x33, status: hypothesis, text: "4f672b: 83 f8 33              cmp    eax,0x33"}
  - {target: 0x4f673b, status: hypothesis, text: "4f672f: 7e 0a                 jle    0x4f673b"}
  - {target: 0x3b, status: hypothesis, text: "4f6731: 83 f8 3b              cmp    eax,0x3b"}
  - {target: 0x4f6797, status: hypothesis, text: "4f6734: 75 61                 jne    0x4f6797"}
  - {target: 0x58, status: hypothesis, text: "4f6736: 8b 46 58              mov    eax,DWORD PTR [esi+0x58]"}
  - {target: 0x4f677e, status: hypothesis, text: "4f6739: eb 43                 jmp    0x4f677e"}
  - {target: 0x18, status: hypothesis, text: "4f6787: 8b 4c 24 18           mov    ecx,DWORD PTR [esp+0x18]   ; arg2 = param1 variableID"}
  - {target: 0x0, status: hypothesis, text: "4f678b: 6a 00                 push   0x0"}
  - {target: 0x4fa110, status: hypothesis, text: "4f6790: e8 7b 39 00 00        call   0x4fa110"}
  - {target: 0x4fa110, status: hypothesis, text: "- `0x4fa110(ecx=scriptObj, arg1=variableID, arg2=0)` は `[scriptObj+0xc]` のリストを走査し、`*(int *)*piVar2 == variableID` の要素の `double [entry+8]` を返す。見つからない場合は `\"Variable ID %08X not found. Try to recompile script '%s'.\"` を出して 0.0。`0x4fa171: fld QWORD PTR [esi+0x8]`。"}
  - {target: 0x35, status: hypothesis, text: "- したがって `func 0x35` は **`GetScriptVariable(objectReference, variableID)`**: param0 のオブジェクトに付いたスクリプトの、param1 の variableID を持つ変数の数値を返す。[確定(命令)]"}
  - {target: 0x56a578, status: hypothesis, text: "- `+0` u8 flags: bit0=OR 結合（`0x56a578 test byte [esi],0x1`）、bit1=run on target（`0x56ac6c-0x56ac7d` で actor/target を入替）、bit2=値が TESGlobal ポインタ（`0x56acdb-0x56acec` で `[global+0x24]` の float を使用）、bits5-7=比較演算子（`0x56ad03 shr eax,0x5`）。"}
  - {target: 0xa, status: hypothesis, text: "- `+8` u16 function index、`+0xa` padding"}
  - {target: 0xc, status: hypothesis, text: "- `+0xc` u32 param0（type4/6 は解決済みポインタ、ESM raw は FormID）"}
  - {target: 0x10, status: hypothesis, text: "- `+0x10` u32 param1（raw 整数/変数 ID 等）"}
  - {target: 0x14, status: hypothesis, text: "- `+0x14` byte は `FUN_56a970` が CTDT 判定フラグを書き込む領域（ESM raw は 0）。"}
  - {target: 0x56a3c0, status: hypothesis, text: "- 比較は `FUN_56ac50` の末尾 `FUN_56a3b0(operator=(flags>>5)&7, result=(float)local_8, comparison_value)`。`FUN_56a3b0` の switch 実測（decompiled/objdump `0x56a3c0..0x56a435`）:"}
  - {target: 0x56a435, status: hypothesis, text: "op 6/7: 0x56a435 で al=1（常に真）"}
  - {target: 0x35, status: hypothesis, text: "- よって index 0x35 の条件式は:"}
  - {target: 0x24, status: hypothesis, text: "（flags bit2 なら CTDA.value の代わりに TESGlobal+0x24 の float）。"}
  - {target: 0x35, status: hypothesis, text: "#### 4.3 ESM の PACK CTDA における index 0x35 の出現 [部分確定]"}
  - {target: 0x35, status: hypothesis, text: "- PACK 内 CTDA/CTDT は合計 6190（CTDA 6172、CTDT 18）。CTDA に限った index 0x35 の出現は **363 件 / 320 PACK**（全 PACK の 4.44%、CTDA の 5.88%）。CTDT の index 0x35 は 0 件。`0x1035` は 0 件。index は 47 種存在し最大は 0x16d。[部分確定]"}
  - {target: 0x35, status: hypothesis, text: "- index 0x35 の内訳（363 件）[部分確定]:"}
  - {target: 0x00, status: hypothesis, text: "flags byte 分布: 0x00:256, 0x01:41, 0x02:1, 0x20:15, 0x40:12, 0x41:3, 0x60:23, 0x64:1, 0x80:8, 0x81:1, 0xa0:2"}
  - {target: 0x0000AA5C, status: hypothesis, text: "PACK 0x0000AA5C EDID=MaiqTravel1"}
  - {target: 0x00, status: hypothesis, text: "flags=0x00 (op==, ORなし, target通常), value=0.0, index=0x35(53),"}
  - {target: 0x0000AA5B, status: hypothesis, text: "param0=0x0000AA5B (ACHR MaiqREF), param1=1"}
  - {target: 0x0000AA5D, status: hypothesis, text: "PACK 0x0000AA5D EDID=MaiqTravel2"}
  - {target: 0x00, status: hypothesis, text: "flags=0x00, value=1.0, index=0x35, param0=0x0000AA5B, param1=1"}
  - {target: 0x0008DA05, status: hypothesis, text: "他の例: `PACK 0x0008DA05` flags=0x60（op3 >=）、value=1.0、param0=0x00013989、param1=4。`PACK 0x00081736` flags=0x00、value=3.0、param0=0x000131C5（ACHR SESylRef）、param1=2。"}
  - {target: 0x00000004, status: hypothesis, text: "bit2    0x00000004   1079    bit2=1 の生PKDT実在   5690b4: 8b 4f 1c   mov ecx,[edi+0x1c]"}
  - {target: 0x2, status: hypothesis, text: "5690b7: c1 e9 02   shr ecx,0x2"}
  - {target: 0x00000200, status: hypothesis, text: "bit9    0x00000200    201    bit9=1 の生PKDT実在   6495cb: 8b 45 1c   mov eax,[ebp+0x1c]"}
  - {target: 0x9, status: hypothesis, text: "6495ce: c1 e8 09   shr eax,0x9"}
  - {target: 0x00000400, status: hypothesis, text: "bit10   0x00000400    676    bit10=1 の生PKDT実在  565df0: 8b 41 1c   mov eax,[ecx+0x1c]"}
  - {target: 0xa, status: hypothesis, text: "565df3: c1 e8 0a   shr eax,0xa"}
  - {target: 0x1, status: hypothesis, text: "565df6: 24 01      and al,0x1"}
  - {target: 0x00008000, status: hypothesis, text: "bit15   0x00008000      1    292A7 生バイトで1      5660e0: 8b 41 1c   mov eax,[ecx+0x1c]"}
  - {target: 0xf, status: hypothesis, text: "5660e3: c1 e8 0f   shr eax,0xf"}
  - {target: 0x1, status: hypothesis, text: "5660e6: 24 01      and al,0x1"}
  - {target: 0x5660e0, status: hypothesis, text: "569080: call 0x5660e0（選択判定）"}
  - {target: 0x01000000, status: hypothesis, text: "bit24   0x01000000      7    7件の生PKDTで bit24=1  62a06e: f6 40 1f 01 test BYTE PTR [eax+0x1f],0x1"}
  - {target: 0x292A7, status: hypothesis, text: "- bit15 は ESM 1 件（0x292A7）で、getter 0x5660e0 が `(flags>>15)&1` を返し、`0x569020` の `0x569080` で実際に参照される。bit2/bit9/bit10 は ESM に多数実在し、同じビット抽出コードで正しく数えられている（bit25..31 が全て 0 であることも同時に確認）。[部分確定＋確定(命令)]"}
  - {target: 0x292A7, status: hypothesis, text: "### 2. 0x292A7 生バイトからの bit11 / bit14 / bit15 直接抽出 [部分確定]"}
  - {target: 0xFC82, status: hypothesis, text: "flags u16 little-endian = 0xFC82"}
  - {target: 0xFC82, status: hypothesis, text: "0xFC82 & 0x0800 (bit11) = 0x0800 -> bit11=1"}
  - {target: 0xFC82, status: hypothesis, text: "0xFC82 & 0x4000 (bit14) = 0x4000 -> bit14=1"}
  - {target: 0xFC82, status: hypothesis, text: "0xFC82 & 0x8000 (bit15) = 0x8000 -> bit15=1"}
  - {target: 0x06, status: hypothesis, text: "0x06   0xb0c9b0   GetPos                       0x4f4410   ← PACK CTDA に未出現（index集計に0x06なし）"}
  - {target: 0x34, status: hypothesis, text: "0x34   0xb0d0e0   SayTo                        0x0        ← 0x35 の直前（別関数）"}
  - {target: 0x35, status: hypothesis, text: "0x35   0xb0d108   GetScriptVariable            0x4f6710   ← 対象"}
  - {target: 0x36, status: hypothesis, text: "0x36   0xb0d130   StartQuest                   0x0        ← 0x35 の直後（別関数）"}
  - {target: 0x3a, status: hypothesis, text: "0x3a   0xb0d1d0   GetStage                     0x4f4b70   ← 出現 1887 件（別関数の実例）"}
  - {target: 0x170, status: hypothesis, text: "0x170  0xb10240   ClearOwnership               0x0        ← 有効最終 index"}
  - {target: 0x171, status: hypothesis, text: "0x171  0xb10268   ADD NEW FUNCTIONS BEFORE THIS ONE!!! 0x0  ← 番兵"}
  - {target: 0xb0c8c0, status: hypothesis, text: "- `0xb0c8c0 + 0x06*0x28 = 0xb0c9b0`、`0xb0c8c0 + 0x35*0x28 = 0xb0d108`、`0xb0c8c0 + 0x3a*0x28 = 0xb0d1d0`。evaluator は `index*0x28` を `lea/add` で計算し `+0xb0c8e0` から関数ポインタを読む（`[0xb0d128]=0x4f6710`）。0x35 の前後 0x34/0x36 が別名・別関数、0x06 が未出現でも表引きは 0x06 のエントリを指し、0x3a は別の実在関数 `GetStage` を指すので、index のずれや表基底のずれではない。[確定(命令)]"}
  - {target: 0x171, status: hypothesis, text: "- index の範囲チェックは `FUN_56b1d0` / `FUN_56b2e0` に `cmp ...,0x171 / ja` があり、`0x171` は番兵（param count 0、fn 0）。有効 index は 0..0x170。CTDA ロード時の `FUN_56a9c0` は `0x1035` を `0x35` に正規化するが、ESM PACK の CTDA index は全て 0..0x16d で `0x1035` は 0 件。[確定(命令)＋部分確定]"}
  - {target: 0x35, status: hypothesis, text: "### 4. CTDA index 0x35 の実データ対照 [部分確定]"}
  - {target: 0xAA5C, status: hypothesis, text: "- 363 件の param0 はすべて form 系参照（ACHR/REFR/ACRE、28 件は mod index 0 外などで未解決）で、param1 は 1..32 の小さい variableID。M'aiq の 2 件は `0xAA5C` が `==0.0`、`0xAA5D` が `==1.0` で、同じ `MaiqREF`（0xAA5B）の variableID 1 の値で Travel パッケージを順に切り替える形になっており、`GetScriptVariable(objectRef, variableID)` の解釈と整合する。[部分確定＋確定(命令)]"}
  - {target: 0x292A7, status: hypothesis, text: "条件1 PKDT 残ビット（bit24 / bit11 / bit14 / bit15）の exe 読み手確定、0x292A7 全サブレコード提示"}
  - {target: 0x62a010, status: hypothesis, text: "→ PASS。bit24=0x62a010 内 0x62a06e の byte [pkg+0x1f]&1（idle 処理抑止）、"}
  - {target: 0x5660a0, status: hypothesis, text: "bit11=getter 0x5660a0 / setter 0x566830（動的 FormID 限定）/ 0x568d38、一時パッケージ破棄、"}
  - {target: 0x5660b0, status: hypothesis, text: "bit14=getter 0x5660b0 / setter 0x5660c0（AddScriptPackage 0x5123a0 のみ）、保持・自動切替抑止、"}
  - {target: 0x5660e0, status: hypothesis, text: "bit15=getter 0x5660e0 / setter 0x566870（PTDT target IsDead(1)）、選択除外・更新強制。"}
  - {target: 0x292A7, status: hypothesis, text: "0x292A7: EDID=XXXMeryaranExplore3, PKDT len4 82fc0600 = flags0xFC82 bits1,7,10,11,12,13,14,15, type6,"}
  - {target: 0x655011, status: hypothesis, text: "→ PASS。書込み 0x655011 / 0x655e9f / 0x655eb3 の 3 箇所、type21/23 のみ、action22/24 は行21/24のみ、"}
  - {target: 0x35, status: hypothesis, text: "条件3 CTDA index 0x35 の名前・引数・比較式、ESM 出現"}
  - {target: 0x16, status: hypothesis, text: "→ PASS。GetScriptVariable、param0 ObjectReferenceID(type4/ref)、param1 Variable Name(variableID,type0x16)、"}
  - {target: 0x4f6710, status: hypothesis, text: "fn 0x4f6710 → 0x4fa110。PACK CTDA 363 件 / 320 PACK、0x1035=0、CTDT=0。Maiq 実例 2 件。（§4）"}
  - {target: 0x292A7, status: hypothesis, text: "0x292A7 生バイトから bit11/14/15=1 を直接抽出、CTDA 表の 0x06(未出現)/0x34/0x35/0x36/0x3a/0x170/0x171 対照。"}
  - {target: 0x35, status: hypothesis, text: "→ 非該当。状態値は 0..10 の 11 値のみ（16 超なし）。index 0x35 は表引き可能（GetScriptVariable）。"}
  - {target: 0x1c, status: hypothesis, text: "ESM 件数は `/tmp/opencode/v946_probe.py` の全 7209 件走査（v932 と一致）。UESP 名は `Oblivion Mod:Mod File Format/PACK`（v932 の記載）に基づく。bit11/14/15/16 は UESP 名なし、bit24 は UESP 名あり。bit25..31 は ESM 0 件かつ今回の検索（全 objdump の `[reg+0x1c..0x1f]` テスト、0xb/0xe/0xf/0x18 シフト、各マスク即値、getter/setter 呼出し）で読手なし。"}
  - {target: 0x00000001, status: hypothesis, text: "0   0x00000001   386   Offers services                    test byte [pkg+0x1c],1（0x5f1c66 付近・0x64958f 等と併用）"}
  - {target: 0x00000002, status: hypothesis, text: "1   0x00000002  1567   Must reach location                0x649544 shr eax,1/test al,1（0x649340 内）; 0x64952b は bit1=0 で即選択"}
  - {target: 0x00000004, status: hypothesis, text: "2   0x00000004  1079   Must complete                      0x5690b4 mov ecx,[edi+0x1c]; shr ecx,2; test cl,1"}
  - {target: 0x00000008, status: hypothesis, text: "3   0x00000008    93   Lock doors at package start        getter 0x4bf150; event 0x645a30 @0x5e6e50/0x649691"}
  - {target: 0x00000010, status: hypothesis, text: "4   0x00000010    92   Lock doors at package end          getter 0x565db0（mov al,[ecx+0x1c]; shr al,4; and al,1）; 0x601c75/0x649396/0x6493ff/0x64a7a7"}
  - {target: 0x00000020, status: hypothesis, text: "5   0x00000020   141   Lock doors at location             getter 0x565dd0; 0x5e6ee6/0x636dcd/0x63c09c/0x649a8d/0x649bc0/0x652fb0/0x65924b"}
  - {target: 0x00000040, status: hypothesis, text: "6   0x00000040    56   Unlock doors at package start      getter 0x565da0; 0x5e6e63/0x6496a5（event 0x645af0）"}
  - {target: 0x00000080, status: hypothesis, text: "7   0x00000080    55   Unlock doors at package end        getter 0x565dc0; 0x601c23/0x6493a2/0x649636/0x64a7ba"}
  - {target: 0x00000100, status: hypothesis, text: "8   0x00000100   165   Unlock doors at location           getter 0x565de0; 0x5e6f4a/0x636e26/0x63c0f5/0x649ae7/0x649c1a/0x653009/0x6592a5"}
  - {target: 0x00000200, status: hypothesis, text: "9   0x00000200   201   Continue if PC near                0x6495cb mov eax,[ebp+0x1c]; shr eax,9; test al,1; 0x5f1c7f も同型"}
  - {target: 0x00000400, status: hypothesis, text: "10  0x00000400   676   Once per day                       getter 0x565df0（mov eax,[ecx+0x1c]; shr eax,0xa; and al,1）; 0x56908b/0x569094"}
  - {target: 0x00000800, status: hypothesis, text: "11  0x00000800     1   UESP名なし：実行時生成一時パッケージ用  getter 0x5660a0（>>0xb&1）; setter 0x566830（0x56684d/0x566858、FormID>=0xFF000000限定）; inline 0x568d38"}
  - {target: 0xFF000000, status: hypothesis, text: "（FormID>=0xFF000000限定で設定可、終了時に破棄）"}
  - {target: 0x00001000, status: hypothesis, text: "12  0x00001000  1702   Skip fallout behavior              0x5ed7b9 mov eax,[[actor+0x58]+8]; mov eax,[eax+0x1c]; shr eax,0xc/test"}
  - {target: 0x00002000, status: hypothesis, text: "13  0x00002000   570   Always run                        0x629e54 shr eax,0xd/test（event 0x201）; 0x5f9568; clone 0x643f72"}
  - {target: 0x00004000, status: hypothesis, text: "14  0x00004000     1   UESP名なし：AddScriptPackage 固定パッケージ  getter 0x5660b0（>>0xe&1）; setter 0x5660c0（0x5660c7/0x5660d1、0x51249a のみ）"}
  - {target: 0x601d35, status: hypothesis, text: "（保持・自動再選択を抑止）                                消費 0x601d35/0x64a3c6/0x649586"}
  - {target: 0x00008000, status: hypothesis, text: "15  0x00008000     1   UESP名なし：PTDT ターゲット死亡マーカー getter 0x5660e0（>>0xf&1）; setter 0x566870（0x566890/0x5668b8、IsDead(1)）"}
  - {target: 0x54, status: hypothesis, text: "（IsDead 時セット、選択除外・更新強制）                    vtable+0x54=0x566110/ +0x60=0x566150; 消費 0x569080/0x63a6b2/0x4268de"}
  - {target: 0x00010000, status: hypothesis, text: "16  0x00010000     0   UESP名なし：実行時ビット/record flag 0x08000000 対応"}
  - {target: 0x54, status: hypothesis, text: "vtable+0x54=0x566110（or 0x10000）/ +0x60=0x566150（clear）/ setter 0x5668e0; テスト test byte [..+0x1e],1"}
  - {target: 0x00020000, status: hypothesis, text: "17  0x00020000    37   Always sneak                       clone 0x643f8d-0x643f98（bit17 コピー）"}
  - {target: 0x00040000, status: hypothesis, text: "18  0x00040000   158   Allow swimming                     0x5e3488 ... [[actor+0x58]+8]→+0x1c; shr eax,0x12/test"}
  - {target: 0x00080000, status: hypothesis, text: "19  0x00080000    79   Allow falls                        0x5e34de [[actor+0x58]+8]+0x1c; shr eax,0x13/test"}
  - {target: 0x00100000, status: hypothesis, text: "20  0x00100000   349   Armor unequipped                   0x629c14 shr eax,0x14/test; 0x629db4; setter 0x60e4d7/0x60ee1a/0x60f9d0"}
  - {target: 0x00200000, status: hypothesis, text: "21  0x00200000   860   Weapons unequipped                 0x629c1d shr ecx,0x15/test; 0x629dc3; setter 0x60e4b7/0x60ee34/0x60f9ea"}
  - {target: 0x00400000, status: hypothesis, text: "22  0x00400000   388   Defensive combat                   0x60f654 shr eax,0x16/test; setter 0x5f9f2f or [pkg+0x1c],0x400006"}
  - {target: 0x00800000, status: hypothesis, text: "23  0x00800000    65   Use horse                          0x601f9a shr ecx,0x17/test（[[actor+0x58]+8]+0x1c）; setter 0x60e497/0x60f9b5"}
  - {target: 0x01000000, status: hypothesis, text: "24  0x01000000     7   No idle anims（UESP名を exe で確認）  0x62a010（HighProcess vtable 0xa71814 +0x48）内 0x62a06e:"}
  - {target: 0x1f, status: hypothesis, text: "test BYTE PTR [eax+0x1f],0x1（現在 pkg）"}
  - {target: 0x02000000, status: hypothesis, text: "25  0x02000000     0   未確認（ESM 0 件、exe 読手なし）     検索範囲: 全 objdump の +0x1c..+0x1f テスト/シフト/マスク即値、getter 群"}
  - {target: 0x04000000, status: hypothesis, text: "26  0x04000000     0   未確認（同上）"}
  - {target: 0x08000000, status: hypothesis, text: "27  0x08000000     0   未確認（同上）"}
  - {target: 0x10000000, status: hypothesis, text: "28  0x10000000     0   未確認（同上）"}
  - {target: 0x20000000, status: hypothesis, text: "29  0x20000000     0   未確認（同上）"}
  - {target: 0x40000000, status: hypothesis, text: "30  0x40000000     0   未確認（同上）"}
  - {target: 0x80000000, status: hypothesis, text: "31  0x80000000     0   未確認（同上）"}
  - {target: 0x48, status: hypothesis, text: "1. **bit24**: v932 は「UESP 名のみ、exe xref 未検出」としたが、HighProcess vtable `+0x48`（`0xa7185c -> 0x62a010`）内の `0x62a06e: test BYTE PTR [eax+0x1f],0x1` で現在パッケージの bit24 を直接テストしていた。呼出し先 `0x521450`→`0x46d3f0`/`0x521370` に文字列 `\"IdleAnims\"` があり、UESP 名 `No idle anims` と整合する。[確定(命令)＋部分確定]"}
  - {target: 0x54, status: hypothesis, text: "3. **bit16**: ESM 0 件。v932 の通り実行時 set/clear のみあるが、vtable `+0x54/+0x60` は record flag `0x10000000` と `0x08000000` をそれぞれ bit15/bit16 に対応させる実装（`or/and [pkg+0x1c],0x8000/0x10000`）。[確定(命令)]"}
  - {target: 0x35, status: hypothesis, text: "4. **CTDA index 0x35**: v932 §未確認の「M'aiq CTDA func index 0x35 の意味未同定」は、condition function table `0xb0c8c0` の index 0x35 エントリ `GetScriptVariable`（fn `0x4f6710`、param0 ObjectReferenceID、param1 Variable Name=variableID）と確定。UESP 条件関数一覧の名前と一致。[確定(命令)]"}
  - {target: 0x48, status: hypothesis, text: "- bit24 の HighProcess `+0x48` メソッド自体の公式名（idle アニメーション再生のどのサブ種別か、0x477db0/0x474c50 が作る 0x2c B オブジェクトの厳密な型名）は未確定。ただし `0x521370` の `\"IdleAnims\"` 文字列検索と `0x477db0` のオブジェクト生成まで実測。 [部分確定]"}
  - {target: 0x5e33b0, status: hypothesis, text: "- bit11/14/15 のゲーム内正式名称はバイナリに文字列として存在せず、本報告の役割名は命令読解からの機能名。特に bit15 の Actor DeathState `1/2` の公式名（死亡中/死亡済）は既存 `tmp/re/b27_slot_residuals.md` の整理に依拠し、本レーンでは 0x5e33b0 のフィールド比較と 0x5e6680 setter の構造まで再確認した。 [部分確定]"}
  - {target: 0x1c, status: hypothesis, text: "- bit25..31 は ESM 0 件で、全 objdump の直接パターン検索（`[reg+0x1c..0x1f]` テスト、シフト 0xb/0xe/0xf/0x18、マスク即値、getter 呼出し）で読手を発見できなかった。間接テーブル・別構造体経由の可能性は未確認。 [部分確定]"}
  - {target: 0x566110, status: hypothesis, text: "- `0x566110/0x566150`（vtable +0x54/+0x60）を呼ぶ上位経路（record flag 0x10000000/0x08000000 の変更元）は、0x46b600/0x46abf0 の save/load 連携までで、フラグを発行する個別ゲームイベントは未追跡。 [部分確定]"}
  - {target: 0x1f, status: hypothesis, text: "- PKDT flags の解析・デバッグ表示では bit11/14/15/24 の機能名（一時パッケージ / AddScriptPackage 固定 / 死亡ターゲット / No idle anims）を区別し、特に bit24 は `[pkg+0x1f]` の byte テストとして扱う。"}
  - {target: 0x35, status: hypothesis, text: "- CTDA index 0x35 は `GetScriptVariable(objectRef, variableID)` として `param0` の FormID 解決と `param1` の整数 variableID を保持する（文字列ではない）。比較演算子は `(flags>>5)&7` の 0..5 と、bit0=OR / bit1=run-on-target / bit2=global を実装する。"}
  - {target: 0x62a010, status: hypothesis, text: "1. bit24 の `0x62a010` から `0x477db0`/`0x474c50` が生成する 0x2c B オブジェクトのクラス名を RTTI/vtable から同定。"}
  - {target: 0x566830, status: hypothesis, text: "2. bit11 の `0x566830` 呼出し 6 箇所の各コンテキスト（一時パッケージ生成・破棄のライフサイクル）を関数単位で命名。"}
  - {target: 0x649340, status: hypothesis, text: "3. bit14 消費の `0x649340` `[esp+0x20]` フラグの上流（どの呼出し元がどの条件で 1 にするか）の整理。"}
  - {target: 0x11d, status: hypothesis, text: "- **「状態値が 16 超の場合は全数表にして止まる」: 非該当。** 状態値は 0..10 の 11 値のみ（v944 §3.1 の setter/直接書込み全数、本調査の `+0x11d` 書込み 13 箇所の走査でも 16 超の定数なし）。"}
  - {target: 0x35, status: hypothesis, text: "- **「index 0x35 の関数が表引き不能なら探索範囲を書いて止まる」: 非該当。** condition function table `0xb0c8c0` の index 0x35 を直接読み、`GetScriptVariable`（fn `0x4f6710`、2 引数）を確定した。"}
値表: claims.tsv#49193-49467, targets.tsv

# v946 — PACK PKDT 残ビット（bit24 / bit11 / bit14 / bit15）・状態値 5・CTDA 関数 index 0x35

計測日: 2026-12-16。Lane #296（read-only。`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし、正典 read-only）。
入力:
- `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）
- `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）
- `/mnt/d/re/objdump_text.txt`（112,544,890 B、2,278,001 行）
- `docs/Oblivion_decompiled.c`（read-only 参照）、`docs/SCRIPT_OPCODE_TABLE.md`（read-only 参照）
- 既存成果物: `tmp/re/v932_pack_struct.md`、`tmp/re/v944_pack_states.md`、`tmp/re/v933_crea_matrix.md`、`tmp/re/b27_slot_residuals.md`（死亡状態の既存整理の突合用）

probe / 抽出物:
- `/tmp/opencode/v946_probe.py` → `/tmp/opencode/v946_probe_out.txt`（PACK PKDT ビット全数、0x292A7 実体、PACK CTDA index 全数、index 0x35 実例・参照先解決）
- `/tmp/opencode/v946_ctda_table.py` → `/tmp/opencode/v946_ctda_table.txt`（CTDA 関数表 0xb0c8c0 の直接読み）
- `/tmp/opencode/v946_summary.txt`（0x292A7 生バイトからのビット抽出）
- 逆アセンブリ検索は `/mnt/d/re/objdump_text.txt` を直接走査（VA は本文に原文記載）

---

## 質問

1. PKDT flags の残ビット（bit24 と bit11/14/15）の意味を exe の読み手から確定する。bit24 は v932 で UESP 名のみ（exe xref 未検出）とされた。bits11/14/15 は 1 件のみ出現（PACK 0x000292A7）とされるが、その PACK の型・全サブレコード・フラグ実値を示す。読めないビットは探索範囲を明記。
2. 状態値 5 の生成条件と入る型（v944: type21/23、書込み 0x655011/0x655e95/0x655ea9）を再確認し、状態値 5 に関連する PKDT フラグビットとの関係を確定する。状態値 5 が ESM 上で到達不能であることも確認。
3. CTDA 関数 index 0x35（10進53）の意味・名前・引数・比較式を exe（condition function table）から確定する。ESM の PACK CTDA で index 0x35 の出現件数・実例も示す。
4. 関連する PKDT フラグビット表（全ビット 0..31、意味、exe 参照関数 VA、実 ESM 出現件数）を最終版にまとめる。UESP と食い違う点は実データ/命令を正として明記。

陰性対照（必須）:
- 既知の PKDT ビット（bit2 / bit9 / bit10 / bit15 など 3 つ以上）を実データと命令で確認。
- CTDA index 0x35 の対照として別 index・未出現 index を挙げ、表引き位置のずれでないことを示す。
- 0x292A7 の PKDT 生バイトから bits11/14/15 を直接抽出して示す。

---

## 事実

### 0. 全体確認 [部分確定 + 確定(命令)]

```text
$ python3 /tmp/opencode/v946_probe.py
total_records 1167016 packs 7209 bad 0
pkdt_len_counts {8: 6648, 4: 561}
bitcounts 0..31: [386, 1567, 1079, 93, 92, 141, 56, 55, 165, 201, 676, 1, 1702, 570, 1, 1, 0, 37, 158, 79, 349, 860, 388, 65, 7, 0, 0, 0, 0, 0, 0, 0]
bitcounts len4: [10, 142, 54, 7, 13, 10, 5, 10, 12, 43, 51, 1, 37, 21, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
bitcounts len8: [376, 1425, 1025, 86, 79, 131, 51, 45, 153, 158, 625, 0, 1665, 549, 0, 0, 0, 37, 158, 79, 349, 860, 388, 65, 7, 0, 0, 0, 0, 0, 0, 0]
distinct flag values 308
bit24 recs: [('0xcb41','0x1400000',6,'8','0000400106000000'), ('0x14f38','0x1480000',6,'8','0000480106000000'), ('0x14f37','0x1480000',6,'8','0000480106000000'), ('0xcba7b','0x1001000',6,'8','0010000106000000'), ('0x7baa0','0x1301002',6,'8','0210300106617373'), ('0x22e89','0x1001404',0,'8','0414000100aab20e'), ('0x22e76','0x1201000',6,'8','0010200106000000')]
bit11/14/15 recs: [('0x292a7','0xfc82',6,'4','82fc0600')]
```

- v932 §1.2 のビット別件数（bit0..24）と 7209 件・308 種・最大ビット24・bit25..31=0 は完全一致した。[部分確定]
- PKDT type 分布も v944 と一致（type0=741, 1=208, 2=75, 3=829, 4=725, 5=1820, 6=1924, 7=40, 8=751, 9=80, 10=11, 11=5、type21/23=0）。[部分確定]

---

### 1. PKDT 残ビットの exe 読み手

#### 1.1 bit24 (0x01000000): HighProcess vtable +0x48 の 0x62a010 内で `[pkg+0x1f] & 1` を直接テスト（v932 の未検出を訂正）[確定(命令) + 部分確定]

- v932 は 32bit の `[reg+0x1c]` に対するシフト/マスクだけを探索したため見落としていた。実体は **パッケージポインタ +0x1f（フラグ第 4 バイト）の bit0** を直接テストしている。
- HighProcess vtable `0xa71814` のスロット `+0x48` のポインタは `0xa7185c` に `0x62a010`（PE 読出し実測: `0xa7185c -> 0x62a010`）。base `0xa72684` / player `0xa72d64` の同スロットは `0x68f970`（stub `ret 4`）。

```text
  62a05e:	e8 1d 63 fb ff       	call   0x5e0380          ; actor -> 現在パッケージ（process vtable+0x184）
  62a063:	85 c0                	test   eax,eax
  62a065:	74 0d                	je     0x62a074
  62a067:	8b ce                	mov    ecx,esi
  62a069:	e8 12 63 fb ff       	call   0x5e0380
  62a06e:	f6 40 1f 01          	test   BYTE PTR [eax+0x1f],0x1   ; PKDT flags bit24
  62a072:	75 5b                	jne    0x62a0cf          ; bit24=1 なら early return
```

- `0x5e0380`（decompiled 該当）は `actor+0x58` のプロセス vtable `+0x184` を呼び、現在パッケージを返す getter。`0x62a06e` の `eax` はその戻り値 = 現在パッケージ（flags は `pkg+0x1c`、`+0x1f` はその第 4 バイト）。
- `0x62a010` の本体はこのガードの後、`0x521450(0xb362c0, actor, process vtable+0xcc()の戻り値)` → `0x520200` → `0x477db0`（`0x474c50` で 0x2c B のオブジェクトを作り `[ebx+0xd0]` に格納）を実行する。
- `0x521450` は `0x46d3f0`（モデル/パス取得）→ `0x521370` を呼び、`0x521370` は文字列 `0xa538d0`（`"IdleAnims"`）を `0x5213d7: call 0x9840e0`（`_strstr`）で検索して idle アニメーションディレクトリを切り出す（`0x5213cd` 以降、decompiled `FUN_00521370` に `_strstr(local_108,"IdleAnims")` と `_strrchr(local_108,0x5c)` を実測）。したがって本ルーチンは idle アニメーション設定系で、bit24=1 はこれを抑止する。UESP 名 `No idle anims` と整合。[確定(命令)＋部分確定（高レベル名は呼出し先の "IdleAnims" 文字列と 0x477db0 のオブジェクト生成からの同定）]
- 探索範囲: 全 objdump の `[reg+0x1f]` テストで `test BYTE PTR [*.+0x1f],0x1` は 0x62a06e の 1 件のみ（他は `[esp+0x1f]` や構造体コピー）。`shr ...,0x18` かつ直近に `[reg+0x1c]` 読取は 0x699f95（別構造体 `[ecx+0x58]`、パッケージではない）。即値 `0x1000000` の `test` は 0x4257db の `[esp+0x1c]` のみ。bit25..31 は同様のテスト/直近シフトが 0 件。

#### 1.2 bit11 (0x00000800): 実行時生成（FormID >= 0xFF000000）パッケージ用マーカー／破棄対象 [確定(命令)＋部分確定]

- getter `0x5660a0`:
```text
  5660a0:	8b 41 1c             	mov    eax,DWORD PTR [ecx+0x1c]
  5660a3:	c1 e8 0b             	shr    eax,0xb
  5660a6:	24 01                	and    al,0x1
  5660a8:	c3                   	ret
```
- インライン読取 `0x568d38`（`0x568bb0` 内）: `f7 43 1c 00 08 00 00  test DWORD PTR [ebx+0x1c],0x800` → `jne 0x568e00`（bit11=1 ならターゲット処理を飛ばす）。
- setter `0x566830`:
```text
  56684d:	81 4e 1c 00 08 00 00 	or     DWORD PTR [esi+0x1c],0x800
  566858:	81 66 1c ff f7 ff ff 	and    DWORD PTR [esi+0x1c],0xfffff7ff
```
  入口で `[esi+0xc]`（TESForm FormID）を `0x446b80` に渡す。`0x446b80`（decompiled `FUN_00446b80`）は `return 0xfeffffff < param_1;` すなわち **FormID >= 0xFF000000（実行時動的 FormID）のときだけ true**。false なら setter は何も書かずに戻る。
- setter 呼出しは 6 箇所すべて `push 0x1`（set）: `0x424706`, `0x42a23f`, `0x5f169f`, `0x5fa001`, `0x627608`, `0x67b64d`。clear（push 0）の呼出しは無い。
- コンストラクタ `0x568730` は `FUN_00446b80([pkg+0xc])` が true なら `flags &= ~0x800`（bit11 clear）で初期化する実測（decompiled `FUN_00568730`）。
- getter 0x5660a0 の呼出しは 47 箇所。代表消費:
  - `0x649591`（`0x649340` パッケージ更新）: 現行パッケージ bit11=1 なら `0x5eae70(actor)` で終了 → 旧パッケージ `vtable+0x10(1)` → 新パッケージ選択へ。
  - `0x5eb0b9`（`0x5eae70` パッケージ終了処理）: bit11=1 なら `0x45a500`（セーブ/ロード状態）を見て、true なら `0x45c7a0(DeleteForm)`、false なら `pkg vtable+0x10(1)` を実行。
  - `0x5f1785`（`0x5f1590` 強制切替）、`0x5f1c66`（`0x5f1b50`）、`0x638d64`、`0x63b792`、`0x648d01`、`0x64a1a3`、`0x6583dd`、`0x679f20` 等でも bit11=1 を「終了/破棄対象」として分岐。
- 含意: bit11 は FormID が `0xFF......` の実行時生成パッケージにだけ設定/変更できる「一時パッケージ（終了時に破棄・削除する）」マーカー。ESM の 0x292A7 は非動的 FormID なのに静的 bit11=1 だが、setter の対象外なので静的フラグとして読まれる。[確定(命令)＋部分確定（名称はコード上の明示文字列なし）]

#### 1.3 bit14 (0x00004000): AddScriptPackage で強制付与されたパッケージを保持/保護するマーカー [確定(命令)＋部分確定]

- getter `0x5660b0`:
```text
  5660b0:	8b 41 1c             	mov    eax,DWORD PTR [ecx+0x1c]
  5660b3:	c1 e8 0e             	shr    eax,0xe
  5660b6:	24 01                	and    al,0x1
  5660b8:	c3                   	ret
```
- setter `0x5660c0`:
```text
  5660c0:	80 7c 24 04 00       	cmp    BYTE PTR [esp+0x4],0x0
  5660c7:	81 49 1c 00 40 00 00 	or     DWORD PTR [ecx+0x1c],0x4000
  5660d1:	81 61 1c ff bf ff ff 	and    DWORD PTR [ecx+0x1c],0xffffbfff
```
- setter 呼出しは **0x51249a の 1 箇所のみ**: `0x512498 push 0x1` → `0x51249a call 0x5660c0`。親関数 `0x5123a0` は script command テーブル `.data 0xb0e060`（function id `0x1097`、handler `0x5123a0`）の **AddScriptPackage**（`docs/SCRIPT_OPCODE_TABLE.md:418` の行 314 と一致）。直後に `0x5124a8/0x5124aa call 0x5f1590` で新パッケージへ強制切替、前後に旧/新パッケージへ event 0x800 / 0x200 を送出（`0x51243c`, `0x512452`）。
- 消費は getter の 3 箇所:
  - `0x601d35`（`0x601b80`）: `0x5eae70` 後、現行パッケージが存在し bit14=1 なら `[process+8]` をクリアせず保持。bit14=0 なら `0x601d41: mov DWORD PTR [edx+0x8],0` でクリア。
  - `0x64a3c6`（`0x64a380`）: 入口ガードで現行パッケージの bit2 / bit14 / bit1 がすべて 0 のときだけパッケージ評価・切替ブロックを実行。bit14=1 なら `jne 0x64a878` でブロックを飛ばす（自動再評価・置換を抑止）。
  - `0x649586`（`0x649340`）: `[esp+0x20]!=0` の枝で現行パッケージ bit14=1 なら `jne 0x649536` で return（新パッケージ選択へ進まない）。bit14=0 なら `0x64958f`（bit11 判定・選択）へ。
- 含意: bit14 は AddScriptPackage が付けたパッケージに立ち、終了処理でポインタを残し、自動パッケージ評価・切替を抑止する（スクリプト指定パッケージの固定）。[確定(命令)＋部分確定（名称はコード上の明示文字列なし）]

#### 1.4 bit15 (0x00008000): 実行時「PTDT ターゲット死亡（IsDead）」マーカー [確定(命令)＋部分確定]

- getter `0x5660e0`:
```text
  5660e0:	8b 41 1c             	mov    eax,DWORD PTR [ecx+0x1c]
  5660e3:	c1 e8 0f             	shr    eax,0xf
  5660e6:	24 01                	and    al,0x1
  5660e8:	c3                   	ret
```
- 実行時 setter `0x566870`: `0x566890 or DWORD PTR [esi+0x1c],0x8000` / `0x5668b8 and DWORD PTR [esi+0x1c],0xffff7fff`。PTDT オブジェクト `[pkg+0x28]` の type0 値 `0x569e60` が第 2 引数ポインタと一致するときだけ bit15 を設定/クリア。パッケージ FormID が動的（>=0xFF000000）でない場合はさらに `pkg vtable+0x40`（= `0x46abf0` → `0x45b670` → `0x452c20` で record flag `0x10000000` を変更フォーム記録へ登録）を呼ぶ。
- setter 呼出しは 20 箇所すべて `push 0x1`（set、clear なし）。代表:
  - `0x648f1d-0x648f38`（`0x648ed0`）: PTDT type0 オブジェクトの `vtable+0x198(1)` を呼び、真なら `0x566870([process+8], [process+0x2c], 1)`。
  - `0x62cbb8`, `0x62d724`, `0x62e4b9`, `0x630e06`, `0x63102b`, `0x6370a1`, `0x637f21`, `0x638483`, `0x639c48`, `0x639c83`, `0x63afca`, `0x63b214`, `0x63c374`, `0x63c3a6`, `0x647abc`, `0x647afa`, `0x64dfd0` も同様に `push 0x1`。
- `vtable+0x198` の実装:
  - Actor vtable `0xa6e074` の `+0x198` = `0x5e33b0`: 第 1 引数 true のとき `[ecx+0xb0]`（DeathState、getter `0x5e0dc0`、setter `0x5e6680`）が `1` または `2` なら true（`5e33bd cmp eax,0x2 / je; 5e33c2 cmp eax,0x1 / jne`）。既存 `tmp/re/b27_slot_residuals.md:16,84` は 1=死亡中 / 2=死亡済、`0x5e33b0` を Actor::IsDead と整理。
  - TESObjectREFR vtable `0xa46c44` の `+0x198` = `0x4d7dd0`: `vtable+0x190` が真で `[this+0xc] != 7` のとき、`vtable+0x170` の FormID を `0x46ca20`（TESHealthForm キャスト）で取得した値の比較で true を返す（ヘルス値 <= 0 相当の判定）。base REFR の `+0x190` は `0x69d990`（`xor al,al; ret`）なので base REFR では false。
- その他の書き手: package vtable `0xa6743c` の `+0x54 = 0x566110` が引数 mask に `0x10000000` があれば `0x56612b or [esi+0x1c],0x8000`、`+0x60 = 0x566150` が `0x10000000` であれば `0x566166 and [esi+0x1c],~0x8000`。同じ関数で `0x08000000` は bit16 を set/clear。
- 消費:
  - `0x569080`（`0x569020` パッケージ選択）: bit15=1 かつ bit10（Once per day、getter `0x565df0`）=0 なら `je 0x5691e5` で除外。bit15=1 かつ bit10=1 なら bit10=1 単独時と同じく `0x4200c0(actor+0x44, pkg)` を確認し真なら除外。
  - `0x63a6b2`（`0x63a210`）: 現行パッケージの bit15 を読み `[esp+0x18]` に保持し、`0x63a6e9` 付近で `vtable+0x18`（`0x629b70`）の第 2 引数として渡す。`0x629b70` では `bl=arg2` が 1 のとき、恒例の時間間引ぎ（`[esi+0x90]` と `GameHour` 比較）を飛ばして `0x629c58 call 0x649340` を実行し、`[esi+0xc0]` がある場合も bit15=1 なら type != 0x15 で `vtable+0x178(0)` を実行する。
  - `0x4268de`（`0x4268b0`）: bit15=1 なら `jne 0x4269c6` で登録処理をスキップ（同関数は bit11=1 かつ type!=1、type==0x13/0x11 でもスキップ）。
- 含意: bit15 は PTDT ターゲットの IsDead(1)（Actor DeathState 1/2）で実行時に立ち、パッケージ選択での除外と更新ゲートの強制更新/抑止に使われる。ESM では 0x292A7 の 1 件のみ。[確定(命令)＋部分確定（DeathState 1/2 の名称は既存 b27 と 0x5e6680 系の挙動に基づく）]

---

### 2. PACK 0x000292A7（bits11/14/15 の唯一の実例）

- 実体（`/tmp/opencode/v946_probe_out.txt`、レコード種別 `PACK`、ヘッダ flags `0x00000000`、payload 68 B、サブレコード切出しエラーなし）[部分確定]:

```text
PACK 0x000292A7 flags=0x0 bodylen=68 ok=True
body_hex 4544494414005858584d6572796172616e4578706c6f72653300504b4454040082fc0600504c44540c00030000000000000000000000505344540800ffff000800000000
EDID 20  5858584d6572796172616e4578706c6f72653300  "XXXMeryaranExplore3\0"
PKDT  4  82 fc 06 00
PLDT 12  03 00 00 00 00 00 00 00 00 00 00 00
PSDT  8  ff ff 00 08 00 00 00 00
```

```text
PKDT flags (u16@0) = 0xFC82 = 0b1111110010000010
  立っているビット: 1, 7, 10, 11, 12, 13, 14, 15
  type (u8@2) = 6 (Travel)
  raw+3 = 0x00
PLDT: type=3 (Near editor location), FormID/value=0, radius=0
PSDT: month=0xFF, dow=0xFF, date=0, time=8, duration=0
PTDT なし / CTDA・CTDT なし
NPC_ / CREA からの PKID 参照: 0 件（Oblivion.esm 全走査）
```

- 生バイトからの直接抽出（`/tmp/opencode/v946_summary.txt`）:
```text
PKDT_292A7_raw=82fc0600
flags_u16=0xFC82 bits=[1, 7, 10, 11, 12, 13, 14, 15] type=6
bit11 mask=0x800 292A7=1
bit14 mask=0x4000 292A7=1
bit15 mask=0x8000 292A7=1
```
- このレコードは type=6（Travel）なので `0x5672a0` の分類は 0（`0x5672db mov [esi+0x18],0`）、行動列は `0xb152b0[0] = [0, 44]`（action 0 のみ）。action22/24 を含まないため状態 5 経路には入らない。[確定(命令)＋部分確定]
- 3 ビットが 1 件に集中する理由について exe/ESM から確定できるのは「EDID が `XXX...` の開発用テストパッケージで、PKDT 4B 旧形式に多数のフラグを同時設定している」ことまで。個別ビットの同時設定に特別な意味は見つからない（3 ビットはそれぞれ独立に exe で個別テストされる）。[部分確定]

---

### 3. 状態値 5 の再確認と PKDT ビットとの関係

#### 3.1 状態値 5 の書込み箇所（v944 と一致）[確定(命令)]

- `+0x11d` への書込み全走査（objdump 全体の `mov ... [reg+0x11d],`）は以下 13 箇所:
```text
0x64b536 fn 0x64b400  mov BYTE PTR [esi+0x11d],bl        ; ctor/reset (bl=0)
0x64b894 fn 0x64b650  mov BYTE PTR [edi+0x11d],al        ; clone copy
0x650279 fn 0x650030  mov BYTE PTR [esi+0x11d],al        ; state=0 direct (al=0)
0x654e7e fn 0x654d00  mov BYTE PTR [esi+0x11d],bl        ; setter (arg2)
0x6553b5 fn 0x654f10  mov BYTE PTR [esi+0x11d],bl        ; fallback 4/9 normalizer
0x656f20 fn 0x656c90  mov BYTE PTR [esi+0x11d],0x1       ; normalize 1..4 -> 1
0x656f29 fn 0x656c90  mov BYTE PTR [esi+0x11d],0x6       ; normalize 6..9 -> 6
0x656fc6 fn 0x656c90  mov BYTE PTR [esi+0x11d],bl        ; restore
0x657169 fn 0x656c90  mov BYTE PTR [esi+0x11d],0x0       ; temp clear
0x6571c3 fn 0x656c90  mov BYTE PTR [esi+0x11d],bl        ; restore
0x657246 fn 0x656c90  mov BYTE PTR [esi+0x11d],al        ; clear (al=0)
0x6572f8 fn 0x656c90  mov BYTE PTR [esi+0x11d],0x0       ; clear
(0x98f7a9/0x98f7b2 は別構造体の配列 [esi+eax+0x11d])
```
- 状態 5 を渡す即値 `push 0x5` は **3 箇所のみ**:
  - `0x655011`（`0x654f10` 内、action22 / GetUp from Chair/Bed）:
```text
  655009:	8b 80 70 03 00 00    	mov    eax,DWORD PTR [eax+0x370]   ; setter 0x654d00
  65500f:	51                   	push   ecx                           ; byte [esi+0x124]
  655010:	52                   	push   edx                           ; [esi+0x120]
  655011:	6a 05                	push   0x5
  655013:	57                   	push   edi
  655014:	8b ce                	mov    ecx,esi
  655016:	ff d0                	call   eax
```
  - `0x655e9f` / `0x655eb3`（`0x655bf0` 内、action24 / Dis-mount Horse、対象プロセスと自プロセスの両方）:
```text
  655e95:	8b 90 70 03 00 00    	mov    edx,DWORD PTR [eax+0x370]
  655e9b:	6a 7f                	push   0x7f
  655e9d:	6a 00                	push   0x0
  655e9f:	6a 05                	push   0x5
  655ea1:	56                   	push   esi
  655ea2:	8b cb                	mov    ecx,ebx
  655ea4:	ff d2                	call   edx
  655ea6:	8b 45 00             	mov    eax,DWORD PTR [ebp+0x0]
  655ea9:	8b 90 70 03 00 00    	mov    edx,DWORD PTR [eax+0x370]
  655eaf:	6a 7f                	push   0x7f
  655eb1:	6a 00                	push   0x0
  655eb3:	6a 05                	push   0x5
  655eb5:	57                   	push   edi
  655eb6:	8b cd                	mov    ecx,ebp
  655eb8:	ff d2                	call   edx
```
  - 参考: `0x6558d3 push 0x5`（`0x655590` / action23）は `0x470fc0` への引数であり状態 setter ではない。
- 状態値の定義域は 0..10 の 11 値（v944 §3.1 の setter 呼出し即値 0..10 全値を再確認）。`+0x11d` 書込みに 16 超の定数は無い。停止条件「状態値が 16 超」は **非該当**。[確定(命令)]
- 入り得る型は type 21（GetUp from Chair/Bed）→ 分類 0x15（21）、行動列 `[22, 44]`、および type 23（Dis-mount Horse）→ 分類 0x18（24）、行動列 `[24, 44]`。`FUN_5672a0` の switch 実測: `case 0x15 (type21) -> [pkg+0x18]=0x15`、`case 0x17 (type23) -> [pkg+0x18]=0x18`。type21/23 は ESM に 0 件。[確定(命令)＋部分確定]

#### 3.2 ESM 上で状態 5 に到達不能であることの確認 [部分確定＋確定(命令)]

- ESM PACK 7209 件の PKDT type は 0..11 のみ（type21=0、type23=0）。[部分確定]
- 行動列テーブル `0xb152b0` の 40 行（44 終端。`/tmp/opencode/v946_probe` の exe 読み出し）を全走査すると、action 22 を含む行は行 21 `[22,44]` のみ、action 24 を含む行は行 24 `[24,44]` のみ。[確定(命令)]
- `FUN_5672a0` の type→分類 switch（decompiled `FUN_005672a0` 実測）で分類 21 に写るのは type21 のみ、分類 24 に写るのは type23 のみ。ESM の type 0..11 が写る分類は 0,1,2,3,4,5,7,8,9,10,0x1d,0x1e,0x20,0x22,0x23 等で、21/24 は含まれない。[確定(命令)＋部分確定]
- したがって ESM の PACK だけからは action22/24 は呼ばれず、状態 5 の書込み 0x655011/0x655e9f/0x655eb3 にも到達しない。0x292A7 は type6（分類 0、行 [0,44]）で該当しない。[部分確定]

#### 3.3 状態値 5 と PKDT フラグビットの関係 [確定(命令)]

- 状態 5 を書く `0x654f10`（action22）と `0x655bf0`（action24）の関数範囲に、PKDT flags `[pkg+0x1c]` を読む命令（`+0x1c]` の非 esp 参照）および package flag getter（0x565da0/0x565db0/0x565dc0/0x565dd0/0x565de0/0x565df0/0x5660a0/0x5660b0/0x5660e0）の呼出しは 0 件。`0x655590`（action23）も同様に 0 件。
- `0x654f10` 内の `0x655132: mov eax,DWORD PTR [eax+0x1c]` は、状態 5/10 処理の後片付けで現行パッケージ（`vtable+0x184`）の bit20/21（Armor/Weapons unequipped, `shr ...0x14`/`0x15`）を読むもので、状態 5 の生成条件ではない。
- 状態 5 生成は PKDT フラグビットではなく、パッケージ型（21/23 → action22/24）、actor 状態、`[this+0x136]` の家具/アニメ index と `0x4ae5d0(<=10?)`、`[this+0x120]`（対象）の有無、`0x521450` の戻り値等のみで決まる。[確定(命令)]
- 0x292A7 の bit11/14/15/10 等のビットも状態 5 生成には関与しない（type6 のため action22/24 に到達しない）。[確定(命令)＋部分確定]

---

### 4. CTDA 関数 index 0x35 = `GetScriptVariable`

#### 4.1 condition function table（0xb0c8c0）の構造と index 0x35 の引解決 [確定(命令)]

- テーブルは 1 エントリ 0x28 B（40 B）、有効 index 0..0x170（0x171 は番兵 `"ADD NEW FUNCTIONS BEFORE THIS ONE!!!"`）。ベース `0xb0c8c0`。
  - `+0x00` name 文字列ポインタ
  - `+0x12` u16 パラメータ数
  - `+0x14` パラメータ記述子配列ポインタ（各 0xc B: `+0` name, `+4` type, `+8` optional フラグ）
  - `+0x20` 評価関数ポインタ（FUN_56ac50 が使用）
  - `+0x1c` パラメータ初期化/検証関数（`0x4fde30` 等）
- index 0x35 のエントリ VA = `0xb0c8c0 + 0x35*0x28 = 0xb0d108`（`0x35*0x28=0x848`）、評価関数ポインタ位置 = `0xb0c8e0 + 0x848 = 0xb0d128`。

```text
$ python3 /tmp/opencode/v946_ctda_table.py
0x35 entry_va 0xb0d108 name 'GetScriptVariable' pc 2 fn 0x4f6710 params [('ObjectReferenceID', 4, 0), ('Variable Name', 22, 0)]
  raw 18f9a400ecf7a20035100000ecf7a2000000020008aab0000000000030de4f0010674f0000000000
  name ptr 0xa4f918 -> "GetScriptVariable"; param desc ptr 0xb0aa08:
    param0 name 0xa51b2c "ObjectReferenceID" type=0x4  optional=0
    param1 name 0xa51aa0 "Variable Name"     type=0x16 optional=0
  eval fn ptr 0x4f6710
```

- 表引き命令（`FUN_56ac50`、条件 evaluator）:
```text
  56ac9a:	0f b7 46 08          	movzx  eax,WORD PTR [esi+0x8]          ; CTDA func index (u16)
  56ac9e:	8d 04 80             	lea    eax,[eax+eax*4]               ; 5*idx
  56aca1:	03 c0                	add    eax,eax                       ; 10*idx
  56aca3:	03 c0                	add    eax,eax                       ; 20*idx
  56aca5:	8b 8c 00 e0 c8 b0 00 	mov    ecx,DWORD PTR [eax+eax*1+0xb0c8e0] ; entry[idx]+0x20
  56acac:	03 c0                	add    eax,eax                       ; 40*idx
  56acae:	85 c9                	test   ecx,ecx
  56acb0:	0f 84 93 00 00 00    	je     0x56ad49
  56acb6:	80 b8 d0 c8 b0 00 00 	cmp    BYTE PTR [eax+0xb0c8d0],0x0  ; entry[idx]+0x10
  ...
  56acc7:	8b 46 10             	mov    eax,DWORD PTR [esi+0x10]      ; CTDA param2
  56accf:	50                   	push   eax
  56acd0:	53                   	push   ebx                         ; param1 resolved
  56acd1:	55                   	push   ebp
  56acd2:	ff d1                	call   ecx                           ; → 0x4f6710 for idx 0x35
```
  実測: index=0x35 の `0x56aca5` が読む `[0xb0c8e0+0x35*0x28] = [0xb0d128]` = `0x4f6710`。`0x56ac9a` の直前に index は `[esi+8]`（条件オブジェクト +8 u16）から取得される。
- `FUN_56a9c0` には `param_2 - 0x1000 < 0x171` なら `param_2 -= 0x1000` する正規化があり、`0x1035` は `0x35` に正規化される。ESM PACK の CTDA に `0x1035` は 0 件（すべて `0x35`）。
- 引数:
  - param0 は type 4（form 系）。`FUN_56b1d0` が「type==4 or 6」を form 系と判定し、`FUN_56b2e0` がロード時に FormID を `0x46bb20`/`0x46b250` で TESForm ポインタへ解決して条件オブジェクト +0xc に格納する（param desc name "ObjectReferenceID"、例: 0xAA5B → ACHR `MaiqREF`）。
  - param1 は type 0x16（22）。`FUN_56b2e0` の type==0x16 特別分岐が「script 上の variableID」として `FUN_56b220`/`FUN_4fa840` で検証し、失敗時 `"Unable to find variableID %d on script '%s' in TESConditionItem Parameter Init for %s."` を出す。値は文字列ではなく 4B の variableID（実データでは 1..32）。
- 実装 `0x4f6710`（GetScriptVariable）:
```text
  4f6710:	d9 ee                	fldz
  4f6712:	53                   	push   ebx
  4f6713:	8b 5c 24 14          	mov    ebx,DWORD PTR [esp+0x14]   ; arg3 = double* result
  4f6717:	dd 1b                	fstp   QWORD PTR [ebx]           ; result = 0.0
  4f6719:	56                   	push   esi
  4f671a:	8b 74 24 10          	mov    esi,DWORD PTR [esp+0x10]   ; arg1 = param0 TESObjectREFR*
  ...
  4f6722:	0f b6 46 04          	movzx  eax,BYTE PTR [esi+0x4]    ; form type 分岐
  4f6726:	83 f8 31             	cmp    eax,0x31
  4f6729:	7c 6d                	jl     0x4f6798
  4f672b:	83 f8 33             	cmp    eax,0x33
  4f672e:	57                   	push   edi
  4f672f:	7e 0a                	jle    0x4f673b
  4f6731:	83 f8 3b             	cmp    eax,0x3b
  4f6734:	75 61                	jne    0x4f6797
  4f6736:	8b 46 58             	mov    eax,DWORD PTR [esi+0x58]
  4f6739:	eb 43                	jmp    0x4f677e
  ...
  4f6787:	8b 4c 24 18          	mov    ecx,DWORD PTR [esp+0x18]   ; arg2 = param1 variableID
  4f678b:	6a 00                	push   0x0
  4f678d:	51                   	push   ecx
  4f678e:	8b c8                	mov    ecx,eax                       ; script/variable container
  4f6790:	e8 7b 39 00 00       	call   0x4fa110
  4f6795:	dd 1b                	fstp   QWORD PTR [ebx]
```
  - `0x4fa110(ecx=scriptObj, arg1=variableID, arg2=0)` は `[scriptObj+0xc]` のリストを走査し、`*(int *)*piVar2 == variableID` の要素の `double [entry+8]` を返す。見つからない場合は `"Variable ID %08X not found. Try to recompile script '%s'."` を出して 0.0。`0x4fa171: fld QWORD PTR [esi+0x8]`。
  - したがって `func 0x35` は **`GetScriptVariable(objectReference, variableID)`**: param0 のオブジェクトに付いたスクリプトの、param1 の variableID を持つ変数の数値を返す。[確定(命令)]

#### 4.2 比較式と比較演算子 [確定(命令)]

- 条件オブジェクト（24 B）のフィールドは evaluator の読みから:
  - `+0` u8 flags: bit0=OR 結合（`0x56a578 test byte [esi],0x1`）、bit1=run on target（`0x56ac6c-0x56ac7d` で actor/target を入替）、bit2=値が TESGlobal ポインタ（`0x56acdb-0x56acec` で `[global+0x24]` の float を使用）、bits5-7=比較演算子（`0x56ad03 shr eax,0x5`）。
  - `+4` f32 comparison value（または bit2 時は TESGlobal）
  - `+8` u16 function index、`+0xa` padding
  - `+0xc` u32 param0（type4/6 は解決済みポインタ、ESM raw は FormID）
  - `+0x10` u32 param1（raw 整数/変数 ID 等）
  - `+0x14` byte は `FUN_56a970` が CTDT 判定フラグを書き込む領域（ESM raw は 0）。
- 比較は `FUN_56ac50` の末尾 `FUN_56a3b0(operator=(flags>>5)&7, result=(float)local_8, comparison_value)`。`FUN_56a3b0` の switch 実測（decompiled/objdump `0x56a3c0..0x56a435`）:
```text
op 0: result == value
op 1: result != value
op 2: result >  value
op 3: result >= value
op 4: result <  value
op 5: result <= value
op 6/7: 0x56a435 で al=1（常に真）
```
- よって index 0x35 の条件式は:
  `compare_op( GetScriptVariable(param0参照, param1 variableID), CTDA.value )`
  （flags bit2 なら CTDA.value の代わりに TESGlobal+0x24 の float）。

#### 4.3 ESM の PACK CTDA における index 0x35 の出現 [部分確定]

- PACK 内 CTDA/CTDT は合計 6190（CTDA 6172、CTDT 18）。CTDA に限った index 0x35 の出現は **363 件 / 320 PACK**（全 PACK の 4.44%、CTDA の 5.88%）。CTDT の index 0x35 は 0 件。`0x1035` は 0 件。index は 47 種存在し最大は 0x16d。[部分確定]
- index 0x35 の内訳（363 件）[部分確定]:
```text
flags byte 分布: 0x00:256, 0x01:41, 0x02:1, 0x20:15, 0x40:12, 0x41:3, 0x60:23, 0x64:1, 0x80:8, 0x81:1, 0xa0:2
比較演算子 (flags>>5)&7: 0(==):298, 1(!=):15, 2(>):15, 3(>=):24, 4(<):9, 5(<=):2
値 (+4 f32): 0.0:78, 1.0:181, 2.0:32, 3.0:15, 4.0:11, ..., 500.0:10 等（flags bit2=1 の 1 件は +4 が非 float のため 7.9874e-44 と表示）
param0 解決先種別: ACHR 218, REFR 89, ACRE 28, UNRESOLVED 28（distinct FormID 143）
param1 variableID 分布: 1:172, 2:51, 3:51, 4:33, 5:13, 6:7, 7:2, 8:4, 9:3, 11:1, 13:2, 16:1, 17:4, 18:1, 20:2, 24:10, 30:4, 31:1, 32:1
```
- 実例（M'aiq の Travel 2 件、v932 の観測と一致）[部分確定＋確定(命令)]:
```text
PACK 0x0000AA5C EDID=MaiqTravel1
  CTDA raw: 0000000000000000350000005baa00000100000000000000
    flags=0x00 (op==, ORなし, target通常), value=0.0, index=0x35(53),
    param0=0x0000AA5B (ACHR MaiqREF), param1=1
  → GetScriptVariable(MaiqREF, variableID 1) == 0.0
PACK 0x0000AA5D EDID=MaiqTravel2
  CTDA raw: 000000000000803f350000005baa00000100000000000000
    flags=0x00, value=1.0, index=0x35, param0=0x0000AA5B, param1=1
  → GetScriptVariable(MaiqREF, variableID 1) == 1.0
```
  他の例: `PACK 0x0008DA05` flags=0x60（op3 >=）、value=1.0、param0=0x00013989、param1=4。`PACK 0x00081736` flags=0x00、value=3.0、param0=0x000131C5（ACHR SESylRef）、param1=2。

---

## 陰性対照

### 1. PKDT 既知ビット（bit2 / bit9 / bit10 / bit15 / bit24）の実データ＋命令の対照 [確定(命令)＋部分確定]

```text
ビット   マスク       ESM件数  生バイト/ビット抽出   exe 参照命令（原文）
bit2    0x00000004   1079    bit2=1 の生PKDT実在   5690b4: 8b 4f 1c   mov ecx,[edi+0x1c]
                                                      5690b7: c1 e9 02   shr ecx,0x2
                                                      5690ba: f6 c1 01   test cl,1
bit9    0x00000200    201    bit9=1 の生PKDT実在   6495cb: 8b 45 1c   mov eax,[ebp+0x1c]
                                                      6495ce: c1 e8 09   shr eax,0x9
                                                      6495d1: f6 c0 01   test al,1
bit10   0x00000400    676    bit10=1 の生PKDT実在  565df0: 8b 41 1c   mov eax,[ecx+0x1c]
                                                      565df3: c1 e8 0a   shr eax,0xa
                                                      565df6: 24 01      and al,0x1
bit15   0x00008000      1    292A7 生バイトで1      5660e0: 8b 41 1c   mov eax,[ecx+0x1c]
                                                      5660e3: c1 e8 0f   shr eax,0xf
                                                      5660e6: 24 01      and al,0x1
                                                      569080: call 0x5660e0（選択判定）
bit24   0x01000000      7    7件の生PKDTで bit24=1  62a06e: f6 40 1f 01 test BYTE PTR [eax+0x1f],0x1
```
- bit2/bit9/bit10/bit24 の件数（1079/201/676/7）は v932 §1.2 の既知件数と一致し、生バイトからの抽出が空振りでないことを示す。bit2/9/10 は UESP 名 `Must complete` / `Continue if PC near` / `Once per day` と exe 命令・実データが一致。[部分確定＋確定(命令)]
- bit15 は ESM 1 件（0x292A7）で、getter 0x5660e0 が `(flags>>15)&1` を返し、`0x569020` の `0x569080` で実際に参照される。bit2/bit9/bit10 は ESM に多数実在し、同じビット抽出コードで正しく数えられている（bit25..31 が全て 0 であることも同時に確認）。[部分確定＋確定(命令)]

### 2. 0x292A7 生バイトからの bit11 / bit14 / bit15 直接抽出 [部分確定]

```text
PKDT raw = 82 fc 06 00
flags u16 little-endian = 0xFC82
  0xFC82 & 0x0800 (bit11) = 0x0800 -> bit11=1
  0xFC82 & 0x4000 (bit14) = 0x4000 -> bit14=1
  0xFC82 & 0x8000 (bit15) = 0x8000 -> bit15=1
  ビット位置: [1, 7, 10, 11, 12, 13, 14, 15]（type byte@2=6）
```
- 同じ 7209 件走査で bit11/14/15 の出現はこの 1 件のみ、bit24 は 7 件（上記一覧）、bit0/1/2/9/10 等は多数。抽出スクリプトは全件を走査し `bitcounts[11]=1, [14]=1, [15]=1` を出している。[部分確定]

### 3. CTDA 表引きの対照（別 index・未出現 index・境界）[確定(命令)]

```text
index  entry_va   name                         fn
0x06   0xb0c9b0   GetPos                       0x4f4410   ← PACK CTDA に未出現（index集計に0x06なし）
0x34   0xb0d0e0   SayTo                        0x0        ← 0x35 の直前（別関数）
0x35   0xb0d108   GetScriptVariable            0x4f6710   ← 対象
0x36   0xb0d130   StartQuest                   0x0        ← 0x35 の直後（別関数）
0x3a   0xb0d1d0   GetStage                     0x4f4b70   ← 出現 1887 件（別関数の実例）
0x170  0xb10240   ClearOwnership               0x0        ← 有効最終 index
0x171  0xb10268   ADD NEW FUNCTIONS BEFORE THIS ONE!!! 0x0  ← 番兵
```
- `0xb0c8c0 + 0x06*0x28 = 0xb0c9b0`、`0xb0c8c0 + 0x35*0x28 = 0xb0d108`、`0xb0c8c0 + 0x3a*0x28 = 0xb0d1d0`。evaluator は `index*0x28` を `lea/add` で計算し `+0xb0c8e0` から関数ポインタを読む（`[0xb0d128]=0x4f6710`）。0x35 の前後 0x34/0x36 が別名・別関数、0x06 が未出現でも表引きは 0x06 のエントリを指し、0x3a は別の実在関数 `GetStage` を指すので、index のずれや表基底のずれではない。[確定(命令)]
- index の範囲チェックは `FUN_56b1d0` / `FUN_56b2e0` に `cmp ...,0x171 / ja` があり、`0x171` は番兵（param count 0、fn 0）。有効 index は 0..0x170。CTDA ロード時の `FUN_56a9c0` は `0x1035` を `0x35` に正規化するが、ESM PACK の CTDA index は全て 0..0x16d で `0x1035` は 0 件。[確定(命令)＋部分確定]

### 4. CTDA index 0x35 の実データ対照 [部分確定]

- 363 件の param0 はすべて form 系参照（ACHR/REFR/ACRE、28 件は mod index 0 外などで未解決）で、param1 は 1..32 の小さい variableID。M'aiq の 2 件は `0xAA5C` が `==0.0`、`0xAA5D` が `==1.0` で、同じ `MaiqREF`（0xAA5B）の variableID 1 の値で Travel パッケージを順に切り替える形になっており、`GetScriptVariable(objectRef, variableID)` の解釈と整合する。[部分確定＋確定(命令)]

---

## 判定

```text
条件1 PKDT 残ビット（bit24 / bit11 / bit14 / bit15）の exe 読み手確定、0x292A7 全サブレコード提示
      → PASS。bit24=0x62a010 内 0x62a06e の byte [pkg+0x1f]&1（idle 処理抑止）、
        bit11=getter 0x5660a0 / setter 0x566830（動的 FormID 限定）/ 0x568d38、一時パッケージ破棄、
        bit14=getter 0x5660b0 / setter 0x5660c0（AddScriptPackage 0x5123a0 のみ）、保持・自動切替抑止、
        bit15=getter 0x5660e0 / setter 0x566870（PTDT target IsDead(1)）、選択除外・更新強制。
        0x292A7: EDID=XXXMeryaranExplore3, PKDT len4 82fc0600 = flags0xFC82 bits1,7,10,11,12,13,14,15, type6,
        PLDT type3 radius0, PSDT ff ff 00 08 00 00 00 00、PTDT/CTDA なし。（§1-2）
条件2 状態値 5 の再確認、PKDT フラグとの関係、ESM 到達不能
      → PASS。書込み 0x655011 / 0x655e9f / 0x655eb3 の 3 箇所、type21/23 のみ、action22/24 は行21/24のみ、
        ESM type 0..11（type21/23=0）からは到達不能。状態 5 生成経路に PKDT フラグ読取なし。（§3）
条件3 CTDA index 0x35 の名前・引数・比較式、ESM 出現
      → PASS。GetScriptVariable、param0 ObjectReferenceID(type4/ref)、param1 Variable Name(variableID,type0x16)、
        fn 0x4f6710 → 0x4fa110。PACK CTDA 363 件 / 320 PACK、0x1035=0、CTDT=0。Maiq 実例 2 件。（§4）
条件4 PKDT フラグ全ビット表 0..31（意味・exe VA・ESM 件数）
      → PASS（§5 の表。bit0..24 は既存 v932 参照＋本調査で残ビット更新、bit25..31 は ESM 0 件・exe 読手未検出）
陰性対照
      → PASS。bit2(1079)/bit9(201)/bit10(676)/bit15(1)/bit24(7) の件数と命令一致、
        0x292A7 生バイトから bit11/14/15=1 を直接抽出、CTDA 表の 0x06(未出現)/0x34/0x35/0x36/0x3a/0x170/0x171 対照。
停止条件
      → 非該当。状態値は 0..10 の 11 値のみ（16 超なし）。index 0x35 は表引き可能（GetScriptVariable）。
```

---

### 5. PKDT フラグ全ビット最終表（0..31）[部分確定（ESM 件数）＋確定(命令)（exe 参照）]

ESM 件数は `/tmp/opencode/v946_probe.py` の全 7209 件走査（v932 と一致）。UESP 名は `Oblivion Mod:Mod File Format/PACK`（v932 の記載）に基づく。bit11/14/15/16 は UESP 名なし、bit24 は UESP 名あり。bit25..31 は ESM 0 件かつ今回の検索（全 objdump の `[reg+0x1c..0x1f]` テスト、0xb/0xe/0xf/0x18 シフト、各マスク即値、getter/setter 呼出し）で読手なし。

```text
bit mask        ESM件数  UESP/役割                         exe 参照（VA・命令/関数）
0   0x00000001   386   Offers services                    test byte [pkg+0x1c],1（0x5f1c66 付近・0x64958f 等と併用）
1   0x00000002  1567   Must reach location                0x649544 shr eax,1/test al,1（0x649340 内）; 0x64952b は bit1=0 で即選択
2   0x00000004  1079   Must complete                      0x5690b4 mov ecx,[edi+0x1c]; shr ecx,2; test cl,1
3   0x00000008    93   Lock doors at package start        getter 0x4bf150; event 0x645a30 @0x5e6e50/0x649691
4   0x00000010    92   Lock doors at package end          getter 0x565db0（mov al,[ecx+0x1c]; shr al,4; and al,1）; 0x601c75/0x649396/0x6493ff/0x64a7a7
5   0x00000020   141   Lock doors at location             getter 0x565dd0; 0x5e6ee6/0x636dcd/0x63c09c/0x649a8d/0x649bc0/0x652fb0/0x65924b
6   0x00000040    56   Unlock doors at package start      getter 0x565da0; 0x5e6e63/0x6496a5（event 0x645af0）
7   0x00000080    55   Unlock doors at package end        getter 0x565dc0; 0x601c23/0x6493a2/0x649636/0x64a7ba
8   0x00000100   165   Unlock doors at location           getter 0x565de0; 0x5e6f4a/0x636e26/0x63c0f5/0x649ae7/0x649c1a/0x653009/0x6592a5
9   0x00000200   201   Continue if PC near                0x6495cb mov eax,[ebp+0x1c]; shr eax,9; test al,1; 0x5f1c7f も同型
10  0x00000400   676   Once per day                       getter 0x565df0（mov eax,[ecx+0x1c]; shr eax,0xa; and al,1）; 0x56908b/0x569094
11  0x00000800     1   UESP名なし：実行時生成一時パッケージ用  getter 0x5660a0（>>0xb&1）; setter 0x566830（0x56684d/0x566858、FormID>=0xFF000000限定）; inline 0x568d38
                        （FormID>=0xFF000000限定で設定可、終了時に破棄）
12  0x00001000  1702   Skip fallout behavior              0x5ed7b9 mov eax,[[actor+0x58]+8]; mov eax,[eax+0x1c]; shr eax,0xc/test
13  0x00002000   570   Always run                        0x629e54 shr eax,0xd/test（event 0x201）; 0x5f9568; clone 0x643f72
14  0x00004000     1   UESP名なし：AddScriptPackage 固定パッケージ  getter 0x5660b0（>>0xe&1）; setter 0x5660c0（0x5660c7/0x5660d1、0x51249a のみ）
                        （保持・自動再選択を抑止）                                消費 0x601d35/0x64a3c6/0x649586
15  0x00008000     1   UESP名なし：PTDT ターゲット死亡マーカー getter 0x5660e0（>>0xf&1）; setter 0x566870（0x566890/0x5668b8、IsDead(1)）
                        （IsDead 時セット、選択除外・更新強制）                    vtable+0x54=0x566110/ +0x60=0x566150; 消費 0x569080/0x63a6b2/0x4268de
16  0x00010000     0   UESP名なし：実行時ビット/record flag 0x08000000 対応
                                                                            vtable+0x54=0x566110（or 0x10000）/ +0x60=0x566150（clear）/ setter 0x5668e0; テスト test byte [..+0x1e],1
17  0x00020000    37   Always sneak                       clone 0x643f8d-0x643f98（bit17 コピー）
18  0x00040000   158   Allow swimming                     0x5e3488 ... [[actor+0x58]+8]→+0x1c; shr eax,0x12/test
19  0x00080000    79   Allow falls                        0x5e34de [[actor+0x58]+8]+0x1c; shr eax,0x13/test
20  0x00100000   349   Armor unequipped                   0x629c14 shr eax,0x14/test; 0x629db4; setter 0x60e4d7/0x60ee1a/0x60f9d0
21  0x00200000   860   Weapons unequipped                 0x629c1d shr ecx,0x15/test; 0x629dc3; setter 0x60e4b7/0x60ee34/0x60f9ea
22  0x00400000   388   Defensive combat                   0x60f654 shr eax,0x16/test; setter 0x5f9f2f or [pkg+0x1c],0x400006
23  0x00800000    65   Use horse                          0x601f9a shr ecx,0x17/test（[[actor+0x58]+8]+0x1c）; setter 0x60e497/0x60f9b5
24  0x01000000     7   No idle anims（UESP名を exe で確認）  0x62a010（HighProcess vtable 0xa71814 +0x48）内 0x62a06e:
                                                                            test BYTE PTR [eax+0x1f],0x1（現在 pkg）
25  0x02000000     0   未確認（ESM 0 件、exe 読手なし）     検索範囲: 全 objdump の +0x1c..+0x1f テスト/シフト/マスク即値、getter 群
26  0x04000000     0   未確認（同上）
27  0x08000000     0   未確認（同上）
28  0x10000000     0   未確認（同上）
29  0x20000000     0   未確認（同上）
30  0x40000000     0   未確認（同上）
31  0x80000000     0   未確認（同上）
```

### UESP と実データ/命令の差分・v932 からの訂正

1. **bit24**: v932 は「UESP 名のみ、exe xref 未検出」としたが、HighProcess vtable `+0x48`（`0xa7185c -> 0x62a010`）内の `0x62a06e: test BYTE PTR [eax+0x1f],0x1` で現在パッケージの bit24 を直接テストしていた。呼出し先 `0x521450`→`0x46d3f0`/`0x521370` に文字列 `"IdleAnims"` があり、UESP 名 `No idle anims` と整合する。[確定(命令)＋部分確定]
2. **bit11 / bit14 / bit15**: UESP に対応名なし。exe の読み手からそれぞれ「実行時動的パッケージ限定の一時破棄マーカー（bit11）」「AddScriptPackage で固定されたパッケージの保持・自動切替抑止マーカー（bit14）」「PTDT ターゲットの IsDead(1) で立つ死亡ターゲットマーカー（bit15）」と確定。いずれも UESP 名ではなくコード実測を正とする。[確定(命令)＋部分確定]
3. **bit16**: ESM 0 件。v932 の通り実行時 set/clear のみあるが、vtable `+0x54/+0x60` は record flag `0x10000000` と `0x08000000` をそれぞれ bit15/bit16 に対応させる実装（`or/and [pkg+0x1c],0x8000/0x10000`）。[確定(命令)]
4. **CTDA index 0x35**: v932 §未確認の「M'aiq CTDA func index 0x35 の意味未同定」は、condition function table `0xb0c8c0` の index 0x35 エントリ `GetScriptVariable`（fn `0x4f6710`、param0 ObjectReferenceID、param1 Variable Name=variableID）と確定。UESP 条件関数一覧の名前と一致。[確定(命令)]
5. ESM の type21/23 が 0 件である点、PKDT type 0..11 分布、bit 別件数は v932/v944 と一致（差分なし）。[部分確定]

---

## 未確認

- bit24 の HighProcess `+0x48` メソッド自体の公式名（idle アニメーション再生のどのサブ種別か、0x477db0/0x474c50 が作る 0x2c B オブジェクトの厳密な型名）は未確定。ただし `0x521370` の `"IdleAnims"` 文字列検索と `0x477db0` のオブジェクト生成まで実測。 [部分確定]
- bit11/14/15 のゲーム内正式名称はバイナリに文字列として存在せず、本報告の役割名は命令読解からの機能名。特に bit15 の Actor DeathState `1/2` の公式名（死亡中/死亡済）は既存 `tmp/re/b27_slot_residuals.md` の整理に依拠し、本レーンでは 0x5e33b0 のフィールド比較と 0x5e6680 setter の構造まで再確認した。 [部分確定]
- bit25..31 は ESM 0 件で、全 objdump の直接パターン検索（`[reg+0x1c..0x1f]` テスト、シフト 0xb/0xe/0xf/0x18、マスク即値、getter 呼出し）で読手を発見できなかった。間接テーブル・別構造体経由の可能性は未確認。 [部分確定]
- CTDA param1（variableID）と param0（参照オブジェクト）の組み合わせのうち、28 件の param0 未解決先（mod index 外/存在しない FormID）は解決先未確定。また flags bit2=1（TESGlobal 値使用）の 1 件の Global FormID の実体は未確認。 [部分確定]
- `0x566110/0x566150`（vtable +0x54/+0x60）を呼ぶ上位経路（record flag 0x10000000/0x08000000 の変更元）は、0x46b600/0x46abf0 の save/load 連携までで、フラグを発行する個別ゲームイベントは未追跡。 [部分確定]
- 状態 5 の高レベル名・状態 1..10 の全部の名称は v944 のまま未確定（本レーンは生成条件・型・フラグ非依存を再確認）。 [部分確定]

---

## 次

- 実装側への反映候補（Lane #296 の範囲外、参考）:
  - PKDT flags の解析・デバッグ表示では bit11/14/15/24 の機能名（一時パッケージ / AddScriptPackage 固定 / 死亡ターゲット / No idle anims）を区別し、特に bit24 は `[pkg+0x1f]` の byte テストとして扱う。
  - CTDA index 0x35 は `GetScriptVariable(objectRef, variableID)` として `param0` の FormID 解決と `param1` の整数 variableID を保持する（文字列ではない）。比較演算子は `(flags>>5)&7` の 0..5 と、bit0=OR / bit1=run-on-target / bit2=global を実装する。
- 追加 RE 候補:
  1. bit24 の `0x62a010` から `0x477db0`/`0x474c50` が生成する 0x2c B オブジェクトのクラス名を RTTI/vtable から同定。
  2. bit11 の `0x566830` 呼出し 6 箇所の各コンテキスト（一時パッケージ生成・破棄のライフサイクル）を関数単位で命名。
  3. bit14 消費の `0x649340` `[esp+0x20]` フラグの上流（どの呼出し元がどの条件で 1 にするか）の整理。

---

## 停止条件

- **「状態値が 16 超の場合は全数表にして止まる」: 非該当。** 状態値は 0..10 の 11 値のみ（v944 §3.1 の setter/直接書込み全数、本調査の `+0x11d` 書込み 13 箇所の走査でも 16 超の定数なし）。
- **「index 0x35 の関数が表引き不能なら探索範囲を書いて止まる」: 非該当。** condition function table `0xb0c8c0` の index 0x35 を直接読み、`GetScriptVariable`（fn `0x4f6710`、2 引数）を確定した。

---
