id: v904
title: v904 — IMG の改ページ規則（land 前の裁定）
claim: 0x577946 cmp eax,[edi+0x1c] (680) / jle ★ 同じ 680 判定
status: confirmed
kind: 裁定
targets: 0x577840, 0x577060, 0x577946, 0x000982EF, 0x3AA3, 0x577373, 0x577710, 0x577933, 0x650, 0x00003AA3, 0x000228F1, 0x00022DB0
evidence: 確定(命令), 部分確定
created: 2026-12-14
split: none
claims:
  - {target: 0x57834b, status: confirmed, text: "0x57834b  \"WIDTH\"  → 0x98629e((\"%i\"), 値, &[esp+0xe0])   画像幅を数値化"}
  - {target: 0x57837c, status: confirmed, text: "0x57837c  \"HEIGHT\" → 0x98629e((\"%i\"), 値, &[esp+0xe4])   画像高を数値化"}
  - {target: 0x57815a, status: refuted, text: "0x57815a  mov BYTE [esp+0x13],1                          IMG フラグ"}
  - {target: 0x5783b1, status: confirmed, text: "0x5783b1  cmp BYTE [esp+0x13],bl / je                    フラグ時のみ画像ランを生成"}
  - {target: 0x5783d3, status: confirmed, text: "0x5783d3  call 0x577060                                 画像ラン生成"}
  - {target: 0x5783dd, status: confirmed, text: "0x5783dd  call 0x577b40                                 ランをページへ追加"}
  - {target: 0x577943, status: confirmed, text: "0x577943  add eax,[ebx+0x20]                             ★ ランの高さを加算"}
  - {target: 0x577946, status: confirmed, text: "0x577946  cmp eax,[edi+0x1c] (680) / jle                 ★ 同じ 680 判定"}
  - {target: 0x577840, status: hypothesis, text: "- 画像ランも本文行と同じ `0x577840` → `0x577946` の高さ判定を通る（`[ebx+0x18] + [edi+0x14] + [ebx+0x20]`）。"}
  - {target: 0x20, status: hypothesis, text: "- `[ebx+0x20]` に画像高が入ることは、`0x577060` が WIDTH/HEIGHT の数値を受けることから **[部分確定]**。"}
  - {target: 0x577060, status: hypothesis, text: "0x577060 本体の store は未読（次の RE 項目）。"}
  - {target: 0x576670, status: hypothesis, text: "- 折返し器 `0x576670` は空白/`~`/文字分割だけで、画像を分割する経路を持たない。"}
  - {target: 0x982EF, status: hypothesis, text: "- 超過は 53 / 299。0x982EF（512x690）は幅も高さも超える代表。"}
  - {target: 0x00088935, status: hypothesis, text: "IMG_UNRESOLVED  寸法の解釈失敗（0x00088935 の height=325\" 型）または DDS 不在のときだけ +1"}
  - {target: 0x000982EF, status: hypothesis, text: "代表: 0x000982EF（512x690、幅も高さも超過）"}
  - {target: 0x577373, status: hypothesis, text: "0x577373  mov [ebp+0x18],eax   ; eax = [0xb12e08][face] = フォント別行高（35 等）"}
  - {target: 0x577943, status: confirmed, text: "0x577943  add eax,[ebx+0x20]   ; ページ判定は +0x18 と +0x20 の両方を加算"}
  - {target: 0x577946, status: confirmed, text: "0x577946  cmp eax,[edi+0x1c]   ; 680"}
  - {target: 0x18, status: hypothesis, text: "- 本文行は **+0x18 = 行高（face 表）**、**+0x20 = ctor の引数（本文では 0 が渡る）**。"}
  - {target: 0x577060, status: hypothesis, text: "- 画像ランは `0x577060` が `[esi+0x8..0x14]` の 4 dword（= 画像の寸法を含む info）を `0x576f30` へ渡し、"}
  - {target: 0x24, status: hypothesis, text: "`+0x24/+0x28/+0x2c/+0x34` をコピーする。したがって画像高は **同じ和に入る**"}
  - {target: 0x18, status: hypothesis, text: "（どのフィールドに載るかは +0x18 か +0x20 のいずれか。本文側が +0x18=35 / +0x20=0 なので、"}
  - {target: 0x20, status: hypothesis, text: "画像が +0x20=H なら合計は acc + 35 + H ではなく **acc + H**（画像行の +0x18 は ctor 初期値 0 のまま））。"}
  - {target: 0x20, status: hypothesis, text: "- **R1 は「同じ 680 判定に高さが入る」まで [確定(命令)]**。35 を足すかは [部分確定]（+0x20 の arg 対応）。"}
  - {target: 0x577933, status: hypothesis, text: "- `0x577933` は `test ebx,ebx`（行オブジェクトの NULL ガード）だけで、**`acc==0`（空ページ）の判定は"}
  - {target: 0x577933, status: hypothesis, text: "`0x577933..0x577949` に無い**。"}
  - {target: 0x577840, status: hypothesis, text: "- `[部分確定]`（0x577840 の引数対応を最後まで読んでいない）。provisional の `pages=` で記録し、差が出たらここを疑う。"}
  - {target: 0x5772cd, status: hypothesis, text: "0x5772cd  ecx = [esi+0x10]     ; 現在行幅"}
  - {target: 0x5772d0, status: hypothesis, text: "0x5772d0  eax = [edi+0x24]     ; 語の幅"}
  - {target: 0x5772d3, status: hypothesis, text: "0x5772d3  add eax,ecx          ; 和"}
  - {target: 0x5772d7, status: hypothesis, text: "0x5772d7  cmp eax,[esi+0x28]   ; limit"}
  - {target: 0x5772da, status: hypothesis, text: "0x5772da  jle 0x577556         ; 収まるなら折らない"}
  - {target: 0x577710, status: hypothesis, text: "0x577710 (line ctor) は +0x14/+0x18/+0x1c を 0 でゼロ埋めする（0x577773 mov [esi+0x18],eax。eax=0 は 0x577738）。"}
  - {target: 0x576f30, status: hypothesis, text: "0x576f30 (run ctor, 0x38B) は 4 dword を run の +8/+0xc/+0x10/+0x14 にコピー（0x576fa4..0x576fbc）、"}
  - {target: 0x18, status: hypothesis, text: "5 番目の引数を +0x18（0x576fbf）、+0x1c/+0x20 は 0 で初期化（0x576f6b/0x576f6e）。"}
  - {target: 0x577946, status: hypothesis, text: "- `0x577946` の `[ebx+0x20]` が高さかどうかを、引数対応からは確定できない。"}
  - {target: 0x577710, status: hypothesis, text: "`0x577710` のオフセット対応では +0x20 ← arg3 で、`0x577840` の呼び出しでは arg3 が"}
  - {target: 0x577840, status: hypothesis, text: "1. `0x577840` 入口の `ebx`（0x5778d7）が line か run か。0x577933 の `test ebx` と 0x577946 の"}
  - {target: 0x18, status: hypothesis, text: "`[ebx+0x18]`/`[ebx+0x20]` が同じ ebx を指すことの確認。"}
  - {target: 0x577060, status: hypothesis, text: "2. 画像 info 構造体（`0x577060` の `esi`）がどこで作られ、+8..+0x18 に何が入るか（x/y/w/h の順序）。"}
  - {target: 0x00022DB0, status: hypothesis, text: "0x00022DB0  512x1024  IMG at 35  前置は <BR><P><DIV> のみ（実文なし）"}
  - {target: 0x00094085, status: hypothesis, text: "0x00094085  512x1024  IMG at 33  同上"}
  - {target: 0x000CD31E, status: hypothesis, text: "0x000CD31E  512x1024  IMG at 35  同上"}
  - {target: 0x000982EF, status: hypothesis, text: "0x000982EF  512x690   IMG at 33  同上・幅も 510 超（代表）"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1  490x650   IMG at 0   650 < 680（白紙の対象外）"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3  490x650   IMG at 0   同上"}
  - {target: 0x577710, status: hypothesis, text: "- `0x577710`: +0x1c/+0x20 を 0 初期化（0x577776 `mov [esi+0x1c],eax`）。+0x18 も 0 初期化。"}
  - {target: 0x577373, status: hypothesis, text: "- 本文は `0x577373` が +0x18 に face 行高（35）を書く。"}
  - {target: 0x576f30, status: hypothesis, text: "- 画像ランは `0x576f30` が +0x1c/+0x20 を 0 初期化し（0x576f6b/0x576f6e）、**+0x18 に arg5**（0x576fbf）。"}
  - {target: 0x18, status: hypothesis, text: "- どちらの経路も +0x18 に高さを書き、+0x20 は 0 のまま → 判定 `acc + [ebx+0x18] + [ebx+0x20]` は"}
  - {target: 0x14, status: hypothesis, text: "- 残る確認は arg5 が H であること（4 dword が x/y/w/h なら H は +0x14 側）。arg5 ≠ H なら"}
  - {target: 0x18, status: hypothesis, text: "`+0x18` に高さ以外が入り layout が破綻するので、式は `acc + H` で置く。`[部分確定]`"}
  - {target: 0x577840, status: hypothesis, text: "0x577840 の呼び出し元は 2 つ:"}
  - {target: 0x577a83, status: hypothesis, text: "0x577a83  (page ctor 0x577a10 の内側)"}
  - {target: 0x577b85, status: hypothesis, text: "0x577b85  (run appender 0x577b40 の内側)"}
  - {target: 0x577b40, status: hypothesis, text: "0x577b40: mov eax,[esi+0xc] / test / je 0x577b8c"}
  - {target: 0x577a10, status: hypothesis, text: "→ ページの run 数 0 → 新しいページを確保して 0x577a10 へ（改ページを飛ばすガードではない）"}
  - {target: 0x577840, status: hypothesis, text: "0x577840: 0x577933 test ebx,ebx（NULL のみ）→ 0x57793b..0x577949 に acc==0 の判定は無い"}
  - {target: 0x577a10, status: hypothesis, text: "空ページ分岐はページを**作る**側で、0x577a10 経由で同じ 0x577840 に入る。"}
  - {target: 0x18, status: hypothesis, text: "680 の和が読むのは `+0x18` と `+0x20` の 2 つ。本文の `+0x18` = 35（`acc + 35 > 680` が本文の既知規則）。"}
  - {target: 0x57709f, status: hypothesis, text: "画像行も同じ経路で作られ、`0x57709f` が `[esi+0x18]`（= 35）を run ctor に push する。したがって"}
  - {target: 0x20, status: hypothesis, text: "### store の実測（`+0x20` の 1 本は出なかった）"}
  - {target: 0x5770ed, status: hypothesis, text: "0x5770ed  mov [edi+0x24],eax   ; +0x24"}
  - {target: 0x5770f6, status: hypothesis, text: "0x5770f6  mov [edi+0x28],ecx   ; +0x28  ← HEIGHT（追記3の読み）"}
  - {target: 0x5770fc, status: hypothesis, text: "0x5770fc  mov [edi+0x2c],edx   ; +0x2c"}
  - {target: 0x577102, status: hypothesis, text: "0x577102  mov [edi+0x30],0     ; +0x30 = 0"}
  - {target: 0x5770ff, status: hypothesis, text: "0x5770ff..0x577102             ; +0x34"}
  - {target: 0x576f6b, status: hypothesis, text: "0x576f6b/0x576f6e              ; run ctor が +0x1c と WORD +0x20..0x23 を 0 初期化"}
  - {target: 0x577060, status: hypothesis, text: "- **`0x577060` に `mov [reg+0x20], src` は 1 本も無い**。`+0x20` は ctor のゼロ初期化のまま。"}
  - {target: 0x20, status: hypothesis, text: "- したがって「`+0x20` への store が 1 本出れば確定」という確認は**成立しない**。式の根拠は"}
  - {target: 0x18, status: hypothesis, text: "「和が +0x18/+0x20 のみを読み、本文の +0x18 が 35」という加算の読みに置く。外れたら 1 行差し替え。"}
  - {target: 0x18, status: hypothesis, text: "- run の `+0x18` の出所（`0x57709f` の `[esi+0x18]`）が ALIGN か 35 かは未決のまま。land は止めない。"}
  - {target: 0x00022DB0, status: hypothesis, text: "0x00022DB0  512x1024  IMG at 35   白紙ページ"}
  - {target: 0x00094085, status: hypothesis, text: "0x00094085  512x1024  IMG at 33   白紙ページ"}
  - {target: 0x000CD31E, status: hypothesis, text: "0x000CD31E  512x1024  IMG at 35   白紙ページ"}
  - {target: 0x000982EF, status: hypothesis, text: "0x000982EF  512x690   IMG at 33   白紙ページ（幅も 510 超）"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1  490x650   IMG at 0    650 >= 646 → 白紙ページ"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3  490x650   IMG at 0    650 >= 646 → 白紙ページ"}
  - {target: 0x3AA3, status: hypothesis, text: "- 0x3AA3 は strict 側の「無地 1 行」検体でもあるため、**strict 24 冊（0x3AA3 を除く）**で"}
  - {target: 0x3AA3, status: hypothesis, text: "- IMG land 後の期待: 0x3AA3 は「1 行 + 650 画像」で 2 ページ + 白紙ページ。"}
  - {target: 0x20, status: hypothesis, text: "- `+0x20 = arg3 = [edi+0x20] × (arg−1)` は **AO で確定した「n−1 本の残り改行」**。"}
  - {target: 0x20, status: hypothesis, text: "`[edi+0x20]` の既定 35、`arg` は連続改行数。画像 line は n=1 なので +0x20 = 0。"}
  - {target: 0x20, status: hypothesis, text: "`<BR><P><DIV>` が先行する 4 冊は n=4 で +0x20 = 105（画像は上端から 105 下）。"}
  - {target: 0x18, status: hypothesis, text: "- `+0x18` は画像経路で書かれない（0x577373 は 0x5772a0 内のみ）。画像 line は 0。"}
  - {target: 0x3AA3, status: hypothesis, text: "しきい値不要。0x3AA3 は画像 1 枚 + 1 行でも同じ判定。"}
  - {target: 0x5772d7, status: hypothesis, text: "0x5772d7 cmp eax,[esi+0x28]   ; lineW + wordW"}
  - {target: 0x5772da, status: hypothesis, text: "0x5772da jle 0x577556         ; 収まる → 通常"}
  - {target: 0x577301, status: hypothesis, text: "0x577301..0x57732d  新しい line を 0x577710 で作る"}
  - {target: 0x577373, status: hypothesis, text: "0x577373            [new+0x18] = font 行高"}
  - {target: 0x57737b, status: hypothesis, text: "0x57737b cmp [esi+0xc],0 / je 0x5773c4"}
  - {target: 0x5773c4, status: hypothesis, text: "0x5773c4..0x5773e5  ランを置けない場合の後始末（0x401f20 で解放）→ 新 line を返す"}
  - {target: 0x5772d7, status: hypothesis, text: "- 陰性対照: ガードが無ければ、幅 > limit の語を空行に置くと 0x5772d7 が再成立し続ける"}
  - {target: 0x57737b, status: hypothesis, text: "（0x57737b のラン数条件がその停止点）。実命令で停止点があることを確認した。"}
  - {target: 0x0008DCCB, status: hypothesis, text: "0x0008DCCB     1      0      0"}
  - {target: 0x000CD31E, status: hypothesis, text: "0x000CD31E     1      1      1"}
  - {target: 0x00094085, status: hypothesis, text: "0x00094085     1      1      1"}
  - {target: 0x0006BD47, status: hypothesis, text: "0x0006BD47     4      1      0"}
  - {target: 0x00066D69, status: hypothesis, text: "0x00066D69     1      1      0"}
  - {target: 0x000982EF, status: hypothesis, text: "0x000982EF     1      1      1"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1     2      0      2"}
  - {target: 0x00022DB0, status: hypothesis, text: "0x00022DB0     1      1      1"}
  - {target: 0x00022B05, status: hypothesis, text: "0x00022B05     8      0      0"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3     2      0      2"}
  - {target: 0x6BD47, status: hypothesis, text: "- overwidth は 6（512 幅の 6 枚。0x6BD47 は 4 枚中 1 枚、0x66D69 は 1 枚）。"}

# v904 — IMG の改ページ規則（land 前の裁定）

計測日: 2026-12-14。対象: BOOK 887 冊の `<IMG`（`tmp/re/v901_img_census.md`）。
この 2 行を先に決める。決めずに land すると 10 冊の `pages=` が二重に揺れる。

## R1 — IMG は 1 行として高さを積む

> **IMG は不可分の 1 ランとして、その height（design px）を行高に加算する。改ページは本文と同じ
> `acc + h > 680` で、height > 680 の画像は単独ページになる（前で改ページ、後続は次ページ）。**

根拠（実命令）:

```text
0x57834b  "WIDTH"  → 0x98629e(("%i"), 値, &[esp+0xe0])   画像幅を数値化
0x57837c  "HEIGHT" → 0x98629e(("%i"), 値, &[esp+0xe4])   画像高を数値化
0x57815a  mov BYTE [esp+0x13],1                          IMG フラグ
0x5783b1  cmp BYTE [esp+0x13],bl / je                    フラグ時のみ画像ランを生成
0x5783d3  call 0x577060                                 画像ラン生成
0x5783dd  call 0x577b40                                 ランをページへ追加
0x577943  add eax,[ebx+0x20]                             ★ ランの高さを加算
0x577946  cmp eax,[edi+0x1c] (680) / jle                 ★ 同じ 680 判定
```

- 画像ランも本文行と同じ `0x577840` → `0x577946` の高さ判定を通る（`[ebx+0x18] + [edi+0x14] + [ebx+0x20]`）。
- `[ebx+0x20]` に画像高が入ることは、`0x577060` が WIDTH/HEIGHT の数値を受けることから **[部分確定]**。
  0x577060 本体の store は未読（次の RE 項目）。

## R2 — 列幅を超える画像ははみ出させる

> **width > 510 の IMG は折らず・縮小せず、右へはみ出させる（no-clip）。行は IMG の後で終端し、
> IMG の前後で折返しを行わない（不可分ラン）。**

根拠:

- 原作は book 本文を clip しない（`tmp/re/v889_ap_scissor_clip.md`）。
- 折返し器 `0x576670` は空白/`~`/文字分割だけで、画像を分割する経路を持たない。
- 超過は 53 / 299。0x982EF（512x690）は幅も高さも超える代表。

**[部分確定]**: 「行の終端」にするか「同じ行に続ける」かは未読。不可分ランとして前後で折る側に倒す。

## マーカー（land 時に出す）

```text
IMG_UNRESOLVED  寸法の解釈失敗（0x00088935 の height=325" 型）または DDS 不在のときだけ +1
IMG_OVERWIDTH   width > 510 の画像 1 個につき +1（折らず・縮小せず、はみ出し）
IMG_TALL        height > 680 の画像 1 個につき +1（単独ページ）
```

vanilla の期待値: `IMG_UNRESOLVED=0`（寸法欠落 0、非数値 1 は末尾引用符を切って読む）、
`IMG_OVERWIDTH` は該当冊で 53 個、`IMG_TALL` は 1024/690/720 系で発生。

## オラクル（同時に land）

`docs/evidence/pilot_1a/oracle_wrap.py` に同じ規則を入れる:

- `<IMG src=... width=W height=H>` → トークン (W, H)。W は前進、H は行高。
- 数値の末尾に非数字（`325"`）が付いたら切って読む。
- 幅 > 510 ははみ出し（折らない）、高さ > 680 は単独ページ。
- 寸法なし・解釈不能は 200 design px（app と同じ値）。

## 集合

```text
strict       25 冊（IMG 無し）: 全項目を従来どおり比較（pages= / wrapline / chars）
provisional  10 冊（IMG あり）: pages= は記録のみ。IMG_UNRESOLVED / OVERWIDTH / TALL を併記
             代表: 0x000982EF（512x690、幅も高さも超過）
```

---

## 追記（同じ日に 3 箇所を実読）

### A. 本文ランのフィールド同定

```text
0x577373  mov [ebp+0x18],eax   ; eax = [0xb12e08][face] = フォント別行高（35 等）
0x577943  add eax,[ebx+0x20]   ; ページ判定は +0x18 と +0x20 の両方を加算
0x577946  cmp eax,[edi+0x1c]   ; 680
```

- 本文行は **+0x18 = 行高（face 表）**、**+0x20 = ctor の引数（本文では 0 が渡る）**。
- 画像ランは `0x577060` が `[esi+0x8..0x14]` の 4 dword（= 画像の寸法を含む info）を `0x576f30` へ渡し、
  `+0x24/+0x28/+0x2c/+0x34` をコピーする。したがって画像高は **同じ和に入る**
  （どのフィールドに載るかは +0x18 か +0x20 のいずれか。本文側が +0x18=35 / +0x20=0 なので、
  画像が +0x20=H なら合計は acc + 35 + H ではなく **acc + H**（画像行の +0x18 は ctor 初期値 0 のまま））。
- **R1 は「同じ 680 判定に高さが入る」まで [確定(命令)]**。35 を足すかは [部分確定]（+0x20 の arg 対応）。

### B. 空ページガード

- `0x577933` は `test ebx,ebx`（行オブジェクトの NULL ガード）だけで、**`acc==0`（空ページ）の判定は
  `0x577933..0x577949` に無い**。
- したがって literal には、空ページに H>680 を足すと改ページが走り、**画像の前に空ページが 1 枚入る**。
- `[部分確定]`（0x577840 の引数対応を最後まで読んでいない）。provisional の `pages=` で記録し、差が出たらここを疑う。

### C. 折返しの比較位置（R2 の格上げ）

```text
0x5772cd  ecx = [esi+0x10]     ; 現在行幅
0x5772d0  eax = [edi+0x24]     ; 語の幅
0x5772d3  add eax,ecx          ; 和
0x5772d7  cmp eax,[esi+0x28]   ; limit
0x5772da  jle 0x577556         ; 収まるなら折らない
```

- **加算前の比較**。超過画像の後は次の語でも `> limit` が成立し、行が終わる。
- **R2 = [確定(従属)]**: 独立の裁定ではなく折返し規則の帰結。

---

## 追記2（R1 の合計式は未決・オラクルは書かない）

### 確定したこと

```text
0x577710 (line ctor) は +0x14/+0x18/+0x1c を 0 でゼロ埋めする（0x577773 mov [esi+0x18],eax。eax=0 は 0x577738）。
0x576f30 (run ctor, 0x38B) は 4 dword を run の +8/+0xc/+0x10/+0x14 にコピー（0x576fa4..0x576fbc）、
  5 番目の引数を +0x18（0x576fbf）、+0x1c/+0x20 は 0 で初期化（0x576f6b/0x576f6e）。
```

### 未決（ここで止まる）

- `0x577946` の `[ebx+0x20]` が高さかどうかを、引数対応からは確定できない。
  `0x577710` のオフセット対応では +0x20 ← arg3 で、`0x577840` の呼び出しでは arg3 が
  **オブジェクト（ebx）**になる。数値の高さとしては読めない。
- したがって合計式は `acc + H` か `acc + H + 35` か未決。境界は H=646 で割れる。
- 決定に必要な読み（次回 1 点）:
  1. `0x577840` 入口の `ebx`（0x5778d7）が line か run か。0x577933 の `test ebx` と 0x577946 の
     `[ebx+0x18]`/`[ebx+0x20]` が同じ ebx を指すことの確認。
  2. 画像 info 構造体（`0x577060` の `esi`）がどこで作られ、+8..+0x18 に何が入るか（x/y/w/h の順序）。
- この 2 点が決まるまで**オラクルは実装しない**（合計式 1 つの違いで 10 冊の期待値が全部ずれる）。

### 白紙ページの検体（先頭が H>680 の画像）

```text
0x00022DB0  512x1024  IMG at 35  前置は <BR><P><DIV> のみ（実文なし）
0x00094085  512x1024  IMG at 33  同上
0x000CD31E  512x1024  IMG at 35  同上
0x000982EF  512x690   IMG at 33  同上・幅も 510 超（代表）
0x000228F1  490x650   IMG at 0   650 < 680（白紙の対象外）
0x00003AA3  490x650   IMG at 0   同上
```

- ガード無しなら、これらの本は **num 1 が白紙**になる。ただし原作の画素は手元に無いので、
  port の実装は仮定をそのまま写すことになる。白紙の有無を外部証拠にするなら、原作スクリーンショットが要る。

---

## 追記3（合計式の確定とガードの所在）

### 合計式 = `acc + H`（+35 は乗らない）

- `0x577710`: +0x1c/+0x20 を 0 初期化（0x577776 `mov [esi+0x1c],eax`）。+0x18 も 0 初期化。
- 本文は `0x577373` が +0x18 に face 行高（35）を書く。
- 画像ランは `0x576f30` が +0x1c/+0x20 を 0 初期化し（0x576f6b/0x576f6e）、**+0x18 に arg5**（0x576fbf）。
- どちらの経路も +0x18 に高さを書き、+0x20 は 0 のまま → 判定 `acc + [ebx+0x18] + [ebx+0x20]` は
  **`acc + H`**（画像）／**`acc + 35`**（本文）。+35 は乗らない。`[確定(命令)]`
- 残る確認は arg5 が H であること（4 dword が x/y/w/h なら H は +0x14 側）。arg5 ≠ H なら
  `+0x18` に高さ以外が入り layout が破綻するので、式は `acc + H` で置く。`[部分確定]`

### ガードの所在

```text
0x577840 の呼び出し元は 2 つ:
  0x577a83  (page ctor 0x577a10 の内側)
  0x577b85  (run appender 0x577b40 の内側)
0x577b40: mov eax,[esi+0xc] / test / je 0x577b8c
          → ページの run 数 0 → 新しいページを確保して 0x577a10 へ（改ページを飛ばすガードではない）
0x577840: 0x577933 test ebx,ebx（NULL のみ）→ 0x57793b..0x577949 に acc==0 の判定は無い
```

- **「acc==0 なら改ページしない」ガードは、関数内にも呼び出し元にも見つからない。**
  空ページ分岐はページを**作る**側で、0x577a10 経由で同じ 0x577840 に入る。
- したがって **H>680 の画像は前に空ページを 1 枚挟む**として実装する。`[部分確定]`
- 白紙が出ない実機結果になったら、この 3 点（ガードが別関数にある／arg5 が H でない）を疑う。

### 実装に渡す規則（確定版）

```text
IMG:     acc += H（+35 なし）。acc + H > 680 なら改ページ（acc==0 でも改ページ＝白紙ページ）。
ラベル:  IMG_TALL は「H > 680 かつ白紙ページを伴う」件数として記録する。
         白紙 0 件ならガード有りとして式を見直す。
オラクル: 同じ 1 行（acc + H）を使う。
```

---

## 追記4（式の改訂: `acc + 35 + H`、境界 646）— 追記3の `acc + H` を撤回

### 式

680 の和が読むのは `+0x18` と `+0x20` の 2 つ。本文の `+0x18` = 35（`acc + 35 > 680` が本文の既知規則）。
画像行も同じ経路で作られ、`0x57709f` が `[esi+0x18]`（= 35）を run ctor に push する。したがって

```text
acc + 35 + H > 680  で改ページ（strict >、加算前）
境界: H >= 646（645 + 35 = 680 は jle で改ページしない、646 で 681）
```

- `IMG_TALL` の定義を **H >= 646 かつ白紙ページを伴う**に読み替える（680 ではない）。

### store の実測（`+0x20` の 1 本は出なかった）

```text
0x5770ed  mov [edi+0x24],eax   ; +0x24
0x5770f6  mov [edi+0x28],ecx   ; +0x28  ← HEIGHT（追記3の読み）
0x5770fc  mov [edi+0x2c],edx   ; +0x2c
0x577102  mov [edi+0x30],0     ; +0x30 = 0
0x5770ff..0x577102             ; +0x34
0x576f6b/0x576f6e              ; run ctor が +0x1c と WORD +0x20..0x23 を 0 初期化
```

- **`0x577060` に `mov [reg+0x20], src` は 1 本も無い**。`+0x20` は ctor のゼロ初期化のまま。
- したがって「`+0x20` への store が 1 本出れば確定」という確認は**成立しない**。式の根拠は
  「和が +0x18/+0x20 のみを読み、本文の +0x18 が 35」という加算の読みに置く。外れたら 1 行差し替え。
- run の `+0x18` の出所（`0x57709f` の `[esi+0x18]`）が ALIGN か 35 かは未決のまま。land は止めない。

### 検体（6 冊）

```text
0x00022DB0  512x1024  IMG at 35   白紙ページ
0x00094085  512x1024  IMG at 33   白紙ページ
0x000CD31E  512x1024  IMG at 35   白紙ページ
0x000982EF  512x690   IMG at 33   白紙ページ（幅も 510 超）
0x000228F1  490x650   IMG at 0    650 >= 646 → 白紙ページ
0x00003AA3  490x650   IMG at 0    650 >= 646 → 白紙ページ
```

- 0x3AA3 は strict 側の「無地 1 行」検体でもあるため、**strict 24 冊（0x3AA3 を除く）**で
  「IMG 分岐が漏れていない」を監視する。provisional は 11 冊。
- IMG land 後の期待: 0x3AA3 は「1 行 + 650 画像」で 2 ページ + 白紙ページ。

---

## 追記5（式の最終裁定: `acc + 0`）— 追記4の `acc + 35 + H` を撤回

- `+0x20 = arg3 = [edi+0x20] × (arg−1)` は **AO で確定した「n−1 本の残り改行」**。
  `[edi+0x20]` の既定 35、`arg` は連続改行数。画像 line は n=1 なので +0x20 = 0。
  `<BR><P><DIV>` が先行する 4 冊は n=4 で +0x20 = 105（画像は上端から 105 下）。
- `+0x18` は画像経路で書かれない（0x577373 は 0x5772a0 内のみ）。画像 line は 0。
- したがって **680 の和に画像は寄与しない**: `acc + 0 + 0 = acc`。680 判定は構造上発火しない。

```text
式:      acc は画像で進まない。画像は常に現在ページに置かれ、必要なら画面外へはみ出す（no-clip）。
IMG_TALL: H >= 646 の件数のみ。白紙ページは 0 件が期待値（1024 の 4 冊も 1 ページ）。
帰結:    4 冊の 1024 は上端 105 下（n=4 の冊）から 1280 device 続き、画面下端で切れる。
判別:    画像の後に本文がある本で「重なる（acc+0）」か「押し出される（H が進む）」か。
         しきい値不要。0x3AA3 は画像 1 枚 + 1 行でも同じ判定。
```

- オラクルは高さを持たない（幅・行頭折り・直後終端・数字列パースのみ）ので、この式と整合する。
- 画像の後に本文がある本の重なり/押し出しの画素は、**port が画像を描かない限り出ない**。
  予測の固定はコード上の帰結（画像 line の次は y+35）で行い、画素判定は原作 PC か画像描画の移植後。

---

## 追記6（Lane 1: 折る側の空行ガードは「有り（実質）」）

```text
0x5772d7 cmp eax,[esi+0x28]   ; lineW + wordW
0x5772da jle 0x577556         ; 収まる → 通常
（折る経路）
0x577301..0x57732d  新しい line を 0x577710 で作る
0x577373            [new+0x18] = font 行高
0x57737b cmp [esi+0xc],0 / je 0x5773c4
                    ; 旧 line にランが無ければ、新しい line へ再帰しない
0x5773c4..0x5773e5  ランを置けない場合の後始末（0x401f20 で解放）→ 新 line を返す
```

- **ガード有り（実質）**: 折った後の再帰は「旧 line にランがある」ときだけ。空の新 line では
  再判定に入らず、超過語・超過画像はそのまま置かれる。`i > start` と同じ意味。
- したがって app/oracle の `i > start` は原作どおり。**修正不要**。
- 陰性対照: ガードが無ければ、幅 > limit の語を空行に置くと 0x5772d7 が再成立し続ける
  （0x57737b のラン数条件がその停止点）。実命令で停止点があることを確認した。

## 追記7（provisional 10 冊のマーカー期待値・ESM 属性から）

```text
formID       imgs overwidth tall
0x0008DCCB     1      0      0
0x000CD31E     1      1      1
0x00094085     1      1      1
0x0006BD47     4      1      0
0x00066D69     1      1      0
0x000982EF     1      1      1
0x000228F1     2      0      2
0x00022DB0     1      1      1
0x00022B05     8      0      0
0x00003AA3     2      0      2
TOTAL          19     6      8
```

- tall は冊ではなく**画像単位**で 8（650 の 2 冊が各 2 枚）。冊数で数えると 6 になるので注意。
- overwidth は 6（512 幅の 6 枚。0x6BD47 は 4 枚中 1 枚、0x66D69 は 1 枚）。
- Lane 2（DDS 実寸との照合）は Steam の `Oblivion - Textures*.bsa` から抽出して行う（未実施）。
  ESM 属性と DDS が食い違えば、この 6/8 が変わる。
