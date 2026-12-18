id: v990
title: §3 残点 **V-522-1..3** / §4 検証・自己批評
claim: §3 残点 **V-522-1..3** / §4 検証・自己批評
status: hypothesis
kind: 裁定
targets: 006A9060
evidence: v954_claim_audit.tsv
parent: v521
split: none
created: 2026-12-18
claims:
  - {target: 006A9060, status: hypothesis, text: "- 妥当性チェック: ①`NiTMapBase<…, TESForm*>`⇔allocator が form id を key に TESForm* を管理（v519 allocator 構造と整合）— ②`virtual[+4]`（hash）⇔`FUN_006A9060`／`virtual[+8]`（compare）⇔`FUN_00763E80`（v519/v520 の slot 呼び出しと一致）— ③`\"BaseExtraList::GetPrevExtraData\"`⇔`\"BaseExtraList::GetExtraData\"`（v504）／`\"BaseExtraList::RemoveExtra\"`（v520）＝**同一 critical section 群** — ④`param_2 >> 3 < 0xc`⇔v504/v520 と同一 mask 形 — ⑤`FUN_0046C460`（TESForm ctor）が allocator caller⇔v517 ctor が `param_1+0xC`（current id）を初期化する構造と整合 — **五方向矛盾なし**。"}

## §3 残点 **V-522-1..3**
1. 【中】**`FUN_006A9060`（hash fn）／`FUN_00763E80`（compare fn）本文**（registry の key 比較法＝form id 比較か pointer 比較か）＋ **`FUN_0046B030`（`NiTMapBase` ctor/dtor 候補）identity**。
2. 【低】**`FUN_00416000`/`FUN_0045C7A0`（allocator の残り2 caller）identity** ＋ caller 分離（経路分離＝残点）。
3. 【低】**引継ぎ残り** — predicate slot35 英名、新 FourCC 意味。

## §4 検証・自己批評
- probe: **v521_1 の1本 EXIT=0**（V-521-2 hash vtable＝`NiTMapBase<…, TESForm*>` を RTTI 実読で確定・hash/compare fn を特定／V-521-1 `FUN_0041E2D0`＝`GetPrevExtraData` を実文字列で確定・allocator 呼び出し3fn を列挙／V-521-3 引継ぎ）。
- **決定打の作り**: (i) **`PTR_PTR_00b0613c` の `.rdata` dword→`rtti_name` 実読** → `NiTMapBase<…, TESForm*>` で **allocator の map＝TESForm レジストリと即決**（v520「reserved map が何か」に回答）→ (ii) **vtable slots 実読**で hash（`FUN_006A9060`）／compare（`FUN_00763E80`）を特定 → (iii) **`FUN_0041E2D0` docs head** で `"BaseExtraList::GetPrevExtraData"` 実文字列を獲得 → family3種が揃う → (iv) **allocator E8 census（3件）**で TESForm ctor との接続を確認。
- 妥当性チェック: ①`NiTMapBase<…, TESForm*>`⇔allocator が form id を key に TESForm* を管理（v519 allocator 構造と整合）— ②`virtual[+4]`（hash）⇔`FUN_006A9060`／`virtual[+8]`（compare）⇔`FUN_00763E80`（v519/v520 の slot 呼び出しと一致）— ③`"BaseExtraList::GetPrevExtraData"`⇔`"BaseExtraList::GetExtraData"`（v504）／`"BaseExtraList::RemoveExtra"`（v520）＝**同一 critical section 群** — ④`param_2 >> 3 < 0xc`⇔v504/v520 と同一 mask 形 — ⑤`FUN_0046C460`（TESForm ctor）が allocator caller⇔v517 ctor が `param_1+0xC`（current id）を初期化する構造と整合 — **五方向矛盾なし**。
- docs との不整合: **なし**（RTTI・docs head とも一致）。docs/GT 反映は #47/#20 一括。
- **教訓**:
  1. **`PTR_PTR_xxx`（vtable ptr）の RTTI 逆引きが container の class を確定**（**`NiTMapBase<…, TESForm*>`＝allocator の map が TESForm レジストリと即決**＝v502/v516 に続く RTTI 法の3度目）。
  2. **`BaseExtraList` family は「Get／GetPrev／Remove」の3種で揃う**（**3 fn とも critical section 名（`FUN_00401020("…")`）＋同一 bit mask 構造**＝名前法＋構造の横断一致）。
  3. **hash fn／compare fn が vtable slot（`+4`/`+8`）から特定できる**（**container の hash/compare 実体が判明＝map の key 比較法が次の手**＝v519/v520 の slot 呼び出しに接続）。
  4. **allocator の caller census（3件）が「誰が id counter を使うか」を語る**（**TESForm ctor＋2 method＝form id の生成経路が判明**）。
  5. **`DAT_00b06144`（bucket）の runtime init（dword=0）が「起動時に確保される配列」の目印**（**bucket は static null→runtime 分配 [確定相当]**）。
