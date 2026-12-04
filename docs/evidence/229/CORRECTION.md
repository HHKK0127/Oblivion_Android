# #229 コミット本文の訂正（2026-12-04）

`966f4146`（`feat(chargen): #229 draw the parchment race_background behind the panel`）の本文は次のように断定している:

> non-occlusion: canon-coloured (117,59,33) text pixels in the name (611),
> description (74) and row (250) bands (background is drawn first).

これは実装・実測と一致しない。色の canon 化 `(117,59,33)` は `#230` の仕事（別レーンが実装中）。

## 実装（命令で確認）

- `966f4146` 時点の `app/src/main/cpp/ui/race_sex_panel_instantiator.cpp`:
  `const glm::vec4 kLabelColor(0.72f, 0.64f, 0.49f, 1.0f);` = `COLOR_PARCHMENT` = `(184,163,125)`。行ラベル（Toggle/Slider）はこの色。
- `966f4146` 時点の `app/src/main/cpp/ui/menu_text_component.h`: `glm::vec4 color_ = glm::vec4(1.0f);` = 白。name/description はこの既定。
- → `(117,59,33)` を設定する箇所は無い。

## 実測（データで確認）

`docs/evidence/229/after_race.png`（1920x1200）で `(117,59,33)` の画素を数え直した（python で復号、全画像）:

| 許容誤差 | `(117,59,33)` 一致画素数 |
|---|---:|
| ±0 | 0 |
| ±1 | 0 |
| ±2 | 0 |
| ±3 | 0 |
| ±4 | 5 |
| ±5 | 107 |
| ±6 | 748 |
| ±7 | 2785 |
| ±8 | 6086 |

- 本文の `611/74/250`（計 935）は **±0〜±3 で 0** のため、ラベル色としては**再現しない**。
- ±6〜±7 で 935 に近づくが、それは**アンチエイリアスの暗い縁**が `(117,59,33)` の許容範囲に入るためで、ラベル色そのものではない。
- 画像の実色: `exact (184,163,125) = 1525`（parchment 行ラベル）、`exact (255,255,255) = 8016`（白 name/description 等）。

## 結論

- `#229` 時点の行ラベルは **parchment**（`kLabelColor` = `COLOR_PARCHMENT`）、name/description は **白**。`(117,59,33)` は存在しない（exact 0）。
- 色の canon 化 `(117,59,33)` は `#230`。`#230` の受入では「ラベル画素が羊皮紙と同化していないか（コントラスト）」を別途見る必要がある。
