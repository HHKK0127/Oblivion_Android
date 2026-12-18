id: v891
title: v870 AF — port の book reader タグ処理 全数調査（read-only）
claim: find('>') は引用符を考慮しない。属性値に > を含むタグ（例 <IMG SRC="a>b">）ではタグが途中で切れ、残り（b">）が本文に混入する（読解。未実行。[未確定]）。
status: confirmed
kind: 確定
targets: 0xa68aa0, 0x577c10, 0x577f25, 0x5787eb, 0xa61eb4, 0xa68a94, 0xa68a9c, 0xa68aa4, 0xa68ad4, 0xa68adc, 0xa68ae0, 0xa68ae8
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-12
split: none
claims:
  - {target: 0x577120, status: hypothesis, text: "36:         // The default path does accumulate the byte (0x577120 stores it at"}
  - {target: 0x577b40, status: hypothesis, text: "37:         // run+4 and 0x577b40 appends the run), but the advance is 0: the glyph"}
  - {target: 0x0A, status: hypothesis, text: "38:         // record for 0x0A/0x0D has +0x24 == 0, which takes the zero branch at"}
  - {target: 0x57715c, status: hypothesis, text: "39:         // 0x57715c..0x577170. Nothing in the book text band compares 0x0A/0x0D,"}
  - {target: 0x577c10, status: hypothesis, text: "59:         // 0x577c10 compares tag names with strcmp: \"BR\" (+1), \"P\" (+2),"}
  - {target: 0x5787f5, status: hypothesis, text: "77:             // 0x5787f5: the book page has a finite wrap width (book_menu.xml"}
  - {target: 0x577c10, status: hypothesis, text: "### F5 原作 0x577c10 側の実測（照合用）"}
  - {target: 0x578138, status: hypothesis, text: "`0x578138`〜`0x57884d` の分岐に現れる**名前リテラルは 16 個だけ**（dump の行番号は `grep -n \"push *0xa6\"` の実出力）。"}
  - {target: 0x578144, status: refuted, text: "546603    0x578144   0xa68af4    \"IMG\"     タグ名。0x57815a で画像フラグ [esp+0x13]=1"}
  - {target: 0x57816b, status: hypothesis, text: "546613    0x57816b   0xa68af0    \"SRC\"     IMG の属性。値は 0x578181 でパスへ複写"}
  - {target: 0x57834b, status: hypothesis, text: "546758    0x57834b   0xa68ae8    \"WIDTH\"   IMG の属性。\"%i\" (0xa300d4) で数値化"}
  - {target: 0x57837c, status: hypothesis, text: "546772    0x57837c   0xa68ae0    \"HEIGHT\"  IMG の属性。同上"}
  - {target: 0x578408, status: hypothesis, text: "546809    0x578408   0xa68adc    \"DIV\"     タグ名。0x57841e で break 数 +1"}
  - {target: 0x57842b, status: hypothesis, text: "546818    0x57842b   0xa68ad4    \"ALIGN\"   DIV の属性"}
  - {target: 0x57844d, status: hypothesis, text: "546827    0x57844d   0xa68acc    \"LEFT\"    ALIGN の値。[esp+0xd4]=1"}
  - {target: 0x57846f, status: hypothesis, text: "546836    0x57846f   0xa68ac4    \"CENTER\"  ALIGN の値。[esp+0xd4]=2"}
  - {target: 0x578491, status: hypothesis, text: "546845    0x578491   0xa68abc    \"RIGHT\"   ALIGN の値。[esp+0xd4]=4"}
  - {target: 0x5784b7, status: hypothesis, text: "546854    0x5784b7   0xa68ab4    \"FONT\"    タグ名"}
  - {target: 0x5784d5, status: hypothesis, text: "546862    0x5784d5   0xa68aac    \"FACE\"    FONT の属性。0x5784e7 から face 表を走査"}
  - {target: 0x578548, status: hypothesis, text: "546897    0x578548   0xa68aa4    \"COLOR\"   FONT の属性。値長 6 を要求（0x578582 cmp eax,0x6）"}
  - {target: 0x5787bd, status: hypothesis, text: "547085    0x5787bd   0xa68aa0    \"BR\"      タグ名。0x5787cf で break 数 +1"}
  - {target: 0x5787d9, status: hypothesis, text: "547093    0x5787d9   0xa61eb4    \"P\"       タグ名。0x5787eb で break 数 +2"}
  - {target: 0x5787f5, status: hypothesis, text: "547101    0x5787f5   0xa68a9c    \"HR\"      タグ名。0x578807 で分岐（下記）"}
  - {target: 0x57882b, status: hypothesis, text: "547115    0x57882b   0xa68a94    \"/FONT\"   閉じタグ。0x578848 で 0x577690 を呼ぶ（状態復元）"}
  - {target: 0x18, status: hypothesis, text: "- break 数（`[esp+0x18]`）への加算は dump 内で **4 箇所だけ**: `0x57841e`(+1, DIV) / `0x5787cf`(+1, BR) / `0x5787eb`(+2, P) / `0x578813`(+2, HR)。"}
  - {target: 0x578807, status: hypothesis, text: "- HR の分岐: `0x578807` で `[ebp+0xc]+0x20 == 0x7fffffff` なら +2、そうでなければ `[esp+0x34]=1`（port コメントでは罫線フラグ。描画側は未確認）＋ break 数 0。"}
  - {target: 0x577f25, status: hypothesis, text: "- break 数は文字を積むときに消費され、`0x577f25` で 0 に戻る（= 保留中の改行は次の可視文字で初めて確定する）。"}
  - {target: 0x5787eb, status: hypothesis, text: "- **改行 2 本**（`'\\n'` を 2 回 push）[確定(命令)]（`:73-75`）。原作の P は break 数 +2 [確定(アドレス)]（dump 547099 `0x5787eb`）で、本数は一致する。"}
  - {target: 0x34, status: hypothesis, text: "- 原作も break 数を 0 にし、別フラグ `[esp+0x34]` を立てる [確定(アドレス)]（dump 547107-547114）。このフラグが罫線であることは port の `:78-80` コメント由来で、描画側は追っていない [部分確定]。**罫線を描く処理は port に無い**。"}
  - {target: 0x577c10, status: hypothesis, text: "#  項目            原作 (0x577c10)                         port の現状                     状態"}
  - {target: 0x577690, status: hypothesis, text: "6 /FONT の復元    0x577690 で font 状態を戻す              除去のみ                       欠け（2 を実装するまで実害なし）"}
  - {target: 0x577f25, status: hypothesis, text: "10 末尾の保留改行  可視文字を積むまで保留（0x577f25 で 0）   即時に '\\n' を積む              差分（末尾 <p> 等で空行が残りうる）"}
  - {target: 0x577f25, status: hypothesis, text: "- #10: 原作は break 数を保留し、可視文字を積む `0x577f25` で 0 に戻す [確定(アドレス)]。port は `out` に即時 push するので、本文末尾の `<p>` は `\"\\n\\n\"` として残る。`wrapText` は末尾 1 個の `'\\n'` は空行にしないが（`:153-192` の読解）、2 個以上は空行 1 本になる [部分確定]（未実行）。"}
  - {target: 0xa68aa0, status: hypothesis, text: "$ grep -nE \"push +0xa68aa0\" /mnt/d/re/objdump_text.txt"}
  - {target: 0xa68aa0, status: hypothesis, text: "547085:  5787bd: 68 a0 8a a6 00        push   0xa68aa0        <-- \"BR\""}
  - {target: 0x667ca0, status: hypothesis, text: "（文字列本体: exe file offset 0x667ca0 = \"/FONT\" 表の 3 番目、bytes 42 52 00 = \"BR\\0\"）"}
  - {target: 0x667c94, status: hypothesis, text: "d.find(b'/FONT\\0')-> [0x667c94]  (1 件)"}
  - {target: 0x80578, status: hypothesis, text: "d.find(b'/P\\0')   -> 9 件だが全て命令即値/.data の表（例 0x80578 = コード内の call 即値、"}
  - {target: 0x70beb1, status: hypothesis, text: "0x70beb1 = .data の表）。\"/P\" という文字列定数は無い"}
  - {target: 0xa68a94, status: hypothesis, text: "$ grep -nE \"push +(0xa68a94|0xa68a9c|0xa68aa0|0xa68aa4|0xa68aac|0xa68ab4|0xa68abc|0xa68ac4|0xa68acc|0xa68ad4|0xa68adc|0xa68ae0|0xa68ae8|0xa68af0|0xa68af4|0xa61eb4)\" /mnt/d/re/objdump_text.txt"}
  - {target: 0x400C00, status: hypothesis, text: "[5] LE 絶対バイト検索（struct.pack('<I', va)、.text は file = VA-0x400C00、.rdata は file = VA-0x400E00）"}
  - {target: 0xa68a94, status: hypothesis, text: "0xa68a94  /FONT    1         0x177c2c -> 0x57882c"}
  - {target: 0xa68a9c, status: hypothesis, text: "0xa68a9c  HR       1         0x177bf6 -> 0x5787f6"}
  - {target: 0xa68aa0, status: hypothesis, text: "0xa68aa0  BR       1         0x177bbe -> 0x5787be"}
  - {target: 0xa61eb4, status: hypothesis, text: "0xa61eb4  P        2         0x177bda -> 0x5787da / 0x5f2d7f -> 0x9f397f（別関数。用途未確認）"}
  - {target: 0xa68adc, status: hypothesis, text: "0xa68adc  DIV      1         0x177809 -> 0x578409"}
  - {target: 0xa68af0, status: hypothesis, text: "0xa68af0  SRC      1         0x17756c -> 0x57816c"}
  - {target: 0xa68af4, status: hypothesis, text: "0xa68af4  IMG      1         0x177545 -> 0x578145"}
  - {target: 0xa68ad4, status: hypothesis, text: "0xa68ad4  ALIGN    1         0x17782c -> 0x57842c"}
  - {target: 0xa68aa4, status: hypothesis, text: "0xa68aa4  COLOR    1         0x177949 -> 0x578549"}
  - {target: 0xa68ae0, status: hypothesis, text: "0xa68ae0  HEIGHT   1         0x17777d -> 0x57837d"}
  - {target: 0xa68ae8, status: hypothesis, text: "0xa68ae8  WIDTH    1         0x17774c -> 0x57834c"}
  - {target: 0x5784, status: hypothesis, text: "（LEFT/CENTER/RIGHT/FONT/FACE も各 1 件が 0x5784xx に存在。LEFT/RIGHT は別用途で +4 件ずつ）"}
  - {target: 0x67ee16, status: hypothesis, text: "- 検査器の限界も確認: `TABLE` (file offset 0x67ee16) と `BODY` (0x69699c) は exe 内に文字列として存在するが、0x578138〜0x57884d の push 一覧に現れない。したがって「push 一覧に無い＝分岐に無い」は成立し、文字列がどこかにあるだけでは緑にならない。"}
  - {target: 0x412fa0, status: hypothesis, text: "- `<BR/>` 形式の自己閉じタグが実在するか（port は \"br/\" で不一致、原作も \"BR\" としか比較しないため、両者とも改行しないと推定。原作側の前段パーサ 0x412fa0 が末尾 '/' を落とすかは未確認）。"}
  - {target: 0x578160, status: hypothesis, text: "- 原作の画像配置（0x578160 のフラグ → 0x5783b1 の flush の先）と罫線描画の実体。今回はフラグを立てる箇所までしか見ていない。"}
値表: claims.tsv#45737-45792, targets.tsv

# v870 AF — port の book reader タグ処理 全数調査（read-only）

```text
対象(port) : app/src/main/cpp/ui/ui_book_reader.cpp  md5 fc43330f9e9017994033647432ed6330  453 行  git 未変更
             app/src/main/cpp/ui/ui_book_reader.h    md5 2e2480a4666aeb2ed2947ab135197ea5
対象(原作) : /home/hirokikogarumai/zword/samples/Oblivion.exe  md5 cdd2f0c5eff198d4f26b7b5b54ce4930
dump       : /mnt/d/re/objdump_text.txt  md5 e32d8669108dab85c334ce1a8d6f9f7c（再生成せず）
作業日     : 2026-12-12
```

読み込みは `read` で 1-453 行を全読。以下の行番号はその時点の内容。親の要約は使っていない。

---

## 事実

### F1 入口 — 前処理は無い（stripMarkup が唯一の処理）

- `app/src/main/cpp/ui/ui_book_reader.cpp:243`: `paginate(stripMarkup(body));`
- `app/src/main/cpp/engine/renderer.cpp:4749`: `const std::string body = bookReader->getBookDescription(bookFormID);`
- `app/src/main/cpp/game/book_reader.cpp:85-95`: `getBookDescription` は `localizationManager->getBookText(bookFormID, book->description)` か `book->description` を返すだけ。置換・除去・タグ処理は無い。
- `grep -rn "stripMarkup" app/src` の一致は 3 行のみ（定義 `:31`、コメント `:122`、呼び出し `:243`）。book 本文のマークアップを扱う別実装は存在しない。
- `stripMarkup` の出力は `paginate` → `wrapText` に渡り、`renderBody`（`:372-388`）が `std::getline` で 1 行ずつ描く。

### F2 走査方法（調査項目 1）

```text
ui_book_reader.cpp:47   if (in[i] != '<') {                 <-- '<' は 1 バイト比較（状態機械なし）
ui_book_reader.cpp:52   const size_t close = in.find('>', i);  <-- 対応する '>' は最初の 1 個
ui_book_reader.cpp:62-66 size_t nameEnd = i + 1; while (nameEnd < close && !std::isspace(...)) ++nameEnd;
ui_book_reader.cpp:67-69 std::string name = in.substr(i + 1, nameEnd - i - 1); を tolower
ui_book_reader.cpp:71-84 if (name == "br" || name == "div") / "p" / "hr"
ui_book_reader.cpp:86   i = close + 1;                      <-- 未知タグはタグごと読み飛ばす（素通ししない）
```

- 名前は `<` の直後から「最初の空白 or `>`」まで。属性は名前に入らない。
- 未知タグは本文から**除去**される（`out` に何も積まずに `i = close + 1`）。属性値（`src=...` など）はタグ内なので本文へ漏れない。
- `find('>')` は引用符を考慮しない。属性値に `>` を含むタグ（例 `<IMG SRC="a>b">`）ではタグが途中で切れ、残り（`b">`）が本文に混入する（読解。未実行。[未確定]）。
- `>` が無い `<` は 53-57 行で「残りを verbatim で append」して終了。`<BR`（閉じなし）は本文にそのまま出る。

### F3 タグ別の実値（調査項目 2-5）

```text
タグ/入力            port の出力                                  根拠
-------------------  --------------------------------------------  -------------------------------
<br>                 '\n' 1 個（改行 1 本）                        :71-72
<div>                '\n' 1 個（<br> と同じ枝）                    :71-72（br と div は同一枝）
<p>                  '\n' 2 個（改行 2 本）                        :73-75（push_back 2 回）
<hr>                 出力 0。既に積んだ末尾 '\n' を全部 pop       :76-84（81-83 の while）
<img ...>            出力 0（タグ全体を除去）。src 文字列は漏れない  :71/73/76 のどれにも一致せず :86
<img src="a>b">      タグが '>' で早期終端し b"> が本文に混入（未実行）  :52 の find('>') が引用符非対応
<br/>                name が "br/" になり不一致 → 改行なしで除去      :62-66（'/' は空白でも '>' でもない）
<br />               name が "br"（空白で切れる）→ '\n' 1 個         :62-66 + :71
</p>                 name が "/p" → 不一致 → 除去のみ、改行なし     :67-69 + :73
</div>               name が "/div" → 不一致 → 除去のみ、改行なし   :67-69 + :71
</font>              name が "/font" → 不一致 → 除去のみ            :67-69
生 LF / CR            1 バイトずつ捨てる（改行にしない）             :43-46
```

- 項目 2 の答え: `<p>` は **改行 1 本ではなく 2 本**（`out.push_back('\n')` を 2 回、`:74-75`）。
- 項目 3 の答え: `<hr>` は**行を出さない**。保留改行（`out` 末尾の `'\n'`）を**触る**（全部 pop、`:81-83`）。罫線は描かない。
- 項目 4 の答え: `<img>` は**無視**（除去）。`src` 文字列は本文に漏れない（引用符内 `>` の例外を除く）。
- 項目 5 の答え: `</p>` `</div>` `</font>` は**どれも不一致で除去のみ**。改行も状態復元もしない。

### F4 `stripMarkup` の現在の実装（verbatim、行番号付き）

```cpp
31: std::string stripMarkup(const std::string& in) {
32:     std::string out;
33:     out.reserve(in.size());
34:
35:     for (size_t i = 0; i < in.size(); ) {
36:         // The default path does accumulate the byte (0x577120 stores it at
37:         // run+4 and 0x577b40 appends the run), but the advance is 0: the glyph
38:         // record for 0x0A/0x0D has +0x24 == 0, which takes the zero branch at
39:         // 0x57715c..0x577170. Nothing in the book text band compares 0x0A/0x0D,
40:         // so raw CR/LF are invisible, not breaks. Drop them: keeping them would
41:         // let the port's CJK fallback supply a 21.51px advance that the original
42:         // never has.
43:         if (in[i] == '\r' || in[i] == '\n') {
44:             ++i;
45:             continue;
46:         }
47:         if (in[i] != '<') {
48:             out.push_back(in[i++]);
49:             continue;
50:         }
51:
52:         const size_t close = in.find('>', i);
53:         if (close == std::string::npos) {
54:             // Unterminated tag: keep the remainder verbatim.
55:             out.append(in, i, std::string::npos);
56:             break;
57:         }
58:
59:         // 0x577c10 compares tag names with strcmp: "BR" (+1), "P" (+2),
60:         // "HR", "DIV" (+1) and "/FONT". A leading '/' is preserved, so closing
61:         // tags ("/P", "/DIV") never match those names and add no break.
62:         size_t nameEnd = i + 1;
63:         while (nameEnd < close &&
64:                !std::isspace(static_cast<unsigned char>(in[nameEnd]))) {
65:             ++nameEnd;
66:         }
67:         std::string name = in.substr(i + 1, nameEnd - i - 1);
68:         std::transform(name.begin(), name.end(), name.begin(),
69:                        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
70:
71:         if (name == "br" || name == "div") {
72:             out.push_back('\n');
73:         } else if (name == "p") {
74:             out.push_back('\n');
75:             out.push_back('\n');
76:         } else if (name == "hr") {
77:             // 0x5787f5: the book page has a finite wrap width (book_menu.xml
78:             // wrapwidth = user4 = 510, wraplimit = 680), so HR clears the pending
79:             // break count and raises the rule flag instead of adding two lines.
80:             // The port cannot draw the rule; dropping the tag matches the count.
81:             while (!out.empty() && out.back() == '\n') {
82:                 out.pop_back();
83:             }
84:         }
85:
86:         i = close + 1;
87:     }
88:
89:     return out;
90: }
```

### F5 原作 0x577c10 側の実測（照合用）

`0x578138`〜`0x57884d` の分岐に現れる**名前リテラルは 16 個だけ**（dump の行番号は `grep -n "push *0xa6"` の実出力）。

```text
dump 行   VA         即値        文字列    比較先/意味
--------  ----------  ----------  --------  ------------------------------------------
546603    0x578144   0xa68af4    "IMG"     タグ名。0x57815a で画像フラグ [esp+0x13]=1
546613    0x57816b   0xa68af0    "SRC"     IMG の属性。値は 0x578181 でパスへ複写
546758    0x57834b   0xa68ae8    "WIDTH"   IMG の属性。"%i" (0xa300d4) で数値化
546772    0x57837c   0xa68ae0    "HEIGHT"  IMG の属性。同上
546809    0x578408   0xa68adc    "DIV"     タグ名。0x57841e で break 数 +1
546818    0x57842b   0xa68ad4    "ALIGN"   DIV の属性
546827    0x57844d   0xa68acc    "LEFT"    ALIGN の値。[esp+0xd4]=1
546836    0x57846f   0xa68ac4    "CENTER"  ALIGN の値。[esp+0xd4]=2
546845    0x578491   0xa68abc    "RIGHT"   ALIGN の値。[esp+0xd4]=4
546854    0x5784b7   0xa68ab4    "FONT"    タグ名
546862    0x5784d5   0xa68aac    "FACE"    FONT の属性。0x5784e7 から face 表を走査
546897    0x578548   0xa68aa4    "COLOR"   FONT の属性。値長 6 を要求（0x578582 cmp eax,0x6）
547085    0x5787bd   0xa68aa0    "BR"      タグ名。0x5787cf で break 数 +1
547093    0x5787d9   0xa61eb4    "P"       タグ名。0x5787eb で break 数 +2
547101    0x5787f5   0xa68a9c    "HR"      タグ名。0x578807 で分岐（下記）
547115    0x57882b   0xa68a94    "/FONT"   閉じタグ。0x578848 で 0x577690 を呼ぶ（状態復元）
```

- break 数（`[esp+0x18]`）への加算は dump 内で **4 箇所だけ**: `0x57841e`(+1, DIV) / `0x5787cf`(+1, BR) / `0x5787eb`(+2, P) / `0x578813`(+2, HR)。
- HR の分岐: `0x578807` で `[ebp+0xc]+0x20 == 0x7fffffff` なら +2、そうでなければ `[esp+0x34]=1`（port コメントでは罫線フラグ。描画側は未確認）＋ break 数 0。
- break 数は文字を積むときに消費され、`0x577f25` で 0 に戻る（= 保留中の改行は次の可視文字で初めて確定する）。
- 名前抽出は '/' を保存する（"FONT" と "/FONT" が別 target として両方存在する）。よって `</P>` `</DIV>` は break を追加しない。
- 閉じタグの**文字列定数**は `/FONT` の 1 個だけ。`/BR` `/DIV` `/HR` `/IMG` は byte 検索で 0 件、`/P` も文字列定数としては存在しない（byte 検索の 9 件はすべて命令即値か .data の表。陰性対照 [4]）。

---

## 判定

### 項目 1（タグ処理の全数）
- 認識するタグ名は **`br` / `div` / `p` / `hr` の 4 個だけ** [確定(命令)]（`:71`,`:73`,`:76`）。
- 未知タグは**除去**（素通ししない）。属性値も本文へ出ない [確定(命令)]（`:86`）。
- `<` の検出は 1 バイト比較、`>` は `find` の最初の 1 個。引用符・入れ子の考慮は無い [確定(命令)]（`:47`,`:52`）。

### 項目 2（`<p>`）
- **改行 2 本**（`'\n'` を 2 回 push）[確定(命令)]（`:73-75`）。原作の P は break 数 +2 [確定(アドレス)]（dump 547099 `0x5787eb`）で、本数は一致する。

### 項目 3（`<hr>`）
- **行を出さない。保留改行を触る**（`out` の末尾 `'\n'` を全部 pop）[確定(命令)]（`:76-84`、pop は `:81-83`）。
- 原作も break 数を 0 にし、別フラグ `[esp+0x34]` を立てる [確定(アドレス)]（dump 547107-547114）。このフラグが罫線であることは port の `:78-80` コメント由来で、描画側は追っていない [部分確定]。**罫線を描く処理は port に無い**。

### 項目 4（`<img>` / `src`）
- **無視＝タグごと除去**。`src` 文字列は本文に漏れない [確定(命令)]（`:71/73/76` のどれにも一致せず `:86` で読み飛ばし）。
- 原作は IMG をタグとして扱い SRC/WIDTH/HEIGHT を解釈する [確定(アドレス)]（dump 546603/546613/546758/546772）。**port に画像配置は無い**。
- 例外: 属性値内の `>` で早期終端し残余が本文に混入しうる [未確定]（未実行、`:52` の読解）。

### 項目 5（閉じタグ）
- `</p>` `</div>` `</font>` は**すべて不一致で除去のみ**、改行も状態復元もしない [確定(命令)]（`:67-69` が '/' を含んだまま比較）。
- 原作も `/FONT` 以外の閉じタグを持たないため、`</P>` `</DIV>` で改行が出ない点は**一致** [確定(アドレス)(negative)]（下の陰性対照）。`</font>` の状態復元だけが port に無い。

### 項目 6（欠けの一覧）

```text
#  項目            原作 (0x577c10)                         port の現状                     状態
--  --------------  --------------------------------------  ------------------------------  --------------------------
 1 IMG 画像        IMG タグ + SRC/WIDTH/HEIGHT を解釈      タグごと除去。画像なし          欠け（visual）
 2 FONT/FACE       FACE で face 切替（face 表走査）         除去。face 切替なし             欠け（visual）
 3 COLOR           FONT の COLOR（6 桁値）を適用           除去。色なし                    欠け（visual）
 4 ALIGN/LEFT等    DIV の ALIGN を 1/2/4 で保持            除去。揃えなし                  欠け（visual）
 5 HR の罫線       break=0 + 罫線フラグ                     末尾 '\n' を pop のみ           欠け（visual。改行数は一致）
 6 /FONT の復元    0x577690 で font 状態を戻す              除去のみ                       欠け（2 を実装するまで実害なし）
 7 BR/P/DIV 改行   +1 / +2 / +1                              '\n' / "\n\n" / '\n'            一致
 8 閉じタグ        /P /DIV は不一致（/FONT のみ）            "/p" "/div" 不一致              一致
 9 大文字小文字    strcmp（大小区別。データは "BR" 等）      tolower して比較                差分（port は小文字タグも拾う）
10 末尾の保留改行  可視文字を積むまで保留（0x577f25 で 0）   即時に '\n' を積む              差分（末尾 <p> 等で空行が残りうる）
11 引用符内 '>'    —（未確認）                               find('>') で早期終端            未確定
```

- #9: 原作は `strcmp`（大小区別）で比較するので `<br>` は一致しない [確定(アドレス)]。port は `tolower` するので `<br>` でも改行する [確定(命令)]（`:68-69`）。ESM の実データが大文字のみかは未確認。
- #10: 原作は break 数を保留し、可視文字を積む `0x577f25` で 0 に戻す [確定(アドレス)]。port は `out` に即時 push するので、本文末尾の `<p>` は `"\n\n"` として残る。`wrapText` は末尾 1 個の `'\n'` は空行にしないが（`:153-192` の読解）、2 個以上は空行 1 本になる [部分確定]（未実行）。

---

## 陰性対照

既知で存在するタグ名 `br` がコードに認識されることを、両方向で示す。

```text
[1] port 側（認識する証拠）
$ grep -nE 'name ==' app/src/main/cpp/ui/ui_book_reader.cpp
71:        if (name == "br" || name == "div") {
73:        } else if (name == "p") {
76:        } else if (name == "hr") {

[2] 原作側（同じ名前を参照している証拠）
$ grep -nE "push +0xa68aa0" /mnt/d/re/objdump_text.txt
547085:  5787bd:	68 a0 8a a6 00       	push   0xa68aa0        <-- "BR"
（文字列本体: exe file offset 0x667ca0 = "/FONT" 表の 3 番目、bytes 42 52 00 = "BR\0"）
```

同じ検査で「存在しない名前」が 0 件になること（検査器が常に緑にならないこと）も確認した。

```text
[3] port に img 比較は 0 件
$ grep -c 'name == "img"' app/src/main/cpp/ui/ui_book_reader.cpp
0
（ui_book_reader.cpp 内の "img" は 28 行のコメント "<IMG>" のみ）

[4] 閉じタグ: /FONT 以外は 0 件（0 件主張の二重裏取り）
python3: d.find(b'/BR\0')  -> []  (0 件)
         d.find(b'/DIV\0') -> []  (0 件)
         d.find(b'/HR\0')  -> []  (0 件)
         d.find(b'/IMG\0') -> []  (0 件)
         d.find(b'/FONT\0')-> [0x667c94]  (1 件)
         d.find(b'/P\0')   -> 9 件だが全て命令即値/.data の表（例 0x80578 = コード内の call 即値、
                              0x70beb1 = .data の表）。"/P" という文字列定数は無い
$ grep -nE "push +(0xa68a94|0xa68a9c|0xa68aa0|0xa68aa4|0xa68aac|0xa68ab4|0xa68abc|0xa68ac4|0xa68acc|0xa68ad4|0xa68adc|0xa68ae0|0xa68ae8|0xa68af0|0xa68af4|0xa61eb4)" /mnt/d/re/objdump_text.txt
-> 16 行（/FONT, P, HR, BR, COLOR, FACE, FONT, RIGHT, CENTER, LEFT, ALIGN, DIV,
          HEIGHT, WIDTH, SRC, IMG）。閉じタグは /FONT の 1 個だけ。

[5] LE 絶対バイト検索（struct.pack('<I', va)、.text は file = VA-0x400C00、.rdata は file = VA-0x400E00）
va        名前     LE4 件数  参照位置(.text file offset -> VA)
0xa68a94  /FONT    1         0x177c2c -> 0x57882c
0xa68a9c  HR       1         0x177bf6 -> 0x5787f6
0xa68aa0  BR       1         0x177bbe -> 0x5787be
0xa61eb4  P        2         0x177bda -> 0x5787da / 0x5f2d7f -> 0x9f397f（別関数。用途未確認）
0xa68adc  DIV      1         0x177809 -> 0x578409
0xa68af0  SRC      1         0x17756c -> 0x57816c
0xa68af4  IMG      1         0x177545 -> 0x578145
0xa68ad4  ALIGN    1         0x17782c -> 0x57842c
0xa68aa4  COLOR    1         0x177949 -> 0x578549
0xa68ae0  HEIGHT   1         0x17777d -> 0x57837d
0xa68ae8  WIDTH    1         0x17774c -> 0x57834c
（LEFT/CENTER/RIGHT/FONT/FACE も各 1 件が 0x5784xx に存在。LEFT/RIGHT は別用途で +4 件ずつ）
```

- 検査器の限界も確認: `TABLE` (file offset 0x67ee16) と `BODY` (0x69699c) は exe 内に文字列として存在するが、0x578138〜0x57884d の push 一覧に現れない。したがって「push 一覧に無い＝分岐に無い」は成立し、文字列がどこかにあるだけでは緑にならない。

---

## 未確認

- `<IMG SRC="a>b">` のように属性値へ `>` を含む本文が実在するか（port は前半で切れて残余が本文に混入する。未実行）。
- ESM の book description が小文字タグ（`<br>`）を含むか。#9 の差分が実害になるかは実データ次第。
- `<BR/>` 形式の自己閉じタグが実在するか（port は "br/" で不一致、原作も "BR" としか比較しないため、両者とも改行しないと推定。原作側の前段パーサ 0x412fa0 が末尾 '/' を落とすかは未確認）。
- 原作の画像配置（0x578160 のフラグ → 0x5783b1 の flush の先）と罫線描画の実体。今回はフラグを立てる箇所までしか見ていない。
- 末尾の保留改行（#10）が実際に port で空行として見えるか。`stripMarkup` 単体を実行していない（read-only のため）。
- 小文字化による比較差が、実際の本文で改行本数の差を生む本文があるか。

## 次

- 1b（画像・罫線・揃え）に進む前に、#1〜#5 を「描画が要る欠け」、#6 を「FACE 実装待ち」、#9/#10 を「改行本数の差分候補」として分けて起票する。
- `stripMarkup` の期待値表（入力 → 出力バイト列）を 11 ケースで固定し、1a-2 の oracle 比較前に port 単体で回せるようにする（今回の F3 の表がそのままケース表になる）。
- #9/#10 は本文の実データ（ESM の description）を 1 冊サンプルして、末尾タグと小文字タグの有無を確認してから裁定する。
