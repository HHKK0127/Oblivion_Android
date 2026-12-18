id: v931
title: v931 — ACHR 未読 8 サブレコードの exe 消費先（Lane U）
claim: exe のクラス再構築: ACHR の constructor 0x60e4f0 は 60e504: c7 06 9c fc a6 00 mov DWORD PTR [esi],0xa6fc9c、60e51f: c6 46 04 32 mov BYTE PTR [esi+0x4],0x32。ACHR の vtable 
status: confirmed
kind: 確定
targets: 0x450c20, 0x4d9d00, 0x41e210, 0x4259e0, 0x44fea0, 0x4510e0, 0x4da017, 0x00023763, 0x41e0a0, 0x420100, 0x425d62, 0x426251
evidence: 確定(命令), 確定(データ), 部分確定, 推測
created: 2026-12-16
split: none
claims:
  - {target: 0x60e4f0, status: hypothesis, text: "- exe のクラス再構築: ACHR の constructor 0x60e4f0 は `60e504: c7 06 9c fc a6 00 mov DWORD PTR [esi],0xa6fc9c`、`60e51f: c6 46 04 32 mov BYTE PTR [esi+0x4],0x32`。ACHR の vtable 0xa6fc9c のスロット +0x1c は `0x4d9d00`（`0xa6fcb8`）。REFR（vtable 0xa46c44、type 0x31）と ACRE（vtable 0xa710f4、type 0x33）の +0x1c も同じ `0x4d9d00`。したがって 0x4d9d00 が参照系レコード共通のローダ（ログ文字列も `0xa46de8` = `TESObjectREFR::Load abnormally terminated.\\n\\n`）で、ACHR もこの関数で読まれる [確定(命令)]。"}
  - {target: 0x4d9d00, status: hypothesis, text: "- ローダ 0x4d9d00 は `4d9d82: call 0x4510b0` でタグを取得し、タグ一致時 `4da017: push esi / 4da018: push ebx / 4da019: lea ecx,[esi+0x44] / 4da01c: call 0x4259e0` で ExtraDataList(オブジェクト +0x44) の共通サブレコード処理 0x4259e0 を呼ぶ。0x4259e0 は ExtraDataList の linked list に ExtraData（型 byte はオブジェクト +4、`0x41e210` で既存検索、`0x41e0a0` で追加、既定値/実値は +0xc 以降）を付ける [確定(命令)]。"}
  - {target: 0x4259e0, status: hypothesis, text: "- `0x4259e0` の呼び出し元は `0x4cd928`（CELL ローダ 0x4cd600 内）と `0x4da01c`（0x4d9d00 内）の 2 箇所。ACHR/REFR/ACRE 用は `0x4da01c` [確定(命令)]。"}
  - {target: 0x4d9d00, status: hypothesis, text: "- 参照系ローダ 0x4d9d00 のタグ比較ツリー（抜粋、原文）:"}
  - {target: 0x4510b0, status: hypothesis, text: "4d9d82: e8 29 73 f7 ff        call   0x4510b0          ; 現タグ取得"}
  - {target: 0x43524d58, status: hypothesis, text: "4d9e29: 3d 58 4d 52 43        cmp    eax,0x43524d58    ; XMRC"}
  - {target: 0x4da006, status: hypothesis, text: "4d9e2e: e9 d3 01 00 00        jmp    0x4da006          ; je 0x4da017 (ZF=equal で 0x4da017)"}
  - {target: 0x444f4c58, status: hypothesis, text: "4d9e33: 3d 58 4c 4f 44        cmp    eax,0x444f4c58    ; XLOD"}
  - {target: 0x4da017, status: hypothesis, text: "4d9e3a: 0f 84 d7 01 00 00     je     0x4da017"}
  - {target: 0x44475258, status: hypothesis, text: "4d9e40: 3d 58 52 47 44        cmp    eax,0x44475258    ; XRGD"}
  - {target: 0x4da017, status: hypothesis, text: "4d9e45: 0f 84 cc 01 00 00     je     0x4da017"}
  - {target: 0x44494445, status: hypothesis, text: "4d9e4b: 3d 45 44 49 44        cmp    eax,0x44494445    ; EDID"}
  - {target: 0x4da008, status: hypothesis, text: "4d9e50: 0f 85 b2 01 00 00     jne    0x4da008"}
  - {target: 0x454d414e, status: hypothesis, text: "4d9e84: 3d 4e 41 4d 45        cmp    eax,0x454d414e    ; NAME"}
  - {target: 0x41544144, status: hypothesis, text: "4d9dcb: 3d 44 41 54 41        cmp    eax,0x41544144    ; DATA"}
  - {target: 0x49435058, status: hypothesis, text: "4d9f0a: 3d 58 50 43 49        cmp    eax,0x49435058    ; XPCI"}
  - {target: 0x4da017, status: hypothesis, text: "4d9f11: 0f 84 00 01 00 00     je     0x4da017"}
  - {target: 0x4c435358, status: hypothesis, text: "4d9f36: 3d 58 53 43 4c        cmp    eax,0x4c435358    ; XSCL"}
  - {target: 0x4d9f52, status: hypothesis, text: "4d9f3b: 74 15                 je     0x4d9f52"}
  - {target: 0x50534558, status: hypothesis, text: "4d9f62: 3d 58 45 53 50        cmp    eax,0x50534558    ; XESP"}
  - {target: 0x4da017, status: hypothesis, text: "4d9f69: 0f 84 a8 00 00 00     je     0x4da017"}
  - {target: 0x53524858, status: hypothesis, text: "4d9fe5: 3d 58 48 52 53        cmp    eax,0x53524858    ; XHRS"}
  - {target: 0x4da006, status: hypothesis, text: "4d9fea: eb 1a                 jmp    0x4da006"}
  - {target: 0x4da017, status: hypothesis, text: "4da006: 74 0f                 je     0x4da017"}
  - {target: 0xa46de8, status: hypothesis, text: "4da008: 68 e8 6d a4 00        push   0xa46de8          ; \"TESObjectREFR::Load abnormally terminated.\\n\\n\""}
  - {target: 0x4a7a60, status: hypothesis, text: "4da00d: e8 4e da fc ff        call   0x4a7a60"}
  - {target: 0x44, status: hypothesis, text: "4da019: 8d 4e 44              lea    ecx,[esi+0x44]"}
  - {target: 0x4259e0, status: hypothesis, text: "4da01c: e8 bf b9 f4 ff        call   0x4259e0"}
  - {target: 0x44fea0, status: hypothesis, text: "4da023: e8 78 5e f7 ff        call   0x44fea0          ; 次サブレコードへ前進"}
  - {target: 0x4d9d00, status: hypothesis, text: "- 0x4d9d00〜0x4da09b に FULL の即値 `0x4c4c5546` を比較する命令は 0 件。ACHR/REFR ローダ f2 自身は FULL を処理しない [確定(命令)]。"}
  - {target: 0x4d9d00, status: hypothesis, text: "tag  payload(ACHR実測)  ローダ 0x4d9d00 内            共通処理 0x4259e0 / 実体        格納先・下流"}
  - {target: 0x44494445, status: hypothesis, text: "EDID var(2..40B,1480)   4d9e4b cmp 0x44494445         （なし。f2 が直接処理）           4d9e6b 0x450c20 で読込→vtable+0xd8=0x6fdff0"}
  - {target: 0x450c20, status: hypothesis, text: "4d9e6b call 0x450c20                                            (0x6fdff0: mov al,1; ret 4) で破棄"}
  - {target: 0x50534558, status: hypothesis, text: "XESP 8B(358)            4d9f62 cmp 0x50534558→4da017  425fc8 cmp→4260c6 で 8B 読込        Extra 0x3f(+0x14): +0xc=parent FormID, +0x10 byte=flags"}
  - {target: 0x450c20, status: hypothesis, text: "8B を 0x450c20→420280,420380"}
  - {target: 0x44475258, status: hypothesis, text: "XRGD 476/504/616B(157)  4d9e40 cmp 0x44475258→4da017  425bdd cmp→425c4e                  Extra 0x19(+8B data obj): parse 0x497470"}
  - {target: 0x19, status: hypothesis, text: "push 0x19 / 0x41e210               4B header(count)+ptr、28B×17/18/22"}
  - {target: 0x43524d58, status: hypothesis, text: "XMRC 4B(101)            4d9e29 cmp 0x43524d58→4da017  425a59 cmp→425a64 で 4B 読込        Extra 0x44(+0x10): +0xc=FormID"}
  - {target: 0x53524858, status: hypothesis, text: "XHRS 4B(35)             4d9fe5 cmp 0x53524858→4da017  425eed cmp→425ef8→426120            Extra 0x58(+0x10): +0xc=FormID"}
  - {target: 0x49435058, status: hypothesis, text: "XPCI 4B(7)              4d9f0a cmp 0x49435058→4da017  425d2b cmp→425d30→425d62         なし（payload を読まない。0x44fea0 前進のみ）"}
  - {target: 0x4da008, status: hypothesis, text: "FULL 1B(7)              f2 に FULL 比較なし（0x4da008   4259e0 にも FULL 比較なし          ACHR/REFR 経路では消費 0。CELL ローダ 0x4cd654 と"}
  - {target: 0x42b200, status: hypothesis, text: "の未知タグ経路。実データは XPCI/FULL の順で                                    REFR XMRK 処理 0x42b200/0x42b256 のみ FULL を 0x46c7a0 へ"}
  - {target: 0x444f4c58, status: hypothesis, text: "XLOD 12B(1)             4d9e33 cmp 0x444f4c58→4da017  425be4 cmp→425be9→425c1b            Extra 0x18(+0x18): +0xc,+0x10,+0x14=3 float"}
  - {target: 0x44494445, status: hypothesis, text: "4d9e4b: 3d 45 44 49 44        cmp    eax,0x44494445"}
  - {target: 0x4da008, status: hypothesis, text: "4d9e50: 0f 85 b2 01 00 00     jne    0x4da008"}
  - {target: 0x254, status: hypothesis, text: "4d9e56: 8b 83 54 02 00 00     mov    eax,DWORD PTR [ebx+0x254]   ; subrecord 長"}
  - {target: 0x983fa0, status: hypothesis, text: "4d9e5c: e8 3f a1 4a 00        call   0x983fa0"}
  - {target: 0x200, status: hypothesis, text: "4d9e63: 68 00 02 00 00        push   0x200"}
  - {target: 0x450c20, status: hypothesis, text: "4d9e6b: e8 b0 6d f7 ff        call   0x450c20                    ; 文字列を stack へ読み込む"}
  - {target: 0xd8, status: hypothesis, text: "4d9e72: 8b 82 d8 00 00 00     mov    eax,DWORD PTR [edx+0xd8]"}
  - {target: 0xa6fc9c, status: hypothesis, text: "ACHR vtable 0xa6fc9c の +0xd8 は 0x6fdff0、実体は `6fdff0: b0 01 mov al,0x1` / `6fdff2: c2 04 00 ret 4` のスタブ。文字列は読まれるが保持されない（`[esi+4]` 等に store する命令は 0）。意味は EditorID（開発・識別用）で、配置・表示名・影・LOD には使われない。"}
  - {target: 0x50534558, status: hypothesis, text: "425fc8: 3d 58 45 53 50        cmp    eax,0x50534558"}
  - {target: 0x4260c6, status: hypothesis, text: "425fcd: 0f 84 f3 00 00 00     je     0x4260c6"}
  - {target: 0x14, status: hypothesis, text: "4260c8: 89 44 24 14           mov    DWORD PTR [esp+0x14],eax"}
  - {target: 0x18, status: hypothesis, text: "4260cc: 89 44 24 18           mov    DWORD PTR [esp+0x18],eax"}
  - {target: 0x8, status: hypothesis, text: "4260d0: 6a 08                 push   0x8"}
  - {target: 0x18, status: hypothesis, text: "4260d2: 8d 44 24 18           lea    eax,[esp+0x18]"}
  - {target: 0x450c20, status: hypothesis, text: "4260d9: e8 42 ab 02 00        call   0x450c20                    ; 8B を buf へ"}
  - {target: 0x14, status: hypothesis, text: "4260de: 8b 4c 24 14           mov    ecx,DWORD PTR [esp+0x14]    ; dword0 = FormID"}
  - {target: 0x420280, status: hypothesis, text: "4260e5: e8 96 a1 ff ff        call   0x420280"}
  - {target: 0x18, status: hypothesis, text: "4260ea: 8b 54 24 18           mov    edx,DWORD PTR [esp+0x18]    ; dword1"}
  - {target: 0x420380, status: hypothesis, text: "4260f1: e8 8a a2 ff ff        call   0x420380"}
  - {target: 0x420280, status: hypothesis, text: "- 0x420280（`4202aa: 6a 3f push 0x3f`、`4202ae: call 0x41e210`、`4202b7: 89 78 0c mov [eax+0xc],edi`、対象オブジェクトは 0x4202d0 で 0x14B を 0x42a5e0 ctor）で ExtraData 型 0x3f（ExtraEnableStateParent）を作り、+0xc に parent FormID を保存。"}
  - {target: 0x420380, status: hypothesis, text: "- 0x420380（`420380: 6a 3f push 0x3f`、`42038b: 8a 4c 24 04 mov cl,[esp+4]`、`42038f: 88 48 10 mov [eax+0x10],cl`）で dword1 の **最下位 1 バイトのみ** を +0x10 に保存。getter は 0x420260（parent FormID を +0xc から返す）、0x420340（`42034b: 8a 40 10 mov al,[eax+0x10]; 42034e: 24 01 and al,0x1`）で、exe 内 0x4da2db / 0x4da2e8 ほかで参照される（有効化状態の解決）。"}
  - {target: 00000000, status: hypothesis, text: "- ESM 実測 358 件: parent の型は `REFR 199 / ACHR 152 / ACRE 7`。payload の bytes[4]（dword1 の最下位 byte）は 0 が 330、1 が 28。bytes[4..7] の分布原文は `'00000000':262, '01000000':20, '00000001':15, '00579b00':14, '00f59a00':4, '00405b02':4, ...`。bytes[5..7] に 0 以外の値も多いが、exe は `mov cl,[esp+4]` で bytes[4] のみ +0x10 に保存する。"}
  - {target: 0x44475258, status: hypothesis, text: "425bdd: 3d 58 52 47 44        cmp    eax,0x44475258"}
  - {target: 0x425c4e, status: hypothesis, text: "425be2: 74 6a                 je     0x425c4e"}
  - {target: 0x19, status: hypothesis, text: "425c4e: 6a 19                 push   0x19"}
  - {target: 0x41e210, status: hypothesis, text: "425c52: e8 b9 85 ff ff        call   0x41e210                    ; ExtraData type 0x19"}
  - {target: 0x497210, status: hypothesis, text: "425ca8: e8 63 15 07 00        call   0x497210                    ; 8B data オブジェクト ctor"}
  - {target: 0x41e0a0, status: hypothesis, text: "425cbf: e8 dc 83 ff ff        call   0x41e0a0                    ; list へ追加"}
  - {target: 0x497470, status: hypothesis, text: "425cc8: e8 a3 17 07 00        call   0x497470                    ; parse (ecx=ExtraRagDollData, arg=reader)"}
  - {target: 0x426251, status: hypothesis, text: "425ccf: 0f 85 7c 05 00 00     jne    0x426251"}
  - {target: 0xa351cc, status: hypothesis, text: "425cd5: 68 cc 51 a3 00        push   0xa351cc                    ; \"Failed to load RagDoll Data.\""}
  - {target: 0x497470, status: hypothesis, text: "0x497470 の実体:"}
  - {target: 0x4510b0, status: hypothesis, text: "49747d: e8 2e 9c fb ff        call   0x4510b0                    ; タグを再確認"}
  - {target: 0x44475258, status: hypothesis, text: "497482: 3d 58 52 47 44        cmp    eax,0x44475258              ; XRGD"}
  - {target: 0x24924925, status: hypothesis, text: "497490: b8 25 49 92 24        mov    eax,0x24924925"}
  - {target: 0x254, status: hypothesis, text: "497495: f7 e6                 mul    esi                         ; esi=[reader+0x254] payload 長"}
  - {target: 0x4974e1, status: hypothesis, text: "4974af: 75 30                 jne    0x4974e1                   ; 不一致なら count=0 で失敗"}
  - {target: 0x1c, status: hypothesis, text: "4974b5: b9 1c 00 00 00        mov    ecx,0x1c"}
  - {target: 0x401f00, status: hypothesis, text: "4974ba: f7 e1                 mul    ecx                         ; count * 28B を確保 (0x401f00)"}
  - {target: 0x450c20, status: hypothesis, text: "4974d3: e8 48 97 fb ff        call   0x450c20                    ; payload 全長を読込"}
  - {target: 0x19, status: hypothesis, text: "- 476/504/616 はそれぞれ `17×28 / 18×28 / 22×28`（python で魔法除算を再現: 476→17, 504→18, 616→22、余り 0）。したがって実データの XRGD は **28 バイト固定要素 × 17/18/22 個** の blob で、先頭 4B に count、+4 に blob ポインタを持つ ExtraData 型 0x19（ExtraRagDollData）に格納される。ラグドール（物理）用データであり、配置・表示名・影・LOD には不要。"}
  - {target: 0x41ffa0, status: hypothesis, text: "- getter 0x41ffa0（`push 0x19; call 0x41e210; mov eax,[eax+0xc]`）が 0x4de114 / 0x4e078d / 0x5fa6b8 等から呼ばれる。"}
  - {target: 0x43524d58, status: hypothesis, text: "425a59: 3d 58 4d 52 43        cmp    eax,0x43524d58              ; XMRC"}
  - {target: 0x426251, status: hypothesis, text: "425a5e: 0f 85 ed 07 00 00     jne    0x426251"}
  - {target: 0x3c, status: hypothesis, text: "425a64: 8d 44 24 3c           lea    eax,[esp+0x3c]"}
  - {target: 0x40, status: hypothesis, text: "425a6b: c7 44 24 40 00 00 00 00 mov DWORD PTR [esp+0x40],0x0"}
  - {target: 0x4510e0, status: hypothesis, text: "425a73: e8 68 b6 02 00        call   0x4510e0                    ; 4B read"}
  - {target: 0x3c, status: hypothesis, text: "425a78: 8b 4c 24 3c           mov    ecx,DWORD PTR [esp+0x3c]"}
  - {target: 0x4206a0, status: hypothesis, text: "425a7f: e8 1c ac ff ff        call   0x4206a0"}
  - {target: 0x426251, status: hypothesis, text: "425a84: e9 c8 07 00 00        jmp    0x426251"}
  - {target: 0x4206a0, status: hypothesis, text: "- 0x4206a0: `4206ca: 6a 44 push 0x44`、`4206ce: call 0x41e210`、`4206d7: 89 78 0c mov [eax+0xc],edi`、新規時は 0x10B を 0x42a680（type 0x44、ExtraMerchantContainer）で作成して 0x41e0a0。"}
  - {target: 0x420680, status: hypothesis, text: "- getter 0x420680（`6a 44 / call 0x41e210 / mov eax,[eax+0xc]`）が 0x448fdc / 0x4cb2f7 / 0x4defea / 0x59b11d / 0x605887 / 0x630355 / 0x630361 から呼ばれる。"}
  - {target: 0x00037c30, status: hypothesis, text: "- ESM 実測: ACHR 101 件すべて target は REFR（101/101、例 `0x00037c30` → `REFR` EDID `FiveClawsWitseidutseiChest`）。マーチャントコンテナ参照。"}
  - {target: 0x53524858, status: hypothesis, text: "425eed: 3d 58 48 52 53        cmp    eax,0x53524858              ; XHRS"}
  - {target: 0x426120, status: hypothesis, text: "425ef8: 0f 84 22 02 00 00     je     0x426120"}
  - {target: 0x3c, status: hypothesis, text: "426120: 8d 54 24 3c           lea    edx,[esp+0x3c]"}
  - {target: 0x4510e0, status: hypothesis, text: "42612f: e8 ac af 02 00        call   0x4510e0                    ; 4B read"}
  - {target: 0x420860, status: hypothesis, text: "42613b: e8 20 a7 ff ff        call   0x420860"}
  - {target: 0x420860, status: hypothesis, text: "- 0x420860: `42088a: 6a 58 push 0x58`、`42088e: call 0x41e210`、`420897: 89 78 0c mov [eax+0xc],edi`、新規時 ctor 0x42a6a0（type 0x58、ExtraTravelHorse）。"}
  - {target: 0x420840, status: hypothesis, text: "- getter 0x420840（`6a 58 / 41e210 / [eax+0xc]`）が 0x4df033 / 0x5ed8ef / 0x5ed8fa / 0x64a8f6 から呼ばれる。"}
  - {target: 0x0003291a, status: hypothesis, text: "- ESM 実測: ACHR 35 件すべて target は ACRE（35/35、例 `0x0003291a` → `ACRE` EDID `CarandialsHorseRef`）。騎乗馬参照。"}
  - {target: 0x49435058, status: hypothesis, text: "425d2b: 3d 58 50 43 49        cmp    eax,0x49435058              ; XPCI"}
  - {target: 0x425d62, status: hypothesis, text: "425d30: 74 30                 je     0x425d62"}
  - {target: 0x44fea0, status: hypothesis, text: "425d64: e8 37 a1 02 00        call   0x44fea0                    ; 次サブレコードへ前進"}
  - {target: 0x426251, status: hypothesis, text: "425d69: e9 e3 04 00 00        jmp    0x426251"}
  - {target: 0x425d62, status: hypothesis, text: "- 0x425d62 は 0x450c20 / 0x4510e0 などの read を一切呼ばず、4B payload をどこにも保存しない。0x4259e0 から戻った直後のローダ 0x4da021 も `call 0x44fea0` でさらに前進する。ESM 実測では XPCI の直後は全 24 件（ACHR 7 + REFR 17）で必ず FULL（ACHR は 1B `0x00`）であり、XPCI と直後 FULL がペアでスキップされる（xEdit も `wbRStruct('Unused',[XPCI,FULL])` とし、`wbREFRAfterLoad` で XPCI を削除）。"}
  - {target: 0x4d9d00, status: hypothesis, text: "- 0x4d9d00 内に `0x4c4c5546`（FULL）比較なし（前述）。0x4259e0 にも FULL 分岐なし。ACHR の FULL 7 件はすべて payload 1B `0x00` で、すべて XPCI の直後に位置するため、XPCI 側の二重前進（0x425d64 と 0x4da023）でそもそも読み込まれない。"}
  - {target: 0x4cd600, status: hypothesis, text: "- exe 内で FULL を読む命令は別経路に存在する: CELL ローダ 0x4cd600 の `4cd654: 3d 46 55 4c 4c cmp eax,0x4c4c5546 / 4cd659: je 0x4cd85e → 46c7a0`、および REFR マップマーカー処理 0x42b200 の `42b256: 3d 46 55 4c 4c cmp eax,0x4c4c5546 → 42b25d: push esi / push edi / call 0x46c7a0`。"}
  - {target: 0x17442, status: hypothesis, text: "- 表示名そのものは base NPC_ の FULL から来る: 例 ACHR 0x17442 の base `0x00017439`（`NPC_`、EDID `SE08GoldenSaintAurigDesha`、FULL `Aurig Desha`）。xEdit の定義でも ACHR の FULL は XPCI と共に `Unused` 扱い。"}
  - {target: 0x444f4c58, status: hypothesis, text: "425be4: 3d 58 4c 4f 44        cmp    eax,0x444f4c58              ; XLOD"}
  - {target: 0x425c1b, status: hypothesis, text: "425be9: 74 30                 je     0x425c1b"}
  - {target: 0xc, status: hypothesis, text: "425c1d: 6a 0c                 push   0xc"}
  - {target: 0x18, status: hypothesis, text: "425c1f: d9 54 24 18           fst    DWORD PTR [esp+0x18]        ; buf[0]=0.0"}
  - {target: 0x18, status: hypothesis, text: "425c23: 8d 54 24 18           lea    edx,[esp+0x18]"}
  - {target: 0x1c, status: hypothesis, text: "425c27: d9 5c 24 1c           fstp   DWORD PTR [esp+0x1c]        ; buf[4]=0.0"}
  - {target: 0xa34f5c, status: hypothesis, text: "425c2c: d9 05 5c 4f a3 00     fld    DWORD PTR ds:0xa34f5c      ; 0.9700000286f (bytes ec 51 78 3f)"}
  - {target: 0x24, status: hypothesis, text: "425c34: d9 5c 24 24           fstp   DWORD PTR [esp+0x24]        ; buf[8]=0.97f"}
  - {target: 0x450c20, status: hypothesis, text: "425c38: e8 e3 af 02 00        call   0x450c20                    ; 12B を buf へ read（既定値を上書き）"}
  - {target: 0x14, status: hypothesis, text: "425c3d: 8d 44 24 14           lea    eax,[esp+0x14]"}
  - {target: 0x420100, status: hypothesis, text: "425c44: e8 b7 a4 ff ff        call   0x420100                    ; ExtraData type 0x18 を作成/複製"}
  - {target: 0x420100, status: hypothesis, text: "- 0x420100 は `420125: 6a 18 push 0x18 / 420127: call 0x41e210`（既存なら更新）、無ければ `420132: 6a 18 push 0x18` 確保し `42014a: call 0x42a4c0` で初期化（`42a4ca: c6 40 04 18 mov BYTE PTR [eax+0x4],0x18`、既定 3 float は `42a4c7`〜`42a4fa` で `(0,0,0.97f)` = `[eax+0xc],[eax+0x10],[eax+0x14]`）、`420160: call 0x41e0a0` で list へ追加。`420165-420177` で入力 3 dword を `[eax+0xc],[eax+0x10],[eax+0x14]` にコピー。"}
  - {target: 0x18, status: hypothesis, text: "- xOBSE `GameBSExtraData.h:141` は `kExtraData_DistantData = 0x18`、`GameExtraData.h:615-623` は `class ExtraDistantData { float unk0C, unk10, unk14; // initialized to 0.9700000286102295 }`。xEdit `wbDefinitionsCommon.pas:10920-10926` は `XLOD` を `'Distant LOD Data'`、3 floats `'Unknown'`。exe の型・既定値と一致する [部分確定（外部資料）]。"}
  - {target: 0x420100, status: hypothesis, text: "- 0x420100 の呼び出し元は 0x425c44（XLOD 読込）と 0x4285e6（元オブジェクト +0xc の 3 float を別 ExtraDataList へ複製する経路）の 2 箇所のみ。"}
  - {target: 0x41e210, status: hypothesis, text: "- `0x41e210`（クエリ型 ExtraData 取得、type byte 指定）を呼ぶ全 257 箇所のうち、直前 push 即値が `0x18` なのは 0x420127（XLOD 書き込み側）のみ。"}
  - {target: 0x41e2d0, status: hypothesis, text: "- `0x41e2d0`（同種の取得関数）の呼び出し元は 0x422e47 の 1 箇所のみで、type は削除対象オブジェクトの `[esi+4]`（汎用削除 0x422e20 内）。"}
  - {target: 0xb04288, status: hypothesis, text: "- `ExtraDistantData` の RTTI 記述子 `0xb04288`（`.?AVExtraDistantData@@`）を .text から参照する命令は 0 件。"}
  - {target: 0x18, status: hypothesis, text: "- 型 byte 即値比較 `cmp BYTE PTR [...+4],0x18` は 36 件あるが、全件が `[vtable+0x170]`（GetBaseForm 相当）直後の `formType==0x18`（DOOR）判定。"}
  - {target: 0x8, status: hypothesis, text: "- ExtraDataList のビットフィールド（+0x8 から 12B）で type 0x18 のビット（byte +0xb の bit0）を直接見る `test BYTE PTR [...+0xb],0x1` は 0 件。"}
  - {target: 0x00017442, status: hypothesis, text: "- ACHR 実測: XLOD は 1 件のみ。`ACHR 0x00017442`（EDID `SE08AurigDeshaRef`、セル GRUP ラベル 0x00016fd2、base `0x00017439` NPC_ `SE08GoldenSaintAurigDesha`、XESP parent `0x00017447` REFR `SE08GoldenSaintParentMarker`）、DATA pos/rot `(-41519.828125, -2941.25439453125, 75.04165649414062, 0.0, -0.0, 0.3247828185558319)`、XLOD bytes `8834633d00000000199b7f3f` = `(0.055470019578933716, 0.0, 0.9984603524208069)`（長さ 1.0）。"}
  - {target: 0x450c20, status: hypothesis, text: "配置の成立（座標・回転）    （未読 8 種には無し）         DATA 24B（f2 4d9dcb→4d9ddf 0x450c20→[esi+0x20..0x34]）"}
  - {target: 0x00, status: hypothesis, text: "が 1B 0x00、XPCI 直後でスキップ）。実際の表示名は"}
  - {target: 0x18, status: hypothesis, text: "LOD                         XLOD（Distant LOD Data）       ExtraData 0x18 に 3 float を保存するだけ。exe 内に"}
  - {target: 0x3f, status: hypothesis, text: "有効化・出現条件            XESP                           Extra 0x3f parent FormID + oppositeState bit。"}
  - {target: 0x19, status: hypothesis, text: "物理・ラグドール            XRGD                           Extra 0x19、28B×N。"}
  - {target: 0x44, status: hypothesis, text: "売買・AI                   XMRC                           Extra 0x44 REFR(merchant container)。"}
  - {target: 0x58, status: hypothesis, text: "騎乗・関連付け              XHRS                           Extra 0x58 ACRE(horse)。"}
  - {target: 0xd8, status: hypothesis, text: "開発・識別                  EDID                           読込後 vtable+0xd8(0x6fdff0 stub) で破棄。"}
  - {target: 0x00, status: hypothesis, text: "- ACHR の XPCI 7 件の実データ（`v931_resolve.txt`、全件 `NAME, XPCI, FULL, DATA` の順、FULL は 1B `0x00`）:"}
  - {target: 0x00022518, status: hypothesis, text: "0x00022518    0x00023776     0x0000085a  CELL  ToddTestForestTavern            （CELL レコード）"}
  - {target: 0x0002a09a, status: hypothesis, text: "0x0002a09a    0x00023763     0x00023233  CELL  Hawkhaven02                    （CELL レコード）"}
  - {target: 0x0002a00d, status: hypothesis, text: "0x0002a00d    0x00023763     0x00025262  CELL  CaldwynsDomain                 （CELL レコード）"}
  - {target: 0x00024416, status: hypothesis, text: "0x00024416    0x00023763     0x00023233  CELL  Hawkhaven02                    （CELL レコード）"}
  - {target: 0x00024415, status: hypothesis, text: "0x00024415    0x00023763     0x00025261  CELL  Hawkhaven                      （CELL レコード）"}
  - {target: 0x00024414, status: hypothesis, text: "0x00024414    0x00023763     0x00025261  CELL  Hawkhaven                      （CELL レコード）"}
  - {target: 0x00024413, status: hypothesis, text: "0x00024413    0x00023763     0x00025261  CELL  Hawkhaven                      （CELL レコード）"}
  - {target: 0x00000894, status: hypothesis, text: "- REFR 側 XPCI 17 件も 17/17 が CELL レコードを指す（実測解決: `0x00000894`/`0x0000085a`/`0x00023ed7`/`0x00023233`/`0x0002864f`/`0x0002864b`/`0x00028635`/`0x00028bab`/`0x00027252`/`0x00000dc0`/`0x00000dbd`/`0x00000f76` など、12 種の distinct FormID すべて型 CELL）。ACHR 7 件の XPCI 値はすべて既存 CELL レコードの FormID に一致し、7/7 が CELL。"}
  - {target: 0x425d2b, status: hypothesis, text: "- exe の読み方: §1 の `0x425d2b cmp 0x49435058 → 0x425d30 je 0x425d62`。0x425d62 は 0x44fea0 を呼ぶだけ（`mov ecx,edi; call 0x44fea0; jmp 0x426251`）。4B を読む 0x450c20/0x4510e0 も、参照解決 0x46bb20 も呼ばない。したがって **exe は XPCI の 4B 値を消費しない（消費 0）**。しかも戻り先 0x4da021 の `call 0x44fea0` で次サブレコードまで前進するため、実データで直後に来る FULL も一緒にスキップされる。"}
  - {target: 0x00017442, status: hypothesis, text: "- 12B = 3 個の IEEE-754 float（little endian）。ACHR 実測 1 件 `0x00017442` は `(0.055470019578933716, 0.0, 0.9984603524208069)`（hex `88 34 63 3d | 00 00 00 00 | 19 9b 7f 3f`、ノルム 1.0）。REFR 42,981 件は §1 のとおり平均ノルム 1.000158 の z≈1 の単位ベクトル群（TREE 42,723 件が主体）。"}
  - {target: 0x425c1b, status: hypothesis, text: "- 既定値: handler 0x425c1b は読む前に `buf = (0,0,0.97f)` を入れ、ctor 0x42a4c0 も `(0,0,0.97f)` で初期化する（定数 `0xa34f5c` の実値 `0.9700000286102295`）。"}
  - {target: 0x18, status: hypothesis, text: "- 格納先: ExtraDataList の ExtraDistantData（type 0x18、オブジェクトサイズ 0x18、+0xc/+0x10/+0x14 が 3 float）。0x420100 は既存 type 0x18 を更新するか、0x42a4c0 で新規作成して 0x41e0a0 で list に追加する。"}
  - {target: 0x420100, status: hypothesis, text: "- 消費先: 参照側は 0 件（§1 の 5 通りの全数走査）。0x420100 は XLOD ローダ 0x425c44 と複製経路 0x4285e6 以外から呼ばれない。したがって Oblivion.exe 内では XLOD はロード・保存・複製されるだけで、通常描画・影・LOD 選択に読まれない（[確定(命令)]、静的解析の範囲）。"}
  - {target: 0x4d9d00, status: hypothesis, text: "タグ   現行 C++ 読み手 (esm_reader.cpp:1056-1088)   exe ローダ 0x4d9d00 の実消費                      格納先"}
  - {target: 0x454d414e, status: hypothesis, text: "NAME   :1059 ref.baseFormID=rec.getFormID(\"NAME\")  4d9e84 cmp 0x454d414e → 4d9e8f..4d9e95 0x4510e0(4B)  [esi+0x1c] に解決 base ポインタ"}
  - {target: 0x46bb20, status: hypothesis, text: "→ 4d9e9f..0x46bb20 解決（無ければ a46e18 ログ）      全 2190 件が NPC_ に解決"}
  - {target: 0x41544144, status: hypothesis, text: "DATA   :1062-1070 pos/rot 6 float                   4d9dcb cmp 0x41544144 → 4d9ddc..4d9e24               [esi+0x20..0x34] に 6 float"}
  - {target: 0x450c20, status: hypothesis, text: "0x450c20 で 0x18B 読み、6 dword を store             全 2190 件 24B"}
  - {target: 0x4c435358, status: hypothesis, text: "XSCL   :1072-1075 ref.scale=readF32                 4d9f36 cmp 0x4c435358 → 4d9f52: lea edx,[esi+0x38]   [esi+0x38] に 4B float"}
  - {target: 0x4510e0, status: hypothesis, text: "0x4510e0 で 4B 読み                                    8 件 4B"}
  - {target: 0xd8, status: hypothesis, text: "EDID   関数内に無し                                  4d9e4b 比較→4d9e6b で読むが vtable+0xd8=0x6fdff0    スタブが true を返すのみ。store なし"}
  - {target: 0x4259e0, status: hypothesis, text: "FULL   関数内に無し                                  f2/0x4259e0 に FULL 比較なし（0x4da008 側）           ACHR 経路 0。他経路 CELL 0x4cd654 / XMRK 0x42b200 のみ"}
  - {target: 0x450c20, status: hypothesis, text: "XESP   関数内に無し                                  425fc8→4260c6: 8B を 0x450c20→420280,420380           Extra 0x3f(+0xc=FormID,+0x10=flags byte)"}
  - {target: 0x19, status: hypothesis, text: "XRGD   関数内に無し                                  425bdd→425c4e→497470: count=size/28, size%count==0     Extra 0x19、28B×N blob"}
  - {target: 0x4510e0, status: hypothesis, text: "XMRC   関数内に無し                                  425a59→425a64: 4B 0x4510e0→4206a0                      Extra 0x44(+0xc=FormID)"}
  - {target: 0x4510e0, status: hypothesis, text: "XHRS   関数内に無し                                  425eed→426120: 4B 0x4510e0→420860                      Extra 0x58(+0xc=FormID)"}
  - {target: 0x44fea0, status: hypothesis, text: "XPCI   関数内に無し                                  425d2b→425d62: 0x44fea0 のみ（read/store なし）         無し（消費 0）"}
  - {target: 0x450c20, status: hypothesis, text: "XLOD   関数内に無し                                  425be4→425c1b: 12B 0x450c20→420100                    Extra 0x18(+0xc..+0x14=3 float)。参照側 0"}
  - {target: 0x4d9d00, status: hypothesis, text: "- 対比の要点: 既読 3 種は「C++ の decode 行」と「exe ローダ 0x4d9d00 内の read/store 命令」が対で存在し、実データのサイズ（NAME 4B / DATA 24B / XSCL 4B）と一致する。未読 8 種のうち exe が値を保存するのは XESP/XRGD/XMRC/XHRS/XLOD の 5 種だが、その保存先は ExtraDataList の専用 ExtraData 型（0x3f/0x19/0x44/0x58/0x18）で、C++ 側はどれも decode していない。FULL は ACHR 経路で読まれず（他レコード種別の経路のみ）、XPCI はタグ認識のみで payload を読まない。"}
  - {target: 0x4d9d00, status: hypothesis, text: "- 既読 3 種の exe 側消費が「実際に描画/配置へ渡る」ことの直接確認は、0x4d9d00 が [esi+0x20..0x38] に格納することまでを確認した（その後のレンダラ経路の全追跡は本レーンでは未実施）。"}
  - {target: 0x3f, status: hypothesis, text: "- EDID = EditorID（読込後スタブで破棄） / XESP = Enable Parent（FormID + oppositeState bit、Extra 0x3f） / XRGD = Ragdoll Data（28B×17/18/22、Extra 0x19） / XMRC = Merchant container FormID（REFR、Extra 0x44） / XHRS = Horse FormID（ACRE、Extra 0x58） / XPCI = タグ認識のみ・値消費 0（実データは CELL FormID） / FULL = ACHR/REFR ローダで消費 0（形式は文字列、CELL/XMRK 経路のみ消費） / XLOD = Distant LOD Data 3 float（Extra 0x18、参照側 0）。"}
  - {target: 0x425d62, status: hypothesis, text: "3. XPCI 書式・実値: PASS。4B、実 7/7 が CELL FormID（ToddTestForestTavern / Hawkhaven02 / CaldwynsDomain / Hawkhaven 等）。exe 0x425d62 は read/store/参照解決を一切行わず、直後 FULL と共に前進スキップ。消費 0。"}
  - {target: 0x18, status: hypothesis, text: "4. XLOD 切り分け: PASS。12B = 3 float、ACHR 1 件は `(0.055470019578933716, 0, 0.9984603524208069)`、REFR 42,981 件も z≈1 の単位ベクトル（平均ノルム 1.000158）。ExtraDistantData(type 0x18) に保存・複製されるが exe 内に読み出し命令なし。通常描画・影・LOD 選択には効かない [確定(命令)]。"}
  - {target: 0x497470, status: hypothesis, text: "- XRGD の 28B 要素 1 個ごとの内部フィールド（行列/回転/何の値か）は未解析。476/504/616 = 17/18/22 × 28 と、パーサ 0x497470 が 28B 単位 blob として読むことのみ確認。"}
  - {target: 00000001, status: hypothesis, text: "- XESP の第 2 dword の bytes[5..7]（例 raw `00000001`, `00579b00` の上位 3 バイト）が何由来か未確認。exe は `mov cl,[esp+4]` で bytes[4]（最下位 byte）のみ +0x10 に保存することを確認済み。"}
  - {target: 0x4cd654, status: hypothesis, text: "- exe 全体の FULL 消費経路（CELL ローダ 0x4cd654、REFR XMRK 0x42b200）の下流のレンダリング利用は未追跡。ACHR 経路での消費 0 は確認済み。"}
  - {target: 0x4da2db, status: hypothesis, text: "- XESP/XMRC/XHRS/XRGD の getter 呼び出し先（0x4da2db 等、0x4defea 等、0x4de114 等）の下流全経路は未追跡。格納先 ExtraData 型と getter アドレス、呼び出し元アドレスまでは確認済み。"}
  - {target: 0x3f, status: hypothesis, text: "- v924 の ACHR 表の「XPCI/XMRC/XHRS/XRGD/XLOD/FULL/EDID/XESP = 捨てる」を、本レポートの exe 消費先（ExtraData 型 0x3f/0x19/0x44/0x58/0x18、XPCI/FULL は消費 0）で補強して `tmp/re/v924_npc_record_matrix.md` 側は参照リンクで更新する（本レーンでは v924 を編集しない）。"}
  - {target: 0x3f, status: hypothesis, text: "- XESP（enable parent）は出現条件として実装価値あり（Extra 0x3f の parent FormID + oppositeState bit 0x1）。"}
値表: claims.tsv#47561-47740, targets.tsv

# v931 — ACHR 未読 8 サブレコードの exe 消費先（Lane U）

計測日: 2026-12-16。Lane U（read-only RE。`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし）。
正典: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`/mnt/d/re/objdump_text.txt`（107.3 MB、`/tmp/opencode/objdump_text.txt` に複製して検索）。
probe/出力: `/tmp/opencode/v931_probe.py`、`/tmp/opencode/v931_out.txt`、`/tmp/opencode/v931_resolve.txt`（すべて `/tmp/opencode/v931_*`）。

## 質問

1. ACHR の未読 8 種（EDID / XESP / XRGD / XMRC / XHRS / XPCI / FULL / XLOD）の意味を、消費命令（exe の読み手・参照関数アドレス）から特定する。消費 0 件の種別は「消費 0」と明記する。
2. 配置の成立（セル・座標・回転）に要る種別と、表示名・影・LOD に要る種別を分ける。
3. XPCI（配置時パッケージ上書き）の書式を読み、ESM 実 7 件の値と exe 側の読み方・参照先から 4 B が何を指すか実データで確認する。
4. XLOD（LOD 用座標）が通常描画に効くかを切り分ける。12 B = 3 float の実値と消費先を確認する。

## 事実

### 0. 入力と走査 [確定(命令)]

- `md5sum /mnt/d/re/Oblivion.exe /mnt/d/re/Oblivion.esm` の出力は `cdd2f0c5eff198d4f26b7b5b54ce4930` と `1d276c84cbefb66cb420150801f49f3d`。
- `/tmp/opencode/v931_probe.py` で全 1,167,016 レコードを走査（エラー 0）。ACHR 2,190 件のサブレコード件数は `NAME 2190 / DATA 2190 / EDID 1480 / XESP 358 / XRGD 157 / XMRC 101 / XHRS 35 / XSCL 8 / XPCI 7 / FULL 7 / XLOD 1`。payload 長は `NAME 4B / DATA 24B / EDID var / XESP 8B / XRGD 476B:2,504B:142,616B:13 / XMRC 4B / XHRS 4B / XSCL 4B / XPCI 4B / FULL 1B:7 / XLOD 12B:1`。
- 現行 C++ の ACHR 読み手は `app/src/main/cpp/assets/esm_reader.cpp:1056-1088` の `decodeActorReference`。参照しているタグは `NAME`（`:1059`）、`DATA`（`:1062-1070`）、`XSCL`（`:1072-1075`）の 3 種のみで、未読 8 種の文字列は関数内に出現しない。
- exe のクラス再構築: ACHR の constructor 0x60e4f0 は `60e504: c7 06 9c fc a6 00 mov DWORD PTR [esi],0xa6fc9c`、`60e51f: c6 46 04 32 mov BYTE PTR [esi+0x4],0x32`。ACHR の vtable 0xa6fc9c のスロット +0x1c は `0x4d9d00`（`0xa6fcb8`）。REFR（vtable 0xa46c44、type 0x31）と ACRE（vtable 0xa710f4、type 0x33）の +0x1c も同じ `0x4d9d00`。したがって 0x4d9d00 が参照系レコード共通のローダ（ログ文字列も `0xa46de8` = `TESObjectREFR::Load abnormally terminated.\n\n`）で、ACHR もこの関数で読まれる [確定(命令)]。
- ローダ 0x4d9d00 は `4d9d82: call 0x4510b0` でタグを取得し、タグ一致時 `4da017: push esi / 4da018: push ebx / 4da019: lea ecx,[esi+0x44] / 4da01c: call 0x4259e0` で ExtraDataList(オブジェクト +0x44) の共通サブレコード処理 0x4259e0 を呼ぶ。0x4259e0 は ExtraDataList の linked list に ExtraData（型 byte はオブジェクト +4、`0x41e210` で既存検索、`0x41e0a0` で追加、既定値/実値は +0xc 以降）を付ける [確定(命令)]。
- `0x4259e0` の呼び出し元は `0x4cd928`（CELL ローダ 0x4cd600 内）と `0x4da01c`（0x4d9d00 内）の 2 箇所。ACHR/REFR/ACRE 用は `0x4da01c` [確定(命令)]。
- 参照系ローダ 0x4d9d00 のタグ比較ツリー（抜粋、原文）:

```text
  4d9d80: 8b cb                 mov    ecx,ebx
  4d9d82: e8 29 73 f7 ff        call   0x4510b0          ; 現タグ取得
  ...
  4d9e29: 3d 58 4d 52 43        cmp    eax,0x43524d58    ; XMRC
  4d9e2e: e9 d3 01 00 00        jmp    0x4da006          ; je 0x4da017 (ZF=equal で 0x4da017)
  4d9e33: 3d 58 4c 4f 44        cmp    eax,0x444f4c58    ; XLOD
  4d9e3a: 0f 84 d7 01 00 00     je     0x4da017
  4d9e40: 3d 58 52 47 44        cmp    eax,0x44475258    ; XRGD
  4d9e45: 0f 84 cc 01 00 00     je     0x4da017
  4d9e4b: 3d 45 44 49 44        cmp    eax,0x44494445    ; EDID
  4d9e50: 0f 85 b2 01 00 00     jne    0x4da008
  ...
  4d9e84: 3d 4e 41 4d 45        cmp    eax,0x454d414e    ; NAME
  ...
  4d9dcb: 3d 44 41 54 41        cmp    eax,0x41544144    ; DATA
  ...
  4d9f0a: 3d 58 50 43 49        cmp    eax,0x49435058    ; XPCI
  4d9f11: 0f 84 00 01 00 00     je     0x4da017
  ...
  4d9f36: 3d 58 53 43 4c        cmp    eax,0x4c435358    ; XSCL
  4d9f3b: 74 15                 je     0x4d9f52
  ...
  4d9f62: 3d 58 45 53 50        cmp    eax,0x50534558    ; XESP
  4d9f69: 0f 84 a8 00 00 00     je     0x4da017
  ...
  4d9fe5: 3d 58 48 52 53        cmp    eax,0x53524858    ; XHRS
  4d9fea: eb 1a                 jmp    0x4da006
  ...
  4da006: 74 0f                 je     0x4da017
  4da008: 68 e8 6d a4 00        push   0xa46de8          ; "TESObjectREFR::Load abnormally terminated.\n\n"
  4da00d: e8 4e da fc ff        call   0x4a7a60
  4da017: 56                    push   esi
  4da018: 53                    push   ebx
  4da019: 8d 4e 44              lea    ecx,[esi+0x44]
  4da01c: e8 bf b9 f4 ff        call   0x4259e0
  4da021: 8b cb                 mov    ecx,ebx
  4da023: e8 78 5e f7 ff        call   0x44fea0          ; 次サブレコードへ前進
```

- 0x4d9d00〜0x4da09b に FULL の即値 `0x4c4c5546` を比較する命令は 0 件。ACHR/REFR ローダ f2 自身は FULL を処理しない [確定(命令)]。

### 1. 未読 8 種の exe 消費命令と実測 [確定(命令)]（データ実測は [部分確定]）

```text
tag  payload(ACHR実測)  ローダ 0x4d9d00 内            共通処理 0x4259e0 / 実体        格納先・下流
EDID var(2..40B,1480)   4d9e4b cmp 0x44494445         （なし。f2 が直接処理）           4d9e6b 0x450c20 で読込→vtable+0xd8=0x6fdff0
                        4d9e6b call 0x450c20                                            (0x6fdff0: mov al,1; ret 4) で破棄
XESP 8B(358)            4d9f62 cmp 0x50534558→4da017  425fc8 cmp→4260c6 で 8B 読込        Extra 0x3f(+0x14): +0xc=parent FormID, +0x10 byte=flags
                        8B を 0x450c20→420280,420380
XRGD 476/504/616B(157)  4d9e40 cmp 0x44475258→4da017  425bdd cmp→425c4e                  Extra 0x19(+8B data obj): parse 0x497470
                                                        push 0x19 / 0x41e210               4B header(count)+ptr、28B×17/18/22
XMRC 4B(101)            4d9e29 cmp 0x43524d58→4da017  425a59 cmp→425a64 で 4B 読込        Extra 0x44(+0x10): +0xc=FormID
                                                        4510e0→4206a0
XHRS 4B(35)             4d9fe5 cmp 0x53524858→4da017  425eed cmp→425ef8→426120            Extra 0x58(+0x10): +0xc=FormID
                                                        4510e0→420860
XPCI 4B(7)              4d9f0a cmp 0x49435058→4da017  425d2b cmp→425d30→425d62         なし（payload を読まない。0x44fea0 前進のみ）
FULL 1B(7)              f2 に FULL 比較なし（0x4da008   4259e0 にも FULL 比較なし          ACHR/REFR 経路では消費 0。CELL ローダ 0x4cd654 と
                        の未知タグ経路。実データは XPCI/FULL の順で                                    REFR XMRK 処理 0x42b200/0x42b256 のみ FULL を 0x46c7a0 へ
                        XPCI の二重前進でスキップ）
XLOD 12B(1)             4d9e33 cmp 0x444f4c58→4da017  425be4 cmp→425be9→425c1b            Extra 0x18(+0x18): +0xc,+0x10,+0x14=3 float
                                                        450c20 12B→420100                  参照側の読出し命令は 0 件（§4）
```

#### EDID [確定(命令)]

```text
  4d9e4b: 3d 45 44 49 44        cmp    eax,0x44494445
  4d9e50: 0f 85 b2 01 00 00     jne    0x4da008
  4d9e56: 8b 83 54 02 00 00     mov    eax,DWORD PTR [ebx+0x254]   ; subrecord 長
  4d9e5c: e8 3f a1 4a 00        call   0x983fa0
  4d9e61: 8b fc                 mov    edi,esp
  4d9e63: 68 00 02 00 00        push   0x200
  4d9e68: 57                    push   edi
  4d9e69: 8b cb                 mov    ecx,ebx
  4d9e6b: e8 b0 6d f7 ff        call   0x450c20                    ; 文字列を stack へ読み込む
  4d9e70: 8b 16                 mov    edx,DWORD PTR [esi]         ; vtable
  4d9e72: 8b 82 d8 00 00 00     mov    eax,DWORD PTR [edx+0xd8]
  4d9e78: 57                    push   edi
  4d9e79: 8b ce                 mov    ecx,esi
  4d9e7b: ff d0                 call   eax
```

ACHR vtable 0xa6fc9c の +0xd8 は 0x6fdff0、実体は `6fdff0: b0 01 mov al,0x1` / `6fdff2: c2 04 00 ret 4` のスタブ。文字列は読まれるが保持されない（`[esi+4]` 等に store する命令は 0）。意味は EditorID（開発・識別用）で、配置・表示名・影・LOD には使われない。

#### XESP [確定(命令)]

```text
  425fc8: 3d 58 45 53 50        cmp    eax,0x50534558
  425fcd: 0f 84 f3 00 00 00     je     0x4260c6
  4260c6: 33 c0                 xor    eax,eax
  4260c8: 89 44 24 14           mov    DWORD PTR [esp+0x14],eax
  4260cc: 89 44 24 18           mov    DWORD PTR [esp+0x18],eax
  4260d0: 6a 08                 push   0x8
  4260d2: 8d 44 24 18           lea    eax,[esp+0x18]
  4260d6: 50                    push   eax
  4260d7: 8b cf                 mov    ecx,edi
  4260d9: e8 42 ab 02 00        call   0x450c20                    ; 8B を buf へ
  4260de: 8b 4c 24 14           mov    ecx,DWORD PTR [esp+0x14]    ; dword0 = FormID
  4260e2: 51                    push   ecx
  4260e3: 8b cb                 mov    ecx,ebx
  4260e5: e8 96 a1 ff ff        call   0x420280
  4260ea: 8b 54 24 18           mov    edx,DWORD PTR [esp+0x18]    ; dword1
  4260ee: 52                    push   edx
  4260ef: 8b cb                 mov    ecx,ebx
  4260f1: e8 8a a2 ff ff        call   0x420380
```

- 0x420280（`4202aa: 6a 3f push 0x3f`、`4202ae: call 0x41e210`、`4202b7: 89 78 0c mov [eax+0xc],edi`、対象オブジェクトは 0x4202d0 で 0x14B を 0x42a5e0 ctor）で ExtraData 型 0x3f（ExtraEnableStateParent）を作り、+0xc に parent FormID を保存。
- 0x420380（`420380: 6a 3f push 0x3f`、`42038b: 8a 4c 24 04 mov cl,[esp+4]`、`42038f: 88 48 10 mov [eax+0x10],cl`）で dword1 の **最下位 1 バイトのみ** を +0x10 に保存。getter は 0x420260（parent FormID を +0xc から返す）、0x420340（`42034b: 8a 40 10 mov al,[eax+0x10]; 42034e: 24 01 and al,0x1`）で、exe 内 0x4da2db / 0x4da2e8 ほかで参照される（有効化状態の解決）。
- ESM 実測 358 件: parent の型は `REFR 199 / ACHR 152 / ACRE 7`。payload の bytes[4]（dword1 の最下位 byte）は 0 が 330、1 が 28。bytes[4..7] の分布原文は `'00000000':262, '01000000':20, '00000001':15, '00579b00':14, '00f59a00':4, '00405b02':4, ...`。bytes[5..7] に 0 以外の値も多いが、exe は `mov cl,[esp+4]` で bytes[4] のみ +0x10 に保存する。

#### XRGD [確定(命令)]（内部 28B レコードのフィールド意味は未確認）

```text
  425bdd: 3d 58 52 47 44        cmp    eax,0x44475258
  425be2: 74 6a                 je     0x425c4e
  425c4e: 6a 19                 push   0x19
  425c50: 8b cb                 mov    ecx,ebx
  425c52: e8 b9 85 ff ff        call   0x41e210                    ; ExtraData type 0x19
  ...
  425ca8: e8 63 15 07 00        call   0x497210                    ; 8B data オブジェクト ctor
  425cbf: e8 dc 83 ff ff        call   0x41e0a0                    ; list へ追加
  425cc8: e8 a3 17 07 00        call   0x497470                    ; parse (ecx=ExtraRagDollData, arg=reader)
  425ccf: 0f 85 7c 05 00 00     jne    0x426251
  425cd5: 68 cc 51 a3 00        push   0xa351cc                    ; "Failed to load RagDoll Data."
```

0x497470 の実体:

```text
  49747d: e8 2e 9c fb ff        call   0x4510b0                    ; タグを再確認
  497482: 3d 58 52 47 44        cmp    eax,0x44475258              ; XRGD
  497490: b8 25 49 92 24        mov    eax,0x24924925
  497495: f7 e6                 mul    esi                         ; esi=[reader+0x254] payload 長
  497499: 2b c2                 sub    eax,edx
  49749b: d1 e8                 shr    eax,1
  49749d: 03 c2                 add    eax,edx
  49749f: c1 e8 04              shr    eax,4                       ; eax = size / 28
  4974a2: 0f b6 c8              movzx  ecx,al                      ; count
  4974a5: 88 07                 mov    BYTE PTR [edi],al           ; dataobj[0]=count
  4974a9: 8b c6                 mov    eax,esi
  4974ab: f7 f1                 div    ecx                         ; size % count が 0 か検査
  4974ad: 85 d2                 test   edx,edx
  4974af: 75 30                 jne    0x4974e1                   ; 不一致なら count=0 で失敗
  4974b5: b9 1c 00 00 00        mov    ecx,0x1c
  4974ba: f7 e1                 mul    ecx                         ; count * 28B を確保 (0x401f00)
  4974d3: e8 48 97 fb ff        call   0x450c20                    ; payload 全長を読込
```

- 476/504/616 はそれぞれ `17×28 / 18×28 / 22×28`（python で魔法除算を再現: 476→17, 504→18, 616→22、余り 0）。したがって実データの XRGD は **28 バイト固定要素 × 17/18/22 個** の blob で、先頭 4B に count、+4 に blob ポインタを持つ ExtraData 型 0x19（ExtraRagDollData）に格納される。ラグドール（物理）用データであり、配置・表示名・影・LOD には不要。
- getter 0x41ffa0（`push 0x19; call 0x41e210; mov eax,[eax+0xc]`）が 0x4de114 / 0x4e078d / 0x5fa6b8 等から呼ばれる。

#### XMRC [確定(命令)]

```text
  425a59: 3d 58 4d 52 43        cmp    eax,0x43524d58              ; XMRC
  425a5e: 0f 85 ed 07 00 00     jne    0x426251
  425a64: 8d 44 24 3c           lea    eax,[esp+0x3c]
  425a68: 50                    push   eax
  425a69: 8b cf                 mov    ecx,edi
  425a6b: c7 44 24 40 00 00 00 00 mov DWORD PTR [esp+0x40],0x0
  425a73: e8 68 b6 02 00        call   0x4510e0                    ; 4B read
  425a78: 8b 4c 24 3c           mov    ecx,DWORD PTR [esp+0x3c]
  425a7c: 51                    push   ecx
  425a7d: 8b cb                 mov    ecx,ebx
  425a7f: e8 1c ac ff ff        call   0x4206a0
  425a84: e9 c8 07 00 00        jmp    0x426251
```

- 0x4206a0: `4206ca: 6a 44 push 0x44`、`4206ce: call 0x41e210`、`4206d7: 89 78 0c mov [eax+0xc],edi`、新規時は 0x10B を 0x42a680（type 0x44、ExtraMerchantContainer）で作成して 0x41e0a0。
- getter 0x420680（`6a 44 / call 0x41e210 / mov eax,[eax+0xc]`）が 0x448fdc / 0x4cb2f7 / 0x4defea / 0x59b11d / 0x605887 / 0x630355 / 0x630361 から呼ばれる。
- ESM 実測: ACHR 101 件すべて target は REFR（101/101、例 `0x00037c30` → `REFR` EDID `FiveClawsWitseidutseiChest`）。マーチャントコンテナ参照。

#### XHRS [確定(命令)]

```text
  425eed: 3d 58 48 52 53        cmp    eax,0x53524858              ; XHRS
  425ef8: 0f 84 22 02 00 00     je     0x426120
  426120: 8d 54 24 3c           lea    edx,[esp+0x3c]
  42612f: e8 ac af 02 00        call   0x4510e0                    ; 4B read
  426138: 50                    push   eax
  426139: 8b cb                 mov    ecx,ebx
  42613b: e8 20 a7 ff ff        call   0x420860
```

- 0x420860: `42088a: 6a 58 push 0x58`、`42088e: call 0x41e210`、`420897: 89 78 0c mov [eax+0xc],edi`、新規時 ctor 0x42a6a0（type 0x58、ExtraTravelHorse）。
- getter 0x420840（`6a 58 / 41e210 / [eax+0xc]`）が 0x4df033 / 0x5ed8ef / 0x5ed8fa / 0x64a8f6 から呼ばれる。
- ESM 実測: ACHR 35 件すべて target は ACRE（35/35、例 `0x0003291a` → `ACRE` EDID `CarandialsHorseRef`）。騎乗馬参照。

#### XPCI（タグは認識、4B 値は消費 0）[確定(命令)]

```text
  425d2b: 3d 58 50 43 49        cmp    eax,0x49435058              ; XPCI
  425d30: 74 30                 je     0x425d62
  425d62: 8b cf                 mov    ecx,edi
  425d64: e8 37 a1 02 00        call   0x44fea0                    ; 次サブレコードへ前進
  425d69: e9 e3 04 00 00        jmp    0x426251
```

- 0x425d62 は 0x450c20 / 0x4510e0 などの read を一切呼ばず、4B payload をどこにも保存しない。0x4259e0 から戻った直後のローダ 0x4da021 も `call 0x44fea0` でさらに前進する。ESM 実測では XPCI の直後は全 24 件（ACHR 7 + REFR 17）で必ず FULL（ACHR は 1B `0x00`）であり、XPCI と直後 FULL がペアでスキップされる（xEdit も `wbRStruct('Unused',[XPCI,FULL])` とし、`wbREFRAfterLoad` で XPCI を削除）。
- ESM 実測の値: 下記 §3 のとおり 7/7 が CELL レコードの FormID。exe はその参照を解決しない。

#### FULL（ACHR/REFR ローダでは消費 0）[確定(命令)]

- 0x4d9d00 内に `0x4c4c5546`（FULL）比較なし（前述）。0x4259e0 にも FULL 分岐なし。ACHR の FULL 7 件はすべて payload 1B `0x00` で、すべて XPCI の直後に位置するため、XPCI 側の二重前進（0x425d64 と 0x4da023）でそもそも読み込まれない。
- exe 内で FULL を読む命令は別経路に存在する: CELL ローダ 0x4cd600 の `4cd654: 3d 46 55 4c 4c cmp eax,0x4c4c5546 / 4cd659: je 0x4cd85e → 46c7a0`、および REFR マップマーカー処理 0x42b200 の `42b256: 3d 46 55 4c 4c cmp eax,0x4c4c5546 → 42b25d: push esi / push edi / call 0x46c7a0`。
- 表示名そのものは base NPC_ の FULL から来る: 例 ACHR 0x17442 の base `0x00017439`（`NPC_`、EDID `SE08GoldenSaintAurigDesha`、FULL `Aurig Desha`）。xEdit の定義でも ACHR の FULL は XPCI と共に `Unused` 扱い。

#### XLOD [確定(命令)]

```text
  425be4: 3d 58 4c 4f 44        cmp    eax,0x444f4c58              ; XLOD
  425be9: 74 30                 je     0x425c1b
  425c1b: d9 ee                 fldz
  425c1d: 6a 0c                 push   0xc
  425c1f: d9 54 24 18           fst    DWORD PTR [esp+0x18]        ; buf[0]=0.0
  425c23: 8d 54 24 18           lea    edx,[esp+0x18]
  425c27: d9 5c 24 1c           fstp   DWORD PTR [esp+0x1c]        ; buf[4]=0.0
  425c2b: 52                    push   edx
  425c2c: d9 05 5c 4f a3 00     fld    DWORD PTR ds:0xa34f5c      ; 0.9700000286f (bytes ec 51 78 3f)
  425c32: 8b cf                 mov    ecx,edi
  425c34: d9 5c 24 24           fstp   DWORD PTR [esp+0x24]        ; buf[8]=0.97f
  425c38: e8 e3 af 02 00        call   0x450c20                    ; 12B を buf へ read（既定値を上書き）
  425c3d: 8d 44 24 14           lea    eax,[esp+0x14]
  425c41: 50                    push   eax
  425c42: 8b cb                 mov    ecx,ebx
  425c44: e8 b7 a4 ff ff        call   0x420100                    ; ExtraData type 0x18 を作成/複製
```

- 0x420100 は `420125: 6a 18 push 0x18 / 420127: call 0x41e210`（既存なら更新）、無ければ `420132: 6a 18 push 0x18` 確保し `42014a: call 0x42a4c0` で初期化（`42a4ca: c6 40 04 18 mov BYTE PTR [eax+0x4],0x18`、既定 3 float は `42a4c7`〜`42a4fa` で `(0,0,0.97f)` = `[eax+0xc],[eax+0x10],[eax+0x14]`）、`420160: call 0x41e0a0` で list へ追加。`420165-420177` で入力 3 dword を `[eax+0xc],[eax+0x10],[eax+0x14]` にコピー。
- xOBSE `GameBSExtraData.h:141` は `kExtraData_DistantData = 0x18`、`GameExtraData.h:615-623` は `class ExtraDistantData { float unk0C, unk10, unk14; // initialized to 0.9700000286102295 }`。xEdit `wbDefinitionsCommon.pas:10920-10926` は `XLOD` を `'Distant LOD Data'`、3 floats `'Unknown'`。exe の型・既定値と一致する [部分確定（外部資料）]。
- 0x420100 の呼び出し元は 0x425c44（XLOD 読込）と 0x4285e6（元オブジェクト +0xc の 3 float を別 ExtraDataList へ複製する経路）の 2 箇所のみ。
- **XLOD の 3 float を読む命令は exe 内に見つからない** [確定(命令、静的走査範囲)]:
  - `0x41e210`（クエリ型 ExtraData 取得、type byte 指定）を呼ぶ全 257 箇所のうち、直前 push 即値が `0x18` なのは 0x420127（XLOD 書き込み側）のみ。
  - `0x41e2d0`（同種の取得関数）の呼び出し元は 0x422e47 の 1 箇所のみで、type は削除対象オブジェクトの `[esi+4]`（汎用削除 0x422e20 内）。
  - `ExtraDistantData` の RTTI 記述子 `0xb04288`（`.?AVExtraDistantData@@`）を .text から参照する命令は 0 件。
  - 型 byte 即値比較 `cmp BYTE PTR [...+4],0x18` は 36 件あるが、全件が `[vtable+0x170]`（GetBaseForm 相当）直後の `formType==0x18`（DOOR）判定。
  - ExtraDataList のビットフィールド（+0x8 から 12B）で type 0x18 のビット（byte +0xb の bit0）を直接見る `test BYTE PTR [...+0xb],0x1` は 0 件。
- ACHR 実測: XLOD は 1 件のみ。`ACHR 0x00017442`（EDID `SE08AurigDeshaRef`、セル GRUP ラベル 0x00016fd2、base `0x00017439` NPC_ `SE08GoldenSaintAurigDesha`、XESP parent `0x00017447` REFR `SE08GoldenSaintParentMarker`）、DATA pos/rot `(-41519.828125, -2941.25439453125, 75.04165649414062, 0.0, -0.0, 0.3247828185558319)`、XLOD bytes `8834633d00000000199b7f3f` = `(0.055470019578933716, 0.0, 0.9984603524208069)`（長さ 1.0）。
- REFR 比較実測（`/tmp/opencode/v931_xlod_stats.txt` 相当の走査結果）: REFR XLOD 42,981 件（base 型 `TREE 42723 / STAT 241 / FLOR 11 / ACTI 4 / DOOR 2`）。3 float のノルムは min 0.80759 / max 1.00255 / mean 1.000158、`0.99..1.01` が 42,870/42,981。成分は z>0 が全件（z==0 は 0 件）、最多は `(0,0,1)` 743 件、x==0 1,758 件、y==0 1,672 件。z≈1 の単位ベクトル分布。
- ACRE の XLOD は 0 件（`v931_probe.py` の全数走査）。

### 2. 配置・表示名・影・LOD の区分 [確定(命令)]（実データは [部分確定]）

```text
役割                        該当する ACHR サブレコード    exe 根拠・備考
配置の成立（セル）          （未読 8 種には無し）         セルはレコードを包む GRUP ラベルの CELL FormID と
                                                         rec.parentFormID（現行 :1085）。XPCI は CELL FormID
                                                         を指すが exe は値を読まず、配置に使わない。
配置の成立（座標・回転）    （未読 8 種には無し）         DATA 24B（f2 4d9dcb→4d9ddf 0x450c20→[esi+0x20..0x34]）
                                                           既読 3 種 NAME/DATA/XSCL のみで成立。
表示名                      FULL（形式上）                 ACHR 経路では消費 0（f2 に分岐なし、実データ全 7 件
                                                         が 1B 0x00、XPCI 直後でスキップ）。実際の表示名は
                                                         base NPC_ の FULL。
影                          なし（0 種）                  未読 8 種に影関連の参照先なし。
LOD                         XLOD（Distant LOD Data）       ExtraData 0x18 に 3 float を保存するだけ。exe 内に
                                                         参照側 0。通常描画/LOD 選択に効く命令は無し。
有効化・出現条件            XESP                           Extra 0x3f parent FormID + oppositeState bit。
                                                         配置形状ではなく enable 状態の制御。
物理・ラグドール            XRGD                           Extra 0x19、28B×N。
売買・AI                   XMRC                           Extra 0x44 REFR(merchant container)。
騎乗・関連付け              XHRS                           Extra 0x58 ACRE(horse)。
開発・識別                  EDID                           読込後 vtable+0xd8(0x6fdff0 stub) で破棄。
未使用                      XPCI (+ 直後 FULL)             タグ認識→payload を読まず前進。直後 FULL も前進でスキップ。
```

- 結論: 未読 8 種のうち **配置の成立（セル・座標・回転）に要る種別は 0 種**。必須は既読の NAME/DATA（+任意で XSCL）と GRUP 親ラベル。表示名は形式上有効な FULL だが ACHR では消費 0（base NPC_ の FULL が実表示名）。影は 0 種。LOD は XLOD が保存されるが参照 0 のため通常描画・LOD には効かない [確定(命令)]。

### 3. XPCI 4B の書式・値・参照先 [確定(命令)]

- 書式: 4 バイト。UESP `Oblivion Mod:FormID Fixup` は `XPCI | 4 | 0 | CELL` として CELL の FormID と記載。xEdit は `'Unused'` で target `[CELL]`、`wbRStruct('Unused',[XPCI,FULL])`。
- ACHR の XPCI 7 件の実データ（`v931_resolve.txt`、全件 `NAME, XPCI, FULL, DATA` の順、FULL は 1B `0x00`）:

```text
ACHR FormID   包む GRUP セル  XPCI 4B 値  解決先 (type, EDID)                  XPCI 宛の要素
0x00022518    0x00023776     0x0000085a  CELL  ToddTestForestTavern            （CELL レコード）
0x0002a09a    0x00023763     0x00023233  CELL  Hawkhaven02                    （CELL レコード）
0x0002a00d    0x00023763     0x00025262  CELL  CaldwynsDomain                 （CELL レコード）
0x00024416    0x00023763     0x00023233  CELL  Hawkhaven02                    （CELL レコード）
0x00024415    0x00023763     0x00025261  CELL  Hawkhaven                      （CELL レコード）
0x00024414    0x00023763     0x00025261  CELL  Hawkhaven                      （CELL レコード）
0x00024413    0x00023763     0x00025261  CELL  Hawkhaven                      （CELL レコード）
```

- REFR 側 XPCI 17 件も 17/17 が CELL レコードを指す（実測解決: `0x00000894`/`0x0000085a`/`0x00023ed7`/`0x00023233`/`0x0002864f`/`0x0002864b`/`0x00028635`/`0x00028bab`/`0x00027252`/`0x00000dc0`/`0x00000dbd`/`0x00000f76` など、12 種の distinct FormID すべて型 CELL）。ACHR 7 件の XPCI 値はすべて既存 CELL レコードの FormID に一致し、7/7 が CELL。
- exe の読み方: §1 の `0x425d2b cmp 0x49435058 → 0x425d30 je 0x425d62`。0x425d62 は 0x44fea0 を呼ぶだけ（`mov ecx,edi; call 0x44fea0; jmp 0x426251`）。4B を読む 0x450c20/0x4510e0 も、参照解決 0x46bb20 も呼ばない。したがって **exe は XPCI の 4B 値を消費しない（消費 0）**。しかも戻り先 0x4da021 の `call 0x44fea0` で次サブレコードまで前進するため、実データで直後に来る FULL も一緒にスキップされる。
- 依頼の「配置時パッケージ上書き」という意味は exe 命令・ESM 値からは確認できない。実データの 4B は 7/7 CELL FormID であり、パッケージ（PACK）参照ではない [確定(データ)]。exe はその値を無視する [確定(命令)]。

### 4. XLOD の 12B 実値と消費先 [確定(命令)]（実験データは [部分確定]）

- 12B = 3 個の IEEE-754 float（little endian）。ACHR 実測 1 件 `0x00017442` は `(0.055470019578933716, 0.0, 0.9984603524208069)`（hex `88 34 63 3d | 00 00 00 00 | 19 9b 7f 3f`、ノルム 1.0）。REFR 42,981 件は §1 のとおり平均ノルム 1.000158 の z≈1 の単位ベクトル群（TREE 42,723 件が主体）。
- 既定値: handler 0x425c1b は読む前に `buf = (0,0,0.97f)` を入れ、ctor 0x42a4c0 も `(0,0,0.97f)` で初期化する（定数 `0xa34f5c` の実値 `0.9700000286102295`）。
- 格納先: ExtraDataList の ExtraDistantData（type 0x18、オブジェクトサイズ 0x18、+0xc/+0x10/+0x14 が 3 float）。0x420100 は既存 type 0x18 を更新するか、0x42a4c0 で新規作成して 0x41e0a0 で list に追加する。
- 消費先: 参照側は 0 件（§1 の 5 通りの全数走査）。0x420100 は XLOD ローダ 0x425c44 と複製経路 0x4285e6 以外から呼ばれない。したがって Oblivion.exe 内では XLOD はロード・保存・複製されるだけで、通常描画・影・LOD 選択に読まれない（[確定(命令)]、静的解析の範囲）。
- 「LOD 用座標」という表現は当たっていない可能性が高い。xEdit 名は `Distant LOD Data`、内部クラス名は `ExtraDistantData`（3 floats、既定 z=0.97）で、座標（絶対/相対位置）ではなく単位ベクトル（主に +Z 向き）である。実際の配置座標・回転は DATA 24B のみ [確定(データ)]。

## 陰性対照

### 既読 3 種（NAME/DATA/XSCL）と未読 8 種の対比 [確定(命令)]

```text
タグ   現行 C++ 読み手 (esm_reader.cpp:1056-1088)   exe ローダ 0x4d9d00 の実消費                      格納先
NAME   :1059 ref.baseFormID=rec.getFormID("NAME")  4d9e84 cmp 0x454d414e → 4d9e8f..4d9e95 0x4510e0(4B)  [esi+0x1c] に解決 base ポインタ
                                                   → 4d9e9f..0x46bb20 解決（無ければ a46e18 ログ）      全 2190 件が NPC_ に解決
DATA   :1062-1070 pos/rot 6 float                   4d9dcb cmp 0x41544144 → 4d9ddc..4d9e24               [esi+0x20..0x34] に 6 float
                                                   0x450c20 で 0x18B 読み、6 dword を store             全 2190 件 24B
XSCL   :1072-1075 ref.scale=readF32                 4d9f36 cmp 0x4c435358 → 4d9f52: lea edx,[esi+0x38]   [esi+0x38] に 4B float
                                                   0x4510e0 で 4B 読み                                    8 件 4B
--- 未読 8 種 ---
EDID   関数内に無し                                  4d9e4b 比較→4d9e6b で読むが vtable+0xd8=0x6fdff0    スタブが true を返すのみ。store なし
                                                    (mov al,1; ret 4) に渡して破棄
FULL   関数内に無し                                  f2/0x4259e0 に FULL 比較なし（0x4da008 側）           ACHR 経路 0。他経路 CELL 0x4cd654 / XMRK 0x42b200 のみ
XESP   関数内に無し                                  425fc8→4260c6: 8B を 0x450c20→420280,420380           Extra 0x3f(+0xc=FormID,+0x10=flags byte)
XRGD   関数内に無し                                  425bdd→425c4e→497470: count=size/28, size%count==0     Extra 0x19、28B×N blob
XMRC   関数内に無し                                  425a59→425a64: 4B 0x4510e0→4206a0                      Extra 0x44(+0xc=FormID)
XHRS   関数内に無し                                  425eed→426120: 4B 0x4510e0→420860                      Extra 0x58(+0xc=FormID)
XPCI   関数内に無し                                  425d2b→425d62: 0x44fea0 のみ（read/store なし）         無し（消費 0）
XLOD   関数内に無し                                  425be4→425c1b: 12B 0x450c20→420100                    Extra 0x18(+0xc..+0x14=3 float)。参照側 0
```

- 対比の要点: 既読 3 種は「C++ の decode 行」と「exe ローダ 0x4d9d00 内の read/store 命令」が対で存在し、実データのサイズ（NAME 4B / DATA 24B / XSCL 4B）と一致する。未読 8 種のうち exe が値を保存するのは XESP/XRGD/XMRC/XHRS/XLOD の 5 種だが、その保存先は ExtraDataList の専用 ExtraData 型（0x3f/0x19/0x44/0x58/0x18）で、C++ 側はどれも decode していない。FULL は ACHR 経路で読まれず（他レコード種別の経路のみ）、XPCI はタグ認識のみで payload を読まない。
- 既読 3 種の exe 側消費が「実際に描画/配置へ渡る」ことの直接確認は、0x4d9d00 が [esi+0x20..0x38] に格納することまでを確認した（その後のレンダラ経路の全追跡は本レーンでは未実施）。

## 判定

1. 未読 8 種の意味特定: PASS（下記のとおり全 8 種を exe の読み手・格納先から同定。未確認は XRGD 28B 内部のフィールド意味のみ）。
   - EDID = EditorID（読込後スタブで破棄） / XESP = Enable Parent（FormID + oppositeState bit、Extra 0x3f） / XRGD = Ragdoll Data（28B×17/18/22、Extra 0x19） / XMRC = Merchant container FormID（REFR、Extra 0x44） / XHRS = Horse FormID（ACRE、Extra 0x58） / XPCI = タグ認識のみ・値消費 0（実データは CELL FormID） / FULL = ACHR/REFR ローダで消費 0（形式は文字列、CELL/XMRK 経路のみ消費） / XLOD = Distant LOD Data 3 float（Extra 0x18、参照側 0）。
2. 役割区分: PASS。配置成立に要る未読種別は 0 種。必須は既読 NAME/DATA（+XSCL）と GRUP ラベル。表示名は FULL（ただし ACHR では消費 0、実表示名は base NPC_ の FULL）。影は 0 種。LOD は XLOD が保存されるが参照 0 で通常描画・LOD に効かない。
3. XPCI 書式・実値: PASS。4B、実 7/7 が CELL FormID（ToddTestForestTavern / Hawkhaven02 / CaldwynsDomain / Hawkhaven 等）。exe 0x425d62 は read/store/参照解決を一切行わず、直後 FULL と共に前進スキップ。消費 0。
4. XLOD 切り分け: PASS。12B = 3 float、ACHR 1 件は `(0.055470019578933716, 0, 0.9984603524208069)`、REFR 42,981 件も z≈1 の単位ベクトル（平均ノルム 1.000158）。ExtraDistantData(type 0x18) に保存・複製されるが exe 内に読み出し命令なし。通常描画・影・LOD 選択には効かない [確定(命令)]。
5. 停止条件: PASS（不発火）。「消費 0 件の種別」は数え方で最大 3 種（XPCI、ACHR 経路の FULL、XLOD の参照先。XLOD はローダでの読込はあるが参照先 0）。4 種を超えないため停止しない。

## 未確認

- 実機・Windows 上での Oblivion.exe 実行による動的確認は未実施（read-only 制約、端末/adb 禁止）。したがって「XLOD が通常描画に効かない」「XPCI+FULL が二重前進でスキップされる」は静的解析とデータ一致に基づく [確定(命令)] であり、ランタイム観測の裏取りは無い。
- Ghidra インスタンスは `ghidra-mcp:list_instances` が `{"instances":[],"note":"No running Ghidra instances found."}` を返したため不使用（objdump + Python probe のみ）。
- XRGD の 28B 要素 1 個ごとの内部フィールド（行列/回転/何の値か）は未解析。476/504/616 = 17/18/22 × 28 と、パーサ 0x497470 が 28B 単位 blob として読むことのみ確認。
- XESP の第 2 dword の bytes[5..7]（例 raw `00000001`, `00579b00` の上位 3 バイト）が何由来か未確認。exe は `mov cl,[esp+4]` で bytes[4]（最下位 byte）のみ +0x10 に保存することを確認済み。
- XLOD の 3 float の物理的意味（Distant LOD の何のベクトルか）は未確認。xOBSE/xEdit の名称（ExtraDistantData / Distant LOD Data）とデータ分布（z≈1 の単位ベクトル、TREE 42,723 件）まで。[推測] 用途の断定は避ける。
- exe 全体の FULL 消費経路（CELL ローダ 0x4cd654、REFR XMRK 0x42b200）の下流のレンダリング利用は未追跡。ACHR 経路での消費 0 は確認済み。
- XESP/XMRC/XHRS/XRGD の getter 呼び出し先（0x4da2db 等、0x4defea 等、0x4de114 等）の下流全経路は未追跡。格納先 ExtraData 型と getter アドレス、呼び出し元アドレスまでは確認済み。
- xOBSE/xEdit のソースは外部資料として参照（`/tmp/opencode` の一時クローン/取得物は削除済み）。正典 exe の命令・データ実測とは別枠。

## 次

- v924 の ACHR 表の「XPCI/XMRC/XHRS/XRGD/XLOD/FULL/EDID/XESP = 捨てる」を、本レポートの exe 消費先（ExtraData 型 0x3f/0x19/0x44/0x58/0x18、XPCI/FULL は消費 0）で補強して `tmp/re/v924_npc_record_matrix.md` 側は参照リンクで更新する（本レーンでは v924 を編集しない）。
- 実装側チケット化するなら:
  - 配置・描画に効く既読 3 種（NAME/DATA/XSCL + GRUP 親セル）は現状維持で正しい。
  - XESP（enable parent）は出現条件として実装価値あり（Extra 0x3f の parent FormID + oppositeState bit 0x1）。
  - XMRC/XHRS/XRGD はゲームプレイ（売買/騎乗/物理）用で描画要件外。後回し。
  - XPCI/FULL は Oblivion.exe が消費しない（xEdit も Unused 扱い）ので未実装のままで妥当。XLOD は ExtraDistantData に保存されるが exe 内参照 0 のため、通常描画再現の優先度は低い。必要なら Construction Set / 外部 LOD ツール側の利用を別途確認する。
- XRGD の 28B 内部構造と XLOD のベクトル用途は、別チケット（#RE タグ）で必要なら深掘りする。

## 停止条件

- 該当なし（不発火）。消費 0 件の種別数は最大 3 種（XPCI、ACHR 経路の FULL、XLOD 参照先）で 4 以下。ローダ level で payload を読む種別まで含めれば消費 0 は XPCI の 1 種のみ。いずれにしても 4 種を超えない。
