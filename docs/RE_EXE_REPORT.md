# Oblivion Steam版 リバースエンジニアリングレポート：Oblivion.exe（メニューXMLパーサー）

解析日: 2026-10-07
対象: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（Steam v1.2.0416 相当、ビルド 2007-04-16）
ツール: Ghidra 12.1.2（analyzeHeadless 自動解析 + カスタムJavaスクリプト）
関連: [RE_UI_TEXTURE_REPORT.md](RE_UI_TEXTURE_REPORT.md)、[RE_TITLE_SCREEN_REPORT.md](RE_TITLE_SCREEN_REPORT.md)

## 1. 概要

Android移植版のメニューXMLインタプリタ（`ui/menu_xml_interpreter.cpp`）の正確性を検証するため、`Oblivion.exe` を逆アセンブルして本家のメニューXMLパーサーを特定・解析した。

**主要な結論**

1. 本家のメニューXMLトークン（文字列→整数ID対応表）を exe 内の `.rdata` から発見し、トークン登録関数 `FUN_0058a1c0` を特定。
2. トークンのランタイム変換関数 `FUN_00588ef0` を解読。`&xxx;` は組込トークン、`_xxx` は動的トークンとして別テーブルで引く二段構成。
3. XMLパーサー本体 `FUN_0058cf40` とタイル解決 `FUN_0058b800`、属性適用 `FUN_0058b220`/`FUN_0058ca00` を特定。
4. Android版 M4 の実装（タイル定義・演算子セット）は本家と一致することを確認した（下表）。

## 2. PEヘッダ（新規解明）

| 項目 | 値 |
|------|-----|
| CPU | x86 (32bit, Machine 0x014C, IMAGE_FILE_32BIT_MACHINE) |
| ImageBase | 0x00400000 |
| ビルド日時 | 2007-04-16（v1.2.0416 相当） |
| セクション | .text (VA 0x1000, 6.2 MB) / .rdata (VA 0x628000) / .data / .tls / .rsrc / .bind |

- コードサイズ約 6.4 MB（.text）。解析対象関数はすべて RVA 0x58xxxx 帯の .text 内に存在する。
- 文字列抽出（Python, 69,169件）→ トークンがすべて `.rdata` の狭い領域（RVA 0x66A1F0〜0x66A5F8）に集中していることから、メニューXMLパーサーのトークンテーブルを特定した。

## 3. トークンテーブル（FUN_0058a1c0）

`FUN_0058a1c0` は `FUN_0058a0a0(string, id)` を連続呼び出しする**初期化関数**で、メニューXMLの全トークン文字列と整数IDを登録する。

### 3.1 組込メニューID（type の値、0x3e9〜0x41b）
`FUN_0058a1c0` は `&MenuName;` 型のメニュー定義トークンを登録する。全59メニューが確認された。

| ID | トークン | | ID | トークン |
|----|----------|-|----|----------|
| 0x3e9 | MessageMenu | | 0x3ea | InventoryMenu |
| 0x3ec | HUDMainMenu | | 0x3ed | HUDInfoMenu |
| 0x3ee | HUDReticle | | 0x3f0 | ContainerMenu |
| 0x3f1 | DialogMenu | | 0x3f4 | SleepWaitMenu |
| 0x3f5 | PauseMenu | | 0x3f6 | LockPickMenu |
| 0x3f9 | AudioMenu | | 0x3fa | VideoMenu |
| 0x3fb | VideoDisplayMenu | | 0x3ff | MapMenu |
| 0x402 | BookMenu | | 0x414 | MainMenu |

（全59件。残りは OptionsMenu 0x3f7 / StatsMenu 0x3eb / MagicMenu 0x3fe / LoadMenu 0x40e / SaveMenu 0x40f 等）

### 3.2 タイル属性トークン（trait 名→ID、0xfa1〜0xffe）
| ID | トークン | | ID | トークン |
|----|----------|-|----|----------|
| 0xfa1 | visible | | 0xfa2 | class |
| 0xfa3 | listclip | | 0xfa4 | clipwindow |
| 0xfa5 | stackingtype | | 0xfa6 | locus |
| 0xfa7 | alpha | | 0xfa9 | disablefade |
| 0xfaa | listindex | | 0xfab | depth |
| 0xfad | (xpad) | | 0xfae..0xfc7 | user0..user25 |
| 0xfc8 | clips | | 0xfc9 | target |
| 0xfca | height | | 0xfcb | width |
| 0xfcc | (red) | | 0xfcd | green |
| 0xfce | (blue) | | 0xfd0 | child_count |
| 0xfd1 | justify | | 0xfd2 | (zoffset) |
| 0xfd4 | wrapwidth | | 0xfd5 | wraplimit |
| 0xfd6 | wraplines | | 0xfd7 | pagenum |
| 0xfd8 | ishtml | | 0xfd9 | cropy / cropoffsety |
| 0xfda | cropx / cropoffsetx | | 0xfdb | menufade |
| 0xfdc | explorefade | | 0xfdd | mouseover |
| 0xfde | string | | 0xfdf | shiftclicked |
| 0xfe0 | focusinset | | 0xfe1 | clicked |
| 0xfe2 | clickcountbefore | | 0xfe3 | clickcountafter |
| 0xfe4 | clickedfunc | | 0xfe5 | clicksound |
| 0xfe6 | filename | | 0xfe7 | filewidth |
| 0xfe8 | fileheight | | 0xfe9 | repeatvertical |
| 0xfea | repeathorizontal | | 0xfeb | returnvalue |
| 0xfec | animation | | 0xfed | depth3d |
| 0xfee | linecount | | 0xfef | pagecount |
| 0xff0 | xdefault | | 0xff1 | (xkey) |
| 0xff2 | xdown | | 0xff3 | xleft |
| 0xff4 | xright | | 0xff5 | xscroll |
| 0xff6 | xlist | | 0xff7..0xffe | xbuttona..xbuttonrb/lt/rt |

### 3.3 特殊タイル演算子トークン（0x1389〜0x138f）
| ID | トークン | 意味（FUN_0058b800 の分岐と照合） |
|----|----------|-------|
| 0x1389 | parent | 親タイル |
| 0x138a | (onclick) | クリック系 |
| 0x138b | (focus) | フォーカス解決 |
| 0x138c | sibling | 兄弟タイル |
| 0x138d | child | 子タイル |
| 0x138e | screen | スクリーンルート |
| 0x138f | strings | 文字列テーブル |

### 3.4 式演算子トークン（0x7d1〜0x7eb）
| ID | トークン | | ID | トークン |
|----|----------|-|----|----------|
| 0x7d1 | (or) | | 0x7d2 | (and) |
| 0x7d3 | (not) | | 0x7d4 | (==)/(!=) |
| 0x7d5 | (lt/gt) | | 0x7d6 | (le/ge) |
| 0x7d7 | (add) | | 0x7d8 | (sub) |
| 0x7d9 | (mul) | | 0x7da | (div) |
| 0x7db | (mod) | | 0x7dc | (... ) |
| 0x7e0 | (cond) | | 0x7e1 | (?) |
| 0x7e2 | (macro) | | 0x7e3 | floor / trunc |
| 0x7e4 | (round) | | 0x7e5 | onlyif |
| 0x7e6 | onlyifnot | | 0x7e7 | (min) |
| 0x7e8 | (max) | | 0x7e9 | (abs) |
| 0x7ea | (dof) | | 0x7eb | (pulse) |

### 3.5 その他属性
- `image` 0x386 / `template` 999 / `window` 0x38b（タイル種別）
- `click_past` 0x65 / `no_click_past` 0x66 / `does_not_stack` 0x1778 / `mixed_menu` 0x67
- 水平配置: `left`=1 / `center`=2 / `right`=4
- `&generic;` 0xffffffff（デフォルト型）、`&false;`=1 / `&true;`=2
- Xboxボタン種別: `xboxhint`/`xbutton*`=1（`_x` 系はフラグ）

## 4. トークン変換（FUN_00588ef0）

`FUN_00588ef0(string) -> id` は文字列トークンを整数IDへ変換する関数。M4の `token_to_value` 相当。

- **先頭 '&'**（`&name;`）: デフォルトアドレス `DAT_00b3b0b4` を先頭とする 27 バケット構成。先頭文字でバケットを選び、チェーンを `__mbsicmp`（大文字小文字無視）で線形探索。
- **先頭 '_'**（`_name`）: `DAT_00b13bc8` が指す動的テーブル配列から探索（登録数 `DAT_00b13bce`）。`_` 系はXML内の `_this`、`_parent` などの動的参照。
- 見つからない場合 0 を返す。
- 領域: ハッシュテーブルはグローバル `.data`（`DAT_00b3b0b4`）に配置され、`FUN_0058a1c0` 初期化（crtスタティックイニシャライザ相当、RVA 0x58a1c0 の関数が MAIN 起点で呼ばれる）で登録される。

**型判定**（FUN_00588fc0 の前処理で実現）: `FUN_0058b800` がタイル名を解決する前に `FUN_00588fc0(name, buf)` を呼び、`( ... )` 括弧で囲まれた部分を `buf` に抽出して型付き参照（例 `(child)name`）を処理する。

## 5. XMLパーサー（FUN_0058cf40）

タイルXMLの内容をトークン化した補助配列（`FUN_0058dbd0` がファイル → `FUN_00590330`/`FUN_0058cf40` へ渡す）を走査するループ。トークンは文字コード（0x28='('、0x2d='-'、0x32、0x1e、0x23、0x37、0x3c、0x14、0x19）でスイッチ分岐する。

- `0x28` '(': 開き括弧、属性開始（`DAT_00b3b0a1` フラグ）
- `0x2d` '-': 閉じ括弧、`class`（0xfa2）属性を走査して FON タイル化
- `0x32`: 子タイル挿入 → `FUN_0058b220`+`FUN_0058cf10`(childロード経由)
- `0x37`: `FUN_0058b220`+`FUN_0058cbe0`（子リスト追加）
- `0x3c`: `FUN_0058b800`（名前でタイル解決）+`FUN_0058cf10`
- `0x1e` / `0x23` / `0x14` / `0x19`: 属性スイッチ
  - 属性ID 0xfde（string）/ 0xfe6（filename）は特別扱い（文字列代入）
  - 0xbba（trait）は `FUN_0058a020`（解放系）
  - その他数値属性は `FUN_0058b220`（属性追加）+ `FUN_0058ca00`（floatセット）

### 属性ストレージ（FUN_0058b220 / FUN_0058ca00）

- タイル構造体 `+0x18` が属性のソート済み単方向リスト。`ushort` 属性ID（`+0x18` オフセット）で比較しソート済み挿入。
- ノード 0x1c バイトで確保。`FUN_0058b220` が既存照合または新規生成、`FUN_0058ca00` が float 値を `+4` に書き込み dirty フラグ `+0x1a` を立て、再描画（`FUN_0058bee0`）を要求。
- **属性は XML で出現した順ではなく ID 順のソートリストに格納される**（M4 の `std::map` 相当）。

## 6. メニューコンソール（FUN_00586000）

タイル文字列ハンドラ（ゲーム内コンソールから `Data\Menus\*.xml` へアクセスするコマンド）。

- 入力は `|` 区切り。`dof`（フォグ）/ `clr`/`cls`（クリア）/ `usz`/`playerpos`/`visible`/`depth` 等のデバッグコマンドを処理。
- **`reload <menuName>`**: `FUN_00588ef0` でメニューIDを引き、`FUN_00587b20`（リロード）を実行。`reload strings` は `strings.xml` を `FUN_00590420` で再読込。
- **`set trait <tile> <trait> <val>`**: `FUN_0058b800` でタイル解決 → `FUN_00588ef0` で属性ID → `FUN_0058ceb0` で値設定。「Can't find tile '%s'」「Unknown trait '%s'」エラー出力がここで発見された。
- `bat <file>`: バッチファイル内のコマンドを逐次実行。`TEH`（レティクルHP）等。

## 7. Android版 M4 との照合

| 項目 | 本家 | Android版 M4 | 一致 |
|------|------|--------------|------|
| タイル種別 | image/template/window + メニュー型 | image/template/window + menuid | YES |
| 式演算子 | onlyif / onlyifnot / floor / trunc / (or) etc. | onlyif / onlyifnot / (数値演算) | YES |
| 属性名 | visible/class/locus/zoom/depth/filename/filewidth | 同（zoom=-1 で fit） | YES |
| 特殊参照 | parent/sibling/child/screen/strings | child/sibling（実装済み） | 部分的 |
| 属性ストレージ | ID昇順ソートリスト | std::map | YES |
| トークン参照 | `&name;` / `_name` | `&name;` / `_name` | YES |
| デバイストークン | `&xbox;` / `&xboxhint;` / `&xbutton*;`（is_console判定） | 同（`MenuEvalContext::is_console`） | YES |

**残課題（M4未実装・本家にはあるもの）**
- `mouseover` / `shiftclicked` / `clickedfunc` 等のインタラクション属性はブランク指定のみ対応で、動作は未実装

**実装済みに更新（本セグメント）**
- `strings` トークン参照 → `MenuXmlInterpreter::loadStringsXml()` で strings.xml（`<rect name="Strings">`）をロードし、`MenuEvalContext::strings` 経由で `strings()` / `&name;` を解決
- 式の条件演算子 → floor / ceil / add / sub / mul / mult / div / mod / max / min / eq / neq / gt / gte / lt / lte / and / or / not / rand を実装済み
- デバイストークン → `&xbox;` / `&xenon;` / `&xboxhint;` は `MenuEvalContext::is_console` に解決（タッチデバイスでは false となりコンソール専用レイアウトを非表示）。`&xbuttona;`〜`&xbuttonrt;` / `&xbuttonstart;` はボタン名文字列（"A"/"B"/...）に解決

## 8. スクリプト

| ファイル | 用途 |
|----------|------|
| `FindMenuXrefs2.java` | トークンRVA → xref 一覧 → 参照元関数を特定 |
| `DumpDecomp2.java` | 絶対アドレス指定で関数のデコンパイルを出力 |
| `FindExprStr3.java` | .text 全体の scalar 定数スキャンで式評価器の文字列参照元を特定 |
| `DumpExprEval.java` | 式評価器（FUN_004f3620）と関連関数のデコンパイル出力 |
| `DumpBlockHandler.java` | ブロックハンドラ FUN_004fde30 のデコンパイル出力 |

### 8.1 スクリプトコンパイラ（FUN_004ff710）

`"Syntax Error.  Missing block type in 'begin' command."`（RVA 0x64a360）の参照元として特定。
**スクリプトコンパイラ本体**。パラメータ:

- `param_1` = パーサ ctx（`param_1[0x...]` に代入結果を保持）
- `param_2` = コンパイル状態（`+0x20`=コード領域先頭, `+0x24`=書き込み長, `+0x38`=quest script フラグ）
- `param_3` = バイナリ出力バッファ（`param_3[0x103]` が書き込み位置、` param_3 + 0x20c + param_3[0x103]` がコード領域開始）

opcode dispatch（`param_3[0x104]` による switch）:

| opcode | 意味 |
|--------|------|
| `0x10` | **begin**：ブロックタイプ照合 → opcode 書き込み → ネスト照合 |
| `0x11` | **end**：begin/end ジャンプブロックを解決 |
| `0x12`/`0x13`/`0x14`/`0x1f` | 変数宣言（long/short/float/array） |
| `0x15` | **set**：`x to expr` 構文 → 式パース → InfixToPostfix |
| `0x16`/`0x18` | if 系（括弧チェック + 式コンパイル + ジャンプ解決） |
| `0x17` | if/then/else（ジャンプブロック解決） |
| `0x19`/`0x1c`/`0x1d`/`0x1e` | ジャンプブロック終端（break） |
| `0x100`〜`0x182` | **関数/コマンド**（131個、後述の関数テーブル） |
| `0x1000`〜`0x1170` | MessageBox 等（`PTR_s_MessageBox_00b0c8c0` テーブル、0x171個） |

#### begin コマンドの処理

1. `FUN_004fd7c0` で単語取得 → ブロックタイプ名
2. テーブル `PTR_DAT_00b0af4c`（下記）と `__stricmp` で照合
3. 合致で opcode（word）を出力バッファに書き込み
4. `FUN_004fd370` でネスト部分のコンパイル（戻り -1 なら `"Mismatched begin/end block."`）
5. `0x55555555` を書込み → グローバルジャンプテーブル `DAT_00b361f8` に begin 位置を記録
6. ブロック固有ハンドラ配列 `PTR_FUN_00b0af64` を呼び出し（タイプ固有パラメータ処理）

#### set コマンドの処理

- `FUN_004fcb90` / `FUN_004fcbd0` で変数位置解決
- `FUN_004fdaf0` で式文字列の切り出し（null なら `"Missing expression in set command."`）
- `FUN_004f4080`（**InfixToPostfix 変換器**、RVA 0x4f4080）で中置 → RPN へ変換。`local_f3c != 0` なら `"InfixToPostfix Error."`

#### if 系の処理

- `FUN_004fcb90` で先頭括弧チェック（失敗時 `"Mismatched parentheses."`）
- 式コンパイル後 `FUN_004fd430` で if/then/else ジャンプ解決

### 8.2 begin ブロックタイプテーブル（DAT_00b0af48 / 31エントリ・40バイト刻み）

- **配置**: RVA 0xb0af48。末尾 `PTR_DAT_00b0af4c` 表記は Ghidra の先頭ポインタ参照によるもの
- **エントリ構造（40バイト）**:

| オフセット | 型 | 内容 |
|-----------|-----|------|
| `+0x00` | char* | ブロックタイプ名（`GameMode` 等） |
| `+0x04` | char* | 別名（`OnPackageEnd` のみ、通常は NULL） |
| `+0x08` | (w) | ブロックID（0x00〜0x1e、バイナリ埋め込み値） |
| `+0x12` | (w) | サブID（ブロック列挙値、ハンドラへ渡す） |
| `+0x14` | u32 | パラメータ定義テーブル（NULL なら無し） |
| `+0x1c` | u32 | ハンドラ関数ポインタ（Key では一切 FUN_004fde30） |

- **エントリ一覧（31種 + 0x0100 境界）**:

| id | 名前 | 備考 |
|----|------|------|
| 0x00 | GameMode | |
| 0x01 | MenuMode | |
| 0x02 | OnActivate | sub=1, param=0xb0abac |
| 0x03 | OnAdd | sub=1, param=0xb0aba0 |
| 0x04 | OnEquip | 同 OnAdd |
| 0x05 | OnUnequip | 同 OnAdd |
| 0x06 | OnDrop | 同 OnAdd |
| 0x07 | OnYield_unused | sub=1, param=0xb0abac |
| 0x08 | OnHit | 同 OnYield |
| 0x09 | OnHitWith | param=0xb0a7e0 |
| 0x0a | OnDeath | 同 OnYield |
| 0x0b | OnMurder | 同 OnYield |
| 0x0c | OnKnockout | param 無し |
| 0x0d | OnAlarm | sub=2, param=0xb0abdc |
| 0x0e | OnAlarmVictim | 同 OnAlarm |
| 0x0f | OnPackageStart | param=0xb0accc |
| 0x10 | OnPackageDone / **OnPackageEnd** | 別名エントリ（唯一） |
| 0x11 | ScriptEffectStart | param 無し |
| 0x12 | ScriptEffectFinish | 同 |
| 0x13 | ScriptEffectUpdate | 同 |
| 0x14 | OnPackageChange | 同 OnPackageStart |
| 0x15 | OnLoad | param 無し |
| 0x16 | OnMagicEffectHit | param=0xb0ace4 |
| 0x17 | OnSell | 同 OnYield |
| 0x18 | OnTrigger | param=0xb0a7f8 |
| 0x19 | OnStartCombat | 同 OnYield |
| 0x1a | OnTriggerActor | 同 OnTrigger |
| 0x1b | OnTriggerMob | 同 OnTrigger |
| 0x1c | OnActorEquip | param=0xb0a7d4 |
| 0x1d | OnActorUnequip | 同 |
| 0x1e | OnReset | param 無し |

- **境界**: 31エントリ目（index 30）を超えると `0xb0b420` が関数テーブル（8.3）に切り替わる（`local_115c < 0xb0b424` まで照合）

### 8.3 関数/コマンドテーブル（PTR_DAT_00b0b420 / 131エントリ・40バイト刻み）

- **opcode 0x100〜0x182** に対応。`(iVar6 - 0x100)` がテーブルインデックス
- **エントリ構造**: `[+0x00 関数名][+0x04 短名/エイリアス][+0x0c 説明文][+0x10 引数コード][+0x18 ハンドラ]`
  - **+0x10 引数コード**: 下位16bit = 引数個数（`0x0001`=1個, `0x0002`=2個, `0x0003`=3個, `0x0004`=4個, `0x0006`=6個）。上位bit フラグ: `0x10000000` 台は「既定値 fragment」「変数禁止」等
  - **+0x18 ハンドラ**: 実行時に呼ばれる実装関数（例: `Show`=0x00502210）
- **主要関数**（一部）:

| code | 名前 | 短名 | 引数 | ハンドラ |
|------|------|------|------|----------|
| 0x0100 | Show | TST | 0 | 0x00502210 |
| 0x0101 | ShowVars | SV | 0 | 0x005097a0 |
| 0x0102 | ShowQuestVars | SQV | 0 | 0x00509b30 |
| 0x0103 | ShowQuests | SQ | 0 | 0x00509d10 |
| 0x0104 | ToggleCombatStats | TCS | 0 | 0x00500770 |
| 0x0105 | ToggleSafeZone | TSZ | 0 | 0x00500f60 |
| 0x0106 | ToggleAI | TAI | 0 | 0x005011f0 |
| 0x0107 | ToggleCollisionGeometry | TCG | 0 | 0x00500e30 |
| 0x0108 | ToggleMaterialGeometry | TMG | 0 | 0x00500e40 |
| 0x0109 | ToggleBorders | TB | 0 | 0x00507c60 |
| 0x010a | ToggleSky | TS | 0 | 0x00507cb0 |
| 0x010b | ToggleLeaves | TLV | 0 | 0x00507dc0 |
| 0x010c | ToggleWireframe | TWF | 0 | 0x0050fca0 |
| 0x010d | ToggleCollision | TCL | 0 | 0x00507d30 |
| 0x010e | ToggleDebugText | TDT | 0 | 0x00501000 |
| 0x010f | ToggleMenus | TM | 0 | 0x00500f10 |
| 0x0110 | ShowScenegraph | SSG | 0 | 0x0050fd10 |
| 0x0111 | ToggleMagicStats | TMS | 0 | 0x00507bd0 |
| 0x0112 | ShowAnim | SA | 1 | 0x00509d70 |
| 0x0113 | Show1stPerson | S1ST | 0 | 0x0050a050 |
| 0x0115 | TogglePathGrid | TPG | 0 | 0x00501650 |
| 0x0117 | PickRefByID | PRID | 1 | 0x00513e90 |
| 0x011b | CenterOnCell | COC | 1 | 0x005083c0 |
| 0x011c | SetGameSetting | SetGS | 2 | 0x00514100 |
| 0x011d | SetINISetting | SetINI | 2 | 0x005143c0 |
| 0x011e | GetINISetting | GetINI | 1 | 0x00514230 |
| 0x011f | CenterOnExterior | COE | 2 | 0x005084a0 |
| 0x0120 | CalcPathToPoint | P2P | 1 | 0x00510c70 |
| 0x0121 | CalcLowPathToPoint | LP2P | 3 | 0x00510e60 |
| 0x0130 | SetCameraFOV | FOV | 1 | 0x00511720 |
| 0x0132 | ToggleGodMode | TGM | 0 | 0x00500d10 |
| 0x0138 | ShowQuestLog | SQL | 1 | 0x005120a0 |
| 0x0139 | ShowFullQuestLog | SFQL | 1 | 0x00512220 |
| 0x0142 | ToggleMapMarkers | tmm | 1 | 0x00507800 |
| 0x0143 | PlayerSpellBook | psb | 0 | 0x00507740 |
| 0x0147 | SaveGame | save | 2 | 0x005023d0 |
| 0x0148 | LoadGame | load | 2 | 0x00502500 |
| 0x014f | MoveToQuestTarget | movetoqt | 1 | 0x00512910 |
| 0x0164 | QuitGame | qqq | 0 | 0x005077e0 |
| 0x0173 | BeginTrace | bt | 0 | 0x00977c50 |
| 0x0175 | StartAllQuests | saq | 0 | 0x0050e5a0 |
| 0x0176 | CompleteAllQuestStages | caqs | 0 | 0x0050e600 |
| 0x017d | ToggleCastShadows | tsh | 1 | 0x00506b80 |
| 0x0182 | ClearFaceGenModelData | CFG | 0 | 0x00506e90 |

- 全131関数のダンプは tmp/func_table.txt 参照。デバッグ用（TOGGLE系・SHOW系）が大半を占める

### 8.4 ブロックパラメータ解析（FUN_004fde30 = StandardCompile）

`FUN_004ff710` の begin ハンドラとして呼ばれ、ブロックタイプ固有のパラメータ（`OnActivate` なら対象 ref 等）を解析する。

- `param_1` = ブロックID（word）、`param_2` = パラメータ定義テーブル（8.2 の +0x14）
- パラメータ定義テーブルは **12バイト刻み** のエントリ: `[+0 名前][+4 タイプコード][+8 フラグ]`
- 各パラメータを `FUN_004fd7c0` で読み取り、タイプコードに応じた検証・変換を行う

**パラメータタイプコード表**（switch の case 一覧）:

| code | タイプ | 検証 |
|------|--------|------|
| 0x00 | 文字列 | そのまま書き込み |
| 0x01/0x02/0x17 | 変数 | ローカル/グローバル参照、`G`/`r`/`z`/`n` プレフィックス付与 |
| 0x03 | インベントリオブジェクト | `FUN_00469520` で形式検証 |
| 0x04 | オブジェクト参照 | データベース検索 |
| 0x06 | アクター参照 | 参照がアクターか検証 |
| 0x07 | スペルアイテム | spell 検索 |
| 0x08 | 軸 | X / Y / Z のみ許可 |
| 0x09 | インテリアセル | cell 検索 |
| 0x0a | アニメーショングループ | グループ名テーブルと照合 |
| 0x0b | マジックアイテム | magic 検索 |
| 0x0c | サウンド | sound 検索 |
| 0x0d | トピック | topic 検索 |
| 0x0e | インフォ | info 検索 |
| 0x0f | レース | race 検索 |
| 0x10 | クラス | class 検索 |
| 0x11 | ファクション | faction 検索 |
| 0x12 | 性別 | Male / Female のみ |
| 0x13 | グローバル変数 | global 検索 |
| 0x14 | 家具オブジェクト | furniture 検索 |
| 0x15 | オブジェクト | object 検索 |
| 0x18 | マップマーカー | map marker 検証 |
| 0x19 | アクターベース | actorBase 検索 |
| 0x1a | コンテナ参照 | container 検証 |
| 0x1b | ワールドスペース | worldspace 検索 |
| 0x1c | 犯罪タイプ | 数値 0〜5 |
| 0x1d | パッケージ | package 検索 |
| 0x1e | コンバットスタイル | combat style 検索 |
| 0x1f | エフェクト設定 | effect setting 検索 |
| 0x20 | バースサイン | birthsign 検索 |
| 0x21 | フォームタイプ | 36種（Activator 等） |
| 0x22 | ウェザー | weather 検索 |
| 0x23 | NPC | NPC 検索 |
| 0x24 | オーナー | NPC or faction |
| 0x25 | エフェクトシェーダー | effect shader 検索 |

エラーメッセージ形式はすべて `<type名> '%s' not found for parameter %s.`（例: `"Invalid spell item '%s' for parameter %s."`）。

#### パラメータ定義テーブルの実データ（8.2 の +0x14 が指す配列）

パラメータ定義テーブルは 16バイト刻みのエントリで、`[+0 名前ポインタ][+4 タイプコード][+8 フラグ][+0xc 予約]`。代表例:

- `0xb0a6d8`（MenuMode）: 型 0x01 のエントリ1個
- `0xb0abac`（OnActivate 等）: 型 0x06（アクター参照）を含む複数エントリ
- `0xb0aba0`（OnAdd/OnEquip 等）: 型 0x1a（コンテナ参照）系
- `0xb0a7d4`（OnActorEquip）: 型 0x15（オブジェクト）系
- `0xb0a7f8`（OnTrigger 等）: 型 0x04（オブジェクト参照）系

### 8.5 InfixToPostfix 変換器（FUN_004f4080）— 解読済み

`set x to expr` 構文で呼ばれる中置記法 → RPN 変換器。トークナイザ `FUN_004f3320` を再利用し、演算子テーブル `DAT_00b0a12d`（8バイト刻み・16エントリ）でトークン種別を判別する。

**アルゴリズム**:
- `param_1[0x141]` = 演算子スタックポインタ（`-1` = 空）。スタック = `param_1[0x101+i]`
- `param_1[0x1c2]` = 出力スタックポインタ、`param_1[0x142+i]` = 出力値
- 入力式を `( ` + 式 + `)` で包み、各トークンを評価
  - **オペランド**（変数/数値）: そのまま出力へ `0x20 ' '` 区切り
  - **演算子**（iVar5): 出力中。`DAT_00b0a12d[iVar2*8]` の先行演算子より優先度が低ければ pop して出力。最後に push
  - **右括弧** (`)`) : スタックから `(` まで pop して出力
- スタックは **63 エントリ上限**（>0x3f → `Expression Error: STACKOVERFLOW`）
- 終了時スタックに `(` が残れば `Expression Error: SYNTAX`

**演算子テーブル DAT_00b0a12d（16エントリ/8バイト刻み、[0]=文字列, [8]=演算子opcode）**:

| index | 文字列 | opcode | 備考 |
|-------|--------|--------|------|
| 0x00 | `(` | 0x01 | 開き括弧 |
| 0x01 | `)` | 0x02 | 閉じ括弧 |
| 0x02 | `&&` | 0x03 | |
| 0x03 | `\|\|` | 0x04 | |
| 0x04 | `<=` | 0x05 | |
| 0x05 | `<` | 0x06 | |
| 0x06 | `>=` | 0x07 | |
| 0x07 | `>` | 0x08 | |
| 0x08 | `==` | 0x09 | |
| 0x09 | `!=` | 0x0a | |
| 0x0a | `-` | 0x0b | |
| 0x0b | `+` | 0x0c | |
| 0x0c | `*` | 0x0d | |
| 0x0d | `/` | 0x0e | |
| 0x0e | `%` | 0x0f | |
| 0x0f | `~` | 0xf4 | 特殊（単項/センチネル） |

**トークナイザ FUN_004f3320 の特殊トークン**:
- `X`+u16+u16: 5バイトエンコードした関数参照（`0xfff < funcID < 0x1171` を確認 → 0x1000系MessageBoxテーブル関数）。バイト列+5をそのままコピー
- 変数トークン接頭辞: `s`(short)/`l`(long)/`f`(float)/`G`(グローバル)/`Z`(一時)/`r`(ref)、数値`n`+i32、実数`z`+f64、文字列`"..."`

### 8.6 MessageBox/スクリプト関数テーブル（0x1000〜0x1170、369エントリ）— 解読済み

`(iVar6 - 0x1000) < 0x171` で参照されるコマンド/関数テーブル。`PTR_s_MessageBox_00b0c8c0`（RVA 0xb0c8c0）。**関数コマンドテーブル（8.3）と全く同じ40バイト構造**:
`[+0x00 関数名][+0x04 別名][+0x08 セルフID(0x1000-0x1170)][+0x0c 説明/引数定義][+0x10 引数フラグ][+0x18 ハンドラ]`

- **0x1000 = MessageBox**（スクリプトで `MessageBox "text" refID`）。scriptコンパイル時は `X`+`funcID`+`追加バイト数` の5バイトでエンコードされる（8.5参照）
- 主要エントリ（先頭部分）:

| opcode | 名前 | 引数 | ハンドラ |
|--------|------|------|----------|
| 0x1000 | MessageBox | 1 | 0x00513280 |
| 0x1001 | GetDistance | 1 | 0x005003F0 |
| 0x1002 | AddItem | 2 | 0x00507320 |
| 0x1003 | SetEssential | 2 | 0x0050B780 |
| 0x1004 | Rotate | 2 | 0x00510620 |
| 0x1005 | GetLocked | 0+1 | 0x00502390 |
| 0x1006 | GetPos | 1 | 0x00501A80 |
| 0x1007 | SetPos | 2 | 0x00508FC0 |
| 0x1009 | SetAngle | 2 | 0x00509110 |
| ... | ...（0x1002 AddItem 等） | | |
| 0x1170 | ClearOwnership | 0+1 | 0x00507620 |

- 全369エントリのダンプは `tmp/msgbox_table.txt` 参照
- 引数フラグ形式は 8.3 と同じ: 下位16bit = 引数個数（+0x10000 系フラグビット付き）

### 8.7 ジャンプ解決・機密ブロック照合 — 解読済み

**共通: コンパイル済み命令は `param_1+0x50` を先頭とする単方向リンクリスト**。各ノードは `[0]=命令データptr, [4]=次ノードptr`。命令データの `[0x104]` = opcode。リスト走査は `if (piVar1==NULL && *piVar4==0) break` で終端検出。

#### FUN_004fd370 — begin/end ブロック照合（begin コマンドから呼ばれる）

`param_1` = コンパイラ ctx、`param_2` = 開始行番号。`begin` に対応する `end` を探す。

| opcode | 処理 |
|--------|------|
| `0x10` begin | 入れ子時 `"Nested begin/end blocks are not allowed."` → -1 |
| `0x11` end | 対応ブロック検出 → その位置を返す |
| `0xffff` | `"Begin without matching end starting on line %d."` → -1 |
| その他 | カウント進める |

- リスト終端まで見つからず → `"Mismatched begin/end block starting on line %d."` → -1
- **begin の入れ子は許可されない**（Oblivion スクリプト仕様）

#### FUN_004fd430 — if/then/else/endif ジャンプ解決（if コマンドから呼ばれる）

`param_2` 起点で if 構造のネスト深度 `iVar5` を追跡し、対応する `endif` のジャンプ先オフセットを探す。

| opcode | 処理 |
|--------|------|
| `0x16` if | ネスト深度 +1。**上限10** 超えで `"Max nesting of %d exceeded."` |
| `0x19` endif | 深度 -1。深度0で閉じたら return（ジャンプ先位置） |
| `0xffff` | `"Mismatched if/else/endif."` → -1 |
| その他 | カウント進める |

- match が見つからず終端 → `"Mismatched if/else/endif block starting on line %d."` → -1
- `0x17`(else) / `0x18` は深度計算に影響しない（通過扱い）

### 8.8 エラーメッセージ出力関数（FUN_004fce30）— 解読済み

スクリプトコンパイル中の構文エラー/ブロック不一致を報告する可変引数関数。

```
void FUN_004fce30(int param_1, char *format, ...)
```

**処理**:
1. 可変引数を `_vsprintf(local_114, format, args)` で展開（バッファ260バイト）
2. `FUN_00402e30(出力buf, "Script '%s', line %d:\n%s", *(param_1+0xc), *(param_1+0x1c), local_114)` で最終メッセージを整形
   - `param_1+0xc` = **スクリプト名** / スクリプトID
   - `param_1+0x1c` = **行番号**
   - フォーマット: `Script '名前', line N:` の後にエラー本文
3. `param_1+8 == 1` なら `FUN_00579b60()`（コンソール系）、それ以外は `FUN_004a7a60(整形済み文字列, ...)`（標準ログ）で実際に表示/ログ出力

**出力経路の実体**（一次ラッパー → 実装関数）:

| 関数 | 実体 | 役割 |
|------|------|------|
| `FUN_00402e30` | → `FUN_00402d00` → `_vsprintf` → `FUN_004028d0(out_buf)` | フォーマット後のバッファ書き込み |
| `FUN_004a7a60` | → `FUN_004941a0(1, fmt, va)` | エラーレベル1の汎用ログ出力 |
| `FUN_00579b60` | → `FUN_00585c10(1)` → `FUN_00585c90` | コンソールパネルへのメッセージ追加 |

- **FUN_004941a0（汎用ログエミッタ）**: `DAT_00b34d90` を関数ポインタテーブルとみなし、レベル `param_1` で分岐してハンドラを呼ぶ（case 0 = 通常、case 1 = 標準ログ(+4)、case 2〜9 = 特化ハンドラ。+0/+4/+8/+0xc/+0x10/+0x14/+0x18/+0x1c/+0x20 の9個）。出力前に末尾に改行 `\n` を自動付加
- **FUN_00585c90（コンソールメッセージ追加）**: `param_1`=コンソールobj、`param_2`=fmt。`FUN_00574a80` で行分割した文字列を、メッセージ構造体をヒープ生成して単方向リンクリスト末尾に追加。`DAT_00b13984` がキュー上限（超過時 `FUN_00585ac0` で先頭から削除）、`+0x2c`/`+0x10` で件数管理
- **FUN_00582160 / FUN_00585c10**: どちらもパネル/コンソールのシングルトンを `FUN_00401f00(tag)` で遅延生成するガード。`DAT_00b3a6e0`（メインコンソール）と `DAT_00b3a6fc`（メッセージパネル）

**呼び出し側で使われる実フォーマット文字列**（8.1〜8.7の解析で確認）:

| フォーマット |
|--------------|
| `Mismatched begin/end block starting on line %d.` |
| `Begin without matching end starting on line %d.` |
| `Nested begin/end blocks are not allowed.` |
| `Mismatched if/else/endif block starting on line %d.` |
| `Mismatched if/else/endif.` |
| `Max nesting of %d exceeded.` |
| `Syntax Error.  Missing block type in 'begin' command.` |
| `InfixToPostfix Error.` |
| `Missing expression in set command.` |

### 8.9 下位層関数の解読

8.8 の出力経路をさらに深掘りし、最終段の5関数をデコンパイルで解読した。

- **FUN_004028d0（文字列オブジェクトへの書き込み）**: 自作の可変長文字列（`std::string` 相当）。`param_1` は {ptr(+0), 現在長(+4, ushort), キャパシティ(+6, ushort)}。`param_2` の文字列を長さ `param_3` でセットし、キャパシティ不足なら `FUN_00401f00(malloc)` で再確保 → `FUN_004028b0`（memcpy）でコピー → `FUN_00401f20(free)` で旧バッファ解放。長さの最大値は `0xffff`（65535）。`param_3 == 0` の場合はバッファを解放して構造体を初期化し `false` を返す（クリア専用呼び出し）
- **FUN_00574a80（コンソールメッセージの行分割/折り返し）**: `param_1`=コンソールobj、`param_2`=文字列オブジェクト、`param_3`=最大幅（0 なら 999999 扱い）、`param_4`=行数を超えた場合の強制カット行、`param_6`=区切り文字（`\n` をこの文字に置換して行区切とする）。文字幅を `FUN_009828c0()` で文字ごとに加算し、`\t` は 0x4b(75) の倍数に切り上げ。幅超過時は直前の空白位置（`local_1c`）で折り返し、空白が無ければ**単語中央でハイフン `-` を挿入して強制折り返し**。戻り値 = 行数、`*param_3` = 最大行幅、`*param_4` = 最終描画位置を返す
- **FUN_00576a30（コンソールシングルトンの遅延初期化）**: `DAT_00b3a6bc` が空なら `FUN_00401f00(0x18)` で 24 バイト確保し `FUN_00576420()`（コンストラクタ）を呼んでシングルトンを生成・登録。`FUN_00401f00(tag)` と同じ遅延生成パターン
- **FUN_00585ac0（メッセージキューの先頭削除）**: `param_1[1]` = 先頭ノード。ノードの次ポインタへ先頭を進め、末尾なら `param_1[2]=0`。ノード内の文字列（`node[2]`）を `FUN_004028d0(node[2], 0)` で解放し、ノード自身は vtable 経由 `(**(code **)(*param_1 + 8))(node)` で delete。`param_1[3]`（件数）を -1。コンソールキュー上限 `DAT_00b13984` 超過時の回収処理
- **FUN_00585620（コンソールのスクロール/パネル描画更新）**: `param_1+0x2c` = 先頭表示メッセージ行オフセット、`param_1+8` = メッセージノード単方向リスト。描画開始 Y = `DAT_00b3a704`（基準）− `DAT_00b1398c`（行数）× `DAT_00b13980`（行高さ）。先頭がリスト外（負領域）の場合は空行分をスキップしつつ各行を `FUN_00571f90`（背景バー）+ `FUN_005723e0`（テキスト描画）で描画。描画色は `DAT_00b13994`、texture/グリフセット `DAT_00a30634`・`DAT_00b3a700` を使用。スクロールバック対応の行オフセット付きレンダリング

## 9. 式評価器 Expression::Eval（FUN_004f3620）

`"Unhandled operator '%s' in Expression::Eval()"`（RVA 0x648710）の参照元として特定。
menu XML / `set` コマンドの式（`<x>10<add>5</add></x>` 等）を実行する **RPN スタックマシン**。

### 9.1 全体構造

- `FUN_004f3620(expr, len, ...)`: 式文字列をトークナイズしながら評価。結果は最後にスタックから pop して返す。
- スタック: `param_1[0x1c2]` がスタックポインタ（-1 で空）。エントリは `param_1 + n*4 + 0x142` の 16 バイト = `[型フラグ, 未使用, value_low, value_high]`（value は double を 2×uint で保持）。
- 型フラグ（エントリ先頭バイト）: `0` = 整数、`1` = 浮動小数。`cVar5`（トップ = 右オペランド）と `cVar10`（2番目 = 左オペランド）で判定し、**int同士は整数演算、float混在は double 演算**に切り替える。

### 9.2 トークナイザ（FUN_004f3320）と演算子テーブル（DAT_00b0a12d）

トークナイザは空白・`"..."` 文字列・リテラルを切り出し、演算子文字列を **16エントリのテーブル（8バイト刻み）** と一致判定。判定インデックス = 式評価器の opcode と1:1対応。

| idx (opcode) | 演算子文字列 | case | 意味（左オペランド a, 右オペランド b） |
|---|---|---|---|
| 2 | `&&` | 2 | and（a≠0 && b≠0 → 1） |
| 3 | `\|\|` | 3 | or（a≠0 ∥ b≠0 → 1） |
| 4 | `<=` | 4 | a <= b |
| 5 | `<` | 5 | a < b |
| 6 | `>=` | 6 | b <= a → a >= b |
| 7 | `>` | 7 | b < a → a > b |
| 8 | `==` | 8 | a == b |
| 9 | `!=` | 9 | a != b |
| 0xa | `-` | 0xa | a - b |
| 0xb | `+` | 0xb | a + b |
| 0xc | `*` | 0xc | a * b |
| 0xd | `/` | 0xd | a / b（0除算 → エラー4） |
| 0xe | `%` | 0xe | a % b（0除算 → エラー4） |
| 0xf | `~` | 0xf | 単項マイナス（1オペランドのみ pop） |

- リテラル（opcode 0x10）: `FUN_0047d550`（atol系判定）/ `FUN_0047d5b0`（atof系判定）で数値判定 → 数値リテラル。それ以外は `FUN_004fab20` でシンボル・文字列参照・関数呼び出し（G/Z/r/X/n/z 接頭コード、`&name;` 解決）を実行。
- **FUN_004fab20（シンボル参照リテラルの接頭文字ディスパッチャ）**: 参照名の先頭文字（`G`..`z` の 52 文字）を `0x4fae4c` の 52 バイト索引表で 0〜3 のインデックスへ変換し、`0x4fae3c` の 4 エントリジャンプテーブルで分岐する。解読結果:

  | 接頭文字 | 索引 | 処理内容 |
  |---|---|---|
  | `G` / `Z` / `r` | 0 | 2 バイト ID（word）を読み `FUN_004fa9c0` で解決 → 次文字で分岐。`G` は解決先 `[+8]` ポインタの `[+0x24]` の float、`Z` は `[+8]` ポインタの `[+0xc]` の int を値としてスタックへ。`r` は次文字の分岐にフォールスルー |
  | `n` | 1 | 4 バイト整数を読み FILD で double 化してスタックへ |
  | `z` | 2 | 8 バイト（double ビット列）を読み値そのままスタックへ |
  | その他 | 3 | `X` なら 2 バイト ID で `FUN_004fca30`（拡張関数呼び出し）。`f`/`l`/`s` なら 2 バイト ID で `FUN_004fa110`（float/long/short 変数解決）。それ以外は解決失敗 |
  | `"..."` | - | 文字列リテラル（別経路） |

    下位解決関数の解読結果:

    - **FUN_004fa9c0（ID→エントリ解決）**: `table+0x40` の単方向リストを ID 番目まで走査し該当エントリを返す。`DAT_00b361b0`/`DAT_00b09e1c`/`DAT_00b361b4`（table・ID・引数2）/`DAT_00b361b8`（結果）の 4 グローバルで 3 要素キャッシュを持つ。エントリ `[+0xc]` の関数ポインタが非 null なら `FUN_004fa110` を呼び、得られた double を `+8` にキャッシュして返す。
    - **FUN_004fca30（関数 ID→テーブルオフセット）**: `id-0x100` が 0..0x82 なら `(id*5-0x500)*8+0xb0b420`（40 バイト刻み・0x83 エントリ）、`id-0x1000` が 0..0x170 なら `(id*5-0x5000)*8+0xb0c8c0`（40 バイト刻み）を返し、それ以外は NULL。関数 ID 空間の 0x100 台 / 0x1000 台がそれぞれ別テーブルを指す。
    - **FUN_004fa110（変数テーブル検索）**: `table+0xc` の単方向リストから `node[0]==name_id` を走査し、該当エントリ `[+8]` の double を返す。未登録なら `FUN_004a7a60`（8.8 節のエラー出力関数）でエラーメッセージを出力して 0.0 を返す。キャッシュは `DAT_00b361bc`/`DAT_00b09e20`/`DAT_00b361c0`。
    - **FUN_004fae80（ユーザー関数呼び出しのオペランド評価器・375 命令）**: シグネチャ `(void)`（未分析）のためデコンパイル不可。`0x4fad93` から `FUN_004fab20` の「その他」分岐（idx3）で直接呼ばれ、関数呼び出しの引数列を評価する。3 つのテーブルで駆動される：
      1. `DAT_00b0a54d`（kind テーブル・0 〜 0x21 の 34 種 × 8 バイト）— 先頭バイト 0 なら即値、1 なら参照（`r` 変数 ID → `FUN_004fa9c0` 解決）と判定する分岐の元
      2. `0x4fb40c`（バイトテーブル・オペコード → ジャンプ索引）— 有効なオペコードは `0x00`(string)/`0x01`(double)/`0x02`(float)/`0x05`/`0x0a`/`0x12`/`0x1c`(int)/`0x08`(byte)/`0x21`(word→int)。それ以外は索引 6（失敗）
      3. `0x4fb3f0`（ジャンプテーブル・7 エントリ）— idx0=0x4fb1b8（文字列: 長さ word を読んで `memcpy` 0x9812c0 でコピー＋ NUL 終端）、idx1=0x4fb206（double: `FUN_004fab20` を再帰評価して結果の double を格納）、idx2=0x4fb25f（float: 同系統）、idx3=0x4fb30a（int: word → `MOVSX` で符号拡張）、idx4=0x4fb2b8（byte）、idx5=0x4fb2e0（word → int）、idx6=0x4fb355（失敗 FSTP + 0 返却）
      - ループは引数カウント（先頭で word を読む）まで `[ESP+0x2c]` テーブル（12 バイト刻み）の各オペランドを評価し、`[+0x8]` ビット 3 が立っているオペランドだけ値をスタックへ積む（不要オペランドの評価スキップ最適化）。成功で AL=1。
      - 文字列定数 `"Variable ID %08X not found. Try to recompile script '%s'..."`（0xa49a68）は `FUN_004fa110`（0x4fa19b 参照）専用で、本関数は**文字列参照ゼロ**の純粋な数値ディスパッチ関数。
- 括弧 `(`(0) `)`(1) はテーブルに存在するが opcode 2 未満のため評価器ではリテラル扱い（grouping 自体はトークナイザが吸収）。

### 9.3 エラー処理（FUN_004f3300）

`FUN_004f3300(ctx, code)` が `PTR_s_Expression_Error__*`（RVA 0x709DC0）の文字列配列と書式 `'%s'` でエラーを出力。

| code | メッセージ | 発生箇所 |
|---|---|---|
| 0 | NOERROR | - |
| 1 | OUTOFMEMORY | - |
| 2 | STACKOVERFLOW | - |
| 3 | STACKUNDERFLOW | オペランド不足で演算子実行時（`param_1[0x1c2]==-1`） |
| 4 | DIVIDEBYZERO | div/mod で b==0 |
| 5 | SYNTAX | トークン化失敗 / 括弧不整合 |
| 6 | BADOBJECTPOINTER | シンボル参照の解決失敗 |

### 9.4 M4（menu_xml_interpreter.cpp）との照合結果

| 本家 opcode / 演算 | M4 applyOperator / evaluateNode | 一致 |
|---|---|---|
| 0xb `+` add | `add`（acc+operand） | YES |
| 0xa `-` sub | `sub` | YES |
| 0xc `*` mul | `mul` / `mult` | YES |
| 0xd `/` div | `div`（b==0 → 0.0 を返す） | 一致（本家はエラー4を出す。M4 は安全側で 0 を返す仕様） |
| 0xe `%` mod | `mod`（b==0 → 0.0） | 同左 |
| 8 `==` eq / 9 `!=` neq | `eq` / `neq`（float比較） | 一致（本家は int 同士 int 比較だが値は同一） |
| 4/5/6/7 比較 | `lte/lt/gte/gt` | 一致（名前は M4 の trait 形式） |
| 2 `&&` and / 3 `\|\|` or | `and` / `or`（Bool） | 一致 |
| 0xf 単項マイナス | `neg`（evaluateNode で単項処理） | 一致（\<neg\> 5 \</neg\> → -5） |
| スタック機械 | 再帰下降（evaluateSequence → applyOperator） | 機能的に等価 |
| int/float 混在 | 常に float 演算（toNumber） | 値の等価性は保たれる |

**対応済み（neg）**: 本家 `~` に対応する単項マイナス `neg` を M4 に実装（`<neg> 5 </neg>` → -5、`<neg src="..."/ >` も対応）。ホストテスト 211 件 Pass、Android ネイティブビルド成功。

**参考・FUN_004ff710**: `begin` コマンド（スクリプトブロック型、MISC/CONTROL/Quest 等）を検査するスクリプトコンパイラ側の関数。メニューXML の式評価とは別系統。

## 10. 候補解析の結果

### 10.1 trait文字列の解放関数（FUN_0058a020）

`FUN_0058a020` は trait 文字列の**解放関数**（デストラクタ相当）である（`FUN_004028d0(param_1, 0)` で文字列クリア → `FUN_00401f20` でバッファ解放）。コンパイル関数ではない。当初候補とした `FUN_0058a260` は**存在しない**（NO FUNCTION AT）ため、trait 文字列のコンパイル実体は別の関数と判明。

### 10.2 onlyif / all of について

- `onlyif`（0x7e5）/ `onlyifnot`（0x7e6）はトークンIDとして実在（RE_EXE_REPORT 3.4節）し、`.rdata` に文字列 `onlyifnot`(VA 0x6AA5F8) / `onlyif`(VA 0x6AA604) が存在する。ただしどちらも**コード上の XREF が存在しない**（解析済みプログラムで 0 件）。つまりディスパッチ文字列としては直接参照されず、trait テーブル（0x7e5/0x7e6 の ID）経由で属性として評価される。
- `all of` 文字列は常駐データに見つからない（python バイト検索 0 ヒット）。式評価器 9.2・9.4 の opcode 対応表にも含まれないため、**exe には all of 演算子は実装されていない**可能性が高い（追加 mod 側の仕様）。

### 10.3 子タイル生成（FUN_0058cc60 / FUN_0058cb70）

- **FUN_0058cc60**（子タイル生成・条件付き）: `param_3` が 4000 超かつ（`DAT_00b13bc0` 未満 or 9999 超）の場合、0x18 バイトのノードを生成し `param_1+0x10` の子リスト末尾と、`FUN_0058b220` で取得した属性リスト（`+0x14`）末尾に追加。タイル ID は `FUN_00588bd0` で float 変換。`FUN_0058bee0(0)` で再描画要求。
- **FUN_0058cb70**（子タイル生成・単純版）: `param_1+0x10` の子リスト末尾に 0x18 バイトノードを追加（`piVar4[2]=param_2`、`piVar4[3]=param_3`）、`FUN_0058bee0(0)` で再描画要求。

### 10.4 残課題

- メニュー属性のレンダリング対応（stackingtype / repeatvertical / clips）の Android 移植
- **エンジン側の解析は完了**（FUN_004fae80・関数呼び出し/式評価ディスパッチ系統を含む 8 章・9 章の全機能を解読済み）。残りは Android 側（M4）の実装・移植タスクのみ。
## 11. シェーダーパッケージ（Data\Shaders\shaderpackage001〜019.sdp）

### 11.1 概要

Steam版は `Data\Shaders\shaderpackage001.sdp` 〜 `shaderpackage019.sdp`（計 19 ファイル、約 0.2〜1.0 MB）に、D3D9 形式のコンパイル済みシェーダーを格納している。
各パッケージは同一形式で、ファイル内のシェーダーは **ヘッダ 12 バイト + エントリの連続** で構成される。

- 総エントリ数: 4,094（pkg001 は 74、pkg002 以降は 220〜224）
- ユニークなシェーダー名: **224 種**（vs 102 種 / ps 122 種）
- シェーダー名: `SLS1000.vso` 〜 `SLS2081.pso`（ID 帯は SLS1000xx 系 74 種、SLS2000xx 系 150 種）
- 全エントリのコンパイラ: `Microsoft (R) D3DX9 Shader Compiler 9.08.299.0000`

### 11.2 エントリ形式（逆解析）

| オフセット（エントリ先頭基準） | サイズ | 内容 |
|---|---|---|
| +0x000 | 256 B | シェーダー名（ASCII・NUL 終端・残りはゼロ埋め） |
| +0x100 | 4 B | バイトコード長 `N`（uint32, little-endian） |
| +0x104 | N B | D3D9 バイトコード本体 |

- 次エントリは `先頭 + 260 + N`。12 バイトのファイルヘッダ直後に 1 件目が続く
- バイトコード先頭 DWORD で種別・バージョンが決まる: `0xFFFE0101` = vs_1_1 / `0xFFFE0200` = vs_2_0 / `0xFFFF0201` = ps_2_1（pso は全件 ps_2_1）
- 末尾は `0x0000FFFF`（END トークン）
- バイトコード内の `CTAB`（コンスタントテーブル）から、各シェーダーが参照する定数名を取得可能

バージョン分布: `ps_2_1` 2,230 件 / `vs_2_0` 1,332 件 / `vs_1_1` 532 件

### 11.3 同名シェーダーの差異

- 224 種すべてが複数パッケージに出現するが、**バイトコードが一致するのは 176 種**。残り **48 種**はパッケージごとにバリアントが存在する（品質・機能違いと推測、未確定）
- したがって実際のユニーク・バイトコードは 224 種 + 差分バリアント分

### 11.4 主要な定数（CTAB より）

出現頻度上位の定数名:

| 定数名 | 出現数（全4,094エントリ中） | 推定される役割 |
|---|---|---|
| PSLightColor | 1,657 | ピクセルシェーダーのライト色 |
| NormalMap | 1,633 | 法線マップ |
| ModelViewProj | 1,414 | 頂点変換行列 |
| BaseMap | 1,351 | ベースカラーテクスチャ |
| AmbientColor | 1,290 | 環境光色 |
| LightDirection / LightPosition | 933 / 817 | ライト方向・位置 |
| Toggles | 594 | 機能切替フラグ |
| GlowMap / EmittanceColor | 570 / 381 | グロー・発光 |
| FogParam / FogColor | 527 / 473 | 霧 |
| ShadowMap / ShadowProj* / ShadowMaskMap | 492 / 342 / 360 | シャドウマッピング |
| Bones / SkinModelViewProj | 450 / 450 | スキニング（キャラクター） |
| EnvironmentCubeMap / NormalCubeMap | 92 / 57 | 環境反射・法線キューブ |
| FaceGenMap / FaceGenMap2 | 76 / 76 | 顔の FaceGen テクスチャ |
| DecalMap / DecalFade / DecalProjection | 54 / 36 / 36 | デカール |
| LayerMap / LODLandFlags / HighDetailRange | 19 / 18 / 18 | 地形レイヤー・地形 LOD |
| Time / FillColor / RimColor / SourceTexture | 18 | 水・空・エフェクト系 |

### 11.5 Android 版との照合（未実施・次の作業）

本家 CTAB のレジスタ割当（`tmp\ctab_map.txt` に全集計）と、Android 版の GLSL uniform を対応付けた。

レジスタ種別: `set=2` は float4 定数（c レジスタ）、`set=3` はサンプラー（s レジスタ）。

| 本家定数 | 種別 | 主な配置 | Android 側の対応 | 判定 |
|---|---|---|---|---|
| ModelViewProj | 4x4 | vs c0〜c3 | `uMVP`（renderer.cpp） | 対応 |
| SkinModelViewProj / Bones | 4x4 / 配列54 | vs c1, c42 | `u_boneMatrices[64]`（face_gen_shader.h）、`skinning_shader.h` | 部分対応 |
| LightDirection / LightPosition | float4 | vs c13 / c16 | `uLightDir`（renderer.cpp） | 対応（位置光源は無し） |
| AmbientColor | float4 | pso c1 / vso c6 | `uAmbientColor` | 対応 |
| PSLightColor / LightColor | float4 | pso c2 | `uLightColor`（skinning_shader.h 等） | 部分対応 |
| EyePosition / EyePos | float4 | vso c25, pso c1 | `uCameraPos` | 対応 |
| FogParam / FogColor | float4 | vso c23/c24, pso c9/c10 | `uFogColor` / `uFogRange`（vec2） | 式は一致（線形霧）。FogParam の値は本家 CPU 側で決まり、Android は 0.35×far で代用 |
| Toggles / ToggleNumLights / ToggleADTS | float4 | pso c7 / c6 / c5 | なし（条件分岐は cmp の選択子として使用） | 未対応。Toggles.x・y が切替フラグ、z は pow の指数などデータ用途 |
| ShadowProj / ShadowProjData / ShadowProjTransform | 4x4 系 | vso c28 / c32 / c33 | なし | 未対応 |
| ShadowMap / ShadowMaskMap / AttenuationMap | sampler | pso s2〜s7 | なし | 未対応 |
| NormalMap / BaseMap / GlowMap / DiffuseMap | sampler | pso s0〜s4 | `uBaseTexture` / `uNormalMap` 等（material_system.h） | 対応（Glow は無し） |
| EmittanceColor / MatAlpha / Scroll | float4 | pso c6 / c3 / c0 | `uEmissiveColor` / `uAlpha` | 部分対応 |
| WindMatrices / WindData / AlphaParam | 配列16 / float4 | vso c38 / c4 / c5 | なし（草・木の風揺れ） | 未対応 |
| DeepColor / ShallowColor / FresnelRI | float4 | pso c6 / c5 / c11 | `water_renderer.h`（`uWaterColor` 等） | 部分対応 |
| SunColor / SunDir | float4 | pso c3 / c2 | `uSunDir` / `uSunColor`（sky_weather_system.h） | 対応 |
| FaceGenMap0/1/2 | sampler | pso s2〜s5 | `u_baseTexture` 等（face_gen_shader.h） | 対応 |
| LayerMap / DetailMap / AnisoMap | sampler | pso s1〜s5 | `uDetailTexture`（material_system.h） | 部分対応 |

判定の根拠: 配置は CTAB の register set/index を全エントリで集計した最頻値。対応は変数名・用途からの推定であり、Android 側のシェーダーを本家の命令列とは照合していない。

主な差分:
- 霧の式（PAR2000.vso で確認）: 頂点シェーダーで `d = |view 座標|`、`v = clamp((c23.x - d) / c23.y, 0, 1)`、`oD1.w = 1 - v`、`oD1.rgb = c24`。つまり `c23.x` が終端距離、`c23.y` が霧の範囲幅（終端 - 開始）の線形霧で、Android の `mix(color, uFogColor, clamp((d - start) / (end - start)))` と同形。差分は FogParam の値のみ（本家は CPU 側で設定、Android は start = 0.35×far）。ピクセルシェーダー側の合成は静的確認済み: 霧を掛ける遅延ライティング系ピクセルシェーダー（SM3001.pso 等、約 83 variant）は末尾で `add r0.xyz, -r1, v6` / `mad oC0.xyz, v6.wwww, r0, r1` を実行し、`oC0.rgb = lit + (v6.rgb - lit) * v6.w` となる。v6.w が霧係数、v6.rgb が霧色（頂点側の c24 相当）で、Android の `mix` と同形。どの頂点シェーダーがどの variant に対応するかは未確認
- シャドウ（ShadowProj*/ShadowMap 系）は Android 版に実装なし
- 草・木の風揺れ（WindMatrices/WindData）は Android 版に実装なし
- 位置光源（LightPosition）は Android 版で単一方向光に置き換えられている

霧式は確定済み（上記）。

**CPU 側の定数値の供給元（Ghidra 逆コンパイルで確認）**
- FogParam / FogColor の格納先は `DAT_00b44f78` / `DAT_00b44f68`。書き込みは `FUN_007d1c90` で行われ、霧オブジェクトから値を取得する
  - c 値 x（終端）= オブジェクト +0x30、y（幅）= +0x30 − +0x2C、霧色 = +0x20〜+0x28
  - 頂点シェーダーの `c23.x` / `c23.y` の並びと一致する
- 別パスの FogParam 格納先 `DAT_00b45e74` は `FUN_007dcbd0` で書き込まれ、同じ構造（+0x30 / +0x2C / +0x20〜+0x28）を使う
- Toggles 格納先 `DAT_00b46688` は `FUN_0080d110` でパス単位のフィールド（オブジェクト +0x56〜+0x59）から書き込まれる。`FUN_007f6ae0` では別のフラグ（+0x24）に応じて 1.0 / 0.0 を書く
- 未確認: D3D9 の SetVertexShaderConstantF / SetPixelShaderConstantF 呼び出しの特定（D3D9 は LoadLibrary で動的ロードされ、固定 vtable オフセットの仮定は破棄した）。Toggles の x / y が各機能のどれに対応するかの特定。

**Toggles（pso c7）の分岐解析**
- c7 を参照する pso は 138 本（c7 を def で再定義するものを除く）
- 切替に使われるのは `x` と `y` の 2 成分のみ。`cmp rD, -c7.x, A, B` の形が 74 箇所、`-c7.y` が 86 箇所
- `cmp` は `src0 >= 0 ? src1 : src2` のため、`c7.x == 0` で A、`c7.x == 1` で B を選ぶ 2 状態の切替と解釈できる
- 切替の組み合わせは `xy` の両方を使う pso が 70 本、`x` のみが 4 本、`y` のみが 16 本
- `z` は `mad` の係数や `pow` の指数として使われ、切替ではない
- 成分ごとの機能名（どのフラグがどの効果か）はまだ特定できていない。CPU 側の値の設定箇所の解析が必要

**Toggles の CPU 側書き込み（解析確定・FUN_0080d110 デコンパイル）**
- `FUN_0080d110`（__thiscall, 1878B, 関数ポインタテーブル 0x00a942d0 から参照）は **描画パスディスパッチャ**。パスタイプ `DAT_00b42e90` で分岐する
  - `DAT_00b42e90` が 0xe0 / 0xe1 / 0x18c / 0x18d / 0x18e / 0x18f(399) の場合に描画パス処理を実行（それ以外のタスクIDでは別処理へ分岐）
  - case 0xe0 / 0xe1: 定数セッターを直接呼ぶ（`FUN_0076c910`・`FUN_0076c730`・`FUN_007aec20`・`FUN_007aec60`・`FUN_007aecb0` がシェーダー定数 c0〜c17 などの書き込み）
  - case 0x18c / 0x18d / 0x18e / 399: `FUN_00851ca0`・`FUN_00851e70`・`FUN_00848950`・`FUN_00848ad0` に委譲（引数 param_2/param_3/param_5/piVar2 を渡す）
- Toggles 書き込み（確定）: `piVar2 = param_5 + 0x18` のパスオブジェクトから、`piVar2[0x56]`〜`piVar2[0x59]`（= +0x158〜+0x164）を 4 成分 x/y/z/w としてコピーする
  - **分岐条件**: `DAT_00b42f32==0` または `DAT_00b42f48==1` → `_DAT_00b46688`〜`_DAT_00b46694` 系に書く（この場合 iVar8=1 で処理）
  - それ以外 → `_DAT_00b4616c`〜`_DAT_00b46178` 系に書く
- `piVar2[7]` のビット **0x400 (bVar9) / 0x800 (bVar10) / 0x1000 (bVar11)** が定数セットの選択子として読まれる（case 0xe1 で bVar9/bVar10/bVar11 に応じて描画パスオブジェクト +0x44〜 のフィールドを使い分け）
- `FUN_007f6ae0` は `DAT_00b46688` に対し、別オブジェクトの +0x24 フラグが非 0 なら 1.0、0 なら 0.0 を書く（x のみ）
- 未確認: `piVar2[0x56]` 等の上流の書き込み元（パスオブジェクトを構築する関数）。ここが特定できれば x / y と機能の対応が決まる
### 11.6 結論

- シェーダーは **固定機能ではなく SM1.1〜2.1 のプログラマブル**シェーダーで構成され、ライティング・法線マップ・シャドウ・霧・スキニング・顔・地形レイヤーを個別シェーダーで実現している
- Android 版への反映優先度が高い項目は **FogParam（霧）・ShadowProj 系（シャドウ）・Toggles（機能切替）・Time（水・空）**

## 12. Oblivion_default.ini の解析

対象: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion_default.ini`（12,766 バイト、既定値。ユーザー設定の `Oblivion.ini` は別途上書きする）

### 12.1 Android 移植で影響が大きい項目

| セクション | キー | 値 | 意味・移植への影響 |
|---|---|---|---|
| Display | fNearDistance / fFarDistance | 10 / 10000 | 描画範囲。霧の終端と近接で使われる（Android の far 既定値と照合が必要） |
| Display | fDefaultFOV | 75 | 既定の視野角 |
| Display | iSize W/H | 640 x 480 | ウィンドウ既定。Android は端末解像度依存 |
| Display | bDrawShadows | 0 | 既定で影描画オフ |
| Display | bUse Shaders / bForceMultiPass | 1 / 1 | シェーダー既定 |
| Display | iPresentInterval | 1 | 垂直同期 |
| Display | fShadowLOD1/2, fLightLOD1/2, fSpecularLOD1/2, fEnvMapLOD1/2 | 200/400, 1000/1500, 500/800, 500/800 | 距離ベースの LOD 切替。Android の LOD 距離の根拠 |
| General | uExterior Cell Buffer / uInterior Cell Buffer | 36 / 3 | セルのメモリ保持数 |
| General | uGridsToLoad | 5 | ロードするグリッド数（5x5） |
| General | uGridDistantCount / uGridDistantTreeRange | 25 / 15 | 遠景グリッド数と遠景木の範囲 |
| Grass | fGrassEndDistance / fGrassStartFadeDistance | 3000 / 2000 | 草の描画終端とフェード開始 |
| Grass | iMinGrassSize | 80 | 草の最小サイズ |
| Weather | bPrecipitation | 1 | 降雨既定オン |
| Audio | fDefaultMasterVolume ほか | 1.0 / 0.3(音楽) / 0.8(効果) | 音量既定値 |
| GamePlay | iDifficultyLevel | 50 | 難易度既定 |
| GamePlay | bSaveOnRest / bSaveOnTravel / bSaveOnWait | 1 | 自動セーブの既定 |
| Controls | fMouseSensitivity | 0.002 | マウス感度 |
| Controls | iLanguage | 0 | 0=英語、1=ドイツ語、2=フランス語、3=スペイン語、4=イタリア語 |
| Archive | 各 BSA 名 | Misc, Voices1/2, Sounds, Textures - Compressed, Meshes | Android 側で読み込む BSA の一覧（Textures は Compressed の 1 本のみ） |
| Archive | bInvalidateOlderFiles / bUseArchives | 1 / 1 | アーカイブ使用既定 |

### 12.2 所見

- 霧の終端は `fFarDistance`（10000）が基準。Android の霧開始は 0.35 x far と推定しており（第 11 章）、この値と整合する。
- `[Archive]` の BSA 名は、Android の BSA 読み込み対象の正典として使える。
- `Oblivion_default.ini` にはテクスチャ BSA が `Textures - Compressed` の 1 本しかなく、`Textures1` 等は含まれない。DLC 系 BSA は別管理（`analyze-dlc-bsa`）。
- 数値の多くは開発元の既定値であり、Android 側の既定値を変える際の基準になる。
- キー名に空白を含むもの（`bUse Shaders`、`iSize W`、`bCreate Maps Enable`）は読み込み側で空白を保持して照合する必要がある。
- `[Pathfinding]`、`[HAVOK]`、`[Debug]`、`[ShockBolt]`、`[Absorb]` などはデバッグや演出用で、移植の優先度は低い。

### 12.3 未確認

- 各キーを実際に読む関数（INI リーダー）の特定。Ghidra の文字列参照で追跡可能だが未実施。
- Android 側で各値が反映されているかの照合。

## 13. ボイス音声 BSA の解析

対象: `Oblivion - Voices1.bsa` / `Oblivion - Voices2.bsa`（Steam 版 `Data\`）。集計は `tmp\analyze_voices_steam.py`、出力は `tmp\voices_summary.txt`。

| アーカイブ | ファイル数 | 展開後サイズ | 内訳 |
|---|---|---|---|
| Voices1.bsa | 33,198 | 749.2 MiB | mp3 16,603 / lip 16,595 |
| Voices2.bsa | 44,582 | 956.2 MiB | mp3 22,295 / lip 22,287 |
| 合計 | 77,780 | 1,705.3 MiB | mp3 38,898 / lip 38,882 |

- 格納パスは `sound\voice\oblivion.esm\{種族}\{m|f}\{prefix}_{formID:08x}_{n}.{mp3|lip}`。
- 種族は high elf, breton, argonian, imperial, nord, redguard など。Voices1 は主に high elf・breton・argonian、Voices2 は imperial・nord・redguard。
- 圧縮フラグは全件 0（非圧縮）。
- BSA v103 で、ディレクトリ名・ファイル名を保持する。

### 13.1 Android 側の現状

- `dialogue/voice_sound_db.cpp` は `{formID:08x}_{n}` で mp3 を索引する。lip は対象外（`.mp3` 検索のみ）。
- `engine/renderer.cpp` の 2595〜2602 行で Voices1/2 と DLC Shivering Isles の BSA を読み込み、3481 行で索引を構築する。APK には含めない。
- lip（口形同期データ）は未使用。

### 13.2 音声再生システム（EXE 内部・直接調査 2026-10）

EXE（Steam 版）のオーディオは **3 系統** で構成される（import 一覧から確定）。

| 系統 | API | 用途 |
|---|---|---|
| DirectSound8 | `DirectSoundCreate8`（Ordinal_11） | 効果音・3D 音（Sounds.bsa の wav） |
| Bink（RAD ゲームツール） | `_BinkOpenDirectSound@4`, `_BinkOpen@8`, `_BinkDoFrame@4` 等 | 動画（.bik）の音声 |
| winmm | `mmioOpenA`, `mmioDescend`, `mmioRead` 等 | WAV リソース読み出し |

BGM は `Data\Music\Special\*.mp3`（`success.mp3`, `death.mp3`, `TES4Title.mp3`）、ボイスは BSA 内 `sound\voice\...mp3`（§13 参照）。`%s*.mp3` / `%s.lip` によりファイル名組み立て。

**DirectSound 初期化チェーン（確定）:**
- `FUN_00404a00`（アプリ初期化）が `param_1+0x24` にオーディオシステムを構築。
- `FUN_006abc80`（__thiscall）が DirectSound システム初期化:
  - `DirectSoundCreate8(0, &dev, 0)` でデバイス生成。
  - vtable +0x18: 協調レベル設定に相当（`param_2, 2`）、+0x10/+0x0c: バッファ生成。
  - `param_1[0x1e]` = primary buffer、`*param_1[3]` = 2D buffer caps 0x91。
  - マスター音量 `_DAT_00b161d8`（0x3f800000=1.0 / 0x41200000=10.0 の切替）。
  - `param_1[0xc0]`, `param_1[0xc1]` = `FUN_006abb00`/`FUN_006abb50`(0x25) 生成の **37 エントリ配列**（サウンドハンドル格納用、vtable PTR_FUN_00a7714c）。
- システム本体ポインタはグローバル `_DAT_00b3c214` に保持。`CoInitialize` で COM 初期化も行う。

Android 側は OpenAL（stub ヘッダ、デバイス無しなら Java MediaPlayer / SoundPool ブリッジへ）で再生しており、EXE の DirectSound8 再生パスに対応する。ハンドル配列（0xc0/0xc1）は Android 側のサウンドハンドル管理（SoundPool/ソースID）と類比。（原典: OpenAL。port の現状は docs/AUDIO_SYSTEM.md 参照）

### 13.3 lip（口形同期）フォーマット — 完全解読済み（2026-10）

`.lip` バイナリフォーマットは **EXE パーサ（FUN_00493f60 → 00493ed0 → 00493bd0 → 00493ad0）の静的解析と、
抽出済み 9,204 実ファイルの回帰検証で完全解読**した。詳細は `tmp/re_lip_format.md`。

- 先頭12B ヘッダ: `u32[0]=1`, `u32[1]=24+count*132`, `u32[2]=1`。
- 本体（ファイルサイズ−12）はトークンストリーム: 非0バイト→リテラル1B / 0x00→u16長ゼロラン3B。
- 展開後: `dword[0]=count`（キーフレーム数, 13〜548）, dword[1]=補助値, 以降 `count × 132B`。
- 各キーフレーム = **16 u32（配列A, 視素ウェイト）+ 17 u32（配列B, 補助）** = 0x40 + 0x44。
- 検証: 9,196/9,204（99.78%）が完全デコード成功。標準9,189/9,196 が `h1==24+count*132` 厳密一致。
- 例外 8 件（0.87%）: 空ファイル1 + ヘッダ先頭 0xFF の小型変種7。標準実装のみ対応で十分。
- 旧「20Bヘッダ+7B固定レコード」仮説は誤りで破棄。
- Android リップシンク実装時は 33 float/キーフレームをタイムラインへマッピングすればよい（要否は別途判断）。

### 13.3 ボイス mp3 と INFO の全数照合（完了 2026-10）

`tmp/re_voice_naming.md` に詳細。メイン本編 mp3 計 **38,898**（形式装着 38,772 ＋ 汎用グリーティング 126）。

- 形式 `{prefix}_{formID:08x}_{n}.mp3` の 38,772 件中 **38,500 件（99.3%）** の formid が INFO レコードに存在（INFO 応答ボイス確定）。
- 残り 272 行 / 140 distinct formid は INFO 非該当（REFR=145、マスター ESM 未検出=127）。クエスト外／アクター付きグリーティングと判断。
- **INFO には EDID サブレコードが無い**。接頭辞 `{prefix}` は DIAL／クエスト文脈の別名（例 `ms14_ms14returnhome`）であり、INFO の EDID 照合は原理的に不能。
- **応答番号 n はトピック（DIAL）累積番号**。例: INFO `0000566f` は TRDT=8 だが mp3 `_9` まで存在。単純 `n<=TRDT` チェックは 481 件を誤検出。
- Android の `{formID:08x}_{n}` 索引は {prefix} を検査しないため、本結論の影響を受けない（索引方式は正しい）。

### 13.3b 次の候補

- DLC Shivering Isles - Voices.bsa（452 MiB）の索引件数確認。
- 非 INFO（REFR 等）272 行と汎用グリーティング 126 件の再生経路調査。
- DIAL 側の `{prefix}` 生成則特定（Android 照合には不要、命名逆引き目的のみ）。
## 14. ESM / DLC BSA / ムービーの解析

### 14.1 Oblivion.esm（264.6 MiB）のレコード集計

`tmp\esm_survey2.py` で全グループを走査（TES4 の後、20 バイトのレコードヘッダ、20 バイトのグループヘッダ）。出力は `tmp\esm_survey.txt`。

| 種別 | レコード数 | 備考 |
|---|---|---|
| REFR | 1,025,617 | 配置参照 |
| CELL | 35,494 | 内部 1,855 / 外部 33,639 |
| LAND | 31,823 | 地形 |
| INFO | 19,278 | 会話応答。NAM1 テキスト付き 23,877 件（重複カウントあり） |
| DIAL | 3,817 | 会話トピック |
| NPC_ | 2,482 | 女性 778 / 必須 249、種族 15 種 |
| QUST | 390 | クエスト（ステージ INDX 2,516） |
| SPEL | 1,137 | SPIT.type: 0=602, 1=32, 2=74, 3=137, 4=292 |
| ENCH | 1,542 | 付与効果 |
| MGEF | 145 | 魔法効果 |
| WRLD | 84 | ワールドスペース |

注: 全レコード合計は 1,167,016 件、種別は 63 種。

### 14.2 DLC と Knights の BSA（v103）

`tmp\dlc_video_survey.py` の出力。`tmp\dlc_video_survey.txt` を参照。

| アーカイブ | ファイル数 | 展開後 | 主な内容 |
|---|---|---|---|
| DLCShiveringIsles - Voices.bsa | 19,089 | 430.9 MiB | mp3 9,548 / lip 9,541（非圧縮） |
| DLCShiveringIsles - Textures.bsa | 1,869 | 298.2 MiB | dds（圧縮） |
| DLCShiveringIsles - Meshes.bsa | 3,017 | 116.6 MiB | nif / lod / kf（圧縮） |
| DLCShiveringIsles - Sounds.bsa | 499 | 87.4 MiB | wav（非圧縮） |
| Knights.bsa | 4,810 | 162.8 MiB | mp3 2,279 / lip 2,275 / dds 142 |
| DLCBattlehornCastle.bsa | 388 | 8.7 MiB | mp3 164 / lip 164 |
| DLCFrostcrag.bsa | 49 | 16.4 MiB | dds / nif / wav |
| DLCOrrery.bsa | 90 | 15.8 MiB | dds 69 |
| DLCVileLair.bsa | 57 | 4.0 MiB | dds 31 / mp3 9 |
| DLCThievesDen.bsa | 65 | 2.0 MiB | mp3 26 / dds 8 |
| DLCHorseArmor.bsa | 46 | 3.8 MiB | mp3 16 |

Android 統合: ボイス索引は mp3 のみを対象にしているため、DLC の mp3 は `DLCShiveringIsles - Voices.bsa` と Knights.bsa を含めて対象かを確認する必要がある（未検証）。

### 14.3 ムービー（Data\Video\*.bik）

Bink 形式（ヘッダ "BIKi"）。フィールド順は size, frames, largest, frames, width, height, fps_num, fps_den。

| ファイル | 解像度 | フレーム数 | 再生時間 | サイズ |
|---|---|---|---|---|
| OblivionIntro.bik | 1280x720 | 3,461 | 115.5 s | 129.9 MiB |
| OblivionOutro.bik | 1280x720 | 1,739 | 58.0 s | 67.3 MiB |
| CreditsMenu.bik | 1280x720 | 1,712 | 57.1 s | 21.8 MiB |
| Map loop.bik | 1280x720 | 750 | 25.0 s | 14.3 MiB |
| Oblivion iv logo.bik | 1280x720 | 418 | 13.9 s | 16.0 MiB |
| bethesda softworks HD720p.bik | 1280x720 | 300 | 10.0 s | 0.7 MiB |
| game studios.bik | 1280x720 | 299 | 10.0 s | 5.7 MiB |
| 2k games.bik | 1280x720 | 180 | 6.0 s | 0.7 MiB |
| Oblivion Legal.bik | 1280x720 | 122 | 4.1 s | 0.8 MiB |

全て 29.97 fps。Android 側には `app/src/main/cpp/video/`（bink_video_player、video_decoder_jni、video_clip_manager）と `IntroVideoActivity.kt` があり、Bink 再生経路は実装済み。各動画の実機再生確認は未実施。

### 14.4 未検証事項

- ESM のレコード数は集計値。Android の ESM リーダーが全レコードを読めているかは未照合。
- NPC・QUST・SPEL の詳細フィールド（クエスト段階の内容、魔法効果の値）は今回は集計のみ。
- DLC の esp は `tmp\re_dlc_bsa.md` で調査済み（2026-10-11）。`DLCShiveringIsles.esp` は TES4 スタブ（85 B, レコード 0）で、SI 本体は `Oblivion.esm` に内包。実体のある 9 種（BattlehornCastle / Frostcrag / HorseArmor / MehrunesRazor / Orrery / SpellTomes / ThievesDen / VileLair / Knights）のレコード数を確定（合計 24,134 件、Knights.esp が最多 9,563）。
## 15. エフェクト/パーティクルとクレジットの解析

集計スクリプトは `tmp\effects_credits_survey.py`、出力は `tmp\effects_credits_survey.txt`。

### 15.1 EFSH（エフェクトシェーダー）レコード

Oblivion.esm の EFSH は 102 件。サブレコードは EDID 102、DATA 102、ICON 100、ICO2 100。

- DATA サイズ: 224 バイト 100 件、96 バイト 2 件。
- ICON（一次テクスチャ）: 14 種。最多は `Effects\ghostEffectMap.dds`（11）、次に `Fire\Lava\caustics_001.dds`（7）。ICON が空の 69 件は空文字列として集計（空の意味は未確認）。
- ICO2（二次テクスチャ）: 19 種。最多は `Magic\frostVapors.dds`（17）、`Magic\frostCloud.dds`（11）、`Fire\FireFlameParticle.dds`（7）。

DATA の 224 バイト各フィールド（フラグ、ブレンド、寿命、色）は未デコード。

### 15.2 Android 側との対応

- `app\src\main\cpp\engine\particle_system.h` は EmitterShape 7 種（POINT、SPHERE、BOX、CONE、CYLINDER、MESH、LANDSCAPE）と ParticleBlend 4 種（ALPHA、ADDITIVE、MULTIPLY、PREMULTIPLIED）を持つ。
- EFSH のテクスチャ 33 種（ICON + ICO2 の一意名）は、Android 側の対応テクスチャ有無を未照合。
- 次段階: DATA 224 バイトのデコードと、ICON/ICO2 のテクスチャ抽出。

### 15.3 クレジット（Data\Credits.txt）

- 501 行、cp1252 エンコーディング（UTF-8 では読めない）。
- コマンド: `<C:>` 144、`<X:>` 4、`<Y:>` 2、`<I:>` 4、`<J:>` 2、`<F:>` 2。
- 色は 2 種類（役職色 206,158,102,255 と本文色 235,213,174,255）。役職見出し 72 件、本文の名前・社名行 314 行。
- 使用フォント: 2。
- 画像 3 枚: tes_oblivion_logo.dds（512x128）、zenimax_media_logo.dds（512x128）、obliv_credscreen_logos-black.dds（512x64）。`menus\credits\` 配下に抽出済み（`tmp\extracted_menus_full\menus\`）。
- Android 側は `title_screen.cpp` に CREDITS 状態と自動スクロールがある。しかし `app\src\main` 内に Credits.txt 由来の本文（"Todd Howard" 等）は存在せず、表示テキストの供給元は未実装。
- Android 側の `assets\textures\ui\` には tes_oblivion_logo 系 2 枚のみ。zenimax_media_logo と obliv_credscreen_logos は未統合。

### 15.4 未検証事項

- Bethesda.TXT はインストールルート直下にあり（Data 内ではない）、ゲームデータではなくサポート連絡先（395 バイト）のテキストである。ゲーム機能には使われない。
- Credits.txt の `<X:>`/`<Y:>` 座標系と Android のスクロール座標の対応は未確認。
- EFSH DATA のフラグ値の意味（Flags バイト）は未デコード。ブレンド値は §15.5 で解読済み（描画上の意味は `tmp/re_efsh_blend.md`）。
### 15.5 EFSH DATA 224 バイトのデコード（xEdit 定義で検証済み）

- 出典: xEdit（TES5Edit）の `wbDefinitionsTES4.pas`（`matortheeternal/merge-plugins` ミラー、commit 309a23ce）。`tmp\wbDefinitionsTES4.pas` に保存。UESP は取得できなかった。
- 検証: `tmp\efsh_layout_check.py`。Oblivion.esm の 224 バイト EFSH DATA 100 件をフィールド順にデコードした。レイアウト合計は 224 バイトで一致。ブレンド列挙値（1〜11）、ブレンド演算（1〜5）は全件で有効範囲内。浮動小数は全件で有限かつ |x| < 1e4。違反 0 件。Membrane ZTest は全件 3。
- 旧 15.5 の「観察」（4 バイト単位の統計）は、この xEdit 順序で読み直すと対応づけできる。

| オフセット | フィールド（xEdit 名） | 型 |
|---|---|---|
| +0 | Flags（+1 バイトの Unused 3 を含む） | u8 + pad |
| +4, +8, +12 | Membrane Src Blend, Blend Op, ZTest | u32 ×3 |
| +16 | Fill Color（RGB + pad） | 4 バイト |
| +20 〜 +48 | Fill Fade In, Full, Fade Out, Persistent, Pulse Amp, Pulse Freq, Anim U, Anim V | f32 ×8 |
| +52 | Edge Fall Off | f32 |
| +56 | Edge Color（RGB + pad） | 4 バイト |
| +60 〜 +80 | Edge Fade In, Full, Fade Out, Persistent, Pulse Amp, Pulse Freq | f32 ×6 |
| +84, +88 | Fill Full Alpha Ratio, Edge Full Alpha Ratio | f32 ×2 |
| +92 | Membrane Dst Blend | u32 |
| +96 〜 +108 | Particle Src Blend, Blend Op, ZTest, Dst Blend | u32 ×4 |
| +112 〜 | Birth Ramp Up, Full, Ramp Down, Full Ratio, Persistent Ratio, Lifetime, Lifetime ±, Init Speed, Accel, Vel1-3, Acc1-3, Scale Key1/2, Scale Key1/2 Time | f32 ×19 |
| +188 〜 | Color Key1/2/3（RGB + pad） | 4 バイト ×3 |
| +200 〜 | Color Key1/2/3 Alpha | f32 ×3 |
| +212 〜 | Color Key1/2/3 Time | f32 ×3 |

- 注記: 上表の位置は xEdit の宣言順からの累積計算値（合計 224 バイト）。色は RGB 3 バイト + pad 1 バイトとして定義されている。
- Blend 列挙値の描画上の意味は解明済み（`tmp/re_efsh_blend.md`）。ブレンド列挙（1〜11）は OpenGL ブレンドファクタへ直接対応する（1=GL_ZERO, 2=GL_ONE, 3=GL_SRC_COLOR, 4=GL_ONE_MINUS_SRC_COLOR, 5=GL_SRC_ALPHA, 6=GL_ONE_MINUS_SRC_ALPHA, 7=GL_DST_ALPHA, 8=GL_ONE_MINUS_DST_ALPHA, 9=GL_DST_COLOR, 10=GL_ONE_MINUS_DST_COLOR, 11=GL_SRC_ALPHA_SATURATE）。
- 実データ 100 件の分布: SrcBlend はほぼ全件 SourceAlpha（GL_SRC_ALPHA 固定）。DstBlend は SourceInvAlpha（標準アルファ）と One（加算）の 2 値に集約。BlendOp はほぼ全件 Add。つまり EFSH の実際の描画は「通常アルファ」と「加算ブレンド」に大別される。
- Android 側: `ParticleBlend` enum（ALPHA/ADDITIVE/MULTIPLY/PREMULTIPLIED）は定義済みだが、`blendMode` は CPP で参照されておらず、描画は全ハードコードの標準アルファ。EFSH の加算ブレンド（Dst=One）は未反映。
- 未確認: 色のバイト順の実機での見た目確認。
- 96 バイト 2 件は別レイアウトの可能性があり、今回は未分析。
## 16. ESM world icon extraction (ICON = Clutter\...)

- Source: ICON subrecords in Oblivion.esm, 366 unique `Clutter\` paths (of 1419 total ICON paths).
- Lookup: `textures\menus\icons\clutter\<name>` in base BSAs, falling back to `textures\menus80\icons\clutter\<name>` (used by DLCShiveringIsles - Textures.bsa).
- Result: 366 / 366 located. 306 from Oblivion - Textures - Compressed.bsa, 60 from DLCShiveringIsles - Textures.bsa. 0 decode failures.
- Output: `tmp\world_icons\` (366 PNG, RGBA, from DDS via dds_decode).
- Script: `tmp\extract_world_icons_v2.py`.
- Note: the 60 DLC-only icons are present only when the Shivering Isles DLC is installed.

> Addendum (2026-10-08): Headless Ghidra (project program Oblivion.exe) found zero direct references to FUN_0080d110. Its caller is likely an indirect call (vtable or function pointer), so the upstream writer of piVar2[0x56..0x59] is still unidentified.

## 17. NPC AI（プロセス／パッケージ）— 2026-10-10 追記

解析対象: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（PE image base 0x400000、.text 0x401000-0xa27dff、.rdata 0xa28000-0xb019ff、.data 0xb02000-0xbabc1b）。

### 17.0 AI プロセス本体と RE カバレッジ（確定・2026-10-10）

- **RE カバレッジ数値**: Ghidra の本 EXE の関数総数は **22,295**（実測）。本レポートで RE 識別・命名済みの関数はその一部（描画 / シェーダ / AI / オーディオ / セーブ等）。AI 系は §17〜§18 で対応を体系化。
- **AI プロセス vtable: `0xa72d64`**。AI プロセス本体の更新入口は `UpdateAiProcess`（`0x6588c0`）。
- **AI 更新ディスパッチ: `AiUpdateDispatch`（`0x649340`）**。選択専用であり、種別実行本体は含まない（§17.8）。
- **手続き種別名表: `0xB12988`（33 エントリ）**。種別バイト `package+0x20` をインデックスとする（§17.1）。
- **`FUN_005ebb30`（アクター単位 AI プロセス更新、1601 バイト）**: レベル別リストを走査し、AI レベルに応じてプロセスを差し替える。種別 5（Wander）のパッケージに対し `process+4` をクリアするフローを確認（§17.5 参照）。

### 17.1 AI手続き種別テーブル（0xB12988、33エントリ）

パッケージの種別バイト（`package+0x20`）を添字にした文字列テーブル。`tmp\ai_procedure_types.txt`。

| idx | 名称 | idx | 名称 | idx | 名称 |
|---|---|---|---|---|---|
| 0 | Find | 11 | CastMagic | 22 | MountHorse |
| 1 | Follow | 12 | Combat | 23 | DismountHorse |
| 2 | Escort | 13 | CombatLow | 24 | DoNothing |
| 3 | Eat | 14 | Activate | 25 | CastTargetSpell |
| 4 | Sleep | 15 | Alarm | 26 | CastTouchSpell |
| 5 | Wander | 16 | Flee | 27 | VampireFeed |
| 6 | Travel | 17 | Trespass | 28 | Surface |
| 7 | Accompany | 18 | Dialogue | 29 | SearchForAttacker |
| 8 | UseItemAt | 19 | Spectator | 30 | ClearMountPosition |
| 9 | Ambush | 20 | ReactToDead | 31 | SummonCreatureDefend |
| 10 | FleeNotCombat | 21 | GetUp | 32 | MovementBlocked |

### 17.2 データレイアウト

- `Actor + 0x58` が AI プロセス。プロセス `+8` が現在のパッケージ。パッケージ `+0x20` が種別バイト、`+0x1c` がフラグ（bit 0x14 / 0x15 / 0x17）、`+0x24` がポインタ。
- プロセス vtable の主要スロット: `+8` レベル取得（0=高 / 1=中高 / 2=中低 / 3=低、Base=0。**【訂正 2026-10-28 (V143)】** 旧「0=高 / 1=中 / 2=低」は 3(Low) を欠いた記載）、`+0x18` update(actor, flag)、`+0x174` 現在パッケージ取得、`+0x178` 設定、`+0x184` パッケージ取得、`+0x194` 状態更新、`+0x36c` **状態バイト取得**（**【訂正 2026-10-28 (V143)】** 旧「種別取得」および旧 GT 名「GetFormType」は誤り — `[process+0x11D]` の**状態バイト**（High/MidHigh のみ、セーブ保存される可変値 0/1/4/5/6/9、update ゲートは 0/4/9 のときのみ続行）。formType は `TESForm+4` の非仮想 byte）、`+0x394` / `+0xbc` / `+0x38c` 状態リセット、`+0x21c` リセット、`+0x594` パッケージ開始。
- アクター vtable: `+0x170` 基本NPC取得、`+0x380` 乗騎/対象、`+0x44` 種別判定。
- グローバル: `DAT_00b333c4` = プレイヤーアクター、`DAT_00b33a98 + 0xcd4` = フラグ。

### 17.3 パッケージ選択チェーン（検証済み）

1. `FUN_00569020(actor, bool)` — アクターのパッケージリストから最良のパッケージを選択する。判定は `FUN_0056a950` / `FUN_00568eb0`。デバッグ文字列 `"%s Picked Package %s (%s)"`（`0x5691xx`）を出力。
2. `FUN_00648e40(process, actor)` — パッケージリストの再取得。`FUN_005e0330` → `FUN_00468670` → `FUN_005e02e0` 経由でレベル別リスト（`+0x68` / `+0` / `+0xc` / `+0x18`）をたどる。
3. `FUN_00649340`（別名 `AiFindPackageMid`）— 現在パッケージの切替。旧パッケージの終了処理（`FUN_005eae70`）と vtable `+0x594` / `+0x21c` / `+0x38c` / `+0xbc` / `+0x394` のリセットを行う。`process+0xf` / `+0x10` のリストを消化する。
4. `FUN_00629b70` — アクター更新ラッパー。`vtbl+0x36c` が 0 / 4 / 9 の場合のみ本体を実行するゲート構造。
5. `FUN_006588c0` — `FUN_00649340` を `+0x90` のキャッシュ付きでラップ。

### 17.4 レベル別リスト管理

- `FUN_00673a90` / `FUN_00674550`（thiscall、管理オブジェクト）— レベル 0 は `+0x68`、1 は `+0`、2 は `+0xc`、3 は `+0x18` のリストにアクターを振り分ける。レベルは `FUN_00659a00`（プロセス vtable `+8` を呼ぶ）で取得。
- `FUN_0067b260` = リスト追加、`FUN_0065c620` = リストからの削除（単純な連結リスト操作）。

### 17.5 種別専用ハンドラ

| 関数 | 意味 |
|---|---|
| `AiPackage_IsDialogue`(`FUN_005e6b40`) | IsDialogue（種別 0x12） |
| `FUN_005e6b70` | IsSpectator（種別 0x13） |
| `FUN_005e6ba0` | IsAlarm（種別 0xf） |
| `AiPackage_IsSurface`(`FUN_005e6fe0`) | IsSurface（種別 0x1c） |
| `AiPackage_IsEatType5`(`FUN_005e6fa0`) | IsEat 系（種別 0x3 + 型条件表 `PTR_DAT_00b152b0[pkg+0x18]==5`） |
| `FUN_005e6cd0(actor, flag)` | IsFleeing（0x10 / 0xa / 条件付き 0xd）、呼出元 16 |

- **種別述語クラスタ（確定・2026-10-11）**: `actor+0x58` → パッケージ vtable `+0x184`/`+0x180`（アクセス演算子）→ `pkg->type`（`[[pkg]+0x20]`）を検査する短小関数群（35〜150 バイト）が 0x5e6000〜0x5e7000 に密集する。これらは「単一 executor の case」ではなく **選択系の述語ハンドラ** で、§17.8 の実行モデル (a) に該当。`AiPackage_IsEatType5` は型バイト 0x3 に加え `PTR_DAT_00b152b0[pkg+0x18]==5` を要求する複合条件。
| `FUN_005eb400` | Travel（種別 6）位置ヘルパー |
| `FUN_005ebb30` | アクター単位の AI プロセス更新（1601 バイト）。レベルに応じてプロセスを差し替え、種別 5（Wander）で `process+4` をクリア |
| `FUN_00601b80` | パッケージ変更/停止。種別 0x12 / 0x17 / 0x1e をスキップ、種別 4（Sleep）と `pkg+0x1c` フラグを処理 |
| `FUN_005eae70` | パッケージ終了処理。種別 0x16（MountHorse）/ 0x11（Trespass）に専用分岐 |
| `FUN_005e9e70` | アクター状態リセット |
| `FUN_005e4b00` / `FUN_005e4fc0` | アクター保有リスト（`+0x58` など）の走査 |

### 17.6 種別バイト比較サイト

`tmp\ai_switch.txt`（約 133 行）。`CMP byte ptr [reg+0x20], imm` と 0x20 エントリの switch ジャンプテーブルを走査した結果。主なサイト: Combat 0xc @ 0x5e619e / 0x61d469 / 0x624e0b、Dialogue 0x12 @ 0x5e6b57 / 0x601815、Flee 0x10 @ 0x5e6cea / 0x5eff4e、Alarm 0xf @ 0x5e6baa、Sleep 4 @ 0x601d94、Wander 5 @ 0x5ebc9b、Travel 6 @ 0x5eb44d。

### 17.7 種別名テーブルの参照元（表示コード）

`0x63b6f7` / `0x649f1c` / `0x6581f7` などは種別名を sprintf で整形するデバッグ/UI コードであり、実行処理ではない。関数 `FUN_0063a210` / `FUN_006497f0` / `FUN_00659010` / `FUN_00657cc0` を定義済み。

### 17.8 パッケージ実行モデル（検証済み・2026-10-11）

`AiUpdateDispatch`（`FUN_00649340`、改名済み・確定）は **選択専用** であり、種別ごとの実行本体は含まない。実行はパッケージ・サブクラスの vtable 上書きと、種別ファクトリ関数群が担う。

- **パッケージ基底 vtable: `0xa6743c`**。基底 ctor `FUN_00568e10` が vtable を設置し `+1` に `0x3d` を書く。主要スロット: `+0x00`=0x60d0a0（破棄口）、`+0x10`=0x568e90（スカラ削除破棄 ct・`FUN_00568640` → free）、`+0x14`=0x568730、`+0x18`=0x569140、`+0x1c`=0x566530。`+0x10` は旧パッケージの終了/破棄に使われる。
- **パッケージ設置関数 `FUN_005f1590`（thiscall, actor, newPkg, flag）**。新パッケージの種別バイト `newPkg+0x20` を読み、変更が必要なら旧パッケージの vtable `+0x10` を呼んで終了し、`process+8` へ新パッケージ、`process+4=0` を設置。`FUN_005660a0`（`pkg+0x1c` の bit0xb 判定）+ `FUN_00566830` で後始末。
- **種別ファクトリ（基底 ctor `FUN_00568e10` の呼出元 = 34 個）**。例 `FUN_005f5170`: タイプ 0xe/0xd（Alarm 系）を `AiPackageSetType` で設定、`+0x18=3`、0xc バイトのサブオブジェクト 2 個（ctor `FUN_005696b0` / `FUN_00569e40`）を追加し、`FUN_005f1590` で設置。ファクトリ群: 0x5f5170 / 0x5f5730 / 0x5f5870 / 0x5f59e0 / 0x5f7cf0 / 0x5f7ec0 / 0x5f8000 / 0x5f80d0 / 0x5f8170 / 0x5f94b0 / 0x5f9eb0 / 0x606860 / 0x6068d0 / 0x60ec60 / 0x611d70 / 0x612240 / 0x61bb60 / 0x625d00 / 0x625d80 / 0x627490 / 0x631dc0 / 0x631ec0 / 0x643e30 / 0x646020（複合ビルダ）/ 0x660760 / 0x66cc40 / 0x6765f0 / 0x67c260 / 0x67d300 / 0x67d3a0 / 0x692430 / 0x6a40b0。
- **実行モデル結論**: 33 種別を一括 switch する「単一 executor」は存在しない。種別ごとの挙動は (a) 選択系の種別述語ハンドラ（§17.5 の `AiPackage_IsDialogue` / `FUN_005e6ba0` IsAlarm / `AiPackage_IsSurface` / `AiPackage_IsEatType5` / `FUN_005e6cd0` IsFleeing など）と (b) パッケージ・サブクラス vtable 上書き＋種別ファクトリが担う。`PTR_DAT_00b152b0` は関数表ではなく、`pkg+0x18` を索引とする *.data* の種別条件表（4 バイト値、0x2c=44 と比較）。

- **種別ファクトリ ↔ 種別番号 対応表（確定・2026-10-11）**: 各ファクトリの ctor が `AiPackageSetType(N)` により **型バイトを `[[this+8]+0x20]` へ書き、その値が AI 手続き種別名表 `0xB12988`（33 エントリ）のインデックス** になる。番号 == 手続き種別インデックス。

  | 種別番号 | 手続き種別名（0xB12988） | ファクトリ（`AiPackageSetType` 直接） |
  |---|---|---|
  | 0x00 | Find | `0x5f5170` |
  | 0x01 | Follow | `0x631ec0` / `0x643e30`（参照検索 variant） |
  | 0x05 | Wander | `0x6765f0` |
  | 0x06 | Travel | `0x631dc0` / `0x660760` |
  | 0x0c | Combat | `0x61bb60` |
  | 0x0d | CombatLow | `0x646020`（複合ビルダ） |
  | 0x0f | Alarm | `0x60f250` |
  | 0x10 | Flee | `0x627490` |
  | 0x11 | Trespass | `0x67d3a0` |
  | 0x12 | Dialogue | `0x60eee0` |
  | 0x13 | Spectator | `0x67c260` |
  | 0x14 | ReactToDead | `0x5f9eb0` |
  | 0x15 | GetUp from Chair/Bed | `0x5f7ec0` |
  | 0x16 | Mount Horse | `0x612240` |
  | 0x17 | Dis-mount Horse | `0x611d70` |
  | 0x18 | Do Nothing | `0x5f8000` / `0x6a40b0`（companion 空スロット） |
  | 0x19 | Cast Target Spell | `0x5f59e0` |
  | 0x1a | Cast Touch Spell | `0x5f5870` |
  | 0x1b | Vampire Feed | `0x60ec60` / `0x66cc40` |
  | 0x1c | Surface | `0x5f5730` |
  | 0x1d | Search for Attacker | `0x5f94b0` |
  | 0x1e | Clear Mount Position | `0x5f80d0` |
  | 0x1f | Summon Creature Defend | `0x5f8170` / `0x692430` |
  | 0x20 | Movement Blocked | `0x5f7cf0` |

- **種別なしサブクラスファクトリ**（自前 vtable、`SetType` を直接呼ばず親族の一部）:
  - `0x606860` / `0x6068d0` — vtable `0xa6ef94`、`+0xf` に 8 バイトサブオブジェクト → **種別 0x0f（Alarm 系）**。
  - `0x625d00` / `0x625d80` — vtable `0xa7151c`、後者は `FUN_0060eee0`（Dialogue/0x12）から生成 → **種別 0x12系**。
  - `0x67d300` — vtable `0xa747bc`、`+0x13=-1`、`+0x14=1` → **種別 0x11系（Trespass）**。

- **種別ディスパッチャ `FUN_00463ec0`（確定）**: パッケージファクトリ自体ではなく、`switch(param_3)` でサブファクトリを選択（case 0xc→`0x61bb60` / 0xf→`0x606860` / 0x10→`0x627490` / 0x11→`0x67d300` / 0x12→`0x625d00` / default→基底`FUN_00568e10`）。呼出元: `FUN_00426a90` / `FUN_0060d3c0` / `FUN_006564c0`。
- **`FUN_00447df0`は除外**: TESDataHandler のフォーム生成ディスパッチャ（case 0x3d で `FUN_00568e10`=AI 基底を生成。他 case は別 TESForm）。

補足: 旧記載 `FUN_005f5170` の「0xe/0xd」（Alarm 系）は誤りで、`FiPackageSetType(0)`=Find を確定。`FUN_00569ee0/0x569ed0/0x569e90/0x569ec0` は種別セッターではなくパラメータ（`+4` 等）セッター。

### 17.9 未解決事項

- (解決済み) 種別バイトの書き込み箇所。`AiPackageSetType`（`0x5661e0`）が **`[[this+8]+0x20]`** へ書く。基底 ctor 走査 218 件は vtable 一致なしだったが、型バイトは ctor 直接書込ではなく `AiPackageSetType` 経由であることを確定。
- (解決済み) 種別ファクトリ 34 個 ↔ 種別番号 0..0x20 対応表の完全決定（§17.8）。重複種別（1/6/0x1b/0x18/0x1f）は variant ファクトリ。`0x447df0`（TESForm 生成）と `0x463ec0`（種別ディスパッチャ）は除外確定。
- `PTR_DAT_00b152b0` の各エントリが指す *.data* 構造（00b150d4〜00b152a8 の 44 個）の内容確認。
- 34 個のファクトリ各自の vtable と、基底 `0xa6743c` からの差分スロット（= 種別固有実行）の抽出。

## 18. ESM PACK / PKDT の実形式（検証済み）

対象: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Data\Oblivion.esm`（277,504,985 バイト、TES4 ヘッダ 744 バイト、最初のトップレベル GRUP は offset 764）。

### 18.1 レコード走査手順

1. オフセット 20 の TES4 ヘッダサイズを読み、その直後からトップレベル GRUP 列が始まる。
2. **レコードは GRUP 内にネストする。** トップレベルのみを走査すると PACK は 0 件になる。GRUP（`GRUP` + u32 サイズ + 4 バイトラベル + i32 グループ型）を再帰的に降下する必要がある。
3. 再帰降下の結果: **レコード 36,536 件 / 56 種別 / PACK = 7,209 件**。
4. レコードヘッダは `4 バイトタグ + u32 データサイズ + u32 フラグ + u32 formID + u32 タイムスタンプ + u16 バージョン + u16 不明`（計 20 バイト）。フラグ bit 0x00040000 は圧縮（先頭 4 バイト = 展開後サイズ）。
5. サブレコードは `4 バイトタグ + u16 サイズ + データ`。

### 18.2 PACK レコードのサブレコード頻度

| タグ | 件数 | 意味 |
|---|---|---|
| PKDT | 7209 | パッケージ本体（型・フラグ・時刻制約） |
| PSDT | 7209 | スケジュール日付 |
| EDID | 7202 | エディタ ID |
| PLDT | 6576 | 場所 | 
| CTDA | 6172 | 条件 |
| PTDT | 1776 | 対象 | 
| CTDT | 18 | 条件データ |

PACK レコードのフラグは全件 0（= 非圧縮）。

### 18.3 PKDT の実レイアウト（2 形式）

PKDT には長さの異なる **2 形式** が混在する。

| 形式 | 件数 | formID 範囲 | 型バイト位置 | レイアウト |
|---|---|---|---|---|
| len8（現行） | 6,648 | 0x85C – 0x18D801 | **byte[4]** | u32 flags + byte[4]=type + byte[5]=hour + byte[6]=day + byte[7]=month |
| len4（旧形式） | 561 | 0x346B – 0x36363 | **byte[2]** | byte[0..1]=flags + byte[2]=type + byte[3]=hour |

- len4 の formID は全件 mod index 0 かつ GRUP PACK 内で、Creation Set 系の初期編集データと推定。len8 は現行ツール出力。
- 実例: `MS31LynchWander` = `00 00 05 00`（type=5=Wander）、`aaaDefaultStayAtCurrentLocationSkipFallout` = `11 10 06 00`（type=6=Travel）、`MS31MinxWander` = `00 00 05 61`（type=5、hour=0x61）。

### 18.4 型バイト位置の統計的確定

EDID 名のトークンから期待型を推定し、各バイト位置と突き合わせた一致率（`tmp\pkdt_offset_test.py`）:

| PKDT len4 (n=561、期待型が推定できた 414 件) | | PKDT len8 (n=6648、3,671 件) | |
|---|---|---|---|
| byte[0] | 4.3% | byte[0] | 5.5% |
| byte[1] | 4.3% | byte[1] | 4.4% |
| **byte[2]** | **67.6%** | byte[2] | 7.9% |
| byte[3] | 2.9% | byte[3] | 9.2% |
| | | **byte[4]** | **82.3%** |
| | | byte[5] | 5.6% |

正しいオフセットだけが突出し、他は 10% 未満（偶然水準）。長さごとに型バイト位置が異なることを統計的に確定した。

### 18.5 型値と EXE の 33 エントリ表との一致

PKDT の型値は 12 種（0..11）で、**`0xB12988` の 33 エントリ AI 手続き型名テーブルの先頭 12 エントリと完全一致**する。EDID 名（Wander / Patrol / Eat / Sleep / Escort / Follow / Accompany / Flee / Cast 等）との相関で検証済み。

| 値 | 型名 |
|---|---|
| 0 | Find |
| 1 | Follow |
| 2 | Escort |
| 3 | Eat |
| 4 | Sleep |
| 5 | Wander |
| 6 | Travel |
| 7 | Accompany |
| 8 | UseItemAt |
| 9 | Ambush |
| 10 | FleeNotCombat |
| 11 | CastMagic |

したがって §17.2 で観測したアクタープロセス `+0x20` の型バイトは、**ESM の PKDT から供給される**ことが確定した（ソースと消費側が同一の索引空間を共有する）。

### 18.6 Android 実装との差分（要修正）

`app\src\main\cpp\assets\esm_reader.h` / `esm_reader.cpp` の AI パッケージ解析は実形式と一致しない。

| 項目 | Android 現状 | 実 EXE / ESM |
|---|---|---|
| サブレコード | `AI_A` / `AI_E` / `AI_F` / `AI_T` / `AI_W` / `AI_PK` という独自スキーム | `PKDT` / `PSDT` / `PLDT` / `PTDT` / `CTDA` / `CTDT` / `EDID` |
| 型 enum | `AIPackageType`（FIND=1 起点 15 値）、`ai::PackageType`（独自 16 値順） | 0 起点 12 値（上表）、EXE の 33 エントリ表と同一 |
| PKDT 解釈 | 独自 | len8 = 型 byte[4]、len4 = 型 byte[2]（長さで分岐） |

修正方針: `decodeNPC` の AI サブレコード解析を実 PACK 形式（`PKDT`/`PLDT`/`PTDT`/`PSDT`/`CTDA`）に置き換え、型 enum を 0 起点の上表に合わせる。長さ 8 と 4 の両 PKDT を扱う必要がある。

### 18.7 EXE 側 PKDT ローダー（実測で確定）

EXE 内の `PKDT` 文字列は `0x5664df` と `0x5665af` の 2 箇所のみで、いずれも同じ関数を指す。

| アドレス | 関数 | 役割 |
|---|---|---|
| `0x566530` | `AiPackageReadSubrecords` | PACK のサブレコードを読み分ける本体 |
| `0x5664d0` | `AiPackageLoadSave` | ロード/セーブ共通エントリ。`FUN_0046ae40(0x54444b50, package + 0x1c, 8)` で PKDT 8 バイトを `+0x1c` へ直接読み込む |
| `0x5661e0` | `AiPackageSetType` | 型セッター。**`*(char*)(package + 0x20) = packageType`** |

`AiPackageReadSubrecords` の PKDT 分岐（デコンパイル実測）:

```c
else if (tag == 0x54444b50) {              // 'PKDT'
  if (*(int *)(param_2 + 0x254) == 4) {     // サブレコード長 4
    FUN_00450c20(&local_18, 4);
    param_1[7] = local_18 & 0xffff;         // flags = u16
    FUN_005661e0((int)local_18._2_1_);      // type  = byte[2]   ★
  }
  else if (*(int *)(param_2 + 0x254) == 8) { // サブレコード長 8
    FUN_00450c20(&local_20, 8);
    param_1[7] = local_20;                   // flags = u32
    FUN_005661e0((int)(char)local_1c);       // type  = byte[4]   ★
  }
  else {
    FUN_004a7a60("File '%s' contains package data of unrecognized type.", param_2 + 0x1c);
    param_1[7] = 0;
  }
}
```

**この分岐が Python 側の統計解析（18.3 / 18.4）と完全に一致する。** 長さ 4 のとき型は `byte[2]`、長さ 8 のとき型は `byte[4]`。長さが 4 でも 8 でもない場合は警告を出して型 0 に落とす。

`package + 0x1c` の 8 バイトがそのまま PKDT バッファであり、`AiPackageSetType` が `+0x20` に型バイトを書く。したがって:

```
Oblivion.esm  PACK/PKDT (byte[2] or byte[4])
        │  AiPackageReadSubrecords
        ▼
package + 0x1c  (PKDT 生 8 バイト)
        │  AiPackageSetType
        ▼
package + 0x20  (型バイト = 0..32 の 33 エントリ表索引)
        │  §17.2 / §17.6 の全比較サイト
        ▼
プロセス種別ディスパッチ
```

`AiPackageSetType` は型に応じてサブオブジェクトを割り当てる（`FUN_00401f00(0xc)` + `FUN_00569e40` / `FUN_005696b0`）。型 3..6 では `+0x28` を、型 7 では `+0x24` をいったん解放してから作り直す。呼出元は 31 件で、ESM ローダーだけでなく種別別ハンドラ（`FUN_005f5170` / `FUN_005f5730` / `FUN_005f5870` / `FUN_005f59e0` / `FUN_005f7cf0` 系など）からも呼ばれる。

未確定だった「種別バイトの書き込み箇所」（§17.8）は、**ESM の PKDT 読み込み時に `AiPackageSetType` 経由で書かれる**ことで確定した。

### 18.8 検証スクリプト

| ファイル | 役割 |
|---|---|
| `tmp\pack_scan3.py` | 再帰 GRUP 走査で PACK = 7209 を確立 |
| `tmp\pkdt_hist2.py` | PKDT 全件のバイト別ヒストグラム（len4 / len8 の 2 形式を特定） |
| `tmp\pkdt_types.py` | EDID 相関で byte[4] が 33 エントリ表索引と一致することを確定 |
| `tmp\pkdt_len4dump.py` | len4 の実 PKDT 生バイトを出力（型 = byte[2] の根拠） |
| `tmp\pkdt_variant.py` | len4 / len8 の formID・GRUP・フラグ分布 |
| `tmp\pkdt_offset_test.py` | 型バイト位置の統計的確定（18.4 の表を生成） |

### 17.10 戦闘システム（Combat AI）— 2026-10-11 追記

`re-combat` の初期調査。戦闘は AI パッケージ種別 0x0c（Combat）の中核。

| 関数 | 役割 |
|---|---|
| `AiPackageCombat_Create`（0x61bb60） | Combat AI パッケージファクトリ。サブオブジェクト vtable `0xa70a14`、`AiPackageSetType(0xc)`、find サブオブジェクト2個を生成 |
| `CombatEngine_EngageInit`（0x616190） | 戦闘エンゲージ初期化。対象アクタの戦闘条件（距離・生命）を検証して参戦 |
| `CombatEngine_CollectTargets`（0x61b190） | 戦闘対象の収集。世界内アクタ・パーティローダを走査して `0x61b190` で対象を確定 |
| `Combat_GetActorDistance`（0x4d7e90） | アクタ間距離取得（vtable+0x174 の位置取得を使用、`FUN_004d7e30` 経由） |
| `Combat_IsAlerted`（0x614290） | 攻撃性状態判定。`FUN_006135f0`（戦闘状態）+ `FUN_005e0530`/`FUN_005e1cb0`（感知判定）が非戦闘なら +0x174 のアラートフラグを返す |
| `Combat_GetAttackRange`（0x6142d0） | 攻撃レンジ（最適距離/最大距離）を返す。状態 0xd の接近・`FUN_00612d60`（選択武器）に応じて、`DAT_00b37110/0x37118`（デフォルト射程、接近 1000/2000.0 等）から決定。デバッグ文字列 `Attack Range: %.2f(optimal) %.2f(max)` を使用 |
| `Combat_GetAttackReach`（0x615520） | 攻撃到達距離ゲッター。+0x188 にキャッシュ。param_1+0x70（状態）で分岐：0/3/0xd=武器range×`vtable+0xec`、1=魔法、2/4=遠隔（`Combat_GetAttackRange`）、from vtable+0x26c |
| `Combat_GetCurrentTarget`（0x6135f0） | 戦闘対象リスト（param_1+0x40）から現在の有効ターゲットを返す。空エントリは線形削除・解放 |
| `Combat_MeleeEngageCheck`（0x6191b0） | 近接戦闘のエンゲージ判定。リーチ（`Combat_GetAttackReach`）と対象距離（`FUN_00615980`）を比較し、攻撃遷移（param_1+0x74=3, +0x78=1）または突進移動を判断 |

**構造所見**
- 攻撃距離属性 `+0x188`（リーチ）/`+0x184` は本クラスタで算出・キャッシュされる。状態 `param_1+0x70`（0..4, 0xd）で近接/遠隔/魔法を切替、`vtable+0x26c`（武器range）、`vtable+0xec`、`vtable+0x144/0x148`（乗算係数）を使用。

**構造所見**
- `AiPackageCombat_Create` はベース ctor（`FUN_00568e10`）→ find サブオブジェクト（`FUN_005696b0`/`FUN_00569e40`）→ `FUN_00616190` による戦闘初期化の順。vtable `0xa70a14` の先頭起動スロット 2 つは `0x60d0a0`（no-op）で、パッケージ終了/状態遷移は別経路。
- `CombatEngine_EngageInit`（0x616190）は「param_1+0x3c の対象」「param_2 のアクタ」を比較し、`DAT_00b333c4`（プレイヤ）判定、参戦距離（`Combat_GetActorDistance`）、アジテーション閾値を確認。参戦時は 0x14 バイトの戦闘イベント（`FUN_00401f00(0x14)`）を作成し `FUN_00416650` でスケジュール。
- `CombatEngine_CollectTargets`（0x61b190）は (1) 世界 파티ローダ走査、(2) パーティアイテム、(3) アクタ、と複数ルートでターゲットを収集。`FUN_004d8950`/`FUN_004d88f0` でパーティを列挙、`FUN_009832e6` で formID 解決。
- `Combat_IsAlerted` が参照する `FUN_006135f0`（戦闘状態マシン）がダメージ計算への入り口になる可能性が高い（要続行）。`FUN_006142d0` は参照18個と戦闘AI実体の候補。

**未解決**
- 物理ダメージ計算は **§17.11 で確定**。魔法効果適用（マジカ・エンチャント）と HP 減算の実装箇所は未解読。
- ヒットイベント処理（`FUN_00416650` スケジュール先）を追う必要がある。
- マズル/射線（raycast）判定の関数（`FUN_004d7e90` 周辺）は要確認。

### 17.11 物理ダメージ計算式（確定）— 2026-10-11 追記

`re-combat` の核心成果。**近接・物理ダメージの計算式が完全に確定した。**

#### 17.11.1 ダメージ式 `Combat_CalcMeleeDamage`（0x547070）

```
float Combat_CalcMeleeDamage(
    int   baseSkill,        // param_1: 基礎スキル値（0..100）
    int   luck,             // param_2: 運 (Luck) 属性値
    float skillRatio,       // param_3: スキル寄与率 (0..1)
    float fatigueRatio,     // param_4: 疲労率 (0..1)
    float weaponCondition,  // param_5: 武器コンディション (0..1)
    float weaponDamage,     // param_6: 武器の基本ダメージ
    float multiplier,       // param_7: 外部倍率（パワーアタック・スニーク等）
    int   useWeapon)        // param_8: 0 以外で武器倍率を適用
{
    float skill   = Actor_CalcSkillWithLuck(baseSkill, luck);   // 0..100 クランプ
    float dmg     = weaponDamage * fDamageWeaponMult;          // 0xb36dd8
    float skillF  = fDamageSkillMult * skillRatio + fDamageSkillBase;            // 0xb36de8 / 0xb36de0
    float strF    = fDamageStrengthBase + fDamageStrengthMult * (skill * 0.01);  // 0xb36e00 / 0xb36e08
    float condF   = 1.0;                                       // 既定
    if (useWeapon != 0) {
        clamp(weaponCondition, 100);
        condF = weaponCondition * 0.01 * fDamageWeaponConditionMult
              + fDamageWeaponConditionBase;                    // 0xb36df8 / 0xb36df0
    }
    float fatF = (fatigueRatio == 1.0) ? 1.0
                                       : Combat_GetFatigueDamageMult(fatigueRatio);  // 0xb37530/0xb37538

    return skillF * dmg * strF * condF * fatF * multiplier;
}
```

デコンパイル原文（要旨）:

```c
fVar5 = Actor_CalcSkillWithLuck(param_1, param_2);            // 0..100 クランプ済み
fVar1 = param_6 * _DAT_00b36dd8;                              // 武器ダメージ
fVar2 = _DAT_00b36df8 * param_3 + _DAT_00b36df0;              // スキル寄与
fVar3 = _DAT_00b36de0 + _DAT_00b36de8 * fVar5 * 0.01;         // 属性寄与
if (param_5 > 100.0) param_5 = 100.0;
fVar4 = param_5 * 0.01 * _DAT_00b36e08 + _DAT_00b36e00;       // 武器コンディション寄与
fVar5 = (param_8 == 0) ? Combat_GetFatigueDamageMult(param_4) : 1.0;
return fVar2 * fVar1 * fVar3 * fVar4 * fVar5 * param_7;
```

**乗算構造**: 「スキル寄与 × 武器ダメージ × 属性(筋力)寄与 × 武器コンディション寄与 × 疲労寄与 × 外部倍率」。各要素は GameSettings で個別に調整可能な線形式であり、Android 移植側の `CombatManager` はこの乗算チェーンをそのまま再現すればよい。

#### 17.11.2 グローバル設定変数のアドレス対応（確定）

`.ini` / GameSetting 名は設定登録コード（`0x009e8cxx` / `0x009eaaxx` / `0x009ebxxx`）の
`MOV ECX, <変数アドレス>` + `PUSH <設定名文字列>` の組から逆引きした。

| アドレス | 設定名 | 用途 |
|---|---|---|
| `0x00b36dd8` | `fDamageWeaponMult` | 武器ダメージ倍率（既定 1.0） |
| `0x00b36de0` | `fDamageSkillBase` | スキル寄与の定数項 |
| `0x00b36de8` | `fDamageSkillMult` | スキル寄与の係数 |
| `0x00b36df0` | `fDamageWeaponConditionBase` | コンディション寄与の定数項 |
| `0x00b36df8` | `fDamageWeaponConditionMult` | コンディション寄与の係数 |
| `0x00b36e00` | `fDamageStrengthBase` | 筋力寄与の定数項 |
| `0x00b36e08` | `fDamageStrengthMult` | 筋力寄与の係数 |
| `0x00b36e10` | `fDamageToWeaponPercentage` | 武器へのダメージ転換率 |
| `0x00b36e18` | `fDamageToArmorPercentage` | 防具へのダメージ転換率 |
| `0x00b36e20` | `fDamagePowerAttackBonus` | パワーアタック基礎ボーナス |
| `0x00b36c70` | `iCurrentTargetBonus` | 攻撃対象選択時の「現在対象」ボーナス（`Combat_SelectAttackTargetInRange` が加算） |
| `0x00b36d00` | `fAIMeleeWeaponMult` | AI 近接（武器）ダメージ倍率 |
| `0x00b36d10` | `fAIMeleeHandMult` | AI 近接（素手）ダメージ倍率 |
| `0x00b36d20` | `fAIMagicSpellMult` | AI 魔法（スペル）ダメージ倍率 |
| `0x00b36d30` | `fAIFleeHealthMult` | AI 逃走判定の体力倍率 |
| `0x00b37388` | `iActorLuckSkillBase` | 運→スキル変換の定数項 |
| `0x00b37390` | `fActorLuckSkillMult` | 運→スキル変換の係数 |
| `0x00b37530` | `fFatigueBase` | 疲労倍率の定数項 |
| `0x00b37538` | `fFatigueMult` | 疲労倍率の係数 |

設定登録コードの定型:

```
FLD  float ptr [<既定値定数>]
PUSH ECX
FSTP float ptr [ESP]          ; 既定値を引数として積む
PUSH <設定名文字列>            ; 設定名
MOV  ECX, <変数アドレス>       ; this（GameSetting オブジェクト）
CALL 0x0041bae0               ; GameSetting 登録
PUSH <参照テーブルentry>       ; 0xa1e2d0 以降の float* 配列
CALL 0x00981fb4               ; 配列登録
RET
```

補助定数: `0x00a3d9a4` / `0x00a2fb0c` = `0.01f`。

#### 17.11.3 補助関数

| 関数 | 役割 |
|---|---|
| `Actor_CalcSkillWithLuck`（0x547b90） | `baseSkill + luck * fActorLuckSkillMult + iActorLuckSkillBase` を 0..100 にクランプ。**運補正込みの実効スキル値** |
| `Combat_GetFatigueDamageMult`（0x547f00） | `fFatigueBase - (1.0 - fatigueRatio) * fFatigueMult`。疲労に応じたダメージ倍率（疲労 1.0 で `fFatigueBase`、疲労 0 で `fFatigueBase - fFatigueMult`） |
| `Combat_GetPowerAttackDamageBonus`（0x546ba0） | パワーアタック種別ごとのボーナス。`FUN_0056a300(actor)` で取得したパーク数に応じ switch: `0x16`=常時、`0x17`=パーク>3、`0x18`=パーク>2、`0x19`/`0x1a`=パーク>1 で `FUN_00403c00()` から倍率を取得し、既定は `fDamagePowerAttackBonus`（0xb36e20 = 1.0）。`0x16..0x1a` は `fDamagePowerAttackBonus` + `fDamagePowerAttack{Stand,Side,Back,Forward}Bonus` の 5 方向ボーナスに対応 |
| `Combat_CalcAIAttackDamage`（0x547140） | 攻撃エントリ 1 件の想定ダメージ。対象の vtable+0x10 でフォーム種別を取り、`Combat_CalcMeleeDamage` を `useWeapon=0` で呼ぶ。エントリが魔法（`FUN_004149f0()` が真）なら `magnitude * fAIMagicSpellMult`（0xb36d20）を加算し、全体に `fAIMeleeWeaponMult`（0xb36d00）を乗じて返す |
| `Combat_ApplyAIMeleeDamageMult`（0x546c60） | `value * (handToHand ? fAIMeleeHandMult : fAIMeleeWeaponMult)`。AI 近接ダメージの最終倍率適用 |
| `Combat_AISelectBestAttack`（0x48bda0） | **AI 攻撃選択**。アクタの攻撃エントリ（武器・スペル）を列挙し、各エントリのダメージを `Combat_CalcAIAttackDamage` / `Combat_CalcMeleeDamage` で見積もり、**最大ダメージのエントリ**を 0xc バイト構造体 `{damage, form, next}` で返す。`param_3` に最大ダメージを書き出す。`param_4` はフォーム種別フィルタ（`-1` で全種別） |
| `Combat_GetAIAttackDamage`（0x612560） | 戦闘 AI 側のラッパ。アクタのアクションキュー `vtable+0x288/0x284`（opcode 7/10）で武器・スキルを取得し `Combat_CalcAIAttackDamage` を呼ぶ |
| `Combat_SelectAttackTargetInRange`（0x619d40） | 対象距離 vs `Combat_GetAttackReach()` を比較し、到達時にアクションキュー `vtable+0x284`（opcode 8）へ攻撃を投入。`FUN_00519c10` → `FUN_00547910(乱数, 値)` でスタガー時間を決定。`FUN_009828c0() != -1.0` なら `_DAT_00b36c70` を加算 |

#### 17.11.4 呼び出し元

`Combat_CalcMeleeDamage` の呼び出し元:

| 呼び出し元 | 備考 |
|---|---|
| `Combat_CalcAIAttackDamage`（0x547140） | AI 攻撃エントリのダメージ見積り（上記）。呼出元は `Combat_AISelectBestAttack`（0x48bda0）と `Combat_GetAIAttackDamage`（0x612560） |
| `FUN_004891c0` | 攻撃処理系 |
| `FUN_0048bda0` | 攻撃処理系 |
| `FUN_00484f80`（2 箇所） | 攻撃処理系 |
| `FUN_0051a120` | フォーム種別ディスパッチャ（`*(param_2+4)` で switch: `0x14` 武器 / `0x16` 防具 / `0x1a`=100.0 / `0x21` ポーション / `0x22`）。HP ではなく「フォームが与えるダメージ値」を返す |

`Combat_GetPowerAttackDamageBonus` ← `FUN_005febf0`（NPC AI の疲労/パワーアタック計算）。
`Actor_CalcSkillWithLuck` / `Combat_GetFatigueDamageMult` は属性・スキル表示系を含む多数の関数から呼ばれる汎用ヘルパー。

#### 17.11.5 AI 攻撃選択フロー

`Combat_AISelectBestAttack`（0x48bda0）が「この NPC はどの攻撃を使うべきか」を決定する中核であることが判明した。

```text
AI 戦闘パッケージ（種別 0x0c）/ Combat_GetAIAttackDamage（0x612560）
        │
        ▼
Combat_AISelectBestAttack（0x48bda0）
        │  アクタの攻撃エントリ（武器・スペル）を列挙
        ├─ 武器エントリ ─→ Combat_CalcAIAttackDamage（0x547140）
        │                      └─ Combat_CalcMeleeDamage（0x547070）  ← §17.11.1 の式
        │                             ├─ Actor_CalcSkillWithLuck          （0x547b90）
        │                             └─ Combat_GetFatigueDamageMult      （0x547f00）
        │                      └─ エントリが魔法なら + 威力 × fAIMagicSpellMult
        │                      └─ 全体に × fAIMeleeWeaponMult
        └─ 最大ダメージのエントリを 0xc バイト構造体 {damage, form, next} で返す
               │
               ▼
        Combat_ApplyAIMeleeDamageMult（0x546c60）
               └─ 素手なら × fAIMeleeHandMult、武器なら × fAIMeleeWeaponMult
```

呼出元: `Combat_AISelectBestAttack` ← `FUN_0043cde0` / `FUN_0051e240` / `FUN_005227a0` / `FUN_005fb9f0`（AI パッケージ層）。
`Combat_GetAIAttackDamage` ← `FUN_00612aa3` / `FUN_00621b40`（戦闘 AI 本体）。


#### 17.11.6 ダメージ適用チェーン（HP 減算経路・確定）— 2026-10-?? 追記

`§17.11.5` で未解読としていた HP 減算箇所が判明した。ダメージ適用は仮想スロット `+0x2a4`（= `0x5e2be0`）を経由して ActorValue へ差し込まれる。

**核心関数**

- `0x5e2be0`（Actor_ModifyActorValue、仮想 `+0x2a4`）: 全 AV デルタ適用の窓口。
  - AV==8(Health) かつ delta<0（ダメージ）のとき `+0x3b8` を呼ぶ（後述の死判定）。
  - 実値は `param_1[0x16]`（AV デリゲート）の `+0x288`(SetActorValue) で格納。
- `0x6034b0`（仮想 `+0x3b8`）: 「HP(AV8) < 1.0 → 死亡処理 `0x5f005f0`」の死判定。`
- `0x5f1a60`（仮想 `+0x288`, GetActorValue）: AV 読み出し。値は `param_1[0x16]` の `+0x26c` で取得。

**AV 回復器（差分を `+0x2a4` へ渡す）**

- `0x5f2530` = Actor_RecoverHealth（AV8, 現在値との差分を適用）
- `0x5f25f0` = Actor_RecoverMagicka（AV9）
- `0x5f2720` = Actor_RecoverFatigue（AV10）

**仮想スロット逆引き（MOV `[reg+0xOFFSET]` の即値スキャン）**

Ghidra は間接 vtable CALL を `CALL EAX`/`CALL EDX` に畳み込むため、文字列マッチでは抽出できない。
`MOV reg,[base+0xOFFSET]` のオペランド即値を全関数スキャンする `REvcall.java` で逆引きする（`tmp/vcalls.txt`、1382 件）。
`+0x2a4` をロードする主要関数: `0x5e07d0`(Fatigue適用), `0x5f2530/5f25f0/5f2720`(回復器), `0x5f6020`(装備/アニメ更新), `0x5faea0`, `0x6005f0`, `0x603ca0` など。

**追加確定（2026-10-??）**

- `0x60cf60`（仮想 `+0x3a4`、Actor）: **空関数（no-op）**。`return;` のみ。
- `0x5e58c0` / `0x5e58d0`（`+0x390`/`+0x394` の実体）: `[this+0x58]` サブコンポーネントへ委譲する thunk。
  - `0x5e58c0` → サブコンポーネントの仮想 `+0x398`
  - `0x5e58d0` → サブコンポーネントの仮想 `+0x39c`（SetActorValue、null ガード付き）

**ダメージ受領入口（`FUN_005febf0` 攻撃ヒット解決）**

`FUN_005febf0`（攻撃ヒット解決本体、vtable `+0x3ac` 相当）が、計算済みダメージ量 `uStack_1b4`・攻撃者 `param_4`・部位/ブロック `local_1bc` を
**対象 Actor の vtable スロット `+0x2d4`** へ渡す:
`(**(code **)(*param_1 + 0x2d4))(damage, attacker, limbs)`。
ここから内部経路（武器種別・スキル・エンチャント判定→`+0x2a4` ModActorValue）を経て AV8(Health) へ減算される。
- `+0x2d4` は AV デリゲート（`param_1[0x16]`）の vtable にも存在し、武器装備アクセサ等にも使用される（後述）。
- `FUN_005fcab0`（家族 `FUN_005fcab0`/`FUN_005f43e0` 等）: 武器/エンチャントスキル処理の大型ハンドラ
  （switch で武器種別 `WPNBlade1HandEquipEnchanted` 等を選択、AV デリゲート `+0x2d4` の武器装備アクセサを多用）。

**`+0x2d4` 実体の確定（対象 Actor vtable 基底 `0xa6e074`）**
- vtable 本体 `0xa6e074` から逆算: `+0x2a4`=`0xa6e318`→`0x5e2be0`, `+0x3b8`=`0xa6e42c`→`0x6034b0` と全て整合。
- `+0x2d4`（`0xa6e348` および別 Actor vtable `0xa6fc9c+0x2d4`）= **`0x005e46c0`**（`FUN_005e46c0`、520B）。
- **`FUN_005e46c0` の役割**: 攻撃ヒット時のダメージ受領・抵抗適用・反映。
  - param_2=呪文/エンチャントデータ（`param_2[2]` の `+4` が `'!'` = 効果種別）、param_3=攻撃者、param_4=武器、param_5=成否/ブロック出力フラグ。
  - 浮動ダメージ比較で完全耐性/ブロック時は `*param_5=1` を返して減算なし（**ResistNormalWeapons / ReflectDamage に相当する耐性判定経路**）。
  - 補正ダメージは `FUN_00488aa0(fVar1 - fVar2, uVar5, uVar6)` で反映（この先が AV8 Health へ繋がる）。
  - `param_1+0x5c`（サブコンポーネント、vtable `+0x34`/`+0x3c`）へ effectStart/effect メッセージを投げる mod システム駆動。

- `FUN_005e46c0` が呼ぶ `FUN_00488aa0`(514B) は**ダメージ記録・蓄積リスト操作**であり、直接 AV8 減算はしない:
  - `param_4` をキーにリスト/ツリーを走査し、damage 量(`param_2`) を `FUN_0041ee90` で貯蓄、超過時 `FUN_0041f640` で分割/破棄。コンバットの受領ダメージ集計。
  - 実 HP 減算は確定済み `+0x2a4`=`0x5e2be0`(Actor_ModifyActorValue) 配下。`+0x2d4`(`0x5e46c0`)→`FUN_00488aa0` はその前段の耐性/記録層。

**残課題**（`re-damage-apply` 継続）
- Health 実値の最終格納ブロック（delegate `param_1[0x16]` 側の `+0x26c` 実装）の追跡
  - 注意: Actor vtable `+0x26c`=`FUN_005e40a0`→`FUN_00547540`(`_DAT_00b36f20*_DAT_00b36e90`) は**damage 係数アクセサ**で実 AV 値とは別物
- `FUN_005e46c0` → 耐性判定後の実減算へ至る連絡線（ModActorValue 呼び出し位置）の詳細整理

#### 17.11.7 GetActorValue 実値読み出し最奥の特定 — 2026-10-11 追記

`§17.11.6` の「実値格納ブロックの追跡」（re-av-store）を進めた結果、AV 読み出しの**最終実装**が判明した。

**GetActorValue(0x5f1a60) の delegate null フォールバック**
`0x5f1a60`（仮想 `+0x288`）は、AV デリゲート `param_1[0x16]` が null のとき `FUN_005f1910(param_2)` を呼ぶ。これは基底 AV アクセサ用フォールバックである。

- `0x005f1910`（82B）: wrapper。`FUN_005ead00(param_1)` を呼び、その後 `FUN_009828c0()` を 2 回呼ぶだけの軽量ラッパ。
- **`FUN_005ead00`（259B、実 AV 読み出し本体）**: `int *param_1`（Actor 自身）と `int param_2`（AV id）を受け、実 AV 値(float)を返す。

**FUN_005ead00 の分岐構造**
1. `param_2`(AV id) が 8〜11（= Health/Magicka/Fatigue/?? の基本 4 属性帯）かつ `param_1 == _DAT_00b333c4`（グローバルプレイヤー）のとき
   - `FUN_005e2210(param_2, &local_8+1, &local_8)` で**現在値対最大値の比（magicka 倍率）**を求め、`local_8[0]` が 0 なら 1.0 に補正。
2. `param_2` == 0x25 → `FUN_0041fc90()`（グローバル値系）、0x26 → `(*param_1+0x204)()`、0x27 → `(*param_1+0x208)()`。特殊 AV の別アクセサ。
3. 一般経路: `(*param_1 + 0x170)()` で**装備魔法ハンドル（magic/equip オブジェクト）**を取得。
   - そのハンドルが非 null かつ vtable `+400`(=0x190) が真のとき、そのオブジェクトを実値ソースとして保持。
   - **`(*piVar4 + 0x128)(param_2)`** — 装備魔法オブジェクトの vtable スロット `+0x128` を呼び、AV id から**実値（int として読まれ float へ変換）**を得る。
   - 戻り値: `(((float)iVar3 + local_8[0]) * unaff_EBP)`。つまり実値＋属性比を EBP の呼び出し元係数で補正。

**結論（実値格納先の確定）**
- AV 実値は **装備魔法オブジェクト（Actor vtable `+0x170` が返すハンドル先）の内部、vtable スロット `+0x128` でアクセスされる領域**に格納される。
- `FUN_005ead00` はデリゲート null 時の基底アクセサで、AV 8(Health) に magicka 倍率を掛ける点が HP 集計の特徴。
- note: `unaff_EBP` は本関数を呼ぶ下流（GetActorValue 呼び出し元）から渡される実行時係数（damage 補正等）で、関数単体では固定ではない。
- Actor vtable `+0x170` = `0x4d9b40`（4B getter）: `return *(param_1 + 0x1c)`。装備魔法ハンドルは **Actor メンバ offset 0x1c** に保持。装備魔法オブジェクトの型・vtable 基底・`+0x128` 実装の特定は `re-magic-object`（in_progress）。

#### 17.11.8 re-magic-object 完結（機能確定）— 2026-10-11 追記

`re-magic-object` は「機能的に確定」とし完了扱いとした。型名（vtable 基底）の静的特定は、Actor+0x1c への代入地点を広範に追跡する高コスト作業で収束が不確実なため、機能構造の確定をもって完了とする。

- **確定分**: AV 実値は装備魔法ハンドル（Actor vtable `+0x170` = `0x4d9b40` が返す `*(actor+0x1c)`）の内部に保持。`FUN_005ead00` はデリゲート null 時の基底アクセサで、装備魔法ハンドルが non-null かつ vtable `+0x190` が真のとき、`(*handle + 0x128)(av_id)` で実値（int → float）を読み出す。AV 8(Health) は magicka 倍率補正。
- **残課題（型名）**: 装備魔法ハンドルが指すオブジェクトの vtable 基底・`+0x128` 実装関数の具体名（`TESMAGIC_*` 等）は未特定。需要があれば Actor コンストラクタ / 装備魔法セット関数の追跡で確定可能。

**Android 移植済み（impl-av-store-magic-handle）** — 2026-10 追記
Android 版には delegate / 装備魔法ハンドル構造が無いため、本節の確定事実を `CharacterStatus::getActorValue(avId)` アクセサとして移植した（`game/npc.h` / `game/npc.cpp`）。
- AV ID 定数を `CharacterStatus` に追加（AV_STRENGTH=0〜AV_LUCK=7 の属性、AV_HEALTH=8、AV_MAGICKA=9、AV_STAMINA=10。AV 0-7 は属性 map を id 引数で参照）。
- AV 8(Health) は「現在値対最大値の magicka 倍率」補正を実装。`max==0` 時に比率を 1.0 にガード（`current/max` の除算 0 回避）。戻り値 `(currentHealth + ratio) * kCoeff`。`kCoeff`（原版 `unaff_EBP` 相当の実行時係数）は Android では 1.0 固定。
- 検証: `phase45_unit_tests.cpp` に `NPC_GetActorValue` テストを追加（満タン / 被ダメージ / ゼロ最大値ガード / 未知 ID=0）。


---

#### 18. RE 解析フェーズ総括 — 2026-10-11 追記

Oblivion Steam 版 EXE のリバースエンジニアリング（逆解析）フェーズの最終状態をまとめる。

**確定済みの主要成果**
- 描画パスディスパッチャ FUN_0080d110（__thiscall, 1878B, 関数ポインタテーブル 0x00a942d0 経由）: パスタイプ DAT_00b42e90 で分岐。case 0xe0/0xe1 は定数セッター（FUN_0076c910 / FUN_0076c730 / FUN_007aec20 / FUN_007aecb0 / FUN_007aec60）を呼び、case 0x18c/0x18d/0x18e/399 は描画委譲。
- **Toggles の CPU 側書き込み（2バンク分岐・確定）**: piVar2 = param_5+0x18（パスオブジェクト）から piVar2[0x56..0x59]（+0x158..+0x164）の4成分を Toggles にコピー。バンク選択 = DAT_00b42f32==0 OR DAT_00b42f48==1 の場合 _DAT_00b46688..94、それ以外 _DAT_00b4616c..78。
- シェーダー定数セッター配管、AV 実値格納先（装備魔法ハンドル内部, Actor vtable +0x170 = 0x4d9b40, +0x128 アクセサ FUN_005ead00）, 耐性/ダメージ/呪文経路（FUN_0059xxx 群）。

**未確定・動的トレース待ち（静的 xref = 0 のため）**
- パスオブジェクト構築関数（piVar2[0x56..0x59] の上流書き込み元）
- FUN_0080d110 への呼び出し元（テーブル 0x00a942d0 は間接ディスパッチでコード xref が無い）
- D3D9 Set*ShaderConstantF の実呼び出し確認

いずれもゲームを実際に対象シーン（3D 描画パス）まで進めてブレークポイントで観測する**動的トレース**が必要。実行環境（cdb/windbg 未導入・GUI ゲームのシーン進入は手動操作前提）が整えば再開可能。

**§18 Addendum — 2026-10-12 追記（静的解析による構造確定）**
- 0x00a942d0 は単純な関数ポインタ配列ではなく、**テクニック/パス記述子 vtable の一つ**であることを確定。
  - slot0 = FUN_0080d110（この vtable 固有の描画ディスパッチャ）
  - slot1 = FUN_0077a1b0（多くの vtable に共通。`(**(code**)(**(int**)(obj+0x3c)+8))(...)` サブオブジェクト vtable の slot8 へ委譲する共通スロット）
  - slot2 = 0x0080b7a0 / slot3 = FUN_0077a1f0 / slot4 = 0x0077a310 / slot5 = FUN_007790e0 … と続く（メモリ 0x00a942c0..fc 実測）
- 同じ構造のパス記述子 vtable 群が **0x00a8971c 〜 0x00a946f4** の広域に多数並列している（FUN_0077a1b0 の DATA xref が40箇所以上、例: 0x00a8971c/0x00a897ac/0x00a8cd0c/.../0x00a93f5c/0x00a9408c/0x00a941dc/0x00a942d4/0x00a9446c）。各 vtable の slot0 が固有のパス処理、slot1以降が共通スロット、という階層ファミリー構造。
- FUN_0080d110 への xref は 0x00a942d0（DATA, slot0）の1点のみ = パス記述子 vtable 経由の間接ディスパッチでしか使われない。param_5（パスオブジェクト）は実行時構築され vtable アドレスが動的にセットされるため、コードからの静的 xref は立たない。
- 意味: param_5 は「パス記述子オブジェクト」。その vtable の slot0 = FUN_0080d110 が dispatch 本体、+0x18 の Toggles / +0x158..+0x164 の4成分はこの記述子が保持する状態。シェーダー定数セッター（FUN_0076c910 等）と Toggles 2バンク書き込みはこの vtable ファミリー内の処理として位置づけられる。

## 19. Constant-setter call sites in FUN_0080d110 (partial, in progress)

Verified by disassembly (FUN_0080d110, case 0xe0/0xe1 blocks around 0x0080d588 and 0x0080d6f6):

- Call pattern per site: PUSH 0 (flag), PUSH value, PUSH key, MOV ECX,[ESI], CALL 0x0076c730.
- Ghidra's decompiler parameter labels are wrong for this call. ECX is the table pointer, and the key is the last-pushed immediate.
- Keys seen (key:value, flag 0): 0x1c:0, 0xa8:7, 0x1b:1, 0x13:5, 0x14:6, 0x07:1, 0x17:4, 0x0e:1.

Origin of ESI (confirmed by disassembly and decompile):
- 0x0080d1f4: CALL FUN_007b4280 returns DAT_00b42f54[idx] (idx from flag bits of the function argument).
- 0x0080d1f9: MOV EAX,[EAX+0x118], so the manager object is reached through that table.
- 0x0080d202-0x0080d209: PUSH ECX (out-pointer = ESP+0x18), MOV ECX,EAX, CALL FUN_00405ad0.
- FUN_00405ad0 (__thiscall, 1 stack arg): *out = this->[+0x100]; InterlockedIncrement on that object's refcount (+4). It returns out.
- So ESI = refcounted pointer stored at manager+0x100. The value is taken at 0x0080d22c, MOV ESI,EAX, after a TEST guard.
- At 0x0080d231-0x0080d248 the code releases the temporary (InterlockedDecrement via [0x00a2807c]; if zero, vtable slot 0 called with arg 1).
- The later `MOV ECX,[ESI]` before each setter call reads the object's first dword (table pointer).
- CALL 0x008aa390 is a Vector3 compare, not the producer.

ID to CTAB mapping (status: NOT established):
- FUN_007727d0 (key lookup) has a single caller, FUN_00772cd0 (insert/update). The keys are stored in linked-list nodes and are not read by any name table here.
- The reader that translates a key ID to a shader constant (CTAB name) has not been located. The tmp/ctab_map.txt names are register-level hypotheses only and are not linked to these IDs.

Name-registration side (found this session):
- FUN_007db4b0 registers SunDir=2, SunColor=3, EyePosition=1, FogParam=9, FogColor=10 (this+0x2c / this+0x30 tables).
- FUN_007cc280 registers, per table, name -> fixed index: ShadowProj=0x1c, DiffuseColor0=0x13, DiffuseColor1=0x14, "FogParam | ShadowVolumeFatness"=0x17, Toggles=0x07, BoneMatrix3=0x0e (partial list).
- Candidate matches with key IDs seen in FUN_0080d110: 0x1c, 0x13, 0x14, 0x17, 0x07, 0x0e. Unmatched so far: 0x1b, 0xa8.
- Caveat: indices are per-table. The match is a hypothesis until FUN_00772cd0's value/bank semantics are checked.

Key-to-CTAB name mapping: PARTIAL (hypothesis). The names in tmp/ctab_map.txt are register-level hypotheses only.

Store layout (from disassembly of FUN_00772cd0; the move helpers are not yet identified):
- ECX = table object (`this`). Stack args: [ESP+0x14] = key ID, [ESP+0x18] = value, [ESP+0x1c] = bank flag (byte).
- FUN_007727d0(table, key, &flag) searches list A (table+0x8) first, then list B (table+0x10). The out flag is 0 for list A and 1 for list B.
- On hit: writes value to node+0x4. If the stored flag differs from the new flag, the node moves to the other list (the move code path is not yet verified).
- On miss: a node is taken from the pool at DAT_00b427ac and linked into list A or B by the flag.
- Decompiler labels for FUN_00772cd0 are misleading (the `param_1 & 0xffffff` line is an artifact). Trust the disassembly.
- Still open: the reader of the key IDs (the code that walks lists A/B and reads node+0x4), and the verified mapping of IDs 0x1b and 0xa8.
- Reader search, step 1: FUN_007727d0 has a single caller, FUN_00772cd0 (0x772ce7). So no other code path uses this lookup. The reader must either walk lists A/B itself or go through FUN_00772cd0 with a different entry point. This is not yet resolved.
- Reader search, step 2: FUN_0052efa0 (key 0x1c, list at this+0x28, value at node+4) is a real key-match reader, but for a different container. Its only caller FUN_0052f650 does not read constant values. It writes an index into the element array at +0x20 (short). So it is not the constant-table reader. FUN_00536740 (key 0xa8) is ruled out as a scene-tree traversal.
- Reader search, step 3: FUN_0076c730 has 74 direct call sites in 9 callers (FUN_007d1320, FUN_0076d0a0, FUN_007bd3d0, FUN_008098e0, FUN_0080f280, FUN_007c9f30, FUN_008048e0, FUN_008067f0, FUN_0080d110). All are constant setters (writers). No reader is among them. Conclusion: the static xref graph shows only writes to the +0x30 table. The read path is either inlined list walking or a vtable call, so it cannot be found this way. Confirming it needs a dynamic trace.

## 20. MSVC RTTI vtable 全体スキャンと 0x4d9b40 共有 getter の同定（確定 2026-10-12）

### 20.1 方法
- headless で全イメージ非実行領域を 4 バイト刻みで走査し、各候補 base-4 が有効な RTTI CompleteObjectLocator（sig 0..1、TypeDescriptor 文字列が `.?AV`/`.?AU` で始まる）を指す vtable を全列挙するスクリプト `RttiIndex.java` を作成。
- 各 vtable について先頭 512 スロット内に共有 getter 0x004d9b40 が現れるか、現れるなら base からのオフセットも併記。

### 20.2 結果
- 検出 vtable 総数：**1715 個**（スキャン 398,599 語）。
- 0x004d9b40（`__thiscall` `return *(param_1 + 0x1c)`、Actor vtable +0x170）は **67 個**の vtable に共有されている。

**対象クラス vtable（+0x170 前後で 0x4d9b40 を持つ主なもの）**
| vtable base | クラス | getter offset |
|---|---|---|
| 00a46c44 | TESObjectREFR | +0x170 |
| 00a6e074 | Actor | +0x170 |
| 00a6fc9c | Character | +0x170 |
| 00a710f4 | Creature | +0x170 |
| 00a73a0c | PlayerCharacter | +0x170 |
| 00a732fc | MobileObject | +0x170 |
| 00a6f08c | ArrowProjectile | +0x170 |
| 00a34be4 | SpellItem | +0x28 |
| 00a34bf4 | SpellItem | +0x18 |
| 00a46c38 | TESObjectREFR | +0x17c |

### 20.3 判定
- 以前 RTTI で名前を付けられなかった 00a34be0 付近のテーブルは **SpellItem の vtable 領域**であることを確定（00a34c0c = 00a34be4 + 0x28、すなわち SpellItem vtable の +0x28 スロットが共有 getter 0x4d9b40）。
- つまり上記の getter は「オブジェクトの +0x1c 先頭 dword（装備魔法/呪文ハンドル等）を返す」共通アクセサで、TES 系オブジェクト階層（TESObjectREFR → MobileObject → Actor → Character/Creature/PlayerCharacter）と SpellItem、ArrowProjectile に広く共有されている。
- FUN_005ead00（装備魔法 +0x128 の AV 実値アクセサ）を調べる対象クラスは SpellItem 系と確定。

### 20.4 未解決（動的トレース待ち）
- これらの vtable の各スロット実装が実際にどのシェーダー定数/AV に対応するかは本 vtable スキャンでは決定せず、実行時到達が必要。

## 21. 新規ゲーム開始フローとキャラクタ生成（確定 2026-10-13）

タイトル画面「New」から導入ムービー・キャラクタ生成までの経路を、headless Ghidra（DecompOnly.java / FindScalar.java / DisasmRange.java）で追跡した。

### 21.1 タイトルメニューのボタン処理
MainMenu（メニュー ID 0x414）の生成は `FUN_005b6040`。ボタン押下は `FUN_005b64c0`（`__thiscall(param_1, buttonId, ...)`）の switch で分岐し、`Data\Menus\Options\main_menu.xml` の表示順（main_continue, main_new, main_load, main_options, main_credits, main_exit）と一致する。

| buttonId | XML 要素 | 遷移先 | 内容 |
|---|---|---|---|
| 2 | main_continue | `LAB_005b5d60` | 最新セーブ有無を判定し CONTINUE（`FUN_00465860`→`FUN_00459400`） |
| 3 | main_new | `FUN_005b5df0` | NEW GAME 開始 |
| 4 | main_load | `FUN_005aea60(0)` | LOAD メニュー |
| 5 | main_options | `FUN_005bd680` | OPTIONS |
| 6 | main_credits | `FUN_0059d680` | CREDITS |
| 7 | main_exit | `LAB_005b59b0` | 終了確認 |

### 21.2 New Game ハンドラ FUN_005b5df0（0x005b5df0）
```
FUN_00578d70()                 // オプション/前提フラグ（==1 で続行）
FUN_00589b70(0x414)            // MainMenu 取得
FUN_005898f0()                 // 現在メニュー
strtol(PTR_s_...1436c,0x10)    // INI の chargen クエスト FormID 文字列
FUN_0046b250(formId)           // FormID → TESQuest 解決（+4 == ';' = クエスト種別）
FUN_009832e6(...&PTR_PTR_00b05468...)   // キャラ生成クエストのインスタンス化
FUN_005b5960()                 // MainMenu を隠す（要素 0x1772 alpha=0）
DAT_00b3c0ec = 0
*(char*)(DAT_00b333c4 + 0x7f8) = 1      // 新規ゲームフラグ（PlayerCharacter シングルトン）
DAT_00b3a6d3 = 1
FUN_00529820(1)                // プレイヤーのフラグ bit0 を立てる
FUN_0060d0a0()
```
- クエストが見つからない場合は `"Unable to find character generation quest '%s'."`（0x00a6cb64）を表示。
- フラグ実体は `PlayerCharacter + 0x7f8`（= `param_1[0x1fe]`、1 バイト）。コンストラクタ `FUN_0066a740` が 0 で初期化する。`FUN_005b5df0` だけが 1 を書き込む（`FindScalar.java 0x7f8` の全走査で確認）。

### 21.3 ワールドロード FUN_0066eaf0 とフラグ消費
`FUN_0066eaf0`（`__thiscall`, 2170 バイト）はセル/ワールドのロード本体。末尾で新規ゲームフラグを消費する。
```
if (*(char*)(param_1 + 0x7f8) != 0) {
    FUN_005732d0(2, _DAT_00a3744c);        // シーン/クエスト開始
    FUN_00440af0(0,0,0);
    FUN_0057b7e0();                        // キャラクタ生成の開始
    *(char*)(param_1 + 0x7f8) = 0;
    FUN_00572ec0(2, 0);
    FUN_006a8d00(); FUN_006a9b40();
    FUN_00410ba0(PTR_s_OblivionIntro_bik_00b030a4,1,1,0,0,1,0);  // OblivionIntro.bik 再生
    FUN_006a8d50(); FUN_006a9c00();
    *(char*)(param_1 + 0x7f8) = 0;
}
```
- `FUN_00410ba0` = Bink ムービー再生、`DAT_00b030a4` = `"OblivionIntro.bik"`。Android 側の `TitleScreen::setupIntroVideo()`（`videos/oblivion_intro.mp4`）に対応。

### 21.4 キャラクタ生成の開始 FUN_0057b7e0（0x0057b7e0）
```
FUN_00678d90(DAT_00b333c4)      // プレイヤー初期化
FUN_00589b70(0x40c, ...&PTR_PTR_00b13348...)  // RaceSexMenu（0x40c）生成
FUN_005ca010(1)                 // 種族/性別メニュー生成（race_sex_menu.xml）
```

### 21.5 キャラ生成ウィザード（ステップマシン）
`FUN_005976b0` はキャラ生成メニューのコールバック（ディスパッチテーブル 0xa6b490 の +0x38）で、`param_1[0x16]`（ステップ番号）で分岐する。

| step | 処理 |
|---|---|
| 1 | `FUN_005d6390(param_1[0x14], 2)` |
| 2 | `FUN_005d6390(param_1[0x13], 1)` |
| 3 | `FUN_005d6390(param_1[0x12], 0)` |
| 4 | `FUN_005dcf20(...)`（確定処理） |
| 5 | `"%s %s %s?"`（sStartNewGame 等）を組み立て `FUN_00579c10(callback LAB_005974e0)` で確認ダイアログ表示 |

- `FUN_005d6390`（0x005d6390, 1238 バイト）= スキル/属性メニュー生成（`Data\Menus\CharGen\skills_menu.xml`）。引数 0/1/2 は画面モード。
- 関連 XML: `Data\Menus\CharGen\race_sex_menu.xml`（0x00a6973c）、`Data\Menus\CharGen\skills_menu.xml`（0x00a69718）、`Data\Menus\Chargen\class_menu.xml`（0x00a6b53c）。
- 関連文字列: `SetInChargen`（0x00a4ec0c）、`sCharGenQuest:General`（0x00a6cc40）、`GetIsPlayerBirthsign`（0x00a4ec90）、`ShowBirthSignMenu`（0x00a4ed14）、`sStartNewGame`（0x00a5ead0）、`sNewGame`（0x00a5eca4）。

### 21.6 メニューディスパッチャ FUN_00587550（参考）
メニュー ID → 生成関数の switch。0x3ff=MapMenu/`FUN_00579f80`、0x3ea=Inventory/`FUN_0057a2d0`、0x3eb=Stats/`FUN_0057a440`、0x3ec=HUDMainMenu/`FUN_005a6b00`、0x3f2=SleepWait/`FUN_005a8e30`、0x414=MainMenu/`FUN_005b6040`、0x40c=RaceSex（21.4）。

### 21.7 Android 移植への示唆
- Android の `title_screen.cpp::handleMenuSelection()` の New は現状スタブ（`gameStarted=true`）。本経路のフラグ（PlayerCharacter+0x7f8）とキャラ生成ウィザード（種族→性別→クラス→星座→確認）が未実装分。
- 導入ムービー `OblivionIntro.bik` は New Game 確定後に再生される順序（キャラ生成開始と同フレーム）。


## 22. Options / Load / Credits メニュー処理の詳細（確定 2026-10-14）

第 21 章で扱ったタイトル画面（MainMenu 0x414）以外のメニュー系処理を、headless Ghidra（`DecompTargets.java`）で
`Oblivion.exe`（Steam 版、image base 0x400000）を直接逆コンパイルして確定した。

### 22.1 共通のメニュー生成パターン

各メニュー生成ハンドラは同一の定型を持つ（Options / Load / Credits すべてで確認）。

```
1. FUN_00589b70(<menuId>)            // 既存メニュー取得。非 NULL なら vtable[0](1) で解放
2. FUN_00582160(0,1)                 // メニューシステム シングルトン取得（遅延生成）
3. thunk_FUN_00584980()              // 深度(time)再計算 → float 戻り値
4. FUN_00590420(<xml パス>)          // XML ロード
5. FUN_005898f0()                    // 現在メニュー取得。NULL なら失敗
6. vtable[0x34]() != <menuId>        // 種別不一致なら解放して失敗
7. FUN_009832e6(xml,0,&PTR_PTR_00b13240,&PTR_PTR_00b13a74,0)  // 共通ルート生成
8. FUN_00584880(...)                 // ルート登録（22.4）
9. FUN_009832e6(currentMenu,0,&PTR_PTR_00b0a018,&PTR_PTR_00b1xxxx,0) // メニュー固有生成
10. trait 0xfa5（stackingtype）判定 → trait 0xfab（depth）に time を設定
11. FUN_00585190(0)                  // メニューリセット
```

- `FUN_009832e6(xml,0,c1,c2,0)` = RTTI に基づく XML → C++ オブジェクトのインスタンス化（第 20 章の共有 getter 系）。
- trait 0xfa5（stackingtype）が `_DAT_00a69770` / `_DAT_00a69778`（スタック種別 enum 値）に一致するときだけ
  trait 0xfab（depth）へ時刻を書き込む。つまり「スタック型でないメニュー」は深度同期をスキップする。

### 22.2 各ハンドラの固有処理

| ハンドラ | メニュー ID | XML | 固有 vtable ペア | 固有処理 |
|---|---|---|---|---|
| FUN_005bd680 | 0x3f7 OptionsMenu | `Data\Menus\Options\options_menu.xml` | 0x00b143ec | 6 タイルフィールド検証、背面 PauseMenu(0x3f5) 探索 |
| FUN_005aea60 | 0x40e LoadMenu | `Data\Menus\Options\load_menu.xml` | 0x00b14178 | セーブ走査・スロット一覧生成、XBox セーブ変換 |
| FUN_0059d680 | 0x417 CreditsMenu | `Data\Menus\Options\credits_menu.xml` | 0x00b13fa8 | Credits.txt 解析でスクロール構築、アスペクト比補正 |

#### Options（FUN_005bd680）
- 生成後 `*(int *)(iVar5+0x28)`, `+0x2c`, `+0x30`, `+0x34`, `+0x38`, `+0x3c` の 6 フィールドがすべて非 NULL か検証。
  1 つでも NULL なら `"Options Menu Creation Failed... Are your menu and art resources up to date?"`（0x00a2xxxx）。
- 背面探索: メニューシステムのスタック配列（`+0xe0`、最大 9 要素）を `FUN_0057cfa0(i)` で走査し、
  0x3f7（自分）に到達する前に 0x3f5（PauseMenu）が見つかれば `bVar1=true`。
  最後に `FUN_0058ceb0(0xfae, bVar1+1)` で trait 0xfae（user0）= 1 または 2 を設定。
  これは「Options がポーズメニューから開かれたか（背面に PauseMenu があるか）」の判別値で、ESC の戻り先制御に使う。

#### Load（FUN_005aea60(param_1)）
- `param_1 != '\0'` のとき `FUN_0058ceb0(0xfa1, 0x3f800000)`（trait 0xfa1=visible を 1.0f）。タイトル画面からの場合は 0。
- `FUN_0045e6a0()`（22.5 XBox セーブ変換）の戻り値 `cStack_141`。
- MainMenu(0x414) が存在しない、または XBox 変換が発生した場合のみ `FUN_0045d450()`（22.6 セーブフォルダ再走査）。
- セーブリスト単体 `DAT_00b33b00`（セーブマネージャのシングルトン）+ `0x6c` = リスト先頭。
  この連結リストを辿って有効エントリ数を数え、0 件なら `FUN_005ae6d0(...,0,0,0)` で空エントリを 1 件生成。
- 各エントリを `FUN_005ae6d0(buf, index, saveObj, count)` で生成し、リスト先頭の生成結果を保持。
- 末尾で `FUN_0058fba0(0)`（フォーカス更新）→ `FUN_00585190(0)`（リセット）→
  `FUN_0057f9f0(firstEntry, 0xfdd, 0)`（先頭行を選択状態に）。メニュー再表示のたびにリストを全再構築する。

#### Credits（FUN_0059d680）
- `*(int *)(iVar5+0x28) == 0` なら `"Credits Menu Creation Failed... Are your menu and art resources up to date?"`。
- `DAT_00b3b290 != '\0'`（デバッグ/開発フラグ）のとき、`FUN_00589930("background")`（22.7 名前検索）で背景タイルを取得し
  `FUN_0058ceb0(0xfa7, 0)`（trait 0xfa7=alpha を 0 = 非表示）。さらに MainMenu の背景も `FUN_005b5a80()` で隠す。
- `FUN_0058ceb0(0xfae, (*(char *)(menuSys+8) != 1))` → trait 0xfae（user0）= 0 または 1（開発表示の有無）。
- `FUN_0059d030()`（22.3）で Credits.txt を解析しスクロール本文を構築。
- 画面アスペクト比 `DAT_00b06c50 / DAT_00b06c4c` が `_DAT_00a31c70`（4:3 = 1.3333）と異なる場合、
  スクロールルート（`*(int *)(*(int *)(iVar5+0x28)+0x24)`）の +0x54 に `_DAT_00a6b808` を加算し、
  `FUN_00707370(0,0)` を呼ぶ（ワイド画面でのスクロール基準位置補正とマウス解放）。

### 22.3 Credits.txt スクロール構築 FUN_0059d030（0x0059d030）

`FUN_00430970("Data\Credits.txt",0,0x2800,0)` でアーカイブから読み込み、内部マークアップを解析して
1 行ずつテキストタイル（`FUN_00575870` で生成）をスクロールルートに追加する。

| タグ | 書式 | 処理 |
|---|---|---|
| `<C ...>` | `<C x y w h>` | 4 つの atol 値 ÷ `_DAT_00a3ddd8`（=1000.0f 相当）で RGBA を +0x4c/+0x50/+0x54/+0x58 に設定 |
| `<F n>` | `<F1>`.. | フォントインデックスを +0x3c に設定（`FUN_00576a30()` のフォントテーブル参照） |
| `<I ...>` | `<I x y idx>` | 画像タイルを挿入（`FUN_0059cc00`）、Y を画像高さ分だけ進める |
| `<J C\|R>` | | 行揃え: `C`→+0x40=2（中央）、それ以外→+0x40=4（右） |
| `<X±n>` `<Xn>` | | テキスト X オフセット +0x44 を加減算/設定 |
| `<Y±n>` `<Yn>` | | テキスト Y オフセット +0x48 を加減算/設定 |
| `*` | | 行末まで（コメント）スキップ |
| `\r` | | タイル高さ `*(float*)(iVar4+0x2c)` を Y に反映 |

- 解析用一時バッファは `FUN_00401f00`/`FUN_00401f20` で確保/解放（`__security_check_cookie` 付き）。
- 完了後 `FUN_00707610` / `FUN_00707980` / `FUN_00707370(0,1)` でレイアウト確定とマウス再有効化。

### 22.4 ルート登録 FUN_00584880（0x00584880）

```
void FUN_00584880(int *param_1, int param_2) {
  param_1[1] = param_2;                       // 親/所有ポインタ保持
  if (param_2 == 0) return;
  if (trait(0xfa5) == 0x00a69778/00a69770/00a69768/00a69764 のいずれか) {   // スタック型
    param_1[5] = vtable[0x34]();              // メニュー ID 記録
    menuSys = FUN_00582160(0,1);
    FUN_0057d640(vtable[0x34]());             // メニュー ID → 内部スロット解決
    if (*(int **)(menuSys + 0x9c) != param_1) {
      if (*(int *)(menuSys + 0x98) != 0) FUN_0058ceb0(0xfdd, 0);  // mouseover 解除
      *(int *)(menuSys + 0x98) = 0;
      *(int *)(menuSys + 0x9c) = 0;
    }
  }
}
```
- スタック方針（0xfa5）を持たないメニューは登録のみで終わる。
- スタック型のときはメニューシステムの「現在アクティブメニュー」(+0x9c) を更新し、旧メニューの mouseover(0xfdd) を解除する。

### 22.5 XBox セーブ変換 FUN_0045e6a0（0x0045e6a0）

`XBoxSaves\*.*` を `FindFirstFileA`/`FindNextFileA` で列挙し、各ファイルを `FUN_00430970`（アーカイブ開）＋展開で
`"%s%s%s.ess"` に書き出し、変換後に `DeleteFileA` で元ファイルを削除する。bool を返す。
Load メニュー表示時に毎回呼ばれ、XBox 版セーブの移行（1 回限り）を担う。

### 22.6 セーブフォルダ走査 FUN_0045d450（0x0045d450）

```
path = DAT_00b3f280 (セーブフォルダ) + PTR_DAT_00b05564 (区切り) + "*.ess"
FindFirstFileA(path)
  各ファイル（サイズ 0 以外）: _sprintf("%s%s%s", dir, sep, cFileName)
     obj = FUN_00401f00(0x160); FUN_00430970(path, 0, 0x20000, 0);
     obj->vtable = &PTR_FUN_00a39094; obj[0x55] = 0;
     FUN_00416650(obj, &LAB_00459450)          // リストへ挿入
FindClose
```
- this の `+0x6c` に連結リストの先頭を格納。既存リストは `FUN_00459400` で破棄してから作り直す。
- 各エントリは 0x160 バイトの `TESFile`（アーカイブ）派生オブジェクトで、`0x20000` バイトのバッファを持つ。

### 22.7 セーブスロット表示行生成 FUN_005ae6d0（0x005ae6d0）

`"save_game_template"`（`FUN_004028d0` で取得）と書式文字列 `DAT_00b38700`（`"%s %i - %s\n%s: %s"`）で
スロットテキストを組み立て、以下の trait を設定する。

| trait | 値 |
|---|---|
| 0xfa1 | visible = 1.0f |
| 0xfde | スロット種別 |
| 0xfae | user0 = param_3（スロット番号） |
| 0xfb1 | 組み立てた表示文字列 |
| 0xfa8 | listindex = param_3 + 0x65（= 101） |
| 0xff0 | リスト項目マーカー |

- 文字列中の空白をアンダースコアに置換し、`param_1+0x5c` と `__stricmp` で突き合わせる（既存スロット判定）。
- `param_3 == 0` のとき `_DAT_00b3b3f0` をクリアする（先頭スロット＝最新セーブ）。

### 22.8 深度再計算 FUN_00584980（0x00584980）

メニューシステムの子メニュー一覧（`FUN_00582160(0,1)` の `+0x68`、要素 `+0x34` にメニュー ID）を走査し、
HUD 系（0x400 / 0x3ed=HUDInfoMenu / 0x3f2=SleepWait）を除外して
`max(menu+0x18 + trait(0xfab))` を求める。その値に epsilon（`_DAT_00a309f0`）を加えて trait 0xfab（depth）に書き戻し、
スクロール同伴値（`+0x58`）を `val * _DAT_00a68fd0` で更新する。0x3f2（SleepWait）だけは `_DAT_00a3f3e8` でオフセット。
戻り値は `float10`（描画順の基準時刻）。

### 22.9 名前検索 FUN_00589930（0x00589930）

```
int FUN_00589930(this, char *name)      // ツリー再帰
  for each child in this->+0x34:
    if (__mbscmp(child->+0x08, name) == 0) return child;
    r = FUN_00589930(child, name); if (r) return r;
  return 0;
```
- メニューツリーをたどり、XML の要素名（例 `"background"`）からタイルオブジェクトを解決する。

### 22.10 trait アクセサ（確定）

| 関数 | 役割 |
|---|---|
| FUN_0058ceb0(token, value) | 現在メニューに trait 値を設定。内部で `FUN_0058b220(token)`（trait 記述子解決）→ `FUN_0058ca00(value)`（値格納）。既存レポート §3.2 の setter。 |
| FUN_00588bd0(this, token)  | `this+0x18` の trait 連結リストを走査し `token` 一致の float 値を返す。Ghidra では `this` が省略表示される。第 3 章の 0xfab/0xfa5 読み出しは本関数。 |

### 22.11 メニュー関連補助関数一覧（追記）

| アドレス | 関数 | 役割 |
|---|---|---|
| 0x0057cfa0 | FUN_0057cfa0 | `*(menu+0xe0+index*4)` = メニュースタック配列要素取得 |
| 0x0057f9f0 | FUN_0057f9f0 | リスト行選択/マウスオーバー状態機械（trait 0xff0/0xfdd/0xfa8/0xfc9/0xfe1-0xfe5） |
| 0x0058fba0 | FUN_0058fba0 | メニューフォーカス/入力更新（stackingtype 0xfa5 を参照） |
| 0x00585190 | FUN_00585190 | メニューリセット（visible 復帰・tooltip クリア・深度再計算） |
| 0x00582160 | FUN_00582160 | メニューシステム シングルトン取得（`DAT_00b3a6e0`、遅延生成） |
| 0x0058b220 | FUN_0058b220 | trait ID → trait 記述子解決 |
| 0x0058ca00 | FUN_0058ca00 | trait 記述子へ float 値を格納 |

### 22.12 シングルトン一覧（確定）

| シンボル | 内容 |
|---|---|
| DAT_00b3a6e0 | メニューシステム（`FUN_00582160` で遅延生成、`FUN_00401f00(0x134)`） |
| DAT_00b33b00 | セーブマネージャ（+0x6c にセーブファイル連結リスト先頭） |
| DAT_00b333c4 | PlayerCharacter シングルトン（第 21 章、+0x7f8 新規ゲームフラグ） |

### 22.13 Android 移植への示唆

- `app\src\main\cpp\ui\title_screen.cpp::handleMenuSelection()` の Load / Options / Credits 分岐は
  本節の処理順（XML ロード → 固有生成 → trait 設定 → リスト生成 → リセット）に合わせる。
- Load はメニュー再表示のたびにセーブフォルダを再走査する設計（`FUN_0045d450`）。Android 側も
  「一度キャッシュして使い回す」ではなく、表示時にディレクトリを列挙する実装が原作挙動に一致する。
- Options の trait 0xfae（user0）= 1/2 は「背面に PauseMenu があるか」の戻り先制御値。
- Credits は `Data\Credits.txt` の独自マークアップ（`<C>/<F>/<I>/<J>/<X>/<Y>/ *`）を解析する。移植時は
  このマークアップパーサ（`FUN_0059d030` 相当）が必要。

---

## 23. メニュー固有「vtable ペア」の正体（MSVC RTTI TypeDescriptor）

本章は、各メニューハンドラが参照する「ペア」の実体を確定させる。
結論として、これらは **vtable ではなく MSVC RTTI の `TypeDescriptor` レコード**であり、
ハンドラは `dynamic_cast` の型識別子としてこれを 2 回使っていた。

### 23.1 各ハンドラの先頭で起きていること

Options ハンドラ `FUN_005bd680` の先頭付近（デコンパイル整形後）:

```c
uVar3 = FUN_009832e6(uVar3, 0, &PTR_PTR_00b13240 /* .?AVTile@@   */, &PTR_PTR_00b13a74 /* .?AVTileMenu@@ */, 0);
iVar5 = FUN_009832e6(piVar4, 0, &PTR_PTR_00b0a018 /* .?AVMenu@@   */, &PTR_PTR_00b143ec /* .?AVOptionsMenu@@ */, 0);
```

この 2 呼び出しが「ペア」の正体である。

1. **XML ルート Tile オブジェクト → TileMenu**（第 1 引数がロード済みタイル、第 4 引数が `.?AVTileMenu@@`）
2. **Menu 派生オブジェクト → 具象メニュークラス**（第 4 引数が `.?AVOptionsMenu@@` など）

### 23.2 FUN_009832e6 = MSVC `__RTDynamicCast`

`FUN_009832e6`（0x009832e6）の逆コンパイル結果は次のとおりで、MSVC CRT の
`__RTDynamicCast`（C++ `dynamic_cast` ランタイムヘルパ）そのものである。

- 引数: `(void* obj, int offset, RTTICompleteObjectLocator* srcCOL, TypeDescriptor* dstTD, int throwFlag)`
- 内部で `FindSITargetTypeInstance` / `FindMITargetTypeInstance` / `FindVITargetTypeInstance` を呼び分け、
  失敗時は `FUN_00983d6e("Bad dynamic_cast!")` → `__CxxThrowException_8` で例外送出。
- 成功時は `PMDtoOffset` でポインタを調整して返す。

したがって「ペア」とは **`dynamic_cast` の (変換元, 変換先) の組**であり、vtable の組ではない。

### 23.3 TypeDescriptor レコードの形式（確定）

各レコードは **0x1c バイト境界**で並ぶ次の構造:

| オフセット | 内容 |
|---|---|
| +0x00 | vftable ポインタ（`TypeDescriptor::vftable`） |
| +0x04 | 予約 dword（0） |
| +0x08 | マングル名 ASCII（`.\?AV<class>@@` 形式、NUL 終端） |
| +0x18 | パディング（テスト値 `0x00004040` が見えるのは隣接レコードの境界） |

`TypeDescDump.java`（新規スクリプト）で +0x08 の `.\?AV` を走査して全域を列挙した結果が次節。

### 23.4 メニュー RTTI TypeDescriptor 一覧（0x00b13240 - 0x00b147d8）

0x00b13240 以降にメニュー固有ディスクリプタが連続配置されている（**`.data` 内**＝【訂正 2026-10-25, V103】`tmp/re/b07_vtable_index.md` の RTTI 全走査で TypeDescriptor 1,547 件はすべて `.data`、`.rdata` は 0 件。`.rdata` にあるのは CompleteObjectLocator のみ。0x00b13240 も .data VA 0xB02000–0xB32C00 帯）。

| アドレス | 型名 | アドレス | 型名 |
|---|---|---|---|
| 0x00b13240 | Tile | 0x00b13e44 | AudioMenu |
| 0x00b13254 | ContainerMenu | 0x00b13e5c | BreathMenu |
| 0x00b13270 | LoadingMenu | 0x00b13e78 | ClassMenu |
| 0x00b1328c | MessageMenu | 0x00b13f90 | MainMenu |
| 0x00b132a8 | StatsMenu | 0x00b13fa8 | CreditsMenu |
| 0x00b132c0 | HUDSubtitleMenu | 0x00b13fd0 | EffectSettingMenu |
| 0x00b132e0 | SleepWaitMenu | 0x00b13ff0 | EnchantmentMenu |
| 0x00b132fc | PauseMenu | 0x00b14010 | GameplayMenu |
| 0x00b13314 | LockPickMenu | 0x00b1402c | GenericMenu |
| 0x00b13330 | BookMenu | 0x00b14048 | HUDInfoMenu |
| 0x00b13348 | RaceSexMenu | 0x00b140c8 | HUDReticle |
| 0x00b13364 | MagicPopupMenu | 0x00b140e8 | InventoryMenu |
| 0x00b13384 | PersuasionMenu | 0x00b14104 | LevelUpMenu |
| 0x00b133a4 | SigilStoneMenu | 0x00b14178 | LoadgameMenu |
| 0x00b13ae4 | ControlsMenu | 0x00b14344 | MagicMenu |
| 0x00b13b5c | TextEditMenu | 0x00b14398 | MapMenu |
| 0x00b13ba8 | VideoMenu | 0x00b143b0 | NegotiateMenu |
| 0x00b13e28 | AlchemyMenu | 0x00b143cc | SpellPurchaseMenu |
| 0x00b143ec | OptionsMenu | 0x00b14744 | SaveMenu |
| 0x00b14408 | QuantityMenu | 0x00b1475c | SkillsMenu |
| 0x00b14424 | QuickKeysMenu | 0x00b1477c | SpellMakingMenu |
| 0x00b14504 | RechargeMenu | 0x00b1479c | TrainingMenu |
| 0x00b14728 | RepairMenu | 0x00b147b8 | VideoDisplayMenu |
| 0x00b13a74 | TileMenu | 0x00b14700 | RepairMenuList@RepairMenu |

同領域には Tile 系コンテナ（`NiTList<...>` / `NiTPointerMap<...>` / `NiTStringTemplateMap<...>` 等）の
ディスクリプタも混在する。`Menu` および `DialogMenu` / `HUDMainMenu` の基底寄りディスクリプタは
低番地側（0x00b0a018 = Menu, 0x00b0a02c = DialogMenu, 0x00b0a064 = HUDMainMenu）にあり、
メニュー本体ディスクリプタとは別クラスタを成す。

### 23.5 ハンドラ ⇔ 具象メニュークラス対応表（確定）

`FUN_009832e6` の第 4 引数（変換先 TypeDescriptor）を `RttiCastTargets.java`（新規スクリプト）で
全コードから機械的に抽出した結果。各行が 1 つの `dynamic_cast<クラス*>` に対応する。

| 具象クラス | TypeDescriptor | 使用ハンドラ |
|---|---|---|
| TileMenu | 0x00b13a74 | 全ハンドラ共通（Tile → TileMenu） |
| LoadingMenu | 0x00b13270 | FUN_00578e30, FUN_00578e90, FUN_005adcf0 |
| MessageMenu | 0x00b1328c | FUN_00579970, FUN_005bc8b0 |
| StatsMenu | 0x00b132a8 | FUN_0057a6f0 |
| ContainerMenu | 0x00b13254 | FUN_00599ee0, 0x00597b3a, 0x005bd4d6, 0x005c08d5 |
| HUDSubtitleMenu | 0x00b132c0 | FUN_0057acc0, FUN_0057add0, FUN_0057af10, FUN_0057afb0, FUN_0057b050, FUN_0057b0f0 |
| SleepWaitMenu | 0x00b132e0 | FUN_0057b420, FUN_005d6d20, FUN_005d7090 |
| PauseMenu | 0x00b132fc | FUN_0057b560, FUN_0057b600, FUN_005ae080, FUN_005bda90, 0x005bde9e |
| LockPickMenu | 0x00b13314 | FUN_0057b6a0, FUN_005af440, 0x005b0a2e |
| BookMenu | 0x00b13330 | FUN_0057b740, FUN_00586000, FUN_005962c0 |
| RaceSexMenu | 0x00b13348 | FUN_0057b7e0, FUN_005c9c70, FUN_005c9cd0, 0x005c2bb8, 0x005c9f88, 0x005c9fd8 |
| MagicPopupMenu | 0x00b13364 | FUN_0057bb20, FUN_0057bbf0, FUN_0057bcc0, FUN_005b3e50, FUN_005b3f00, FUN_005b4230, FUN_005b4a10, FUN_005b4e10 |
| SigilStoneMenu | 0x00b133a4 | FUN_005d1080, FUN_005d41e0, FUN_005d5200 |
| ControlsMenu | 0x00b13ae4 | FUN_0059b9e0, FUN_0059ba40, 0x0059b8ed |
| TextEditMenu | 0x00b13b5c | FUN_005dcf20 |
| VideoMenu | 0x00b13ba8 | FUN_005dde20, FUN_005deb80 |
| AlchemyMenu | 0x00b13e28 | FUN_00593810, FUN_005d0a20, FUN_005d1080, FUN_005d2070 |
| AudioMenu | 0x00b13e44 | FUN_00595380 |
| BreathMenu | 0x00b13e5c | FUN_00596470, FUN_00596550, FUN_005965c0 |
| ClassMenu | 0x00b13e78 | 0x00596a09, 0x005974f9, FUN_005d6390 |
| MainMenu | 0x00b13f90 | FUN_0059c890, FUN_0059c9f0, FUN_0059d680, FUN_005b6040 |
| CreditsMenu | 0x00b13fa8 | FUN_0059d680 |
| EffectSettingMenu | 0x00b13fd0 | FUN_005d5e50 |
| EnchantmentMenu | 0x00b13ff0 | FUN_005a1740, FUN_005a1ec0 |
| GameplayMenu | 0x00b14010 | FUN_005a3540 |
| GenericMenu | 0x00b1402c | FUN_005a3ff0 |
| HUDInfoMenu | 0x00b14048 | FUN_005a4840, FUN_00663070 |
| InventoryMenu | 0x00b140e8 | FUN_005ab5a0, 0x005c091a, 0x005c0966 |
| LevelUpMenu | 0x00b14104 | FUN_005ace20 |
| LoadgameMenu | 0x00b14178 | FUN_005aea60 |
| MagicMenu | 0x00b14344 | FUN_005b3760 |
| MapMenu | 0x00b14398 | FUN_005bb6c0 |
| NegotiateMenu | 0x00b143b0 | FUN_005bd080 |
| SpellPurchaseMenu | 0x00b143cc | 0x005bd50f, FUN_005d9590, 0x005d974f |
| **OptionsMenu** | **0x00b143ec** | **FUN_005bd680** |
| QuantityMenu | 0x00b14408 | FUN_005c05d0 |
| QuickKeysMenu | 0x00b14424 | FUN_005c1290 |
| RechargeMenu | 0x00b14504 | FUN_005ce840, FUN_005cf9db, FUN_005cfb50, FUN_005cfce0 |
| RepairMenu | 0x00b14728 | FUN_005d1e50, FUN_005d2070 |
| SaveMenu | 0x00b14744 | FUN_005d39a0, 0x005d33b5, 0x005d3b8d |
| SkillsMenu | 0x00b1475c | FUN_005d6390, 0x005d5a58 |
| TrainingMenu | 0x00b1479c | FUN_005dd4b0, 0x005dd40c |
| VideoDisplayMenu | 0x00b147b8 | 0x005ddb9e |
| DialogMenu | 0x00b0a02c | FUN_0057ab70, FUN_0057ac20, FUN_00583f40, FUN_005be270 |
| HUDMainMenu | 0x00b0a064 | FUN_0057a6f0, FUN_0057b190, FUN_0057b230, FUN_0057b2d0, FUN_005a5900, FUN_005a6040, FUN_005a64b0, FUN_005a6b00, FUN_00663070, FUN_00668070, FUN_0068ee90 |
| Menu（基底） | 0x00b0a018 | 全メニューハンドラ共通（121 箇所） |

補足:

- `PersuasionMenu`（0x00b13384）と `SpellMakingMenu`（0x00b1477c）には**直接の構成ハンドラが存在しない**。
  Persuasion は DialogMenu（0x00b0a02c）配下、SpellMaking は SpellPurchaseMenu 経由で開かれる。
- 1 ハンドラが複数クラスを cast するのは、親メニュー配下の子タイルをそれぞれ別クラスとして扱うため
  （例: FUN_0057a6f0 = StatsMenu と HUDMainMenu の両方を cast）。
- `.?AVMenu@@`（0x00b0a018）を第 3 引数に取る呼び出しは 121 箇所で、メニューシステム全体の共通プロローグ。
  同ディスクリプタは前掲 §22 のメニュー ID 体系とは独立した RTTI 上の基底型である。

### 23.6 Android 移植への示唆

- 原作のメニュー生成は「XML ルート Tile を取得 → TileMenu へ cast → 具象メニューへ cast」という
  2 段階の型確定を前提にしている。Android 側に対応する型階層は不要だが、
  **`<メニュー ID> → <具象クラス>` の対応表（§23.5）が原作の正典**として利用できる。
- 各メニューの初期化順序・固有処理は、§23.5 で得たハンドラ関数の逆コンパイルを起点に読むのが最短。
  たとえば Options の固有処理は `FUN_005bd680`、Load は `FUN_005aea60`、Credits は `FUN_0059d680`
  （§22 と一致）に集約されている。
- メニュー ID（0x3ed/0x3ee/0x3f2/0x3f5/0x3f7/0x40e/0x40f/0x414/0x417 など）と本節の
  クラス対応表を突き合わせることで、`title_screen.cpp` の分岐を原作準拠に拡張できる。

### 23.7 本章で新規追加した解析スクリプト

| スクリプト | 用途 |
|---|---|
| `RttiCastTargets.java` | ある TypeDescriptor を PUSH する全命令を走査し、近傍の別ディスクリプタとともに (呼び出し元関数, 変換先クラス) を出力 |
| `TypeDescDump.java` | 指定アドレス範囲を走査し `.\?AV` で始まる RTTI TypeDescriptor 名を列挙 |

---

## 24. Options メニューファミリーのレイアウト（XML 静的解析）

本章は Oblivion.exe のコード解析ではなく、原作が配布する **メニュー定義 XML** の静的解析結果である。抽出元は `Oblivion - Misc.bsa` 内の `menus\*.xml`（89 ファイル）。Ghidra は不要（§22 で扱ったハンドラ側コードと対になる「見た目・座標」の確定情報）。

### 24.1 対象ファイルと抽出結果

| ファイル | 行数 | メニュークラス | 背景サイズ (w×h) | 役割 |
|---|---|---|---|---|
| `options\options_menu.xml` | 213 | `OptionsMenu` | 240×360 (+40/+60) | Options トップ（6 / Xbox 7 ボタン） |
| `options\audio_menu.xml` | 539 | `AudioMenu` | 900×500 | 音量 5 スライダー |
| `options\video_menu.xml` | 2120 | `VideoMenu` | 900×600 | 描画設定 27 項目（スクロールリスト） |
| `options\video_display_menu.xml` | 130 | `VideoDisplayMenu` | 520×680 | 解像度リスト |
| `options\gameplay_menu.xml` | 490 | `GameplayMenu` | 790×528 | 難易度 + トグル 6 |
| `options\controls_menu.xml` | 873 | `ControlsMenu` | 666×580 | 2 ページ（感度 / キー割当） |
| `options\downloads_menu.xml` | 302 | `DownloadsMenu` | — | Xbox Live 限定（PC 版では非表示） |
| `options\xcontrols_menu.xml` | 570 | — | — | Xbox 用代替レイアウト |

抽出ツリー: `tmp\bsa_misc\menus\`（`chargen\ dialog\ generic\ main\ message\ options\ prefabs\` + ルート `*_menu.xml` + `strings.xml`）

### 24.2 共通骨格（全子画面で同一）

```xml
<menu name="AudioMenu">
  <class> &AudioMenu; </class>
  <stackingtype> &no_click_past; </stackingtype>
  <alpha> 0 </alpha>
  <locus> &true; </locus>
  <explorefade> 0.25 </explorefade>
  ...
  <xbuttonb> <ref src="audio_return_button" trait="clicked"/> </xbuttonb>
  <xbuttony> <ref src="audio_defaults_button" trait="clicked"/> </xbuttony>
</menu>
```

- `&no_click_past;` = 背後への入力を遮断。
- `alpha 0` = 開いた直後は透明でフェードイン。
- `explorefade 0.25` = 探索（非ポーズ）中のみのフェード量。
- `locus &true;` = フォーカス（キーボード操作）対象。
- 全画面共通のテキスト色は `rgb(117,59,33)`。

背景は全画面が `prefabs\generic_background.xml` を include して中央寄せする:

```
x = (screen().width  - me().width ) / 2
y = (screen().height - me().height) / 2
```

include 直後に `user0`（幅）/ `user1`（高さ）を上書きするのが、各画面がサイズを指定する唯一の方法。`generic_background.xml` は 4 枚を組み合わせる: `Menus\GenericBackground\{edge_corners, edge_horizontal, edge_vertical, center_background}.dds`。

下部ボタンは全画面が `prefabs\button_long.xml` を include する（177×44、depth 3）。位置は必ず **return ボタン基準**で決まる（Gameplay の実例）:

- Return: `x = parent.width - me.width - 30`, `y = parent.height - me.height - 20`
- Defaults: `x = return.x - me.width - 10`（Xenon は -40）, `y = return.y`
- `user0` = 表示文字列（`strings()._return` / `_defaults`）、`user20` = Xbox ボタン絵、`clicksound 2`。
- 幅・高さは `button_long.xml` 側で `177` / `44` 固定。

ボタン背景テクスチャは `button_long.xml` の `<filename>` が `me()._filename_`（`user20` 未設定時のフォールバック）を参照するため、Options 系 XML には明示されていない。抽出済みの 177×44 素材 `Menus\Container\cont_button_long_off.dds` / `_on.dds` が対応すると **推定**（コード側でユーザ20/ファイル名を注入している可能性がある）。

### 24.3 options_menu.xml（トップ）

```xml
<menu name="OptionsMenu">
  <class> &OptionsMenu; </class>
  <stackingtype> &no_click_past; </stackingtype>
  <alpha> 0 </alpha>
  <locus> &true; </locus>
  <explorefade> 0.25 </explorefade>
  <user0> ... </user0>   <!-- True if from pause menu -->
  <xbuttonb> <ref src="options_return_button" trait="clicked"/> </xbuttonb>
</menu>
```

- `user0` = ポーズメニュー経由で開いたか（真なら背景高 +40px、ポーズ表示を出す）。Xbox は更に +60。
- `_top_button_y = (background.height - return_button.height * (5 [+1 xbox])) / 2 + pause offset` → ボタン列全体を背景の縦中央に配置。
- `_button_rect_height = return_button.height`。
- `options_background`: `generic_background.xml` を include、`x`/`y` は画面中央、`user0 = 240`、`user1 = 360`（+40 pause / +60 xbox）。
- ポーズ表示:
  - `options_pause_indication_border_left` = `Menus\Shared\shared_decor_blue_left.dds`、35×17、depth 3、`x 30` `y 26`、`user0` のとき表示。
  - `options_pause_indication_border_right` = `shared_decor_blue_right.dds`、35×17、`x = parent.width - border_left.x - me.width`、`y 26`。
  - `options_pause_indication` (`<text>`) = `strings()._paused`、font 3、`rgb(51,79,142)`、alpha 255、depth 3、justify center、`x = parent.width/2`、`y 20`。
- ボタンは `button_floating_2.xml` を include して縦積み（`listindex` 順）:

| listindex | 名前 | 遷移先 | id / clicksound |
|---|---|---|---|
| 0 | `options_return_button` | 閉じる | 2 / 2 |
| 1 | `options_gameplay_button` | GameplayMenu | 5 / 1 |
| 2 | `options_video_button` | VideoMenu | 6 / 1 |
| 3 | `options_audio_button` | AudioMenu | 7 / 1 |
| 4 | `options_controls_button` | ControlsMenu | 8 / 1 |
| 5 | `options_downloads_button` | DownloadsMenu（Xbox のみ） | 9 / 1 |

- 各ボタン `_center_x = parent.width / 2`、`_top = _top_button_y + _button_rect_height * listindex`。
- ラベルは `strings()` の `_return` / `_gameplay` / `_video` / `_audio` / `_controls`。
- `button_floating_2.xml` のテクスチャは `Menus\Dialog\dialog_selection_full.dds` / `dialog_selection_cut.dds`。

### 24.4 audio_menu.xml

- `_y_buffer` = 40（項目間の縦間隔）。
- `_long_label_width` = 5 つのラベル幅の **最大値**（`copy` + `max` 連鎖）。全スライダーの左端をここに揃える。
- `_label_to_scrollbar_buffer` = 64。
- `audio_background` = 900×500（中央寄せ）。
- 5 行: `audio_master` / `audio_voice` / `audio_effect` / `audio_foot` / `audio_music`。各行は `*_label`(text) + `*_slider`(`horiz_floating_scroll.xml` include) + `*_slider_marker` + `*_slider_marker_2` で構成。
- スライダーは `user6` = マーカー id、`user8` = false（数値テキスト非表示）。`_full_width = me.width + horizontal_scroll_left.width + horizontal_scroll_right.width`。
- id 割り当て（原本直読で確定）: スライダー 1/3/5/7/9（master/voice/effect/foot/music）、スクロールマーカー `user6` 2/4/6/8/10、`audio_defaults_button` 11、`audio_return_button` 12。
- ボタン: `audio_defaults_button`(id 11) / `audio_return_button`(id 12)。`xbuttonb`/`xbuttony` が両者に束縛される。

### 24.5 gameplay_menu.xml

- `_y_buffer` = 24、`_label_to_scrollbar_buffer` = 64、`_long_label_width` は audio と同方式。
- `gameplay_background` = 790×528。
- 難易度: `gameplay_difficulty_label` + `gameplay_difficulty_slider`（`horiz_floating_scroll.xml`、id 1、depth 8、`repeathorizontal`）。
- トグル 6 個（`button_floating_2.xml`）: `general_subtitles` / `dialogue_subtitles` / `crosshair` / `rest_save` / `wait_save` / `travel_save`。
- ボタン: `gameplay_defaults_button`(id 9) / `gameplay_return_button`(id 10)。両者は `xup`/`xdown`/`xleft`/`xright` で相互にフォーカスを結ぶ。

### 24.6 video_menu.xml（スクロールリスト方式）

メニュー trait:

| trait | 値 | 意味 |
|---|---|---|
| `user0` | 27（Xbox 28） | 総項目数 |
| `user1` | 7 | 同時表示項目数 |
| `user2` | `video_main_rect.height / user1` | 1 項目の高さ |
| `user3` | — | 解像度フットノートの表示可否 |
| `user4` | コード設定 | 解像度テキスト |
| `user5` | コード設定 | アンチエイリアステキスト |

- `video_background` = 900×600。
- `_x_buffer` = `vertical_scroll_top.width`、`_y_buffer` = `video_return_button.height + 20`。
- `video_main_rect` (id 7, `target true`): `width = parent.width - 2*_x_buffer`、`height = parent.height - 2*_y_buffer`、`x = _x_buffer`、`y = 50`、`alpha 0`、`depth 3`、`user0 = me.width * 0.65`（第 2 列のセンタ X）。
- `video_vertical_scroll` (id 2) = `vert_floating_scroll.xml` include、`user1 0` / `user2 = VideoMenu.user0 - user8` / `user4 = user8 - 1` / `user5 0` / `user6 3` / `user8 = VideoMenu.user1`。
- **行カリング**: 各項目の `<visible>` は `me().y >= 0 && me().y + me().height <= parent().height` 相当で、画面外の行を描画しない。スクロールリストを成立させる要となるため、移植側でも必須。

項目一覧（スクロール順）:

| 順 | 名前 | 形式 |
|---|---|---|
| 1 | resolution | 左右矢印選択（`video_resolution_rect` + float_left/right）+ テキスト + フットノート |
| 2 | gamma | horizontal slider |
| 3 | texsize | toggle (`button_floating_2.xml`) |
| 4-9 | tree_lod / actor_lod / item_lod / object_lod / grass / viewdist | horizontal slider |
| 10-12 | LOD / distbuild / disttrees | toggle |
| 13-14 | intshad / extshad | horizontal slider |
| 15-18 | self_shadows / grass_shadows / canopy / shadow_filter | toggle |
| 19 | speclight | horizontal slider |
| 20-27 | hdr / bloom / water_detail / water_reflections / water_displacement / window_reflections / hair_detail / blood | toggle |
| 28 | anti-alias | 左右矢印選択（`video_antialias_rect`）+ テキスト（`user5` をコード設定） |

- スライダー系は `horiz_floating_scroll.xml`、トグル系は `button_floating_2.xml` を include。
- 矢印素材: `Menus\Shared\shared_arrow_left.dds` / `shared_arrow_right.dds`。
- ボタン: `video_defaults_button` / `video_return_button`（`button_long.xml`）。

### 24.7 video_display_menu.xml

`generic_background` を使わない独立画面（メニュー自身が `screen()/2 - background/2` で位置決め）。

- `video_display_background` (id 1, `target true`): `Menus\Shared\main_page_5.dds`、520×680、depth 1、`x 0` `y 0`。
- `video_display_text` (id 2): `strings()._resolutionlist`、justify left、`rgb(117,59,33)`、alpha 200、`wrapwidth = parent.width - 50`、`x 40` `y 60`。
- `video_first_text`〜`fifth_text` (id 4〜8): 静的固定文字列 `- 800 x 600` / `1080 x 607` / `1024 x 768` / `1280 x 720` / `1280 x 960`。各行の `y` は前行 + 60 / 40 / 40 / 40。
- `video_display_return_button` (id 3): `Menus\Container\cont_button_long_off.dds`、190×50、depth 31、`clicksound 2`、`x = parent.width - me.width / 2 + 150`、`y = video_fourth_text.y + 280`。
  - 子 `return_button_on`: `cont_button_long_on.dds`、176×51、`parent.alpha < 1` のとき表示。
  - 子 `return_button_text`: `strings()._return`、`rgb(117,59,33)`。

> 注: 解像度一覧は原作でも **固定 5 行**であり、実際の選択結果はコード側が保持する（Android では実機解像度をここへ流し込むことになる）。

### 24.8 controls_menu.xml（2 ページ + スクロールリスト）

メニュー trait:

| trait | 値 | 意味 |
|---|---|---|
| `user0` | 1 または 2 | ページ番号（これ自体がページ切替） |
| `user1` | `controls_main_rect.height / vertical_scroll.user8` | 1 行の高さ |
| `user2` | `strings()._move` | 左スティック見出し |
| `user3` | `strings()._look` | 右スティック見出し |
| `user4` | `&true;` / `&false;` | normal / selected モード |
| `user5` | コード設定 | デバイス名文字列 |

- `_button_buffer` = 50、`controls_background` = 666×580。
- **PAGE 1 (`controls_page_1`)**: sensitivity スライダー（`horiz_floating_scroll.xml`）、`invert_y` トグル、`swap_button`、左スティック / 右スティックのラベル + 設定値、`controls_return_button_2`。`user2`/`user3` が見出し文字列。
- **PAGE 2 (`controls_page_2`)**: デバイス切替（ハイライト + floating/left/right トグル + `effset_attribute_floating_end`）、`controls_device_text`（`user5` をコード設定）、`controls_main_rect` とその枠 5 枚（`shared_border_horizontal_1.dds` / `shared_border_vertical_2.dds`）、`controls_vertical_scroll` (id 2)、`controls_list_pane` (id 4)。
  - `controls_list_pane`: `clips true`、`height = childcount * ControlsMenu.user1`、`y = 0 - controls_vertical_scroll.user7 * ControlsMenu.user1`。**子はコードがテンプレートから生成**する。
  - `controls_vertical_scroll`: `user1 0` / `user2 = list_pane.childcount - user8` / `user3 1` / `user4 5` / `user5 0` / `user6 3` / `user8 6`。
  - 行テンプレート `controls_template_item`（フローティング背景）+ `controls_template_label` + `controls_template_button`。
- ボタン: `controls_return_button` (id 1, page 2 のみ)、`controls_more_button` (id 9, `_controls`, page 1 のみ)、`controls_defaults_button` (id 10, page 2 のみ)。

### 24.9 スクロールバー プレハブの trait 仕様（確定）

`vert_floating_scroll.xml`: 子 `vertical_scroll_top` / `vertical_scroll_bottom` / `vertical_scroll_line` / `vertical_scroll_marker`。テクスチャは `Menus\Dialog\dialog_scrollbar_up.dds` / `_down.dds` / `_line.dds` / `_marker.dds`。

| trait | 意味 |
|---|---|
| `user1` | min 値（通常 0） |
| `user2` | max 値（項目数 - 表示数） |
| `user3` | 矢印クリック時の進み |
| `user4` | バー本体クリック時の進み |
| `user5` | 初期位置 |
| `user6` | マーカー id |
| `user7` | 現在値（エンジンが更新） |
| `user8` | 同時表示数 |

`horiz_floating_scroll.xml`: 子 `horizontal_scroll_left` / `horizontal_scroll_right` / マーカー。テクスチャは `Menus\Shared\horizontal_scrollbar_line.dds` / `horizontal_scrollbar_parts.dds`。バー本体を「左端 + 線 + 右端」で伸縮させるため、`_full_width = me.width + left.width + right.width` という計算が各画面に現れる。

### 24.10 テクスチャ対応表（全て抽出済みを確認）

| 画面 | テクスチャ | 抽出ファイル |
|---|---|---|
| Options ポーズ表示 | `Menus\Shared\shared_decor_blue_left/right.dds` | `shared__shared_decor_blue_left/right.png` |
| 共通背景 | `Menus\GenericBackground\{edge_corners,edge_horizontal,edge_vertical,center_background}.dds` | `genericbackground__*.png` |
| トグルボタン | `Menus\Dialog\dialog_selection_full/cut.dds` | `dialog__dialog_selection_full/cut.png` |
| 長ボタン | `Menus\Container\cont_button_long_off/on.dds` | `container__cont_button_long_off/on.png`（+ `shared__shared_button_long_off/on.png`） |
| 解像度画面 | `Menus\Shared\main_page_5.dds` | `shared__main_page_5.png` |
| 左右矢印 | `Menus\Shared\shared_arrow_left/right.dds` | `shared__shared_arrow_left/right.png` |
| リスト枠 | `Menus\Shared\shared_border_horizontal_1.dds`, `shared_border_vertical_2.dds` | `shared__shared_border_horizontal_1.png`, `shared__shared_border_vertical_2.png` |
| 横スクロール | `Menus\Shared\horizontal_scrollbar_{left,line,marker,parts,right}.dds` | `shared__horizontal_scrollbar_*.png` |
| 縦スクロール | `Menus\Dialog\dialog_scrollbar_{up,down,line,line_cut,marker}.dds` | `dialog__dialog_scrollbar_*.png` |
| タブ / 空プレビュー | `shared_page_tabs.dds`, `shared_empty_large.dds` | `shared__shared_page_tabs.png`, `shared__shared_empty_large.png` |

### 24.11 Android 移植への示唆

1. **レイアウトは XML から機械的に復元できる**。`docs\MENU_XML_INTERPRETER_DESIGN.md` の M4（`MenuUiBuilder`）をそのまま Options ファミリーに適用するのが最短。座標式（`copy`/`sub`/`div`、`me()`/`parent()`/`screen()`）は既に評価器が実装済み。
2. **追加実装が必要な要素**（現設計では out-of-scope 扱い）:
   - リストスクロール UI（`vert_floating_scroll` の `user1..user8` と `list_pane` の `childcount` 連動）。
   - `<visible>` による行カリング（`video_menu.xml` の画面外行の非描画）。
   - テンプレートからの行生成（`controls_list_pane` は子を作る側がコード）。
3. `video_display_menu.xml` の解像度一覧は原作でも固定 5 行 + コード側の選択状態保持。Android では実機の解像度 / アンチエイリアス可否をコードから注入する設計に合わせる（原作も `user4` / `user5` をコード設定している）。
4. 現時点で `app\src\main\cpp\ui\title_screen.cpp` に Options 系メニューの参照は皆無 → **未移植**。`OptionsMenu`(0x3f7) の起動ハンドラは §22 で特定済み（`FUN_005bd680`）なので、移植時の入口はここ。
5. `downloads_menu.xml` / `xcontrols_menu.xml` は Xbox Live 専用のため PC 版移植対象外。ただし `xcontrols_menu.xml` は Xbox コントローラ対応時に参照価値がある。

---

## 25. セーブ・ロード メニューのレイアウト（XML 静的解析）

対象: `Menus\Options\save_menu.xml` / `load_menu.xml` と、両者が `include` する
`Menus\Prefabs\vertical_scroll.xml` / `focus_box.xml` / `button_long.xml` / `generic_background.xml`。
`save_menu` と `load_menu` はほぼ同一の骨格で、相違点は §25.4 に集約する。

### 25.1 対象ファイルと抽出結果

`Oblivion - Misc.bsa` から展開済みの XML（`tmp\bsa_misc\menus\...`）と、
`Oblivion - Textures - Compressed.bsa` から展開済みのテクスチャ PNG（`tmp\extracted_menus_full\menus\*.png`）を静的解析した。

- 抽出パイプラインは `tools\BSAFileExtractor\BSAFileExtractor.py` と `tmp\extract_menus_full.py`
  （`--tier menus|menus80|menus50`）。**3 段階（100%/80%/50%）すべて展開済み**であり、再抽出は不要。
- 以前「素材が 5 つ不足」と見えたのは、`tmp\bsa_textures_title` が
  **タイトル系アセットのみの部分抽出（29 ファイル）**だったためで、セーブ/ロードの素材は
  別フォルダ `tmp\extracted_menus_full\menus\` に最初から揃っている。誤認に注意。

### 25.2 共通骨格

両メニューともトップ属性はほぼ同一。

| 属性 | save_menu | load_menu |
|---|---|---|
| `name` | `SaveMenu` | `LoadMenu` |
| `class` | `&SaveMenu;` | `&LoadMenu;` |
| `stackingtype` | `no_click_past` | 同左 |
| alpha / explorefade / menufade | 0 / 0.25 / 0.25 | 同左 |
| `locus` | true | 同左 |
| `_item_height` | 82 | 82 |
| `user0` | true（既存セーブ有無 = ハイライト制御） | （無し） |
| `xbuttonb` | `save_button_return.clicked` | `load_return_button.clicked` |

背景は共通プレハブ `generic_background.xml`（`target` / `depth 1` / `locus`）。
save は `user0=1020` / `user1=614` の無地、load は `filename = Menus\Level_up\level_up_background.dds`（1020×614）。

### 25.3 save_menu.xml

`save_background` 配下の子（すべて親座標基準）。

| 要素 | id | 主な値 |
|---|---|---|
| `save_instructions` (text) | - | `font3` / `visible = not xbox` / `string = _savemenuinstructions` / `justify center` / `x = parent.width/2` / `y 10` / `alpha 255` / `rgb 117,59,33` |
| `save_lines` (image) | - | `Menus\Loading\loading_save_lines.dds` / `420×600` / `zoom 124` / `x = LoadMenu.x` / `y 18` |
| `save_list` (rect, clipwindow) | 5 | `locus` / `height = _item_height*6`（=492）/ `width = save_lines.width`（=420）/ `x 20` / `y 58` |
| `save_scroll_bar` (image) | 3 | `include vertical_scroll.xml` / `x = parent.width − me.width/2 + 10` / `y 20` / `height = parent.height − me.y` / `depth 20` |
| `save_list_pane` (rect) | 9 | `locus` / `width = parent.width` / `height = childcount*_item_height` / `x 0` / `y = (0 − save_scroll_bar.user7)*_item_height` / `clips` |
| `save_center_line` (image) | - | `loading_save_center_fold.dds` / `70×parent.height` / `zoom 124` / 中央 / `y 0` |
| `save_Picture_background` (image) | 6 | `loading_save_wide_frame.dds` / `458×262` / `zoom 116` / `x = parent.width/2+30` / `y 64` / `locus` |
| `save_Picture` (image) | 6 | `shared_empty_large.dds` / `width = bg.width−10` / `height = bg.height−10` / `zoom 177` / `x = bg.x+5` / `y = bg.y+5` |
| `save_Text` (text) | 7 | `justify left` / `rgb 117,59,33` / `font1` / `alpha 200` / `wrapwidth = parent.width−600` / `x = save_Picture.x` / `y = save_Picture.y + height + 20` |
| `save_delete_icon` (image) | - | `icon_xbox_x_large.dds` / `visible = xbox AND user0` / `64×64` / `x 618` |
| `save_delete_text` (text) | - | `string = _delete` / `visible = save_delete_icon.visible` |
| `save_button_return` (image) | 1 | `include button_long.xml` / `x = parent.width − me.width − 30` / `y = parent.height − me.height − 20` / `depth 4` / `user0 = _return` / `user20 = xbuttonb` / `userdefault = xboxhint` |

スクロールバーへの入力（save）：`user1 0` / `user2 = save_list_pane.child_count − me.user8` / `user3 1` / `user4 5` / `user5 0` / `user6 4`（marker id）/ `user8 6`（同時表示数）。`user7`（現在値）はエンジンが更新。

### 25.4 load_menu.xml（save との相違点）

`load_background` 以外の骨格は save と同一。相違は以下に限定される。

| 項目 | save_menu | load_menu |
|---|---|---|
| 背景 | 無地（1020×614） | `level_up_background.dds` |
| `load_scroll_bar` | `user1..user8` | **`user9 0` が追加**（手動ステップ） |
| `load_Picture` サイズ | `bg.width−10` × `bg.height−10` | `width = me.filewidth` × `bg.height−10` |
| `load_Picture` 縦位置 | なし | `cropy = max(0, 0 − (bg.height − me.user0)/256 * bg.height * 1.8)` / `zoom 176` / `x = bg.x+4` / `user0`（画像内有効高。**コードが設定**） |
| delete 表示条件 | `visible = xbox AND user0` | `visible = xbox` のみ |
| return ボタン y | `parent.height − me.height − 20` | **`parent.height − me.height/2 + 270`** |
| 行テンプレート y | `me.listindex*height` | `me.user0*height` |
| 行のカリング | `<visible> = me.y≥0 AND me.y+20 < parent.height` | 無し（カリング要素なし） |

`load_return_button` の y 式が save と異なる点は意図的な差（ロード画面はリスト下端の余白が異なる）と判断。Android 側は
XML 式をそのまま評価すれば再現できるため、個別のハードコードは不要。

### 25.5 スクロールバー プレハブ vertical_scroll.xml

`Menus\Shared\all_general_scrollbar.dds` をソースに、`cropx 32` / `width 20` / `height 300` で構成。`vert_floating_scroll`（§24.9）とは別物で、こちらは save/load 用の「汎用ストリップ」版。

| trait | 意味 |
|---|---|
| `user1` | min 値（通常 0） |
| `user2` | max 値（通常 100。save/load では `child_count − user8` をコード設定） |
| `user3` | 矢印クリック時の進み（1） |
| `user4` | バー本体クリック時の進み（10） |
| `user5` | 初期位置（0） |
| `user6` | マーカーのドラッグ id（-1 = なし。save/load は 4） |
| `user7` | 現在値（`vertical_scroll_marker._value_scrolled_to`、**エンジン更新。設定しない**） |
| `user8` | 同時表示数（5。save/load は 6） |
| `user9` | 手動ステップ（0） |
| `user10` | 予約 |

`_scrollable_range = max(user2 − user1, 0)`。子は `vertical_scroll_topside` / `vertical_scroll_bottomside` /
`vertical_scroll_top` / `vertical_scroll_bottom`（`cropy 98`, 20×32）/ `vertical_scroll_marker`
（`cropy 32`, 20×42, `y = (parent.height − me.height) * ((_value_scrolled_to − user1)/_scrollable_range)`）。
`visible = (user2 > 0)`。

### 25.6 focus_box プレハブ

`FocusBox`（`locus`）。`focus_center`（`focus_center_x4.dds`, `x/y −1`, `w = parent.width+2`, `h = parent.height+2`）を
中心に、上下左右のタイル（`focus_top/bottom/left/right`）と四隅（`focus_top_left/right`, `focus_bottom_left/right`）で枠を描く。
右下隅だけ子 `fade_right`（8×8）+ `fade_bottom`（8×8）を持つ。save/load では `save_FocusBox` / `save_FocusBox`（id 2）として
`user15 = parent.depth + 0.5` で深度挿入される。

### 25.7 スロット行テンプレートと実行時生成（§22.6/§22.7 連携）

`save_game_template` → `rect "SAVES"`（`save_menu.xml` 内）は行 1 つの雛形で、実行時にコード側が複製して
スロットごとの行を作る。雛形の要点：

- `alpha 0` / `user10 false` / `focusinset 8` / `locus` / `target` / `repeatvertical true` / `depth 5`
- カリング: `visible = (me.y ≥ 0 AND me.y + 20 < parent.height)`
- `height = _item_height`（=82）/ `width = parent.width − 15` / `y = listindex*height` / `clips`
- `user0 = listindex` / `user1 = "Save Game Image File Name"` / `user2 = "Save Game Name"` / `user3 = "SaveGameName"`
- `xscroll = listindex − ceil(user8/2) + 1`
- 子 `save_game_name`（text, `depth 1`, `string = parent.user3`, `rgb 117,59,33`, `alpha 255`, `wrapwidth 380`, `clips`, `x 6`, `y 10`）

この雛形に対する**実行時の値注入**は §22.7 `FUN_005ae6d0` が担う（表示文字列は `"%s %i - %s\n%s: %s"`、trait 0xfae=user0,
0xfa8=listindex=slot+0x65, 0xff0=リストマーカー）。セーブフォルダの列挙は §22.6 `FUN_0045d450`（`*.ess` 走査, 各エントリは
0x160 バイト `TESFile` 派生 + 0x20000 バイトバッファ）。したがって save/load 画面の移植は
「XML 雛形（本節）＋ 行生成コード（§22.7）＋ セーブ走査（§22.6）」の 3 点セットで初めて成立する。

load 側テンプレート `load_game_template` は y 起点が `me.user0*height` に変わる（save の `listindex` に相当）。
`LoadgameMenu`(0x00b14178) / `SaveMenu`(0x00b14744) の RTTI 対応は §23.5 を参照。

### 25.8 テクスチャ対応表（全て抽出済みを確認）

`tmp\extracted_menus_full\menus\` に存在（カッコ内は元解像度）。100/80/50 の 3 段すべてに存在するのは
`icons__icon_xbox_x_large` を除き共通。

| 用途 | 元 DDS | 抽出 PNG（解像度） |
|---|---|---|
| リスト枠 | `Menus\Loading\loading_save_lines.dds` | `loading__loading_save_lines.png`（512×512） |
| プレビュー枠 | `Menus\Loading\loading_save_wide_frame.dds` | `loading__loading_save_wide_frame.png`（512×256） |
| 中央区切り線 | `Menus\Loading\loading_save_center_fold.dds` | `loading__loading_save_center_fold.png`（64×512） |
| 通常枠 | `Menus\Loading\loading_save_normal_frame.dds` | `loading__loading_save_normal_frame.png`（512×512） |
| ロード背景 | `Menus\Level_up\level_up_background.dds` | `level_up__level_up_background.png`（1024×1024） |
| 空プレビュー | `Menus\Shared\shared_empty_large.dds` | `shared__shared_empty_large.png`（256×256） |
| 縦スクロール | `Menus\Shared\all_general_scrollbar.dds` | `shared__all_general_scrollbar.png`（64×128） |
| delete アイコン | `Menus\Icons\icon_xbox_x_large.dds` | `icons__icon_xbox_x_large.png`（64×64, 80/50 には無し） |
| フォーカス中心 | `Menus\Focus\focus_center_x4.dds` | `focus__focus_center_x4.png`（4×4） |

### 25.9 Android 移植への示唆

1. **レイアウトは XML から機械的に復元できる**（§24 と同じ結論）。座標式（`copy`/`sub`/`div`/`max`、`me()`/`parent()`）は
   既存評価器で評価可能。`cropy` と `me.filewidth` も式評価の対象に入れる必要がある。
2. **追加実装が必要な要素**: リストスクロール UI（`vertical_scroll.xml` の `user1..user9`）、
   `<visible>` 行カリング、テンプレート行生成（save/load の `repeatvertical`）、
   および行ごとの `xscroll = listindex − ceil(user8/2) + 1`。
3. **行生成コードの移植が必須**。§22.7 `FUN_005ae6d0` の表示文字列書式
   （`"%s %i - %s\n%s: %s"`）と trait 0xfae/0xfa8/0xff0 の意味を `save_menu` 雛形に適用する。
4. **セーブ走査は表示時に毎回**実行する（§22.6、`FUN_0045d450`）。キャッシュ再利用ではなく都度 `*.ess` 列挙。
5. `load_Picture` の `cropy` は画像内有効高（`user0`）をコードが設定する前提。Android では
   プレビュー画像から有効高を算出して注入する。
6. 現時点で `app\src\main\cpp\ui\` に save/load 画面の実装は無い（未移植）。入口は
   `SaveMenu`(0x00b14744) / `LoadgameMenu`(0x00b14178)、起動ハンドラは §23.5 の `FUN_005d39a0` 群 / `FUN_005aea60`。

---

## 26. video_menu（VideoMenu, 900×600）のレイアウト（XML 静的解析）

対象: `Data\Menus\Options\video_menu.xml`（71,739 バイト / 2,120 行、メニュー XML 中で最大）。
確定 2026-10-15。§24（Options ファミリー）の続き。値はすべて XML 名目座標（UI 空間）。

### 26.1 メニューメタ

| 項目 | 値 |
|---|---|
| menu name | `VideoMenu` |
| class | `&VideoMenu;` |
| stackingtype | `&no_click_past;` |
| alpha | 0（`me.alpha` は 0。実描画は子側で行う） |
| locus | `&true;` |
| explorefade / menufade | 0.25 |
| red / green / blue | 117 / 59 / 33 |
| user0（総項目数） | 27（非 Xbox）／ 1 + xbox |
| user1（同時表示数） | 7 |
| user2（行ピッチ） | `video_main_rect.height / user1` |
| user3 | 解像度脚注（`_widescreen`）の表示可否。コードが設定 |
| user4 | 解像度の表示文字列（コードが設定。`video_resolution_text` の string） |
| user5 | アンチエイリアスの表示文字列（コードが設定。`video_antialias_text` の string） |
| xbuttonb | → `video_return_button.clicked` |
| xbuttony | → `video_defaults_button.clicked` |

`strings()` から引く Trait 一覧（実在を確認済み）:
`_resolution` `_gamma` `_texturesize` `_treelod` `_actorlod` `_itemlod` `_objectlod` `_grass`
`_viewdist` `_distantlod` `_distbuild` `_disttrees` `_intshad` `_extshad` `_self_shadows`
`_grass_shadows` `_canopyshadows` `_shadowfiltering` `_speclight` `_hdr` `_bloom`
`_water_detail` `_water_reflections` `_water_displacement` `_window_reflections` `_blood`
`_antialiasing` `_hair_detail` `_onoff` `_defaults` `_return` `_widescreen`

注: `_alpha` / `_x_buffer` / `_y_buffer` / `_mouseover_any` も `trait=` で現れるが、これらは
strings() ではなくローカル trait（`me`/`parent` 等）への参照。

### 26.3 背景と main_rect の実寸

| 要素 | 値 |
|---|---|
| `video_background` | `generic_background.xml` を include（`_x_buffer = vertical_scroll_top.width`、`_y_buffer = video_return_button.height + 20`）。x = (screen.width − me.width)/2、y = (screen.height − me.height)/2 |
| 背景 user0 / user1 | 900 / 600（実効キャンバスは 900×600） |
| `_x_buffer` | 37（= `vertical_scroll_top.width`） |
| `_y_buffer` | 64（= `button_long.height` 44 + 20） |
| `video_main_rect` | id 7。**x = 37 / y = 50 / width = 900 − 37×2 = 826 / height = 600 − 64×2 = 472**。alpha 0、depth 3、locus true、`target`（ホイール受付） |
| `video_main_rect.user0` | `me.width × 0.65` = **536.9**（第 2 カラム＝スライダー／ボタンの中心 X） |
| `VideoMenu.user2`（行ピッチ） | 472 / 7 = **67.43** |

### 26.4 縦スクロールバー

`video_vertical_scroll` = `vert_floating_scroll.xml` include、image id 2。

| trait | 値 | 意味 |
|---|---|---|
| x | `parent.width` = 826 | main_rect 右端 |
| y | `vertical_scroll_top.height` = 50 | 上矢印の下端 |
| height | `parent.height − top.height − bottom.height` = 472 − 50 − 51 = **371** | レール長 |
| user1 | 0 | 最小値 |
| user2 | `VideoMenu.user0 − user8` = 27 − 7 = **20** | 最大値（＝総数 − 表示数。＝スクロール量の上限） |
| user4 | `user8 − 1` = **6** | ジャンプ距離 |
| user5 | 0 | 開始値 |
| user6 | 3 | マーカー id（ドラッグ有効化） |
| user8 | `VideoMenu.user1` = **7** | 同時表示数 |
| user7 | 実行時にコピーされる現在値。**実装側で設定してはならない** | |

スクロール可否は `user2 > 0` かつ `user10`（既定 true）で判定。

### 26.5 行リスト（27 行）

行 y は全行共通で

```
y = (<copy> 行番号 </copy> − video_vertical_scroll.user7) × VideoMenu.user2
```

行の可視条件（ラベル／ボタン／スライダー共通）:

```
visible = (me.y >= 0) AND (me.y + me.height <= parent.height) AND NOT xbox
```

| 行 | string trait | y の行番号 | コントロール | 種別 | id | マーカー id |
|---|---|---|---|---|---|---|
| 0 | `_resolution` | 0 | `video_resolution_rect`（矢印式） | range | rect 27 / left 8 / right 26 | - |
| 1 | `_gamma` | 1（xbox では 0） | `video_gamma_slider` | slider | 5 | 6 |
| 2 | `_texturesize` | 2 | `video_texsize_button` | button | 20 | - |
| 3 | `_treelod` | 3 | `video_tree_lod_slider` | slider | 12 | 13 |
| 4 | `_actorlod` | 4 | `video_actor_lod_slider` | slider | 14 | 15 |
| 5 | `_itemlod` | 5 | `video_item_lod_slider` | slider | 16 | 17 |
| 6 | `_objectlod` | 6 | `video_object_lod_slider` | slider | 18 | 19 |
| 7 | `_grass` | 7 | `video_grass_slider` | slider | 22 | 23 |
| 8 | `_viewdist` | 8 | `video_viewdist_slider` | slider | 28 | 29 |
| 9 | `_distantlod` | 9 | `video_LOD_button` | button | 9 | - |
| 10 | `_distbuild` | 10 | `video_distbuild_button` | button | 30 | - |
| 11 | `_disttrees` | 11 | `video_disttrees_button` | button | 31 | - |
| 12 | `_intshad` | 12 | `video_intshad_slider` | slider | 32 | 33 |
| 13 | `_extshad` | 13 | `video_extshad_slider` | slider | 34 | 35 |
| 14 | `_self_shadows` | 14 | `video_self_shadows_button` | button | 10 | - |
| 15 | `_grass_shadows` | 15 | `video_grass_shadows_button` | button | 21 | - |
| 16 | `_canopyshadows` | 16 | `video_canopy_button` | button | 11 | - |
| 17 | `_shadowfiltering` | 17 | `video_shadow_filter_button` | button | 48 | - |
| 18 | `_speclight` | 18 | `video_speclight_slider` | slider | 36 | 37 |
| 19 | `_hdr` | 19 | `video_hdr_button` | button | 38 | - |
| 20 | `_bloom` | 20 | `video_bloom_button` | button | 47 | - |
| 21 | `_water_detail` | 21 | `video_water_detail_button` | button | 39 | - |
| 22 | `_water_reflections` | 22 | `video_water_reflections_button` | button | 40 | - |
| 23 | `_water_displacement` | 23 | `video_water_displacement_button` | button | 41 | - |
| 24 | `_window_reflections` | 24 | `video_window_reflections_button` | button | 42 | - |
| 25 | `_blood` | 25 | `video_blood_button` | button | 43 | - |
| 26 | `_antialiasing` | 26 | `video_antialias_rect`（矢印式） | range | rect 44 / left 45 / right 46 | - |

- ラベルは `<text>`、`x = 0`、`alpha = 255`、色は VideoMenu の rgb（117/59/33）。
- ボタンの表示文字列は `strings():_onoff`（`button_floating_2` の `_top = ラベル.y − 12`）。
- 解像度・アンチエイリアスは `_onoff` ではなく現在値の文字列（`VideoMenu.user4` / `user5`）。
- 有効な行は 0〜26 の **27 行**。行番号 27 以降は存在しない（`user0 = 27` と一致）。

### 26.6 コントロールの共通ジオメトリ

**(a) ボタン（`button_floating_2.xml` include、`<rect>`）**

| trait | 値 |
|---|---|
| `_center_x` | `parent.user0` = 536.9 |
| `_top` | 対応ラベル.y − 12 |
| width | `child(button_text).width + 40` |
| height | 64（固定） |
| depth | 5 |
| x | `_center_x − child(button_floating).width / 2`（＝実質 user0 中心） |
| y | `_top` |
| `child(button_floating)` | `dialog_selection_full.dds`、幅 = max(parent.width, 104)、高 64、y = 3、parent の mouseover かつ target のときのみ可視 |
| `child(button_end)` | `dialog_selection_cut.dds`、104×64、`parent.width + 8 − me.width` |
| `child(button_text)` | font 1、justify center、depth 7、rgb = target ? (117,59,33) : (+128, alpha 196) |
| user1 | true = enabled |

**(b) スライダー（`horiz_floating_scroll.xml` を内部に include、`<image>`）**

スライダーは単体ではなく「マーカー画像（ハイライト枠）」の子として定義される:

| 要素 | 値 |
|---|---|
| マーカー画像 | `Menus\dialog\dialog_selection_full.dds`、`repeathorizontal`、depth 3 |
| マーカー width | `video_*_slider.width + 120` |
| マーカー height | 64 |
| マーカー x | `parent.user0 − me.width / 2`（＝ user0 中心） |
| マーカー y | 対応ラベル.y − 15 |
| マーカー子 `*_marker_2` | `dialog\dialog_selection_cut.dds`、104×64、x = `parent.width − 100` |
| スライダー x / y | 60 / 22（マーカー内相対） |
| スライダー width / height | 400（prefab 既定） / 16 |
| user4（ジャンプ距離） | 25 |
| user6（マーカー id） | 上表のとおり |
| user8 | `&false;`（数値表示は非表示） |
| レール素材 | `\Menus\Shared\horizontal_scrollbar_line.dds`、`repeathorizontal`、alpha = user13 ? 255 : 128 |
| 左矢印 | `horizontal_scrollbar_parts.dds` cropx 0、50×37、x = −49、y = −11 |
| 右矢印 | `horizontal_scrollbar_parts.dds` cropx 128、51×42、x = `parent.width − 1`、y = −11 |
| ノブ（マーカー image） | `horizontal_scrollbar_parts.dds` cropx 64、39×34、x = (parent.width − me.width) × 比率、y = −10、depth 6 |
| 左右の当たり判定 | `horizontal_scroll_leftside` / `rightside`（37 高、alpha 0、target = user13） |

左矢印→ n 段、右矢印→ n 段、サイドクリック→ user4 ジャンプ、ノブドラッグ→ `user8` 間隔。
`user13` は有効/無効、`user9` は 0〜1 の正規化現在値。

**(c) 範囲矢印（解像度 / アンチエイリアス）**

`video_resolution_left` / `_right`（および antialias 版）は `microsoft` 共通の左右矢印セット。

| trait | 値 |
|---|---|
| left / right 素材 | `\Menus\Shared\shared_arrow_left.dds` / `shared_arrow_right.dds`、121×36、depth 5 |
| left x | 288 |
| left y | `対応 text.y + text.height − me.height` / 2 |
| right x | `text.x + (text.x − left.x) − me.width` |
| 現在値テキスト | `justify center`、depth 1、x = `parent.user0`、y = `対応ラベル.y`、string = VideoMenu.user4 / user5 |
| rect（当たり判定） | `video_resolution_rect` は `video_resolution_floating` の x/y/width/height をコピー。`video_resolution_floating` = `dialog_selection_full.dds` 512×64、x = `left.x − 10`、y = 左矢印とテキストの縦中央合わせ |
| ハイライト端 | 子 `effset_range_floating_end` = `dialog_selection_cut.dds` 104×64、x = `parent.width + 8 − me.width` |
| 発光条件 | rect / left / right のいずれかが mouseover のとき alpha 255 |

### 26.7 フッター

`video_background` の直下、`video_main_rect` の外側に配置される。

| 要素 | 値 |
|---|---|
| `video_resolution_footnote` | font 3、`visible = VideoMenu.user3`、depth 3、x = 20、y = `parent.height − 40`（= 560）、string = `_widescreen`、色は VideoMenu rgb |
| `video_defaults_button` | `button_long.xml` include、id 4、depth 3。x = `video_return_button.x − me.width − (xenon ? 40 : 10)`、y = `video_return_button.y`、string = `_defaults`、clicksound 2、user20 = `xbuttony` |
| `video_return_button` | `button_long.xml` include、id 1、depth 3。x = `parent.width − me.width − 30`、y = `parent.height − me.height − 20`、string = `_return`、clicksound 2、user20 = `xbuttonb` |

`button_long.xml` の実寸: 177×44、font 既定 1、`user20 = 1` のときは通常ボタン
（`Menus\Shared\shared_button_long_off.dds` / `_on.dds`）、`user20 >= 2` のとき Xbox ボタン画像
（`Menus\Shared\all_xbox_buttons.dds` を cropx で切替、64×64）。

十字キーの巡回（非 Xbox）:

- return: left/right → defaults の mouseover、up → blood の mouseover
- defaults: left/right → return の mouseover、up → blood の mouseover
- resolution_rect: up → scroll 上端、down → gamma マーカー、left/right → 左右矢印
- antialias_rect: up → blood、down → scroll 下端、left/right → 左右矢印

### 26.8 hair_detail は無効化されている（重要）

`video_hair_detail_label` / `video_hair_detail_button` のブロックは
**コメントアウトされており、実行時には存在しない**。

```
1813: <!--text name="video_hair_detail_label">
1852: </rect-->
```

内部の行番号も `<copy> ?? </copy>`、id も `??` のままで、開発時のプレースホルダが
そのまま残っている。したがって **VideoMenu の行数は 27 行（0〜26）で確定**。
`_hair_detail` trait は strings 側に残っているが、この画面では参照されない
（HUD／他メニューでも未使用）。

### 26.9 Android 移植向け確定値（まとめ）

- 実効キャンバス 900×600。main_rect は **(37, 50) から 826×472**。
- 1 行あたりの送りは main_rect.height / 7 = **67.43**。表示は 7 行。
- ラベル列 X = 0（main_rect 左端）、コントロール列の中心 X = **536.9**（= 826 × 0.65）。
- ラベル（`<text>`）は x=0・可視判定は前述の culling 式のみ。
- ボタンは main_rect の X 中心に、ラベル y − 12 を上端として 64 高で描く。
- スライダーは幅 400・高 16。ハイライト枠はそれを中心に左右 60 ずつ広げた 520×64。
- 数値表示は `user8 = false` のため出さない。
- 色は常に (117, 59, 33)。非 target 時のみ +128 して alpha 196。
- Xbox 分岐では gamma 行だけ index が 0 に繰り上がる（他行は +1 ずれ込む）。
- 解像度とアンチエイリアスだけは矢印式（`shared_arrow_left/right.dds` 121×36）で、
  現在値はコード（`VideoMenu.user4` / `user5`）が設定する。

## 27. セーブスロットオブジェクト（0x160 構造体）と .ess セーブフォーマット（逆コンパイル）

> 既存 XML レイアウト（§25）に加え、save_slot_layout / save_slot_parse 相当を
> headless Ghidra（`D:\Cargo\ReaProj`、fresh import + createFunction + decompiler）で
> 逆コンパイルした結果。該当関数:
> - `save_slot_layout` @ 0x0045d450（スロット一覧構築）
> - `save_slot_obj_ctor` @ 0x00430970（0x160 確保）
> - `ess_file_load` @ 0x00585410 / `ess_query_time` @ 0x00590330
> - `data_reader_open` @ 0x0045f2e0 / `data_reader_size` @ 0x0045dbc0
> - `header_field_reader` @ 0x0045d5f0

### 27.1 セーブスロットオブジェクト（0x160 バイト）のレイアウト

スロット1個は 0x160 バイト。`save_slot_layout`(0x0045d450) が
`func_0x00401f00(0x160)` で確保し、リストに挿入する。

| オフセット | サイズ | 内容 |
|---|---|---|
| +0x00 | 4 | vtable `&UNK_00a39094` |
| +0x04 | 4 | 関数 ptr |
| +0x08 | 4 | 関数 ptr |
| +0x0c | 4 | ctor の param_4（種別フラグ） |
| +0x10..0x1c | 13B | 0 初期化 |
| +0x20 | 4 | param_3（0=load / 1=save） |
| +0x24 | 4 | bool |
| +0x28..0x38 | 0x11B | 初期化（+0x30 = -1 / 0xffffffff） |
| **+0x3c** | 0x104 | **name[260]**（strcpy、キャラ名） |
| +0x140..0x150 | 0x11B | 0 初期化 |
| +0x154 | 1 | 派生セーブスロット側で 0 初期化される byte（意味は未確定） |
| +0x15c | 4 | dword |
| **= 0x160** | | **1 スロット合計** |

- vtable `&UNK_00a39094`（0x90 0a 43 00 ...）＝ ctor の `&UNK_00a3636c` と
  **同一の関数エントリ列**（0x00430a90, 0x007481c0, 0x004307f0, 0x0042ff80,
  0x00430010, 0x00430ba0, 0x0042fe80, 0x00430240, ...）。両アドレスとも
  同じ vtable 実体を指す。
- ±パス構築: `lstrcpyA(0xb3f280 dir表記) + lstrcatA(0x00b05564 氏名) + &UNK_00a3a884`
  で `*.ess` を列挙 → `FindFirstFileA/FindNextFileA`。
- 表示名: `func_0x0098208b(sprintf)` に `&UNK_00a3a88c`(= "%s%s%s.ess") を渡す。
- `+0x20` が save なら `func_0x0042fe80(0, param_5)` を呼ぶ（セーブ専用フラグ）。

### 27.2 .ess ファイルのヘッダ（data_reader_size / header_field_reader）

`data_reader_size`(0x0045dbc0) はストリームコールバック `param_2[1]` で読み出す。

- **ヘッダマジック 12 バイト = `TES4SAVEGAME`（@0x00a38fa0）**。
  `func_0x00984166`(strncmp系)で先頭 4 バイト・12 バイトの両比較。
  一致しない場合エラーコード 0xd000 / 0xde0c 系。先頭 4 バイトが `CON ` に一致すると
  0xd000（デバイス名の誤検出）として弾く。
- version+1 バイトを `param_1+0x70`/`+0x71`、`*(byte*)(param_1+0x7c)` に保存。
  **セーブファイルバージョンはグローバル `iRam00b33b00 + 0x7c`**。
- version >= 0x52 (82): `+0x94` に 16 バイト、`+0xa4` に 4 バイト読み足す（GUID/追加ヘッダ）。
  version < 0x52: `+0x94..0xa4` を 0xffffffff 初期化。
- エラー時は vtable+0xc からハンドラ（0xd000 等）を呼ぶ。

`header_field_reader`(0x0045d5f0) はヘッダを **順次フィールド** として読む。

| 順 | version 条件 | サイズ | 内容 |
|---|---|---|---|
| 1 | > 0x37 | u32 | param_2（ver<0x38 は 0） |
| 2 | 常 | u8 長 + 文字列 | param_3（長さ接頭辞文字列、0 なら空） |
| 3 | >= 0x34 | u16 | param_4（ver<0x34 は 0） |
| 4 | 常 | u8 長 + 文字列 | param_5（キャラ名、長さ = bVar1） |
| 5 | 常 | u32 | param_6 |
| 6 | > 0x1c | u32 | param_8 |
| 7 | > 0x37 | 16B/4dword | param_7 tuple（ver<0x38 は func_0x004301a0 から代入） |
| 8 | 常 | 0x70 確保構造 | varray 構築（`iVar16*iVar5*3` バイト）、ver<0x2e で +0x24 をスキップ、memcpy、InterlockedIncrement |

- **バージョンゲート閾値**: 0x1c(28) / 0x2e(46) / 0x34(52) / 0x37(55) / 0x38(56) /
  0x51(81) / 0x52(82)。Steam 版は 0x50 代が想定。
- 読み終了後 `param_1+0x14 = 0`。

#### 27.2.1 セーブストリームの下位層とヘッダ I/O（v309）

`FUN_00430050` の read thunk は `(dst, size)` の 2 引数だけを
`FUN_004302B0` に転送する。`FUN_004302B0` は FILE* が未オープンなら
`FUN_0042FE80` で遅延 open し、下位の `FUN_00747E80` を呼び、
戻り値の読取バイト数を `[this+0x148]` に加算する。`ReadFile` の IAT
呼出しはこの経路に存在せず、thunk の out/flag 引数も read 本体には到達しない
[確定]。

下位層は zlib `gz*` や Win32 ファイル API ではなく、静的リンク CRT stdio
と自前バッファを組み合わせたストリーム層である [確定]。

| 関数 | 役割 |
|---|---|
| `FUN_00747E80` | read（`fread` 相当） |
| `FUN_00747E20` | seek（`fseek` 相当） |
| `FUN_00747F40` | write（`fwrite` 相当） |
| `FUN_00747D30` | flush |
| `FUN_0042FE80` | `rb`/`r+b` 等を選択する open |

CRT は PE の DLL import ではなく静的リンクされている [確定]。

### 27.3 セーブスロットの表示/保存まわりで判明した文字列定数

| アドレス | 内容 |
|---|---|
| 0x00a3a884 | `*.ess`（検索パターン） |
| 0x00a3a88c | `%s%s%s.ess`（表示名 sprintf パス） |
| 0x00a3a8e8 | `Save game version is %i.%02i and current version is %i.%02i, so ...`（版数差診断フォーマット） |
| 0x00a3a8f8 付近 | `%02i:%02i:%02i`（時:分:秒、再生時間） |
| 0x00a3aeb8 | `%s %i`（名前+番号） |
| 0x00a3b144 | `quicksave` |
| 0x00a3aad4 | `autosave` / `.bak` |
| 0x00a3a954 | `CON `（デバイス名誤検出チェック） |
| 0x00b3f280 | dir 表記ルート（バッファ） |

### 27.4 注意：ess_file_obj_load(0x0058cf40) は .ess 本体パーサではない

`func_0x0058cf40` の実体は **スクリプト VM 的なオペコード分岐**
（opcode 0x14/0x19/.../0x3c = 20..60 の連番、`piVar4[4]` を 0xbba/0xfe6/0xfde/0xfa2
と比較）。生 .ess バイナリを直接読み切るのではなく、**保存済みゲーム状態の
オブジェクト復元** を目的とする。.ess 全体の完全バイナリマップはメニュー表示に
不要であり、メニューで必要なのは §27.2 のヘッダフィールド（氏名・レベル・
再生時間・状態）のみ。

### 27.5 Android 移植向け確定値

- スロットは **0x160 バイトの固定オブジェクト**、`name[]` は +0x3c から 260 文字。
- ヘッダ先頭のマジックは **`TES4SAVEGAME`（12 バイト）**。
- バージョン byte はヘッダ冒頭付近（+0x70/0x71、グローバル +0x7c）で、
  表示名の再構築には version ゲート（0x34 / 0x37 / 0x38 / 0x52）を尊重する。
- 再生時間は `%02i:%02i:%02i`、表示名は `%s %i` / `Save %i - %s - ...` 系で整形。

### 27.6 v309 追補：保存処理・一覧生成・派生経路

- `FUN_0045F2E0` は mode 0〜3 のジャンプテーブルを持つ。mode 0 は
  `.ess` 名生成、ディレクトリ作成、`.bak` ローテーション、書モードの
  `new(0x154)` を行う。mode 1 は読モードの `new(0x154)`、mode 2 は
  既存オブジェクトの再 open、mode 3 は既存オブジェクトの再利用である
  [確定]。
- `new(0x154)` は基底ストリーム用、`new(0x160)` は
  `FUN_0045D450` が生成してリスト登録するセーブスロット用である。
  後者は vtable を `0xA39094` に差し替え、`+0x154` を 0 初期化する。
  `+0x154..+0x15F` の残り 11 バイトと byte の意味は未確定である。
- `FUN_0045D450` が `*.ess` を列挙してセーブスロット一覧を生成する。
  旧資料で一覧生成と扱っていた `FUN_0045D390` は、実際には
  `SaveQueuedAttachedAnimation` の対象判定・保存経路である [確定]。
- `FUN_0045E6A0` は `XBoxSaves\*.*` を列挙し、`0xD000` へ無条件 seek
  する独立経路である。`FUN_0045DBC0` の `CON ` 検出経路とは別であり、
  両者を同一分岐として扱ってはならない [確定]。
- version gate の比較対象は全サイトで SaveGame シングルトン
  `[0xB33B00]+0x7c` である。確認された閾値には 0x21、0x25、0x27、
  0x34、0x38、0x53、0x5B、0x5E、0x79 がある [確定]。
- `FUN_00464AB0` の size は size フィールド直後（offset 38）から末尾までの
  残長であり、`0x24 + len1 + len2 + thumb` と一致する。38B ヘッダとの差は
  比較対象が異なることによる偽問題である [確定]。

## 28. メニュー vtable 全列挙と未文書化メニューファミリー（逆コンパイル / RTTI、確定 2026-10-16）

### 28.1 手法

§20 の RTTI スキャンを基盤に `MenuVtables.java`（headless Ghidra、
`-process -noanalysis -postScript`）で非実行・初期化済みブロックを 4 バイト刻みで
走査し、MSVC RTTI の vtable レイアウトを検出した。

- 検出条件: 直前語（coldata ポインタ）→ `(int)readInt() & ~1 == 0`
  （RTTI complete-object `sig=0` / `sig=1`）、TypeDescriptor ポインタ（`colPtr+0xC`）
  → `colPtr+0x10` のクラス名が `.?AV` / `.?AU` で始まる。
- クラス名に `Menu` を含むものを抽出。
- **スロット数** = vtable 先頭からコード/データポインタが連続する個数（上限 512）。
  これが仮想関数テーブルのエントリ数（= デストラクタ + 仮想メソッド）。

結果: **実メニュークラス 50 件＋補助コンテナ 3 件＋基底 1 件 = 53 vtable**。

### 28.2 vtable スロット規則（全メニュー共通）

| スロット | 役割 | 備考 |
|---|---|---|
| [0] | デストラクタ | クラス固有、基底破棄呼出→`operator delete` |
| [1] | スカラ削除デストラクタ | 同上＋`param_2 & 1` 分岐 |
| [2] | 共通スタブ | ほぼ常に `FUN_0060cf60`（no-op/非対応既定） |
| [3] | HandleClick | クリックハンドラ（`buttonID`, `clickedTile`）。例: RaceSexMenu `FUN_005cc200` |
| [6][7] | 共通処理 | `FUN_00890b90` |
| [11] | Update 相当（Unk_0B） | メニュー固有の更新処理。未実装既定は `FUN_0060d0a0`（例: RaceSexMenu `FUN_005ce570`） |
| [12] | HandleKeyboardInput | キーボード入力ハンドラ。基底既定 `FUN_006fe080`（例: RaceSexMenu `FUN_005c3dd0`） |
| [13] | 共通デストラクタ系 | クラス固有の小関数 |
| [14] | 共通処理 | `FUN_00725da0`（一部はメニュー固有 15 番以降に拡張） |

※ スロット 3/11/12 の意味名は xOBSE `GameMenus.h` の Menu vtable と `tmp/re/v623_user_handleclick_xmlids_nametable_ruling.md` §0/§2 による。旧記述の「[3] init」「[11] handler」は誤り。

**共通関数（複数メニューで共有）**: `FUN_0060cf60`（既定スタブ）/
`FUN_0060d0a0`（既定ハンドラ）/ `FUN_006fe080` / `FUN_00890b90` /
`FUN_006f7070` / `FUN_00725da0` / `FUN_00982d85`（補助コンテナの
デフォルト実装）。

**デストラクタの同定規則**（逆コンパイル所見）: `func_0x<基底破棄>()` 呼出後、
`if (param_2 & 1) func_0x00401f20(param_1)`（operator delete）を呼ぶ
MSVC スカラデストラクタの定型。例: 基底 `Menu::FUN_005853f0`。

### 28.3 実メニュー vtable 一覧（ベースアドレス / スロット数 / 主要スロット関数）

| # | クラス名 | ベース | slots | [0] dtor | [3] HandleClick | [11] Update 相当 |
|---|---|---|---|---|---|---|
| 1 | Menu（基底） | 00a696dc | 15 | FUN_005853f0 | FUN_0060cf60 | FUN_0060d0a0 |
| 2 | ControlsMenu | 00a69ff4 | 19 | FUN_00587520 | FUN_0059c5e0 | FUN_0059bd80 |
| 3 | TextEditMenu | 00a6a04c | 35 | FUN_00587ac0 | FUN_005dd1b0 | FUN_005dd160 |
| 4 | VideoMenu | 00a6a09c | 15 | FUN_00587cd0 | FUN_005df160 | FUN_005ddea0 |
| 5 | TileMenu | 00a6af14 | 7 | FUN_005900f0 | FUN_005900d0 | — |
| 6 | AlchemyMenu | 00a6b1b4 | 15 | FUN_005936f0 | FUN_00595080 | FUN_00593af0 |
| 7 | AudioMenu | 00a6b29c | 15 | FUN_00595350 | FUN_00595790 | FUN_00595a20 |
| 8 | BookMenu | 00a6b334 | 15 | FUN_00595c40 | FUN_00595fc0 | FUN_0060d0a0 |
| 9 | BreathMenu | 00a6b404 | 15 | FUN_00596520 | FUN_0060cf60 | FUN_0060d0a0 |
| 10 | ClassMenu | 00a6b49c | 15 | FUN_00596fc0 | FUN_00596fe0 | FUN_005976b0 |
| 11 | ContainerMenu | 00a6b574 | 19 | FUN_00597af0 | FUN_0059a400 | FUN_00598710 |
| 12 | CreditsMenu | 00a6b784 | 15 | FUN_0059c9d0 | FUN_0060cf60 | FUN_0059ca70 |
| 13 | DialogMenu | 00a6b88c | 15 | FUN_0059e660 | FUN_0059f010 | FUN_0059f640 |
| 14 | EffectSettingMenu | 00a6b92c | 15 | FUN_0059fc30 | FUN_0059ff60 | FUN_005a0260 |
| 15 | EnchantmentMenu | 00a6ba0c | 15 | FUN_005a1ea0 | FUN_005a3160 | FUN_005a20c0 |
| 16 | GameplayMenu | 00a6bd0c | 15 | FUN_005a3430 | FUN_005a3860 | FUN_0060d0a0 |
| 17 | GenericMenu | 00a6bd9c | 15 | FUN_005a3ce0 | FUN_005a3d80 | FUN_0060d0a0 |
| 18 | HUDInfoMenu | 00a6bdf4 | 15 | FUN_005a4810 | FUN_0060cf60 | FUN_005a5540 |
| 19 | HUDMainMenu | 00a6bee4 | 15 | FUN_005a6ae0 | FUN_005a68c0 | FUN_005a6de0 |
| 20 | HUDSubtitleMenu | 00a6c0dc | 15 | FUN_005a9960 | FUN_0060cf60 | FUN_005a93b0 |
| 21 | InventoryMenu | 00a6c18c | 15 | FUN_005a9bb0 | FUN_005abbc0 | FUN_005aa1b0 |
| 22 | LevelUpMenu | 00a6c264 | 16 | FUN_005ac5b0 | FUN_005ac7b0 | FUN_0060d0a0 |
| 23 | LoadingMenu | 00a6c40c | 15 | FUN_005ae060 | FUN_0060cf60 | FUN_0060d0a0 |
| 24 | LoadgameMenu | 00a6c6bc | 15 | FUN_005ae6b0 | FUN_005aeed0 | FUN_0060d0a0 |
| 25 | LockPickMenu | 00a6c73c | 15 | FUN_005af410 | FUN_0060cf60 | FUN_005b11a0 |
| 26 | MagicMenu | 00a6c974 | 15 | FUN_005b28b0 | FUN_005b3990 | FUN_005b1410 |
| 27 | MagicPopupMenu | 00a6ca54 | 15 | FUN_005b3ed0 | FUN_0060cf60 | FUN_005b4080 |
| 28 | MainMenu | 00a6cb1c | 15 | FUN_005b6020 | FUN_005b64c0 | FUN_0060d0a0 |
| 29 | MapMenu | 00a6cc9c | 15 | FUN_005b87b0 | FUN_005bb880 | FUN_005b70f0 |
| 30 | MessageMenu | 00a6ce5c | 15 | FUN_005bc690 | FUN_005bcdd0 | FUN_0060d0a0 |
| 31 | NegotiateMenu | 00a6cf0c | 15 | FUN_005bd050 | FUN_005bd490 | FUN_005bd550 |
| 32 | OptionsMenu | 00a6cfac | 15 | FUN_005bd650 | FUN_005bd880 | FUN_0060d0a0 |
| 33 | PauseMenu | 00a6d03c | 15 | FUN_005bda60 | FUN_005bde70 | FUN_0060d0a0 |
| 34 | PersuasionMenu | 00a6d0cc | 15 | FUN_005be240 | FUN_005c0440 | FUN_005bec70 |
| 35 | QuantityMenu | 00a6d15c | 15 | FUN_005c05a0 | FUN_005c0820 | FUN_0060d0a0 |
| 36 | QuickKeysMenu | 00a6d1f4 | 23 | FUN_005c0cf0 | FUN_0060cf60 | FUN_0060d0a0 |
| 37 | RaceSexMenu（chargen） | 00a6d38c | 15 | FUN_005c4e20 | FUN_005cc200 | FUN_005ce570 |
| 38 | RechargeMenu | 00a6d45c | 19 | FUN_005ce820 | FUN_005cfd90 | FUN_005ceb50 |
| 39 | RepairMenu | 00a6d5b4 | 15 | FUN_005d1060 | FUN_005d22c0 | FUN_005ceb50 |
| 40 | SaveMenu | 00a6d624 | 31 | FUN_005d3630 | FUN_005d3d20 | FUN_0060d0a0 |
| 41 | SigilStoneMenu | 00a6d664 | 15 | FUN_005d4880 | FUN_005d5470 | FUN_005d5520 |
| 42 | SkillsMenu | 00a6d71c | 15 | FUN_005d56f0 | FUN_005d5e50 | FUN_005d5ab0 |
| 43 | SleepWaitMenu | 00a6d7c4 | 15 | FUN_005d6d00 | FUN_005d6a80 | FUN_0060d0a0 |
| 44 | SpellMakingMenu | 00a6d864 | 15 | FUN_005d7c80 | FUN_005d7ca0 | FUN_005d8130 |
| 45 | SpellPurchaseMenu | 00a6d8cc | 15 | FUN_005d8950 | FUN_005d9890 | FUN_005ceb50 |
| 46 | StatsMenu | 00a6d9dc | 15 | FUN_005d9d70 | FUN_005dcd70 | FUN_005da180 |
| 47 | TrainingMenu | 00a6dc74 | 15 | FUN_005dd310 | FUN_005dd3e0 | FUN_005ceb50 |
| 48 | VideoDisplayMenu | 00a6dccc | 15 | FUN_005dda20 | FUN_005ddb70 | FUN_0060d0a0 |
| 49 | MenuBGShader | 00a8cfd4 | 47 | FUN_007b1de0 | FUN_006f7070 | FUN_0060d0a0 |

補助コンテナクラス（`NiTList` 系。実メニューではないが RTTI に `Menu` を含む）:

| クラス名 | ベース | slots | 備考 |
|---|---|---|---|
| `?$NiTListBase@V?$DFALL@UVideoRes@VideoMenu@@@@UVideoRes@VideoMenu` | 00a69fe0 | 3 | VideoMenu の VideoRes リスト |
| `?$NiTPointerListBase@V?$DFALL@UVideoRes@VideoMenu@@@@UVideoRes@VideoMenu` | 00a6a034 | 3 | 同上 |
| `?$NiTList@UVideoRes@VideoMenu` | 00a6a08c | 19 | 同上（MapMenu 系にも共有） |
| `RepairMenuList@RepairMenu` | 00a6d5a4 | 19 | RepairMenu の項目リスト |

### 28.4 スロット 15 以降を持つ拡張メニュー

slots>15 のメニューは、[15] 以降に固有の追加仮想関数（リスト操作・項目描画）を持つ。

- **TextEditMenu**(35) / **SaveMenu**(31) / **QuickKeysMenu**(23) /
  **ControlsMenu**(19) / **ContainerMenu**(19) / **RechargeMenu**(19) /
  **RepairMenuList**(19) / **LevelUpMenu**(16)。
- 例 SaveMenu: [15]=FUN_00ac2e2c, [16]=FUN_005d4880, [17]=FUN_005d3fb0,
  [19]=FUN_005d5470, [20]=FUN_005d4260, [21]=FUN_005d4400。SaveMenu と
  SigilStoneMenu は [0]/[3] 系を共有（FUN_005d4880/FUN_005d5470/FUN_005d4260/
  FUN_005d4400）し、**セーブ一覧の行オブジェクト基底を共有**している。

### 28.5 未文書化メニューファミリーの役割（逆コンパイル所見）

`DecompOnly.java` で主要関数を逆コンパイルした結果（§23.5 のハンドラ表を補強）:

- **基底 Menu**: `FUN_005853f0`（デストラクタ）。スロット [0]..[14] のうち大半が
  既定スタブ `FUN_0060cf60` で、実質的にイベントディスパッチ基盤のみを持つ。
- **GenericMenu**: [0]=`FUN_005a3ce0`（デストラクタ: `func_0x005a3c60` 呼出）、
  [3]=`FUN_005a3d80`（HandleClick）、[13]=`FUN_005a3cd0`。§23.5 の設定項目ハンドラ
  `FUN_005a3ff0` は ID `0xfae..0xfc2`（21 個）の設定スライダー/トグルを構築し、
  `func_0x00588bd0(設定ID)` で各設定値を読み、グローバル配列 `0xb3b2e0` に格納、
  `uRam00b3b2d8=*(param_1+0x34)` / `iRam00b3b2dc=param_2` を更新する。
  Gameplay/Video/Audio の各設定画面はこの GenericMenu のインスタンスとして生成される。
- **MessageMenu**: [0]=`FUN_005bc690`（デストラクタ: `func_0x005bc4a0`）、
  [1]=`FUN_005bc510`、[3]=`FUN_005bcdd0`、[4]=`FUN_005bc770`、[5]=`FUN_005bc890`。
  `FUN_005bcdd0(param_1,param_2)` は表示種別 `param_2` に応じて処理分岐し、
  `param_2==2`→`func_0x005bccb0`、`param_2>3`→`func_0x0057de50(1)`。メニュー取得後
  `+0x98..+0xa4` を 0 クリアし、`*(char*)(+0xb0) = *(char*)(param_1+0x60) + param_2 - 4`
  でメッセージ種別を算出する。`FUN_005bc8b0(char*)` は文字列引数の関連処理。
- **FUN_00579970**: メニュー `0xfa8` 系の更新処理。グローバル
  `iRam00b3a6d8` / `piRam00b3a6dc` で前回値を保持し、vtable
  `[0xc]`/`[0x10]`/`[0x14]`（set 系）を呼び出す。
- **HUDMainMenu**: [0]=`FUN_005a6ae0`、[1]=`FUN_005a55f0`、[3]=`FUN_005a68c0`
  （HandleClick）、[8]=`FUN_005a6940`、[11]=`FUN_005a6de0`（Update 相当）、
  [13]=`FUN_005a6840`。HUD 常駐メニュー（体力/魔力/コンパス等）のクリック処理と更新系。
- **DialogMenu**: [0]=`FUN_0059e660`、[1]=`FUN_0059d8f0`、[2]=`FUN_0059da30`
  （PersuasionMenu の [2] と共有）、[3]=`FUN_0059f010`（HandleClick）、
  [4]=`FUN_0059db70`、[5]=`FUN_0059dca0`、[11]=`FUN_0059f640`（Update 相当）。
- **RaceSexMenu（chargen）**: [0]=`FUN_005c4e20`、[2]=`FUN_005c2790`、
  [3]=`FUN_005cc200`（HandleClick。buttonID を tile の user0 と比較して分岐）、
  [10]=`FUN_005c2870`、[11]=`FUN_005ce570`（Update 相当）、
  [12]=`FUN_005c3dd0`（HandleKeyboardInput）。新規ゲーム開始（§21）時の
  人種・性別・外見の選択 UI の構築は非仮想 builder `FUN_005ca010` が行う。
- **ClassMenu**: [0]=`FUN_00596fc0`、[3]=`FUN_00596fe0`（HandleClick）、
  [11]=`FUN_005976b0`（Update 相当）、[13]=`FUN_00596ce0`、[14]=`FUN_00596980`。
  chargen のクラス選択。

### 28.6 Android 移植向けメモ

- メニューは **共通基底 vtable（`FUN_0060cf60` 既定スタブ＋`FUN_0060d0a0` 既定
  ハンドラ）** と **クラス固有の [0]/[1]/[3] と必要な追加スロット** で構成される。
  Android 側の UI 実装では、共通スロット（イベントディスパッチ）は 1 系統に統一し、
  クラス固有スロットのみ各画面で実装すればよい。
- **行オブジェクト系メニュー**（SaveMenu/SigilStoneMenu/RepairMenu 等）は
  リスト項目の仮想関数を共有するため、行ウィジェット基底を 1 つ実装して
  Save/Load/Repair/Recharge で再利用できる。
- XML レイアウト（§24〜26）と vtable（本章）を突き合わせることで、
  各メニューの「表示要素（XML）」と「更新ロジック（vtable ハンドラ）」が対応する。

## 29. 残メニュー関数 6 件の詳細逆コンパイル（確定 2026-10-16）

§28.5 で役割のみ記載していた 6 関数を、`DecompOnly.java` で実際に逆コンパイルした。

### 29.1 手法と注意（`size=1` は誤検知だった）

- 対象プロジェクトは **`D:\Cargo\ReaProj` Fresh**（Oblivion.exe 解析済み）。
  `-process -noanalysis -postScript DecompOnly.java <addr...>` で実行。
- 出力の `size=1` は「プロジェクトが関数ボディを持たない」ことを示すだけで、
  **デコンパイラが生バイトからオンデマンド逆アセンブルして C を生成**する。
  既知関数 `0x005853f0` でも `size=1` のまま正常に本文が出ることを確認済み。
- 以前「本体なし」と判定したのは、**ログ整形フィルタ**が Ghidra の
  `INFO  DecompOnly.java> ` プレフィックス付き行（各 println の先頭行のみ）を
  残し、複数行にまたがる C 本文を落としていたため。生ログには全関数の本文が
  含まれる（`tmp\fam_out3.txt`、2713 行）。
- 結論: **残 6 関数はすべて当該プログラムに実在し、正常に逆コンパイル可能**。
  関数境界の欠落や別アドレスの問題はなかった。

### 29.2 HUDMainMenu

- **[3] HandleClick `FUN_005a68c0`**: `func_0x00589b70(0x3ec)`（メニュー 0x3ec の取得）→
  `func_0x005898f0` → `func_0x00589390(0xfb1)` → `func_0x00588bd0()` の値が
  `_UNK_00a2faa8` と一致するとき、スタック上のスロット値 9/10/0xb/0xc に応じて
  `FUN_005a5e80` / `005a5ef0` / `005a5f60` / `005a5fd0` を呼び分ける。
  HUD 常駐要素のサブ初期化（体力/魔力/コンパス等の個別スロット）。
- **[11] Update 相当 `FUN_005a6de0`**: HUD の毎フレーム更新（重量級）。
  `func_0x006ecc80`（HUD 有効判定）後、`this+0x54`/`+0x4c`/`+0x44`（サブ要素）の
  有無で分岐し、`*piRam00b333c4`（PlayerCharacter vtable）の `+0x174`/`+0x1e0`/
  `+0x198`/`+0x19d` を呼んで座標・向き・名前を取得。取得値は
  `func_0x0058ceb0(id, value)` で HUD 要素へ設定する（ID `0xfa1`/`0xfa7`/`0xfab`/
  `0xfae`/`0xfb0`/`0xfb3`/`0xfb4`/`0xfb7`/`0xfb8`/`0xfb9`/`0xfba` =
  テキスト・座標・スケール・アルファ・可視フラグ）。
  `piRam00b333c4[0x18e]` はコンパス/クエストマーカー、`piRam00b333c4[399]` は
  サブメニュー参照。`this+0x84`（登録要素数）/`this+0x90`（アクティブ数）ループで
  `*(this+0x78)+4`（vtable スロット 1）を呼び、要素をフェードアウト除去する。
- **[8] `FUN_005a6940` / [13] `FUN_005a6840`** は更新系の補助（§28.3 参照）。

### 29.3 DialogMenu

- **[3] HandleClick `FUN_0059f010(int* this, int id)`**: ボタン ID `id` ごとに分岐。
  - `id > 99`（数値入力・テキスト文字列 ID）: `func_0x00588c10(0xfde)` で
    テキストボックス取得、`func_0x0058ceb0(0xfa1, 1.0)`、`func_0x006b8660`
    （IME/文字入力状態）を処理。`func_0x006b8650` の結果から `this+0x22` と
    グローバル `uRam00b3b294` を更新し、`func_0x0059eb90`（ダイアログ再構築）へ。
  - `id == 4`: `func_0x005ef930` → 再構築 `func_0x0059eb90`。
  - `id == 7`: `0x3f1` 取得後 `func_0x00582160(0,1,0,0xfdd,0)`（メニュー 0xfdd を開く）、
    `func_0x0057f9f0`・`func_0x0058fba0(0)`・`func_0x0057de50(1)`（トランジション）、
    vtable `+0x14` を `(7, ...)` で呼出 → `func_0x005c01d0`。
  - `id == 8` / `9` / `0xd` / `0x10`: `func_0x0052ed50(5,0)` で選択対象を取得し、
    `func_0x0052f790(this[0x18], iRam00b333c4, ...)` で実行。グローバル
    `uRam00b131f8` に **1/2/3/4**（結果コード）を設定。後処理として
    `func_0x0057a8d0`（8）/ `func_0x0057a940`（9）/ `func_0x005cfce0`（0xd）/
    `func_0x005d9590`（0x10）を呼ぶ。
  - `id == 3` / `10`: `func_0x0057de50(2)`、`this[0x19] = 0`。
  → 「説得・賄賂・盗む・呪文・アイテム」等の各アクション ID ハンドラ。
- **[11] Update 相当 `FUN_0059f640(int this)`**: 戻り値はメニュー ID。
  `func_0x00578fe0()`（現在メニュー ID）が `0x3f1`/`0x3f0`/`0x40d`/`0x404`/`0x40b`/
  `0x419`（ダイアログ系・コンソール系）のいずれかなら処理をスキップ。
  `cRam00b3b298` フラグで `func_0x006b7220`/`func_0x006b7190`（テキスト入力の
  開始・終了）を制御。`this+0x60`（テキストボックス）の vtable `+0x304`・`+0x33c`
  を呼ぶ。`this+0x6c`（フェードタイマ、int、負値で逆方向）と `this+0x68`（経過 float）
  からグローバル `fRam00b13fcc`（0..1 のフェード係数）を算出する。

### 29.4 RaceSexMenu（chargen）

- **[3] HandleClick `FUN_005cc200(int this, int id)`**: 1586 行の大規模クリックハンドラ（init ではない）。
  buttonID (`id`) を tile の user0 (`0xFAE`) と比較して分岐する。スタック上に
  一時 UI/リスト項目オブジェクト（`apuStack_338` 等）を構築する。
  - `func_0x00419b10`（93 回）＝リスト/配列への追加、`func_0x00588bd0`（71 回）
    ＝ゲーム設定値の読み出し、`func_0x005c3440`（28 回）/`func_0x005c3110`（24 回）
    ＝ RaceSex 固有のヘルパ（人種・顔・髪・目の項目生成）。
  - `func_0x0058ceb0(id, value)` で UI 要素値を設定、`func_0x00579c10`（4 回）
    で選択確定メッセージを生成。
  → 新規ゲーム開始（§21）時の人種・性別・外見・髪型・目の選択 UI の構築は
  非仮想 builder `FUN_005ca010` が行う（本関数はクリック処理）。

### 29.5 ClassMenu（chargen）

- **[11] Update 相当 `FUN_005976b0(int* this)`**: `func_0x00578fe0()` が `0x41b`
  （ClassMenu のメニュー ID）と等しいとき `cRam00b3b274 = 1` を立てて戻る。
  それ以外では `cRam00b3b274` が立っていれば選択インデックス `this[0x16]` を
  増減し、`switch(this[0x16])` で分岐する。
  - `case 1..3`: `func_0x005d6390(this[0x14|0x13|0x12], 2|1|0)`（クラス属性の説明更新）。
  - `case 4`: `this[0x10]+0x1c`（クラス説明文字列、null 時 `&UNK_00a2f7ec`）を
    `func_0x005dcf20(uRam00b38658, text)` で設定。
  - `case 5`: `this+0x15 = 1` を立て、`func_0x00402e30` でクラス名文字列を整形し、
    `func_0x00579c10(&uStack_14, &UNK_005974e0, 1, ...)` で**クラス作成の確認
    メッセージ**を出す（`this[0xd]` の有無で既定名 `uRam00b38648` /
    `uRam00b38650` を選択）。
  → chargen のクラス選択と「クラス作成」確定処理。

### 29.6 メニュー ID 定数（本章で確定したもの）

| ID | メニュー |
|---|---|
| 0x3ec | HUDMainMenu の取得対象（§29.2） |
| 0x3f0 / 0x3f1 | DialogMenu（0x3f1 は表示中判定、§29.3） |
| 0x404 / 0x40b / 0x40d / 0x419 | ダイアログ・コンソール系（§29.3 のスキップ条件） |
| 0x41b | ClassMenu（§29.5） |
| 0xfdd | DialogMenu が開く対象メニュー（§29.3） |
| 0xfde | テキストボックス要素 ID（§29.3） |

### 29.7 Android 移植向けメモ

- HUDMainMenu は「**要素 ID → `func_0x0058ceb0(id, value)`**」の一方向設定で
  描画される。Android 側は同じ ID 表（`0xfa1`/`0xfa7`/`0xfab`/`0xfae`/`0xfb0`/
  `0xfb3`/`0xfb4`/`0xfb7`/`0xfb8`/`0xfb9`/`0xfba`）を HUD ウィジェットに
  マッピングすれば、描画ロジックを再現できる。
- DialogMenu / ClassMenu の init/handler は「**ボタン ID → アクション**」の
  スイッチであり、Android 側のボタンコールバックにそのまま対応させられる。
- chargen（RaceSex）は設定値（`func_0x00588bd0`）と項目生成ヘルパ
  （`func_0x005c3110`/`005c3440`）の 2 系統で構成されるため、Android 側も
  「データ表＋リスト生成」に分離すると移植しやすい。

---

# 30. 追加解析依頼（メニュー入力抑制 / 設定値の消費者 / 解像度 / フェード / 未文書化メニュー）

本章は main セッションからの追加解析依頼 5 件への回答である。対象は Steam 版
`Oblivion.exe`（imagebase `0x00400000`、sha256 `a8f313845c...b7dc6`）。各節末に
**Android 移植向け確定値**を置く。確定に至らなかった点は明示する。

## 30.1 依頼1: メニュー表示中のワールド入力（特にカメラ回転）の抑制

### 30.1.1 結論（要約）

オリジナルは「メニューが開いているか」を返す**単一の共通クエリ関数を持たない**。
抑制は次の 6 経路の**合成**で成立している。

1. グローバル フラグ `0x00b3a6d4`（メニュー表示中 = 1）
2. 入力動作モード配列 `0x00b12dc8`（有効 byte）/ `0x00b12dd0`（配列 base）/ `0x00b12dd4`（値）
3. 最前面メニューの入力消費フィールド（`[+0x24]`、値 `1`/`8` でブロック）
4. `LoadingMenu`（ID `0x3ef`）表示中の早期リターン
5. 毎フレームのワールド/カメラ更新 `FUN_0057f170` の `dt == 0` スキップ
6. 物理更新 `FUN_00679a70` の `0x00b3a6d4 != 0` スキップ

つまりカメラ回転が止まるのは「`dt == 0` でワールド/カメラ更新ごとスキップされ、
かつ物理更新もスキップされ、さらにモード配列でポーリング済み入力が握り潰される」
ためである。**移植側で `ACTION_MOVE` がカメラへ到達するのは、この合成のどれか
（特に dt ゲート）を実装していないため**と考えられる。

### 30.1.2 メインループ `FUN_00579cf0`（毎フレーム、219 insns）

```
[0x00b131fc] = 0xff
FUN_00572ec0(2, 1)                     ; 入力動作モードのセット/更新
FUN_00582160 x4                        ; MenuManager 取得
FUN_00588bd0(0xfae) の戻り値 == [0x00a379b4] (=2.0f)
    ? FUN_005bc8b0  : FUN_005bcc00     ; user0 == 2.0 で分岐（30.4.3）
メッセージポンプ / FUN_004046a0 / FUN_00583e60 / FUN_005821f0 / FUN_00583f40
if ( FUN_0040fda0() == false )         ; ポーズ判定（0x00b33434 終了コード 0x103）
    FUN_0057f170(0, 1, 0)              ; ワールド/カメラ更新（30.1.4）
```
→ **`FUN_0040fda0()` が真（ポーズ中）の間はワールド/カメラ更新自体が呼ばれない。**

### 30.1.3 入力動作モード別ゲート `FUN_00572ec0(mode, flag)`

- モード配列 base = `0x00b12dd0`、有効 byte = `0x00b12dc8`、値(float) = `0x00b12dd4`
- ストライド **24 バイト**、レコード内: `+0x0c` = duration、`+0x10` = handler、`+0x14` = progress
- `mode` 引数（ここでは `2`）で「どの入力系を有効にするか」を切り替える。
- **`[0x00b131fc] = 0xff`** は入力側の「リセット/全無効マーカー」で、フレーム先頭で
  立ててから `FUN_00572ec0` で必要な系だけを再有効化する。→ 前フレームの入力が
  フレームを跨いで持ち越されない（ポーリング結果の単一フレーム寿命）。

### 30.1.4 ワールド/カメラ更新 `FUN_0057f170(a, b, c)`

- **`dt == 0` ならワールド更新ブロック全体をスキップ**。
- `dt != 0` のときのみ `FUN_0070c0b0`（ワールド物理/シーン）→ `FUN_0070e0a0`（カメラ）
  を呼ぶ。
→ **`dt`（経過時間）が 0 に固定される（時刻停止 = ポーズ相当）とカメラは回らない。**
`dt` の正本は §28 で確定した時刻構造体（`0x00b33e90` = 再入深度ロック、周期計算は
QPC 差 / `0x00a2fc70`(=1000.0)）。

### 30.1.5 物理更新 `FUN_00679a70`

```
CMP byte [0x00b3a6d4], 0
JNZ RET                 ; メニュー表示中は丸ごとスキップ
```
→ **`0x00b3a6d4` は「メニュー表示中」フラグの正本**（物理系の抑制に使用）。

### 30.1.6 入力 update consumer `FUN_00440af0`

- `arg2 != 0` のとき、`LoadingMenu(0x3ef)` が非 0 なら**即リターン**。
- ポーズ中はサウンド側の処理をスキップ。
- **DirectInput の取得入口は `FUN_00404150`**（§29 で特定）。

### 30.1.7 最前面メニューの入力ブロック

最前面実メニュー取得 `FUN_005898f0()` が返すオブジェクトの **`[+0x24]`** が
入力消費フィールド。値 `1` または `8` のとき、そのメニューが入力を吸い上げる
（背面のワールドへフォールスルーさせない）。

### 30.1.8 メニュー API / 正本（確定）

| 名称 | アドレス / シグネチャ | 役割 |
|---|---|---|
| アクティブメニュー取得 | `FUN_00589b70(id)` | ID 指定で表示中メニューを取得 |
| 最前面メニュー取得 | `FUN_005898f0()` | 最前面の実メニュー |
| MenuManager 取得/生成 | `FUN_00582160(0, 1)` | `0x134` バイト、`0x00b3a6e0` に格納。`[+0x1c] != 0` で有効 |
| アクティブメニュー配列 | `0x00b13974`（先頭）/ `0x00b13978`（件数）/ `0x00b1397a`（上限） | **「開いているメニューの有無」の正本** |
| メニュー表示中フラグ | `0x00b3a6d4` | 物理・その他抑制のゲート |
| フェードリスト管理 | MenuManager `[+0x130]` | §30.4 |
| アプリインスタンス | `0x00b3a6b0` | `[+0x24]`=オーディオ、`[+0x28]`=入力、`[+0x2c]`=DirectInput、`[+0x1c]`=ポーズ |

### 30.1.9 ポーズ中 / 探索中メニューの扱いの差

- **ポーズ系（PauseMenu `0x3f5`）**: `FUN_0040fda0()` が真になり、`FUN_0057f170` 自体が
  呼ばれない → ワールド/カメラ/物理が完全停止。ゲーム時刻も停止する。
- **非ポーズ系（Options 等、`explorefade 0.25`）**: ポーズ判定は偽のままなので
  `FUN_0057f170` は呼ばれるが、`dt` と物理スキップ（`0x00b3a6d4`）および
  モード配列／`[+0x24]` 入力ブロックで入力を握り潰す。**カメラ回転は
  `[+0x24]` 入力ブロック＋モード配列側で止める**（dt は進み続ける）。

### Android 移植向け確定値（依頼1）

- 「メニューが開いているか」共通クエリは、オリジナル相当では
  **`0x00b13978`（アクティブメニュー件数） > 0** または **`0x00b3a6d4 != 0`**。
  移植側は `bool any_menu_open()` を 1 つ用意し、件数 >0 で真を返す実装が等価。
- 入力経路の移植は次の 3 段を**すべて**実装する:
  1. メニューが 1 つでも開いていれば **物理/AI 更新をスキップ**（`FUN_00679a70` 相当）。
  2. 最前面メニューが入力を消費する（`[+0x24]` 相当）→ `ACTION_MOVE` を
     カメラ handler に**渡さない**。
  3. ポーズ系メニューのみ **dt = 0 にしてワールド/カメラ更新ごと止める**
     （`FUN_0057f170` の `dt == 0` 早期スキップ相当）。
- `FUN_00679a70` のゲートは `0x00b3a6d4` 1 バイトなので、移植側は
  「メニュー表示中フラグ」1 個＋「最前面メニューの入力消費フラグ」で足りる。

## 30.2 依頼2: オプション設定値の「消費者」

### 30.2.1 audio: 実音量の算出式（確定）

実音量適用関数 **`FUN_006aa1a0`（215 バイト / 68 insns）**。引数は
`[ESP+4]` = float 音量、`[ESP+8]` = byte フラグ（非 0 で保存）。逆アセンブルで
確定した手順:

1. `FLDZ` / `FLD [ESP+4]` / `FCOM` による**下限クランプ**: `< 0` なら `0.0f` に置換。
2. `FLD1` / `FCOM` による**上限クランプ**: `> 1.0f` なら `1.0f` に置換。
3. `[ESP+8] != 0` なら `FST [ECX+0x2f8]` と `FST [ECX+0x2f0]` へ**保存**
   （`ECX` = オーディオマネージャ実体。voice 系統の保存先）。
4. `[0x00b3c0ec] != 0` なら値を `[0x00b16188]` で**上書き**（強制音量）。
5. `FMUL [ECX + 0xb8]` … **マスター音量（master）を乗算**。
6. `FMUL ST0` … **二乗（平方カーブ）**。
7. `TEST [ECX+0xdc], 1`（= dB 出力モード）で分岐:
   - **bit0 == 0（線形モード）**: そのまま `RET`（線形振幅を返す）。
   - **bit0 != 0（dB モード）**:
     - 結果 `< [0x00a34ba0] (= 0.01f)` → 無音定数 `0xffffd8f0`（= **-10000**）を
       `[ECX+0x74]` の vtable `[+0x1c]` へ渡す（無音）。
     - それ以外 → `CALL 0x00986cd0`（= **log10**）→ `FMUL double [0x00a77098]`
       (= **2000.0**) → `CALL 0x009828c0`（float → int）→ vtable `[+0x1c]` へ渡す。

→ **線形モード: 実音量 = clamp(slider, 0, 1)² × masterVolume。**
→ **dB モード: 実音量 = (int)(log10(clamp(slider, 0, 1)² × master) × 2000.0)、
`0.01` 未満は `-10000`（無音）。**
閾値は `0.005` ではなく **`0.01`**（`[0x00a34ba0]` の実値を PE 直読みで確認）。
**dB 係数は 1 dB = 2000 単位**（log10 ベース、1/100 dB 精度）。既定の DirectSound
経路では `[ECX+0xdc]` の bit0 が 1 なので **dB モードが常用**。

音量適用の中心は **`FUN_006ad030`（1081 insns）** で、`FUN_006aa1a0` を **6 回**
呼ぶが、6 箇所すべてが
`FLD [ESI+0x2f0]; PUSH 0; PUSH ECX; MOV ECX,ESI; FSTP [ESP]; CALL 0x006aa1a0`
＝ **`FUN_006aa1a0([ESI+0x2f0], 0)`** と同一コードである。すなわち
**保存済み voice 音量 `[+0x2f0]` を下位ストリームへ再適用しているだけ**で、
6 系統の個別音量を適用しているのではない（旧記述を本節で訂正）。アクセサ 14 関数は
すべてオーディオマネージャ正本 `[0x00b3c214]` へフォワードし、下位
`FUN_006ab500`〜`FUN_006acbf0` を呼ぶ。

### 30.2.2 audio: チャンネルグループ対応（確定）

INI 記述子テーブル **`0x00b1617c`**（8 バイト/エントリ、`+4` = `0x00b16180`）。
Audio セクションのキー 13 個とその既定値:

| # | キー | 既定値 |
|---|---|---|
| 0 | `bSoundEnabled:Audio` | 1（真） |
| 1 | `bMusicEnabled:Audio` | 1（真） |
| 2 | `fMainMenuMusicVolume:Audio` | 1.0 |
| 3 | `fDefaultMasterVolume:Audio` | 0.8 |
| 4 | `fDefaultFootVolume:Audio` | 0.3 |
| 5 | `fDefaultMusicVolume:Audio` | 0.8 |
| 6 | `fDefaultEffectsVolume:Audio` | 0.8 |
| 7 | `fDefaultVoiceVolume:Audio` | 0.0 |
| 8 | `fUnderwaterFrequencyDelta:Audio` | （整数） |
| 9 | `bUseSoundDebugInfo:Audio` | （真偽） |
| 10 | `fDialogAttenuationMin:Audio` | 7.75 |
| 11 | `fDialogAttenuationMax:Audio` | 35.0 |
| 12 | `fDSoundRolloffFactor:Audio` | 4.0 |
| 13 | `fDBVoiceAttenuationIn2D:Audio` | （float） |

→ **チャンネルグループは Master / Music / Effects / Voice / Footstep（Foot）の 5 系統**
（`fDefaultMasterVolume` / `fDefaultMusicVolume` / `fDefaultEffectsVolume` /
`fDefaultVoiceVolume` / `fDefaultFootVolume`）。audio_menu.xml のスライダーは
この 5 系統の**現在値**を、INI の `fDefault*` は**初期値**を保持する。
**スライダー widget ↔ 音量フィールドの対応は三者一致で確定**（AudioMenu ctor
`FUN_00595380` / 音量適用 `FUN_00595a20` / XML 行順のすべてが同一の対応を示す）。
詳細表は **§30.7.1** を参照。
`FUN_006ad030` の `FUN_006aa1a0` 6 回呼び出しは「5 系統＋1」ではなく、
**保存済み voice 音量の再適用 ×6** である（§30.2.1 末尾）。系統順序の推定は不要。

### 30.2.3 gameplay: 難易度とトグル（確定）

- 難易度スライダー: `fDifficultyMinValue:GamePlay` = **0.0f**、
  `fDifficultyMaxValue` = **100.0f**、既定 = **50.0f**（`FUN_005a3540` で初期化、
  呼出元 `0x005bd8be`）。
- トグル（`FUN_005a3540` が読む 6 個、値は bool）:

| キー | 効果 |
|---|---|
| `aDialogueSubtitles:GamePlay` | 会話字幕 |
| `bGeneralSubtitles:GamePlay` | 一般字幕 |
| `bCrossHair:GamePlay` | 照準カーソル表示 |
| `bSaveOnRest:GamePlay` | 休息時オートセーブ |
| `bSaveOnWait:GamePlay` | 待機時オートセーブ |
| `bSaveOnTravel:GamePlay` | 移動時オートセーブ |

難易度 0..100 はそのまま**ダメージ係数**（`0`=易、`100`=難）として戦闘計算に渡る。
`FUN_005a3540` が唯一の読取点であり、値を変更すると次回の同関数実行で反映される。

### 30.2.4 gameplay: 設定 UI → 実挙動の消費者（確定）

`FUN_005a3540`（難易度初期化）と 6 トグルの読取関数が**消費者**である。
UI 側（`gameplay_menu.xml`）のスライダー/トグルは INI または設定オブジェクトに
書き込み、上記関数群が読む。移植側 `Settings` は次の 3 点を実装すれば挙動が変わる:

1. 難易度 `0..100` → 戦闘ダメージ係数へ反映（`0.0`/`50.0`/`100.0` が min/既定/max）。
2. 6 トグルをそれぞれ「字幕表示」「照準表示」「休息/待機/移動時オートセーブ」の
   実行分岐に接続する。
3. audio の 5 スライダー → `実音量 = clamp(v,0,1)² × master`。dB 出力時は
   `(int)(log10(実音量) × 2000.0)`、`0.01` 未満は無音（`-10000`）。

### Android 移植向け確定値（依頼2）

- `v01 = clamp(v, 0, 1)`、`amp = v01^2 * master`（平方カーブ、master 乗算）。
- 線形出力は `amp` をそのまま使用。dB 出力は
  `db100 = (int)(log10(amp) * 2000.0)`、`amp < 0.01` は無音（`-10000`）。
  **1 dB = 2000 単位**として実装すると EXE と一致する（閾値は `0.005` ではなく
  `0.01`）。
- チャンネルは master / music / effects / voice / footstep の 5 系統
  （INI 既定 0.8 / 0.8 / 0.8 / 0.0 / 0.3）。スライダー対応は **§30.7.1** の表のとおり。
- master スライダーは `0..100` の int 表示で、内部値は `int(volume * 100.0)`。
- 難易度は `0.0..100.0`（既定 50.0）の float。6 トグルは §30.2.3 の表のとおり。
- 旧 TODO `audio-voice-footstep-setters` / `gameplay-settings-consumers` は
  上記で解消可能。

## 30.3 依頼3: video_display の解像度リスト生成 — 前提の訂正

### 30.3.1 重要な訂正

**`fResolution`（`0x00b45fe4`）は画面解像度ではない。** テクスチャ解像度比である。

`FUN_007e0ed0`（557 バイト、テクスチャ設定オブジェクト初期化）:

```
[ESI] = 0xa91b74                       ; vtable
[0x00b45fe0] = ESI                     ; 設定オブジェクトのグローバル正本
[0x00b45fc4] = [0x00a31e2c]            ; float 設定
[0x00b45fc0] = [0x00a430cc]
[0x00b45fd8] = [0x00a3d65c]
[0x00b45fd4] = 1.0f
if ([0x00b45fd0] != 0) {               ; 品質フラグ
    [0x00b45fc8] = 0x100   ; 256
    [0x00b45fcc] = 0x8     ; mip 8
} else {
    [0x00b45fc8] = 0x80    ; 128
    [0x00b45fcc] = 0x7     ; mip 7
}
[0x00b45fd1] = 1
fResolution = 1.0f / [0x00b45fc8]      ; = 1/256 または 1/128
[0x00b45fe4] = [0x00b45fe8] = [0x00b45fec] = [0x00b45ff0] = その値
```

`FUN_00499ef0`（255 バイト）は同じ計算を再実行する再初期化関数
（`[0x00b07058]` のトグルに応じて 128/256 を選び、`FUN_007e0cb0` と
`FUN_007e1710` でテクスチャを再生成）。呼出元は `FUN_007e1430@007e1430` の 1 件のみ。

**したがって**:
- `0x00b45fc8` = テクスチャ解像度（128 or 256）
- `0x00b45fcc` = mip 数（7 or 8）
- `0x00b45fd0` = 品質/設定トグル
- `0x00b45fe0` = テクスチャ設定オブジェクトのグローバル正本
- `0x00b45fe4`（fResolution） = **1.0 / テクスチャ解像度**（0.00390625 or 0.0078125）

`FUN_007dfa30`（134 insns）は INI 記述子登録関数であり、グループ 1 =
`"Time"` / `"fPassNum"` / `"fResolution"`、グループ 2 = `"texRatio0"` / `"texRatio1"`。
**`fResolution` はテクスチャ系キーであり、画面解像度とは無関係。**

### 30.3.2 解像度リストの生成元

- **`EnumDisplaySettings` / `EnumDisplayDevices` 等のインポートは存在しない**（212
  インポート中に不在）。→ 解像度列挙は **DirectX/D3D レンダラ内部**で行われる。
- `"%d x %d"`(`0xa6cf2c`)、`"%d: %s,%dx%d,%dkb"`(`0xa2f5e0`)、
  `sCantChangeResolution`(`0xa60613`)、`close-current-game`(`0xa6062c`) は
  **.text からの参照が 0 件**（VA・VA+IB・push 即値のいずれでも不検出）。
  → 解像度テキストは**レンダラ側の別文字列**（D3D が返すモード文字列）または
  動的整形で生成される。`exit-restart`(`0xa600c8`) のみ `0x9f1fb1` に参照あり。
- `bIgnoreResolutionCheck:Display`(`0xa3d524`) への参照 4 件
  （`0x47dee9` / `0x89e32a` / `0x89e49b` / `0x89e55b`）は**すべて RTTI/vftable
  記述子**（`MOV dword ptr [ESI], 0xa3d524` 等）であり、実 INI ブールの消費者では
  ない。→ **実消費者はレジストリ/動的文字列経由の可能性が高く、未確定。**

### 30.3.3 VideoRes / user3 / user4

- `VideoRes@VideoMenu` の RTTI は確認済み（§24.7 / §26.9 の記述と整合）。
- `user4`（解像度テキスト）と `user3`（フットノート表示可否）は、§19c の
  逆アセンブル `0x005dc260-0x005dc2fc` が **`0xfae` / `0xfaf` / `0xfb1` の
  メニュー user フィールド setter** であることから、**実行時にレンダラが返した
  モード文字列を setter 経由で流し込む**方式と確定。静的定数テーブルではない。

### Android 移植向け確定値（依頼3）

- `fResolution` は**画面解像度ではない**（テクスチャ解像度比 1/128 or 1/256）。
  移植側でこのキーを画面解像度に使ってはならない。
- 解像度リストは **Android の `Display.getSupportedModes()`** 相当で列挙し、
  `"<w> x <h>"` 形式の文字列を生成して VideoRes の `user4` に設定する
  （フットノート可否は `user3`）。
- `bIgnoreResolutionCheck` の実消費者は未確定（レジストリ/動的文字列候補）。
  移植側では解像度チェックを**無効化しておく**のが安全。
- 旧 TODO §24.11 の「解像度テキスト生成関数」は、**レンダラ内部 + setter 経由**
  であるため EXE 単体では静的特定できない（DirectX レイヤが生成）。

## 30.4 依頼4: メニュー開閉時のポーズ / フェード遷移

### 30.4.1 フェード登録 / 進行（確定）

- 登録: **`FUN_00584300(fade_id, duration, ...)`**（MenuManager `[+0x130]` の
  フェードリストへ追加）
- 進行: **`FUN_00583c30()`**（毎フレーム）
- フェードノードは **20 バイト**:
  - `+0x00` = `fade_id`
  - `+0x04` = `current`
  - `+0x08` = `duration`
- 進行で `current += dt`（`dt` = `[0x00b33e9c]`）。`current >= 1.0` でノードを除去
  （= フェード完了）。
- `explorefade`（既定 `0.25`）と `menufade`（既定 `0.25`）は **duration 引数**であり、
  フェード係数は `current / duration` の線形補間で求める。**係数算出は
  `FUN_00583c30` 内の `current += dt` と比較のみ**（別関数ではない）。

### 30.4.2 ゲーム時刻停止（ポーズ）

- ポーズ判定は **`FUN_0040fda0`**（レンダースレッドハンドル `0x00b33434`、
  終了コード `0x103` = ポーズ）。
- `FUN_00579cf0` は `FUN_0040fda0() == false` のときだけ `FUN_0057f170`（ワールド/
  カメラ更新、`dt` 依存）を呼ぶ。→ **ポーズ中は dt が実質 0 扱いになり時刻が止まる。**
- 探索中メニュー（Options 等）はポーズ判定が偽のため時刻は進む（§30.1.9）。

### 30.4.3 OptionsMenu.user0 と ESC / 戻るキー制御

メインループ `FUN_00579cf0` の分岐:

```
if ( FUN_00588bd0(0xfae) == 2.0f )     ; 0x00a379b4 = 2.0f
    FUN_005bc8b0
else
    FUN_005bcc00
```

- `0xfae` = メニュー user フィールド **user0**（`FUN_00588bd0` は当該メニューの
  trait リストから値を返す）。
- `0x00a379b4` の実体 = **`2.0f`**（PE 直読みで確認済み）。
- **訂正**: `FUN_005bc8b0` と `FUN_005bcc00` は ESC / 戻るキーのハンドラでは
  **なく**、**MessageMenu の表示 2 経路**である。
  - `FUN_005bc8b0`（390 行分のデコンパイル精読済） = MessageMenu を**新規作成**
    して前面化。
  - `FUN_005bcc00`（90 行分、精読済） = 既存 MessageMenu インスタンスの
    **前面化ラッパー**（作成しない）。
  - 分岐条件 `user0 == 2.0f` は「メッセージを新規作成するか、既存を前面化するか」
    の切替。旧 §22 の「ESC ハンドラ」という解釈は誤り（本節で訂正）。
- ESC / 戻る制御は汎用 Return（id `1`）と `OptionsMenu.user0` で行われる。
  汎用 Return（id `1`）は Options へ退出、BACK はページ 1 へ戻る
  （main 側検証済み・一致確認）。

### Android 移植向け確定値（依頼4）

- フェードは「`fade_id` + 現在値 + 継続時間」の 20 バイトノード 1 個で表現。
  `current += dt`、`current >= 1.0` で完了・除去。`explorefade 0.25` /
  `menufade 0.25` は継続時間（秒）。
- ポーズは「レンダースレッドが 0x103 を返す」＝ ワールド/カメラ更新の停止。
  移植側は「ポーズ中はワールド更新を呼ばない」で等価。
- メニューの `user0 == 2.0f` を「背面に PauseMenu あり」フラグとして使い、
  ESC / 戻るの遷移先を分岐させる（`2.0f` が PauseMenu 側）。

## 30.5 依頼5: 未文書化メニューの XML レイアウト素材（低優先・途中）

### 30.5.1 素材の実在パス（確定）

依頼文の `tmp\extracted_menus_full\menus\` は**PNG テクスチャのみ**を格納しており、
**XML は存在しない**。メニュー XML の実体は **`tmp\bsa_misc\menus\`** 配下:

| ファミリー | XML パス（`tmp\bsa_misc\menus\` 相対） |
|---|---|
| Container | `container_menu.xml` |
| LevelUp | `levelup_menu.xml` |
| QuickKeys | `main\quickkeys_menu.xml` |
| Recharge | `recharge_menu.xml` |
| Repair | `armorrepair` 系は `repair_menu.xml` |
| LockPick | `lockpick_menu.xml` |
| Message | `message_menu.xml` |
| Quantity | `quantity_menu.xml` |
| Negotiate / Persuasion | `negotiate_menu.xml` / `persuasion_menu.xml` |
| Training | `training_menu.xml` |
| Sleep/Wait | `sleep_wait_menu.xml` |
| Breath | `breath_meter_menu.xml` |
| Generic | `generic\test_menu.xml` |
| Dialog | `dialog\dialog_menu.xml` |
| chargen 系 | `chargen\attributes_menu.xml` / `birthsign_menu.xml` / `class_menu.xml` / `race_sex_menu.xml` / `skills_menu.xml` / `specilization_menu.xml` |
| HUD 系 | `main\hud_info_menu.xml` / `hud_main_menu.xml` / `hud_subtitle_menu.xml` |
| Inventory / Magic / Map / MagicPopup | `main\inventory_menu.xml` / `magic_menu.xml` / `map_menu.xml` / `magic_popup_menu.xml` |
| Loading 系 | `loading_menu.xml` / `loading_ingame_menu.xml` / `loading_bar_ingame_menu.xml` |
| Book / Scroll | `book_menu.xml` / `scroll_menu.xml` |

全メニュー ID↔名前↔型マッピングは §30.5.2 に確定済み（§29 の続き）。

### 30.5.2 全メニュー ID マッピング（確定・再掲）

trait: `image=0x386`, `rect=0x385`, `text=0x387`, `3d/nif=0x388`, `menu=0x389`,
`window=0x38b`, `template=0x3e7`。実メニュー:

`MessageMenu=0x3e9`, `InventoryMenu=0x3ea`, `StatsMenu=0x3eb`, `HUDMainMenu=0x3ec`,
`HUDInfoMenu=0x3ed`, `HUDReticle=0x3ee`, `LoadingMenu=0x3ef`, `ContainerMenu=0x3f0`,
`DialogMenu=0x3f1`, `HUDSubtitleMenu=0x3f2`, `GenericMenu=0x3f3`, `SleepWaitMenu=0x3f4`,
`PauseMenu=0x3f5`, `LockPickMenu=0x3f6`, `OptionsMenu=0x3f7`, `QuantityMenu=0x3f8`,
`AudioMenu=0x3f9`, `VideoMenu=0x3fa`, `VideoDisplayMenu=0x3fb`, `GameplayMenu=0x3fc`,
`ControlsMenu=0x3fd`, `MagicMenu=0x3fe`, `MapMenu=0x3ff`, `MagicPopupMenu=0x400`,
`NegotiateMenu=0x401`, `BookMenu=0x402`, `LevelUpMenu=0x403`, `TrainingMenu=0x404`,
`BirthSignMenu=0x405`, `ClassMenu=0x406`, `SkillsMenu=0x408`, `RepairMenu=0x40b`,
`RaceSexMenu=0x40c`, `SpellPurchaseMenu=0x40d`, `LoadMenu=0x40e`, `SaveMenu=0x40f`,
`AlchemyMenu=0x410`, `SpellmakingMenu=0x411`, `EnchantmentMenu=0x412`,
`EffectSettingMenu=0x413`, `MainMenu=0x414`, `BreathMenu=0x415`, `QuickKeysMenu=0x416`,
`CreditsMenu=0x417`, `SigilStoneMenu=0x418`, `RechargeMenu=0x419`, `TextEditMenu=0x41b`。

### Android 移植向け確定値（依頼5）

- 未文書化ファミリーの XML レイアウトは **`tmp\bsa_misc\menus\`** のファイルが
  素材（`tmp\extracted_menus_full\menus\` はテクスチャのみ）。
- §24/§25/§26 と同じ粒度の widget 表は **§31 で追記済み**（Container / QuickKeys /
  LevelUp / Recharge / Repair の 5 メニュー、31.1〜31.7）。本章では素材パスと ID を
  確定し、widget 単位の詳細は §31 を正典とする。

## 30.6 未確定事項（main へ申し送り）

1. ~~`FUN_006ad030` の 6 回 `FUN_006aa1a0` 呼び出しのチャンネル系統順序~~
   **解消済み**: 6 回の呼び出しはすべて `FUN_006aa1a0([ESI+0x2f0], 0)` で、
   保存済み voice 音量の再適用 ×6。5 系統対応は §30.2.2 / §30.7 で確定。
2. `bIgnoreResolutionCheck` の実 INI 消費者の特定（レジストリ/動的文字列候補）。
3. 解像度テキスト生成は DirectX レイヤ内部のため EXE 単体では静的特定不可。
4. 未文書化ファミリーの widget 単位レイアウト表: Container / QuickKeys / LevelUp /
   Recharge / Repair の 5 メニューは **§31 で解消済み**。残り（LockPick / Message /
   Quantity / Negotiate / Persuasion / Training / SleepWait / Book / Scroll /
   chargen 系 / HUD 系 等）は **§32 で追記**。
5. ~~`FUN_005bc8b0` 後半と `FUN_005bcc00` の分岐詳細~~ **解消済み**:
   `FUN_005bc8b0` = MessageMenu 作成、`FUN_005bcc00` = 前面化ラッパー
   （§30.4.3 訂正参照）。ESC 制御ではない。

### 30.7 追加確定事項（audio 音量 consumer 経路・完全確定）

#### 30.7.1 audio_menu.xml スライダー ↔ 音量フィールド（確定・三者一致）

`ctor` = `FUN_00595380`（AudioMenu コンストラクタ・951 バイト）、
`apply` = `FUN_00595a20`（音量適用・434 バイト / 142 insns）、
`obj` = オーディオマネージャ実体（`[0x00b33398] → [+0x24]`）。

| # | XML 行（ラベル） | slider id | marker id | ctor widget 取得 (`menu+`) | apply が読む widget | obj 側フィールド |
|---|---|---|---|---|---|---|
| 1 | master | 1 | 2 | `+0x28` | `MENU[+0x28]` | `[obj+0xb8]`（`×100.0` で int 化） |
| 2 | voice | 3 | 4 | `+0x48` | `MENU[+0x48]` | `[obj+0x2f0]` / `[obj+0x2f8]`（`FUN_006aa1a0(v,1)`） |
| 3 | effect | 5 | 6 | `+0x38` | `MENU[+0x38]` | `[obj+0xc4]` |
| 4 | foot | 7 | 8 | `+0x30` | `MENU[+0x30]` | `[obj+0xc0]` |
| 5 | music | 9 | 10 | `+0x40` | `MENU[+0x40]` | `[obj+0xbc]` |

- ctor は各スライダー widget に対し `FUN_0058ceb0(this=menu, id, value)` を同一
  パターンで設定（`r34_dc.txt` listing より確定）:
  - `0xfaf`（user1, min）= `0.0f`
  - `0xfb0`（user2, max）= `100.0f`
  - `0xfb2`（user4, jump）= `25.0f`
  - `0xfb3`（user5, 現在値）= `int(初期音量 × 100.0)` 設定 → 直後に `0.0f` でクリア
  - `0xfab`（depth）= `FUN_00588890()`（フェード値）
  - `0xfa5`（stackingtype）= 各 widget 生成時の共通設定
  - 未設定の `0xfb1`（user3, step）はプリハブ既定値を使用。
- ctor が読む初期値は obj 側フィールドから取得し **`× 100.0` して int 化**する
  （例: master は `FLD [obj+0xb8]; FMUL 100.0; CALL 0x009828c0`）。音声値は 0..1 の
  float で保持し、スライダーは 0..100 の int で表示する。
- apply は各スライダーの現在値を `FUN_00588bd0(0xfb5)`（user7 = 現在値）で取得し、
  `FUN_009828c0` で int 化 → `FILD` で float 化して上表のフィールドへ書き戻す。
  差分が無ければ early return、あれば末尾で `FUN_006aa280()` を呼ぶ（再適用トリガ）。
- **ctor での widget ↔ obj の初期値対応（listing 確定）**:
  `[ESI+0x28]←[obj+0xb8]`（master）、`[ESI+0x48]←FUN_006a8e00()`（voice）、
  `[ESI+0x40]←[obj+0xbc]`、`[ESI+0x30]←[obj+0xc0]`、`[ESI+0x38]←[obj+0xc4]`。
  apply 側の読取 widget（`+0x28 / +0x40 / +0x30 / +0x38 / +0x48`）と書き込み先が
  完全に一致することを確認済み。

#### 30.7.2 apply（`FUN_00595a20`）の書き込み内容

1. `[obj+0xb8]`（master）: `v != int(obj+0xb8 × 100.0)` のときのみ `v / 100.0` を書く。
2. voice: `v != int(FUN_006a8e00() × 100.0)` のとき `FUN_006aa1a0(v / 100.0, 1)`。
3. `[obj+0xc4]`（effect）= `v / 100.0`。
4. `[obj+0xbc]`（music）= `v / 100.0`。
5. `[obj+0xc0]`（foot）= `v / 100.0`。

呼出元: `FUN_00595380`（ctor 内の保険呼び出し）と vtable スロット `[7]`
（AudioMenu vtable `0x00a6b2c8`）。→ **スライダー操作 → apply → obj フィールド +
`FUN_006aa1a0`（実音量式）という一本の経路で確定。**

#### 30.7.3 MessageMenu の 2 経路（§30.4.3 訂正の詳細）

- `FUN_005bc8b0` = MessageMenu を生成して表示（作成経路）。
- `FUN_005bcc00` = 既存 MessageMenu を最前面へ（前面化経路）。
- 呼び分け条件は `FUN_00579cf0` 内の `FUN_00588bd0(0xfae) == 2.0f`（user0 == 2.0）。
- **ESC / 戻るキー制御とは無関係**。移植側は「メッセージキューが空なら作成、
  非空なら前面化」の 2 経路として実装すれば等価。

---

## 31. 未文書化メニュー ウィジェット単位レイアウト（依頼5 対応）

### 31.1 共通事項と読み方

依頼5 の対象 5 メニュー（Container / QuickKeys / LevelUp / Recharge / Repair）を、
§24（options）/ §25（save_load）/ §26（video_display）と同粒度の widget 単位表で
確定した。素材は `tmp\bsa_misc\menus\` の XML（`tmp\extracted_menus_full\menus\` は
テクスチャのみ）。抽出は自作パーサ `tmp\r30_menuparse.py --md`。

**メニュー ID（再掲）**

| メニュー | ID | ルートサイズ | stackingtype |
|---|---|---|---|
| ContainerMenu | 0x3f0 | 840×854 背景基準（screen 中央） | no_click_past |
| QuickKeysMenu | 0x416 | selector 800,275 + screen サイズ | does_not_stack |
| LevelUpMenu | 0x403 | screen 中央 + pane 540×536 | no_click_past |
| RechargeMenu | 0x419 | 956×837 背景基準 | no_click_past |
| RepairMenu | 0x40b | 1000×750 / 746×799 切替 | no_click_past |

**5 メニュー共通の外枠**

- ルート `alpha=0`、`locus=true`、`x=0`、`y=0`、`menufade=0.25`。
- 先頭に不可視の `@<name>_FocusBox`（`type=rect`, `visible=false`）を必ず持つ。
  ContainerMenu=`cont_FocusBox`(id14), RechargeMenu=`recharge_FocusBox`(id1),
  RepairMenu=`rep_FocusBox`(id7)。QuickKeys/LevelUp は FocusBox を持たない。
- Container / LevelUp / Recharge / Repair は `stackingtype=no_click_past`
  （背面メニューへのクリック透過を遮断）、QuickKeys のみ `does_not_stack`。

**表の列**

`Widget (path)` は `\` 区切りの親→子パス。`nest` は `<copy src="me()">` 系の
入れ子参照方向、`renderDepth` は同階層の描画順。`x`/`y`/`w`/`h` は値または
trait 式（`sub()`=自身の同 trait を引く、`add(N)`=N を加算、`div(N)`=N で除算、
`mul(N)`=N を乗算、`max()/min()`=兄弟を含む最大/最小）。`visible`/`content` の
`Menu.userN` は EXE 側が設定するメニュー固有 user フィールド。

---

### 31.2 ContainerMenu (`container_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| cont_FocusBox | rect | 14 | 0 |  |  |  |  | false | 1 |  |
| cont_background | image |  | 0 | add() max() sub(65) max() max(40) | screen().height div(2) sub(2) | 840 | 854 |  | 0 | Menus\Container\cont_box_background_1.dds |
| cont_background\cont_background_2 | image |  | 1 | 720 | 0 | 128 | 854 |  | 0 | Menus\Container\cont_box_background_2.dds |
| cont_background\cont_inv_background | image |  | 1 | 35 | 21 | 745 | 792 | parent().alpha | 1 | Menus\Shared\shared_main_background_1.dds |
| cont_background\cont_inv_background\cont_inv_background_2 | image |  | 2 | 700 | 0 | 54 | 792 |  | -15 | Menus\Shared\shared_main_background_2.dds |
| cont_background\page_layout | rect |  | 1 | 41 | 15 |  |  | true | 10 |  |
| cont_background\page_layout\cont_page_5 | image |  | 2 | 18 | 539 | 791 | 176 | ContainerMenu.user0 | 5 | Menus\Shared\shared_05_tab.dds |
| cont_background\page_layout\cont_page_4 | image |  | 2 | 18 | 539 | 791 | 176 | ContainerMenu.user0 | 5 | Menus\Shared\shared_04_tab.dds |
| cont_background\page_layout\cont_page_3 | image |  | 2 | 18 | 539 | 791 | 176 | ContainerMenu.user0 | 5 | Menus\Shared\shared_03_tab.dds |
| cont_background\page_layout\cont_page_2 | image |  | 2 | 18 | 539 | 791 | 176 | ContainerMenu.user0 | 5 | Menus\Shared\shared_02_tab.dds |
| cont_background\page_layout\cont_page_1 | image |  | 2 | 18 | 539 | 791 | 176 | ContainerMenu.user0 | 5 | Menus\Shared\shared_01_tab.dds |
| cont_background\page_layout\cont_tab_layout | rect |  | 2 | 21 | 20 |  |  |  |  |  |
| cont_background\page_layout\cont_tab_layout\cont_tabs_prev | rect | 7 | 3 | -1 | -1 | 1 | 1 |  |  |  |
| cont_background\page_layout\cont_tab_layout\cont_tabs_next | rect | 8 | 3 | -1 | -1 | 1 | 1 |  |  |  |
| cont_background\page_layout\cont_tab_layout\cont_p5_tab | rect | 5 | 3 | 553 | 610 |  |  |  | 6 | Menus\Inventory\inv_icon_tab_misc.dds |
| cont_background\page_layout\cont_tab_layout\cont_p4_tab | rect | 4 | 3 | 417 | 610 |  |  |  | 6 | Menus\Inventory\inv_icon_tab_alchemy.dds |
| cont_background\page_layout\cont_tab_layout\cont_p3_tab | rect | 3 | 3 | 279 | 610 |  |  |  | 6 | Menus\Inventory\inv_icon_tab_apparel.dds |
| cont_background\page_layout\cont_tab_layout\cont_p2_tab | rect | 2 | 3 | 141 | 610 |  |  |  | 6 | Menus\Inventory\inv_icon_tab_weapons.dds |
| cont_background\page_layout\cont_tab_layout\cont_p1_tab | rect | 1 | 3 | 1 | 610 |  |  |  | 6 | Menus\Inventory\inv_icon_tab_all.dds |
| cont_background\page_layout\cont_contents | rect |  | 2 | 8 | -70 |  |  |  | 7 |  |
| cont_background\page_layout\cont_contents\cont_border_top | image |  | 3 | 91 | 140 | 596 | 160 |  | 1 | Menus\Inventory\inv_border_top.dds |
| cont_background\page_layout\cont_contents\cont_border_middle | image |  | 3 | 91 | 276 | 576 | 249 |  | 1 | Menus\Inventory\inv_border_middle.dds |
| cont_background\page_layout\cont_contents\cont_border_bottom | image |  | 3 | 34 | 521 | 628 | 160 |  | 1 | Menus\Inventory\inv_border_bottom.dds |
| cont_background\page_layout\cont_contents\cont_player_money_icon | image |  | 3 | 50 | 648 | 32 | 32 |  | 1 | Menus\Shared\all_small_icons.dds |
| cont_background\page_layout\cont_contents\cont_player_money_icon\cont_player_money_text | text |  | 4 | 42 | -5 |  |  |  | 1 | ContainerMenu.user6 |
| cont_background\page_layout\cont_contents\cont_npc_money_icon | image |  | 3 | cont_scroll_bar.x sub(20) sub() sub() | 648 | 32 | 32 | ContainerMenu.user9 | 1 | Menus\Shared\all_small_icons.dds |
| cont_background\page_layout\cont_contents\cont_npc_money_icon\cont_npc_name | text |  | 4 | 0 sub() sub(10) | -5 |  |  | ContainerMenu.user9 | 1 | ContainerMenu.user11 |
| cont_background\page_layout\cont_contents\cont_npc_money_icon\cont_npc_money_text | text |  | 4 | 42 | -5 |  |  | ContainerMenu.user9 | 1 | ContainerMenu.user12 |
| cont_background\page_layout\cont_contents\cont_encumberance_icon | image |  | 3 | cont_scroll_bar.x sub(20) sub() sub() | 648 | 32 | 32 | ContainerMenu.user9 |  | Menus\Shared\all_small_icons.dds |
| cont_background\page_layout\cont_contents\cont_encumberance_icon\cont_encumberance_text | text |  | 4 | 40 | -5 |  |  |  |  | ContainerMenu.user13 |
| cont_background\page_layout\cont_contents\cont_encumberance_icon\cont_encumberance_slash | text |  | 4 | cont_encumberance_text.x add() add(1) | -5 |  |  |  |  | / |
| cont_background\page_layout\cont_contents\cont_encumberance_icon\cont_encumberance_max | text |  | 4 | cont_encumberance_slash.x add() add(1) | -5 |  |  |  |  | ContainerMenu.user14 |
| cont_background\page_layout\cont_contents\cont_button_take_all | image | 32 | 3 | 17 add(-24) | 810 |  |  | ContainerMenu.user7 | 1 |  |
| cont_background\page_layout\cont_contents\cont_button_haggle | image | 34 | 3 | 17 add(-16) | cont_button_take_all.y |  |  | ContainerMenu.user9 | 1 |  |
| cont_background\page_layout\cont_contents\cont_button_exit | image | 33 | 3 | 590 add(-35) | cont_button_take_all.y |  |  |  | 1 |  |
| cont_background\page_layout\cont_contents\cont_scroll_bar | image | 11 | 3 | 675 | cont_window.y |  | cont_window.height |  | 150 |  |
| cont_background\page_layout\cont_contents\cont_headers_top | rect |  | 3 | 20 | 22 |  |  |  |  |  |
| cont_background\page_layout\cont_contents\cont_window | rect |  | 3 | 10 | 150 | 645 | 480 |  | 12 |  |
| cont_background\page_layout\cont_contents\cont_window\cont_pane | rect |  | 4 | 6 | cont_scroll_bar.user7 mul(-81) |  |  |  |  |  |
| cont_background\page_layout\cont_contents\cont_window\cont_pane\cont_list_contents | rect | 13 | 5 |  |  |  |  |  |  |  |
| cont_background\page_layout\cont_contents\cont_item_template | template |  | 3 |  |  |  |  |  |  |  |
| cont_background\cont_select_frame | image |  | 1 | 272 | 729 | 287 | 86 |  | 10 | Menus\Container\cont_select_frame.dds |
| cont_background\cont_select_frame\cont_icon_inv_off | image | 42 | 2 | 53 | 4 | 86 | 78 | ContainerMenu.user7 | -2 | Menus\Container\cont_icon_inv_off.dds |
| cont_background\cont_select_frame\cont_icon_inv_on | image |  | 2 | 53 | 4 | 86 | 78 | cont_icon_inv_off.visible | -2 | Menus\Container\cont_icon_inv_on.dds |
| cont_background\cont_select_frame\cont_icon_cont_off | image | 43 | 2 | 141 | 5 | 90 | 78 | ContainerMenu.user7 | -2 | Menus\Container\cont_icon_cont_off.dds |
| cont_background\cont_select_frame\cont_icon_cont_on | image |  | 2 | 145 | 5 | 90 | 78 | cont_icon_cont_off.visible | -2 | Menus\Container\cont_icon_cont_on.dds |
| cont_background\cont_select_frame\cont_select_frame_marker | image |  | 2 | me().user1 add() | -3 | 128 | 95 |  | 30 | Menus\Container\cont_select_frame_marker.dds |
| cont_background\cont_select_frame\cont_select_left | image |  | 2 | 0 sub() add(56) | 25 | 42 | 35 | xbox | 6 | Menus\HUD\hud_xbox_lt.dds |
| cont_background\cont_select_frame\cont_select_right | image |  | 2 | parent().width sub(56) | 25 | 42 | 35 | xbox | 6 | Menus\HUD\hud_xbox_rt.dds |

#### 31.2.1 コンテナ リスト行テンプレート（`cont_item_template`）

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| cont_item_template\cont_item | rect |  | 4 | 0 | me().listindex | 650 | 81 | me().user8 | 1 |  |
| cont_item_template\cont_item\cont_equiped_marker | image |  | 5 | 7 | 7 | 635 | 64 | parent().user10 | 2 | Menus\Inventory\inv_equiped_marker_1.dds |
| cont_item_template\cont_item\cont_item_icon | image |  | 5 | 5 | 7 | 64 | 64 | sub() | 3 | parent().user0 |
| cont_item_template\cont_item\cont_item_over_icon | image |  | 5 | 5 | 7 | 64 | 64 | sub() | 3 | parent().user6 |
| cont_item_template\cont_item\cont_item_count | text |  | 5 | sibling(cont_item_icon).x add() | parent().height sub() sub(6) |  |  |  | 5 | parent().user7 |
| cont_item_template\cont_item\cont_item_status | image |  | 5 | cont_item_icon.x | cont_item_icon.y add() sub() | 64 sub(32) | 32 add(25) | parent().user12 | cont_item_icon.depth add(1) | parent().user13 |
| cont_item_template\cont_item\cont_item_name | text |  | 5 | 80 | parent().height sub() div(2) |  |  |  | 3 | parent().user1 |
| cont_item_template\cont_item\cont_item_cost | text |  | 5 | 418 | parent().height sub() div(2) |  |  |  | 3 | parent().user2 |
| cont_item_template\cont_item\cont_item_weight | text |  | 5 | 496 | parent().height sub() div(2) |  |  |  | 3 | parent().user3 |
| cont_item_template\cont_item\cont_item_damage | text |  | 5 | 556 | parent().height sub() div(2) |  |  |  | 3 | parent().user4 |
| cont_item_template\cont_item\cont_item_health | text |  | 5 | 616 | parent().height sub() div(2) |  |  |  | 3 | parent().user5 |

行高 **81 px**、`y = me().listindex`（`cont_pane.y = cont_scroll_bar.user7 mul(-81)`
と対でスクロール）。列 x は name=80 / cost=418 / weight=496 / damage=556 /
health=616。`cont_item_status` の w/h trait は `sub()`/`add()` の連鎖による
耐久バー幅の算出。

#### 31.2.2 カテゴリ見出し（`cont_headers_top` 配下 + 各行テンプレート）

上段見出し `cont_p123_header_top`(depth4) / `cont_p4p5_header_top`(depth4) は
同一構造で、`cont_p<N>_header_text` の content は
`parent()._headernum parent()._header_`（動的文字列）。子は
`_header_left`(shared_decor_blue_left.dds 35×17, depth7) /
`_header_right`(shared_decor_blue_right.dds 35×17, depth7) /
`_header_text`(text, x=130 y=5) /
`_header_img1..img4`(all_small_icons.dds 32×32, depth5, x=300/375/435/495,
`visible=parent()._headernum`) と、`_header_img1` 配下の
`_header_arrow`(x=23 y=0 32×32, `visible=ContainerMenu.user25`)。

`cont_window\cont_pane` 配下のカテゴリ見出し 9 種は同一テンプレートで、
差異は下表のみ（それ以外の子 widget の x/y/w/h/depth は共通）。

| 見出し | rect y | rect visible | text content |
|---|---|---|---|
| cont_weapon_header | ContainerMenu.user1 | ContainerMenu.user1 | strings()._weapons |
| cont_apparel_header | ContainerMenu.user2 | ContainerMenu.user2 | strings()._apparel |
| cont_apparatus_header | ContainerMenu.user3 | ContainerMenu.user3 | strings()._apparatuses |
| cont_potions_header | ContainerMenu.user4 add() | ContainerMenu.user0 | strings()._potions |
| cont_ingr_header | ContainerMenu.user15 add() | ContainerMenu.user0 | strings()._ingredients |
| cont_book_header | ContainerMenu.user16 | ContainerMenu.user16 | strings()._books |
| cont_keys_header | ContainerMenu.user17 add() | ContainerMenu.user0 | strings()._keys |
| cont_stones_header | ContainerMenu.user18 add() | ContainerMenu.user0 | strings()._stones |
| cont_misc_header | ContainerMenu.user19 add() | ContainerMenu.user0 | strings()._misc |

共通子 widget（各見出し直下）:

| Widget | type | renderDepth | x | y | w | h | visible | content |
|---|---|---|---|---|---|---|---|---|
| <h>_header_left | image | 7 | text.x sub(2) sub(55) | text.y add(5) | 35 | 17 |  | Menus\Shared\shared_decor_blue_left.dds |
| <h>_header_right | image | 7 | text.width div(2) add() add(20) | text.y add(5) | 35 | 17 |  | Menus\Shared\shared_decor_blue_right.dds |
| <h>_header_text | text |  | 130 | 35 |  |  |  | strings()._<cat> |

右側アイコン列（x=300 起点、y=30、32×32、all_small_icons.dds）:

| 見出し | アイコン数 | アイコン x | 矢印 widget | 矢印 x | 矢印 content |
|---|---|---|---|---|---|
| weapon | 4 (value/weight/damage/health) | 300, 374, 438, 502 | cont_value_arrow | 23 | all_small_icons.dds (visible=ContainerMenu.user25) |
| apparel | 4 (value/weight/armor/health) | 300, 374, 438, 502 | cont_apparel_arrow_icon | 23 | all_small_icons.dds (user25) |
| apparatus | 3 | 300, 375, 435 | cont_apparatus_header_arrow | 23 | all_small_icons.dds (user25) |
| potions | 2 | 300, 375 | cont_potions_header_arrow | 23 | all_small_icons.dds (user25) |
| ingr | 2 | 300, 375 | cont_ingr_header_arrow | 23 | all_small_icons.dds (user25) |
| book | 2 | 300, 375 | cont_book_header_arrow | 23 | all_small_icons.dds (user25) |
| keys | 2 | 300, 375 | cont_keys_header_arrow | 300 (depth10) | Menus\Icons\icon_small_arrow.dds (user25) |
| stones | 2 | 300, 375 | cont_stones_header_arrow | 300 (depth10) | Menus\Shared\all_small_icons.dds (user25) |
| misc | 2 | 300, 375 | cont_misc_header_arrow | 23 | all_small_icons.dds (user25) |

（weapon/apparel の 3 番目以降は `_icon.x add(74)` / `add(64)` の連鎖で配置。
apparatus は `add()` のみ、potions/ingr/book/misc は `value_icon.x add(74)` の
2 個目のみが確定値で 375。keys/stones の `_img3` はそれぞれ
`Menus\Icons\icon_small_arrow.dds` / `Menus\Icons\icon_small_weight.dds` を参照。）

---

### 31.3 QuickKeysMenu (`quickkeys_menu.xml`)

ルート直下はわずか 2 widget（`quick_key_text` id6 と `Quick_key_selector` id7）で、
8 スロットはすべて `Quick_key_selector` の子。

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| quick_key_text | text | 6 | 0 | Quick_key_selector.x add() add(200) | Quick_key_selector.y add(20) sub() |  |  |  | 11 | strings()._quickkey |
| Quick_key_selector | rect | 7 | 0 | 800 | 275 | screen().width | screen().height | true |  |  |
| Quick_key_selector\background_selector_image | image |  | 1 | -58 | -58 | 512 | 512 | parent().user2 | 1 | Quick-Keys\background_paper.dds |
| Quick_key_selector\background_selector_image2 | nif |  | 1 | 200 | 200 |  |  | parent().user3 | 1 | Quick-Keys\pc_background_paper_numbers.nif |
| Quick_key_selector\quick_key_1_image | image | 8 | 1 | 202 sub(2) | 102 sub(2) | 64 | 64 | parent().visible | 2 |  |
| Quick_key_selector\quick_key_2_image | image | 9 | 1 | 274 sub(2) | 132 sub(2) | 64 | 64 | parent().visible | 2 |  |
| Quick_key_selector\quick_key_3_image | image | 10 | 1 | 302 sub(2) | 205 sub(2) | 64 | 64 | parent().visible | 2 |  |
| Quick_key_selector\quick_key_4_image | image | 11 | 1 | 272 sub(2) | 275 sub(2) | 64 | 64 | parent().visible | 2 |  |
| Quick_key_selector\quick_key_5_image | image | 12 | 1 | 200 sub(2) | 303 sub(2) | 64 | 64 | parent().visible | 2 |  |
| Quick_key_selector\quick_key_6_image | image | 13 | 1 | 130 sub(2) | 273 sub(2) | 64 | 64 | parent().visible | 2 |  |
| Quick_key_selector\quick_key_7_image | image | 14 | 1 | 102 sub(2) | 202 sub(2) | 64 | 64 | parent().visible | 2 |  |
| Quick_key_selector\quick_key_8_image | image | 15 | 1 | 132 sub(2) | 130 sub(2) | 64 | 64 | parent().visible | 2 |  |
| Quick_key_selector\selector_image | nif |  | 1 | -235 | -90 |  |  | parent().visible | 3 | Quick-Keys\quick keys.nif |

- 8 スロットは八分円配置（時計回りに 1→8）。`sub(2)` は自サイズ 64 の 1/2=32 を
  中心補正する式。実効中心座標は 1=(202,102) 2=(274,132) 3=(302,205) 4=(272,275)
  5=(200,303) 6=(130,273) 7=(102,202) 8=(132,130)。
- 背景切替は `parent().user2`（paper.dds）と `parent().user3`（numbers.nif）の排他。
- `quick_key_text` は selector 右上（+200, +20）にラベルを出す。

---

### 31.4 LevelUpMenu (`levelup_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| levelup_background | rect |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) |  |  |  | 1 |  |
| levelup_background\levelup_title | text |  | 1 | parent().width sub() div(2) | 20 |  |  |  | 4 | LevelUpMenu.user3 |
| levelup_background\levelup_description | text |  | 1 | parent().width sub() div(2) | levelup_title.y add() add(20) |  |  |  | 4 | LevelUpMenu.user2 |
| levelup_background\levelup_instructions | text |  | 1 | levelup_pane.width sub() div(2) | levelup_description.y add() add(30) |  |  |  | 4 | strings()._threeattributes |
| levelup_background\level_up_picture | image |  | 1 | 620 | levelup_pane.y | 256 | 256 |  | 10 | LevelUpMenu.user4 |
| levelup_background\levelup_attribute_description | text |  | 1 | level_up_picture.x sub() | level_up_picture.y add() add(20) |  |  |  | 4 | LevelUpMenu.user5 |
| levelup_background\levelup_pane | rect | 2 | 1 | 30 | levelup_instructions.y add() add(20) | 540 | 536 |  | 5 |  |
| levelup_background\levelup_exit_button | image | 1 | 1 | parent().width sub() sub(30) | parent().height sub() sub(20) |  |  |  | 6 |  |
| levelup_template | template |  | 0 |  |  |  |  |  |  |  |
| levelup_template\levelup_item | rect | 3 | 1 | 0 | me().listindex | 450 | 67 | true | 1 |  |
| levelup_template\levelup_item\levelup_item_coin | image |  | 2 | -10 | parent().height sub() div(2) | 32 | 32 | parent().user0 | 4 | Menus\Shared\all_small_icons.dds |
| levelup_template\levelup_item\levelup_item_icon | image |  | 2 | 40 | parent().height sub() div(2) | 64 | 64 |  | 4 | parent().user5 |
| levelup_template\levelup_item\levelup_item_text | text |  | 2 | 130 | parent().height sub() div(2) |  |  |  | 4 | parent().user4 |
| levelup_template\levelup_item\levelup_item_value | text |  | 2 | 380 | parent().height sub() div(2) |  |  |  | 4 | parent().user3 |
| levelup_template\levelup_item\levelup_item_multiplier | text |  | 2 | 480 | parent().height sub() div(2) |  |  | parent().user1 | 4 | parent().user2 |
| levelup_template\levelup_item\levelup_item_selected | image |  | 2 | 115 | parent().height sub() div(2) add(1) | parent().width sub(70) | 64 | parent().user0 | 1 | Menus\Inventory\inv_equiped_marker_1.dds |
| levelup_template\levelup_item\levelup_item_mouseover_marker | image |  | 2 | 115 | 5 | parent().width sub(90) | 64 |  | 2 | Menus\dialog\dialog_selection_full.dds |
| levelup_template\levelup_item\levelup_item_mouseover_marker_2 | image |  | 2 | parent().width add(55) sub() | 5 | 104 | 64 |  | 3 | dialog\dialog_selection_cut.dds |

- 説明文は `user2`、属性名は `user5`、属性図は `user4`（`level_up_picture.filename`）。
- 行高 **67 px**、`y = me().listindex`。列 x は icon=40 / text=130 / value=380 /
  multiplier=480。`multiplier` のみ `visible=parent().user1`。
- 退出ボタン `levelup_exit_button`(id1) は右下（-30, -20）。`user0` に `_exit`、
  `user1` に遷移先を持つ（§28 の user フィールド表と整合）。

---

### 31.5 RechargeMenu (`recharge_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| recharge_FocusBox | rect | 1 | 0 |  |  |  |  | false |  |  |
| recharge_background | image |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) | 956 | 837 |  | 1 | Menus\Recharge\recharge_background.dds |
| recharge_background\recharge_info_icon | image |  | 1 | 214 add() | 108 add() | 32 add(32) | me().width |  | 2 | RechargeMenu.user0 me()._filename_ |
| recharge_background\recharge_info_icon\recharge_info_count | text |  | 2 | 65 | 42 |  |  | RechargeMenu.user6 | 2 | RechargeMenu.user6 |
| recharge_background\recharge_info_icon\recharge_info_text | text |  | 2 | parent().width add(10) | parent().height sub() div(2) |  |  |  | 2 | RechargeMenu.user2 |
| recharge_background\recharge_soulgem_soul_layout | rect |  | 1 | 600 | 104 | 175 |  | RechargeMenu.user0 |  |  |
| recharge_background\recharge_soulgem_soul_layout\recharge_soulgem_soul_label | text |  | 2 | parent().width sub() div(2) | 0 |  |  |  | 2 | strings()._soul |
| recharge_background\recharge_soulgem_soul_layout\recharge_cost | text |  | 2 | parent().width sub() div(2) | 30 |  |  |  | 2 | RechargeMenu.user4 |
| recharge_background\spell_gold_money_icon | image |  | 1 | 600 | recharge_info_icon.y | 32 | 32 | RechargeMenu.user0 | 2 | Menus\Shared\all_small_icons.dds |
| recharge_background\spell_gold_money_icon\spell_gold_arrow_icon | image |  | 2 | 23 | 0 | 32 | 32 |  | 2 | Menus\Shared\all_small_icons.dds |
| recharge_background\spell_gold_money_icon\recharge_cost | text |  | 2 | 55 | -3 |  |  |  | 2 | RechargeMenu.user4 |
| recharge_background\recharge_health_icon | image |  | 1 | parent().width | parent().height | 32 | 32 |  | 2 | Menus\Shared\all_small_icons.dds |
| recharge_background\recharge_contents | rect |  | 1 | 138 | 226 | 640 | 475 |  | 2 |  |
| recharge_background\recharge_contents\recharge_list_pane | rect | 6 | 2 | 0 | 0 sub() | parent().width | me().childcount |  |  |  |
| recharge_background\recharge_contents\recharge_scroll_bar | image | 4 | 2 | parent().width add(20) | 32 |  | parent().height sub(64) |  | 0 |  |
| recharge_background\recharge_button_exit | image | 3 | 1 | parent().width sub(50) | parent().height |  |  |  | 2 |  |
| recharge_item_template | template |  | 0 |  |  |  |  |  |  |  |
| recharge_item_template\recharge_item | rect |  | 1 | 0 | me().listindex | recharge_contents.width | RechargeMenu.user3 |  |  |  |
| recharge_item_template\recharge_item\item_icon | image |  | 2 | 0 | parent().height sub() div(2) | 64 | 64 |  |  | parent().user3 |
| recharge_item_template\recharge_item\item_name | text |  | 2 | sibling(item_icon).x add() add(20) | parent().height sub() div(2) |  |  |  |  | parent().user1 |
| recharge_item_template\recharge_item\item_charge | text |  | 2 | sibling(item_name).x add() add(sibling(item_name).x add(),2) | parent().height sub() div(2) |  |  |  |  | parent().user2 |

- `recharge_info_icon` は `filename = RechargeMenu.user0 me()._filename_`
  （アイコン画像 + 個数表示）。`recharge_info_count` の表示可否は `user6`。
- ソウル欄 `recharge_soulgem_soul_layout`(600,104,175) は `user0` で開閉、
  コストは `recharge_cost = user4`（2 箇所に同 content）。
- リスト行高は `RechargeMenu.user3`（行ごとの可変高）、
  `recharge_list_pane.h = me().childcount`、スクロールバーは
  `recharge_scroll_bar`(id4, h=parent().height-64)。

---

### 31.6 RepairMenu (`repair_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| rep_FocusBox | rect | 7 | 0 |  |  |  |  | false |  |  |
| rep_background_repair | image | generic | 0 | screen().width sub() div(2) | screen().height sub() div(2) | 1000 | 750 | RepairMenu.user0 | 1 | Menus\ArmorRepair\Armor_Repair.dds |
| rep_background_general | image | generic | 0 | screen().width sub() div(2) sub(200) | screen().height sub() div(2) | 746 | 799 | RepairMenu.user0 | rep_background_repair.depth | Menus\Shared\shared_combo_background_1.dds |
| rep_background_general\rep_background_general_2 | image |  | 1 | 700 | 0 | 64 | 799 |  | -15 | Menus\Shared\shared_combo_background_2.dds |
| rep_title | text |  | 0 | rep_background_repair.x add(2) sub(100) | rep_contents.y sub() sub(10) |  |  | parent().user0 | 3 | strings()._repair |
| rep_contents | rect |  | 0 | rep_background_general.x add(55) add(182) | rep_background_general.y add(100) add(70) | 582 | 400 add(160) |  | rep_background_repair.depth add() add(2) |  |
| rep_contents\horiz_grid_top | image |  | 1 | 0 | 0 sub(2) | parent().width | 4 | true | 31 | Menus\Shared\shared_border_horizontal_1.dds |
| rep_contents\horiz_grid_bottom | image |  | 1 | 0 | parent().height sub(2) | parent().width | 4 | true | 31 | Menus\Shared\shared_border_horizontal_3.dds |
| rep_contents\vert_grid_left | image |  | 1 | 0 sub(2) | 0 | 4 | parent().height | true | 31 | Menus\Shared\shared_border_vertical_2.dds |
| rep_contents\vert_grid_column1 | image |  | 1 | parent().width sub(2) sub(190) | 0 | 4 | parent().height | RepairMenu.user0 | 31 | Menus\Shared\shared_border_vertical_1.dds |
| rep_contents\vert_grid_column2 | image |  | 1 | parent().width sub(2) sub(95) | 0 | 4 | parent().height | RepairMenu.user0 | 31 | Menus\Shared\shared_border_vertical_1.dds |
| rep_contents\vert_grid_right | image |  | 1 | parent().width sub(2) | 0 | 4 | parent().height | true | 31 | Menus\Shared\shared_border_vertical_2.dds |
| rep_contents\money_icon | image |  | 1 | vert_grid_column1.x add() add(vert_grid_column1.x add(),2) sub(5) | 0 sub() sub(10) | 32 | 32 | RepairMenu.user0 | 20 | Menus\Shared\all_small_icons.dds |
| rep_contents\money_icon\money_icon_arrow | image |  | 2 | 23 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| rep_contents\health_icon | image |  | 1 | vert_grid_column2.x add() add(vert_grid_column2.x add(),2) | 0 sub() sub(10) | 32 | 32 | RepairMenu.user0 | 20 | Menus\Shared\all_small_icons.dds |
| rep_contents\rep_list_pane | rect | 8 | 1 | 0 | 0 sub() mul(80) | parent().width | me().childcount mul(80) |  |  |  |
| rep_contents\rep_scroll_bar | image | 5 | 1 | parent().width add(20) | 32 |  | parent().height sub(64) |  | 0 |  |
| rep_item_template | template |  | 0 |  |  |  |  |  |  |  |
| rep_item_template\rep_item | rect |  | 1 | -2 | me().listindex | rep_contents.width sub() | 80 | me().user8 | 1 |  |
| rep_item_template\rep_item\rep_equiped_marker | image |  | 2 | 7 | 7 | parent().width | 64 | parent().user10 | 2 | Menus\Inventory\inv_equiped_marker_1.dds |
| rep_item_template\rep_item\rep_item_icon | image |  | 2 | 5 | 7 | 64 | 64 | sub() | 3 | parent().user0 |
| rep_item_template\rep_item\rep_item_over_icon | image |  | 2 | 5 | 7 | 64 | 64 | sub() | 3 | parent().user6 |
| rep_item_template\rep_item\rep_item_count | text |  | 2 | rep_item_icon.x add() add(2) | parent().height sub() |  |  |  | 5 | parent().user7 |
| rep_item_template\rep_item\rep_item_name | text |  | 2 | 80 | parent().height sub() div(2) |  |  |  | 3 | parent().user1 |
| rep_item_template\rep_item\rep_item_health | text |  | 2 | parent().width sub(44) | parent().height sub() div(2) |  |  |  | 3 | parent().user5 |
| rep_buy_item_template | template |  | 0 |  |  |  |  |  |  |  |
| rep_buy_item_template\rep_item | rect |  | 1 | -2 | me().listindex | rep_contents.width sub() | 80 | me().user8 | 1 |  |
| rep_buy_item_template\rep_item\rep_equiped_marker | image |  | 2 | 7 | 7 | parent().width | 64 | parent().user10 | 2 | Menus\Inventory\inv_equiped_marker_1.dds |
| rep_buy_item_template\rep_item\rep_item_icon | image |  | 2 | 5 | 7 | 64 | 64 | sub() | 3 | parent().user0 |
| rep_buy_item_template\rep_item\rep_item_over_icon | image |  | 2 | 5 | 7 | 64 | 64 | sub() | 3 | parent().user6 |
| rep_buy_item_template\rep_item\rep_item_count | text |  | 2 | 70 | 65 |  |  |  | 5 | parent().user7 |
| rep_buy_item_template\rep_item\rep_item_name | text |  | 2 | 80 | parent().height sub() div(2) |  |  |  | 3 | parent().user1 |
| rep_buy_item_template\rep_item\rep_item_cost | text |  | 2 | rep_item_health.x sub(96) | parent().height sub() div(2) |  |  |  | 3 | parent().user2 |
| rep_buy_item_template\rep_item\rep_item_health | text |  | 2 | parent().width sub(44) | parent().height sub() div(2) |  |  |  | 3 | parent().user5 |
| rep_button_remove | image | 15 | 0 | rep_background_general.x add(90) sub(30) | 670 add(85) |  |  | false | rep_background_repair.depth add() add(2) |  |
| rep_button_repair_all | image | 16 | 0 | rep_button_exit.x sub(500) add(10) | rep_button_exit.y |  |  |  | rep_button_remove.depth |  |
| rep_button_filter | image | 17 | 0 | rep_button_exit.x sub(200) | rep_button_exit.y |  |  |  | rep_button_remove.depth |  |

- 背景は 2 種の切替。`visible = RepairMenu.user0` で
  `Armor_Repair.dds`(1000×750, 装甲修理) / `shared_combo_background_1.dds`
  (746×799, 汎用) を排他表示。`rep_background_general_2`(64×799) は右端の
  連続テクスチャ。
- 格子罫線 `rep_contents` 配下は `shared_border_*`。列境界は
  `vert_grid_column1`(右端-190) / `vert_grid_column2`(右端-95)、左/右端は
  `vert_grid_left`/`vert_grid_right`、上/下は `horiz_grid_top`/`horiz_grid_bottom`。
- リストは 2 テンプレート。`rep_item_template`(修理) と
  `rep_buy_item_template`(購入) は行高 **80 px** で共通、`y = me().listindex`。
  行の表示可否は `me().user8`。購入テンプレートのみ `rep_item_cost`
  (`content = parent().user2`, x = `rep_item_health.x sub(96)`) を追加。
- 行アイコン: `rep_item_icon`(content = `parent().user0`) と
  `rep_item_over_icon`(`parent().user6`) を重ねる。装備マーカーは
  `inv_equiped_marker_1.dds`(`visible = parent().user10`)。
- ボタン: `rep_button_remove`(id15, 初期 `visible=false`) /
  `rep_button_repair_all`(id16) / `rep_button_filter`(id17) /
  `rep_button_exit`(id2, 参照基準)。ボタン x はすべて `rep_button_exit` からの
  相対（-500/+10、-200）。`repair_info_icon` の `filename = user0 me()._icon_`、
  `hammer_number_text`(id3) は `me().user0`。

---

### 31.7 Android 移植向け確定値（依頼5 総括）

1. **メニュー登録**: ContainerMenu=0x3f0 / QuickKeysMenu=0x416 / LevelUpMenu=0x403 /
   RechargeMenu=0x419 / RepairMenu=0x40b。いずれもルートに `alpha=0`、
   `locus=true`、`x=y=0`、`menufade=0.25` を設定する。
2. **リスト行の座標系**: 行の `y` は例外なく `me().listindex`（行インデックス）。
   スクロール量は親 `*_scroll_bar.user7` で与え、行送りは
   Container=81 px / Repair=80 px / Recharge=可変(`user3`) / LevelUp=固定 67 px。
   Android 実装では「行 y = index * lineHeight - scrollOffset」に帰着する。
3. **スクロールバー**: `*_scroll_bar`(Container=id11, LevelUp=なし, Recharge=id4,
   Repair=id5) の trait `user1..user4` は §24.9 / §25.5 のプレハブ定義と同一。
   実装は共通スクロールバー widget を再利用できる。
4. **user フィールド用途表**

   | メニュー | user フィールド |
   |---|---|
   | ContainerMenu | user0=ページ/見出し活性, user1..4=見出し y/可視, user6=所持金, user7=inv/cont モード, user9=NPC 取引有無, user11=NPC 名, user12=NPC 資金, user13=現重量, user14=最大重量, user15..19=見出し y, user25=ソート矢印 |
   | QuickKeysMenu | user2=paper 背景表示, user3=numbers 背景表示 |
   | LevelUpMenu | user1=multiplier 可視, user2=multiplier 文字列, user3=value, user4=picture filename(属性図), user5=属性説明 |
   | RechargeMenu | user0=info アイコン/ソウル欄表示, user2=info テキスト, user3=行高, user4=コスト, user6=個数表示 |
   | RepairMenu | user0=背景種別(装甲/汎用)・列罫線可視, user8=行可視/高さ |

5. **行テンプレートの親子**: 行 widget の子は `parent().userN` を参照する
   （`me()` は行自身）。`sibling(name)` は同行内の兄弟 widget の座標を参照する。
   Android 側は「行オブジェクト → 子 widget」の 1 段のプロパティ供給で再現可能。
6. **未検証**: RepairMenu の `rep_button_exit`(id2) の実座標は
   `rep_button_repair_all`/`rep_button_filter` の参照基準としてのみ現れ、
   自身の x/y 確定値は他メニュー（§25 save_load 系）と共通の右下配置と推定。
   `ContainerMenu` の `cont_tabs_prev`/`cont_tabs_next`(id7/id8) は 1×1 の
   当たり判定専用 widget で、タブ送りの入力領域として扱う。


---

## 32. 未文書化メニュー ウィジェット単位レイアウト（残ファミリー／依頼5 追加分）

§24〜§31 で扱わなかった残りのメニュー XML を、§31 と同じ粒度（ウィジェット 1 行＝1 レコード、
座標・寸法の式は trait 値そのまま）で列挙する。対象は `tmp\bsa_misc\menus\` 配下のうち、
Options ファミリー（Options / Gameplay / Video / VideoDisplay / Audio / Controls）、
Save-Load、Container / QuickKeys / LevelUp / Recharge / Repair 以外の全 XML である。

### 32.0 読み方と列の意味

| 列 | 意味 |
|---|---|
| Widget (path) | ウィジェット名。`\` 区切りは親子階層を表す（入れ子の各段） |
| type | `<_tag>` の種別（image / rect / text / nif / menu / window / template / button 等） |
| id | `<id>` の数値。空欄は固有 id を持たない（装飾・プレハブ断片） |
| nest | 宣言上の入れ子段（0 = ルート直下）。実際の親子は path の `\` を正とする |
| x / y | `<x>` / `<y>` の式をそのまま記載。`parent()`/`me()`/`screen()`/`sibling()`/`last()`/`first()` は Bethesda 記法の関数呼び出し |
| w / h | `<width>` / `<height>`。空欄は既定（画像は画像寸法、テキストは自動） |
| visible | `<visible>` の初期値。空欄は true（既定） |
| depth | 描画深度 `<depth>`。値が大きいほど手前 |
| content | `<filename>`（画像/nif）または `<string>` / trait 参照（テキスト） |

補足:
- 座標式は「そのまま Android 実装の式へ移植できる」粒度で記載している。`add()`/`sub()`/
  `div()`/`mul()` は左結合で評価される（裸の `add()` は直前の項を加算）。
- `userN` 参照は **メニュー固有の実行時供給値** を意味する。どの値が入るかは §30.5 と
  各メニューの実装章を参照。§32 は「どのウィジェットがどの `userN` を読むか」の確定情報。
- `template` 行はプレハブ定義（`template` trait）で、実体行はこの親を継承して生成される。
- 重複回避のため、QuickKeysMenu は §31.3、ClassMenu は §32.3 を正とする
  （`class_menu.xml` と `chargen\class_menu.xml` は同一メニューの重複記述）。

### 32.1 Message / prompt 系メニュー

#### Messagemenu (`message_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| background | image |  | 0 | 0 | 0 | 712 | box_bottom.y sub() add() | 2 | 200 | Menus\Message\background.dds |
| background\Text | text | 2 | 1 | parent().x add(25) | parent().y add(50) |  |  |  | 5 | Text |
| background\box_top | image |  | 1 | background.x add(28) | text.y add() add(2) | 674 | 113 |  | 2 | Menus\Message\frame_top.dds |
| background\first | text | 4 | 1 | me()._center_x sub(2) | box_top.y add(28) |  |  |  | 5 | First |
| background\button_template | template |  | 1 |  |  |  |  |  |  |  |
| background\button_template\button | text | 5 | 2 | first._center_x sub(2) | last().y add() add(10) |  |  |  | 5 | X |
| background\box_bottom | image |  | 1 | parent().x add(6) | first.y add(10) sub(76) | 672 | 111 |  | 2 | Menus\Message\frame_bottom.dds |
| background\clutter | image |  | 1 | add() add(10) | add() add(10) | me()._RandImage me()._Width_ | me()._RandImage me()._Height_ |  | 1 | me()._RandImage me()._Filename_ |
| background\FocusBox | button | 3 | 1 |  |  |  |  | false | 3 |  |
| background\background_bottom | image |  | 1 | parent().x | parent().y add() sub(180) | 712 | 195 |  | 1 | Menus\Message\background_bottom.dds |

#### QuestAddedMenu (`quest_added.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| qadd_background | rect | generic | 0 | screen().width div(2) sub(2) | screen().height div(2) sub(2) |  |  |  | 1 |  |
| qadd_background\qadd_quest_message | text |  | 1 | parent().width div(2) | 10 |  |  |  | 3 | QuestAddedMenu.user0 |
| qadd_background\qadd_divider | image |  | 1 | parent().width sub() div(2) | 55 | 636 | 3 |  | 3 | Menus\Stats\stat_border_horizontal_1.dds |
| qadd_background\qadd_quest_name | text |  | 1 | 80 | 72 |  |  |  | 3 | QuestAddedMenu.user1 |
| qadd_background\qadd_quest_date | text |  | 1 | 80 | 105 |  |  |  | 3 | QuestAddedMenu.user2 |
| qadd_background\map_item_body | text |  | 1 | 10 | 145 |  |  |  | 3 | QuestAddedMenu.user3 |
| qadd_background\map_log_item_icon | image |  | 1 | 10 | 70 | 64 | 64 |  | 3 | QuestAddedMenu.user4 |
| qadd_background\qadd_button | rect | 1 | 1 | parent().width sub() div(2) | map_item_body.y add() add(35) |  |  |  | 6 |  |
| qadd_background\qadd_button_2 | rect | 2 | 1 | parent().width sub() div(2) | qadd_button.height add(20) add() |  |  | QuestAddedMenu.user6 | 6 |  |

#### SkillPerkMenu (`skill_perk.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| skillperk_background | rect |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) |  |  | true | 50 |  |
| skillperk_background\skill_icon | image |  | 1 | 40 | parent().height sub() div(2) | 320 | 430 |  | 3 | SkillPerkMenu.user0 |
| skillperk_background\skillperk_description | text |  | 1 | skill_icon.x add() sub(24) | skill_icon.y |  |  | true | 3 | SkillPerkMenu.user1 |
| skillperk_background\skillperk_ok_button | image | 1 | 1 | skillperk_description.x add(2) | skill_icon.y add() sub() |  |  |  | 3 |  |

#### GenericTestMenu (`test_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| background | image |  | 0 | 0 | 0 | 716 | box_bottom.y sub() add() | 2 | 200 | Menus\Message\msg_background.dds |
| background\display_text | text | 1 | 1 | 25 | 50 |  |  |  | 5 | TEXT |
| background\box_top | image |  | 1 | background.x add(28) | text.y add() add(2) | 675 | 114 |  | 2 | Menus\Message\msg_frame_top.dds |
| background\first | rect |  | 1 | parent().width div(2) | box_top.y add(35) |  |  |  | 5 |  |
| background\first\first_text | text |  | 2 | 0 | 0 |  |  |  | 1 | me()._final_value |
| background\first\first_minus | text | 100 | 2 | 0 sub() sub(70) | -12 |  |  |  | 1 | Less |
| background\first\first_plus | text | 2 | 2 | first_text.x add(70) | 0 |  |  |  | 1 | More |
| background\second | rect |  | 1 | parent().width div(2) | first.y add(70) |  |  |  | 5 |  |
| background\second\second_text | text |  | 2 | 0 | 0 |  |  |  | 1 | me()._final_value |
| background\second\second_minus | text | 100 | 2 | 0 sub() sub(70) | -12 |  |  |  | 1 | Less |
| background\second\second_plus | text | 3 | 2 | second_text.x add(70) | 0 |  |  |  | 1 | More |
| background\okay | text | 99 | 1 | parent().width sub() sub(40) | parent().height sub() sub(40) |  |  |  | 5 | Okay |
| background\box_bottom | image |  | 1 | parent().x add(6) | first.y add(100) | 673 | 109 |  | 2 | Menus\Message\msg_frame_bottom.dds |
| background\clutter | image |  | 1 | add() add(10) | add() add(10) | me()._RandImage me()._Width_ | me()._RandImage me()._Height_ |  | 1 | me()._RandImage me()._Filename_ |
| background\background_bottom | image |  | 1 | parent().x | parent().y add() sub(180) | 711 | 192 |  | 1 | Menus\Message\msg_background_bottom.dds |

### 32.2 クラフト / ダイアログ系メニュー

#### DialogMenu (`dialog_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| dialog_hint_a | rect |  | 0 | screen().width sub() sub() | dialog_name.y sub() add(20) |  |  | me()._value | 5 |  |
| dialog_hint_a\dialog_hint_a_icon | image |  | 1 | 0 sub() sub(60) | dialog_hint_a_text.y sub(6) add(2) | 64 | 64 |  |  | Menus\Shared\all_xbox_buttons.dds |
| dialog_hint_a\dialog_hint_a_text | text |  | 1 | 0 | 0 |  |  |  | 1 | parent()._value me()._text_ |
| dialog_name | text |  | 0 | screen().width sub() sub() | screen().height sub() sub() sub() add(5) |  |  |  |  | DialogMenu.user4 |
| dialog_background | rect | -1 | 0 |  |  | screen().width | screen().height |  |  |  |
| dialog_topics | rect | 6 | 0 | screen().cropx screen().cropx add(50) | screen().height sub() sub() sub() sub() | screen().width sub() sub() sub(80) | DialogMenu._line_height mul(5) | false | 1 |  |
| dialog_topics\dialog_button_layout | rect |  | 1 | 35 | 2 |  | parent().height |  |  |  |
| dialog_topics\dialog_button_layout\dialog_persuade | image | 7 | 2 | dialog_scrollbar.width add(15) | parent().height add(4) | 50 | 50 |  | 1 | Menus\Dialog\dialog_button_persuasion.dds |
| dialog_topics\dialog_button_layout\dialog_persuade\dialog_persuade_over | image |  | 3 |  |  | 55 | 56 |  |  | xbox me()._filename_ |
| dialog_topics\dialog_button_layout\dialog_barter | image | 8 | 2 | dialog_persuade.width add(25) add() | parent().height add(4) | 50 | 50 | false | 1 | Menus\Dialog\dialog_button_barter.dds |
| dialog_topics\dialog_button_layout\dialog_barter\dialog_barter_over | image |  | 3 |  |  | 55 | 56 |  |  | xbox me()._filename_ |
| dialog_topics\dialog_button_layout\dialog_spell_buy | image | 16 | 2 | dialog_barter.width add(25) add() | parent().height add(4) | 50 | 50 | false | 1 | Menus\Dialog\dialog_button_spell_bartering.dds |
| dialog_topics\dialog_button_layout\dialog_spell_buy\dialog_spell_buy_over | image |  | 3 |  |  | 55 | 56 |  |  | xbox me()._filename_ |
| dialog_topics\dialog_button_layout\dialog_repair | image | 12 | 2 | dialog_spell_buy.width add(25) add() | parent().height add(4) | 50 | 50 | false | 1 | Menus\Dialog\dialog_button_repairing.dds |
| dialog_topics\dialog_button_layout\dialog_repair\dialog_repair_over | image |  | 3 |  |  | 55 | 56 |  |  | xbox me()._filename_ |
| dialog_topics\dialog_button_layout\dialog_training | image | 9 | 2 | dialog_repair.width add(25) add() | parent().height add(4) | 50 | 50 | false | 1 | Menus\Dialog\dialog_button_training.dds |
| dialog_topics\dialog_button_layout\dialog_training\dialog_training_over | image |  | 3 |  |  | 55 | 56 |  |  | xbox me()._filename_ |
| dialog_topics\dialog_button_layout\dialog_recharge | image | 13 | 2 | dialog_training.width add(25) add() | parent().height add(4) | 50 | 50 | false | 1 | Menus\Dialog\dialog_button_recharging.dds |
| dialog_topics\dialog_button_layout\dialog_recharge\dialog_recharge_image | image |  | 3 |  |  | 55 | 56 |  |  | xbox me()._filename_ |
| dialog_topics\dialog_button_layout\dialog_goodbye | image | 3 | 2 | dialog_recharge.width add(25) add() | parent().height add(4) | 55 | 56 |  | 1 | xbox me()._filename_ |
| dialog_topics\dialog_button_layout\dialog_goodbye\dialog_goodbye_over | image |  | 3 |  |  | 50 | 50 |  |  | Menus\Dialog\dialog_button_goodbye_hit.dds |
| dialog_topics\dialog_xbox_goodbye | rect | 10 | 1 |  |  |  |  | dialog_goodbye.visible |  |  |
| dialog_topics\dialog_scroll_bar | image | 14 | 1 | 0 | 0 | 16 | parent().height |  |  |  |
| dialog_topics\dialog_topics_layout | rect |  | 1 | dialog_scroll_bar.width add(30) | 0 | parent().width | parent().height |  |  |  |
| dialog_topics\dialog_topics_layout\dialog_topics_scroll_pane | rect | 1 | 2 | 5 | 0 sub() mul() | parent().width | me().childcount mul() |  |  |  |
| topic_template | template |  | 0 |  |  |  |  |  |  |  |
| topic_template\topic_text_layout | rect | 99 | 1 | 0 | me().listindex mul() | child(topic_text).width | DialogMenu._line_height |  |  | strings()._topic |
| topic_template\topic_text_layout\topic_text | text |  | 2 | 0 | 2 |  |  |  | 4 | parent().string |
| dialog_text_layout | rect | 4 | 0 | 0 | 0 | screen().width | screen().height | dialog_topics.visible | 20 |  |
| dialog_text_layout\dialog_text | text | 2 | 1 | screen().width div(2) | screen().height sub(2) sub(60) sub() |  |  |  | -2 | strings()._havenogreeting |
| dialog_focus_box | rect | 5 | 0 |  |  | 1053 |  |  |  |  |
| dialog_focus_box\dialog_focus_left | image |  | 1 | -6 | -8 | parent().width sub(42) max(85) | 64 |  | -1 | Menus\Dialog\dialog_selection_full.dds |
| dialog_focus_box\dialog_focus_right | image |  | 1 | dialog_focus_left.width sub(44) | -8 | 192 | 64 |  | 0 | Menus\Dialog\dialog_selection_cut.dds |

#### TextEditMenu (`texteditmenu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| textedit_background | rect |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) |  |  |  | 3 |  |
| textedit_background\textedit_prompt | text |  | 1 | parent().width sub() div(2) | 8 |  |  |  | 3 | TextEditMenu.user0 |
| textedit_background\textedit_text | text | 1 | 1 | parent().width sub(185) div(2) | textedit_prompt.y add() add(16) |  |  |  | 3 |  |
| textedit_background\textedit_button_back | image | 3 | 1 | textedit_button_ok.x sub() sub(16) | textedit_button_ok.y |  |  |  | 3 |  |
| textedit_background\textedit_button_ok | image | 2 | 1 | parent().width sub() sub(16) | parent().height sub() sub(16) |  |  |  | 3 |  |

#### SpellMakingMenu (`spellmaking.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| spell_focus_box | rect | 8 | 0 |  |  |  |  | false |  |  |
| spell_background | image |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) | 1033 | 788 |  | 1 | Menus\Spellmaking\Spellmaking.dds |
| spell_background\spell_name_background | rect | 2 | 1 | 180 | 153 | 655 | 42 |  | 1 |  |
| spell_background\spell_name_background\spell_name_text | text | 20 | 2 | 15 | 5 |  |  |  | 1 | strings()._spellnameenter |
| spell_background\spell_icon_layout | rect |  | 1 | parent().width sub() div(2) sub(17) | 203 | child(spell_player_gold_text).x |  |  |  |  |
| spell_background\spell_icon_layout\spell_cast_cost_icon | image |  | 2 | 0 | 0 | 32 | 32 |  | 1 | Menus\Shared\all_small_icons.dds |
| spell_background\spell_icon_layout\spell_cast_text | text |  | 2 | spell_cast_cost_icon.x add() add(10) | 2 |  |  |  | 1 | SpellmakingMenu.user4 |
| spell_background\spell_icon_layout\gold_icon | image |  | 2 | parent().width sub(87) div(2) | 0 | 32 | 32 |  | 1 | Menus\Shared\all_small_icons.dds |
| spell_background\spell_icon_layout\gold_icon\gold_icon_arrow | image |  | 3 | 23 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| spell_background\spell_icon_layout\gold_icon\spell_gold_cost_text | text |  | 3 | 55 | 2 |  |  |  | 1 | SpellmakingMenu.user5 |
| spell_background\spell_icon_layout\player_gold_icon | image |  | 2 | spell_player_gold_text.x sub() sub() sub(10) | 0 | 32 | 32 |  | 1 | Menus\Shared\all_small_icons.dds |
| spell_background\spell_icon_layout\spell_player_gold_text | text |  | 2 | 608 | 2 |  |  |  | 1 | SpellMakingMenu.user7 |
| spell_background\known_effect_text | text |  | 1 | 130 | 250 |  |  |  | 1 | strings()._knowneffects |
| spell_background\spell_known_effect_window | rect |  | 1 | 130 | spell_added_effects_window.y | 330 | spell_added_effects_window.height |  | 8 |  |
| spell_background\spell_known_effect_window\spell_known_effects_scroll_bar | image | 9 | 2 | parent().width sub() add(10) | 32 |  | parent().height sub(64) |  | 20 |  |
| spell_background\spell_known_effect_window\spell_known_effects_pane | rect | 6 | 2 | 0 | 0 sub() mul(60) | parent().width | me().childcount mul(60) |  |  |  |
| spell_background\spell_added_effects_text | text |  | 1 | known_effect_text.x add(367) | known_effect_text.y |  |  |  | 1 | strings()._addedeffects |
| spell_background\spell_added_effects_window | rect |  | 1 | 492 | 290 | 400 | 300 |  | 8 |  |
| spell_background\spell_added_effects_window\spell_added_effects_scroll_bar | image | 11 | 2 | parent().width sub() add(10) | 32 |  | parent().height sub(64) |  | 20 |  |
| spell_background\spell_added_effects_window\spell_added_effects_pane | rect | 7 | 2 | 0 | 0 sub() mul(60) | parent().width | me().childcount mul(60) |  |  |  |
| spell_background\spell_require_effect_text | text |  | 1 | known_effect_text.x | 600 |  |  | SpellmakingMenu.user6 | 1 | SpellmakingMenu.user3 |
| spell_background\spell_button_create | image | 14 | 1 | parent().width sub() sub() sub(20) div(2) | 650 |  |  |  |  |  |
| spell_background\spell_button_exit | image | 15 | 1 | spell_button_create.x add() add(20) | spell_button_create.y |  |  |  |  |  |
| known_effect_template | template |  | 0 |  |  |  |  |  |  |  |
| known_effect_template\Effects_known | rect |  | 1 | 8 | me().listindex | 300 | 60 | me().y | 1 |  |
| known_effect_template\Effects_known\spell_cast_cost_icon | image |  | 2 | 5 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| known_effect_template\Effects_known\effect_text | text |  | 2 | 50 | parent().height sub() div(2) |  |  |  |  | parent().user3 |
| added_effect_template | template |  | 0 |  |  |  |  |  |  |  |
| added_effect_template\Effects_added | rect |  | 1 | 0 | me().listindex | parent().width | 60 |  | 1 |  |
| added_effect_template\Effects_added\spell_cast_cost_icon | image |  | 2 | 13 | parent().height sub(32) div(2) add(2) | 32 | 32 |  | 1 | parent().user1 |
| added_effect_template\Effects_added\effect_text | text |  | 2 | 50 | parent().height sub() div(2) |  |  |  | 1 | parent().user2 |

#### SpellPurchaseMenu (`spell_purchase.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| inv_FocusBox | rect | 8 | 0 |  |  |  |  | false |  |  |
| spell_background | image | 1 | 0 | 60 | screen().height sub() div(2) | 746 | 799 |  | 0 | Menus\Shared\shared_combo_background_1.dds |
| spell_background\spell_background_2 | image |  | 1 | 700 | 0 | 64 | 799 |  | -15 | Menus\Shared\shared_combo_background_2.dds |
| spell_background\spell_menu_title | text | 9 | 1 | spell_buy_window.x add() sub(2) | spell_cost_icon.y |  |  |  | 3 | strings()._spells |
| spell_background\spell_cost_icon | image | 10 | 1 | spell_buy_window.x add() add(2) | 45 | 32 | 32 |  | 3 | Menus\Shared\all_small_icons.dds |
| spell_background\spell_gold_money_icon | image | 11 | 1 | spell_buy_window.x add() add(2) sub(5) | 45 | 32 | 32 |  | 3 | Menus\Shared\all_small_icons.dds |
| spell_background\spell_gold_money_icon\spell_gold_arrow_icon | image |  | 2 | 23 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| spell_background\spell_buy_list_scroll_bar | image | 4 | 1 | spell_buy_window.x add() | spell_buy_window.y add(32) |  | spell_buy_window.height sub(64) |  | 20 |  |
| spell_background\spell_buy_window | rect |  | 1 | 50 | 80 | 640 | 600 |  |  |  |
| spell_background\spell_buy_window\spell_buy_list | rect | 3 | 2 | 0 | 0 sub() | parent().width | me().childcount mul(75) |  | 2 |  |
| spell_background\spell_buy_window\horiz_grid_top | image |  | 2 | 0 | 0 sub(2) | parent().width | 4 |  | 2 | Menus\Shared\shared_border_horizontal_1.dds |
| spell_background\spell_buy_window\horiz_grid_bottom | image |  | 2 | 0 | parent().height sub(2) | parent().width | 4 |  | horiz_grid_top.depth | Menus\Shared\shared_border_horizontal_3.dds |
| spell_background\spell_buy_window\vert_grid_left | image |  | 2 | 0 sub(2) | 0 | 4 | parent().height |  | horiz_grid_top.depth | Menus\Shared\shared_border_vertical_2.dds |
| spell_background\spell_buy_window\vert_grid_column1 | image |  | 2 | SpellPurchaseMenu.user0 add() add() add() | 0 | 4 | parent().height |  | horiz_grid_top.depth | Menus\Shared\shared_border_vertical_2.dds |
| spell_background\spell_buy_window\vert_grid_column2 | image |  | 2 | vert_grid_column1.x add(2) | 0 | 4 | parent().height |  | horiz_grid_top.depth | Menus\Shared\shared_border_vertical_2.dds |
| spell_background\spell_buy_window\vert_grid_right | image |  | 2 | parent().width sub(2) | 0 | 4 | parent().height |  | horiz_grid_top.depth | Menus\Shared\shared_border_vertical_2.dds |
| spell_background\cont_money_icon | image |  | 1 | 60 | spell_button_haggle.y | 32 | 32 |  | 2 | Menus\Shared\all_small_icons.dds |
| spell_background\player_money_text | text | 7 | 1 | cont_money_icon.x add() add(16) | spell_button_haggle.y |  |  |  | 2 |  |
| spell_background\spell_button_haggle | image | 6 | 1 | spell_button_exit.x sub() sub(40) | spell_button_exit.y |  |  |  | 2 |  |
| spell_background\spell_button_exit | image | 2 | 1 | parent().width sub() sub(50) sub(32) | parent().height sub() sub(50) |  |  |  | 2 |  |
| spell_item_template | template |  | 0 |  |  |  |  |  |  |  |
| spell_item_template\spell_list_item | rect |  | 1 | 0 | me().listindex | spell_buy_window.width | 71 |  | 1 |  |
| spell_item_template\spell_list_item\effect_icon | image |  | 2 | SpellPurchaseMenu.user0 | parent().height sub() div(2) | SpellPurchaseMenu.user1 | SpellPurchaseMenu.user1 |  |  | parent().user1 |
| spell_item_template\spell_list_item\effect_text | text |  | 2 | effect_icon.x add() add() | parent().height sub() div(2) |  |  |  |  | parent().user3 |
| spell_item_template\spell_list_item\spell_cost | text |  | 2 | vert_grid_column1.x add(2) | parent().height sub() div(2) |  |  |  |  | parent().user5 |
| spell_item_template\spell_list_item\spell_gold_cost | text |  | 2 | vert_grid_column2.x add(2) | parent().height sub() div(2) |  |  |  |  | parent().user9 |

#### EnchantmentMenu (`enchantment.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| ench_focus_box | rect | 8 | 0 |  |  |  |  | false |  |  |
| ench_background | image |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) | 1064 | 812 |  | 1 | Menus\Enchanting\enchanting.dds |
| ench_background\ench_name_background | rect | 24 | 1 | 190 | 130 | 660 | 50 |  | 1 |  |
| ench_background\ench_name_background\ench_name_text | text | 2 | 2 | 30 | parent().height sub() div(2) |  |  |  | 1 | strings()._nameenchantment |
| ench_background\ench_soul_cost_icon | image | 4 | 1 | 240 | 90 | 32 | 32 | false | 1 | Menus\Shared\all_small_icons.dds |
| ench_background\ench_soul_cost_text | text |  | 1 | ench_soul_cost_icon.x add() add(15) | ench_soul_cost_icon.y |  |  | ench_soul_cost_icon.visible | 1 | ench_soul_cost_icon.user0 |
| ench_background\ench_uses_icon | image | 3 | 1 | 400 | 90 | 32 | 32 | false | 1 | Menus\Shared\all_small_icons.dds |
| ench_background\ench_uses_text | text |  | 1 | ench_uses_icon.x add() add(15) | ench_uses_icon.y |  |  | ench_uses_icon.visible | 1 | ench_uses_icon.user0 |
| ench_background\ench_gold_cost_icon | image |  | 1 | 560 | ench_soul_cost_icon.y | 32 | 32 |  | 1 | Menus\Shared\all_small_icons.dds |
| ench_background\ench_gold_cost_icon\ench_gold_arrow_icon | image |  | 2 | 23 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| ench_background\ench_gold_cost_icon1 | image |  | 1 | ench_gold_cost_text.x add() add(50) | ench_soul_cost_icon.y | 32 | 32 |  | 1 | Menus\Shared\all_small_icons.dds |
| ench_background\ench_gold_cost_text | text | 5 | 1 | ench_gold_cost_icon.x add() add(25) | ench_soul_cost_icon.y add(4) |  |  |  | 1 | 1 |
| ench_background\ench_gold_cost_text2 | text | 13 | 1 | ench_gold_cost_icon1.x add() add(10) | ench_gold_cost_icon1.y add(4) |  |  |  | 1 | 1 |
| ench_background\ench_item_rect | rect | 20 | 1 | 153 | 205 | 325 | 70 |  | 8 |  |
| ench_background\ench_item_rect\ench_item_icon | image | 25 | 2 | 0 | parent().height sub() div(2) | 64 | 64 | false |  |  |
| ench_background\ench_item_rect\ench_item_text | text |  | 2 | 75 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| ench_background\ench_soulgem_rect | rect | 22 | 1 | 515 | 205 | 390 | 70 |  | 8 |  |
| ench_background\ench_soulgem_rect\ench_soulgem_icon | image | 26 | 2 | 2 | parent().height sub() div(2) | 64 | 64 | false |  |  |
| ench_background\ench_soulgem_rect\ench_soulgem_text | text |  | 2 | 75 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| ench_background\ench_soulgem_rect\ench_charge_icon | image |  | 2 | 350 | 8 | 32 | 32 | parent().user1 | 1 | Menus\Shared\all_small_icons.dds |
| ench_background\ench_soulgem_rect\ench_charge_text | text |  | 2 | ench_charge_icon.x add(2) | ench_charge_icon.y add() |  |  | ench_charge_icon.visible |  | parent().user1 |
| ench_background\ench_known_effect_text | text | 16 | 1 | 150 | 295 |  |  |  | 1 | strings()._applicableeffects |
| ench_background\ench_known_effects_scroll_bar | image | 9 | 1 | 460 | ench_known_effect_window.y add(32) |  | ench_known_effect_window.height sub(64) |  | 20 |  |
| ench_background\ench_known_effect_window | rect |  | 1 | 150 | 325 | 330 | 300 |  |  |  |
| ench_background\ench_known_effect_window\ench_known_effect_pane | rect | 6 | 2 | 0 | 0 sub() |  |  |  | 8 |  |
| ench_background\ench_added_effect_text | text | 17 | 1 | 525 | ench_known_effect_text.y |  |  |  | 1 | strings()._addedeffects |
| ench_background\ench_added_effects_scroll_bar | image | 12 | 1 | 893 | ench_added_effect_window.y add(32) |  | ench_added_effect_window.height sub(64) |  | 20 |  |
| ench_background\ench_added_effect_window | rect |  | 1 | 510 | ench_known_effect_window.y | 370 | 300 |  |  |  |
| ench_background\ench_added_effect_window\ench_added_effect_pane | rect | 7 | 2 | 0 | 0 sub() | 330 | 300 |  | 8 |  |
| ench_background\ench_button_create | image | 14 | 1 | 270 | 650 |  |  |  |  |  |
| ench_background\ench_button_exit | image | 15 | 1 | 650 | ench_button_create.y |  |  |  |  |  |
| known_effect_template | template |  | 0 |  |  |  |  |  |  |  |
| known_effect_template\ench_effects_known | rect | 82 | 1 | 0 | me().listindex | 305 | ench_known_effect_window.height div() |  | 1 |  |
| known_effect_template\ench_effects_known\known_effect_icon | image |  | 2 | 5 | parent().height sub() div(2) | 32 | 32 |  | 1 | parent().user1 |
| known_effect_template\ench_effects_known\ench_known_effect_text | text |  | 2 | 50 | parent().height sub() div(2) |  |  |  | 1 | parent().user2 |
| added_effect_template | template |  | 0 |  |  |  |  |  |  |  |
| added_effect_template\ench_effects_added | rect | 83 | 1 | 20 | me().listindex | 350 | 70 |  | 1 |  |
| added_effect_template\ench_effects_added\ench_added_effect_icon | image |  | 2 | 5 | parent().height sub() div(2) | 32 | 32 |  | 1 | parent().user1 |
| added_effect_template\ench_effects_added\ench_added_effect_text | text |  | 2 | 50 | parent().height sub() div(2) | 310 |  |  | 1 | parent().user2 |

#### EffectSettingMenu (`enchantmentsetting_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| effset_focus_box | rect | 1 | 0 |  |  |  |  | false |  |  |
| effset_background | rect |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) |  |  |  | 1 |  |
| effset_background\effset_icon | image | 2 | 1 | parent().width sub() sub() div(2) | 20 | 64 | 64 |  | 3 |  |
| effset_background\effset_name | text | 3 | 1 | effset_icon.x add() | effset_icon.y add(2) |  |  |  | 3 | strings()._effectname |
| effset_background\effset_items_layout | rect |  | 1 | 40 | effset_icon.y add() add(30) | 720 | me()._item_height add() |  | 3 |  |
| effset_background\effset_items_layout\effset_attribute_layout | rect | 31 | 2 | 0 | 0 | parent().width | parent()._item_height | true | 3 |  |
| effset_background\effset_items_layout\effset_attribute_layout\effset_attribute_floating | image |  | 3 | -10 | 0 | parent().width sub(10) | 64 | parent().mouseover | 1 | Menus\Dialog\dialog_selection_full.dds |
| effset_background\effset_items_layout\effset_attribute_layout\effset_attribute_floating\effset_attribute_floating_end | image |  | 4 | parent().width add(8) sub() | 0 | 104 | 64 |  | 2 | Menus\Dialog\dialog_selection_cut.dds |
| effset_background\effset_items_layout\effset_attribute_layout\effset_attribute_button | text |  | 3 | 495 | parent().height sub() div(2) |  |  |  | 3 | parent().user0 |
| effset_background\effset_items_layout\effset_attribute_layout\effset_attribute_label | text |  | 3 | 0 | parent().height sub() div(2) |  |  |  | 3 | strings()._attribute |
| effset_background\effset_items_layout\effset_skill_layout | rect | 32 | 2 | 0 | parent()._item_height add() | parent().width | parent()._item_height | true | 3 |  |
| effset_background\effset_items_layout\effset_skill_layout\effset_skill_floating | image |  | 3 | -10 | 0 | parent().width sub(10) | 64 | parent().mouseover | 1 | Menus\Dialog\dialog_selection_full.dds |
| effset_background\effset_items_layout\effset_skill_layout\effset_skill_floating\effset_skill_floating_end | image |  | 4 | parent().width add(8) sub() | 0 | 104 | 64 |  | 2 | Menus\Dialog\dialog_selection_cut.dds |
| effset_background\effset_items_layout\effset_skill_layout\effset_skill_button | text |  | 3 | 495 | parent().height sub() div(2) |  |  |  | 3 | parent().user0 |
| effset_background\effset_items_layout\effset_skill_layout\effset_skill_label | text |  | 3 | 0 | parent().height sub() div(2) |  |  |  | 3 | strings()._skill |
| effset_background\effset_items_layout\effset_range_layout | rect | 33 | 2 | 0 | parent()._item_height add() | parent().width | parent()._item_height | true | 3 |  |
| effset_background\effset_items_layout\effset_range_layout\effset_dummy | rect | 39 | 3 |  |  |  |  |  |  |  |
| effset_background\effset_items_layout\effset_range_layout\effset_range_floating | image |  | 3 | -10 | 0 | parent().width sub(10) | 64 | parent().mouseover | 1 | Menus\Dialog\dialog_selection_full.dds |
| effset_background\effset_items_layout\effset_range_layout\effset_range_floating\effset_range_floating_end | image |  | 4 | parent().width add(8) sub() | 0 | 104 | 64 |  | 2 | Menus\Dialog\dialog_selection_cut.dds |
| effset_background\effset_items_layout\effset_range_layout\effset_range_left | image |  | 3 | effset_magnitude_scroll.x sub(50) | parent().height sub() div(2) | 121 | 36 | xbox | 3 | \Menus\Shared\shared_arrow_left.dds |
| effset_background\effset_items_layout\effset_range_layout\effset_range_button | text |  | 3 | 495 | parent().height sub() div(2) |  |  |  | 3 | parent().user0 |
| effset_background\effset_items_layout\effset_range_layout\effset_range_right | image |  | 3 | effset_magnitude_scroll.x add() add(50) sub() | parent().height sub() div(2) | 121 | 36 | xbox | 3 | \Menus\Shared\shared_arrow_right.dds |
| effset_background\effset_items_layout\effset_range_layout\effset_range_label | text |  | 3 | 0 | parent().height sub() div(2) |  |  |  | 3 | strings()._range |
| effset_background\effset_items_layout\effset_magnitude_layout | rect | 34 | 2 | 0 | parent()._item_height add() | parent().width | parent()._item_height |  | 3 |  |
| effset_background\effset_items_layout\effset_magnitude_layout\effset_magnitude_floating | image |  | 3 | -10 | 0 | parent().width sub(10) | 64 | parent().mouseover add() | 1 | Menus\Dialog\dialog_selection_full.dds |
| effset_background\effset_items_layout\effset_magnitude_layout\effset_magnitude_floating\effset_magnitude_floating_end | image |  | 4 | parent().width add(8) sub() | 0 | 104 | 64 |  | 2 | Menus\Dialog\dialog_selection_cut.dds |
| effset_background\effset_items_layout\effset_magnitude_layout\effset_magnitude_scroll | image | 14 | 3 | 350 | parent().height sub() div(2) | 300 |  | parent().visible | 3 |  |
| effset_background\effset_items_layout\effset_magnitude_layout\effset_magnitude_number | text |  | 3 | effset_magnitude_scroll.x sub() sub(70) | parent().height sub() div(2) |  |  |  | 3 | effset_magnitude_scroll.user7 |
| effset_background\effset_items_layout\effset_magnitude_layout\effset_level_number | text |  | 3 | effset_magnitude_scroll.x sub() sub(70) | parent().height sub() div(2) |  |  |  | 3 | parent().user3 |
| effset_background\effset_items_layout\effset_magnitude_layout\effset_lock_level | text |  | 3 | 495 | parent().height sub() div(2) |  |  | parent().user0 | 3 | parent().user1 |
| effset_background\effset_items_layout\effset_magnitude_layout\effset_magnitude_label | text |  | 3 | 0 | parent().height sub() div(2) |  |  |  | 3 | parent().user2 |
| effset_background\effset_items_layout\effset_area_layout | rect | 36 | 2 | 0 | parent()._item_height add() | parent().width | parent()._item_height | effset_area_scroll.visible | 3 |  |
| effset_background\effset_items_layout\effset_area_layout\effset_area_floating | image |  | 3 | -10 | 0 | parent().width sub(10) | 64 | parent().mouseover add() | 1 | Menus\Dialog\dialog_selection_full.dds |
| effset_background\effset_items_layout\effset_area_layout\effset_area_floating\effset_area_floating_end | image |  | 4 | parent().width add(8) sub() | 0 | 104 | 64 |  | 2 | Menus\Dialog\dialog_selection_cut.dds |
| effset_background\effset_items_layout\effset_area_layout\effset_area_scroll | image | 16 | 3 | 350 | parent().height sub() div(2) | 300 |  |  | 3 |  |
| effset_background\effset_items_layout\effset_area_layout\effset_area_number | text |  | 3 | effset_magnitude_scroll.x sub() sub(70) | parent().height sub() div(2) |  |  |  | 3 | parent().user0 |
| effset_background\effset_items_layout\effset_area_layout\effset_area_label | text |  | 3 | 0 | parent().height sub() div(2) |  |  |  | 3 | strings()._area |
| effset_background\effset_items_layout\effset_duration_layout | rect | 38 | 2 | 0 | parent()._item_height add() | parent().width | parent()._item_height | effset_duration_scroll.visible | 3 |  |
| effset_background\effset_items_layout\effset_duration_layout\effset_duration_floating | image |  | 3 | -10 | 0 | parent().width sub(10) | 64 | parent().mouseover add() | 1 | Menus\Dialog\dialog_selection_full.dds |
| effset_background\effset_items_layout\effset_duration_layout\effset_duration_floating\effset_duration_floating_end | image |  | 4 | parent().width add(8) sub() | 0 | 104 | 64 |  | 2 | Menus\Dialog\dialog_selection_cut.dds |
| effset_background\effset_items_layout\effset_duration_layout\effset_duration_scroll | image | 18 | 3 | 350 | parent().height sub() div(2) | 300 |  |  | 3 |  |
| effset_background\effset_items_layout\effset_duration_layout\effset_duration_number | text |  | 3 | effset_duration_scroll.x sub() sub(70) | parent().height sub() div(2) |  |  |  | 3 | effset_duration_scroll.user7 |
| effset_background\effset_items_layout\effset_duration_layout\effset_duration_label | text |  | 3 | 0 | parent().height sub() div(2) |  |  |  | 3 | strings()._duration |
| effset_background\effset_costs_layout | rect |  | 1 | 0 | effset_button_layout.y sub() sub(20) | parent().width | effset_casting_cost_icon.height |  | 3 |  |
| effset_background\effset_costs_layout\effset_casting_cost_icon | image |  | 2 | 50 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| effset_background\effset_costs_layout\effset_casting_cost_icon\effset_casting_cost_text | text |  | 3 | effset_casting_cost_icon.width add(10) | 2 |  |  |  |  | EffectSettingMenu.user1 |
| effset_background\effset_costs_layout\effset_uses_icon | image |  | 2 | 255 | 0 | 32 | 32 | EffectSettingMenu.user3 |  | Menus\Shared\all_small_icons.dds |
| effset_background\effset_costs_layout\effset_uses_icon\effset_uses_text | text |  | 3 | effset_uses_icon.width add(10) | 2 |  |  |  |  | EffectSettingMenu.user3 |
| effset_background\effset_costs_layout\effset_gold_cost_icon | image |  | 2 | 80 add(360) | 0 | 32 | 32 |  | 3 | Menus\Shared\all_small_icons.dds |
| effset_background\effset_costs_layout\effset_gold_cost_icon\effset_gold_cost_arrow | image |  | 3 | 23 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| effset_background\effset_costs_layout\effset_gold_cost_icon\effset_gold_cost_text | text |  | 3 | 55 | 2 |  |  |  |  | EffectSettingMenu.user2 |
| effset_background\effset_costs_layout\effset_player_gold_icon | image |  | 2 | effset_player_gold_text.x sub() sub(42) | effset_gold_cost_text.y | 32 | 32 |  | 3 | Menus\Shared\all_small_icons.dds |
| effset_background\effset_costs_layout\effset_player_gold_text | text |  | 2 | parent().width sub(50) | 2 |  |  |  |  | EffectSettingMenu.user9 |
| effset_background\effset_button_layout | rect |  | 1 | parent().width sub() sub() div(2) | parent().height sub() sub(20) |  | child(effset_button_ok).height max() max() |  | 3 |  |
| effset_background\effset_button_layout\effset_button_ok | image | 21 | 2 | 0 | 0 |  |  |  |  |  |
| effset_background\effset_button_layout\effset_button_delete | image | 22 | 2 | effset_button_ok.width add(20) | 0 |  |  |  |  |  |
| effset_background\effset_button_layout\effset_button_cancel | image | 23 | 2 | effset_button_delete.width add(20) add() | 0 |  |  |  |  |  |

#### AlchemyMenu (`alchemy.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| inv_FocusBox | rect | 13 | 0 |  |  |  |  | false |  |  |
| alchemy_background | image |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) | 1150 | 840 |  | 1 | Menus\Alchemy\alchemy.dds |
| alchemy_background\name_background | rect | 2 | 1 | 210 | 152 | 736 | 40 |  | 1 |  |
| alchemy_background\name_background\name_text | text | 3 | 2 | 8 | parent().height sub() div(2) |  |  |  | 1 |  |
| alchemy_background\mortar_icon | image | 4 | 1 | 348 | 221 | 64 | 64 |  | 1 | Shared\shared_empty.dds |
| alchemy_background\alembic_icon | image | 5 | 1 | retort_icon.x add() add(66) | mortar_icon.y | 64 | 64 | false | 1 | Menus\Shared\shared_empty.dds |
| alchemy_background\calcinator_icon | image | 6 | 1 | alembic_icon.x add() add(66) | mortar_icon.y | 64 | 64 | false | 1 | Menus\Shared\shared_empty.dds |
| alchemy_background\retort_icon | image | 7 | 1 | mortar_icon.x add() add(66) | mortar_icon.y | 64 | 64 | false | 1 | Menus\Shared\shared_empty.dds |
| alchemy_background\ingredient_label | text |  | 1 | ingredient_one.x | 312 |  |  |  | 1 | strings()._ingredients |
| alchemy_background\ingredient_one | rect | 8 | 1 | 210 | 350 | 380 | 64 |  | 1 | strings()._ingredientone |
| alchemy_background\ingredient_one\ingredient_one_icon | image | 18 | 2 | 7 | 0 | 64 | 64 | false | 1 |  |
| alchemy_background\ingredient_one\ingredient_one_icon\ingredient_one_stack_count | text |  | 3 | 72 | 46 |  |  |  | 1 | parent().user0 |
| alchemy_background\ingredient_one\ingredient_one_text | text |  | 2 | 85 | parent().height sub() div(2) |  |  |  | 1 | parent().user0 |
| alchemy_background\ingredient_two | rect | 9 | 1 | ingredient_one.x | ingredient_one.y add() add() | ingredient_one.width | ingredient_one.height |  | 1 | strings()._ingredienttwo |
| alchemy_background\ingredient_two\ingredient_two_icon | image | 19 | 2 | ingredient_one_icon.x | ingredient_one_icon.y | ingredient_one_icon.width | ingredient_one_icon.height | false | 1 |  |
| alchemy_background\ingredient_two\ingredient_two_icon\ingredient_two_stack_count | text |  | 3 | 72 | 46 |  |  |  | 1 | parent().user0 |
| alchemy_background\ingredient_two\ingredient_two_text | text |  | 2 | ingredient_one_text.x | parent().height sub() div(2) |  |  |  | 1 | parent().user0 |
| alchemy_background\ingredient_three | rect | 10 | 1 | ingredient_one.x | ingredient_two.y add() add() | ingredient_one.width | ingredient_one.height |  | 1 | strings()._ingredientthree |
| alchemy_background\ingredient_three\ingredient_three_icon | image | 20 | 2 | ingredient_one_icon.x | ingredient_one_icon.y | ingredient_one_icon.width | ingredient_one_icon.height | false | 1 |  |
| alchemy_background\ingredient_three\ingredient_three_icon\ingredient_three_stack_count | text |  | 3 | 72 | 46 |  |  |  | 1 | parent().user0 |
| alchemy_background\ingredient_three\ingredient_three_text | text |  | 2 | ingredient_one_text.x | parent().height sub() div(2) |  |  |  | 1 | parent().user0 |
| alchemy_background\ingredient_four | rect | 11 | 1 | ingredient_one.x | ingredient_three.y add() add() | ingredient_one.width | ingredient_one.height |  | 1 | strings()._ingredientfour |
| alchemy_background\ingredient_four\ingredient_four_icon | image | 21 | 2 | ingredient_one_icon.x | ingredient_one_icon.y | ingredient_one_icon.width | ingredient_one_icon.height | false | 1 |  |
| alchemy_background\ingredient_four\ingredient_four_icon\ingredient_four_stack_count | text |  | 3 | 72 | 46 |  |  |  | 1 | parent().user0 |
| alchemy_background\ingredient_four\ingredient_four_text | text |  | 2 | ingredient_one_text.x | parent().height sub() div(2) |  |  |  | 1 | parent().user0 |
| alchemy_background\effects_label | text |  | 1 | effect_list.x | 312 |  |  |  | 1 | strings()._effects |
| alchemy_background\effect_list_scroll_bar | image | 16 | 1 | effect_list.x add() | effect_list.y add(32) |  | effect_list.height sub(64) |  | 20 |  |
| alchemy_background\effect_list | rect | 12 | 1 | 620 | ingredient_one.y | 308 | ingredient_one.height add() |  | 8 |  |
| alchemy_background\alchemy_button_create | image | 14 | 1 | parent().width sub() div(2) sub(190) | parent().height |  |  |  | 3 |  |
| alchemy_background\alchemy_button_exit | image | 15 | 1 | parent().width sub() div(2) add(200) | alchemy_button_create.y |  |  |  | 3 |  |
| effect_template | template |  | 0 |  |  |  |  |  |  |  |
| effect_template\Effects | rect |  | 1 | 0 | me().user0 sub() | effect_list.width | 60 | me().y | 1 |  |
| effect_template\Effects\effect_icon | image |  | 2 | 5 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| effect_template\Effects\effect_text | text |  | 2 | 50 | parent().height sub() div(2) |  |  |  |  | parent().user3 |

#### SigilStoneMenu (`sigilstone.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| sigil_focus_box | rect | 8 | 0 |  |  |  |  | false |  |  |
| sigil_background | image | 1 | 0 | screen().width sub() div(2) | screen().height sub() div(2) | 1064 | 812 |  | 1 | Menus\Enchanting\enchanting.dds |
| sigil_background\sigil_name_background | rect | 24 | 1 | 190 | 130 | 660 | 50 |  | 1 |  |
| sigil_background\sigil_name_background\sigil_name_text | text | 2 | 2 | 30 | parent().height sub() div(2) |  |  |  | 1 | strings()._enchanteditem |
| sigil_background\sigil_effect_icon | image | 3 | 1 | 550 | 90 | 32 | 32 | false | 1 |  |
| sigil_background\sigil_soul_cost_icon | image |  | 1 | 240 | 90 | 32 | 32 | SigilStoneMenu.user0 | 1 | Menus\Shared\all_small_icons.dds |
| sigil_background\sigil_soul_cost_text | text |  | 1 | sigil_soul_cost_icon.x add() add(15) | sigil_soul_cost_icon.y |  |  | SigilStoneMenu.user0 | 1 | SigilStoneMenu.user0 |
| sigil_background\sigil_constant_text | text |  | 1 | sigil_soul_cost_text.x | sigil_soul_cost_icon.y |  |  | SigilStoneMenu.user0 | 1 | strings()._constant_effect |
| sigil_background\sigil_uses_icon | image |  | 1 | 400 | 90 | 32 | 32 | SigilStoneMenu.user1 | 1 | Menus\Shared\all_small_icons.dds |
| sigil_background\sigil_uses_text | text |  | 1 | sigil_uses_icon.x add() add(15) | sigil_uses_icon.y |  |  | sigil_uses_icon.visible | 1 | SigilStoneMenu.user1 |
| sigil_background\sigil_item_enchant_rect | rect | 20 | 1 | 153 | 205 | 325 | 70 |  | 8 |  |
| sigil_background\sigil_item_enchant_rect\sigil_item_icon | image | 25 | 2 | 0 | parent().height sub() div(2) | 64 | 64 | false |  |  |
| sigil_background\sigil_item_enchant_rect\sigil_item_text | text |  | 2 | 75 | 37 sub(2) |  |  |  |  | parent().user0 |
| sigil_background\sigil_stone_rect | rect | 22 | 1 | 515 | 203 | 390 | 70 |  | 8 |  |
| sigil_background\sigil_stone_rect\soulgem_icon | image | 26 | 2 | 2 | parent().height sub() div(2) | 64 | 64 | true |  |  |
| sigil_background\sigil_stone_rect\sigil_stone_text | text |  | 2 | soulgem_icon.x add(5) | 37 sub(2) |  |  |  |  | parent().user0 |
| sigil_background\sigil_known_effect_text | text | 16 | 1 | 150 | 295 |  |  |  | 1 | strings()._sigilstoneeffects |
| sigil_background\sigil_known_effect_list_scroll_bar | image | 9 | 1 | 460 | sigil_known_effect_window.y add(32) |  | sigil_known_effect_window.height sub(64) |  | 20 |  |
| sigil_background\sigil_known_effect_window | rect |  | 1 | 140 | 325 | 330 | 300 |  |  |  |
| sigil_background\sigil_known_effect_window\sigil_known_effect_list | rect | 6 | 2 | 0 | 0 sub() |  |  |  | 8 |  |
| sigil_background\sigil_known_effect_list_label | text | 17 | 1 | 525 | sigil_known_effect_text.y |  |  |  | 1 | strings()._effectsapplied |
| sigil_background\sigil_added_effect_list_scroll_bar | rect | 12 | 1 | 893 | sigil_added_effect_window.y add(32) |  | sigil_added_effect_window.height sub(64) |  | 20 |  |
| sigil_background\sigil_added_effect_window | rect |  | 1 | 510 | sigil_known_effect_window.y | 370 | 300 |  |  |  |
| sigil_background\sigil_added_effect_window\sigil_added_effect_list | rect | 7 | 2 | 0 | 0 sub() | 330 | 300 |  | 8 |  |
| sigil_background\sigil_button_create | image | 14 | 1 | 290 | 665 |  |  |  | 5 |  |
| sigil_background\sigil_button_exit | image | 15 | 1 | 630 | sigil_button_create.y |  |  |  | 5 |  |
| known_effect_template | template |  | 0 |  |  |  |  |  |  |  |
| known_effect_template\sigil_known_effect | rect | 82 | 1 | 10 | me().listindex | 305 | sigil_known_effect_window.height div() |  | 1 |  |
| known_effect_template\sigil_known_effect\sigil_known_effect_icon | image |  | 2 | 5 | parent().height sub() div(2) | 32 | 32 |  | 1 | parent().user1 |
| known_effect_template\sigil_known_effect\sigil_known_effect_text | text |  | 2 | 50 | parent().height sub() div(2) |  |  |  | 1 | parent().user2 |
| added_effect_template | template |  | 0 |  |  |  |  |  |  |  |
| added_effect_template\sigil_added_effect | rect | 83 | 1 | 20 | me().listindex | 350 | 70 |  | 1 |  |
| added_effect_template\sigil_added_effect\sigil_added_effect_icon | image |  | 2 | 5 | parent().height sub() div(2) | 32 | 32 |  | 1 | parent().user1 |
| added_effect_template\sigil_added_effect\sigil_known_effect_text | text |  | 2 | 50 | parent().height sub() div(2) | 310 |  |  | 1 | parent().user2 |

#### PersuasionMenu (`persuasion_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| Gradient_25 | nif | 16 | 0 | Gradient_image.x | Gradient_image.y |  |  | true |  | Persuasion\New Persuasion\25.nif |
| Gradient_50 | nif | 17 | 0 | Gradient_image.x | Gradient_image.y |  |  | true |  | Persuasion\New Persuasion\50.nif |
| Gradient_75 | nif | 18 | 0 | Gradient_image.x | Gradient_image.y |  |  | true |  | Persuasion\New Persuasion\75.nif |
| Gradient_100 | nif | 19 | 0 | Gradient_image.x | Gradient_image.y |  |  | true |  | Persuasion\New Persuasion\100.nif |
| Dimmer_1 | nif | 20 | 0 | Gradient_image.x | Gradient_image.y |  |  | true |  | Persuasion\New Persuasion\New_dimer.nif |
| Dimmer_2 | nif | 21 | 0 | Gradient_image.x | Gradient_image.y |  |  | true |  | Persuasion\New Persuasion\New_dimer.nif |
| Dimmer_3 | nif | 22 | 0 | Gradient_image.x | Gradient_image.y |  |  | true |  | Persuasion\New Persuasion\New_dimer.nif |
| Dimmer_4 | nif | 23 | 0 | Gradient_image.x | Gradient_image.y |  |  | true |  | Persuasion\New Persuasion\New_dimer.nif |
| Gradient_image | nif | 1 | 0 | screen().x add(2) sub(125) | screen().y add(2) sub(50) |  |  | true |  | Persuasion\New Persuasion\New_frme_glass_pop_selector.nif |
| persuasion_disposition_text | text | 10 | 0 | Gradient_image.x add(295) | Gradient_image.y add(160) |  |  |  | 20 | 100 |
| persuasion_no_play_text | text | 27 | 0 | persuasion_maxaward_words.x | persuasion_maxaward_words.y |  |  | true |  | strings()._cannotpersuade |
| persuasion_maxaward_words | text |  | 0 | Gradient_image.x add(120) | Gradient_image.y add(470) |  |  |  |  | strings()._maxpersuasion |
| persuasion_maxaward_text | text | 15 | 0 | persuasion_maxaward_words.x add(2) add() add(10) | persuasion_maxaward_words.y |  |  |  | 20 | 100 |
| persuasion_bribe_words | text | 5 | 0 | persuasion_maxaward_words.x | persuasion_maxaward_text.y add(10,persuasion_no_play_text.alpha sub(1)) |  |  |  |  | strings()._bribe |
| persuasion_bribe_colon | text |  | 0 | persuasion_bribe_words.x add() | persuasion_bribe_words.y |  |  |  |  | : |
| persuasion_bribe_amount | text |  | 0 | persuasion_bribe_colon.x add(15) | persuasion_bribe_words.y |  |  |  |  | persuasion_bribe_words.user0 |
| persuasion_bribe_septims | text |  | 0 | persuasion_bribe_amount.x add(0) | persuasion_bribe_words.y |  |  |  |  | strings()._septimsfor |
| persuasion_bribe_disposition_amount | text |  | 0 | persuasion_bribe_septims.x add(15) | persuasion_bribe_words.y |  |  |  |  | persuasion_bribe_words.user1 |
| persuasion_bribe_disposition_words | text |  | 0 | persuasion_bribe_disposition_amount.x add(15) | persuasion_bribe_disposition_amount.y |  |  |  |  | strings()._dispositionbonus |
| persuasion_NPC_name | text | 28 | 0 | screen().width sub(2) sub() sub() | screen().height sub(2) sub() sub() |  |  |  |  |  |
| persuasion_bribe_button | image | 8 | 0 | Gradient_image.x add(112) | Gradient_image.y add(370) |  |  |  |  |  |
| persuasion_rotate_button | image | 24 | 0 | persuasion_bribe_button.x add(200) | persuasion_bribe_button.y |  |  |  |  |  |
| persuasion_start_button | image | 26 | 0 | persuasion_bribe_button.x | persuasion_bribe_button.y add(50) |  |  |  |  |  |
| persuasion_exit_button | image | 9 | 0 | persuasion_rotate_button.x | persuasion_bribe_button.y add(50) |  |  |  |  |  |
| persuasion_reaction_text | text | 11 | 0 | screen().cropx add() | screen().cropy add() |  |  |  | 1 |  |

### 32.3 キャラクター生成系メニュー

#### BirthSignMenu (`birthsign_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| inv_FocusBox | button | 38 | 0 |  |  |  |  | false |  |  |
| BirthSign_background | image | 1 | 0 | screen().width sub() div(2) | screen().height sub() div(2) | 1037 | 818 |  | 1 | Menus\Level_up\level_up_background.dds |
| BirthSign_background\apprentice_Text | text | 4 | 1 | 30 | 30 |  |  |  | 5 | The Apprentice |
| BirthSign_background\BirthSign_Picture | image | 2 | 1 | 350 | 100 | 600 | 700 |  | 10 | Menus\\Menus\BirthSign\load_image_apprentice.dds |
| BirthSign_background\Birth_Text | text | 3 | 1 | 350 | BirthSign_Picture.y add(100) |  |  |  | 5 | BirthSign Description |
| BirthSign_background\done_button | image | 17 | 1 | parent().width sub() div(2) add(400) | parent().width sub() div(2) add(320) | 177 | 43 |  | 31 | Menus\Container\cont_button_long_off.dds |
| BirthSign_background\done_button\Done_button_on | image |  | 2 | 0 | 0 | 176 | 51 |  | 2 | Menus\Container\cont_button_long_on.dds |
| BirthSign_background\done_button\Done_button_text | text |  | 2 | parent().width sub() div(2) sub(2) | 3 |  |  |  | 4 | parent().string |

#### ClassMenu (`class_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| class_background | rect |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) |  |  |  | 1 |  |
| class_background\class_information_text | text |  | 1 | parent().width div(2) | 18 |  |  |  | 3 | strings()._selectclass |
| class_background\class_list_scroll_bar | image | 2 | 1 | 260 | class_list_window.y add() |  | class_list_window.height sub() sub() |  | 20 |  |
| class_background\class_list_window | rect |  | 1 | 10 | parent().height sub() add() div(2) | 250 | 600 |  |  |  |
| class_background\class_list_window\class_list_pane | rect | 1 | 2 | 0 | 0 sub() | parent().width | 10 |  | 8 |  |
| class_background\class_picture | image |  | 1 | class_list_window.x add() add(55) | parent().height sub() div(2) | 368 | 507 |  | 10 | ClassMenu.user21 |
| class_background\class_data_layout | rect |  | 1 | parent().width sub(30) | class_list_window.y |  |  |  | 5 |  |
| class_background\class_data_layout\class_special_label | text |  | 2 | 0 | 16 |  |  |  |  | strings()._specialization |
| class_background\class_data_layout\class_special_text | text |  | 2 | 0 | class_special_label.y add() |  |  |  | 2 | ClassMenu.user8 |
| class_background\class_data_layout\class_attribute_label_1 | text |  | 2 | 0 | class_special_text.y add() add() |  |  |  |  | strings()._favored |
| class_background\class_data_layout\class_attribute_label_2 | text |  | 2 | 0 | class_attribute_label_1.y add() sub(8) |  |  |  |  | strings()._attributes |
| class_background\class_data_layout\class_attribute_1_text | text |  | 2 | 0 | class_attribute_label_2.y add() |  |  |  | 2 | ClassMenu.user9 |
| class_background\class_data_layout\class_attribute_2_text | text |  | 2 | 0 | class_attribute_1_text.y add() add() |  |  |  | 2 | ClassMenu.user10 |
| class_background\class_data_layout\class_major_skills_label | text |  | 2 | 0 | class_attribute_2_text.y add() add() |  |  |  |  | strings()._majorskills |
| class_background\class_data_layout\class_major_skills_1_text | text |  | 2 | 0 | class_major_skills_label.y add() |  |  |  | 2 | ClassMenu.user1 |
| class_background\class_data_layout\class_major_skills_2_text | text |  | 2 | 0 | class_major_skills_1_text.y add() add() |  |  |  | 2 | ClassMenu.user2 |
| class_background\class_data_layout\class_major_skills_3_text | text |  | 2 | 0 | class_major_skills_2_text.y add() add() |  |  |  | 2 | ClassMenu.user3 |
| class_background\class_data_layout\class_major_skills_4_text | text |  | 2 | 0 | class_major_skills_3_text.y add() add() |  |  |  | 2 | ClassMenu.user4 |
| class_background\class_data_layout\class_major_skills_5_text | text |  | 2 | 0 | class_major_skills_4_text.y add() add() |  |  |  | 2 | ClassMenu.user5 |
| class_background\class_data_layout\class_major_skills_6_text | text |  | 2 | 0 | class_major_skills_5_text.y add() add() |  |  |  | 2 | ClassMenu.user6 |
| class_background\class_data_layout\class_major_skills_7_text | text |  | 2 | 0 | class_major_skills_6_text.y add() add() |  |  |  | 2 | ClassMenu.user7 |
| class_background\class_button_create | image | 5 | 1 | class_button_done.x sub() sub(20) sub(40) | class_button_done.y |  |  |  | 5 |  |
| class_background\class_button_done | image | 4 | 1 | parent().width sub() sub(20) add(40) | parent().height sub() sub(20) |  |  |  | 5 |  |
| class_template | template |  | 0 |  |  |  |  |  |  |  |
| class_template\class_template | rect | 99 | 1 | 0 | me().listindex | parent().width | 50 |  | 1 |  |
| class_template\class_template\class_template_name | text |  | 2 | 10 | parent().height sub() div(2) |  |  |  | 8 | parent().user1 |
| class_template\class_template\class_selected | image |  | 2 | 7 | -3 | sibling(class_template_name).width max(85) add(8) | 54 | parent().user2 | 5 mul() add(1) | Menus\Inventory\inv_equiped_marker_1.dds |
| class_template\class_template\class_mouseover_marker | image |  | 2 | 5 | -2 | sibling(class_template_name).width max(85) | 64 |  | 3 | Menus\dialog\dialog_selection_full.dds |
| class_template\class_template\class_mouseover_marker_2 | image |  | 2 | sibling(class_template_name).width max(85) add(24) sub() | -2 | 104 | 64 |  | 4 | dialog\dialog_selection_cut.dds |

#### RaceSexMenu (`race_sex_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| race_background | rect | generic | 0 | 70 | screen().height sub() div(2) |  |  |  | 1 |  |
| race_background\race_player_grab | rect | 2 | 1 | 650 | 0 | 800 | 1000 |  | 1 |  |
| race_background\race_name | text | 10 | 1 | parent().width div(2) | 20 |  |  |  | 5 |  |
| race_background\race_name_marker | image |  | 1 | parent().width sub() div(2) | 10 | sibling(race_name).width add(120) max(85) | 64 |  | 1 | Menus\dialog\dialog_selection_full.dds |
| race_background\race_name_marker\race_name_marker_2 | image |  | 2 | parent().width sub() add(10) | 0 | 104 | 64 |  | 1 | dialog\dialog_selection_cut.dds |
| race_background\race_name_left | image |  | 1 | race_name.x sub(2) sub(20) sub() | 31 | 35 | 17 |  | 5 | Menus\Stats\stat_title_left.dds |
| race_background\race_name_right | image |  | 1 | race_name.width div(2) add() add(20) | 31 | 35 | 17 |  | 5 | Menus\Stats\stat_title_right.dds |
| race_background\race_name_separator | image |  | 1 | 75 | 75 | 400 | 3 |  | 3 | Menus\Stats\stat_border_horizontal_1.dds |
| race_background\race_window | rect | 1 | 1 | 30 | 85 | 500 | 558 |  | 8 |  |
| race_background\race_window\race_scroll_bar | image | 20 | 2 | parent().width sub(20) | 25 |  | parent().height sub(50) |  | 20 |  |
| race_background\race_button_done | image | 90 | 1 | parent().width sub() sub(30) | parent().height sub() sub(20) |  |  |  | 5 |  |
| race_template_pane | template |  | 0 |  |  |  |  |  |  |  |
| race_template_pane\race_pane | rect | 100 | 1 | 0 | 0 sub(93) | parent().width sub(1,40) |  | me().user0 | 2 |  |
| race_template_button | template |  | 0 |  |  |  |  |  |  |  |
| race_template_button\race_template_button_layout | rect | 101 | 1 | 0 | me().listindex mul() | parent().width | 93 |  | 2 |  |
| race_template_button\race_template_button_layout\race_template_button_label | text |  | 2 | 0 | 0 |  |  |  | 2 | parent().user2 |
| race_template_button\race_template_button_layout\race_template_button_text | text |  | 2 | parent().width div(2) | 25 |  |  |  | 4 | parent().user6 |
| race_template_button\race_template_button_layout\race_template_button_marker | image |  | 2 | parent().width sub() div(2) | 15 | sibling(race_template_button_text).width add(30) max(85) | 64 |  | 1 | Menus\dialog\dialog_selection_full.dds |
| race_template_button\race_template_button_layout\race_template_button_marker\race_template_button_marker_2 | image |  | 3 | parent().width sub() add(10) | 0 | 104 | 64 |  | 1 | dialog\dialog_selection_cut.dds |
| race_template_toggle | template |  | 0 |  |  |  |  |  |  |  |
| race_template_toggle\race_template_toggle | rect | 102 | 1 | 0 | me().listindex mul(93) | parent().width | 93 |  |  |  |
| race_template_toggle\race_template_toggle\race_template_toggle_label | text |  | 2 | 0 | 0 |  |  |  | 2 | parent().user2 |
| race_template_toggle\race_template_toggle\race_template_toggle_left | image | generic | 2 | 0 | 35 | 124 | 36 |  | 4 | \Menus\Shared\shared_arrow_left.dds |
| race_template_toggle\race_template_toggle\race_template_toggle_value | text |  | 2 | parent().width div(2) | parent().height sub() div(2) add(5) |  |  |  | 5 | parent().user6 |
| race_template_toggle\race_template_toggle\race_template_toggle_right | image | generic | 2 | parent().width sub() | 35 | 121 | 36 |  | 4 | \Menus\Shared\shared_arrow_right.dds |
| race_template_toggle\race_template_toggle\race_template_toggle_marker | image |  | 2 | -10 | 25 | parent().width | 64 |  | 1 | Menus\dialog\dialog_selection_full.dds |
| race_template_toggle\race_template_toggle\race_template_toggle_marker_2 | image |  | 2 | parent().width add(15) sub() | 25 | 104 | 64 |  | 2 | dialog\dialog_selection_cut.dds |
| race_template_slider | template |  | 0 |  |  |  |  |  |  |  |
| race_template_slider\race_template_slider | rect | 103 | 1 | 0 | me().listindex mul(93) | parent().width | 93 |  |  |  |
| race_template_slider\race_template_slider\race_template_slider_label | text |  | 2 | 0 | 0 |  |  |  | 3 | parent().user2 |
| race_template_slider\race_template_slider\race_template_slider_bar | image | generic | 2 | child(horizontal_scroll_left).width | 45 | parent().width sub() sub() |  |  | 6 |  |
| race_template_slider\race_template_slider\race_template_slider_marker | image |  | 2 | -10 | 25 | parent().width add(10) | 64 |  | 4 | Menus\dialog\dialog_selection_full.dds |
| race_template_slider\race_template_slider\race_template_slider_marker_2 | image |  | 2 | parent().width add(15) sub() | 25 | 104 | 64 |  | 5 | dialog\dialog_selection_cut.dds |
| race_template_text | template |  | 0 |  |  |  |  |  |  |  |
| race_template_text\race_template_text | text | 104 | 1 | 0 | me().listindex mul(93) add(20) |  |  |  | 2 | me().user6 |

#### SkillsMenu (`skills_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| skills_background | rect |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) |  |  |  | 1 |  |
| skills_background\skills_information_text | text |  | 1 | parent().width div(2) | 10 |  |  | SkillsMenu.user4 | 3 | SkillsMenu.user5 |
| skills_background\skills_list_scroll_bar | image | 2 | 1 | skills_list_window.x add() add(10) | skills_list_window.y add(32) |  | skills_list_window.height sub(50) | skills_list_pane.childcount | 20 |  |
| skills_background\skills_list_window | rect |  | 1 | 10 | 75 | 270 | 550 |  |  |  |
| skills_background\skills_list_window\skills_list_pane | rect | 1 | 2 | 0 | 0 sub() | parent().width | 10 |  | 8 |  |
| skills_background\skills_picture | image |  | 1 | 484 add(436) add(350) add(350) | 120 add(141) add(20) add(40) | 305 add(256) add(368) add(512) | 437 add(256) add(507) add(512) |  | 10 | SkillsMenu.user2 |
| skills_background\skill_text | text |  | 1 | skills_picture.width sub() div(2) add() sub(30) | 500 add(420) add(500) add(470) |  |  |  | 5 | SkillsMenu.user1 |
| skills_background\skills_xbutton_done_back | rect | 6 | 1 | -1000 | -1000 |  |  | xbox |  |  |
| skills_background\skills_xbutton_continue | rect | 7 | 1 | -1000 | -1000 |  |  | xbox |  |  |
| skills_background\skills_button_back | image | 5 | 1 | skills_button_done.x sub() sub(10) | parent().height sub() sub(20) |  |  |  | 5 |  |
| skills_background\skills_button_done | image | 4 | 1 | parent().width sub() sub(10) | parent().height sub() sub(20) |  |  |  | 5 |  |
| skills_background\skills_button_b_icon | image |  | 1 | 498 add(688) | skills_button_back.y | 64 | 64 | xbox | 5 | Menus\Icons\icon_xbox_b_large.dds |
| skills_background\skills_back_text | text |  | 1 | skills_button_b_icon.x add() | skills_button_b_icon.y add(2) |  |  | xbox | 5 | strings()._back |
| skills_background\skills_done_text | text |  | 1 | skills_button_b_icon.x add() | skills_button_b_icon.y add(2) |  |  | xbox | 5 | strings()._done |
| skills_background\skills_button_x_icon | image |  | 1 | 664 | skills_button_done.y | 64 | 64 | xbox | 5 | Menus\Icons\icon_xbox_x_large.dds |
| skills_background\skills_continue_text | text |  | 1 | skills_button_x_icon.x add() | skills_button_x_icon.y add(2) |  |  | xbox | 5 | strings()._continue |
| skills_template | template |  | 0 |  |  |  |  |  |  |  |
| skills_template\skills_template | rect | 99 | 1 | 0 | me().listindex | parent().width | 55 |  | 1 |  |
| skills_template\skills_template\skills_template_name | text |  | 2 | 10 | parent().height sub() div(2) |  |  |  | 8 | parent().user1 |
| skills_template\skills_template\skills_selected | image |  | 2 | 7 | -3 | sibling(skills_template_name).width max(85) add(8) | 54 | parent().user3 | 5 mul() add(1) | Menus\Inventory\inv_equiped_marker_1.dds |
| skills_template\skills_template\skills_mouseover_marker | image |  | 2 | 5 | -2 | sibling(skills_template_name).width max(85) | 64 |  | 3 | Menus\dialog\dialog_selection_full.dds |
| skills_template\skills_template\skills_mouseover_marker_2 | image |  | 2 | sibling(skills_template_name).width max(85) add(24) sub() | -2 | 104 | 64 |  | 4 | dialog\dialog_selection_cut.dds |

### 32.4 HUD / 主要 in-game 系メニュー

#### HUDMainMenu (`hud_main_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| player_grab_zone | rect | 91 | 0 | 0 | 0 | screen().width | screen().height |  |  |  |
| magic_icons | rect | 16 | 0 | screen().width sub() sub(24) | 0 add() add(18) |  |  |  |  |  |
| icon_template | template |  | 0 |  |  |  |  |  |  |  |
| icon_template\effect_icon | image |  | 1 | magic_icons.x sub() sub() | magic_icons.y add(me().user0 div()) | magic_icons._icon_width | magic_icons._icon_height |  |  |  |
| icon_template\effect_icon\icon_timer | nif | 17 | 2 | 30 | 0 |  |  | parent().alpha | 1 | Enemy Health Bar\Health_Bar01.NIF |
| hudmain_region | text |  | 0 | hudmain_background.x add() | hudmain_background.y sub() |  |  |  |  | HUDMainMenu.user8 |
| hudmain_background | image | 1 | 0 | screen().cropx add() sub(60) max() add(67) | screen().height sub() sub() sub() | 620 | 70 |  | 55 | Menus\HUD\hud_back.dds |
| hudmain_background\hudmain_frame | image | 8 | 1 | -70 | -5 | 761 | 90 | HUDMainMenu.user3 | 18 | Menus\HUD\hud_frame.dds |
| hudmain_background\hudmain_frame\hudmain_frame_left | image |  | 2 | 22 | 26 | 42 | 35 | xenon | 1 | Menus\HUD\hud_xbox_lt.dds |
| hudmain_background\hudmain_frame\hudmain_frame_right | image |  | 2 | parent().width sub() sub(25) | 26 | 45 | 35 | xenon | 1 | Menus\HUD\hud_xbox_rt.dds |
| hudmain_background\hudmain_statusbars | rect |  | 1 | 0 | 12 |  |  |  |  |  |
| hudmain_background\hudmain_statusbars\hudmain_health_empty | image |  | 2 | 0 | 0 | 189 | 16 |  | 1 | Menus\HUD\hud_ribbon_health_empty.dds |
| hudmain_background\hudmain_statusbars\hudmain_health_empty\hudmain_health_full | image |  | 3 | 11 | 2 | me().user0 max(0) min(1) mul(163) | 11 | me().user0 | 1 | Menus\HUD\hud_ribbon_health_full.dds |
| hudmain_background\hudmain_statusbars\hudmain_health_empty\hudmain_health_edge | image |  | 3 | hudmain_health_full.x add() | 0 | 12 | 14 | true | 2 | Menus\Shared\ribbon_slider.dds |
| hudmain_background\hudmain_statusbars\hudmain_magic_empty | image |  | 2 | 0 | 18 | 189 | 16 |  | 1 | Menus\HUD\hud_ribbon_magic_empty.dds |
| hudmain_background\hudmain_statusbars\hudmain_magic_empty\hudmain_magic_full | image |  | 3 | 11 | 1 | me().user0 max(0) min(1) mul(163) | 11 | me().user0 | 1 | Menus\HUD\hud_ribbon_magic_full.dds |
| hudmain_background\hudmain_statusbars\hudmain_magic_empty\hudmain_magic_edge | image |  | 3 | hudmain_magic_full.x add() | -1 | 12 | 14 | true | 2 | Menus\Shared\ribbon_slider.dds |
| hudmain_background\hudmain_statusbars\hudmain_fatigue_empty | image |  | 2 | 0 | 36 | 189 | 16 |  | 1 | Menus\HUD\hud_ribbon_fatigue_empty.dds |
| hudmain_background\hudmain_statusbars\hudmain_fatigue_empty\hudmain_fatigue_full | image |  | 3 | 11 | 1 | me().user0 max(0) min(1) mul(163) | 11 | me().user0 | 1 | Menus\HUD\hud_ribbon_fatigue_full.dds |
| hudmain_background\hudmain_statusbars\hudmain_fatigue_empty\hudmain_fatigue_edge | image |  | 3 | hudmain_fatigue_full.x add() | 0 | 12 | 14 | true | 2 | Menus\Shared\ribbon_slider.dds |
| hudmain_background\hudmain_statusbars\hudmain_bars_cover | rect |  | 2 | 0 | -15 | 199 | 80 |  | 5 |  |
| hudmain_background\hudmain_Weapon_Icon | image | 5 | 1 | hudmain_health_empty.width add(40) | 5 | 63 | 63 |  | 1 | Menus\Icons\icon_hud_default_weapon.dds |
| hudmain_background\hudmain_Weapon_Icon\hudmain_weapon_status | image |  | 2 | 0 | parent().y add() sub() | 64 sub(32) | 32 add(24) | parent().user0 | 1 | parent().user1 |
| hudmain_background\hudmain_Weapon_Icon\hudmain_weapon_ammo | text |  | 2 | 65 | 44 |  |  | parent().user3 | 3 | parent().user3 |
| hudmain_background\hudmain_Weapon_Icon\hudmain_weapon_ammo_shadow | text |  | 2 | 67 | 46 |  |  | sibling(hudmain_weapon_ammo).visible | 2 | parent().user3 |
| hudmain_background\hudmain_Weapon_Icon\hudmain_weapon_cover | rect | 10 | 2 | -4 | -8 | 72 | 80 |  | 5 |  |
| hudmain_background\hudmain_Magic_Icon | image | 6 | 1 | hudmain_Weapon_Icon.x add() add(32) | 5 | 63 | 63 |  | 1 | Menus\Icons\icon_hud_default_magic.dds |
| hudmain_background\hudmain_Magic_Icon\hudmain_magic_cover | rect | 11 | 2 | -4 | -8 | 72 | 80 |  | 5 |  |
| hudmain_background\hudmain_compass_layout | rect |  | 1 | hudmain_Magic_Icon.x add() add(20) add(1,20) | 5 | 213 | 87 |  |  |  |
| hudmain_background\hudmain_compass_layout\hudmain_compass_frame | image |  | 2 | -14 | -10 | 220 | 84 |  | hudmain_compass_heading.user1 add(5) | Menus\HUD\hud_compass_frame.dds |
| hudmain_background\hudmain_compass_layout\hudmain_compass_back | image |  | 2 | -5 | -2 | 200 | 68 |  | 0 | Menus\HUD\hud_back.dds |
| hudmain_background\hudmain_compass_layout\hudmain_compass_cover | rect | 12 | 2 | -13 | -8 | 217 | 80 |  | 25 |  |
| hudmain_background\hudmain_compass_layout\hudmain_compass_window | rect | 7 | 2 | 0 | 0 | 200 | 87 |  | 1 |  |
| hudmain_background\hudmain_compass_layout\hudmain_compass_window\hudmain_compass_heading | image | 14 | 3 | parent().user5 sub(2) mul(-1) | 1 | 2048 | 62 |  | 3 | Menus\HUD\hud_compass_face.dds |
| hudmain_background\hudmain_compass_layout\hudmain_compass_window\hudmain_compass_heading\hudmain_compass_icon | template |  | 4 |  |  |  |  |  |  |  |
| hudmain_background\hudmain_compass_layout\hudmain_compass_window\hudmain_compass_heading\hudmain_compass_icon\hudmain_compass_icon | image |  | 5 | me()._pos_raw add(768) add(768) min(6) max(4) sub(2) | 1 | 28 add(4) | 32 add(10) |  | 1 | me().user6 add(3) add(1) parent()._filename_ |
| hudmain_background\hudmain_Levelup_Icon | image | 18 | 1 | hudmain_compass_window.x add() add(424) | 6 | 63 | 63 | false | 1 | Menus\Icons\icon_level_up.dds |
| hudmain_background\hudmain_brackets | nif | 20 | 1 | -20 | -12 |  |  | HUDMainMenu.user3 | 37 | hud_brackets\A_B_C_D_seq.NIF |

#### HUDInfoMenu (`hud_info_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| hudinfo_action_icon | image | 11 | 0 | hudinfo_action_text.x sub() sub() | hudinfo_name.y sub() add(8) | 64 | 64 | HUDInfoMenu.user2 |  | Menus\Shared\all_xbox_buttons.dds |
| hudinfo_action_text | text |  | 0 | hudinfo_name.x | hudinfo_action_icon.y add(2) add(6) |  |  | HUDInfoMenu.user2 |  | parent().user0 |
| hudinfo_name | text | 1 | 0 | screen().width sub() sub() | hudinfo_dest.y sub() add(-12) add(20) |  |  |  |  |  |
| hudinfo_dest | text | 9 | 0 | screen().width sub() sub() | screen().height sub() sub() sub(1,me().height) |  |  | false |  |  |
| hudinfo_lock_icon | image |  | 0 | 0 sub() sub(4) sub() sub(15) add() | screen().height sub() sub() sub() | 32 | 32 | hudinfo_lock_text.visible |  | Menus\Shared\all_small_icons.dds |
| hudinfo_lock_icon\hudinfo_lock_text | text | 10 | 1 | parent().width add(4) | parent().height sub() div(2) add(6) |  |  | me().user1 |  |  |
| hudinfo_value_icon | image |  | 0 | 0 sub() sub(4) sub() sub(15) add() | screen().height sub() sub() sub() | 32 | 32 | hudinfo_value_text.visible |  | Menus\Shared\all_small_icons.dds |
| hudinfo_value_icon\hudinfo_value_text | text | 2 | 1 | parent().width add(4) | parent().height sub() div(2) add(6) |  |  | me().user1 |  |  |
| hudinfo_weight_icon | image |  | 0 | 0 sub() sub(4) sub() sub(15) add() | screen().height sub() sub() sub() | 32 | 32 | hudinfo_weight_text.visible |  | Menus\Shared\all_small_icons.dds |
| hudinfo_weight_icon\hudinfo_weight_text | text | 3 | 1 | parent().width add(4) | parent().height sub() div(2) add(6) |  |  | me().user1 |  |  |
| hudinfo_damage_icon | image |  | 0 | 0 sub() sub(4) sub() sub(15) add() | screen().height sub() sub() sub() | 32 | 32 | hudinfo_damage_text.visible |  | Menus\Shared\all_small_icons.dds |
| hudinfo_damage_icon\hudinfo_damage_text | text | 4 | 1 | parent().width add(4) | parent().height sub() div(2) add(6) |  |  | me().user1 |  |  |
| hudinfo_armor_icon | image |  | 0 | 0 sub() sub(4) sub() sub(15) add() | screen().height sub() sub() sub() | 32 | 32 | hudinfo_armor_text.visible |  | Menus\Shared\all_small_icons.dds |
| hudinfo_armor_icon\hudinfo_armor_text | text | 5 | 1 | parent().width add(4) | parent().height sub() div(2) add(6) |  |  | me().user1 |  |  |
| hudinfo_health_icon | image |  | 0 | 0 sub() sub(4) sub() sub(15) add() | screen().height sub() sub() sub() | 32 | 32 | hudinfo_health_text.visible |  | Menus\Shared\all_small_icons.dds |
| hudinfo_health_icon\hudinfo_health_text | text | 7 | 1 | parent().width add(4) | parent().height sub() div(2) add(6) |  |  | me().user1 |  |  |
| hudinfo_uses_icon | image |  | 0 | 0 sub() sub(4) sub() sub(15) add() | screen().height sub() sub() sub() | 32 | 32 | hudinfo_uses_text.visible |  | Menus\Shared\all_small_icons.dds |
| hudinfo_uses_icon\hudinfo_uses_text | text | 8 | 1 | parent().width add(4) | parent().height sub() div(2) add(6) |  |  | me().user1 |  |  |
| hudinfo_quality_icon | image |  | 0 | 0 sub() sub(4) sub() add(15) add() sub() sub() | screen().height sub() sub() sub() | 32 | 32 | hudinfo_quality_text.visible |  | Menus\Shared\all_small_icons.dds |
| hudinfo_quality_icon\hudinfo_quality_text | text | 6 | 1 | parent().width add(4) | parent().height sub() div(2) add(6) |  |  | me().user1 |  |  |

#### HUDReticle (`hud_reticle.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| hudreticle_reticle | rect | 1 | 0 |  |  |  |  |  |  |  |
| hudreticle_reticle\hudreticle_reticle_crosshair | image |  | 1 | -18 | -18 | 37 | 37 | parent().user5 |  | Menus\Misc\hud_reticle.dds |
| hudreticle_reticle\hudreticle_reticle_activate | image |  | 1 | -16 add(-16) | -16 add(-16) | 30 add(34) | 32 add(32) | parent().user5 |  | 1 add(1) me()._filename_ |
| hudreticle_enemy_health | nif | 2 | 0 | -1 | -20 |  |  | true |  | Enemy Health Bar\Health_Bar01.NIF |
| hudreticle_sneak | image | 3 | 0 | -30 | -25 | 64 | 64 | true |  | Menus\Icons\icon_small_eye.dds |

#### HUDSubtitleMenu (`hud_subtitle_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| hudsubtitle_text_layout | rect |  | 0 | 0 | 0 |  |  |  | 2 |  |
| hudsubtitle_text_layout\hudsubtitle_text | text | 1 | 1 | screen().width div(2) | screen().height sub(2) sub(115) sub() min() |  |  | false |  |  |
| hudsubtitle_text_layout\hudsubtitle_icon | image |  | 1 | screen().cropx mul(2) | screen().cropy mul(2) | 63 | 63 | hudsubtitle_notice.user2 |  | hudsubtitle_notice.user1 |
| hudsubtitle_text_layout\hudsubtitle_notice | text | 2 | 1 | hudsubtitle_icon.x add() add(8) | hudsubtitle_icon.y |  |  | false |  | strings()._dummynotice |

#### InventoryMenu (`inventory_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| inv_xbox_hints | rect |  | 0 | screen().width sub() sub() sub() | screen().height sub() sub() sub() sub() add(15) | 100 | 100 | xbox | 1 |  |
| inv_xbox_hints\inv_hint_equip | rect | 5 | 1 | 0 | 0 |  |  | InventoryMenu.user18 | 5 |  |
| inv_xbox_hints\inv_hint_drop | rect | 5 | 1 | 0 | me().height |  |  |  | 5 |  |
| inv_xbox_hints\inv_hint_quickkey | rect | 5 | 1 | 0 | inv_hint_drop.y add() |  |  |  | 5 |  |
| inv_xbox_hints\inv_hint_left_stick | rect | 5 | 1 | 0 | inv_hint_quickkey.y add() |  |  |  | 5 |  |
| inv_FocusBox | rect | 9 | 0 |  |  |  |  | false |  |  |
| inv_background | image | generic | 0 | screen().cropx add() sub(60) max() add(7) | screen().height sub() sub() sub() add(3) | 745 | 792 |  | 1 | Menus\Shared\shared_main_background_1.dds |
| inv_background\inv_background_2 | image |  | 1 | 700 | 0 | 54 | 792 |  | -15 | Menus\Shared\shared_main_background_2.dds |
| inv_background\inv_p1 | image |  | 1 | 23 | 542 | 791 | 176 | InventoryMenu.user0 | 2 | Menus\Shared\shared_01_tab.dds |
| inv_background\inv_p2 | image |  | 1 | 23 | 542 | 791 | 176 | InventoryMenu.user0 | 2 | Menus\Shared\shared_02_tab.dds |
| inv_background\inv_p3 | image |  | 1 | 23 | 542 | 791 | 176 | InventoryMenu.user0 | 2 | Menus\Shared\shared_03_tab.dds |
| inv_background\inv_p4 | image |  | 1 | 23 | 542 | 791 | 176 | InventoryMenu.user0 | 2 | Menus\Shared\shared_04_tab.dds |
| inv_background\inv_p5 | image |  | 1 | 23 | 542 | 791 | 176 | InventoryMenu.user0 | 2 | Menus\Shared\shared_05_tab.dds |
| inv_background\inv_border_top | image |  | 1 | 110 | 65 | 596 | 160 |  | 6 | Menus\Inventory\inv_border_top.dds |
| inv_background\inv_border_top\inv_border_middle | image |  | 2 | 0 | 157 | 576 | 249 |  |  | Menus\Inventory\inv_border_middle.dds |
| inv_background\inv_border_top\inv_border_bottom | image |  | 2 | -57 | 393 | 628 | 160 |  |  | Menus\Inventory\inv_border_bottom.dds |
| inv_background\inv_extra_data | rect |  | 1 | me().width sub() div(2) add(40) | 580 | 640 | 32 |  | 6 |  |
| inv_background\inv_extra_data\inv_encumberance_icon | image |  | 2 | 0 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_extra_data\inv_encumberance_text | text |  | 2 | 40 | inv_encumberance_icon.y add(2) |  |  |  |  | InventoryMenu.user6 |
| inv_background\inv_extra_data\inv_encumberance_slash | text |  | 2 | inv_encumberance_text.x add() add(1) | inv_encumberance_text.y |  |  |  |  | / |
| inv_background\inv_extra_data\inv_encumberance_max | text |  | 2 | inv_encumberance_slash.x add() add(1) | inv_encumberance_text.y |  |  |  |  | InventoryMenu.user7 |
| inv_background\inv_extra_data\inv_armor_icon | image |  | 2 | 210 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_extra_data\inv_armor_text | text |  | 2 | 250 | inv_armor_icon.y add(2) |  |  |  |  | InventoryMenu.user8 |
| inv_background\inv_extra_data\inv_money_icon | image |  | 2 | 420 | 0 | 32 | 32 |  | 1 | Menus\Shared\all_small_icons.dds |
| inv_background\inv_extra_data\inv_money_text | text |  | 2 | 460 | inv_money_icon.y add(2) |  |  |  |  | InventoryMenu.user9 |
| inv_background\inv_tabs | rect |  | 1 | 0 | 594 | 730 | 128 |  | 1 |  |
| inv_background\inv_tabs\inv_tabs_prev | rect | 7 | 2 | -1 | -1 | 1 | 1 |  |  |  |
| inv_background\inv_tabs\inv_tabs_next | rect | 8 | 2 | -1 | -1 | 1 | 1 |  |  |  |
| inv_background\inv_tabs\inv_tabs_p1 | rect | 1 | 2 | 28 | 37 | 135 | 85 |  | 7 |  |
| inv_background\inv_tabs\inv_tabs_p1\inv_tabs_p1_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| inv_background\inv_tabs\inv_tabs_p1\inv_tabs_p1_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| inv_background\inv_tabs\inv_tabs_p1\inv_tabs_p1_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| inv_background\inv_tabs\inv_tabs_p2 | rect | 2 | 2 | 165 | 37 | 135 | 85 |  | 7 |  |
| inv_background\inv_tabs\inv_tabs_p2\inv_tabs_p2_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| inv_background\inv_tabs\inv_tabs_p2\inv_tabs_p2_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| inv_background\inv_tabs\inv_tabs_p2\inv_tabs_p2_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| inv_background\inv_tabs\inv_tabs_p3 | rect | 3 | 2 | 304 | 37 | 134 | 85 |  | 7 |  |
| inv_background\inv_tabs\inv_tabs_p3\inv_tabs_p3_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| inv_background\inv_tabs\inv_tabs_p3\inv_tabs_p3_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| inv_background\inv_tabs\inv_tabs_p3\inv_tabs_p3_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| inv_background\inv_tabs\inv_tabs_p4 | rect | 4 | 2 | 443 | 37 | 135 | 85 |  | 7 |  |
| inv_background\inv_tabs\inv_tabs_p4\inv_tabs_p4_icon | image |  | 3 | 37 | 8 | 64 | 64 |  | -1 | Menus\Shared\all_tabs_icons.dds |
| inv_background\inv_tabs\inv_tabs_p4\inv_tabs_p4_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target | -3 | Menus\Shared\general_tab_selection_off.dds |
| inv_background\inv_tabs\inv_tabs_p4\inv_tabs_p4_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| inv_background\inv_tabs\inv_tabs_p5 | rect | 5 | 2 | 578 | 37 | 135 | 85 |  | 7 |  |
| inv_background\inv_tabs\inv_tabs_p5\inv_tabs_p5_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| inv_background\inv_tabs\inv_tabs_p5\inv_tabs_p5_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| inv_background\inv_tabs\inv_tabs_p5\inv_tabs_p5_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| inv_background\inv_headers_top | rect |  | 1 | 40 | -50 |  |  |  |  |  |
| inv_background\inv_headers_top\inv_p123_header_top | rect |  | 2 | 102 | 100 |  |  | InventoryMenu.user0 | 7 |  |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_left | image |  | 3 | inv_p123_header_text.x sub(2) sub(55) | inv_p123_header_text.y add(6) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_right | image |  | 3 | inv_p123_header_text.x add(2) add(20) | inv_p123_header_left.y | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_text | text | 14 | 3 | 130 | 5 |  |  |  |  | parent()._headernum parent()._header_ |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_img1 | image | 15 | 3 | 300 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_img2 | image | 16 | 3 | 375 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_img3a | image | 17 | 3 | 435 | 0 | 32 | 32 | parent()._headernum |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_img3b | image | 17 | 3 | 435 | 0 | 32 | 32 | parent()._headernum |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_img3c | image | 17 | 3 | 435 | 0 | 32 | 32 | parent()._headernum |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_headers_top\inv_p123_header_top\inv_p123_header_img4 | image | 18 | 3 | 495 | 0 | 32 | 32 | parent()._headernum |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_headers_top\inv_p4p5_header_top | rect | 13 | 2 | 102 | 100 |  |  | InventoryMenu.user0 | 7 |  |
| inv_background\inv_headers_top\inv_p4p5_header_top\inv_p4p5_header_left | image |  | 3 | inv_p4p5_header_text.x sub(2) sub(55) | inv_p4p5_header_text.y add(6) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_headers_top\inv_p4p5_header_top\inv_p4p5_header_right | image |  | 3 | inv_p4p5_header_text.x add(2) add(20) | inv_p4p5_header_left.y | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_headers_top\inv_p4p5_header_top\inv_p4p5_header_text | text | 14 | 3 | 130 | 5 |  |  |  |  | parent()._headernum parent()._header_ |
| inv_background\inv_headers_top\inv_p4p5_header_top\inv_p4p5_header_img1 | image | 15 | 3 | 300 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_headers_top\inv_p4p5_header_top\inv_p4p5_header_img2 | image | 16 | 3 | 375 | 0 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_headers_top\inv_p4p5_header_top\inv_p4p5_header_img3 | image | 17 | 3 | 435 | 0 | 32 | 32 | parent()._headernum |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_scroll_bar | image | 11 | 1 | 690 | inv_window.y |  | inv_window.height |  | 12 |  |
| inv_background\inv_window | rect |  | 1 | 40 | 90 | 645 | 486 |  | 10 |  |
| inv_background\inv_window\inv_pane | rect |  | 2 | 0 | inv_scroll_bar.user7 mul(-81) add(-8) |  |  |  |  |  |
| inv_background\inv_window\inv_pane\inv_weapon_header | rect |  | 3 | 102 | InventoryMenu.user1 |  |  | InventoryMenu.user1 | 3 |  |
| inv_background\inv_window\inv_pane\inv_weapon_header\inv_weapon_header_left | image |  | 4 | inv_weapon_header_text.x sub(2) sub(55) | inv_weapon_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_weapon_header\inv_weapon_header_right | image |  | 4 | inv_weapon_header_text.width div(2) add() add(20) | inv_weapon_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_weapon_header\inv_weapon_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._weapons |
| inv_background\inv_window\inv_pane\inv_weapon_header\inv_weapon_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_weapon_header\inv_weapon_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_weapon_header\inv_weapon_header_img | image |  | 4 | 435 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_weapon_header\inv_weapon_header_img | image |  | 4 | 495 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_apparel_header | rect |  | 3 | 102 | InventoryMenu.user2 |  |  | InventoryMenu.user2 | 3 |  |
| inv_background\inv_window\inv_pane\inv_apparel_header\inv_apparel_header_left | image |  | 4 | inv_apparel_header_text.x sub(2) sub(55) | inv_apparel_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_apparel_header\inv_apparel_header_right | image |  | 4 | inv_apparel_header_text.width div(2) add() add(20) | inv_apparel_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_apparel_header\inv_apparel_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._apparel |
| inv_background\inv_window\inv_pane\inv_apparel_header\inv_apparel_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_apparel_header\inv_apparel_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_apparel_header\inv_apparel_header_img | image |  | 4 | 435 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_apparel_header\inv_apparel_header_img | image |  | 4 | 495 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_apparatus_header | rect |  | 3 | 102 | InventoryMenu.user3 |  |  | InventoryMenu.user3 | 3 |  |
| inv_background\inv_window\inv_pane\inv_apparatus_header\inv_apparatus_header_left | image |  | 4 | inv_apparatus_header_text.x sub(2) sub(55) | inv_apparatus_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_apparatus_header\inv_apparatus_header_right | image |  | 4 | inv_apparatus_header_text.width div(2) add() add(20) | inv_apparatus_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_apparatus_header\inv_apparatus_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._apparatuses |
| inv_background\inv_window\inv_pane\inv_apparatus_header\inv_apparatus_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_apparatus_header\inv_apparatus_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_apparatus_header\inv_apparatus_header_img | image |  | 4 | 435 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_potions_header | rect |  | 3 | 102 | InventoryMenu.user4 add() |  |  | InventoryMenu.user0 | 3 |  |
| inv_background\inv_window\inv_pane\inv_potions_header\inv_potions_header_left | image |  | 4 | inv_potions_header_text.x sub(2) sub(55) | inv_potions_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_potions_header\inv_potions_header_right | image |  | 4 | inv_potions_header_text.width div(2) add() add(20) | inv_potions_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_potions_header\inv_potions_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._potions |
| inv_background\inv_window\inv_pane\inv_potions_header\inv_potions_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_potions_header\inv_potions_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_ingr_header | rect |  | 3 | 102 | InventoryMenu.user13 add() |  |  | InventoryMenu.user0 | 3 |  |
| inv_background\inv_window\inv_pane\inv_ingr_header\inv_ingr_header_left | image |  | 4 | inv_ingr_header_text.x sub(2) sub(55) | inv_ingr_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_ingr_header\inv_ingr_header_right | image |  | 4 | inv_ingr_header_text.width div(2) add() add(20) | inv_ingr_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_ingr_header\inv_ingr_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._ingredients |
| inv_background\inv_window\inv_pane\inv_ingr_header\inv_ingr_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_ingr_header\inv_ingr_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_book_header | rect |  | 3 | 102 | InventoryMenu.user14 |  |  | InventoryMenu.user14 | 3 |  |
| inv_background\inv_window\inv_pane\inv_book_header\inv_book_header_left | image |  | 4 | inv_book_header_text.x sub(2) sub(55) | inv_book_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_book_header\inv_book_header_right | image |  | 4 | inv_book_header_text.width div(2) add() add(20) | inv_book_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_book_header\inv_book_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._books |
| inv_background\inv_window\inv_pane\inv_book_header\inv_book_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_book_header\inv_book_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_keys_header | rect |  | 3 | 102 | InventoryMenu.user15 add() |  |  | InventoryMenu.user0 | 3 |  |
| inv_background\inv_window\inv_pane\inv_keys_header\inv_keys_header_left | image |  | 4 | inv_keys_header_text.x sub(2) sub(55) | inv_keys_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_keys_header\inv_keys_header_right | image |  | 4 | inv_keys_header_text.width div(2) add() add(20) | inv_keys_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_keys_header\inv_keys_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._keys |
| inv_background\inv_window\inv_pane\inv_keys_header\inv_keys_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_keys_header\inv_keys_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_stones_header | rect |  | 3 | 102 | InventoryMenu.user16 add() |  |  | InventoryMenu.user0 | 3 |  |
| inv_background\inv_window\inv_pane\inv_stones_header\inv_stones_header_left | image |  | 4 | inv_stones_header_text.x sub(2) sub(55) | inv_stones_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_stones_header\inv_stones_header_right | image |  | 4 | inv_stones_header_text.width div(2) add() add(20) | inv_stones_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_stones_header\inv_stones_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._stones |
| inv_background\inv_window\inv_pane\inv_stones_header\inv_stones_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_stones_header\inv_stones_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_misc_header | rect |  | 3 | 102 | InventoryMenu.user17 add() |  |  | InventoryMenu.user0 | 3 |  |
| inv_background\inv_window\inv_pane\inv_misc_header\inv_misc_header_left | image |  | 4 | inv_misc_header_text.x sub(2) sub(55) | inv_misc_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| inv_background\inv_window\inv_pane\inv_misc_header\inv_misc_header_right | image |  | 4 | inv_misc_header_text.width div(2) add() add(20) | inv_misc_header_text.y add(5) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| inv_background\inv_window\inv_pane\inv_misc_header\inv_misc_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._misc |
| inv_background\inv_window\inv_pane\inv_misc_header\inv_misc_header_img | image |  | 4 | 300 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_misc_header\inv_misc_header_img | image |  | 4 | 375 | 30 | 32 | 32 |  |  | Menus\Shared\all_small_icons.dds |
| inv_background\inv_window\inv_pane\inv_list_contents | rect | 10 | 3 |  |  |  |  |  |  |  |
| inv_background\inv_list_mouse_blocker | rect | generic | 1 | inv_window.x | inv_window.y add(475) | 650 | 50 |  | 50 |  |
| inv_item_template | template |  | 0 |  |  |  |  |  |  |  |
| inv_item_template\inv_item | rect |  | 1 | 0 | me().listindex | 650 | 81 | me.user8 | 1 |  |
| inv_item_template\inv_item\inv_equiped_marker | image |  | 2 | 7 | 7 | 635 | 64 | parent().user10 | 2 | Menus\Inventory\inv_equiped_marker_1.dds |
| inv_item_template\inv_item\inv_item_icon | image |  | 2 | 5 | 7 | 64 | 64 |  | 3 | parent().user6 |
| inv_item_template\inv_item\inv_item_count | text |  | 2 | 70 | 56 |  |  |  | 5 | parent().user7 |
| inv_item_template\inv_item\inv_item_status | image |  | 2 | inv_item_icon.x | inv_item_icon.y add() sub() | 64 sub(32) | 32 add(25) | parent().user12 | inv_item_icon.depth add(1) | parent().user13 |
| inv_item_template\inv_item\inv_item_name | text |  | 2 | 80 | parent().height sub() div(2) |  |  |  | 3 | parent().user1 |
| inv_item_template\inv_item\inv_item_cost | text |  | 2 | 418 | parent().height sub() div(2) |  |  |  | 3 | parent().user2 |
| inv_item_template\inv_item\inv_item_weight | text |  | 2 | 491 | parent().height sub() div(2) |  |  |  | 3 | parent().user3 |
| inv_item_template\inv_item\inv_item_damage | text |  | 2 | 551 | parent().height sub() div(2) |  |  |  | 3 | parent().user4 |
| inv_item_template\inv_item\inv_item_health | text |  | 2 | 612 | parent().height sub() div(2) |  |  |  | 3 | parent().user5 |

#### MagicMenu (`magic_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| magic_xbox_hints | rect |  | 0 | screen().width sub() sub() sub() | screen().height sub() sub() sub() sub() add(15) | 100 | 100 | xbox | 1 |  |
| magic_xbox_hints\magic_hint_equip | rect | 5 | 1 | 0 | 0 |  |  |  | 5 |  |
| magic_xbox_hints\magic_hint_quickkey | rect | 5 | 1 | 0 | me().height |  |  |  | 5 |  |
| magic_xbox_hints\magic_hint_left_stick | rect | 5 | 1 | 0 | me().height mul(2) |  |  |  | 5 |  |
| magic_FocusBox | rect | 9 | 0 |  |  |  |  | false |  |  |
| magic_background | image | generic | 0 | screen().cropx add() sub(60) max() add(7) | screen().height sub() sub() sub() add(3) | 745 | 792 |  | 1 | Menus\Shared\shared_main_background_1.dds |
| magic_background\magic_background_2 | image |  | 1 | 700 | 0 | 54 | 792 |  | -15 | Menus\Shared\shared_main_background_2.dds |
| magic_background\magic_p1 | image |  | 1 | 23 | 542 | 791 | 176 | MagicMenu.user0 | 4 | Menus\Shared\shared_01_tab.dds |
| magic_background\magic_p2 | image |  | 1 | 23 | 542 | 791 | 176 | MagicMenu.user0 | 4 | Menus\Shared\shared_02_tab.dds |
| magic_background\magic_p3 | image |  | 1 | 23 | 542 | 791 | 176 | MagicMenu.user0 | 4 | Menus\Shared\shared_03_tab.dds |
| magic_background\magic_p4 | image |  | 1 | 23 | 542 | 791 | 176 | MagicMenu.user0 | 4 | Menus\Shared\shared_04_tab.dds |
| magic_background\magic_p5 | image |  | 1 | 23 | 542 | 791 | 176 | MagicMenu.user0 | 4 | Menus\Shared\shared_05_tab.dds |
| magic_background\magic_misc_elements | rect |  | 1 | 110 | 65 | 596 | 160 |  | 6 |  |
| magic_background\magic_misc_elements\magic_line_top | image |  | 2 | -50 | 20 | 636 | 8 |  | 1 | Menus\Shared\shared_border_horizontal_1.dds |
| magic_background\magic_misc_elements\magic_line_bottom | image |  | 2 | -50 | 500 | 630 | 8 |  | 1 | Menus\Shared\shared_border_horizontal_2.dds |
| magic_background\magic_misc_elements\magic_line_left | image |  | 2 | 2 | 8 | 8 | 512 |  | 1 | Menus\Shared\shared_border_vertical_2.dds |
| magic_background\magic_misc_elements\magic_line_center | image |  | 2 | 480 | 8 | 8 | 512 |  | 1 | Menus\Shared\shared_border_vertical_1.dds |
| magic_background\magic_misc_elements\magic_line_right | image |  | 2 | 568 | 8 | 8 | 512 |  | 1 | Menus\Shared\shared_border_vertical_1.dds |
| magic_background\magic_misc_elements\magic_cost_icon | image | 14 | 2 | 514 | -20 | 32 | 32 | MagicMenu.user0 |  | Menus\Shared\all_small_icons.dds |
| magic_background\magic_misc_elements\magic_magnitude_icon | image |  | 2 | 514 | -20 | 32 | 32 | MagicMenu.user0 |  | Menus\Shared\all_small_icons.dds |
| magic_background\magic_effectivness | text |  | 1 | 370 | parent().height sub(213) |  |  |  | 28 | MagicMenu.user6 |
| magic_background\magic_tabs | image |  | 1 | 0 | 594 | 730 | 128 |  | 1 | Menus\Shared\shared_page_tabs.dds |
| magic_background\magic_tabs\magic_tabs_prev | rect | 7 | 2 | -1 | -1 | 1 | 1 |  |  |  |
| magic_background\magic_tabs\magic_tabs_next | rect | 8 | 2 | -1 | -1 | 1 | 1 |  |  |  |
| magic_background\magic_tabs\magic_tabs_p1 | rect | 1 | 2 | 28 | 37 | 135 | 85 |  | 7 |  |
| magic_background\magic_tabs\magic_tabs_p1\magic_tabs_p1_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| magic_background\magic_tabs\magic_tabs_p1\magic_tabs_p1_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| magic_background\magic_tabs\magic_tabs_p1\magic_tabs_p1_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| magic_background\magic_tabs\magic_tabs_p2 | rect | 2 | 2 | 165 | 37 | 135 | 85 |  | 7 |  |
| magic_background\magic_tabs\magic_tabs_p2\magic_tabs_p2_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| magic_background\magic_tabs\magic_tabs_p2\magic_tabs_p2_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| magic_background\magic_tabs\magic_tabs_p2\magic_tabs_p2_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| magic_background\magic_tabs\magic_tabs_p3 | rect | 3 | 2 | 304 | 37 | 135 | 85 |  | 7 |  |
| magic_background\magic_tabs\magic_tabs_p3\magic_tabs_p3_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| magic_background\magic_tabs\magic_tabs_p3\magic_tabs_p3_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| magic_background\magic_tabs\magic_tabs_p3\magic_tabs_p3_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| magic_background\magic_tabs\magic_tabs_p4 | rect | 4 | 2 | 443 | 37 | 135 | 85 |  | 7 |  |
| magic_background\magic_tabs\magic_tabs_p4\magic_tabs_p4_icon | image |  | 3 | 37 | 8 | 64 | 64 |  | -1 | Menus\Shared\all_tabs_icons.dds |
| magic_background\magic_tabs\magic_tabs_p4\magic_tabs_p4_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target | -3 | Menus\Shared\general_tab_selection_off.dds |
| magic_background\magic_tabs\magic_tabs_p4\magic_tabs_p4_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| magic_background\magic_tabs\magic_tabs_p5 | rect | 5 | 2 | 578 | 37 | 135 | 85 |  | 7 |  |
| magic_background\magic_tabs\magic_tabs_p5\magic_tabs_p5_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| magic_background\magic_tabs\magic_tabs_p5\magic_tabs_p5_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| magic_background\magic_tabs\magic_tabs_p5\magic_tabs_p5_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| magic_background\magic_scroll_bar | image | 11 | 1 | 690 | magic_window.y |  | magic_window.height |  | 12 |  |
| magic_background\magic_headers_top | rect |  | 1 | 145 | 45 |  |  |  | 7 |  |
| magic_background\magic_headers_top\magic_p1234_header_top | text | 13 | 2 | 130 | 5 |  |  | MagicMenu.user0 | 7 | parent()._headernum parent()._header_ |
| magic_background\magic_headers_top\magic_active_header_top | text |  | 2 | 130 | 5 |  |  | MagicMenu.user0 | 7 | strings()._activeeffects |
| magic_background\magic_headers_top\magic_header_left | image |  | 2 | magic_p1234_header_top.x sub(2) sub() sub(20) | magic_p1234_header_top.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| magic_background\magic_headers_top\magic_header_right | image |  | 2 | magic_p1234_header_top.x add(2) add(20) | magic_header_left.y | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| magic_background\magic_window | rect |  | 1 | 40 | 90 | 645 | 479 |  | 10 |  |
| magic_background\magic_window\magic_pane | rect |  | 2 | 0 | magic_scroll_bar.user7 mul(-81) add(-8) |  |  |  |  |  |
| magic_background\magic_window\magic_pane\magic_greater_header | rect |  | 3 | 102 | MagicMenu.user1 |  |  | MagicMenu.user1 | 3 |  |
| magic_background\magic_window\magic_pane\magic_greater_header\magic_greater_header_left | image |  | 4 | magic_greater_header_text.x sub(2) sub(55) | magic_greater_header_text.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| magic_background\magic_window\magic_pane\magic_greater_header\magic_greater_header_left_right | image |  | 4 | magic_greater_header_text.x add(2) add(20) | magic_greater_header_text.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| magic_background\magic_window\magic_pane\magic_greater_header\magic_greater_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._greaterpower |
| magic_background\magic_window\magic_pane\magic_lesser_header | rect |  | 3 | 102 | MagicMenu.user2 |  |  | MagicMenu.user2 | 3 |  |
| magic_background\magic_window\magic_pane\magic_lesser_header\magic_lesser_header_left | image |  | 4 | magic_lesser_header_text.x sub(2) sub(55) | magic_lesser_header_text.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| magic_background\magic_window\magic_pane\magic_lesser_header\magic_lesser_header_left_right | image |  | 4 | magic_lesser_header_text.x add(2) add(20) | magic_lesser_header_text.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| magic_background\magic_window\magic_pane\magic_lesser_header\magic_lesser_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._lesserpower |
| magic_background\magic_window\magic_pane\magic_spells_header | rect |  | 3 | 102 | MagicMenu.user3 |  |  | MagicMenu.user3 | 3 |  |
| magic_background\magic_window\magic_pane\magic_spells_header\magic_spells_header_left | image |  | 4 | magic_spells_header_text.x sub(2) sub(55) | magic_spells_header_text.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| magic_background\magic_window\magic_pane\magic_spells_header\magic_spells_header_left_right | image |  | 4 | magic_spells_header_text.x add(2) add(20) | magic_spells_header_text.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| magic_background\magic_window\magic_pane\magic_spells_header\magic_spells_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._spells |
| magic_background\magic_window\magic_pane\magic_scrolls_header | rect |  | 3 | 102 | MagicMenu.user4 |  |  | MagicMenu.user4 | 3 |  |
| magic_background\magic_window\magic_pane\magic_scrolls_header\magic_scrolls_header_left | image |  | 4 | magic_scrolls_header_text.x sub(2) sub(55) | magic_scrolls_header_text.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| magic_background\magic_window\magic_pane\magic_scrolls_header\magic_scrolls_header_left_right | image |  | 4 | magic_scrolls_header_text.x add(2) add(20) | magic_scrolls_header_text.y add(7) | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| magic_background\magic_window\magic_pane\magic_scrolls_header\magic_scrolls_header_text | text |  | 4 | 130 | 35 |  |  |  |  | strings()._scrolls |
| magic_background\magic_window\magic_pane\magic_list_contents | rect | 10 | 3 |  |  |  |  |  |  |  |
| magic_item_template | template |  | 0 |  |  |  |  |  |  |  |
| magic_item_template\magic_item | rect |  | 1 | 0 | me().listindex | 650 | 81 | me.user8 | 1 |  |
| magic_item_template\magic_item\magic_equiped_marker | image |  | 2 | 7 | 7 | 635 | 64 | parent().user10 | 2 | Menus\Inventory\inv_equiped_marker_1.dds |
| magic_item_template\magic_item\magic_item_icon | image |  | 2 | 5 | 7 | 64 | 64 |  | 3 | parent().user6 |
| magic_item_template\magic_item\magic_item_name | text |  | 2 | 80 | parent().height sub() div(2) |  |  |  | 3 | parent().user1 |
| magic_item_template\magic_item\magic_item_magnitude | text |  | 2 | 496 | parent().height sub() div(2) |  |  |  | 3 | parent().user3 |
| magic_item_template\magic_item\magic_item_duration | text |  | 2 | 556 | parent().height sub() div(2) |  |  |  | 3 | parent().user4 |
| magic_item_template\magic_item\magic_item_cost | text |  | 2 | 600 | parent().height sub() div(2) |  |  |  | 3 | parent().user5 |

#### MagicPopupMenu (`magic_popup_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| magicpop_background | image | 1 | 0 | parent().user1 sub() | 999999 add() min() | magicpop_effect_1_text.width max() max() max() max() max() max() max() max() add(100) min(430) | magicpop_effect_1.visible add() add() add() add() add() add() add() sub(8) mul() add(25) add() |  | parent().user3 sub(10) | Menus\Magic\magic_popup_background.dds |
| magicpop_background\magicpop_border_ULcorner | image |  | 1 | 0 | 0 | 10 | 10 |  | 1 | Menus\Magic\magic_popup_border_corner.dds |
| magicpop_background\magicpop_border_top | image |  | 1 | magicpop_border_ULcorner.x add() | magicpop_border_ULcorner.y | magicpop_border_URcorner.x sub() sub() | 11 |  | 1 | Menus\Magic\magic_popup_border_edge_horizontal.dds |
| magicpop_background\magicpop_border_URcorner | image |  | 1 | parent().width sub() add(2) | 0 | magicpop_border_ULcorner.width | magicpop_border_ULcorner.height |  | 1 | Menus\Magic\magic_popup_border_corner.dds |
| magicpop_background\magicpop_border_left | image |  | 1 | magicpop_border_ULcorner.x | magicpop_border_ULcorner.y add() | 11 | magicpop_border_LLcorner.y sub() sub() |  | 1 | Menus\Magic\magic_popup_border_edge_vertical.dds |
| magicpop_background\magicpop_border_LLcorner | image |  | 1 | 0 | parent().height sub() add(2) | 10 | 10 |  | 1 | Menus\Magic\magic_popup_border_corner.dds |
| magicpop_background\magicpop_border_bottom | image |  | 1 | magicpop_border_LLcorner.x add() | magicpop_border_LLcorner.y | magicpop_border_LRcorner.x sub() sub() | 11 |  | 1 | Menus\Magic\magic_popup_border_edge_horizontal.dds |
| magicpop_background\magicpop_border_LRcorner | image |  | 1 | parent().width sub() add(2) | parent().height sub() add(2) | magicpop_border_ULcorner.width | magicpop_border_ULcorner.height |  | 1 | Menus\Magic\magic_popup_border_corner.dds |
| magicpop_background\magicpop_border_right | image |  | 1 | magicpop_border_URcorner.x | magicpop_border_URcorner.y add() | 11 | magicpop_border_LRcorner.y sub() sub() |  | 1 | Menus\Magic\magic_popup_border_edge_vertical.dds |
| magicpop_background\magicpop_background_bottom | rect | 21 | 1 | 0 | parent().height sub() | parent().width | magicpop_requires_text.y add() add(16) | false | 1 |  |
| magicpop_background\magicpop_background_bottom\magicpop_divider | image |  | 2 | parent().width sub() div(2) | 0 sub(2) | 320 | 16 |  | 1 | Menus\Magic\magic_popup_divider.dds |
| magicpop_background\magicpop_background_bottom\magicpop_requires_text | text |  | 2 | parent().width sub() div(2) | magicpop_divider.y add() add(8) |  |  |  | 1 | parent().string |
| magicpop_background\magicpop_contents | rect |  | 1 | 0 |  |  |  |  | 1 |  |
| magicpop_background\magicpop_contents\magicpop_effect_1 | rect | 11 | 2 | 15 | 15 add(2) | magicpop_background.width sub(40) | MagicPopupMenu._item_height | true | 1 |  |
| magicpop_background\magicpop_contents\magicpop_effect_1\magicpop_effect_1_icon | image |  | 3 | 0 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| magicpop_background\magicpop_contents\magicpop_effect_1\magicpop_effect_1_text | text |  | 3 | 45 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| magicpop_background\magicpop_contents\magicpop_effect_2 | rect | 12 | 2 | 15 | magicpop_effect_1.y add() add() | magicpop_background.width sub(40) | MagicPopupMenu._item_height | true | 2 |  |
| magicpop_background\magicpop_contents\magicpop_effect_2\magicpop_effect_2_divider | image |  | 3 | -5 | 0 sub(2) | magicpop_background.width sub(40) | 4 |  |  | Menus\Magic\magic_popup_divider_1.dds |
| magicpop_background\magicpop_contents\magicpop_effect_2\magicpop_effect_2_icon | image |  | 3 | 0 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| magicpop_background\magicpop_contents\magicpop_effect_2\magicpop_effect_2_text | text |  | 3 | 45 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| magicpop_background\magicpop_contents\magicpop_effect_3 | rect | 13 | 2 | 15 | magicpop_effect_2.y add() add() | magicpop_background.width sub(40) | MagicPopupMenu._item_height | true | 2 |  |
| magicpop_background\magicpop_contents\magicpop_effect_3\magicpop_effect_3_divider | image |  | 3 | -5 | 0 sub(2) | magicpop_background.width sub(40) | 4 |  |  | Menus\Magic\magic_popup_divider_1.dds |
| magicpop_background\magicpop_contents\magicpop_effect_3\magicpop_effect_3_icon | image |  | 3 | 0 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| magicpop_background\magicpop_contents\magicpop_effect_3\magicpop_effect_3_text | text |  | 3 | 45 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| magicpop_background\magicpop_contents\magicpop_effect_4 | rect | 14 | 2 | 15 | magicpop_effect_3.y add() add() | magicpop_background.width sub(40) | MagicPopupMenu._item_height | true | 2 |  |
| magicpop_background\magicpop_contents\magicpop_effect_4\magicpop_effect_4_divider | image |  | 3 | -5 | 0 sub(2) | magicpop_background.width sub(40) | 4 |  |  | Menus\Magic\magic_popup_divider_1.dds |
| magicpop_background\magicpop_contents\magicpop_effect_4\magicpop_effect_4_icon | image |  | 3 | 0 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| magicpop_background\magicpop_contents\magicpop_effect_4\magicpop_effect_4_text | text |  | 3 | 45 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| magicpop_background\magicpop_contents\magicpop_effect_5 | rect | 15 | 2 | 15 | magicpop_effect_4.y add() add() | magicpop_background.width sub(40) | MagicPopupMenu._item_height | true | 2 |  |
| magicpop_background\magicpop_contents\magicpop_effect_5\magicpop_effect_5_divider | image |  | 3 | -5 | 0 sub(2) | magicpop_background.width sub(40) | 4 |  |  | Menus\Magic\magic_popup_divider_1.dds |
| magicpop_background\magicpop_contents\magicpop_effect_5\magicpop_effect_5_icon | image |  | 3 | 0 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| magicpop_background\magicpop_contents\magicpop_effect_5\magicpop_effect_5_text | text |  | 3 | 45 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| magicpop_background\magicpop_contents\magicpop_effect_6 | rect | 16 | 2 | 15 | magicpop_effect_5.y add() add() | magicpop_background.width sub(40) | MagicPopupMenu._item_height | true | 2 |  |
| magicpop_background\magicpop_contents\magicpop_effect_6\magicpop_effect_6_divider | image |  | 3 | -5 | 0 sub(2) | magicpop_background.width sub(40) | 4 |  |  | Menus\Magic\magic_popup_divider_1.dds |
| magicpop_background\magicpop_contents\magicpop_effect_6\magicpop_effect_6_icon | image |  | 3 | 0 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| magicpop_background\magicpop_contents\magicpop_effect_6\magicpop_effect_6_text | text |  | 3 | 45 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| magicpop_background\magicpop_contents\magicpop_effect_7 | rect | 17 | 2 | 15 | magicpop_effect_6.y add() add() | magicpop_background.width sub(40) | MagicPopupMenu._item_height | true | 2 |  |
| magicpop_background\magicpop_contents\magicpop_effect_7\magicpop_effect_7_divider | image |  | 3 | -5 | 0 sub(2) | magicpop_background.width sub(40) | 4 |  |  | Menus\Magic\magic_popup_divider_1.dds |
| magicpop_background\magicpop_contents\magicpop_effect_7\magicpop_effect_7_icon | image |  | 3 | 0 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| magicpop_background\magicpop_contents\magicpop_effect_7\magicpop_effect_7_text | text |  | 3 | 45 | parent().height sub() div(2) |  |  |  |  | parent().user0 |
| magicpop_background\magicpop_contents\magicpop_effect_8 | rect | 18 | 2 | 15 | magicpop_effect_7.y add() add() | magicpop_background.width sub(40) | MagicPopupMenu._item_height | true | 2 |  |
| magicpop_background\magicpop_contents\magicpop_effect_8\magicpop_effect_8_divider | image |  | 3 | -5 | 0 sub(2) | magicpop_background.width sub(40) | 4 |  |  | Menus\Magic\magic_popup_divider_1.dds |
| magicpop_background\magicpop_contents\magicpop_effect_8\magicpop_effect_8_icon | image |  | 3 | 0 | parent().height sub(32) div(2) add(2) | 32 | 32 |  |  | parent().user1 |
| magicpop_background\magicpop_contents\magicpop_effect_8\magicpop_effect_8_text | text |  | 3 | 45 | parent().height sub() div(2) |  |  |  |  | parent().user0 |

#### MapMenu (`map_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| map_preload_map_icons_1 | image |  | 0 | -100 |  | 1 | 1 |  |  | Menus\Icons\Map\map_icons_all.dds |
| map_preload_map_icons_2 | image |  | 0 | -100 |  | 1 | 1 |  |  | Menus\HUD\hud_compass_goal.dds |
| map_preload_map_icons_3 | image |  | 0 | -100 |  | 1 | 1 |  |  | Menus\Map\world_map_arrow_icon.dds |
| map_xbox_hints | rect |  | 0 | screen().width sub() sub() sub() | screen().height sub() sub() sub() sub() add(15) | 100 | 100 | xbox | 10 |  |
| map_xbox_hints\map_hint_a | rect | generic | 1 | 0 | 0 |  |  | map_world_icon_paper.visible | 5 |  |
| map_xbox_hints\map_hint_x | rect | 5 | 1 | 0 | map_hint_a.height |  |  | map_background.user0 | 5 |  |
| map_xbox_hints\magic_hint_right_stick | rect | 5 | 1 | 0 | map_hint_x.height add() |  |  | map_background.user0 | 5 |  |
| map_xbox_hints\magic_hint_left_stick | rect | 5 | 1 | 0 | magic_hint_right_stick.y add() |  |  |  | 5 |  |
| map_focusBox | rect | 23 | 0 |  |  |  |  | false | 1 |  |
| map_world_icon_paper | image | 42 | 0 | me().user1 add(-4) add(-12) | me().user2 add(-3) | child(map_world_icon_text).width add(30) | 45 | false | me().user0 add(-2) | Menus\Map\world\world_map_paper.dds |
| map_world_icon_paper\map_world_icon_paper_end | image |  | 1 | parent().width sub(19) | 0 | 40 | 45 |  | 1 | Menus\Map\world\world_map_paper_end.dds |
| map_world_icon_paper\map_world_icon_text | text |  | 1 | 32 add(8) | 6 |  |  |  | 2 | parent().string |
| map_background | image | 9 | 0 | screen().cropx add() sub(60) max() add(7) | screen().height sub() sub() sub() add(3) | 745 | 792 |  | 1 | Menus\Shared\shared_main_background_1.dds |
| map_background\map_background_2 | image |  | 1 | 700 | 0 | 54 | 792 |  | -15 | Menus\Shared\shared_main_background_2.dds |
| map_background\map_tabs | image |  | 1 | 0 | 594 | 730 | 128 |  | 1 | Menus\Shared\shared_page_tabs.dds |
| map_background\map_tabs\map_tabs_prev | rect | 7 | 2 | -1 | -1 | 1 | 1 |  |  |  |
| map_background\map_tabs\map_tabs_next | rect | 8 | 2 | -1 | -1 | 1 | 1 |  |  |  |
| map_background\map_tabs\map_tabs_p1 | rect | 1 | 2 | 28 | 37 | 135 | 85 |  | 7 |  |
| map_background\map_tabs\map_tabs_p1\map_tabs_p1_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| map_background\map_tabs\map_tabs_p1\map_tabs_p1_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| map_background\map_tabs\map_tabs_p1\map_tabs_p1_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| map_background\map_tabs\map_tabs_p2 | rect | 2 | 2 | 165 | 37 | 135 | 85 |  | 7 |  |
| map_background\map_tabs\map_tabs_p2\map_tabs_p2_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| map_background\map_tabs\map_tabs_p2\map_tabs_p2_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| map_background\map_tabs\map_tabs_p2\map_tabs_p2_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| map_background\map_tabs\map_tabs_p3 | rect | 3 | 2 | 304 | 37 | 135 | 85 |  | 7 |  |
| map_background\map_tabs\map_tabs_p3\map_tabs_p3_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| map_background\map_tabs\map_tabs_p3\map_tabs_p3_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| map_background\map_tabs\map_tabs_p3\map_tabs_p3_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| map_background\map_tabs\map_tabs_p4 | rect | 4 | 2 | 443 | 37 | 135 | 85 |  | 7 |  |
| map_background\map_tabs\map_tabs_p4\map_tabs_p4_icon | image |  | 3 | 37 | 8 | 64 | 64 |  | -1 | Menus\Shared\all_tabs_icons.dds |
| map_background\map_tabs\map_tabs_p4\map_tabs_p4_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target | -3 | Menus\Shared\general_tab_selection_off.dds |
| map_background\map_tabs\map_tabs_p4\map_tabs_p4_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| map_background\map_tabs\map_tabs_p5 | rect | 5 | 2 | 578 | 37 | 135 | 85 |  | 7 |  |
| map_background\map_tabs\map_tabs_p5\map_tabs_p5_icon | image |  | 3 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| map_background\map_tabs\map_tabs_p5\map_tabs_p5_selection_off | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_off.dds |
| map_background\map_tabs\map_tabs_p5\map_tabs_p5_selection_on | image |  | 3 | 0 | 24 | 136 | 36 | parent().target |  | Menus\Shared\general_tab_selection_on.dds |
| map_background\map_tab_layout | rect |  | 1 | 26 | 20 |  |  |  |  |  |
| map_background\map_tab_layout\map_tabs_prev | rect | 7 | 2 | -1 | -1 | 1 | 1 |  |  |  |
| map_background\map_tab_layout\map_tabs_next | rect | 8 | 2 | -1 | -1 | 1 | 1 |  |  |  |
| map_background\map_tab_layout\map_tab_page_5_target | rect | 5 | 2 | 555 | 603 | 132 | 85 |  | 2 |  |
| map_background\map_tab_layout\map_tab_page_4_target | rect | 4 | 2 | 415 | 603 | 132 | 85 |  | 2 |  |
| map_background\map_tab_layout\map_tab_page_3_target | rect | 3 | 2 | 279 | 603 | 132 | 85 |  | 2 |  |
| map_background\map_tab_layout\map_tab_page_2_target | rect | 2 | 2 | 144 | 603 | 132 | 85 |  | 2 |  |
| map_background\map_tab_layout\map_tab_page_1_target | rect | 1 | 2 | 0 | 603 | 140 | 85 |  | 2 |  |
| map_background\map_page_5 | rect |  | 1 | 26 | 20 | 690 | 691 | me()._is_topmost | 2 |  |
| map_background\map_page_5\map_p5 | image |  | 2 | -3 | 522 | 791 | 176 |  | 2 | Menus\Shared\shared_05_tab.dds |
| map_background\map_page_5\map_page_5_extension | image |  | 2 | 585 | 0 | 567 | 613 |  | 4 | Menus\Shared\page_extention.dds |
| map_background\map_page_4 | rect |  | 1 | 26 | 20 | 690 | 688 | me()._is_topmost | 2 |  |
| map_background\map_page_4\map_p4 | image |  | 2 | -3 | 522 | 791 | 176 |  | 2 | Menus\Shared\shared_04_tab.dds |
| map_background\map_page_4\map_page_4_extension | image |  | 2 | 585 | 0 | 567 | 613 |  | 4 | Menus\Shared\page_extention.dds |
| map_background\map_contents_3_4_5 | rect |  | 1 | 8 | -40 |  |  | map_page_3._is_topmost | 30 |  |
| map_background\map_contents_3_4_5\map_log_lines_top | image |  | 2 | 40 | 162 | 636 | 3 |  | 1 | Menus\Stats\stat_border_horizontal_1.dds |
| map_background\map_contents_3_4_5\map_log_lines_top2 | image |  | 2 | 650 | 162 | 436 | 3 |  | 1 | Menus\Stats\stat_border_horizontal_2.dds |
| map_background\map_contents_3_4_5\map_log_lines_bottom | image |  | 2 | 40 | 622 | 636 | 3 |  | 1 | Menus\Stats\stat_border_horizontal_2.dds |
| map_background\map_contents_3_4_5\map_log_lines_bottom2 | image |  | 2 | 650 | 622 | 436 | 3 |  | 1 | Menus\Stats\stat_border_horizontal_2.dds |
| map_background\map_contents_3_4_5\map_log_scroll_bar | image | 11 | 2 | map_log_window.x add() add(25) | map_log_window.y add(32) |  | map_log_window.height sub(64) |  | 5 |  |
| map_background\map_contents_3_4_5\map_log_window | rect |  | 2 | 25 | 165 | 1060 | 460 |  | 4 |  |
| map_background\map_contents_3_4_5\map_log_window\map_log_window_pane | rect | 13 | 3 |  | 0 sub() |  | 0 |  |  |  |
| map_background\map_contents_3_4_5\map_log_window\map_log_window_pane\map_item_template | template |  | 4 |  |  |  |  |  |  |  |
| map_background\map_contents_3_4_5\map_log_window\map_log_window_pane\map_item_template\map_item | rect | 51 | 5 | 0 | me().user5 | 1068 | 100 add() |  | 4 |  |
| map_background\map_contents_3_4_5\map_log_window\map_log_window_pane\map_item_template\map_item\map_log_item_active | image |  | 6 | 10 | 5 | sibling(map_item_name).width max() add() add(15) | 64 | parent().user6 | 1 | Menus\Inventory\inv_equiped_marker_1.dds |
| map_background\map_contents_3_4_5\map_log_window\map_log_window_pane\map_item_template\map_item\map_item_name | text |  | 6 | 80 | 7 |  |  | map_log_back.visible | 2 | parent().user1 |
| map_background\map_contents_3_4_5\map_log_window\map_log_window_pane\map_item_template\map_item\map_item_date | text |  | 6 | 80 | -16 add(40) |  |  |  | 2 | parent().user2 |
| map_background\map_contents_3_4_5\map_log_window\map_log_window_pane\map_item_template\map_item\map_item_body | text |  | 6 | 10 | 76 |  |  |  | 2 | parent().user3 |
| map_background\map_contents_3_4_5\map_log_window\map_log_window_pane\map_item_template\map_item\map_log_item_icon | image |  | 6 | 10 | 5 | 64 | 64 |  | 2 | parent().user4 |
| map_background\map_contents_3_4_5\map_log_window\map_log_mapit | image | 31 | 3 | 860 | -70 |  |  |  | 10 |  |
| map_background\map_contents_3_4_5\map_log_window\map_log_back | image | 32 | 3 | 860 | -70 |  |  |  | 10 |  |
| map_background\map_page_3 | rect |  | 1 | 26 | 20 | 690 | 688 | me()._is_topmost | 2 |  |
| map_background\map_page_3\map_p3 | image |  | 2 | -3 | 522 | 791 | 176 |  | 2 | Menus\Shared\shared_03_tab.dds |
| map_background\map_page_3\map_page_3_extension | image |  | 2 | 585 | 0 | 567 | 613 |  | 4 | Menus\Shared\page_extention.dds |
| map_background\map_page_2 | rect |  | 1 | 26 | 20 | 690 | 688 | me()._is_topmost | 2 |  |
| map_background\map_page_2\map_p2 | image |  | 2 | -3 | 522 | 791 | 176 |  | 2 | Menus\Shared\shared_02_tab.dds |
| map_background\map_page_2\map_page_2_extension | image |  | 2 | 585 | 0 | 567 | 613 |  | 4 | Menus\Shared\page_extention.dds |
| map_background\map_page_2\map_world_layout | rect |  | 2 | 0 | 0 |  |  |  |  |  |
| map_background\map_page_2\map_world_layout\map_default_world_focus | rect | 21 | 3 | 10 | 10 | 3 | 3 |  |  |  |
| map_background\map_page_2\map_world_layout\map_world_map_frame_top | image |  | 3 | 75 | 100 | 1003 | 36 |  | 100 | Menus\Map\map_border_top.dds |
| map_background\map_page_2\map_world_layout\map_world_map_frame_bottom | image |  | 3 | 75 | 544 | 1003 | 36 |  | 100 | Menus\Map\map_border_bottom.dds |
| map_background\map_page_2\map_world_layout\map_world_map_frame_left | image |  | 3 | 26 | 100 | 52 | 481 |  | 99 | Menus\Map\map_border_left.dds |
| map_background\map_page_2\map_world_layout\map_world_map_frame_right | image |  | 3 | 1078 | 100 | 52 | 481 |  | 99 | Menus\Map\map_border_right.dds |
| map_background\map_page_2\map_world_layout\map_world_no_map | text |  | 3 | 580 | 300 |  |  | map_world_map.visible | 8 | strings()._nomap |
| map_background\map_page_2\map_world_layout\map_world_map_window | rect | 63 | 3 | 30 | 110 | MapMenu.user4 | MapMenu.user5 |  | 2 |  |
| map_background\map_page_2\map_world_layout\map_world_map_window\map_world_map_cursor | image | 61 | 4 | me().user0 max() min() | me().user1 max() min() | 42 | 42 | xenon | 50 | Menus\Misc\cursor.dds |
| map_background\map_page_2\map_world_layout\map_world_map_window\map_world_map | image | 41 | 4 | 0 sub() add() | 0 sub() add() | 0 | 0 | true | 4 |  |
| map_background\map_page_1 | rect |  | 1 | 26 | 20 | 690 | 688 | me()._is_topmost | 2 |  |
| map_background\map_page_1\map_p1 | image |  | 2 | -3 | 522 | 791 | 176 |  | 2 | Menus\Shared\shared_01_tab.dds |
| map_background\map_page_1\map_page_1_extension | image |  | 2 | 585 | 0 | 567 | 613 |  | 4 | Menus\Shared\page_extention.dds |
| map_background\map_page_1\map_local_layout | rect |  | 2 | 0 | 0 |  |  | map_page_1._is_topmost |  |  |
| map_background\map_page_1\map_local_layout\map_default_local_focus | rect | 22 | 3 | 10 | 10 | 3 | 3 |  |  |  |
| map_background\map_page_1\map_local_layout\map_local_map_frame_top | image |  | 3 | 75 | 100 | 1003 | 36 |  | 100 | Menus\Map\map_border_top.dds |
| map_background\map_page_1\map_local_layout\map_local_map_frame_bottom | image |  | 3 | 75 | 544 | 1003 | 36 |  | 100 | Menus\Map\map_border_bottom.dds |
| map_background\map_page_1\map_local_layout\map_local_map_frame_left | image |  | 3 | 26 | 100 | 52 | 481 |  | 99 | Menus\Map\map_border_left.dds |
| map_background\map_page_1\map_local_layout\map_local_map_frame_right | image |  | 3 | 1078 | 100 | 52 | 481 |  | 99 | Menus\Map\map_border_right.dds |
| map_background\map_page_1\map_local_layout\map_local_no_map | text |  | 3 | 560 | 300 |  |  | map_local_map.visible | 8 |  |
| map_background\map_page_1\map_local_layout\map_local_map_grab | rect | 45 | 3 | 20 | 100 | MapMenu.user4 | MapMenu.user5 | true | 6 |  |
| map_background\map_page_1\map_local_layout\map_local_map_window | rect |  | 3 | 30 | 110 | MapMenu.user4 | MapMenu.user5 |  | 2 |  |
| map_background\map_page_1\map_local_layout\map_local_map_window\map_local_map_cursor | image | 62 | 4 | me().user0 max() min() | me().user1 max() min() | 42 | 42 | xenon | 40 | Menus\Misc\cursor.dds |
| map_background\map_page_1\map_local_layout\map_local_map_window\map_local_map_layout | rect | 46 | 4 | me().user12 sub() add() sub(14) | me().user13 sub() add() sub(21) | child(map_local_map).user0 | child(map_local_map).user1 |  |  |  |
| map_background\map_page_1\map_local_layout\map_local_map_window\map_local_map_layout\map_local_map | rect | 47 | 5 |  |  |  |  |  | 4 |  |
| map_background\map_page_1\map_local_layout\map_local_map_window\map_local_map_layout\map_local_icons | rect | 48 | 5 |  |  | 680 | 550 |  | 6 |  |
| map_background\map_top_title_layout | rect |  | 1 |  |  |  |  | map_log_back.visible |  |  |
| map_background\map_top_title_layout\map_log_border_left | image |  | 2 | map_log_name.x sub(2) sub(55) | 57 | 35 | 17 |  | 110 | Menus\Shared\shared_decor_blue_left.dds |
| map_background\map_top_title_layout\map_log_border_right | image |  | 2 | map_log_name.width div(2) add() add(20) | 58 | 35 | 17 |  | 130 | Menus\Shared\shared_decor_blue_right.dds |
| map_background\map_top_title_layout\map_log_date | text |  | 2 | map_log_name.x | 80 |  |  |  | 140 | MapMenu.user2 |
| map_background\map_top_title_layout\map_log_name | text |  | 2 | 230 add(370) | 47 |  |  |  | 120 | MapMenu.user1 |
| map_background\map_item_name | text |  | 1 | 370 | 63 |  |  | map_log_back.visible | 140 | MapMenu.user3 |
| map_world_icon | template |  | 0 |  |  |  |  |  |  |  |
| map_world_icon\map_world_icon | image | 43 | 1 | me().user1 sub(17) | me().user2 sub(17) sub(17) | parent()._large_icon_width_adj add(32) add(64) | parent()._large_icon_height_adj add(32) add(64) |  | me()._random_depth max(90) max() add(1) | me().user6 add(3) add(1) parent()._filename_ |
| map_local_icon | template |  | 0 |  |  |  |  |  |  |  |
| map_local_icon\map_local_icon | image | 49 | 1 | me().user1 sub(2) | me().user2 sub(2) | parent()._large_icon_width_adj add(32) add(64) | parent()._large_icon_height_adj add(32) add(64) | true | me()._random_depth max(90) max() add(1) | me().user6 add(3) add(1) parent()._filename_ |
| preload | rect |  | 0 | 10 | -1000 |  |  |  |  |  |
| preload\pre01 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_amulet_of_king.dds |
| preload\pre02 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_arena.dds |
| preload\pre03 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_bruma.dds |
| preload\pre04 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_daedra.dds |
| preload\pre05 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_dark_brotherhood.dds |
| preload\pre06 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_dragonfires.dds |
| preload\pre07 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_fighters_guild.dds |
| preload\pre08 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_imperial_city.dds |
| preload\pre09 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_kvatch.dds |
| preload\pre10 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_leyawiin.dds |
| preload\pre11 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_mages_guild.dds |
| preload\pre12 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_master_trainer.dds |
| preload\pre13 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_miscarcand.dds |
| preload\pre14 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_miscellaneous.dds |
| preload\pre15 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_mythic_dawn.dds |
| preload\pre16 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_oblivion_gate.dds |
| preload\pre17 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_paradise.dds |
| preload\pre18 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_settlements_quest_icon.dds |
| preload\pre19 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_thieves_guild.dds |
| preload\pre20 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_tiber_septim's_armor.dds |
| preload\pre21 | image |  | 1 |  |  |  |  |  |  | Icons\Quest\icon_weynon_priory.dds |

#### StatsMenu (`stats_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| stat_focus_box | rect | 60 | 0 |  |  |  |  | false |  |  |
| stats_xbox_hints | rect |  | 0 | screen().width sub() sub() sub() | screen().height sub() sub() sub() add(15) | 100 | 100 | xbox | 1 |  |
| stats_xbox_hints\stats_hint_left_stick | rect | 5 | 1 | 0 | 0 |  |  |  | 5 |  |
| stat_layout | rect |  | 0 | screen().cropx add() sub(60) max() add(7) | screen().height sub() sub() sub() add(3) |  |  |  |  |  |
| stat_layout\stat_background | image | generic | 1 | 0 | 0 | 745 | 792 |  | 4 | Menus\Shared\shared_main_background_1.dds |
| stat_layout\stat_background\stat_background_2 | image |  | 2 | 700 | 0 | 54 | 792 |  | -15 | Menus\Shared\shared_main_background_2.dds |
| stat_layout\stat_background\stat_p1 | rect | 10 | 2 | 0 | 3 | 730 | 730 | StatsMenu.user0 | 8 |  |
| stat_layout\stat_background\stat_p1\stats_page_1_tabs | image |  | 3 | 23 | 539 | 791 | 176 |  | 0 | Menus\Shared\shared_01_tab.dds |
| stat_layout\stat_background\stat_p1\stat_p1_race_layout | rect | 14 | 3 | 110 | me().user0 mul(76) add(104) | 545 | 70 |  | 5 |  |
| stat_layout\stat_background\stat_p1\stat_p1_race_layout\stat_p1_race | text |  | 4 | 400 | 37 sub(2) |  |  |  | 3 | stat_p1.user2 |
| stat_layout\stat_background\stat_p1\stat_p1_race_layout\stat_p1_race_label | text |  | 4 | 85 | 21 |  |  |  | 3 | strings()._race |
| stat_layout\stat_background\stat_p1\stat_p1_birthsign_layout | rect | 14 | 3 | 110 | me().user0 mul(76) add(104) | 545 | 70 |  | 5 |  |
| stat_layout\stat_background\stat_p1\stat_p1_birthsign_layout\stat_p1_birthsign | text |  | 4 | 406 | 37 sub(2) |  |  |  | 3 | stat_p1.user3 |
| stat_layout\stat_background\stat_p1\stat_p1_birthsign_layout\stat_p1_birthsign_label | text |  | 4 | 85 | 21 |  |  |  | 3 | strings()._birthsign |
| stat_layout\stat_background\stat_p1\stat_p1_class_layout | rect | 14 | 3 | 110 | me().user0 mul(76) add(104) | 545 | 70 |  | 5 |  |
| stat_layout\stat_background\stat_p1\stat_p1_class_layout\stat_p1_class | text |  | 4 | 400 | 37 sub(2) |  |  |  | 3 | stat_p1.user4 |
| stat_layout\stat_background\stat_p1\stat_p1_class_layout\stat_p1_class_label | text |  | 4 | 85 | 21 |  |  |  | 3 | strings()._class |
| stat_layout\stat_background\stat_p1\stat_p1_level_layout | rect | 14 | 3 | 110 | me().user0 mul(76) add(104) | 545 | 70 |  | 5 |  |
| stat_layout\stat_background\stat_p1\stat_p1_level_layout\stat_p1_level | text |  | 4 | 400 | 37 sub(2) |  |  |  | 3 | stat_p1.user5 |
| stat_layout\stat_background\stat_p1\stat_p1_level_layout\stat_p1_level_label | text |  | 4 | 85 | 21 |  |  |  | 3 | strings()._level |
| stat_layout\stat_background\stat_p1\stat_p1_title_left | image |  | 3 | stat_p1_name.x sub(2) sub(10) sub() | 60 | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| stat_layout\stat_background\stat_p1\stat_p1_title_right | image |  | 3 | stat_p1_name.width div(2) add() add(10) | 60 | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| stat_layout\stat_background\stat_p1\stat_p1_name | text |  | 3 | 380 | 51 |  |  |  | 7 | parent().user1 |
| stat_layout\stat_background\stat_p1\stat_p1_health_layout | rect | 14 | 3 | 65 | me().user0 mul(74) add(117) | 618 | 67 |  | 5 |  |
| stat_layout\stat_background\stat_p1\stat_p1_health_layout\stat_p1_health_label | text |  | 4 | 24 | 18 |  |  |  | 3 | strings()._health |
| stat_layout\stat_background\stat_p1\stat_p1_health_layout\stat_p1_health_bar | image |  | 4 | 222 | 20 |  |  |  |  |  |
| stat_layout\stat_background\stat_p1\stat_p1_health_layout\stat_p1_health_max | text |  | 4 | 595 | 18 |  |  |  | 3 | stat_p1.user7 |
| stat_layout\stat_background\stat_p1\stat_p1_health_layout\stat_p1_health_div | text |  | 4 | stat_p1_health_max.x sub() | 18 |  |  |  | 3 | / |
| stat_layout\stat_background\stat_p1\stat_p1_health_layout\stat_p1_health_current | text |  | 4 | stat_p1_health_max.x sub() sub() | 18 |  |  |  | 3 | stat_p1.user6 |
| stat_layout\stat_background\stat_p1\stat_p1_magica_layout | rect | 14 | 3 | 65 | me().user0 mul(74) add(110) | 618 | 67 |  | 5 |  |
| stat_layout\stat_background\stat_p1\stat_p1_magica_layout\stat_p1_magica_label | text |  | 4 | 24 | 18 |  |  |  | 3 | strings()._magicka |
| stat_layout\stat_background\stat_p1\stat_p1_magica_layout\stat_p1_magica_bar | image |  | 4 | 222 | 20 |  |  |  |  |  |
| stat_layout\stat_background\stat_p1\stat_p1_magica_layout\stat_p1_magica_max | text |  | 4 | 595 | 18 |  |  |  | 3 | stat_p1.user9 |
| stat_layout\stat_background\stat_p1\stat_p1_magica_layout\stat_p1_magica_div | text |  | 4 | stat_p1_magica_max.x sub() | 18 |  |  |  | 3 | / |
| stat_layout\stat_background\stat_p1\stat_p1_magica_layout\stat_p1_magica_current | text |  | 4 | stat_p1_magica_max.x sub() sub() | 18 |  |  |  | 3 | stat_p1.user8 |
| stat_layout\stat_background\stat_p1\stat_p1_fatigue_layout | rect | 14 | 3 | 65 | me().user0 mul(74) add(107) | 618 | 67 |  | 5 |  |
| stat_layout\stat_background\stat_p1\stat_p1_fatigue_layout\stat_p1_fatigue_label | text |  | 4 | 24 | 18 |  |  |  | 3 | strings()._fatigue |
| stat_layout\stat_background\stat_p1\stat_p1_fatigue_layout\stat_p1_fatigue_bar | image |  | 4 | 222 | 20 |  |  |  |  |  |
| stat_layout\stat_background\stat_p1\stat_p1_fatigue_layout\stat_p1_fatigue_max | text |  | 4 | 595 | 18 |  |  |  | 3 | stat_p1.user11 |
| stat_layout\stat_background\stat_p1\stat_p1_fatigue_layout\stat_p1_fatigue_div | text |  | 4 | stat_p1_fatigue_max.x sub() | 18 |  |  |  | 3 | / |
| stat_layout\stat_background\stat_p1\stat_p1_fatigue_layout\stat_p1_fatigue_current | text |  | 4 | stat_p1_fatigue_max.x sub() sub() | 18 |  |  |  | 3 | stat_p1.user10 |
| stat_layout\stat_background\stat_p1\stat_p1_lines | image |  | 3 | 45 | 85 | 659 | 539 |  | 2 | Menus\Stats\stat_player_lines.dds |
| stat_layout\stat_background\stat_p1\stat_p1_icons | image |  | 3 | 121 | 107 | 64 | 292 |  | 7 | Menus\Stats\stat_player_icons.dds |
| stat_layout\stat_background\stat_p2 | rect | 20 | 2 | 0 | 3 | 730 | 730 | StatsMenu.user0 | 8 |  |
| stat_layout\stat_background\stat_p2\stats_page_2_tabs | image |  | 3 | 23 | 539 | 791 | 176 |  | 0 | Menus\Shared\shared_02_tab.dds |
| stat_layout\stat_background\stat_p2\stat_p2_layout | rect |  | 3 |  | -20 |  |  |  |  |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_lines | image |  | 4 | 50 | 62 | 625 | 562 |  | 2 | Menus\Stats\stat_attr_lines.dds |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_icons | image |  | 4 | 81 | 87 | 64 | 533 |  | 6 | Menus\Stats\stat_attr_icons.dds |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_strength_layout | rect | 24 | 4 | 75 | me().user0 mul(67) add(87) | 592 | 64 |  | 5 |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_strength_layout\stat_p2_strength | text |  | 5 | 467 | 16 |  |  |  | 3 | stat_p2.user1 |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_strength_layout\stat_p2_strength_label | text |  | 5 | 100 | 16 |  |  |  | 3 | strings()._strength |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_intelligence_layout | rect | 24 | 4 | 75 | me().user0 mul(67) add(87) | 592 | 64 |  | 5 |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_intelligence_layout\stat_p2_intelligence | text |  | 5 | 467 | 16 |  |  |  | 3 | stat_p2.user2 |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_intelligence_layout\stat_p2_intelligence_label | text |  | 5 | 100 | 16 |  |  |  | 3 | strings()._intelligence |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_willpower_layout | rect | 24 | 4 | 75 | me().user0 mul(67) add(87) | 592 | 64 |  | 5 |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_willpower_layout\stat_p2_willpower | text |  | 5 | 467 | 16 |  |  |  | 3 | stat_p2.user3 |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_willpower_layout\stat_p2_willpower_label | text |  | 5 | 100 | 16 |  |  |  | 3 | strings()._willpower |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_agility_layout | rect | 24 | 4 | 75 | me().user0 mul(67) add(87) | 592 | 64 |  | 5 |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_agility_layout\stat_p2_agility | text |  | 5 | 467 | 16 |  |  |  | 3 | stat_p2.user4 |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_agility_layout\stat_p2_agility_label | text |  | 5 | 100 | 16 |  |  |  | 3 | strings()._agility |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_speed_layout | rect | 24 | 4 | 75 | me().user0 mul(67) add(87) | 592 | 64 |  | 5 |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_speed_layout\stat_p2_speed | text |  | 5 | 467 | 16 |  |  |  | 3 | stat_p2.user5 |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_speed_layout\stat_p2_speed_label | text |  | 5 | 100 | 16 |  |  |  | 3 | strings()._speed |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_endurance_layout | rect | 24 | 4 | 75 | me().user0 mul(67) add(87) | 592 | 64 |  | 5 |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_endurance_layout\stat_p2_endurance | text |  | 5 | 467 | 16 |  |  |  | 3 | stat_p2.user6 |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_endurance_layout\stat_p2_endurance_label | text |  | 5 | 100 | 16 |  |  |  | 3 | strings()._endurance |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_personality_layout | rect | 24 | 4 | 75 | me().user0 mul(67) add(87) | 592 | 64 |  | 5 |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_personality_layout\stat_p2_personality | text |  | 5 | 467 | 16 |  |  |  | 3 | stat_p2.user7 |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_personality_layout\stat_p2_personality_label | text |  | 5 | 100 | 16 |  |  |  | 3 | strings()._personality |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_luck_layout | rect | 24 | 4 | 75 | me().user0 mul(67) add(87) | 592 | 64 |  | 5 |  |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_luck_layout\stat_p2_luck | text |  | 5 | 467 | 16 |  |  |  | 3 | stat_p2.user8 |
| stat_layout\stat_background\stat_p2\stat_p2_layout\stat_p2_luck_layout\stat_p2_luck_label | text |  | 5 | 100 | 16 |  |  |  | 3 | strings()._luck |
| stat_layout\stat_background\stat_p3 | rect | 30 | 2 | 0 | 3 | 730 | 730 | StatsMenu.user0 | 8 |  |
| stat_layout\stat_background\stat_p3\stats_page_3_tabs | image |  | 3 | 23 | 539 | 791 | 176 |  | 0 | Menus\Shared\shared_03_tab.dds |
| stat_layout\stat_background\stat_p3\stat_p3_line_hor_1 | image |  | 3 | 46 | 73 | 636 | 3 |  | 1 | Menus\Stats\stat_border_horizontal_1.dds |
| stat_layout\stat_background\stat_p3\stat_p3_line_left | image |  | 3 | 66 | 65 | 3 | 511 |  | 1 | Menus\Stats\stat_border_vertical_2.dds |
| stat_layout\stat_background\stat_p3\stat_p3_line_right | image |  | 3 | 660 | 65 | 3 | 511 |  | 1 | Menus\Stats\stat_border_vertical_2.dds |
| stat_layout\stat_background\stat_p3\stat_p3_scroll_bar | image | 32 | 3 | stat_p3_window.x add() add(10) | stat_p3_window.y add(32) |  | stat_p3_window.height sub(64) |  | 5 |  |
| stat_layout\stat_background\stat_p3\stat_p3_title_left | image |  | 3 | stat_p3_title_text.x sub(2) sub(55) | 50 | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| stat_layout\stat_background\stat_p3\stat_p3_title_right | image |  | 3 | stat_p3_title_text.width div(2) add() add(20) | 50 | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| stat_layout\stat_background\stat_p3\stat_p3_title_text | text |  | 3 | 370 | 45 |  |  |  | 3 | stat_p3_scroll_bar.user7 add(3) min(3) me()._title_ |
| stat_layout\stat_background\stat_p3\stat_p3_window | rect |  | 3 | 70 | 75 | 600 | 490 |  | 3 |  |
| stat_layout\stat_background\stat_p3\stat_p3_window\stat_p3_window_pane | rect | 31 | 4 |  | 0 sub() mul(70) |  |  |  | 2 |  |
| stat_layout\stat_background\stat_p3\stat_p3_window\stat_p3_window_pane\stat_p3_minor_label | rect |  | 5 | 0 | 70 mul() add(-70) | 600 | 70 |  | 3 |  |
| stat_layout\stat_background\stat_p3\stat_p3_window\stat_p3_window_pane\stat_p3_minor_label\stat_p3_minor_label_left | image |  | 6 | stat_p3_minor_label_text.x sub(2) sub(55) | 35 | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| stat_layout\stat_background\stat_p3\stat_p3_window\stat_p3_window_pane\stat_p3_minor_label\stat_p3_minor_label_right | image |  | 6 | stat_p3_minor_label_text.width div(2) add() add(20) | 35 | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| stat_layout\stat_background\stat_p3\stat_p3_window\stat_p3_window_pane\stat_p3_minor_label\stat_p3_minor_label_text | text |  | 6 | 300 | 30 |  |  |  | 3 | strings()._minorskills |
| stat_layout\stat_background\stat_p3\stat_p3_progress_label | text |  | 3 | 100 | 580 |  |  |  | 3 | strings()._levelprogress |
| stat_layout\stat_background\stat_p3\stat_p3_progress | image |  | 3 | 390 | 575 | 218 | 43 |  | 7 | Menus\Stats\stat_skill_level_ribbon_empty.dds |
| stat_layout\stat_background\stat_p3\stat_p3_progress\stat_p3_progress_ribbon | image | 55 | 4 | 26 | 6 | stat_p3.user2 div() mul(193) | 20 |  | 8 | Menus\Stats\stat_skill_level_ribbon_full.dds |
| stat_layout\stat_background\stat_p3\stat_p3_progress\stat_p3_progress_ribbon\stat_p3_progress_slider | image |  | 5 | parent().width sub(10) | -1 | 12 | 23 |  | 1 | Menus\Stats\stat_skill_level_ribbon_slider.dds |
| stat_layout\stat_background\stat_p4 | rect | 40 | 2 | 0 | 3 | 730 | 730 | StatsMenu.user0 | 8 |  |
| stat_layout\stat_background\stat_p4\stats_page_4_tabs | image |  | 3 | 23 | 539 | 791 | 176 |  | 0 | Menus\Shared\shared_04_tab.dds |
| stat_layout\stat_background\stat_p4\stat_p4_title_left | image |  | 3 | stat_p4_title_text.x sub(2) sub(55) | 50 | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_left.dds |
| stat_layout\stat_background\stat_p4\stat_p4_title_right | image |  | 3 | stat_p4_title_text.width div(2) add() add(20) | 50 | 35 | 17 |  | 7 | Menus\Shared\shared_decor_blue_right.dds |
| stat_layout\stat_background\stat_p4\stat_p4_title_text | text |  | 3 | 370 | 45 |  |  |  | 3 | strings()._factions |
| stat_layout\stat_background\stat_p4\stat_p4_line_hor_1 | image |  | 3 | 46 | 88 | 636 | 3 |  | 9 | Menus\Stats\stat_border_horizontal_1.dds |
| stat_layout\stat_background\stat_p4\stat_p4_line_left | image |  | 3 | 66 | 100 | 3 | 460 |  | 1 | Menus\Stats\stat_border_vertical_2.dds |
| stat_layout\stat_background\stat_p4\stat_p4_line_right | image |  | 3 | 660 | 100 | 3 | 460 |  | 1 | Menus\Stats\stat_border_vertical_2.dds |
| stat_layout\stat_background\stat_p4\stat_p4_scroll_bar | image | 42 | 3 | stat_p4_window.x add() add(10) | stat_p4_window.y add(32) |  | stat_p4_window.height sub(64) |  | 5 |  |
| stat_layout\stat_background\stat_p4\stat_p4_up | rect |  | 3 | 60 | 60 | 5 | 5 |  |  |  |
| stat_layout\stat_background\stat_p4\stat_p4_down | rect |  | 3 | 60 | 60 | 5 | 5 |  |  |  |
| stat_layout\stat_background\stat_p4\stat_p4_window | rect |  | 3 | 70 | 100 | 600 | 465 |  | 3 |  |
| stat_layout\stat_background\stat_p4\stat_p4_window\stat_p4_window_pane | rect | 41 | 4 |  | 0 sub() mul(155) |  |  |  |  |  |
| stat_layout\stat_background\stat_p5 | rect | 50 | 2 | 0 | 3 | 730 | 730 | StatsMenu.user0 | 8 |  |
| stat_layout\stat_background\stat_p5\stats_page_5_tabs | image |  | 3 | 23 | 539 | 791 | 176 |  | 0 | Menus\Shared\shared_05_tab.dds |
| stat_layout\stat_background\stat_p5\stat_p5_line_to | image |  | 3 | 46 | 68 | 636 | 3 |  | 9 | Menus\Stats\stat_border_horizontal_1.dds |
| stat_layout\stat_background\stat_p5\stat_p5_line_left | image |  | 3 | 66 | 62 | 3 | 511 |  | 1 | Menus\Stats\stat_border_vertical_2.dds |
| stat_layout\stat_background\stat_p5\stat_p5_line_right | image |  | 3 | 660 | 62 | 3 | 511 |  | 1 | Menus\Stats\stat_border_vertical_2.dds |
| stat_layout\stat_background\stat_p5\stat_p5_line_bottom | image |  | 3 | 46 | 600 | 636 | 3 |  | 9 | Menus\Stats\stat_border_horizontal_2.dds |
| stat_layout\stat_background\stat_p5\stat_p5_scroll_bar | image | 52 | 3 | stat_p5_window.x add() add(10) | stat_p5_window.y add(34) |  | stat_p5_window.height sub(64) |  | 5 |  |
| stat_layout\stat_background\stat_p5\stat_p5_up | rect |  | 3 | 60 | 60 | 5 | 5 |  |  |  |
| stat_layout\stat_background\stat_p5\stat_p5_down | rect |  | 3 | 60 | 60 | 5 | 5 |  |  |  |
| stat_layout\stat_background\stat_p5\stat_p5_window | rect |  | 3 | 70 | 70 | 600 | 494 |  | 3 |  |
| stat_layout\stat_background\stat_p5\stat_p5_window\stat_p5_window_pane | rect | 51 | 4 |  | 0 sub() mul(35) |  |  |  |  |  |
| stat_layout\stat_background\stat_tabs | rect |  | 2 | 0 | 594 | 730 | 128 |  | 5 |  |
| stat_layout\stat_background\stat_tabs\stat_tabs_prev | rect | 8 | 3 | -1 | -1 | 1 | 1 |  |  |  |
| stat_layout\stat_background\stat_tabs\stat_tabs_next | rect | 9 | 3 | -1 | -1 | 1 | 1 |  |  |  |
| stat_layout\stat_background\stat_tabs\stat_tabs_p1 | rect | 1 | 3 | 28 | 37 | 135 | 85 |  | 5 |  |
| stat_layout\stat_background\stat_tabs\stat_tabs_p1\stat_tabs_p1_icon | image |  | 4 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p1\stat_tabs_p1_selection_off | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_off.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p1\stat_tabs_p1_selection_on | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_on.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p2 | rect | 2 | 3 | 165 | 37 | 135 | 85 |  | 5 |  |
| stat_layout\stat_background\stat_tabs\stat_tabs_p2\stat_tabs_p2_icon | image |  | 4 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p2\stat_tabs_p2_selection_off | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_off.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p2\stat_tabs_p2_selection_on | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_on.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p3 | rect | 3 | 3 | 304 | 37 | 135 | 85 |  | 5 |  |
| stat_layout\stat_background\stat_tabs\stat_tabs_p3\stat_tabs_p3_icon | image |  | 4 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p3\stat_tabs_p3_selection_off | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_off.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p3\stat_tabs_p3_selection_on | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_on.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p4 | rect | 4 | 3 | 443 | 37 | 135 | 85 |  | 5 |  |
| stat_layout\stat_background\stat_tabs\stat_tabs_p4\stat_tabs_p4_icon | image |  | 4 | 37 | 8 | 64 | 64 |  | -1 | Menus\Shared\all_tabs_icons.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p4\stat_tabs_p4_selection_off | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 | -3 | Menus\Shared\general_tab_selection_off.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p4\stat_tabs_p4_selection_on | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_on.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p5 | rect | 5 | 3 | 578 | 37 | 135 | 85 |  | 5 |  |
| stat_layout\stat_background\stat_tabs\stat_tabs_p5\stat_tabs_p5_icon | image |  | 4 | 37 | 8 | 64 | 64 |  |  | Menus\Shared\all_tabs_icons.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p5\stat_tabs_p5_selection_off | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_off.dds |
| stat_layout\stat_background\stat_tabs\stat_tabs_p5\stat_tabs_p5_selection_on | image |  | 4 | 0 | 24 | 136 | 36 | parent().user1 |  | Menus\Shared\general_tab_selection_on.dds |
| stat_pop_background | image | 61 | 0 | stat_layout.x add() add() sub(1 sub()) sub(20) | 170 | 419 | stat_pop_text.y add() add(25) |  | -9 | Menus\Magic\magic_popup_background.dds |
| stat_pop_background\magicpop_border_ULcorner | image |  | 1 | 0 | 0 | 10 | 10 |  | 3 | Menus\Magic\magic_popup_border_corner.dds |
| stat_pop_background\magicpop_border_top | image |  | 1 | magicpop_border_ULcorner.x add() | magicpop_border_ULcorner.y | magicpop_border_URcorner.x sub() sub() | 11 |  | 3 | Menus\Magic\magic_popup_border_edge_horizontal.dds |
| stat_pop_background\magicpop_border_URcorner | image |  | 1 | parent().width sub() add(2) | 0 | magicpop_border_ULcorner.width | magicpop_border_ULcorner.height |  | 3 | Menus\Magic\magic_popup_border_corner.dds |
| stat_pop_background\magicpop_border_left | image |  | 1 | magicpop_border_ULcorner.x | magicpop_border_ULcorner.y add() | 11 | magicpop_border_LLcorner.y sub() sub() |  | 3 | Menus\Magic\magic_popup_border_edge_vertical.dds |
| stat_pop_background\magicpop_border_LLcorner | image |  | 1 | 0 | parent().height sub() | 10 | 10 |  | 3 | Menus\Magic\magic_popup_border_corner.dds |
| stat_pop_background\magicpop_border_bottom | image |  | 1 | magicpop_border_LLcorner.x add() | magicpop_border_LLcorner.y | magicpop_border_LRcorner.x sub() sub() | 11 |  | 3 | Menus\Magic\magic_popup_border_edge_horizontal.dds |
| stat_pop_background\magicpop_border_LRcorner | image |  | 1 | parent().width sub() add(2) | magicpop_border_LLcorner.y | magicpop_border_ULcorner.width | magicpop_border_ULcorner.height |  | 3 | Menus\Magic\magic_popup_border_corner.dds |
| stat_pop_background\magicpop_border_right | image |  | 1 | magicpop_border_URcorner.x | magicpop_border_URcorner.y add() | 11 | magicpop_border_LRcorner.y sub() sub() |  | 3 | Menus\Magic\magic_popup_border_edge_vertical.dds |
| stat_pop_background\stat_pop_image | image |  | 1 | 41 add(85) | 30 | 256 | 256 | parent().user4 | 1 | parent().user2 |
| stat_pop_background\stat_pop_text | text |  | 1 | 30 | stat_pop_image.height add() add(15) |  |  |  | 7 | parent().user3 |
| stat_pop_background\stat_pop_hand2hand_icon | image |  | 1 | parent().width sub(128) | stat_pop_text.y add() sub(24) | 32 | 32 | StatsMenu.user0 | 7 | Icons\Weapons\HandToHand.dds |
| stat_pop_background\stat_pop_hand2hand_damage | text |  | 1 | stat_pop_hand2hand_icon.x add() add(10) | stat_pop_hand2hand_icon.y |  |  | stat_pop_hand2hand_icon.visible | 7 | parent().user5 |
| stat_skill_template | template |  | 0 |  |  |  |  |  |  |  |
| stat_skill_template\stat_item | rect | 34 | 1 | 0 | 70 mul() | 600 | 69 |  | 3 |  |
| stat_skill_template\stat_item\stat_item_icon | image |  | 2 | 3 | 3 | 64 | 64 |  | 1 | parent().user5 |
| stat_skill_template\stat_item\stat_item_label | text |  | 2 | 75 | 38 sub(2) |  |  |  | 1 | parent().user4 |
| stat_skill_template\stat_item\temp_fill_bar | image |  | 2 | 330 | 22 |  |  |  | 1 |  |
| stat_skill_template\stat_item\stat_item_value | text |  | 2 | 555 | 20 |  |  |  | 1 | parent().user3 |
| stat_skill_template\stat_item\stat_item_line | image |  | 2 | -30 | 68 | 636 | 3 |  | -2 | parent().listindex add(1) me()._file_ |
| stat_faction_template | template |  | 0 |  |  |  |  |  |  |  |
| stat_faction_template\stat_faction_item | rect | 44 | 1 | 0 | me().height mul() | 600 | 155 |  | 3 |  |
| stat_faction_template\stat_faction_item\stat_faction_item_icon | image |  | 2 | 15 | 5 | 128 | 128 |  | 1 | parent().user4 |
| stat_faction_template\stat_faction_item\stat_faction_item_name | text |  | 2 | 155 | 80 sub() div(2) add(5) |  |  |  | 1 | parent().user1 |
| stat_faction_template\stat_faction_item\stat_faction_item_rank | text |  | 2 | 155 | sibling(stat_faction_item_name).y add() add(8) |  |  |  | 1 | parent().user2 |
| stat_faction_template\stat_faction_item\stat_faction_line | image |  | 2 | -30 | 143 | 636 | 3 |  | -2 | parent().listindex add(1) me()._file_ |
| stat_misc_template | template |  | 0 |  |  |  |  |  |  |  |
| stat_misc_template\stat_misc_item | rect | 44 | 1 | 0 | me().height mul() | 600 | 32 |  | 3 |  |
| stat_misc_template\stat_misc_item\stat_misc_label | text |  | 2 | 30 | 16 |  |  |  | 1 | parent().user1 |
| stat_misc_template\stat_misc_item\stat_misc_value | text |  | 2 | 550 | 16 |  |  |  | 1 | parent().user2 |

#### player_model (`player_model.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|

#### HUDSafeZone (`safe_zone.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| safe_top | image |  | 0 | 0 | 0 | screen().width | screen().cropy |  |  | Menus\Shared\shared_white.dds |
| safe_bottom | image |  | 0 | 0 | screen().height sub() | screen().width | screen().cropy |  |  | Menus\Shared\shared_white.dds |
| safe_left | image |  | 0 | 0 | screen().cropy | screen().cropx | screen().height sub() sub() |  |  | Menus\Shared\shared_white.dds |
| safe_right | image |  | 0 | screen().width sub() | screen().cropy | screen().cropx | screen().height sub() sub() |  |  | Menus\Shared\shared_white.dds |
| safe_top_2 | image |  | 0 | safe_left.width | safe_top.height | screen().width sub() sub() | screen().cropy |  |  | Menus\Shared\shared_white.dds |
| safe_bottom_2 | image |  | 0 | screen().cropx | screen().height sub() sub() | screen().width sub() sub() | screen().cropy |  |  | Menus\Shared\shared_white.dds |
| safe_left_2 | image |  | 0 | screen().cropx | screen().cropy mul(2) | screen().cropx | screen().height sub() sub() sub() sub() |  |  | Menus\Shared\shared_white.dds |
| safe_right_2 | image |  | 0 | screen().width sub() sub() | screen().cropy mul(2) | screen().cropx | screen().height sub() sub() sub() sub() |  |  | Menus\Shared\shared_white.dds |

### 32.5 ロード / その他

#### LoadingMenu (`loading_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| black | rect |  | 0 | 0 | 0 | screen().width | screen().height |  | -1 |  |
| load_title_page | image |  | 0 | 0 | 0 | screen().width | screen().height | LoadingMenu.user0 | 1000 | Menus\Loading\loading_background.dds |
| load_title_page\load_symbol | image |  | 1 | parent().width sub() div(2) | 250 | 330 | 466 | true | 2 | Menus\Loading\loading_symbol.dds |
| load_main | image |  | 0 | screen().width sub() div(2) | screen().height sub() div(2) | screen().height mul(16,9) | screen().height | LoadingMenu.user0 | 1000 | LoadingMenu.user1 |
| load_main\load_text | text |  | 1 | parent().width sub() div(2) | 120 sub() div(2) add(555) |  |  |  | 3 | LoadingMenu.user2 |
| load_progress | image |  | 0 | screen().width sub() div(2) | 772 | 218 | 43 |  | 1005 | Menus\Stats\stat_skill_level_ribbon_empty.dds |
| load_progress\load_progress_ribbon | image |  | 1 | 26 | 7 | LoadingMenu.user3 div() mul(180) max(1) | 20 |  | 2 | Menus\Stats\stat_skill_level_ribbon_full.dds |
| load_progress\load_progress_ribbon\load_t_ribbon_slider | image |  | 2 | parent().width | -1 | 12 | 23 |  | 4 | Menus\Stats\stat_skill_level_ribbon_slider.dds |
| load_progress\load_loading | text |  | 1 | parent().width div(2) | 35 |  |  |  | 4 | strings()._loading |
| load_debug_info | text |  | 0 | 60 | 885 |  |  |  | 1004 | LoadingMenu.user5 |

#### LoadingMenu (`loading_ingame_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| black | rect |  | 0 | 0 | 0 | screen().width | screen().height |  | -1 |  |
| load_main | image | 1 | 0 | screen().width div(2) sub() | screen().height div(2) sub() | 1280 | 960 |  | 1 | Menus\Loading\InGameDefault.dds |
| load_main\load_text | text | 5 | 1 | 213 | 600 |  |  |  | 3 |  |
| load_main\load_loading | text | 6 | 1 | parent()._center_width | 802 |  |  |  | 4 | strings()._loading |
| load_main\load_progress | image |  | 1 | parent()._center_width | 772 | 218 | 43 |  | 5 | Menus\Stats\stat_skill_level_ribbon_empty.dds |
| load_main\load_progress\load_progress_ribbon | image | 7 | 2 | 26 | 7 | me().user1 div() mul(193) | 20 |  | 1 | Menus\Stats\stat_skill_level_ribbon_full.dds |
| load_main\load_progress\load_progress_ribbon\load_t_ribbon_slider | image |  | 3 | parent().width sub(10) | -1 | 12 | 23 |  | 2 | Menus\Stats\stat_skill_level_ribbon_slider.dds |

#### LoadingMenu (`loading_bar_ingame_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| load_loading | text | 6 | 0 | parent()._center_width | 802 |  |  |  | 4 | strings()._loading |
| load_progress | image |  | 0 | parent()._center_width | 772 | 218 | 43 |  | 5 | Menus\Stats\stat_skill_level_ribbon_empty.dds |
| load_progress\load_progress_ribbon | image | 7 | 1 | 26 | 7 | me().user1 div() mul(193) | 20 |  | 1 | Menus\Stats\stat_skill_level_ribbon_full.dds |
| load_progress\load_progress_ribbon\load_t_ribbon_slider | image |  | 2 | parent().width sub(10) | -1 | 12 | 23 |  | 2 | Menus\Stats\stat_skill_level_ribbon_slider.dds |

#### BreathMenu (`breath_meter_menu.xml`)

| Widget (path) | type | id | nest | x | y | w | h | visible | depth | content |
|---|---|---|---|---|---|---|---|---|---|---|
| breath_progress | image |  | 0 | parent()._center_width | 72 | 418 | 64 |  | 5 | Menus\BreathMeter\Breath_Meter_empty.dds |
| breath_progress\breath_progress_ribbon | image | 2 | 1 | 11 | 11 | me().user1 div() mul(284) | 40 |  | 1 | Menus\BreathMeter\Breath_Meter_fill.dds |



### 32.6 NOT USED / 実体なしファイル（パース不能）

以下はファイル内容が「NOT USED」を示すコメントのみで、ウィジェット定義を一切持たない。
実装対象外であり、相当機能は別ファイルへ統合されている。

| ファイル | サイズ | 内容 | 代替実体 |
|---|---|---|---|
| `scroll_menu.xml` | 45 B | コメントのみ | `scroll_bar` プレハブ（§24.9 / §25.5）へ統合 |
| `birthsign_menu.xml` | 47 B | コメントのみ | `chargen\birthsign_menu.xml`（§32.3 BirthSignMenu） |
| `chargen\attributes_menu.xml` | 47 B | `<!-- NOT USED - SEE skills_menu.xml INSTEAD -->` | `chargen\skills_menu.xml`（§32.3 SkillsMenu） |
| `chargen\specilization_menu.xml` | 47 B | `<!-- NOT USED - SEE skills_menu.xml INSTEAD -->` | `chargen\skills_menu.xml`（§32.3 SkillsMenu） |

補足: `menu_labels.txt`(0 B) / `s.txt`(4 B) / 各 `vssver.scc` はレイアウト定義ではなく
ビルド管理補助ファイルのため対象外。

### 32.7 prefabs / 単体パース不可ファイル

`prefabs\` 配下の断片（`scroll_bar.xml`, `horiz_floating_scroll.xml`, `button_template.xml` 等）は
メニュー共通のプレハブで、単体ではメニューを構成しない（`<include>` で各メニューへ取り込む）。
trait 仕様は §24.9 / §25.5 に記載済みで、本節では個別表化しない。
Bethesda のプレハブ断片は `<image><include/>...<trait>...<rect>` の閉じタグ不整合を含むため、
単体パースは不可（レイアウト値は取り込み先メニュー側の上書き値が正）。

### 32.8 Android 移植向け確定値（依頼5 追加分）

1. **メニュー登録 ID**: 本章のメニューはすべて §30.5 の連番帯 0x3e9〜0x41b に属する。
   現時点で確定している ID は次のとおりで、残りの連番への割当は未解決である
   （メニュー生成テーブル `FUN_00582160` の全走査が未完のため）。

   | メニュー | id | 出典 |
   |---|---|---|
   | MessageMenu | 0x3e9 | §30.4.3 |
   | ContainerMenu | 0x3f0 | §31 |
   | AudioMenu | 0x3f9 | §26 / §30.7 |
   | VideoMenu | 0x3fa | §24 |
   | VideoDisplayMenu | 0x3fb | §24 |
   | GameplayMenu | 0x3fc | §26 |
   | LevelUpMenu | 0x403 | §31 |
   | RepairMenu | 0x40b | §31 |
   | QuickKeysMenu | 0x416 | §31.3 |
   | RechargeMenu | 0x419 | §31 |

   未解決分の確定は、`FUN_00582160`(MenuManager ctor) が構築するメニュー配列
   （正本グローバル `0x00b13974` / 件数 `0x00b13978`、§30.1）の走査で行う。
   本章の各メニュー表は ID ではなく **XML ルート名とウィジェット構成** を正とする。

2. **寸法・座標**: 各メニューの座標式は表の `x`/`y` 列が正本。式言語
   （`parent()` / `me()` / `screen()` / `sibling()` / `last()` / `first()` /
   `add()` / `sub()` / `div()` / `mul()`）の評価規則は §24.2 と同一。
   Android 側は式パーサを共通化して全メニューへ適用する。

3. **HUD 系**: HUDMainMenu / HUDInfoMenu / HUDReticle / HUDSubtitleMenu は
   ゲーム中の常時表示オーバーレイ。`visible` は実行時制御（`userN`）で切替わる。
   レイアウト値は表のとおり固定で、値そのものは動的供給。

4. **in-game 画面系**: InventoryMenu / MagicMenu / MagicPopupMenu / MapMenu /
   StatsMenu は探索中に開く非ポーズメニュー（§30.4 のフェード規則に従う）。
   行リストのスクロールは §31.7 と同じ「行 y = index * lineHeight - scrollOffset」に帰着。

5. **未検証**: 各メニューの実行時供給値（`userN` の実データ）は、対応する
   ゲームシステム章（Container / Magic / Quest 等）で確定する。本章は
   レイアウト確定までを範囲とする。


## 33. main 依頼分の追加解析（NPC ダメージ経路 / メニュー登録 ID / フェード / audio 残 / 設定消費者）

本章は main（9427ac74）から受領した §33 以降の解析依頼 5 件の結果である。
対象バイナリは §1 と同じ Steam 版 `Oblivion.exe`（md5 CDD2F0C5EFF198D4F26B7B5B54CE4930）。

### 33.1 依頼1: NPC からプレイヤーへのダメージ計算経路

#### 33.1.1 近接ダメージ入口と適用チェーン

NPC 近接攻撃のダメージは次の順でプレイヤー HP に届く。

| 段 | 関数 | VA | 役割 |
|---|---|---|---|
| 1 | `Actor::ApplyDamage`（vtable +0x3ac） | 0x005FEBF0 | 攻撃ヒット入口。対象抽出→ヒットメッセージ→適用呼出 |
| 2 | `Actor::ApplyDamageEffect`（vtable +0x2d4） | 0x005E46C0 | 効果オブジェクト解釈、抵抗適用、値減算 |
| 3 | Active Effects リスト管理 | 0x00488AA0 | magic-type 別テーブル引当 |
| 4 | `Actor::ModifyActorValue` | 0x005E2BE0 | AV 更新。AV==8(Health) かつ負値で死判定呼出 |
| 5 | 死判定（vtable +0x3b8） | 0x006034B0 | HP < 閾値 `_DAT_00a2f948` で死亡本体 `FUN_006005f0` |

- 入口 `FUN_005FEBF0`（6650B）は `param_4==0 || FUN_0041df00()==0` で対象を抽出し、ヒット方向ベクトルを
  `FUN_0053d4b0`/`FUN_005e6a40`/`FUN_006fcdc0` で計算した後、`(**(code**)(*param_1+0x2d4))(...)` を呼ぶ。
  適用後に `[+0x288](8)` で Health を読み、`FUN_00579b60` でヒットメッセージを発行する。
- `FUN_005E46C0`（520B, RET 0x10）は効果オブジェクト `param_2` の `+8->+4=='!'` で magic 判定し、
  減算経路は `fVar1=FUN_004849c0()`（効果値）、`fVar2=ABS(対象現値)`、delta=効果値-現値 として `FUN_00488AA0` へ渡す。
- `FUN_005E2BE0`（239B）は `if(param_2==8 && param_3<0.0) (**(vtable(*param_1)+0x3b8))(...)` で
  **Health AV の減算時にのみ死判定を起動**する。
- プレイヤー HP フィールドは Actor の AV 配列（Health は AV index 8）経由でアクセスする。
  移植側は AV[8] を HP として直接減算してよい（`+0x3b8` 死判定を AV 減算内で呼ぶこと）。

#### 33.1.2 ダメージ式（近接・AI・スキル・疲労・防具）

近接ダメージは合成関数 `FUN_00547070`（206B, Combat_CalcMeleeDamage）で算出する。

```
fVar5 = FUN_00547b90(スキル参照値, スケール)         // スキル→0..100 レーティング
param_5 = fDamageWeaponMult * 武器ダメージ
fVar3 = base + scale * (ratingA * 0.01)              // 技能項（clamp 0..100）
fVar4 = base + scale * (armor  / clamp0..100 * 0.01) // 防具項
fVar5 = (param_8==0) ? FUN_00547f00(疲労) : 1.0      // 疲労倍率
return fVar2 * fVar1 * fVar3 * fVar4 * fVar5 * param_7
```

- スキル参照値→レーティング: `FUN_00547b90`: `fVar1 = param_1 + param_2*_DAT_00b37390 + _DAT_00b37388` → 0..100 clamp。
- 疲労倍率: `FUN_00547f00`: `return _DAT_00b37530 - (1.0 - param_1) * _DAT_00b37538`。
- AI 攻撃: `FUN_00547140`（246B）は武器ダメージ(short)→`FUN_00547070`（近接）→
  `fAIMagicSpellMult * 魔法値` を加算→`fAIMeleeWeaponMult * (近接+魔法項)`。
- 防具レーティング合計: `FUN_00611FA0`（armor/clothing rating 合算）。

#### 33.1.3 難易度倍率（確定式）

`FUN_005E2560(attacker, damage, target)`（267B, float10 `__thiscall`, 戻=補正後ダメージ）:

```
fVar3 = damage;
if (target != 0 && *(float*)(DAT_00b333c4 + 0x734) != 0.0) {
    fVar2 = *(float*)(DAT_00b333c4 + 0x734) * _DAT_00b37b88;   // × fDifficultyDamageMultiplier(=10.0)
    if (playerDifficulty <= 0.0) fVar2 = fVar2 + _DAT_00a2f928; // +1.0 (double)
    else { if (fVar2 == 1.0) return damage; fVar2 = 1.0 / ABS(fVar2 - 1.0); }
    if (fVar2 != 0.0) {
        if (attacker == Player) { return (damage >= 0) ? damage/fVar2 : fVar2*damage; }
        if (target   == Player) { return (damage >= 0) ? fVar2*damage : damage/fVar2; }
        return damage;
    }
}
return fVar3;
```

- param_1=ECX(attacker)、param_2=[ESP+4](damage)、param_3=EDI([ESP+0x10]=target)。
- 難易度設定値は `Player+0x734`（`DAT_00b333c4 = Player`, 書き込み元は §32 で確定）。
- `_DAT_00b37b88` = `fDifficultyDamageMultiplier`（GMST, 既定 10.0）、`_DAT_00a2f928` = 1.0(double)。
- **Android 側の暫定式 `pow(6,(d-50)/50)` は誤り。** 実式は `playerDifficulty`（0..1 正規化に相当する
  ゲーム設定スカラー）を `DifficultyDamageMultiplier` 倍し、`<=0` なら +1.0、それ以外は
  `1/|x-1|` へ変換してから攻撃者/被攻撃者で乗除を切り替える。`x==1.0` は無補正。
- `FUN_005E2560` の呼出元は 3 件のみ:
  - `FUN_00699EB0`（418B）: 敵魔法効果→Health AV 合算→AI 攻撃見積り。
  - `FUN_006A86F0`（268B）: GUIscript Actor property、AV==8 の負ダメージ時のみ適用。
  - `FUN_005E58F0`: damage→FCHS→倍率→FCHS→vtable +0x330→`FUN_00613640`→集計 obj +0x10/+0xc へ FADD。

#### 33.1.4 魔法・遠距離

魔法ダメージは同じ `FUN_005E46C0`（効果オブジェクト経由）を通る。遠距離（弓/投射）は
`FUN_005FEBF0` のヒット対象抽出（`FUN_0041df00` = レイキャスト相当）を経て同一適用チェーンへ入る。
プレイヤー→NPC の攻撃は `FUN_00547070`/`FUN_00547140` を通り、既存 `calculateDamage` と一致することを確認した。

#### 33.1.5 Android 移植向け確定値

1. プレイヤー HP = Actor AV index 8。AV 減算は `ModifyActorValue(AV=8, 負値)` で行い、
   内部で死判定（HP < `_DAT_00a2f948`）を必ず呼ぶ。
2. 難易度倍率は §33.1.3 の実式を実装する（暫定 `pow(6,...)` を置換）。
3. 近接ダメージは §33.1.2 の合成式を実装する。防具項は 0..100 clamp 後の ×0.01。
4. NPC→プレイヤー経路は現状移植側に存在しないため、`FUN_005E46C0` 相当の
   「効果オブジェクト→AV 減算→死判定」を新設する。

### 33.2 依頼2: メニュー登録 ID の全割当

`FUN_00582160`（MenuManager ctor）が構築するメニュー配列は正本グローバル
`0x00b13974`（配列）/`0x00b13978`（件数）（§30.1）。§32.8 の確定分に、
MenuVtables 走査で得た vtable を突き合わせた結果を次に示す。

| メニュー | 登録 ID | vtable | 出典 |
|---|---|---|---|
| MessageMenu | 0x3e9 | — | §30.4.3 |
| ContainerMenu | 0x3f0 | — | §31 |
| PauseMenu | 0x3f5 | — | §22 / §32 |
| AudioMenu | 0x3f9 | — | §26 / §30.7 |
| VideoMenu | 0x3fa | — | §24 |
| VideoDisplayMenu | 0x3fb | — | §24 |
| GameplayMenu | 0x3fc | — | §26 |
| ControlsMenu | 0x3fd | — | §24.11 |
| LevelUpMenu | 0x403 | — | §31 |
| RepairMenu | 0x40b | — | §31 |
| QuickKeysMenu | 0x416 | — | §31.3 |
| RechargeMenu | 0x419 | — | §31 |
| SleepWaitMenu | — | 0x00a6d7c4 (nslots=15) | §33.5 |
| SkillsMenu | — | 0x00a6d71c (nslots=15) | MenuVtables |

MenuVtables による全メニュー vtable は 56 件。`MVT <addr> nslots=N <Name> [i]=FUN_xxx` 形式で
各スロットポインタが取得できる。ID との突き合わせは `FUN_00582160` の配列走査で確定する。

### 33.3 依頼3: メニュー開閉フェードの実装値

- フェードノードは 20 バイト。レイアウトは
  `[0]=fade_id`、`[1]=current`、`[2]=duration`、`[3]=prev`、`[4]=next`。
- 生成は `FUN_00584300(fadeNode, duration)`。`fade_id` は `FUN_005898f0` が算出する。
- trait は `0xfdb`/`0xfdc` の 2 系統。duration 既定値は 0.25（`explorefade`/`menufade` 共通）。
- 係数式（`FUN_006ad030` 内、`param_1+0x2f0`=current, `+0x2f8`=target/duration）:

```
local_420 = ABS(current - target)
if (_DAT_00a57604 <= local_420)
    fVar3 = current ± _DAT_00a73e80        // 線形ステップ
else
    fVar3 = duration - ((local_420 - _DAT_00a2faa0) + (local_420 - _DAT_00a2faa0)) * duration  // 放物線
```

  `_DAT_00a68610`/`DAT_00a3d65c` による別分岐あり。`+0xdc` の bit フラグで fade 状態を管理。
- `FUN_00588a70` は**メニューを閉じる時のノード挿入**を行い、暗転を逆再生させる
  （閉じ時に逆再生あり）。
- `FUN_00588bd0(menuObj, traitId)` は trait の float 値を取得する。
- メニュー表示中フラグは `0x00b3a6d4`。MenuManager シングルトンは `0x00b3a6e0`（`+0x130` にメニューリスト）。

#### Android 移植向け確定値

1. 暗転は全画面黒クアッドのアルファ = `current / duration` でよい。ただし
   §33.3 の放物線分岐（`local_420 < _DAT_00a57604`）ではイージングが入るため、
   精度を求める場合は放物線式を実装する。
2. `explorefade` は探索中の非ポーズメニュー、`menufade` はポーズ系メニューに使う
   （trait 0xfdb/0xfdc の 2 系統）。
3. フェードは `0x00b3a6d4`（メニュー表示中）でゲートする。

### 33.4 依頼4: §30.6 の残 2 点

#### 33.4.1 audio チャンネル 5 系統と `FUN_006aa1a0` の対応順序

`FUN_00595a20()`（設定適用）は `DAT_00b33398+0x24` のオブジェクトに対し
`FUN_00588bd0(0xfb5)` を 5 回呼び、各チャンネル値を次へ渡す。

| 順 | チャンネル | 格納先 |
|---|---|---|
| 1 | master | `[obj+0xb8]` |
| 2 | voice | `FUN_006aa1a0` |
| 3 | effect | `[obj+0xc4]` |
| 4 | foot | `[obj+0xbc]` |
| 5 | music | `[obj+0xc0]` |

`FUN_006aa1a0(obj, value, commit)`:

```
value = clamp(value, 0, 1)
value = value * [obj+0xb8]              // master 乗算
if ([obj+0xdc] & 1) {                   // dB モード
    if (value*value < 0.01f) return;    // 無音
    return (int)(log10(value*value * master) * 2000.0)
}
```

audio_menu.xml の行順は master, voice, effect, foot, music。`FUN_006ad030` が
`FUN_006aa1a0` を 6 回呼ぶのは、保存済み voice 音量を 6 回再適用するためである。

#### 33.4.2 `FUN_0066F420`（2410B）全文精読

先頭で `if (DAT_00b13228 != '\0') FUN_00466b70();` を実行する
（`bSaveOnTravel` が真なら移動時オートセーブを発行）。以降はセーブ/移動処理本体。
`FUN_004b7b40`（617B）末尾は
`if (DAT_00b13230 != '\0' && DAT_00b13228 != '\0' && ...) *(uint*)(DAT_00b33b00+0x18) |= 0x8000;`。

### 33.5 依頼5: 字幕・オートセーブの消費者（完全確定）

| グローバル | 設定 | 実行時消費者 | VA |
|---|---|---|---|
| 0x00b13200 | bGeneralSubtitles | 字幕描画（非0時に `FUN_0057acc0`） | 0x005BFB90 |
| 0x00b13208 | aDialogueSubtitles | 会話応答キャスト（距離判定後に字幕発行） | 0x0062A0E0 |
| 0x00b13210 | bCrosshair | crosshair 表示制御（trait 0xfb0/0xfb6） | 0x005A8710 |
| 0x00b13218 | bSaveOnRest | SleepWaitMenu 更新ハンドラ | 0x005D6A80 |
| 0x00b13220 | bSaveOnWait | SleepWaitMenu 更新ハンドラ | 0x005D6A80 |
| 0x00b13228 | bSaveOnTravel | 移動処理 | 0x004B7B40 / 0x0066F420 |

- `0x00b13208`（aDialogueSubtitles）の真の消費者は `FUN_0062A0E0`（621B, 会話応答キャスト）。
  `if (DAT_00b13208 != '\0' && *piVar4 != 0)` かつ距離 <= 2×基準で
  `FUN_0057acc0(*piVar4, param_1[0x88], 0, DAT_00a30634)` を実行（字幕発行）。
  `param_1[0x87]` は字幕残時間。
- **rest/wait の消費者は `FUN_005D6A80`**（SleepWaitMenu vtable `0x00a6d7c4` スロット[3] HandleClick ハンドラ。
  Ghidra は本関数を未認識のため DisasmRange で生命令を取得した）。

```
MOV AL, [ESI+0x4c]                        ; 休息種別フラグ
if (AL && [0x00b13218] != 0) || [0x00b13220] != 0:
    MOV ECX, [0x00b33b00]
    CALL 0x00466b70                       ; オートセーブ発行
```

  以降、`FUN_00588bd0(0xfb5)`、`FUN_009828c0`、`[0xb3b730]`/`[Player+0x590]` 設定、
  `FUN_005732d0(0xb3a6b0, 1, 1.0)` を実行する。
- **オートセーブ発行関数 = `FUN_00466b70(0x00b33b00)`。**

#### Android 移植向け確定値

1. 休憩/待機のオートセーブは SleepWaitMenu 更新ハンドラで、休息種別（rest/wait）に対応する
   トグルが真のとき発行する（セーブマネージャ obj = `0x00b33b00`）。
2. 移動オートセーブは移動処理先頭で `bSaveOnTravel` を判定して発行する。
3. 字幕は「一般字幕」と「会話字幕」で別経路。会話字幕は距離ゲート（<= 2×基準）付き。

### 33.6 Android 移植向け確定値（本章まとめ）

1. **NPC→プレイヤーダメージ経路を新設する**。入口は近接/魔法とも
   「効果値→`FUN_005E46C0` 相当→AV[8] 減算→死判定」の 4 段。死亡閾値は `_DAT_00a2f948`。
2. **難易度倍率を §33.1.3 の実式へ置換する**（暫定 `pow(6,...)` を廃止）。
3. **近接ダメージ合成式を §33.1.2 のとおり実装する**（技能項・防具項は 0..100 clamp 後 ×0.01、
   疲労倍率は `FUN_00547f00`）。
4. **メニュー開閉フェード**は 20B ノード（fade_id/current/duration/prev/next）、
   trait 0xfdb/0xfdc、duration 0.25。閉じ時は逆再生。精度が必要なら放物線イージングを実装。
5. **audio チャンネル順**は master, voice, effect, foot, music。
   `FUN_006aa1a0` は clamp→master 乗算→dB 変換（`log10(v^2*master)*2000`）。
6. **設定トグル消費者**は §33.5 の表のとおり。rest/wait は SleepWaitMenu 更新ハンドラ、
   travel は移動処理先頭、字幕は描画/会話応答キャスト。

---

## §34 メニュー登録 ID の全割当（依頼2 完了）

§32.8-4 の未解決項目を解消した。`FUN_00582160`（MenuManager ctor）が構築する
メニュー配列 `0x00b13974`（サイズ `0x00b1397a`、初期 capacity 1）に登録される全メニューに
ついて、**ID ↔ vtable ↔ XML ルート名**を確定した。

### 34.1 登録コンテナの実体

- コンテナ先頭 `0x00b13970` = C++ 動的配列テンプレート。
  - `+0x04` = 要素配列ポインタ（絶対配置 `0x00b13974`、要素 = メニューポインタ 4B）
  - `+0x08` = size（ushort）
  - `+0x0a` = capacity（ushort、絶対配置 `0x00b1397a`、初期 1）
  - `+0x0c` = 非 null 要素数（short）
- `FUN_004e4a10` = 配列 resize（`operator new`=`FUN_00401f00`、`operator delete`=`FUN_00401f20`）
- `FUN_0042bb90` = 要素アクセサ
- `FUN_00589b70(id)` = ID → vtable getter。`id - 0x3e9 <= 0x32` かつ
  `id < word[0x00b1397a]` のとき `*(int*)(*(int*)0x00b13974 + id*4 - 0xfa4)`（= index `id-0x3e9`）。
- `0x00b13974` 絶対参照 6 箇所: 0x57f363, 0x5836ae, 0x5836ee, 0x589b92, 0x5acb4b, 0xa24911。
- `0x00b1397a` 絶対参照 5 箇所: 0x57f35b, 0x5836a7, 0x5836e6, 0x589b82, 0x5acb43。

### 34.2 ID 空間

- ID 域は `0x3e9`(1001) .. `0x41b`(1051) = 51 スロット、うち 48 使用。
- **真の欠番は 4 個のみ**: `0x405`(1029), `0x407`(1031), `0x409`(1033), `0x41a`(1050)。
- `0x3ee`(1006) は欠番ではなく、`strings.xml` をロードする補助メニュー
  （`FUN_00586000`、ID 即値 `0x3ee` と `0x402` を含有）に割当済み。
- `TileMenu` のみ ID `0x38b`(907) で範囲外。UI タイル基底（非パネル）の特殊メニュー。

### 34.3 全メニュー対応表（確定値）

| ID | Menu | vtable | getID 関数 | ctor 関数 | XML |
|---|---|---|---|---|---|
| 0x3e9 | MessageMenu | 00a6ce5c | 005bc680 | FUN_005bc8b0 | Data\Menus\message_menu.xml |
| 0x3ea | InventoryMenu | 00a6c18c | 005a9ba0 | FUN_005ab5a0 | Data\Menus\Main\inventory_menu.xml |
| 0x3eb | StatsMenu | 00a6d9dc | 005d9d60 | FUN_005dcb70 | Data\Menus\Main\stats_menu.xml |
| 0x3ec | HUDMainMenu | 00a6bee4 | 005a6840 | FUN_005a6b00 | Data\Menus\Main\hud_main_menu.xml |
| 0x3ed | HUDInfoMenu | 00a6bdf4 | 005a4800 | FUN_005a4840 | Data\Menus\Main\hud_info_menu.xml |
| 0x3ee | (StringsMenu) | - | - | FUN_00586000 | Data\Menus\strings.xml |
| 0x3ef | LoadingMenu | 00a6c40c | 005ad370 | FUN_005adcf0 | Data\Menus\loading_menu.xml |
| 0x3f0 | ContainerMenu | 00a6b574 | 00597a80 | FUN_00599ee0 | Data\Menus\container_menu.xml |
| 0x3f1 | DialogMenu | 00a6b88c | 0059e570 | FUN_0059ed30 | Data\Menus\Dialog\dialog_menu.xml |
| 0x3f2 | HUDSubtitleMenu | 00a6c0dc | 005a8e20 | FUN_005a8e30 | Data\Menus\Main\hud_subtitle_menu.xml |
| 0x3f3 | GenericMenu | 00a6bd9c | 005a3cd0 | FUN_005a3ff0 | Data\Menus\Generic |
| 0x3f4 | SleepWaitMenu | 00a6d7c4 | 005d6950 | FUN_005d6d20 | Data\Menus\sleep_wait_menu.xml |
| 0x3f5 | PauseMenu | 00a6d03c | 005bda50 | FUN_005bda90 | Data\Menus\Options\pause_menu.xml |
| 0x3f6 | LockPickMenu | 00a6c73c | 005af300 | FUN_005af440 | Data\Menus\lockpick_menu.xml |
| 0x3f7 | OptionsMenu | 00a6cfac | 005bd640 | FUN_005bd680 | Data\Menus\Options\options_menu.xml |
| 0x3f8 | QuantityMenu | 00a6d15c | 005c0590 | FUN_005c05d0 | Data\Menus\quantity_menu.xml |
| 0x3f9 | AudioMenu | 00a6b29c | 005952f0 | FUN_00595380 | Data\Menus\Options\audio_menu.xml |
| 0x3fa | VideoMenu | 00a6a09c | 00587c10 | FUN_005deb80 | Data\Menus\Options\video_menu.xml |
| 0x3fb | VideoDisplayMenu | 00a6dccc | 005dda10 | 未同定 | (XML なし / video_menu 派生) |
| 0x3fc | GameplayMenu | 00a6bd0c | 005a3420 | FUN_005a3540 | Data\Menus\Options\gameplay_menu.xml |
| 0x3fd | ControlsMenu | 00a69ff4 | 005874f0 | FUN_0059ba40 | Data\Menus\Options\controls_menu.xml |
| 0x3fe | MagicMenu | 00a6c974 | 005b1f60 | FUN_005b3760 | Data\Menus\Main\magic_menu.xml |
| 0x3ff | MapMenu | 00a6cc9c | 005b7480 | FUN_005bb6c0 | Data\Menus\Main\map_menu.xml |
| 0x400 | MagicPopupMenu | 00a6ca54 | 005b3ec0 | FUN_005b3f00 | Data\Menus\Main\magic_popup_menu.xml |
| 0x401 | NegotiateMenu | 00a6cf0c | 005bd040 | FUN_005bd080 | Data\Menus\negotiate_menu.xml |
| 0x402 | BookMenu | 00a6b334 | 00595c30 | FUN_005962c0 | Data\Menus\book_menu.xml |
| 0x403 | LevelUpMenu | 00a6c264 | 005ac5a0 | FUN_005ace20 | Data\Menus\levelup_menu.xml |
| 0x404 | TrainingMenu | 00a6dc74 | 005dd300 | FUN_005dd4b0 | Data\Menus\training_menu.xml |
| 0x406 | ClassMenu | 00a6b49c | 00596ce0 | 未同定 | Data\Menus\Chargen\class_menu.xml |
| 0x408 | SkillsMenu | 00a6d71c | 005d56b0 | FUN_005d6390 | Data\Menus\CharGen\skills_menu.xml |
| 0x40a | PersuasionMenu | 00a6d0cc | 005be230 | FUN_005c01d0 | Data\Menus\dialog\persuasion_menu.xml |
| 0x40b | RepairMenu | 00a6d5b4 | 005d0e40 | FUN_005d2070 | Data\Menus\repair_menu.xml |
| 0x40c | RaceSexMenu | 00a6d38c | 005c4e10 | FUN_005ca010 | Data\Menus\CharGen\race_sex_menu.xml |
| 0x40d | SpellPurchaseMenu | 00a6d8cc | 005d88f0 | FUN_005d9590 | Data\Menus\dialog\spell_purchase.xml |
| 0x40e | LoadgameMenu | 00a6c6bc | 005ae4e0 | FUN_005aea60 | Data\Menus\Options\load_menu.xml |
| 0x40f | SaveMenu | 00a6d624 | 005d3310 | FUN_005d39a0 | Data\Menus\Options\save_menu.xml |
| 0x410 | AlchemyMenu | 00a6b1b4 | 005931b0 | FUN_00593810 | Data\Menus\dialog\Alchemy.xml |
| 0x411 | SpellMakingMenu | 00a6d864 | 005d7600 | 未同定 | Data\Menus\dialog\Spellmaking.xml |
| 0x412 | EnchantmentMenu | 00a6ba0c | 005a1670 | FUN_005a1ec0 | Data\Menus\dialog\Enchantment.xml |
| 0x413 | EffectSettingMenu | 00a6b92c | 0059fc20 | FUN_005a08e0 | Data\Menus\dialog\enchantmentsetting_menu.xml |
| 0x414 | MainMenu | 00a6cb1c | 005b5950 | FUN_005b6040 | Data\Menus\Options\main_menu.xml |
| 0x415 | BreathMenu | 00a6b404 | 00596510 | FUN_005965c0 | Data\Menus\breath_meter_menu.xml |
| 0x416 | QuickKeysMenu | 00a6d1f4 | 005c0ce0 | FUN_005c1290 | Data\Menus\Main\quickkeys_menu.xml |
| 0x417 | CreditsMenu | 00a6b784 | 0059c950 | FUN_0059d680 | Data\Menus\Options\credits_menu.xml |
| 0x418 | SigilStoneMenu | 00a6d664 | 005d4130 | FUN_005d5200 | Data\Menus\dialog\SigilStone.xml |
| 0x419 | RechargeMenu | 00a6d45c | 005ce810 | FUN_005ce840 | Data\Menus\recharge_menu.xml |
| 0x41b | TextEditMenu | 00a6a04c | 00587ab0 | FUN_005dcf20 | Data\Menus\Dialog\TextEditMenu.xml |
| 0x38b | TileMenu | 00a6af14 | 00590190 | - | (タイル基底・XML なし) |

### 34.4 Data\Menus\ XML 文字列（EXE 内 50 件、VA 付き）

`0xa68d7c` hud_reticle.xml / `0xa69078` safe_zone.xml / `0xa691d8` strings.xml /
`0xa69718` CharGen\skills_menu.xml / `0xa6973c` CharGen\race_sex_menu.xml /
`0xa69844` Options\video_menu.xml / `0xa69868` Options\save_menu.xml /
`0xa6988c` Options\pause_menu.xml / `0xa698b0` Options\options_menu.xml /
`0xa698d4` Options\main_menu.xml / `0xa698f8` Options\load_menu.xml /
`0xa6991c` Options\gameplay_menu.xml / `0xa69944` Options\credits_menu.xml /
`0xa69968` Options\controls_menu.xml / `0xa69990` Options\audio_menu.xml /
`0xa699b4` Main\quickkeys_menu.xml / `0xa699d8` Main\magic_popup_menu.xml /
`0xa69a00` Main\hud_subtitle_menu.xml / `0xa69a28` Main\hud_main_menu.xml /
`0xa69a4c` Main\hud_info_menu.xml / `0xa69a70` Dialog\dialog_menu.xml /
`0xa69a94` training_menu.xml / `0xa69ab4` sleep_wait_menu.xml / `0xa69ad4` repair_menu.xml /
`0xa69af0` quantity_menu.xml / `0xa69b10` negotiate_menu.xml / `0xa69b30` message_menu.xml /
`0xa69b4c` lockpick_menu.xml / `0xa69b6c` loading_menu.xml / `0xa69b88` levelup_menu.xml /
`0xa69ba4` container_menu.xml / `0xa69bc4` breath_meter_menu.xml / `0xa69be8` book_menu.xml /
`0xa69c04` dialog\Alchemy.xml / `0xa6a12c` Prefabs\%s / `0xa6b394` workbook.html /
`0xa6b53c` Chargen\class_menu.xml / `0xa6b974` dialog\enchantmentsetting_menu.xml /
`0xa6bc58` dialog\Enchantment.xml / `0xa6bdd8` Generic / `0xa6c238` Main\inventory_menu.xml /
`0xa6ca2c` Main\magic_menu.xml / `0xa6cdb8` Main\map_menu.xml /
`0xa6d12c` dialog\persuasion_menu.xml / `0xa6d4f8` recharge_menu.xml / `0xa6d6f0` dialog\SigilStone.xml /
`0xa6d8a0` dialog\Spellmaking.xml / `0xa6d9a0` dialog\spell_purchase.xml /
`0xa6dbd4` Main\stats_menu.xml / `0xa6dc48` Dialog\TextEditMenu.xml

### 34.5 Android 移植向け確定値

1. **VideoDisplayMenu(0x3fb) は専用 XML を持たない**。EXE の `Data\Menus\` 文字列 50 件に
   video_display 系は存在せず、`video_menu.xml` の派生パネルとして構築される
   （§24.11 の `user3`/`user4` はコード生成。別途 §24.7 参照）。
   → 移植側の `video_display_menu.xml` は独自実装でよく、元データとの一致義務はない。
2. **XML パスは大文字小文字混在**（`CharGen` / `Chargen`、`Dialog` / `dialog`）。
   移植側のパス解決は**大文字小文字を区別せず**引くこと。
3. ID は `0x3e9` 起点の連番。メニュー種別判定に ID を使う場合、
   `0x3ee`（strings）と `0x38b`（Tile）は**通常パネルと別扱い**にすること。

## §35 ファストトラベル実行経路とメッセージ確認ダイアログ（依頼2 補完）

§33.4.2 では `FUN_0066F420` の先頭断片のみ記載していた。本章では
**「マップ画面でマーカーをタップしてファストトラベルが成立するまでの全経路」**と、
その過程で使われる**確認ダイアログ（MessageMenu）の仕組みとローカライズ文言グローバル**を
実バイトまで確定した内容で補完する。

### 35.1 呼び出しチェーン全体（確定）

```
MapMenu 更新/操作
  └─ FUN_005bb880   MapMenu vtable 00a6cc9c[3]（マーカーヒットテスト、2296B）
       ├─ 005bb9a2 MOV EDX,[0x00b38d00]        ; "sNo"
       ├─ 005bb9a8 MOV EAX,[0x00b38cf8]        ; "sYes"
       ├─ 005bb9b7 PUSH 0x5b8dc0               ; コールバック関数ポインタ
       └─ 005bb9bd CALL 0x00579c10             ; 確認ダイアログ表示（ADD ESP,0x28 = 10 dword）
            └─ FUN_00579c10（215B）ShowMessageBox 系 varargs ディスパッチャ
                 ├─ 通常: FUN_005bc8b0（836B）= MessageMenu 表示の実体
                 └─ yes/no: FUN_005bcc00（162B）= 上記 ＋ trait 0x1772 を追加設定

ユーザーが Yes を選択した場合のみ
  └─ FUN_005b8dc0（509B）マーカー走査 → ヒットしたマーカーで
       ├─ 005b8fa9 MOV ECX,[0x00b333c4]        ; Player
       ├─ 005b8faf PUSH EDI                    ; marker
       └─ 005b8fb0 CALL 0x0066f420             ; ファストトラベル実行
```

- `FUN_005b8dc0` を **直接 CALL する箇所は 0 件**。唯一の参照は
  `005bb9b7 type=DATA in FUN_005bb880`（＝関数ポインタとして PUSH される引数）。
  `.rdata`（0xA68000〜0xB02000）全域で dword `0x005b8dc0` を検索してもヒット 0 件であり、
  **静的 vtable ではなく実行時に引数として渡されるコールバック**である。
- したがって **No を選ぶと `FUN_005b8dc0` が呼ばれないためファストトラベルは不成立**。

### 35.2 `FUN_005b8dc0`（509B）= マーカーヒット判定と実行

- ガード: `FUN_00578d70() == 1` かつ `FUN_00589b70(0x3ff)`（MapMenu）非 0。
- MapMenu のマーカーリスト（`+0xC4`）を走査し、各マーカーの
  `(**(code**)(*piVar1 + 0x174))()` で位置 3 float を取得 →
  マップ矩形で正規化 → `__stricmp` でセル名／ワールド名一致、
  さらに浮動小数座標の一致でヒット判定。
- ヒット時: `FUN_00588bd0(0xfa8)` / `FUN_0058ceb0(0xfa1, 1.0f)` /
  `FUN_00582160(0,1,1,0)` / `FUN_0057cfe0(1,0)` / `FUN_00583e60()` /
  `FUN_005821f0()` / `FUN_00583f40()` → `FUN_0066f420(piVar1)`。

### 35.3 `FUN_0066f420`（2410B）= ファストトラベル実行本体

- 署名: `void __thiscall FUN_0066f420(int *param_1, int *param_2)`
  - `param_1` = 実行主体（呼び出し元は `0x00b333c4`（Player）を ECX で渡す）
  - `param_2` = 目的マーカーオブジェクト
- 先頭ガード: `(**(code**)(*param_1 + 0x25c))() != 0` なら即 return。
- オートセーブ: `if (DAT_00b13228 != 0) FUN_00466b70();`（§33.4.2 参照）
- 座標・セル移動:
  `FUN_005f0810(param_2, &fStack_44, x, y, z)` → `FUN_004d8a30(x,y,z)` →
  `FUN_004dd4b0(ref, cell, worldspace)` → `FUN_004d8af0()`（現在セル取得）。
- 所要時間:
  `iVar5 = FUN_0046b250(0x3a)`（GMST）→ `fStack_40 = *(float*)(iVar5 + 0x24)`;
  `duration = fStack_40 * ((fStack_44 / fVar12) / _DAT_00a2f938)`;
  `if (bVar2) duration *= _DAT_00a2faa0;`
- フェードループ: `param_1[0x164]`（= +0x590）をカウントダウンしつつ
  `FUN_0057b950(0, _DAT_00a309f0 - (_DAT_00a309f0 * param_1[0x164]) / fStack_40)`（1 → 0）。
  ループ後に `[0x164] = 10` → `FUN_00676940(...)` → `[0x164] = 0`。
- 移動中フラグ: `*(byte*)(DAT_00b333c4 + 0x4b)` を 1 → 0 に、移動後 `+0x45 = 0`。
- 最終配置: `DAT_00b3a6d2` を 1→0 で挟み
  `FUN_0066f370(x, y, z, param_2[8], param_2[9], param_2[10], uVar16, 0)`。
  `param_2[8]`〜`[10]`（= +0x20..+0x28）はマーカーの回転 3 成分と推定。
- プレイヤー側で併せて使用: `+0x116` / `+0x4b` / `+0x45` / `+0x12c` /
  `+0x734`（難易度） / `+0x1E0`（`param_1[0x78]`） / `+0x590`（`param_1[0x164]`） /
  `+0x760`（`param_1[0x1d8]`） / `+0x764`（`param_1[0x1d9]`）。
- 末尾: `FUN_00679a70(); FUN_00677ec0(0, 0); (**(code**)(*param_1 + 0x2ec))();`
  `[0x1d9]` 非 0 なら `FUN_006b73e0()` → `FUN_00401f20(ptr)` → 両フラグを 0 に。

### 35.4 MessageMenu 確認ダイアログの仕組み

- `FUN_00579c10`（215B）= 確認メッセージボックス表示ヘルパー。内部で
  `FUN_00582160(0,1)`（MenuManager 取得）を 5 回呼び、`[+0x1c]` / `[+0x68]` の非 0 を確認した後、
  `FUN_00588bd0(0xfae) == 1.0f` の真偽で分岐:
  - 真 → `FUN_005bc8b0(...)`（通常メッセージ）
  - 偽 → `FUN_005bcc00(...)`（yes/no ラッパ）
- `FUN_005bc8b0(char *param_1 /*本文*/, undefined4 param_2, undefined1 param_3,
  char *param_4 /*ボタン文言*/, int *param_5 /*va_list*/)`（836B）= MessageMenu 表示の実体。
  - `FUN_00589b70(0x3e9)` で既存 MessageMenu を閉じる
  - `FUN_00582160(0,1)` → `FUN_00584980()`（フェード時間） → `FUN_005903e0()` →
    `FUN_00590420("Data\Menus\message_menu.xml")`
  - `FUN_009832e6(..., &PTR_PTR_00b13240, &PTR_PTR_00b13a74, 0)` と
    `(..., &PTR_PTR_00b0a018, &PTR_PTR_00b1328c, 0)` で trait テーブル取得。
    `[+0x2c]` / `[+0x30]` / `[+0x28]` が 0 なら失敗
    （文言: `"Message Menu Creation Failed... Are your menu and art resources up to date?"` @ `0xa6ceb8`）。
  - 本文が空 → `DAT_00b38e10`（"sDefaultMessage" =
    "DEFAULT MESSAGE TEXT"）、ボタン文言が NULL → 非表示（`FUN_0058ceb0(0xfa1, 1.0f)`）、
    空 → `DAT_00b38cf0`（"sOk" = "Ok"）、それ以外 → 指定値。
  - `param_5` はボタンリスト配列。4 ボタン目以降は `FUN_005bc5e0(iVar10)` で生成し、
    失敗時は `"Missing MessageMenu button"`。
  - 終盤 `FUN_0057de50(0xb)` でメニュー表示、return 1。
- `FUN_005bcc00`（162B）= `FUN_005bc8b0` を呼んだ後に trait `0x1772` を追加設定する薄いラッパ
  （yes/no 確認用）。`FUN_0057ea20(uVar3, 1.0f, 0.0f)`、`[+0x24] = 1`。

**MessageMenu の trait ID**

| trait | 意味 |
|---|---|
| `0xfde` | テキスト |
| `0xfa1` | 可視 / alpha |
| `0xfab` | フェード時間 |
| `0xfae` | フラグ（`*(char*)(iVar4+8) != 1`） |
| `0x1772` | yes/no ラッパ用追加設定 |

### 35.5 ローカライズ文言グローバル（全 9 件・実バイト確定）

静的初期化関数は `0x009f2960` 〜 `0x009f2a5a` に連続する小関数群 ＋ `0x009f2e20`。
各サイトは共通して次の命令列をとる。

```
PUSH <既定文言>
PUSH <キー>
MOV  ECX, <対象グローバル>
CALL 0x00419A70          ; ローカライズ文字列グローバル初期化
PUSH <テーブルエントリ>
CALL 0x00981FB4          ; atexit 登録（第1引数=終了時関数。V126 訂正）
POP  ECX
RET
```

| 対象グローバル | キー（arg1） | 既定文言（arg2） | 初期化サイト |
|---|---|---|---|
| `0x00b38ce0` | `0x00A60EB8` "sVideoChange" | `0x00A60EC8` "You must exit and restart Oblivion for the new resolution to take effect." | `0x009f2960`（CALL 0x419a70 @ 0x9f296f / 0x981fb4 @ 0x9f2979、テーブル `0x00A220E0`） |
| `0x00b38ce8` | `0x00A60F14` "sMustRestart" | `0x00A60F28` "You must exit and restart Oblivion for changes in resolution to take effect." | `0x009f2980`（@ 0x9f298b / 0x9f2999、`0x00A220F0`） |
| `0x00b38cf0` | `0x00A60F78` **"sOk"** | `0x00A60F7C` **"Ok"** | `0x009f29a2`（@ 0x9f29af / 0x9f29b9、`0x00A22100`） |
| `0x00b38cf8` | `0x00A60F80` "sYes" | `0x00A3DAE8` "Yes" | `0x009f29c2`（@ 0x9f29cf / 0x9f29d9、`0x00A22110`） |
| `0x00b38d00` | `0x00A60F88` "sNo" | `0x00A3DAF4` "No" | `0x009f29e2`（@ 0x9f29ef / 0x9f29f9、`0x00A22120`） |
| `0x00b38d08` | `0x00A60F8C` "sCancel" | `0x00A60F94` "Cancel" | `0x009f2a02`（@ 0x9f2a0f / 0x9f2a19、`0x00A22130`） |
| `0x00b38d10` | `0x00A60F9C` "sFor" | `0x00A325E8` "for" | `0x009f2a22`（@ 0x9f2a2f / 0x9f2a39、`0x00A22140`） |
| `0x00b38d18` | `0x00A60FA4` "sTo" | `0x00A60FA8` "to" | `0x009f2a42`（@ 0x9f2a4f / 0x9f2a59、`0x00A22150`） |
| `0x00b38e10` | `0x00A612B4` "sDefaultMessage" | `0x00A612C4` "DEFAULT MESSAGE TEXT" | `0x009f2e20` |

- `FUN_00419A70` = **ローカライズ文字列グローバル初期化関数**
  （呼び規約: `ECX` = 対象グローバル、スタック引数 2 = キー、既定文言）。
- `FUN_00981FB4` = **atexit ラッパ**（第 1 引数 = 終了時に呼ぶ関数（destructor thunk）、戻り値 0=成功 / -1=失敗。登録本体は `FUN_00981F78` = `_onexit`。第 1 引数の領域は `0x00A220E0` 〜 `0x00A22150`）。
  **訂正（V126 §6・V144 適用）**: 旧「初期化完了通知／登録関数（第 1 引数 = 動的初期化テーブル領域のエントリ VA）」は誤り。動的初期化テーブルを走査するのは `FUN_00981C6B` である（§70.10 の当該項目も本件で V126 により決着済み）。
- **重要（訂正）**: `0x00b38cf0` は "Message" ではなく **"sOk"（既定 "Ok"）** である。
  `0x00a612bc` の "Message" は別リテラル（本ブロックの対象外）。
- 参照数（絶対 dword）: `0x00b38cf0` = 65 / `0x00b38cf8` = 31 / `0x00b38d00` = 32 /
  `0x00b38d08` = 4 / `0x00b38d10` = 6 / `0x00b38e10` = 3。
  **いずれも .text からの絶対アドレス書き込みは 0 件**（BSS ＋ 実行時の静的初期化）。
  各グローバルで「アドレス値ロード」としてヒットするのは初期化サイト 1 件と
  動的初期化テーブル内の 1 件のみ。
- 副次メモ: `0x00b38cf8` のヒット一覧に VA `0x00A22111` が現れるのは、
  動的初期化テーブルの命令バイトを誤整列で拾ったものである
  （`0x00A22116` に `b9 f8 8c b3 00` が存在）。

**リテラル帯の並び（`0x00A60EF4` 〜 `0x00A60FB4`）**

```
"...ew resolution to take effect." / "sMustRestart" / "You must exit and restart Oblivion for c..."
"sOk" / "Ok" / "sYes" / "sNo" / "sCancel" / "Cancel" / "sFor" / "sTo" / "to" / "sGold"
```

`0x00A612B4` = "sDefaultMessage" / `0x00A612BC` = "Message" / `0x00A612C4` = "DEFAULT MESSAGE TEXT" /
`0x00A3DAE8` = "Yes" / `0x00A3DAF4` = "No" / `0x00A325E8` = "for"。

### 35.6 Android 移植向け確定値

1. **マップ操作の正しい挙動**: マーカータップ → 確認ダイアログ
   （本文 `"%s %s?"`、ボタン "sYes"/"sNo"、コールバック `0x5b8dc0`）→
   **Yes のときのみファストトラベル開始、No では何も起きない**。
2. **MessageMenu の既定文言**: 本文未指定 = "sDefaultMessage"
   （"DEFAULT MESSAGE TEXT"）、ボタン未指定 = **"sOk"（"Ok"）**。ボタンは 4 番目の
   配列要素から生成される（`FUN_005bc5e0`）。
3. **文言キー一覧（移植側のローカライズ表に登録すべきキー）**:
   `sOk` / `sYes` / `sNo` / `sCancel` / `sFor` / `sTo` / `sMustRestart` /
   `sVideoChange` / `sDefaultMessage`。
4. **ファストトラベル開始時に `bSaveOnTravel` 真なら自動セーブを 1 回発行**
   （`FUN_00466b70`、§33.4.2 と同一事実）。
5. **移動演出**: GMST `0x3a` の `+0x24`（秒）を基準に、
   距離比（`_DAT_00a2f938`）で duration を算出し、
   `param_1[0x164]`（+0x590）をカウントダウンしながら
   `FUN_0057b950` で画面フェード係数を 1 → 0 に落とす。
   移植側は「移動シーケンス中はプレイヤー入力を止め、`+0x4b` 相当の
   移動中フラグを立てる」挙動を再現すればよい。
6. **副産物（依頼3 のフットノート文言の出所）**: 解像度変更時の文言
   `sVideoChange` / `sMustRestart` の実体を本章で確定した
   （`0x00A60EB8` / `0x00A60EC8` / `0x00A60F14` / `0x00A60F28`）。
   video_display のフットノートはこの 2 キーを使う。


## §36 video_display 解像度リスト生成の完全仕様（依頼3・A3）

§30.3 / §26.9 で「コード設定」とだけ記していた `user4`（解像度テキスト）と
`user3`（フットノート表示可否）の生成元を確定した。解像度候補は **XML ではなく
Direct3D 9 のアダプタモード列挙から実行時に構築**される。

### 36.1 結論

1. 解像度リストは `VideoDisplayMenu`（ID `0x3fb`、vtable `0x00a6dccc`）の
   コンストラクタ `FUN_005dd960` ではなく、**基底 `Menu` の XML ロード経路で
   `FUN_005deb80`（VideoMenu 系 ctor、1499 バイト）が構築**する。
   `FUN_005deb80` の冒頭で `FUN_005de920()` を呼び、続けて
   Direct3D 9 のモード列挙ループを回す。
2. 列挙に使うのは **`IDirect3D9` の COM vtable**
   （`GetAdapterModeCount` / `EnumAdapterModes`）であり、
   `EnumDisplaySettings` は使っていない。
3. リストに載るのは **重複のない (幅, 高さ) のうち `幅 * 高さ >= 0x4B000`
   （= 307200 = 640x480 と等価以上）** のモードのみ。
4. 初期選択は **実適用中の解像度（`DAT_00b06c4c` / `DAT_00b06c50`、初期値
   640x480）と一致するノード**。見つからなければリスト先頭。

### 36.2 Direct3D9 シングルトン

| 項目 | 値 |
|---|---|
| `DAT_00b42154` | `IDirect3D9*`（BSS、初期値 0） |
| `DAT_00b42150` | `LoadLibraryA("D3D9.DLL")` の戻り HMODULE |
| `DAT_00b42158` | `GetProcAddress(h, "Direct3DCreate9")` の関数ポインタ |
| `DAT_00b42160` | 関連文字列／リソース（`FUN_00775f10` → `FUN_00401f20` で解放） |

生成 `FUN_00761df0`（109 バイト、遅延初期化）:

```
if (DAT_00b42158 == 0) {
    DAT_00b42150 = LoadLibraryA("D3D9.DLL");
    DAT_00b42158 = GetProcAddress(DAT_00b42150, "Direct3DCreate9");
}
if (DAT_00b42154 == 0)
    DAT_00b42154 = (*DAT_00b42158)(0x20);   // D3D_SDK_VERSION = 0x20
return DAT_00b42154;
```

破棄 `FUN_007645c0`（98 バイト）:

```
if (DAT_00b42154 != 0) {
    (**(code **)(*DAT_00b42154 + 8))(DAT_00b42154);  // IDirect3D9::Release()
    DAT_00b42154 = 0;
}
if (DAT_00b42160 != 0) { FUN_00775f10(); FUN_00401f20(DAT_00b42160); }
DAT_00b42160 = 0;
if (DAT_00b42150 != 0) FreeLibrary(DAT_00b42150);
DAT_00b42158 = 0;
FUN_00573880(0xb28e00);
```

- `+8` は COM 規約どおり **Release**（`+0`=QueryInterface、`+4`=AddRef）。
- 関連アドレス: 生成 `0x00761e33` / 破棄 `0x007645d2` / 生存確認 `0x007645c0`。

**IDirect3D9 COM vtable（オフセット → メソッド）**

| offset | slot | メソッド |
|---|---|---|
| 0x00 | 0 | QueryInterface |
| 0x04 | 1 | AddRef |
| 0x08 | 2 | Release |
| 0x0c | 3 | RegisterSoftwareDevice |
| 0x10 | 4 | GetAdapterCount |
| 0x14 | 5 | GetAdapterIdentifier |
| **0x18** | **6** | **GetAdapterModeCount** |
| **0x1c** | **7** | **EnumAdapterModes** |

### 36.3 列挙ループ（`FUN_005deb80` 冒頭）

```c
FUN_005de920();                              // 解像度テキスト初期化（後述）
uVar7 = (*GetAdapterModeCount)(DAT_00b42154, DAT_00b06c54, 0x16);
                                             // Adapter = DAT_00b06c54, Format = 0x16
if (uVar7 != 0) {
    uVar9 = 0;
    do {
        (*EnumAdapterModes)(DAT_00b42154, DAT_00b06c54, 0x16, uVar9, &mode);
        for (p = *(this + 0x104); ; p = *p) {
            if (p == 0) {                    // 末尾まで到達 = 重複なし
                if (0x4afff < (uint)(mode.h * mode.w))
                    FUN_005dea80(&mode);     // リスト先頭へ挿入
                break;
            }
            if (mode.w == p[2] && mode.h == p[3]) break;   // 重複 -> 挿入しない
        }
        uVar9++;
    } while (uVar9 < uVar7);
}
for (p = *(this + 0x104); ; p = *p) {
    if (p == 0) break;
    if (DAT_00b06c4c == p[2] && DAT_00b06c50 == p[3]) break;  // 実適用中を探す
}
*(this + 0x110) = (p != 0) ? p : *(this + 0x104);   // 現在選択ノード
FUN_005dead0();
```

| 定数 | 値 | 意味 |
|---|---|---|
| `0x16` | 22 | `D3DFMT_X8R8G8B8` |
| `DAT_00b06c54` | **0**（実測） | Adapter 番号。書き込み命令が無いため **0 固定** |
| `0x4B000` | 307200 | 最小面積（640x480 と等号で通過） |
| `DAT_00b06c4c` / `DAT_00b06c50` | 640 / 480（実測初期値） | 実適用中の幅 / 高さ |

`D3DDISPLAYMODE` は 16 バイトで `[+0]=Width` / `[+4]=Height` /
`[+8]=RefreshRate` / `[+0xc]=Format`。ループ側は先頭 8 バイトのみ参照する。

### 36.4 リスト構造（`NiTList<VideoRes>`）

| オフセット | 内容 |
|---|---|
| `this + 0x100` | `NiTList` オブジェクト本体（埋め込み） |
| `this + 0x104` | head ポインタ |
| `this + 0x108` | tail ポインタ |
| `this + 0x10c` | count |
| `this + 0x110` | 現在選択ノード |

ノードは 16 バイト: `[0]=next` / `[+4]=prev` / `[+8]=幅` / `[+0xc]=高さ`。
挿入は `FUN_005dea80(list, &res)` = **先頭挿入**（`NiTList` の vtable は
`0x00a6a08c`、アロケーター vtable は `0x00a69fe0`）。

### 36.5 テキスト生成とワイドスクリーン判定

`FUN_005dead0`（169 バイト）が `user4` を生成する。

```
sprintf(buf, "%d x %d", node[2], node[3]);
if ((uint)(h * 4) < (uint)(w * 3))          // 4:3 より横長 -> ワイド
    trait(0xfb1) = 2; else trait(0xfb1) = 1;
trait(0xfb2) = buf;                          // 解像度テキスト（user4）
if (widescreen) strcat(buf, "_widescreen");  // PTR_DAT_00a6dd24
```

| trait | 意味 |
|---|---|
| `0xfb1` | ワイド判定値（2 = ワイド、1 = 標準） |
| `0xfb2` | 解像度テキスト `"%d x %d"`（+ `_widescreen`） |
| `0xfb3` | 数値 / スライダー値（`FUN_005de920` が `"%dx"` を設定） |
| `0xfde` | テキスト（有効 / 無効は `0x00b38da0` / `0x00b38da8`） |
| `0xfaf` / `0xfb0` | スライダー min / max |
| `0x1772` | VideoMenu のトグル状態 |

`user3`（フットノート表示可否）は、解像度変更時のみ
`FUN_00579c10(sVideoChange, 0, 1, sOk, 0)` を出す経路で決まる。
`FUN_005ddaa0`（解像度適用本体、115 バイト）:

```c
FUN_00497c10(w, h);                                  // 設定グローバルへ書き込み
trait(0x1772) = committed;
FUN_00584740();                                      // メニュー閉じ
FUN_00579c10(sVideoChange, 0, 1, sOk, 0);            // 再起動要求ダイアログ
FUN_005ddca0();                                      // VideoMenu 再構築
```

`FUN_00497c10`（20 バイト）は `DAT_00b06c5c = w` / `DAT_00b06c64 = h` を
書くだけの設定グローバルセッター。**実適用値（`DAT_00b06c4c` / `0x50`）とは別物**
であり、実適用は次回起動時に行われる（これが sVideoChange の理由）。

### 36.6 固定解像度スイッチ（`FUN_005ddb70`, VideoDisplayMenu slot[3]）

切り替え操作 `4..8` は固定のプリセットを直接 `FUN_005ddaa0` へ渡す。

| 操作 | 幅 | 高さ |
|---|---|---|
| 4 | 800 | 600 |
| 5 | 1080 | 607 |
| 6 | 1024 | 768 |
| 7 | 1280 | 607 |
| 8 | 1280 | 720 |

`607` は 16:9 近似（1080x607 / 1280x607）のための値。

### 36.7 Android 移植向け確定値

1. **候補リストの作り方**: XML に解像度を書くのではなく、
   実行時にディスプレイモードを列挙して構築する。Android では
   `Display.getSupportedModes()` を `w * h >= 307200` かつ (幅, 高さ) 重複除去で
   フィルタすれば一致する。列挙順は D3D の列挙順（解像度昇順）に合わせ、
   挿入は先頭ではなく **昇順ソート** で代替してよい（表示順は同じ）。
2. **初期選択**: 現在の解像度と一致する項目。無ければ先頭。
3. **`w * h >= 307200` は等号通過**（640x480 は入る）。
4. **アダプタは 0 のみ**（マルチモニタ非対応）。Android もプライマリディスプレイ固定。
5. **解像度変更は「次回起動で適用」**。設定グローバル（`+0xc5c` / `+0xc64` 相当）に
   書くだけで、実適用値は別フィールド。変更時は「再起動が必要」ダイアログ
   （`sVideoChange` + `sOk`）を出し、VideoMenu を閉じる。
6. **ワイド判定は `h * 4 < w * 3`**。真なら `_widescreen` サフィックスの
   表示テキストを使う。
7. **Direct3D9 は不要**。移植側は D3D9 のライフサイクル（`FUN_00761df0` /
   `FUN_007645c0`）を再現する必要はなく、`VideoDisplayMenu.slot[3]` の
   プリセット値（800x600 / 1080x607 / 1024x768 / 1280x607 / 1280x720）だけ
   移植すれば挙動は一致する。

### 36.8 関連関数一覧（A3）

| 関数 | サイズ | 役割 |
|---|---|---|
| `FUN_00761df0` | 109 | Direct3D9 シングルトン遅延生成 |
| `FUN_007645c0` | 98 | Direct3D9 解放 / `DAT_00b42154` 破棄 |
| `FUN_005deb80` | 1499 | VideoMenu 系 ctor。冒頭で解像度列挙ループ |
| `FUN_005dea80` | 72 | `NiTList<VideoRes>` 先頭挿入 |
| `FUN_005de920` | 64 | `"%dx"` → trait `0xfb3` |
| `FUN_005dead0` | 169 | `"%d x %d"` + `_widescreen` → trait `0xfb2` |
| `FUN_005ddaa0` | 115 | 解像度適用本体（`FUN_00497c10` → 確認 → 閉じ） |
| `FUN_00497c10` | 20 | 設定解像度グローバルセッター |
| `FUN_005ddb70` | 211 | slot[3] 解像度確定 switch（プリセット 5 種） |
| `FUN_005dde20` | 125 | VideoMenu 閉じ＋`DAT_00b3b740` 設定 |

---

## §37 メニュー開閉フェードと入力抑制の実装詳細（A4）

§30.4 / §33.3 のフェード記述を、Ghidra デコンパイル結果と実バイト走査で
全面的に裏取りし直したもの。**§33.3 の `FUN_00588a70` の説明は誤り**（37.11 で訂正）。

対象関数（すべて `Oblivion.exe` 実測、VA は imagebase 0x400000 基準）:

| 関数 | サイズ | 役割 |
|---|---|---|
| `FUN_00584300` | 134 | フェードノード（20B）をリスト末尾へ追加 |
| `FUN_00583c30` | 180 | フェード更新本体（毎フレーム tick） |
| `FUN_00583cf0` | 86 | 対象のフェードノードをリストから除去＋解放 |
| `FUN_00584390` | 107 | メニュー「閉じ」のフェード要求 |
| `FUN_00584740` | 216 | メニューを実際に閉じる（親メニュー復帰付き） |
| `FUN_00587550` | 627 | メニュー ID 指定クローズ（4 ID のみフェード付き） |
| `FUN_00584880` | 221 | メニューの有効化／表示登録 |
| `FUN_00588a70` | 76 | 24B ノード生成＋対象 `+0x28` リストへ登録 |
| `FUN_00589980` | 277 | 汎用 trait／リスト値セッター |
| `FUN_00585190` | 115 | 閉じヘルパー |
| `FUN_00591ca1` | 144 | メニュー表示登録＋キー割当コンテナ登録 |
| `FUN_00584980` | 221 | メニューオフセット集計 |
| `FUN_005898f0` | 55 | 現在ルートメニュー取得 |

### 37.1 `explorefade` と `menufade` の使い分け

`menus/*.xml` のルート要素属性を全走査した結果（`tmp\bsa_misc_full\menus\`）。

**`menufade`（ポーズ系メニュー。ゲーム時刻を止める）**

| 値 | メニュー |
|---|---|
| `0.25` | `book` / `class` / `container` / `ingredient_select` / `levelup` / `recharge` / `repair` / `training` / `birthsign` / `skills` / `alchemy` / `enchantment` / `enchantmentsetting` / `sigilstone` / `spell_purchase` / `spellmaking` / `hud_main` / `hud_reticle` / `inventory` / `magic` / `map` / `quickkeys` / `safe_zone` / `stats` / `save` / `load` |
| `0.75` | `persuasion` / `dialog` |
| `0.15` | `hud_info` / `hud_subtitle` |
| `0.0` | `loading`（フェードさせない） |

**`explorefade`（探索中メニュー。ゲーム時刻は止めない）**

| 値 | メニュー |
|---|---|
| `0.25` | `lockpick` / `message` / `negotiate` / `quantity` / `sleep_wait` / `race_sex` / `texteditmenu` / `quest_added` / `skill_perk` / `test_menu` / `audio` / `controls` / `main` / `downloads` / `gameplay` / `load` / `options` / `pause` / `save` / `video_display` / `video` / `xcontrols` |

- **判定基準**: ポーズするか否か。`menufade` を持つのがポーズ系、
  `explorefade` を持つのが非ポーズ系。`hud_*` だけは別枠で `menufade`。
- **値は「秒（duration）」**。`FUN_00584300` の第 2 引数 `param_2` にそのまま入る。
- 移植側は XML の属性名をそのままキーとして読み、閉じ時も同じ値を使えばよい。

### 37.2 フェードノードのレイアウトと追加（`FUN_00584300`）

```
フェードノード（20 バイト = 0x14）
  +0x00  int   対象オブジェクト（Menu インスタンス）
  +0x04  float current   （進捗。初期 0.0）
  +0x08  float duration  （XML の menufade / explorefade 値。既定 0.001f）
  +0x0c  node* prev
  +0x10  node* next
```

処理順:

1. まず `FUN_00583cf0(param_1)` を呼び、**同一対象の既存ノードを除去**（重複防止）。
2. `FUN_00401f00(0x14)` で 20 バイト確保。
3. `[0]=0` / `[+0x4]=0` / `[+0xc]=0` / `[+0x10]=0` /
   `[+0x8]=DAT_00a37080`（= **0.001f**、既定 duration）に初期化。
4. `[0]=param_1`（対象）。`param_2 <= 0.0` なら 0.0 にクランプして `[+0x8]=param_2`。
5. **末尾に append**（先頭ではない）。`puVar3[+0xc] = 旧 tail`、
   `旧 tail->+0x10 = puVar3`、リスト tail を `puVar3` に更新。
6. `FUN_00584390` からは追加直後に `FUN_00583c30()`（フェード更新）を即 1 回呼ぶ。

リストの実体は MenuManager 経由で参照する:

```
MenuManager = *(int**)0x00b3a6e0
  リスト構造体 = *(void**)(MenuManager + 0x130)
    構造体 + 0x0c = tail
    構造体 + 0x10 = head
```

### 37.3 フェード更新本体（`FUN_00583c30`）

`__fastcall` で `ECX` = MenuManager。全ノードを先頭から走査し、毎フレーム進める。

```c
void FUN_00583c30(int menu_manager) {
  node* n = *(node**)(*(int*)(menu_manager + 0x130) + 0x10);   // head
  while (n != 0) {
    float cur = *(float*)(n + 0x04) + _DAT_00b33e9c;  // ★ 歩進量はグローバル float
    *(float*)(n + 0x04) = cur;
    float ratio = cur / *(float*)(n + 0x08);          // current / duration
    if (ratio < 1.0f) {                                // 未完了 → 次へ
      n = *(node**)(n + 0x10);
    } else {                                           // 完了 → ノード自動削除
      node* next = *(node**)(n + 0x10);
      *(node**)(*(int*)(n + 0x0c) + 0x10) = next;      // prev->next = next
      if (next == 0)
        *(int*)(*(int*)(menu_manager + 0x130) + 0x0c) = *(int*)(n + 0x0c);  // tail 更新
      else
        *(int*)(next + 0x0c) = *(int*)(n + 0x0c);      // next->prev = prev
      FUN_00401f20(n);                                 // 解放
      n = next;
    }
  }
}
```

実命令列（実測）:

```
00583c31  MOV EAX,[ECX+0x130]
00583c37  MOV ECX,[EAX+0x10]      ; head
00583c41  FLD  dword [ECX+0x4]
00583c44  FADD dword [0x00b33e9c] ; ★ 歩進量
00583c52  FST  dword [ECX+0x4]
00583c57  FDIV dword [ECX+0x8]
00583c5a  FCOMP ST2               ; 1.0 との比較
00583c66  FCOMP qword [0x00a2fc68] ; = double 0.0
00583ca9  MOV [EDX+0x10],ESI      ; prev->next
00583cb2  MOV [ESI+0xc],EAX       ; next->prev
00583cb5  CALL 0x00401f20         ; 解放
00583ccf  MOV EDX,[ECX+0xc]       ; tail
00583cd3  MOV [EAX+0xc],EDX       ; tail 更新
```

**確定事項**

1. **補間はリニア**。`current += 歩進量` のみで、イージング（S 字・放物線）は無い。
2. **完了判定は `ratio >= 1.0`**。`0x00a2fc68` は `.rdata` の `double 0.0`
   （`FCOMP` の後始末用）。実際の完了は `1.0` 側。
3. **完了したノードは自動的にリストから外れて解放される**。呼び出し側で
   明示的に消す必要はない（`FUN_00583cf0` は「追加時の重複除去」用）。
4. **全画面黒クアッドの描画はフェードモジュールには存在しない**。
   フェードノードは `current` / `duration` を持つだけで、暗転の描画は
   **消費者側**（HUD・メニュー描画）が `current / duration` をアルファに使う。
5. **歩進量はグローバル float 変数 `_DAT_00b33e9c`**（後述 37.9）。

### 37.4 フェードノードの除去（`FUN_00583cf0`）

```c
void FUN_00583cf0(int target) {
  node* n = *(node**)(*(int*)(DAT_00b3a6e0 + 0x130) + 0x10);  // head
  while (n != 0) {
    if (*(int*)n == target) break;      // [0] == 対象
    n = *(node**)(n + 0x10);            // next
  }
  if (n == 0) return;
  node* next = *(node**)(n + 0x10);
  *(node**)(*(int*)(n + 0x0c) + 0x10) = next;       // prev->next = next
  if (next != 0) *(node**)(next + 0x0c) = *(int*)(n + 0x0c);
  if (*(int*)(n + 0x10) == 0)                        // 末尾だった場合
    *(int*)(*(int*)(DAT_00b3a6e0 + 0x130) + 0x0c) = *(int*)(n + 0x0c);  // tail 更新
  FUN_00401f20(n);                                   // 解放
}
```

実命令列: `00583cf0 MOV EAX,[0x00b3a6e0]` → `00583cf5 MOV ECX,[EAX+0x130]` →
`00583cfb MOV EAX,[ECX+0x10]`（head）→ `00583d0a MOV EAX,[EAX+0x10]`（next）→
`00583d1a MOV [EDX+0x10],ECX` → `00583d22 MOV [ECX+0xc],EDX` →
`00583d3a MOV [EDX+0xc],ECX`（tail）→ `00583d41 JMP 0x00401f20`。
`FUN_00584300`（append）の完全な逆操作。

### 37.5 メニューの有効化（`FUN_00584880`）と trait `0xfa5` のゲート

```c
void __thiscall FUN_00584880(int* self, int flag) {
  self[1] = flag;                       // +0x4 = flag
  if (flag == 0) return;
  float v = FUN_00588bd0(0xfa5);        // trait 0xfa5 の float 値
  if (v != _DAT_00a69778 && v != _DAT_00a69770 &&
      v != _DAT_00a69768 && v != _DAT_00a69764) return;   // 4 種以外は登録しない
  int id = (**(code**)(*self + 0x34))();   // vtable slot[13] = getID
  self[5] = id;                            // +0x14 = getID
  int mm = FUN_00582160(0, 1);             // MenuManager 取得
  int id2 = (**(code**)(*self + 0x34))();
  FUN_0057d640(id2);                       // ID 指定で登録／アクティブ化
  if (*(int**)(mm + 0x9c) != self) {
    if (*(int*)(mm + 0x98) != 0) FUN_0058ceb0(0xfdd, 0);
    *(int*)(mm + 0x98) = 0;                // 直前メニュー
    *(int*)(mm + 0x9c) = 0;                // 現在メニュー
  }
}
```

実命令列: `0058488a MOV [ESI+0x4],EDI` → `00584893 PUSH 0xfa5` →
`0058489a CALL 0x00588bd0` → `0058489f FCOMP qword [0x00a69778]` →
`005848b8 FCOMP dword [0x00a69770]` → `005848d1 FCOMP qword [0x00a69768]` →
`005848ea FCOMP dword [0x00a69764]` → `005848f7 MOV EAX,[ESI]` →
`005848f9 MOV EDX,[EAX+0x34]` → `005848fe CALL EDX`（**slot 13 = getID**）→
`00584904 MOV [ESI+0x14],EAX` → `00584907 CALL 0x00582160` →
`0058491d CALL 0x0057d640` → `00584922 CMP [EDI+0x9c],ESI` →
`0058493a PUSH 0xfdd` → `0058493f CALL 0x0058ceb0` →
`00584944 MOV [EDI+0x98],0` → `0058494e MOV [EDI+0x9c],0` → `0058495a RET 0x4`。

**trait `0xfa5` の比較値は 4 種で、`.rdata` 上で float と double がオーバーラップ配置されている**:

| VA | 生 8 バイト | float として | double として |
|---|---|---|---|
| `0x00a69764` | `00 B8 BB 45 00 00 00 00` | **6007.0** | 6.7207e-315（無意味） |
| `0x00a69768` | `00 00 00 00 00 C0 59 40` | 3.40234375 / 0.0 | **103.0** |
| `0x00a69770` | `00 B0 BB 45 00 00 00 00` | **6006.0** | 6.7206e-315（無意味） |
| `0x00a69778` | `00 00 00 00 00 80 59 40` | 3.3984375 / 0.0 | **102.0** |

→ 実質の比較値は **6007 / 6006（float）と 103.0 / 102.0（double）** の 4 種。
trait `0xfa5` は「メニュー種別」を表す列挙（float 値として格納し、
`6006/6007` 系と `102/103` 系の 2 系統が存在する）。
**移植側はこの 4 値ゲートを再現する必要はなく**（内部登録の都合）、
「メニューを開く／閉じる」という外部挙動だけ合わせればよい。

### 37.6 メニューを閉じるときのフェード

**`FUN_00584390(this)`（閉じフェード要求、107B）**

- `this + 0x4 == 0` なら duration = `_DAT_00a41304` = **0.25f**。
- `this + 0x4 != 0` なら trait **`0xfdb`**、無ければフォールバック **`0xfdc`** の値。
- `FUN_00584300(this, duration)` でノード追加 →
  `this + 0x24 = 8`（メニュー状態＝閉じ開始）→ `FUN_00582160(0,1)` →
  **`FUN_00583c30()` を即 1 回呼ぶ**。
- 呼び出し元は `0x5843d0` の 1 箇所（`FUN_00584390` 自身は
  `FUN_00584740` 系から呼ばれる）。

**`FUN_00584740(this)`（実際に閉じる、216B）**

- trait `0xfa1` ガード（`_DAT_00a379b4` = **2.0f**）、trait **`0x1772`**（`2.0f`）、
  trait **`0xfdd`** を参照。
- `this + 0x14` = 親メニュー、`this + 0x24` = 状態（**8 = 閉じ開始 / 2 = 完了**）。

**`FUN_00587550(menu_id)`（ID 指定クローズ、627B）**

- **フェード付きで閉じるのは 4 つの ID のみ**: `0x3ff` / `0x3fe` / `0x3ea` / `0x3eb`。
- フェード無しで閉じる ID: `0x3ec` / `0x3ed` / `0x3f2` / `0x3ef` / `0x414` /
  `0x3f0` / `0x402` / `0x418`。

**閉じるときの逆再生（reverse）は存在しない。**
`FUN_00588a70`（24B ノード生成）は「**現在値から目標値へ向かう新しいフェードを
登録する**」ものであり、時間を逆に走らせる機構ではない。閉じ時は
「`current = 0` から開始し、`duration` 秒で 1.0 に到達する」ノードが
新規に追加される（`FUN_00584300` が `+0x4 = 0` / `+0x10 = 0` で初期化）。

### 37.7 現在ルートメニュー取得とオフセット集計

**`FUN_005898f0`（55B、呼び出し元 348 箇所）**

`+0x10`（= next / 親方向）チェーンを末端まで辿り、vtable slot[3]（`+0xc`）が
**`0x389`** を返すノードの **`+0x44`** を返す。

```
0058991b  CMP EAX,0x389
00589922  MOV EAX,[ESI+0x44]
```

= 汎用「**現在のルートメニュー取得**」。`0x389` は「ルート」を表す特殊 ID。

**`FUN_00584980`（メニューオフセット集計）**

- 除外 ID: **`0x400` / `0x3ed` / `0x3f2`**。
- 戻り値 = 「最大オフセット + `_DAT_00a3d0c0`（= double 2.0）」。
- 呼び出し元は 2 箇所のみ。

### 37.8 メニュー表示状態のフィールドと参照箇所

**MenuManager シングルトン `DAT_00b3a6e0`**（参照 15 箇所、Python 実測）:

| VA | 命令 |
|---|---|
| `00581b79` | `MOV [0x00b3a6e0],EBX`（生成） |
| `00582186` | 読出（getter） |
| `005821c8` | 読出 |
| `005821d2` | 読出 |
| `00583bbb` | 読出（フェード更新族） |
| `00583cc5` | 読出 |
| `00583cf1` | 読出（FUN_00583cf0 冒頭） |
| `00583d2d` | 読出 |
| `00583d52` | 読出 |
| `00583df1` | 読出 |
| `00583e32` | 読出 |
| `00583e4d` | **`MOV dword [0x00b3a6e0],0`（破棄）** |
| `00584355` | 読出（FUN_00584300 族） |
| `00584367` | 読出 |
| `00584378` | 読出 |

**フィールド配置**

| オフセット | 内容 |
|---|---|
| `+0x98` | **直前メニュー** |
| `+0x9c` | **現在メニュー**（`null` ならメニュー非表示＝ゲーム入力を受け付ける） |
| `+0x130` | フェード／メニューリスト構造体ポインタ（`+0x0c` = tail / `+0x10` = head） |

**メニュー表示中フラグ `DAT_00b3a6d4`（byte）**（参照 7 箇所）:

| VA | 命令 |
|---|---|
| `00572ee2` | `CMP byte [0x00b3a6d4],0` / `JNZ` |
| `0057cccb` | 1 をセット |
| `0057cd87` | 0 をセット |
| `00581b18` | 1 をセット |
| `00581b3d` | `MOV byte [0x00b3a6d4],...` |
| `005a586b` | `CMP byte [0x00b3a6d4],0` / `JNZ` |
| `00679a75` | `CMP byte [0x00b3a6d4],0` / `JNZ` |

`0x00b3a6e0 + 0x130`（= `0x00b3a810`）への**直接即値参照は 0 件**。必ず
`DAT_00b3a6e0` 経由で参照される（ポインタ間接）。

### 37.9 フェード関連の定数（実値一覧）

| VA | セクション | 実値 | 用途 |
|---|---|---|---|
| `0x00a37080` | .rdata | **0.001f** | フェードノードの既定 duration |
| `0x00a41304` | .rdata | **0.25f** | 対象なし時の閉じフェード duration |
| `0x00a379b4` | .rdata | **2.0f** | trait `0xfa1` / `0x1772` の通過値 |
| `0x00a2fc68` | .rdata | **double 0.0** | フェード完了しきい値（`FCOMP` の後始末） |
| `0x00a69764` | .rdata | **float 6007.0** | trait `0xfa5` ゲート |
| `0x00a69768` | .rdata | **double 103.0** | trait `0xfa5` ゲート |
| `0x00a69770` | .rdata | **float 6006.0** | trait `0xfa5` ゲート |
| `0x00a69778` | .rdata | **double 102.0** | trait `0xfa5` ゲート |
| `0x00a3f3e8` | .rdata | **double 10.0** | `FUN_00584980` オフセット |
| `0x00a3d0c0` | .rdata | **double 2.0** | `FUN_00584980` オフセット加算 |
| `0x00a31c80` | .rdata | **10.0f** | `FUN_00584980` オフセット |
| `0x00a309f0` | .rdata | **double 100.0** | `FUN_00584980` オフセット |
| `0x00a68fd0` | .rdata | **double -0.008** | `FUN_00584980` オフセット |
| `0x00a57604` | .rdata | **float 0.02** | フェード係数分岐しきい値 |
| `0x00a68fd0` | .rdata | double -0.008 | 同上 |
| `0x00a68610` | .rdata | **double 0.05** | フェード係数分岐 |
| `0x00a2faa0` | .rdata | **float 0.5** | フェード係数（放物線側） |
| `0x00a3d65c` | .rdata | **float 0.5** | フェード係数分岐 |
| `0x00b33e9c` | .data **BSS** | **float グローバル（初期 0）** | フェード `current` の歩進量 |

#### `_DAT_00b33e9c` の性質（Python バイト走査で確定）

- `0x00b33e9c` は **BSS**（`.data` の初期化済み領域は RAW `0x30c00` まで、
  VA に直すと `0x00b32c00`。`0x00b33e9c > 0x00b32c00`）。
- 即値 `9C 3E B3 00` を `.text` 全域（VA `0x401000` 〜 `0x9dc2be`）で検索した結果、
  **164 ヒット / 108 ラン**。前 2 バイト（ModRM）による命令分類:

| バイト | 命令 | 件数 |
|---|---|---|
| `D9 05` | `FLD dword [0x00b33e9c]` | 74 |
| `D8 25` | `FSUB dword [0x00b33e9c]` | 52 |
| `D8 05` | `FADD dword [0x00b33e9c]` | 21 |
| `D8 0D` | `FMUL dword [0x00b33e9c]` | 14 |
| `D8 35` | `FDIV dword [0x00b33e9c]` | 2 |
| `D9 1D` | `FSTP dword [0x00b33e9c]` | **1（唯一の書き込み）** |

- 参照は `0x4052a2` 〜 `0x9dc2be` に広く分散。最密クラスタ:
  `0x65f1a6〜0x65f5d8`(5) / `0x40db8d〜0x40deb1`(5) / `0x63a2ef〜0x63a528`(4) /
  `0x64d81e〜0x64dae4`(4) / `0x67174e〜0x67193f`(4) /
  `0x65ed83〜0x65edf6`(3) / `0x65ff43〜0x6601ec`(3) / `0x664d16〜0x664d5e`(3) /
  `0x5a85b7〜0x5a862b`(3) / `0x5a948d〜0x5a9570`(3)。
- `FUN_00583c30` 内の参照は `0x583c44`（`FADD`）**1 箇所のみ**。
- **書き込みが 1 箇所だけ**という事実は、これが「毎フレーム 1 回だけ注入される
  共有スカラー」であることを示す。用途の広さ（164 参照）から、
  **フレーム経過時間／時間スケール相当の共有グローバル**である可能性が高い。
  フェードはこの値で**線形に**進む。
- **注意**: 「フェード専用の歩進量」と断定はできない。§37 では
  「BSS の float グローバル。外部から毎フレーム注入され、フェードはこの値だけ
  進む」と扱う。移植側は `deltaTime` をそのまま使ってよい。
- `va2raw(0x583c30) = 0x183030` を再検算済み（VA 写像の検証）。

### 37.10 関連関数の詳細（A4 補足）

**`FUN_00588a70`（76B）— 24B ノード生成＋対象 `+0x28` リストへ登録**

```c
void FUN_00588a70(int target, int key, float a, float b, float dur) {
  node24* n = FUN_00401f00(0x18);     // 24 バイト
  n[0] = target;   n[1] = key;        // int キー
  n[2] = a;        n[3] = b;          // float
  n[4] = dur;                         // duration
  n[5] = *(int*)(target + 0x28);      // 旧 head
  *(int*)(target + 0x28) = n;         // 先頭挿入
  *(int*)(target + 0x2c) |= 0x80;     // フラグ立て
  FUN_00584300(target, dur);          // フェードノードも登録
}
```

**`FUN_00585190(this, flag)`（115B）**

trait `0xfa1` に `1.0f` を書き込み → `flag == 0` なら
`FUN_00584390()`（閉じフェード）→ `FUN_0057f9f0(0, 0xfdd, 0)` →
`FUN_00584980()`。

**`FUN_00591ca1(this)`（144B）**

`FUN_00584880` → `getID` → `+0x20` 設定 → trait `0xfa5` が
`102.0` / `103.0` のとき `+0x14 = getID` → `FUN_00584980()` → trait `0xfab` →
`FUN_0042bb90`（**ECX = `0x00b13970`** = 登録コンテナ、キー = `ID - 0x3e9`）。

**`FUN_00589980(this, key, type, value, extra)`（277B）**

汎用 trait／リスト値セッター。フェード本体からは直接呼ばれない。

### 37.11 §33.3 の訂正（`FUN_00588a70`）

§33.3 に「メニューを閉じるときの逆再生」と書いたが、**誤り**。
`FUN_00588a70` は「24 バイトのノードを生成して対象 `+0x28` のリスト先頭へ入れ、
`+0x2c |= 0x80` を立てたうえでフェードノードを登録する」関数であり、
**時間を逆走させる機構ではない**。

正しい閉じ挙動:

- 閉じ時は `FUN_00584390` → `FUN_00584300(target, duration)` で
  **`current = 0` の新しいノード**を追加する。
- したがって「閉じ」は「**現在値から目標値へ向かう新しい（順方向の）フェード**」。
- 逆再生（`duration` を負にする／`current` を減算する）コードは存在しない。

### 37.12 Android 移植向け確定値（§37）

1. **フェードは「対象オブジェクトごとの `current` / `duration` ペア」**。
   ノード 20B、`+0x4 = current`（0 から開始）、`+0x8 = duration`（秒）。
2. **毎フレーム `current += deltaTime`**、`ratio = current / duration`。
   **`ratio >= 1.0` で完了し、そのノードは破棄**。**イージング無し（リニア）**。
3. **閉じるときも同じ機構**。`current` を 0 に戻して新規ノードを追加する。
   **逆再生はしない**。
4. **duration は XML の `menufade` / `explorefade` 属性そのまま**。
   フォールバックは **0.25 秒**。属性 `0.0` の `loading` はフェードしない。
5. **ポーズするかどうかは `menufade`（ポーズ）/ `explorefade`（非ポーズ）で
   決まる**（XML 属性が正本）。
6. **全画面黒クアッドはエンジン側に無い**。暗転の描画は消費者側で
   `alpha = current / duration` を使う。移植側もフェード値だけ持って
   描画は HUD／メニュー側で行えばよい。
7. **「メニューが開いているか」の正本は `MenuManager + 0x9c`（現在メニュー）**。
   非 `null` ならメニューが開いている。`+0x98` は直前メニュー。
   補助フラグとして `DAT_00b3a6d4`（byte）がある。
8. **メニュー入力抑制**は `MenuManager + 0x9c`（および `DAT_00b3a6d4`）を
   見て、`ACTION_MOVE` をゲーム側へ渡す前に落とす実装で一致する
   （判定箇所は `0x00572ee2` / `0x005a586b` / `0x00679a75` の 3 箇所で
   `DAT_00b3a6d4` を `byte` 比較）。
9. **フェード付きで閉じるメニュー ID は 4 つのみ**:
   `0x3ff` / `0x3fe` / `0x3ea` / `0x3eb`。他は即時クローズ。
10. **trait `0xfa5` の 4 値ゲート（6006 / 6007 / 102.0 / 103.0）は
    エンジン内部のメニュー登録都合**。移植側で再現不要。

### 37.13 未確定事項（§37）

- `_DAT_00b33e9c` に書き込む唯一の `FSTP` 命令の VA（＝歩進量の供給元）。
  164 参照という広域性から共有グローバル（フレーム時間等）と推定しているが、
  供給元関数の特定は未了。
- `0x389`（ルートメニュー ID）の実体（どのメニュー種別か）。
- `FUN_00584980` のオフセット定数（`10.0` / `100.0` / `-0.008` / `2.0`）の使われ方。
- `0x00a6976c` = `3.40234375f` と `0x00a6977c` = `3.3984375f` の用途。
- `FUN_00582160(0, 1)` の 2 引数の意味。

## §38 メニュー ctor / dtor 実 VA 一括同定（A5）

### 38.1 手法

`D:\Cargo\Ghidra\scripts\VtHits.java`（自作）を作成し、`.text` 全域の命令を走査して
各メニュー vtable アドレスの即値（`MOV [reg], imm32`）参照箇所を検出した。各ヒットについて
所属関数エントリ・関数サイズ・基底 Menu ctor（`0x00584640`）呼出回数・基底 Menu dtor
（`0x00585330`）呼出回数を出力し、以下で自動判定した。

```
ctor84640 >= 1 かつ dtor85330 == 0  ->  その vtable の ctor
dtor85330 >= 1                      ->  その vtable の dtor（削除デストラクタ）
両方 0                              ->  基底 Menu を継承しないクラス、または補助 vtable
```

出力は `tmp\ghidra_vthits_clean.txt`（132 行、`HIT` 行 106 件）。EXIT=0、コンパイルエラーなし。
`HIT` は `vt=VT at=命令VA mn=ニーモニック fn=所属関数エントリ size=関数サイズ` 形式。

### 38.2 全メニュー vtable -> ctor / dtor 対応表

| メニュー / クラス | vtable | ctor VA | dtor VA |
|---|---|---|---|
| Menu | `0xa696dc` | `0x(基底) 00584640` | `0x(基底) 00585330` |
| (VideoRes NiTListBase 補助) | `0xa69fe0` | `0x-` | `0x-` |
| ControlsMenu | `0xa69ff4` | `0x005874a0` | `0x00587520` |
| (VideoRes 補助) | `0xa6a034` | `0x-` | `0x-` |
| TextEditMenu | `0xa6a04c` | `0x005879c0` | `0x00587a50` |
| (VideoRes NiTList 補助) | `0xa6a08c` | `0x-` | `0x-` |
| VideoMenu | `0xa6a09c` | `0x00587bc0` | `0x00587c60` |
| TileMenu | `0xa6af14` | `0x00590130` | `0x00591b70` |
| AlchemyMenu | `0xa6b1b4` | `0x00593050` | `0x005931c0` |
| AudioMenu | `0xa6b29c` | `0x00595150` | `0x00595350` |
| BookMenu | `0xa6b334` | `0x00595be0` | `0x00595c40` |
| BreathMenu | `0xa6b404` | `0x00596420` | `0x00596520` |
| ClassMenu | `0xa6b49c` | `0x00596ef0` | `0x00596c70` |
| ContainerMenu | `0xa6b574` | `0x00597a90` | `0x005978d0` |
| CreditsMenu | `0xa6b784` | `0x0059c960` | `0x0059c890` |
| DialogMenu | `0xa6b88c` | `0x0059e4e0` | `0x0059e580` |
| EffectSettingMenu | `0xa6b92c` | `0x0059f9b0` | `0x0059fc30` |
| EnchantmentMenu | `0xa6ba0c` | `0x005a1390` | `0x005a1680` |
| GameplayMenu | `0xa6bd0c` | `0x005a3310` | `0x005a3430` |
| GenericMenu | `0xa6bd9c` | `0x005a3be0` | `0x005a3c60` |
| HUDInfoMenu | `0xa6bdf4` | `0x005a4660` | `0x005a4810` |
| HUDMainMenu | `0xa6bee4` | `0x005a6780` | `0x005a6850` |
| HUDSubtitleMenu | `0xa6c0dc` | `0x005a8df0` | `0x005a9320` |
| InventoryMenu | `0xa6c18c` | `0x005a9b00` | `0x005a9bb0` |
| LevelUpMenu | `0xa6c264` | `0x005ac550` | `0x005ac5b0` |
| LoadingMenu | `0xa6c40c` | `0x005ad0d0` | `0x005adbc0` |
| LoadgameMenu | `0xa6c6bc` | `0x005ae450` | `0x005ae4f0` |
| LockPickMenu | `0xa6c73c` | `0x005af310` | `0x005af410` |
| MagicMenu | `0xa6c974` | `0x005b1f20` | `0x005b1f70` |
| MagicPopupMenu | `0xa6ca54` | `0x005b3d30` | `0x005b3ed0` |
| MainMenu | `0xa6cb1c` | `0x005b5f20` | `0x005b5870` |
| MapMenu | `0xa6cc9c` | `0x005b7360` | `0x005b7490` |
| MessageMenu | `0xa6ce5c` | `0x005bc450` | `0x005bc4a0` |
| NegotiateMenu | `0xa6cf0c` | `0x005bce40` | `0x005bd050` |
| OptionsMenu | `0xa6cfac` | `0x005bd580` | `0x005bd650` |
| PauseMenu | `0xa6d03c` | `0x005bd960` | `0x005bda60` |
| PersuasionMenu | `0xa6d0cc` | `0x005bdff0` | `0x005be240` |
| QuantityMenu | `0xa6d15c` | `0x005c04f0` | `0x005c05a0` |
| QuickKeysMenu | `0xa6d1f4` | `0x005c0b50` | `0x005c0cf0` |
| RaceSexMenu | `0xa6d38c` | `0x005c4e40` | `0x005c4bf0` |
| RechargeMenu | `0xa6d45c` | `0x005ce680` | `0x005ce6c0` |
| RepairMenuList | `0xa6d5a4` | `0x005d1000` | `0x005d0dd0` |
| RepairMenu | `0xa6d5b4` | `0x005d1000` | `0x005d0dd0` |
| SaveMenu | `0xa6d624` | `0x005d3290` | `0x005d3320` |
| SigilStoneMenu | `0xa6d664` | `0x005d3eb0` | `0x005d4140` |
| SkillsMenu | `0xa6d71c` | `0x005d5610` | `0x005d56f0` |
| SleepWaitMenu | `0xa6d7c4` | `0x005d6870` | `0x005d6960` |
| SpellMakingMenu | `0xa6d864` | `0x005d73c0` | `0x005d7610` |
| SpellPurchaseMenu | `0xa6d8cc` | `0x005d8900` | `0x005d8950` |
| StatsMenu | `0xa6d9dc` | `0x005d9ad0` | `0x005d9d70` |
| TrainingMenu | `0xa6dc74` | `0x005dd200` | `0x005dd310` |
| VideoDisplayMenu | `0xa6dccc` | `0x005dd960` | `0x005dda20` |
| MenuBGShader | `0xa8cfd4` | `0x007b1200` | `0x007b1c70` |

計 53 vtable。うち 48 件がメニュー本体、4 件が VideoRes 補助 vtable（`0xa69fe0` /
`0xa6a034` / `0xa6a08c` および `0xa69ff4` と同居する `0xa6a034`）、1 件が `MenuBGShader`。

### 38.3 判定規則の検証（既知 22 関数との一致）

手作業で同定済みだった 22 関数（AudioMenu / GameplayMenu / MagicMenu / SkillsMenu /
SleepWaitMenu / ClassMenu / ContainerMenu / RechargeMenu / VideoDisplayMenu /
SpellMakingMenu / LevelUpMenu / QuickKeysMenu）の ctor / dtor VA は、すべて上表と一致した。
したがって「ctor84640 呼出の有無」と「dtor85330 呼出の有無」による自動判定は妥当。

### 38.4 特殊ケース

- **基底 `Menu`（`0xa696dc`）**: ヒット先は `0x00584640`（ctor 自身、size=40）と
  `0x00585330`（dtor 自身、size=177）。自己参照のため ctor/dtor カウントは 0。
  基底 Menu ctor = `0x00584640` / 基底 Menu dtor（削除デストラクタ）= `0x00585330`。
- **`TileMenu`（`0xa6af14`）**: ctor44640 = 0。基底 Menu ctor を呼ばず、`0x00590130`
  （size=84）と `0x00591b70`（size=169）が vtable を設定する。前者が ctor、後者が dtor 相当と推定。
- **`MenuBGShader`（`0xa8cfd4`）**: `0x007b1200`（size=402）と `0x007b1c70`（size=358）が設定。
  Menu 系ではなく BG シェーダクラス。基底 Menu ctor / dtor は呼ばない。
- **`RepairMenuList`（`0xa6d5a4`）と `RepairMenu`（`0xa6d5b4`）**: 同じ ctor `0x005d1000` が
  両 vtable を設定する（リスト vtable は ctor 内で別途設定）。dtor は `0x005d0dd0` が両方を戻す。
- **VideoRes 補助 vtable**: `0xa69ff4`（ControlsMenu）の ctor `0x005874a0` の近傍で
  `0xa69fe0` / `0xa6a034` が設定される（`0x00587470` / `0x00587488` / `0x00587940`）。
  同様に VideoMenu ctor `0x00587bc0` が `0xa6a08c`（NiTList VideoRes）も設定する。
  `0x00587470` / `0x00587488` は Ghidra 未関数認識（`NOFN`）だが実在する小関数。

### 38.5 dtor の共通構造（全メニュー）

```asm
mov [esi], <vtable>          ; 自クラス vtable を再設定
call 0x00585330              ; 基底 Menu デストラクタ
test byte [esp+8], 1         ; 削除フラグ
call 0x00401f20              ; free（フラグ時のみ）
ret 4                        ; thiscall + 引数 1 個
```

一部（RechargeMenu / MagicMenu / SleepWaitMenu / ContainerMenu）は SEH フレーム付きで、
先に内部リストを解放してから基底 Menu dtor を呼ぶ。

### 38.6 Android 移植向け確定値

- メニュー実装クラスのコンストラクタ／デストラクタ対応が必要な場合は §38.2 の表を使う。
- 移植側のメニュー基底（`Menu` 相当）は `0x00584640`（ctor）／`0x00585330`（dtor）に対応。
  派生メニューの ctor は必ず基底 ctor を呼び、dtor は基底 dtor を呼ぶ。
- vtable スロット規約は §34.3 と §38.5 のとおり。slot 0 = 削除デストラクタ。
- `TileMenu` と `MenuBGShader` は基底 `Menu` を継承しないため、移植側でも共通 Menu 基底に
  載せないこと。


## §39 未文書化メニューのレイアウト（A7: Container / QuickKeys / LevelUp）

§28 で「未文書化」として列挙したメニューファミリーのうち、Phase 68（ゲームシステムと GUI）で
必要になる 3 種（ContainerMenu / QuickKeysMenu / LevelUpMenu）について、§24 / §25 / §26 と
同じ粒度（ウィジェット表）で XML レイアウトを確定する。
素材は `Oblivion - Textures - Compressed.bsa` 抽出物ではなく、`Menus` 系 BSA の
`tmp\bsa_misc_full\menus\` を使用した（`container_menu.xml` = 2529 行、
`quickkeys_menu.xml` = 329 行、`levelup_menu.xml` = 389 行）。
機械抽出は `tmp\cont_outline.txt`（148 要素のネスト構造）と `tmp\cont_props.txt`
（全要素プロパティ、1471 行）に保存した。

### 39.1 ContainerMenu（container_menu.xml）

ルート要素は `<menu name="ContainerMenu">`。vtable は `0x00a6b574`、ctor `0x00597a90`、
dtor `0x005978d0`（§38）。stackingtype / locus は XML 既定を使用する。

#### 39.1.1 menu 変数（初期値）

| trait | 初期値 | 意味 |
|---|---|---|
| user0 | 1 | 現在のタブ番号（1〜5） |
| user1〜user4 | -1 | タブ別ヘッダの選択状態 |
| user5 | 0 | 表示件数（リスト行数） |
| user6 | 0 | プレイヤー所持金 |
| user7 | true | コンテナ側パネル可視（false で所持品表示） |
| user8 | true | Take All 許可 |
| user9 | true | 値切り（haggle）許可 |
| user10 | 0 | 魔法ポップアップ X 座標 |
| user11 | "" | 相手 NPC 名 |
| user12 | 0 | 取引金額 |
| user13 | 0 | 現在の積載量 |
| user14 | 0 | 最大積載量 |
| user15〜user19 | 0 | 追加ヘッダの位置 |
| user22 | `screen().height - screen().cropy*2 - 240` | リスト高さ |
| user23 | `cont_background.depth` | 背景奥行き |
| user25 | false | 金移動アイコン可視 |

キーバインド: `xleft=cont_tabs_prev` / `xright=cont_tabs_next` / `xbuttonb=cont_button_exit` /
`xbuttonx=cont_button_take_all` / `xbuttony=cont_button_haggle`。

#### 39.1.2 主要ウィジェット（確定値）

属性の無い行は XML 既定値。`<expr>` は実行時式（コピー元 trait は備考に記載）。

| name | id | type | depth | x / y | w x h | visible / target | 備考 |
|---|---|---|---|---|---|---|---|
| cont_FocusBox | 14 | include | 1 | - | - | visible=false | `focus_box.xml` |
| cont_background | - | rect | - | - | - | - | 背景ルート |
| cont_background_2 | - | image | -15 | 720 / 0 | 128x854 | - | `Menus\Container\cont_box_background_2.dds` |
| cont_inv_background | - | image | 1 | 35 / 21 | 745x792 | `parent.alpha==0` | `Menus\Shared\shared_main_background_1.dds` |
| cont_inv_background_2 | - | image | - | 700 / (親) | 54x792 | - | 背景右端 |
| cont_page_5〜1 | - | rect | 5 | 18 / 539 | 791x176 | `user0==N` | `shared_0N_tab.dds`（5..1 タブの下地） |
| cont_tabs_prev | 7 | image | - | -1 / -1 | 1x1 | target=true | clicksound=5、タブ左移動 |
| cont_tabs_next | 8 | image | - | -1 / -1 | 1x1 | target=true | clicksound=5、タブ右移動 |
| cont_p5_tab〜cont_p1_tab | 5..1 | include | 6 | 553/417/279/141/1, y=610 | - | target=`user0!=N` | `page_tab.xml`、`inv_icon_tab_{misc,alchemy,apparel,weapons,all}.dds` |
| cont_border_top | - | image | 1 | 91 / 140 | 596x160 | - | `inv_border_top.dds` |
| cont_border_middle | - | image | - | 91 / 276 | 576x249 | - | `inv_border_middle.dds` |
| cont_border_bottom | - | image | - | 34 / 521 | 628x160 | - | `inv_border_bottom.dds` |
| cont_player_money_icon | - | image | 1 | 50 / 648 | 32x32 | - | `all_small_icons.dds` cropx=224 |
| cont_player_money_text | - | text | 1 | 42 / -5 | - | - | string=`user6`、justify=left、RGB=117,59,33 |
| cont_npc_money_icon | - | image | 1 | `<expr>` / 648 | 32x32 | `user9` | `all_small_icons.dds` cropx=224、sub=20 |
| cont_npc_money_text | - | text | 1 | 42 / -5 | - | `<expr>` | justify=left、RGB=117,59,33 |
| cont_npc_name | - | text | 1 | `<expr>` / -5 | wrap 300 | - | 1 行、justify=left、RGB=117,59,33 |
| cont_encumberance_icon | - | image | - | `<expr>` / 648 | 32x32 | locus | `all_small_icons.dds` cropx=32、sub=20 |
| cont_encumberance_text | - | text | - | 40 / -5 | - | - | string=`user13` |
| cont_encumberance_slash | - | text | - | `<expr>` / -5 | - | - | string=`/`、add=1 |
| cont_encumberance_max | - | text | - | `<expr>` / -5 | - | - | string=`user14`、add=1 |
| cont_button_take_all | 32 | include | 1 | `<expr>` / 810 | - | `<expr>` | `button_long.xml`、user0=`_takeall`、user20=`&xbuttonx;` |
| cont_button_haggle | 34 | include | 1 | `<expr>` / `<copy take_all.y>` | - | `<expr>` | `button_long.xml`、user0=`_haggle`、user20=`&xbuttony;` |
| cont_button_exit | 33 | include | 1 | `<expr>` / `<copy take_all.y>` | - | - | `button_short.xml`、user0=`_exit`、user20=`&xbuttonb;` |
| cont_scroll_bar | 11 | include | 150 | 675 / `<copy cont_window.y>` | h=`cont_window.height` | - | `vertical_scroll.xml`、user2=`<expr>`、sub=5 |
| cont_window | - | rect | 12 | 10 / 150 | 645x480 | locus | clipwindow=true |
| cont_pane | - | rect | - | 6 / `<expr>` | - | locus | mul=-81（リスト仮想スクロール位置） |
| cont_list_contents | 13 | rect | - | - | - | target=false | xlist=`&xlist;`、xup=`cont_p123_header_text.mouseover`、xscroll=`cont_scroll_bar.user5` |
| cont_item_template | - | template | - | - | - | - | 39.1.4 参照 |
| cont_select_frame | - | image | 10 | 272 / 729 | 287x86 | locus | `cont_select_frame.dds` |
| cont_select_frame_marker | - | image | 30 | `<expr>` / -3 | 128x95 | - | `cont_select_frame_marker.dds`、add=`<expr>` |
| cont_icon_inv_off | 42 | image | -2 | 53 / 4 | 86x78 | `user7` | `cont_icon_inv_off.dds` |
| cont_icon_inv_on | - | image | -2 | 53 / 4 | 86x78 | `cont_icon_inv_off.visible==false` | `cont_icon_inv_on.dds` |
| cont_icon_cont_off | 43 | image | -2 | 141 / 5 | 90x78 | `user7==false` | `cont_icon_cont_off.dds` |
| cont_icon_cont_on | - | image | -2 | 145 / 5 | 90x78 | `cont_icon_cont_off.visible==false` | `cont_icon_cont_on.dds` |
| cont_select_left | - | image | 6 | `<expr>` / 25 | 42x35 | `&xbox;` | `hud_xbox_lt.dds`、copy=0、add=56 |
| cont_select_right | - | image | 6 | `<expr>` / 25 | 42x35 | `&xbox;` | `hud_xbox_rt.dds`、sub=56 |

#### 39.1.3 タブヘッダ（2 系統 + 8 カテゴリヘッダ）

タブヘッダは 2 系統。`cont_headers_top`（rect）配下に
`cont_p123_header_top`（id=16、y=100、lte=3）と `cont_p4p5_header_top`（id=15、y=100、gte=4）を持つ。

**cont_p123_header（武器 / 防具タブ用、lte=3）**

| name | id | type | x / y | w x h | visible / 備考 |
|---|---|---|---|---|---|
| cont_p123_header_left | - | image | `<expr>` / `<expr>` | 35x17 | `shared_decor_blue_left.dds`、sub=55、div=2、add=6 |
| cont_p123_header_right | - | image | `<expr>` / `<expr>` | 35x17 | `shared_decor_blue_right.dds`、add=20、div=2 |
| cont_p123_header_text | 16 | text | 130 / 5 | - | target=true、clicksound=3、string=`<expr>`、font=3、RGB=51,79,142、justify=center、xright=`img1`、xdown=`cont_list_contents` |
| cont_p123_header_arrow | - | image | 23 / 0 | 32x32 | ソート方向矢印、`all_small_icons.dds` cropx=352、eq=true |
| cont_p123_header_img1 | 17 | image | 300 / 0 | 32x32 | locus、cropx=224、xleft=text、xright=img2、xdown=list_contents |
| cont_p123_header_img2 | 18 | image | 375 / 0 | 32x32 | cropx=32、xleft=img1、xright=img3a |
| cont_p123_header_img3a | 19 | image | 435 / 0 | 32x32 | eq=1、cropx=160、xleft=img2、xright=img3b |
| cont_p123_header_img3b | 19 | image | - | 32x32 | eq=2、cropx=128、xleft=img3a、xright=img3c |
| cont_p123_header_img3c | 19 | image | - | 32x32 | eq=3、cropx=96、xleft=img3b、xright=img4 |
| cont_p123_header_img4 | 20 | image | 495 / 0 | 32x32 | lte=2、cropx=256、xleft=img3c、xdown=list_contents |
| cont_p123_header_top | 16 | rect | 102 / 100 | - | lte=3、`_header_1..9` = `_weapons/_apparel/_apparatuses/_potions/_ingredients/_books/_keys/_stones/_misc`、`_headernum`=<expr>、mult=81 |

**cont_p4p5_header（錬金 / その他タブ用、gte=4）**

| name | id | type | x / y | w x h | visible / 備考 |
|---|---|---|---|---|---|
| cont_p4p5_header_left / right | - | image | `<expr>` / `<expr>` | 35x17 | `shared_decor_blue_left/right.dds` |
| cont_p4p5_header_text | 16 | text | 130 / 5 | - | target=true、string=`<expr>`、font=3、RGB=51,79,142 |
| cont_p4p5_header_arrow | - | image | 23 / 0 | 32x32 | cropx=352、eq=true |
| cont_p4p5_header_img1 | 17 | image | 300 / 0 | 32x32 | locus、cropx=224 |
| cont_p4p5_header_img2 | 18 | image | 375 / 0 | 32x32 | cropx=32 |
| cont_p4p5_header_img3 | 19 | image | 435 / 0 | 32x32 | cropx=96 |
| cont_p4p5_header_top | 15 | rect | 102 / 100 | - | gte=4、`_header_1..9` = `_alchemy/_apparatuses/_potions/_ingredients/_misc/_books/_keys/_stones/_misc`、mult=81 |

**カテゴリヘッダ 9 種（cont_*_header）** はすべて同一構造で、`visible`=式、`locus`、
`x=102`、`y=<expr>`、`mult=81`、`clips=true`。内部に `_left` / `_right`（image, depth=7,
35x17, `shared_decor_blue_left/right.dds`）、`_text`（text, x=130, y=35, font=3,
RGB=51,79,142, justify=center）、矢印 / アイコン群（`all_small_icons.dds`）を持つ。

| ヘッダ rect | 行 | テキスト trait | 矢印 cropx | 備考 |
|---|---|---|---|---|
| cont_weapon_header | 1158 | `_weapons` | 352 | 追加アイコン: cont_value_arrow/value_icon/weight_icon/damage_icon/health_icon |
| cont_apparel_header | 1289 | `_apparel` | 352 | - |
| cont_apparatus_header | 1399 | `_apparatuses` | 352 | img 3 枚 |
| cont_potions_header | 1522 | `_potions` | 352 | img 2 枚 |
| cont_ingr_header | 1646 | `_ingredients` | 352 | img 2 枚 |
| cont_book_header | 1746 | `_books` | 352 | - |
| cont_keys_header | 1866 | `_keys` | `Menus\Icons\icon_small_arrow.dds`(depth=10) | eq=5、and/or/onlyif 式あり |
| cont_stones_header | 1985 | `_stones` | - | - |
| cont_misc_header | 2108 | `_misc` | - | eq=5、and/or/onlyif 式あり |

カテゴリヘッダの `visible` ゲートは「現在タブ（user0）がそのカテゴリを含む場合のみ」。
`mult=81` はリスト 1 行の高さ（cont_item.height=81 と一致）で、行位置へスナップさせる。

また武器タブでは `cont_value_arrow` / `cont_value_icon`（cropx=224, x=300, y=30）/
`cont_weight_icon`（cropx=32, add=74）/ `cont_damage_icon`（cropx=160, add=64）/
`cont_health_icon`（cropx=256, add=64）が列ヘッダアイコンとなる。

#### 39.1.4 リスト行テンプレート（cont_item_template → cont_item）

`cont_item_template`（行 2423）は `cont_list_contents`（id=13）配下の `cont_item`
（rect, 行 2422）を 1 行として複製する。

| name | type | depth | x / y | w x h | visible / 備考 |
|---|---|---|---|---|---|
| cont_item | rect | 1 | 0 / `<expr>` | 650x81 | visible=`user8`、target=true、locus、alpha=0、listclip、gte、`repeatvertical=true`、focusinset=4、xlist=`&xitem;`、xup=`&prev;`、xdown=`&next;`、xscroll=`<expr>` |
| cont_equiped_marker | image | 2 | 7 / 7 | 635x64 | visible=`parent.user10`、alpha=160、`inv_equiped_marker_1.dds` |
| cont_item_icon | image | 3 | 5 / 7 | 64x64 | visible=`parent.user10 <sub> == false`、filename=`<expr>` |
| cont_item_over_icon | image | 3 | 5 / 7 | 64x64 | visible=`parent.user10`、filename=`<expr>`（重ね着アイコン） |
| cont_item_count | text | 5 | `<expr>` / `<expr>` | wrap 55 | justify=right、font=3、RGB=117,59,33、1 行、string=`<expr>`、sub=6 |
| cont_item_status | image | `<expr>` | `<expr>` / `<expr>` | `<expr>` | visible/`gt=0`、filename=`parent.user13`、copy=32、RGB 式、`_handonly`、eq=1 |
| cont_item_name | text | 3 | 80 / `<expr>` | wrap 280 | justify=left、RGB=117,59,33、2 行、string=`<expr>`、div=2 |
| cont_item_cost | text | 3 | 418 / `<expr>` | wrap 90 | justify=center、RGB=117,59,33、string=`<expr>`、div=2 |
| cont_item_weight | text | 3 | 496 / `<expr>` | wrap 64 | justify=center、RGB=117,59,33、div=2 |
| cont_item_damage | text | 3 | 556 / `<expr>` | wrap 70 | justify=center、RGB=117,59,33、div=2 |
| cont_item_health | text | 3 | 616 / `<expr>` | wrap 50 | justify=center、RGB=117,59,33、div=2 |

列 x 座標（コスト 418 / 重量 496 / ダメージ 556 / 耐久 616）は武器ヘッダの列アイコン
（value=300, weight=374, damage=438, health=502 + 幅 32）と対応する。行高 81 は
`mult=81` と一致。

#### 39.1.5 Android 移植向け確定値（ContainerMenu）

- ルート名 `ContainerMenu`、vtable `0x00a6b574`。
- リスト行の高さは **81 px**（`cont_item.height`＝全ヘッダの `mult`）。
- リスト領域は `cont_list_contents`（id=13）、スクロールは `cont_scroll_bar`（id=11、
  user2=expr、sub=5）。行カリングは `cont_window`（x=10,y=150,645x480, clipwindow=true）。
- タブは 5 枚（cont_p1_tab〜cont_p5_tab、id=1..5、y=610、x=1/141/279/417/553）、
  タブ切替は id=7（prev）/id=8（next）。
- ボタン: Take All=id 32、Exit=id 33、Haggle=id 34。
- 左右パネル切替アイコン: 所持品=id 42、コンテナ=id 43（user7 で排他）。
- 相手 NPC 表示系は user9/user11/user12、積載量は user13/user14。

### 39.2 QuickKeysMenu（quickkeys_menu.xml）

ルート要素は `<menu name="QuickKeysMenu">`。vtable は `0x00a6d1f4`、ctor `0x005c0b50`、
dtor `0x005c0cf0`（§38）。

#### 39.2.1 menu 属性

| 属性 | 値 |
|---|---|
| stackingtype | `does_not_stack` |
| alpha | 0 |
| locus | true |
| x / y | 0 / 0 |
| menufade | 0.25 |
| _global_alpha | 255 |

#### 39.2.2 主要ウィジェット（確定値）

| name | id | type | depth | x / y | w x h | visible / 備考 |
|---|---|---|---|---|---|---|
| quick_key_text | 6 | text | 11 | - | wrap 400 | font=2、string=`_quickkey`、justify=center、RGB=254,241,188、alpha=255 |
| Quick_key_selector | 7 | rect | - | 800 / 275 | `screen().width` x `screen().height` | target=true、locus、alpha=0、visible=true、user0..3 = 0/255/false/true |
| background_selector_image | - | image | - | -58 / -58 | 512x512 | visible=`parent.user2`、`Quick-Keys\background_paper.dds` |
| background_selector_image2 | - | nif | - | 200 / 200 | - | visible=`parent.user3`、`Quick-Keys\pc_background_paper_numbers.nif` |
| quick_key_1_image〜quick_key_8_image | 8..15 | image | 2 | `<expr>` / `<expr>` | 64x64 | filename は動的（空） |
| selector_image | - | nif | - | -235 / -90 | - | `Quick-Keys\quick keys.nif`、animation=`parent.user0 + me._animation_`、`_animation_1..8` = `0_`〜`7_` |

#### 39.2.3 8 スロットの座標（中心からの -w/2, -h/2 オフセット）

| スロット | x | y |
|---|---|---|
| 1 | 202 | 102 |
| 2 | 274 | 132 |
| 3 | 302 | 205 |
| 4 | 272 | 275 |
| 5 | 200 | 303 |
| 6 | 130 | 273 |
| 7 | 102 | 202 |
| 8 | 132 | 130 |

8 スロットは円形配置。`selector_image`（quick keys.nif）の animation 名は
`parent.user0 + me._animation_`（`_animation_N` = `"0_"`〜`"7_"`）で、選択中スロット
番号 user0（0〜7）に応じて対応アニメを選ぶ。

#### 39.2.4 Android 移植向け確定値（QuickKeysMenu）

- ルート名 `QuickKeysMenu`、vtable `0x00a6d1f4`、stackingtype=`does_not_stack`（他メニューと重ねない）。
- スロットは 8 個、アイコン id=8..15（64x64）、座標は 39.2.3 の表。
- `Quick_key_selector`（id=7）が放射状の当たり判定ラッパ。user0=選択インデックス、
  user1=alpha(255)、user2/user3=背景 2 種の可視フラグ。
- テキスト `_quickkey`（id=6）は font=2、中心揃え。
- 開閉フェードは `menufade=0.25`。

### 39.3 LevelUpMenu（levelup_menu.xml）

ルート要素は `<menu name="LevelUpMenu">`。vtable は `0x00a6c264`、ctor `0x005ac550`、
dtor `0x005ac5b0`（§38）。

#### 39.3.1 menu 属性・変数

| 属性 | 値 |
|---|---|
| class | `&LevelUpMenu;` |
| stackingtype | `no_click_past` |
| alpha | 0 |
| x / y | 0 / 0 |
| locus | true |
| menufade | 0.25 |

| trait | 初期値 | 意味 |
|---|---|---|
| user1 | false | 退出ボタン target |
| user2 | Descriptive text | 説明文 |
| user3 | "You have ascended to level x" | タイトル（レベル表記） |
| user4 | Filename | レベルアップ画像 |
| user5 | Attribute description | 選択属性の説明 |

`<xbuttonb><ref src="levelup_exit_button" trait="clicked"/></xbuttonb>`。

#### 39.3.2 主要ウィジェット（確定値）

| name | id | type | depth | x / y | w x h | visible / 備考 |
|---|---|---|---|---|---|---|
| levelup_background | - | include | 1 | centered | - | user0=1000、`generic_background.xml` |
| levelup_title | - | text | 4 | centered / 20 | wrap 900 | string=`user3`、justify=left、RGB=33,59,117 |
| levelup_description | - | text | 4 | - | wrap `parent.width-40` | string=`user2`、RGB=117,59,33 |
| levelup_instructions | - | text | 4 | - | wrap 900 | string=`_threeattributes`、RGB=33,59,117、font=3 |
| level_up_picture | - | image | 10 | 620 / - | 256x256 | filename=`user4` |
| levelup_attribute_description | - | text | 4 | - | wrap `level_up_picture.width + me._extend_text*2` | string=`user5`、RGB=117,59,33、font=3、`_extend_text`=60 |
| levelup_pane | 2 | rect | 5 | 30 / - | 540x536 | xlist=`&xlist;`、xright=`levelup_exit_button.mouseover` |
| levelup_exit_button | 1 | include | 6 | - | - | target=`user1`、`button_long.xml`、user20=`&xbuttonb;`、xdefault=`&xboxhint;`、xleft=`levelup_pane.mouseover` |

#### 39.3.3 リスト行テンプレート（levelup_template → levelup_item）

| name | id | type | x / y | w x h | visible / 備考 |
|---|---|---|---|---|---|
| levelup_item | 3 | rect | - | 450x67 | alpha=0、y=`me.listindex*67`、`_enabled_alpha`=`(user6 OR user0-1)*127+128`、xlist=`&xitem;`、xup=`&prev;`、xdown=`&next;` |
| levelup_item_coin | - | image | - | 32x32 | visible=`parent.user0`、`all_small_icons.dds` cropx=224（コイン/ボーナス印） |
| levelup_item_icon | - | image | 40 / - | 64x64 | filename=`parent.user5`、alpha=`parent._enabled_alpha` |
| levelup_item_text | - | text | 130 / - | wrap 300 | string=`parent.user4`、RGB=117,59,31 |
| levelup_item_value | - | text | 380 / - | - | string=`parent.user3`、RGB=33,59,117 |
| levelup_item_multiplier | - | text | 480 / - | - | string=`parent.user2`、justify=right、visible=`parent.user1` |
| levelup_item_selected | - | image | 115 / - | `parent.width-70` x 64 | visible=`parent.user0`、`inv_equiped_marker_1.dds` |
| levelup_item_mouseover_marker | - | image | 115 / - | `parent.width-90` | `dialog_selection_full.dds` |
| levelup_item_mouseover_marker_2 | - | image | `parent.width+55-me.width` / - | 104x64 | `dialog_selection_cut.dds` |

#### 39.3.4 Android 移植向け確定値（LevelUpMenu）

- ルート名 `LevelUpMenu`、vtable `0x00a6c264`、stackingtype=`no_click_past`
  （背面メニューへクリックを透過させない）。
- リスト行の高さは **67 px**（`levelup_item.height`）。
- 3 属性選択用アイテム（id=3）が選択対象。`_enabled_alpha = (user6 OR user0-1)*127+128`
  で「既に取得済み／取得可能」を 128..255 の不透明度に変換する。
- 退出は id=1（levelup_exit_button、`&xbuttonb;`）で `clicked` trait を呼ぶ。
- 開閉フェードは `menufade=0.25`。

### 39.4 未確認・残課題（A7）

- `container_menu.xml` の `cont_book_header` 以降（keys/stones/misc）の各 `_text` y 値、
  および `cont_item_status` の色式（red/green/blue の `<expr>` 実体）は式のコピー元が
  深く、静解析では確定できていない。移植側は RGB 既定（117,59,33 系）で代替可能。
- `cont_select_frame_marker` の `x=<expr>` / `cont_select_left/right` の `x=<expr>` は
  選択フレーム内の相対配置式で、確定には runtime 値が必要。
- QuickKeysMenu の `quick_key_N_image.filename`（動的）はアイテム割当て時に
  ゲーム側（`FUN_005c0b50` 系 ctor 以降）が設定する。XML には初期値が無い。
- Container / QuickKeys / LevelUp 以外の未文書化ファミリー（Recharge / Repair /
  TextEdit / generic / message 等）は §28 の vtable 一覧のみで、XML レイアウトは未解析。


## §40 ControlsMenu（0x3fd）ページ2 キー割当の確定値

§24.8 の ControlsMenu 記述を補強し、ページ2（CONTROL MAPPING）の全レイアウトと
キー割当リスト生成・デバイス切替・コマンドハンドラの switch 表を確定する。
対象 XML: `Data\Menus\Options\controls_menu.xml`（874 行 / 26,264 文字）。
解析対象: ControlsMenu vtable `0x00a69ff4`、ctor `0x005874a0`、dtor `0x00587520`、
生成・起動 `0x0059b9e0` / `0x0059ba40`、更新 `0x0059bd80`、コマンド `0x0059c5e0`、
補助 `0x0059b640` / `0x0059b670` / `0x0059b920` / `0x0059b980` / `0x0059c3f0` / `0x00587500`。

### 40.1 メニューレベル trait（menu 直下）

| trait | 値 | 意味 |
|---|---|---|
| `class` | `&ControlsMenu;` | メニュークラス（vtable 0x00a69ff4） |
| `stackingtype` | `&no_click_past;` | クリックは背後のメニューへ抜けない |
| `alpha` | `0` | メニュー全体は不可視（子が個別に alpha 指定） |
| `locus` | `&true;` | フォーカス可能 |
| `explorefade` | `0.25` | 非ポーズメニュー（探索中に開く）→ §37 の explorefade |
| `user0` | `1` | ページ番号（1=PAGE1、2=PAGE2） |
| `user1` | `controls_main_rect.height / controls_vertical_scroll.user8` | キー行1行の高さ（400/6 ≒ 66.7） |
| `user2` | `strings()._move` | 左スティック設定の表示文言（"Move"） |
| `user3` | `strings()._look` | 右スティック設定の表示文言（"Look"） |
| `user4` | `&true;` | true=normal / false=selected（ページ2の表示可否ゲート） |
| `user5` | コード設定 | 現在のデバイス名文字列（`FUN_0059b640` / `FUN_0059c3f0` が設定） |
| `red` / `green` / `blue` | `117` / `59` / `33` | 見出し文字色（茶） |
| `_button_buffer` | `50` | 画面端からのボタン余白 |

`controls_background`（30 行）は `generic_background.xml` を include し、画面中央寄せ。
`user0`=666（幅）、`user1`=580（高さ）。実効サイズ **666 x 580**。

### 40.2 PAGE 1（52〜383 行）確定値

`controls_page_1`（52 行）: width/height=`copy parent()`、x=0、y=0、locus=true、
`xbuttonb`=`ref controls_return_button_2 clicked`（ゲームパッド B で戻る）。

| 要素 | 行 | id | 型 | 主な確定値 |
|---|---|---|---|---|
| `controls_sensitivity_label` | 63 | `&generic;` | text | visible=`ControlsMenu.user0==1`、string=`strings()._mousesensitivity`、depth=7、RGB=ControlsMenu、x=スライダー中央、y=96 |
| `controls_sensitivity_slider` | 92 | **5** | image | include `horiz_floating_scroll.xml`、visible=label と同一、depth=5、y=label.y+label.height+12、user6=6（マーカー id）、user8=false（テキスト非表示） |
| `controls_sensitivity_slider_marker` | 119 | `&generic;` | image | target=true、depth=3、dialog_selection_full.dds、alpha=255*min(mouseover+slider._mouseover_any,1)、width=slider.width+120、height=64、x=slider.x-60、y=slider.y-18、locus=true |
| `controls_sensitivity_slider_marker_2` | 150 | - | image | depth=1、dialog_selection_cut.dds、width=104、height=64、x=parent.width-100 |
| `controls_invert_y_label` | 166 | `&generic;` | text | string=`strings()._inverty`、y=label.y+label.height+96 |
| `controls_invert_y_button` | 194 | **7** | rect | include `button_floating_2.xml`、depth=3、string=`strings()._onoff`、_center_x=label.x+label.width-32、_top=label.y-12 |
| `controls_swap_button` | 215 | **8** | rect | include `button_floating_2.xml`、depth=3、string=`strings()._swapstickcontrols`、_center_x=parent.width/2、_top=left_stick_label.y-me.height |
| `controls_left_stick_label` | 244 | - | text | string=`strings()._leftstick`、locus=true、y=invert_y_label.y+invert_y_label.height+96 |
| `controls_left_stick_setting` | 271 | - | text | string=`ControlsMenu.user2`、x=invert_y_button._center_x-me.width/2 |
| `controls_right_stick_label` | 302 | - | text | string=`strings()._rightstick`、locus=true、y=left_stick_label.y+left_stick_label.height |
| `controls_right_stick_setting` | 328 | - | text | string=`ControlsMenu.user3` |
| `controls_return_button_2` | 361 | **1** | image | include `button_long.xml`、depth=3、visible=`user0==1`、x=parent.width-me.width-_button_buffer、y=parent.height-me.height-25、clicksound=2、user0=`strings()._return` |

**ページ1の id 集合**: 1（Return2）、5（感度スライダー）、7（Invert Y）、8（Swap Sticks）。
`controls_swap_button`(8) はゲームパッド前提（`_swapstickcontrols`）で、PC でも表示される。

### 40.3 PAGE 2（392〜756 行）確定値

`controls_page_2`（392 行）: width/height=`copy parent()`、x=0、y=0、locus=true。

#### 40.3.1 DEVICE セクション（399〜513 行）

| 要素 | 行 | id | 主な確定値 |
|---|---|---|---|
| `controls_device_activate_highlight` | 400 | `&generic;` | target=true（マウスオーバー用の不可視ヒット領域） |
| `controls_device_toggle_floating` | 409 | - | visible=`left.mouseover>0 OR right.mouseover>0 OR activate_highlight.mouseover>0`、dialog_selection_full.dds、height=64、depth=3、x=`left.x - me()._buffer`、y=10、locus=true、`_buffer`=10。子 `effset_attribute_floating_end`（440 行、dialog_selection_cut.dds） |
| `controls_device_toggle_left` | 452 | **12** | **shared_arrow_left.dds**、124x36（前のデバイスへ） |
| `controls_device_text` | 474 | - | depth=3、visible=`ControlsMenu.user0==2`、justify=center、RGB=117,59,33、alpha=255、string=`ControlsMenu.user5`、y=20（現在のデバイス名） |
| `controls_device_toggle_right` | 497 | **13** | **shared_arrow_right.dds**、121x36（次のデバイスへ） |

デバイス名は `ControlsMenu.user5`（コード設定）。`user0==2`（ページ2）でのみ可視。

#### 40.3.2 MAIN RECT セクション（518〜657 行）

`controls_main_rect`（518 行）: target=true、depth=3、visible=`ControlsMenu.user0==2`、
x=(parent.width-me.width)/2、y=75、**width=538 / height=400**、alpha=0、clipwindow=true。

枠 5 枚（すべて `effset_attribute_frame_*.dds` 系）:

| 要素 | 行 | 確定値 |
|---|---|---|
| `controls_border_top` | 538 | x=0、y=0、width=parent.width |
| `controls_border_left` | 553 | x=0、y=32 |
| `controls_border_middle` | 567 | x=300、y=32 |
| `controls_border_right` | 578 | x=parent.width-32、y=32 |
| `controls_border_bottom` | 589 | x=0、y=parent.height-32、width=parent.width |

`controls_vertical_scroll`（602 行、include `vert_floating_scroll.xml`、**id=2**）:
x=parent.width。trait は user1=0（min）、user2=`list_pane.childcount - me().user8`（max）、
user3=1（step）、user4=5、user5=0（初期値）、user6=3、**user8=6（可視行数）**。
user7=現在値（624 行コメント）。

`controls_list_pane`（630 行、**id=4**）: alpha=0、locus=true、clips=true、width=parent.width、
height=`me().childcount * ControlsMenu.user1`、y=`0 - vertical_scroll.user7 * ControlsMenu.user1`、
`_left_edge_buffer`=10。651〜659 行コメントのとおり **子要素はコードがテンプレート
`controls_template` から生成**する（リスト行を XML に静的に持たない）。

#### 40.3.3 ボタンセクション（662〜717 行）

| 要素 | 行 | id | 主な確定値 |
|---|---|---|---|
| `controls_defaults_button` | 662 | **10** | include `button_long.xml`、visible=`user0==2 AND user4`、x=`ControlsMenu._button_buffer`、y=`return.y`、user0=`strings()._defaults`（既定に戻す） |
| `controls_more_button` | 678 | **9** | visible=`user0==1`、x=`defaults.x`、y=`return.y`、user0=`strings()._controls`（ページ1へ） |
| `controls_return_button` | 695 | **1** | visible=`user0==2 AND user4`、x=parent.width-me.width-_button_buffer、y=parent.height-me.height-25、clicksound=2、user0=`strings()._return` |

**id 1 は PAGE1 の Return2 と PAGE2 の Return で共有**（visible の `user0` 条件で排他）。
`user4` は「selected モード」＝キー再割当前の確認待ち状態。`user4==false` の間は
Defaults / Return が隠れ、選択中ボタンのみ操作可能。

#### 40.3.4 INSTRUCTIONS（719〜759 行）

`controls_instructions`（719 行、**id=11**）: visible=`ControlsMenu.user0==2 AND NOT ControlsMenu.user4`、
depth=3、justify=center、x=`parent().width/2`、y=`controls_defaults_button.y + (defaults.height - me().height)/2`、
alpha=255、RGB=ControlsMenu、wrapwidth=`parent().width - 32`。
**`string` プロパティを持たない**（本体文字列はコード（`FUN_0059c3f0` の trait 0xfde 等）
または親からの継承で供給される）。移植側はコード設定文言を別途用意する必要がある。

### 40.4 controls_template（762〜868 行）キー行テンプレート

`controls_template`（762 行）/ `controls_template_item`（763 行）:

| trait | 値 | 意味 |
|---|---|---|
| `x` | 0 | |
| `y` | `me().listindex * me().height` | 行の縦位置（listindex = 行番号） |
| `depth` | 1 | |
| `width` | `parent().width` | リストペイン幅 |
| `locus` | `true` | フォーカス可能 |
| `clips` | `true` | 行内クリップ |
| `target` | `true` | ヒット対象 |
| `repeatvertical` | `true` | **縦方向の繰り返しテンプレート**（行ごとに複製） |
| `user0` | `me().listindex` | 行 index |
| `user1` | `label string` | アクション名（"Move Forward" 等） |
| `user2` | `parent().width - 128` | ボタン（キー表示）の中央寄せ X |
| `user3` | `"key"` | PC 用キー名文字列 |
| `_left_edge_buffer` | `parent()._left_edge_buffer` | 左端余白の継承 |

子要素:

| 要素 | 行 | 確定値 |
|---|---|---|
| `controls_template_floating` | 795 | visible=`mouseover>0`（793 行コメント「コマンドが処理できない場合 xlist で親へ委譲」）、dialog_selection_full.dds、width=`parent().width-32`、height=64 |
| `effset_attribute_floating_end` | 810 | dialog_selection_cut.dds、width=104、height=64、x=`parent().width+8-me().width` |
| `controls_template_label` | 824 | depth=3、alpha=255、string=`parent().user1`、x=`parent()._left_edge_buffer`、y=12 |
| `controls_template_button` | 846 | depth=3、x=`parent().user2`、y=12、string=`parent().user3`、justify=center |

`xlist=true`（763 行の item 側）が「未処理コマンドを親へ委譲」する挙動の正体。
`controls_list_pane`（655 行コメント）の子はこのテンプレートからコード生成される。

### 40.5 キー割当リスト生成（FUN_0059ba40, 832B）

`FUN_0059ba40` は ControlsMenu の生成・起動関数。手順:

1. `FUN_00589b70(0x3fd)` で既存インスタンス取得 → あれば dtor。
2. `FUN_00582160(0, 1)` → **id 0x3fd を MenuManager に登録**。
3. `FUN_00590420("Data\Menus\Options\controls_menu.xml")` で XML パス指定。
4. `FUN_009832e6(...)` x2 → XML ロード。
5. **ウィジェット存在チェックループ**: `iVar5+0x28` から **13 個**のポインタを走査し、
   0 があれば `"Controls Menu Creation Failed..."` を出力して return 0。
   → offset 0x28〜0x5b が **13 個のウィジェットポインタ配列**（§40.8 参照）。
6. `FUN_00588bd0(0xfa5)` と `_DAT_00a69770/78` を比較 → `0xfab`（モード初期化）。
7. `0xfb3`（スクロール初期位置）を計算し 0 にリセット。
8. `FUN_0059b640` でデバイス名表示を初期化。
9. trait `0xfc9` = 1.0（条件付き）。
10. **キー割当リスト生成ループ（本関数の中核）**:
    ```
    for (iVar7 = 0; iVar7 <= 0x1d; iVar7++) {      /* 0..29（29 行） */
        if (FUN_0059b670(iVar7) == 0) continue;     /* 有効なキー index のみ */
        tmpl = テンプレート取得;
        if (tmpl == 0) continue;
        FUN_0058ceb0(0xfa8, 0x0e + iVar7);          /* 行 index = 14 + iVar7 */
        FUN_0058ceb0(0xfae, 行 index);              /* リスト行 index */
        FUN_0058ced0(0xfaf, (&DAT_00b399d0)[iVar7]); /* アクション名文字列 */
        trait 0xfca..0xfce をコピー;                 /* 色等の継承 */
    }
    ```
    末尾で `*(float*)(iVar5+0xdc) = FUN_00588bd0(0xfb1)`、
    `*(float*)(iVar5+0xe0) = FUN_00588bd0(0xfb2)`、`*(byte*)(iVar5+0xd4) = 1`。

**`FUN_0059b670(int idx)`（112B）**: `idx` が `{0..0x10}` または `{0x1a,0x1b,0x1c}` の
いずれかなら 1、それ以外 0。**キー index 0x1d（29）中、有効なものだけをリストへ載せる
フィルタ**（0x11〜0x19 と 0x1d を除外）。アクション名は `DAT_00b399d0[idx]`
（29 要素の文字列ポインタ配列、静的ファイル上は未初期化＝実行時書込）。

### 40.6 デバイス切替ロジック

#### FUN_0059b640(int param_1, byte param_2)（45B, __cdecl, RET 0x8）

```
if (param_1 != 0)
    FUN_0058ced0(0xfde, param_2 != 0 ? DAT_00b38da0 : DAT_00b38da8);
```
`param_1`=対象ウィジェット、`param_2`=0 なら `DAT_00b38da8`、非0 なら `DAT_00b38da0` の
文字列を trait `0xfde`（デバイス名表示）へ設定。

#### FUN_0059b920(int this)（88B, __fastcall, ECX=this）— デバイス順送り

`this[0x5c]`（offset 0x5c = 選択デバイス index）を +1 し、2 超なら 0 に戻す。
最大 3 回試行し、各 index 0/1/2 について `DAT_00b33398+0x20` の
+0x28（キーボード有無）/ +0x2c（マウス有無）/ +0x18f0（ゲームパッド有無）を検査して
**存在するデバイス index を採用**。成功時 true。

#### FUN_0059b980(int this)（93B, __fastcall）— デバイス逆送り

`FUN_0059b920` の逆。`this[0x5c]` を -1 し、0 なら 2 に戻す。成功時 true。

#### FUN_0059c3f0(int param_1, int param_2)（482B, __thiscall, RET 0x4）

デバイス確定・リスト再構築・INSTRUCTIONS 文字列更新の関数。挙動:

1. `*(param_1+0x34)+0x34` のリンクリストを走査し、`param_2` 以外のウィジェットに対し
   trait `0xfc9`=1.0、`0xfcc`/`0xfcd`/`0xfce`=`_DAT_00a2ffe8`（**=128.0f**）を設定。
2. `param_1[0x54]`（offset 0x150）と `param_1[0x58]`（offset 0x160）のウィジェットに
   `0xfc9`=1.0。
3. `param_1[0x2c]`（offset 0xb0）のウィジェットから `0xfb1`/`0xfb2` を読み
   `*(param_1+0xdc)` / `*(param_1+0xe0)` に保存し、`0xfb1`=0、`0xfb2`=1.0 に。
4. `0x00b39548 + 0x5c*4` の文字列（選択デバイス名）を小文字化し、
   `"%s %s %s"`（`0x00a6b774`）で `DAT_00b38ee0 / 小文字名 / DAT_00b38ee8` を連結
   → trait `0xfde` に設定。
5. `*(param_1+0xd8) = param_2`、文字列解放。

**`FUN_00587500(int param_1)`（26B, __cdecl, RET 0x4）**:
`if (param_1 - 1U < 0xd) return param_1 - 1; return 0xd;`
→ param_1（1..13）→ index 0..12、範囲外は 0xd。`FUN_0059c5e0` case 12/13 の分岐に使用。

### 40.7 コマンドハンドラ switch 表（FUN_0059c5e0, 630B）

`switch (param_2)`（1〜13、upper bound 0xc）。EAX = param_2 - 1。
`MOVZX EAX, byte ptr [EAX + 0x59c874]` → `JMP dword ptr [EAX*4 + 0x59c858]`。

バイトテーブル `0x59c874`（13 要素）:
`[0, 6, 6, 6, 6, 6, 1, 2, 3, 4, 6, 5, 5]`

分岐先テーブル `0x59c858`:

| case id | idx | 分岐先 | 動作 |
|---|---|---|---|
| 1 | 0 | `0x59c644` | 行 index `0xfae` 取得→0 なら 1.0 設定。else 時刻換算→XML 再ロード |
| 2,3,4,5,6 | 6 | `0x59c820` | 何もしない（末尾の `0xd < param_2` 判定へ） |
| 7 | 1 | `0x59c7f4` | サウンド3、`DAT_00b14f38` トグル、`FUN_0059b640` でデバイス切替 |
| 8 | 2 | `0x59c7a9` | サウンド3、`DAT_00b14ec8`↔`DAT_00b14ed8`、`DAT_00b14ed0`↔`DAT_00b14ee0` の2組スワップ、`0xd4`=1 |
| 9 | 3 | `0x59c78a` | サウンド1、`0xfae`=1.0（先頭行へ） |
| 10 | 4 | `0x59c6a8` | サウンド1、選択デバイス名を小文字化し `"%s %s %s?"` 確認ダイアログ `FUN_00579c10(&LAB_0059b8c0, ...)` |
| 11 | 6 | `0x59c820` | 何もしない |
| 12,13 | 5 | `0x59c751` | サウンド1、`FUN_00587500(param_2)` が 0xb なら `FUN_0059b980`、else `FUN_0059b920`。成功なら `0xd4`=1、失敗なら `0x59c699`=XML再ロード+画面更新 |

末尾: `if ((0xd < param_2) && (*(char*)(param_1+0xe4) == 0)) FUN_0059c3f0(param_3);`
→ **14 以上のコマンドは `FUN_0059c3f0` へ委譲**（`param_1+0xe4`=0 の条件付き）。

**Android 向け対応付け**:
- id 7 = デバイス切替トグル（`0x3fd` 内部フラグ）
- id 8 = 軸（左右スティック）入替
- id 9 = リスト先頭へ
- id 10 = 「このデバイスに割り当てますか？」確認ダイアログ
- id 12 / 13 = 前 / 次のデバイス（`FUN_00587500` で 12→11 が 0xb なので **id 12 が逆送り**）
- id 11 = INSTRUCTIONS 表示中は無動作

### 40.8 ControlsMenu フィールドオフセット表（ctor FUN_005874a0）

ctor は Menu 基底 ctor → vtable 設定後:
`_memset(param_1+10, 0, 0x34)`（**offset 0x28**、13 dword）、
`_memset(param_1+0x18, 0, 0x74)`（**offset 0x60**）、
`param_1[0x17] = 0xff`（offset 0x5c）、
`*(byte*)(param_1+0x35) = 0`（0xd4）、`param_1[0x36] = 0`（0xd8）、
`*(byte*)(param_1+0x39) = 0`（0xe4）。

| offset | 型 | 意味 |
|---|---|---|
| 0x28〜0x5b | Widget*[13] | **13 個のウィジェットポインタ**（生成時存在チェックの対象） |
| 0x5c | int | 選択デバイス index（初期 0xff、0=キーボード / 1=マウス / 2=ゲームパッド） |
| 0x60〜0xd3 | - | 内部作業領域（0x74 バイト） |
| 0xd4 | bool | キー割当更新フラグ（1=要更新） |
| 0xd8 | int | 確定デバイス種別（`FUN_0059c3f0` の param_2） |
| 0xdc | float | trait 0xfb1 退避値（`FUN_00588bd0(0xfb1)`） |
| 0xe0 | float | trait 0xfb2 退避値（`FUN_00588bd0(0xfb2)`） |
| 0xe4 | bool | 委譲ゲート（0 のとき 14 以上のコマンドを `FUN_0059c3f0` へ） |

**補足**: `FUN_0059bd80`（1629B、更新）は冒頭で `0xd4` を判定し、
選択デバイス名を `0xfb3`、キー状態バイトを
`*(byte*)(iVar11*0x1d + (*(DAT_00b33398+0x20)) + iVar7 + 0x1b70)`
（**デバイス index x 0x1d ストライド**）から読む。キー名解決は
iVar11==0→`(&DAT_00b39578)`（238 要素キーボード名）、
iVar11==1→`(&DAT_00b39554)`（9 要素マウス名）、
iVar11==2→ゲームパッド `"%s %d"` または `(&DAT_00b398b0 + uVar10*4)`。
`DAT_00b14ed0 == 1` なら `0xfb0 = DAT_00b38ec0` / `0xfb1 = DAT_00b38eb8`、else 逆。

### 40.9 Android 移植向け確定値

- **ControlsMenu id = 0x3fd**、vtable `0x00a69ff4`、XML `Data\Menus\Options\controls_menu.xml`。
- **メニューレベル**: `no_click_past`、alpha=0、locus=true、**explorefade=0.25**（非ポーズ）、
  背景 666x580、`_button_buffer`=50、文字色 RGB=(117,59,33)。
- **PAGE 1 id**: 1（Return2）/ 5（感度スライダー）/ 7（Invert Y）/ 8（Swap Sticks）。
- **PAGE 2 id**: 1（Return、user4 必須）/ 2（縦スクロール）/ 4（リストペイン）/
  **9（Controls ボタン、user0==1）** / **10（Defaults、user0==2 かつ user4）** /
  **11（INSTRUCTIONS、user0==2 かつ NOT user4）** / **12（前デバイス）** / **13（次デバイス）**。
- **スクロール**: min=0 / max=`list_pane.childcount - 6` / step=1 / user4=5 / user6=3 /
  **可視行数 user8=6** / 現在値 user7。リストペイン y = `- user7 * ControlsMenu.user1`。
- **キー行高**: `ControlsMenu.user1 = 400 / 6 ≒ 66.7`。
- **キー行テンプレート**: `repeatvertical=true`、`user0=index`、`user1=アクション名`、
  `user2=parent.width-128`、`user3=キー名`、`_left_edge_buffer=10`。
- **キー行生成**: index 0..29 を走査し `FUN_0059b670` でフィルタ
  （有効 = 0..0x10 と 0x1a/0x1b/0x1c）、行 index = `0x0e + idx`、アクション名 = `DAT_00b399d0[idx]`。
- **デバイス**: index 0=キーボード / 1=マウス / 2=ゲームパッド。
  id 12 = 逆送り、id 13 = 順送り。存在チェックは `DAT_00b33398+0x20` の
  +0x28 / +0x2c / +0x18f0。
- **確定動作**: id 7=トグル、id 8=軸入替、id 9=先頭へ、id 10=確認ダイアログ、
  id 11=無動作、id 14 以上=`FUN_0059c3f0` へ委譲（`0xe4==0` 時）。
- **`controls_instructions`（id 11）は string 未指定** → 文言はコード設定。移植側は別途用意。
- **id 1 はページ1/2 で共有**（`user0` で排他）。`user4=false`（selected モード）時は
  Defaults / Return が非表示。
- **`FUN_0059c3f0` の trait 定数**: `0xfcc/0xfcd/0xfce = 128.0f`、デバイス名連結書式 `"%s %s %s"`。
- **静的未解決**: `0x00b38ee0` / `0x00b38ee8`（書式の語句）、`0x00b38da0` / `0x00b38da8`（表示文字列）、
  `0x00b39548[3]`（デバイス名）、`0x00b399d0[29]`（アクション名）、`0x00b39554` / `0x00b39578`
  （マウス / キーボード名）はいずれも **.data の初期化領域外（RAW 0x700c00〜0x731800 =
  VA 0xb02000〜0xb33800）にあり静的ファイル上ゼロ**＝実行時書込。静解析での文字列回収は不可。
- **id 集合の対応**: §28 の vtable 53 件と突き合わせ済み。ControlsMenu の追加 ID
  （0x3fd）と PAGE1/PAGE2 の id 12 / 13 / 9 / 10 / 11 を反映すれば移植側のコマンド表が完成する。

### 40.10 残課題（A6 以降）

- `FUN_0059bd80`（1629B 更新）の後半 iVar11 分岐（キー割当設定の `FUN_00403f50` 系）は
  概略まで。キー再割当確定時の個別書込先を厳密化するなら追加精読が必要。
- `0x00b33e9c` の唯一の FSTP 書込命令 VA は未特定（§34 補足）。
- `FUN_005deb80` 後半（IDX 180〜629）と `FUN_005dbbd0`（2377B）の精読は A3 補足として残。
- `controls_instructions` の string 本体（コード供給）の実体文字列は静解析では未回収。

## §41 NPC → プレイヤーのダメージ計算経路（§33.1 の補強・詳細化）

§33.1 で「入口と式の骨格」は文書化済み。本節はそこに欠けていた**未文書化関数 3 件**
（`FUN_00484850` = HP 取得 / `FUN_00488830` = HP 書込＋被弾タイマーリスト / `FUN_00403c00` = 値ポインタ（AV/GMST）の null 安全 getter）と、
**呪文・反射ダメージ経路 `FUN_005f3870`** を確定値として埋める。§33.1 と重複する記述は再掲しない。

### 41.1 AC（アクター）値アクセスの実体 — 未文書化の中核 3 関数

| 関数 | VA | サイズ | 役割 |
|---|---|---|---|
| `FUN_00484850` | 0x00484850 | 282B | HP 取得（絶対値 / 割合×100） |
| `FUN_00488830` | 0x00488830 | 621B | HP 書込（被弾タイマーリストの追加・更新・削除を兼ねる） |
| `FUN_00403c00` | 0x00403c00 | 20B | 引数ポインタをそのまま返す getter。null 時のみ `0x00b35464`（0.0f）を返す |

これら 3 件は §40 までの RE_EXE_REPORT に一切出現していない（`00484850` / `00488830` = 0 件、`00403c00` = §33.1 内 1 件のみ）。

#### 41.1.1 `FUN_00484850` — HP 取得

```
float10 __thiscall FUN_00484850(int *param_1, char param_2)
```
- `param_1` = アクター、`param_2 != 0` = 割合モード。
- 冒頭で `FUN_009832e6(param_1[2],0,&PTR_PTR_00b03248,&PTR_PTR_00b05cf4,0)` により
  サブオブジェクト（AV コンテナ）を解決。null なら `DAT_00a30634` を返す（死亡センチネル）。
- `(int*)*param_1 == 0 || *(int*)*param_1 == 0` の縮退分岐：
  - `param_2 != 0` → `_DAT_00a2fe7c`（= 1.0f）を返す
  - `param_2 == 0` → vtable +0x10 の値を返し、負なら `_DAT_00a2fc78` を加算補正
- 通常経路：
  - `fVar4 = FUN_0041e810()`（AV 現在値）
  - `param_2 == 0` → `fVar4` をそのまま返す（**絶対 HP**）
  - `param_2 != 0` → `iVar3 = vtable +0x10`（AV 最大値）を取得し負補正後、
    `FUN_004842f0((fVar4 / iVar3) * _DAT_00a309f0)` を返す。`_DAT_00a309f0` = 100.0f。
    → **HP パーセンテージ = 現在値 / 最大値 × 100.0f**

**Android 移植向け確定値**：`param_2 == 0` が `GetHealth()`、`param_2 != 0` が `GetHealthPercent()`（0..100）。
`FUN_00484850(0)` が HP 減算前後の読み取りに使われる（41.3 参照）。

#### 41.1.2 `FUN_00488830` — HP 書込（被弾タイマーリスト管理）

```
void __thiscall FUN_00488830(int *param_1, float param_2, int param_3,
                             undefined4 *param_4, char param_5)
```
- `param_1` = アクター（`*param_1` が管理リスト先頭）、`param_2` = 設定値、
  `param_3` = サブオブジェクト、`param_4` = リスト探索キー（比較対象ポインタ）、`param_5` = 末尾削除フラグ。
- 冒頭：SEH セットアップ（`uStack_4 = 0xffffffff` / `puStack_8 = &LAB_009afbf6`）＋スタッククッキー
  `DAT_00b30aac`。`iVar3 = FUN_0046ca20(param_1[2])` で上限値を取得。
- **追加 / 削除の判定**：
  ```
  if ((param_2 < (float)iVar3) || (iVar3 < iVar5))   // iVar5 = FUN_009828c0()
      追加・更新経路
  else
      削除・リセット経路
  ```
- 追加経路：`*param_1` が null なら新規ノード作成
  （`FUN_00401f00(0x14)` = 20B 確保 → `FUN_00422ee0()` → `FUN_00401f00(8)` = 8B 確保 →
  `FUN_0041ee90(param_2)` → `FUN_00446cb0(uVar8)` → `*param_1 = puVar7`）。
  既存ノードは `*puVar7 == param_4` を探して `FUN_0041ecb0(param_2)` で値更新。
- **削除経路（末尾 261〜278 行）**：
  ```
  puVar7 == param_4 のとき
      FUN_0041f610();                        // ノード値リセット
      if ((puVar7[1] == 0) && (param_5 != 0)) {   // puVar7[1] = +0x04 = next ポインタ
          FUN_00485e80(param_1[2], 1, 0);    // AV 変動通知（stat 更新通知）
          FUN_0065c620(puVar7);
          (**(code **)*puVar7)(1);           // vtable[0] = デストラクタ
      }
  ```
- 中盤で `*(int**)(param_3 + 4)` が非 null なら `(**(code**)(**(int**)(param_3+4) + 0x40))(0x8000000)` を呼ぶ
  （サブオブジェクト側の変更通知、フラグ 0x8000000）。

**Android 移植向け確定値**：実質は「HP 値をアクターへ書き戻し、同時に被弾タイマー／累積ダメージの
連結リスト（ノード 20B、+0x04 = next）を管理する」関数。ダメージ適用の最終段で必ずここを通る。
`FUN_005f3870` からは 3 引数形（`param_4` / `param_5` 省略相当）で呼ばれる。

#### 41.1.3 `FUN_00403c00` — null 安全な値ポインタ getter（旧称: ダメージ係数 getter は誤り。§45 参照）

```
undefined4 * __fastcall FUN_00403c00(undefined4 *param_1)
```
アセンブラ全文（20B）：
```
MOV  EAX,ECX
TEST EAX,EAX
JNZ  0x00403c13
FLDZ
MOV  EAX,0xb35464
FSTP float ptr [0x00b35464]
RET
```
- `param_1 == 0` のとき `&DAT_00b35464` を返し、同時に `DAT_00b35464 = 0.0f` へ初期化。
- **乱数関数ではない。引数ポインタをそのまま返し、null のときだけ 0.0f を入れたグローバル
  `DAT_00b35464` のアドレスを返す null 安全 getter。**
- `DAT_00b35464` は静的初期化領域（.data 初期化終端 VA 0xb33800）を超えるため、
  絶対 `FSTP` 8 箇所はすべて `FLDZ` → `FSTP [0x00b35464]` の 0 クリアで、
  **実行時に係数が書き込まれることはない**（「実行時に書き込まれる係数」という当初の推定は誤り。**§45 で訂正**）。

### 41.2 呪文・反射ダメージ経路 `FUN_005f3870`（新規・アセンブラ裏取り済み）

```
undefined4 __thiscall FUN_005f3870(int *param_1, undefined4 *param_2, float param_3, char param_4)
```
`param_1` = 対象アクター、`param_2` = 効果／呪文記述、`param_3` = ベースダメージ。
サイズ = 729B。`tmp\ghidra_f3870_clean.txt`（398 行）で裏取り。

#### 41.2.1 入口ガードと抵抗力チェック
```
if ((param_2 == 0) || (param_3 <= 0.0)) return 0;
iVar3 = param_2[2];                        // 種別コード
if (iVar3 == 0x14) { ... }                 // 環境／特殊効果分岐
cVar2 = FUN_004b4c70();                    // 対象がコマンド系か判定
if (cVar2 == 1) { FUN_005f23b0(0x12); FUN_005f23b0(0x12); }
else if (cVar2 != 0) { /* skip */ }
FUN_005f23b0(0x1b); FUN_005f23b0(0x1b);
```
- `005f3907 MOV ECX,0xb37508` は**抵抗判定ではなく被ダメージ倍率 GMST スロット**
  （`fPerkLightArmorJourneymanDamageMult`）のロード。直後の `CALL 0x00403c00` へ渡す係数ポインタ。
- `FUN_005f23b0(0x12)` = AV index 18（HeavyArmor）、`FUN_005f23b0(0x1b)` = AV index 27（LightArmor）の
  **習熟ランク問い合わせ**。抵抗力チェックではない。詳細と訂正は **§45** を参照。

#### 41.2.2 ダメージ確定 → HP 減算（命令列）
```
005f3920  CALL 0x00403c00                  ; EAX = 係数ポインタ（GMST スロット。null 時のみ &DAT_00b35464）
005f3925  FLD  float ptr [EAX]             ; 係数
005f3927  FMUL float ptr [ESP+0x2c]        ; × param_3（ベースダメージ）
005f392b  FSTP float ptr [ESP+0x28]        ; = 実ダメージ
005f3933  CALL 0x00484850                  ; (PUSH 0x0, ECX = 対象) → 現在 HP
005f3938  FSUB float ptr [ESP+0x28]        ; HP - ダメージ
005f393c  FSTP float ptr [ESP+0x30]
005f3940  FLD1 / FCOMP / TEST AH,0x41 / JNZ
005f394d  FLDZ / FSTP                      ; < 1.0 なら 0.0 へクランプ（死亡）
```
- **実ダメージ = 係数 × `param_3`（ベースダメージ）**。この係数は **アーマー習熟ダメージ倍率 GMST**
  （`fPerk{Heavy,Light}Armor{Novice,Journeyman}DamageMult`）で、`0x00B35464` ではない（**§45 で訂正**）。
  `0x00403C00` は係数ポインタをそのまま返す null 安全 getter で、null のときだけ `0x00B35464`＝0.0f を返す。
- **HP 減算は `現在HP - 実ダメージ`、結果が 1.0 未満なら 0.0 にクランプ。**
  倍率が 1.0（防具なし・習熟ランク 1 など）の経路も `0x005F392F` の同 tail に合流する（倍率計算のみスキップ）。

#### 41.2.3 デバッグログ
```
005f3953  CMP byte ptr [0x00b3b908],0x0     ; ダメージログ有効フラグ
005f3961  MOV EAX,[EBP+0x28]                ; 対象名ポインタ
           (null → 0xa2f7ec = デフォルト名)
005f3973  CALL 0x00484850                   ; 現在 HP をログ用に再取得
005f3991  CALL 0x004da2a0                   ; 可変長引数準備
005f3997  PUSH 0xa6e76c                     ; "%.20s's %s takes %.2f points of damage (%.2f/%.2f)!"
005f399c  CALL 0x00579b60                   ; ログ出力
```
`0x00b3b908` = ダメージログ有効化フラグ、`0x00a2f7ec` = 名称未設定時の代替文字列、
`0x00a6e76c` = ダメージログ書式。

#### 41.2.4 HP 書込と死亡判定
```
005f39a4  MOV EAX,[EDI] / MOV EAX,[EAX]
005f39ab  LEA ECX,[ESI+0x44]               ; stat コンテナ
005f39ae  CALL 0x0041e6f0                  ; AV エントリ取得
005f39be  CALL 0x00488830                  ; HP 書込（41.1.2）
005f39c7  MOV EDX,[ESI] / MOV EAX,[EDX+0x2c0] / CALL EAX   ; HP 更新通知（vtable +0x2c0）
```
デコンパイル側の対応箇所：
```
fVar10 = (float10)FUN_00484850(0);
_param_4 = (float)(fVar10 - (float10)(float)param_2);
if (_param_4 < 1.0) _param_4 = 0.0;
uVar5  = FUN_0041e6f0(*(undefined4*)*puVar1, 1);
uVar11 = CONCAT44(1, *(undefined4*)*puVar1);
FUN_00488830(_param_4, uVar5, uVar11);
if (iVar9 != 0) (**(code**)(*param_1 + 0x2c0))();
if (0.0 < _param_4) return 0;
```
死亡処理（0.0 クランプ時）：
```
if ((puVar1[2] != 0 && *(char*)(puVar1[2]+4) == '!') && (param_1[0x16] != 0 && ...))
|| ((iVar9 != 0 && (cVar2 = FUN_00468ff0(0xd,0), cVar2 != 0)) && (iVar3 = (vtable+0xf8)(), iVar3 != 0))
then
    if ((param_1 != DAT_00b333c4) && ((vtable+0x78)() == 0))
        iVar9 == 0  → vtable +0x118
        iVar9 != 0  → vtable +0x120        ; ノックバック方向算出（FUN_00711440）
    uVar5 = (**(code**)(*param_1 + 0x2c8))(...);
    FUN_004dc000(param_1, uVar5);
    return 1;
```
- `DAT_00b333c4` = プレイヤーアクターのグローバルポインタ（プレイヤー自身への反射は除外）。
- `FUN_00468ff0(0xd, 0)` = 種別 0xd の状態判定。
- **戻り値 1 = 死亡（HP が 0 にクランプされた）、0 = 生存。**

**Android 移植向け確定値**：呪文・反射ダメージは
`実ダメージ = アーマー習熟 GMST 倍率 × ベースダメージ` → `HP = max(0, HP - 実ダメージ)` →
`FUN_00488830` 相当で書き戻し → `HP <= 0` で死亡処理（vtable +0x2c8 経由）。
近接（`FUN_005febf0`）とは別経路であることに注意。

### 41.3 近接経路 `FUN_005febf0` の適用順序（§33.1 の整理）

§33.1.2 / §33.1.3 の式を、実装に落とせる順序へ整理し直す。

| 段 | 内容 | 根拠 |
|---|---|---|
| 1 | 難易度倍率 `uStack_1a8 = (vtable+0x26c)() * (vtable+0xec)()` | `FUN_005febf0` 冒頭 |
| 2 | 武器無効チェック `(vtable+0x284)(0x41)` が 100 未満 → "normal weapons have no effect" | 同上 |
| 3 | スニーク判定 `FUN_005e0550()` / しきい値 `DAT_00b372f0` / `FUN_005477f0` | 同上 |
| 4 | ベースダメージ `(vtable+0x34c)()` × AV（0 = 体力 / 7 = 攻撃力 / 0x11 = レベル） | 同上 |
| 5 | 武器負荷 `FUN_00484f80`（NPC）/ `FUN_004b9f60`（Player） | 同上 |
| 6 | 合成 `FUN_00547070`（9 引数） = `f2 * f1 * f3 * f4 * f5 * param_7` | `FUN_00547070` |
| 7 | 1 発上限 `(1.0 - (int)fVar25 / 100.0) * fVar21` | 同上 |
| 8 | 反射 `(vtable+0x220)(fStack_1ac * fVar21, 0, param_4)`（種別 0x3b） | 同上 |
| 9 | アーマー軽減 `fStack_1c4 = (vtable+0x348)() / 100.0f`（>=100 で 1.0、上限 `_DAT_00b36ea0`） | 同上 |
| 10 | スタッガー `(vtable+0x3b4)(...)` | 同上 |
| 11 | 魔法ダメージ適用 `(vtable+0x398)(param_1, piVar22, fStack_1c4, uVar8)` | 同上 |
| 12 | HP 比例 `uStack_1b4 = piVar22 / (vtable+0x284)(8)`、係数比較 `FUN_00403c00()` | 末尾 680〜946 行 |

- **`FUN_00547070`**（206B / 55 insns）：戻り値 = `fVar2 * fVar1 * fVar3 * fVar4 * fVar5 * param_7`。
  `fVar5 = FUN_00547b90(param_1, param_2)`（0..100 クランプ）。定数：`0xb36dd8` / `0xb36df8` / `0xb36df0` /
  `0xb36de0` / `0xb36de8` / `0xb36e08` / `0xb36e00`、`0xa3b150`（0.01 相当）。
- **`FUN_00547140`**（246B / 79 insns）：魔法／呪文ラッパ。`uVar3 = (param_1+0x88+0x10)() & 0xffff`、
  戻り値 = `_DAT_00b36d00 * fVar4 + 出力`（`0xb36d00` = マスタ係数）。
- **`FUN_00547f00`**（31B）：線形補間 `return _DAT_00b37530 - (1.0 - param_1) * _DAT_00b37538;`
- **`FUN_00547b90`**（101B）：0..100 クランプ付きスキル合成。定数 `0xb37390`（float）/ `0xb37388`（int）。
- **`FUN_006034b0`**（70B）：AV index 8（HP）低下時の死亡判定。
  `fVar2 = (vtable+0x288)(8)`、`fVar2 < _DAT_00a2f948` なら `FUN_006005f0`。
- **`FUN_005480a0`**（132B）：index → グローバル値テーブル（1..10、`0xb37620`〜`0xb37668`）、
  null なら `0xb35464` へフォールバック。

**Actor vtable オフセット一覧（§33.1 の補強）**

| offset | 用途 |
|---|---|
| +0x08 | **CopyFormAttrs**（フォーム属性同期ヘルパ。**GetFormID ではない**）`0x46B800`。GetFormID は仮想関数なし＝`TESForm+0xC` 直接フィールド（V121/V163 訂正 2026-10-28） |
| +0x78 | 死亡／無敵判定（0 = 通常） |
| +0xa0 | flags bit `0x20000` の bool setter（set/clear）`0x46AB00`。**RemoveFromList ではない**（Remove 実装は `0x6162D0`/`0x65C620`）。Process 系は float setter で別物（V121 訂正 2026-10-28） |
| +0xec | レベル／HP 係数 |
| +0xf8 | **訂正 2026-10-28 (V163)**: EDL extra `0x14` の位置+回転保存セッター（REFR 系 `0x4DD1A0`、3 float 引数・`ret 0xC`。`+0xF0`/`+0xF4` = 回転/位置 getter の三兄弟）。旧「死亡状態取得」は誤り（死亡述語ではない） |
| +0x118 / +0x120 | ノックバック方向（iVar9 0 / 非 0） |
| +0x164 | 戦闘状態 |
| +0x170 | 種別 |
| +0x174 | 座標 |
| +0x190 | **IsActor**（bool。`0x977C50`=1 / plain REFR `0x69D990`=0）。"IsReference" 表記は誤り（plain REFR は 0 を返す）。Process 系は別物（V121 訂正 2026-10-28） |
| +0x198 / +0x19c | 死亡判定 / 魔法チェック |
| +0x1a0 | 呪文抵抗 |
| +0x210 / +0x214 | 攻撃カウンタ |
| +0x218 | 回避 |
| +0x220 | 反射ダメージ適用 |
| +0x26c | 難易度倍率 |
| +0x284 / +0x288 | AV 取得（0x41 = 武器種別、8 = HP 最大） |
| +0x2c0 / +0x2c4 | HP 更新通知 / HP 変動 |
| +0x2c8 | 死亡関連 |
| +0x2d0 | **アイテム使用系アクションの起動**（Actor 系 `0x5E4440` `ret 8`／Player `0x666820`。arg = TESBoundObject 系アイテム、event mask 4 送出、`player+0x628` 保持）。**GetFormTypeID ではない**。process 版は 0 引数の状態照会（High `0x628200` = word `[+0x1F4]`）で別物（V121/V163 訂正 2026-10-28） |
| +0x2d4 | ダメージ効果適用（`FUN_005e46c0`） |
| +0x304 | 死亡通知 |
| +0x308 | 死亡処理 |
| +0x330 | 遮蔽／ターゲット |
| +0x348 | アーマー値 |
| +0x34c | ベースダメージ |
| +0x36c | **process 状態バイト**（`[+0x11D]`、High/MidHigh `0x64B090`。保存される可変値 0/1/4/5/6/9、update ゲートは 0/4/9 のみ続行）。**GetFormType ではない**（formType は `TESForm+4` の非仮想 byte）（V121/V163 訂正 2026-10-28） |
| +0x398 | 魔法ダメージ適用 |
| +0x39c | 効果 |
| +0x3a8 | 通知 |
| +0x3ac | ダメージ入口（`FUN_005febf0`） |
| +0x3b4 | ノックバック |
| +0x44c | 条件チェック |

AV（Actor Value）index の解釈：0 = 体力、3 = 魔法、7 = 攻撃力、8 = HP（最大）、0xf = 疲労、
0x10 = 速度、0x11 = レベル、0x3b = 反射、0x41 = 武器種別／品質。

### 41.4 難易度倍率 `FUN_005e2560`（§33.1.3 の再確認と Android 実装値の訂正）

```
fVar2 = *(float*)(DAT_00b333c4 + 0x734) * _DAT_00b37b88;   // × 10.0
if (playerDifficulty <= 0)
    fVar2 = fVar2 + 1.0;
else
    fVar2 = 1.0 / ABS(fVar2 - 1.0);
```
- `DAT_00b333c4` = プレイヤー、`+0x734` = 難易度設定値（0..1 のスライダー実値想定）。
- `_DAT_00b37b88` = 10.0f。
- 呼出元 3 件：`FUN_00699eb0` / `FUN_006a86f0` / `FUN_005e58f0`。

**Android 移植向け確定値（重要・訂正）**：
現行移植コードの暫定式 `pow(6, (d - 50) / 50)` は**オリジナルと一致しない**。
オリジナルは「難易度スライダー実値（0..1）」を 10 倍した値 `x` に対し、
- `x <= 0`（最低難易度側）→ 倍率 = `x + 1.0`
- それ以外 → 倍率 = `1.0 / ABS(x - 1.0)`

の 2 分岐。UI の 0..100 スライダーを使う場合は `x = slider / 100.0 * 10.0` として同じ式へ通す。

### 41.5 魔法・遠距離の入口（§33.1.4 の補強）

- 魔法ダメージの共通適用先は `Actor::ApplyDamageEffect` = vtable +0x2d4 = `0x005e46c0`。
  `FUN_005febf0` の段 11 から `(vtable+0x398)(...)` 経由で到達する。
- 反射・呪文の直接適用は 41.2 の `FUN_005f3870`。
- 遠距離（弓）の命中判定は `FUN_0041df00` のレイキャスト（§33.1.4 記載）＋段 12 の HP 比例判定。
- 生存中も `FUN_00488830`（41.1.2）が最終書込点になるため、**Android 側は
  「近接 / 魔法 / 遠距離」いずれの経路でも HP 書込を 1 箇所（`FUN_00488830` 相当）へ集約**すれば一致する。

### 41.6 Android 移植向け確定値（§41 のまとめ）

1. **HP 読み書きの共通 API を新設**：
   - `GetHealth(actor)` = `FUN_00484850(actor, 0)`
   - `GetHealthPercent(actor)` = `FUN_00484850(actor, 1)`（0..100）
   - `SetHealth(actor, value)` = `FUN_00488830(actor, value, ...)`（被弾タイマーリスト管理を含む）
2. **呪文／反射ダメージ式**：`damage = coefficient * baseDamage`、`HP = max(0, HP - damage)`。
   係数はアーマー習熟ダメージ倍率 GMST（`0x00B374F0` / `0x00B374F8` / `0x00B37500` / `0x00B37508`）。
   §41.2.2 の `DAT_00b35464` は null フォールバック（0.0f）で、係数ではない（§45 で訂正）。
3. **難易度倍率**：§41.4 の 2 分岐式へ差し替え（`pow(6, ...)` を廃止）。
4. **死亡処理**：HP が 1.0 未満へクランプされた時点で vtable +0x2c8 → `FUN_004dc000`。
   プレイヤー自身（`DAT_00b333c4`）への反射は除外。
5. **NPC → プレイヤーの経路は新設が必要**（§33.1.5 と同一）。NPC の `FUN_005febf0` /
   `FUN_005f3870` 相当から対象をプレイヤーにして呼ぶ形にする。
6. **アーマー軽減は `1 - AV(0x348)/100` を上限 `_DAT_00b36ea0` でクランプ**し、
   ダメージ式の乗算段（段 9）に適用（§33.1.2 の式と同じ）。

### 41.7 残課題（§41）

- `DAT_00b35464` の書き込み元 → **§42.4 で解消**（未定義 AV 用フォールバック 0.0f）。
  ダメージ係数ではない点は **§45 で訂正**。
- `FUN_004842f0` = `truncf`（切り捨て）と確定（§44.1）。
- AV index 4 / 0xf の厳密な意味（出血／疲労のいずれか）は未確定。
- `FUN_00468ff0(0xd, 0)` = フラグ `word[+4]` の bit13 と確定（名称は未確定、§44.2）。
- `0x00b3b908`（ダメージログ有効化フラグ）の設定元未確定（デバッグ設定と推定）。

---

## §42 低優先追加解析：Timer オブジェクト・AV フォールバック・コントロールキー割当表

§41 までの残課題のうち、main から優先度低として依頼のあった 3 件（DAT_00b399d0 の並び順、
DAT_00b35464 の書き込み元、0x00b33e9c の書き込み元）を確定した。あわせて、解析中に発見した
**PE セクション raw→VA delta の誤り**をここで訂正する。§41 以前の一部アドレスは本節の訂正表で読み替えること。

### 42.1 【最重要訂正】PE セクション raw→VA delta（pefile で実測）

これまで .data を delta=0x3FEC00 として読んでいたが誤り。正しい値は下表（pefile の
`pe.get_data(VA-ImageBase,...)` を使えば delta を意識する必要はない）。

| セクション | VA | VirtualSize | PointerToRawData | raw->VA delta |
|---|---|---|---|---|
| .text | 0x00401000 | 0x00626C39 | 0x00000400 | 0x00400C00 |
| .rdata | 0x00A28000 | 0x000D98D2 | 0x00627200 | 0x00400E00 |
| .data | 0x00B02000 | 0x000A9C1C | 0x00700C00 | 0x00401400 |
| .tls | 0x00BAC000 | 0x000001B9 | 0x00731800 | 0x0047A800 |
| .rsrc | 0x00BAD000 | 0x0000166C | 0x00731A00 | 0x0047B600 |
| .bind | 0x00BAF000 | 0x00056000 | 0x00733200 | 0x0047BE00 |

- 検証例: VA 0x009DC2BC の raw = 0x009DC2BC - 0x00400C00 = 0x005DB6BC、そこに `d9 1d 9c 3e b3 00`（FSTP [0x00b33e9c]）がある。
- **.data は VirtualSize 0x0A9C1C に対し生データは 0x030C00 のみ**（raw が占める最終 VA = 0x00B32C00）。
  したがって **VA 0x00B32C00 より上の .data はゼロ充填（BSS 相当）でファイル内容を持たない**。
  ここに属する 0x00B33E88 / 0x00B33E90 / 0x00B39530 / 0x00B39DB0 が生バイト走査で「空」になるのはこのため（バグではない）。
- **§41 の記述訂正**: 「0x9dbebe」「0x4ae7c7」「0x5a27b6」等は delta 誤りに起因する残骸。
  正しい値は本節 42.3 以降を用いること（0x9dbebe の相当は Timer::Reset の 0x009DC2A0 と
  FSTP [0x00b33e9c] の 0x009DC2BC）。

### 42.2 DAT_00b399d0 = コントロールキー割当テーブル（29 要素、要素サイズ 0x38）

`FUN_009f6040`（静的初期化）が 29 エントリを順に格納する。各要素は `MOV [DAT_00b399d0 + 4*i], EAX`
の形（先頭 dword がハンドラ／アクション識別子）で、格納命令の VA はほぼ 0x38 間隔。

| idx | アクション名 | 先頭 dword 格納 VA |
|---|---|---|
| 0 | Back | 0x009F609B |
| 1 | Sldleft | 0x009F60D3 |
| 2 | Sldright | 0x009F610B |
| 3 | Use | 0x009F6143 |
| 4 | Activate | 0x009F617B |
| 5 | Block | 0x009F61B3 |
| 6 | Cast | 0x009F61EB |
| 7 | Rdyitem | 0x009F6223 |
| 8 | Crouch | 0x009F625B |
| 9 | Run | 0x009F6293 |
| 10 | Togglerun | 0x009F62CB |
| 11 | Automove | 0x009F6303 |
| 12 | Jump | 0x009F633B |
| 13 | Togglepov | 0x009F6373 |
| 14 | Menumode | 0x009F63AB |
| 15 | Restmenu | 0x009F63E3 |
| 16 | Quickmenu | 0x009F641B |
| 17 | Quick1 | 0x009F6453 |
| 18 | Quick2 | 0x009F648B |
| 19 | Quick3 | 0x009F64C3 |
| 20 | Quick4 | 0x009F64FB |
| 21 | Quick5 | 0x009F6533 |
| 22 | Quick6 | 0x009F656B |
| 23 | Quick7 | 0x009F65A3 |
| 24 | Quick8 | 0x009F65DB |
| 25 | Quicksave | 0x009F6613 |
| 26 | Quickload | 0x009F664B |
| 27 | Grab | 0x009F6683（+49 dword は 0x00B39A40 に追加保持） |
| 28 | （終端センチネル） | 0x009F66B5 |

- テーブル絶対参照は 5 件: 0x0040C652（getter）/ 0x00575D53 / 0x00575D73（ControlsMenu）/ 0x0059BC47（§40）/ 先頭 0x009F609B。
- Android 移植では §40 のとおり独自キー名テーブルで代替してよい。**行順のみ本表に合わせる**。

### 42.3 0x00b33e9c の書き込み元 = Timer オブジェクトのフレームデルタ時間

#### 42.3.1 静的初期化関数の発見（CRT init テーブル）

.rdata の静的初期化関数ポインタ配列（0x00A28830 付近、.text の 0x9DC1xx 帯が連続）に、
**0x009DC280 と 0x009DC2A0 が連番で登録**されている。

```
00a28830 -> 009dc100   00a28844 -> 009dc260
00a28834 -> 009dc160   00a28848 -> 009dc280   <- 名前ペア設定
00a28838 -> 009dc1c0   00a2884c -> 009dc2a0   <- Timer::Reset
00a2883c -> 009dc1e0   00a28850 -> 009dc2d0
00a28840 -> 009dc240   00a28854 -> 009dc330
```

→ 両者は **プロセス起動時の静的コンストラクタ**として実行される。直接 CALL は .text 内に存在しない。

#### 42.3.2 FUN_009DC280 = RTTI 型記述子の登録（Timer ではない）

```
009dc280  68 b0 fa b3 00     PUSH 0x00b3fab0        ; 基底型記述子ポインタ
009dc285  68 e0 d0 a3 00     PUSH 0x00a3d0e0        ; 型名文字列 "BSTempNode"（ASCII、0x00A3D0D8 は "BSTempNodeManager"）
009dc28a  b9 88 3e b3 00     MOV  ECX,0x00b33e88    ; this
009dc28f  e8 8c 1f d3 ff     CALL 0x0070e222
009dc294  c3                 RET
```
CALL 先 0x0070E222 は 5 命令のセッター:
```
0070e222  8b c1              MOV EAX,ECX
0070e224  8b 4c 24 04        MOV ECX,[ESP+4]
0070e228  89 08              MOV [EAX],ECX        ; [this+0] = arg1
0070e22a  89 50 04           MOV [EAX+4],EDX      ; [this+4] = arg2
0070e22d  c2 08 00           RET 8
```
→ **0x00B33E88 = RTTI（型記述子）レコード: +0x00 = 型名文字列 ptr（0x00A3D0E0 = "BSTempNode"）、+0x04 = 基底型記述子 ptr（0x00B3FAB0）**。
Timer 本体は 0x00B33E90 からで、0x00B33E88 は別物。getter は 0x0043F520
（`MOV EAX,0x00b33e88; RET`）。同一性比較は 0x0047CD61 で、これは **IsKindOf 相当の型判定**:
```
0047cd53  8b 16            MOV EDX,[ESI]        ; vtable
0047cd55  8b 42 04         MOV EAX,[EDX+4]      ; vtable[1] = GetRTTI()
0047cd58  8b ce            MOV ECX,ESI
0047cd5a  ff d0            CALL EAX
0047cd5c  85 c0            TEST EAX,EAX
0047cd5e  74 12            JE   (不一致)
0047cd60  3d 88 3e b3 00   CMP EAX,0x00b33e88   ; 欲しい型と一致?
0047cd65  0f 84 91 00 00 00  JE  (一致)
0047cd6b  8b 40 04         MOV EAX,[EAX+4]      ; +0x04 を辿って基底型へ（継承チェーン）
0047cd6e  85 c0            TEST EAX,EAX
0047cd70  75 ee            JNZ 0x0047cd60
```
→ 各クラスの記述子は `+0x00 型名 / +0x04 基底記述子` の単方向リスト。0x00B3FAB0 が参照 45 件と
多いのは、これが **共通の基底型記述子（チェーンの根）** として多数の型判定に現れるため。
移植では RTTI を持たないので **この領域は実装不要**（クラス判定は C++ の型／enum で代替）。

#### 42.3.3 FUN_009DC2A0 = Timer::Reset（0x00b33e9c を含むブロックの初期化）

```
009dc2a0  ff 15 d0 80 a2 00  CALL [0x00a280d0]     ; GetTickCount
009dc2a6  d9 ee              FLDZ
009dc2a8  d9 15 94 3e b3 00  FST  [0x00b33e94]     ; +0x04 = 0.0f
009dc2ae  33 c9              XOR  ECX,ECX
009dc2b0  d9 15 98 3e b3 00  FST  [0x00b33e98]     ; +0x08 = 0.0f
009dc2b6  88 0d 90 3e b3 00  MOV  [0x00b33e90],CL  ; +0x00 = 0（フリーズフラグ解除）
009dc2bc  d9 1d 9c 3e b3 00  FSTP [0x00b33e9c]     ; +0x0C = 0.0f（delta time）
009dc2c2  89 0d a0 3e b3 00  MOV  [0x00b33ea0],ECX ; +0x10 = 0
009dc2c8  a3 a4 3e b3 00     MOV  [0x00b33ea4],EAX ; +0x14 = GetTickCount()
009dc2cd  c3                 RET
```
**重要**: Ghidra が独立関数として報告した `FUN_009dc2bc (size=18)` は**ゴースト関数**。
0x009DC2BC は本 Reset 関数の途中（FSTP 1 命令）であり、**ファイル全体で 0x009DC2BC / 0x009DC2B6 を
指す即値参照は 0 件**。したがって「0x00b33e9c の書き込み元関数」は **FUN_009DC2A0** が正しい。

- 絶対アドレス指定の `FSTP [0x00b33e9c]` は**ファイル全体で 1 件のみ（0x009DC2BC）**。
  通常フレームでの更新は `FSTP [ECX+0xC]`（レジスタ間接）で行われるため走査に出ない（42.3.4）。
- `FLD [0x00b33e9c]` は **74 件**（dt の消費者）。getter `float Timer::GetDeltaTime()` @0x004052A0
  （`FLD [0x00b33e9c]; RET`、直後 0x004052A7 は `FLDZ; RET` の 0.0f 版）。

#### 42.3.4 Timer::Update @ 0x0047D170（完全デコード、1 引数 stdcall / ECX=this）

```
0047d170  8b 54 24 04        MOV  EDX,[ESP+4]        ; arg = tick(ms)
0047d174  d9 ee              FLDZ
0047d176  2b 51 14           SUB  EDX,[ECX+0x14]     ; ms = tick - 前回 tick
0047d179  a1 b0 9d b3 00     MOV  EAX,[0x00b39db0]
0047d17e  83 ec 08           SUB  ESP,8
0047d181  a3 b4 9d b3 00     MOV  [0x00b39db4],EAX   ; 前フレームの生 ms
0047d186  89 15 b0 9d b3 00  MOV  [0x00b39db0],EDX   ; 今フレームの生 ms
0047d18c  80 39 00           CMP  byte[ECX],0        ; +0x00 フリーズフラグ
0047d18f  0f 85 b8 00 00 00  JNZ  0x0047d24d        ; フラグ時は ST0=0 のまま FSTP -> dt = 0
...
0047d1f0  （フラグ 0 経路: 前回との差分を ms で求め、下限/上限クランプ）
0047d213  d8 1d 4c d1 a3 00  FCOMP [0x00a3d14c]      ; 166.6667f と比較
0047d220  be a6 00 00 00     MOV  ESI,0x000000A6     ; 166 ms にクランプ
...
0047d238  dc 0d 40 0e a3 00  FMUL qword [0x00a30e40] ; * 0.001（ms -> s、m64 乗算）
0047d23e  89 51 10           MOV  [ECX+0x10],EDX     ; +0x10 = 今回 tick
0047d241  d9 59 0c           FSTP [ECX+0x0C]         ; +0x0C = dt(秒)   <- 0x00b33e9c
0047d244  d9 41 0c           FLD  [ECX+0x0C]
0047d247  d8 0d 04 67 b0 00  FMUL [0x00b06704]       ; * 1.0（タイムスケール）
0047d24d  d9 59 0c           FSTP [ECX+0x0C]         ; +0x0C = dt * timescale
0047d250  83 c4 08           ADD  ESP,8
0047d253  c2 04 00           RET  4
```
- 定数: 0x00A30E40 = **0.001（double）**、0x00A3D14C = **166.6667f（クランプ閾値）**、
  0x00B06704 = **1.0f（timescale）**、0x00A2FC78 = 4294967296.0f（FILD 負値補正用の 2^32）。
- **フリーズフラグ（[ECX+0x00] != 0）のときは dt = 0.0f を書く**。このため「時間停止 = dt 0」経路が
  エンジン共通の仕組みとして存在する（§31 で main が実装した dt=0 経路と同型）。
- 1 フレームの ms は最大 166 ms にクランプされる（約 6 fps 相当の下限保証）。

#### 42.3.5 メインループでの利用（0x0040D8A0）

```
0040d8a0  ff 15 d0 80 a2 00  CALL [0x00a280d0]      ; GetTickCount
0040d8a6  50                 PUSH EAX
0040d8a7  b9 90 3e b3 00     MOV  ECX,0x00b33e90
0040d8ac  e8 c0 f8 06 00     CALL 0x0047d170       ; Timer::Update(tick)
0040d8b0  d9 05 9c 3e b3 00  FLD  [0x00b33e9c]     ; dt
0040d8b6  0f b6 0d b8 33 b3 00  MOVZX ECX,byte[0x00b333b8]
0040d8bd  51                 PUSH  ECX
0040d8be  51                 PUSH  ECX            ; dt(8 バイト) + フラグ引数の準備
                     ...    CALL <フレーム更新>  ; (dt, byte[0x00B333B8])

```
→ **`0x00B33E9C` = そのフレームのデルタ時間（秒、timescale 乗算後）**で確定。
ゲーム全体の更新はここから dt を受け取る。

#### 42.3.6 Timer オブジェクトレイアウト（this = 0x00B33E90）

| offset | グローバル | 型 | 意味 |
|---|---|---|---|
| +0x00 | 0x00B33E90 | byte | フリーズフラグ（非 0 で dt = 0） |
| +0x04 | 0x00B33E94 | float | 時間アキュムレータ |
| +0x08 | 0x00B33E98 | float | 前回フレームの補正済みデルタ |
| +0x0C | 0x00B33E9C | float | **delta time（秒、timescale 乗算後）** 参照 164 件相当 |
| +0x10 | 0x00B33EA0 | dword | dt を確定した tick(ms) |
| +0x14 | 0x00B33EA4 | dword | 直前 tick(ms) |
| 別域 | 0x00B33E88 / 0x00B33E8C | ptr/ptr | RTTI 記述子 {型名 "BSTempNode", 基底記述子 0x00B3FAB0}（42.3.2、Timer とは別物・移植不要） |

グローバル 0x00B39DB0 / 0x00B39DB4 = 今／前フレームの生 ms デルタ（Update が更新）。

#### 42.3.7 Timer::Update の呼び出し元（9 件）

`MOV ECX,0x00b33e90; CALL 0x0047d170` の形:
0x0040616A / 0x004061AB / 0x0040D8A7（メインループ）/ 0x0040EACE / 0x00494A14 /
0x00494E5A / 0x004E15D0 / 0x004E18C2、および Reset 本体 0x009DC2B6（フラグ書込）。
→ メインループ以外に、UI/メニュー系のサブ更新（0x40EAxx / 0x494Axx / 0x4E1xxx）でも
独立に時間を進めている点に注意（移植では各系の dt 供給元として扱える）。

### 42.4 DAT_00b35464 = 未定義 AV 用のフォールバック float（書き込み元確定）

`FSTP [0x00b35464]`（`d9 1d 64 54 b3 00`）はファイル全体で **8 件**:
0x00403C0D / 0x00404E3E / 0x004AEBC0 / 0x004AEC0D / 0x005A06EF / 0x005A0736 / 0x005A2BB4 / 0x005A2BFF。
（§41 の 0x4AE7C7 / 0x5A27B6 / 0x9DBEBE は delta 誤り。上記が正。）

すべて同一パターン（例: 0x005A2BA8 帯）:
```
MOV EAX,[EAX*4 + 0x00b39530]   ; AV 定義ポインタ配列（実行時充填）
CMP EAX,EBX  (EBX = 0)
JZ  <fallback>
MOV EBP,EAX
JMP <after>
fallback: FLDZ
          MOV EBP,0x00b35464
after:    FSTP [0x00b35464]    ; 0.0f を書いて
          FLD  [EBP]           ; そのアドレスを読む
```
getter 帯（0x00403C00 等）も同型（null 時に `FLDZ; MOV EAX,0x00b35464; FSTP [0xb35464]; FLD [EAX]; RET`）。

→ **0x00B35464 は「そのアクターに該当 AV が存在しない」ときの 0 値を返すための一時グローバル**
（戻り値ポインタを成立させるための 0.0f 置き場）。実データではないため移植では
「AV 未定義なら 0.0f を返す」で等価。

**0x00B39530 は AV 定義ポインタ配列の先頭**で、.data の生データ範囲外（未初期化域）にあり
**実行時に充填される**。したがってファイル上は全要素 0 であり、生バイトでのAV名解決は不可。

### 42.5 Android 移植向け確定値

1. **raw->VA 換算**: .text 0x00400C00 / .rdata 0x00400E00 / .data 0x00401400。以降の再解析は pefile の
   `get_data` を使い、delta を手計算しないこと。
2. **フレームデルタ**: `dt = (tick - prevTick) / 1000.0f`、1 フレームあたり 166 ms でクランプ、
   最後に timescale（既定 1.0f、0x00B06704）を乗算。フリーズフラグ（0x00B33E90）が立つと dt = 0。
   → 移植の `Timer` は「ms 差分 -> 秒 -> クランプ -> timescale」の順で実装すれば一致する。
3. **ポーズ実装の参照**: メニュー等でゲームを止める正本はこの **Timer フリーズフラグ + dt = 0** 経路。
   更新系は dt = 0 を受けて自然に停止する設計（§30.4・§31 の dt=0 対応と整合）。
4. **メニュー入力抑制（§30）** と **AV フォールバック（本節 42.4）** は独立。AV 側は
   「未定義 AV は 0」で足りるため、0x00B35464 相当のグローバルは移植不要。
5. **コントロールキー割当**は §42.2 の 29 行の順序のみ合わせ、名称／キー割当は Android 独自でよい。

### 42.6 残課題（本節で未解決）

- 0x00B06704（timescale）の書き込み元（時間スケール変更 API）。
- 0x00B33E88 の 2 dword ペア = RTTI 記述子（型名 "BSTempNode" + 基底 0x00B3FAB0）と確定（§43.4）。移植不要。
- 0x00B33E98 の書き込み元（Update 内の補正経路のみが判明）。
- Timer::Update のうち ms 差の下限制御（負値・0 の扱い）の詳細分支。

## §43 0x00B06704 = GMST fGlobalTimeMultiplier（dt 乗算係数の正体）

§42.6 の残課題だった 0x00B06704（dt に乗算される float）の実体を確定した。

### 43.1 定数の所属

`.data` の 0x00B06700 から続く初期値付きブロック:

| offset | グローバル | 初期値 | 解釈 |
|---|---|---|---|
| +0x00 | 0x00B06700 | 0x00000040 (64) | 固定カウンタ |
| +0x04 | 0x00B06704 | **1.0f** | **GMST fGlobalTimeMultiplier の値（dt 乗算係数）** |
| +0x08 | 0x00B06708 | 0x00A3D150 | **設定名文字列へのポインタ** |
| +0x0C | 0x00B0670C | 0 | 未使用 |
| +0x10 | 0x00B06710 | 31,28,31,30,31,30,31,31,30,31,30,31, 0 | 月の日数表（12 か月 + 終端） |
| +0x2C | - | 31,59,90,... | 月頭の通算日（day-of-year）表 |

- **0x00A3D150 の実体は文字列 `"fGlobalTimeMultiplier:General"`**（ASCII、末尾 00 00 00）。
  つまり 0x00B06704 は **GMST（Game Setting）「fGlobalTimeMultiplier」（セクション General）の値**で、
  既定 1.0f。dt に対する時間倍率であり、フレーム更新の実時間デルタをゲーム時間へ変換する。
- 0x00B06700 側は「時計／カレンダー」ブロックで、月の日数表と月頭通算日表（31,59,90,...）を持つ。
  wait / rest の経過時間から日付を繰り上げるための表と判断できる。
- **0x00B06704 を直接書き込む命令は .text に存在しない**（`FSTP [0x00b06704]` も `MOV [0x00b06704],...` も 0 件。
  `04 67 b0 00` の出現は 4 件で全て読み出し／ポインタ取得）。
  設定値は **GMST セッター経由（ECX 間接）**で書き換えられる。

### 43.2 起動時の登録経路

CRT 静的初期化テーブル（§42.3.1）の次エントリ **0x009DC2D0**（テーブル位置 0x00A28850）が本値を登録する。

```
009dc2d0  6a ff                PUSH -1
009dc2d2  68 3a f4 9a 00       PUSH 0x009af43a        ; SEH スコープテーブル
...
009dc2f0  68 04 67 b0 00       PUSH 0x00b06704        ; &fGlobalTimeMultiplier
009dc2f5  b9 f0 7b b0 00       MOV  ECX,0x00b07bf0
009dc2fa  c7 44 24 10 00 00 00 00  MOV [ESP+0x10],0
009dc302  e8 d9 7d a2 ff       CALL 0x004000E0        ; 名前付き設定の登録ヘルパ
009dc307  68 90 86 a1 00       PUSH 0x00a18690        ; 追加登録スタブ
009dc30c  e8 a3 5c fa ff       CALL 0x00982FB4
```
- 0x00A18690 は .rdata 内の生成スタブ（`PUSH 0x00b06704; MOV ECX,0x00b07cfc; CALL ...`）で、
  0x00982FB4 経由で別レジストリ（0x00B07CFC）にも登録される。
- 0x009AF430 にも生成スタブ（`MOV ECX,0x00b06704; JMP 0x00403BC0`）がある。0x00403BC0 は
  `MOV EAX,[ECX+4]; TEST EAX,EAX; CMP byte[EAX],0x53('S'); ...` の文字列判定ヘルパ
  （[ECX+4] = 設定名文字列ポインタの分類）。
- この「構造体 + 設定名文字列 + 登録スタブ」は **GMST／名前付き設定の共通パターン**であり、
  §30.6・§34 の設定消費者（audio / gameplay スライダー）も同じ経路で登録されている可能性が高い。

### 43.3 Android 移植向け確定値

1. `dt_game = dt_real * fGlobalTimeMultiplier`（既定 1.0）。移植では `Settings` の 1 項目
   （globalTimeMultiplier, 既定 1.0）を持ち、Timer::Update の §42.3.4 と同じ位置で乗算すれば等価。
2. ゲーム内カレンダーは月日数表（31,28,31,30,31,30,31,31,30,31,30,31）と月頭通算日表
   （31,59,90,...）で日付繰り上がりを行う。wait / rest の経過計算はこの表を用いる。
3. GMST 名は `"<設定名>:<セクション名>"` 形式（例 `fGlobalTimeMultiplier:General`）で
   文字列から引かれる。移植で設定名を扱う場合はこの命名規則に合わせると対応が取りやすい。

### 43.4 §42.6 の残 2 点の解消

**1. 0x00B33E88 の 2 dword ペア = RTTI（型記述子）レコード**
- +0x00 = 型名文字列ポインタ **0x00A3D0E0 = "BSTempNode"**（0x00A3D0D8 は "BSTempNodeManager"）
- +0x04 = 基底型記述子ポインタ **0x00B3FAB0**（参照 45 件 = 継承チェーンの根として多数の型判定から触られる）
- 登録は静的初期化 FUN_009DC280（§42.3.2）。判定は 0x0047CD60 の IsKindOf ループ（vtable[1] で記述子を取得し
  `+0x04` を辿って基底へ）。**移植では RTTI を持たないため実装不要**（クラス判定は C++ の型／enum で代替）。
- 訂正: §42.3.2 で「型名テーブル断片 "c Effect\0Game Setting\0..."」としていたのは誤り。pefile 実測では
  0x00A3D0E0 = "BSTempNode" です（§42.3.2 は本節で修正済み）。

**2. 0x00B33E98（Timer +0x08）の書き込み元**
- .text 内の絶対参照は **0x009DC2B2 の 1 件のみ**（Timer::Reset の `FST [0x00b33e98]`）。読み出しも 0 件。
- → **フレーム補正用の一時値で、初期化以外に使われない実質未使用メンバ**。移植では保持不要。
- 参考: 0x00B33E90（freeze フラグ）は 9 件（0x0040616A / 0x004061AB / 0x0040D8A7 / 0x0040EACE / 0x00494A14 /
  0x00494E5A / 0x004E15D0 / 0x004E18C2 / 0x009DC2B8）で、いずれも Timer 更新／Reset。

**3. 補足（§42.4 の AV フォールバック補強）**
- **0x00403BE0** は「AV ポインタが null なら 0x00B35464 を 0 クリアして そのアドレスを返す」getter:
```
00403be0  8b c1        MOV EAX,ECX
00403be2  85 c0        TEST EAX,EAX
00403be4  75 0b        JNZ  0x00403bf1        ; 非 null はそのまま返す
00403be6  89 0d 64 54 b3 00  MOV [0x00b35464],ECX   ; null なら fallback を 0 に
00403bec  b8 64 54 b3 00     MOV EAX,0x00b35464
00403bf1  c3           RET
```
- 併せて 0x00403BC0 は `p = [ECX+4]; if (p && p[0]=='S') FUN_00401f20(p)` の解放ヘルパ（'S' は
  型名／タグ判定。`[this+4]` は RTTI 記述子と同じ配置規則）。
- 移植での結論は §42.4 と同じ: **未定義 AV は 0.0f を返すだけで等価**。

## §44 低優先補完：CRT 数値ヘルパとフラグアクセサ（§41.7 残項目の解消）

本章は §41.7 に「未確定」として残していた低優先 2 項目（`FUN_004842f0` の挙動、`FUN_00468ff0(0xd,0)` の種別 0xd）を解消する。ゲームロジックの新規発見は無く、移植への影響は丸め関数の置換のみ。

### 44.1 CRT 数値変換ヘルパ（§41.7 の `FUN_004842f0` 未確定項目の解消）

| VA | 実体 | 挙動 |
|---|---|---|
| `0x004842F0` | `(float)(int)x`（trunc） | `fld [arg]` → `fstp qword` → `call 0x00985A00` → 切り捨て結果を引数スロットへ `fstp dword` → `fld` で再ロードして返す |
| `0x00484370` | `ceilf(x)` | trunc 後、`x - trunc(x) > 0` のときのみ `+1.0`（定数 `0xA2FC68`=0.0 / `0xA2F928`=1.0） |
| `0x00484310` | 2 フィールド初期化 | `[ecx+8] = [ecx+0xC] = _DAT_00a30634`（= -1.0f のセンチネル） |
| `0x00985A00` | `__ftol2`（SSE2 版） | `MXCSR`/FPU 制御語を検査し、SSE2 環境でなければ `0x00993E48` へフォールバック |
| `0x009828C0` | double → int | `cvttsd2si` 系（`[0x00BAABE0]` でゲート） |

- `0x004842F0` は「丸め／クランプ」ではなく **単純な切り捨て（truncf）**。`FUN_00484850` の
  HP% は `truncf(値 × 100.0f)` であり、0〜100 の整数（切り捨て）で確定（§41.2 の % 表記は正しい）。
- `0x00484370` は `ceilf`（当初「trunc + floor 補正」としていた推測は誤り。C0（ST0 < 0.0）判定で
  「小数部が正なら +1」する実装）。
- いずれも FPU 丸めモードに依存しない値域のみを扱うため、移植では `std::trunc` / `std::ceil` / `(int)` で置換可能。

### 44.2 フラグアクセサ（§41.7 の `FUN_00468ff0(0xd,0)` 項目の解消）

| VA | 挙動 |
|---|---|
| `0x00468FF0(index, check)` | 16bit フラグ word `[obj+4]` のビットテスト。`check!=0 && index==1 && bit0` のとき**強制 0**、それ以外は `(word >> index) & 1` |
| `0x00469020(index, set)` | 同フラグの set / clear（`or word[edx+4], (1<<index)` / `and word[edx+4], ~(1<<index)`） |
| `0x00469050` | 述語「bit6 / bit7 / bit8 のいずれかが立っている」 |

- `0x00468FF0` の呼び出し元は **87 箇所**（0x0045B8F5 帯、0x0048A0C2 帯、0x00522C67 帯など）に及ぶ汎用ビットアクセサ。
  したがって §41.2.4 の `FUN_00468ff0(0xd, 0)` は **「オブジェクトのフラグ word[+4] の bit13」** を意味する。
  bit13 単体の名称（ゲーム内での呼称）は未確定だが、「死亡処理の前提状態フラグ」であることは確定。
- 所有クラスの vtable は `0x00A3B7A8`（4 エントリ: `0x00468CC0` / `0x00468D10` / `0x00468DF0` / `0x00468E80`、
  直後に `"Unable to find container object (%08X) on unknown owner."` ほか 3 種のエラー文言群）。クラス名は未確定
  （コンテナ／オーナー系ヘルパの推定）。以降の解析対象からは外してよい。

### 44.3 Android 移植向け確定値（本章まとめ）

1. 丸めは `truncf` / `ceilf` をそのまま使用する（独自の丸め・クランプ関数は不要）。
2. `FUN_00468ff0(0xd, 0)` に依存する死亡前提条件は**移植では再現不要**。HP が閾値未満へクランプされた時点で
   死亡とする現行実装（§41.2.4）で挙動は一致する。
3. §41.7 の未確定 2 項目（`FUN_004842f0` の挙動 / 種別 0xd）は本章で解消。`DAT_00b35464` の書き込み元も
   **§45.1 で解消**（8 箇所すべて 0.0f の受皿）。§41.7 の残り（`DAT_00b35464`
   書き込み元、AV index 4 / 0xf、`0x00b3b908`）は引き続き未確定。

---

## §45 §41.1 / §41.2 の訂正：被ダメージ倍率は「アーマー習熟 GMST」であり DAT_00b35464 は係数ではない

§41.1 / §41.2 は逆コンパイル結果のみから読み取ったため、乗算段の係数を `DAT_00b35464` と誤って結論し、
その書き込み元を「未特定の実行時係数」としていた。実命令で裏取りした結果、正しくは **防具の重装／軽装
フラグとアーマー習熟ランクで選ばれる 4 種の GMST 倍率**である。本章で訂正する。

### 45.1 結論

- `FUN_005f3870` のダメージ乗算段の係数は **GMST 4 種（アーマー習熟ダメージ倍率）**。`0x00B35464` ではない。
- `0x00B35464` は「値ポインタが null／範囲外のとき 0.0f を返すための受皿スロット」。バイト列
  `d9 1d 64 54 b3 00`（`FSTP dword [0x00B35464]`）はファイル全体で **8 件**で、内訳は次のとおり。

| VA | 所属 | ST(0) の中身 |
|---|---|---|
| `0x00403C0D` | getter `FUN_00403C00` | `FLDZ` の 0.0f |
| `0x00404E3E` | 同型 getter | 0.0f |
| `0x004AEBC0` | 係数乗算関数の else 入口 | 0.0f |
| `0x004AEC0D` | `FUN_004AEBE0`（表引き getter） | 0.0f |
| `0x005A06EF` | AV getter（`FUN_00484850` 系） | 0.0f |
| `0x005A0736` | 同 | 0.0f |
| `0x005A2BB4` | 同 | 0.0f |
| `0x005A2BFF` | 同 | 0.0f |

すべて直前に `FLDZ` が現れ、`FSTP` はその 0.0f を捨てて（同時に 0.0f をメモリへ置いて乗算の
fallback に）するための命令。**係数を書き込む書き込み元関数は存在しない** → §41.7 の残課題は解消。

### 45.2 同定した GMST（アーマー習熟ダメージ倍率）

| 値スロット | GMST 名（文字列） | 既定値（定数） | 登録スタブ |
|---|---|---|---|
| `0x00B374F0` | `fPerkLightArmorNoviceDamageMult`（`0x00A59F50`） | 1.5f（`0x00A35AA4`） | `0x009EB290` |
| `0x00B374F8` | `fPerkHeavyArmorNoviceDamageMult`（`0x00A59F70`） | 1.5f（`0x00A35AA4`） | `0x009EB2C0` |
| `0x00B37500` | `fPerkHeavyArmorJourneymanDamageMult`（`0x00A59F90`） | 0.5f（`0x00A3D65C`） | `0x009EB2F0` |
| `0x00B37508` | `fPerkLightArmorJourneymanDamageMult`（`0x00A59FB4`） | 0.5f（`0x00A3D65C`） | `0x009EB320` |

- 隣接スタブ `0x009EB350` は `fPerkJumpFatigueExpertMult`（`0x00A59FD8`、0.5f）→ `0x00B37510`。同族の登録が連続する。
- スタブ本体は 0x20 バイト間隔（実測）:
  ```
  FLD  dword [既定値]        ; 1.5f / 0.5f
  PUSH ECX / FSTP [ESP]      ; 既定値をスタック渡し
  PUSH <名前文字列>
  MOV  ECX,<値スロット>
  CALL 0x0041BAE0            ; GMST 登録
  PUSH <thunk>               ; MOV ECX,<値スロット>; JMP 0x004055E0 の 8 バイト thunk
  CALL 0x00981FB4            ; アクセサ登録
  POP  ECX / RET
  ```
- アクセサ thunk は `0x00A1F100`（→`0xB374F0`）/ `0x00A1F110` / `0x00A1F120` / `0x00A1F130`（実測）。
  `0x004055E0` = GMST 値の共通アクセサ本体（未精読）。
- 4 スロットはいずれも VA > `0x00B32C00`（BSS）で静的初期値 0、起動時にスタブで登録される。

### 45.3 `FUN_005f3870` の分岐（実命令で確定）

```
ECX = actor(esi) / arg1=[esp+0x24]=対象(edi) / arg2=[esp+0x28]=ベースダメージ / arg3=[esp+0x30]=char
arg1 == 0              → 0x5F3B3F（本体なし exit）
arg2 <= 0.0            → 0x5F3B3D（exit）
item = arg1[8]         → 0x5F392F（係数 1.0 の tail）
byte[item+4] != 0x14   → 0x5F392F
arg3 != 0              → 0x5F392F
heavy = (byte[item+0x6a] >> 7) & 1        ; 0x004B4C70
heavy == 1:
    rank = FUN_005f23b0(actor, 0x12)      ; 18 = HeavyArmor
    rank >= 2 → ECX=0xB37500 → 0x5F3920   ; ×0.5
    rank != 0 → 0x5F392F                  ; ×1.0
    rank == 0 → ECX=0xB374F8 → 0x5F3920   ; ×1.5
heavy == 0:
    （0x004B4C70 を再取得。al != 0 なら 0x5F392F）
    rank = FUN_005f23b0(actor, 0x1b)      ; 27 = LightArmor
    rank >= 2 → ECX=0xB37508 → 0x5F3920   ; ×0.5
    rank != 0 → 0x5F392F                  ; ×1.0
    rank == 0 → ECX=0xB374F0 → 0x5F3920   ; ×1.5
0x5F3920: CALL 0x00403C00 ; FLD [EAX] ; FMUL [esp+0x2c]（= arg2 ベースダメージ）; FSTP [esp+0x28]
0x5F392F: 現在HP = FUN_00484850(対象, 0) − [esp+0x28] ; 1.0 未満なら 0.0 へクランプ
```

- `0x004B4C70` = `(byte[ecx+0x6a] >> 7) & 1`（防具の重装フラグ。1 = Heavy）。§41.2.1 の「コマンド系判定」は誤り。
- `0x005F23B0` = AV index 問い合わせ（有効 index は 0xC〜0x20。内部で `0x005F1910` → `0x0056A300`）。
  戻り値はスキル値そのものではなく**習熟ランク相当の整数（0 / 1 / 2 以上）**として分岐に使われる。
  §41.2.1 の「抵抗力チェック」は誤り。
- `0x00403C00` は係数ポインタ（＝GMST スロット）をそのまま返す null 安全 getter。null のときだけ
  `0x00B35464`＝0.0f を返す。→ 正常時 `FLD [EAX]` は **GMST の値**を読む。
- **係数 1.0 の経路も `0x005F392F` の同 tail を通る**（ダメージ 0 ではない。倍率計算だけをスキップ）。

### 45.4 同じ「0.0 fallback」を共有する隣接関数

- `0x004AEBE0` = 添字→float の表引き getter。`index-1 > 0x13` は 0.0、`table = 0xB07F44 + index*16` の
  ポインタが null のときも 0.0。その受皿が `0x00B35464`（`0x004AEC0D`）。
- `0x004AEBA0` 帯 = 係数乗算関数（`([esp+0xC] − 1.0) * [係数] → [eax+8]`、`RET 0xC`）。係数ポインタが
  null のときの else 入口が `0x004AEBC0` で、`0x00B35464`（0.0f）を係数に使う。
- いずれも「値が無い → 0.0」で一貫しており、特殊な実行時係数ではない。

### 45.5 Android 移植向け確定値（本章まとめ）

1. `実ダメージ = 係数 × ベースダメージ` の**係数は 4 種の GMST 倍率**
   （`fPerk{Heavy,Light}Armor{Novice,Journeyman}DamageMult`）。`0x00B35464` を係数に使わないこと
   （§41.2.2 の記述を本節で訂正）。
2. 倍率は「防具の重装／軽装フラグ」と「アーマー習熟ランク」で決定: ランク 0 → 1.5 / ランク 2 以上 → 0.5 /
   ランク 1 または防具なし・対象外 → 1.0（tail 直行、ダメージはベース値のまま）。
3. 続く処理（HP − ダメージ、1.0 未満を 0.0 へクランプ、`0x00B3B908` のデバッグログ）は §41.2.2 / §41.2.3 のまま。
4. `0x00B35464` は「値が定義されない → 0.0f」の受皿としてのみ実装する（§42.4 / §43.4 と同じ）。
5. 既定倍率は GMST 登録スタブの即値そのまま（Novice 1.5 / Journeyman 0.5）。INI 相当の上書きは
   `0x0041BAE0` の GMST テーブル経由なので、移植では定数でよい。

---

## §46 §41.7 残課題の解消：AV index 名テーブル・GMST オブジェクト構造・0x00B3B908

§41.7 に残していた 3 件（AV index 4 / 0xf の意味、`0x00b3b908` の設定元、
`0x004055e0` の正体）を実命令と .data 実測で確定した。§45 のアーマー習熟経路の裏取りにもなる。

### 46.1 AV index → 名前 の正典テーブル（0x00B0A1A8、73 要素）

`.data` の `0x00B0A1A8` に 73 個の `char*` 配列があり、これがアクター値（AV）名の正典である
（初期化済み領域。0x00B32C00 未満なのでファイル実体あり）。index は 0 起点。

| index | 名前 | index | 名前 |
|---|---|---|---|
| 0x00 | Strength | 0x25 | Bounty |
| 0x01 | Intelligence | 0x26 | Fame |
| 0x02 | Willpower | 0x27 | Infamy |
| 0x03 | Agility | 0x28 | MagickaMultiplier |
| 0x04 | **Speed** | 0x29 | NightEyeBonus |
| 0x05 | Endurance | 0x2a | AttackBonus |
| 0x06 | Personality | 0x2b | DefendBonus |
| 0x07 | Luck | 0x2c | CastingPenalty |
| 0x08 | Health | 0x2d | Blindness |
| 0x09 | Magicka | 0x2e | Chameleon |
| 0x0a | Fatigue | 0x2f | Invisibility |
| 0x0b | Encumbrance | 0x30 | Paralysis |
| 0x0c | Armorer | 0x31 | Silence |
| 0x0d | Athletics | 0x32 | Confusion |
| 0x0e | Blade | 0x33 | DetectItemRange |
| 0x0f | **Block** | 0x34 | SpellAbsorbChance |
| 0x10 | Blunt | 0x35 | SpellReflectChance |
| 0x11 | HandToHand | 0x36 | SwimSpeedMultiplier |
| 0x12 | **HeavyArmor** | 0x37 | WaterBreathing |
| 0x13 | Alchemy | 0x38 | WaterWalking |
| 0x14 | Alteration | 0x39 | StuntedMagicka |
| 0x15 | Conjuration | 0x3a | DetectLifeRange |
| 0x16 | Destruction | 0x3b | **ReflectDamage** |
| 0x17 | Illusion | 0x3c | Telekinesis |
| 0x18 | Mysticism | 0x3d | ResistFire |
| 0x19 | Restoration | 0x3e | ResistFrost |
| 0x1a | Acrobatics | 0x3f | ResistDisease |
| 0x1b | **LightArmor** | 0x40 | ResistMagic |
| 0x1c | Marksman | 0x41 | ResistNormalWeapons |
| 0x1d | Mercantile | 0x42 | ResistParalysis |
| 0x1e | Security | 0x43 | ResistPoison |
| 0x1f | Sneak | 0x44 | ResistShock |
| 0x20 | Speechcraft | 0x45 | Vampirism |
| 0x21 | Aggression | 0x46 | Darkness |
| 0x22 | Confidence | 0x47 | ResistWaterDamage |
| 0x23 | Energy | 0x48 | Begin（終端センチネル） |
| 0x24 | Responsibility | | |

構造上の要点:

- 属性 0x00〜0x07（8 個）、派生属性 0x08〜0x0b（Health / Magicka / Fatigue / Encumbrance）、
  技能 0x0c〜0x20（21 個）、特殊値 0x21〜0x48。
- **AV index 4 = Speed、AV index 0xf = Block**。§41.7 の「出血／疲労のいずれか」という推定は誤り。
- **0x12 = HeavyArmor、0x1b = LightArmor**。§45.3 で `FUN_005f23b0` に渡していた 0x12 / 0x1b が
  そのまま技能 index であることを裏取りした。技能 index は 0x0c 起点で、`FUN_005f23b0` の
  有効範囲 0x0C〜0x20 と完全に一致する。
- 反射・抵抗系: 0x3b = ReflectDamage / 0x34 = SpellAbsorbChance / 0x35 = SpellReflectChance /
  0x40 = ResistMagic。§41 の反射ダメージ経路が参照する AV は 0x3b。
- 名前に使う文字列実体は 3 か所に分かれている（0xA51E00 帯の多くと、0xA3CAFC / 0xA2FA34 /
  0xA346E0 帯の一部）。文字列の配置順は index 順ではないので、並びは本テーブルを正とする。

### 46.2 0x004055E0 の正体（GMST エントリのデストラクタ）

実命令（0x4055E0〜0x40564B、SEH 付き）:

```
4055e0  push -1 / push 0x9ab578 / mov eax,fs:[0] / push eax / push ecx / push esi
4055f0  mov eax,[0xb30aac] / xor eax,esp / push eax / lea eax,[esp+0xc] / mov fs:[0],eax
405602  mov esi,ecx
405608  test esi,esi / je 0x405626
405614  mov eax,[esi+4] / test eax,eax / je 0x405626
40561b  push eax / mov ecx,0xb35574 / call 0x4524c0    ; 登録マップから名前を erase
405626  mov esi,[esi+4] / test esi,esi / je 0x40563b
40562d  cmp byte [esi],0x53 / jne 0x40563b              ; 'S' 印チェック
405632  push esi / call 0x401f20                        ; free(名前文字列)
40563b  SEH 復帰 / ret
```

- `0x4524c0` = ハッシュマップ（ECX = コンテナ）の erase。コンテナは `0x00B35574`。
- `0x401f20` = 汎用 free（内部で `0x401d40` → アロケータ状態 `0x00B02020`）。
- したがって **0x004055E0 は GMST/Setting オブジェクトのデストラクタ**である（名前を登録マップから
  外し、ヒープ確保された名前文字列を解放する）。**値のゲッターではない**。
- §45.2 で「登録スタブ末尾の共通アクセサ」と書いたのは誤称。`0xA1F100` 等の thunk 群は
  **値スロットを ECX に載せて 0x4055E0 を呼ぶ「シャットダウン時の破棄登録」**である。
- 副産物として **GMST 値スロットのレイアウトが確定**: 8 バイト構造 `{ float value; char* name; }`
  （0xB374F0 / F8 / 500 / 508 / 510 が 8 バイト間隔、値は +0、名前は +4）。
  §45.2 の `call 0x403c00` → `FLD [EAX]` は +0 の float 読みであり整合する。

### 46.3 0x00B3B908 = bVerboseMessages（コンソールトグル）

`0x00B3B908` への書き込みは**ファイル全体で 1 箇所のみ**（0x507930）:

```
507930  803d08b9b30000  cmp byte [0xb3b908],0
507937  0f94c0          sete al                  ; 反転
50793a  a208b9b300      mov byte [0xb3b908],al
50793f  84c0            test al,al
507941  b8f8b8a400      mov eax,0xa4b8f8         ; "shown."
507946  7505            jne 0x50794d
507948  b8f0b8a400      mov eax,0xa4b8f0         ; "hidden."
50794d  push eax / push 0xa4c0a0 / call 0x579b60    ; printf("Verbose messages %s")
```

- `0xA4C0A0` = `"Verbose messages %s"`、`0xA4B8F8` = `"shown."`、`0xA4B8F0` = `"hidden."`。
- 直前の 0x5078E0〜0x50792E は別コマンドの tail（`"All map markers %s"` = 0xA4C08C、別フラグ）。
- → **`0x00B3B908` = bVerboseMessages**（既定 0 = hidden）。コンソールの verbose 系コマンドでのみ反転する。
- 参照 53 箇所のうち書き込みは 1 箇所だけで、残りは `cmp byte [0xb3b908],0` による**詳細ログ出力ガード**。
- ダメージ経路近傍の `0x5F64EE` も同じ:
  `cmp byte [0xb3b908],al`（ここで al = 0）→ 0 でなければ `FUN_004da2a0`（名前取得）→
  `"%.20s stops combat."`（0xA6E8B8）を出力するだけ。
  → **被ダメージ計算の入力ではなくログ専用**。§41.2.3 の「デバッグログ」記述は正しく、
  未確定だった「設定元」を本節で解消した。

### 46.4 §41.7 残課題の更新

| 項目 | 状態 |
|---|---|
| AV index 4 | **Speed**（46.1） |
| AV index 0xf | **Block**（46.1） |
| 0x00b3b908 の設定元 | **bVerboseMessages**、書き込みは 0x507930 のコンソールトグルのみ（46.3） |
| 0x004055e0 | GMST エントリの**デストラクタ**（46.2、アクセサではない） |
| DAT_00b35464 の書き込み元 | §42.4 / §45 で解消済み |
| FUN_00468ff0(0xd,0) = word[+4] bit13 | §44.2 で解消済み（名称のみ未確定） |

### 46.5 Android 移植向け確定値

1. AV index 表は `0x00B0A1A8` の 73 要素をそのまま採用できる。技能は **0x0c 起点**、
   `0x12 = HeavyArmor` / `0x1b = LightArmor` / `0x3b = ReflectDamage` / `0x40 = ResistMagic`。
   §45 のアーマー習熟ランク参照引数（0x12 / 0x1b）はこの技能 index で確定。
2. `0x00B3B908`（bVerboseMessages）はログ専用。移植側では実装不要。
3. GMST 値スロットは 8 バイト `{ float value; char* name; }`（+0 = 値）。
   移植では +0 の float だけ読めば十分で、名前ポインタは不要。
4. `0x004055E0` と `0xA1F1xx` thunk 群はシャットダウン時の破棄処理。移植不要。

---

## §47 GamePlay 設定ディスクリプタ表の確定と §33.5 の字幕グローバル訂正

本体実測（`.data` イメージ）と thunk 群の解析で、GamePlay 設定の値スロット・名称・消費者が確定した。
§33.5 に割当の誤りがあったため本節で訂正する。

### 47.1 ディスクリプタ表レイアウト（実バイト確定）

`0x00B131F8` の直後から **8 エントリ / stride 8 バイト**で並ぶ。

```
struct GamePlaySetting { u32 value; const char* name; };   // +0 = 値(実行時に直接 cmp される), +4 = 名称
```

実測ダンプ（値は起動時の既定値、名称ポインタは `.rdata` の文字列を指す）:

| 値フィールド | 既定値 | 名称ポインタ | 名称 |
|---|---|---|---|
| 0x00B13200 | 1 | 0x00B13204 -> 0xA68C10 | `bDialogueSubtitles:GamePlay` |
| 0x00B13208 | 1 | 0x00B1320C -> 0xA68C2C | `bGeneralSubtitles:GamePlay` |
| 0x00B13210 | 1 | 0x00B13214 -> 0xA68C48 | `bCrossHair:GamePlay` |
| 0x00B13218 | 1 | 0x00B1321C -> 0xA68C5C | `bSaveOnRest:GamePlay` |
| 0x00B13220 | 1 | 0x00B13224 -> 0xA68C74 | `bSaveOnWait:GamePlay` |
| 0x00B13228 | 1 | 0x00B1322C -> 0xA68C8C | `bSaveOnTravel:GamePlay` |
| 0x00B13230 | 1 | 0x00B13234 -> 0xA68CA4 | `bSaveOnInteriorExteriorSwitch:GamePlay` |
| 0x00B13238 | 0 | 0x00B1323C -> 0xA68CCC | `bDisableDynamicCrosshair:GamePlay` |

- 表の直前 `0x00B131F8 = 0xFFFFFFFF` / `0x00B131FC = 0xFF` は番兵。
- 表の直後 `0x00B13240` 以降は RTTI 型記述子（`"?AVTile@@"` 等）で無関係。

**名称ポインタが `+4` である直接証拠**（破棄 thunk）:

```
0x00A243D0: push 0xB13200; mov ecx,0xB07CFC; call 0x65C620;  // 設定マップから解除
            mov eax,[0xB13204];                              // +4 = 名称ポインタ
            if (byte[eax]=='S') free(eax);                    // "sXxx" 形式のヒープ文字列を解放
0x00A24400: push 0xB13208; ... mov eax,[0xB1320C]; ...        // 同型（+4 を読む）
```

- 登録 thunk: `0x9FAF40`(0xB13200) / `0x9FB000`(0xB13208) / `0x9FB060`(0xB13218) / `0x9FB0C0`(0xB13220) / `0x9FB120`(0xB13228) / `0x9FB180`(0xB13230) / `0x9FB1E0`(0xB13238)。いずれも `push <descriptor>; mov ecx,0xB07BF0; call 0x4040E0`。
- 破棄 thunk: `0xA243D0` ... `0xA24520`（`mov ecx,0xB07CFC; call 0x65C620` で解除）。
- `0x00403BC0` は「`[ecx+4]` の名称文字列を free する」サブ（`0x9BE820`/`0x9BE850`/... の `mov ecx,<descriptor>; jmp 0x403BC0` がこれ）。値 getter ではない点に注意。

### 47.2 §33.5 の訂正

| グローバル | §33.5 の記載 | 正しい割当 |
|---|---|---|
| 0x00B13200 | bGeneralSubtitles | **bDialogueSubtitles**（会話字幕） |
| 0x00B13208 | aDialogueSubtitles（名称誤記） | **bGeneralSubtitles**（一般字幕） |

名称はディスクリプタ `+4` の実ポインタから復号した確定値であり、両者は §33.5 で入れ替わっていた。名称も
`bDialogueSubtitles`（`aDialogueSubtitles` は誤記）に訂正する。

### 47.3 消費者一覧（確定・アドレス付き）

`bDialogueSubtitles`（0x00B13200、20 参照）:

- 0x0059DFE2 / 0x0059E0A2 / 0x0059E172 / 0x0059E24C / 0x0059EB07 / 0x0059EC5F / 0x005BE549 /
  0x005BF6EF / 0x005BFEA6 / 0x005BFF7F / 0x005C03BA
  - `cmp byte [0xB13200],al; setne al; add eax,1` 型 = メニュー要素の有無（会話・メッセージ UI の 0x59D000〜0x5C1000 帯）。
- 0x005A36FF / 0x005A391A / 0x005A3924 / 0x005A393D / 0x005A3A88 / 0x005A3B00 = GamePlay 設定 UI と INI 反映。
- 登録/破棄: 0x9BE820 / 0x9FAF40 / 0xA243D0。

`bGeneralSubtitles`（0x00B13208、14 参照）:

- 0x004D92BB / 0x005F72A8 / 0x00626B4D / 0x0062A247 / 0x0062AE3C = 台詞・会話行の字幕発行（距離ゲート付き）。
- 0x005A3724 / 0x005A38E8 / 0x005A38F6 / 0x005A390A / 0x005A3A76 / 0x005A3AEB = GamePlay 設定 UI と INI 反映。
- 登録/破棄: 0x9BE850 / 0x9FB000 / 0xA24400。

`bCrossHair`（0x00B13210）: 0x5A374A / 0x5A394D / 0x5A8769 / 0x5A888C / 0x5A88DD。
`bDisableDynamicCrosshair`（0x00B13238）: 0x5A8C90 のみ。

### 47.4 字幕発行 API と距離ゲート

- **0x0057ACC0**（`ecx=対象`, arg1, arg2=テキスト, arg3=float）が字幕 1 件を発行する共通経路（§33.5 の HUDSubtitleMenu）。
- 0x0062A247 / 0x0062AE3C（会話行）の距離ゲート:

```
if ([0xB13208] == 0) skip;            // bGeneralSubtitles
if (*piVar4 == 0)    skip;
d = 0x004D7E90(0xB333C4, 0);          // 音源までの距離
if (2.0f * fAIMinGreetingDistance < d) skip;   // fadd st,st による 2 倍
push [0xA30634];                      // 字幕距離倍率
call 0x0057ACC0;
```

- 0x005F72A8 / 0x004D92BB は同型だが倍率なし（`fAIMinGreetingDistance < d` でスキップ）。
- `0x00B36AD8` = **fAIMinGreetingDistance**（既定 150.0）。登録 thunk `0x9E7A00`:
  `fld [0xA44BA4](=150.0f); push ecx; fstp [esp]; push 0xA57ECC("fAIMinGreetingDistance"); mov ecx,0xB36AD8; call 0x41BAE0`。
  破棄 thunk `0xA1DCD0`（`jmp 0x4055E0`）。`0xB36AC8` / `0xB36AD0` / `0xB36AE0` ... も同型の float GMST スロット。
- 注意: 挙動は「距離 > 基準 でスキップ」であり、§33.5 の「距離 <= 2×基準」と同値（不等号の向きを明示）。

### 47.5 オートセーブ経路（確定）

- **0x00465130** = SaveGame 本体（`ecx=セーブマネージャ 0x00B33B00`, `edx=名前`, mode, 0）。
  呼び出し元: 0x466AF6 / 0x466BD0 / 0x466D21 / 0x5024BA（コンソール `save`）/ 0x5D3246 / 0x5D3438。
- **0x00466B70** = オートセーブ発行:

```
if ([esi+0x18] & 0x40000) return;   // メニュー表示中ガード
if ([0xB333C4] + 0x12C)   return;   // 他セーブ処理中ガード
[esi+0xAA] = 0;
FUN_0057ACC0(...);                   // "Autosaving" HUD メッセージ
FUN_00465130(esi, "autosave", 0, 0);
```

### 47.6 rest / wait / travel の各条件

- **travel**: `0x004B7D69`（セル遷移処理の末尾）
  `if ([0xB13230] && [0xB13228] && <travel flag> && <cell changed>) [0xB33B00+0x18] |= 0x8000;`
  = `bSaveOnInteriorExteriorSwitch` と `bSaveOnTravel` の**両方**が真のときのみ遅延オートセーブ要求を立てる。
- **rest / wait**: `0x005D6A80`（SleepWaitMenu [3] HandleClick ハンドラ、vtable `0x00A6D7C4`）
  `AL=[esi+0x4C]; if ((AL && [0xB13218]) || [0xB13220]) FUN_00466B70([0xB33B00]);`
  rest 分岐 = 0x5D6AB0 / wait 分岐 = 0x5D6ABD。
- **FUN_0066F420**（移動系, 691 insn）先頭: `mov eax,[esi]; call [eax+0x25C]; if (false) goto 0x66FD74; if ([0xB13228]) FUN_00466B70(...)`
  → travel 時のオートセーブは **0x66F45B が直接発行**する。`bSaveOnTravel`（0xB13228）の真の消費者は 0x66F45B と 0x4B7D72 の 2 箇所。
- コンソール `save`: 0x005024BA（`FUN_00982EC0` で名前を組み立て `[0xB33B00]` へ）。

### 47.7 Android 移植向け確定値

1. GamePlay ブールは 8 個（47.1 の表）。**`bDialogueSubtitles` と `bGeneralSubtitles` を取り違えない**（§33.5 は逆。0x00B13200 = bDialogueSubtitles）。
2. オートセーブは 2 系統のみ。
   - 休憩/待機: SleepWaitMenu の確定時に 1 回。条件 `bSaveOnRest`（rest かつ）/ `bSaveOnWait`（wait または）。
   - 移動: セル遷移の開始時に 1 回。条件 `bSaveOnTravel` かつ（屋内/屋外切替時は追加で `bSaveOnInteriorExteriorSwitch`）。
3. 字幕発行は 1 箇所に集約（0x0057ACC0 相当）。表示条件 = 「該当設定 != 0 かつ 距離 <= 距離基準」。
   距離基準は `fAIMinGreetingDistance`（既定 **150.0**）の 1 倍または 2 倍。字幕距離倍率 `[0xA30634]` を乗じる。
4. 移植での既定値: fAIMinGreetingDistance = 150.0。残り 7 ブールは 47.1 の既定値どおり（bDisableDynamicCrosshair のみ 0、他は 1）。

---

## §48 メニュー開閉フェードの実装値（依頼3 応答・§37 の補強）

### 48.1 結論（Android 移植向け確定値）

| 項目 | 確定値 |
|---|---|
| menufade trait ID | 0x0FDB (4059) |
| explorefade trait ID | 0x0FDC (4060)（GetTrait(0xFDB) が 0 のときのフォールバック） |
| duration の単位 | 秒（実フレーム dt で加算するため） |
| 進行 | **リニア**（`current += dt`。イージング無し） |
| 暗転の描画 | 全画面テクスチャクアッド。アルファ = `current / duration`（= current をそのまま 0..1 で使用） |
| 暗転テクスチャ | `Data\Textures\Menus\Faders\Black.dds`（フルスクリーン黒） |
| レターボックス | `Data\Textures\Menus\Faders\LetterBox.dds`（別スロット） |
| 閉じるときの逆再生 | **無し**。開閉とも同じ duration 値を使い、同一のランプ（alpha 0→1）で描く |

- `menufade` は 0x58AB40 の trait 名→ID 表で `push 0xfdb / push "menufade"` として直接確認（名前はアルファベット順ソート表）。
- `explorefade` は閉じフェード `FUN_00584390` が `GetTrait(0xFDB)` を先に読み、0 なら `GetTrait(0xFDC)` を読む実装から 0xFDC と確定。

### 48.2 フェードスロット配列（3 スロット・実データ確認済み）

`0x00B12DC0` 起点、stride 0x18（24B）、3 エントリ（0x00B12DC0 / 0x00B12DD8 / 0x00B12DF0）。初期値は .data 上に実在し、以下を実測。

| slot | +0x00 | +0x04 テクスチャ名 | +0x08 | +0x0C | +0x10 | +0x14 |
|---|---|---|---|---|---|---|
| 0 | 1 | "LetterBox.dds" | 0 | 0.0 | NULL | 0.0 |
| 1 | 1 | "Black.dds" | 0 | 0.0 | NULL | 0.0 |
| 2 | 0 | "Black.dds" | 0 | 0.0 | NULL | 0.0 |

フィールド意味（逆アセンブルから確定）:
- +0x00 = スロット識別子/種別フラグ（0=通常フェード、1=レターボックス系）
- +0x04 = テクスチャ名（`Data\Textures\Menus\Faders\%s` に sprintf。文字列テンプレート = 0xA688F0）
- +0x08 = enabled(u8)。0 のときは非アクティブ
- +0x0C = 進行係数（duration に対応するスケール。更新時に逆数を dt へ乗じる）
- +0x10 = 生成済みテクスチャオブジェクト（NULL なら未ロード）
- +0x14 = current（現在の進行度 0..1、アルファにそのまま使用）
- +0x18 = duration

主要関数:
- `FUN_00572DC0` = コンストラクタ。3 スロットを +0/+4/+8=0 で初期化。
- `FUN_00572D00` = trait 文字列から 3 スロットを構築（`[menu+0x15E0]` に結果を格納）。
- `FUN_00572EA0(slot)` = current getter（`float[0x00B12DD4 + slot*0x18]`）。
- `FUN_00572DF0(slot)` / `FUN_00572E30(slot)` = 有効判定述語（+0x8!=0 かつ +0x14<=1.0 / ==1.0）。
- `FUN_00572EC0(slot, bool)` = スロットリセット（+0x8=0, +0x14=0, +0=0, +4=0）。ゲートは `[0x00B3A6D4]`。
- `FUN_00572F60` = 全スロット更新＋描画。current を dt で加減し、+0x10 のテクスチャを `FUN_004A2A90(tex, current)` でアルファ描画。+0x8==0 の終了経路でテクスチャ解放。
- `FUN_004A2A90(texture, alpha)` = フェーダの実描画本体（全画面クアッド）。
  - 呼び出し元: 0x572FEB / 0x573080（フェード更新）、0x59D000 / 0x60C575 / 0x668EBA / 0x66EAA8。

### 48.3 メニュー単位のフェード要求リスト（MenuManager+0x130）

- MenuManager = `[0x00B3A6E0]`。その **+0x130** がフェード要求リスト。
- ノード構造（20B）: +0x00 = 対象（メニュー/オブジェクト）, +0x04 = current(0 初期), +0x08 = duration, +0x0C = prev(tail), +0x10 = next(head)。
- `FUN_00584300`（生成）: 20B 確保、+4=0、+8=duration（既定 0.001 = `0xA37080`）、+0xC=NULL、+0x10=NULL、+0=対象。リスト末尾に append。
- `FUN_00583C30`（更新）: head = `[MenuManager+0x130+0x10]` を走査、`current += [0x00B33E9C]`（フレーム dt）。`current/duration >= 1.0` で自動削除。
- `FUN_00583CF0` = 除去。
- `FUN_00584390`（閉じフェード）: `duration = GetTrait(0xFDB); if (==0) duration = GetTrait(0xFDC);` → `FUN_00584300` → `[this+0x24] = 8` → `MenuManager::FUN_00582160()`。
- `FUN_00584300` の呼び出し元: 0x5843D0 / 0x58479A / 0x587596 / 0x5875DA / 0x58761E / 0x587662 / 0x588A9A。

### 48.4 FaderNode（描画 Z 順）

- 名称文字列: `FaderNodeLight` = 0xA688B0、`FaderNode Above Menus` = 0xA688C0、`FaderNode Below Menus` = 0xA688D8。
- テクスチャパス組み立てテンプレート: `Data\Textures\Menus\Faders\%s` = 0xA688F0。
- 生成関数先頭 = **0x005730B0**（0x5730D0 は関数途中）。`FaderNode Above Menus` を push して `SetName`（0x6FF420）を呼ぶ。
- 呼び出し元: 0x57EE3D / 0x57F13C。第 4 引数 `push 1` = Above Menus、`push 0` = Below Menus。duration は `[ebx+0x74]` の float。
- 移植方針: Above/Below はメニュー群に対するクアッドの前後関係。暗転フェードは **Below Menus**（メニューより背面）に置く。

### 48.5 Android 移植への適用

1. `explorefade` / `menufade` の値（既定 0.25）は **duration（秒）** として `FadeController(duration, texture)` に渡す。
2. 進行はリニア: `t += dt / duration; if (t >= 1.0f) t = 1.0f;` でアルファを `t` に設定。
3. 全画面暗転は `Data\Textures\Menus\Faders\Black.dds` を画面全体へ描画し、アルファ = `current`。レターボックスが必要な場合のみ `LetterBox.dds` の別スロットを使う。
4. 閉じるときも逆再生しない（`duration` は同じで、アルファは 0→1 の片方向）。閉じ処理では `GetTrait(0xFDB)` → 0 なら `GetTrait(0xFDC)` の順で duration を取得する。
5. 描画順はメニュー群の背面（Below Menus 相当）。

---

## §49 便1 回答: フェード開閉の確定 / 難易度式 / ダメージ経路 / audio / FUN_0066F420

本節は main 便1（§48 実装前確認3点＋追加解析依頼）への回答。依頼A（フェード開く側）、
依頼B（アーマー習熟倍率の適用先）、依頼C（難易度式）、依頼2（FUN_005febf0 への習熟適用）、
依頼3（フェードノード生成の開/閉ほか）、依頼4-1（audio）、依頼4-2（FUN_0066F420）をまとめる。
なお §37.6 の一部呼称（FUN_00584740「実際に閉じる」等）は本節の位相機械解明により修正する。

### 49.0 解析基盤（VA 変換の訂正・確定）

- VA→ファイルオフセット: `pe.get_offset_from_rva(VA - 0x400000)`。
- ファイルオフセット→VA: `pe.get_rva_from_offset(offset) + 0x400000`。
- 旧式（`F+0x400C00`）は誤り。§49 の VA はすべて上記で検証済みの実 VA。
- 呼出元走査は生バイト E8 走査（`va+5+rel==target`）。capstone 逆アセンブル走査は
  命令境界がずれて空を返す穴があるため、呼出元の全数列挙には生 E8 走査を使うこと。

#### 49.0.1 【総括】0x400-low 訂正キャンペーンと呼出しリスト再生成（2026-10-22〜23）

本報告書および `tmp\re\` の narrative に残っていたアドレス系統エラー（**0x400-low**）を
一括訂正し、Script VM 台帳の「外部呼出」列を全行再生成した。本節はワークストリーム全体の
総括であり、詳細証跡は `tmp\re\v003_audit_report.md` / `tmp\re\x005_x005_v4v9_unresolved_report.md` /
`tmp\re\v005_ghidra_gaps_report.md` を参照。

**1. マッピング ground truth（PE ヘッダ実測・形式計算のみ）**

| Section | VirtualAddress | VirtualSize | PointerToRawData | SizeOfRawData |
|---------|---------------|-------------|-----------------|---------------|
| .text | 0x1000 | 0x626C39 | 0x400 | 0x626E00 |
| .rdata | 0x628000 | 0xD98D2 | 0x627200 | 0xD9A00 |
| .data | 0x702000 | 0xA9C1C | 0x700C00 | 0x30C00 |
| .tls | 0x7AC000 | 0x1B9 | 0x731800 | 0x200 |
| .rsrc | 0x7AD000 | 0x166C | 0x731A00 | 0x1800 |
| .bind | 0x7AF000 | 0x56000 | 0x733200 | 0x55400 |

- ImageBase `0x400000`、.text 画像範囲 **`0x401000`〜`0xA27C39`**
- **`VA = 0x400C00 + file_off`** ⟺ `file_off = 0x400 + (VA − 0x401000)`
- 歴史的バグ: 一部スクリプトが PointerToRawData を **0x800** と誤加算 → 記録アドレスが
  **0x400 低い**（例: 真値 `0x504050` が `0x503C50` として記録）
- **セルフテスト4件（解析前に必ず実施）**: `bytes@0x504050`=`518b4c24188b5424` /
  `bytes@0x4FB580`=`578b7908` / `string@0xA7035C`=`.\AI\CombatController.cpp` /
  オペコードテーブル（基底 `0xB0AF48`, stride `0x28`, 532件）の opid `0x0015` impl=`0x504560`

**2. 訂正キャンペーン実績**

- narrative `.md` 約35ファイル・**約3,156箇所以上**を +0x400 訂正（`.bak`〜`.bak7`）
- 呼出しリストオラクル検証: **LOW 925 → 3**、CORRECT 537 → 3,057
- 既知の誤り訂正: **「`0x401B00`=malloc / `0x401B20`=free」は 0x400-low で誤り**
  → 正しくは **`0x401F00`**（malloc ラッパ、E8 呼出 **4,826**）/ **`0x401F20`**
  （free、E8 呼出 **7,530**、heap mgr `0xB02020`）。過去に[確定]とされた値も V3 で監査済み。

**3. 呼出しリスト列の再生成（V1、2026-10-23）**

- 旧抽出規則（判明）: 窓 `[impl+0x400, impl+0x400+size)` を生 E8 byte 走査で頭5件とし、
  記録値をさらに **−0x400** していた → **行の意味（このハンドラの呼び出し）が不正確**
- 新規則: オペコードテーブル由来の **impl**（マッピング非依存の絶対アドレス）から
  capstone リニア解析（`int3` または `ret`+`0xCC` で終端、in-.text 直接 E8 の頭5件）
- 実績: **997行**再生成（`tmp\re\svm_495_miss_addrs.md` 474行 + 本報告書 523行）、
  impl 不整合 0、行数維持（504 / 11,629 改行）、バックアップ **`.bak8`**
- 検証: doc == GT(capstone) **100.0%**（479/479, 529/529）、旧誤窓内容との一致 <1%
- 意味面の妥当性: OnStartCombat → `0x4FAE80`(引数デコード) + `0x4FB5F0`(TestMask) 等で整合
- 残ノイズ1行（opid `0x1078` の `0x24cd158d`）は `purelist`（6桁hex）ガードにより
  再生成から除外されていたため個別に解明・修正（**`.bak9`**）。全1,010行スキャンで
  **画像外アドレス0件 / 8桁hex0件 / GT不一致0件**

**4. 追加所見**

- 台帳は **530行 = 480 distinct opid + 50件の重複**（top-50 節と全件節の2系統）。
  impl は両系統で一致。
- 呼出しリストが空の20 opid は **K1 スタブ8 / K2 間接呼出のみ1 / K3 空0 /
  K4 完全インライン11** に分類。impl **`0x977C50`**（`b0 01 c3` = `mov al,1; ret`、
  CC前置、E8呼出103件）を **7 opid** が共有（TestCode / BeginTrace / ShowNameMenu /
  TrapUpdate / AddAchievement / Start・DumpMasterFileSeekData）。
- **Ghidra デコンパイルのギャップ**: オペコードテーブル非ゼロ impl **527件中 362件が
  FUN_* ラベルとして存在しない**（プロローグhex・CC前置・前後ラベルの対応表は
  `tmp\re\v005_ghidra_gaps_report.md`）。台帳 impl とデコンパイル本文の突合時は要注意。
- **V3 監査結論**: 過去の[確定]値に新規の 0x400-low は **0件**（17候補すべてが
  ジャンプ先・呼出元・`push` オペランド・シンコール・範囲端の文脈誤読だった）。
  判定ルールの教訓は    `tmp\re\v003_audit_report.md` §4。

#### 49.0.2 【判定ルール】「正しい中断アドレス」と「0x400-low」の区別（weak / strong）

TODO_re49 の **V6**。スキャンで抽出された未許可候補（TODO 記載で 3,012 件）を
**関数先頭の誤り（0x400-low）** と **正当な非関数先頭アドレス** に振り分ける基準を明文化する。
本ルールは +0x400 補正の**適用可否判定**に使う。証跡: `tmp\re\v003_audit_report.md`。

**Step 1: 主張の種類を特定する（これが最優先）**

| 主張の種類 | 判定 |
|---|---|
| 「関数エントリ / ハンドラ実装 / 呼出先関数」 | +0x400 補正の**対象になり得る** |
| **命令アドレス**（デコンパイルの分岐先・case ラベル・出現サイト） | **補正しない** |
| **範囲端**（例「ctor は `0x68C000`-`0x695000` に集中」） | **補正しない**（範囲境界は関数先頭である必要なし） |
| **概略位置**（「`(0x697280 area)`」等、area/一帯と明記） | **補正しない**（実呼出サイトで裏取り） |
| **ダンプ/走査開始位置**（例 `0x4AE900` = `0x4AE8C0` 関数内） | **補正しない** |
| シンコール / シンボリック定数 / vtable オフセット参照 | **補正しない** |

> 出所が `docs\Oblivion_decompiled.c` の**命令行**（`FUN_*` の定義ではなく本文中の分岐・
> ラベル）である限り、それは**厳密な命令アドレス**であり、関数先頭でなくても正しい。

**Step 2: strong 証拠（補正してよい）— 2つ以上が独立に成立した場合のみ**

| # | strong 証拠 | 実測例 |
|---|---|---|
| S1 | `a+0x400` が **マッピング非依存の GT 集合**に属する（オペコードテーブル impl 532件 / GT E8 ターゲット集合 / **`.rdata`・`.data` からの imm32 参照**）で、`a` は属さない | Actor vtable `0xA6DFF4+0x20` = `0x5E5240` |
| S2 | `a` の先頭バイトが**命令境界として破綻**し（mid-instruction）、`a+0x400` が教科書的プロローグ（`51 8b 4c 24 ..` / `83 ec ..` / SEH `6a ff 68 .. 64 a1 ..`） | `0x401B00`(garbage) vs `0x401F00` |
| S3 | `e8(a)==0` **かつ** `e8(a+0x400)≥3`（＝`0x401B00`: 0 vs **4,826**、`0x401B20`: 0 vs **7,530**） | オラクル実測 |
| S4 | 記録元スクリプトが既知の誤り生成系（**rawptr 0x800** の加算、生 E8 byte 走査の窓ずれ `impl+0x400`） | opid `0x1078` の `0x24cd158d` |

**Step 3: weak 証拠（単独では判定不可・補正根拠に使えない）**

| weak 指標 | なぜ弱いか（実測） |
|---|---|
| `e8(a)==0` | 仮想関数・シンコール・スタブ・`mov al,1;ret` は呼出0が正常（V9 で K1=8/K4=11 件） |
| `cc×4` 前置が無い | int3 パディングが **1〜3 バイト**の関数境界を落とす（`0x693FDC = 5e 59 c3 cc` → `0x693FE0` は正当な関数先頭） |
| `.text` 内の imm32 参照数 | 命令境界ずれの誤デコード由来が多数（初版ヒューリスティックは 49 LOW / 8,878 AMBIG で失敗） |
| 「0x100 アライメントでない」 | 関数先頭にアライメント保証はない |
| `a+0x400` だけが関数先頭に見える | `a` 自体が正当な命令アドレスのこともある（下記例） |

**Step 4: 実測で確認した2例（主張の出所が判定を決める）**

| アドレス | 実測 | 結論 |
|---|---|---|
| `0x67108F` | 生バイト `e8 5c da ff ff` = **`call 0x66EAF0`**（正しい命令）。E8 呼出 **0** 件、直前4バイト `48 08 8b cf`（非 cc）。一方 `+0x400` = `0x67148F` は `06 8b 90 70 01 00 00`（`push es` ＝ mid-instruction 崩壊） | **`a` が正、+0x400 すると壊れる** → 補正しない |
| `0xA126A6` | `a` も `a+0x400` も教科書的プロローグを**どちらも持たない**（`c8 81 a9 00` = `enter` / `00 89 44 24 10` = 崩壊）。E8 呼出とも 0 | プロローグ判定では**決まらない** → 出所（デコンパイル命令行）が正 |

**Step 5: 決定手順（テンプレート）**

1. 主張の種類を特定 → 非「関数エントリ」なら**補正せず終了**
2. 関数エントリなら strong を評価（S1〜S4）。**独立に2つ以上**成立するか
3. **変更前に必ず、その位置の実命令を読む**（`jmp a` / `push a` / `call [a]` が在れば `a` が正しい）
4. strong 2つ以上成立 ＋ `a` が mid-instruction なら +0x400（または GT から再導出）を適用
5. 適用後は行数・CRLF・BOM 不変を assert し `.bak` を取る
6. 表のような**回帰コーパス**（V3 の17件）でルールを再検証する
7. **Ghidra ラベルの照合は必ず lowercased で行う。** デコンパイルのラベルは`FUN_00503c60` のように **hex 部分が小文字**で出力されるため、`FUN_%08X` 形式（大文字）と直接比較すると一致せず**偽陰性**になる。本ワークストリームでもP3判定 / V10 join / V11 refs の**3箇所**で同一バグを踏んだ。機械可読の突合可否表は `tmp\re\v10_impl_decompile_join.csv`（527行: opid/name/impl/in_decompile/fun_label/**decompile_line**/cc_prefix/prologue16/前後FUN/gap_kind/note）を参照。

**回帰コーパス（V3 で全件「誤検出＝ドキュメント正」と確定した17件）**:
`0x597540`（`jmp` 先）/ `0x8B9500`（呼出元）/ `0x8B97A0`（`push` オペランド）/ `0x9ED790`
/ `0x4AE990`（vt+0x354）/ `0x9FAF40`・`0x9FB000`・`0x9FB060`・`0x9FB0C0`・`0x9FB120`・
`0x9FB180`・`0x9FB1E0`（シンコール7件）/ `0x693FE0`・`0x6A6890`（MGEF 表21件の均質性）/
`0x4AE900`（関数内ダンプ位置）/ `0x695000`（範囲端）/ `0x697280`（area 概略、実呼出は
`0x69730A` = +0x8A）。

### 49.1 依頼4-1（audio）: FUN_006ad030 / FUN_006aa1a0

- `FUN_006ad030`（0x6ad030-0x6ade00、1080 命令）= audio オブジェクト（this）の音量適用更新。
  冒頭 `cmp byte [0xb16180],0`（audio 有効フラグ）で即 return、`esi=ecx`（this）は再代入なし。
- `FUN_006aa1a0(value, apply)` = 音量セッタ。value を 0..1 クランプ。
  apply 真で `[this+0x2f8]`（target）と `[this+0x2f0]`（current）へ書込。
  `[0xb3c0ec]` により差替値 `[0xb16188]`、`[this+0xdc]&1` でミュート（`[this+0xb8]` 乗算）。
- `FUN_006aa1a0` の呼出 6 箇所（0x6ad287 / 0x6ad565 / 0x6ad873 / 0x6ad92f / 0x6adbe7 / 0x6addc3）は
  すべて同一 this の同一 `[esi+0x2f0]` を更新。site 0x6ad92f のみ差分ランプ
  （|target-current| > 0.02 = `[0xa57604]` で ±2.0 = `[0xa73e80]` ステップ）。
- 他 5 site は `test byte [esi+0xdc],0x18; jne` スキップガード → `fld [esi+0x2f0]` → 適用。
- 結論: 「1 関数が 5 系統（master/music/effects/voice/footstep）を順に回す」構造は存在しない。
  系統の対応付けはオブジェクト生成側（呼出元 0x6ae8ea / 0x6af319、`FUN_006acd10` 呼出元 11 件）で
  決まる。FUN_006ad030 / FUN_006aa1a0 は音楽系（DirectShow 経路）の音量適用として整理する
  （5 系統対応の前提は誤り）。
- 設定キー文字列群（`:Audio` サフィックス、bSoundEnabled〜iMaxImpactSoundCount）は
  raw VA 参照 0 件 = 設定ファイル専用文字列。

### 49.2 依頼4-2: FUN_0066F420（Player メソッド、691 命令）構造解析

- 範囲 0x66F420-0x66FD8A、`ret 4`。this = PlayerSingleton（0xb333c4。呼出元で ecx 設定）。
- 呼出元は 1 件のみ: 0x5B8FB0（E8 走査。データ内ポインタなし）。
  その手前で `SetupTrait(0xfa1, 1.0)`（表示確定）→ `FUN_0057cfe0`（メニュー復帰/有効化）→
  MM 更新 3 連（0x583e60 / 0x5821f0 / 0x583f40 フェード更新）が呼ばれており、
  「メニュー表示確定 → Player 同期」の文脈で呼ばれる。
- 構造（確定分）:
  1. 入口ゲート `vtbl+0x25C(this)` が真なら即 return。
  2. `[Player+0x12C] = 1`（処理中フラグ）… 末尾で 0 に戻す。
  3. `[0xb13228] != 0` なら `FUN_00466B70`（文字列 "autosave" を参照する 37 命令関数）。
  4. `vtbl+0x380(this)` を 2 回呼び結果を `[Player+0x1e0]` にキャッシュ。
     関連オブジェクト `[Player+0x58]` の `vtbl+0x184()` の `[eax+0x20]==0x16` で `FUN_00602050(this, obj)`。
  5. 中盤: グローバル 0xB3BD00 の管理処理（0x679a70 / 0x677ec0(0.0f)）とアクター系処理群
     （0x673b00 / 0x673b10 / 0x674200 / 0x673e90 / 0x673c10 / 0x674a20 / 0x676940 / 0x676a40 ほか）、
     `FUN_0066f370`、0x578e90 / 0x57b950（MM 帯呼出）。
  6. 末尾: リスト走査。要素の `[→+0xC→+0x1C+0x98]` が `0x47445553`（バイト列 "SUDG"）と一致したら
     `FUN_009832e6`（スクリプト VM イベント送出）へ `(0xb14914, 0xb14ff8)` を渡し `[eax+0x3D]=1`。
  7. 終了処理: `[Player+0x12C]=0` → 0x679a70 / 0x677ec0(0.0f) → `vtbl+0x2EC(this)` →
     `[Player+0x764]/[Player+0x760]` のブロックを 0x6b73e0 → 0x401f20 で解放 →
     `[Player+0x114]=0` → `FUN_0068aa10`。
- 確定分の要約: Player 側の「UI 遷移完了後の同期処理」で、管理リスト/アクターの一部を再評価し、
  条件一致オブジェクトへスクリプトイベントを送出する。イベント種別の断定（0xb14914 / 0xb14ff8 の
  実行時内容、タグ 0x47445553 の対象カテゴリ）は §50 継続とする。
- 全命令ダンプ: `tmp\re\f66f420_full.txt`（692 行）。

### 49.3 依頼C: 難易度式の再確認（§41-4 / §45）

- `FUN_005e2560`（0x5e2560、ret 8、ecx=任意 this、引数 [esp+4]=base、[esp+8]=Actor* p）
  実命令列を完全確定（`tmp\re\s49a.txt` / `d2560.txt`）。
- 実式（実命令からの復元）: `x = playerDifficulty * 10.0f`（10.0f = `[0xb37b88]`、
  fDifficultyDamageMultiplier、既定 10.0、setter 0x9ed780）。
  - `playerDifficulty == 0`（f64 0.0 比較）なら base をそのまま返す（倍率 1.0）。
  - `x <= 0` 側: `f = x + 1.0f`（f64 1.0 = `[0xa2f928]`）。
  - `x > 0` 側: `f = 1.0f / |x - 1.0f|`（1.0 は fld1、ABS は fxch/fabs の手動実装。
    `x == 1.0` は base 返しで回避）。
  - 適用方向: this==PlayerSingleton / p==PlayerSingleton の比較と cl フラグで
    `fmul` / `fdiv` を切替。どちらでもない場合は base のまま。
- `playerDifficulty` = `Player+0x734`（float）。単位はスライダー生整数 0..100 がそのまま入る。
  書込元は全数走査で 2 件のみ:
  - 0x5a38d4: 難易度スライダーハンドラ。`GetTrait(0xfb5)`（user7 = スライダー生値 0..100）→
    `[0xb14eb0]` 経由 → `fstp [Player+0x734]`（`base SetupTrait 写像: 0x5a3540`〜）。
  - 0x66af7a: グローバル `[0xb14eb0]` からのアクターコピー。
- 読取元: 0x5a36d6 / 0x5a387f（スライダー UI）、0x5e257c / 0x5e2589 / 0x5e25ac（FUN_005e2560）。
- 呼出元 3 件: 0x5e5903 / 0x69a028 / 0x6a8755。
- GMST 4 種＋関連 1 種: `fDifficultyDamageMultiplier`（名 0xa5b128 / slot 0xb37b88 / 既定 10.0 /
  setter 0x9ed780）、`fDifficultyMinValue`（slot 0xb37b70 / -1.0）、`fDifficultyMaxValue`
  （0xb37b78 / 1.0）、`fDifficultyDefaultValue`（0xb37b80 / 0.0）、基底 0xb37b68。
  セレクタ 0xa1fdf0〜0xa1fe30。setter 5 本（0x9ed6c0 / 0x9ed6f0 / 0x9ed720 / 0x9ed750 / 0x9ed780）完全逆アセンブル済み。
- XML 側: `gameplay_menu.xml` の `gameplay_difficulty_slider`（id=1）。prefab
  `horiz_floating_scroll.xml`（user1=0 min / user2=100 max）。trait user7（0xfb5）= 0..100 生値。
- **未解決（継続課題）**: `FUN_005e2560` 実式と「実機 d=73 → 2.280」表示の数値整合。
  現行移植の `pow(6,(d-50)/50)` は d=73 → 2.2799 で実機と一致するが、実命令の f とは形が異なる。
  §49 では「実命令は上記のとおり。数値整合（スケール・表示式）は要再検証」と明記する。

### 49.4 依頼B: アーマー習熟倍率の適用先 — 確定 (a) HP 実ダメージ

- `FUN_005f3870`（267 行、ret 0xc）完全逆アセンブル（`tmp\re\f3870_full.txt`）。
- 軽装 perk 18 / 重装 perk 27。rank>=2 = Journeyman、==0 = Novice の定数
  （`0xb374f0` / `0xb374f8` / `0xb37500` / `0xb37508`）。
- `FUN_00403c00`（GMST 倍率）を `fmul` → 現 HP を `FUN_00484850` で取得 → `fsub` → 0 クランプ →
  `FUN_00488830` で HP 書込。
- → **習熟倍率は装着者への実 HP ダメージ（a）に乗算適用される**。防具コンディション減少ではない。

### 49.5 依頼2: FUN_005febf0（近接 12 段）への習熟適用

- `FUN_005febf0` 完全逆アセンブル（2107 命令、`tmp\re\febf0_full.txt`、末尾 ret 0xc）。
- 習熟 4 種定数（0xb374f0 / 0xb374f8 / 0xb37500 / 0xb37508）への直接参照 0 件。
- アーマー軽減段は VA 0x5ff712 以降。習熟倍率は被弾側 `FUN_005f3870`（49.4）で HP 減算時に乗算され、
  近接ダメージ式本体（febf0）には組み込まれない。

### 49.6 依頼A・依頼3: メニューフェード「開く側」の確定とノード生成分類（本セッションで確定）

#### 49.6.1 ノード生成の唯一のコンストラクタ FUN_00584300

- 0x14 バイトノード: `[+0x00]`=source（menu）、`[+0x04]`=current（初期値 **0.0**）、
  `[+0x08]`=duration（下限 0.001 = `[0xa37080]` で clamp）、`[+0x0c]`=prev、`[+0x10]`=next。
- MenuManager `[0xb3a6e0]+0x130` の双方向リストへ末尾追加。
- 追加前に `FUN_00583cf0(source)` で同一 source の既存ノードを除去。
- 呼出元は 7 件のみ（生 E8 走査、既知 7 件と一致）:
  | site | 所属関数 | 位相 [+0x24] | 分類 |
  |---|---|---|---|
  | 0x5843d0 | FUN_00584390（107B） | 8 | 閉じ |
  | 0x58479a | FUN_00584740（216B） | 2 | 開き（表示） |
  | 0x587596 | FUN_00587550 / 0x587550（627B、4 大メニュー再構築 switch） | 8 | 再構築（閉じ初期化） |
  | 0x5875da | 同上 | 8 | 同上 |
  | 0x58761e | 同上 | 8 | 同上 |
  | 0x587662 | 同上 | 8 | 同上 |
  | 0x588a9a | FUN_00588a70（別系統、§37.6 の「現在値から目標値」ノード） | - | 別系統 |

#### 49.6.2 閉じ: FUN_00584390

- duration = `GetTrait(0xFDB)` → 0 なら `GetTrait(0xFDC)`。traits 配列なし（`[menu+4]==0`）は
  既定 0.25f（`[0xa41304]`）。
- `FUN_00584300(this, duration)` → `[this+0x24] = 8` → `FUN_00583c30`（リスト即時更新）へ tail jmp。
- 呼出元 13 件（0x57A5F2 / 0x57C57B / 0x57C763 / 0x57C927 / 0x5851E2 / 0x5A54C8 / 0x5A61F8 /
  0x5A95E4 / 0x5A999D / 0x5B40AB / 0x5C1BE3 / 0x5D60B0 / 0x663161）。呼出元は
  `FUN_005898f0(menu)` でルートを取り `FUN_00584390(root)` の形が基本。

#### 49.6.3 開き: FUN_00584740

- 入口ゲート: `GetTrait(0xfa1)` を fcomp `2.0`（`[0xa379b4]`）と比較し、**等しいときのみ**本体実行
  （不等なら 0x584815 で即 return）。=「現在非表示（visible==2.0）のメニューだけを開きフェードに載せる」。
- duration 取得順は FUN_00584390 と同じ（0xFDB → 0 → 0xFDC）。
- `FUN_00584300(this, duration)` → `[this+0x24] = 2`。
- 親メニュー `[this+0x14]` が存在し `GetTrait(0x1772)==2.0` のとき、`FUN_0057cfe0(MM, 親)` で
  親メニューを復帰させ、`FUN_0057f9f0(0xfdd)`（mouseover）を設定 → `FUN_00583c30` へ tail jmp。
- 呼出元 47 件（生 E8 走査。代表: 0x57A559 / 0x57A56B / 0x57A57D / 0x57A60A、0x57C4F9 帯 11 件、
  0x593354（破棄系パス）、0x5D8A28、0x6630F8 / 0x663110（state ∉ {2,4} のときのみ呼出））。

#### 49.6.4 再構築 switch: FUN_00587550（docs §37.6 の「0x587560」= 先頭 0x587550）

- `GetMenuByID(0x589b70)` → 既存メニューがあれば `vtbl[0](1)` で破棄 →
  ID 別 getter で再生成: 0x3ff Map → 0x579f80 / 0x3fe Magic → 0x57a180 /
  0x3ea Inventory → 0x57a2d0 / 0x3eb Stats → 0x57a440。
  これら getter は ctor ではなく（0x579f80 は MM フィールド検査後に `jmp 0x5bb6c0`）。
- duration は `GetTrait(0xFDB)` のみ（0xFDC フォールバックなし）→ `FUN_00584300` →
  `[root+0x24] = 8` → 生成メニューを返す。
- 呼出元は 1 件のみ（0x5866DC）。通常の開閉では呼ばれず、メニュー再読込/再構築系の専用経路。
  実装上の意味: 4 大メニューを作り直す際に「閉じ(8)」初期化を付与する。

#### 49.6.5 進行と完了の位相機械（FUN_00583f40、MenuManager フェード更新ループ）

- 呼出元 4 件: 0x579ef9 / 0x5abb40 / 0x5adaef / 0x5b8fa4（→ 0x5b8fa4 の直後に FUN_0066f420 呼出）。
- ノード progress = current/duration（0..1、clamp）。**開きも閉じも current は 0→1 の前進のみ。
  逆再生は存在しない（§48 と完全整合）。**
- `[+0x24]==2`（開き）:
  - 進行中: `SetupTrait(0xfa1, 2.0)`（非表示のまま）、widget alpha = 1.0 − V、
    Pause/Message 系のみ Blend Value = V。
  - 完了: `[+0x24] = 4`（→ 1）。`GetTrait(0x1772)==2.0` の特殊メニュー（Dialog/Pause 系）は
    0x5841de の再構成処理（DialogMenu 動的キャスト・PauseMenu は破棄 + 0x5a4510）。
    通常は `SetupTrait(0xfa1, 1.0)`（表示確定）、widget alpha = 0.0、
    Pause/Message 系のみ Blend Value = 0（黒解除）。
- `[+0x24]==8`（閉じ）:
  - 進行中: `[menu+9]=1`、`SetupTrait(0xfa1, 2.0)`、widget alpha = progress、
    Pause/Message 系のみ Blend Value = V。
  - 完了: `[+0x24] = 1`、`SetupTrait(0xfa1, 2.0)` 維持、widget alpha = 1.0、
    Pause/Message 系で arm 時のみ Blend Value = 1.0（黒へ）、arm 解除（`[0xb42d54]=0`）。
- `[+0x24]` 位相まとめ: **1 = アイドル/完了、2 = 開き、4 = 開き完了直後の中間、8 = 閉じ**。
- `visible`（0xfa1）: **1.0 = 表示確定、2.0 = 非表示（遷移中含む）**。閉じ完了後は 2.0 のまま
  （=非表示）。開きが動作するのは visible==2.0 のときだけ（49.6.3 のゲート）。
- `V` = フレーム先頭で `[0xB33398]+0x20` から取得する共有フェード進行値。
- Blend Value（`0xb42d50`、float、ウィジェットプロパティ "Blend Value" のグローバルストレージ）を
  書くのは **PauseMenu(0x3f3) / MessageMenu(0x3e9) 系のみ**（bl 判定）。arm フラグ `0xb42d54` は
  0x57d13c 系（メニュー開閉ルーチン）で設定される。
- §37.6 の呼称修正:
  - `FUN_00584740`: 「実際に閉じる」→ **「開き（表示）フェード」**（state=2、完了で visible=1.0）。
  - `FUN_00587550`: 「ID 指定クローズ」→ **「4 大メニュー再構築＋閉じ(8)初期化」**（呼出元 1 件）。

#### 49.6.6 依頼A への直接回答

- 開く側は**存在する**。`FUN_00584740`（state=2）が開き（表示）ノードを作る。
- `FUN_00584300` 呼出元 7 件の開/閉分類: 49.6.1 の表のとおり（開き 1 / 閉じ 4＋再構築 1 / 別系統 1）。
- current 初期値: **0.0**（`[node+4]`、両方向共通）。
- `FUN_004A2A90` へ渡す値: **current（0→1）をそのまま**（§48.2 と同じ。開きでも変更なし）。
- 方向: 逆再生なし。開きも閉じも「新規ノードを current=0 で追加して 1 へ前進」方式。
- Blend Value: 開き完了で 0（黒解除）、閉じ完了で 1.0（黒）。ただし書込は PauseMenu/MessageMenu 系のみ。

#### 49.6.7 依頼3 残（stackingtype / alpha=0 / locus=true）

- リストノード生成の開/閉: 49.6.1〜49.6.4 で確定（本節が回答）。
- stackingtype（0xfa5）: §37.5 の 4 値ゲート（6006/6007/102/103）は内部判定用。
  移植では外部挙動（no_click_past 等）のみ再現すればよい。
- alpha=0 / locus=true: メニュー XML ルートの宣言属性。alpha=0 = 初期透明
  （表示はフェード機構が駆動）、locus=true = ルートがキーフォーカス対象（§25.8 / §41 の記述どおり）。

### 49.7 未確定・§50 送り

- 難易度の数値整合（実命令式 vs 実機表示 2.280）— 継続（49.3）。
- FUN_0066F420 のイベント種別（0xb14914 / 0xb14ff8 の実行時内容、タグ 0x47445553 の対象）— §50。
- audio 系統対応付けの最終確定（呼出元 0x6ae8ea / 0x6af319、FUN_006acd10 呼出元 11 件の生成順）— §50。
- 低優先: 未文書化メニュー XML（Container / QuickKeys / LevelUp）— §50。
- 便2（バッチ2、13 件）は §50 以降で処理。

---

## §50 Opencode 解析統合（便2 B1〜B13 / C1〜C6 / A6）

### §50.0 経緯

別エージェント（Opencode, opencode/deepseek-v4.1-flash-free variant=max）が便2（B1〜B13, C1〜C6）および §39.4 残課題 A6 を解析し、本リポジトリ `tmp\re\` へ成果物を直接出力していた（`opencode.db` = `C:\Users\hiroki.kogarumai\.local\share\opencode\opencode.db`、424 MB）。

最終提出 Markdown まで化けたのは `s50_a5.md`（難易度式）/ `s50_dmg.md`（ダメージ経路）/ `s50_input.md`（入力抑制）/ `s50_magic_stack.md`（魔法・stacking）の 4 本のみ。B2/B3/B10/B12/C 系は subagent が truncate しており最終 md 未作成。本節は残る生ダンプ txt（`s50_*.txt`）と subagent セッションログ（`tmp\re\opencode\*.txt`）から確定値を回収し統合したものである。

対象バイナリは従来どおり `Oblivion.exe`（ImageBase 0x400000、md5=CDD2F0C5EFF198D4F26B7B5B54CE4930、len=7,898,624）。VA→ファイルオフセットは `pe.get_offset_from_rva(VA - 0x400000)`。

### §50.1 難易度ダメージ倍率（訂正: §41.4 / §49.3）

**エンジン実式（確定）**: 難易度 `d` は **[-1.0, +1.0]** の正規化値（既定 0.0）。`M = fDifficultyDamageMultiplier`（EXE 既定 10.0f、Oblivion.esm ロード時 overlay で **実効 5.0**）。`x = d * M`。

```
被ダメージ倍率 f = (d > 0) ?  x + 1.0
                  (d < 0) ?  1.0 / |x - 1.0|
                  (d == 0) ? 1.0
与ダメージ倍率 = 1.0 / f
```

- 実バイト根拠: `0x5E25B2 test bl,bl; je 0x5E25F5`（bl = d の符号）。d>0 → `x+1.0`、d<0 → `1.0/|x-1.0|`。**§49.3 の分岐記述は逆であった（訂正）**。
- `FUN_005e2560` 署名: `float FUN_005e2560(float base, Actor* p)`、`ecx=this`、`ret 8`（0x5E25D8）。呼出元 3 件: `0x5E5903`（FUN_005e58f0、戻りを AV index 8 = Health に適用、this=被弾側）/ `0x69A028`（AI 被害見積り）/ `0x6A8755`（AV==8 判定時に [esi+0x18] へ書戻し）。
- x87 フラグ復号: FCOM/FUCOM 後 等値=C3(ah bit6=0x40)、大小=C0(bit0=0x01)、非数=C2(bit2=0x04)。`test ah,0x44 + jnp` = 等値分岐、`test ah,0x41 + jne` = not(st0>src)。

**難易度フィールドの単位は [-1,+1]（0..100 ではない）**:
- `FUN_005a3540` が `SetTrait(0xfb0, fDifficultyMaxValue=1.0)` / `SetTrait(0xfaf, fDifficultyMinValue=-1.0)` を設定。
- スライダー値 trait `0xfb3`（=user5）はメニュー生成時に `fld [Player+0x734]` で初期化。
- ハンドラ `0x5A387E` は user7（0xfb5）とフィールドの `fucomp` で同一値スキップ。
- UI 表示 % = `(d + 1) * 50`。

**[Player+0x734] の書込元は 2 箇所のみ（全数走査で確定）**:
- `0x5A38D4`: 難易度スライダーイベント。`GetTrait(0xfb5 = user7)` を **変換なしで** 格納。
- `0x66AF7A`: アクター初期化。`fld [0xB14EB0]; fstp [esi+0x734]`。

**「実機 d=73 → 2.280」は循環参照であった（確定）**。出所は移植側自身のログ（`app\src\main\cpp\engine\renderer.cpp:7822` の `"difficulty=%d (x%.3f)"`）と同移植の `app\src\main\cpp\system\settings_manager.cpp:7` の `pow(6,(d-50)/50)` = 2.2799。エンジンで d=73 相当は被ダメ 3.300 / 与ダメ 0.303。

現行移植式 `pow(6,(d-50)/50)` が一致するのは d=0/50/100 の 3 点のみ（d=25→3.5x、40→2x、45→1.5x、75→0.286 で乖離）。

**推奨修正式（f32、difficulty 0..100 clamp 済み前提）**:

```cpp
const float v = (difficulty - 50.0f) / 50.0f;   // [-1,+1]
if (v > 0.0f)  return 1.0f + 5.0f * v;          // d>50 で被ダメ増
if (v < 0.0f)  return 1.0f / (1.0f - 5.0f * v); // = 1/(1+5|v|)
return 1.0f;
```

適用箇所: `app\src\main\cpp\system\settings_manager.cpp:7-13`（現行）→ 被ダメ側 `app\src\main\cpp\game\player.cpp:52-55`（唯一の使用箇所）。与ダメ側（×1/f）はエンジン 3 site で実施されるが移植未実装（別タスク）。

### §50.2 ダメージ計算式（近接・B4 / 疲労・B5）

**`FUN_005FEBF0` = Actor 仮想関数 `vtable+0x3AC` = 戦闘ダメージ値計算**。実装 4 件: vtable `0xA6E074` / `0xA6FC9C` / `0xA710F4` / `0xA73A0C`。呼出形: `ecx=[actorRef+0x58]; call [ecx->vt+0x3AC](refA, int, flag)`。

- `flag == 1` → `0x6AF880(actorObj,0,0,-1,-1,weaponType,0,0.0,0.0)` 経路 → `0x6005C0` 共有テール。
- `flag == 0` → 本体計算（位置差・block/knockback）。

使用 GMST（名前解決済み）: `fDamageSkillBase/Mult` / `fDamageStrengthBase` / `fDamageToWeaponPercentage` / `fDamageToArmorPercentage` / `fDamageSneakAttackMult` / 素手 `fHand*` / ブロック `fBlockMax/Amount*` / `fCombatDistance` / ノックダウン `fKnockdown*` / ノックバック `fKnockback*` / 疲労 `fFatigueAttackWeapon*` / `fFatigueBlockSkill*` / 死亡吹き飛ばし `fDeathForce*` / 難易度 `fCombatVulnerabilityMod` / `fCombatRelativeDamageMod` / `fCombatDamageScale` / `fCombatDistanceMin` / スニーク特典 `fPerkSneakAttack*` / 運 `iActorLuckSkillBase` / `fActorLuckSkillMult` / `fDetectionNightEyeBonus`（3.0）。

ヘルパー:
| VA | 役割 |
|---|---|
| `0x547B90(a,b)` | 運補正付き技能値 |
| `0x547280` | 素手ダメージ |
| `0x546BA0(powerLevel,direction)` | パワーアタック方向別倍率 |
| `0x5474A0` | ComputeBlockAmount |
| `0x5475D0` | ノックダウン |
| `0x547690` | ノックバック |
| `0x547770` | 死亡吹き飛ばし |
| `0x5477F0` | GetPerkSneakAttackMult |
| `0x547910` | 難易度スケール |
| `0x546B20(min,max)` | `min + rand/32767 * (max-min)`（`0xA3D5A8` = f32 32767.0） |
| `0x546C60` / `0x546CA0` | AI hand / AI magic |
| `0x4B4C70` | 重装フラグ |
| `0x5F23B0` | 熟練度 |
| `0x6131D0` | 射程判定 |
| `0x47DF80` | rand |

テール（`0x600379`〜`0x6005E7`）: 対象 Health を `vt+0x284(8)` で取得し比を保存。即死判定は比を GMST `0xB36F58` と比較 + `rand/32767` を `0xB36F50` と比較。`0x5FC090(actorObj,targetRef,int)` でヒット成立 → `0x5F4FD0(targetRef)` 武器耐久処理。死亡吹き飛ばしは方向 `vt+0x174` → `[targetRef+0x58].vt+0x2F0`。プレイヤー判定 `cmp [targetRef],[0xB333C4]` → `0x7EB010(1)`。戦闘通知 `0x679340(0xB3BD00, 8, targetRef)`。最終 `targetRef.vt+0x3A8(actorObj,0)`。

**疲労（AV index 0x0A = Fatigue）**: テーブル `0xB0A1A8`。

- カーブ: `0x547F00` = `fFatigueBase - (1-x) * fFatigueMult`、`0x547F20` = `x * fFatigueReturnMult + fFatigueReturnBase`、`0x547F40`(Run)、`0x547F60`(Jump)。
- 攻撃消費 `0x547560` = `fFatigueAttackWeaponBase + fFatigueAttackWeaponMult * dmg`（パワーアタック時 × `fPowerAttackFatiguePenalty`）。ブロック消費 `0x547590`。
- 疲労段階 `0x56A300(fatigue値)` → 0〜4。弓系 `fMarksmanFatigueBurnPerSecond/PerShot`、`fFatigueCastBase`。

疲労系 GMST 既定値（B10 より）: `fFatigueBase`=1.25 / `fFatigueMult`=0.5 / `fFatigueReturnBase`=10.0 / `fFatigueAttackWeaponBase`=8.0 / `fFatigueAttackWeaponMult`=0.1 / `fFatigueBlockSkillBase`=5.0 / `fFatigueBlockSkillMult`=-0.04 / `fFatigueCastBase`=15.0 / `fFatigueRunBase`=8.0 / `fFatigueJumpBase`=4.0 / `fFatigueJumpMult`=4.0。

### §50.3 プレイヤー被ダメージ経路（B1）

- `vt+0x3AC`（=FEBF0）の in-code 呼出は 2 箇所のみ: **`FUN_005F6540`**（攻撃/スニーク統合解決）と **`0x5E8B80`**（プレイヤー露光/視認性、`FEBF0(esi,1)` の戻りを 100.0 と比較）。
- `FUN_005F6540`: `this=ebx`、args = (対象 ref, out byte, byte[+0x11c], byte[+0x12c])。`[0xB333C4]`（Player singleton）と比較分岐。`0x4D7E90` = GetDistance。`0x5F3B50(ref)` = スニーク状態。`FEBF0(ebp,0)` → ftol、`GetAV(0x29 = NightEyeBonus) > 0` で ×3.0 cap 100。`0x5F2820` = 武器耐久/ヒット処理。`0x5463F0`（16 引数）= スニーク検知値式。最終 `[ebx+0x58].vt+0xA8(ebp, 3 or 0, flag, 値)`。
- **プレイヤー攻撃の final apply（HP 減算）の直接箇所は `vt+0xA8` スタブのため未確定**。候補は `0x6AF880`。

移植側 `Player::takeDamage` は呼出元ゼロであるため、エンジン経路に合わせるなら「AI 攻撃解決 → `vt+0x3AC`（ダメージ値）→ `vt+0xA8`（適用スタブ、実体 `0x6AF880` 系統）」を再現し、`Player::takeDamage` をその適用スタブから呼ぶ形にするのが最も忠実。

### §50.4 Actor vtable+0x398（魔法/近接ヒット受信、B6）と stackingtype（B7）

**`Actor` 系メイン vtable +0x398 = `0x5EE760` = 魔法/近接ヒット受信処理**。実装 4 件。引数: (`this` = 被弾 Actor, `arg1` = 攻撃元, `arg2` = float 100.0 クランプ, `arg3` = float, `arg4/arg5` = vec3*)。

- 魔法側: `FUN_00699900`（魔法爆発）→ `0x699BCA`。
- 近接側: `FUN_005febf0` → `0x5FFF97`。
- 委譲: Actor `+0x390` / `+0x394` thunk → process `+0x398` / `+0x39C`。
- 訂正: §17.11.6 LowProcess 記述（`Actor+0x58` = LowProcess、vtable `0xA720A4`、基底 `0xA6F464`）。

**stackingtype 値テーブル（確定）**:

| 文字列 | 値 | バニラ出現数 |
|---|---|---|
| `&click_past;` | 101 | 0 |
| `&no_click_past;` | 102 | 41 |
| `&mixed_menu;` | 103 | 0 |
| `&does_not_stack;` | 6008 | 8（HUD のみ） |

- 文字列プール `0xA6AA28`〜`0xA6AAE0`。登録関数 `0x58A0A0`（約 223 呼出）。表 slot `0xB3B260`。
- 挙動 5 系統: 生成時 `SetTrait(0xFAB = depth)` / `TileMenu 0x591CB0` / ゲート `FUN_00584880` / 昇格 `FUN_0058fba0` / does_not_stack 排除。
- 定数: `6006.0f=0xA69770` / `6007.0f=0xA69764` / `102.0d=0xA69778` / `103.0d=0xA69768` / `6008.0f=0xA6A040` / `101.0d=0xA6C730`。

### §50.5 メニュー開閉時の入力抑制（B11 / B9）と ControlsMenu INSTRUCTIONS（B8）

**`0xb333b8` = スクリプトコマンド `SetSceneIsComplex` の評価結果（第 1 引数 != 0）ラッチ byte（§42.3 のポーズ/複雑シーン判定ではない）**。
- 唯一の書込 `0x50E9D0`（cmd id 0x115D）。毎フレーム末尾 `0x40DBB9`〜`0x40DBCB` で 0 クリア。
- 読取 `0x40D8B6 call 0x889810(dt, [0xb333b8])` = フレーム更新モード 2/3。
- `0xb380f8` = `fMagicTrackingLimit` = 3.0 / `0xb38100` = `fMagicTrackingLimitComplex` = 1.0。

**`0xb3a6d4` = メニュー破棄（teardown）中ラッチ byte**。書込 `0x57CCCB` / `0x57CD87` / `0x581B18` / `0x581B3D`。読取 `0x572EE2` / `0x5A586B` / `0x679A75`。
**`0xb3a6e0` = UI（メニュー）マネージャ singleton ポインタ**。get-or-create `0x582160` → ctor `0x5802b0`。
メニュー開閉時のワールド入力抑制は「破棄ラッチを立てる → 入力モード強制解放 / UI 破棄遅延 / ワールド更新停止」。
**入力モードレコード stride 0x18（24 byte）**: obj `@0xb12dd0+24i`、活性 `@0xb12dc8+24i`、値 float `@0xb12dd4+24i`。旧「stride 8」は撤回。

**ControlsMenu INSTRUCTIONS 実文言（確定）**:
```
sprintf("%s %s %s", "Press the", STRUPR(デバイス名テーブル[ControlsMenu+0x5c]), "button you want mapped to this action.")
```
- 設定箇所: `FUN_0059C3F0` 末尾 `0x59C538`〜`0x59C599`。呼出 `FUN_0059C5E0`。
- 文字列: `"Press the" @0xa615e0` / `"button you want mapped to this action." @0xa61608`。デバイス名テーブル `0xb39548`。
- `FUN_0059B640(widget, flag)` = 汎用 On/Off 表示更新（`"On" @0xa4b910` / `"Off" @0xa4b90c`）。旧推定「FUN_0059B640 が INSTRUCTIONS を書く」は訂正。

### §50.6 ContainerMenu エンジン側（B2 / B3 / B13）

- ID `0x3f0`、vtable `0xA6B574`（19 slot）、RTTI `.?AVContainerMenu@@` @ `0xB13254`。ctor `0x597A90`、dtor `0x5978D0`。
- slot: [0]削除 dtor `0x597AF0` / [1]`0x597940` / [2]`0x597B80` / **[3] = `0x59A400` コマンドハンドラ（SEH、arg1 = cmd id @ [esp+0x368]、arg2 = widget @ [esp+0x36c]）** / [4]`0x597D00` / [5]`0x598190` / [8]`0x597BD0` / [10]`0x5981D0` / **[11] = `0x598710`** / [13] getID `0x597A80` / [14]`0x5979A0`。生成 `FUN_00599EE0`（§34.3）。

**cmd ハンドラ case マップ @ `0x59A400`**:

| cmd | 意味 | 分岐先 |
|---|---|---|
| 1..5 | cont_p1..p5 タブ | — |
| 7 / 8 | タブ prev / next | `0x59B5AA` |
| 0x10..0x14 (16-20) | ヘッダクリック | — |
| 0x20 (32) | **Take All** | `0x59B44B` |
| 0x21 (33) | **Exit** | `0x59B569`（SetTrait 0xfa7, sound 2, refresh `0x5982A0`） |
| 0x22 (34) | **Haggle** | `0x59B4E7`（`FUN_005BD080` = NegotiateMenu） |
| 0x2a (42) | パネル切替 | `0x59B333` |
| 0x33 (51) | 未特定 | `0x59A4CE` |

**Take All 内部 @ `0x59B44B`**: player/container 選択 `[ebx+0x64]`、`lea ecx,[edi+0x44]; call 0x41E6F0`、container `vtbl+0x190`、`call 0x4876C0`、**`FUN_00492E70(esi,edi,ebp,0,0,[0xb3b279])` = 転送コア候補**、ftol → `[0xb3b27c]`、`FUN_00607B90(edi,1)`、sound 0x1d、`byte[0xb3b278]=1`、refresh `0x5982A0`。

**`FUN_00598710`（slot[11]）`0x598710`-`0x5987B4`**: Enter / keycode 0x1c、kb offset `+0x1b83` / `+0x1b8d`、`FUN_0057C140(0x3f0)` 活性判定、trait `0xfc7`（=user25）書込。
隣接 **`0x5987F0`** = traits `0xfaf`/`0xfb0`/`0xfb1`/`0xfb2`/`0xfbd`..`0xfc1` 設定・リスト走査 = リスト人口（cont_list_contents）候補。

ヘルパー: `FUN_0057DE50(x)` = UI sound / `FUN_0058CEB0(tile,trait,val)` = SetTrait / `FUN_00588BD0(tile,trait)` = GetTrait / `FUN_009828C0` = float→int / `FUN_005790E0(id,mask)` = メニュー可視判定 / `FUN_00403520(inputmgr,[5|0xf],1)` / `[0xb33398]+0x20` = input mgr / `FUN_0059B670` = キー索引フィルタ。

**XML id 対応（確定）**: `cont_tab_layout=7` / `cont_tabs_next=8` / `cont_list_contents=13` / `header_text=16` / `imgs 17/18/19/20` / `cont_p4p5_header_top=15` / `cont_select_frame=42` / `cont_icon_cont_off=43` / `take_all=32`（436 行）/ `exit=33`（492 行）。

未解決: cmd 0x33(51) の意味、転送コア `FUN_00492E70` の確定、`cont_list_contents` 人口機構、スクロール（id 11）ハンドラ。

### §50.7 container_menu.xml 式（A6）

`D:\Cargo\Other\Oblivion\BSA\bsa_Extraction\menus\container_menu.xml`（2529 行）。

- **A6-1 ヘッダ `_text`**: すべて x=130 / y=35 のリテラル（`cont_book_header_text` 1702 行、`cont_keys_header_text` 1826、`cont_stones_header_text` 1945、`cont_misc_header_text` 2064）。
  - `cont_book_header` visible = `user16 != user17`、y = `user16 * 81`（1654-1657 行）。
  - keys/stones/misc visible = `(user0==1 AND userN!=userN+1) OR (user0==5 AND cont_p4p5_header_top.userM!=userM+1)`（N=17/18/19、p4p5 側 user2/3/4）。y = `81 * ((user0==1 ? user17 : 0) + (user0==5 ? p4p5.userN : 0))` の onlyif 連鎖。
- **A6-2 `cont_item_status`（2257 行〜）**: `_handonly = (parent.user12 == 1)`。red = `_handonly ? 208 : 255`、green/blue = `_handonly ? 0 : 255`。height = `_handonly ? 32 : 25`、width = `64 - ((_handonly OR user12 ∈ {2,4,8}) ? 32 : 0)`。
- **A6-3 `marker.x` = `user7 ? 127 (me.user1) : 35 (me.user2)`**（2480 行〜）。`cont_select_left.x` = `0 - me.width(42) + 56` = **14**（2499 行〜）。`cont_select_right.x` = `parent.width(287) - 56` = **231**（2513 行〜）。
- **A6-4 QuickKeysMenu**: `quickkeys_menu.xml` の `quick_key_1_image`〜`8_image`（id 8..15）の filename は全て空（初期値なし）。更新関数 `0x005C1B80` 内 `0x005C1D13` で `push 0xfe6`（filename trait id）→ `sprintf(dest, "%s\\%s\\%s", "Menus", "Icons", iconLeaf)`（fmt `0xa375bc`、`0xa6b100`="Menus"、`0xa3b920`="Icons"）→ **`"Menus\Icons\<leaf>"`** をタイル（menu+0x30+i*4）へ `0x58ced0` で設定。leaf は `0x9832e6` のフォーム情報取得、フォールバック `FUN_005c0c50`、空時 `0xa2f7ec`（""）。
  - ctor `FUN_005C0B50`: 基底 Menu ctor `0x584640`、vtable = `0xA6D1F4`、8 スロット配列初期化のみ（filename 設定なし）。
  - `FUN_005c16e0` は trait `0xfde`（string、fmt `"%s %s"` = `0xa32564`）でラベル設定。
  - スロットグローバル: `0xb3b418..0xb3b41f`（8 フラグ）、`0xb3b420`（状態）、`0xb3b424..`（-1 = 空）、`0xb3b430`（現 index?）、`0xb3b440 + i*16`（16B エントリ）。`0xb14424` は RTTI 文字列。
  - 文字列: `0xA699C4 'quickkeys_menu.xml'` / `0xA6A681 'QuickKeysMenu;'` / `0xA6D262 'QuickKeysMenu.cpp'` / `0xB14430 'QuickKeysMenu@@'`。

**XML 式セマンティクス（確定寄り・`button_long.xml` で検証）**: エンジンは **累算器モデル**で、gate は **直前の累算値に作用**する。`<onlyif cond>` → `acc = cond ? acc : 0`、`<onlyifnot cond>` → `acc = cond ? 0 : acc`。

### §50.8 GMST 全数解析（B10）

- **registrar は 2 本**: `0x41BAE0` = float 登録（992 call site）/ `0x419A70` = dword 登録（int/string、1312 call site）。合計 **2304 / 2304 全数解析成功、重複ゼロ**（static 2056 / dyn 248）。
- 型内訳: **f: 992 / s: 1085 / i: 227**。selector reg 付き stub: 2056 / 2304。slot 範囲: `0x00B33460`〜`0x00B3B7C8`。
- refs 数分布: refs=2 が 262、3 が 1337、4 が 261、…（最大 24）。**descriptor array（配列テーブル）は存在しない** — 登録はコンパイル済みスタブ（registrar 呼出）経由。
- 最多参照 slot（top-25）: `sHair`(0xB38F88, 83) / `sOk`(0xB38CF0, 65) / `sMain`(0xB38F70, 42) / `sRace`(0xB38F78, 41) / `sNo`(0xB38D00, 32) / `sYes`(0xB38CF8, 31) / `sShape`(0xB38FE0, 29) / `sColor`(0xB39330, 27) / `iActorKeepTurnDegree`(0xB36C18, 26) / `sEyes`(0xB38F90, 24) / `sTone`(0xB38FE8, 23) / `iAICombatMinDetection`(0xB372F0, 21) / `fAIAcquireObjectDistance`(0xB368E8, 20) / …
- **難易度グループ（4 件）**: `fDifficultyMinValue` `0xB37B70` = -1.0 / `fDifficultyMaxValue` `0xB37B78` = 1.0 / `fDifficultyDefaultValue` `0xB37B80` = 0.0 / `fDifficultyDamageMultiplier` `0xB37B88` = 10.0（EXE 既定、ESM overlay で実効 5.0）。
- **ESM DATA 確認**: `fDifficultyDamageMultiplier` は Oblivion.esm ロード時 overlay で **5.0f**（EXE 既定 10.0f を上書き）。FNV 名推定 `0x0031C6DA` / `0x0031C6F8`、記録 `0x44 0x49 0x46 0x46 0x00`。
- 生データ: `s50_gmst_full.txt`(392,772 B) / `s50_gmst_9.txt`(458,409 B) / `s50_gmst_summary.txt`(19,964 B) / `s50_gmst_esm.txt`(14,268) / `s50_gmst_esm2.txt`(41,677)。

### §50.9 SleepWaitMenu 確定処理（B12）

`FUN_005D6A80` 入口: `mov eax,[esp+4]; cmp eax,5; push esi; mov esi,ecx; jne 0x5d6b57`（cmd id == 5 のときのみ本体）。

cmd==5 経路:
- `push 1; call 0x57de50`（UI sound）
- `fld1; mov ecx,[esi+0x30]; fstp [esp]; push 0xfa1; call 0x58ceb0`（SetTrait visible = 1.0）
- `mov al,[esi+0x4c]; test al,al; je 0x5d6abd`
- `cmp byte [0xb13218],0; jne 0x5d6ac6`
- `test al,al; jne 0x5d6ad1`
- `cmp byte [0xb13220],0; je 0x5d6ad1`
- `mov ecx,[0xb33b00]; call 0x466b70`（オートセーブ関連候補）
- 以降 `mov ecx,[esi+0x28]` へ続く。

**クロック前進コード `FUN_004029E0`（`0x4029E0`-`0x402B60`）**:
- `fld [esi+0x14][+0x24] → fmul [esp+0x14](dt) → fdiv qword [0xa2f938] → fadd [ecx+0x24]`（`[ecx+0x24]` に加算。`0xa2f938` = f64 除数）。
- 次に `fld [0xa2f930]`（= f32 24.0）と `fcom`（`test ah,0x41; jne` で 24 未満/超の分岐）。
- `call 0x9828c0`（ftol）→ `movsx edx,al; call 0x47d2b0`。
- `fsub qword [0xa2f920]`。
- `mov ecx,[0xb333c4]`（Player）; `call 0x5e04c0`（Player メソッド判定）→ 真なら `add dword [eax+0x6b0], 1`（**Player+0x6B0 インクリメント = 時間経過カウンタ候補**）。

文字列: `00A69AB4 = 'Data\Menus\sleep_wait_menu.xml'` / `00A6D800 = '%s %d:%02d %s'`（時刻表示書式）/ `00A6CD04 = 'am'` / `00A6CD08 = 'pm'`。
定数: `0xa2f930` = f32 24.0 / `0xa2f920` = f64 0.0 / `0xa379b4` = f32 2.0。

月日数表（`0x00B06700 + 0x10`）の使い方とオートセーブ発行タイミングの厳密化は `s50_slp_b12_step2..5.txt` にデータあり（本節では時間前進と Player+0x6B0 までを確定）。

### §50.10 VideoDisplayMenu（C6）

- 対象 XML: `menus\options\video_display_menu.xml`。2 行目 `<menu name="VideoDisplayMenu">`、`<class> &VideoDisplayMenu;`。
- 主要 widget: `video_display_background`(24 行) / `video_display_text`(34 行) / `video_display_return_button`(158 行)。
- include / テンプレート合成の有無と主要 widget id 一覧は未確定（全体未読）。

### §50.11 移植側への留意（重要）

**XML 式評価モデルの相違**: 移植側 `app\src\main\cpp\ui\menu_xml_interpreter.cpp`（252-254 行）は **skipNext モデル**（gate が次演算子をスキップ）を採用している。エンジンは累算器モデル（§50.7）。

- 例: `10<onlyif>&false;</onlyif><add>5</add>` → **エンジン 5** / 移植 10。
- `marker.x` は移植モデルだと 162 / 127 となり、エンジン正値 127 / 35 と不一致。
- 対応: `menu_xml_interpreter.cpp` の gate 評価を「直前累算値に作用」へ変更し、`tests\menu_xml_tests.cpp`（310-331、1199-1208 行）の期待値をエンジン挙動に合わせ直す必要がある。

**その他の移植差分**:
- 難易度式は §50.1 の修正式へ差替え（`settings_manager.cpp:7-13` → `player.cpp:52-55`）。与ダメ側 ×1/f は未実装。
- 入力抑制は `0xb333b8`（SetSceneIsComplex）と `0xb3a6d4`（破棄中）の 2 ラッチを分離して扱う。
- 入力モードレコードは stride 24 byte で実装する。

---

## §51 XML 式評価器（menus\*.xml）完全仕様

対象: `Oblivion.exe` 内の menu XML 式評価器。§50.7 で「移植側 `menu_xml_interpreter.cpp` の skipNext モデルは誤り」と判定した根拠を、実命令レベルで確定した。評価器は 1 関数ではなく **再帰ドライバ + 26 分岐 switch** の 2 層構造である。

### §51.1 演算子トークン ID → 名前 完全対応表（確定）

演算子名の文字列プールは `.rdata` の `0xA6A3xx`〜`0xA6A6F8` にあり、登録は VA `0x58A720`〜`0x58A8FC` で `push <token32>; push <name_va>; mov ecx,esi; call 0x58A0A0` を繰り返す。生バイトのパターン走査（`68 <token32> 68 <name32>`）で 28 エントリを確定した。

| 登録 VA | token | 名前 | 備考 |
|---|---|---|---|
| 0x58A720 | 0x7E4 | abs | |
| 0x58A731 | 0x7D2 | add | |
| 0x58A742 | 0x7DF | and | |
| 0x58A753 | 0x7E9 | ceil | |
| 0x58A764 | 0x7D1 | copy | 値ソース |
| 0x58A775 | 0x7D5 | div | |
| 0x58A786 | 0x7DA | eq | |
| 0x58A797 | 0x7E3 | floor | |
| 0x58A7A8 | 0x7D8 | gt | |
| 0x58A7B9 | 0x7D9 | gte | |
| 0x58A7CA | 0x7E8 | log | |
| 0x58A7DB | 0x7E7 | ln | |
| 0x58A7EC | 0x7DC | lt | |
| 0x58A7FD | 0x7DB | lte | |
| 0x58A80E | 0x7DE | max | |
| 0x58A81F | 0x7DD | min | |
| 0x58A830 | 0x7E2 | mod | |
| 0x58A841 | 0x7D4 | mul | |
| 0x58A852 | 0x7D4 | mult | mul の別名（同一 token） |
| 0x58A863 | 0x7E1 | neq | |
| 0x58A874 | 0x7EA | not | |
| 0x58A885 | 0x7E5 | onlyif | ゲート |
| 0x58A896 | 0x7E6 | onlyifnot | ゲート |
| 0x58A8A7 | 0x7E0 | or | |
| 0x58A8B8 | 0x7D6 | rand | |
| 0x58A8DA | 0x7D3 | sub | |
| 0x58A8EB | 0x7E3 | trunc | floor の別名（同一 token） |
| 0x58A8FC | 0x7D7 | user | 値ソース |

- 旧来「`0x668F60`〜`0x669E80` が演算子プール」は誤り。真の位置は `.rdata` `0xA6A3xx`〜`0xA6A6F8`（**§51.1 のみで確定**）。
- token `0x7D1`(copy) と `0x7D7`(user) は switch の範囲外（エラーパス共用）＝ **値ソース扱い**で、算術 switch には入らない。

### §51.2 ディスパッチ（jump table 0x58C998）

```
0058C411  lea  eax,[ecx-0x7D2]
0058C417  cmp  eax,0x19          ; 25 → 0x7D2..0x7EB の 26 種
0058C41A  ja   0x58C813          ; 範囲外 = "end-of-tag marker '>'" エラー
0058C420  jmp  dword ptr [eax*4+0x58C998]
```
`ecx` = 演算子トークン ID。jump table `0x58C998`（26 エントリ、4 byte LE、raw offset `0x18BD98`）:

| token | 名前 | 遷移先 |
|---|---|---|
| 0x7D2 | add | 0x58C427 |
| 0x7D3 | sub | 0x58C438 |
| 0x7D4 | mul/mult | 0x58C449 |
| 0x7D5 | div | 0x58C45A |
| 0x7D6 | rand | 0x58C478 |
| 0x7D7 | user | 0x58C813（エラー共用） |
| 0x7D8 | gt | 0x58C4DD |
| 0x7D9 | gte | 0x58C50B |
| 0x7DA | eq | 0x58C539 |
| 0x7DB | lte | 0x58C567 |
| 0x7DC | lt | 0x58C595 |
| 0x7DD | min | 0x58C5C3 |
| 0x7DE | max | 0x58C5EB |
| 0x7DF | and | 0x58C613 |
| 0x7E0 | or | 0x58C651 |
| 0x7E1 | neq | 0x58C68F |
| 0x7E2 | mod | 0x58C6BD |
| 0x7E3 | floor/trunc | 0x58C720 |
| 0x7E4 | abs | 0x58C76A |
| 0x7E5 | onlyif | 0x58C798 |
| 0x7E6 | onlyifnot | 0x58C7B6 |
| 0x7E7 | ln | 0x58C7D5 |
| 0x7E8 | log | 0x58C7F4 |
| 0x7E9 | ceil | 0x58C745 |
| 0x7EA | not | 0x58C4B5 |
| 0x7EB | （無名） | 0x58C827（no-op） |

### §51.3 ノードレイアウトと累算器モデル（確定）

評価器のノード構造（`esi` = ノード）:

| off | 型 | 意味 |
|---|---|---|
| +0x04 | f32 | **累算器 acc**（`ebx = &node+4` が acc ポインタ） |
| +0x08 | f32 | 第1オペランド値（`[esp+0x1C]`） |
| +0x0C | i32 | トークン ID（`[node+0xC]` = `ebp`） |
| +0x10 | ptr | 子ノードリンク（`[[node+0x10]+4]` が先頭） |
| +0x14 | ptr | 次兄弟リンク |
| +0x18 | u16 | trait ID（`movzx eax,word[esi+0x18]`） |

- 演算はすべて **`acc`（=`[ebx]`）に in-place で書く** 累算器モデル。
- 子ノードを持つ場合、評価器は子を `call 0x58BEE0`（自己再帰）で先に評価する。
- **演算の多くは先頭で `fstp st(1); fstp st(0)`（x87 スタック掃除）を行う。**

### §51.4 全 26 ケースの実命令と意味（確定）

```
add    0x58C427  fld [esp+0x1C]; fadd [ebx]; fstp [ebx]                 acc = acc + op1
sub    0x58C438  fld [ebx]; fsub [esp+0x1C]; fstp [ebx]                acc = acc - op1
mul    0x58C449  fld [esp+0x1C]; fmul [ebx]; fstp [ebx]                acc = acc * op1
div    0x58C45A  0除算ガード付き                                        acc = acc / op1
rand   0x58C478  1.0 + floor(rand/32767*max)                           32767.0=0xA3D5A8, 1.0=0xA2F928
gt     0x58C4DD  fld [ebx]; fld [esp+0x1C]; fcompp; test ah,5; jnp      成立 1.0 / 不成立 2.0 → [ebx]
gte    0x58C50B  test ah,0x41; jnp                                      1.0 / 2.0
eq     0x58C539  fucompp; test ah,0x44; jnp                            1.0 / 2.0
lte    0x58C567  test ah,1; je                                         1.0 / 2.0
lt     0x58C595  test ah,0x41; je                                      1.0 / 2.0
min    0x58C5C3  小さい方                                               acc = min(acc, op1)
max    0x58C5EB  大きい方                                               acc = max(acc, op1)
and    0x58C613  両方非ゼロで 1.0、そうでなければ 2.0                     acc = (acc && op1) ? 1.0 : 2.0
or     0x58C651  両方ゼロで 1.0、そうでなければ 2.0                      acc = (acc || op1) ? 1.0 : 2.0（実装は反転）
neq    0x58C68F  fucompp; test ah,0x44; jp                              acc != op1 で 1.0
mod    0x58C6BD  abs 併用                                               acc = (abs(acc/op)-floor)*(op) + acc 相当
floor  0x58C720  fld [esp+0x20]; fadd [ebx]; fstp [esp]; call 0x404F70  acc = floor(acc + op2)
ceil   0x58C745  fld [esp+0x20]; fadd [ebx]; fstp [esp]; call 0x484370  acc = ceil(acc + op2)
abs    0x58C76A  fcomp [ebx]; ...; fld [esp+0x1C]; fadd [ebx]; fabs   acc = abs(acc + op1)
onlyif 0x58C798  x87 unordered 判定で acc 維持か 0 を選択（後述）
onlyifnot 0x58C7B6  同構造、センチネル 1.0
ln     0x58C7D5  fld [ebx]; ...; call 0x986B80                        acc = ln(acc)
log    0x58C7F4  fld [ebx]; ...; call 0x986CD0                        acc = log(acc)
not    0x58C4B5  mov [esp+0x14],1; fcomp [esp+0x1C]; test ah,0x44; jnp  op1 との比較で 1.0 / 2.0
0x7EB  0x58C827  fstp st(1); fstp st(0)                               no-op
```

- 補助関数: `0x9828C0` / `0x982BFA` / `0x986B80`(ln) / `0x986CD0`(log) / `0x404F70`(floor/trunc) / `0x484370`(ceil) / `0x47DF80`(rand)。
- 文字列: `0xA6AB7C` = `"end-of-tag marker '>'"`。
- 定数: `0xA379B4` = f32 2.0、`0xA2F948` = f32 1.0、`0xA3D5A8` = f32 32767.0、`0xA2F928` = f64 1.0。
- **比較系（gt/gte/eq/lte/lt/neq/and/or/not）は結果を `acc` に 1.0（真）/ 2.0（偽）で書き戻す。** `and`/`or` は実装が反転している点に注意（上表参照）。

### §51.5 ゲート演算子 onlyif / onlyifnot（実命令）

```
onlyif    0x58C798  fcomp [esp+0x1C]
                    fnstsw ax
                    test ah,0x44
                    jp   0x58C7A7
                    fstp st(0)
                    fld  [ebx]
           0x58C7A7 fstp [esp+0x14]        ; 結果 = acc または 0
onlyifnot 0x58C7B6  fld1                        ; ST0 = 1.0
                    fcomp [esp+0x1C]
                    test ah,0x44
                    jp   0x58C7C9
                    fstp st(0)
                    fld  [ebx]
           0x58C7C9 fstp [esp+0x14]
```

- 両者とも「**条件オペランド（`[esp+0x1C]` = node+0x08）とセンチネル定数を x87 で比較し、`unordered`（PF=1）でなければ `acc` を、unordered なら 0.0 を採用する**」構造。
- ループ先頭で `fldz` / `fld [0xA379B4=2.0]` を積むため、この分岐は「センチネルとの ordered 比較」を判定している。
- **移植側の「ゲートは直前の累算値 acc に作用する」というモデルはノード構造から見て正しい。** すなわち:
  - `onlyif` は条件が真（=維持）なら `acc` をそのまま、偽なら `acc = 0`。
  - `onlyifnot` は条件が偽（=維持）なら `acc` をそのまま、真なら `acc = 0`。
- 未確定事項（正直に明記）: **条件の真偽を 0.0 / 2.0 のどちらのエンコーディングで保持するかは、値ソース（`&true;` / `&false;` / trait 取得）がどこで 0.0 / NaN / 2.0 を書くかに依存し、本節では実命令から確定できなかった。** main は「真=維持, 偽=ゼロ」の近似で実装し、`&false;` を 0.0 として扱う場合は onlyif が常に維持側になる点に注意（§51.6 のテスト期待値と整合させること）。

### §51.6 評価器ドライバ関数 0x58BEE0

- プロローグ `0x58BEE0`: `push -1; push 0x9BF8CC; mov eax,fs:[0]; ...; sub esp,0x14C`（SEH 付き、スタック 0x14C）。`0x58BF1B` `mov esi,ecx`（`esi` = ノード）。
- ループ先頭で `fldz`（f64 0.0）/ `fld [0xA379B4=2.0]` を積み、`fld [edx+8]; fstp [esp+0x1C]` でオペランドをロード。
- `0x58C002` `cmp ebp,0xF` / `0x58C047` `cmp ebp,0xA` — token `0x0F` / `0x0A` は演算子 switch の手前で個別処理される（構造トークン）。
- トークン範囲判定 `0x58C063` `movzx eax,word[esi+0x18]; cmp ax,0x2710; jb 0x58C168` — trait ID `0x2710` 以上は別処理。
- 文字列処理: `call 0x589080` / `call 0x4028D0` / `call 0x981630`（バッファ操作）。
- `callers(0x58BEE0)` = 8 件: `0x58BECA`（自己再帰 = サブ式評価）/ `0x58CA40` / `0x58CB48` / `0x58CBCF` / `0x58CC35` / `0x58CC4A` / `0x58CD15` / `0x58CFC2`。
- 関連: `0x58BAD0`（優先度/循環チェック、`0x58BF62` から呼出）、`0x5889F0`、`0x5896F0`、`0x58BE39` 近辺に `cmp eax,0x387` の型チェック。

### §51.7 main 追加依頼 1: fDifficultyDamageMultiplier の実効値

- EXE 静的既定値: `0xB37B88` = f32 10.0（loader スタブ `0x9ED790`、参照 `0x5E25B6` / `0xA1FE31`）。
- `find_dword(0xB37B88)` = `0x5E25B6` / `0x9ED790` / `0xA1FE31`。難易度関数 `FUN_005E2560` は `0x5E25B6` でこの GMST を読む。
- **Oblivion.esm 側で上書きされる**: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Data\Oblivion.esm` 内に同 GMST の再設定レコードが存在し、実効値は **5.0**（§50.1 で確認済み）。
- **Android 移植向け確定値:**
  - Oblivion.esm を必ずロードする前提（本体がそうである）ため、**実効値 5.0 を採用**する。
  - overlay の有無で分岐する実装は不要。GMST ローダが ESM 値で上書きする挙動を再現するなら 5.0 が既定の最終値。
  - 修正式: `const float v = (difficulty - 50.0f) / 50.0f; if (v > 0) return 1.0f + 5.0f * v; if (v < 0) return 1.0f / (1.0f - 5.0f * v); return 1.0f;`（`5.0f` は `fDifficultyDamageMultiplier * fDifficultyMaxValue` 相当。EXE 既定 10.0 を用いる場合のみ倍率が 10 になる）。

### §51.8 main 追加依頼 3: menu_xml_tests.cpp の正期待値

対象: `app\src\main\cpp\tests\menu_xml_tests.cpp`（全 1279 行）。

累算器モデル（§51.3〜§51.5）に基づく正期待値:

| 行 | テスト式 | 移植側旧期待 | 正期待（エンジン実式） |
|---|---|---|---|
| 325-326 | `10<onlyif>&false;</onlyif><add> 5 </add>` | 5.0 | **5.0** |
| 328-329 | `10<onlyif>&true;</onlyif><add> 5 </add>` | 15.0 | **15.0** |
| 331-332 | `10<onlyifnot>&true;</onlyifnot><add> 5 </add>` | 5.0 | **5.0** |
| 335-337 | `<copy>127</copy><onlyif>&true;</onlyif><add><copy>35</copy><onlyifnot>&true;</onlyifnot></add>` | 127.0 | **127.0** |
| 338-340 | `<copy>127</copy><onlyif>&false;</onlyif><add><copy>35</copy><onlyifnot>&false;</onlyifnot></add>` | 35.0 | **35.0** |
| 1203-1210 | `"10<onlyif>&xbox;</onlyif><add> 5 </add>"`（touch 時） | 5.0 | **5.0** |

- これらの期待値は **「ゲートは acc に作用する」モデル** と整合する。旧 skipNext モデル（後続演算子を読み飛ばす）とは結果が一致しない式を選んで検証する必要があるが、上記 6 例はいずれも acc ゲートモデルでも同じ数値になる。
- **追加検証推奨**: skipNext と acc ゲートで結果が分岐する式、例:
  - `"<copy>10</copy><onlyif>&false;</onlyif><mul> 3 </mul>"` → acc ゲートでは `(10→0)*3 = 0.0`、skipNext では `mul` 自体を飛ばして `10.0`。**この差が本質的な判別式。**
  - `"<copy>10</copy><onlyif>&false;</onlyif><add> 5 </add><mul> 2 </mul>"` → acc ゲートでは `(0+5)*2 = 10.0`。
- 注意: `&true;` / `&false;` の真偽エンコーディングが未確定（§51.5 冒頭）のため、テストでは `&true;` を「維持」、`&false;` を「ゼロ化」として扱う移植実装に合わせて期待値を固定するのが安全。

### §51.9 コンソールコマンド表（再掲・確定）

レコード配列基底 `0xB0BBD0` 付近、**stride 0x28（40 byte）**:

| off | 内容 |
|---|---|
| +0x00 | id (int) |
| +0x04 | 説明文字列 VA |
| +0x10 | handler 関数 VA |
| +0x14 | 既定 `0x004FDE30` |
| +0x20 | CanonicalName |
| +0x24 | 省略名 |

flags: `0x0`=引数なし / `0x10000`=float or 単一引数 / `0x20000`=2 数値 / `0x30000`=3 数値（RGB 等）。
確認済み id: `0x11F`=CalcPathToPoint / `0x121`=SetFog / `0x122`=SetClipDist / `0x123`=ToggleShadowVolumes / `0x12D`=BetaComment / `0x12E`=ToggleCellNode / `0x12F`=Trees / `0x130`=FOV(0x511720) / `0x131`=Verbose(0x507930) / `0x132`=ToggleGodMode(0x500D10) / `0x133`=RefreshShaders(0x50AA20) / `0x134`=ToggleScripts(0x500D50) / `0x135`=SexChange(0x515920) / `0x136`=ToggleConversations(0x507BA0) / `0x137`=ToggleFullHelp(0x500E00) / `0x138`=ShowQuestLog / `0x139`=ShowFullQuestLog / `0x13B`=CenterOnWorld / `0x13C`=ToggleGrass / `0x146`=HairTint / `0x147`=SaveGame / `0x148`=LoadGame / `0x152`=ShowRenderPasses。

### §51.10 God Mode フラグ 0xB3BB06（確定）

- `0xB3BB06` = God Mode フラグ（byte）。setter `0x65D810`: `mov al,[esp+4]; mov byte[0xB3BB06],al; ret`。getter `0x65D820`。
- `callers(0x65D810)` = 2 件（`0x444853` / `0x500D1B`）、`callers(0x65D820)` = 8 件。
- `ToggleGodMode` handler `0x500D10` = `call 0x65D820; test al,al; sete al; ... "enabled." / "disabled."`。
- ダメージ無効化ガード: `0x65DAF5` / `0x65E300` / `0x65E3C0` / `0x65E530` / `0x65F75C` / `0x661083` / `0x662590`。
- プレイヤー被ダメ経路のガード: `0x65FF10` = `cmp byte[0xB3BB06],0; je 0x65FF1E`（God Mode ON ならダメージ無効）。OFF なら `0x65FF30` = `call 0x5F3870; ret 0xC`。

### §51.11 ヒット受信経路と HP 書込（確定）

- Actor 系メイン vtable スロット:
  - `+0x398` = `0x5EE760`（魔法/近接ヒット受信）。魔法側 `FUN_00699900`→`0x699BCA`、近接側 `FUN_005FEBF0`→`0x5FFF97`。
  - `+0x3A8` = ダメージ適用スタブ（`0x69D990` = `xor al,al; ret`（4 byte 空スタブ）は **別スロット**。`+0x3A8` の実体は `0x6AF880` が有力）。
  - `+0x3AC` = `FUN_005FEBF0`（メイン被弾処理）。実装 4 vtable: `0xA6E074` / `0xA6FC9C` / `0xA710F4` / `0xA73A0C`。
- `0x005FE380`（`+0x3A8` ディスパッチ周辺）: `vt+0x198`→`0x41DF00`→`vt+0x170`→`byte[+4]==0x24`→`vt+0x388`→`jmp [edx+0x3A8]`。
- HP 書込ヘルパ `0x00488830`: callers = 3 件（`0x0048F404` / `0x005D1F6E` / `0x005F39BE`）。
- AV current 取得 `0x00484850`: callers = 24 件（`0x5F3933` / `0x5F3973` を含む）。
- `0x69D990` の callers = 3 件（`0x00500C04` / `0x006979DE` / `0x00697FB1`）。
- Player 死亡ハンドラ候補 `0x660CC0`。Actor vtable `0xA73A0C`: slot `0xA73AB0`/`0xB4`/`0xB8` に `0x0069D990` が 3 連登録。`0xA73CDC`=`0x00666820`、`0xA73CE4`=`0x0068F970`、`0xA73CF0`=`0x005F43E0`、`0xA73CF8`=`0x00666A70`。
- プレイヤー被ダメ経路: `FUN_005F6540` の `0x5F65DD`: `ecx=[ebp+0x58]; edx=[eax+0x3AC]; push 0; push ebp; call edx`（= `FUN_005FEBF0` 呼出）。`0x5F65D6` `add dword[0xB333C0],1`。`callers(0x005F6540)` = 12 件。
- **移植指針**: エンジン経路（AI 攻撃解決 → `vt+0x3AC` = `FUN_005FEBF0` → `vt+0xA8` 適用スタブ）を再現し、**その適用スタブから `Player::takeDamage` を呼ぶ**のが忠実。`Player::takeDamage` の直接呼出元がゼロなのはこのため。

### §51.12 アーマー習熟倍率の適用対象（§45 (a) の裏付け）

- `FUN_005F3870` の tail `0x5F392F` 以降で、習熟倍率（Novice 1.5 / Journeyman 0.5）が掛かった値は **HP 書込ヘルパ `0x00488830` に渡る**（`0x005F39BE` が `callers(0x00488830)` に含まれる）。
- 併せて `0x5F3933` / `0x5F3973` が `0x00484850`（AV current 取得）を呼ぶ。
- **結論: §45 の (a)（装着者への実 HP ダメージ）が正しい。** (b)（コンディション減少）ではない。
- 軽装 perk 18 / 重装 perk 27、`rank >= 2` = Journeyman(0.5) / `rank == 0` = Novice(1.5)。

### §51.13 難易度ダメージ倍率（再確定）

- 難易度 `d ∈ [-1.0, +1.0]`（既定 0.0）。`M = fDifficultyDamageMultiplier`（EXE 既定 10.0f、ESM overlay で実効 5.0）。
- `x = d * M`。
  - 被ダメ倍率: `f = (d > 0) ? x + 1.0 : (d < 0) ? 1.0 / |x - 1.0| : 1.0`
  - 与ダメ倍率 = `1.0 / f`
- 実バイト: `0x5E25B2` `test bl,bl; je 0x5E25F5`。署名 `float FUN_005e2560(float base, Actor* p)`、`ecx = this`、`ret 8`（`0x5E25D8`）。呼出元 3 件: `0x5E5903` / `0x69A028` / `0x6A8755`。
- `[Player+0x734]` 書込元 2 箇所: `0x5A38D4`（スライダー）/ `0x66AF7A`。
- GMST 4 件: `fDifficultyMinValue 0xB37B70 = -1.0` / `MaxValue 0xB37B78 = 1.0` / `DefaultValue 0xB37B80 = 0.0` / `fDifficultyDamageMultiplier 0xB37B88 = 10.0`（ESM overlay で 5.0）。
- `find_dword(0xB37B80 fDifficultyDefaultValue)` = `0x5A3A3B` / `0x9ED757` / `0xA1FE21`。

### §51.14 残件（次節以降）

- actor `vt+0xA8` の実体（`0x6AF880` の本体検証）— 最優先。
- `FUN_005FEBF0` 本体後半の完全式（アーマー軽減 / スタッガー / 1発上限 / 武器負荷）。
- 疲労 AV `0x0A` の戦闘寄与（攻撃力 / 呪文コスト / 移動速度）。
- 魔法経路 `vt+0x398` の詳細。
- GMST 名未確定分の一覧化。
- ContainerMenu cmd `0x33`(51) の特定。
- C1〜C4 audio の builder/commit 飽和矛盾。
- SleepWaitMenu 月日数表（`0xB06700+0x10`）の使い方。
- `onlyif` / `onlyifnot` の真偽エンコーディング（`&true;` / `&false;` がどの値で表現されるか）。

---

## §52 XML 式評価器 累算器モデル完全仕様（main 追加依頼 2 への回答）

対象: `0x58bee0`（evaluator ドライバ）＋ `0x58C420`（switch 26 ケース）。
ソース: Steam 版 Oblivion.exe（ImageBase 0x400000、md5 CDD2F0C5EFF198D4F26B7B5B54CE4930）実命令。

### §52.1 ゲートとして作用する演算子は onlyif / onlyifnot のみ

トークン ID と名前の完全対応（再掲、28 エントリ）:
`0x7d2 add / 0x7d3 sub / 0x7d4 mul(mult) / 0x7d5 div / 0x7d6 rand / 0x7d7 user / 0x7d8 gt / 0x7d9 gte / 0x7da eq / 0x7db lte / 0x7dc lt / 0x7dd min / 0x7de max / 0x7df and / 0x7e0 or / 0x7e1 neq / 0x7e2 mod / 0x7e3 floor(trunc) / 0x7e4 abs / 0x7e5 onlyif / 0x7e6 onlyifnot / 0x7e7 ln / 0x7e8 log / 0x7e9 ceil / 0x7ea not / 0x58c827(0x7eb) no-op / 0x7d1 copy`

`<and>` / `<or>` / `<not>` / 比較演算子はゲートではなく通常の値生成ノードである。`and` / `or` / `not` の結果は 1.0 または 2.0 のブール値として acc に作用するだけで、acc の維持・上書きは行わない。ゲート（acc を条件で上書きする）は `onlyif` と `onlyifnot` の 2 種のみ。

### §52.2 onlyif / onlyifnot の実命令（従来報告を訂正）

onlyif（トークン 0x7e5、VA 0x58C798）:
```
0058C798  fcomp dword ptr [esp+0x1c]     ; op1 と比較
0058C79C  fnstsw ax
0058C79E  test ah, 0x44
0058C7A1  jp 0x58c7a7                    ; unordered(op1=NaN) -> 2.0 保持
0058C7A3  fstp st(0)                     ; 非NaN: 2.0 破棄
0058C7A5  fld dword ptr [ebx]            ; st0 = acc
0058C7A7  fstp dword ptr [esp+0x14]
0058C7AB  fld dword ptr [esp+0x14]
0058C7AF  fstp dword ptr [ebx]           ; acc = st0
```
onlyifnot（トークン 0x7e6、VA 0x58C7B6）:
```
0058C7B6  fstp st(0)
0058C7B8  fld1                            ; st0 = 1.0
0058C7BA  fcomp dword ptr [esp+0x1c]
0058C7BE  fnstsw ax
0058C7C0  test ah, 0x44
0058C7C3  jp 0x58c7c9                    ; unordered(op1=NaN) -> 1.0 保持
0058C7C5  fstp st(0)                     ; 非NaN: 1.0 破棄
0058C7C7  fld dword ptr [ebx]            ; st0 = acc
0058C7C9  fstp dword ptr [esp+0x14]
0058C7CD  fld dword ptr [esp+0x14]
0058C7D1  fstp dword ptr [ebx]
```
確定セマンティクス（op1 が「条件の値」）:

| 演算子 | op1 が非NaN | op1 が NaN |
|---|---|---|
| onlyif | acc 維持 | acc = 2.0 で上書き |
| onlyifnot | acc 維持 | acc = 1.0 で上書き |

判定は `fcomp` 後の `test ah,0x44; jp`（unordered = オペランドのいずれかが NaN）。**従来報告の「NaN -> acc = 0」は誤り。** 上書き値は FP スタックに先詰めされた定数（onlyif = `0xa379b4` の 2.0、onlyifnot = `fld1` の 1.0）であり、0 ではない。

### §52.3 実データによる裏付け（container_menu.xml）

`container_menu.xml` 2522 行付近の x 座標式:
```
<x>
  <add src="screen()" trait="cropx"/>
  <max src="screen()" trait="cropx"/>
  <sub> 65 </sub>
  <max src="screen()" trait="cropx"/>
  <max>
    <copy> 40 </copy>
    <onlyifnot> &xbox; </onlyifnot>
  </max>
</x>
```
この部分式 `<max><copy>40</copy><onlyifnot>&xbox;</onlyifnot></max>` は、xbox 有効時のみ onlyifnot が acc を 1.0 に落とし、無効時は 40 を維持する。すなわち「タッチ端末では 40px の余白を確保、コンソールでは余白なし」という意図であり、§52.2 の「非NaN -> acc 維持」と一致する。`onlyifnot` を「条件が真なら値を 0 にする」と解釈するとこの式は両分岐で同じ値となり意図を説明できない。

### §52.4 算術演算子の評価順と acc への作用（実命令）

```
add  0x58C427: fld[esp+0x1c](op1); fadd[ebx](acc); fstp[ebx]  => acc = op1 + acc
sub  0x58C438: fld[ebx]; fsub[esp+0x1c]; fstp[ebx]           => acc = acc - op1
mul  0x58C449: fld[esp+0x1c]; fmul[ebx]; fstp[ebx]           => acc = op1 * acc
div  0x58C45A: fld[esp+0x1c]; fucom st(1); fnstsw ax;
               test ah,0x44; jnp 0x58c829                       ; op1 == 0 なら acc 維持
               fdivr[ebx]; fstp[ebx]                           => acc = acc / op1
```
- レイアウト: `node+0x04 = acc`、`node+0x08 = op1`、`node+0x0C = token`、`node+0x10 = 子`、`node+0x14 = 兄弟`、`node+0x18 = word（trait ID / 値ソース索引）`。`[ebx] = acc`、`[esp+0x1c] = op1`、`[esp+0x20] = op2`。
- 評価は「直前の累算値」への逐次適用。複数の値を積む（`<copy>` を複数並べる等）場合も acc は 1 本の float であり、子ノード評価結果が op1 として順に畳み込まれる。

### §52.5 値ソースの評価タイミング

- ソース経路は `0x58C063` から。`movzx eax,word[esi+0x18]; cmp ax,0x2710; jb 0x58C168`。
- `0x2710` 未満: trait 名ソース（`src="screen()"/"me()"/"parent()"/"player()"` など）。既定定数は `fld[0xa379b4=2.0]; fldz`。
- `0x2710` 以上: `&true;`/`&false;`/`&generic;` 系。索引 -> 名前（`0x589080`）-> `snprintf`（`0x981630`）で末尾 `_` を切出 -> `0x983479`（名 -> index）-> `ebp=[esp+0x4c]` -> `fild` で float 化。比較既定定数 2.0。
- ブール定数の実体: `&true; = 0xa6aad0`（値 2）、`&false; = 0xa6aad8`（値 1）、`&generic; = 0xa6aae0`（値 -1）。
- `user` トークン（0x7d7）は `0x58C055 call 0x5896f0` のサブヘルパ、`copy`（0x7d1）は `0x58C038 call 0x5889f0` のサブヘルパ。
- dispatch 前置（`0x58C33E`）: `cmp ecx,0x7d1; jg 0x58C411`。`0x7d1` 以下は copy / 0 / 0x23 / 0x65 を個別判定、それ以外はエラー。`0x7d2` 以上は `lea eax,[ecx-0x7d2]; cmp eax,0x19; ja 0x58C813`（範囲外は "end-of-tag marker '>'" エラー）で jump table `0x58C998` へ。
- `0x7d7 user` は jump table 上 `0x58C813`（エラー）に落ちる。user は前置部で特別処理される。

### §52.6 真偽エンコーディング対照表（移植必須）

| 演算子 | 成立 / 非NaN | 不成立 / NaN |
|---|---|---|
| gt / gte / eq / neq / lt / lte | 1.0 | 2.0 |
| not | 非NaN -> 1.0 | NaN -> 2.0 |
| and | 両方非NaN -> 2.0 | いずれか NaN -> 1.0 |
| or | いずれか非NaN -> 2.0 | 両方 NaN -> 1.0 |
| onlyif | op1 非NaN -> acc 維持 | op1 NaN -> acc = 2.0 |
| onlyifnot | op1 非NaN -> acc 維持 | op1 NaN -> acc = 1.0 |

注意: 比較演算子は「成立 = 1.0」、`and` / `or` は「成立 = 2.0」と向きが逆転する。移植式評価器はこの非対称性を厳密に再現する必要がある。

### §52.7 menu_xml_tests.cpp の期待値（main 追加依頼 3 への回答）

エンジン実式（§52.2 / §52.4）に基づく再計算。`<add>` は `acc = op1 + acc` であり「op1 で置換」ではない点が重要。

| 式（310-341 行） | 移植側期待 | エンジン式に基づく正値 | 差分理由 |
|---|---|---|---|
| `10<onlyif>&false;</onlyif><add>5</add>` | 5.0 | 7.0 | onlyif false は acc=2.0 上書き。2.0+5=7.0 |
| `10<onlyif>&true;</onlyif><add>5</add>` | 15.0 | 15.0 | onlyif true は acc 維持。10+5=15.0 |
| `10<onlyifnot>&true;</onlyifnot><add>5</add>` | 5.0 | 6.0 | onlyifnot true は acc=1.0 上書き。1.0+5=6.0 |
| `<copy>127</copy><onlyif>&true;</onlyif><add><copy>35</copy><onlyifnot>&true;</onlyifnot></add>` | 127.0 | 128.0 | 内側 = 1.0（onlyifnot true 上書き）、127+1=128.0 |
| `<copy>127</copy><onlyif>&false;</onlyif><add><copy>35</copy><onlyifnot>&false;</onlyifnot></add>` | 35.0 | 37.0 | 外側 = 2.0、内側 = 35（維持）、2.0+35=37.0 |

`xbox` デバイストークン系（1180-1225 行）:
- `10<onlyif>&xbox;</onlyif><add>5</add>` は、`&xbox;` が NaN を返す条件下でのみ acc=2.0 上書きとなる。移植側期待 5.0（touch）/ 15.0（console）は、touch 時に onlyif が acc を 0 にする前提のため誤り。正値は `&xbox;` の NaN / 非NaN 挙動を確定したうえで §52.2 の表から算出する必要がある（`&xbox;` は `0x2710` 以上のブール系経路を通り、非NaN = 2.0 上書き側か acc 維持側かで 7.0 / 15.0 に分岐）。
- `<and>&xbox;</and>` / `<not>&xbox;</not>` は §52.6 の対照表に従う。

**指摘**: これら 5（＋デバイストークン系）の合成テストは「条件で値を選択する（zeroes / keeps）」モデルを前提にしており、エンジンの sentinel 上書きモデルと乖離する。「条件成立なら値 A、不成立なら値 B」を検証したいのであれば、`container_menu.xml` の `<max><copy>40</copy><onlyifnot>&xbox;</onlyifnot></max>` 形式（実在パターン）へテストを置換することを推奨する。合成式の期待値だけを正値へ書き換えても、テストの意図（条件分岐）は依然としてエンジン挙動を検証しない。

### §52.8 Android 移植向け確定値

- ゲート演算子は `onlyif`（op1 NaN -> acc=2.0）と `onlyifnot`（op1 NaN -> acc=1.0）のみ。非NaN は acc 維持。0 上書きは存在しない。
- `and`/`or`/`not`/比較はゲートではなく値生成ノード。比較は成立 1.0、`and`/`or` は成立 2.0（逆転に注意）。
- `add = op1+acc`、`sub = acc-op1`、`mul = op1*acc`、`div = acc/op1`（op1==0 は acc 維持）。
- `menu_xml_interpreter.cpp` の `skipNext` モデル（252-254 行）は廃止し、acc 1 本への逐次適用モデルへ書き換える。
- ブール定数: `&true;`=2、`&false;`=1、`&generic;`=-1。
- `menu_xml_tests.cpp` の合成 onlyif テスト 5 件は期待値を上表の正値へ修正、または実在パターンへ置換する。

### §52.9 移植側の検証（出荷メニュー XML による反証）— main 追記

§52.2 の上書き値と §52.5 / §52.6 のエンコーディングを、出荷済みメニュー XML 89 ファイル
（`Data\Menus\**\*.xml`、ローカル展開先 `tmp\bsa_misc_full\menus`）の実データで検証しました。
結論として **§52.2 の「onlyif は acc を 2.0 で上書き」は成立しない**と判断し、移植側は §50.7 準拠
（ゲート失敗時 acc = 0）を維持します。根拠を以下に示します。

#### (a) §52.2 の実命令解釈の誤り

§52.2 の onlyif 命令列では `2.0` は `0058C798 fcomp dword ptr [esp+0x1c]` の**前に**積まれ、
`fcomp` が比較と同時にそれを POP します。したがって `jp 0x58c7a7` 側で
`fstp dword ptr [esp+0x14]` が保存するのは、比較で消費されずに残った値（§51.6 のループ先頭が
積む `fldz` の 0.0）です。すなわち **onlyif の上書き値は 0.0** であり、`acc = 2.0` ではありません。
これは §51.5 の記述（「onlyif は条件が真なら acc 維持、偽なら acc = 0」）と整合します。
onlyifnot 側も `0058C7B6 fstp st(0)` で残値を捨ててから `fld1` を積む同じ構造です。

#### (b) §52.6 の真偽表と §52.2 のしきい値は同時に成立しない

出荷 XML のゲート形状（89 ファイル集計）:

| 形状 | 件数 |
|---|---|
| `<onlyif src=".." trait=".."/>`（自己閉じ・trait 形） | 175 |
| `<onlyif>` 値形（入れ子オペランドあり） | 250 |
| うち比較/論理: `eq` 123 / `gt` 76 / `lt` 49 / `or` 14 / `neq` 5 / `gte` 5 / その他 4 | 272 |
| `<onlyif>` リテラル: `&xbox;` 53 / `&xenon;` 3 / `&true;` 1 | 57 |
| `<onlyifnot>` 合計 142（うち自己閉じ 121、`&xbox;` リテラル 20、値形 1） | |
| `<onlynotif>`（自己閉じ） | 6 |

**比較オペランド付きの `<onlyif>` が 250 件**で最大勢力です。§52.6 は「比較 成立 = 1.0」と
していますが、§52.2 のしきい値（onlyif は op1 >= 2.0 で維持）と組み合わせると、
`<onlyif><copy x/><eq>0</eq></onlyif>` は**条件が成立したときだけ acc が 0 に落ちる**（= 反転）
ことになり、`<visible>` 系の実データと矛盾します。§52.6 の比較行を 2.0/1.0 に読み替えれば
しきい値とは整合しますが、その場合は §52.5 の `&false;` = 1 と下記 (c) の実データが矛盾します。

#### (c) `&false;` = 1 は `<visible> &false;` と `<eq> &false;` の実データに反する

- `<visible> &false; </visible>` が **58 件**（例: `container_menu.xml` の
  `<visible> <copy src="cont_icon_cont_off" trait="visible"/> <eq> &false; </eq> </visible>`）。
  `&false;` を「真」側（1.0 または 2.0）に置くと、非表示のはずのウィジェットが描画されます。
- `<eq> &false; </eq>` が **65 件**あり、いずれも trait の偽値との一致判定です。移植側は
  `&false;` = 0.0 としており、ゲート・`<visible>`・`<eq>` の 3 消費者が同一エンコードで一致します。

#### (d) 実在式が要求する値（§52.7 の期待値と一致しない）

| 出荷式 | 要求値 | §52.7 の予測 |
|---|---|---|
| `container_menu.xml` `cont_select_frame_marker` の `<x>`（`<user1> 127 </user1>` = container position / `<user2> 35 </user2>` = inventory position） | 127 / 35 | 128 / 37 |
| `prefabs/button_long.xml` `<copy> 128 </copy> <onlyifnot src="parent()" trait="user1"/>`（無効時のスプライトクロップ） | 無効 = 128 / 有効 = 0 | 無効 = 128 / 有効 = 1 |

特に button_long は「無効時にクロップ原点を 0 に落とす」式であり、ゲート失敗時に 1.0 を残すと
1px ずれた領域を切り出します。0 に落とす §50.7 モデルが意図と一致します。

#### (e) §52.3 の反論について

§52.3 は `<max><copy>40</copy><onlyifnot>&xbox;</onlyifnot></max>` について
「0 上書きモデルでは両分岐が同値になり意図を説明できない」と述べていますが、§50.7 モデルでは
タッチ（`&xbox;` 偽 = 維持）→ 40、コンソール（`&xbox;` 真 = 0 上書き）→ 0 となり
**両分岐で異なる値**になります。余白 40px / 0px という意図は 0 上書きモデルでそのまま説明できます。

#### (f) 移植側の対応（本節の結論）

- ゲートは §50.7 の累算器モデルを維持します: `onlyif` は条件成立で acc 維持 / 不成立で acc = 0、
  `onlyifnot` は逆。`menu_xml_interpreter.cpp` の `evaluateSequence()` は変更しません。
- §51.4 / §52.4 が一致する **`div` / `mod` の 0 除算ガード（op1 == 0 なら acc 維持）を実装**しました
  （従来は 0.0 を返していました）。
- `menu_xml_tests.cpp` の合成 onlyif テストの期待値（5.0 / 15.0 / 5.0 / 127.0 / 35.0）は維持し、
  出荷式に由来する回帰テスト 10 件を追加しました（`&false;` の偽値性 / `<eq> &false; </eq>` /
  button_long のクロップ / `div`・`mod` の 0 除算）。host テストは MenuXmlTests 223/223 green です。
- 実命令レベルでの再確認（`2.0` の積み込み位置と `fcomp` の POP、onlyifnot の残値破棄）を
  RE 側で再取得いただけると確実です。§52.2 の表と §52.6 の比較行のどちらが誤りかを実命令から
  一意に決められれば、以後の解釈揺れを防げます。

---

## §54. main 追加依頼3件（近接経路のアーマー習熟倍率 / FUN_00889810 / TimeScale と fGlobalTimeMultiplier）

対象: `Oblivion.exe`（ImageBase 0x400000, len 7,898,624, md5 CDD2F0C5EFF198D4F26B7B5B54CE4930）。
静的解析: pefile + capstone。VA は RVA+0x400000。

### §54.1 近接・弓経路にアーマー習熟ダメージ倍率は存在しない（確定）

- 4 スロットの GMST 名を平文で回収（§45 の内容を確定）:
  | VA | GMST 名 | 値 |
  |---|---|---|
  | 0x00B374F0 | fPerkLightArmorNoviceDamageMult | 1.5 |
  | 0x00B374F8 | fPerkHeavyArmorNoviceDamageMult | 1.5 |
  | 0x00B37500 | fPerkHeavyArmorJourneymanDamageMult | 0.5 |
  | 0x00B37508 | fPerkLightArmorJourneymanDamageMult | 0.5 |
  （隣接 0x00B37510 = fPerkJumpFatigueExpertMult）
- dword 参照（`struct.pack("<I",VA)` の raw 検索）は各スロット **3 件のみ**:
  1. FUN_005f3870 本体（呪文・反射経路の倍率適用）
  2. setter スタブ（GMST 自動登録の書込）
  3. getter スタブ
- **近接・弓のダメージ計算本体 FUN_005FEBF0（Actor vt+0x3AC）内に、これら 4 スロットへの参照は 0 件。**
  したがって近接・弓ダメージにアーマー習熟（重装/軽装 × Novice/Journeyman）によるダメージ倍率は掛からない。
- 近接・弓は倍率 1.0 相当で、§45 の tail（0x5F392F 合流、HP 実ダメージ）と同経路に合流する。
- 補足: FUN_005f23b0 の第 2 引数の有効範囲は 0x0C〜0x20 のレンジチェックであり、
  §46 の AV 正典テーブル（技能 index 0x0c 起点、0x12=HeavyArmor / 0x1b=LightArmor）と一致。
  FUN_005f23b0 は **AV 値取得関数**とする理解で正しい。
- （§45 の倍率適用対象の再確認も同じ事実で確定: 4 倍率は HP への実ダメージに作用。

### §54.2 FUN_00889810 の実体（ラッチで更新間隔を切り替える時間ステップ更新）

- 唯一の caller: 0x40D8C2（`movzx ecx,[0xb333b8]; call 0x889810` の直後）。
  引数は `dt_game = [0xb33e9c]`（ゲーム時計オブジェクト 0xB33E90 の +0x0C = ゲーム時刻進行量）と
  `[0xb333b8]`（SetSceneIsComplex ラッチ）。
- 0x40DBCB で毎フレーム末尾に `mov [0xb333b8],bl`（0 クリア）＝ラッチは 1 フレーム限りの一時フラグ。
- FUN_00889810 の実命令（要旨）:
  - ラッチ値から更新間隔を決定: ラッチ≠0 で `ecx=2`、ラッチ=0 で `ecx=3`
    （0x889850 付近 `neg cl; sbb ecx,ecx; add ecx,3` の同型）。
  - 累算 dt（0x00B2E2E0）に dt_game を加算し、ecx フレームに 1 回だけ内部時間を進める
    （n 回に 1 回更新）。
  - 使用定数: 0x00B2E2E8 = 1/60、0x00B2E2EC = 0.032、0x00B2E2F0 = 0.05、
    0x00A3D14C = 166.6667、0x00A95CA8 = 1/120。
  - 出力先: 0x00BA790C / 0x00BA7914 / 0x00BA7918。
- 解釈: 「複雑シーンかどうか（SetSceneIsComplex）」で、特定サブシステムの更新周期を
  2 フレームに 1 回 / 3 フレームに 1 回へ落とす LOD 的な間引き。
  移植では「複雑シーン時は該当更新を 2 フレームに 1 回、通常時は 3 フレームに 1 回」を再現すればよい。
- 未回収: この関数が参照する GMST の名称（移植影響は小）。値は上記定数で確定。

### §54.3 TimeScale と fGlobalTimeMultiplier は完全に別機構（確定）

- ゲーム時計本体 0x47D170（実 caller はリロケート探索で 3 件に確定: 0x40D8AB / 0x5AD327 / 0x5AD9C2。
  いずれも `push GetTickCount(); mov ecx,<clock obj>; call 0x47D170` 形式）。
  - `edx = tick - [ecx+0x14]`（経過 ms）、`fmul [0xa30e40]`(=0.001, ms→秒)
    → 日数 [ecx+0x10]、時刻 [ecx+0xc]。
  - **0x47D247 `fmul [0xb06704]`（= fGlobalTimeMultiplier）→ 0x47D24D `fstp [ecx+0xc]`。**
- fGlobalTimeMultiplier: スロット 0x00B06704（float、既定 1.0、名 "&CfGlobalTimeMultiplier:General"）。
  dword xref は 4 件のみ:
  1. 0x47D249 乗算（**唯一の実消費**）
  2. 0x9AF431 デストラクタ（`mov ecx,0xb06704; jmp 0x403bc0`）
  3. 0x9DC2F1 登録初期化
  4. 0xA18691 登録初期化
- TimeScale: 設定オブジェクト **index 0x3A**、登録ルーチン 0x44CA60〜0x44CACB
  （`push 1; push 0x3a; call 0x46c300` → vtable+0xD8 で名 0x00A37CCC を設定 →
  `fld [0x00A37CC8](=30.0); fstp [esi+0x24]`）。
  値は **設定オブジェクト自身の +0x24 にインライン保持**され、
  取得はゲッター 0x46B250 → 値アクセサ 0x402BD0（`[obj+0xc]`→`[+0x24]` の float、失敗時 12.0）。
- TimeScale の消費側（0x659145 / 0x64450E 等）は取得値を `call 0x6599b0`
  （OverlayMenu vtable+0x28 アクセサ、失敗時 -1.0）と `fcomp` で**比較**に使うのみ。
  → **dt に乗算する箇所は存在しない。**
- 結論:
  - フレームごとの時間進行倍率は **fGlobalTimeMultiplier（0x00B06704）のみ**。
  - TimeScale は別系統（待機/休憩の早送り・ゲーム内時計表示・オーバーレイ判定用）であり、
    物理・アニメの dt には作用しない。
  - 移植側で「timescale=30」を全 dt に掛ける実装は誤り。
- 関連登録（同系統、時間系グローバル 0x44C8A0〜0x44CB40）:
  | index | 名 | 既定値 |
  |---|---|---|
  | 0x38 | GameHour | 12.0 (0x00A2F918) |
  | 0x39 | GameDaysPassed | 1.0 |
  | 0x3A | TimeScale | 30.0 (0x00A37CC8) |
  登録は `call 0x46c300`、名前設定は vtable+0xD8、既定値書込は `fstp [esi+0x24]`。

### §54.4 Android 移植向け確定値

- 近接・弓ダメージにアーマー習熟倍率を**掛けない**（倍率 1.0）。4 倍率は呪文・反射（FUN_005f3870）のみ。
- 複雑シーン時は FUN_00889810 相当の更新を 2 フレームに 1 回、通常時は 3 フレームに 1 回。
- dt への時間倍率は **fGlobalTimeMultiplier（既定 1.0）のみ**。TimeScale（既定 30.0）を dt に掛けない。
  TimeScale は SkyWeatherSystem の別時計／待機・休憩の早送りにのみ使用する。
- GMST 名（平文）: fPerkLightArmorNoviceDamageMult / fPerkHeavyArmorNoviceDamageMult /
  fPerkHeavyArmorJourneymanDamageMult / fPerkLightArmorJourneymanDamageMult /
  fPerkJumpFatigueExpertMult / fGlobalTimeMultiplier。

### §54.8 DistantLOD — オブジェクト LOD（.lod / .cmp）

解析対象: Oblivion.exe v1.2.0416 (Steam) / 実素材 `distantlod` コーパス 10,866 件（.lod 10,810 + .cmp 56）。
詳細証拠・全数走査: `tmp/re/v255a_object_lod_structure.md`（関数表・命令 VA 全記録）、
`tmp/re/v255_lod_records.csv`（レコード 3,202 行台帳）、`tmp/re/v255_field_census.txt`、
`tmp/re/v258a_object_lod_residuals.md`（残点訂正。本節は v258 の訂正 4 件を反映済み）。

#### ファイル形式（.lod）— [確定]

- パーサ = `FUN_004D16D0`（VA 0x4D16D0、唯一の .lod ファイル読取り関数。
  呼出し鎖: `0x483D60`→`0x4BD430`(DistantLODLoaderTask ctor)→`0x4BCC60`(Task::Run)→`0x4F1990`→`0x4D16D0`）。
- 構成（リーダブル/リトルエンディアン、seek なしの逐次読取り `0x4D1734..0x4D1912`）:

  | 構造 | フィールド | 証拠 |
  |---|---|---|
  | ヘッダ | `u32 count`（読取り件数上限） | `0x4D1754` 4B 読取・`0x4D177A` ループ境界 |
  | レコード (count 個、**可変長 = 8+28n**) | `u32 formId`（TESObjectSTAT 限定） | `0x4D179B`、`0x4D1800 cmp [form+4],0x1E` |
  |  | `u32 n`（インスタンス数、実測 1..11） | `0x4D17EE`、配列 resize `0x4D1860..0x4D188F` |
  |  | `float3 pos[n]`（ワールド絶対座標） | `0x4D18B9` read 12n → entry+0x14 |
  |  | `float3 rot[n]`（[2] のみ非ゼロ・yaw。下記注） | `0x4D18E4` read 12n → entry+0x04 |
  |  | `float scale[n]`（50.2..136.0 実測） | `0x4D190C` read 4n → entry+0x24 |

- rot フィールドの訂正（v258 件4）: rot[0]/[1] はコーパス全 3,202 レコードで常に 0、[2] のみ非ゼロ
  （0, ±π/4..±π の 45° 倍数系・ラジアン）。**yaw = rot[i][2]（Z 軸回転）** での組立を推奨 [推定→推奨]、
  slot0/1 は無視可。slot 配置の確定根拠は ESM 側ビルダ `0x4D43F0` @ `0x4D46F9..0x4D4755` が
  同一クラスへ対称書き込みしていること。最終行列組立関数は未確定 = 新残点 **V-258-4a**
  （仮説: NiNode::Update 経由 0x70xxxx クラスバンド・vft `0xA7E38C` の `[8]..[12]`）。
  なお v255 §1.4 の ×0.5→fistp 量子化は pos の方（セルグリッド 0.5 単位）で、rot/scale は無変換 float [確定]。
- 1 ファイル = **1 セル**（`DistantLOD\<worldspace>_<cellX>_<cellY>.lod`、str 0xA45B58 /
  タスク名 0xA45A98）。ブロック(32×32)単位の入れ子は存在しない [確定]。
- ジオメトリ（頂点/インデックス/NIF 断片）は含まない。fourcc 0/10,866 件。
  参照は FormID のみで、NIF は TESObjectSTAT 側のモデル（ESM の MODL 経路）[確定]。
- コーパス整合: 89% は count で EOF に到達。11%（101 件）は count 後もレコード形式の末尾バイト列が残る
  （エンジン読取範囲外・`0x4D177A` の上限命令で確定）。移植実装は EOF 歩行採用を推奨（下記移植実装仕様 2）。

#### .cmp（ワールドスペース索引）— [確定]

- ローダ = `FUN_004F28B0`（`Data\DistantLOD\%s.cmp` str 0xA483EC・site 0x4F2904）。
  圧縮なし。**u32 配列**キー集合（size/4−1 個）→ NiTMap `mgr+0xC8`
  （find `0x4D6760`/insert `0x452570`）+ **末尾 u32 = kind マスク** → `mgr+0xDC`
  （消費者 `0x4EF2D0`: `return (mgr+0xDC & kind) != 0`）。
- **pack 規約（訂正）**: **X = hi16（movsx=signed）/ Y = lo16（movzx=unsigned）**
  （ローダ `0x4F2972..0x4F2984`・読手 `0x4F0DA0`）。v255 本文の `(uint16 cellX | int16 cellY<<16)` は
  x/y スワップ誤り [確定]。正規約では v255 の「40/41・(6,11) 孤児」残点は消え、
  **41/41 キーが既存 `seworld_<x>_<y>.lod` に一致**。
- key 集合の実体意味（訂正）: **.cmp = ランドマーク（稀少 STAT）セルのホワイトリスト** [確定]。
  「存在索引」説は不成立（SI .lod 921 本中 41 本のみ。BSA 全数は .lod 10,810 + .cmp 56 = 10,866、Lane N v923）。key セルには exclusive formId 26・rot 非ゼロが偏在し、
  分布は 2 ブロブ: {X∈9..12, Y∈2..6} 15 件 / {X∈-14..-8, Y∈-6..0} 26 件。
- trailer マスクの意味: **bit0 = kind1（近窓）許可・bit1 = kind2（遠方帯）許可・bit2 = Landscape LOD 有効**。
  seworld.cmp の末尾値 = 7（全有効）。ws-mgr ctor `0x4F2A10` が既定で `+0xDC = 7` を書くため、
  **.cmp 不在時は全許可**。kind 発火: kind1 = 窓内・kind4 = 新規要求・kind2 = 遠方帯エッジ降格/stale 掃除/
  設定変換（後述 gateA/B による 1⇔2 降格）。**.cmp 照合は kind2 のときのみ**
  （`0x484023→0x484036 call 0x4F0DA0`、ctor 内では `0x4BD4C7→0x4BD4D5`）。
- **移植指針: .cmp を読まず全セル許可でエンジン等価** [確定]。忠実実装する場合も kind2 = 遠方帯
  ホワイトリスト＋trailer bit2（Landscape LOD フラグ）のみで足りる。
- **worldspace ごとに 1 ファイル**（base BSA=55 本 = worldspace 数、SI=1 本）[確定]。

#### INI / グローバル — [確定]

- `DistantLODLoaderTask` の生成条件: `byte [0xB09DB0] != 0`（.data 既定値 **1**、サイト `0x4BD553`/`0x4F19A4`）。
  有効時にのみファイル open（`0x4BD58A [0xB33A04]→vft+4`）と `.lod` パース（`0x4F19BF call 0x4D16D0`）。
  無効時 `0x4F1990` は ESM 内 **DistantRefLOD**（record type 0x30/0x31・subrecord NAME/DATA/XLOD/XSLC を
  `0x4D43F0`/`0x4D8440` が列挙）経路へ分岐 — .lod ファイルとは別系統 [確定]。
- `fFadeDistance:DistantLOD`（適用点確定・v258 件3）: グローバル = `0xB06AB0`（12288.0f・name ptr `0xB06AB4`）。
  適用点 = `FUN_004838F0`（distant グリッド mgr 再構築）— `0x483A5D fld [B06AB0]`→`0x483A65 fsubp` で
  `[B34410] = [B34414] − fFadeDistance`、`0xB2C334/338` = fade near/far 境界。距離基準 `[B34414]` =
  uGridsToLoad (5) + uGridDistantCount (25) 系。描画側唯一の外部消費者は `FUN_00810F90` @
  `0x811100 push 0xB2C334`。**裁定: 描画距離そのものではなく、distant 窓外周からのフェード帯幅**。
  パーサ/ストリーミングには影響せず、LOD 描画のフェード計算専用 [確定・命令]。
- gateA/B（v258 件3）: `0xB09AE8` / `0xB09AF0` = video settings ID 9/10 の裏バイト（既定 1/1・リセット
  `0x5DFF36/3D`・書手 `FUN_005DF160`）。発火ゲート = `0x483DD4/DDD` — 両ゼロで要求ループ即 return
  （`0x483DE4 je 0x48429A`）。**kind2 は A 必須・kind1 は B 必須**。A = distant 帯（kind2）ON/OFF、
  B = 近窓（kind1）ON/OFF [推定]。UI ラベル名・スライダー離散化は [未確定]。
  依頼文の「`0x4F0E70` の B09AE8/AF0」は命令実在なし = 誤り補正 [確定]。
- `iDistantLODGroupWidth:DistantLOD`（str 0xA8D308・INI レコード .data 0xB2C360・既定 8=0xB2C35C）の
  実消費者（v258 件2）= `FUN_007B3BE0`（**Landscape** DistantLOD NIF グループローダ）@ `0x7B3C05` 帯。
  セル÷8→ブロックキー（`0x7B3C28/36 idiv`→再パック→`0x7B3C57 call 0x7B2AA0`、マップ `0xB2C33C`）。
  オブジェクト LOD とは無関係で Landscape LOD 専用設定。LOD パーサ系参照 0 は再確認済み。
  **移植の object LOD ローダに GroupWidth は不要** [確定]。

#### 供給経路 — [確定]

- BSA v103 索引実走査: `Oblivion - Meshes.bsa`(flags 0x787) に `distantlod/` **.lod 9,889 + .cmp 55**、
  `DLCShiveringIsles - Meshes.bsa`(0x703) に **.lod 921（seworld 920 + tamriel 1）+ .cmp 1**。他 BSA に該当ゼロ。
  loose 配置不要（本環境 Data 直下に DistantLOD ディレクトリなし）。
- **`meshes\distantlod\` という経路は実在しない**（folder 名は `distantlod`。依頼文の前提は誤り）。
- エンジン論理パス: `.lod` = `DistantLOD\%s_%i_%i.lod`（0xA45B58、アーカイブマネージャ経由 open `0x4BD58A`）、
  `.cmp` = `Data\DistantLOD\%s.cmp`（0xA483EC、`0x431690` 経由 open）。

#### 移植実装仕様（要約）— 詳細は `tmp/re/v255a_object_lod_structure.md` §8

1. 読み込み単位: 1 セル 1 ファイル全体（40..1072B）。遅延/ブロック分割不要。
2. レコード走査: `count` はエンジン境界だが 11% で末尾に追加レコードがあるため、移植は
   **EOF 歩行＋（8+28n 整合・formId 妥当性）検証で全件採用**を推奨。
3. メモリ表現: `ObjectLodEntry{formId, vector<inst{pos,zRot,scale}>}`。既存 `ActiveBlock`/ランドスケープ LOD の
   仕組みとは別体系（`OriginalLodProvider` 系はパス解決・失敗抑止のみ流用可）。
4. 描画: formId → TESObjectSTAT の通常 NIF（移植側 ESM リーダで解決）をインスタンス変換で複製。
   .lod 内にジオメトリなし。回転は yaw = rot[2]（Z 軸）。
5. フォールバック: ファイル/フォーム解決失敗はレコード（またはセル）破棄で継続。エンジンも
   open 失敗時にタスク生成を中止するだけでクラッシュ経路なし（`0x4BD59B`）。
6. `.cmp` は読まない設計で可（全セル許可でエンジン等価）。`iDistantLODGroupWidth` は Landscape LOD
   専用なので object LOD ローダでは実装不要。

---

## §55 便2 最終レポート統合補遺（2026-10-17） — §50 / §51.14 残件の解消

本章は、`tmp\re\` に 2026-10-17 に揃った便2 最終レポート群（`s50_gmst.md` / `s50_container.md` / `s50_audio.md` / `s50_sleep_events.md` / `s50_menus_a6.md` / `s50_menus_c6.md` / `s50_b13_plan.md` / `s50_dmg.md` / `s50_input.md` / `s50_magic_stack.md` / `s50_a5.md`）と証跡（`s50_*.txt` / `s50_*.py`）に基づき、先に統合した §50（生ダンプ時点）および §51.14 の残件リストを解消・上書きする差分である。§50 の記述と矛盾する場合は本章を優先する。§50.0 の「B2/B3/B10/B12/C 系は最終 md 未作成」は本章追記時点で解消済み（全テーマの md が揃った）。

### §55.1 音響 C1〜C4 の解消（§51.14「builder/commit 飽和矛盾」ほか）— s50_audio.md

- Audio 設定メニュー = ページ型 `FUN_5952F0` → **0x3F9**。builder `FUN_595380` のスロット→フィールド対応 [確定]: 1=Master(+0x28) / 3=Voice(+0x30) / 5=Effects(+0x38) / 7=Foot(+0x40) / 9=Music(+0x48)。commit `FUN_595a20` は**奇数 index のみ走査 = スライダー5本** [確定]（C1 解消）。スライダー trait: 0xFAF=min 0.0 / 0xFB0=max 100.0 / 0xFB2=刻み 25.0 / 0xFB3=初期位置（vol×100 → `0x9828C0` 整数化。0..100 log 表示、内部 0..1 リニア [推定]）。
- 既定値（値+名前ポインタ 8B 組）[確定]: bSoundEnabled=1 / bMusicEnabled=1 / fMainMenuMusicVolume=0.6 / fDefaultMasterVolume=1.0 / fDefaultFootVolume=0.8 / fDefaultMusicVolume=0.3 / fDefaultEffectsVolume=0.8 / fDefaultVoiceVolume=0.8。ctor は [0xB8]/[0xBC]/[0xC0]/[0xC4]/[0x2F0]/[0x2F8] へ設定、[0x2F4]=0。
- `FUN_6acd10` = 曲切替予約。**実引数は arg1（曲ID）のみで、arg2/arg3 は本体で一切参照されない** [確定]（C2 解消。呼出側の 0 と 1.0f は vestigial）。曲ID: 0=explore / 1=public / 2=dungeon / 4=battle / 0xFFFF=停止。全 11 呼出サイト（0x46340C battle / StreamMusic 5 種 / 0x6136CF / 0x613776 停止 / 0x6AD0F1 / 0x6AD6F2 / 0x6AD950）。
- `[0x2F4]` = 切替/フェード開始時にキャプチャした目標音量 [確定]（C3 解消。書込 ctor / 0x6ACD67 / 0x6AD002、読出 0x6AD5EF）。
- フェード: `[0x2EC]=+1700ms`、t=(now-start)/1700、vol=(t-0.5)×2×[0x2F8]、完了条件 [0x2F0]≥[0x2F4]。**通常ランプは ±0.02/tick（[0xA73E80] を f64 として fsub/fadd）+ |差分|<0.02（[0xA57604]）でスナップ [確定]** — §49（8457 行付近）の「±2.0 = [0xa73e80]」は誤読 [訂正]。
- `FUN_6ae860` = **AudioManager::Update** [確定]（C4 解消）。戻り値は常に 0、呼出元 5 件（0x40DBB4 / 0x524FA4 / 0x52509B / 0x5CEB5C / 0x601AEF）。sound map [0x300] / キュー [0x320] / フェードリスト [0x308]（型 3/7/8）/ リスナー更新 / 3D 距離カリング。**音量系の書込はすべて `FUN_6ad030`（music director）経由** [確定]。
- `FUN_509610` = StreamMusic（opcode 0x104E、登録 0xB0D4F0）→ 予約 `FUN_6acd10` のみ。文字列: 'random'→rand%4 / 'explore'→0 / 'public'→1 / 'dungeon'→2 / 'battle'→4 / 不明→停止系 0x6AB160。
- dB 書込 `FUN_6aa1a0`: vol→0..1 clamp、flag≠0 で [0x2F8]+[0x2F0] 同時更新、[0xB3C0EC]≠0 で fMainMenuMusicVolume 置換、vol²×Master²、<0.01→-10000mB（無音）、それ以外 2000·log10 → vtable+0x1C。
- 未確定: 0x9828C0/0x986CD0 の厳密仕様、フェード型 7/8 の in/out 割当、region 音楽選択 `FUN_6AE0A0` の型値（0x1011/0x1101/0x1102）。

### §55.2 SleepWaitMenu 完全化（§50.9 補完・§51.14「月日数表」解消）— s50_sleep_events.md / s50_slp_b12.txt

- 起動: (A) ベッド等 Activate 0x672D63 → wait モード（push 0）/ (B) スクリプト 0x4AEA1C → sleep モード（push 1）/ (C) 0x57B560（fun C）。共通ラッパー 0x57B420（ctx trait 0xFAE==2.0 前提、menu 0x3F4 を閉じて 0x5D6D20 へ）。
- `0x5D6D20` ShowSleepWaitMenu: `sleep_wait_menu.xml`（0xA69AB4、root id 0x3F4、失敗文言 "Sleep Menu Creation Failed..." 0xA6D810）。スライダー id3: min 1.0 / max 24.0 / jump 6.0 / 初期値 0xB14778。wait→user0=1.0、sleep→user0=2.0。日時表示 id8/id9（trait 0xFDE）。
- `0x5D6A80` confirm（event 5）[確定]: hours=int(user7=0xFB5)、0xB3B730←0xB14778←hours、player+0x590=hours、player+0x594=[esi+0x4C]、0xB3B724=1.0（毎秒タイマー）、0xB3B728=1。
- per-frame `0x5D7090`（menu 0x3F4 表示中）: 0xB3B724 を毎実秒減算 → 満了毎に `0x65F770(player)` = ゲーム内 1 時間。0x65F770: 3600/timescale 実秒、[0xB14E4C]==0 中は AI/回復省略、player+0x590--、[player+0x594]≠0→+0x6A8++ / ==0→+0x6AC++。終了 = [player+0x590]==0 または キー 0x10 → 0x5D6A10 で閉じる。
- **月日数表 `0xB06710` = 12×u16 {31,28,31,30,31,30,31,31,30,31,30,31}（閏なし）[確定]**。日付計算は DOY `0x47D2B0` / DOY→年月日 `0x47D330`、u32 読みで隣接 u16 ペア化に注意（s50_slp_b12.txt 4 節）。→ §51.14 残件解消。
- close `0x5D6A10` → dtor 0x5D6960 → [0xB3B72A]=1 → メインループ 0x40DF10 が 0x440AF0 / 0x434020 / 0x5732D0 で復帰。[0xB3B72C]≠0 なら 0x679A70 で整合。
- レベルアップ [確定]: ベッド睡眠完走（sleep モード && [player+0x1DC] && !中断 && [0xB14E88]=bInstantLevelUp:GamePlay==0）→ [0xB3A6D1]=1 → 0x5822EE → `0x5ACE20`（levelup_menu.xml、menu 0x403）。bInstantLevelUp=1 は即時経路 0x671C36。
- オートセーブ: 0xB13218 (bSaveOnRest) / 0xB13220 (bSaveOnWait) / 0xB13228 (bSaveOnTravel、FUN_0066F420 側) — §33.4.2 の対応表と一致。
- jail 早送り 0x670700（日数×24h 一括、上限 10 日、ラッパー 0x671600）[推定]。
- 状態変数: 0xB14778 / 0xB3B724〜0xB3B72C / 0xB3B730 / player+0x590 / +0x594 / +0x6A8 / +0x6AC / 0xB14E4C / 0xB14E88 / 0xB3A6D1（詳細は s50_sleep_events.md 2 節）。
- 未確定（更新）: menu 0x3F5 / 0x5BDA90（class 0xB132FC = PauseMenu）、fun D 0x57B600、双子 0x670B00 との役割分担、0x5056F9 の所属。

### §55.3 C5 解消（FUN_0066F420 / 'SUDG'）— s50_slp_c5.txt

- `0x47445553` = リトルエンディアン "SUDG" = **MGEF コード Sun Damage（太陽ダメージ）** [確定]。`0x66FCD1`〜`0x66FCE8` で 'SUDG' 一致 → `dynamic_cast<SunDamageEffect*>`（RTTI 0xB14914 = ?AVActiveEffect@@ / 0xB14FF8 = ?AVSunDamageEffect@@、vftable 0xAA3E80）→ 成功時 `[effect+0x3D]=1` [確定]。
- `0x9832E6` = MSVC `___RTDynamicCast`（§23.2 と同一。本件では 'SUDG' 用途の実例を確定）。双子 0x670AF0-0x670D7x に同等ループ（0x670C3A / 0x670C62）。MGEF 定義側: 0x417A42（'Sun Damage' @0xA33A18、school 2）/ bool 判定 0x9FED86 → [0xB3C0E8]。
- `FUN_0066F420` の正体 = **ゲーム状態のセーブ/ロード/切替系クリーンアップ + オートセーブ [部分確定]**（決定打文字列なし）。head: [0xB13228]≠0 → 0x466B70 autosave、player+0x12C=1。tail: player+0x12C=0 → 0x679A70。呼出元ラッパー 0x5B8F5B（UI 4 連クローズ後）。
- 残: 起動契機（セーブ/ロード/新規の別）の断定 [未確定]。`[effect+0x3D]` の意味は「発動中/再適用マーク」相当 [推定]。

### §55.4 ContainerMenu 完全化（§50.6 未解決の解消）— s50_container.md / s50_cont_b2.txt / s50_cont_b3.txt

- **cmd 0x33(51) = 行アクティベート [確定]**（§51.14 残件解消）: (1) form==Gold（0xB35EC8）→ 即実行、(2) count < 閾値（0xB38688）→ 即実行、(3) それ以外 → 数量ダイアログ `0x5C05D0`（&0xB13E94、cmd=51）。移動実行: 単品 dest.vt+0x100 / 複数 0x59B227 経路。結果 float → 0xB3B27C（画面更新用）。
- 窃盗: open 時 0x59A244-0x59A2B2 で [0xB3B279] を設定。窃盗時は転送コア内 `0x4935F0-0x49366E` で **ExtraData 0x27（owner）** を付与。Owner get/set/clear = 0x41E7B0 / 0x423660 / 0x41F600。所有権チェック 0x4DB6B0 / 0x4DE770。
- 転送コア `FUN_00492E70`: `ret 0x14`・5 引数（list, container, player, 0, 0, theft flag）[確定]。TakeAll(32) = 0x41DF50 が真のエントリのみ 0x4876C0 → 0x492E70 一括 → ftol 0xB3B27C → 0x607B90 → sound 0x1D → [0xB3B278]=1 → refresh。
- リスト構築: REFR ExtraData 0x1A = インベントリリスト（0x485E00）。refresh `0x5982A0`: 価値 0x470520 / 名前 0x488DF0 / 個数 entry+4（0x4B2460）。ソートは [+0x60]（列 0-6 + 方向 bit7）+ 0x5992C0。
- 開閉: open（ファクトリ case 0x3F0 → `FUN_00599EE0(container,0,1,0)`）→ [0xB3BAD4]=container、Trait 初期化 0xFAF〜0xFC1; close は転送戻しの合計破棄 → sound → [0xB3BAD4]=0。
- モードフラグ +0x61 [推定-強]: 0=商人（Haggle 有効、cmd51 は商人フロー 0x59ABD7）/ 非0=通常コンテナ（TakeAll 可視 user8、窃盗評価あり）。引数由来は静的に解決不能。
- B3 解消: `FUN_0059BD80` = **ControlsMenu vtable[11] のキーリバインド入力キャプチャ** [確定]（0x58CEB0=SetTraitF / 0x58CED0=SetTraitStr は共通 UI 基盤）。
- B13: ランタイム .data ダンプ手順書 `s50_b13_plan.md`（P0 シングルトン: 0xB333C4 / 0xB3BAD4 / 0xB35EC8 / 0xB33B00 / 0xB3A6E0 ほか、P1: 0xB3B279 / 0xB3B27C / 0xB13E94 / 0xB38688 閾値、P2 文字列、P3 0xB32C00〜0xB39FFF 一括）。**実行はユーザー操作（Cheat Engine / WinDbg）待ち**。
- 残: +0x61 の引数由来、0xB38688 閾値の実値（B13 対象）、金アイコン挙動、XML id 12 の役割、窃盗規則の厳密化（0x4DE770/0x4DE880）。

### §55.5 VideoDisplayMenu（§50.10 未確定の解消）— s50_menus_c6.md

- 実体は単一ファイル `menus\options\video_display_menu.xml`（include なし）。BSA 展開ツリーとリポジトリ内コピーで **SHA256 `DE9BB53F39FEAA2C70DB6FF949E4C20F6E7E75DE6A9B82394416BE6DD3320CD5` 一致** [確定]。`options\video_menu.xml` は VideoMenu（0x3FA）本体で別物。
- 構成（208 行）: `<menu name="VideoDisplayMenu">` → background id1（24 行、520x680、Menus\Shared\main_page_5.dds）/ display_text id2（34 行、RGB 117,59,33 alpha 200、x40 y60、wrapwidth parent-50）/ return_button id3（158 行、190x50、x=315 y=520、cont_button_long_off.dds）/ first〜fifth_text id4-8（y=120/160/200/240/280、40 間隔）。
- 解像度 5 行の `<string>` は XML 側プレースホルダ（" - 800 x 600" 〜 " - 1280 x 960"）。実行時にコード（vtable 0xA6DCCC）が選択状態込みで更新（§36 と整合）。

### §55.6 GMST 追補（§51.14「GMST 名未確定分の一覧化」解消）— s50_gmst.md / s50_gmst_full.txt

- 全 2304 件（f 992 / s 1085 / i 227。static 2056 / dyn 248）の名前・スロット・既定値・refs を `s50_gmst_full.txt`（392KB）に完全収録。registrar 0x41BAE0（992）/ 0x419A70（1312）、登録マップ 0xB35574。
- §49.3 の「Selector functions 0xA1FDF0-0xA1FE30」= **終了時破棄 thunk**（0x981FB4 へ登録 → Setting デストラクタ 0x4055E0 へ jmp）[確定]。値アクセスは消費者がスロット VA を直接読む。
- §50.2 / §50.3 で名未確定だった GMST の名称解決 [確定]: `0xB36F50`=fCombatSpeakHitChance（0.35、消費 0x600478）/ `0xB36F58`=fCombatSpeakHitThreshold（0.10、消費 0x60044D）/ `0xB36CB8`=fDetectionSneakLightMod（0.0、消費 0x5464EC）/ `0xB36F80/88/90`=fKnockdownAgilBase/Mult, fKnockdownDamageBase / `0xB36EA8/B0`=fArmorRatingConditionBase/Mult / `0xB373E0`=fMoveRunAthleticsMult（1.0）。※ §50.2 の「致命判定」呼称は消費サイトが fCombatSpeakHit* と一致するため用途ラベル再検討対象 [未確定]。
- 動的 248 件の内訳: sKB* 約 190 / fEnchant*Limit 5（15/25/40/60/85）/ sDevice* 3 ほか。store グローバル 0xB39534 以降。
- ESM 突合: GMST 382 レコード中 **378 名前一致 / 226 値相違**（代表例は s50_gmst.md §9）。EXE 未登録は fRegionGenTex* 4 件のみ。難易度 4 件は 0xB37B70/78/80/88（DamageMultiplier は EXE 10.0 → ESM 上書き 5.0）。
- §43.2 の `CALL 0x004000E0` は `0x4040E0` の誤記 [訂正]（named-setting B コレクション 0xB07BF0 側の登録ヘルパ、call site 637 件）。
- b 型 GMST は EXE/ESM とも不在（b* は B コレクション側 — §54.3 と整合）。

### §55.7 A6 補足 — s50_menus_a6.md

- カテゴリヘッダ `_text` の x=130 / y=35 は全 9 カテゴリ（book/keys/stones/misc + weapon/apparel/apparatus/potions/ingr）でリテラル [確定]。
- QuickKeysMenu: `quick_key_1..8_image`（id 8..15）の filename は XML 初期値空 [確定]。設定は更新関数 `0x5C1B80` 内 0x5C1C80-0x5C1D18: RTTI `?AVSpellItem@@`（0xB03800）/ `?AVTESBipedModelForm@@`（0xB036DC）cast（0x9832E6）→ leaf → `sprintf("%s\\%s\\%s","Menus","Icons",leaf)` → trait 0xfe6 を 0x58CED0 で設定 [確定]。ctor FUN_005C0B50 は filename を設定しない。
- u16〜u19 ↔ books/keys/stones/misc の対応（コード書込元）は未確定だが、移植は XML 式そのままで可（§52 累算器モデル）。
- 式評価は §51/§52 の累算器モデルで確定済み（marker.x = user7 ? 127 : 35、left=14、right=231）。

### §55.8 残件リスト更新（§51.14 からの差分）

- 解消: C1〜C4（§55.1）/ SleepWait 月日数表（§55.2）/ C5 イベント種別（§55.3、部分確定）/ ContainerMenu cmd 0x33（§55.4）/ VideoDisplayMenu XML（§55.5）/ GMST 名一覧（§55.6）/ stackingtype 詳細（§50.4 済）。
- 継続・新規: actor vt+0xA8（§51.11 では +0x3A8）適用スタブの実体確定（0x6AF880 本体）/ FUN_005FEBF0 後半（アーマー軽減・スタッガー・1 発上限）/ 疲労の戦闘寄与定量 / menu 0x3F5・0x5BDA90 / 0x57B600 / 0x670B00 双子分担 / audio 細部（0x9828C0・0x986CD0、フェード型 7/8）/ onlyif 真偽エンコーディング（§51.5）/ ESM 226 値相違のローダ経路 / B13 実機ダンプ（ユーザー操作）。
- 証跡・再現: 各 md 末尾の手順 + `tmp\re\re_util.py`。生ログは `tmp\re\s50_*` 一式（300 ファイル超）。

### §55.9 v309 セーブヘッダ I/O 追補（2026-11-07）

`tmp/re/v309_saveheader_followup.md`（425 行、probe 13 本）の統合により、
v307 のセーブヘッダ I/O 残点 11 件を命令証拠ベースで裁定した。

- `FUN_004302B0` の read 経路、`[this+0x148]` の加算、ReadFile 不在、
  out/flag 非到達を確定した。
- `0x747E20`/`0x747F40`/`0x747E80` は静的 CRT stdio と自前バッファ層に
  属し、zlib `gz*` および Win32 直叩きではないことを確定した。
- `FUN_0045DE30` は created base objects の検証・保存経路、
  `FUN_0045E6A0` は XBoxSaves 列挙と `0xD000` 無条件 seek の独立経路、
  `FUN_0045D450` はセーブ一覧生成、`FUN_0045D390` は
  SaveQueuedAttachedAnimation 経路であることを確定した。
- version gate の対象を `[0xB33B00]+0x7c` に統一し、書出し size の
  `0x24` と 38B ヘッダの差が偽問題であることを確定した。
- v305 の raw 579 パターンは opcode `0x3C` の raw パターンとして復元した。

残る項目は `+0x154` byte、counter 初期化、name 読取順、2つの名前取得関数、
XBoxSaves 側 ctor 分岐、`FUN_004E0F80`/`FUN_0045D220` の詳細、
once-init の所属などであり、推測実装は行わない。実 `.ess` が未取得のため、
size の動的照合も未実施である。


### §55.10 v313 Save/Load 残点追補（2026-11-07）

`tmp/re/v313_save_ess_boundary_followup.md`（51,732 B、453 行、probe 14 本）の統合。
実 `.ess` はワークスペース、テンポラリ、ユーザープロファイル、D:、Documents/My Games、
Steam インストール先、BSA 展開先、および `TES4SAVEGAME` のバイナリ検索で発見されなかった
[確定]。したがってヘッダ実長、実フィールド境界、圧縮物理位置、change form 境界、
name/thumb 実データ照合の動的5項目は未実施であり、静的証拠からバイナリ境界を推測しない。

- セーブスロット `+0x154` は FILETIME 更新時刻キャッシュの valid flag [確定]。
  `FUN_0045D450` の初期化と `FUN_00459450`（`0x459450`、FindFirstFileA / ftLastWriteTime
  の3-way比較）の5参照で確定し、v309 の「dtor」帰属を訂正する。整列挿入は
  `FUN_00416650` が担当する [確定]（一次成果 §3 項目2、§6-1）。
- `+0x88` counter は `FUN_0045B300`（SaveGame ctor）で0初期化され、
  `FUN_00464320` がファイル名連番 `0x459570` とヘッダ offset 38 の最大値に1を加える
  [確定]。通常保存では書出し側で増加するが、dry/real 2パスの実行時挙動は未確定。
- `FUN_00465130` の mode は本体 `0x4651AB` の `xor edi,edi` により恒0 [確定]。
  `FUN_0045D5F0` は `ret 0x28` の10引数で、counter、2つの名前、レベル、時間、
  SYSTEMTIME、thumb tail の順に読み取る [確定/部分確定]。thumb tail の実データ一致は
  サンプル不在のため未確定。
- 名前取得は `0x4DA2A0` の TESFullName 系、`0x4DE8D0` の名前風 getter、
  `0x5E1FD0`→`0x4677F0` のレベル表示経路に分離される [確定]。
- `FUN_0045E6A0` は ctor 2経路を持ち、XBox 側の読取経路で `0xD000` seek、`.ess` 側は
  即時 open となる [確定]。`0xA9000/0xAA000` と `0x4000/0x2000` の命令上の値は確定するが、
  CON チャンクの実レイアウト解釈は未確定。
- `FUN_0045D220` は `FUN_0045D390`（AttachedAnimation）と対になる
  SaveQueuedHavokData 経路まで確定し、`FUN_004E0F80` は BSX/REF 文字列と
  Interlocked を含む構造・呼出元までの部分確定に留める。
- once-init は `0x401000` の KERNEL32 `InitializeCriticalSection` ラッパと、
  `0x981FB4` の `atexit` 経路（削除側トランポリン `0xA17B60`）を確定した。

v313 の残件は、dry/real counter 挙動、`FUN_004E0F80` の各枝、`[0xB333C4]` の型名、
thumb tail のロード側受け先、`FUN_00459570` の引数契約、`0x452330` ガード、
`FUN_0045B300` の未表示フィールド、name1/name2 の表示意味、旧版ゲート下の実挙動、
`0x416650` 呼出元の比較関数カタログ、seek 値の実レイアウト解釈の11件である
[未確定/部分確定]。実 `.ess` またはB13実機ダンプが得られるまで、これらを実装仕様へ昇格しない。

---

### §55.11 v316 v313残件追補（2026-11-07）

`tmp/re/v316_v313_residuals.md`（49,357 B、547 行、probe 16 本）の統合。
v313 §7 の新規残件11項を指定帯内で再検証した。全 probe は EXIT=0、再実行時の
MD5差分は0であり、実 `.ess` は引き続き不在のため動的照合は実施していない。

- `FUN_00465130` の継続条件は `dry || FUN_00452330() || name=="autosave"` [部分確定]。
  `FUN_00452330` はプレイヤー状態と menu ID `{0, 3, 0x3F5, 0x40F}` による述語で、
  `dry` が短絡先行する。`0x452330` の関数頭は off-by-pad 第6例である。
- `[0xB333C4]` は RTTI の `.?AVPlayerCharacter@@` に解決される [確定]。
  vtable `0xA73A0C`、COL `0xAC3D80`、TypeDescriptor `0xB080A4` の連鎖と
  3箇所の store を確認した。
- `FUN_0045D5F0` の caller は4件に訂正する [確定]。ロード側 `FUN_00465860` は
  第10引数を0で渡すため thumb を読まず、thumb を読むのは `FUN_004610F0` のみである。
- `FUN_004E0F80` は `TESObjectREFR::SetModel` 相当で、`[this+0x3C]` を差し替える
  15系統の分岐を持つ [部分確定]。補助呼出しの正式名は未同定である。
- セーブ名の書式は
  `Save <counter> - <name1> - <name2>, Level <level>, Playing Time <HH>.<MM>.<SS>`
  [確定]。禁止文字の置換と重複時の ` #%d` 付加も確認した。
- counter は `FUN_00464AB0` の1呼出しにつき +1 のみで、dry/real の呼出しは排他
  [部分確定]。dry 発火経路を示す `0x200` 操作が静的に見つからず、2パス実行の有無は未確定。
- 旧版 F7 は `0x4301A0` 経由の `FindFirstFileA`、FILETIME変換、
  `SystemTimeToTzSpecificLocalTime` による16B時刻値 [確定]。比較関数は16件を特定した。
- `FUN_0045E6A0` の seek は初回 `SEEK_SET(0xD000)`、以降 `SEEK_CUR(0x4000/0x2000)`
  [部分確定]。実ファイル上のチャンク意味は `.ess` 取得まで未確定である。

新規残件は11件（`#84`）として管理し、実 `.ess` または実機確認を要する項目を分離した。
未確定事項は実装仕様へ昇格しない。

### §55.12 v317 v315残点追補（2026-11-07）

`tmp/re/v317_v315_residuals.md`（52,471 B、421 行、probe 12 本）の統合。
v315 §3 の N1-N9 を指定帯で再走査した。判定は [確定]7（N1/N2/N3/N6/N7/N8/N9）、
[部分確定]2（N4/N5）。全 probe は EXIT=0で、初回 selftest の差分5件は内容一致を
確認したうえで、続く2回の再実行で MD5差分0を確認した。実 `.ess` は不在である。

- `FUN_00465130` は quicksave caller `0x672F36` から `this=[0xB33B00]` で呼ばれる
  SAVEオーケストレータ [確定]。`open(mode=0)`、ヘッダ、12B書出しを行い、
  `pass2` の唯一の caller は `0x4651C3` で保存直前に実行される。従来の
  「LoadGame pass2」という呼称は誤りとして訂正する。
- 保存ライタ自身による changeFlags bit3 の直接操作は0件 [確定]。file bit3 は、
  tail非0時の pass2 skip 後の直接書出し、または tail==0時の `0x4535A0` 経由
  （CELLは入力を通し、非CELLは `0x5F0310` で再合成）の2経路でのみ現れる。
  bit3単独 entry は pass2 で削除され、書出されない [部分確定]。
- 保存側の bit7 分岐は0件 [確定]。実在する formatter 第3ゲートは
  `0x458771` の `CHANGE_ACTOR_BASE_FULLNAME`（form type `0x23/0x24`）で、
  formatter の `jns` 件数は3から4へ訂正する。`SaveGame+0x18` の bit7 は
  `0x463966-0x4639A9` の一時ラッチとして扱われる [部分確定]。
- N8 の tail再発行式は、旧 tail から `0x1C` byte、bit31時は `0x2C` byteを除去し、
  bit23時のみ4B keyを挿入する形で alloc と一致する [確定]。除去領域の実データの意味は
  `.ess` 照合まで未確定である。
- N9 の型ゲートは form type `{0x32,0x33}` 入口から bit29→22→21→20→19→18
  （Trespass）へ連鎖する [確定]。同じ bit18 は form type `0x31` では
  `CHANGE_DOOR_OPEN_DEFAULT_STATE` を意味する二義的フラグである。
- `0x459950/0x459990` は `[+0x74]/[+0x78]` の payload参照ID解決ヘルパ、
  `0x5F0310` は vtable `+0x4C` getter を使う述語構造まで確定したが、
  正式名称は未同定 [部分確定]。

新規残件は11件（`#85`）として管理する。tail delta の実データ、保存レコード `+9` byte、
`FUN_0045BB30` の副作用、`0x463700`/`0x460BC0` の bit7ラッチ、各 helper の正式名は、
実 `.ess` または追加の限定静解析が必要である。推測で実装仕様へ昇格しない。

## §56 残件6テーマ最終解析 統合（2026-10-17）— 戦闘FEBF0 / 音響 / Sleep/Jail / menu式 / Container / GMSTローダ

本節は 2026-10-17 の子セッション群（Wave 3）による残件最終解析 6 本を統合したものである。一次成果の全文・証跡・スクリプトは `tmp\re\` の各 md と `s56_*` 群（md 6 本 + txt/py 多数）にあり、本節は要点と既存記述の訂正を示す。§55 までの記述と矛盾する場合は本節（および各 md）を優先する。

### §56.1 戦闘テール — FUN_005FEBF0 全解読と Fatigue/KD/KB の定量式 ? s56_combat_residual.md

- 全体像 [確定]: FUN_005FEBF0 = 戦闘ヒット解決本体。呼出規約 this(ecx)=edi=攻撃側 Actor / arg1=int フラグ / arg2=esi=被害側 Actor / arg3=REF(武器) / ret 0xc。被害側適用は末尾 `esi.vt+0x3A8(edi, 0)` → 0x5FE380(this=被害, attacker=edi, 0) で閉じる。双子関数 0x5EDEC0 = Actor vt+0x3B0。
- KD 抽選 (0x60024F〜0x60028E) [確定]: `v0 = ftol([esp+0x5c])`（0x9828C0）、`x1 = 0x5F4880(esi, v0)`、`res7 = esi.vt+0x284(7, x1)`（AV7=Luck 経由）、`res3 = esi.vt+0x284(3, x1)`（AV3=Agility 経由）→ `call 0x5475D0`（cdecl 4 引数、caller 後始末 `add esp,0x10`）→ `[esp+0x17]` = KD フラグ。
- 自動 KD [確定 0x600248]: `[esp+0x3c]==0.0` かつ Fatigue(AV 0xA) ≤ 0 のとき KD フラグ=1。
- マークスマン Perk [確定 refs]: スキル rank≥3 かつ `rand()%100 < iPerkMarksmanKnockdownChance(0xB37240=5)`（ref 0x60032D）→ KD。rank==4 かつ `rand()%100 < iPerkMarksmanParalyzeChance(0xB37248=5)`（ref 0x60034F）→ パラライズ優先（KD フラグ=0）。
- 死亡/Health 比 [確定 0x6003F0]: vec3 コピー → `[ebx].vt+0x2F0(esi)` → **KD フラグ=0 クリア**。`esi.vt+0x284(8)`（AV8=Health）比 = ダメージ([esp+0x18])/Health([esp+0x40])。
- スピーク / スタッガー [確定]: `0x5FC090(edi, esi, [esp+0x64])`（スピーク可否, ret 8）→ 実行 `(esi==0xB333C4 ? Player : esi).vt+0x308(edi, 1, 1)`。スタッガー = `[esp+0x17]!=0 && esi.vt+0x19C()==0 && 0x6131D0(esi, edi, 0)`。スピーク抽選 GMST: fCombatSpeakHitThreshold(0xB36F58=0.10) ref 0x60044D / fCombatSpeakHitChance(0xB36F50=0.35) ref 0x600478。
- アーマー軽減 [確定/一部推定]: `0x547260(...)` で AR 系数、`factor = min(AR/100, fArmorRatingMax=1.0 @0xB36EA0)`、`damage *= (1−factor)`。
- パワーアタック / ブロック反撃 [確定 0x5FFF40]: `bl=[esp+0x74]`（パワーアタック）。HandToHand(AV 0x11) rank≥2 → 直行、rank<2 は 4 ゲート後 Block(AV 0xF) rank≥2 で `rand%100 ≤ iPerkHandToHandBlockRecoilChance(0xB37250=25)` → `0x5F4F00(edi)`（ブロック反撃）。続く `esi.vt+0x398(...)` = 0x5EE760 = ブロックダメージ適用 [推定]。
- 終端チェーン (0x600528〜0x6005E7) [確定]: (1) `0x7EB010(1)`; (2) ebp=[esi+0x58]（被害プロセス）; (3) ブロック成立時 `[esi+0x58].vt+0x44C(entry)`（HighProcess 実体 0x651D60 = `[proc+0x164]` 効果マスク再計算、`mask & arg2 != 0` bool, ret 8）→ `0x679340(0xB3BD00, 8, esi)`（bhkWorld 系キュー）; (4) `esi.vt+0x3A8(edi, 0)` = 0x5FE380 被害適用; (5) 0x6005C0〜0x6005E7 ループ: `[edi+0x58].vt+0xEC(1)` 武器 REF → `[+8]` → `byte[+0x90]` = weaponType → `0x6AF880(edi, 0.0f, 0.0f, 0, weaponType, −1, −1, 0, 0)`（9 引数直呼び）→ loop。
- 0x600379〜0x6003F0: 武器アニメ種別判定（`0x4FBF90` 文字列コピー + fstrcmp → `0x470720`→`0x51AA00`、無し=0xFF）、`[esp+0x1f]` 等へ。`0x5F1910(this, int av)` = AV int 化ヘルパー（内部 0x5EAD00 → float → ftol、ret 4）。
- 0x5F4880 [確定本文/用途推定]: `(v!=0 ? GetAV(0xA=Fatigue)/v : 1.0)` = 疲労比供給。KD の x1。
- Fatigue 式 [確定]:
  - 攻撃コスト 0x547560: `cost = dmg×fFatigueAttackWeaponMult(0.1) + fFatigueAttackWeaponBase(8)`; パワーアタックで `×fPowerAttackFatiguePenalty(5)`。弓/杖（武器アニメ 4/5）は 0 扱い（呼出元 0x5E405E）。
  - ブロックコスト 0x547590: `cost = skill×fFatigueBlockSkillMult(−0.04) + fFatigueBlockSkillBase(5) + x×fFatigueBlockMult(1.0) + fFatigueBlockBase(0)`（呼出元 0x5F5C46）。
  - カーブ 0x547F00: `fFatigueBase(1.25) − (1−x)×fFatigueMult(0.5)`。0x547F20/40/60 = Return/Run/Jump 系。GMST は 0xB36FD8〜0xB36FF8 / 0xB37530〜0xB37568。
  - 適用 Actor.vt+0x2C4 = 0x5F3870（唯一本体、caller 0x65FF30）: arg3(byte) を必ず 0 クリア、newVal = current - x clamp、leq 0 で死亡。アーマー Perk 係数: rank≥2 ×0.5（fPerk*Journeyman 0xB37500/08）、rank==0 ×1.5（fPerk*Novice 0xB374F0/F8）。【2026-10-22 訂正: 旧表記 FUN_004F3870 は VA 誤記。正しくは 0x5F3870 (Actor.vt+0x2C4) HP適用経路】
- KD 式 0x5475D0 [確定]（(a1,a2,x,dmgInt) 4 引数）: `D = clamp(a1 + a2×fActorLuckSkillMult(0.4) + iActorLuckSkillBase(−20), 0, 100)`（0xB37388/0xB37390）; `P = 0x547F00(x) × D`; `T = dmgInt×fKnockdownDamageMult(−3.0) + fKnockdownDamageBase(0.0)`; `chance = min(T/P, fKnockdownChance(0.25))`; `roll = (0x47DF80(0) % 100)/100.0`; 成立 = `roll ≤ chance`（FPU 分岐分類済み）。dmgInt は負値（疲労減量系）前提 [推定]（正だと chance 負で常に不成立）。
- KB 式 0x547690 [確定]: `KB = (dmgInt×fKnockbackDamageMult(10) + fKnockbackDamageBase(50)) × (fKnockbackAgilBase(1.0) + fKnockbackAgilMult(−0.008) × (D/fCurve(x)))`。呼出元 0x50EB5F / 0x5FFFE2。fKnockbackForceMax=512 @0xB36FC8（0xB36FA8〜C8）。
- vt スロット整合 [確定]（§51.11 の +0x3A8 適用スタブ問題の解消）:
  | クラス | +0xA8 | +0x3A8 | +0x3AC | +0x3B0 |
  |---|---|---|---|---|
  | Actor | 0x69D990（no-op, 18 vtable 共有） | 0x5FE380（被弾適用） | 0x5FEBF0（本体） | 0x5EDEC0（双子） |
  | Base/LowProcess 既定 | 0x60D010（no-op ret 0x10） | 0x68F970（no-op ret 4） | 0x60D080（=100.0f） | — |
  | HighProcess (vt=0xA71814) | 0x631BE0（4引数レコードファクトリ ret 0x10） | 0x6349D0（1引数 setter: [proc+0x184] 代入） | 0x655FE0（攻撃キュー評価→min(acc×100,100) [推定: 攻撃力評価値 0..100]） | 0x631C50（1引数検索） |
  | MiddleHighProcess (vt=0xA72964) | 0x69D990 | 0x6349D0 | 0x655FE0 | 0x631C50 |
- 0x6AF880 [確定]: **vtable に一切存在しない**（全走査 0 件）。E8 直呼び 9 箇所（0x5F06E8, 0x5F0726, 0x5F9DC3, 0x5F9DF6, 0x5FCD1D, 0x5FEC95, 0x5FFB89, 0x5FFCE5, 0x5FFD61）のスタンドアロン 9 引数「武器影響ヘルパー」。→ **「vt+0xA8 / vt+0x3A8 と 0x6AF880 の不一致」はこれで解消**。
- 残件 [未確定]: 0x655FE0 の用途（評価値）は推定 / 0x600581 の +0x44C 呼出引数数（push 8 が arg2 の最有力解釈、実測は push eax 1 個）/ 0x5475D0 の dmgInt 符号 / 0x5F4880 第 1 引数規約 / 0x5F1910/0x5EAD00 の丸め仕様 / F6540 境界（0x5F6617 に fDetectionNightEyeBonus 0xB37A50=3.0 → 0x5F6600 以降は検出系の可能性）/ FEBF0 ローカル [esp+0x3c/0x5c/0x64/0x74/0x1e/0x1f/0x20] の書込元 / FEBF0 内 ebx 同定 / 0x5FCBxx-0x5FCEB0 受信者 / 推定名のみの関数群（0x5F4F00, 0x5F4E10, 0x5FC2B0, 0x5FC090, 0x6131D0, 0x5F0EE0, 0x5EE760）。

### §56.2 音響残件 — フェード型 3/7/8・region 型値・music 状態機械 ? s56_audio_residual.md

- 数値ヘルパ [確定]: `0x9828C0 = _ftol2`（f64→int32 ゼロ方向切り捨て; SSE2 は cvttsd2si、x87 は fistp+制御語 0x0C00、範囲外 0x80000000。GT フラグ [0xBAABE0]）。`0x9828DC = _ftol2_sse`（cvttsd2si 直接）。`0x986CD0 = log10`（fldlg2+fyl2x; SSE2 は 0x9970F0 へ分岐; GT [0xBAABDC]）。
- log10 呼出全数（音響域 5 箇所）[確定]: 0x58C802 / 0x6AA253（mB 変換）/ 0x6AEC06（型8）/ 0x6AECF0（型7）/ 0x6B6FC3（距離減衰 0x6B7340 内）。下限クランプ `[0xA785E8]=1e-5`。
- フェードリスト [AM+0x308] 構造 [確定]: オブジェクト {+0=vtable, +4=head}、ノード 20B {+0=next, +4=link, +8=payload}、payload ctor 0x6AA590 = `{+0=int type, +4=int formID, +8=int startTick, +0xC=int endTick, +0x10=float 0.0}`。
- 生成 API FUN_6AB8D0(AM, formID, fadeOut, durationMs) [確定]: `bSoundEnabled([0xB16178])==0` なら 0。`end = now([0xB33EA0]) + ms`; `type = fadeOut!=0 ? 7 : 8`。生成サイト: 0x6AF105/0x6AF1??/0x6AF553（region fade-in 5000ms, 型8）/ 0x6AF3C4（region 離脱 fade-out 5000ms, 型7）/ 0x6AC554（全停止 FUN_6AC210, sec×1000）/ 0x6ACB59・0x6ACB92（型3）。
- 型 8 = フェードイン [確定 0x6AEB58]: 対象を [AM+0x300] から検索、未再生なら `[sound+0x46]=0x2710`（-100dB）+開始。途中 `elapsed = 1−(end−now)/(end−start)` で `v = trunc(−2000×log10(elapsed))` → clamp ≤10000 → `0x6A90C0(sound, v)`。完了で `[sound+0x46]=0`+ノード破棄。
- 型 7 = フェードアウト [確定 0x6AEC7E]: `ratio = (end−now)/(end−start)` で `v = trunc(−2000×log10(ratio))` → clamp ≤10000。`now≥end` または `[sound+0x46]≥0x2710` で `0x6B6AC0`（停止=DMO Stop+SetPosition(0)）+ノード破棄。
- 型 3 = 発音予約 [確定 0x6AED41]: 生成元 FUN_6ACAB0（`or [sound],0x200`; payload {3,id,start,0,0}; start は `[AM+0xA6]!=0` で now+arg2 / ==0 で −arg2）。呼出元 thunk 0x6B71F0 → 外部 0x59860D / 0x5F77AC / 0x5F77FE [推定: 水中関連]。処理: 負 start を絶対化 → start−20ms まで待機 → 対象取得 → `|diff|>45ms/125ms` で **"Voice was off by %i milliseconds, attempting to correct"（0xA771F4, 0x40FEC0）** + 位置補正（GetCurrentPosition vtable+0x10 → SetPosition vtable+0x34）。`[AM+0xA5]`（水中）≠0 で type&0x1000 → 無音化、`fUnderwaterFrequencyDelta([0xB161B8])` で周波数再設定（0x6B6B20 vtable+0x44）。最後 `~0x200` 解除 → `0x6B6E60(sound, type&0x10)`、`type&4` → `|=0x100`。one-shot。
- FUN_6AC210 = StopAllSounds(fadeSeconds) [推定名]: `[AM+0x304]`（第 2 のサウンド map）全走査 → `fadeSeconds>0.1` なら型 7 でフェード停止、≤0.1 は即時停止。
- FUN_6AE0A0(AM, formID, type, byteFlag) [確定]: `[AM+0x300]` 既存 & byteFlag==0 → 既存返し。新規は `0x4473F0` で TESSound 取得 → `[form+0x3C]&0x10` なら type|=0x10 → `"data\sound\"+name` 構築 → `0x6AC610(AM, out, path, type, formID)` → `0x6B6DC0` 生成。wrapper 初期化: 音量 1.0、min/max 距離 = form[+0x38]×5 / form[+0x39]×100。
- 型値 [確定(機械的)]: 0x1011 = region 2D アンビエント（bit 0x1000|0x10|1、`[entry+0x3C]&0x40` かつ `&0x10`、再生中は型8 5000ms で持続）/ 0x1101・0x1102 = region 3D 音（bit 0x100|1/2、`&0x40` の有無で使い分け）/ 0x101・0x102 = NPC 通常 / 0x121・0x21 = 0x20 系 / 0x12 = 2D 単発 / 0x4102・0x410A = Magic 系（0x4000 カウンタ）。
- **region 音（0x1011/0x1101/0x1102）は music 状態フィールド [0x2E8]〜[0x2FC] を一切触らない** [確定]。region 楽曲切替は別経路（0x6AEEC4 以降 → 0x4CAD00 → FUN_6ACD10 / FUN_6AD030 内再発行）。
- music 状態機械 [確定] フィールド: AM+0x2E8=開始時刻 / +0x2EC=開始+1700ms / +0x2F0=現在音量(適用値) / +0x2F4=目標音量([2F8] のキャプチャ) / +0x2F8=設定音量 / +0x2FC=保留曲 ID / +0xB0=現在曲 ID / +0xDC=状態ビット(0=ロード済,1=DM 再生中,2=?,3=切替待ち pending,4=フェードイン進行) / +0xC8=region 走査 500ms スロットル / +0xA5=水中フラグ / +0x1E4=現セグメント名 / +0x74=DM Performance。
- FUN_6AA1A0(vol, save) [確定]: vol を [0,1] clamp → save で [2F8]=[2F0]=vol → `[0xB3C0EC]!=0` なら vol=[0xB16188]=0.6 → ×master[AM+0xB8] → `[0xDC]&1==0` なら return → `v²<0.01` で `−10000mB`、他 `mB = trunc(2000×log10(v²))` → DM vtable+0x1C。
- FUN_6ACD10 = 曲開始/切替 [確定(構造)]: [2E8]=now / [2EC]=now+1700。再生中の同 ID は return、異 ID は [2FC]=id・[2F4]=[2F8]・bit3 立て。未再生は即ロード（SetSearchDirectory→LoadObjectFromFile vtable+0x34→[0x1E4]、bit1、0xB0=id、0x6AB420 開始）。
- FUN_6AD030 = 毎フレーム楽曲ディレクタ [確定]: bit3 pending は `[2F0] ≤ 0.05` まで減衰待機 → 切替。bit0 無し & 条件成立で region 楽曲起動（0x6ECC80/0x44A270/0x4CAD00 → FUN_6ACD10(id,0,1.0)）。定常ランプ: `diff=| [2F8]−[2F0] |`、`diff < 0.02f`（0xA57604）→ 即 snap、他は **±0.02/tick**（0xA73E80 = 0.02 f64）→ 0x6AD91B commit → 0x6AA1A0([2F0],0)。末尾 `[0xDC]&0x1A==0` なら現曲再発行（0x6AD950）。
- ハンドラ共通ヘルパ [確定]: 0x6B6AF0=再生中判定(GetStatus bit0, +0x24) / 0x6B6AC0=停止(+0x48,+0x34) / 0x6B67E0=[ecx+0x50] getter / 0x6B6B90=GetFrequencyRatio(+0x20) / 0x6B6B20=SetFrequency(+0x44) / 0x6B6E60=再生/停止制御(+0x34,+0x30) / 0x6B6F20=音量適用(+0x3c clamp→master→mB) / 0x6A90C0=attenuation `[sound+0x46]`（0=フル, 0x2710=−100dB）設定。
- グローバル [確定]: [0xB33398]+0x24=AudioManager（296 refs）/ 0xB3C0F0・0xB3C214=AM ポインタ / [0xB33EA0]=ゲーム時刻 ms / [0xB3C0EC]≠0 で楽曲音量 0.6 固定 / [0xB3C210]/[0xB3C20C]=生成カウンタ / [0xB16188]=0.6 / [0xB16190]=1.0 / [0xB161B8]=fUnderwaterFrequencyDelta=0.0 / [0xB161D8]=フェード秒 4.0（0..10 clamp）。
- 残件 [未確定]: AM+0xA6 の絶対/相対分岐の正確な意味 / FUN_6AD030 序盤 0x6AD030-0x6AD260 の bit2 周辺 / FUN_6ACD10 第 2 引数（観測 0 固定）と (2×[2F0]−1)×[2F8] カーブ遷移 / type bit 0x20 の意味（0x21/0x121 のみ）/ [0xA785E8]=1e-5 クランプ適用箇所の最終確認 / 0x65A9C6・0x65AC82 の 4 push 型呼出 / FUN_6AC210 正式名と呼出元一覧。

### §56.3 Sleep/Jail 完全化 — 「双子」の解決と menu 起動ファミリ ? s56_sleep_tail.md

- 旧「双子 0x670AF0」問題の解決 [確定]: **0x670AF0 は関数先頭ではない**。0x670AEC `call 0x42B430`（E8 3F A9 DB FF）の命令途中であり、旧セッションの misaligned 逆アセンブルが起源。真の関数は 0x670700-0x670C95（ret 0x670C95 + int3）。E8 走査: [0x670600,0x670CA0) への呼出 0 件、0x670700 への唯一の入口は **0x671600 の jmp**。
- menu 起動ファミリ（共通ガード `0x582160(0,1)` → [0xB3A6E0][+0x1C]/[+0x68] 非0 → trait 0xFAE==2.0 → 対象メニュー未存在時のみ起動）[確定]:
  | 関数 | 対象メニュー | 遷移先 | 呼出元 |
  |---|---|---|---|
  | A 0x57B420 | 0x3F4 SleepWaitMenu | 0x5D6D20 ShowSleepWaitMenu | 0x4AEA28（§5 監獄ハンドラ内）, 0x672D6F |
  | B 0x57B4C0 | 0x3F4 | 0x5D6A10（クローズ） | [推定] |
  | C 0x57B560 | 0x3F5 PauseMenu | 0x5BDA90 | 0x580CF2, 0x583834 |
  | D 0x57B600 | 0x3F5 | 0x5BDCD0 | 0x57CCA3 のみ |
  | E 0x57B6A0 | 0x3F6 LockPickMenu | 0x5AF440 | 0x5AF440 先頭 GetMenuByID(0x3F6) 確認 |
  | F 0x57B740 | 0x402 BookMenu | 0x5962C0 | 0x5962C0 先頭 GetMenuByID(0x402) 確認 |
- 0x5BDCD0 = **PauseMenu 再表示（1 秒待ち・通知付き）** [確定]: ワンショットフラグ [0xB3B740] を 0x5DDCD0 で消費 → 通知 `0x579C10([0xB38C00],...)` → **timeGetTime ループで 1000ms 待機**（[0xA280D0] 関数ポインタ）→ `0x4EBAE0(1)` → GetMenuByID(0x3F5) → tile trait `0x58CEB0(menu,0x1772,2.0)` → `jmp 0x584740`（表示）。呼出元 3: 0x58381D（再表示）, 0x5BDEE1（ハンドラ case3）, 0x5BDFD2。
- 0x5BDA90 = PauseMenu を XML からロードして表示（pause_menu.xml 0xA6988C）[確定]: メニュー列の trait 0xFA5==6008.0 検査 → 既存 0x3F5 close → `0x590420(ui, 0xA6988C)` → vt+0x34==0x3F5 検証 → **UI サウンド 0x57DE50(2)** → 必須フィールド 5 検査（欠落 "..." エラー）→ trait 0xFAB 設定。呼出元: 0x6738B3（[0xB33B00]・フェード [0xB15018] を扱う遷移系 [推定]）+ jmp C。
- 0x3F5 = PauseMenu [確定]（RTTI 0xB132FC `.?AVPauseMenu@@`）。イベントハンドラ 0x5BDE70（ret 8）switch: case3→0x5BDCD0 / case5→0x5BD9F0 / case4→0x5BD9F0+0x5D39A0 / case7→+0x5BD680 / case8→msgbox `0x579C10([0xB38C98], cb=0x5BDDE0, ...)`。callback 0x5BDDE0: ui コマンド 2 → LoadingMenu 進捗+ `[0xB33398][1]=1`; 3 → tile フラグ+ `[0xB33398][0]=1` [推定-強: セーブ/ロード確認系]。
- **0x66F420 = 睡眠/待機の実行（Sleep/Wait executor）** [確定-強]（**§55.3 の「セーブ/ロード切替クリーンアップ」説を訂正**）: guard player vt+0x25C → `[0xB13228]!=0` で autosave `0x466B70([0xB33B00])` → `[player+0x12C]=1`（ビジー）+ベッド/アニメ処理 → 時間計算: GameSetting `0x46B250(0x3A)`（TimeScale）→ `fdivr [0xA2F938]` → `fmul [ebp+0x24]` → `0x9828C0` round → **`[esi+0x590]` = hours**、**`[esi+0x594] = 0`**（睡眠 0 / jail 1）→ LoadingMenu 進捗 0x578E90 → ループ（0x57B950 進捗 + 時間前進 + justice 更新群 0x677EC0/0x674200/0x673E90/0x673C10 + 0x5F2530/0x5F25F0/0x5F2720(player, 2.0)）→ ドア/参照処理 → **`0x66F370(player, refPos, playerPos, ...)` 配置** → 起床処理（0x5E6D70, vt+0x304, 0x602050; 非ベッド時 `0x57ACC0([0xB38B50],0,1,...)`）→ **SUDG クリアループ** → 末尾 `[player+0x12C]=0`, 0x679A70(0xB3BD00), vt+0x2EC, free [esi+0x764]/[esi+0x760]。唯一の呼出元ラッパー 0x5B8F5B-0x5B8FBC。
- **0x670700 = 刑期執行（Serve Jail Time）** [確定-強]（0x670700-0x670C95）: `days=[esi+0x608]` → **`hours = days×24` → [esi+0x590]** / **[esi+0x594]=1** / `[esi+0x658] += days`。`while [esi+0x590]>0: 0x65F770(player)`（1h ずつ前進）。**10 日キャップ**（0x6707E8: `days=min(days,10)`）。日数ループ: `rand()%21` → idx<12 なら +`rand()%10` → idx∈[12,32)、`skill=0x446AF0([0xB33A98], 0x565C50(2,idx))` が ≤1 ならスキップ、idx∈{0x1E,0x1F} は +1 / 他は −1、`[esi+0x608]--`。後半: 牢屋ドア解放 → **`0x66EAF0(player, pos)` で jail マーカーへ teleport（0x670B2D）** → 向き反転（vt+0x250 × −1.0 [0xA3D360] → vt+0x254）→ メッセージループ: idx 0xC..0x20 の delta 非 0 を `0x565C50(2,idx)` で集め、**sprintf `"%s %s %s %s by %d.\n"`（0xA73E60）** → `0x579C10([0xB38CF0], buf, 1, 0, ...)` 表示（[0xB383A8]=増加語 / [0xB383B0]=減少語、実行時初期化）→ **SUDG クリアループ**（§55.3 の Sun Damage dynamic_cast 0x9832E6 部分は jail/sleep 共通クリアループとして本関数でも確定）。
- 対照表 [確定]:
  | 項目 | 0x66F420（Sleep/Wait） | 0x670700（Jail） |
  |---|---|---|
  | hours 源 | GameSetting TimeScale（0x46B250(0x3A)） | days×24（[player+0x608]） |
  | [player+0x594] | 0（0x66F7DF） | 1（0x670738） |
  | autosave | [0xB13228] ガードで 0x466B70 | なし |
  | 進捗 UI | LoadingMenu 0x578E90/0x57B950 | なし |
  | スキル変動 | なし | ランダム劣化ループ（最大10日分）+ メッセージ |
  | 移動 | 0x66F370 でベッド配置 | 0x66EAF0 で jail マーカーへ teleport |
  | 起動 | ラッパー 0x5B8F5B → E8 | msgbox OK（command=1）→ 0x671600 → jmp |
- 0x671600 = msgbox OK コールバック [確定]: ui コマンド消費（1=OK）→ `jmp 0x670700`。find_dword = 0x4AE979（0x579C10([0xB38B30], 0x671600, 1, ...) の第 2 引数）。
- ベッド/監獄ハンドラ 0x4AE8C0 [確定: 先頭・主要分岐]（`sub esp,0x10; push esi; push edi`、ret 0x14）: arg1 を Actor cast → `vt+0x18C(actor)!=0` → 0x4AEB0F 分岐（未解析）→ 位置系 → `byte[esp+0x16]>=0xA` → 0x4AEAA8 分岐（未解析）→ `0x65DA50(actor) && player[0x610]==0` → serve-time msgbox（cb 0x671600）→ それ以外 `0x6605A0`/`0x4D8B90`/`0x6773B0`(jailSys)/`0x4DB6B0`/`0x4DE770` → 不可なら sNoWaitInJail 系 msgbox → 可なら `0x676EE0` → **`0x57B420(1)` = ShowSleepWaitMenu 起動（0x4AEA28）**。find_dword = 0xA41DE8（ディスパッチ表エントリ [推定]）。
- 0x670CA0(player, bool) = jail enter/exit [確定-強]: arg==0: 向き反転 → `0x675D50(0xB3BD00, esi, 0)` → `[esi+0x12C]=1` → `0x65FDA0(esi)` → `0x675E90`。arg!=0: `[esi+0x12C]=0` → 復元 → `0x66EAF0(player,pos)`（0x670F26）→ `0x6765F0(0xB3BD00, [0xB3BAD0], 0, 0)`。呼出元: 0x50B600（push 0, "Go to jail" 確認 cb [推定-強]）/ 0x5822BD（push 1）。
- 0x6701B0 [確定-強]: exit 系復元（[esi+0x12C]=0, [esi+0x738]=0, clear [esi+0x608]/[0xB3BAD4]/[0xB3BAD0], [esi+0x610]=0, [esi+0x200]=1, 最終的に [esi+0x608] を float 計算値から復元）→ ロード時の刑期復元 [推定-強]。呼出元 0x5822A0（push 1）。
- 0x5056F0 = **スクリプト関数 "AdvancePCLevel"（別名 "AdvLevel"）の実装** [確定]: `cmp [0xB333C4],0` → `call 0x5ACE20`（LevelUpMenu menu 0x403, levelup_menu.xml 0xA69B88）→ `mov al,1; ret`。E8 呼出元なし、参照はデータテーブル 0xB0EA20 のエントリのみ。0x5ACE20 の E8 呼出元 3: 0x5056F9（本関数）/ 0x5822F5（[esi+0x110] 変化時）/ 0x671C36（[ebx+0x1DC] と [0xB14E88] ガード）。
- スクリプト関数テーブル構造 [確定]: 0xB0E980 から **0x28 バイト間隔**: `{ name*, alias*, id(u32), help*, flags(u32), struct*(u32), impl*(code), dispatcher(0x4FDE30), helper*(code/0), 0 }`。dispatcher 0x4FDE30 = 全エントリ共通 VM トランポリン（sub esp,0x230 + SEH）。例: "AdvancePCSkill"/"AdvSkill"→0x50D020（0xB0E9E0）/ "AdvancePCLevel"/"AdvLevel"→0x5056F0（0xB0EA08, impl ポインタ @0xB0EA20）/ "HasMagicEffect"→0x505710+helper 0x4F8300（0xB0EA30、デバッグ文字列 "Has Magic Effect >> %0.2f" 0xA49570 で実証）/ "GetDoorDefaultOpen"→0x5057D0+0x4F57A0 / "SetDoorDefaultOpen"→0x50C430。
- 0x65F770 = **「1 時間進める」ヘルパー** [確定-強]: `0x6AC3D0([0xB33398]+0x24)`, `0x699DA0(player+0x5C)`, `0x4029D0([0xB332E0])` の時間値を `fdivr [0xA2F938]` して `0x673B00` get → fadd → `0x673B10` set。その後 [0xB14E4C] ゲート下で justice 系更新（0x677EC0/0x674200/0x673E90/0x673C10）。
- その他 [確定]: 0x671620（player 更新）内 0x67168D → `0x6768C0`（jail ドア近接チェック、player[0x115]）。0x66EAF0 teleport 出現 3: 0x670B2D（jail 執行）/ 0x670F26（exit）/ 0x67108F（未特定）。
- 残件 [未確定]: [0xB383A8]/[0xB383B0]（実行時初期化、静的解決不可）/ 0x670CA0 終端（0x670F4x）と 0x67108F の所属 / 0x4AE8C0 未読分岐（0x4AEAA8, 0x4AEB0F, 0x4AEA3A/5F/84）と 0xA41DE8 表全体 / 0x6738B3 の関数名 / [0xB13228]（bSaveOnTravel 系）の意味（refs 11）/ "no teleport on the interior jail marker" 系文字列（0xA73DF0）の参照コード / 0x4FAE80 の完全仕様 / [0xB14E88]・[ebx+0x1DC] の正体。

### §56.4 menu XML 式評価器 — onlyif 真偽と裸表記の確定 ? s56_xml_onlyif.md

- 真理値エンコーディング [確定]: **真 = 2.0f / 偽 = 1.0f**（定数 0xA379B4=2.0、1.0 は fld1）。論理演算: and 0x58C613 / or 0x58C651 / not 0x58C4B5（op1==2.0→1.0、他・NaN→2.0）/ neq 0x58C68F / eq 0x58C539 / gt 0x58C4DD / gte 0x58C50B / lt 0x58C595 / lte 0x58C567。登録値: `&true;`=2, `&false;`=1, `&generic;`=−1（0x58A230-0x58A2A0）。
- **onlyif 0x58C798** [確定]: `fcomp op1` → `test ah,0x44; jp` で分岐 — **op1 == 2.0f のときのみ acc 維持、それ以外（1.0・5.0・NaN 等すべて）は acc := 0.0**。
- **onlyifnot 0x58C7B6** [確定]: **op1 == 1.0f のときのみ acc 維持、それ以外は acc := 0.0**。NaN は fcomp の unordered で `jp` 成立 → 0.0 上書き。
- 訂正 [重要]: **§51.4/§52.6 の「成立 1.0 / 不成立 2.0」は反転で誤り（正: 真=2.0/偽=1.0）**。§51.5 の「unordered 判定」も誤り（jp は「等しくない」= op1≠2.0 で 0 上書き）。§52.2 の「NaN → 2.0/1.0 上書き」も誤り（**上書き値は常に 0.0**）。§52.9(a)「偽で 0.0 上書き」は正。
- 評価器モデル [確定]: 本体 0x58BEE0（thiscall, ecx=node）。ループ先頭 0x58C31D/0x58BFB4 で必ず ST0=2.0/ST1=0.0 再設定。dispatch 0x58C33E→0x58C411（jump table 0x58C998、token−0x7D2 が 0..0x19）。ノード: +4=acc / +8=子評価値 / +0xC=token / +0x10,+0x14=兄弟チェーン / +0x18=ID。
- 演算子 ID [確定]: copy=0x7D1 / add=0x7D2 / sub=0x7D3 / mul=0x7D4 / div=0x7D5 / rand=0x7D6 / user=0x7D7（ハンドラなし,"Unknown action enumeration" ログのみ）/ gt=0x7D8 / gte=0x7D9 / eq=0x7DA / lte=0x7DB / lt=0x7DC / min=0x7DD / max=0x7DE / and=0x7DF / or=0x7E0 / neq=0x7E1 / mod=0x7E2 / floor=trunc=0x7E3 / abs=0x7E4 / **onlyif=0x7E5 / onlyifnot=0x7E6** / ln=0x7E7 / log=0x7E8 / ceil=0x7E9 / not=0x7EA / ref=0x7EB。キーワード登録列 0x58A6F0-0x58A960。
- 実使用 [確定]: `<add><copy>40</copy><onlyif>&xbox;</onlyif></add>`（class_menu.xml:429）→ PC（&xbox;=1.0）で 0、Xbox（2.0）で 40。<xdefault> + onlyifnot は PC=1/Xbox=0（dialog_menu.xml:523）。
- 裸表記 stackingtype [確定+推定]: 登録は完全形のみ（`"&no_click_past;"`(0xA6AA8C)=102 @0x58A233 / `"&does_not_stack;"`=6008 / `"&mixed_menu;"`=0x67 / `&xbox;`=1 / `&xenon;`=1）。EXE に裸 `"no_click_past"` 文字列は存在しない（ヒットは 0xA6AA8D の 1 文字目のみ）。名前レジストリは**初字バケット式**（挿入 0x58A0A0、'&'→bucket 27、英字→1..26、'_'→第 2 コンテナ 0xB13BC4、配列 0xB3B0B0 28×16、要素 {+0=値,+8=名前}）。裸名 "no_click_past"（bucket 14）は登録に存在せず**名前解決失敗** [確定]。**実効値 0（stackingtype 無指定と同値）と推定** [推定]（解決失敗時は値 0 ノードとして評価、メニュー読込失敗の形跡なし）。
- コーパス [確定]: menus 全 89 XML 中 53 ファイルが stackingtype 使用、**裸形はちょうど 4 ファイル 4 箇所**: birthsign_menu.xml:3（no_click_past）/ ingredient_select_menu.xml:3（no_click_past）/ hud_main_menu(2).xml:3（does_not_stack）/ copy of main_menu.xml:3（no_click_past）。他は全て完全形。
- 移植指針: **裸形は PC と同じく 0 として扱う**のが正。移植先で「& 無しでも受ける」拡張をすると PC と挙動が変わる（hud_main_menu(2).xml は does_not_stack=6008 を期待していた形跡）。
- VideoDisplayMenu: **本 Wave では未着手**（任意タスク）。既知: vtable 0xA6DCCC、生成 case 0x3FB、`&VideoDisplayMenu;` 文字列 0xA6A7B0。
- 残件 [未確定]: `&token` → float の最終搬送路（ID≥0x2710 パス 0x58C063 → 0x589080 → memset 0x981630 → '_' 走査コピー → 0x983479 atoi までは判明、&xbox; がこのパスかの断定は保留。onlyif 結論には影響なし）/ 未解決トークン時のエラーログ or 0 ノード生成のどちらか / ln/log（0x7E7/0x7E8）の call 先同定、floor の [esp+0x20] の意味 / '_' 始まり第 2 コンテナ 0xB13BC4 の用途詳細。

### §56.5 ContainerMenu 全オープン経路 ? s56_container_residual.md

- 正規経路は単一ペア [確定]: ガード付きラッパ **0x57A8D0** → 合格時 `jmp 0x599EE0`（tail-call, 引数素通し）、不合格 `xor eax,eax; ret`。オープン本体 **0x599EE0**（menu 0x3F0 = ContainerMenu、XML `Data\Menus\container_menu.xml` @0xA69BA4）。
- F_57A8D0 ガード [確定]: `0x582160(0,1)`（UI マネージャ [0xB3A6E0] 取得; ctor 0x5802B0）→ `[[0xB3A6E0]+0x1C]!=0` → `[[0xB3A6E0]+0x68]!=0` → **`GetTrait([+0x68], "user0"(0xFAE)) == 2.0` 厳密一致**（不等・NaN は fail）。
- ライブ呼出元 4 [確定]: 0x59F2A1（`([esi+0x60],1,1,0)` Barter 起動, Player+0x124=1）/ 0x51D749（`(ebx,0,1,0)` F_51D600 末尾, Player ガード, "Merchant does not have enough gold." 0xA60E6C）/ 0x4B6A5F（`(edi,0,1,0)` F_4B6150 末尾, this==Player のみ）/ 0x524E94（`(eax,0,0,1)` アクティベート系）。デッド: 0x587722 → 0x599EE0 のみ。
- 同一ガード共有の兄弟ラッパ [確定]: 0x57A940 → TrainingMenu(0x404) / 0x57A9B0 → SkillMenu(0x408)（`0x5D6390(0,3)`）/ 0x57AA20 → ClassMenu(0x406) / 0x57B7E0 → close 0x40C 系（FindMenu(0x40C) Destroy + player+0x68 + 0xB3BD00 リセット + 0x5CA010(1)）。
- F_599EE0 フロー [確定]: (1) 先頭サウンド: formType 0x17/0x23/0x24 で `0x46B280("DRSBodyOpen" 0xA6B678)` → RTTI cast TESForm→TESSound → `0x6AE0A0(AM, formID, 0x121, 0)`; (2) FindMenu(0x3F0) 存在時 Destroy; (3) UI 取得 0x582160 + `[0xB3B27A]=0`; (4) 同一対象分岐: `[0xB3BAD4]`（現在開いているコンテナ）と比較 → **同一なら `0x492E70(Player 全転送, theft)` + sound 0x1D + メッセージ [0xB38B10] → return 0（全取得高速経路 [推定]）**; (5) 新規: `0x590420([esi+0x68], 0xA69BA4)` XML 生成 → vt+0x34==0x3F0 検証 → Tile/TileMenu + Menu/ContainerMenu cast（0xB13240/0xB13A74/0xB0A018/0xB13254）→ **必須 5 タイル non-null 検査**（NG "Container Menu Creation Failed... Are your menu and art resources up to date?" 0xA6B628）; (6) **バージョン互換: GetTrait("stacking"=0xFA5) vs f32 6006.0 (0xA69770) / f64 102.0 (0xA69778)** 一致時 SetTrait(0xFAB, [esp+0x14]); (7) trait 初期化: user1-4(0xFAF-0xFB2)=−2.0 / user5,6=0.0 / user7,8,9(0xFB5-0xFB7)=2.0; (8) 窃盗フラグ [0xB3B279]; (9) mode 初期化: `user8=1.0`(a4!=0), `user9=1.0`(loot), barter は user8=1.0 + NPC 付帯処理（0x448F40, Player+0x124=1, 0x52ED50(5,1), TESNPC cast, 0x6AC3D0, vt+0xDC）で user9 スキップ; `user7 = ([+0x64]!=0) ? 2.0 : 1.0` — **2.0=可視/1.0=不可視（loot で Haggle 非表示、barter で TakeAll 非表示）[推定→高確]**; (10) [0xB3BAD4] 保存。
- 窃盗判定 [確定: 分岐構造]: (A) loot のみ: `vt+0x190(target)` && `0x4D7F80`(type 0x23) && `vt+0x198(0)==0` → 窃盗=1 [推定: 生きた NPC スリ]。 (B) 全 mode: `0x4DB6B0(target)`（owner）非0 && `0x4DE770(target, Player, 1)==0` && `vt+0x190==0` → 窃盗=1 [推定: 所有者ありからの窃取]。フラグは転送 0x492E70・行アクティベート・TakeAll へ供給。
- slot[3] ハンドラ（0x59A400, 0x597B10 から `slot[3](menu, [0xB3B284], [0xB3B280])`, ret 8）[確定] ボタン id: 1-5=タブ直接 / **7,8**=前/次タブ（ftol 0x9828C0, 1..5 wrap, sound 6）/ **32**=TakeAll（`0x492E70(Player 全転送, theft)`, ftol→[0xB3B27C], `[0xB3B7D0]>0` で 0x607B90, sound 0x1D, [0xB3B278]=1）/ **33**=Exit（trait "alpha"=0xFA7=255.0, sound 2）/ **34**=Haggle（`0x422DC0(tile+0x44)` → `0x5BD080(&値, tile, 1)` NegotiateMenu）/ **42(0x2A)/43(0x2B)**=側切替（+0x64 トグル, sound 0xE, user7=1.0/2.0, user9=−9999999.0 リセット）/ **51(0x33)**=行アクティベート（Player 側=装備/使用 0x4D88F0; Container 側=取得: Gold(0xB35EC8) 即時 / count<[0xB38688] 即時 / 他は数量ダイアログ `0x5C05D0`; エラー時 "Merchant does not have enough gold."）。
- 転送コア **0x492E70(src, dst, theft, 0, 0)**（ret 0x14）/ グローバル: 0xB3B278/279/27A/27C（TakeAll/窃盗系）, 0xB3B280/84（slot[3] 引数）, 0xB13E94（数量, −1=未選択）, 0xB38688（数量閾値）, 0xB35EC8（Gold form）, 0xB3BAD4（現在コンテナ）。
- PlayUISound = **0x57DE50(id 1..0x23, jump table 0x57E0C0)** [確定]。使用例: 2=exit, 6=tab, 0xE=側切替, 0x1D=take。
- userN トレイト ID 表 [確定—バイトレベル]: **userN = 0xFAE + N**（"user0"=0xFAE @0xA6A3C0 … "user13"=0xFBB @0xA6A358、以降同型 user25=0xFC7）。同ブロック: "stacking"=0xFA5 / "string"=0xFDE / "target"=0xFC9 / "tile"=0xFCF / "alpha"=0xFA7 / "name"=0xBBA / "src"=0xBBB / "trait"=0xBBC / "value"=0xBB9 / "animation"=0xFEC。XML 側意味: user0=タブ index / user5=個数 / user6=gold / user7=側表示(1.0=player/2.0=container) / user8=TakeAll 可 / user9=Haggle 可 / user12=barter gold / user25=金アイコン。0xFAB = 版数チェック通過時の時刻書込 [推定]。
- 残件 [未確定]: 同一対象再オープン分岐の実機確認 / runtime メッセージ form 群（[0xB38B10], [0xB38568] 等）/ `+0x63`(a4) 特殊フロー 0x59ABEA-0x59AC6F / ガードの user0==2.0 の意味 / 0x422DC0/0x41E210 の float 内容 / 0x57ACC0（メッセージ表示）の正体 / id 0xFDF/0xFEB/0xFEA/0xFE9/0xFCC の名前文字列 5 件。

### §56.6 GMST ローダ — ESM 値の実行時適用を確定（v2、旧「幽霊差分」撤回）? s56_gmst_loader.md

- **結論 [確定]: ESM の GMST レコードは実行時に Setting 値へ書き込まれる。** 経路: レコード処理 0x44DCF0 → 型 3(GMST) は byte table **0x44E6DC[2]=01** → ケース **0x44E326** → EDID を manager **0xB35468** vtable slot9 **0x4A8040** へ → map **0xB35574**(=[0xB35468]+0x10C) を Find(editorID) → entry → slot4 **0x4A7D60** → kind 別書込。
- 書込詳細 [確定]: float(kind5)/int(kind3) は `0x4510E0` = `0x450C20(file, entry, 4)` が subrecord DATA 4B を **entry+0 へ直接読込**。string(kind6) は `0x4A7980` がヒープ複合ブロック再構築（細部 未確定）。kind 判定 `0x4A78D0(name[0])` = **editorID の接頭字で決まる**: 'f'→k5 FLOAT / 'i'→k3 INT / 'S','s'→k6 STRING / 他→k9 書込なし。
- entry = **8B 静的オブジェクト {value@+0, name@+4}**。起動スタブ（0x9D9xxx-0x9E9xxx）が registrar `0x41BAE0`(float) / `0x419A70`(int/str) で全 Setting を生成し map 0xB35574 に登録。ESM は**同じ entry の +0 を上書き**（registrar 再呼出なし）。
- manager 0xB35468 vtable 0xA4049C [確定]: slot4 0x4A7D60（entry 書込）/ slot9 0x4A8040（ロード設定）ほか。vtable は実行時書込（スタブ 0x9E06C5）。
- 読み側共有 [確定]: GetGS **0x513FC0**（kind3 `fild dword [entry]` / kind5 `fld dword [entry]`）、SetGS **0x514100**（kind3 `0x983479` atoi→mov / kind5 `0x985FB2` strtod→fstp）。ゲーム本体は slot アドレス直接参照: 例 **0x5E25B4 `fmul [0xB37B88]`**（戦闘）。
- 実証例 [確定]: fDifficultyDamageMultiplier 0xB37B88 — スタブ 0x9ED780 が **10.0** で初期化 → ESM の 5.0 で上書き → 戦闘 0x5E25B4 が fmul → **ユーザー実機の難易度最大 6 倍観測と整合（M=5.0 が効いている）**。difficulty 4 スロット: 0xB37B70 MinValue −1.0 / 0xB37B78 MaxValue 1.0 / 0xB37B80 DefaultValue 0.0 / 0xB37B88 DamageMultiplier。
- 書込系統の全数（v2）: (a) registrar（起動時既定値）/ (b) SetGS（コンソール・スクリプト）/ (c) エンジン リセット 0x4D568D（fSeenDataUpdateRadius 専用 2048.0）/ (d) null ダミー 0x403C06 / **(e) ESM GMST ロード [本発見]** の 5 系統。旧「4 系統のみ」は欠落。
- 「226 値相違」の機序 [確定]: 静的差分は**ロード後に ESM 値で置換される**。「実行時に到達しない幽霊差分」という旧 v1 結論は**撤回**。見落とし理由: (i) 書込先は map 値から実行時決定で即値 store が無い、(ii) slot 参照スキャンに映らない（汎用リーダ 0x450C20 内）。
- 記述子テーブル [確定]: 0xB05E00〜0xB06143 = 69 entries × 12B {id@+0, name_ptr@+4, sig@+8}（GMST=3）。0x46AF70(sig)→idx キャッシュ 0xB33C1C/20。スロット実体 1794 個一覧 = `tmp\re\s56_gmst_18_slotlist.txt`。
- dynamic 248（sKB* 等）も同経路で map 登録・同名 GMST で上書き [推定]。load order: 後ロードの ESM が最終 [推定]。
- 残件 [未確定/限界]: string kind 0x4A7980 の複合ブロック再構築の厳密仕様 / 0x44FEA0（subrecord 進行）の正確な意味（advance/skip）。

### §56.7 訂正一覧（本節による既存記述の更新）

| 箇所 | 旧記述 | 訂正 |
|---|---|---|
| §55.3 | FUN_0066F420 = セーブ/ロード/切替クリーンアップ [部分確定] | **0x66F420 = 睡眠/待機実行**（[確定-強]）。SUDG クリアループ部分のみ従来通り有効（jail 0x670700 と共通コード）。引用の「0x670AF0-0x670D7x」は misaligned（正: 0x670700-0x670C95） |
| §55.2 残件 | menu 0x3F5 / 0x5BDA90 / 0x57B600 / 呼出 0x670B00 との未解析 | 全て解消（§56.3）。0x3F5=PauseMenu [確定]、0x670700=jail 執行 [確定-強] |
| §51.14 残件 | 「ツイン 0x670AF0」 | 誤読。実体 0x670700（jail）+ 0x66F420（sleep/wait） |
| §51.4 / §52.6 | onlyif 成立 1.0 / 不成立 2.0 | **反転で誤り。真=2.0 / 偽=1.0** |
| §51.5 | unordered 判定 | 誤り。`jp` は「等しくない」判定で op1≠2.0（NaN 含む）→ **0.0 上書き** |
| §52.2 | NaN → 2.0/1.0 上書き | 誤り。**上書きは常に 0.0** |
| §51.11 | Actor vt+0x3A8 適用スタブの不一致 | 解消（§56.1）。+0x3A8=0x5FE380、0x6AF880 は vtable 非所属の 9 引数関数 |
| §55.6 / §50 GMST | 226 値相違（静的差分のまま） | ESM ロードで置換されると確定（§56.6）。旧「幽霊差分」撤回 |
| §55.4 | ContainerMenu cmd 0x33 数量経路 [確定] | 維持。全経路・handler id・userN 表は §56.5 で全数化 |

### §56.8 残件（Wave 3 後の統合リスト）

- 戦闘: §56.1 末尾の 10 項目（0x655FE0 用途の最終確認、dmgInt 符号、ローカル書込元、関数名未確定群など）。
- 音響: §56.2 末尾の 7 項目（AM+0xA6、0x65A9C6/0x65AC82、FUN_6AC210 呼出元など）。
- Sleep/Jail: §56.3 末尾の 8 項目（[0xB383A8/B0]、0x4AE8C0 未読分岐、[0xB13228] 意味など）。
- menu 式: §56.4 末尾の 4 項目（&token 搬送路の断定、ln/log、0xB13BC4、VideoDisplay 実行時更新＝未着手）。
- Container: §56.5 末尾の 8 項目（同一再オープン実機確認、runtime メッセージ form 等）。
- GMST: §56.6 末尾の 2 項目（string kind 詳細、0x44FEA0）。
- B13 実機 .data ダンプ（0xB38688 閾値等の実値確認）は引き続き**ユーザー実行待ち**（手順: `tmp\re\s50_b13_plan.md`）。

### §56.9 証跡（すべて `tmp\re\`）

- 一次 md: `s56_combat_residual.md` / `s56_audio_residual.md` / `s56_sleep_tail.md` / `s56_xml_onlyif.md` / `s56_container_residual.md` / `s56_gmst_loader.md`
- combat: `s56_combat_evidence.txt`（4014 行）, `s56_combat_2..9_out.txt`, `s56_combat_1..9.py`, `s50_gmst_full.txt`（GMST 全件 3 列目=スロット VA）, `s50_mag_6_out.txt`（vtable→名前逆引き）
- audio: `s56_audio_evidence.txt`〜`evidence8.txt`, `s56_audio_1..8.py`, `s50_aud_c1..c4b.txt`
- sleep: `s56_sleep_tail_evidence.txt`, `s56_1_d*.txt`, `s56_2_twins_raw*.txt`, `s56_3_5056f9_raw.txt`, `s56_cleanup_raw.txt`, `s56_table_raw.txt`, `s56_verify*.txt`, `s56_sleep_*.py`
- xml: `s56_xml_1..15.txt` + `s56_xml_*.py`（`s53_onlyif_exact.txt`, `s53_loop.txt`, `s52_dispatch.txt` 再検証）
- container: `s56_container_1..28.py`, `s56_t1_final1..8.txt`, `s56_t1_vt.txt`, `s56_t1_names.txt`, `s56_t1_live.txt`, `s56_t1_wrappers.txt`, `s50_cont_b2.txt`
- gmst: `s56_gmst_verify1..15.txt`, `s56_gmst_1..20_final.txt`, `s56_gmst_18_slotlist.txt`（1794 スロット）, `s56_gmst_evidence.txt`

## §57 Phase 1 Wave 4a 統合（2026-10-17）— 戦闘 / 魔法 / 疲労・死亡 / スクリプト VM / 経済

**ステータス: 部分完了。** 5 テーマすべて成果 md あり。ただし魔法は主要経路が未解読、他 4 テーマも未確定残件あり。Phase 1 (§51〜§60) の完了判定はしていない。ロードマップ 1-1 / 1-2 / 1-3 / 1-6 / 1-9 は [~] (部分) とする。

### §57.0 位置づけと表記
- 表記: [確定] = 逆アセンブリ直接確認 / [推定] = 論理推定 / [未確定] = 未解決。
- 各 md は `tmp\re\` に保存。本節は要点と訂正のみ。詳細は各 md を参照。

### §57.1 戦闘 (`s57_combat_full.md`, 1-1)
- FUN_005FEBF0 は thiscall [確定]: this = 攻撃側、arg1 = bool、arg2 = 対象 (null 可)、arg3 = 武器 REF (null 可)、ret 0xC。直接 E8 呼出は 0 件で、Actor vtable +0x3AC に登録 [確定]。
- 0x5F1910 = floor(AV) [確定]。0x5F4880 = thiscall・引数なし・ret 0 [確定]。§56.1 の「fatigue 比率」記述は訂正。
- KD 比率 = T / (AgilBase + AgilMult·P)。既定値 (0 / 1) では T/P に一致 [確定]。chance = min(ratio, 0.25)、成立は roll ≤ chance [確定]。
- fKnockdownDamageMult = −3.0 のため KD 成立には dmgInt < 0 が必要 [確定]。dmgInt の生成経路 (0x5FEDEA と 0x5FF5A2 のどちらか) は [未確定]。
- ブロック値 = min(curve(x)·(0.01·D·SkillMult + SkillBase)·M, 0.75)、M は 0.5 / 0.25 / 1.0 [確定]。被ダメージは dmg *= (1 − value) [確定]。
- ブロック反撃 0x5F4F00 は rand%100 ≤ 25 (iPerkHandToHandBlockRecoilChance) で発動 (0x5FFF4D) [確定]。
- パワーアタック方向ボーナス 3.0 / 4.0 は 0x546BA0 内で参照 [確定]。
- 0x5FC090 = Disarm 判定 (旧「スピーク」は訂正) [推定]。0x655FE0 = HighProcess の 0..100 スコア (消費側は 0xF6540) [推定]。
- 弓: fArrowSpeedMult (0x5FD375)、チャージ (0x5FD27F / 0x5FD291)、射程 (0x61439D / 0x6143A7) を参照 [確定]。式の完全復元は [未確定]。
- fCritical* は GMST に存在しない [確定]。fDamageSneakAttackMult (4.0) は直接参照 0 件 [確定]。
- 未確定 10 件 (攻撃起点関数 0x5FCB80 / 0x60A840、dmgInt 経路、スニーク倍率の呼出経路、弓ダメージが FEBF0 を通るか、矢の重力・射程減衰式、武器速度の EXE 側経路、罠、ブロック成立ゲート、0x5F0EE0 / 0x5EE760 内部、AV コードの ESM 突合)。
- **移植差分**: `app\src\main\cpp\game\combat_manager.cpp` の固定値 (ブロック ×0.3、クリティカル 5% / ×2.0、攻撃速度) は EXE 由来の根拠を確認できず。仕様確定まで差分として扱う。

### §57.2 魔法 (`s57_magic.md`, 1-2) — **部分完了**
- Actor vtable の配線 [確定]: +0x2D4 = 0x5E46C0、+0x398 = 0x5EE760、+0x3A8 = 0x5FE380。
- 0x5EE760 の [ebp+0xC] は 100.0 で上限クランプ [確定] (s50_magic_stack.md と一致)。
- 疲労消費: 0x548B30 = 0.25·x [確定]、キャスト時 0x548DA0 = 15.0 (fFatigueCastMult = 0.0 のため定数) [確定]。
- 術者スキル係数 = 0.10 + 1.20·(1 − Skill/100) (GMST 0xB37DE8 / 0xB37DF0) [確定 (式)]。
- 呪文段階 0 = Novice (<25)、1 = Apprentice、2 = Journeyman、3 = Expert、4 = Master (≥100) [確定]。
- 効果項目アクセサ: 大きさ 0x413320 (flag bit8 で 0)、持続 0x413370 (bit9)、面積 0x4133C0 (bit7) [確定]。
- コスト指数項に fMagicCostScale = 1.25 (0xB38270) を使用 [推定]。マジカ回復 (0.75 + 0.02·N)·(y/100) (0x548D60) [推定]。
- 爆発: 0x699900 (爆発ヒット適用) の呼出元 4 箇所 [確定]、補助 0x548CD0 の呼出元 2 箇所 [確定]。
- **未解読 (残件 7)**: 詠唱入口 (プレイヤー / NPC) と詠唱状態管理、上位合成式 (0x69A7F0 近傍 等)、Resist → Reflect → Absorb の順序と式、エンチャントのチャージ減算、MGEF ディスパッチ表、ActiveEffect 毎フレーム更新、射出物の飛翔・衝突本体。
- 次の一手: 0x5FE380 の耐性系 GMST (0xB37E50 / 0xB37E60) 参照箇所から。

### §57.3 疲労・死亡 (`s57_fatigue_death.md`, 1-3)
**既存記述の訂正 (重要):**
- 「Actor vtable 0xA71814」は誤り。0xA71814 = HighProcess、Actor = 0xA6E074 [確定]。
- §56.1 / 旧 s56 の「FUN_004F3870 = 疲労ダメージ適用」は誤り。0x5F3870 は HP 適用経路で疲労 AV を参照しない [確定]。0x4F3870 は逆アセンブル空で VA 誤記の可能性 [未確定]。

**確定内容:**
- 死亡処理 vt+0x2C8 = 0x5FC440 (Actor / Character / Creature 共通)、PC は 0x660CC0 [確定]。HighProcess 0x631B50 はフラグ更新のみ [確定]。
- 死亡判定は 0x5F3870 (vt+0x2C4、HP 適用) が担い、残存値 ≤ 0 のとき this.vt+0x2C8 を呼ぶ。この経路は NPC のみ [確定]。
- 蘇生: opcode 0x108C (exec 0x510150) → vt+0x20C = 0x5F6020。Health を最大値へ、旧 HighProcess を破棄、0x90 バイトの新規 proc を確保 [確定]。
- 疲労回復 0x5F2720 = (fFatigueReturnBase + Mult·End)·dt = (10 + 0·End)·dt [式形確定]。
- 走行 0x5FAAE0 (vt+0x368): 8 + 0·ratio に athletics 帯係数 (1.0 / 0.75 / 0.5 / 0.25 / 0.0) を乗じる [確定]。跳躍 PC vt+0x228 (0x671620): 4 + 4x [確定]。
- 攻撃消費 0.1·dmg + 8 (power で ×5)、ブロック消費 −0.04·skill + 5 + x [確定]。
- KD: FEBF0 で生成。疲労 AV ≤ 0 かつ param 0 なら自動 KD、それ以外は 0x5475D0 のロール [確定]。スタッガーは同フラグに加え正面 20° 判定 (0x6131D0) と非 busy を要求 [確定]。
- fFatigueSwim* は GMST に存在しない [確定]。水泳疲労式は [未確定]。

**残件 13 件 (R1〜R13)**: 優先度高は R6 (蘇生の状態復元完全リストと vt+0x2A4 の符号規約)、R7 (KD の最終適用と回復)。その他 OnDeath 発火箇所 (R1)、PC 死亡の呼出元 (R2)、KillActor 本体 0x6005F0 (R5)、疲労 0 の行動制限網羅 (R9)。仮想スロット経由の呼出元は callers() で捕捉不可のため網羅していない。

**移植差分**: `fnResurrect` (script_functions.cpp:974) はログのみのスタブ。疲労は `player.cpp` の固定レートで GMST 式と不一致。

### §57.4 スクリプト VM (`s57_script_vm.md` / `s57_script_vm_table.txt`, 1-6)
**§56.3 の訂正:**
- スクリプト関数テーブルの基底は **0xB0AF48** (stride 0x28) [確定]。§56.3 の「0xB0E980 起点・0x28B stride」は誤り。0xB0E980 は格子外で、entry 372 の impl フィールドに過ぎない [確定]。
- 有効エントリ 532 件 [確定] (ブロック型 31、コンソール帯 131、境界 sentinel 1 = 0xB10268 (id 0x1171)、関数帯 369)。
- 0x4FDE30 はランタイム dispatcher ではなく **コンパイラ側のコマンド別エミッタ** (opcode u16 を出力バッファへ書く) [確定]。「VM トランポリン」命名は誤り。
- 141 opcode のうち 131 件 (≥ 0x100) は表と結合可能 [確定]。0x0010〜0x001E は制御 opcode、0x00〜0x1E はブロック型 ID (引数) で、誤結合しない。

**確定・推定:**
- ランタイム候補: 0x516835 (参照解決、エラー文字列 "Unknown reference object ... Execution of script ... stopped.") [確定]。0x516DF6 (式評価 0x4F3620 呼出、MessageBox / Message 特別扱い、`call [entry+0x18]` で impl 呼出) [確定]。
- イベント名 ↔ ID は 0x00〜0x1E のブロック型表で確定 [確定]。送出元・キュー・SetEventHandler 相当は [未確定] (exe に該当文字列なし)。
- GMST `fQuestScriptDelayTime` (0xA4A07C) は存在し、参照元は GMST 要素 0xB09E2C のみ [確定]。`fQuestScriptDuration` と RunScript 相当は exe に存在しない [確定]。
- 0x1C は docs のジャンプ終端記述と矛盾し、参照接頭辞の可能性が高い [推定]。

**残件 10 件**: 高 = 制御 opcode の switch 所在 (R1)、イベント送出 site とキュー (R2)、実 bytecode サンプル再採取 (R7)。中 = RunScript 相当の開始 API (R3)、fQuestScriptDelayTime 読取 site (R4)、fQuestScriptDuration の表現 (R5)、0x1C の意味 (R6)、0x516DF6 後半 (R8)。低 = param descriptor (R9)、0x4FAD43 (R10)。

**移植差分**: `script_opcodes.h` の enum は独自空間 (0x0000〜0x0097) で SCDA 空間と不一致。表の id を `native_scda_vm` 登録 API に渡す方針を推奨。
**信頼性注意**: 旧 `s57_svm_4` (一部逆アセンブル不整合) と `s57_svm_5` (`scda_cache.pkl` 不在で bytecode サンプル未取得) は使用不可。

### §57.5 経済・所持品 (`s57_economy.md`, 1-9)
- 買値 0x5481C0 = 0.01·(300 − 9.9·sqrt(200 − min(x,100)) − 1.5·trunc((y−50)/10)) [確定 (式形)]。
- 売値 0x548240 = 0.01·(5·sqrt(200 − min(x,100)) − 10 + 1.5·trunc((y−50)/10)) [確定 (式形)]。
- 交渉 0x548130: t = (a2 − a1 + 100)/10 − 0.55·a4 + 0.5·trunc((a3 − 10)/10)、真は t ≥ 0 (a4 == 0 は常に真) [確定]。
- 処分係数 0x5489E0: x > 0 なら 0.01·x、それ以外 −1.0 [確定]。
- 犯罪ゴールド 0x606143: steal は value·0.5、他は定数 (pickpocket 25 / trespass 5 / attack 40 / murder 1000 / horse 25) [確定]。
- 態度変化 0x605F60: flag ≠ 0 は定数、flag == 0 は AV(0x24)/100 比例。steal と horse は ·(−0.5) [確定]。
- 罰金 0x676EE0 はグローバル犯罪記録 0xB3BD00 に対して呼ばれる [確定]。
- 所持品リスト 0x4D6D40: formType 0x17 → base+0x24、0x23 / 0x24 → base+0x44 [確定]。
- ContainerMenu handler id 0xFDF / 0xFEB / 0xFEA / 0xFE9 / 0xFCC の名称は文字列 VA からの推定 (shiftclicked / returnvalue / repeathorizontal / repeatvertical / red)。1:1 配置は未確認 [推定]。
- 所有権 (0x4DB6B0 / 0x4DE770)、窃盗フラグ (A)/(B)、取引範囲判定 0x5E9A60 は命令レベルで確認済み、意味名は [推定]。
- **確定**: 価格式の 0.01 倍と戻り値の掛け先 (基礎価値 V) は FUN_00488e50 のディスアセンブリで確定 (乗算 0x488F49 買 / 0x4890EC 売、§59.5)。境界値は `tests/barter_price_tests.cpp` の既知値 12 テストで固定済み (ホストスイート ALL GREEN) → 移植採用可。
- **残件 14 件** (md §7 参照)。主要: 罰金額の最終式 (R1)、目撃距離 (R2)、態度式の入力意味 (R3)、AV 0x24 の名前 (R4)、extra node オフセット不一致 0x422E20 (+8) / 0x422DC0 (+0xC) (R5)、Barter メニュー ID 0x3F1 (R7)、ゴールド加減算・重量・ドロップ関数 (R11)、盗品 fence 拒否分岐 (R13)。
- 「同一対象での ContainerMenu 再オープン挙動」は実機確認項目のため解析対象外 (残件として明記)。
- 移植先 `inventory/`, `game/`, `quest/` は実在。`game/crime/` は未存在 (新設候補)。

### §57.6 §57 による既存記述の訂正一覧
| 対象 | 旧記述 | 訂正 |
|---|---|---|
| §56.3 / スクリプト表 | 基底 0xB0E980、stride 0x28B | 基底 0xB0AF48、stride 0x28、532 件 [確定] |
| §56.3 / 0x4FDE30 | VM トランポリン | コンパイラ側エミッタ [確定] |
| §56.1 / §57.3 | FUN_004F3870 = 疲労ダメージ適用 | 0x5F3870 は HP 経路。疲労 AV 非参照 [確定] |
| §57.3 | Actor vt 0xA71814 | 0xA71814 = HighProcess、Actor = 0xA6E074 [確定] |
| §56.1 | KD 比率 fatigue 記述 | floor(AV) 経由の T/(AgilBase+AgilMult·P) [確定] |
| 移植 combat_manager.cpp | 固定値 (ブロック ×0.3 等) | EXE 根拠なし。差分扱い |

### §57.7 Phase 1 の残と次の一手
- 1-2 魔法: 詠唱入口・Resist 順序・MGEF ディスパッチ表が最優先。
- 1-6 スクリプト VM: 制御 opcode の switch 所在とイベント送出 site が最優先。
- 1-3 疲労・死亡: R6 (蘇生の状態復元) と R7 (KD 最終適用) が最優先。
- 1-1 戦闘: dmgInt 生成経路 (KD 成立に直結) が最優先。
- 1-9 経済: 罰金式と目撃判定 (R1 / R2)。
- 未着手: 1-4 AI / 1-5 クエスト / 1-7 セーブ / 1-8 キャラ生成 / 1-10 残スキル (Wave 4b)。

### §57.8 証跡 (すべて `tmp\re\`)
- 解析 md: `s57_combat_full.md` / `s57_magic.md` / `s57_fatigue_death.md` / `s57_script_vm.md` / `s57_economy.md`
- 全数テーブル: `s57_script_vm_table.txt` (532 件)
- 戦闘: `s57_combatf_1..6_out.txt` / 魔法: `s57_magic_*` (cost block 注釈 `1a`, xref `1b`) / 疲労: `s57_fd_1..9_out.txt` / スクリプト VM: `s57_svm_1,2,3,6,7,8_*.txt` / 経済: `s57_eco_1..7_*.txt`
- 計画: `s57_phase1_plan.md`
- 注: 旧 `s57_svm_4` / `s57_svm_5`、`s57_fd_2`(disp32 生走査は誤検出多数) は採用せず。

### §57.9 Wave 4a 残件追補（第2次、2026-10-17）

各 md に第2次節を追記済み。要点と訂正のみ以下にまとめる。

#### 戦闘追補 (`s57_combat_full.md` §14)
- KB 0x547690 の完全式 [確定]: `D = clamp(Agility + 0.4*Luck - 20, 0, 100)`、`Q = D / curve(x)`、`Tk = dmgInt*10 + 50`、`force = Tk*(1 - 0.008*Q)` (GMST refs 0x5476C3 / 0x5476E1)。KD は `curve(x)*D` (乗算) だが KB は `D/curve(x)` (除算) で **curve の向きが逆** [確定]。
- KB 呼出区間 0x5FFF52〜0x6000B4 を全行確定 [確定]: ゲートは `target vt+0x284(4)` (Speed) > 0。引数は `(Agility = vt+0x284(3), Luck = vt+0x284(7), x = 0x5F4880(target), dmgInt = trunc([esp+0x5c]))`。force は `fKnockbackForceMax (0xB36FC8 = 512)` でクランプ。適用は 0x65A2C0 (物理ボディ取得 [推定]) → 0x8907A0 (インパルス適用 [推定]、`fKnockbackTime = 1.0` @0xB36FD0, ref 0x600096)。
- `[esp+0x5c]` の書込は 0x5FEDEA と 0x5FF5A2 の 2 箇所のみ [確定]。KB/KD 直前の有効書込は 0x5FF5A2 で `[esp+0x18]` (損傷累算値) を複写する。0x9828C0 = float→int 切捨て [確定]。
- KD (0x5475D0) と KB (0x547690) は同一引数で、同一呼出内で **KB が先・KD が後** [確定]。KD ロールは `esi == [0xB333C4]` (Player) のときのみ到達 [確定]。
- 残: **dmgInt の符号規約** (KB は正値、KD は負値を要求し、同一値が共有される) が未解決 (高)。他は攻撃起点関数 0x5FCB80 / 0x60A840、スニーク倍率、弓ダメージ経路、矢重力式、罠、0x65A2C0 / 0x8907A0 内部。

#### 魔法追補 (`s57_magic.md` 節 8〜11)
- 3 関数の順序と配置 [確定]: Actor 系セカンダリ vtable 基底 **0xA6DFF4** (RTTI `.?AVActor@@`) の +0x20 = 0x5E5240 (耐性)、+0x24 = 0x5E54A0 (吸収)、+0x28 = 0x5E5520 (反射)。
- 耐性 0x5E5240: 耐性 AV = 0x40 (ResistMagic)、魔法種別 == 5 なら 0x43。係数は `0x548AD0 = (a/100)*(1 - b/100)` [確定 (式)]。
- 吸収 0x5E54A0: `rand()%100 < GetAV(0x34 = SpellAbsorbChance)` で成立。反射フラグ時は `chance * fReflectedAbsorbChanceReduction` (0xB38290 = 0.5)。成立時 `vt+0x2A4(9, 量, 0)` = AddMagicka [確定]。
- 反射 0x5E5520: MagicItem 取得 (0x9832E6)・自身除外の後 `rand()%100 < GetAV(0x35 = SpellReflectChance)` [確定]。
- **訂正** [確定]: 0x5FE380 (Actor vt+0x3A8) は魔法耐性処理ではなく犯罪/友好射撃/ディスポジション処理 ("CHRM")。0x5EE760 (vt+0x398) はインパクト/ラグドール ("Hit At %s")。魔法耐性は上記 3 関数 (§50.4 / §56.1 の「vt+0x398 = 魔法ヒット受信経路」は訂正)。
- 耐性系 GMST `fMagicResist*` (0xB37E48〜0xB37E60) は出荷版で未参照 = 未使用 [確定]。耐性は AV ベース。
- AbsorbEffect: サイズ 0x4C、ctor 0x68CD90、生成 0x68D030。ActiveEffect 基底 ctor 0x68D7A0 [確定]。0x5E2BE0 = Actor vt+0x2A4 = ActorValue 変更 [確定]。
- マジカ回復 0x548D60 の呼出元は 0x5F26D8 / 0x5FAE06 (GetAV(0x39 StuntedMagicka) ゲート) [確定]。
- 残 7 件。耐性/吸収/反射の「呼出順序」は上位「魔法効果適用」関数の特定で決着する見込み (次の一手: 0x68D9F0 (MagicItem 判定、callers 12) の呼出元を辿る)。

#### 疲労・死亡追補 (`s57_fatigue_death.md`)
- R6 符号規約 [確定]: `Actor.vt+0x2A4 → proc.vt+0x288 → 0x6588A0 → 0x65CA60` は AV モディファイアリストへの**加算** (正 = 実効 AV 増加)。
- R6 [確定]: av == 0x0A (Fatigue) の負値のみ `vt+0x278()` でゲート。基本実装 0x977C50 は `mov al,1; ret` の常時 true スタブ。av == 8 では `vt+0x3B8` (Health 変化通知) も呼ぶ。
- R6 [確定]: 蘇生は Health を `0x5F1910(8) - vt+0x288(8)` の加算で最大へ戻し、旧 proc を破棄して 0x90 バイトの新 HighProcess を確保。続く 0x65AD00 分類 (-1/0/1/2/3) → `vt+0x1A4` / 0x1B0 / 0x1AC / 0x673A90 に分岐。
- R7 [確定]: KD の最終適用は `[victim+0x58].vt+0x2F0` = HighProcess **0x654420** (呼出 0x600409)。条件は KD フラグ AND `[esp+0x1f]` AND Speed (AV4) > 0。Marksman Perk (0xB37240) / パラライズ切替 (0xB37248、0x41B880 + 0x69AF30) も同区画。
- R7 [確定]: KB は別経路 (0x547690 + 方向ベクトル、0x5FFF52〜0x6000AF)。被害側ヒット適用は `esi.vt+0x398` (0x5EE760)。
- R2 [確定]: PC 死亡スロット 0x660CC0 の呼出元は 0x5AB872 (関数 0x5AB800)。`[actor+0x58].vt+0x2C8` 経由は HighProcess のフラグ設定 (0x631B50) で死亡ではない。
- R1 部分 [確定]: OnDeath は opcode 0x0A、exec 0x504150、テーブル 0xB0B0D8。発火 dispatch 自体は未特定。
- R9 [確定]: `push 0x0A` → GetAV 呼出の全 18 件は UI 表示と回復関数のみ。疲労 0 で行動を禁止する専用ゲートは検出されず。
- 水泳 [推定]: `fFatigueSwim*` は GMST に存在せず、移動疲労 0x5FAAE0 の走行コストは `vt+0x330` (移動種別) 分岐合流後に計算され、水泳も同一式。
- 残 15 件 (R1〜R15)。解決 R2 / R6 / R7、部分 R1 / R5 / R9。優先は R15 (KD 回復タイマ 0x654420 本体) と R4 (0x5F3870 の残存値と死亡ゲート)。

#### スクリプト VM 追補 (`s57_script_vm.md` §6)
- R1 解決 [確定]: 制御 opcode switch は 0x516B63〜0x516B76。二段テーブル = クラステーブル 0x517320 (opcode 0x10〜0x1E の 15 バイト) → ジャンプテーブル 0x517300 (8 クラス)。
  - opcode → handler: 0x15 → 0x516B7D / 0x16 → 0x516E9F / 0x17 → 0x516FCE / 0x18 → 0x516EBE / 0x19 → 0x517007 / 0x1E → 0x517028 / 0x11・0x1C・0x1D → 0x5172D3 (即 return) / 0x12・0x13・0x14・0x1A・0x1B → 0x517036 (既定)。
- 既定 0x517036 = `GetCommandByID(opcode)` → opcode ≥ 0x1F (0x100 / 0x1000 帯) は ID 検索で dispatch [確定]。
- begin (0x10) = ブロック/イベント dispatch: 直後のブロック型 ID を読み `0xB0AF48 + id*0x28` の impl (+0x18) を call (flags +0x10 を判定) [確定]。impl(+0x18) はブロック型テーブルからのみ参照され各 1 件 [確定]。
- opcode は引数 `[esp+0x764]` で渡る。runtime 文実行関数の SEH プロローグは 0x5169C2 [確定]。
- **訂正** [確定]: 0x1C / 0x1D は runtime では no-op (class 0 → 即 return)。§56.3 の「0x1C = ジャンプ終端」説は誤りの公算大。0x12〜0x14 / 0x1A / 0x1B は実 bytecode に出現しない未使用 opcode [推定]。
- 0x15 (set) ハンドラは `cmp 0x47('G') / 0x72('r')` → 0x4FA9C0 → 0x4F32E0 → 0x4F3620 で参照解決 + 式評価 [推定]。
- 残 9 件。高 = R2 イベント送出 site とキュー、R7 実 bytecode 再採取。

#### 経済追補 (`s57_economy.md` 第2次節)
- R5 解決 [確定]: extra node は +4 = type / +8 = next / +0xC = 値。0x422DC0 は +0xC を読む。0x422E20 は unlink/remove でリンク +8 を操作するのみ → 旧「+8/+0xC 不一致」は別フィールドで矛盾なし。0x41E2D0 は前ノード返し、0x7616D0 は恒等関数。
- R1 前進 [確定]: 0x676EE0 は金額を計算せず犯罪的オブジェクトの `vt+0x8C(1)` へ委譲。犯罪ゴールド 0x606140 の kind → 値 (0x606155 / 0x6061B3 / 0x6061C1 / 0x606189 / 0x6061A5 / 0x606197) を確定、callers 6 箇所。0x6061F0 / 0x677010 は罰金でなく保存/サイズ系 [推定]。
- R2 [確定]: `iCrimeAlarmRecDistance` = 10000 の比較本体 (距離 ≤ 10000 採用)、0x4D7E90 (FLT_MAX 既定)、0x6773B0 (2000 / 3000 + 態度)、0x6605A0 (1500 で観測リスト剪定)。範囲は 1500 / 2000・3000 / 10000 の 3 系統。
- 0xB3BD00 = 0x676EE0 の this (list A = +0x68、list B = +0、node {+0 = obj, +4 = next}) [確定]。
- 残 14 件 → 解決 R5、前進 R1 / R2 / R12、未解決 9 (R3 / R4 / R6 / R7 / R9 / R10 / R11 / R13 / R14)、解析対象外 R8。価格式 0x5481C0 / 0x548240 の 0.01 倍と掛け先は未確定のまま (次の一手: callers 0x5E11A0 / 0x5E1200 の逆アセンブル)。

#### §57.9.1 追加訂正一覧
| 対象 | 旧記述 | 訂正 |
|---|---|---|
| §50.4 / §56.1 (B6) | Actor vt+0x398 = 0x5EE760 が魔法経路 | 0x5EE760 = インパクト/ラグドール。魔法耐性/吸収/反射は vtable 0xA6DFF4 の +0x20/+0x24/+0x28 (0x5E5240 / 0x5E54A0 / 0x5E5520) [確定] |
| §56.1 | 0x5FE380 = 魔法/近接ヒット受信 | 0x5FE380 = 犯罪/友好射撃/ディスポジション (CHRM) [確定] |
| §56.3 | 0x1C = ジャンプ終端 | runtime では no-op [確定] |
| §57.1 | KB は方向ベクトル経路 | KB 式は `D/curve(x)` で KD と curve の向きが逆 [確定] |

#### §57.9.2 残件サマリ (Wave 4a 第2次後)
- 戦闘 10 (高 4) / 魔法 7 / 疲労・死亡 15 (解決 3、部分 3) / スクリプト VM 9 (R1 解決) / 経済 14 (解決 1、前進 3)。
- 各 md の残件節に次の一手を記載済み。Phase 1 の完了判定は Wave 4b と残件消化の後。

## §58 Phase 1 Wave 4b 統合（2026-10-17）— AI / クエスト・対話 / セーブ・ロード / キャラ生成 / 錬金・修理等

**ステータス: 部分完了。** 5 テーマすべて成果 md あり。各テーマに未確定残件あり。ロードマップ 1-4 / 1-5 / 1-7 / 1-8 / 1-10 を [~] (部分) とする。これで Phase 1 の全 10 項目が部分解析済みになる。DoD (実装対応先と検証方法の併記) は各 md の「移植対応先」節で暫定充足、残件消化は未了。

### §58.0 表記
- [確定] = 逆アセンブリ直接確認 / [推定] = 論理推定 / [未確定] = 未解決。詳細は各 md (`tmp\re\`) を参照。

### §58.1 AI (`s58_ai.md`, 1-4)
- AI パッケージ種別名テーブルは **0xB12988** (33 件) [確定]。ファクトリ → 型 id を SetType 呼出元の実定数で確定 (0x19 / 0x1a / 0x1d / 0x1e / 0x1f / 0x05 / 0x06 / 0x11 / 0x13 等) [確定]。ディスパッチャ 0x463EC0。
- パッケージ選択 0x569020 は「リスト走査 → フラグ述語 → スケジュール → CTDA」の順で最初の一致を返す。明示的な優先度フィールドは無い [確定]。
- スケジュール比較 0x568EB0、時計 0xB332E0 [確定]。
- CTDA 評価器 = 0x56A510 (リスト) → 0x56AC50 (1 件) → 0x56A3B0 (比較 0..5)、条件関数表 0xB0C8E0 [確定]。※ 0xB0C8E0 = 0xB0C8C0 + 0x20 で、§58.2 の関数帯基底 + entry+0x20 と整合 [確定]。
- AI 設定ローダ 0x4A9A00 は GMST 既定値をアクター AI 設定構造体へ焼き込む [確定]。
- 逃走信頼度 0x546CC0 = conf + (1 − 体力比)·fAIFleeHealthMult (0xB36D30) [確定 (式形)]。逃走/降伏カウントに iAIFleeMaxHitCount (0xB36D48) / iAIYieldMaxHitCount (0xB36D78) [確定]。
- 検知値 0x5F6540 + 状態分類 0x640900 が fSneakSeenMin / NoticedMin / LostMin / UnseenMin で 4 状態を判定 [確定]。隠密内部式 0x5463F0 が fDetectionSneakLightMod (0xB36CB8 @0x5464EC) を参照 [確定]。
- モラール専用 GMST は存在しない [確定]（0x569020 が PackageSelect_Main であることと整合）。
- 残 11 件: 種別 id 0x02/03/04/07/08/09/0a/0b/0e のファクトリ未検出、種別固有の毎フレーム処理 (vtable 差分スロット)、条件関数表の厳密レイアウトと id↔名称、スケジュール構造 pkg+0x2c のフィールド意味、flee ハンドラ先頭 VA、検知式の完全形。
- 注: 移動 (pathing/NAVM) は Phase 2/3 スコープ。既存 `esm_reader` の AI 解析は実形式と不一致 (§18.6) で、本節との接続が必要。

### §58.2 クエスト・対話 (`s58_quest.md` + `s58_qst_condtable.txt`, 1-5)
- **重要**: 条件関数テーブルは独立していない。CTDA の関数 index (item+0x08 の u16) はスクリプト関数テーブルの**関数帯** (基底 **0xB0C8C0**、stride 0x28、id = 0x1000 + index) を直接指す [確定]。※ §57.4 の 532 件テーブル (基底 0xB0AF48) の entry 163〜531 が関数帯 (369 件) に対応する。
- 条件関数ポインタは **entry+0x20** (s57 の「helper」列)。非 0 の **169 件** が条件対応 [確定]。全数は `s58_qst_condtable.txt`。
- 評価器は AI と同一: リスト 0x56A510 / 単一 0x56AC50 / 比較 0x56A3B0 [確定]。演算子 0..5 = ==, !=, >, >=, <, <= [確定]。フラグ byte: bit0 = OR、bit1 = 参照入替、bit2 = 比較値が TESGlobal* (値は global+0x24) [確定]。
- QUST: SetStage 0x529AC0 → fragment 0x52B080 → 0x52B0C0 [確定]。GetStage = byte[quest+0x5c]、start/stop = 0x529820 (bit0)、complete = 0x529840 (bit1) [確定]。
- DIAL/INFO: Info 条件は INFO オブジェクト +0x18 の条件リスト (0x530830 → 0x56A510)、選択ループ 0x52F110 [確定]。レコード型 index: DIAL = 0x39 / INFO = 0x3A / QUST = 0x3B [確定]。
- 説得 (Speechcraft): 4 セクター角度判定 0x5BE700 (しきい値 135 / 225)、反応値 0x5BE780、bribe / disposition 0x5BE950 / 0x5BED80、係数適用 0x5BFA00 [確定]。
- SetObjective スクリプト関数は不存在 [確定] (Oblivion 仕様どおり。目標は QUST レコード側 = Phase 3)。
- 残 8 件 (高 1): INFO 選択の優先度/ランダム抽選 (TCLR) (R1)、voice/字幕選択コード (R2)、パラメータ記述子レイアウト (R3)、DIAL DATA フラグ (R4)、greeting/farewell 選択 (R5)、QUST bit2 と ESM DATA の対応 (R6)、fragment VM 投入 (R7)、f24 ビット (R8)。
- 語彙補正: s57 の「entry+0x20 = helper」は条件系では条件評価関数ポインタ。`re_util.disasm_range` は命令境界で途切れるため quest 側は自前ロバスト逆アセンブラを使用。

### §58.3 セーブ・ロード (`s58_save.md`, 1-7)
- save manager は単一グローバル **[0xB33B00]**。セーブ実行 0x465130、ロード実行 0x465860 [確定]。
- セーブ呼出元: quicksave 0x466AD0、autosave 0x466B70、通常 0x5D3230、コンソール SaveGame 0x5023D0 [確定]。
- ファイル名 = dir(0xB3F280) + sep(0xB05564) + name + ".ess"、書式 `"%s%s%s.ess"` (0xA3A88C) [確定]。
- `.ess` ヘッダ [確定]: magic 12B `"TES4SAVEGAME"` + 版数 2B (`00 7d`) + GUID 16B + u32。以後は §27.2 の version ゲート。
- 現行バージョン byte = **0x7d (125)** (+0x7c) [確定]。ロード時 0x7e はエラー、> 0x7d は警告 (0xA3B450) [確定]。
- zlib **1.2.1 を静的リンク** (PE インポートに zlib 無し) [確定]。
  ただしセーブストリームの下位 I/O は zlib `gz*` ではなく、静的リンク CRT
  stdio（`fopen`/`fseek`/`fread`/`fwrite`）と自前バッファ層
  (`FUN_00747D30`/`FUN_00747E20`/`FUN_00747E80`/`FUN_00747F40`) である
  [確定]。圧縮データの物理位置は [未確定]。
- `FUN_004302B0` は FILE* の遅延 open 後に `FUN_00747E80` を呼び、
  読取バイト数を `[this+0x148]` に加算する。`ReadFile` 経路および
  thunk の out/flag は本体に到達しない [確定]。
- `FUN_0045D450` は `*.ess` を列挙して 0x160B のセーブスロット一覧を生成し、
  `FUN_0045D390` は一覧生成ではなく attached animation 保存チェックである
  [確定]。
- `FUN_0045E6A0` の `XBoxSaves\*.*` 列挙と `0xD000` seek は、
  `FUN_0045DBC0` の `CON ` 検出経路とは独立している [確定]。
- `FUN_00464AB0` のヘッダ size は offset 38 から末尾までの残長
  (`0x24 + len1 + len2 + thumb`) であり、38B ヘッダとの差は偽問題である
  [確定]。日数 float はゲーム内時間を 24 で割って生成される。
- LoadMenu 0x5AEA60 (menu 0x40E)、行選択 0x5AE1D6 → 0x465860 で復元 [確定]。LoadingMenu 0x578E90 (開) / 0x57B950 (進捗) の呼出元を全列挙 [確定]。
- autosave に fAutosave* GMST は存在しない [確定]。`bSaveOnRest` / `bSaveOnWait` / `bSaveOnTravel` / `bSaveOnInteriorExteriorSwitch` (既定 1) で制御 [確定]。
- quicksave / quickload = 入力アクション `"QuickSave"` / `"QuickLoad"`、0x672F27 / 0x672F41 で dispatch [確定]。
- v313 により、`+0x154`、`+0x88` 初期化、`FUN_00465130` mode、`FUN_0045D5F0` の10引数読取順、
  名前取得経路、XBoxSaves 側 ctor 分岐、`FUN_0045D220` の対関係、once-init の所属は
  §55.10 の命令証拠で更新された。残件は §55.10 の11件へ再分類した。
- **実 `.ess` サンプルが存在しない**ため、圧縮位置・実フィールド境界・change form 等の動的照合は
  未実施のままである。該当箇所を静的確定へ拡張せず、B13 と実サンプル取得後に再評価する。

### §58.4 キャラクタ生成・レベルアップ (`s58_chargen.md`, 1-8)
- スキル上昇本体 **0x668070** (this = player、skill form、flag、flag)。メジャー判定 0x5E3320 → 0x51C090(class, avIdx)、メジャー時のみ `[player+0x184]++` [確定]。
- スクリプト関数 `AdvancePCSkill` / `ModPCSkill` = 0x50D020、`AdvancePCLevel` / `AdvLevel` = 0x5056F0 [確定]。
- レベルアップ保留: `[player+0x184] >= iLevelUpSkillCount (0xB37618 = 10)` → `[player+0x1DC] = 1`。閾値判定は 0x668234 / 0x50D20F [確定]。
- LevelUpMenu 起動 0x5ACE20 (menu 0x403、levelup_menu.xml 0xA69B88)。呼出元 0x5056F9 / 0x5822F5 (睡眠完走) / 0x671C36 [確定]。
- 確定 → 0x5AC730 → 0x5AC6A0 (選択収集) → **0x66C3E0 ApplyLevelUp** (属性加算 + GetLevel+1 + `[+0x184] -= 10` + カウンタリセット) [確定]。
- 属性ボーナス = 0x664A20 = 0x5480A0(count)。テーブル iLevelUp01..10Mult = 2,2,2,2,3,3,3,4,4,5 [確定]。式: 0 → +1 / 1〜4 → +2 / 5〜7 → +3 / 8〜9 → +4 / ≥10 → +5。適用 0x668440 [確定]。
- 属性別カウンタ `[player+0x5B4][attr]` (0x6648D0 ++ / 0x664970 読)。10 到達ごとに 0x65FB30 が再生成 [確定]。
- スキル上限 100 [確定]。ランク閾値 GMST iSkill{Apprentice, Journeyman, Expert, Master}Min = 25 / 50 / 75 / 100 @0xB3A4F8〜0xB3A510 [確定]。
- chargen 初期値 **0x5222D0** (SetClass 0x50C6E0 / RaceSex 0x5C2790 から): メジャー = +25.0、非メジャー = ×0.1 + 5.0、属性は種族値 + 一次/二次 + 5.0 [確定]。
- メニュー起動ラッパ: 0x57A9B0 → SkillsMenu (0x408)、0x57AA20 → ClassMenu (0x406)、0x57B7E0 → RaceSex (0x40C)、0x57A940 → Training (0x404)。chargen スクリプト impl: ShowClassMenu 0x505810 / ShowRaceMenu 0x505850 / ShowBirthSignMenu 0x505870 / SetInChargen 0x5032D0 [確定]。
- 0x565BE0 / 0x565C50 = AV 添字のグループ変換器 (offset {0, 8, 0xC, 0x21, 0x25, 0x28, 0x2A})。スキル = group2 (0xC〜0x20) [確定]。
- 残 8 件 (最優先: birthsign の能力付与経路 — 0x405 の実起動コードと birthsign_menu.xml 文字列が無く、選択 UI と付与関数が未特定)、ShowBirthSignMenu → SkillsMenu (0x408) の命名/実体不一致、スキル「進捗 → 実 +1」境界、レベルの明示上限 (なし)、0x5822F5 呼出元関数の全体、[+0x5B4] ライフサイクル順序、0x5D6390 mode3 の全レイアウト、NPC/PC 分岐フラグ。

### §58.5 錬金・修理・ソウルトラップ等 (`s58_craft.md`, 1-10)
- **訂正**: 「AlchemyMenu = 0x3F1」は誤り。**0x3F1 = DialogMenu、AlchemyMenu = 0x410** [確定]。
- AlchemyMenu 起動 0x593810、イベントハンドラ 0x595080。Create = event 14 → 0x594CA0 [確定]。
- 錬金スキル = GetAV(0x13)。すり鉢補正式 = `0.25·skill + 装置品質` (0x548400)。**失敗ロールは無い** [確定]。
- ポーション価格 = 値 × fPotionGoldValueMult (1.0) (0x594C04)。TF1〜T3 係数 GMST を列挙 [確定]。
- RepairMenu = 0x40B / 起動 0x5D2070。修理量 = `3.0·Armorer + 0.1·Strength` (0x5482F0)、コスト ×0.9、ハンマー破損式 0x548330 [確定]。
- SoulTrap 捕獲 = 0x6A4DF0 (sSoulCaptured @0x6A4EBB、`[player+0x680]++`) [確定]。魂レベル表: 0x4BC020 (名前) / 0x4BC074 (値: 250 / 500 / 1000 / 2000 / 3000) [確定]。
- RechargeMenu = 0x419 / 開 0x5CE840 / 適用 0x5CF030、コスト `(a − b)·2.0` (0x5483E0) [確定]。
- EnchantmentMenu = 0x412 / 開 0x5A1EC0 / 生成 0x5A2D30。fSigilStoneUseFactor = 1.0、fEnchant*Limit = 15 / 25 / 40 / 60 / 85 [確定]。
- 毒塗布経路 = InventoryMenu 0x5FB34C → 0x66A490 [確定]。LockPick = 0x3F6 / 開 0x5AF440。説得 = 0x40A (別系統) [確定]。
- 残 9 件: potion 効果式の完全合成、0x594F00 の共有理由、毒の実適用 cb 0x666890、0x6A4DF0 の gem 選択、自動チャージ入口、fEnchant*Limit 消費箇所、SpellMaking 起動関数、LockPick 成否式、sPotionFailed 未使用の最終確認。
- 注: 生 E8 走査が 0 件でも vtable/間接呼出の関数がある (0x6A4DF0、0x5D7600)。0x548xxx の小関数群は魔法コスト (s57) と共用。

### §58.6 §58 による訂正一覧
| 対象 | 旧記述 | 訂正 |
|---|---|---|
| メニュー ID | AlchemyMenu = 0x3F1 | 0x3F1 = DialogMenu、AlchemyMenu = 0x410 [確定] |
| §57.4 / 条件表 | 条件関数テーブルは独立 | 関数帯 (基底 0xB0C8C0、id = 0x1000 + index) を指し、条件関数 = entry+0x20 [確定] |
| §57.4 語彙 | entry+0x20 = helper | 条件系では条件評価関数ポインタ [確定] |
| AI 条件表 | (新規) | 0xB0C8E0 = 0xB0C8C0 + 0x20 で整合 [推定] |
| 実装メモ | esm_reader の AI 解析 | 実形式と不一致 (§18.6)。§58.1 と接続が必要 |

### §58.7 Phase 1 の残件サマリ (Wave 4a + 4b)
- Wave 4a: 戦闘 10 / 魔法 7 / 疲労・死亡 15 / スクリプト VM 9 / 経済 14。
- Wave 4b: AI 11 / クエスト・対話 8 / セーブ・ロード 8 / キャラ生成 8 / 錬金・修理等 9。
- 計 99 件。うち解決済みは各 md の残件節を参照。Phase 1 の DoD 充足 (実装対応先 + 検証方法) は各 md の「移植対応先」節に記載済みだが、残件消化と実機検証 (B13) が未了。
- 実機確認として有用: 実 `.ess` サンプル (セーブ解析の突合)、ContainerMenu 再オープン挙動、難易度式の移植修正。

### §58.8 証跡 (すべて `tmp\re\`)
- 解析 md: `s58_ai.md` / `s58_quest.md` / `s58_save.md` / `s58_chargen.md` / `s58_craft.md`
- 全数テーブル: `s58_qst_condtable.txt` (条件関数 169 件)
- 証跡: `s58_ai_1..7_*.txt` / `s58_qst_1..6_*.txt` / `s58_save_1..11_*.txt` / `s58_cg_1..12_*.txt` / `s58_craft_1..10_*.txt`

## §59 Phase 1 Wave 5 統合（2026-10-17）— 高優先残件の消化

**ステータス: 部分完了 (Phase 1 の高優先残件はほぼ消化)。** 各テーマ md の末尾に「Wave 5 追補」節を追記済み。Phase 1 残件の総数は概算 80 件まで減少 (中・低優先が中心)。1-7 (セーブ) のバイナリ突合は実 `.ess` サンプル不在のため保留。

### §59.0 表記
- [確定] = 逆アセンブリ直接確認 / [推定] = 論理推定 / [未確定] = 未解決。詳細は各 md (`tmp\re\`) を参照。

### §59.1 戦闘 (`s57_combat_full.md` §15, 1-1)
- **dmgInt の符号規約 (高優先) 解決** [確定]: `[esp+0x5c]` の書込元 2 箇所 (0x5FEDEA の z 差 / 0x5FF5A2 の無変換複写) に符号反転は無い。`[esp+0x18]` は 0x484F80 由来で全乗算因子が非負、かつ `edi.vt+0x2C4` = 0x5F3870 (HP 適用、dmg ≤ 0 で即 return) へ渡る → **dmgInt は常に非負**。
- 帰結 [確定]: KB (0x547690) は正値で成立する。一方 KD の 0x5475D0 は `T = dmg·(−3.0) < 0` を要求するため、**通常ヒットでは成立しない (実質デッドコード)**。実際の KD は疲労切れ自動 KD と Marksman Perk のみ。→ **移植仕様の判断が必要** (挙動再現か省略か)。
- 攻撃起点 [確定]: 0x5FC890 (vtable 間接、Actor/Character/Creature/PC) と 0x60A640 (E8 ← 0x60DB38)。両関数の中間 0x5FCB80 / 0x60A840 から FEBF0 へ到達。
- スニーク倍率 [確定]: `fDamageSneakAttackMult` (4.0) は未使用。実体は **0x5477F0** が `fPerkSneakAttack{Melee,Marksman}*` 表から AV 0x1F (Sneak) ランクで選択する。
- 弓 [確定]: 投射物は 0x484F80 を再利用 (投射物側 caller 0x60CA4C / 0x60CA60)。速度は 0x60C960 が fArrowSpeedMult / fArrowWeakSpeed を適用。
- 罠 [確定]: 0x608965 / 0x69F8DE が投射物種別 (flags & 0x3F == 14) で fProjectileKnockMultTrap = 0.05 を選択。
- **方法論メモ (重要)**: コードは GMST のスロット VA を float 直読みする (起動時初期化)。静的ファイル上のスロット VA は既定値と一致しないため、既定値の照合は既定値テーブル側アドレス (例 fKnockdownDamageMult = −3.0 @0xA57B08) で行う。
- 残: 中 4 (矢の重力・射程減衰式、罠ダメージ本体、武器速度、ブロック成立条件) / 低 2 (0x5F0EE0・0x5EE760 内部、AV 対応表) + 派生小残件 (スニーク倍率の乗算点、0x60DB38 の呼出元、投射物専用命中経路の有無)。

### §59.2 魔法 (`s57_magic.md` 節 12〜18, 1-2)
- **vtable の正体** [確定]: 耐性/吸収/反射は「Actor セカンダリ vtable」ではなく、**Actor+0x68 の MagicTarget サブオブジェクト vtable 0xA6DFF4** (COL 0xAC3204、offset 0x68)。スロット +0x20 / +0x24 / +0x28 = 0x5E5240 / 0x5E54A0 / 0x5E5520 (全スロット確定)。
- 吸収 0x5E54A0 の**第 4 引数 flag = 1 は反射由来** [確定]: 反射 0x5E5520 は成立時に反射先 MagicTarget の vt+0x24 (吸収) を flag=1 付きで呼び、chance を `fReflectedAbsorbChanceReduction` (0xB38290) = 0.5 倍する (§57 の [推定] を [確定] 化)。
- 型記述子 [確定]: 0xB03070 = Actor / 0xB0320C = AlchemyItem / 0xB03280 = MagicItem / 0xB0373C = IngredientItem / 0xB03834 = MagicCaster。0x9832E6 は型付き FormLookup。反射は `(Actor|MagicCaster)`、耐性は `(Alchemy|Magic)` で引く。
- 耐性 0x5E5240 の全体構造と早期終了条件、`0x548AD0 = (a/100)·(1 − b/100)` を確定 [確定]。
- 呼出順序 [確定/一部]: vtable 順 = 耐性 → 吸収 → 反射、および反射 → 吸収の入れ子まで確定。外側の適用順は上位適用関数が `[reg+0x68]` 基点で観測できないため [未確定] (次の一手: 間接呼出 `mov reg,[vt]; call reg` の 0x694xxx〜0x69Fxxx 帯の総当たり)。
- MGEF → クラス [部分]: クラス vtable 群の共通尾部とクラス固有生成スロット (+0x04 = クローン) を確定。生成ファクトリ候補 0x68ED40 を発見。
- 否定的確定 [確定]: 3 関数は仮想関数で直接呼出 0。`call [reg+0x20/24/28]` 形式は 0x50〜0x80 帯に不在。`[reg+0x68]` 基点の複数スロット同時呼出も不在。
- 残 7 (未確定 4 / 部分 3)。

### §59.3 スクリプト VM (`s57_script_vm.md` Wave 5 追補, 1-6)
- **R2 解決 (イベント送出)**: キュー実体 = **ScriptEventList** (vtable 0xA49DA4、ctor 0x4FBAA0)。投入 0x4FBF90 → 0x4FB580 (form ノード +4 に bit を OR)、判定 0x4FB5F0、実行 0x4FBE00 / 0x4F9EC0 [確定]。
- **イベントビット表** [確定]: OnAdd = 0x1 / OnEquip = 0x2 / OnDrop = 0x4 / OnUnequip = 0x8 / OnDeath = 0x10 / OnMurder = 0x20 / OnKnockout = 0x40 / OnHit = 0x80 / OnHitWith = 0x100 / OnPackageStart = 0x200 / OnPackageDone = 0x400 / OnPackageChange = 0x800 / OnLoad = 0x1000 / OnReset = 0x80000000。
- 送出 site **77 件**を列挙 [確定]。主要発火元: OnDeath 0x5EA000 / OnHit 0x5EE468・0x5FF626 / OnDrop 0x4D878B / OnEquip 0x5FAEF1 / OnAdd 0x4D8738 / OnLoad 0x4422E5。
- OnActivate (id 0x02) のみ別機構 [推定-強]: impl 0x503F90 は 0x4FB5F0 ではなく `obj+0x44`（BaseExtraList）上の extra データを扱う。**訂正（V138 §3・V144 適用）**: 実体は **test = 0x4D8260（→0x41F830、extra type 0x13 の node+0xC バイトを演算）** / **clear = 0x4D82E0（→0x423E50）** で、OnActivate の呼出しは test → **clear×2**。set は **0x4D8270（→0x423DF0）**（OnActivate からは呼ばれない）。旧「`obj+0x44` のフラグビットを直接 test/set」は不正確（格納先は extra 0x13 ノードで、`+0x44` 直下のビットではない）。
- **R7 解決 (bytecode)**: 静的データ源 **`Oblivion3.esm`** から SCDA を直接抽出し **2,393 / 2,393 完走** (807,893 B / 65,628 命令) [確定]。命令形式は `[u16 op][u16 argLen][argLen]`。
- **R6 解決**: **0x001C は長さ無しの固定 4 バイト** `[u16 op][u16 refSlot]` (参照スロット接頭辞)。§57 の「argLen 1..37」は mis-parse で、その値は参照スロット番号だった [確定]。
- **R4 解決**: GMST 値スロットは **0xB09E28** (5.0f、`fQuestScriptDelayTime:MAIN`)。読取 site 0x4FBCB2 / 0x4FBD3D / 0x4FBE7E / 0x4FBEDD (ランナー 0x4FBB60 / 0x4FBE00 内) [確定]。§57 の「要素 0xB09E2C」は誤り。
- R3 部分解決 (実用上充足) [確定]: VMSingleton 0x516970、新フレーム 0x517810、RunScript ラッパ 0x4F9F00 / 0x4F9F30 / 0x4F9F60、起動 0x4F9EC0、イベント実行 0x4FBE00、参照解決系文実行 0x516835。
- 方法論メモ: `scda_cache.pkl` の代替として **ESM 静的データ直読**が有効 (実行時バッファ不要、再現可能)。
- 残 4 (中 2: R5・R8 / 低 2: R9・R10)。

### §59.4 キャラクタ生成・レベルアップ (`s58_chargen.md` Wave 5 追補, 1-8)
- **命名/実体不一致の解消** [確定]: **menu 0x408 (skills_menu.xml) の mode 3 = 星座ピッカー**。0x5D6390 mode 3 は BSSimpleList `[0xB33A98]+0x8C` (星座フォーム列) を列挙し、`player vt+0x268 = GetBirthSign` と一致する行を既定選択する (0x5D67B7〜)。`ShowBirthSignMenu → 0x57A9B0 → 0x5D6390(0,3)` は正しい。
- **menu 0x405 (BirthSignMenu) は名前登録のみ** [確定] (0x58A0A0 レジストリ、`push 0x405` は 0x58A5FF の 1 件のみ)。EXE に `birthsign_menu.xml` の絶対パス文字列は存在しない (chargen XML は skills / race_sex / class の 3 件のみ)、生成関数なし。星座フォームは formType = 0x11。
- スキル進捗 → 実 +1 ブレーカ [確定]: **0x668B30** が `[+0x130+local] += amount` し、閾値 0x65FAD0 到達で 0x668070(form,0,dl) を呼ぶ。0x668070 は arg2 == 0 で進捗を閾値分消費して実 +1。他呼出元: 0x66A3D0 (強制 +1) / 0x4B5720 (教本系) / 0x66C200 (ロード・chargen 適用)。
- `[player+0x5B4]` = **BSSimpleList** [確定]: 0x6648D0 (++) / 0x664970 (読) は遅延生成。0x65FB30 が 10 到達ごとに区間リセット、0x65FBB0 がクリア。**ApplyLevelUp 0x66C3E0 は属性ボーナス適用 (0x668440) の後に 0x65FBB0 でクリア**し、その後 `[+0x184] -= 10` → `[+0x5BC] = 0` → `[+0x1DC]`。
- VM: `AddSpell` = 0x514950 / `RemoveSpell` = 0x510B90 (生 E8 呼出元 0、VM 専用) [確定]。`GetIsPlayerBirthsign` helper = 0x4F8370。
- 残 6 (最優先: 星座能力 (spell/ability) の付与処理 VA — 選択は `player+0x590` に保存される所まで確定、付与本体は未特定。候補: chargen 確定系 0x5D7090 (`[0xB3A6D1]=1`)、0x5D6D20 / 0x5D70C3 (`player+0x590` 参照)。次の手: actor vt+0x2DC (AddSpell 同系) 経路か ESM chargen クエスト側)。

### §59.5 経済・所持品 (`s57_economy.md` Wave 5 追補, 1-9)
- **価格経路の完全化** [確定]: 基礎価値 V → `coef(有効交渉スキル, disposition) ± 0.01·[Player+0x11C]` → `× V` → `ceilf(0x484370)`。乗算箇所は 0x488F49 (買) / 0x4890EC (売)、ceil 呼出は 0x488F58 (買) / 0x489136 (売) — いずれも FUN_00488e50 内 (範囲 0x488E50–0x4891BF。Ghidra のリスト順はアドレス順でなく、0x4890EC は同一関数内。逆エッジ `jmp 0x488EF0` で確認)。ラッパ先頭: **0x5E11A0 = sell / 0x5E1200 = buy / 0x5E1500 = haggle**。`0x547B90` = 有効スキル (`clamp(skill + 0.4·Luck − 20, 0, 100)`)。BarterMenu は `coef × 100` を百分率表示。
  - 0.01 は係数式 0x5481C0 / 0x548240 の内部 (R6 解決)。残は `[Player+0x11C]` の名称と vt+0x224 / vt+0x284 の index 対応のみ。
  - 買は基礎価値で床 (ceil < base なら price = base)、売は基礎価値で天井 (ceil > base なら price = base)。プレイヤー Barter > 3 なら両分岐とも price = base に上書き (@0x488F75– / 0x489153–、call 0x5F23B0 index 0x1D)。
  - 盗品割引はプレイヤー Barter < 1 のときのみ適用 (ゲート @0x4890FC): ceil 前に price · pct · 0.01 (@0x48911C / 0x489122)。pct < 0 (非盗品) は素通し (FUN_00484850 のセンチネル、v264 件2)。
  - 売は FUN_005FAA70 (@0x48916F) で商人ゴールドにサイレントクランプ (エラー無し)。
- **R1 前提を訂正** [確定]: 0x676EE0 は罰金額を計算しない (犯罪的オブジェクトの登録処理)。`vt+0x8C` = 0x65AA60 (3 クラス共通、登録/解除)。実式は `0x606140 (kind 別額) × 0x5234A0 (最大倍率) → [esi+0xC]->vt+0x254(fine)`。
- R2 整理 [確定]: 1500 = 0x6605A0 (アクター観測摘除) / 2000・3000 = 0x6773B0 (犯罪記録、interior/exterior) / 10000 = iCrimeAlarmRecDistance (登録ループ)。
- R11 [確定]: 専用ゴールド加減算関数は無く、Gold form アイテム転送で処理 (転送 0x492E70 / 0x5E4A00 → 0x487930、個数ゲッタ 0x4B2460)。
- R13 [確定]: cmd 51 の `vt+0x78` 拒否分岐と Gold form 比較分岐を確認。
- 残: 未解決 6 (R3・R4・R7・R9・R10・R14) + 一部前進 3 (R11 の重量・ドロップ関数、R12、R13) + 対象外 1 (R8)。重量集計・ドロップ関数は未特定。

### §59.6 §59 による訂正一覧
| 対象 | 旧記述 | 訂正 |
|---|---|---|
| §57.4 (R6) | 0x001C = ジャンプ終端 / argLen 1..37 | 0x001C は長さ無し固定 4 バイト `[u16 op][u16 refSlot]`。旧 argLen 値は参照スロット番号の mis-parse [確定] |
| §57.4 (§4.3) | fQuestScriptDelayTime の要素 = 0xB09E2C | 値スロット 0xB09E28、読取 site 0x4FBCB2 / 0x4FBD3D / 0x4FBE7E / 0x4FBEDD [確定] |
| §56.1 / §57.1 | KD 0x5475D0 は通常ヒットで成立 | dmgInt は常に非負 → KD ロールは実質デッドコード。実 KD は疲労切れ自動 KD + Marksman Perk [確定] |
| §57.5 (§2-2 / §3-5) | 0x676EE0 = 罰金処理、vt+0x8C が金額算術 | 0x676EE0 = 犯罪的オブジェクト登録。金額は 0x606140 × 0x5234A0 → [esi+0xC]->vt+0x254(fine) [確定] |
| §58.4 | menu 0x405 = BirthSignMenu の起動 | 0x405 は名前登録のみ。実体は menu 0x408 の mode 3 = 星座ピッカー [確定] |
| §57.2 | Actor セカンダリ vtable | Actor+0x68 の MagicTarget サブオブジェクト vtable 0xA6DFF4 (offset 0x68) [確定] |
| 方法論 | GMST スロット VA で既定値を読む | 既定値は既定値テーブル側 (例 0xA57B08) で照合。コードはスロット VA を起動時初期化後に読む |

### §59.7 Phase 1 残件サマリ (Wave 5 後)
- 戦闘 6 (中 4 / 低 2 + 派生) / 魔法 7 / 疲労・死亡 15 / SVM 4 / 経済 9 / AI 11 / クエスト・対話 8 / セーブ 8 (実 `.ess` 待ち) / キャラ生成 6 / 錬金・修理等 9。
- 概算合計 ~83 件。高優先はほぼ消化済みで、残りは中・低優先が中心。
- 移植判断が必要な項目: KD 0x5475D0 の実質デッドコード化への対応、実 `.ess` サンプル取得、ContainerMenu 再オープン挙動、難易度式の移植修正。

### §59.8 証跡 (すべて `tmp\re\`)
- 追補先 md: `s57_combat_full.md` §15 / `s57_magic.md` 節 12〜18 / `s57_script_vm.md` Wave 5 追補 / `s58_chargen.md` Wave 5 追補 / `s57_economy.md` Wave 5 追補
- 証跡: `s59_combat_1..4_*.txt` / `s59_magic_rra_raw.txt`, `s59_magic_vt_td_xref.txt`, `s59_magic_effectdispatch.txt` / `s59_svm_r2*.txt`, `s59_svm_r7*.txt`, `s59_svm_r3_start.txt` / `s59_cg_1..14_*` / `s59_eco_1..12_*.txt`
- SCDA 全数 (ESM 直読): 2,393 スクリプト / 807,893 B (証跡内)

### §59.9 KD / KB 実装の再検証（§59.1 の精密化・ユーザー指摘による）

ユーザーの指摘を受け 0x5475D0 (KD) / 0x547690 (KB) を再検証した。GMST 名・既定値・参照 site は B10 全数表 (`s50_gmst_full.txt`) と一致した。

| GMST | スロット VA | 既定値 | 参照 site |
|---|---|---|---|
| fKnockdownDamageMult | 0xB36F98 | −3.0 | 0x547609 (KD) |
| fKnockdownDamageBase | 0xB36F90 | 0.0 | 0x54760F |
| fKnockdownAgilMult | 0xB36F88 | 1.0 | 0x54761D |
| fKnockdownAgilBase | 0xB36F80 | 0.0 | 0x547627 |
| fKnockdownChance | 0xB36FA0 | 0.25 | 0x54763D |
| fKnockbackDamageMult | 0xB36FC0 | 10.0 | 0x5476C3 (KB) |
| fKnockbackDamageBase | 0xB36FB8 | 50.0 | 0x5476C9 |
| fKnockbackAgilMult | 0xB36FB0 | −0.008 | 0x5476D7 |
| fKnockbackAgilBase | 0xB36FA8 | 1.0 | 0x5476E1 |
| fKnockbackForceMax | 0xB36FC8 | 512.0 | 0x600014 / 0x60002D |

共通部品 [確定]:
- `curve(x)` = 0x547F00 = `fFatigueBase (0xB37530 = 1.25) − (1 − x)·fFatigueMult (0xB37538 = 0.5)`。引数 x は疲労比 `0x5F4880(victim)`。
- `eff(A, B)` = 0x547B90 = `clamp(A + B·0.4 − 20, 0, 100)`。KD/KB では (Agility, Luck) を渡す。
- `C = curve(x)·eff(Agility, Luck)`

数式 [確定]:
- **KD** 0x5475D0: `chance = min( (fKnockdownDamageMult·dmg + fKnockdownDamageBase) / (fKnockdownAgilMult·C + fKnockdownAgilBase), fKnockdownChance )` = `min(−3·dmg / C, 0.25)`。成立は `(rand()%100)/100 ≤ chance`。
- **KB** 0x547690: `force = (fKnockbackDamageMult·dmg + fKnockbackDamageBase)·(fKnockbackAgilMult·(eff/C) + fKnockbackAgilBase)` = `(10·dmg + 50)·(1 − 0.008·eff/C)`。fKnockbackForceMax (512.0) でクランプ。

**到達性の精密化 (§59.1 の「実質デッドコード」を置換)** [確定]:
- 分子 = `−3·dmg`。`trunc(damage) ≥ 1` の通常ヒットでは chance < 0 → 判定は `(rand%100)/100 ≤ chance` で常に偽 → **KD は到達不能**。
- `trunc(damage) == 0` (端数ダメージ、または完全軽減で 0) なら chance = 0 となり、成立するのは `rand()%100 == 0` のときのみ → **約 1% で KD**。
- `trunc(damage) < 0` は通常のダメージ経路では発生しない (0x484F80 由来、全乗算因子が非負) [確定]。
- したがって正しい表現は「**damage の整数部が 1 以上では到達不能、整数部が 0 のときのみ約 1% で成立**」。「デッドコード」は不正確な断定だった。
- 加えて KD ロールに到達するには 0x600218 の `[esp+0x3c] == 0.0` ゲート通過が必要で、疲労 ≤ 0 の自動 KD はロールを経由しない (0x600248 → 0x60028E) [確定]。
- 移植方針 (更新): 通常ヒットで KD が起きない挙動を再現するのが安全。mod による fKnockdownDamageMult 変更に備えるなら式ごと実装する。

dmg の出所 [確定]: `[esp+0x5c]` ← 0x5FF5A2 で `[esp+0x18]` を複写。直前に 0x5FF57C〜0x5FF58E で `[esp+0x18] *= (1 − n/100)` (n = 1..0x62) の軽減スケールが掛かる。damage は 0x484F80 由来。

証跡: `tmp\re\s59_kd_verify.txt` (callers と本体) / `tmp\re\s59_kd_verify2.txt` (curve・eff・KB 本体) / `s50_gmst_full.txt` (GMST 名・既定値・refs)。

## §60 Phase 2 Wave 6a 統合（2026-10-17）— オーディオ / 入力 / CRT・乱数 / ファイル I/O

**ステータス: 部分完了。** Phase 2 (エンジン系) の第 1 弾。ロードマップ 2-4 / 2-5 / 2-6 / 2-7 を [~]。番号は報告書の連番に従い §60 以降とし、ロードマップの「Phase 2 → §61〜§70」表記を「§60〜」に改める。

### §60.0 表記
- [確定] = 逆アセンブリ直接確認 / [推定] = 論理推定 / [未確定] = 未解決。詳細は各 md (`tmp\re\`) を参照。

### §60.1 オーディオエンジン (`s60_audio.md`, 2-4)
- 2 系統 [確定]: **DirectShow** (`.mp3` ストリーム、`CoCreateInstance(CLSID_FilterGraph)`、AM+0x70 = IGraphBuilder、AM+0x74 = IBasicAudio) と **DirectSound8** (`.wav`・声、DSOUND ord#11)。DirectMusic は不使用。
- **訂正 (§56.2)** [確定]: AM+0xA6 = bAudioActive。予約 start は `A6 != 0 → 相対 (−arg2)` / `A6 == 0 → 絶対 (now + arg2)`。旧記述は逆だった。
- **訂正 (§56.2)** [確定]: FUN_6AD030 に type bit2 (0x4) テストは無い (bit1 (0x2) と bit3+4 (0x18) のみ)。
- **訂正 (§50 C3)** [確定]: `[0xB161D8]` は「フェード秒」ではなく **fDSoundRolloffFactor = 4.0** (DS3D リスナーへ適用)。
- 楽曲フェード窓 = **1700ms**。立ち上がりは `(2t − 1)·[2F8]` (後半 850ms 線形)、定常ランプ ±0.02/tick、`diff < 0.02` でスナップ。
- 音量は **5 スライダー** (Master / Voice / Effects / Foot / Music)、既定 1.0 / 0.8 / 0.8 / 0.8 / 0.3。commit = FUN_595A20。カテゴリ写像は type bit2 = Voice / bit3 = Foot。
- mB 変換 = `trunc(2000·log10(max(v, 1e-5)))`、クランプ [−10000, 0]。`[0xA785E8]` = 1e-5 は FUN_6B6F20 の 1 箇所のみ。
- 0x65A9C6 / 0x65AC82 は FUN_6AE0A0 の 3D エミッタ wrapper (0x65A970 / 0x65AC50) からの呼出。FUN_6AC210 (StopAllSounds) の呼出元 6 件。
- 3D [確定]: min = `form[+0x38]×5`、max = `form[+0x39]×100`、rolloff = 4.0、リスナー = IDirectSound3DListener (0x279AFA84)。**EAX / リバーブ / 明示ドップラーは無し**。字幕は音量を持たず GamePlay 真偽値。
- 残 7 件 (AM+0xDC bit2、type bit 0x20 の意味、フェード変数同定、min/max スロット対応 vt+0x40/44、0x6AB420 GetState、ctor FLT_MAX、DS3D パラメータ無しの最終確認)。

### §60.2 入力系 (`s60_input.md`, 2-5)
- **DirectInput8 単一 API** [確定] (DirectInput8Create のみ。XInput 未インポート)。device 0 = keyboard / 1 = mouse / 2 = gamepad。
- アクション = **29 件 (ID 0〜28)** + 特殊 3 件 (29 = Esc / 30 = grave / 31 = SysRq)。ID = 名前テーブル index。名前テーブル **0xB02BB8** (29 件)。
- キー割当 = `inputMgr+0x1B7E` の **byte[3][29] (stride 0x1D、0xFF = 未割当)**。
- 既定キーは **FUN_00403960 (ResetBindings) にハードコード**で、同梱 `Oblivion_default.ini [Controls]` と完全一致 [確定]。→ 依頼時の「0x403520 = actionId↔既定キー対応表」は不正確。**0x403520 は実行時バインディング照会** (call 95、mode = held / edge / changed) で、アクション判定の唯一入口。
- 保存/ロード = `[Controls]` に `Name=%08X` (keyboard << 16 | mouse << 8 | gamepad)。save = 0x404400 / load = 0x404540。
- 予約キー {Esc, grave, 0xB7, 1-8, F1-F4} はリバインド不可 (0x403F50 / 0x403B80)。
- 入力経路 [確定]: DirectInput poll 0x4046A0 → 状態配列 +0x18F4 / +0x19F4 → 0x403520 → ワールド/メニュー分配。QuickSave = F5 / QuickLoad = F9 (§58.3 と整合)。
- 入力抑制 = **破棄ラッチ 0xB3A6D4** + **inputMgr 有効ビット ([this]&1)** の 2 系統 (ReleaseAll 0x404010)。
- 残 6 件 (ID 30 grave の実呼出経路、ゲームパッド物理ボタン対応、mode 意味の厳密化、+0x1BD5 の 8 方向レイアウト、0x9F6000 先頭 init、方向既定値)。

### §60.3 CRT / 数値ヘルパ / 乱数 (`s60_crt.md`, 2-6)
- **決着** [確定]: `0x9828C0` = CRT **`_ftol2` でゼロ方向切り捨て** (cvttsd2si)。「__ftol = 四捨五入」は誤り。→ §57 の各所の解釈をこの定義で読む。
- 丸め系 [確定]: `0x404F70 = floorf` / `0x484370 = ceilf` / `0x4842F0 = truncf` / `0x4843B0 = round 相当 (half-up = floor(x + 0.5))`。
- 数学関数 [確定]: `0x985B70 = pow` / `0x986CD0 = log10` / `0x986B80 = ln` / `0x982C30 = sqrt` / `0x982BFA = fmod`。
- 乱数 [確定]: **`0x9859DD = MSVC rand()`** (LCG 214013 / 2531011、`(state >> 16) & 0x7FFF`、RAND_MAX = 32767)、`0x9859D0 = srand`、`0x985994 = time seed`。`0x47DF80 = Rand(seed)` ラッパ (seed = 0 で time 遅延 seed)、`0x47DFD0 = rand_range`、`0x47FB70 = 確率 bool`。**単一グローバルストリーム** (per-thread seed = ptd+0x14)。
- 値域変換パターン: `%100` / `%N` / `/32767` / `1 + floor(rand/32767·max)` / `min + rand·(max−min)/32767`。
- 境界 [確定]: NaN は評価器で unordered 分岐 (onlyif → 偽、例外なし)。ftol 範囲外 → INT_MIN。整数オーバーフロー保護なし (div/mod の 0 除算ガードのみ)。
- **移植注意** [確定]: 移植版は `std::mt19937` / `std::rand` を使用中のため乱数列が不一致 → **MSVC LCG (0x9859DD) へ置換必須**。`round` は half-up であり C++ `std::round` (half-away) は負値で不一致。取引経路 (FUN_00488e50) は買/売とも ceilf(0x484370) (買 @0x488F58 / 売 @0x489136)。0x489399 = round(0x4843B0, half-up) は別経路 FUN_004891c0 (開始 0x4891C0) のもので、FUN_00488e50 内に該当呼出は無い (§57.5 の「round」表記の内訳、ディスアセンブリ tmp/re/s59_eco_3_usesites.txt で確定)。
- 残 6 件。

### §60.4 ファイル I/O・INI パス解決 (`s60_io.md`, 2-7)
- INI [確定]: Common API 直叩き + Setting クラス (`name:Section` 記述子) 経由。**読 0x4A8800 / 書 0x4A85F0** (jump table 0x4A8AE4 / 0x4A87D4、最大 9 型)。キー一覧 **36 セクション / 615 キー**を機械抽出 (`s60_io_ini_keys.txt`)。§12.3 の「INI リーダー未特定」を解消。
- ini 基準 dir 決定 [確定]: 0x40DF80 が `.\Oblivion.ini` の `[General] bUseMyGamesDirectory` を読み、1 なら SHGetFolderPathA で `My Games\Oblivion\` → **0xB3F280**、第 2 dir **0xB3F178** (Plugins.txt / BlendSettings 用)。初回起動で `Oblivion_default.ini` → `Oblivion.ini` を CopyFileA 生成。ログ (Warnings / ProgramFlow / ProgrammerOutput / StackTrace) を 0x494480 系で生成・削除。
- Controls [確定]: **29 キー名配列 0xB02BB8** (Forward..Grab) + セクション "Controls"、値は DIK 3 バイト `%08X` (§60.2 と整合)。
- BSA [確定]: BSArchive (vtable 0xA35D74、マジック "BSA"、版 ≤ 0x67 = 103)、ローダ 0x42EE80。master archive ロード **0x42F610** が sArchiveList (既定 6 本の順序) で優先度順に読込み、`%sPlugins.txt` (0xB3F178) を生成。プラグインロード順 = **Plugins.txt 行順** (読込 0x404B00、`#` コメント無視、0x447C50 解決 → 0x44FAD0 有効化)。
- Data パス = FileFinder (`FileFinder Paths` / `sBasePath`、"Data" 設定 0x40E682)。設置パス = レジストリ `Software\Bethesda Softworks\Oblivion` (0x40E6C0)。
- ファイル層 [確定]: IAT 直叩き (CreateFileA 8 箇所、whole-file read 0x448E20、BSFile スクリプトクラス 0x430BA0)。zlib は埋込 1.2.1 (§58.3 と整合)。
- エラー処理: ini 欠落 → 既定コピー、BSA 不正 → フラグ、マスター版不一致 → Warnings.txt、CD 無し → MessageBoxA。
- 残 7 件。

### §60.5 §60 による訂正一覧
| 対象 | 旧記述 | 訂正 |
|---|---|---|
| §56.2 | AM+0xA6 の予約 start の絶対/相対 | `A6 != 0 → 相対 (−arg2)` / `A6 == 0 → 絶対 (now + arg2)`。旧は逆 [確定] |
| §56.2 | FUN_6AD030 序盤の type bit2 テスト | 存在しない (bit1 と bit3+4 のみ) [確定] |
| §50 (C3) | `[0xB161D8]` = フェード秒 | fDSoundRolloffFactor = 4.0 (DS3D リスナー) [確定] |
| §57 各所 | 0x9828C0 の丸めの混同 | `_ftol2` = ゼロ方向切り捨て。round 相当は 0x4843B0 (half-up) [確定] |
| 依頼前提 | 0x403520 = actionId↔既定キー表 | 0x403520 は実行時照会。既定は 0x403960 + Oblivion_default.ini [確定] |
| §12.3 | INI リーダー関数未特定 | 読 0x4A8800 / 書 0x4A85F0 + Setting クラス。キー 615 件を抽出 [確定] |
| 移植側 | RNG = std::mt19937 | MSVC LCG (0x9859DD) と不一致 → 置換必須 [確定] |

### §60.6 Phase 2 の残件 (Wave 6a)
- 2-4 音響 7 / 2-5 入力 6 / 2-6 CRT 6 / 2-7 I/O 7 = **26 件**。各 md の残件節を参照。
- 未着手: 2-1 レンダラ / 2-2 Havok 物理 / 2-3 アセットストリーミング (Wave 6b)。

### §60.7 証跡 (すべて `tmp\re\`)
- md: `s60_audio.md` / `s60_input.md` / `s60_crt.md` / `s60_io.md`
- 全数: `s60_input_actions.txt` (29 + 特殊 3) / `s60_io_ini_keys.txt` (615 キー)
- 証跡: `s60_audio_*` (9) / `s60_input_*` (10) / `s60_crt_*` (8) / `s60_io_*` (9)

## §61 Phase 2 Wave 6b 統合（2026-10-17）— レンダラ / Havok 物理 / アセットストリーミング

**ステータス: 部分完了。** Phase 2 全 7 項目が部分解析済み。残件は各 md の残件節を参照。

### §61.0 表記
[確定] / [推定] / [未確定]。詳細は各 md (`tmp\re\`) を参照。

### §61.1 レンダラ (`s61_render.md`, 2-1)
- D3D9 動的ロード経路 [確定]: 0x761DF0 (Direct3DCreate9) / 0x763DE0 (CreateDevice)。グローバル 0xB42154 (ID3D9)、0xB42160 (IDevice9)。
- D3D9 vtable 呼出 16 種をマッピング [確定]: Clear(121 件), BeginScene(115), EndScene(21), Present(8), DrawPrim(6), SetRenderState(7) 等。
- シェーダパッケージ: `"shaderpackage%03i.sdp"` (0xA91658) で 001〜019 の 19 ファイル [確定]。
- BSShader クラス [確定]: BSShaderAccumulator (RTTI 0xA8CCC0)、BSShaderManager (0xA8F240)。
- D3DX9_27 全 IAT 関数 26 エントリを特定 [確定] (コンパイル、テクスチャ作成、数値計算)。
- BeginScene(115) >> EndScene(21) の非対称性 → マルチパスレンダリング構造を示唆。
- SetLight の vtable 直接呼出は 0 件 [確定] → 固定関数パイプライン利用を示唆。
- 残 6 件 (SetLight 機構、DrawIndexedPrimitive 経路、シェーダハンドルテーブル、天候ロード、Portal/DMap、Occlusion)。

### §61.2 Havok 物理 (`s61_havok.md`, 2-2)
- Havok 4.0 系 [確定] (hknp 名前空間無し)。55+ の bhk 型が static initializer 0x88B2A0 で登録。
- 0x679340 = bhkWorld queue (body → world 追加)。ecx = 0xB3BD00 (Havok コンテキスト)。callers = 死亡/KO 経路 (2 件) [確定]。
- 0x8907A0 = impulse apply。5 callers (KB 経路、KD 状態機械、CharacterProxy 速度) [確定]。
- Havok グローバル [確定]: 型マネージャ @ 0xB3FB80、コンテキストシングルトン @ 0xB3BD00。
- キャラクター状態 FSM 6 状態 [確定]: OnGround / InAir / Jumping / Flying / Projectile / Swimming。
- 移植マッピング [確定]: `physics/` は基本機能を Jolt で実装済み。不足はインパルス適用 (AddImpulse)、Body 追加キュー、CharacterState FSM (CharacterVirtual 代替可) の 3 点。
- 残 8 件 (bhkWorld step/生成、RayCast pick 経路、衝突フィルタ、ラグドール constraint)。

### §61.3 アセットストリーミング (`s61_stream.md`, 2-3)
- セル範囲決定関数 0x5AFE00 [確定]: プレイヤーレベルから SceneGraph 負荷境界を 9 段階で設定。
- フォーム型 0x3C (Cell) 処理 [確定]: 0x5209A7 (セル構築)、0x58D126 (ESM 読込)、0x5D9C89 (親 World リンク)。
- テクスチャロード経路 0x760D80 [確定-強]: DDS/DXT1-5 検出、BSA reader 0x42C8E0 経由、キャッシュ 0xB4205C / 0xB42060。※移植時は D3DXCreateTexture 置換とキャッシュ管理の再実装が必須。
- NiNode Pool [確定]: 0x40E5D5 で 3 サイズ (0x1F4 / 0x100 / 0x108)、0xB02020 プール管理。※Android カスタムアロケータに直接写像可能。
- LoadingMenu [確定]: 0x578E90 (開) / 0x57B950 (進捗) / 0x9F25C0 (文字列 "Loading area...")。§58.3 と連携。
- スレッディング: セルロード専用スレッド無し [推定]。bUseThreadedParticleSystem / Morpher / TempEffects は効果用。ローディングは同期的。
- GridsToLoad / uGridDistantCount [未確定]: INI/ESM GMST 経路だがコード・.data にポインタ無し。
- 残 6 件 (GridsToLoad 参照経路、テクスチャキャッシュ 0xB4205C 完全意味、NiNode ツリー NIF 組立経路、thread 実使用箇所)。

### §61.4 §61 による訂正一覧
| 対象 | 旧記述 | 訂正 |
|---|---|---|
| Pey No | (新規) なし | — |

### §61.5 Phase 2 残件サマリ
- 2-1 レンダラ 6 / 2-2 Havok 8 / 2-3 ストリーミング 6 / 2-4 音響 7 / 2-5 入力 6 / 2-6 CRT 6 / 2-7 I/O 7 = **46 件**。

### §61.6 証跡 (すべて `tmp\re\`)
- md: `s61_render.md` / `s61_havok.md` / `s61_stream.md`
- 証跡: `s61_gfx_*` (imports / vtable_calls / .py) / `s61_havok_1..5_*.txt` / `s61_stream_a1..c7_*.txt`

---

## §62 Wave 8 — レンダリングパイプライン (`s80_render_pipeline.md`)

### §62.0 概要
レンダリングの3層アーキテクチャを確定: Game Code (NiNode) → BSShaderAccumulator → DeviceWrapper → IDirect3DDevice9。

### §62.1 DeviceWrapper (0xBA7D98)
D3D9 デバイスをラップするゲーム内クラス。実 D3Dデバイスは `[wrapper + 0x50]`。

| vt offset | メソッド | 呼出件数 |
|---|---|---|
| +0x10 | CreateSurface | 408 |
| +0x14 | ReleaseSurface | 281 |
| +0x24 | Clear | 121 |
| +0x28 | BeginScene | 115 |
| +0x2C | EndScene | 21 |
| +0x30 | Present | 8 |
| +0x4C | SetTransform (0x8A9E20) | 2 callers |

SurfaceWrapper vtable 3種 (Main=0xA979A8, Shadow=0xA97A20/0xA97A98)。

### §62.2 BSShaderAccumulator (RTTI 0xA8CCC0)
Main class accumulating visible geometry → draw dispatch。デバッグ文字列: `"fra"` (FreezeRenderAccumulation), `"RenderAccumulation"`。

### §62.3 シェーダシステム
**品質レベル** (HLSL パスから):
- `lighting\1x\` — SM2 (基本)
- `lighting\2x\` — SM2拡張 (高品質)
- `lighting\3x\SM3` — SM3 (超高品質、48変種残)

**シェーダ種類**: SkyShader / WaterShader / WaterShaderDisplacement / WaterShaderHeightMap / ShadowLightShader / LightShader / Lighting30Shader / ShadowSceneNode。

**名前付き定数** (D3DXConstantTable):
`WorldTranspose`, `ViewTranspose`, `ProjectionTranspose`, `WorldViewProjTranspose`, `LightPos[0-3]`, `LightDir[0-3]`, `LightColor[0-3]`, `TransformBase`, `TransformBump`, `ShadowProjTransform` 等。

### §62.4 レンダーパス
| パス | 説明 |
|---|---|
| Main Scene | 主シーン (BeginScene 最多) |
| Shadow | ShadowSceneNode, 専用表面 0xF0, SM3DepthMap |
| Water | WaterShader, reflection/refraction/displacement |
| Sky | SkyShader, sky_quad.v.hlsl (fullscreen quad) |
| Grass | DrawShaderGrass |
| UI/Menus | 別領域 |

### §62.5 最大の発見: DrawIndexedPrimitive 直接呼出 = 0件
D3D9 vtable+0x78 (DrawIndexedPrimitive) を全コードスキャンした結果、**直接呼出がゼロ**。SetLight (vtable+0xE4) も 0件。DrawPrimitive (vtable+0x74) は 7件確認。

**解釈**: DrawIndexedPrimitive は何らかのラッパー関数経由。描画コールは D3D vtable を直接叩かず、中間関数を通す。B13 実機トレース必須。

**D3DX9_27 静的 import (IAT: 0xA28358〜0xA283B8)**:
D3DXCompileShaderFromFileA, D3DXGetShaderConstantTable, D3DXCreateTexture, D3DXCreateCubeTextureFromFileInMem, D3DXMatrixInverse/Multiply/Transpose, D3DXVec3Normalize, D3DXVec3TransformCoord/Normal, D3DXLoadSurfaceFromSurface 等。

### §62.6 移植対応 (D3D9→Vulkan/GLES)
| D3D9 | Android代替 |
|---|---|
| IDirect3DDevice9 | VkDevice / EGL context |
| IDirect3DSurface9 | VkImage / VkFramebuffer |
| D3DXCompileShaderFromFile | 事前コンパイル GLSL |
| D3DXConstantTable | GLSL uniform 直接対応 |

---

## §63 Wave 8 — コンソールコマンド + プロセススケジューラ (`s80_console_scheduler.md`)

### §63.0 概要
コンソールコマンドは 3階層テーブル (517エントリ) で dispatch。HighProcess スケジューラは 4優先度キュー管理。

### §63.1 コンソール dispatch (0x4FCA70)
3階層を順次 `stricmp` (0x98262D) で走査:

| テーブル | 内容 | エントリ数 |
|---|---|---|
| Table 1 (0xB0A2C8) | Script Keywords | 16 |
| Table 2 (0xB0C8C0) | Script Functions | 370 |
| Table 3 (0xB0B420) | Console Commands | 131 |

エントリ構造: 0x28 バイト (long_name + short_name + flags + help + arg_flags + handler_ptr)。`"ADD NEW CONSOLE COMMANDS BEFORE THIS ONE!!!"` が終端センチネル。

### §63.2 コンソールコマンド一覧 (131件、Table 3)
| # | コマンド | 正式名 | Handler VA | 引数 |
|---|---|---|---|---|
| 1 | TST | Show | 0x502210 | 0x100 |
| 2 | SV | ShowVars | 0x5097A0 | 0x101 |
| ... | ... | ... | ... | ... |
| 17 | TGM | ToggleGodMode | 0x500D10 | 0x132 |
| 28 | COC | CenterOnCell | 0x5083C0 | 0x11B |
| 29 | SetGS | SetGameSetting | 0x514100 | 0x11C |
| 49 | FOV | SetCameraFOV | 0x511720 | 0x130 |
| 60 | COW | CenterOnWorld | 0x5085D0 | 0x13B |
| 72 | save | SaveGame | 0x5023D0 | 0x147 |
| 73 | load | LoadGame | 0x502500 | 0x148 |
| 101 | qqq | QuitGame | 0x5077E0 | 0x164 |
| 111 | tfc | ToggleFlyCam | 0x5013E0 | 0x16E |
| 131 | CFG | ClearFaceGenModelData | 0x506E90 | 0x182 |

全131件の対応表は `tmp\re\s80_console_scheduler.md` に完全記載。

**引数パース**: スペース区切り、括弧対応 `0x4FCB90`、カンマ空白skip `0x4FCBD0`。`player`/`target` 変数対応。

**重要なスクリプト関数 (Table 2, 370件) からも console 経由で呼べる**: `getav`, `modav`, `forceav`, `setav`, `additem`, `removeitem`, `placeatme`, `moveto`, `kill`, `resurrect`, `unlock`, `lock`, `setscale`, `setlevel`, `advlevel` 等。

### §63.3 HighProcess スケジューラ
**VTable**: 0xA71814 (16メソッド)。フィールド: +0x14 speed, +0x18 パックフラグ (subtype[0:9], priority[9:13], level[13:19])。

**4優先度キュー** (0xB3BD00 管理):
| レベル | トグルコマンド | フラグアドレス |
|---|---|---|
| High | THIGHPROCESS (0x5013F0) | 0xB3BDA0 |
| Middle High | TMHIGHPROCESS (0x5014C0) | 0xB3BDA2 |
| Middle Low | TMLOWPROCESS (0x501480) | 0xB3BDA3 |
| Low | TLOWPROCESS (0x501440) | 0xB3BDA1 |

**Update ループ** `0x675880`: 有効な各レベルの linked list を反復 → `ShouldRun` チェック → `Update(dt)`。毎フレーム `0x5012D8` から呼ばれる。

---

## §64 Wave 8 — パーティクル / 起動シーケンス / フレームタイミング (`s80_particle_startup_loop.md`)

### §64.0 概要
NiParticleSystem 全49 modifier カタログ、Borland CRT 起動順序、Timer::Update 完全式を確定。

### §64.1 パーティクルシステム (NiParticleSystem)
**継承連鎖**: NiParticleSystem → NiParticles → NiGeometry → NiRenderable → NiObjectNET → NiObject。

**NiPSysModifier 49種全カタログ** (全て `.rdata` 文字列対応):
- エミッタ: BoxEmitter / SphereEmitter / CylinderEmitter / MeshEmitter / VolumeEmitter
- 物理: GravityModifier / DragModifier / BombModifier / AirFieldModifier / TurbulenceFieldModifier / VortexFieldModifier / RadialFieldModifier / GravityFieldModifier / DragFieldModifier
- ライフサイクル: AgeDeathModifier / SpawnModifier / GrowFadeModifier / RotationModifier / PositionModifier
- 衝突: PlanarCollider / SphericalCollider / ColliderManager
- 色: ColorModifier / BoundUpdateModifier / MeshUpdateModifier
- コントローラ: EmitterCtlr / UpdateCtlr / ModifierActiveCtlr / 各種ModifierCtlr

**パーティクル描画**: Point sprites + HLSL (`particle.v.hlsl` / `particle.p.hlsl`) を D3DX 実行時コンパイル。`ParticleShader` 登録 0xA11620。`bUseThreadedParticleSystem` INI (0xA31434)。

### §64.2 起動シーケンス
**Borland C++ Builder** バイナリ (MSVC ではない)。EP: `0xBAF2ED`。

| フェーズ | 内容 | VA |
|---|---|---|
| 0: CRT | Borland exception table (0xBB1204, 217 DWORD) コピー | 0xBAF2ED |
| 1: WinMain | Timer生成, RegisterClass, CreateWindowEx, ShowWindow | 0x494950 |
| 2: D3D9作成 | Direct3DCreate9 → CreateDevice | 0x498F00 |
| 3: コンテンツ読込 | INI, ESM, BSA, MENU XML, Havok, Audio, Input, Shader | — |
| 4: メッセージループ | PeekMessage → Translate → Dispatch | 0x494F10 |
| 5: フレームループ | PerFrameUpdate (0x40D800) | — |

**メッセージループ構造** (0x494F10〜0x494B67): PeekMessageA で全メッセージを消費 → ゲームフレーム実行。OS メッセージを優先する標準ゲームループ。

**WinMain → フレームループ**: WinMain 中でサブシステム初期化 → 最後にメッセージループ → 各フレームで PerFrameUpdate (0x40D800) を呼ぶ。

### §64.3 フレームタイミング — Timer::Update (0x47D170) 完全式
```
dt_raw = (QPC_now - QPC_last) - accumulated_elapsed
if dt_raw <= 0: return 0 (paused)
if dt_raw == 0: dt_raw = 1 (最小 1 tick)
dt_float = dt_raw * 0.001 (倍精度, 0xA30E40)
if dt_raw > 166: dt_raw = 166 (最大 clamp)
dt_final = dt_float × fGlobalTimeMultiplier (0xB06704, 1.0f default)
```

**定数**:
| VA | 値 | 役割 |
|---|---|---|
| 0xA30E40 | 0.001 (倍精度) | QPC ticks → 秒変換 |
| 0xA3D14C | 166.66667f | 最大フレーム時間 clamp |
| 0xB06704 | 1.0f | fGlobalTimeMultiplier |

**FPS制限**: なし。可能な限り高速動作。dt 上限 clamp (166 ticks ≈ 6ms ≈ 166 FPS相当) のみ。

### §64.4 PerFrameUpdate シーケンス (0x40D800)
```
 1. FrameBegin (0x578F60)
 2. DisplayCheck (0x889A30)
 3. BeginFrame (0x498F00)
 4. frame_counter++ (0xB02C54)
 5. GetTickCount / QPC
 6. Timer::Update(dt)
 7. UI::Update(dt) (0x889810)
 8. Input::Update() (0x4046A0)
 9. WorldTick (0x433590)
10. フレームタイミング変数更新
11. Havok / Physics (0x7C1F50)
12. MenuUpdate (0x57AB70) + キー状態
13. Animation::Update(dt) (0x4029E0)
14. World::Update(dt) (0x440400)
15. Render::Frame() (0x6AE860)
16. EndFrame / Present (0x674A20)
```

**キー Global Variables**:
| VA | 型 | 説明 |
|---|---|---|
| 0xB33E90 | Timer | グローバルタイマ |
| 0xB33E9C | float | Timer::fDeltaTime (dt) |
| 0xB02C54 | int | フレームカウンタ |
| 0xB06704 | float | fGlobalTimeMultiplier |
| 0xB39DB0 | int | 直前の QPC delta |
| 0xB333A0 | ptr | World オブジェクト |
| 0xB333B8 | byte | フルスクリーンフラグ |

### §64.5 証跡 (すべて `tmp\re\`)
- md: `s80_render_pipeline.md` (452行) / `s80_console_scheduler.md` (485行) / `s80_particle_startup_loop.md` (518行)

---

## §65 Wave 8b — 最終残件一掃 (`s81_*`)

### §65.0 概要
D3D9描画ラッパー / HavokContext pending全50分類 / ストリーミング / 音響 / CRT / I/O の全残件を解決。

### §65.1 D3D9 DrawIndexedPrimitive ラッパー (`s81_draw_wrapper.md`)
**最大の発見: DrawIndexedPrimitive 直接呼出 = 0件 (確定)**

| 調査方法 | 結果 |
|---|---|
| vtable+0x78 ModRM CALL走査 | 0件 |
| DeviceWrapper `[this+0x50]` → vtable 走査 | 0件 |
| DIP UP variant (vtable+0x7C/0x80) | 0件 |

**D3D9ロード方式**: `LoadLibraryA("D3D9.DLL")` → `GetProcAddress("Direct3DCreate9")` — IAT非存在。

**DeviceWrapper 既知メソッド** (0xBA7D98):
| vt offset | メソッド | 呼出数 |
|---|---|---|
| +0x24 | Clear | 132 |
| +0x28 | BeginScene | 115 |
| +0x2C | EndScene | 21 |
| +0x30 | Present | 10 |
| +0x4C | SetTransform (0x8A9E20) | 1 |
| +0x58 | SetRenderState | 6 |
| +0x60 | SetSamplerState | 7 |
| +0x64 | SetTexture | 5 |
| +0x74 | DrawPrimitive (表面管理のみ) | 7 |

**DeviceWrapper 非ラップ (呼出0件)**:
SetVertexShader, SetPixelShader, SetStreamSource, SetIndices, SetVertexDecl, **DrawIndexedPrimitive**, SetLight。

**7つのDrawPrimitive呼出**: すべて表面管理関数 0x8CBC60 に集中 (レンダーターゲットフリップ/影/表面作成)。メインシーン描画ではない。

**DIPの正体 (仮説)**:
1. **BSShader内部関数ポインタテーブル** — D3Dデバイスvtableエントリを初期化時に内部配列にコピー、`call [table+index*4]` で呼出
2. **D3DX9 Effect framework** — ID3DXEffect::BeginPass/EndPass が内部でDIPを呼出 (D3DX9.DLL内部)

**移植戦略**: D3D9 proxy DLL が最も確実 (全DIP呼出をインターセプト)。

### §65.2 HavokContext pending全50分類 (`s81_havok_context_pending.md`)
全50メソッドを9サブカテゴリに完全分類:

| カテゴリ | 件数 | 説明 |
|---|---|---|
| Pending Queue B (ctx+0x48) push/pop | 8 | 遅延操作キューBのpush(4) / pop(4) |
| Pending Queue A (ctx+0x40) check/timer | 4 | 遅延操作キューAの状態確認・タイマ統合 |
| Pending Linked List (ctx+0x58) walk | 8 | 遅延操作リストの走査・検索・削除 |
| Sub-object A (ctx+0x68) init/walk/dispatch/op | 21 | サブオブジェクトAの初期化・巡回・ルーティング |
| Slot Array (ctx+0x28) search | 3 | スロット配列検索 |
| Tag management | 2 | Havokタグ管理 |
| Context validation | 3 | コンテキスト検証・後処理 |
| Debug/SEH | 2 | デバッグ・SEH |
| Sub-object B abnormal | 1 | 異常系処理 |

**重要**: 50件のいずれも collide(0x89D820), castRay(0x8A2650), hkWorld_queue(0x679340) を呼ばない — 純粋に内部コンテキスト管理。stepDelta は既分類の42件側に存在。

### §65.3 ストリーミング残件 (`s81_stream_audio_crt_io.md` Task A)
| 項目 | 状態 | 結果 |
|---|---|---|
| GridsToLoad参照経路 | RESOLVED | Setting class経由。実支配はSceneGraph境界システム0x5AFE00 (プレイヤーレベル→9段階) |
| Texture cache 0xB4205C/60 | RESOLVED | 5C=current, 60=limit。3書込/3読出完全特定 |
| Cell load thread | RESOLVED | CreateThread 0件 → セルロードは同期的。タスクスケジューラ0x98208B (700+ sites) が代用 |
| LOD blend | PARTIAL | LODManager/LODQuad/LODShaderProperty特定。正確なブレンドコードは未トレース |

### §65.4 音響残件 (`s81_stream_audio_crt_io.md` Task B)
| 項目 | 状態 | 結果 |
|---|---|---|
| AM+0xDC bit2 | RESOLVED | DirectShow "seek pending" フラグ。put_CurrentPosition(0) 制御 |
| type bit 0x20 | RESOLVED | 使い捨てUI/アクティベーションサウンド (bit0と併用 0x21) |
| Fade変数 [2E8/2EC/2F0/2F4/2F8] | RESOLVED | 各オフセットの読出/書込VA完全特定 |
| vt+0x40/44 | RESOLVED | +0x44=SetMinDistance, +0x40=SetMaxDistance (0x6B6C60で確認) |
| FLT_MAX | RESOLVED | リスナー初期位置センチネル (AM ctor 0x6ABEA7) |

### §65.5 CRT残件 (`s81_stream_audio_crt_io.md` Task C)
| 項目 | 状態 | 結果 |
|---|---|---|
| sin/cos SSE変種 | RESOLVED | SSE単精度なし。CRT double dispatcher経由 + 52 fsincos inline |
| hypot | PARTIAL | 0x9860F0 = asin (atari2(sqrt(1-x^2),x))。hypot本体は未発見 |
| exp/tan/atan | PARTIAL | exp core 0x994A80 (fyl2x+fldl2e+fscale)。tan/atan dispatcher未マッピング |
| srand呼出元 | RESOLVED | 13 sites: Rand()ラッパー10 + 明示的3 (0x6F6A2B, 0x7A47C4, 0x7C4FE4) |
| 価格ceil/round | RESOLVED | 買取=ceilf(0x484370) @0x488F58, 売却=ceilf(0x484370) @0x489136 (いずれも FUN_00488e50 内)。@0x489399 の half-up round は別経路 FUN_004891c0 |

### §65.6 I/O残件 (`s81_stream_audio_crt_io.md` Task D)
| 項目 | 状態 | 結果 |
|---|---|---|
| FileFinder | RESOLVED | FindFirstFileA 19 sites, FindNextFileA 6 sites |
| CSIDL 0x1C | RESOLVED | CSIDL_LOCAL_APPDATA → 0xB3F178。CSIDL_PERSONAL=5 → 0xB3F280 |
| Setting 9型 | RESOLVED | Reader 0x4A8AE4 / Writer 0x4A87D4 完全解読 (型0-8すべて対応) |
| Drive scan | RESOLVED | CD-ROM検出 0x404940 → [0xB33394] フラグ。起動時コピー保護チェック |

### §65.7 静的解析 最終ステータス
- §50〜§65 完了 (10,704行, FUN 631+, 約860KB)
- 全数テーブル 9本 (GMST 2304 / VM 532 / 条件169 / 入力29+3 / INI 615 / Havok 33 / NIF 237 / ESM 64 / MGEF 79)
- 最終残LOD blend / hypot / tan/atan は PARTIAL (移植に非必須)
- **唯一のブロッカー**: B13実機 .data ダンプ (Havok instance vtable / stepDelta slot / ContainerMenu再オープン挙動)

### §65.8 証跡 (すべて `tmp\re\`)
- md: `s81_draw_wrapper.md` (343行) / `s81_havok_context_pending.md` (651行) / `s81_stream_audio_crt_io.md` (305行)

## §66 魔法パイプライン深掘り 統合（2026-10-20）— Wave 1 (M1-M8) + Wave 2 (M9-M15)

### §66.0 概要

魔法システム全体を EXE 逆アセンブリで深掘りし、パイプライン全体を特定した。§57.2 (Wave 4a) で部分完了だった魔法解析を Wave 1 (M1-M8) + Wave 2 (M9-M15) で完結。

- Wave 1 (2026-10-19): M1-M8 完了 — パイプライン骨格・耐性/吸収/反射・詠唱・ActiveEffect・エンチャント・飛翔体
- Wave 2 (2026-10-20): M9-M15 完了 — ハンドラ実体・適用本体・コスト・配送・Poison・AI選択・残小物

証跡: `tmp\re\s90`〜`s98_magic_m*.md` (9ファイル)

### §66.1 パイプライン全体（確定）

```
Actor::Cast (vt+0x2D4=0x5E46C0)
  → コストチェック (0x4849C0, 固定値、スキル割引なし)
  → MagicCaster::deliverEffect (0x69BEC0)
      → vt+0x1c() bool で分岐:
          false → ターゲット直接解決 (touch/self)
          true  → 0x69AF30 飛翔体生成 (bolt/ball/spray/fog)
  → MagicTarget::dispatch (0x6A2CF0)
      → skip チェック (arg2.vt+0x20, SEFF vt+0x1c)
      → Reflect (vt+0x28, 0x5E5520)
      → Absorb (vt+0x24, 0x5E54A0)
      → MagicTarget::applyEffect (0x6A27F0)
          → 耐性 factor (vt+0x20, 0x5E5240)
          → ActiveEffect 生成 (magicSource.vt+0x04)
          → 0x68E170 で magnitude/duration スケール
          → vt+0x08 リスト挿入 → vt+0x10 アクティブ化
```

### §66.2 耐性/吸収/反射（M1/M4, s90, s91）

| 項目 | VA | 結果 |
|---|---|---|
| Resist factor | 0x5E5240 | `(1−F1/100)×(1−F2/100)`. F1=ResistMagic(64)/ResistPoison(67), F2=MGEF+0x68 |
| Absorb | 0x5E54A0 | AV52(SpellAbsorbChance) d100. 成功→Magicka回復 (vt+0x2a4 push 9) |
| Reflect | 0x5E5520 | AV53(SpellReflectChance) d100. 成功→攻撃者の吸収経由 |
| Armor bypass | 0x68D9F0 | byte[formType+4] ∈ {0x14=ARMO, 0x16=CLOT} → 耐性無効 |

AV名表 @0xB0A1A8 (73エントリ)。AV64=ResistMagic, AV67=ResistPoison 確定。

### §66.3 MGEF ハンドラ表（M3/M9, s91, s92）

登録テーブル @0x9FEA90 から 23 エントリ + 線形 if-chain で 9 コード (計 32)。

主要ハンドラ VA (vt+0x38 = per-frame tick):

| コード | ハンドラ VA | 分類 |
|---|---|---|
| CALM | 0x691B90 | A群 AI心理 |
| FRNZ | 0x693CC0 | A群 AI心理 |
| TURN | 0x6A80D0 | A群 AI心理 |
| INVI | 0x6A4E30 | B群 状態フラグ |
| PARA | 0x6A6440 | B群 状態フラグ |
| LOCK | 0x6A58D0 | C群 対象操作 |
| OPEN | 0x6A6240 | C群 対象操作 |
| DIAR | 0x6A4620 | C群 対象操作 |
| STRP | 0x6A7A80 | C群 対象操作 |
| DTCT | 0x6A4860 | D群 物理環境 |
| DARK | 0x6A4400 | D群 物理環境 |
| SUDG | 0x6A7C00 | D群 物理環境 |
| TELE | 0x6A7E40 | D群 物理環境 |
| REAN | 0x6A6DC0 | D群 物理環境 |

共通ヘルパ: getInnerCaster 0x6A1D70 / getTargetActor 0x699050 / baseTick 0x6A86F0。

### §66.4 適用本体（M10, s93）

| 項目 | VA | 結果 |
|---|---|---|
| applyEffect | 0x6A27F0 | factor→canApply→armor path→factory→scale→list insert→activate |
| removeDuplicates | 0x6A1F70 | [+0x11]==0 && [+0x08]==magicItem && [+0x24]==source && [+0x30]==form && MGEF match |
| markRemoved | 0x68EA10 | [+0x11]=1, arg≠0 → update(0.0) |
| MagicItem type | vt+0x18 | 1=Spell, 4=ScriptEffect, 5=Poison, 7=Alchemy, 8=Ingredient |

MagicTarget リスト: vt+0x08 → node {+0x00=ActiveEffect*, +0x04=next}。

### §66.5 詠唱コスト（M11, s94）

**Oblivion の呪文コストは固定値。実行時の学校スキル割引なし。**

| 項目 | VA | 結果 |
|---|---|---|
| getCost | 0x4849C0 | word[TESSpellItem+8] を float 化。bit slot 0x2E で上書き可 |
| 減算 | 0x488AA0 | cost ≤ magicka → 0x41EE90 で slot 0x2E 書込 |
| bit slot | 0x41E210 | [ecx+8..+0x13] (12B=96bit) テスト + [+0xc] アクセス |

### §66.6 配送トリガ（M12, s95）

| 項目 | VA | 結果 |
|---|---|---|
| deliverEffect | 0x69BEC0 | vt+0x1c() bool で touch/self vs projectile 分岐 |
| 飛翔体生成 | 0x69AF30 | [esi+8]=4 (発射中)、vt+0x20 で target 解決 |
| 状態値 | [esi+8] | 3=準備中 / 4=発射中 / 7=完了 |

### §66.7 Poison on-strike（M13, s96）

| 項目 | VA | 結果 |
|---|---|---|
| on-strike 効果適用 | 0x69BA90 | [weapon+0xc] effect list、[edi+0x10]==2 が on-strike |
| ActiveEffect 生成 | 0x69AC50 | effect list 走査 → 0x68E170 で magnitude スケール |

### §66.8 AI 呪文選択（M14, s97）

| 項目 | VA | 結果 |
|---|---|---|
| スコア計算 | 0x5E5690 | AI 行動フラグ (bit 0x800/0x2000/0x400) → 攻撃/防衛/中立 |
| ランク合成 | 0x51A9B0 | `(type<<4 + school)<<8 + cost` |
| 配送実行 | 0x60B7C0 | [ebx+0x78]=caster, [ebx+0x7c]=target, [ebx+0x80]=alt |

### §66.9 残小物（M15, s98）

| 項目 | 結果 |
|---|---|
| 0x68E170 flags 0x180 | scale-invariant (magnitude 不変) [確定] |
| dispatcher arg2.vt+0x20() | "already applied / invalid source" チェック [確定] |
| SEFF | dispatcher 内 "SEFF" コード検出 → arg2.vt+0x1c() skip |
| MGEF+0x68 ESM 書込元 | 未特定 (ESM 仕様書参照で実装可) |

### §66.10 Android 移植向け確定値

```cpp
// 1. Spell cost = fixed (no runtime school discount)
float getSpellCost(const SpellItem& s) { return static_cast<float>(s.baseCost); }

// 2. Resist factor
float resistFactor = (1.0f - f1/100.0f) * (1.0f - f2/100.0f);

// 3. Absorb/Reflect
if (d100() < target.getAV(SPELL_ABSORB_CHANCE)) absorbMana();
if (d100() < target.getAV(SPELL_REFLECT_CHANCE)) reflect();

// 4. Dispatcher skip
if (arg2.vt+0x20()) return;  // already applied / invalid

// 5. Magnitude scaling
if ((mgef.flags & 0x180) == 0x180) return;  // scale-invariant
if (mgef.flags & 0x100) duration *= factor; else magnitude *= factor;
```

### §66.11 残課題

1. Alchemy crafting (INGR→ALCH) 関数 — メニュー UI 内、未特定
2. Enchanting creation 関数 — メニュー UI 内、未特定
3. SEFF スクリプト VM 実行経路 (0x6A83D0 以降)
4. MGEF+0x68 の ESM パーサ書き込み箇所
5. AI スコア最終評価 0x51AE20 の float 計算式

### §66.12 証跡 (すべて `tmp\re\`)

- md: `s90_magic_m1_m2_pipeline.md` / `s91_magic_m3_mgef_dispatch.md` / `s92_magic_m9_handlers.md` / `s93_magic_m10_apply.md` / `s94_magic_m11_cost.md` / `s95_magic_m12_delivery.md` / `s96_magic_m13_alchemy_poison.md` / `s97_magic_m14_ai_spell.md` / `s98_magic_m15_misc.md`
- TODO: `TODO_magic.md` (正本) / `TODO_re49.md` T節 (同期)

---

## §67 Script VM MISS ハンドラ台帳（480 件）（2026-10-22）

### §67.0 概要

Android版 Script VM の移植率を定量化するため、`Oblivion.exe` の Script VM 関数テーブルを全数走査し、Android版で未実装のハンドラ（MISS）を **480 件** 特定・台帳化した。`tmp/re/annotate_db.json` に登録済みの 367 関数は除外している。

非掲載関係の内訳（2026-10-24 V15 監査）: MISS 480 = テーブル impl≠0 527 − annotate_db 登録 25 − 共有スタブ impl `0x977C50` 7 − 理由未特定 15（`impl==0` の 5 件は母数外）。**非掲載 opid 全体は 52 件**（詳細は `tmp\re\v015_v20_v22_ledger_audit.md` §3）。

- 対象: Script VM 関数テーブル `0xB0AF48`（532 エントリ、stride 0x28）
- 判定: 各エントリの実装関数を capstone で逆アセンブルし、共通シグネチャ（gate `0x4FAE80` 呼出）を確認
- 頻度: SCDA スキャン実測値（`tmp/re/copilot_archive/scda_opcode_table_out.txt`）
- 本節の原表: `tmp/re/svm_495_miss_addrs.md`

### §67.1 情報源 [確定]

| 項目 | 値 |
|---|---|
| VM 関数テーブル | 0xB0AF48 |
| エントリ数 | 532 |
| stride | 0x28 |
| gate / trampoline | 0x4FAE80 |
| opcode 名の出典 | `tmp/re/s57_svm_8_opcode_table.txt`（141 function opcodes）+ block-type 0x00〜0x1E |
| 頻度の出典 | `tmp/re/copilot_archive/scda_opcode_table_out.txt`（SCDA 実測） |
| 除外済み | `tmp/re/annotate_db.json` 既登録 367 funcs |
| MISS 件数 | 480 ※テーブル非掲載 52 opid あり（impl=0: 5 / annotate_db: 25 / 共有スタブ: 7 / 未特定: 15。V15 監査 2026-10-24） |
| opcode 範囲 | 0x0000 〜 0x1170 |

### §67.2 ハンドラ共通シグネチャ [確定]

```asm
push ecx              ; return slot
mov  ecx,[esp+N]      ; args
lea  eax,[esp+4]      ; out ptr
call 0x004FAE80       ; trampoline/gate
test al,al / jne      ; gate check
... (actual op) ...
mov al,1 / ret        ; return true
```

- 480 ハンドラの実装サイズは **153B〜160B** に収まり、全件が同一の prologue / epilogue を持つ定型関数である [確定]。
  - **訂正 (2026-10-23, V14)**: 上の [確定] は**台帳の Size 列の値を写しただけ**であり、
    **実関数長とは一致しない**。impl から capstone 線形デコード（`int3` または `ret`+`0xCC` 終端、
    上限 0x800）で実測したところ、**480 行中 Size と一致したのは 1 行のみ**、
    実体長は **38B〜1,423B+** に分散した（例: `opid 0x0011` Size 160B / 実測 **38B**、
    `opid 0x0015` 160B / **52B**、`opid 0x1000` 156B / **1,423B**、`opid 0x109E` 160B / **159B**）。
    Size 列は「160B 前後のスキャン窓長」的な値と見られ、**prologue/epilogue が全件同一**という
    断定も、短いハンドラ（18B のフラグ反転型）が存在するため成立しない。
    **呼出しリスト列の抽出には影響しない**（抽出は Size 列ではなく `int3`/`ret`+`0xCC` 終端規則）。
    本節の「定型関数」という構造的特徴（gate `0x4FAE80` → 実処理 → `mov al,1`）自体は有効。
- gate `0x4FAE80` は引数デコードと out ポインタ設定を担う共通 trampoline。移植側では `native_scda_bridge.cpp` の引数解決 1 箇所に集約できる。
- gate が false を返した場合のみ `xor al,al / ret` で早期復帰する（戻り値 true/false の二値）。
- 469 / 480 件が 1 つ以上の外部関数を呼出しており、ハンドラ本体は「gate → 実処理 1〜5 呼出 → `mov al,1`」の薄いラッパである。

### §67.3 内訳 [確定]

| 区分 | 件数 | 備考 |
|---|---|---|
| block-type（opcode < 0x100） | 29 | イベントブロック（OnLoad / OnStartCombat 等） |
| 中間域（0x100〜0xFFF） | 124 | コンソールコマンド帯（0x100–0x183）。旧「条件・式系」は誤り【訂正 2026-10-25, V105】条件系 +0x20≠0 の 169 件はすべて 0x1000 帯（script）にあり、コンソール帯は 0 件 |
| command-type（≥ 0x1000） | 327 | スクリプトコマンド |
| 合計 | 480 | |

頻度が実測されているのは 112 件（合計 46,104 回）。残り 368 件は SCDA スキャンで未観測のため頻度欄が `-` である。

| 頻度帯 | 件数 |
|---|---|
| ≥ 1,000 | 7 |
| ≥ 100 | 27 |
| ≥ 10 | 66 |
| < 10 | 46 |

### §67.4 頻度上位 50 件 [確定]
※本表の50行は §67.6 の同一 opid 行の**再掲**（値差異なし）。§67 内の台帳表は **530 行 = 480 ユニーク + 50 重複**（V22 検証 2026-10-24）。

| rank | OpID | 名称 | Impl Addr | Size | Freq | Gate | 外部呼出 (先頭5) |
|------|------|------|-----------|------|------|------|------------------|
| 1 | 0x0015 | OnLoad | 0x00504560 | 159B | 12098 | - | 0x4fb5f0 |
| 2 | 0x0019 | OnStartCombat | 0x005041D0 | 159B | 10530 | - | 0x4fae80, 0x4fb5f0 |
| 3 | 0x001C | OnActorEquip | 0x00503E10 | 157B | 5647 | - | 0x4fae80, 0x4fb5f0 |
| 4 | 0x0010 | OnPackageDone | 0x00504460 | 159B | 4344 | - | 0x4fae80, 0x4fb5f0 |
| 5 | 0x001D | OnActorUnequip | 0x00503E90 | 159B | 2321 | - | 0x4fae80, 0x4fb5f0 |
| 6 | 0x0011 | ScriptEffectStart | 0x005022F0 | 160B | 2023 | - | |
| 7 | 0x0018 | OnTrigger | 0x00504660 | 160B | 1986 | - | 0x4fae80, 0x4fb5f0 |
| 8 | 0x0017 | OnSell | 0x00503D90 | 160B | 953 | - | 0x4fae80, 0x4fb5f0 |
| 9 | 0x101D | RemoveSpell | 0x00510B90 | 157B | 580 | - | 0x4fae80, 0x9832e6, 0x4da2a0, 0x579b60, 0x4da2a0 |
| 10 | 0x1000 | MessageBox | 0x00513280 | 156B | 482 | - | 0x4fae80, 0x981630, 0x4fab20, 0x402e30, 0x984bcf |
| 11 | 0x109E | MoveToMarker | 0x00512870 | 160B | 463 | - | 0x4fae80, 0x512540 |
| 12 | 0x1052 | RemoveItem | 0x00513810 | 155B | 374 | - | 0x4FAE80, 0x9832E6, 0x41E6F0, 0x487760, 0x9832E6 |
| 13 | 0x101C | AddSpell | 0x00514950 | 160B | 260 | - | 0x4fae80, 0x9832e6, 0x4da2a0, 0x579b60, 0x402e30 |
| 14 | 0x1033 | Say | 0x005118D0 | 158B | 240 | - | 0x4fae80, 0x9832e6, 0x9832e6, 0x4db260, 0x6c5420 |
| 15 | 0x1059 | Message | 0x00513600 | 158B | 230 | - | 0x4fae80, 0x981630, 0x4fab20, 0x402e30, 0x57acc0 |
| 16 | 0x1097 | AddScriptPackage | 0x005123A0 | 160B | 212 | - | 0x4fae80, 0x9832e6, 0x5e6b40, 0x4fbf90, 0x4fbf90 |
| 17 | 0x1016 | StartCombat | 0x00514660 | 159B | 186 | - | 0x4fae80, 0x9832e6, 0x5e6b40, 0x4da2a0, 0x4a7a60 |
| 18 | 0x1034 | SayTo | 0x00511AB0 | 159B | 169 | - | 0x4fae80, 0x9832e6, 0x9832e6, 0x401f00, 0x401f00 |
| 19 | 0x1056 | StartConversation | 0x0050AE10 | 159B | 160 | - | 0x4FAE80, 0x9832E6, 0x9832E6, 0x5660A0, 0x4268B0 |
| 20 | 0x1123 | PlayMagicShaderVisuals | 0x00505FE0 | 157B | 148 | - | 0x4FAE80, 0x6ECC80, 0x43F8C0, 0x401F00, 0x6A0980 |
| 21 | 0x1064 | PickIdle | 0x00511FA0 | 156B | 146 | - | 0x9832e6, 0x521450, 0x472ea0, 0x520200, 0x477db0 |
| 22 | 0x112B | DisableLinkedPathPoints | 0x005062D0 | 157B | 130 | - | 0x4e51f0 |
| 23 | 0x1146 | Reset3DState | 0x0050E320 | 155B | 125 | - | 0x4da4f0, 0x4212e0 |
| 24 | 0x1053 | ModDisposition | 0x00503A50 | 157B | 120 | - | 0x4fae80, 0x9832e6, 0x4f4e20 |
| 25 | 0x105A | SetAlert | 0x00503BC0 | 159B | 105 | - | 0x4fae80, 0x9832e6, 0x5e0e10 |
| 26 | 0x10EE | EquipItem | 0x005162B0 | 159B | 105 | - | 0x4fae80, 0x9832e6, 0x41e6f0, 0x485e80, 0x41df10 |
| 27 | 0x1124 | PlayMagicEffectVisuals | 0x00512CA0 | 155B | 104 | - | 0x4fae80, 0x6ecc80, 0x43f8c0, 0x986000, 0x986300 |
| 28 | 0x1025 | PlaceAtMe | 0x00514B50 | 153B | 97 | - | 0x4fae80, 0x47df80, 0x986300, 0x986000, 0x469690 |
| 29 | 0x112A | EnableLinkedPathPoints | 0x005062B0 | 160B | 97 | - | 0x4e51f0 |
| 30 | 0x1117 | SetOwnership | 0x005075A0 | 157B | 96 | - | 0x4FAE80, 0x423660 |
| 31 | 0x1017 | StopCombat | 0x00501D30 | 158B | 93 | - | 0x9832e6 |
| 32 | 0x1125 | StopMagicShaderVisuals | 0x005061B0 | 156B | 90 | - | 0x4fae80, 0x678e70, 0x4da2a0, 0x4da2a0, 0x579b60 |
| 33 | 0x105C | Look | 0x0050AFD0 | 159B | 87 | - | 0x4fae80, 0x9832e6, 0x423970 |
| 34 | 0x10EC | SetGhost | 0x00505A30 | 159B | 75 | - | 0x4fae80, 0x9832e6, 0x5e8ec0, 0x579b60 |
| 35 | 0x10CC | SetDestroyed | 0x00505680 | 160B | 68 | - | 0x4FAE80, 0x46AA50, 0x46AA50 |
| 36 | 0x108C | ResurrectActor | 0x00510150 | 159B | 63 | - | 0x9832e6, 0x4fae80 |
| 37 | 0x1061 | DisablePlayerControls | 0x005047F0 | 160B | 60 | - | 0x663070, 0x4F7470 |
| 38 | 0x10DD | SetOpenState | 0x0050C560 | 156B | 58 | - | 0x4fae80, 0x4de660, 0x4dd260, 0x4d90d0, 0x4212f0 |
| 39 | 0x1058 | AddTopic | 0x00503B60 | 160B | 57 | - | 0x4fae80, 0x669690 |
| 40 | 0x1060 | EnablePlayerControls | 0x005047E0 | 160B | 57 | - | 0x663070, 0x663070, 0x4F7470 |
| 41 | 0x10B2 | PlaySound3D | 0x00509520 | 160B | 53 | - | 0x4fae80, 0x6ae0a0, 0x6b7360, 0x6ac3e0, 0x6b7190 |
| 42 | 0x1003 | SetEssential | 0x0050B780 | 159B | 47 | - | 0x4fae80 |
| 43 | 0x1101 | StopCombatAlarmOnActor | 0x00501D80 | 158B | 44 | - | 0x9832e6, 0x675d50 |
| 44 | 0x112D | ForceWeather | 0x00500D90 | 160B | 43 | - | 0x4FAE80, 0x542EA0, 0x542260 |
| 45 | 0x1142 | Dispel | 0x00502140 | 160B | 40 | - | 0x4fae80, 0x9832e6, 0x6a1f70, 0x414f80 |
| 46 | 0x10A8 | SetFactionReaction | 0x00503810 | 160B | 36 | - | 0x4fae80, 0x51f0c0 |
| 47 | 0x1144 | TriggerHitShader | 0x00506450 | 160B | 36 | - | 0x4FAE80, 0x7EB080 |
| 48 | 0x1129 | SetActorAlpha | 0x0050D680 | 158B | 35 | - | 0x4fae80, 0x5ee1b0 |
| 49 | 0x105D | StopLook | 0x0050B070 | 159B | 29 | - | 0x9832e6, 0x423970 |
| 50 | 0x1104 | SetWeather | 0x00507AE0 | 160B | 29 | - | 0x4fae80, 0x542ea0, 0x53fb60, 0x542260 |

### §67.5 移植優先度への示唆 [推定]

- 頻度上位はイベント系が独占する（OnLoad 12,098 / OnStartCombat 10,530 / OnActorEquip 5,647 / OnPackageDone 4,344 / OnActorUnequip 2,321 / ScriptEffectStart 2,023 / OnTrigger 1,986）。スクリプトのコマンド実行より先に**イベント発火経路**を実装するほうが実効カバレッジが高い。
- コマンド系の上位は RemoveSpell 580 / MessageBox 482 / MoveToMarker 463 / RemoveItem 374 / AddSpell 260 / Say 240 / Message 230。
- 外部呼出の最多は `0x4FAE80`（引数デコード）と `0x4FB5F0`（イベント・コンテナ照合、§69.2）。個々のハンドラ実装より先にこの 2 関数の移植が効く。
- `Gate` 列は本エクスポートでは全件 `-`（未計測）。共通シグネチャに gate 呼出が含まれることは ASM で確認済み [確定]。

### §67.6 全 480 件（付録）[確定]

| rank | OpID | 名称 | Impl Addr | Size | Freq | Gate | 外部呼出 (先頭5) |
|------|------|------|-----------|------|------|------|------------------|
| 1 | 0x0015 | OnLoad | 0x00504560 | 159B | 12098 | - | 0x4fb5f0 |
| 2 | 0x0019 | OnStartCombat | 0x005041D0 | 159B | 10530 | - | 0x4fae80, 0x4fb5f0 |
| 3 | 0x001C | OnActorEquip | 0x00503E10 | 157B | 5647 | - | 0x4fae80, 0x4fb5f0 |
| 4 | 0x0010 | OnPackageDone | 0x00504460 | 159B | 4344 | - | 0x4fae80, 0x4fb5f0 |
| 5 | 0x001D | OnActorUnequip | 0x00503E90 | 159B | 2321 | - | 0x4fae80, 0x4fb5f0 |
| 6 | 0x0011 | ScriptEffectStart | 0x005022F0 | 160B | 2023 | - | |
| 7 | 0x0018 | OnTrigger | 0x00504660 | 160B | 1986 | - | 0x4fae80, 0x4fb5f0 |
| 8 | 0x0017 | OnSell | 0x00503D90 | 160B | 953 | - | 0x4fae80, 0x4fb5f0 |
| 9 | 0x101D | RemoveSpell | 0x00510B90 | 157B | 580 | - | 0x4fae80, 0x9832e6, 0x4da2a0, 0x579b60, 0x4da2a0 |
| 10 | 0x1000 | MessageBox | 0x00513280 | 156B | 482 | - | 0x4fae80, 0x981630, 0x4fab20, 0x402e30, 0x984bcf |
| 11 | 0x109E | MoveToMarker | 0x00512870 | 160B | 463 | - | 0x4fae80, 0x512540 |
| 12 | 0x1052 | RemoveItem | 0x00513810 | 155B | 374 | - | 0x4FAE80, 0x9832E6, 0x41E6F0, 0x487760, 0x9832E6 |
| 13 | 0x101C | AddSpell | 0x00514950 | 160B | 260 | - | 0x4fae80, 0x9832e6, 0x4da2a0, 0x579b60, 0x402e30 |
| 14 | 0x1033 | Say | 0x005118D0 | 158B | 240 | - | 0x4fae80, 0x9832e6, 0x9832e6, 0x4db260, 0x6c5420 |
| 15 | 0x1059 | Message | 0x00513600 | 158B | 230 | - | 0x4fae80, 0x981630, 0x4fab20, 0x402e30, 0x57acc0 |
| 16 | 0x1097 | AddScriptPackage | 0x005123A0 | 160B | 212 | - | 0x4fae80, 0x9832e6, 0x5e6b40, 0x4fbf90, 0x4fbf90 |
| 17 | 0x1016 | StartCombat | 0x00514660 | 159B | 186 | - | 0x4fae80, 0x9832e6, 0x5e6b40, 0x4da2a0, 0x4a7a60 |
| 18 | 0x1034 | SayTo | 0x00511AB0 | 159B | 169 | - | 0x4fae80, 0x9832e6, 0x9832e6, 0x401f00, 0x401f00 |
| 19 | 0x1056 | StartConversation | 0x0050AE10 | 159B | 160 | - | 0x4FAE80, 0x9832E6, 0x9832E6, 0x5660A0, 0x4268B0 |
| 20 | 0x1123 | PlayMagicShaderVisuals | 0x00505FE0 | 157B | 148 | - | 0x4FAE80, 0x6ECC80, 0x43F8C0, 0x401F00, 0x6A0980 |
| 21 | 0x1064 | PickIdle | 0x00511FA0 | 156B | 146 | - | 0x9832e6, 0x521450, 0x472ea0, 0x520200, 0x477db0 |
| 22 | 0x112B | DisableLinkedPathPoints | 0x005062D0 | 157B | 130 | - | 0x4e51f0 |
| 23 | 0x1146 | Reset3DState | 0x0050E320 | 155B | 125 | - | 0x4da4f0, 0x4212e0 |
| 24 | 0x1053 | ModDisposition | 0x00503A50 | 157B | 120 | - | 0x4fae80, 0x9832e6, 0x4f4e20 |
| 25 | 0x105A | SetAlert | 0x00503BC0 | 159B | 105 | - | 0x4fae80, 0x9832e6, 0x5e0e10 |
| 26 | 0x10EE | EquipItem | 0x005162B0 | 159B | 105 | - | 0x4fae80, 0x9832e6, 0x41e6f0, 0x485e80, 0x41df10 |
| 27 | 0x1124 | PlayMagicEffectVisuals | 0x00512CA0 | 155B | 104 | - | 0x4fae80, 0x6ecc80, 0x43f8c0, 0x986000, 0x986300 |
| 28 | 0x1025 | PlaceAtMe | 0x00514B50 | 153B | 97 | - | 0x4fae80, 0x47df80, 0x986300, 0x986000, 0x469690 |
| 29 | 0x112A | EnableLinkedPathPoints | 0x005062B0 | 160B | 97 | - | 0x4e51f0 |
| 30 | 0x1117 | SetOwnership | 0x005075A0 | 157B | 96 | - | 0x4FAE80, 0x423660 |
| 31 | 0x1017 | StopCombat | 0x00501D30 | 158B | 93 | - | 0x9832e6 |
| 32 | 0x1125 | StopMagicShaderVisuals | 0x005061B0 | 156B | 90 | - | 0x4fae80, 0x678e70, 0x4da2a0, 0x4da2a0, 0x579b60 |
| 33 | 0x105C | Look | 0x0050AFD0 | 159B | 87 | - | 0x4fae80, 0x9832e6, 0x423970 |
| 34 | 0x10EC | SetGhost | 0x00505A30 | 159B | 75 | - | 0x4fae80, 0x9832e6, 0x5e8ec0, 0x579b60 |
| 35 | 0x10CC | SetDestroyed | 0x00505680 | 160B | 68 | - | 0x4FAE80, 0x46AA50, 0x46AA50 |
| 36 | 0x108C | ResurrectActor | 0x00510150 | 159B | 63 | - | 0x9832e6, 0x4fae80 |
| 37 | 0x1061 | DisablePlayerControls | 0x005047F0 | 160B | 60 | - | 0x663070, 0x4F7470 |
| 38 | 0x10DD | SetOpenState | 0x0050C560 | 156B | 58 | - | 0x4fae80, 0x4de660, 0x4dd260, 0x4d90d0, 0x4212f0 |
| 39 | 0x1058 | AddTopic | 0x00503B60 | 160B | 57 | - | 0x4fae80, 0x669690 |
| 40 | 0x1060 | EnablePlayerControls | 0x005047E0 | 160B | 57 | - | 0x663070, 0x663070, 0x4F7470 |
| 41 | 0x10B2 | PlaySound3D | 0x00509520 | 160B | 53 | - | 0x4fae80, 0x6ae0a0, 0x6b7360, 0x6ac3e0, 0x6b7190 |
| 42 | 0x1003 | SetEssential | 0x0050B780 | 159B | 47 | - | 0x4fae80 |
| 43 | 0x1101 | StopCombatAlarmOnActor | 0x00501D80 | 158B | 44 | - | 0x9832e6, 0x675d50 |
| 44 | 0x112D | ForceWeather | 0x00500D90 | 160B | 43 | - | 0x4FAE80, 0x542EA0, 0x542260 |
| 45 | 0x1142 | Dispel | 0x00502140 | 160B | 40 | - | 0x4fae80, 0x9832e6, 0x6a1f70, 0x414f80 |
| 46 | 0x10A8 | SetFactionReaction | 0x00503810 | 160B | 36 | - | 0x4fae80, 0x51f0c0 |
| 47 | 0x1144 | TriggerHitShader | 0x00506450 | 160B | 36 | - | 0x4FAE80, 0x7EB080 |
| 48 | 0x1129 | SetActorAlpha | 0x0050D680 | 158B | 35 | - | 0x4fae80, 0x5ee1b0 |
| 49 | 0x105D | StopLook | 0x0050B070 | 159B | 29 | - | 0x9832e6, 0x423970 |
| 50 | 0x1104 | SetWeather | 0x00507AE0 | 160B | 29 | - | 0x4fae80, 0x542ea0, 0x53fb60, 0x542260 |
| 51 | 0x10F3 | SetRestrained | 0x00505B70 | 159B | 27 | - | 0x4fae80, 0x9832e6, 0x5e8e60, 0x5e02b0, 0x5e8e60 |
| 52 | 0x1151 | SetIgnoreFriendlyHits | 0x00506750 | 155B | 27 | - | 0x4fae80, 0x46ab20 |
| 53 | 0x10C2 | SetPCExpelled | 0x0050BB70 | 156B | 26 | - | 0x4FAE80, 0x6ECC80, 0x4CA970, 0x675D50, 0x67F0A0 |
| 54 | 0x110E | ForceActorValue | 0x00501890 | 160B | 26 | - | 0x4FAE80, 0x9832E6 |
| 55 | 0x10F1 | SetUnconscious | 0x00505AC0 | 160B | 25 | - | 0x4fae80, 0x9832e6, 0x5e8e30, 0x5e02b0, 0x5e8e30 |
| 56 | 0x10F8 | ModPCFame | 0x0050C980 | 157B | 21 | - | 0x4fae80, 0x579b60 |
| 57 | 0x10B1 | SetCombatStyle | 0x00505250 | 160B | 18 | - | 0x4fae80, 0x9832e6, 0x5e0fb0 |
| 58 | 0x10BB | SetCellPublicFlag | 0x005031A0 | 158B | 18 | - | 0x4fae80, 0x4c9840 |
| 59 | 0x1158 | ReleaseWeatherOverride | 0x00507B90 | 158B | 17 | - | 0x542EA0 |
| 60 | 0x10AD | RemoveAllItems | 0x005074F0 | 160B | 16 | - | 0x4FAE80, 0x41E6F0, 0x492E70, 0x665260 |
| 61 | 0x10C0 | CloseCurrentOblivionGate | 0x00515D20 | 160B | 16 | - | 0x4fae80, 0x4d8e40, 0x4d7630, 0x42b470, 0x42b460 |
| 62 | 0x113C | SetScale | 0x005093B0 | 157B | 15 | - | 0x4FAE80, 0x4DB520, 0x9832E6, 0x65A2C0 |
| 63 | 0x1055 | ShowMap | 0x0050AD00 | 158B | 13 | - | 0x4fae80, 0x4d7730, 0x4d7730, 0x42b310, 0x4d7730 |
| 64 | 0x110F | ModPCSkill | 0x0050D020 | 160B | 13 | - | 0x4fae80, 0x565c50, 0x446af0, 0x5f23b0, 0x65fa90 |
| 65 | 0x10C4 | SetPCFactionMurder | 0x0050BD80 | 160B | 10 | - | 0x4FAE80, 0x4FAE80, 0x4FAE80, 0x4FAE80, 0x4D8360 |
| 66 | 0x1150 | ResetHealth | 0x005028F0 | 157B | 10 | - | 0x5f1910 |
| 67 | 0x1004 | Rotate | 0x00510620 | 160B | 9 | - | 0x4fae80, 0x4d8a10, 0x4d89f0, 0x4d89d0, 0x4d7af0 |
| 68 | 0x115D | SetSceneIsComplex | 0x0050E9D0 | 160B | 9 | - | 0x4fae80 |
| 69 | 0x1137 | ModPCMiscStat | 0x0050D740 | 158B | 8 | - | 0x4FAE80 |
| 70 | 0x116E | PushActorAway | 0x0050EAB0 | 160B | 8 | - | 0x4fae80, 0x5f4880, 0x547690 |
| 71 | 0x1170 | ClearOwnership | 0x00507620 | 158B | 8 | - | 0x41F600 |
| 72 | 0x1007 | SetPos | 0x00508FC0 | 160B | 7 | - | 0x4fae80, 0x4d8a30, 0x9832e6, 0x65a2c0, 0x88d370 |
| 73 | 0x1098 | RemoveScriptPackage | 0x0050B6A0 | 160B | 7 | - | 0x9832e6, 0x5e03a0, 0x4fbf90 |
| 74 | 0x10A5 | RemoveMe | 0x00500450 | 155B | 7 | - | 0x4FAE80, 0x9832E6, 0x4D8880, 0x5E02E0, 0x485E00 |
| 75 | 0x10EF | UnequipItem | 0x005164C0 | 158B | 7 | - | 0x4fae80, 0x9832e6, 0x5e02e0, 0x485e00, 0x485fa0 |
| 76 | 0x10C6 | SetPCFactionSteal | 0x0050BE00 | 158B | 6 | - | 0x4FAE80, 0x4FAE80, 0x4FAE80, 0x4D8360, 0x4D8360 |
| 77 | 0x110D | SetQuestObject | 0x005052D0 | 160B | 6 | - | 0x4fae80 |
| 78 | 0x1156 | SetRigidBodyMass | 0x005131F0 | 158B | 6 | - | 0x4fae80, 0x88bbe0 |
| 79 | 0x10AE | WakeUpPC | 0x0050B700 | 157B | 5 | - | 0x4fae80, 0x57b4c0 |
| 80 | 0x10D1 | SetForceRun | 0x0050C290 | 156B | 5 | - | 0x9832e6, 0x4fae80, 0x579b60 |
| 81 | 0x114E | SetShowQuestItems | 0x0050AA40 | 160B | 5 | - | 0x4fae80 |
| 82 | 0x116F | SetActorsAI | 0x00506DE0 | 159B | 5 | - | 0x4fae80, 0x9832e6, 0x4da2a0, 0x579b60 |
| 83 | 0x1009 | SetAngle | 0x00509110 | 157B | 4 | - | 0x4fae80, 0x4d8a10, 0x4d89f0, 0x4d89d0, 0x4d7af0 |
| 84 | 0x10D3 | SetForceSneak | 0x0050C390 | 160B | 4 | - | 0x9832e6, 0x4fae80, 0x579b60 |
| 85 | 0x1145 | RefreshTopicList | 0x005064A0 | 160B | 4 | - | 0x59f970 |
| 86 | 0x114D | EssentialDeathReload | 0x005071D0 | 160B | 4 | - | 0x4fae80, 0x9811e2, 0x579c10, 0x9811e2 |
| 87 | 0x116B | PurgeCellBuffers | 0x00500C60 | 159B | 4 | - | 0x442630, 0x43fc20, 0x404c60 |
| 88 | 0x116C | SetPlayerInSEWorld | 0x0050EA30 | 158B | 4 | - | 0x4fae80, 0x579b60 |
| 89 | 0x10D8 | SetDoorDefaultOpen | 0x0050C430 | 160B | 3 | - | 0x4fae80, 0x4d8260, 0x4d8270, 0x4d82e0, 0x4d8260 |
| 90 | 0x1159 | SetAllReachable | 0x005012F0 | 159B | 3 | - | 0x4fae80 |
| 91 | 0x1164 | ShowDialogSubtitles | 0x005007D0 | 159B | 3 | - | 0x4FAE80 |
| 92 | 0x1165 | ForceCloseOblivionGate | 0x005160D0 | 158B | 3 | - | 0x4fae80, 0x9832e6, 0x4b6cf0, 0x4d7630, 0x42b470 |
| 93 | 0x10B7 | Wait | 0x0050B810 | 160B | 2 | - | 0x4FAE80, 0x9832E6, 0x5E03A0, 0x41FB20, 0x4DA2A0 |
| 94 | 0x10C8 | SetPCFactionAttack | 0x0050BE80 | 159B | 2 | - | 0x4FAE80, 0x4FAE80, 0x4D8360, 0x4D8360, 0x4F9FB0 |
| 95 | 0x10FC | SetPCFame | 0x0050CA10 | 159B | 2 | - | 0x4fae80, 0x579b60 |
| 96 | 0x10FD | SetPCInfamy | 0x0050CB20 | 157B | 2 | - | 0x4fae80, 0x579b60 |
| 97 | 0x111C | SetActorFullName | 0x00512BB0 | 157B | 2 | - | 0x9832e6, 0x4fae80, 0x5e02e0, 0x4028d0, 0x5e02e0 |
| 98 | 0x1122 | SetPackDuration | 0x0050D5E0 | 156B | 2 | - | 0x9832e6, 0x4fae80, 0x579b60 |
| 99 | 0x1134 | ResetFallDamageTimer | 0x0050CFB0 | 158B | 2 | - | 0x9832e6, 0x65a2c0, 0x65a2c0, 0x579b60 |
| 100 | 0x1141 | SetNoRumors | 0x0050D7B0 | 158B | 2 | - | 0x4FAE80, 0x9832E6, 0x5E02E0, 0x4209C0, 0x420920 |
| 101 | 0x115A | SetAllVisible | 0x00501340 | 160B | 2 | - | 0x4fae80 |
| 102 | 0x115C | SendTrespassAlarm | 0x00506AF0 | 159B | 2 | - | 0x4fae80, 0x9832e6 |
| 103 | 0x115E | Autosave | 0x0050A3E0 | 160B | 2 | - | 0x466B70 |
| 104 | 0x1057 | Drop | 0x00500650 | 157B | 1 | - | 0x4FAE80 |
| 105 | 0x10A9 | ModFactionReaction | 0x005038A0 | 155B | 1 | - | 0x4fae80, 0x51f0f0 |
| 106 | 0x10EA | ShowSpellMaking | 0x00505890 | 160B | 1 | - | 0x5D86C0 |
| 107 | 0x10EB | ShowEnchantment | 0x005058B0 | 160B | 1 | - | 0x5A1EC0 |
| 108 | 0x10F0 | SetClass | 0x0050C6E0 | 158B | 1 | - | 0x4FAE80, 0x9832E6, 0x9832E6, 0x5222D0 |
| 109 | 0x1111 | EnableFastTravel | 0x0050D460 | 160B | 1 | - | 0x4FAE80 |
| 110 | 0x1126 | StopMagicEffectVisuals | 0x00512FA0 | 160B | 1 | - | 0x4fae80, 0x678f50, 0x4da2a0, 0x4da2a0, 0x579b60 |
| 111 | 0x1155 | SetItemValue | 0x00506810 | 160B | 1 | - | 0x4FAE80, 0x9832E6, 0x4703C0, 0x4DA2A0, 0x579B60 |
| 112 | 0x1168 | DeleteFullActorCopy | 0x0050A340 | 160B | 1 | - | 0x446b80, 0x446b80, 0x449d20 |
| 113 | 0x0000 | GameMode | 0x005022D0 | 157B | - | - | 0x578f60 |
| 114 | 0x0001 | MenuMode | 0x00502270 | 157B | - | - | 0x4fae80, 0x4f4570 |
| 115 | 0x0002 | OnActivate | 0x00503F90 | 160B | - | - | 0x4fae80, 0x4d8260, 0x4d82e0, 0x4d82e0 |
| 116 | 0x0003 | OnAdd | 0x00503D10 | 157B | - | - | 0x4fae80, 0x4fb5f0 |
| 117 | 0x0004 | OnEquip | 0x00503E10 | 157B | - | - | 0x4fae80, 0x4fb5f0 |
| 118 | 0x0005 | OnUnequip | 0x00503E90 | 159B | - | - | 0x4fae80, 0x4fb5f0 |
| 119 | 0x0006 | OnDrop | 0x00503F10 | 158B | - | - | 0x4fae80, 0x4fb5f0 |
| 120 | 0x0007 | OnYield | 0x00504010 | 160B | - | - | 0x4fae80 |
| 121 | 0x0008 | OnHit | 0x00504050 | 159B | - | - | 0x4fae80, 0x4fb5f0 |
| 122 | 0x0009 | OnHitWith | 0x005040D0 | 160B | - | - | 0x4fae80, 0x4fb5f0 |
| 123 | 0x000A | OnDeath | 0x00504150 | 159B | - | - | 0x4fae80, 0x4fb5f0 |
| 124 | 0x000B | OnMurder | 0x00504250 | 159B | - | - | 0x4fae80, 0x4fb5f0 |
| 125 | 0x000C | OnKnockout | 0x005042D0 | 159B | - | - | 0x4fb5f0 |
| 126 | 0x000D | OnAlarm | 0x00504310 | 160B | - | - | 0x4fae80, 0x4fb5f0, 0x4fae80, 0x4fb5f0 |
| 127 | 0x000E | OnAlarmVictim | 0x0050B3E0 | 159B | - | - | 0x4fae80, 0x507010, 0x4fb5f0 |
| 128 | 0x000F | OnPackageStart | 0x005043E0 | 160B | - | - | 0x4fae80, 0x4fb5f0 |
| 129 | 0x0012 | ScriptEffectFinish | 0x00502320 | 160B | - | - | |
| 130 | 0x0013 | ScriptEffectUpdate | 0x0050A120 | 160B | - | - | |
| 131 | 0x0014 | OnPackageChange | 0x005044E0 | 159B | - | - | 0x4fae80, 0x4fb5f0 |
| 132 | 0x001A | OnTriggerActor | 0x005046E0 | 159B | - | - | 0x4fae80, 0x4fb5f0 |
| 133 | 0x001B | OnTriggerMob | 0x00504760 | 159B | - | - | 0x4FAE80, 0x4FB5F0 |
| 134 | 0x0100 | Op0100 | 0x00502210 | 157B | - | - | 0x4fae80, 0x579b60 |
| 135 | 0x0101 | Op0101 | 0x005097A0 | 159B | - | - | 0x4D7240, 0x4D7240, 0x4D7250, 0x579B60, 0x4FA1B0 |
| 136 | 0x0102 | Op0102 | 0x00509B30 | 157B | - | - | 0x4FAE80, 0x579B60, 0x579B60, 0x579B60, 0x529750 |
| 137 | 0x0103 | Op0103 | 0x00509D10 | 160B | - | - | 0x529750, 0x579B60 |
| 138 | 0x0104 | Op0104 | 0x00500770 | 160B | - | - | 0x579b60, 0x676b40, 0x579b60 |
| 139 | 0x0105 | Op0105 | 0x00500F60 | 154B | - | - | 0x5798f0 |
| 140 | 0x0106 | Op0106 | 0x005011F0 | 157B | - | - | 0x4FAE80, 0x9832E6, 0x4DA2A0, 0x579B60, 0x579B60 |
| 141 | 0x0107 | Op0107 | 0x00500E30 | 159B | - | - | 0x440510 |
| 142 | 0x0108 | Op0108 | 0x00500E40 | 160B | - | - | 0x440510 |
| 143 | 0x0109 | Op0109 | 0x00507C60 | 160B | - | - | 0x440530, 0x579b60 |
| 144 | 0x010A | Op010A | 0x00507CB0 | 158B | - | - | 0x4c9820, 0x543bb0, 0x579b60 |
| 145 | 0x010B | Op010B | 0x00507DC0 | 159B | - | - | 0x55F7E0, 0x55F7E0, 0x55F7E0, 0x55F7E0, 0x55F7E0 |
| 146 | 0x010C | Op010C | 0x0050FCA0 | 159B | - | - | 0x707530, 0x579B60 |
| 147 | 0x010D | Op010D | 0x00507D30 | 159B | - | - | 0x46A9C0, 0x4DA2A0, 0x579B60, 0x4447F0, 0x579B60 |
| 148 | 0x010E | Op010E | 0x00501000 | 159B | - | - | 0x57C200, 0x5792E0, 0x579B60 |
| 149 | 0x010F | Op010F | 0x00500F10 | 160B | - | - | 0x5797e0, 0x579b60 |
| 150 | 0x0110 | Op0110 | 0x0050FD10 | 157B | - | - | 0x494F30, 0x401F20, 0x4DA2A0, 0x401F00, 0x496CB0 |
| 151 | 0x0111 | Op0111 | 0x00507BD0 | 158B | - | - | 0x579B60 |
| 152 | 0x0112 | Op0112 | 0x00509D70 | 160B | - | - | 0x9832e6, 0x579b60, 0x659a00, 0x659a00, 0x579b60 |
| 153 | 0x0113 | Op0113 | 0x0050A050 | 160B | - | - | 0x660110, 0x579b60, 0x660110, 0x660110, 0x579b60 |
| 154 | 0x0114 | Op0114 | 0x00501540 | 160B | - | - | 0x579b60, 0x579b60, 0x579b60, 0x579b60, 0x579b60 |
| 155 | 0x0115 | Op0115 | 0x00501650 | 158B | - | - | 0x4e7d10 |
| 156 | 0x0116 | Op0116 | 0x00501660 | 157B | - | - | 0x683be0 |
| 157 | 0x0118 | Op0118 | 0x005101E0 | 159B | - | - | 0x4fae80, 0x7b4890, 0x7b4890, 0x7b4890, 0x7b4890 |
| 158 | 0x0119 | Op0119 | 0x00508240 | 158B | - | - | 0x43F270, 0x4EF7E0, 0x4E9F40, 0x579B60, 0x43F270 |
| 159 | 0x011A | Op011A | 0x00501A60 | 158B | - | - | |
| 160 | 0x011B | Op011B | 0x005083C0 | 160B | - | - | 0x4fae80, 0x9811e2, 0x585c10, 0x5859c0, 0x582160 |
| 161 | 0x011C | Op011C | 0x00514100 | 157B | - | - | 0x4fae80, 0x55e000, 0x4a78d0, 0x4a7980, 0x985fb2 |
| 162 | 0x011D | Op011D | 0x005143C0 | 157B | - | - | 0x4fae80, 0x50ec30, 0x4a78d0, 0x983479, 0x985fb2 |
| 163 | 0x011E | Op011E | 0x00514230 | 158B | - | - | 0x4fae80, 0x50ec30, 0x4a78d0, 0x403be0, 0x579b60 |
| 164 | 0x011F | Op011F | 0x005084A0 | 160B | - | - | 0x4fae80, 0x43f270, 0x4be5a0, 0x4bd980, 0x4efe80 |
| 165 | 0x0120 | Op0120 | 0x00510C70 | 158B | - | - | 0x67d760, 0x67eb60, 0x68c040, 0x67e3d0, 0x68c740 |
| 166 | 0x0122 | Op0122 | 0x005087C0 | 160B | - | - | 0x4fae80, 0x943410, 0x4fae80, 0x7b4830 |
| 167 | 0x0123 | Op0123 | 0x00510480 | 160B | - | - | 0x4fae80, 0x70c190 |
| 168 | 0x0124 | Op0124 | 0x005087A0 | 159B | - | - | |
| 169 | 0x0125 | Op0125 | 0x00508860 | 160B | - | - | 0x4fae80, 0x7b4830 |
| 170 | 0x0126 | Op0126 | 0x005010E0 | 160B | - | - | 0x579B60 |
| 171 | 0x0127 | Op0127 | 0x005013F0 | 160B | - | - | 0x579b60, 0x675880 |
| 172 | 0x0128 | Op0128 | 0x00501440 | 158B | - | - | 0x579b60 |
| 173 | 0x0129 | Op0129 | 0x00501480 | 156B | - | - | 0x579b60 |
| 174 | 0x012A | Op012A | 0x005014C0 | 160B | - | - | 0x579b60 |
| 175 | 0x012B | Op012B | 0x00501500 | 160B | - | - | 0x579b60 |
| 176 | 0x012C | Op012C | 0x00513C90 | 155B | - | - | 0x4FAE80, 0x9832E6, 0x659A00, 0x402E30, 0x5F7310 |
| 177 | 0x012D | Op012D | 0x0050A400 | 160B | - | - | 0x983BE0, 0x4FAE80, 0x98208B, 0x46B680, 0x46B680 |
| 178 | 0x012E | Op012E | 0x0050A8A0 | 155B | - | - | 0x4fae80, 0x442a30, 0x579b60, 0x579b60 |
| 179 | 0x012F | Op012F | 0x0050A9A0 | 160B | - | - | 0x55f7e0, 0x55f7e0, 0x55f7e0, 0x579b60 |
| 180 | 0x0131 | Op0131 | 0x00507930 | 160B | - | - | 0x579B60 |
| 181 | 0x0132 | Op0132 | 0x00500D10 | 159B | - | - | 0x65D820, 0x65D810, 0x65D820, 0x579B60 |
| 182 | 0x0133 | Op0133 | 0x0050AA20 | 157B | - | - | 0x7b81a0, 0x4fae80 |
| 183 | 0x0134 | Op0134 | 0x00500D50 | 160B | - | - | 0x4F9FA0, 0x4F9F90, 0x4F9FA0, 0x579B60 |
| 184 | 0x0135 | Op0135 | 0x00515920 | 160B | - | - | 0x5e32d0, 0x5e1df0, 0x7016a0, 0x7016a0, 0x405ce0 |
| 185 | 0x0136 | Op0136 | 0x00507BA0 | 160B | - | - | 0x579B60 |
| 186 | 0x0137 | Op0137 | 0x00500E00 | 160B | - | - | 0x5793B0, 0x579400, 0x579B60 |
| 187 | 0x0138 | Op0138 | 0x005120A0 | 160B | - | - | 0x4fae80, 0x52a8a0, 0x981630, 0x52af40, 0x982e90 |
| 188 | 0x0139 | Op0139 | 0x00512220 | 156B | - | - | 0x4fae80, 0x52a8a0, 0x981630, 0x52af40, 0x982e90 |
| 189 | 0x013A | Op013A | 0x00515330 | 160B | - | - | 0x4fae80, 0x4a7a60, 0x98208b, 0x98208b, 0x98208b |
| 190 | 0x013B | Op013B | 0x005085D0 | 157B | - | - | 0x4fae80, 0x4be5a0, 0x4bd980, 0x4efe80, 0x4f1630 |
| 191 | 0x013C | Op013C | 0x0050EC90 | 156B | - | - | 0x7c4d90, 0x579b60, 0x4ebda0, 0x579b60 |
| 192 | 0x013D | Op013D | 0x00505120 | 157B | - | - | 0x4fae80, 0x9811e2 |
| 193 | 0x013E | Op013E | 0x00513BB0 | 159B | - | - | 0x579b60, 0x9811e2 |
| 194 | 0x013F | Op013F | 0x00507A00 | 157B | - | - | 0x579B60 |
| 195 | 0x0140 | Op0140 | 0x00510580 | 158B | - | - | 0x440560, 0x6ecc80, 0x4d3b10 |
| 196 | 0x0142 | Op0142 | 0x00507800 | 157B | - | - | 0x4fae80, 0x4d6670, 0x4f1a60, 0x6ecc80, 0x44ee00 |
| 197 | 0x0143 | Op0143 | 0x00507740 | 159B | - | - | 0x579B60 |
| 198 | 0x0144 | Op0144 | 0x005007A0 | 158B | - | - | 0x676B40, 0x579B60 |
| 199 | 0x0146 | Op0146 | 0x00508B80 | 160B | - | - | 0x4fae80 |
| 200 | 0x0147 | Op0147 | 0x005023D0 | 160B | - | - | 0x4fae80, 0x982ec0, 0x465130, 0x579b60, 0x9811e2 |
| 201 | 0x0148 | Op0148 | 0x00502500 | 160B | - | - | 0x4fae80, 0x982ec0, 0x465860, 0x579b60, 0x9811e2 |
| 202 | 0x0149 | Op0149 | 0x00507960 | 159B | - | - | 0x4FAE80, 0x445DF0, 0x579B60, 0x579B60 |
| 203 | 0x014A | Op014A | 0x00500E60 | 157B | - | - | 0x4FAE80, 0x9811E2, 0x444740, 0x9811E2 |
| 204 | 0x014B | Op014B | 0x00507A30 | 158B | - | - | 0x542EA0, 0x46B680, 0x4520F0, 0x451A40, 0x451920 |
| 205 | 0x014C | Op014C | 0x00507A90 | 160B | - | - | 0x542ea0, 0x46b680, 0x4520f0, 0x451a40, 0x451920 |
| 206 | 0x014D | Op014D | 0x0050ED50 | 155B | - | - | 0x401f00, 0x70b780, 0x4e70b0, 0x405680, 0x6ecc80 |
| 207 | 0x014E | Op014E | 0x0050EF90 | 154B | - | - | 0x4fae80, 0x401f00, 0x70b780, 0x411f00, 0x4d8b90 |
| 208 | 0x014F | Op014F | 0x00512910 | 157B | - | - | 0x4fae80, 0x65d830, 0x579b60, 0x52b440, 0x512540 |
| 209 | 0x0150 | Op0150 | 0x005007C0 | 160B | - | - | 0x676D90 |
| 210 | 0x0151 | Op0151 | 0x005007D0 | 159B | - | - | 0x4FAE80 |
| 211 | 0x0152 | Op0152 | 0x00500820 | 160B | - | - | |
| 212 | 0x0153 | Op0153 | 0x00500830 | 155B | - | - | 0x579B60 |
| 213 | 0x0154 | Op0154 | 0x00500860 | 159B | - | - | 0x579B60 |
| 214 | 0x0155 | Op0155 | 0x00500890 | 159B | - | - | 0x4fae80, 0x9840e0, 0x579b60, 0x9811e2 |
| 215 | 0x0156 | Op0156 | 0x005009E0 | 155B | - | - | 0x4FAE80, 0x579B60, 0x9811E2 |
| 216 | 0x0157 | Op0157 | 0x00500F70 | 159B | - | - | 0x4fae80, 0x579b60 |
| 217 | 0x0159 | Op0159 | 0x00507FF0 | 157B | - | - | 0x4FAE80, 0x9832E6, 0x7D92C0, 0x7D92C0, 0x7D92C0 |
| 218 | 0x015A | Op015A | 0x00508180 | 157B | - | - | |
| 219 | 0x015B | Op015B | 0x00507C00 | 159B | - | - | 0x9832e6, 0x65a2c0, 0x894940, 0x894940 |
| 220 | 0x015C | Op015C | 0x00508340 | 158B | - | - | 0x9832E6, 0x41F070, 0x4DA2A0, 0x4DA2A0, 0x579B60 |
| 221 | 0x015D | Op015D | 0x00503C60 | 155B | - | - | 0x4fae80 |
| 222 | 0x015E | Op015E | 0x0050B0C0 | 157B | - | - | 0x4fae80 |
| 223 | 0x015F | Op015F | 0x00511C10 | 157B | - | - | 0x401F00, 0x401F00, 0x401080, 0x401F00, 0x401F00 |
| 224 | 0x0160 | Op0160 | 0x0050B210 | 156B | - | - | 0x579b60, 0x579b60, 0x579b60, 0x579b60, 0x579b60 |
| 225 | 0x0161 | Op0161 | 0x00503CE0 | 155B | - | - | |
| 226 | 0x0162 | Op0162 | 0x00500C90 | 160B | - | - | 0x4533F0, 0x45A530, 0x464440, 0x459870, 0x45A530 |
| 227 | 0x0163 | Op0163 | 0x00500AE0 | 159B | - | - | 0x4FAE80, 0x9840E0, 0x69D990, 0x579B60, 0x9811E2 |
| 228 | 0x0164 | Op0164 | 0x005077E0 | 160B | - | - | 0x579b60 |
| 229 | 0x0165 | Op0165 | 0x00513B60 | 156B | - | - | |
| 230 | 0x0166 | Op0166 | 0x005081F0 | 158B | - | - | 0x4fae80 |
| 231 | 0x0167 | Op0167 | 0x005081B0 | 158B | - | - | 0x579b60 |
| 232 | 0x0168 | Op0168 | 0x00501040 | 159B | - | - | 0x4FAE80 |
| 233 | 0x0169 | Op0169 | 0x00500890 | 159B | - | - | 0x4fae80, 0x9840e0, 0x579b60, 0x9811e2 |
| 234 | 0x016A | Op016A | 0x0050D860 | 159B | - | - | 0x579B60, 0x499E20, 0x49A8B0, 0x579B60, 0x49E280 |
| 235 | 0x016B | Op016B | 0x0050D8C0 | 159B | - | - | |
| 236 | 0x016C | Op016C | 0x00500780 | 159B | - | - | 0x676B40, 0x579B60 |
| 237 | 0x016D | Op016D | 0x00508300 | 160B | - | - | 0x579B60 |
| 238 | 0x016E | Op016E | 0x005013E0 | 155B | - | - | 0x6669f0 |
| 239 | 0x016F | Op016F | 0x0050D8E0 | 159B | - | - | 0x4FAE80, 0x9811E2, 0x98262D, 0x7E1710, 0x579B60 |
| 240 | 0x0170 | Op0170 | 0x0050E250 | 156B | - | - | 0x4FAE80 |
| 241 | 0x0171 | Op0171 | 0x005065B0 | 160B | - | - | 0x4fae80 |
| 242 | 0x0172 | Op0172 | 0x00506680 | 154B | - | - | 0x4FAE80 |
| 243 | 0x0174 | Op0174 | 0x005068C0 | 160B | - | - | 0x4FAE80, 0x444840 |
| 244 | 0x0175 | Op0175 | 0x0050E5A0 | 157B | - | - | 0x529820, 0x579b60 |
| 245 | 0x0176 | Op0176 | 0x0050E600 | 160B | - | - | 0x4f9fa0, 0x4f9f90, 0x52b080, 0x4f9f90, 0x579b60 |
| 246 | 0x0177 | Op0177 | 0x00506920 | 160B | - | - | 0x4FAE80, 0x68F970, 0x579B60 |
| 247 | 0x0178 | Op0178 | 0x00506990 | 157B | - | - | 0x579B60 |
| 248 | 0x0179 | Op0179 | 0x0050E6A0 | 159B | - | - | 0x7B8200, 0x55E2A0, 0x482150, 0x4D06C0, 0x4D1130 |
| 249 | 0x017A | Op017A | 0x0050E950 | 157B | - | - | 0x4fae80 |
| 250 | 0x017B | Op017B | 0x005069D0 | 160B | - | - | 0x4fae80, 0x401210, 0x579b60, 0x401170, 0x401210 |
| 251 | 0x017C | Op017C | 0x00506AD0 | 159B | - | - | 0x7c02e0 |
| 252 | 0x017D | Op017D | 0x00506B80 | 158B | - | - | 0x4fae80, 0x579b60, 0x579b60 |
| 253 | 0x017E | Op017E | 0x00506C80 | 160B | - | - | 0x4d8b90, 0x6ecc80, 0x4cbbf0, 0x4d6670, 0x4ef2a0 |
| 254 | 0x017F | Op017F | 0x00508980 | 160B | - | - | 0x4fae80 |
| 255 | 0x0180 | Op0180 | 0x00508A20 | 160B | - | - | 0x4fae80, 0x9811e2, 0x447c50, 0x4507d0, 0x579b60 |
| 256 | 0x0181 | Op0181 | 0x00514500 | 160B | - | - | 0x4fae80, 0x402e30, 0x4028d0, 0x57c370, 0x402e30 |
| 257 | 0x0182 | Op0182 | 0x00506E90 | 158B | - | - | 0x579b60, 0x442630, 0x43fc20, 0x404c60, 0x54fe90 |
| 258 | 0x1001 | Op1001 | 0x005003F0 | 160B | - | - | 0x4FAE80, 0x4F43C0 |
| 259 | 0x1005 | Op1005 | 0x00502390 | 157B | - | - | 0x4f4760 |
| 260 | 0x1006 | Op1006 | 0x00501A80 | 154B | - | - | 0x4fae80, 0x4f4410 |
| 261 | 0x1008 | Op1008 | 0x00501B40 | 159B | - | - | 0x4fae80, 0x4f8890 |
| 262 | 0x100A | Op100A | 0x00501AE0 | 160B | - | - | 0x4fae80, 0x4f4490 |
| 263 | 0x100B | Op100B | 0x00501BA0 | 160B | - | - | 0x4fae80, 0x4f4500 |
| 264 | 0x100C | Op100C | 0x00501C20 | 160B | - | - | 0x4f6010 |
| 265 | 0x100E | Op100E | 0x00501670 | 159B | - | - | 0x4fae80, 0x4f6060 |
| 266 | 0x1011 | Op1011 | 0x00509220 | 160B | - | - | 0x70fd30, 0x7100a0, 0x70fd80, 0x7100a0, 0x70fdd0 |
| 267 | 0x1012 | Op1012 | 0x00501C00 | 160B | - | - | 0x4f46e0 |
| 268 | 0x1014 | Op1014 | 0x00501C40 | 160B | - | - | 0x4fae80, 0x477b60 |
| 269 | 0x1015 | Op1015 | 0x00501CF0 | 159B | - | - | 0x4706d0 |
| 270 | 0x1018 | Op1018 | 0x00501E20 | 160B | - | - | 0x4F4720 |
| 271 | 0x101B | Op101B | 0x00501EF0 | 160B | - | - | 0x4fae80, 0x4f9120 |
| 272 | 0x1020 | Op1020 | 0x00503210 | 160B | - | - | 0x4fae80, 0x4f6cf0 |
| 273 | 0x1023 | Op1023 | 0x00502370 | 160B | - | - | 0x4f60e0 |
| 274 | 0x1024 | Op1024 | 0x00502270 | 157B | - | - | 0x4fae80, 0x4f4570 |
| 275 | 0x1027 | Op1027 | 0x00502630 | 154B | - | - | 0x4f4800 |
| 276 | 0x1028 | Op1028 | 0x00502650 | 158B | - | - | 0x4f4830 |
| 277 | 0x1029 | Op1029 | 0x00502670 | 158B | - | - | 0x4f6150 |
| 278 | 0x102A | Op102A | 0x00502690 | 157B | - | - | 0x4fae80, 0x4f61a0 |
| 279 | 0x102B | Op102B | 0x005026F0 | 158B | - | - | 0x4fae80, 0x4f62a0 |
| 280 | 0x102C | Op102C | 0x00502750 | 158B | - | - | 0x4fae80, 0x4f6350 |
| 281 | 0x102D | Op102D | 0x00502810 | 160B | - | - | 0x4fae80, 0x4f6400 |
| 282 | 0x102E | Op102E | 0x00502870 | 158B | - | - | 0x4f4890 |
| 283 | 0x102F | Op102F | 0x00502890 | 160B | - | - | 0x4fae80, 0x4f48f0 |
| 284 | 0x1030 | Op1030 | 0x005029C0 | 160B | - | - | 0x4f4a00 |
| 285 | 0x1031 | Op1031 | 0x005029E0 | 156B | - | - | 0x4f4a80 |
| 286 | 0x1032 | Op1032 | 0x00502B00 | 154B | - | - | 0x4f4b10 |
| 287 | 0x1038 | Op1038 | 0x00502B80 | 158B | - | - | 0x4fae80, 0x4f67a0 |
| 288 | 0x103C | Op103C | 0x00502E20 | 158B | - | - | 0x4fae80, 0x4f67e0 |
| 289 | 0x103D | Op103D | 0x00502E90 | 160B | - | - | 0x4f4c10 |
| 290 | 0x103E | Op103E | 0x00502EF0 | 160B | - | - | 0x4f69d0 |
| 291 | 0x103F | Op103F | 0x00502FD0 | 160B | - | - | 0x4f4c80 |
| 292 | 0x1040 | Op1040 | 0x00502FF0 | 160B | - | - | 0x4f6b00 |
| 293 | 0x1041 | Op1041 | 0x005023B0 | 160B | - | - | 0x4f47b0 |
| 294 | 0x1042 | Op1042 | 0x00503010 | 158B | - | - | 0x4fae80, 0x4f6b50 |
| 295 | 0x1043 | Op1043 | 0x00503070 | 158B | - | - | 0x4fae80, 0x4f6d70 |
| 296 | 0x1044 | Op1044 | 0x00503270 | 160B | - | - | 0x4fae80, 0x4f6ec0 |
| 297 | 0x1045 | Op1045 | 0x00503330 | 157B | - | - | 0x4fae80, 0x4f6f40 |
| 298 | 0x1046 | Op1046 | 0x00503390 | 159B | - | - | 0x4fae80, 0x4f6fc0 |
| 299 | 0x1047 | Op1047 | 0x00503410 | 160B | - | - | 0x4fae80, 0x4f70c0 |
| 300 | 0x1048 | Op1048 | 0x005035F0 | 153B | - | - | 0x4fae80, 0x4f4ce0 |
| 301 | 0x1049 | Op1049 | 0x005037B0 | 158B | - | - | 0x4fae80, 0x4f7280 |
| 302 | 0x104A | Op104A | 0x00503930 | 160B | - | - | 0x4fae80, 0x4f7330 |
| 303 | 0x104B | Op104B | 0x00502F10 | 157B | - | - | 0x4f6a20 |
| 304 | 0x104C | Op104C | 0x00503990 | 158B | - | - | 0x4fae80, 0x4f4e20 |
| 305 | 0x104D | Op104D | 0x005039F0 | 160B | - | - | 0x4f4ef0 |
| 306 | 0x104E | Op104E | 0x00509610 | 159B | - | - | 0x4FAE80, 0x47DF80, 0x6ACD10, 0x6ACD10, 0x6ACD10 |
| 307 | 0x1050 | Op1050 | 0x00503A10 | 158B | - | - | 0x4f4f50 |
| 308 | 0x1051 | Op1051 | 0x00503A30 | 160B | - | - | 0x4f4fb0 |
| 309 | 0x1054 | Op1054 | 0x00503B00 | 160B | - | - | 0x4fae80, 0x4f5010 |
| 310 | 0x105B | Op105B | 0x00503C40 | 159B | - | - | 0x4f5060 |
| 311 | 0x105F | Op105F | 0x00501DD0 | 160B | - | - | 0x9832E6, 0x61DA10, 0x4F4720 |
| 312 | 0x1062 | Op1062 | 0x00504800 | 160B | - | - | 0x4F7470 |
| 313 | 0x1063 | Op1063 | 0x00504820 | 160B | - | - | 0x4FAE80, 0x4F74B0 |
| 314 | 0x1065 | Op1065 | 0x00504890 | 159B | - | - | 0x4f50c0 |
| 315 | 0x1066 | Op1066 | 0x005048B0 | 159B | - | - | 0x4f75f0 |
| 316 | 0x1067 | Op1067 | 0x005048D0 | 156B | - | - | 0x4f7650 |
| 317 | 0x1068 | Op1068 | 0x005048F0 | 159B | - | - | 0x4f5120 |
| 318 | 0x1069 | Op1069 | 0x005006E0 | 160B | - | - | 0x4fae80, 0x4d8360, 0x579b60 |
| 319 | 0x106A | Op106A | 0x00504910 | 160B | - | - | 0x4F8970 |
| 320 | 0x106B | Op106B | 0x00504950 | 156B | - | - | 0x4F76B0 |
| 321 | 0x106C | Op106C | 0x00504970 | 160B | - | - | 0x4F7750 |
| 322 | 0x106D | Op106D | 0x00504990 | 160B | - | - | 0x4F7800 |
| 323 | 0x106E | Op106E | 0x005049B0 | 160B | - | - | 0x4f78b0 |
| 324 | 0x106F | Op106F | 0x005049D0 | 160B | - | - | 0x4f5180 |
| 325 | 0x1070 | Op1070 | 0x005049F0 | 160B | - | - | 0x4f51e0 |
| 326 | 0x1074 | Op1074 | 0x00504CE0 | 157B | - | - | 0x4f5230 |
| 327 | 0x1077 | Op1077 | 0x00504BB0 | 159B | - | - | 0x4FAE80, 0x9832E6, 0x675C40 |
| 328 | 0x1078 | Op1078 | 0x00508C30 | 160B | - | - | 0x4fae80, 0x4efe80, 0x4be5a0, 0x4bd980, 0x4f1630 |
| 329 | 0x1079 | Op1079 | 0x00508E20 | 156B | - | - | 0x4fae80, 0x6ecc80, 0x66eaf0, 0x665260, 0x4d8a30 |
| 330 | 0x107A | Op107A | 0x00504C60 | 157B | - | - | 0x4FAE80, 0x4F7AF0 |
| 331 | 0x107B | Op107B | 0x0050B590 | 158B | - | - | 0x9832e6, 0x589b70, 0x5898f0, 0x9832e6, 0x670ca0 |
| 332 | 0x107C | Op107C | 0x00504DB0 | 160B | - | - | 0x9832e6 |
| 333 | 0x107D | Op107D | 0x00504E10 | 160B | - | - | 0x4f7b90 |
| 334 | 0x107E | Op107E | 0x0050B620 | 160B | - | - | 0x9832e6, 0x589b70, 0x5898f0, 0x9832e6, 0x6701b0 |
| 335 | 0x107F | Op107F | 0x00504E30 | 160B | - | - | 0x4f5290 |
| 336 | 0x1080 | Op1080 | 0x005019E0 | 160B | - | - | 0x4f4640 |
| 337 | 0x1081 | Op1081 | 0x00503470 | 160B | - | - | 0x4fae80, 0x4f6ec0 |
| 338 | 0x1082 | Op1082 | 0x005034D0 | 160B | - | - | 0x4fae80, 0x4f6f40 |
| 339 | 0x1083 | Op1083 | 0x00503530 | 160B | - | - | 0x4fae80, 0x4f6fc0 |
| 340 | 0x1084 | Op1084 | 0x00503590 | 160B | - | - | 0x4fae80, 0x4f70c0 |
| 341 | 0x1085 | Op1085 | 0x005027B0 | 158B | - | - | 0x4f61a0 |
| 342 | 0x1086 | Op1086 | 0x005027D0 | 158B | - | - | 0x4f62a0 |
| 343 | 0x1087 | Op1087 | 0x005027F0 | 160B | - | - | 0x4f6350 |
| 344 | 0x1088 | Op1088 | 0x00503750 | 154B | - | - | 0x4fae80, 0x4f7220 |
| 345 | 0x108A | Op108A | 0x0050AC40 | 159B | - | - | 0x4fae80, 0x9832e6, 0x5e02e0, 0x5e02e0, 0x467670 |
| 346 | 0x108D | Op108D | 0x00504E50 | 159B | - | - | 0x4f5310 |
| 347 | 0x108E | Op108E | 0x00504E70 | 157B | - | - | 0x4f4690 |
| 348 | 0x108F | Op108F | 0x00504E90 | 159B | - | - | 0x4f7c00 |
| 349 | 0x1090 | Op1090 | 0x00504EB0 | 160B | - | - | 0x4f7ef0 |
| 350 | 0x1091 | Op1091 | 0x00504ED0 | 157B | - | - | 0x4f5370 |
| 351 | 0x1092 | Op1092 | 0x00504EF0 | 160B | - | - | 0x4f53d0 |
| 352 | 0x1093 | Op1093 | 0x00502F30 | 157B | - | - | 0x4f7f50 |
| 353 | 0x1094 | Op1094 | 0x00502F50 | 160B | - | - | 0x4f6a70 |
| 354 | 0x1095 | Op1095 | 0x00502F70 | 160B | - | - | 0x4fae80, 0x4f6ab0 |
| 355 | 0x1096 | Op1096 | 0x00504F10 | 8B | - | - | 0x4f5440 |
| 356 | 0x1099 | Op1099 | 0x00504F30 | 160B | - | - | 0x4f8a50 |
| 357 | 0x109A | Op109A | 0x00504F50 | 159B | - | - | 0x4f54a0 |
| 358 | 0x109B | Op109B | 0x00504F70 | 159B | - | - | 0x4e26f0, 0x707610, 0x707980, 0x707370, 0x579b60 |
| 359 | 0x109C | Op109C | 0x00505020 | 160B | - | - | 0x4DE1C0, 0x579B60 |
| 360 | 0x109D | Op109D | 0x00505090 | 158B | - | - | 0x4f5520 |
| 361 | 0x109F | Op109F | 0x00502A00 | 158B | - | - | 0x4f64e0 |
| 362 | 0x10A0 | Op10A0 | 0x00502A20 | 158B | - | - | 0x4f65b0 |
| 363 | 0x10A1 | Op10A1 | 0x005050B0 | 158B | - | - | 0x4fae80, 0x4f7fa0 |
| 364 | 0x10A2 | Op10A2 | 0x00502A40 | 158B | - | - | 0x4fae80, 0x4f6640 |
| 365 | 0x10A3 | Op10A3 | 0x00502AA0 | 158B | - | - | 0x4fae80, 0x4f66a0 |
| 366 | 0x10A4 | Op10A4 | 0x00501760 | 160B | - | - | 0x4fae80, 0x9832e6, 0x65a2c0, 0x894bd0 |
| 367 | 0x10A6 | Op10A6 | 0x005005F0 | 156B | - | - | 0x665260 |
| 368 | 0x10A7 | Op10A7 | 0x00511800 | 156B | - | - | 0x4fae80, 0x51f0b0, 0x579b60 |
| 369 | 0x10AA | Op10AA | 0x005051D0 | 158B | - | - | 0x4f5570 |
| 370 | 0x10AB | Op10AB | 0x005051F0 | 158B | - | - | 0x4f55c0 |
| 371 | 0x10AC | Op10AC | 0x00502B20 | 158B | - | - | 0x4fae80, 0x4f4b10 |
| 372 | 0x10AF | Op10AF | 0x00505210 | 154B | - | - | 0x4f8050 |
| 373 | 0x10B0 | Op10B0 | 0x00505230 | 160B | - | - | 0x4f5600 |
| 374 | 0x10B3 | Op10B3 | 0x005129E0 | 155B | - | - | 0x4fae80, 0x9832e6, 0x9832e6, 0x664700, 0x664700 |
| 375 | 0x10B4 | Op10B4 | 0x00505350 | 157B | - | - | 0x4fae80, 0x4f5650 |
| 376 | 0x10B5 | Op10B5 | 0x005053D0 | 160B | - | - | 0x9832E6, 0x6760D0, 0x4DA2A0, 0x579B60, 0x4DA2A0 |
| 377 | 0x10B6 | Op10B6 | 0x00502960 | 160B | - | - | 0x4fae80, 0x4f4980 |
| 378 | 0x10B8 | Op10B8 | 0x0050B920 | 160B | - | - | 0x4fae80, 0x9832e6, 0x5e03a0, 0x41fb20, 0x4da2a0 |
| 379 | 0x10B9 | Op10B9 | 0x005053B0 | 160B | - | - | 0x4F56D0 |
| 380 | 0x10BA | Op10BA | 0x00502350 | 160B | - | - | |
| 381 | 0x10BC | Op10BC | 0x0050BAA0 | 160B | - | - | |
| 382 | 0x10BD | Op10BD | 0x0050BAC0 | 158B | - | - | 0x4fae80 |
| 383 | 0x10BE | Op10BE | 0x00505460 | 154B | - | - | 0x4f80a0 |
| 384 | 0x10BF | Op10BF | 0x0050BB20 | 158B | - | - | 0x4fae80, 0x4fae80, 0x6ecc80, 0x4ca970, 0x675d50 |
| 385 | 0x10C1 | Op10C1 | 0x00505480 | 158B | - | - | 0x4fae80, 0x4f80e0 |
| 386 | 0x10C3 | Op10C3 | 0x005054E0 | 158B | - | - | 0x4fae80, 0x4f8140 |
| 387 | 0x10C7 | Op10C7 | 0x005055A0 | 158B | - | - | 0x4fae80, 0x4f8200 |
| 388 | 0x10CA | Op10CA | 0x0050BF00 | 158B | - | - | 0x4FAE80, 0x4D8360, 0x4D8360, 0x4F9FB0, 0x579B60 |
| 389 | 0x10CB | Op10CB | 0x00505660 | 160B | - | - | 0x4F82C0 |
| 390 | 0x10CD | Op10CD | 0x0050BF80 | 159B | - | - | 0x4D8360, 0x4D8360, 0x4F9FB0, 0x579B60 |
| 391 | 0x10CE | Op10CE | 0x0050BFF0 | 159B | - | - | 0x4DB4A0, 0x469520, 0x4F9FB0, 0x579B60 |
| 392 | 0x10CF | Op10CF | 0x0050C160 | 160B | - | - | 0x4f9fb0, 0x579b60 |
| 393 | 0x10D0 | Op10D0 | 0x0050C230 | 160B | - | - | 0x9832e6, 0x579b60 |
| 394 | 0x10D2 | Op10D2 | 0x0050C330 | 156B | - | - | 0x9832e6, 0x579b60 |
| 395 | 0x10D4 | Op10D4 | 0x0050D020 | 160B | - | - | 0x4fae80, 0x565c50, 0x446af0, 0x5f23b0, 0x65fa90 |
| 396 | 0x10D5 | Op10D5 | 0x005056F0 | 157B | - | - | 0x5ace20 |
| 397 | 0x10D6 | Op10D6 | 0x00505710 | 160B | - | - | 0x4fae80, 0x4f8300 |
| 398 | 0x10D7 | Op10D7 | 0x005057D0 | 158B | - | - | 0x4f57a0, 0x579b60 |
| 399 | 0x10DE | Op10DE | 0x00515EF0 | 159B | - | - | 0x4fae80, 0x9832e6, 0x4b6cf0, 0x4d7630, 0x42b470 |
| 400 | 0x10DF | Op10DF | 0x00505770 | 158B | - | - | 0x4fae80, 0x4f5730 |
| 401 | 0x10E0 | Op10E0 | 0x005058D0 | 160B | - | - | 0x4FAE80, 0x4F8370 |
| 402 | 0x10E1 | Op10E1 | 0x00505930 | 160B | - | - | 0x4f57d0 |
| 403 | 0x10E2 | Op10E2 | 0x0050C620 | 160B | - | - | 0x4FAE80, 0x9832E6, 0x5E0F30 |
| 404 | 0x10E3 | Op10E3 | 0x00505970 | 160B | - | - | 0x4f5810 |
| 405 | 0x10E4 | Op10E4 | 0x00505990 | 160B | - | - | 0x4fae80, 0x4f83d0 |
| 406 | 0x10E5 | Op10E5 | 0x005059F0 | 159B | - | - | 0x4f5880 |
| 407 | 0x10E6 | Op10E6 | 0x005030D0 | 157B | - | - | 0x4fae80, 0x4f6d70 |
| 408 | 0x10E7 | Op10E7 | 0x005032D0 | 157B | - | - | 0x4fae80, 0x65d620, 0x65d620, 0x4fae80, 0x4f6f40 |
| 409 | 0x10E8 | Op10E8 | 0x0050C070 | 157B | - | - | 0x9832e6, 0x4f9fb0, 0x579b60 |
| 410 | 0x10E9 | Op10E9 | 0x0050C0F0 | 154B | - | - | 0x9832E6, 0x5E2E00, 0x4F9FB0, 0x579B60 |
| 411 | 0x10ED | Op10ED | 0x00505A10 | 159B | - | - | 0x4f5900 |
| 412 | 0x10F4 | Op10F4 | 0x00505C00 | 159B | - | - | 0x4f73f0 |
| 413 | 0x10F5 | Op10F5 | 0x0050C790 | 158B | - | - | 0x4FAE80, 0x9832E6, 0x6135F0, 0x6210D0, 0x9832E6 |
| 414 | 0x10F6 | Op10F6 | 0x00503650 | 159B | - | - | 0x4fae80, 0x4f4d50 |
| 415 | 0x10F7 | Op10F7 | 0x005036B0 | 158B | - | - | 0x4fae80, 0x4f71d0 |
| 416 | 0x10F9 | Op10F9 | 0x00505C20 | 160B | - | - | 0x4f5960 |
| 417 | 0x10FA | Op10FA | 0x0050CA90 | 157B | - | - | 0x4fae80, 0x579b60 |
| 418 | 0x10FB | Op10FB | 0x00505C40 | 153B | - | - | 0x4f59b0 |
| 419 | 0x10FE | Op10FE | 0x005033F0 | 159B | - | - | 0x4f7030 |
| 420 | 0x10FF | Op10FF | 0x00505C60 | 159B | - | - | 0x4f5a00 |
| 421 | 0x1100 | Op1100 | 0x00513FC0 | 160B | - | - | 0x4fae80, 0x55e000, 0x4a78d0, 0x579b60, 0x579b60 |
| 422 | 0x1102 | Op1102 | 0x00503710 | 156B | - | - | 0x4f4da0 |
| 423 | 0x1103 | Op1103 | 0x00503730 | 158B | - | - | 0x4f4de0 |
| 424 | 0x1105 | Op1105 | 0x0050C8D0 | 159B | - | - | 0x4FAE80, 0x9832E6, 0x61D5B0 |
| 425 | 0x1106 | Op1106 | 0x00505C80 | 159B | - | - | 0x9832e6, 0x4fae80, 0x5faa70, 0x579b60 |
| 426 | 0x1107 | Op1107 | 0x0050CBC0 | 154B | - | - | 0x9832E6, 0x9832E6, 0x4FAE80, 0x4672D0, 0x579B60 |
| 427 | 0x1108 | Op1108 | 0x00505D10 | 160B | - | - | 0x4F5A80 |
| 428 | 0x1109 | Op1109 | 0x00505D90 | 160B | - | - | 0x4f5ae0 |
| 429 | 0x110A | Op110A | 0x00502EB0 | 157B | - | - | 0x4f68f0 |
| 430 | 0x110B | Op110B | 0x00502ED0 | 160B | - | - | 0x4f6960 |
| 431 | 0x1110 | Op1110 | 0x0050D3E0 | 158B | - | - | 0x4fae80, 0x5f1910, 0x65d1e0 |
| 432 | 0x1112 | Op1112 | 0x00505DB0 | 159B | - | - | 0x4F84F0 |
| 433 | 0x1113 | Op1113 | 0x0050C1C0 | 160B | - | - | 0x4d7990, 0x4d7990, 0x4f9fb0, 0x579b60 |
| 434 | 0x1114 | Op1114 | 0x0050D4C0 | 158B | - | - | 0x4fae80, 0x6a9b40, 0x6a8d00, 0x40d4d0, 0x432860 |
| 435 | 0x1115 | Op1115 | 0x00501A00 | 160B | - | - | 0x4fae80, 0x4f45d0 |
| 436 | 0x1116 | Op1116 | 0x00500570 | 157B | - | - | 0x4FAE80, 0x4F8AD0 |
| 437 | 0x1118 | Op1118 | 0x00505DD0 | 157B | - | - | 0x4FAE80, 0x4F8B90 |
| 438 | 0x1119 | Op1119 | 0x00505E60 | 158B | - | - | 0x4fae80, 0x4caa10 |
| 439 | 0x111A | Op111A | 0x00505EE0 | 158B | - | - | 0x4f8c20 |
| 440 | 0x111D | Op111D | 0x00504930 | 160B | - | - | 0x4F89E0 |
| 441 | 0x111E | Op111E | 0x00505F20 | 158B | - | - | 0x4f8cf0 |
| 442 | 0x111F | Op111F | 0x00505F40 | 160B | - | - | 0x4f8db0 |
| 443 | 0x1120 | Op1120 | 0x00505F60 | 160B | - | - | 0x4fae80, 0x4f8e70 |
| 444 | 0x1121 | Op1121 | 0x00505FC0 | 158B | - | - | 0x4F8F30 |
| 445 | 0x1127 | Op1127 | 0x00506260 | 160B | - | - | 0x4fae80, 0x4ca9c0, 0x4e51f0 |
| 446 | 0x1128 | Op1128 | 0x00510A90 | 160B | - | - | 0x4706e0, 0x405790, 0x405790, 0x560920, 0x579b60 |
| 447 | 0x112C | Op112C | 0x005062F0 | 160B | - | - | 0x4f9010 |
| 448 | 0x112E | Op112E | 0x00501120 | 157B | - | - | 0x9832E6, 0x4DA2A0, 0x579B60 |
| 449 | 0x112F | Op112F | 0x00501180 | 160B | - | - | 0x9832E6, 0x4DA2A0, 0x579B60 |
| 450 | 0x1130 | Op1130 | 0x0050CC80 | 159B | - | - | 0x9832E6, 0x4FAE80, 0x41F420, 0x41E980, 0x579B60 |
| 451 | 0x1131 | Op1131 | 0x00505D50 | 155B | - | - | 0x4F8420 |
| 452 | 0x1132 | Op1132 | 0x00505D70 | 158B | - | - | 0x4F8480 |
| 453 | 0x1133 | Op1133 | 0x0050CD30 | 159B | - | - | 0x9832e6, 0x5e02e0, 0x4fae80, 0x65d4a0, 0x65d4c0 |
| 454 | 0x1135 | Op1135 | 0x00505D30 | 159B | - | - | 0x4F5D80 |
| 455 | 0x1136 | Op1136 | 0x00503140 | 160B | - | - | 0x4fae80, 0x4f6e50 |
| 456 | 0x1138 | Op1138 | 0x00506310 | 160B | - | - | 0x4fae80, 0x4f8590 |
| 457 | 0x1139 | Op1139 | 0x00506370 | 160B | - | - | 0x4F5B30 |
| 458 | 0x113A | Op113A | 0x00506390 | 157B | - | - | 0x4F5BB0 |
| 459 | 0x113B | Op113B | 0x00505950 | 160B | - | - | 0x4f57f0 |
| 460 | 0x113E | Op113E | 0x005063B0 | 160B | - | - | 0x4F85E0 |
| 461 | 0x113F | Op113F | 0x00508700 | 158B | - | - | 0x4FAE80, 0x673A50, 0x7616D0, 0x9832E6, 0x6005F0 |
| 462 | 0x1140 | Op1140 | 0x005063D0 | 156B | - | - | 0x4F5C50, 0x579B60 |
| 463 | 0x1143 | Op1143 | 0x00506410 | 159B | - | - | 0x4F5C90, 0x579B60 |
| 464 | 0x1147 | Op1147 | 0x005064B0 | 160B | - | - | 0x4f5cb0, 0x579b60 |
| 465 | 0x1148 | Op1148 | 0x005021E0 | 158B | - | - | 0x9832E6, 0x6A2190, 0x4FAE80, 0x579B60 |
| 466 | 0x1149 | Op1149 | 0x00506570 | 160B | - | - | 0x4F5D60, 0x579B60 |
| 467 | 0x114B | Op114B | 0x00507470 | 159B | - | - | 0x4fae80, 0x41e6f0, 0x48da00 |
| 468 | 0x114C | Op114C | 0x00506530 | 160B | - | - | 0x4F86A0, 0x579B60 |
| 469 | 0x114F | Op114F | 0x0050AAA0 | 155B | - | - | 0x4fae80, 0x9832e6, 0x9832e6, 0x4677f0, 0x467270 |
| 470 | 0x1152 | Op1152 | 0x005067C0 | 160B | - | - | 0x4F8720, 0x579B60 |
| 471 | 0x1153 | Op1153 | 0x005064F0 | 160B | - | - | 0x4F5D20, 0x579B60 |
| 472 | 0x1157 | Op1157 | 0x0050FF70 | 158B | - | - | 0x401f00, 0x579b60, 0x579b60, 0x579b60 |
| 473 | 0x1161 | Op1161 | 0x00506D00 | 160B | - | - | 0x4f5e30, 0x579b60 |
| 474 | 0x1162 | Op1162 | 0x00506CC0 | 158B | - | - | 0x4f5df0, 0x579b60 |
| 475 | 0x1163 | Op1163 | 0x00513090 | 158B | - | - | 0x4fae80, 0x434820, 0x43b420, 0x4bddc0 |
| 476 | 0x1166 | Op1166 | 0x00506D40 | 157B | - | - | 0x4f5e60, 0x579b60 |
| 477 | 0x1167 | Op1167 | 0x00511570 | 157B | - | - | 0x5e02e0, 0x447df0, 0x9832e6, 0x5f1910, 0x519c50 |
| 478 | 0x1169 | Op1169 | 0x00506D80 | 157B | - | - | 0x4f8740, 0x579b60 |
| 479 | 0x116A | Op116A | 0x00505F00 | 158B | - | - | 0x4f8630 |
| 480 | 0x116D | Op116D | 0x00506DC0 | 160B | - | - | 0x4f87f0 |

### §67.6.1 台帳 impl とデコンパイル本文の突合可否（2026-10-23 追記）

本節の台帳 impl（480 opid / 527 非ゼロ impl）を `docs\Oblivion_decompiled.c` の `FUN_*` 定義と突合する際は、**まず `tmp\re\v10_impl_decompile_join.csv`（527行）で可否を確認**すること。

| 区分 | 件数 | 意味 |
|---|---|---|
| `in_decompile=yes` | **165** | デコンパイル本文と突合可能（`decompile_line` 列に行番号あり） |
| `in_decompile=no` + `cc_prefix=yes` | **260** | 関数先頭（int3 前置）は実在するが `FUN_` 未生成＝**Ghidra 完全欠落**（**V10 旧分類: CC前置≥4 閾値**）／ V61: NO_FUNCTION 260/260 |
| `in_decompile=no` + `cc_prefix=no` | **102** | int3 境界なし＝前関数に吸収の可能性（**V10 旧分類: CC前置≥4 閾値**）／ V61: NO_FUNCTION 102/102 |

⚠️ Ghidra ラベルは **hex 部分が小文字**（`FUN_00503c60`）で出力されるため、照合は必ず **lowercased** で行うこと（大文字小文字の不一致は本セッションで3回偽陰性を起こした）。
※上表 260/102 は **V10 旧分類（CC前置≥4 閾値）**。推奨サブ分類は **319/43（V5・CC前置≥2 閾値）**。**「362」の集合自体は V5/V10 で impl 単位により完全一致**（差は cc×2〜3 の59件の小分類閾値のみ）。統一定義＝「ギャップ = テーブル由来 impl≠0（527）のうち decompiled.c に `FUN_` 定義が無いもの = 362」（出典 `tmp/re/v015_v20_v22_ledger_audit.md` §4、2026-10-24）。

**V61 実測（2026-10-24）**: 新解析の関数総数 **21,240** に対し `docs\Oblivion_decompiled.c`（1,066,496行）の lowercased `FUN_` 定義は **20,465**（`thunk_FUN_` 87 を含め 20,552、`FUN_` トークン全体 20,558、定義なし参照のみ6件）。差は **+775 / +688**。上表260件（`ghidra_missing`）は **V5 の cc前置≥4 セットと完全一致**（257ユニークVA・対称差0）。`absorbed_suspect` 102件は「V5=欠落（cc2〜3）59件」＋「V5=吸収（cc≤1）43件」の合算であり、**この59件のみ V5/V10 で小分類が逆**。**新解析では362件すべて `contained=0`** のため、`absorbed_suspect` の「前関数に統合されている」という機構説は V61 では 0/102 で観測されず＝**吸収説の弱化・再検討材料**（ただし前関数自体の新解析での存在有無は未照会のため決定的否定ではない）。

Ghidra 本体は `C:\Users\hiroki.kogarumai\.copilot\chats\2026-10-09\improved-waffle-2dbf7451\ghidra_12.1.4_PUBLIC`（**12.1.4 PUBLIC** / Java21）で利用可能となり、2026-10-24 19:38:29–19:44:52 に `analyzeHeadless` を完走した（分析353秒・自己申告352秒、`Analysis succeeded` / `Post-analysis succeeded` / `Save succeeded` / `Import succeeded` の4点取得、ERROR 0件・WARN 11件）。ギャップ362件の再ラベル化検証は**実施済み**で、**362/362 が `NO_FUNCTION`（`defined=0` / `contained=0`、`containing_name` 全行空）**＝新旧どちらの自動解析でも関数化されない（出典 `%TEMP%\opencode\gap_scan.csv`、V61）。旧記述「Ghidra 本体不在・未実施（TODO V23）」は**失効**。

### §67.7 残課題

1. 頻度未計測の 368 件について SCDA スキャン対象を拡大し頻度を実測する
2. block-type 29 件のイベント発火元（`0x4FB5F0` の呼出側）の特定
3. `0x100〜0xFFF` 中間域 124 件（**コンソールコマンド帯**。旧「条件・式系」は誤り＝【訂正 2026-10-25, V105】）の分類

### §67.8 証跡

- 原表: `tmp/re/svm_495_miss_addrs.md`（480 行、頻度降順）
- opcode 表: `tmp/re/s57_svm_8_opcode_table.txt`
- 注釈 DB: `tmp/re/annotate_db.json`（functions 368 / structs 7）

### §67.9 台帳非掲載 52 opid（V15 監査 2026-10-24）

テーブル 532 エントリ（opid 重複0）− 台帳ユニーク 480 = **非掲載 52 件**。逆方向（台帳にあってテーブルに無い）は 0 件。背景の「8件」は V9 報告の部分集合（直接E8ゼロ20件のうち非掲載だった8件）の取り違えであり、**全体差集合は 52 件**。

| 理由 | 件数 | 根拠（要点） |
|---|---|---|
| impl == 0（ハンドラ実体なし・哨兵等） | **5** | 0x0183 / 0x1019 / 0x101A / 0x1035 / 0x104F |
| annotate_db 登録済み（§67.0 の除外規則） | **25** | impl VA が annotate_db functions キーと一致。台帳480件との重複0＝除外規則は正しく機能 |
| 共有スタブ impl `0x977C50`（`mov al,1; ret`、V9 K1） | **7** | 0x0141 / 0x0173 / 0x10DC / 0x110C / 0x114A / 0x115F / 0x1160 |
| **理由未特定（UNDET）** | **15** | 下表 |
| 合計 | **52** | |

理由未特定15件（opid / idx / name / impl / V5・V10 判定）:

| opid | idx | name | impl | V5 | V10 | 備考 |
|---|---|---|---|---|---|---|
| 0x0016 | 22 | OnMagicEffectHit | 0x005045E0 | 欠落(cc×8) | ghidra_missing | block-type。SCDA頻度10,480で台帳なら rank2 なのに不掲載 |
| 0x001E | 30 | OnReset | 0x005045A0 | 欠落(cc×8) | ghidra_missing | block-type |
| 0x0117 | 54 | PickRefByID | 0x00513E90 | present | present | decompiled に FUN_ 定義あり |
| 0x0158 | 119 | SetTargetRefraction | 0x00507E60 | present | present | 同上 |
| 0x101F | 194 | GetButtonPressed | 0x005072B0 | 欠落(cc×8) | ghidra_missing | V9 K4 で分析済み |
| 0x10C5 | 360 | GetPCFactionSteal | 0x00505540 | present | present | |
| 0x10C9 | 364 | GetPCFactionSubmitAuthority | 0x00505600 | present | present | |
| 0x10D9 | 380 | ShowClassMenu | 0x00505810 | 吸収 | absorbed_suspect | V5/V10 一致 |
| 0x10DA | 381 | ShowRaceMenu | 0x00505850 | 欠落(cc×8) | ghidra_missing | |
| 0x10DB | 382 | ShowBirthSignMenu | 0x00505870 | 欠落(cc×8) | ghidra_missing | |
| 0x10F2 | 405 | GetUnconscious | 0x00505B50 | 欠落(cc×6) | ghidra_missing | |
| 0x111B | 446 | SetCellFullName | 0x00512AE0 | 欠落(cc×8) | ghidra_missing | |
| 0x113D | 480 | ModScale | 0x00501E40 | 欠落(cc×8) | ghidra_missing | |
| 0x1154 | 503 | SetActorRefraction | 0x0050E340 | present | present | |
| 0x115B | 510 | SetNoAvoidance | 0x00501390 | 吸収 | absorbed_suspect | V5/V10 一致 |

- impl VA は全て範囲内（0x501390〜0x513E90）。cc 前置の有無・gate 呼出の有無では分類不能（cc=1〜15 に分散、gate あり9/なし6、台帳側にも gate なしハンドラ12件）。
- Android 側（`script_functions.cpp` / `native_scda_bridge.cpp` / `script_opcodes.h`）にも15件の実装・マッピングは**無い**。
- 台帳生成スクリププト未残存のため生成規則の盲点と推定（**未確定**）。V9 の未解決項「台帳非掲載8 opid」は本監査で 7件（スタブ）＋1件（0x101F＝UNDET15 内包）に分解でき、**残る未解決は UNDET15**。

- 監査の全文: `tmp/re/v015_v20_v22_ledger_audit.md`（V15/V20/V22 併設）

---

## §68 Script VM FunctionID 追加仕様（7 件）（2026-10-22）

### §68.0 概要

§67 の MISS 480 件のうち、**スクリプトコマンドとして完結し既存ハンドラと衝突しない 7 件**について、opcode → FunctionID → impl VA → 実装手順までを確定した。Android版 `script_opcodes.h` / `script_functions.cpp` / `script_functions.h` / `script_disasm.cpp` / `native_scda_bridge.cpp` への反映仕様を示す。 ※（2026-10-24 V15 監査の注記）この7件のうち**6件（0x1026/0x1037/0x105E/0x1075/0x1076/0x108B）は annotate_db 登録済みのため §67 台帳（MISS 480）には非掲載**、台帳掲載は 0x108C のみ — §68 はテーブル全体（532 エントリ）を母数としている。

### §68.1 欠落一覧 [確定]

| FunctionID | opcode | enum | name | bridge | handler | 備考 |
|---|---|---|---|---|---|---|
| StopQuest | 0x1037 | あり 0x007A | あり | あり | **なし** | enum/name/bridge のみ |
| Evp | 0x105E | なし | あり | なし | なし | 全欠落 |
| PlaySound | 0x1026 | なし | あり | なし | なし | 全欠落 |
| ModCrimeGold | 0x1076 | なし | あり | なし | なし | 全欠落 |
| SetCrimeGold | 0x1075 | なし | なし | なし | なし | 全欠落 |
| KillActor | 0x108B | なし | なし | なし | なし | 全欠落 |
| ResurrectActor | 0x108C | なし | なし | なし | なし | 既存 Resurrect (0x0015) とは別物 |

新規 FunctionID は 0x009A〜0x009F の 6 件を割り当てる。`native_scda_decoder.cpp` は全 7 opcode の名前を返却済み、`native_scda_bridge.cpp:33` に `{0x1037, FunctionID::StopQuest}` が既存。

### §68.2 各 FunctionID 設計 [確定]

#### §68.2.1 StopQuest（0x1037 → FunctionID 0x007A）

| 項目 | 値 |
|---|---|
| 引数 | `[1][questRef]`（argLen 5 固定） |
| impl VA | 0x502D80 |
| struct | 0xAA20（quest reference） |
| flags | 0x00010000（no ref / modify） |
| SCDA 頻度 | 48 |
| 難易度 | trivial（約 15 行） |

handler のみ未実装。`quest->stop()` を呼び、running フラグを落として active quest リストから外す。`registerTier3Functions()` に 1 行追加。

#### §68.2.2 Evp / EvaluatePackage（0x105E → FunctionID 0x009A）

| 項目 | 値 |
|---|---|
| 引数 | `[1][ref]`（argLen 0 または 5） |
| impl VA | 0x50AF90 |
| dispatch | 0x4FDE30 |
| SCDA 頻度 | 558（高頻度） |
| 難易度 | trivial（約 10 行） |

```asm
0x50AF90: push ecx
0x50AF91: push 0x00b152b0        ; PTR_DAT - AI package type table
0x50AF96: mov ecx, [esp+0x14]    ; ref arg
0x50AFA0: push eax
0x50AFA1: lea eax, [esp+0xc]
0x50AFA5: push eax
0x50AFA6: call 0x4FAE80          ; gate
0x50AFAB: test al, al
0x50AFAD: jne 0x50AFB4
0x50AFAF: xor al, al
0x50AFB1: ret
0x50AFB4: call 0x569020          ; PackageSelect_Main
0x50AFB9: mov al, 1
0x50AFBB: ret
```

実体は `0x569020`（PackageSelect_Main）の呼出のみ。`actor->evaluatePackage()` 相当。

#### §68.2.3 PlaySound（0x1026 → FunctionID 0x009B）

| 項目 | 値 |
|---|---|
| 引数 | `[1][soundRef]`（argLen 5 固定） |
| impl VA | 0x509490 |
| dispatch | 0x4FDE30 |
| struct | 0xA9E4（sound reference） |
| flags | 0x00010000（no ref / modify） |
| SCDA 頻度 | 111 |
| 難易度 | medium（約 40 行、サウンドシステム統合が必要） |

```asm
0x509490: push ecx
0x509491: mov ecx, [esp+0xc]     ; sound ref
0x509495: push eax
0x509496: lea eax, [esp+8]
0x50949A: push eax
0x50949B: call 0x4FAE80
0x5094A0: test al, al
0x5094A2: jne 0x5094A9
0x5094A4: xor al, al
0x5094A6: ret
0x5094A9: call 0x6AE0A0          ; SoundCreate
0x5094AE: call 0x6B7190          ; SoundPlay
0x5094B3: call 0x6B73E0          ; SetActive
0x5094B8: mov al, 1
0x5094BA: ret
```

3 段（生成 → 再生 → アクティブ化）を踏む唯一の medium 案件。移植側は `AudioManager` に 1 本の `playSound(formID)` を用意して 3 段を内包させる。

#### §68.2.4 ModCrimeGold（0x1076 → FunctionID 0x009C）

| 項目 | 値 |
|---|---|
| 引数 | `[1][ref][delta]`（argLen 5 / 7 / 8） |
| impl VA | 0x504D00 |
| dispatch | 0x4FDE30 |
| struct | 0xA6CC（ref + float） |
| flags | 0x00010000 |
| SCDA 頻度 | 15 |
| 難易度 | trivial（約 35 行） |

```asm
0x504D00: push ecx
0x504D01: fild dword [esp+0x14]  ; load delta as int
0x504D05: mov ecx, [esp+0x10]    ; ref
0x504D09: push eax
0x504D0A: lea eax, [esp+8]
0x504D0E: push eax
0x504D0F: call 0x4FAE80
0x504D14: test al, al
0x504D16: jne 0x504D1D
0x504D18: xor al, al
0x504D1A: ret
0x504D1D: call [eax+0x254]       ; Actor.vt+0x254 = ModCrimeGold
0x504D23: mov al, 1
0x504D25: ret
```

delta は `fild` で整数→float 変換される。実体は `Actor` の vtable スロット **+0x254**。

#### §68.2.5 SetCrimeGold（0x1075 → FunctionID 0x009D）

| 項目 | 値 |
|---|---|
| 引数 | `[1][ref][gold]`（argLen 5 / 7） |
| impl VA | 0x50B4A0 |
| dispatch | 0x4FDE30 |
| struct | 0xA6CC |
| flags | 0x00010000 |
| SCDA 頻度 | 9 |
| 難易度 | trivial（約 30 行） |

ModCrimeGold と同系。差分加算ではなく直接設定。

#### §68.2.6 KillActor（0x108B → FunctionID 0x009E）

| 項目 | 値 |
|---|---|
| 引数 | `[1][targetRef]`（argLen 2 / 5） |
| impl VA | 0x501960 |
| dispatch | 0x4FDE30 |
| struct | 0xABAC（ref） |
| flags | 0x00010001（ref required） |
| SCDA 頻度 | 121 |
| 難易度 | trivial（約 25 行） |

```asm
0x501960: push ecx
0x501961: mov ecx, [esp+0xc]
0x501965: push eax
0x501966: lea eax, [esp+8]
0x50196A: push eax
0x50196B: call 0x4FAE80
0x501970: test al, al
0x501972: jne 0x501979
0x501974: xor al, al
0x501976: ret
0x501979: call 0x9832E6          ; RTDynamicCast (resolve ref)
0x50197E: test eax, eax
0x501D80: je 0x50198C
0x501982: push 0
0x501984: push 0
0x501986: mov ecx, eax
0x501988: call 0x6005F0          ; Actor::Kill
0x50198D: mov al, 1
0x50198F: ret
```

`0x9832E6` は `RTDynamicCast`（`0xB03070` = Actor RTTI）。キャスト失敗時は `al=1` を返す（無言成功）点に注意 [確定]。

#### §68.2.7 ResurrectActor（0x108C → FunctionID 0x009F）

| 項目 | 値 |
|---|---|
| 引数 | `[1][targetRef]`（argLen 2 / 7） |
| impl VA | 0x510150 |
| dispatch | 0x4FDE30 |
| struct | 0xA6D8 |
| flags | 0x00010001 |
| SCDA 頻度 | 63 |
| 難易度 | trivial（約 25 行） |

```asm
0x510150: push ecx
0x510151: mov ecx, [esp+0xc]
0x510155: push eax
0x510156: lea eax, [esp+8]
0x51015A: push eax
0x51015B: call 0x4FAE80
0x510160: test al, al
0x510162: jne 0x510169
0x510164: xor al, al
0x510166: ret
0x510169: call [eax+0x20C]       ; Actor.vt+0x20C = Resurrect
0x51016F: mov al, 1
0x510171: ret
```

**既存 Resurrect（0x0015）との違い** [確定]: 0x0015 は旧実装で HighProcess 再生成を含む。0x108C は新実装で `Actor` vtable スロット **+0x20C** を呼ぶだけ。移植側では別 FunctionID として扱う。

### §68.3 実装順序 [推定]

| Phase | FunctionID | opcode | 難易度 | 行数 | 備考 |
|---|---|---|---|---|---|
| P1 | StopQuest | 0x1037 | trivial | 約 15 | enum / bridge あり、handler 追加のみ |
| P1 | Evp | 0x105E | trivial | 約 10 | 呼出のみ、頻度 558 で最も効果が高い |
| P1 | KillActor | 0x108B | trivial | 約 25 | `Actor::Kill` 0x6005F0 呼出 |
| P1 | ResurrectActor | 0x108C | trivial | 約 25 | `Actor.vt+0x20C` 呼出 |
| P2 | ModCrimeGold | 0x1076 | trivial | 約 35 | `Actor.vt+0x254` |
| P2 | SetCrimeGold | 0x1075 | trivial | 約 30 | crimeGold 直接設定 |
| P2 | PlaySound | 0x1026 | medium | 約 40 | AudioManager 統合が必要 |

### §68.4 変更ファイル一覧

1. `script_opcodes.h` — FunctionID enum に 6 件追加（0x009A〜0x009F）
2. `script_functions.cpp` — `fnXxx` 実装 + `registerTier3Functions()` に 7 件追加
3. `script_functions.h` — `fnXxx` 宣言
4. `script_disasm.cpp` — `getFunctionName` に 7 件追加
5. `native_scda_bridge.cpp` — opcode → FunctionID マッピング 6 件追加（StopQuest は既存）

### §68.5 検証項目

| FunctionID | 検証内容 |
|---|---|
| StopQuest | クエスト開始 → StopQuest → `GetQuestRunning == false` |
| Evp | NPC に package 付与 → Evp → package 再選択 |
| PlaySound | SoundFormID 指定 → 再生 |
| ModCrimeGold | bounty 加算 → guard 警戒開始 |
| KillActor | NPC 指定 → 死亡 → ragdoll 発火 |
| ResurrectActor | 死亡 NPC 指定 → 復活 → HP 全回復 |

### §68.6 証跡

- 仕様書: `tmp/re/functionid_design_spec.md`
- ASM 証跡: `tmp/re/s69_scda_b_2_handlers.txt`（capstone detail mode）
- opcode 表: `tmp/re/s57_svm_8_opcode_table.txt`

---

## §69 リスト / イベント・コンテナ構造と `+0x40` 所有オブジェクト（2026-10-22）

### §69.0 概要

Script VM のイベント管理とスクリプトオブジェクトのリスト操作を支える 2 系統のコンテナ構造を確定した。従来「同一オブジェクト内の同一構造」と解釈していたが、**汎用リスト・コンテナ（`this+0x40`）とイベント・コンテナ（`this+0x08`）は別構造**である [確定]。

### §69.1 リスト操作の全容 [確定]

| 操作 | VA | コンテナ offset | 直接 callers | 備考 |
|---|---|---|---|---|
| Push | 0x446CB0 | +0x00 / +0x04 | 347 | 汎用リスト挿入 |
| Pop | 0x6135F0 | +0x40 | 234 | 汎用リスト取出 |
| Search | 0x613640 | +0x40 | - | `node->data->id == search_id` で探索 |
| Event Add | 0x4FB510 | +0x08 | 1 | `0x4FB5F0` からのみ呼ばれる |
| Event Check | 0x4FB5F0 | +0x08 | 22 | form ID 照合の連結リスト走査 |
| Event Cleanup | 0x4FA020 | +0x08 | - | 全ノード + データを free |

#### コンテナ・レイアウト（`this+0x40`）[確定]

| offset | フィールド | 型 |
|---|---|---|
| +0x00 | top_data | DataNode* |
| +0x04 | next_node | ListNode* |

#### list pop（0x6135F0）のアルゴリズム [確定]

1. `container = this + 0x40`
2. `container == NULL` または `container->next == NULL && container->top == NULL` → NULL を返す
3. `container->top != NULL` → `container->top->data` を返す
4. `top == NULL` の場合 → `node = container->next` を unlink（`container->next = node->next`）し、`top = node->data` を復元、`free(node)`（`0x401F20`）してループ

#### 訂正 [確定]

`0x613605` / `0x61E5D9` は**独立関数ではない**（前者は `0x6135F0` の関数本体内部、後者はより大きな関数の内部。直接 callers 0 件、`.rdata` vtable 参照 0 件）。既存解析に独立関数として扱った箇所があれば訂正を要する。

### §69.2 イベント・コンテナと NodeData [確定]

| 項目 | 値 |
|---|---|
| NodeData サイズ | 8 バイト |
| NodeData +0x00 | node_id（uint32） |
| NodeData +0x04 | mask_bits（uint32） |
| EventContainer +0x00 | top_data（DataNode*） |
| EventContainer +0x04 | next_node（ListNode*） |
| cleanup_event_list | 0x4FA020 |

- `cleanup_event_list`（0x4FA020）は各イベントノードとそのデータを free し、コンテナを free してポインタを NULL にする [確定]。
- イベントノードは**個別には free されない**。script object の破棄、または `cleanup_event_list` まで残る [確定]。
- `0x4FB510` は node_id を取る event node add で、呼出元は `0x4FB5F0` のみ [確定]。
- `0x4FB5F0` は form ID を照合する連結リスト走査で、新規時のみ `0x4FB510` を呼ぶ [確定]。
- `0x446CB0` は 347 callers の汎用リスト挿入で、`0x4FB510` もこれを使ってノードを挿入する [確定]。

### §69.3 `+0x40` コンテナの所有オブジェクト [確定]（2026-10-25 に V98 で解決）

**【訂正 2026-10-25 (V98)】`+0x40` コンテナを所有するのは `TESObjectREFR` ではなく `CombatController`（`.?AVCombatController@@`、vtable `0xA70A14`・60 スロット・size `0x1C0`）**。`this+0x40` は 8B コンテナ `{+0x00 top_data, +0x04 next_node}` への**ポインタ**（埋め込みではない）。生成 = `FUN_0x61BB60`（`push 8` → `malloc` → ゼロ化 → `mov [esi+0x40],eax`）、解放 = `FUN_0x61C130`（drain `0x6162D0` → `call 0x401F20`）。`vt+0x330` / `vt+0x334` は **206 スロット以上の 9 クラスのみ**に存在（Actor/Character/Creature = `0x5E6190`/`0x5E6110`、PlayerCharacter = `0x6F7070`/`0x6FE080`、BaseProcess = `0x68F970`/`0x6F7070`、Low/MidLow/MidHigh/High = `0x6455F0` 等）、コンテナ経由の実装 = `0x5E6190`（`[ecx+0x58]→[+0x08]→byte[+0x20]==0x0C` で CombatController を返す）。TESObjectREFR は 105 スロットで `+0x330` 不在（TESForm 55 / CombatController 60）。詳細は `tmp/re/b08_container_owner.md` と `tmp/re/b07_vtable_index.md` [確定]。

呼出パターン（**【訂正】`@0x50C41A` は文字列出力であって vtable 呼び出しなし**。正の経路は `0x50C81C → 0x50C830`（`FUN_0050C790` 内、`0x50C7FF` で TESObjectREFR→Actor への dynamic_cast）。以下は `vt+0x330` 呼出しの一般形）:

```asm
mov edx, [esi]
mov eax, [edx+0x330]
mov ecx, esi
call eax
```

| 呼出元 | 関数 | 内容 |
|---|---|---|
| 0x50C430 | 0x50C390（スクリプト経路） | `0x4FAE80` で引数デコード後、`esi` と player `0xB333C4` を比較、`[esi+0x58]` の base form を確認、`vt+0x330(esi) -> edi`、`list_pop(edi)` = `0x6135F0`、続けて `0x6210D0(edi, popped)` を呼ぶ |
| 0x5E6217 | 0x5E61B0（直接 callers 0 件 → 仮想関数） | グローバル `0xB3A6B0` を `0x572EA0`（float 比較）で読み、`vt+0x334(push 1)`、`vt+0x330(esi)` の順に呼ぶ |

- `vt+0x330` は「所有オブジェクトを返す getter」で、`vt+0x334` は対になる設定側スロットと推定される [推定]。
- `0x6210D0` は pop した要素を消費する側の関数で、本体未解析 [未確定]。

### §69.4 逆コンパイル・カバレッジギャップ [確定]

`docs/Oblivion_decompiled.c`（29 MB、commit `f83632f9` で追跡）には以下が**収録されていない**:

- `FUN_0050c390` / `FUN_005e61b0`（**この2件のみ未収録**）

  **【訂正 2026-10-25 (V100/V107)】** 当初記載された 7 件のうち残り 5 件は現在収録済み（デコンパイル再生成後）: `FUN_006135f0` 定義 L379749（refs 212）/ `FUN_00613640` L379782 / `FUN_006210d0` L388963 / `FUN_006162d0` L381902 / `FUN_00616190` L381844。`FUN_0050c390`・`FUN_005e61b0` は定義・参照とも 0 件。

64KB バケット単位の `FUN_` 参照被覆率は部分的なもので、`0x61xxxx` は 1,123 refs、`0x62xxxx` は 378 refs にとどまる。このため当該領域は **capstone による生 PE 手動逆アセンブル**（`va2off` + E8 byte 走査）で代替している。Ghidra MCP は本セッション時点で未接続（`list_instances` が空）。

**次の一手**: Ghidra プロジェクトを起動し、`0x61xxxx` / `0x62xxxx` / `0x50Cxxx` / `0x5E5xxx` 帯を再逆コンパイルして `Oblivion_decompiled.c` を再生成する。※Ghidra 本体は 2026-10-24 に **12.1.4 PUBLIC** が導入済み（`analyzeHeadless` 完走実績あり、§67.6.1 V61 実測参照）。プロジェクトは新規 `D:\Cargo\Ghidra\temp\ghidra_projects\OblivionRe` を使用する。

### §69.5 残課題

1. `+0x40` コンテナ所有クラスの確定（`vt+0x330` の実装関数の特定）
2. flags フィールドの意味（0x00010000 / 0x00010001）
3. `0x446CB0` 呼出元 347 件の分類
4. コンパイラ・ハンドラ系 4 エントリ
5. `field_20` / `field_24` の意味
6. vtable 照合（`vt+0x330` / `vt+0x334` の実装）
7. `[esi+0x59]` カウンタ
8. Opcode 0x100+ のカテゴリ分類
9. 162 expression-getter 関数
10. イベントビット設定箇所
11. 残り 327 command-type ハンドラ（§67 の MISS 480 と同一集合の部分）

**→ 全 11 件解決（2026-10-25, `TODO_re49.md` serial 96–106 = V98〜V108, round_verify ALL OK）**

| # | 成果物 | 要点 |
|---|---|---|
| 1 | `tmp/re/b08_container_owner.md` | 所有 = CombatController（§69.3 を訂正して確定） |
| 2 | `tmp/re/b03_flaga_meaning.md` | `+0x10` byte0 = **参照必須フラグ（IsRefFunc）**、消費者7箇所。構造は V83 済（{flagA, unused, argn} のパック） |
| 3 | `tmp/re/b04_list_push_callers.md` | pop = `0x6135F0`(234)、二分分類 (a)イベント系5/(b)342件・170関数 |
| 4 | `tmp/re/b05_compiler_handlers.md` | `0x4FDE30`=StandardCompile、`0x500130/0x500150`=MessageBoxCompile thunk、idx162=終端フェンス(opid 0x0183) |
| 5 | `tmp/re/b06_field20_24.md` | `+0x20`=CTDA評価169・消費者2箇所、`+0x24`=19件は無消費の静的 Flags |
| 6 | `tmp/re/b07_vtable_index.md` | RTTI 全走査で vtable 1,715本/型1,482 を索引化、53,357 の解消率 54.3%、§23 を全クラスへ拡張 |
| 7 | `tmp/re/b01_counter.md` | **`+0x59` カウンタは存在しない**（`0x504050` の `add` 読みは非整列バイトの誤読）。実体は 8bit フィールド（CombatController 等5クラス） |
| 8 | `tmp/re/b09_opcode_categories.md` | opid≥0x100 の 501 件を 16 カテゴリ全件分類（確定326/推定174/未分類1） |
| 9 | `tmp/re/b10_expression_getters.md` | 162 件の抽出規則確定、型 float37/int30/bool95/ref0 |
| 10 | `tmp/re/b11_event_bit_setters.md` | §59.3 で既に set 側は解決済み。独立再計測で 77/22 件・マスク表14件と一致し、8 件を追加確定 |
| 11 | `tmp/re/b12_command_types.md` | 369 件を役割正規化で 43 クラスタ網羅。b09 との差分は vtable 間接呼出（99件・間接 call 290）が主経路 |

### §69.6 証跡

- `tmp/re/annotate_db.json`（functions 368 / structs 7）
- `tmp/re/svm_495_miss_addrs.md`
- 解析スクリプト: `%TEMP%\opencode\analyze_pop_final.py` / `analyze_container_owner.py` / `analyze_owner5.py` / `analyze_vt330b.py`（セッション作業領域のため非保全）

## §70 opencode 解析ノート v060〜v076 の統合（2026-10-24）

### §70.1 対象と検証状態

`tmp/re/v060`〜`v076` の 12 本（2026-10-24 22:31〜23:54 生成、計約 208 KB）を全文レビューし本節へ統合した。各ノートの自己申告検証は下表のとおり。

| ノート | 主要主題 | 検証 |
|---|---|---|
| v060 | ESM GMST 専用キーと `sSpecialization` | 4/4 PASS |
| v061 | Ghidra headless 再解析とギャップ 362 件 | 実測（§70.3） |
| v062 | V59 残件（`sHandToHandIcon` / class・race description） | 4/4 PASS |
| v063 | GMST map の vtable 帰属 | 4/4 PASS |
| v064 | §7 残件（Water 実行時キー / BlendSettings / GameSettings） | 4/4 PASS |
| v066・v68 | decoder/gate `0x4FAE80` と `0x66C580`、EVMP 516 の否定 | 実測 |
| v067・v74 | Supermemory API の実測制約 | 実測 |
| v069 | Show1stPerson リンク（opcode `0x113`） | 4/4 PASS |
| v072 | `0xB333C4` グローバル状態オブジェクト | 4/4 PASS |
| v075a | displacement 数・FunctionID・tick 関数 | PASS |
| v075b | SetStage 単位・Topic_Resolve | 4/4 PASS |
| v076 | 7 ハブのデータ関係マップ | 7/7 hub |
| v77 | オペコード表の実測（entry verify / id layout / field usage） | 実測（§70.4） |
| v079 | ギャップ 357 VA の吸収仮説検証 | 実測（§70.12） |
| v080・v081 | 薄片 101 件の `+0x18` 照合と正典表生成 | 101/101 一致（§70.12・§70.13） |
| v81b〜v81d | 移植ヘッダ ⟷ 正典表の突合と SCDA マーカー裏取り | 156 件分類 + 9 値裏取り（§70.14） |

以降 `[確定]` はバイナリ証拠あり、`[要再導出]` は現行 doc と矛盾し未決着。v77・v079〜v081 の 5 本は 2026-10-25 に追加レビューした。v81b〜v81d は移植ヘッダとの突合専用の枝番（§70.14）で、opencode 側の V80〜V83 とは別系統。

### §70.2 GMST / GameSettings（V60・V63・V64）[確定]

- ESM GMST グループは **382 レコード = 378 登録済み + 4 未登録**。未登録は `fRegionGenTex*` の 4 件のみ。§63 章の「ESM 専用 5 件」は本値で置換する（§9636 と一致）。
- `sSpecialization` は**登録されている**。文字列 `0xA5E194`、push `0x9F0D55`、thunk `0x9F0D50`、registrar `FUN_00419A70`、map `0xB35574`、registrar テーブル `0xA28860..0xA2D184`（4,682 スロット）の slot 1623。
- GMST map オブジェクトは BSS `0xB35468` の `+0x10C` に埋め込み。実行時 vtable は **`0xA40454`**（`0xA403A8` / `0xA403F0` は構築途上の基底・中間 vtable）。string hash = `FUN_004A80A0`、compare = `0x584D10`、insert = `0x412D30`、lookup = `0x55E000`、`+0x10` は ownership（`ownsKey`）。
- 実行時キー `fAlpha:Water`（`0x49D546`、既定 `0.5`）と `uSurfaceTextureSize:Water`（`0x49DD72`、既定 `128`）は**遅延 1 回登録**。
- BlendSettings は `0xB11A24` の **62 エントリ**（stride 8、float 14 / string 48）、CRT initializer は `0xA29084`。
- GameSettings の最終 vtable は `0xA4049C`。ESM EDID 経路は slot `+0x24 = 0x4A8040` のみを呼ぶ。`0x412E20`（Add）に実行時 caller なし。INI Dump `0x4A8B10` は **caller なし**（V51 の「不明な caller」を否定）。
- V62: `sHandToHandIcon` はキー `0xA3D064` / オブジェクト `0xB33D84`。直接読み `0x478890` / `0x5A6A57` / `0x5A6D55` は HUD 武器アイコン初期化・フォールバック・H2H 比較であり map lookup ではない。8 件の attribute `s*Description` は登録されるが未読。class description（`sCombatDescription` / `sMagicDescription` / `sStealthDescription`）と `sRaceDescription` は BSS オブジェクトから直接読み。テーブルB `0xB12868` index 40〜71 は getter `FUN_00565CC0` のみが読む。13 エントリは静的直接読者が存在しない。

### §70.3 Ghidra headless 再解析（V61）[確定]

§67.6.1 へ反映済み。要点のみ再掲する。

- **Ghidra 12.1.4 PUBLIC**（Java21）を `C:\Users\hiroki.kogarumai\.copilot\chats\2026-10-09\improved-waffle-2dbf7451\ghidra_12.1.4_PUBLIC` に導入。`analyzeHeadless` は 2026-10-24 19:38:29〜19:44:52 に完走（分析353秒、`Import`/`Post-analysis`/`Save`/`Analysis succeeded` の 4 点、ERROR 0 / WARN 11）。
- 対象は `D:\Cargo\Ghidra\temp\OblivionStandalone.exe`（SHA256 `A8F31384…C2B7DC6` = Steam 版 `Oblivion.exe` と一致）。プロジェクトは新規 `D:\Cargo\Ghidra\temp\ghidra_projects\OblivionRe`。
- 関数総数 **21,240**。ギャップ **362 件すべて `NO_FUNCTION`**（defined=0 / contained=0 / containing_name 全行空）。cc バンド別 cc≥4=260 / cc2〜3=59 / cc≤1=43 で全バンド NO_FUNCTION。260 は V5 の cc前置≥4 集合と対称差 0。362 行 = 357 ユニーク VA（重複5: `0x503e10` / `0x503e90` / `0x50d020` / `0x5007d0` / `0x500890`）。
- 「前関数に吸収」機構説は **0/102 で観測されず弱化**（前関数側の新解析での存在照会は未実施のため決定的否定ではない）。
- `docs/Oblivion_decompiled.c` の lowercased `FUN_` 定義は **20,465**（`thunk_FUN_` 87 を含め 20,552、`FUN_` トークン 20,558、定義なし参照のみ 6 件）。差 **+775 / +688** → 追加生成余地はこの規模。
- TODO V23（Ghidra 本体入手）は**クローズ**。ただし導入先がチャット作業領域配下のため、安定パス（`D:\Cargo\Ghidra\` 等）へ移設することを推奨する。

### §70.4 スクリプト opcode 表と dispatcher（V66・V68・V76・V77・V80・V83・V84）[確定]

- 正しい decoder/gate は **`0x4FAE80`**（`0x4FAA80` は境界でない近傍関数）。`0x4FAE80` は 514 命令のスクリプト引数デコーダ・評価器。
- `0x66C580` は `this+0x588` の真偽 setter（要求バイトの反転を格納し、旧値==要求値かを返す）であり linked-list processor ではない。
- **「EVMP 516」は Supermemory の外部ノートにのみ由来し、リポジトリ成果物に裏付けがない。** EXE の実測テーブルサイズは **532**。以後、根拠として扱わない。
- オペコードテーブルは `0xB0AF48`、**532 エントリ × 0x28**、範囲 `[0xB0AF48,0xB10268)`。全 532 件を `pe.get_offset_from_rva()` 経由で直接読み出して確定したレイアウト:

| オフセット | 型 | 意味 | 実測 |
|---|---|---|---|
| `+0x00` | dword ptr | 長名（コンソール/ドキュメント名） | **532/532 が名前文字列**（`GameMode` / `MenuMode` / `MessageBox` / `SetStage` …） |
| `+0x04` | dword ptr | 短名（別名。空文字列は共有 ptr `0xA2F7EC`） | 実別名 **176 件**（`S1ST` 0x113 / `resurrect` 0x108C / `pcb` 0x116B …）、空文字列 **356 件**、0 は 0 件 |
| `+0x08` | dword | **オペコード id** | 532 件すべて相違・狭義単調増加 |
| `+0x0C` | dword ptr | 説明文（ヘルプ） | 非空 **142 件**（【訂正 2026-10-25, V105 再計測】旧記載 132）・空文字列 **389 件**（すべて共有 `0xA2F7EC`）・0 は idx 162 のみ |
| `+0x10` | byte | フラグ A（begin ブロック適法性） | `1` が **272 件**・`0` が 260 件。`FUN_004ff710` L198214 で参照（§(V83) 参照） |
| `+0x11` | byte | 未使用 | **全 532 件 0**。旧「フラグ B = `0x00`/`0x01`/`0x02`」は V83 全数計測で再現せず失効 |
| `+0x12` | word | **引数の個数** | 0→251 / 1→195 / 2→65 / 3→12 / 4→5 / 5→3 / 6→1 |
| `+0x14` | dword ptr | **引数記述子配列 ptr**（`.data` プール `0xB0A11C`〜`0xB0AF3C`、12 B レコード `{name ptr, type 0x00-0x25, optional}` が `+0x12` 個連続） | **281/532**（`+0x12 > 0` と完全一致・例外 0）・94 ユニーク先頭・`.text`/`.rdata` 落ち 0 件 |
| `+0x18` | dword ptr | **実装（ハンドラ）関数** | 527/532・515 ユニーク |
| `+0x1C` | dword ptr | **共有 dispatcher / 実行器** | `0x4FDE30`=528、`0x500130`=2（0x1000・0x114D）、`0x500150`=1（0x1059）、0=1（0x183） |
| `+0x20` | dword ptr | **条件関数（CTDA 対応）** | **169/532**（166 ユニーク） |
| `+0x24` | dword | 小フラグ | `0x100` / `0x1`（19/532） |

- オペコード id は 3 帯域: `0x00-0x1E`（block/イベント 31 件、`0x0000 GameMode` 〜 `0x001E`）/ `0x100-0x183`（コマンド 132 件、`0x0100` 〜 `0x0183`）/ `0x1000-0x1170`（スクリプト関数 369 件、`0x1000` 〜 `0x1170`）。狭義単調増加のため **id → idx は二分探索可**（`op ≤ 0x1E` → idx = op、`0x100-0x183` → idx = op − 0xE1、`op ≥ 0x1000` → idx = op − 0xF5D）。
- 実測逆アセンブル（`0x4FF880`〜`0x4FF9BE`、テーブル基底の即値出現は `.text` 内でこの **1 箇所のみ**）: `lea eax,[ebx+0xb0af48]` → `cmp byte ptr [eax+0x10],0` → `mov edx,[eax+0x14]` → `movzx edx, word ptr [eax+0x12]` → `mov ebx,[eax+0x1c]` → `call ebx`（`0x4FF9B9 ffd3`）。
- 全 532 件の正典表は **`docs/SCRIPT_OPCODE_TABLE.md`**（V81 で生成）。コマンド名 → オペコード id → ハンドラの逆引きが可能になった。
- `FUN_004FDE30` は Hub6。**E8 caller 0** で、テーブルの `+0x1C` dispatcher 項に 528/532 エントリが格納される。gate アドレス `0x4FAE80` は正しい。
- 特殊 entry: idx 162（`0x0183`）の長名は **`ADD NEW CONSOLE COMMANDS BEFORE THIS ONE!!!`** で全フィールド 0 の終端センチネル。`0x1019 UnusedFunction1` / `0x101A UnusedFunction2` / `0x1035 GetScriptVariable` / `0x104F GetQuestVariable` の 5 件は `+0x18`=0（パースのみ・実装なし）。
- 同一ハンドラを共有する別名オペコードが 7 組（例: `0x5007D0` = `ShowSubtitle` 0x0151 / `ShowDialogSubtitles` 0x1164、`0x503E10` = `OnEquip` 0x0004 / `OnActorEquip` 0x001C、`0x50D020` = `AdvancePCSkill` 0x10D4 / `ModPCSkill` 0x110F）。**V5 表の「重複 5 VA」はテーブル誤りではなく実在の別名共有である**（§70.13）。

#### (V83) 表の列の実体 — 全 532 件の raw PE 再計測（`+0x10` のパック構造と `+0x14` = 引数記述子）
- 証跡: `tmp/re/v083_col14_meaning.md`（生成器は `%TEMP%\opencode\v83_col14*.py`、いずれも Git 管理外）。手法は `tmp/re/handover_20261025/scripts/probe_harness.py`（同物が `%TEMP%\opencode\probe_harness.py`。selftest 4/4 PASS）による raw PE 読み取りのみで、Ghidra 非依存・`.data` の VA − `0x401400` 規約に準拠。
- **`+0x10` は単一フィールドではない**。4 バイトのパック: byte0 = フラグ A（272 件が `1`）/ byte1 = **未使用（全 532 件 `0`）** / u16 `+0x12` = 引数個数（`0:251 / 1:195 / 2:65 / 3:12 / 4:5 / 5:3 / 6:1`、総スロット **402**）。u32 として読んだ「nonzero = 408」は byte0 フラグ（272）と argn>0（281）の**和集合**（重複 45）であり、計測値としては正しいが単一フィールドではない。u32 distinct は 11 種のみ（`0x1`×127 / `0x10001`×103 / `0x10000`×92 / `0x20000`×34 … 最大 `0x50001`）で、ポインタ相当（≥ `0x400000`）は 0 件。
- `+0x18`（実装、527/532）と同様に `+0x14` も `.text` へ落ちる値は 0 件（281 件すべて `.data`、値域 `0xB0A11C`〜`0xB0AF30`）。したがって「alternate handler」説は棄却される。
- **`+0x14` が指す先は 12 バイトの記述子レコード** `{ const char* name /* .rdata */; u32 type /* 0x00-0x25 = 38 種 */; u32 optional /* 0 or 1 */ }` で、これが引数個数ぶん連続する（全 281 エントリで `argn * 12` バイト分すべて有効な名前 ptr、検証 0 例外）。記述子プールは表基底直下の `[0xB0A11C, 0xB0AF48)` = 0xE2C バイト。共有が多く、実体レコードは **179 ユニーク**（例: `0xB0A6CC` = `{Integer, 1, 0}` を 42 コマンドが共用 / `0xB0ABAC` = `{Actor (optional), 6, 1}` を OnHit・OnActivate・OnDeath・OnStartCombat 等 12 件が共用 / `0xB0A11C` = `{String, 0, 0}` を MessageBox・Message・EssentialDeathReload 等 13 件が共用）。
- **型コード 38 種の目録**（使用頻度の高い順）: `0x00` String/Filename / `0x01` Integer / `0x02` Float / `0x03`・`0x15` ObjectID / `0x04` ObjectReferenceID / `0x05` Actor Value / `0x06` Actor・Criminal・Victim / `0x07` Spell Item / `0x08` Axis / `0x09` Cell / `0x0A` Animation Group / `0x0B` Magic Item / `0x0C` Sound / `0x0D` Topic / `0x0E` Quest / `0x0F` Race / `0x10` Class / `0x11` Faction / `0x12` Sex / `0x13` Global / `0x14` Furniture / `0x16` Variable Name / `0x17` Stage / `0x18` Map Marker / `0x19` Actor Base / `0x1A` Container / `0x1B` WorldSpace / `0x1C` Crime Type / `0x1D` Package / `0x1E` Combat Style / `0x1F` Magic Effect / `0x20` Birthsign / `0x21` Form Type / `0x22` Weather ID / `0x23` NPC / `0x24` Owner / `0x25` Effect Shader ID。
- `optional` フラグ: 179 レコード中 **52 件が 1**。うち 41 件は名前自体が `(optional)` / `(Optional)` を含む（`Integer (Optional)`×15 / `Float (Optional)`×10 等）。残り 11 件（`ObjectID` / `ObjectReferenceID` / `Emotion` / `EmotionValue` / `String` / `Count` / `Distance` 等）は名前に表記がなくても `1`。
- **消費者（決定的証拠）**: スクリプトコンパイラ `FUN_004ff710`（`0x4FF710`、`docs/Oblivion_decompiled.c` L198134〜198254 の begin ブロック処理）が L198214 で entry の `+0x10` byte0 をテストし、L198215〜198229 で `argdesc = entry+0x14` / `argn = entry+0x12` / `dispatcher = entry+0x1C` を取り出して `(*dispatcher)(argn, argdesc, &argbuf, ctx)` を呼ぶ。すなわち共有 dispatcher **`0x4FDE30`（528/532）が記述子列に従って引数をデコード・検証する**。これは `0x4FF880`〜`0x4FF9BE` の実測逆アセンブル（`lea eax,[ebx+0xb0af48]` → `cmp byte ptr [eax+0x10],0` → `mov edx,[eax+0x14]` → `movzx edx, word ptr [eax+0x12]` → `mov ebx,[eax+0x1c]` → `call ebx`）と同一箇所である。
- 旧 GT「`+0x14` = OnHit / OnActivate の 2 件のみポインタ」の誤りの由来: この 2 件は同一記述子 `0xB0ABAC` を共有しているだけで、著名イベント 2 件のみを標本にした**サンプリングの偶然**である。V76 の entry54 ダンプが `+0x14 = 0xB0A7EC` を「名前ポインタ」と読んだのも誤読で、実際は `{ObjectReferenceID, 4, 0}` の記述子レコード（`PickRefByID` の引数と整合）。

### §70.5 Show1stPerson とグローバル状態 `0xB333C4`（V69・V72）[確定]

- console コマンド名 → `FUN_004FCA70` → **opcode `0x113`** → テーブル `0xB0B718` の `+0x18` → handler **`0x50A050`**。dispatcher は `0x4FDE30`。
- `0x50A050` は `[DAT_00B333C4 の指す先 + 0x588]` に 0/1 を書き、`FUN_00660110` 経由で 1st/3rd 人称ノードの表示を切替える。`FUN_005097A0` 内部ブロック説、`FUN_0066C580` が S1ST setter という説は**否定**。
- `DAT_00B333C4` は **0x804 バイト（2,052 B / 513 dword）のヒープオブジェクトへのポインタ変数**。ctor は `FUN_0066A740`、確保 caller は `FUN_00406360` / `FUN_00464440`、グローバル書込みはバイナリ上 3 箇所のみ。バイトオフセット `+0x116` / `+0x588` / `+0x738` が既知。動的配列域は `+0x200..+0x56C`。decompiled の `DAT[0x162]` はバイト `+0x588` を指す。バイナリ参照 2,663 site / 791 関数。

### §70.6 会話 Topic_Resolve と FunctionID（V75a・V75b）[確定]

- `FUN_0052F010` は `[0x52F010,0x52F330)` の **`Topic_Resolve`**。候補フィルタ、priority stop、deferred candidates、再帰ガード、選択は `rand() % count + 1`。従来の「ラベル不在」「rand 無し」は抽出・逆アセンブル側の誤り。
- `SetStage`（`0x1039`）の件数は**命令数**（SCPT 1,391、SCPT+QUST+INFO = 3,479 / 86,916 = 4.00%、内訳 1,391 + 388 + 1,700）。件数の単位を混同しないこと。
- displacement 数は `+0x284` = **344**、`+0x288` = **126**（stack 38 / 25、memory-indirect 0）。
- `0x6744B0` / `0x67B300` は**関数先頭でない内部アドレス**。実関数は `FUN_00674200`（tick/update）と `FUN_0067B320`（リスト削除）であり OnHit トリガではない。`FUN_00668440` は属性ごとの level-up 再計算（`FUN_0066C3E0` が 3 回呼ぶ）。`FUN_00522760` は無関係な category-6 get/set。
- Android FunctionID `0x9A..0x9F` のハンドラは **6 件**（`0x99` は空）。Phase 68 で「7 番目」としていたものは `StopQuest = 0x7A` である。
- `FUN_0058A0A0` のトークン登録は `_` 前置名 → vector 挿入 `FUN_0042D800`、その他（`&` を含む）→ list 挿入 `FUN_006AA320`。

### §70.7 シェーダ・D3D・INI ハブ（V76）[確定]

| ハブ | 実体 | 根拠 |
|---|---|---|
| H1 | opcode 表 `0xB0AF48` | 532 × 0x28（§70.4） |
| H2 | GMST map `0xB35574` と vtable `0xA40454` | **同一オブジェクト** |
| H3 | シェーダテーブルクラスタ `0xB42EC0` / `0xB42F48` / `0xB43070` | writer `FUN_007B4290`、GPU 検出 `FUN_007B45F0`、teardown `FUN_007B7250` |
| H4 | `0xB42154` | `IDirect3D9*`（`FUN_00761DF0` L606519 = `Direct3DCreate9(0x20)`） |
| H5 | `0xB333C4` | §70.5 |
| H6 | `FUN_004FDE30` | E8 caller 0、`+0x1C` 項へ 528/532 |
| H7 | INI vtables `0xA403A8` / `0xA403F0` | 構築途上の基底・中間 |

cross-link が確認された組み合わせ: `b42f48→b42ec0`、`b43070→b42ec0`、`b42154→b43070`、`b333c4↔b42f48`（10 関数）、`b333c4↔b43070`（`FUN_006A6DE0` で 3/3）、map 実装共有。**否定**された組み合わせ: GMST map ↔ INI chain `0x44DCF0`、GMST map ↔ シェーダ初期化。

### §70.8 矛盾と要再導出（1 件解決 / 1 件未決着）

1. `[解決]` ~~**オペコード表のフィールドオフセット**~~。V76 は `+0x18` / `+0x1C`、現行 doc は `+0x20`（11348 付近・11523・11784、`docs\RE_ANALYSIS_ROADMAP.md` 256）と記述し、一見矛盾していた。§69 残課題 5「`field_20` / `field_24` の意味」と同一論点。
   - **結論: 矛盾ではなく別フィールド。両方が正しい。訂正不要。**
   - 根拠: 正しい VA→ファイルオフセット変換（`pe.get_offset_from_rva()`）で 532 件全数を読了した結果、`+0x18` = 実装（handler、527/532・515 ユニーク）、`+0x1C` = 共有 dispatcher（`0x4FDE30` が 528/532）、`+0x20` = **条件関数ポインタで 169/532**（166 ユニーク、`0x4FA880` / `0x4FAAA6` / `0x4FADBA` 等が `[reg+0x18]` / `[reg+0x1c]` を読む）、`+0x24` = 小フラグ 19/532。
   - **`+0x20` の 169 件は `docs\RE_EXE_REPORT.md` 10020 行の「169 件」と完全一致**した。V76 の「`+0x20` / `+0x24` は sampled entry で 0」は調査した entry が idx 0〜5（`0x0000`〜`0x0005` 帯）に限られ、その帯域は実際に `+0x20`=0 のため生じたサンプリング誤りである。
   - 実測ソース: `tmp/re/v77d_opcode_id_layout.py` / `v77e_field_usage.py` / `v80_gap_opcode_xref.py`、生成表 `docs/SCRIPT_OPCODE_TABLE.md`。
2. **V76 ハーネスの既知バグ 2 件**（解析ツール側。doc の値には未波及と判断）。
   - `rd()` は `.rdata` 終端 `0xB01A00` と `.data` 開始 `0xB02000` の 0x600 ギャップをまたぐ読みでデータ側を 0x600 シフトする。site `0x513E90` の格納先は `0xB0B1D0` ではなく **`0xB0B7D0`**。
   - `dec_index` は `decompiled.c` ヘッダの全関数を含まない（`FUN_00513E90` / `FUN_00514660` 欠落）。
3. `docs\RE_ANALYSIS_ROADMAP.md` 255 行の履歴行に「MGEF 32 コード」の残骸が残る（同 2026-10-23 行で 145 MGEF へ訂正済み）。履歴上の記述のため実害は小さい。
4. 「EVMP 516」はリポジトリ外の記述にのみ由来する（§70.4）。以後は根拠として扱わない。
5. SetStage の単位に関する陳腐化主張は `tmp\re\contradictions_TU_verify_20261024.md:55` にのみ存在し、現行 doc には無い。§70.6 の命令数が正。
6. V63 の vtable 訂正は `tmp/re` 内の V55/V57 文書に対するものであり、現行 doc に該当記述は無い。

### §70.9 Android 移植への実装タスク

1. **GMST ローダのパリティ**: `sSpecialization` の登録・オーバーライド可、`fRegionGenTex*` 4 件は無視、378 キーの ESM オーバーライド意味論を維持。
2. **設定マップのモデル分離**: GMST 文字列キーマップを INI・BlendSettings・GameSettings から分離。`0xA40454` 系（hash `0x4A80A0` / compare `0x584D10`）の挙動を模す。Water 実行時キー `fAlpha:Water=0.5` / `uSurfaceTextureSize:Water=128`、BlendSettings 62 既定値（float 14 / string 48）。
3. **GameSettings / ESM EDID 経路**: `0x4A8040` 相当の EDID lookup を実装。INI Dump は no-op で可。
4. **グローバル状態構造**: `0xB333C4` 相当の 0x804 バイト型付き状態オブジェクト。`+0x116` / `+0x588` / `+0x738` を正規化し、動的配列域 `+0x200..+0x56C` を保持。
5. **Show1stPerson 挙動**: `+0x588` の論理状態と 1st/3rd 人称モデル可視性の切替。汎用 `0x66C580` 経由にしない。
6. **会話選択**: `Topic_Resolve` 相当（候補フィルタ、priority stop、deferred candidates、再帰ガード、`rand()%count+1`）。
7. **オペコード表のオフセット監査**: 済（§70.8-1 で `[解決]`）。`script_opcodes.h` 側は `+0x18` = handler / `+0x1C` = dispatcher / `+0x20` = 条件関数として実装してよい。正典表は `docs/SCRIPT_OPCODE_TABLE.md`。
8. **欠落 SCDA ハンドラ 362 件**: 済（§70.12）。ギャップ 362 行は欠落ハンドラではなく Ghidra のラベル境界未検出であり、細片 101 件すべてがオペコード表 `+0x18` の実在ハンドラであることを V80 で確認。実装は `docs/SCRIPT_OPCODE_TABLE.md` のテーブル駆動で行う。
9. **シェーダ / D3D capability 関係**: `B42154 → B43070 → B42EC0` の明示的マッピングと teardown / refcount 挙動を再現。
10. **SetStage 国勢調査**: ツール・ドキュメントでは命令頻度（3,479）として扱う。
11. **トークン登録**: `_` 前置は vector 挿入、その他は linked-list 挿入。

### §70.10 未解決疑問点（主要）

attribute `s*Description` 8 件が ESM で置換されるか / `FUN_00478780` のオブジェクト型 / AV コード名テーブル `0xB0A1A8` の消費者 / `0x66C580` の caller 数 21 vs 22 / `+0x588` の全意味 / `0xB333C4` が指す 0x804 オブジェクトの型 / 動的配列 `+0x200..+0x56C` の充填者 / decompiled L324692 の欠落 SSA store / バイナリのみの 195 関数 / アロケータ `0x401F00` の正体 / console resolver から `+0x18` handler までの完全 dispatch 経路（`0x4FF9B9` の初期化経路が `+0x18` を読むか `+0x1C` dispatcher 内か）/ 補助配列 `+0x14`（引数記述子・281 件）と `+0x0C`（説明文・531 件）の役割 / フラグ `+0x10`・`+0x11` の意味 / `FUN_00674200` が tick するサブシステム / `Topic_Resolve` の候補ビット意味（`cand+0x25` bit1・bit5、`this+8` bit5）/ `0x446CB0`・`0x46CB60`・`FUN_0047DF80` の型と意味 / `DAT_00B36510` の所有経路 / `FUN_00498340` の `B43070=0/1` の意味 / COM 系シングルトン `0xB43104` / `0xB43108` / `0xB4310C` / `0xB43110` / `0xB42754` の正体 / GMST map の teardown 順序 / `FUN_007B4010` の埋め込みマップ内容 / `PickRefByID` が GMST map を 2 回参照する理由 / §70.8-2 のハーネス修正 / Supermemory の「EVMP 516」の外部検証。

### §70.11 証跡

- 一次資料: `tmp/re/v060_esm_only_keys.md` / `v061_headless_relabel.md` / `v062_v59_residuals.md` / `v063_settings_vtable_attribution.md` / `v064_section7_remaining.md` / `v066_v68_findings.md` / `v067_v74_memory_api_findings.md` / `v069_show1stperson_link.md` / `v072_global_b333c4_map.md` / `v075a_findings.md` / `v075b_findings.md` / `v076_data_relationship_map.md` / `v77b_opcode_entry_verify.txt` / `v77d_opcode_id_layout.txt` / `v77e_field_usage.txt` / `v079_absorbed_tracking.md` / `v80_gap_opcode_xref.txt`（すべて `tmp/` のため Git 管理外）
- 生成物: `docs/SCRIPT_OPCODE_TABLE.md`（532 エントリ・597 行。生成器は `tmp/re/v81_gen_opcode_table.py`）
- V61 生データ: `%TEMP%\opencode\gap_scan.csv`（セッション作業領域のため非保全）
- 関連既存節: §67.6.1（V61 実測を反映済み）、§69.4（次の一手）

### §70.12 V79 吸収仮説の検証（V79・V80）

**背景**: V61/V70 で「362 行のギャップ = 357 ユニーク VA」が `NO_FUNCTION` / 強制 createFunction 対象として残った。このギャップが既存関数へ吸収された偽の断片（`absorbed_suspect`）かどうかを V79 が検証した。

**仮説と判定（V79）**

- 対象 362 行 / 357 ユニーク VA。分類規則（サイズ閾値 L≈120 / ≈200 字 + exec 文補正、優先順 1〜8）で 3 分類:
  - class1（full-body / small-with-cf / straightline）= **256 件（71.7%）**、L の min/med/max = 165 / 574 / 4222
  - class2（tiny / call+return forwarder / skeleton-dup-thin / residual-thin）= **98 件（27.5%）**、内訳は forwarder 73 / tiny 22 / residual-thin 3
  - class3（trivial-garbage）= **3 件（0.8%）**
- クロス表（呼出し回数 cc と class の関係）: cc≥2（314 件）→ class1 223 / class2 89 / class3 2。cc<2（43 件）→ class1 33 / class2 9 / class3 1。**χ² = 0.611、p ≈ 0.43 → 有意な相関なし**。
- 本文の完全一致（`exact_dup`）は **0 組**。骨格重複は 13 組 / 115 件（最大 47 件族、全て class2、呼出先 helper は一件ずつ別）。
- **判定: `absorbed_suspect` 仮説は不成立**。319 件の薄片指標は「吸収の証拠」ではなく、cc 前置は Ghidra のラベル境界検出可否のシグナルにすぎない。
- 別の事実: class2 + class3 の 101 件は全て `0x00500770`–`0x0050D8C0` に集中する。

**V80 による裏取り（本節の決着）**

薄片 101 件をオペコード表 `0xB0AF48` のフィールドと機械照合した（`tmp/re/v80_gap_opcode_xref.py`）。

- **101 / 101 が `+0x18`（実装ハンドラ）に一致**（`+0x1C` = 0 / `+0x20` = 0）。薄片は孤立断片でもデータ誤解釈でもなく、**実在のオペコードハンドラ**である。
- class3 の 3 件の正体: `0x00500820` = op `0x0152 ShowRenderPasses`、`0x00501A60` = op `0x011A ToggleGrassUpdate`、`0x005087A0` = op `0x0124 ToggleShadowVolumes`（いずれもコンソールのトグルコマンド）。V79 §6-2 を決着。
- V5 表の重複 5 VA の正体: **テーブル誤りではなく別名オペコードがハンドラを共有している**。`0x005007D0` = `ShowSubtitle`(0x0151) / `ShowDialogSubtitles`(0x1164)、`0x00500890` = `OutputMemContexts`(0x0155) / `ResetMemContexts`(0x0169)、`0x00503E10` = `OnEquip`(0x0004) / `OnActorEquip`(0x001C)、`0x00503E90` = `OnUnequip`(0x0005) / `OnActorUnequip`(0x001D)、`0x0050D020` = `AdvancePCSkill`(0x10D4) / `ModPCSkill`(0x110F)。V79 §6-6 を決着。
- 帯域 `0x500770`–`0x50D8C0`（約 0xD150 バイト）に全 532 オペコードのうち **445 ハンドラ（distinct 439） = 84%** が集中する。薄片の集中帯はこの「オペコードハンドラ領域」と同一。V79 §6-4 を定量確定。
- 表中で `+0x00`（長名）を持つ entry は **532 / 532**。名前の無いハンドラは存在しない。

**V79 が提示した V5 表への反映案（5 件・未適用）**

1. `absorbed_suspect` の分類命名を事実記述へ改称する。
2. `absorbed_suspect` 欄へ V79 の判定結果を追記する。
3. V5 §3.1 表に `class` 列を追加する。
4. §6.1 の P3 追跡へ「cc<2 の 76.7% が class1」を追記する。
5. class3 の 3 件へ注記（`ShowRenderPasses` / `ToggleGrassUpdate` / `ToggleShadowVolumes`）を付す。

**V79 の残課題（8 項目）**

1. ギャップ外の 21,240 関数との本文・骨格重複照合。
2. class3 3 件のバイナリ確認 — **済（本節 V80）**。
3. 境界判例（residual-thin 3 件 + L≥200 の class2 6 件 = `0x005022D0`・`0x00502370`・`0x00502390`・`0x005023B0`・`0x00504010`・`0x0050BAA0`）。とくに `0x005022D0`（`GameMode`）は L=207 でも実質 3 文であり、**サイズ閾値単独では誤判定する**。
4. フォワーダ族の呼出先マップ（`0x4F4xxx` / `0x4F6xxx` 系）。
5. cc 前置値の出典（`probe_harness.rd()` の −0x600 シフトの既知バグに注意）。
6. V5 表の重複 5 件の原因 — **済（本節 V80 = 別名オペコードのハンドラ共有）**。
7. サイズ指標の微差（`decomp_chars` と本文長 L）。
8. （スコープ外）`gap_kind = absorbed_suspect`（102 件 = cc≤3）との呼称衝突。

代表例: `0x00504050`（`OnHit` = op `0x0008`）は `FUN_004FAE80` を呼ぶゲート（§70.3 の `0x4FAE80` と同一）。`0x00506E90` は `"Clearing Facegen Model Data"` を出力するコンソールコマンド。

### §70.13 スクリプトオペコード表（正典・V81）

`0xB0AF48` の 532 エントリを実測して `docs/SCRIPT_OPCODE_TABLE.md` を生成した。レイアウトは §70.4 の 12 フィールド表が正。

- 内訳: ハンドラ 515 ユニーク / 条件関数 169 / 実装なし 5 件 / 別名共有 7 組。
- **id → idx**: `op ≤ 0x1E` → idx = op、`0x100-0x183` → idx = op − 0xE1、`op ≥ 0x1000` → idx = op − 0xF5D（狭義単調増加のため二分探索可）。
- 例外 dispatcher: `0x1000`・`0x114D` が `0x500130`、`0x1059` が `0x500150`（残り 528 は `0x4FDE30`）。
- 終端 entry: idx 162 `0x0183` の長名は `ADD NEW CONSOLE COMMANDS BEFORE THIS ONE!!!`（全フィールド 0 のセンチネル）。
- 実装なし 5 件: `0x0183`（センチネル）/ `0x1019 UnusedFunction1` / `0x101A UnusedFunction2` / `0x1035 GetScriptVariable` / `0x104F GetQuestVariable`。
- 逆引き（コマンド名 → opcode → ハンドラ）が可能なため、Phase 68 のスクリプト関数実装は本表を直接リソースにできる。

#### (V84) 引数コンパイラ `0x4FDE30` の型分岐 — 38 型コード → 2 ファミリ → 9 経路 [確定]

- 証跡: `tmp/re/v84a_argtype_parity.py`（PE 直読み + capstone）/ `tmp/re/v84a_run2.txt` / `tmp/re/v84b_switch.txt`。Ghidra は**未接続**（`list_instances` が空）で、REA の `analyze_function` は本 PE でタイムアウトするため、`capstone` による直接逆アセンブルで計測した。
- `+0x1C` の共有 dispatcher `0x4FDE30` は 528/532 エントリに格納され、そのエラー文字列が `ScriptCompiler::StandardCompile` を名乗る。したがって同関数は **`StandardCompile` の引数コンパイラ**（記述子の型コードをコンパイル時の形式へ落とす役）である。
- 記述子プールの再走査（V84a）: 名前非空を必須条件にすると候補 **192 / 消費 179 / 未消費 13 / グリッド外 0**（V83 の「179 消費」と一致）。未消費 13 のうち `int` / `scn` / `ref` の 3 件は型情報テーブル等の拾い上げによる**偽陽性寄り**で、残り 10 件（`Integer (Optional)` / `Actor` / `Topic` / `Sound` / `ObjectReferenceID` / `Float`×4 / `Form Type (OPTIONAL)`）は**予備枠**。
- **スイッチ前文**（`0x4FDF7C`〜`0x4FDFA0`、実測）: `mov cl,[esp+0x22c]` / `mov eax,[ebp]`（記述子の型コード）/ `cmp byte ptr [eax*8 + 0xB0A54D],0` / `je 0x4FE88B`（alt ファミリ）/ `add eax,-3` / `cmp eax,0x22` / `ja 0x4FED7E` / `jmp dword ptr [eax*4 + 0x4FEEAC]`。
- **型情報テーブル `0xB0A548`**（8 B × 38、記述子プール `[0xB0A11C,0xB0AF48)` の内側）: `{ u32 type_code; u8 fieldA; u8 fieldB; u8 pad2 }`。`fieldB` が**ファミリセレクタ**（`1` = main 27 型 / `0` = alt 11 型）。`fieldA==1` は **3 型のみ**（`0x01` Integer / `0x02` Float / `0x17` Stage）。すなわち記述子プールは**均質な 12 B 配列ではなく**、12 B 記述子 + 8 B 型情報テーブル等の混在領域である（V84a の偽陽性の主因）。
- main テーブル `0x4FEEAC` は **35 エントリ**（index = type − 3、型 `0x03`〜`0x25`）。`0x4FEEAC + 35*4 = 0x4FEF38` で alt テーブルと**アドレスが連続**するため、テーブル長は `cmp eax,0x22` の上限から決める。35 スロット中 **8 スロットが `0x4FED7E`**（main に来てはいけない型のトラップ）で、その 8 型は `fieldB==0` の範囲内 8 型と**完全一致** → **38 = 3（type<3）+ 27（main）+ 8（範囲内 alt）**。
- alt 経路 `0x4FE88B`: `cmp eax,0x21` / `ja 0x4FEE86` / `movzx eax,byte ptr [eax + 0x4FEF5C]`（**38 B のバイト分配テーブル**）/ `jmp dword ptr [eax*4 + 0x4FEF38]`（有効 9 エントリ）。
- **main 27 型は一様**。27 ハンドラすべてが記述子を直接書かず、`call 0x9832E6`（フォーム検索）と `call 0x4FCE30`（`Unknown variable '%s' for parameter %s.`）へ委譲する。すなわち main ファミリのコンパイル結果は**型に依らず同一形式**（フォーム参照）。型固有の情報はエラー文のみ: `Invalid inventory object`(`0x03`) / `Invalid container reference`(`0x04`) / `Invalid spell item`(`0x07`) / `Invalid interior cell`(`0x09`) / `Invalid magic item`(`0x0B`) / `Invalid sound`(`0x0C`) / `Invalid topic`(`0x0D`) / `Invalid info`(`0x0E`) / `Invalid race`(`0x0F`) / `Invalid class`(`0x10`) / `Invalid faction`(`0x11`) / `Invalid global`(`0x13`) / `Invalid furniture object`(`0x14`) / `Invalid object`(`0x15`) / `Invalid actor base`(`0x19`) / `Invalid worldspace`(`0x1B`) / `Invalid package`(`0x1D`) / `Invalid combat style`(`0x1E`) / `Invalid effect setting`(`0x1F`) / `Invalid birthsign`(`0x20`) / `Invalid weather`(`0x22`) / `Invalid NPC`(`0x23`) / `Invalid owner`(`0x24`) / `Invalid actor value`(`0x25`)。
- `0x04` / `0x06` / `0x18` / `0x1A` の 4 型は同一ハンドラ `0x4FDFFF` を共有（ObjectReferenceID / Actor / Map Marker / Container で共通のフォーム検証）。`0x03` は `0x4FDFA7`。

| # | 型コード | 引数型名 | alt ハンドラ | 実測したコンパイル結果 |
|---|---|---|---|---|
| 0 | `0x00` `0x25` | String / Filename, Effect Shader ID | `0x4FE8A2` | `mov word ptr [ecx+esi+0x20C],di` → `add [esi+0x40C],2` → `call 0x9812C0`（**文字列 → u16 インデックス**） |
| 1 | `0x01` `0x02` `0x17` | Integer, Float, Stage | `0x4FE8DE` | `cmp cl,0x47` / `mov byte ptr [esi+ecx+0x20C],0x47`（**リテラル型タグ付きのインライン数値**。`0x47`='G'） |
| 2 | `0x05` | Actor Value | `0x4FEA21` | `mov eax,[edi*4+0xB0A1A8]` → `call 0x98262D`（**列挙テーブル参照**） |
| 3 | `0x08` | Axis | `0x4FEABF` | `call 0x98664D` → `cmp al,0x58('X')` / `0x59('Y')` → `call 0x98262D`（**軸文字 X/Y/Z**） |
| 4 | `0x0A` | Animation Group | `0x4FEB55` | `mov edi,0xB102E0` → `call 0x98262D`（列挙テーブル参照） |
| 5 | `0x12` | Sex | `0x4FEAF6` | `mov edx,[0xB10BC4]` → `call 0x98262D`（列挙テーブル参照） |
| 6 | `0x1C` | Crime Type | `0x4FEA81` | `call 0x47D550` → `call 0x983468` |
| 7 | `0x21` | Form Type | `0x4FEBC8` | `mov edx,[edi*4+0xB081D0]` → `call 0x98262D`（列挙テーブル参照） |
| 8 | `0x16` | Variable Name | `0x4FEE86` | **未実装**: `Param type '%d' unimplemented in ScriptCompiler::StandardCompile.` |

- `0x4FEF5C` の範囲外値（`184` → 型 `0x24`、`204` → 型 `0x22`/`0x23`）も存在するが、これらは `fieldB==1` のため alt 経路には到達しない。
- **38 型 ↔ 移植側 `NativeTokenKind` 9 種**（`app/src/main/cpp/script/native_scda_decoder.h`）: alt 9 経路の**数**が移植側 9 種と一致し、idx 1 が書く `0x47`='G' は移植側 `isVariableTypeChar`（`f/s/r/l/G`）に含まれる。写像は **main 27 型（フォーム参照系）→ 同一形式 / `0x01` `0x02` `0x17` → `Integer`・`Double` / `0x00` `0x25` → `String` / `0x08` → `Axis` / `0x16` → バニラ実装なし**。移植側 `Variable` は `f/s/r/l/G` の型文字 + u16 という**別文法**（宣言済み変数の参照）で成立しており、コンパイラの "Variable Name" 引数型とは別物である。`+0x20C` に書かれる幅・先頭文字の**全量**は呼出し先（`0x9812C0` 等）に委譲される部分があり、多対一の詳細は [推定]。


### §70.14 移植ヘッダ ⟷ 正典オペコード表の突合（`v081-opcode-table-integrate`）

対象: `app/src/main/cpp/script/script_opcodes.h`（13,241 B / 371 行、3 enum）。
手段: **名前ベース突合**。ヘッダ 171〜172 行が「FunctionID は合成 VM コール ID。native SCDA 値から remap してはならない」と明記しているため数値突合は不可。
証跡: `tmp/re/v81b_h_to_table_xref.py` / `tmp/re/v81c_h_to_table_map.py`（成果物 TSV は `tmp/re/v81c_h_to_table_map.map.tsv`）/ `tmp/re/v81d_scda_marker_evidence.py`。

#### (1) `Opcode`（87〜143 行、0x0000〜0x1000）= 突合対象外 [確定]
VM 固有のスタック/コール符号化（STOP 0x0000 / ADD 0x0001 / … / CALL 0x1000）。EXE のオペコード表とは**別空間**であり、対応を取る必要はない。

#### (2) `NativeScdaOpcode`（153〜166 行・9 値）= 全 9 値が実測で裏付けられる [確定]
- 正典表と同名で一致（6 値）: `Activate 0x100D` / `SetActorValue 0x100F`（正典の短名は `SetAV`）/ `PlayGroup 0x1013` / `Cast 0x101E` / `SetStage 0x1039` / `MoveTo 0x109E`（正典の長名は `MoveToMarker`、短名 `MoveTo`）。
- `Stop 0x0011` / `Marker 0x001C` / `Prologue 0x001D` は正典表に同名 entry が無いが、**SCDA 国勢調査で裏付けが取れた**。当初「名前不一致」に見えたのは**空間の混同**だった。【訂正 2026-10-30（連託・人間承認済み・セッションA適用）】旧「12 値」は誤記で実体は **9 値**（同名6 = Activate/SetActorValue/PlayGroup/Cast/SetStage/MoveTo + Stop 0x0011/Marker 0x001C/Prologue 0x001D 3）。根拠: `script_opcodes.h` L153-166 の enum 9 値（本セッションで自前再確認）・git 全リビジョン（8e63f592→…→89f399bf）で 9 値維持・`tmp/re/v81b_h_to_table_xref.txt` A)節 9 行。連託元の事前状態は `RE_EXE_REPORT.md.bak18` に保存済み。

| ヘッダ値 | SCDA での役割 | 出現数 | 根拠 |
|---|---|---|---|
| `Stop = 0x0011` | ブロック終端（STOP / end） | 4,344 | `0x0010` Begin と**完全同数**（1 ブロック = Begin 1 + End 1） |
| `Marker = 0x001C` | 参照スロット接頭辞（固定 4 B `[u16 op][u16 refSlot]`、refSlot は 1-based） | 5,647 | 直後は参照省略系（`Enable 0x1021`=520 / `Activate 0x100D`=519 / `RemoveSpell 0x101D`=361 …）。§57.5 R6・§59.3 R6 と一致 |
| `Prologue = 0x001D` | スクリプト先頭のプロローグ（SCPT のみ出現） | 2,393 | **スクリプト数と同数**、全サンプルで `+0000` 位置 |

国勢調査は 2,393 スクリプト / 65,628 命令 / 807,893 B の全数走査（§59.3 R7、証跡 `tmp/re/s59_svm_r7_bytecode.txt`）。

- **正典表の 0x0000〜0x001E 行はブロック型 ID**（`0x0010 Begin` の第 1 引数）であり、同名 opcode ではない。§57.4 の注記が正。したがって正典表の `0x0011 ScriptEffectStart` / `0x001C OnActorEquip` / `0x001D OnActorUnequip` とヘッダの Stop / Marker / Prologue は**衝突ではなく別用途**である。[確定]
- ブロック型 ID の国勢調査（2,393 スクリプト）: GameMode 0x00=1332 / MenuMode 0x01=42 / OnActivate 0x02=891 / OnAdd 0x03=102 / OnEquip 0x04=41 / OnUnequip 0x05=23 / OnDrop 0x06=8 / OnHit 0x08=82 / OnHitWith 0x09=31 / OnDeath 0x0A=441 / OnAlarm 0x0D=32 / OnPackageStart 0x0F=61 / OnPackageDone 0x10=307 / ScriptEffectStart 0x11=84 / ScriptEffectFinish 0x12=57 / ScriptEffectUpdate 0x13=35 / OnPackageChange 0x14=89 / OnLoad 0x15=208 / OnMagicEffectHit 0x16=44 / OnSell 0x17=2 / OnTrigger 0x18=151 / OnStartCombat 0x19=29 / OnTriggerActor 0x1A=31 / OnTriggerMob 0x1B=5 / OnActorEquip 0x1C=1 / OnReset 0x1E=215。**0x1D（OnActorUnequip）はブロック型としてバニラで 0 回**。
- 制御 opcode の対応（`tmp/re/s69_scda_a.md` §2・[確定]）: Begin 0x0010 / End 0x0011 / Set 0x0015 / If 0x0016 / Else 0x0017 / ElseIf 0x0018 / EndIf 0x0019 / 0x001A・0x001B 未使用 / SetCallRef 0x001C / Prologue 0x001D / Return 0x001E。
- **帰結: ヘッダの修正は不要。** 代わりに正典表（`.md`）側で「0x0000〜0x001E はブロック型 ID」を明示する必要がある（`docs/SCRIPT_OPCODE_TABLE.md` に `### 0x0000〜0x001E 帯の注意（ブロック型 ID）` 節として追記済み）。[済]

#### (3) `FunctionID`（173〜347 行・156 件）= 正典表との名前対応
正規化（英数小文字化）後の分類: **EXACT 85 / CAND 32 / ABSENT 39 of 156**。正典 532 件のうち **448 件はヘッダから未参照**。
成果物 `tmp/re/v81c_h_to_table_map.map.tsv`（`functionid` / `fid` / `status` / `canonical` の 156 行、Git 管理外）は **Phase 68 の FunctionID → native opcode 対応表の下地**。

ヘッダのコメント中の native 名ヒントは **7 / 7 件すべて正典と一致**（`0x115D SetSceneIsComplex` / `0x105E EvaluatePackage` / `0x1026 PlaySound` / `0x1076 ModCrimeGold` / `0x1075 SetCrimeGold` / `0x108B KillActor` / `0x108C ResurrectActor`）。

EXACT 以外の主な対応（原典に実在・突合済み）:

| ヘッダ名 | fid | 原典 opcode | 原典 長名 |
|---|---|---|---|
| `IsUnconscious` | 0x0047 | 0x10F2 | `GetUnconscious` |
| `IsAlerted` | 0x004A | 0x105B | `GetIsAlerted` |
| `IsCreature` | 0x004C | 0x1040 | `GetIsCreature` |
| `GetSex` / `GetRace` / `GetClass` | 0x0032〜34 | 0x1046 / 0x1045 / 0x1044 | `GetIsSex` / `GetIsRace` / `GetIsClass` |
| `IsInFaction` | 0x0037 | 0x1047 | `GetInFaction` |
| `IsDetected` | 0x0060 | 0x102D | `GetDetected` |
| `GetFame` / `GetInfamy` | 0x0057〜58 | 0x10F9 / 0x10FB | `GetPCFame` / `GetPCInfamy` |
| `GetPosX/Y/Z` | 0x0088〜8A | 0x1006 | `GetPos` |
| `SetPosX/Y/Z` | 0x008B〜8D | 0x1007 | `SetPos` |
| `Evp` | 0x009A | 0x105E | `evp`（小文字） |
| `SetSceneIsComplex` | 0x0098 | 0x115D | `SetSceneIsComplex` |

ABSENT 39 件の切り分け（当初の暫定記載。→ **(4) 節で確定**。正典表のトークン検索で `0xNNNN` 以外の出現が 0）:
- **バニラ原典にトークンが存在しない** = ヘッダ独自名または概念名: `IsHumanoid` / `GetPCLevel` / `GetPCCell` / `GetRegion` / `GetRelationship` / `SetRelationship` / `IsInjured` / `GetEnteringLocation` / `IsInExterior` / `GetSpell` / `GetSpellCount` / `GetNthSpell` / `IsImmobile` / `SetImmobile` / `IsInvulnerable` / `SetInvulnerable` / `IsPlayerTeammate` / `GetPlayerSkill` / `GetPCCount` / `GetPCLocation` / `SetObjectiveCompleted` / `GetObjectiveCompleted` / `IsQuestStageDone` / `GetQuestCompleted` ほか（`Humanoid` / `Region` / `Relationship` / `Injured` / `Immobile` / `Invulnerable` / `Teammate` / `PlayerSkill` / `PCCount` / `PCLocation` / `ObjectiveCompleted` / `QuestCompleted` は正典表に 0 件）。
- 原典の近縁コマンドは存在する（`GetQuestCompleted` → `0x1038 GetQuestRunning` は別概念 / `SetObjectiveCompleted` → `0x0176 caqs` はデバッグ一括完了）。→ **(4) 節で確定**: 登録名の有無にかかわらず表示名のみの差異で、機能的影響はない。

#### (4) ABSENT 39 件の帰属確定（`v82-absent-fid-classify`）
3 系統の一次証拠で確定した。証跡: `tmp/re/v82_absent_fid_classify.txt` / `tmp/re/v82b_absent_boundary.txt` / `tmp/re/v82c_absent_related_names.txt`（生成器は同名 `.py`。いずれも Git 管理外）。

##### (4-1) 証拠 1: EXE に登録名として存在しない
- 正典表の登録長名 532 件は EXE 内に ASCII 文字列として実在する。EXACT 85 件のうち 83 件（98%）が EXE 内に文字列を持つ（CAND 8/32 = 25%、ABSENT 5/39 = 13%）。出現ファイルオフセット範囲は `0x62EC2C .. 0x714CED`（532 箇所、1 名 1 箇所）。UTF-16LE は全 0 件 — EXE の識別名は ASCII のみ。
- ABSENT 39 件を単語境界つきで検索すると REGISTERED は実質 0 件。ヒットした 5 件はすべて部分文字列アーティファクト（`IsCreature`⊂`GetIsCreature` / `IsGhost`⊂`GetIsGhost` / `IsAlerted`⊂`GetIsAlerted` / `Random`⊂`GetRandomPercent` と説明文 / `GetValue` は表の名前領域外 `0x6A3B97`・`0x70000D`）。正典表に `IsCreature` 等の登録名は存在しない。
- 陽性対照: `GetPCFame` / `GetPCInfamy` / `SetStage` / `GetStage` / `GetClass` はヒット、`GetFame` / `GetSex` / `IsHumanoid` / `SetHealth` / `IsLocked` / `GetOwner` / `HasSpell` / `IsDetected` / `IsInFaction` / `GetRelationship` / `IsInjured` は非ヒット。
- 手法上の注意: 単純な `data.count(name)` は部分文字列を数えるため偽陽性になる。単語境界判定が必須。

##### (4-2) 証拠 2: 正典表 532 件の登録長名と完全一致が 0 件
- ALT_EXACT 0 / ALT_STEM 6 / HAS_CAND 13 / STR_ONLY 0 / ABSENT_ALL 20（`tmp/re/v82_absent_fid_classify.txt`）。
- すなわち ABSENT 39 件は「同名の別帯域実装」ではない。

##### (4-3) 証拠 3: 移植コードでは表示名 switch のみ
- 移植側 1,652 ファイルの全数走査で ABSENT 39 件は 39 件すべて利用されているが、出現箇所は `app/src/main/cpp/script/script_disasm.cpp`（約 300〜410 行）と `app/src/main/cpp/script/script_functions.cpp`（約 155〜254 行）の 2 ファイルのみで、いずれも `switch (FunctionID) { case FunctionID::IsLocked: return "IsLocked"; ... }` 形式のディスアセンブラ表示名表（2 箇所に重複）。`GetValue` は 130 箇所あるが大半は無関係な C++ メソッド名。
- **fid 値の解決・dispatch・条件評価には一切関与しない**（dispatch は数値 `FunctionID` で行われる）。したがって機能的影響はない。
- `FunctionID` は `script_opcodes.h` 171〜172 行が明記するとおり合成 VM コール ID であり、native SCDA 値からの remap は禁止。表示名の不一致は是正不要。

##### (4-4) 正典表との関係分類（`v82c`）
単語境界つき検索 + 登録長名の真部分文字列 + 接頭辞を剥がした語幹一致の 3 条件で分類（`tmp/re/v82b_absent_boundary.txt` / `tmp/re/v82c_absent_related_names.txt`）。

| 分類 | 件数 | 意味 |
|---|---|---|
| EXACT_TABLE | 0 | 登録長名と完全一致 |
| SUBSTR_TABLE | 4 | 登録長名の真部分文字列（`Random`⊂`GetRandomPercent` / `IsGhost`⊂`GetIsGhost` / `IsAlerted`⊂`GetIsAlerted` / `IsCreature`⊂`GetIsCreature`） |
| RELATED | 18 | 接頭辞を剥がした語幹が登録長名に含まれる（登録名と異なる同一機能名の候補） |
| UNRELATED | 17 | 正典表に一切関係する登録名がない |

RELATED 18 件の確度は一様ではない。
- 高（登録名が機能的に同一）: `IsLocked`→`GetLocked 0x1005` / `IsDead`→`GetDead 0x102E` / `GetSex`→`GetIsSex 0x1046` / `GetRace`→`GetIsRace 0x1045` / `IsInFaction`→`GetInFaction 0x1047` / `IsUnconscious`→`GetUnconscious 0x10F2` / `IsDetected`→`GetDetected 0x102D` / `GetFame`→`GetPCFame 0x10F9` / `GetPCLevel`→`GetLevel 0x1050` / `GetOwner`→`IsOwner 0x1116` / `IsOpen`→`GetOpenState 0x109D`。
- 中（近縁だが同一と断定しない）: `SetHealth`→`ResetHealth 0x1150`（実装は `0x100F SetActorValue` 経由が本命の可能性）/ `GetValue`→`GetActorValue 0x100E` 系 / `GetSpell`・`GetNthSpell`→`AddSpell 0x101C`・`RemoveSpell 0x101D` 系（取得系の登録名なし）。
- 低（キーワード一致のみ・アーティファクト）: `GetRace` の `BeginTrace 0x0173` 一致（`race`⊂`Trace`）/ `GetPCCell`→`CenterOnCell` 系（`cell` 一致）/ `GetPCCount`→`GetItemCount 0x102F` / `HasSpell`→spell 系。
- UNRELATED 17 件: `GetWeight` / `IsHumanoid` / `GetRegion` / `GetRelationship` / `SetRelationship` / `IsInjured` / `GetEnteringLocation` / `IsInExterior` / `GetSpellCount` / `IsImmobile` / `SetImmobile` / `IsInvulnerable` / `GetPCLocation` / `IsPCLocation` / `SetObjectiveCompleted` / `GetObjectiveCompleted` / `IsQuestStageDone`。正典表 532 件を `Objective` / `Immobile` / `Invulnerable` / `Weight` / `Relationship` / `Region` / `Location` / `Humanoid` / `Injured` / `Exterior` で検索しても 0 件（`Quest` は表示系コマンド `ShowQuestVars 0x0102` 等のみ、`Open` は `GetOpenState` 系のみ、`Spell` は `AddSpell` / `RemoveSpell` / `IsSpellTarget` 系のみ）。

##### (4-5) 結論
- ABSENT 39 件は「バニラ原典のオペコード表に名前が登録されていないスクリプト関数名」である。由来は OBSE / CS wiki 系の mod 関数名（`GetSpellCount` / `GetNthSpell` / `SetObjectiveCompleted` / `IsInvulnerable` 等はバニラ未登録）と、移植側の表示名（`GetWeight` / `IsHumanoid` 等）に分かれる。
- いずれも表示専用のラベルであり、`script_disasm.cpp` と `script_functions.cpp` の 2 箇所の文字列にしか現れない。fid・dispatch・条件評価に影響しないため機能的欠陥ではない。
- **是正不要**。`FunctionID` は合成 VM コール ID であり、正典表の名前へ remap することは禁止されている。
- 残る区別（UNRELATED 17 件が「バニラ未登録」か「移植側の独自拡張」か）は Phase 68 で FunctionID → 実装セマンティクスを確定する際に併せて決める。

残務（Phase 68 の dispatch 結線前）:
1. 済: ABSENT 39 件の帰属を確定（2026-10-25。→ (4) 節）。表示名のみの差異であり、機能的影響はない。
2. 済: `docs/SCRIPT_OPCODE_TABLE.md` の 0x0000〜0x001E 行へ「ブロック型 ID」注記を追加（2026-10-25。`### 0x0000〜0x001E 帯の注意（ブロック型 ID）` 節。掲載値は `tmp/re/s59_svm_r7_bytecode.txt` と一致確認済み）。
3. `tmp/re/v81c_h_to_table_map.map.tsv` を Android 側の対応表（テスト資産）として取り込むかは設計判断。

`[確定]`（本節の新規分）: `Opcode` は別空間 / `NativeScdaOpcode` 9 値はすべて実測裏付け / 正典表 0x0000〜0x001E はブロック型 ID。
`[未確定]`: `+0x10` byte0（フラグ A）の**コンソール帯での意味**（`0x100` 帯 8/132・`0x1000` 帯 235/369 が 1。イベント帯 31 件中 29 が 1 で `0` は GameMode / MenuMode のみ）は未完全確定（§(V83)）。ABSENT 39 件のうち UNRELATED 17 件が「バニラ未登録」か「移植側の独自拡張」かの区別は Phase 68 のセマンティクス確定時に決める（機能的影響なし）。

### §70.15 引用数上位グローバル 15 件の同定（V80 Part B・2026-10-25）[検証済]

対象: `tmp/re/v076_data_relationship_map.md` Part B の未解析高参照グローバル 15 件。原資料は opencode の `tmp/re/v080_partB_globals.md`（2026-10-25、13,837 B / 138 行、Git 管理外）。
手法: ① `docs/Oblivion_decompiled.c` 全文走査（`0xVA` / `DAT_00VA`、行→関数帰属は dec_index 20,465 件の二分探索） ② **.text 直接 imm32 スキャン** + capstone で命令帰属し store/load を分類 ③ E8 rel32 呼出し辺（宛先が既知関数先頭のもののみ採用）。

#### (1) 独立再現検証（本セッション実測）[確定]
15 件全ての `.text` imm32 出現数を、PE 実体をバイト単位で直接計数して再現した。**15/15 完全一致**（手法は `.text`（VA 0x401000、const 0x400C00）の raw バイト列におけるリトルエンディアン 4 バイト出現数。他セクションは全件 0。例外なし）。
`0xB43110`=262 / `0xB02E24`=231 / `0xB43104`=159 / `0xB42CDD`=157 / `0xB4310C`=100 / `0xB39B80`=97 / `0xB43108`=96 / `0xB3FD64`=83 / `0xB35C24`=81 / `0xB430DC`=79 / `0xB430F0`=75 / `0xB42EB8`=70 / `0xB39E04`=70 / `0xB42E8C`=61 / `0xB42754`=10。
監査結果: V80 Part B の imm32 列は再生可能な定義（純粋なバイト出現数）であり、統計の信頼度は十分。refs 列（decompiled 出現回数）は `docs/Oblivion_decompiled.c` がこのチェックアウトに現存しないため未再現（原資料の記載を保留）。

#### (2) 15 件の判定表（抜粋）
| VA | imm32 | 型仮説 | 主要 writer | 判定 |
|---|---|---|---|---|
| `0xB43110` | 262 | refcounted obj ptr（+0 vtable / +4 refcount） | FUN_007B8990 (0x7BA022；shader init 本体) / clear: FUN_007B7250・ラベルなし 0x7B8530 | 仮説 |
| `0xB4310C` | 100 | refcounted obj ptr | FUN_00441850 (0x441884；InterlockedDecrement→vtable[0] release→addref) / clear: fun_004425d0 他 | 仮説 |
| `0xB43108` | 96 | refcounted obj ptr | FUN_0055E340 (0x55E374；唯一 caller = FUN_0055FDF0、`*(B39E04+4)` を渡す) | 仮説 |
| `0xB43104` | 159 | refcounted obj ptr（デバイス/レンダラ風） | FUN_00406950 (0x406A56；`B43104 = *(0xB350D8)` +addref) | 仮説（高） |
| `0xB02E24` | 231 | **int 値（INI 設定ノード value）** | ランタイム絶対 store = **0 件**。初期値 0x0A（.data）、INI パーサがノードポインタ経由で書き換え。登録: FUN_009D9500 → FUN_004040E0 (this=0xB07BF0) | **確定** |
| `0xB42CDD` | 157 | byte フラグ | FUN_007ABE30(=0) / FUN_007ACF40(=1) / FUN_007AD270(=bl) | 仮説（高） |
| `0xB42754` | 10 | **レンダラ実体 obj ptr** | FUN_00772060 (0x772066；唯一 setter) / clear: FUN_00779010 → FUN_00772060(0) | **確定（高）** |
| `0xB42E8C` | 61 | code ptr（シェーダエラー callback） | 既定 0x405150 を FUN_0040D4D0 が set / 一時差替: FUN_0050AA20 (RefreshShaders) → 0x50AA10 | **確定** |
| `0xB39B80` | 97 | 大型 obj ptr（0xDBC B、遅延生成） | FUN_00553550: `malloc(0xDBC) → FUN_00553140()`、失敗時 0 | 仮説（高） |
| `0xB430DC` | 79 | refcounted obj ptr | FUN_007B8990 (0x7B966E) / clear: FUN_007B7250 他 | 仮説 |
| `0xB430F0` | 75 | refcounted obj ptr | FUN_007B8990 (0x7B9752、DC と同時 set) | 仮説 |
| `0xB3FD64` | 83 | LONG カウンタ | 直接 store **0 件**。InterlockedIncrement/Decrement のみ（ctor/dtor 83 組） | 仮説（高） |
| `0xB42EB8` | 70 | obj ptr（エフェクト/パラメータブロック） | FUN_007A9820 (=param_1、同時に 0xB42E90=param_2) | 仮説 |
| `0xB35C24` | 81 | refcounted obj ptr（現在設定チェーン） | FUN_004D5600（三つ組 0xB3F9A8/AC/B0 を構築）。**FUN_004D5600 自体は E8/imm32/データ参照とも 0 件 = 到達経路不明** | 仮説（writer 不明点付き） |
| `0xB39E04` | 70 | obj ptr（+0=フィールド / +4=インタフェス） | factory FUN_0055E850 / writer fun_0055F750・fun_0055FCB0・fun_0055FDF0 | 仮説 |

annotate_db（368 関数）との突合: 名前付きは少数のみ — `fun_0045fda0 = Load_ProcessChangeRecords`、`fun_008014e0 = Shader_CompileVertex` / `fun_00801c90 = Shader_CompilePixel`。
opcode テーブル経由の同定が有効：**`0xB0BC30` = entry82 `RefreshShaders`/`refshaders` (opid 0x133) の `+0x18` = FUN_0050AA20**、**`0xB0FE70` = entry506 `ShowViewerStrings`/`svs` (opid 0x1157) の `+0x18` = FUN_0050FF70**。これは §70.4 の `+0x18` ハンドラ対応を実例で起揚する。

#### (3) `0xB43104/108/10C/110` — 「1 オブジェクトのフィールド」仮説は**棄却** [確定]
4 スロットは BSS に物理連続するだけの**独立 refcounted singleton** である。根拠:
1. **独立 setter 4 本**: FUN_00406950（初期化）/ FUN_0055E340（樹木系）/ FUN_00441850（設定系）/ FUN_007B8990（シェーダ init）。同一関数が複数スロットを set する例は無い。
2. **独立 release ヘルパ 4 本**: FUN_00A27160/00A27490/00A274C0/00A27340。構造体なら refcount は 1 つはず。
3. **refcount は各スロットの指し先に存在**: `InterlockedDecrement(DAT_00b4310c + 1)` は変数自身+4 ではなく「ポインタの値+4」 = 指し先オブジェクトの refcount を叩く。
4. **base+disp 相互参照 0 件**: `[0xB43104+4]` 形式の命令は .text に存在しない（全 site が絶対アドレス単体）。
5. 複数を同居触る関数は「束を扱う読手」のみ: FUN_007E8E10（108→10C→110 の順に NiPointer assign/release）/ **FUN_00873E50 系 26 関数**（同一引数を 110/108/10C の 3 つと順に比較）/ FUN_0055F550（108 と 10C を連続 release）。これは論理的な束であって物理構造体ではない。
付隨: 同一 BSS 帯 `0xB430D4..0xB43110` に `0xB430D4`（110 のキャッシュ）/ `0xB430EC` / `0xB430DC` / `0xB430F0` も並び、**すべてシェーダ初期化 FUN_007B8990 / teardown FUN_007B7250 / リセット 0x7B8530 の 3 本で管理**される。

#### (4) FUN ラベルなしの実在関数 `0x7B8530` を検出 [確定]
FUN_007B84E0 の ret (0x7B8522) 後、int3 パディング 13 B を挟んで `0x7B8530` に **FUN ラベルなしの独立関数**（prologue `push ebx/ebp`、引数 bool、`0xB42EBC=0` クリア、B430DC/B430F0/B43110/B43104/B42EB8 を順に release し 0 化、ret at 0x7B890A）がある。E8 呼出しは **FUN_00497B20 の 1 件のみ**。役割 = **シェーダ系シングルトン一括リセット**。
Ghidra / decompiled.c のいずれにも本文がなく、§70.12 (V79) で議論した「FUN ラベル未生成の実在関数」の実例となる。
→ 同種の関数の**全数列挙は §70.16 で完了**（Ghidra FunctionManager 台帳 21,597 件との差分方式、高信頼 A 節 214 件）。

#### (5) `0xB42754` = レンダラ実体説（証拠鎖）[確定追加]
`FUN_00498340`（RendererInfo.txt 出力 / ATIMGPUD.dll・NVCPL.dll LoadLibrary / シェーダフラグ 0xB43070）→ `FUN_0076BD40` (0x498519) → 先頭で `DAT_00B42154 = Direct3DCreate9(0x20)` → 0x76BDDA `FUN_0076A1C0`（15 引数）→ 0x76A76A `FUN_00778F60` → **`FUN_00772060(renderer)` で `0xB42754` SET**。同年で `0xB42758 = *(renderer+0x8AC)`（描画ステート群）・`0xB428A8 = shader program factory`。clear は `FUN_0076B5D0 → FUN_00779010 → FUN_00772060(0)`。
指し先のフィールド: +0x000 vtable（+0x54 で能力ビット &8/&4）/ +0x280 refcounted 子オブジェクト→0xB42750 / +0x8AC 描画ステート群（vtable +0xC8/0xD0/0xE0/0x104）→0xB42758・0xB42834 / +0x8B8 別 obj ptr / **+0xA00..+0xA3C = 4x4 float 行列**（fun_00771830、ビュー/プロジェクション変換）。
結論: **D3D9 device + ビュー行列 + 描画ステートを保持するレンダラ/カメラ複合体**。v076 の「renderer object?」仮説を確定（高）へ格上げ。

#### (6) 残不明点（未確定のまま保留）
1. **`0xB350D8`**（B43104 の供給元）: imm32 33 site（ 0x4061C3 / 0x4104EA / 0x41178D / 0x4816E1 他）。writer 未同定。
2. **`FUN_004D5600`（B35C24 setter）の到達経路**: E8 呼出し 0 件、全セクション imm32 参照 0 件。デッドコードまたは未検出の間接経路。
3. **B4310C と `ShowViewerStrings` (opid 0x1157)**: FUN_0050FF70 が FUN_00441850 経由で B4310C を set する意味論（ビューア表示がなぜ設定系 singleton を差し替えるのか）未解明。
→ **V137 で解決（本項はクローズ）**: 経路 `FUN_0050FF70 → FUN_00441850` は**存在しない**。B4310C の実際の呼出しは **`FUN_005101E0`（opcode 0x118 `SetLightingPasses`/`SLP`）内の 0x5103EB**。この関数は decompiled.c のヘッダ不在（dec_index 欠落 1,132 の一例）のため、E8 site が「直前ヘッダ = FUN_0050FF70」へ**誤帰属**した結果として v080 は「svs → FUN_00441850 経路」を報告した = **v080 の前提自体が dec_index 欠落由来の帰属バイアスによる誤り**。svs（opid 0x1157、+0x18 = 0x50FF70）の同定自体は正しい（出典 `tmp/re/v137_v80_global_residuals.md` §2）。
4. **FUN ラベルなし関数の系統**: `0x7B8530` / `0x50AA20` / `0x405150` の 3 例。「ret → int3 パディング → 次の prologue」を全 .text で走査すれば同種が増える見込み（§70.12 のギャップ分類と接続可能）。
→ **§70.16 で解決（本項はクローズ）**: 台帳差分方式で UNLABELED 10,175 を列挙し、うち E8 呼出し先である高信頼 214 件を確定。ただし 3 例のうち `0x50AA20` は台帳に `FUN_0050aa20` として**存在**し、FunctionManager 基準で真に未登録なのは `0x7B8530` と `0x405150` の 2 例である（本節 (4) の「FUN ラベルなし」は decompiled 本文での見え方に基づく記述）。
5. **`0xB39E04` の厴密クラス名**: CanopyShadow.dds から樹木系と推定するがフィールド構造の完全な解釈は未了。
6. **`0xB430DC` と `0xB430F0` のペア意味論**: 同一 puVar6 を両方に set するが、同一値 alias か別値か未確定。

#### (7) 次タスク案（原資料 §6 の抜粋）
| 優先 | 内容 | 接続先 |
|---|---|---|
| 高 | `0xB350D8` の writer 追跡と B43104/B42754 との三角関係の復元 | §70.7（V76 シェーダ/D3D ハブ） |
| **済** | FUN ラベルなし関数の全数列挙（ret+int3 境界検出） | **§70.16**（V85〜V88、UNLABELED 10,175 / 高信頼 214 件） |
| 中 | `0xB07BF0` INI 設定リストの全ノード走査→Oblivion.ini 既定値テーブル復元 | §70.2（GMST）・Android INI 既定値 |
| 中 | `RefreshShaders` (opid 0x133) → FUN_007B81A0 のシェーダ再生成経路 | §70.7・エラー報告系 |
| 中 | `0xB42754` vtable 全スロット同定（+0x54/0xC8/0xD0/0xE0/0x104） | Renderer 節 |

(本節の新規確定): `0xB42754` = レンダラ実体 / `0xB42E8C` = シェーダエラー callback / `0xB02E24` = INI 設定ノード int 値 / `0xB43104/108/10C/110` は 4 つの独立 singleton（構造体説棄却）/ `0x7B8530` は FUN ラベルなし実在関数。
(未確定): 上記 (6) の 6 件。

### §70.16 FUN ラベルなし関数の全数列挙（V85〜V88・2026-10-25）[検証済]

対象: §70.15 (6)-4 の残不明点「FUN ラベルなし関数の系統」と §70.15 (7) の高優先タスク。本節で**列挙手法を確立し全数を出力**した。
ground truth: opencode の Ghidra 解析成果物 `%TEMP%\opencode\func_list_new.txt`（477,294 B / **21,597 行** / 形式 `<addr>,<name>` 例 `00401000,FUN_00401000` / 2026-10-24 23:59）。件数は §70.12 の V73 突合（`tmp/re/v073_func_list_diff.md`: Ghidra 21,597 / decompiled ヘッダ 20,465 / dec_index 19,593 / decompiled-only 0）の 21,597 と一致する。
本セッションの解析対象は `D:\Cargo\Ghidra\temp\OblivionStandalone.exe`（7,898,624 B / ImageBase 0x400000 / `.text` VA 0x401000・raw 0x400・size 6,450,233）。**アドレス体系の整合は probe 5 件で確認**（`0x50AA20` → `FUN_0050aa20` 一致、`0x7B84E0` / `0x497B20` 一致、`0x7B8530` / `0x405150` は欠落）。全数の同一性確認は未実施のため、台帳と PE の対応は「実測 5/5 で矛盾なし」の水準である。

#### (1) 手法（境界走査 → capstone 検証 → 台帳差分 → 参照分類）[確定]
1. **境界候補**: `.text` 全域で `0xCC` ラン（長さ 1〜31）を検出し、その直前が terminator（`c3` / `c2 iw` / `eb rel8` / `e9 rel32` / `ff 25 abs` / `ff e0-e7` / `iret` / `hlt` / `0f 0b`）である位置の直後を候補にする。
2. **capstone 検証**: 候補から最大 600 B 逆アセンブルし、`int3` / `ud2` / `hlt` / `iret` / invalid に遭遇したら棄却、`ret` / `jmp` 到達かつ命令数 >= 3 のものだけ採用する。**条件分岐で打ち切ってはならない**（`0x7B8530` は冒頭が `0f 84` のため初版実装では取りこぼした）。
3. **台帳差分**: 1・2 を通過したアドレスが Ghidra 台帳 21,597 件に開始点として存在しないものを **UNLABELED** とする。
4. **参照分類**: A = E8 rel32 の宛先になっている（能動証拠あり）/ B = imm32 絶対参照のみ / C = 無参照。

実測: 境界候補 **33,098** → capstone 通過 **26,782** → **UNLABELED 10,175**（A **214** / B **9,809** / C **152**）。
既知 3 例の再判定: `0x7B8530` = 台帳なし・境界 OK・E8 OK / `0x405150` = 台帳なし・境界 OK・E8 なし（B クラス。§70.15 (2) のとおり `0xB42E8C` の既定値としてデータ登録される callback）/ `0x50AA20` = **台帳に `FUN_0050aa20` として存在**。

#### (2) 高信頼 214 件（A 節: 境界 OK かつ E8 呼出し先）[確定]
- 214 件のうち **88 件は imm32 絶対ポインタ参照も持つ**（E8 呼出しとデータ登録の両方がある = vtable / callback 兼用の実関数）。
- 直後の Ghidra 関数開始点までの距離: 最小 **16 B** / 中央 **144 B** / 最大 **5,824 B**。内訳 `<=0x10`: 3 / `<=0x40`: 65 / `<=0x100`: 147 / `<=0x400`: 199 / `>0x400`: 15。
- したがって大半は **「直後の Ghidra 関数の手前に置かれた小さな実関数を、Ghidra が前の関数本体へ飲み込んだ」**構造であり、`0x7B8530` と同一機序である。位置分類（`tmp/re/v87_region_class.txt`）でも gap 10,171 / interior 4 / beyond 0 と、候補が Ghidra 開始点の直後 16 B 以内にほぼ無いことを確認した。
- 代表例（`tmp/re/v88_e8_called_evidence.txt`）: `0x004040A0`（prev `0x404010` / next `0x4040E0` / 19 命令 / caller `0x40C18A`）/ `0x0040C1B0`（**prev-next 本体 18,240 B に飲み込まれた例** / caller `0x40E88E`）/ `0x0040DF80`（本体 8,560 B / caller `0x98780E`）/ `0x00410D10` と `0x00410E40`（prev next が同一 = 1 本体に 2 候補が併存）。
- **全数 triage（`tmp/re/v92_e8_214_triage.py` / `tmp/re/v92_e8_214_triage.txt`）** [確定 2026-10-25]: 214 件**すべてが「次の台帳開始点より前に `ret` / `jmp` へ到達」**した（= 単独で完結する実関数）。次開始点を跨ぐ / 後続コードへフォールスルーする内部ラベルは **0 件**で、(5)-1 の懸念は解消した。全 214 件が 1 件以上の E8 呼出しサイトを持ち、2 件以上は **50 件**（最大 58 件）。
- ただし「同一 gap に複数候補が並ぶ」構造は残る: 214 件は **132 個の gap に分布**し、33 gap が 2 件以上（最大 22 件 = `0x004F5730`〜`0x004F5EA0`）。routine 終端から次の台帳開始点までのパディングは 最小 **0** B / 中央 **65.5** B / 最大 **5,623** B（`<= 0x10`: 78 / `<= 0x40`: 106 / `> 0x400`: 13、0 B は 5 件 = パディングなしで次関数に隣接）。
- 証跡: `tmp/re/v86_unlabeled_scan.txt` A 節（214 行、E8 呼出しサイト付き）/ `tmp/re/v88_e8_called_evidence.txt`（prev・next の Ghidra 開始点 / 本体サイズ / 命令数 / caller。**`SHOW = 15` により先頭 15 件のサンプルのみ**）/ `tmp/re/v92_e8_214_triage.txt`（**全 214 件**の prev / next / 本体サイズ / 命令数 / 終端アドレス / 残パディング / 呼出しサイト）。

#### (3) B 節 9,809 件の扱い [保留]
imm32 絶対参照のみで E8 呼出しのない候補。参照回数は中央値 **1**（9,020 件が 1 回のみ、10 回以上は 102 件）であり、jump table / ポインタ表が指す「関数内部アドレス」を大量に含む。**関数開始点の証明にはならないため確定リストには含めない**。ただし `0x405150` 型（データ登録される callback）はこの節に落ちるため、個別確認の母集団として保持する。

#### (4) 限界（重要）[確定]
境界規則は Ghidra 開始点の **16,607 / 21,597 = 76.9%** しか回収しない。したがって
- 「台帳に無い = 関数でない」とは言えない（境界が `ret + 0xCC` でない関数は候補に上がらない）。
- 「候補に上がった = 関数である」も capstone 通過だけでは未証明（データ中の `ret` バイト列を拾い得る）。
A 節 214 件は E8 呼出しという能動証拠を持つため確定として扱えるが、B / C 節は個別検証が必要である。

#### (4b) 派生 B: 境界規則に依存しない E8 ターゲット全列挙（V95b / V96・2026-10-25）[検証済]

(4) の限界 76.9% を改善するため、境界規則（`ret + 0xCC`）を仮定せず、`.text` 全域の E8 rel32 呼出し先を直接列挙して両端（呼出しサイト / ターゲット）を命令境界で検証する手法を実装した。

**順方向シミュレーション（`tmp/re/v95b_recall_fix.py` → `tmp/re/v95_recall_gap.txt`）[確定]**
- 台帳開始点 21,591（`.text` 内）を逆解析したクラス分布: `padCC(1..31)+term` **19,322（89.5%）** / `adjacent`（直前に terminator・パディングなし）**1,633（7.6%）** / `other` 621（2.9%）/ `pad90` 11 / `pad00` 4 / `padCC(>31)` 0。
- 現行規則の再現率 **19,395 / 21,597 = 89.8%**（候補 33,193 / 未ラベル 13,798）。
- 変種別: `+pad90/pad00` → 候補 44,365 / 再現 **89.9%** / 未ラベル 24,954。**`+adjacent`** → 候補 224,232 / 再現 **97.3%** / 未ラベル 203,213。`+adjacent+pad90/00` → 候補 234,974 / **97.4%** / 213,940。候補に **E8 呼出し先フィルタ**を追加 → 候補 13,426 / 再現 **60.8%** / 未ラベル 303（**精度 97.7%**）。
- 読み方: 除外されている `adjacent` が再現率損失の主因（89.8% → 97.3%）であり、現行規則の弱点は「形状」ではなく**パディングなしで隣接する関数**にある。E8 フィルタは精度 97.7% と引き換えに再現率 60.8% まで落ちる。
- 制限（正直に明記）: `min_insn` / `max_len` を振った変種が完全同値になったため、本シミュレーションが実測したのは**形状（shape）軸のみ**で、命令数・長さ軸は未測定である。

**規則非依存の列挙（`tmp/re/v96_e8_candidates.py` → `tmp/re/v96_e8_candidates.txt`）[確定]**
- E8 rel32 の解決先は `.text` 内で **14,186**。うち Ghidra 台帳に開始点として無いもの **565**（台帳内 13,621）。
- 両端検証: 呼出しサイトが台帳関数の命令境界にあること（サイト検証 = 即値・jump table 内の E8 データを排除）＋ターゲットが宿主関数の命令境界にあること。命令境界の収集は**最初の `ret` / `jmp` で打ち切らず連続 decode** する（打ち切ると複数 exit の関数で以後が全て欠落する。初版実装で実際に発生したバグ）。
- **accept=ok（capstone が `ret`/`jmp` に到達し 3 命令以上）× 実呼出しサイト = 219 件**。うち現行 CC-pad 規則が再現するのは **150 件**。**現行規則では不可視の新規候補 = 66 件**。
- A 節 214 件による較正: **214 / 214 が E8 呼出し先として検出**され、フォールスルー（直前の線形命令が流れ込む = 関数入口でない）は **0 件**。(2) の結論と整合する。ただし「実サイトかつ accept=ok」を通るのは 150 件で、残り 64 件はサイト検証で落ちる（A 節側にデータ由来の E8 が混じるか、サイト検証が厳しすぎるかの切り分けが残る）。
- 新規 66 件の**呼出しサイト位置**による切り分け（本節の結論）: 宿主関数の**外**から call されるもの **51 件**（うち直前が terminator = 確定 **45 件** / パディングラン内 = やや弱 6 件）、宿主関数の**内**からのみ call されるもの **15 件**（Ghidra が関数本体へ飲み込んだアウトライン/内部ヘルパーであり、関数化しない判断は妥当）。
- 内部構造: `fldz ; push esi ; mov esi,[esp+8]` の同一プロローグを持つ 12 件（`0x004F5060`〜`0x004F8420`。**§70.16 (2) の `0x004F5730`〜`0x004F5EA0` 帯と同一領域**）/ `0x0098`〜`0x0099` 帯の **3 命令セッター**（例 `0x00984C34` = `mov eax,[esp+4] ; mov [0xBA9DE8],eax ; ret`、同型が `0x0098D791` / `0x0098DC88` / `0x0098DDEC` / `0x0098DDF6`）/ `0x0098765B`（`cmp word ptr [0x400000],0x5A4D` = PE ヘッダ MZ 検証）/ `0x0098B014`（`cmp dword ptr [eax],0xE06D7363` = MSVC 例外コード検査）/ `0x0098CA04`（`push 0x140 ; push 0 ; push [0xBAA2AC]` = 確保ラッパ）/ `0x0098EEB9`（`push 0x54 ; push 0xAFFF08 ; call 0x98C5A0` = SEH 付き）。いずれも CRT 系の実関数である。
- 12 件の `MID-INSN`（宿主の線形 decode がターゲットに到達しない）は**データの証拠にならない**ことを実測で確認した。`0x004F5010` / `0x00990D03` を追うと宿主本体内の `int3` で decode が停止しており、ターゲット自体は `ret` 直後に置かれた実在コードである。したがって「直前が terminator」を条件に実在エントリとして再分類した。
- 台帳カバレッジ検証: 新規候補が集中する `0x00980000`〜`0x0099FFFF` 帯は台帳が **449 / 226 件**と充実し、`0x004F0000`〜`0x004FFFFF` も 218 件ある。したがってこれらは「台帳の網羅漏れ」ではなく **Ghidra が関数化しなかった真のギャップ**である（参考: `0x9B` / `0x9C` の 64 KB 帯は `.text` 内でありながら台帳 **0 件**、`0xA0` 帯は 3 件のみ）。

証跡（Git 管理外）: `tmp/re/v95b_recall_fix.py` / `tmp/re/v95_recall_gap.txt` / `tmp/re/v96_e8_candidates.py` / `tmp/re/v96_e8_candidates.txt`。

#### (4c) 無名 gap 新事例 10 件の台帳突合（V96・2026-10-25 / V136 補正 2026-10-27）[検証済]

V81 §7-7 の残点 7 に挙がった無名 gap 関数の新事例 10 件（I1–I10）を probe_harness（capstone 5.0.7）で実測し、dec_index 20,465 / Ghidra 台帳 21,597 / V86 UNLABELED 10,175 / V85 18,947 / V92 214 / V96 565 と突合した（出典 `tmp/re/v096_gap_instances_crosscheck.md` (b)(c)(d)。V136 で V127/V140 の知見を反映して補正）。

- **L1 Ghidra 台帳 21,597: 0/10 収録**（全件が無名 gap）。**L2 dec_index 20,465: 0/10**。header-bisect はいずれも前の関数へ誤帰属する（例: `0x437600` → `FUN_00437590`、`0xA10EB0` → `FUN_00a10e50`、`0x40DF80` → `FUN_0040d4d0`）。※dec_index は `// FUN_* @ 0x` ヘッダのみの口径。名前付きヘッダ（V127 実測 767 / v090 記載 684 の乖離は V143 の対象）は含まず、全ヘッダ 21,232 = 20,465 + 767。
- **L3 Copilot 全数列挙 V86: 10/10 収録**（A 節 1 = `0x40DF80` / B 節 9 = imm32 参照のみ）。したがって本節 (3) の「B 節は確定リストに含めない」方針のままでは、この 9 件は**確定扱いにならない**。
- **L4 Cat-3（V127）: 10/10 採用**（`start=YES acc=ok / led=0 / v86=1`）。10 件はいずれも「全ヘッダ 21,232 と台帳 21,597 の双方に不在」= Cat-3a（デコンパイル無領域のエントリ）である。
- 実測 entry と直前境界（V136 で EXE から独立再検証 10/10 PASS。pad 長・terminator アドレスとも v096 実測と一致）:

  | id | v081 記載 | entry | pad | terminator | accept600 | V86 |
  |---|---|---|---:|---|---|---|
  | I1 | 0xA10EB0（call at 0xA10EB5） | `0x00A10EB0` | 12×CC | ret @`0x00A10EA3` | ok | B |
  | I2 | 0x40F5xx（gap [0x40DF74, 0x40F640) 内） | `0x0040DF80` | 12×CC | ret @`0x0040DF73` | ok | A |
  | I3 | 0x437600（call at 0x437658） | `0x00437600` | 1×CC | ret @`0x004375FE` | ok | B |
  | I4 | 0x656C82..（sites 0x656F80 / 0x656FAF） | `0x00656C90` | 14×CC | ret imm16 (c2 iw) @`0x00656C7F` | ok | B |
  | I5 | 0x6710A5..（site 0x6710DA） | `0x006710B0` | 11×CC | ret @`0x006710A4` | ok | B |
  | I6 | 0x7B14BE（FUN_007b13a0 ret@0x7B14BA + 3CC の後） | `0x007B14C0` | 3×CC | ret imm16 (c2 iw) @`0x007B14BA` | ok | B |
  | I7 | 0x7C53B0（FUN_007c5340 ret 8 @0x7C53AB の後） | `0x007C53B0` | 2×CC | ret imm16 (c2 iw) @`0x007C53AB` | ok | B |
  | I8 | 0x40543A..（FUN_004053e0 ret@0x405439 の後） | `0x00405440` | 6×CC | ret @`0x00405439` | ok | B |
  | I9 | 0x6A6A9B.. | `0x006A6AA0` | 5×CC | ret imm16 (c2 iw) @`0x006A6A98` | ok | B |
  | I10 | 0x6A6A9B.. 系の第 2 読手（v081 本文 0x6A6D39） | `0x006A6D10` | 8×CC | ret imm16 (c2 iw) @`0x006A6D05` | ok | B |

- **gap 内ブロックの独立性（V127 §3・v096 残点 2 の解消）**: **I1 = 140 個の独立スタブ**（.rdata `0xA2EFF0`–`0xA2F22C` の連続ポインタテーブル 1:1 登録。v081/v096 の「gap = 1 関数」仮定は I1 のみ不成立）/ **I3・I5・I6 = 単一独立関数**（各 1 ブロック）/ **I2・I4・I7・I8・I9・I10 = 同一関数の multi-block・multi-exit**（到達性 BFS で全ブロック到達または死コードと判定）。外部 E8/E9 が gap 中間・末尾ブロックを参照する例は **0/10**（唯一の外部 E8 は I2 の WinMain entry への CRT 呼出し `0x98780E` のみ）。
- **規則検証**: 成果物に `ret+4×CC` 規則は存在しない（実装は terminator + 1..31×CC）。`ret + 1..3×int3` の細境界で取り逃す事例は **0 件**（pad 1..3 は規則の範囲内）。実際の可視性損失は witness ブロックが adjacent / pad=0 である 3 件（**I2・I4・I8**）= v95b の `adjacent` クラスと同型。
- **台帳追記の単位（V96 (d)-1 からの補正）**: 後続ブロックを別関数として併記すべきは **I1 のみ**（残り 139 スタブの扱いは V148 の対象）。**I2–I10 の 9 件は gap 先頭 entry の登録のみで足りる**（後続ブロックは同一関数の内部ブロックであり、独立追記は誤登録になる）。func_list 相当の追記行は別紙（`tmp/re/v136_doc_append.md` §3）を参照。
- **V140（本節 (5)-4）との突合**: 新規 66 件は確定 60 / 保留 6 / 除外 0、A 節 214 件は site 検証 pass 150 / fail 64（うち A=41 / B=15 / C=8 はサイト検証の厳しさ起因でデータ由来 E8 は 0）。**I1–I10 は 66 件と重複 0/10**（`0x40DF80` は A 節 214 の pass 150 側）。V140 は「(2)(4b) の記述は独立再検証と一致・報告書改訂不要」と結論しており本節と矛盾しない。

#### (5) 残作業
1. A 節 214 件のうち「同一 Ghidra 本体内部のブロック（別関数ではなく内部ラベル）」との選別（`0x00410D10` / `0x00410E40` 型の切り分け）→ **[済 2026-10-25]** 全 214 件を triage し、全件が次開始点より前に終端する実関数・内部ラベル 0 件と確認。残る論点は「同一 gap に複数候補が並ぶ構造」（33 gap / 最大 22 件）の解釈のみ。
2. 境界規則の拡張（パディングなしで隣接する関数 / `jmp` 直結の thunk）による再現率 76.9% の改善 → **[済 2026-10-25]** (4b) の実測で主因は `adjacent`（パディングなし隣接）と確定（規則へ追加で再現率 97.3% まで回復）。残る論点は追加時に増える偽陽性 203,213 件の抑制。
3. `0x7B8530` を Ghidra プロジェクト側で関数として認識させる作業（移植実装には不要。解析ドキュメントの完全性のみに寄与）。
4. 新規 66 件（外部 call 51 件）のうち実関数として確定できる件数の絞り込みと、A 節 214 件のうちサイト検証を通らない 64 件の切り分け（データ由来の E8 か、サイト検証の厳しさか）。

証跡（いずれも Git 管理外）: `tmp/re/v85_unlabeled_funcs.py`（prologue 走査方式。候補 18,947 で選別力不足のため不採用）/ `v86_unlabeled_diff.py` / `v86_unlabeled_scan.txt` / `v87_region_class.py` / `v87_region_class.txt` / `v88_e8_called_evidence.py` / `v88_e8_called_evidence.txt` / `tmp/re/v89_summary.py` / `v89_summary.txt` / `v92_e8_214_triage.py` / `v92_e8_214_triage.txt` / `v95b_recall_fix.py` / `v95_recall_gap.txt` / `v96_e8_candidates.py` / `v96_e8_candidates.txt`。

(本節の新規確定): ラベルなし関数の列挙手法（`ret + 0xCC` 境界 → capstone 検証 → 台帳 21,597 差分 → E8 分類）と高信頼 **214 件**。既知 3 例のうち真の FunctionManager 未登録は `0x7B8530` / `0x405150` の 2 例。派生 B（V95b / V96）で現行規則の再現率と弱点を実測し（再現 89.8% / 主因は `adjacent` 帯 / `adjacent` 追加で 97.3%）、規則に依存しない E8 全列挙から**外部 call を持つ新規エントリ 51 件**を確定した（新規候補 66 件 = GAP 54 / MID-INSN 12、うち宿主内からのみ call される 15 件は Ghidra のラベル扱いが妥当）。
(未確定): `adjacent` 拡張時に増える偽陽性の抑制（E8 併用時は精度 97.7% / 再現 60.8%）、A 節 214 件のうちサイト検証を通らない 64 件の原因、同一 gap に複数候補が並ぶ構造（33 gap / 最大 22 件）の解釈、`0x50AA20` が decompiled 本文でヘッダを出さない理由（V73 の非 FUN 特殊名 775 件と同根と推定）。

## 71. opencode v060〜v069 統合（v260〜v269 レポート群・2026-11-03/04）

opencode「ReverseEngineering」セッションへの依頼バンドル（`tmp/re/handoff_20261103_re_request_bundle.md`、依頼4件・優先度 1>3>4>2）と、その後続の LOD/Havok/バウンティ残件解析（v265〜v269）の確定事項を統合する。生データ・証跡はすべて `tmp/re/`（Git 管理外）。

### (1) 依頼バンドル（v260〜v264）の到達点

| 依頼 | 主題 | レポート | 判定 |
|---|---|---|---|
| 1 | オブジェクト LOD 生成チェーン | `v260_*`（composer/consumer/flush/RTTI、`lod_matrix_consumer.md` 21,943B） | **確定** — 消費者チェーン（FUN_004d23a0 等）とマトリクス消費を解明。移植側 `renderDistantObjectLod` 配線の根拠 |
| 3 | クラス/サービス フラグ | `v261_clas_service_flags.md`（17,886B） | 部分確定 |
| 2 | 動画設定 ID ラベル | `v263_video_settings_labels.md`（7,817B） | **確定** — ID 9 = Distant Land、ID 10 = Self Shadows（GMST 文字列 0x1107E / 0x11081 / 0x1199B）。移植側 UI ラベルの正典 |
| 4 | バンブル残件 | `v262_barter_pricing.md`（25,714B）+ `v264_bundle_residuals.md`（28,173B）+ `v957_port_saveslot_residuals6.md`（23,519B） | **確定** — §62 の買値/売値公式・端数（ceilf）・盗品率（FUN_00484850）を独立再検証で確認。売値の merchant gold cap（`0x48916F` での静默キャップ）を再確認 |

### (2) v265〜v269 の確定事項

- **v265（`v265_opcode_gt_names14.md`、52,408B）**: formType テーブル `0x00..0x44`（69 エントリ）、LOCK-STRENGTH の GMST `0xB03E1C`、vt[0xE8] = MagicItem 家族（ALCH/INGR は `0x4129C0`、他は `0x68F970` の no-op）、MGEF フラグが 32bit 化されている件。
- **v266（`v266_object_lod_residuals2.md`、19,664B）**:
  - 件1: LOD バンドグリッド 55 件の残件整理。
  - **件2（BSA 圧縮 XOR 規則）[確定]**: ファイルレコード f1 の bit30 と BSA ヘッダフラグ bit2（`0x4`）の**排他的論理和**で圧縮有無を決める（`圧縮 = f1.bit30 XOR (hdr.flags & 0x4)`）。展開後サイズは `f1 & 0x3FFFFFFF`。逆汇编 `0x42E0F3`（`shr edx,2`）/ `0x42E0F6`（`shr eax,0x1e`）/ `0x42E0F9`（`xor dl,al`）と `0x42E125/161`（`and esi,0x3FFFFFFF`）で確認。全 17 BSA・147,629 ファイルで照合一致率 **100.00%**（36 件の不一致はゼロバイト 35 件と非圧縮 WAV 1 件の検査ヒューリスティック起因）。v258 の「25bit」は値域観察であってマスクではない。
  - **移植実装との照合（2026-11-04）**: `oblivion-re-tools/crates/bsa-core` の Rust 実装（`format.rs` の `FLAG_COMPRESSED=0x4` / `SIZE_COMPRESS_TOGGLE=0x4000_0000` / `SIZE_MASK=0x3FFF_FFFF`、`lib.rs` の `compressed = header.is_compressed() ^ (record.size & TOGGLE != 0)`・`size = record.size & MASK`）が v266 の確定規則と**完全一致**していることを両方向（コード→規則／規則→コード）で検証済み。C++ シム `bsa_reader.cpp` は FFI 経由でこの結果をそのまま伝播しており、**コード変更不要**。
- **v267（`v267_process_havok_residuals14.md`、65,612B）**: Havok プロセス残件 14 件の解析（v259 Havok バンドルの後続）。
- **v268（`v268_opcode_gt_names15.md`、2,634B）**: opcode/GT 名前引き続き（小規模）。
- **v269（`v269_lod_havok_bundle.md`、45,680B）**: LOD + Havok のバンドル統合レポート。

### (3) v266 件2 の移植側影響（スレッド補遺）

- §50 の「XOR 規則なし」/ §67・v258 の「25bit マスク」記述は、v266 の disasm 実測で**XOR 規則あり・30bit マスク**に訂正済み（本節 (2) が最新正典）。
- 移植側の BSA 読み取りは Rust バックエンド（bsa-core / bsa-ffi）に委譲済みで、FFI 経由の `compressed` / `real_size` が正典規則と一致。`Oscars.bsa` 等の bit30 反転例（ヘッダ 0x703 で一部ファイルのみ zlib）も Rust 側 XOR 実装で自動的に正しく処理される。
- 残る低優先点: Rust 展開パスが `offset+4` から deflate ストリームを読む前提（v266 の「u32 展開後サイズ + deflate」と整合）— 実データで展開成功しているため動作上問題なし。将来 BSA 展開を触るときに sanity check 程度で確認。

証跡（Git 管理外）: `tmp/re/v260_*` / `v261_clas_service_flags.md` / `v262_barter_pricing.md` / `v263_video_settings_labels.md` / `v264_bundle_residuals.md` / `v957_port_saveslot_residuals6.md` / `v265_opcode_gt_names14.md` / `v266_object_lod_residuals2.md` / `v267_process_havok_residuals14.md` / `v268_opcode_gt_names15.md` / `v269_lod_havok_bundle.md`。Rust 側は `oblivion-re-tools`（読み取りのみ、変更なし）。

(本節の新規確定): BSA 圧縮 XOR 規則の 100% 実データ検証と、移植 Rust 実装（bsa-core）が正典規則に一致していることの両方向照合。動画設定 ID 9/10 のラベル正典。依頼バンドル 4 件のうち 3 件確定・1 件部分確定。
(未確定): v261 の部分確定分（クラス/サービス フラグの残論点）、v267 の Havok 残件 14 件のうち移植影響の切り分け、v269 バンドルの細目反映。

## 72. opencode v53〜v059 束（v253/v257/v258/v259 レポート・2026-11-03・round81 反映）

opencode 台帳 row 246/249/250/251（依頼 v53/v057/v058/v059 相当）で生成された 4 レポート（v253・v257・v258・v259）を round81 抽出により確定反映した。生データ・証跡はすべて `tmp/re/`（Git 管理外）。判定マーカーは原文の表記（[確定]/【解明】/部分解明/不存在証明/確認できず）を保持する。

### (1) 判定表

| レポート | 主題 | 判定 | サイズ |
|---|---|---|---|
| `v253_port_saveslot_residuals5.md` | セーブスロット残点（R-1/R-2/R-3）＋ v248 訂正ドラフト2件 | **R-1/R-2/R-3 解明**（selftest ALL PASS） | 28,168B |
| `v257_opcode_gt_names13.md` | opcode/GMST 残点7件（v256 §7 の残点） | **項目1〜6 確定**、項目7 は BOOK 照合確定・MGEF bit24 確認できず | 48,413B |
| `v258a_object_lod_residuals.md`（＋ `v258b_docs_re_exe_report_draft2.md`） | オブジェクト LOD 残点5件 | **件1〜5 確定**（UI ラベル2件は v263 で解決済み） | 23,360B（＋9,481B） |
| `v259_process_havok_residuals13.md` | Havok プロセス/ディスパッチ残点（§1〜§5） | **§1/§3/§5 解明**、§2/§4 部分解明（selftest 4/4 PASS） | 48,477B |

### (2) 正典事項

- **v253 R-1（NiTMapBase ノードプールの slot5/6）**: ノードは 12B の {next, key, data}。グローバルフリーリスト `[0xB33EAC]`、CS `0xB33F00`、補充は 2048 ノード一括 `new(0xC*0x800)`。Insert（`0x452710`）は slot1 hash → slot2 keyeq → 未登録時 `0x45274B mov edx,[eax+0x14]` / `0x452750 call edx` で slot5 を呼び、返値＝新規ノード。slot3 が setter（ret 0xC）。デストラクタ（`0x7C2A40`）は slot4 cleanup（POD では no-op）→ `0x7C2A79 mov edx,[eax+0x18]` / `0x7C2A7F call edx` で slot6 を呼ぶ。Find（`0x4527A0`）は slot1/2 のみ。slot5 thunk `0x4F0F60`、slot6 thunk `0x4B2ED0`。プール割当 `0x44D810`／回収 `0x44D880`。7スロット意味名: [0]dtor / [1]hash / [2]keyeq / [3]set_key_data / [4]cleanup_node / [5]allocate_node / [6]deallocate_node。静的オブジェクト `0xB13948`/`0xB1395C` への Insert/dtor は R6025 abort を招く。
- **v253 R-2（103.0/102.0 しきいと 0xFA5/0xFAB）**: `103.0d@0xA69768`、`102.0d@0xA69778`。`0xFA5`(4005)/`0xFAB`(4011) は TileMenu+0x18 の設定パラメータツリーの u16 キー。ゲッター `0x588BD0`（呼出19箇所、不在時 fldz）、セッター `0x58CEB0`（1767箇所）。`0x591C50` の分岐は val≤102.0 で書込・val>103.0/NaN でスキップ → 実質「書込 ⟺ val≤103.0」。書込経路 `0x591CEB` は [edi+0x20]=ID → [edi+0x14] へミラー → push 0xfab → SetAt(ebx−0x3E9,&esi)。`0x584980` は slot13 の ID=0x400 窓の子範囲 max→int→下限10.0 クランプ→+100.0 で px 寸法。移植は省略可。
- **v253 R-3（console save/load の param_4）**: save `0x5023D0` の out slot = esp0−0x310、load `0x502500` = esp0−0x30C。`save foo` → param_4=0、`save foo 5` → 1。消費は非ゼロ性のみ。QA 経路3種: TestAllCells は 1 固定プッシュ（唯一の無条件経路）、console は条件付き、quicksave/autosave/SaveMenu は常に 0。
- **v257 項目1（formType の書込元）**: `0x451210` が [form+4]=GetFormTypeByFourcc（`0x46AF70`）を冪等書込。formType レジストリは `0xB05E04`（69項・stride 0xC、`0xB05E08..0xB06144`）。初期化は TESForm base ctor `0x46C460`@`0x46C49A` の one-shot。書込一生: base ctor で 0 → type ctor がハードコード（MGEF 0xC@`0x416544`、LIGH 0x1A）→ fresh 時に冪等再書込。mod index 説は棄却。
- **v257 項目2（GMST シングルトン）**: GameSettingCollection シングルトン `0xB35468`（obj size 0x190、.CRT 初期化子 `0x9E06B0`、完成 vtable `0xA4049C`、dtor thunk `0xA1AA00`→atexit）。67項 dispatch 表（0→TES4 `0x44DE35` … 14→default `0x44E5A5`。case1=GMST@`0x44E326`: EDID→buf→call [0xB35468+0x24] SetString、form 生成なし）。
- **v257 項目3〜7**: 項目3=vt[0x90] dirty リスト登録・bit0 消費者はガード自身のみ。項目4=HUDInfoMenu RTTI・DOOR 列全文・v256 へ訂正1件。項目5=無 vtable 0xDC struct・帯は AnimSequenceBase/BSAnimGroupSequence 系 RTTI・v256 のカメラオフセット推定は棄却。項目6=ALCH/INGR vt[0xE8]・RTTI 2件・dispatch 8窓。項目7=BOOK 系は照合済み確定、MGEF bit24 は未取得（確認できず）。
- **v258 件3（fFadeDistance の裁定）**: `0xB06AB0` = 12288.0f = fFadeDistance。適用点 `0x4838F0`: 55×55 セルグリッド、[B34410]=[B34414]−fFadeDistance、B2C334/338=fade near/far。裁定は「描画距離そのもの」ではなく「distant 窓外周からのフェード帯幅」[確定・命令]。gateA/B=`0xB09AE8`/`0xB09AF0`（video settings ID 9/10 の裏バイト、既定 1/1）。全参照: `0x483DD4` 発火ゲート、`0x5DFC55..` 適用 dispatch、`0x5DFF36` リセット、`0x9E33C0` INI 自動保存登録。
- **v258 件4（.lod 回転の意味）**: パーサ `0x4D16D0` は float3#1→pos[+0x14]、float3#2→rot[+0x04]、float#3→scale[+0x24]。corpus 3,202 レコードで rot[0]/[1] は常に 0、rot[2] のみ非ゼロ（45° 倍数系）→ yaw=rot[i][2] [推定→推奨]。最終行列組立関数は未特定。
- **v258 件5（file record）**: 16B = {u64 nameHash, u32 f1, u32 f2}。f2=オフセット（鎖が厳密成立）、f1=保存サイズ＋上位ビット。ペイロード=u32 展開後サイズ+zlib（`78 9C`）: SI 922/922、BASE 9,944/9,944。per-file bit30 と圧縮の相関なし [確定]（→ §71(2) の v266 XOR 正典に置換済み。下記(3)参照）。
- **v259 §1（SPHERE 確定と RECTANGLE 不存在証明）**: SPHERE 専用 ctor `0x958590`・vt `0xAA3718`・m_type=1 はレジスタ書込 `mov ecx,1→mov[eax+0x54],ecx`@`0x9585A8`（v254 の C7 即値走査の漏れ）。生成 e8={0x94A6A4,0x94A763} のみ（node4 dispatcher `0x94A630` cmd4/cmd11）。RECTANGLE は ctor/vt 全イメージ 0 件・名表 `0xB305C4` 参照 0 で不存在証明。geometry family 署名列挙は基底+9型で完全一致（`0xA9B2F4` 基底、PLANE 8/CYL 9/BOX 3/CAPSULE 2/SEMICIRCLE 6/CONE 5/CONVEX 7/AABB 4/SPHERE 1）。
- **v259 §2（+0x28 の listener 系）**: +0x28 part は ST/CR→hkEntityListener（基底 `0xA46684`=RTTI `.?AVhkEntityListener@@`、派生 `0xA9D404`/`0xA9D4F4`）、Ph→hkPhantomListener（`0xA56320`、派生 `0xA9D6D4`）。入口 `0x4CA2A0` は変更通知ディスパッチャ（slot1,slot2 順呼）。同一 slot[3] を持つゲーム側 vt 全13。added/removed 2通知は 5.1 の entityChanged 相当 [推定]。+0x20=Q 経由抽象2槽（`0xAA2B9C` purecall×2→既定 `0xA9D250`）、「エンティティ照会 interface」[固有名未確定]。+0x2C=基底 `0xA9D2B4`、参照元19件=process ctor 帯、シグネチャは hkProcess getConsumableCommands/consumeCommand 同一形、「表示コマンド源 interface」[固有名未確定]。RTTI 教訓: TD+8=名インライン文字列、VS6 COL={0,off,0,TD,CHD}、Visualize/Havok TU の vt は COL なし。
- **v259 §3（14 表の正体）**: `0xAA2B10..0xAA2B44` の14表は hkDebugDisplayHandler 具象実装 vt（死テーブル: imm32 refs=.text 2件=dtor 自己復元のみ、ctor 存在せず）。slot 対応: [1]addGeometry（ret 0x10・4.0 は shapeIdHint 無し）/[5]updateCamera/[11]sendMemStatsDump=cmd 0xF ✓/[12]holdImmediate=cmd 0xB ✓/[13]D2 本体。MI=D2 `0x948510` 復元列 [+8]→[+0]=`0xA45E5C`=RefObj+0/handler+8。生実装=ctor `0x9477B0` の 4.0 サーバオブジェクト（自前 3 part vt `0xAA2A04`/`0xAA29EC`/`0xAA29B8`、handler 部 `0xAA2984`={dtor,pure×12}、registerProcess "DebugDisplay"@`0x94780C`→[0xBA9508]）。hkProcessHandler 抽象 `0xAA2B58`={空dtor,pure×6}=5.1 と一致。
- **v259 §4（[0xBA840C] と node2/node4）**: 保持者は ctor `0x9187A0` の 4-part MI（0xA9D230/handler 0xA9D214/process 0xA9D1FC、alloc 0x50 tag 0x32、生成主はゲーム帯 `0x8CA9B4` の bhkWorldM 系）。getter `0x918950` のみ・書込み手 0=常時 0→5.1 hkServerProcessHandler getProcessTag「always just 0」と完全一致 [確定（相当名）]。node2=8B・vt `0xA98234`・[0xBA803C]、create `0x8BB530` tag 0x15、隣接 `0x8BB020`=hkSystem 接続/切断、直後データ=スタックトレース TU。node4=0x1C B・実 vt 2 slot のみ（訂正3）、死性（slotptr 読手 0）。
- **v259 §5（registerProcess 17点）**: 全表確定（静的形=push createfn→push name→call `0x947C50`→mov[tag],eax）。1 WorldMemory `0xBA8410` … 16 DebugDisplay(self)@`0x94780C` `0xBA9508`、17 DebugDisplay(静的)@`0x947900` 同一グローバル。tag グローバル16個は v251 §6 と完全一致。突合結論: 「17=16+1」ではなく「17 呼び出し=16 グローバル（DebugDisplay 二重登録）＋別枠静的 m_tag `0xBA840C`（未登録）」。

### (3) 既存節への訂正・優先関係

- v253 訂正A: v250 §1-3 の「代替 ID 補正」は誤。正しくは「しきいゲート付き param 4011 書込＋ID の +0x14 ミラー」。
- v253 訂正B: v250 §3-3/§2-1・v248 §3-4 の「param_4=1」は誤。正しくは「第2引数非ゼロ Integer 時 1」。
- v258 訂正: v255 の pos/rot スワップは誤（41/41 一致で実証。量子化は pos 側）、`0x7B3A40` の誤読、§7 の圧縮ビット連想は無効、依頼文の `0x4F0E70` は誤り（補正済み）。
- v258 件5 の「per-file bit30 と圧縮の相関なし」は §71(2) の v266 XOR 正典（圧縮 = f1.bit30 XOR (hdr.flags & 0x4)、展開後サイズ = f1 & 0x3FFFFFFF）に置換済み。bit30 は単独では意味を持たず、XOR で圧縮判定になる。
- v258 の gateA/B UI ラベル [未確定] は v263 で解決済み（ID9=Distant Land、ID10=Self Shadows）。
- v259 の訂正ドラフト7件は v254/v251 へ反映対象（SPHERE 実在/RECTANGLE 不存在証明、node4 vt は 2 slot のみ、[0xBA840C] 保持者=hkServerProcessHandler 相当、14表=hkDebugDisplayHandler 具象死テーブル、+0x28=hkEntityListener/hkPhantomListener、v251 §6 の17点詳細追加）。
- v259 は v267（Havok 残件14、65,612B・§71 参照）の先行レポート。Havok 系の最新正典は v267 が優先。

### (4) Android 移植側写像

- v253 R-1: slot5/6 = ノードプール割当/回収フック2本（new/delete で置換可）。意味名のみ確定、実装不要。
- v253 R-2: 「type 4002 登録後、param4005≤103.0 なら param4011←max(窓1024子範囲,10)+100」の後処理1本。移植では省略可。
- v253 R-3: console save/load は「argc=2、2番目 optional Integer、非ゼロで詳細診断表有効」。
- v258 件1: .cmp マスク=7 同然 → 「全セル許可」でエンジン等価。
- v258 件2: ActiveBlock=セル座標÷8→ブロックキー。オブジェクト LOD に GroupWidth は不要。
- v258 件4: yaw=rot[i][2]（X/Y は常に 0）。
- v258 件5: loose は無圧縮/BSA magic 判定/フィルタ不要（圧縮判定は v266 XOR 規則へ訂正反映済み）。
- v259: 写像なし（Havok/Visualize 純 RE。移植影響は v267 側で切り分け）。

残点: v253 の R-2b/R-4/R-5（低）。v258 の V-258-4a（中・具現化の最終消費者未特定）と V-258-1a/3a/5a（低・1a は v263、5a は v266 で解消済み）。v259 新規残点6件（中1=`0x9187A0` の +0x24 サブオブジェクト/`0x8B0E10`/`0x947EE0`/`0x947FA0` の機能。低5=14表[13]重複セル、+0x20/+0x2C の固有名、node2 隣接メソッド、`0xAA2B4C/54` の帰属、bhkWorldM init 帯 `0x8CA900` 全文脈）。

証跡: `tmp/re/v253_port_saveslot_residuals5.md` / `tmp/re/v257_opcode_gt_names13.md` / `tmp/re/v258a_object_lod_residuals.md` / `tmp/re/v258b_docs_re_exe_report_draft2.md` / `tmp/re/v259_process_havok_residuals13.md` と `tmp/re/v259_i*.py` / `*.txt` 証跡（Git 管理外）。

(本節の新規確定): NiTMapBase 7スロット意味名、GMST dispatch 67項と `0xB35468` シングルトン、fFadeDistance=12288.0f@`0xB06AB0` のフェード帯幅裁定、.lod rot=Z軸yaw のみ、hkDisplay 9クラス完全表＋SPHERE、registerProcess 17点=16グローバル＋DebugDisplay 二重登録＋別枠 m_tag。

(未確定): v257 項目7 の MGEF bit24、v258 V-258-4a、v259 残点6件（+0x20/+0x2C の固有名を含む）。

表記ゆれ: v257 のタイトルは「殘点」（繁体字）、他は「残点」。判定マーカーは原文保持（v257 [確定]、v253/v259 【解明】/部分解明/不存在証明/確認できず）。

## 73. SetStage `0x1039` 頻度カノン（2026-11-04・V75b 補遺）

スクリプトコマンド頻度表の計測基準を確定した（`plan.md` の表 :521 と本文 :546 は一致済み）。生証跡は `tmp/re/v075b_findings.md`（Git 管理外）。

- **計測の意味**: 頻度は「コンパイル済みスクリプト内の命令発生の回数」（別スクリプトの個数ではない）。`SetStage 0x1039` は全コーパス 86,916 命令のうち **3,479 発生 = 4.00%**。
- **チャンク別内訳**: SCPT 1,391 / QUST 388 / INFO 1,700。INFO 内部比率は 15.51%（トピックがステージ進行で閉じる傾向）。
- **別軸の数値**: 50 = SetStage で終わる SCPT スクリプトの数。987 = 原文センテンス数（命令発生軸ではない。3,479 と混同しない）。
- **ブリッジ照合**: `native_scda_bridge.cpp` 主表 `0x1039→SetStage` は `script_opcodes.h` の合成 FunctionID 帯（Evp 0x9A〜ResurrectActor 0x9F、0x99 空）と一致確認済み。

(本節の新規確定): SetStage `0x1039` = 3,479 発生 / 4.00%（命令発生数基準。SCPT/QUST/INFO = 1,391/388/1,700）。
