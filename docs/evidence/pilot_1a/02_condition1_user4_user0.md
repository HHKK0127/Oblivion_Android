# 条件 1 — `user4`(ページ幅) と `user0` の供給元（1a の幅 510 の根拠）

日付: 2026-12-11 / 端末 `G0011K0602760BPN` / 対象 exe `Oblivion.exe` 1.2.0.416
（`md5 e32d8669108dab85c334ce1a8d6f9f7c`、VA 表示）。

この項は「なぜ幅が 510 なのか」を XML 実読と exe 実読で固定する。1a の実装はこの
値を `kBookPageWidthXml` として持つ。

## 1. XML 実読 — `tools/BSAFileExtractor/extracted/menus/book_menu.xml`

```
11:<user0> &false; </user0>					<!-- false = scroll, true = book -->
15:<user4>										<!-- page width -->
16:		<copy> 260 </copy>
17:		<onlyifnot src="me()" trait="user0"/>
18:		<add> 510 </add>
19:</user4>
99:<ishtml> &true; </ishtml>
104:<wrapwidth> <copy src="BookMenu" trait="user4"/> </wrapwidth>
105:<wraplimit> 680 </wraplimit>
107:<font> <copy src="BookMenu" trait="user5"/> </font>
```

- `book_page_1_text` の `<wrapwidth>` は `BookMenu.user4` のコピーである（104 行）。
  `<ishtml> true`（99 行）なので、本文は HTML 扱い＝折り返しの対象。
- `<wraplimit> 680` は原作で不活性（`0xFD5` は dead）。**1a では実装しない**。
- 幅の素は 2 項の合成: `<copy>260</copy>`（条件付き）＋ `<add>510</add>`（無条件）。

### `<onlyifnot>` が前の演算子に掛かる根拠

同じ書き方が他のメニューに 2 例あり、どちらも「条件は直前の `<copy>` に掛かり、
その後の `<add>` は無条件」でしか意味が通らない。

```
dialog/enchantment.xml:99-103
<alpha>
  <copy>128</copy>        <onlyif src="me()" trait="user1"/>
  <add>
    <copy>255</copy>      <onlyifnot src="me()" trait="user1"/>
  </add>
</alpha>

container_menu.xml:2276-2279
<copy>32</copy>		<onlyif src="me()" trait="_handonly"/>
<add>
  <copy>25</copy>	<onlyifnot src="me()" trait="_handonly"/>
</add>
```

`alpha` を「128 + 255」と読むと 383 になり alpha として成立しない。「user1 なら 128、
そうでなければ 255」「handonly なら高さ 32、そうでなければ 25」と読むと成立する。
よって `book_menu.xml:16-18` は
`user4 = (user0 が false なら 260) + 510` = **book(user0=true) で 510 / scroll で 770**。

## 2. exe 実読 — `user0` の供給 site は 1 箇所（`0x596020` の関数）

`push 0xfae`（=`user0`）の直後に `SetFloat`（`0x58ceb0`）を置く site は、BOOK を
メニューへ流し込む関数 `0x596020` の 1 箇所のみ。

```
59604d: f6 85 88 00 00 00 01  test BYTE PTR [ebp+0x88],0x1
596054: 8b 4e 04              mov  ecx,DWORD PTR [esi+0x4]
596058: 74 04                 je   0x59605e          ; bit0 clear
59605a: d9 e8                 fld1                    ; bit0 set  -> 1.0
59605e: d9 05 b4 79 a3 00     fld  DWORD PTR ds:0xa379b4   ; -> 0.0
596067: 68 ae 0f 00 00        push 0xfae          ; user0
59606c: e8 3f 6e ff ff        call 0x58ceb0        ; SetFloat(user0)
```

- `0x596020` は同じ関数内で `push 0xfb0` → `0x58ced0`（SetString, DESC を user2 へ）と
  `push 0xfb1`（user3）も書く。BookMenu の `SetBook` 系。
- `[book+0x88] & 1` の同定は既存裁定による:
  `tmp/re/v242_opcode_gt_names11.md:99` — **「[book+0x88]&1 = BOOK DATA flags bit0」**。
- よって **BOOK の DATA 先頭バイト bit0 が立っていれば `user0 = 1.0`（true）**。

## 3. 検体 3 冊の DATA（ESM 実読）

`Oblivion.esm` の BOOK レコードから `DATA` を生読みした値:

| FormID | FULL | DATA(hex) | flags bit0 |
|---|---|---|---|
| `0x0008DC4A` | Crumpled Piece of Paper | `01ff000000000000 0000003f` | 1 |
| `0x0006B5C0` | Letter | `01ff00000000cdcccc3d` | 1 |
| `0x0006B5D3` | Handbill | `01ff00000000cdcccc3d` | 1 |

3 冊とも bit0 = 1 → **`user0 = true`** → `user4 = 510`（`260` は `<onlyifnot>` で落ちる）。

## 4. 幅の換算（`510 * s`）

XML の 510 は 1280x960 のメニュー canvas 上の値。実装は
`min(screenWidth/1280, screenHeight/960)` を掛ける。実測
（`paginate:` ログの `screen=1920x1200 canvasScale=1.2500`）で **s = 1.25**、
描画幅は **637.50 px**。`docs/evidence/pilot_1a/03_1a_wrap.md` を参照。

## 未確定

- この 3 冊は `DATA` flags bit0 が 1 で、UESP 表記の「Scroll」ビットと同名である。
  XML コメント（true = book）と exe（bit0=1 → 1.0）は一致するが、UESP の語義との
  突き合わせは未実施。1a の幅決定には影響しない（book_menu 自身の分岐に従う）。
- `0x596020` を `BookMenu::SetBook` と命名した根拠は、引数 `ebp` が TESObjectBOOK で
  あること（`+0x80` が TESDescription、`+0x88` が DATA flags）と、書き込み先が
  `user0/user2/user3` であること。関数名の一次資料は無い。
