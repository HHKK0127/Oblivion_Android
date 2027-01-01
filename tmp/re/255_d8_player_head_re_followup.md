# #255 D8 — 追加 RE（0x525A70 の Player アタッチ先 / 0x602A70 下流 callee 分類）(2027-01-01 follow-up)

- 対象: `D:\re\Oblivion.exe`（read-only、`/mnt/d/Oblivion_work/analysis/decompiled.c` 併用。両者は同一バイナリ md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` 系）。
- repo (`/mnt/c/Users/hiroki.kogarumai/Oblivion_Android`) は未編集。本メモのみ新規作成。
- 判定の根拠は capstone 実命令 + `decompiled.c` の direct `FUN_` 参照。decompiled の direct-call graph は "直呼びのみ"（vtable 間接は、既に解決したスロット関数を root 追加して個別に走査）。
- 既存メモ: `255_d8_player_head_re.md`。

---

## 1) `0x525A70` 内で `0x52DED0` の Biped/Skinned 容器がどこへアタッチされるか

### 1.1 呼び出し引数（Player 経路）[確定(命令)]

- `0x5C91E0` の id 0x62 鎖（`0x5C9340-0x5C9353`）:
  - `ecx` = `edi` = `[Player vtable+0x170]` の戻り = `[Player+0x1c]`（`0x4D9B40: mov eax,[ecx+0x1c]; ret`）
  - `arg1` = `[0xB333C4]` = Player オブジェクト A
  - `arg2` = `A->vfunc+0x168()` の戻り。`0x6600B0`: `[A+0x588]!=0` かつ `[A+0x5c8]!=0` なら `[A+0x5c8]`、それ以外は `[A+0x104]`
- `0x525A70` 内の役割: `ebx`=base(`[actor+0x1c]`)、`ebp`=actor(`arg1`)、`esi`=arg2 の入力。
- 先頭ゲート:
  - `0x553600` = `[0xB39B80]`（null なら `0x553550` で初期化）→ FaceGen グローバル。0 なら return。[確定(命令)]
  - `*arg2==0` なら return（`0x525AB4-0x525ABA`）。
  - `byte [0xB120B4]==0` なら return（`0x525AC0-0x525AC7`）。
  - `actor == [0xB333C4]` かつ `0x65D770(actor, arg2)` が真なら return（`0x525ACD-0x525AEC`）。`0x65D770(ecx=Player, arg)` は `mov eax,[ecx+0x5c8]; ... cmp eax,[esp+4]; je -> mov al,1` のみ → **arg2 が 1st-person process `[Player+0x5c8]` のときは頭部生成をスキップ**。[確定(命令)]
  - `actor[0x3c]` が非 null なら `vfunc+8` を呼び戻り値を `[esp+0x20]` に保存。`0x477EC0(arg2, 0)`（`mov eax,[ecx+8+idx*8]; ret 4`）を `esi` に保存。
  - `esi==0` または `[esp+0x20]==0` なら `0xA53B28`「Cannot create a head for an NPC (%d) that does not have a biped-head node.」を出して return（`0x525B54-0x525B60` → `0x526203-0x526211`）。[確定(命令)]
- **既に容器が actor に付いている場合は早期 return**: `actor->vfunc+0x130(esi)`（impl `0x4DDF90`）が `[actor+0x3C]` 配下から `0x6F94A0(node,"BSFaceGenNiNodeBiped"(0xA46EC0))` で検索し非 0、または `vfunc+0x134(esi)`（impl `0x4DDFD0`）の `"BSFaceGenNiNodeSkinned"(0xA46ED8)` が非 0 なら `0x5261CD`（`0x707370(0,0.0)` 相当の後始末）へ飛び **新規生成しない**（`0x525B66-0x525B8C`）。[確定(命令)]

### 1.2 容器の取得元 [確定(命令)]

- base の `+0x1D4`（Biped 容器）と `+0x1D8`（Skinned 容器）が既に非 0 なら、その参照（必要なら `0x478C80/0x700610/0x4781A0` で複製、子 `0x405790`→`0x700790/0x75FA90/0x7016A0`→子 vfunc+0x8C コピー、`0x54D2C0`→vtable+0xA0、Skinned 側は `0x550790`/`0x523D60` で skin データ複写）を使う（`0x525BAD-0x525F11`）。
- 両方 0 かつ `base[0xE8]`（race）非 0 のときだけ `0x52DED0(&[esp+0x14], &[esp+0x18], base, 0, 0)` を `0x525F40` で呼ぶ。戻り Biped は `[esp+0x14]`、Skinned は `[esp+0x18]`。
- 直後で `[base+0x1E0] = word [race+0x2FC]`（SNAM コピー、`0x525F45-0x525F59`）。
- `0x75FA90(&[base+0x1D4], Biped)` と `0x75FA90(&[base+0x1D8], Skinned)` を `0x525F56-0x525F6C` で実行。`0x75FA90` は intrusive-refcount 代入（旧値 release、新値 InterlockedIncrement）→ **容器は base の `+0x1D4/+0x1D8` に保持**。[確定(命令)]

### 1.3 アタッチ先とアタッチ呼出 [確定/部分確定]

- アタッチ用プリミティブ: vtable **+0x84 = `0x70AF00`**。実読: `child=[esp+0x24]` の refcount 加算、`0x7074B0(child, parent)` を呼び、`byte [esp+0x28]`（第2引数 flag）が非 0 なら `parent+0xAC` のリストへ `0x4B3680` で挿入、0 なら `parent+0xB0/+0xB6` の child 配列へ `0x4B34E0` で追加。**両呼出とも flag=1 → 親の `+0xAC` リストへ追加**。[確定(命令)]
- **Biped 容器の親**:
  1. `nodeA = 0x477EC0(arg2, 0)` = `[arg2+8]`（`ecx=arg2`、idx=0）。`0x477EC0` は `return *(arg + 8 + idx*8)`。
  2. `nodeA->vtable+0x84(Biped, 1)`（`0x526054-0x526067`）。
  3. Player 経路では `arg2` は `[Player+0x104]`（3rd-person process。`[Player+0x588]!=0 && [Player+0x5c8]!=0` のときのみ `[Player+0x5c8]` だが、その場合は `0x65D770` で早期 return）。[確定(命令)]
  4. `[arg2+8]` のノード同定: `0x5EE660` は `actor->vfunc+0x168()` → `0x477EC0(0)` → その戻りの `+0x88/+0x8C/+0x90` を **頭部位置** として加算する（process が null のときだけ `actor->vfunc+0x154()` 配下を `"Bip01 Head"` / `"Bip02 Head"` 名検索するフォールバック）。→ `[arg2+8]` は「process のスロット0のシーンノード（頭部位置ノード）」。[確定(命令)]
  5. 但し `[arg2+8]` が正確に "Bip01 Head" ノードか、その vtable の +0x84 が `0x70AF00` 同一実装かは、静的には process+8 の writer/クラス vtable を追えていない → **[部分確定]**（位置フィールド +0x88..+0x90 と親アタッチ用法は確定）。
- **Skinned 容器の親**:
  1. `nodeB = ([actor+0x3C])->vtable+8`（`0x525AEC-0x525AFE` → `[esp+0x20]`）。null なら上記「does not have a biped-head node」で return。
  2. `nodeB->vtable+0x84(Skinned, 1)`（`0x526121-0x52612E`）。
  3. `[actor+0x3C]` は actor の 3D シーンノード（`0x4DA3E0` が `node=[actor+0x3C]` の `+0x54..+0x5C` に translation、`+0x30` に 9-dword 行列を書き `0x88CDC0` 等を呼ぶ。`0x525A70` 内でも `0x6F94A0` の名前検索対象）。`0x7616D0` は `mov eax,ecx; ret`（自己返し）で、FaceGen 容器 vtable `0xA64F5C` の slot +8 と同一。ただし `[actor+0x3C]` オブジェクトの vtable 実体の slot +8 を直接読んではいない → **nodeB == [actor+0x3C] 自身は [部分確定]**（NiNode 系の自己返し実装ならそうなる）。
- **`0x7165B0`（パレット/名前登録）**: `0x7165B0(node, manager)` は再帰 walker。非 null の `[node+8]` があれば `manager->vtable+0x50(name, node)` を呼び、`node->vtable+8`（自己返し）で得た子配列 `+0xB6/+0xB0` を再帰。`0x525A70` は Biped と Skinned の両方に対して、`manager = [[actor->vfunc+0x164()]+0x98]+0x7C` を引数に呼ぶ（`0x52607D`, `0x526144`）。同じ `0x7C` オブジェクトは `0x602A70` の `"magicNode"` 検索（`0x602D3A-0x602D47`）や `0x6F94A0` の名前検索にも使われる。`0x716620`（id 0x62 鎖先頭 `0x5C9280/0x5C92DD`）は同じ walker の登録解除版（`+0x50(name, 0)`）。[確定(命令)]
- **`0x4D7C50`**: `0x525A70` では Skinned 側の `0x52610B` で 1 回だけ呼ぶ。実体は 0x4D7C50..0x4D7D07（`ret 0xc`、隣接関数 `0x4D7D10` とは別関数）。`[actor+0x1C]+4==0x23`（NPC type）と `[base+0xE8]!=0` をゲートに、`0x519D20(base)`（性別）と race から `0x4D6BC0/0x4D6B90` を呼び、`0x7100A0`（3x3 行列積）で計算した 9-dword を arg1/arg2 双方へコピーし arg2 を返す = **性別・種族依存の外見/体格行列計算**。戻りは Skinned の `vfunc+0xA8` に渡される（`0x526110-0x526117`）。`0x5C2F20` でも同じ戻りを先頭子ノードの `+0x30` にコピーしている。[確定(命令)]
  - 注: `tmp/re/v346_bundle_AA_ruling.md` の「0x4D7C50=type 0x23 述語」は、ret/`int3` を越えた窓 (`0x4D7FB7` 付近) の隣接関数を拾ったものとみられる（本関数は `0x4D7D07 ret 0xc` で終端）。本件の分類には影響しない旨を記録。
- 付随設定:
  - Biped: `+0xB0(1)`, `+0xB8(1)`（`0x52600D/0x52601D`）、`+0x54..+0x5C` = globals `0xB3F9A8/AC/B0`（`0x52601F-0x52603E`）、`+0x30` = identity `0xB26DC4`（`0x526041-0x526052`）、`+0x114` = actor（`0x526071`）、`0x7165B0(Biped, manager)`（`0x52607D`）。
  - Skinned: `+0xB0(dl=(Biped==0))`, `+0xB8(al=(Biped==0))`（`0x5260AD-0x5260CD`）、`+0x54..0x5C` = 同 globals、`0x4D7C50` の返り値を `vfunc+0xA8` へ、`+0x114` = actor（`0x526138`）、`0x7165B0(Skinned, manager)`（`0x526144`）。
  - 最後に 器の vfunc+0x9C が非 0 なら `vfunc+0x78(0,1,1,1,1,0)`、`0x7016A0` で temp ref 解放、`0x707370(...,0,0.0)`（`0x526161-0x5261A8`）。
- 注記: 依頼にあった `0x7B8940` / `0x707530` / `0x551140` は `0x525A70` 自身の call 一覧に無い（`0x525A70` の call は `0x553600/0x65D770/0x477EC0/0x478C80/0x700610/0x4781A0/0x405790/0x700790/0x75FA90/0x7016A0/0x54D2C0/0x550790/0x523D60/0x478300/0x52DED0/0x4A7A60/0x4D7570/0x7165B0/0x707370/0x4D7C50/0x519D20/0x46AC70/0x46AC90/0x401F00`）。これらは `0x5551C0`（目/髪）側の処理で、`0x5C91E0` が `0x525A70` の後 `0x5C938C/0x5C93AC` で `actor->vfunc+0x130(0)` / `+0x134(0)` の各ノードに対して呼ぶ（v990 の記述通り。本便は 0x5551C0 内部を再検証していない）。

---

## 2) `0x602A70` の下流 callee 分類（モデル/外見 vs ステータス/ゲームプレイ）

### 2.1 直接 callee 一覧（`0x602A70..0x603151`、実読）

| callee | 呼出 site | 分類 | 根拠（命令/decompiled） |
|---|---|---|---|
| `0x65BA90` | `0x602AB7` | **モデル/シーン（transform）＋ process 状態** | 先頭 `0x4DA3E0`: `node=[actor+0x3C]` へ `actor->vfunc+0x174` の 3 float を `[node+0x54]`、`0x4D7AF0` の 9-dword を `[node+0x30]` へ書き `0x88CDC0` 等を呼ぶ。その他 `0x5E0DC0`(getter)/`0x65A2C0`/`0x6ECC80`/`0x4C97F0`/`0x424180`/`0x895060`/`0x452A10`/`0x674E10`/`0x674550`、末尾で `[this+0x58]->vfunc+0x400(…)`。FaceGen/S7 直呼びなし。 |
| `0x5EF9B0` | `0x602BA6` | **モデル（武器ノード/FX アタッチ）** | `0x6F94A0([actor+0x3C],"Weapon"(0xA348DC))` でノード取得。param2==0 なら `0x435CE0(0)`（`[node+0xA8]` のアタッチ物解除）。非 0 かつ `[node+0xA8]==0` なら `0x547540`(scale) + `0x53A130`（vtable `0xA565D4` のオブジェクト生成）。 |
| `0x65A2C0` | `0x602BAF` | 状態 getter | `[this+0x58]->vfunc+0x18C(&tmp)` の先頭ポインタを返す。refcount 解放のみ。 |
| `0x8AC0C0` | `0x602BC9` | 状態 getter | `mov eax,[ecx+0x30]; ret` |
| `0x6ECC80` | `0x602BE4/EBF/C1A` | 状態 getter | `mov eax,[ecx+0x40]; ret` |
| `0x4C97F0` | `0x602BF8` | フラグ述語 | `mov al,[ecx+0x24]; and al,1; ret` |
| `0x424180` | `0x602C04` | ゲームデータ（ExtraData） | `0x41E210(2)` 呼出。`0x41E210` は `BaseExtraList::GetExtraData`（文字列 0x?? の `BaseExtraList::GetExtraData` を出す）。 |
| `0x4440C0` | `0x602C21` | ゲームデータ（ExtraData 既定値） | `0x4C97F0` が真なら `0x424180(obj+0x28)`、偽なら global `[0xB35C24]` を返す。 |
| `0x532C80` | `0x602C28` | 仮想述語（ゲームプレイ） | `if (obj) return obj->vfunc+0x5C(arg) & 0xFF`（bool）。ノード操作なし。 |
| `0x419B30` | `0x602CAC` | 効果/状態の名前解決（ゲームデータ寄り） | `vfunc+0x18()` の値 5/7/1 と FourCC `0x4E534F50`(POSN)/`0x45534944`(DISE) で分岐、form 配列を走査し文字列付き記述子（`+0x1C` char*, `+0x20` len, `+0x70` ptr）を返す。副作用なし。 |
| `0x69FD20` | `0x602CE9` | **モデル（名前からノード生成）** | `[[arg+0x18] vtable+0x14]` で文字列取得後 `0x69FBF0(name)` へ tail。`0x69FBF0` は `0x439EB0(name,0,0,1)` → `0x478B90` → `0x700610`（ノード複製/生成）→ `+0x18` flag、`+0x30` identity 行列、`+0x54` translation 設定。戻りは `0x602D71` で `"magicNode"`（0xA3C834）ノードの `vtable+0x84` で AttachChild。 |
| `0x65D750` | `0x602D08/0x602D11/0x602E52` | 状態 getter（process） | `flag ? [this+0x5cc] : 0x4D8370(this)` |
| `0x6600D0` | `0x602DEF/E41/EF3/F39` | 状態 getter（process） | `flag ? [this+0x5c8] : [this+0x104]` |
| `0x4712D0` | `0x602E96` | **シーングラフ整理** | `[obj+4]` が非 0 なら `0x47CC80` へ tail。`0x47CC80` は `obj+0xC` のリンクリストを歩き、`vtable+4` 型リストに `&0xB3CD7C` を含む要素を `0x47CBD0`（`obj+0x40` 配列から除去＋子 `+0xB0/+0xB6` 再帰）で除去。stats ではない。 |
| `0x477EF0` | `0x602EAF` | **ノード付加リスト整理** | `[obj+4]` 配列（count `[obj+0xA]`）の各ポインタを refcount 減算して解放。`0x602A70` では `0x602EAF` で `node+0xAC` リストをクリア（前段の `vtable+0x84(flag=1)` が積むリスト）。 |
| `0x69E250` | `0x602DA6` | **モデル/FX（制御オブジェクト）** | 新規 0x1C を `0x69E250([ebx+0x70]+0xC, edi)` で初期化 → `0x69DED0` が `0x46B250`→RTTI cast(0xB02F9C/0xB03518)→0x114 alloc→色/scale 設定→`0x7B4280`/`0x7C6AE0`。戻りを `[this+0x60]` に格納。 |
| `0x5EE1B0` | `0x603061` | ステータス/アニメ係数（数値） | `actor->vfunc+0x288(0x2E)`/`+0x284(0x2F)` と `[this+0x58]` の `vfunc+8/+0x430/+0xB0/+0x47C` から係数を算出し、非 0 なら `actor->vfunc+0x270(1, float)` を呼ぶ。ノード/メッシュ直操作なし。 |
| **`0x4E3490`** | **`0x603137`** | **モデル/見た目＋アニメ初期化（FaceGen/EGM/EGT/TRI/si.ctl を含む唯一の経路）** | 下記 2.2 参照。 |
| `0x470D00` | `0x60312C` | 状態述語 | `0x470960(param,&param)` の hash/list lookup。 |
| `0x65D820` | `0x602FC4` | 状態フラグ getter | `mov al,byte [0xB3BB06]; ret`（setter `0x65D810`）。 |
| `0x5E0F00` | `0x602FEA` | **装備（矢）の見た目** | `0x4D6D40`+`0x485E00`→`0x4869C0`。戻りを `1` や `0xB35588` と比較し `"Arrow%d"`(0xA407AC) 文字列を作り、ノードの `vtable+0x58(name)` で子取得＋`+0x18` bit0 set（`0x603023-0x603050`）。 |
| `0x700900` | `0x602F90` | **モデル（ノード複製）** | `0x478B90`→対象ノードの `vtable+0x18`/`+0x38` を呼び戻りを返す。`0x602F90` では `"Arrow:0"`(0xA6EA84) 子ノードを複製し、`node+0xAC` をクリア後 `vtable+0x84` で再アタッチ。 |
| `0x402E30` | `0x603023` | ユーティリティ | sprintf |
| `0x402DA0` | `0x603047` | ユーティリティ | 文字列バッファ破棄（`0x401F20`） |
| `0x401F00` | `0x602D84` 他 | ユーティリティ | alloc |

（上記の他、`0x5EF9B0`/`0x65BA90` の sub-call に `0x895060`（`0x8B9F60/0x8ABDB0/0x894BD0/0x8912A0/0x8AEB80/0x88BB60` 経由）、`0x452A10`（`0x891560` にベクトル×定数渡し）、`0x4DA3E0`（scene transform）等があるが、いずれも FaceGen/S7 の関数へは直結しない。）

### 2.2 `0x4E3490` の実体と下流（重要）[確定(命令)]

- `0x4E3490` は **actor のモデル/骨格/アニメーション初期化（SetAnimation 相当）**。文字列実読: `"SetAnimation cleared 3D because %s (%08X) was moved"`、`"Actor '%s' needs to have a 'skeleton*.nif' model instead of '%s'."`、`"Bad InitAnimation for NPC ... Missing 'Idle' animation."` / `"Bad InitAnimation for Creature ... Missing 'Idle' animation."`、パス構成に `"Data\\"`, `"\\"`, `"Meshes"`, `"\\Idle.KF"`。`[actor+0x3C]` が null か `actor[2]` bit5 が立っていれば即 return（`0x4E34CA-0x4E34E2`）。
- 分岐は `*(char *)([actor+0x1C] + 4)`:
  - `'#'`(0x23) = NPC 経路（`decompiled.c:178549`、エラー文言は 178638 "for NPC"）
  - `'$'`(0x24) = Creature 経路（178690、文言は 178777 "for Creature"）
- **NPC ('#') 経路**: `0x4E1580(actor)` を呼ぶ。`0x4E1580` は同条件で `actor->vfunc+0x168()` が非 0 なら **`0x526DB0(actor)`** を呼ぶ（`0x4E159?`〜）。
- **`0x526DB0(actor)`**（`0x526DB0..0x526E70`）:
  - `actor != [0xB333C4]` なら 1 反復、`actor == [0xB333C4]` なら 2 反復（Player は `0x6600D0(0)`/`0x6600D0(1)` と `0x660110(1)` を使い 3rd/1st 両ノードを処理）。
  - 各反復: **`0x5268D0(actor, process, context)`** → **`0x47BC40(process)`** → `0x707610`/`0x707980`/`process->vfunc+0x78`/`0x707370`。
  - `0x5268D0`（`0x5268D0..0x526A24`）: `0x47AB90(race, baseflags)`, `process->vfunc+0x31C(1)`, 条件付き `0x5227A0`, **条件付き `0x525A70(actor, process)`**（`(DAT_00B120DC==0) || (DAT_00B120B4==0)` のとき）、`0x524280`, `0x524510`, `process->vfunc+0x31C(0)`。
  - `0x47BC40`（`0x47BC40..0x47C13D`）: `0x550240`（ModBody 名登録）、`0x4D7C50`（体格行列）、`0x700610`/`0x700790` 等で body 再構築、さらに **`0x558840`（EGM apply）**, `0x47AC20`→`0x52D2C0`→**`0x557E60`（EGT apply）**, `0x478A40`→`0x553620`→`0x559B50`→**`0x559330`（TRI load）** / `0x553550`→**`0x553140`（si.ctl load）** を呼ぶ。
- **NPC 経路の `0x4E3490` 末尾**: 両分岐とも `iStack_224 != 0` なら **`0x476D10(actor, 0, const)`** を呼ぶ。`0x476D10` は既存 canon で **AnimController 更新（TESAnimGroup S10 イベント処理）**（`tmp/re/v1011_animation_flow.md:38,203,206`）。`0x476D10` → **`0x476410`** → **`0x5F23B0`** → **`0x5F1910`**。`0x5F23B0(param)` は `param-0xC < 0x15`（AV 0x0C..0x20 = 21 スキル帯）のときだけ `0x5F1910` を呼ぶ。`0x476410` は武器種別に応じて skill index 0xE/0x10/0x11 を選んでいる。`0x5F1910` は既存 canon の **GetAV / GetBaseActorValue（AV/skill の getter）**（`tmp/re/b22_getter_types.md:165`, `b21_speculative_backing.md:153`, `s50_section.md:75` 0x5F23B0=熟練度）で、ステータス **読み** であって書き込みではない。既存 canon の `0x4E3490` 同定とも整合（`tmp/re/v1019_animation_design.md:101` の SetAnimation/`<weapon>TorchIdle.KF`、`0x47BC40` は `tmp/re/v365_racesex_save_side_ruling.md:167` のモデル再構築）。

### 2.3 `0x602A70` → `0x4E3490` の条件 [確定(命令)]

`0x602A70` 末尾 `0x6030F4-0x60313C`:
- `esi == [0xB333C4]`（Player A 自身）なら `0x4E3490` を呼ばない（`0x603100-0x603106`）。
- そうでない（0x5C2F20 が呼ぶ `[Player+0x58]` の twin/process 側オブジェクト B）場合:
  - `[esi+0xB0] == 1` または `2` なら skip（`0x603108-0x603116`）
  - `esi->vfunc+0x164()` が 0 なら skip（`0x603118-0x603126`）
  - `0x470D00(その戻り, 3)` が非 0 なら skip（`0x603128-0x603133`）
  - 上記を通過すると `0x4E3490(esi)` を呼ぶ（`0x603135-0x603137`）。

→ **`0x602A70` 下流で FaceGen ノード生成 (`0x52DED0`)・頭部生成 (`0x525A70`)・目/髪 (`0x5551C0`)・EGM/EGT/TRI/si.ctl 再構築 (`0x47BC40` 経由)・パレット再登録/解除 (`0x7165B0`/`0x716620`) に到達するのは、`0x4E3490` 経由のみ**（decompiled direct-call BFS depth 8、2038 関数。到達パスは以下）。
- `0x4E3490 -> 0x4E1580 -> 0x526DB0 -> 0x5268D0 -> 0x525A70 -> 0x52DED0`（FaceGen 容器）
- 同 -> `0x52DED0 -> 0x52CD50`（appearance collect）/ `0x5551C0`（eyes/hair）→ `0x551A00`（顔 DDS, v1046 §3 の age DDS 経路）/ `0x555A80`（head[1..8] attach）
- `0x4E3490 -> 0x4E1580 -> 0x526DB0 -> 0x47BC40 -> 0x558840`（EGM apply）
- `0x4E3490 -> 0x4E1580 -> 0x526DB0 -> 0x47BC40 -> 0x47AC20 -> 0x52D2C0 -> 0x557E60`（EGT apply）
- `0x4E3490 -> 0x4E1580 -> 0x526DB0 -> 0x47BC40 -> 0x478A40 -> 0x553620 -> 0x559B50 -> 0x559330`（TRI load）
- `0x4E3490 -> 0x4E1580 -> 0x526DB0 -> 0x47BC40 -> 0x478A40 -> 0x553620 -> 0x553550 -> 0x553140`（si.ctl load）
- `0x4E3490 -> 0x4E1580 -> 0x526DB0 -> 0x5268D0 -> 0x525A70 -> 0x7165B0`（パレット登録）
- `0x4E3490 -> 0x476D10 -> 0x472ED0 -> 0x4729F0 -> 0x716620`（パレット解除）
- `0x4E3490 -> 0x476D10 -> 0x476410 -> 0x5F23B0 -> 0x5F1910`（GetAV/熟練度 getter）

### 2.4 v1046 S7 / FaceGen 挙動への接触 [部分確定]

- **触れる**: `0x525A70` / `0x52DED0`（FaceGen 容器）/ `0x52CD50` / `0x5551C0` / `0x555A80` / `0x551A00`（v1046 §3 の **顔 DDS age 経路** 0x5551C0→0x551A00 側）/ `0x558840`(EGM) / `0x557E60`(EGT) / `0x559330`(TRI) / `0x553140`(si.ctl) / `0x7165B0` / `0x716620`。いずれも `0x4E3490` 経由。
- **触れない（decompiled direct-call graph 内で 0 ヒット）**: v1046 §2 の S7 修飾 8/11・9/10（`0x54F5E0`, `0x55C900`, `0x55D3CF`, `0x55D447`）、S7 per-frame／morph（`0x55D4C0`, `0x54C090`, `0x55D1B0`, `0x55C850`, `0x55CAA0`, `0x55CB50`, `0x55A3B0`, `0x55A800`, `0x54A3E0`, `0x54BEC0`, `0x54BF10`, `0x54BF70`, `0x54BFE0`）、animData 外部重み供給（`0x5E12B0`, `0x493D50`, `0x5F7310`, `0x6282B0`, `0x601790`, `0x603500`）。S2 の UI スライダ（`0x5C6390`, `0x5539E0`, `0x5C7800`）も 0 ヒット。
- **限界 [未確定]**: decompiled graph は直呼び `FUN_xxxx` のみを辿る。`0x70AF00`(vtable+0x84) の子リスト操作や `0x6F94A0` の名前検索など間接呼びの未解決スロットは別クラスの vtable 依存。また `0x4E3490` 到達は上記条件次第で、静的到達≠常時実行。

### 2.5 その他の間接呼出 [確定(命令) — スロット解決]

- `0x602A70` の `this` (`esi`) は `[Player+0x58]` 側の actor-family オブジェクト（vtable 0xA73A0C 系 or 兄弟 vtable）。主な `[esi]` slot 呼出:
  - `+0x170`=`0x4D9B40`（`[this+0x1C]` 返し）、`+0x388`=`0x6F7070`（`xor eax,eax; ret` = 常に 0）、`+0x38C`=`0x68F970`（`ret 4`）、`+0x164`=`0x4D8370`/`0x65D720`、`+0x168`=`0x6F7070`/`0x4349A0`/`0x6600B0`、`+0x18C`=`0x5E0EC0`、`+0x198`=`0x5E33B0`、`+0x2EC`=`0x60D0A0`/`0x666A70`、`+0x270`=`0x5E95D0`/`0x6631B0`。
  - 注: `0x6030F4` 付近の `+0x270`/`+0x2EC`/`+0x18C`/`+0x198` は actor-class の slot。
- `[esi+0x58]` は **HighProcess 系 vtable `0xA72684`** のオブジェクト（`[esi+0x58]` の各スロット値が `0xA72684` の値と全一致: `+0x304=0x64AD30`, `+0x124=0x6508D0`, `+0x300=0x64AD20`, `+0x308=0x64AD40`, `+0x2D0=0x6F7030`(常に -1), `+0x128=0x64B1D0`, `+0x12C=0x64B1F0`, `+0xF4=0x64B2A0`, `+0x438=0x629500`(`fld [ecx+0x158]; ret`), `+0xE8=0x64B350`, `+0x400=0x656C90`, `+0x430=0x6294E0`, `+0x47C=0x6F7070`, `+0x318=0x68F970`）。`+0x2D0` が常に `-1` のため `0x602A70` の `cmp eax,5` 分岐 (`0x602DDD`/`0x602EDE`) は静的には分岐本体が取られず、`0x602EE7..0x60305E`（Arrow 再構築ブロック）は dead の可能性が高い。
- `[esi+0x5C]` は actor 埋め込み subobject（vtable `0xA6FC4C`/`0xA739BC`）。`+0x30` slot = `0x5E5400`/`0x66B130`。返り値を `0x419B30` に渡す（active effect / 魔法効果一覧系）。
- vtable `0x70AF00` は親の子追加（前述）。`0x5C2F20` が呼ぶ `0x5F5320`/`0x5F94B0`（slot +0x318/+0x31C）は `0x602A70` の内側ではなく上流（`0x5C2F20`→`[Player+0x58]` の slot）で呼ばれる。

---

## 3) 残る未確定（[未確定]）と確認方法

1. `[arg2+8]`（Biped の親ノード）の実クラス/名前（"Bip01 Head" かどうか）と vtable +0x84 の実体。確認: process（vtable `0xA72684`）の `+8` への store を全 `.text` から列挙（`mov [reg+8]` の process メソッド内書込）し、その返り値オブジェクトの vtable を静的参照（生成 site の ctor）から追う。
2. `[actor+0x3C]` オブジェクトの vtable slot +8 が `0x7616D0`（自己返し）か。確認: `0x4D7D10` に渡されるノードの生成 site（NIF loader / scene create）の vtable を特定。
3. `0x4E3490` 内の '#' 分岐が実際に `0x526DB0` を実行するか（`iVar3 = actor->vfunc+0x168()` が Player twin B で非 0 か、`0x4796F0` や `0x4D83B0` の戻り条件）。確認: B（`0x5C2F20` の `[A+0x58]`）の vtable/field を実行時（デバッグ）か静的 ctor 書込で固定。
4. `0x47BC40` 内で `0x558840`/`0x557E60`/`0x559330`/`0x553140` がどの頂点/スロットに適用されるか（body か head[0] か）。確認: `0x47BC40` の 0x558840 呼出前の引数（`auStack_78`, `piVar11`）の由来を読む。
5. 間接 vtable 経由で S7（`0x55D4C0` 等）に到達し得るか（未解決の子ノード vtable slot の網羅）。確認: `0x525A70`/`0x47BC40` が呼ぶノードの vtable をすべて列挙して slot 先を走査。

## 4) 出所

- 2027-01-01 follow-up 調査（subagent、read-only）。probe は `/tmp/opencode/d8f_*.py`（一時）と既存 `/mnt/d/re/d8_probes/d8_probe*.py` を利用。実体 `D:\re\Oblivion.exe` と `decompiled.c` のみ参照。
- 本メモ: `/mnt/d/Oblivion_work/analysis/255_d8_player_head_re_followup.md`。
