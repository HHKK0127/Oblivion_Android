# 27 — body 倍率の設定者と、2 冊目以降の font 再設定漏れ

計測日: 2026-12-13。run A = `24_kingthings_log.txt`（旧 build、27 冊）、
run B = `26_negative_wrong_font.txt`（今回 build、35 冊・Tahoma 混入の陰性記録）。

## 1. `fontSizeMultiplier_` を動かすのは誰か

- 既定は `text_renderer.h:251` の **1.15**。
- `TitleScreen::applyPlainFontStyle()`（`title_screen.cpp:565`）が **1.0** を設定する
  （タイトル画面の可読性パス。`savedFontSizeMultiplier` に元値を退避）。
- 戻すのは `TitleScreen::restoreSavedFontStyle()`（`:583`、`releasePlainFontStyle()` 経由）。

実測:
```
run A  logcat "Font size multiplier: 1.000" が 1 本だけ → 1.0 のまま（戻し未実行）
run B  logcat は未取得だが、paginate の scale=0.8540 から逆算すると mult=1.150
       （bodyScale = canvasScale*22/28/mult = 1.25*22/28/1.15 = 0.8540）
       ※ これは旧実装（/mult で打ち消していた頃）。最終形は §2 の
         bodyScale = canvasScale*22/28（= 0.9821）で、mult は renderer が掛ける。
```

→ **mult は 1.0 と 1.15 の両方を取り得る**。book 側が値を仮定すると run 間で崩れる。

## 2. 決定: mult は「固定の見た目補正」なので割らない

`fontsize` はコンソールの調整コマンドで、設定 UI も永続化も無い。既定 1.15、
タイトル画面が一時 1.0 にするだけ。よって **利用者設定ではなく固定の見た目補正**。

- 以前の `bodyScale() = target * 22/(28*mult)` は mult を打ち消していた
  （利用者が `fontsize` を変えても本の組版が変わらない）。**廃止**。
- 新しい形:
```
bodyScale_ = canvasScale * 22 / 28          // mult を含まない
fontScale  = bodyScale_ * (28/22) * mult    // renderer が mult を掛ける
```
- 本は開いている間だけ `fontSizeMultiplier_` を **既定 1.15 に固定**し、閉じると戻す
  （タイトル画面の漏れ 1.0 に左右されない＝run 間で決定的）。
- `paginate`（wrap）と `renderBody`（draw）は同じ `bodyScale_` と、同じ固定 mult を通す。
- 不変量: `fontScale / bodyWidth == mult / 510`（wrap と draw の自己整合）。
  mult=1.15 のとき fontScale = 1.25*1.15 = **1.4375**、比 = 1/(510/1.15) ≒ 1/443.5。
- **帰結**: 本の組版は「原作そのまま（510/28）」ではなく「原作を 1.15 倍に拡大した
  ポートの見た目」。原作の行区切りに一致させたいなら、本だけ mult=1.0 に固定する
  別裁定が要る（これは人間の決定）。

## 3. 2 冊目以降が Tahoma で wrap したバグ（run B）

run B の実測:
```
font=Kingthings  1 冊
font=Tahoma     31 冊
font=Roboto      4 冊
```

原因: `openBook` の `if (!previousFontSaved_)` ガード。本を閉じずに次の `readbook` を
打つと `previousFontSaved_` が true のままなので、**Kingthings を再設定しない**。
その間にコンソール描画が active font を Tahoma/Roboto に変えるため、2 冊目以降は
Tahoma の advance で wrap していた（行数が oracle の約半分）。

修正: 退避は 1 回だけ（`previousFont_` を壊さない）だが、**毎回
`setActiveFont(KingthingsRegular)` を再表明**する。`paginate` には
`WRONG_FONT` マーカーを出し、active font が Kingthings でなければログで分かるようにした。

## 4. 陰性対照

- run B は「font が違えば行数が合わない」ことの実例（`26_negative_wrong_font.txt`）。
  同じ fontScale=1.25 でも Tahoma では 0x1C162 が 94 行、Kingthings の oracle は 173 行。
- `fontScale` のログを **実際の active font の fontSize** で計算するよう変更
  （`getActiveFontSize()`）。仮定値で 1.25 と表示して誤魔化さない。

## 5. 未確認

- run B で mult が 1.15 になった経路（`releasePlainFontStyle` が走ったか）の logcat 未取得。
- コンソール以外に active font を変える経路（DebugMenu 等）。
