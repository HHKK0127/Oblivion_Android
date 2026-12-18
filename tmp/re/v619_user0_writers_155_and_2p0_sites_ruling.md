id: v619
title: v619 — 数字の是正と V-618-1/2 の決着: `0xFAE` 完全表（322 一致）・真の引数窓で書き手 **155**・user0=2.0 の書き手 **29 箇所**・汎用フラグ仮説の支持
claim: 判定: [確定(命令)] / [確定(命令)（negative）] / [部分確定]
status: confirmed
kind: 裁定
targets: 0xFAE, 0xA379B4, 0x578F60, 0x582160, 0x585190, 0x589B70, 0x40C, 0x57D, 0x57D50B, 0x58CEB0, 0x593AB8, 0x595714
evidence: 確定(命令), 部分確定
created: 2026-11-21
split: none
claims:
  - {target: 0xFAE, status: hypothesis, text: "# v619 — 数字の是正と V-618-1/2 の決着: `0xFAE` 完全表（322 一致）・真の引数窓で書き手 **155**・user0=2.0 の書き手 **29 箇所**・汎用フラグ仮説の支持"}
  - {target: 0xFAE, status: hypothesis, text: "### `push 0xFAE`（全 322 が push 形。mov/cmp 形は 0）の dist × callee"}
  - {target: 0xFAE, status: hypothesis, text: "- **trait が arg1(`[esp+4]`) に残る条件**＝`push 0xFAE` の後、call までに **`push` / `sub esp` が無い**こと（`mov reg,<tile>`＝this 設定は引数ではない）。"}
  - {target: 0xA379B4, status: hypothesis, text: "**形検索**（境界整合に依存しない）: `fld dword [0xA379B4]`（2.0）の近傍 40 バイトに `push 0xFAE` があり、直後の call が `0x58CEB0 UpdateFloat` のもの:"}
  - {target: 0xFAE, status: hypothesis, text: "| 探索形 | 総数 | 近傍に push 0xFAE | うち直後 call = UpdateFloat |"}
  - {target: 0xA379B4, status: hypothesis, text: "| `fld dword [0xA379B4]` | 386 | **30** | **29**（1 は GetFloat） |"}
  - {target: 0xA379B4, status: hypothesis, text: "| `fcomp dword [0xA379B4]` | 121 | 64 | 0（大半は `0x582160`/`0x589B70`/`0x578F60` へ＝**読み手**） |"}
  - {target: 0x57D50B, status: hypothesis, text: "- **書き手 29 箇所**（先頭）: `0x57D50B`・`0x59605E`・`0x59C791`・`0x5A0C83`・`0x5A0CDD`・`0x5A10C2`・`0x5A2819`・`0x5A2B6D`・`0x5A7262`・`0x5A7752`・`0x5AC815`・`0x5AC960`・`0x5AE654`・`0x5B0778`・`0x5B5A30`・`0x5B5A4A`・`0x5B5A61`・`0x5B8B8A`・`0x5B9B9A`・`0x5B9CBD`・`0x5BA24A`・`0x5BBF69`・`0x5BE821`・`0x5BF99B`・`0x5C1C2D`・`0x5C3907`・`0x5D6F19`・`0x5DBCE3`・`0x5DBD10`。"}
  - {target: 0x57D, status: hypothesis, text: "- **多数のメニュー（0x57D..〜0x5DB..）に分散** → **汎用**。"}
  - {target: 0xA379B4, status: hypothesis, text: "- 読み手: `fcomp [0xA379B4]` 121 箇所（うち 64 が `push 0xFAE` 近傍）。判定先は `0x582160 InterfaceManager_GetSingleton`・`0x589B70 GetTileMenu`・`0x578F60 IsMenuMode` 等。"}
  - {target: 0x585190, status: hypothesis, text: "- 汎用経路: **`0x585190 Menu::EnableMenu` の callers = 46**（`0x593AB8`/`0x595714`/`0x5963FA`/… 多数のメニュー処理）。"}
  - {target: 0x5CA010, status: hypothesis, text: "- → **v617 の「menuRoot.user0==2.0 が chargen 構築のゲート」は、より正確には「汎用の UI アクティブフラグをゲートに使っている」**。chargen 固有の入口は **builder `0x5CA010` の `0x40C` 直値**の側。"}
  - {target: 0xB38F70, status: hypothesis, text: "- `0xB38F70..0xB39068` の 31 件は、**ラベル文字列**（`string`(0xFDE) や user\\* の文字列側へ行く）と**ページ識別子**（user0 の比較相手／`onlyif` の `eq` 右辺）が混在。"}
  - {target: 0x585190, status: hypothesis, text: "- `callers_of(0x585190)` = 46。"}
  - {target: 0xFAE, status: hypothesis, text: "- 全 322 が `push 0xFAE` 形（mov/cmp 形 0）。"}
値表: claims.tsv#34486-34500, targets.tsv

# v619 — 数字の是正と V-618-1/2 の決着: `0xFAE` 完全表（322 一致）・真の引数窓で書き手 **155**・user0=2.0 の書き手 **29 箇所**・汎用フラグ仮説の支持

対象: `Oblivion.exe` v1.2.0416 (md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`)。
根拠: 我々の実読 probe **u62_1 / u63_1**（EXIT=0）。v618 の検収。
判定: `[確定(命令)]` / `[確定(命令)（negative）]` / `[部分確定]`

---

## 1. 数字の是正（v618 の 264 は誤集計）[確定(命令)（negative）]

v618 で報告した dist 分布の合計は **264** で、総数 322 と合っていなかった。原因は 2 つ:

| 欠落 | 件数 | 理由 |
|---|---|---|
| dist=0 の非 setter（GF22＋other5） | **27** | 私が dist=0 を「setter の 116」に縮めて表示した |
| dist≥8（窓を 8 命令にしていた） | **31** | u60_1 の窓が 8 命令で、dist 8/9/11 を落とした |

→ **27 + 31 = 58** が欠落。**窓を 20 命令に広げ、全 callee を計上した完全表**を作成:

### `push 0xFAE`（全 322 が push 形。mov/cmp 形は 0）の dist × callee

| dist | UF | US | GF | other | 計 |
|---|---|---|---|---|---|
| 0 | 88 | 28 | 22 | 5 | **143** |
| 1 | 28 | 5 | 99 | 0 | **132** |
| 2 | 3 | 2 | 4 | 1 | **10** |
| 4 | 1 | 0 | 0 | 4 | **5** |
| 6 | 1 | 0 | 0 | 0 | **1** |
| 8 | 0 | 0 | 0 | 24 | **24** |
| 9 | 0 | 0 | 0 | 5 | **5** |
| 11 | 0 | 0 | 0 | 2 | **2** |
| **計** | 121 | 35 | 125 | 41 | **322** ✓ |

- 窓 20 命令で **call が無い push は 0 件**。→ **322 = 完全一致**。

---

## 2. 真の引数窓で書き手を再計数 = **155** [確定(命令)]

- **trait が arg1(`[esp+4]`) に残る条件**＝`push 0xFAE` の後、call までに **`push` / `sub esp` が無い**こと（`mov reg,<tile>`＝this 設定は引数ではない）。
- この条件での計数:

| 区分 | 件数 |
|---|---|
| **書き手（setter & trait 保持）** | **155**（UF 120 / US 35） |
| 読み手（getter & trait 保持） | 125 |
| 失格（間に push/sub esp） | 37 |
| その他 callee | 41 |

- 書き手の dist 分布: **0=116 / 1=33 / 2=5 / 4=1 → 155**。
- → **査読の「116 は下限、dist=1 の 33 も書き手」は正しい**。v618 の 116 を **155 に訂正**（v617 の 116 も同様）。
- **V-618-2 は「切り分け」ではなく「this 設定の除外」で決着**（上記条件）。

---

## 3. V-618-1 決着: user0=2.0 の書き手 = **29 箇所** [確定(命令)]

**形検索**（境界整合に依存しない）: `fld dword [0xA379B4]`（2.0）の近傍 40 バイトに `push 0xFAE` があり、直後の call が `0x58CEB0 UpdateFloat` のもの:

| 探索形 | 総数 | 近傍に push 0xFAE | うち直後 call = UpdateFloat |
|---|---|---|---|
| `fld dword [0xA379B4]` | 386 | **30** | **29**（1 は GetFloat） |
| `fcomp dword [0xA379B4]` | 121 | 64 | 0（大半は `0x582160`/`0x589B70`/`0x578F60` へ＝**読み手**） |

- **書き手 29 箇所**（先頭）: `0x57D50B`・`0x59605E`・`0x59C791`・`0x5A0C83`・`0x5A0CDD`・`0x5A10C2`・`0x5A2819`・`0x5A2B6D`・`0x5A7262`・`0x5A7752`・`0x5AC815`・`0x5AC960`・`0x5AE654`・`0x5B0778`・`0x5B5A30`・`0x5B5A4A`・`0x5B5A61`・`0x5B8B8A`・`0x5B9B9A`・`0x5B9CBD`・`0x5BA24A`・`0x5BBF69`・`0x5BE821`・`0x5BF99B`・`0x5C1C2D`・`0x5C3907`・`0x5D6F19`・`0x5DBCE3`・`0x5DBD10`。
- **多数のメニュー（0x57D..〜0x5DB..）に分散** → **汎用**。

---

## 4. 汎用フラグ仮説を支持 [部分確定]

- **`menuRoot.user0 == 2.0` は chargen 専用ではなく「UI/メニューがアクティブ」の汎用フラグ**。
  - 読み手: `fcomp [0xA379B4]` 121 箇所（うち 64 が `push 0xFAE` 近傍）。判定先は `0x582160 InterfaceManager_GetSingleton`・`0x589B70 GetTileMenu`・`0x578F60 IsMenuMode` 等。
  - 書き手: **29 箇所**（上記）が多数のメニューに分散。
  - user0 の書き手は全部で **155**（うち 2.0 を書くのは 29）。
- 汎用経路: **`0x585190 Menu::EnableMenu` の callers = 46**（`0x593AB8`/`0x595714`/`0x5963FA`/… 多数のメニュー処理）。
- → **v617 の「menuRoot.user0==2.0 が chargen 構築のゲート」は、より正確には「汎用の UI アクティブフラグをゲートに使っている」**。chargen 固有の入口は **builder `0x5CA010` の `0x40C` 直値**の側。

---

## 5. 名前 31 件の用途分類 [残点]

- `0xB38F70..0xB39068` の 31 件は、**ラベル文字列**（`string`(0xFDE) や user\* の文字列側へ行く）と**ページ識別子**（user0 の比較相手／`onlyif` の `eq` 右辺）が混在。
- → 参照先の trait で分類する（**V-619-1**）。

---

## 6. 残点

- **V-619-1【中】**: 31 名の用途分類（ラベル / ページ識別子）。
- **V-619-2【中】**: 155 書き手の tile 取得元による層別（menuRoot／GetTileMenu／ローカル）。
- **V-619-3【中】**: 29 の user0=2.0 書き手のうち chargen 経路の有無。
- **V-619-4【低】**: dist=8/9/11 の "other" 31 件の callee 同定。
- （継続）V-617-1（user0 の型/意味の最終確定）/ V-617-3（12 サイトの消費先）/ V-618-3（厳密な名前対応表）。

---

## 7. 検証

- probe **u62_1**（322 の完全表・dist×callee・形検索）／**u63_1**（真の引数窓で書き手 155・dist 分布）。
- `callers_of(0x585190)` = 46。
- 全 322 が `push 0xFAE` 形（mov/cmp 形 0）。
- ◪ supermemory の bit11/bit1（inhibit）系は user0 とは別系統のため本件では使用しない。
