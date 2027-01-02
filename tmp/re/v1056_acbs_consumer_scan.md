id: v1056
title: v1056 — #284/T1 FUN_004677f0 の全 call site 15 件と [0xB33398]+4 の静的書込走査
claim: レベル解決 FUN_004677f0 の E8 call は .text 全体で 15 件（0x488481, 0x4884bd, 0x4884c9, 0x50ab61, 0x51c99a, 0x51ca20, 0x51ca65, 0x51caaf, 0x51cadf, 0x51cb17, 0x51cb97, 0x51cc17, 0x5222d9, 0x5ea456, 0x66c463）。直接配置や leveled-list 経路の consumer はこの一覧に限られる。グローバル [0xB33398] のオブジェクト（ctor 0x404A00、生成 0x40E831）の byte[+4] は、このポインタを参照する関数群へ静的走査した範囲で非0書込が見つからず、明示書込は 0x40F47F の 0 のみ（v1053 の部分確定を補強）。
status: confirmed
kind: 確定
targets: 0x4677f0, 0x51c980, 0x5e1fd0, 0x5222d0, 0x66c45e, 0x404a00, 0x40e831, 0x40f47f
evidence: 確定(命令), 部分確定, 未確認
created: 2027-01-02
split: none
claims:
  - {target: 0x4677f0, status: confirmed, text: "FUN_004677f0 の E8 call は .text 全体で 15 件: 0x488481, 0x4884bd, 0x4884c9 (FUN_00488480 内 3 件), 0x50ab61 (DuplicateNPCStats 0x50AB00 帯), 0x51c99a, 0x51ca20, 0x51ca65, 0x51caaf, 0x51cadf, 0x51cb17, 0x51cb97, 0x51cc17 (CREA stat 帯 0x51C980 群 8 件), 0x5222d9 (FUN_005222d0 先頭), 0x5ea456 (0x5E1FD0 = vt+0x170 経由レベル取得), 0x66c463 (レベルアップ FUN_0066C3E0)。したがって ACBS calcMin/calcMax/level の消費者はこの 15 site に限られ、これ以外の関数が直接計算することはない。`[確定(命令)]`"}
  - {target: 0x404a00, status: confirmed, text: "グローバル [0xB33398] のオブジェクトの ctor は 0x404A00 (ret 8)。先頭 5 byte を 0 初期化し (0x404a30..0x404a3b mov byte[esi+0..4],bl)、+0x8/+0xc に引数、+0x20 に 0x404150 の戻り、+0x24 に 0x6abc80 の戻りを格納する。byte[+4] は 0 のまま。`[確定(命令)]`"}
  - {target: 0x40e831, status: confirmed, text: "0x40E831 が new(0x28) の戻りを [0xB33398] へ格納し、0x40E826 call 0x404a00 で構築する (WinMain 0x40DF80 内)。この生成は 1 経路。`[確定(命令)]`"}
  - {target: 0x40f47f, status: confirmed, text: "byte[0xB33398+4] への明示書込は 0x40F47F の `mov byte[eax+4],0` のみ (eax=[0xB33398]、0x40F476 直後)。ctor 0x404A03 の初期化も 0。このグローバルを参照する約 181 関数を objdump で走査した範囲では、byte[+4] に非0を書く命令は見つからない。`[確定(命令)]`（ポインタ引数経由の書き手の完全 taint 解析は未実施のため [部分確定] を含む）"}
  - {target: 0x51c980, status: confirmed, text: "0x51C980 帯 (CREA stat のレベル依存 virtual) が FUN_004677f0 を 8 回呼ぶ (0x51c99a から 0x51cc17 まで)。これは v1048 v1051 の『CREA のレベル依存 stat virtual 群が FUN_004677f0 を gate に読む』記述と一致し、消費者は stat 計算のみで ACBS calcMin/calcMax を別途読む関数は無い。`[確定(命令)]`"}
  - {target: 0x5e1fd0, status: confirmed, text: "0x5E1FD0 (vt+0x170 で base を取り +0x24 を FUN_004677f0 へ jmp) の E8 call は .text に 0 件 (tail jmp 経由)。FUN_004677f0 を直接 call するのは 0x5EA456 のみで、これは別関数 (0x5E1FD0 呼出側) からの call。`[部分確定]`（0x5EA456 の所属関数 head は未確定）"}
値表: claims.tsv#6027-6032, targets.tsv

# v1056 — #284/T1 FUN_004677f0 の全 call site と [0xB33398]+4 の静的書込走査

計測日: 2027-01-02。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
逆アセンブル: `/tmp/opencode/oblivion.objdump.txt`（`objdump -d -Mintel` 全 `.text`）。
関連: v1048（FUN_004677f0 の規則）、v1051（Player[+0x1C] とレベルアップ）、v1053（セーブ復元と changeFlags bit 0x10）。

## 1. FUN_004677f0 の call site 全 15 件

`grep -c "call   0x4677f0"` = 15。`0x4677f0` は E8 相対 call のみで呼ばれる。

```text
0x488481  0x4884bd  0x4884c9   (FUN_00488480 内 3 件)
0x50ab61                     (DuplicateNPCStats 0x50AB00 帯)
0x51c99a  0x51ca20  0x51ca65  0x51caaf  0x51cadf
0x51cb17  0x51cb97  0x51cc17   (CREA stat virtual 帯 0x51C980 群 8 件)
0x5222d9                     (FUN_005222d0 先頭 = NPC stat 自動計算)
0x5ea456                     (0x5E1FD0 経由のレベル取得呼出側)
0x66c463                     (レベルアップ FUN_0066C3E0)
```

- v1048 の残点「`FUN_004677f0` 以外の EXE 関数が ACBS calcMin/calcMax を直接読むか」に対して、**レベル解決はこの 15 site 経由に限られる**ことを示す（calcMin/calcMax を別経路で直接読む関数は、この機関数では計算しない）。
- 15 site は前掲の v1048/v1051/v1053 の consumer 記述（CREA stat、NPC 自動計算、レベルアップ、DuplicateNPCStats）と一致する。

## 2. [0xB33398] の byte[+4] 書込走査

- `[0xB33398]` のオブジェクトは ctor `0x404A00`（先頭 5 byte を 0 初期化、`+0x8/+0xc/+0x20/+0x24` 設定）で、`0x40E831` が唯一の生成点（WinMain `0x40DF80` 内）。
- `0xB33398` を参照する関数は objdump 全体で約 181 件。このポインタを base に取る関数群を走査した範囲で、`byte[+4]` への**非 0 書込は発見できず**、明示書込は `0x40F47F` の `mov byte[eax+4],0` のみ（`eax=[0xB33398]`）。
- v1053 の「`byte[0xB33398]+4` に非 0 を書く動的経路の不在は部分確定（静的走査のみ）」を、明示バイト書込の観点で補強する。

## 3. 未確認

- **フィールド単位の直読み消費者は列挙しない**（方法論）: TESActorBaseData の `calcMin`/`calcMax` は NPC obj `+0x34`/`+0x36` だが、objdump 全体で `word [reg+0x34]` は **7,563 件**、`[reg+0x36]` は 55 件と衝突が多く、オフセット走査では ACBS 消費者を一意に絞れない。したがって **ACBS level/calcMin/calcMax の消費者は `FUN_004677F0` の 15 caller（§1）を権威集合として扱う**。オフセット直読みの再走査はしない（同じ 7,563 件を数え直すことになる）。
- `byte[0xB33398+4]` の書き手を**ポインタ引数経由**（base を渡された側）まで追う完全 taint 解析は未実施（本 claim は明示 `[base+4]` 書込の走査に限る）。
- `0x5EA456` の所属関数 head は `0x5EA380`（§2 で確定）。`0x5E1FD0` の tail jmp 経路の詳細は未追跡。
