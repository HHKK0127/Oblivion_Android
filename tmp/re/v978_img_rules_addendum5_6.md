id: v978
title: 追記5（式の最終裁定: `acc + 0`）— 追記4の `acc + 35 + H` を撤回 / 追記6（Lane 1: 折る側の空行ガードは「有り（実質）」）
claim: 追記5（式の最終裁定: `acc + 0`）— 追記4の `acc + 35 + H` を撤回 / 追記6（Lane 1: 折る側の空行ガードは「有り（実質）」）
status: hypothesis
kind: 裁定
targets: 0x20, 0x18, 0x3AA3, 0x5772d7, 0x5772da, 0x577301, 0x577373, 0x57737b, 0x5773c4
evidence: v954_claim_audit.tsv
parent: v904
split: none
created: 2026-12-18
claims:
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
値表: claims.tsv#50196-50208, targets.tsv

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

