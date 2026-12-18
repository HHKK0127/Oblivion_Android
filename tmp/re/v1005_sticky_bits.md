id: v1005
title: v1005 — sticky 参照 archive+0x174 種別マスクのビット定義・上位呼出・DLC 複数 BSA 名解決
claim: archive+0x174 は BSArchive が読込んだ BSA ヘッダ offset 0x20 の file_flags（0x42ee80 の 0x42ef90 で +0x154 へ 0x24 B 読込）。テストは下位 WORD のみで、bit0..8 は拡張子表 0xB04368 の値（kf/nif/egm/egt/tri/cmp/lod=0x1, dds/tga/bmp=0x2, xml=0x4, wav=0x8, mp3/lip=0x10, vso/pso/vsh/psh/lsl/h=0x20, spt=0x40, fnt/tex=0x80、未知拡張子=0x100）。sticky 0xB338E4 は 42ddf0/42e8e0/42ea60 のフォールバックでメタデータヒットしたアーカイブへ更新され（0x42df29/0x42ea4d/0x42eb8f）、42be10（42c910→0x42c943、refcount 0 + +0x194 bit1）だけで 0 に戻る。DLC の複数 BSA は辞書ではなく、Plugins.txt 各 .esp 行の '.esp' を '*.bsa' に置換し 'Data\\' を前置して FindFirstFileA/FindNextFileA（__findfirst64i32/__findnext64i32、0x9844ec/0x98461c）でディレクトリ列挙した全一致ファイルをカンマ区切りリスト末尾へ追加し、トークナイザ 0x98349c で順に 0x42f4c0 へ渡す。
status: confirmed
kind: 確定
targets: 0x174, 0xB04368, 0x42ba90, 0x42ef90, 0x42f5d4, 0x42de98, 0x42def1, 0x42e980, 0x42e9f0, 0x42eb00, 0x42eb43, 0x42ed7e, 0x42ee17, 0x42f438, 0x42f977, 0xB338E4, 0x42df29, 0x42ea4d, 0x42eb8f, 0x42be10, 0x42be27, 0x42be58, 0x42c910, 0x42c943, 0x42f610, 0x42f7d5, 0x42f7f2, 0x42f86c, 0x42f90e, 0x9844ec, 0x98461c, 0x98349c
evidence: 確定(命令), 確定(データ)
created: 2026-12-18
split: none

# v1005 — sticky 参照の archive+0x174 種別マスク・上位呼出・DLC 複数 BSA 名解決

計測日: 2026-12-18。対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、PE32 ImageBase `0x400000`）、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`、Steam Data（read-only）。
実命令は `python3 + capstone 5.0.7` で `/mnt/d/re/Oblivion.exe` の `.text` を再逆アセンブルして確認（結果: `/tmp/opencode/v1005_dis.txt`）。既知の入口 `0x42e96b`（sticky 参照）、`0xB338E0`（一覧）、`0x42ea4d`（更新）は再導出せず、その周辺の `archive+0x174` と上位呼出・DLC 名解決を対象にした。

## 1. 結論

- `archive+0x174`（WORD として参照）の正体は **BSArchive オブジェクト内に読込まれた BSA ヘッダ 36 B（`+0x154..+0x177`）の offset `0x20..0x23` = `file_flags`**。`+0x174` は `+0x154+0x20`。BSA ローダ `0x42ee80` が `0x42ef90` の仮想 read で `0x24` B を `+0x154` に読むため、ここに BSA 実ファイルの `file_flags` 下位 WORD が入る `[確定(命令)]`。
- 参照側はすべて `WORD PTR [archive+0x174]` のビットテストで、値は「そのファイル要求を扱えるアーカイブ種別」を表す。種別値は拡張子表 `0xB04368`（24 エントリ × 8 B: 先頭 4 B が拡張子文字列、後続 4 B が u32 マスク）を `0x42ba90` が二分探索して返す `[確定(命令)]`。
- bit0..8 が使われ、bit9..15 と上位 WORD をテストする命令は無い（ループ上限は `cmp ecx,9`、マスクは `test WORD`、表の値は最大 `0x100`）。実 BSA の `file_flags` 上位 16 bit には `0x11500041` / `0x3a8d0010` のような非ゼロ値もあるが、コードは下位 WORD しか見ない `[確定(命令+データ)]`。
- sticky `0xB338E4` は「検索でメタデータヒットしたアーカイブ」への自動更新のみで、明示的クリアはアーカイブ解放時 `0x42c910 → 0x42be10`（`0x42be27`/`0x42be58` で 0 代入）のみ。検索ミスや非 sticky 経路 `0x42e800` は sticky を書き換えない `[確定(命令)]`。
- DLC の複数 BSA は **辞書/ハッシュ検索ではなく、ワイルドカード付きディレクトリ列挙（`FindFirstFileA`/`FindNextFileA`）→ カンマ区切り文字列への追記 → `","` トークン分割 → 順次ロード**。`DLCShiveringIsles.esp` は `DLCShiveringIsles*.bsa` になり、`DLCShiveringIsles - Meshes/Sounds/Textures/Voices.bsa` の 4 本すべてが該当する `[確定(命令+データ)]`。

## 2. archive+0x174 の set 箇所

### 2.1 本番経路: BSA ヘッダ読込（36 B の offset 0x20）

- `0x42eec4: 8d be 54 01 00 00  lea edi,[esi+0x154]` — BSArchive の先頭 `esi` に対し、ヘッダ読込先 `edi = esi+0x154`。
- `0x42ef84: 6a 24              push 0x24` / `0x42ef86: 57 push edi` / `0x42ef90: ff d2 call edx` — 仮想メソッド `[esi+4]` で 0x24 B（36 B）を `esi+0x154` に読む。`0x42ef95: 81 3f 42 53 41 00 cmp DWORD PTR [edi],0x415342`（"BSA\0"）、`0x42efa1: cmp DWORD PTR [esi+0x158],0x67`（version ≤ 0x67）で妥当性確認。
- したがって `+0x174..+0x177` = `[edi+0x20..+0x23]` = BSA ヘッダの `file_flags`（offset 32..35）。この書込みは命令列ではなく 0x24 B バルク読込の一部。`objdump` 上で BSArchive 生成・読込範囲（0x42ca60–0x4303f0）に `+0x174` への直接 store は下記 override 以外に無い。

### 2.2 上書き経路（引数が非 0 のときだけ）

- `0x42f5c7: 66 8b 84 24 28 01 00 00  mov ax,WORD PTR [esp+0x128]` — `FUN_0042f4c0` の第 2 引数（short、呼出元スタック `[S+8]`）下位 16 bit を読む。
- `0x42f5cf: 66 85 c0 test ax,ax` / `0x42f5d2: 74 07 je 0x42f5db` / `0x42f5d4: 66 89 86 74 01 00 00 mov WORD PTR [esi+0x174],ax` — 非 0 のときだけ下位 WORD を上書き（上位 16 bit はヘッダ由来のまま残る）。
- ただし `0x42f4c0` の静的 xref は `0x42f95f` の `call 0x42f4c0` 1 件のみで、その直前に `0x42f95a: 6a 00 push 0` / `0x42f95c: 6a 00 push 0` と 0 を 2 つ積んでおり、第 2 引数は常に 0。PE ファイル内に `0x42f4c0` の絶対 dword 参照も 0 件だった。このため出荷バイナリの通常起動経路では **上書きは発火せず、`+0x174` は BSA ヘッダの `file_flags` 下位 WORD のまま** `[確定(命令)]`。

## 3. ビット定義（拡張子表 0xB04368 と 0x42ba90）

### 3.1 抽出した表の実体

`0xB04368` を PE の `.data` から read-only 抽出した 23 有効エントリ（8 B 単位、先頭 4 B はインライン文字列）：

```text
offset       ext(4B)  mask    ext(4B)  mask
0xB04368     kf       0x0001  nif      0x0001
0xB04370     egm      0x0001  egt      0x0001
0xB04378     tri      0x0001  cmp      0x0001
0xB04380     lod      0x0001  dds      0x0002
0xB04388     tga      0x0002  bmp      0x0002
0xB04390     xml      0x0004  wav      0x0008
0xB04398     mp3      0x0010  lip      0x0010
0xB043A0     vso      0x0020  pso      0x0020
0xB043A8     vsh      0x0020  psh      0x0020
0xB043B0     lsl      0x0020  h        0x0020
0xB043B8     spt      0x0040  fnt      0x0080
0xB043C0     tex      0x0080  (終端 0)
```

- `0x42ba90`（`FUN_0042ba90`）は先頭の `.` または 2 文字目 `.` を飛ばし、`0x42bacd: 8d 0c fd 68 43 b0 00 lea ecx,[edi*8+0xb04368]` と `0x42bad6: call 0x98262d`（stricmp）で二分探索。一致時 `0x42baf2: 8b 04 fd 6c 43 b0 00 mov eax,DWORD PTR [edi*8+0xb0436c]` で mask を返す。不一致時 `0x42bb01: b8 00 01 00 00 mov eax,0x100` を返す `[確定(命令)]`。
- `0x42f610` の冒頭 `0x42f678–0x42f6fb` で、この表を `0x98262d` により 8 B 単位でソートしている（`0x42f6c7..0x42f6f4` のスワップ）。値そのものは固定 `[確定(命令)]`。

### 3.2 ビットごとの意味（コード上の役割）

```text
bit  mask   拡張子（0x42ba90 が返す）                 コード上の役割（アーカイブ内包種別）
---- -----  ---------------------------------------  ------------------------------------------
0    0x0001 kf,nif,egm,egt,tri,cmp,lod              メッシュ/アニメ/FaceGen 系
1    0x0002 dds,tga,bmp                             テクスチャ系
2    0x0004 xml                                      メニュー/XML
3    0x0008 wav                                      サウンド/効果音
4    0x0010 mp3,lip                                  ボイス/リップ
5    0x0020 vso,pso,vsh,psh,lsl,h                    シェーダ系
6    0x0040 spt                                       スピードツリー（Trees）
7    0x0080 fnt,tex                                   フォント（+ tex）
8    0x0100 （表に無し。0x42bb01 の未知拡張子 fallback） Misc/その他
```

- 表に無い拡張子は `0x100`（bit8）になる。bit8 を含む BSA 実データとして `Oblivion - Misc.bsa` の `file_flags = 0x1a4`（bit8|bit7|bit5|bit2）を確認。
- **実データ照合**（Steam Data の 17 BSA ヘッダ offset 32 の `file_flags` 下位 WORD、read-only 実測）`[確定(データ)]`:

```text
BSA                                       file_flags(hex)  low16   set bits
Oblivion - Meshes.bsa                    0x41             0x0041  bit0,bit6
Oblivion - Textures - Compressed.bsa      0x2              0x0002  bit1
Oblivion - Sounds.bsa                     0x8              0x0008  bit3
Oblivion - Voices1.bsa                    0x10             0x0010  bit4
Oblivion - Voices2.bsa                    0x3a8d0010       0x0010  bit4（上位16bit非ゼロは無視）
Oblivion - Misc.bsa                       0x1a4            0x01a4  bit2,bit5,bit7,bit8
DLCShiveringIsles - Meshes.bsa            0x11500041       0x0041  bit0,bit6（上位16bit非ゼロは無視）
DLCShiveringIsles - Textures.bsa          0x2              0x0002  bit1
DLCShiveringIsles - Sounds.bsa            0x8              0x0008  bit3
DLCShiveringIsles - Voices.bsa            0x10             0x0010  bit4
DLCBattlehornCastle.bsa / DLCFrostcrag / DLCHorseArmor /
DLCOrrery / DLCThievesDen / DLCVileLair / Knights.bsa
                                          0x1b             0x001b  bit0,bit1,bit3,bit4
```

- いずれも拡張子表のビット割当と整合（Meshes に `spt` を含む bit6、Misc に XML/シェーダ/フォント/未知系、DLC 小型 BSA は複数種を 1 本に同梱）。bit9..15 に相当する `file_flags` ビットは無い／見られない。

## 4. テスト箇所の全列挙（`WORD PTR [archive+0x174]` を読む命令）

`objdump` の `+0x174]` 参照のうち BSArchive 系の 10 命令。`test` 9 箇所と mask 取出し 1 箇所。

```text
addr      bytes                    instruction                          役割・マスク源
--------  -----------------------  -----------------------------------  ----------------------------------------
0x42de98  66 85 8b 74 01 00 00     test WORD PTR [ebx+0x174],cx         FUN_42ddf0: sticky archive の種別適合
0x42def1  66 85 97 74 01 00 00     test WORD PTR [edi+0x174],dx         FUN_42ddf0: 一覧走査候補の種別適合
0x42e980  66 85 83 74 01 00 00     test WORD PTR [ebx+0x174],ax         FUN_42e8e0: sticky archive の種別適合
0x42e9f0  66 85 8e 74 01 00 00     test WORD PTR [esi+0x174],cx         FUN_42e8e0: 一覧走査候補の種別適合
0x42eb00  66 85 86 74 01 00 00     test WORD PTR [esi+0x174],ax         FUN_42ea60: sticky archive の種別適合
0x42eb43  66 85 96 74 01 00 00     test WORD PTR [esi+0x174],dx         FUN_42ea60: 一覧走査候補の種別適合
0x42ed7e  66 85 a8 74 01 00 00     test WORD PTR [eax+0x174],bp         FUN_42ec70: 一致アーカイブから一覧収集
0x42ee17  66 85 86 74 01 00 00     test WORD PTR [esi+0x174],ax         FUN_42edf0: 一致アーカイブのキャッシュ無効化
0x42f438  0f b7 8e 74 01 00 00     movzx ecx,WORD PTR [esi+0x174]       FUN_42ee80: 自アーカイブ mask を取出し 42edf0 へ
0x42f977  66 85 90 74 01 00 00     test WORD PTR [eax+0x174],dx          FUN_42f610: ロード済みアーカイブの型登録判定
```

- 各 `test` の直後は `je` で不一致アーカイブをスキップする。mask は `0x42e8e0` の `[ebp+0x10]` / `0x42ea60` の `[ebp+0xc]` / `0x42ddf0` の `[esp+0x28]` など呼出し引数で、`0xffff` のときは各関数冒頭で `0x42ba90` によりパス末尾 3 文字（拡張子）から算出（例: `0x42e92c: cmp DWORD PTR [ebp+0x10],0xffff`、`0x42e950: call 0x42ba90`）。
- `0x42f977` は `0x42f970: mov edx,1; 0x42f975: shl edx,cl` で `ecx=0..8` のビットを作り、一致かつ `0xB338E8[ecx]==0` ならそのアーカイブを `0xB338E8[ecx]` に格納（`0x42f98a: mov DWORD PTR [ecx*4+0xb338e8],eax`）。「読み込まれた順で最初にその bit を持つアーカイブ」を 9 bit 分登録する。`0xB338E8..0xB3392C` の 0x48 B は `0x42f628–0x42f632` の `memset`（`push 0x48; push 0; push 0xb338e8; call 0x981630`）で初期化される。
- `0x42f438` は `FUN_42ee80` の `param_5 != 0` のときのループで、自アーカイブの mask を `0x42edf0(..., mask)` に渡し、同じ mask を持つ全アーカイブの該当エントリを `*(entry+0xc) &= 0x80000000` で無効化する。

## 5. sticky `0xB338E4` の登録・解除条件と上位呼出

### 5.1 読み書き箇所（全数）

```text
addr      bytes                 instruction                         役割
--------  --------------------  ----------------------------------  -------------------------------------------
0x42de89  8b 1d e4 38 b3 00     mov ebx,DWORD PTR [0xb338e4]       FUN_42ddf0 が sticky を読む
0x42df29  89 3d e4 38 b3 00     mov DWORD PTR [0xb338e4],edi       FUN_42ddf0 フォールバックヒットで登録
0x42e96b  8b 1d e4 38 b3 00     mov ebx,DWORD PTR [0xb338e4]       FUN_42e8e0 が sticky を読む
0x42ea4d  89 35 e4 38 b3 00     mov DWORD PTR [0xb338e4],esi       FUN_42e8e0 フォールバックヒットで登録
0x42eaeb  8b 35 e4 38 b3 00     mov esi,DWORD PTR [0xb338e4]       FUN_42ea60 が sticky を読む
0x42eb8f  89 35 e4 38 b3 00     mov DWORD PTR [0xb338e4],esi       FUN_42ea60 フォールバックヒットで登録
0x42be27  89 3d e4 38 b3 00     mov DWORD PTR [0xb338e4],edi       FUN_42be10 冒頭で 0（edi=0）にクリア
0x42be58  89 3d e4 38 b3 00     mov DWORD PTR [0xb338e4],edi       FUN_42be10 末尾でも 0 にクリア
```

`0xB338E4` への書込はこの 5 箇所（登録 3・クリア 2）のみ。`0x42e800`（非 sticky 経路）と `0x42be70`（アーカイブ一覧破棄）は `0xB338E4` を参照しない。

### 5.2 登録（更新）条件

1. **`FUN_0042ddf0(dirPath, outPath, mask)`**（`0x42de89–0x42df29`）
   - 冒頭で sticky `ebx = [0xB338E4]` を取り、非 0 かつ `test WORD [ebx+0x174],cx`（`0x42de98`）が成立し、`0x42ce40` によるディレクトリ解決が成功すれば sticky を使う（sticky は変更しない）。
   - 不成立なら `0x42ded4: mov esi,[0xB338E0]` から一覧を先頭へ辿り、`0x42dee8: cmp edi,ebx; je 0x42df11` で旧 sticky を飛ばしつつ、`0x42def1` の mask 一致＋`0x42ce40` 成功で最初の候補を採用。`0x42df29` で `DAT_00b338e4 = edi` に更新する。
2. **`FUN_0042e8e0(path, arg2, mask)`**（ファイル読込系、`0x42e96b–0x42ea4d`）
   - `0x42e96b` で sticky を取り、非 0＋mask 一致（`0x42e980`）＋`42ce40`（ディレクトリ解決）＋`42d000`（ファイル解決）成功なら `0x42e9bb` から `0x42e070` を呼んで返す（sticky 変更なし）。
   - 不成立/不一致/ミスなら `0x42e9d4: mov ebx,[0xB338E0]` の一覧を先頭から走査。`0x42e9e6: cmp esi,[esp+0x14]; je` で旧 sticky をスキップし、`0x42e9f0` の mask 一致＋`42ce40`＋`42d000` 成功時に `0x42ea4d` で sticky をそのアーカイブへ更新してから `0x42ea53: call 0x42e070` を呼ぶ。
   - 更新は「メタデータ解決（`42ce40`/`42d000`）成功時」で、その後のファイル読込 `42e070` の成否より前。一覧を最後までミスした場合は `0x42ea33: xor eax,eax` で返し sticky は不変。
3. **`FUN_0042ea60(path, mask)`**（存在確認/アーカイブポインタ返し系、`0x42eaeb–0x42eb8f`）
   - `0x42eaeb` で sticky を取り、mask 一致＋`0x42e020` 成功なら sticky を返す。不成立なら `0x42eb29` から一覧を走査し、`0x42eb39` で旧 sticky をスキップ、`0x42eb43` の mask 一致＋`42ce40`＋`42d000` 成功時に `0x42eb8f` で sticky を更新して返す。一覧ミス時は 0 を返し sticky 不変。
   - ラッパ `FUN_0042eba0`（`0x42eba0–0x42ebb7`、`42ea60 != 0` を bool で返す）経由の呼出も同じ更新条件。

**上位呼出（call 元）**:

```text
call 元        含む関数           条件/引数
------------  -----------------  --------------------------------------------------------------
0x6a9d35      FUN_006a9cd0       0x6ac8be（サウンドパス末尾 '\'）→ 6a9d11 で [0xB04460]==0 の枝。
                                  パスへ "*.wav" を追記し mask=8（wav）で 42ddf0(dir,out,8) を呼ぶ。
                                 [0xB04460] は bInvalidateOlderFiles:Archive（既定 1、0xA362F8）。
0x430faf      FUN_430ef0         FileFinder 仮想呼出の戻りが 2 の枝。引数 (path, param_3, param_4)。
0x43467b      FUN_434650         [this+0x24]==0 かつ [this+0x20]!=0 の枝。引数 ([this+0x20], -1, param_3)。
0x4394d6      FUN_439400         [this+0x28]==0 → [this+0x24]==0 → [this+0x20]!=0 の枝。mask=1 固定。
0x439a17      FUN_439940         同上の枝。mask=1 固定。
0x431624      FUN_4315f0         ファイルタイム取得ヘルパ。42ea60(path, param_3) を直接呼ぶ。
0x4314df      FUN_431460         [0xB04460]==0 の枝で 42eba0(path, mask) → 42ea60 経由。
0x431839      0x431800 開始関数   引数 flags の bit0 が 0（test bl,1; jne skip）の枝で 42eba0(path, mask)。
```

### 5.3 解除（0 クリア）条件

- `0xB338E4` を 0 にするのは `FUN_0042be10(param_1=archive)` の `0x42be27` と `0x42be58`（`xor edi,edi` で `edi=0`）のみ。
- `FUN_0042be10` の唯一の直接 call は `0x42c943`（`FUN_0042c910` 内）。`0x42c910` は `0x42c91b` で `InterlockedDecrement(archive+0x1a8)` した後、`0x42c921: test BYTE PTR [esi+0x194],0x2` が成立し、ロック後に `0x42c93d: cmp DWORD PTR [edi],0`（refcount `+0x1a8` が 0）なら `0x42c943: call 0x42be10` を呼び、`+0x1ac=1` を立てて後段で仮想デストラクタを呼ぶ。
- つまり sticky クリアは「`+0x194` bit1 が立ったアーカイブの参照カウントが 0 になった解放時」であり、通常の検索ミスや別アーカイブへのヒットでは 0 に戻らない（ヒット時は上記 3 関数の登録箇所で差し替え）。`42be10` は同じループで `0xB338E8[i]` / `0xB3390C[i]` のうち `param_1` を指すスロットも 0 にする（`0x42be34–0x42be56`）。
- 対照: `FUN_0042e800`（`0x801a66` と `0x802254` の 2 箇所から呼ばれる非 sticky の存在確認経路）は `0xB338E4` の読み書き 0 件。`FUN_0042ec70`（ファイル列挙）と `FUN_0042edf0`（無効化）は mask を test するだけで sticky を触らない。

## 6. DLC で BSA が複数ある場合の名前解決経路

`FUN_0042f610`（`0x42f610`、起動時 `0x40e75e: call 0x42f610`）の内部。結論は **辞書/ハッシュではなく、Plugins.txt の行から作ったワイルドカードパターンによるディレクトリ列挙＋カンマ区切りリスト走査** `[確定(命令)]`。

### 6.1 手順と実命令

1. **アーカイブ名文字列バッファへ `sArchiveList` をコピー**  
   `0x42f723: push 1; 0x42f725: push 0x8000; mov ecx,0xb02020; call 0x401e20` で 0x8000 B のバッファを得て EBP に保存。  
   `0x42f734: 8b 0d 58 44 b0 00 mov ecx,DWORD PTR [0xb04458]`（`sArchiveList:Archive` の値）→ `0x42f740–0x42f74c` のバイトコピーループで EBP バッファ先頭へ文字列コピー。既定値は `0xA36248` の 6 本（Meshes, Textures - Compressed, Sounds, Voices1, Voices2, Misc）。  
2. **Plugins.txt を開く**  
   `0x42f74e–0x42f772`: `sprintf` 相当 `0x98208b` で `"%sPlugins.txt"`（`0xA36144`、`0xB3F178` のディレクトリ文字列）を作り、`0x982440`（fopen）で `"r"`（`0xA2F868`）オープン。失敗なら 42f933 のトークン処理へ。  
3. **行ごとに `.esp` を `*.bsa` に置換**  
   `0x9821f5`（fgets）で 1 行（0x104 B バッファ）読み、`0x42f7bd–0x42f7cf` で行頭 `#`/NUL/`\n` をスキップ。  
   `0x42f7d5: 8d 84 24 4c 02 00 00 lea eax,[esp+0x24c]`（行バッファ）; `0x42f7dc: 68 3c 61 a3 00 push 0xa3613c`（`".esp"`）; `0x42f7e2: e8 f9 48 55 00 call 0x9840e0`（`_strstr`）。見つからなければ行を飛ばす。  
   `0x42f7f2: 8b 0d 34 61 a3 00 mov ecx,[0xa36134]`（`"*.bs"`）; `0x42f7f8: 89 08 mov [eax],ecx`; `0x42f7fa: 66 8b 15 38 61 a3 00 mov dx,[0xa36138]`（`"a\0"`）; `0x42f801: 66 89 50 04 mov [eax+4],dx` — `.esp` の位置から `"*.bsa\0"` を上書き。`DLCShiveringIsles.esp` → `DLCShiveringIsles*.bsa` になる。  
4. **`Data\` 前置**  
   `0x42f805: a1 b8 ff a2 00 mov eax,DWORD PTR [0xa2ffb8]`（`"Data"`）; `0x42f80a: 66 8b 0d bc ff a2 00 mov cx,WORD PTR [0xa2ffbc]`（`"\\"`+NUL）でローカルバッファへ 6 B 書き、`0x42f839–0x42f86a` の文字列コピーで「行文字列」を続けて `Data\DLCShiveringIsles*.bsa` を構成。  
5. **ワイルドカードでディレクトリ列挙（リスト走査）**  
   `0x42f86c: e8 7b 4c 55 00 call 0x9844ec` = CRT `__findfirst64i32`。内部 `0x98453a: ff 15 2c 81 a2 00 call DWORD PTR [0xa2812c]` = `KERNEL32!FindFirstFileA`（IAT 実測）。  
   `0x42f871: mov ebx,eax`; `0x42f876: 83 fb ff cmp ebx,-1; 0x42f879: je 0x42f91e`（INVALID_HANDLE_VALUE なら該当 BSA 無しとして次へ）。  
   一致した各ファイルについて、`0x42f8be–0x42f8ce` で EBP のカンマ区切り文字列末尾に `", "`（`0xA36130`）を追加し、`0x42f8d1: 8d 44 24 44 lea eax,[esp+0x44]`（`_finddata64i32_t.name`）の文字列を `0x42f8e0–0x42f90c` で追記する。  
   続いて `0x42f90e: e8 09 4d 55 00 call 0x98461c` = CRT `__findnext64i32`（内部 `0x984673: call DWORD PTR [0xa28124]` = `FindNextFileA`）。`0x42f916: test eax,eax; je 0x42f880` で 0（成功）の間、一致ファイルを末尾へ追加し続ける。  
   `0x42f922–0x42f92d` は `0x98474b`（`_feof` 相当、`FILE*` の `+0xc & 0x10` 判定）で Plugins.txt の EOF を調べ、未 EOF なら `0x42f7a0` の次行処理へ戻る。  
6. **カンマ区切り文字列を `strtok` 相当で分割し、順にロード**  
   `0x42f933–0x42f93e`: `push 0xa319fc`（`","`）; `push ebp`; `call 0x98349c`（CRT トークナイザ、内部で `0x991d25 __mbstok_s_l` を呼ぶ）。  
   返ったトークン先頭の空白/タブ/改行を `0x42f947–0x42f958` でスキップし、`0x42f95a: push 0; 0x42f95c: push 0; 0x42f95e: push ecx; 0x42f95f: call 0x42f4c0` で BSArchive を生成（`0x42ee80`）して一覧末尾へ append（`0x42f5c2: call 0x67b1e0`）。戻りが非 0 なら `0x42f970–0x42f997` で bit0..8 の型登録。  
   `0x42f9a0–0x42f9b1`: `push 0xa319fc; push 0; call 0x98349c` で次のトークンを取り、`0x42f9b3` 以降で終了。

### 6.2 実データとの突合

- 実機（Steam）Data の `Plugins.txt`（`AppData/Local/Oblivion/Plugins.txt`、read-only）には `DLCShiveringIsles.esp` が含まれる。Steam Data の同一ディレクトリには `DLCShiveringIsles - Meshes.bsa` / `- Sounds.bsa` / `- Textures.bsa` / `- Voices.bsa` の 4 本が実在（`ls -l` 実測サイズ 122,339,871 / 91,690,787 / 312,806,750 / 452,952,223 B）。
- 上記パターンは `Data\DLCShiveringIsles*.bsa` なので **4 本すべてが FindFirstFileA/FindNextFileA で列挙され、1 本ずつ末尾へ追記される**。固定の `- Meshes.bsa` 名を辞書引きする処理は無い。
- 小型 DLC（例 `DLCBattlehornCastle.esp` → `DLCBattlehornCastle*.bsa`）は 1 本だけ一致する。`Knights.esp` → `Knights*.bsa` も同様。BSA を持たない `.esp` は FindFirstFileA が -1 を返し何も追加されない。
- **順序**: 追加順は `FindFirstFileA`/`FindNextFileA` の返却順（ファイルシステム依存）で、`0x42f610` 内に名前のソート処理は無い（ソートしているのは拡張子表 `0xB04368` のみ）。したがって 4 本の SI BSA の間の相対順は静的固定ではなく、OS/ファイルシステムのディレクトリ列挙順に従う `[確定(命令)]`（具体的な列挙順自体は実行環境依存で未確定）。カンマ区切りリスト先頭の `sArchiveList` 6 本（INI 記載順）の後ろに、Plugins.txt 行順×ワイルドカード列挙順で並ぶ。

### 6.3 既存文書との不一致

- `tmp/re/s60_io.md` §3.3 の手順 7 は「`.esp` を `*.bsa` に置換して BSA を探索（strstr 0x9840E0、接頭辞 Data\ 0xA2FFB8）」とだけ書いており、`0x9840E0` が **置換前の `.esp` 位置検索** に使われていること、実際の BSA ファイル探索は **`0x9844ec/0x98461c`（FindFirstFileA/FindNextFileA ラッパ）によるディレクトリ列挙** であることが読み取れない。本節の命令列を正とする（`0x42f7e2` は `.esp` 検索、探索は `0x42f86c`/`0x42f90e`）。

## 7. 未確定・限界

- **DLC 複数 BSA の列挙順**は `FindFirstFileA`/`FindNextFileA` の返却順であり、実行ファイル内に固定順を持たない。実機 NTFS での 4 本の順序そのものは今回保存していない（未確定）。アプリ側 `kDlcArchives` の固定順とは一致を保証しない。
- **`0x42f4c0` 第 2 引数による `+0x174` 上書き**は、静的 xref では唯一の呼出 `0x42f95f` が 0 を渡すため通常経路では発火しない。実行時に関数ポインタ経由で非 0 が渡る可能性は動的トレース未実施（静的には絶対 dword 参照 0 件）。
- 拡張子表の各ビットのラベル（Meshes/Textures/Menus/Sounds/Voices/Shaders/Trees/Fonts/Misc）は拡張子実体と BSA 実データの `file_flags` からの整理的呼称であり、コード内に文字列ラベルは無い。ビットと拡張子の対応自体は命令・表データで確定。
- BSArchive の個別ファイル読込（`42ce40`→`42d000`→`42d540/42d6d0`）や圧縮展開の内部は既存解析範囲として再導出していない。

## 8. 停止条件の該当

```text
条件                                          判定    根拠
--------------------------------------------  ------  --------------------------------------------------
ビットの意味が複数解釈で割れる               非該当  0xB04368 の拡張子→マスク表＋0x42ba90 の二分探索、
                                                       実 BSA 17 本の file_flags 下位 WORD が一致
名前解決が 3 段以上先で追えなくなる           非該当  Plugins.txt 行→*.bsa 置換→__findfirst64i32/
                                                       __findnext64i32→カンマ追記→0x98349c 分割→
                                                       0x42f4c0→0x42ee80 まで実命令で到達
実データで BSA 名の裏取りが必要だが該当 BSA 不在  非該当  Steam Data に DLC 含む 17 BSA が実在（read-only）
                                                       し、SI 4 本・他 DLC のヘッダとファイル名を実測
```

## 9. 参照コマンド（read-only）

```text
md5sum /mnt/d/re/Oblivion.exe
  cdd2f0c5eff198d4f26b7b5b54ce4930

# 拡張子表 0xB04368（24×8B）の抽出（PE .data file offset 0x700c00 + (0xB04368-0x400000-0x702000)）
python3 - <<'EOF'
import struct
data=open('/mnt/d/re/Oblivion.exe','rb').read()
off=0x700c00+(0xB04368-0x702000)
for i in range(24):
    e=data[off+i*8:off+(i+1)*8]
    print(i, e[:4].split(b'\0')[0].decode('ascii','replace'), hex(struct.unpack_from('<I',e,4)[0]))
EOF

# Steam Data 17 BSA のヘッダ offset 32 (file_flags) 実測
python3 - <<'EOF'
import os,struct
d='/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data'
for fn in sorted(os.listdir(d)):
    if fn.lower().endswith('.bsa'):
        with open(os.path.join(d,fn),'rb') as f: h=f.read(36)
        magic,ver,off,af,fc,fcnt,fnl,filenl,ff=struct.unpack('<4sIIIIIIII',h)
        print(fn, hex(ff), hex(ff&0xffff))
EOF

# capstone 再逆アセンブル（/tmp/opencode/v1005_dis.txt を生成した probe）
python3 - <<'EOF'
from capstone import *
data=open('/mnt/d/re/Oblivion.exe','rb').read()
md=Cs(CS_ARCH_X86,CS_MODE_32)
def off(va): return 0x400+(va-0x401000)  # .text file offset 0x400, VA 0x401000
for a,b in [(0x42ef84,0x42efa8),(0x42f5c7,0x42f5db),(0x42f7d5,0x42f920),(0x42f95a,0x42f999),
            (0x42de89,0x42df39),(0x42e96b,0x42ea54),(0x42eaeb,0x42eb96),(0x42be27,0x42be60)]:
    print('=== %x'%a)
    for ins in md.disasm(data[off(a):off(a)+(b-a)],a):
        print('%08x  %-20s %s %s'%(ins.address,ins.bytes.hex(),ins.mnemonic,ins.op_str))
EOF
```
