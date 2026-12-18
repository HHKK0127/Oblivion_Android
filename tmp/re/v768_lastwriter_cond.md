id: v768
title: v768 — `592755`（`+0x54` 書込み）の条件性 と base 同一性（parallax x vs layout x）
claim: 判定語: [確定(アドレス)] / [部分確定] / [推測]。アドレスは 6 桁。
status: confirmed
kind: 確定
targets: 0x576670, 0x576a30, 0x4a1780, 0x574200, 0xa3fc04, 0xa7e38c, 0x58e870, 0x57E7C0, 0x592784, 0x70AF00, 0x401f00, 0x578c10
evidence: 部分確定, 推測
created: 2026-12-09
split: none
claims:
  - {target: 0x54, status: hypothesis, text: "# v768 — `592755`（`+0x54` 書込み）の条件性 と base 同一性（parallax x vs layout x）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。先頭で再確認済み。"}
  - {target: 0x574200, status: hypothesis, text: "- 手段: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv` 実読。命令は objdump を正、関数境界は zword 索引で補助確認（`0x574200 = 574200..5744e0`、`0x576670` は zword 単独関数解決に失敗＝objdump を正とした）。"}
  - {target: 0x5926a4, status: hypothesis, text: "`0x5926a4`〜`0x5926bc` に 2 つの条件分岐があり、両方が「0」のときだけ `592755` を含むブロック（Path A）へ落ちる:"}
  - {target: 0x17, status: hypothesis, text: "5926a4: 38 5c 24 17        cmp    BYTE PTR [esp+0x17],bl     ; bl=0"}
  - {target: 0x592784, status: hypothesis, text: "5926a8: 0f 85 d6 00 00 00  jne    0x592784                   ; [esp+0x17]!=0 → Path B"}
  - {target: 0x576a30, status: hypothesis, text: "5926ae: e8 7d 43 fe ff     call   0x576a30"}
  - {target: 0x14, status: hypothesis, text: "5926b3: 38 58 14           cmp    BYTE PTR [eax+0x14],bl"}
  - {target: 0x592784, status: hypothesis, text: "5926b6: 0f 85 c8 00 00 00  jne    0x592784                   ; [[0x576a30()]+0x14]!=0 → Path B"}
  - {target: 0xdc, status: hypothesis, text: "5926bc: 68 dc 00 00 00     push   0xdc                       ; ← Path A 開始"}
  - {target: 0x54, status: hypothesis, text: "592755: 89 4f 54           mov    DWORD PTR [edi+0x54],ecx  ; ← 本命"}
  - {target: 0x17, status: hypothesis, text: "- **条件式** = `[esp+0x17] == 0 && [[0x576a30()]+0x14] == 0`。`[esp+0x17]` は `5924ab` で 1、`5924b7` で 0 に設定される（`5924a3` `fcomp [0xa2faa8]` / `5924b2` `test ah,0x41` の結果）。`0x576a30()` は単一生成器（`0xb3a6bc` を返す）、`+0x14` はその byte flag。`[確定(アドレス)]`"}
  - {target: 0x5926e3, status: hypothesis, text: "- **Path A 内部は直線**: `5926bc`〜`592755` に `592755` を飛ばす `jcc` は無い。唯一の分岐は `5926d7: 74 0a je 0x5926e3`（malloc NULL チェック）で、`0x5926e3` の `xor eax,eax` は `0x5926e5` に合流する。よって書込み命令自体は直線、条件はブロック入口のみ。`[確定(アドレス)]`"}
  - {target: 0x54, status: hypothesis, text: "- **Path B（`592784`〜`592930`）に `+0x54` の store は無い**。Path B は `0x5927ad` で `[esi+0x24]` に別 NiNode を入れ、`0x5928a4` で `0x578c10` を呼び、`592930` で `592933` に合流する。この区間（objdump 行 583323〜583430）に `mov [reg+0x54],..` は現れない。`[確定(アドレス)]`"}
  - {target: 0x576670, status: hypothesis, text: "### 2. `edi` の出所: `592719` `mov edi,eax` = `0x576670` の戻り = 別生成オブジェクト"}
  - {target: 0x576670, status: hypothesis, text: "592714: e8 57 3f fe ff     call   0x576670"}
  - {target: 0x54, status: hypothesis, text: "592755: 89 4f 54           mov    DWORD PTR [edi+0x54],ecx"}
  - {target: 0x576670, status: hypothesis, text: "`0x576670` の戻りは `ebp`（`576a02: 8b c5 mov eax,ebp` / `576a12: 5d pop ebp`）。`ebp` は `5767c9: 8b e8 mov ebp,eax` で `0x574200` の戻りが入り、以後再代入なし（区間内の `ebp` 出現は `5766fc`/`576701`/`576740`（別用途）と `5767db`/`5767e6`/`5767f8`/`57696d`/`5769cf`/`576a02` のみ）。`[確定(アドレス)]`"}
  - {target: 0x574200, status: hypothesis, text: "`0x574200` の末尾:"}
  - {target: 0xd0, status: hypothesis, text: "57444e: 68 d0 00 00 00     push   0xd0"}
  - {target: 0x401f00, status: hypothesis, text: "574457: e8 a4 da e8 ff     call   0x401f00          ; new(0xD0)"}
  - {target: 0x4a1780, status: hypothesis, text: "574493: e8 e8 d2 f2 ff     call   0x4a1780          ; ctor(this=ecx) → eax=this"}
  - {target: 0x707610, status: hypothesis, text: "5744b7: e8 54 31 19 00     call   0x707610"}
  - {target: 0x8, status: hypothesis, text: "5744d1: c2 08 00           ret    0x8"}
  - {target: 0x4a1780, status: hypothesis, text: "`0x4a1780` は in-place ctor で、vtable を書く:"}
  - {target: 0xa3fc04, status: hypothesis, text: "4a17d3: c7 06 04 fc a3 00  mov    DWORD PTR [esi],0xa3fc04"}
  - {target: 0x574200, status: hypothesis, text: "→ **`edi` = `0x574200` が `malloc(0xD0)` 上に `0x4a1780` で構築したオブジェクト。クラス = vtable `0xa3fc04`。** `[確定(アドレス)]`"}
  - {target: 0x1c, status: hypothesis, text: "### 3. parallax の対象 = `[[menu+0x1c]+0x24]` = render の `[tile+0x24]`（= オブジェクト C）"}
  - {target: 0x57E7C0, status: hypothesis, text: "parallax `0x57E7C0`（`esi` = 呼出元 FUN_5821F0 の this）:"}
  - {target: 0x1c, status: hypothesis, text: "57e93d: 8b 46 1c           mov    eax,DWORD PTR [esi+0x1c]   ; = tile"}
  - {target: 0x24, status: hypothesis, text: "57e944: 8b 40 24           mov    eax,DWORD PTR [eax+0x24]   ; = [tile+0x24]"}
  - {target: 0x54, status: hypothesis, text: "57e953: 83 c0 54           add    eax,0x54"}
  - {target: 0x24, status: hypothesis, text: "57e956: 89 08              mov    DWORD PTR [eax],ecx        ; [tile+0x24]+0x54 ← x"}
  - {target: 0x1c, status: hypothesis, text: "呼出元 FUN_5821F0（`esi` = this）は同じ `[esi+0x1c]` を render へ渡す:"}
  - {target: 0x1c, status: hypothesis, text: "5822dd: 8b 4e 1c           mov    ecx,DWORD PTR [esi+0x1c]"}
  - {target: 0x58e870, status: hypothesis, text: "5822e0: e8 8b c5 00 00     call   0x58e870          ; render dispatch（同一 [menu+0x1c]）"}
  - {target: 0x57e7c0, status: hypothesis, text: "582360: e8 5b c4 ff ff     call   0x57e7c0          ; parallax 更新"}
  - {target: 0x58E870, status: hypothesis, text: "`0x58E870` は `ecx=esi`（= this = `[menu+0x1c]`）で slot2 を呼ぶ:"}
  - {target: 0x8, status: hypothesis, text: "58e93c: 8b 42 08           mov    eax,DWORD PTR [edx+0x8]"}
  - {target: 0x1c, status: hypothesis, text: "58e941: ff d0              call   eax               ; render(this=[menu+0x1c])"}
  - {target: 0x592390, status: hypothesis, text: "render `0x592390`（`esi` = this = `[menu+0x1c]`）は `[esi+0x24]` に新 NiNode を格納する:"}
  - {target: 0xdc, status: hypothesis, text: "5926bc: 68 dc 00 00 00     push   0xdc"}
  - {target: 0x401f00, status: hypothesis, text: "5926c1: e8 3a f8 e6 ff     call   0x401f00"}
  - {target: 0x70b780, status: hypothesis, text: "5926dc: e8 9f 90 17 00     call   0x70b780          ; NiNode ctor（vtable 0xa7e38c）"}
  - {target: 0x24, status: hypothesis, text: "5926f3: 89 46 24           mov    DWORD PTR [esi+0x24],eax"}
  - {target: 0x1c, status: hypothesis, text: "→ **parallax の対象 = `[[menu+0x1c]+0x24]` = render の `[esi+0x24]` = オブジェクト C（新 NiNode、vtable `0xa7e38c`）。両者は同一フィールド。** `[確定(アドレス)]`"}
  - {target: 0x54, status: hypothesis, text: "### 4. render の `+0x54`（`edi`）と parallax の `+0x54`（C）は別オブジェクト"}
  - {target: 0x24, status: hypothesis, text: "592772: 8b 4e 24           mov    ecx,DWORD PTR [esi+0x24]  ; this = C"}
  - {target: 0x84, status: hypothesis, text: "592777: 8b 82 84 00 00 00  mov    eax,DWORD PTR [edx+0x84]"}
  - {target: 0x84, status: hypothesis, text: "59277d: ff d0              call   eax                ; C->vt[0x84](edi,0) = AttachChild(C,edi)"}
  - {target: 0xa7e38c, status: hypothesis, text: "- `0xa7e38c+0x84 = 0xa7e410 = 0x70AF00 = NiNode::AttachChild(NiAVObject*,bool)`（v738 で生バイト同定済み。`0x7074b0` で `child->parent = this`）。→ **`edi` は C の子。** `[確定(アドレス)]`"}
  - {target: 0xdc, status: hypothesis, text: "- C = `malloc(0xdc)` + ctor `0x70b780`（vtable `0xa7e38c`）。`edi` = `malloc(0xd0)` + ctor `0x4a1780`（vtable `0xa3fc04`）。**サイズも vtable も別。同一実体ではあり得ない。** `[確定(アドレス)]`"}
  - {target: 0x24, status: hypothesis, text: "- render 内で `[esi+0x24]`（= C）への `+0x54` store は **無い**。`[esi+0x24]` の出現は `5926f3`(write)/`5927ad`(write)/`592772`(read)/`5929a0`/`5929ce`/`5929df`/`5929e7`/`592a14`/`592a24`/`592a38`(read) のみで、いずれも `+0x54` を伴わない。render が C に書くのは `+0x18`（可視 flag、`5929d3 or WORD [eax+0x18],di` / `5929d9 and ...0xfffe`）だけ。→ **parallax が書く C の `+0x54` を render は上書きしない。** `[確定(アドレス)]`"}
  - {target: 0x54, status: hypothesis, text: "**`592755` の `+0x54` 書込みは条件分岐（両 flag 0 の Path A）の下にあり、かつ書き込み先は layout 子ノード `edi`（vtable `0xa3fc04`）であって parallax 側の `[tile+0x24]`（NiNode C、vtable `0xa7e38c`）とは別オブジェクト → 両方生きる → D6 は `parallax_x_` を残す。** `[確定(アドレス)]`"}
  - {target: 0x17, status: hypothesis, text: "| `592755` は 無条件 / 条件付き | **条件付き**。条件式 `[esp+0x17]==0 && [[0x576a30()]+0x14]==0`（`5926a8` / `5926b6` の 2 つの `jne 0x592784`）。Path A 内部は直線で `592755` を飛ばす分岐なし | `[確定(アドレス)]` |"}
  - {target: 0x24, status: hypothesis, text: "| base 同一性 | **別オブジェクト**。parallax = C（render の `[tile+0x24]`、NiNode）の `+0x54` / render = `edi`（`0x576670` 戻り = `0x574200`→`0x4a1780`、vtable `0xa3fc04`）の `+0x54`。C の子 = `edi`（AttachChild）なので同一 struct.field ではない | `[確定(アドレス)]` |"}
  - {target: 0x54, status: hypothesis, text: "| D6 `parallax_x_` 採否 | **残す**（別スロット AND 条件付き。render は C の `+0x54` を書かないので競合なし） | `[確定(アドレス)]` |"}
  - {target: 0x17, status: hypothesis, text: "- 陰性入力 = `[esp+0x17]!=0` または `[[0x576a30()]+0x14]!=0`。このとき `5926a8` / `5926b6` の `jne 0x592784` が成立し、Path B（`592784`〜`592930`）へ落ちて `592933` に合流する。Path B は `592755` を通らない。"}
  - {target: 0x54, status: hypothesis, text: "- Path B 区間（`592784`〜`592930`）に `+0x54` の store が 0 件であることは、`[esi+0x24]` 系の store（`5927ad`）と `5928a4` の `0x578c10` 呼出の有無で確認した（区間に `mov [reg+0x54],..` が現れない）。"}
  - {target: 0x24, status: hypothesis, text: "- 「別オブジェクト」側の陰性: もし C = `edi` なら `592772` の `mov ecx,[esi+0x24]`（this=C）と `592740` の `push edi`（child=edi）が同一ポインタの自己 Attach になり、`0x70AF00` の `child->parent = this` が自分自身を親にする。C(`0xdc`/`0xa7e38c`) と `edi`(`0xd0`/`0xa3fc04`) のサイズ・vtable 相違がこれを否定する。"}
  - {target: 0x1c, status: hypothesis, text: "- 位相をまたぐ同一 tile 前提: FUN_5821F0 内では parallax（`582360`）と render dispatch（`5822e0`）が同一 `[menu+0x1c]` を指すが、`5822e0` は state==1 枝（`582256 jne 0x582317`）、`582360` は state 2/5 枝で **排他**。R（`58fba0` @`579f39`）経由の render が同じ tile インスタンスに当たるか、また `[menu+0x1c]` が R の木（`[menu+0x68]` 根）に含まれるかは未確認。したがって「parallax の C = render の C」は同一フィールドとして `[確定(アドレス)]`、インスタンス同一としては `[部分確定]`。"}
  - {target: 0x17, status: hypothesis, text: "- Path A / Path B の意味（wrap 有無か text 有無か）。`[esp+0x17]` の元 trait `0xFD8`（`5924a3 fcomp [0xa2faa8]`）と `[0x576a30()+0x14]` byte の名称は未確定。"}
  - {target: 0x58e870, status: hypothesis, text: "- render の他経路（`0x58e870` など）が C（`tile+0x24`）の `+0x54` を書くか。本便では `0x58e870` が C に書くのは `+0x18` flag（`58e9d1`/`58e9d8`）のみと読んだ。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- v763: `0x57E7C0`（更新）は render より前。`+0x54` writer 2 件（`57E956` 入力 x / `592755` layout）。両者「同一オブジェクトの同一欄」を `[部分確定]`（依頼条件）とした。"}
  - {target: 0x54, status: hypothesis, text: "- v739: `592755` = `edi+0x54` ← trait `0xFAD`（x）／`59276F` = `edi+0x5c` ← `fchs(0xFAC)`。"}
  - {target: 0x24, status: hypothesis, text: "- v738: `[tile+0x24]` = NiNode（vtable `0xa7e38c`、`.?AVNiNode@@`）、`vtable+0x84` = `0x70AF00` = AttachChild。"}
  - {target: 0x576670, status: hypothesis, text: "- v735: `0x576670` = layout、`+0x54/58/5c` = NiTransform translate。"}
  - {target: 0x17, status: hypothesis, text: "- **本便: `592755` は条件分岐（`[esp+0x17]==0 && [[0x576a30()]+0x14]==0`）の下、Path A 内部は直線。parallax の対象は render の `[tile+0x24]`（NiNode C）の `+0x54`、render の書込み先は layout 子 `edi`（`0x576670` 戻り = `0x574200`→`0x4a1780`、vtable `0xa3fc04`）の `+0x54` で、両者は別オブジェクト（C の子が `edi`）。→ D6 は `parallax_x_` を残す。v763 の「同一欄・layout 勝ち」を否定。**"}
  - {target: 0x592390, status: hypothesis, text: "- 再生成: `/mnt/d/re/objdump_text.txt`、索引 `/mnt/d/re/addr_index.tsv`（`0x592390`→583016 / `0x592755`→583310 / `0x57e7c0`→555978 / `0x58e870`→577926 / `0x576670`→544309 / `0x574200`→541222 / `0x4a1780`→234173 / `0x5821f0`→560895）。"}
値表: claims.tsv#42344-42412, targets.tsv

# v768 — `592755`（`+0x54` 書込み）の条件性 と base 同一性（parallax x vs layout x）

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。先頭で再確認済み。
- 手段: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv` 実読。命令は objdump を正、関数境界は zword 索引で補助確認（`0x574200 = 574200..5744e0`、`0x576670` は zword 単独関数解決に失敗＝objdump を正とした）。
- 判定語: `[確定(アドレス)]` / `[部分確定]` / `[推測]`。アドレスは 6 桁。

---

## 事実

### 1. `592755` は条件分岐の下にある（Path A ブロック内で直線）

`0x5926a4`〜`0x5926bc` に 2 つの条件分岐があり、両方が「0」のときだけ `592755` を含むブロック（Path A）へ落ちる:

```
5926a4: 38 5c 24 17        cmp    BYTE PTR [esp+0x17],bl     ; bl=0
5926a8: 0f 85 d6 00 00 00  jne    0x592784                   ; [esp+0x17]!=0 → Path B
5926ae: e8 7d 43 fe ff     call   0x576a30
5926b3: 38 58 14           cmp    BYTE PTR [eax+0x14],bl
5926b6: 0f 85 c8 00 00 00  jne    0x592784                   ; [[0x576a30()]+0x14]!=0 → Path B
5926bc: 68 dc 00 00 00     push   0xdc                       ; ← Path A 開始
...
592755: 89 4f 54           mov    DWORD PTR [edi+0x54],ecx  ; ← 本命
```

- **条件式** = `[esp+0x17] == 0 && [[0x576a30()]+0x14] == 0`。`[esp+0x17]` は `5924ab` で 1、`5924b7` で 0 に設定される（`5924a3` `fcomp [0xa2faa8]` / `5924b2` `test ah,0x41` の結果）。`0x576a30()` は単一生成器（`0xb3a6bc` を返す）、`+0x14` はその byte flag。`[確定(アドレス)]`
- **Path A 内部は直線**: `5926bc`〜`592755` に `592755` を飛ばす `jcc` は無い。唯一の分岐は `5926d7: 74 0a je 0x5926e3`（malloc NULL チェック）で、`0x5926e3` の `xor eax,eax` は `0x5926e5` に合流する。よって書込み命令自体は直線、条件はブロック入口のみ。`[確定(アドレス)]`
- **Path B（`592784`〜`592930`）に `+0x54` の store は無い**。Path B は `0x5927ad` で `[esi+0x24]` に別 NiNode を入れ、`0x5928a4` で `0x578c10` を呼び、`592930` で `592933` に合流する。この区間（objdump 行 583323〜583430）に `mov [reg+0x54],..` は現れない。`[確定(アドレス)]`

### 2. `edi` の出所: `592719` `mov edi,eax` = `0x576670` の戻り = 別生成オブジェクト

```
592714: e8 57 3f fe ff     call   0x576670
592719: 8b f8              mov    edi,eax
592755: 89 4f 54           mov    DWORD PTR [edi+0x54],ecx
```

`0x576670` の戻りは `ebp`（`576a02: 8b c5 mov eax,ebp` / `576a12: 5d pop ebp`）。`ebp` は `5767c9: 8b e8 mov ebp,eax` で `0x574200` の戻りが入り、以後再代入なし（区間内の `ebp` 出現は `5766fc`/`576701`/`576740`（別用途）と `5767db`/`5767e6`/`5767f8`/`57696d`/`5769cf`/`576a02` のみ）。`[確定(アドレス)]`

`0x574200` の末尾:

```
57444e: 68 d0 00 00 00     push   0xd0
574457: e8 a4 da e8 ff     call   0x401f00          ; new(0xD0)
574491: 8b c8              mov    ecx,eax
574493: e8 e8 d2 f2 ff     call   0x4a1780          ; ctor(this=ecx) → eax=this
574498: 8b f0              mov    esi,eax
5744b7: e8 54 31 19 00     call   0x707610
5744bc: 8b c6              mov    eax,esi           ; ← 戻り = 新オブジェクト
5744d1: c2 08 00           ret    0x8
```

`0x4a1780` は in-place ctor で、vtable を書く:

```
4a17d3: c7 06 04 fc a3 00  mov    DWORD PTR [esi],0xa3fc04
```

→ **`edi` = `0x574200` が `malloc(0xD0)` 上に `0x4a1780` で構築したオブジェクト。クラス = vtable `0xa3fc04`。** `[確定(アドレス)]`

### 3. parallax の対象 = `[[menu+0x1c]+0x24]` = render の `[tile+0x24]`（= オブジェクト C）

parallax `0x57E7C0`（`esi` = 呼出元 FUN_5821F0 の this）:

```
57e93d: 8b 46 1c           mov    eax,DWORD PTR [esi+0x1c]   ; = tile
57e944: 8b 40 24           mov    eax,DWORD PTR [eax+0x24]   ; = [tile+0x24]
57e953: 83 c0 54           add    eax,0x54
57e956: 89 08              mov    DWORD PTR [eax],ecx        ; [tile+0x24]+0x54 ← x
```

呼出元 FUN_5821F0（`esi` = this）は同じ `[esi+0x1c]` を render へ渡す:

```
5822dd: 8b 4e 1c           mov    ecx,DWORD PTR [esi+0x1c]
5822e0: e8 8b c5 00 00     call   0x58e870          ; render dispatch（同一 [menu+0x1c]）
...
58235e: 8b ce              mov    ecx,esi
582360: e8 5b c4 ff ff     call   0x57e7c0          ; parallax 更新
```

`0x58E870` は `ecx=esi`（= this = `[menu+0x1c]`）で slot2 を呼ぶ:

```
58e93a: 8b 16              mov    edx,DWORD PTR [esi]
58e93c: 8b 42 08           mov    eax,DWORD PTR [edx+0x8]
58e93f: 8b ce              mov    ecx,esi
58e941: ff d0              call   eax               ; render(this=[menu+0x1c])
```

render `0x592390`（`esi` = this = `[menu+0x1c]`）は `[esi+0x24]` に新 NiNode を格納する:

```
5926bc: 68 dc 00 00 00     push   0xdc
5926c1: e8 3a f8 e6 ff     call   0x401f00
5926dc: e8 9f 90 17 00     call   0x70b780          ; NiNode ctor（vtable 0xa7e38c）
5926f3: 89 46 24           mov    DWORD PTR [esi+0x24],eax
```

→ **parallax の対象 = `[[menu+0x1c]+0x24]` = render の `[esi+0x24]` = オブジェクト C（新 NiNode、vtable `0xa7e38c`）。両者は同一フィールド。** `[確定(アドレス)]`

### 4. render の `+0x54`（`edi`）と parallax の `+0x54`（C）は別オブジェクト

render は layout 子ノード `edi` を C の **子** として attach する:

```
59273f: 53                 push   ebx                ; arg2 = 0
592740: 57                 push   edi                ; arg1 = edi
592772: 8b 4e 24           mov    ecx,DWORD PTR [esi+0x24]  ; this = C
592775: 8b 11              mov    edx,DWORD PTR [ecx]
592777: 8b 82 84 00 00 00  mov    eax,DWORD PTR [edx+0x84]
59277d: ff d0              call   eax                ; C->vt[0x84](edi,0) = AttachChild(C,edi)
```

- `0xa7e38c+0x84 = 0xa7e410 = 0x70AF00 = NiNode::AttachChild(NiAVObject*,bool)`（v738 で生バイト同定済み。`0x7074b0` で `child->parent = this`）。→ **`edi` は C の子。** `[確定(アドレス)]`
- C = `malloc(0xdc)` + ctor `0x70b780`（vtable `0xa7e38c`）。`edi` = `malloc(0xd0)` + ctor `0x4a1780`（vtable `0xa3fc04`）。**サイズも vtable も別。同一実体ではあり得ない。** `[確定(アドレス)]`
- render 内で `[esi+0x24]`（= C）への `+0x54` store は **無い**。`[esi+0x24]` の出現は `5926f3`(write)/`5927ad`(write)/`592772`(read)/`5929a0`/`5929ce`/`5929df`/`5929e7`/`592a14`/`592a24`/`592a38`(read) のみで、いずれも `+0x54` を伴わない。render が C に書くのは `+0x18`（可視 flag、`5929d3 or WORD [eax+0x18],di` / `5929d9 and ...0xfffe`）だけ。→ **parallax が書く C の `+0x54` を render は上書きしない。** `[確定(アドレス)]`

---

## 判定

1 行断定:

**`592755` の `+0x54` 書込みは条件分岐（両 flag 0 の Path A）の下にあり、かつ書き込み先は layout 子ノード `edi`（vtable `0xa3fc04`）であって parallax 側の `[tile+0x24]`（NiNode C、vtable `0xa7e38c`）とは別オブジェクト → 両方生きる → D6 は `parallax_x_` を残す。** `[確定(アドレス)]`

| 問 | 答え | ラベル |
|---|---|---|
| `592755` は 無条件 / 条件付き | **条件付き**。条件式 `[esp+0x17]==0 && [[0x576a30()]+0x14]==0`（`5926a8` / `5926b6` の 2 つの `jne 0x592784`）。Path A 内部は直線で `592755` を飛ばす分岐なし | `[確定(アドレス)]` |
| base 同一性 | **別オブジェクト**。parallax = C（render の `[tile+0x24]`、NiNode）の `+0x54` / render = `edi`（`0x576670` 戻り = `0x574200`→`0x4a1780`、vtable `0xa3fc04`）の `+0x54`。C の子 = `edi`（AttachChild）なので同一 struct.field ではない | `[確定(アドレス)]` |
| D6 `parallax_x_` 採否 | **残す**（別スロット AND 条件付き。render は C の `+0x54` を書かないので競合なし） | `[確定(アドレス)]` |

- v763 の `[部分確定]`「両者は同一オブジェクトの同一欄」は **誤り**。parallax の対象は render の layout 子ではなく **render が作る親 NiNode（C）**。したがって v763 の「layout が parallax を上書きして勝つ」も成立しない（別フィールド）。`[確定(アドレス)]`

---

## 陰性対照

「無条件」なら `592755` を飛ばす分岐は無い。しかし計測器は **条件付き** を出す:

- 陰性入力 = `[esp+0x17]!=0` または `[[0x576a30()]+0x14]!=0`。このとき `5926a8` / `5926b6` の `jne 0x592784` が成立し、Path B（`592784`〜`592930`）へ落ちて `592933` に合流する。Path B は `592755` を通らない。
- 陽性入力 = 両方 0 → Path A（`5926bc`）へ落ち、`592755` を通る。
- Path B 区間（`592784`〜`592930`）に `+0x54` の store が 0 件であることは、`[esi+0x24]` 系の store（`5927ad`）と `5928a4` の `0x578c10` 呼出の有無で確認した（区間に `mov [reg+0x54],..` が現れない）。
- 「別オブジェクト」側の陰性: もし C = `edi` なら `592772` の `mov ecx,[esi+0x24]`（this=C）と `592740` の `push edi`（child=edi）が同一ポインタの自己 Attach になり、`0x70AF00` の `child->parent = this` が自分自身を親にする。C(`0xdc`/`0xa7e38c`) と `edi`(`0xd0`/`0xa3fc04`) のサイズ・vtable 相違がこれを否定する。

---

## 未確認

- 位相をまたぐ同一 tile 前提: FUN_5821F0 内では parallax（`582360`）と render dispatch（`5822e0`）が同一 `[menu+0x1c]` を指すが、`5822e0` は state==1 枝（`582256 jne 0x582317`）、`582360` は state 2/5 枝で **排他**。R（`58fba0` @`579f39`）経由の render が同じ tile インスタンスに当たるか、また `[menu+0x1c]` が R の木（`[menu+0x68]` 根）に含まれるかは未確認。したがって「parallax の C = render の C」は同一フィールドとして `[確定(アドレス)]`、インスタンス同一としては `[部分確定]`。
- Path A / Path B の意味（wrap 有無か text 有無か）。`[esp+0x17]` の元 trait `0xFD8`（`5924a3 fcomp [0xa2faa8]`）と `[0x576a30()+0x14]` byte の名称は未確定。
- render の他経路（`0x58e870` など）が C（`tile+0x24`）の `+0x54` を書くか。本便では `0x58e870` が C に書くのは `+0x18` flag（`58e9d1`/`58e9d8`）のみと読んだ。

---

## 来歴

- v763: `0x57E7C0`（更新）は render より前。`+0x54` writer 2 件（`57E956` 入力 x / `592755` layout）。両者「同一オブジェクトの同一欄」を `[部分確定]`（依頼条件）とした。
- v739: `592755` = `edi+0x54` ← trait `0xFAD`（x）／`59276F` = `edi+0x5c` ← `fchs(0xFAC)`。
- v738: `[tile+0x24]` = NiNode（vtable `0xa7e38c`、`.?AVNiNode@@`）、`vtable+0x84` = `0x70AF00` = AttachChild。
- v735: `0x576670` = layout、`+0x54/58/5c` = NiTransform translate。
- **本便: `592755` は条件分岐（`[esp+0x17]==0 && [[0x576a30()]+0x14]==0`）の下、Path A 内部は直線。parallax の対象は render の `[tile+0x24]`（NiNode C）の `+0x54`、render の書込み先は layout 子 `edi`（`0x576670` 戻り = `0x574200`→`0x4a1780`、vtable `0xa3fc04`）の `+0x54` で、両者は別オブジェクト（C の子が `edi`）。→ D6 は `parallax_x_` を残す。v763 の「同一欄・layout 勝ち」を否定。**
- 再生成: `/mnt/d/re/objdump_text.txt`、索引 `/mnt/d/re/addr_index.tsv`（`0x592390`→583016 / `0x592755`→583310 / `0x57e7c0`→555978 / `0x58e870`→577926 / `0x576670`→544309 / `0x574200`→541222 / `0x4a1780`→234173 / `0x5821f0`→560895）。
