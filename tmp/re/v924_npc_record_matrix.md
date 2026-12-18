id: v924
title: v924 — NPC_ / ACHR サブレコード網羅（Lane P）
claim: 入力 /mnt/d/re/Oblivion.esm は md5 1d276c84cbefb66cb420150801f49f3d、277,504,985 B。レコード数は NPC_ 2482 / ACHR 2190 / ACRE 1473 / REFR 1,025,617 / RACE 15。 [部分確定]
status: confirmed
kind: 確定
targets: 0x000C47EC, 0x00000FD3, 0x40000, 0x6371E, 0x8002, 0xa092, 0x00000FD8, 0x00000FDC, 0x00001731, 0x00002E9A, 0x000034C2, 0x000034D4
evidence: 確定(命令), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x000C47EC, status: hypothesis, text: "陰性対照: M'aiq `0x000C47EC` の手列挙と集計の一致、サブレコード 0 件の NPC_ の有無。"}
  - {target: 0x40000, status: hypothesis, text: "- `NPC_` は 2482/2482 件がレコードフラグ bit `0x40000` を持つ圧縮レコード（全値: `0x40000` 2196、`0x40400` 199、`0xc0000` 53、`0xc0400` 34）。先頭 4 B の非圧縮サイズ + zlib で全 2482 件を展開し、宣言サイズと展開長の不一致は 0 件。`ACHR` は 2190/2190 件が非圧縮（フラグ全値: `0x400` 1688、`0xc00` 329、`0x0` 160、`0x800` 12、`0x8400` 1）。サブレコードの切り出しエラー（truncated / trailing / GRUP 不整合）は 0 件。 [部分確定]"}
  - {target: 0x2, status: hypothesis, text: "- レベル帯は `ACBS` +10 の s16（`app/src/main/cpp/assets/esm_reader.cpp:629-642`）の値で `neg`(<0) / `zero`(0) / `low`(1..9) / `high`(>=10) に区分。`ACBS` flags bit `0x2` を Essential、bit `0x80` を PC Level Offset として扱った（UESP `Oblivion Mod:Mod File Format/NPC` の ACBS flags 表: 0x1 Female / 0x2 Essential / 0x8 Respawn / 0x10 Auto-calc / 0x80 PC Level Offset / 0x200 No Low Level Processing / 0x2000 No Rumors / 0x4000 Summonable / 0x8000 No Persuasion / 0x100000 Can Corpse Check）。bit `0x2` のデータ側裏取り: UrielSeptim `0x2`、Baurus `0xa002`、Martin `0xa092`、Jauffre `0xa092`。 [部分確定]"}
  - {target: 0x000C47EC, status: hypothesis, text: "- **NPC_ sample 300 件**: 24 層（3 race 区分 × 4 level 帯 × essential 有無）へ母数比例配分（最大剰余法、同点は層 key 昇順）。各層内で FormID 昇順に並べ `idx = floor((i + 0.5) * N / q)` の等間隔抽出。M'aiq `0x000C47EC` は所属層 `(beast, high, essential)`（母数 10、割当 1）の代表として固定選抜。合計 300 件（重複 0）。内訳: beast 25 / human 167 / other 108、level low 123 / high 83 / neg 62 / zero 32、essential 29。母数 1・1・4 の 3 層（`beast neg essential`、`beast zero essential`、`other neg essential`）は割当 0（全数側で補完）。sample の FormID 範囲 `0x00000FD3`〜`0x0018BA88`、サブレコード総数 9459、出現種別 25/25。 [部分確定]"}
  - {target: 0x00001731, status: hypothesis, text: "- **ACHR sample 300 件**: 全 2190 件を FormID 昇順に並べ、`idx = floor((i + 0.5) * 2190 / 300)`（i=0..299）で系統抽出。FormID 範囲 `0x00001731`〜`0x0018D1F5`、サブレコード総数 881、出現種別 8/11（sample に 0 件の `FULL` / `XPCI` / `XLOD` は全数側で補完）。 [部分確定]"}
  - {target: 0x0000A109, status: hypothesis, text: "beast  high   False      38    5      0x0000A109,0x00023E35,0x00030148,0x00034E7F,..."}
  - {target: 0x000C47EC, status: hypothesis, text: "beast  high   True       10    1      0x000C47EC（M'aiq 固定）"}
  - {target: 0x00005563, status: hypothesis, text: "beast  low    False      107   13     0x00005563,0x0000556B,0x0000A10C,0x00015592,..."}
  - {target: 0x0001EC5D, status: hypothesis, text: "beast  low    True       18    2      0x0001EC5D,0x00034E87"}
  - {target: 0x0003AA83, status: hypothesis, text: "beast  neg    False      15    2      0x0003AA83,0x0008521C"}
  - {target: 0x0001A116, status: hypothesis, text: "beast  zero   False      16    2      0x0001A116,0x000A2AE2"}
  - {target: 0x000055C3, status: hypothesis, text: "human  high   False      437   53     0x000055C3,0x000055CB,0x00008B0F,0x00009ADF,..."}
  - {target: 0x0000A29D, status: hypothesis, text: "human  high   True       50    6      0x0000A29D,0x00015E9B,0x00026D98,0x00031540,..."}
  - {target: 0x000034C2, status: hypothesis, text: "human  low    False      446   54     0x000034C2,0x000055D5,0x00009C39,0x0000A17D,..."}
  - {target: 0x0000BD60, status: hypothesis, text: "human  low    True       58    7      0x0000BD60,0x0001362F,0x0001ECA9,0x00025266,..."}
  - {target: 0x0001445A, status: hypothesis, text: "human  neg    False      249   30     0x0001445A,0x0001719A,0x00019CE0,0x00022C84,..."}
  - {target: 0x000222B9, status: hypothesis, text: "human  neg    True       8     1      0x000222B9"}
  - {target: 0x00009ABF, status: hypothesis, text: "human  zero   False      128   15     0x00009ABF,0x00015662,0x0001ECD2,0x00026F20,..."}
  - {target: 0x00023E86, status: hypothesis, text: "human  zero   True       10    1      0x00023E86"}
  - {target: 0x00000FD8, status: hypothesis, text: "other  high   False      116   14     0x00000FD8,0x0000A096,0x0000B50D,0x000146B9,..."}
  - {target: 0x0001207E, status: hypothesis, text: "other  high   True       34    4      0x0001207E,0x000234C0,0x0002D01D,0x00034EB7"}
  - {target: 0x00000FD3, status: hypothesis, text: "other  low    False      335   41     0x00000FD3,0x00002E9A,0x000034D4,0x000034DD,..."}
  - {target: 0x0000A090, status: hypothesis, text: "other  low    True       47    6      0x0000A090,0x00012107,0x0001681B,0x0001EC31,..."}
  - {target: 0x00000FDC, status: hypothesis, text: "other  neg    False      241   29     0x00000FDC,0x00011FD3,0x000146C1,0x00017435,..."}
  - {target: 0x0000A093, status: hypothesis, text: "other  zero   False      105   13     0x0000A093,0x000146CC,0x0001951C,0x0001D24E,..."}
  - {target: 0x000234A8, status: hypothesis, text: "other  zero   True       8     1      0x000234A8"}
  - {target: 0x6371E, status: hypothesis, text: "KFFZ   捨てる  3/2482 (0.12%) / 1/300（0x6371E） 94B。Sheogorath 3 件（0x6371E,0x56028,0x13640）。     描画/外見（個別顔）"}
  - {target: 0x2, status: hypothesis, text: "母集団       n     essential(0x2)  %       confidence==0  %      PC Level Offset(0x80)  level<0"}
  - {target: 0x000C47EC, status: hypothesis, text: "### 1. M'aiq `0x000C47EC` の手列挙と集計の一致 [部分確定]"}
  - {target: 0x8002, status: hypothesis, text: "- M'aiq は sample に含まれている（`(beast, high, essential)` の固定枠）。Khajiit / level=40 / essential=true / `ACBS=0x8002` / confidence=0 / サブレコード 23 個 / 種別 18 種。 [部分確定]"}
  - {target: 40009142, status: hypothesis, text: "03    MODB  4     40009142"}
  - {target: 5eaa0000, status: hypothesis, text: "04    SCRI  4     5eaa0000"}
  - {target: 5aaa0000, status: hypothesis, text: "10    PKID  4     5aaa0000"}
  - {target: 5caa0000, status: hypothesis, text: "11    PKID  4     5caa0000"}
  - {target: 5daa0000, status: hypothesis, text: "12    PKID  4     5daa0000"}
  - {target: c7230200, status: hypothesis, text: "15    RNAM  4     c7230200"}
  - {target: 6b3e0200, status: hypothesis, text: "16    CNAM  4     6b3e0200"}
  - {target: 4b321900, status: hypothesis, text: "18    HCLR  4     4b321900"}
  - {target: 0x8002, status: hypothesis, text: "- 内容の読み: `EDID=Maiqtheliar`、`FULL=M'aiq the Liar`、`MODL` は beast 用 `SkeletonBeast.NIF`、`ACBS` flags `0x8002`（bit0 Female なし / bit1 Essential / bit15）、Level=40（`0x0028`）、BaseSpell=250、Fatigue=333、`AIDT` は agg=5 / confidence=0 / energy=100 / responsibility=50、`RNAM=0x000223C7`（Khajiit）、`FNAM=0x5B54`（23380 = Khajiit の最多値）。 [部分確定]"}
  - {target: 0x1, status: hypothesis, text: "- ACBS flags のビット意味は UESP ページ（`https://en.m.uesp.net/wiki/Oblivion_Mod:Mod_File_Format/NPC`、取得）に依拠し、bit0=0x1 Female はコード（`esm_reader.h:271`）とも一致。bit1=0x2 Essential はデータ側（UrielSeptim/Baurus/Martin/Jauffre の既知必須 NPC が 0x2 を持つ）で裏取りしたが、EXE 命令での検証は未実施。"}
値表: claims.tsv#47011-47050, targets.tsv

# v924 — NPC_ / ACHR サブレコード網羅（Lane P）

計測日: 2026-12-15。Lane P（`app/` 編集なし・端末/adb 不使用・commit なし・正典 read-only・`docs/` へバイナリ配置なし）。
入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）。probe は `/tmp/opencode/v924_probe.py`、生データは `/tmp/opencode/v924_out.txt`、選抜 FormID 一覧は `/tmp/opencode/v924_npc_sample_fids.txt` / `/tmp/opencode/v924_achr_sample_fids.txt`。

## 質問

1. NPC_ 300 件（種族・レベル・必須/非必須で層化）と ACHR 300 件で出現サブレコード種別を全数集計し、回数の表にする。
2. 現行パーサが読む / 捨てる / 未知として落とす、の 3 分類にする。
3. 捨てている種別のうち、描画・AI・会話・スクリプトに要るものを列挙する（HDPT / HCLR / FGGS / FGGA / FGTS / FNAM / PKID / PFO2 / KFF / SNAM 等）。
4. 獣人種族（Khajiit / Argonian）と人間種族でサブレコード構成がどう違うかを対比する。
5. 必須フラグ付きの割合、confidence 0 の割合を出す。
陰性対照: M'aiq `0x000C47EC` の手列挙と集計の一致、サブレコード 0 件の NPC_ の有無。

## 事実

### 0. 入力・走査・パース・サンプル設計 [部分確定]

- 入力 `/mnt/d/re/Oblivion.esm` は md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B。レコード数は `NPC_` 2482 / `ACHR` 2190 / `ACRE` 1473 / `REFR` 1,025,617 / `RACE` 15。 [部分確定]
- `NPC_` は 2482/2482 件がレコードフラグ bit `0x40000` を持つ圧縮レコード（全値: `0x40000` 2196、`0x40400` 199、`0xc0000` 53、`0xc0400` 34）。先頭 4 B の非圧縮サイズ + zlib で全 2482 件を展開し、宣言サイズと展開長の不一致は 0 件。`ACHR` は 2190/2190 件が非圧縮（フラグ全値: `0x400` 1688、`0xc00` 329、`0x0` 160、`0x800` 12、`0x8400` 1）。サブレコードの切り出しエラー（truncated / trailing / GRUP 不整合）は 0 件。 [部分確定]
- コンテナ層のサブレコード切り出しは Rust `parse_subrecords` が `tag(4) + size(u16) + payload` を全タグ分そのまま返し（`rust/crates/esm-parser/src/lib.rs:534-551`）、zlib 展開は `decode_payload`（同 `:554-593`）。C++ `materialize_record` も全サブレコードをそのまま `ESMRecord.subRecords` へコピーする（`app/src/main/cpp/assets/esm_reader.cpp:198-217`）。タグ名で「未知だから落とす」分岐は現行コードに存在しない。 [確定(命令)]
- 層化に使う RACE は `RACE` の `EDID` で解決した。race 3 区分: beast = Khajiit(95) + Argonian(111) = 206、human = Imperial(812) + Breton(266) + Nord(175) + Redguard(133) = 1386、other = 残り 9 種（HighElf 207 / DarkElf 187 / WoodElf 131 / Orc 106 / Dremora 101 / DarkSeducer 89 / GoldenSaint 63 / Sheogorath 3 / VampireRace 3）= 890。 [部分確定]
- レベル帯は `ACBS` +10 の s16（`app/src/main/cpp/assets/esm_reader.cpp:629-642`）の値で `neg`(<0) / `zero`(0) / `low`(1..9) / `high`(>=10) に区分。`ACBS` flags bit `0x2` を Essential、bit `0x80` を PC Level Offset として扱った（UESP `Oblivion Mod:Mod File Format/NPC` の ACBS flags 表: 0x1 Female / 0x2 Essential / 0x8 Respawn / 0x10 Auto-calc / 0x80 PC Level Offset / 0x200 No Low Level Processing / 0x2000 No Rumors / 0x4000 Summonable / 0x8000 No Persuasion / 0x100000 Can Corpse Check）。bit `0x2` のデータ側裏取り: UrielSeptim `0x2`、Baurus `0xa002`、Martin `0xa092`、Jauffre `0xa092`。 [部分確定]
- **NPC_ sample 300 件**: 24 層（3 race 区分 × 4 level 帯 × essential 有無）へ母数比例配分（最大剰余法、同点は層 key 昇順）。各層内で FormID 昇順に並べ `idx = floor((i + 0.5) * N / q)` の等間隔抽出。M'aiq `0x000C47EC` は所属層 `(beast, high, essential)`（母数 10、割当 1）の代表として固定選抜。合計 300 件（重複 0）。内訳: beast 25 / human 167 / other 108、level low 123 / high 83 / neg 62 / zero 32、essential 29。母数 1・1・4 の 3 層（`beast neg essential`、`beast zero essential`、`other neg essential`）は割当 0（全数側で補完）。sample の FormID 範囲 `0x00000FD3`〜`0x0018BA88`、サブレコード総数 9459、出現種別 25/25。 [部分確定]
- **ACHR sample 300 件**: 全 2190 件を FormID 昇順に並べ、`idx = floor((i + 0.5) * 2190 / 300)`（i=0..299）で系統抽出。FormID 範囲 `0x00001731`〜`0x0018D1F5`、サブレコード総数 881、出現種別 8/11（sample に 0 件の `FULL` / `XPCI` / `XLOD` は全数側で補完）。 [部分確定]
- 全数集計（NPC_ 2482、ACHR 2190）も併記した。既存 `docs/evidence/esm_diff/NPC_.md` / `REFR.md` の代表値と一致（`CNTO` 17152、`PKID` 10467、`SNAM` 4594、ACHR `EDID` 1480、`XESP` 358 等）。 [部分確定]

#### 層別 quota 表（NPC_ 300）

```text
race   level  essential  pop   quota  sample FormID（先頭数件）
beast  high   False      38    5      0x0000A109,0x00023E35,0x00030148,0x00034E7F,...
beast  high   True       10    1      0x000C47EC（M'aiq 固定）
beast  low    False      107   13     0x00005563,0x0000556B,0x0000A10C,0x00015592,...
beast  low    True       18    2      0x0001EC5D,0x00034E87
beast  neg    False      15    2      0x0003AA83,0x0008521C
beast  neg    True       1     0      -
beast  zero   False      16    2      0x0001A116,0x000A2AE2
beast  zero   True       1     0      -
human  high   False      437   53     0x000055C3,0x000055CB,0x00008B0F,0x00009ADF,...
human  high   True       50    6      0x0000A29D,0x00015E9B,0x00026D98,0x00031540,...
human  low    False      446   54     0x000034C2,0x000055D5,0x00009C39,0x0000A17D,...
human  low    True       58    7      0x0000BD60,0x0001362F,0x0001ECA9,0x00025266,...
human  neg    False      249   30     0x0001445A,0x0001719A,0x00019CE0,0x00022C84,...
human  neg    True       8     1      0x000222B9
human  zero   False      128   15     0x00009ABF,0x00015662,0x0001ECD2,0x00026F20,...
human  zero   True       10    1      0x00023E86
other  high   False      116   14     0x00000FD8,0x0000A096,0x0000B50D,0x000146B9,...
other  high   True       34    4      0x0001207E,0x000234C0,0x0002D01D,0x00034EB7
other  low    False      335   41     0x00000FD3,0x00002E9A,0x000034D4,0x000034DD,...
other  low    True       47    6      0x0000A090,0x00012107,0x0001681B,0x0001EC31,...
other  neg    False      241   29     0x00000FDC,0x00011FD3,0x000146C1,0x00017435,...
other  neg    True       4     0      -
other  zero   False      105   13     0x0000A093,0x000146CC,0x0001951C,0x0001D24E,...
other  zero   True       8     1      0x000234A8
合計                 2482  300
```

### 1. 出現サブレコード種別の全数集計 [部分確定]

列: `分類` は §2 の 3 分類（読 / 部分 / 捨）。`sample` は 300 件、`full` は全 2482 件。`recs` はそのタグを持つレコード数、`subs` は出現回数、`sizes` は payload 長の分布（`n:m` は長さ n が m 回）。NPC_ の sample は 25/25 種別すべてを被覆した。

#### NPC_ サブレコード表（sample 300 / full 2482）

```text
tag   分類  sample recs(300)  %       sample subs  full recs(2482)  %       full subs  sizes
CNTO  読    290              96.67   2051         2405             96.90   17152      8B
PKID  読    285              95.00   1242         2350             94.68   10467      4B
SNAM  部分  275              91.67   553          2255             90.85   4594       8B
SPLO  読    133              44.33   405          1182             47.62   3687       4B
ACBS  読    300              100.00  300          2482             100.00  2482       16B
AIDT  読    300              100.00  300          2482             100.00  2482       12B
CNAM  読    300              100.00  300          2482             100.00  2482       4B
DATA  読    300              100.00  300          2482             100.00  2482       33B
EDID  読    300              100.00  300          2482             100.00  2482       var 5..48（full 37 種）
FGGA  捨    300              100.00  300          2482             100.00  2482       120B
FGGS  捨    300              100.00  300          2482             100.00  2482       200B
FGTS  捨    300              100.00  300          2482             100.00  2482       200B
FNAM  読    300              100.00  300          2482             100.00  2482       2B
HCLR  読    300              100.00  300          2482             100.00  2482       4B
MODB  捨    300              100.00  300          2482             100.00  2482       4B
MODL  捨    300              100.00  300          2482             100.00  2482       30B:2271,35B:210,42B:1（full）
RNAM  読    300              100.00  300          2482             100.00  2482       4B
FULL  読    297              99.00   297          2464             99.27   2464       var（full 30 種）
HNAM  読    287              95.67   287          2373             95.61   2373       4B
LNAM  読    287              95.67   287          2373             95.61   2373       4B
ENAM  読    219              73.00   219          1866             75.18   1866       4B
SCRI  読    136              45.33   136          1089             43.88   1089       4B
ZNAM  読    54               18.00   54           451              18.17   451        4B
INAM  読    27               9.00    27           200              8.06    200        4B
KFFZ  捨    1                0.33    1            3                0.12    3          94B
```

- sample のサイズ分布補足: `EDID` 6..37 B（30 種）、`FULL` 4..27 B（24 種）、`MODL` 30B:275 / 35B:25、`KFFZ` 94B:1。全数は上表のとおり。 [部分確定]
- 既存 `docs/evidence/esm_diff/NPC_.md` の「ACBS 2482 / AIDT 2482 / DATA 2482 / CNAM 2482 / RNAM 2482 / SNAM 4594 / INAM 200 / SCRI 1089 / SPLO 3687 / HNAM 2373 / LNAM 2373 / ENAM 1866 / HCLR 2482 / ZNAM 451 / FNAM 2482 / FGGS・FGGA・FGTS 2482 / KFFZ 3 / PKID 10467 / CNTO 17152」と全数が一致。 [部分確定]

#### ACHR サブレコード表（sample 300 / full 2190）

```text
tag   分類  sample recs(300)  %       sample subs  full recs(2190)  %       full subs  sizes
DATA  読    300              100.00  300          2190             100.00  2190       24B
NAME  読    300              100.00  300          2190             100.00  2190       4B
EDID  捨    199              66.33   199          1480             67.58   1480       var 2..40（37 種）
XESP  捨    45               15.00   45           358              16.35   358        8B
XRGD  捨    20               6.67    20           157              7.17    157        476B:2,504B:142,616B:13
XMRC  捨    13               4.33    13           101              4.61    101        4B
XHRS  捨    3                1.00    3            35               1.60    35         4B
XSCL  読    1                0.33    1            8                0.37    8          4B
FULL  捨    0                0.00    0            7                0.32    7          1B
XPCI  捨    0                0.00    0            7                0.32    7          4B
XLOD  捨    0                0.00    0            1                0.05    1          12B
```

- ACHR の `NAME` は full 2190/2190・sample 300/300 が 4 B、`DATA` は full 2190/2190・sample 300/300 が 24 B。`NAME` の参照先は full 2190/2190・sample 300/300 が既存 `NPC_` の FormID に一致（unique full 1922 / sample 293）。 [部分確定]
- `docs/evidence/esm_diff/REFR.md` の ACHR 値（NAME/DATA 2190、EDID 1480、XESP 358、XRGD 157、XMRC 101、XHRS 35、XSCL 8、XPCI 7、FULL 7、XLOD 1）と全数が一致。 [部分確定]

### 2. 現行パーサの 3 分類 [確定(命令)]（分類結果の実測被覆は [部分確定]）

- **定義**: 「読む」= 現行 `decodeNPC` / `decodeActorReference` がそのタグを参照して値を保持する。「部分」= 一部だけ参照し残りを落とす。「捨てる」= ESM に出現し文献・既存差分資料で既知だが、decode が参照しない（黙って無視）。「未知として落とす」= 参照仕様にも無いタグ。現行コードにタグ名による「未知だから捨てる」分岐は無い（Rust `parse_subrecords` は全タグ保持、C++ `materialize_record` は全件コピー: `lib.rs:534-551`、`esm_reader.cpp:198-217`）。したがって観測タグの「未知」は 0 種で、未読タグはすべて「捨てる」に分類される。 [確定(命令)]
- **NPC_ の読み手** `decodeNPC`（`app/src/main/cpp/assets/esm_reader.cpp:601-722`）: 読む 18 種 = EDID `:604` / FULL `:605` / RNAM `:609-614` / CNAM `:620-627` / ACBS `:629-642` / DATA `:645-651` / AIDT `:653-663` / INAM `:674` / SCRI `:675` / SPLO `:676-680` / HNAM `:681` / LNAM `:682-684` / ENAM `:685` / HCLR `:686-688` / ZNAM `:689` / FNAM `:690-692` / PKID `:702-712` / CNTO `:719-730`。部分 1 種 = SNAM `:664-671`（最初の SNAM の先頭 4 B のみ `factionID` に保存し `break`。rank・後続 3 B・2 個目以降の SNAM は捨てる。`esm_reader.h:277`）。捨てる 6 種 = MODL / MODB / FGGS / FGGA / FGTS / KFFZ（関数内に参照なし）。未知 0 種（合計 25 種）。 [確定(命令)]
- **ACHR の読み手** `decodeActorReference`（`app/src/main/cpp/assets/esm_reader.cpp:1080-1112`、振り分けは `:389-392`）: 読む 3 種 = NAME `:1083` / DATA `:1086-1094` / XSCL `:1096-1098`。捨てる 8 種 = EDID / XESP / XRGD / XMRC / XHRS / XPCI / FULL / XLOD（関数内に参照なし）。未知 0 種（合計 11 種）。なお `ref.cellFormID = rec.parentFormID`（`:1109`）は GRUP 由来でサブレコードではない。REFR 側 `decodeReference` の `findSubRecord("XRGD")`（`:1049`）は ACHR を通らない（ACHR は `decodeActorReference` へ行く）ので、ACHR の XRGD は未読。 [確定(命令)]
- **「未知」の別定義チェック**: 仮に「未知 = 現行パーサが読まないタグ」と定義しても NPC_ 6 種 + ACHR 8 種 = 14 種（重複なし）で、20 種以下。 [部分確定]
- prompt 例のうち実データで 0 回のタグ: `HDPT` 0、`PFO2` 0、`KFF` 0（`KFFZ` は 3 回）、`MODT` 0、`NAM0`/`NAM1` 0、`SPEL` 0（NPC_ は `SPLO` 3687 回）。これらは「捨てている」対象にすら出現しない。 [部分確定]

### 3. 捨てている種別のうち描画・AI・会話・スクリプトに要るもの [部分確定]

#### NPC_

```text
tag    状態    出現（full / sample）        内容・用途（UESP 記載と実データ）                       判定
MODL   捨てる  2482/2482 (100%) / 300/300     骨格 NIF パス。5 値: skeleton.nif 1440, skeleton.NIF    描画（NPC メッシュ）
                                              799, SkeletonBeast.NIF 210, Skeleton.nif 32,          必須級。現行は
                                              skeletonSESheogorath.nif 1                            RACE fallback のみ
MODB   捨てる  2482/2482 (100%) / 300/300     4B float（モデル境界半径相当）                          描画（カリング/境界）
FGGS   捨てる  2482/2482 (100%) / 300/300     200B FaceGen Geometry-Symmetric                        描画/外見（顔形状）
FGGA   捨てる  2482/2482 (100%) / 300/300     120B FaceGen Geometry-Asymmetric                       描画/外見（顔形状）
FGTS   捨てる  2482/2482 (100%) / 300/300     200B FaceGen Texture-Symmetric                         描画/外見（顔テクスチャ）
KFFZ   捨てる  3/2482 (0.12%) / 1/300（0x6371E） 94B。Sheogorath 3 件（0x6371E,0x56028,0x13640）。     描画/外見（個別顔）
                                              先頭 ASCII "Forward_SheogorathWithCane.kf\0..."
SNAM   部分    2255/2482 / 275/300（subs 4594 / 553） 8B×複数。先頭 FormID のみ保存。rank @4、後続 3B、    AI/会話/勢力（部分）
                                              2 件目以降の SNAM を捨てる
PKID   読む    2350/2482 (94.68%) / 285/300   4B FormID の配列。全件 `aiPackages` に保持               AI（読んでいる）
HCLR   読む    2482/2482 (100%) / 300/300     4B hair color                                           描画（読んでいる）
FNAM   読む    2482/2482 (100%) / 300/300     2B face race                                            描画（読んでいる）
SCRI   読む    1089/2482 (43.88%) / 136/300   4B script FormID                                        スクリプト（読んでいる）
SPLO   読む    1182/2482 (47.62%) / 133/300   4B×複数 spell FormID                                    魔法（読んでいる）
```

- 描画で落としているのは 6 種（MODL / MODB / FGGS / FGGA / FGTS / KFFZ）。すべて 100% 近い出現率または 3 件の個別 override。 [部分確定]
- AI/会話は PKID と AIDT は読んでおり、SNAM だけが部分（最初の faction FormID 以外を捨てる）。スクリプトは SCRI を読んでいる。 [確定(命令)]（decodeNPC の参照）
- prompt 例の HDPT / PFO2 / KFF は本コーパス 0 件、HCLR / FNAM / PKID は既読、SNAM は部分読、FGGS / FGGA / FGTS は未読。 [部分確定]

#### ACHR（参考）

```text
tag   状態    出現（full / sample）       内容・用途（UESP ACHR/REFR 記載）           判定
XESP  捨てる  358/2190 (16.35%) / 45/300   8B enable parent（FormID + flags）          配置/出現条件
XMRC  捨てる  101/2190 (4.61%) / 13/300    4B merchant container FormID               売買/AI
XHRS  捨てる  35/2190 (1.60%) / 3/300      4B horse FormID                            騎乗/関連付け
XRGD  捨てる  157/2190 (7.17%) / 20/300    Ragdoll Data。実測 476/504/616B            物理/描画
FULL  捨てる  7/2190 (0.32%) / 0/300       zstring（実測 1B）                          名前表示/UI
EDID  捨てる  1480/2190 (67.58%) / 199/300 Reference editor ID                      開発/識別
XPCI  捨てる  7/2190 (0.32%) / 0/300       4B、UESP REFR では unknown                  不明・低優先
XLOD  捨てる  1/2190 (0.05%) / 0/300       12B、UESP REFR では unknown                 不明・低優先
```

- ACHR 自体に SCRI は出現しない（script は base NPC_ の SCRI 経由）。描画の基本（NAME/DATA/XSCL）は読んでいる。 [部分確定]

### 4. 獣人種族（Khajiit / Argonian）と人間種族の対比 [部分確定]

全数（beast n=206、human n=1386）と sample（beast 25、human 167）のタグ保有率。

```text
tag    beast(full)       human(full)      beast(sample)  human(sample)  対比の要点
MODL   206/206 100.00%   1386/1386 100%   25/25 100%     167/167 100%   タグ付き率は同じ。中身は beast 全件
                                                                        SkeletonBeast.NIF、human は 1385/1386
                                                                        が skeleton.nif/NIF（別 1 件のみ Beast）
MODB   206/206 100.00%   1386/1386 100%   25/25 100%     167/167 100%   同一
HCLR   206/206 100.00%   1386/1386 100%   25/25 100%     167/167 100%   同一
FNAM   206/206 100.00%   1386/1386 100%   25/25 100%     167/167 100%   付与率同一。値は race 固定傾向:
                                                                        Khajiit 23380(95/95), Argonian 15580(108/111)
                                                                        vs Imperial 13710(772/812), Redguard 25001(131/133) 等
HNAM   196/206 95.15%    1334/1386 96.25% 23/25 92.00%    161/167 96.41% やや beast が低い
LNAM   196/206 95.15%    1334/1386 96.25% 23/25 92.00%    161/167 96.41% HNAM と同数
ENAM   130/206 63.11%    1120/1386 80.81% 15/25 60.00%    137/167 82.04% beast が約 17.7pt 低い（差が最大）
SPLO   69/206 33.50%     507/1386 36.58%  7/25 28.00%     54/167 32.34% beast が低め
ZNAM   17/206 8.25%      180/1386 12.99%  3/25 12.00%     22/167 13.17% beast が低め
INAM   0/206 0.00%       63/1386 4.55%    0/25 0.00%      9/167 5.39%    beast は 0 件
KFFZ   0/206 0.00%       0/1386 0.00%     0/25 0.00%      0/167 0.00%    両者 0（other の Sheogorath 3 件のみ）
CNTO   197/206 95.63%    1353/1386 97.62% 23/25 92.00%    161/167 96.41% ほぼ同等
PKID   195/206 94.66%    1318/1386 95.09% 23/25 92.00%    159/167 95.21% ほぼ同等
SNAM   184/206 89.32%    1257/1386 90.69% 21/25 84.00%    152/167 91.02% ほぼ同等
SCRI   92/206 44.66%     614/1386 44.30%  13/25 52.00%    78/167 46.71% ほぼ同等
FULL   206/206 100.00%   1380/1386 99.57% 25/25 100%      165/167 98.80% beast は 100%
FGGS   206/206 100.00%   1386/1386 100%   25/25 100%     167/167 100%   長さ固定 200B。非ゼロ値も
                                                                        beast 204/206(99.03%) vs human 1364/1386(98.41%)
FGGA   206/206 100.00%   1386/1386 100%   25/25 100%     167/167 100%   長さ固定 120B。非ゼロ値は
                                                                        beast 189/206(91.75%) vs human 1294/1386(93.36%)
FGTS   206/206 100.00%   1386/1386 100%   25/25 100%     167/167 100%   長さ固定 200B。非ゼロ値は FGGS と同数
```

- beast/human で 100% 共通の必須系: ACBS / AIDT / CNAM / DATA / EDID / RNAM は両者 100%。 [部分確定]
- 構成差の本体は (a) `MODL` の値が beast 全件 `Characters\_Male\SkeletonBeast.NIF` で human は別値（タグ付き率は両者 100%）、(b) `ENAM` 保有率の 17.7pt 差（63.11% vs 80.81%）、(c) `INAM` が beast 0% に対し human 4.55%、(d) `HNAM`/`LNAM` の僅差、(e) `SPLO`/`ZNAM` の保有率差。FaceGen 3 種は両者とも 100% 出現・同一サイズで、内容（非ゼロ率・FNAM/MODL）が race 側で変わる。 [部分確定]
- race 個別: Khajiit 95 件（HNAM 91 / ENAM 64 / SPLO 28 / ZNAM 5 / INAM 0）、Argonian 111 件（HNAM 105 / ENAM 66 / SPLO 41 / ZNAM 12 / INAM 0）。 [部分確定]

### 5. 必須フラグ付き割合・confidence 0 割合 [部分確定]

```text
母集団       n     essential(0x2)  %       confidence==0  %      PC Level Offset(0x80)  level<0
full NPC_    2482  249             10.03%  34             1.37%  1568 (63.17%)          518 (20.87%)
sample       300   29              9.67%   3              1.00%  187  (62.33%)          62  (20.67%)
```

```text
区分     full n   full essential   full conf0    sample n  sample essential  sample conf0
beast    206      30 (14.56%)       4 (1.94%)     25        3 (12.00%)        1 (4.00%)
human    1386     126 (9.09%)       22 (1.59%)    167       15 (8.98%)        2 (1.20%)
other    890      93 (10.45%)       8 (0.90%)     108       11 (10.19%)       0 (0.00%)
```

- 全数 2482 件の ACBS flags bit 出現: bit0 778 / bit1 249 / bit3 451 / bit4 2008 / bit7 1568 / bit9 719 / bit13 186 / bit14 11 / bit15 249 / bit20 1016（bit1 と bit15 は別集合: bit1 のみ 210、bit15 のみ 210、両方 39）。`confidence` は `AIDT` +1（`esm_reader.cpp:653-663`）。 [部分確定]
- レベル値（ACBS+10 s16）は full で min -10 / max 254、内訳 neg 518 / zero 268 / low 1..9 1011 / high >=10 685。 [部分確定]

## 陰性対照

### 1. M'aiq `0x000C47EC` の手列挙と集計の一致 [部分確定]

- M'aiq は sample に含まれている（`(beast, high, essential)` の固定枠）。Khajiit / level=40 / essential=true / `ACBS=0x8002` / confidence=0 / サブレコード 23 個 / 種別 18 種。 [部分確定]
- ファイル順の全サブレコード手列挙:

```text
index tag   size  payload/count（先頭 16B hex または文字列）
00    EDID  12    "Maiqtheliar"
01    FULL  15    "M'aiq the Liar"
02    MODL  35    "Characters\_Male\SkeletonBeast.NIF"
03    MODB  4     40009142
04    SCRI  4     5eaa0000
05    CNTO  8     1d10070001000000
06    CNTO  8     1e10070001000000
07    CNTO  8     2fc8010001000000
08    CNTO  8     7191010001000000
09    AIDT  12    050064320000000000000000
10    PKID  4     5aaa0000
11    PKID  4     5caa0000
12    PKID  4     5daa0000
13    ACBS  16    02800000fa004d010000280001000000
14    SNAM  8     1300000000aa0000
15    RNAM  4     c7230200
16    CNAM  4     6b3e0200
17    DATA  33    09644540091309400909090909096426
18    HCLR  4     4b321900
19    FGGS  200   00...00（全 200 B ゼロ）
20    FGGA  120   00...00（全 120 B ゼロ）
21    FGTS  200   00...00（全 200 B ゼロ）
22    FNAM  2     545b
```

- 内容の読み: `EDID=Maiqtheliar`、`FULL=M'aiq the Liar`、`MODL` は beast 用 `SkeletonBeast.NIF`、`ACBS` flags `0x8002`（bit0 Female なし / bit1 Essential / bit15）、Level=40（`0x0028`）、BaseSpell=250、Fatigue=333、`AIDT` は agg=5 / confidence=0 / energy=100 / responsibility=50、`RNAM=0x000223C7`（Khajiit）、`FNAM=0x5B54`（23380 = Khajiit の最多値）。 [部分確定]
- 集計との一致確認: M'aiq の 18 種（ACBS / AIDT / CNAM / CNTO / DATA / EDID / FGGA / FGGS / FGTS / FNAM / FULL / HCLR / MODB / MODL / PKID / RNAM / SCRI / SNAM）はすべて sample 集計表に存在し、sample 回数は M'aiq の per-tag 回数（CNTO 4、PKID 3、他 1）・full 回数を下回らない。sample から M'aiq を引いた残余も再計算でき、差は M'aiq の寄与と完全一致（例: CNTO full 17152 / sample 2051 / M'aiq 4 / 残 2047、PKID full 10467 / sample 1242 / M'aiq 3 / 残 1239、SCRI full 1089 / sample 136 / M'aiq 1 / 残 135）。 [部分確定]
- M'aiq が持たない 7 種（HNAM / LNAM / ENAM / SPLO / ZNAM / INAM / KFFZ）は彼のレコードに 0 回。手列挙の合計 23 個 = 18 種の内訳「他 16 種×1 + CNTO 4 + PKID 3」= 23 で、集計表の M'aiq 寄与合計と一致。 [部分確定]

### 2. サブレコード 0 件の NPC_ の有無 [部分確定]

```text
母集団       n     zero 件  最小サブレコード数  最大サブレコード数
NPC_ full    2482  0        13                  94
NPC_ sample  300   0        14                  49
ACHR full    2190  0        2                   5
ACHR sample  300   0        2                   5
```

- NPC_ にサブレコード 0 件のレコードは **0 件**（sample も 0 件）。除外規則は不要。最小でも `EDID` / `ACBS` / `DATA` 等を含む（full 最小 13 個）。 [部分確定]
- 同様に ACHR も 0 件なし（最小は NAME+DATA の 2 個）。 [部分確定]

## 停止条件判定

- **未知種別 0 種 < 20 種 → 不発火（停止せず全項目を完了）**。参照仕様に無い未知タグは 0 種（NPC_ 25 種・ACHR 11 種すべて既知タグ）。仮に「未知 = 現行未読タグ」と広く取っても NPC_ 6 種 + ACHR 8 種（重複なし）で 20 種以下。 [部分確定]
- パース停止条件（展開長不一致 / サブレコード切り出し異常 / GRUP 破損）もすべて 0 件。 [部分確定]

## 未確認

- ACHR の `XRGD` は実測 476 / 504 / 616 B だが、UESP ACHR ページは「28 byte structure Ragdoll Data」と記載しており食い違う。サイズ分布のみ実測で、内部構造は未解析。 [部分確定]
- `XPCI`（4B）・`XLOD`（12B）の ACHR 上の意味は UESP REFR でも unknown 扱いで、用途は未確認。
- `MODL` / `MODB` / `FGGS` / `FGGA` / `FGTS` / `KFFZ` / 複数 `SNAM` を原版 EXE のどの描画・AI・会話経路が消費するかは本レーンでは追っていない（現行パーサの未読と、既存 `docs/evidence/esm_diff/INDEX.md` の未実装バックログ記載までを確認）。 [部分確定]
- タグの存在確認・全数は `Oblivion.esm` のみ。DLC / 追加プラグインの NPC_ / ACHR は未走査。
- ACBS flags のビット意味は UESP ページ（`https://en.m.uesp.net/wiki/Oblivion_Mod:Mod_File_Format/NPC`、取得）に依拠し、bit0=0x1 Female はコード（`esm_reader.h:271`）とも一致。bit1=0x2 Essential はデータ側（UrielSeptim/Baurus/Martin/Jauffre の既知必須 NPC が 0x2 を持つ）で裏取りしたが、EXE 命令での検証は未実施。
- sample の 3 層（pop 1/1/4）は割当 0 で sample に含まれない（全数集計には含まれる）。sample 比率と full 比率の差はこの比例抽出に由来する。

## 次

- 描画側の未読フィールド（NPC_: MODL/MODB/FGGS/FGGA/FGTS/KFFZ、ACHR: XESP/XMRC/XHRS/FULL/XRGD）をチケット化し、既存バックログ（`docs/evidence/esm_diff/INDEX.md` の `#284` / `NPC_` / `ACHR` 行）と突き合わせる。
- SNAM の rank バイト・3 B フラグ・複数 faction の保持拡張を検討（現行 `NPCData::factionID` は先頭 FormID のみ: `esm_reader.h:277`）。
- 必要なら ACHR の XRGD 実サイズと UESP 28B 記載の食い違いを原版 EXE / 他資料で裁定する。
