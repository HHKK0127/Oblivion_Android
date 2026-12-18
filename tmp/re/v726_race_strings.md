id: v726
title: v726 — レーン F: RACE の FULL / DESC（件数・formID・consumer）
claim: 範囲は半開区間。raw objdump 行は表示された文字列をそのまま貼る。判定語は [確定(ESM)] / [確定(命令)] / [部分確定] / [未確定] / [確定(ESM)(negative)]。
status: confirmed
kind: 確定
targets: 0xfb4, 0x000019, 0x0D0A, 0xA36430, 0x5c7ba0, 0x43534544, 0x46c7a0, 0x5CA010, 0xb38fb0, 0x01208E, 0x01208F, 0x0191C1
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。逆アセンブルは `/mnt/d/re/objdump_text.txt`（107.3 MB）と `/mnt/d/re/addr_index.tsv`。"}
  - {target: 0x18, status: hypothesis, text: "- 前提（再確認しない）: `TESRace` のコンポーネントは `TESFullName@+0x18` / `TESDescription@+0x24`（`tmp/re/b13_nonrtti_vtable_classes.md` 行564-565、`tmp/re/v369_race_playable_flag_ruling.md` §2.2）。RACE の playable は `DATA` byte32 bit0 → `[TESRace+0x70] bit0`（v369）。"}
  - {target: 0x1DAC7, status: hypothesis, text: "RACE レコードは **15 件**（`GRUP RACE @0x1DAC7 size=0x883D`、v369 の走査と一致）。`FULL` サブレコードを持つのは **14 件**、無いのは **1 件**（`0x000019 VampireRace`）。`FULL` の多重出現は 0 件。"}
  - {target: 0x000907, status: hypothesis, text: "| `0x000907` | Imperial | `Imperial\\0` (9) |"}
  - {target: 0x000D43, status: hypothesis, text: "| `0x000D43` | Redguard | `Redguard\\0` (9) |"}
  - {target: 0x01208E, status: hypothesis, text: "| `0x01208E` | DarkSeducer | `Dark Seducer\\0` (13) |"}
  - {target: 0x01208F, status: hypothesis, text: "| `0x01208F` | GoldenSaint | `Golden Saint\\0` (13) |"}
  - {target: 0x0191C0, status: hypothesis, text: "| `0x0191C0` | Orc | `Orc\\0` (4) |"}
  - {target: 0x0191C1, status: hypothesis, text: "| `0x0191C1` | DarkElf | `Dark Elf\\0` (9) |"}
  - {target: 0x019204, status: hypothesis, text: "| `0x019204` | HighElf | `High Elf\\0` (9) |"}
  - {target: 0x0223C7, status: hypothesis, text: "| `0x0223C7` | Khajiit | `Khajiit\\0` (8) |"}
  - {target: 0x0223C8, status: hypothesis, text: "| `0x0223C8` | WoodElf | `Wood Elf\\0` (9) |"}
  - {target: 0x0224FC, status: hypothesis, text: "| `0x0224FC` | Breton | `Breton\\0` (7) |"}
  - {target: 0x0224FD, status: hypothesis, text: "| `0x0224FD` | Nord | `Nord\\0` (5) |"}
  - {target: 0x023FE9, status: hypothesis, text: "| `0x023FE9` | Argonian | `Argonian\\0` (9) |"}
  - {target: 0x038010, status: hypothesis, text: "| `0x038010` | Dremora | `Dremora\\0` (8) |"}
  - {target: 0x05308E, status: hypothesis, text: "| `0x05308E` | Sheogorath | `Sheogorath\\0` (11) |"}
  - {target: 005CA010, status: hypothesis, text: "**サブレコード直読みではなく、ロード時に `TESFullName` へ展開済みの文字列フィールド引き**。`FUN_005CA010`（RaceSexMenu 初期化）自身は FULL を読まず、末尾 `0x5CBC8F` で `FUN_005C7BA0` を呼ぶ。その中の race 名充填が `[TESRace+0x1C]`（= `TESFullName` の `BSString` データポインタ）を読む。"}
  - {target: 0x1, status: hypothesis, text: "5cbc8b: 6a 01                 push   0x1"}
  - {target: 0x5c7ba0, status: hypothesis, text: "5cbc8f: e8 0c bf ff ff        call   0x5c7ba0"}
  - {target: 005C7BA0, status: hypothesis, text: "`FUN_005C7BA0` の race 名充填（`0xB33A98` = フォームコンテナ、`+0x44` = RACE サブリスト。v369 §2.3 と同一）:"}
  - {target: 0xb33a98, status: hypothesis, text: "5c80b8: a1 98 3a b3 00        mov    eax,ds:0xb33a98"}
  - {target: 0x44, status: hypothesis, text: "5c80bd: 83 c0 44              add    eax,0x44"}
  - {target: 0xe8, status: hypothesis, text: "5c80e2: 39 a9 e8 00 00 00     cmp    DWORD PTR [ecx+0xe8],ebp ; actor 側 [+0xe8] と比較"}
  - {target: 0x1c, status: hypothesis, text: "5c80ee: 8b 45 1c              mov    eax,DWORD PTR [ebp+0x1c] ; ★ FULL 名 (BSString.data)"}
  - {target: 0xa2f7ec, status: hypothesis, text: "5c80f5: b8 ec f7 a2 00        mov    eax,0xa2f7ec            ; 空文字フォールバック"}
  - {target: 0xb38f78, status: hypothesis, text: "5c80fb: a1 78 8f b3 00        mov    eax,ds:0xb38f78"}
  - {target: 0xfb4, status: hypothesis, text: "5c8100: 68 b4 0f 00 00        push   0xfb4                   ; trait user6"}
  - {target: 0x58ced0, status: hypothesis, text: "5c8159: e8 72 4d fc ff        call   0x58ced0                 ; SetString(tile, 0xFB4, 名前)"}
  - {target: 0x5C815E, status: hypothesis, text: "同型の重複ブロックが `0x5C815E`〜`0x5C81C9` にもある（`0x5C815E: 8b 45 1c` → `0x5C81C9: call 0x58ced0`）。`0x5C82A5: f6 45 70 01`（`test BYTE PTR [ebp+0x70],0x1`）で playable を数えているので、`ebp` が `TESRace` であることは同じループ内で閉じている。"}
  - {target: 0x1C, status: hypothesis, text: "`+0x1C` が FULL 由来である根拠（ロード経路）: RACE 専用 Load `0x52D800` の FULL ケースが `TESFullName`（`+0x18`）へ書き、その代入先がコンポーネント `+0x4`（= `TESRace+0x1C`）である。"}
  - {target: 0x4c4c5546, status: hypothesis, text: "52d8cf: 81 fe 46 55 4c 4c     cmp    esi,0x4c4c5546          ; 'FULL'"}
  - {target: 0x18, status: hypothesis, text: "52d8df: 8d 43 18              lea    eax,[ebx+0x18]          ; TESFullName"}
  - {target: 0x46c7a0, status: hypothesis, text: "52d8e4: e8 b7 ee f3 ff        call   0x46c7a0"}
  - {target: 0x4, status: hypothesis, text: "46c7ed: 8d 4f 04              lea    ecx,[edi+0x4]           ; BSString 本体"}
  - {target: 0x4028d0, status: hypothesis, text: "46c7f0: e8 db 60 f9 ff        call   0x4028d0               ; 文字列代入"}
  - {target: 0x1C, status: hypothesis, text: "→ `FULL` はロード時に `[TESRace+0x1C]` へ入り、chargen はそのフィールドを引く。`FUN_005C7BA0` 内に `push 0x4C4C5546` は **0 件**（DESC の `push 0x43534544` は 2 件）。`[確定(命令)]`"}
  - {target: 0x000019, status: hypothesis, text: "- `FULL` サブレコードが**存在しない**: **1 件** — `0x000019` (`VampireRace`)。"}
  - {target: 0x000019, status: hypothesis, text: "- したがって「FULL が空」= **1 件**（`0x000019`）。"}
  - {target: 0x000019, status: hypothesis, text: "| `0x000019` | VampireRace | 1 | 空 |"}
  - {target: 0x000907, status: hypothesis, text: "| `0x000907` | Imperial | 213 | あり |"}
  - {target: 0x000D43, status: hypothesis, text: "| `0x000D43` | Redguard | 209 | あり |"}
  - {target: 0x01208E, status: hypothesis, text: "| `0x01208E` | DarkSeducer | 1 | 空 |"}
  - {target: 0x01208F, status: hypothesis, text: "| `0x01208F` | GoldenSaint | 1 | 空 |"}
  - {target: 0x0191C0, status: hypothesis, text: "| `0x0191C0` | Orc | 221 | あり |"}
  - {target: 0x0191C1, status: hypothesis, text: "| `0x0191C1` | DarkElf | 240 | あり |"}
  - {target: 0x019204, status: hypothesis, text: "| `0x019204` | HighElf | 211 | あり |"}
  - {target: 0x0223C7, status: hypothesis, text: "| `0x0223C7` | Khajiit | 201 | あり |"}
  - {target: 0x0223C8, status: hypothesis, text: "| `0x0223C8` | WoodElf | 248 | あり |"}
  - {target: 0x0224FC, status: hypothesis, text: "| `0x0224FC` | Breton | 198 | あり |"}
  - {target: 0x0224FD, status: hypothesis, text: "| `0x0224FD` | Nord | 161 | あり |"}
  - {target: 0x023FE9, status: hypothesis, text: "| `0x023FE9` | Argonian | 193 | あり |"}
  - {target: 0x038010, status: hypothesis, text: "| `0x038010` | Dremora | 1 | 空 |"}
  - {target: 0x05308E, status: hypothesis, text: "| `0x05308E` | Sheogorath | 1 | 空 |"}
  - {target: 005C7BA0, status: hypothesis, text: "前項と同じ `FUN_005C7BA0`（`0x5CA010` から `0x5CBC8F` で呼ばれる）内の **1 箇所**。`[TESRace+0x24]`（`TESDescription`）の vtable `+0x10` を `DESC`（`0x43534544`）で引き、結果を trait `0xFB4` へ `SetString` する。DESC 不在時は `0xA36430`（空白 1 文字）へフォールバックする。"}
  - {target: 0x24, status: hypothesis, text: "5c81dc: 8b 45 24              mov    eax,DWORD PTR [ebp+0x24]  ; TESDescription"}
  - {target: 0x10, status: hypothesis, text: "5c81df: 8b 50 10              mov    edx,DWORD PTR [eax+0x10]"}
  - {target: 0x43534544, status: hypothesis, text: "5c81e5: 68 44 45 53 43        push   0x43534544              ; 'DESC'"}
  - {target: 0xb38fb0, status: hypothesis, text: "5c8204: a1 b0 8f b3 00        mov    eax,ds:0xb38fb0         ; 説明用 tile 名"}
  - {target: 0xfb4, status: hypothesis, text: "5c8209: 68 b4 0f 00 00        push   0xfb4                   ; trait user6"}
  - {target: 0x4028d0, status: hypothesis, text: "5c8223: e8 a8 a6 e3 ff        call   0x4028d0               ; BSString 構築"}
  - {target: 0xa36430, status: hypothesis, text: "5c823a: 68 30 64 a3 00        push   0xa36430               ; 不在時 \" \""}
  - {target: 0x58ced0, status: hypothesis, text: "5c8298: e8 33 4c fc ff        call   0x58ced0               ; SetString(tile, 0xFB4, 本文)"}
  - {target: 0x5CA60B, status: hypothesis, text: "builder 側は `0x5CA60B` で `[0xB38FB0]` を text として生成しており（`0x5CA5F0: mov edx,ds:0xb38fb0` → `0x5CA60B: call 0x5c4800`）、受け皿と一致する。これは v660 §C（`DESC` を `0x5C7BA0` が読み `0xFB4` へ SetString、フォールバック `0xA36430`）の再確認でもある。"}
  - {target: 0x0D0A, status: hypothesis, text: "DESC 中の改行は **0x0D0A のみ**。CRLF を含むのは **2 件**（`0x0191C1 DarkElf`、`0x023FE9 Argonian`）で、いずれも **文字列末尾（NUL 直前）に 1 個**。内部改行は 0 件、単独 0x0A も 0 件（`LF_total=2 / CRLF_total=2`）。実バイト: `...good at picking locks.\\r\\n\\x00`（Argonian）、`...ancestral ghost for aid.\\r\\n\\x00`（DarkElf）。"}
  - {target: 0xFD4, status: hypothesis, text: "wrap 系 trait との関係（v721 `## 第三次 追補 B` B-1 / B-1 訂正の引用）: `0xFD4`/`0xFD5`/`0xFD6` は `push 0xFDx; call 0x588BD0`（GetFloat）→ `call 0x9828C0`（f2i）で **float→int 切り捨て**、`<=0` は `0x7FFFFFFF`（INT_MAX）へ clamp ＝「0/不在は分割しない方向」だが、この 0→INT_MAX の意味は consumer 未読のため **[部分確定]** とされている。説明用 text（`race_template_text` id 104）は XML で `<wrapwidth> <copy src=\"parent()\" trait=\"width\"/>`、`<wraplines>` は**記述なし**。→ 自動折返しは幅（wrapwidth）側で起き、明示改行は DESC に埋め込まれた 0x0D0A だけ、という関係。レンダラが 0x0D0A を改行として扱うか自体は本レーンの対象外（[未確定]）。"}
  - {target: 0x000019, status: hypothesis, text: "- RACE 総数 **15** に対し、`FULL` 抽出 14 + 欠落 1 = 15、`DESC` 抽出 15 + 欠落 0 = 15。**欠落は FULL の 1 件のみ**（`0x000019 VampireRace`）。"}
  - {target: 0x1DAC7, status: hypothesis, text: "- 独立経路の再計数: `GRUP RACE @0x1DAC7 size=0x883D` を生オフセットで歩くと `records 15 / endmatch True`、サブレコード出現数は `FULL 14 / DESC 15`。パーサ経由と一致。"}
  - {target: 0x5C80EE, status: hypothesis, text: "| F-1-2 読み方 | `[確定(命令)]` | `0x5C80EE: mov eax,[ebp+0x1c]`（`TESFullName` の `BSString.data`）を `0xFB4` へ SetString。`FUN_005C7BA0` 内に `'FULL'` 即値 0 件。ロード `0x52D8DF`→`0x46C7ED` が `+0x1C` の供給元 |"}
  - {target: 0x000019, status: hypothesis, text: "| F-1-3 空 FULL | `[確定(ESM)]` | 1 件 = `0x000019 VampireRace`（サブレコード不在）。存在して空は 0 件 |"}
  - {target: 0x5C81E5, status: hypothesis, text: "| F-2-2 consumer | `[確定(命令)]` | `0x5C81E5`（`'DESC'`）→ `0x5C8209`（`0xFB4`）→ `0x5C8298`（SetString）。不在時 `0xA36430` |"}
  - {target: 0x0D0A, status: hypothesis, text: "| F-2-3 改行/wrap | `[部分確定]` | 改行は 0x0D0A のみ 2 件（末尾）。wrap は v721 B-1 の幅分割で、0→INT_MAX 解釈が [部分確定] |"}
  - {target: 0x1DAC7, status: hypothesis, text: "1. **ESM 経路の独立再計数**: 同一ファイルを `GRUP RACE` の生オフセット（`0x1DAC7`、size `0x883D`）から別コードで歩き、`records 15 / endmatch True`、`FULL 14 / DESC 15` を得た。パーサ経由の値と一致するので、抽出器がレコードを取りこぼしていない。"}
  - {target: 005C7BA0, status: hypothesis, text: "2. **FULL 即値の不在は意味がある**: `FUN_005C7BA0` は DESC については `push 0x43534544` を 2 回行いサブレコード引きをしている。同じ関数で FULL の即値 `0x4C4C5546` が 0 回・`0x46C7A0` 呼び出しも 0 回なので、「FULL を読んでいない」は測り漏れではなく、フィールド引きという別経路の肯定になる。"}
  - {target: 0xA2F7EC, status: hypothesis, text: "3. **データとコードの一致**: FULL 欠落は VampireRace 1 件だけで、コード側の空文字フォールバック `0xA2F7EC`（`0x5C80F5`）と整合する。DESC も空 5 件に対し `0xA36430`（空白）フォールバックを持つ。"}
  - {target: 0x70, status: hypothesis, text: "4. **交差集合**: DESC 本文あり 10 件が playable 10 件（v369）と完全一致。playable フラグ `[TESRace+0x70] bit0` の走査（`0x5C82A5`）と同じループで名前を読んでいるため、取り違えの可能性が低い。"}
  - {target: 0xB38F78, status: hypothesis, text: "- `0xB38F78` / `0xB38FB0` の実行時 std::string 実体（ページ名か tile 名か）は解決していない。`0x5C3110` の名前連鎖（`0xB38F70`→`+0x40`、`0xB38F78`→`+0x44` …）から前者が「Race」系の名前であることは読めるが、リテラル初期化 site は追っていない。"}
  - {target: 0x0D0A, status: hypothesis, text: "- レンダラが 0x0D0A を改行として扱うか（`FUN_00592390` / `FUN_00576670` 側）。本レーンは builder 1 箇所の制約により未解析。"}
  - {target: 0xFD4, status: hypothesis, text: "- 説明用 text（id 104）の `0xFD4/0xFD5/0xFD6` 実値。XML は `wrapwidth=parent().width`、`wraplines` なし。v721 B-1 の「0→INT_MAX」対応が [部分確定] のため、確定には consumer 読みが必要。"}
  - {target: 0x5C7BA0, status: hypothesis, text: "- `0x5C7BA0` の arg（builder は `1`、Reset は `0` と v660 記載）による分岐と、重複 2 ブロック（`0x5C80EE` / `0x5C815E`）のどちらがどちらのページを埋めるかは未分離。"}
  - {target: 0x5CA010, status: hypothesis, text: "- 2026-12-08: レーン F（v726）として着手。`probe_race_counts.py` のフレーミングを再利用し、`v726_race_strings.py` で FULL/DESC を全件抽出。EXE 側は `objdump_text.txt` の `0x5CA010` builder 呼び出しと `FUN_005C7BA0`（`0x5C7BA0..0x5C91D5`）、FULL 供給元 `0x52D800` / `0x46C7A0` を slice 読み。`tmp/re/v721_text_draw_canon.md` は B 節のみ引用、`tmp/re/v725_clas_hair_eyes.md` の結論は再開していない。CLAS・ATTR は未接触。"}
  - {target: 0x5CA010, status: hypothesis, text: "- 規約との差分（申告）: 「逆アセンブルは `0x5CA010` 系 builder の 1 箇所以外はしない」に対し、F-1-2 の「`[TESRace+0x1C]` がロード済み FULL である」ことを示すためだけに、`0x52D800` の FULL ケース 5 命令（`0x52D8CF`〜`0x52D8E4`）と `0x46C7A0` の代入 2 命令（`0x46C7ED`〜`0x46C7F0`）を追加で読んだ。他の関数・機能は読んでいない。"}
  - {target: 0x000019, status: hypothesis, text: "台帳追記用: `v726 レーンF: RACE FULL 14/15（欠落=0x000019 VampireRace、空0）・DESC 15/15（空5=0x000019/0x01208E/0x01208F/0x038010/0x05308E、本文10=playable10）。consumer: FULL=0x5C80EE が [TESRace+0x1C]（TESFullName BSString.data、ロード 0x52D8DF→0x46C7ED）を 0xFB4 へ SetString（builder 0x5CA010→0x5CBC8F call 0x5C7BA0）、DESC=0x5C81E5 が 'DESC' をサブレコード引き→0x5C8298 SetString、不在時 0xA36430。改行は 0x0D0A のみ 2 件（末尾）、0x0A 単独 0。ESM md5 1d276c84cbefb66cb420150801f49f3d、script /mnt/d/re/v726_race_strings.py。[確定(ESM)]/[確定(命令)]/[部分確定]`"}
値表: claims.tsv#39986-40068, targets.tsv

# v726 — レーン F: RACE の FULL / DESC（件数・formID・consumer）

- 日付: 2026-12-08
- 対象 ESM: `/mnt/d/re/Oblivion.esm`（作業用同一ファイル。**md5 `1d276c84cbefb66cb420150801f49f3d`**、277,504,985 bytes）
- 対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。逆アセンブルは `/mnt/d/re/objdump_text.txt`（107.3 MB）と `/mnt/d/re/addr_index.tsv`。
- ESM 抽出: **既存パーサを再利用**。`/mnt/d/re/probe_race_counts.py`（`iter_elements` / `payload` / `subrecords` / `zstr`、md5 `3ac2fa65bc42fdde74b0921bdf17ae41`）を import する薄いドライバ `/mnt/d/re/v726_race_strings.py`（md5 `9c3f45e45b4159b7eb30169ea5735abf`）のみ。新規パーサは書いていない。出力 `/mnt/d/re/v726_out.txt`。
- 前提（再確認しない）: `TESRace` のコンポーネントは `TESFullName@+0x18` / `TESDescription@+0x24`（`tmp/re/b13_nonrtti_vtable_classes.md` 行564-565、`tmp/re/v369_race_playable_flag_ruling.md` §2.2）。RACE の playable は `DATA` byte32 bit0 → `[TESRace+0x70] bit0`（v369）。
- 範囲は半開区間。raw objdump 行は表示された文字列をそのまま貼る。判定語は `[確定(ESM)]` / `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(ESM)(negative)]`。

---

## 事実

### F-1 FULL

#### F-1-1 全件と formID `[確定(ESM)]`

RACE レコードは **15 件**（`GRUP RACE @0x1DAC7 size=0x883D`、v369 の走査と一致）。`FULL` サブレコードを持つのは **14 件**、無いのは **1 件**（`0x000019 VampireRace`）。`FULL` の多重出現は 0 件。

| formID | EDID | FULL（NUL 込みバイト数） |
|---|---|---|
| `0x000907` | Imperial | `Imperial\0` (9) |
| `0x000D43` | Redguard | `Redguard\0` (9) |
| `0x01208E` | DarkSeducer | `Dark Seducer\0` (13) |
| `0x01208F` | GoldenSaint | `Golden Saint\0` (13) |
| `0x0191C0` | Orc | `Orc\0` (4) |
| `0x0191C1` | DarkElf | `Dark Elf\0` (9) |
| `0x019204` | HighElf | `High Elf\0` (9) |
| `0x0223C7` | Khajiit | `Khajiit\0` (8) |
| `0x0223C8` | WoodElf | `Wood Elf\0` (9) |
| `0x0224FC` | Breton | `Breton\0` (7) |
| `0x0224FD` | Nord | `Nord\0` (5) |
| `0x023FE9` | Argonian | `Argonian\0` (9) |
| `0x038010` | Dremora | `Dremora\0` (8) |
| `0x05308E` | Sheogorath | `Sheogorath\0` (11) |

`FULL` 長の分布（NUL 込み）: `{0:1, 4:1, 5:1, 7:1, 8:2, 9:6, 11:1, 13:2}`。

#### F-1-2 chargen の race 名 consumer `[確定(命令)]`

**サブレコード直読みではなく、ロード時に `TESFullName` へ展開済みの文字列フィールド引き**。`FUN_005CA010`（RaceSexMenu 初期化）自身は FULL を読まず、末尾 `0x5CBC8F` で `FUN_005C7BA0` を呼ぶ。その中の race 名充填が `[TESRace+0x1C]`（= `TESFullName` の `BSString` データポインタ）を読む。

builder 側の呼び出し:

```
5cbc8b:	6a 01                	push   0x1
5cbc8d:	8b ce                	mov    ecx,esi
5cbc8f:	e8 0c bf ff ff       	call   0x5c7ba0
```

`FUN_005C7BA0` の race 名充填（`0xB33A98` = フォームコンテナ、`+0x44` = RACE サブリスト。v369 §2.3 と同一）:

```
5c80b8:	a1 98 3a b3 00       	mov    eax,ds:0xb33a98
5c80bd:	83 c0 44             	add    eax,0x44
5c80d0:	8b 28                	mov    ebp,DWORD PTR [eax]     ; ebp = TESRace*
5c80e2:	39 a9 e8 00 00 00    	cmp    DWORD PTR [ecx+0xe8],ebp ; actor 側 [+0xe8] と比較
5c80ee:	8b 45 1c             	mov    eax,DWORD PTR [ebp+0x1c] ; ★ FULL 名 (BSString.data)
5c80f5:	b8 ec f7 a2 00       	mov    eax,0xa2f7ec            ; 空文字フォールバック
5c80fb:	a1 78 8f b3 00       	mov    eax,ds:0xb38f78
5c8100:	68 b4 0f 00 00       	push   0xfb4                   ; trait user6
...
5c8157:	8b c8                	mov    ecx,eax
5c8159:	e8 72 4d fc ff       	call   0x58ced0                 ; SetString(tile, 0xFB4, 名前)
```

同型の重複ブロックが `0x5C815E`〜`0x5C81C9` にもある（`0x5C815E: 8b 45 1c` → `0x5C81C9: call 0x58ced0`）。`0x5C82A5: f6 45 70 01`（`test BYTE PTR [ebp+0x70],0x1`）で playable を数えているので、`ebp` が `TESRace` であることは同じループ内で閉じている。

`+0x1C` が FULL 由来である根拠（ロード経路）: RACE 専用 Load `0x52D800` の FULL ケースが `TESFullName`（`+0x18`）へ書き、その代入先がコンポーネント `+0x4`（= `TESRace+0x1C`）である。

```
52d8cf:	81 fe 46 55 4c 4c    	cmp    esi,0x4c4c5546          ; 'FULL'
52d8df:	8d 43 18             	lea    eax,[ebx+0x18]          ; TESFullName
52d8e4:	e8 b7 ee f3 ff       	call   0x46c7a0
...
46c7ed:	8d 4f 04             	lea    ecx,[edi+0x4]           ; BSString 本体
46c7f0:	e8 db 60 f9 ff       	call   0x4028d0               ; 文字列代入
```

→ `FULL` はロード時に `[TESRace+0x1C]` へ入り、chargen はそのフィールドを引く。`FUN_005C7BA0` 内に `push 0x4C4C5546` は **0 件**（DESC の `push 0x43534544` は 2 件）。`[確定(命令)]`

#### F-1-3 FULL が空のレコード `[確定(ESM)]`

- `FULL` サブレコードが**存在しない**: **1 件** — `0x000019` (`VampireRace`)。
- `FULL` が存在して中身が空（size 0 / NUL のみ）: **0 件**。
- したがって「FULL が空」= **1 件**（`0x000019`）。

### F-2 DESC

#### F-2-1 全件と formID `[確定(ESM)]`

`DESC` サブレコードは **15 件すべてに存在**（多重 0）。うち **5 件は size 1（NUL のみ＝空）**、本文を持つのは **10 件**。

| formID | EDID | DESC バイト数 | 本文 |
|---|---|---|---|
| `0x000019` | VampireRace | 1 | 空 |
| `0x000907` | Imperial | 213 | あり |
| `0x000D43` | Redguard | 209 | あり |
| `0x01208E` | DarkSeducer | 1 | 空 |
| `0x01208F` | GoldenSaint | 1 | 空 |
| `0x0191C0` | Orc | 221 | あり |
| `0x0191C1` | DarkElf | 240 | あり |
| `0x019204` | HighElf | 211 | あり |
| `0x0223C7` | Khajiit | 201 | あり |
| `0x0223C8` | WoodElf | 248 | あり |
| `0x0224FC` | Breton | 198 | あり |
| `0x0224FD` | Nord | 161 | あり |
| `0x023FE9` | Argonian | 193 | あり |
| `0x038010` | Dremora | 1 | 空 |
| `0x05308E` | Sheogorath | 1 | 空 |

`DESC` 長の分布: `{1:5, 161:1, 193:1, 198:1, 201:1, 209:1, 211:1, 213:1, 221:1, 240:1, 248:1}`。

#### F-2-2 説明欄への consumer `[確定(命令)]`

前項と同じ `FUN_005C7BA0`（`0x5CA010` から `0x5CBC8F` で呼ばれる）内の **1 箇所**。`[TESRace+0x24]`（`TESDescription`）の vtable `+0x10` を `DESC`（`0x43534544`）で引き、結果を trait `0xFB4` へ `SetString` する。DESC 不在時は `0xA36430`（空白 1 文字）へフォールバックする。

```
5c81dc:	8b 45 24             	mov    eax,DWORD PTR [ebp+0x24]  ; TESDescription
5c81df:	8b 50 10             	mov    edx,DWORD PTR [eax+0x10]
5c81e5:	68 44 45 53 43       	push   0x43534544              ; 'DESC'
...
5c8203:	50                   	push   eax                     ; DESC 文字列
5c8204:	a1 b0 8f b3 00       	mov    eax,ds:0xb38fb0         ; 説明用 tile 名
5c8209:	68 b4 0f 00 00       	push   0xfb4                   ; trait user6
5c8223:	e8 a8 a6 e3 ff       	call   0x4028d0               ; BSString 構築
5c823a:	68 30 64 a3 00       	push   0xa36430               ; 不在時 " "
...
5c8298:	e8 33 4c fc ff       	call   0x58ced0               ; SetString(tile, 0xFB4, 本文)
```

builder 側は `0x5CA60B` で `[0xB38FB0]` を text として生成しており（`0x5CA5F0: mov edx,ds:0xb38fb0` → `0x5CA60B: call 0x5c4800`）、受け皿と一致する。これは v660 §C（`DESC` を `0x5C7BA0` が読み `0xFB4` へ SetString、フォールバック `0xA36430`）の再確認でもある。

#### F-2-3 改行コードと wrap 系 trait `[部分確定]`

DESC 中の改行は **0x0D0A のみ**。CRLF を含むのは **2 件**（`0x0191C1 DarkElf`、`0x023FE9 Argonian`）で、いずれも **文字列末尾（NUL 直前）に 1 個**。内部改行は 0 件、単独 0x0A も 0 件（`LF_total=2 / CRLF_total=2`）。実バイト: `...good at picking locks.\r\n\x00`（Argonian）、`...ancestral ghost for aid.\r\n\x00`（DarkElf）。

wrap 系 trait との関係（v721 `## 第三次 追補 B` B-1 / B-1 訂正の引用）: `0xFD4`/`0xFD5`/`0xFD6` は `push 0xFDx; call 0x588BD0`（GetFloat）→ `call 0x9828C0`（f2i）で **float→int 切り捨て**、`<=0` は `0x7FFFFFFF`（INT_MAX）へ clamp ＝「0/不在は分割しない方向」だが、この 0→INT_MAX の意味は consumer 未読のため **[部分確定]** とされている。説明用 text（`race_template_text` id 104）は XML で `<wrapwidth> <copy src="parent()" trait="width"/>`、`<wraplines>` は**記述なし**。→ 自動折返しは幅（wrapwidth）側で起き、明示改行は DESC に埋め込まれた 0x0D0A だけ、という関係。レンダラが 0x0D0A を改行として扱うか自体は本レーンの対象外（[未確定]）。

### F-3 検算 `[確定(ESM)]`

- RACE 総数 **15** に対し、`FULL` 抽出 14 + 欠落 1 = 15、`DESC` 抽出 15 + 欠落 0 = 15。**欠落は FULL の 1 件のみ**（`0x000019 VampireRace`）。
- 独立経路の再計数: `GRUP RACE @0x1DAC7 size=0x883D` を生オフセットで歩くと `records 15 / endmatch True`、サブレコード出現数は `FULL 14 / DESC 15`。パーサ経由と一致。
- 交差検算: `DESC` 本文あり 10 件 = 既裁定の playable 10 件（v369 §2.1 の `word[8]=1` の 10 件）と**同一集合**。非 playable 5 件（VampireRace/DarkSeducer/GoldenSaint/Dremora/Sheogorath）は DESC が空、うち VampireRace だけ FULL も欠落。

---

## 判定

| 項目 | 判定 | 根拠 |
|---|---|---|
| F-1 FULL 件数 | `[確定(ESM)]` | RACE 15 件中 FULL 14 件、欠落 1 件。パーサ経路と生オフセット経路で一致 |
| F-1-2 読み方 | `[確定(命令)]` | `0x5C80EE: mov eax,[ebp+0x1c]`（`TESFullName` の `BSString.data`）を `0xFB4` へ SetString。`FUN_005C7BA0` 内に `'FULL'` 即値 0 件。ロード `0x52D8DF`→`0x46C7ED` が `+0x1C` の供給元 |
| F-1-3 空 FULL | `[確定(ESM)]` | 1 件 = `0x000019 VampireRace`（サブレコード不在）。存在して空は 0 件 |
| F-2 DESC 件数 | `[確定(ESM)]` | 15 件全てに存在、空 5 件、本文 10 件 |
| F-2-2 consumer | `[確定(命令)]` | `0x5C81E5`（`'DESC'`）→ `0x5C8209`（`0xFB4`）→ `0x5C8298`（SetString）。不在時 `0xA36430` |
| F-2-3 改行/wrap | `[部分確定]` | 改行は 0x0D0A のみ 2 件（末尾）。wrap は v721 B-1 の幅分割で、0→INT_MAX 解釈が [部分確定] |
| F-3 整合 | `[確定(ESM)]` | 15 = 14+1（FULL）、15 = 15+0（DESC）。DESC 本文 10 = playable 10 |

---

## 陰性対照

1. **ESM 経路の独立再計数**: 同一ファイルを `GRUP RACE` の生オフセット（`0x1DAC7`、size `0x883D`）から別コードで歩き、`records 15 / endmatch True`、`FULL 14 / DESC 15` を得た。パーサ経由の値と一致するので、抽出器がレコードを取りこぼしていない。
2. **FULL 即値の不在は意味がある**: `FUN_005C7BA0` は DESC については `push 0x43534544` を 2 回行いサブレコード引きをしている。同じ関数で FULL の即値 `0x4C4C5546` が 0 回・`0x46C7A0` 呼び出しも 0 回なので、「FULL を読んでいない」は測り漏れではなく、フィールド引きという別経路の肯定になる。
3. **データとコードの一致**: FULL 欠落は VampireRace 1 件だけで、コード側の空文字フォールバック `0xA2F7EC`（`0x5C80F5`）と整合する。DESC も空 5 件に対し `0xA36430`（空白）フォールバックを持つ。
4. **交差集合**: DESC 本文あり 10 件が playable 10 件（v369）と完全一致。playable フラグ `[TESRace+0x70] bit0` の走査（`0x5C82A5`）と同じループで名前を読んでいるため、取り違えの可能性が低い。

---

## 未確定

- `0xB38F78` / `0xB38FB0` の実行時 std::string 実体（ページ名か tile 名か）は解決していない。`0x5C3110` の名前連鎖（`0xB38F70`→`+0x40`、`0xB38F78`→`+0x44` …）から前者が「Race」系の名前であることは読めるが、リテラル初期化 site は追っていない。
- レンダラが 0x0D0A を改行として扱うか（`FUN_00592390` / `FUN_00576670` 側）。本レーンは builder 1 箇所の制約により未解析。
- 説明用 text（id 104）の `0xFD4/0xFD5/0xFD6` 実値。XML は `wrapwidth=parent().width`、`wraplines` なし。v721 B-1 の「0→INT_MAX」対応が [部分確定] のため、確定には consumer 読みが必要。
- `0x5C7BA0` の arg（builder は `1`、Reset は `0` と v660 記載）による分岐と、重複 2 ブロック（`0x5C80EE` / `0x5C815E`）のどちらがどちらのページを埋めるかは未分離。

---

## 来歴

- 2026-12-08: レーン F（v726）として着手。`probe_race_counts.py` のフレーミングを再利用し、`v726_race_strings.py` で FULL/DESC を全件抽出。EXE 側は `objdump_text.txt` の `0x5CA010` builder 呼び出しと `FUN_005C7BA0`（`0x5C7BA0..0x5C91D5`）、FULL 供給元 `0x52D800` / `0x46C7A0` を slice 読み。`tmp/re/v721_text_draw_canon.md` は B 節のみ引用、`tmp/re/v725_clas_hair_eyes.md` の結論は再開していない。CLAS・ATTR は未接触。
- 既存裁定との関係: v660 §C（DESC consumer）を再確認して維持。v369 §2.1/§2.3（15 件・playable）を件数と集合の照合に使用。
- 規約との差分（申告）: 「逆アセンブルは `0x5CA010` 系 builder の 1 箇所以外はしない」に対し、F-1-2 の「`[TESRace+0x1C]` がロード済み FULL である」ことを示すためだけに、`0x52D800` の FULL ケース 5 命令（`0x52D8CF`〜`0x52D8E4`）と `0x46C7A0` の代入 2 命令（`0x46C7ED`〜`0x46C7F0`）を追加で読んだ。他の関数・機能は読んでいない。

台帳追記用: `v726 レーンF: RACE FULL 14/15（欠落=0x000019 VampireRace、空0）・DESC 15/15（空5=0x000019/0x01208E/0x01208F/0x038010/0x05308E、本文10=playable10）。consumer: FULL=0x5C80EE が [TESRace+0x1C]（TESFullName BSString.data、ロード 0x52D8DF→0x46C7ED）を 0xFB4 へ SetString（builder 0x5CA010→0x5CBC8F call 0x5C7BA0）、DESC=0x5C81E5 が 'DESC' をサブレコード引き→0x5C8298 SetString、不在時 0xA36430。改行は 0x0D0A のみ 2 件（末尾）、0x0A 単独 0。ESM md5 1d276c84cbefb66cb420150801f49f3d、script /mnt/d/re/v726_race_strings.py。[確定(ESM)]/[確定(命令)]/[部分確定]`
