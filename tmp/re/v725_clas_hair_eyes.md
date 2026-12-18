id: v725
title: v725 — CLAS playable bit の読み出し全量 / HAIR bit3 / EYES 残差
claim: 判定語: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0xB33A98, 0x51BEC0, 0xFB4, 0x597651, 0x406, 0x44D16A, 0x44D950, 0x44D9CC, 0x46bbb0, 0x59737A, 0x44D9AA, 0x44d30f
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。read-only。"}
  - {target: 0x60, status: hypothesis, text: "- 前提（再確認しない）: CLAS の playable は `form+0x60` bit0（DATA+0x28 bit0、v716 確定済み）。"}
  - {target: 0x51BEC0, status: hypothesis, text: "getter 本体（`0x51BEC0`）は `and al,1` の形。`bt` は使わない。"}
  - {target: 0x60, status: hypothesis, text: "51bec0: 8a 41 60              mov    al,BYTE PTR [ecx+0x60]"}
  - {target: 0x1, status: hypothesis, text: "51bec3: 24 01                 and    al,0x1"}
  - {target: 0x51bec0, status: hypothesis, text: "`call 0x51bec0` は `.text` 全体で **7 件**（grep 実測）。呼び出し側はすべて `test al,al` で分岐する。"}
  - {target: 0x44D16A, status: hypothesis, text: "| `0x44D16A` | `FUN_0044CF80` | アイコン解決。type `0x5`(CLAS) / `0x35`(WRLD) のときだけ bit0 を要求し、0 なら当該 form の処理を飛ばす |"}
  - {target: 0x505824, status: hypothesis, text: "| `0x505824` | `FUN_00505810`（ShowClassMenu impl, opcode `0x10D9`） | player の class が非 playable なら既定クラス `0x662750` に差し替えて ClassMenu を開く |"}
  - {target: 0x596BF6, status: hypothesis, text: "| `0x596BF6` | `FUN_00596BC0` | playable だけを数えて n 番目のクラスを返す（index→class） |"}
  - {target: 0x597373, status: hypothesis, text: "| `0x597373` | `FUN_00597340` | ClassMenu 一覧の再構築。**21/111 の選別はここ** |"}
  - {target: 0x597407, status: hypothesis, text: "| `0x597407` | `FUN_005973F0` | クラス確定。選択クラスが非 playable なら `0x51BED0` で bit0 を立てる |"}
  - {target: 0x597651, status: hypothesis, text: "| `0x597651` | `FUN_00597540` | 確定処理。非 playable なら FULL 名を `sCustomClassDefaultName`(`0xB38628`) で上書きしてから再構築 |"}
  - {target: 0x5DC138, status: hypothesis, text: "| `0x5DC138` | `FUN_005DBBD0`（StatsMenu） | player class が playable のときだけクラス名/アイコン block を処理 |"}
  - {target: 0x505810, status: hypothesis, text: "代表 raw（ShowClassMenu, `0x505810`）:"}
  - {target: 0xb333c4, status: hypothesis, text: "505810: 8b 0d c4 33 b3 00     mov    ecx,DWORD PTR ds:0xb333c4"}
  - {target: 0x5e3320, status: hypothesis, text: "50581b: e8 00 db 0d 00        call   0x5e3320"}
  - {target: 0x51bec0, status: hypothesis, text: "505824: e8 97 66 01 00        call   0x51bec0"}
  - {target: 0x50583a, status: hypothesis, text: "50582b: 75 0d                 jne    0x50583a"}
  - {target: 0xb333c4, status: hypothesis, text: "50582d: 8b 0d c4 33 b3 00     mov    ecx,DWORD PTR ds:0xb333c4"}
  - {target: 0x662750, status: hypothesis, text: "505833: e8 18 cf 15 00        call   0x662750"}
  - {target: 0x57aa20, status: hypothesis, text: "50583b: e8 e0 51 07 00        call   0x57aa20"}
  - {target: 0x44D155, status: hypothesis, text: "代表 raw（アイコン解決, `0x44D155`〜）:"}
  - {target: 0x4, status: hypothesis, text: "44d155: 0f b6 46 04           movzx  eax,BYTE PTR [esi+0x4]"}
  - {target: 0x5, status: hypothesis, text: "44d159: 83 f8 05              cmp    eax,0x5"}
  - {target: 0x44d168, status: hypothesis, text: "44d15c: 74 0a                 je     0x44d168"}
  - {target: 0x35, status: hypothesis, text: "44d15e: 83 f8 35              cmp    eax,0x35"}
  - {target: 0x44d177, status: hypothesis, text: "44d161: 75 14                 jne    0x44d177"}
  - {target: 0x44d30f, status: hypothesis, text: "44d163: e9 a7 01 00 00        jmp    0x44d30f"}
  - {target: 0x51bec0, status: hypothesis, text: "44d16a: e8 51 ed 0c 00        call   0x51bec0"}
  - {target: 0x44d30f, status: hypothesis, text: "44d171: 0f 84 98 01 00 00     je     0x44d30f"}
  - {target: 0x44D30F, status: hypothesis, text: "`0x44D30F` はループ末尾（`cmp DWORD PTR [esp+0x10],0x0`）で、ここへ飛ぶ＝その form を処理しない。この関数のエラーメッセージは `0xA38384` = `Icon missing for %s '%s'.` / `0xA383D4` = `Texture missing for %s '%s'.`。"}
  - {target: 0x51BED0, status: hypothesis, text: "setter（`0x51BED0`）は arg 0 で bit0 を **落とす**、arg 1 で立てる。"}
  - {target: 0x4, status: hypothesis, text: "51bed0: 80 7c 24 04 00        cmp    BYTE PTR [esp+0x4],0x0"}
  - {target: 0x51bede, status: hypothesis, text: "51bed5: 74 07                 je     0x51bede"}
  - {target: 0x60, status: hypothesis, text: "51bed7: 80 49 60 01           or     BYTE PTR [ecx+0x60],0x1"}
  - {target: 0x4, status: hypothesis, text: "51bee2: c2 04 00              ret    0x4"}
  - {target: 0x60, status: hypothesis, text: "51bede: 80 61 60 fe           and    BYTE PTR [ecx+0x60],0xfe"}
  - {target: 0x597415, status: hypothesis, text: "setter の呼び出しは 2 件。`0x597415`（`push 0x1` → 立てる）と `0x66D10F`（`push ebx`, `ebx=0` → 落とす）。後者は `0x4473A0([0xB33A98], [0xB37C88])` で得たクラスに対して呼ぶ（新規ゲーム初期化帯）。"}
  - {target: 0x60, status: hypothesis, text: "**inline 読みの否定**: `mov al,BYTE PTR [e..+0x60]` / `movzx e..,BYTE PTR [e..+0x60]` は getter 以外に 3 件だけ。"}
  - {target: 0x59A499, status: hypothesis, text: "- `0x59A499` は `movzx edx,BYTE PTR [ebx+0x60]` の後 `and edx,0x7f` で 7 bit の enum を読む（別クラス。値域 `esi-0x10` と比較）。"}
  - {target: 0x75CF9A, status: hypothesis, text: "- `0x75CF9A` / `0x75D186` は save/load のフィールドコピー（`[esi+0x58]`/`[esi+0x5c]` の 4 B と `[esi+0x60]` の 1 B を vt[+8] で書く）。bit 判定ではない。"}
  - {target: 00597340, status: hypothesis, text: "`FUN_00597340` は `[0xB33A98]+0x54`（CLAS 登録リスト）を辿り、`0x51BEC0` が真のノードだけを行にする。"}
  - {target: 0xb33a98, status: hypothesis, text: "59734e: a1 98 3a b3 00        mov    eax,ds:0xb33a98"}
  - {target: 0x54, status: hypothesis, text: "597357: 83 c0 54              add    eax,0x54"}
  - {target: 0xc, status: hypothesis, text: "59735a: 89 44 24 0c           mov    DWORD PTR [esp+0xc],eax"}
  - {target: 0x5973be, status: hypothesis, text: "59736f: 74 4d                 je     0x5973be"}
  - {target: 0x51bec0, status: hypothesis, text: "597373: e8 48 4b f8 ff        call   0x51bec0"}
  - {target: 0x5973af, status: hypothesis, text: "59737a: 74 33                 je     0x5973af"}
  - {target: 0x1c, status: hypothesis, text: "59737c: 8b 46 1c              mov    eax,DWORD PTR [esi+0x1c]"}
  - {target: 0x5971e0, status: hypothesis, text: "59739c: e8 3f fe ff ff        call   0x5971e0"}
  - {target: 0x1, status: hypothesis, text: "5973a1: 83 c3 01              add    ebx,0x1"}
  - {target: 0x10, status: hypothesis, text: "5973af: 8b 54 24 10           mov    edx,DWORD PTR [esp+0x10]"}
  - {target: 0x4, status: hypothesis, text: "5973b3: 8b 42 04              mov    eax,DWORD PTR [edx+0x4]"}
  - {target: 0x597367, status: hypothesis, text: "5973bc: 75 a9                 jne    0x597367"}
  - {target: 0x59737A, status: hypothesis, text: "- `0x59737A je 0x5973AF` が bit0=0 の除外。行生成 `0x5971E0` と index 加算 `0x5973A1` の両方を飛ばす。"}
  - {target: 0x596c09, status: hypothesis, text: "596bf0: 7f 17                 jg     0x596c09"}
  - {target: 0x51bec0, status: hypothesis, text: "596bf6: e8 c5 52 f8 ff        call   0x51bec0"}
  - {target: 0x596c02, status: hypothesis, text: "596bfd: 74 03                 je     0x596c02"}
  - {target: 0x1, status: hypothesis, text: "596bff: 83 c3 01              add    ebx,0x1"}
  - {target: 0x4, status: hypothesis, text: "596c02: 8b 76 04              mov    esi,DWORD PTR [esi+0x4]"}
  - {target: 0x597340, status: hypothesis, text: "**呼び出し元**: `call 0x597340` は 2 件のみ。"}
  - {target: 0x5974CA, status: hypothesis, text: "- `0x5974CA`（`FUN_005973F0` 内）"}
  - {target: 0x597679, status: hypothesis, text: "- `0x597679`（`FUN_00597540` 内）。この関数は ClassMenu そのもの:"}
  - {target: 0x406, status: hypothesis, text: "597541: 68 06 04 00 00        push   0x406"}
  - {target: 0x589b70, status: hypothesis, text: "597546: e8 25 26 ff ff        call   0x589b70"}
  - {target: 0xa6b53c, status: hypothesis, text: "597578: 68 3c b5 a6 00        push   0xa6b53c"}
  - {target: 0x406, status: hypothesis, text: "`0x406` は ClassMenu の menu id、`0xA6B53C` は `Data\\Menus\\Chargen\\class_menu.xml`。→ 21/111 の選別は **ClassMenu 専用**（汎用 CLAS 列挙ではない）`[確定(命令)]`。"}
  - {target: 00597340, status: hypothesis, text: "- chargen 以外への影響: `FUN_00597340` を通る入口は ClassMenu だけで、ShowClassMenu（script opcode `0x10D9`）からも同じメニューが開く。ゲーム中の他画面（StatsMenu 等）は単一クラスの bit0 を見るのみで、111 件の列挙は行わない。"}
  - {target: 0x44D9AA, status: hypothesis, text: "**リストの充填**（EYES と同経路。§4-E2 と同一の dispatcher）: 型 5(CLAS) は `0x44D9AA` の `lea ecx,[edi+0x54]` で `+0x54` に登録される。`0x54` が ClassMenu の読むリストと一致する。"}
  - {target: 0x51FDA0, status: hypothesis, text: "**フラグは dword ではなく 1 byte**。HAIR の ctor `0x51FDA0` が `DATA` をサイズ 1 で `[form+0x48]` に束ねる。"}
  - {target: 0x1, status: hypothesis, text: "51fdd4: 6a 01                 push   0x1"}
  - {target: 0x48, status: hypothesis, text: "51fdd6: 8d 46 48              lea    eax,[esi+0x48]"}
  - {target: 0x46bbb0, status: hypothesis, text: "51fddc: e8 cf bd f4 ff        call   0x46bbb0"}
  - {target: 0x46BBB0, status: hypothesis, text: "`0x46BBB0` は `push 0x41544144`（`\"DATA\"`）でサブレコードを登録する（`0x46BBE4`）。よって `[hair+0x48]` は HAIR.DATA の 1 byte そのもの。"}
  - {target: 0051FE90, status: hypothesis, text: "bit3 の読みは getter `FUN_0051FE90`（`shr`+`and`。即値 `test ...,0x8` ではない）。"}
  - {target: 0x48, status: hypothesis, text: "51fe90: 0f b6 41 48           movzx  eax,BYTE PTR [ecx+0x48]"}
  - {target: 0x3, status: hypothesis, text: "51fe94: c1 e8 03              shr    eax,0x3"}
  - {target: 0x1, status: hypothesis, text: "51fe97: 24 01                 and    al,0x1"}
  - {target: 0x51fe90, status: hypothesis, text: "`call 0x51fe90` は 4 件。分岐先はすべて **髪色 UI のラベル/enabled** で、一覧からの除外ではない。"}
  - {target: 0x5C350F, status: hypothesis, text: "| `0x5C350F` | `FUN_005C34D0` | `je` を取らず `0x5C356E fld1` → `0x5C3574 push 0xFBB` → SetFloat = **user13(enabled)=1.0**。続けて `0xA36430`(`\" \"`) を label に SetStr | `0x5C3700` へ。RGB slider を page 5–7 に移し、3 値を packed color に合成 |"}
  - {target: 0x5C5E31, status: hypothesis, text: "| `0x5C5E31` | `FUN_005C5C30` | `0x5C5E6E`: `push 0xA2F7EC`（空文字）→ tile `0xFB4` | `push [0xB394D8]`（色名）→ tile `0xFB4` |"}
  - {target: 0x5C61A3, status: hypothesis, text: "| `0x5C61A3` | `FUN_005C5F00` | `0x5C624A`: `push 0xA2F7EC` → tile `0xFB4` | パレット名 `[esi+0x930+idx*8]` を tile `0xFB4` |"}
  - {target: 0x5CBCB6, status: hypothesis, text: "| `0x5CBCB6` | `FUN_005CA010` | `0x5CBD67`: `push 0xA36430`(`\" \"`) + `0x578ED0` | 色名を tile `0xFB4` |"}
  - {target: 0x5C5E2B, status: hypothesis, text: "代表 raw（`0x5C5E2B`〜）:"}
  - {target: 0x1c8, status: hypothesis, text: "5c5e2b: 8b 8d c8 01 00 00     mov    ecx,DWORD PTR [ebp+0x1c8]"}
  - {target: 0x51fe90, status: hypothesis, text: "5c5e31: e8 5a a0 f5 ff        call   0x51fe90"}
  - {target: 0x5c5e6e, status: hypothesis, text: "5c5e38: 75 34                 jne    0x5c5e6e"}
  - {target: 0xb394d8, status: hypothesis, text: "5c5e3a: a1 d8 94 b3 00        mov    eax,ds:0xb394d8"}
  - {target: 0xb39330, status: hypothesis, text: "5c5e6e: a1 30 93 b3 00        mov    eax,ds:0xb39330"}
  - {target: 0xa2f7ec, status: hypothesis, text: "5c5e73: 68 ec f7 a2 00        push   0xa2f7ec"}
  - {target: 0xfb4, status: hypothesis, text: "5c5e78: 68 b4 0f 00 00        push   0xfb4"}
  - {target: 0x30, status: hypothesis, text: "#### E1. `[eyes+0x30]` の由来 → EYES.DATA byte（前進）"}
  - {target: 0x30, status: hypothesis, text: "EYES の ctor 側で `DATA` をサイズ 1 で `[form+0x30]` に束ねている。"}
  - {target: 0x1, status: hypothesis, text: "51ed5d: 6a 01                 push   0x1"}
  - {target: 0x30, status: hypothesis, text: "51ed5f: 8d 46 30              lea    eax,[esi+0x30]"}
  - {target: 0x46bbb0, status: hypothesis, text: "51ed65: e8 46 ce f4 ff        call   0x46bbb0"}
  - {target: 0x30, status: hypothesis, text: "51ed80: 8a 41 30              mov    al,BYTE PTR [ecx+0x30]"}
  - {target: 0x1, status: hypothesis, text: "51ed83: 24 01                 and    al,0x1"}
  - {target: 0x51EFD0, status: hypothesis, text: "`formType=8`(EYES) を書く ctor は `0x51EFD0`（`0x51F040 c6 46 04 08`）で、factory から call される（`0x44850E` / `0x44AD2C`）。ただし `0x51ED40` への直接 `call` は 0 件（vtable/間接経路）。→ 束縛命令は存在するが経路は間接なので `[部分確定]`（v666 の `[未確定]` から前進）。"}
  - {target: 0xB33A98, status: hypothesis, text: "#### E2. グローバル eyes リスト `[0xB33A98]+0x3C` の構築元 → 確定"}
  - {target: 0044DCF0, status: hypothesis, text: "レコードローダ `FUN_0044DCF0` の `this` は `[0xB33A98]`（呼び出し元 3 箇所が `mov ecx,ds:0xb33a98` してから call: `0x45BFCE` / `0x461469` / `0x4D14E5`、関数先頭 `0x44DD2F mov DWORD PTR [ebp-0x14],ecx`）。"}
  - {target: 0x44E578, status: hypothesis, text: "generic ケースは `0x44E578` → `0x447DF0`(new) → `0x447050`(parse) → `0x44D950`(register)。`0x44D950` は型番号でジャンプテーブルを引く。"}
  - {target: 0x4, status: hypothesis, text: "44d963: 0f b6 46 04           movzx  eax,BYTE PTR [esi+0x4]"}
  - {target: 0xfffffffc, status: hypothesis, text: "44d967: 83 c0 fc              add    eax,0xfffffffc"}
  - {target: 0x3f, status: hypothesis, text: "44d96a: 83 f8 3f              cmp    eax,0x3f"}
  - {target: 0x44dca8, status: hypothesis, text: "44d974: 0f b6 80 a8 dc 44 00  movzx  eax,BYTE PTR [eax+0x44dca8]"}
  - {target: 0x44dc44, status: hypothesis, text: "44d97b: ff 24 85 44 dc 44 00  jmp    DWORD PTR [eax*4+0x44dc44]"}
  - {target: 0x44D9CC, status: hypothesis, text: "テーブル実読（EXE 直接）で type 8 → slot 4 → `0x44D9CC`、type 5 → slot 1 → `0x44D9AA`、type 7 → slot 3 → `0x44D9BB`、type 9 → slot 5 → `0x44D9DD`。"}
  - {target: 0x3c, status: hypothesis, text: "44d9cc: 8d 4f 3c              lea    ecx,[edi+0x3c]      ; EYES(8)"}
  - {target: 0x446cb0, status: hypothesis, text: "44d9d0: e8 db 92 ff ff        call   0x446cb0"}
  - {target: 0x54, status: hypothesis, text: "44d9aa: 8d 4f 54              lea    ecx,[edi+0x54]      ; CLAS(5)"}
  - {target: 0x34, status: hypothesis, text: "44d9bb: 8d 4f 34              lea    ecx,[edi+0x34]      ; HAIR(7)"}
  - {target: 0x44, status: hypothesis, text: "44d9dd: 8d 4f 44              lea    ecx,[edi+0x44]      ; RACE(9)"}
  - {target: 0xB33A98, status: hypothesis, text: "→ EYES リストは **ESM ロード時に型 8 の全レコードが `[0xB33A98]+0x3C` へ登録される**。`0x5C7E3D` のフォールバックはこのリストを辿り、`[+0x28] == 0xA549D8`（`Characters\\Eyes\\EyeDefault.dds`）の要素を採る。"}
  - {target: 0xb33a98, status: hypothesis, text: "5c7e3d: a1 98 3a b3 00        mov    eax,ds:0xb33a98"}
  - {target: 0x3c, status: hypothesis, text: "5c7e42: 83 c0 3c              add    eax,0x3c"}
  - {target: 0x28, status: hypothesis, text: "5c7e57: 8b 45 28              mov    eax,DWORD PTR [ebp+0x28]"}
  - {target: 0xa549d8, status: hypothesis, text: "5c7e63: 68 d8 49 a5 00        push   0xa549d8"}
  - {target: 0x98262d, status: hypothesis, text: "5c7e69: e8 bf a7 3b 00        call   0x98262d"}
  - {target: 0x3c, status: hypothesis, text: "`[確定(命令)]`。**v691 U-2 の「`add reg,0x3c` は read 2 件のみ」を訂正**: 書き手は `add` ではなく `lea ecx,[edi+0x3c]`（`0x44D9CC`）なので、`add` だけの検索では見えなかった。"}
  - {target: 0xB33A98, status: hypothesis, text: "#### E3. `0xB33A98` のクラス名 → 静的 RTTI 不可"}
  - {target: 0x446D80, status: hypothesis, text: "ctor `0x446D80` は先頭メンバをヒープ確保で入れる（静的 vtable を書かない）。"}
  - {target: 0x10, status: hypothesis, text: "446f30: 6a 10                 push   0x10"}
  - {target: 0x401f00, status: hypothesis, text: "446f32: e8 c9 af fb ff        call   0x401f00"}
  - {target: 0x4b23a0, status: hypothesis, text: "446f4b: e8 50 b4 06 00        call   0x4b23a0"}
  - {target: 0x5528F0, status: hypothesis, text: "`0x5528F0` は 2 回×N の行列合成（stride `0x18`、`imul`、`0x527160` / `0x5520E0`）で、既定値テーブルではない。"}
  - {target: 0x4, status: hypothesis, text: "552915: 8d 70 04              lea    esi,[eax+0x4]"}
  - {target: 0x18, status: hypothesis, text: "552918: c7 44 24 18 02 00 00  mov    DWORD PTR [esp+0x18],0x2"}
  - {target: 0x527160, status: hypothesis, text: "552946: e8 15 48 fd ff        call   0x527160"}
  - {target: 0x5520e0, status: hypothesis, text: "55294e: e8 8d f7 ff ff        call   0x5520e0"}
  - {target: 0x5273A0, status: hypothesis, text: "`0x5273A0` は `fld DWORD PTR ds:0xb362d4` で範囲値を読み、`0x18` stride の配列を 2 本作って `0x553B70` 等へ渡すオーケストレータ。先頭 40 行に rand 系の直接 call は無い。"}
  - {target: 0x552880, status: hypothesis, text: "527418: e8 63 b4 02 00        call   0x552880"}
  - {target: 0xb362d4, status: hypothesis, text: "52741d: d9 05 d4 62 b3 00     fld    DWORD PTR ds:0xb362d4"}
  - {target: 0x553b70, status: hypothesis, text: "52743b: e8 30 c7 02 00        call   0x553b70"}
  - {target: 005C3E10, status: hypothesis, text: "`FUN_005C3E10` は `[actor+0xE8]+0xA8`（race の ENAM リスト）を先頭から辿り、`0x51ED80` が真の要素だけ数えて `[chargen+0x87C]` と比較する。clamp は無い。"}
  - {target: 0xa8, status: hypothesis, text: "5c3e81: 8d b0 a8 00 00 00     lea    esi,[eax+0xa8]"}
  - {target: 0x51ed80, status: hypothesis, text: "5c3ea6: e8 d5 ae f5 ff        call   0x51ed80"}
  - {target: 0x1, status: hypothesis, text: "5c3eaf: 83 c5 01              add    ebp,0x1"}
  - {target: 0x87c, status: hypothesis, text: "5c3eb2: 3b af 7c 08 00 00     cmp    ebp,DWORD PTR [edi+0x87c]"}
  - {target: 0x28, status: hypothesis, text: "| CLAS | `CLAS.DATA` byte `+0x28` の **bit0**（form 上は `+0x60` bit0）。ESM 111 件のうち bit0=1 の 21 件だけを一覧にする。確定時に選択クラスへ bit0 を立て、新規ゲーム初期化では `[0xB37C88]` のクラスだけ bit0 を落とす | `[確定(命令)]` |"}
  - {target: 0x48, status: hypothesis, text: "| HAIR | `HAIR.DATA` **1 byte**（form 上 `+0x48`）。bit0=usable、bit1=not-male、bit2=not-female が候補条件。bit3(0x08) は**色名ラベル抑制のみ**（候補・件数に無関係） | `[確定(命令)]` |"}
  - {target: 0x30, status: hypothesis, text: "| EYES | `EYES.DATA` **1 byte**（form 上 `+0x30`）の bit0 が usable。候補は `RACE.ENAM`（`race+0xA8`）、空ならグローバル `[0xB33A98]+0x3C` から icon が `EyeDefault.dds` の要素。性別フィルタ無し | `[確定(命令)]`（DATA 束縛は `[部分確定]`） |"}
  - {target: 0x44D16A, status: hypothesis, text: "| playable bit0 の読み出し site | **7 件**（`0x44D16A` / `0x505824` / `0x596BF6` / `0x597373` / `0x597407` / `0x597651` / `0x5DC138`）。すべて getter `0x51BEC0` 経由 | §1 `[確定(命令)]` |"}
  - {target: 00597340, status: hypothesis, text: "| 21/111 の選別 | `FUN_00597340` の `0x59737A je`（bit0=0 で行を作らない）。定数 21/111 はコードに無く ESM データ由来 | §2 `[確定(命令)]` |"}
  - {target: 0x406, status: hypothesis, text: "| 選別ループの適用範囲 | ClassMenu 専用（`class_menu.xml`、menu `0x406`）。他の bit0 読みは単一フォームのゲートで、列挙しない | §2 `[確定(命令)]` |"}
  - {target: 0x48, status: hypothesis, text: "| HAIR フラグの幅 | **1 byte**（`DATA` size=1 → `+0x48`）。dword ではない | §3 `[確定(命令)]` |"}
  - {target: 0x30, status: hypothesis, text: "| EYES.DATA → `[+0x30]` | `DATA` size=1 を `+0x30` に束縛（`0x51ED5D`）。述語は bit0 | E1 `[部分確定]` |"}
  - {target: 0x44D950, status: hypothesis, text: "| グローバル EYES リスト | `0x44D950` の型 8 → `lea [edi+0x3c]`。ESM ロード時に構築 | E2 `[確定(命令)]` |"}
  - {target: 0xB33A98, status: hypothesis, text: "| `0xB33A98` のクラス名 | データハンドラ。静的 RTTI 無し | E3 `[部分確定]` |"}
  - {target: 0x59737A, status: hypothesis, text: "- **N1（bit0=0 は行にならない）** `[確定(命令)]`: `0x59737A je 0x5973AF` で `0x5971E0`（行生成）と `0x5973A1 add ebx,1` の両方を飛ばす。90 件の非 playable クラスは一覧に入らない。コードに 21/111 の定数が無いことも同時に示す。"}
  - {target: 0x48, status: hypothesis, text: "- **N2（bit3 の直接 test は存在しない）** `[確定(命令)(negative)]`: `(test|and|or|bt) (BYTE|DWORD) PTR [e..+0x48]` の grep で、`[esp+...]` を除く `[reg+0x48]` のヒットは `0x520011` の `test BYTE PTR [esi+0x48],0x4` と `0x520017` の `...,0x2` のみ（性別ビット）。`0x8` の即値テストは 0 件。bit3 は getter の `shr 3` 経由だけ。"}
  - {target: 0x5C84CC, status: hypothesis, text: "- **N3（bit3 は候補選別に入らない）** `[確定(命令)]`: hair の適格ループは `0x5C84CC call 0x51fe80` → `0x5C84E0 call 0x51ffd0`、および `0x5C86B4 call 0x51fe80` → `0x5C86C4 call 0x51ffd0` だけで、`0x51fe90` を呼ばない。"}
  - {target: 0x51bec0, status: hypothesis, text: "- **N4（getter は 7 件で打ち止め）** `[確定(命令)]`: `call 0x51bec0` の grep は 7 件。8 件目は無い。inline の `[reg+0x60]` byte 読み 3 件はいずれも別構造体（§1）。"}
  - {target: 0xB33A98, status: hypothesis, text: "- **N5（先行裁定の否定）** `[確定(命令)]`: v691 U-2 の「`[0xB33A98]+0x3C` は read 2 件のみ」は検索語（`add reg,0x3c`）の取りこぼし。書き手は `0x44D9CC` の `lea ecx,[edi+0x3c]`。"}
  - {target: 0x51FFD0, status: hypothesis, text: "- **N6（bit3 は除外ではない）** `[確定(命令)]`: bit3=1 の 4 分岐はいずれも `SetStr`/`SetFloat` に落ちる。リスト走査・件数カウンタ・`0x51FFD0` への入力は無い。"}
  - {target: 0x30, status: hypothesis, text: "- `[eyes+0x30]` の `DATA` 束縛は `0x51ED40` 内にあり、同関数への直接 `call` が 0 件（vtable/間接）。経路の特定は未了（束縛命令自体は確認済み）。"}
  - {target: 0x08, status: hypothesis, text: "- HAIR の bit3 が立つ 4 レコード（`0x08`/`0x09`/`0x0b`/`0x0d`）の意味（固定色か、色変更不可か）。効果は表示のみと確定。"}
  - {target: 0xB33A98, status: hypothesis, text: "- `0xB33A98` の RTTI 名（静的 vtable 無し）。"}
  - {target: 0x44D16A, status: hypothesis, text: "- v261 §該当行は site `0x44D16A` を `FUN_0044CDF0` に帰属するが、raw では `0x44CF74`〜`0x44CF7F` が `int3` パディングで、`0x44CF80` が関数先頭。site の所属は `FUN_0044CF80`。"}
  - {target: 00597340, status: hypothesis, text: "- v261 の「`FUN_00597340/73F0/7651`」は、site `0x597651` の所属関数を `0x597651` と誤記したもの。実際は `FUN_00597540`（先頭 `0x597540`）。"}
  - {target: 0x4, status: hypothesis, text: "- v638 §C-1-5 は hair の性別ビットを bit2/bit4 とするが、v670 と raw（`test ...,0x4` / `...,0x2`）に従い **bit1=not-male / bit2=not-female** が正。"}
  - {target: 0xB33A98, status: hypothesis, text: "- v671 本体の未確定は `0xB33A98` のクラス名を未確定とするが、v691 は `TESDataHandler` と記載。EXE 単独では RTTI が取れないため `[部分確定]` で据え置く。"}
  - {target: 0x44DCA8, status: hypothesis, text: "- 手法: `objdump_text.txt` / `addr_index.tsv` の grep と slice 読み。関数境界は「`int3` パディング直後の命令」を python で走査。ジャンプテーブル（`0x44DCA8` / `0x44DC44`）と PE セクションは python で EXE を直接読み。書き込みなし。"}
  - {target: 0x44D9CC, status: hypothesis, text: "- 本稿の新規: EYES リストの書き手 `0x44D9CC`、HAIR/EYES の `DATA`→`+0x48`/`+0x30` 束縛（`0x46BBB0` size=1）、ClassMenu 一覧の充填元 `0x44D9AA`（型 5）。"}
  - {target: 0x51BEC0, status: hypothesis, text: "- v725: **CLAS playable bit0 の読みは getter `0x51BEC0` の 7 site に集約**（`0x44D16A`/`0x505824`/`0x596BF6`/`0x597373`/`0x597407`/`0x597651`/`0x5DC138`）、**21/111 の選別は `FUN_00597340`（ClassMenu `0x406`）の `0x59737A je`**、**HAIR.DATA は 1 byte（`+0x48`）で bit3 は色名ラベル抑制のみ（候補除外なし）**、**EYES.DATA は `+0x30` の bit0、グローバル EYES リストは `0x44D950` 型 8 → `lea [edi+0x3c]` で ESM ロード時に構築**（v691 U-2 の「read のみ」を訂正）。残: `+0x30` 束縛の間接経路・`0xB33A98` の RTTI 名・v660 A1/A2。"}
値表: claims.tsv#39821-39985, targets.tsv

# v725 — CLAS playable bit の読み出し全量 / HAIR bit3 / EYES 残差

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。read-only。
- 手法: `/mnt/d/re/objdump_text.txt`（`.text` 逆アセンブル）と `/mnt/d/re/addr_index.tsv` の grep、該当行の slice 読み。ジャンプテーブル・PE セクションは python で EXE を直接読み（probe 相当、書き込みなし）。Ghidra 不使用。
- 範囲は半開区間。アドレスは 6 桁。raw objdump 行は表示された文字列をそのまま貼る。
- 判定語: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。
- 前提（再確認しない）: CLAS の playable は `form+0x60` bit0（DATA+0x28 bit0、v716 確定済み）。

---

## 事実

### 1. playable bit の getter と読み出し site（全 7 件）

getter 本体（`0x51BEC0`）は `and al,1` の形。`bt` は使わない。

```
51bec0:	8a 41 60             	mov    al,BYTE PTR [ecx+0x60]
51bec3:	24 01                	and    al,0x1
51bec5:	c3                   	ret
```

`call 0x51bec0` は `.text` 全体で **7 件**（grep 実測）。呼び出し側はすべて `test al,al` で分岐する。

| site | 所属関数（int3 境界で確定） | 何をするか |
|---|---|---|
| `0x44D16A` | `FUN_0044CF80` | アイコン解決。type `0x5`(CLAS) / `0x35`(WRLD) のときだけ bit0 を要求し、0 なら当該 form の処理を飛ばす |
| `0x505824` | `FUN_00505810`（ShowClassMenu impl, opcode `0x10D9`） | player の class が非 playable なら既定クラス `0x662750` に差し替えて ClassMenu を開く |
| `0x596BF6` | `FUN_00596BC0` | playable だけを数えて n 番目のクラスを返す（index→class） |
| `0x597373` | `FUN_00597340` | ClassMenu 一覧の再構築。**21/111 の選別はここ** |
| `0x597407` | `FUN_005973F0` | クラス確定。選択クラスが非 playable なら `0x51BED0` で bit0 を立てる |
| `0x597651` | `FUN_00597540` | 確定処理。非 playable なら FULL 名を `sCustomClassDefaultName`(`0xB38628`) で上書きしてから再構築 |
| `0x5DC138` | `FUN_005DBBD0`（StatsMenu） | player class が playable のときだけクラス名/アイコン block を処理 |

代表 raw（ShowClassMenu, `0x505810`）:

```
505810:	8b 0d c4 33 b3 00    	mov    ecx,DWORD PTR ds:0xb333c4
50581b:	e8 00 db 0d 00       	call   0x5e3320
505820:	8b f0                	mov    esi,eax
505822:	8b ce                	mov    ecx,esi
505824:	e8 97 66 01 00       	call   0x51bec0
505829:	84 c0                	test   al,al
50582b:	75 0d                	jne    0x50583a
50582d:	8b 0d c4 33 b3 00    	mov    ecx,DWORD PTR ds:0xb333c4
505833:	e8 18 cf 15 00       	call   0x662750
505838:	8b f0                	mov    esi,eax
50583a:	56                   	push   esi
50583b:	e8 e0 51 07 00       	call   0x57aa20
```

代表 raw（アイコン解決, `0x44D155`〜）:

```
44d155:	0f b6 46 04          	movzx  eax,BYTE PTR [esi+0x4]
44d159:	83 f8 05             	cmp    eax,0x5
44d15c:	74 0a                	je     0x44d168
44d15e:	83 f8 35             	cmp    eax,0x35
44d161:	75 14                	jne    0x44d177
44d163:	e9 a7 01 00 00       	jmp    0x44d30f
44d168:	8b ce                	mov    ecx,esi
44d16a:	e8 51 ed 0c 00       	call   0x51bec0
44d16f:	84 c0                	test   al,al
44d171:	0f 84 98 01 00 00    	je     0x44d30f
```

`0x44D30F` はループ末尾（`cmp DWORD PTR [esp+0x10],0x0`）で、ここへ飛ぶ＝その form を処理しない。この関数のエラーメッセージは `0xA38384` = `Icon missing for %s '%s'.` / `0xA383D4` = `Texture missing for %s '%s'.`。

setter（`0x51BED0`）は arg 0 で bit0 を **落とす**、arg 1 で立てる。

```
51bed0:	80 7c 24 04 00       	cmp    BYTE PTR [esp+0x4],0x0
51bed5:	74 07                	je     0x51bede
51bed7:	80 49 60 01          	or     BYTE PTR [ecx+0x60],0x1
51bee2:	c2 04 00             	ret    0x4
51bede:	80 61 60 fe          	and    BYTE PTR [ecx+0x60],0xfe
```

setter の呼び出しは 2 件。`0x597415`（`push 0x1` → 立てる）と `0x66D10F`（`push ebx`, `ebx=0` → 落とす）。後者は `0x4473A0([0xB33A98], [0xB37C88])` で得たクラスに対して呼ぶ（新規ゲーム初期化帯）。

**inline 読みの否定**: `mov al,BYTE PTR [e..+0x60]` / `movzx e..,BYTE PTR [e..+0x60]` は getter 以外に 3 件だけ。

- `0x59A499` は `movzx edx,BYTE PTR [ebx+0x60]` の後 `and edx,0x7f` で 7 bit の enum を読む（別クラス。値域 `esi-0x10` と比較）。
- `0x75CF9A` / `0x75D186` は save/load のフィールドコピー（`[esi+0x58]`/`[esi+0x5c]` の 4 B と `[esi+0x60]` の 1 B を vt[+8] で書く）。bit 判定ではない。

→ CLAS の playable 読みは getter 1 本に集約されている `[確定(命令)]`。

### 2. 21/111 の選別ループ（ClassMenu 一覧）

`FUN_00597340` は `[0xB33A98]+0x54`（CLAS 登録リスト）を辿り、`0x51BEC0` が真のノードだけを行にする。

```
59734e:	a1 98 3a b3 00       	mov    eax,ds:0xb33a98
597357:	83 c0 54             	add    eax,0x54
59735a:	89 44 24 0c          	mov    DWORD PTR [esp+0xc],eax
59736b:	8b 30                	mov    esi,DWORD PTR [eax]
59736d:	85 f6                	test   esi,esi
59736f:	74 4d                	je     0x5973be
597371:	8b ce                	mov    ecx,esi
597373:	e8 48 4b f8 ff       	call   0x51bec0
597378:	84 c0                	test   al,al
59737a:	74 33                	je     0x5973af
59737c:	8b 46 1c             	mov    eax,DWORD PTR [esi+0x1c]
59739c:	e8 3f fe ff ff       	call   0x5971e0
5973a1:	83 c3 01             	add    ebx,0x1
5973af:	8b 54 24 10          	mov    edx,DWORD PTR [esp+0x10]
5973b3:	8b 42 04             	mov    eax,DWORD PTR [edx+0x4]
5973b6:	85 c0                	test   eax,eax
5973bc:	75 a9                	jne    0x597367
```

- `0x59737A je 0x5973AF` が bit0=0 の除外。行生成 `0x5971E0` と index 加算 `0x5973A1` の両方を飛ばす。
- コード中に **定数 21 も 111 も無い**。閾値はデータ側（CLAS 111 件 / bit0=1 が 21 件、v716 ESM 実測）。
- index→クラスは同じリストを数え直す `FUN_00596BC0`:

```
596be8:	8b 06                	mov    eax,DWORD PTR [esi]
596bee:	3b dd                	cmp    ebx,ebp
596bf0:	7f 17                	jg     0x596c09
596bf2:	8b f8                	mov    edi,eax
596bf4:	8b cf                	mov    ecx,edi
596bf6:	e8 c5 52 f8 ff       	call   0x51bec0
596bfb:	84 c0                	test   al,al
596bfd:	74 03                	je     0x596c02
596bff:	83 c3 01             	add    ebx,0x1
596c02:	8b 76 04             	mov    esi,DWORD PTR [esi+0x4]
```

**呼び出し元**: `call 0x597340` は 2 件のみ。

- `0x5974CA`（`FUN_005973F0` 内）
- `0x597679`（`FUN_00597540` 内）。この関数は ClassMenu そのもの:

```
597540:	51                   	push   ecx
597541:	68 06 04 00 00       	push   0x406
597546:	e8 25 26 ff ff       	call   0x589b70
597578:	68 3c b5 a6 00       	push   0xa6b53c
```

`0x406` は ClassMenu の menu id、`0xA6B53C` は `Data\Menus\Chargen\class_menu.xml`。→ 21/111 の選別は **ClassMenu 専用**（汎用 CLAS 列挙ではない）`[確定(命令)]`。

- chargen 以外への影響: `FUN_00597340` を通る入口は ClassMenu だけで、ShowClassMenu（script opcode `0x10D9`）からも同じメニューが開く。ゲーム中の他画面（StatsMenu 等）は単一クラスの bit0 を見るのみで、111 件の列挙は行わない。

**リストの充填**（EYES と同経路。§4-E2 と同一の dispatcher）: 型 5(CLAS) は `0x44D9AA` の `lea ecx,[edi+0x54]` で `+0x54` に登録される。`0x54` が ClassMenu の読むリストと一致する。

### 3. HAIR のフラグ bit3

**フラグは dword ではなく 1 byte**。HAIR の ctor `0x51FDA0` が `DATA` をサイズ 1 で `[form+0x48]` に束ねる。

```
51fdd4:	6a 01                	push   0x1
51fdd6:	8d 46 48             	lea    eax,[esi+0x48]
51fdd9:	50                   	push   eax
51fdda:	8b ce                	mov    ecx,esi
51fddc:	e8 cf bd f4 ff       	call   0x46bbb0
```

`0x46BBB0` は `push 0x41544144`（`"DATA"`）でサブレコードを登録する（`0x46BBE4`）。よって `[hair+0x48]` は HAIR.DATA の 1 byte そのもの。

bit3 の読みは getter `FUN_0051FE90`（`shr`+`and`。即値 `test ...,0x8` ではない）。

```
51fe90:	0f b6 41 48          	movzx  eax,BYTE PTR [ecx+0x48]
51fe94:	c1 e8 03             	shr    eax,0x3
51fe97:	24 01                	and    al,0x1
51fe99:	c3                   	ret
```

`call 0x51fe90` は 4 件。分岐先はすべて **髪色 UI のラベル/enabled** で、一覧からの除外ではない。

| site | 所属関数 | bit3=1 のとき | bit3=0 のとき |
|---|---|---|---|
| `0x5C350F` | `FUN_005C34D0` | `je` を取らず `0x5C356E fld1` → `0x5C3574 push 0xFBB` → SetFloat = **user13(enabled)=1.0**。続けて `0xA36430`(`" "`) を label に SetStr | `0x5C3700` へ。RGB slider を page 5–7 に移し、3 値を packed color に合成 |
| `0x5C5E31` | `FUN_005C5C30` | `0x5C5E6E`: `push 0xA2F7EC`（空文字）→ tile `0xFB4` | `push [0xB394D8]`（色名）→ tile `0xFB4` |
| `0x5C61A3` | `FUN_005C5F00` | `0x5C624A`: `push 0xA2F7EC` → tile `0xFB4` | パレット名 `[esi+0x930+idx*8]` を tile `0xFB4` |
| `0x5CBCB6` | `FUN_005CA010` | `0x5CBD67`: `push 0xA36430`(`" "`) + `0x578ED0` | 色名を tile `0xFB4` |

代表 raw（`0x5C5E2B`〜）:

```
5c5e2b:	8b 8d c8 01 00 00    	mov    ecx,DWORD PTR [ebp+0x1c8]
5c5e31:	e8 5a a0 f5 ff       	call   0x51fe90
5c5e36:	84 c0                	test   al,al
5c5e38:	75 34                	jne    0x5c5e6e
5c5e3a:	a1 d8 94 b3 00       	mov    eax,ds:0xb394d8
...
5c5e6e:	a1 30 93 b3 00       	mov    eax,ds:0xb39330
5c5e73:	68 ec f7 a2 00       	push   0xa2f7ec
5c5e78:	68 b4 0f 00 00       	push   0xfb4
```

→ **bit3 は「髪色名ラベルの抑制」だけに効き、髪の候補・件数・性別判定には効かない** `[確定(命令)]`。bit3 が立つ 4 レコードの意味（なぜその髪だけか）は `[未確定]`。

### 4. EYES 残差

#### E1. `[eyes+0x30]` の由来 → EYES.DATA byte（前進）

EYES の ctor 側で `DATA` をサイズ 1 で `[form+0x30]` に束ねている。

```
51ed5d:	6a 01                	push   0x1
51ed5f:	8d 46 30             	lea    eax,[esi+0x30]
51ed62:	50                   	push   eax
51ed63:	8b ce                	mov    ecx,esi
51ed65:	e8 46 ce f4 ff       	call   0x46bbb0
```

述語は同じ byte の bit0:

```
51ed80:	8a 41 30             	mov    al,BYTE PTR [ecx+0x30]
51ed83:	24 01                	and    al,0x1
51ed85:	c3                   	ret
```

`formType=8`(EYES) を書く ctor は `0x51EFD0`（`0x51F040 c6 46 04 08`）で、factory から call される（`0x44850E` / `0x44AD2C`）。ただし `0x51ED40` への直接 `call` は 0 件（vtable/間接経路）。→ 束縛命令は存在するが経路は間接なので `[部分確定]`（v666 の `[未確定]` から前進）。

#### E2. グローバル eyes リスト `[0xB33A98]+0x3C` の構築元 → 確定

レコードローダ `FUN_0044DCF0` の `this` は `[0xB33A98]`（呼び出し元 3 箇所が `mov ecx,ds:0xb33a98` してから call: `0x45BFCE` / `0x461469` / `0x4D14E5`、関数先頭 `0x44DD2F mov DWORD PTR [ebp-0x14],ecx`）。

generic ケースは `0x44E578` → `0x447DF0`(new) → `0x447050`(parse) → `0x44D950`(register)。`0x44D950` は型番号でジャンプテーブルを引く。

```
44d963:	0f b6 46 04          	movzx  eax,BYTE PTR [esi+0x4]
44d967:	83 c0 fc             	add    eax,0xfffffffc
44d96a:	83 f8 3f             	cmp    eax,0x3f
44d974:	0f b6 80 a8 dc 44 00 	movzx  eax,BYTE PTR [eax+0x44dca8]
44d97b:	ff 24 85 44 dc 44 00 	jmp    DWORD PTR [eax*4+0x44dc44]
```

テーブル実読（EXE 直接）で type 8 → slot 4 → `0x44D9CC`、type 5 → slot 1 → `0x44D9AA`、type 7 → slot 3 → `0x44D9BB`、type 9 → slot 5 → `0x44D9DD`。

```
44d9cc:	8d 4f 3c             	lea    ecx,[edi+0x3c]      ; EYES(8)
44d9d0:	e8 db 92 ff ff       	call   0x446cb0
44d9aa:	8d 4f 54             	lea    ecx,[edi+0x54]      ; CLAS(5)
44d9bb:	8d 4f 34             	lea    ecx,[edi+0x34]      ; HAIR(7)
44d9dd:	8d 4f 44             	lea    ecx,[edi+0x44]      ; RACE(9)
```

→ EYES リストは **ESM ロード時に型 8 の全レコードが `[0xB33A98]+0x3C` へ登録される**。`0x5C7E3D` のフォールバックはこのリストを辿り、`[+0x28] == 0xA549D8`（`Characters\Eyes\EyeDefault.dds`）の要素を採る。

```
5c7e3d:	a1 98 3a b3 00       	mov    eax,ds:0xb33a98
5c7e42:	83 c0 3c             	add    eax,0x3c
5c7e51:	8b 28                	mov    ebp,DWORD PTR [eax]
5c7e57:	8b 45 28             	mov    eax,DWORD PTR [ebp+0x28]
5c7e63:	68 d8 49 a5 00       	push   0xa549d8
5c7e69:	e8 bf a7 3b 00       	call   0x98262d
```

`[確定(命令)]`。**v691 U-2 の「`add reg,0x3c` は read 2 件のみ」を訂正**: 書き手は `add` ではなく `lea ecx,[edi+0x3c]`（`0x44D9CC`）なので、`add` だけの検索では見えなかった。

#### E3. `0xB33A98` のクラス名 → 静的 RTTI 不可

ctor `0x446D80` は先頭メンバをヒープ確保で入れる（静的 vtable を書かない）。

```
446f30:	6a 10                	push   0x10
446f32:	e8 c9 af fb ff       	call   0x401f00
446f4b:	e8 50 b4 06 00       	call   0x4b23a0
446f5b:	89 06                	mov    DWORD PTR [esi],eax
```

→ `.?AV...` の RTTI 連鎖が取れない。役割は ESM レコードローダの所有者＝データハンドラ。名称は v691 の `TESDataHandler` を踏襲するが、EXE 単独では `[部分確定]`。

#### E4. v660 V-660-A1（Reset 既定値の実体）

`0x5528F0` は 2 回×N の行列合成（stride `0x18`、`imul`、`0x527160` / `0x5520E0`）で、既定値テーブルではない。

```
552915:	8d 70 04             	lea    esi,[eax+0x4]
552918:	c7 44 24 18 02 00 00 	mov    DWORD PTR [esp+0x18],0x2
552939:	0f af c1             	imul   eax,ecx
552946:	e8 15 48 fd ff       	call   0x527160
55294e:	e8 8d f7 ff ff       	call   0x5520e0
```

→ 既定値の実体は本関数では取れない `[未確定]`。

#### E5. v660 V-660-A2（Random の乱数源）

`0x5273A0` は `fld DWORD PTR ds:0xb362d4` で範囲値を読み、`0x18` stride の配列を 2 本作って `0x553B70` 等へ渡すオーケストレータ。先頭 40 行に rand 系の直接 call は無い。

```
527418:	e8 63 b4 02 00       	call   0x552880
52741d:	d9 05 d4 62 b3 00    	fld    DWORD PTR ds:0xb362d4
52743b:	e8 30 c7 02 00       	call   0x553b70
```

→ 乱数源そのものは未同定 `[未確定]`（1 回当たり）。

#### E6. v666 U-5（Eyes 適用の前提）

`FUN_005C3E10` は `[actor+0xE8]+0xA8`（race の ENAM リスト）を先頭から辿り、`0x51ED80` が真の要素だけ数えて `[chargen+0x87C]` と比較する。clamp は無い。

```
5c3e81:	8d b0 a8 00 00 00    	lea    esi,[eax+0xa8]
5c3ea6:	e8 d5 ae f5 ff       	call   0x51ed80
5c3eaf:	83 c5 01             	add    ebp,0x1
5c3eb2:	3b af 7c 08 00 00    	cmp    ebp,DWORD PTR [edi+0x87c]
```

ここまで `[確定(命令)]`。全条件の網羅は `[未確定]`（v666 U-5 のまま）。

### 5. 3 系統の port が読むデータ位置

| 系統 | ESM の読み位置 | 判定 |
|---|---|---|
| CLAS | `CLAS.DATA` byte `+0x28` の **bit0**（form 上は `+0x60` bit0）。ESM 111 件のうち bit0=1 の 21 件だけを一覧にする。確定時に選択クラスへ bit0 を立て、新規ゲーム初期化では `[0xB37C88]` のクラスだけ bit0 を落とす | `[確定(命令)]` |
| HAIR | `HAIR.DATA` **1 byte**（form 上 `+0x48`）。bit0=usable、bit1=not-male、bit2=not-female が候補条件。bit3(0x08) は**色名ラベル抑制のみ**（候補・件数に無関係） | `[確定(命令)]` |
| EYES | `EYES.DATA` **1 byte**（form 上 `+0x30`）の bit0 が usable。候補は `RACE.ENAM`（`race+0xA8`）、空ならグローバル `[0xB33A98]+0x3C` から icon が `EyeDefault.dds` の要素。性別フィルタ無し | `[確定(命令)]`（DATA 束縛は `[部分確定]`） |

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| playable bit0 の読み出し site | **7 件**（`0x44D16A` / `0x505824` / `0x596BF6` / `0x597373` / `0x597407` / `0x597651` / `0x5DC138`）。すべて getter `0x51BEC0` 経由 | §1 `[確定(命令)]` |
| 21/111 の選別 | `FUN_00597340` の `0x59737A je`（bit0=0 で行を作らない）。定数 21/111 はコードに無く ESM データ由来 | §2 `[確定(命令)]` |
| 選別ループの適用範囲 | ClassMenu 専用（`class_menu.xml`、menu `0x406`）。他の bit0 読みは単一フォームのゲートで、列挙しない | §2 `[確定(命令)]` |
| HAIR bit3 の有無 | **有り**。`FUN_0051FE90` の 4 site。効果は髪色名ラベルの抑制（bit3=1 で空文字/空白）と `FUN_005C34D0` の user13=1.0。候補除外は無し | §3 `[確定(命令)]` |
| HAIR フラグの幅 | **1 byte**（`DATA` size=1 → `+0x48`）。dword ではない | §3 `[確定(命令)]` |
| EYES.DATA → `[+0x30]` | `DATA` size=1 を `+0x30` に束縛（`0x51ED5D`）。述語は bit0 | E1 `[部分確定]` |
| グローバル EYES リスト | `0x44D950` の型 8 → `lea [edi+0x3c]`。ESM ロード時に構築 | E2 `[確定(命令)]` |
| `0xB33A98` のクラス名 | データハンドラ。静的 RTTI 無し | E3 `[部分確定]` |
| v660 A1/A2 | 未解決 | E4/E5 `[未確定]` |

---

## 陰性対照

- **N1（bit0=0 は行にならない）** `[確定(命令)]`: `0x59737A je 0x5973AF` で `0x5971E0`（行生成）と `0x5973A1 add ebx,1` の両方を飛ばす。90 件の非 playable クラスは一覧に入らない。コードに 21/111 の定数が無いことも同時に示す。
- **N2（bit3 の直接 test は存在しない）** `[確定(命令)(negative)]`: `(test|and|or|bt) (BYTE|DWORD) PTR [e..+0x48]` の grep で、`[esp+...]` を除く `[reg+0x48]` のヒットは `0x520011` の `test BYTE PTR [esi+0x48],0x4` と `0x520017` の `...,0x2` のみ（性別ビット）。`0x8` の即値テストは 0 件。bit3 は getter の `shr 3` 経由だけ。
- **N3（bit3 は候補選別に入らない）** `[確定(命令)]`: hair の適格ループは `0x5C84CC call 0x51fe80` → `0x5C84E0 call 0x51ffd0`、および `0x5C86B4 call 0x51fe80` → `0x5C86C4 call 0x51ffd0` だけで、`0x51fe90` を呼ばない。
- **N4（getter は 7 件で打ち止め）** `[確定(命令)]`: `call 0x51bec0` の grep は 7 件。8 件目は無い。inline の `[reg+0x60]` byte 読み 3 件はいずれも別構造体（§1）。
- **N5（先行裁定の否定）** `[確定(命令)]`: v691 U-2 の「`[0xB33A98]+0x3C` は read 2 件のみ」は検索語（`add reg,0x3c`）の取りこぼし。書き手は `0x44D9CC` の `lea ecx,[edi+0x3c]`。
- **N6（bit3 は除外ではない）** `[確定(命令)]`: bit3=1 の 4 分岐はいずれも `SetStr`/`SetFloat` に落ちる。リスト走査・件数カウンタ・`0x51FFD0` への入力は無い。

---

## 未確定

- `[eyes+0x30]` の `DATA` 束縛は `0x51ED40` 内にあり、同関数への直接 `call` が 0 件（vtable/間接）。経路の特定は未了（束縛命令自体は確認済み）。
- HAIR の bit3 が立つ 4 レコード（`0x08`/`0x09`/`0x0b`/`0x0d`）の意味（固定色か、色変更不可か）。効果は表示のみと確定。
- `0xB33A98` の RTTI 名（静的 vtable 無し）。
- v660 V-660-A1（Reset 既定値の実体）・V-660-A2（Random の乱数源）。
- v666 U-5 の全条件（`FUN_005c50a0` / `FUN_005c3e10` の前提網羅）。

### 文書とコードの不一致（検出分）

- v261 §該当行は site `0x44D16A` を `FUN_0044CDF0` に帰属するが、raw では `0x44CF74`〜`0x44CF7F` が `int3` パディングで、`0x44CF80` が関数先頭。site の所属は `FUN_0044CF80`。
- v261 の「`FUN_00597340/73F0/7651`」は、site `0x597651` の所属関数を `0x597651` と誤記したもの。実際は `FUN_00597540`（先頭 `0x597540`）。
- v638 §C-1-5 は hair の性別ビットを bit2/bit4 とするが、v670 と raw（`test ...,0x4` / `...,0x2`）に従い **bit1=not-male / bit2=not-female** が正。
- v671 本体の未確定は `0xB33A98` のクラス名を未確定とするが、v691 は `TESDataHandler` と記載。EXE 単独では RTTI が取れないため `[部分確定]` で据え置く。

---

## 来歴

- 2026-12-08 起票（RE レーン B / v725）。対象 `Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。
- 手法: `objdump_text.txt` / `addr_index.tsv` の grep と slice 読み。関数境界は「`int3` パディング直後の命令」を python で走査。ジャンプテーブル（`0x44DCA8` / `0x44DC44`）と PE セクションは python で EXE を直接読み。書き込みなし。
- 先行: `v716_clas_bsgn.md`（CLAS 111 / bit0=21）、`v261_clas_service_flags.md`（7 消費者）、`v670_hair_list_build.md`（hair 適格）、`v666_hair_eye_apply_path.md`（bit3 U-1 / Eyes 述語）、`v691_appearance_apply.md`（U-2）、`v671_eye_default.md`（EyeDefault）、`v698_user13_writer.md`（user13）、`v660_random_reset_eyes_race_ruling.md`（A1/A2）。
- 本稿の新規: EYES リストの書き手 `0x44D9CC`、HAIR/EYES の `DATA`→`+0x48`/`+0x30` 束縛（`0x46BBB0` size=1）、ClassMenu 一覧の充填元 `0x44D9AA`（型 5）。

- v725: **CLAS playable bit0 の読みは getter `0x51BEC0` の 7 site に集約**（`0x44D16A`/`0x505824`/`0x596BF6`/`0x597373`/`0x597407`/`0x597651`/`0x5DC138`）、**21/111 の選別は `FUN_00597340`（ClassMenu `0x406`）の `0x59737A je`**、**HAIR.DATA は 1 byte（`+0x48`）で bit3 は色名ラベル抑制のみ（候補除外なし）**、**EYES.DATA は `+0x30` の bit0、グローバル EYES リストは `0x44D950` 型 8 → `lea [edi+0x3c]` で ESM ロード時に構築**（v691 U-2 の「read のみ」を訂正）。残: `+0x30` 束縛の間接経路・`0xB33A98` の RTTI 名・v660 A1/A2。
