# LAND レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(LAND) / UESP `Mod File Format/LAND` /
実 ESM（31823 件、うち 31083 件が圧縮 0x40000、`probe_wrld_regn_land.py`）。
probe は XXXX 拡張サイズに対応し、圧縮レコードは zlib 復号して集計。

## 実測

```text
LAND count=31823 (compressed 31083)
  DATA 31823 (全件 4B flags), VHGT 30789 (全件 1096B), VNML 30789 (3267B),
  VCLR 13722 (3267B), BTXT 82749 (8B), ATXT 358094 (8B),
  VTXT 358080 (8B×N, 8..2312B), VTEX 29 (256B = 4B×64)
DATA flags 分布: 0x1F 13111, 0x1D 7974, 0x19 8568, ... (bit0..4 + 0x400+ ビット)
```

- `DATA` は全 31823 件 4 バイト（xEdit: bit0 height/normals、bit1 vertex colours、
  bit2 layers、bit4 auto-calc normals、bit10 Ignored）。現行 `decodeTerrain` は
  DATA を読んでいなかった → `dataFlags` に保持。
- `VHGT` は全 30789 件が 1096 バイト = float heightOffset@0 + 33×33 の s8 デルタ
  (1089B) + 3B パディング。現行 `decodeTerrain` の読みと一致。
  例: cell 0x00005FC6 の LAND 0x000074E7 は heightOffset=63.0、flags=0x1F。
- `VNML`/`VCLR` は 3267B = 33×33×3。現行は意図的に保持しない（コメントと一致）。
- `BTXT`/`ATXT`/`VTXT`/`VTEX` の読みは現行実装と一致（BTXT/ATXT 8B、
  VTXT 8B ストライド、VTEX 4B FormID 配列）。

## 方針の相違（要確認）

依頼メモは「VHGT の 33×33 を全保持すると重いのでオフセットと基準高さだけ」だったが、
現行実装は **生の int8 デルタ 1089B をそのまま保持**しており（float グリッド 4 倍より小さく
全 31823 件で約 35MB）、`renderer.cpp` / `TerrainData::expandHeights()` / `heightAt()` が
これを消費している。デルタを捨てると地形描画が止まるため、今回の変更では保持方針を
変えず、DATA flags の読み追加のみ行った。差分配列を落とすかは描画側の判断が要るため
未変更として記録する。

## 現行コードとの差分（実装）

- `TerrainData::dataFlags` を追加し、`DATA` 4B を読む。
- VHGT/VNML/VCLR/BTXT/ATXT/VTXT/VTEX の読みと保持は変更なし（実測一致）。

## 未実装・記録のみ

- `VNML`（法線）/`VCLR`（頂点色）は保持しない（現行方針）。
- `dataFlags` は保持のみ・消費側なし。

## テスト pin

- LAND count 31823 / VHGT 30789。
- cell 0x00005FC6 の LAND: dataFlags=0x1F、heightOffset=63.0、heightDeltas=1089。
