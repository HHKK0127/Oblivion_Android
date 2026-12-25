//! Skin, Havok collision and animation readers.
//!
//! These are the block-anchored readers of `nif_parser.cpp` (the Phase 30
//! skinning, collision and animation steps): unlike the geometry decode they do
//! not run during `parse`, they are called on demand by whoever needs a skin, a
//! collision shape or a controller sequence, and every one of them first seeks
//! to a block of a known type through the ranges the walker recorded.
//!
//! The layout comments mirror the C++ ones field for field, including the
//! quirks a retail corpus depends on: the skin partition link that lives on
//! `NiSkinData` only below 10.1.0.0, the vertex-weight flag byte that is absent
//! below 4.2.1.0, and `bhkMoppBvTreeShape` reading its leading shape reference
//! even on versions where the walker treats it as a per-block prefix.
//!
//! Every reader starts from a clean sticky flag on a cursor it positions
//! itself. The C++ parser instead inherits whatever the previous operation left
//! behind; after a successful parse the two agree, because a successful walk
//! clears that flag — which is what the differential oracle runs on.

use std::mem::{offset_of, size_of};

use crate::header::Header;
use crate::reader::Reader;
use crate::walk::{
    block_body_prefix, locate_block, WalkState, VERSION_10_1_0_106, VERSION_10_1_0_110,
    VERSION_10_1_0_113, VERSION_10_4_0_1, VERSION_20_1_0_0,
};
use crate::{Matrix3x3, Node, Transform, Vector3, Vector4};

// The C ABI points at these two directly, so their layouts are part of the
// contract rather than an implementation detail. The field offsets are asserted
// too: `nif-ffi` asserts the same two on its side, and only matching offsets
// make the pointer casts sound.
const _: () = assert!(size_of::<VertexWeight>() == 8);
const _: () = assert!(offset_of!(VertexWeight, weight) == 4);
const _: () = assert!(size_of::<PackedWeight>() == 24);
const _: () = assert!(offset_of!(PackedWeight, weights) == 8);

/// Upper bounds that keep a corrupt block header from turning into a huge
/// allocation. Retail files stay far below all of them.
const MAX_SKIN_BONES: u32 = 4096;
const MAX_SKIN_PARTITIONS: u32 = 4096;
const MAX_WEIGHTS_PER_VERTEX: u32 = 4;
const MAX_RIGID_BODY_CONSTRAINTS: u32 = 4096;
const MAX_CONVEX_VERTICES: u32 = 65536;
const MAX_STRIPS_DATA: u32 = 4096;
const MAX_SHAPE_FILTERS: u32 = 4096;
const MAX_LIST_SUB_SHAPES: u32 = 4096;
const MAX_MOPP_DATA_SIZE: u32 = 1 << 20;
/// nif.xml declares `Num Spheres` as `range="1:8"`.
const MAX_MULTI_SPHERES: u32 = 8;
// Animation limits — the same two values `nif_parser.cpp` keeps for the
// controller manager and sequence readers that moved here.
const MAX_CONTROLLER_SEQUENCES: u32 = 4096;
const MAX_CONTROLLED_BLOCKS: u32 = 4096;
const MAX_PALETTE_BYTES: u32 = 1 << 20;

/// `NiSkinInstance`: Data | Skin Partition (since 10.1.0.101) | Skeleton Root |
/// Num Bones | Bones. The partition index is the `0xFFFFFFFF` sentinel below
/// 10.1.0.101, where the skin instance has no partition of its own.
#[derive(Clone, Debug, Default, PartialEq, Eq)]
pub struct SkinInstance {
    pub skin_data_index: u32,
    pub skin_partition_index: u32,
    pub skeleton_root_index: u32,
    pub bone_node_indices: Vec<u32>,
}

/// One entry of a bone's `BoneVertData` array: an index and its weight.
///
/// `repr(C)` because the C ABI hands a pointer straight at a `Vec` of these,
/// matching `nif_skin_vertex_weight`.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct VertexWeight {
    pub vertex_index: u16,
    pub weight: f32,
}

/// `BoneData`: a skin transform, a bounding sphere (skipped, as in the
/// original) and the per-vertex weights.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct BoneData {
    pub skin_transform: Transform,
    pub vertex_weights: Vec<VertexWeight>,
}

/// `NiSkinData`: Skin Transform | [Skin Partition, 4.0.0.2..10.1.0.0] | Num
/// Bones | Has Vertex Weights (since 4.2.1.0) | BoneData[Num Bones].
#[derive(Clone, Debug, Default, PartialEq)]
pub struct SkinData {
    pub root_rotation: Matrix3x3,
    pub root_translation: Vector3,
    pub root_scale: f32,
    pub num_bones: u32,
    pub bone_data: Vec<BoneData>,
}

/// GPU-ready weights for one vertex: four bone indices and four weights, both
/// truncated to four entries the way the original packs them.
///
/// `repr(C)` for the same reason as [`VertexWeight`]: the C ABI points at a
/// `Vec` of these and expects `nif_packed_weight`'s layout.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct PackedWeight {
    pub bone_indices: [u16; 4],
    pub weights: [f32; 4],
}

/// One entry of the skin partition array. The vertex map is dropped — the
/// packed weights already cover every vertex — exactly as the original does.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct Partition {
    pub num_vertices: u32,
    pub num_triangles: u32,
    pub bone_palette: Vec<u16>,
    pub packed_weights: Vec<PackedWeight>,
    pub indices: Vec<u16>,
}

/// `NiSkinPartition`: Num Partitions | Partitions[Num Partitions], plus the two
/// maxima the reader derives while walking them.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct SkinPartition {
    pub partitions: Vec<Partition>,
    pub max_bones_per_partition: u32,
    pub max_bones_per_vertex: u32,
}

/// The concrete collision shape of a block, matching `CollisionShapeType`.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
#[repr(u32)]
pub enum ShapeType {
    #[default]
    None = 0,
    Box = 1,
    Sphere = 2,
    Capsule = 3,
    ConvexHull = 4,
    TriMesh = 5,
    MoppBvTree = 6,
    List = 7,
    /// bhkTransformShape: a shape reference plus a 4x4 transform. The C schema
    /// has no transform field, so only `radius` and `child_shape_ref` are
    /// exposed; the 64 transform bytes are consumed so the extent still matches
    /// what the walker measured.
    Transform = 8,
    /// bhkMultiSphereShape: the NiBound centers go to `vertices` and the
    /// largest NiBound radius to `radius`.
    MultiSphere = 9,
    /// bhkCylinderShape (nif.xml): Vertex A/B go to `vertices[0..2]` and the
    /// Cylinder Radius to `radius`. Synthetic-test only (#236): the corpus has
    /// no bhkCylinderShape sample.
    Cylinder = 10,
}

/// A decoded Havok shape. Which fields are populated depends on `shape_type`;
/// `sub_shape_refs` / `strips_data_refs` / `child_shape_ref` are block table
/// indices for the caller to follow, which is what the original records too.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct CollisionShape {
    pub shape_type: ShapeType,
    pub center: Vector3,
    pub half_extents: Vector3,
    pub radius: f32,
    pub height: f32,
    pub vertices: Vec<Vector3>,
    /// Convex-hull planes as stored on disk (hkVector4: xyz is the face normal,
    /// w is the plane offset — not a unit normal). The old reader skipped them;
    /// the oracle compares them now (#236).
    pub planes: Vec<Vector4>,
    pub triangles: Vec<[u16; 3]>,
    pub mopp_data: Vec<u8>,
    pub mopp_data_size: u32,
    pub child_shape_ref: u32,
    pub strips_data_refs: Vec<u32>,
    pub sub_shape_refs: Vec<u32>,
}

/// A decoded `NiTriStripsData` block, kept before triangle expansion so the
/// oracle can compare the on-disk strip payload (#236). `body_size` is the
/// measured block body (past the per-block prefix).
#[derive(Clone, Debug, Default, PartialEq)]
pub struct TriStripsData {
    pub body_size: u32,
    /// Num Vertices as declared on disk.
    pub vertex_count: u32,
    pub vertices: Vec<Vector3>,
    /// Num Triangles as declared on disk.
    pub triangle_count: u32,
    pub strip_lengths: Vec<u16>,
    pub strip_points: Vec<u16>,
}

/// The numbers a caller draws a rigid body with, matching `RigidBodyInfo`.
#[derive(Clone, Debug, PartialEq)]
pub struct RigidBodyInfo {
    pub mass: f32,
    pub friction: f32,
    pub restitution: f32,
    pub linear_velocity: Vector3,
    pub angular_velocity: Vector3,
    pub transform: Transform,
    pub collision_group: u32,
    pub collision_filter: u32,
    pub is_trigger: bool,
    /// `bhkRigidBodyCInfo` Collision Response byte (on-disk u8, early in the
    /// record). Kept so the oracle can compare a scalar the old reader skipped.
    pub collision_response: u8,
    /// Linear / Angular Damping and the max velocities, read from the same
    /// 196-byte block. The old reader skipped them; the oracle compares them now.
    pub linear_damping: f32,
    pub angular_damping: f32,
    pub max_linear_velocity: f32,
    pub max_angular_velocity: f32,
}

impl Default for RigidBodyInfo {
    fn default() -> Self {
        Self {
            // The C++ struct's own initialisers, which is what a caller sees
            // when the body block could not be read.
            mass: 1.0,
            friction: 0.5,
            restitution: 0.3,
            linear_velocity: Vector3::default(),
            angular_velocity: Vector3::default(),
            transform: Transform::default(),
            collision_group: 0,
            collision_filter: 0,
            is_trigger: false,
            collision_response: 0,
            linear_damping: 0.0,
            angular_damping: 0.0,
            max_linear_velocity: 0.0,
            max_angular_velocity: 0.0,
        }
    }
}

/// `bhkCollisionObject` with its body and shape already resolved, matching
/// `CollisionObject`.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct CollisionObject {
    pub node_index: u32,
    pub rigid_body_index: u32,
    pub body_info: RigidBodyInfo,
    pub shape: CollisionShape,
    pub target_name: String,
}

/// One rigid body read: the values as far as they were read, the shape
/// reference that came with them, and whether the read ran to the end.
///
/// The original reader writes through a caller's struct and returns false when
/// a check trips, so the caller keeps everything read up to that point — the
/// collision object logs and continues with it. `complete` is how that shows
/// through an `Option`: `None` means the block could not be reached at all (the
/// original returns false having touched nothing), `Some` always carries the
/// partial values.
#[derive(Clone, Debug, PartialEq)]
pub struct RigidBodyRead {
    pub info: RigidBodyInfo,
    pub shape_index: u32,
    pub complete: bool,
}

/// Dequantizes one compact channel and evaluates its open uniform cubic
/// B-spline at `ratio` in [0, 1].
fn eval_comp_channel(
    raw: &[i16],
    handle: u32,
    nctrl: usize,
    stride: usize,
    bias: f32,
    multiplier: f32,
    ratio: f32,
) -> Option<Vec<f32>> {
    if handle == 0xFFFF || nctrl == 0 || !bias.is_finite() || !multiplier.is_finite() {
        return None;
    }
    let start = handle as usize;
    let needed = nctrl.checked_mul(stride)?;
    let end = start.checked_add(needed)?;
    if end > raw.len() {
        return None;
    }
    let mut control = Vec::with_capacity(needed);
    for &short in &raw[start..end] {
        control.push(bias + (short as f32 / 32767.0) * multiplier);
    }
    let degree = 3.min(nctrl.saturating_sub(1));
    let u_max = (nctrl - degree) as f32;
    let u = ratio.clamp(0.0, 1.0) * u_max;
    Some(deboor_curve(&control, nctrl, stride, degree, u))
}

/// Open uniform clamped B-spline evaluated with De Boor's algorithm.
fn deboor_curve(
    control: &[f32],
    nctrl: usize,
    stride: usize,
    degree: usize,
    u: f32,
) -> Vec<f32> {
    if nctrl == 0 || stride == 0 {
        return vec![0.0; stride];
    }
    if degree == 0 || nctrl == 1 {
        return control[0..stride].to_vec();
    }
    let d = degree.min(nctrl - 1);
    let u_max = (nctrl - d) as f32;
    let u = u.clamp(0.0, u_max);
    let knot = |idx: isize| -> f32 {
        let di = d as isize;
        let n_d = (nctrl - d) as isize;
        if idx <= di {
            0.0
        } else {
            (idx - di).min(n_d) as f32
        }
    };
    let mut k = (u.floor() as usize) + d;
    if k >= nctrl {
        k = nctrl - 1;
    }
    if k < d {
        k = d;
    }
    let mut pts: Vec<Vec<f32>> = Vec::with_capacity(d + 1);
    for j in 0..=d {
        let cp = (k + j).saturating_sub(d).min(nctrl - 1);
        pts.push(control[cp * stride..(cp + 1) * stride].to_vec());
    }
    for r in 1..=d {
        for j in (r..=d).rev() {
            let i = (k + j) as isize - d as isize;
            let left = knot(i);
            let right = knot(i + 1 + d as isize - r as isize);
            let span = right - left;
            let alpha = if span.abs() > f32::EPSILON {
                (u - left) / span
            } else {
                0.0
            };
            let mut next = vec![0.0f32; stride];
            for s in 0..stride {
                next[s] = (1.0 - alpha) * pts[j - 1][s] + alpha * pts[j][s];
            }
            pts[j] = next;
        }
    }
    pts[d].clone()
}

/// Reads the skin and collision blocks of one already-walked file.
pub(crate) struct BlockReader<'a> {
    r: Reader<'a>,
    header: &'a Header,
    walk: &'a WalkState,
    nodes: &'a [Node],
}

impl<'a> BlockReader<'a> {
    pub(crate) fn new(
        data: &'a [u8],
        header: &'a Header,
        walk: &'a WalkState,
        nodes: &'a [Node],
    ) -> Self {
        Self {
            r: Reader::new(data),
            header,
            walk,
            nodes,
        }
    }

    // -----------------------------------------------------------------
    // Block location
    // -----------------------------------------------------------------

    fn block_type_name(&self, index: u32) -> String {
        self.header
            .block_type_indices
            .get(index as usize)
            .and_then(|type_index| self.header.block_type_names.get(*type_index as usize))
            .cloned()
            .unwrap_or_default()
    }

    /// One past the last body byte of a block; zero when out of range.
    fn block_end(&self, index: u32) -> usize {
        self.walk.ends.get(index as usize).copied().unwrap_or(0)
    }

    fn locate(&self, index: u32) -> Option<usize> {
        locate_block(self.walk, self.header, index)
    }

    /// Indices of every block of one type, in file order. Empty until the file
    /// has been walked, which is what `findBlocksOfType` reports too.
    fn find_blocks_of_type(&self, type_name: &str) -> Vec<u32> {
        if !self.walk.walked {
            return Vec::new();
        }
        (0..self.header.block_type_indices.len() as u32)
            .filter(|index| self.block_type_name(*index) == type_name)
            .collect()
    }

    /// Point the cursor at the first field of the first block of `type_name`.
    fn seek_to_block_of_type(&mut self, type_name: &str) -> Option<u32> {
        let blocks = self.find_blocks_of_type(type_name);
        let index = *blocks.first()?;
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        Some(index)
    }

    /// Point the cursor at the lowest-indexed block among `type_names`.
    fn seek_to_any_block_of_type(&mut self, type_names: &[&str]) -> Option<u32> {
        let mut best: Option<u32> = None;
        for type_name in type_names {
            for index in self.find_blocks_of_type(type_name) {
                if best.is_none_or(|current| index < current) {
                    best = Some(index);
                }
            }
        }
        let index = best?;
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        Some(index)
    }

    // -----------------------------------------------------------------
    // Typed reads shared by these readers
    // -----------------------------------------------------------------

    fn vector3(&mut self) -> Vector3 {
        Vector3 {
            x: self.r.f32(),
            y: self.r.f32(),
            z: self.r.f32(),
        }
    }

    /// hkVector4 / hkQuaternion: three components padded to sixteen bytes; the
    /// padding word is dropped.
    fn hk_vector3(&mut self) -> Vector3 {
        let vector = self.vector3();
        self.r.f32();
        vector
    }

    fn matrix3x3(&mut self) -> Matrix3x3 {
        let mut matrix = Matrix3x3::default();
        for row in matrix.m.iter_mut() {
            for cell in row.iter_mut() {
                *cell = self.r.f32();
            }
        }
        matrix
    }

    /// The skin transform inside a `BoneData` entry: rotation, translation,
    /// then scale — the opposite order to a NiAVObject transform.
    ///
    /// The original reader walks this block rotation first
    /// (`skinTransform.rotation = readMatrix3x3()` before the translation),
    /// which is what the differential oracle compares against; reading it the
    /// NiAVObject way round swaps the matrix and the vector and still "works",
    /// which is exactly the class of bug only a byte comparison catches.
    fn skin_transform(&mut self) -> Transform {
        let rotation = self.matrix3x3();
        let translation = self.vector3();
        let scale = self.r.f32();
        Transform {
            rotation,
            translation,
            scale,
        }
    }

    // -----------------------------------------------------------------
    // Skinning
    // -----------------------------------------------------------------

    /// `NiSkinInstance`: Data:Ref | Skin Partition:Ref (since 10.1.0.101) |
    /// Skeleton Root:Ptr | Num Bones | Bones:Ptr[Num Bones].
    pub(crate) fn parse_skin_instance(&mut self) -> Option<SkinInstance> {
        self.seek_to_block_of_type("NiSkinInstance")?;
        self.read_skin_instance()
    }

    /// `NiSkinInstance` at a known block-table index.
    pub(crate) fn parse_skin_instance_at(&mut self, index: u32) -> Option<SkinInstance> {
        if self.block_type_name(index) != "NiSkinInstance" {
            return None;
        }
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        self.r.clear_error();
        self.read_skin_instance()
    }

    fn read_skin_instance(&mut self) -> Option<SkinInstance> {
        let mut skin = SkinInstance {
            skin_data_index: self.r.u32(),
            ..SkinInstance::default()
        };
        skin.skin_partition_index = if self.header.version >= 0x0A01_0065 {
            self.r.u32()
        } else {
            0xFFFF_FFFF
        };
        skin.skeleton_root_index = self.r.u32();
        let num_bones = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        if num_bones > MAX_SKIN_BONES {
            self.r.set_error();
            return None;
        }
        for _ in 0..num_bones {
            skin.bone_node_indices.push(self.r.u32());
        }
        if self.r.has_error() {
            return None;
        }
        Some(skin)
    }

    /// Skin Instance reference of a `NiTriShape` / `NiTriStrips` block at
    /// `index`, past the NiObjectNET / NiAVObject / Data fields. Returns
    /// `0xFFFF_FFFF` when the geometry has no skin instance attached.
    ///
    /// Versions whose layout differs from the shipped 20.0.0.x line are
    /// rejected rather than guessed at: the caller then treats the geometry as
    /// unskinned.
    pub(crate) fn parse_geometry_skin_instance_index(&mut self, index: u32) -> Option<u32> {
        if self.header.version < 0x0303_000D {
            return None;
        }
        let type_name = self.block_type_name(index);
        if type_name != "NiTriShape" && type_name != "NiTriStrips" {
            return None;
        }
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        self.r.clear_error();
        self.r.skip_ni_object_net(self.header.has_block_type_table);
        if !self.header.has_block_type_table {
            return None;
        }
        // NiAVObject: Flags | Translation | Rotation | Scale | Properties |
        // Collision Object. The flags are a full u32 only in the legacy line
        // the walker's read_bool_field covers; shipped files are 20.0.0.x.
        self.r.skip(2);
        self.r.skip(12);
        self.r.skip(36);
        self.r.skip(4);
        let property_count = self.r.u32();
        self.r.skip_ref_array(property_count);
        self.r.skip(4); // collision object
        // NiGeometry: Data | Skin Instance.
        self.r.skip(4);
        let skin_index = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        Some(skin_index)
    }

    /// `NiSkinData` at the first block of that type.
    pub(crate) fn parse_skin_data(&mut self) -> Option<SkinData> {
        let index = self.seek_to_block_of_type("NiSkinData")?;
        self.parse_skin_data_at(index)
    }

    /// `NiSkinData` at a known block: Skin Transform | [Skin Partition] | Num
    /// Bones | Has Vertex Weights | BoneData[Num Bones].
    pub(crate) fn parse_skin_data_at(&mut self, index: u32) -> Option<SkinData> {
        if self.block_type_name(index) != "NiSkinData" {
            return None;
        }
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        self.r.clear_error();
        let block_end = self.block_end(index);

        let root_rotation = self.matrix3x3();
        let root_translation = self.vector3();
        let root_scale = self.r.f32();

        // The partition link lives on this block only below 10.1.0.0, where the
        // skin instance has no partition of its own.
        if (0x0400_0002..0x0A01_0000).contains(&self.header.version) {
            self.r.skip(4); // Skin Partition
        }

        let num_bones = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        if num_bones == 0 || num_bones > MAX_SKIN_BONES {
            self.r.set_error();
            return None;
        }

        // Without this flag the bone list holds transforms only and every Num
        // Vertices field is followed directly by the next bone. The byte itself
        // is absent below 4.2.1.0, where the flag defaults to true.
        let mut has_vertex_weights_byte = 1u8;
        if self.header.version >= 0x0402_0100 {
            has_vertex_weights_byte = self.r.u8();
        }
        let has_vertex_weights = has_vertex_weights_byte != 0;
        if self.r.has_error() {
            return None;
        }

        let mut data = SkinData {
            root_rotation,
            root_translation,
            root_scale,
            num_bones,
            bone_data: Vec::with_capacity(num_bones as usize),
        };

        for _ in 0..num_bones {
            let mut bone = BoneData {
                skin_transform: self.skin_transform(),
                vertex_weights: Vec::new(),
            };
            self.r.skip(16); // Bounding Sphere: Center + Radius

            let num_vertices = self.r.u16();
            if self.r.has_error() {
                return None;
            }
            if !has_vertex_weights {
                data.bone_data.push(bone);
                continue;
            }
            let needed = (num_vertices as usize).saturating_mul(6);
            if self.r.pos().saturating_add(needed) > block_end {
                self.r.set_error();
                return None;
            }
            bone.vertex_weights.reserve(num_vertices as usize);
            for _ in 0..num_vertices {
                let vertex_index = self.r.u16();
                let weight = self.r.f32();
                bone.vertex_weights.push(VertexWeight {
                    vertex_index,
                    weight,
                });
            }
            if self.r.has_error() {
                return None;
            }
            data.bone_data.push(bone);
        }

        Some(data)
    }

    /// `NiSkinPartition` at the first block of that type.
    pub(crate) fn parse_skin_partition(&mut self) -> Option<SkinPartition> {
        let index = self.seek_to_block_of_type("NiSkinPartition")?;
        self.parse_skin_partition_at(index)
    }

    /// `NiSkinPartition` at a known block.
    ///
    /// Every optional payload is gated by its own flag byte, and each one is
    /// measured against the block end before it is read, so a corrupt count
    /// stops the read instead of walking off the block.
    pub(crate) fn parse_skin_partition_at(&mut self, index: u32) -> Option<SkinPartition> {
        if self.block_type_name(index) != "NiSkinPartition" {
            return None;
        }
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        let block_end = self.block_end(index);

        let num_partitions = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        if num_partitions > MAX_SKIN_PARTITIONS {
            self.r.set_error();
            return None;
        }

        let mut partition = SkinPartition {
            partitions: Vec::with_capacity(num_partitions as usize),
            max_bones_per_partition: 0,
            max_bones_per_vertex: 0,
        };

        for _ in 0..num_partitions {
            let num_vertices = self.r.u16() as u32;
            let num_triangles = self.r.u16() as u32;
            let num_bones = self.r.u16() as u32;
            let num_strips = self.r.u16() as u32;
            let num_weights_per_vertex = self.r.u16() as u32;
            if self.r.has_error() {
                return None;
            }
            if num_bones > MAX_SKIN_BONES || num_weights_per_vertex > MAX_WEIGHTS_PER_VERTEX {
                self.r.set_error();
                return None;
            }

            partition.max_bones_per_partition = partition.max_bones_per_partition.max(num_bones);
            partition.max_bones_per_vertex =
                partition.max_bones_per_vertex.max(num_weights_per_vertex);

            let mut part = Partition {
                num_vertices,
                num_triangles,
                ..Partition::default()
            };

            part.bone_palette.reserve(num_bones as usize);
            for _ in 0..num_bones {
                part.bone_palette.push(self.r.u16());
            }

            // Vertex map: dropped, the packed weights cover every vertex.
            if self.r.u8() != 0 {
                let needed = (num_vertices as usize).saturating_mul(2);
                if self.r.pos().saturating_add(needed) > block_end {
                    self.r.set_error();
                    return None;
                }
                self.r.skip(needed);
            }

            if self.r.u8() != 0 {
                let needed = (num_vertices as usize)
                    .saturating_mul(num_weights_per_vertex as usize)
                    .saturating_mul(4);
                if self.r.pos().saturating_add(needed) > block_end {
                    self.r.set_error();
                    return None;
                }
                part.packed_weights
                    .resize(num_vertices as usize, PackedWeight::default());
                for weight in part.packed_weights.iter_mut() {
                    for slot in 0..num_weights_per_vertex as usize {
                        let value = self.r.f32();
                        if slot < MAX_WEIGHTS_PER_VERTEX as usize {
                            weight.weights[slot] = value;
                        }
                    }
                }
            }

            // Strip lengths are present for every partition, even at zero strips.
            let mut strip_lengths = Vec::with_capacity(num_strips as usize);
            for _ in 0..num_strips {
                strip_lengths.push(self.r.u16());
            }
            if self.r.has_error() {
                return None;
            }

            let has_faces = self.r.u8() != 0;
            if self.r.has_error() {
                return None;
            }

            let mut total_indices = 0u32;
            if has_faces {
                if num_strips != 0 {
                    for length in &strip_lengths {
                        total_indices = total_indices.saturating_add(*length as u32);
                    }
                } else {
                    total_indices = num_triangles.saturating_mul(3);
                }
            }

            let needed = (total_indices as usize).saturating_mul(2);
            if self.r.pos().saturating_add(needed) > block_end {
                self.r.set_error();
                return None;
            }
            part.indices.reserve(total_indices as usize);
            for _ in 0..total_indices {
                part.indices.push(self.r.u16());
            }

            if self.r.u8() != 0 {
                let needed =
                    (num_vertices as usize).saturating_mul(num_weights_per_vertex as usize);
                if self.r.pos().saturating_add(needed) > block_end {
                    self.r.set_error();
                    return None;
                }
                if part.packed_weights.len() < num_vertices as usize {
                    part.packed_weights
                        .resize(num_vertices as usize, PackedWeight::default());
                }
                for weight in part.packed_weights.iter_mut() {
                    for slot in 0..num_weights_per_vertex as usize {
                        let value = self.r.u8() as u16;
                        if slot < MAX_WEIGHTS_PER_VERTEX as usize {
                            weight.bone_indices[slot] = value;
                        }
                    }
                }
            }
            if self.r.has_error() {
                return None;
            }

            partition.partitions.push(part);
        }

        Some(partition)
    }

    // -----------------------------------------------------------------
    // Collision
    // -----------------------------------------------------------------

    /// `bhkCollisionObject` / `bhkBlendCollisionObject` with body and shape
    /// resolved. A body or shape that cannot be read is reported by leaving it
    /// at its default, which is what the original does too (it logs and
    /// continues), so a collision object whose body is broken still comes back.
    pub(crate) fn parse_collision_object(&mut self) -> Option<CollisionObject> {
        let index =
            self.seek_to_any_block_of_type(&["bhkCollisionObject", "bhkBlendCollisionObject"])?;
        let is_blend = self.block_type_name(index) == "bhkBlendCollisionObject";

        let mut object = CollisionObject {
            node_index: self.r.u32(),
            ..CollisionObject::default()
        };
        let _flags = self.r.u16();
        object.rigid_body_index = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        if is_blend {
            self.r.skip(8); // Heir Gain + Vel Gain
            if self.r.has_error() {
                return None;
            }
        }

        if let Some(read) = self.parse_rigid_body_at(object.rigid_body_index) {
            // The original writes the body through its reference even when the
            // read stopped partway, so a partial body is still what a caller
            // sees; the shape is only followed on a complete read.
            object.body_info = read.info;
            if read.complete && read.shape_index != 0xFFFF_FFFF {
                // A shape whose own read stops partway still replaces the
                // default: the original keeps whatever the reader filled.
                if let Some((shape, _complete)) = self.parse_shape_at(read.shape_index) {
                    object.shape = shape;
                }
            }
        }

        // The Target is a block index; surface the node name when it is in
        // range, as the original does.
        if let Some(node) = self.nodes.get(object.node_index as usize) {
            object.target_name = node.name.clone();
        }

        Some(object)
    }

    /// `bhkRigidBody` / `bhkRigidBodyT` at the first block of either type. The
    /// T variant derives from the plain one without adding a single field.
    pub(crate) fn parse_rigid_body(&mut self) -> Option<RigidBodyRead> {
        let index = self.seek_to_any_block_of_type(&["bhkRigidBody", "bhkRigidBodyT"])?;
        self.parse_rigid_body_at(index)
    }

    /// The rigid body at a known block: its values (possibly partial), its
    /// shape reference, and how far the read got.
    ///
    /// Layout (version 20.0.0.4): Shape | Havok Filter | World Object Info(20)
    /// | Entity Info(4) | Rigid Body Info(196) | Num Constraints | Constraints |
    /// Body Flags.
    ///
    /// The 10.0.1.x / 10.1.0.x files differ in two ways (v750):
    ///   * the block's leading word is the Shape reference, and the next word is
    ///     nif.xml's `Unknown Int` (the walk treats the leading word as the
    ///     per-block prefix, so `locate()` lands after Shape — the reader has to
    ///     start at the raw offset instead);
    ///   * `bhkRigidBodyCInfo550_660` is 168 bytes below 10.1.0.0: the leading
    ///     six fields and the three Max fields only exist from 10.1.0.0 on, so
    ///     196 - 16 - 12 = 168.
    ///
    /// A reader that follows the 20.x layout on a legacy file runs past the
    /// block and trips the constraint check on the bytes that follow — which is
    /// where the original stops too, leaving everything it read in the caller's
    /// struct.
    pub(crate) fn parse_rigid_body_at(&mut self, index: u32) -> Option<RigidBodyRead> {
        let raw = *self.walk.offsets.get(index as usize)?;
        let end = *self.walk.ends.get(index as usize)?;
        let type_name = self.block_type_name(index);
        let prefix =
            block_body_prefix(self.header.version, self.walk.block_prefix, &type_name) as usize;
        if raw > end {
            return None;
        }
        self.r.set_pos(raw);

        let shape_index = self.r.u32();

        // The leading word is the Shape reference on every version. On the
        // 10.0.1.x / 10.1.0.x files the walk counted that word as the per-block
        // prefix and the following word as `Unknown Int`, so the reader skips it
        // to stay aligned with the measured block.
        if prefix != 0 {
            self.r.skip(4); // Unknown Int (until 10.0.1.2 per nif.xml; needed at 10.1.0.x too)
        }

        // Havok Filter at the bhkWorldObject level carries the layer/group bits
        // the rest of the engine uses for collision filtering.
        let layer = self.r.u8();
        let filter_flags = self.r.u8();
        let group = self.r.u16();
        let mut info = RigidBodyInfo {
            collision_group: layer as u32,
            collision_filter: group as u32,
            is_trigger: (filter_flags & 0x80) != 0,
            ..RigidBodyInfo::default()
        };

        self.r.skip(20); // World Object Info
        self.r.skip(4); // Entity Info

        // bhkRigidBodyCInfo550_660: 196 bytes from 10.1.0.0, 168 below it (v750).
        // The leading six fields (16 B) exist only from 10.1.0.0 on.
        let modern_cinfo = self.header.version >= 0x0A01_0000;
        if modern_cinfo {
            self.r.skip(4); // Unused 01
            self.r.skip(4); // Havok Filter (duplicate)
            self.r.skip(4); // Unused 02
            info.collision_response = self.r.u8(); // Collision Response
            self.r.skip(1); // Unused 03
            self.r.skip(2); // Process Contact Callback Delay
        }
        self.r.skip(4); // Unused 04

        let translation = self.hk_vector3();
        let rotation = self.hk_vector3(); // hkQuaternion
        info.linear_velocity = self.hk_vector3();
        info.angular_velocity = self.hk_vector3();
        self.r.skip(48); // Inertia Tensor (hkMatrix3)
        self.r.skip(16); // Center (hkVector4)

        info.mass = self.r.f32();
        info.linear_damping = self.r.f32();
        info.angular_damping = self.r.f32();
        info.friction = self.r.f32();
        info.restitution = self.r.f32();
        if modern_cinfo {
            // The three Max fields (12 B) also exist only from 10.1.0.0 on.
            info.max_linear_velocity = self.r.f32();
            info.max_angular_velocity = self.r.f32();
            self.r.f32(); // Penetration Depth
        }
        self.r.u8(); // Motion System
        self.r.u8(); // Deactivator Type
        self.r.u8(); // Solver Deactivation
        self.r.u8(); // Quality Type
        self.r.skip(12); // Unused 05
        if self.r.has_error() {
            return Some(RigidBodyRead {
                info,
                shape_index,
                complete: false,
            });
        }

        info.transform.translation = translation;
        let _rotation = rotation; // Quaternion order needs the Havok convention

        let num_constraints = self.r.u32();
        if self.r.has_error() {
            return Some(RigidBodyRead {
                info,
                shape_index,
                complete: false,
            });
        }
        if num_constraints > MAX_RIGID_BODY_CONSTRAINTS {
            // The original reports this and returns false without touching the
            // sticky flag; nothing reads again on this path either way.
            return Some(RigidBodyRead {
                info,
                shape_index,
                complete: false,
            });
        }
        self.r.skip_ref_array(num_constraints);
        self.r.skip(4); // Body Flags
        if self.r.has_error() {
            return Some(RigidBodyRead {
                info,
                shape_index,
                complete: false,
            });
        }

        Some(RigidBodyRead {
            info,
            shape_index,
            complete: true,
        })
    }

    /// The first shape-derived block in the file. `bhkShape` is abstract: the
    /// concrete reader is picked from the block's own type name.
    pub(crate) fn parse_shape(&mut self) -> Option<(CollisionShape, bool)> {
        let index = self.seek_to_any_block_of_type(&[
            "bhkSphereShape",
            "bhkBoxShape",
            "bhkCapsuleShape",
            "bhkCylinderShape",
            "bhkConvexVerticesShape",
            "bhkNiTriStripsShape",
            "bhkMoppBvTreeShape",
            "bhkListShape",
            "bhkMeshShape",
        ])?;
        self.parse_shape_at(index)
    }

    /// The shape carried by a known block, with a flag for whether the read ran
    /// to the end. A read that stopped partway still returns the fields it
    /// filled, which is what the original leaves in its caller's struct (its
    /// shape readers set `type` and push references before they can fail).
    pub(crate) fn parse_shape_at(&mut self, index: u32) -> Option<(CollisionShape, bool)> {
        let type_name = self.block_type_name(index);
        let offset = self.locate(index)?;
        self.r.set_pos(offset);

        let shape = match type_name.as_str() {
            "bhkSphereShape" => self.read_sphere_shape(),
            "bhkBoxShape" => self.read_box_shape(),
            "bhkCapsuleShape" => self.read_capsule_shape(),
            "bhkCylinderShape" => self.read_cylinder_shape(),
            "bhkConvexVerticesShape" => self.read_convex_vertices_shape(),
            "bhkNiTriStripsShape" => self.read_ni_tri_strips_shape(),
            "bhkMoppBvTreeShape" => self.read_mopp_bv_tree_shape(),
            "bhkListShape" => self.read_list_shape(),
            "bhkMeshShape" => self.read_mesh_shape(),
            "bhkTransformShape" => self.read_transform_shape(),
            "bhkMultiSphereShape" => self.read_multi_sphere_shape(),
            _ => {
                // Unsupported shape type: the original reports failure here.
                self.r.set_error();
                CollisionShape::default()
            }
        };
        // Every reader leaves the sticky flag raised when it gave up. The
        // partial shape is still returned (the original keeps it); `complete`
        // is the failure signal the callers turn into their own contract.
        let complete = !self.r.has_error();
        Some((shape, complete))
    }

    /// Material | Radius | Unused01[8] | Dimensions(hkVector4) | Unused Float.
    fn read_box_shape(&mut self) -> CollisionShape {
        self.r.skip(4); // Material
        let radius = self.r.f32();
        self.r.skip(8); // Unused 01
        let half_extents = self.hk_vector3();
        self.r.skip(4); // Unused Float
        if self.r.has_error() {
            return CollisionShape::default();
        }
        CollisionShape {
            shape_type: ShapeType::Box,
            half_extents,
            radius,
            ..CollisionShape::default()
        }
    }

    /// Material | Radius.
    fn read_sphere_shape(&mut self) -> CollisionShape {
        self.r.skip(4); // Material
        let radius = self.r.f32();
        if self.r.has_error() {
            return CollisionShape::default();
        }
        CollisionShape {
            shape_type: ShapeType::Sphere,
            radius,
            ..CollisionShape::default()
        }
    }

    /// Material | Radius | Unused01[8] | Point1(hkVector4) | Radius1 |
    /// Point2(hkVector4) | Radius2. The capsule runs between the two points.
    fn read_capsule_shape(&mut self) -> CollisionShape {
        self.r.skip(4); // Material
        let radius = self.r.f32();
        self.r.skip(8); // Unused 01
        let first_point = self.hk_vector3();
        self.r.skip(4); // Radius 1
        let second_point = self.hk_vector3();
        self.r.skip(4); // Radius 2
        if self.r.has_error() {
            return CollisionShape::default();
        }

        let dx = second_point.x - first_point.x;
        let dy = second_point.y - first_point.y;
        let dz = second_point.z - first_point.z;
        CollisionShape {
            shape_type: ShapeType::Capsule,
            center: Vector3 {
                x: (first_point.x + second_point.x) * 0.5,
                y: (first_point.y + second_point.y) * 0.5,
                z: (first_point.z + second_point.z) * 0.5,
            },
            radius,
            height: (dx * dx + dy * dy + dz * dz).sqrt(),
            ..CollisionShape::default()
        }
    }

    /// bhkCylinderShape (nif.xml, 64 B): Material | Radius (convex shell) |
    /// Unused01[8] | Vertex A (hkVector4) | Vertex B (hkVector4) |
    /// Cylinder Radius | Unused02[12]. Vertex A/B are kept in `vertices`, the
    /// cylinder radius in `radius`, and the A-B distance in `height` (same
    /// convention as the capsule). Synthetic-test only (#236).
    fn read_cylinder_shape(&mut self) -> CollisionShape {
        self.r.skip(4); // Material
        self.r.f32(); // Radius (convex shell)
        self.r.skip(8); // Unused 01
        let vertex_a = self.hk_vector3();
        let vertex_b = self.hk_vector3();
        let cylinder_radius = self.r.f32();
        self.r.skip(12); // Unused 02
        if self.r.has_error() {
            return CollisionShape::default();
        }
        let dx = vertex_b.x - vertex_a.x;
        let dy = vertex_b.y - vertex_a.y;
        let dz = vertex_b.z - vertex_a.z;
        CollisionShape {
            shape_type: ShapeType::Cylinder,
            center: Vector3 {
                x: (vertex_a.x + vertex_b.x) * 0.5,
                y: (vertex_a.y + vertex_b.y) * 0.5,
                z: (vertex_a.z + vertex_b.z) * 0.5,
            },
            radius: cylinder_radius,
            height: (dx * dx + dy * dy + dz * dz).sqrt(),
            vertices: vec![vertex_a, vertex_b],
            ..CollisionShape::default()
        }
    }

    /// Material | Radius | two properties (24 bytes) | Num Vertices | Vertices
    /// (hkVector4 each) | Num Normals | Normals (skipped).
    fn read_convex_vertices_shape(&mut self) -> CollisionShape {
        self.r.skip(4); // Material
        let radius = self.r.f32();
        self.r.skip(24); // Vertices + Normals properties

        let num_vertices = self.r.u32();
        if self.r.has_error() {
            return CollisionShape::default();
        }
        if num_vertices > MAX_CONVEX_VERTICES {
            self.r.set_error();
            return CollisionShape::default();
        }
        let mut vertices = Vec::with_capacity(num_vertices as usize);
        for _ in 0..num_vertices {
            vertices.push(self.hk_vector3());
        }
        if self.r.has_error() {
            return CollisionShape::default();
        }

        let num_planes = self.r.u32();
        if self.r.has_error() {
            return CollisionShape::default();
        }
        if num_planes > MAX_CONVEX_VERTICES {
            self.r.set_error();
            return CollisionShape::default();
        }
        // hkVector4: four f32. The w component is kept so the dump is a faithful
        // copy of the block (a shift shows up instead of being masked).
        let mut planes = Vec::with_capacity(num_planes as usize);
        for _ in 0..num_planes {
            planes.push(Vector4 {
                x: self.r.f32(),
                y: self.r.f32(),
                z: self.r.f32(),
                w: self.r.f32(),
            });
        }
        if self.r.has_error() {
            return CollisionShape::default();
        }

        CollisionShape {
            shape_type: ShapeType::ConvexHull,
            radius,
            vertices,
            planes,
            ..CollisionShape::default()
        }
    }

    /// Material | Radius | Unused01[20] | Grow By | Scale | Num Strips Data |
    /// Strips Data refs | Num Filters | Filters. The strip vertices live in
    /// separate `bhkNiTriStripsData` blocks, so only the references are kept.
    fn read_ni_tri_strips_shape(&mut self) -> CollisionShape {
        self.r.skip(4); // Material
        let radius = self.r.f32();
        self.r.skip(20); // Unused 01
        self.r.skip(4); // Grow By
        self.r.skip(16); // Scale

        let num_strips_data = self.r.u32();
        if self.r.has_error() {
            return CollisionShape::default();
        }
        if num_strips_data > MAX_STRIPS_DATA {
            self.r.set_error();
            return CollisionShape::default();
        }
        let mut strips_data_refs = Vec::with_capacity(num_strips_data as usize);
        for _ in 0..num_strips_data {
            strips_data_refs.push(self.r.u32());
        }

        let num_filters = self.r.u32();
        if self.r.has_error() {
            return CollisionShape::default();
        }
        if num_filters > MAX_SHAPE_FILTERS {
            self.r.set_error();
            return CollisionShape::default();
        }
        self.r.skip((num_filters as usize).saturating_mul(4));
        if self.r.has_error() {
            return CollisionShape::default();
        }

        CollisionShape {
            shape_type: ShapeType::TriMesh,
            radius,
            strips_data_refs,
            ..CollisionShape::default()
        }
    }

    /// Num Sub Shapes | Sub Shapes refs | Material | two properties | Num
    /// Filters | Filters. The material follows the sub-shape array here, which
    /// is what distinguishes the list shape from every other one.
    fn read_list_shape(&mut self) -> CollisionShape {
        // Built incrementally: the original's reader sets `type` and pushes the
        // sub-shape references before it can fail on the filter count, so a
        // partial list shape still reaches the caller (v750 corpus: the legacy
        // 168-byte bodies end in a list whose filter count is garbage).
        let mut shape = CollisionShape {
            shape_type: ShapeType::List,
            ..CollisionShape::default()
        };
        let num_sub_shapes = self.r.u32();
        if self.r.has_error() {
            return shape;
        }
        if num_sub_shapes > MAX_LIST_SUB_SHAPES {
            self.r.set_error();
            return shape;
        }
        shape.sub_shape_refs.reserve(num_sub_shapes as usize);
        for _ in 0..num_sub_shapes {
            shape.sub_shape_refs.push(self.r.u32());
        }
        if self.r.has_error() {
            return shape;
        }

        self.r.skip(4); // Material
        self.r.skip(12); // Child Shape Property
        self.r.skip(12); // Child Filter Property

        let num_filters = self.r.u32();
        if self.r.has_error() {
            return shape;
        }
        if num_filters > MAX_SHAPE_FILTERS {
            self.r.set_error();
            return shape;
        }
        self.r.skip((num_filters as usize).saturating_mul(4));
        shape
    }

    /// Shape ref | Unused01[12] | Scale | MOPP code { size | offset[16] |
    /// data }.
    ///
    /// The shape reference is read unconditionally, even on versions where the
    /// walker treats it as a per-block prefix — the original reader does the
    /// same, and the oracle is what would notice if that ever disagreed with a
    /// shipped file.
    fn read_mopp_bv_tree_shape(&mut self) -> CollisionShape {
        // Built incrementally like the list shape: the type and the wrapped
        // shape reference are kept even when the MOPP block cannot be read
        // (legacy bodies leave a garbage size here), which is what the original
        // leaves in its caller's struct.
        // Only the type survives a failed read: the original reads each field
        // into a local and writes it to the caller's struct after its checks, so
        // a garbage MOPP size never reaches the caller (and must not reach the
        // C ABI, which would copy that many bytes from the record).
        let mut shape = CollisionShape {
            shape_type: ShapeType::MoppBvTree,
            ..CollisionShape::default()
        };
        // Below 10.1.0.0 the wrapped shape reference is the per-block prefix
        // word, which `locate` has already stepped past, and the MOPP code has
        // no Offset field yet (v779 corpus: ungrltraphingedoor's prefix is 3 and
        // its code size sits four bytes earlier than the modern reader looks).
        let modern = self.header.version >= 0x0A01_0000;
        let child_shape_ref = if modern {
            self.r.u32()
        } else {
            let body = self.r.pos();
            self.r.set_pos(body.saturating_sub(4));
            let child = self.r.u32();
            self.r.set_pos(body);
            child
        };
        self.r.skip(12); // Unused 01
        self.r.f32(); // Scale
        let mopp_data_size = self.r.u32();
        if modern {
            self.r.skip(16); // Offset (hkVector4)
        }
        if self.r.has_error() {
            return shape;
        }
        if mopp_data_size > MAX_MOPP_DATA_SIZE {
            self.r.set_error();
            return shape;
        }

        let mut mopp_data = vec![0u8; mopp_data_size as usize];
        if mopp_data_size > 0 && !self.r.read_bytes(&mut mopp_data) {
            return shape;
        }
        shape.child_shape_ref = child_shape_ref;
        shape.mopp_data_size = mopp_data_size;
        shape.mopp_data = mopp_data;
        shape
    }

    /// `bhkMeshShape` (10.0.1.0 only): Unknown 01 (2 u32) | Radius | Unknown 02
    /// (2 u32) | Scale (hkVector4) | Num Shape Properties | properties (12 B
    /// each) | Unknown 03 (3 u32) | Num Strips Data | strips refs.
    ///
    /// The strip vertices live in separate `NiTriStripsData` blocks, so this
    /// shape carries no vertices or triangles of its own — the same split as
    /// `bhkNiTriStripsShape`. The old reader used a later documented layout
    /// (material / sub shapes / vertices / triangles) and read garbage from the
    /// only shipped block (nif.xml:3179, v771 §3.4).
    fn read_mesh_shape(&mut self) -> CollisionShape {
        // nif.xml declares this layout for 10.0.1.0 only and no later header
        // has a `bhkMeshShape` block (later games use
        // `bhkNiTriStripsShape` / `bhkPackedNiTriStripsShape`). The old reader
        // also accepted the later documented layout; keeping that here would
        // silently misread a modern file that still names this type, so fail
        // the read the same way an unsupported shape does. The boundary is the
        // same 10.1.0.0 gate `read_mopp_bv_tree_shape` uses.
        if self.header.version >= 0x0A01_0000 {
            self.r.set_error();
            return CollisionShape::default();
        }
        let mut shape = CollisionShape {
            shape_type: ShapeType::TriMesh,
            ..CollisionShape::default()
        };
        self.r.skip(8); // Unknown 01 (2 u32)
        shape.radius = self.r.f32();
        self.r.skip(8); // Unknown 02 (2 u32)
        self.r.skip(16); // Scale (hkVector4)

        let num_shape_properties = self.r.u32();
        if self.r.has_error() {
            return shape;
        }
        if num_shape_properties > MAX_LIST_SUB_SHAPES {
            self.r.set_error();
            return shape;
        }
        self.r.skip((num_shape_properties as usize).saturating_mul(12));

        self.r.skip(12); // Unknown 03 (3 u32)
        let num_strips_data = self.r.u32();
        if self.r.has_error() {
            return shape;
        }
        if num_strips_data > MAX_STRIPS_DATA {
            self.r.set_error();
            return shape;
        }
        shape.strips_data_refs.reserve(num_strips_data as usize);
        for _ in 0..num_strips_data {
            shape.strips_data_refs.push(self.r.u32());
        }
        shape
    }

    /// bhkTransformShape: Shape | Material | Radius | Unused 01[8] |
    /// Transform(Matrix44).
    ///
    /// Meshes from the 10.0.1.x and 10.1.0.x lines treat each block's first
    /// word as a prefix that `locate` already stepped over; for this type that
    /// word is the Shape reference, so it is read back from just before the
    /// body (the same rule `bhkMoppBvTreeShape` follows). 20.0.0.x has no
    /// prefix and the reference is the first body word.
    ///
    /// nif.xml drops HavokMaterial's `Unknown Int` after 10.0.1.2, but the
    /// walker prefixes every block through 10.1.0.106 and the corpus needs the
    /// extra word on `bhkRigidBody` there too, so the whole prefix family keeps
    /// the 8-byte material and the body measures 88 bytes: oar01 (10.0.1.0) is
    /// 88, trigzone02 (10.2.0.0) and artrapspikepit01 (20.0.0.4) are 84.
    fn read_transform_shape(&mut self) -> CollisionShape {
        let prefix =
            block_body_prefix(self.header.version, self.walk.block_prefix, "bhkTransformShape");
        let child_shape_ref = if prefix == 0 {
            self.r.u32()
        } else {
            let body = self.r.pos();
            self.r.set_pos(body.saturating_sub(prefix as usize));
            let child = self.r.u32();
            self.r.set_pos(body);
            child
        };
        let material_size = if prefix > 0 { 8 } else { 4 };
        self.r.skip(material_size); // HavokMaterial
        let radius = self.r.f32();
        self.r.skip(8); // Unused 01
        self.r.skip(64); // Transform: Matrix44 has no field in the C schema
        if self.r.has_error() {
            return CollisionShape::default();
        }
        CollisionShape {
            shape_type: ShapeType::Transform,
            radius,
            child_shape_ref,
            ..CollisionShape::default()
        }
    }

    /// bhkMultiSphereShape: Material | Shape Property(12) | Num Spheres |
    /// Spheres (NiBound: center(12) + radius(4) each).
    ///
    /// The C schema has one radius and one vertex array, so the sphere centers
    /// are exposed through `vertices` and the largest bound radius through
    /// `radius`. nif.xml caps the count at 8; a larger count is treated as a
    /// corrupt read instead of driving a huge loop.
    fn read_multi_sphere_shape(&mut self) -> CollisionShape {
        self.r.skip(4); // Material
        self.r.skip(12); // Shape Property (bhkWorldObjCInfoProperty)
        let num_spheres = self.r.u32();
        if self.r.has_error() {
            return CollisionShape::default();
        }
        if num_spheres == 0 || num_spheres > MAX_MULTI_SPHERES {
            self.r.set_error();
            return CollisionShape::default();
        }
        let mut vertices = Vec::with_capacity(num_spheres as usize);
        let mut radius = 0.0f32;
        for _ in 0..num_spheres {
            vertices.push(self.vector3());
            let bound_radius = self.r.f32();
            if bound_radius > radius {
                radius = bound_radius;
            }
        }
        if self.r.has_error() {
            return CollisionShape::default();
        }
        CollisionShape {
            shape_type: ShapeType::MultiSphere,
            radius,
            vertices,
            ..CollisionShape::default()
        }
    }

    // -----------------------------------------------------------------
    // Animation: NiControllerManager and its controller sequences
    //
    // These three readers are the Phase 30 animation path: the manager seeks
    // to the first `NiControllerManager`, resolves every sequence reference it
    // declares, and each sequence in turn resolves its `NiTextKeyExtraData`
    // block. The layout comments mirror `nif_parser.cpp` field for field —
    // including that the original reads a sequence's text keys through
    // `readStringRef` placeholders rather than the real strings, which the
    // differential oracle compares byte for byte.
    // -----------------------------------------------------------------

    /// The first `NiControllerManager` of the file, with every sequence it
    /// references resolved — a sequence that cannot be read is skipped and
    /// counted, which is what the original does (it logs and continues).
    pub(crate) fn parse_controller_manager(&mut self) -> Option<ControllerManager> {
        self.seek_to_block_of_type("NiControllerManager")?;

        // NiTimeController: Next Controller | Flags | Frequency | Phase |
        // Start Time | Stop Time | Target. The original keeps these in
        // locals for its log line only; the struct fields they feed are
        // assigned afterwards.
        self.r.u32(); // Next Controller
        self.r.u16(); // Flags
        self.r.f32(); // Frequency
        self.r.f32(); // Phase
        self.r.f32(); // Start Time
        self.r.f32(); // Stop Time
        self.r.u32(); // Target
        self.r.u8(); // Cumulative

        let controller_sequence_count = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        if controller_sequence_count > MAX_CONTROLLER_SEQUENCES {
            // The original logs and returns false without raising the sticky
            // flag, so the limit must not raise it either: the caller may go
            // on to read other blocks with this reader.
            return None;
        }

        let mut sequence_refs = Vec::with_capacity(controller_sequence_count as usize);
        for _ in 0..controller_sequence_count {
            sequence_refs.push(self.r.u32());
        }
        let object_palette_index = self.r.u32();
        if self.r.has_error() {
            return None;
        }

        // lastTime has no counterpart in this block; the original keeps it at
        // zero so consumers never read a stale clock.
        let mut sequences = Vec::with_capacity(sequence_refs.len());
        for reference in sequence_refs {
            if let Some(sequence) = self.parse_controller_sequence_at(reference) {
                sequences.push(sequence);
            }
        }

        Some(ControllerManager {
            // The block carries no name field; the original never writes the
            // struct's `name` either, so it stays at its default.
            name: String::new(),
            controller_sequence_count,
            sequences,
            object_palette_index,
            last_time: 0.0,
        })
    }

    /// The `NiStringPalette` block at a known block index: the name blob its
    /// controlled blocks index into, plus the `Length` word behind it.
    ///
    /// The original skips the block outright (orig_src/nif_parser.cpp:
    /// 1654-1656) and never stores it, so reading it is a port-side addition;
    /// the layout it reads is the file's and is checked against retail data —
    /// `demdooranim01.nif` carries one palette of 67 bytes holding
    /// `DEMdoorAnim01Door`, `NiTransformController` and
    /// `DEMdoorAnim01Door NonAccum` NUL-separated, with `Length` repeating 67.
    /// A block index of another type reads as no palette rather than as
    /// somebody else's bytes.
    pub(crate) fn parse_string_palette_at(&mut self, index: u32) -> Option<StringPalette> {
        if self.nodes.get(index as usize)?.block_type_name != "NiStringPalette" {
            return None;
        }
        let offset = self.locate(index)?;
        self.r.set_pos(offset);

        let palette_len = self.r.u32();
        if self.r.has_error() || palette_len > MAX_PALETTE_BYTES {
            return None;
        }
        let mut palette = vec![0u8; palette_len as usize];
        if !self.r.read_bytes(&mut palette) {
            return None;
        }
        let declared_length = self.r.u32();
        if self.r.has_error() {
            return None;
        }

        Some(StringPalette {
            palette,
            declared_length,
        })
    }

    /// The first `NiControllerSequence` of the file.
    pub(crate) fn parse_controller_sequence(&mut self) -> Option<ControllerSequence> {
        let index = self.seek_to_block_of_type("NiControllerSequence")?;
        self.parse_controller_sequence_at(index)
    }

    /// The sequence at a known block: its name, the controlled block array,
    /// the timing fields, and its text keys.
    ///
    /// Reading the text keys moves the cursor into another block, so the
    /// sequence position is saved and restored around that call — and only
    /// the position: the original saves no error flag, so a text-key read
    /// that ran past the end of the file leaves the sticky failure in place
    /// for the caller, exactly as here.
    pub(crate) fn parse_controller_sequence_at(
        &mut self,
        index: u32,
    ) -> Option<ControllerSequence> {
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        let version = self.header.version;

        // The nine legacy .kf files v1027 measured are 10.2.0.0 and
        // 10.1.0.106. The older NiSequence layout (< 10.1.0.106) is not part
        // of that set and is left unread rather than guessed from other
        // versions' defaults.
        if version < VERSION_10_1_0_106 {
            return None;
        }

        // NiControllerSequence layout:
        //   Name:SizedString | Num Controlled Blocks | Array Grow By |
        //   ControlledBlocks[N] | Weight | Text Keys | Cycle Type | Frequency |
        //   [Phase, 10.1.0.106..=10.4.0.1] | Start Time | Stop Time |
        //   [Play Backwards, 10.1.0.106 only] | Manager | Accum Root Name |
        //   [String Palette, 10.1.0.113..=20.1.0.0].
        let name = self.r.string().ok()?;
        let num_controlled_blocks = self.r.u32();
        self.r.skip(4); // Array Grow By
        if self.r.has_error() {
            return None;
        }
        if num_controlled_blocks > MAX_CONTROLLED_BLOCKS {
            // As above: the original returns false without raising the flag.
            return None;
        }

        let mut controlled_blocks = Vec::with_capacity(num_controlled_blocks as usize);
        for _ in 0..num_controlled_blocks {
            let interpolator_index = self.r.u32();
            let controller_index = self.r.u32();
            if version <= VERSION_10_1_0_110 {
                self.r.u32(); // Blend Interpolator
                self.r.u16(); // Blend Index
            }
            let priority = self.r.u8();
            let (string_palette_index, offsets) = if version <= VERSION_10_1_0_113 {
                // 10.1.0.106 and 10.1.0.x store five literal SizedStrings here.
                // They are consumed to stay aligned; the offset fields do not
                // exist in that layout and carry the no-offset sentinel.
                for _ in 0..5 {
                    self.r.string().ok()?;
                }
                (0xFFFF_FFFF, [0xFFFF_FFFF; 5])
            } else if version <= VERSION_20_1_0_0 {
                let palette = self.r.u32();
                let offsets = [
                    self.r.u32(),
                    self.r.u32(),
                    self.r.u32(),
                    self.r.u32(),
                    self.r.u32(),
                ];
                (palette, offsets)
            } else {
                // 20.1.0.1+ stores the five strings again; not in the shipped
                // .kf corpus, mirrored from walk.rs.
                for _ in 0..5 {
                    self.r.string().ok()?;
                }
                (0xFFFF_FFFF, [0xFFFF_FFFF; 5])
            };
            let mut block = KeyframeController {
                interpolator_index,
                controller_index,
                priority,
                string_palette_index,
                node_name_offset: offsets[0],
                property_type_offset: offsets[1],
                controller_type_offset: offsets[2],
                controller_id_offset: offsets[3],
                interpolator_id_offset: offsets[4],
                ..KeyframeController::default()
            };
            // AnimationPlayer consumes keyframeDataIndex as an index into the
            // keyframe data array, which resolveControllerReferences() fills
            // in — the original assigns both here and never touches `clip`.
            block.keyframe_data_index = block.controller_index;
            block.resolved_bone_index = -1;
            controlled_blocks.push(block);
        }

        self.r.skip(4); // Weight
        let text_key_block = self.r.u32();
        let cycle_type = self.r.u32();
        let frequency = self.r.f32();
        let phase = if (VERSION_10_1_0_106..=VERSION_10_4_0_1).contains(&version) {
            self.r.f32()
        } else {
            0.0
        };
        let start_time = self.r.f32();
        let stop_time = self.r.f32();
        if version == VERSION_10_1_0_106 {
            self.r.u8(); // Play Backwards
        }
        let controller_manager_index = self.r.u32();
        let target_name = self.r.string().ok()?;
        if (VERSION_10_1_0_113..=VERSION_20_1_0_0).contains(&version) {
            self.r.u32(); // String Palette
        }
        if self.r.has_error() {
            return None;
        }

        // Text Keys is a reference to a NiTextKeyExtraData block, not inline
        // data. Reading it moves the cursor, so the sequence position is
        // restored afterwards.
        let mut text_keys = Vec::new();
        if text_key_block != 0xFFFF_FFFF && text_key_block != 0 {
            if let Some(text_key_offset) = self.locate(text_key_block) {
                let saved_position = self.r.pos();
                self.r.set_pos(text_key_offset);
                self.parse_text_keys(&mut text_keys);
                self.r.set_pos(saved_position);
            }
        }

        Some(ControllerSequence {
            name,
            controller_manager_index,
            target_name,
            duration: stop_time - start_time,
            frequency,
            phase,
            start_time,
            stop_time,
            is_loop: cycle_type == 0,
            controlled_blocks,
            text_keys,
            text_key_block,
        })
    }

    /// `NiTextKeyExtraData` at the current cursor: the name read as a bare
    /// u32 (the original's `readStringRef`, not the SizedString the walker
    /// skips), then `Num Keys` and the keys themselves — a time and another
    /// `readStringRef` placeholder per key.
    ///
    /// The count is bounded by the bytes that remain — the original resizes a
    /// vector straight from the file's count, which a corrupt block turns into
    /// a multi-gigabyte allocation, so a count past the end of the buffer fails
    /// the read instead. On any file the walker measured, the keys fit in the
    /// block and the bound never fires. The original always reports success,
    /// so this returns nothing and leaves the keys it read.
    fn parse_text_keys(&mut self, text_keys: &mut Vec<TextKey>) {
        self.r.u32(); // Name, as a string reference
        let num_keys = self.r.u32();
        if self.r.has_error() {
            return;
        }
        let remaining = self.r.len().saturating_sub(self.r.pos()) / 8;
        if num_keys as usize > remaining {
            self.r.set_error();
            return;
        }
        text_keys.clear();
        text_keys.reserve(num_keys as usize);
        for _ in 0..num_keys {
            let time = self.r.f32();
            let value = self.r.string_ref().unwrap_or_default();
            text_keys.push(TextKey { time, value });
        }
    }

    /// The stored `NiTextKeyExtraData` strings at block `index` (S2):
    /// `Name` and every key's value are SizedStrings on disk. The sequence
    /// reader above keeps the original's `readStringRef` placeholder quirk
    /// (`string_<n>`) because the differential oracle pins it; S2's
    /// TESAnimGroup note compiler needs the actual text, so this reads the
    /// block a second time without touching `text_keys`.
    pub(crate) fn parse_text_keys_sized_at(&mut self, index: u32) -> Option<Vec<TextKey>> {
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        self.r.clear_error();
        self.r.string().ok()?; // Name
        let num_keys = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        let remaining = self.r.len().saturating_sub(self.r.pos()) / 8;
        if num_keys as usize > remaining {
            return None;
        }
        let mut text_keys = Vec::with_capacity(num_keys as usize);
        for _ in 0..num_keys {
            let time = self.r.f32();
            let value = self.r.string().ok()?;
            text_keys.push(TextKey { time, value });
        }
        Some(text_keys)
    }

    /// The first keyframe data block of the file.
    ///
    /// Oblivion's .kf streams carry this body under the name
    /// `NiTransformData` and the .nif streams under `NiKeyframeData` — the
    /// walker dispatches both names to the same layout, so this returns
    /// whichever of the two appears first in file order.
    pub(crate) fn parse_keyframe_data(&mut self) -> Option<KeyframeData> {
        let mut candidates = self.find_blocks_of_type("NiKeyframeData");
        candidates.extend(self.find_blocks_of_type("NiTransformData"));
        let index = *candidates.iter().min()?;
        self.parse_keyframe_data_at(index)
    }

    /// An interpolator block at `index` for the KF animation path (U1).
    ///
    /// Only the interpolator types the 20.0.0.4 `.kf` streams in U1 carry are
    /// decoded, with the same layouts the walker measures:
    /// `NiTransformInterpolator`, `NiFloatInterpolator` and
    /// `NiBSplineCompTransformInterpolator`. The compact spline evaluation
    /// formula is still not decoded (v1011/v1019); its `Transform` field is
    /// returned as stored.
    pub(crate) fn parse_interpolator_at(&mut self, index: u32) -> Option<Interpolator> {
        let type_name = self.block_type_name(index);
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        self.r.clear_error();
        match type_name.as_str() {
            "NiTransformInterpolator" => {
                let translation = self.vector3();
                let rotation = self.quaternion();
                let scale = self.r.f32();
                if self.header.version <= 0x0A01_006D {
                    self.r.skip(3); // TRS Valid
                }
                let data_index = self.r.u32();
                if self.r.has_error() {
                    return None;
                }
                Some(Interpolator::Transform(TransformInterpolator {
                    translation,
                    rotation,
                    scale,
                    data_index,
                }))
            }
            "NiFloatInterpolator" => {
                let value = self.r.f32();
                let data_index = self.r.u32();
                if self.r.has_error() {
                    return None;
                }
                Some(Interpolator::Float(FloatInterpolator {
                    value,
                    data_index,
                }))
            }
            "NiBSplineCompTransformInterpolator" => {
                let start_time = self.r.f32();
                let stop_time = self.r.f32();
                let spline_data = self.r.u32();
                let basis_data = self.r.u32();
                let translation = self.vector3();
                let rotation = self.quaternion();
                let scale = self.r.f32();
                let handles = [self.r.u32(), self.r.u32(), self.r.u32()];
                let mut offsets = [0.0f32; 6];
                for value in offsets.iter_mut() {
                    *value = self.r.f32();
                }
                if self.r.has_error() {
                    return None;
                }
                Some(Interpolator::BSplineCompTransform(
                    BSplineCompTransformInterpolator {
                        start_time,
                        stop_time,
                        translation,
                        rotation,
                        scale,
                        spline_data,
                        basis_data,
                        handles,
                        offsets,
                    },
                ))
            }
            _ => None,
        }
    }

    /// Reads `NiBSplineBasisData` at `index` (Num Control Points).
    pub(crate) fn parse_bspline_basis_at(&mut self, index: u32) -> Option<u32> {
        if self.block_type_name(index) != "NiBSplineBasisData" {
            return None;
        }
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        self.r.clear_error();
        let nctrl = self.r.u32();
        if self.r.has_error() || nctrl == 0 || nctrl > 1 << 20 {
            return None;
        }
        Some(nctrl)
    }

    /// Reads `NiBSplineData` at `index`: the float control points and the
    /// compact i16 control points the compact interpolators dequantize.
    pub(crate) fn parse_bspline_data_at(&mut self, index: u32) -> Option<(Vec<f32>, Vec<i16>)> {
        if self.block_type_name(index) != "NiBSplineData" {
            return None;
        }
        let offset = self.locate(index)?;
        self.r.set_pos(offset);
        self.r.clear_error();
        const MAX_POINTS: usize = 1 << 20;
        let float_count = self.r.u32() as usize;
        if self.r.has_error() || float_count > MAX_POINTS {
            return None;
        }
        let mut floats = Vec::with_capacity(float_count);
        for _ in 0..float_count {
            floats.push(self.r.f32());
        }
        let compact_count = self.r.u32() as usize;
        if self.r.has_error() || compact_count > MAX_POINTS {
            return None;
        }
        let mut compact = Vec::with_capacity(compact_count);
        for _ in 0..compact_count {
            compact.push(self.r.u16() as i16);
        }
        if self.r.has_error() {
            return None;
        }
        Some((floats, compact))
    }

    /// Samples a `NiBSplineCompTransformInterpolator` over its own
    /// `[start_time, stop_time]` at 30 Hz (clamped to 2..=240 keys). The
    /// compact curves are decoded per the NIF layout: the `offsets` pair is
    /// `bias, multiplier` and a short decodes to `bias + raw / 32767 *
    /// multiplier`; the control curve is an open uniform cubic B-spline
    /// evaluated with De Boor. This is the external-tool convention, not a
    /// claim that the original binary's evaluation body was RE'd (v1019 §5).
    pub(crate) fn sample_bspline_comp_transform_keys(
        &mut self,
        index: u32,
    ) -> Option<Vec<BSplineCompTransformSample>> {
        let interp = match self.parse_interpolator_at(index)? {
            Interpolator::BSplineCompTransform(interp) => interp,
            _ => return None,
        };
        let nctrl = self.parse_bspline_basis_at(interp.basis_data)? as usize;
        let (_, compact) = self.parse_bspline_data_at(interp.spline_data)?;
        let duration = interp.stop_time - interp.start_time;
        let npoints = if duration.is_finite() && duration > 1e-6 {
            ((duration * 30.0).ceil() as usize).clamp(2, 240)
        } else {
            1
        };
        let usable = |v: f32| v.is_finite() && v != f32::MIN;
        let mut out = Vec::with_capacity(npoints);
        for i in 0..npoints {
            let time = if npoints == 1 {
                interp.start_time
            } else {
                interp.start_time + duration * (i as f32 / (npoints - 1) as f32)
            };
            let mut sample = BSplineCompTransformSample {
                time,
                translation: [0.0; 3],
                rotation: [0.0, 0.0, 0.0, 1.0],
                scale: 1.0,
                valid_mask: 0,
            };
            let ratio = if duration.is_finite() && duration > 1e-6 {
                ((time - interp.start_time) / duration).clamp(0.0, 1.0)
            } else {
                0.0
            };
            // Translation channel.
            if interp.handles[0] != 0xFFFF {
                if let Some(vals) = eval_comp_channel(
                    &compact, interp.handles[0], nctrl, 3, interp.offsets[0],
                    interp.offsets[1], ratio,
                ) {
                    sample.translation = [vals[0], vals[1], vals[2]];
                    sample.valid_mask |= 1;
                }
            } else if usable(interp.translation.x)
                && usable(interp.translation.y)
                && usable(interp.translation.z)
            {
                sample.translation = [
                    interp.translation.x,
                    interp.translation.y,
                    interp.translation.z,
                ];
                sample.valid_mask |= 1;
            }
            // Rotation channel: the compact curve stores w, x, y, z.
            if interp.handles[1] != 0xFFFF {
                if let Some(vals) = eval_comp_channel(
                    &compact, interp.handles[1], nctrl, 4, interp.offsets[2],
                    interp.offsets[3], ratio,
                ) {
                    let len = (vals[0] * vals[0] + vals[1] * vals[1]
                        + vals[2] * vals[2]
                        + vals[3] * vals[3])
                        .sqrt();
                    let (w, x, y, z) = if len > 1e-8 {
                        (vals[0] / len, vals[1] / len, vals[2] / len, vals[3] / len)
                    } else {
                        (1.0, 0.0, 0.0, 0.0)
                    };
                    sample.rotation = [x, y, z, w];
                    sample.valid_mask |= 2;
                }
            } else if usable(interp.rotation.x)
                && usable(interp.rotation.y)
                && usable(interp.rotation.z)
                && usable(interp.rotation.w)
            {
                sample.rotation = [
                    interp.rotation.x,
                    interp.rotation.y,
                    interp.rotation.z,
                    interp.rotation.w,
                ];
                sample.valid_mask |= 2;
            }
            // Scale channel.
            if interp.handles[2] != 0xFFFF {
                if let Some(vals) = eval_comp_channel(
                    &compact, interp.handles[2], nctrl, 1, interp.offsets[4],
                    interp.offsets[5], ratio,
                ) {
                    sample.scale = vals[0];
                    sample.valid_mask |= 4;
                }
            } else if usable(interp.scale) {
                sample.scale = interp.scale;
                sample.valid_mask |= 4;
            } else {
                sample.scale = 1.0;
                sample.valid_mask |= 4;
            }
            out.push(sample);
        }
        Some(out)
    }

    /// One quaternion (4 little-endian floats). The stream stores the
    /// `Quaternion` fields in declaration order w, x, y, z (nif.xml), so map
    /// them back into `Vector4` x/y/z/w.
    fn quaternion(&mut self) -> Vector4 {
        let w = self.r.f32();
        let x = self.r.f32();
        let y = self.r.f32();
        let z = self.r.f32();
        Vector4 { x, y, z, w }
    }

    /// The first `NiFloatData` block of the file.
    ///
    /// The walker dispatches this type to `skip_key_group("float")`, and the
    /// v350 ruling (RE task #122) confirms the engine's `Load` (0x6E3690)
    /// starts the same way: a u32 count that ends the read when zero, then
    /// the interpolation word and the interleaved time+value keys.
    pub(crate) fn parse_float_data(&mut self) -> Option<FloatKeyGroup> {
        self.seek_to_block_of_type("NiFloatData")?;
        self.read_float_key_group()
    }

    /// The first `NiPosData` block of the file — the walker sends it to
    /// `skip_key_group("Vector3")`, and v350 confirms the same `Load` head
    /// (0x6D9F90: u32 count, no extra gate).
    pub(crate) fn parse_pos_data(&mut self) -> Option<Vector3KeyGroup> {
        self.seek_to_block_of_type("NiPosData")?;
        self.read_vector3_key_group()
    }

    /// The first `NiBoolInterpolator` block: `Value` (bool byte) | `Data` ref.
    pub(crate) fn parse_bool_interpolator(&mut self) -> Option<BoolInterpolator> {
        self.seek_to_block_of_type("NiBoolInterpolator")?;
        let value = self.r.u8();
        let data_index = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        Some(BoolInterpolator { value, data_index })
    }

    /// The first `NiBoolData` block: one byte KeyGroup. The walker measures
    /// the same head plus a 5-byte key (time + bool byte), with interpolation
    /// 2 appending two byte tangents and 3 the 12-byte TBC triple.
    pub(crate) fn parse_bool_data(&mut self) -> Option<BoolKeyGroup> {
        self.seek_to_block_of_type("NiBoolData")?;
        let (num_keys, interpolation) = self.read_key_group_head()?;
        let stride = 5 + usize::from(interpolation == 2) * 2 + usize::from(interpolation == 3) * 12;
        if !self.keys_fit(num_keys, stride) {
            return None;
        }
        let mut keys = Vec::with_capacity(num_keys as usize);
        for _ in 0..num_keys {
            let time = self.r.f32();
            let value = self.r.u8();
            if interpolation == 2 {
                self.r.skip(2); // forward/backward byte tangents
            }
            if interpolation == 3 {
                self.r.skip(12); // TBC triple
            }
            keys.push(BoolKey { time, value });
        }
        if self.r.has_error() {
            return None;
        }
        Some(BoolKeyGroup {
            interpolation,
            keys,
        })
    }

    /// The first `NiPoint3Interpolator` block: `Value` vec3 | `Data` ref.
    pub(crate) fn parse_point3_interpolator(&mut self) -> Option<Point3Interpolator> {
        self.seek_to_block_of_type("NiPoint3Interpolator")?;
        let value = self.vector3();
        let data_index = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        Some(Point3Interpolator { value, data_index })
    }

    /// The first `NiBSplineTransformInterpolator` block: the four
    /// `NiBSplineInterpolator` fields, the NiQuatTransform pose, and the
    /// translation / rotation / scale handles (60 bytes total).
    pub(crate) fn parse_spline_transform_interpolator(
        &mut self,
    ) -> Option<BSplineTransformInterpolator> {
        self.seek_to_block_of_type("NiBSplineTransformInterpolator")?;
        let start_time = self.r.f32();
        let stop_time = self.r.f32();
        let spline_data_index = self.r.u32();
        let basis_data_index = self.r.u32();
        let translation = self.vector3();
        let rotation = Vector4 {
            x: self.r.f32(),
            y: self.r.f32(),
            z: self.r.f32(),
            w: self.r.f32(),
        };
        let scale = self.r.f32();
        let translation_handle = self.r.u32();
        let rotation_handle = self.r.u32();
        let scale_handle = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        Some(BSplineTransformInterpolator {
            start_time,
            stop_time,
            spline_data_index,
            basis_data_index,
            translation,
            rotation,
            scale,
            translation_handle,
            rotation_handle,
            scale_handle,
        })
    }

    /// The first `NiBSplineCompFloatInterpolator` block: the four
    /// `NiBSplineInterpolator` fields, the float value/handle, and the compact
    /// offset / half-range pair (32 bytes total). This is layout only; the
    /// compact-to-float curve evaluation is not part of the decoder.
    pub(crate) fn parse_spline_comp_float_interpolator(
        &mut self,
    ) -> Option<BSplineCompFloatInterpolator> {
        self.seek_to_block_of_type("NiBSplineCompFloatInterpolator")?;
        let start_time = self.r.f32();
        let stop_time = self.r.f32();
        let spline_data_index = self.r.u32();
        let basis_data_index = self.r.u32();
        let value = self.r.f32();
        let handle = self.r.u32();
        let float_offset = self.r.f32();
        let float_half_range = self.r.f32();
        if self.r.has_error() {
            return None;
        }
        Some(BSplineCompFloatInterpolator {
            start_time,
            stop_time,
            spline_data_index,
            basis_data_index,
            value,
            handle,
            float_offset,
            float_half_range,
        })
    }

    /// The keyframe data block at `index`, field for field against the
    /// walker's `skip_keyframe_data` — the same measurement that puts every
    /// later block at its offset, so a reader that consumed a different
    /// number of bytes would desynchronise from the file it just walked.
    ///
    /// The retail .kf streams sampled from `Oblivion - Meshes.bsa` keep each
    /// key's value next to its time (the walker's sizes were verified against
    /// them), which is what this reads; the values the engine patches into
    /// its key arrays after `Load` returns are its own bookkeeping, not a
    /// second stream.
    pub(crate) fn parse_keyframe_data_at(&mut self, index: u32) -> Option<KeyframeData> {
        let offset = self.locate(index)?;
        self.r.set_pos(offset);

        // NiKeyframeData layout (version 20.0.0.4): Num Rotation Keys |
        // Rotation Type (only with keys) | QuatKeys — none for rotation
        // type 4 — | [Order, rotation type 4 at or below 10.1.0.0 only] |
        // 3× float Euler channels (rotation type 4) | Translations | Scales.
        let rotation_key_count = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        let mut rotation_type = 0;
        if rotation_key_count != 0 {
            rotation_type = self.r.u32();
            if self.r.has_error() {
                return None;
            }
        }

        // Rotation type 4 stores no quaternions at all; the three Euler
        // channels read below carry the rotation instead.
        let rotation_keys = if rotation_type == 4 {
            Vec::new()
        } else {
            self.read_quaternion_keys(rotation_key_count, rotation_type)?
        };

        let mut rotation_order = 0;
        let mut xyz_rotations = [
            FloatKeyGroup::default(),
            FloatKeyGroup::default(),
            FloatKeyGroup::default(),
        ];
        if rotation_type == 4 {
            if self.header.version <= 0x0A01_0000 {
                rotation_order = self.r.u32();
                if self.r.has_error() {
                    return None;
                }
            }
            for channel in xyz_rotations.iter_mut() {
                *channel = self.read_float_key_group()?;
            }
        }
        let translations = self.read_vector3_key_group()?;
        let scales = self.read_float_key_group()?;
        if self.r.has_error() {
            return None;
        }

        Some(KeyframeData {
            rotation_type,
            rotation_keys,
            rotation_order,
            xyz_rotations,
            translations,
            scales,
        })
    }

    /// A KeyGroup opening — `skip_key_group`'s counterpart: Num Keys, then
    /// the Interpolation only when the group has keys (a zero-length group
    /// leaves it unread, which is the empty array that follows in the file).
    /// The keys themselves are the caller's, with their own stride guard.
    fn read_key_group_head(&mut self) -> Option<(u32, u32)> {
        let num_keys = self.r.u32();
        if self.r.has_error() {
            return None;
        }
        let mut interpolation = 0;
        if num_keys != 0 {
            interpolation = self.r.u32();
            if self.r.has_error() {
                return None;
            }
        }
        Some((num_keys, interpolation))
    }

    /// The `parse_text_keys` bound applied to a key array: a count whose
    /// stride does not fit the bytes that remain fails the read rather than
    /// resizing a vector straight from the file. On any file the walker
    /// measured the keys fit and the guard never fires.
    fn keys_fit(&mut self, count: u32, stride: usize) -> bool {
        let remaining = self.r.len().saturating_sub(self.r.pos());
        if (count as usize).saturating_mul(stride) > remaining {
            self.r.set_error();
            return false;
        }
        true
    }

    /// `skip_quat_keys`: Time | Quaternion Value, plus the 12-byte TBC triple
    /// rotation type 3 appends. Rotation type 4 reads no quaternions at all —
    /// the caller stops before this is reached.
    fn read_quaternion_keys(
        &mut self,
        count: u32,
        rotation_type: u32,
    ) -> Option<Vec<QuaternionKey>> {
        let stride = 20 + usize::from(rotation_type == 3) * 12;
        if !self.keys_fit(count, stride) {
            return None;
        }
        let mut keys = Vec::with_capacity(count as usize);
        for _ in 0..count {
            let time = self.r.f32();
            // Quaternion stream field order is w, x, y, z (nif.xml).
            let w = self.r.f32();
            let x = self.r.f32();
            let y = self.r.f32();
            let z = self.r.f32();
            let value = Vector4 { x, y, z, w };
            let mut tbc = [0.0; 3];
            if rotation_type == 3 {
                for component in tbc.iter_mut() {
                    *component = self.r.f32();
                }
            }
            keys.push(QuaternionKey { time, value, tbc });
        }
        if self.r.has_error() {
            return None;
        }
        Some(keys)
    }

    /// One float KeyGroup: interpolation 2 adds a forward/backward tangent
    /// pair to every key, 3 the TBC triple — the same `arg` the walker hands
    /// to `skip_keys`.
    fn read_float_key_group(&mut self) -> Option<FloatKeyGroup> {
        let (num_keys, interpolation) = self.read_key_group_head()?;
        let stride = 8 + usize::from(interpolation == 2) * 8
            + usize::from(interpolation == 3) * 12;
        if !self.keys_fit(num_keys, stride) {
            return None;
        }
        let mut keys = Vec::with_capacity(num_keys as usize);
        for _ in 0..num_keys {
            let time = self.r.f32();
            let value = self.r.f32();
            let mut forward_tangent = 0.0;
            let mut backward_tangent = 0.0;
            if interpolation == 2 {
                forward_tangent = self.r.f32();
                backward_tangent = self.r.f32();
            }
            let mut tbc = [0.0; 3];
            if interpolation == 3 {
                for component in tbc.iter_mut() {
                    *component = self.r.f32();
                }
            }
            keys.push(FloatKey {
                time,
                value,
                forward_tangent,
                backward_tangent,
                tbc,
            });
        }
        if self.r.has_error() {
            return None;
        }
        Some(FloatKeyGroup {
            interpolation,
            keys,
        })
    }

    /// The Translations KeyGroup — identical to [`read_float_key_group`](Self::
    /// read_float_key_group) with a 12-byte value, as `skip_keys` measures for
    /// the "Vector3" type (a tangent pair there is two vectors, the TBC stays
    /// twelve bytes).
    fn read_vector3_key_group(&mut self) -> Option<Vector3KeyGroup> {
        let (num_keys, interpolation) = self.read_key_group_head()?;
        let stride = 16 + usize::from(interpolation == 2) * 24
            + usize::from(interpolation == 3) * 12;
        if !self.keys_fit(num_keys, stride) {
            return None;
        }
        let mut keys = Vec::with_capacity(num_keys as usize);
        for _ in 0..num_keys {
            let time = self.r.f32();
            let value = Vector3 {
                x: self.r.f32(),
                y: self.r.f32(),
                z: self.r.f32(),
            };
            let mut forward_tangent = Vector3::default();
            let mut backward_tangent = Vector3::default();
            if interpolation == 2 {
                forward_tangent = Vector3 {
                    x: self.r.f32(),
                    y: self.r.f32(),
                    z: self.r.f32(),
                };
                backward_tangent = Vector3 {
                    x: self.r.f32(),
                    y: self.r.f32(),
                    z: self.r.f32(),
                };
            }
            let mut tbc = [0.0; 3];
            if interpolation == 3 {
                for component in tbc.iter_mut() {
                    *component = self.r.f32();
                }
            }
            keys.push(Vector3Key {
                time,
                value,
                forward_tangent,
                backward_tangent,
                tbc,
            });
        }
        if self.r.has_error() {
            return None;
        }
        Some(Vector3KeyGroup {
            interpolation,
            keys,
        })
    }
}

/// One text key of a `NiTextKeyExtraData` block: a timestamp and the value.
///
/// The original does not read the key's real string — it consumes a u32 and
/// writes the placeholder `string_<index>` instead (its `readStringRef` is
/// explicitly a stand-in for a string-table lookup that was never built).
/// The differential oracle compares those placeholders, so they are
/// reproduced exactly.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct TextKey {
    pub time: f32,
    pub value: String,
}

/// A parsed `NiStringPalette` block: the name blob a controlled block's five
/// offsets index into, and the `Length` word stored behind it.
///
/// The blob is what the engine's identifier accessors read: they add the u16
/// offset to the palette base and return NULL when the offset word is
/// `0xFFFF` (v371_nif_resolve_ruling.md §2.3-2, [確定(命令)]). The offsets the
/// controlled block reader keeps are the same words as u32, so the sentinel
/// compares the same way here.
#[derive(Clone, Debug, PartialEq)]
pub struct StringPalette {
    /// The names exactly as stored in the file: NUL-separated, no terminator
    /// after the last one is guaranteed.
    pub palette: Vec<u8>,
    /// The `Length` word that follows the palette. It is the palette's own
    /// size in the retail files, kept as stored rather than recomputed.
    pub declared_length: u32,
}

impl StringPalette {
    /// The NUL-terminated name at `offset`.
    ///
    /// Returns `None` for the `0xFFFF` sentinel, for an offset at or past the
    /// end of the blob, and for bytes that are not UTF-8. An offset in the
    /// middle of a name yields the rest of that name, which is what adding the
    /// offset to the palette base does in the engine as well.
    pub fn name_at(&self, offset: u32) -> Option<&str> {
        if offset == 0xFFFF {
            return None;
        }
        let start = offset as usize;
        if start >= self.palette.len() {
            return None;
        }
        let rest = &self.palette[start..];
        let end = rest.iter().position(|&b| b == 0).unwrap_or(rest.len());
        std::str::from_utf8(&rest[..end]).ok()
    }
}

/// One entry of a sequence's controlled block array: which controller it
/// drives, where in the sequence's `NiStringPalette` its names live, and the
/// two fields the original seeds while reading.
///
/// The struct mirrors `NIFKeyframeController` because that is what the
/// original stores these in; `target_node_index` and `clip` are left at their
/// defaults here exactly as the original leaves them while reading.
/// [`NifParser::resolve_controller_references`] reads `target_node_index`
/// back to fill `resolved_bone_index`, and fills `clip` from the keyframe
/// data entry `keyframe_data_index` selects — nothing writes
/// `target_node_index` itself (orig_src:3303-3316), which is RE task #145's
/// open question.
#[derive(Clone, Debug, PartialEq)]
pub struct KeyframeController {
    pub target_node_index: u32,
    pub keyframe_data_index: u32,
    pub clip: AnimationClip,
    pub resolved_bone_index: i32,
    pub interpolator_index: u32,
    pub controller_index: u32,
    pub string_palette_index: u32,
    pub priority: u8,
    pub node_name_offset: u32,
    pub property_type_offset: u32,
    pub controller_type_offset: u32,
    pub controller_id_offset: u32,
    pub interpolator_id_offset: u32,
}

impl Default for KeyframeController {
    fn default() -> Self {
        Self {
            target_node_index: 0,
            keyframe_data_index: 0,
            clip: AnimationClip::default(),
            // NIFKeyframeController seeds this at -1; AnimationPlayer treats
            // it as "no bone resolved yet".
            resolved_bone_index: -1,
            interpolator_index: 0,
            controller_index: 0,
            string_palette_index: 0,
            priority: 0,
            node_name_offset: 0,
            property_type_offset: 0,
            controller_type_offset: 0,
            controller_id_offset: 0,
            interpolator_id_offset: 0,
        }
    }
}

/// One parsed `NiControllerSequence`.
#[derive(Clone, Debug, PartialEq)]
pub struct ControllerSequence {
    pub name: String,
    pub controller_manager_index: u32,
    pub target_name: String,
    pub duration: f32,
    pub frequency: f32,
    pub phase: f32,
    pub start_time: f32,
    pub stop_time: f32,
    /// Cycle type 0 means the sequence loops; the original stores it as
    /// `loop`, which is a keyword in Rust.
    pub is_loop: bool,
    pub controlled_blocks: Vec<KeyframeController>,
    pub text_keys: Vec<TextKey>,
    /// The `Text Keys` block reference read from the sequence, kept so S2 can
    /// read the real SizedString note values (see `parse_text_keys_sized_at`).
    pub text_key_block: u32,
}

impl Default for ControllerSequence {
    fn default() -> Self {
        Self {
            name: String::new(),
            controller_manager_index: 0,
            target_name: String::new(),
            duration: 0.0,
            // NIFControllerSequence starts its frequency at 1, not 0.
            frequency: 1.0,
            phase: 0.0,
            start_time: 0.0,
            stop_time: 0.0,
            is_loop: false,
            controlled_blocks: Vec::new(),
            text_keys: Vec::new(),
            text_key_block: 0xFFFF_FFFF,
        }
    }
}

/// One parsed `NiControllerManager`: the count the file declares, the
/// sequences that could be read, and the object palette they hang off.
///
/// `name` has no counterpart in the block — the original never writes it.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct ControllerManager {
    pub name: String,
    pub controller_sequence_count: u32,
    pub sequences: Vec<ControllerSequence>,
    pub object_palette_index: u32,
    pub last_time: f32,
}

/// An animation clip: name, span and the keyframes inside it. The readers
/// never fill one — [`NifParser::resolve_controller_references`] does — and
/// no ABI record carries a clip, so it never crosses the boundary either.
#[derive(Clone, Debug, PartialEq)]
pub struct AnimationClip {
    pub name: String,
    pub duration: f32,
    pub frequency: f32,
    pub keyframes: Vec<AnimationKeyframe>,
}

impl Default for AnimationClip {
    fn default() -> Self {
        Self {
            name: String::new(),
            duration: 0.0,
            // NIFAnimationClip starts its frequency at 1, not 0.
            frequency: 1.0,
            keyframes: Vec::new(),
        }
    }
}

/// One keyframe of an [`AnimationClip`], matching `NIFKeyframe`.
#[derive(Clone, Debug, PartialEq)]
pub struct AnimationKeyframe {
    pub time: f32,
    pub rotation: Vector4,
    pub translation: Vector3,
    pub scale: f32,
    pub forward_tangent: Vector4,
    pub backward_tangent: Vector4,
}

impl Default for AnimationKeyframe {
    fn default() -> Self {
        Self {
            time: 0.0,
            rotation: Vector4::default(),
            translation: Vector3::default(),
            // NIFKeyframe starts its scale at 1, not 0.
            scale: 1.0,
            forward_tangent: Vector4::default(),
            backward_tangent: Vector4::default(),
        }
    }
}

/// One key of a float channel. `skip_keys` reads Time | Value, then a
/// forward/backward tangent pair when the group's interpolation is 2 and a
/// 12-byte TBC triple when it is 3; the fields an interpolation does not
/// carry stay at their defaults, which is what keeps a channel with mixed
/// history readable without a variant per key.
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct FloatKey {
    pub time: f32,
    pub value: f32,
    pub forward_tangent: f32,
    pub backward_tangent: f32,
    pub tbc: [f32; 3],
}

/// One key of the Translations channel: the same record as a [`FloatKey`]
/// with a 12-byte value and two 12-byte tangent vectors (the TBC stays three
/// floats whatever the channel width, exactly as the walker measures it).
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Vector3Key {
    pub time: f32,
    pub value: Vector3,
    pub forward_tangent: Vector3,
    pub backward_tangent: Vector3,
    pub tbc: [f32; 3],
}

/// One rotation key. Only rotation type 3 appends the TBC triple; for the
/// other types it stays zero, as the reader never consumed those bytes.
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct QuaternionKey {
    pub time: f32,
    pub value: Vector4,
    pub tbc: [f32; 3],
}

/// One float KeyGroup: the interpolation the file carries (zero for an empty
/// group, whose Interpolation the original leaves unread) and its keys.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct FloatKeyGroup {
    pub interpolation: u32,
    pub keys: Vec<FloatKey>,
}

/// The Translations KeyGroup.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct Vector3KeyGroup {
    pub interpolation: u32,
    pub keys: Vec<Vector3Key>,
}

/// One key of a `NiBoolData` byte channel: time plus the on-disk bool byte.
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BoolKey {
    pub time: f32,
    pub value: u8,
}

/// One byte KeyGroup: a `NiBoolData` body. Interpolation 5 is the step
/// function (`CONST_KEY`) the shipped visibility tracks use.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct BoolKeyGroup {
    pub interpolation: u32,
    pub keys: Vec<BoolKey>,
}

/// One `NiBoolInterpolator` block: the pose value and its `NiBoolData` ref.
/// A ref of `0xFFFF_FFFF` means no data block.
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BoolInterpolator {
    pub value: u8,
    pub data_index: u32,
}

/// One `NiPoint3Interpolator` block: the pose vector and its `NiPosData` ref.
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Point3Interpolator {
    pub value: Vector3,
    pub data_index: u32,
}

/// One `NiBSplineTransformInterpolator` block: the spline/basis refs, the
/// stored `NiQuatTransform`, and the translation / rotation / scale handles.
/// Curve evaluation is deliberately not part of this decode.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct BSplineTransformInterpolator {
    pub start_time: f32,
    pub stop_time: f32,
    pub spline_data_index: u32,
    pub basis_data_index: u32,
    pub translation: Vector3,
    pub rotation: Vector4,
    pub scale: f32,
    pub translation_handle: u32,
    pub rotation_handle: u32,
    pub scale_handle: u32,
}

impl Default for BSplineTransformInterpolator {
    fn default() -> Self {
        Self {
            start_time: 0.0,
            stop_time: 0.0,
            spline_data_index: 0,
            basis_data_index: 0,
            translation: Vector3::default(),
            rotation: Vector4::default(),
            scale: 1.0,
            translation_handle: 0,
            rotation_handle: 0,
            scale_handle: 0,
        }
    }
}

/// One `NiBSplineCompFloatInterpolator` block: the spline/basis refs, the
/// float value / handle, and the compact offset and half range. Curve
/// evaluation is deliberately not part of this decode.
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BSplineCompFloatInterpolator {
    pub start_time: f32,
    pub stop_time: f32,
    pub spline_data_index: u32,
    pub basis_data_index: u32,
    pub value: f32,
    pub handle: u32,
    pub float_offset: f32,
    pub float_half_range: f32,
}

/// One parsed keyframe data block — `NiKeyframeData` on the .nif streams,
/// `NiTransformData` on the .kf streams, one layout shared by both names.
///
/// Rotation type 4 replaces the quaternion array with the three Euler
/// channels in [`xyz_rotations`](Self::xyz_rotations); below 10.1.0.1 the
/// file also orders them with [`rotation_order`](Self::rotation_order),
/// which retail Oblivion never carries.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct KeyframeData {
    pub rotation_type: u32,
    pub rotation_keys: Vec<QuaternionKey>,
    pub rotation_order: u32,
    pub xyz_rotations: [FloatKeyGroup; 3],
    pub translations: Vector3KeyGroup,
    pub scales: FloatKeyGroup,
}

impl KeyframeData {
    /// The [`AnimationClip`] this block plays as: the port of the assembly
    /// half of `NIFParser::parseNiKeyframeData` (orig_src/nif_parser.cpp:
    /// 3389-3483). Rotation keys are appended as they come, translation and
    /// scale keys merge into the first keyframe whose time is strictly within
    /// 0.001 of theirs, the result is sorted by time and `duration` becomes
    /// the last key's time. `name` and `frequency` stay at their defaults —
    /// the original never writes them here — and so do the tangent fields,
    /// which its `NIFKeyframe` never fills either.
    ///
    /// Rotation type 4's three xyz channels have no original counterpart in
    /// this assembly: the original reader consumed a flat quaternion array for
    /// every rotation type, so there is no original behaviour to mirror and
    /// the channels stay out of the clip.
    pub fn to_clip(&self) -> AnimationClip {
        let mut clip = AnimationClip::default();

        for key in &self.rotation_keys {
            clip.keyframes.push(AnimationKeyframe {
                time: key.time,
                rotation: key.value,
                ..AnimationKeyframe::default()
            });
        }

        for key in &self.translations.keys {
            match clip
                .keyframes
                .iter_mut()
                .find(|kf| (kf.time - key.time).abs() < 0.001)
            {
                Some(existing) => existing.translation = key.value,
                None => clip.keyframes.push(AnimationKeyframe {
                    time: key.time,
                    translation: key.value,
                    ..AnimationKeyframe::default()
                }),
            }
        }

        for key in &self.scales.keys {
            match clip
                .keyframes
                .iter_mut()
                .find(|kf| (kf.time - key.time).abs() < 0.001)
            {
                Some(existing) => existing.scale = key.value,
                None => clip.keyframes.push(AnimationKeyframe {
                    time: key.time,
                    scale: key.value,
                    ..AnimationKeyframe::default()
                }),
            }
        }

        clip.keyframes.sort_by(|a, b| {
            a.time
                .partial_cmp(&b.time)
                .unwrap_or(std::cmp::Ordering::Equal)
        });
        if let Some(last) = clip.keyframes.last() {
            clip.duration = last.time;
        }
        clip
    }
}

/// A decoded `NiTransformInterpolator`: the base TRS and the `Data` ref
/// (`u32::MAX` when the interpolator holds a static transform).
#[derive(Clone, Debug, PartialEq)]
pub struct TransformInterpolator {
    pub translation: Vector3,
    pub rotation: Vector4,
    pub scale: f32,
    pub data_index: u32,
}

/// A decoded `NiFloatInterpolator`: the base value and the `Data` ref.
#[derive(Clone, Debug, PartialEq)]
pub struct FloatInterpolator {
    pub value: f32,
    pub data_index: u32,
}

/// A decoded `NiBSplineCompTransformInterpolator`. The fields are stored
/// exactly as the file carries them; the compact spline evaluation itself is
/// not implemented here (v1011/v1019).
#[derive(Clone, Debug, PartialEq)]
pub struct BSplineCompTransformInterpolator {
    pub start_time: f32,
    pub stop_time: f32,
    pub translation: Vector3,
    pub rotation: Vector4,
    pub scale: f32,
    pub spline_data: u32,
    pub basis_data: u32,
    pub handles: [u32; 3],
    pub offsets: [f32; 6],
}

/// One sampled pose from a `NiBSplineCompTransformInterpolator`.
///
/// `rotation` is stored x, y, z, w. `valid_mask` bit 0 = translation came
/// from the curve or a finite static value, bit 1 = rotation, bit 2 = scale.
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BSplineCompTransformSample {
    pub time: f32,
    pub translation: [f32; 3],
    pub rotation: [f32; 4],
    pub scale: f32,
    pub valid_mask: u32,
}

/// One interpolator block returned by [`BlockReader::parse_interpolator_at`].
#[derive(Clone, Debug, PartialEq)]
pub enum Interpolator {
    Transform(TransformInterpolator),
    Float(FloatInterpolator),
    BSplineCompTransform(BSplineCompTransformInterpolator),
}
