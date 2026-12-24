# 実機 G0011K0602760BPN の OOM（lowmemorykiller）調査 — 2026-12-24

## 症状

`com.example.oblivion` を起動すると、IntroVideoActivity → MainActivity まで進むが、数秒で
`lowmemorykiller` に kill され、chargen に到達できない。クラッシュバッファは空（例外ではない）。

## 実測（実機 G0011K0602760BPN、KFMAWI、1200x1920、density 240）

端末メモリ:

```text
MemTotal:   1,823,288 kB (1.8 GB)
SwapTotal:  1,823,284 kB
起動前 MemAvailable: 約 433,452 kB
```

起動後の RSS 推移（`/proc/<pid>/status` VmRSS、1 秒間隔）:

```text
t=1s   RSS 89,208 kB   MemAvailable 325,664 kB
t=2s   RSS 215,200 kB  MemAvailable 365,700 kB
t=3s   RSS 441,920 kB  MemAvailable 214,488 kB
t=4s   RSS 486,396 kB  MemAvailable 206,356 kB
t=5s   RSS 682,184 kB  MemAvailable 74,560 kB
t=6s   RSS 739,216 kB  MemAvailable 69,084 kB
t=7s   DEAD（kill）
```

kill ログ（原文抜粋）:

```text
lowmemorykiller: Kill 'com.example.oblivion' (17245), uid 10168, oom_score_adj 0
  to free 624360kB rss, 420836kB anon rss, 310548kB swap ...;
  reason: device is not responding
ActivityManager: Process com.example.oblivion (pid 17245) has died: fg TOP
```

## 比較（エミュレータ Pixel_API34、hw.ramSize=4096）

```text
emulator-5554: sdk_gphone64_x86_64, MemTotal 4,016,096 kB (4 GB), Override 1280x960
  同アプリ稼働中 (pid 19002): VmHWM 1,222,776 kB / VmRSS 1,129,020 kB / VmSwap 0 kB
  MemAvailable 1,568,864 kB
```

## 結論

- アプリのピーク常駐は **約 1.2 GB**（エミュレータ実測 VmHWM 1.22 GB）。
- 実機は MemTotal **1.8 GB**（システム常駐で実質空き 0.4 GB 前後）で、ピーク 1.2 GB を載せられず
  lowmemorykiller が kill する。
- つまり **クラッシュバグではなくメモリ予算超過**。ESM パース＋ワールド構築のピークが端末 RAM を超える。

## 未確認

- ピークの内訳（native heap / Java heap / ESM パース / ワールド構築の寄与）。
- ピーク低減の実現性（ストリーミング・遅延構築・データ構造の縮小）。
- 端末の SwapTotal は 1.8 GB あるが、lowmemorykiller は「swap is low」でも kill している
  （実際は物理メモリ枯渇が先）。

## 次（候補）

- ESM パース／ワールド構築のピーク計測（`dumpsys meminfo` の内訳、massif 相当）。
- 低 RAM 端末向けの低減（遅延ロード・セル単位の解放・オブジェクトの縮小）。
- 必要 RAM の明示（README / 起動時チェック）。

## ピークの内訳（エミュレータ dumpsys meminfo, pid 19002）

```text
Native Heap   Pss  970,466 kB / Rss  973,644 kB   ← TOTAL PSS の 95%
Dalvik Heap   Pss    3,551 kB
Java Heap     Pss    9,116 kB (App Summary)
Code          Pss   16,472 kB
Stack         Pss    1,144 kB
TOTAL PSS        1,021,454 kB
TOTAL RSS        1,132,408 kB
TOTAL SWAP               0 kB
```

→ メモリはほぼ全部が **native heap**（C++ の ESM パース＋ワールド構築）。Java は 9 MB で無視できる。
低減対象は native 側（ESM パース／ワールドデータ構造）に限られる。
