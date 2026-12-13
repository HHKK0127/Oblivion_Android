# Phase A2: NIF accessor sweep (nif-core)

corpus: `tools/BSAFileExtractor/extracted/meshes` (8,032 `.nif`), 5 s cap/file

Accessors called per file: `parse_tri_strips_data(i)` and `parse_string_palette(i)`
for every block, then `parse_skin_instance`, `parse_skin_data`, `parse_skin_partition`,
`parse_collision_object`, `parse_rigid_body`, `parse_shape`, `parse_controller_manager`,
`parse_controller_sequence`, `parse_keyframe_data`, `parse_float_data`, `parse_pos_data`,
and `extract_all_geometry()` (the public parse_geometry entry: NiTriShape / NiTriStrips).

```text
total          8032
ok             8032
accessor_fail  0
parse_err      0
parse_panic    0
timeout        0
```

## Failures (top 20 by file size)

なし（8,032 件すべて parse と全 accessor が Err/panic/timeout なし）
