# #271: `IMG_UNRESOLVED` の内訳（2026-12-14）

`57_img_land.md` の「10 冊すべて UNRESOLVED」を、属性と参照先に分けて確認した。
走査は `Oblivion.esm` の BOOK DESC（read-only、`02_img_census.py` と同型）。

## 実数（10 冊プロビジョナル）

```text
画像 19 枚（57_img_land.md の TOTAL）
resolved     0
unresolved  19   ← すべて AssetManager: File not found: Book/*.dds
```

## 内訳

| 分類 | 枚数 | 判定 |
|---|---:|---|
| `width` と `height` の両方あり | 19 / 19 | 属性は欠けていない |
| `src` あり | 19 / 19 | 参照文字列はある |
| ESM に参照先が無い | 0 | テクスチャは ESM に無い（BSA 側） |
| DDS 解決失敗 | 19 / 19 | `Book/` パスが Textures BSA に解決されない（描画経路） |

- つまり **未解決の理由は属性欠落ではなく、`Book/*.dds` の解決経路**。
  行区切りは ESM 属性で決まるため `failures=0` と両立する。
- 全 299 枚（181 冊）でも `width`/`height`/`src` の欠落は **0**。
  バニラでは「属性が無い場合の既定幅」は発火しない。

## 帰結

- 描画経路は既存チケット `#273`（book の `<IMG>` 描画・DDS Book/ パス）で扱う。
- 属性が無い mod 用の既定幅は、バニラで 0 件なので優先度は低い。別チケットにする。
