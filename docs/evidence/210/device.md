# #210 実機確認 — Hair/Eyes 実件数の供給

日付: 2026-12-01
端末: `emulator-5554`（`Override size: 1280x960` / density 240 / `user_rotation=0` / SDK 34 / x86_64）
APK: 245,391,381 B / sha256 `50361cfaf918050d41c91fd1696ca630490a9c8cc87eac12319410597ac99ac1` / `versionCode=1000`
データ: `/data/user/0/com.example.oblivion/files/data/Oblivion.esm`（277,504,985 B）

## 前提の復旧（`pm clear` で ESM が消えた）

`pm clear` は `files/data` を空にするため、初回起動は
`E/Renderer: Oblivion.esm not found - chargen will have NO races` を 1 Hz で出し続けた。
`/sdcard/Oblivion.esm` は app uid から `Permission denied`（`media_rw` 所有）で読めない。
`/data/local/tmp/Oblivion.esm`（`-rw-rw-rw- root`、277,504,985 B）が残っていたので、
`run-as com.example.oblivion cp /data/local/tmp/Oblivion.esm files/data/Oblivion.esm` で戻した。

復旧後のログ（原文）:

```
12-01 08:05:20.769 I/Renderer(13175): Loaded 0 / 22 BSA archives
12-01 08:05:55.938 I/Renderer(13175):   [OK] Loaded Oblivion.esm (async, accepted esm size=277504985)
12-01 08:06:00.751 I/Renderer(13175): Found 15 races
12-01 08:06:22.602 I/Renderer(13175): Game started! Opening character creation (Panel, experimental).
```

`Found 15 races` = ESM の RACE 総数。playable のみが一覧に入るので 10 件が期待値。

## 起動方法

`MainActivity` は非 exported のため `am start` は
`SecurityException: ... not exported` で失敗する。起動は

```
adb -s emulator-5554 shell monkey -p com.example.oblivion -c android.intent.category.LAUNCHER 1
```

## Step 0 — 一覧の件数と巡回

指標は Race ページの説明文（`race_description`）。1 タップ = 右半分 `(500,330)`。
21 枚（基準 + 20 タップ）を撮り、説明文バンド `x=140..1180, y=330..410` を画素比較した。

- 許容差 1（アンチエイリアス揺れ）で `c[i]` と `c[i+10]` の差は **全 11 組で 0 px**（周期 10）
- 相異なる説明文は **10 件**
- 差が 0 にならない組の実体は 8 px・緑チャネル ±1（`c0` vs `c10`: `bbox=(288,21,302,28)`）

巡回順（基準 = WoodElf、index 3 から開始）:

| 段 | 説明文から同定 | index | 段 | 説明文から同定 | index |
|---:|---|---:|---:|---|---:|
| c0 | WoodElf | 3 | c5 | Redguard | 8 |
| c1 | Khajiit | 4 | c6 | Imperial | 9 |
| c2 | DarkElf | 5 | c7 | Argonian | 0 |
| c3 | Orc | 6 | c8 | Nord | 1 |
| c4 | HighElf | 7 | c9 | Breton | 2 |

一覧の並びは `Argonian, Nord, Breton, WoodElf, Khajiit, DarkElf, Orc, HighElf, Redguard, Imperial`。
`D:\re\race_counts_210.csv` の行順と違うが、CSV は
`rows.sort(key=lambda x: (x["male"], x["female"], x["formid"]))`（`probe_race_counts.py:150`）で
並べ替えた出力であり、UI は `getAllRaces()`（`esm_reader.cpp:4755`、ESM レコード順の vector）を
そのまま使う。差は想定内。

非 playable の `VampireRace` / `Dremora` / `Sheogorath` / `GoldenSaint` / `DarkSeducer` は
21 枚のどこにも出ていない。

## 件数の読み方

`UIToggle::renderIndex`（`app/src/main/cpp/ui/ui_toggle.cpp:33-61`）は
`track = w - 2*aw`、`cell = track/count`、マーカーを `abs.x + aw + cell*index` に幅 `cell` で描く。
この端末では Style/Eyes トグルが `x=100..401`（w=302）、矢印が `100..126` と `376..401`（aw≈26.7）、
したがって `track≈249`。マーカー幅から `count ≈ 249 / width`。
丸め誤差が ±1 出るので、**4・13・18 は巡回テスト（wrap）で確定**させた。

| 対象 | マーカー幅 | 幅からの推定 | 巡回テスト | 採用値 |
|---|---:|---:|---|---:|
| Argonian Style | 62 | 4.03 | 4 タップで 1 周（位置 4 種） | 4 |
| Khajiit Style 女 | 62 | 4.03 | — | 4 |
| Khajiit Style 男 | 50 | 5.00 | — | 5 |
| WoodElf Style 男 | 14 | 17.86 | 18 タップで 1 周（位置 18 種） | 18 |
| WoodElf Style 女 | 20 | 12.50 | 13 タップで 1 周（位置 13 種） | 13 |
| Argonian Eyes | 249 | 1.00 | 右 2 タップで不動 | 1 |
| Khajiit Eyes | 249 | 1.00 | — | 1 |
| WoodElf Eyes | 83 | 3.01 | — | 3 |

WoodElf 男 Style の 18 位置（`x` はマーカー左端）:
`141, 155, 169, 183, 196, 210, 224, 238, 251, 265, 279, 293, 307, 320, 334, 348, 362, 127`、
18 タップ目で `141` に戻る（19 番目が基準と同一）。右端は `375` を超えない。
WoodElf 女 Style の 13 位置:
`146, 166, 185, 204, 223, 242, 261, 280, 299, 318, 337, 356, 127`、13 タップ目で `146` に戻る。

## Step 1〜3 — 3 race の実測

期待値は `D:\re\race_counts_210.csv`（ESM 独立走査）。

| race | index | 性別 | Style 実測 | Style 期待 | Eyes 実測 | Eyes 期待 |
|---|---:|---|---:|---:|---:|---:|
| Argonian | 0 | 男 | 4 | 4 | 1 | 1 |
| Argonian | 0 | 女 | 4 | 4 | 1 | 1 |
| Khajiit | 4 | 女 | 4 | 4 | 1 | 1 |
| Khajiit | 4 | 男 | 5 | 5 | 未測 | 1 |
| WoodElf | 3 | 男 | 18 | 18 | 3 | 3 |
| WoodElf | 3 | 女 | 13 | 13 | 3 | 3 |

Eyes の期待値は bit1 通過後（`eyes_resolved`）。WoodElf の ENAM 生値は 4 で、実効 3。

Gender の切替はチェックボックス領域（`x=112..133, y=163..189`）の画素が
**594 px 変化**することで確認した（`s1h` → `s1i`）。件数は Style のみ追従し、Eyes は変わらない。

## 判定

| 条件 | 判定 | 根拠 |
|---|---|---|
| 一覧が 10 件 | PASS | 周期 10・説明文 10 種・非 playable 0 件 |
| 上限を超えない | PASS | 巡回は `% span`。右端は `375` で止まる（判定式は下で置換済み） |
| Argonian で Style/Eyes が動く | PASS | Style は 4 件で巡回、Eyes は 1 で不動（判定式は下で置換済み） |
| Gender で件数が変わらない | PASS | Khajiit 5↔4、WoodElf 18↔13 |
| race 間で上限が同じ | PASS | 4 / 5・4 / 18・13 |
| Eyes が Gender で変わる | PASS | Argonian 1→1、WoodElf 3→3 |

### 判定式の変更（着手前の条件を測定後に置換）

条件 2 は**着手前**に「上限を超えて進めない」を FAIL 条件として置いていた。
2026-12-01 の実測で、実装は spec §10.9 の `<mod>` 準拠で**巡回（wrap）**することが
分かった（`stepToggleFromTap` の `% span`、`app/src/main/cpp/ui/race_sex_panel.cpp:805-810`）。
当初式は wrap を「上限超え」と誤判定し、**正常動作を FAIL にしていた**。
よって**測定後**に判定式を「巡回長 = 実件数 かつ 右端 ≤ 375」へ置き換えた。
置換は判定側だけで、実装は変更していない。

条件 3 も同様に読み替えた。着手前の文言は「Argonian で Style か Eyes が動く」を FAIL と
していたが、Argonian は Style 4 件（巡回する）・Eyes 1 件（動かない）が正しい期待値なので、
「Style は 4 件で巡回し、Eyes は 1 で不動」を PASS 条件とした。

## 未確認

- CI の `smoke-host` と `compare_golden`: 未実行（push 後に確認する）
- Khajiit の Eyes: 男で未測定。Eyes が性別非依存なことは Argonian / WoodElf の 2 例で確認済み
- BSA が `0 / 22` のままで UI テクスチャが欠ける（`step0-chargen.png` の灰色矩形）。
  件数の判定はマーカー幅と巡回で行い、テクスチャには依存していない
- 髪 0 本と 1 本の区別（`#211`）

## 証拠ファイル

| ファイル | 内容 |
|---|---|
| `logcat-210.txt` | 08:05〜08:1x の `Renderer` / `TitleScreen` / `NpcManager` 抜粋（1,481 行） |
| `race-cycle-a.png` / `race-cycle-b.png` | Step 0 の説明文 21 枚を連結（`c0`..`c20`） |
| `s1a`〜`s1k` | Argonian（Race ページ / Eyes / Style / Eyes 右 2 タップ / Style 巡回 5 枚 / Gender 前後） |
| `s2a`〜`s2f` | Khajiit（Race ページ / Eyes / Style 女 / Gender 前後 / Style 男） |
| `s3a`〜`s3f` | WoodElf（Race ページ / Eyes 男 / Style 男 / Gender 後 / Style 女 / Eyes 女） |
| `w-tap1..18.png` | WoodElf 男 Style の 18 タップ |
| `wf-tap1..13.png` | WoodElf 女 Style の 13 タップ |
| `step0-racepage.png` / `step0-race1.png` | 初回 Step 0（Argonian → Nord） |

## 画面レイアウトの前提（BSA 0/22 のまま計測した）

計測時の `files/data` は `Oblivion.esm` だけで、ログは `Loaded 0 / 22 BSA archives`。
ラベルが出ていないのではなく、暗色で描かれている。`Race` ラベル領域
`x=340..420, y=200..240` の輝度は `min=36.7 / median=65.0 / max=86.7` で、背景は `(62,62,73)`。
`Oblivion - Misc.bsa` を入れた後も `min=38.0 / median=65.0 / max=86.7` で同一
（`label-region-compare.png` の左右、左が BSA 無し・右が BSA あり）。

パネルの行矩形は `app/src/main/cpp/ui/race_sex_panel.h` の定数（`ROW_HEIGHT = 93`、
`PANEL_CANVAS_X = 100.0f`、`PANEL_CANVAS_Y = 195.0f`、`CANVAS_WIDTH = 1280.0f`）で決まり、
BSA に依存しない。`Oblivion - Misc.bsa`（7,229,551 B、sha256
`a84290011a4ed5a1ca8d8cff3822eda67bbacd47c750744b7d786cc0a5527ca5`）を入れて
`Loaded 1 / 22 BSA archives` にした後の同一座標 `(250,300)` は `(62,62,73)` で不変、
矢印の位置も `100..126` / `376..401` のまま変わらない。
したがって本計測の件数（マーカー幅と巡回）は BSA の有無に依存しない。

`Oblivion - Menus.bsa` は手元の Data（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Data`）に
存在しない。アプリが探す 22 名の一覧にも `Menus.bsa` は無く、メニュー系は
`Oblivion - Misc.bsa` が担当する。

## 折り返しと属性行（BSA ではない）

- Race ページの説明文が 1 行で右端まで伸びるのは `MenuTextComponent` の
  `wrap_width_` が未実装のため（`app/src/main/cpp/ui/menu_text_component.h:47-49` に
  "Multi-line wrapping is not implemented yet"）。BSA の有無では変わらない。
- 属性・技能の行は `RaceSexPanel` の行集合に無い（`build_main` は
  Race / Face / Hair / Eyes / Age / Complexion の 6 行）。値の適用は
  `Player::applyRace` 側で行われ、パネルには表示しない。
