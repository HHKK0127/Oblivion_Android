# #271: book 本文の `<IMG>` を幅予約する（2026-12-13）

## 前提（canon は未確定）

原作の `<IMG>` の扱い（行内か、行送りか、拡大率）はまだ裁定していない（`#261.002`）。
この増分は **幅の予約だけ** を行い、画像の描画はしない。決め打ちは `[推測]` と明記し、
canon が判明したらトークン幅の計算だけ差し替える。

現状の問題: `stripMarkup()` は `<br>` `<div>` `<p>` `<hr>` 以外のタグを捨てるため、
`<IMG>` はタグごと消え、幅も確保されない。

## 実装

```text
ui/book_image_token.h   \x02 + 4hex(幅design px) + \x03 の 6 バイト不可分トークン
                        makeImageToken / readImageTokenAt / stripImageTokens
assets/dds_header.h     DDS ヘッダのみで width/height（magic + dwSize + offset 12/16）
ui_book_reader.h/.cpp   stripMarkup(body, resolver, stats) が <IMG src> をトークン化。
                        src の属性は簡易パーサ（引用符付き/裸）。画像ごとの解決結果を
                        stats（images/resolved/fallback）に数え、openBook で 1 冊 1 行
                        `IMG: book=... images=N resolved=M fallback=K pages=P`、
                        失敗があれば `IMG_UNRESOLVED: ...` を LOGW。
                        wrapText(..., imageScale, ...) はトークンを 1 ランとして
                        「幅 × canvasScale」で測り、途中で分割しない。
                        line.width もトークン込みで計算。
                        renderBody は描画時にトークンを除去（制御文字を字形に流さない）。
renderer.cpp            bookReaderUI に DDS ヘッダ解決の lambda を渡す。
```

- `[推測]` 幅は「DDS px = design px」として `canvasScale`（XML 座標系）で画面 px に変換する。
- `[推測]` 高さは現状使わない（行の高さは従来の行送り）。canon 判明時に使う。
- トークンは `\x02` 始まり 6 バイト固定。壊れたトークンは普通の文字として扱う。

## テスト（`BookImageTokenTests`、18 ケース）

```text
トークン : 6 バイト、幅の往復、hex 表記、0 幅、FFFF クランプ
不正形   : end 欠け / 非 hex / 短い / start 違い は拒否
除去     : 複数トークンを含む文字列から token だけ消え、文字は残る
DDS      : width×height、非 DDS マジック、dwSize 違い、短バッファ、0 幅は拒否
fallback : 200 px は 510 px のページ内
```

## ランディング条件（2026-12-13 追加）

- 887 冊の実測: 181 冊 / 299 枚に IMG（`02_img_census.md`）。35 冊サンプルでは 10 冊 / 20 枚。
- そのため、幅予約はページ数を変え得る。`IMG` / `IMG_UNRESOLVED` の件数を 35 冊のログで
  確認するまで landing しない（フォールバック幅のまま黙って通さない）。

## 未確認

- IMG を含む実データ本での折返し（実機/ホストの実測なし）。
- ページ数・`bodyChars` はトークンの 6 バイトを文字として数えるため、IMG を含む本では
  原作の pagecount と差が出る可能性がある（描画・ページ送りの canon 待ち）。
- 画像の描画（テクスチャ読み込み・レイアウト）は範囲外。

## 追記（2026-12-14）: book レーンが上位互換で landing 済み

- 実装は book レーンの commit `64fe41a2` / `40171811` / `97d45535` / `205d48ae` / `4135c1a9` で
  すでに入っている（このファイルの「実装」節より新しい設計）。
- 相違点:
  - 幅は DDS ヘッダではなく **ESM の `<IMG width= height=>` 属性**（無ければフォールバック）。
  - `IMG_UNRESOLVED` は「DDS 未解決＝描画しない」の意味で、冊別に件数を出す。
  - `IMG_OVERWIDTH` / `IMG_TALL` の 3 マーカー、strict 25 冊の `pages=` 全一致、
    10 冊実機ログ（failures=0）まで証拠が揃っている。
- このファイルの下書き実装は取り込まれていない。`271_wiring_superseded.patch` は
  作業ツリーから消えたとき用の退避で、**現行設計ではない**（再適用しない）。
- close 条件: strict 25 の `pages=` 全一致（mismatched=0）と 10 冊実機ログで満たした。
