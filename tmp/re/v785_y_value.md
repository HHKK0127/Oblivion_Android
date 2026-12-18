id: v785
title: v785 — `+0x58`（m_localTranslate.y）の供給元と `57e3f0`/`57e390`（±virtH/2）ヘルパの意味
claim: 判定語: [確定(アドレス)] / [部分確定] / [推測] / [未確定]。アドレスは 6 桁小文字。
status: confirmed
kind: 確定
targets: 0xFAB, 0xFAC, 0xa68fd0, 0xb3f9ac, 0x588bd0, 0x400000, 0x570000, 0x595000, 0xa30634, 0xa5a5f8, 0xa7e38c, 0xb06c4c
evidence: 部分確定, 推測, 未確定
created: 2026-12-18
split: none
claims:
  - {target: 0x58, status: hypothesis, text: "# v785 — `+0x58`（m_localTranslate.y）の供給元と `57e3f0`/`57e390`（±virtH/2）ヘルパの意味"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（本便頭で Windows 側 `Get-FileHash -Algorithm MD5` により再確認）。ImageBase `0x400000`。"}
  - {target: 0x54, status: hypothesis, text: "- 前提（引用のみ・再走なし）: `tmp/re/v763_update_order.md`（`+0x54/58/5c` = m_localTranslate、入力 writer `57e953`）／`tmp/re/v768_lastwriter_cond.md`（parallax の対象 C = `[tile+0x24]` と render の layout 子 `edi` は別オブジェクト）／`tmp/re/v778_doc_code_divergence.md`（depth→+0x58 の y 視差）／`tmp/re/v596_u10_screen_virtual_resolution_ruling.md`（virtW/virtH、ortho `57e7c0`）。"}
  - {target: 0x54, status: hypothesis, text: "- `+0x54/0x58/0x5c` = NiAVObject/NiNode の `m_localTranslate` の x/y/z。本便で扱う対象は 2 種:"}
  - {target: 0x1c, status: hypothesis, text: "- **C** = `[[menu+0x1c]+0x24]`（TileText render `592390` が `5926f3`/`5927ad` で入れる新 NiNode、vtable `0xa7e38c`）。入力/parallax `57e7c0` と render の両方が同じ `[esi+0x24]` を指す。"}
  - {target: 0x58, status: hypothesis, text: "### 2. `+0x58` writer の全件（menu/UI モジュール `0x570000`〜`0x595000`、base が `esp` 以外）"}
  - {target: 0x58, status: hypothesis, text: "objdump の `mov DWORD PTR [reg+0x58],…`（直接形）と `add reg,0x54` → `mov [reg+0x4],…`（イディオム形）を全件。供給元（右辺）で分類する。"}
  - {target: 0xFAB, status: hypothesis, text: "**(a) depth（`GetFloat(0xFAB)`）× `-0.008` を書く writer** ★本命"}
  - {target: 0x24, status: hypothesis, text: "| `57e958` | `57e7c0`（入力/ortho 更新） | C = `[tile+0x24]` | `[esp+0x30]` = `GetFloat(0xFAB)`×`[a68fd0]` |"}
  - {target: 0x24, status: hypothesis, text: "| `584add` | `584980`（menu 走査） | C = `[tile+0x24]` | `[esp+0x14]` = depth 値×`[a68fd0]`（`584ab0` で `SetFloat(0xFAB)` した同値） |"}
  - {target: 0xb3fcd4, status: hypothesis, text: "| `58f435` | `58e870`（tile crop/update） | `[560920(…,0xb3fcd4)]` の戻り | `[esp+0x40]` = 累算値（`58f3ae` `GetFloat(0xFAC)` 系＋depth×`[a68fd0]`）`[部分確定]` |"}
  - {target: 0xFAB, status: hypothesis, text: "| `5920ef` | `591dc0` = TileRect::render | edi（`7174b0` 戻り） | `GetFloat(0xFAB)`×`[a68fd0]`（`5920bc`→`5920c1`） |"}
  - {target: 0xFAB, status: hypothesis, text: "| `592764` | `592390` = TileText::render | edi（`576670` 戻り） | `GetFloat(0xFAB)`×`[a68fd0]`（`592734`→`592739`） |"}
  - {target: 0xFAB, status: hypothesis, text: "| `592d24` | `592a70` = TileWindow::render | edi（`7174b0` 戻り） | `GetFloat(0xFAB)`×`[a68fd0]`（`592cf1`→`592cf6`） |"}
  - {target: 0x58, status: hypothesis, text: "**(b) depth 以外の `+0x58` writer**（右辺で分類。いずれも NiNode 系 `+0x54/58/5c` の三重）"}
  - {target: 0x30, status: hypothesis, text: "| `5711c5` | edx ← `[esp+0x30]` | layout 位置（stack） |"}
  - {target: 0x74, status: hypothesis, text: "| `5715a6` | edx ← `[esp+0x74]` | layout 位置 |"}
  - {target: 0x28, status: hypothesis, text: "| `571b17` | edx ← `[esp+0x28]` | layout 位置 |"}
  - {target: 0x20, status: hypothesis, text: "| `571b7b` | edx ← `[esp+0x20]`（`fld [0xa5a5f8]` = `-5.0`） | 定数 `-5.0` |"}
  - {target: 0x30, status: hypothesis, text: "| `572b7d` | edx ← `[esp+0x30]` | layout 位置 |"}
  - {target: 0x1c, status: hypothesis, text: "| `5732a2` | edx ← `[esp+0x1c]` | layout 位置 |"}
  - {target: 0x1c, status: hypothesis, text: "| `575982` | ecx ← `[esp+0x1c]` | layout 位置 |"}
  - {target: 0x28, status: hypothesis, text: "| `5767e6` | eax ← `[esp+0x28]`（`fldz` 由来） | ほぼ `0` |"}
  - {target: 0xb3f9ac, status: hypothesis, text: "| `576b81` / `576df1` / `576e95` | `[0xb3f9ac]`（共有変換の y） | 共有 transform |"}
  - {target: 0x1c, status: hypothesis, text: "| `57eed6` / `57f04b` | edx ← `[esp+0x1c]` | layout 位置 |"}
  - {target: 0x24, status: hypothesis, text: "| `57f609` | edx ← `[esi+0x24]` | layout 位置（コピー） |"}
  - {target: 0x20, status: hypothesis, text: "| `5820cd` | edx ← `[esp+0x20]`（`fld [0xa30634]` = `-1.0`） | 定数 `-1.0` |"}
  - {target: 0x50, status: hypothesis, text: "| `5869de` | edx ← `[esp+0x50]` | layout 位置（menu root `[mi+0x60]`） |"}
  - {target: 0xb3f9ac, status: hypothesis, text: "| `58f35c` / `58f58f` | `[0xb3f9ac]` | 共有 transform |"}
  - {target: 0x40, status: hypothesis, text: "| `58f52d` | ecx ← `[esp+0x40]`（`57d7f0`(virtH)×`[a2faa0]`(0.5) 系） | 画面縦位置（virtH 由来） |"}
  - {target: 0x58, status: hypothesis, text: "| `592f13` | 単一フィールド setter（`ret 8` トランポリン、`+0x58` は複数フィールドの 1 つ） | translate 三重ではない |"}
  - {target: 0x54, status: hypothesis, text: "**入力/ortho `57e7c0`（`+0x54/58/5c` は `57e956/958/95b`）** `[確定(アドレス)]`"}
  - {target: 0xfab, status: hypothesis, text: "57e8ad: 68 ab 0f 00 00        push   0xfab"}
  - {target: 0x30, status: hypothesis, text: "57e8b2: d9 5c 24 30           fstp   DWORD PTR [esp+0x30]   ; push 中(esp=-4) → 実体 [esp0+0x2c] = 画面X"}
  - {target: 0x588bd0, status: hypothesis, text: "57e8b8: e8 13 a3 00 00        call   0x588bd0               ; GetFloat(0xFAB)=depth（ret 4）"}
  - {target: 0xa68fd0, status: hypothesis, text: "57e8bd: dc 0d d0 8f a6 00     fmul   QWORD PTR ds:0xa68fd0  ; ×(-0.008)"}
  - {target: 0x30, status: hypothesis, text: "57e8c3: d9 5c 24 30           fstp   DWORD PTR [esp+0x30]   ; esp=0 → [esp+0x30] = depth×-0.008"}
  - {target: 0x2c, status: hypothesis, text: "57e947: 8b 4c 24 2c           mov    ecx,DWORD PTR [esp+0x2c]  ; 画面X"}
  - {target: 0x30, status: hypothesis, text: "57e94b: 8b 54 24 30           mov    edx,DWORD PTR [esp+0x30]  ; depth×-0.008"}
  - {target: 0x34, status: hypothesis, text: "57e94f: 8b 7c 24 34           mov    edi,DWORD PTR [esp+0x34]  ; 画面Y"}
  - {target: 0x54, status: hypothesis, text: "57e953: 83 c0 54              add    eax,0x54"}
  - {target: 0x54, status: hypothesis, text: "57e956: 89 08                 mov    DWORD PTR [eax],ecx       ; +0x54 ← 画面X"}
  - {target: 0x4, status: hypothesis, text: "57e958: 89 50 04              mov    DWORD PTR [eax+0x4],edx   ; +0x58 ← depth×-0.008  ★"}
  - {target: 0x8, status: hypothesis, text: "57e95b: 89 78 08              mov    DWORD PTR [eax+0x8],edi   ; +0x5c ← 画面Y"}
  - {target: 0x2c, status: hypothesis, text: "初期スロットは `57e830/57e837/57e83b` で `[esp+0x2c]=旧x / [esp+0x30]=旧y / [esp+0x34]=旧z`。うち `[esp+0x30]` が `57e8c3` で depth×-0.008 に上書きされ、`+0x58` へ入る。3 呼出（`58ceb0` `ret 8` / `403190` `ret 4` / `588bd0` `ret 4`）は全て stdcall（objdump 実読）なので上記 esp 会計は確定。`[確定(アドレス)]`"}
  - {target: 0xfab, status: hypothesis, text: "59272a: 68 ab 0f 00 00        push   0xfab"}
  - {target: 0x588bd0, status: hypothesis, text: "592734: e8 97 64 ff ff        call   0x588bd0               ; depth"}
  - {target: 0xa68fd0, status: hypothesis, text: "592739: dc 0d d0 8f a6 00     fmul   QWORD PTR ds:0xa68fd0  ; ×-0.008"}
  - {target: 0x3c, status: hypothesis, text: "592741: d9 5c 24 3c           fstp   DWORD PTR [esp+0x3c]"}
  - {target: 0x3c, status: hypothesis, text: "592751: d9 44 24 3c           fld    DWORD PTR [esp+0x3c]"}
  - {target: 0x6c, status: hypothesis, text: "592758: d9 5c 24 6c           fstp   DWORD PTR [esp+0x6c]"}
  - {target: 0x6c, status: hypothesis, text: "59275c: 8b 54 24 6c           mov    edx,DWORD PTR [esp+0x6c]  ; = depth×-0.008"}
  - {target: 0x50, status: hypothesis, text: "592760: d9 44 24 50           fld    DWORD PTR [esp+0x50]"}
  - {target: 0x58, status: hypothesis, text: "592764: 89 57 58              mov    DWORD PTR [edi+0x58],edx  ; +0x58 ← depth×-0.008  ★"}
  - {target: 0x5c, status: hypothesis, text: "59276f: 89 47 5c              mov    DWORD PTR [edi+0x5c],eax  ; +0x5c ← [esp+0x50]"}
  - {target: 0x54, status: hypothesis, text: "592755: 89 4f 54              mov    DWORD PTR [edi+0x54],ecx  ; +0x54 ← [esp+0x68]（=[esp+0x64]）"}
  - {target: 0xfab, status: hypothesis, text: "TileRect `5920ef`／TileWindow `592d24` も同型（`push 0xfab; call 588bd0; fmul [a68fd0]` → `mov [edi+0x58]`）。`[確定(アドレス)]`"}
  - {target: 0xb06c4c, status: hypothesis, text: "57e390: fild [0xb06c4c]  ; iSizeW"}
  - {target: 0xb06c50, status: hypothesis, text: "fild [0xb06c50]  ; iSizeH"}
  - {target: 0x58, status: hypothesis, text: "- **1（`+0x58` の供給元）**: depth 由来の `+0x58` は全 6 サイト（`57e958`/`584add`/`58f435`/`5920ef`/`592764`/`592d24`）で右辺 = `GetFloat(0xFAB)` × `-0.008`（またはその累算）。他の `+0x58` は「layout 位置（stack 計算）」「共有 transform `[0xb3f9ac]`」「定数（`-5.0`/`-1.0`/`0`）」で、depth とは無関係。`[確定(アドレス)]`（`58f435` のみ累算で `[部分確定]`）"}
  - {target: 0xFAB, status: hypothesis, text: "- **2（depth の軸）**: 文書/`v778` の「depth → y の視差」は命令と一致。`GetFloat(0xFAB)`×`-0.008` の結果は **必ず `+0x58`（m_localTranslate.y）** に格納され、`+0x54`（x）／`+0x5c`（画面縦）には格納されない。`[確定(アドレス)]`"}
  - {target: 0x54, status: hypothesis, text: "- **4（整合 1 行）**: 整合する。`57e7c0` の画面→ノード写像は `+0x54`(x)←投影 X（±virtW/2 でクリップ）、`+0x5c`(z)←投影 Y（**±virtH/2 = `57e3f0`/`57e390` でクリップ**）、`+0x58`(y)←depth×`-0.008`（視差）なので、`±virtH/2` が効くのは**ノードの z（画面縦）**であり、ノードの y は depth 専用。`[確定(アドレス)]`"}
  - {target: 0x58, status: hypothesis, text: "| `+0x58` の depth 供給 | `GetFloat(0xFAB)` × `[a68fd0]`(-0.008)（6 サイト） | `[確定(アドレス)]` |"}
  - {target: 0x58, status: hypothesis, text: "| depth の入る軸 | y（`+0x58`）。x/z には入らない | `[確定(アドレス)]` |"}
  - {target: 0x5c, status: hypothesis, text: "| 画面縦が入る軸 | z（`+0x5c`）。`57e3f0`/`57e390` はこのクリップ | `[確定(アドレス)]` |"}
  - {target: 0x58, status: hypothesis, text: "9-slice prefab の center（`<depth>2</depth>`、`v723`）は depth=2 → y = `2×-0.008` = `-0.016`。TileText/TileRect/TileWindow の各 render は子ノードの `+0x58` にこの値を書き、`v778` の「y の視差」を再確認する。`[確定(アドレス)]`"}
  - {target: 0xa68fd0, status: hypothesis, text: "- **計測器**: `fmul QWORD PTR ds:0xa68fd0`（depth×-0.008）の全サイトは **9 件**（objdump 全域 grep）。その結果の格納先を全件追うと、"}
  - {target: 0x58, status: hypothesis, text: "- `+0x58` store に至る: 5 件（`57e8c3`→`57e958`、`584abc`→`584add`、`5920c1`→`5920ef`、`592739`→`592764`、`592cf6`→`592d24`）＋累算で `58f435`。"}
  - {target: 0x30, status: hypothesis, text: "- transform struct の中間要素（`+0x30`、`+0x2c`=X/`+0x34`=Y の間）に至る: `57e9d2`、`57f743` 近傍。"}
  - {target: 0x54, status: hypothesis, text: "- **`+0x54`（x）／`+0x5c`（画面縦）へ至るものは 0 件。**"}
  - {target: 0x54, status: hypothesis, text: "- **陰性入力**: もし depth が x 軸なら `-0.008` 積は `+0x54` store の直前で `mov [reg+0x54]` に流れるはず。実際は `57e958`（`[eax+0x4]`=+0x58）／`592764`（`[edi+0x58]`）など、必ず `+0x58` の slot。反例（x/z に出る）は objdump に 1 件も現れない。`[確定(アドレス)]`"}
  - {target: 0x30, status: hypothesis, text: "- **`57e958` の esp 会計の陰性**: `57e8c3` が `[esp+0x30]` に書く時点で `push 0xfab`（`57e8ad`）の引数は `588bd0`（`ret 4`）で既に回収されており esp は基準値。したがって `57e94b` が読む `[esp+0x30]` と同一 slot。3 呼出が `ret 8`/`ret 4` であることを objdump で確認したので、slot ずれ仮説は棄却。`[確定(アドレス)]`"}
  - {target: 0x24, status: hypothesis, text: "- **「同一関数で 2 系統が同じ欄を書く」陰性（`v768` の再確認）**: `57e958` の base は C=`[tile+0x24]`、`592764` の base は `edi`（`576670` 戻り、vtable `a3fc04`）。C の子が `edi`（AttachChild `70af00`）なので別オブジェクト。同一 slot の競合ではない。`[確定(アドレス)]`"}
  - {target: 0x58, status: hypothesis, text: "- **TileImage::render（`591600`）の本体内に `+0x58` store は 0 件**。`5918e9` で `+0x54` に `+2` を足し、`591a00`/`591a10` で depth(`0xFAB`) を `588bd0`(Get)／`58b2f0`(適用) に通すが `+0x58` は書かない。9-slice（TileImage）の depth の y 視差が親 C の y 由来か別経路かは `[未確定]`（`58b2f0` の `0xFAB` 枝は `[edi+0x18]` 木を辿り `[esi+0x18]`(int) を更新する depth 累算で、`+0x58` 書込みではないことを `58b562`〜`58b644` で確認）。"}
  - {target: 0x40, status: hypothesis, text: "- `58f435` の右辺 `[esp+0x40]` は `GetFloat(0xFAC)` 系と depth×-0.008 の合算（`58f383`〜`58f3b8`）。`0xFAC` の意味と最終値の軸対応は `[部分確定]`。"}
  - {target: 0xb3f9a8, status: hypothesis, text: "- 共有 transform `0xb3f9a8`/`b0`（x/y/z）の設定元と利用者（`5869de`/`58f435` 系の layout）は本便未読。`[未確定]`"}
  - {target: 0x58, status: hypothesis, text: "- `58f52d` は `57d7f0`(virtH)×0.5 を使う画面縦系の `+0x58`（`[部分確定]`）。depth 経路とは別。"}
  - {target: 0x24, status: hypothesis, text: "- `584980`（menu 走査）が累算する値の意味（どの tile の depth を集めているか）は `[未確定]`。`[tile+0x24]` の C に depth を再適用することのみ確定。"}
  - {target: 0x58, status: hypothesis, text: "- 目的: `+0x58`（m_localTranslate.y）の供給元の断定（依頼 1）／`57e3f0`・`57e390`（±virtH/2 ヘルパ）の意味の断定（依頼 3）／depth→軸の突合（依頼 2）と整合（依頼 4）。"}
  - {target: 0x58, status: hypothesis, text: "- 手順: objdump を Windows 側へコピーして実読。`+0x58` store を直接形＋`add reg,0x54` イディオム形で全件列挙し、右辺を分類（事実 2）。本命 writer の命令逐語と esp 会計（事実 3）。定数は PE セクションマップで実読（事実 4）。`57e2d0/57e330/57e390/57e3f0` と `57d7f0` の本体比較（事実 5）。`fmul [a68fd0]` 9 サイトの追跡（陰性対照）。"}
  - {target: 0x58, status: hypothesis, text: "- 主要アドレス: `57e7c0`（入力/ortho 更新、writer `57e956/958/95b`）／`57e390`/`57e3f0`/`57e2d0`/`57e330`（±virt/2）／`57d7f0`（virtH）／`57d7a0`（virtW）／`592390`（TileText render、writer `592755/64/6f`）／`591dc0`（TileRect render、`5920ef`）／`592a70`（TileWindow render、`592d24`）／`591600`（TileImage render、`+0x58` なし）／`584980`（`584add`）／`58e870`（`58f435`）。vtable `a6910c`(IMGE)/`a69134`(RECT)/`a6aec0`(TEXT)/`a6af38`(WIND)。"}
値表: claims.tsv#43261-43341, targets.tsv

# v785 — `+0x58`（m_localTranslate.y）の供給元と `57e3f0`/`57e390`（±virtH/2）ヘルパの意味

- 対象: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（本便頭で Windows 側 `Get-FileHash -Algorithm MD5` により再確認）。ImageBase `0x400000`。
- 正典: `/mnt/d/re/objdump_text.txt`（112,544,890 B）＋ `/mnt/d/re/addr_index.tsv`（37,614,521 B）。caller・関数境界は objdump を正とする（zword の function_index は `partial`）。
- 手段: 9p（`/mnt/d`）が切断していたため、両ファイルを Windows 側から `C:\...\Temp\opencode\rev785\` へコピーして読取（md5 `e32d8669108dab85c334ce1a8d6f9f7c` / `0e2be4ce9c12b71216825061c2d2277d`）。`Oblivion.exe` 本体は zword import root の `samples/Oblivion.exe`（binary_id `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6`）を read 専用で使用。定数は PE セクションマップで実読。
- 判定語: `[確定(アドレス)]` / `[部分確定]` / `[推測]` / `[未確定]`。アドレスは 6 桁小文字。
- 前提（引用のみ・再走なし）: `tmp/re/v763_update_order.md`（`+0x54/58/5c` = m_localTranslate、入力 writer `57e953`）／`tmp/re/v768_lastwriter_cond.md`（parallax の対象 C = `[tile+0x24]` と render の layout 子 `edi` は別オブジェクト）／`tmp/re/v778_doc_code_divergence.md`（depth→+0x58 の y 視差）／`tmp/re/v596_u10_screen_virtual_resolution_ruling.md`（virtW/virtH、ortho `57e7c0`）。

---

## 事実

### 1. 対象オブジェクト（v763/v768 の確定を引用）

- `+0x54/0x58/0x5c` = NiAVObject/NiNode の `m_localTranslate` の x/y/z。本便で扱う対象は 2 種:
  - **C** = `[[menu+0x1c]+0x24]`（TileText render `592390` が `5926f3`/`5927ad` で入れる新 NiNode、vtable `0xa7e38c`）。入力/parallax `57e7c0` と render の両方が同じ `[esi+0x24]` を指す。
  - **edi** = 各 render が作る子ノード（TileText は `576670` の戻り `592719`、TileRect/TileWindow は `7174b0` の戻り `592013`/`592c43`）。
- クラス同定（`.rdata` 実読、vtable 直後 4 バイトのクラス印）:

| vtable | クラス印 | slot2（render） |
|---|---|---|
| `a6910c` | `IMGE` | `591600` = TileImage::render |
| `a69134` | `RECT` | `591dc0` = TileRect::render |
| `a6aec0` | `TEXT` | `592390` = TileText::render |
| `a6af38` | `WIND` | `592a70` = TileWindow::render |

`[確定(アドレス)]`

### 2. `+0x58` writer の全件（menu/UI モジュール `0x570000`〜`0x595000`、base が `esp` 以外）

objdump の `mov DWORD PTR [reg+0x58],…`（直接形）と `add reg,0x54` → `mov [reg+0x4],…`（イディオム形）を全件。供給元（右辺）で分類する。

**(a) depth（`GetFloat(0xFAB)`）× `-0.008` を書く writer** ★本命

| サイト | 所属 | 書込先の親 | 右辺の供給元 |
|---|---|---|---|
| `57e958` | `57e7c0`（入力/ortho 更新） | C = `[tile+0x24]` | `[esp+0x30]` = `GetFloat(0xFAB)`×`[a68fd0]` |
| `584add` | `584980`（menu 走査） | C = `[tile+0x24]` | `[esp+0x14]` = depth 値×`[a68fd0]`（`584ab0` で `SetFloat(0xFAB)` した同値） |
| `58f435` | `58e870`（tile crop/update） | `[560920(…,0xb3fcd4)]` の戻り | `[esp+0x40]` = 累算値（`58f3ae` `GetFloat(0xFAC)` 系＋depth×`[a68fd0]`）`[部分確定]` |
| `5920ef` | `591dc0` = TileRect::render | edi（`7174b0` 戻り） | `GetFloat(0xFAB)`×`[a68fd0]`（`5920bc`→`5920c1`） |
| `592764` | `592390` = TileText::render | edi（`576670` 戻り） | `GetFloat(0xFAB)`×`[a68fd0]`（`592734`→`592739`） |
| `592d24` | `592a70` = TileWindow::render | edi（`7174b0` 戻り） | `GetFloat(0xFAB)`×`[a68fd0]`（`592cf1`→`592cf6`） |

**(b) depth 以外の `+0x58` writer**（右辺で分類。いずれも NiNode 系 `+0x54/58/5c` の三重）

| サイト | 右辺 | 分類 |
|---|---|---|
| `5711c5` | edx ← `[esp+0x30]` | layout 位置（stack） |
| `5715a6` | edx ← `[esp+0x74]` | layout 位置 |
| `571b17` | edx ← `[esp+0x28]` | layout 位置 |
| `571b7b` | edx ← `[esp+0x20]`（`fld [0xa5a5f8]` = `-5.0`） | 定数 `-5.0` |
| `572b7d` | edx ← `[esp+0x30]` | layout 位置 |
| `5732a2` | edx ← `[esp+0x1c]` | layout 位置 |
| `575982` | ecx ← `[esp+0x1c]` | layout 位置 |
| `5767e6` | eax ← `[esp+0x28]`（`fldz` 由来） | ほぼ `0` |
| `576b81` / `576df1` / `576e95` | `[0xb3f9ac]`（共有変換の y） | 共有 transform |
| `57eed6` / `57f04b` | edx ← `[esp+0x1c]` | layout 位置 |
| `57efe7` | eax = `0`（`xor eax,eax`） | `0` |
| `57f609` | edx ← `[esi+0x24]` | layout 位置（コピー） |
| `580317` | ebx | ctor 風（`[部分確定]`） |
| `5820cd` | edx ← `[esp+0x20]`（`fld [0xa30634]` = `-1.0`） | 定数 `-1.0` |
| `5869de` | edx ← `[esp+0x50]` | layout 位置（menu root `[mi+0x60]`） |
| `58f35c` / `58f58f` | `[0xb3f9ac]` | 共有 transform |
| `58f52d` | ecx ← `[esp+0x40]`（`57d7f0`(virtH)×`[a2faa0]`(0.5) 系） | 画面縦位置（virtH 由来） |
| `592f13` | 単一フィールド setter（`ret 8` トランポリン、`+0x58` は複数フィールドの 1 つ） | translate 三重ではない |
| `5930ed` | ebx = `0`（ctor のゼロ初期化列） | `0` |

`[確定(アドレス)]`（個別の stack 供給元は objdump 命令実読。`[部分確定]` を表内に付記）

### 3. 本命 writer の命令逐語

**入力/ortho `57e7c0`（`+0x54/58/5c` は `57e956/958/95b`）** `[確定(アドレス)]`

```
57e8ad: 68 ab 0f 00 00        push   0xfab
57e8b2: d9 5c 24 30           fstp   DWORD PTR [esp+0x30]   ; push 中(esp=-4) → 実体 [esp0+0x2c] = 画面X
57e8b6: 8b cf                 mov    ecx,edi
57e8b8: e8 13 a3 00 00        call   0x588bd0               ; GetFloat(0xFAB)=depth（ret 4）
57e8bd: dc 0d d0 8f a6 00     fmul   QWORD PTR ds:0xa68fd0  ; ×(-0.008)
57e8c3: d9 5c 24 30           fstp   DWORD PTR [esp+0x30]   ; esp=0 → [esp+0x30] = depth×-0.008
...
57e947: 8b 4c 24 2c           mov    ecx,DWORD PTR [esp+0x2c]  ; 画面X
57e94b: 8b 54 24 30           mov    edx,DWORD PTR [esp+0x30]  ; depth×-0.008
57e94f: 8b 7c 24 34           mov    edi,DWORD PTR [esp+0x34]  ; 画面Y
57e953: 83 c0 54              add    eax,0x54
57e956: 89 08                 mov    DWORD PTR [eax],ecx       ; +0x54 ← 画面X
57e958: 89 50 04              mov    DWORD PTR [eax+0x4],edx   ; +0x58 ← depth×-0.008  ★
57e95b: 89 78 08              mov    DWORD PTR [eax+0x8],edi   ; +0x5c ← 画面Y
```

初期スロットは `57e830/57e837/57e83b` で `[esp+0x2c]=旧x / [esp+0x30]=旧y / [esp+0x34]=旧z`。うち `[esp+0x30]` が `57e8c3` で depth×-0.008 に上書きされ、`+0x58` へ入る。3 呼出（`58ceb0` `ret 8` / `403190` `ret 4` / `588bd0` `ret 4`）は全て stdcall（objdump 実読）なので上記 esp 会計は確定。`[確定(アドレス)]`

**TileText render `592390`（`edi` = `576670` 戻り）** `[確定(アドレス)]`

```
59272a: 68 ab 0f 00 00        push   0xfab
592734: e8 97 64 ff ff        call   0x588bd0               ; depth
592739: dc 0d d0 8f a6 00     fmul   QWORD PTR ds:0xa68fd0  ; ×-0.008
592741: d9 5c 24 3c           fstp   DWORD PTR [esp+0x3c]
592751: d9 44 24 3c           fld    DWORD PTR [esp+0x3c]
592758: d9 5c 24 6c           fstp   DWORD PTR [esp+0x6c]
59275c: 8b 54 24 6c           mov    edx,DWORD PTR [esp+0x6c]  ; = depth×-0.008
592760: d9 44 24 50           fld    DWORD PTR [esp+0x50]
592764: 89 57 58              mov    DWORD PTR [edi+0x58],edx  ; +0x58 ← depth×-0.008  ★
59276f: 89 47 5c              mov    DWORD PTR [edi+0x5c],eax  ; +0x5c ← [esp+0x50]
592755: 89 4f 54              mov    DWORD PTR [edi+0x54],ecx  ; +0x54 ← [esp+0x68]（=[esp+0x64]）
```

TileRect `5920ef`／TileWindow `592d24` も同型（`push 0xfab; call 588bd0; fmul [a68fd0]` → `mov [edi+0x58]`）。`[確定(アドレス)]`

### 4. 定数（exe 実読）

| アドレス | 値 | 用途 |
|---|---|---|
| `a68fd0` | `-0.008`（double） | depth の y 視差係数 |
| `a2faa0` | `0.5`（double） | ±virtW/2, ±virtH/2 の 1/2 |
| `a68d70` | `960.0`（double） | virtW 横長 |
| `a688a8` | `1280.0`（float） | virtW 縦長 |
| `a688a0` | `1280.0`（double） | virtH 縦長 |
| `a68d78` | `960.0`（float） | virtH 横長 |
| `a3d0c0` | `2.0`（double） | クリップ境界の調整 |
| `a2f928` | `1.0`（double） | 同上 |
| `a379b4` | `2.0`（float） | 既定 trait 値 |

`[確定(アドレス)]`

### 5. `57e3f0` / `57e390` の本体（`57e2d0`/`57e330` と同型）

4 本は「iSize から virtW/virtH を**インライン再計算**して `×0.5` し、符号だけ変える」ヘルパ。`57d7f0`/`57d7a0` を**呼ばず**、同じ式を重複展開する。

```
57e390: fild [0xb06c4c]  ; iSizeW
        fild [0xb06c50]  ; iSizeH
        W<H ? H/W×1280.0([a688a0]) : 960.0([a68d78])   ; ← 57d7f0(virtH) と同一式
        ×0.5([a2faa0]) ; fchs
        → -virtH/2   [確定(アドレス)]
57e3f0: 同（fchs なし） → +virtH/2                       [確定(アドレス)]
57e2d0: W<H ? 1280.0f([a688a8]) : W/H×960.0([a68d70]) ; ×0.5 ; fchs → -virtW/2
57e330: 同（fchs なし） → +virtW/2
```

`57d7f0`（virtH、`554622`〜）は同式の正典で、`fcom` 分岐は `jp`（`test ah,5`）=「st0 ≥ st1」で else 側 `fld 960.0`。`[確定(アドレス)]`

---

## 判定

- **1（`+0x58` の供給元）**: depth 由来の `+0x58` は全 6 サイト（`57e958`/`584add`/`58f435`/`5920ef`/`592764`/`592d24`）で右辺 = `GetFloat(0xFAB)` × `-0.008`（またはその累算）。他の `+0x58` は「layout 位置（stack 計算）」「共有 transform `[0xb3f9ac]`」「定数（`-5.0`/`-1.0`/`0`）」で、depth とは無関係。`[確定(アドレス)]`（`58f435` のみ累算で `[部分確定]`）
- **2（depth の軸）**: 文書/`v778` の「depth → y の視差」は命令と一致。`GetFloat(0xFAB)`×`-0.008` の結果は **必ず `+0x58`（m_localTranslate.y）** に格納され、`+0x54`（x）／`+0x5c`（画面縦）には格納されない。`[確定(アドレス)]`
- **3（`57e3f0`/`57e390` の意味）**: `57e3f0` = **+virtH/2**、`57e390` = **-virtH/2**。virtH（`57d7f0`）と同一式をインライン展開して `×0.5` し、`57e390` のみ `fchs`。ortho 投影/parallax 更新 `57e7c0` のうち **画面縦のクリップ境界**（`57e8c7`/`57e90c`）に使われる（横は `57e330`/`57e2d0` = ±virtW/2）。`[確定(アドレス)]`
- **4（整合 1 行）**: 整合する。`57e7c0` の画面→ノード写像は `+0x54`(x)←投影 X（±virtW/2 でクリップ）、`+0x5c`(z)←投影 Y（**±virtH/2 = `57e3f0`/`57e390` でクリップ**）、`+0x58`(y)←depth×`-0.008`（視差）なので、`±virtH/2` が効くのは**ノードの z（画面縦）**であり、ノードの y は depth 専用。`[確定(アドレス)]`

| 問 | 答え | ラベル |
|---|---|---|
| `+0x58` の depth 供給 | `GetFloat(0xFAB)` × `[a68fd0]`(-0.008)（6 サイト） | `[確定(アドレス)]` |
| depth の入る軸 | y（`+0x58`）。x/z には入らない | `[確定(アドレス)]` |
| `57e3f0` | +virtH/2（virtH をインライン再計算×0.5） | `[確定(アドレス)]` |
| `57e390` | -virtH/2（同上、fchs） | `[確定(アドレス)]` |
| 画面縦が入る軸 | z（`+0x5c`）。`57e3f0`/`57e390` はこのクリップ | `[確定(アドレス)]` |

### 9-slice / TileText との突合（1 行）

9-slice prefab の center（`<depth>2</depth>`、`v723`）は depth=2 → y = `2×-0.008` = `-0.016`。TileText/TileRect/TileWindow の各 render は子ノードの `+0x58` にこの値を書き、`v778` の「y の視差」を再確認する。`[確定(アドレス)]`

---

## 陰性対照

- **計測器**: `fmul QWORD PTR ds:0xa68fd0`（depth×-0.008）の全サイトは **9 件**（objdump 全域 grep）。その結果の格納先を全件追うと、
  - `+0x58` store に至る: 5 件（`57e8c3`→`57e958`、`584abc`→`584add`、`5920c1`→`5920ef`、`592739`→`592764`、`592cf6`→`592d24`）＋累算で `58f435`。
  - transform struct の中間要素（`+0x30`、`+0x2c`=X/`+0x34`=Y の間）に至る: `57e9d2`、`57f743` 近傍。
  - **`+0x54`（x）／`+0x5c`（画面縦）へ至るものは 0 件。**
- **陰性入力**: もし depth が x 軸なら `-0.008` 積は `+0x54` store の直前で `mov [reg+0x54]` に流れるはず。実際は `57e958`（`[eax+0x4]`=+0x58）／`592764`（`[edi+0x58]`）など、必ず `+0x58` の slot。反例（x/z に出る）は objdump に 1 件も現れない。`[確定(アドレス)]`
- **`57e958` の esp 会計の陰性**: `57e8c3` が `[esp+0x30]` に書く時点で `push 0xfab`（`57e8ad`）の引数は `588bd0`（`ret 4`）で既に回収されており esp は基準値。したがって `57e94b` が読む `[esp+0x30]` と同一 slot。3 呼出が `ret 8`/`ret 4` であることを objdump で確認したので、slot ずれ仮説は棄却。`[確定(アドレス)]`
- **「同一関数で 2 系統が同じ欄を書く」陰性（`v768` の再確認）**: `57e958` の base は C=`[tile+0x24]`、`592764` の base は `edi`（`576670` 戻り、vtable `a3fc04`）。C の子が `edi`（AttachChild `70af00`）なので別オブジェクト。同一 slot の競合ではない。`[確定(アドレス)]`

---

## 未確認

- **TileImage::render（`591600`）の本体内に `+0x58` store は 0 件**。`5918e9` で `+0x54` に `+2` を足し、`591a00`/`591a10` で depth(`0xFAB`) を `588bd0`(Get)／`58b2f0`(適用) に通すが `+0x58` は書かない。9-slice（TileImage）の depth の y 視差が親 C の y 由来か別経路かは `[未確定]`（`58b2f0` の `0xFAB` 枝は `[edi+0x18]` 木を辿り `[esi+0x18]`(int) を更新する depth 累算で、`+0x58` 書込みではないことを `58b562`〜`58b644` で確認）。
- `58f435` の右辺 `[esp+0x40]` は `GetFloat(0xFAC)` 系と depth×-0.008 の合算（`58f383`〜`58f3b8`）。`0xFAC` の意味と最終値の軸対応は `[部分確定]`。
- 共有 transform `0xb3f9a8`/`b0`（x/y/z）の設定元と利用者（`5869de`/`58f435` 系の layout）は本便未読。`[未確定]`
- `58f52d` は `57d7f0`(virtH)×0.5 を使う画面縦系の `+0x58`（`[部分確定]`）。depth 経路とは別。
- `584980`（menu 走査）が累算する値の意味（どの tile の depth を集めているか）は `[未確定]`。`[tile+0x24]` の C に depth を再適用することのみ確定。

---

## 来歴

- 目的: `+0x58`（m_localTranslate.y）の供給元の断定（依頼 1）／`57e3f0`・`57e390`（±virtH/2 ヘルパ）の意味の断定（依頼 3）／depth→軸の突合（依頼 2）と整合（依頼 4）。
- 手順: objdump を Windows 側へコピーして実読。`+0x58` store を直接形＋`add reg,0x54` イディオム形で全件列挙し、右辺を分類（事実 2）。本命 writer の命令逐語と esp 会計（事実 3）。定数は PE セクションマップで実読（事実 4）。`57e2d0/57e330/57e390/57e3f0` と `57d7f0` の本体比較（事実 5）。`fmul [a68fd0]` 9 サイトの追跡（陰性対照）。
- 主要アドレス: `57e7c0`（入力/ortho 更新、writer `57e956/958/95b`）／`57e390`/`57e3f0`/`57e2d0`/`57e330`（±virt/2）／`57d7f0`（virtH）／`57d7a0`（virtW）／`592390`（TileText render、writer `592755/64/6f`）／`591dc0`（TileRect render、`5920ef`）／`592a70`（TileWindow render、`592d24`）／`591600`（TileImage render、`+0x58` なし）／`584980`（`584add`）／`58e870`（`58f435`）。vtable `a6910c`(IMGE)/`a69134`(RECT)/`a6aec0`(TEXT)/`a6af38`(WIND)。
- 相互リンク（再走せず引用のみ）: `tmp/re/v596_u10_screen_virtual_resolution_ruling.md`、`tmp/re/v723_9slice_consumer.md`、`tmp/re/v745a_d10_9slice_uv.md`、`tmp/re/v755_9slice_uv.md`、`tmp/re/v763_update_order.md`、`tmp/re/v768_lastwriter_cond.md`、`tmp/re/v778_doc_code_divergence.md`。
- 成果物は本 1 ファイルのみ。`app/` は読取のみ・非編集、原本上書きなし、`commit` しない（メインが代行）。precheck 留意: MSVC RTTI 名の `?` 落ち（`.AV…`）と簡体字専用字を書かない。
