id: v970
title: AL サウンド系解析（SOUN/SNDR・再生経路・3D 減衰）
claim: SOUN は SNDX(12B)/SNDD(8B) で読み、UI 音（0x57de50→0x6ade50→6ab540）と 3D/地域音（REGN RDSD→0x6ae860→0x6ae0a0/0x6ab540）は入口・空間処理・距離減衰が別経路である
status: confirmed
kind: 記録
targets: Oblivion.esm, Oblivion.exe
evidence: 本文参照
created: 2026-12-18
split: none

# v970 AL サウンド系解析（SOUN/SNDR・再生経路・3D 減衰）

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`/mnt/d/re/objdump_text.txt`、Steam Data の BSA（read-only）
- 手法: ESM/BSA は Python 標準ライブラリでヘッダ/TOC/レコードのみ読取（抽出・変換なし）。EXE は `objdump_text.txt` の実命令と PE 定数/文字列/IAT を直接参照。
- 表記: `[確定(命令)]` = 実命令で確認、`[確定(データ)]` = ESM/BSA 実データで確認、`[推定]` / `[未確定]` は明示。

---

## 1. ESM レコード構造（SOUN / SNDX / SNDD / REGN RDSD）

### 1-a. SNDR は存在しない

- `Oblivion.esm` を GRUP 再帰走査した record type 一覧に `SNDR` は **0 件**。生バイト検索 `SNDR` も **0 ヒット** `[確定(データ)]`
- Oblivion のサウンド定義レコードは `SOUN` のみ（1140 件）。サブレコードは `EDID` / `FNAM` / `SNDX`(1138 件、12B) / `SNDD`(2 件、8B) `[確定(データ)]`
- `SNDD` の 2 件は 8B のみ（static/stop/start 欠落）`[確定(データ)]`

### 1-b. SOUN のサブレコードと TESSound オブジェクトのフィールド境界

ロード側ハンドラ `0x517cb0`（レコードタイプ `0xa` で分岐、`0x517cca call 0x4511c0; cmp eax,0xa`）の実命令:

```text
517cf2: cmp eax,0x4d414e46          ; 'FNAM'
517cff: cmp eax,0x44444e53          ; 'SNDD'
517d06: cmp eax,0x44494445          ; 'EDID'
517d87: cmp eax,0x58444e53          ; 'SNDX'
517d8e: push 0xc
517d90: lea ecx,[esi+0x38]
517d93: push ecx
517d94: push edi
517d95: mov ecx,esi
517d97: call 0x46bda0                ; SNDX 12B をオブジェクト+0x38 へ直接コピー
```

`SNDD` 分岐（0x517d3a〜0x517d60）は 8B を読み、`[esi+0x38]=byte0`、`[esi+0x39]=byte1`、`[esi+0x3a]=byte2`、`[esi+0x3c]=dword bytes4..7` に代入する `[確定(命令)]`。

```text
517d48: mov cl,[ebp-0xc]   ; byte0 -> +0x38
517d54: mov ecx,[ebp-0x8]  ; bytes4..7 -> +0x3c (flags u16 + unknown u16)
517d51: mov [esi+0x38],cl
517d57: mov [esi+0x39],dl  ; byte1 -> +0x39
517d5a: mov [esi+0x3a],al  ; byte2 -> +0x3a
517d5d: mov [esi+0x3c],ecx
```

したがって `SNDX` 12B のマッピングは次のとおり `[確定(命令+データ)]`:

| SNDX offset | 型 | TESSound offset | 意味 |
|---|---:|---|---|
| 0 | u8 | +0x38 | min attenuation（×5 で距離） |
| 1 | u8 | +0x39 | max attenuation（×100 で距離） |
| 2 | s8 | +0x3a | frequency adjustment（0x6ae670 で符号展開し使用） |
| 3 | u8 | +0x3b | unknown（SNDX 直接コピーのみ） |
| 4 | u16 | +0x3c | **flags** |
| 6 | u16 | +0x3e | unknown |
| 8 | u16 | +0x40 | static attenuation（mB 加算器 `+0x44` へ） |
| 10 | u8 | +0x42 | stopTime（×0.09375 h で `+0x30` へ） |
| 11 | u8 | +0x43 | startTime（×0.09375 h で `+0x2c` へ） |

補助関数 `0x517c30` は `push 0xc; lea eax,[esi+0x38]; push eax; push 'SNDX'; call 0x46ae40` で 12B を読み、`0x517c60` は `[edi+0x38..+0x44]` を `[esi+0x38..+0x44]` へ 12B コピーする `[確定(命令)]`。

代表実データ `[確定(データ)]`:

```text
UIMenuTabs        0x0017D40A  FNAM='fx\ui\menu\tabs\'
  SNDX = 00 00 03 00 21 00 00 00 06 06 00 00
  min=0 max=0 freq=3 unk=0 flags=0x0021 unk2=0 static=0x0606(1542) stop=0 start=0
ITMBookPageTurn   0x0005947D  FNAM='fx\itm\book\pageturn\'
  SNDX = 00 00 02 00 01 00 00 00 b0 00 00 00
  min=0 max=0 freq=2 flags=0x0001 static=176 stop=0 start=0
AMBRBirdManiaAM01 0x00067D93  FNAM='fx\ambient\regions\birds\mania\am\'
  SNDX = 3c 14 04 00 01 00 00 00 79 04 6b 36
  min=60 max=20 freq=4 flags=0x0001 static=1145 stop=107 start=54
AMBRCricketsMania01 0x00068B99 FNAM='fx\ambient\regions\crickets\mania\'
  flags=0x0050 static=2599 stop=243 start=225
```

flags の実データ分布（1140 件、bit 単位）`[確定(データ)]`: `0x01`:558、`0x10`:194、`0x40`:141、`0x80`:73、`0x20`:12、`0x02`:1。上位値は `0x50`(0x40|0x10) 52 件、`0x90` 25 件など。

### 1-c. REGN の音（RDSD）

- `REGN` 211 件。`RDSD` は 127 件、長さは 12 の倍数（`0x4a5269: mov eax,0xaaaaaaab; mul ecx; shr edx,3` = `size/12`）`[確定(命令+データ)]`
- 12B 要素 = `{SOUN FormID u32, fieldA u32, fieldB u32}`。ESM 全 RDSD は 2395 entries、全 FormID が SOUN に解決 `[確定(データ)]`
- ロード（`0x4a5215` 付近、`0x4a523e cmp eax,0x44534452` = 'RDSD'）:
  - `0x4a5286` で `count*12` を確保、`0x4a52d0 call 0x450c20` で生データ読取
  - 要素ごとに 12B ノードを確保して 3 dword コピー（`0x4a5309..0x4a5316`）
  - `0x4a531f..0x4a5326 call 0x4473f0`（FormID→TESSound）で検証し、`0x4a5345 mov [esi],eax` でノード先頭を **TESSound ポインタ**に置換、`0x4a5347 call 0x67b1e0` で `[REGN data entry +0xc]` のリストへ挿入 `[確定(命令)]`
- ランタイムのノード実体: `{+0: TESSound*, +4: fieldA, +8: fieldB}` `[確定(命令)]`
- 代表 `TheFringeRegion (0x0008DD84)` の RDSD: `AMBRBirdManiaAM01` は `fieldA=3, fieldB=2000000`、`AMBRCricketsMania01` は `fieldA=3, fieldB=10000000` `[確定(データ)]`
- `fieldB` の使われ方は 0x6af138〜0x6af17b の確率判定（§5-c）、`fieldA` は 0x6aef89〜0x6aefb6 と 0x6b7072 のマスク判定（§5-c） `[確定(命令)]`

---

## 2. SOUN flags（TESSound +0x3c）を分岐に使う箇所の全列挙

EXE 内で TESSound の flags dword（+0x3c）を読み、分岐に使う命令は次の 11 箇所（保存値の再テストを含む）`[確定(命令)]`。テストされているビットは **0x01 / 0x10 / 0x40 のみ**。0x02 / 0x20 / 0x80 を直接テストする音声系命令は見つからない `[確定(否定側)]`。

| VA | 関数 | 命令 | 分岐・効果 |
|---|---|---|---|
| 0x6ae1ba-0x6ae1d5 | 0x6ae0a0（FormID 再生入口） | `mov eax,[ebp+0x3c]; test al,0x10; ... or [esp+0x140],0x10` | flags&0x10 で type に 0x10 を OR |
| 0x6ae4fc-0x6ae50e | 0x6ae4b0（TESSound* 再生入口） | `mov eax,[edi+0x3c]; ... and ebx,0x10` | flags&0x10 を type の bit4 に反映 |
| 0x6ae529-0x6ae53a | 0x6ae4b0 | `and eax,0x40; ... je; or ebx,1 / or ebx,2` | flags&0x40 → type bit0(2D)、無し → type bit1(3D)。flags&0x40 は `[esp+0x3c]` に保存 |
| 0x6ae601-0x6ae606 | 0x6ae4b0 | `cmp DWORD [esp+0x3c],0; jne 0x6ae667` | flags&0x40 なら 3D 位置設定と 0x6b6c60 距離設定をスキップ |
| 0x6ae667-0x6ae6c2 | 0x6ae4b0 | `test BYTE [esp+0x18],0x1; je 0x6ae6a6` | flags&0x1 で分岐するが、両経路の周波数計算（`freqAdjust/200.0 + 1.0` → 0x6b6b20）は命令列上同一（差なし） |
| 0x49fb51-0x49fb6e | 0x49f950（サウンド表再生） | `mov ebx,[eax+0x3c]; shr ebx,4; and bl,1; mov [esp+0x2c],bl` | flags&0x10 を保存し 0x49fc97-0x49fc9e で 0x6b7190 の第2引数へ |
| 0x49fb76-0x49fb9a | 0x49f950 | `test cl,0x40; je; push 0x101 / push 0x102` | flags&0x40 → type 0x101（2D）、無し → type 0x102（3D） |
| 0x6af054-0x6af082 | 0x6ae860（地域音ループ） | `test al,0x40` / `test al,0x10` | 両方立つときだけ 2D アンビエント type 0x1011 へ。他は 0x6af11f へ |
| 0x6af11f-0x6af132 | 0x6ae860 | `mov eax,[edi+0x3c]; test al,0x10; jne 0x6af2ee` | 0x40 無しで 0x10 のみの場合は再生せずスキップ |
| 0x6af18b-0x6af1aa | 0x6ae860 | `test al,0x40; je; push 0x1101 / push 0x1102` | flags&0x40 → type 0x1101、無し → type 0x1102 |
| 0x6af1b9-0x6af1cc | 0x6ae860 | `test al,0x40; jne 0x6af2d5` | flags&0x40 なら 3D ランダム位置設定をスキップ |

ビットの効果（命令から直接言える範囲）`[確定(命令)]`:
- **0x10**: type に bit4(0x10) を立てる / 再生引数として渡す。2D 系の挙動（type 0x10 は水中・距離演算の分岐にも現れる: 0x6ab5b8、0x6ab6bc）と結びつく。
- **0x40**: type bit0（0x1 = 2D/非位置）を選び、3D 位置設定・min/max 距離設定をスキップ。0x10 と併用で地域 2D アンビエント type 0x1011。0x40 単独では type 0x101 / 0x1101。無しなら type bit1（0x2 = 3D/位置）の 0x102 / 0x1102。
- **0x01**: 0x6ae4b0 の 0x6ae673 でテストされるが両分岐の計算が同一（実質差なし）。
- **0x02 / 0x20 / 0x80**: エンジン側の分岐には現れない（EA/CS 用のメタデータ等の可能性はあるが `[未確定]`）。
- 意味ラベル（「2D/3D」「ループ」等）は命令の効果からの整理であり、CS 上の正式名称は未確認 `[未確定]`。

---

## 3. 再生入口と呼出条件

### 3-a. UI / クリック音（例: `fx\ui\menu\tabs`、id 5）

```text
57de50: mov eax,ds:0xb33398
57de55: mov ecx,[eax+0x24]        ; AudioManager = [[0xB33398]+0x24]
57de58: test ecx,ecx / je 0x57e0bf
57de60: mov eax,[esp+0x4] / add eax,-1 / cmp eax,0x23 / ja 0x57e0bf
57de71: jmp [eax*4+0x57e0c0]      ; 36 entry jump table
```

id 5 ハンドラ `0x57df44` `[確定(命令)]`:

```text
57df44: push 0x1
57df46: push 0x121
57df4b: push 0xa68ee0             ; "UIMenuTabs"
57df50: jmp 0x57e09a
57e09a: call 0x6ade50             ; ecx=AudioManager, 名前で TESSound 解決
57e09f: mov esi,eax / test esi,esi / je 0x57e0be
57e0a5: push 0x0
57e0a7: mov ecx,esi
57e0a9: call 0x6b7190             ; box{id} -> id を取り 0x6ab540 へ
57e0ae: mov ecx,esi
57e0b0: call 0x6b73e0
57e0b5: push esi / call 0x401f20  ; 解放
```

`0x6ade50` の処理 `[確定(命令)]`:
- `0x6adedf call 0x447490`（文字列→SOUN 検索。戻り値の `+0x4` byte が `0xa` のときだけ返す: 0x4474bf `cmp BYTE [eax+0x4],0xa`）
- FNAM を `data\sound\` + 文字列で組み（0x6adeee-0x6adf52）、`0x6adf8f call 0x6ac610` で wrapper 生成
- min/max は `[form+0x38]/[form+0x39]` を ×5/×100 して 0x6b6c60 へ（0x6adf9c-0x6adfd6）、static は `[form+0x40]` を 0x6a90a0 へ、start/stop は `[form+0x42]/[form+0x43]` × 0.09375 を `+0x30/+0x2c` へ（0x6adfdb-0x6ae039）。**flags +0x3c は参照しない**（この関数に `+0x3c]` 参照なし）
- `0x6adfe7 call 0x6b6770`、`0x6adffa call 0x6acca0` で AM の formID→wrapper マップへ登録、`0x6ae03c fld1; call 0x6b6f20` で音量適用
- 返り値は 4B box（`0x6ae054 alloc 4; 0x6ae069 call 0x6b7180`）で、`0x6b7190` が `[box]` の id を読んで `0x6ab540` へ渡す（`0x6b719c mov edx,[esp+4]; mov eax,[eax]; push edx; push eax; call 0x6ab540`）
- dispatcher は `push 0x0`（第2引数=0）。`0x6ab540` には `bSoundEnabled`（0x6ab570 `cmp byte [0xb16178],0`）と時刻ゲート 0x6b7050（0x6ab57f）があるが、UI wrapper は `+0x34=0` / start=stop=0 なので時刻差 0 < 0.09375 で即通過する
- UI 経路は REGN / 0x6ae860 / 0x6ae0a0 / 0x6ae4b0 / 3D 位置設定を通らない `[確定(命令)]`

### 3-b. 3D 効果音 / 汎用 SFX 入口（FormID 版 0x6ae0a0、TESSound* 版 0x6ae4b0）

- `0x6ae0a0(AM, formID, type, byteFlag)` は **39 の call site** を持つ `[確定(命令)]`。
  - `0x6ae0db cmp byte [0xb16178],0`（bSoundEnabled）で無効時は空 wrapper
  - `0x6ae130 call 0x55e000` で `[AM+0x300]` の既存 wrapper 検索。`byteFlag!=0` なら再利用せず新規（0x6ae141 `cmp byte [esp+0x144],0`）
  - `0x6ae183 call 0x4473f0` で FormID→TESSound、`[form+0x2c]` 長さ（0xffff なら strlen `[form+0x28]`）で FNAM 取得
  - `0x6ae1bd test al,0x10` で type |= 0x10（§2）
  - `0x6ae1d7-0x6ae22c` で `"data\sound\"` 前置＋FNAM コピー、`0x6ae265 call 0x6ac610` で wrapper 作成
  - `0x6ae297..0x6ae2d1` start/stop/static/min/max 設定。min/max は両方非 0 のときだけ `0x6ae307 call 0x6b6c60`（§5-a）
  - `0x6ae318..0x6ae320` 音量 1.0 適用、`0x6ae325` で 4B box を返す
  - type の bit 判別: bit0(0x1)=2D 非位置 / bit1(0x2)=3D 位置（0x6b6be0 `test al,1`→return 1、`test al,2`→位置設定; 0x6b6c60 `test al,1`/`test al,2`; 0x6b6f20 のカテゴリ判定は bit2=Voice / bit3=Foot / その他 Effects）`[確定(命令)]`
- 実 type 値の call site 分類（0x6ae0a0 の直前 push から集計）`[確定(命令)]`:
  - 0x101/0x102（2D/3D 切替）: 0x49fb9b、0x4b69eb、0x4b92bc、0x5094eb、0x509587、0x51b306、0x600ad8、0x68e325、0x69573d、0x697474、0x6975f1、0x698b10、0x69cd7c
  - 0x102: 0x5404?? 等、0x101: 0x5094eb 等
  - 0x21/0x121（2D UI/使い捨て）: 0x49fbe7(0x121)、0x540448(0x21)、0x540640(0x21)、0x5985e3(0x121)、0x599f70(0x121)、0x5d0ba6(0x21)、0x4b7d34(0x121)
  - 0x1011/0x1101/0x1102: 地域音（0x6af0a8 / 0x6af19d / 0x6af1a4）
  - 0x4102/0x410a: 0x6afbcd 等 Magic 系 10 サイト
  - 0x21/0x121/0x101 等は bit1(3D) を持たないため空間処理なし
- 0x65a970 / 0x65ac50（アクター/オブジェクト発音 wrapper、`[確定(命令)]`）:
  - `0x65a9a8 call 0x447490`（名前で TESSound 解決）→ `0x65a9c6 call 0x6ae0a0`
  - `0x65a9d1 test bl,0x2`（第4引数=flag の bit1）が立つときだけ `0x65a9d6-0x65aa13` でアクター位置（vtable+0x174）を読み `0x6b7360` で位置設定
  - `0x65ac6a cmp DWORD [edi+0x3c],0` ガード → `0x65ac82 call 0x6ae0a0` → `0x65ac8d test bl,0x2` で同様に位置設定 → `0x65ace5 call 0x6b7190` で再生
- `0x6ae4b0(AM, TESSound*, ...)` は call site 4 件（0x4d91f1、0x5f71b5、0x5f769d、0x65a8f0）`[確定(命令)]`:
  - 0x6ae4e6 で TESSound* 引数、0x6ae507/0x6ae529 の flags で type を構成（§2）
  - `0x6ae571-0x6ae587 call 0x6ac610`（path=form+0x28 の FNAM 直接、prefix は 0x6ac610 側）
  - `0x6ae5a4-0x6ae5e1` start/stop/static、`0x6ae608-0x6ae636` min/max、`0x6ae63b-0x6ae657` 位置設定（3D のとき）
  - `0x6ae667-0x6ae6c5` frequency adjustment を `1 + freqAdjust/200` にして 0x6b6b20 へ
  - `0x6ae6ca-0x6ae6df call 0x6ab540` で再生、最後に 4B box 返却
- `0x6b7190`→`0x6ab540`（再生ゲート本体）`[確定(命令)]`:
  - 0x6ab551-0x6ab55f: `[AM+0x300]` を formID で検索、未登録なら return
  - 0x6ab570: `cmp byte [0xb16178],0`（bSoundEnabled）
  - 0x6ab57f: `call 0x6b7050`（時刻・曜日/マスクゲート。0 なら return 0x80004005）
  - 0x6ab595-0x6ab59e: `[wrapper+0x3c]` 音量スケールで 0x6b6f20
  - 0x6ab5a3-0x6ab5d1: `[AM+0xa4]!=0` のとき type&0x21==0 のサウンドを保留（type|=0x10/0x200 にして return）
  - 0x6ab5d4-0x6ab616: `[AM+0xa5]`（水中）と type&0x20、`fUnderwaterFrequencyDelta` 0xb161b8 で 0x6b6b90/0x6b6b20 により周波数変更、type&0x1000 なら打切り
  - 0x6ab61c-0x6ab6b7: type bit1(0x2) のとき 3D 距離カリング（§5-b）
  - 0x6ab6bc-0x6ab6df: type&0x10 または第2引数が非 0 なら type|=0x10 で 0x6b6e60(1)、そうでなければ 0x6b6e60(0)

### 3-c. 地域音（REGN）とセルロードの結びつき

**セル切替時**（`0x667600` 付近の PlayerCharacter 側セル変更処理）`[確定(命令)]`:

```text
667638: call 0x6ecc80             ; [player+0x40] = 現在セル
667640: cmp ebx,eax
667642: je 0x667bc2               ; 同一セルなら何もしない
...
6677a9: lea ecx,[edi+0x6ec]
6677af: call 0x4526e0             ; プレイヤーの地域音リストを全解放
...
66785f: mov ecx,edi / call 0x4a7330  ; リージョンデータ条件評価
667872: mov ecx,[ebx+0x18]
667875: push 0x7
667877: call 0x4a4460             ; type 7 (Sound) の region data entry 取得
667880: lea esi,[eax+0xc]         ; RDSD ノードリスト
667887: mov eax,[esi] / test eax
667891: push eax
667892: add ecx,0x6ec             ; player+0x6ec のリストへ
667898: call 0x446cb0             ; RDSD ノードポインタを push
66789d: mov esi,[esi+4]           ; 次のリストノード
```

- `0x667650..0x66765a` で `target cell==0` チェック、`0x6677b4 push 1; mov ecx,ebx; 0x6677b8 call 0x4c9b40` の戻りが 0 なら地域音を収集しない（`0x4c9b40: 0x4c9b62 test byte [ecx+0x24],1; 0x4c9b66 je ...; 0x4c9b68 xor eax,eax` で **Interior フラグ cell+0x24 bit0 が立つと即 0 を返す**）。つまり **屋外セルでのみ REGN の RDSD が player+0x6ec に積まれる** `[確定(命令)]`
- `0x667bb7` の別出口でも `0x4526e0` により `player+0x6ec` をクリア `[確定(命令)]`
- `0x4c97f0` も同じ `cell+0x24 bit0` を返す（`0x4c97f0 mov al,[ecx+0x24]; and al,1; ret`） `[確定(命令)]`
- リスト構造は `0x446cb0` が `[ecx]` に先頭値、`[ecx+4]` に 8B ノード `{item,next}` を連ねる方式（0x446cc1 alloc 8） `[確定(命令)]`

**毎フレームの地域音処理**（`0x6ae860` AudioManager::Update の 0x6aeec4 以降）`[確定(命令)]`:

```text
6aeec4: mov ecx,[0xb333c4]        ; PlayerCharacter
6aeeca: lea ebx,[ecx+0x6ec]      ; 地域音リスト
6aeed5: call 0x6ecc80             ; 現在セル
6aeee2: ... call 0x6ecc80
6aeeed: mov ecx,eax / call 0x4c97f0 ; cell+0x24 bit0 = Interior?
6aeef4: test al,al / jne 0x6af317 ; 屋内なら地域音処理を全部スキップ
6aef01: mov eax,[0xb33ea0]        ; now tick
6aef0c: cmp eax,0x1f4             ; 500ms スロットル ([AM+0xc8])
6aef11: jle 0x6af317
6aef5e: fld qword 0xa771c8        ; 0.09375 = 24h/256
6aef64: fld [esp+0x14]            ; [ [0xb333a0]+0x5c ]+0xd0 現在時刻(h)
6aef72: mov edi,[ebp+0]           ; RDSD node -> TESSound*
6aef75: movzx eax,[edi+0x43]      ; startTime
6aef79: movzx ecx,[edi+0x42]      ; stopTime
6aef89: mov ecx,[ebp+4]           ; fieldA
6aefaa: test BYTE [eax+0x53],cl   ; 状態オブジェクトのマスクと AND
6aefad: jne 0x6aefbb
6aefaf: ... 次のノードへ (0x6af30b -> 0x6aef68)
```

- 時刻判定（0x6aef5e〜0x6af054）: `startTime*0.09375` と `stopTime*0.09375` の循環区間を現在時刻 `[[0xb333a0]+0x5c]+0xd0` と比較。差分の絶対値が `0xa771f0`(=f32 0.09375) 未満なら区間判定をスキップして許容 `[確定(命令)]`
- fieldA マスク: `0x6aef8c-0x6aefb6` で `fieldA != 0 && [obj+0x10] != 0 && ([obj+0x10]+0x53 & fieldA_low8)==0` ならその音をスキップ `[確定(命令)]`。`[obj+0x10]+0x53` の意味ラベルは `[未確定]`（天候/時間帯マスク等の候補）
- 分岐（§2）:
  1. `flags&0x40 && flags&0x10` → `0x6af0a0 push 0x1011` で 2D アンビエント生成。既存再生中なら wrapper+0x34 に fieldA 下位 word を書き、`0x6b7050` が真なら 5000ms フェードイン `0x6ab8d0(id,0,0x1388)`（0x6af0f4-0x6af108）。`0x6af09b` のガードは `0x6aca40`（既存再生確認）
  2. `flags&0x40` のみ → 0x6af19d `push 0x1101`（type bit0=2D）
  3. `flags&0x10` のみ → 0x6af11f でスキップ
  4. どちらも無し → `0x6af1a4 push 0x1102`（type bit1=3D）
- 3D（0x1102）再生条件（0x6af138〜0x6af2d5）`[確定(命令)]`:
  - 確率: `p = (int)fieldB / 10000000.0 * 0.5`（`fild [ebp+8]; fdiv qword 0xa771e8=1e7; fmul qword 0xa2faa0=0.5`、0x6af138-0x6af156）
  - `rand()`（0x47df80）を `32767.0`（0xa3d5a8）で割った値と比較し、`p <= rand/32767` ならスキップ（`0x6af170 fld p; fcompp; test ah,0x41; jne 0x6af2ee`）
  - 位置は `0x6af1d2-0x6af2d0`: プレイヤー位置の vtable+0x174 → `0x6b7c20` 系 + `0x507010` + `0x47df80` の乱数でオフセット（定数 0xa3f470=500.0、0xa771e0=700.0、0xa3b1b8=256.0）を加算し `0x6b7360`（0x6acbf0 経由で wrapper+0x20..28 と 3D 位置設定）へ `[確定(命令)]`
  - `0x6af2d5 push 0; call 0x6b7190` で再生し、box を解放
- 2D アンビエントの既存 wrapper 再利用経路: `0x6af0ad-0x6af0c5 call 0x55e000` で `[AM+0x300]` から取得、`0x6af0c7 movzx eax,WORD [ebp+4]; mov [ebp+0x34],eax` で fieldA 下位 16bit を wrapper+0x34 に保存 `[確定(命令)]`

**時刻・マスクゲート `0x6b7050`**（0x6ab540 と 0x6af0d4 から呼ばれる）`[確定(命令)]`:
- `0x6b7050 mov eax,[0xb333a0]; mov eax,[eax+0x5c]; test eax,eax; je 0x6b710e (return 1)`
- `0x6b7064 mov edx,[ecx+0x34]`（wrapper+0x34）。非 0 かつ `[eax+0x10]!=0` のとき `0x6b7072 test BYTE [esi+0x53],dl` が 0 なら `0x6b7105 return 0`
- `0x6b707b fld DWORD [eax+0xd0]`（現在時刻）と wrapper+0x2c/+0x30（start/stop）を比較。`fabs(stop-start) < 0.09375` なら常時再生（0x6b7099-0x6b70a8）。それ以外は通常区間/日跨ぎ（start>stop）の循環比較（0x6b70aa-0x6b7114） `[確定(命令)]`

---

## 4. ファイルパス解決（拡張子・Voice/Sound・BSA）

`0x6ac610(AM, out**, path, type, formID)`（0x6ac610-0x6ac9e7）がパス解決の中核 `[確定(命令)]`:

1. **前置**: `0x6ac6e5 call 0x9864d9(path,"data",3)` が 0（"data" 一致）、または `0x6ac705 call 0x9864d9(path,".\data",5)` が 0 なら前置しない（0x6ac703/0x6ac717 → 0x6ac770）。どちらも不一致なら `0x6ac724` で `0xa7712c="data\sound\"` をバッファにコピーし（0x6ac738-0x6ac76a）後ろへ path を連結 `[確定(命令)]`
2. **大小文字変換**: 0x6ac790-0x6ac7a4 で 1 文字ずつ `0x984e85` を通して書き戻す（当該関数の正式名は未同定。`voice` 検索を小文字で行う前の正規化） `[確定(命令)]`
3. **Voice 判定**: `0x6ac7ac push 0xa77190("voice"); push path; call 0x9840e0`（strstr） `[確定(命令)]`
   - ヒット時（`0x6ac7ea`）: `0x6ac7f7 call 0x6a9e00`（MP3 ローダ系。失敗時 0x6ac826/0x6ac855 で `0x6aabd0` WAV mmio へフォールバック）
   - `0x6a9e00` は `0x6a9e7d push 0xa77090(".wav"); push path; call 0x9840e0` で `.wav` を見つけると `0x6a9e91-0x6a9e99` で `+1..+3` を `m,p,3` に書き換えて **`.mp3` に差替え**、`0x748160`（[0xb27e50] 経由の存在確認。既定 0x748170 が 0x747c70 でパスオブジェクト構築）で存在チェック。見つからなければ `0x6a9ec1` で `"MP3 file '%s' not found"`（0xa77078）、フォーマット不可なら `0x6aa11c` で `"MP3 file '%s' is not compatible with current decoder."`（0xa77010）を出す `[確定(命令)]`
   - 別経路の Voice ディレクトリ: 0x52e5b9 / 0x52e60c が `0xa54e40="Data\Sound\Voice"` を push し、性別文字列 0xa54e54/0xa54e58 と `0x52e1e0` でボイスパスを組み立てる `[確定(命令)]`。BSA の実体も `sound\voice\oblivion.esm\<race>\<gender>\*.mp3`（+ `.lip`） `[確定(データ)]`
4. **末尾 `\` のディレクトリ FNAM**（`fx\ui\menu\tabs\` 等）:
   - `0x6ac89e-0x6ac8b5`: パス末尾が `0x5c`('\\') なら `0x6ac8be call 0x6a9cd0` `[確定(命令)]`
   - `0x6a9cd0`: パスの後ろへ `0xa5215c` の 6 バイト `"*.wav\0"` を追記（0x6a9d18-0x6a9d27） `[確定(命令)]`
   - `0x6a9d11 cmp byte [0xb04460],0`（= `bInvalidateOlderFiles:Archive`、文字列 0xa362f8、既定値 1） `[確定(命令+データ)]`
     - `==0`: `0x6a9d35 call 0x42ddf0`（BSA マネージャ `[0xb338e0]/[0xb338e4]` を参照する検索; 0x42de89/0x42ded4）
     - `!=0`（既定）: `0x6a9d61 call 0x431970` でワイルドカード列挙（内部で `0xa2812c=FindFirstFileA` を 0x431a32 で使用）→ リストを数え（0x6a9d71-0x6a9d80）、`0x6a9d86 call 0x47df80` の `rand() % count` で 1 件選択（0x6a9d90 `div esi`）→ 0x6a9da0-0x6a9dac で選択ファイル名をパスバッファへコピー → リスト解放 `[確定(命令)]`
     - これが `fx\ui\menu\tabs\` の 3 wav から **一様ランダムに 1 件選ぶ**実装（v918 の未確認項目に対応） `[確定(命令)]`
5. **拡張子の付与**:
   - ディレクトリ FNAM: `*.wav` ワイルドカードで `.wav` ファイルを列挙（上記）
   - ファイル名 FNAM（拡張子なし）: 個別の `.wav` 自動付与は `0x6ac610`/`0x6aabd0` には無く、FNAM 側に拡張子を含む（例 `AMBRitualGateKeeperCreationCACHE` の FNAM は `fx\ambient\ritualgatekeeper\amb_ritualgatekeeper_creation.wav`） `[確定(データ)]`。0x6a9e00 は `.wav`→`.mp3` の差替えのみ行う
6. **WAV ロード `0x6aabd0`**:
   - `0x6aac2d mov edx,[0xb33a04]`（VFS/アーカイブ系グローバル）。まず与えられたパス `esi` のまま `[edx]` vtable+4 を `push -1,0,0,esi` で呼び（0x6aac50-0x6aac62）、成功（eax!=0）なら `0x6aad06` へ分岐して **そのパスのまま** `mmioOpenA` を呼ぶ
   - 失敗時（eax==0）のみ、`0x6aac6e-0x6aacc8` で `"data\sound\"`（0xa7712c）をバッファへコピーしてパスを連結し、vtable+4 を再試行（0x6aacd0-0x6aace7）、成功時に `mmioOpenA` へ渡す。両方失敗なら 0 を返す（0x6aad7d）
   - `0x6aad14 call DWORD PTR [0xa282d8]` = **WINMM.dll!mmioOpenA**（IAT 実測）で開き、`0x6aad30` `call [0xa282d4]`（mmioDescend, 0x109）、`0x6aad4e 'fmt '`（`0x20746d66`）チャンク、`0x6aad6c cmp WORD [esp+0x3c],1`（モノラル要求）、`0x6aad8e` `call [0xa282c8]`（mmioAscend）、`0x6aada1 'data'`（`0x61746164`）チャンクを検証 `[確定(命令)]`
   - 読み出しは `0x6aafac call [0xa282e0]`（mmioGetInfo）/ `0x6aafd8 call [0xa282d0]`（mmioAdvance）、終了時に `0x6aad77 call [0xa282cc]` = mmioClose `[確定(命令)]`
   - 3D 指定（type bit1）でチャンネル数 >1 のとき `0x6aaf4a push 0xa770ec` = `"Attempting to play %i channel sound \"%s\" in 3D (must be mono)"` を出力（0x6aaf36-0x6aaf54） `[確定(命令)]`
7. **DirectShow / MP3 ストリーム（音楽用）**: `CoCreateInstance(CLSID_FilterGraph 0xa78fb4, IID_IGraphBuilder 0xa78f64)` は 0x6ab358/0x6acf38 等（`0x6ab1??`/`0x6acd10`）にあり、楽曲（`Music\*.mp3`）用。効果音/UI/Voice の DirectSound 経路とは別 `[確定(命令)]`
8. **BSA 参照**: `Oblivion - Sounds.bsa` は `sound\fx\...` の全 WAV を内包し、VFS 側 `0x748160`（`0x748170` 既定実装、0x747c70 でパスオブジェクト生成）や `0x42ddf0`/`0xb33a04` がアーカイブを解決する。詳細な BSA ハッシュ探索内部は本便では追っていない `[部分確定]`

---

## 5. 3D 減衰・距離カリング・遮蔽・室内外

### 5-a. min/max 距離と rolloff

- `0x6ae2d1-0x6ae307`（0x6ae0a0）: `max = byte[form+0x39] * 100`（`imul eax,0x64`）、`min = byte[form+0x38] * 5`（`lea ecx,[eax+eax*4]`）。両方非 0 のときだけ `0x6b6c60` を呼ぶ `[確定(命令)]`
- `0x6b6c60`:
  - `0x6b6c68 test al,0x1; jne skip`（2D は無視）、`0x6b6c70 test al,0x2; je skip`（3D のみ）
  - 第1距離（min）を `fdiv QWORD [0xa77238]`（=69.98999786）して `vt+0x44` に設定（0x6b6c83-0x6b6cae、負/0 なら 1.0 を渡す 0x6b6cb2-0x6b6cbf）
  - 第2距離（max）を `/69.99` して `vt+0x40` に設定（0x6b6cc1-0x6b6cef、0 以下なら `0xa6d1e8`=1.0 を渡す 0x6b6d21-0x6b6d2d）
  - `0x6b6cf1-0x6b6d13`: max（arg2）を切り捨てて `[wrapper+0x38] = trunc(max)` に保存（距離カリング閾値） `[確定(命令)]`
  - つまり `min_m = min_byte*5/69.98999786`, `max_m = max_byte*100/69.98999786`
- ctor `0x6b6dc0` で `[wrapper+0x38]=0x3b9aca00`（1e9）初期化（0x6b6e19） `[確定(命令)]`
- リスナー `AM+0x78`（`IDirectSound3DListener`, IID 0xa78e84, QI 0x6abe93-0x6abe9d）:
  - rolloff は `0x6abec6-0x6abf21`: `fDSoundRolloffFactor`（`0xb161d8`、既定 4.0）を読み、`0xa31c80=10.0` 超なら 10.0 にクランプ、負なら 1.0 に補正し、vtable+0x3c へ設定 `[確定(命令)]`
  - 毎フレーム `0x6ae860` の 0x6aea5e-0x6aeb03: リスナー位置 `AM+0x80/0x84/0x88` を `/69.99` して `vt+0x38`、向き `AM+0x8c..0xa0` を `vt+0x34`、最後に `vt+0x44` Commit `[確定(命令)]`
  - ctor で `vt+0x38` に `0xa32048=FLT_MAX` を 3 つ入れる（0x6abea7-0x6abec4） `[確定(命令)]`

### 5-b. 距離カリング（ソフトウェア）

- `0x6ab625-0x6ab6b7`（0x6ab540）と `0x6ab798-0x6ab82a`（0x6ab6f0）、および `0x6af3da-0x6af4b8`（0x6ae860 のサウンド走査ループ）が同型 `[確定(命令)]`:
  - ガード: `0x6ab61c test BYTE [esi],0x2`（type bit1=3D）— 2D はここを丸ごとスキップ
  - `0x6ab625-0x6ab680`: `dx = wrapper+0x20 - AM+0x80`, `dy=+0x24 - AM+0x84`, `dz=+0x28 - AM+0x88`、`dx²+dy²+dz²` を作り `0x6ab688 call 0x982c30` で `sqrt`
  - `0x6ab691-0x6ab6a9`: `fild [wrapper+0x38]`（max 閾値）と `fcompp`。距離 > 閾値なら `al=1`（`0x6ab6ae`） `[確定(命令)]`
  - `0x6ab6b4-0x6ab6b7`: `0x6b7130(wrapper, outOfRange)`
  - `0x6b7130`: `outOfRange!=0` なら `[wrapper+0x4a]=1`, `[wrapper+0x46]=0x2710`（-100dB）にして 0x6b6f20 で音量再適用（0x6b713b-0x6b715f）。`0` なら `+0x4a=0`, `+0x46=0` に戻す（0x6b714c-0x6b716d） `[確定(命令)]`
- `0x6ae860` のループでは `0x6af45e cmp byte [0xb333b8],0`（SetSceneIsComplex ラッチ: 0x50e9d0 が設定、0x40dbcb で毎フレーム 0 クリア）が非 0 かつ `type&0x4==0` なら閾値を `×0.25`（`0xa3c770=0.25`）に縮める（0x6af45e-0x6af47a）。同ラッチ時、`type&0x1000` のサウンドは `type|=0x100` にして `0x6b6ac0` で停止する（0x6af558-0x6af573） `[確定(命令)]`

### 5-c. 遮蔽・リバーブ・ドップラー・室内外

- 今回辿った再生経路（`0x6ab540` / `0x6ab6f0` / `0x6ae0a0` / `0x6ae4b0` / `0x6ae860`）に **レイキャスト（線分交差）や遮蔽テーブル参照の命令は無い**。距離減衰は DS3D の min/max/rolloff + ソフトウェアの `dist > max` ミュート（+0x46/+0x4a）で行う `[確定(命令)]`
- 残響/EAX/ドップラー設定はこれらの経路に無い（`AM+0x78` リスナー ctor で設定するのは rolloff と初期位置のみ、0x6abe93-0x6abf21） `[確定(命令)]`。音源速度（SetVelocity 相当）も確認した範囲では設定していない `[部分確定]`
- ソフトウェア減衰加算: wrapper `+0x44` = SNDX static attenuation（0x6a90a0 が `mov [ecx+0x44],ax; call 0x6b6f20`）、`+0x46` = フェード/距離ミュート（0x6a90c0 が `mov [ecx+0x46],ax`）、`+0x48` = ctor 既定 `trunc(2.0([0xb23c58])*100)=200`（0x6b6e21-0x6b6e3a）。`0x6b6f20` で `mB = trunc(2000*log10(max(scale,1e-5))) - [+0x44] - [+0x46] - [+0x48]`、`[-10000,0]` クランプで `vt+0x3c` に設定（0x6b6fa2-0x6b7025） `[確定(命令)]`
- 室内外: 地域音は `0x6aeed9-0x6aeef6` で `cell+0x24 bit0`（Interior）ならスキップ。セルロード時も `0x6677b4-0x6677b8 call 0x4c9b40` が Interior で 0 を返し RDSD を積まない（§3-c）。個別 3D 効果音自体に室内外の追加分岐は見つからない `[確定(命令)]`
- 水中: `AM+0xa5` と type&0x20、`fUnderwaterFrequencyDelta`（0xb161b8）で `0x6b6b90/0x6b6b20` による周波数補正、type&0x1000 で再生打切り（0x6ab5d4-0x6ab616、0x6aee03 付近の予約処理） `[確定(命令)]`

---

## 6. 音声ファイル形式と BSA 内所在（一覧のみ）

BSA TOC を Python で読取（ファイルデータの抽出・変換はしていない）`[確定(データ)]`:

| BSA | version / archiveFlags / fileFlags | files | 内訳 |
|---|---|---|---|
| `Oblivion - Sounds.bsa` | 103 / 0x713 / 0x8 | 1533 | 全 1533 が `.wav`、全て `sound\` 配下（`sound\fx\npc` 500, `sound\fx\ambient` 334, `sound\fx\fst` 171, `sound\fx\phy` 107, `sound\fx\wpn` 85, `sound\fx\doors` 80 等） |
| `Oblivion - Voices1.bsa` | 103 / 0x703 / 0x10 | 33198 | `.mp3` 16603 / `.lip` 16595、`sound\voice\oblivion.esm\<race>\<gender>` |
| `Oblivion - Voices2.bsa` | 103 / 0x703 / 0x10 | 44582 | `.mp3` 22295 / `.lip` 22287、同上 |
| `DLCShiveringIsles - Sounds.bsa` | 103 / 0x703 / 0x8 | 499 | 全 `.wav`、`sound\fx\...`（`fx\ambient\regions\birds\mania\am` 18 wav 等） |
| `DLCShiveringIsles - Voices.bsa` | 103 / 0x703 / 0x10 | 19089 | `.mp3` 9548 / `.lip` 9541 |
| `Oblivion - Misc.bsa` | 103 / 0x703 / 0x1a4 | 115 | XML/SCC/TXT 等（音声なし） |
| `Knights.bsa` | 103 | 4810 | `.mp3` 2279 / `.lip` 2275 / `.wav` 39 / その他 |
| DLC 群 | 103 | 49-388 | 各 DLC の `.wav` / `.mp3` を含む |

- archiveFlags に `files_compressed(0x4)` は立っていない（`0x713 & 4 == 0`, `0x703 & 4 == 0`）`[確定(データ)]`
- 形式根拠: 効果音/UI/地域音は `.wav` を WINMM `mmioOpenA`〜`fmt `(`0x20746d66`)/`data`(`0x61746164`) チャンク読取（0x6aabd0、§4-6）。Voice は `.mp3` を 0x6a9e00 系で読む。`.lip` は音声ではなくリップシンクデータ `[確定(命令+データ)]`
- `sound\fx\ui\menu\tabs` の実体: `ui_menu_tab_01.wav` (175660B, offset 0xae142b3)、`ui_menu_tab_02.wav` (172828B, offset 0xae3f0df)、`ui_menu_tab_03.wav` (176172B, offset 0xae693fb) `[確定(データ)]`
- `DLCShiveringIsles - Sounds.bsa`: `sound\fx\ambient\regions\birds\mania\am` に `ambr_bird_mania_am_01.wav` 等 18 ファイル（例 01=140690B offset 0x8841049） `[確定(データ)]`

---

## 7. 陰性対照（UI 音 vs 3D 効果音）

| 項目 | UI 音: `UIMenuTabs` (0x0017D40A) | 3D 地域音: `AMBRBirdManiaAM01` (0x00067D93) |
|---|---|---|
| ESM FNAM | `fx\ui\menu\tabs\` | `fx\ambient\regions\birds\mania\am\` |
| SNDX | min=0 max=0 freq=3 flags=0x21 static=1542 stop=0 start=0 | min=60 max=20 freq=4 flags=0x01 static=1145 stop=107 start=54 |
| 入口 | id5 `0x57df44` → `0x6ade50`（名前検索）→ `0x6b7190` → `0x6ab540` | REGN RDSD → `0x6ae860` 地域ループ → `0x6af1a4` `0x6ae0a0(formID, 0x1102, 0)` → `0x6b7190` → `0x6ab540` |
| type | 0x121（bit0=2D、bit1 無し） | 0x1102（bit1=3D、bit0 無し） |
| 3D 位置/距離 | `0x6b6c60` は type bit0 で skip。`0x6ab61c test [esi],2` 不成立で距離計算を丸ごとスキップ | `0x6ae307 call 0x6b6c60`: min=60*5=300 → /69.99≈4.29、max=20*100=2000 → /69.99≈28.58、閾値 `wrapper+0x38=2000`。`0x6ab625` で距離計算、2000 超で 0x6b7130→+0x46=0x2710 (-100dB) |
| 時刻/マスク | 0x6b7050 は wrapper+0x34=0, start=stop=0 で即許可 | 0x6aef75-0x6af054 で start=54*0.09375≈5.06h〜stop=107*0.09375≈10.03h を判定、fieldA=3 のマスク判定、fieldB=2,000,000 → p=0.1 > rand/32767 で再生 |
| ファイル解決 | 末尾 `\` → `*.wav` ワイルドカード → `rand()%3` で 3 wav から選択 → 0x6aabd0 | 末尾 `\` → `*.wav`（DLCShiveringIsles - Sounds.bsa の 18 wav から同様に選択） |
| flags 分岐 | `0x6ade50` は flags 非参照（type 0x121 固定） | flags 0x40/0x10 分岐（0x6af054-0x6af132）と 3D 時 0x1102、fieldB 確率 |

- 経路の別: UI は `0x57de50` の jump table → 名前解決 `0x447490`/`0x6ade50` で **FormID を経由せず** 名前から TESSound を引き、再生フラグ 0 と type 0x121 を固定で渡す。地域 3D は REGN の FormID を `0x4473f0` で解決して player+0x6ec のリストに積み、`0x6ae860` の時刻/マスク/確率/位置計算を通って `0x6ae0a0(type=0x1102)` へ入る。減衰は 0x1102 側だけ DS3D min/max + ソフトウェア距離カリングが有効、0x121 側は無効 `[確定(命令)]`
- 実データでも `UIMenuTabs` は min/max=0（距離情報なし）＋flags=0x21、`AMBRBirdManiaAM01` は min=60/max=20＋flags=0x01（3D）で整合 `[確定(データ)]`

---

## 8. 停止条件・未確認

該当・部分該当:

- **SOUN flags の正式な意味ラベル**: ビットごとの分岐先と効果は実命令で確定（§2）。ただし 0x02/0x20/0x80 は音声系の分岐に現れず、CS 上のフラグ名・0x01 の意図（両経路同一計算）は未確定。推定で埋めず `[未確定]` とする。
- **BSA 検索内部**: 0x6a9cd0/0x431970/0x42ddf0 のアーカイブハッシュ探索そのものは追跡せず、TOC の存在と VFS/FindFirstFileA 参照まで確認 `[部分確定]`。
- **Voice の MP3 デコーダ内部**: 0x6a9e00→0x6b45c0→0x6b1d40 の独自/内部デコーダ実装はトレースせず（ストップ条件「独自コーデック」に相当するため仕様所在のみ記載: 0x6a9e00, 0x6b45c0, 0x6b1d40, 0x6b5820）。WAV 系の要求経路（UI/効果音/REGN）は mmio で確定済み。
- **未確認**: `[ [0xb333a0]+0x5c ]+0x10` の `+0x53` バイトおよび fieldA マスクの意味ラベル、0x6ae673 の flags&0x01 分岐が同一命令列になる理由、Voice 再生のランダム/位置設定の全呼出元（0x52e1e0 の先は未追跡）。

## 9. 参照コマンド（read-only）

```text
# ESM record type parse (header 20B + GRUP header 20B; SOUN 1140, REGN 211, SNDR 0)
python3 - <<'EOF'  # /mnt/d/re/Oblivion.esm を GRUP 再帰走査（本文 §1 の値を出力）
...
EOF

# BSA TOC parse (directories_named/files_named 対応、データ抽出なし)
# Oblivion - Sounds.bsa: 1533 files, all .wav, sound\fx\ui\menu\tabs\{ui_menu_tab_01..03}.wav

# objdump 確認例
python3 /tmp/opencode/v970.py 6ae0a0 6ae370
python3 /tmp/opencode/v970.py 6ae4b0 6ae720
python3 /tmp/opencode/v970.py 6ae860 6af600
python3 /tmp/opencode/v970.py 6ac610 6ac9f0
python3 /tmp/opencode/v970.py 6b6c60 6b7175
```
