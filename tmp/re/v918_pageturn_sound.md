id: v918
title: v918 — BookMenu page-turn クリック音（#268）
claim: book_menu.xml:23: <user8> 5 </user8>（コメント: clicksound for turning pages - used by code for scrollwheel movement）[確定(命令)]
status: confirmed
kind: 確定
targets: 0x57de50, 0xfbb, 0x6ade50, 0x57e0c0, 0x6ab540, 0x599AD0, 0x6b7190, 0xFE5, 0x57e0bf, 0x5992c0, 0xa68ee0, 0x57fc27
evidence: 確定(命令), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0xFE5, status: hypothesis, text: "- したがって prev / next の `clicksound`（trait `0xFE5`）は **5.0**。`[確定(命令)]`"}
  - {target: 0x57fc27, status: hypothesis, text: "### 1-b. クリックハンドラ（`0x57fc27`〜`0x57fc4d`）"}
  - {target: 0xfe1, status: hypothesis, text: "57fc27: cmp eax,0xfe1                 ; clicked ?"}
  - {target: 0xfe5, status: hypothesis, text: "57fc32: push 0xfe5"}
  - {target: 0x588bd0, status: hypothesis, text: "57fc39: call 0x588bd0                 ; GetFloat(clicksound)"}
  - {target: 0x9828c0, status: hypothesis, text: "57fc3e: call 0x9828c0                 ; float -> int (f2i)"}
  - {target: 0x57fc50, status: hypothesis, text: "57fc45: je 0x57fc50                   ; 0 なら音を鳴らさずスキップ"}
  - {target: 0x57de50, status: hypothesis, text: "57fc48: call 0x57de50                 ; sound id 再生ディスパッチャ"}
  - {target: 0x4, status: hypothesis, text: "57fc4d: add esp,0x4"}
  - {target: 0x57de50, status: hypothesis, text: "- `clicksound` が 0/未設定なら `0x57de50` は呼ばれない。`[確定(命令)]`"}
  - {target: 0x57de50, status: hypothesis, text: "### 1-c. 再生ディスパッチャ `0x57de50`"}
  - {target: 0xb33398, status: hypothesis, text: "57de50: mov eax,ds:0xb33398"}
  - {target: 0x24, status: hypothesis, text: "57de55: mov ecx,[eax+0x24]            ; SoundManager 存在チェック"}
  - {target: 0x57e0bf, status: hypothesis, text: "57de5a: je 0x57e0bf                   ; 無ければ即 ret"}
  - {target: 0x4, status: hypothesis, text: "57de60: mov eax,[esp+0x4]             ; 引数 = sound id"}
  - {target: 0x23, status: hypothesis, text: "57de67: cmp eax,0x23                  ; 1..36 (0x24 個)"}
  - {target: 0x57e0bf, status: hypothesis, text: "57de6a: ja 0x57e0bf"}
  - {target: 0x57e0c0, status: hypothesis, text: "57de71: jmp DWORD PTR [eax*4+0x57e0c0] ; jump table"}
  - {target: 0x57e0c0, status: hypothesis, text: "- jump table `0x57e0c0`、36 entry、index = `id - 1`。`[確定(命令)]`"}
  - {target: 0x57df44, status: hypothesis, text: "- **id 5** → table[4] = `0x57df44`:"}
  - {target: 0x1, status: hypothesis, text: "57df44: push 0x1"}
  - {target: 0x121, status: hypothesis, text: "57df46: push 0x121"}
  - {target: 0xa68ee0, status: hypothesis, text: "57df4b: push 0xa68ee0                 ; \"UIMenuTabs\""}
  - {target: 0x57e09a, status: hypothesis, text: "57df50: jmp 0x57e09a"}
  - {target: 0x6ade50, status: hypothesis, text: "57e09a: call 0x6ade50                 ; 名前解決（SOUN record lookup）"}
  - {target: 0x57e0be, status: hypothesis, text: "57e0a3: je 0x57e0be"}
  - {target: 0x0, status: hypothesis, text: "57e0a5: push 0x0"}
  - {target: 0x6b7190, status: hypothesis, text: "57e0a9: call 0x6b7190                 ; 再生（内部で 0x6ab540）"}
  - {target: 0x6b73e0, status: hypothesis, text: "57e0b0: call 0x6b73e0                 ; 解放系"}
  - {target: 0x401f20, status: hypothesis, text: "57e0b6: call 0x401f20                 ; delete"}
  - {target: 0x4, status: hypothesis, text: "57e0bb: add esp,0x4"}
  - {target: 0x57de50, status: hypothesis, text: "- 再生関数チェーン: `0x57de50` → `0x6ade50` → `0x6b7190` → `0x6ab540`。`[確定(命令)]`"}
  - {target: 0x6ade50, status: hypothesis, text: "- `0x6ade50` は文字列引数で `0x447490`（`[0xb06164]` の lookup → type byte `+0x4 == 0xa`）を引き、SOUN オブジェクトを得る。`[確定(命令)]`"}
  - {target: 0x57de50, status: hypothesis, text: "### 1-d. sound id 表全 36（`0x57de50` の jump table `0x57e0c0`）"}
  - {target: 0xa68ee0, status: hypothesis, text: "- したがって **BookMenu.user8 = 5 → `UIMenuTabs`（`0xa68ee0`）**。`ITMBookPageTurn` は id 6（`0xa68f60`）であり、5 とは別。`[確定(命令)]`"}
  - {target: 0x38b34, status: hypothesis, text: "- `Oblivion.esm` の `SOUN` record（offset `0x38b34` 付近）:"}
  - {target: 0x3c07d, status: hypothesis, text: "- 参考（id 6 `ITMBookPageTurn`）: ESM `SOUN`（offset `0x3c07d` 付近）`FNAM` = `fx\\itm\\book\\pageturn\\`。`[確定(命令)]`"}
  - {target: 0x595ef9, status: hypothesis, text: "- `0x595ef9`〜`0x595f18`（BookMenu 内）: `GetFloat(menuRoot, 0xB6=user8)` → `0x9828c0` f2i → 非0 なら `0x582160(0,1)`（InterfaceManager）経由で `0x57de50(id)`。`[確定(命令)]`"}
  - {target: 0x599AD0, status: hypothesis, text: "### 1-g. `0x599AD0` について（既存記述の訂正）"}
  - {target: 0x599ad0, status: hypothesis, text: "- `0x599ad0` は `0x57de50` ではなく、関数 `0x5992c0`（直前 `0x5992bf int3`）内部の `push 0xfbb` 命令アドレス。直後は `mov ecx,esi; call 0x58ced0`（SetString, trait `0xFBB` = user13 系の文字列更新）。`0x599ac7` で `0x48f6a0` の結果を渡している。**音再生関数ではない**。`[確定(命令)]`"}
  - {target: 0x599AD0, status: hypothesis, text: "- 既存 `v900_longrun_book_pilot.md:189` の「0x599AD0 set / 0x5A3DFC・0x5A4084 使用 / 0x58AD5E は名前登録」は、いずれも `0xFBB` 定数（`push 0xfbb`、`mov [esp..],0xfb6` ではなく `0xa...` 配列内の `0xfbb`、`push 0xfbb; push 0xa6a358; call 0x58a0a0`）を指しており、クリック音再生の本命 `0x57de50` / `0x57fc32` ではない。`[確定(命令)]`"}
  - {target: 0x57fc39, status: hypothesis, text: "- 実際の clicksound 受け側: `0x57fc39`（GetFloat 0xFE5）→ `0x57fc48 call 0x57de50`。`[確定(命令)]`"}
  - {target: 0xFE5, status: hypothesis, text: "- クリック時は `GetFloat(0xFE5)` が未登録で 0.0 になり、`0x57fc43 cmp eax,0; je 0x57fc50` で `0x57de50` を飛ばすので無音。`[確定(命令)]`"}
  - {target: 0x57fc32, status: hypothesis, text: "1. **同一値 5 の別 UI**: `container_menu.xml` の `cont_tabs_prev`（`:202-209`, `<clicksound>5</clicksound>` at 209）と `cont_tabs_next`（`:212-219`, 219 行）。同じハンドラ `0x57fc32`→`0x57de50(5)`→`UIMenuTabs` を指す。値 5 は「タブ音」であり、book 専用音ではない。`[確定(命令)]`"}
  - {target: 0x57de50, status: hypothesis, text: "- sound id 表（`0x57de50` の 36 entry jump table `0x57e0c0` + 文字列 36 本、および ESM の `SOUN` record `UIMenuTabs`）を特定できた。"}
  - {target: 0x57fc27, status: hypothesis, text: "- **停止条件には該当しない**（探索は `0x57fc27`〜`0x57fc4d`、`0x57de50`〜`0x57e0bf`、jump table `0x57e0c0`、`0x6ade50`、`0x6b7190`、`0x6ab540`、ESM `SOUN`、抽出 wav まで到達）。"}
  - {target: 0xa68ee0, status: hypothesis, text: "- prev/next の clicksound = BookMenu.user8 = 5 → `UIMenuTabs`（`0xa68ee0`）→ `0x6ade50` → `0x6b7190` → `0x6ab540`。`[確定(命令)]`"}
  - {target: 0x599AD0, status: hypothesis, text: "- `0x599AD0` は音再生関数ではなく、関数 `0x5992c0` 内の `push 0xfbb`（user13 系 SetString の直前）で、既存 canon の `0x57de50` とは別物。`[確定(命令)]`"}
  - {target: 0x5992c0, status: hypothesis, text: "- `0x5992c0` 関数の正式な役割名（BookMenu のどの更新処理か。呼び出し元 `0x59a3c3` / `0x59a4b1` / `0x59a4c4` / `0x59aee0` / `0x59b2fd` / `0x59b441` / `0x5bd4ed` までは確認、名前未同定）。"}
  - {target: 0x6ade50, status: hypothesis, text: "- SNDX と wav 選択規則を確定するなら、SoundManager の SOUN 読み込み・再生側（`0x6ade50` から `0x6ab540` の先）を追加調査する。"}
値表: claims.tsv#46824-46873, targets.tsv

# v918 — BookMenu page-turn クリック音（#268）

- 対象: `/mnt/d/re/Oblivion.exe`（read-only）、`/mnt/d/re/Oblivion.esm`（read-only）、`tools/BSAFileExtractor/extracted/menus/book_menu.xml`
- 制約遵守: `app/` 非編集、`renderer.cpp` / `ui_book_reader.cpp` / `text_renderer.*` 非接触、adb 未使用、commit 未実施、成果物は `tmp/re/` のみ

---

## 1. XML → ハンドラ → sound id 表

### 1-a. XML 側

- `book_menu.xml:23`: `<user8> 5 </user8>`（コメント: clicksound for turning pages - used by code for scrollwheel movement）`[確定(命令)]`
- `book_menu.xml:166-183`: `book_prev` の `<clicksound> <copy src="BookMenu" trait="user8"/> </clicksound>`（183 行）`[確定(命令)]`
- `book_menu.xml:234-247`: `book_next` の同じ `<clicksound>`（247 行）`[確定(命令)]`
- したがって prev / next の `clicksound`（trait `0xFE5`）は **5.0**。`[確定(命令)]`

### 1-b. クリックハンドラ（`0x57fc27`〜`0x57fc4d`）

```
57fc27: cmp eax,0xfe1                 ; clicked ?
57fc32: push 0xfe5
57fc37: mov ecx,edi
57fc39: call 0x588bd0                 ; GetFloat(clicksound)
57fc3e: call 0x9828c0                 ; float -> int (f2i)
57fc43: cmp eax,ebp                   ; ebp=0
57fc45: je 0x57fc50                   ; 0 なら音を鳴らさずスキップ
57fc47: push eax
57fc48: call 0x57de50                 ; sound id 再生ディスパッチャ
57fc4d: add esp,0x4
```

- `clicksound` が 0/未設定なら `0x57de50` は呼ばれない。`[確定(命令)]`

### 1-c. 再生ディスパッチャ `0x57de50`

```
57de50: mov eax,ds:0xb33398
57de55: mov ecx,[eax+0x24]            ; SoundManager 存在チェック
57de58: test ecx,ecx
57de5a: je 0x57e0bf                   ; 無ければ即 ret
57de60: mov eax,[esp+0x4]             ; 引数 = sound id
57de64: add eax,-1
57de67: cmp eax,0x23                  ; 1..36 (0x24 個)
57de6a: ja 0x57e0bf
57de70: push esi
57de71: jmp DWORD PTR [eax*4+0x57e0c0] ; jump table
```

- jump table `0x57e0c0`、36 entry、index = `id - 1`。`[確定(命令)]`
- **id 5** → table[4] = `0x57df44`:

```
57df44: push 0x1
57df46: push 0x121
57df4b: push 0xa68ee0                 ; "UIMenuTabs"
57df50: jmp 0x57e09a
57e09a: call 0x6ade50                 ; 名前解決（SOUN record lookup）
57e09f: mov esi,eax
57e0a1: test esi,esi
57e0a3: je 0x57e0be
57e0a5: push 0x0
57e0a7: mov ecx,esi
57e0a9: call 0x6b7190                 ; 再生（内部で 0x6ab540）
57e0ae: mov ecx,esi
57e0b0: call 0x6b73e0                 ; 解放系
57e0b5: push esi
57e0b6: call 0x401f20                 ; delete
57e0bb: add esp,0x4
57e0be: pop esi
57e0bf: ret
```

- 再生関数チェーン: `0x57de50` → `0x6ade50` → `0x6b7190` → `0x6ab540`。`[確定(命令)]`
- `0x6ade50` は文字列引数で `0x447490`（`[0xb06164]` の lookup → type byte `+0x4 == 0xa`）を引き、SOUN オブジェクトを得る。`[確定(命令)]`

### 1-d. sound id 表全 36（`0x57de50` の jump table `0x57e0c0`）

`[確定(命令)]`（各 handler の push 文字列アドレスを引いて文字列実体を読了）

```
id 1  UIMenuOK                   id 13 MenuStart
id 2  UIMenuCancel               id 14 UIMenuBracket
id 3  UIMenuPrevNext             id 15 UIMessageFade
id 4  UIMenuFocus                id 16 UIInventoryOpen
id 5  UIMenuTabs                 id 17 UIInventoryClose
id 6  ITMBookPageTurn            id 18 UIPotionCreate
id 7  UISpeechRollover           id 19 DRSLocked
id 8  UISpeechRotate             id 20 UIMessage
id 9  UIQuestNew                 id 21 UIMenuCancel
id 10 UIQuestUpdate              id 22 UIStatsSkillUp
id 11 UIMessage                  id 23 SPLEquip
id 12 MenuEnd                    id 24 ITMWelkyndStoneUse
                                 id 25 ITMScrollOpen
                                 id 26 ITMScrollClose
                                 id 27 ITMBookOpen
                                 id 28 ITMBookClose
                                 id 29 ITMTakeAll
                                 id 30 ITMIngredientNothing
                                 id 31 ITMIngredientDown
                                 id 32 ITMSoulTrap
                                 id 33 UIArmorWeaponRepairBreak
                                 id 34 ITMBoundDisappear
                                 id 35 ITMGoldUp
                                 id 36 UIItemEnchant
```

- したがって **BookMenu.user8 = 5 → `UIMenuTabs`（`0xa68ee0`）**。`ITMBookPageTurn` は id 6（`0xa68f60`）であり、5 とは別。`[確定(命令)]`

### 1-e. `UIMenuTabs` のファイル名（ESM SOUN record）

- `Oblivion.esm` の `SOUN` record（offset `0x38b34` 付近）:
  - `EDID` = `UIMenuTabs`
  - `FNAM` = `fx\ui\menu\tabs\`（末尾 `\` のディレクトリ指定）
  - `SNDX` = 12 bytes (`00 00 03 00 21 00 00 00 06 06 00 00`)
  `[確定(命令)]`
- 正典抽出物の該当ディレクトリ:
  - `tools/BSAFileExtractor/extracted/sound/fx/ui/menu/tabs/ui_menu_tab_01.wav`
  - `tools/BSAFileExtractor/extracted/sound/fx/ui/menu/tabs/ui_menu_tab_02.wav`
  - `tools/BSAFileExtractor/extracted/sound/fx/ui/menu/tabs/ui_menu_tab_03.wav`
  `[確定(命令)]`
- 参考（id 6 `ITMBookPageTurn`）: ESM `SOUN`（offset `0x3c07d` 付近）`FNAM` = `fx\itm\book\pageturn\`。`[確定(命令)]`
- `tabs/` 内の 3 wav のどれが再生されるか（ランダム選択の有無）は本便では未確定 → §未確認。`[部分確定]`（ディレクトリと 3 ファイルの存在まで）

### 1-f. BookMenu 側の scrollwheel 経路（同値の別入口）

- `0x595ef9`〜`0x595f18`（BookMenu 内）: `GetFloat(menuRoot, 0xB6=user8)` → `0x9828c0` f2i → 非0 なら `0x582160(0,1)`（InterfaceManager）経由で `0x57de50(id)`。`[確定(命令)]`
- XML コメント `user8=5 // clicksound for turning pages - used by code for scrollwheel movement` と整合。`[部分確定]`

### 1-g. `0x599AD0` について（既存記述の訂正）

- `0x599ad0` は `0x57de50` ではなく、関数 `0x5992c0`（直前 `0x5992bf int3`）内部の `push 0xfbb` 命令アドレス。直後は `mov ecx,esi; call 0x58ced0`（SetString, trait `0xFBB` = user13 系の文字列更新）。`0x599ac7` で `0x48f6a0` の結果を渡している。**音再生関数ではない**。`[確定(命令)]`
- 既存 `v900_longrun_book_pilot.md:189` の「0x599AD0 set / 0x5A3DFC・0x5A4084 使用 / 0x58AD5E は名前登録」は、いずれも `0xFBB` 定数（`push 0xfbb`、`mov [esp..],0xfb6` ではなく `0xa...` 配列内の `0xfbb`、`push 0xfbb; push 0xa6a358; call 0x58a0a0`）を指しており、クリック音再生の本命 `0x57de50` / `0x57fc32` ではない。`[確定(命令)]`
- 実際の clicksound 受け側: `0x57fc39`（GetFloat 0xFE5）→ `0x57fc48 call 0x57de50`。`[確定(命令)]`

---

## 2. scroll に prev / next が無いこと（book 専用）

- `book_menu.xml` の scroll 側は `book_background_scroll`（`book_menu.xml:278`〜）にあり、`book_prev`（166 行）/ `book_next`（234 行）は **book 側 `book_background` の子**だけに存在する。scroll 側に同名要素は無い。`[確定(命令)]`
- scroll 側の操作要素:
  - `book_scroll_up`（`book_menu.xml:375`）/ `book_scroll_down`（`:386`）: `<rect>` 5x5、`<xdefault>`/`<xup>`/`<xdown>` による clicked 連携のみで `<clicksound>` 無し。`[確定(命令)]`
  - `book_scroll_bar` は `vertical_scroll.xml` include（`:337`）。include 先の `<clicksound>3</clicksound>` は `vertical_scroll.xml:57,75,90,105,158` の 5 箇所（id 3 = `UIMenuPrevNext`）。`[確定(命令)]`
- よって prev/next の page-turn 音（user8=5 → `UIMenuTabs`）は book 専用。scroll は文字どおり別 include のクリック音 3 を使う。`[確定(命令)]`

---

## 3. take / exit に clicksound が無いこと（裏取り）

- `book_menu.xml` の `<clicksound>` は **183 行と 247 行の 2 箇所のみ**（`grep -n '<clicksound>'` の 2 件）。`[確定(命令)]`
- 以下はいずれも `<include src="button_short.xml"/>` を使うが、親要素にも include 先にも `<clicksound>` は無い:
  - `book_take`（`book_menu.xml:150-164`）
  - `book_exit`（`book_menu.xml:255-273`）
  - `book_scroll_exit`（`book_menu.xml:436-454`）
  - `book_scroll_take`（`book_menu.xml:456-474`）
  - `tools/BSAFileExtractor/extracted/menus/prefabs/button_short.xml` に `clicksound` は 0 件。`[確定(命令)]`
- クリック時は `GetFloat(0xFE5)` が未登録で 0.0 になり、`0x57fc43 cmp eax,0; je 0x57fc50` で `0x57de50` を飛ばすので無音。`[確定(命令)]`

---

## 4. 陰性対照

1. **同一値 5 の別 UI**: `container_menu.xml` の `cont_tabs_prev`（`:202-209`, `<clicksound>5</clicksound>` at 209）と `cont_tabs_next`（`:212-219`, 219 行）。同じハンドラ `0x57fc32`→`0x57de50(5)`→`UIMenuTabs` を指す。値 5 は「タブ音」であり、book 専用音ではない。`[確定(命令)]`
2. **同じ trait 名 user8 でも別の UI**: `vertical_scroll.xml:25` / `dialog_menu.xml:572` / `spellmaking.xml:249,343` の `<user8> 5 </user8>` は「同時表示件数」であり音ではない。同 prefab の `<clicksound>3</clicksound>` はリテラル 3（`UIMenuPrevNext`）。`user8=5` という数値自体が音を意味するわけではなく、BookMenu に限り `clicksound` が `BookMenu.user8` を参照している。`[確定(命令)]`
3. **id 6 との比較**: `ITMBookPageTurn` は id 6（`FNAM=fx\itm\book\pageturn\`）だが、抽出 menus の `<clicksound>` 実測値は `1/2/3/5/9` のみで 6 は 0 件。原作の book prev/next は 6 ではなく 5 を鳴らす。`[確定(命令)]`

---

## 停止条件判定

- sound id 表（`0x57de50` の 36 entry jump table `0x57e0c0` + 文字列 36 本、および ESM の `SOUN` record `UIMenuTabs`）を特定できた。
- **停止条件には該当しない**（探索は `0x57fc27`〜`0x57fc4d`、`0x57de50`〜`0x57e0bf`、jump table `0x57e0c0`、`0x6ade50`、`0x6b7190`、`0x6ab540`、ESM `SOUN`、抽出 wav まで到達）。

---

## 質問

- なし（#268 の一次資料を揃える調査。実装は別工程）。

## 事実

- prev/next の clicksound = BookMenu.user8 = 5 → `UIMenuTabs`（`0xa68ee0`）→ `0x6ade50` → `0x6b7190` → `0x6ab540`。`[確定(命令)]`
- `UIMenuTabs` の ESM SOUN `FNAM` は `fx\ui\menu\tabs\`、抽出ファイルは `ui_menu_tab_01.wav` / `_02.wav` / `_03.wav`。`[確定(命令)]`
- `0x599AD0` は音再生関数ではなく、関数 `0x5992c0` 内の `push 0xfbb`（user13 系 SetString の直前）で、既存 canon の `0x57de50` とは別物。`[確定(命令)]`
- scroll 側に `book_prev` / `book_next` は無く、scroll のクリック音は `vertical_scroll.xml` の `clicksound=3`。`[確定(命令)]`
- take / exit 4 要素と include 先 `button_short.xml` に `clicksound` は無い（handller は 0 で skip）。`[確定(命令)]`

## 陰性対照

- `container_menu.xml:209,219` の `clicksound=5` も同じ `UIMenuTabs` を指す（値 5 = タブ音）。`[確定(命令)]`
- `vertical_scroll.xml:25` の `user8=5` は表示件数で、音ではない（同 prefab のクリック音は literal 3）。`[確定(命令)]`
- `ITMBookPageTurn` は id 6 で、`fx\itm\book\pageturn\` を指すが XML の clicksound に 6 は 0 件。`[確定(命令)]`

## 未確認

- `UIMenuTabs` の `SNDX` 12 bytes の各フィールド意味と、`tabs/` 内 3 wav からどれを選ぶか（ランダム選択の実装）。
- `0x5992c0` 関数の正式な役割名（BookMenu のどの更新処理か。呼び出し元 `0x59a3c3` / `0x59a4b1` / `0x59a4c4` / `0x59aee0` / `0x59b2fd` / `0x59b441` / `0x5bd4ed` までは確認、名前未同定）。
- 実機再生での可聴確認（制約により adb 未使用）。

## 次

- #268 の port 実装では、原作どおり prev/next と scrollwheel の page-turn に clicksound 5 相当（`UIMenuTabs`）を割り当てるかを設計判断する。`ITMBookPageTurn`（id 6）ではない点に注意。
- SNDX と wav 選択規則を確定するなら、SoundManager の SOUN 読み込み・再生側（`0x6ade50` から `0x6ab540` の先）を追加調査する。
