# 1a 再測 — エミュレータ（Pixel_API34）で CR 除去後を実測

日付: 2026-12-12 / 端末: `emulator-5554`（AVD `Pixel_API34`）
APK: `app/build/outputs/apk/debug/app-debug.apk`（`versionCode=1000`、`lastUpdateTime=2026-12-12 05:03:58`）
ESM: `files/data/Oblivion.esm` 277,504,985 B / md5 `1d276c84cbefb66cb420150801f49f3d`（canon 一致、既にエミュレータ上にあった）

## 幾何

```
dumpsys window displays : init=1920x1200 240dpi  cur=1920x1200  app=1920x1110
Renderer init (log)     : Renderer initializing: 1920x1080
paginate log            : screen=1920x1200 canvasScale=1.2500
```

- 描画時の `screenHeight` は実サーフェス（`app=1920x1110`）ではなく **1200**。
  物理端末（`app=1920x1128`、同 1200）と同じく `canvasScale=1.25`、`bodyWidth=637.50`。
- したがって 3 冊の比較は物理端末と同一幅で行える。

## 実測ログ（CR 除去後のビルド）

```
paginate: bodyChars=122 bodyWidth=637.50 scale=0.85 font=Tahoma Bold Small screen=1920x1200 canvasScale=1.2500 linesPerPage=unlimited lines=6
paginate: bodyChars=175 bodyWidth=637.50 scale=0.85 font=Tahoma Bold Small screen=1920x1200 canvasScale=1.2500 linesPerPage=unlimited lines=8
paginate: bodyChars=149 bodyWidth=637.50 scale=0.85 font=Tahoma Bold Small screen=1920x1200 canvasScale=1.2500 linesPerPage=unlimited lines=3
```

生ログ（`wrapline` 付き）は `06_emulator_log_1a.txt`。

- `bodyChars` は CR 除去前の 124 / 177 / 149 から **122 / 175 / 149** に減少。
- **21.51px の `\r` 行は消えた**（CR 除去前は Crumpled 2 本・Letter 2 本）。
- **行数は 6 / 8 / 3 で変わらない**（CR 行が LF 空行に置き換わるだけ、という予測どおり）。

## オラクル突合

```
$ python3 docs/evidence/pilot_1a/oracle_wrap.py docs/evidence/pilot_1a/06_emulator_log_1a.txt
=== 0x0008DC4A bodyChars oracle=122 device=122 maxWidth=637.50
  line 0: oracle[0,55) dev[0,55) width=613.87 dev 613.87 ok
  line 1: oracle[56,71) dev[56,71) width=177.61 dev 177.61 ok
  line 2: oracle[72,72) dev[72,72) width=0.00 dev 0.00 ok
  line 3: oracle[73,73) dev[73,73) width=0.00 dev 0.00 ok
  line 4: oracle[74,74) dev[74,74) width=0.00 dev 0.00 ok
  line 5: oracle[75,121) dev[75,121) width=491.98 dev 491.98 ok
...
RESULT failures=0
```

3 冊・17 行すべて境界一致、幅一致、`failures=0`。**CR 除去後も 1a の横折り返しは成立**。

## パネル寸法（既知の別件）

- `bookReaderUI` は `UIPanel` 既定の 100x100 のまま（`setSize` 呼び出し 0 件）。
  footer は `cp.y + cs.y - 34 = 10 + 100 - 34 = 76` ではなく実際は内容矩形 `(80,40)` 基準で
  上端付近に出る（スクショ `e07_book.png` で "Next >" が左上に見える）。
- **したがって「footer が nav bar に隠れるか」は、このビルドでは判定できない**
  （footer が画面下端に無い）。パネルを全画面にした後の実測が必要。

## 副産物 — android MCP の `ADB_PATH` は未対応

`~/.local/lib/node_modules/android-mcp-server/dist/adb.js` の `discoverPath()` は
`ANDROID_HOME` → macOS SDK → `PATH` の順でしか探さず、**`ADB_PATH` を読まない**。
そのため `ADB_PATH` を Windows の `adb.exe` に向けても Linux SDK の adb が使われる。
→ android upstream は再び quarantine に戻した（Linux adb を起動させないため）。
エミュレータ操作は Windows の `adb.exe -s emulator-5554` を直接使う。
