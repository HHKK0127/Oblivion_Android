id: v982
title: 判定 / 未確認
claim: 判定 / 未確認
status: hypothesis
kind: 裁定
targets: 00527e40, 0x5cdef0, 0x5B54, 0xB38F, 0x1e0, 00553140, 005c6390, 0x5c7800
evidence: 確定(命令), 部分確定, v954_claim_audit.tsv
parent: v928
split: none
created: 2026-12-18
claims:
  - {target: 00527e40, status: hypothesis, text: "→ PASS。読手 FUN_00527e40 (0x52829c/0x5282dc/0x527f1e/0x52839f/0x528480)。"}
  - {target: 0x5cdef0, status: hypothesis, text: "→ PASS（段 0..7、0x5cdef0→0x5c9ba0/0x5c9ab0→0x5c6390→0x5539e0→0x558840、"}
  - {target: 0x5B54, status: hypothesis, text: "→ PASS（FNAM 0x5B54 vs 0x358E、FGTS は 50/50 要素すべて不一致、最大差 4.222020）。"}
  - {target: 0xB38F, status: hypothesis, text: "- **§3.2 のスライダ表の答案**: 「GMST か静的配列か VA」→ **どれでもない**。ラベル文字列は GMST（実行時 node `0xB38Fxx`〜`0xB393xx`）、スライダの control index/selector はビルダー `FUN_005ca010` の即値、実際の重み行列と control 数 56/26/33 は実行時ロードの `DAT_00b39b80`（`si.ctl`）が供給する。モード数 50/30/50/0 は EGM/EGT と `si.ctl` 両方で一致。 [確定(命令)]"}
  - {target: 0x1e0, status: hypothesis, text: "- **U-1**: `FNAM`（NPC+0x1e0, u16）の意味。読み書きは `0x52829c` / `0x5282a9`（ロード）、`0x525a49`（セーブ）、`0x5232c0`→`race+0x2fc`、`0x525f59`→`race+0x2fc` コピー、`0x522174` 比較まで確認。RACE SNAM（RACE+0x2fc。値は 15 種のみ、上記の通り）と同じ型で、NPC 2103/2482 が RACE 既定と一致する。ただし head 生成経路で RACE 値に上書きされる版の位置づけと、0x00/0xFF 等の非既定値の意味は未確定。"}
  - {target: 00553140, status: hypothesis, text: "- **U-3**: `si.ctl` 末尾の 314,160 B（4 group の後）の未解読領域。今回の chargen スライダ経路（FUN_00553140 の `+0x8c/+0x90` テーブル）では参照されないことをコード上確認したが、別機能（統計/相関行列等）の可能性は未検証。"}
  - {target: 005c6390, status: hypothesis, text: "- **U-4**: `FUN_005c6390` の逆コンパイルで引数が省略された一部呼び出し（`FUN_005221c0` / `FUN_00552c10` / `FUN_00552990` の書戻し順、および `FUN_005539e0` 内の `FUN_0054f6c0`/`FUN_00552730` の完全な引数）は objdump のレジスタ追跡で概ね補完したが、書戻し先が `NPC+0x108` と `NPC+0x168` のどちらを最終更新するかの厳密な分岐（`FUN_00521a10` の `vt[0x128](0x45)` の戻り値に依存）は `[部分確定]`。"}
  - {target: 0x5c7800, status: hypothesis, text: "- **U-6**: `0x5c7800` が Texture (user8=1 / Tone) の変更でも呼ばれる理由（顔テクスチャ再合成の一部か、顔モデル全体の再構築か）。`FUN_005c9ab0` の `user8==1.0` 条件（`0xA2F948=1.0`）は実測したが、downstream の描画用途は未確認。"}
値表: claims.tsv#50314-50321, targets.tsv

## 判定

```text
条件1  FGGS/FGGA/FGTS/FNAM の長さ・構造を 5 体（Imperial/Khajiit/Argonian 含む）で提示
       → PASS。全 2482 件が 200/120/200/2 B、f32/f32/f32/u16 LE。FCLR は ESM 全体 0 件（不存在）。
条件2  EGM/EGT/TRI を BSA から抽出し、マジック・版・件数・モーフ順序を実測、3 形式差を表化
       → PASS。3 形式とも Oblivion - Meshes.bsa に存在（Oblivion 141/20/85、DLC SI 13/0/1）。
         各ヘッダ値と余長 0 B を実測。モード数 50/30/50/0 と TRI ラベル順を記載。
条件3  EXE の FGGS/FGGA 読み手、スライダ表所在、本数供給元をアドレス付きで提示
       → PASS。読手 FUN_00527e40 (0x52829c/0x5282dc/0x527f1e/0x52839f/0x528480)。
         ラベル=GMST、mapping=ビルダー FUN_005ca010 の 90 call site 即値、control カタログ=si.ctl
         (FUN_00553140→DAT_00b39b80)。UI 90 本（Shape55+Tone29+非モーフ6）。
条件4  beast 種族と人間種族のスライダ本数・対象の対比
       → PASS（差の形を特定）。UI スライダ本数/配置は全種族共通 90 本（ビルダーに race 分岐なし）。
         RACE 変更 FUN_005cda30 は beast 判定 FUN_0052bdb0 を GMST 文字列選択にのみ使用。
         対象は race の head メッシュ/EGM/EGT/TRI で異なる（HeadHuman/HeadKhajiit/HeadArgonian）。
条件5  スライダ値→頂点変位を関数単位で列挙
       → PASS（段 0..7、0x5cdef0→0x5c9ba0/0x5c9ab0→0x5c6390→0x5539e0→0x558840、
         式 vertex += int16_delta * coeff * EGM_scale * param_4）。
陰性対照1  FGGS/FGGA 200/120 B を本数×4 と突合
       → PASS（モード数 50/30×4=200/120 に一致、UI スライダ 55/29×4=220/116 には不一致、
         si.ctl control 56/26×4=224/104 にも不一致。UI と配列は 1:1 でない）。
陰性対照2  Khajiit vs Imperial の FNAM/FGTS 差
       → PASS（FNAM 0x5B54 vs 0x358E、FGTS は 50/50 要素すべて不一致、最大差 4.222020）。
停止条件    BSA に EGM/EGT/TRI の欠落なし → 非該当（全 3 形式を BSA から抽出・検証済み）。
```

- **§3.2 のスライダ表の答案**: 「GMST か静的配列か VA」→ **どれでもない**。ラベル文字列は GMST（実行時 node `0xB38Fxx`〜`0xB393xx`）、スライダの control index/selector はビルダー `FUN_005ca010` の即値、実際の重み行列と control 数 56/26/33 は実行時ロードの `DAT_00b39b80`（`si.ctl`）が供給する。モード数 50/30/50/0 は EGM/EGT と `si.ctl` 両方で一致。 [確定(命令)]
- **§4 の beast 対比**: Khajiit/Argonian と Imperial で **スライダ本数・control index 配置は同一**。異なるのは参照する head メッシュ/EGM/EGT/TRI（頂点数 V、TRI の K/T/Md/Ms、EGM/EGT の基底データ）、RACE.SNAM/FNAM 既定値、各 NPC の FGGS/FGGA/FGTS 係数である。 [確定(命令)]

---

## 未確認

- **U-1**: `FNAM`（NPC+0x1e0, u16）の意味。読み書きは `0x52829c` / `0x5282a9`（ロード）、`0x525a49`（セーブ）、`0x5232c0`→`race+0x2fc`、`0x525f59`→`race+0x2fc` コピー、`0x522174` 比較まで確認。RACE SNAM（RACE+0x2fc。値は 15 種のみ、上記の通り）と同じ型で、NPC 2103/2482 が RACE 既定と一致する。ただし head 生成経路で RACE 値に上書きされる版の位置づけと、0x00/0xFF 等の非既定値の意味は未確定。
- **U-2**: `FCLR` は ESM 全体に 0 件。存在しないタグのため構造は「無し」。もしかすると別ゲーム/別バージョンのタグ（例 Fallout/Skyrim 系）との混同だが、本 ESM には存在しない。
- **U-3**: `si.ctl` 末尾の 314,160 B（4 group の後）の未解読領域。今回の chargen スライダ経路（FUN_00553140 の `+0x8c/+0x90` テーブル）では参照されないことをコード上確認したが、別機能（統計/相関行列等）の可能性は未検証。
- **U-4**: `FUN_005c6390` の逆コンパイルで引数が省略された一部呼び出し（`FUN_005221c0` / `FUN_00552c10` / `FUN_00552990` の書戻し順、および `FUN_005539e0` 内の `FUN_0054f6c0`/`FUN_00552730` の完全な引数）は objdump のレジスタ追跡で概ね補完したが、書戻し先が `NPC+0x108` と `NPC+0x168` のどちらを最終更新するかの厳密な分岐（`FUN_00521a10` の `vt[0x128](0x45)` の戻り値に依存）は `[部分確定]`。
- **U-5**: 非モーフ 6 スライダ（Age, Complexion, Red, Green, Blue, Length）の `FUN_005c93f0` 呼び出しは `param_5=-1, param_6=-1` で渡され、スライダ生成後の `user7`/`user8` は -1+1=0/-1 になる。これらは `FUN_005539e0` を通らず、Age/Complexion は `FUN_005c7070`、Hair RGB は `FUN_005c5c30`、Length は `FUN_005c50a0`/関連側で処理される（v666/v684 既測の一部）。本裁定では chargen の FaceGen モーフ経路に限定した。
- **U-6**: `0x5c7800` が Texture (user8=1 / Tone) の変更でも呼ばれる理由（顔テクスチャ再合成の一部か、顔モデル全体の再構築か）。`FUN_005c9ab0` の `user8==1.0` 条件（`0xA2F948=1.0`）は実測したが、downstream の描画用途は未確認。

---

