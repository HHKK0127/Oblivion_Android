id: v932
title: v932 — ESM PACK / PKDT / PLDT / PTDT / PSDT と AI パッケージ評価（Lane V）
claim: /mnt/d/re/Oblivion.esm は TES4 ヘッダ（20 + u32@4 の後がトップ GRUP）。GRUP 20B ヘッダ込みで再帰走査。PACK は 7209 件、記録フラグは全件 0x0（非圧縮）、サブレコード切出しエラー 0、全体レコード数 1,167,016（REFR 等含む）。[部分確定]
status: confirmed
kind: 確定
targets: 0x11d, 0x569020, 0x649340, 0x648e40, 0x5660a0, 0x566dc0, 0x569e60, 0x629b70, 0x64b090, 0x654e7e, 0x00003000, 0x0000AA5A
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x0000AA5A, status: hypothesis, text: "4. M'aiq の 3 件（`0x0000AA5A` / `0x0000AA5C` / `0x0000AA5D`）を実例に travel の地点指定を読む（NPC_ `0x000C47EC`）。"}
  - {target: 0x0, status: hypothesis, text: "- `/mnt/d/re/Oblivion.esm` は `TES4` ヘッダ（`20 + u32@4` の後がトップ GRUP）。GRUP 20B ヘッダ込みで再帰走査。PACK は 7209 件、記録フラグは全件 `0x0`（非圧縮）、サブレコード切出しエラー 0、全体レコード数 1,167,016（REFR 等含む）。[部分確定]"}
  - {target: 0x566530, status: confirmed, text: "- exe 側ローダ `0x566530` のタグ分岐（命令実測）: `cmp eax,0x54444c50`(PLDT)→`0x5666bb`、`0x41445443`(CTDA)→`0x566763`、`0x44494445`(EDID)→`0x56668f`、`0x54444b50`(PKDT)→`0x5665b9`、`sub eax,0x54445350`(PSDT)→`0x56676e`、さらに `sub eax,0xf3` で `CTDT` も `0x566763` へ、`sub eax,0xd` で `PTDT`→`0x56671c`。`PKPT`/`PKCU` の分岐は無い。[確定(命令)]"}
  - {target: 0x566530, status: hypothesis, text: "#### 1.1 実レイアウト（exe `0x566530`）[確定(命令)]"}
  - {target: 0x254, status: confirmed, text: "- 8B: `[edi+0x254]` が 8 のとき `0x5665fc` で 8B 読み込み → `0x566609 mov ecx,[ebp-0x1c]`（=raw+0 の u32）を `[esi+0x1c]` へ、`0x56660c movsx edx,byte [ebp-0x18]`（=raw+4）を `0x5661e0`（SetType）へ。"}
  - {target: 0x5665c4, status: confirmed, text: "- 4B: `0x5665c4` で 4B 読み込み → `0x5665d7 movzx ecx,word [ebp-0x14]`（=raw+0 の u16）を `[esi+0x1c]` へ（上位 16bit は 0）、`0x5665db movsx edx,byte [ebp-0x12]`（=raw+2）を SetType へ。"}
  - {target: 0x566620, status: hypothesis, text: "- 上記以外の長さは `0x566620` で文字列 `0xa6737c`（\"File '%s' contains package data of unrecognized type.\"）を出し flags=0。8B の raw+5..+7 は exe が読まない（実データでは `000000` 4150 件、`cdcdcd` 919 件等の未初期化/ゴミ）。"}
  - {target: 0x5661e0, status: hypothesis, text: "- `0x5661e0` SetType は `[esi+0x20]` に型バイトを書き、型別に `[+0x24]`（PLDT）や `[+0x28]`（PTDT）のサブオブジェクトを解放/再確保する（型 3..6 で `[+0x28]` を解放、型 7 で `[+0x24]` を解放）。型名表は `.rdata 0xB12988` の 33 エントリ（先頭 12 が下記）。"}
  - {target: 0xB12988, status: hypothesis, text: "type  name(UESP/0xB12988)  ESM件数  主な供給"}
  - {target: 0x0, status: hypothesis, text: "- 全体で出現するビットは 0..24。bit25..31 は 0。値の上位: `0x0` 2568、`0x2` 606、`0x1000` 436、`0x300000` 229、`0x200000` 225、`0x1` 216、`0x1404` 194、`0x200002` 167、`0x4` 129、`0x1004` 123、`0x2000` 122、`0x404` 117、`0x400000` 106、`0x1400` 90、`0x401000` 89。最大値 `0x1480000`。"}
  - {target: 0x000292A7, status: hypothesis, text: "- 注意: bit11/14/15 は 1 件のみ。すべて len4 の `PACK 0x000292A7`（`EDID=XXXMeryaranExplore3`、PKDT=`82 fc 06 00`、flags=`0xFC82`、type=6、PLDT type3、PSDT time=8）の 1 件に集中。bit16 は 0 件。他の 7208 件でこれら 3 ビットは立たない。"}
  - {target: 0x00000001, status: hypothesis, text: "0   0x00000001  386  Offers services                                     0x5f1c8a/0x62cc77/0x62d33c/0x630f39/0x631f02/0x63a8bf で test byte [pkg+0x1c],1（bit9 と併用）"}
  - {target: 0x00000002, status: hypothesis, text: "1   0x00000002 1567  Must reach location                                  0x649544 shr eax,1/test al,1（0x649340 内）、0x64952b は bit1=0 で即選択"}
  - {target: 0x00000004, status: hypothesis, text: "2   0x00000004 1079  Must complete                                        0x5690b4 shr ecx,2/test cl,1（0x569020）、0x649433、0x648fda"}
  - {target: 0x00000008, status: hypothesis, text: "3   0x00000008   93  Lock doors at package start                         getter 0x4bf150（shr al,3）; 0x5e6e50 と 0x649691 で event 0x645a30"}
  - {target: 0x00000010, status: hypothesis, text: "4   0x00000010   92  Lock doors at package end                           getter 0x565db0; 0x601c75 / 0x649396 / 0x6493ff / 0x64a7a7"}
  - {target: 0x00000020, status: hypothesis, text: "5   0x00000020  141  Lock doors at location                             getter 0x565dd0; 0x5e6ee6 / 0x636dcd / 0x63c09c / 0x649a8d / 0x649bc0 / 0x652fb0 / 0x65924b"}
  - {target: 0x00000040, status: hypothesis, text: "6   0x00000040   56  Unlock doors at package start                       getter 0x565da0; 0x5e6e63 / 0x6496a5（event 0x645af0）"}
  - {target: 0x00000080, status: hypothesis, text: "7   0x00000080   55  Unlock doors at package end                         getter 0x565dc0; 0x601c23 / 0x6493a2 / 0x649636 / 0x64a7ba"}
  - {target: 0x00000100, status: hypothesis, text: "8   0x00000100  165  Unlock doors at location                           getter 0x565de0; 0x5e6f4a / 0x636e26 / 0x63c0f5 / 0x649ae7 / 0x649c1a / 0x653009 / 0x6592a5"}
  - {target: 0x00000200, status: hypothesis, text: "9   0x00000200  201  Continue if PC near                                  inline shr ...,9/test（0x5f1c7f/0x62cc6c/0x62d331/0x630f2e/0x631ef7/0x63a8b4）、0x6495cb"}
  - {target: 0x00000400, status: hypothesis, text: "10  0x00000400  676  Once per day                                        getter 0x565df0; 0x56908b/0x569096（0x569020）、ほか 19 箇所"}
  - {target: 0x00000800, status: hypothesis, text: "11  0x00000800    1  （UESP 名なし）                                     getter 0x5660a0; 0x64958f / 0x5f1c66 / 0x62cc5c ほか計 47 呼出、setter 0x56684d/0x566858（0x566830）"}
  - {target: 0x00001000, status: hypothesis, text: "12  0x00001000 1702  Skip fallout behavior                                0x5ed7b9 mov eax,[[actor+0x58]+8]; mov eax,[eax+0x1c]; shr eax,0xc/test; 0x60f0d0; clone 0x643fae-0x643fb9"}
  - {target: 0x00002000, status: hypothesis, text: "13  0x00002000  570  Always run                                           0x629e54 shr eax,0xd/test（event 0x201 へ切替）; 0x5f9568; clone 0x643f72-0x643f7d"}
  - {target: 0x00004000, status: hypothesis, text: "14  0x00004000    1  （UESP 名なし）                                     getter 0x5660b0; setter 0x5660c0（0x51249a から引数1）; 0x601d35 / 0x649586 / 0x64a3c6"}
  - {target: 0x00008000, status: hypothesis, text: "15  0x00008000    1  （UESP 名なし）                                     getter 0x5660e0; 0x569080（0x569020 内） / 0x4268f3 / 0x63a6b2; 実行時 set/clear 0x566110/0x566150"}
  - {target: 0x00010000, status: hypothesis, text: "16  0x00010000    0  （UESP 名なし）                                     実行時 set/clear 0x56613a/0x566175 のみ（TESForm flags 0x08000000 連動）"}
  - {target: 0x00020000, status: hypothesis, text: "17  0x00020000   37  Always sneak                                         clone 0x643f8d-0x643f98（bit17 をコピー）"}
  - {target: 0x00040000, status: hypothesis, text: "18  0x00040000  158  Allow swimming                                      0x5e3488 mov eax,[[actor+0x58]+8]; mov eax,[eax+0x1c]; shr eax,0x12/test; clone 0x643f58-0x643f62"}
  - {target: 0x00080000, status: hypothesis, text: "19  0x00080000   79  Allow falls                                         0x5e34de mov eax,[...pkg+0x1c]; shr eax,0x13/test; clone 0x643f3d-0x643f48"}
  - {target: 0x00100000, status: hypothesis, text: "20  0x00100000  349  Armor unequipped                                    0x629c14 shr eax,0x14/test（type=4 か bit20/21 で分岐）; 0x629db4; setter 0x60e4d7 / 0x60ee1a / 0x60f9d0"}
  - {target: 0x00200000, status: hypothesis, text: "21  0x00200000  860  Weapons unequipped                                  0x629c1d shr ecx,0x15/test; 0x629dc3; setter 0x60e4b7 / 0x60ee34 / 0x60f9ea"}
  - {target: 0x00400000, status: hypothesis, text: "22  0x00400000  388  Defensive combat                                    0x60f654 shr eax,0x16/test; setter 0x5f9f2f or [pkg+0x1c],0x400006（bit1,2,22）"}
  - {target: 0x00800000, status: hypothesis, text: "23  0x00800000   65  Use horse                                           0x601f9a shr ecx,0x17/test（[[actor+0x58]+8]+0x1c）; setter 0x60e497 / 0x60f9b5"}
  - {target: 0x01000000, status: hypothesis, text: "24  0x01000000    7  No idle anims                                       UESP のみ。0x5e0000-0x670000 の [reg+0x1c] 参照走査では bit24 の exe xref 未検出（[部分確定]）"}
  - {target: 0x566110, status: hypothesis, text: "- 補足: bit15/16 の setter `0x566110` / `0x566150` は vtable 0xa6743c の `+0x54` / `+0x60` に載る（vtable 実測）。`test edi,0x10000000`→bit15、`test edi,0x8000000`→bit16 で、`0x46b600`（基底クラス）呼出し後に記録フラグ由来ビットを反映する。つまり +0x1c は ESM 由来 flags と実行時フラグの合成先。[確定(命令)]"}
  - {target: 0x5e6e30, status: hypothesis, text: "- ドア bit3/5/6/8 の消費は `0x5e6e30-0x5e6f9c`（開始/到着時）と `0x601b80-0x601cc5`（終了時、bit7→`0x601c23`、bit4→`0x601c75`）。イベント定数は `0x645a30`（lock）と `0x645af0`（unlock）。[確定(命令)]"}
  - {target: 0x24, status: hypothesis, text: "#### 2.1 PLDT（目的地、`pkg+0x24` のサブオブジェクト）"}
  - {target: 0x5666bb, status: hypothesis, text: "- ロード: `0x5666bb` で 12B 読み → `0x5696c0` が `byte type@0 / dword radius@4 / dword value@8` に変換 → `0x565e00` が `pkg+0x24` に確保・複製（`0x569840`）。型により変換規則が異なる（`0x5696c0` のジャンプ表 `0x56970c`: type0/5→`0x5696ef`、type1→`0x5696df`、type2/3→`0x569701`、type4→`0x5696f8`）。type1 は radius を 0 にクリア、type2/3 は value=0。[確定(命令)]"}
  - {target: 0x569740, status: hypothesis, text: "- アクセサ: `0x569740` get type、`0x5697a0` get radius/value（type 1/FF は 0）、`0x5697e0` get FormID（type0 のみ）、`0x569800` get cell FormID（type1 のみ）、`0x569820` get object FormID（type4 のみ）、`0x569830` get object type 数値（type5 のみ）。[確定(命令)]"}
  - {target: 0x648e40, status: hypothesis, text: "- 消費先:  `0x648e40`（パッケージ更新）は選択パッケージの PLDT type を `0x569740` で見て type==2（Near current location）ならセル遷移処理（`0x6ecc80`/`0x4d6670`/`0x4d7a20`）へ。`0x5eb400`（種別 6 Travel の更新ヘルパ）は `0x566d00`→PLDT 参照が type3（Near editor location）なら `0x566db0`→`0x5697a0` で radius を取り、`pkg type==6` と合わせて移動先を処理。`0x566dc0` は PLDT type==3 かつ actor 側条件で時刻/スケジュールを判定する。型別ハンドラ（例: Travel）は `pkg+0x24` を直接参照。 [確定(命令)＋部分確定]"}
  - {target: 0x2c, status: hypothesis, text: "#### 2.2 PSDT（時間・スケジュール、`pkg+0x2c` インライン 8B）"}
  - {target: 0x56676e, status: hypothesis, text: "- ESM raw 8B: `month u8@0`、`dow u8@1`、`date u8@2`、`time u8@3`、`duration u32@4`。ロードは `0x56676e`→`0x569d80`→`0x565f80` で `pkg+0x2c` にコピー（`0x569dd0`）。[確定(命令)]"}
  - {target: 0xFF, status: hypothesis, text: "- ESM 分布（7209）: month は全件 `0xFF`（255）; dow は `0xFF` 6903、ほか 0..10 が各 11〜53 件; date は 0 が 7134、残り 75 件が 1..29; time は `0xFF` 3295、0..23 が全て出現（0:411, 6:405, 8:376, 18:348, 12:314, 20:274, ...）; duration は 0 が 3375、2:838, 4:540, 6:471, 3:400, 12:312, 8:302, 1:203, 13:202, 7:152, 5:143、最大 46 等。 [部分確定]"}
  - {target: 0x569020, status: hypothesis, text: "- 消費先 `0x569020`（PackageSelect_Main）: `pkg+0x2c` を `esi` に取り、`byte[esi+3]`（time）と `dword[esi+4]`（duration）を読む（`0x5690e0-0x5690e4`）。"}
  - {target: 0x402b80, status: hypothesis, text: "- month 比較: `0x402b80`（GameMonth, `[0xB332E0+4]`）の値−1 と `byte[esi+0]` 比較（`0x56912c-0x569145`）。"}
  - {target: 0x402ba0, status: hypothesis, text: "- date 比較: `0x402ba0`（GameDay, `+8`）−1 と `byte[esi+2]` 比較（`0x56910d-0x569125`）。"}
  - {target: 0x567c00, status: hypothesis, text: "- dow 比較: `0x567c00(pkg, flag)` が `0x402c40`（GameDaysPassed%7）と `byte[pkg+0x2d]`（=PSDT byte1）を曜日パターン表で判定（`0x569186-0x56919d`、ジャンプ表 `0x567c74`、11 ケース）。[確定(命令)]"}
  - {target: 0x402bd0, status: hypothesis, text: "- time 比較: `0x402bd0`（GameHour float, `+0xC`）を第 3 引数に `0x568eb0(byte[esi+3], dword[esi+4], hour)` を呼び、24h 跨ぎ窓を判定（`0x56919f-0x5691c7`）。[確定(命令)]"}
  - {target: 0x566dc0, status: hypothesis, text: "- `0x566dc0`（0x649340・型別ヘルパから呼ばれる）も `pkg+0x2c` の time/duration を読み、同様の時間窓チェックを行う（`0x566dc0-0x566e..`）。[確定(命令)]"}
  - {target: 0x28, status: hypothesis, text: "#### 2.3 PTDT（対象、`pkg+0x28` のサブオブジェクト）"}
  - {target: 0x56671c, status: hypothesis, text: "- ロード: `0x56671c` で 12B 読み → `0x56a0a0` が変換 → `0x565ec0` が `pkg+0x28` に確保・複製（ctor `0x569e40`、初期 type=2）。オブジェクトは `byte type@0 / dword value@4 / dword count@8`。[確定(命令)]"}
  - {target: 0x569e50, status: hypothesis, text: "- アクセサ: `0x569e50` get type、`0x569e60` get value（type0 のみ）、`0x569e70` get value（type1 のみ）、`0x569e80` get value（type2 のみ）。型: 0=Specific reference、1=Object ID、2=Object type（UESP）。[確定(命令)]"}
  - {target: 0x569020, status: hypothesis, text: "- 消費先: `0x569020` は選択パッケージ `[edi+0x28]` を取り、`0x569e60`（type0 の FormID）を算出して `0x5691d7-0x5691dc` で CTDA 評価 `0x56a950(condList=pkg+0x34, actor=ebp, target=eax)` の第 3 引数へ渡す。`0x648ed0`（更新処理）は PTDT の type 0/1/2 を `0x569e50` で分岐し、参照先アクター/オブジェクトを取得（`0x569e60` / `0x569e70` / `0x569e80`、`0x648fda-0x649096`）。[確定(命令)]"}
  - {target: 0x566763, status: hypothesis, text: "- CTDA（24B）と CTDT（20B）はどちらも `0x566763` → `0x56a7b0` に渡され、`0x56a7b0` はタグ `0x54445443`(CTDT) と `0x41445443`(CTDA) の両方を受理して 24B の条件オブジェクトを `pkg+0x34` リストへ追加する（`0x56a7e6`/`0x56a7f4`/`0x56a7fb push 0x18`、`0x56ae00`）。評価は `0x5691dc`→`0x56a950`。[確定(命令)]"}
  - {target: 0x2c, status: hypothesis, text: "- まとめ: 目的地＝`PLDT`（type 0 Near reference は REFR/ACHR/ACRE の FormID、1 は CELL、2/3 は radius のみ、4 は base object、5 は object type 数値）。時間＝`PSDT`（`pkg+0x2c` 固定 8B）。対象＝`PTDT`（`pkg+0x28`、type 0=a placed ref、1=base object、2=object type、count 付き）。条件＝`CTDA`/`CTDT`（`pkg+0x34` リスト）。`PKPT`/`PKCU` は存在せず、`PKDT` が型/フラグの唯一の入口。[確定(命令)＋部分確定]"}
  - {target: 0x5e0330, status: hypothesis, text: "- 高レベル呼出鎖: `0x5e0330` が `0x468670` を呼び、`0x4686af call 0x569020` で PackageSelect_Main を実行。`0x648e40` が `0x648e4b call 0x5e0330` で結果を得て `[process+0x8]`（現在パッケージ）へ設定する。`0x648e40` は `0x649340`（AiUpdateDispatch）から `0x6493b7`（現在パッケージが無い時）と `0x6495bd`（切替時）で呼ばれる。`0x6588c0`（UpdateAiProcess）→`0x649340`（`0x6588fa`）が毎フレームの入口。"}
  - {target: 0x569020, status: hypothesis, text: "- `0x569020` のループ（`0x468670` が `0x4686ac lea ecx,[eax+0x10]` を渡し、`ecx` の `[0]`/`[4]` をリンクリスト先頭/次として走査）:"}
  - {target: 0x569080, status: hypothesis, text: "- フラグ述語: `0x569080 call 0x5660e0`（bit15）、`0x569089/096 call 0x565df0`（bit10 Once per day）。bit10 が立っていれば `0x4200c0(actor+0x44, pkg)` が true なら除外。bit15 のみ（bit10=0）なら除外（`0x56909d je 0x5691e5`）。"}
  - {target: 0x5690b4, status: hypothesis, text: "- bit2（Must complete）: `0x5690b4 mov ecx,[edi+0x1c]; shr ecx,2; test cl,1`。bit2 が立ち、`[esp+0x14]==edi`（`0x5e0380(actor)` が返した現在パッケージと一致）なら `0x567280(pkg, actor)`→ actor の process vtable `+0xc0` の結果が真のとき除外（`0x5690cf jne 0x5691e5`）。"}
  - {target: 0x5691c9, status: hypothesis, text: "- CTDA: `0x5691c9-0x5691dc`。`[pkg+0x28]`（PTDT）→`0x569e60`（type0 FormID）を target として `0x56a950` に渡し、真なら `0x569217` へ進み選択パッケージを `edi` として返す（`0x5692d5 mov eax,edi`）。"}
  - {target: 0x569020, status: hypothesis, text: "- 0x569020 は「最初に一致したパッケージを返す」first-match。優先度フィールドは読まない。"}
  - {target: 0xa72d64, status: hypothesis, text: "- AI プロセス vtable `0xa72d64` の `+0x18` は `0x6588c0`（UpdateAiProcess）。HighProcess vtable `0xa71814` の `+0x18` は `0x629b70`、`+0x36c` は `0x64b090`（`movzx eax,byte [ecx+0x11d]; ret`）。`0x64b080` は隣の `byte [ecx+0x11c]` を signed で返す別 getter。"}
  - {target: 0x629b70, status: hypothesis, text: "- 更新ゲート `0x629b70` は自身の vtable `+0x36c`（=0x64b090）を 3 回呼び、`0`（`0x629b7e`）または `4`（`0x629b8e`）または `9`（`0x629b9f`）のときだけ本体へ進み、それ以外は即 `al=0` で戻る。本体で `0x629c58 call 0x649340` を実行し、戻り al が真なら「パッケージ開始」側のリセット処理（vtable `+0x38c(0)`、`+0xbc(0)`、`+0x394(0)`、`+0x594(actor)`、`[esi+0x25d]=0`、`[esi+0x1b4/0x260/0x1b0/0x1e8]=0`、`[esi+0x1cc]=0`、`[esi+0x278]=0`、`[esi+0x244]=0` 等）を走らせる（`0x629c99-0x629d38`）。"}
  - {target: 0x11D, status: hypothesis, text: "- 状態バイト `[process+0x11D]` の書込箇所（objdump 全 `+0x11d]` 走査、非スタックのみ）:"}
  - {target: 0x64b536, status: hypothesis, text: "- `0x64b536`: `mov byte [esi+0x11d],bl`（初期化/リセット関数内、同時に `+0x11c=bl`, `+0x120=0`, `+0x124=0x7f`）。"}
  - {target: 0x654e7e, status: hypothesis, text: "- `0x654e7e`: `mov byte [esi+0x11d],bl`（引数 bl の状態を `+0x120`/`+0x124` と共に復元/設定）。"}
  - {target: 0x64b88e, status: hypothesis, text: "- `0x64b88e`: `mov al,[esi+0x11d]; mov [edi+0x11d],al`（別プロセスへコピー）。"}
  - {target: 0x6553b5, status: hypothesis, text: "- `0x6553b5`: `mov byte [esi+0x11d],bl`（直前 `0x6553ab neg bl; sbb bl,bl; and bl,5; add bl,4` → 引数が 0 なら 4、非 0 なら 9）。"}
  - {target: 0x656f20, status: hypothesis, text: "- `0x656f20`: `mov byte [esi+0x11d],1`、`0x656f29`: `mov byte [esi+0x11d],6`（同関数内、状態ディスパッチ表 `0x657328` のケース）。"}
  - {target: 0x656fc6, status: hypothesis, text: "- `0x656fc6`: `mov [esi+0x11d],bl`（退避値復帰）、`0x657169`: `0` に一時クリア→`0x6571c3`: bl 復帰、`0x657246`: `0`（条件成立時）、`0x6572f8`: `0`（`[esi+0x120]=0` と同時）。"}
  - {target: 0x654e7e, status: hypothesis, text: "- 即値書込は 0/1/4/6/9 のみ確認。5 は即値書込なし（コピー経路 `0x654e7e`/`0x64b88e` か保存値由来の可能性）。[部分確定]"}
  - {target: 0x649340, status: hypothesis, text: "- `0x649340` は `0x649417` で `ebp=[esi+8]`（候補パッケージ）の `+0x18 != -1` を確認し、`0x649433` で bit2（Must complete）を見る。bit2=0 なら `0x649509` で bit1（Must reach location）を見て、bit1=0 なら即選択、bit1=1 なら `0x566dc0(pkg, actor, 0, 24.0)`（`0xa30634`）で時間窓を問い合わせ、actor クラス/`0xb152b0` 表の型値 `0x2c` 比較を行う。"}
  - {target: 0x64958f, status: hypothesis, text: "- `0x64958f` で新候補の bit11（0x800、getter `0x5660a0`）が立っていれば `0x5eae70(actor)` を呼び、現行パッケージの vtable `+0x10` を `(1)` で呼ぶ（現行パッケージ終了）。`0x6495cb` で bit9（Continue if PC near）が立っていれば `0x6ecc80(actor)` と player を比較して条件分岐。"}
  - {target: 0x5f1590, status: hypothesis, text: "- パッケージ切替の実行は `0x5f1590`（actor, newPkg, flag）。旧パッケージ vtable `+0x10` 呼出し、`process+0x8 = newPkg`、`process+0x4 = 0`、`0x5e8de0` 呼出し（Door lock 等）を行う（`0x5f15c3`/`0x5f17ef-0x5f1804`）。"}
  - {target: 0x601b80, status: hypothesis, text: "- パッケージ終了/停止の入口 `0x601b80` は vtable `+0x184` で現行パッケージを取り、bit7→`0x645af0`（`0x601c23`）、bit4→`0x645a30`（`0x601c75`）のドアイベントを実行後、`0x5eae70` を呼ぶ（`0x601d21`）。"}
  - {target: 0x5eae70, status: hypothesis, text: "- `0x5eae70` は現行パッケージ vtable `+0x174` / `+0x178(0)` で `[process+8]=0` にし、型 0x16（Mount Horse）などで専用ブランチ、終了時 vtable `+0x10` 等を処理する。"}
  - {target: 0x5661e0, status: hypothesis, text: "- 型固有の入口: 各型ファクトリが `0x5661e0`(SetType) と `0x5f1590` を呼ぶ。型 5（Wander）では `0x5ebc9b cmp byte [ecx+0x20],0x5` で現行パッケージが Wander のとき `[process+0x4]=0` をクリアする（`0x5ebca1`）。旅行（型 6）は `0x5eb44d cmp byte [edi+0x20],0x6` で専用ヘルパ `0x5eb400` を使う。[確定(命令)]"}
  - {target: 0x000C47EC, status: hypothesis, text: "- `NPC_ 0x000C47EC`: EDID `Maiqtheliar`、FULL `M'aiq the Liar`。PKID は順に `0x0000AA5A` / `0x0000AA5C` / `0x0000AA5D`（`v932_probe_out.txt`）。ACBS=`02800000fa004d010000280001000000`、AIDT=`050064320000000000000000`。 [確定(命令)]"}
  - {target: 0x0000AA5A, status: hypothesis, text: "PACK 0x0000AA5A EDID=MaiqWander  rawlen=81"}
  - {target: 0x00003000, status: hypothesis, text: "PKDT 8   00 30 00 00 00 00 00 00 → flags=0x00003000 type=0 (0xB12988=Find、EDID 名は Wander と不一致)"}
  - {target: 0x0001C66C, status: hypothesis, text: "PTDT 12  01 00 00 00 6c c6 01 00 14 00 00 00 → type=1 (Object ID), FormID=0x0001C66C (MISC Callipers01), count=20"}
  - {target: 0x0000AA5C, status: hypothesis, text: "PACK 0x0000AA5C EDID=MaiqTravel1 rawlen=94"}
  - {target: 0x00003000, status: hypothesis, text: "PKDT 8   00 30 00 00 06 00 00 00 → flags=0x00003000 type=6 (Travel)"}
  - {target: 0x000BE559, status: hypothesis, text: "PLDT 12  00 00 00 00 59 e5 0b 00 00 00 00 00 → type=0 (Near reference), FormID=0x000BE559, radius=0"}
  - {target: 0x000BE559, status: hypothesis, text: "→ 対象 0x000BE559 は REFR \"Courier4AnvilMarker\"（base 0x3B、cell GRUP 0x000F2416、pos [-190574.1,-25981.9,427.3]）"}
  - {target: 0x0000AA5D, status: hypothesis, text: "PACK 0x0000AA5D EDID=MaiqTravel2 rawlen=94"}
  - {target: 0x00003000, status: hypothesis, text: "PKDT 8   00 30 00 00 06 36 15 40 → flags=0x00003000 type=6 (Travel), raw+5..7 はゴミ (36 15 40)"}
  - {target: 0x00181C67, status: hypothesis, text: "PLDT 12  00 00 00 00 67 1c 18 00 00 00 00 00 → type=0 (Near reference), FormID=0x00181C67, radius=0"}
  - {target: 0x00181C67, status: hypothesis, text: "→ 対象 0x00181C67 は REFR \"SQ2Marker\"（base 0x3B、cell GRUP 0x000F2416、pos [83397.1,-139413.8,508.3]）"}
  - {target: 0xFF, status: hypothesis, text: "- M'aiq の travel 地点指定は PLDT type0（Near reference）の FormID が置き換え参照（REFR マーカー）を指す。`MaiqTravel1`/`MaiqTravel2` はどちらも PSDT で time=0xFF（時間無制限）、CTDA 1 件を持つ。`MaiqWander` は型 0（Find）で、地点は PLDT type3（Near editor location, radius=999999）、対象は PTDT type1 の `MISC Callipers01`（count=20）。[確定(命令)]"}
  - {target: 0x0009761C, status: hypothesis, text: "Wander  PACK 0x0009761C EDID=SEBruscusDannusWanderAtHome  type=5"}
  - {target: 0x00000100, status: hypothesis, text: "PKDT  8B: 00 01 00 00 05 cd cd cd → flags=0x00000100 (bit8 Unlock doors at location), type=5 (Wander)"}
  - {target: 0x14, status: hypothesis, text: "PSDT  8B: ff ff 00 14 0a 00 00 00 → month=FF dow=FF date=0 time=0x14(20) duration=10"}
  - {target: 0x000970E2, status: hypothesis, text: "Travel  PACK 0x000970E2 EDID=SE32GuardBoss  type=6"}
  - {target: 0x00002002, status: hypothesis, text: "PKDT  8B: 02 20 00 00 06 00 00 00 → flags=0x00002002 (bit1 Must reach location, bit13 Always run), type=6"}
  - {target: 0x00097100, status: hypothesis, text: "PLDT  12B: 00 00 00 00 00 71 09 00 00 00 00 00 → type=0 (Near reference), FormID=0x00097100, radius=0"}
  - {target: 0x00097100, status: hypothesis, text: "→ 地点フィールド PLDT は type0 で FormID 0x00097100 を指し、解決先は REFR \"SE32GuardBossMarker\"（pos [-3382.9,-63636.0,951.0]）。全 Travel 1924/1924 が PLDT を持つ。"}
  - {target: 0x000097C9, status: hypothesis, text: "No-PLDT 対照: PACK 0x000097C99 EDID=E3SoldierFollowCaptain  type=7 (Accompany)"}
  - {target: 0x00002004, status: hypothesis, text: "EDID 23 / PKDT 8B: 04 20 00 00 07 9f 89 00 → flags=0x00002004 (bit2, bit13), type=7"}
  - {target: 0x0005466E, status: hypothesis, text: "PSDT 8B: ff ff 00 ff 03 00 00 00 / PTDT 12B: 00 00 00 00 6e 46 05 00 2c 01 00 00 → type=0, FormID=0x0005466E, count=300"}
  - {target: 0x24, status: hypothesis, text: "条件3 目的地/時間/対象の供給元とオフセット・exe 消費先（PLDT=0x24 / PSDT=0x2c / PTDT=0x28 / CTDA,CTDT=0x34）→ PASS（§2）"}
  - {target: 0x569020, status: hypothesis, text: "条件4 パッケージ評価の入口 VA と状態値・割り込み/完了条件（0x569020、0x648e40、0x649340、0x629b70、0x64b090、状態 0/1/4/6/9）→ PASS（§3）"}
  - {target: 0xAA5C, status: hypothesis, text: "条件5 M'aiq 3 件の travel 地点指定（0xAA5C→REFR Courier4AnvilMarker、0xAA5D→REFR SQ2Marker、0xAA5A=type0/PLDT type3/PTDT MISC Callipers01）→ PASS（§4）"}
  - {target: 0x9761C, status: hypothesis, text: "条件6 陰性対照（wander 0x9761C vs travel 0x970E2、PLDT type3 FormID なし vs type0 FormID あり、PLDT なし Accompany 0x97C99）→ PASS"}
  - {target: 0x01000000, status: hypothesis, text: "- PKDT bit24（No idle anims, 0x01000000、ESM 7 件）は UESP 名のみで、exe のパッケージコード帯（`0x565d00-0x56a000` / `0x5e0000-0x670000`）에서 `[reg+0x1c]` を直接読む bit24 検査を見つけられなかった。間接テーブル/別構造体経由の可能性未確認。"}
  - {target: 0x000292A7, status: hypothesis, text: "- bit11/14/15 は ESM 全数で 1 件（`0x000292A7`, flags `0xFC82`）だけに立つ。UESP に対応名が無く、exe の getter/setter（0x5660a0 / 0x5660b0 / 0x5660c0 / 0x5660e0）は存在するが、意味名は未確定。"}
  - {target: 0x11D, status: hypothesis, text: "- 状態バイト `[process+0x11D]` の値 5 は保存値・コピー経路以外の即値書込を確認できず、生成条件（`0x654e7e` の呼出元引数）は未追跡。また `0x656f20`(1) / `0x656f29`(6) / `0x6553b5`(4 または 9) の各遷移条件の高レベル意味（何のサブ状態か）は命令列のみで、フラグ名の同定は未実施。"}
  - {target: 0x569020, status: hypothesis, text: "- `0x569020` の `0x567280`（vtable `+0xc0`）が返す predicate の意味（「完了」か「強制切替」か）は未確定。ここでは「bit2 と現行一致時に該当パッケージを除外する」命令事実のみ記載。"}
  - {target: 0x35, status: hypothesis, text: "- M'aiq の CTDA 1 件（func index 0x35, param1 0xAA5B）の条件関数名・判定意味は未同定（CTDA レコードの構造把握のみ）。PLDT type0 の参照先 19 件（全 PLDT type0）と PTDT type0 の MISSING 271 件は mod index 0 以外/存在しない FormID の解決で未確定。"}
  - {target: 0x5660a0, status: hypothesis, text: "- bit24 と bit11/14/15 の意味を確定するには、xEdit `wbDefinitionsTES4` のフラグ名定義と、`0x5660a0` 呼出元 47 件の実オブジェクト型（パッケージ以外の +0x1c 流用が混ざっていないか）を照合する。"}
  - {target: 0x654e7e, status: hypothesis, text: "- 状態機械の完全化は `0x654e7e` 呼出元、`0x656e84` 呼出元（`0x650...` の HighProcess 更新系列）を追い、状態 0/1/4/6/9 の各番号に名前を付ける作業が次段。"}
  - {target: 0x24, status: hypothesis, text: "- 実装側への反映候補（Lane V 範囲外）: CTDT 20B の `conditionCount` 扱い、`pkg+0x24/+0x28/+0x2c` 相当の PLDT/PTDT/PSDT 型保持は既存 `AIPackageData` で既に raw オフセット一致を確認済みのため変更不要。"}
  - {target: 0x569020, status: hypothesis, text: "- 状態機械の入口（パッケージ評価関数）は発見できた（`0x569020`、`0x648e40`、`0x649340`、`0x629b70`、状態 getter `0x64b090`）ため、停止条件「入口が見つからない場合」には該当しない。ただし状態値 5 の生成条件と bit24 の exe 参照は上記「未確認」として探索範囲（`/tmp/opencode/objdump_text.txt` 全体の `+0x11d]` / `+0x1c]` 走査、パッケージ帯 `0x565d00-0x56a000` と `0x5e0000-0x670000`）を明示して停止する。"}
値表: claims.tsv#47741-47855, targets.tsv

# v932 — ESM PACK / PKDT / PLDT / PTDT / PSDT と AI パッケージ評価（Lane V）

計測日: 2026-12-16。Lane V（`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし、正典 read-only）。
入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。
probe: `/tmp/opencode/v932_probe.py`（結果 `/tmp/opencode/v932_probe_out.txt` / `v932_summary.json`）、`/tmp/opencode/v932_probe2.py`（`v932_probe2_out.txt`）、`/tmp/opencode/v932_probe3_out.txt`。逆アセンブリは `/mnt/d/re/objdump_text.txt` を `/tmp/opencode/objdump_text.txt` に複製して検索（行番号は複製側）。

## 質問

1. PACK のサブレコード種別を全数集計（件数・レコード数・サイズ分布）。PKDT フラグ語の全ビットと exe 参照箇所。
2. 目的地・時間・対象の供給元を種別ごとに示す（実タグ・オフセット・exe 消費先）。
3. AI 状態機械の入口（パッケージ評価の関数）と遷移条件（VA・状態値・割り込み/完了条件）。
4. M'aiq の 3 件（`0x0000AA5A` / `0x0000AA5C` / `0x0000AA5D`）を実例に travel の地点指定を読む（NPC_ `0x000C47EC`）。
陰性対照: 単純な wander 1 件と travel 1 件の対比（実 PACK FormID とサブレコード一覧）。

## 事実

### 0. 走査条件と全体像 [確定(命令)]

- `/mnt/d/re/Oblivion.esm` は `TES4` ヘッダ（`20 + u32@4` の後がトップ GRUP）。GRUP 20B ヘッダ込みで再帰走査。PACK は 7209 件、記録フラグは全件 `0x0`（非圧縮）、サブレコード切出しエラー 0、全体レコード数 1,167,016（REFR 等含む）。[部分確定]
- 実 PACK タグは 7 種のみ: `PKDT` `PSDT` `EDID` `PLDT` `CTDA` `PTDT` `CTDT`。`PKPT` / `PKCU` / `PKID` は PACK 内 0 件（`PKID` は NPC_ 側の 4B FormID）。
- 既存 `docs/evidence/esm_diff/PACK.md` の 7209 件・タグ件数と全数一致。`app/src/main/cpp/assets/esm_reader.cpp:2926-2966` の読み（PKDT 8B→flags u32@0/type@4、4B→flags u16@0/type@2、PLDT/PTDT 12B、PSDT 8B、CTDA は count のみ）は実測と一致。CTDT は `decodePackage` で数えない。

#### PACK サブレコード全数表（7209 レコード）[部分確定]

```text
tag    recs    occ   sizes
PKDT   7209   7209   4B:561, 8B:6648
PSDT   7209   7209   8B:7209
EDID   7202   7202   7B:5,8B:2,9B:6,10B:22,...,54B:1（可変、7 件欠落）
PLDT   6576   6576   12B:6576
CTDA   3874   6172   24B:6172
PTDT   1776   1776   12B:1776
CTDT     17     18   20B:18
```

- 上位タグ列（レコード数）: `EDID,PKDT,PLDT,PSDT` 2707 / `EDID,PKDT,PLDT,PSDT,CTDA` 1688 / `+CTDA×2` 694 / `EDID,PKDT,PLDT,PSDT,PTDT,CTDA` 510 / `...PTDT` 383 / `...CTDA×3` 210 / `EDID,PKDT,PSDT,PTDT` 198 / `EDID,PKDT,PSDT,PTDT,CTDA` 165。順序は常にこの並び（EDID→PKDT→PLDT?→PSDT→PTDT?→CTDA/CTDT?）。`PKDT` と `PSDT` は 100% 存在。[部分確定]
- PACK 内 `PKDT` 長: 8B 6648（92.22%）、4B 561（7.78%）。型値（0..11）は 8B: 0=659,1=193,2=70,3=756,4=676,5=1641,6=1766,7=40,8=751,9=80,10=11,11=5 / 4B: 0=82,1=15,2=5,3=73,4=49,5=179,6=158。全数: 0=741,1=208,2=75,3=829,4=725,5=1820,6=1924,7=40,8=751,9=80,10=11,11=5。[部分確定]
- exe 側ローダ `0x566530` のタグ分岐（命令実測）: `cmp eax,0x54444c50`(PLDT)→`0x5666bb`、`0x41445443`(CTDA)→`0x566763`、`0x44494445`(EDID)→`0x56668f`、`0x54444b50`(PKDT)→`0x5665b9`、`sub eax,0x54445350`(PSDT)→`0x56676e`、さらに `sub eax,0xf3` で `CTDT` も `0x566763` へ、`sub eax,0xd` で `PTDT`→`0x56671c`。`PKPT`/`PKCU` の分岐は無い。[確定(命令)]

### 1. PKDT レイアウトと全フラグビット（参照箇所付き）

#### 1.1 実レイアウト（exe `0x566530`）[確定(命令)]

- 8B: `[edi+0x254]` が 8 のとき `0x5665fc` で 8B 読み込み → `0x566609 mov ecx,[ebp-0x1c]`（=raw+0 の u32）を `[esi+0x1c]` へ、`0x56660c movsx edx,byte [ebp-0x18]`（=raw+4）を `0x5661e0`（SetType）へ。
- 4B: `0x5665c4` で 4B 読み込み → `0x5665d7 movzx ecx,word [ebp-0x14]`（=raw+0 の u16）を `[esi+0x1c]` へ（上位 16bit は 0）、`0x5665db movsx edx,byte [ebp-0x12]`（=raw+2）を SetType へ。
- 上記以外の長さは `0x566620` で文字列 `0xa6737c`（"File '%s' contains package data of unrecognized type."）を出し flags=0。8B の raw+5..+7 は exe が読まない（実データでは `000000` 4150 件、`cdcdcd` 919 件等の未初期化/ゴミ）。
- `0x5661e0` SetType は `[esi+0x20]` に型バイトを書き、型別に `[+0x24]`（PLDT）や `[+0x28]`（PTDT）のサブオブジェクトを解放/再確保する（型 3..6 で `[+0x28]` を解放、型 7 で `[+0x24]` を解放）。型名表は `.rdata 0xB12988` の 33 エントリ（先頭 12 が下記）。

```text
type  name(UESP/0xB12988)  ESM件数  主な供給
0     Find                741       PLDT/PTDT
1     Follow              208       PTDT(全件), PLDT 36
2     Escort               75       PLDT+PTDT
3     Eat                 829       PLDT
4     Sleep               725       PLDT
5     Wander             1820       PLDT(全件)
6     Travel             1924       PLDT(全件)
7     Accompany            40       PTDT(全件), PLDT 0
8     UseItemAt           751       PLDT+PTDT
9     Ambush               80       PLDT+PTDT
10    FleeNotCombat        11       PLDT 10/PTDT 1
11    CastMagic             5       PLDT 3/PTDT 3
```

#### 1.2 PKDT フラグ語（308 種の値、ビット別出現数）[部分確定]

- 全体で出現するビットは 0..24。bit25..31 は 0。値の上位: `0x0` 2568、`0x2` 606、`0x1000` 436、`0x300000` 229、`0x200000` 225、`0x1` 216、`0x1404` 194、`0x200002` 167、`0x4` 129、`0x1004` 123、`0x2000` 122、`0x404` 117、`0x400000` 106、`0x1400` 90、`0x401000` 89。最大値 `0x1480000`。
- 注意: bit11/14/15 は 1 件のみ。すべて len4 の `PACK 0x000292A7`（`EDID=XXXMeryaranExplore3`、PKDT=`82 fc 06 00`、flags=`0xFC82`、type=6、PLDT type3、PSDT time=8）の 1 件に集中。bit16 は 0 件。他の 7208 件でこれら 3 ビットは立たない。

```text
bit mask       件数  UESP 名（出典: UESP Oblivion Mod:Mod File Format/PACK）  exe 参照箇所（実測）
0   0x00000001  386  Offers services                                     0x5f1c8a/0x62cc77/0x62d33c/0x630f39/0x631f02/0x63a8bf で test byte [pkg+0x1c],1（bit9 と併用）
1   0x00000002 1567  Must reach location                                  0x649544 shr eax,1/test al,1（0x649340 内）、0x64952b は bit1=0 で即選択
2   0x00000004 1079  Must complete                                        0x5690b4 shr ecx,2/test cl,1（0x569020）、0x649433、0x648fda
3   0x00000008   93  Lock doors at package start                         getter 0x4bf150（shr al,3）; 0x5e6e50 と 0x649691 で event 0x645a30
4   0x00000010   92  Lock doors at package end                           getter 0x565db0; 0x601c75 / 0x649396 / 0x6493ff / 0x64a7a7
5   0x00000020  141  Lock doors at location                             getter 0x565dd0; 0x5e6ee6 / 0x636dcd / 0x63c09c / 0x649a8d / 0x649bc0 / 0x652fb0 / 0x65924b
6   0x00000040   56  Unlock doors at package start                       getter 0x565da0; 0x5e6e63 / 0x6496a5（event 0x645af0）
7   0x00000080   55  Unlock doors at package end                         getter 0x565dc0; 0x601c23 / 0x6493a2 / 0x649636 / 0x64a7ba
8   0x00000100  165  Unlock doors at location                           getter 0x565de0; 0x5e6f4a / 0x636e26 / 0x63c0f5 / 0x649ae7 / 0x649c1a / 0x653009 / 0x6592a5
9   0x00000200  201  Continue if PC near                                  inline shr ...,9/test（0x5f1c7f/0x62cc6c/0x62d331/0x630f2e/0x631ef7/0x63a8b4）、0x6495cb
10  0x00000400  676  Once per day                                        getter 0x565df0; 0x56908b/0x569096（0x569020）、ほか 19 箇所
11  0x00000800    1  （UESP 名なし）                                     getter 0x5660a0; 0x64958f / 0x5f1c66 / 0x62cc5c ほか計 47 呼出、setter 0x56684d/0x566858（0x566830）
12  0x00001000 1702  Skip fallout behavior                                0x5ed7b9 mov eax,[[actor+0x58]+8]; mov eax,[eax+0x1c]; shr eax,0xc/test; 0x60f0d0; clone 0x643fae-0x643fb9
13  0x00002000  570  Always run                                           0x629e54 shr eax,0xd/test（event 0x201 へ切替）; 0x5f9568; clone 0x643f72-0x643f7d
14  0x00004000    1  （UESP 名なし）                                     getter 0x5660b0; setter 0x5660c0（0x51249a から引数1）; 0x601d35 / 0x649586 / 0x64a3c6
15  0x00008000    1  （UESP 名なし）                                     getter 0x5660e0; 0x569080（0x569020 内） / 0x4268f3 / 0x63a6b2; 実行時 set/clear 0x566110/0x566150
16  0x00010000    0  （UESP 名なし）                                     実行時 set/clear 0x56613a/0x566175 のみ（TESForm flags 0x08000000 連動）
17  0x00020000   37  Always sneak                                         clone 0x643f8d-0x643f98（bit17 をコピー）
18  0x00040000  158  Allow swimming                                      0x5e3488 mov eax,[[actor+0x58]+8]; mov eax,[eax+0x1c]; shr eax,0x12/test; clone 0x643f58-0x643f62
19  0x00080000   79  Allow falls                                         0x5e34de mov eax,[...pkg+0x1c]; shr eax,0x13/test; clone 0x643f3d-0x643f48
20  0x00100000  349  Armor unequipped                                    0x629c14 shr eax,0x14/test（type=4 か bit20/21 で分岐）; 0x629db4; setter 0x60e4d7 / 0x60ee1a / 0x60f9d0
21  0x00200000  860  Weapons unequipped                                  0x629c1d shr ecx,0x15/test; 0x629dc3; setter 0x60e4b7 / 0x60ee34 / 0x60f9ea
22  0x00400000  388  Defensive combat                                    0x60f654 shr eax,0x16/test; setter 0x5f9f2f or [pkg+0x1c],0x400006（bit1,2,22）
23  0x00800000   65  Use horse                                           0x601f9a shr ecx,0x17/test（[[actor+0x58]+8]+0x1c）; setter 0x60e497 / 0x60f9b5
24  0x01000000    7  No idle anims                                       UESP のみ。0x5e0000-0x670000 の [reg+0x1c] 参照走査では bit24 の exe xref 未検出（[部分確定]）
```

- 補足: bit15/16 の setter `0x566110` / `0x566150` は vtable 0xa6743c の `+0x54` / `+0x60` に載る（vtable 実測）。`test edi,0x10000000`→bit15、`test edi,0x8000000`→bit16 で、`0x46b600`（基底クラス）呼出し後に記録フラグ由来ビットを反映する。つまり +0x1c は ESM 由来 flags と実行時フラグの合成先。[確定(命令)]
- ドア bit3/5/6/8 の消費は `0x5e6e30-0x5e6f9c`（開始/到着時）と `0x601b80-0x601cc5`（終了時、bit7→`0x601c23`、bit4→`0x601c75`）。イベント定数は `0x645a30`（lock）と `0x645af0`（unlock）。[確定(命令)]

### 2. 目的地・時間・対象の供給元と exe 消費

#### 2.1 PLDT（目的地、`pkg+0x24` のサブオブジェクト）

- ESM raw 12B: `type u32@0`（exe は下位 byte のみ保存）、`FormID/value u32@4`、`radius i32@8`。
- ロード: `0x5666bb` で 12B 読み → `0x5696c0` が `byte type@0 / dword radius@4 / dword value@8` に変換 → `0x565e00` が `pkg+0x24` に確保・複製（`0x569840`）。型により変換規則が異なる（`0x5696c0` のジャンプ表 `0x56970c`: type0/5→`0x5696ef`、type1→`0x5696df`、type2/3→`0x569701`、type4→`0x5696f8`）。type1 は radius を 0 にクリア、type2/3 は value=0。[確定(命令)]
- アクセサ: `0x569740` get type、`0x5697a0` get radius/value（type 1/FF は 0）、`0x5697e0` get FormID（type0 のみ）、`0x569800` get cell FormID（type1 のみ）、`0x569820` get object FormID（type4 のみ）、`0x569830` get object type 数値（type5 のみ）。[確定(命令)]
- ESM 分布: type0=4717、type1=746、type2=237、type3=862、type4=11、type5=3。type0 の参照先レコード種別は REFR 4554 / ACHR 112 / ACRE 32 / MISSING 19。type1 は CELL 746 全件。type4 は CONT1/STAT2/FURN5/NPC_1/INGR2。 [部分確定]
- 消費先:  `0x648e40`（パッケージ更新）は選択パッケージの PLDT type を `0x569740` で見て type==2（Near current location）ならセル遷移処理（`0x6ecc80`/`0x4d6670`/`0x4d7a20`）へ。`0x5eb400`（種別 6 Travel の更新ヘルパ）は `0x566d00`→PLDT 参照が type3（Near editor location）なら `0x566db0`→`0x5697a0` で radius を取り、`pkg type==6` と合わせて移動先を処理。`0x566dc0` は PLDT type==3 かつ actor 側条件で時刻/スケジュールを判定する。型別ハンドラ（例: Travel）は `pkg+0x24` を直接参照。 [確定(命令)＋部分確定]

#### 2.2 PSDT（時間・スケジュール、`pkg+0x2c` インライン 8B）

- ESM raw 8B: `month u8@0`、`dow u8@1`、`date u8@2`、`time u8@3`、`duration u32@4`。ロードは `0x56676e`→`0x569d80`→`0x565f80` で `pkg+0x2c` にコピー（`0x569dd0`）。[確定(命令)]
- ESM 分布（7209）: month は全件 `0xFF`（255）; dow は `0xFF` 6903、ほか 0..10 が各 11〜53 件; date は 0 が 7134、残り 75 件が 1..29; time は `0xFF` 3295、0..23 が全て出現（0:411, 6:405, 8:376, 18:348, 12:314, 20:274, ...）; duration は 0 が 3375、2:838, 4:540, 6:471, 3:400, 12:312, 8:302, 1:203, 13:202, 7:152, 5:143、最大 46 等。 [部分確定]
- 消費先 `0x569020`（PackageSelect_Main）: `pkg+0x2c` を `esi` に取り、`byte[esi+3]`（time）と `dword[esi+4]`（duration）を読む（`0x5690e0-0x5690e4`）。
  - month 比較: `0x402b80`（GameMonth, `[0xB332E0+4]`）の値−1 と `byte[esi+0]` 比較（`0x56912c-0x569145`）。
  - date 比較: `0x402ba0`（GameDay, `+8`）−1 と `byte[esi+2]` 比較（`0x56910d-0x569125`）。
  - dow 比較: `0x567c00(pkg, flag)` が `0x402c40`（GameDaysPassed%7）と `byte[pkg+0x2d]`（=PSDT byte1）を曜日パターン表で判定（`0x569186-0x56919d`、ジャンプ表 `0x567c74`、11 ケース）。[確定(命令)]
  - time 比較: `0x402bd0`（GameHour float, `+0xC`）を第 3 引数に `0x568eb0(byte[esi+3], dword[esi+4], hour)` を呼び、24h 跨ぎ窓を判定（`0x56919f-0x5691c7`）。[確定(命令)]
- `0x566dc0`（0x649340・型別ヘルパから呼ばれる）も `pkg+0x2c` の time/duration を読み、同様の時間窓チェックを行う（`0x566dc0-0x566e..`）。[確定(命令)]

#### 2.3 PTDT（対象、`pkg+0x28` のサブオブジェクト）

- ESM raw 12B: `type u32@0`（byte のみ保存）、`FormID/value u32@4`、`count i32@8`。
- ロード: `0x56671c` で 12B 読み → `0x56a0a0` が変換 → `0x565ec0` が `pkg+0x28` に確保・複製（ctor `0x569e40`、初期 type=2）。オブジェクトは `byte type@0 / dword value@4 / dword count@8`。[確定(命令)]
- アクセサ: `0x569e50` get type、`0x569e60` get value（type0 のみ）、`0x569e70` get value（type1 のみ）、`0x569e80` get value（type2 のみ）。型: 0=Specific reference、1=Object ID、2=Object type（UESP）。[確定(命令)]
- ESM 分布: 出現は型 0 (741 中 618)、1 (208 中 208)、2 (75 中 75)、7 (40 中 40)、8 (751 中 751)、9 (80 中 80)、10 (11 中 1)、11 (5 中 3)。型 3/4/5/6 は PTDT 0 件。type 0 解決先: ACHR 354 / REFR 258 / ACRE 12 / MISSING 271。type 1 解決先: MISC 241 / NPC_ 41 / BOOK 38 / SPEL 29 / WEAP 28 / INGR 18 / ALCH 12 / FURN 11 / CONT 8 / APPA 8 / CREA 6 / ARMO 2 / STAT 2 / ACTI 2 / DOOR 1 / FLOR 1。type 2 は数値（オブジェクト種別）。[部分確定]
- 消費先: `0x569020` は選択パッケージ `[edi+0x28]` を取り、`0x569e60`（type0 の FormID）を算出して `0x5691d7-0x5691dc` で CTDA 評価 `0x56a950(condList=pkg+0x34, actor=ebp, target=eax)` の第 3 引数へ渡す。`0x648ed0`（更新処理）は PTDT の type 0/1/2 を `0x569e50` で分岐し、参照先アクター/オブジェクトを取得（`0x569e60` / `0x569e70` / `0x569e80`、`0x648fda-0x649096`）。[確定(命令)]

#### 2.4 CTDA / CTDT と型別一覧

- CTDA（24B）と CTDT（20B）はどちらも `0x566763` → `0x56a7b0` に渡され、`0x56a7b0` はタグ `0x54445443`(CTDT) と `0x41445443`(CTDA) の両方を受理して 24B の条件オブジェクトを `pkg+0x34` リストへ追加する（`0x56a7e6`/`0x56a7f4`/`0x56a7fb push 0x18`、`0x56ae00`）。評価は `0x5691dc`→`0x56a950`。[確定(命令)]
- 型別の供給元（ESM 実測、上記集計の要約）:

```text
type  name          n     PLDT  PTDT  PLDT type 内訳 (0:1:2:3:4:5)    PTDT 補足
0     Find         741    384   618   172:61:43:107:0:1              PTDT 618（0/1/2 = 464/70/84）
1     Follow       208     36   208   18:5:3:10:0:0                 PTDT 208（0/1 = 188/20）
2     Escort        75     75    75   72:1:0:2:0:0                   PTDT 75（0/1/2 = 37/30/8）
3     Eat           829    815     0   439:316:8:50:2:0              なし
4     Sleep         725    706     0   450:168:3:85:0:0              なし
5     Wander       1820   1820     0   1163:132:107:415:2:1         なし
6     Travel       1924   1924     0   1665:58:39:157:5:0            なし
7     Accompany      40      0    40   なし                          PTDT 40（全 type0）
8     UseItemAt     751    736   751   693:5:19:16:2:1              PTDT 751（0/1/2 = 97/318/336）
9     Ambush         80     67    80   36:0:15:16:0:0               PTDT 80（0/1/2 = 66/10/4）
10    FleeNotCombat   11     10     1   7:0:0:3:0:0                 PTDT 1（type0）
11    CastMagic        5      3     3   2:0:0:1:0:0                 PTDT 3（0/2 = 2/1）
```

- まとめ: 目的地＝`PLDT`（type 0 Near reference は REFR/ACHR/ACRE の FormID、1 は CELL、2/3 は radius のみ、4 は base object、5 は object type 数値）。時間＝`PSDT`（`pkg+0x2c` 固定 8B）。対象＝`PTDT`（`pkg+0x28`、type 0=a placed ref、1=base object、2=object type、count 付き）。条件＝`CTDA`/`CTDT`（`pkg+0x34` リスト）。`PKPT`/`PKCU` は存在せず、`PKDT` が型/フラグの唯一の入口。[確定(命令)＋部分確定]

### 3. AI パッケージ評価の入口と状態機械

#### 3.1 パッケージ選択（評価）の入口 [確定(命令)]

- 高レベル呼出鎖: `0x5e0330` が `0x468670` を呼び、`0x4686af call 0x569020` で PackageSelect_Main を実行。`0x648e40` が `0x648e4b call 0x5e0330` で結果を得て `[process+0x8]`（現在パッケージ）へ設定する。`0x648e40` は `0x649340`（AiUpdateDispatch）から `0x6493b7`（現在パッケージが無い時）と `0x6495bd`（切替時）で呼ばれる。`0x6588c0`（UpdateAiProcess）→`0x649340`（`0x6588fa`）が毎フレームの入口。
- `0x569020` のループ（`0x468670` が `0x4686ac lea ecx,[eax+0x10]` を渡し、`ecx` の `[0]`/`[4]` をリンクリスト先頭/次として走査）:
  - フラグ述語: `0x569080 call 0x5660e0`（bit15）、`0x569089/096 call 0x565df0`（bit10 Once per day）。bit10 が立っていれば `0x4200c0(actor+0x44, pkg)` が true なら除外。bit15 のみ（bit10=0）なら除外（`0x56909d je 0x5691e5`）。
  - bit2（Must complete）: `0x5690b4 mov ecx,[edi+0x1c]; shr ecx,2; test cl,1`。bit2 が立ち、`[esp+0x14]==edi`（`0x5e0380(actor)` が返した現在パッケージと一致）なら `0x567280(pkg, actor)`→ actor の process vtable `+0xc0` の結果が真のとき除外（`0x5690cf jne 0x5691e5`）。
  - スケジュール: 上記 2.2 の月/日/曜日/時間窓。
  - CTDA: `0x5691c9-0x5691dc`。`[pkg+0x28]`（PTDT）→`0x569e60`（type0 FormID）を target として `0x56a950` に渡し、真なら `0x569217` へ進み選択パッケージを `edi` として返す（`0x5692d5 mov eax,edi`）。
- 0x569020 は「最初に一致したパッケージを返す」first-match。優先度フィールドは読まない。

#### 3.2 プロセス状態値と更新ゲート [部分確定]

- AI プロセス vtable `0xa72d64` の `+0x18` は `0x6588c0`（UpdateAiProcess）。HighProcess vtable `0xa71814` の `+0x18` は `0x629b70`、`+0x36c` は `0x64b090`（`movzx eax,byte [ecx+0x11d]; ret`）。`0x64b080` は隣の `byte [ecx+0x11c]` を signed で返す別 getter。
- 更新ゲート `0x629b70` は自身の vtable `+0x36c`（=0x64b090）を 3 回呼び、`0`（`0x629b7e`）または `4`（`0x629b8e`）または `9`（`0x629b9f`）のときだけ本体へ進み、それ以外は即 `al=0` で戻る。本体で `0x629c58 call 0x649340` を実行し、戻り al が真なら「パッケージ開始」側のリセット処理（vtable `+0x38c(0)`、`+0xbc(0)`、`+0x394(0)`、`+0x594(actor)`、`[esi+0x25d]=0`、`[esi+0x1b4/0x260/0x1b0/0x1e8]=0`、`[esi+0x1cc]=0`、`[esi+0x278]=0`、`[esi+0x244]=0` 等）を走らせる（`0x629c99-0x629d38`）。
- 状態バイト `[process+0x11D]` の書込箇所（objdump 全 `+0x11d]` 走査、非スタックのみ）:
  - `0x64b536`: `mov byte [esi+0x11d],bl`（初期化/リセット関数内、同時に `+0x11c=bl`, `+0x120=0`, `+0x124=0x7f`）。
  - `0x654e7e`: `mov byte [esi+0x11d],bl`（引数 bl の状態を `+0x120`/`+0x124` と共に復元/設定）。
  - `0x64b88e`: `mov al,[esi+0x11d]; mov [edi+0x11d],al`（別プロセスへコピー）。
  - `0x6553b5`: `mov byte [esi+0x11d],bl`（直前 `0x6553ab neg bl; sbb bl,bl; and bl,5; add bl,4` → 引数が 0 なら 4、非 0 なら 9）。
  - `0x656f20`: `mov byte [esi+0x11d],1`、`0x656f29`: `mov byte [esi+0x11d],6`（同関数内、状態ディスパッチ表 `0x657328` のケース）。
  - `0x656fc6`: `mov [esi+0x11d],bl`（退避値復帰）、`0x657169`: `0` に一時クリア→`0x6571c3`: bl 復帰、`0x657246`: `0`（条件成立時）、`0x6572f8`: `0`（`[esi+0x120]=0` と同時）。
  - 即値書込は 0/1/4/6/9 のみ確認。5 は即値書込なし（コピー経路 `0x654e7e`/`0x64b88e` か保存値由来の可能性）。[部分確定]
- 現在パッケージ依存の割り込み/完了関連:
  - `0x649340` は `0x649417` で `ebp=[esi+8]`（候補パッケージ）の `+0x18 != -1` を確認し、`0x649433` で bit2（Must complete）を見る。bit2=0 なら `0x649509` で bit1（Must reach location）を見て、bit1=0 なら即選択、bit1=1 なら `0x566dc0(pkg, actor, 0, 24.0)`（`0xa30634`）で時間窓を問い合わせ、actor クラス/`0xb152b0` 表の型値 `0x2c` 比較を行う。
  - `0x64958f` で新候補の bit11（0x800、getter `0x5660a0`）が立っていれば `0x5eae70(actor)` を呼び、現行パッケージの vtable `+0x10` を `(1)` で呼ぶ（現行パッケージ終了）。`0x6495cb` で bit9（Continue if PC near）が立っていれば `0x6ecc80(actor)` と player を比較して条件分岐。
  - パッケージ切替の実行は `0x5f1590`（actor, newPkg, flag）。旧パッケージ vtable `+0x10` 呼出し、`process+0x8 = newPkg`、`process+0x4 = 0`、`0x5e8de0` 呼出し（Door lock 等）を行う（`0x5f15c3`/`0x5f17ef-0x5f1804`）。
  - パッケージ終了/停止の入口 `0x601b80` は vtable `+0x184` で現行パッケージを取り、bit7→`0x645af0`（`0x601c23`）、bit4→`0x645a30`（`0x601c75`）のドアイベントを実行後、`0x5eae70` を呼ぶ（`0x601d21`）。
  - `0x5eae70` は現行パッケージ vtable `+0x174` / `+0x178(0)` で `[process+8]=0` にし、型 0x16（Mount Horse）などで専用ブランチ、終了時 vtable `+0x10` 等を処理する。
- 型固有の入口: 各型ファクトリが `0x5661e0`(SetType) と `0x5f1590` を呼ぶ。型 5（Wander）では `0x5ebc9b cmp byte [ecx+0x20],0x5` で現行パッケージが Wander のとき `[process+0x4]=0` をクリアする（`0x5ebca1`）。旅行（型 6）は `0x5eb44d cmp byte [edi+0x20],0x6` で専用ヘルパ `0x5eb400` を使う。[確定(命令)]

### 4. M'aiq の 3 件（実例）

- `NPC_ 0x000C47EC`: EDID `Maiqtheliar`、FULL `M'aiq the Liar`。PKID は順に `0x0000AA5A` / `0x0000AA5C` / `0x0000AA5D`（`v932_probe_out.txt`）。ACBS=`02800000fa004d010000280001000000`、AIDT=`050064320000000000000000`。 [確定(命令)]
- 3 PACK の実測（GRUP 種別 0 "PACK"、記録フラグ 0=非圧縮）:

```text
PACK 0x0000AA5A EDID=MaiqWander  rawlen=81
  EDID 11  "MaiqWander\0"
  PKDT 8   00 30 00 00 00 00 00 00 → flags=0x00003000 type=0 (0xB12988=Find、EDID 名は Wander と不一致)
  PLDT 12  03 00 00 00 00 00 00 00 3f 42 0f 00 → type=3 (Near editor location), FormID=0, radius=999999
  PSDT 8   ff ff 00 0c 05 00 00 00 → month=FF dow=FF date=0 time=12 duration=5
  PTDT 12  01 00 00 00 6c c6 01 00 14 00 00 00 → type=1 (Object ID), FormID=0x0001C66C (MISC Callipers01), count=20

PACK 0x0000AA5C EDID=MaiqTravel1 rawlen=94
  EDID 12  "MaiqTravel1\0"
  PKDT 8   00 30 00 00 06 00 00 00 → flags=0x00003000 type=6 (Travel)
  PLDT 12  00 00 00 00 59 e5 0b 00 00 00 00 00 → type=0 (Near reference), FormID=0x000BE559, radius=0
  PSDT 8   ff ff 00 ff 00 00 00 00 → month=FF dow=FF date=0 time=FF(any) duration=0
  CTDA 24  00 00 00 00 00 00 00 00 35 00 00 00 5b aa 00 00 01 00 00 00 00 00 00 00
  → 対象 0x000BE559 は REFR "Courier4AnvilMarker"（base 0x3B、cell GRUP 0x000F2416、pos [-190574.1,-25981.9,427.3]）

PACK 0x0000AA5D EDID=MaiqTravel2 rawlen=94
  EDID 12  "MaiqTravel2\0"
  PKDT 8   00 30 00 00 06 36 15 40 → flags=0x00003000 type=6 (Travel), raw+5..7 はゴミ (36 15 40)
  PLDT 12  00 00 00 00 67 1c 18 00 00 00 00 00 → type=0 (Near reference), FormID=0x00181C67, radius=0
  PSDT 8   ff ff 00 ff 00 00 00 00 → month=FF dow=FF date=0 time=FF(any) duration=0
  CTDA 24  00 00 00 00 00 00 80 3f 35 00 00 00 5b aa 00 00 01 00 00 00 00 00 00 00
  → 対象 0x00181C67 は REFR "SQ2Marker"（base 0x3B、cell GRUP 0x000F2416、pos [83397.1,-139413.8,508.3]）
```

- M'aiq の travel 地点指定は PLDT type0（Near reference）の FormID が置き換え参照（REFR マーカー）を指す。`MaiqTravel1`/`MaiqTravel2` はどちらも PSDT で time=0xFF（時間無制限）、CTDA 1 件を持つ。`MaiqWander` は型 0（Find）で、地点は PLDT type3（Near editor location, radius=999999）、対象は PTDT type1 の `MISC Callipers01`（count=20）。[確定(命令)]

## 陰性対照

- 条件: 「単純な wander 1 件と travel 1 件で地点フィールドの有無を示す」。実 PACK を最小サブレコード（EDID/PKDT/PLDT/PSDT の 4 個）で比較し、加えて PLDT を持たない型 7 パッケージを「地点フィールド無し」の対照に置く。

```text
Wander  PACK 0x0009761C EDID=SEBruscusDannusWanderAtHome  type=5
  EDID  EDID 28
  PKDT  8B: 00 01 00 00 05 cd cd cd → flags=0x00000100 (bit8 Unlock doors at location), type=5 (Wander)
  PLDT  12B: 03 00 00 00 00 00 00 00 00 02 00 00 → type=3 (Near editor location), FormID=0, radius=512
  PSDT  8B: ff ff 00 14 0a 00 00 00 → month=FF dow=FF date=0 time=0x14(20) duration=10
  → 地点フィールド PLDT は「ある」が FormID を持たない type3（radius のみ）。全 Wander 1820/1820 が PLDT を持つ（PLDT 欠落 0）。

Travel  PACK 0x000970E2 EDID=SE32GuardBoss  type=6
  EDID  EDID 14
  PKDT  8B: 02 20 00 00 06 00 00 00 → flags=0x00002002 (bit1 Must reach location, bit13 Always run), type=6
  PLDT  12B: 00 00 00 00 00 71 09 00 00 00 00 00 → type=0 (Near reference), FormID=0x00097100, radius=0
  PSDT  8B: ff ff 00 ff 00 00 00 00 → month=FF dow=FF date=0 time=FF(any) duration=0
  → 地点フィールド PLDT は type0 で FormID 0x00097100 を指し、解決先は REFR "SE32GuardBossMarker"（pos [-3382.9,-63636.0,951.0]）。全 Travel 1924/1924 が PLDT を持つ。

No-PLDT 対照: PACK 0x000097C99 EDID=E3SoldierFollowCaptain  type=7 (Accompany)
  EDID 23 / PKDT 8B: 04 20 00 00 07 9f 89 00 → flags=0x00002004 (bit2, bit13), type=7
  PSDT 8B: ff ff 00 ff 03 00 00 00 / PTDT 12B: 00 00 00 00 6e 46 05 00 2c 01 00 00 → type=0, FormID=0x0005466E, count=300
  → PLDT なし（サブレコード一覧に地点フィールドが存在しない。型 7 は全 40 件 PLDT 0）。
```

- 数値の含意: Wander は「地点を持たない」のではなく、PLDT type3（Near editor location, radius=512）で参照 FormID を持たない形で地点を供給する。Travel は PLDT type0（Near reference）で実 REFR を指す。地点フィールド自体が消えるのは型 7（Accompany 40/40）や型 1 の PLDT なし 172 件などで起きる。[部分確定]

## 判定

```text
条件1 PACK 全数集計（7209、PKDT/PSDT 100%、PLDT 6576、PTDT 1776、CTDA 6172、CTDT 18、他タグ 0）
     → PASS（§0、/tmp/opencode/v932_probe_out.txt）
条件2 PKDT 全ビットの exe 参照（bit0..24 のうち bit0..23 に参照箇所、bit24 は UESP のみ）→ PASS（ただし bit24 は部分確定、§1.2）
条件3 目的地/時間/対象の供給元とオフセット・exe 消費先（PLDT=0x24 / PSDT=0x2c / PTDT=0x28 / CTDA,CTDT=0x34）→ PASS（§2）
条件4 パッケージ評価の入口 VA と状態値・割り込み/完了条件（0x569020、0x648e40、0x649340、0x629b70、0x64b090、状態 0/1/4/6/9）→ PASS（§3）
条件5 M'aiq 3 件の travel 地点指定（0xAA5C→REFR Courier4AnvilMarker、0xAA5D→REFR SQ2Marker、0xAA5A=type0/PLDT type3/PTDT MISC Callipers01）→ PASS（§4）
条件6 陰性対照（wander 0x9761C vs travel 0x970E2、PLDT type3 FormID なし vs type0 FormID あり、PLDT なし Accompany 0x97C99）→ PASS
```

- 既存 `docs/evidence/esm_diff/PACK.md` との差: 本調査は実 PACK の全 7209 件・7 タグを再確認し、PLDT/PTDT/PSDT の exe 変換後オブジェクト配置と消費関数、PKDT の flag bit ごとの参照箇所、M'aiq 実例の FormID 解決を追加した。既存 `esm_reader.cpp` は PLDT/PTDT/PSDT の raw オフセットは一致するが、CTDT 20B は decodePackage で未計上（`conditionCount` は CTDA のみ、実測 6172 と一致）。

## 未確認

- PKDT bit24（No idle anims, 0x01000000、ESM 7 件）は UESP 名のみで、exe のパッケージコード帯（`0x565d00-0x56a000` / `0x5e0000-0x670000`）에서 `[reg+0x1c]` を直接読む bit24 検査を見つけられなかった。間接テーブル/別構造体経由の可能性未確認。
- bit11/14/15 は ESM 全数で 1 件（`0x000292A7`, flags `0xFC82`）だけに立つ。UESP に対応名が無く、exe の getter/setter（0x5660a0 / 0x5660b0 / 0x5660c0 / 0x5660e0）は存在するが、意味名は未確定。
- 状態バイト `[process+0x11D]` の値 5 は保存値・コピー経路以外の即値書込を確認できず、生成条件（`0x654e7e` の呼出元引数）は未追跡。また `0x656f20`(1) / `0x656f29`(6) / `0x6553b5`(4 または 9) の各遷移条件の高レベル意味（何のサブ状態か）は命令列のみで、フラグ名の同定は未実施。
- `0x569020` の `0x567280`（vtable `+0xc0`）が返す predicate の意味（「完了」か「強制切替」か）は未確定。ここでは「bit2 と現行一致時に該当パッケージを除外する」命令事実のみ記載。
- M'aiq の CTDA 1 件（func index 0x35, param1 0xAA5B）の条件関数名・判定意味は未同定（CTDA レコードの構造把握のみ）。PLDT type0 の参照先 19 件（全 PLDT type0）と PTDT type0 の MISSING 271 件は mod index 0 以外/存在しない FormID の解決で未確定。

## 次

- bit24 と bit11/14/15 の意味を確定するには、xEdit `wbDefinitionsTES4` のフラグ名定義と、`0x5660a0` 呼出元 47 件の実オブジェクト型（パッケージ以外の +0x1c 流用が混ざっていないか）を照合する。
- 状態機械の完全化は `0x654e7e` 呼出元、`0x656e84` 呼出元（`0x650...` の HighProcess 更新系列）を追い、状態 0/1/4/6/9 の各番号に名前を付ける作業が次段。
- 実装側への反映候補（Lane V 範囲外）: CTDT 20B の `conditionCount` 扱い、`pkg+0x24/+0x28/+0x2c` 相当の PLDT/PTDT/PSDT 型保持は既存 `AIPackageData` で既に raw オフセット一致を確認済みのため変更不要。

## 停止条件

- 状態機械の入口（パッケージ評価関数）は発見できた（`0x569020`、`0x648e40`、`0x649340`、`0x629b70`、状態 getter `0x64b090`）ため、停止条件「入口が見つからない場合」には該当しない。ただし状態値 5 の生成条件と bit24 の exe 参照は上記「未確認」として探索範囲（`/tmp/opencode/objdump_text.txt` 全体の `+0x11d]` / `+0x1c]` 走査、パッケージ帯 `0x565d00-0x56a000` と `0x5e0000-0x670000`）を明示して停止する。
