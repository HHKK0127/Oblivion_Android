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

## 追記 — パネル寸法（book_page_1_window）と footer 可視

`openBook` に `book_menu.xml` の `book_page_1_window`（x=45, y=45, w=user4=510, h=600）を
`scale = min(sw/1280, sh/960)` 倍で適用し、title bar と content margin を 0 にした
（commit `7b0c1fc6`）。実測ログ:

```
book window: x=56.2 y=56.2 w=637.5 h=750.0 scale=1.2500
paginate: bodyChars=122 bodyWidth=637.50 ...
paginate: bodyChars=175 bodyWidth=637.50 ...
paginate: bodyChars=149 bodyWidth=637.50 ...
```

- エミュレータのスクショで footer（`< Prev  1 / 1  Next >`）は **y≈773** に出る。
  画面下端（1200）から 427px 上なので、**エミュレータでは nav bar に隠れない**。
- 端末ごとのバー高（混同しないこと）:

```
端末                         app=         バー高   備考
---------------------------------------------------------------
実機 G0011K0602760BPN        1920x1128    72px     nav bar 控除
エミュレータ emulator-5554   1920x1110    90px     3-button/gesture 設定
```

- どちらも Renderer に渡る `screenHeight` は 1200（`app=` ではない）。
  footer の遮蔽判定は **パネル寸法を入れた後**に初めて意味を持つ。
- パネル全画面化後も `render()` は不可触（サイズ・位置のみ）。

## オラクル一致の意味（誤読防止）

- `oracle_wrap.py` は **この port の折り返しモデルを Python で再実装**したもので、
  一致は「実装とオラクルの一致」を意味する。**原作との一致ではない**。
- 原作側の根拠は `05_crlf_ruling.md` に記録した命令:
  `0x58dd8a`（バッファ空なら区切りを出さない）と `0x58ddc8`（区切り後にバッファを空にする）
  ＝ 連続空白の畳み込み。これと `0x58dd86`（`<= 0x20` は空白類）が、
  「CR を落としても出力が変わらない」ことの根拠。
- したがって 17 行一致は **境界モデルの実装一致**、原作との最終一致は
  `<br>`/LF の裁定（t#261.4）後に判定する。

## 追記 — android MCP の復旧（`ANDROID_HOME` シム）

- `ANDROID_HOME=<Windows SDK>` を直接入れても失敗（`spawn adb ENOENT`）。
  理由は `discoverPath(join("platform-tools", "adb"))` が **拡張子なしの `adb`** を探すため。
  Windows SDK には `adb.exe` しか無い。
- `~/win-sdk-shim/platform-tools/adb`（`exec .../adb.exe "$@"` の 1 行スクリプト）を作り、
  `ANDROID_HOME=/home/hirokikogarumai/win-sdk-shim` にしたところ成功:

```
android:list_devices  -> emulator-5554 [device] model:sdk_gphone64_x86_64
android:adb_shell wm size -> Physical size: 1920x1200
```

- Linux adb プロセスは 0 件（`pgrep -af "android-sdk/platform-tools/adb"`）。
- `emulator/emulator` にも同じシムを置いた（`start_emulator` 用）。
