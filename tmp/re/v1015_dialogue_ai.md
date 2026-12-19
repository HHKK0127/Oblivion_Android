id: v1015
title: v1015 — DIAL/INFO の構造と条件評価経路・会話の開始/選択/遷移・PACK 型別実行経路と状態機械
claim: DIAL は形 0x39（EDID/FULL/DATA 1B/QSTI 4B）、INFO は形 0x3A（DATA 3B/QSTI/TRDT 16B/NAM1/NAM2/TCLT/TCLF/CTDA 24B/NAME/CTDT/SCHD/埋め込み SCHR・SCDA 等）で、INFO の CTDA は INFO+0x18 の条件リストから 0x530830→0x56A510→0x56AC50 が呼ばれ、スクリプト関数表 0xB0C8C0（=0xB0AF48+0x1978、id 0x1000+index）の entry+0x20 条件関数ポインタを直接 call する（0x5169C2 の SCDA 命令ディスパッチは通らない）。会話開始は Activate 経路（0x524660→0x57AB00→0x59ED30 で DialogMenu 0x3F1 生成）、AI DialoguePackage 経路（0x60EEE0→0x6B7420→0x52F830。既定トピックは HELLO 0xD2、代替 GOODBYE 0xD4）、自動挨拶経路（fAIMinGreetingDistance=0xB36AD8 距離判定）、スクリプト StartConversation（0x1056 impl 0x50AE10→0x5F1590）の 4 系統。選択候補は 0x52F010 が DIAL+0x28 の QUEST 別 INFO 配列を走査し、0x530830 通過後は INFO+0x25 bit1 の保留リストから rand()%count+1 で抽選、bit5 で打ち切り。表示は DialogMenu 0x59E680/0x59F010/0x59EAA0、遷移は 0x52F830 の応答チェーン（INFO+0x30+8 の TCLT リストから rand 抽選、INFO+0x24 で話者入替）と INFO+0x25 bit3 の結果スクリプト実行 0x531470→0x4FBE00。PACK は PKDT type 0..11 の全 12 型を分類 +0x18 と action 行 0xB152B0 へ確定し、HighProcess 状態 +0x11D は 0..10 の 11 値で各状態の読み取りフィールドと遷移を命令で整理、状態 5 は型 21/23 の内部パッケージ経由のみ。
status: confirmed
kind: 部分確定
targets: 0x52FB40, 0x5301E0, 0x530AE0, 0x530FB0, 0x530C40, 0x52E0D0, 0x52F010, 0x52F790, 0x52F830, 0x530830, 0x56A510, 0x56AC50, 0x56A3B0, 0xB0C8C0, 0x59ED30, 0x524660, 0x57AB00, 0x60EEE0, 0x6B7420, 0x59E680, 0x59F010, 0x59EAA0, 0x52ED50, 0x531470, 0x4FBE00, 0x5672A0, 0x5661E0, 0x566530, 0xB152B0, 0x63B978, 0x650030, 0x654D00, 0x654F10, 0x655590, 0x655BF0, 0x656C90
evidence: 確定(命令), 確定(データ), 部分確定, 推定, 未確定
created: 2026-12-19
split: none

# v1015 — DIAL/INFO の構造と条件評価経路・会話の開始/選択/遷移・PACK 型別実行経路（read-only 解析）

対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
入力: `/mnt/d/re/Oblivion.esm`、`docs/Oblivion_decompiled.c`、既存 `tmp/re/v1013_script_vm.md` / `tmp/re/v1013_script_opcodes.tsv` / `tmp/re/v932_pack_struct.md` / `tmp/re/v944_pack_states.md`（v984〜v987）/ `docs/SCRIPT_OPCODE_TABLE.md`。
probe（repo 外）: `/tmp/opencode/v1015_dec.py`（decompiled 関数切出し + PE 読取 + capstone 逆アセンブル）、`/tmp/opencode/v1015_esm_dial.py`（DIAL/INFO 全数走査）、`/tmp/opencode/v1015_scan.py`（E8 呼出元・パターン走査）。`app/`・`rust/` は編集せず、commit していない。

判定語彙は v1013 を踏襲: `[確定(命令)]` = 実命令確認、`[確定(データ)]` = ESM/PE 実データ確認、`[部分確定]` = 主要経路は確認だが一部未確認、`[推定]` = 状況証拠、`[未確定]` = 未確認。

## 1. DIAL / INFO のレコード構造（ESM 実測 + 実行時構造）

### 1.1 ESM 実測（`/tmp/opencode/v1015_esm_dial.py`）[確定(データ)]

DIAL 3,817 件・INFO 19,278 件を全走査。全件 subrecord walk 成功（fail 0）、非圧縮フラグ 0x40000 は DIAL/INFO とも 0 件。

```text
DIAL 3817 records
  tag   occ   recs  sizes
  DATA  3817  3817  1B x 3817
  EDID  3814  3814  2..37B 可変（NUL 終端文字列）
  FULL  3813  3813  2..59B 可変（NUL 終端文字列）
  QSTI  4372  2987  4B x 4372（1 レコードに複数 QSTI あり）

INFO 19278 records
  tag   occ    recs   sizes
  DATA  19278  19278  3B:19276, 2B:2
  QSTI  19278  19278  4B x 19278
  TRDT  23877  19260  16B x 23877
  NAM1  23877  19260  2..156B 可変（応答テキスト、NUL 終端）
  NAM2  23877  19260  1..150B 可変（NUL 終端。0x530FB0/0x530C40 のどちらも読まない）
  TCLF   4141   3792  4B x 4141
  TCLT   9698   5611  4B x 9698
  CTDA  48531  18920  24B x 48531
  CTDT     72     45  20B x 72
  NAME   1342   1044  4B x 1342
  SCHD     47     47  24B:2, 28B:45
  SCHR  19231  19231  20B x 19231
  SCDA   5552   5552  4..678B 可変（埋め込みスクリプト bytecode）
  SCTX   5718   5718  1..678B 可変（ソーステキスト）
  SCRO   8405   5531  4B x 8405
```

- INFO に `EDID` は 0 件（v1013 §5 と一致）。`NAM1`/`NAM2`/`TRDT` は同じ 19,260 レコードに同じ回数だけ出現する（1 INFO に複数応答がある）。
- DIAL `DATA` 値分布は `{0:3184, 1:555, 2:16, 3:39, 4:4, 5:14, 6:5}`。EDID 実例との対応 [確定(データ)]: 値 1 に `HELLO`/`GOODBYE`/`ANY`/`IdleChatter`、値 2 に `Attack`/`Hit`/`Flee`/`Steal`/`Trespass`/`Yield` 等、値 3 に `ADMIREHATE`/`PERSUASIONENTER`/`BRIBE` 等、値 4 に `Noticed`/`Seen`/`Unseen`/`Lost`、値 5 に `Barter`/`Repair`/`Travel`/`Training` 等、値 6 に `InfoRefusal`/`Idle`/`Corpse` 等。値 0 に `GREETING` と通常トピックが混在。
- INFO `DATA` の第 1 バイト分布は `{0:10309, 1:7772, 2:632, 5:248, 3:130, 6:120, 4:65}`（3B の 19,276 件）。第 3 バイトはフラグビット（bit1/2/3/4/5 を実測、§1.3）。

### 1.2 実行時構造とローダ（命令）

DIAL は形 index 0x39、INFO は 0x3A（`0x44E497: call 0x52FB40` DIAL ctor、`0x44E4E8: call 0x530AE0` INFO ctor。ctor は形バイトを書く: `0x52FB84: c6 46 04 39 mov byte [esi+4],0x39`、`0x530B44: c6 46 04 3a mov byte [esi+4],0x3a`）。DIAL/INFO ローダもレコード型バイトを比較して入口にする [確定(命令)]:

```text
0x5301FF: 3c 39                    cmp al,0x39        ; DIAL loader 0x5301E0 (vtable 0xA5555C+0x1C)
0x5301E0: push ebp/...             __thiscall(this=DIAL*, file*)
```

DIAL ローダ `0x5301E0` が読む subrecord（`cmp eax, imm32` の実値は 4 文字 FourCC）[確定(命令)]:

```text
0x530221: 3d 51 53 54 49           cmp eax,0x49545351 ; 'QSTI' (4B FormID)
0x53027E: lea ecx,[ebp-8] / 0x53028B: call 0x4510E0 ; QSTI 4B 読込 → 0x46B680(0xffffffff) 経由 0x46BB20 で参照解決
0x5302AC: call 0x52FC40            ; DIAL+0x28 の QUEST 別グループ（node+0x00=quest, node+0x08=INFO配列, node+0x10=件数）を取得/作成
0x53026C: lea eax,[edi+0x24] / push 1 / 0x450C20 ; DATA 1B → DIAL+0x24
0x530240: 0x450C20(...,0x200) / call [vtable+0xD8] ; EDID → TESForm::SetEditorID
0x5302F0: lea eax,[edi+0x18] / call 0x46C7A0    ; FULL → TESFullName(+0x18) 設定
0x5302DF: lea edx,[edi+0x30] / 0x4510E0         ; 0x58444958 'XIDX' 4B → DIAL+0x30（ESM 出現 0）
```

DIAL 実行時フィールド（ctor `0x52FB40`）[確定(命令)]: `+0x00` vptr `0xA5555C`、`+0x04` 形 0x39、`+0x18` TESFullName サブオブジェクト vtable `0xA55548`（`0x52FB62`）、`+0x24` DATA バイト（`0x52FB81`）、`+0x28` QUEST 別グループのリンクリスト先頭（`0x52FB69`）、`+0x2C` 次ノード、`+0x30` XIDX dword、`+0x34`/`+0x38`/`+0x3A` 初期値 0。`+0x28` グループ構造は `0x52F010` の `0x52F14B: mov eax,[edi+0x10]`（件数）、`0x52F160: mov eax,[edi+8]`（配列）と `0x52F137: mov eax,[edi]`（group 先頭 = TESQuest*, `0x52F141: test byte [eax+0x3c],1` でクエスト実行中ビットを見る）から確定。

INFO は形 0x3A、ローダ `0x530FB0`（vtable `0xA5568C+0x1C`）[確定(命令)]:

```text
0x530FBD: call 0x4511C0 / 0x530FC2: 3c 3a cmp al,0x3a ; INFO 型確認
0x530FDB: mov eax,[ebx+0x25c] / mov [edi+0x34],eax  ; file+0x25c → INFO+0x34（ロード元の値。意味未確定）
0x530FF6: call 0x451210              ; subrecord 走査開始
0x531010: 3d 51 53 54 49 cmp eax,0x49545351 ; 'QSTI' → 0x5310EA で 4B 読込・0x46BB20 解決
0x531021: 3d 45 4d 41 4e cmp eax,0x454d414e ; 'NAME' → 0x531076 で 4B 読込、INFO+0x28 リストへ 0x67B1E0 append
0x53102A: 3d 43 54 44 41 cmp eax,0x41445443 ; 'CTDA' → 0x53115A: lea ecx,[edi+0x18]; call 0x56A7B0
0x531035: 3d 44 41 54 41 cmp eax,0x41544144 ; 'DATA' → 0x531040: push 3; lea esi,[edi+0x23]; call 0x450C20
0x53104D: 80 3e 07 cmp byte [esi],7 / jl      ; DATA byte0 >= 7 なら vtable+0x8C(1) を呼ぶ
0x531060: 80 3e 01 cmp byte [esi],1 / 0x530BA0(0) ; DATA byte0 == 1 なら INFO+0x30 の 16B リストを再確保/クリア
0x531098: cmp eax,0x464c4354 ; 'TCLF' → 0x5310A3: INFO+0x30 に 0x10B 確保、4B 読込、リスト先頭(+0)へ append
0x5310FE: cmp eax,0x4d414e50 ; 'PNAM' → 0x531165（4B、0 なら無視、0x46BB20 解決）
0x531105: cmp eax,0x54445443 ; 'CTDT' → 0x53115A と同じ 0x56A7B0(INFO+0x18)
0x53110C: cmp eax,0x544c4354 ; 'TCLT' → 0x531113: INFO+0x30 の 16B リスト(+8 側)へ append
```

INFO 実行時フィールド（ctor `0x530AE0`、確保サイズ 0x38 `0x44E4CD: push 0x38`）[確定(命令)]:

- `+0x00` vptr `0xA5568C`（`0x530B17`）、`+0x04` 形 0x3A（`0x530B44`）。
- `+0x18` 条件リスト（ctor `0x530B10: lea ecx,[esi+0x18]; call 0x434920`、ローダ `0x53115B: lea ecx,[edi+0x18]; call 0x56A7B0`）。`+0x18`/`+0x1C` の 2 ワードは `0x530830` の条件リスト有無判定にも使う（`0x53086A` 以降）。
- `+0x20` word = 初期 0xFFFF（`0x530B3E: 66 c7 46 20 ff ff`）、`+0x22` byte = 0（`0x530B3B`）、`+0x23..+0x25` = DATA 3 バイト（ローダ `0x531042: lea esi,[edi+0x23]` へ 3B）。
- `+0x28` NAME リスト先頭（`0x530B22` 初期 0、ローダ `0x53108B: lea ecx,[edi+0x28]` へ append）。
- `+0x30` 16B リストポインタ（初期 0。TCLF は先頭側、TCLT は `+8` 側へ `0x67B1E0` append。会話チェーンは `0x52F995: add esi,8` で TCLT 側を使う）。
- `+0x34` dword 初期 0（`0x530B38`、ローダで file+0x25c をコピー）。

INFO の `TRDT`/`NAM1` は別ローダ `0x530C40` で応答リストへ読まれる [確定(命令)]: `0x530C40` は `0x314D414E 'NAM1'`（`0x530C40` 内 `cmp eax,0x314d414e`）で応答文字列を読み、`0x54445254 'TRDT'` で `0x401F00(0x18)` の応答構造体を確保 → `0x52E150` 初期化 → `0x52E0D0` が `0x54445254` を `mov eax,[esp+4] ... if (tag==0x54445254) 0x450C20(param_1,0x10)` で 16B 読み → `0x52E110` で 4 dword + 文字列を複製する。TRDT 16B の内部フィールド名は未確定（§8）。

INFO の埋め込み `SCHR`/`SCDA`/`SCTX`/`SCRO` は ESM に 5,552 レコード分あるが、`0x530FB0` の subrecord 分岐には含まれない。QUST 側は `0x52A570`（型 `';'` 判定）→ `0x52B1F0`（`0x41444353 'SCDA'`/`0x52484353 'SCHR'`/`0x4f524353 'SCRO'` を処理）で読むが、INFO 側の読込合流は今回 E8 走査で特定できなかった（§8 未確定）。実行時の結果スクリプト起動は `0x52F955-0x52F974` で INFO+0x25 bit3 をテストし `0x531470` を呼び、`0x5314A7: call 0x4FBE00`（VM 実行）へ入る［後述 §5.4］。

## 2. INFO の条件式が評価されるスクリプト VM 側の関数

### 2.1 評価チェーン（実命令）

```text
0x52F172-0x52F186 (Topic_Resolve 候補ループ)
  0x52F17F: lea ecx,[esp+0x1f]           ; out byte*
  0x52F184: mov ecx,esi                  ; this = 候補 INFO*
  0x52F186: call 0x530830                ; Topic_CanUse(INFO, ...)

0x530830 (Topic_CanUse)
  0x530832: mov ecx,[eax+8] / shr ecx,5 / test cl,1  ; INFO:TESForm flags bit5 (deleted) → 即 false
  0x53084A: movzx edx,byte [eax+0x25] / shr edx,2 / test dl,1
  0x530856: cmp byte [eax+0x22],0 / jne → false      ; bit2 と +0x22 の組み合わせで除外
  0x53087B: lea ecx,[eax+0x18]           ; 条件リスト先頭 INFO+0x18
  0x53087E: call 0x56A510                ; TESCondition::Evaluate（3 経路 0x53087E/0x5308A5/0x5308BD）

0x56A510 (リスト評価)
  0x56A525: mov byte [esp+0x12],1        ; 初期値 = true
  0x56A557: cmp dword [edi+4],0 / cmp [edi],0 ; 空リストなら 0x56A739 → 0x56A740 で true を返す
  0x56A58E (および 0x56A651/0x56A695): call 0x56AC50 ; 各条件項目を評価

0x56AC50 (1 条件項目)
  0x56AC6C: movzx edx,byte [esi]         ; CTDA flags: bit1=swap, bit2=global, bits5-7=op
  0x56AC9A: movzx eax,word [esi+8]       ; CTDA 関数 index (u16)
  0x56ACA5: mov ecx,[eax+eax+0xB0C8E0]   ; entry[idx]+0x20（条件関数ポインタ）
  0x56ACAE: test ecx,ecx / je 0x56AD49   ; 0 なら非対応
  0x56ACD2: call ecx                     ; condfunc(actor, ref, param, &out_double)
  0x56AD03: 比較演算子 = flags>>5
  0x56AD??: call 0x56A3B0                ; op 0..5 = ==,!=,>,>=,<,<=（op>5 は真）
```

[確定(命令)] テーブル索引の計算: `0x56AC9A: movzx eax,word [esi+8]` → `0x56AC9E: lea eax,[eax+eax*4]` → `shl 2 回` で `idx*0x14` → `0x56ACA5: mov ecx,[eax+eax+0xB0C8E0]` で `0xB0C8E0 + idx*0x28`。`0xB0C8E0 = 0xB0AF48 + 0x1998`、`0xB0C8C0 = 0xB0AF48 + 0x1978`。`0xB0AF48 + 0x1978 = 0xB0C8C0` は v1013 の関数表 entry idx 163（opid 0x1000 の帯）に一致する。すなわち **CTDA の関数 index はスクリプト関数表 `0xB0AF48` の関数帯（基底 `0xB0C8C0`、id = 0x1000+index、stride 0x28）を直接引き、entry+0x20 の条件関数ポインタを 0x56AC50 が直接 call する**。SCDA インタプリタ `0x5169C2` の命令ディスパッチ `0x517036→0x4FCA30→entry+0x18 impl`（v1013 §2.3）は通らない。関数表 entry+0x20 が非 0 の条件対応エントリは 169 件（s58 §1.3、v946 §4.1）。`0x56A7B0` が INFO+0x18 条件リストへ `0x56AE00` で確保した 0x18B ノードを `0x67B1E0` append する（`0x56A7B0`: `0x54445443 CTDT` または `0x41445443 CTDA` のとき `0x401F00(0x18)` → `0x56AE00` → `0x56A970` で読込 → `0x67B1E0`）。

- 比較関数 `0x56A3B0` の switch は op 0..5（== / != / > / >= / < / <=）、op 6/7 は常に真（v946 §4 の既存実測と一致）。
- CTDA フラグ byte の bit1 で参照 2 つを入替（`0x56AC6C-0x56AC7D`）、bit2 で比較値が TESGlobal* なら `[global+0x24]` の float（`0x56ACDD` 以降）、bit0 はリスト OR 結合（`0x56A578: test byte [esi],1`）。以上は `0x56AC50`/`0x56A510` の実命令からで、v1013 の関数表の 0xB0AF48 と整合。

### 2.2 条件リストの読込と現場の注意

- INFO の CTDA/CTDT は `0x56A7B0` が INFO+0x18 に連結し、`0x53087B: lea ecx,[eax+0x18]` で `0x56A510` に渡る。`0x530830` は参照アクタ `param_3` が NULL なら false、`this+8` の Form flags bit5 なら false、`+0x25 bit2 && +0x22 !=0` なら false を返す［`0x530832-0x53085A`］。`0x530830` の 3 分岐（`0x53087E`/`0x5308A5`/`0x5308BD`）は条件リストと参照アクタ側 (+0x50/+0x54) の有無で「空リスト」か「INFO+0x18 リスト」かを選ぶ。
- **INFO 条件式はスクリプト SCDA のバイトコードとして実行されず、共有スクリプト関数表の条件関数（entry+0x20）への直接 call で評価される** [確定(命令)]。`0x56AC50` が読み取る実行時条件ノードは 0x18B: `+0` flags、`+4` 比較値または TESGlobal*、`+8` u16 関数 index、`+0xC`/`+0x10` 参照/パラメータ、`+0x14` byte（v946 §4.1）。
- 条件関数テーブル `0xB0C8C0` が関数帯 `0xB0AF48` のどこの開始か: `0xB0C8C0 - 0xB0AF48 = 0x1978 = 0x28 * 163`（Python 検算で確認、§9）。entry idx 163 の opid が 0x1000（v1013 §2.1）なので index 0 が id 0x1000、index 0x35 が id 0x1035 `GetScriptVariable`（v946 §4.1 の実測と一致）。

## 3. 会話の開始条件（Activate / AI DialoguePackage / 自動挨拶 / スクリプト）

### 3.1 プレイヤー Activate / DialogMenu 生成（`0x524660` → `0x57AB00` → `0x59ED30`）

- `0x524660` はテーブル `0xA53EA0` に載る関数（アクター間アクティベート処理）。先頭で対象参照を `0x9832E6` で Actor 系へキャストし（`0x52469F: call 0x9832E6`）、ターゲットアクタの process が NULL なら終了（`0x5246D4: je 0x52535E`）、複数の状態/フラグ判定を行う [確定(命令)]。
- 会話メニューへ入る分岐は終端側にある:
```text
0x525007: call eax                     ; 対象 process の vtable+0x36c（状態 getter; HighProcess は +0x11D 状態を返す 0x64B090）
0x525009: cmp eax,9                    ; 状態 9 なら 0x525030 の別経路
0x525010: push esi                     ; 動作対象アクタ
0x525011: call 0x57AB00                ; 会話メニュー開始ラッパ
0x525016-0x525027: 対象アクタ vtable+0x98(1) を呼ぶ
```
- `0x57AB00` は `0x582160(0,1)` の返り値の `+0x1c` と `+0x68` が非 0、かつ UI 値 `0x588BD0(0xfae)` が `_DAT_00a379b4`（0.0）と等しいときだけ `0x59ED30` へ末尾ジャンプする（`0x57AB5C: e9 cf 41 02 00 jmp 0x59ed30`）。`0x59ED30` は Actor の `+0x130`/`+0x134` 戻り値の `+0x112` に 1 を書き（`0x59ED72`/`0x59ED99`）、`0x5EAE70` で現行パッケージを終了し（`0x59EDA2`）、プレイヤー vtable `+0x234(1)`、対象 Actor vtable `+0x2F4(player,1,0)` を呼び（`0x59EDAF`/`0x59EDCE`）、`GetMenuById(0x3F1)` が無ければ `0x590420` に文字列 `0xA69A70`（`Data\Menus\Dialog\dialog_menu.xml`）を渡してメニューを生成し、`0x59D8A0` で初期化確認・失敗時は `"Dialogue Menu Creation Failed... Are your menu and art resources up to date?"` を出す（`0x59EE5E-0x59EE73`）。
- 入力アクション `Activate` は既定 Space（`tmp/re/s60_input.md` §60.1、`0x403960` の既定表）。入力アクション → `0x524660` の直接 E8 呼出は無く、`0x524660` は vtable `0xA53EA0` 経由。スクリプト `Activate` 0x100D impl `0x507650` は `0x4DD260` を呼ぶ（`0x507705: call 0x4DD260`）が、**入力 Activate から `0x524660` までの vtable slot 呼出元は未確認**（§8）。

### 3.2 AI DialoguePackage 経路（`0x60EEE0` → `0x6B7420` → `0x52F830`）

- `0x60EEE0` はテーブル `0xA6FF00` の `+0x90` スロット（`0xA6FF90` に `0x60EEE0` の値）に載るメソッド。冒頭で `0x659A00` を 2 回呼び 0 なら進行（`0x60EF09`/`0x60EF1C`）。ターゲット `param_2` の vtable `+0x18C` が `0`/`4`/`9` のいずれでもない場合は失敗終了し、ターゲットがプレイヤーでないときのみ `0x401F00(0x10)` 後に `0x60EFA2: call 0x6B7420`（会話生成 API）を呼ぶ。続けて `0x401F00(0x64)` → `0x60F0B2: call 0x625D80` でランタイム DialoguePackage（vtable `0xA7151C`）を作り、`0x60F122: call 0x5661E0` で `type=0x12` を設定（SetType）、`+0x1C |= 6`、`0x5F1590` でアクターの process に設定する [確定(命令)]。
- `0x6B7420` は `0x52F830` を 4 引数で呼ぶラッパ（`0x6B743D: call 0x52F830`）。呼出元は `0x60EFA2`（DialoguePackage 開始）と `0x626702`（セーブ復元 `0x626600` の `0x626702: call 0x6B7420`）の 2 箇所。
- `0x52F830` は 4 引数 `(speaker?, listener?, listHeader*, topic*)`。`listHeader+0x00/0x04` の旧リストを解放（`0x52F844-0x52F88A`）、`param_1`/`param_2` が NULL なら 0 を返す（`0x52F890-0x52F89E`）。トピック未指定 (`param_4==0`) なら `0x52F8BE: mov ecx,ds:0xB33A98` → `0x52F8C4: push 0xd2` → `0x52F8C9: call 0x447440` で `HELLO`（DIAL formID `0x000000D2`）を取得し（`0x52F8D0` で `ebx` 非 0 を確認、0 なら `0x52FA20`）、ループは `0x52F8E4: call 0x52B4A0` の戻り値 < 0x64（100）で回り、`0x52F902: call 0x52F790`（Topic_Resolve ラッパ）が 0 なら同トピックで再試行（`0x52F91B`）、それでも 0 なら `0x52F92C: push 0xd4`（`GOODBYE`、DIAL `0xD4`）→ `0x52F931: call 0x447440` → `0x52F946: call 0x52F790` を試す。全滅なら `0x52FA20` のデバッグログへ。
- `0x52F830` は選択応答 `edi`（応答ラッパ `0x1C`B）に対し:
  - `0x52F955: mov ecx,[edi+0xc]` = INFO*。`0x52F95C-0x52F965` で `INFO+0x25 >> 3 & 1`（bit3）が立っていれば `0x52F967: push ...; call 0x531470` → 結果スクリプト実行、続けて `0x52F974: call 0x5308D0`。
  - `0x52F97C: call 0x67B1E0` で応答を出力リストへ追加。
  - `0x52F981: mov eax,[edi+0xc]; mov esi,[eax+0x30]`、`0x52F995: add esi,8` で INFO+0x30 の **TCLT リスト**を取得。非 NULL 件数を数え（`0x52F9A0-0x52F9AD`）、`0x52F9B5: call 0x9859DD`（rand）→ `0x52F9BB: idiv ebp` → `edx+1` で `rand()%count+1` 番目の次トピックを選択（`0x52F9C0-0x52F9DE`）。
  - `0x52F9E3: movsx eax,byte [ecx+0x24]`（INFO+0x24 = DATA byte1）: `0` なら `0x52FA04` で話者/聞き手を入れ替え、`2` なら `0x52F9F1: call 0x9859DD; and eax,1` で 50% 入れ替え、それ以外はそのまま。`local_8 = param_4`（選択トピック）を更新してループ継続。
- 会話結果のデバッグ文字列は `FUN_0052F830` の `DAT_00B36508` 分岐で `"------NEW CONVERSATION CREATED---------------------"`（`0x579B60`）と `"Item %d: %s says '%s'"` / `"Item %d: %s has no response!"` を出す（decompiled `FUN_0052f830` の `LAB_0052fa20`）。

### 3.3 自動挨拶（NPC に近づく）経路

- `fAIMinGreetingDistance` は `0xB36AD8`（既定 150.0、`tmp/re/s50_gmst_full.txt`）。参照箇所は `0x604FBC`（`FUN_00603CA0`）、`0x62A269`（`FUN_0062A0E0`）、`0x62AE71`（`FUN_0062A660`）。
- `0x62A0E0`（HighProcess vtable 呼出元は `0x63B287`、`0x63A210` の action テーブル側）: `0x4D7E90(player, actor)` の距離を `[esp+0x18]` に保存し、`0x62A268: mov ecx,0xB36AD8` → `0x62A26D: call 0x403C00`（GMST float 取得）→ `fadd st0,st0`（2×距離）→ `0x62A276: fcomp` → `0x62A27C: test ah,1; jne 0x62A29C` で**距離 <= 2*fAIMinGreetingDistance のときだけ** `0x62A294: call 0x57ACC0`（字幕/挨拶表示）へ進む。`0x603CA0` 側は `0x604FBB: mov ecx,0xB36AD8; call 0x403C00; fcomp` で同様に距離 <= fAIMinGreetingDistance を判定し、`0x6605A0(player)` が 0 のときだけ進む（`0x604FD6-0x604FE5`）。`0x62A660` 側は `0x62AE70: mov ecx,0xB36AD8; call 0x403C00` で 2×距離比較し、`0x579400` の true 時に `0x4DA2A0` の名前を `0x98208B` に渡す経路を持つ。
- これらの自動挨拶関数がどの vtable slot / 呼出元から起動されるかは、E8 呼出しが 0 件（`0x62A660`）または別経路（`0x62A0E0` は action 表、`0x603CA0` は 9 呼出元）で、**自動挨拶の束ね vtable slot は未確定**（§8）。距離比較と `0x57ACC0`/`0x52F790` への接続は命令で確認。

### 3.4 スクリプト経路（VM→会話）

- `StartConversation` 0x1056 impl `0x50AE10`: `0x50AE51: call 0x4FAE80`（引数ゲート）→ `0x50AE72`/`0x50AE8C: call 0x9832E6` で `TESObjectREFR`/`Actor` キャスト、両者の Form flags bit11 (`>>0xb &1`) が立っていないことを確認（`0x50AEA6-0x50AEBD`）、`0x50AEC3` actor vtable `+0x18C` が 9 なら失敗、`0x50AEEE` actor vtable `+0x2F4(speaker,0,dialogFlag)` が真、`0x50AEF8` target != player、`0x50AF00` self != target の条件を通過すると、`0x50AF5B: call 0x5E0380` で遷移先パッケージを取得し `0x50AF63: call 0x5F1590`（強制パッケージ切替）→ `0x50AF?` で対象 process vtable `+0x188` を呼ぶ。既存パッケージ `bit11` のときは `0x50AF10: call 0x5660A0` で判定し、true なら旧パッケージを終了させる経路（`0x50AF0D-0x50AF55`）。
- `Say` 0x1033 impl `0x5118D0` / `SayTo` 0x1034 impl `0x511AB0` は `0x4FAE80` で引数評価後、`0x5118D0` は actor process vtable `+0x4C8(2)`/`+0x4A0`/`+0x484`/`+0x1A4` を呼び（`0x5119BA` 以降）、`0x511AB0` も同系統。`AddTopic` 0x1058 impl `0x503B60` は `0x669690(player, topic, 1, 0)` で既知トピックへ追加、`ModDisposition` 0x1053 impl `0x503A50` は `0x503A50` 内で `0x4F4E20(param_3,...)` を呼び、`GetDisposition` 0x104C impl `0x503990` は `0x4F4E20` を呼ぶ。`RefreshTopicList` 0x1145 impl `0x5064A0` は `0x5064A0` から `0x59F970` を呼ぶ（E8 1 件）。

### 3.5 開始条件フラグの整理

- DIAL: `this+8` の Form flags bit5（deleted 系）なら `0x52F01F-0x52F02C` で即 0 を返す。DATA `+0x24` が 2/3/4/6 のとき再帰ガード `DS:0xB333C4+0x116` を 0 に退避して 1 回だけ再試行する（`0x52F0B1-0x52F0F3`）。DATA `+0x24` の値別 EDID 分布は §1.1。
- INFO: `0x530832` で Form flags bit5なら false、`0x53084A-0x53085A` で `+0x25 bit2 && +0x22 !=0` なら false。`0x530830` は参照アクタの条件リスト (`+0x50/+0x54`) が空で INFO 条件リスト (`+0x18/+0x1C`) も空なら空リスト=true（`0x56A510` が true）。INFO `+0x25` の各ビットは §5.2。
- INFO/Dialogue の結果スクリプト: `0x52F95C-0x52F965` で `INFO+0x25 bit3` が立っていると `0x531470` が呼ばれ、`0x5314A7: call 0x4FBE00`（VM のイベント/スクリプト実行入口、v1013 §3.3）へ進む。`0x5314AC-0x5314C8` で `INFO+0x25 bit4` が 0 なら `INFO+0x22` に 1 を書き、vtable `+0x40(0x10000000)` を呼ぶ。
- スクリプトから会話へ入る関数は §7 の表を参照。

## 4. 選択肢の生成・表示・選択後の遷移

### 4.1 候補生成（`0x52F010` = Topic_Resolve、`0x52F790` ラッパ）

`0x52F790`（`__thiscall` ecx=topic、4 stack args）は `0x52F7D3: call 0x52F010` に out byte*・フラグ 1 を付けて呼び、戻り `edi`（INFO*）が非 0 なら `0x52F7DE: push 0x1C; call 0x401F00` で応答ラッパを確保し、`0x52F7FE: call 0x52F570`（topic から所有 QUST 取得）→ `0x52F806: call 0x6B80D0` で応答オブジェクトを組む [確定(命令)]。

`0x52F010` の候補走査 [確定(命令)]:

```text
0x52F01F: mov ecx,[ebp+8] / 0x52F025: test cl,1 / 0x52F02C: je ... ; 先頭: DIAL+0x08 flags bit5 なら即 return 0 (0x52F02E-0x52F035)
0x52F07A: lea eax,[ebp+0x28]          ; DIAL+0x28 の QUEST 別グループリスト先頭
0x52F114: mov edi,[eax]               ; グループ node
0x52F137: mov eax,[edi]               ; TESQuest*
0x52F141: test byte [eax+0x3c],1      ; quest の flags bit0（実行中/開始済み）でなければスキップ (0x52F2A5)
0x52F14B: mov eax,[edi+0x10]          ; INFO 配列件数 (node+0x10)
0x52F160: mov eax,[edi+8]             ; INFO 配列先頭 (node+8)
0x52F163: mov esi,[eax+ebp*4]         ; INFO 候補
0x52F172-0x52F186: call 0x530830       ; 候補条件（§2）; 偽なら 0x52F275 で次へ
0x52F1A3-0x52F1F5: INFO+0x30(TCLF 側) と前情報/参照の一致フィルタ、INFO+0x25 bit5 で stop フラグ
0x52F206-0x52F23A: 追加の一致フィルタ（INFO+0x30 の要素 +0xC 比較、quest+0x3c bit4）
0x52F23E-0x52F264: info+0x25 bit5 なら [esp+0x12]=1 (priority stop)、held リスト空なら bit1 で分岐
0x52F26F: push esi / 0x52F270: call 0x446CB0 ; bit1=1 の候補は保留リスト DAT_00B36510 へ append
0x52F260-0x52F2BF: bit1=0 なら即 return 候補 INFO*; bit1=1 は走査終了まで保留
0x52F2D9-0x52F326: 保留リスト非空なら件数数え → 0x52F2F0: call 0x47DF80(0) (rand) → 0x52F2F7: div esi → edx+1 番目を返す (0x52F306: add edx,1)
```

- 停止条件: `INFO+0x25 bit5` を立てた候補を処理すると `[esp+0x12]=1` になり（`0x52F201`/`0x52F24C`）、続く候補走査を打ち切る。`INFO+0x25 bit1` の候補は保留リストに积まれ、他に即時合格が無ければ `rand()%count+1` で 1 つ選ばれる（`0x52F2D9-0x52F32D`、`0x52F2F7: div esi`）。優先度の数値フィールドは DIAL/INFO に無い。
- `0x52F010` の先頭 recursion は `0x52F0B1: movsx ecx,byte [ebp+0x24]`（DIAL DATA byte）が 2..4 or 6 で `0x52F0A5: cmp byte [esi+0x116],0`（プレイヤー global）と `param_5 != 0` のとき、`0x52F0EE: call 0x52F010` を再帰する。
- 表 `0x52ED50(index, slot)` は UI の選択トピック参照用: `0x52ED50` は `0xB110F4[index]` 件数と `0xB111B8[index] + slot*0x0C` の `+0` dword を返す（`0x52ED50` の `cmp param_2, [0xb110f4+param_1*4]` / `mov eax,[0xb111b8+index*4]+slot*0xc`）。DialogMenu は `0x52ED50(5, slot)` で選択中トピックを取り出す（`0x59F185`/`0x59F2CB`）。

### 4.2 表示（DialogMenu 0x3F1）

- `0x59E680`（`DialogMenu` の UI 構築関数、vtable `0xA6B88C`）: `0x59E6AF: call 0x6B8660`（会話 UI 状態）→ 旧行コンテナ（menu+0x28→+0x34）を `0x7AA860` で破棄（`0x59E6C6-0x59E6E8`）→ `0x59E6F2: call 0x6B85C0(1)` で先頭行へ → `0x59E6F9: mov ecx,[edi+0x44]; push ecx` / `0x59E715: call 0x58CEB0(0xFA1, ...)`（可視性 trait）→ 行ごとに `0x59E778: call 0x4028D0("topic_template")`、`0x59E78D: call 0x585410` で子 UI 作成、`0x59E796: call 0x6B8650`（現在行）→ `0x59E7EB: call 0x58CED0(0xFDE, text)`（テキスト trait）、`0x59E80A`/`0x59E81E`: `0x58CEB0(0xFA8/0xFAA, ...)`（行インデックス trait）→ 行の `+0x18`（INFO?）の `+0x25 bit0` をテストする処理は `0x59F0A8-0x59F0C2`。`0x59E680` の内部で `0x582160(...)` で HUD 等を取得。
- `0x59E2B0`: メニュー可視性を `0x58CEB0(0xFA1, ...)` で設定し、会話相手の状態に応じて説得/盗む等のサブメニュー可否を設定する。
- `0x59ED30`: 上記 §3.1 のとおり DialogMenu を生成/取得し、`param_1`（相手 Actor）を menu+0x18? に保持（decompiled `piVar3[0x18]=(int)param_1`）して、`0x59EA60`→`0x59E680` で初期表示、`0x59EB90`/`0x59EAA0` でテキスト表示、`0x59E2B0(1)` で可視性更新を行う。
- `0x59F640`（vtable [11] ハンドラ）: テキスト入力状態 `DAT_0xB3B298` とフェードタイマ `menu+0x6c`/`menu+0x68` を更新し、`0x588BD0(0xFB0/0xFB1)` の設定から `_DAT_0xB13FCC` を計算、`0x66C6F0`・`0x66C6F?` で字幕/フェードを反映、`0x59EB90` を呼ぶ。

### 4.3 選択後の遷移（`0x59F010` ボタン ID と `0x59EAA0`/`0x59EB90`）

`0x59F010`（`DialogMenu` の vtable [3] init/handler、`__thiscall`）はボタン ID で分岐する [確定(命令)]:

```text
0x59F010: mov eax,[esp+4] / 0x59F014: cmp eax,0x64
  id >= 100 (0x59F023): 0x588C10(0xFDE) でテキスト取得、0x6B8660/0x6B8650 の現在行の +0x18 の +0x25 bit0 をテスト (0x59F0A8)、
                         セットなら menu+0x88=1 と global 0xB3B294=INFO (0x59F0B3-0x59F0C2)、0x59EB90 再構築
  id == 4 (0x59F0DB): 0x5EF930 を呼び 0x59EB90 再構築
  id == 7 (0x59F0F1): GetMenuById(0x3F1) → 0x582160(0,1,0,0xFDD,0) で PersuasionMenu 0xFDD を開く → 0x57F9F0、0x58CEB0(0xFA1,1.0)、0x58FBA0、0x57DE50(1)、
                         vtable+0x14(7, ...) → 0x5C01D0 (Persuasion handler)
  id == 8 (0x59F171): 0x52ED50(5,0) で選択トピック取得 → 0x52F790 で応答生成 (0x59F1A4) → 非0なら 0x59EAA0(応答) で表示、0なら 0xFDD フォールバック (0x59F1D3-0x59F218)
  id == 9 (0x59F2BD): 0x52ED50(5,0) → 0x52F790、成功時 0xB131F8=2 (0x59F2F5)、0x59EAA0、失敗時 0xFDD フォールバック
  id == 0xC (0x59F3A2): 同系の 0x52ED50(5,0) → 0x52F790 分岐（以降同型）
```

- `0x59EAA0(this, response)`: `0x58CEB0(0xFA1,1.0)` で字幕可視、`0x6B7BA0()`（応答テキスト有無）が真なら `0x6B7C20()` でテキストポインタを取り、`menu+0x60` のテキストボックス vtable+0x304 に設定、menu+0x80=2、menu+0x84=0.0、`bDialogueSubtitles` (`0xB13200`) の有無で 0xFA1 = 1.0 か 2.0、`0x58CED0(0xFDE, text)`、最後に `0x58CEB0(0xFA1,1.0)`。テキスト無しなら `0x59E2B0(1)`/`0x59EA10(1,0)` で表示を切替。
- `0x59EB90(this)`: テキストボックスを `0x6B85B0` の応答へ設定し、`0x6B8650`/`0x6B85F0` で会話行を進め、`0x6B8560` で選択をリセット、`0x58CEB0(0xFA1, ...)` と `0x58CED0(0xFDE, *puVar5)` を設定した後、`0x59E2B0(...)` と `0x59E680()` で一覧を再構築する。これが選択後の UI 遷移の共通出口。
- 会話の連鎖そのもの（次の INFO/トピックへの遷移）は `0x52F830` のループが担う（§3.2）: `0x52F955` の結果スクリプト → `0x52F97C: 0x67B1E0` 応答追加 → `0x52F981-0x52F9DE` の TCLT リスト TCLT からの `rand()%count+1` 次トピック選択 → `0x52F9E3-0x52FA0C` の INFO+0x24 による話者入替 → ループ上限 0x64（`0x52F8EB: cmp eax,0x64`）。

## 5. PACK の実行時構造・型別経路・状態機械

### 5.1 パッケージ実行時フィールド（命令で確定）

```text
0x5665B9-0x56661B (ローダ 0x566530):
  PKDT len4 (0x5665BF: cmp eax,4): 4B 読込 → 0x5665D7: movzx ecx,word [ebp-0x14]; mov [esi+0x1c],ecx
                                    0x5665DB: movsx edx,byte [ebp-0x12] → 0x5661E0(SetType)
  PKDT len8 (0x5665EF: cmp eax,8): 8B 読込 → 0x566609: mov ecx,[ebp-0x1c]; mov [esi+0x1c],ecx
                                    0x56660C: movsx edx,byte [ebp-0x18] → 0x5661E0(SetType)
  その他長さ (0x566620): "File '%s' contains package data of unrecognized type." (0xA6737C)、flags=0
0x56633E: mov byte [esi+0x20],bl        ; SetType が型バイト [pkg+0x20] を書く
0x565E2C/0x565E5F: [pkg+0x24]=PLDT オブジェクト (0x565E00 が 0x5696B0 確保) ; PLDT 12B は 0x566530 の 0x54444C50 分岐
0x565EEC/0x565F1F: [pkg+0x28]=PTDT オブジェクト (0x565EC0 が 0x569E40 確保) ; PTDT 12B は 0x54445450 分岐
0x565FAF: lea ecx,[esi+0x2c] / call 0x569DD0 ; PSDT 8B → pkg+0x2c
0x5691D9: lea ecx,[edi+0x34] / call 0x56A950 ; CTDA 条件リスト → pkg+0x34（0x56A7B0 が読込）
0x5672BC: or edi,0xffffffff / 0x567603: mov [esi+0x18],edi ; 分類 [pkg+0x18] = -1 初期化
```

`SetType 0x5661E0` は型別にサブオブジェクトを解放/確保する（実測 `0x5661E0` の分岐）: 型 3..6 で `[pkg+0x28]`(PTDT) を解放（`0x5661E0` の `cmp param_2,7` 未満分岐）、型 7 で `[pkg+0x24]`(PLDT) を解放。テーブル `0x566368` のバイト列 `00 00 01 03 03 02 02 00 00 00` で型 0..9 の確保パターンを選び、`0x566358` の 4 ジャンプ先（`0x5662DD` = +0x28 に 0x569E40、`0x566279` = +0x28+0x24、`0x566310` = +0x24 に 0x5696B0、`0x56633E` = 何もしない）を実測。型 0/1/7/8/9 は +0x28 (PTDT) 側、型 5/6 は +0x24 (PLDT) 側、型 2 は両方、型 3/4 は確保なし。

### 5.2 PKDT type 0..11 → 分類 `[pkg+0x18]` → action 行（全 12 型確定）

`0x5672A0`（PackageTarget_Resolve）は `0x5672B7: movsx eax,byte [esi+0x20]` で型を取り、`0x5672BF: cmp eax,0x20; ja 0x567603` の後 `0x5672C8: jmp [eax*4+0x56764C]` の 33 エントリ表で型別ハンドラへ飛ぶ。ハンドラは `[pkg+0x18]` に分類を書き、-1 のままなら `0x567606` で `"Package '%s' is not a valid package because it is missing necessary Target Or Location Info."` を出す [確定(命令)]。

```text
type  name             handler   category [pkg+0x18] 条件（実命令の分岐）                          action row (0xB152B0) → action 列
0     Find             0x5672E7  0/1/2/3/0x16/0x1A      +0x28(PTDT)有: type0/1/2 の値で分岐           cat0:row0 [0] / cat1:row1 [0,1] / cat2:row2 [0,2] / cat3:row3 [0,3] / cat0x16:row22 [0,2,13] / cat0x1A:row26 [0,3,1]
1     Follow           0x567424  7（+0x28 に有効 target 必須、無ければ -1） 0x567454: mov [esi+0x18],7        cat7: row7 [6]
2     Escort           0x567460  8 / 9（+0x28 target 必須、無ければ -1）  0x56750D: mov [esi+0x18],8 / 0x567519: 9   cat8: row8 [17,14,13,7] / cat9: row9 [3,7]
3     Eat              0x56740C  5（無条件）            0x56740C: mov dword [esi+0x18],5              cat5: row5 [0,5,1]
4     Sleep            0x567418  4（無条件）            0x567418: mov dword [esi+0x18],4              cat4: row4 [0,4,1]
5     Wander           0x5672CF  1（無条件）            0x5672CF: mov dword [esi+0x18],1              cat1: row1 [0,1]
6     Travel           0x5672DB  0（無条件）            0x5672DB: mov dword [esi+0x18],0              cat0: row0 [0]
7     Accompany        0x5675A0  0x1D                    0x5675A0: mov dword [esi+0x18],0x1d           cat29: row29 [14,29]
8     UseItemAt        0x5675A9  0x1E                    0x5675A9: mov dword [esi+0x18],0x1e           cat30: row30 [3,0,30]
9     Ambush           0x5675B2  0x20                    0x5675B2: mov dword [esi+0x18],0x20           cat32: row32 [0,32,2]
10    FleeNotCombat    0x5675C4  0x23                    0x5675C4: mov dword [esi+0x18],0x23           cat35: row35 [36]
11    CastMagic        0x5675CD  0x22                    0x5675CD: mov dword [esi+0x18],0x22           cat34: row34 [35]
```

（action 行の数値は `0x63B978` の 44 dword テーブルを 0 起点で引く。上表 row の行末 action 列は末尾の `0x2C` 終端を除いた実値。`0x63AB39: mov ecx,[ebp*4+0xB152B0]` で分類→action 行を引き、`0x63A210` 内で `0x63AB40: cmp dword [ecx+eax*4],0x16` が action 22 なら `0x63AB49: call 0x654F10` へ直行、そうでなければ `0x63AB63: call [process vtable+0x1B4]` すなわち `0x650030` を先に呼ぶ。）

- type0 の分岐詳細 [確定(命令)]: `[pkg+0x28]`(PTDT) 非 0 なら `0x569E60/70/80` で target 種別 0/1/2 のいずれかが非 0 であることを要求（全部 0 なら `0x567606` で `0x5672E7` が `-1` のまま → エラー）。target 種別 0 は object の base form type（`0x5673B4: call [edx+0x170]`）が `0x12 ACTI / 0x17 CONT / 0x18 DOOR / 0x1C STAT / 0x1E TREE / 0x1F FLOR / 0x20 FURN / 0x24 CREA` なら cat2、`0x23 NPC_` なら cat0x16、その他は cat3（`0x5673F4`/`0x5673D6`/`0x567400`）。target 種別 1 は form type `0x23` なら cat0x16、その他 cat0x1A。target 種別 2 は値 `{1,7,0xB,0xC,0x10}` なら cat2、`0xF` なら cat0x16、その他 cat0x1A。`[pkg+0x28]==0` のときは `[pkg+0x24]`(PLDT) 非 0 かつ `0x5697A0` 非 0 なら cat1、そうでなければ cat0 へ落ちる。
- type2 の分岐 [確定(命令)]: `[pkg+0x28]`(PTDT) 必須。target 種別 0/1 の form type が `0x23 NPC_` か `0x24 CREA` なら cat8（`0x5674ED`/`0x567507-0x56750D`）、それ以外 cat9（`0x567519`）。target 種別 2 は値 `0xF`/`0x10` なら cat8、その他 cat9（`0x5674AF-0x56750D`）。
- 型 12..32 の分類は `0x5672A0` decompiled の各 case（12→0xC, 14→0xD, 15→0xB, 17→0x14, 18→0x10, 19→0xF, 21→0x15, 22→0x17, 23→0x18, 24→0x19, 25→0x1B, 26→0x1C, 28→0x21, 29→0x24, 30→0x25, 31→0x26, 32→0x27、13/16/20/27 は -1）で ESM には出現しない。action 22/23/24 を含む行は cat21/23/24（型 21/22/23）のみ。

### 5.3 HighProcess 状態 +0x11D（0..10）の各状態が読むフィールド

状態バイトは HighProcess `+0x11D`。ctor `0x64B400` の `0x64B536: mov byte [esi+0x11d],bl`（`bl=0`）で 0 初期化、`0x64B542: mov byte [esi+0x124],0x7f`、`0x64B550: mov byte [esi+0x136],bl`。setter `0x654D00` は旧状態を `0x654D35: mov al,byte [esi+0x11d]` で読み、`0x654E7E: mov byte [esi+0x11d],bl` / `0x654E84: mov [esi+0x120],eax` / `0x654E8A: mov byte [esi+0x124],cl` の 3 フィールドを書く。切替・中断では状態を 0 に戻さず（`0x5F1590`/`0x649340`/`0x648E40` に +0x11D 書込みなし）、save/load で 1B そのまま保存/復元（`0x65138B: lea eax,[esi+0x11d]` → `0x651392: call 0x45B9A0`、`0x65682D: lea edx,[esi+0x11d]` → `0x656834: call 0x4534D0`）、clone で `0x64B88E: mov al,[esi+0x11d]` → `0x64B894: mov [edi+0x11d],al`。

```text
state 0: 0x650107 cmp byte [esi+0x11d],0; 0x6502E8 dispatch (state-2, max 6; 表 0x6505C8/0x6505BC)
  読: [proc+0x11d], [proc+0x120] 対象ref (0x65016E/0x6501A4/0x65025E), [proc+0x124] index, [proc+0x136] marker (0x4AE5D0 で <10 判定),
      current pkg = [proc vtable+0x184], [pkg+0x20] と 0x1B 比較 (0x650030 冒頭), 対象ref vtable+0x154/+0x170, actor vtable+0x358
  遷移: 0x6501EF push1 (state1), 0x6501CF push6 (state6), 0x650257 push2 (state2), 0x650237 push7 (state7); 完了で状態0 (0x650279: mov byte [esi+0x11d],al)
state 1: 0x650030 の state0 で actor vtable+0x358==0 かつ bl==0 (0x6501E7-0x6501F4 push1)。固定 handler は 0x650422 (return 1) 側。
         action23 0x655590 の state1 分岐 (0x6556F7) は対象 Actor の vtable+0x380 と pkg+0x20 型 0x1E を判定し state4 (0x65591F push4) 等へ。
state 2: 0x650257 push2 で生成。0x650309 (state2/7共通): [proc+0x134] u16 / 1000.0 を 0x683D80 へ渡し、global 0xB36C18 * (π/180) と |delta| 比較 (0x65033F-0x65036B)。未達なら 0x685530 で state2 維持、達成で state3 (0x650415 push3) または state8 (0x6503F1 push8)。action23 0x655936 の state2 分岐もある。
state 3: 0x65042E (state3/8共通): 0x4711F0 / process vtable+0x2D0 / 0x4706E0 / 0x472EA0 / actor vtable+0x358 / [proc+0x136] と [proc+0x120] vtable+0x170 / 0x4AEBE0 / 0x659B90 / 0x5E12B0 を読む。actor+0x358 真なら state0 (0x6504ED push0x7f; push0; push0)、他は state4 (0x650592 push4) または state9 (0x650574 push9) へ。
state 4: state3/8 の bl==0 側 (0x650592 push4)。action22 0x654F10 の dispatch 0x654F7D で state4/9 → 0x654FBB、bl==0 なら state5 (0x655011 push5)、bl!=0 なら state10 (0x654FF1 push0xa)。guard 0x654F86: state4 かつ bl!=0 は return 0。action24 0x655BF0 の state4 分岐 (0x655C9F sub eax,4) は両 process を state5 (0x655E9F/0x655EB3 push5) にする。
state 5: action22 0x654F10 で bl==0 の state4/9 から 0x655011 push5 で生成、action24 0x655E9F/0x655EB3 push5 でも生成。0x655207: 0x4711F0 / 0x4706E0 / 0x4AEBE0 / 0x659B90 / 0x472EA0 を読み、旧状態を 0x655252 で退避し 0x65529D で復帰、0x472EA0 真で state0 へ。ESM 型 0..11 からは型 21/23 内部パッケージ以外到達しない。
state 6: 0x6501CF push6 (state0 で actor+0x358==0 & bl!=0)。0x650030 dispatch 表では 0x650422 (return 1)、action22 0x6553AB の fallback は bl!=0 で state9 に正規化 (0x6553AB-0x6553B5)。
state 7: 0x650237 push7 (state0 で actor+0x358!=0 & bl!=0)。state2 と共通 0x650309 で、bl!=0 なので達成時 state8 (0x6503F1 push8) へ。
state 8: 0x6503F1 push8 (state2/7 達成 & bl!=0)。state3/8 共通 0x65042E。
state 9: 0x650574 push9 (state3/8 の bl!=0 側)。action22 0x654F10 の state9 分岐は bl!=0 で state10 (0x654FF1 push0xa)、guard 0x654F92 は state9 & bl==0 を return 0。fallback 0x6553AB は bl==0 で state4 に正規化。
state 10: 0x654FF1 push0xa (action22 の state4/9 & bl!=0)。0x655207 の state5/10 共通 handler を通る。
```

- 状態 5 の生成 3 箇所は `0x655011: push 5`（action22）、`0x655E9F: push 5`（action24 対象 process）、`0x655EB3: push 5`（action24 自身）のみ。`0x6553AB: neg bl; sbb bl,bl; and bl,5; add bl,4; mov [esi+0x11d],bl` が未処理状態を 4/9 に正規化する。
- `0x650030` の state0 入口で `[pkg+0x20]` を 0x1B と比較する分岐は `0x650030` decompiled の `iVar5 == 0 || *(char*)(iVar5+0x20) != 0x1b` 判定。状態 0 共通部は対象 ref `[proc+0x120]` の有無と vtable+0x154、actor vtable+0x358 を読む。**pkdt 型 0..11 の action 行は action 22/23/24 を含まない**ため、型 0..11 が +0x11D の state 5/10 へ入る経路は無い（type 21/23 の内部パッケージのみ）。型 0..11 の実行は主に各行の action 0/1/2/3/4/5/6/7/13/14/17/29/30/32/35/36 で、`0x650030` の pre-action と action ハンドラ表 `0x63B978` が読む（action 0→0x63ACDC、1→0x63B356、2→0x63AE1E、3→0x63AE72、4→0x63B363、5→0x63B387、6→0x63B399、7→0x63B3B1、13→0x63AF04、14→0x63B342、17→0x63B2D1、29→0x63AE9F、30→0x63ADCB、32→0x63AEBF、35→0x63AE32、36→0x63AE82）。

[部分確定] 各 action ハンドラ（0x63ACDC 等）の個別の読み取りフィールド分解は今回のスコープでは未実施。型 0..11 の分類・行・ハンドラ VA までは全数確定で未確定 0 件。

## 6. スクリプト VM ↔ 会話 / AI（PACK）の接続一覧

### 6.1 VM → 会話・AI（命令表の impl と実命令）

| opcode | 名称 | impl | 呼出/接続先（実測） |
|---|---|---|---|
| 0x1033 | Say | 0x5118D0 | `0x511931: call 0x4FAE80`（引数評価）、`0x51197F`/`0x511A0D: call 0x9832E6`（Form 解決）、actor process vtable `+0x4C8/+0x4A0/+0x484/+0x1A4`、`0x511A49: call 0x4DB260`、`0x511A5A: call 0x6C5420` |
| 0x1034 | SayTo | 0x511AB0 | `0x511B01: call 0x4FAE80`、`0x511B3D: call 0x9832E6`、process vtable `+0x4A0/+0x484/+0x1A4`（対話相手指定） |
| 0x1056 | StartConversation | 0x50AE10 | `0x50AE51: call 0x4FAE80` → `0x50AEEE: call [actor vtable+0x2F4]` → `0x50AF5B: call 0x5E0380` → `0x50AF63: call 0x5F1590`（強制パッケージ切替） |
| 0x1058 | AddTopic | 0x503B60 | `0x503B60` 内で `0x669690(player, topic, 1, 0)`（v1013 §5 / s58 §3.5） |
| 0x1053 | ModDisposition | 0x503A50 | `0x503A50` 内で `0x4F4E20(param_3, delta, 0, param_5)`（decompiled） |
| 0x104C | GetDisposition | 0x503990 | `0x503990` 内で `0x4F4E20(param_3, ..., 0, param_7)`（decompiled） |
| 0x1032 | GetTalkedToPC | 0x502B00 | 既存 `docs/SCRIPT_OPCODE_TABLE.md` の登録（v1013 §5 と一致） |
| 0x105A | SetAlert | 0x503BC0 | `0x503BF2: call 0x4FAE80` 後、`0x503C01` 以降でトピック/警告処理（s58 §3.5 の `0x5E0E10(actor, sign)` 系） |
| 0x1145 | RefreshTopicList | 0x5064A0 | `0x5064A0` → `0x59F970`（DialogMenu 更新）E8 1 件 |
| 0x105E | EvaluatePackage | 0x50AF90 | `0x50AFA3: call 0x9832E6`（Actor キャスト）、flags `>>0xb &1`/`>>5 &1` を除外後に `0x50AFC6: call 0x601B80`（パッケージ更新/切替ハンドラ） |
| 0x1097 | AddScriptPackage | 0x5123A0 | `0x5123D4: call 0x4FAE80` で引数評価後パッケージ付与（v1013 TSV） |
| 0x1098 | RemoveScriptPackage | 0x50B6A0 | `0x50B6C4: call 0x5E03A0`（現行 pkg 取得）、`0x50B6D7: call 0x4FBF90`（event 0x400 = `push 0x400` で旧 pkg へ）、`0x50B6E2: mov [edx+8],0`（process+8 クリア） |
| 0x1064 | PickIdle | 0x511FA0 | `0x511FB7: call 0x9832E6`、process vtable+0xCC → `0x511FE6: call 0x521450`（idle 探索） |
| 0x1016 | StartCombat | 0x514660 | v1013 TSV（impl 0x514660） |
| 0x1017 | StopCombat | 0x501D30 | v1013 TSV（impl 0x501D30） |
| 0x0010 begin block 0x0F/0x10/0x14 | OnPackageStart / OnPackageDone / OnPackageChange | 0x5043E0 / 0x504460 / 0x5044E0 | v1013 §5 の block impl、event bit 0x200/0x400/0x800 を `0x4FB5F0` で test |

### 6.2 会話・AI → VM（逆方向）

- `0x52F95C-0x52F96C`: 選択 INFO の `+0x25` bit3 が立っていれば `0x531470(this=INFO, arg=actor?)` を呼び、`0x5314A7: call 0x4FBE00` で VM のスクリプトイベント実行入口へ入る（v1013 §3.3 の `0x4FBE00` が event/quest 共通入口）。`0x5314B8-0x5314C8` で bit4 が 0 なら `[INFO+0x22]=1`、vtable `+0x40(0x10000000)` を呼ぶ。この直後 `0x52F974: call 0x5308D0`。
- `0x5692AD: push 0x800; ... call 0x4FBF90`（旧パッケージへ event 0x800）/ `0x5692C3: push 0x200; ... call 0x4FBF90`（新パッケージへ event 0x200）: PACK 選択（0x569020）から `0x4FBF90(obj, form, bit)` → `0x4FB580` でイベントビットを蓄積し、VM のブロック handler（`0x4FB5F0`）へ通知。
- `0x50B6D7: push 0x400; ... call 0x4FBF90`（RemoveScriptPackage が旧 pkg へ event 0x400）。
- 逆（スクリプト文実行）→ AI: opcode 0x105E EvaluatePackage の `0x50AFC6: call 0x601B80`（パッケージ更新）、0x1097 AddScriptPackage の `0x5123A0`、0x1098 RemoveScriptPackage の `0x50B6D7: call 0x4FBF90`、`0x5123A0`/`0x50B6A0` は `0x4FAE80` 引数評価（`0x5123D4`）を経る。StartCombat/StopCombat は v1013 TSV の impl（0x514660/0x501D30）。

## 7. 未確定・停止条件

### 7.1 未確定

- INFO `TRDT` 16B の内部フィールド意味（応答 emotion/sound/番号等の対応）: `0x52E0D0` が 16B を `0x52E150` の 0x18B 構造体へ入れる（`0x52E110` が先頭 4 dword + 文字列を複製）ことは確認したが、各 dword の名前・voice `{formID}_{n}.mp3` の n 算出は未確定。
- INFO `NAM2` の意味・消費先: 0x530C40 は NAM1 のみ処理し NAM2 を無視する。NAM2 は ESM に 19,260 レコード分存在（可変文字列）だが実行時消費は未確認。
- INFO `NAME`(4B)/`PNAM`(4B)/`CTDT`(20B)/`SCHD`(24/28B) の意味: 0x530FB0 は NAME→INFO+0x28 リスト、PNAM→4B 読込（0 なら無視）、CTDT/CTDA→0x56A7B0、DATA 3B→+0x23 を読む。ESM に PNAM は 0 件。NAME の実行時消費先（どの関数が INFO+0x28 を読むか）は未追踪。
- INFO 埋め込み `SCHR`/`SCDA`/`SCTX`/`SCRO` のロード経路: `0x52B1F0` は QUST の `0x52A570` からのみ E8 caller 2 件（`0x52A75B`/`0x52A7C7`）、INFO 側の SCHR/SCDA 読込合流は未特定。結果スクリプト実行側（0x52F967→0x531470→0x4FBE00）は確定。
- 自動挨拶の起動元 vtable slot: `0x62A660` は E8 caller 0、`0x62A0E0` は `0x63B287` のみ、`0x603CA0` は 9 E8 caller。距離比較 `fAIMinGreetingDistance` 0xB36AD8 と `0x57ACC0`/`0x52F790` の使い方は確定だが、どの vtable/入力から自動挨拶が走るかの束ねは未確定。
- 入力アクション `Activate`（既定 Space、s60_input §60.1）から `0x524660`（テーブル 0xA53EA0）への vtable 呼出元と、`0x57AB00` の UI 値 `0x588BD0(0xfae)` の正確な意味は未確認。`0x524660` の E8 caller は 0（vtable 経由）。
- PACK 各 action ハンドラ（0x63ACDC / 0x63B356 / ...）の個別フィールド読取と実効果は今回未分解（型 0..11 → 分類 → action 行 → ハンドラ VA までは全数確定）。`0x655590`（action23）の state1/2 分岐の全遷移は v984 §3.4 の部分が残る。
- PACK 状態機械の +0x120/+0x124/+0x134 の高レベル名（対象アクターを指すのか家具 REFR を指すのか等）は命令上の読み書きは確認したが名称は未確定（v984 の記述を踏襲し「対象 ref/インデックス」と記す）。

### 7.2 停止条件

- **該当（会話遷移の分岐 2 通り以上）**: 会話開始が (1) Activate/DialogMenu `0x524660→0x57AB00→0x59ED30`、(2) AI DialoguePackage `0x60EEE0→0x6B7420→0x52F830`、(3) 自動挨拶 `fAIMinGreetingDistance` 経路、(4) スクリプト StartConversation `0x50AE10→0x5F1590` の 4 系統に割れ、選択後も `0x59F010` のボタン ID 分岐（4/7/8/9/0xC/0x64 以上）と `0x52F830` のチェーンで複数に割れる。各分岐の条件・アドレスは本文に実命令付きで記録済み。推測で埋めず、ここで追加の深掘りは止める。
- **該当（INFO 条件評価が 3 段以上先）**: 評価経路は `0x52F186→0x530830→0x56A510→0x56AC50→entry+0x20` の 4 段。ただし全段を実命令で確定し、未確定の評価関数は無い（0x5169C2 を通らないことも確認）。これ以上の呼出先（個々の condfunc の内部実装）は深掘りせず停止。
- **非該当（PACK 型の未確定 3 つ以上）**: 型 0..11 は 12 型すべて分類・action 行・ハンドラ VA を確定（未確定 0 件）。型 12..32 は既存 v984 の範囲で記述し、ESM に出現しない。

## 8. 自己検証（実行コマンドと実測）

```text
$ md5sum /mnt/d/re/Oblivion.exe
cdd2f0c5eff198d4f26b7b5b54ce4930  /mnt/d/re/Oblivion.exe

$ python3 /tmp/opencode/v1015_esm_dial.py
DIAL 3817 records: DATA 3817/3817(1B), EDID 3814/3814, FULL 3813/3813, QSTI 4372/2987(4B)
INFO 19278 records: DATA 19278/19278(3B:19276,2B:2), QSTI 19278/19278(4B), TRDT 23877/19260(16B),
  NAM1 23877/19260, NAM2 23877/19260, TCLF 4141/3792, TCLT 9698/5611,
  CTDA 48531/18920(24B), CTDT 72/45(20B), NAME 1342/1044(4B), SCHD 47/47,
  SCHR 19231/19231(20B), SCDA 5552/5552, SCTX 5718/5718, SCRO 8405/5531(4B)
subrecord walk fail = 0 (DIAL/INFO)

$ python3 /tmp/opencode/v1015_dec.py dis 0x5672A0 0x30
0x005672A0: 81ec08010000 sub esp,0x108 / 0x005672B7: 0fbe4620 movsx eax,byte [esi+0x20] /
0x005672BF: 83f820 cmp eax,0x20 / 0x005672C8: ff24854c765600 jmp dword [eax*4+0x56764c]

$ python3 /tmp/opencode/v1015_dec.py dis 0x530830 0x90
0x00530832: 8b4808 / c1e905 shr ecx,5 / f6c101 test cl,1 /
0x0053087B: 8d4818 lea ecx,[eax+0x18] / 0x0053087E: e88d9c0300 call 0x56A510

$ python3 /tmp/opencode/v1015_dec.py dis 0x56AC50 0xb0
0x0056AC9A: 0fb74608 movzx eax,word [esi+8] / 0x0056ACA5: 8b8c00e0c8b000 mov ecx,[eax+eax+0xB0C8E0]
/ 0x0056ACD2: ffd1 call ecx

$ python3 /tmp/opencode/v1015_dec.py dis 0x52F830 0x1c0
0x0052F8BE: 68d2000000 push 0xd2 / 0x0052F8C9: call 0x447440 /
0x0052F8EB: 83f864 cmp eax,0x64 / 0x0052F902: call 0x52F790 /
0x0052F955: 8b4f0c mov ecx,[edi+0xc] / 0x0052F96C: call 0x531470 /
0x0052F981: 8b470c / 0x0052F984: 8b7030 mov esi,[eax+0x30] / 0x0052F995: 83c608 add esi,8 /
0x0052F9B5: call 0x9859DD / 0x0052F9BB: f7fd idiv ebp / 0x0052F9E3: 0fbe4124 movsx eax,byte [ecx+0x24]

$ python3 /tmp/opencode/v1015_dec.py dis 0x59ED30 0x40
0x0059ED30: 57 push edi / 0x0059ED56: 8b9030010000 mov edx,[eax+0x130] / 0x0059EDA2: call 0x5EAE70 /
0x0059EDD0: 68f1030000 push 0x3f1 / 0x0059EDD5: call 0x589B70 / 0x0059EE05: call 0x590420

$ python3 /tmp/opencode/v1015_dec.py dis 0x525007 0x30
0x00525009: 83f809 cmp eax,9 / 0x00525011: call 0x57AB00
$ python3 /tmp/opencode/v1015_dec.py dis 0x57AB5C 0x8
0x0057AB5C: e9cf410200 jmp 0x59ED30

$ python3 /tmp/opencode/v1015_scan.py 0x60EEE0 0x52F830 0x59ED30
0x60eee0 0 []                       ; E8 call 0（テーブル 0xA6FF90 経由）
0x52f830 1 ['0x6b743d']             ; 0x6B743D の 1 件
0x59ed30: E8 0 / E9 ['0x57ab5c'] / imm32 0 ; 0x57AB5C の末尾 jmp 経由
```

- Python 検算: `0xB0C8C0 - 0xB0AF48 = 0x1978 = 0x28 * 163`、`0xB0C8E0 = 0xB0AF48 + 163*0x28 + 0x20`。
- PACK action 行の実読（`0xB152B0` 40 ポインタ）: 型 0..11 が使う行は §5.2 の表のとおり。action 表 `0x63B978` は 44 dword、`0x63AB39: mov ecx,[ebp*4+0xB152B0]` / `0x63AB40: cmp dword [ecx+eax*4],0x16` で action 22 を判定。
- `python3 scripts/precheck.py tmp/re/v1015_dialogue_ai.md` → `precheck: OK`（EXIT=0）。

## 9. 結論（3 行）

1. DIAL/INFO は形式 0x39/0x3A、ESM 実測は DIAL 3,817・INFO 19,278 件。INFO の CTDA/CTDT は `0x56A7B0` が INFO+0x18 に連結し、`0x530830→0x56A510→0x56AC50` がスクリプト関数表 `0xB0AF48` の関数帯 `0xB0C8C0`（id 0x1000+index）の entry+0x20 を直接 call して評価する（0x5169C2 は通らない）。
2. 会話は Activate（0x524660→0x57AB00→DialogMenu 0x59ED30）、AI DialoguePackage（0x60EEE0→0x6B7420→0x52F830、HELLO 0xD2/GOODBYE 0xD4）、自動挨拶（fAIMinGreetingDistance 0xB36AD8）、StartConversation（0x1056→0x50AE10→0x5F1590）の 4 系統で始まり、0x52F010 が候補生成（0x530830、bit1 保留 rand、bit5 打ち切り）、0x59E680/0x59F010/0x59EAA0/0x59EB90 が表示・選択を担い、0x52F830 が結果スクリプト（0x531470→0x4FBE00）と TCLT 次トピック（rand）・話者入替を連鎖させる。
3. PACK は `+0x1c` PKDT flags / `+0x20` type / `+0x24` PLDT / `+0x28` PTDT / `+0x2c` PSDT / `+0x34` CTDA を持ち、`0x5672A0` が type 0..11 を分類 `+0x18`（type0 は 0/1/2/3/0x16/0x1A、type1=7、type2=8/9、type3=5、type4=4、type5=1、type6=0、type7=0x1D、type8=0x1E、type9=0x20、type10=0x23、type11=0x22）へ写し、`0xB152B0` の action 行と `0x63B978` の action ハンドラへ流す。HighProcess 状態 `+0x11D` は 0..10 の 11 値で各状態の読み取り・遷移・正規化（0x650030/0x654F10/0x655590/0x655BF0/0x654D00）を整理済み、状態 5 は型 21/23 の内部パッケージ経由のみ。
