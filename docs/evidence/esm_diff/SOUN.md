# SOUN レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` / UESP `Mod File Format/SOUN` / 実 ESM（1140 件、無圧縮）。

## 実測

```text
SOUN count=1140 (compressed 0)
  EDID 1140, FNAM 1140 (zstring 13..80B), SNDX 1138 (12B), SNDD 2 (8B)
SNDX 12B: minAttenuation u8@0 (x5), maxAttenuation u8@1 (x100),
          freqAdjust s8@2, unknown u8@3, flags u16@4, unknown u16@6,
          staticAttenuation u16@8 (/100 dB), stopTime u8@10, startTime u8@11
SNDD 8B: SNDX の先頭 8B と同形（UESP: first 8 bytes of SNDX）
代表 0x00095246: SNDX = 3c 19 00 00 80 00 00 00 00 00 00 00
  → min=60 max=25 flags=0x0080 static=0
     0x00094C30: min=70 max=28 flags=0 static=881
     0x00025411: SNDD = 00 8c 00 01 00 00 00 00 (min=0 max=140)
```

- **現行コードは存在しない `SOUN` サブレコードを探していた**ため、min/max/freq/flags が
  常に 0 だった。正しくは `SNDX`（または SNDD）12B を読む。
- `flags` は u16@4（旧 struct は uint8 で切り捨て）。

## 現行コードとの差分（修正した実バグ）

- `SoundData` を SNDX/SNDD レイアウトに更新（min/max/frequencyAdjust s8/flags u16/
  staticAttenuation/stopTime/startTime/hasSoundData）。
- `decodeSound` は SNDX を読み、無ければ SNDD の 8B を読む。

## 未実装・記録のみ

- SNDD 2 件は 8B のみで static/stop/start 欠落（0 のまま）。

## テスト pin

- SOUN count 1140、0x00095246 / 0x00094C30 / 0x00025411 の SNDX/SNDD 値。
