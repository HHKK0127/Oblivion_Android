# #236: NiSkinInstance / NiSkinData / NiSkinPartition のペイロード値オラクル（2026-12-25）

型被覆の次段として、NIF オラクルの dump driver に `NiSkin*` の参照・変換・重み・
インデックス値の出力を追加した。元 C++ パーサと Rust FFI パーサが同じ行を出し、
104 本の固定期待値と 1 バイト一致することを確認した。

> 注意（チケット原文）: オラクル一致（元 C++ と Rust の一致）は**原作エンジンとの
> 一致を意味しない**。両方とも同じ仕様解釈で書かれた再実装であり、原作側の根拠は
> 命令・データの裁定で別に押さえる。本増分は、これまで一致を見ていなかった
> skin ブロックのペイロード値（transform / 重み / palette / indices）を比較対象に
> 加えるもの。

## 追加した出力

`tools/nif_oracle/dump.cpp`:

- `NiSkinInstance` 各ブロック:
  `skininst[<i>] data=<idx>(<type>) partition=<...> skeleton=<...> bones=<n>` と
  `skininst_bone[i][k]=<idx>(<type>)`（64 要素超は先頭 16/末尾 16/中間件数/SHA-1）。
- `NiSkinData` 各ブロック:
  `skindata[i] root_rotation=... root_translation=... root_scale=... bones=<n>` と
  各 bone の `rotation` / `translation` / `scale` / `weights` 件数 / 全重みの
  `weights_sha1`（u16 vertexIndex + float weight を LE 正準化して SHA-1）、
  重みの先頭 8/末尾 8（16 件超は中間件数）。
- `NiSkinPartition` 各ブロック:
  `skinpart[i] partitions=<n> max_bones_per_partition=<n> max_bones_per_vertex=<n>` と
  各 partition の counts、bone palette、`packed_weights`（4×u16 + 4×f32 の
  正準 bytes の SHA-1 と先頭/末尾 16）、`indices`（LE u16 の SHA-1 と
  先頭/末尾 16）。

## 実装変更

- `rust/crates/nif-core/src/block.rs`: `parse_skin_partition_at(index)` に
  block type の一致チェックを追加（instance/data の `_at` と同じ契約）。
- `rust/crates/nif-core/src/lib.rs`: `NifParser::parse_skin_partition_at` を公開。
- `rust/crates/nif-ffi/src/lib.rs` / `nif_ffi.h`: `nif_parse_skin_partition_at`
  を追加（既存 `nif_parse_skin_partition` と同じ出力契約）。
- `rust/crates/nif-ffi/tests/c_abi_check.c`: NULL / 整列 / NO_BLOCK の契約検査を追加。
- `app/src/main/cpp/assets/nif_parser.cpp` / `.h`: `parseNiSkinPartitionAt` を追加し、
  partition の変換を `fillSkinPartition` に集約。
- `tools/nif_oracle/dump.cpp`: 3 種の skin ブロックを block table 順に走査して出力。
- `docs/evidence/fixtures/nif/oracle/`: `NiSkin*` を含む 6 本の期待値を再生成
  （他 98 本は不変）。再生成理由は新出力行の追加で、赤い理由は
  「型被覆のみで skin のスカラ/配列値が未比較だったため」。

## 被覆

固定期待値 104 本のうち `NiSkinInstance` / `NiSkinData` / `NiSkinPartition` を
含むのは 6 本（`shipwrecksail02` / `shirt_gnd` / `minotaurold` /
`mdtapestryskinned01` / `necrotapestryskinned01` / `obliviongate_forming`）。
ブロック数は 10 instances / 10 data / 10 partitions。期待値に現れる行数:
`skininst` 10、`skininst_bone` 143、`skindata` 10、`skindata_bone` 71、
`skindata_weight` 909（窓 + hash 併用）、`skinpart` 10、`skinpart_entry` 16、
`skinpart_packed` 416（窓 + hash）、`skinpart_index` 500（窓 + hash）。

## 検証

```text
cargo test --offline -p nif-core -p nif-ffi
  -> 63 passed (4 suites, 0.04s)
cargo test --offline --workspace
  -> 217 passed (31 suites, 0.91s)
nif-ffi C ABI check (gcc -std=c11 -Wall -Wextra -Wpedantic ... c_abi_check.c libnif_ffi.a)
  -> nif-ffi C ABI check: all assertions passed
python3 scripts/nif_oracle_check.py
  -> nif_oracle_check: 104 same / 0 diff / 0 missing (of 104)
OBLIVION_ALLOW_WSL=1 OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_HOST_JOBS=16 bash tools/host_tests/run_host_tests.sh
  -> === HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
python3 scripts/precheck.py <変更ファイル>; git diff --check
  -> precheck: OK; exit 0
```

## 陰性対照（値変更で差分が出ること）

`shirt_gnd.nif` のコピー（`/tmp/opencode/shirt_weight_mut.nif`、リポジトリ外）で
`NiSkinData[20]` の重み `0.556403458`（offset `0x1192` の f32）を `0.25` に書き換え、
`dump_rust` の出力を比較した。8 行差分（削除 2 + 追加 2 の内容）で、sha1 と
weight 値の両方が変化した:

```text
- skindata_bone[20][0] ... weights=40 weights_sha1=13ddc50fad6e5acd88ad97c1fa7c954edd6686f9
+ skindata_bone[20][0] ... weights=40 weights_sha1=49dc6bfcc27263169fc7072b05283d2d54557ed2
-   skindata_weight[20][0][4]=4 0.556403458
+   skindata_weight[20][0][4]=4 0.25
```

## 未確認

- 実機/Android ビルドでの確認は未実施（ホストの oracle / Rust テストのみ）。
- 意味論（重みや bone 参照の計算への使い方）は #343 / 既存 RE の範囲で、
  本増分は dump の値一致まで。
- `NiSkinPartition` の `vertex_map`（元 C++ が読まない）と `triangles` の別配列は
  従来どおり dump しない（`indices` と packed weights を比較）。
