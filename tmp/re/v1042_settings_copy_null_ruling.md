id: v1042
title: v1042 — #42 Settings/Controls 文字列コピー null 経路（0x57C240 は [0x0] 読み、0x59BE50 は別関数で安全）
claim: 0x57C240（Controls バインド文字列のコピー。caller 0x575DC4 in FUN_00575B40 のテキスト展開）は配列 slot が null のとき 3 経路とも ecx=0 にして `mov al,[ecx]` を実行し [0x0] を読む（0x57C281→0x57C285 / 0x57C2B2→0x57C2B6 / 0x57C2E2→0x57C2E6）。読み値が 0 なら空文字として 0x57C341 の fallback [0xB38F20]（sPCControlsTextNone）へ落ちるが、page 0 未マップなら AV の latent crash。移植では null slot を strlen/copy 前に空文字へ短絡し、fallback 判定へ進めるべき。一方、チケットが同型とする 0x59BE50 は関数頭でも命令境界でもなく 0x59BE4F の jmp rel32 即値途中のバイトであり、その近傍の FUN_0059BD80 内分岐では配列 null は test/je で `%d` や `--` 形式へ分岐し [0x0] を読まない。0x59BDBC の null は明示チェック後 NULL のまま SetString 0x58CED0→0x58CA50→0x4028D0 へ渡り、0x4028D0 が null を安全に空文字扱いする。したがって移植注意は 0x57C240 のみに適用する。
status: confirmed
kind: 確定
targets: 0x57C240, 0x575DC4, 0x57C285, 0x57C2B6, 0x57C2E6, 0xB38F20, 0xB38F18, 0x59BD80, 0x59BE54, 0x4028D0
evidence: 確定(命令), 確定(データ)
created: 2026-12-24
split: none

# v1042 — #42 Settings/Controls コピー形の null 経路

計測日: 2026-12-24。read-only 解析。`app/`・`rust/` 非編集。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。
参照: `tmp/re/v302_array_index_domain.md`（0x57C240 の null 経路と配列 index 域）、`tmp/re/v301_micro_residuals_bundle.md`、`tmp/re/v780_gmst_cache.md`（0xB38F18/0xB38F20 の GMST 名）。

## 1. `0x57C240` — 3 経路とも null で [0x0] を読む

`FUN_0057c240(param_1=category index, param_2=dest char*)` は caller `0x575DC4`（`FUN_00575B40` 内、`&...;` トークン展開の Controls バインド文字列）から呼ばれる。

```text
57c255: mov byte [edi],0
57c261: cl = byte[table + eax + 0x1B9B]   ; 9-slot 表
57c26a: cmp cl,9 / jae 0x57c295
57c272: eax = [0xB39554 + cl*4]
57c279: test eax,eax
57c27b: je 0x57c281                       ; null
57c27d: mov ecx,[eax]                     ; 非 null: 文字列ポインタ
57c281: xor ecx,ecx                       ; null: ecx=0
57c285: mov al,[ecx]                      ; ★ [0x0] 読み
57c287..57c291: copy loop (NUL まで)
```

- 238-slot 経路も同型: `0x57C2A3` で `[0xB39578 + cl*4]`、null は `0x57C2B2 xor ecx,ecx` → `0x57C2B6 mov al,[ecx]`。
- 8-slot 経路も同型: `0x57C2D3` で `[0xB39930 + idx*4]`、null は `0x57C2E2 xor ecx,ecx` → `0x57C2E6 mov al,[ecx]`。
- コピー結果が空（`[edi]==0`）なら `0x57C341` で fallback `[0xB38F20]` をコピーする。`0xB38F20` は GMST `sPCControlsTextNone`（"assign a button in the Controls menu"、v780）、`0xB38F18` は `sPCControlsTextPrefix`。
- 非空時は `0x57C317` / `0x57C32D` で `"%s %s"` 合成（`0xA32564`）へ進む。

**裁定**: 実機で page 0 がマップ済みかつ先頭 0 なら空文字→fallback となりロジック上は正常だが、[0x0] 読みは未マップ時に AV。移植では **null slot を空文字に短絡してから fallback 判定へ進める**（原環境のメモリ配置に依存させない）。`[確定(命令)]`

## 2. `0x59BE50` — 同型ではない（安全な null 分岐）

`0x59BE50` は関数頭でも命令境界でもなく、`0x59BE4F: e9 cc 00 00 00 jmp 0x59BF20` の rel32 即値の 2 バイト目（`cc`）にあたるアドレス。近傍の実体は `FUN_0059BD80`（メニュー再表示系、`0x59BD80` 開始）内の以下の null チェック付き分岐:

- `0x59BE54` 付近: category==0 で `bl<0xee` のとき `0x59BE60 mov eax,[0xB39578+bl*4]` → `0x59BE67 test eax,eax` → `0x59BE69 je 0x59BE78` → `0x59BE78 xor eax,eax`。null は deref せず、後続の `0x59BF0A` で `bl` を `"%d"`（format `0xA2F860`）として整形する。
- 9-slot 経路も `0x59BE87` で同様に null チェックし、null なら `%d` へ。8-slot 経路 `0x59BEDE` も `test ecx,ecx; je 0x59BEF8` で `"--"`（`0xA6B770`）へ落ちる。
- 非 null の文字列は `"%s"`（`0xA2F864`）で sprintf 整形。`0x59BE54` の非 null 経路は `0xA6B768` = `"%s %d"`（前列 `0xB38EB0` = GMST `sButton`、v780）、`"--"` は `0xA6B770`。
- 別経路 `0x59BDBC` の配列 `[0xB39548 + idx*4]` は `0x59BDC6 test eax,eax` / `0x59BDC8 je 0x59BDCE` の null チェックがあり、null 側は `0x59BDCE xor eax,eax` で **NULL を明示的に** `0x59BDD9` の `SetString`（`call 0x58CED0`）へ渡す。`0x58CED0→0x58CA50→0x4028D0` の `0x4028DA test ebp,ebp; je 0x4028F8`（および `0x402906`）が null を長さ 0 として扱うため安全（空文字設定）。

**裁定**: 0x59BE50 は「je→xor ecx,ecx→mov al,[ecx]」のコピー形ではなく、null を `%d` / `--` にフォールバックする別処理。チケット原文の「0x57C240/0x59BE50 の node null 経路は素の strlen(NULL) 形」は **0x57C240 のみ該当** と訂正する。`[確定(命令)]`

## 3. 判定

| 条件 | 判定 | 根拠 |
|---|---|---|
| 1 0x57C240 の null 経路が [0x0] 読み | PASS | §1（0x57C281→0x57C285 / 0x57C2B2→0x57C2B6 / 0x57C2E2→0x57C2E6） |
| 2 fallback 先が sPCControlsTextNone | PASS | §1（0x57C341、0xB38F20、v780） |
| 3 0x59BE50 が同型 copy ではないことの確認 | PASS（原文を訂正） | §2（FUN_0059BD80 内、test/je→%d/--） |
| 4 移植注意 | PASS | §1: null slot は copy 前に空文字短絡、fallback 判定は維持 |

## 4. 未確認

- 実機で page 0 がマップされているか（0x57C240 が実機で AV になるか空文字扱いになるか）は未測定。移植には影響しない（null 短絡を入れれば同じ結果）。
- 移植側に同型の control-binding 展開コードが既に存在するかは、本票では app コードを走査していない（移植本体は実装側）。
