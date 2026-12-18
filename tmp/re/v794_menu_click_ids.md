id: v794
title: v794 — 残りメニューの `[vtable+0xC]` が扱う id 集合
claim: 限界（重要）**: arg1（id）のレジスタは **menu ごとに異なる**（prologue の push 数で stack 位置がずれる）。よって下表の imm は **候補**で、id 以外（クラス ID 0x3E9/0x414 等・フラグ・型）も混じる。[部分確定]。確定には各関数の全読が必要（本便は候補抽
status: confirmed
kind: 確定
targets: 0x60CF60, 0x3E9, 0x414, 0x3E8, 0x595FC0, 0x5CC200, 0x5DCD70, 0x1000, 0x41B, 0x5900D0, 0x595080, 0x595790
evidence: 部分確定
created: 2026-12-09
split: none
claims:
  - {target: 0xC, status: hypothesis, text: "# v794 — 残りメニューの `[vtable+0xC]` が扱う id 集合"}
  - {target: 0xC, status: hypothesis, text: "- 目的: 47 メニューの slot3（`[vtable+0xC]`）実体について、扱う id を列挙（1 メニュー 1 行）。no-op stub（`0x60CF60` = `ret 0x8`）は「stub」。"}
  - {target: 0x1000, status: hypothesis, text: "- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt` ＋ exe `zword/samples/Oblivion.exe`（vtable 直読）。**機械抽出**: 各 slot3 の関数を `ret` まで走査し、`cmp <reg>,0x<imm>`（`imm < 0x1000`）を列挙。"}
  - {target: 0x3E9, status: hypothesis, text: "- **限界（重要）**: arg1（id）のレジスタは **menu ごとに異なる**（prologue の push 数で stack 位置がずれる）。よって下表の imm は **候補**で、id 以外（クラス ID `0x3E9`/`0x414` 等・フラグ・型）も混じる。`[部分確定]`。確定には各関数の全読が必要（本便は候補抽出＋代表の実読）。"}
  - {target: 0x59C5E0, status: hypothesis, text: "| ControlsMenu | 0x59C5E0 | eax 0xC |"}
  - {target: 0x5DD1B0, status: hypothesis, text: "| TextEditMenu | 0x5DD1B0 | edx 0x2 |"}
  - {target: 0x5DF160, status: hypothesis, text: "| VideoMenu | 0x5DF160 | eax 0x2F / eax 0x414(※class id) |"}
  - {target: 0x5900D0, status: hypothesis, text: "| TileMenu | 0x5900D0 | —（getType） |"}
  - {target: 0x595080, status: hypothesis, text: "| AlchemyMenu | 0x595080 | edi 0x2 / edi 0x3 / eax 0x7 |"}
  - {target: 0x595790, status: hypothesis, text: "| AudioMenu | 0x595790 | eax 0xC |"}
  - {target: 0x595FC0, status: hypothesis, text: "| BookMenu | 0x595FC0 | eax 0x1F / eax 0x20（v792 実読） |"}
  - {target: 0x60CF60, status: hypothesis, text: "| BreathMenu | 0x60CF60 | **stub** |"}
  - {target: 0x596FE0, status: hypothesis, text: "| ClassMenu | 0x596FE0 | eax 0x4 |"}
  - {target: 0x59A400, status: hypothesis, text: "| ContainerMenu | 0x59A400 | eax 0x4 / esi 0x7 / esi 0x8 / ecx 0x4 / esi 0x33 / edi 0x1 |"}
  - {target: 0x60CF60, status: hypothesis, text: "| CreditsMenu | 0x60CF60 | **stub** |"}
  - {target: 0x59F010, status: hypothesis, text: "| DialogMenu | 0x59F010 | eax 0x64 |"}
  - {target: 0x59FF60, status: hypothesis, text: "| EffectSettingMenu | 0x59FF60 | eax 0x1F |"}
  - {target: 0x5A3160, status: hypothesis, text: "| EnchantmentMenu | 0x5A3160 | edi 0x2 / edi 0x18 / eax 0x8 |"}
  - {target: 0x5A3860, status: hypothesis, text: "| GameplayMenu | 0x5A3860 | eax 0x7 |"}
  - {target: 0x5A3D80, status: hypothesis, text: "| GenericMenu | 0x5A3D80 | —（v792 実読: `user0..6` 更新、id 分岐なし） |"}
  - {target: 0x60CF60, status: hypothesis, text: "| HUDInfoMenu | 0x60CF60 | **stub** |"}
  - {target: 0x5A68C0, status: hypothesis, text: "| HUDMainMenu | 0x5A68C0 | eax 0x9 |"}
  - {target: 0x60CF60, status: hypothesis, text: "| HUDSubtitleMenu | 0x60CF60 | **stub** |"}
  - {target: 0x5ABBC0, status: hypothesis, text: "| InventoryMenu | 0x5ABBC0 | eax 0x4 |"}
  - {target: 0x5AC7B0, status: hypothesis, text: "| LevelUpMenu | 0x5AC7B0 | eax 0x1 |"}
  - {target: 0x60CF60, status: hypothesis, text: "| LoadingMenu | 0x60CF60 | **stub** |"}
  - {target: 0x5AEED0, status: hypothesis, text: "| LoadgameMenu | 0x5AEED0 | eax 0x1 |"}
  - {target: 0x60CF60, status: hypothesis, text: "| LockPickMenu | 0x60CF60 | **stub** |"}
  - {target: 0x5B3990, status: hypothesis, text: "| MagicMenu | 0x5B3990 | eax 0x7 / ecx 0x4 / esi 0x3E9(※class id) |"}
  - {target: 0x60CF60, status: hypothesis, text: "| MagicPopupMenu | 0x60CF60 | **stub** |"}
  - {target: 0x5B64C0, status: hypothesis, text: "| MainMenu | 0x5B64C0 | ecx 0x5 |"}
  - {target: 0x5BB880, status: hypothesis, text: "| MapMenu | 0x5BB880 | edi 0x15 / edi 0x2B |"}
  - {target: 0x5BCDD0, status: hypothesis, text: "| MessageMenu | 0x5BCDD0 | ebx 0x2 |"}
  - {target: 0x5BD490, status: hypothesis, text: "| NegotiateMenu | 0x5BD490 | eax 0x6 |"}
  - {target: 0x5BD880, status: hypothesis, text: "| OptionsMenu | 0x5BD880 | eax 0x2 |"}
  - {target: 0x5BDE70, status: hypothesis, text: "| PauseMenu | 0x5BDE70 | eax 0x3 |"}
  - {target: 0x5C0440, status: hypothesis, text: "| PersuasionMenu | 0x5C0440 | edi 0x8 / edi 0x9 / edi 0x1A |"}
  - {target: 0x5C0820, status: hypothesis, text: "| QuantityMenu | 0x5C0820 | eax 0x6 |"}
  - {target: 0x60CF60, status: hypothesis, text: "| QuickKeysMenu | 0x60CF60 | **stub** |"}
  - {target: 0x5CC200, status: hypothesis, text: "| RaceSexMenu | 0x5CC200 | ebx 0xA / ebx 0x5A / ebx 0x62（v793 実読） |"}
  - {target: 0x5CFD90, status: hypothesis, text: "| RechargeMenu | 0x5CFD90 | eax 0x3 / eax 0x33 |"}
  - {target: 0x5D22C0, status: hypothesis, text: "| RepairMenu | 0x5D22C0 | eax 0x5 / eax 0xF / edi 0x33 |"}
  - {target: 0x5D3D20, status: hypothesis, text: "| SaveMenu | 0x5D3D20 | edi 0x1 |"}
  - {target: 0x5D5470, status: hypothesis, text: "| SigilStoneMenu | 0x5D5470 | edi 0x2 / edi 0x18 |"}
  - {target: 0x5D5E50, status: hypothesis, text: "| SkillsMenu | 0x5D5E50 | eax 0x1 / eax 0x2 / ebx 0x4 / ebx 0x5 / ebx 0x6 / ebx 0x7 / ebx 0x63 |"}
  - {target: 0x5D6A80, status: hypothesis, text: "| SleepWaitMenu | 0x5D6A80 | eax 0x5 |"}
  - {target: 0x5D7CA0, status: hypothesis, text: "| SpellMakingMenu | 0x5D7CA0 | edi 0x2 / edi 0xE / edi 0xF |"}
  - {target: 0x5D9890, status: hypothesis, text: "| SpellPurchaseMenu | 0x5D9890 | eax 0x2 / eax 0x6 / ecx 0x2 / eax 0x3E8(※class id) |"}
  - {target: 0x5DCD70, status: hypothesis, text: "| StatsMenu | 0x5DCD70 | ebx 0x1（v792 実読） |"}
  - {target: 0x5DD3E0, status: hypothesis, text: "| TrainingMenu | 0x5DD3E0 | eax 0x6 |"}
  - {target: 0x5DDB70, status: hypothesis, text: "| VideoDisplayMenu | 0x5DDB70 | edi 0x3 / eax 0x4 |"}
  - {target: 0x1, status: hypothesis, text: "- id 候補の分布: 多くは `eax`/`edi`/`ebx` の `cmp reg,imm`。**小さい値（0x1..0x64）が button id**、`0x3E8`/`0x3E9`/`0x414` は**メニュー class id**（v792 §2.1 の 0x3E9..0x41B 帯）で button id ではない。`[部分確定]`"}
  - {target: 0x595FC0, status: hypothesis, text: "- **確定済み（実読）**: BookMenu（`0x595FC0`: id 0x1F/0x20、`0x595F30` へ）/ GenericMenu（id 分岐なし、`user0..6` 更新）/ StatsMenu（`0x5DCD70`: arg を 0..4 にクランプ→`user0`(0xFAE) 書き）/ RaceSexMenu（`0x5CC200`: id 0xA/0x5A/0x62、v793）。"}
  - {target: 0x60CF60, status: hypothesis, text: "- 走査器は生存: 8 stub を `0x60CF60`（`ret 0x8`）で正しく識別。同時に 39 を非 stub として `cmp` を抽出。**既知の実読値**（BookMenu 0x1F、RaceSexMenu 0x5A）が候補列に含まれる（手法の妥当性）。"}
  - {target: 0x3E8, status: hypothesis, text: "- 同じ抽出で `0x3E8`/`0x3E9`/`0x414`（class id 帯）が混入 → 「button id と class id の区別が必要」が観測できる。"}
値表: claims.tsv#43661-43715, targets.tsv

# v794 — 残りメニューの `[vtable+0xC]` が扱う id 集合

- 目的: 47 メニューの slot3（`[vtable+0xC]`）実体について、扱う id を列挙（1 メニュー 1 行）。no-op stub（`0x60CF60` = `ret 0x8`）は「stub」。
- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt` ＋ exe `zword/samples/Oblivion.exe`（vtable 直読）。**機械抽出**: 各 slot3 の関数を `ret` まで走査し、`cmp <reg>,0x<imm>`（`imm < 0x1000`）を列挙。
- **限界（重要）**: arg1（id）のレジスタは **menu ごとに異なる**（prologue の push 数で stack 位置がずれる）。よって下表の imm は **候補**で、id 以外（クラス ID `0x3E9`/`0x414` 等・フラグ・型）も混じる。`[部分確定]`。確定には各関数の全読が必要（本便は候補抽出＋代表の実読）。

---

## 1. 全 47 メニューの slot3 と id 候補

| Menu | slot3 | id 候補（`cmp reg,0x…`） |
|---|---|---|
| ControlsMenu | 0x59C5E0 | eax 0xC |
| TextEditMenu | 0x5DD1B0 | edx 0x2 |
| VideoMenu | 0x5DF160 | eax 0x2F / eax 0x414(※class id) |
| TileMenu | 0x5900D0 | —（getType） |
| AlchemyMenu | 0x595080 | edi 0x2 / edi 0x3 / eax 0x7 |
| AudioMenu | 0x595790 | eax 0xC |
| BookMenu | 0x595FC0 | eax 0x1F / eax 0x20（v792 実読） |
| BreathMenu | 0x60CF60 | **stub** |
| ClassMenu | 0x596FE0 | eax 0x4 |
| ContainerMenu | 0x59A400 | eax 0x4 / esi 0x7 / esi 0x8 / ecx 0x4 / esi 0x33 / edi 0x1 |
| CreditsMenu | 0x60CF60 | **stub** |
| DialogMenu | 0x59F010 | eax 0x64 |
| EffectSettingMenu | 0x59FF60 | eax 0x1F |
| EnchantmentMenu | 0x5A3160 | edi 0x2 / edi 0x18 / eax 0x8 |
| GameplayMenu | 0x5A3860 | eax 0x7 |
| GenericMenu | 0x5A3D80 | —（v792 実読: `user0..6` 更新、id 分岐なし） |
| HUDInfoMenu | 0x60CF60 | **stub** |
| HUDMainMenu | 0x5A68C0 | eax 0x9 |
| HUDSubtitleMenu | 0x60CF60 | **stub** |
| InventoryMenu | 0x5ABBC0 | eax 0x4 |
| LevelUpMenu | 0x5AC7B0 | eax 0x1 |
| LoadingMenu | 0x60CF60 | **stub** |
| LoadgameMenu | 0x5AEED0 | eax 0x1 |
| LockPickMenu | 0x60CF60 | **stub** |
| MagicMenu | 0x5B3990 | eax 0x7 / ecx 0x4 / esi 0x3E9(※class id) |
| MagicPopupMenu | 0x60CF60 | **stub** |
| MainMenu | 0x5B64C0 | ecx 0x5 |
| MapMenu | 0x5BB880 | edi 0x15 / edi 0x2B |
| MessageMenu | 0x5BCDD0 | ebx 0x2 |
| NegotiateMenu | 0x5BD490 | eax 0x6 |
| OptionsMenu | 0x5BD880 | eax 0x2 |
| PauseMenu | 0x5BDE70 | eax 0x3 |
| PersuasionMenu | 0x5C0440 | edi 0x8 / edi 0x9 / edi 0x1A |
| QuantityMenu | 0x5C0820 | eax 0x6 |
| QuickKeysMenu | 0x60CF60 | **stub** |
| RaceSexMenu | 0x5CC200 | ebx 0xA / ebx 0x5A / ebx 0x62（v793 実読） |
| RechargeMenu | 0x5CFD90 | eax 0x3 / eax 0x33 |
| RepairMenu | 0x5D22C0 | eax 0x5 / eax 0xF / edi 0x33 |
| SaveMenu | 0x5D3D20 | edi 0x1 |
| SigilStoneMenu | 0x5D5470 | edi 0x2 / edi 0x18 |
| SkillsMenu | 0x5D5E50 | eax 0x1 / eax 0x2 / ebx 0x4 / ebx 0x5 / ebx 0x6 / ebx 0x7 / ebx 0x63 |
| SleepWaitMenu | 0x5D6A80 | eax 0x5 |
| SpellMakingMenu | 0x5D7CA0 | edi 0x2 / edi 0xE / edi 0xF |
| SpellPurchaseMenu | 0x5D9890 | eax 0x2 / eax 0x6 / ecx 0x2 / eax 0x3E8(※class id) |
| StatsMenu | 0x5DCD70 | ebx 0x1（v792 実読） |
| TrainingMenu | 0x5DD3E0 | eax 0x6 |
| VideoDisplayMenu | 0x5DDB70 | edi 0x3 / eax 0x4 |

- 集計: **47 メニュー、うち 8 が stub**（BreathMenu / CreditsMenu / HUDInfoMenu / HUDSubtitleMenu / LoadingMenu / LockPickMenu / MagicPopupMenu / QuickKeysMenu）。残り 39 が実ハンドラ。
- id 候補の分布: 多くは `eax`/`edi`/`ebx` の `cmp reg,imm`。**小さい値（0x1..0x64）が button id**、`0x3E8`/`0x3E9`/`0x414` は**メニュー class id**（v792 §2.1 の 0x3E9..0x41B 帯）で button id ではない。`[部分確定]`
- **確定済み（実読）**: BookMenu（`0x595FC0`: id 0x1F/0x20、`0x595F30` へ）/ GenericMenu（id 分岐なし、`user0..6` 更新）/ StatsMenu（`0x5DCD70`: arg を 0..4 にクランプ→`user0`(0xFAE) 書き）/ RaceSexMenu（`0x5CC200`: id 0xA/0x5A/0x62、v793）。

## 2. 3 分割（重い 44 の作業単位）

- 分割 A（14）: ControlsMenu / TextEditMenu / VideoMenu / AlchemyMenu / AudioMenu / ClassMenu / ContainerMenu / DialogMenu / EffectSettingMenu / EnchantmentMenu / GameplayMenu / HUDMainMenu / InventoryMenu / LevelUpMenu。
- 分割 B（14）: LoadgameMenu / MagicMenu / MainMenu / MapMenu / MessageMenu / NegotiateMenu / OptionsMenu / PauseMenu / PersuasionMenu / QuantityMenu / RechargeMenu / RepairMenu / SaveMenu / SigilStoneMenu。
- 分割 C（13）: SkillsMenu / SleepWaitMenu / SpellMakingMenu / SpellPurchaseMenu / TrainingMenu / VideoDisplayMenu / ＋ TileMenu(getType) / GenericMenu / BookMenu / StatsMenu / 8 stubs。
- 各分割で「id 候補を実読で確定」（`cmp` の reg が arg1 か、値が button id かを 1 件ずつ確認）。本便は分割単位と候補まで。

## 陰性対照

- 走査器は生存: 8 stub を `0x60CF60`（`ret 0x8`）で正しく識別。同時に 39 を非 stub として `cmp` を抽出。**既知の実読値**（BookMenu 0x1F、RaceSexMenu 0x5A）が候補列に含まれる（手法の妥当性）。
- 同じ抽出で `0x3E8`/`0x3E9`/`0x414`（class id 帯）が混入 → 「button id と class id の区別が必要」が観測できる。

## 未確認

- 各 menu の **id 候補のどれが真の button id か**（arg1 レジスタの同定を menu ごとに要確認。本便は候補抽出）。**44 件の実読は未完**（分割 A/B/C の作業単位を提示）。
- stub メニューがクリックで親へ委譲するか（`xlist` 経由、v793 参照）。

## 来歴

- ユーザー指示 2026-12-09（v794）。C++ = objdump の `cmp reg,imm` 機械抽出 ＋ exe vtable 直読。`app/` 非接触・読み取り専用。候補抽出は `/tmp/opencode/v794_scan.py`。
