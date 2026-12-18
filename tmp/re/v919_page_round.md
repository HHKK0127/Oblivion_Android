id: v919
title: v919 — ページ数の丸め（#261.002.002, Lane J）
claim: 入口の 0x577bc9: test edi,edi / 0x577bcb: je 0x577bfa は NULL ページのときだけ加算を飛ばす。内容（行数・高さ・空かどうか）は見ない。 [確定(命令)]
status: confirmed
kind: 確定
targets: 0xC7B33, 0x577b40, 0x577bf3, 0x57881d, 0x5927cf, 0x59290d, 0x000C7B33, 0x577b8c, 0x5928e5, 0x00001101, 0x00003AA3, 0x0001C162
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-15
split: none
claims:
  - {target: 0xc, status: hypothesis, text: "1. `pagecount`（`addl $1,0xc(%esi)`）に丸め・クランプ・下限が無いことを再確認する。"}
  - {target: 0xC7B33, status: hypothesis, text: "2. 空白ページ（`<hr>` 先頭、H>680 の画像）が総数に含まれることを `0xC7B33` の 2 ページで示す。"}
  - {target: 0x577946, status: hypothesis, text: "4. 除算命令（ページ数 = 高さ / 680 の形）が本当に無いことを `0x577946` 周辺で再確認する。"}
  - {target: 0x1C162, status: hypothesis, text: "5. 陰性対照: 19 行 1 ページ（`0x1C162` 相当）と 39 行 3 ページ（`0x8209A` 相当）を、行数とページ数の組で示す。"}
  - {target: 0x577b40, status: hypothesis, text: "- `0x577b40`（ページリストへの TextPage 追加関数）の末尾:"}
  - {target: 0x577bf3, status: hypothesis, text: "- `0x577bf3: 83 46 0c 01  add DWORD PTR [esi+0xc],0x1` — 追加 1 ページごとに無条件 +1。"}
  - {target: 0x577bc9, status: hypothesis, text: "- 入口の `0x577bc9: test edi,edi` / `0x577bcb: je 0x577bfa` は NULL ページのときだけ加算を飛ばす。内容（行数・高さ・空かどうか）は見ない。 [確定(命令)]"}
  - {target: 0x577af8, status: hypothesis, text: "- 逆操作は `0x577af8: 83 46 0c ff add DWORD PTR [esi+0xc],0xffffffff`（削除系 `0x577aa0` 内）のみ。 [確定(命令)]"}
  - {target: 0xA68A70, status: hypothesis, text: "- ページリスト `NiTList<TextPage*>`（vtable `0xA68A70`）のカウンタは `0x57887e: 8b 47 0c mov eax,[edi+0xc]` → `0x578881: 89 46 2c mov [esi+0x2c],eax` でそのまま S+0x2c にコピーされる。"}
  - {target: 0x578876, status: hypothesis, text: "- `0x578876: cmp edi,ebx` / `0x578878: je 0x5788ed` — リストが NULL なら 0 のまま。"}
  - {target: 0x578884, status: hypothesis, text: "- `0x578884: cmp DWORD PTR [edi+0xc],ebx` / `0x578887: je 0x5788ed` — 0 件でも 0 のまま。`max(1, n)` や下限クランプは無い。 [確定(命令)]"}
  - {target: 0xFEF, status: hypothesis, text: "- pagecount trait（`0xFEF`）書き込み経路: `0x5927cf: mov DWORD PTR [esp+0x98],ebx`（`ebx=0` 初期化）→ `0x5928e5: fild DWORD PTR [esp+0x98]` → `0x5928fb: fstp DWORD PTR [esp]` → `0x5928fe: push 0xfef` → `0x59290d: call 0x58ceb0`（SetFloat）。区間 `0x5927cf..0x59290d` に加算・比較・クランプ・丸め命令は無い（`fild` は int→float 変換のみ、`|n| < 2^31`）。 [確定(命令)]"}
  - {target: 0x5927c0, status: hypothesis, text: "- `0x5927c0..0x592940` の命令種別 census: `idiv/div/fdiv/fidiv/fadd/frndint/cvt` は 0 件。`fild` は `0x5928e5`（pagecount）と `0x592933`（別 trait の書き込み）の 2 件のみ。 [確定(命令)]"}
  - {target: 0xC7B33, status: hypothesis, text: "- `0xC7B33` 用のページ追加経路の実命令は `0x577bd6`（ページ payload 設定）→ `0x577bf3`（カウンタ +1）。[確定(命令)]"}
  - {target: 0xC7B33, status: hypothesis, text: "### 2. `0xC7B33` の 2 ページと「空白ページ」の扱い [部分確定]"}
  - {target: 0x000C7B33, status: hypothesis, text: "- ESM: `0x000C7B33` `MS45Bible`、flags `0x00`（book）、DESC 1193 B（末尾 NUL 含む）、`<hr>` 1 個。 [部分確定]（実データ走査）"}
  - {target: 0x000C7B33, status: hypothesis, text: "0x000C7B33 flags=0x00 logical=15 display=58 pages=2 hr=1"}
  - {target: 0x57881d, status: hypothesis, text: "- 15 論理行 × 35 = 525 <= 680 なので高さ改ページは 0 回。ページ分割は `<hr>` 1 回のみで、合計 2 ページ。`0x57881d: mov BYTE PTR [esp+0x34],0x1`（強制改ページフラグ）・`0x578822: mov DWORD PTR [esp+0x18],ebx`（保留改行クリア）・`0x577b6b: cmp BYTE PTR [esp+0x24],0x0` / `0x577b70: jne 0x577b8c`（新ページ確保）が根拠。 [確定(命令)]（フラグ・分岐）＋ [部分確定]（モデル値）"}
  - {target: 0x577bf3, status: hypothesis, text: "- ページ追加時に内容を問わず数えるため、`<hr>` が作った 2 ページ目も総数 `pagecount=2` に含まれる（`0x577bf3` の +1 と `0x578881` の m_uiCount コピー）。[確定(命令)]"}
  - {target: 0xC7B33, status: hypothesis, text: "- ただし `0xC7B33` の 2 ページは**どちらも空白ページではない**。page1 は chars=222、page2 は chars=789（page1 先頭・page2 先頭に空行はあるが、ページ全体は空ではない）。したがって「0xC7B33 の 2 ページで空白ページが総数に含まれることを示す」という前提は、実データ上は「`<hr>` が作ったページが総数に含まれる（2 ページ）」までしか示さない。 [部分確定]"}
  - {target: 0xC7B33, status: hypothesis, text: "- `0xC7B33` には `<hr>` 先頭も H>680 の画像も無い（`<IMG` 0 個、`<hr>` は 15 論理行中の 9 行目の後）。 [部分確定]"}
  - {target: 0x5787f5, status: hypothesis, text: "- `<hr>` ハンドラ `0x5787f5..0x578826` 自体はページを確保せず、フラグと保留改行カウンタだけを触る（`0x57881d` / `0x578822`）。ページ確保は次の run 追加時（`0x577b40`→`0x577b8c`→`0x577a10`）に起きる。先頭 `<hr>` 単独で空ページを追加する命令はこの区間に無い。 [確定(命令)]（区間の命令）＋ [部分確定]（帰結）"}
  - {target: 0x00001101, status: hypothesis, text: "- ESM 全 BOOK 887 件中、`flags bit0=0`（book）は 281 件で、DESC が空（終端 NUL を除いて長さ 0）は **1 件** `0x00001101` `MG05FingersBook`（`DESC=b'\\x00'`、長さ 1 B、DATA 先頭 `0x00`）。 [部分確定]"}
  - {target: 0x577d95, status: hypothesis, text: "- `0x577d95: mov DWORD PTR [esp+0x58],ebx`（ページリストを NULL 初期化）"}
  - {target: 0x577d99, status: hypothesis, text: "- `0x577d99: call 0x574e00`（先頭文字分類）、`0x577dae: cmp DWORD PTR [esp+0x14],0x1`、`0x577db3: jne 0x578867`（class != 1 でページリスト生成を飛ばす）"}
  - {target: 0x20, status: hypothesis, text: "- 空文字列の先頭 `'\\0'` は class `0x20`（v884 §8）。よって `0x578876` で `edi=0` → `pagecount=0.0` のまま。下限クランプが無いので `0` がそのまま出力される。 [確定(命令)]（v884 の実読と本便の objdump 再確認）"}
  - {target: 0x577946, status: hypothesis, text: "### 4. `0x577946` 周辺に除算命令は無い [確定(命令)]"}
  - {target: 0x577840, status: hypothesis, text: "- `0x577840..0x577a03` の 155 命令を census: `idiv/div/fdiv/fidiv/frndint` は **0 件**。浮動小数は `0x57791d: fld [ebp+0x28]` / `0x577923: fsub [ebp+0x34]` / `0x577929: fadd [edx]` と `0x57792b: call 0x9828c0`（ftol）`0x577930: mov [edi+0x20],eax` の行高（フォントグリフ寸法）計算だけで、ページ数・680 の式ではない。"}
  - {target: 0x18, status: hypothesis, text: "57793b: 8b 43 18             mov eax,[ebx+0x18]      ; 行高"}
  - {target: 0x14, status: hypothesis, text: "57793e: 03 47 14             add eax,[edi+0x14]      ; ページ積算 acc"}
  - {target: 0x20, status: hypothesis, text: "577943: 03 43 20             add eax,[ebx+0x20]      ; (n-1) 改行分"}
  - {target: 0x1c, status: hypothesis, text: "577946: 3b 47 1c             cmp eax,[edi+0x1c]      ; wraplimit (680)"}
  - {target: 0x57799c, status: hypothesis, text: "577949: 7e 51                jle 0x57799c            ; <= なら同一ページ"}
  - {target: 0x57794b, status: hypothesis, text: "57794b..577988               高さ超過時の新規 TextPage 確保 (0x57794b push 0x3c)"}
  - {target: 0x14, status: hypothesis, text: "57799c..5779ae               同一ページ側: [edi+0x14] += 行高+改行分"}
  - {target: 0x577bf3, status: hypothesis, text: "`cmp` と `jle` の比較だけで、除算・切り上げ・切り捨て・round は存在しない。改ページは「加算前の strict `>` 比較」で、ページ数は `0x577bf3` の +1 の積み上げ。 [確定(命令)]"}
  - {target: 0x592390, status: hypothesis, text: "- `0x592390..0x592a60` の fdiv 群（`0x59256e`・`0x592582`・`0x5925a7`・`0x5925c0`・`0x5925db` 等）は色/alpha 正規化ブロック（`0x592553..0x592613`、v884 §6）にあり、pagecount 書き込み区間 `0x5927cf..0x59290d` と無関係。pagecount 側は `fild`（`0x5928e5`）と `fstp`（`0x5928fb`）だけ。 [確定(命令)]（fdiv 位置と pagecount 経路）＋ [部分確定]（色正規化という意味づけは v884 の既読）"}
  - {target: 0x0001C162, status: hypothesis, text: "0x0001C162  0x01  scroll  19      213     1     scroll は高さ改ページ無し（pages=1 固定）"}
  - {target: 0x0001C162, status: hypothesis, text: "0x0001C162* 0x00  book(* )19      205     1     仮に book 扱いでも 19*35=665 <= 680"}
  - {target: 0x0008209A, status: hypothesis, text: "0x0008209A  0x00  book    39      133     3     hr(line24, acc245, 7論理) + height(line96, acc665, 19論理) + 残13論理"}
  - {target: 0x000C7B33, status: hypothesis, text: "0x000C7B33  0x00  book    15      58      2     hr(line16, acc315, 9論理) + 残6論理"}
  - {target: 0x1C162, status: hypothesis, text: "- 19 行 1 ページ: `0x1C162` は実データでは flags `0x01`（scroll）のため pages=1 は scroll 規則でもある。仮に book 扱いでも論理 19 行 × 35 = 665 <= 680 で pages=1（display 205）。 [部分確定]（モデル再現）"}
  - {target: 0x8209A, status: hypothesis, text: "- 39 行 3 ページ: `0x8209A`（flags `0x00` book）は論理 39 行、ページ内訳 [7, 19, 13] 論理行、display 133、pages=3。2 ページ目は `acc=665`（19 論理行）で次の 20 論理行目が `665+35=700 > 680` となり高さで割れる（19 行/頁、strict `>` の境界と一致）。 [部分確定]（モデル再現）"}
  - {target: 0x1101, status: hypothesis, text: "- 0 行の本: `0x1101` は原作 pagecount=0、ポートモデル pages=1（差あり）、app 実経路は `body.empty()` で開本拒否。 [部分確定]"}
  - {target: 0x577840, status: hypothesis, text: "- **ページ数の丸め命令は不発見のため不発火**。`0x577840..0x577a03`・`0x5787f0..0x5788f0`・`0x5927cf..0x59290d` に、pagecount の丸め・除算・クランプ（下限 `max(1,..)` を含む）は無い。 [確定(命令)]"}
  - {target: 0x577923, status: hypothesis, text: "- なお `0x577923`（`fsub`）・`0x577929`（`fadd`）・`0x57792b`（`call 0x9828c0`、ftol）は行高計算の条件（`[esi+0x1c]` 非 NULL かつ文字列先頭 != 0、`0x5778df..0x5778eb`）で走るが、結果は行高 `[edi+0x20]` でページ数ではない。丸め命令と誤認しないようアドレスと条件を明記する。 [確定(命令)]"}
  - {target: 0x57881d, status: hypothesis, text: "- `0x57881d` の強制改ページフラグ `[esp+0x34]` が `0x577b40` の第 3 引数 `[esp+0x24]` へ渡る完全な引数対応は本便で再追跡していない（`0x577b6b`/`0x577b8c` の分岐実読まで）。 [部分確定]／完全な伝播は [推測]。"}
  - {target: 0x577a10, status: hypothesis, text: "- `0x577a10` ページ生成時のページリストへの直接追加経路が `0x577b40` 経由に一本化されているかは既存 v884 の記載を踏襲し、本便では call 関係を再全列挙していない。 [部分確定]／[推測]"}
  - {target: 0x00001101, status: hypothesis, text: "- 空 DESC の 1 冊（`0x00001101`）について、原作 pagecount=0 とポート既存の `openBook` 空本文ガード（`renderer.cpp:4825`）の整合を確認する。ポートの `paginate` 単体 pages=1 を「原作 1 ページ」と読み替えないよう、受入条件の文言を分けるチケットを起票する。"}
  - {target: 0x22DB0, status: hypothesis, text: "- 空白ページの括弧書き（先頭 `<hr>`、H>680 画像）を、実データ検体（v904 の `0x22DB0` 等）または実機観測で検証し、v904 追記5 / 57_img_land の「白紙ページ 0 件」と ticket 文言のどちらが正しいか裁定する。"}
  - {target: 0x577c10, status: hypothesis, text: "- 必要なら `0x577c10` の `<hr>` フラグ（`[esp+0x34]`）から `0x577b40` 第 3 引数（`[esp+0x24]`）への受け渡しを別 RE で 1 点確認する。"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3 flags=0 imgs=2 490x650 lines=3 pages=2"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1 flags=0 imgs=2 490x650 lines=4 pages=2"}
  - {target: 0x57881d, status: hypothesis, text: "`<hr>` の one-shot 改ページ（`0x57881d`）で説明できる。"}
  - {target: 0x22DB0, status: hypothesis, text: "- 1024 画像の 3 冊（0x22DB0 / 0x94085 / 0xCD31E）は **flags=1 の scroll** で"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3: image line accBefore=0.0 pageBreakBefore=0 logicalStart=1"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1: image line accBefore=0.0 pageBreakBefore=0 logicalStart=1"}
  - {target: 0x00022DB0, status: hypothesis, text: "0x00022DB0: (scroll, flags=1) lines=6 pages=1（1024 画像、book 判定なし）"}
  - {target: 0x3AA3, status: hypothesis, text: "- 0x3AA3 は 2 枚目画像の行で `pageBreakBefore=1`、0x228F1 は画像の前の行で"}
値表: claims.tsv#46874-46932, targets.tsv

# v919 — ページ数の丸め（#261.002.002, Lane J）

計測日: 2026-12-15。対象: `/mnt/d/re/Oblivion.exe`（read-only）＋ `/mnt/d/re/objdump_text.txt`（2,278,001 行）＋ `/mnt/d/re/Oblivion.esm`（read-only）＋既存 oracle/実測資料。
制約遵守: `app/` 非編集、`renderer.cpp` / `ui_book_reader.cpp` / `text_renderer.*` 非接触、adb/端末未使用、commit 未実施、正典 read-only。抽出物・作業スクリプトは `/tmp/opencode/v919_regions.txt` と `/tmp/opencode/v919_page_round.py` のみ。docs へのバイナリ配置なし。

```text
md5 cdd2f0c5eff198d4f26b7b5b54ce4930  /mnt/d/re/Oblivion.exe
md5 1d276c84cbefb66cb420150801f49f3d  /mnt/d/re/Oblivion.esm
md5 d1c0b67118c7652685f81ecd50f3e5c5  docs/evidence/pilot_1a/oracle_wrap.py
md5 9f282ce08a883ec0d360a42373950fee  app/src/main/assets/fonts/kingthings_regular.fnt
```

## 質問

1. `pagecount`（`addl $1,0xc(%esi)`）に丸め・クランプ・下限が無いことを再確認する。
2. 空白ページ（`<hr>` 先頭、H>680 の画像）が総数に含まれることを `0xC7B33` の 2 ページで示す。
3. 0 行の本（空 DESC、887 冊中 1 冊）が 1 ページになるかを確認する。
4. 除算命令（ページ数 = 高さ / 680 の形）が本当に無いことを `0x577946` 周辺で再確認する。
5. 陰性対照: 19 行 1 ページ（`0x1C162` 相当）と 39 行 3 ページ（`0x8209A` 相当）を、行数とページ数の組で示す。

## 事実

### 1. pagecount カウンタに丸め・クランプ・下限は無い [確定(命令)]

- `0x577b40`（ページリストへの TextPage 追加関数）の末尾:
  - `0x577bf3: 83 46 0c 01  add DWORD PTR [esi+0xc],0x1` — 追加 1 ページごとに無条件 +1。
  - 入口の `0x577bc9: test edi,edi` / `0x577bcb: je 0x577bfa` は NULL ページのときだけ加算を飛ばす。内容（行数・高さ・空かどうか）は見ない。 [確定(命令)]
  - 逆操作は `0x577af8: 83 46 0c ff add DWORD PTR [esi+0xc],0xffffffff`（削除系 `0x577aa0` 内）のみ。 [確定(命令)]
- ページリスト `NiTList<TextPage*>`（vtable `0xA68A70`）のカウンタは `0x57887e: 8b 47 0c mov eax,[edi+0xc]` → `0x578881: 89 46 2c mov [esi+0x2c],eax` でそのまま S+0x2c にコピーされる。
  - `0x578876: cmp edi,ebx` / `0x578878: je 0x5788ed` — リストが NULL なら 0 のまま。
  - `0x578884: cmp DWORD PTR [edi+0xc],ebx` / `0x578887: je 0x5788ed` — 0 件でも 0 のまま。`max(1, n)` や下限クランプは無い。 [確定(命令)]
- pagecount trait（`0xFEF`）書き込み経路: `0x5927cf: mov DWORD PTR [esp+0x98],ebx`（`ebx=0` 初期化）→ `0x5928e5: fild DWORD PTR [esp+0x98]` → `0x5928fb: fstp DWORD PTR [esp]` → `0x5928fe: push 0xfef` → `0x59290d: call 0x58ceb0`（SetFloat）。区間 `0x5927cf..0x59290d` に加算・比較・クランプ・丸め命令は無い（`fild` は int→float 変換のみ、`|n| < 2^31`）。 [確定(命令)]
- `0x5927c0..0x592940` の命令種別 census: `idiv/div/fdiv/fidiv/fadd/frndint/cvt` は 0 件。`fild` は `0x5928e5`（pagecount）と `0x592933`（別 trait の書き込み）の 2 件のみ。 [確定(命令)]
- `0xC7B33` 用のページ追加経路の実命令は `0x577bd6`（ページ payload 設定）→ `0x577bf3`（カウンタ +1）。[確定(命令)]

### 2. `0xC7B33` の 2 ページと「空白ページ」の扱い [部分確定]

- ESM: `0x000C7B33` `MS45Bible`、flags `0x00`（book）、DESC 1193 B（末尾 NUL 含む）、`<hr>` 1 個。 [部分確定]（実データ走査）
- モデル再現（book 幅 510×1.25=637.5 px、Kingthings、mult=1.15、行高 35、`acc + 35 > 680` で改ページ、`<hr>` は強制改ページ）:

```text
0x000C7B33 flags=0x00 logical=15 display=58 pages=2 hr=1
break: display line 16, reason=hr, acc=315, logical_lines_on_page=9
page1: display=16 logical=9 chars=222 head='' tail='3E 345'
page2: display=42 logical=6 chars=789 head='' tail='ranetauw.'
```

- 15 論理行 × 35 = 525 <= 680 なので高さ改ページは 0 回。ページ分割は `<hr>` 1 回のみで、合計 2 ページ。`0x57881d: mov BYTE PTR [esp+0x34],0x1`（強制改ページフラグ）・`0x578822: mov DWORD PTR [esp+0x18],ebx`（保留改行クリア）・`0x577b6b: cmp BYTE PTR [esp+0x24],0x0` / `0x577b70: jne 0x577b8c`（新ページ確保）が根拠。 [確定(命令)]（フラグ・分岐）＋ [部分確定]（モデル値）
- ページ追加時に内容を問わず数えるため、`<hr>` が作った 2 ページ目も総数 `pagecount=2` に含まれる（`0x577bf3` の +1 と `0x578881` の m_uiCount コピー）。[確定(命令)]
- ただし `0xC7B33` の 2 ページは**どちらも空白ページではない**。page1 は chars=222、page2 は chars=789（page1 先頭・page2 先頭に空行はあるが、ページ全体は空ではない）。したがって「0xC7B33 の 2 ページで空白ページが総数に含まれることを示す」という前提は、実データ上は「`<hr>` が作ったページが総数に含まれる（2 ページ）」までしか示さない。 [部分確定]
- `0xC7B33` には `<hr>` 先頭も H>680 の画像も無い（`<IMG` 0 個、`<hr>` は 15 論理行中の 9 行目の後）。 [部分確定]
- `<hr>` ハンドラ `0x5787f5..0x578826` 自体はページを確保せず、フラグと保留改行カウンタだけを触る（`0x57881d` / `0x578822`）。ページ確保は次の run 追加時（`0x577b40`→`0x577b8c`→`0x577a10`）に起きる。先頭 `<hr>` 単独で空ページを追加する命令はこの区間に無い。 [確定(命令)]（区間の命令）＋ [部分確定]（帰結）
- H>680 画像は先行裁定 `tmp/re/v904_img_rules.md` 追記5 と `docs/evidence/pilot_1a/57_img_land.md` で「`acc + 0` のため白紙ページ 0 件」とされている（本便では画像経路の命令を再逆アセンブルしていない）。[部分確定]（既存資料の引用）＋ [推測]（ticket の括弧書き「H>680 の画像」が白紙ページを生むという前提は既存裁定と食い違う）

### 3. 0 行の本（空 DESC）は原作では pagecount 0、ポートモデルでは 1 ページ [部分確定]

- ESM 全 BOOK 887 件中、`flags bit0=0`（book）は 281 件で、DESC が空（終端 NUL を除いて長さ 0）は **1 件** `0x00001101` `MG05FingersBook`（`DESC=b'\x00'`、長さ 1 B、DATA 先頭 `0x00`）。 [部分確定]
- 参考: 全 887 件を flags 無視で数えると空 DESC は **307 件**（bit0=0 の 1 件 ＋ bit0=1 の scroll 306 件、いずれも `DESC=b'\x00'`）。「887 冊中 1 冊」は book 型（bit0=0）281 件中の 1 件の意味。 [部分確定]
- 原作命令: 本文先頭文字の分類が `1` でなければページリストを作らない。
  - `0x577d95: mov DWORD PTR [esp+0x58],ebx`（ページリストを NULL 初期化）
  - `0x577d99: call 0x574e00`（先頭文字分類）、`0x577dae: cmp DWORD PTR [esp+0x14],0x1`、`0x577db3: jne 0x578867`（class != 1 でページリスト生成を飛ばす）
  - 空文字列の先頭 `'\0'` は class `0x20`（v884 §8）。よって `0x578876` で `edi=0` → `pagecount=0.0` のまま。下限クランプが無いので `0` がそのまま出力される。 [確定(命令)]（v884 の実読と本便の objdump 再確認）
- ポートモデル（`/tmp/opencode/v919_page_round.py`、`oracle_wrap.py` と app 同型）: 空本文でも `wrap` は `[(0,0)]` を返し（`oracle_wrap.py:262`）、`ui_book_reader.cpp:479-480` の `if (lines.empty()) lines.push_back(...)` と `:725` の無条件 `pages.push_back(...)` により **pages=1**（空ページ 1 枚）。 [部分確定]
- ただし app の実際の開本経路は `renderer.cpp:4825-4833` で `body.empty()` を検出して開本を拒否する（`LOGW("openBook: ... empty DESC")`、v900 既述）。したがって実機では空 DESC の本は 1 ページ表示にならず、`paginate` を直接呼んだ場合だけ pages=1。原作 `pagecount` は 0。 [部分確定]（コード実読）

### 4. `0x577946` 周辺に除算命令は無い [確定(命令)]

- `0x577840..0x577a03` の 155 命令を census: `idiv/div/fdiv/fidiv/frndint` は **0 件**。浮動小数は `0x57791d: fld [ebp+0x28]` / `0x577923: fsub [ebp+0x34]` / `0x577929: fadd [edx]` と `0x57792b: call 0x9828c0`（ftol）`0x577930: mov [edi+0x20],eax` の行高（フォントグリフ寸法）計算だけで、ページ数・680 の式ではない。
- ページ分割の実命令:

```text
57793b: 8b 43 18             mov eax,[ebx+0x18]      ; 行高
57793e: 03 47 14             add eax,[edi+0x14]      ; ページ積算 acc
577943: 03 43 20             add eax,[ebx+0x20]      ; (n-1) 改行分
577946: 3b 47 1c             cmp eax,[edi+0x1c]      ; wraplimit (680)
577949: 7e 51                jle 0x57799c            ; <= なら同一ページ
57794b..577988               高さ超過時の新規 TextPage 確保 (0x57794b push 0x3c)
57799c..5779ae               同一ページ側: [edi+0x14] += 行高+改行分
```

  `cmp` と `jle` の比較だけで、除算・切り上げ・切り捨て・round は存在しない。改ページは「加算前の strict `>` 比較」で、ページ数は `0x577bf3` の +1 の積み上げ。 [確定(命令)]
- `0x592390..0x592a60` の fdiv 群（`0x59256e`・`0x592582`・`0x5925a7`・`0x5925c0`・`0x5925db` 等）は色/alpha 正規化ブロック（`0x592553..0x592613`、v884 §6）にあり、pagecount 書き込み区間 `0x5927cf..0x59290d` と無関係。pagecount 側は `fild`（`0x5928e5`）と `fstp`（`0x5928fb`）だけ。 [確定(命令)]（fdiv 位置と pagecount 経路）＋ [部分確定]（色正規化という意味づけは v884 の既読）

## 陰性対照

```text
FormID      flags 種別    logical display pages 分割理由
0x0001C162  0x01  scroll  19      213     1     scroll は高さ改ページ無し（pages=1 固定）
0x0001C162* 0x00  book(* )19      205     1     仮に book 扱いでも 19*35=665 <= 680
0x0008209A  0x00  book    39      133     3     hr(line24, acc245, 7論理) + height(line96, acc665, 19論理) + 残13論理
0x000C7B33  0x00  book    15      58      2     hr(line16, acc315, 9論理) + 残6論理
```

- 19 行 1 ページ: `0x1C162` は実データでは flags `0x01`（scroll）のため pages=1 は scroll 規則でもある。仮に book 扱いでも論理 19 行 × 35 = 665 <= 680 で pages=1（display 205）。 [部分確定]（モデル再現）
- 39 行 3 ページ: `0x8209A`（flags `0x00` book）は論理 39 行、ページ内訳 [7, 19, 13] 論理行、display 133、pages=3。2 ページ目は `acc=665`（19 論理行）で次の 20 論理行目が `665+35=700 > 680` となり高さで割れる（19 行/頁、strict `>` の境界と一致）。 [部分確定]（モデル再現）
- 0 行の本: `0x1101` は原作 pagecount=0、ポートモデル pages=1（差あり）、app 実経路は `body.empty()` で開本拒否。 [部分確定]

## 停止条件判定

- **ページ数の丸め命令は不発見のため不発火**。`0x577840..0x577a03`・`0x5787f0..0x5788f0`・`0x5927cf..0x59290d` に、pagecount の丸め・除算・クランプ（下限 `max(1,..)` を含む）は無い。 [確定(命令)]
- なお `0x577923`（`fsub`）・`0x577929`（`fadd`）・`0x57792b`（`call 0x9828c0`、ftol）は行高計算の条件（`[esi+0x1c]` 非 NULL かつ文字列先頭 != 0、`0x5778df..0x5778eb`）で走るが、結果は行高 `[edi+0x20]` でページ数ではない。丸め命令と誤認しないようアドレスと条件を明記する。 [確定(命令)]
- したがって item 1〜4 と陰性対照まで実施した。 [部分確定]

## 未確認

- 空白ページ（先頭 `<hr>`・H>680 画像）の実機/エミュレータ観測。本便は端末未使用。既存裁定 v904 追記5 / 57_img_land は H>680 画像で白紙ページ 0 件としており、ticket の括弧書きと食い違う。 [部分確定]（既存資料）／実挙動は [推測]。
- `0x57881d` の強制改ページフラグ `[esp+0x34]` が `0x577b40` の第 3 引数 `[esp+0x24]` へ渡る完全な引数対応は本便で再追跡していない（`0x577b6b`/`0x577b8c` の分岐実読まで）。 [部分確定]／完全な伝播は [推測]。
- 実機ログでの pages= 突合は端末不使用のため未実施（モデル再現は oracle_wrap.py と app 規則の再実装）。 [推測]
- 0 行の本を原作クライアントで実際に開いたときの UI 挙動（pagecount=0 のとき BookMenu がどう表示するか）は未実行。 [推測]
- `0x577a10` ページ生成時のページリストへの直接追加経路が `0x577b40` 経由に一本化されているかは既存 v884 の記載を踏襲し、本便では call 関係を再全列挙していない。 [部分確定]／[推測]

## 次

- 空 DESC の 1 冊（`0x00001101`）について、原作 pagecount=0 とポート既存の `openBook` 空本文ガード（`renderer.cpp:4825`）の整合を確認する。ポートの `paginate` 単体 pages=1 を「原作 1 ページ」と読み替えないよう、受入条件の文言を分けるチケットを起票する。
- 空白ページの括弧書き（先頭 `<hr>`、H>680 画像）を、実データ検体（v904 の `0x22DB0` 等）または実機観測で検証し、v904 追記5 / 57_img_land の「白紙ページ 0 件」と ticket 文言のどちらが正しいか裁定する。
- 必要なら `0x577c10` の `<hr>` フラグ（`[esp+0x34]`）から `0x577b40` 第 3 引数（`[esp+0x24]`）への受け渡しを別 RE で 1 点確認する。

## 追記（親レーン、2026-12-15）— 650 画像 2 冊の実測

現行 app（build_uv 後、emulator-5554）で `readbook`:

```text
0x00003AA3 flags=0 imgs=2 490x650 lines=3 pages=2
  bodyChars=32、IMG MS02Page01/02、足切りは <HR>（DESC に IMG1 ... <HR> ... IMG2）
0x000228F1 flags=0 imgs=2 490x650 lines=4 pages=2
  bodyChars=34、IMG MysteriumXarxesPg1/2、DESC に <HR> を挟む
```

- どちらも **pages=2** で、記録されていた 1 ではない。ページ 2 は
  `<HR>` の強制改ページ後に来る 2 枚目の画像を含むページで、白紙ページではない。
- 画像高さは 680 判定に加算されない（`tmp/re/v904_img_rules.md` 追記5 の acc+0）。
  したがって 650/1024 の画像そのものは改ページを起こさず、ここでの 2 ページは
  `<hr>` の one-shot 改ページ（`0x57881d`）で説明できる。
- 1024 画像の 3 冊（0x22DB0 / 0x94085 / 0xCD31E）は **flags=1 の scroll** で
  wrap=490 / pages=1。book 側の 1024 検体は 35 冊には無い。
- 既存裁定「白紙ページ 0 件」は維持。旧「H>680 で白紙」の記述は 追記5 の acc+0 と
  食い違うため、この 2 冊では `<hr>` 由来の 2 ページと整理する。
- app に `paginate: image line accBefore=... pageBreakBefore=...` を追加し、実測:
```text
0x00003AA3: image line accBefore=0.0 pageBreakBefore=0 logicalStart=1
             image line accBefore=35.0 pageBreakBefore=1 logicalStart=1
             lines=3 pages=2
0x000228F1: image line accBefore=0.0 pageBreakBefore=0 logicalStart=1
             image line accBefore=35.0 pageBreakBefore=0 logicalStart=1
             lines=4 pages=2
0x00022DB0: (scroll, flags=1) lines=6 pages=1（1024 画像、book 判定なし）
```
- 0x3AA3 は 2 枚目画像の行で `pageBreakBefore=1`、0x228F1 は画像の前の行で
  `<hr>` 改ページが起きて 2 枚目画像は accBefore=35.0 の続き行。どちらも
  画像高さは acc に加算されず、白紙ページは 0 件のまま。
