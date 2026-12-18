id: v983
title: 次
claim: 次
status: hypothesis
kind: 裁定
targets: 00527e40, 0x52829c, 00521a10, 00553140, 0054f6c0, 005538f0, 00558770, 00557e60, 005ca010, 005cdef0, 005c6af0
evidence: v954_claim_audit.tsv
parent: v928
split: none
created: 2026-12-18
claims:
  - {target: 00527e40, status: hypothesis, text: "FUN_00527e40 0x527e40 (TESNPC ローダ): 0x527f1e FGGA / 0x5282dc FGGS / 0x52839f FGTS /"}
  - {target: 0x52829c, status: hypothesis, text: "0x52829c FNAM / 0x5283e1 サイズ>>2 / 0x528480 FUN_005528f0(NPC+0x108→+0x168)"}
  - {target: 00521a10, status: hypothesis, text: "FUN_00521a10 0x521a10、FUN_005221c0 0x5221c0、FUN_00552990 0x552990"}
  - {target: 00553140, status: hypothesis, text: "FUN_00553140 0x553140 (si.ctl ロード、global DAT_00b39b80=0xB39B80)、FUN_00553550 0x553550"}
  - {target: 0054f6c0, status: hypothesis, text: "FUN_0054f6c0 0x54f6c0、FUN_005523c0 0x5523c0、FUN_00552310 0x552310、FUN_00551da0 0x551da0"}
  - {target: 005538f0, status: hypothesis, text: "FUN_005538f0 0x5538f0、FUN_005539e0 0x5539e0、FUN_00558840 0x558840"}
  - {target: 00558770, status: hypothesis, text: "FUN_00558770 0x558770 (EGM→0x6f0a00)、FUN_00557bb0 0x557bb0 (EGT→0x6efa20)、"}
  - {target: 00557e60, status: hypothesis, text: "FUN_00557e60 0x557e60、FUN_00559330 0x559330 (TRI→0x6f4b50)"}
  - {target: 005ca010, status: hypothesis, text: "FUN_005ca010 0x5ca010 (90 sliders / 90 calls to 0x5c93f0)、FUN_005c93f0 0x5c93f0"}
  - {target: 005cdef0, status: hypothesis, text: "FUN_005cdef0 0x5cdef0、FUN_005c9ba0 0x5c9ba0、FUN_005c9ab0 0x5c9ab0、FUN_005c6390 0x5c6390"}
  - {target: 005c6af0, status: hypothesis, text: "FUN_005c6af0 0x5c6af0、FUN_005c7070 0x5c7070、FUN_005c7800 0x5c7800、FUN_005551c0 0x5551c0"}
値表: claims.tsv#50322-50332, targets.tsv

## 次

1. `FNAM`/RACE `SNAM` u16 の意味（顔色/肌トーン/顔テクスチャ種別等）を、消費側の `FUN_00525a70` / `FUN_0052cd50` / `FUN_00523220` の呼び出し文脈から別チケットで確定する。
2. `si.ctl` 末尾 314,160 B の構造と、TRI `Md`/`Ms`（表情・視線）の実行時適用経路（`BSFaceGenMorphDataHead/Hair` 系）を別チケットで追う。
3. `FUN_005c7800` の Tone 変更時呼び出しの描画上の理由と、`FUN_00558840` の `param_4`/`param_5` の各呼び出し元（`FUN_005c6390` / `FUN_005c7070` / `FUN_00527860`）での重み・アルファ値を確定する。

---

### 付録: 実行コマンドと出力の所在

```text
python3 /tmp/opencode/v928_esm2.py
  → NPC_ 2482、FGGS 200/2482、FGGA 120/2482、FGTS 200/2482、FCLR 0、FNAM 2/2482 を確認。
  出力: /tmp/opencode/v928_npc.pkl

python3 /tmp/opencode/v928_bsa.py | tee /tmp/opencode/v928_bsa_out.txt
  → Oblivion - Meshes.bsa から 3 種族の EGM/EGT/TRI を /tmp/opencode/v928_bsa/ へ抽出、
    ヘッダ・V/S/A/R/C/T/Q/Md/Ms/K・末尾残余 0 B を検証。

python3 - <<'EOF' (抽出ファイルの sha256・先頭値確認)
  → 上記 §2 の表の sha256 先頭 16 桁、mode0_scale / first RGB / V+K 一致を確認。

objdump_text.txt / docs/Oblivion_decompiled.c の参照:
  FUN_00527e40 0x527e40 (TESNPC ローダ): 0x527f1e FGGA / 0x5282dc FGGS / 0x52839f FGTS /
    0x52829c FNAM / 0x5283e1 サイズ>>2 / 0x528480 FUN_005528f0(NPC+0x108→+0x168)
  FUN_00521a10 0x521a10、FUN_005221c0 0x5221c0、FUN_00552990 0x552990
  FUN_00553140 0x553140 (si.ctl ロード、global DAT_00b39b80=0xB39B80)、FUN_00553550 0x553550
  FUN_0054f6c0 0x54f6c0、FUN_005523c0 0x5523c0、FUN_00552310 0x552310、FUN_00551da0 0x551da0
  FUN_005538f0 0x5538f0、FUN_005539e0 0x5539e0、FUN_00558840 0x558840
  FUN_00558770 0x558770 (EGM→0x6f0a00)、FUN_00557bb0 0x557bb0 (EGT→0x6efa20)、
  FUN_00557e60 0x557e60、FUN_00559330 0x559330 (TRI→0x6f4b50)
  FUN_005ca010 0x5ca010 (90 sliders / 90 calls to 0x5c93f0)、FUN_005c93f0 0x5c93f0
  FUN_005cdef0 0x5cdef0、FUN_005c9ba0 0x5c9ba0、FUN_005c9ab0 0x5c9ab0、FUN_005c6390 0x5c6390
  FUN_005c6af0 0x5c6af0、FUN_005c7070 0x5c7070、FUN_005c7800 0x5c7800、FUN_005551c0 0x5551c0
```
