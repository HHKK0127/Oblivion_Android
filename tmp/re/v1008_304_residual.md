id: v1008
title: v1008 — #304 残差 2 点: ring 専用枝の高水準意図と 0x41DF40（BaseExtraList+0x10 bit7 = ExtraCannotWear 0x47）の語義
claim: ring 専用枝（0x5F320F..0x5F32EB）は新 item の BMDT bit7/bit6 を見て装着側 L（[esp+0x18]: 1=Left/ExtraWornLeft 0x1C, 0=Right/ExtraWorn 0x1B）を決め、両側装備中なら新 item 側（bit7→左、bit6→右）の旧 ring だけを 0x5F2E70 で解除し、片側のみ装備中なら空き側へ L を反転して装着する（汎用の 0..15 衝突走査・0x45A500 ゲートは丸ごと迂回）。process+0xAC/+0xBC は process+0x4C からの 16×0x10 biped slot 表の entry[6] (RightRing) / entry[7] (LeftRing) の先頭 dword（装備中 TESForm*）。0x41DF40 は TESForm+0x10 ではなく BaseExtraList+0x10 bit7 を読み、ExtraData 型 0x47 = ExtraCannotWear（装備を外せないロック）の presence bit を返す。set は 0x41F370 のみ（新規 ExtraCannotWear は ctor 0x42A050 で生成）、script EquipItem/UnequipItem の Flag 引数と runtime 経路（RemoveItem / bound 系 / セーブ復元）から入り、ESM ARMO の field/subrecord には対応しない（Quest Item は ARMO record header flag 0x400 → TESForm+0x08 flags の別機構）。2 スロット ARMO 0x0004967B / 0x00049673（bit6/7 無し）の衝突解決に ring 枝は影響しない。
status: confirmed
kind: 確定
targets: 0x5F3140, 0x5F31ED, 0x5F320F, 0x5F3223, 0x5F323A, 0x5F3262, 0x5F3280, 0x5F32AC, 0x5F32B6, 0x5F32C0, 0x5F32D6, 0x5F32F0, 0x5F33E3, 0x5F3706, 0x5F376D, 0x5F2E70, 0x485F10, 0x486790, 0x489C30, 0x48A071, 0x48A540, 0x489FB0, 0x41DF40, 0x41F370, 0x41E0A0, 0x41E160, 0x42A050, 0x41F200, 0x45A500, 0xB38A40, 0xB38A30, 0xB06588, 0x4CD4A4
evidence: 確定(命令), 確定(データ), 部分確定
created: 2026-12-19
split: none

# v1008 — #304 残差 2 点（ring 専用枝の意図 / 0x41DF40 の語義）

計測日: 2026-12-19。read-only 解析。`app/` と `rust/` は変更せず、`tmp/re/v1006_304_design.md` も書き換えていない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、PE ImageBase `0x400000`）。
参照: `/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`、`/mnt/d/re/Oblivion.esm`、`tmp/re/v926_biped_slots.md`、`tmp/re/v934_bmdt_census.md`、`tmp/re/v203_esm_alarm_residuals2.md`、`tmp/re/v289_extra_space_bundle.md`、`docs/evidence/armo_diff/02_subrecords.md`、`docs/data/gmst_names.tsv`。
記号: `[確定(命令)]` = 実命令/逆コンパイルで確認、`[確定(データ)]` = ESM 実データ、`[部分確定]`、`[推定]`、`[未確定]`。
E の allowlist (`scripts/data/code_ref_allowlist.txt`、0x56AD60 コメントのみ) は尊重し、app への参照追加は提案しない。

## 0. 判定サマリ

```text
項目                                          判定      根拠
(1) ring 専用枝の分岐と意図                   確定      0x5F31ED..0x5F32EB の実命令 + 0x5F2E70 引数解析
    process+0xAC/+0xBC の正体                  確定      process+0x4C + 6*0x10 / 7*0x10 の entry 先頭 dword
    A/B 2 スロット衝突解決への影響             無し      A/B の BMDT low16 に bit6/7 が無い（0x8004 / 0xA000）
(2) 0x41DF40 の受取オブジェクト               確定      TESForm ではなく BaseExtraList（+0x10 は型 presence bitmap）
    0x41DF40 の語義                            確定      ExtraData 型 0x47 = ExtraCannotWear の有無
    0x41DF40 の ESM ARMO 対応                  無し      全 set 経路が runtime ExtraData。ARMO field 非対応
    （混同候補）Quest Item                     別物      ARMO record header flag 0x400 → TESForm+0x08 flags
停止条件該当有無                               該当なし  bit7 は ExtraCannotWear の一解釈のみ。ring 枝は 1 段内で閉じる
```

## 1. ring 専用枝の分岐条件・通常枝との差分・2 スロットへの影響

### 1.1 入口と分岐条件 [確定(命令)]

`0x5F3140` 入口で item (arg1 = `[esp+0x3c]`)、BipedModel (`0x4691B0` 戻り `edi`)、process (`[esp+0x1c]`)、inventory (`esi`、`0x485E00` 戻り) を取った後の `0x5F31ED` 以降:

```text
5f31ed: 6a 00                 push   0x0
5f31ef: 6a 07                 push   0x7
5f31f1: 8b cf                 mov    ecx,edi
5f31f3: e8 f8 5d e7 ff        call   0x468ff0            ; BMDT bit7 (LeftRing)
5f31f8: 84 c0                 test   al,al
5f31fa: 75 13                 jne    0x5f320f            ; bit7 なら ring 専用枝へ
5f31fc: 6a 00                 push   0x0
5f31fe: 6a 06                 push   0x6
5f3200: 8b cf                 mov    ecx,edi
5f3202: e8 e9 5d e7 ff        call   0x468ff0            ; BMDT bit6 (RightRing)
5f3207: 84 c0                 test   al,al
5f3209: 0f 84 e1 00 00 00     je     0x5f32f0            ; どちらも無ければ generic 枝
5f320f: ...                                          ; ring 専用枝
```

- 分岐条件は「新 item の BMDT low16 に bit7 (0x0080 LeftRing) または bit6 (0x0040 RightRing) が立っているか」。立っていれば ring 専用枝 (`0x5F320F`..`0x5F32EB`) へ入り、`0x5F32F0` の generic 16 スロット衝突ループへは行かない。
- **bit6/7 のいずれかがあれば、他ビットの有無に関係なく generic ループを丸ごと迂回する**。ring 枝の全終端は `0x5F33FD`（型別スイッチ）へ直接跳ぶ。したがって bit6/7 と他スロット bit を併せ持つ複合 BMDT item では、他スロットの generic 衝突解決が行われない [確定(命令)].

### 1.2 ring 専用枝の実命令（左右判定・旧 ring 有無・側の選択） [確定(命令)]

```text
5f320f: 6a 00                 push   0x0
5f3211: 6a 07                 push   0x7
5f3213: 8b cf                 mov    ecx,edi
5f3215: e8 d6 5d e7 ff        call   0x468ff0            ; 再度 bit7
5f321a: 84 c0                 test   al,al
5f321c: 74 05                 je     0x5f3223
5f321e: c6 44 24 18 01        mov    BYTE PTR [esp+0x18],0x1   ; L=1 (Left 希望)
5f3223: 6a 00                 push   0x0
5f3225: 8b ce                 mov    ecx,esi             ; esi = inventory (0x485E00 戻り)
5f3227: c6 44 24 1b 00        mov    BYTE PTR [esp+0x1b],0x0   ; push 後: [元 esp+0x17]=0
5f322c: e8 df 2c e9 ff        call   0x485f10            ; 0x485F10(inv, 0) = ExtraWorn 0x1B の ring 有無
5f3231: 85 c0                 test   eax,eax
5f3233: 74 05                 je     0x5f323a
5f3235: c6 44 24 17 01        mov    BYTE PTR [esp+0x17],0x1   ; Rold=1 (右装備中)
5f323a: 6a 01                 push   0x1
5f323c: 8b ce                 mov    ecx,esi
5f323e: 32 db                 xor    bl,bl
5f3240: e8 cb 2c e9 ff        call   0x485f10            ; 0x485F10(inv, 1) = ExtraWornLeft 0x1C の ring 有無
5f3245: 85 c0                 test   eax,eax
5f3247: 74 02                 je     0x5f324b
5f3249: b3 01                 mov    bl,0x1               ; Lold=1 (左装備中)
5f324b: 8a 4c 24 17           mov    cl,BYTE PTR [esp+0x17]    ; cl = Rold
5f324f: 84 c9                 test   cl,cl
5f3251: 74 6d                 je     0x5f32c0            ; 片側/なし → 側反転枝
5f3253: 84 db                 test   bl,bl
5f3255: 74 69                 je     0x5f32c0
5f3257: 83 7c 24 1c 00        cmp    DWORD PTR [esp+0x1c],0x0  ; process == 0 ?
5f325c: 0f 84 9b 01 00 00     je     0x5f33fd            ; process 無しなら解除せず装着へ
5f3262: 80 7c 24 18 00        cmp    BYTE PTR [esp+0x18],0x0   ; L==1 (Left 希望)?
5f3267: 6a 00                 push   0x0
5f3269: 8b ce                 mov    ecx,esi
5f326b: 74 13                 je     0x5f3280
5f326d: 6a 07                 push   0x7
5f326f: e8 1c 35 e9 ff        call   0x486790            ; 左 ring の装備 entry 取得
5f3274: 8b 4c 24 1c           mov    ecx,DWORD PTR [esp+0x1c]
5f3278: 8b 89 bc 00 00 00     mov    ecx,DWORD PTR [ecx+0xbc] ; process+0xBC = slot7 LeftRing の TESForm*
5f327e: eb 11                 jmp    0x5f3291
5f3280: 6a 06                 push   0x6
5f3282: e8 09 35 e9 ff        call   0x486790            ; 右 ring の装備 entry 取得
5f3287: 8b 54 24 1c           mov    edx,DWORD PTR [esp+0x1c]
5f328b: 8b 8a ac 00 00 00     mov    ecx,DWORD PTR [edx+0xac] ; process+0xAC = slot6 RightRing の TESForm*
5f3291: 33 d2                 xor    edx,edx
5f3293: 85 c0                 test   eax,eax
5f3295: 74 08                 je     0x5f329f
5f3297: 8b 00                 mov    eax,DWORD PTR [eax]         ; 0x486790 戻り +0 = BaseExtraList*
5f3299: 85 c0                 test   eax,eax
5f329b: 74 02                 je     0x5f329f
5f329d: 8b 10                 mov    edx,DWORD PTR [eax]         ; edx = 旧 ring の BaseExtraList*
5f329f: 85 c9                 test   ecx,ecx
5f32a1: 0f 84 56 01 00 00     je     0x5f33fd                    ; slot 表に旧 form が無ければ解除せず装着
5f32a7: 8b 44 24 18           mov    eax,DWORD PTR [esp+0x18]    ; L
5f32ab: 6a 01                 push   0x1
5f32ad: 6a 00                 push   0x0
5f32af: 50                    push   eax                         ; 0x5F2E70 param_5 = L (本体では未使用)
5f32b0: 52                    push   edx                         ; param_4 = 旧 ring の BaseExtraList*
5f32b1: 6a 01                 push   0x1                         ; param_3
5f32b3: 51                    push   ecx                         ; param_2 = 旧 ring の TESForm*
5f32b4: 8b cd                 mov    ecx,ebp                     ; actor
5f32b6: e8 b5 fb ff ff        call   0x5f2e70
5f32bb: e9 3d 01 00 00        jmp    0x5f33fd
5f32c0: 8a 44 24 18           mov    al,BYTE PTR [esp+0x18]      ; al = L
5f32c4: 84 c0                 test   al,al
5f32c6: 74 0e                 je     0x5f32d6
5f32c8: 84 db                 test   bl,bl                       ; Lold?
5f32ca: 74 0a                 je     0x5f32d6
5f32cc: c6 44 24 18 00        mov    BYTE PTR [esp+0x18],0x0      ; Left 希望だが左塞まり → Right へ
5f32d1: e9 27 01 00 00        jmp    0x5f33fd
5f32d6: 84 c9                 test   cl,cl                       ; Rold?
5f32d8: 0f 84 1f 01 00 00     je     0x5f33fd
5f32de: 84 c0                 test   al,al
5f32e0: 0f 85 17 01 00 00     jne    0x5f33fd
5f32e6: c6 44 24 18 01        mov    BYTE PTR [esp+0x18],0x1      ; Right 希望だが右塞まり → Left へ
5f32eb: e9 0d 01 00 00        jmp    0x5f33fd
```

#### bVar12（=[esp+0x18]）の意味と真値表 [確定(命令)]

`v1006` の「左右どちらを解除するか」は半分で、実体は **新 item をどちら側に装着するか（left flag）** である。初期値は新 item の bit7 の有無 (`0x5F321E`、0=Right / 1=Left)。両側装備中ケースではこの値がそのまま「解除する旧 ring の側」かつ「新 ring を着ける側」になる。片側/なしケースでは空き側へ反転し、その値を `0x489C30` の param_6（left flag）へ渡す。`0x489C30` 側では `0x48A07C: call 0x41F370` とは別に、`0x41F200(1, param_6)` で `param_6=1` なら ExtraWornLeft (0x1C)、`0` なら ExtraWorn (0x1B) を新 item に付与する（`0x41F200` の分岐: `0x41F233..0x41F26C` 系、[確定(命令)]）。

```text
Rold  Lold  新 item bit7(L 初期値)  動作                                           最終 L
0     0     bit7 (L=1)              解除なし、そのまま装着                      1 (Left)
0     0     bit6 (L=0)              解除なし、そのまま装着                      0 (Right)
1     0     bit7 (L=1)              解除なし、空いている Left に装着            1 (Left)
1     0     bit6 (L=0)              解除なし、空いている Left へ反転して装着    1 (Left)  ← 0x5F32E6
0     1     bit7 (L=1)              解除なし、空いている Right へ反転して装着   0 (Right) ← 0x5F32CC
0     1     bit6 (L=0)              解除なし、空いている Right に装着           0 (Right)
1     1     bit7 (L=1)              旧 Left ring を 0x5F2E70 で解除→Left に装着 1 (Left)  ← 0x5F326D/0x5F3278
1     1     bit6 (L=0)              旧 Right ring を 0x5F2E70 で解除→Right に装着 0 (Right) ← 0x5F3280/0x5F328B
```

- `Rold`/`Lold` は `0x485F10(inv, 0/1)` の非零判定。`0x485F10` は inventory 内の ARMO/CLOT で BMDT bit6/7 を持ち、指定 ExtraData（`param_2==0` なら 0x1B ExtraWorn、`!=0` なら 0x1C ExtraWornLeft）を持つ entry を返す [確定(命令/逆コンパイル)]。ExtraWorn=右 (slot6 RightRing)、ExtraWornLeft=左 (slot7 LeftRing) の対応は `0x486790` の case6 (`0x41DF10(1)==0` 要求) / case7 (`0x41DF10(1)!=0` 要求) と `0x41F200` の 0x1B/0x1C 分岐で裏取り [確定(命令)]。
- `0x486790` 戻り値（0xC byte 構造体）: `+0` は BaseExtraList* の先頭ノードを持つリストヘッド（`0x486974: mov ecx,[esi]` → `0x446CB0` で BaseExtraList* を挿入、`0x5F3297..0x5F329D` で `**ret` を BaseExtraList* として取り出す）、`+4` = count（`0x48697C: call 0x41E860` = ExtraCount 0x2A）、`+8` = item TESForm*（`0x486952`）。[確定(命令)]
- 両側装備中でも `process==0` (`0x5F3257`) または側の slot form が 0 (`0x5F329F`) なら `0x5F2E70` を呼ばずに `0x5F33FD` へ進む（装着処理は続行）[確定(命令)]。
- 両側装備中ケースの `0x5F2E70` は戻り値 `al` を検査せず `0x5F32BB: jmp 0x5F33FD` で装着へ進む。旧 ring が ExtraCannotWear の場合、`0x5F2E70` 内部の `0x41DF40` ガード（§2）で解除が拒否され `sCantUnequipGeneric` を出して 0 を返しても、ring 枝はそのまま新 ring の装着へ進む [確定(命令)]。
- `0x5F2E70` の 5 番目のスタック引数（`0x5F32AF` で push した L）は、`0x5F2E70` 本体で読まれる命令が無い（`mov ebp,[esp+0x1c]` = param_4、`[esp+0x20]` は param_3、`[esp+0x2c]` は param_6 経由、`[esp+0x24]` は push edi 後で local の leftWorn）[確定(命令)]。旧 ring の左右は `0x5F2E70` が param_4 の BaseExtraList* に対し `0x41DF10(1)` を呼んで決める。

#### process+0xAC / process+0xBC の高水準フィールド名 [確定(命令)]

- `process+0x4C` から 16 エントリ × `0x10` の biped slot 表（generic ループの `0x5F3315: add ebx,0x4c` / `0x5F33C5: add ebx,0x10` / `0x5F331C: mov [esp+0x28],0x10` で裏取り、`v1006` §1.4）。
- `0x4C + 6*0x10 = 0xAC`、`0x4C + 7*0x10 = 0xBC`。各 entry の先頭 dword は装備中 TESForm*（generic 側 `0x5F3324: mov edi,[ebx]` → `0x5F3335: call 0x9832E6` RTTI cast）。
- よって名前は **`process->bipedSlot[6].form`（RightRing, bit6）** と **`process->bipedSlot[7].form`（LeftRing, bit7）**。ring 枝は新 item の bit7 なら `[process+0xBC]`（左）、bit6 なら `[process+0xAC]`（右）を `0x5F2E70` の解除対象 TESForm* に使う [確定(命令)]。

### 1.3 通常枝（generic）との差分 [確定(命令)]

```text
観点              generic 枝 (0x5F32F0..0x5F33E3)                  ring 枝 (0x5F320F..0x5F32EB)
入口              BMDT bit7=0 かつ bit6=0                           BMDT bit7!=0 または bit6!=0
衝突走査          新 item の bit 0..15 昇順 (0x5F3301/0x5F33D3)     走査なし（inventory の 0x1B/0x1C 有無のみ）
対象テーブル      process+0x4C の 16 entry (0x5F3315)               process+0xAC/+0xBC の 2 entry のみ
旧 item 解除      各衝突 slot ごとに 0x5F2E70 (0x5F33A8)            両側装備中のみ 1 回 0x5F2E70 (0x5F32B6)
旧 item 判定      0x486790(slot) + 0x41DF40 sticky (0x5F3383)        0x485F10(0/1) + 0x486790(6/7)
sticky/中断       0x41DF40 真で [esp+0x17]=1、以後解除 skip、        sticky なし。0x45A500 終了ゲートなし。
                  終了後に 0x45A500 偽なら 0x5F3706 で abort(return 0) 0x5F2E70 戻り値も未検査
装着側 L          L=0 固定 (ExtraWorn 0x1B)                         bVar12 (1=ExtraWornLeft 0x1C / 0=ExtraWorn)
後続              0x5F33FD 型別スイッチ → 0x489C30                  同じ 0x5F33FD 型別スイッチ → 0x489C30
```

- generic 枝の終了ゲート: `0x5F33E3: cmp BYTE PTR [esp+0x17],0` → 真なら `0x5F33EA: mov ecx,[0xB33B00]` / `0x5F33F0: call 0x45A500` / `0x5F33F7: je 0x5F3706` → `0x5F3706: xor al,al`（return 0）。ring 枝は `0x5F33FD` へ直接跳ぶためこのゲートを通らない [確定(命令)]。
- ring 枝では `0x5F31DE` で初期化された `[esp+0x17]` を Rold フラグとして上書きするだけで、sticky 判定には使わない [確定(命令)]。

### 1.4 2 スロット衝突解決への影響（明示）

- **#304 受入対象の 2 スロット ARMO A/B には影響しない** [確定(データ/命令)]。`v934_bmdt_census.md:158-159` の実データ: A `0x0004967B` BMDT low16 = `0x8004`（bit2 UpperBody + bit15 Tail）、B `0x00049673` low16 = `0xA000`（bit13 Shield + bit15 Tail）。どちらも bit6/7 が 0 なので `0x5F31ED..0x5F3209` の両テストが落ち、generic 枝 (`0x5F32F0`) のみが走る。2 個の排他条件・Tail 共有時の旧 item 全 slot 解除・`0x489C30` 装着は v1006 §1.4 の generic 経路のまま。
- **影響するのは bit6/7 を 1 つでも持つ item** [確定(命令)]。ring 枝は generic ループを完全に置き換えるため、bit6/7 と他スロット bit（例: bit2/bit13/bit15）を併せ持つ複合 BMDT item では、他ビットの衝突旧 item を generic の 16-entry 走査で解除しない。また ring 同士は BMDT bit が同じでも、片側装備中なら反対側へ反転して 2 個同時装備できる（app の `EquipmentManager` の単純 mask 交差判定とは挙動が異なる）。[確定(命令/ソース)]（app 側は v1006 §2.2 の既読範囲）

## 2. 0x41DF40（BaseExtraList+0x10 bit7 = ExtraCannotWear 0x47）の語義

### 2.1 前提の訂正: 受取オブジェクトは TESForm ではなく BaseExtraList [確定(命令)]

```text
41df40: 8a 41 10              mov    al,BYTE PTR [ecx+0x10]
41df43: c0 e8 07              shr    al,0x7
41df46: c3                    ret
```

- `0x41DF40` は `[ecx+0x10]` bit7 を返すだけだが、`ecx` は **BaseExtraList（ExtraDataList 基底）** である。`v1006` の「item form +0x10 bit7」は受取オブジェクトの同定誤り。
- 根拠 1: 同じ `+0x0B` bit3/bit4 を読む `0x41DF10`（`movzx`/`and 0x18`）は `0x486790` が返す装備 entry の BaseExtraList* に対して呼ばれ、`0x41F200` の ExtraWorn (0x1B) / ExtraWornLeft (0x1C) 付与の presence 判定と一致する（§1.2）。
- 根拠 2: `0x41F370`（ExtraCannotWear setter）は `0x41F393: movzx ecx,BYTE PTR [esi+0x10]` / `0x41F399: test cl,cl` / `0x41F39B: jns` で同じ bit7 を見て、ExtraData 型 `0x47` を `0x41E0A0`（BaseExtraList::AddExtra）で追加、`0x41E160(0x47)` で削除する [確定(命令)]。
- 根拠 3: `0x41E0A0` の presence bitmap 更新式: `0x41E0DD: movzx ecx,BYTE PTR [ecx+0x4]`（ExtraData type）、`0x41E0E1: shr eax,0x3`、`0x41E0E6: cmp eax,0xc`、`0x41E0F8: mov dl,0x1`、`0x41E0FA: shl dl,cl`、`0x41E0FC: or BYTE PTR [eax+esi*1+0x8],dl`。type `0x47` では `eax=0x47>>3=8`、`cl=0x47&7=7` なので **`[esi+0x10] |= 0x80`**（`[esi+0x8+8]`）に一致 [確定(命令)]。
- 根拠 4（TESForm+0x10 の実体）: `0x46C460`（TESForm 基底 ctor）は `mov DWORD PTR [esi+0x10],0` / `[esi+0x14]=0` と初期化し、`0x46B6C0`（所有ファイル登録）は `[param_1+0x10]` をリストヘッドとして `0x446CB0` でファイルを挿入する。TESForm+0x10 は flags バイトではない（flags は `+0x08`、FormID は `+0x0C`、`v135`/`v289` の TESForm レイアウトと整合）[確定(命令)]。

### 2.2 set 箇所（bit7 を 1 にする経路） [確定(命令)]

bit7 を直接立てる `or BYTE PTR [reg+0x10],0x80` は `.text` に存在しない。唯一の経路は ExtraData 型 `0x47` の生成 → `0x41E0A0` の bitmap 更新:

```text
42a050: 8b c1                 mov    eax,ecx
42a052: c6 40 04 47           mov    BYTE PTR [eax+0x4],0x47   ; ExtraData type = 0x47
42a056: c7 40 08 00 00 00 00  mov    DWORD PTR [eax+0x8],0
42a05d: c7 00 cc 58 a3 00     mov    DWORD PTR [eax],0xa358cc  ; vft ExtraCannotWear
42a063: c3                    ret
```

- `0x42A050` の `call` は `.text` 全体で **0x41F3C6 の 1 箇所のみ**（`rg "call   0x42a050"` = 1 件）。
- `0x41F370`（BaseExtraList*, bool）の実命令:
  - `0x41F393: 0f b6 4e 10 movzx ecx,BYTE PTR [esi+0x10]`、`0x41F399: 84 c9 test cl,cl`、`0x41F39D: b0 01 mov al,1`（bit7 を sign で判定）
  - set: `0x41F3A6: test al,al` が 0 のとき `0x41F3AA..0x41F3C6` で `new(0xC)` → `0x42A050` ctor → `0x41E0A0(AddExtra)`（`0x41F3DA: call 0x41E0A0`）
  - clear: `0x41F3F2: test al,al` が真のとき `0x41F3F6: 6a 47 push 0x47` → `0x41F3FA: call 0x41E160`（RemoveExtra）
- `0x41F370` の `call` は全 13 箇所（すべて `push` の即値/ローカルから bool 供給）:

```text
call site  func       push 値              文脈
0x4270CA   FUN_00426A90 1                   ExtraDataList 復元系（switch case 0x47、param_1&0x20、v203 の extra ロード系）
0x4287D1   FUN_004282A0 1                   ExtraDataList 復元系（switch case 0x47） [部分確定: セーブ/ロード系]
0x487724   FUN_004876C0 0                   inventory walk: 0x41DF50 (ExtraBoundArmor 0x50) を持つ item を除去する経路
0x48A07C   FUN_00489C30 param_7 (edx)        装備確定: 0x5F3140 の arg4（EquipItem の Flag 引数由来）
0x513999   FUN_00513810 0                   RemoveItem script handler (opcode 0x1052)
0x51647B   FUN_005162B0 local_18 (edx)      EquipItem script handler: 既に装備中の item に Flag を反映
0x5165BB   FUN_005164C0 ebx                 UnequipItem script handler
0x5166E4   FUN_005164C0 edx                 UnequipItem script handler
0x516773   FUN_005164C0 ecx                 UnequipItem script handler
0x690D8A   FUN_00690AF0 1                   bound 系装備処理（0x41F2F0 ExtraBoundArmor 0x50 と併用）
0x690FD2   FUN_00690AF0 1                   同上
0x69199C   FUN_006918B0 1                   bound 系装備処理（同上）
0x691A3E   FUN_006918B0 1                   同上
```

- `EquipItem 0x5162B0` / `UnequipItem 0x5164C0` はいずれも script function（`EquipItem` opcode 0x10EE / `UnequipItem` opcode 0x10EF、argcount 2 = `ObjectID`, `Flag`、`v1006` §1.1）。`Flag != 0` は装備した item を「外せない」状態にする（`0x489C30` の param_7 → `0x41F370(param_7)`）[確定(命令/既存 v1006)]。
- `0x489C30` 内 `0x48A071..0x48A07C`: `0x48A075: mov edx,[esp+0x44]`（param_7）を `ecx=esi`（新 item の BaseExtraList*）へ渡して `0x41F370` を呼ぶ。`esi` は新 item の inventory entry の BaseExtraList* [確定(命令)]。
- 失敗時のメッセージ: `0x5F2EAD: mov eax,ds:0xb38a40`（GMST `sCantUnequipGeneric` = "You cannot unequip this item."、`docs/data/gmst_names.tsv:1327`）。`0xB38568` の `sDropQuestItemWarning`（"You cannot remove Quest Items from your Inventory."）ではない [確定(命令/データ)]。

### 2.3 test 箇所（0x41DF40 の全 26 call site） [確定(命令/逆コンパイル)]

```text
call site  func      文脈（0x41DF40 = ExtraCannotWear 有無の真偽）
0x4193C3   FUN_00419350 装備/使用可否 pred（param_2=extraList が非0 かつ CannotWear → 0 返却）
0x41943B   FUN_00419350 同上（WEAP/AMMO 分岐側）
0x48564A   FUN_004854F0 inventory/所持系 pred（条件付きで false）
0x485FFB   FUN_00485FA0 装備中 item 走査（0x41DF10(0)=worn でない項目の CannotWear を検査）
0x486071   FUN_00486030 装備解除 walk（param_2!=0 のとき CannotWear を除外）
0x4898B8   FUN_00489820 容器/インベントリ移動系（CannotWear なら別経路）
0x489F6A   FUN_00489C30 装備確定: `param_5==0 || 0x41DF40` で分岐
0x48A5C8   FUN_0048A540 worn extra 解除 helper: CannotWear かつ `actor->vtable+0x198(0)==0`（IsDead 偽）→ *param_2=0 で拒否
0x48B69F   FUN_0048B660 Torch slot (0x486790(0xe,0)) 差替え: CannotWear なら旧 torch を返す
0x48B9F8   FUN_0048B9C0 Quiver slot (0x486790(0xc,0)) 差替え: 同上
0x48BE08   FUN_0048BDA0 武器/弾薬系の装備解決
0x48C8AA   FUN_0048C870 slot 差替え候補取得（0x486790(param_3,0)）
0x48D147   FUN_0048D110 slot 差替え候補取得系
0x5ABA41   FUN_005AB980 所持品 UI 系: CannotWear && worn で `sCantRemoveWornItem` (0xB38560) 系分岐
0x5AC068   FUN_005ABBC0 所持品メニュー操作（InventoryMenu、RE_EXE_REPORT 0x5ABBC0）
0x5AC241   FUN_005ABBC0 同上
0x5D1320   FUN_005D1080 SigilStoneMenu/AlchemyMenu 系 item 操作
0x5D1428   FUN_005D1080 同上
0x5D2552   FUN_005D22C0 RepairMenu 系 item 操作
0x5F2E84   FUN_005F2E70 unequip 本体: CannotWear かつ `actor->vtable+0x198(0)==0`（IsDead 偽）なら `sCantUnequipGeneric` 出して return 0
0x5F3383   FUN_005F3140 generic 衝突 loop: 衝突旧 item が CannotWear なら sticky [esp+0x17]=1（以後解除 skip、終了時 0x45A500 ゲート）
0x5F3466   FUN_005F3140 ARMO 盾 (bit13) 差替え: 旧 shield が CannotWear なら sticky 判定
0x5F36C8   FUN_005F3140 WEAP 差替え: 旧 weapon が CannotWear なら sticky 判定
0x5F5D36   FUN_005F5D10 盾再装着/表示更新: CannotWear なら skip
0x5F5F1F   FUN_005F5D10 武器再装着/表示更新: CannotWear なら skip
0x5FAF80   FUN_005FAEA0 装備前チェック: CannotWear かつ flag==0 で `sCantEquipGeneric` (0xB38A30)
```

- 重要ゲートは 3 種: (a) unequip 拒否 `0x5F2E84` / `0x48A5C8`（`vtable+0x198(0)` = IsDead。`b14_slot_method_map.md:85` で Actor/REFR の `0x198` = IsDead、`0x4D7DD0`/`0x5E33B0`）→ 生存中の CannotWear item は外せないが、死亡時は解除可能 [確定(命令/既存)]。(b) equip 衝突時の sticky + `0x45A500` 中断 (`0x5F3383` → `0x5F33E3..0x5F3706`) [確定(命令)]。(c) UI/所持品操作での除外（`0x5D1080` 等）[部分確定: 画面操作の細部は未追跡]。

### 2.4 語義（ゲーム上の意味） [確定(命令)]

- **ExtraCannotWear (ExtraData type 0x47) = その item インスタンスを装備中に「外せない/取り外せない」ロック状態**。`0x42A050` の vtable `0xA358CC` は `.?AVExtraCannotWear@@`（`b07_vtable_index.md:862` / `v289_extra_space_bundle.md:226` の型表 0x47）。`0x41DF40` は `BaseExtraList::HasExtra(0x47)` のインライン化相当。
- 設定源は runtime: script `EquipItem item flag` / `UnequipItem item flag` の `Flag` 引数（`0x5162B0`/`0x5164C0` → `0x5F3140` → `0x489C30` → `0x41F370`）、`RemoveItem`/bound 装備処理、ExtraDataList のセーブ復元。装備時には `0x489C30` が `0x41F200(1,leftFlag)` で付ける ExtraWorn 0x1B / ExtraWornLeft 0x1C と対になり、外せない装備を表現する [確定(命令)]。
- 旧 v1006 の「Quest Item 等」の推定は **否**: Quest Item 警告 (`sDropQuestItemWarning` 0xB38568) は別 GMST・別経路で、CannotWear の失敗メッセージは `sCantUnequipGeneric` 0xB38A40 / `sCantEquipGeneric` 0xB38A30 [確定(命令/データ)]。

### 2.5 ESM ARMO との対応（ESM 側フィールドとの突き合わせ）

- **0x41DF40 の bit7 / ExtraCannotWear 0x47 に対応する ARMO の ESM field・subrecord は存在しない** [確定(命令)(negative)]。
  - 生成経路は `0x42A050` ctor が `.text` で `0x41F3C6` の 1 箇所のみ、その `0x41F370` の caller 13 箇所はすべて runtime（script ハンドラ・所持品/装備処理・bound 処理・ExtraDataList 復元）で、ESM loader (`FUN_00451210` 系の form 構築) からの呼出は無い [確定(命令)]。
  - ARMO の subrecord は `EDID/FULL/SCRI/ENAM/ANAM/BMDT/MODL/MOD2/MOD3/MOD4/MODB/MO2B/MO3B/MO4B/MODT/MO2T/MO3T/MO4T/ICON/ICO2/DATA`（`docs/evidence/armo_diff/02_subrecords.md`、DATA 14B = armor/100 u16 + value u32 + health u32 + weight float）で、いずれも ExtraCannotWear を設定しない [確定(データ)]。
- **混同しやすい別機構: ARMO Quest Item** [確定(命令/データ)]:
  - ESM の ARMO record header flags は実測 996 件中 `0x0` 973 / `0x400` 23（`v934_bmdt_census.md:13`、`docs/evidence/armo_diff/02_subrecords.md`）。`0x400` = CS の Quest Item（例: `0x001FECF TiberSeptimCuirass`、`0x0014673 BloodwormHelm01`、`0x00150BA MG10ElvenHelmet`、`0x003C803 MQ15Bracers`、`0x006E2E1 FGD03BlackwoodShield`、`MS27*` Ayleid Crown 等）。
  - この record header flags は loader `FUN_00451210` で **TESForm+0x08 flags** に書かれる（`v135_tree_residuals.md:31`: `form+8 = [TESFile+0x244]`、`form+4 = formType`）。TESForm flags の 0x400 setter は `0x46AA87: 81 49 08 00 04 00 00 or DWORD PTR [ecx+0x8],0x400`、その clear は `0x46AA90: and DWORD PTR [ecx+0x8],0xfffffbff`。テスト例は `0x4CD4A4: f7 45 08 00 04 00 00 test DWORD PTR [ebp+0x8],0x400`（UI/所持品ドロップ系の Quest Item 保護経路）[確定(命令)]。
  - したがって ESM 側で「Quest Item」に対応するのは **ARMO record header flag 0x400 → TESForm+0x08 bit10** であり、BaseExtraList+0x10 bit7 (ExtraCannotWear 0x47) とは別物 [確定(命令)]。

## 3. 未確定・部分確定

- [部分確定] `FUN_00426A90` / `FUN_004282A0`（0x4270CA / 0x4287D1 の `0x41F370(1)` caller）の高水準名（セーブロード時の ExtraDataList 復元）は、switch case 0x47 と extra 型定数列（v203）からの分類で、直接的関数名は未確定。
- [部分確定] `FUN_00690AF0` / `FUN_006918B0` の高水準名（bound 武器/防具の装着・解除処理と推定）は、`0x41F2F0`（ExtraBoundArmor 0x50）併用と 0x41F370(1) からの推定。命令上の ExtraCannotWear 設定は確定。
- [部分確定] UI/所持品系 4 関数（0x5AB980/0x5ABB0/0x5D1080/0x5D22C0）の個別画面名・操作は RE_EXE_REPORT のメニュー帰属に依拠。0x41DF40 の test 自体は確定。
- [部分確定] `0x5F2E70` の param_5（ring 枝から push される L）が未使用であることは静的解析（スロットの読取命令なし）で確定だが、呼出し側が意図的に渡している理由（旧仕様の残り）は未確定。
- [部分確定] `0x41F370` の `0x41E0A0` 追加・`0x41E160(0x47)` 削除の bitmap 一致は命令式で確定。セーブ復元側が `0x41F370` を経由する以外の直書き bitmap 経路はこの 13 caller + `0x42A050` 1 caller の全数走査で否定。
- [未確定] ring 枝で旧 ring の解除が `0x41DF40` ガードで拒否された場合（戻り値 0 を無視して新 ring 装着へ進む）のゲーム上の最終状態（process slot 表と ExtraWorn の整合）は実機未確認。

## 4. 停止条件

- **bit7 の語義が複数解釈で割れる**: 該当なし（ExtraCannotWear 0x47 の一解釈で閉じた。Quest Item は TESForm+0x08 bit10 の別機構と切分け済み）。
- **ring 枝が 3 段以上先で追えなくなる**: 該当なし（`0x5F3140` 内で完結。`0x5F2E70`・`0x485F10`・`0x486790`・`0x489C30` の 1 段下まで実命令で確認）。
