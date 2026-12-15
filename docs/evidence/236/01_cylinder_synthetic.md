# #236: bhkCylinderShape の合成テスト（2026-12-14）

- 実コーパスに bhkCylinderShape の検体は 0（v779 / #236 で見送り済み）。
- nif.xml（`niftools-nifxml.md:3074-3081`）のレイアウトに従い reader と合成テストだけを追加。

## レイアウト（nif.xml）

```text
bhkCylinderShape inherit bhkConvexShape:
  Unused 01   byte[8]
  Vertex A    Vector4   (hkVector4)
  Vertex B    Vector4   (hkVector4)
  Cylinder Radius float
  Unused 02   byte[12]
親（bhkSphereRepShape→bhkConvexShape）: Material(4) + Radius(4)
合計 4+4+8+16+16+4+12 = 64 バイト
```

## 実装

```text
block.rs  ShapeType::Cylinder = 10、seek 一覧と match に bhkCylinderShape、
          read_cylinder_shape(): radius=Cylinder Radius、vertices=[A,B]、
          height=|B-A|、center=中点
walk.rs   "bhkCylinderShape" => skip(64)
lib.rs    テスト bhk_cylinder() + cylinder_shape_reads_the_nifxml_layout
```

## 検証

```text
cargo test --offline -p nif-core cylinder_shape  -> 1 passed
cargo test --offline --workspace                 -> 207 passed (31 suites)
```

## 未確認

- 実ファイルでの確認は検体 0 のため不可。検体が手に入ったら oracle で突き合わせる。
