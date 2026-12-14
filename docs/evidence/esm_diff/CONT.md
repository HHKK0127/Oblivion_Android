# CONT レコード差分

出典: xEdit `wbDefinitionsTES4.pas`（dev-4.1.6、`sources/xedit-tes4-defs-416.md` 保存）と UESP MFF（`sources/uesp-mff-<tag>.md` 保存）。実 ESM は read-only（`docs/evidence/esm_diff/probe_layouts.py`）。

## 資料

- xEdit 1928-1947: EDID/FULL/MODL/MODB/MODT/SCRI/CNTO（item formID + count）/DATA 5 B（flags u8, weight f32）/SNAM/QNAM。
- UESP: 同じ（DATA = ubyte flags + float weight、CNTO = formID + long count）。

## 実測

```text
CONT 873 件、DATA 5 B が全件
0x000975F6 flags=0x0 weight=0.00 SNAM=0x0008591C QNAM=0x0008591D CNTO 先頭=0x000A4970:3（probe は最初の CNTO を表示）
```

## 修正前 → 修正後

| 読取 | 修正前 | 修正後 |
|---|---|---|
| weight | CNTO 先頭 4 B（itemFormID） | DATA f32 @+1 |
| flags | CNTO +4（item count） | DATA u8 @+0 |
| SNAM/QNAM/SCRI | 未読 | `getUint` で追加 |
| CNTO items | 正しい（item+count） | 変更なし |

## 判定

型違い・サイズ違い（両資料一致、実測 873/873）。修正済み。
