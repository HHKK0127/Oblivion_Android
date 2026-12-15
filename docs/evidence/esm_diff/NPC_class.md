# NPC_ class フィールド確認（#016 段 2・段 3 の前提、2026-12-15）

目的: `#016` の class formID 経路と噛み合うため、`NPC_` の class フィールド (`CNAM`) が
実 ESM で正しく読めることを先に確認する。

## 実測（read-only Python probe、Oblivion.esm）

```text
NPC_ count 2482, compressed (flag 0x40000) 2482 (全件圧縮)
CNAM: 全 2482 件がサイズ 4（4 バイト CLAS FormID）
CNAM が指す CLAS FormID: unique 106、CLAS 111 件中に無い参照 0 件
default class 0x000230E6 の使用: 6 件
sample: NPC_ 0x00096765 SEKnightOfOrderPatrol1 FULL="Knight of Order"
        CNAM=0b1e0800 → 0x00081E0B = CLAS SEKnightOrder FULL="Knight of Order"
```

## 現行デコードの確認

- `decodeNPC` (`esm_reader.cpp:578-583`): `CNAM` が size==4 のとき `readU32` で
  `NPCData::classFormID` に読む（それ以外は文字列 fallback）。
- `ESMFile::parseFromMemory` は `resolveClassReferences()` を呼び、
  CLAS の fullName/editorID から `NPCData::className` を解決する。
- 実行ログ: `Class references resolved for Oblivion.esm: 2482 links (0 unresolved),
  111 classes available`。
- 実 ESM 条件付きテスト（`EsmLayoutTests`）で pin:
  - NPC_ 2482 件、全件 `classFormID != 0`、全件 `className` 非空。
  - 0x00096765: `classFormID == 0x00081E0B` かつ `className == "Knight of Order"`。

## 判定

- NPC_ の class フィールド（CNAM → CLAS formID → className）は実 ESM で正しく読めている。
- `#016` 段 2・段 3 に戻る前提は満たす。
