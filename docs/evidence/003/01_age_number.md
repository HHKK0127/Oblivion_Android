# #003: Age の数値表示（touch 前提の代替、[推測]）

## 前提

- 原作の slider 行に値テキストは無い（v676/v677: 子に text を持たない）。
- したがって数値表示は **port の touch 操作のための代替**で、canon ではない。`[推測]`。
- 範囲は V-660-A2 の Age `[15, 65]`、slider 値 `[0,1]`。

## 実装

```text
race_sex_panel.h        AGE_SLIDER_ID=205 / AGE_MIN=15 / AGE_MAX=65
                        ageNumber(value) = clamp(15 + round(value*50), 15, 65)
                        age_value_widget_（UIComponent、elements_ には入れない）
instantiator.cpp        instantiate(): TahomaBoldSmall / justify left / row label 色で生成
                        applyLayout(): 行の右 28% に配置、可視は行と同じ、値から再計算
race_sex_panel.cpp      render(): 行ラベルの後に描く（矢印に隠れない）
```

- hit-test には影響しない（`elements_` の外）。
- Random / Reset は `on_layout_changed_` → `applyLayout()` で数値も更新される。

## 検証

ホスト（`RaceSexPanelTests`）:

```text
age value 0   -> 15
age value 1   -> 65
age value 0.5 -> 40
範囲外（-1 / 2）-> 15 / 65 にクランプ
HOST RUNNER: ALL GREEN
```

## 未確認（実機）

- 端末 `emulator-5554` が他セッション使用中（最終ログ age 3 秒）。
- before/after のスクショは未取得。端末が空いたら Main ページを撮り、
  既存の `docs/evidence/235/` などの Main ページと同じ条件で比較する。
