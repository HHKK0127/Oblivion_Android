id: v1044
title: v1044 — #364/#255 残RE: race_name(id 10) タップの発火エッジと確認文の主語・冠詞実値
claim: RaceSexMenu の race_name (id 10) タップは汎用クリック送出 FUN_005821F0 の just-released (UP) ゲート (0x58251B、FUN_004031E0 mode2) を通り、id=10 のときだけ 0x5CC8AE -> 0x5C2730 で editor を clear+arm する（DOWN 経路なし）。一方 Done 受理 0x5CCB0E の確認文は 0x5E32F0 -> [player vtbl+0x170] -> [obj+0xE8] の race の +0x18 TESFullName を主語にし、0xB38660/0xB38668 は静的初期化 0x9F0DD0/0x9F0DF0 で "Are you sure you want to be a" / "Are you sure you want to be an" と確定。書式 "%s %s?" (0xA6B4D8) により "Are you sure you want to be a <RaceName>?" / "Are you sure you want to be an <RaceName>?" を表示する（v717 の player 名記述は誤り）。
status: confirmed
kind: 確定
targets: 0x5821F0, 0x58251B, 0x4031E0, 0x58262E, 0x588BD0, 0x9828C0, 0x5CC200, 0x5CC8A3, 0x5CC8AE, 0x5C2730, 0x5C30C0, 0x5CCB0E, 0x5CCB26, 0x5E32F0, 0x4D7F80, 0x5EA720, 0x9F0DD0, 0x9F0DF0, 0x419A70, 0xB38660, 0xB38668, 0xA6B4D8, 0xA5E254, 0xA5E264, 0xA5E284, 0xA5E294, 0x402E30, 0xA2F7EC
evidence: 確定(命令)
created: 2026-12-29
split: none

# v1044 — #364 / #255 残RE: race_name(id 10) のタップエッジと確認文の主語・冠詞

計測日: 2026-12-29。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
参照: `tmp/re/v701_click_timing.md`、`tmp/re/v623_user_handleclick_xmlids_nametable_ruling.md`、`tmp/re/v717_name_field.md`、`tmp/re/v352_chargen_name_ruling.md`、`tmp/re/y_apply_name_990.md`、`docs/Oblivion_decompiled.c`、`/tmp/opencode/objdump_text.txt`（作業用逆アセンブル）。

## 1. #364(1): race_name (id 10) のタップは UP エッジ

### 1.1 汎用クリック送出のゲート

`FUN_005821F0`（0x5821F0）内のクリック塊は just-released だけで開く `[確定(命令)]`:

```text
5823a5: push 1
5823a7: push 0
5823a8: mov ecx, ebx
5823aa: call 0x4031e0        ; mode=1 (just-pressed) -> [frame+0x4c]
5823af: push 2
5823b1: push 0
5823b2: mov ecx, ebx
5823b4: mov [esp+0x54], eax  ; mode=1 result (esp=frame-8)
5823b8: call 0x4031e0        ; mode=2 (just-released)
5823bd: push 0
5823be: push 0
5823bf: mov ecx, ebx
5823c1: mov [esp+0x50], eax  ; esp=frame-8 -> frame+0x48
5823c5: call 0x4031e0        ; mode=0 (level) -> [frame+0x54]
...
58251b: cmp [esp+0x48], edi  ; just-released の戻りが 0 なら
58251f: je 0x58264f          ; クリック塊を丸ごと飛ばす
```

- `FUN_004031E0(mgr, id, mode)` の mode2 は `[mgr+0x1B2C]`（現フレーム）bit0 かつ `[mgr+0x1B40]`（前フレーム）bit1 = 離した瞬間（`v701` §2、`0x40324A`/`0x403254`、`0x4047AC`/`0x4047C7` の B=A コピー）。
- したがって `0x58251B` は「ボタンを離したフレーム」だけ真になる。DOWN の just-pressed は `0x5823AA` で取るが、クリック塊のゲートには使われない。
- ゲートを通った後、`0x5825E4`/`0x5825E9` で `clicked`(0xFE1)=1、`0x5825FA`/`0x5825FF` で 0 に戻す一時パルスを立て、`0x582604..0x58262E` で tile の trait `0xFA8` を読み、`0x9828C0` で int 化した id を `[object vtbl+0xc]` へ渡す（`ecx`=オブジェクト、スタックに id）。RaceSexMenu の vtable `0xA6D38C` slot3 は `0x5CC200`（`v623` §2）。よって race_name の id=10 もこの UP パルスで `0x5CC200` に届く。

### 1.2 id=10 の arm 経路は 1 本だけ

- `0x5C2730`（editor を clear + 配置 + arm する関数）の caller は `objdump` 上 `0x5CC8AE` の 1 件のみ `[確定(命令)(negative)]`。
- `0x5CC8AE` は `0x5CC8A3: cmp ebx,0xa / jne 0x5CC277` の id==10 分岐の内側にあり、`0x5CC200` 冒頭の inactive 検査 `0x5CC253 call 0x57D2F0 / test al,al / 0x5CC25D je 0x5CC8A3` が成立したときだけ到達する。
- active のとき（`0x5CC253` が真）は `0x5CC25D` を落ち、`0x5CC263 push 0 / call 0x57DD90` で disarm、`0x5CC272 call 0x5C30C0` で commit し、`0x5CC277 cmp ebx,0x5a / jne 0x5CC8ba` で id==10 分岐を飛ばす。したがって:
  - inactive で id=10 が UP クリック → `0x5C2730` が editor を clear して arm（`0x5C2730` は 0x57FF20(editor, 0xA2F7EC="") → 0x57D2D0 で rect 配置 → 0x583DD0 → 0x57DD90(editor,1)）。
  - armed 中に再タップ（UP）→ 冒頭の disarm 分岐で解除され、id==10 分岐へは入らない。
- キーボード入力ハンドラ `0x5C3DD0` は `0x57D2F0` で active を見て `0x57FF50`（文字挿入）→ `0x5C30C0`（commit）を呼ぶだけで、arm はしない。DOWN 側に arm 経路は無い。

**裁定**: race_name (id 10) のタップ arm は **UP（離上）エッジ**。port の「DOWN で click / UP で commit」ではなく、原作は UP クリック 1 回で arm（inactive のとき）または disarm（active のとき）が完結する。`[確定(命令)]`

## 2. #364(2): Done 受理の確認文は race 名が主語、冠詞は実文字列で確定

### 2.1 主語は race 名（v717:128 の誤りを訂正）

`0x5CCB0E..`（Done 受理パス）:

```text
5ccb1c: mov ecx,[0xb333c4]      ; g_thePlayer
5ccb26: call 0x5e32f0           ; race (TESRace*) を返す
5ccb2b: add eax,0x18            ; race +0x18 = TESFullName
5ccb2e: mov eax,[eax+4]         ; TESFullName.name ポインタ
5ccb31: cmp eax,ebx             ; ebx=0
5ccb33: mov ecx,eax
5ccb35: jne 0x5ccb3c
5ccb37: mov ecx,0xa2f7ec        ; null なら ""（空文字）
5ccb3c: mov al,[ecx]            ; 先頭文字で冠詞判定
```

- `0x5E32F0`（ecx=player）は `0x4D7F80` の検査後 `[player vtbl+0x170]` を呼び、戻りオブジェクトの `[+0xE8]` を返す（`0x5E330C: mov eax,[eax+0xe8]`）。
- 同じ連鎖を `0x5EA720` が使う: `[+0xE8]` → `0x5EA746 lea edx,[eax+0x18]` → `0x5EA74D movzx eax,word [edx+0x8]`、`0x5EA757 mov eax,[edx+0x4]`。`+0xE8` は race、`+0x18` は TESFullName（`+4`=name ポインタ、`+8`=u16 長）。
- よって `0x5CCB2E` の文字列は **race 名**。`v717_name_field.md:128` の「プレイヤー名（TESFullName）」は誤記で、ここは race 名を確認文に使う（`[確定(命令)(negative)]` として v717 の当該行を訂正）。player 名は `0x5C30C0` が `[player vtbl+0x170] + 0xA4` に書く保存先であり、確認文の主語ではない。

### 2.2 冠詞グローバルの静的初期化と実文字列

静的初期化（スタートアップ）:

```text
9f0dd0: push 0xa5e264   ; "Are you sure you want to be a"
9f0dd5: push 0xa5e254   ; "sConfirmChoice1"
9f0dda: mov ecx,0xb38660
9f0ddf: call 0x419a70   ; [0xB38660]=arg2(text), [0xB38664]=arg1(name)
9f0de4: push 0xa213e0   ; cleanup callback（0x4055E0 へ jmp）
9f0de9: call 0x981fb4
...
9f0df0: push 0xa5e294   ; "Are you sure you want to be an"
9f0df5: push 0xa5e284   ; "sConfirmChoice2"
9f0dfa: mov ecx,0xb38668
9f0dff: call 0x419a70   ; [0xB38668]=arg2(text), [0xB3866C]=arg1(name)
9f0e04: push 0xa213f0
9f0e09: call 0x981fb4
```

- `0x419A70` は `mov eax,[esp+0x1c]`（arg1）/ `mov ecx,[esp+0x20]`（arg2）→ `[esi+4]=eax` / `[esi]=ecx`。呼出側は text を先に push し name を後に push するので、`[esi]` に text 文字列ポインタが入る。
- `.rdata` 実バイトで確認した文字列:
  - `0xA5E254` = `sConfirmChoice1`
  - `0xA5E264` = `Are you sure you want to be a`
  - `0xA5E284` = `sConfirmChoice2`
  - `0xA5E294` = `Are you sure you want to be an`
  - `0xA6B4D8` = `%s %s?`
  - `0xA2F7EC` = 空文字
- したがって `[0xB38660]` = `"Are you sure you want to be a"`、`[0xB38668]` = `"Are you sure you want to be an"`。`v717` U-1 の「未初期化ポインタ（runtime 充填）」は誤りで、静的 init が起動時にポインタを書く `[確定(命令)]`。

### 2.3 文の組み立て

`0x5CCB3C..0x5CCB7C`:

- race 名の先頭文字が `a e i o u A E I O U` のいずれかなら `eax=[0xB38668]`（an）、それ以外は `eax=[0xB38660]`（a）。
- `0x5CCB70 push ecx`（race 名）、`0x5CCB71 push eax`（冠詞）、`0x5CCB76 push 0xA6B4D8`（`"%s %s?"`）、`0x5CCB72 lea eax,[esp+0x24]`（出力先）→ `0x5CCB7C call 0x402E30`。
- `0x5CCB81..0x5CCB9C` で `0x579C10`（ダイアログ）を callback `0x5C2BA0` 付きで開く。

**結果**: 確認文は `"Are you sure you want to be a <RaceName>?"`（非母音始まり）または `"Are you sure you want to be an <RaceName>?"`（母音始まり）。`<RaceName>` は player の race の TESFullName、空なら空文字（`"Are you sure you want to be a ?"`）。`[確定(命令)+文字列]`

## 3. 判定

| 条件 | 判定 | 根拠 |
|---|---|---|
| 1 race_name (id 10) のタップ arm は UP エッジ | PASS | §1.1（0x5823AF..0x5823C1, 0x58251B, 0x58262E）、§1.2（0x5CC8AE 唯一 caller） |
| 2 確認文の主語は race 名 | PASS | §2.1（0x5CCB26..0x5CCB2E, 0x5E32F0, 0x5EA720） |
| 3 冠詞の実文字列が "a"/"an" 文で確定 | PASS | §2.2（0x9F0DD0/0x9F0DF0, 0x419A70, .rdata 実読） |
| 4 armed 中の再タップは disarm で再 arm しない | PASS | §1.2（0x5CC25D, 0x5CC263..0x5CC277） |

## 4. 未確認

- 実機/エミュレータでのタップ挙動の観測（logcat・画面）は本票では未実施。静的解析のみで、DOWN 入力で arm されないことは命令上確定しているが、実測確認は残る。
- race 名が空になるケースの実機表示（`"Are you sure you want to be a ?"`）は実測していない。
- `0x5C2BA0` コールバック内の Yes/No 処理と `0x5C30C0` タイミングは #255 の D6 側で扱う（本票の範囲外）。

## 5. 検証

- `objdump_text.txt` で `0x5821F0`（`0x5823A5..0x5823C5`、`0x58251B`、`0x582604..0x58262E`）、`0x5CC200`（`0x5CC253..0x5CC277`、`0x5CC8A3..0x5CC8B5`）、`0x5C2730`、`0x5C3DD0` を実読。
- `rg "call   0x5c2730"` は `0x5CC8AE` の 1 件のみ。`0x5CC200` は vtable `0xA6D38C` slot3（`v623` §2）。
- `0x5CCB0E..0x5CCB7C`、`0x5E32F0`、`0x5EA720`、`0x9F0DD0..0x9F0E04`、`0x419A70`、`0x402E30` を実読。
- `.rdata` 文字列（`0xA5E254`, `0xA5E264`, `0xA5E284`, `0xA5E294`, `0xA6B4D8`, `0xA2F7EC`）を PE セクションマップ経由で実バイト確認。
- `python3 scripts/precheck.py tmp/re/v1044_race_name_click_confirm_subject.md` で検査（本票追加後に実行）。
