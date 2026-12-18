id: v939
title: v939 — CREA 固有 12 タグ + CNTO の消費先トリアージ（Lane Z）
claim: 2. 実装要 / 不要 / 保持のみ に仕分けし（#290 の範囲確定用）、判定基準と効果領域（描画・アニメ・AI・当たり判定・音・ゲームプレイ）、NPC_ 側の対応タグを明記する。
status: confirmed
kind: 確定
targets: 0x100, 0x519ad0, 0x469500, 0x46d610, 0x114, 0x42db10, 0x43bc20, 0x469750, 0x46dfe0, 0x519960, 0x51dd00, 0x11c
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: aff85726, status: hypothesis, text: "注記: 作業中に別レーンが HEAD を `aff85726`（2026-12-16 19:22、#284 残り phase 1）へ進めた。本報告の現行コード行番号は `aff85726` 基準。`v933_crea_matrix.md` の「decodeCreature は NIFZ/NIFT/CSD*/NAM0/NAM1 を捨てる」記述は現行コードと食い違う（§事実5）。"}
  - {target: 0x51dd00, status: hypothesis, text: "4. CNTO と CREA の在庫処理（exe `0x51dd00` の `0x4f544e43` 分岐 → `FUN_00469500`/`FUN_00469750`）を確認し、#290 の実装範囲を勧める。"}
  - {target: 0x444b5441, status: hypothesis, text: "- exe のタグ即値検索は `objdump_text.txt` に対する `0x<LE32>` 文字列カウントで実施（`/tmp/opencode/v939_out.txt` とは別に python で計測）。全 12 タグ + CNTO が 2〜55 件ヒット、存在しない `ATKD`（`0x444b5441`）と `ZZZZ`（`0x5a5a5a5a`）は 0 件（§陰性対照）。 [確定(命令)]"}
  - {target: 00000000, status: hypothesis, text: "NIFT   338        36.98   338    4B（338/338 が 00000000）"}
  - {target: 00000000, status: hypothesis, text: "- NIFT は 338/338 が 4 B `00000000`。NIFT を持つ 338 レコードは全員 NIFZ を持つ（NIFT 単独 0）。逆に NIFZ を持ち NIFT を持たないレコードは 565。 [部分確定]"}
  - {target: 0x100, status: hypothesis, text: "- ACBS flag `0x100`（bit8）は 92 レコードで set。`0x100 set ⇔ CSDT あり`（92/92）、`0x100 clear ⇔ CSCR ありまたは 5 テンプレート`。CSCR と CSDT の両方を持つレコードは 0。どちらも持たない 5 件は `MS16OgreCreatureTemplate` / `MS06UndeadEtheralTemplate` / `MS18TemplateWave01..03`（いずれも MODL 欠落テンプレート、ACBS flags `0x240`）。 [部分確定]"}
  - {target: 0x0009661A, status: hypothesis, text: "0x0009661A SEUncleLeo（23 subs）"}
  - {target: 0000803f, status: hypothesis, text: "BNAM 4 0000803f = 1.0"}
  - {target: 00000000, status: hypothesis, text: "TNAM 4 00000000 = 0.0"}
  - {target: 00001041, status: hypothesis, text: "WNAM 4 00001041 = 9.0"}
  - {target: 367a0900, status: hypothesis, text: "CSCR 4 367a0900 = 0x00097A36（TestIstZombie01、CSDT 持ち）"}
  - {target: 00000000, status: hypothesis, text: "NIFT 4 00000000"}
  - {target: eefa0300, status: hypothesis, text: "CNTO 8 eefa0300 01000000 = item 0x0003FAEE(LVLI) count=1"}
  - {target: 85360300, status: hypothesis, text: "CNTO 8 85360300 01000000 = item 0x00033685(INGR) count=1"}
  - {target: 0x0006E912, status: hypothesis, text: "0x0006E912 CreatureWolf（50 subs）"}
  - {target: 0x350, status: hypothesis, text: "ACBS flags 0x350（0x100 set）、CSDT/CSDI/CSDC×9（型 0..8、CSDI 例 0x00061550、CSDC 100 ほか）"}
  - {target: 0x000228E2, status: hypothesis, text: "CNTO: 0x000228E2(MISC) count=1、0x0003FAEE(LVLI) count=1"}
  - {target: 0x00064C18, status: hypothesis, text: "0x00064C18 LichErandurVangaril（CSCR + NAM0 + NAM1 例）"}
  - {target: ece50100, status: hypothesis, text: "CSCR 4 ece50100 = 0x0001E5EC（音テンプレート）"}
  - {target: 0x0001EBFF, status: hypothesis, text: "CNTO 2 件（0x0001EBFF ほか count=1）"}
  - {target: 0x51df5e, status: hypothesis, text: "BNAM  0x51df5e-0x51df6c → +0x114               0x4d7297（0x4d7260、formType 0x24 で +0x114  f32 を ref+0x38 scale に乗算）  描画/体格（スケール） なし（REFR XSCL が近い） 不要（既読）"}
  - {target: 0x51e067, status: hypothesis, text: "CSCR  0x51e067-0x51e07b → 0x51cd60 → +0x100    0x51cf6d-0x51cfbe（FormID→TESCreature* 解決）、0x51ce70→0x519ad0（親の音配列選択）、0x61670b から呼出  音（音継承） なし 不要（既読）"}
  - {target: 0x51e125, status: hypothesis, text: "CSDT  0x51e125-0x51e133（pending type）         0x519960/0x519880（型別リスト構築）、0x519ad0（型 index で選択）  音（サウンド種別） なし 不要（既読）"}
  - {target: 0x51de91, status: hypothesis, text: "CSDI  0x51de91→0x51deea→0x51def9（0x519960）    0x519999-0x519a6f（SOUN 解決・ノード化）、0x519ad0 が返す音パスを 0x61670b が使用  音（SOUN 参照） なし 不要（既読）"}
  - {target: 0x519a74, status: hypothesis, text: "CSDC  0x519a74-0x519a88（0x519960 内で CSDC を読む） 0x519ad0: 0x519b06 rand()%100 < [node+4]（chance）  音（再生確率） なし 不要（既読）"}
  - {target: 0x51e03b, status: hypothesis, text: "MODT  0x51e03b→0x51dea5→0x46db47（0x46d940）→0x46d978（0x46d750; len%24==0）→0x46d7c1（0x46d610）→0x46d6ad（0x42db10 type=1、24B 毎）  ロード時に TESModel+0x10/+0x14 の配列へ変換（0x46d610）。実行時レンダラ側の直接読取は未追跡  描画（モデル付随テクスチャ/マテリアル、24B/件） なし（NPC_ MODT 0） 保持のみ"}
  - {target: 0x51dd8a, status: hypothesis, text: "NAM0  0x51dd8a→0x51dde8 → 0x51de02（zstring 読）→ 0x51de17（TESModel vtable+0x18 = 0x46e080）→ +0x11c  0x51c650（TESActorBaseData vtable slot 0x40: 0x51c661 TESModel、0x51c670 0x412ab0 でパス取得、空なら 0x4677e0）  描画/VFX（血スプレー NIF。既定 GameSetting sBloodParticleDefault = Effects\\BloodSpray.nif） なし 不要（既読）"}
  - {target: 0x51dd91, status: hypothesis, text: "NAM1  0x51dd91→0x51ddb4 → 0x51ddce（zstring 読）→ 0x51dddc（0x4028d0、TESTexture +0x138）→ +0x134  0x51e1e0（TESActorBaseData vtable slot 0x38: +0x138 を返す。空なら 0x4677d0 = sBloodTextureDefault = Effects\\blooddecal.dds）、setter 0x51e220  描画/VFX（血デカール .dds テクスチャ） なし 不要（既読）"}
  - {target: 0x51e121, status: hypothesis, text: "NIFT  0x51e121→0x51e169→0x51e17f（0x46dfe0）→0x46e065（0x46de60）→ TESModelList+0xf8/+0xfc  0x43ce8d で +0xf8 を 0x43bc20 の第 2 引数へ（0x43ce95）。実データ全件 count=0 なので実質 no-op  描画（NIFZ 付随データ。retail 不活性） なし（NPC_ NIFT 0） 不要（既読）"}
  - {target: 0x51e162, status: hypothesis, text: "NIFZ  0x51e162→0x51e169→0x51e17f（0x46dfe0）→0x46e034（0x46dd70 でリスト追加）→ +0xec  0x43ce36 lea [creature+0xec]→0x43ce3c call 0x6899c0（+4 のリスト先頭）→0x43ce95 call 0x43bc20（MODL のディレクトリ接頭辞を付けて NIF 読込）  描画（追加メッシュ/部位） なし（NPC_ は FaceGen/RACE） 不要（既読）"}
  - {target: 0x51dfe9, status: hypothesis, text: "TNAM  0x51dfe9-0x51dff7 → +0x10c                   0x62536c（0x625360: +0x10c f32 を返す。0 なら既定値 [0xb3a4c0]）  移動/AI（旋回速度） なし 不要（既読）"}
  - {target: 0x51dfd6, status: hypothesis, text: "WNAM  0x51dfd6-0x51dfe4 → +0x110                   0x5f3bd0（0x5f3b50: formType 0x24 で +0x110 f32→0x9828c0 で整数化。呼出 0x5f6697）  移動/隠密・足音寄与（Foot Weight の整数値） なし 不要（既読）"}
  - {target: 0x51e055, status: hypothesis, text: "CNTO  0x51e055→0x51e085: 8B 読 → +0x44 TESContainer → 0x51e0a1 call 0x469500(container,0)（bit0 clear）→ 0x51e0ac call 0x469750（upsert）  0x43cea2/0x43cea7 call 0x485e00（actor 生成時に base container を inventory へ複製）。0x50cd30 も +0x44 を同関数へ渡す  ゲームプレイ（在庫・死体/容器・戦利品） NPC_ の CNTO と同一（NPC_ は既読 esm_reader.cpp:781-792） 実装要"}
  - {target: 0051dd00, status: hypothesis, text: "- BNAM: ローダ `FUN_0051dd00` の `0x4d414e42` 分岐は `0x51df5e: lea 0x114(%esi),%edx` → `0x51df67: call 0x4510e0`。消費は `FUN_004d7260` の `0x4d7285: cmpb $0x24,0x4(%eax)` の後 `0x4d7297: flds 0x114(%eax)` → `0x4d729d: fmuls 0x4(%esp)`（ref+0x38 の値）。呼出例 `0x4b3263` / `0x4b382b` / `0x4df4b8`。 [確定(命令)]"}
  - {target: 0x625360, status: hypothesis, text: "- TNAM: `0x625360: push 0; call 0x5e02e0` の戻り（TESCreature）に対し `0x62536c: flds 0x10c(%eax)`。0 比較後、0 なら `0x625387: flds 0xb3a4c0`。 [確定(命令)]"}
  - {target: 005f3b50, status: hypothesis, text: "- WNAM: `FUN_005f3b50` の `0x5f3bb8` で base 取得後、`0x5f3bba: cmpb $0x24,0x4(%eax)`、`0x5f3bd0: flds 0x110(%eax)` → `0x5f3bd6: call 0x9828c0`。直接呼出は `0x5f6697: call 0x5f3b50` の 1 件（`objdump_text.txt` の `call 0x5f3b50` 検索）。 [確定(命令)]"}
  - {target: 0x51e070, status: hypothesis, text: "- CSCR: ローダは `0x51e070: call 0x4510e0` で 4 B FormID を読み `0x51e07b: call 0x51cd60`（ecx=creature）。`FUN_0051cd60` は ACBS bit8（`0x28` の bit8 = `0x100`）が 0 なら `+0x100` に FormID を保存。PostLoad `FUN_0051cf10` の `0x51cf8a-0x51cfb8` が `FUN_0046b250`/`FUN_009832e6` で TESCreature* に解決して `+0x100` へ書き戻す。サウンド取得 `FUN_0051ce70` は `0x51ce8b: mov 0x100(%ecx),%ecx` で親を辿り、bit8 の立つレコードで `0x51ceb4: jmp 0x519ad0`。呼出元は `0x61670b`（`FUN_00616530` 内、アクター音再生）。 [確定(命令)]"}
  - {target: 0051dd00, status: hypothesis, text: "- CSDT/CSDI/CSDC: ローダ `FUN_0051dd00` は CSDT（`0x51e115`）で pending type を `-0xc(%ebp)` に保存。CSDI（`0x51de8c`）で `0x51deea` → `0x51cde0`（音配列確保）→ `0x51def9: call 0x519960`。`FUN_00519960` は `0x519999: cmp $0x49445343`（CSDI）を読み、`0x5199b3` で 4 B FormID、`0x5199f5` で SOUN 解決、`0x519a74: cmp $0x43445343`（CSDC）で `0x519a83` 1 B chance を読み、`0x519a93: call 0x519880` で型別リストへ挿入。再生選択 `FUN_00519ad0` は型 index 0..9 を受け、`0x519b06: call 0x47df80`（乱数）→ `idiv 100` → `0x519b1a: cmp %eax,%edx`（chance 比較）。`FUN_00519960` には現データに無い旧 `CSDF`（`0x46445343`、`0x519a36`）分岐も存在するが ESM には 0 件。 [確定(命令)]"}
  - {target: 0x51e03b, status: hypothesis, text: "- MODT: ローダ `0x51e03b: cmp $0x54444f4d` → `je 0x51dea5` → `0x51deb5: call 0x46db00`。`FUN_0046db00` は `0x46db3e: cmp $0x54444f4d` → `0x46db47: call 0x46d940`。`FUN_0046d940` は `0x46d978: call 0x46d750`。`FUN_0046d750` は `0x46d766-0x46d785` で payload 長 `% 0x18 == 0` を確認し、`0x46d7c1: call 0x46d610`（ecx=&TESModel+0x10）。`FUN_0046d610` はブロック毎に `0x46d6ad: call 0x42db10`（type=1）を呼び、結果を `TESModel+0x14` の配列へ格納（`+0x10` に count byte）。TESModel 破棄時は vtable slot1 `0x46d4d0` が `+0x14` 配列を解放。 [確定(命令)]"}
  - {target: 0x51dd00, status: hypothesis, text: "- NIFZ/NIFT: `0x51dd00` の `0x51e162`（NIFZ `0x5a46494e`）と `0x51e11c`（NIFT `0x5446494e`）が `0x51e169` 経由で `0x51e17f: call 0x46dfe0`（ecx=creature+0xec）。`FUN_0046dfe0` は `0x46e000: cmp $0x5446494e` で NIFT → `0x46e065: call 0x46de60`（ecx=creature+0xf8）、`0x46e007: cmp $0x5a46494e` で NIFZ → `0x46e034: call 0x46dd70`（文字列を creature+0xec+4 のリストへ挿入）。モデル構築側は `FUN_0043cde0` の `0x43ce36: lea 0xec(%esi),%ecx` → `0x43ce3c: call 0x6899c0`（`lea 4(%ecx),%eax`）→ `0x43ce8d: lea 0xf8(%esi),%edx` → `0x43ce95: call 0x43bc20`（NIFZ 文字列を MODL のディレクトリ名付きでロード、第 2 引数に NIFT の count/配列を渡す）。 [確定(命令)]"}
  - {target: 0x51dd8a, status: hypothesis, text: "- NAM0: ローダ `0x51dd8a`（`0x304d414e`）→ `0x51dde8`、`0x51de02: call 0x450c20` で文字列読込、`0x51de07` で `[esi+0x11c]` の vtable +0x18（TESModel setter `0x46e080`）を呼ぶ。TESModel は `0x51e560` の `0x51e628` 呼出ではなく TESCreature ctor `0x51eb80` の `0x51ebdb: lea 0x11c(%esi),%ecx` → `0x51ec4e: call 0x46d7e0`（vtable `0xa3c24c`、RTTI `.?AVTESModel@@`）。消費 getter `FUN_0051c650` は vtable slot `0xa531e4+0x40`、`0x51c661: mov 0xf8(%esi),%eax`（this=creature+0x24 → creature+0x11c）→ vtable+0x14 `0x412ab0` でパス取得、`0x51c67f: jmp 0x4677e0`（`[0xb371b0]` を返す。`0x9ea0d0` で `sBloodParticleDefault`/`Effects\\BloodSpray.nif` を設定）。 [確定(命令)]"}
  - {target: 0x51dd91, status: hypothesis, text: "- NAM1: ローダ `0x51dd91`（`0x314d414e`）→ `0x51ddb4`、`0x51ddce: call 0x450c20` → `0x51ddd6: lea 0x138(%esi),%ecx` → `0x51dddc: call 0x4028d0`。ctor `0x51eb80` の `0x51ec53: lea 0x134(%esi),%ecx` → `0x51ec5e: call 0x46ffd0`（vtable `0xa3c650`、RTTI `.?AVTESTexture@@`）。消費 getter `FUN_0051e1e0` は vtable slot `0xa531e4+0x38`、`0x51e1f1: mov 0x114(%esi),%eax`（this=creature+0x24 → creature+0x138 = TESTexture+4 の文字列ポインタ）。空なら `0x51e20d: jmp 0x4677d0`（`[0xb371c8]` を返す。`0x9ea130` で `sBloodTextureDefault`/`Effects\\blooddecal.dds` を設定）。 [確定(命令)]"}
  - {target: 0x469750, status: hypothesis, text: "- CNTO: 上述の通り。`0x469750` は `0x469763` で `[ecx+4] & 1` を検査し、0 のとき `0x4697xx` で `key=itemFormID` 一致なら count 更新、無ければ 8B ノードを追加する（`FUN_00469750` 逆コンパイル `L83204-83230`）。`FUN_00469500` は `0x469500` で `container+4` の bit0 を 0/1 にするだけのフラグ操作。ローダは `0x51e0a1: call 0x469500`（引数 0）→ `0x51e0ac: call 0x469750`。 [確定(命令)]"}
  - {target: 0x51dd00, status: hypothesis, text: "- `0x51dd00` の `0x4f544e43`（\"CNTO\"）分岐は `0x51e085` にあり、`0x51e095: call 0x450c20(&local_24,8)` で `{itemFormID u32, count i32}` を読む。`0x51e09a: lea 0x44(%esi),%ebx` で **TESCreature+0x44 の TESContainer サブオブジェクト**（RTTI `.?AVTESContainer@@`、vtable `0xa3b878`）を取り、`0x51e0a1: call 0x469500`（ecx=container, 引数 0 で container+4 bit0 clear）→ `0x51e0ac: call 0x469750`（ecx=container, 引数=&local_24）で項目を upsert する。逆コンパイルの `FUN_00469500(0); FUN_00469750(&local_24);` は `__thiscall` の ecx を落とした表示であり、asm では ecx=creature+0x44。 [確定(命令)]"}
  - {target: 0x469500, status: hypothesis, text: "- 同じ `0x469500/FUN_00469750` 呼出は NPC_ ローダ `FUN_00527e40`（逆コンパイル L220138-220143）と、CONT 系 `FUN_004b63a0`（L143604-143609）にも存在する。CREA 専用の在庫処理ではなく、共通 TESContainer の 8B エントリとして扱われる。 [確定(命令)]"}
  - {target: 0043cde0, status: hypothesis, text: "- CREA 在庫の消費側: `FUN_0043cde0`（actor 生成/初期化系）が `0x43ce24: call 0x9832e6` で TESCreature を取得した後、`0x43cea2: lea 0x44(%esi),%eax` → `0x43cea7: call 0x485e00` でベースフォームの TESContainer をアクターの inventory へ渡す（逆コンパイル L46652-46669 の `FUN_00485e00(param_4, iVar3 + 0x44)` と一致）。`FUN_0050cd30` も L202864-202871 で `FUN_005e02e0(0)` の戻り +0x44 を `FUN_00485e00` に渡す。死体・容器・売買・戦利品の元データになるため、CNTO 未読はゲームプレイ上の欠落。 [確定(命令)] + [部分確定]"}
  - {target: 00000000, status: hypothesis, text: "1. **NIFT が UESP 表に無い**: 実データは 338 レコード・4 B（全件 `00000000`）。exe ローダ `0x51dd00` に `0x5446494e` 分岐（`0x51e11c-0x51e121` → `0x51e169` → `0x46dfe0`/`0x46de60`）があり、既知タグ。UESP の欠落。 [確定(命令)] + [部分確定]"}
  - {target: 0x00, status: hypothesis, text: "3. **DATA byte@0**: UESP は「? has to be 0x00?」とするが、実データは 0..5 の 6 値（0:595, 1:97, 2:168, 3:2, 4:51, 5:1）。`CREA.md`/xEdit の Type（0 creature, 1 daedra, 2 undead, 3 humanoid, 4 horse, 5 giant）と一致。 [部分確定]"}
  - {target: 0x0000, status: hypothesis, text: "4. **DATA Soul**: UESP は Soul を ushort で `0x0000/0x0100/.../0x0500` と表記するが、実データは byte@4 が 0..5、byte@5 は全 914 件 0（u16 LE として 0..5）。現行コードの `d[4]` 読みが実データに一致。 [確定(命令)] + [部分確定]"}
  - {target: 0x18, status: hypothesis, text: "5. **MODT 型/サイズ**: UESP は `float` の「?Sometimes follows a MODB?」とするが、実データは 24 B ブロック × n（545 レコード、24/48/72/96/120/144/216 B、合計 1,251 ブロック、102 unique）。exe は `len % 0x18 == 0` を要求し 24 B ごとに処理する（`0x46d766-0x46d785`, `0x46d610`）。float 1 個ではない。 [確定(命令)] + [部分確定]"}
  - {target: 0x46ffd0, status: hypothesis, text: "6. **NAM1 の種別/拡張子**: UESP は「Blood Decal zstring NIF-filename with directory」とするが、実データ 10 件は全件 `.dds`（`Effects\\willothewispBloodDecal.dds` 5、`Effects\\lichBloodDecal.dds` 5）。exe も TESTexture ctor `0x46ffd0`（RTTI `.?AVTESTexture@@`）で保持し、既定 `sBloodTextureDefault = Effects\\blooddecal.dds`。NIF ではなくテクスチャパス。 [確定(命令)] + [部分確定]"}
  - {target: 0x00, status: hypothesis, text: "7. **CSDT の型範囲**: UESP は 0x00..0x09（0x09 Weapon）を列挙するが、実データは 0..8 のみで 9 は 0 件（0:89, 1:89, 2:19, 3:19, 4:90, 5:90, 6:91, 7:92, 8:90）。exe の選択関数 `0x519ad0` は 0..9 を受け付けるが、retail CREA データに 9 は無い。 [部分確定] + [確定(命令)]"}
  - {target: 0x100, status: hypothesis, text: "8. **ACBS flags 0x100 の欠落**: UESP の flags 表に `0x000100`（bit8）が無いが、実データは 92 レコードで set。92 件はちょうど CSDT/CSDI/CSDC を持つ全レコードと一致し、CSCR を持つ 817 件は全件 clear（どちらも無い 5 件はテンプレート、flags `0x240`）。exe は `0x51cd60`/`0x51cde0`/`0x51ce70` で bit8 を使い、`+0x100` が「CSCR の継承元 TESCreature*（bit8=0）」か「CSDT 音配列ポインタ（bit8=1）」かを切り替える。UESP はこの結合を記載していない。 [確定(命令)] + [部分確定]"}
  - {target: 0x625360, status: hypothesis, text: "9. **TNAM の 0.0 の意味**: UESP は f32 Turning Speed とだけ書くが、実データは 861/914 が 0.0（45.0 が 50、1.0/0.25/0.1 が各 1）。exe `0x625360` は 0.0 のとき既定値 `[0xb3a4c0]` を返す（0.0 は実値 0 ではなく既定値フォールバック）。UESP に既定値の記載なし。 [確定(命令)] + [部分確定]"}
  - {target: aff85726, status: hypothesis, text: "- `tmp/re/v933_crea_matrix.md:125,268` は「decodeCreature は NIFZ/NIFT/CSD*/NAM0/NAM1 を捨てる（捨てる 11）」とするが、現行 `esm_reader.cpp:803-824,880-894` は既に NIFZ/KFFZ/NIFT/CSDT/CSDI/CSDC/NAM0/NAM1/SNAM 全件を保持しており、未読は **MODT と CNTO**（および CREA 固有 12 外の MODB）。`v933_crea_matrix.md` は HEAD `aff85726` より前のスナップショット。 [確定(命令)]"}
  - {target: aff85726, status: hypothesis, text: "### 5. 現行 `decodeCreature` / `CreatureData` の実装状態（HEAD `aff85726`）"}
  - {target: 0xc, status: hypothesis, text: "- **未読**: MODT（subRecords 走査に分岐なし）、CNTO（`CreatureData` に items フィールドなし）、MODB（12 タグ外だが同 TESModel の `+0xc` f32）。 [確定(命令)]"}
  - {target: 0x62525f, status: hypothesis, text: "- 既知の exe 消費タグ `RNAM`（12 タグ外）で xref 検索の陽性対照: `0x62525f: movzbl 0x10a(%eax),%ecx` を `FUN_00625220` 内で確認（`0x625258: cmpb $0x5,0x104(%eax)` で DATA type=5 giant のとき `0x625274` の係数を乗じる）。タグ即値 `0x4d414e52` も objdump_text にヒット。exe 検索が空振りしていないことを示す。 [確定(命令)]"}
  - {target: 0051dd00, status: hypothesis, text: "- `FUN_0051dd00`（`0x51dd00`）の分岐先全域（`/tmp/opencode/v939_51dd00.asm`）。全 12 タグ + CNTO の `cmp $imm32` を列挙。"}
  - {target: 0x46db00, status: hypothesis, text: "- 各 helper の call xref: `0x46db00`/`0x46d940`/`0x46d750`/`0x46d610`（MODT）、`0x46dfe0`/`0x46de60`/`0x46dd70`（NIFZ/NIFT）、`0x51cd60`/`0x51cf10`/`0x51ce70`/`0x519ad0`/`0x519960`（CSCR/CSD*）、`0x469500`/`0x469750`/`0x485e00`（CNTO）、`0x4d7260`/`0x625360`/`0x5f3b50`（BNAM/TNAM/WNAM）、`0x51c650`/`0x51e1e0`（NAM0/NAM1）。"}
  - {target: 0x9ea0d0, status: hypothesis, text: "- GameSetting 既定値の文字列逆引き: `sBloodParticleDefault`（`0x9ea0d0`、`0xa59398`/`0xa593b0`）と `sBloodTextureDefault`（`0x9ea130`、`0xa59434`/`0xa4d1f8`）。"}
  - {target: 0x43ce8d, status: hypothesis, text: "- `NIFT` は retail 全件 count=0 のため実行時効果は no-op だが、消費経路 `0x43ce8d → 0x43bc20` は存在するので「消費 0」ではなく「実質不活性（データが空）」と分類した。 [確定(命令)] + [部分確定]"}
  - {target: 0x44, status: hypothesis, text: "実装要      CNTO                                      未保持。TESCreature+0x44 の TESContainer に upsert され、"}
  - {target: 0x43cea7, status: hypothesis, text: "0x43cea7→0x485e00 で actor inventory へ複製される。"}
  - {target: 0x46d940, status: hypothesis, text: "保持のみ    MODT                                      未保持。24B×n（545 件）を exe は 0x46d940/0x46d750/"}
  - {target: 0x46d610, status: hypothesis, text: "0x46d610 で TESModel の配列へ変換するが、描画補助で"}
  - {target: 0x100, status: hypothesis, text: "3. **UESP 不一致**: NIFT 欠落、SNAM 10→8 B、DATA byte0/Soul、MODT float→24 B×n、NAM1 NIF→.dds TESTexture、CSDT 型 9 欠落、ACBS 0x100 欠落、TNAM 0 の既定値、CNTO 符号など §4 の全件を実データ基準で整理した。NAM0 は一致。 [確定(命令)] + [部分確定]"}
  - {target: 0x0009661A, status: hypothesis, text: "- **必須（実装要）**: `CreatureData` に NPC_ と同型の item ベクタ（例: `std::vector<NPCData::NPCItem> items` または共通 `InventoryItem` 型）を追加し、`decodeCreature` に 8 B CNTO 読み（`itemFormID=u32@0`, `count=i32@4`、0 除外は既存 NPC_ と同条件）を追加する。テスト pin は `0x0009661A SEUncleLeo`（LVLI 0x3FAEE/INGR 0x33685、各 count=1）と集計 678 レコード/1,826 件。 [部分確定]"}
  - {target: 0xc, status: hypothesis, text: "- **範囲外だが隣接ギャップ**: `MODB`（909/914、4 B f32、TESModel+0xc）は CREA 固有 12 には含まれないが `CreatureData` 未保持。MODT と同じ TESModel 関連なので別チケットまたは #290 の付帯項目として記録推奨。 [確定(命令)]"}
  - {target: 0x51c650, status: hypothesis, text: "- `NAM0` getter `0x51c650` と `NAM1` getter `0x51e1e0` の直接呼出し元（仮想スロット `0xa531e4+0x40` / `+0x38` 経由）は特定していない。getter・既定 GameSetting フォールバックまでは確認したが、実際の血エフェクト生成側の呼出 VA は未追跡。 [部分確定]"}
  - {target: 0x42db10, status: hypothesis, text: "- `MODT` の 24 B ブロック内部のフィールド意味（3×8 B の構成、`0x42db10` type=1 の変換先クラス/用途）と、ロード後に `TESModel+0x10/+0x14` を読む描画側関数 VA は未追跡。 `0x42db10` の内部呼出し `0x42d240` は資源探索系に見えるが、フィールド名は確定していない。 [部分確定]"}
  - {target: 0xf8, status: hypothesis, text: "- `NIFT` は retail 全件 count=0 のため、count>0 のときの配列要素の形式（何バイト単位か）は実データで観測できない。exe 上は `TESModelList+0xf8` に count、`+0xfc` に配列ポインタを置き、`0x43bc20` の第 2 引数として渡す経路までを確認。 [部分確定]"}
  - {target: 0x46445343, status: hypothesis, text: "- `CSDF`（旧形式、`0x46445343`）の分岐が exe `0x51dd63` / `0x519a36` にあるが、`Oblivion.esm` の CREA に CSDF は 0 件。ライブデータ以外の旧形式や DLC/ESP の挙動は未走査。 [部分確定]"}
  - {target: 0x42db10, status: hypothesis, text: "- レーン RE: NAM0/NAM1 getter の呼出元（血エフェクト側）、MODT の 24 B 内部構造と `0x42db10`/`0x42d240` の変換先、NIFT count>0 形式を追加調査。"}
値表: claims.tsv#48413-48486, targets.tsv

# v939 — CREA 固有 12 タグ + CNTO の消費先トリアージ（Lane Z）

計測日: 2026-12-16。read-only レーン（`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし、正典 read-only）。
入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、1.2.0.416）、`docs/Oblivion_decompiled.c`、`/mnt/d/re/objdump_text.txt`（read-only）。
probe/出力: `/tmp/opencode/v939_probe.py`、`/tmp/opencode/v939_out.txt`、`/tmp/opencode/v939_err.txt`、`/tmp/opencode/v939_51dd00.asm`、`/tmp/opencode/v939_51c780.asm`、`/tmp/opencode/v939_46d900.asm`、`/tmp/opencode/v939_519960.asm` ほか。
既存成果物参照: `tmp/re/v933_crea_matrix.md`、`tmp/re/v924_npc_record_matrix.md`、`docs/evidence/esm_diff/CREA.md`、`docs/evidence/esm_diff/NPC_.md`、`docs/evidence/esm_diff/INDEX.md`、`app/src/main/cpp/assets/esm_reader.cpp` / `esm_reader.h`（読むだけ）。
注記: 作業中に別レーンが HEAD を `aff85726`（2026-12-16 19:22、#284 残り phase 1）へ進めた。本報告の現行コード行番号は `aff85726` 基準。`v933_crea_matrix.md` の「decodeCreature は NIFZ/NIFT/CSD*/NAM0/NAM1 を捨てる」記述は現行コードと食い違う（§事実5）。

## 質問

1. CREA 固有 12 タグ（BNAM, CSCR, CSDC, CSDI, CSDT, MODT, NAM0, NAM1, NIFT, NIFZ, TNAM, WNAM）と CNTO の意味・消費命令（exe の読み手/参照関数 VA、無ければ「消費 0」）・ESM 実データの件数/サイズ/実例を示す。
2. 実装要 / 不要 / 保持のみ に仕分けし（#290 の範囲確定用）、判定基準と効果領域（描画・アニメ・AI・当たり判定・音・ゲームプレイ）、NPC_ 側の対応タグを明記する。
3. UESP と実データの食い違いを実データ基準で全件整理する。
4. CNTO と CREA の在庫処理（exe `0x51dd00` の `0x4f544e43` 分岐 → `FUN_00469500`/`FUN_00469750`）を確認し、#290 の実装範囲を勧める。
陰性対照: 既知共通タグで集計・タグ判別が空振りでないこと、消費 0 判定タグの exe 検索範囲を独立節に書く。

## 事実

### 0. 入力検証と probe の健全性 [部分確定] + [確定(命令)]

- `/mnt/d/re/Oblivion.esm` を `/tmp/opencode/v939_probe.py` が全走査し、md5 `1d276c84cbefb66cb420150801f49f3d` を assert。CREA 914 件、サブレコード切り出しエラー 0（各レコードで `p == len(body)` を assert、終了コード 0。`/tmp/opencode/v939_err.txt` は 0 B）。 [部分確定]
- 12 タグ + CNTO の件数は `v933_crea_matrix.md` の既存全数と全一致（例: BNAM/TNAM/WNAM 914、CSCR 817、CSDT/CSDI/CSDC 92 レコード/669 回、MODT 545、NIFZ 903、NIFT 338、NAM0 69、NAM1 10、CNTO 678 レコード/1,826 回）。 [部分確定]
- exe のタグ即値検索は `objdump_text.txt` に対する `0x<LE32>` 文字列カウントで実施（`/tmp/opencode/v939_out.txt` とは別に python で計測）。全 12 タグ + CNTO が 2〜55 件ヒット、存在しない `ATKD`（`0x444b5441`）と `ZZZZ`（`0x5a5a5a5a`）は 0 件（§陰性対照）。 [確定(命令)]

### 1. 12 タグ + CNTO の実測（ESM 914 件）

```text
tag    recs(914)  %       subs   sizes（実測）
BNAM   914        100.00  914    4B (f32)
CSCR   817        89.39   817    4B (CREA FormID)
CSDC   92         10.07   669    1B
CSDI   92         10.07   669    4B (SOUN FormID)
CSDT   92         10.07   669    4B (u32)
MODT   545        59.63   545    24B:189, 48B:127, 72B:122, 96B:100, 120B:3, 144B:3, 216B:1
NAM0   69         7.55    69     27B:5, 31B:64（zstring + NUL）
NAM1   10         1.09    10     27B:5, 35B:5（zstring + NUL）
NIFT   338        36.98   338    4B（338/338 が 00000000）
NIFZ   903        98.80   903    9..216B（102 種、合計名 4,043、unique 323）
TNAM   914        100.00  914    4B (f32)
WNAM   914        100.00  914    4B (f32)
CNTO   678        74.18   1826   8B（item u32 + count i32）
```

- BNAM 分布（23 値）: 1.0:613, 0.9:43, 1.2:39, 1.3:31, 1.25:25, 1.8:24, 2.0:24, 0.8:22, 1.1:21, 1.5:19, 1.4:13, 0.5:8, 1.6:7, 0.95:7, 1.35:4, 0.75:4, 0.85:3, 1.15:2, 0.7:1, 4.0:1, 0.6:1, 0.4:1, 0.65:1。min 0.4 / max 4.0。 [部分確定]
- TNAM 分布（5 値）: 0.0:861, 45.0:50, 1.0:1, 0.25:1, 0.1:1。 [部分確定]
- WNAM 分布（20 値）: 3.0:303, 6.0:193, 9.0:73, 2.0:59, 12.0:54, 0.0:47, 22.5:41, 15.0:38, 7.5:29, 10.0:23, 20.0:16, 4.5:13, 27.0:7, 8.0:6, 18.0:4, 25.0:3, 1.0:2, 4.0:1, 1.5:1, 0.5:1。min 0.0 / max 27.0。 [部分確定]
- NAM0 は 2 値のみ: `Effects\skeletonBloodSpray.NIF` 64、`Effects\lichBloodSpray.NIF` 5。拡張子は全 69 件 `.NIF`。 [部分確定]
- NAM1 は 2 値のみ: `Effects\willothewispBloodDecal.dds` 5、`Effects\lichBloodDecal.dds` 5。拡張子は全 10 件 `.dds`（NIF ではない）。 [部分確定]
- NIFZ は 903 レコード・4,043 名（NUL 区切り、空要素なし）。上位: `GoblinHead.NIF` 110、`Head.NIF` 105、`GrummiteClothingSet02.NIF` 85、`GrummiteD.NIF` 66、`Skull.NIF` 63。拡張子は全 4,043 名が `.nif`（大小混在）。サイズは 9〜216 B の 102 種（`v933_out.txt:95` と一致）。 [部分確定]
- NIFT は 338/338 が 4 B `00000000`。NIFT を持つ 338 レコードは全員 NIFZ を持つ（NIFT 単独 0）。逆に NIFZ を持ち NIFT を持たないレコードは 565。 [部分確定]
- MODT は 545 レコード・合計 1,251 個の 24 B ブロック（全レコードで `len % 24 == 0`）。24 B ブロックの unique は 102 種。先頭 8 B と後半 8 B に同一系の値が並ぶ例が多い（例: `e6ec047734aadb8d 666c047739aadb8d 676f16744c20fefd`）。 [部分確定]
- CSDT/CSDI/CSDC は 92 レコードで 669 組、全件 `CSDT→CSDI→CSDC` の順で各 669 件。CSDT 値: `{0:89, 1:89, 2:19, 3:19, 4:90, 5:90, 6:91, 7:92, 8:90}`（9 は 0 件）。CSDC 値: 100:441, 75:103, 80:66, 70:34, 60:14, 90:9, 40:1, 85:1（全件 0..100）。CSDI は 277 種 unique。 [部分確定]
- CNTO は 678 レコード・1,826 エントリ・unique item 232 種。count 分布: 1:1,563 / 2:213 / 3:29 / 8:12 / 5:2 / 6:2 / 50:1 / 12:1 / 7:1 / 4:1 / 28:1。負数 0・0 件 0・同一レコード内重複 item 0。item 型内訳: LVLI 1,167 / INGR 408 / WEAP 97 / MISC 62 / ARMO 36 / AMMO 30 / KEYM 8 / BOOK 7 / CLOT 4 / LIGH 3 / ALCH 3 / SLGM 1（未解決 0）。 [部分確定]
- CSCR は 817/817 が CREA を指し、指された CREA は 817/817 が CSDT を持つ。連鎖長 1 が 817、連鎖 2 以上 0、循環 0（全 817 件が「音を持つテンプレート CREA」を 1 段だけ指す）。 [部分確定]
- ACBS flag `0x100`（bit8）は 92 レコードで set。`0x100 set ⇔ CSDT あり`（92/92）、`0x100 clear ⇔ CSCR ありまたは 5 テンプレート`。CSCR と CSDT の両方を持つレコードは 0。どちらも持たない 5 件は `MS16OgreCreatureTemplate` / `MS06UndeadEtheralTemplate` / `MS18TemplateWave01..03`（いずれも MODL 欠落テンプレート、ACBS flags `0x240`）。 [部分確定]

代表レコードの実 payload:

```text
0x0009661A SEUncleLeo（23 subs）
  BNAM 4 0000803f = 1.0
  TNAM 4 00000000 = 0.0
  WNAM 4 00001041 = 9.0
  CSCR 4 367a0900 = 0x00097A36（TestIstZombie01、CSDT 持ち）
  NIFZ 114 "hair01.nif"（+ 他 NUL 区切り名）
  NIFT 4 00000000
  CNTO 8 eefa0300 01000000 = item 0x0003FAEE(LVLI) count=1
  CNTO 8 85360300 01000000 = item 0x00033685(INGR) count=1
0x0006E912 CreatureWolf（50 subs）
  BNAM 1.0 / TNAM 0.0 / WNAM 3.0
  MODT 24 e6ec047734aadb8d666c047739aadb8d676f16744c20fefd
  NIFZ 40 "WolfBody.NIF\0WolfEyes.NIF\0WolfHead.NIF\0\0"
  ACBS flags 0x350（0x100 set）、CSDT/CSDI/CSDC×9（型 0..8、CSDI 例 0x00061550、CSDC 100 ほか）
  CNTO: 0x000228E2(MISC) count=1、0x0003FAEE(LVLI) count=1
0x00064C18 LichErandurVangaril（CSCR + NAM0 + NAM1 例）
  MODL "Creatures\Lich\Skeleton.nif" / MODT 24
  BNAM 1.0 / TNAM 0.0 / WNAM 3.0
  NIFZ 10 "Lich.NIF"
  NAM0 27 "Effects\lichBloodSpray.NIF"（+NUL）
  NAM1 27 "Effects\lichBloodDecal.dds"（+NUL）
  CSCR 4 ece50100 = 0x0001E5EC（音テンプレート）
  CNTO 2 件（0x0001EBFF ほか count=1）
```

### 2. タグ別の exe 読み手・消費先（VA）と仕分け

判定基準:
- **実装要**: ESM に実データがあり、exe の消費先がゲームプレイ/インベントリ/主要機能に接続し、現行 `CreatureData`/`decodeCreature` が未保持。→ #290 で本実装。
- **保持のみ**: exe の読み手・消費先はあるが、描画/音の補助データまたは現行 port に消費側が未接続で、ESM 層では raw/生バイト保持で足りる（未保持）。→ #290 では保持だけ追加。
- **不要（追加実装不要）**: 意味がないのではなく、現行 HEAD で既に `decodeCreature`/`CreatureData` が保持済みで #290 の追加変更が不要。exe 消費先の有無は別列に明記。
- 効果領域は exe の実参照先で判定（描画・アニメ・AI・当たり判定・音・ゲームプレイ）。NPC_ 対応は「似た役割のタグ」を併記。

```text
tag   exe 読み手（ローダ/分岐 VA）              exe 消費先（VA）                              効果領域             NPC_ 対応         仕分け
BNAM  0x51df5e-0x51df6c → +0x114               0x4d7297（0x4d7260、formType 0x24 で +0x114  f32 を ref+0x38 scale に乗算）  描画/体格（スケール） なし（REFR XSCL が近い） 不要（既読）
CSCR  0x51e067-0x51e07b → 0x51cd60 → +0x100    0x51cf6d-0x51cfbe（FormID→TESCreature* 解決）、0x51ce70→0x519ad0（親の音配列選択）、0x61670b から呼出  音（音継承） なし 不要（既読）
CSDT  0x51e125-0x51e133（pending type）         0x519960/0x519880（型別リスト構築）、0x519ad0（型 index で選択）  音（サウンド種別） なし 不要（既読）
CSDI  0x51de91→0x51deea→0x51def9（0x519960）    0x519999-0x519a6f（SOUN 解決・ノード化）、0x519ad0 が返す音パスを 0x61670b が使用  音（SOUN 参照） なし 不要（既読）
CSDC  0x519a74-0x519a88（0x519960 内で CSDC を読む） 0x519ad0: 0x519b06 rand()%100 < [node+4]（chance）  音（再生確率） なし 不要（既読）
MODT  0x51e03b→0x51dea5→0x46db47（0x46d940）→0x46d978（0x46d750; len%24==0）→0x46d7c1（0x46d610）→0x46d6ad（0x42db10 type=1、24B 毎）  ロード時に TESModel+0x10/+0x14 の配列へ変換（0x46d610）。実行時レンダラ側の直接読取は未追跡  描画（モデル付随テクスチャ/マテリアル、24B/件） なし（NPC_ MODT 0） 保持のみ
NAM0  0x51dd8a→0x51dde8 → 0x51de02（zstring 読）→ 0x51de17（TESModel vtable+0x18 = 0x46e080）→ +0x11c  0x51c650（TESActorBaseData vtable slot 0x40: 0x51c661 TESModel、0x51c670 0x412ab0 でパス取得、空なら 0x4677e0）  描画/VFX（血スプレー NIF。既定 GameSetting sBloodParticleDefault = Effects\BloodSpray.nif） なし 不要（既読）
NAM1  0x51dd91→0x51ddb4 → 0x51ddce（zstring 読）→ 0x51dddc（0x4028d0、TESTexture +0x138）→ +0x134  0x51e1e0（TESActorBaseData vtable slot 0x38: +0x138 を返す。空なら 0x4677d0 = sBloodTextureDefault = Effects\blooddecal.dds）、setter 0x51e220  描画/VFX（血デカール .dds テクスチャ） なし 不要（既読）
NIFT  0x51e121→0x51e169→0x51e17f（0x46dfe0）→0x46e065（0x46de60）→ TESModelList+0xf8/+0xfc  0x43ce8d で +0xf8 を 0x43bc20 の第 2 引数へ（0x43ce95）。実データ全件 count=0 なので実質 no-op  描画（NIFZ 付随データ。retail 不活性） なし（NPC_ NIFT 0） 不要（既読）
NIFZ  0x51e162→0x51e169→0x51e17f（0x46dfe0）→0x46e034（0x46dd70 でリスト追加）→ +0xec  0x43ce36 lea [creature+0xec]→0x43ce3c call 0x6899c0（+4 のリスト先頭）→0x43ce95 call 0x43bc20（MODL のディレクトリ接頭辞を付けて NIF 読込）  描画（追加メッシュ/部位） なし（NPC_ は FaceGen/RACE） 不要（既読）
TNAM  0x51dfe9-0x51dff7 → +0x10c                   0x62536c（0x625360: +0x10c f32 を返す。0 なら既定値 [0xb3a4c0]）  移動/AI（旋回速度） なし 不要（既読）
WNAM  0x51dfd6-0x51dfe4 → +0x110                   0x5f3bd0（0x5f3b50: formType 0x24 で +0x110 f32→0x9828c0 で整数化。呼出 0x5f6697）  移動/隠密・足音寄与（Foot Weight の整数値） なし 不要（既読）
CNTO  0x51e055→0x51e085: 8B 読 → +0x44 TESContainer → 0x51e0a1 call 0x469500(container,0)（bit0 clear）→ 0x51e0ac call 0x469750（upsert）  0x43cea2/0x43cea7 call 0x485e00（actor 生成時に base container を inventory へ複製）。0x50cd30 も +0x44 を同関数へ渡す  ゲームプレイ（在庫・死体/容器・戦利品） NPC_ の CNTO と同一（NPC_ は既読 esm_reader.cpp:781-792） 実装要
```

補足（判定根拠の生アドレス/命令）:

- BNAM: ローダ `FUN_0051dd00` の `0x4d414e42` 分岐は `0x51df5e: lea 0x114(%esi),%edx` → `0x51df67: call 0x4510e0`。消費は `FUN_004d7260` の `0x4d7285: cmpb $0x24,0x4(%eax)` の後 `0x4d7297: flds 0x114(%eax)` → `0x4d729d: fmuls 0x4(%esp)`（ref+0x38 の値）。呼出例 `0x4b3263` / `0x4b382b` / `0x4df4b8`。 [確定(命令)]
- TNAM: `0x625360: push 0; call 0x5e02e0` の戻り（TESCreature）に対し `0x62536c: flds 0x10c(%eax)`。0 比較後、0 なら `0x625387: flds 0xb3a4c0`。 [確定(命令)]
- WNAM: `FUN_005f3b50` の `0x5f3bb8` で base 取得後、`0x5f3bba: cmpb $0x24,0x4(%eax)`、`0x5f3bd0: flds 0x110(%eax)` → `0x5f3bd6: call 0x9828c0`。直接呼出は `0x5f6697: call 0x5f3b50` の 1 件（`objdump_text.txt` の `call 0x5f3b50` 検索）。 [確定(命令)]
- CSCR: ローダは `0x51e070: call 0x4510e0` で 4 B FormID を読み `0x51e07b: call 0x51cd60`（ecx=creature）。`FUN_0051cd60` は ACBS bit8（`0x28` の bit8 = `0x100`）が 0 なら `+0x100` に FormID を保存。PostLoad `FUN_0051cf10` の `0x51cf8a-0x51cfb8` が `FUN_0046b250`/`FUN_009832e6` で TESCreature* に解決して `+0x100` へ書き戻す。サウンド取得 `FUN_0051ce70` は `0x51ce8b: mov 0x100(%ecx),%ecx` で親を辿り、bit8 の立つレコードで `0x51ceb4: jmp 0x519ad0`。呼出元は `0x61670b`（`FUN_00616530` 内、アクター音再生）。 [確定(命令)]
- CSDT/CSDI/CSDC: ローダ `FUN_0051dd00` は CSDT（`0x51e115`）で pending type を `-0xc(%ebp)` に保存。CSDI（`0x51de8c`）で `0x51deea` → `0x51cde0`（音配列確保）→ `0x51def9: call 0x519960`。`FUN_00519960` は `0x519999: cmp $0x49445343`（CSDI）を読み、`0x5199b3` で 4 B FormID、`0x5199f5` で SOUN 解決、`0x519a74: cmp $0x43445343`（CSDC）で `0x519a83` 1 B chance を読み、`0x519a93: call 0x519880` で型別リストへ挿入。再生選択 `FUN_00519ad0` は型 index 0..9 を受け、`0x519b06: call 0x47df80`（乱数）→ `idiv 100` → `0x519b1a: cmp %eax,%edx`（chance 比較）。`FUN_00519960` には現データに無い旧 `CSDF`（`0x46445343`、`0x519a36`）分岐も存在するが ESM には 0 件。 [確定(命令)]
- MODT: ローダ `0x51e03b: cmp $0x54444f4d` → `je 0x51dea5` → `0x51deb5: call 0x46db00`。`FUN_0046db00` は `0x46db3e: cmp $0x54444f4d` → `0x46db47: call 0x46d940`。`FUN_0046d940` は `0x46d978: call 0x46d750`。`FUN_0046d750` は `0x46d766-0x46d785` で payload 長 `% 0x18 == 0` を確認し、`0x46d7c1: call 0x46d610`（ecx=&TESModel+0x10）。`FUN_0046d610` はブロック毎に `0x46d6ad: call 0x42db10`（type=1）を呼び、結果を `TESModel+0x14` の配列へ格納（`+0x10` に count byte）。TESModel 破棄時は vtable slot1 `0x46d4d0` が `+0x14` 配列を解放。 [確定(命令)]
- NIFZ/NIFT: `0x51dd00` の `0x51e162`（NIFZ `0x5a46494e`）と `0x51e11c`（NIFT `0x5446494e`）が `0x51e169` 経由で `0x51e17f: call 0x46dfe0`（ecx=creature+0xec）。`FUN_0046dfe0` は `0x46e000: cmp $0x5446494e` で NIFT → `0x46e065: call 0x46de60`（ecx=creature+0xf8）、`0x46e007: cmp $0x5a46494e` で NIFZ → `0x46e034: call 0x46dd70`（文字列を creature+0xec+4 のリストへ挿入）。モデル構築側は `FUN_0043cde0` の `0x43ce36: lea 0xec(%esi),%ecx` → `0x43ce3c: call 0x6899c0`（`lea 4(%ecx),%eax`）→ `0x43ce8d: lea 0xf8(%esi),%edx` → `0x43ce95: call 0x43bc20`（NIFZ 文字列を MODL のディレクトリ名付きでロード、第 2 引数に NIFT の count/配列を渡す）。 [確定(命令)]
- NAM0: ローダ `0x51dd8a`（`0x304d414e`）→ `0x51dde8`、`0x51de02: call 0x450c20` で文字列読込、`0x51de07` で `[esi+0x11c]` の vtable +0x18（TESModel setter `0x46e080`）を呼ぶ。TESModel は `0x51e560` の `0x51e628` 呼出ではなく TESCreature ctor `0x51eb80` の `0x51ebdb: lea 0x11c(%esi),%ecx` → `0x51ec4e: call 0x46d7e0`（vtable `0xa3c24c`、RTTI `.?AVTESModel@@`）。消費 getter `FUN_0051c650` は vtable slot `0xa531e4+0x40`、`0x51c661: mov 0xf8(%esi),%eax`（this=creature+0x24 → creature+0x11c）→ vtable+0x14 `0x412ab0` でパス取得、`0x51c67f: jmp 0x4677e0`（`[0xb371b0]` を返す。`0x9ea0d0` で `sBloodParticleDefault`/`Effects\BloodSpray.nif` を設定）。 [確定(命令)]
- NAM1: ローダ `0x51dd91`（`0x314d414e`）→ `0x51ddb4`、`0x51ddce: call 0x450c20` → `0x51ddd6: lea 0x138(%esi),%ecx` → `0x51dddc: call 0x4028d0`。ctor `0x51eb80` の `0x51ec53: lea 0x134(%esi),%ecx` → `0x51ec5e: call 0x46ffd0`（vtable `0xa3c650`、RTTI `.?AVTESTexture@@`）。消費 getter `FUN_0051e1e0` は vtable slot `0xa531e4+0x38`、`0x51e1f1: mov 0x114(%esi),%eax`（this=creature+0x24 → creature+0x138 = TESTexture+4 の文字列ポインタ）。空なら `0x51e20d: jmp 0x4677d0`（`[0xb371c8]` を返す。`0x9ea130` で `sBloodTextureDefault`/`Effects\blooddecal.dds` を設定）。 [確定(命令)]
- CNTO: 上述の通り。`0x469750` は `0x469763` で `[ecx+4] & 1` を検査し、0 のとき `0x4697xx` で `key=itemFormID` 一致なら count 更新、無ければ 8B ノードを追加する（`FUN_00469750` 逆コンパイル `L83204-83230`）。`FUN_00469500` は `0x469500` で `container+4` の bit0 を 0/1 にするだけのフラグ操作。ローダは `0x51e0a1: call 0x469500`（引数 0）→ `0x51e0ac: call 0x469750`。 [確定(命令)]

### 3. CNTO と CREA の在庫処理（exe）

- `0x51dd00` の `0x4f544e43`（"CNTO"）分岐は `0x51e085` にあり、`0x51e095: call 0x450c20(&local_24,8)` で `{itemFormID u32, count i32}` を読む。`0x51e09a: lea 0x44(%esi),%ebx` で **TESCreature+0x44 の TESContainer サブオブジェクト**（RTTI `.?AVTESContainer@@`、vtable `0xa3b878`）を取り、`0x51e0a1: call 0x469500`（ecx=container, 引数 0 で container+4 bit0 clear）→ `0x51e0ac: call 0x469750`（ecx=container, 引数=&local_24）で項目を upsert する。逆コンパイルの `FUN_00469500(0); FUN_00469750(&local_24);` は `__thiscall` の ecx を落とした表示であり、asm では ecx=creature+0x44。 [確定(命令)]
- 同じ `0x469500/FUN_00469750` 呼出は NPC_ ローダ `FUN_00527e40`（逆コンパイル L220138-220143）と、CONT 系 `FUN_004b63a0`（L143604-143609）にも存在する。CREA 専用の在庫処理ではなく、共通 TESContainer の 8B エントリとして扱われる。 [確定(命令)]
- CREA 在庫の消費側: `FUN_0043cde0`（actor 生成/初期化系）が `0x43ce24: call 0x9832e6` で TESCreature を取得した後、`0x43cea2: lea 0x44(%esi),%eax` → `0x43cea7: call 0x485e00` でベースフォームの TESContainer をアクターの inventory へ渡す（逆コンパイル L46652-46669 の `FUN_00485e00(param_4, iVar3 + 0x44)` と一致）。`FUN_0050cd30` も L202864-202871 で `FUN_005e02e0(0)` の戻り +0x44 を `FUN_00485e00` に渡す。死体・容器・売買・戦利品の元データになるため、CNTO 未読はゲームプレイ上の欠落。 [確定(命令)] + [部分確定]
- 参考: TESContainer 側の共通処理は `FUN_004697d0`（L83238-83259: CNTO シリアライズ）、`FUN_004698b0`（L83266-83297: 価値合計系）、`FUN_00469950`（L83330-83348: item 検索）など。CREA の 1,826 件は全件 count > 0（1..50）で、負数・0 は 0 件。 [部分確定]

### 4. UESP と実データの食い違い（実データ基準、既知不一致を含む全件）

参照 UESP: `Oblivion Mod:Mod File Format/CREA`（oldid 3089126、2024-07-30 取得）。実データは `Oblivion.esm` 914 件、exe は上記 VA。

1. **NIFT が UESP 表に無い**: 実データは 338 レコード・4 B（全件 `00000000`）。exe ローダ `0x51dd00` に `0x5446494e` 分岐（`0x51e11c-0x51e121` → `0x51e169` → `0x46dfe0`/`0x46de60`）があり、既知タグ。UESP の欠落。 [確定(命令)] + [部分確定]
2. **SNAM サイズ**: UESP は `struct[10]` と記載するが、内訳は FormID 4 + rank 1 + flag 3 = 8 B。実データは 1,360/1,360 件が 8 B（805 レコード、384 レコードが複数所持）。rank は全件 0、3 B は `49465a:610` 等のパターンあり。 [部分確定]
3. **DATA byte@0**: UESP は「? has to be 0x00?」とするが、実データは 0..5 の 6 値（0:595, 1:97, 2:168, 3:2, 4:51, 5:1）。`CREA.md`/xEdit の Type（0 creature, 1 daedra, 2 undead, 3 humanoid, 4 horse, 5 giant）と一致。 [部分確定]
4. **DATA Soul**: UESP は Soul を ushort で `0x0000/0x0100/.../0x0500` と表記するが、実データは byte@4 が 0..5、byte@5 は全 914 件 0（u16 LE として 0..5）。現行コードの `d[4]` 読みが実データに一致。 [確定(命令)] + [部分確定]
5. **MODT 型/サイズ**: UESP は `float` の「?Sometimes follows a MODB?」とするが、実データは 24 B ブロック × n（545 レコード、24/48/72/96/120/144/216 B、合計 1,251 ブロック、102 unique）。exe は `len % 0x18 == 0` を要求し 24 B ごとに処理する（`0x46d766-0x46d785`, `0x46d610`）。float 1 個ではない。 [確定(命令)] + [部分確定]
6. **NAM1 の種別/拡張子**: UESP は「Blood Decal zstring NIF-filename with directory」とするが、実データ 10 件は全件 `.dds`（`Effects\willothewispBloodDecal.dds` 5、`Effects\lichBloodDecal.dds` 5）。exe も TESTexture ctor `0x46ffd0`（RTTI `.?AVTESTexture@@`）で保持し、既定 `sBloodTextureDefault = Effects\blooddecal.dds`。NIF ではなくテクスチャパス。 [確定(命令)] + [部分確定]
7. **CSDT の型範囲**: UESP は 0x00..0x09（0x09 Weapon）を列挙するが、実データは 0..8 のみで 9 は 0 件（0:89, 1:89, 2:19, 3:19, 4:90, 5:90, 6:91, 7:92, 8:90）。exe の選択関数 `0x519ad0` は 0..9 を受け付けるが、retail CREA データに 9 は無い。 [部分確定] + [確定(命令)]
8. **ACBS flags 0x100 の欠落**: UESP の flags 表に `0x000100`（bit8）が無いが、実データは 92 レコードで set。92 件はちょうど CSDT/CSDI/CSDC を持つ全レコードと一致し、CSCR を持つ 817 件は全件 clear（どちらも無い 5 件はテンプレート、flags `0x240`）。exe は `0x51cd60`/`0x51cde0`/`0x51ce70` で bit8 を使い、`+0x100` が「CSCR の継承元 TESCreature*（bit8=0）」か「CSDT 音配列ポインタ（bit8=1）」かを切り替える。UESP はこの結合を記載していない。 [確定(命令)] + [部分確定]
9. **TNAM の 0.0 の意味**: UESP は f32 Turning Speed とだけ書くが、実データは 861/914 が 0.0（45.0 が 50、1.0/0.25/0.1 が各 1）。exe `0x625360` は 0.0 のとき既定値 `[0xb3a4c0]` を返す（0.0 は実値 0 ではなく既定値フォールバック）。UESP に既定値の記載なし。 [確定(命令)] + [部分確定]
10. **CNTO count の符号**: UESP は `count ulong`（unsigned）だが、exe/現行コードは 8 B 中 4 B を i32 として扱う。CREA 実データ 1,826 件は全件 1..50 の正値で負数/0 が 0 件のため、CREA からは符号差は観測できない（NPC_/CONT の負数例は本レーン範囲外）。 [部分確定]
11. **NAM0 は一致**: UESP の Blood Spray NIF パス記載は実データと一致（69 件、2 値、全件 `.NIF`、27/31 B）。exe の既定 `sBloodParticleDefault = Effects\BloodSpray.nif` とも整合。食い違いなし。 [確定(命令)] + [部分確定]
12. **CSCR の参照先**: UESP は "points to a CREA" のリンク切れ表記だが、実データは 817/817 が CREA に解決し、全件が CSDT を持つ CREA を指す（連鎖長 1、循環 0）。 [部分確定]
13. **ドキュメントと現行コードの食い違い（報告）**:
    - `tmp/re/v933_crea_matrix.md:125,268` は「decodeCreature は NIFZ/NIFT/CSD*/NAM0/NAM1 を捨てる（捨てる 11）」とするが、現行 `esm_reader.cpp:803-824,880-894` は既に NIFZ/KFFZ/NIFT/CSDT/CSDI/CSDC/NAM0/NAM1/SNAM 全件を保持しており、未読は **MODT と CNTO**（および CREA 固有 12 外の MODB）。`v933_crea_matrix.md` は HEAD `aff85726` より前のスナップショット。 [確定(命令)]
    - `docs/todo.md:131-132` の #290 記述「現行 decodeCreature: 既読 16 / 部分 1（SNAM）/ 捨てる 11」「CNTO が未読」は古い。現行は 12 タグ中 11 既読、SNAM 全配列化済み、未読は MODT/CNTO（MODB は 12 外）。 [確定(命令)]
    - `docs/evidence/esm_diff/CREA.md:48` は「MODB/MODT の型付き保持は未実装」とし、52-54 で NIFZ/KFFZ/NIFT/CSDT/CSDI/CSDC/NAM0/NAM1 実装を記載済みだが、**CNTO 未読**には触れていない。 [確定(命令)]
    - `esm_reader.h:383` / `esm_reader.cpp:823-824` の `bloodDecalPath` は名前・保持自体は妥当だが、コメント/意味は「血デカール NIF」ではなく `.dds` テクスチャ（UESP の NIF 表記に引っ張られている）。 [確定(命令)] + [部分確定]

### 5. 現行 `decodeCreature` / `CreatureData` の実装状態（HEAD `aff85726`）

- `app/src/main/cpp/assets/esm_reader.cpp:797` から `decodeCreature`。 [確定(命令)]
  - NIFZ → `modelList`（`:803-805`、`appendZStrings`）。NIFT → `modelListTextureInfo` + `hasModelListTextureInfo`（`:808-810`、u32）。KFFZ → `animationFiles`（`:806-807`）。 [確定(命令)]
  - CSDT/CSDI/CSDC → `soundTypes`（`:811-820`、`type`/`soundFormID`/`chance`）。NAM0/NAM1 → `bloodSprayPath`/`bloodDecalPath`（`:823-824`、`getString`）。 [確定(命令)]
  - TNAM → `turningSpeed`（`:871-873`）、BNAM → `baseScale`（`:874-876`）、WNAM → `footWeight`（`:877-879`）、CSCR → `inheritsSoundsFrom`（`:880`）。 [確定(命令)]
  - SNAM は全 1,360 件を `factions` 配列へ（`:881-894`、rank/3B raw 付き、`factionID` は先頭互換）。 [確定(命令)]
  - **未読**: MODT（subRecords 走査に分岐なし）、CNTO（`CreatureData` に items フィールドなし）、MODB（12 タグ外だが同 TESModel の `+0xc` f32）。 [確定(命令)]
- `esm_reader.h:362-434` の `CreatureData` に対応フィールドは `modelList:372`, `modelListTextureInfo:373`, `animationFiles:375`, `soundTypes:381`, `bloodSprayPath:382`, `bloodDecalPath:383`, `turningSpeed:427`, `baseScale:428`, `footWeight:429`, `inheritsSoundsFrom:430`。`items` と `modt` は無い。NPC_ 側 `NPCData::NPCItem` は `esm_reader.h:351-358`、CNTO 読みは `esm_reader.cpp:781-792`。 [確定(命令)]
- ランタイム消費: `rg` で `app/src/main/cpp` を検索すると、`modelList` / `soundTypes` / `bloodSprayPath` / `turningSpeed` / `baseScale` / `footWeight` / `inheritsSoundsFrom` を参照するのは現状 `app/src/main/cpp/tests/esm_layout_tests.cpp` のみ（`renderer.cpp` は `aiPackages` のみ参照）。ESM 保持済みでもランタイム接続は別作業。 [確定(命令)]

## 陰性対照

### 1. 既知共通タグでのタグ判別・集計の健全性 [部分確定] + [確定(命令)]

- 共通タグ `DATA` / `ACBS` / `CNTO` は本 probe で実数あり: `DATA` 914 レコード/914 件/20 B、`ACBS` 914/914/16 B、`CNTO` 678 レコード/1,826 件/8 B。`v933_crea_matrix.md` の既存値および `docs/evidence/esm_diff/CREA.md` の 914/20B/16B/1,826 と一致。 [部分確定]
- 既知の exe 消費タグ `RNAM`（12 タグ外）で xref 検索の陽性対照: `0x62525f: movzbl 0x10a(%eax),%ecx` を `FUN_00625220` 内で確認（`0x625258: cmpb $0x5,0x104(%eax)` で DATA type=5 giant のとき `0x625274` の係数を乗じる）。タグ即値 `0x4d414e52` も objdump_text にヒット。exe 検索が空振りしていないことを示す。 [確定(命令)]
- タグ即値の objdump_text ヒット数（小文字化した `0x<LE32>` 完全一致、`ATKD`/`ZZZZ` は陰性）:

```text
tag   即値ヒット   tag   即値ヒット
BNAM  6            NIFZ  3
CSCR  2            TNAM  10
CSDC  2            WNAM  5
CSDI  3            CNTO  4
CSDT  2            ATKD  0   ← 陰性（CREA に存在しない）
MODT  55           ZZZZ  0   ← 陰性
NAM0  9
NAM1  6
NIFT  3
```

- 12 タグ + CNTO の件数はすべて 1 件以上で、タグ別 payload 実例（§1）と `v933_crea_dump.txt` の既存ダンプが一致。集計が空振りしていない。 [部分確定]

### 2. 「消費 0」タグの exe 検索範囲（該当なし） [確定(命令)]

- 本レーンの 12 タグ + CNTO で **消費 0 と判定したタグは 0 件**。全タグにローダ分岐または helper 呼出、および消費先（フィールド読取/仮想 getter/コンテナ処理）を確認した。したがって「消費 0 タグを検索して見つからなかった範囲」の該当タグは無い。
- 検索範囲と方法（再現コマンド観点）:
  - `objdump_text.txt` 全体に対するタグ即値 `0x<LE32>` 完全一致（上表）。`ATKD`/`ZZZZ` は 0 件で検索の陰性対照。
  - `FUN_0051dd00`（`0x51dd00`）の分岐先全域（`/tmp/opencode/v939_51dd00.asm`）。全 12 タグ + CNTO の `cmp $imm32` を列挙。
  - 各 helper の call xref: `0x46db00`/`0x46d940`/`0x46d750`/`0x46d610`（MODT）、`0x46dfe0`/`0x46de60`/`0x46dd70`（NIFZ/NIFT）、`0x51cd60`/`0x51cf10`/`0x51ce70`/`0x519ad0`/`0x519960`（CSCR/CSD*）、`0x469500`/`0x469750`/`0x485e00`（CNTO）、`0x4d7260`/`0x625360`/`0x5f3b50`（BNAM/TNAM/WNAM）、`0x51c650`/`0x51e1e0`（NAM0/NAM1）。
  - GameSetting 既定値の文字列逆引き: `sBloodParticleDefault`（`0x9ea0d0`、`0xa59398`/`0xa593b0`）と `sBloodTextureDefault`（`0x9ea130`、`0xa59434`/`0xa4d1f8`）。
  - `NIFT` は retail 全件 count=0 のため実行時効果は no-op だが、消費経路 `0x43ce8d → 0x43bc20` は存在するので「消費 0」ではなく「実質不活性（データが空）」と分類した。 [確定(命令)] + [部分確定]

## 判定

1. **タグ意味・消費命令**: 12 タグ + CNTO すべてについて、ESM 実測（件数/サイズ/実例）と exe の読み手/消費先 VA を提示した。消費 0 は 0 件。 [確定(命令)] + [部分確定]
2. **仕分け（#290 用）**:

```text
仕分け      タグ                                      判定理由
実装要      CNTO                                      未保持。TESCreature+0x44 の TESContainer に upsert され、
                                                      0x43cea7→0x485e00 で actor inventory へ複製される。
                                                      CREA 在庫・死体/戦利品のゲームプレイに直結。
保持のみ    MODT                                      未保持。24B×n（545 件）を exe は 0x46d940/0x46d750/
                                                      0x46d610 で TESModel の配列へ変換するが、描画補助で
                                                      現行 port に消費先未接続。raw ブロック保持を推奨。
不要        BNAM, CSCR, CSDC, CSDI, CSDT, NAM0, NAM1,   現行 HEAD で decodeCreature/CreatureData が既に保持済み。
（追加不要） NIFT, NIFZ, TNAM, WNAM                     exe 消費先はある（詳細は §2 表）。#290 の追加変更は不要。
```

3. **UESP 不一致**: NIFT 欠落、SNAM 10→8 B、DATA byte0/Soul、MODT float→24 B×n、NAM1 NIF→.dds TESTexture、CSDT 型 9 欠落、ACBS 0x100 欠落、TNAM 0 の既定値、CNTO 符号など §4 の全件を実データ基準で整理した。NAM0 は一致。 [確定(命令)] + [部分確定]
4. **#290 推奨範囲**:
   - **必須（実装要）**: `CreatureData` に NPC_ と同型の item ベクタ（例: `std::vector<NPCData::NPCItem> items` または共通 `InventoryItem` 型）を追加し、`decodeCreature` に 8 B CNTO 読み（`itemFormID=u32@0`, `count=i32@4`、0 除外は既存 NPC_ と同条件）を追加する。テスト pin は `0x0009661A SEUncleLeo`（LVLI 0x3FAEE/INGR 0x33685、各 count=1）と集計 678 レコード/1,826 件。 [部分確定]
   - **任意だが同時推奨（保持のみ）**: `CreatureData` に MODT の生内容（例: `std::vector<uint8_t> modtRaw` または 24 B 固定ブロック配列）を保持する。545 レコード、`len % 24 == 0`、216 B 最大。内部 24 B の型付き解釈は未確定なので、まず raw 保持に留める。 [部分確定]
   - **範囲外だが隣接ギャップ**: `MODB`（909/914、4 B f32、TESModel+0xc）は CREA 固有 12 には含まれないが `CreatureData` 未保持。MODT と同じ TESModel 関連なので別チケットまたは #290 の付帯項目として記録推奨。 [確定(命令)]
   - **更新推奨**: `docs/todo.md:131-132` と `tmp/re/v933_crea_matrix.md` の古い「未読 11」記述を現行 HEAD に合わせて更新し、#290 の残件を CNTO 必須 + MODT raw 保持に絞る。`docs/evidence/esm_diff/CREA.md` の未実装節に CNTO を明記する。 [確定(命令)]

## 未確認

- `NAM0` getter `0x51c650` と `NAM1` getter `0x51e1e0` の直接呼出し元（仮想スロット `0xa531e4+0x40` / `+0x38` 経由）は特定していない。getter・既定 GameSetting フォールバックまでは確認したが、実際の血エフェクト生成側の呼出 VA は未追跡。 [部分確定]
- `MODT` の 24 B ブロック内部のフィールド意味（3×8 B の構成、`0x42db10` type=1 の変換先クラス/用途）と、ロード後に `TESModel+0x10/+0x14` を読む描画側関数 VA は未追跡。 `0x42db10` の内部呼出し `0x42d240` は資源探索系に見えるが、フィールド名は確定していない。 [部分確定]
- `NIFT` は retail 全件 count=0 のため、count>0 のときの配列要素の形式（何バイト単位か）は実データで観測できない。exe 上は `TESModelList+0xf8` に count、`+0xfc` に配列ポインタを置き、`0x43bc20` の第 2 引数として渡す経路までを確認。 [部分確定]
- `CSDF`（旧形式、`0x46445343`）の分岐が exe `0x51dd63` / `0x519a36` にあるが、`Oblivion.esm` の CREA に CSDF は 0 件。ライブデータ以外の旧形式や DLC/ESP の挙動は未走査。 [部分確定]
- `CNTO` count の負数/0 の扱いは CREA 実データでは全件正値のため観測できない。負数は NPC_/CONT 側または mod データでのみ検証可能。 [部分確定]
- 本レーンは read-only で `app/`・`rust/` を変更していない。ランタイム側（Renderer/NpcManager）が各フィールドを実際に消費するかは検証していない（現状 `rg` では ESM テストのみが参照）。 [確定(命令)]
- DLC/追加プラグインの CREA と、UESP 以外の xEdit 定義の全行比較は未実施。UESP は CREA ページ oldid 3089126 を参照。 [部分確定]

## 次

- #290 実装レーン: `CreatureData` + `decodeCreature` に CNTO（実装要）を追加し、可能なら MODT raw（保持のみ）を併せて追加。MODB は隣接ギャップとして起票/注記。
- レーン RE: NAM0/NAM1 getter の呼出元（血エフェクト側）、MODT の 24 B 内部構造と `0x42db10`/`0x42d240` の変換先、NIFT count>0 形式を追加調査。
- ドキュメント更新: `tmp/re/v933_crea_matrix.md` / `docs/todo.md` の古い「未読 11」を現行 HEAD の既読状態へ訂正し、`docs/evidence/esm_diff/CREA.md` に CNTO 未読を追記（本レーンは docs 編集禁止のため未実施）。
- 停止条件: **非該当（消費命令が読めないタグ 0/12 + CNTO 0）**。全タグで exe 読み手/消費先 VA を提示できたため、停止条件（5 つ超）には該当しない。
