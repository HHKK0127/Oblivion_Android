# #284 T1 残点: セーブロード時の Player[+0x1C] と FormID 7 TESNPC の ACBS level 復元

計測日: 2026-12-31。read-only 静的解析 + 既存 .ess 検体の再歩行。リポジトリは未編集。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`、`.text` `0x401000..0xA27C39`）。
対象 ESM: `/mnt/d/re/Oblivion.esm`（既存正典 v1051 の値: FormID 7 ACBS flags=0/level=1/calcMin=1/calcMax=0）。
対象 .ess: `/mnt/c/Users/hiroki.kogarumai/OneDrive - 関東航空計器株式会社/ドキュメント/My Games/Oblivion/Saves/Save 1 - None - Imperial Prison, Level 1, Playing Time 00.01.11.ess`（md5 `fc32efaeb90d26141d3dc4a325ac10e7`、836,742 B。v1024 と同一検体）。

## 0. 前提・手法・注意

- 依頼文にあった `/tmp/opencode/analysis/284_t1_player1c.md`、`/tmp/opencode/analysis/284_t1_calcminmax.md`、`/tmp/opencode/re_probe.py`、`/tmp/opencode/objdump_text.txt` は本セッション環境に存在しなかった。そのため既存正典（worktree `284-t1-canon` の `tmp/re/` と `docs/RE_EXE_REPORT.md`）を読み、EXE は capstone 5.0.7 で直接再逆アセンブルした（補助スクリプト: `/tmp/opencode/analysis/probe.py`）。
- 判定タグ: `[確定(命令)]` = EXE 実命令の再逆アセンブル、`[確定(データ)]` = .ess 実検体の再読取、`[確定(正典)]` = 既存 `tmp/re` 正典の引用、`[部分確定]` / `[推定]` / `[未確認]`。
- `Player` = `[0xB333C4]` の `PlayerCharacter`（vtable `0xA73A0C`、ctor `0x66A740`）。`Player[+0x1C]` は vtable slot `+0x170` の getter `0x4D9B40` (`mov eax,[ecx+0x1C]; ret`) が返す `TESObjectREFR::baseForm`（起動時に `TESNPC*` FormID 7 が入る。`v1051_player_base_level_identity.md:11,28-30`）[確定(正典)+確定(命令)]。
- `TESActorBaseData` は NPC/CREA オブジェクトの `+0x24` に埋め込まれたサブオブジェクト（`v1051:13`。ctor `0x51E560` の `0x51E590 lea edi,[esi+0x24]` / `0x51E595 call 0x467320`、`0x526AA0 mov [esi+0x24],0xA53D6C`）[確定(命令)]。ACBS 16B は `object+0x28` = `TESActorBaseData+4` に生コピーされ、level は `TESActorBaseData+0xE` = `object+0x32`、calcMin/calcMax は `+0x10`/`+0x12`（`v1048:11-12`、`v1051:13,35`、NPC_ ローダ `0x52836D` の `cmp eax,'ACBS'` → `0x528378 push 0x10; lea edx,[esi+0x28]; call 0x450C20`）[確定(正典)+確定(命令)]。

---

## 1. セーブロード時の Player[+0x1C] 再設定経路

### 1.1 結論

- **セーブロード経路に Player[+0x1C] を再設定する命令は無い。** ロードは `FUN_00465860` (`0x465860..0x466AD0`) が行い、この関数内およびロード中に呼ばれる処理に `call 0x6C5420` も `[Player+0x1C]` への直接ストアも無い。`Player[+0x1C]` は起動時に `0x40680E` が入れた FormID 7 `TESNPC*` をそのまま保持する [確定(命令)]。
- ロード末尾 `0x466889` は `FUN_00464440(1)` を呼ぶが、`FUN_00464440` の「全フォーム消去 + Player 再生成」分岐（`0x464479..`、`new(0x804)` + `call 0x66A740` at `0x46453C`）は `byte [0xB33398]+4 != 0` のときだけで、この byte の静的書込は ctor `0x404A3B` と WinMain `0x40F47F` の 2 件がいずれも `0`。通常のロードでは 0 分岐（`0x464689`）に落ち、同分岐は `0x464778` で `cmp eax,[0xB333C4]; je` として **Player を明示的にスキップ**する [確定(命令)]（非 0 を書く経路が存在しないことは [部分確定]）。

### 1.2 `call 0x6C5420` の全 15 件（E8 rel32 全走査）

`.text` 全体の E8 即値走査で `0x6C5420` への call は 15 件（`jmp 0x6C5420` は 0 件）[確定(命令)]。

```text
site        ecx (this) の出所                          用途 / 備考
----------  ------------------------------------------  ------------------------------------------------
0x40680E    [0xB333C4] (Player)                         起動時 Player baseForm 設定 (FormID 7、唯一の無条件 Player 書込)
0x44A86D    ebp = 複製先 REFR? (FUN_44A7D0)             新規/複製オブジェクト
0x44A91B    ebp = new(0x10C) オブジェクト               FUN_44A7D0 系
0x44EBBE    esi = new(0x58) REFR                        FUN_44E720 系
0x460510    eax = cast(0x6078E0 が作った新規 obj)       FUN_4603E0 (ロードの created ref 経路から呼ばれるが対象は新規 obj)
0x46068B    eax = cast(0x60E4F0 が作った新規 obj)       FUN_4603E0 (同上)
0x48E87E    [0xB34428] (Player ではない別シングルトン)  FUN_48E740
0x48E989    [0xB34428] (同上、引数 0 を格納)            FUN_48E740 終端
0x4D4906    esi = 新規オブジェクト                      FUN_4D4790
0x511A5A    esi = 0x4DB260 の結果 (actor 系)            FUN_5118D0 (v1015: opcode 0x1033 Say 系。ロード外)
0x5284FF    [0xB333C4] (Player、条件付き)               NPC_ ローダ末尾 (refID==7 かつ Player vt+0x170()==0 のときだけ)
0x60CCA5    esi = FUN_60C940 の this                    FUN_60C940
0x683125    ebx = 0x46B250(0x46C300 が作った obj)      FUN_6830B0 (v139: Actor へ 0x6C5420)
0x69F347    esi = FUN_69F2B0 の this                    新規オブジェクト
0x69F46C    esi = FUN_69F360 の this                    新規オブジェクト
```

- `[0xB333C4]` を直接 `ecx` に載せるのは `0x40680E` と `0x5284FF` の 2 件のみ [確定(命令)]。
- `0x5284FF` は `0x5284DA cmp dword [esi+0xC],7` / `0x5284E0 mov ecx,[0xB333C4]` / `0x5284EA..F2 call [vt+0x170]` / `0x5284F4 test eax,eax; jne skip` のガード付きで、`Player[+0x1C]` が既に非 0 なら書かない（冪等）[確定(命令)]。
- この NPC_ ローダ `FUN_00527E40` は `call 0x527E40` の E8 caller が 0 件（ESM レコード読込の間接ディスパッチ経由）であり、セーブロードの change レコード処理が直接呼ぶ経路は確認されない [確定(命令)]（間接 caller の全列挙は [未確認]）。

### 1.3 Player 生成・破棄・グローバルストアの全 sites

- `call 0x66A740`（Player ctor 0x804バイト）は E8 走査で 2 件: `0x406793`（起動時）と `0x46453C`（`FUN_00464440` の `+4 != 0` 分岐のみ）[確定(命令)]。
- Player ctor の基底 `0x4D9A70`（TESObjectREFR ctor）は `0x4D9ADF` で `mov dword [esi+0x1C],0` と初期化する。`0x46453C` 経路で新 Player を作っても `+0x1C` は 0 のままで、`FUN_00464440` 内に `call 0x6C5420` は無い [確定(命令)]。
- `0xB333C4` への直接ストアは 3 件: `0x4067A7`（起動時、新 Player）、`0x4497AB`（`FUN_004492E0` 内で旧 Player を破棄して 0 格納）、`0x464554`（`0x46453C` 直後の新 Player 格納）[確定(命令)]。
- `FUN_004492E0`（全フォーム破棄、`0x4492E0`）の call は `0x446880`（`FUN_004446F0`、WinMain teardown の `0x40F511` から）と `0x4644EF`（`FUN_00464440` の `+4 != 0` 分岐）の 2 件だけ [確定(命令)]。

### 1.4 `FUN_00464440(1)` の分岐とロード経路

- ロード関数 `FUN_00465860` は change レコード走査ループの後、`0x466889` で `FUN_00464440(1)` を呼ぶ（事務逆コンパイル `docs/Oblivion_decompiled.c:80470`、実命令 `0x466889: call 0x464440`）[確定(命令)]。
- `FUN_00464440` 冒頭 `0x464469 mov eax,[0xB33398]; 0x46446E mov al,byte [eax+4]; 0x464471 test al,al; 0x464473 je 0x464689`。
  - `byte [0xB33398]+4 == 0` の分岐（`0x464689`〜）: ロード状態のコミット処理。`0x464778 mov eax,[0x46B250 の結果]; 0x464778 cmp eax,[0xB333C4]; 0x46477E je 0x4648B0` で **Player をスキップ**し、`FUN_004492E0` も新 Player 生成も呼ばない [確定(命令)]。
  - `!= 0` の分岐（`0x464479`〜）: `0x4644EF call 0x4492E0`（全フォーム消去）→ `0x46451D/0x46453C` で `new(0x804)` + `call 0x66A740` → `0x464554 mov [0xB333C4],eax`。ただしこの新 Player の `+0x1C` は 0 のままで、直後の WinMain `0x40F3D8..0x40F3EA` は `Player vt+0x170` の戻りをそのまま `0x405CE0` に渡し `[ecx+0x1D4]` を読むため、baseForm=0 ならアクセス違反になる。この分岐が通常経路で実行されることはないと判断できる [確定(命令)、フラグ動的値は [推定]]。
- `byte [0xB33398]+4` の静的書込は、ctor `0x404A00` の `0x404A3B mov byte [esi+4],bl`（bl=0）と WinMain teardown `0x40F47F mov byte [eax+4],0` の 2 件のみ。値 1 を書く命令は `.text` の `mov byte [reg+4],imm` 走査および `[0xB33398]` を引数に渡す関数群の走査では見つからない [確定(命令) / 非 0 書込不在は 部分確定]。

### 1.5 小括

```text
起動: 0x406793 Player ctor → 0x4067A7 [0xB333C4]=Player → 0x4067F4 FUN_46B250(7) → 0x4067FD RTDynamicCast → 0x40680E call 0x6C5420
ロード: 0x466889 FUN_464440(1) → byte[0xB33398+4]==0 分岐 0x464689 → 0x464778 で Player をスキップ → Player は再生成されず +0x1C は起動時のまま
```

---

## 2. FormID 7 TESNPC の ACBS level はセーブから復元されるか

### 2.1 結論

- **仕組みは存在する**: changeFlags の **bit 0x10 (formatter 名 "Base Data")** が立っている NPC_ change レコードでは、TESActorBaseData の 16 バイト ACBS ブロックがセーブに書かれ（`FUN_00467AF0`）、ロード時に `FUN_00467CA0` が同じ 16 バイトを `TESActorBaseData+4` へ memcpy する。level はこのブロックの `+0xE`（= `NPC+0x32`）なので、**bit 0x10 があれば level（および calcMin/calcMax）はセーブから復元される** [確定(命令)]。
- **実 .ess 検体（Level 1、v1024 と同一 md5）の FormID 7 レコードには bit 0x10 が立っていない**: header `07000000 23 28020010 7d 3b00` → formID 7 / type 0x23 (NPC_) / changeFlags `0x10000228`（bit 0x10 = 0）/ version 0x7d / tailSize 59。したがってこの検体のロードでは FormID 7 の ACBS 16B は読まれず、**level は ESM/起動時初期値 1 のまま（新規起動→ロードの通常経路）** [確定(データ)+確定(命令)]。
- 一方、同一検体の他の NPC_ レコード 1679 件は changeFlags `0x21C`（bit 0x10 あり）で、49B tail の `tail[8:24]` に 16B ACBS ブロックを含み、その `+0xA` (= `TESActorBaseData+0xE`) に level らしい値（例: 10）が入っている。bit 0x10 による 16B ACBS 保存・復元は実データでも裏付けられる [確定(データ)+確定(命令)]。
- レベルアップ `FUN_0066C3E0` の `0x66C47B` や script `SetLevel` の `0x50CE09` は `FUN_00467270` を呼び、`FUN_00467270` は `0x4672F0` → `0x46ABF0` → `0x45B670` → `0x452C20` で changeFlags bit 0x10 を立てる。よって **レベルアップ/SetLevel の後に保存したセーブでは FormID 7 に bit 0x10 が付き、16B ACBS（level 含む）が保存・ロード復元されるはず** [確定(命令) の鎖 + [推定]（実セーブ未観測）]。

### 2.2 change レコードのロード枠（既存正典の引用）

- 既存正典 `tmp/re/v1024_save_format.md:116`: 実 .ess 検体の change レコード連鎖は `150364..822976` の 5,527 件、1 件 = `[formID u32][formType u8][changeFlags u32][+9 u8][tailSize u16][tail payload tailSize B]`（12 B + payload）。
- 同 `v1024:136`: ロード `0x465C88` は `push 0xC` の単一 read で 12 B レコードヘッダを読む。`+9` は型分岐に使わず tail ヘッダへ pass-through。
- 同 `v1024:96`: ロードの change レコード処理は `FUN_00465860`（`0x465860`）内で header (`FUN_0045DBC0`) → `FUN_0045D5F0` → change 連鎖の順 [確定(正典)]。
- `FUN_0045DBC0` / `FUN_0045D5F0` はヘッダ専用で、ヘッダ F3 Level u16（version>=0x34、`0x45D6DF` ゲート、`v1024:92`）を読むが、このヘッダ処理に `TESActorBaseData+0xE` や `Player[+0x1C]` を書く命令は無い（`FUN_0045D5F0` 周辺に該当 store なし）[確定(命令)]。

### 2.3 ロード側の実命令チェーン（changeFlags bit 0x10 → 16B ACBS memcpy）

1. `FUN_00465860` の change レコードループ: `0x465C88` で 12B をスタックへ読む。ヘッダの各フィールドは `[esp+0x1C]=formID`（4B）、`[esp+0x20]=formType`（1B）、`[esp+0x21]=changeFlags`（4B）、`[esp+0x25]=+9 byte`（1B）、`[esp+0x26]=tailSize`（2B）[確定(命令)]。
2. `0x466650..0x4666A7`: tail を `0x45BB00` でバッファへ読み、`0x46669A mov edx,[ebx]`（form の primary vtable）→ `0x4666A0 mov edx,[edx+0x54]` → `0x4666A3 push edi`（フィルタ後 flags）→ `0x4666A4 push eax`（`[esp+0x21]` = raw changeFlags）→ `ecx=ebx` → `0x4666A7 call edx` [確定(命令)]。
3. FormID 7 は `TESNPC` なので primary vtable は `0xA53DD4`（ctor `0x526A9A mov [esi],0xA53DD4` / `0x527296`）。`0xA53DD4 + 0x54 = 0x525380`（TESNPC の change data load。`0x523370` が save、`0x525380` が load）。
   - `0x525380`: `0x525386 mov edi,[esp+0xC]`（第1引数 = raw changeFlags）、`0x52538A push eax`（第2引数）、`0x52538B push edi`、`0x52538E call 0x51A6F0`。
   - `0x51A6F0`: 第1引数 raw を `ebx`、第2引数を `edi` に置き、`0x51A7EC push edi; 0x51A7ED push ebx; 0x51A7EE lea ecx,[esi+0x24]; 0x51A7F1 call 0x467CA0`（ecx = `TESActorBaseData*` = オブジェクト+0x24）。
4. `FUN_00467CA0`（TESActorBaseData の change data load）:
   - プロローグ後 `0x467D5A push ebx; 0x467D5B mov bl,[esp+0x28]`（= 第1引数 = raw changeFlags）。
   - `0x467D5F test bl,0x10` / `0x467D62 je 0x467D75`。
   - bit 0x10 が立っていると `0x467D64 push 0x10; 0x467D66 lea ecx,[esi+4]; 0x467D69 push ecx; 0x467D6A mov ecx,[0xB33B00]; 0x467D70 call 0x4534D0`。
   - `0x4534D0` は `_memcpy(param_2, *(void**)([0xB33B00]+0x14), param_3)`（ロードバッファから `esi+4` へ 0x10 バイトコピー、`decompiled.c` FUN_004534d0）[確定(命令)]。
   - 結果: `TESActorBaseData+4..+0x13` の 16B（flags u32 @+4、level s16 @+0xE、calcMin @+0x10、calcMax @+0x12 ほか）が保存値で上書きされる。`FUN_00467CA0` 内で `+0xE` を書く命令はこの memcpy のみ [確定(命令)]。
5. bit 0x10 の意味: formatter `FUN_00453A90` の `0x45821B test dl,0x10; 0x45821E je ...; 0x458272 push 0xA392D4`（文字列 `0xA392D4` = "Base Data"）。既存正典 `tmp/re/v304_ref_change_state_evidence.md:55,195` も formatter の "Base Data" を changeFlags `0x10` に対応させる [確定(命令)+確定(正典)]。

### 2.4 セーブ側の実命令チェーン（対になる保存）

- TESNPC の primary vtable `0xA53DD4` の `+0x4C/+0x50` は `0x521BA0`（サイズ計算）/`0x523370`（change data save、`0x45B9A0` 経由で保存バッファへ書く。`0x45B9A0` はロード中に呼ばれると `"Error: TESSaveLoadGame::SaveGameData() was called while loading."` を出す）[確定(命令)]。
- `0x523370 → 0x51A520 → 0x467AF0`（`0x51A59D lea ecx,[esi+0x24]; 0x51A5A0 call 0x467AF0`）。
- `FUN_00467AF0`: `0x467B47 push ebx; 0x467B48 mov bl,[esp+0x24]`（第1引数 = changeFlags）、`0x467B4C test bl,0x10` / `0x467B4F je 0x467B62`、bit 0x10 なら `0x467B51 push 0x10; 0x467B53 lea ecx,[esi+4]; 0x467B56 push ecx; 0x467B57 mov ecx,[0xB33B00]; 0x467B5D call 0x45B9A0`（`[esi+4]` から 0x10 バイトを保存バッファへ書く）[確定(命令)]。
- したがって save と load は同じ `TESActorBaseData+4` の 16B を bit 0x10 で対称に扱う。

### 2.5 level setter `FUN_00467270` が bit 0x10 を立てる鎖

- `FUN_00467270`（`0x467270`）: `0x467275 mov edx,[ecx]` → `0x467277 mov word [ecx+0xE],ax`（level 書込）→ `0x46727B mov eax,[edx+0x50]` → `0x46727E mov dword [esp+4],0x10` → `0x467286 jmp eax`（`TESActorBaseData` vtable +0x50 を引数 0x10 で tail-call）[確定(命令)]。
- TESNPC の `TESActorBaseData` サブオブジェクト vtable は `0xA53D6C`（`0x526AA0 mov [esi+0x24],0xA53D6C`）。`0xA53D6C + 0x50 = 0x4672F0`。
- `FUN_004672F0`: `__RTDynamicCast(ecx, 0, 0xB05D6C (TESActorBaseData), 0xB02F9C (TESForm), 0)` の戻り `eax` に対し `mov edx,[eax]; mov edx,[edx+0x40]; mov ecx,eax; jmp edx`（`0x46730B..0x467312`）。TESNPC primary vtable `0xA53DD4 + 0x40 = 0x46ABF0` [確定(命令)]。
- `0x46ABF0`: `0x46ABF6 mov ecx,[0xB33B00]`（TESSaveLoadGame）、`0x46ABFC call 0x45B670(form, 0x10)` [確定(命令)]。
- `0x45B670`: ゲート `TLS+0x185 != 0` / `TLS+0x184 == 0` / `DAT_0xB33A98+0xCD4 == 0` / `(form->flags+8 >> 0xE & 1) == 0` のとき `0x452C20(form, 0x10)` を呼ぶ（`0x45B694..0x45B6DB`）。`0x452C20` は formID (`form+0xC`) をキーにフラグエントリを引き `*entry |= 0x10`（`entry[1]==0` のとき）[確定(命令)]。
- `FUN_00467270` の E8 caller は 3 件: `0x50AB6A`（`FUN_0050AB40`、DuplicateNPCStats 系で `0x50AB5E lea ecx,[eax+0x24]`）、`0x50CE09`（`SetLevel` opcode 0x1133、`0x50CE03 add esi,0x24`）、`0x66C47B`（レベルアップ `FUN_0066C3E0`、`0x66C478 add ecx,0x24`）[確定(命令)、`v1051:14-15` と一致]。
- 同型の setter `0x467290`（word[+8]）/`0x4672B0`（word[+0xA]）/`0x4672D0`（word[+0xC]）も同じ `vtable+0x50`（0x4672F0）へ tail-call し bit 0x10 を立てる [確定(命令)]。

### 2.6 TESNPC/TESActorBaseData の level 書込 site 全数（`word [reg+0xE]` / `[reg+0x32]` 走査）

`.text` 全体の 16/32bit store パターン走査と所有関数の確認 [確定(命令)]:

```text
site       関数                     内容
----------  ----------------------  --------------------------------------------------------------
0x467256    0x467240                word[+0xE]=1 (TESActorBaseData 既定初期化相当。vtable 0xA3B654 等の slot0)
0x467277    FUN_00467270            word[+0xE]=arg (setter。直後に vtable+0x50=0x4672F0 で bit 0x10 を立てる)
0x467344    FUN_00467320 (ctor)     word[+0xE]=1 (TESActorBaseData ctor。caller は 0x51E595 のみ)
0x46746E    FUN_004673F0            source word[edi+0xE] を読み、0x467477 で word[esi+0xE] へコピー (CopyFrom 系。caller 0x51D137 / 0x521F13)
0x467D5F..  FUN_00467CA0            上記: flags bit 0x10 で 16B memcpy (0x4534D0) が +4..+0x13 を上書き
0x52836D..  FUN_00527E40 (NPC_ loader)  cmp eax,'ACBS' → 0x528380 call 0x450C20(esi+0x28,0x10) で ESM の ACBS 16B を生コピー (v1051:13)
FUN_0051DD00  CREA loader             v1048:12 が CREA も同じ 16B 生コピーと記載 [確定(正典)]
```

- 走査で見つかった他の `word [reg+0xE]` / `[reg+0x32]` 書込は別構造体（`FUN_0047EA60` の `0x47ED34/0x47EDB4` は変換/行列初期化、`0x50FFDD` は vtable `0xA38FB4` の別オブジェクト生成、`0x51F317`/`0x51F5AF` は `FUN_0051F2D0`/`FUN_0051F570` の別クラス、`0x523E1E` は vtable `0xA539BC` の別クラス等）で TESActorBaseData ではない [確定(命令)]。
- ロード経路で FormID 7 に対して呼ばれ得る level 書込は `0x467CA0` の memcpy のみ。`0x467270` の caller 3 件、`0x4673F0` の caller 2 件、`0x467320` ctor の caller 1 件はいずれも `FUN_00465860` から直接呼ばれない（FUN_00467270/FUN_004673F0/FUN_00467320 の E8 caller を全数確認）[確定(命令)]。

### 2.7 実 .ess 検体の実測（v1024 と同一 md5）

- ファイル: `/mnt/c/Users/hiroki.kogarumai/OneDrive - 関東航空計器株式会社/ドキュメント/My Games/Oblivion/Saves/Save 1 - None - Imperial Prison, Level 1, Playing Time 00.01.11.ess`
- `md5sum` = `fc32efaeb90d26141d3dc4a325ac10e7`（v1024 §0 と一致）、size 836,742 B。
- 既存正典 `v1024:116` の境界で `150364..822976` を 12+tailSize で再歩行: 5,527 件、終端 822,976 に一致 [確定(データ)]。
- **FormID 7 レコード**（file offset `0x25660`）:
  - 12B header hex: `07000000 23 28020010 7d 3b00`
  - formID `0x00000007` / formType `0x23` (NPC_) / changeFlags `0x10000228` / +9 `0x7d` / tailSize `0x003b` = 59
  - `0x10000228` の立っているビット: `0x8`, `0x20`, `0x200`, `0x10000000`。**bit 0x10 は立っていない**。
  - よって `0x467CA0` の `0x467D5F test bl,0x10` は不成立 → ACBS 16B は読まれない。FormID 7 の level はメモリ既存値（新規起動なら ESM ACBS level=1、ctor 0x467344 既定 1）のまま。
  - tail 59B: `28281e1e28283232 0400 5b010000 5c010000 5d010000 5e010000 020009000000000a00000000 05050a050a0a0f050505050505050505050f05050f`。先頭 8B (`28281e1e28283232`) は bit 0x8、続く 18B (`0400` + FormID 4×4B) は bit 0x20、残り 33B は他フラグ成分で、bit 0x10 の 16B ACBS ブロックは含まれない [確定(データ)]。
- **bit 0x10 が立つ通常 NPC_ レコードの例**（FormID `0x00034E71`、file offset `0x25BDA`）:
  - header: `714e0300 23 1c020000 7d 3100` → changeFlags `0x21C`（bit 0x10 あり）/ tail 49B。
  - tail 49B: `432e243436433232 980010007300de0005000a0000000000 7f000000 102d322d3215370606060606060606062310062310`
  - `tail[8:24]` = `98 00 10 00 73 00 de 00 05 00 0a 00 00 00 00 00` が `FUN_00467AF0` の 16B ACBS ブロック。`TESActorBaseData+0xE`（ブロック +0xA）の s16 = `0x000A` = 10、calcMin(+0x10)=0、calcMax(+0x12)=0 [確定(データ)]。
  - 検体内の formType 分布: 0x23(NPC_) 1680 件のうち 1679 件が `0x21C`（bit 0x10 あり）、残り 1 件が FormID 7 の `0x10000228`（bit 0x10 なし）[確定(データ)]。

### 2.8 帰結と注意

- FormID 7 の ACBS level は「セーブから復元される経路は bit 0x10 経由でのみ存在する」。実セーブ検体（Level 1）では bit 0x10 が無いので復元されず、**ロード後も初期値 1 のまま**（新規起動からロードした場合）。
- ただし `FUN_00464440` の 0 分岐は Player/フォームを再作成せず、`FUN_004492E0` も呼ばないため、同一プロセス内で以前に level を書き換えていた場合、bit 0x10 の無いセーブをロードしても FormID 7 の level はメモリ既存値のまま残る可能性がある（ロールバックされない）[推定: ロード前後の in-memory 値の実測が必要]。
- レベルアップ (`0x66C3E0` の `0x66C47B`) / script `SetLevel` (`0x50CE09`) は `0x467270` で bit 0x10 を立てるため、その後に保存したセーブでは FormID 7 の changeFlags に bit 0x10 が付き、16B ACBS（level 含む）が保存されロード時に `0x467CA0` で復元される、というのがコード上の帰結 [確定(命令) の鎖 + [推定]（実セーブ未観測）]。

---

## 3. ポーティングへの示唆（参考）

- 原版の Player レベル加算元（`FUN_004677F0` が PC Level Offset bit7 の NPC/CREA に加算する `Player vt+0x170` → `TESNPC 7` の `+0x32`、`v1048:11,13`）は、セーブ復元を積極的に持ち越すなら「開始時 1、レベルアップ/SetLevel で +0x10 付きの ACBS 16B を保存し、ロード時にその 16B を戻す」モデルになる。
- 実 .ess 検体の Level 1 セーブには FormID 7 の ACBS が入っていないため、原版実機でこの検体をロードしても FormID 7 ACBS は 1 のままになる（新規起動経路）[確定(データ)+確定(命令)]。レベルアップ後セーブでの ACBS 復元は実検体 1 件（Level 1）では未検証 [未確認]。

---

## 4. vNNN 候補 claims 案（新規 6 件・target 単一アドレス）

```yaml
claims:
  - {target: 0x6c5420, status: confirmed, text: "FUN_006C5420 (mov [ecx+0x1C],eax; ret 4) への E8 call は .text 全体で 15 件。ecx=[0xB333C4] (Player) は 0x40680E (起動時 FormID 7 TESNPC*) と 0x5284FF (NPC_ ローダ末尾、[esi+0xC]==7 かつ Player!=0 かつ Player vt+0x170()==0 のときだけ) の 2 件のみ。セーブロード FUN_00465860 (0x465860..0x466AD0) 内に call 0x6C5420 は 0 件、同ロード loop が呼ぶ FUN_004603E0 内の 2 件 (0x460510/0x46068B) は新規生成オブジェクト宛て。Player ctor 0x66A740 の E8 caller は 0x406793 と 0x46453C の 2 件、[0xB333C4] への直接ストアは 0x4067A7/0x4497AB/0x464554 の 3 件。`[確定(命令)]`"}
  - {target: 0x464778, status: confirmed, text: "ロード FUN_00465860 は末尾 0x466889 で FUN_00464440(1) を呼ぶ。FUN_00464440 は byte [0xB33398]+4==0 のとき 0x464689 分岐を実行し、0x464778 の cmp eax,[0xB333C4]; je で Player をスキップする（Player を削除・再生成しない）。Player 再生成 (new(0x804)+call 0x66A740 at 0x46453C) は byte[0xB33398]+4 != 0 の分岐のみで、同分岐は 0x4644EF で FUN_004492E0 (全フォーム消去、0x4497AB で Player 破棄) を呼ぶ。byte[0xB33398]+4 の静的書込は ctor 0x404A3B と WinMain 0x40F47F の 2 件がいずれも 0 (非 0 書込は未発見)。よってセーブロードで Player[+0x1C] は再設定されず、起動 0x40680E の FormID 7 TESNPC* を保持する。`[確定(命令)]` (非0書込不在は [部分確定])"}
  - {target: 0x467ca0, status: confirmed, text: "TESActorBaseData の change data load FUN_00467CA0 は第1引数 changeFlags の bit 0x10 が立つとき (0x467D5F test bl,0x10) 0x467D64-0x467D70 で 0x4534D0(dst=this+4, 0x10) を呼び、16 バイトを TESActorBaseData+4..+0x13 へ memcpy する。この 16B は ACBS ブロックで level s16 は +0xE (= NPC+0x32)、calcMin/calcMax は +0x10/+0x12。ロード loop は 0x4666A7 で TESNPC primary vtable 0xA53DD4 +0x54 = 0x525380 を (arg1=raw changeFlags) 呼び、0x525380 -> 0x51A6F0 -> 0x467CA0 へ raw changeFlags が渡る。bit 0x10 は formatter 0x45821B test dl,0x10 -> 0x458272 'Base Data' (0xA392D4)。したがって FormID 7 の NPC_ change レコードに bit 0x10 があれば ACBS level はセーブから復元される。`[確定(命令)]`"}
  - {target: 0x467af0, status: confirmed, text: "セーブ側 TESActorBaseData change data save FUN_00467AF0 は flags bit 0x10 のとき (0x467B4C test bl,0x10) 0x467B51-0x467B5D で 0x45B9A0(src=this+4, 0x10) を呼び 16 バイト ACBS ブロックを保存バッファへ書く。対で FUN_00467CA0 が同じ 16B を読み戻す。チェーンは 0x523370 (TESNPC change data save, vtable+0x50) -> 0x51A520 -> 0x467AF0、ロードは 0x525380 (vtable+0x54) -> 0x51A6F0 -> 0x467CA0。`[確定(命令)]`"}
  - {target: 0x467270, status: confirmed, text: "FUN_00467270 は word[ecx+0xE]=ax (0x467277) の後、vtable+0x50 (= TESActorBaseData サブオブジェクト vtable 0xA53D6C+0x50 = 0x4672F0) を 0x10 引数で tail-call する (0x46727B..0x467287)。0x4672F0 は __RTDynamicCast(TESActorBaseData TD 0xB05D6C -> TESForm TD 0xB02F9C) の戻りから TESNPC primary vtable 0xA53DD4+0x40 = 0x46ABF0 を jmp し、0x46ABF0 -> 0x45B670(form,0x10) -> 0x452C20(form,0x10) で formID 別 changeFlags に 0x10 を OR する (0x45B670 のゲート: TLS+0x185!=0, TLS+0x184==0, DAT_0B33A98+0xCD4==0, form flags+8 bit14==0)。FUN_00467270 の E8 caller は 0x66C47B (level-up FUN_0066C3E0), 0x50CE09 (SetLevel opcode 0x1133), 0x50AB6A (DuplicateNPCStats)。レベルアップ/SetLevel 後のセーブは FormID 7 に bit 0x10 を付ける。`[確定(命令)]`"}
  - {target: 0x465c88, status: confirmed, text: "実 .ess 検体 (md5 fc32efaeb90d26141d3dc4a325ac10e7) を v1024 の境界 150364..822976 で再歩行 (5,527 件)。FormID 7 レコードは file offset 0x25660、header `07000000 23 28020010 7d 3b00` = type 0x23 NPC_ / changeFlags 0x10000228 (bit 0x10 = 0) / version 0x7d / tail 59B。bit 0x10 が無いのでロード時 0x467CA0 は 16B ACBS を読まず、FormID 7 level は ESM 初期値/メモリ既存値 (新規起動なら 1) のまま。一方 1679 件の NPC_ は changeFlags 0x21C (bit 0x10 あり) で、例 FormID 0x34E71 (offset 0x25BDA, tail 49B) の tail[8:24] に 16B ACBS `980010007300de0005000a0000000000` (level +0xA = 10, calcMin/Max=0) を含む。`[確定(データ+命令)]`"}
```

---

## 5. 未確認・残点

- `byte [0xB33398]+4` に非 0 を書く動的経路（別ポインタ経由のエイリアス等）は静的には見つからないが、実行時メモリの直接観測はしていない [部分確定]。
- レベルアップ/SetLevel 後の実セーブに FormID 7 の changeFlags bit 0x10 が実際に付くかは実セーブ 1 件（Level 1 検体のみ）では未観測 [推定]。
- 同一プロセス内でレベルを上げた後に bit 0x10 の無い古いセーブをロードした場合、FormID 7 level がメモリ既存値のまま残るかは実測未実施 [推定]。
- CREA 側のローダ/セーブ復元の対称性は既存正典 v1048:12 の記載に依拠（CREA の change レコード実例は検体に 0 件）[確定(正典)] / 実データ [未確認]。
- `FUN_0045DBC0`/`FUN_0045D5F0` の全命令の再逆アセンブルは行わず、v1024/v307/v309 の既存正典と該当 store 不在の走査に依拠 [確定(正典)+確定(命令)]。

---

## 6. 参照（file:line）

- `/mnt/d/Oblivion_work/worktrees/284-t1-canon/tmp/re/v1051_player_base_level_identity.md:11-16,28-44`
- `/mnt/d/Oblivion_work/worktrees/284-t1-canon/tmp/re/v1048_acbs_calcminmax_level_ruling.md:11-15,24-40`
- `/mnt/d/Oblivion_work/worktrees/284-t1-canon/tmp/re/v1024_save_format.md:92,96,116,136`
- `/mnt/d/Oblivion_work/worktrees/284-t1-canon/tmp/re/v304_ref_change_state_evidence.md:55,195`
- `/mnt/d/Oblivion_work/worktrees/284-t1-canon/docs/RE_EXE_REPORT.md:2748-2873`（§27）
- `/mnt/d/Oblivion_work/worktrees/284-t1-canon/docs/Oblivion_decompiled.c:75785-75942`（FUN_45fda0）、`:78901-79080`（FUN_464440）、`:79831-80562`（FUN_465860）、`:81526-81680`（FUN_467af0/467ca0）
