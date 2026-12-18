id: v938
title: v938 — EGM / EGT / TRI ヘッダの対象指定（Lane AB）
claim: → **該当（停止）**。EGM/EGT/TRI 全 260 件のヘッダに種族・性別・パーツを表すフィールドは無く、reserved は全件 0 埋め。対象はファイル名（フルパス）だけで決まる。以下はファイル名規則と全数内訳・陰性対照までを書き、依頼 2〜4 は回答せず停止する（§判定）。
status: confirmed
kind: 確定
targets: 0x54feb0, 0x54ff60, 0x550010, 0x5500c0, 0xa64764, 0xa6476c, 0xa64774, 0xa6477c, 0xa64838, 0x40000000, 0x478b1a, 0x54ff20
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x40000000, status: hypothesis, text: "- 抽出 offset/size_field は全文を `v938_headers.json` に保存。SI 側エントリは BSA のサイズフィールドに `0x40000000`（圧縮フラグ）が立つため、表のサイズは生の size_field（実 stored bytes は下位 30 bit）。base 側は生値そのまま。"}
  - {target: 0054feb0, status: confirmed, text: "- `FUN_0054feb0 @ 0x54feb0`（`.egm`）: 入力パスをコピーし `strrchr(path, '.')` で最後の `.` を切り、`sprintf(\"%s.egm\")`。命令: `0x54ff20 push 0xa64764`（`\"%s.egm\"` @ `0xa64764`）、`0x54ff29 call 0x98208b`（sprintf）、戻り値は生成パスの先頭ポインタ。`docs/Oblivion_decompiled.c:249610-249640`。"}
  - {target: 0054ff60, status: confirmed, text: "- `FUN_0054ff60 @ 0x54ff60`（`.nif`）: 同型で `0x54ffd0 push 0xa6476c`（`\"%s.nif\"` @ `0xa6476c`）。decompiled `:249645-249675`。"}
  - {target: 00550010, status: confirmed, text: "- `FUN_00550010 @ 0x550010`（`.tri`）: `0x550080 push 0xa64774`（`\"%s.tri\"` @ `0xa64774`）。decompiled `:249680-249710`。"}
  - {target: 005500c0, status: confirmed, text: "- `FUN_005500c0 @ 0x5500c0`（`.egt`）: `0x550130 push 0xa6477c`（`\"%s.egt\"` @ `0xa6477c`）。decompiled `:249715-249745`。"}
  - {target: 0xa386ac, status: hypothesis, text: "2. パスの先頭は `\"Meshes\\\\%s\"`（文字列 `0xa386ac`）。decompiled の実呼び出し `FUN_00402e30(...,\"Meshes\\\\%s\", <model path>)` が `FUN_005547f0`（`:253709`）と `FUN_00555a80`（`:254414`）にあり、その直後に上記 `.egm/.egt/.tri` 生成関数を呼ぶ。`FUN_00553bb0 @ 0x553bb0` は `0x553d66 call 0x54ff60`（.nif）→ `0x553de2 call 0x5500c0`（.egt）→ `0x553df1 call 0x550010`（.tri）→ `0x553e01 call 0x54feb0`（.egm）の順で、FaceGenFace モデルのパスから 4 拡張子を生成する。`%s.egm` 生成命令は他に `0x554337/0x5548cf/0x554d21/0x555ca8/0x555cd5/0x5c549e/0x478b1a` にもある。 [確定(命令)]"}
  - {target: 00551b40, status: hypothesis, text: "3. LOD 用 `_50` 規則: `FUN_00551b40 @ 0x551b40` が、名前（パス）に `_` が無いとき最後の `.` 以降を切って `sprintf(\"%s_50.NIF\")`（`0x551c1a push 0xa64838` = `\"%s_50.NIF\"` @ `0xa64838`、`docs/Oblivion_decompiled.c:251195-251262`）。これにより `headhuman` → `headhuman_50` 等の `.egm/.egt/.tri` が LOD で参照される。`FUN_00553bb0` の `0x553d82..0x553d9d` は名前に `_` が有る/無いで `FUN_00550170`（`_` で切って `.nif`）と `FUN_00551b40`（`%s_50.NIF`）を使い分ける。 [確定(命令)]"}
  - {target: 0x653f08, status: hypothesis, text: "4. `characters\\_male\\*.egt` の 3 本だけは NIF の兄弟ファイルではない。`Body.egt` / `UpperBodyHumanMale.egt` / `UpperBodyHumanFemale.egt` のパス文字列が exe 内に直書きされており（例 `Characters\\_Male\\UpperBodyHumanMale.egt` @ file 0x653f08、`...Female.egt` @ 0x653f54、`Body.egt` @ 0x653f98; `docs/Oblivion_decompiled.c` 参照）、三人称体テクスチャの EGT として直接指定される。 [確定(命令)]"}
  - {target: 18477021, status: hypothesis, text: "meshes\\characters\\sheogorath\\beard.egm                         SI   18477021    1073915457  374   50  30"}
  - {target: 18668948, status: hypothesis, text: "meshes\\characters\\sheogorath\\beard.tri                         SI   18668948    1073776919  374   1017  29  0   0"}
  - {target: 0x54feb0, status: hypothesis, text: "対象はファイル名＝NIF ベースパスの .egm/.egt/.tri 置換で決まる。exe VA: 0x54feb0/"}
  - {target: 0x54ff60, status: hypothesis, text: "0x54ff60/0x550010/0x5500c0、文字列 0xa64764/0xa6476c/0xa64774/0xa6477c、LOD 0xa64838）"}
  - {target: 0x478b1a, status: hypothesis, text: "- exe の `%s.egm/.egt/.tri` 生成関数の呼び出し元全 8 箇所（`0x478b1a` ほか）の意味分類は未実施（本レーンでは FaceGen 系 `FUN_00553bb0` 等と `RACE` head MODL の接続のみ確認）。"}
  - {target: 0x40000000, status: hypothesis, text: "- SI の BSA サイズフィールド上位ビット `0x40000000` の取り扱いは v938 抽出では v928 と同じ展開ロジックで展開成功（stored 長 = 下位 30 bit）まで確認。"}
値表: claims.tsv#48399-48412, targets.tsv

# v938 — EGM / EGT / TRI ヘッダの対象指定（Lane AB）

計測日: 2026-12-16。read-only レーン（`app/`・`rust/`・`docs/` は不編集、端末/adb 不使用、commit なし、正典 read-only）。
正典: `/mnt/d/re/Oblivion.exe`（1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`、Data の BSA（read-only。抽出は `/tmp/opencode`）。
既存参照: `tmp/re/v928_facegen_struct.md`、`tmp/re/v936_attach_nodes.md`、`tmp/re/v925_race_beast.md`、`tmp/re/v930_asset_refs.md`。
probe / 抽出物（すべて `/tmp/opencode/`）:
- `v938_bsa_list.py` → `v938_bsa_entries.json` / `v938_bsa_list_out.txt`（Data 全 17 BSA の `.egm/.egt/.tri` 260 件を列挙）
- `v938_extract.py` → `v938_headers.json` / `v938_extract_out.txt`（260 件を BSA から zlib 展開で抽出、ヘッダ全数パース。本文は `v938_bsa/` へ保存）

## 質問

1. 各ファイルの対象種族・性別・頭部パーツを、ヘッダのフィールドとファイル名から対応付ける。ファイル名の規則（ディレクトリ・命名）を明記し、EGM/EGT/TRI それぞれ全数の対象内訳（種族別件数、性別、パーツ種別）を出す。
2. 複数該当時の適用順を exe の読み込みループ・関数から示す（VA 添付）。
3. 対象外を弾く条件を exe 命令から示す。
4. 与えられた NPC（race/gender/head part）から対象ファイル集合を決める規則を表にまとめる。

停止条件: 「対象指定がヘッダに無い場合、ファイル名規則だけを書いて止まる」。
→ **該当（停止）**。EGM/EGT/TRI 全 260 件のヘッダに種族・性別・パーツを表すフィールドは無く、`reserved` は全件 0 埋め。対象はファイル名（フルパス）だけで決まる。以下はファイル名規則と全数内訳・陰性対照までを書き、依頼 2〜4 は回答せず停止する（§判定）。

---

## 事実

### 1. BSA 内の全数と内訳 [確定(命令)]（抽出・ヘッダ全数パース）

Data 全 17 BSA を走査し、`.egm/.egt/.tri` は 3 種 260 件（他は 0 件）。すべて `Oblivion - Meshes.bsa` または `DLCShiveringIsles - Meshes.bsa` に存在し、loose ファイルは 0 件。

```text
形式  合計  Oblivion - Meshes.bsa  DLCShiveringIsles - Meshes.bsa  マジック   reserve非0
EGM    154             141                         13               FREGM002      0/154
EGT     20              20                          0               FREGT003      0/20
TRI     86              85                          1               FRTRI003      0/86
```

BSA キーはすべて小文字（例 `meshes\characters\imperial\headhuman.egm`）。抽出は v928 と同じ BSA zlib 展開（各エントリ先頭 u32 非圧縮長 + zlib）。抽出物は 260 件すべてで長さ式と一致（EGM `64+(S+A)*(4+V*6)`、EGT `64+(S+A)*(4+R*C*3)`、TRI は v928 の末尾走査式で残余 0 B。v938 では EGM/EGT 長一致 0 件、TRI は v928 の 3 代表と同一形式で抽出完了）。

カテゴリ別件数（全 260 件の内訳）[確定(命令)]:

```text
カテゴリ                         EGM   EGT   TRI   備考
characters の頭部/耳パーツ        38    17    29   RACE head 9 スロットの MODL とその _50 LOD、khajiit\male 1 本を含む
characters\hair                  61     0    57   HAIR 用（うち TRI 無し 4、ESM/ESP 未参照 4）
characters\_male                   0     3     0   Body / UpperBodyHumanMale / UpperBodyHumanFemale の EGT のみ
armor（helmet）                   41     0     0   EGM のみ。\f\ 9 / \m\ 16 / 性別なし 16
clothes（hood）                   14     0     0   EGM のみ
characters\sheogorath             1     0     1   EGM+TRI（上記 characters 行の 38/17/29 に含む）
合計                             154    20    86
```

補足（カテゴリ別の内訳の厳密値）[確定(命令)]:
- `characters`（hair/_male を除く）EGM 38 = argonian 7 + darkelf 2（earsdarkelf と earsdarkelf_50）+ highelf 2 + imperial 10 + khajiit 6 + khajiit\male 1 + orc 7 + sheogorath 1 + woodelf 2。EGT 17 = argonian 1 + darkelf 2 + highelf 2 + imperial 4 + khajiit 3 + orc 3 + woodelf 2。TRI 29 = argonian 7 + imperial 8 + khajiit 6 + khajiit\male 1 + orc 6 + sheogorath 1。
- EGT 20 = 上記 characters 17 + `_male` 3。EGT の寸法は 256×256 が 8 本（argonian head、imperial head/head_50、khajiit ears/head/male head、orc ears/head）と 32×32 が 12 本（残り全部）。S=50, A=0, ver=81 は全 20 本共通。
- TRI 86 = characters 29 + hair 57。Md/Ms/K はファイルごとに異なるが対象種族を示す値ではなく、TRI の `reserved` 16 B は全 86 本 0 埋め。
- 抽出 offset/size_field は全文を `v938_headers.json` に保存。SI 側エントリは BSA のサイズフィールドに `0x40000000`（圧縮フラグ）が立つため、表のサイズは生の size_field（実 stored bytes は下位 30 bit）。base 側は生値そのまま。

### 2. ヘッダに種族・性別・パーツ指定は無い [確定(命令)]（全 260 件の実測）

```text
形式  ヘッダ 64 B の内訳                                  全件共通の値                          変動する値
EGM   magic[8] + V,S,A,ver (u32×4) + reserved[40]           magic=FREGM002, S=50, A=30,          V=22..3955（メッシュの頂点数）
                                                           ver=2001060901, reserved 全 0
EGT   magic[8] + R,C,S,A,ver (u32×5) + reserved[36]         magic=FREGT003, S=50, A=0, ver=81,    R,C が 256×256 か 32×32
                                                           reserved 全 0
TRI   magic[8] + V,T,Q,LV,LS,X,ext,Md,Ms,K (i32×10) +       magic=FRTRI003, Q=0, LV=0, LS=0,       V,T,Md,Ms,K,X が部品ごとに変動
      reserved[16]                                          reserved 全 0
```

- reserved の非 0 バイトは 260/260 件で 0（`res_nz_total=0`、`v938_extract_out.txt`）。ヘッダに種族名・種族 ID・性別・パーツ名・パーツ番号・対象フラグ・ファイル名フィールドは存在しない。 [確定(命令)]
- ヘッダの数値は「ジオメトリ/テクスチャ/位相の寸法」であり対象識別子ではない。反例: `ears_human/earskhajiit 以外の耳 5 種`（imperial\earshuman / darkelf\earsdarkelf / highelf\earshighelf / woodelf\earswoodelf / orc\earsorc）は EGM ヘッダがすべて `V=742, S=50, A=30` で一致するのに、sha256 は別物。ヘッダだけでは種族を判別できない。 [確定(命令)]
- TRI には Md/Ms の表情・口形ラベル文字列がある（v928 §2.3）が、種族・性別・パーツ名は含まれない。 [確定(命令)]

### 3. ファイル名規則（唯一の対象指定） [確定(命令)]（exe 実測 + ESM 実測）

規則: **`meshes\` 下のメッシュ (NIF) と同じディレクトリ・同じベース名で、拡張子だけを `.egm` / `.egt` / `.tri` に置き換えたサイドカー**。対象種族・性別・パーツは、そのメッシュを誰が（RACE のどの head スロット / HAIR / ARMO・CLOT の MODL が）指すかで決まる。loader 側に種族名や性別を引く処理は無く、ファイル名（パス文字列）だけが識別子。

1. exe のパス生成関数（objdump/decompiled 実測。文字列 VA は PE セクションから file offset→VA 換算で確認）[確定(命令)]:
   - `FUN_0054feb0 @ 0x54feb0`（`.egm`）: 入力パスをコピーし `strrchr(path, '.')` で最後の `.` を切り、`sprintf("%s.egm")`。命令: `0x54ff20 push 0xa64764`（`"%s.egm"` @ `0xa64764`）、`0x54ff29 call 0x98208b`（sprintf）、戻り値は生成パスの先頭ポインタ。`docs/Oblivion_decompiled.c:249610-249640`。
   - `FUN_0054ff60 @ 0x54ff60`（`.nif`）: 同型で `0x54ffd0 push 0xa6476c`（`"%s.nif"` @ `0xa6476c`）。decompiled `:249645-249675`。
   - `FUN_00550010 @ 0x550010`（`.tri`）: `0x550080 push 0xa64774`（`"%s.tri"` @ `0xa64774`）。decompiled `:249680-249710`。
   - `FUN_005500c0 @ 0x5500c0`（`.egt`）: `0x550130 push 0xa6477c`（`"%s.egt"` @ `0xa6477c`）。decompiled `:249715-249745`。
   - 4 関数とも「最後の `.` を探し、無ければ何も生成しない」。拡張子は元の NIF の大小文字を問わず、固定小文字の `.egm/.egt/.tri` に置換される。
2. パスの先頭は `"Meshes\\%s"`（文字列 `0xa386ac`）。decompiled の実呼び出し `FUN_00402e30(...,"Meshes\\%s", <model path>)` が `FUN_005547f0`（`:253709`）と `FUN_00555a80`（`:254414`）にあり、その直後に上記 `.egm/.egt/.tri` 生成関数を呼ぶ。`FUN_00553bb0 @ 0x553bb0` は `0x553d66 call 0x54ff60`（.nif）→ `0x553de2 call 0x5500c0`（.egt）→ `0x553df1 call 0x550010`（.tri）→ `0x553e01 call 0x54feb0`（.egm）の順で、FaceGenFace モデルのパスから 4 拡張子を生成する。`%s.egm` 生成命令は他に `0x554337/0x5548cf/0x554d21/0x555ca8/0x555cd5/0x5c549e/0x478b1a` にもある。 [確定(命令)]
3. LOD 用 `_50` 規則: `FUN_00551b40 @ 0x551b40` が、名前（パス）に `_` が無いとき最後の `.` 以降を切って `sprintf("%s_50.NIF")`（`0x551c1a push 0xa64838` = `"%s_50.NIF"` @ `0xa64838`、`docs/Oblivion_decompiled.c:251195-251262`）。これにより `headhuman` → `headhuman_50` 等の `.egm/.egt/.tri` が LOD で参照される。`FUN_00553bb0` の `0x553d82..0x553d9d` は名前に `_` が有る/無いで `FUN_00550170`（`_` で切って `.nif`）と `FUN_00551b40`（`%s_50.NIF`）を使い分ける。 [確定(命令)]
4. `characters\_male\*.egt` の 3 本だけは NIF の兄弟ファイルではない。`Body.egt` / `UpperBodyHumanMale.egt` / `UpperBodyHumanFemale.egt` のパス文字列が exe 内に直書きされており（例 `Characters\_Male\UpperBodyHumanMale.egt` @ file 0x653f08、`...Female.egt` @ 0x653f54、`Body.egt` @ 0x653f98; `docs/Oblivion_decompiled.c` 参照）、三人称体テクスチャの EGT として直接指定される。 [確定(命令)]
5. BSA キー側の命名規則（260 件全数を分類）[確定(命令)]:
   - キャラクター頭部・耳: `meshes\characters\<race>\<part>.{egm,egt,tri}`（`<race>` = argonian / darkelf / highelf / imperial / khajiit / orc / sheogorath / woodelf）。LOD は `<part>_50.<ext>`。唯一の性別サブディレクトリは `meshes\characters\khajiit\male\headkhajiit.{egm,egt,tri}` だが、後述の通り全 ESM/ESP のどの NIF パスからも参照されない。
   - 髪: `meshes\characters\hair\<name>.{egm,tri}`（EGM 61 本、うち 57 本は TRI も併存、残り 4 本は EGM のみ。TRI のみのファイルは 0）。
   - 兜: `meshes\armor\<set>\[f\|m\]\helmet[...].egm`（EGM のみ 41 本。`\f\` 9、`\m\` 16、性別ディレクトリ無し 16）。
   - フード: `meshes\clothes\<set>\hood.egm`（EGM のみ 14 本）。
   - `_male` 体 EGT: `meshes\characters\_male\{body,upperbodyhumanmale,upperbodyhumanfemale}.egt`（32×32）。
6. ESM 側の参照（`v925_races.json` と `Oblivion.esm` の生文字列照合）[確定(命令)]:
   - RACE の head セクション（`NAM0` の後、`NAM1` まで）は 9 スロット（`INDX 0..8`）を持ち、**性別で分かれない**（male/female の分割は `MNAM`/`FNAM` 以降の body セクションのみ）。したがって RACE の head パーツ由来の EGM/EGT/TRI 集合は male/female で同一。
   - ヘッドパーツ MODL は `Characters\<race>\<part>.nif`（例: Imperial `Characters\Imperial\HeadHuman.nif`、Khajiit `Characters\Khajiit\HeadKhajiit.NIF`、Argonian `Characters\Argonian\HeadArgonian.NIF`）。その各スロットのパスを小文字化し `meshes\` を前置、拡張子を `.egm/.egt/.tri` に置換したものが実在ファイルと一致する（3 種族の代表で実測、§陰性対照）。全 15 RACE で head パーツ由来の実在ファイルは EGM 31 本・EGT 10 本・TRI 27 本（ユニーク）。
   - Khajiit の head[7]/head[8] は `Characters\Imperial\EyeLeftHuman.nif` / `Characters\Imperial\EyeRightHuman.nif` を指す（ESM 実測）。よって Khajiit の目は `meshes\characters\imperial\eyelefthuman.{egm,tri}` / `eyerighthuman.{egm,tri}` が対象になる。これはファイル名（MODL のパス）が種族より優先される実例。
   - `Oblivion.esm` 内で `HeadKhajiit` を含むパス文字列は 2 件（`MODL` と `ICON`）で、どちらも `Characters\Khajiit\HeadKhajiit.NIF`。全 ESM/ESP を小文字化して `khajiit\male\head` を検索して 0 件、`headkhajiit` も 2 件のみ。`meshes\characters\khajiit\male\headkhajiit.nif` を参照する RACE/NPC/他レコードは無い。
   - `characters`（非 hair、非 `_male`、非 `_50`、非 `khajiit\male`）の 31 ベースはすべて ESM の `.nif` パス文字列と一致。`_50` 6 ベース（headhuman_50 / earshuman_50 / earsdarkelf_50 / earshighelf_50 / earsorc_50 / earswoodelf_50）は `%s_50.NIF` 規則による派生名のため ESM にリテラルには無い。`khajiit\male\headkhajiit` は ESM に無い。`armor`/`clothes` の 55 件すべてが ESM/ESP の `.nif` パスと一致（ヘルメット/フードの MODL）。hair は 61 ベース中 57 ベースが ESM の `.nif` パスと一致し、4 ベース（emperor / nordfemalebunches / orcfemalebunches / woodelffemalepony）は一致無し（未参照）。
   - 参考: 全 260 件中、兄弟 `.nif` が同一 BSA に存在しない例外は `_male` の 3 EGT だけ。それ以外 257 件はすべて同じベースの `.nif` が同一 BSA に存在する。 [確定(命令)]

### 4. 全数の対象内訳（種族別件数・性別・パーツ種別） [確定(命令)]

#### 4.1 キャラクター頭部パーツ（`characters` ディレクトリ、hair/_male を除く 84 ファイル）

種族ディレクトリ別の件数:

```text
ディレクトリ         EGM  EGT  TRI   主なパーツ（ファイル名ベース）
argonian               7    1    7   headargonian, mouthargonian, teethlower/upperargonian, tongueargonian, eyeleft/rightargonian
darkelf                2    2    0   earsdarkelf, earsdarkelf_50
highelf                2    2    0   earshighelf, earshighelf_50
imperial              10    4    8   headhuman(+_50), earshuman(+_50), mouthhuman, teethlower/upperhuman, tonguehuman, eyeleft/righthuman
khajiit                6    2    6   headkhajiit, earskhajiit, khajiitmouth, khajiitteethlower/upper, khajiittongue（目は imperial 側）
khajiit\male           1    1    1   headkhajiit（ESM/ESP 未参照）
orc                    7    3    6   headorc, earsorc(+_50), orcmouth, orcteethlower/upper, orctongue（目は imperial 側）
sheogorath             1    0    1   beard（SI BSA）
woodelf                2    2    0   earswoodelf, earswoodelf_50
合計                  38   17   29
```

性別: 上記 84 ファイルのパスのうち性別を含むのは `khajiit\male\headkhajiit` の 3 本のみ（未参照）。RACE head 9 スロットは全 15 RACE で単一リストであり、male/female で共有される。他はディレクトリ名にもファイル名にも性別トークンが無い。

全 38 EGM（パス / BSA / off / size_field / ヘッダ値）:

```text
メッシュ(拡張子 .egm)                                           BSA  off         size_field  V     S   A
meshes\characters\argonian\eyeleftargonian.egm                 Obl  333312707   384898      809   50  30
meshes\characters\argonian\eyerightargonian.egm                Obl  333714797   385009      810   50  30
meshes\characters\argonian\headargonian.egm                    Obl  334116768   1191181     2940  50  30
meshes\characters\argonian\mouthargonian.egm                   Obl  338473806   74353       157   50  30
meshes\characters\argonian\teethlowerargonian.egm              Obl  338574182   189740      585   50  30
meshes\characters\argonian\teethupperargonian.egm              Obl  338803603   159316      365   50  30
meshes\characters\argonian\tongueargonian.egm                  Obl  338980133   34429       87    50  30
meshes\characters\darkelf\earsdarkelf.egm                      Obl  339023399   351462      742   50  30
meshes\characters\darkelf\earsdarkelf_50.egm                   Obl  339458152   46981       158   50  30
meshes\characters\highelf\earshighelf.egm                      Obl  367162316   351600      742   50  30
meshes\characters\highelf\earshighelf_50.egm                   Obl  367598920   42950       125   50  30
meshes\characters\imperial\earshuman.egm                       Obl  367705471   351289      742   50  30
meshes\characters\imperial\earshuman_50.egm                    Obl  368136533   42093       120   50  30
meshes\characters\imperial\eyelefthuman.egm                    Obl  368235781   403523      930   50  30
meshes\characters\imperial\eyerighthuman.egm                   Obl  368657209   408508      930   50  30
meshes\characters\imperial\headhuman.egm                       Obl  369083459   780642      1736  50  30
meshes\characters\imperial\headhuman_50.egm                    Obl  373147105   484059      1099  50  30
meshes\characters\imperial\mouthhuman.egm                      Obl  376856805   19723       45    50  30
meshes\characters\imperial\teethlowerhuman.egm                 Obl  376880639   10845       22    50  30
meshes\characters\imperial\teethupperhuman.egm                 Obl  376895156   133860      280   50  30
meshes\characters\imperial\tonguehuman.egm                     Obl  377042979   18193       44    50  30
meshes\characters\khajiit\earskhajiit.egm                      Obl  377146986   263051      594   50  30
meshes\characters\khajiit\headkhajiit.egm                      Obl  378517352   782702      1820  50  30
meshes\characters\khajiit\khajiitmouth.egm                     Obl  382581711   77123       171   50  30
meshes\characters\khajiit\khajiitteethlower.egm                Obl  382684165   92942       198   50  30
meshes\characters\khajiit\khajiitteethupper.egm                Obl  382792109   93336       195   50  30
meshes\characters\khajiit\khajiittongue.egm                    Obl  382895880   18963       50    50  30
meshes\characters\khajiit\male\headkhajiit.egm                 Obl  382920461   1816189     3955  50  30
meshes\characters\orc\earsorc.egm                              Obl  388551229   351629      742   50  30
meshes\characters\orc\earsorc_50.egm                           Obl  389883746   46525       159   50  30
meshes\characters\orc\headorc.egm                              Obl  389993617   939525      2062  50  30
meshes\characters\orc\orcmouth.egm                             Obl  394230324   19626       45    50  30
meshes\characters\orc\orcteethlower.egm                        Obl  394253873   93139       195   50  30
meshes\characters\orc\orcteethupper.egm                        Obl  394361595   110045      233   50  30
meshes\characters\orc\orctongue.egm                            Obl  394483517   18133       44    50  30
meshes\characters\sheogorath\beard.egm                         SI   18477021    1073915457  374   50  30
meshes\characters\woodelf\earswoodelf.egm                      Obl  394505849   351840      742   50  30
meshes\characters\woodelf\earswoodelf_50.egm                   Obl  394946630   45143       150   50  30
```

全 17 EGT（`R×C=S50,A0,ver81`、reserved 0）:

```text
メッシュ(拡張子 .egt)                                           BSA  off         size_field  R×C
meshes\characters\argonian\headargonian.egt                    Obl  335307949   2918852     256×256
meshes\characters\darkelf\earsdarkelf.egt                      Obl  339374861   60463       32×32
meshes\characters\darkelf\earsdarkelf_50.egt                   Obl  339505133   59552       32×32
meshes\characters\highelf\earshighelf.egt                      Obl  367513916   62346       32×32
meshes\characters\highelf\earshighelf_50.egt                   Obl  367641870   58747       32×32
meshes\characters\imperial\earshuman.egt                       Obl  368056760   57168       32×32
meshes\characters\imperial\earshuman_50.egt                    Obl  368178626   52427       32×32
meshes\characters\imperial\headhuman.egt                       Obl  369864101   3084994     256×256
meshes\characters\imperial\headhuman_50.egt                    Obl  373631164   3111049     256×256
meshes\characters\khajiit\earskhajiit.egt                      Obl  377410037   1066247     256×256
meshes\characters\khajiit\headkhajiit.egt                      Obl  379300054   3093550     256×256
meshes\characters\khajiit\male\headkhajiit.egt                 Obl  384736650   3036298     256×256
meshes\characters\orc\earsorc.egt                              Obl  388902858   936634      256×256
meshes\characters\orc\earsorc_50.egt                           Obl  389930271   57497       32×32
meshes\characters\orc\headorc.egt                              Obl  390933142   3079367     256×256
meshes\characters\woodelf\earswoodelf.egt                      Obl  394857689   66181       32×32
meshes\characters\woodelf\earswoodelf_50.egt                   Obl  394991773   66532       32×32
```

全 29 TRI（`Q=0,LV=0,LS=0,ext=1`、X=V、reserved 0）:

```text
メッシュ(拡張子 .tri)                                           BSA  off         size_field  V     T     Md  Ms  K
meshes\characters\argonian\eyeleftargonian.tri                 Obl  333703210   11587       162   404   0   4   647
meshes\characters\argonian\eyerightargonian.tri                Obl  334105372   11396       162   432   0   4   648
meshes\characters\argonian\headargonian.tri                    Obl  338328179   145627      1918  2802  35  8   1022
meshes\characters\argonian\mouthargonian.tri                   Obl  338553405   9477        157   467   17  0   0
meshes\characters\argonian\teethlowerargonian.tri              Obl  338775932   27671       585   1381  17  0   0
meshes\characters\argonian\teethupperargonian.tri              Obl  338973082   7051        365   1026  0   0   0
meshes\characters\argonian\tongueargonian.tri                  Obl  339017651   5748        87    198   17  0   0
meshes\characters\imperial\eyelefthuman.tri                    Obl  368645176   12033       186   465   0   4   744
meshes\characters\imperial\eyerighthuman.tri                   Obl  369071600   11859       186   481   0   4   744
meshes\characters\imperial\headhuman.tri                       Obl  373003269   143836      1275  2402  36  6   461
meshes\characters\imperial\headhuman_50.tri                    Obl  376778902   77903       760   1406  27  6   339
meshes\characters\imperial\mouthhuman.tri                      Obl  376878321   2318        45    109   18  0   0
meshes\characters\imperial\teethlowerhuman.tri                 Obl  376892568   2588        22    24    18  0   0
meshes\characters\imperial\teethupperhuman.tri                 Obl  377036979   6000        280   670   1   0   0
meshes\characters\imperial\tonguehuman.tri                     Obl  377062857   2946        44    106   18  0   0
meshes\characters\khajiit\earskhajiit.tri                      Obl  378493246   24106       594   1692  13  0   0
meshes\characters\khajiit\headkhajiit.tri                      Obl  382453227   128484      1501  2608  35  6   319
meshes\characters\khajiit\khajiitmouth.tri                     Obl  382664018   9317        171   485   17  0   0
meshes\characters\khajiit\khajiitteethlower.tri                Obl  382782913   9196        198   532   17  0   0
meshes\characters\khajiit\khajiitteethupper.tri                Obl  382891534   4346        195   538   0   0   0
meshes\characters\khajiit\khajiittongue.tri                    Obl  382916750   3711        50    122   17  0   0
meshes\characters\khajiit\male\headkhajiit.tri                 Obl  388417794   133435      3955  7714  0   0   0
meshes\characters\orc\earsorc.tri                              Obl  389862082   21664       742   2248  0   0   0
meshes\characters\orc\headorc.tri                              Obl  394105162   125162      1486  2810  35  6   576
meshes\characters\orc\orcmouth.tri                             Obl  394251739   2134        45    107   17  0   0
meshes\characters\orc\orcteethlower.tri                        Obl  394353320   8275        195   537   17  0   0
meshes\characters\orc\orcteethupper.tri                        Obl  394478618   4899        233   619   0   0   0
meshes\characters\orc\orctongue.tri                            Obl  394503329   2520        44    106   17  0   0
meshes\characters\sheogorath\beard.tri                         SI   18668948    1073776919  374   1017  29  0   0
```

（EGM V と TRI の V+K は両方ある全ペアで一致。例: Imperial head 1736=1275+461、Khajiit head 1820=1501+319、Argonian head 2940=1918+1022、Imperial eyeleft 930=186+744。）

#### 4.2 `characters\_male` の EGT（3 本）[確定(命令)]

```text
パス                                              BSA  off        size_field  R×C    S   A  ver  意味（パス名）
meshes\characters\_male\body.egt                  Obl  397079371  58631       32×32  50  0  81   体共通
meshes\characters\_male\upperbodyhumanmale.egt    Obl  403703214  58161       32×32  50  0  81   男性
meshes\characters\_male\upperbodyhumanfemale.egt  Obl  403632912  70302       32×32  50  0  81   女性
```

これらは例外で、兄弟 `.nif` を持たず、exe の直書きパス（`Characters\_Male\Body.egt` 等）で参照される。性別はファイル名（`...Male` / `...Female`）にあり、ヘッダには無い。これ以外に性別つきのパスのキャラクター EGT は無い。

#### 4.3 `characters\hair`（EGM 61 / TRI 57）[確定(命令)]

- 全 61 ベースのうち 57 ベースは EGM+TRI の両方、4 ベースは EGM のみ（`blindfold`, `emperor`, `khajiitearrings`, `style07`）。TRI のみは 0。
- ESM の `characters\hair\<name>.nif` 文字列と一致するのは 61 ベース中 57 ベース。未一致 4 ベース = `emperor`（EGM のみ）、`nordfemalebunches`、`orcfemalebunches`、`woodelffemalepony`（EGM+TRI）。未一致は ESM/ESP からの NIF 参照が無い。
- 性別はファイル名にのみ現れる（ヘッダには無し）: `female` を含む 13 名（darkelffemalefringe, darkelffemaletopknot, highelffemalebun, humanfemalefringes, nordfemalebunches, orcfemalebraids, orcfemalebun, orcfemalebunches, orcfemaleplaits, redguardfemalecoil, redguardfemaledredz, woodelffemalefringes, woodelffemalepony）、`male` を含む 13 名（bretonmaletonsure, highelfmaleclassic, highelfmalecone, highelfmalepeak, highelfmalepony, nordmalebaldpony, orcmaleromantic, orcmalestubs, orcmaletopknot, redguardmaleclassic, redguardmalecornrows, woodelfmalepony, woodelfmalespiky）、性別トークン無し 35 名（argoniandecoratedspikes, argonianfins, argonianjeweledfins, argonianridge, argonianspikes, argonianspines, blindfold, darkelfmane, darkelfmohawk, emperor, hairdremora, hairdremorab, hairdremoralord, imperialbald, imperialheadband, khajiitbraid, khajiitcommon, khajiitdreds, khajiitearrings, khajiitfeathers, khajiitheadband, khajiitjeweled, khajiitmane, khajiitwisps, orcheadband, orconebraid, orctwobraids, orcupdo, style01, style02, style03, style04, style05, style06, style07）。性別・種族は名前由来の命名であり、ヘッダには対象情報なし。全 61 ベースの EGM は S=50,A=30,ver=2001060901 で、V 範囲は 296..1812（`v938_extract_out.txt` に全値）。

#### 4.4 `armor`（helmet）EGM 41 本 / `clothes`（hood）EGM 14 本 [確定(命令)]

```text
種別   本数  \f\  \m\  性別なし  拡張子
armor    41    9   16     16    EGM のみ（EGT/TRI は 0）
clothes  14    0    0     14    EGM のみ（EGT/TRI は 0）
```

armor EGM 全 41 パス（SI は `meshes\armor\amber\helmet.egm` ほか 9 本）:

```text
meshes\armor\amber\helmet.egm (SI)
meshes\armor\amelionceremonial\f\helmet.egm
meshes\armor\amelionceremonial\m\helmet.egm
meshes\armor\blackwood\m\helmet.egm
meshes\armor\blades\m\helmet.egm
meshes\armor\chainmail\f\helmet.egm
meshes\armor\chainmail\m\helmet.egm
meshes\armor\cowlofthegrayfox\helmet.egm
meshes\armor\darkbrotherhood\f\helmet.egm
meshes\armor\darkbrotherhood\helmet.egm
meshes\armor\darkseducer\f\helmet.egm (SI)
meshes\armor\darkseducer\f\helmetcaptain.egm (SI)
meshes\armor\darkseducer\helmetelite.egm (SI)
meshes\armor\darkseducer\m\helmet.egm (SI)
meshes\armor\darkseducer\m\helmetcaptain.egm (SI)
meshes\armor\ebony\f\helmet.egm
meshes\armor\ebony\m\helmet.egm
meshes\armor\elven\helmet.egm
meshes\armor\fur\f\helmet.egm
meshes\armor\fur\m\helmet.egm
meshes\armor\glass\helmet.egm
meshes\armor\goldensaint\f\helmet.egm (SI)
meshes\armor\goldensaint\f\helmetcaptain.egm (SI)
meshes\armor\goldensaint\m\helmet.egm (SI)
meshes\armor\goldensaint\m\helmetcaptain.egm (SI)
meshes\armor\helmetbloodworm\helmet.egm
meshes\armor\helmetlindaiayelidcrown\helmet.egm
meshes\armor\helmetnenalataayleidcrown\helmet.egm
meshes\armor\helmetoreynbeardaw\helmet.egm
meshes\armor\imperialwatch\m\helmet.egm
meshes\armor\iron\m\helmet.egm
meshes\armor\leather\m\helmet.egm
meshes\armor\legion\helmet.egm
meshes\armor\legiondragon\m\helmet.egm
meshes\armor\legionhorsebackguard\helmet.egm
meshes\armor\mithril\m\helmet.egm
meshes\armor\orcish\helmet.egm
meshes\armor\sethadonscrown\helmet.egm (SI)
meshes\armor\steel\m\helmet.egm
meshes\armor\thief\helmet.egm
meshes\armor\townguardcho\helmet.egm
```

clothes EGM 全 14 パス（SI は `meshes\clothes\sezealot\hood.egm`）:

```text
meshes\clothes\mythicdawnrobe\hood.egm
meshes\clothes\robedarkbrotherhood\hood.egm
meshes\clothes\robekingworm\hood.egm
meshes\clothes\robelc01\hood.egm
meshes\clothes\robelc02\hood.egm
meshes\clothes\robelc03\hood.egm
meshes\clothes\robelcgrey\hood.egm
meshes\clothes\robemage\hood.egm
meshes\clothes\robemagearch\hood.egm
meshes\clothes\robemcblack\hood.egm
meshes\clothes\robenecromancer\hood.egm
meshes\clothes\robeuc01\hood.egm
meshes\clothes\robeuc02\hood.egm
meshes\clothes\sezealot\hood.egm (SI)
```

（全 41+14 本の off / size_field / V は `v938_headers.json` に全数記録。）

#### 4.5 RACE 15 件の head パーツ所属（15 RACE × 9 スロットの MODL の参照先）[確定(命令)]

```text
RACE           EGM  EGT  TRI  参照する head パーツの内訳（ディレクトリ）
Sheogorath       8    2    7   imperial 7（head, ears, mouth, teeth×2, eye×2）+ sheogorath beard（tongue は無し）
GoldenSaint      8    2    7   imperial 7（head, mouth, teeth×2, tongue, eye×2）+ darkelf ears
DarkSeducer      8    2    7   imperial 7（同上）+ darkelf ears
VampireRace      8    2    7   imperial 8（head, ears, mouth, teeth×2, tongue, eye×2）
Dremora          8    2    7   imperial 7（head, mouth, teeth×2, tongue, eye×2）+ darkelf ears
Nord             8    2    7   imperial 8（head, ears, mouth, teeth×2, tongue, eye×2）
Breton           8    2    7   imperial 8（同上）
Redguard         8    2    7   imperial 8（同上）
Imperial         8    2    7   imperial 8（同上）
WoodElf          8    2    7   imperial 7（ears 以外）+ woodelf ears
HighElf          8    2    7   imperial 7（ears 以外）+ highelf ears
DarkElf          8    2    7   imperial 7（ears 以外）+ darkelf ears
Khajiit          8    2    8   khajiit 6（head, ears, mouth, teeth×2, tongue）+ imperial eye×2
Orc              8    2    8   orc 6（head, ears, mouth, teeth×2, tongue）+ imperial eye×2
Argonian         7    1    7   argonian 7（head, mouth, teeth×2, tongue, eye×2）
```

- EGT 本数が 2 なのは head と ears（Argonian は head のみ 1）。各 RACE で EGT が付く head スロットは「head 本体」および「ears」いずれかに EGT サイドカーが存在するファイル。性別でこの集合は変わらない。
- 全 15 RACE の head 参照で実在するユニークサイドカーは EGM 31 / EGT 10 / TRI 27。残りは `_50` LOD 13 本（EGM 6, EGT 6, TRI 1）、`khajiit\male\headkhajiit` 3 本、`_male` 3 本、hair（61 EGM, 57 TRI）、armor/clothes 55 EGM。

---

## 陰性対照

### NC-1: Khajiit と Imperial の該当集合が変わる（実ファイル名・ヘッダ値）[確定(命令)]

ESM の RACE head[0]（FaceGenFace）と head[7]/[8] の MODL を参照にした実測:

```text
RACE      head スロット  ESM MODL パス                       実ファイル（BSA キー小文字）                        種別  ヘッダ実値                           BSA off / size_field
Khajiit   head[0]       Characters\Khajiit\HeadKhajiit.NIF  meshes\characters\khajiit\headkhajiit.egm            EGM   FREGM002 V=1820 S=50 A=30 ver=2001060901    378517352 / 782702
                                                             meshes\characters\khajiit\headkhajiit.egt           EGT   FREGT003 R=256 C=256 S=50 A=0 ver=81       379300054 / 3093550
                                                             meshes\characters\khajiit\headkhajiit.tri           TRI   FRTRI003 V=1501 T=2608 Md=35 Ms=6 K=319       382453227 / 128484
Imperial  head[0]       Characters\Imperial\HeadHuman.nif   meshes\characters\imperial\headhuman.egm            EGM   FREGM002 V=1736 S=50 A=30 ver=2001060901    369083459 / 780642
                                                             meshes\characters\imperial\headhuman.egt           EGT   FREGT003 R=256 C=256 S=50 A=0 ver=81       369864101 / 3084994
                                                             meshes\characters\imperial\headhuman.tri           TRI   FRTRI003 V=1275 T=2402 Md=36 Ms=6 K=461       373003269 / 143836
Khajiit   head[7]       Characters\Imperial\EyeLeftHuman.nif meshes\characters\imperial\eyelefthuman.egm         EGM   FREGM002 V=930 S=50 A=30                    368235781 / 403523
                                                             meshes\characters\imperial\eyelefthuman.tri         TRI   FRTRI003 V=186 T=465 Md=0 Ms=4 K=744          368645176 / 12033
Khajiit   head[8]       Characters\Imperial\EyeRightHuman.nif meshes\characters\imperial\eyerighthuman.egm       EGM   FREGM002 V=930 S=50 A=30                    368657209 / 408508
                                                             meshes\characters\imperial\eyerighthuman.tri        TRI   FRTRI003 V=186 T=481 Md=0 Ms=4 K=744          369071600 / 11859
```

- Khajiit の head[0] 集合は `khajiit\headkhajiit.*`、Imperial の head[0] 集合は `imperial\headhuman.*` で別ファイル。ヘッダの V/T/Md/Ms/K も異なる。ファイル名（ESM MODL パス）の違いだけでなく、実データの V 等も異なる。
- Khajiit の eye スロットは MODL が Imperial パスを指すため `imperial\eyelefthuman.*` / `eyerighthuman.*` になる（Khajiit に eye ファイルは無い）。種族名ではなく MODL パスが優先される（ESM 実測）。 [確定(命令)]
- Argonian の head[0] は `meshes\characters\argonian\headargonian.{egm,egt,tri}`（EGM V=2940 / EGT 256×256 / TRI V=1918 T=2802 Md=35 Ms=8 K=1022、off 334116768 / 335307949 / 338328179）で、さらに別集合・別値。 [確定(命令)]

### NC-2: ヘッダだけでは種族・性別を判別できない（同名・同値ダミー）[確定(命令)(negative)]

```text
ファイル                                    種族      ヘッダ実値                sha256 先頭16桁    BSA off
meshes\characters\imperial\earshuman.egm    Imperial   FREGM002 V=742 S=50 A=30  59f665d90c2ec8d3  367705471
meshes\characters\darkelf\earsdarkelf.egm   DarkElf    FREGM002 V=742 S=50 A=30  1e70567e696b7e98  339023399
meshes\characters\highelf\earshighelf.egm   HighElf    FREGM002 V=742 S=50 A=30  6bad4c39bb81973c  367162316
meshes\characters\woodelf\earswoodelf.egm   WoodElf    FREGM002 V=742 S=50 A=30  27ad8824cd9e3723  394505849
meshes\characters\orc\earsorc.egm           Orc        FREGM002 V=742 S=50 A=30  3499fbb3be6d10ba  388551229
meshes\characters\khajiit\earskhajiit.egm   Khajiit    FREGM002 V=594 S=50 A=30  42480aa1119d9462  377146986
```

5 種族の耳朵 EGM はヘッダの全フィールド（magic/V/S/A/ver/reserved）が完全一致するが、sha256 は別。ヘッダのみで対象種族を引く実装は不可能であり、パス（ディレクトリ＋ベース名）が唯一の識別子。

### NC-3: 種族違いの同名パーツ・性別違いのファイルが混ざらない [確定(命令)]

- 種族違いの同名パーツ（例 teethlower）は、別ディレクトリに別ヘッダで存在し、RACE の各 head MODL が自分のディレクトリだけを指す:

```text
RACE      head[4] MODL（ESM）                         EGM ファイル                                    EGM ヘッダ V   TRI ファイル                             TRI ヘッダ（V,T,Md,Ms,K）
Imperial  Characters\Imperial\TeethLowerHuman.nif    meshes\characters\imperial\teethlowerhuman.egm    22           meshes\characters\imperial\teethlowerhuman.tri   22,24,18,0,0
Khajiit   Characters\Khajiit\KhajiitTeethLower.NIF   meshes\characters\khajiit\khajiitteethlower.egm   198          meshes\characters\khajiit\khajiitteethlower.tri  198,532,17,0,0
Argonian  Characters\Argonian\TeethLowerArgonian.NIF meshes\characters\argonian\teethlowerargonian.egm  585          meshes\characters\argonian\teethlowerargonian.tri 585,1381,17,0,0
Orc       Characters\Orc\OrcTeethLower.NIF            meshes\characters\orc\orcteethlower.egm           195          meshes\characters\orc\orcteethlower.tri           195,537,17,0,0
```

  ファイル名は別（ディレクトリが別）。どの RACE も他種族ディレクトリの同名パーツへはフォールバックしない（ESM の MODL に別ディレクトリの同名参照なし）。唯一の意図的クロス参照は Khajiit/Orc の eye（明示的に Imperial パスを指す NC-1 の通り）。
- 性別違い: 同一セットの兜 f/m は同名 `helmet.egm` だが別ディレクトリ・別データ：

```text
ファイル                                    EGM ヘッダ V   sha256 先頭12桁   BSA off     size_field
meshes\armor\chainmail\f\helmet.egm         747           f4f1646adfb4   670655664   240838
meshes\armor\chainmail\m\helmet.egm         779           08f7e724626e   670896502   296431
meshes\armor\fur\f\helmet.egm               727           e55f12bc608e   669514256   293445
meshes\armor\fur\m\helmet.egm               935           c2cb937f8b1d   669807701   316176
meshes\armor\ebony\f\helmet.egm             711           1f3f2ef4b102   641927316   228007
meshes\armor\ebony\m\helmet.egm             1237          a303fa2c7d6c   642155323   372985
```

  ヘッダに性別フィールドは無く、`\f\`/`\m\` のパスが唯一の区別。種族・性別のどちらも「ヘッダ値」からは決まらず、パスから決まる。

### NC-4: ヘッダに target 相当の隠れデータが無いこと（reserved 全数走査）[確定(命令)(negative)]

260 件すべてで EGM reserved[40] / EGT reserved[36] / TRI reserved[16] の非 0 バイトを数え、合計 0 だった（`v938_extract.py`、`v938_extract_out.txt`）。対象種族・性別・パーツ名・ID を持つ領域は存在しない。

---

## 判定

```text
条件1  EGM/EGT/TRI の対象指定の所在をヘッダフィールドとファイル名から特定
       → PASS（ヘッダには無し。reserved 全 0、種族/性別/パーツを示すフィールド無し。
          対象はファイル名＝NIF ベースパスの .egm/.egt/.tri 置換で決まる。exe VA: 0x54feb0/
          0x54ff60/0x550010/0x5500c0、文字列 0xa64764/0xa6476c/0xa64774/0xa6477c、LOD 0xa64838）
条件2  全数内訳（EGM 154 / EGT 20 / TRI 86、種族別・性別・パーツ種別）
       → PASS（characters 38/17/29、hair 61/0/57、_male 0/3/0、armor 41/0/0、clothes 14/0/0。
          15 RACE の head 参照は EGM 31/EGT 10/TRI 27 ユニーク。全表と off/size を記載）
陰性対照1 Khajiit と Imperial の該当集合が変わる
       → PASS（head[0] は khajiit\headkhajiit.* と imperial\headhuman.* で別パス・別ヘッダ値。
          V=1820 vs 1736、TRI 1501/2608/35/6/319 vs 1275/2402/36/6/461。Khajiit の eye は
          imperial\eyelefthuman.* を指す ESM 実測も提示）
陰性対照2 種族違い同名パーツ・性別違いファイルが混ざらない
       → PASS（ears 5 種はヘッダ完全一致 V=742 でも sha 別でパスが識別子。
          teethlower は 4 種族で別ディレクトリ・別ヘッダ。chainmail/f/helmet と m/helmet は別 V/sha）
停止条件   対象指定がヘッダに無い → 該当（停止）。依頼 2〜4 は回答しない。
```

### 停止条件の該当有無

**該当（停止）** — EGM/EGT/TRI のヘッダは 64 B 固定で、種族・性別・パーツを表すフィールドを持たず、`reserved` も全 260 件 0 埋め。対象指定はヘッダに無く、`meshes\<dir>\<base>.{egm,egt,tri}` のファイル名（NIF パスからの拡張子置換）だけにある。停止条件の文言どおり、ファイル名規則と全数内訳・陰性対照までを記載して停止し、**依頼 2（複数該当時の適用順の読み込みループ）、3（対象外を弾く条件）、4（NPC からの対象集合規則の実装表）は本レーンでは進めない**。

### AB ゲート判定

**不通過（停止）** — 停止条件該当のため #288 へは進まない。ヘッダに対象 ID が無い以上、対象決定はファイル名／RACE MODL パスの規則側で扱う必要があり、その裁定は親レーンまたは別チケットで行う。

---

## 未確認

- `meshes\characters\khajiit\male\headkhajiit.{egm,egt,tri}`（off 382920461 / 384736650 / 388417794）は全 ESM/ESP の NIF 文字列参照・exe 文字列参照とも 0 件で、どの実行経路から参照されるか未確認（未参照の旧資産の可能性が高いが用途は未確定）。[部分確定]（ESM/ESP 未参照は命令で確認）
- hair の未参照 4 ベース（emperor / nordfemalebunches / orcfemalebunches / woodelffemalepony）の参照元レコードは本レーンでは追跡していない（HAIR レコード全件との突合は未実施）。[部分確定]
- `armor`/`clothes` の EGM 41+14 が ARMO/CLOT のどちらの MODL から参照されるか（および BMDT スロット等）のレコード単位の突合は、ESM の `.nif` パス文字列一致までで、レコード ID 対応は未確認。
- exe の `%s.egm/.egt/.tri` 生成関数の呼び出し元全 8 箇所（`0x478b1a` ほか）の意味分類は未実施（本レーンでは FaceGen 系 `FUN_00553bb0` 等と `RACE` head MODL の接続のみ確認）。
- SI の BSA サイズフィールド上位ビット `0x40000000` の取り扱いは v938 抽出では v928 と同じ展開ロジックで展開成功（stored 長 = 下位 30 bit）まで確認。

## 次

- 停止条件該当のため本レーンは停止。依頼 2〜4（複数該当時の適用順・対象外条件・実装向け対象集合規則表）が必要なら、「ヘッダに target が無い（ファイル名基準）」という本裁定を前提にした別チケットで、exe の FaceGen モデルロード経路（`FUN_00553bb0` / `FUN_005547f0` / `FUN_00555a80` 等）と RACE/HAIR/装備 MODL のパス解決を追う。
- `khajiit\male\headkhajiit.*` の参照元と、`emperor` 等未参照 hair 4 本の扱いは別途確認が望ましい。
