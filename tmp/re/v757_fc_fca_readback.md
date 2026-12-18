id: v757
title: v757 — TileText が描画時に書く `0xFCA`(height)/`0xFCB`(width) の後読み消費者
claim: 判定語: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0xFCB, 0xFCA, 0x588BD0, 0x58CEB0, 0x592390, 0xFB7, 0x57D300, 0x58A0A0, 0x58E870, 0xFB3, 0x591DC0, 0x592A70
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0xFCA, status: hypothesis, text: "# v757 — TileText が描画時に書く `0xFCA`(height)/`0xFCB`(width) の後読み消費者"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。冒頭で再確認済み。"}
  - {target: 00592390, status: hypothesis, text: "- writer（確定済み）: `FUN_00592390`（`0x592390..0x592A5F`）＝ **TileText render**（vtable `0xA6AEC4` slot+0x08。RTTI locator は data `0xA6AEC0`）。末尾 `0x59293D`/`0x592951` で `0xFCB`/`0xFCA` を SetFloat。"}
  - {target: 0xFCB, status: hypothesis, text: "`0xFCB`=`68 cb 0f 00 00`、`0xFCA`=`68 ca 0f 00 00` を `objdump_text.txt` 全体から即値 grep し、直後の `call` 先で分類した（全件走査）。"}
  - {target: 0x588BD0, status: hypothesis, text: "| push 即値 | 総数 | read（`call 0x588BD0`） | write（`call 0x58CEB0`） | 名前登録（`call 0x58A0A0`） | int write（`call 0x57D300`） |"}
  - {target: 0xFCA, status: hypothesis, text: "| `push 0xFCA`（`68 ca 0f 00 00`） | 73 | 49 | 21 | 1 | 2 |"}
  - {target: 0xFCB, status: hypothesis, text: "| `push 0xFCB`（`68 cb 0f 00 00`） | 57 | 34 | 20 | 1 | 2 |"}
  - {target: 0x588BD0, status: hypothesis, text: "- **読み手 = `call 0x588BD0` の 83 site（49＋34）／37 関数**。これが本便の対象。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `call 0x58CEB0` は write（SetFloat）、`call 0x57D300` も write（int→float SetFloat。§5）、`call 0x58A0A0` は trait 名登録（§5）。**read ではない**。"}
  - {target: 0xFCA, status: hypothesis, text: "- 参考（対象外）: `push 0xFCA/0xFCB` の「存在チェック」`0x588B80`（`v746` で `bIsNum` 判定と確定）は値を返さないため読み手に数えない。"}
  - {target: 0x588BD0, status: hypothesis, text: "### 2. getter `0x588BD0` = GetFloat の同定 `[確定(命令)]`"}
  - {target: 0x18, status: hypothesis, text: "588bd0: 8b 41 18              mov    eax,DWORD PTR [ecx+0x18]   ; [this+0x18] = trait 木の根"}
  - {target: 0x588bf6, status: hypothesis, text: "588bd6: 74 1e                 je     0x588bf6                    ; 空 → fldz"}
  - {target: 0x8, status: hypothesis, text: "588be0: 8b 50 08              mov    edx,DWORD PTR [eax+0x8]"}
  - {target: 0x18, status: hypothesis, text: "588be6: 0f b7 4a 18           movzx  ecx,WORD PTR [edx+0x18]     ; ノードの trait id"}
  - {target: 0x588bfc, status: hypothesis, text: "588bee: 74 0c                 je     0x588bfc                    ; 一致 → fld [edx+0x4]"}
  - {target: 0x4, status: hypothesis, text: "588bfc: d9 42 04              fld    DWORD PTR [edx+0x4]         ; 値"}
  - {target: 0x4, status: hypothesis, text: "588bf9: c2 04 00              ret    0x4                         ; stdcall 1 引数（trait id）"}
  - {target: 0x588BD0, status: hypothesis, text: "- `ret 4`＝1 引数 stdcall。呼び出しは常に `push <trait id>; mov ecx,<obj>; call 0x588BD0` の形で、**戻り float**（FPU スタック）。未登録は `fldz`（0.0f）。`[確定(命令)]`"}
  - {target: 0x588C10, status: hypothesis, text: "- 文字列版は `0x588C10`（GetString、`ret 4`）。§5 の名前登録とは別関数。"}
  - {target: 0xFCA, status: hypothesis, text: "### 3. writer は自分の `0xFCA`/`0xFCB` を読まない `[確定(命令)(negative)]`"}
  - {target: 0xfcb, status: hypothesis, text: "59293d: 68 cb 0f 00 00        push   0xfcb"}
  - {target: 0x58ceb0, status: hypothesis, text: "592942: e8 69 a5 ff ff        call   0x58ceb0          ; SetFloat(0xFCB)"}
  - {target: 0xfca, status: hypothesis, text: "592951: 68 ca 0f 00 00        push   0xfca"}
  - {target: 0x58ceb0, status: hypothesis, text: "592956: e8 55 a5 ff ff        call   0x58ceb0          ; SetFloat(0xFCA)"}
  - {target: 00592390, status: hypothesis, text: "- `FUN_00592390` 本体（`0x592390..0x592A5F`）内の `push 0xFCA/0xFCB` は **上記 2 件の write のみで、`call 0x588BD0` を伴う read は 0 件**。writer は自分の値を再読しない。"}
  - {target: 0x59295B, status: hypothesis, text: "- 直後の後処理（`0x59295B` 以降）は flag 設定（`or [esi+0x2C],1` / `,0x200`）、render node 更新（`call 0x707980` / `0x707610` / `0x6FF8A0`）、子 vtable `[edx+0x84]` 呼び出しのみで、`0xFCA`/`0xFCB` の再読も再レイアウト呼び出しも無い。`[確定(命令)]`"}
  - {target: 0xFCA, status: hypothesis, text: "| 所属関数 | `0xFCA` read | `0xFCB` read | 計 |"}
  - {target: 0x58E870, status: hypothesis, text: "| `0x58E870` | 3 | 3 | 6 |"}
  - {target: 0x591DC0, status: hypothesis, text: "| `0x591DC0` | 1 | 1 | 2 |"}
  - {target: 0x592A70, status: hypothesis, text: "| `0x592A70` | 1 | 1 | 2 |"}
  - {target: 0x593370, status: hypothesis, text: "| `0x593370` | 1 | 1 | 2 |"}
  - {target: 0x596760, status: hypothesis, text: "| `0x596760` | 1 | 0 | 1 |"}
  - {target: 0x597D00, status: hypothesis, text: "| `0x597D00` | 1 | 2 | 3 |"}
  - {target: 0x59DB70, status: hypothesis, text: "| `0x59DB70` | 0 | 1 | 1 |"}
  - {target: 0x5A1990, status: hypothesis, text: "| `0x5A1990` | 1 | 1 | 2 |"}
  - {target: 0x5A1B70, status: hypothesis, text: "| `0x5A1B70` | 1 | 0 | 1 |"}
  - {target: 0x5A9C40, status: hypothesis, text: "| `0x5A9C40` | 1 | 2 | 3 |"}
  - {target: 0x5AE560, status: hypothesis, text: "| `0x5AE560` | 1 | 1 | 2 |"}
  - {target: 0x5B0E70, status: hypothesis, text: "| `0x5B0E70` | 0 | 1 | 1 |"}
  - {target: 0x5B1660, status: hypothesis, text: "| `0x5B1660` | 1 | 2 | 3 |"}
  - {target: 0x5B4230, status: hypothesis, text: "| `0x5B4230` | 0 | 1 | 1 |"}
  - {target: 0x5B4A10, status: hypothesis, text: "| `0x5B4A10` | 0 | 1 | 1 |"}
  - {target: 0x5B4E10, status: hypothesis, text: "| `0x5B4E10` | 0 | 4 | 4 |"}
  - {target: 0x5B6C90, status: hypothesis, text: "| `0x5B6C90` | 2 | 1 | 3 |"}
  - {target: 0x5B91E0, status: hypothesis, text: "| `0x5B91E0` | 1 | 1 | 2 |"}
  - {target: 0x5BA4D0, status: hypothesis, text: "| `0x5BA4D0` | 1 | 1 | 2 |"}
  - {target: 0x5BACB0, status: hypothesis, text: "| `0x5BACB0` | 1 | 0 | 1 |"}
  - {target: 0x5BC770, status: hypothesis, text: "| `0x5BC770` | 1 | 1 | 2 |"}
  - {target: 0x5C2790, status: hypothesis, text: "| `0x5C2790` | 0 | 1 | 1 |"}
  - {target: 0x5CEB70, status: hypothesis, text: "| `0x5CEB70` | 4 | 0 | 4 |"}
  - {target: 0x5CF770, status: hypothesis, text: "| `0x5CF770` | 1 | 1 | 2 |"}
  - {target: 0x5D0560, status: hypothesis, text: "| `0x5D0560` | 1 | 1 | 2 |"}
  - {target: 0x5D0810, status: hypothesis, text: "| `0x5D0810` | 4 | 0 | 4 |"}
  - {target: 0x5D2D80, status: hypothesis, text: "| `0x5D2D80` | 4 | 0 | 4 |"}
  - {target: 0x5D3470, status: hypothesis, text: "| `0x5D3470` | 1 | 1 | 2 |"}
  - {target: 0x5D4260, status: hypothesis, text: "| `0x5D4260` | 1 | 1 | 2 |"}
  - {target: 0x5D4420, status: hypothesis, text: "| `0x5D4420` | 1 | 0 | 1 |"}
  - {target: 0x5D5790, status: hypothesis, text: "| `0x5D5790` | 1 | 0 | 1 |"}
  - {target: 0x5D7780, status: hypothesis, text: "| `0x5D7780` | 1 | 1 | 2 |"}
  - {target: 0x5D7950, status: hypothesis, text: "| `0x5D7950` | 4 | 0 | 4 |"}
  - {target: 0x5D8A40, status: hypothesis, text: "| `0x5D8A40` | 1 | 1 | 2 |"}
  - {target: 0x5D8D60, status: hypothesis, text: "| `0x5D8D60` | 1 | 0 | 1 |"}
  - {target: 0x5D9DA0, status: hypothesis, text: "| `0x5D9DA0` | 4 | 0 | 4 |"}
  - {target: 0x5DBBD0, status: hypothesis, text: "| `0x5DBBD0` | 1 | 1 | 2 |"}
  - {target: 0xCC, status: hypothesis, text: "- 関数境界は objdump の `int3`（`0xCC`）パディング直後の非 `int3` 命令を関数先頭として復元（自己検証: writer `0x592951` → 関数先頭 `0x592390` で v740 と一致）。"}
  - {target: 0x58E870, status: hypothesis, text: "- 多くは vtable メソッド（直接 `call` 無し）。直接 caller を持つのは `0x58E870` のみ（12 関数から: `0x5798F0` / `0x57D3F0` / `0x57D940` / `0x581CC0` / `0x5821F0` / `0x583E60` / `0x583F40` / `0x58FBA0` / `0x593690` / `0x59E680` / `0x5B91E0` / `0x5BA4D0`）。"}
  - {target: 0xFCB, status: hypothesis, text: "### 5. `0xFCB`/`0xFCA` を read しない 2 種（用途の切り分け）`[確定(命令)]`"}
  - {target: 0x58A0A0, status: hypothesis, text: "- **名前登録 `0x58A0A0`（1＋1 site）**: `FUN_0058A1C0` 内で `push <trait>; push <文字列>; mov ecx,esi; call 0x58A0A0`。定数文字列を実読すると `0xFCA`→`0xA6A4A0`＝`\"height\"`、`0xFCB`→`0xA6A2F0`＝`\"width\"`（生 `68 ca 0f 00 00` @`0x58AB1C`、`68 cb 0f 00 00` @`0x58AE4C`）。→ **XML 属性名の登録のみで値 read ではない**。"}
  - {target: 0x57D300, status: hypothesis, text: "- **int write `0x57D300`（2＋2 site）**: `0x57D300` は `fild [esp+8]`→負なら `fadd [0xA2FC78]`→`push ecx; fstp [esp]; push <trait>; call 0x58CEB0`＝ **int→float で SetFloat する write ラッパ**（生 `68 cb 0f 00 00` @`0x5B9466`）。→ read ではない。`FUN_005B91E0` 内の該当 4 site は書き手側。"}
  - {target: 0xfcb, status: hypothesis, text: "5933f8: 68 cb 0f 00 00        push   0xfcb"}
  - {target: 0x588bd0, status: hypothesis, text: "5933ff: e8 cc 57 ff ff        call   0x588bd0          ; read 0xFCB of edi"}
  - {target: 0x54, status: hypothesis, text: "593405: 8b 4e 54              mov    ecx,DWORD PTR [esi+0x54]   ; 書込先 = *(esi+0x54)"}
  - {target: 0xfcb, status: hypothesis, text: "59340b: 68 cb 0f 00 00        push   0xfcb"}
  - {target: 0x58ceb0, status: hypothesis, text: "593410: e8 9b 9a ff ff        call   0x58ceb0          ; SetFloat(*(esi+0x54), 0xFCB)"}
  - {target: 0x593370, status: hypothesis, text: "- 該当: `0x593370` / `0x59DB70` / `0x5BC770`。読んだ寸法を別オブジェクトへそのまま複写（親/兄弟の再計量）。"}
  - {target: 0xfcb, status: hypothesis, text: "597db8: 68 cb 0f 00 00        push   0xfcb"}
  - {target: 0x588bd0, status: hypothesis, text: "597dbf: e8 0c 0e ff ff        call   0x588bd0          ; read 0xFCB"}
  - {target: 0xA2FAA0, status: hypothesis, text: "597dc4: dc 0d a0 fa a2 00     fmul   QWORD PTR [0xA2FAA0]  ; ×0.5"}
  - {target: 0xfcb, status: hypothesis, text: "597e3e: 68 cb 0f 00 00        push   0xfcb"}
  - {target: 0x58ceb0, status: hypothesis, text: "597e43: e8 68 50 ff ff        call   0x58ceb0          ; SetFloat 子 [esi+0x34] へ"}
  - {target: 0x597D00, status: hypothesis, text: "- 該当: `0x597D00` / `0x5A1990` / `0x5A9C40` / `0x5AE560` / `0x5B1660` / `0x5B4230` / `0x5B4A10` / `0x5B4E10`（4 site） / `0x5B6C90` / `0x5C2790` / `0x5CF770` / `0x5D0560` / `0x5D3470` / `0x5D4260` / `0x5D7780` / `0x5D8A40` / `0x5DBBD0`。控除後の寸法を子/兄弟へ設定＝**兄弟要素のレイアウト**。"}
  - {target: 0x597D00, status: hypothesis, text: "- 特に `0x597D00`/`0x5A9C40`/`0x5B1660` は v721 A-6/A-8 の **justify==2 判定 consumer**（`fcomp [0xA379B4]`＝2.0）と同一関数で、子タイルの `0xFCB` を書く（`[確定(命令)]`、v721）。"}
  - {target: 0xFB3, status: hypothesis, text: "**型 III — スクロール比率（`fca` を分母に `fdivr`、[0,1] clamp 後 `0xFB3`/`0xFB7` を書く）**"}
  - {target: 0xfca, status: hypothesis, text: "5cebf2: 68 ca 0f 00 00        push   0xfca"}
  - {target: 0x588bd0, status: hypothesis, text: "5cebfb: e8 d0 9f fb ff        call   0x588bd0          ; read 0xFCA"}
  - {target: 0x8, status: hypothesis, text: "5cec00: dc 7c 24 08           fdivr  QWORD PTR [esp+0x8]   ; (pos) / height"}
  - {target: 0xA2FC68, status: hypothesis, text: "5cec04: dc 1d 68 fc a2 00     fcomp  QWORD PTR [0xA2FC68]"}
  - {target: 0xfb7, status: hypothesis, text: "5ced12: 68 b7 0f 00 00        push   0xfb7"}
  - {target: 0x58ceb0, status: hypothesis, text: "5ced17: e8 94 e1 fb ff        call   0x58ceb0          ; SetFloat(0xFB7)"}
  - {target: 0xFB3, status: hypothesis, text: "- 該当（`fca` を分母に clamp→`0xFB3`/`0xFB7`）: `0x5CEB70`（4） / `0x5D0810`（4） / `0x5D2D80`（4） / `0x5D7950`（4） / `0x5D9DA0`（4）。加えて `0x596760` / `0x5A1B70` / `0x5D4420` / `0x5D5790` / `0x5D8D60` は同型の `fdivr`→[0,1] clamp（`0xFB3`/戻り値）。→ **スクロール範囲／つまみ位置**。"}
  - {target: 0xfcb, status: hypothesis, text: "591e10: 68 cb 0f 00 00        push   0xfcb"}
  - {target: 0x588bd0, status: hypothesis, text: "591e1b: e8 b0 6d ff ff        call   0x588bd0          ; read 0xFCB（直前 0x591E0E fchs）"}
  - {target: 0xfca, status: hypothesis, text: "591e24: 68 ca 0f 00 00        push   0xfca"}
  - {target: 0x588bd0, status: hypothesis, text: "591e2b: e8 a0 6d ff ff        call   0x588bd0          ; read 0xFCA"}
  - {target: 0x591DC0, status: hypothesis, text: "- 該当: `0x591DC0`（vtable `0xA69140`＝クラス **RECT** の render。`fchs` で負幅→矩形） / `0x592A70`（vtable `0xA6AF44`＝クラス **WINDOW** の render。同型） / `0x5B91E0` / `0x5BA4D0`（`fmul [0xA2FAA0]`＝×0.5 スケール） / `0x5B0E70` / `0x5BACB0`。→ **自要素の描画矩形/スケール**。"}
  - {target: 0x58E870, status: hypothesis, text: "- `0x58E870`（3＋3）は子/自身の `fca`/`fca` を局所へ `fstp` し、他の trait（`0xFA4`/`0xFA1`/`0xFD2`/`0xFCF`/`0xFDA`/`0xFD9` 等）と合成して境界を積む measure ヘルパ。→ **親/祖先の計量**。"}
  - {target: 00592390, status: hypothesis, text: "- writer ＝ `FUN_00592390`（TileText render、vtable `0xA6AEC4` slot+0x08、直接 caller 0）。型 IV の `0x591DC0`（RECT render、slot+0x08）・`0x592A70`（WINDOW render、slot+0x08）は **writer と同帯（`0x591xxx..0x592xxx`）の別クラス render**。"}
  - {target: 0xFCA, status: hypothesis, text: "- **`0xFCA`(height)/`0xFCB`(width) は per-element の可変状態として保持必須**。読み手は 83 site・37 関数（scroll 比率 10 / サイズ伝播・控除 20 / 矩形・measure 7）に広がり、**write 側も TileText 以外に 20＋20＋（int 2＋2）site** あるため、TEXT 専用の一時値ではなく要素共通の公開 trait（XML 属性名 `height`/`width`）。"}
  - {target: 0xFCA, status: hypothesis, text: "- **writer は「計測結果を自身の `0xFCA`/`0xFCB` に書き戻す」だけで、同フレーム内に自己消費は無い**。port では要素の計測完了時に `height`/`width` を確定値へ更新し、layout/scroll の消費者が後段（次フレームまたは後続の兄弟処理）でその状態を読む構造を再現する。`推定:`"}
  - {target: 0x588BD0, status: hypothesis, text: "| 1 読み手全件 | `call 0x588BD0` 83 site／37 関数（`0xFCA` 49＋`0xFCB` 34）。§4 表 | `[確定(命令)]` |"}
  - {target: 0xFB3, status: hypothesis, text: "| 2 用途 | スクロール範囲（`fca` 分母・[0,1] clamp→`0xFB3`/`0xFB7`）10 関数／兄弟・親のサイズ伝播と控除 20 関数／自矩形・scale 6 関数／measure 積算 1 | `[部分確定]` |"}
  - {target: 0x592390, status: hypothesis, text: "| 3 writer 自己読み | writer 本体（`0x592390..0x592A5F`）の `0xFCA`/`0xFCB` read = **0 件**（write 2 のみ） | `[確定(命令)(negative)]` |"}
  - {target: 0xFCA, status: hypothesis, text: "- **探索パターン**（`objdump_text.txt` 全文、即値 grep）: `68 ca 0f 00 00`（`push 0xFCA`）= 73 件、`68 cb 0f 00 00`（`push 0xFCB`）= 57 件。直後 call 先で read/write/name/int へ全件分類（§1）。**0 件ではなく、read は 49＋34。**"}
  - {target: 0xFCB, status: hypothesis, text: "- **「`0xFCB` の読み手は writer と同じ関数内（自己読み）だけか」→ 否定**。writer `0x592390` 内の read = 0 件、83 read はすべて他関数。外部消費者あり。`[確定(命令)(negative)]`"}
  - {target: 0xF, status: hypothesis, text: "- **「`push 0xF**` は常に read」→ 否定**: `0x58CEB0`（write）・`0x57D300`（int write）・`0x58A0A0`（名前登録）が混在。方向は直後 call 先で決まる。`[確定(命令)(negative)]`"}
  - {target: 0x592951, status: hypothesis, text: "- **関数境界復元のアンカー**: `0x592951`（writer）→ 先頭 `0x592390` が v740 と一致。`0x58EE8B` → `0x58E870`（zword function_at の speculative 先頭と一致）。境界検出は 1 箇所ずれれば他もずれるため、この一致が表全体の検算。"}
  - {target: 00592390, status: hypothesis, text: "- **既存 doc との不一致（code が正）**: `tmp/re/v721_text_draw_canon.md` §2 は render（`FUN_00592390`）が `0xFCB`(width)/`0xFCA`(height) を「読む」と列挙するが、実測では render 内の `push 0xFCB`/`0xFCA` は **write 2 件のみで read は 0 件**。同節の trait 列挙は read/write を混在させている。"}
  - {target: 0x592390, status: hypothesis, text: "- **フレーム関係の実測**: writer `0x592390` と各 reader の dispatch 順（同一更新走査での前後）。vtable 経由のため静的には出ない。→ 要ランタイムトレース。"}
  - {target: 0x28, status: hypothesis, text: "- **site ごとの「読む相手」が TileText か**: 型 I/II の読取元（`edi`/`[esi+0x28]`/`[esi+0x34]` 等）が当該 TileText かを結ぶデータフロー。v721 §A-8 は `0x597D00`/`0x5A9C40`/`0x5B1660` を TileText consumer と `[部分確定]` で確定済み、他は未確定。"}
  - {target: 0x5B0E70, status: hypothesis, text: "- **型 IV のうち `0x5B0E70`/`0x5BACB0`** の `0xFCA`/`0xFCB` の用途（`0x9828C0` 丸め→除算。スクロール成分か画面スケールか）。"}
  - {target: 0x591DC0, status: hypothesis, text: "- **各 reader のクラス名**: vtable が確認できたのは `0x591DC0`＝`0xA69140`（RECT）、`0x592A70`＝`0xA6AF44`（WINDOW）。他は vtable 先頭/末尾検出が string データで途切れ、クラス名を一意化できていない。"}
  - {target: 0x58E870, status: hypothesis, text: "- **`0x58E870` が積算する境界の最終消費点**（親 rect か clipwindow か）。"}
  - {target: 0xFCA, status: hypothesis, text: "- 前提: v740（`0xFCA`/`0xFCB` write site と分岐 A/B）、v739（render の `[esp+X]` read 41/lea 9、末尾 write）、v721（TileText vtable `0xA6AEC4` slot+0x08=render、justify consumer 3 関数）、v746（`0x588B80`=`bIsNum`）。"}
  - {target: 0x588BD0, status: hypothesis, text: "- 本便: 即値 `68 ca 0f 00 00`/`68 cb 0f 00 00` の全域 grep（73/57）→ 直後 call 先分類（read 83／write 41／name 2／int 4）。getter `0x588BD0` 本体、writer 末尾、reader 37 関数の前後命令を objdump 実読。関数境界は `int3` パディング復元＋ v740/zword で検算。"}
  - {target: 0xFCA, status: hypothesis, text: "- **結論: `0xFCA`(height)/`0xFCB`(width) の読み手は 83 site／37 関数で、writer の自己読みは 0。用途はスクロール範囲・兄弟/親のサイズ伝播・自矩形の 3 系。フレーム関係は命令では断定不可（要トレース）。port は per-element 状態として保持必須。**"}
  - {target: 0xFCA, status: hypothesis, text: "- 台帳追記用: `v757 | 0xFCA/0xFCB 後読み | grep 68 ca/cb 73/57 → read 83(49+34)/37fn, write 41, name 2, int 4 | getter=0x588BD0(GetFloat,ret4), writer=0x592390(TileText render) 自己read=0 | 用途=scroll(fca分母→0xFB3/0xFB7)10/伝播控除20/矩形6/measure1 | frame=未確定 | port=状態必須`"}
値表: claims.tsv#41832-41948, targets.tsv

# v757 — TileText が描画時に書く `0xFCA`(height)/`0xFCB`(width) の後読み消費者

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。冒頭で再確認済み。
- 正典: `/mnt/d/re/objdump_text.txt`（2,278,001 行）＋ `/mnt/d/re/addr_index.tsv`。命令読みは objdump 正、網羅は即値 grep。
- writer（確定済み）: `FUN_00592390`（`0x592390..0x592A5F`）＝ **TileText render**（vtable `0xA6AEC4` slot+0x08。RTTI locator は data `0xA6AEC0`）。末尾 `0x59293D`/`0x592951` で `0xFCB`/`0xFCA` を SetFloat。
- 本便の範囲: 「その後読み」の全件と用途・フレーム関係・port 要件。writer 本体の分岐は v740/v739 の再走。
- 判定語: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 1. 即値 grep の件数（探索パターンと総数）`[確定(命令)]`

`0xFCB`=`68 cb 0f 00 00`、`0xFCA`=`68 ca 0f 00 00` を `objdump_text.txt` 全体から即値 grep し、直後の `call` 先で分類した（全件走査）。

| push 即値 | 総数 | read（`call 0x588BD0`） | write（`call 0x58CEB0`） | 名前登録（`call 0x58A0A0`） | int write（`call 0x57D300`） |
|---|---:|---:|---:|---:|---:|
| `push 0xFCA`（`68 ca 0f 00 00`） | 73 | 49 | 21 | 1 | 2 |
| `push 0xFCB`（`68 cb 0f 00 00`） | 57 | 34 | 20 | 1 | 2 |

- **読み手 = `call 0x588BD0` の 83 site（49＋34）／37 関数**。これが本便の対象。
- `call 0x58CEB0` は write（SetFloat）、`call 0x57D300` も write（int→float SetFloat。§5）、`call 0x58A0A0` は trait 名登録（§5）。**read ではない**。
- 参考（対象外）: `push 0xFCA/0xFCB` の「存在チェック」`0x588B80`（`v746` で `bIsNum` 判定と確定）は値を返さないため読み手に数えない。

### 2. getter `0x588BD0` = GetFloat の同定 `[確定(命令)]`

```
588bd0: 8b 41 18              mov    eax,DWORD PTR [ecx+0x18]   ; [this+0x18] = trait 木の根
588bd3: 85 c0                 test   eax,eax
588bd6: 74 1e                 je     0x588bf6                    ; 空 → fldz
588be0: 8b 50 08              mov    edx,DWORD PTR [eax+0x8]
588be6: 0f b7 4a 18           movzx  ecx,WORD PTR [edx+0x18]     ; ノードの trait id
588bea: 3b ce                 cmp    ecx,esi                     ; esi = 引数 trait id
588bee: 74 0c                 je     0x588bfc                    ; 一致 → fld [edx+0x4]
588bf6: d9 ee                 fldz                               ; 未登録 → 0.0f
588bfc: d9 42 04              fld    DWORD PTR [edx+0x4]         ; 値
588bf9: c2 04 00              ret    0x4                         ; stdcall 1 引数（trait id）
```

- `ret 4`＝1 引数 stdcall。呼び出しは常に `push <trait id>; mov ecx,<obj>; call 0x588BD0` の形で、**戻り float**（FPU スタック）。未登録は `fldz`（0.0f）。`[確定(命令)]`
- 文字列版は `0x588C10`（GetString、`ret 4`）。§5 の名前登録とは別関数。

### 3. writer は自分の `0xFCA`/`0xFCB` を読まない `[確定(命令)(negative)]`

```
59293d: 68 cb 0f 00 00        push   0xfcb
592942: e8 69 a5 ff ff        call   0x58ceb0          ; SetFloat(0xFCB)
592951: 68 ca 0f 00 00        push   0xfca
592956: e8 55 a5 ff ff        call   0x58ceb0          ; SetFloat(0xFCA)
```

- `FUN_00592390` 本体（`0x592390..0x592A5F`）内の `push 0xFCA/0xFCB` は **上記 2 件の write のみで、`call 0x588BD0` を伴う read は 0 件**。writer は自分の値を再読しない。
- 直後の後処理（`0x59295B` 以降）は flag 設定（`or [esi+0x2C],1` / `,0x200`）、render node 更新（`call 0x707980` / `0x707610` / `0x6FF8A0`）、子 vtable `[edx+0x84]` 呼び出しのみで、`0xFCA`/`0xFCB` の再読も再レイアウト呼び出しも無い。`[確定(命令)]`
- → 読み手はすべて **別関数**。自己読み仮説は成立しない（→ 陰性対照）。

### 4. 読み手 37 関数（site 数）`[確定(命令)]`

| 所属関数 | `0xFCA` read | `0xFCB` read | 計 |
|---|---:|---:|---:|
| `0x58E870` | 3 | 3 | 6 |
| `0x591DC0` | 1 | 1 | 2 |
| `0x592A70` | 1 | 1 | 2 |
| `0x593370` | 1 | 1 | 2 |
| `0x596760` | 1 | 0 | 1 |
| `0x597D00` | 1 | 2 | 3 |
| `0x59DB70` | 0 | 1 | 1 |
| `0x5A1990` | 1 | 1 | 2 |
| `0x5A1B70` | 1 | 0 | 1 |
| `0x5A9C40` | 1 | 2 | 3 |
| `0x5AE560` | 1 | 1 | 2 |
| `0x5B0E70` | 0 | 1 | 1 |
| `0x5B1660` | 1 | 2 | 3 |
| `0x5B4230` | 0 | 1 | 1 |
| `0x5B4A10` | 0 | 1 | 1 |
| `0x5B4E10` | 0 | 4 | 4 |
| `0x5B6C90` | 2 | 1 | 3 |
| `0x5B91E0` | 1 | 1 | 2 |
| `0x5BA4D0` | 1 | 1 | 2 |
| `0x5BACB0` | 1 | 0 | 1 |
| `0x5BC770` | 1 | 1 | 2 |
| `0x5C2790` | 0 | 1 | 1 |
| `0x5CEB70` | 4 | 0 | 4 |
| `0x5CF770` | 1 | 1 | 2 |
| `0x5D0560` | 1 | 1 | 2 |
| `0x5D0810` | 4 | 0 | 4 |
| `0x5D2D80` | 4 | 0 | 4 |
| `0x5D3470` | 1 | 1 | 2 |
| `0x5D4260` | 1 | 1 | 2 |
| `0x5D4420` | 1 | 0 | 1 |
| `0x5D5790` | 1 | 0 | 1 |
| `0x5D7780` | 1 | 1 | 2 |
| `0x5D7950` | 4 | 0 | 4 |
| `0x5D8A40` | 1 | 1 | 2 |
| `0x5D8D60` | 1 | 0 | 1 |
| `0x5D9DA0` | 4 | 0 | 4 |
| `0x5DBBD0` | 1 | 1 | 2 |
| **計 37 関数** | **49** | **34** | **83** |

- 関数境界は objdump の `int3`（`0xCC`）パディング直後の非 `int3` 命令を関数先頭として復元（自己検証: writer `0x592951` → 関数先頭 `0x592390` で v740 と一致）。
- 多くは vtable メソッド（直接 `call` 無し）。直接 caller を持つのは `0x58E870` のみ（12 関数から: `0x5798F0` / `0x57D3F0` / `0x57D940` / `0x581CC0` / `0x5821F0` / `0x583E60` / `0x583F40` / `0x58FBA0` / `0x593690` / `0x59E680` / `0x5B91E0` / `0x5BA4D0`）。

### 5. `0xFCB`/`0xFCA` を read しない 2 種（用途の切り分け）`[確定(命令)]`

- **名前登録 `0x58A0A0`（1＋1 site）**: `FUN_0058A1C0` 内で `push <trait>; push <文字列>; mov ecx,esi; call 0x58A0A0`。定数文字列を実読すると `0xFCA`→`0xA6A4A0`＝`"height"`、`0xFCB`→`0xA6A2F0`＝`"width"`（生 `68 ca 0f 00 00` @`0x58AB1C`、`68 cb 0f 00 00` @`0x58AE4C`）。→ **XML 属性名の登録のみで値 read ではない**。
- **int write `0x57D300`（2＋2 site）**: `0x57D300` は `fild [esp+8]`→負なら `fadd [0xA2FC78]`→`push ecx; fstp [esp]; push <trait>; call 0x58CEB0`＝ **int→float で SetFloat する write ラッパ**（生 `68 cb 0f 00 00` @`0x5B9466`）。→ read ではない。`FUN_005B91E0` 内の該当 4 site は書き手側。

### 6. 読み手の用途（4 型）`[確定(命令)]`／分類は `[部分確定]`

型 X は「読む相手」が `ecx` の指すオブジェクトで決まる。site の前後命令で判定。

**型 I — サイズ伝播（子/相手の fcb・fca を読んで別要素へ SetFloat、演算なし）**

```
5933f8: 68 cb 0f 00 00        push   0xfcb
5933ff: e8 cc 57 ff ff        call   0x588bd0          ; read 0xFCB of edi
593405: 8b 4e 54              mov    ecx,DWORD PTR [esi+0x54]   ; 書込先 = *(esi+0x54)
59340b: 68 cb 0f 00 00        push   0xfcb
593410: e8 9b 9a ff ff        call   0x58ceb0          ; SetFloat(*(esi+0x54), 0xFCB)
```

- 該当: `0x593370` / `0x59DB70` / `0x5BC770`。読んだ寸法を別オブジェクトへそのまま複写（親/兄弟の再計量）。
- `[部分確定]`（読む相手＝TileText かは site ごとのデータフロー未確定。§A-8 の justify consumer と同族）。

**型 II — マージン控除（読んで `fsub`/`fsubr` して SetFloat）**

```
597db8: 68 cb 0f 00 00        push   0xfcb
597dbf: e8 0c 0e ff ff        call   0x588bd0          ; read 0xFCB
597dc4: dc 0d a0 fa a2 00     fmul   QWORD PTR [0xA2FAA0]  ; ×0.5
597e3e: 68 cb 0f 00 00        push   0xfcb
597e43: e8 68 50 ff ff        call   0x58ceb0          ; SetFloat 子 [esi+0x34] へ
```

- 該当: `0x597D00` / `0x5A1990` / `0x5A9C40` / `0x5AE560` / `0x5B1660` / `0x5B4230` / `0x5B4A10` / `0x5B4E10`（4 site） / `0x5B6C90` / `0x5C2790` / `0x5CF770` / `0x5D0560` / `0x5D3470` / `0x5D4260` / `0x5D7780` / `0x5D8A40` / `0x5DBBD0`。控除後の寸法を子/兄弟へ設定＝**兄弟要素のレイアウト**。
- 特に `0x597D00`/`0x5A9C40`/`0x5B1660` は v721 A-6/A-8 の **justify==2 判定 consumer**（`fcomp [0xA379B4]`＝2.0）と同一関数で、子タイルの `0xFCB` を書く（`[確定(命令)]`、v721）。

**型 III — スクロール比率（`fca` を分母に `fdivr`、[0,1] clamp 後 `0xFB3`/`0xFB7` を書く）**

```
5cebf2: 68 ca 0f 00 00        push   0xfca
5cebfb: e8 d0 9f fb ff        call   0x588bd0          ; read 0xFCA
5cec00: dc 7c 24 08           fdivr  QWORD PTR [esp+0x8]   ; (pos) / height
5cec04: dc 1d 68 fc a2 00     fcomp  QWORD PTR [0xA2FC68]
5ced12: 68 b7 0f 00 00        push   0xfb7
5ced17: e8 94 e1 fb ff        call   0x58ceb0          ; SetFloat(0xFB7)
```

- 該当（`fca` を分母に clamp→`0xFB3`/`0xFB7`）: `0x5CEB70`（4） / `0x5D0810`（4） / `0x5D2D80`（4） / `0x5D7950`（4） / `0x5D9DA0`（4）。加えて `0x596760` / `0x5A1B70` / `0x5D4420` / `0x5D5790` / `0x5D8D60` は同型の `fdivr`→[0,1] clamp（`0xFB3`/戻り値）。→ **スクロール範囲／つまみ位置**。

**型 IV — 自寸法の矩形化・スケール（自 `fca`/`fcb`（`fchs` あり）で rect/scale を作る）**

```
591e10: 68 cb 0f 00 00        push   0xfcb
591e1b: e8 b0 6d ff ff        call   0x588bd0          ; read 0xFCB（直前 0x591E0E fchs）
591e24: 68 ca 0f 00 00        push   0xfca
591e2b: e8 a0 6d ff ff        call   0x588bd0          ; read 0xFCA
```

- 該当: `0x591DC0`（vtable `0xA69140`＝クラス **RECT** の render。`fchs` で負幅→矩形） / `0x592A70`（vtable `0xA6AF44`＝クラス **WINDOW** の render。同型） / `0x5B91E0` / `0x5BA4D0`（`fmul [0xA2FAA0]`＝×0.5 スケール） / `0x5B0E70` / `0x5BACB0`。→ **自要素の描画矩形/スケール**。
- `0x58E870`（3＋3）は子/自身の `fca`/`fca` を局所へ `fstp` し、他の trait（`0xFA4`/`0xFA1`/`0xFD2`/`0xFCF`/`0xFDA`/`0xFD9` 等）と合成して境界を積む measure ヘルパ。→ **親/祖先の計量**。

型別集計（37 関数）: 型 I 3 / 型 II 17 / 型 III 10 / 型 IV 6 / 型 V（measure 積算）1。`[部分確定]`

### 7. フレーム関係（writer site と reader site の位置関係）`[確定(命令)]`＋`[未確定]`

- writer ＝ `FUN_00592390`（TileText render、vtable `0xA6AEC4` slot+0x08、直接 caller 0）。型 IV の `0x591DC0`（RECT render、slot+0x08）・`0x592A70`（WINDOW render、slot+0x08）は **writer と同帯（`0x591xxx..0x592xxx`）の別クラス render**。
- writer は関数末尾で書き、本体に read は 0。読み手は **すべて別関数**（多くは vtable メソッド＝framework の更新/描画走査で dispatch）。→ **writer の呼び出し内で read されることはない**。`[確定(命令)]`
- 「同一フレームか次フレームか」は **命令の位置関係では断定できない**: writer・reader とも vtable dispatch で、その走査順（同一更新ループでどのタイルを先に処理するか）は静的解析に出ない。→ `[未確定]`（要ランタイムトレース）。
- 構造からの `推定`: writer は render 末尾で書く。型 II/III（親/兄弟・scroll）の読み手が同一フレームで新値を読むには「同一走査で writer より後に dispatch される」必要があり、container の計量は render 前段に回るのが自然。→ **container/scroll 系は次フレーム、後続処理の兄弟は同一フレーム**が有力。`推定:`（命令では確定しない）。

### 8. port 要件（2 行）

- **`0xFCA`(height)/`0xFCB`(width) は per-element の可変状態として保持必須**。読み手は 83 site・37 関数（scroll 比率 10 / サイズ伝播・控除 20 / 矩形・measure 7）に広がり、**write 側も TileText 以外に 20＋20＋（int 2＋2）site** あるため、TEXT 専用の一時値ではなく要素共通の公開 trait（XML 属性名 `height`/`width`）。
- **writer は「計測結果を自身の `0xFCA`/`0xFCB` に書き戻す」だけで、同フレーム内に自己消費は無い**。port では要素の計測完了時に `height`/`width` を確定値へ更新し、layout/scroll の消費者が後段（次フレームまたは後続の兄弟処理）でその状態を読む構造を再現する。`推定:`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 読み手全件 | `call 0x588BD0` 83 site／37 関数（`0xFCA` 49＋`0xFCB` 34）。§4 表 | `[確定(命令)]` |
| 2 用途 | スクロール範囲（`fca` 分母・[0,1] clamp→`0xFB3`/`0xFB7`）10 関数／兄弟・親のサイズ伝播と控除 20 関数／自矩形・scale 6 関数／measure 積算 1 | `[部分確定]` |
| 3 writer 自己読み | writer 本体（`0x592390..0x592A5F`）の `0xFCA`/`0xFCB` read = **0 件**（write 2 のみ） | `[確定(命令)(negative)]` |
| 4 同一フレームか | 命令では断定不可。writer の呼び出し内 read は 0（確定）。frame 跨ぎは `[未確定]`（`推定:` container=次フレーム／後続兄弟=同一フレーム） | `[未確定]` |
| 5 port | 状態として保持必須（per-element trait `height`/`width`）。計測完了時に更新し layout/scroll が後段で読む | `[部分確定]` |

---

## 陰性対照

- **探索パターン**（`objdump_text.txt` 全文、即値 grep）: `68 ca 0f 00 00`（`push 0xFCA`）= 73 件、`68 cb 0f 00 00`（`push 0xFCB`）= 57 件。直後 call 先で read/write/name/int へ全件分類（§1）。**0 件ではなく、read は 49＋34。**
- **「`0xFCB` の読み手は writer と同じ関数内（自己読み）だけか」→ 否定**。writer `0x592390` 内の read = 0 件、83 read はすべて他関数。外部消費者あり。`[確定(命令)(negative)]`
- **「`push 0xF**` は常に read」→ 否定**: `0x58CEB0`（write）・`0x57D300`（int write）・`0x58A0A0`（名前登録）が混在。方向は直後 call 先で決まる。`[確定(命令)(negative)]`
- **関数境界復元のアンカー**: `0x592951`（writer）→ 先頭 `0x592390` が v740 と一致。`0x58EE8B` → `0x58E870`（zword function_at の speculative 先頭と一致）。境界検出は 1 箇所ずれれば他もずれるため、この一致が表全体の検算。
- **既存 doc との不一致（code が正）**: `tmp/re/v721_text_draw_canon.md` §2 は render（`FUN_00592390`）が `0xFCB`(width)/`0xFCA`(height) を「読む」と列挙するが、実測では render 内の `push 0xFCB`/`0xFCA` は **write 2 件のみで read は 0 件**。同節の trait 列挙は read/write を混在させている。

---

## 未確認

- **フレーム関係の実測**: writer `0x592390` と各 reader の dispatch 順（同一更新走査での前後）。vtable 経由のため静的には出ない。→ 要ランタイムトレース。
- **site ごとの「読む相手」が TileText か**: 型 I/II の読取元（`edi`/`[esi+0x28]`/`[esi+0x34]` 等）が当該 TileText かを結ぶデータフロー。v721 §A-8 は `0x597D00`/`0x5A9C40`/`0x5B1660` を TileText consumer と `[部分確定]` で確定済み、他は未確定。
- **型 IV のうち `0x5B0E70`/`0x5BACB0`** の `0xFCA`/`0xFCB` の用途（`0x9828C0` 丸め→除算。スクロール成分か画面スケールか）。
- **各 reader のクラス名**: vtable が確認できたのは `0x591DC0`＝`0xA69140`（RECT）、`0x592A70`＝`0xA6AF44`（WINDOW）。他は vtable 先頭/末尾検出が string データで途切れ、クラス名を一意化できていない。
- **`0x58E870` が積算する境界の最終消費点**（親 rect か clipwindow か）。

---

## 来歴

- 前提: v740（`0xFCA`/`0xFCB` write site と分岐 A/B）、v739（render の `[esp+X]` read 41/lea 9、末尾 write）、v721（TileText vtable `0xA6AEC4` slot+0x08=render、justify consumer 3 関数）、v746（`0x588B80`=`bIsNum`）。
- 本便: 即値 `68 ca 0f 00 00`/`68 cb 0f 00 00` の全域 grep（73/57）→ 直後 call 先分類（read 83／write 41／name 2／int 4）。getter `0x588BD0` 本体、writer 末尾、reader 37 関数の前後命令を objdump 実読。関数境界は `int3` パディング復元＋ v740/zword で検算。
- **結論: `0xFCA`(height)/`0xFCB`(width) の読み手は 83 site／37 関数で、writer の自己読みは 0。用途はスクロール範囲・兄弟/親のサイズ伝播・自矩形の 3 系。フレーム関係は命令では断定不可（要トレース）。port は per-element 状態として保持必須。**
- 台帳追記用: `v757 | 0xFCA/0xFCB 後読み | grep 68 ca/cb 73/57 → read 83(49+34)/37fn, write 41, name 2, int 4 | getter=0x588BD0(GetFloat,ret4), writer=0x592390(TileText render) 自己read=0 | 用途=scroll(fca分母→0xFB3/0xFB7)10/伝播控除20/矩形6/measure1 | frame=未確定 | port=状態必須`
