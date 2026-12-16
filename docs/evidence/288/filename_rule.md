# #288 FaceGen サイドカー（EGM / EGT / TRI）のファイル名規則

計測日: 2026-12-16。根拠: `tmp/re/v938_egm_targets.md`（Lane AB）、`tmp/re/v928_facegen_struct.md`、`tmp/re/v937_si_ctl.md`。

## 規則（AB 停止条件の確定）

EGM / EGT / TRI のヘッダには種族・性別・パーツの対象指定フィールドが存在しない（全 260 件で `reserved` 全 0）。対象は **NIF のメッシュパス（`.nif` を `.egm` / `.egt` / `.tri` に置換したサイドカー）** だけで決まる。

- `X.nif` に対して `X.egm` / `X.egt` / `X.tri` を引く。
- BSA キーは小文字の `meshes\...`（例: `meshes\characters\imperial\headhuman.nif` → `.egm/.egt/.tri`）。パスの `.` 以降だけを置換する。
- 見つからない形式はモーフ無し（エラーにしない）。
- 種族・性別・パーツの選択はファイル名（NIF のパス）が担う。ヘッダの数値（V / T / S / A / Md / Ms / K 等）は形状・寸法であり対象識別子ではない。
- 例外: `characters\_male` の 3 本の EGT（`Body.egt` / `UpperBodyHumanMale.egt` / `UpperBodyHumanFemale.egt`）は NIF 兄弟ではなく、パス文字列が EXE に直書きされている。EGM/EGT/TRI の通常サイドカーは 257 件が同じベースの `.nif` を持つ。

## 根拠（実測）

- EXE の生成関数: `FUN_0054feb0`（`.egm` / `"%s.egm"` @ `0xa64764`）、`FUN_005500c0`（`.egt` / `"%s.egt"` @ `0xa6477c`）、`FUN_00550010`（`.tri` / `"%s.tri"` @ `0xa64774`）、`FUN_0054ff60`（`.nif` / `"%s.nif"` @ `0xa6476c`）。
- `FUN_00553bb0`: `FUN_0054ff60`（.nif）→ `FUN_005500c0`（.egt）→ `FUN_00550010`（.tri）→ `FUN_0054feb0`（.egm）の順でパス生成。
- LOD 用 `_50` は `FUN_00551b40` が `%s_50.NIF` を生成。
- ESM 側: RACE head 9 スロットの MODL パスを小文字化・`meshes\` 前置・拡張子置換したものが実在 BSA キーと一致（15 RACE で EGM 31 / EGT 10 / TRI 27 のユニーク）。Khajiit の目は `Characters\Imperial\EyeLeftHuman.nif` を指すため Imperial のサイドカーが選ばれる（ファイル名優先の実例）。
- BSA 件数: EGM 154（Oblivion 141 + SI 13）、EGT 20（Oblivion 20）、TRI 86（Oblivion 85 + SI 1）。

## 実装方針（#288）

- ベースメッシュの論理パス（NIF パス）から `.nif` を `.egm` / `.egt` / `.tri` に置換して AssetManager/BSA を検索する。
- 欠落形式は無視（モーフ適用なし）とし、エラーにしない。
- `.nif` / パスの大文字小文字は BSA ルックアップ側で正規化する（既存 `AssetManager` と同様）。
