# Pilot 1a evidence provenance

## Build under test (before)

- Installed APK: `versionCode=1000`, `lastUpdateTime=2026-12-11 16:09:27` then
  re-installed at 17:44 from `app/build/outputs/apk/debug/app-debug.apk`
  (`BUILD SUCCESSFUL in 1m 3s`, `install -r` -> `Success`).
- Source at build time: `HEAD=6248c6d0` (working tree clean for
  `app/src/main/cpp/ui/ui_book_reader.cpp`).
- `ui_book_reader.cpp` content is identical to `12886e0e` (last commit that
  touched it). The later `317c6296` only added `tmp/re/v864_ac_ps3.md`.

## Device / geometry

- Device: `G0011K0602760BPN` (physical). Second device `192.168.16.157:5555`
  was left untouched.
- `wm size` = `Physical size: 1200x1920`, `wm density` = `240`.
- App content bounds = `[0,0][1920,1128]`, `screencap` = 1920x1200.
- ~~**`s=1.175`** = min(1920/1280, 1128/960). This exact value is used for every
  coordinate in this directory. It is NOT 1.25.~~
  `[確定(命令)(negative)]` 2026-12-11 訂正: 1.175 は **画面座標（タップ位置）の換算**で
  正しいが、**book reader が canvas 換算に使う `screenHeight` は 1200**（Renderer が
  1128 ではなく 1200 を渡している）。1a の実行ログは
  `screen=1920x1200 canvasScale=1.2500`、幅は `510 * 1.25 = 637.50`。
  → 本文幅の s は **1.25**。1.175 は使われていない。詳細は `03_1a_wrap.md`。

## ESM under test

- Device file: `files/data/Oblivion.esm`, 277,504,985 B.
- `adb shell run-as com.example.oblivion md5sum files/data/Oblivion.esm`
  -> `1d276c84cbefb66cb420150801f49f3d` = canon md5. Same bytes as the PC
  1.2.0.416 `Oblivion.esm`.

## Specimens (selected from the ESM, markup 2 + plain 1, short)

| # | FormID | FULL | DESC bytes | markup |
|---|---|---|---|---|
| 1 | `0x0008DC4A` | Crumpled Piece of Paper | 160 | `<br`, `<font` |
| 2 | `0x0006B5C0` | Letter | 215 | `<FONT`, `<br`, `<div` |
| 3 | `0x0006B5D3` | Handbill | 150 | none |

`listbooks` on device reported `Books: 887`, matching the ESM BOOK count 887.

## Before screenshots

- `30_before_book1_0x0008DC4A.png` (in-game, book 1, page 1)
- `31_before_book2_0x0006B5C0.png` (in-game, book 2, page 1)
- `32_before_book3_0x0006B5D3.png` (in-game, book 3, page 1)

Observation (fact, not inference): in the before build the reader panel is
never given a position/size by the renderer (`UIPanel` default `100x100` at
`(0,0)`), `getLinesPerPage()` is therefore `<= 0`, `paginate()` returns the
whole body as one page, and `renderBody()` draws it as one unbounded line at
the top-left of the screen. The debug HUD is drawn over the same area
(`DEBUG: ON`), so the book text is partly obscured in the before shots.

## Reproduction commands

```
ADB=/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe
$ADB -s G0011K0602760BPN shell am start -n com.example.oblivion/.MainActivity
# title -> New (hit rect x=[674.8..767.3] y=[916.1..970.1]) -> chargen
#   Race row -> Done (640,1010) -> Yes (950,608) -> in-game
# console via debug panel (D at 41,41 -> Debug Console at 210,169)
# readbook <FormID> ; toggle console closed ; screencap
```
