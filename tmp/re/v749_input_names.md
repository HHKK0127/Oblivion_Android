id: v749
title: v749 — 入力軸 5 成分の名称・poll のデバイス読み・previous の delta・AttachChild
claim: 判定語 [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0x1b20, 0x1b2c, 0x70AF00, 0x1b40, 0x1b24, 0x403190, 0x1b28, 0x4031E0, 0x100, 0x1b30, 0x404150, 0x18f4
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x4046A0, status: hypothesis, text: "- 対象: poll `0x4046A0`（input manager `[0xB33398]+0x20`）、ctor `0x404150`、getter `0x403190`、ボタン判定 `0x4031E0`、`0x70AF00`（NiNode vtable `+0x84`）。"}
  - {target: 0x400000, status: hypothesis, text: "- 手段: `objdump_text.txt` 実読（`.text`）＋ `Oblivion.exe` の PE セクション対応で `.rdata`/`.data` の GUID・DIDATAFORMAT 実読（file offset = VA−0x400000−0xE00 @ .rdata）。"}
  - {target: 0xB33398, status: hypothesis, text: "- `[0xB33398]+0x20` = input manager。`0x404a76 push 0x1bd8; 0x404a7b call 0x401f00`（malloc(0x1bd8)）→ `0x404a92 call 0x404150`（ctor）→ `0x404aa5 mov [esi+0x20],eax`。ctor 呼び出し元はこの 1 件のみ。`[確定(命令)]`"}
  - {target: 0x404150, status: hypothesis, text: "- ctor `0x404150`（`ret 4`、`0x404154 sub esp,0x14`）:"}
  - {target: 0x404160, status: hypothesis, text: "- `0x404160 lea ebp,[esi+4]; 0x404164 push 0xa78f54; 0x404169 push 0x800; 0x404177 call 0x6bb260`"}
  - {target: 0x800, status: hypothesis, text: "→ `DirectInput8Create(hInstance, 0x800, {BF798030-483A-4DA2-AA99-5D64ED369700}, &[esi+4], 0)`。`[esi+4]` = **IDirectInput8A**。`[確定(命令)]`（GUID 実体は下）"}
  - {target: 0x4041b5, status: hypothesis, text: "- `0x4041b5 68 a4 8e a7 00 push 0xa78ea4` → `0x4041be call eax`（`eax=[ecx+0xc]`=IDirectInput8A::CreateDevice）→ `0x4041d1 mov [esi+0x28],eax`。`0x404203 push 0xa78e5c` → `0x40420c call eax`（`[edx+0x2c]`=SetDataFormat）→ `[esi+0x28]` = **キーボード**（GUID_SysKeyboard + c_dfDIKeyboard）。`[確定(命令)]`"}
  - {target: 0x4042c7, status: hypothesis, text: "- `0x4042c7 push 0xa78eb4` → `0x4042d0 call eax`（CreateDevice）→ `0x4042dd mov [esi+0x2c],eax`。`0x40430f push 0xa78a4c` → `0x404315 call edx`（SetDataFormat）→ `[esi+0x2c]` = **マウス**（GUID_SysMouse + c_dfDIMouse2）。`[確定(命令)]`"}
  - {target: 0x40416f, status: hypothesis, text: "- `0x40416f mov [esi+0x18f0],edi(0)`（デバイス数 0）、`0x404175 mov [esi],edi(0)`（フラグ 0）。`[確定(命令)]`"}
  - {target: 0xa78ea4, status: hypothesis, text: "| `0xa78ea4` | `0x6780a4` | `612b1d6fa0d5cf11 bfc74445 53540000` | `GUID_SysKeyboard` {6F1D2B61-D5A0-11CF-BFC7-444553540000} |"}
  - {target: 0xa78eb4, status: hypothesis, text: "| `0xa78eb4` | `0x6780b4` | `602b1d6fa0d5cf11 bfc74445 53540000` | `GUID_SysMouse` {6F1D2B60-D5A0-11CF-BFC7-444553540000} |"}
  - {target: 0xa78f54, status: hypothesis, text: "| `0xa78f54` | `0x678154` | `308079bf3a48a24d aa995d64 ed369700` | `IID_IDirectInput8A` {BF798030-483A-4DA2-AA99-5D64ED369700} |"}
  - {target: 0xa78a4c, status: hypothesis, text: "| `0xa78a4c` | `0x677c4c` | `18000000 10000000 02000000 14000000` | c_dfDIMouse2（dwDataSize=0x14） |"}
  - {target: 0xa78e5c, status: hypothesis, text: "| `0xa78e5c` | `0x67805c` | `18000000 10000000 02000000 00010000` | c_dfDIKeyboard（dwDataSize=0x100） |"}
  - {target: 0xa78c54, status: hypothesis, text: "| `0xa78c54` | `0x678054` | dwDataSize=`0x50`, dwFlags=`0x1` | c_dfDIJoystick（DW=80, DIDF_ABSAXIS） |"}
  - {target: 0x14, status: hypothesis, text: "各 dwDataSize が poll の `push 0x14`/`push 0x100`/`push 0x50` と一致。`[確定(命令)]`"}
  - {target: 0x4046A0, status: hypothesis, text: "### 1. poll `0x4046A0` の `[ecx+0x24]` デバイス呼び出し（列挙）"}
  - {target: 0x24, status: hypothesis, text: "`[ecx+0x24]` = IDirectInputDevice8A の `GetDeviceState`。poll 内の該当 call は 3 件:"}
  - {target: 0x50, status: hypothesis, text: "| A | `40470f ff d2` | `6a 50`=0x50 | `[ebx+8+4i]`（列挙ジョイスティック/ゲームパッド、最大 8） | `[ebx+0x30+i*0xa0]` |"}
  - {target: 0x100, status: hypothesis, text: "| B | `404788 ff d2` | `68 00 01 00 00`=0x100 | `[ebx+0x28]`（キーボード） | `[ebx+0x18f4]` |"}
  - {target: 0x14, status: hypothesis, text: "| C | `40482a ff d2` | `6a 14`=0x14 | `[ebx+0x2c]`（マウス） | **`[ebx+0x1b20]`** |"}
  - {target: 0x64, status: hypothesis, text: "- 各デバイスは直前で `call [vtable+0x64]`（=Poll; `0x404702`/`0x404777`/`0x40481c`）と `call [vtable+0x1c]`（=Acquire; `0x4046dc`/`0x404751`/`0x4047ea`）を踏む。Acquire 戻りが 0/1 以外なら出力バッファを memset 0（`0x4046ec`/`0x404764`/`0x404820`）。`[確定(命令)]`"}
  - {target: 0x1b20, status: hypothesis, text: "- → **`[ebx+0x1b20]〜[ebx+0x1b30]`（5 dword）を書くのは C の 1 呼び出しだけ**。A/B は別バッファで当該 5 成分に触れない。`[確定(命令)]`"}
  - {target: 0xa78f54, status: hypothesis, text: "- 補足: `.rdata` の IID 一致（`0xa78f54`=IID_IDirectInput8A）と `0x403dd0`（EnumDevices コールバック、`[edx+0x24]∈{0x14,0x15}`=ジョイスティック/ゲームパッド）で A の供給を裏取り。デバイス配列は `0x403ed1 89 74 8b 08 mov [ebx+ecx*4+0x8],esi`、件数は `0x403f2e 83 83 f0 18 00 00 01 add [ebx+0x18f0],1`、上限 8（`0x403f3f 83 fb 08 cmp ebx,8`）。`[確定(命令)]`"}
  - {target: 0x4047b2, status: hypothesis, text: "- C は `0x4047b2 lea esi,[ebx+0x1b20]` → `0x404826 push esi; 0x404827 push 0x14; 0x404829 push eax(装置); 0x40482a call edx` = `GetDeviceState(mouse, 0x14, &[ebx+0x1b20])`。`0x14`=20=c_dfDIMouse2 の dwDataSize。→ バッファは **DIMOUSESTATE2 そのもの**。`[確定(命令)]`"}
  - {target: 0x1b20, status: hypothesis, text: "| `+0x1b20` | `0x403190(1)` | マウス X（lX） | `[確定(命令)]` |"}
  - {target: 0x1b24, status: hypothesis, text: "| `+0x1b24` | `0x403190(2)` | マウス Y（lY） | `[確定(命令)]` |"}
  - {target: 0x1b28, status: hypothesis, text: "| `+0x1b28` | `0x403190(3)` | マウス Z=ホイール（lZ） | `[確定(命令)]` |"}
  - {target: 0x1b2c, status: hypothesis, text: "| `+0x1b2c` | — | マウスボタン 0..3（rgbButtons[0..3]） | `[確定(命令)]` |"}
  - {target: 0x1b30, status: hypothesis, text: "| `+0x1b30` | — | マウスボタン 4..7（rgbButtons[4..7]） | `[確定(命令)]` |"}
  - {target: 0x40433c, status: hypothesis, text: "- init: `0x40433c 89 86 20 1b 00 00` … `0x404354 89 86 30 1b 00 00`（0 代入、`xor eax,eax` @`0x40433a`）。`[確定(命令)]`"}
  - {target: 0x40482a, status: hypothesis, text: "- 実行時: C の GetDeviceState（`0x40482a`、上記）。`[確定(命令)]`"}
  - {target: 0x4047f7, status: hypothesis, text: "- Acquire 失敗時: `0x4047f7 89 06` … `0x404803 89 46 10`（`[esi]=…=[esi+0x10]=0`）。`[確定(命令)]`"}
  - {target: 0x1b2, status: hypothesis, text: "- 固定 offset の `mov [reg+0x1b2x],` は init 以外に無い（grep `20/24/28/2c/30 1b 00 00`）。`[確定(命令)]`"}
  - {target: 0x80, status: hypothesis, text: "- ボタン byte は 0x80=押下: `0x40322c f6 84 0a 2c 1b 00 00 80 test BYTE [edx+ecx+0x1b2c],0x80`。`[確定(命令)]`"}
  - {target: 0x403297, status: hypothesis, text: "- ホイールは getter(3) を符号判定: `0x403297 39 b9 28 1b 00 00 cmp [ecx+0x1b28],edi; jle`→正で 1、`0x4032a8`→負で 1。`[確定(命令)]`"}
  - {target: 0x403190, status: hypothesis, text: "- → **v747/v748 の `input2 = 0x403190(2) = [+0x1b24]` = マウス Y（lY）**。`[確定(命令)]`"}
  - {target: 0x2, status: hypothesis, text: "- 参考: c_dfDIMouse2 の dwFlags=`0x2`（DIDF_RELAXIS 相当）→ lX/lY/lZ はフレーム相対デルタ。`[部分確定]`（flags の意味は dinput.h 仕様依存）"}
  - {target: 0x1b20, status: hypothesis, text: "- 名称候補まとめ: `+0x1b20`=マウス X / `+0x1b24`=マウス Y / `+0x1b28`=マウスホイール / `+0x1b2c`/`+0x1b30`=マウスボタン（8 byte）。**「マウス X/Y/ホイール/押下」以外の候補は無い**（他デバイスは別バッファ）。`[確定(命令)]`"}
  - {target: 0x1b34, status: hypothesis, text: "### 3. previous `+0x1b34..+0x1b44` の読み手（delta）"}
  - {target: 0x404794, status: hypothesis, text: "- 書き手（v748 どおり）: `0x404794`→`0x4047cf` で current→previous コピー（`0x4047a6 89 83 34 1b 00 00` … `0x4047cf 89 8b 44 1b 00 00`）。`[確定(命令)]`"}
  - {target: 0x4031e0, status: hypothesis, text: "- **読み手 1 件** `0x4031e0`（マウスボタン判定、`ret 8`＝2 引数、`ecx`=input manager、呼び出し元 `0x5823aa` で `ecx=ebx=[0xB33398]+0x20` @`0x582230 8b 58 20`）:"}
  - {target: 0x1b40, status: hypothesis, text: "40325e: 8a 84 0a 40 1b 00 00   mov  al,BYTE PTR [edx+ecx*1+0x1b40]  ; previous ボタン"}
  - {target: 0x1b2c, status: hypothesis, text: "403265: 32 84 0a 2c 1b 00 00   xor  al,BYTE PTR [edx+ecx*1+0x1b2c]  ; current  ボタン"}
  - {target: 0x80, status: hypothesis, text: "→ **`(previous ^ current) & 0x80` = ボタンの押下/離しエッジ**。`0x1b40` は previous スナップショット内の rgbButtons 先頭（`0x1b34+0xc`）。`[確定(命令)]`"}
  - {target: 0x403236, status: hypothesis, text: "- 同関数内の `0x403236`（`f6 84 0a 40 1b 00 00 80`）/ `0x403254` も previous `+0x1b40` と current `+0x1b2c` を比較。→ **previous は delta（エッジ検出）に使われている**。`[確定(命令)]`"}
  - {target: 0x1b34, status: hypothesis, text: "- previous の**軸成分**（`+0x1b34/38/3c`）を読む命令は無い（grep `34/38/3c 1b 00 00` の読み手は snapshot 自身のみ）。軸は RELAXIS の相対値なので previous 不要、と整合。`[確定(命令)(negative)]`"}
  - {target: 0x84, status: hypothesis, text: "- 基底の仮想数: `NiNodes.h:458 NiRefObject`=1（`Destructor`）、`NiNodes.h:471 NiObject`=18（`GetType`…`Unk_12`）、`NiObjects.h:62 NiAVObject`=14（`UpdatePropertiesAndControllers`…`Unk_20`）。1+18+14 = 33 → NiNode 先頭仮想 = slot 33 = **`+0x84`** = `AddObject`。`[確定(命令)]`"}
  - {target: 0x70AF00, status: hypothesis, text: "### 5. `0x70AF00`（NiNode vtable `+0x84`）"}
  - {target: 0xA7E38C, status: hypothesis, text: "- vtable `0xA7E38C` は RTTI で **NiNode** と確定: `0xa7e388`（vtable−4）= `0xac8b84`（COL, sig=0/off=0/ptd=`0xb030e8`）→ 型名 `.?AVNiNode@@`。`[確定(命令)]`"}
  - {target: 0x84, status: hypothesis, text: "- `A7E38C` のスロット（`.rdata` 実読）: `+0x84`=`0x70AF00`, `+0x88`=`0x70B120`, `+0x8c`=`0x70B000`, `+0x90`=`0x70B250`, `+0x94`=`0x709EC0`, `+0x98`=`0x69D990`（= §4 の宣言順と一致）。`[確定(命令)]`"}
  - {target: 0x70AF00, status: hypothesis, text: "- `0x70AF00`（`ret 8`、2 引数、`ecx`=this）:"}
  - {target: 0x70af24, status: hypothesis, text: "- `0x70af24 8b d9 mov ebx,ecx`（this=親 NiNode）、`0x70af26 8b 74 24 24 mov esi,[esp+0x24]`（arg0=子 NiObject）。"}
  - {target: 0x70af3e, status: hypothesis, text: "- `0x70af3e 53 push ebx; 0x70af3f 8b ce mov ecx,esi; 0x70af41 e8 6a c5 ff ff call 0x7074b0` → `0x7074b0(ecx=子, arg=親)` は `0x7074f5 89 4e 1c mov [esi+0x1c],ecx` = **子の `m_parent`（NiAVObject `+0x1C`）に親を書く**（`0x7074b8 8b 4e 1c`＝旧親処理）。`[確定(命令)]`"}
  - {target: 0x70af59, status: hypothesis, text: "- **1 命令の根拠**: `0x70af59 8d 8b ac 00 00 00 lea ecx,[ebx+0xac]` = `&this->m_children`（NiNode `m_children // 0AC`）。続けて `0x70af67 call 0x4b3680`／`0x70af9e..0x70afa6 call 0x4b34e0` で配列へ追加。`[確定(命令)]`"}
  - {target: 0x70B120, status: hypothesis, text: "- 兄弟スロット `0x70B120`（RemoveObject）も `0x70b1e0 lea ecx,[ebx+0xac]` と `0x70b1e6 mov [esi+0x1c],ebp(0)`（親外し）で整合。`[確定(命令)]`"}
  - {target: 0x24, status: hypothesis, text: "| 1 | poll の `[ecx+0x24]` 呼び出し列挙 | 3 件（`0x40470f` ジョイスティック0x50 / `0x404788` キーボード0x100 / `0x40482a` マウス0x14） | `[確定(命令)]` |"}
  - {target: 0x4031e0, status: hypothesis, text: "| 4 | previous の読み手 1 件＋delta 断定 | `0x4031e0` が `+0x1b40`（previous ボタン）^ `+0x1b2c`（current）→ エッジ。**delta 利用** | `[確定(命令)]` |"}
  - {target: 0x84, status: hypothesis, text: "| 6 | `+0x84` スロット名 | `AddObject`（NiNode 先頭仮想 slot33） | `[確定(命令)]` |"}
  - {target: 0x70AF00, status: hypothesis, text: "| 7 | `0x70AF00` が子を追加 | `lea ecx,[ebx+0xac]`（親の子リスト）＋子 `m_parent` 設定 | `[確定(命令)]` |"}
  - {target: 0x403190, status: hypothesis, text: "- v747/v748 からの訂正は無し。`input2 = 0x403190(2) = [+0x1b24] = マウス Y`。`[確定(命令)]`"}
  - {target: 0x50, status: hypothesis, text: "- 5 成分の唯一の書き手が C であること: A は `lea edi,[ebp+0x50]`→`rep movs`（`0x4046c4`/`0x4046ce`）で `[ebx+0x30+i*0xa0]` を扱い `[ebx+0x1b20]` を参照しない。B は `lea ebp,[ebx+0x18f4]`（`0x404736`）で別領域。"}
  - {target: 0x1b40, status: hypothesis, text: "- `+0x1b40` が previous ボタンであること: snapshot で `[ebx+0x1b40] ← [ebx+0x1b2c]`（`0x4047c7`）＝ previous.rgbButtons ← current.rgbButtons（DIMOUSESTATE2 内オフセット 12）。"}
  - {target: 0x70AF00, status: hypothesis, text: "- `0x70AF00` の参照先が `m_children` であること: `+0xac` は NiNode 追加メンバのみ（`NiAVObject` は `0xAC` で終端、`STATIC_ASSERT(sizeof(NiAVObject)==0xAC)`）。兄弟 `0x70B120` も `+0xac` を触る。"}
  - {target: 0x2, status: hypothesis, text: "- c_dfDIMouse2 `dwFlags=0x2` を「DIDF_RELAXIS」と読むのは dinput.h 仕様依存（生値 `0x2` は実読確定）。lX/lY/lZ が実測で「相対」である直接証拠（実行観測）は未取得。"}
  - {target: 0x4031e0, status: hypothesis, text: "- `0x4031e0` 第 1 引数の特殊値 `8`/`9`（`0x403297`/`0x4032a8` で `[+0x1b28]` 符号＝ホイール上下と推定）と `0`/`1`（`[+0x1b48]` タイマ比較）の定義。第 1 引数が「仮想キー番号」なのか「ボタン番号」なのかは本便では未確定。"}
  - {target: 0x1b50, status: hypothesis, text: "- `[+0x1b50]`（8 byte、`0x403281 cmp BYTE [edx+ecx+0x1b50],0`）と `[+0x1b48]/[+0x1b4c]`（ctor で `[0xa28254]` 由来＝タイマ）の意味。"}
  - {target: 0x30, status: hypothesis, text: "- A/B デバイス（ジョイスティック/キーボード）状態バッファ（`[ebx+0x30+i*0xa0]`、`[ebx+0x18f4]`）の消費者（本便は writer 側のみ確認）。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `0x57E7C0` の最上位フレームループ（v748 未確認を継続）。"}
  - {target: 0x404150, status: hypothesis, text: "- 本便（v749）: ①ctor `0x404150` と GUID/DIDATAFORMAT 実読でデバイスを同定（`[esi+4]`=IDirectInput8A、`[esi+0x28]`=キーボード、`[esi+0x2c]`=マウス、列挙ジョイスティック）②poll の `[ecx+0x24]`（GetDeviceState）3 件を列挙し、5 成分はマウスの単一呼び出しが DIMOUSESTATE2 として全書込みと断定 ③`+0x1b40` の previous ボタンを `0x4031e0` が XOR しエッジ検出に使うと断定 ④xOBSE に `AttachChild` 無し（0 件）⑤`+0x84`=`AddObject`=`0x70AF00` が `lea ecx,[ebx+0xac]`＋子 `m_parent` 設定で子追加と断定。"}
  - {target: 0x1b20, status: hypothesis, text: "- **結論: 5 成分 = マウス DIMOUSESTATE2（lX@`+0x1b20` / lY@`+0x1b24` / lZ=ホイール@`+0x1b28` / ボタン 0..7@`+0x1b2c`・`+0x1b30`）。input2 = `[+0x1b24]`=マウス Y。previous はボタン エッジ専用。`AttachChild` の正体は NiNode::AddObject（`0x70AF00`）。**"}
値表: claims.tsv#41411-41481, targets.tsv

# v749 — 入力軸 5 成分の名称・poll のデバイス読み・previous の delta・AttachChild

- 対象: poll `0x4046A0`（input manager `[0xB33398]+0x20`）、ctor `0x404150`、getter `0x403190`、ボタン判定 `0x4031E0`、`0x70AF00`（NiNode vtable `+0x84`）。
- 手段: `objdump_text.txt` 実読（`.text`）＋ `Oblivion.exe` の PE セクション対応で `.rdata`/`.data` の GUID・DIDATAFORMAT 実読（file offset = VA−0x400000−0xE00 @ .rdata）。
- 判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 0. input manager の構築（デバイスの正体）

- `[0xB33398]+0x20` = input manager。`0x404a76 push 0x1bd8; 0x404a7b call 0x401f00`（malloc(0x1bd8)）→ `0x404a92 call 0x404150`（ctor）→ `0x404aa5 mov [esi+0x20],eax`。ctor 呼び出し元はこの 1 件のみ。`[確定(命令)]`
- ctor `0x404150`（`ret 4`、`0x404154 sub esp,0x14`）:
  - `0x404160 lea ebp,[esi+4]; 0x404164 push 0xa78f54; 0x404169 push 0x800; 0x404177 call 0x6bb260`
    → `DirectInput8Create(hInstance, 0x800, {BF798030-483A-4DA2-AA99-5D64ED369700}, &[esi+4], 0)`。`[esi+4]` = **IDirectInput8A**。`[確定(命令)]`（GUID 実体は下）
  - `0x4041b5 68 a4 8e a7 00 push 0xa78ea4` → `0x4041be call eax`（`eax=[ecx+0xc]`=IDirectInput8A::CreateDevice）→ `0x4041d1 mov [esi+0x28],eax`。`0x404203 push 0xa78e5c` → `0x40420c call eax`（`[edx+0x2c]`=SetDataFormat）→ `[esi+0x28]` = **キーボード**（GUID_SysKeyboard + c_dfDIKeyboard）。`[確定(命令)]`
  - `0x4042c7 push 0xa78eb4` → `0x4042d0 call eax`（CreateDevice）→ `0x4042dd mov [esi+0x2c],eax`。`0x40430f push 0xa78a4c` → `0x404315 call edx`（SetDataFormat）→ `[esi+0x2c]` = **マウス**（GUID_SysMouse + c_dfDIMouse2）。`[確定(命令)]`
  - `0x40416f mov [esi+0x18f0],edi(0)`（デバイス数 0）、`0x404175 mov [esi],edi(0)`（フラグ 0）。`[確定(命令)]`
- GUID・DIDATAFORMAT 実体（`Oblivion.exe`、`.rdata`）:
  | VA | file off | bytes | 同定 |
  |---|---|---|---|
  | `0xa78ea4` | `0x6780a4` | `612b1d6fa0d5cf11 bfc74445 53540000` | `GUID_SysKeyboard` {6F1D2B61-D5A0-11CF-BFC7-444553540000} |
  | `0xa78eb4` | `0x6780b4` | `602b1d6fa0d5cf11 bfc74445 53540000` | `GUID_SysMouse` {6F1D2B60-D5A0-11CF-BFC7-444553540000} |
  | `0xa78f54` | `0x678154` | `308079bf3a48a24d aa995d64 ed369700` | `IID_IDirectInput8A` {BF798030-483A-4DA2-AA99-5D64ED369700} |
  | `0xa78a4c` | `0x677c4c` | `18000000 10000000 02000000 14000000` | c_dfDIMouse2（dwDataSize=0x14） |
  | `0xa78e5c` | `0x67805c` | `18000000 10000000 02000000 00010000` | c_dfDIKeyboard（dwDataSize=0x100） |
  | `0xa78c54` | `0x678054` | dwDataSize=`0x50`, dwFlags=`0x1` | c_dfDIJoystick（DW=80, DIDF_ABSAXIS） |
  各 dwDataSize が poll の `push 0x14`/`push 0x100`/`push 0x50` と一致。`[確定(命令)]`

### 1. poll `0x4046A0` の `[ecx+0x24]` デバイス呼び出し（列挙）

`[ecx+0x24]` = IDirectInputDevice8A の `GetDeviceState`。poll 内の該当 call は 3 件:

| # | 命令（生バイト） | size | デバイス | 出力バッファ |
|---|---|---|---|---|
| A | `40470f ff d2` | `6a 50`=0x50 | `[ebx+8+4i]`（列挙ジョイスティック/ゲームパッド、最大 8） | `[ebx+0x30+i*0xa0]` |
| B | `404788 ff d2` | `68 00 01 00 00`=0x100 | `[ebx+0x28]`（キーボード） | `[ebx+0x18f4]` |
| C | `40482a ff d2` | `6a 14`=0x14 | `[ebx+0x2c]`（マウス） | **`[ebx+0x1b20]`** |

- 各デバイスは直前で `call [vtable+0x64]`（=Poll; `0x404702`/`0x404777`/`0x40481c`）と `call [vtable+0x1c]`（=Acquire; `0x4046dc`/`0x404751`/`0x4047ea`）を踏む。Acquire 戻りが 0/1 以外なら出力バッファを memset 0（`0x4046ec`/`0x404764`/`0x404820`）。`[確定(命令)]`
- → **`[ebx+0x1b20]〜[ebx+0x1b30]`（5 dword）を書くのは C の 1 呼び出しだけ**。A/B は別バッファで当該 5 成分に触れない。`[確定(命令)]`
- 補足: `.rdata` の IID 一致（`0xa78f54`=IID_IDirectInput8A）と `0x403dd0`（EnumDevices コールバック、`[edx+0x24]∈{0x14,0x15}`=ジョイスティック/ゲームパッド）で A の供給を裏取り。デバイス配列は `0x403ed1 89 74 8b 08 mov [ebx+ecx*4+0x8],esi`、件数は `0x403f2e 83 83 f0 18 00 00 01 add [ebx+0x18f0],1`、上限 8（`0x403f3f 83 fb 08 cmp ebx,8`）。`[確定(命令)]`

### 2. 5 成分の 1 対 1（DIMOUSESTATE2 レイアウト）

- C は `0x4047b2 lea esi,[ebx+0x1b20]` → `0x404826 push esi; 0x404827 push 0x14; 0x404829 push eax(装置); 0x40482a call edx` = `GetDeviceState(mouse, 0x14, &[ebx+0x1b20])`。`0x14`=20=c_dfDIMouse2 の dwDataSize。→ バッファは **DIMOUSESTATE2 そのもの**。`[確定(命令)]`
- DIMOUSESTATE2（DirectInput）= `LONG lX@0; LONG lY@4; LONG lZ@8; BYTE rgbButtons[8]@12`。→ 1 対 1:
  | offset | getter | 名称（書込み元） | ラベル |
  |---|---|---|---|
  | `+0x1b20` | `0x403190(1)` | マウス X（lX） | `[確定(命令)]` |
  | `+0x1b24` | `0x403190(2)` | マウス Y（lY） | `[確定(命令)]` |
  | `+0x1b28` | `0x403190(3)` | マウス Z=ホイール（lZ） | `[確定(命令)]` |
  | `+0x1b2c` | — | マウスボタン 0..3（rgbButtons[0..3]） | `[確定(命令)]` |
  | `+0x1b30` | — | マウスボタン 4..7（rgbButtons[4..7]） | `[確定(命令)]` |
- 書込み経路の列挙（5 成分すべて）:
  - init: `0x40433c 89 86 20 1b 00 00` … `0x404354 89 86 30 1b 00 00`（0 代入、`xor eax,eax` @`0x40433a`）。`[確定(命令)]`
  - 実行時: C の GetDeviceState（`0x40482a`、上記）。`[確定(命令)]`
  - Acquire 失敗時: `0x4047f7 89 06` … `0x404803 89 46 10`（`[esi]=…=[esi+0x10]=0`）。`[確定(命令)]`
  - 固定 offset の `mov [reg+0x1b2x],` は init 以外に無い（grep `20/24/28/2c/30 1b 00 00`）。`[確定(命令)]`
- ボタン byte は 0x80=押下: `0x40322c f6 84 0a 2c 1b 00 00 80 test BYTE [edx+ecx+0x1b2c],0x80`。`[確定(命令)]`
- ホイールは getter(3) を符号判定: `0x403297 39 b9 28 1b 00 00 cmp [ecx+0x1b28],edi; jle`→正で 1、`0x4032a8`→負で 1。`[確定(命令)]`
- → **v747/v748 の `input2 = 0x403190(2) = [+0x1b24]` = マウス Y（lY）**。`[確定(命令)]`
- 参考: c_dfDIMouse2 の dwFlags=`0x2`（DIDF_RELAXIS 相当）→ lX/lY/lZ はフレーム相対デルタ。`[部分確定]`（flags の意味は dinput.h 仕様依存）
- 名称候補まとめ: `+0x1b20`=マウス X / `+0x1b24`=マウス Y / `+0x1b28`=マウスホイール / `+0x1b2c`/`+0x1b30`=マウスボタン（8 byte）。**「マウス X/Y/ホイール/押下」以外の候補は無い**（他デバイスは別バッファ）。`[確定(命令)]`

### 3. previous `+0x1b34..+0x1b44` の読み手（delta）

- 書き手（v748 どおり）: `0x404794`→`0x4047cf` で current→previous コピー（`0x4047a6 89 83 34 1b 00 00` … `0x4047cf 89 8b 44 1b 00 00`）。`[確定(命令)]`
- **読み手 1 件** `0x4031e0`（マウスボタン判定、`ret 8`＝2 引数、`ecx`=input manager、呼び出し元 `0x5823aa` で `ecx=ebx=[0xB33398]+0x20` @`0x582230 8b 58 20`）:
  ```
  40325e: 8a 84 0a 40 1b 00 00   mov  al,BYTE PTR [edx+ecx*1+0x1b40]  ; previous ボタン
  403265: 32 84 0a 2c 1b 00 00   xor  al,BYTE PTR [edx+ecx*1+0x1b2c]  ; current  ボタン
  40326c: 84 c0                  test al,al
  40326e: 79 20                  jns  →（bit7=0 なら変化なし、0 を返す）
  403270: bf 01 00 00 00         mov  edi,1
  ```
  → **`(previous ^ current) & 0x80` = ボタンの押下/離しエッジ**。`0x1b40` は previous スナップショット内の rgbButtons 先頭（`0x1b34+0xc`）。`[確定(命令)]`
- 同関数内の `0x403236`（`f6 84 0a 40 1b 00 00 80`）/ `0x403254` も previous `+0x1b40` と current `+0x1b2c` を比較。→ **previous は delta（エッジ検出）に使われている**。`[確定(命令)]`
- previous の**軸成分**（`+0x1b34/38/3c`）を読む命令は無い（grep `34/38/3c 1b 00 00` の読み手は snapshot 自身のみ）。軸は RELAXIS の相対値なので previous 不要、と整合。`[確定(命令)(negative)]`

### 4. xOBSE `AttachChild`

- `grep -rn AttachChild ~/xobse` = **0 件**。→ **xOBSE に `AttachChild` の名前は無い**。`[確定(命令)(negative)]`
- 代わりに `~/xobse/obse/obse/NiObjects.h:238 class NiNode : public NiAVObject` が NiNode の仮想メソッドを列挙: `AddObject(NiObject*, UInt32)`, `RemoveObject(NiObject**, NiObject*)`, `Unk_23`, `Unk_24`, `UpdateParentTransforms`, `Unk_26`。
- 基底の仮想数: `NiNodes.h:458 NiRefObject`=1（`Destructor`）、`NiNodes.h:471 NiObject`=18（`GetType`…`Unk_12`）、`NiObjects.h:62 NiAVObject`=14（`UpdatePropertiesAndControllers`…`Unk_20`）。1+18+14 = 33 → NiNode 先頭仮想 = slot 33 = **`+0x84`** = `AddObject`。`[確定(命令)]`

### 5. `0x70AF00`（NiNode vtable `+0x84`）

- vtable `0xA7E38C` は RTTI で **NiNode** と確定: `0xa7e388`（vtable−4）= `0xac8b84`（COL, sig=0/off=0/ptd=`0xb030e8`）→ 型名 `.?AVNiNode@@`。`[確定(命令)]`
- `A7E38C` のスロット（`.rdata` 実読）: `+0x84`=`0x70AF00`, `+0x88`=`0x70B120`, `+0x8c`=`0x70B000`, `+0x90`=`0x70B250`, `+0x94`=`0x709EC0`, `+0x98`=`0x69D990`（= §4 の宣言順と一致）。`[確定(命令)]`
- `0x70AF00`（`ret 8`、2 引数、`ecx`=this）:
  - `0x70af24 8b d9 mov ebx,ecx`（this=親 NiNode）、`0x70af26 8b 74 24 24 mov esi,[esp+0x24]`（arg0=子 NiObject）。
  - `0x70af3e 53 push ebx; 0x70af3f 8b ce mov ecx,esi; 0x70af41 e8 6a c5 ff ff call 0x7074b0` → `0x7074b0(ecx=子, arg=親)` は `0x7074f5 89 4e 1c mov [esi+0x1c],ecx` = **子の `m_parent`（NiAVObject `+0x1C`）に親を書く**（`0x7074b8 8b 4e 1c`＝旧親処理）。`[確定(命令)]`
  - **1 命令の根拠**: `0x70af59 8d 8b ac 00 00 00 lea ecx,[ebx+0xac]` = `&this->m_children`（NiNode `m_children // 0AC`）。続けて `0x70af67 call 0x4b3680`／`0x70af9e..0x70afa6 call 0x4b34e0` で配列へ追加。`[確定(命令)]`
  - → **`this(親 NiNode)->AddObject(child, arg1)` 形＝「親に子を付ける」**（`AttachChild(this, child)` と同型）。engine/xOBSE 上の名称は `AddObject`。`[確定(命令)]`
  - 兄弟スロット `0x70B120`（RemoveObject）も `0x70b1e0 lea ecx,[ebx+0xac]` と `0x70b1e6 mov [esi+0x1c],ebp(0)`（親外し）で整合。`[確定(命令)]`

---

## 判定

| # | 合格条件 | 結果 | ラベル |
|---|---|---|---|
| 1 | poll の `[ecx+0x24]` 呼び出し列挙 | 3 件（`0x40470f` ジョイスティック0x50 / `0x404788` キーボード0x100 / `0x40482a` マウス0x14） | `[確定(命令)]` |
| 2 | 5 成分への 1 対 1 | **C（マウス）の単一 GetDeviceState が 5 dword 全部を書く**。A/B は別バッファ。対応は DIMOUSESTATE2 順（lX/lY/lZ/rgbButtons[8]） | `[確定(命令)]` |
| 3 | 名称候補＋未確定の明示 | X/Y/ホイール/ボタン 8 byte（他候補なし）。flags 意味は `[部分確定]` | `[確定(命令)]` |
| 4 | previous の読み手 1 件＋delta 断定 | `0x4031e0` が `+0x1b40`（previous ボタン）^ `+0x1b2c`（current）→ エッジ。**delta 利用** | `[確定(命令)]` |
| 5 | xOBSE `AttachChild` grep | 0 件 | `[確定(命令)(negative)]` |
| 6 | `+0x84` スロット名 | `AddObject`（NiNode 先頭仮想 slot33） | `[確定(命令)]` |
| 7 | `0x70AF00` が子を追加 | `lea ecx,[ebx+0xac]`（親の子リスト）＋子 `m_parent` 設定 | `[確定(命令)]` |

- v747/v748 からの訂正は無し。`input2 = 0x403190(2) = [+0x1b24] = マウス Y`。`[確定(命令)]`

---

## 陰性対照

- 5 成分の唯一の書き手が C であること: A は `lea edi,[ebp+0x50]`→`rep movs`（`0x4046c4`/`0x4046ce`）で `[ebx+0x30+i*0xa0]` を扱い `[ebx+0x1b20]` を参照しない。B は `lea ebp,[ebx+0x18f4]`（`0x404736`）で別領域。
- `+0x1b40` が previous ボタンであること: snapshot で `[ebx+0x1b40] ← [ebx+0x1b2c]`（`0x4047c7`）＝ previous.rgbButtons ← current.rgbButtons（DIMOUSESTATE2 内オフセット 12）。
- `0x70AF00` の参照先が `m_children` であること: `+0xac` は NiNode 追加メンバのみ（`NiAVObject` は `0xAC` で終端、`STATIC_ASSERT(sizeof(NiAVObject)==0xAC)`）。兄弟 `0x70B120` も `+0xac` を触る。
- `AttachChild` が無いこと: xOBSE 全 `*` を再帰 grep して 0 件。NiNode 仮想名は `AddObject`。

---

## 未確認

- c_dfDIMouse2 `dwFlags=0x2` を「DIDF_RELAXIS」と読むのは dinput.h 仕様依存（生値 `0x2` は実読確定）。lX/lY/lZ が実測で「相対」である直接証拠（実行観測）は未取得。
- `0x4031e0` 第 1 引数の特殊値 `8`/`9`（`0x403297`/`0x4032a8` で `[+0x1b28]` 符号＝ホイール上下と推定）と `0`/`1`（`[+0x1b48]` タイマ比較）の定義。第 1 引数が「仮想キー番号」なのか「ボタン番号」なのかは本便では未確定。
- `[+0x1b50]`（8 byte、`0x403281 cmp BYTE [edx+ecx+0x1b50],0`）と `[+0x1b48]/[+0x1b4c]`（ctor で `[0xa28254]` 由来＝タイマ）の意味。
- A/B デバイス（ジョイスティック/キーボード）状態バッファ（`[ebx+0x30+i*0xa0]`、`[ebx+0x18f4]`）の消費者（本便は writer 側のみ確認）。
- `0x57E7C0` の最上位フレームループ（v748 未確認を継続）。

---

## 来歴

- v748: getter の 1 始まり索引、current/previous スナップショット、書き手（init＋poll ポインタ）。未確認に「current 5 成分の名称」「poll のデバイス読み」を残した。
- 本便（v749）: ①ctor `0x404150` と GUID/DIDATAFORMAT 実読でデバイスを同定（`[esi+4]`=IDirectInput8A、`[esi+0x28]`=キーボード、`[esi+0x2c]`=マウス、列挙ジョイスティック）②poll の `[ecx+0x24]`（GetDeviceState）3 件を列挙し、5 成分はマウスの単一呼び出しが DIMOUSESTATE2 として全書込みと断定 ③`+0x1b40` の previous ボタンを `0x4031e0` が XOR しエッジ検出に使うと断定 ④xOBSE に `AttachChild` 無し（0 件）⑤`+0x84`=`AddObject`=`0x70AF00` が `lea ecx,[ebx+0xac]`＋子 `m_parent` 設定で子追加と断定。
- **結論: 5 成分 = マウス DIMOUSESTATE2（lX@`+0x1b20` / lY@`+0x1b24` / lZ=ホイール@`+0x1b28` / ボタン 0..7@`+0x1b2c`・`+0x1b30`）。input2 = `[+0x1b24]`=マウス Y。previous はボタン エッジ専用。`AttachChild` の正体は NiNode::AddObject（`0x70AF00`）。**
