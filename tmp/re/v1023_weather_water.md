id: v1023
title: v1023 — WTHR/CLMT 実行時経路・天候遷移・MODL/MODB/GNAM・空/雲/降水/水の描画データ対応
claim: WTHR ローダ 0x4EDF20 と CLMT ローダ 0x4BECF0 の全サブレコード行先を確定し、WTHR は MODL/MODB を TESModel(+0x30、MODL=降水 NIF パス、MODB=+0xc float)、DNAM/CNAM を 2 個の TESTexture(+0x18/+0x24、雲 2 層テクスチャ)、CLMT は FNAM/GNAM を TESTexture(+0x38/+0x44、太陽/グレアテクスチャ)、MODL を TESModel(+0x18、Stars NIF)へ読み、CLMT の MODB はローダに分岐がなく読まないことを命令で確定した。天候遷移は 0x5422F0 が CLMT WLST の chance 重み付き乱択 0x4EECE0（合計に対する rand()%sum、合計 0 なら DefaultWeather 0x0000015E）、経過時間閾値 1+(255-volatility)*22/255 ゲーム時間、遷移進捗 deltaHours/(fWeatherTransMin+(fWeatherTransMax-fWeatherTransMin)*transDelta/255)（加速時 fWeatherTransAccel+1 倍）で行い、0x542F20 のティックが 0x541DD0（NAM0 10 色×4 時間帯のブレンド）、0x540850（HNAM 12 float）、0x53FF90（windSpeed）、0x542590（天候音と雷）、0x53F4C0（MODL 降水 NIF と DATA[6]/[7] フェード）を順に駆動する。現行 app は CLMT を実行時に使わず、WTHR は NAM0 の 3 フィールド・FNAM fogDayFar・DATA windSpeed のみを 8 分類プリセットへ写し、MODL/MODB/DNAM/CNAM/HNAM/残 DATA/SNAM を未使用、水は未参照ヘッダ water_renderer.h ではなく renderer.cpp の XCLW 平面 + WATR deepColor/opacity/reflectionColor のみを使う。水の WATR DATA→WaterShader 定数束縛は 3 段以上先のため停止条件に該当し、到達範囲のみ記載した。
status: confirmed
kind: 部分確定
targets: 0x4edf20, 0x4ee7c0, 0x4ee140, 0x4becf0, 0x4bec50, 0x4be9d0, 0x4eedd0, 0x4eece0, 0x4a2e90, 0x542ea0, 0x540fd0, 0x542f20, 0x5422f0, 0x542590, 0x53ff90, 0x540850, 0x5418f0, 0x541dd0, 0x5400e0, 0x543200, 0x543510, 0x543bb0, 0x5437c0, 0x53f4c0, 0x53f1f0, 0x53c5e0, 0x53fc10, 0x53fc90, 0x53b3f0, 0x53bdb0, 0x53d260, 0x544160, 0x544420, 0x544780, 0x507a30, 0x507a90, 0x507ae0, 0x507b90, 0x500d90, 0x6676ae, 0x4ed6a0, 0x4ede40, 0x4edda0, 0x44ac20
evidence: 確定(命令), 確定(データ), 確定(ソース), 部分確定, 推定, 未確定
created: 2026-12-20
split: none

# v1023 — WTHR/CLMT 実行時経路・天候遷移・MODL/MODB/GNAM・空/雲/降水/水の描画データ対応

計測日: 2026-12-20。read-only 解析。`app/`・`rust/` は編集していない。commit なし。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`。
対象 ESM: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）。
入力正典: `tmp/re/v1021_coverage_recheck.tsv` / `.md`（天候行 28）、`docs/evidence/esm_diff/WTHR.md`、`CLMT.md`、`WATR.md`、`tmp/re/v183_renderer_stream_residuals.md`、`tmp/re/v190_graphics_residuals.md`、`tmp/re/s80_render_pipeline.md`、`tmp/re/v129_shader_slot_residuals.md`。
記号: `[確定(命令)]` = 実命令/逆コンパイル、`[確定(データ)]` = ESM 実測、`[確定(ソース)]` = app ソース読取、`[部分確定]`、`[推定]`、`[未確定]`。判定語彙は既存踏襲。
probe（repo 外）: `/tmp/opencode/v1023_esm.py`、`/tmp/opencode/v1023_esm.txt` ほか逆アセンブル切出し。

---

## 1. WTHR / CLMT のサブレコードと読み手

### 1.1 WTHR ローダ `0x4EDF20`（型 0x2D、ctor `0x4EE7C0`、Form 0x148）[確定(命令)]

```text
tag   handler                        格納先 / 処理                                               ESM 37 件の内訳
----  -------------------------------  ----------------------------------------------------------  ----------------------------
EDID  vtable+0xD8                     文字列（0x200 buffer）                                      37
CNAM  0x4700E0                        +0x24 TESTexture（下層雲テクスチャ）                        36（Sky\...dds）
DNAM  0x4700E0                        +0x18 TESTexture（上層雲テクスチャ）                        35（Sky\...dds）
MODL  0x46DB00                         +0x30 TESModel（+0x18 経由でパス文字列）                    7
MODB  0x46DB00                         +0x30 TESModel +0xC に float                               7（全件 0.0）
MODT  なし                            読取なし（0x4EE140 の登録にはあるが loader は分岐なし）      0
NAM0  0x450C20                        size==0xA0 のとき +0x68 に 160B                             37（全件 0xA0）
FNAM  0x450C20                        +0x58 に 16B                                                37（全件 16B）
HNAM  0x450C20                        +0x110 に 56B                                               37（全件 56B）
DATA  size==15: +0x48 に 15B          size==12: +0x48 に 12B 読み、+0x54 word/+0x56 byte を 0xFF 埋め  37（全件 15B）
SNAM  0x4EE0AF                        8B node を確保して +0x108 のリストへ追加（0x46BB20 で先頭 dword を解決） 91
その他 0x4EE0EA（no-op）              未読                                                        0
```

- `0x4EDF20` は先頭で `0x4511C0` の戻り値を `cmp al,0x2D` し、WTHR（form type 0x2D）以外を拒否する。`0x4EE140` は `DNAM/CNAM/MODL/MODB/MODT/NAM0/FNAM/HNAM/DATA/SNAM` のサブレコード登録と texture/model/list の初期化を行う [確定(命令)]。
- `0x4EE11C` の分岐表は DNAM→`0x4EE07F`(+0x18)、FNAM→`0x4EE08E`(+0x58,16B)、HNAM→`0x4EE09D`(+0x110,56B)、SNAM→`0x4EE0AF`(+0x108)、それ以外→`0x4EE0EA`。CNAM は `0x4EE055` で +0x24。MODL/MODB/NAM0/DATA は個別比較 [確定(命令)]。
- DATA の 15 バイトは app の `WeatherData` と一致: `u8[0..10]`（windSpeed, cloudSpeedLower, cloudSpeedUpper, transDelta, sunGlare, sunDamage, precipBeginFadeIn, precipEndFadeOut, thunderBeginFadeIn, thunderEndFadeOut, thunderFrequency）、`u8[11]` flags、`u8[12..14]` lightningColor RGB [確定(命令)] [確定(データ)]。
- 15B 以外に 12B の旧形式分岐があり、その場合は lightningColor 3 バイトを 0xFF で埋める [確定(命令)]。

### 1.2 CLMT ローダ `0x4BECF0`（型 0x2E、ctor `0x4BEC50`、Form 0x58）[確定(命令)]

```text
tag   handler                        格納先 / 処理                                               ESM 19 件の内訳
----  -------------------------------  ----------------------------------------------------------  ----------------------------
EDID  vtable+0xD8                     文字列（0x200 buffer）                                      19
WLST  0x4EEDD0                        +0x30 の重み付きリスト（8B 単位で {WTHR FormID, chance s32}） 18（14+2+1+1 件 / 計 32 entries）
FNAM  0x4700E0                        +0x38 TESTexture（太陽テクスチャ）                          17（Sky\Sun.dds ×13, Sky\Void.dds ×4）
GNAM  0x4700E0                        +0x44 TESTexture（サングレアテクスチャ）                    17（Sky\SunGlare.dds ×13, Sky\VoidGlare.dds ×4）
MODL  0x46DB00                         +0x18 TESModel（Stars モデルパス）                          15（Sky\Stars.nif ×13, Sky\SEStars.NIF ×2）
MODB  分岐なし                        **CLMT loader は MODB を読まない**（0x4BED55 は MODL のみ比較） 15（全件 4B=0.0、実測値は未使用）
TNAM  0x450C20                        +0x50 に 6B                                                19（全件 6B）
```

- WLST は `0x4EEDD0` で `size>>3` 本に展開され、各要素の先頭 dword を `0x46BB20` で WTHR オブジェクトへ解決し、`{解決済み WTHR*, chance}` を 8B node として `0x446CB0` で +0x30 のリストへ連結する。`0x4BEDED` から呼ばれる [確定(命令)]。
- CLMT の `0x4BED9E` は `FNAM/GNAM` の 2 タグだけを `0x4700E0` へ送り、`+0x38` / `+0x44` に 0xC バイトの TESTexture を置く。`0x4BE9D0` の初期化でも 2 個の TESTexture を回す [確定(命令)]。
- **既存 `CLMT.md` / app の注記との差分**: CLMT の FNAM/GNAM は未デコードと記録されていたが、v1021 の union 集計では WTHR FNAM が実装済み扱いのため「残り3件」に FNAM が現れていない。実装上は **CLMT FNAM も未デコード**なので、CLMT 側の残は FNAM/GNAM/MODL（MODB はエンジンも読まない）になる [確定(ソース)] [確定(命令)]。

### 1.3 MODL / MODB / GNAM が指す資産（実 ESM）[確定(データ)]

```text
record  tag   実値（全件）                                              件数・対象例
------  ----  --------------------------------------------------------  ------------------------------------------
WTHR    MODL  Sky\RainHeavy.NIF / Sky\RainLight.NIF / Sky\Snow.NIF      4 / 2 / 1。
              RainHeavy: 0x00044F5D, 0x00015883, 0x00008BBC, 0x00038EF1
              RainLight: 0x00044F5C, 0x00038EF2 / Snow: 0x00038EED
WTHR    MODB  0.0（全 7 件）                                            7
CLMT    MODL  Sky\Stars.nif / Sky\SEStars.NIF                          13 / 2（SEWaitingRoomClimate, SEWorldClimate）
CLMT    MODB  0.0（全 15 件）                                           15（loader は無視）
CLMT    GNAM  Sky\SunGlare.dds / Sky\VoidGlare.dds                     13 / 4（Void 系: MQ16Oblivionclimate, OblivionMountains, OblivionTESTclimate, defaultclimate）
CLMT    FNAM  Sky\Sun.dds / Sky\Void.dds                                13 / 4
```

- `CLMT` の MODL がない 4 件（SEOrderedFringeClimate, ClimateSigil, MQ14OblivionClimate, CamoranClimate）は TESModel の文字列が空で、エンジンは空パスを `0x544780` に渡す経路になる（実描画は空判定に従う） [確定(データ)] [部分確定]。
- `WTHR` の MODL は降水モデル、`MODB` は TESModel の境界半径 float。エンジンの最終資産名は `Meshes\Sky\RainHeavy.NIF`（0xA860B4）/ `Meshes\Sky\RainLight.NIF`（0xA86098）/ `Sky\Snow.NIF`（0xA56DE0、0x53F1F0 で直接比較）として現れる [確定(データ)] [部分確定]。
- エンジンの WTHR ローダは MODL/MODB を TESModel（`0x4EE017`、`0x46DB00`）へ渡し、MODB は `0x46DB98` で `fld [ebp-8]`→`fstp [ebx+0xc]` する [確定(命令)]。

---

## 2. WTHR / CLMT の実行時経路と天候遷移規則

### 2.1 天候マネージャと入口

- シングルトンは `0x542EA0` が `0xB365C4` に 0x104B を確保して `0x540FD0` を呼ぶ。vtable は `0xA56E14`（Sky）。フィールドは `+0xC` 気候（TESClimate*）、`+0x10` 現在天候（TESWeather*）、`+0x14` 前回天候、`+0x18` 次候補、`+0x1C` 強制オーバーライド、`+0xD0` 現在ゲーム時間、`+0xD4` 前回変更時刻、`+0xD8` 遷移進捗（0..1、>1 で完了）、`+0xFC` フラグ（bit0/bit3/bit4 等）、`+0x100`、`+0x104` 等 [確定(命令)]。
- 気候設定 `0x543200(param2=climate, param3=force)` は `param2==0` のとき `0x46B250(0x15F)` で **DefaultClimate 0x0000015F** を引く。設定すると `0x540380`（天候状態リセット）を呼び、`+0x24` の Stars に CLMT MODL、`+0x28` の Atmosphere に CLMT FNAM/GNAM、`+0x30/+0x34` に TNAM[5] bit7/bit6 の Masser/Secunda を適用する [確定(命令)] [確定(データ)]。
- 気候の呼出元: セル変更 `0x6676AE`（`0x4CAF90` / `0x4C9820` 経由）、スクリプト `ReloadCurrentClimate` `0x507A30`→`0x543200`、初期化 `0x44CD49` [確定(命令)]。
- スクリプト天候: `SetWeather` `0x507AE0` は `0x4FAE80` で引数を解釈後、`0x542EA0` の結果へ `param3!=0` なら `+0x1C`（強制）を書く（`0x507B44`）、`param3==0` なら `+0x18`（候補）と書いて `[player+0x6E8]=0`（`0x507B4C`）。`ForceWeather` `0x500D90` は `0x542260(weather, flag)` を呼び、`+0x10=weather`、flag なら `+0x1C=weather, +0x18=0`、非 flag なら `+0x18=weather, +0x1C=0`、`+0x14=0`、`+0xFC` bit3 クリア、`+0xF4=0`、`+0xD8=1`、`+0xD4=+0xD0`、`+0xFC` bit0=0/bit1=1 を設定する [確定(命令)]。
- `ReleaseWeatherOverride` `0x507B90` は `[0x542EA0()+0x1C]=0` のみ [確定(命令)]。

### 2.2 確率・地域・時間・オーバーライド（`0x5422F0`）[確定(命令)]

1. **確率抽選**: 気候の WLST は `0x4EECE0` が全要素の `chance` を合計し、合計が 0 なら 0 を返す。`0x47DF80(0)`（rand）の戻り値を合計で割った余り `roll = rand() % sum` を累積区間 `[lower, upper]` と比較し、該当 node の WTHR* を返す。返り値 0 のときは `0x5422F0` が `0x46B250(0x15E)` の **DefaultWeather 0x0000015E** を `+0x18` に入れる [確定(命令)] [確定(データ)]。
2. **地域抽選**: `0x5422F0` は `[0xB33A98+0xBC]`（DataHandler のリンクリスト）を回り、各要素に `0x4A2E90` を呼ぶ。`0x4A2E90` は要素の `+0x18` が非 0 なら `0x4A4460(3)`→`0x9832E6` で得たオブジェクトの `+8` リストを `0x4EECE0` で重み付き抽選し、要素の `+0x24` に保存する [確定(命令)] [部分確定(地域天候データ+8 の素性は命令上 0x4A4460(3)+0x8 の重み付きリスト)]。
3. **選択間隔（時間）**: `+0xD0` は `0x402BD0` で得た現在ゲーム時間、`+0xD4` は天候変更時の時刻。`0x5422F0` は 24 時間ラップ補正付きの差分 `(24 or 0)+d0-d4` と、気候 TNAM[4] volatility から計算した閾値
   `threshold = 1.0 + (255 - volatility) * 22.0 * (1/255)`
   を比較する（`0x2F928` double = 1.0、`0xA3F398` double = 1/255）。閾値は volatility 0..255 で 1..23 ゲーム時間。既存候補 `+0x18` があり、遷移中（`+0x14 != 0`）でなく、経過が閾値を超えたときに再抽選する分岐（`0x542302..0x542370`、逆コンパイル `FUN_005422f0`） [確定(命令)]。
4. **望ましい天候の優先**: 抽選後、`+0x1C`（強制オーバーライド）が非 0 ならそれを優先し、`+0x1C==0` のときは `+0x18` を使う。ただしプレイヤー `[0xB333C4]+0x6E8` が非 0 かつその `+0x24` が非 0 で `+0xDC != 2` のときはその値で上書きする（`0x5423D2..0x54242B`） [確定(命令)] [部分確定: `+0x6E8` の差すセル/地域オブジェクトの素性]。
5. **遷移開始**: 望ましい天候が `+0x10` と異なると、既存遷移がなく通常なら `+0x14=+0x10`（前回）として `+0x10=新`。フラグ bit4 が立っていれば前回 0（スナップ）にして `0x53D6C0` を呼ぶ。ゲームがポーズ中でなければ `+0xD4=+0xD0`、`0x540850` を呼び、フラグ bit0 を立てる（`0x542430..0x542487`）。同一天候・候補 0 なら bit0 をクリアして戻る [確定(命令)]。
6. **遷移進捗**: `+0x10==0` なら 0。`+0x14==0` なら 1 固定。そうでなければ `deltaHours / (fWeatherTransMin + (fWeatherTransMax - fWeatherTransMin) * transDelta/255)`。`fWeatherTransMin=0.01`（`0xB36630`）、`fWeatherTransMax=0.99`（`0xB36628`）、`transDelta` は現在 WTHR の `+0x4B`（DATA[3]）。フラグ bit3 が立っていると `progress = f4 + (progress - f4) * (fWeatherTransAccel + 1.0)`（`fWeatherTransAccel=4.0` `0xB36638`、`f4=+0xF4`）。進捗が 1.0 を超えたら bit3 を落とし `+0xD8=1.0`、`+0x14=0`、`+0xF4=0` で遷移完了 [確定(命令)]。
7. **CLMT TNAM の時間・月齢利用**: `0x53FC10` は TNAM[0]（sunriseBegin）を `/60` して sunrise 系時刻に、`0x53FC90` は TNAM[3]（sunsetEnd）を `/60` して sunset 系時刻に使う（`_DAT_00a3f3a0` は 60）。`0x53C5E0` は TNAM[5] の下位 6 bit を `(day % (low6*8)) / low6` の 0..7 月齢に使う。`0x543200` は TNAM[5] bit7 で Masser、bit6 で Secunda を生成する。TNAM[1]/[2] の実行時消費は本走査では未発見 [確定(命令)] [未確定: TNAM[1]/[2]]。
8. **app の `ClimateData::moons` コメント差分**: app ヘッダは「0x01 Masser / 0x02 Secunda」と書くが、EXE は bit7(0x80)/bit6(0x40) を Masser/Secunda に、下位 6 bit を月齢周期に使う。実 ESM の TamrielClimate は TNAM[5]=0xC3 で両 bit が立つ [確定(命令)] [確定(データ)] [確定(ソース)]。

### 2.3 毎フレームのティック `0x542F20`

`0x542F20` はポーズ/ロード状態のガード後、`0x402BD0` でゲーム時刻を `+0xD0` に保存し、`0x5422F0`（天候選択・遷移）→ `0x5418F0` → `0x541DD0`（NAM0 色・フォグ）→ `0x53FF90`（windSpeed と風向）→ `0x542590`（天候音と雷）→ 各 Sky サブオブジェクトの vtable+0xC 更新（`+0x20`, `+0x24`, `+0x2C`, `+0x28`, `+0x30`, `+0x34`）→ `0x53F4C0`（降水）→ `0x498060` を呼ぶ。状態が 2/3 のときは月齢変化 `0x53C5E0` で Masser/Secunda の visible を切り替える [確定(命令)]。

---

## 3. 空・雲・降水・水の描画データ対応

### 3.1 EXE 側のデータ→段（到達範囲）

```text
段               担当アドレス                         読むデータ（WTHR/CLMT）                         出力/備考
---------------  ------------------------------------  ----------------------------------------------  ------------------------------------------------------------
天候選択・遷移    0x5422F0, 0x542F20, 0x4EECE0          CLMT WLST/WLIST(+0x30) chance, TNAM[4]          +0x10/+0x14/+0x18/+0x1C と +0xD8 進捗。DefaultWeather 0x15E
気候適用          0x543200, 0x5437C0, 0x543BB0          CLMT 全 subrecord、WTHR 参照                    0x540380 リセット、Sun/Stars/Moons/雲/降水の再構築
空色（NAM0）      0x541DD0 → 0x5400E0                  NAM0 10 fields × 4 slot（BGRA）、現在/前回天候、  時間帯（TNAM[0]/[3] と 0x499180/0x4991C0）、遷移進捗 +0xD8 で
                                                        遷移進捗 +0xD8                                  加重合成。結果を manager +0x3C+field*0xC の 3 float に格納。
                                                                                                        フラッシュ加算時は [weather+0x54..0x56] lightningColor/255 で上限クランプ
空の明るさ・霧    0x540850, 0x53FF90, 0x541DD0         HNAM 14 float のうち 12(+0x110..+0x144)、        0x540850 はグローバル 0xB431E8..0xB43220 等へ。0x541DD0 は WTHR FNAM
                                                         WTHR FNAM(+0x58..+0x64)                         4 float（day/night near/far）を現在/前回で補間。0x53FF90 は DATA[0]
                                                                                                        windSpeed(+0x48) を global 0xB2C670 等へ
太陽/グレア       0x543200, 0x542D30, 0x544160,          CLMT FNAM(+0x38 TESTexture) / GNAM(+0x44)、      0x53B3F0 が Meshes\Sky\Atmosphere.nif をロードし +0x28 へ。GNAM が
                  0x53B3F0, 0x542E40/70                 Sky\Sun.dds / Sky\SunGlare.dds 等                  "Sky\SunGlare.dds" かつ b43070==0 なら Textures\Sky\SunGlareNonHDR.dds
                                                                                                        へ差し替え。0x542E40/70 はノード可視 bit 0x20 を切替
星                 0x543200→0x544780, 0x7B8940             CLMT MODL(+0x18 TESModel)                       0x544780 が "%s%s%s"(0xA2F88C) と "Meshes"(0xA3CA70) でパス結合。
                                                                                                        Sky\Stars.nif / Sky\SEStars.NIF を +0x24 へロード
月（Masser/Secunda） 0x543200→0x53D260, 0x543510, 0x53C5E0  CLMT TNAM[5] bit7/bit6、下位 6bit、           0x53D260 が "\Textures\Sky\%s_%s.dds" ×7（one_wax..full）で月相テクスチャを作る。
                                                            現在日（0x402C00）                              0x543510 が Textures\Sky\MoonShadow.dds を各月へ設定。0x53C5E0 が月齢 0..7
雲                 0x543510, 0x53BDB0,                     WTHR DNAM(+0x18 TESTexture) / CNAM(+0x24 TESTexture)、  0x543510 は現在天候の 2 個の TESTexture (+0x18,+0x24) を vtable+0x14 で
                  0x543BB0                                雲 2 層                                        パス化し、0x53BDB0 がロードした Meshes\Sky\Clouds.nif の 2 層 (+0x2C の
                                                                                                        各スロット) へ適用。0x543BB0 の状態遷移 0/1/4→2/3 で呼ばれる
降水              0x53F4C0, 0x53F1F0, 0x543BB0            WTHR MODL(+0x30 TESModel)、DATA[6]/[7]         0x53F4C0 は前回/現在天候の +0x30 からモデルパスを取得（0x53F1F0 で
                                                        (+0x4E/+0x4F フェード)                          ロード/差替え）。Sky\Snow.NIF を 0xA56DE0 で直接比較。"Last Precip Root"
                                                                                                        (0xA56DF0) にアタッチ。フェードは precipBeginFadeIn/EndFadeOut の 1/255 式
天候音・雷         0x5403D0, 0x542590, 0x5400E0/0x540600    WTHR SNAM(+0x108 リスト)、DATA[8]/[9]/[10]      0x5403D0 が SNAM の sound formID/type を音源化。0x542590 が雷の発火
                                                        (+0x50/+0x51/+0x52 と +0x53 の一部)、           （GetTickCount +0x1E と rand%(thunderFrequency*count)）、
                                                        lightningColor(+0x54..+0x56)                     遷移中フェードを計算。lightningColor は 0x5400E0 のフラッシュ上限
水                0x4ED6A0/0x4EDE40/0x4EDDA0/0x44AC20   WATR（下記 3.2）                               WaterShader 実装（HLSL: water\2_ab\p\water.p.hlsl 等）へは
                                                                                                        3 段以上先。到達範囲のみ記載、以下 [未確定]
```

- NAM0 の 10 field は `0x541DD0` の `iVar12=0..9` ループで `weather+0x68 + (slot + field*4)*4` を読み、時間帯 slot と前回天候の slot を遷移進捗で混合し、`0x5400E0(dest, color4, flashFactor)` を 10 回呼ぶ。`0x5400E0` は各チャンネルを `* 1/255` した加重和を `+flashFactor` した後、`weather+0x54/+0x55/+0x56`（lightningColor）の 1/255 倍で上限クランプする [確定(命令)]。
- `0x540850` は現在天候 `+0x110..+0x144` の HNAM 12 float を INI/既定値（`0xB06DF4` 等）でクランプし、遷移進捗に応じて前回天候と補間して `0xB2C73C/40`, `0xB431F8`, `0xB431E8..0xB43220`, `0xB42F4C`, `0xB42EA8`, `0xB42F44` 等へ書く。HNAM の 14 float の番号別意味（どの float が雲速度・太陽グレア等か）は本走査では未確定 [部分確定] [未確定]。
- `0x543510` の雲 2 層ループは `((field*3 + 6)*4)` でオフセットを計算し、`weather+0x18`（DNAM, TESTexture）と `weather+0x24`（CNAM, TESTexture）を読む。`%s%s`（`0xA2F884`）でパスを生成し、`0x402E30`→`0x453?` 検索で `Meshes\Sky\Clouds.nif` の 2 層ノードへ設定する [確定(命令)]。
- `0x53F4C0` は現在/前回天候の `+0x30` TESModel のパスを `vtable+0x14` で取得し、`precipBeginFadeIn`（DATA[6], +0x4E）と `precipEndFadeOut`（DATA[7], +0x4F）からフェード係数を計算する。`0x53F1F0` がモデルを差替え、`Sky\Snow.NIF` の場合だけ特別比較を行う [確定(命令)] [部分確定: パス先頭に Meshes\ を補う処理そのものは各ローダの文字列検索経由]。
- 月齢テクスチャ 7 種は `0x53D260` の `\Textures\Sky\%s_%s.dds`（`0xA56D58`）と接尾辞 `one_wan`, `one_wax`, `half_wan`, `half_wax`, `three_wan`, `three_wax`, `full`（`0xA56D70..0xA56D18`）で生成される。`0x543510` が `Textures\Sky\MoonShadow.dds`（`0xA56CD8`）を設定する [確定(命令)]。
- `0x5403D0` は WTHR SNAM リスト `+0x108` を歩き、ノードの `[0]` sound formID と `[1]` type から音源を作る。`0x542590` は天候遷移に伴う音の差替え・停止と雷のスケジュール（状態 3 で `GetTickCount()+0x1E` と `rand % (thunderFrequency * count)`）を行う [確定(命令)] [部分確定: 雷の具体的な音選択と lightningColor の最終シェーダ渡し]。

### 3.2 水（WATR）のデータ→段と停止条件

- WATR loader `0x4ED6A0`（vtable slot7）は、EDID、DATA（size==0x64 で 100B を +0x3C へ）、ANAM（1B→+0x2C）、FNAM（1B→+0x2D）、MNAM（zstring→+0x30 NiString）、SNAM（4B→+0x38）、TNAM（`0x4700E0` で TESTexture +0x20）、GNAM（12B→+0xA0）を読む。DATA 100B のうちバイト 100..101 の Damage は EXE のこの loader では読まない（app は 102B 時に dataDamage を読む） [確定(命令)] [確定(ソース)]。
- DefaultWater（formID `0x00000018`）は `0x44AC20` 内で `0x4EDE40` により生成され、EDID "DefaultWater" と TNAM 既定パス `Water\water00.dds`（`0xA38280`）を `0x4EDDA0` で設定する（`0x44AE86..0x44AF0E`） [確定(命令)] [確定(データ)]。
- コンソール `ModWaterShader` 等は opcode 表の impl `0x50D8E0` ほか（`tmp/re/b03_flaga_meaning.md` 既存確定）であり、WATR フィールドを書き換える経路は既存 `s73_watr_dlc.md` の整理を維持する。
- **水の描画経路**: EXE の WaterShader 系クラスは vtable `WaterShader=0xA9170C`, `WaterShaderDisplacement=0xA9193C`, `WaterShaderHeightMap=0xA91B74`, `WaterShaderProperty=0xA956EC`（`v129` / `s80_render_pipeline.md` と PE 実読で一致）。HLSL/コンパイル済みシェーダ名は `water\2_ab\p\water.p.hlsl`（0xA918CC）、`water\2_ab\v\water.v.hlsl`（0xA91910）、`water\2_0\p\water.p.hlsl`（0xA918B0）、`WATER000.vso`/`WATER001.vso`、`WATERDISPLACE%03i.pso/vso`、`water\2_ab\p\displace.p.hlsl`（0xA91AE4）、`water\2_ab\v\displace.v.hlsl`（0xA91B2C）、`water\2_ab\p\waterhmap.p.hlsl`（0xA91CBC）が PE に存在する [確定(データ)] [部分確定: 0x7DD1E0 系クラスがこれらを保持するクラス初期化経路であることは v129 の vtable 表と一致]。
- **停止条件該当（水シェーダ経路が 3 段以上先）**: WATR（DATA/ANAM/TNAM/GNAM）→ シーン水メッシュ/WaterShaderProperty → シェーダ定数、の対応は 0x4ED6A0 のローダと WaterShader クラス一群の間の実引数結合を追う必要があり、3 段以上の実行時経路になるため本タスクでは打ち切った。WATR の各 DATA float がどの uniform に落ちるか、TNAM テクスチャの sampler 名、reflection/refraction/displacement のパス順は **[未確定]**。`0x49DD00` は水面テクスチャ名に `%s00.DDS` を組み立てる処理を含み、`0x49CD10` 付近で `WaterRoot` ノードを生成するが、WATR の TNAM/色/opacity/シェーダ float との結線は確認できていない [未確定]。

---

## 4. 現行 app/ の sky / water 実装との対応（コードは読取のみ）

```text
項目                         EXE/正典                                          現行 app（根拠行）                                             対応判定
---------------------------  ------------------------------------------------  --------------------------------------------------------------  ------------------------
WTHR デコード                EDID/CNAM/DNAM/NAM0/FNAM/HNAM/DATA/SNAM/MODL/MODB  ESMFile::decodeWeather (esm_reader.cpp:3628..)                 実装: EDID/CNAM/DNAM/NAM0/FNAM/HNAM/DATA/SNAM。
                                                                                WeatherData (esm_reader.h:1813..)                             未実装: MODL/MODB は WeatherData に無い
CLMT デコード                EDID/WLST/FNAM/GNAM/MODL/MODB(無視)/TNAM           ESMFile::decodeClimate (esm_reader.cpp:2046..)                 実装: EDID/WLST/TNAM。未実装: FNAM/GNAM/MODL
                                                                                ClimateData (esm_reader.h:911..)                               （MODB はエンジンも読まない。moons コメントは bit 0x01/0x02 で EXE と不一致）
天候プリセット読込           WTHR は 0x541DD0 等で全 NAM0/HNAM/FNAM/DATA を消費   SkyWeatherSystem::loadFromESM (sky_weather_system.h:335..)    部分対応。NAM0 の SKY_UPPER/FOG/CLOUDS_UPPER の
                                                                                renderer.cpp:4458 が getAllWeathers() のみ渡す               3 フィールド、FNAM fogDayFar、DATA windSpeed のみ。
                                                                                classifyWeather (sky_weather_system.h:766..) は               残り 7 NAM0、HNAM、DATA 残、DNAM/CNAM、MODL/MODB、SNAM 未使用。
                                                                                editorID 部分一致で 8 バケット分類                  CLMT は実行時未使用（getAllClimates 呼出なし）
天候遷移                     CLMT WLST chance 乱択 + 1..23h 閾値 +              SkyWeatherSystem::update (sky_weather_system.h:168..),         方式差。現行は setWeather() の transitionTime（既定30秒）で
                              transDelta 速度 + 現行/前回/強制/地域優先           setWeather (211..), interpolateWeather (618..)                  線形補間する合成タイマーのみ。確率・時間帯・CLMT・override なし
空色と時間帯                 NAM0 10色×4slot + 現在/前回 + TNAM[0]/[3] 時刻     updateSkyFromTimeOfDay (sky_weather_system.h:579..)             3 フィールド×4 スロットを 6/12/18/0 時のテント重みで補間。
                                                                                SkyTimeSet (sky_weather_system.h:110..)                        NAM0 残 7 フィールド・TNAM 時刻境界は未使用
空シェーダ                   HNAM 12 float / NAM0 色 → sky シェーダ・照明          generateSkyShader (sky_weather_system.h:408..),                 簡易。uZenithColor/uHorizonColor/uSunDir/uSunColor/uSunIntensity/uTime のみ。
                                                                                renderSkyDome (renderer.cpp:7492..)                            雲・降水・星・月・雷・天候音は無し
雲・降水・天候音             0x543510 (DNAM/CNAM), 0x53F4C0 (MODL),              app 内に雲/降水/雷/天候音の描画・再生経路は無し               未実装
                             0x5403D0/0x542590 (SNAM/雷)                         （SkyWeatherSystem は雲カバー率と色を保持するが描画しない）
water クラス                WATR loader 0x4ED6A0 + WaterShader 群               engine/water_renderer.h は定義のみでどこからも未参照            未使用（dead header）
水デコード                   TNAM/ANAM/FNAM/MNAM/SNAM/DATA/GNAM                 ESMFile::decodeWater (esm_reader.cpp:3532..)                    実装: 全 subrecord（DATA 色・opacity・GNAM・dataDamage 含む）
                                                                                WaterData (esm_reader.h:1753..)
水描画                       WATR DATA/ANAM/TNAM/GNAM → WaterShader             Renderer::renderWater (renderer.cpp:7103..)                    部分対応。XCLW の exterior セル平面のみ。deepColor / opacity /
                                                                                waterFragmentSrc (renderer.cpp:7070..)                           reflectionColor + SkyWeather の sun/ambient/fog を使用。
                                                                                renderer.cpp:4535..4561 が XCLW/XCWT を worldCell へ転送          TNAM texturePath、shallowColor、FNAM flags、MNAM materialID、
                                                                                                                                               GNAM relatedWaterFormIDs、DATA shaderFloats、dataDamage は未使用。
                                                                                                                                               屋内水・水中・反射/屈折・波/ディスプレイスメント無し
```

- app の sky/water テスト: `weather_transition_tests.cpp` は合成プリセットの 30 秒線形補間・時刻・コンソール名を pin し、ESM 実データの WTHR/CLMT フィールドは `esm_layout_tests.cpp` / `esm_behavior_tests.cpp` が件数・一部値だけを pin する。CLMT 実行時遷移のテストは無い [確定(ソース)]。
- app の water 平面は `renderer.cpp:6406` で terrain 後・DistantLod/SkyDome 前に描かれ、`glEnable(GL_BLEND)` で 1 セル 1 枚の 4 頂点平面、depth write は有効。`renderWater` は `isPlayerIndoors()` で即 return し、`hasWater && hasTerrain` の exterior セルのみ描く [確定(ソース)]。

---

## 5. 未確定と停止条件

- **未確定**:
  - WTHR HNAM 14 float の番号別意味と、`0x540850` が書く各グローバルがどのシェーダ定数へ渡るか（`0xB431E8..0xB43220` 等の最終参照先の一部は既存 `v159` 等で個別報告あり、本タスクでは全対応未確定）。
  - WTHR DATA[1]/[2] cloudSpeedLower/Upper、DATA[4]/[5] sunGlare/sunDamage、DATA[11] flags の実行時消費者（本走査の天候コード範囲では未発見。未使用とは断定しない）。
  - 天候音 SNAM の type 値ごとの意味と、雷音の選択対応。
  - CLMT TNAM[1]/[2]（sunriseEnd/sunsetBegin）の実行時読み手（`0x53FC10` は TNAM[0]、`0x53FC90` は TNAM[3] のみ読む）。
  - `0x5422F0` のプレイヤー `[+0x6E8]+0x24` が指すセル/地域オブジェクトの正確な型と、地域天候 `0x4A2E90` がどのスロット経由で `+0x18` / `+0x1C` に合流するか。
  - 水: WATR DATA/ANAM/TNAM から WaterShader/WaterShaderProperty への実引数束縛、uniform 名、反射/屈折/ディスプレイスメントのパス順（停止条件該当）。
- **停止条件**: 「水のシェーダ経路が 3 段以上先」に該当したため、水の WATR→シェーダ定数束縛は到達範囲（WATR loader 0x4ED6A0、DefaultWater 0x44AC20、WaterShader クラス/HLSL 文字列、app の平面描画）で止め、推測で埋めていない。確率テーブルは静的走査可能（WLST 8B 配列と chance 合計、`0x4EECE0`）で停止条件にも該当しない。app 対応は上表のとおり差分を明記した。
- **read-only**: `app/`・`rust/` の編集なし、commit なし。
