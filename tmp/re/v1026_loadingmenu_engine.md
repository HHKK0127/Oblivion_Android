id: v1026
title: v1026 — LoadingMenu エンジン層の残点確定（#25: fPercentage 読み手・RefreshScreen・進捗供給・開閉・強制完了）
claim: v611 §4.3-4.4 の残点と #25 の 3 論点を静的命令読取で確定した。0xB14120..2C の 4 ポインタは LoadingMenu ctor 0x5AD0D0（0x5AD170/0x5AD1F7/0x5AD200）が読み、値を 0xB3B3DC へコピーして合計 1.0 を検証し（不一致時 0xA6C368 のエラー生成）、0x5ADEC0（0x5ADFFC/0x5AE008〜0x5AE02D）が 4 セクション値との重み付き和をとって slowStepCap +0x3C を算出する。0x5AD980 の Tick は重み cap を [esi+0x3C] で参照して targetStep +0x64 を制限する。0x5AD780 はロード対象ごとに user1='Textures\Menus\Loading\'+名前（既に 'Menus\Loading' を含む場合はそのまま）、user2=DESC（末尾 0x0A を最大3個除去）、user0+=1.0 を書く（固定4枚のスライド画像でも load_in_game_default.dds 固定でもない）。user3(0xFB1) の書手は 0x5AD980 の 0x5ADA89 のみで、loader 0x5AD440 は user0(0xFAE)=0.0（0x5AD457）だけを書く。開閉は 0x440AF0（show=0 の 5 サイトで 0x578E30 close、show≠0 で 0x578E10→0x5ADCF0 Show）、強制完了は 0x5ADB40（+0x70=1・+0x3C=100 で 0x5AD980 を 100 までループ、+0x70=0 復帰）が担う。利用者入力によるキャンセル分岐は LoadingMenu 専用コード 0x5AD0D0..0x5AE1FF の静的走査では見つからない。
status: confirmed
kind: 部分確定
targets: 0x5ad0d0, 0x5ad170, 0x5ad1f7, 0x5ad200, 0x5ad388, 0x5ad440, 0x5ad780, 0x5ad980, 0x5adb40, 0x5adcf0, 0x5adec0, 0x440af0, 0x578e10, 0x578e30, 0x57b950, 0x57b97f, 0xb14120, 0xb14138, 0xb14140, 0xb14148, 0xb14150, 0xb14158, 0xb3b3dc, 0xfb1, 0xfae, 0xfaf, 0xfb0
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-19
split: none

# v1026 — LoadingMenu エンジン層の残点確定（#25 / 裁定 28）

- 対象: `/mnt/d/re/Oblivion.exe` v1.2.0.416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）／`/mnt/d/re/objdump_text.txt`（md5 `e32d8669108dab85c334ce1a8d6f9f7c`、2,278,001 行）。read-only。アドレスは ImageBase `0x400000` の VA。
- 正典: `tmp/re/v611_obng_crosscheck_ruling.md` §4.3-4.4、`tmp/re/v608_u_handoffB_loadingmenu_loader_ruling.md`、`tmp/re/v597_u11_loadingmenu_trait_suppliers_ruling.md`、`tmp/re/v727_loadingmenu.md`。既確定分は再導出せず、残点と新規確定分だけを記す。
- 手法: `objdump_text.txt` の逆アセンブル読取と PE セクションからの文字列・定数直読。Oblivion.exe の起動・走査は実施していない。

---

## 1. v611 §4.3-4.4 の残点と担当アドレス

| 残点・論点 | 担当アドレス | 今回の判定 |
|---|---|---|
| `0xB14120..2C`（`fPercentageOfBar0..3` への 4 ポインタ）の読み手 | `0x5AD0D0`（`0x5AD170`/`0x5AD1F7`/`0x5AD200`）、`0x5ADEC0`（`0x5ADFFC`/`0x5AE008`/`0x5AE02D`） | **[確定(命令)]** 下記 §2.1 |
| `0x5AD780` の完全 decode（V-611-2） | `0x5AD780`（`0x5AD7C7`〜`0x5AD939`） | **[確定(命令)]** 下記 §2.2（`v608` の user1 接頭辞訂正を含む） |
| `user3`（`0xFB1`）の書き手は Tick だけか、loader `0x5AD440` が実進捗も書くか | `0x5AD980` の `0x5ADA89`、`0x5AD440` の `0x5AD457` | **[確定(命令)]** 下記 §2.3 |
| `user1` に 4 段階のスライド画像があるのか、`load_in_game_default.dds` 固定か | `0x5AD780`（`0x5AD81D`〜`0x5AD893`） | **[確定(命令)]** 固定 4 枚ではない（対象レコードごとに名前を合成） |
| ロード順序・out-of-order 警告（V-597-3） | `0x5ADEC0`（`0x5ADF32`〜`0x5ADFB6`、文字列 `0xA6C4D0`/`0xA6C538`/`0xA6C558`） | **[確定(命令)]** §3.1 の順序検査あり |
| 開閉トリガと close の扱い | `0x440AF0`、`0x578E10`、`0x578E30`、`0x5ADCF0` | **[確定(命令)]** §3.2〜3.3 |
| 強制完了・中断経路 | `0x5ADB40`（呼出 `0x445881`/`0x572FA0`/`0x5ADC07`） | **[確定(命令)]** §3.4。v727 未確定の `[esi+0x70]` 書手は `0x5ADB40` と確定 |
| `TimeInfo` の実体（V-611-3 関連） | `0x47D150`/`0x47D170` | **[確定(命令)]** ctor `0x5AD0D0` が `FormHeap_Allocate(0x18)` → `0x47D150`。Tick は `0x47D170` を呼ぶ（v611 §4.3、再導出しない） |
| V-611-1（OBNG 実名の取込可否） | — | 本タスク範囲外（GPL ライセンス判断） |
| V-611-3（OBNG verified 関数の参照価値） | — | 本タスク範囲外（port 範囲外） |

---

## 2. #25 の 3 論点

### 2.1 `fPercentageOfBar0..3` の読み手（[確定(命令)]）

- `0xB14120..0xB1412C` は 4 本のポインタ配列で、実データは `0xB14138`/`0xB14140`/`0xB14148`/`0xB14150` を指す。各スロットは `{f32 value, char* name}` の 8 B 対で、値は `0.06 / 0.35 / 0.44 / 0.15`（和 `1.00`）、名前は `fPercentageOfBar0:LoadingBar` 〜 `fPercentageOfBar3:LoadingBar`。
- **読み手 1: LoadingMenu ctor `0x5AD0D0`**
  - `0x5AD170: mov eax, [edi*4+0xB14120]` → ポインタが null なら `0xA6C3B8`（`Missing [LoadingBar] 'fPercentageOfBar%d' in LoadingMenu::pSectionPercentage.`）のエラー文字列を作る。
  - `0x5AD18D: fstp DWORD PTR [edi*4+0xB3B3DC]` で値を `0xB3B3DC..0xB3B3E8` の 4 要素配列へコピーし、同時に `0x5AD196: fadd [esp+0x2C]` で合計する。
  - 合計が `1.0` でない場合（`0x5AD1AF`〜`0x5AD1D7`）は `0x5AD1DD` で `0xA6C368`（`Total value of [LoadingBar] percentages is not equal to 1.0000f in ini file.`）を含むエラー文字列を組み立てる。
  - `0x5AD388: fstp DWORD PTR [0xB3B3DC]` は ctor 内の先頭スロット初期化経路。
- **読み手 2: `0x5ADEC0`（セクション開始。呼出元は `0x57B97F` のみ）**
  - `0x5ADFFC: mov eax, 0xB3B3DC` で上記コピー配列を取り出し、`0x5AE005`〜`0x5AE020` で `[esi+4*i+0x2C]`（4 セクションの 0..100 値）と `[eax-4]`（重み）を `fild`/`fmul`/`fadd` で総和する。
  - `0x5AE022` で `0x9828C0`（float→int 丸め）を通し、`0x5AE02D: mov [esi+0x3C], eax` に格納する。これが `slowStepCap`（目標 %、最大 100）。
- **読み手 3（間接）: Tick `0x5AD980`**
  - `0x5AD9E5`〜`0x5AD9EB` で `[esi+0x64]`（`targetStep`）が `[esi+0x3C]`（上記重み付き cap）未満のときだけ、`0xB14168`（100 ms）／`0xB14170`（10 ms、`[esi+0x70]` fastStep 時）のしきい値で `targetStep` を +1 する。`0xB14160`（2500 ms）超は無条件 +1（v611 §4.4）。
- → 4 値は**進捗バーの段階上限（重み付き cap）を配分する**ためのもので、スライド画像の選択比率や滞留時間の配分ではない。滞留時間は `0xB14158`（`fLoadingSlideDelay`=15.0 秒）で別管理。

### 2.2 `0x5AD780` の完全 decode と user1 の実体（[確定(命令)]）

- `0x5AD7C7` で `0x588BD0(0xFAE)`（user0）を読み、`0x5AD7D9` で整数化。`[edi+0x4C]` のロード対象連結リストを user0 番目まで辿る（対象なしなら `0x5AD947` へ抜けて何も書かない）。
- 選択レコードの名前: `0x5AD81D: mov eax, [esi+0x1C]`、null なら `0xA2F7EC`（空文字列）。
- 既に名前に `Menus\Loading` が含まれるか `0x5AD853` の `strstr`（`0x9840E0`）で判定。含まなければ `0x5AD86E` で `0x4F96F0` を呼び、`0xA498F8` = `Textures\Menus\Loading\` を前置して `%s%s`（`0xA2F884`）で合成する。
- `0x5AD88E`: `SetString(0xFAF, 文字列)` = **user1**。
- `0x5AD8A1`/`0x5AD8BD`: レコード vtable+0x10 に `0x43534544`（`DESC`）を渡して説明文を取得し、`0x5AD8E2`〜`0x5AD8F7` で末尾 `0x0A` を最大 3 個除去。`0x5AD906`: `SetString(0xFB0, 説明文)` = **user2**。
- `0x5AD914`〜`0x5AD939`: user0 を読み `fadd 1.0`（`0xA2F928`）して `SetFloat(0xFAE, user0+1.0)`。
- **結論**: 4 段階の固定スライド画像は存在しない。user1 は固定の `load_in_game_default.dds` ではなく、ロード対象レコードごとに `Textures\Menus\Loading\` + 名前で上書きされる（XML の既定値は初期値のみ）。4 という数字は §2.1 の進捗バー 4 セクション重みを指す。
- 補足: `0x5ADCF0`（Show）が `0x5ADE31`→`0x5ADE34` で `0x5AD780` を最初の 1 回呼び、Tick `0x5AD980` が `0x5ADAAE` でスライド更新時に呼ぶ（v611 §4.5）。

### 2.3 user3（`0xFB1`）の書き手（[確定(命令)]）

- `0x5AD000..0x5AE100` の即値 `0xFB1` push は `0x5ADA89` の 1 件のみ（`0x5AD906` は `0xFB0`=user2、`0x5ADE1A` は `0xFB3`=user5）。`0x5ADA89` は Tick `0x5AD980` 内で `SetFloat(0xFB1, (float)[esi+0x60])` を実行する。
- したがって **user3 は Tick `0x5AD980` のみが書き**、値は `[esi+0x60]`（`shownStep`、0..100）で、実ロード進捗を直接書く処理ではない。loader `0x5AD440` は `0x5AD44E`〜`0x5AD45C` で `SetFloat(0xFAE, 0.0)`（user0 リセット）のみを行い、`0xFB1` は書かない。
- `user4`（`0xFB2`）は LoadingMenu 範囲に push が 0 件で、XML 既定 `100` のまま（v727 の陰性対照と一致）。`user5`（`0xFB3`）は `0x5ADCF0` が `0x5ADE1A` で `" "` を書く。

---

## 3. ロード画面の進行・画面遷移・中断

### 3.1 進捗値の供給（[確定(命令)]）

1. ロード側の入口 `0x57B950(section, pct)` は `0x57B97F` で `0x5ADEC0` を call する（`0x57B950` の call site は 11 箇所、いずれもこのラッパー経由）。
2. `0x5ADEC0` は `0x589B70(0x3EF)` で LoadingMenu を取得し、`0x58CEB0(0xFA1, 1.0)` で visible を立て、`0x58FBA0(0)` を呼ぶ。`[esi+0x3C] < 100` なら `0x5ADF16`〜`0x5ADF1E` で `0x572F60` を呼ぶ。
3. セクション値の格納: `0x5ADF32` 以降で前回セクション `[esi+0x28]` と今回 `section`（`ebx`）を比較し、食い違えば `0xA6C558`（`Loading Bar Section %d`）を表示、同値なら `0xA6C538`（`Loading Bar Section %d %d0%%`）で進捗を表示する。`section < [esi+0x28]` の逆順は `0xA6C4D0`（`LoadingMenu sections loading out of order. Trying to use (%d:%d%%) but (%d:%d%%) was our last section.`）を出し、`0x5ADFB6` 以降で未到達セクションへ `0x64`（100）を補完して `[esi+section*4+0x2C]` に今回値を入れる。
4. `0x5AE005`〜`0x5AE026` で §2.1 の重み付き和 → `[esi+0x3C]`。`0x5AE030` で Tick `0x5AD980` を 1 回呼び、`0x5AE03B`〜`0x5AE03E` で `0x5AD440` を呼び、`0x582160(0,0)` → `0x57E150` へ tail jump する（v597 §2.5 の供給経路）。

### 3.2 表示更新（[確定(命令)]、v611 §4.4/v727 §4）

- Tick `0x5AD980` は `0x5AD9B9` の `GetTickCount`（`0xA280D0`）→ `0x47D170`（`TimeInfo::Update`）で時刻を取り、`[esi+0x68]` と `[esi+0x6C]` との差分を ms で計算する。
- `targetStep [esi+0x64]` は `sinceStep > 0xB14160`（2500 ms）なら無条件 +1、そうでなければ `targetStep < [esi+0x3C]` の条件下で `sinceStep > 0xB14168`（100 ms）または（`[esi+0x70] != 0` かつ `sinceStep > 0xB14170`（10 ms））なら +1（`0x5AD9D7`〜`0x5ADA06`）。
- `screenTimeLeft [esi+0x40]` は `sinceLast / 1000.0` を減算（負値は `0xA2FC78` で補正、`0x5ADA18`〜`0x5ADA24`）。
- `shownStep [esi+0x60]` を `targetStep` に追従させ、`0x5ADA78`〜`0x5ADA8E` で `user3 = (float)shownStep` を SetFloat。更新や残量条件の際に `0x5ADAAE` で `0x5AD780` を呼び、`0xB14158`（15.0 秒）を `[esi+0x40]` に再装填する（`0x5ADAB3`〜`0x5ADABF`）。その後 `0x5ADAAC`〜`0x5ADB0D` で InterfaceManager / `0x432860` / `0x432890` / `0x579260` / `0x5792B0` を呼び、メインスレッドなら `0x60D0A0` へ tail jump する。

### 3.3 画面遷移と開閉（[確定(命令)]）

- Show `0x5ADCF0`（`0x578E10` は `0x578E21` でこれへ jmp）: 既存 LoadingMenu を破棄 → `0x3F4`（`SleepWaitMenu`）を破棄 → `0x590420('Data\Menus\loading_menu.xml')` で再ロード → `0x5898F0` で基底取得 → `0x3EF` を検証 → `0x5ADE1A` で user5=`" "` → `0x5AD440`（user0 リセット・対象リスト構築）→ `0x5AD780`（最初のスライド前進）。再表示時は毎回この経路で作り直される。
- 開閉の共通入口 `0x440AF0(show, ...)`: 第 1 引数が `0` なら `0x578E30`（close）を呼ぶ。非 0 なら `0x589B70(0x3EF)` で既開を確認し、未開のとき `0x578E10`（Show）→ `0x578E90`（`0x5AD380` 初期化）を呼ぶ。
  - `0x440AF0` の show=0 呼出は `0x40D5E7` / `0x40F088` / `0x572F4D` / `0x59EFC7` / `0x66F290` の 5 箇所（静的走査。引数は各サイトの直近 push を確認）。
  - show≠0 の呼出は `0x40DF29` / `0x4431E1` / `0x4455B5` / `0x445803` / `0x445846` / `0x445C35` / `0x4523CB` / `0x459A78` / `0x45EC6D` / `0x5BDE1E` / `0x66F7EE` の 11 箇所。
  - 開くトリガの例: `SleepWaitMenu` ctor が `0x5D69CA: mov byte [0xB3B72A], 1` → メインループ `0x40DF10` が検出 → `0x40DF23` でフラグを 0 に戻し → `0x40DF29: call 0x440AF0(1,1,0)`（v727 §5）。
- 画面内の表示切替: XML の可視条件は `user0 == 0`（title page）と `user0 > 0`（load_main）。Show は `0x5AD440` の user0=0 リセット後に `0x5AD780` を呼び、対象リストがあれば user0 を +1 する。対象が無ければ `0x5AD440` は user0=0 のまま返る（v608 B-3）。

### 3.4 キャンセル・中断の扱い（[確定(命令)]＋[部分確定]）

- **利用者入力によるキャンセル**: LoadingMenu 専用コード `0x5AD0D0..0x5AE1FF` とメニュー id `0x3EF` の即値参照を静的に走査した範囲では、キャンセル入力・中断コールバック・`0x3EF` の入力分岐は見つからない。LoadingMenu の停止・破棄はエンジン側の `0x440AF0(show=0)` → `0x578E30` が担う（`0x578E30` は `0x57CFE0` でスタック操作した後、RTTI キャストしたインスタンスの vtable[0] dtor を呼ぶ）。したがって再接続・再開のための状態は保持されず、次の Show は `0x5ADCF0` で XML から作り直す。
- **強制完了・進行ジャンプ `0x5ADB40`**:
  - `0x589B70(0x3EF)` で LoadingMenu を取得し、無ければ即 return。`[0xB333A0]+0x51` または `+0x52` が非 0 なら return（`0x5ADB64`/`0x5ADB6A`）。
  - `[esi+0x71]` が非 0 なら `0x404C60(1)` を呼んで `[esi+0x71]=0` にする（`0x5ADB79`〜`0x5ADB8C`）。
  - `[esi+0x70]=1`（`0x5ADB99`）、`[esi+0x3C]=0x64`（100、`0x5ADB9D`）を設定し、`[esi+0x60] < 100` の間 `0x5AD980(0)` を繰り返す（`0x5ADBA2`〜`0x5ADBAF`）。終了後 `[esi+0x70]=0` に戻す（`0x5ADBB1`）。
  - 呼出サイトは `0x445881`、`0x572FA0`、`0x5ADC07`（`0x5ADBC0` 内。`0x40FDA0()` が false のとき）。これは進捗を 100% へ強制する経路であり、v727 の未確定「`[esi+0x70]` 書手」は本関数と確定。
- **[部分確定]**: `0x440AF0` の第 2・第 3 引数の意味、`[0xB333A0]+0x51/+0x52` の意味、`[esi+0x71]` と `0x404C60(1)` の意味はまだ未同定。エンジン全体の中断（例: SleepWaitMenu 以外のロード中断）がこれらフラグで制御される可能性は残る。基本 Menu クラスの入力処理経由の汎用 close は本走査の対象外。

---

## 4. #25 への直接回答

| #25 の質問 | 回答 |
|---|---|
| ① `fPercentageOfBar0..3` の読み手と制御対象 | **[確定(命令)]** ctor `0x5AD0D0`（`0x5AD170`/`0x5AD1F7`/`0x5AD200`）がポインタ値を `0xB3B3DC` へコピーし、合計 1.0 を検証（不一致は `0xA6C368`）。`0x5ADEC0`（`0x5ADFFC`/`0x5AE008`〜`0x5AE02D`）が 4 セクション値と重み付き和をとり `+0x3C`（slowStepCap）へ。Tick `0x5AD980`（`0x5AD9E5`〜`0x5AD9EB`）が `targetStep < cap` の制限に使う。スライド画像の選択比率や滞留時間の配分ではない。 |
| ② `0x5AD780` が user1 に書く内容（4 段階スライドか、`load_in_game_default.dds` 固定か） | **[確定(命令)]** 固定 4 枚ではない。対象レコードの名前 `[rec+0x1C]` を使い、`Menus\Loading` を含まなければ `0x4F96F0`→`0xA498F8`=`Textures\Menus\Loading\` を前置して `SetString(0xFAF)`（`0x5AD88E`）。`load_in_game_default.dds` は XML の初期値のみ。 |
| ③ `user3` は Tick だけが書くか、loader `0x5AD440` も書くか | **[確定(命令)]** `user3`（`0xFB1`）の書手は `0x5AD980` の `0x5ADA89` のみ。値は `[esi+0x60]`（shownStep、0..100）。`0x5AD440` は `0x5AD457` で `user0`（`0xFAE`）=0.0 を書くだけで、`0xFB1` は書かない。`user4`（`0xFB2`）は書手 0 件。 |

---

## 5. 未確定

- `0x440AF0` の第 2・第 3 引数の意味（`show` 以外の 2 値）。
- `[0xB333A0]+0x51` / `+0x52` のガード条件の意味。
- `0x5ADB40` で見た `[esi+0x71]` と `0x404C60(1)` の役割（`+0x71` の初期値は ctor の 1）。
- `0x5ADEC0` の `0x5ADF23` が読む `byte [0xB14130]` の意味（デバッグ表示の有効フラグか。未同定）。
- 基本 Menu クラスの入力処理経由で `0x440AF0(show=0)` が呼ばれる汎用 close の有無は、LoadingMenu 専用コードの範囲外。
- `0x462Dxx` 側の呼出関数の正式名（v727 の既存未確定、本タスクでは未追跡）。
- `tmp/re/v1026` 作成時点の作業は read-only。`app/`・`rust/` は未編集、commit なし。
