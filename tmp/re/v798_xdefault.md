id: v798
title: v798 — `xdefault`(0xFF0) の全 XML site・`0x57FB8C` 帯の分岐・slot4 の意味
claim: 規約: 断定 [確定(アドレス)]／[部分確定]／[推測]。命令は「アドレス / 生バイト / ニーモニック」。
status: confirmed
kind: 確定
targets: 0xFF0, 0xFA8, 0xFDD, 0xA2FAA8, 0x57FB8C, 0x57de50, 0x57fbc9, 0x588bd0, 0x58A0A0, 0x58ceb0, 0x57FBF1, 0x57d300
evidence: 確定(命令), 確定, 部分確定, 推測
created: 2026-12-09
split: none
claims:
  - {target: 0xFF0, status: hypothesis, text: "# v798 — `xdefault`(0xFF0) の全 XML site・`0x57FB8C` 帯の分岐・slot4 の意味"}
  - {target: 0x57F9F0, status: hypothesis, text: "- 目的: v792 §3 の続き。クリックハンドラ `0x57F9F0` の **`0x57FB8C` 帯（`xdefault` 経路）** を全文読み、(1) `xdefault`(0xFF0) の全 XML site、(2) 同帯の分岐条件、(3) slot4（`[Menu vtable+0x10]`）の意味 を確定する。"}
  - {target: 0x400000, status: hypothesis, text: "- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt`（`Oblivion.exe`, md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`, ImageBase `0x400000`）＋ exe 直読（vtable `0xA6xxxx` / trait 名表 `0x58A0A0` / 定数 `0xA2FAA8`）。XML = `tools/BSAFileExtractor/extracted/menus/`。`app/` `rust/` `tools/` 非接触・読み取り専用・git commit なし。"}
  - {target: 0x58A0A0, status: hypothesis, text: "| trait id | 名 | 登録命令（`call 0x58A0A0` は名前→値表への挿入） |"}
  - {target: 0xFF0, status: hypothesis, text: "| 0xFF0 | `xdefault` | `58af29: 68 f0 0f 00 00 push 0xff0` / `58af2e: 68 50 a2 a6 00 push 0xa6a250 \"xdefault\"` |"}
  - {target: 0xFE1, status: hypothesis, text: "| 0xFE1 | `clicked` | `58a9d9: push 0xfe1` / `58a9de: 68 5c a5 a6 00 push 0xa6a55c \"clicked\"` |"}
  - {target: 0xFDD, status: hypothesis, text: "| 0xFDD | `mouseover` | `58abb5: push 0xfdd` / `58abba: 68 48 a4 a6 00 push 0xa6a448 \"mouseover\"` |"}
  - {target: 0xFA8, status: hypothesis, text: "| 0xFA8 | `id` | `58ab2d: push 0xfa8` / `58ab32: 68 9c a4 a6 00 push 0xa6a49c \"id\"` |"}
  - {target: 0x58a0a0, status: hypothesis, text: "- `0x58a0a0`: 第1引数=名前（`58a0c2 mov edi,[esp+0x1c]`）、第2引数=値（`58a158` で map `0xb13bc4` へ挿入）。→ **`0xFF0=\"xdefault\"` `[確定(0x58af29)]`**、`0xFDD=\"mouseover\"` `[確定(0x58abb5)]`。"}
  - {target: 0x588bd0, status: hypothesis, text: "- `0x588bd0(tile, trait)`: `[ecx+0x18]` の表を trait id で線形探索し float を返す。**未登録なら `fldz`＝0.0**（`588bf6: d9 ee fldz`）`[確定(0x588bf6)]`。"}
  - {target: 0x58ceb0, status: hypothesis, text: "- `0x58ceb0(tile, trait, float)`: `0x58b220` で探索後 `0x58ca00` で格納 `[確定(0x58ceb0)]`。"}
  - {target: 0x57FB8C, status: hypothesis, text: "### F3. `0x57FB8C` 帯（`xdefault` 経路）の全文と分岐"}
  - {target: 0x57fb23, status: hypothesis, text: "- 入口ゲート: `0x57fb23: 8b 44 24 18 mov eax,[esp+0x18]`（=arg2）, `0x57fb27: 3d dd 0f 00 00 cmp eax,0xfdd`, `0x57fb38: 0f 85 e9 00 00 00 jne 0x57fc27`。→ **arg2==0xFDD（mouseover）のとき本帯（`0x57fb3e`→`0x57fb8c`）を通る**。arg2==0xFE1（clicked）は `0x57fc27` 帯（slot3）。`[確定(0x57fb27)]`"}
  - {target: 0x5847e2, status: hypothesis, text: "- 呼び出し元の実例 `0x5847e2..0x5847f9`: `push 0x0` / `0x5847e4: 68 dd 0f 00 00 push 0xfdd` / `push 0x0` / `push 0x1` / `push 0x0` / `call 0x582160` / … / `call 0x57f9f0`。→ arg2=0xFDD。`[確定(0x5847e4)]`"}
  - {target: 0x57FB8C, status: hypothesis, text: "- 帯の全文（`0x57FB8C`〜`0x57FC10`）:"}
  - {target: 0xff0, status: hypothesis, text: "| `57fb8c` | `68 f0 0f 00 00` | `push 0xff0` |"}
  - {target: 0x88, status: hypothesis, text: "| `57fb93` | `89 be 88 00 00 00` | `mov [esi+0x88],edi` |"}
  - {target: 0x588bd0, status: hypothesis, text: "| `57fb99` | `e8 32 90 00 00` | `call 0x588bd0` |"}
  - {target: 0xa2faa8, status: hypothesis, text: "| `57fb9e` | `d8 1d a8 fa a2 00` | `fcomp DWORD PTR ds:0xa2faa8` |"}
  - {target: 0x41, status: hypothesis, text: "| `57fba6` | `f6 c4 41` | `test ah,0x41` |"}
  - {target: 0x57fbc9, status: hypothesis, text: "| `57fba9` | `75 1e` | `jne 0x57fbc9` |"}
  - {target: 0x8c, status: hypothesis, text: "| `57fbab` | `83 86 8c 00 00 00 01` | `add DWORD PTR [esi+0x8c],0x1` |"}
  - {target: 0x8c, status: hypothesis, text: "| `57fbb2` | `8b 86 8c 00 00 00` | `mov eax,[esi+0x8c]` |"}
  - {target: 0x88, status: hypothesis, text: "| `57fbb8` | `8b 8e 88 00 00 00` | `mov ecx,[esi+0x88]` |"}
  - {target: 0xff0, status: hypothesis, text: "| `57fbbf` | `68 f0 0f 00 00` | `push 0xff0` |"}
  - {target: 0x57d300, status: hypothesis, text: "| `57fbc4` | `e8 37 d7 ff ff` | `call 0x57d300` |"}
  - {target: 0xfdd, status: hypothesis, text: "| `57fbd1` | `68 dd 0f 00 00` | `push 0xfdd` |"}
  - {target: 0x58ceb0, status: hypothesis, text: "| `57fbd6` | `e8 d5 d2 00 00` | `call 0x58ceb0` |"}
  - {target: 0x88, status: hypothesis, text: "| `57fbdb` | `8b 8e 88 00 00 00` | `mov ecx,[esi+0x88]` |"}
  - {target: 0x5898f0, status: hypothesis, text: "| `57fbe1` | `e8 0a 9d 00 00` | `call 0x5898f0` |"}
  - {target: 0x88, status: hypothesis, text: "| `57fbe6` | `8b b6 88 00 00 00` | `mov esi,[esi+0x88]` |"}
  - {target: 0xfa8, status: hypothesis, text: "| `57fbf1` | `68 a8 0f 00 00` | `push 0xfa8` |"}
  - {target: 0x10, status: hypothesis, text: "| `57fbf8` | `83 c7 10` | `add edi,0x10` |"}
  - {target: 0x588bd0, status: hypothesis, text: "| `57fbfb` | `e8 d0 8f 00 00` | `call 0x588bd0` |"}
  - {target: 0x9828c0, status: hypothesis, text: "| `57fc00` | `e8 bb 2c 40 00` | `call 0x9828c0` |"}
  - {target: 0xc, status: hypothesis, text: "| `57fc10` | `c2 0c 00` | `ret 0xc` |"}
  - {target: 0x588bd0, status: hypothesis, text: "- `57fb99: call 0x588bd0` → `GetFloat(child, 0xFF0)`（st0 = 当該タイルの `xdefault`。未設定なら 0.0）。"}
  - {target: 0xa2faa8, status: hypothesis, text: "- `57fb9e: d8 1d a8 fa a2 00 fcomp DWORD PTR ds:0xa2faa8` → `[0xa2faa8]` は exe `.rdata` の実バイト `00 00 00 00` = **float 0.0**（`0xA2FAA8` 直読）。st0 と 0.0 を比較して pop。"}
  - {target: 0x41, status: hypothesis, text: "- `57fba4: df e0 fnstsw ax` / `57fba6: f6 c4 41 test ah,0x41` → `ah & 0x41` は **C3(0x40) | C0(0x01)** を見る。"}
  - {target: 0x57fbc9, status: hypothesis, text: "- `57fba9: 75 1e jne 0x57fbc9`。"}
  - {target: 0x41, status: hypothesis, text: "- x87 比較後の C ビット: `>0`→C3=0,C0=0 / `=0`→C3=1,C0=0 / `<0`→C3=0,C0=1 / NaN→C3=1,C0=1。よって `test ah,0x41` の結果は **`>0` のときだけ 0（ZF=1）**、それ以外は非0（ZF=0）。"}
  - {target: 0x57fbc9, status: hypothesis, text: "- ⇒ **`jne` 不成立（fall-through）は `xdefault > 0.0` のときだけ**。`=0` / `<0` / NaN は `0x57fbc9` へ跳ぶ。**断定: 比較は `GetFloat(child,0xFF0)（xdefault）` と「float 0.0（`[0xa2faa8]`）」で、`xdefault > 0` のとき加算ブロックを実行する。** `[確定(0x57fba9)]`"}
  - {target: 0x57fbab, status: hypothesis, text: "- fall-through 側（`0x57fbab..0x57fbc4`）: `[esi+0x8c]` を +1 し、`0x57d300(child, 0xFF0, counter)` を呼ぶ（`0x57d300` は `fild`＋負数なら `+2^32` 補正して `0x58ceb0` に渡す float 化 setter）＝ **`xdefault` にカウンタ値を書き戻す** `[確定(0x57fbc4)]`。"}
  - {target: 0x57fbc9, status: hypothesis, text: "- 合流点 `0x57fbc9` 以降は **無条件**: `0x57fbd6 call 0x58ceb0(child, 0xFDD, 1.0)`＝**`mouseover` を 1.0 に設定**、続けて slot4 を呼ぶ。→ slot4 呼び出しは「`0x57FB8C` 帯に入れば分岐の結果に依らず必ず実行」。"}
  - {target: 0x57FBF1, status: hypothesis, text: "- **注意（依頼文の住所訂正）**: `0x57FBF1` は条件分岐命令ではなく `push 0xfa8`（slot4 の引数の trait）。**本帯で唯一の条件分岐は `0x57FBA9` の `jne`**。`[確定(0x57fbf1)]`"}
  - {target: 0x10, status: hypothesis, text: "### F4. slot4（`[Menu vtable+0x10]`）の意味"}
  - {target: 0x57fbdb, status: hypothesis, text: "- 呼び出し列（`0x57fbdb..0x57fc0a`）:"}
  - {target: 0x88, status: hypothesis, text: "- `57fbdb mov ecx,[esi+0x88]`（child）→ `57fbe1 call 0x5898f0` で `ebx`=**Menu オブジェクト**（v792 §1 の `0x5898F0`）。"}
  - {target: 0x10, status: hypothesis, text: "- `57fbee mov edi,[ebx]`（Menu vtable）→ `57fbf8 add edi,0x10`（**slot4**）。"}
  - {target: 0xfa8, status: hypothesis, text: "- `57fbf0 push esi`（child）→ `57fbf1 push 0xfa8` → `57fbfb call 0x588bd0` で `GetFloat(child,0xFA8=id)` → `57fc00 call 0x9828c0`（float→int）→ `57fc05 push eax`（id）。"}
  - {target: 0x57fcc4, status: hypothesis, text: "- ⇒ **呼び出し規約 = `slot4(Menu* this, int id, Tile* child)`**（thiscall、id=[esp+4], child=[esp+8]）。slot3 経路（`0x57fcc4: ff d2 call edx`、`0x57fcb2 add ebx,0xc`）も同じ `(Menu, id, child)`。`[確定(0x57fc0a)]`"}
  - {target: 0xA6, status: hypothesis, text: "- slot4 列の検算（exe vtable を `0xA6xxxx` から直読）:"}
  - {target: 0xC, status: hypothesis, text: "| Menu | vtable | slot3 `+0xC` | slot4 `+0x10` | v792 §2.2 |"}
  - {target: 0xA696DC, status: hypothesis, text: "| Menu | `0xA696DC` | `0x60CF60` | `0x60CF60` | 一致 |"}
  - {target: 0xA6B334, status: hypothesis, text: "| BookMenu | `0xA6B334` | `0x595FC0` | `0x60CF60` | 一致 |"}
  - {target: 0xA6D9DC, status: hypothesis, text: "| StatsMenu | `0xA6D9DC` | `0x5DCD70` | `0x5DBBD0` | 一致 |"}
  - {target: 0xA6B1B4, status: hypothesis, text: "| AlchemyMenu | `0xA6B1B4` | `0x595080` | `0x593370` | 一致 |"}
  - {target: 0xA6B49C, status: hypothesis, text: "| ClassMenu | `0xA6B49C` | `0x596FE0` | `0x597170` | 一致 |"}
  - {target: 0xA6BD0C, status: hypothesis, text: "| GameplayMenu | `0xA6BD0C` | `0x5A3860` | `0x5A3B90` | 一致 |"}
  - {target: 0xA6A09C, status: hypothesis, text: "| VideoMenu | `0xA6A09C` | `0x5DF160` | `0x5DDC60` | 一致 |"}
  - {target: 0xc, status: hypothesis, text: "- slot4 ハンドラの実体（代表 6 件。いずれも `(this, id=[esp+4], child=[esp+0xc])`・`ret 0x8`）:"}
  - {target: 0x593370, status: hypothesis, text: "- `0x593370` AlchemyMenu: `id∈{8,9,10,11}` または `id==2` のとき `[esi+0x54]`（プレビュー枠）へ child の trait（`0xFE0`/`0xFCB`/`0xFCA` 等）を転記。"}
  - {target: 0x597170, status: hypothesis, text: "- `0x597170` ClassMenu: `id>=0x63` → `0x596bc0`/`0x596cf0` の後 `0x57de50(4)`; `id∈{4,5}` → `0x57de50(4)`。"}
  - {target: 0x5A3B90, status: hypothesis, text: "- `0x5A3B90` GameplayMenu: `id==0xA` → `[ecx+0x48]` の trait `0xFA7` を 0.0 に。"}
  - {target: 0x5D61D0, status: hypothesis, text: "- `0x5D61D0` SkillsMenu: `id==0x63` → child の `user2`(0xFB0) を `0x5d5b40` へ、`0x57de50(4)`; `id∈{4,5,6,7}` → `0x57de50(4)`。"}
  - {target: 0x5DBBD0, status: hypothesis, text: "- `0x5DBBD0` StatsMenu: `id∈{0x22,0x18,0x0E}` → `0x57de50(4)` ＋ `[esi+0x54]` に child trait 転記。"}
  - {target: 0x5DDC60, status: hypothesis, text: "- `0x5DDC60` VideoMenu: `id∈{0x18,0x19,0x7}` → `[ecx+0xe8]` を設定。"}
  - {target: 0x57de50, status: hypothesis, text: "- `0x57de50(arg)`: ジャンプ表 `0x57e0c0` を `arg-1` で索引（`57de71: ff 24 85 c0 e0 57 00 jmp [eax*4+0x57e0c0]`）。表[3]=`0x57debc` で、`push 1` / `push 0x121` / `push 0xa68f54 \"UIMenuFocus\"` → `call 0x6ade50`。⇒ **`0x57de50(4)` = フォーカス音 `UIMenuFocus` を鳴らす**（近傍の名前: `0xa68f2c UIMenuOK` / `0xa68f38 UIMenuPrevNext` / `0xa68f48 UIMessage` / `0xa68f54 UIMenuFocus` / `0xa68f8c MenuEnd`）。`[確定(0x57deb7)]`"}
  - {target: 0x10, status: hypothesis, text: "- **slot4 の意味（断定）**: slot4 は **Menu サブクラスの仮想メソッド `[vtable+0x10]`** で、第1引数 `id = GetFloat(child,0xFA8)` と第2引数 `child` を受け、(a) `id` ごとにプレビュー/詳細枠（`[menu+0x54]` 等）の trait を更新し、(b) フォーカス音 `UIMenuFocus` を鳴らす **mouseover/フォーカス更新ハンドラ**。基底 `Menu` では `0x60CF60`（`ret 8`）の no-op。→ **v792 §2.2 の slot4 列（同 `+0x10` スロット・per-menu 別メソッド）と整合**。`[確定(命令)]`"}
  - {target: 0x57FB8C, status: hypothesis, text: "- **条件2（`0x57FB8C` 帯の分岐条件を断定）: PASS（住所訂正あり）** — `0x57FBF1` は `push 0xfa8` であって分岐命令ではない。唯一の分岐は `0x57FBA9 jne`。条件は `fcomp [0xa2faa8]`（`xdefault` vs float 0.0）＋ `test ah,0x41`（C3|C0）で、**`xdefault > 0.0` のとき fall-through（加算ブロック実行）、`=0`/`<0`/NaN は `0x57fbc9` へ**。"}
  - {target: 0xFA8, status: hypothesis, text: "- **条件3（slot4 の意味・§2.2 整合）: PASS** — 呼び出し `slot4(Menu, id=GetFloat(child,0xFA8), child)`。vtable 直読 7 件が §2.2 の slot3/slot4 列と **7/7 一致**。実体は id ごとのフォーカス/プレビュー更新＋`UIMenuFocus` 音。"}
  - {target: 0xC, status: hypothesis, text: "1. **slot4 列の独立検算**: exe の vtable（Menu/BookMenu/StatsMenu/AlchemyMenu/ClassMenu/GameplayMenu/VideoMenu）から `+0xC`/`+0x10` を直読し、v792 §2.2 の列と **7/7 一致**（F4 表）。→ `slot4 = [vtable+0x10]` の主張が独立データで裏づく。"}
  - {target: 0x57fcf3, status: hypothesis, text: "2. **FPU イディオムの対照**: 同関数の clicked 帯は `0x57fcf3 fcomp [0xa379b4]=2.0f` / `0x57fcfb f6 c4 44 test ah,0x44` / `57fcfe 7b 57 jnp`＝「等しい」判定（C3|C2）。本帯は `0x41`（C3|C0）＝「より大きい」判定。**0x41 と 0x44 で判定が変わる**ことを示す＝フラグ読みの妥当性。`[確定]`"}
  - {target: 0x58A0A0, status: hypothesis, text: "4. **trait 表の独立復元**: `0x58A0A0` から `0xFF0=\"xdefault\"` / `0xFE1=\"clicked\"` / `0xFDD=\"mouseover\"` / `0xFA8=\"id\"` を復元（F1）。帯の `push 0xff0`（`0x57fb99`）・slot4 の `push 0xfa8`（`0x57fbf1`）と一致。"}
  - {target: 0x58A1C0, status: hypothesis, text: "- **`&true;`/`&false;`/`&xboxhint;` の式評価後の値**。定数表（`0x58A1C0..`）では `&false;`→`1`（`58a1cf: 6a 01 push 0x1`）、`&true;`→`2`（`58a1dd: 6a 02 push 0x2`）、`&xboxhint;`→`1`（`58a2ce: 6a 01 push 0x1`）と登録される `[確定(0x58a1d1/0x58a1df/0x58a2ce)]`。v792 の「`onlyif`=真は 2.0」と `&true;`=2 は整合するが、これをそのまま float として評価するなら `&false;`=1.0（>0）となり本帯の「>0」を満たす。→ **「`xdefault>0`」が `&false;` を除外するかは、この解決規則に依存し、本便では未確認**。"}
  - {target: 0x88, status: hypothesis, text: "- `[esi+0x88]`（現在ホバー中タイル）・`[esi+0x8c]`（カウンタ）を保持する `this`（`0x57F9F0` の ecx）のクラス名・役割。"}
  - {target: 0x57d300, status: hypothesis, text: "- `0x57d300` が書き戻す「カウンタ」の使われ先（読み出し側）。"}
  - {target: 0xA6, status: hypothesis, text: "- ユーザー指示 2026-12-09（v792 続き, タスク v798）。objdump `/tmp/opencode/objdump_text.txt` ＋ exe 直読（vtable `0xA6xxxx` / trait・定数名表 `0x58A0A0` / 定数 `0xA2FAA8`）。XML = `tools/BSAFileExtractor/extracted/menus/` 実測。`app/` `rust/` `tools/` 非接触・読み取り専用・git commit なし。"}
値表: claims.tsv#43902-43979, targets.tsv

# v798 — `xdefault`(0xFF0) の全 XML site・`0x57FB8C` 帯の分岐・slot4 の意味

- 目的: v792 §3 の続き。クリックハンドラ `0x57F9F0` の **`0x57FB8C` 帯（`xdefault` 経路）** を全文読み、(1) `xdefault`(0xFF0) の全 XML site、(2) 同帯の分岐条件、(3) slot4（`[Menu vtable+0x10]`）の意味 を確定する。
- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt`（`Oblivion.exe`, md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`, ImageBase `0x400000`）＋ exe 直読（vtable `0xA6xxxx` / trait 名表 `0x58A0A0` / 定数 `0xA2FAA8`）。XML = `tools/BSAFileExtractor/extracted/menus/`。`app/` `rust/` `tools/` 非接触・読み取り専用・git commit なし。
- 規約: 断定 `[確定(アドレス)]`／`[部分確定]`／`[推測]`。命令は「アドレス / 生バイト / ニーモニック」。

---

## 事実

### F1. trait id の同定（命令で確認）

| trait id | 名 | 登録命令（`call 0x58A0A0` は名前→値表への挿入） |
|---|---|---|
| 0xFF0 | `xdefault` | `58af29: 68 f0 0f 00 00 push 0xff0` / `58af2e: 68 50 a2 a6 00 push 0xa6a250 "xdefault"` |
| 0xFE1 | `clicked` | `58a9d9: push 0xfe1` / `58a9de: 68 5c a5 a6 00 push 0xa6a55c "clicked"` |
| 0xFDD | `mouseover` | `58abb5: push 0xfdd` / `58abba: 68 48 a4 a6 00 push 0xa6a448 "mouseover"` |
| 0xFA8 | `id` | `58ab2d: push 0xfa8` / `58ab32: 68 9c a4 a6 00 push 0xa6a49c "id"` |

- `0x58a0a0`: 第1引数=名前（`58a0c2 mov edi,[esp+0x1c]`）、第2引数=値（`58a158` で map `0xb13bc4` へ挿入）。→ **`0xFF0="xdefault"` `[確定(0x58af29)]`**、`0xFDD="mouseover"` `[確定(0x58abb5)]`。
- getter/setter の実体:
  - `0x588bd0(tile, trait)`: `[ecx+0x18]` の表を trait id で線形探索し float を返す。**未登録なら `fldz`＝0.0**（`588bf6: d9 ee fldz`）`[確定(0x588bf6)]`。
  - `0x58ceb0(tile, trait, float)`: `0x58b220` で探索後 `0x58ca00` で格納 `[確定(0x58ceb0)]`。

### F2. `xdefault` の全 XML site = 238 site / 39 ファイル

- 走査対象は `tools/BSAFileExtractor/extracted/menus/` 配下の各メニュー XML（`<xdefault>…</xdefault>` の開き tag を計数）。
- **`master_menu_file.txt`（1.0MB, 234 個）はエンジン非対象**なので除外した。根拠: 同ファイルは `concat.bat` が `\\vault\tes4\Oblivion\Data\Menus\` の各 XML と `s.txt` を連結して作る開発用ファイル（`concat.bat` 冒頭に `master_menu_file.txt` が出力先として明記）。また exe に `master_menu` の文字列が存在しない（`b'master_menu' in exe == False`）。→ 実ロード対象は 238 site のみ。
- 値の内訳（238 site）:

| 値 | 件数 |
|---|---:|
| `&false;` | 125 |
| `&xboxhint;` | 48 |
| `&true;` | 46 |
| `-1` | 4 |
| `2` / `3` | 3 / 3 |
| `10` | 2 |
| `9` / `8` / `7` / `6` / `5` | 各1 |
| `<copy> 1 </copy> <onlyifnot> &xbox; </onlyifnot>`（式, 1 行） | 1 |
| `<copy> &xbox; </copy> <mul> 5 </mul>`（式, `generic/quest_added.xml:131` 複数行） | 1 |
| 合計 | 238 |

- ファイル別 site 数（39 ファイル）:

| ファイル | site | ファイル | site |
|---|---:|---|---:|
| `options/video_menu.xml` | 31 | `dialog/spell_purchase.xml` | 4 |
| `main/stats_menu.xml` | 23 | `generic/quest_added.xml` | 4 |
| `dialog/dialog_menu.xml` | 11 | `main/map_menu.xml` | 4 |
| `book_menu.xml` | 10 | `options/downloads_menu.xml` | 4 |
| `message_menu.xml` | 10 | `sleep_wait_menu.xml` | 4 |
| `dialog/enchantment.xml` | 9 | `levelup_menu.xml` | 3 |
| `dialog/enchantmentsetting_menu.xml` | 9 | `negotiate_menu.xml` | 3 |
| `options/gameplay_menu.xml` | 9 | `options/load_menu.xml` | 3 |
| `chargen/race_sex_menu.xml` | 7 | `options/save_menu.xml` | 3 |
| `dialog/alchemy.xml` | 7 | `quantity_menu.xml` | 3 |
| `dialog/spellmaking.xml` | 7 | `recharge_menu.xml` | 3 |
| `options/audio_menu.xml` | 7 | `training_menu.xml` | 3 |
| `repair_menu.xml` | 7 | `class_menu.xml` | 2 |
| `dialog/sigilstone.xml` | 6 | `container_menu.xml` | 2 |
| `options/main_menu.xml` | 6 | `dialog/texteditmenu.xml` | 2 |
| `options/options_menu.xml` | 6 | `main/inventory_menu.xml` | 2 |
| `options/xcontrols_menu.xml` | 6 | `main/magic_menu.xml` | 2 |
| `options/pause_menu.xml` | 5 | `prefabs/horizontal_scroll.xml` | 2 |
| `chargen/class_menu.xml` | 4 | `generic/skill_perk.xml` | 1 |
| `chargen/skills_menu.xml` | 4 | | |

- 全 site（`file:line => 値`）:

```
book_menu.xml:161 => &xboxhint;
book_menu.xml:186 => &xboxhint;
book_menu.xml:210 => 10
book_menu.xml:250 => &xboxhint;
book_menu.xml:271 => &xboxhint;
book_menu.xml:377 => &true;
book_menu.xml:389 => &false;
book_menu.xml:395 => &true;
book_menu.xml:450 => &xboxhint;
book_menu.xml:470 => &xboxhint;
chargen/class_menu.xml:136 => &false;
chargen/class_menu.xml:437 => &xboxhint;
chargen/class_menu.xml:468 => &xboxhint;
chargen/class_menu.xml:500 => &true;
chargen/race_sex_menu.xml:63 => &false;
chargen/race_sex_menu.xml:161 => &false;
chargen/race_sex_menu.xml:235 => &xboxhint;
chargen/race_sex_menu.xml:280 => &false;
chargen/race_sex_menu.xml:325 => &false;
chargen/race_sex_menu.xml:448 => &false;
chargen/race_sex_menu.xml:599 => &false;
chargen/skills_menu.xml:131 => &true;
chargen/skills_menu.xml:381 => &xboxhint;
chargen/skills_menu.xml:407 => &xboxhint;
chargen/skills_menu.xml:547 => &true;
class_menu.xml:135 => &false;
class_menu.xml:502 => &true;
container_menu.xml:2119 => &true;
container_menu.xml:2180 => &false;
dialog/alchemy.xml:58 => &false;
dialog/alchemy.xml:182 => &true;
dialog/alchemy.xml:262 => &false;
dialog/alchemy.xml:351 => &false;
dialog/alchemy.xml:442 => &false;
dialog/alchemy.xml:603 => &xboxhint;
dialog/alchemy.xml:629 => &xboxhint;
dialog/dialog_menu.xml:208 => &false;
dialog/dialog_menu.xml:237 => &false;
dialog/dialog_menu.xml:284 => &false;
dialog/dialog_menu.xml:331 => &false;
dialog/dialog_menu.xml:378 => &false;
dialog/dialog_menu.xml:425 => &false;
dialog/dialog_menu.xml:472 => &false;
dialog/dialog_menu.xml:523 => <copy> 1 </copy> <onlyifnot> &xbox; </onlyifnot>
dialog/dialog_menu.xml:613 => 2
dialog/dialog_menu.xml:659 => 3
dialog/dialog_menu.xml:719 => &true;
dialog/enchantment.xml:64 => &false;
dialog/enchantment.xml:308 => &false;
dialog/enchantment.xml:362 => &false;
dialog/enchantment.xml:515 => &false;
dialog/enchantment.xml:598 => &false;
dialog/enchantment.xml:621 => &xboxhint;
dialog/enchantment.xml:638 => &xboxhint;
dialog/enchantment.xml:675 => &false;
dialog/enchantment.xml:754 => &false;
dialog/enchantmentsetting_menu.xml:134 => 10
dialog/enchantmentsetting_menu.xml:216 => 9
dialog/enchantmentsetting_menu.xml:301 => 8
dialog/enchantmentsetting_menu.xml:431 => 7
dialog/enchantmentsetting_menu.xml:603 => 6
dialog/enchantmentsetting_menu.xml:711 => 5
dialog/enchantmentsetting_menu.xml:1052 => &xboxhint;
dialog/enchantmentsetting_menu.xml:1072 => &xboxhint;
dialog/enchantmentsetting_menu.xml:1094 => &xboxhint;
dialog/sigilstone.xml:67 => &false;
dialog/sigilstone.xml:191 => &true;
dialog/sigilstone.xml:441 => &xboxhint;
dialog/sigilstone.xml:461 => &xboxhint;
dialog/sigilstone.xml:497 => &false;
dialog/sigilstone.xml:575 => &false;
dialog/spell_purchase.xml:228 => &false;
dialog/spell_purchase.xml:402 => &xboxhint;
dialog/spell_purchase.xml:432 => &xboxhint;
dialog/spell_purchase.xml:467 => &false;
dialog/spellmaking.xml:62 => &false;
dialog/spellmaking.xml:275 => &false;
dialog/spellmaking.xml:369 => &false;
dialog/spellmaking.xml:414 => &xboxhint;
dialog/spellmaking.xml:432 => &xboxhint;
dialog/spellmaking.xml:470 => &false;
dialog/spellmaking.xml:548 => &false;
dialog/texteditmenu.xml:79 => &false;
dialog/texteditmenu.xml:100 => &true;
generic/quest_added.xml:49 => &true;
generic/quest_added.xml:131 => (複数行式)
generic/quest_added.xml:157 => &true;
generic/quest_added.xml:182 => &false;
generic/skill_perk.xml:92 => &xboxhint;
levelup_menu.xml:163 => &false;
levelup_menu.xml:196 => &xboxhint;
levelup_menu.xml:247 => &false;
main/inventory_menu.xml:1998 => &true;
main/inventory_menu.xml:2079 => &false;
main/magic_menu.xml:966 => &true;
main/magic_menu.xml:1024 => &false;
main/map_menu.xml:766 => &true;
main/map_menu.xml:801 => &false;
main/map_menu.xml:1019 => -1
main/map_menu.xml:1235 => -1
main/stats_menu.xml:172 => &true;
main/stats_menu.xml:228 => &false;
main/stats_menu.xml:284 => &false;
main/stats_menu.xml:340 => &false;
main/stats_menu.xml:440 => &false;
main/stats_menu.xml:611 => &false;
main/stats_menu.xml:782 => &false;
main/stats_menu.xml:1040 => &true;
main/stats_menu.xml:1148 => &false;
main/stats_menu.xml:1257 => &false;
main/stats_menu.xml:1366 => &false;
main/stats_menu.xml:1475 => &false;
main/stats_menu.xml:1584 => &false;
main/stats_menu.xml:1693 => &false;
main/stats_menu.xml:1802 => &false;
main/stats_menu.xml:2064 => &true;
main/stats_menu.xml:2318 => &true;
main/stats_menu.xml:2329 => &false;
main/stats_menu.xml:2361 => &true;
main/stats_menu.xml:2468 => &true;
main/stats_menu.xml:2479 => &false;
main/stats_menu.xml:3137 => &false;
main/stats_menu.xml:3322 => &false;
message_menu.xml:77 => &true;
message_menu.xml:112 => &false;
message_menu.xml:148 => &false;
message_menu.xml:184 => &false;
message_menu.xml:220 => &false;
message_menu.xml:256 => &false;
message_menu.xml:292 => &false;
message_menu.xml:328 => &false;
message_menu.xml:364 => &false;
message_menu.xml:400 => &false;
negotiate_menu.xml:143 => &true;
negotiate_menu.xml:277 => &xboxhint;
negotiate_menu.xml:303 => &xboxhint;
options/audio_menu.xml:94 => &true;
options/audio_menu.xml:181 => &false;
options/audio_menu.xml:269 => &false;
options/audio_menu.xml:357 => &false;
options/audio_menu.xml:445 => &false;
options/audio_menu.xml:504 => &xboxhint;
options/audio_menu.xml:530 => &xboxhint;
options/downloads_menu.xml:46 => &false;
options/downloads_menu.xml:217 => &true;
options/downloads_menu.xml:223 => &false;
options/downloads_menu.xml:274 => &xboxhint;
options/gameplay_menu.xml:118 => &true;
options/gameplay_menu.xml:187 => &false;
options/gameplay_menu.xml:234 => &false;
options/gameplay_menu.xml:281 => &false;
options/gameplay_menu.xml:328 => &false;
options/gameplay_menu.xml:375 => &false;
options/gameplay_menu.xml:422 => &false;
options/gameplay_menu.xml:451 => &xboxhint;
options/gameplay_menu.xml:478 => &xboxhint;
options/load_menu.xml:150 => &true;
options/load_menu.xml:319 => &xboxhint;
options/load_menu.xml:366 => &false;
options/main_menu.xml:121 => &false;
options/main_menu.xml:137 => &false;
options/main_menu.xml:155 => &false;
options/main_menu.xml:173 => &false;
options/main_menu.xml:191 => &false;
options/main_menu.xml:212 => &false;
options/options_menu.xml:119 => 3
options/options_menu.xml:142 => 2
options/options_menu.xml:166 => &false;
options/options_menu.xml:190 => &false;
options/options_menu.xml:214 => &false;
options/options_menu.xml:239 => &false;
options/pause_menu.xml:91 => 3
options/pause_menu.xml:112 => 2
options/pause_menu.xml:133 => &false;
options/pause_menu.xml:154 => &false;
options/pause_menu.xml:175 => &false;
options/save_menu.xml:146 => &true;
options/save_menu.xml:297 => &xboxhint;
options/save_menu.xml:347 => &false;
options/video_menu.xml:155 => &true;
options/video_menu.xml:240 => &true;
options/video_menu.xml:327 => &true;
options/video_menu.xml:399 => &false;
options/video_menu.xml:464 => &true;
options/video_menu.xml:556 => &true;
options/video_menu.xml:648 => &true;
options/video_menu.xml:740 => &true;
options/video_menu.xml:832 => &true;
options/video_menu.xml:924 => &true;
options/video_menu.xml:994 => &false;
options/video_menu.xml:1038 => &false;
options/video_menu.xml:1082 => &false;
options/video_menu.xml:1147 => &true;
options/video_menu.xml:1238 => &true;
options/video_menu.xml:1307 => &false;
options/video_menu.xml:1360 => &false;
options/video_menu.xml:1403 => &false;
options/video_menu.xml:1446 => &false;
options/video_menu.xml:1511 => &true;
options/video_menu.xml:1591 => &false;
options/video_menu.xml:1634 => &false;
options/video_menu.xml:1677 => &false;
options/video_menu.xml:1720 => &false;
options/video_menu.xml:1763 => &false;
options/video_menu.xml:1806 => &false;
options/video_menu.xml:1849 => &false;
options/video_menu.xml:1892 => &false;
options/video_menu.xml:1933 => &false;
options/video_menu.xml:2083 => &xboxhint;
options/video_menu.xml:2109 => &xboxhint;
options/xcontrols_menu.xml:101 => &true;
options/xcontrols_menu.xml:201 => &false;
options/xcontrols_menu.xml:281 => &false;
options/xcontrols_menu.xml:331 => &false;
options/xcontrols_menu.xml:532 => &false;
options/xcontrols_menu.xml:674 => &false;
prefabs/horizontal_scroll.xml:113 => -1
prefabs/horizontal_scroll.xml:130 => -1
quantity_menu.xml:118 => &true;
quantity_menu.xml:180 => &xboxhint;
quantity_menu.xml:206 => &xboxhint;
recharge_menu.xml:258 => &false;
recharge_menu.xml:324 => &xboxhint;
recharge_menu.xml:361 => &false;
repair_menu.xml:427 => &true;
repair_menu.xml:528 => &false;
repair_menu.xml:733 => &false;
repair_menu.xml:907 => &xboxhint;
repair_menu.xml:936 => &xboxhint;
repair_menu.xml:957 => &xboxhint;
repair_menu.xml:994 => &xboxhint;
sleep_wait_menu.xml:73 => &false;
sleep_wait_menu.xml:121 => &true;
sleep_wait_menu.xml:248 => &xboxhint;
sleep_wait_menu.xml:272 => &xboxhint;
training_menu.xml:44 => &true;
training_menu.xml:229 => &xboxhint;
training_menu.xml:252 => &xboxhint;
```

### F3. `0x57FB8C` 帯（`xdefault` 経路）の全文と分岐

- 入口ゲート: `0x57fb23: 8b 44 24 18 mov eax,[esp+0x18]`（=arg2）, `0x57fb27: 3d dd 0f 00 00 cmp eax,0xfdd`, `0x57fb38: 0f 85 e9 00 00 00 jne 0x57fc27`。→ **arg2==0xFDD（mouseover）のとき本帯（`0x57fb3e`→`0x57fb8c`）を通る**。arg2==0xFE1（clicked）は `0x57fc27` 帯（slot3）。`[確定(0x57fb27)]`
- 呼び出し元の実例 `0x5847e2..0x5847f9`: `push 0x0` / `0x5847e4: 68 dd 0f 00 00 push 0xfdd` / `push 0x0` / `push 0x1` / `push 0x0` / `call 0x582160` / … / `call 0x57f9f0`。→ arg2=0xFDD。`[確定(0x5847e4)]`
- 帯の全文（`0x57FB8C`〜`0x57FC10`）:

| アドレス | 生バイト | ニーモニック |
|---|---|---|
| `57fb8c` | `68 f0 0f 00 00` | `push 0xff0` |
| `57fb91` | `8b cf` | `mov ecx,edi` |
| `57fb93` | `89 be 88 00 00 00` | `mov [esi+0x88],edi` |
| `57fb99` | `e8 32 90 00 00` | `call 0x588bd0` |
| `57fb9e` | `d8 1d a8 fa a2 00` | `fcomp DWORD PTR ds:0xa2faa8` |
| `57fba4` | `df e0` | `fnstsw ax` |
| `57fba6` | `f6 c4 41` | `test ah,0x41` |
| `57fba9` | `75 1e` | `jne 0x57fbc9` |
| `57fbab` | `83 86 8c 00 00 00 01` | `add DWORD PTR [esi+0x8c],0x1` |
| `57fbb2` | `8b 86 8c 00 00 00` | `mov eax,[esi+0x8c]` |
| `57fbb8` | `8b 8e 88 00 00 00` | `mov ecx,[esi+0x88]` |
| `57fbbe` | `50` | `push eax` |
| `57fbbf` | `68 f0 0f 00 00` | `push 0xff0` |
| `57fbc4` | `e8 37 d7 ff ff` | `call 0x57d300` |
| `57fbc9` | `d9 e8` | `fld1` |
| `57fbcb` | `51` | `push ecx` |
| `57fbcc` | `d9 1c 24` | `fstp DWORD PTR [esp]` |
| `57fbcf` | `8b cf` | `mov ecx,edi` |
| `57fbd1` | `68 dd 0f 00 00` | `push 0xfdd` |
| `57fbd6` | `e8 d5 d2 00 00` | `call 0x58ceb0` |
| `57fbdb` | `8b 8e 88 00 00 00` | `mov ecx,[esi+0x88]` |
| `57fbe1` | `e8 0a 9d 00 00` | `call 0x5898f0` |
| `57fbe6` | `8b b6 88 00 00 00` | `mov esi,[esi+0x88]` |
| `57fbec` | `8b d8` | `mov ebx,eax` |
| `57fbee` | `8b 3b` | `mov edi,[ebx]` |
| `57fbf0` | `56` | `push esi` |
| `57fbf1` | `68 a8 0f 00 00` | `push 0xfa8` |
| `57fbf6` | `8b ce` | `mov ecx,esi` |
| `57fbf8` | `83 c7 10` | `add edi,0x10` |
| `57fbfb` | `e8 d0 8f 00 00` | `call 0x588bd0` |
| `57fc00` | `e8 bb 2c 40 00` | `call 0x9828c0` |
| `57fc05` | `50` | `push eax` |
| `57fc06` | `8b 07` | `mov eax,[edi]` |
| `57fc08` | `8b cb` | `mov ecx,ebx` |
| `57fc0a` | `ff d0` | `call eax` |
| `57fc0c` | `5f` | `pop edi` |
| `57fc0d` | `5e` | `pop esi` |
| `57fc0e` | `5d` | `pop ebp` |
| `57fc0f` | `5b` | `pop ebx` |
| `57fc10` | `c2 0c 00` | `ret 0xc` |

**分岐の本体（断定）**

- `57fb99: call 0x588bd0` → `GetFloat(child, 0xFF0)`（st0 = 当該タイルの `xdefault`。未設定なら 0.0）。
- `57fb9e: d8 1d a8 fa a2 00 fcomp DWORD PTR ds:0xa2faa8` → `[0xa2faa8]` は exe `.rdata` の実バイト `00 00 00 00` = **float 0.0**（`0xA2FAA8` 直読）。st0 と 0.0 を比較して pop。
- `57fba4: df e0 fnstsw ax` / `57fba6: f6 c4 41 test ah,0x41` → `ah & 0x41` は **C3(0x40) | C0(0x01)** を見る。
- `57fba9: 75 1e jne 0x57fbc9`。
- x87 比較後の C ビット: `>0`→C3=0,C0=0 / `=0`→C3=1,C0=0 / `<0`→C3=0,C0=1 / NaN→C3=1,C0=1。よって `test ah,0x41` の結果は **`>0` のときだけ 0（ZF=1）**、それ以外は非0（ZF=0）。
- ⇒ **`jne` 不成立（fall-through）は `xdefault > 0.0` のときだけ**。`=0` / `<0` / NaN は `0x57fbc9` へ跳ぶ。**断定: 比較は `GetFloat(child,0xFF0)（xdefault）` と「float 0.0（`[0xa2faa8]`）」で、`xdefault > 0` のとき加算ブロックを実行する。** `[確定(0x57fba9)]`
- fall-through 側（`0x57fbab..0x57fbc4`）: `[esi+0x8c]` を +1 し、`0x57d300(child, 0xFF0, counter)` を呼ぶ（`0x57d300` は `fild`＋負数なら `+2^32` 補正して `0x58ceb0` に渡す float 化 setter）＝ **`xdefault` にカウンタ値を書き戻す** `[確定(0x57fbc4)]`。
- 合流点 `0x57fbc9` 以降は **無条件**: `0x57fbd6 call 0x58ceb0(child, 0xFDD, 1.0)`＝**`mouseover` を 1.0 に設定**、続けて slot4 を呼ぶ。→ slot4 呼び出しは「`0x57FB8C` 帯に入れば分岐の結果に依らず必ず実行」。
- **注意（依頼文の住所訂正）**: `0x57FBF1` は条件分岐命令ではなく `push 0xfa8`（slot4 の引数の trait）。**本帯で唯一の条件分岐は `0x57FBA9` の `jne`**。`[確定(0x57fbf1)]`

### F4. slot4（`[Menu vtable+0x10]`）の意味

- 呼び出し列（`0x57fbdb..0x57fc0a`）:
  - `57fbdb mov ecx,[esi+0x88]`（child）→ `57fbe1 call 0x5898f0` で `ebx`=**Menu オブジェクト**（v792 §1 の `0x5898F0`）。
  - `57fbee mov edi,[ebx]`（Menu vtable）→ `57fbf8 add edi,0x10`（**slot4**）。
  - `57fbf0 push esi`（child）→ `57fbf1 push 0xfa8` → `57fbfb call 0x588bd0` で `GetFloat(child,0xFA8=id)` → `57fc00 call 0x9828c0`（float→int）→ `57fc05 push eax`（id）。
  - `57fc08 mov ecx,ebx`（Menu を this に）→ `57fc0a call eax`。
  - ⇒ **呼び出し規約 = `slot4(Menu* this, int id, Tile* child)`**（thiscall、id=[esp+4], child=[esp+8]）。slot3 経路（`0x57fcc4: ff d2 call edx`、`0x57fcb2 add ebx,0xc`）も同じ `(Menu, id, child)`。`[確定(0x57fc0a)]`
- slot4 列の検算（exe vtable を `0xA6xxxx` から直読）:

| Menu | vtable | slot3 `+0xC` | slot4 `+0x10` | v792 §2.2 |
|---|---|---|---|---|
| Menu | `0xA696DC` | `0x60CF60` | `0x60CF60` | 一致 |
| BookMenu | `0xA6B334` | `0x595FC0` | `0x60CF60` | 一致 |
| StatsMenu | `0xA6D9DC` | `0x5DCD70` | `0x5DBBD0` | 一致 |
| AlchemyMenu | `0xA6B1B4` | `0x595080` | `0x593370` | 一致 |
| ClassMenu | `0xA6B49C` | `0x596FE0` | `0x597170` | 一致 |
| GameplayMenu | `0xA6BD0C` | `0x5A3860` | `0x5A3B90` | 一致 |
| VideoMenu | `0xA6A09C` | `0x5DF160` | `0x5DDC60` | 一致 |

- slot4 ハンドラの実体（代表 6 件。いずれも `(this, id=[esp+4], child=[esp+0xc])`・`ret 0x8`）:
  - `0x593370` AlchemyMenu: `id∈{8,9,10,11}` または `id==2` のとき `[esi+0x54]`（プレビュー枠）へ child の trait（`0xFE0`/`0xFCB`/`0xFCA` 等）を転記。
  - `0x597170` ClassMenu: `id>=0x63` → `0x596bc0`/`0x596cf0` の後 `0x57de50(4)`; `id∈{4,5}` → `0x57de50(4)`。
  - `0x5A3B90` GameplayMenu: `id==0xA` → `[ecx+0x48]` の trait `0xFA7` を 0.0 に。
  - `0x5D61D0` SkillsMenu: `id==0x63` → child の `user2`(0xFB0) を `0x5d5b40` へ、`0x57de50(4)`; `id∈{4,5,6,7}` → `0x57de50(4)`。
  - `0x5DBBD0` StatsMenu: `id∈{0x22,0x18,0x0E}` → `0x57de50(4)` ＋ `[esi+0x54]` に child trait 転記。
  - `0x5DDC60` VideoMenu: `id∈{0x18,0x19,0x7}` → `[ecx+0xe8]` を設定。
- `0x57de50(arg)`: ジャンプ表 `0x57e0c0` を `arg-1` で索引（`57de71: ff 24 85 c0 e0 57 00 jmp [eax*4+0x57e0c0]`）。表[3]=`0x57debc` で、`push 1` / `push 0x121` / `push 0xa68f54 "UIMenuFocus"` → `call 0x6ade50`。⇒ **`0x57de50(4)` = フォーカス音 `UIMenuFocus` を鳴らす**（近傍の名前: `0xa68f2c UIMenuOK` / `0xa68f38 UIMenuPrevNext` / `0xa68f48 UIMessage` / `0xa68f54 UIMenuFocus` / `0xa68f8c MenuEnd`）。`[確定(0x57deb7)]`
- **slot4 の意味（断定）**: slot4 は **Menu サブクラスの仮想メソッド `[vtable+0x10]`** で、第1引数 `id = GetFloat(child,0xFA8)` と第2引数 `child` を受け、(a) `id` ごとにプレビュー/詳細枠（`[menu+0x54]` 等）の trait を更新し、(b) フォーカス音 `UIMenuFocus` を鳴らす **mouseover/フォーカス更新ハンドラ**。基底 `Menu` では `0x60CF60`（`ret 8`）の no-op。→ **v792 §2.2 の slot4 列（同 `+0x10` スロット・per-menu 別メソッド）と整合**。`[確定(命令)]`

## 判定

- **条件1（`xdefault` 全 site 列挙）: PASS** — engine 対象 39 ファイル / 238 site を `file:line => 値` で列挙（F2）。concat の 234 site は除外理由を明記。
- **条件2（`0x57FB8C` 帯の分岐条件を断定）: PASS（住所訂正あり）** — `0x57FBF1` は `push 0xfa8` であって分岐命令ではない。唯一の分岐は `0x57FBA9 jne`。条件は `fcomp [0xa2faa8]`（`xdefault` vs float 0.0）＋ `test ah,0x41`（C3|C0）で、**`xdefault > 0.0` のとき fall-through（加算ブロック実行）、`=0`/`<0`/NaN は `0x57fbc9` へ**。
- **条件3（slot4 の意味・§2.2 整合）: PASS** — 呼び出し `slot4(Menu, id=GetFloat(child,0xFA8), child)`。vtable 直読 7 件が §2.2 の slot3/slot4 列と **7/7 一致**。実体は id ごとのフォーカス/プレビュー更新＋`UIMenuFocus` 音。

## 陰性対照

1. **slot4 列の独立検算**: exe の vtable（Menu/BookMenu/StatsMenu/AlchemyMenu/ClassMenu/GameplayMenu/VideoMenu）から `+0xC`/`+0x10` を直読し、v792 §2.2 の列と **7/7 一致**（F4 表）。→ `slot4 = [vtable+0x10]` の主張が独立データで裏づく。
2. **FPU イディオムの対照**: 同関数の clicked 帯は `0x57fcf3 fcomp [0xa379b4]=2.0f` / `0x57fcfb f6 c4 44 test ah,0x44` / `57fcfe 7b 57 jnp`＝「等しい」判定（C3|C2）。本帯は `0x41`（C3|C0）＝「より大きい」判定。**0x41 と 0x44 で判定が変わる**ことを示す＝フラグ読みの妥当性。`[確定]`
3. **分岐の到達性（データ）**: `xdefault` の値に `>0`（`&true;`=2, `&false;`=1, 正数）と `<=0`（`-1` × 4）と未設定（getter 既定 0.0）が実在する。`-1` の実 site は `main/map_menu.xml:1019,1235` / `prefabs/horizontal_scroll.xml:113,130`。→ 両分岐が実データで起きうる。
4. **trait 表の独立復元**: `0x58A0A0` から `0xFF0="xdefault"` / `0xFE1="clicked"` / `0xFDD="mouseover"` / `0xFA8="id"` を復元（F1）。帯の `push 0xff0`（`0x57fb99`）・slot4 の `push 0xfa8`（`0x57fbf1`）と一致。

## 未確認

- **`&true;`/`&false;`/`&xboxhint;` の式評価後の値**。定数表（`0x58A1C0..`）では `&false;`→`1`（`58a1cf: 6a 01 push 0x1`）、`&true;`→`2`（`58a1dd: 6a 02 push 0x2`）、`&xboxhint;`→`1`（`58a2ce: 6a 01 push 0x1`）と登録される `[確定(0x58a1d1/0x58a1df/0x58a2ce)]`。v792 の「`onlyif`=真は 2.0」と `&true;`=2 は整合するが、これをそのまま float として評価するなら `&false;`=1.0（>0）となり本帯の「>0」を満たす。→ **「`xdefault>0`」が `&false;` を除外するかは、この解決規則に依存し、本便では未確認**。
- `[esi+0x88]`（現在ホバー中タイル）・`[esi+0x8c]`（カウンタ）を保持する `this`（`0x57F9F0` の ecx）のクラス名・役割。
- 残り 30 超のメニュー slot4 の id 集合（本便は 6 件を実読）。
- `0x57d300` が書き戻す「カウンタ」の使われ先（読み出し側）。

## 来歴

- ユーザー指示 2026-12-09（v792 続き, タスク v798）。objdump `/tmp/opencode/objdump_text.txt` ＋ exe 直読（vtable `0xA6xxxx` / trait・定数名表 `0x58A0A0` / 定数 `0xA2FAA8`）。XML = `tools/BSAFileExtractor/extracted/menus/` 実測。`app/` `rust/` `tools/` 非接触・読み取り専用・git commit なし。
