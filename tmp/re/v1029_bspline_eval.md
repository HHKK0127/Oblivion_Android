id: v1029
title: v1029 — KF B スプライン評価式の確定（NiBSpline 基底・compact 復号・CompFloat/CompTransform/Transform）
claim: Oblivion.exe v1.2.0.416 の実命令から KF の B スプライン評価式を確定した。基底関数は 0x6E6B50 が制御点数 N の開一様クランプ 3 次 B スプライン（次数 3、端点 4 重、knot 0..N-3、u=(N-3)*t、N=4.. は等価な分岐多項式）を計算し、4 制御点の重み w[0..3] を返す。compact チャンネルは 0x6E7470 が 0x730840 で short を offset + (short / 32767.0) * halfRange に復号し、handle + (start+c)*comps の 4*comps 値を重み付き合成する。非 compact は 0x6E72F0 が float 制御点に同じ重みを適用する。CompFloat は 0x6E60E0（vtable 0xA7BDDC slot23）、CompTransform は 0x6E5990（0xA7BC5C slot19）、Transform は 0x6E4C30（0xA7B9B4 slot19）。handle=0xFFFF は評価をスキップし保持値（CompFloat の Value / Transform の静的 Transform）を使う。回転は 4 成分を 0x72FAC0 で正規化して格納する。
status: confirmed
kind: 確定
targets: 0x6E6B50, 0x6E7470, 0x6E72F0, 0x730840, 0x6E60E0, 0x6E5990, 0x6E4C30, 0x6E78D0, 0x6CBC10, 0x72FAC0, 0xA7BC5C, 0xA7BDDC, 0xA7B9B4
evidence: 確定(命令), 確定(RTTI), 確定(データ), 部分確定
created: 2026-12-22
split: none

# v1029 — KF B スプライン評価式の確定

計測日: 2026-12-22。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
RTTI/vtable 根拠: `/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/tmp/re/cache/vtable_index.tsv` と PE 生バイト。
命令根拠: PE 生バイトを capstone 5.0.7 で直接逆アセンブルし、`docs/Oblivion_decompiled.c` と突合。
データ根拠: `/tmp/opencode/v1029_probe.py`（本ファイルの式を実装した検算器）、`tools/BSAFileExtractor/extracted/meshes/characters/_male/idle.kf`、`meshes/creatures/bear/equip.kf`。
記号: `[確定(命令)]` = 実命令で確認、`[確定(RTTI)]` = RTTI/vtable で確認、`[確定(データ)]` = 実データで確認、`[部分確定]` = 一部未確認、`[推定]` = 推定。

## 結論サマリ

- **基底評価（0x6E6B50）** `[確定(命令)]`: 制御点数 N（`NiBSplineBasisData+8`）に対し、正規化時間 t から開一様クランプ 3 次 B スプラインの 4 重み w[0..3] と制御点開始 index `start`（終端 `end=start+3`）を返す。
  - `u = (float)(N-3) * t`
  - `end = (t >= 1.0) ? (N-1) : (int)u + 3`（`(int)u` は `cvttsd2si` = 0 方向切り捨て）
  - `start = end - 3`
  - 局所成分 `x = u - start`（内点では [0,1)）
  - 結果は knot 列 `[0,0,0,0, 1,2,...,N-4, N-3,N-3,N-3,N-3]`（次数 3、端点 4 重）に対する Cox-de Boor の非零基底と一致する。N=4 は Bezier 基底、N=5/6 は同じクランプ 3 次 B スプラインをハードコード多項式で計算する。
  - 重みの和は常に 1.0（実装検算で N=4..128、t=0..1 の全格子で誤差 0）。N<4 は分岐外で重みを書かない。
- **重みの直接式（N>6 一般分岐）** `[確定(命令)]`:
  ```text
  u = (N - 3) * t
  end = (t >= 1.0) ? N - 1 : trunc(u) + 3
  start = end - 3
  p   = (end > 4) ? end - 4 : 0
  q   = (end >= 6) ? end - 5 : 0
  r   = (end < N - 2) ? end - 1 : N - 3
  s   = (end < N - 3) ? end : N - 3
  l20 = (end == 3) ? 1.0 : 0.5
  l18 = (end == N - 1) ? 1.0 : 0.5
  c0  = (end == 3) ? 1.0 : ((end == 4) ? 0.5 : 1/3)
  c1  = (end == 3) ? 0.5 : ((end == N - 1) ? 0.5 : 1/3)
  c2  = (end == N - 1) ? 1.0 : ((end == N - 2) ? 0.5 : 1/3)

  f8  = (end - 2) - u
  f9  = u - start
  t10 = f8 * l20 * f8 * c0
  t14 = c1 * ((r - u) * f9 * l18 + (u - p) * f8 * l20)
  t11 = f9 * c2 * f9 * l18
  w0 = t10 * f8
  w1 = (u - q) * t10 + t14 * (r - u)
  w2 = t11 * (s - u) + (u - p) * t14
  w3 = t11 * f9
  ```
  定数は実命令の `0.5`（`0xA3D65C`）、`1/3`（`0xA7C038`）と、N=4..6 分岐の double 定数 1.0/2.0/3.0 に対応する。
- **compact 制御点の復号（0x730840）** `[確定(命令)]`: signed 16-bit `s` を
  ```text
  value = (float)s / 32767.0 * halfRange + offset
  ```
  で f32 に戻す。分母は 32767.0（32768 ではない）。x87 の extended 精度で計算し final store は f32。0x6E7470 は `handle + (start + c) * comps` 番目の short から `4 * comps` 個を読み、制御点 c=0..3 の comps 成分をこの式で復号する。
- **チャンネル合成（0x6E7470 compact / 0x6E72F0 float）** `[確定(命令)]`: 出力 comps 個は
  ```text
  compact: out[j] = sum(c=0..3) w[c] * dequant(compact[handle + (start+c)*comps + j])
  float:   out[j] = sum(c=0..3) w[c] * floatControls[handle + (start+c)*comps + j]
  ```
  `handle` はチャンネル先頭の short/float 配列 index、データは制御点ごとに comps 成分が連続する CP-major 配置。範囲検査は原典に無い。
- **時間比とキャッシュ** `[確定(命令)]`: 3 クラスとも `t = (time - startTime) / (stopTime - startTime)` をそのまま評価器へ渡す（Evaluate 内で clamp/t<0 ガードは無い）。`time == cachedTime`（各オブジェクト +8）ならキャッシュ出力を返す。t>=1.0 は基底側が `end=N-1` を選ぶが、`u=(N-3)t` はそのままなので t>1.0 はクランプされず端点区間の多項式外挿になる。
- **クラス別の結線** `[確定(命令+RTTI)]`:
  - `NiBSplineCompFloatInterpolator` vtable `0xA7BDDC` slot23 (`+0x5C`) = `0x6E60E0`。`start +0xC`, `stop +0x10`, `SplineData +0x14`, `BasisData +0x18`, `Value +0x1C`, `Handle +0x20`, `Float Offset +0x24`, `Float Half Range +0x28`。Handle==0xFFFF のときは 0x6E7470 を呼ばず `Value` を返す。コンポーネント数 1。
  - `NiBSplineCompTransformInterpolator` vtable `0xA7BC5C` slot19 (`+0x4C`) = `0x6E5990`。各チャンネルを 0x6E7470 で評価する: translation comps=3（handle +0x3C, offset/half +0x48/+0x4C）、rotation comps=4（+0x40, +0x50/+0x54）、scale comps=1（+0x44, +0x58/+0x5C）。各 handle==0xFFFF はそのチャンネルをスキップし静的 Transform の保持値を使う。rotation は 0x72FAC0 で正規化、0x471390/0x471430/0x471560 で NaN/Inf 検査のうえ非 NaN 値のみキャッシュへ格納する。
  - `NiBSplineTransformInterpolator` vtable `0xA7B9B4` slot19 (`+0x4C`) = `0x6E4C30`。上記と同じ 3 チャンネル構成だが、0x6E72F0 で `NiBSplineData+8` の float 制御点列を直接評価する（offset/halfRange と 0x730840 は無い）。NIF ブロックサイズは 60 B（Transform 32 B + handle 12 B）。
  - 実測 NIF ブロックサイズ: `NiBSplineCompFloatInterpolator` 32 B、`NiBSplineCompTransformInterpolator` 84 B（60 B に 6 float offsets/halfRanges を加えたもの）、`NiBSplineTransformInterpolator` 60 B `[確定(データ)]`。
- **不正 Transform sentinel** `[確定(命令)]`: 0x6CBC10 はキャッシュ Transform の index 0, 4, 7 がすべて `-FLT_MAX`（`-3.4028235e38`）なら invalid (=1) を返す。Evaluate は invalid を返す場合 false を返し、最終キャッシュ時間を更新しない。

## 基底の等価定義（実装用）

制御点数 N（>=4）、次数 d=3、knot 列（N+4 本）:

```text
K = [0, 0, 0, 0, 1, 2, ..., N-4, N-3, N-3, N-3, N-3]
u = clamp? なし: u = (N - 3) * t
```

Cox-de Boor の次数 3 基底 B_{i,3}(u)（i=0..N-1）が 0x6E6B50 の w[start..start+3] に一致する。実装検算 `v1029_probe.py` で N=4,5,6,37,64,128 と t=0..1 の全格子を両方式で一致確認した。

## 検定値

### (a) 基底 weight（実装検算、weight 順は制御点 start..start+3）

```text
N    t     start..end  w[0..3]
4    0.50  0..3        [0.125000, 0.375000, 0.375000, 0.125000]
5    0.25  0..3        [0.125000, 0.593750, 0.250000, 0.031250]
6    0.25  0..3        [0.015625, 0.457031, 0.457031, 0.070312]
6    0.50  1..4        [0.031250, 0.468750, 0.468750, 0.031250]
37   0.25  8..11       [0.020833, 0.479167, 0.479167, 0.020833]
64   0.25  15..18      [0.070312, 0.611979, 0.315104, 0.002604]
128  0.50  62..65      [0.020833, 0.479167, 0.479167, 0.020833]
128  1.00  124..127    [0.000000, 0.000000, 0.000000, 1.000000]
```

### (b) 実データ: `_male/idle.kf` block 6（CompTransform, N=37, start/stop=0/6, T handle=512 offset=3.4191964 half=3.5935400, R handle=623 offset=0.4960960 half=0.5015125）

```text
t      ratio  start/end  translation(x,y,z)                 rotation raw (w,x,y,z)                      |raw|
0.0    0.00   0..3       (7.0104, -0.0070, -0.1743)         (0.99752, 0.00080, 0.01241, 0.06366)       0.99962
1.5    0.25   8..11      (7.0122, -0.0070,  0.0743)         (0.99759, 0.00145,-0.00512, 0.06367)       0.99963
3.0    0.50   17..20     (7.0124, -0.0070, -0.0619)         (0.99759, 0.00034, 0.00442, 0.06367)       0.99963
4.5    0.75   25..28     (7.0122, -0.0070,  0.0743)         (0.99759, 0.00145,-0.00515, 0.06367)       0.99963
6.0    1.00   33..36     (7.0104, -0.0070, -0.1743)         (0.99752, 0.00080, 0.01242, 0.06366)       0.99962
```

（rotation は 0x72FAC0 適用前の 4 成分合成値。原典はこれを正規化して格納する。t=0/6 と 1.5/4.5 の一致はこの KF の周期カーブ値。）

### (c) 実データ: `creatures/bear/equip.kf` CompFloat block 13（N=8, start=0, stop=1, handle=312, offset=0.7173368, half=1.0994642）

```text
ratio  start..end  short[handle+(start..start+3)]           out
0.00   0..3        [-21378, -30274, 32767, -32766]          0.000019
0.25   1..4        [-30274, 32767, -32766, -15727]          0.896587
0.50   2..5        [32767, -32766, -15727, 26386]           -0.020981
0.75   3..6        [-32766, -15727, 26386, -22973]          0.977587
1.00   4..7        [-15727, 26386, -22973, -21378]          0.000019
```

### (d) 非 compact 合成検定: N=5, t=0.25, w=[0.125,0.59375,0.25,0.03125], control=[10,20,30,40,50], handle=0, comps=1 -> `0.125*10 + 0.59375*20 + 0.25*30 + 0.03125*40 = 21.875`。

## 境界条件・注意

- `t = 1.0`: `end=N-1, start=N-4`, `w=[0,0,0,1]`（最後の制御点）。`t > 1.0` は `u=(N-3)t` のままなので外挿になる（Evaluate 自体は clamp しない）。
- `t < 0`: `(int)u` は 0 方向切り捨て。原典に負 index ガードは無く、呼出側が [start,stop] の時間を渡す前提。実アプリの `sample_bspline_comp_transform_keys` は ratio を [0,1] に clamp しており、[0,1] 内では本式と一致する `[確定(ソース)]`。
- `Handle == 0xFFFF`: そのチャンネルは評価しない（CompFloat は Value、Transform は静的 Transform 保持値）。
- `N < 4`: 0x6E6B50 は重みを書かずに戻る（有効な KF データでは未観測）。
- compact の `short` は signed（`movsx`）。dequant は `offset + (short / 32767.0) * halfRange` で、halfRange が負でもそのまま乗算する。
- `NiBSplineCompTransformInterpolator` の rotation はコンポーネント順 w,x,y,z として合成され、0x72FAC0 で正規化される（0x72FAC0 は x87 の逆数平方根近似＋Newton 補正）。
- 現行 `rust/crates/nif-core/src/block.rs` の `deboor_curve`／`eval_comp_channel` コメントは「原典未 RE」と書いているが、本 v1029 により [0,1] 内の評価式は原典一致として扱える。コード変更は本タスクの範囲外（別途コメント更新）。

## 検証手順

```text
python3 /tmp/opencode/v1029_probe.py
```

- 上記 probe は `tools/kf_walker.py` で実 KF を走査し、本ファイルの式で値を再計算する。
- 基底は独立実装（Cox-de Boor、knot 列 [0]*4 + 1..N-4 + [N-3]*4）と N=4..128・t=0..1 格子で一致（最大誤差 < 1e-5）。
- `python3 scripts/precheck.py tmp/re/v1029_bspline_eval.md` は OK。
- 本解析は read-only。`app/`・`rust/` は未変更。
