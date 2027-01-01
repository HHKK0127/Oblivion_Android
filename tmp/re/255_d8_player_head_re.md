# #255 D8 — Player 頭部/モデル適用の調査（2027-01-01）

- 状態: 調査のみ（コード・canon 未編集）。実装は人間裁定待ち。subagent 調査 + read-only capstone probe。
- probe: `/mnt/d/re/d8_probes/d8_probe{,2,3,4,5}.py`（元 `/tmp/opencode/d8_probe*.py`、read-only で `D:\re\Oblivion.exe` を読む）。

## 1. 現行 port（欠落）

- Player はデータ構造のみ（`game/player.h:20-100`）。`applyRace` は属性/技能/spell/health/height/weight のみ（`game/player.cpp:200-231`）、`NpcManager::applyRaceToPlayer` も `player.applyRace(rb)` のみ（`game/npc_manager.cpp:540-581`）。
- chargen FaceGen 入力は `ensureChargenFaceGenInput()` / `onChargenSliderChanged()`（`engine/renderer.cpp:4252-4297`）で RACE FGGS/FGGA/FGTS と PNAM/UNAM clamp による `facegen::ChargenFaceGenInput` 初期化（`character/facegen_chargen.h:24-95`）＋係数 block 更新と LOGI のみ。メッシュ添付・EGM/EGT 反映・描画先なし。`setChargenUi` は UI コールバックと `chargen::commit`（`renderer.cpp:10916-11037`、スライダ配線 `:10988-10992`）。
- `chargen::commit` は race 属性/技能/spell/name/gender のみ（`game/chargen_commit.cpp:15-78`）、live apply は `applyRaceToPlayer` のみ（`game/chargen_live_apply.h:18-49`）。
- NPC 経路: `npc_manager.cpp:255-296` で FGGS/FGGA/FGTS + RACE head 9 スロット（`facegen::buildNpcHeadPartSpecs` → `HeadPartRuntime`）、`renderer.cpp:6442-6460` で `facegen::loadNpcHeadPart`、`renderer.cpp:8521-8669` `renderNpcMeshes()` が `npcMgr->getAllNPCs()` を描画。Player は NPC 一覧に無く Player 用頭部/ボディ描画経路は 0 件（`grep -i 'player.*head|facegen.*player'` ヒットなし。`PlayerController` は Phase 31 の test actor skeleton/animator のみ `renderer.cpp:5203-5210`）。
- `race_sex_panel.{h,cpp}`・`ui_character_creation.{h,cpp}` に mesh/preview/facegen 参照なし。
- 欠落まとめ: ①Player 頭部生成・head 9 アタッチ ②目/髪ノード ③旧ノード名パレット解除 ④ボディノード名 `ModBody*` ⑤Player プレビュー用アクタ/描画先 ⑥スライダ係数→Player 頭部再構築結線。

## 2. 既存 canon（tmp/re）

- v990 は `tmp/re/y_apply_name_990.md`（冒頭に採番 v990、:8）。
- `0x5C91E0`（Done 適用鎖）: `0x5C9280/0x5C92DD`=0x716620、`0x5C934A`=0x525A70、`0x5C9353`=0x527C90、`0x5C936F`=0x52CD50、`0x5C938C/0x5C93AC`=0x5551C0、`0x5C93B4`=0x5C2F20、`0x5C93C8`=0x526CE0（:13-31）。効果: 0x525A70=NPC 頭部生成、0x5551C0=FaceGen 目/髪ノード生成、0x716620=パレット解除 walker、0x52CD50=外見データ収集、0x527C90/0x526CE0=temp ctor/dtor（:32-46）。
- `0x5C2F20`（:52-62）: 0x550240（`%08X`+ModBody/ModUpperBodyMale/Female 登録）、`[Player+0x58]` process vtable +0x5C（impl 0x602A70）/+0x31C(1)/+0x318(Player)、0x5E02E0、0x6600D0(Player,0)、0x660110(Player,1) の先頭子ノード +0x30 へ単位行列コピー、0x4D7C50、0x434020([0xB33A10],5)。名前書込・直接ステータス writer なし。
- D8 行（:122）: exe は頭部生成 0x525A70・目/髪 0x5551C0・パレット解除 0x716620・ボディ名 0x550240 を適用 / port は適用なし。0x602A70・0x434020 本体は未確認（:159,:169）。
- 先行: `tmp/re/v365_racesex_save_side_ruling.md:133-147,155-168`（0x602A70 は vfunc+0x170 で base TESNPC 取得、formType 0x24・[npc+0x104]==4 ゲート、A/B vtable 0xA73A0C）。FaceGen 段: `tmp/re/v1007_288_design.md:22-110`、`tmp/re/v1012_facegen_stages.md:21-70`（S4 0x52DED0 が BSnFaceGenNiNodeBiped/Skinned + animData を作り head[0..8] は RACE MODL 参照）。#365 残 RE は branch `365-facegen-residuals:tmp/re/v1046_facegen_residuals.md`（S7 外部重み・0x5551C0 age・0x551A00 顔DDS、Player モデルには非該当）。

## 3. 今回の追加確定（[確定(命令)]、D:\re\Oblivion.exe read-only）

- `0x525A70` は NPC/Player 共通の頭部生成関数。E8 呼出元 `0x5269DB`, `0x5292AA`, `0x5C934A`。NPC 経路 0x5292A6-AA は ecx=edi(TESNPC) + push [esi+0x104] + push esi(actor)、chargen 経路 0x5C9340-4A は ecx=edi(Player vfunc+0x170 の TESNPC) + push (vfunc+0x168 の戻り) + push Player で同じ関数を呼ぶ。
- `0x5C91E0` の実引数: `0x5551C0` は Player の vfunc+0x130(0) と +0x134(0) が返すノードに 2 回呼ばれる（0x5C9374-0x5C93B1）。
- Player vtable `0xA73A0C`: +0x130=0x4DDF90 → [this+0x3c] から 0x6F94A0(node,"BSFaceGenNiNodeBiped"(0xA46EC0)) 検索（vfunc+0x190 と +0x27C()!=0 がゲート）。+0x134=0x4DDFD0 → 同名検索で "BSFaceGenNiNodeSkinned"(0xA46ED8)。+0x170=0x4D9B40(GetBaseForm)、+0x168=0x6600B0（[this+0x104] か [this+0x588]!=0 なら [this+0x5c8]）、+0x164=0x65D720。→ 原典は Player の 2 つの FaceGen 容器ノード（Biped/Skinned）へ頭部・目/髪を適用する経路を持つ。
- `0x602A70`: formType 0x24・[npc+0x104]==4 ゲート後、0x65BA90, 0x5EF9B0, 0x65A2C0, 0x6ECC80×3, 0x4C97F0, 0x424180, 0x4440C0, 0x532C80, 0x419B30, 0x69FD20, 0x65D750×2, 0x6600D0×3, 0x4712D0, 0x477EF0 と subobject vfunc（[esi+0x58] +0x124/+0x27C/+0x300/+0x308/+0x198、[esi+0x5c] +0x30 等）を呼ぶ。0x525A70/0x52DED0/0x5551C0/0x555A00/0x550240 への direct call は 0 件（間接 vfunc の意味・ステータス再計算有無は未確定）。
- `0x434020`（extent 0x434020..0x4341C3, ret 4）: E8 呼出元 16（main loop 0x40DF36/0x40EF1F、chargen 0x5C30A2 他）。0x433A40(this,arg,0)・0x433590 を呼び、[this+0x2c] 配列と [this+0x34] の vfunc+0xc、[0xB33A1C]+0x18 の +0x28/+0x24 から比率計算、0x45A500 後 0x4523A0(2,ratio) または 0x57B950(2,ratio)（→0x582160→0x5ADEC0 UI 値設定）を呼び、末尾 [this+0x38]=6。モデル/頭部関数への直接呼出は 0 件、進捗/UI 更新系とみられる（[部分確定]、文字列参照なし）。

## 4. 残る RE 質問と提案

1. `0x525A70` の Player 向け内部: 0x52DED0（0x525F40）で作った Biped/Skinned 容器を Player のどのノードへアタッチするか（0x553600/0x65D770/0x7165B0（0x52607D/0x526144）/0x4D7C50（0x52610B）、間接 call 0x700790/0x75FA90/0x7016A0/0x7B8940/0x707530/0x551140 系の接続先）。
2. `0x602A70` 下流 callee のモデル/外見 vs ステータス分類（D9 の [部分確定] に直結）。
3. `0x434020` の意味同定（`[0xB33A10]` クラスと arg=5 段階値）。
4. スライダ更新（S2: 0x5C6390→0x5539E0、Tone 0x5C7800→0x5551C0×2）が Player の Biped/Skinned どちらを再構築するか。
5. Player body 経路（0x550240 の ModBody* 名と RACE body MODL/GMST の対応、0x5C7070 Age/Main の mesh 効果）。

推奨次単位: 実装ではなく人間裁定 + 小規模 RE。
- 裁定 (a): chargen に Player 3D プレビュー描画先を新設するか（現行 port に Player モデル描画なし、#288 S6 Tone→GPU 再構築も「描画先なし」で未結線: `D:\Oblivion_work\analysis\288_facegen_residual_triage.md:30,37`）。
- 裁定 (b): D8 を #255 から切り離し #288（顔プレビュー）+ 新規「Player モデル描画」チケットへ移すか。
- (a)=作る/(b)=分割なら、先に上記 RE 4 点（特に 0x525A70 アタッチ先と 0x602A70 callee 分類）を正典化するのが最小単位。(a)=見送るなら D8 は「未実装・要裁定」で #288 とリンクして保留。
