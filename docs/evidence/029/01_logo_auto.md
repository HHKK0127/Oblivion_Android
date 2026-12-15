# #029: ロゴ表示の自動遷移（v598(e) 準拠）

## 根拠

v598(e)（`tmp/re/v598_u12_intro_movie_playback_ruling.md`）: 起動順は
法務/ロゴ（非同期）→ `Oblivion iv logo.bik`（同期）→ メインメニュー。待ち（press any key）は無い。

## 変更

```text
title_screen.h   LOGO_MIN_DISPLAY = 3.0f を追加
                 renderPressAnyKey 宣言と PRESS_KEY_TOP_RATIO を削除
title_screen.cpp LOGO_DISPLAY: displayTimer >= LOGO_MIN_DISPLAY で transitionToMenu()
                 renderLogoDisplay: "Press any key to continue" 描画を削除
                 renderPressAnyKey 本体を削除
```

- 途中タップ（`onTouchEvent`）とキー（`onKeyPress`）は従来どおり先にスキップできる。
- 3 秒は「動画長が取れないときの下限タイマー」。INTRO_MOVIE は動画終了後に LOGO_DISPLAY へ
  入るので、ここでの 3 秒はロゴの最低表示時間。
- 他の 3 nit（② setIntroMovieActive / ③ startIntroMovie / ④ renderIntroMovieOverlay）は
  現行コードに対象関数が存在せず解消済み（#029 note）。

## 検証

- Android assembleDebug: 下のビルドログを参照。
- 実機: before（press any key 表示のまま）→ after（3 秒で自動的にメニュー）の確認は端末待ち。
