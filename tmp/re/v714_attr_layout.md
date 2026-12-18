id: v714
title: v714 — RACE `ATTR` 16B のレイアウトと HP 導出（t#021 / ai-todo #179 = V-664-2/V-664-3）
claim: 判定語彙: [確定(命令)] / [確定(prior)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0x468C80, 0x52545441, 0x52DC59, 0x46BA70, 0x52C03D, 0x52C065, 0x52D800, 0x52D868, 0x52DC30, 0x983FB6, 0xA65B78
evidence: 確定(命令), 確定, 部分確定, 未確定
created: 2026-12-07
split: none
claims:
  - {target: 0x52D800, status: hypothesis, text: "- 前提（先読）: `v636_health_formula_ruling.md`（HP=Endurance×2.0）・`TODO_re49.md:1621`（V687: `BASE_ATTRIBUTE=40`）・`v369_race_playable_flag_ruling.md`（RACE loader `0x52D800`、DATA 36B→`[+0x50]`）。"}
  - {target: 0052bf20, status: hypothesis, text: "`FUN_0052bf20`（RACE のサブレコード I/O 側）ATTR case（`0x52C03D`〜）:"}
  - {target: 0x10, status: hypothesis, text: "52C03D mov eax,0x10            ; 16"}
  - {target: 0x983FB6, status: hypothesis, text: "52C042 call 0x983FB6           ; 16B をスタック確保"}
  - {target: 0x74, status: hypothesis, text: "52C049 push ebx ; lea ecx,[esi+0x74] ; call 0x468C80   ; [race+0x74] → ebx   （8B 群1）"}
  - {target: 0x80, status: hypothesis, text: "52C052 lea edx,[ebx+8] ; push edx ; lea ecx,[esi+0x80] ; call 0x468C80   ; [race+0x80] → ebx+8（8B 群2）"}
  - {target: 0x10, status: hypothesis, text: "52C061 push 0x10 ; push ebx ; push 0x52545441('ATTR') ; call 0x46BA70   ; 16B を書く"}
  - {target: 0x74, status: hypothesis, text: "- → **`ATTR` = 16 バイト = 8×int8（群1）＋ 8×int8（群2）**。フィールドは `[race+0x74]`（群1）と `[race+0x80]`（群2）。Oblivion 仕様の **male 8属性デルタ ＋ female 8属性デルタ** に一致。"}
  - {target: 0x52545441, status: hypothesis, text: "- ATTR FourCC（`0x52545441`）の参照は **2 件のみ**: `0x52C065`（本 I/O 側）と `0x52DC59`（loader `FUN_0052d800` 内）。"}
  - {target: 0x50, status: hypothesis, text: "- loader 側 DATA（36B→`[race+0x50]`、`0x52D868`）は v369 と一致。"}
  - {target: 0xA65B78, status: hypothesis, text: "- 属性 index: **Str0/Int1/Wil2/Agi3/Spd4/End5/Per6/Luck7**（`v636`、`0xA65B78` 名前テーブル）。"}
  - {target: 0x74, status: hypothesis, text: "| `ATTR` 16B のレイアウト | **8×int8（male 8属性デルタ）＋ 8×int8（female 8属性デルタ）= 16B**。`[race+0x74]`/`[race+0x80]` | §1 | `[確定(命令)]` |"}
  - {target: 0x50, status: hypothesis, text: "- **NC-3（DATA≠ATTR）**: DATA=36B（skill pairs ＋ flags）→`[+0x50]`、ATTR=16B→`[+0x74]/[+0x80]`。別サブレコード `[確定(命令)]`。"}
  - {target: 0x52DC59, status: hypothesis, text: "- **loader 側 `0x52DC59` の ATTR read 先**（本 probe の disasm が未整列 `0x52DC30` からで take 失敗）。write 側は `[race+0x74]/[+0x80]` で確定。"}
  - {target: 0x468C80, status: hypothesis, text: "- `0x468C80` のコピー長（8B か 16B か）と `[race+0x74]+8==0x7C` か `0x80` か（配置の 4B ずれ）。"}
値表: claims.tsv#38803-38817, targets.tsv

# v714 — RACE `ATTR` 16B のレイアウトと HP 導出（t#021 / ai-todo #179 = V-664-2/V-664-3）

- 対象チケット: **ai-todo #179（V-664-2 ATTR レイアウト / V-664-3 health 導出元・真の base）**。`#200`（HP）・`#197`。
- 前提（先読）: `v636_health_formula_ruling.md`（HP=Endurance×2.0）・`TODO_re49.md:1621`（V687: `BASE_ATTRIBUTE=40`）・`v369_race_playable_flag_ruling.md`（RACE loader `0x52D800`、DATA 36B→`[+0x50]`）。
- 根拠: capstone（`D:\re\v714_probe1.py`〜`probe3.py`、EXIT=0）`[capstone]` ＋ 上記既存裁定 `[prior]`。
- 判定語彙: `[確定(命令)]` / `[確定(prior)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. RACE `ATTR` サブレコード = 16 バイト `[確定(命令)]`

`FUN_0052bf20`（RACE のサブレコード I/O 側）ATTR case（`0x52C03D`〜）:

```
52C03D mov eax,0x10            ; 16
52C042 call 0x983FB6           ; 16B をスタック確保
52C047 mov ebx,esp
52C049 push ebx ; lea ecx,[esi+0x74] ; call 0x468C80   ; [race+0x74] → ebx   （8B 群1）
52C052 lea edx,[ebx+8] ; push edx ; lea ecx,[esi+0x80] ; call 0x468C80   ; [race+0x80] → ebx+8（8B 群2）
52C061 push 0x10 ; push ebx ; push 0x52545441('ATTR') ; call 0x46BA70   ; 16B を書く
```

- → **`ATTR` = 16 バイト = 8×int8（群1）＋ 8×int8（群2）**。フィールドは `[race+0x74]`（群1）と `[race+0x80]`（群2）。Oblivion 仕様の **male 8属性デルタ ＋ female 8属性デルタ** に一致。
- ATTR FourCC（`0x52545441`）の参照は **2 件のみ**: `0x52C065`（本 I/O 側）と `0x52DC59`（loader `FUN_0052d800` 内）。
- loader 側 DATA（36B→`[race+0x50]`、`0x52D868`）は v369 と一致。

### 2. 属性順と HP 導出 `[確定(prior)]`

- 属性 index: **Str0/Int1/Wil2/Agi3/Spd4/End5/Per6/Luck7**（`v636`、`0xA65B78` 名前テーブル）。
- **PC base health（level1）= Endurance × `fPCBaseHealthMult`(=2.0)**（`FUN_00548020`、`v636`）。NPC = `(arg4+arg8)×0.5`（`FUN_00547f80`）。
- **base 属性 = 40**（`BASE_ATTRIBUTE=40`、`V687`/`TODO_re49.md:1621`）。RACE `ATTR` はこの base への**デルタ**。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| `ATTR` 16B のレイアウト | **8×int8（male 8属性デルタ）＋ 8×int8（female 8属性デルタ）= 16B**。`[race+0x74]`/`[race+0x80]` | §1 | `[確定(命令)]` |
| 各フィールドの型 | int8（属性デルタ）。順 = Str/Int/Wil/Agi/Spd/End/Per/Luck | §1/§2 | `[部分確定]` |
| HP 導出式 | PC: **Endurance × 2.0**（level1）。NPC: (arg4+arg8)×0.5 | §2 | `[確定(prior)]` |
| 基礎値は 30 か 40 か | **40**（`BASE_ATTRIBUTE=40`）＋ RACE ATTR デルタ | §2 | `[確定(prior)]` |

- **含意（#179）**: port は RACE `ATTR`（16B）を未パース（V687）。**8×int8×2** を読んで base 40 に加算するのが canon。HP は Endurance 確定後に `2×End`.

## 陰性対照

- **NC-1（デルタで導出値が変わる）**: 属性値 0（base40）と最大（base40+デルタ）で Endurance が変わり、HP=2×End が変わる `[確定]`。
- **NC-2（male/female 別）**: ATTR は 16B で群1/群2（male/female）を分ける。gender で片方を使う `[部分確定]`。
- **NC-3（DATA≠ATTR）**: DATA=36B（skill pairs ＋ flags）→`[+0x50]`、ATTR=16B→`[+0x74]/[+0x80]`。別サブレコード `[確定(命令)]`。

## 未確定

- **loader 側 `0x52DC59` の ATTR read 先**（本 probe の disasm が未整列 `0x52DC30` からで take 失敗）。write 側は `[race+0x74]/[+0x80]` で確定。
- `0x468C80` のコピー長（8B か 16B か）と `[race+0x74]+8==0x7C` か `0x80` か（配置の 4B ずれ）。
- 属性デルタの符号（int8 signed）の実データ確認（ESMATTR 8 件の値域）。
- `fStatsHealthLevelMult`(0.1) の level 項（v636 範囲外）。

## 来歴

- 2026-12-07 起票。capstone probe 3 本（v714_probe1〜3, EXIT=0）＋ v636/V687/v369。ATTR=16B を命令で確定、HP は v636 を採用。
- 効くチケット: **ai-todo #179（V-664-2/V-664-3）**・#200・#197。RACE ATTR の 16B を port がパースする材料。
