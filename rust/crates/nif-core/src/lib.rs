//! Gamebryo / NetImmerse `.nif` container parser.
//!
//! This crate ports the container half of `NIFParser` from
//! `Oblivion_Android/app/src/main/cpp/assets/nif_parser.cpp`: the four header
//! families retail Oblivion ships, the object array that maps a block index to
//! its type, and the walker that measures every block body. Geometry, skin,
//! animation and collision decoding arrive in later segments on top of the
//! block ranges recorded here.
//!
//! Why the walker exists: retail NIF files carry no per-block size table, so
//! the byte range of block *n* is only known after every preceding block has
//! been decoded far enough to measure it. The ranges are therefore the single
//! source of truth for every block-anchored reader that follows.
//!
//! Behaviour follows the original reader rather than an idealised format,
//! because files in the wild depend on its quirks — the per-block prefix on
//! 10.0.1.x / 10.1.0.x meshes, the exception for the NiCollisionObject
//! subclasses, and the repeated trailer that lets eight landscape LOD tiles
//! carry tool data. Each is commented where it is implemented.
//!
//! Parse failures are reported as [`NifError`]. A walk that cannot measure a
//! block is *not* a parse failure: the file is still usable, only the
//! block-anchored readers become unavailable, exactly as in the C++ original.

mod block;
mod geometry;
mod header;
mod reader;
mod walk;

pub use block::{
    AnimationClip, AnimationKeyframe, BSplineCompFloatInterpolator,
    BSplineCompTransformInterpolator, BSplineCompTransformSample,
    BSplineTransformInterpolator, BoneData, BoolInterpolator,
    BoolKey, BoolKeyGroup, CollisionObject, CollisionShape, ControllerManager, ControllerSequence,
    FloatInterpolator, FloatKey, FloatKeyGroup, Interpolator, KeyframeController, KeyframeData,
    PackedWeight, Partition, Point3Interpolator, QuaternionKey, RigidBodyInfo, RigidBodyRead,
    ShapeType, SkinData, SkinInstance, SkinPartition, StringPalette, TextKey,
    TransformInterpolator, TriStripsData, Vector3Key, Vector3KeyGroup, VertexWeight,
};

use std::fmt;
use std::mem::size_of;
use std::path::Path;

use header::Header;
use reader::Reader;
use walk::{WalkState, Walker};

pub use header::Header as NifHeader;

/// Why a NIF file could not be parsed.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum NifError {
    /// The file could not be opened or read.
    Io,
    /// The buffer holds no data.
    Empty,
    /// The magic line names neither a Gamebryo nor a NetImmerse stream.
    BadMagic,
    /// The header runs past the end of the buffer.
    Truncated,
    /// A header field holds a value this reader rejects.
    Corrupt,
}

impl fmt::Display for NifError {
    fn fmt(&self, formatter: &mut fmt::Formatter<'_>) -> fmt::Result {
        let message = match self {
            NifError::Io => "NIF file could not be read",
            NifError::Empty => "NIF buffer is empty",
            NifError::BadMagic => "not a NIF file",
            NifError::Truncated => "NIF header runs past the end of the file",
            NifError::Corrupt => "NIF header declares unsupported values",
        };
        formatter.write_str(message)
    }
}

impl std::error::Error for NifError {}

/// One block of the object array.
///
/// `parent_index` stays `-1` until the geometry phase wires the scene graph,
/// which is what the original `parseObjectArray` leaves behind as well.
#[derive(Clone, Debug, PartialEq)]
pub struct Node {
    /// Inline object name of the block, read only for NiObjectNET-derived
    /// types; empty for every other block.
    pub name: String,
    /// Index of this node inside the object array.
    pub node_index: u32,
    /// Parent node index, `-1` while the node is a root.
    pub parent_index: i32,
    /// Child node indices, filled by the geometry phase.
    pub child_indices: Vec<i32>,
    /// Index into [`Header::block_type_names`].
    pub block_type_index: u16,
    /// Resolved block type name, e.g. `NiNode`.
    pub block_type_name: String,
    /// True once the geometry phase has decoded a payload into `geometry`.
    pub has_geometry: bool,
    /// Decoded geometry payload, if this block carries one.
    pub geometry: Option<Geometry>,
}

impl Node {
    fn new(node_index: u32) -> Self {
        Self {
            name: String::new(),
            node_index,
            parent_index: -1,
            child_indices: Vec::new(),
            block_type_index: 0,
            block_type_name: String::new(),
            has_geometry: false,
            geometry: None,
        }
    }
}

/// A 3-component vector, matching `NIFVector3`.
///
/// `repr(C)` because the C ABI hands out a `const float *` straight into a
/// `Vec<Vector3>`: three `f32` fields with no padding is a guarantee only the
/// C layout makes.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Vector3 {
    pub x: f32,
    pub y: f32,
    pub z: f32,
}

/// A 4-component vector, matching `NIFVector4`. Defaults to the identity
/// `w = 1`.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Vector4 {
    pub x: f32,
    pub y: f32,
    pub z: f32,
    pub w: f32,
}

impl Default for Vector4 {
    fn default() -> Self {
        Self {
            x: 0.0,
            y: 0.0,
            z: 0.0,
            w: 1.0,
        }
    }
}

/// Row-major 3x3 rotation, matching `NIFMatrix3x3`. Defaults to identity.
#[repr(C)]
#[derive(Clone, Debug, PartialEq)]
pub struct Matrix3x3 {
    pub m: [[f32; 3]; 3],
}

impl Default for Matrix3x3 {
    fn default() -> Self {
        Self {
            m: [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]],
        }
    }
}

/// Translation / rotation / scale of a scene block, matching `NIFTransform`.
#[repr(C)]
#[derive(Clone, Debug, PartialEq)]
pub struct Transform {
    pub rotation: Matrix3x3,
    pub translation: Vector3,
    pub scale: f32,
}

impl Default for Transform {
    fn default() -> Self {
        Self {
            rotation: Matrix3x3::default(),
            translation: Vector3::default(),
            scale: 1.0,
        }
    }
}

/// One decoded shape, matching `NIFGeometry`.
///
/// Texture coordinates are stored as `[u, v]` pairs instead of `glm::vec2`:
/// the C ABI flattens them to two floats per vertex, and the C++ shim converts
/// back on its side of the boundary.
#[derive(Clone, Debug, PartialEq)]
pub struct Geometry {
    pub name: String,
    pub transform: Transform,
    pub vertices: Vec<Vector3>,
    pub normals: Vec<Vector3>,
    pub colors: Vec<Vector4>,
    pub tex_coords: Vec<[f32; 2]>,
    pub triangles: Vec<[u16; 3]>,
    /// Num Vertices as declared on disk, before any Has Vertices gate. The
    /// strip-data oracle prints this even when the vertex array is absent.
    pub declared_vertex_count: u32,
    /// `NiTriStripsData` only: Num Triangles from the tail. Triangles are kept
    /// expanded in `triangles`, but the raw strip payload below is what the
    /// oracle compares so strip boundaries are not lost (#236).
    pub strip_triangle_count: u32,
    pub strip_lengths: Vec<u16>,
    pub strip_points: Vec<u16>,
    pub diffuse_texture: String,
    pub normal_texture: String,
    /// Block table index of the attached material property, or `u32::MAX`.
    pub material_property_index: u32,
    /// Block table index of the attached texturing property, or `u32::MAX`.
    pub texturing_property_index: u32,
}

impl Default for Geometry {
    fn default() -> Self {
        Self {
            name: String::new(),
            transform: Transform::default(),
            vertices: Vec::new(),
            normals: Vec::new(),
            colors: Vec::new(),
            tex_coords: Vec::new(),
            triangles: Vec::new(),
            declared_vertex_count: 0,
            strip_triangle_count: 0,
            strip_lengths: Vec::new(),
            strip_points: Vec::new(),
            diffuse_texture: String::new(),
            normal_texture: String::new(),
            // The C++ struct initialises both refs to 0xFFFFFFFFu: "no
            // property attached" is a sentinel, not block zero.
            material_property_index: u32::MAX,
            texturing_property_index: u32::MAX,
        }
    }
}

// The C ABI reads these straight out of the parser's own buffers, so the four
// types are plain C layouts by contract: a `const float *` into a
// `Vec<Vector3>` may only be handed across if three `f32` fields occupy twelve
// bytes with no padding.
const _: () = assert!(size_of::<Vector3>() == 12);
const _: () = assert!(size_of::<Vector4>() == 16);
const _: () = assert!(size_of::<Matrix3x3>() == 36);
const _: () = assert!(size_of::<Transform>() == 52);

/// Types that derive from NiObjectNET and therefore start their block body
/// with an inline object name. Only the scene-graph types are listed, which
/// covers block 0 of every retail Oblivion mesh.
fn is_named_block_type(type_name: &str) -> bool {
    matches!(
        type_name,
        "NiNode"
            | "NiTriShape"
            | "NiTriStrips"
            | "NiBSAnimationNode"
            | "BSFadeNode"
            | "NiBillboardNode"
            | "NiLODNode"
            | "NiSwitchNode"
            | "NiSortAdjustNode"
            | "NiBSBoneLODController"
    )
}

/// One parsed NIF file.
///
/// The whole file stays resident: block bodies have no size table, so parsing
/// continues after [`parse_from_data`](Self::parse_from_data) returns and needs
/// random access. One parser must not be used from two threads at once, which
/// matches the original class.
#[derive(Default)]
pub struct NifParser {
    header: Header,
    nodes: Vec<Node>,
    root_node_indices: Vec<u32>,
    data: Vec<u8>,
    cursor: usize,
    walk: WalkState,
}

impl NifParser {
    pub fn new() -> Self {
        Self::default()
    }

    /// Read a whole `.nif` file into memory and parse it.
    pub fn parse_file(&mut self, path: impl AsRef<Path>) -> Result<(), NifError> {
        let data = std::fs::read(path).map_err(|_| NifError::Io)?;
        self.parse_from_data(&data)
    }

    /// Parse an in-memory NIF image. The buffer is copied, so the caller may
    /// release it afterwards.
    pub fn parse_from_data(&mut self, data: &[u8]) -> Result<(), NifError> {
        self.nodes.clear();
        self.root_node_indices.clear();
        self.data = data.to_vec();
        self.cursor = 0;
        self.header = Header::default();
        self.walk = WalkState::default();

        if self.data.is_empty() {
            self.data.clear();
            return Err(NifError::Empty);
        }

        // The reader borrows the buffer, so the header is produced in its own
        // scope: a failing header has to leave the parser holding no file
        // image, exactly like the original `parseFromData`.
        let header_result = {
            let mut reader = Reader::new(&self.data);
            let result = header::read_header(&mut reader);
            let position = reader.pos();
            (result, position)
        };
        self.header = match header_result.0 {
            Ok(header) => header,
            Err(error) => {
                self.data.clear();
                return Err(error);
            }
        };
        self.cursor = header_result.1;

        if let Err(error) = self.parse_object_array() {
            self.data.clear();
            return Err(error);
        }

        self.build_node_hierarchy();

        // Recording the byte range of every block body is best effort: a walk
        // failure only disables the block-anchored readers below, it does not
        // make the file unusable.
        let walker = Walker::new(
            &self.data,
            &mut self.header,
            &mut self.nodes,
            &mut self.walk,
        );
        let (cursor, _walk_result) = walker.run();
        self.cursor = cursor;

        // Meshes are decoded once the walk has made their bodies addressable.
        // Meshes without geometry (collision only, markers, particles)
        // legitimately report nothing here. The mesh count the original parser
        // logs is discarded: this crate does no logging.
        if self.walk.walked {
            let mut decoder =
                geometry::Decoder::new(&self.data, &self.header, &self.walk, &mut self.nodes);
            let _mesh_count = decoder.run();
        }

        Ok(())
    }

    /// Map every block index to its type and read block 0's inline object
    /// name, which is the only name reachable without walking the bodies.
    fn parse_object_array(&mut self) -> Result<(), NifError> {
        let num_objects = self.header.num_objects as usize;
        self.nodes = (0..num_objects)
            .map(|index| Node::new(index as u32))
            .collect();

        let mut reader = Reader::with_position(&self.data, self.header.block_data_offset);

        // Pre-5.0.0.1 meshes carry no type table, so block 0's own inline type
        // name is the only block type known before the walk. The remaining
        // entries are filled in by the walker, which reads the type name of
        // every block.
        if !self.header.has_block_type_table {
            let root_type_name = reader.string().map_err(|_| NifError::Corrupt)?;
            self.header.block_type_names.clear();
            self.header.block_type_names.push(root_type_name);
            self.header.block_type_indices = vec![0; num_objects];
        }

        for (index, node) in self.nodes.iter_mut().enumerate() {
            let type_index = self
                .header
                .block_type_indices
                .get(index)
                .copied()
                .unwrap_or(0);
            node.block_type_index = type_index;
            node.block_type_name = self
                .header
                .block_type_names
                .get(type_index as usize)
                .cloned()
                .unwrap_or_default();
        }

        // Block 0 is the scene root. Like every NiObjectNET-derived block it
        // starts with its inline object name, which is the only block name that
        // can be read without walking the variable-length block bodies.
        if self.nodes.is_empty() || !is_named_block_type(&self.nodes[0].block_type_name) {
            self.cursor = reader.pos();
            return Ok(());
        }

        reader.set_pos(self.header.block_data_offset);
        if !self.header.has_block_type_table {
            // The type name precedes the object name.
            reader.string().map_err(|_| NifError::Corrupt)?;
        }
        self.nodes[0].name = reader.string().map_err(|_| NifError::Corrupt)?;
        self.cursor = reader.pos();
        Ok(())
    }

    /// Collect the nodes without a parent. The geometry phase reparents them
    /// later, so at this point every node is still a root.
    fn build_node_hierarchy(&mut self) {
        self.root_node_indices = self
            .nodes
            .iter()
            .filter(|node| node.parent_index == -1)
            .map(|node| node.node_index)
            .collect();
    }

    // -----------------------------------------------------------------
    // File access
    // -----------------------------------------------------------------

    pub fn header(&self) -> &Header {
        &self.header
    }

    pub fn nodes(&self) -> &[Node] {
        &self.nodes
    }

    pub fn root_node_indices(&self) -> &[u32] {
        &self.root_node_indices
    }

    pub fn node_by_name(&self, name: &str) -> Option<&Node> {
        self.nodes.iter().find(|node| node.name == name)
    }

    /// Every decoded mesh with the block index it came from, in block order.
    ///
    /// The geometry stays where the parser put it: callers read through this
    /// view instead of taking a copy, which is what lets the C ABI hand out
    /// pointers into the parser's own buffers.
    /// `BSXFlags` values collected by the block walk, in block order (#236).
    /// The walk already reads the scalar; this exposes it to the oracle so the
    /// original C++ parser and this one can be compared on a payload value.
    pub fn bsx_flags(&self) -> &[u32] {
        &self.walk.bsx_flags
    }

    pub fn geometry_nodes(&self) -> impl Iterator<Item = (u32, &Geometry)> {
        self.nodes
            .iter()
            .filter(|node| node.has_geometry)
            .filter_map(|node| {
                node.geometry
                    .as_ref()
                    .map(|geometry| (node.node_index, geometry))
            })
    }

    /// Every decoded mesh, in block order. Nodes whose payload could not be
    /// decoded are skipped, matching `extractAllGeometry()`.
    pub fn extract_all_geometry(&self) -> Vec<Geometry> {
        self.geometry_nodes()
            .map(|(_, geometry)| geometry.clone())
            .collect()
    }

    /// One `NiTriStripsData` block, decoded without expanding its strips (#236).
    /// `index` is a block-table index; `None` when that block is not a
    /// `NiTriStripsData`, was not walked, or its payload did not decode.
    pub fn parse_tri_strips_data(&self, index: u32) -> Option<TriStripsData> {
        let mut no_nodes: [Node; 0] = [];
        let mut decoder =
            geometry::Decoder::new(&self.data, &self.header, &self.walk, &mut no_nodes);
        decoder.decode_tri_strips_data(index)
    }

    // -----------------------------------------------------------------
    // Skin and collision readers (block-anchored, called on demand)
    // -----------------------------------------------------------------

    /// `NiSkinInstance` of the first block of that type. `None` when the file
    /// holds none, or when the walk never ran, or when the block could not be
    /// read — the same three ways the original returns false.
    pub fn parse_skin_instance(&self) -> Option<SkinInstance> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_skin_instance()
    }

    /// `NiSkinInstance` at block-table `index`. `None` when the block names
    /// another type or cannot be read.
    pub fn parse_skin_instance_at(&self, index: u32) -> Option<SkinInstance> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_skin_instance_at(index)
    }

    /// Skin Instance reference of the `geometry_index`-th decoded mesh
    /// (`NiTriShape` / `NiTriStrips`). Returns `0xFFFF_FFFF` when the shape
    /// carries none.
    pub fn parse_geometry_skin_instance_index(&self, geometry_index: usize) -> Option<u32> {
        let (block_index, _) = self.geometry_nodes().nth(geometry_index)?;
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_geometry_skin_instance_index(block_index)
    }

    /// `NiSkinData` of the first block of that type.
    pub fn parse_skin_data(&self) -> Option<SkinData> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes).parse_skin_data()
    }

    /// Samples a `NiBSplineCompTransformInterpolator` block at `index` over
    /// its own time span (30 Hz, 2..=240 keys). See
    /// [`BlockReader::sample_bspline_comp_transform_keys`] for the decoding
    /// convention.
    pub fn sample_bspline_comp_transform_keys(
        &self,
        index: u32,
    ) -> Option<Vec<BSplineCompTransformSample>> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .sample_bspline_comp_transform_keys(index)
    }

    /// `NiSkinData` at block-table `index`, so one mesh's shapes each read
    /// their own bone list instead of collapsing to the first block.
    pub fn parse_skin_data_at(&self, index: u32) -> Option<SkinData> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_skin_data_at(index)
    }

    /// `NiSkinPartition` of the first block of that type.
    pub fn parse_skin_partition(&self) -> Option<SkinPartition> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_skin_partition()
    }

    /// `NiSkinPartition` at block-table `index`.
    pub fn parse_skin_partition_at(&self, index: u32) -> Option<SkinPartition> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_skin_partition_at(index)
    }

    /// The first `bhkCollisionObject` / `bhkBlendCollisionObject` with its body
    /// and shape resolved. A body or shape that cannot be read stays at its
    /// default and the object still comes back, which is what the original does.
    pub fn parse_collision_object(&self) -> Option<CollisionObject> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_collision_object()
    }

    /// The first `bhkRigidBody` / `bhkRigidBodyT` in the file. `complete` is
    /// false when the layout ran past a legacy block: the values read so far
    /// are still returned, which is what the original leaves in its caller's
    /// struct.
    pub fn parse_rigid_body(&self) -> Option<RigidBodyRead> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_rigid_body()
    }

    /// The first shape-derived block in the file, plus whether its read ran to
    /// the end. A partial read still returns the fields it filled.
    pub fn parse_shape(&self) -> Option<(CollisionShape, bool)> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes).parse_shape()
    }

    /// The first `NiControllerManager` of the file with every sequence it
    /// references resolved. A sequence that cannot be read is skipped, which
    /// is what the original does — it logs and keeps the ones that worked.
    pub fn parse_controller_manager(&self) -> Option<ControllerManager> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_controller_manager()
    }

    /// The first `NiControllerSequence` of the file, without the manager
    /// around it.
    pub fn parse_controller_sequence(&self) -> Option<ControllerSequence> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_controller_sequence()
    }

    /// The real SizedString values of the first `NiControllerSequence`'s
    /// `NiTextKeyExtraData` block (S2 TESAnimGroup note compiler).
    ///
    /// Kept separate from [`Self::parse_controller_sequence`]'s `text_keys`,
    /// which carries the original's `readStringRef` placeholder quirk that
    /// the differential oracle pins. Returns an empty list when the sequence
    /// names no text-key block.
    pub fn parse_controller_sequence_real_text_keys(&self) -> Option<Vec<TextKey>> {
        let sequence =
            block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
                .parse_controller_sequence()?;
        if sequence.text_key_block == 0xFFFF_FFFF || sequence.text_key_block == 0 {
            return Some(Vec::new());
        }
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_text_keys_sized_at(sequence.text_key_block)
    }

    /// The `NiStringPalette` block at `index`: the name blob whose offsets the
    /// controlled blocks carry. [`KeyframeController::string_palette_index`]
    /// names the block and [`StringPalette::name_at`] turns one of the five
    /// offsets into the identifier it holds — `0xFFFF` yields `None`, which is
    /// how the engine's accessors report "no such name"
    /// (v371_nif_resolve_ruling.md §2.3-2). Returns `None` when `index` is out
    /// of range or names a block that is not a palette.
    pub fn parse_string_palette(&self, index: u32) -> Option<StringPalette> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_string_palette_at(index)
    }

    /// The first keyframe data block of the file, whichever of the two names
    /// it carries: `NiKeyframeData` on the .nif streams, `NiTransformData`
    /// on the .kf streams the retail animations ship.
    pub fn parse_keyframe_data(&self) -> Option<KeyframeData> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_keyframe_data()
    }

    /// The keyframe data block at block-table `index` (the `.kf` stream has one
    /// `NiTransformData` per animated channel group).
    pub fn parse_keyframe_data_at(&self, index: u32) -> Option<KeyframeData> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_keyframe_data_at(index)
    }

    /// The interpolator block at block-table `index` (U1 KF path: transform,
    /// float and compact BSpline transform interpolators).
    pub fn parse_interpolator_at(&self, index: u32) -> Option<Interpolator> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_interpolator_at(index)
    }

    /// The first `NiFloatData` block of the file: one float KeyGroup as the
    /// walker reads it, empty keys for a zero count.
    pub fn parse_float_data(&self) -> Option<FloatKeyGroup> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_float_data()
    }

    /// The first `NiPosData` block of the file: one Vector3 KeyGroup.
    pub fn parse_pos_data(&self) -> Option<Vector3KeyGroup> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_pos_data()
    }

    /// The first `NiBoolInterpolator` block of the file: pose value and data ref.
    pub fn parse_bool_interpolator(&self) -> Option<BoolInterpolator> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_bool_interpolator()
    }

    /// The first `NiBoolData` block of the file: one byte KeyGroup.
    pub fn parse_bool_data(&self) -> Option<BoolKeyGroup> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_bool_data()
    }

    /// The first `NiPoint3Interpolator` block of the file: pose value and data ref.
    pub fn parse_point3_interpolator(&self) -> Option<Point3Interpolator> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_point3_interpolator()
    }

    /// The first `NiBSplineTransformInterpolator` block of the file. Layout
    /// only: the stored pose and handles, no B-spline evaluation.
    pub fn parse_spline_transform_interpolator(&self) -> Option<BSplineTransformInterpolator> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_spline_transform_interpolator()
    }

    /// The first `NiBSplineCompFloatInterpolator` block of the file. Layout
    /// only: the stored value/handle/compact range, no B-spline evaluation.
    pub fn parse_spline_comp_float_interpolator(&self) -> Option<BSplineCompFloatInterpolator> {
        block::BlockReader::new(&self.data, &self.header, &self.walk, &self.nodes)
            .parse_spline_comp_float_interpolator()
    }

    /// Block count of the object array.
    pub fn block_count(&self) -> u32 {
        self.header.block_type_indices.len() as u32
    }

    /// Resolved type name of one block, empty when the index is out of range.
    pub fn block_type_name(&self, index: u32) -> String {
        self.header
            .block_type_indices
            .get(index as usize)
            .and_then(|type_index| self.header.block_type_names.get(*type_index as usize))
            .cloned()
            .unwrap_or_default()
    }

    /// True when any block of the file carries this type.
    pub fn has_block_type(&self, type_name: &str) -> bool {
        (0..self.block_count()).any(|index| self.block_type_name(index) == type_name)
    }

    /// File offset at which block 0 begins.
    pub fn block_data_offset(&self) -> usize {
        self.header.block_data_offset
    }

    /// Size of the resident file image.
    pub fn file_size(&self) -> usize {
        self.data.len()
    }

    /// Current read position, kept in step with the last phase that read.
    pub fn cursor(&self) -> usize {
        self.cursor
    }

    pub fn set_cursor(&mut self, offset: usize) {
        self.cursor = offset;
    }

    // -----------------------------------------------------------------
    // Block body walker
    // -----------------------------------------------------------------

    /// Re-run the walk on the resident file image. `parse_from_data` already
    /// does this once; calling it again is how the original API exposes the
    /// walker to callers that changed the cursor.
    pub fn walk_all_blocks(&mut self) -> Result<(), String> {
        let walker = Walker::new(
            &self.data,
            &mut self.header,
            &mut self.nodes,
            &mut self.walk,
        );
        let (cursor, result) = walker.run();
        self.cursor = cursor;
        result
    }

    pub fn are_blocks_walked(&self) -> bool {
        self.walk.walked
    }

    /// Per-block leading `u32` on 10.0.1.x / 10.1.0.x meshes, 4 or 0.
    pub fn block_prefix(&self) -> u32 {
        self.walk.block_prefix
    }

    /// The prefix this block type carries on this file's version.
    pub fn block_body_prefix(&self, type_name: &str) -> u32 {
        walk::block_body_prefix(self.header.version, self.walk.block_prefix, type_name)
    }

    /// Body start of a block, prefix included. Zero when out of range.
    pub fn block_body_offset(&self, index: u32) -> usize {
        self.walk.offsets.get(index as usize).copied().unwrap_or(0)
    }

    /// One past the last body byte of a block. Zero when out of range.
    pub fn block_body_end(&self, index: u32) -> usize {
        self.walk.ends.get(index as usize).copied().unwrap_or(0)
    }

    /// First field of a block body, past the per-block prefix.
    ///
    /// Returns `None` until the file has been walked: a walk that stopped early
    /// leaves partial ranges behind, and the original reader refuses to hand
    /// out any of them.
    pub fn locate_block_body(&self, index: u32) -> Option<usize> {
        // One locate rule for the whole crate: the geometry decoder, the skin
        // and collision readers and this accessor all go through here.
        walk::locate_block(&self.walk, &self.header, index)
    }

    /// Indices of every block of one type, in file order. Empty when the file
    /// has not been walked.
    pub fn find_blocks_of_type(&self, type_name: &str) -> Vec<u32> {
        if !self.walk.walked {
            return Vec::new();
        }
        (0..self.block_count())
            .filter(|index| self.block_type_name(*index) == type_name)
            .collect()
    }

    /// Human-readable reason the last walk stopped; empty when it succeeded.
    pub fn walk_error(&self) -> &str {
        &self.walk.error
    }

    /// Value count word of the file trailer.
    pub fn trailer_value_count(&self) -> u32 {
        self.walk.trailer_value_count
    }

    /// Tool data skipped before a repeated trailer.
    pub fn trailing_data_size(&self) -> usize {
        self.walk.trailing_data_size
    }

    // -----------------------------------------------------------------
    // Controller reference resolution
    // -----------------------------------------------------------------

    /// Fill every controlled block's resolved node index and clip, the port
    /// of `NIFParser::resolveControllerReferences` (orig_src/nif_parser.cpp:
    /// 3519-3543).
    ///
    /// `target_node_index` is checked against this file's block array: the
    /// original indexes its `nodes` vector, which `parseObjectArray` fills for
    /// every block (orig_src:311-319), so the original's null check cannot
    /// fail after a parse and collapses to this bounds check. In range,
    /// `resolved_bone_index` receives the target index verbatim — the
    /// original casts it to `int32_t`.
    /// `keyframe_data_index` selects from `keyframe_data`; in range the
    /// block's clip is replaced by [`KeyframeData::to_clip`] of that entry,
    /// out of range the block keeps the clip it had — both exactly as the
    /// original leaves them.
    ///
    /// The original's controlled-block reader never writes `target_node_index`
    /// (orig_src:3303-3316), so it resolves from its default until something
    /// else fills it; where the original intended the real node index to come
    /// from is RE task #145's question, not this function's.
    pub fn resolve_controller_references(
        &self,
        manager: &mut ControllerManager,
        keyframe_data: &[KeyframeData],
    ) {
        for sequence in &mut manager.sequences {
            for block in &mut sequence.controlled_blocks {
                if (block.target_node_index as usize) < self.nodes.len() {
                    block.resolved_bone_index = block.target_node_index as i32;
                }
                if let Some(data) = keyframe_data.get(block.keyframe_data_index as usize) {
                    block.clip = data.to_clip();
                }
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn sized(text: &str) -> Vec<u8> {
        let mut out = (text.len() as u32).to_le_bytes().to_vec();
        out.extend_from_slice(text.as_bytes());
        out
    }

    /// BzString: u8 length counting the terminating NUL, then the body.
    fn bz(text: &str) -> Vec<u8> {
        let mut out = vec![text.len() as u8 + 1];
        out.extend_from_slice(text.as_bytes());
        out.push(0);
        out
    }

    fn magic_line(text: &str) -> Vec<u8> {
        let mut out = text.as_bytes().to_vec();
        out.push(b'\n');
        out
    }

    /// Gamebryo header: version, optional endian byte, user version, block
    /// count, BS version, three script strings, type table, index array and the
    /// empty group tail.
    fn gamebryo_header(
        magic: &str,
        version: u32,
        user_version: u32,
        unknown: u32,
        type_names: &[&str],
        type_indices: &[u16],
    ) -> Vec<u8> {
        let mut out = magic_line(magic);
        out.extend_from_slice(&version.to_le_bytes());
        if version >= 0x1400_0000 {
            out.push(1); // endian byte
        }
        out.extend_from_slice(&user_version.to_le_bytes());
        out.extend_from_slice(&(type_indices.len() as u32).to_le_bytes());
        out.extend_from_slice(&unknown.to_le_bytes());
        out.extend_from_slice(&bz("ccafasso"));
        out.extend_from_slice(&bz(""));
        out.extend_from_slice(&bz(""));
        out.extend_from_slice(&(type_names.len() as u16).to_le_bytes());
        for name in type_names {
            out.extend_from_slice(&sized(name));
        }
        for index in type_indices {
            out.extend_from_slice(&index.to_le_bytes());
        }
        out.extend_from_slice(&0u32.to_le_bytes()); // numGroups
        out
    }

    /// Compact NetImmerse header: no endian byte, no user version, no script
    /// strings; the block count follows the version.
    fn netimmerse_header(
        magic: &str,
        version: u32,
        type_names: &[&str],
        type_indices: &[u16],
    ) -> Vec<u8> {
        let mut out = magic_line(magic);
        out.extend_from_slice(&version.to_le_bytes());
        out.extend_from_slice(&(type_indices.len() as u32).to_le_bytes());
        if version == 0x0A00_0102 {
            out.extend_from_slice(&5u32.to_le_bytes());
            out.extend_from_slice(&bz(""));
            out.extend_from_slice(&bz(""));
            out.extend_from_slice(&bz(""));
        }
        out.extend_from_slice(&(type_names.len() as u16).to_le_bytes());
        for name in type_names {
            out.extend_from_slice(&sized(name));
        }
        for index in type_indices {
            out.extend_from_slice(&index.to_le_bytes());
        }
        out.extend_from_slice(&0u32.to_le_bytes()); // numGroups
        out
    }

    /// Pre-5.0.0.1 header: version and block count, nothing else.
    fn pre5_header(magic: &str, version: u32, num_objects: u32) -> Vec<u8> {
        let mut out = magic_line(magic);
        out.extend_from_slice(&version.to_le_bytes());
        out.extend_from_slice(&num_objects.to_le_bytes());
        out
    }

    /// Assembles a file and remembers where every block body landed, which is
    /// what the walker's ranges are asserted against.
    struct Built {
        bytes: Vec<u8>,
        blocks: Vec<(usize, usize)>,
    }

    impl Built {
        fn with_header(header: Vec<u8>) -> Self {
            Self {
                bytes: header,
                blocks: Vec::new(),
            }
        }

        fn block(&mut self, body: Vec<u8>) {
            let start = self.bytes.len();
            self.bytes.extend_from_slice(&body);
            self.blocks.push((start, self.bytes.len()));
        }

        fn trailer(mut self, values: &[u32]) -> (Vec<u8>, Vec<(usize, usize)>) {
            self.bytes
                .extend_from_slice(&(values.len() as u32).to_le_bytes());
            for value in values {
                self.bytes.extend_from_slice(&value.to_le_bytes());
            }
            (self.bytes, self.blocks)
        }
    }

    /// NiNode body of a type-table file: name, extra data list, controller,
    /// flags, transform, properties, collision object and the two counts.
    fn ninode_table(name: &str) -> Vec<u8> {
        let mut body = sized(name);
        body.extend_from_slice(&0u32.to_le_bytes()); // extra data count
        body.extend_from_slice(&0xFFFF_FFFFu32.to_le_bytes()); // controller
        body.extend_from_slice(&0u16.to_le_bytes()); // flags
        body.extend_from_slice(&[0u8; 12]); // translation
        body.extend_from_slice(&[0u8; 36]); // rotation
        body.extend_from_slice(&1.0f32.to_le_bytes()); // scale
        body.extend_from_slice(&0u32.to_le_bytes()); // property count
        body.extend_from_slice(&0xFFFF_FFFFu32.to_le_bytes()); // collision object
        body.extend_from_slice(&0u32.to_le_bytes()); // child count
        body.extend_from_slice(&0u32.to_le_bytes()); // effect count
        body
    }

    /// NiNode body of a pre-5.0.0.1 file: inline type name, single extra data
    /// and controller refs, velocity, and a 32-bit bounding volume flag.
    fn ninode_legacy(name: &str) -> Vec<u8> {
        let mut body = sized("NiNode");
        body.extend_from_slice(&sized(name));
        body.extend_from_slice(&0xFFFF_FFFFu32.to_le_bytes()); // extra data
        body.extend_from_slice(&0xFFFF_FFFFu32.to_le_bytes()); // controller
        body.extend_from_slice(&0u16.to_le_bytes()); // flags
        body.extend_from_slice(&[0u8; 12]); // translation
        body.extend_from_slice(&[0u8; 36]); // rotation
        body.extend_from_slice(&1.0f32.to_le_bytes()); // scale
        body.extend_from_slice(&[0u8; 12]); // velocity
        body.extend_from_slice(&0u32.to_le_bytes()); // property count
        body.extend_from_slice(&0u32.to_le_bytes()); // has bounding volume
        body.extend_from_slice(&0u32.to_le_bytes()); // child count
        body.extend_from_slice(&0u32.to_le_bytes()); // effect count
        body
    }

    fn bhk_sphere() -> Vec<u8> {
        let mut body = 0u32.to_le_bytes().to_vec(); // material
        body.extend_from_slice(&1.0f32.to_le_bytes()); // radius
        body
    }

    /// bhkMeshShape body (10.0.1.0 only, nif.xml:3179): Unknown 01 (2 u32),
    /// Radius, Unknown 02 (2 u32), Scale (hkVector4), Num Shape Properties,
    /// the 12-byte properties, Unknown 03 (3 u32), Num Strips Data, refs.
    /// The block reads its own eight leading bytes, so it is NOT `prefixed`.
    fn bhk_mesh_shape() -> Vec<u8> {
        let mut body = Vec::new();
        body.extend_from_slice(&0u32.to_le_bytes()); // Unknown 01[0]
        body.extend_from_slice(&0u32.to_le_bytes()); // Unknown 01[1]
        body.extend_from_slice(&0.1f32.to_le_bytes()); // Radius
        body.extend_from_slice(&0u32.to_le_bytes()); // Unknown 02[0]
        body.extend_from_slice(&0u32.to_le_bytes()); // Unknown 02[1]
        body.extend_from_slice(&[0u8; 16]); // Scale (hkVector4)
        body.extend_from_slice(&1u32.to_le_bytes()); // Num Shape Properties
        body.extend_from_slice(&[0u8; 12]); // Shape Properties[0]
        body.extend_from_slice(&[0u8; 12]); // Unknown 03
        body.extend_from_slice(&1u32.to_le_bytes()); // Num Strips Data
        body.extend_from_slice(&1u32.to_le_bytes()); // Strips Data[0]
        body
    }

    /// A body as the 10.0.1.x / 10.1.0.x walker expects it: one leading zero
    /// word in front of the record.
    fn prefixed(mut body: Vec<u8>) -> Vec<u8> {
        let mut out = 0u32.to_le_bytes().to_vec();
        out.append(&mut body);
        out
    }

    /// bhkCollisionObject is the documented exception: it starts straight at
    /// its Target reference, prefix or no prefix.
    fn bhk_collision_object() -> Vec<u8> {
        let mut body = 0xFFFF_FFFFu32.to_le_bytes().to_vec(); // target
        body.extend_from_slice(&0u16.to_le_bytes()); // flags
        body.extend_from_slice(&0u32.to_le_bytes()); // body
        body
    }

    fn push_u16(out: &mut Vec<u8>, value: u16) {
        out.extend_from_slice(&value.to_le_bytes());
    }

    fn push_u32(out: &mut Vec<u8>, value: u32) {
        out.extend_from_slice(&value.to_le_bytes());
    }

    fn push_f32(out: &mut Vec<u8>, value: f32) {
        out.extend_from_slice(&value.to_le_bytes());
    }

    /// NiTriShape / NiTriStrips scene block of a type-table file: name, extra
    /// data, controller, flags, transform, properties, collision object, then
    /// the data / skin / shader fields of NiGeometry.
    ///
    /// The transform is fixed so the decode tests can assert it: translation
    /// (1, 2, 3), identity rotation, scale 2.
    fn shape_body(name: &str, data_ref: u32, property_refs: &[u32]) -> Vec<u8> {
        let mut body = sized(name);
        push_u32(&mut body, 0); // extra data count
        push_u32(&mut body, 0xFFFF_FFFF); // controller
        push_u16(&mut body, 0); // flags
        for value in [1.0, 2.0, 3.0] {
            push_f32(&mut body, value); // translation
        }
        for value in [1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0] {
            push_f32(&mut body, value); // rotation
        }
        push_f32(&mut body, 2.0); // scale
        push_u32(&mut body, property_refs.len() as u32);
        for property_ref in property_refs {
            push_u32(&mut body, *property_ref);
        }
        push_u32(&mut body, 0xFFFF_FFFF); // collision object
        push_u32(&mut body, data_ref);
        push_u32(&mut body, 0xFFFF_FFFF); // skin instance
        body.push(0); // no shader
        body
    }

    /// Shared NiGeometryData header: group id, vertex counts and flags, the
    /// optional vertex arrays, the bounding sphere and the UV set count.
    fn shape_data_header(
        body: &mut Vec<u8>,
        vertices: &[[f32; 3]],
        normals: Option<&[[f32; 3]]>,
        colors: Option<&[[f32; 4]]>,
        uvs: Option<&[[f32; 2]]>,
    ) {
        push_u32(body, 0); // group id (since 10.1.0.114)
        push_u16(body, vertices.len() as u16);
        body.push(0); // keep flags
        body.push(0); // compress flags
        body.push(1); // has vertices
        for vertex in vertices {
            for value in vertex {
                push_f32(body, *value);
            }
        }
        push_u16(body, if uvs.is_some() { 1 } else { 0 }); // data flags: one UV set
        body.push(if normals.is_some() { 1 } else { 0 });
        if let Some(list) = normals {
            for normal in list {
                for value in normal {
                    push_f32(body, *value);
                }
            }
        }
        body.extend_from_slice(&[0u8; 16]); // bounding sphere
        body.push(if colors.is_some() { 1 } else { 0 });
        if let Some(list) = colors {
            for color in list {
                for value in color {
                    push_f32(body, *value);
                }
            }
        }
        if let Some(list) = uvs {
            for uv in list {
                for value in uv {
                    push_f32(body, *value);
                }
            }
        }
        push_u16(body, 0); // consistency flags
        push_u32(body, 0); // additional data (since 20.0.0.4)
    }

    /// NiTriShapeData payload: the shared header plus the triangle tail.
    fn shape_data_body(
        vertices: &[[f32; 3]],
        normals: Option<&[[f32; 3]]>,
        colors: Option<&[[f32; 4]]>,
        uvs: Option<&[[f32; 2]]>,
        triangles: &[[u16; 3]],
    ) -> Vec<u8> {
        let mut body = Vec::new();
        shape_data_header(&mut body, vertices, normals, colors, uvs);
        push_u16(&mut body, triangles.len() as u16);
        push_u32(&mut body, triangles.len() as u32 * 3); // num triangle points
        body.push(1); // has triangles (since 10.1.0.0)
        for triangle in triangles {
            for index in triangle {
                push_u16(&mut body, *index);
            }
        }
        push_u16(&mut body, 0); // match groups
        body
    }

    /// NiTriStripsData payload: the shared header plus the strip tail.
    fn strips_data_body(
        vertices: &[[f32; 3]],
        uvs: Option<&[[f32; 2]]>,
        strip_lengths: &[u16],
        points: &[u16],
        num_triangles: u16,
    ) -> Vec<u8> {
        let mut body = Vec::new();
        shape_data_header(&mut body, vertices, None, None, uvs);
        push_u16(&mut body, num_triangles);
        push_u16(&mut body, strip_lengths.len() as u16);
        for length in strip_lengths {
            push_u16(&mut body, *length);
        }
        body.push(1); // has points (since 10.1.0.03)
        for point in points {
            push_u16(&mut body, *point);
        }
        body
    }

    /// NiTexturingProperty with a single base texture slot pointing at
    /// `source_ref`. Its TexDesc is what the walker measures and the resolver
    /// reads the first field of.
    fn texturing_property_body(source_ref: u32) -> Vec<u8> {
        let mut body = sized("");
        push_u32(&mut body, 0); // extra data count
        push_u32(&mut body, 0xFFFF_FFFF); // controller
        push_u32(&mut body, 0); // apply mode
        push_u32(&mut body, 1); // texture count
        body.push(1); // base texture present
        push_u32(&mut body, source_ref); // TexDesc: source
        push_u32(&mut body, 0); // clamp mode
        push_u32(&mut body, 0); // filter mode
        push_u32(&mut body, 0); // uv set
        body.push(0); // no texture transform
        for _ in 0..4 {
            body.push(0); // slots 1..5 absent
        }
        push_u32(&mut body, 0); // shader texture count
        body
    }

    /// NiSourceTexture holding an external path. The backslashes are what
    /// retail archives store and what the resolver normalises away.
    fn source_texture_body(path: &str) -> Vec<u8> {
        let mut body = sized("");
        push_u32(&mut body, 0); // extra data count
        push_u32(&mut body, 0xFFFF_FFFF); // controller
        body.push(1); // use external
        body.extend_from_slice(&sized(path));
        push_u32(&mut body, 0xFFFF_FFFF); // pixel data
        body.extend_from_slice(&[0u8; 12]); // format prefs
        body.push(0); // is static
        body.push(0); // direct render (since 10.1.0.103)
        body
    }

    /// NiTexturingProperty that declares no texture slots at all, so the
    /// resolver stops at the texture count.
    fn empty_texturing_property_body() -> Vec<u8> {
        let mut body = sized("");
        push_u32(&mut body, 0); // extra data count
        push_u32(&mut body, 0xFFFF_FFFF); // controller
        push_u32(&mut body, 0); // apply mode
        push_u32(&mut body, 0); // texture count
        for _ in 0..5 {
            body.push(0); // the walker reads all five slot flags regardless
        }
        push_u32(&mut body, 0); // shader texture count
        body
    }

    fn parse(bytes: &[u8]) -> NifParser {
        let mut parser = NifParser::new();
        parser.parse_from_data(bytes).expect("fixture parses");
        parser
    }

    #[test]
    fn gamebryo_20_header_and_block_walk() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode", "bhkSphereShape"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        let header_len = built.bytes.len();
        built.block(ninode_table("Scene"));
        built.block(bhk_sphere());
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        let header = parser.header();
        assert_eq!(header.version, 0x1400_0005);
        assert!(header.has_endian_byte);
        assert_eq!(header.endian, 1);
        assert!(!header.legacy_net_immerse);
        assert!(header.has_block_type_table);
        assert_eq!(header.user_version, 11);
        assert_eq!(header.unknown_field, 11);
        assert_eq!(header.creator, "ccafasso");
        assert_eq!(header.num_objects, 2);
        assert_eq!(header.num_groups, 0);
        assert_eq!(header.block_type_names, vec!["NiNode", "bhkSphereShape"]);
        assert_eq!(header.block_data_offset, header_len);

        assert_eq!(parser.block_count(), 2);
        assert_eq!(parser.nodes().len(), 2);
        assert_eq!(parser.nodes()[0].name, "Scene");
        assert_eq!(parser.nodes()[0].block_type_name, "NiNode");
        assert_eq!(parser.nodes()[1].block_type_name, "bhkSphereShape");
        assert_eq!(parser.root_node_indices(), &[0, 1]);
        assert_eq!(parser.node_by_name("Scene").unwrap().node_index, 0);

        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.walk_error(), "");
        assert_eq!(parser.block_prefix(), 0);
        assert_eq!(parser.block_body_offset(0), blocks[0].0);
        assert_eq!(parser.block_body_end(0), blocks[0].1);
        assert_eq!(parser.block_body_offset(1), blocks[1].0);
        assert_eq!(parser.block_body_end(1), blocks[1].1);
        assert_eq!(parser.locate_block_body(0), Some(blocks[0].0));
        assert_eq!(parser.locate_block_body(1), Some(blocks[1].0));
        assert_eq!(parser.find_blocks_of_type("bhkSphereShape"), vec![1]);
        assert!(parser.has_block_type("NiNode"));
        assert!(!parser.has_block_type("NiCamera"));
        assert_eq!(parser.trailer_value_count(), 1);
        assert_eq!(parser.trailing_data_size(), 0);
        assert_eq!(parser.cursor(), bytes.len());
        assert_eq!(parser.file_size(), bytes.len());
        // Neither block is a mesh, so nothing is decoded.
        assert!(parser.extract_all_geometry().is_empty());
    }

    #[test]
    fn gamebryo_10_2_header_has_no_endian_byte_and_no_prefix() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 10.2.0.0",
            0x0A02_0000,
            0,
            6,
            &["NiNode", "bhkSphereShape"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(bhk_sphere());
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(!parser.header().has_endian_byte);
        assert_eq!(parser.header().endian, 0);
        assert_eq!(parser.header().unknown_field, 6);
        assert_eq!(parser.block_prefix(), 0);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_offset(0), blocks[0].0);
        assert_eq!(parser.block_body_end(1), blocks[1].1);
        assert_eq!(parser.nodes()[0].name, "Root");
    }

    #[test]
    fn gamebryo_10_1_prefixes_every_body_and_is_skipped_by_locate() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 10.1.0.106",
            0x0A01_006A,
            0,
            5,
            &["NiNode", "bhkSphereShape"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(prefixed(ninode_table("Scene")));
        built.block(prefixed(bhk_sphere()));
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(!parser.header().has_endian_byte);
        assert_eq!(parser.block_prefix(), 4);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_offset(0), blocks[0].0);
        assert_eq!(parser.block_body_end(1), blocks[1].1);
        // locate() points at the first field, past the leading word.
        assert_eq!(parser.locate_block_body(0), Some(blocks[0].0 + 4));
        assert_eq!(parser.locate_block_body(1), Some(blocks[1].0 + 4));
        assert_eq!(parser.block_body_prefix("NiNode"), 4);
        // The object-name read in parseObjectArray does not skip the per-block
        // prefix, so a prefixed stream reads the zero word as an empty name —
        // the original parser reports the same empty root name.
        assert_eq!(parser.nodes()[0].name, "");
    }

    #[test]
    fn netimmerse_header_reads_the_block_count_straight_after_the_version() {
        let header = netimmerse_header(
            "NetImmerse File Format, Version 10.0.1.0",
            0x0A00_0100,
            &["NiNode", "bhkSphereShape"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(prefixed(ninode_table("Legacy")));
        built.block(prefixed(bhk_sphere()));
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        let header = parser.header();
        assert!(header.legacy_net_immerse);
        assert!(!header.has_endian_byte);
        assert_eq!(header.user_version, 0);
        assert_eq!(header.unknown_field, 0);
        assert_eq!(header.creator, "");
        assert_eq!(header.num_objects, 2);
        // 10.0.1.0 sits inside the prefixed window.
        assert_eq!(parser.block_prefix(), 4);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_offset(0), blocks[0].0);
        assert_eq!(parser.block_body_end(1), blocks[1].1);
        // The name read does not skip the per-block prefix, so the root name
        // comes back empty on this family, exactly as the C++ parser reports it.
        assert_eq!(parser.nodes()[0].name, "");
    }

    #[test]
    fn mesh_shape_reads_the_ten_bit_layout_and_keeps_the_strips_refs() {
        let header = netimmerse_header(
            "NetImmerse File Format, Version 10.0.1.0",
            0x0A00_0100,
            &["NiNode", "bhkMeshShape"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(prefixed(ninode_table("Door")));
        built.block(bhk_mesh_shape());
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        // bhkMeshShape reads its own leading words, so the walker must consume
        // the body exactly, with no per-block prefix in front of it.
        assert_eq!(parser.block_body_offset(1), blocks[1].0);
        assert_eq!(parser.block_body_end(1), blocks[1].1);

        let (shape, complete) = parser.parse_shape().expect("the file carries a mesh shape");
        assert!(complete);
        assert_eq!(shape.shape_type, ShapeType::TriMesh);
        assert_eq!(shape.radius.to_bits(), 0x3DCC_CCCD);
        assert_eq!(shape.strips_data_refs, vec![1]);
        // The strip vertices live in the separate NiTriStripsData block.
        assert!(shape.vertices.is_empty());
        assert!(shape.triangles.is_empty());
    }

    #[test]
    fn mesh_shape_is_rejected_on_modern_headers() {
        // nif.xml only declares bhkMeshShape for 10.0.1.0. A later header that
        // still names the type must not be read with the legacy layout: the
        // read fails instead of reporting garbage fields.
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "bhkMeshShape"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Modern"));
        built.block(bhk_mesh_shape());
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_offset(1), blocks[1].0);
        assert_eq!(parser.block_body_end(1), blocks[1].1);

        let (shape, complete) = parser
            .parse_shape()
            .expect("the block name is still found");
        assert!(!complete, "the 10.0.1.0-only read must not succeed here");
        assert_eq!(shape.shape_type, ShapeType::None);
        assert!(shape.strips_data_refs.is_empty());
    }

    #[test]
    fn netimmerse_10_0_1_2_carries_the_bethesda_stream_header() {
        let header = netimmerse_header(
            "NetImmerse File Format, Version 10.0.1.2",
            0x0A00_0102,
            &["NiNode"],
            &[0],
        );
        let mut built = Built::with_header(header);
        built.block(prefixed(ninode_table("Streamed")));
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        let header = parser.header();
        assert!(header.legacy_net_immerse);
        // The single NetImmerse version that carries the BS stream header: one
        // unknown uint followed by three byte strings.
        assert_eq!(header.unknown_field, 5);
        assert_eq!(header.num_objects, 1);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_offset(0), blocks[0].0);
        assert_eq!(parser.block_body_end(0), blocks[0].1);
    }

    #[test]
    fn pre_five_header_builds_its_type_table_from_inline_names() {
        let header = pre5_header("Gamebryo File Format, Version 4.0.0.2", 0x0400_0002, 2);
        let mut built = Built::with_header(header);
        built.block(ninode_legacy("Marker"));
        // Every block of a pre-5.0.0.1 mesh opens with its own type name.
        let mut sphere = sized("bhkSphereShape");
        sphere.extend_from_slice(&bhk_sphere());
        built.block(sphere);
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        let header = parser.header();
        assert!(!header.has_block_type_table);
        assert_eq!(header.num_objects, 2);
        assert_eq!(header.num_groups, 0);
        // The header itself carries no type table; the walk below rebuilds it.

        assert_eq!(parser.block_type_name(0), "NiNode");
        assert_eq!(parser.nodes()[0].name, "Marker");

        // The walk rebuilds the table from each block's inline type name.
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_type_name(0), "NiNode");
        assert_eq!(parser.block_type_name(1), "bhkSphereShape");
        assert_eq!(parser.block_prefix(), 0);
        assert_eq!(parser.block_body_offset(0), blocks[0].0);
        assert_eq!(parser.block_body_end(1), blocks[1].1);
        assert_eq!(parser.find_blocks_of_type("bhkSphereShape"), vec![1]);
    }

    #[test]
    fn collision_objects_opt_out_of_the_ten_bit_prefix() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 10.1.0.106",
            0x0A01_006A,
            0,
            5,
            &["bhkCollisionObject"],
            &[0],
        );
        let mut built = Built::with_header(header);
        built.block(bhk_collision_object()); // no leading word on purpose
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert_eq!(parser.block_prefix(), 4);
        assert_eq!(parser.block_body_prefix("bhkCollisionObject"), 0);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_offset(0), blocks[0].0);
        assert_eq!(parser.block_body_end(0), blocks[0].1);
        assert_eq!(parser.locate_block_body(0), Some(blocks[0].0));
        // Block 0 is not a NiObjectNET type, so it carries no object name.
        assert_eq!(parser.nodes()[0].name, "");
    }

    #[test]
    fn trailer_with_repeated_terminator_accepts_trailing_tool_data() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode"],
            &[0],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Scene"));
        let (mut bytes, _) = built.trailer(&[0]);

        bytes.extend_from_slice(&[0xAA; 12]); // tool data between the trailers
        bytes.extend_from_slice(&1u32.to_le_bytes()); // repeated value count
        bytes.extend_from_slice(&0u32.to_le_bytes());

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.trailer_value_count(), 1);
        // Everything between the first trailer and the end of file counts as
        // trailing data: the tool data plus the repeated trailer itself.
        assert_eq!(parser.trailing_data_size(), 20);
        assert_eq!(parser.cursor(), bytes.len());
    }

    #[test]
    fn trailer_without_repeated_terminator_fails_the_walk() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode"],
            &[0],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Scene"));
        let (mut bytes, _) = built.trailer(&[0]);
        bytes.extend_from_slice(&[0xAA; 12]);

        // The parse itself still succeeds: a failed walk only disables the
        // block-anchored readers.
        let parser = parse(&bytes);
        assert!(!parser.are_blocks_walked());
        assert!(parser.walk_error().starts_with("unrecognised file trailer"));
        assert_eq!(parser.trailing_data_size(), 0);
        assert_eq!(parser.find_blocks_of_type("NiNode"), Vec::<u32>::new());
    }

    #[test]
    fn unknown_block_type_stops_the_walk_but_not_the_parse() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode", "MysteryBlock"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Scene"));
        built.block(vec![1, 2, 3, 4]);
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(!parser.are_blocks_walked());
        assert_eq!(parser.walk_error(), "cannot measure block 1 (MysteryBlock)");
        assert_eq!(parser.nodes()[0].name, "Scene");
        // Block 0 was measured before the walk stopped, but a failed walk
        // hands out no block-anchored reads at all.
        assert!(parser.locate_block_body(0).is_none());
        assert_eq!(parser.find_blocks_of_type("NiNode"), Vec::<u32>::new());
    }

    #[test]
    fn empty_buffer_is_rejected() {
        let mut parser = NifParser::new();
        assert_eq!(parser.parse_from_data(&[]), Err(NifError::Empty));
    }

    #[test]
    fn non_nif_magic_is_rejected() {
        let mut bytes = magic_line("Not a NIF file");
        bytes.extend_from_slice(&0x1400_0005u32.to_le_bytes());
        let mut parser = NifParser::new();
        assert_eq!(parser.parse_from_data(&bytes), Err(NifError::BadMagic));
    }

    #[test]
    fn truncated_header_is_rejected() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode", "bhkSphereShape"],
            &[0, 1],
        );
        let bytes = &header[..header.len() - 3];
        let mut parser = NifParser::new();
        assert!(matches!(
            parser.parse_from_data(bytes),
            Err(NifError::Corrupt) | Err(NifError::Truncated)
        ));
    }

    #[test]
    fn out_of_range_block_type_index_is_rejected() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode"],
            &[0, 5],
        );
        let mut parser = NifParser::new();
        assert_eq!(parser.parse_from_data(&header), Err(NifError::Corrupt));
    }

    #[test]
    fn zero_block_count_is_rejected() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode"],
            &[],
        );
        let mut parser = NifParser::new();
        assert_eq!(parser.parse_from_data(&header), Err(NifError::Corrupt));
    }

    #[test]
    fn walking_a_second_file_clears_the_first_files_ranges() {
        let good = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode"],
            &[0],
        );
        let mut built = Built::with_header(good);
        built.block(ninode_table("Scene"));
        let (good_bytes, _) = built.trailer(&[0]);
        let parser = parse(&good_bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_ne!(parser.block_body_offset(0), 0);

        // A file whose walk fails before the first block must not keep the
        // previous file's ranges visible.
        let bad = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["MysteryBlock"],
            &[0],
        );
        let mut built = Built::with_header(bad);
        built.block(vec![1, 2, 3, 4]);
        let (bad_bytes, _) = built.trailer(&[0]);

        let parser = parse(&bad_bytes);
        assert!(!parser.are_blocks_walked());
        assert_eq!(parser.walk_error(), "cannot measure block 0 (MysteryBlock)");
        assert_eq!(parser.block_body_offset(0), 0);
        assert!(parser.locate_block_body(0).is_none());
    }

    // -----------------------------------------------------------------
    // N2: geometry decode
    // -----------------------------------------------------------------

    #[test]
    fn shape_data_decodes_vertices_colors_uvs_and_triangles() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiTriShape", "NiTriShapeData"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(shape_body("Tri", 1, &[]));
        built.block(shape_data_body(
            &[[0.0, 0.0, 0.0], [1.0, 0.0, 0.0], [0.0, 1.0, 0.0]],
            Some(&[[0.0, 0.0, 1.0], [0.0, 0.0, 1.0], [0.0, 0.0, 1.0]]),
            Some(&[
                [1.0, 0.0, 0.0, 1.0],
                [0.0, 1.0, 0.0, 1.0],
                [0.0, 0.0, 1.0, 0.5],
            ]),
            Some(&[[0.0, 0.0], [1.0, 0.0], [0.0, 1.0]]),
            &[[0, 1, 2]],
        ));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());

        let shape = &parser.nodes()[0];
        assert_eq!(shape.name, "Tri");
        assert!(shape.has_geometry);
        let geometry = shape.geometry.as_ref().expect("shape carries a mesh");

        assert_eq!(
            geometry.vertices,
            vec![
                Vector3 {
                    x: 0.0,
                    y: 0.0,
                    z: 0.0
                },
                Vector3 {
                    x: 1.0,
                    y: 0.0,
                    z: 0.0
                },
                Vector3 {
                    x: 0.0,
                    y: 1.0,
                    z: 0.0
                },
            ]
        );
        assert_eq!(
            geometry.normals,
            vec![
                Vector3 {
                    x: 0.0,
                    y: 0.0,
                    z: 1.0
                },
                Vector3 {
                    x: 0.0,
                    y: 0.0,
                    z: 1.0
                },
                Vector3 {
                    x: 0.0,
                    y: 0.0,
                    z: 1.0
                },
            ]
        );
        assert_eq!(
            geometry.colors,
            vec![
                Vector4 {
                    x: 1.0,
                    y: 0.0,
                    z: 0.0,
                    w: 1.0
                },
                Vector4 {
                    x: 0.0,
                    y: 1.0,
                    z: 0.0,
                    w: 1.0
                },
                Vector4 {
                    x: 0.0,
                    y: 0.0,
                    z: 1.0,
                    w: 0.5
                },
            ]
        );
        assert_eq!(
            geometry.tex_coords,
            vec![[0.0, 0.0], [1.0, 0.0], [0.0, 1.0]]
        );
        assert_eq!(geometry.triangles, vec![[0u16, 1, 2]]);

        // NiAVObject transform, read past the two flag bytes.
        assert_eq!(
            geometry.transform.translation,
            Vector3 {
                x: 1.0,
                y: 2.0,
                z: 3.0
            }
        );
        assert_eq!(geometry.transform.scale, 2.0);
        assert_eq!(geometry.transform.rotation, Matrix3x3::default());

        // No properties were attached.
        assert_eq!(geometry.material_property_index, u32::MAX);
        assert_eq!(geometry.texturing_property_index, u32::MAX);
        assert_eq!(geometry.diffuse_texture, "");

        // The data block itself is not a mesh node.
        assert!(!parser.nodes()[1].has_geometry);

        let all = parser.extract_all_geometry();
        assert_eq!(all.len(), 1);
        assert_eq!(all[0], *geometry);
    }

    #[test]
    fn tri_strips_expand_into_alternately_wound_triangles() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiTriStrips", "NiTriStripsData"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(shape_body("Strip", 1, &[]));
        built.block(strips_data_body(
            &[
                [0.0, 0.0, 0.0],
                [1.0, 0.0, 0.0],
                [1.0, 1.0, 0.0],
                [0.0, 1.0, 0.0],
            ],
            Some(&[[0.0, 0.0], [1.0, 0.0], [1.0, 1.0], [0.0, 1.0]]),
            &[4],
            &[0, 1, 2, 3],
            0,
        ));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());

        let shape = &parser.nodes()[0];
        assert!(shape.has_geometry);
        let geometry = shape.geometry.as_ref().expect("shape carries a mesh");
        assert_eq!(geometry.vertices.len(), 4);
        assert_eq!(geometry.tex_coords.len(), 4);
        assert_eq!(geometry.triangles, vec![[0u16, 1, 2], [2, 1, 3]]);
        assert_eq!(parser.extract_all_geometry().len(), 1);
    }

    #[test]
    fn tri_strips_data_decodes_the_raw_payload_before_expansion() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiTriStripsData"],
            &[0],
        );
        let body = strips_data_body(
            &[[0.0, 0.0, 0.0], [1.0, 0.0, 0.0], [1.0, 1.0, 0.0]],
            Some(&[[0.0, 0.0], [1.0, 0.0], [1.0, 1.0]]),
            &[3],
            &[0, 1, 2],
            1,
        );
        let body_len = body.len() as u32;
        let mut built = Built::with_header(header);
        built.block(body);
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        let data = parser
            .parse_tri_strips_data(0)
            .expect("the block is a NiTriStripsData");

        // The measured body size is what the oracle prints (past the prefix;
        // this header has none).
        assert_eq!(data.body_size, body_len);
        assert_eq!(data.body_size as usize, ranges[0].1 - ranges[0].0);
        assert_eq!(data.vertex_count, 3);
        assert_eq!(data.vertices.len(), 3);
        assert_eq!(data.triangle_count, 1);
        // Raw strips stay as stored: one strip of three points.
        assert_eq!(data.strip_lengths, vec![3]);
        assert_eq!(data.strip_points, vec![0, 1, 2]);
        // A data block alone is not a mesh node.
        assert!(parser.nodes()[0].geometry.is_none());
        // A block of another type is rejected rather than decoded.
        assert!(parser.parse_tri_strips_data(1).is_none());
    }

    /// hkPackedNiTriStripsData body (20.0.0.5): Num Triangles, the triangles
    /// (Triangle = 3 u16 + Welding Info u16 + the 12-byte normal nif.xml drops
    /// after 20.0.0.5), Num Vertices and the vertices. Two triangles and four
    /// vertices measure 96 bytes, matching the walker's Shivering Isles note.
    fn hk_packed_ni_tri_strips_data() -> Vec<u8> {
        let mut body = Vec::new();
        push_u32(&mut body, 2); // Num Triangles
        for _ in 0..2 {
            for corner in [0u16, 1, 2] {
                push_u16(&mut body, corner);
            }
            push_u16(&mut body, 0); // Welding Info
            body.extend_from_slice(&[0u8; 12]); // Triangle normal
        }
        push_u32(&mut body, 4); // Num Vertices
        for vertex in [
            [0.0f32, 0.0, 0.0],
            [1.0, 0.0, 0.0],
            [1.0, 1.0, 0.0],
            [0.0, 1.0, 0.0],
        ] {
            for value in vertex {
                push_f32(&mut body, value);
            }
        }
        body
    }

    /// bhkPackedNiTriStripsShape body (20.0.0.5): Num Sub Shapes, the
    /// hkSubPartData records, User Data, Unused 01, Radius, Unused 02, Scale,
    /// Radius Copy, Scale Copy and the Data reference. One sub shape measures
    /// 70 bytes, matching the walker's Shivering Isles note.
    fn bhk_packed_ni_tri_strips_shape(data_ref: u32) -> Vec<u8> {
        let mut body = Vec::new();
        push_u16(&mut body, 1); // Num Sub Shapes
        body.extend_from_slice(&[0u8; 12]); // hkSubPartData[0]
        push_u32(&mut body, 0); // User Data
        body.extend_from_slice(&[0u8; 4]); // Unused 01
        push_f32(&mut body, 0.1); // Radius
        body.extend_from_slice(&[0u8; 4]); // Unused 02
        body.extend_from_slice(&[0u8; 16]); // Scale
        push_f32(&mut body, 0.1); // Radius Copy
        body.extend_from_slice(&[0u8; 16]); // Scale Copy
        push_u32(&mut body, data_ref); // Data
        body
    }

    #[test]
    fn packed_ni_tri_strips_blocks_walk_but_their_shape_is_not_read() {
        // No shipped fixture carries these blocks, so the walker's measured
        // sizes (ruinsonroomfloora01, Shivering Isles 20.0.0.5) are pinned with
        // synthetic bytes. The original reader only measures them and refuses
        // the shape read, so the Rust reader must fail the same way.
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["hkPackedNiTriStripsData", "bhkPackedNiTriStripsShape"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(hk_packed_ni_tri_strips_data());
        built.block(bhk_packed_ni_tri_strips_shape(0));
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_end(0) - parser.block_body_offset(0), 96);
        assert_eq!(blocks[0].1 - blocks[0].0, 96);
        assert_eq!(parser.block_body_end(1) - parser.block_body_offset(1), 70);
        assert_eq!(blocks[1].1 - blocks[1].0, 70);

        let mut reader = super::block::BlockReader::new(
            &parser.data,
            &parser.header,
            &parser.walk,
            &parser.nodes,
        );
        let (shape, complete) = reader
            .parse_shape_at(1)
            .expect("the block name is still found");
        assert!(!complete, "the packed shape has no reader on either side");
        assert_eq!(shape.shape_type, ShapeType::None);
    }

    #[test]
    fn tri_strips_data_keeps_the_sixty_four_and_sixty_five_element_arrays() {
        // The oracle's window is 64: at or below it every element is printed,
        // above it only the first and last 16 plus a SHA-1. Both sides share the
        // window, so the boundary is really about the reader keeping the arrays
        // whole — pin it on either side of 64.
        for count in [64usize, 65usize] {
            let vertices: Vec<[f32; 3]> = (0..count)
                .map(|i| [i as f32, (i * 2) as f32, 0.0])
                .collect();
            let points: Vec<u16> = (0..count as u16).collect();
            let header = gamebryo_header(
                "Gamebryo File Format, Version 20.0.0.5",
                0x1400_0005,
                11,
                11,
                &["NiTriStripsData"],
                &[0],
            );
            let body = strips_data_body(
                &vertices,
                None,
                &[count as u16],
                &points,
                count as u16 - 2,
            );
            let mut built = Built::with_header(header);
            built.block(body);
            let (bytes, _ranges) = built.trailer(&[0]);

            let parser = parse(&bytes);
            assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
            let data = parser
                .parse_tri_strips_data(0)
                .expect("the block is a NiTriStripsData");
            assert_eq!(data.vertex_count, count as u32);
            assert_eq!(data.vertices.len(), count);
            assert_eq!(data.strip_lengths, vec![count as u16]);
            assert_eq!(data.strip_points.len(), count);
            assert_eq!(data.strip_points[0], 0);
            assert_eq!(data.strip_points[count - 1], count as u16 - 1);
        }
    }

    #[test]
    fn transform_shape_reads_the_ref_from_the_prefix_on_legacy_headers() {
        // 10.0.1.0 keeps the wrapped shape reference in the per-block prefix and
        // HavokMaterial's 4-byte Unknown Int in the body: 4 + 8 + 4 + 8 + 64.
        let header = netimmerse_header(
            "NetImmerse File Format, Version 10.0.1.0",
            0x0A00_0100,
            &["bhkTransformShape"],
            &[0],
        );
        let mut body = 0u32.to_le_bytes().to_vec(); // prefix: the Shape reference
        body.extend_from_slice(&[0u8; 8]); // HavokMaterial
        body.extend_from_slice(&0.25f32.to_le_bytes()); // Radius
        body.extend_from_slice(&[0u8; 8]); // Unused 01
        body.extend_from_slice(&[0u8; 64]); // Transform
        assert_eq!(body.len(), 88);

        let mut built = Built::with_header(header);
        built.block(body);
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_end(0) - parser.block_body_offset(0), 88);
        assert_eq!(blocks[0].1 - blocks[0].0, 88);

        let mut reader = super::block::BlockReader::new(
            &parser.data,
            &parser.header,
            &parser.walk,
            &parser.nodes,
        );
        let (shape, complete) = reader.parse_shape_at(0).expect("block 0 is a transform shape");
        assert!(complete);
        assert_eq!(shape.shape_type, ShapeType::Transform);
        assert_eq!(shape.child_shape_ref, 0);
        assert_eq!(shape.radius, 0.25);
    }

    #[test]
    fn transform_shape_keeps_the_prefix_material_width_on_10_1_0_x() {
        // 10.1.0.x is still a prefix family: the walker steps over the leading
        // word (the Shape reference) and the body keeps the 8-byte material,
        // so the block measures 88 bytes like 10.0.1.x.
        let header = netimmerse_header(
            "NetImmerse File Format, Version 10.1.0.0",
            0x0A01_0000,
            &["bhkTransformShape"],
            &[0],
        );
        let mut body = 7u32.to_le_bytes().to_vec(); // prefix: the Shape reference
        body.extend_from_slice(&[0u8; 8]); // HavokMaterial
        body.extend_from_slice(&0.75f32.to_le_bytes()); // Radius
        body.extend_from_slice(&[0u8; 8]); // Unused 01
        body.extend_from_slice(&[0u8; 64]); // Transform
        assert_eq!(body.len(), 88);

        let mut built = Built::with_header(header);
        built.block(body);
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_end(0) - parser.block_body_offset(0), 88);
        assert_eq!(blocks[0].1 - blocks[0].0, 88);

        let mut reader = super::block::BlockReader::new(
            &parser.data,
            &parser.header,
            &parser.walk,
            &parser.nodes,
        );
        let (shape, complete) = reader.parse_shape_at(0).expect("block 0 is a transform shape");
        assert!(complete);
        assert_eq!(shape.shape_type, ShapeType::Transform);
        assert_eq!(shape.child_shape_ref, 7);
        assert_eq!(shape.radius, 0.75);
    }

    #[test]
    fn transform_shape_reads_the_ref_inline_on_modern_headers() {
        // 20.0.0.x has no prefix and a 4-byte HavokMaterial: 4 + 4 + 4 + 8 + 64.
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["bhkTransformShape"],
            &[0],
        );
        let mut body = 3u32.to_le_bytes().to_vec(); // Shape reference
        body.extend_from_slice(&[0u8; 4]); // Material
        body.extend_from_slice(&0.5f32.to_le_bytes()); // Radius
        body.extend_from_slice(&[0u8; 8]); // Unused 01
        body.extend_from_slice(&[0u8; 64]); // Transform
        assert_eq!(body.len(), 84);

        let mut built = Built::with_header(header);
        built.block(body);
        let (bytes, _blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        let mut reader = super::block::BlockReader::new(
            &parser.data,
            &parser.header,
            &parser.walk,
            &parser.nodes,
        );
        let (shape, complete) = reader.parse_shape_at(0).expect("block 0 is a transform shape");
        assert!(complete);
        assert_eq!(shape.shape_type, ShapeType::Transform);
        assert_eq!(shape.child_shape_ref, 3);
        assert_eq!(shape.radius, 0.5);
    }

    #[test]
    fn multi_sphere_shape_keeps_every_bound_center_and_the_largest_radius() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["bhkMultiSphereShape"],
            &[0],
        );
        let mut body = Vec::new();
        push_u32(&mut body, 0); // Material
        body.extend_from_slice(&[0u8; 12]); // Shape Property
        push_u32(&mut body, 2); // Num Spheres
        for (center, radius) in [
            ([1.0f32, 2.0, 3.0], 0.5f32),
            ([4.0f32, 5.0, 6.0], 0.75f32),
        ] {
            for value in center {
                push_f32(&mut body, value);
            }
            push_f32(&mut body, radius);
        }
        assert_eq!(body.len(), 52);

        let mut built = Built::with_header(header);
        built.block(body);
        let (bytes, _blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        let mut reader = super::block::BlockReader::new(
            &parser.data,
            &parser.header,
            &parser.walk,
            &parser.nodes,
        );
        let (shape, complete) = reader
            .parse_shape_at(0)
            .expect("block 0 is a multi sphere shape");
        assert!(complete);
        assert_eq!(shape.shape_type, ShapeType::MultiSphere);
        assert_eq!(shape.radius, 0.75);
        assert_eq!(
            shape.vertices,
            vec![
                Vector3 {
                    x: 1.0,
                    y: 2.0,
                    z: 3.0
                },
                Vector3 {
                    x: 4.0,
                    y: 5.0,
                    z: 6.0
                }
            ]
        );
    }

    #[test]
    fn strip_expansion_winds_every_other_triangle_backwards() {
        let mut triangles = Vec::new();
        super::geometry::append_strip_triangles(&[10, 11, 12, 13, 14], &[5], &mut triangles);
        // Even steps keep the point order, odd steps swap the shared edge.
        assert_eq!(triangles, vec![[10, 11, 12], [12, 11, 13], [12, 13, 14]]);

        // Two strips run back to back, each starting a fresh winding.
        triangles.clear();
        super::geometry::append_strip_triangles(&[0, 1, 2, 5, 6, 7], &[3, 3], &mut triangles);
        assert_eq!(triangles, vec![[0, 1, 2], [5, 6, 7]]);

        // A strip longer than the payload it claims is dropped whole.
        triangles.clear();
        super::geometry::append_strip_triangles(&[1, 2], &[3], &mut triangles);
        assert!(triangles.is_empty());
    }

    #[test]
    fn diffuse_texture_resolves_through_the_texturing_property() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &[
                "NiTriShape",
                "NiTriShapeData",
                "NiTexturingProperty",
                "NiSourceTexture",
            ],
            &[0, 1, 2, 3],
        );
        let mut built = Built::with_header(header);
        built.block(shape_body("Textured", 1, &[2]));
        built.block(shape_data_body(
            &[[0.0, 0.0, 0.0], [1.0, 0.0, 0.0], [0.0, 1.0, 0.0]],
            None,
            None,
            Some(&[[0.0, 0.0], [1.0, 0.0], [0.0, 1.0]]),
            &[[0, 1, 2]],
        ));
        built.block(texturing_property_body(3));
        built.block(source_texture_body("textures\\maps\\foo.dds"));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());

        let geometry = parser.extract_all_geometry().remove(0);
        assert_eq!(geometry.texturing_property_index, 2);
        assert_eq!(geometry.material_property_index, u32::MAX);
        // Retail paths use backslashes; the resolver normalises them.
        assert_eq!(geometry.diffuse_texture, "textures/maps/foo.dds");
        assert_eq!(geometry.triangles, vec![[0u16, 1, 2]]);
    }

    #[test]
    fn texture_resolution_is_skipped_when_the_property_has_no_base_slot() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiTriShape", "NiTriShapeData", "NiTexturingProperty"],
            &[0, 1, 2],
        );
        let mut built = Built::with_header(header);
        built.block(shape_body("Untextured", 1, &[2]));
        built.block(shape_data_body(
            &[[0.0, 0.0, 0.0], [1.0, 0.0, 0.0], [0.0, 1.0, 0.0]],
            None,
            None,
            None,
            &[[0, 1, 2]],
        ));
        built.block(empty_texturing_property_body());
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());

        // The property is attached, but its texture count is zero, so the
        // resolver fails before reaching a NiSourceTexture and the shape keeps
        // an empty path — what callers treat as "untextured".
        let geometry = parser.extract_all_geometry().remove(0);
        assert_eq!(geometry.texturing_property_index, 2);
        assert_eq!(geometry.material_property_index, u32::MAX);
        assert_eq!(geometry.diffuse_texture, "");
        // No UV set in this payload, so the vertex arrays stop at the bounds.
        assert!(geometry.tex_coords.is_empty());
        assert_eq!(geometry.triangles, vec![[0u16, 1, 2]]);
    }

    // -----------------------------------------------------------------
    // N5: skin and collision readers
    // -----------------------------------------------------------------

    /// Regression for the legacy path the differential oracle caught: on
    /// NetImmerse 10.0.x the rigid body block is shorter than the layout the
    /// reader follows, so the read runs past it and stops at the constraint
    /// count. The original still leaves everything it read in the caller's
    /// struct — mass, friction, filter, velocities — and reports failure; this
    /// pins the same partial delivery, and that no shape is followed afterwards.
    #[test]
    fn legacy_collision_body_is_delivered_when_the_read_stops_partway() {
        let root = std::env::var("OBLIVION_MESHES").unwrap_or_else(|_| {
            String::from(r"C:\Users\hiroki.kogarumai\Oblivion_Android\meshes_extracted")
        });
        let path =
            format!(r"{root}\meshes\architecture\castle\kvatch\kvatch  castle int hallway01.nif");
        let mut parser = NifParser::new();
        if parser.parse_file(&path).is_err() {
            eprintln!("skipping: retail mesh not available at {path}");
            return;
        }

        assert_eq!(parser.header().version, 0x0A00_0102);

        let object = parser
            .parse_collision_object()
            .expect("the mesh carries a collision object");
        assert_eq!(object.node_index, 0);
        assert_eq!(object.rigid_body_index, 5);

        // Values read before the constraint check tripped.
        let body = &object.body_info;
        assert_eq!(body.mass.to_bits(), 0x3E99_999A);
        assert_eq!(body.friction.to_bits(), 0x1E5A_76C0);
        assert_eq!(body.restitution.to_bits(), 0x0000_0000);
        assert_eq!(body.collision_group, 1);
        assert_eq!(body.collision_filter, 0);
        assert!(!body.is_trigger);
        // The read never completed, so the shape is never followed and stays at
        // its default — the same leaves-untouched behaviour as the original.
        assert_eq!(object.shape.shape_type, ShapeType::None);

        let read = parser
            .parse_rigid_body()
            .expect("the mesh carries a rigid body block");
        assert!(!read.complete, "the layout stops before the constraints");
        assert_eq!(read.info.mass.to_bits(), 0x3E99_999A);
    }

    /// Compact BSplineComp transform tracks decode to unit quaternions with a
    /// monotone time span on the shipped idle.kf.
    #[test]
    fn bspline_comp_idle_keys_decode_to_unit_quaternions() {
        let path = std::env::var("OBLIVION_IDLE_KF").unwrap_or_else(|_| {
            String::from(
                "/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/tools/BSAFileExtractor/extracted/meshes/characters/_male/idle.kf",
            )
        });
        let Ok(bytes) = std::fs::read(&path) else {
            eprintln!("skipping: idle.kf fixture not available at {path}");
            return;
        };
        let mut parser = NifParser::new();
        parser.parse_from_data(&bytes).expect("idle.kf parses");
        let sequence = parser
            .parse_controller_sequence()
            .expect("idle.kf carries a sequence");
        let mut sampled = 0usize;
        for block in &sequence.controlled_blocks {
            if block.interpolator_index == 0xFFFF_FFFF {
                continue;
            }
            let keys = match parser.sample_bspline_comp_transform_keys(block.interpolator_index) {
                Some(keys) => keys,
                None => continue,
            };
            assert!(keys.len() >= 2, "sampled track has keys");
            assert!(keys[0].time < keys[keys.len() - 1].time);
            for key in &keys {
                assert!(key.time.is_finite());
                assert!(key.translation.iter().all(|v| v.is_finite()));
                assert!(key.scale.is_finite());
                let norm = (key.rotation[0] * key.rotation[0]
                    + key.rotation[1] * key.rotation[1]
                    + key.rotation[2] * key.rotation[2]
                    + key.rotation[3] * key.rotation[3])
                    .sqrt();
                assert!((norm - 1.0).abs() < 0.02, "quaternion norm {norm}");
                assert_ne!(key.valid_mask & 2, 0, "rotation channel is valid");
            }
            sampled += 1;
        }
        assert!(sampled >= 20, "idle.kf carries the compact transform tracks");
    }

    /// Shape-local skin blocks: a multi-shape body part carries one
    /// `NiSkinInstance` / `NiSkinData` per shape, and each shape's weights
    /// index only its own vertex array.
    #[test]
    fn geometry_skin_reads_follow_each_shapes_own_block() {
        let path = std::env::var("OBLIVION_UPPERBODY_NIF").unwrap_or_else(|_| {
            String::from(
                "/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/tools/BSAFileExtractor/extracted/meshes/characters/_male/upperbody.nif",
            )
        });
        let mut parser = NifParser::new();
        if parser.parse_file(&path).is_err() {
            eprintln!("skipping: upperbody fixture not available at {path}");
            return;
        }
        let geometry_count = parser.geometry_nodes().count();
        assert!(geometry_count >= 2, "upperbody carries two shapes");
        let mut seen = std::collections::HashSet::new();
        for index in 0..geometry_count {
            let skin_index = parser
                .parse_geometry_skin_instance_index(index)
                .expect("shape names a skin instance");
            assert_ne!(skin_index, 0xFFFF_FFFF);
            let instance = parser
                .parse_skin_instance_at(skin_index)
                .expect("skin instance block reads");
            let data = parser
                .parse_skin_data_at(instance.skin_data_index)
                .expect("shape-local skin data reads");
            assert_eq!(data.num_bones as usize, data.bone_data.len());
            assert!(!data.bone_data.is_empty());
            seen.insert(instance.skin_data_index);
            let vertex_count = parser
                .geometry_nodes()
                .nth(index)
                .expect("geometry exists")
                .1
                .vertices
                .len();
            for bone in &data.bone_data {
                for weight in &bone.vertex_weights {
                    assert!(
                        (weight.vertex_index as usize) < vertex_count,
                        "shape {index} weight index {} outside {vertex_count}",
                        weight.vertex_index
                    );
                }
            }
        }
        assert_eq!(
            seen.len(),
            geometry_count,
            "each shape owns a distinct skin-data block"
        );
    }

    /// Retail coverage for the skin and collision readers: shipped bytes and
    /// structural invariants. Byte-level parity against the original is the
    /// differential oracle's job (`tmp/nif_oracle`), not this test's — here the
    /// question is only whether the readers hold their limits, their bookkeeping
    /// and their value ranges on real files.
    ///
    /// Skipped when the extraction is not on this machine: point
    /// `OBLIVION_MESHES` at `meshes_extracted`.
    #[test]
    fn retail_skin_and_collision_readers_stay_in_range() {
        let root = std::env::var("OBLIVION_MESHES").unwrap_or_else(|_| {
            String::from(r"C:\Users\hiroki.kogarumai\Oblivion_Android\meshes_extracted")
        });
        let path = format!(r"{root}\meshes\clothes\lowerclass\02\f\shirt_gnd.nif");
        let mut parser = NifParser::new();
        if parser.parse_file(&path).is_err() {
            eprintln!("skipping: retail mesh not available at {path}");
            return;
        }

        let mut exercised = 0usize;

        if parser.has_block_type("NiSkinInstance") {
            let instance = parser
                .parse_skin_instance()
                .expect("NiSkinInstance reads on a shipped mesh");
            assert!(instance.skin_data_index < parser.block_count());
            assert!(instance.bone_node_indices.len() <= 4096);

            let data = parser
                .parse_skin_data()
                .expect("NiSkinData reads on a shipped mesh");
            assert_eq!(data.num_bones as usize, data.bone_data.len());
            assert!(!data.bone_data.is_empty(), "a skinned mesh has bones");
            assert!(data.root_scale.is_finite());
            for bone in &data.bone_data {
                assert!(bone.skin_transform.scale.is_finite());
                for weight in &bone.vertex_weights {
                    assert!(weight.weight.is_finite(), "weight is not a number");
                    assert!(
                        (-0.0001..=1.0001).contains(&weight.weight),
                        "vertex weight {} is outside the normalised range",
                        weight.weight
                    );
                }
            }

            if parser.has_block_type("NiSkinPartition") {
                let partition = parser
                    .parse_skin_partition()
                    .expect("NiSkinPartition reads on a shipped mesh");
                assert!(!partition.partitions.is_empty());
                assert!(partition.max_bones_per_vertex <= 4);
                let mut palette_max = 0u32;
                for part in &partition.partitions {
                    assert!(part.bone_palette.len() <= 4096);
                    assert!(
                        part.packed_weights.is_empty()
                            || part.packed_weights.len() as u32 == part.num_vertices
                    );
                    for packed in &part.packed_weights {
                        for weight in &packed.weights {
                            assert!(weight.is_finite());
                            assert!((-0.0001..=1.0001).contains(weight));
                        }
                    }
                    palette_max = palette_max.max(part.bone_palette.len() as u32);
                }
                assert_eq!(
                    partition.max_bones_per_partition, palette_max,
                    "the reported maximum follows the partitions it summarises"
                );
            }
            exercised += 1;
        }

        if parser.has_block_type("bhkCollisionObject")
            || parser.has_block_type("bhkBlendCollisionObject")
        {
            let object = parser
                .parse_collision_object()
                .expect("bhkCollisionObject reads on a shipped mesh");
            assert!(object.rigid_body_index < parser.block_count());
            let body = &object.body_info;
            assert!(
                body.mass.is_finite() && body.mass > 0.0,
                "mass {}",
                body.mass
            );
            assert!(
                (0.0..=1.0001).contains(&body.friction),
                "friction {}",
                body.friction
            );
            assert!(body.restitution.is_finite() && body.restitution >= 0.0);
            assert!(body.linear_velocity.x.is_finite());
            // The reader writes the translation and nothing else of the
            // transform, so the scale stays at its default.
            assert_eq!(body.transform.scale, 1.0);
            if object.shape.shape_type != ShapeType::None {
                for vertex in &object.shape.vertices {
                    assert!(vertex.x.is_finite() && vertex.y.is_finite() && vertex.z.is_finite());
                }
                assert!(object.shape.radius.is_finite());
            }
            exercised += 1;
        }

        assert!(
            exercised > 0,
            "{} carries neither a skin nor a collision object; the corpus moved?",
            path
        );
        eprintln!("retail readers exercised {exercised} branch(es) on {path}");
    }
    // -----------------------------------------------------------------
    // N5b: animation readers (NiControllerManager / NiControllerSequence /
    // NiTextKeyExtraData)
    // -----------------------------------------------------------------

    /// `NiControllerManager` body at the 20.0.0.4 layout: the NiTimeController
    /// header (26 bytes), the cumulative flag, then the sequence count, its
    /// references and the object palette.
    fn controller_manager_body(sequence_refs: &[u32], palette: u32) -> Vec<u8> {
        let mut body = Vec::new();
        push_u32(&mut body, 0xFFFF_FFFF); // next controller
        push_u16(&mut body, 0x0020); // flags
        push_f32(&mut body, 1.0); // frequency
        push_f32(&mut body, 0.0); // phase
        push_f32(&mut body, 0.0); // start time
        push_f32(&mut body, 1.0); // stop time
        push_u32(&mut body, 0xFFFF_FFFF); // target
        body.push(1); // cumulative
        push_u32(&mut body, sequence_refs.len() as u32);
        for reference in sequence_refs {
            push_u32(&mut body, *reference);
        }
        push_u32(&mut body, palette);
        body
    }

    /// One `ControlledBlock` at the 20.0.0.4 layout: interpolator, controller,
    /// priority, string palette and the five name offsets — 33 bytes.
    fn controlled_block_body(
        interpolator: u32,
        controller: u32,
        priority: u8,
        palette: u32,
        offsets: [u32; 5],
    ) -> Vec<u8> {
        let mut body = Vec::new();
        push_u32(&mut body, interpolator);
        push_u32(&mut body, controller);
        body.push(priority);
        push_u32(&mut body, palette);
        for offset in offsets {
            push_u32(&mut body, offset);
        }
        body
    }

    /// `NiControllerSequence` body at the 20.0.0.4 layout with fixed identity
    /// fields (name "walk", manager ref 1, accum root "root", timing
    /// 0.25..2.75 at frequency 1.5 → duration 2.5) and the sequence's shape as
    /// the knobs: its controlled blocks, its text key block and its cycle type.
    fn controller_sequence_body_with_blocks(
        controlled_blocks: Vec<Vec<u8>>,
        text_keys_ref: u32,
        cycle_type: u32,
    ) -> Vec<u8> {
        let mut body = sized("walk");
        push_u32(&mut body, controlled_blocks.len() as u32);
        push_u32(&mut body, 0); // array grow by
        for block in controlled_blocks {
            body.extend_from_slice(&block);
        }
        push_u32(&mut body, 0); // weight
        push_u32(&mut body, text_keys_ref);
        push_u32(&mut body, cycle_type);
        push_f32(&mut body, 1.5); // frequency
        push_f32(&mut body, 0.25); // start time
        push_f32(&mut body, 2.75); // stop time
        push_u32(&mut body, 1); // manager (block 1 in these fixtures)
        body.extend_from_slice(&sized("root")); // accum root name
        push_u32(&mut body, 0xFFFF_FFFF); // string palette
        body
    }

    /// The one-block sequence body the round-trip test uses.
    fn controller_sequence_body(text_keys_ref: u32, cycle_type: u32) -> Vec<u8> {
        controller_sequence_body_with_blocks(
            vec![controlled_block_body(3, 7, 2, 0xFFFF_FFFF, [1, 2, 3, 4, 5])],
            text_keys_ref,
            cycle_type,
        )
    }

    /// `NiTextKeyExtraData` body: name, count, then time + value per key.
    ///
    /// The name is empty on purpose: the original reader consumes it as a
    /// bare u32 rather than the SizedString the walker measures, so only an
    /// empty name keeps the count aligned — which is what retail ships (the
    /// retail test below re-checks it).
    fn text_key_body(keys: &[(f32, &str)]) -> Vec<u8> {
        let mut body = sized("");
        push_u32(&mut body, keys.len() as u32);
        for (time, value) in keys {
            push_f32(&mut body, *time);
            body.extend_from_slice(&sized(value));
        }
        body
    }

    /// NiKeyframeData body of the quaternion shape: the rotation cluster,
    /// then the Translations and Scales channels at interpolation 1 when they
    /// carry keys (the bare count when they do not, which leaves their
    /// interpolation unread).
    fn keyframe_data_body(
        rotation_type: u32,
        quats: &[(f32, [f32; 4])],
        translations: &[(f32, [f32; 3])],
        scales: &[(f32, f32)],
    ) -> Vec<u8> {
        let mut body = Vec::new();
        push_u32(&mut body, quats.len() as u32);
        if !quats.is_empty() {
            push_u32(&mut body, rotation_type);
        }
        for (time, value) in quats {
            push_f32(&mut body, *time);
            for component in value {
                push_f32(&mut body, *component);
            }
        }
        push_u32(&mut body, translations.len() as u32);
        if !translations.is_empty() {
            push_u32(&mut body, 1); // interpolation
            for (time, value) in translations {
                push_f32(&mut body, *time);
                for component in value {
                    push_f32(&mut body, *component);
                }
            }
        }
        push_u32(&mut body, scales.len() as u32);
        if !scales.is_empty() {
            push_u32(&mut body, 1); // interpolation
            for (time, value) in scales {
                push_f32(&mut body, *time);
                push_f32(&mut body, *value);
            }
        }
        body
    }

    #[test]
    fn keyframe_data_reads_quaternion_rotation_and_channels() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiKeyframeData"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(keyframe_data_body(
            1,
            &[(0.5, [1.0, 0.0, 0.0, 0.0]), (1.0, [0.5, 0.0, 0.0, 0.5])],
            &[(0.25, [1.0, 2.0, 3.0])],
            &[],
        ));
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        // The reader must consume exactly the body the walker measured —
        // that measurement is what places every later block in the file.
        assert_eq!(
            (parser.block_body_offset(1), parser.block_body_end(1)),
            ranges[1]
        );

        let data = parser
            .parse_keyframe_data()
            .expect("the keyframe data block is in the file");
        assert_eq!(data.rotation_type, 1);
        assert_eq!(data.rotation_keys.len(), 2);
        assert_eq!(data.rotation_keys[0].time, 0.5);
        assert_eq!(
            data.rotation_keys[0].value,
            Vector4 {
                x: 0.0,
                y: 0.0,
                z: 0.0,
                w: 1.0
            }
        );
        // Rotation type 1 carries no TBC bytes: the triple stays at defaults.
        assert_eq!(data.rotation_keys[1].tbc, [0.0; 3]);
        assert_eq!(data.translations.interpolation, 1);
        assert_eq!(data.translations.keys.len(), 1);
        assert_eq!(data.translations.keys[0].time, 0.25);
        assert_eq!(
            data.translations.keys[0].value,
            Vector3 {
                x: 1.0,
                y: 2.0,
                z: 3.0
            }
        );
        // The empty Scales group leaves its interpolation unread.
        assert_eq!(data.scales.interpolation, 0);
        assert!(data.scales.keys.is_empty());
    }

    #[test]
    fn keyframe_data_rotation_type_4_switches_to_euler_channels() {
        // The retail .kf streams carry whole-skeleton rotations as three
        // float channels, tangent- or TBC-interpolated — the shape the
        // goblin sample's NiTransformData blocks store. 20.0.0.4 files hold
        // no Euler order word.
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiTransformData"],
            &[0, 1],
        );
        let mut body = Vec::new();
        push_u32(&mut body, 1); // Num Rotation Keys, counted but not stored
        push_u32(&mut body, 4); // Rotation Type
        // Channel 0: one tangent-interpolated key.
        push_u32(&mut body, 1);
        push_u32(&mut body, 2);
        push_f32(&mut body, 0.25); // time
        push_f32(&mut body, 0.5); // value
        push_f32(&mut body, 0.125); // forward tangent
        push_f32(&mut body, 0.75); // backward tangent
        // Channel 1: one TBC-interpolated key.
        push_u32(&mut body, 1);
        push_u32(&mut body, 3);
        push_f32(&mut body, 0.5);
        push_f32(&mut body, 0.75);
        for value in [1.0, 2.0, 3.0] {
            push_f32(&mut body, value); // TBC triple
        }
        // Channel 2, Translations and Scales: empty groups.
        push_u32(&mut body, 0);
        push_u32(&mut body, 0);
        push_u32(&mut body, 0);
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(body);
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(
            (parser.block_body_offset(1), parser.block_body_end(1)),
            ranges[1]
        );

        let data = parser
            .parse_keyframe_data()
            .expect("rotation type 4 body");
        assert!(data.rotation_keys.is_empty()); // type 4 reads no quaternions
        assert_eq!(data.rotation_order, 0); // absent at 20.0.0.4
        assert_eq!(data.xyz_rotations[0].interpolation, 2);
        assert_eq!(data.xyz_rotations[0].keys[0].time, 0.25);
        assert_eq!(data.xyz_rotations[0].keys[0].value, 0.5);
        assert_eq!(data.xyz_rotations[0].keys[0].forward_tangent, 0.125);
        assert_eq!(data.xyz_rotations[0].keys[0].backward_tangent, 0.75);
        assert_eq!(data.xyz_rotations[1].interpolation, 3);
        assert_eq!(data.xyz_rotations[1].keys[0].tbc, [1.0, 2.0, 3.0]);
        assert!(data.xyz_rotations[2].keys.is_empty());
        assert!(data.translations.keys.is_empty());
        assert!(data.scales.keys.is_empty());
    }

    #[test]
    fn keyframe_data_rotation_type_3_appends_tbc_to_quaternion_keys() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiKeyframeData"],
            &[0, 1],
        );
        let mut body = Vec::new();
        push_u32(&mut body, 1);
        push_u32(&mut body, 3); // rotation type
        push_f32(&mut body, 0.5); // time
        for value in [0.0, 0.0, 0.0, 1.0] {
            push_f32(&mut body, value); // quaternion
        }
        for value in [0.25, 0.5, 0.75] {
            push_f32(&mut body, value); // TBC triple
        }
        push_u32(&mut body, 0); // Translations
        push_u32(&mut body, 0); // Scales
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(body);
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        let data = parser
            .parse_keyframe_data()
            .expect("rotation type 3 body");
        assert_eq!(data.rotation_keys[0].tbc, [0.25, 0.5, 0.75]);
    }

    #[test]
    fn parse_keyframe_data_picks_the_earlier_of_the_two_names() {
        // Both keyframe data names in one file: file order wins, exactly as
        // `seek_to_block_of_type` picks the first block of a single type.
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiTransformData", "NiKeyframeData"],
            &[0, 1, 2],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(keyframe_data_body(1, &[(7.5, [0.0, 0.0, 0.0, 1.0])], &[], &[]));
        built.block(keyframe_data_body(1, &[(9.5, [0.0, 0.0, 0.0, 1.0])], &[], &[]));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        let data = parser.parse_keyframe_data().expect("a data block exists");
        assert_eq!(data.rotation_keys[0].time, 7.5);
    }

    /// NiFloatData body: Num Keys | [Interpolation] | Keys. Zero keys leaves
    /// the interpolation unread, matching `skip_key_group`; interpolation 2
    /// appends the tangent pair and 3 the TBC triple, exactly as `skip_keys`
    /// measures them.
    fn float_data_body(interpolation: u32, keys: &[(f32, f32)]) -> Vec<u8> {
        let mut body = Vec::new();
        push_u32(&mut body, keys.len() as u32);
        if !keys.is_empty() {
            push_u32(&mut body, interpolation);
        }
        for (time, value) in keys {
            push_f32(&mut body, *time);
            push_f32(&mut body, *value);
            if interpolation == 2 {
                push_f32(&mut body, 0.0); // forward tangent
                push_f32(&mut body, 0.0); // backward tangent
            }
            if interpolation == 3 {
                // Distinct values, so a test can tell a TBC the reader
                // actually consumed from one it left at its default.
                push_f32(&mut body, 1.0);
                push_f32(&mut body, 2.0);
                push_f32(&mut body, 3.0);
            }
        }
        body
    }

    /// NiPosData body: the same head with a 12-byte value per key — a tangent
    /// pair there is two vectors, the TBC stays twelve bytes.
    fn pos_data_body(interpolation: u32, keys: &[(f32, [f32; 3])]) -> Vec<u8> {
        let mut body = Vec::new();
        push_u32(&mut body, keys.len() as u32);
        if !keys.is_empty() {
            push_u32(&mut body, interpolation);
        }
        for (time, value) in keys {
            push_f32(&mut body, *time);
            for component in value {
                push_f32(&mut body, *component);
            }
            if interpolation == 2 {
                for _ in 0..6 {
                    push_f32(&mut body, 0.0); // forward + backward tangent
                }
            }
            if interpolation == 3 {
                // Distinct values, so a test can tell a TBC the reader
                // actually consumed from one it left at its default.
                push_f32(&mut body, 4.0);
                push_f32(&mut body, 5.0);
                push_f32(&mut body, 6.0);
            }
        }
        body
    }

    fn bool_interpolator_body(value: u8, data_index: u32) -> Vec<u8> {
        let mut body = vec![value];
        push_u32(&mut body, data_index);
        body
    }

    fn bool_data_body(interpolation: u32, keys: &[(f32, u8)]) -> Vec<u8> {
        let mut body = Vec::new();
        push_u32(&mut body, keys.len() as u32);
        if !keys.is_empty() {
            push_u32(&mut body, interpolation);
        }
        for (time, value) in keys {
            push_f32(&mut body, *time);
            body.push(*value);
            if interpolation == 2 {
                body.extend_from_slice(&[0x11, 0x22]); // forward/backward byte tangents
            }
            if interpolation == 3 {
                push_f32(&mut body, 1.0);
                push_f32(&mut body, 2.0);
                push_f32(&mut body, 3.0);
            }
        }
        body
    }

    fn point3_interpolator_body(value: [f32; 3], data_index: u32) -> Vec<u8> {
        let mut body = Vec::new();
        for component in value {
            push_f32(&mut body, component);
        }
        push_u32(&mut body, data_index);
        body
    }

    fn bspline_transform_interpolator_body(
        start_time: f32,
        stop_time: f32,
        spline_data_index: u32,
        basis_data_index: u32,
        translation: [f32; 3],
        rotation: [f32; 4],
        scale: f32,
        handles: [u32; 3],
    ) -> Vec<u8> {
        let mut body = Vec::new();
        push_f32(&mut body, start_time);
        push_f32(&mut body, stop_time);
        push_u32(&mut body, spline_data_index);
        push_u32(&mut body, basis_data_index);
        for component in translation {
            push_f32(&mut body, component);
        }
        for component in rotation {
            push_f32(&mut body, component);
        }
        push_f32(&mut body, scale);
        for handle in handles {
            push_u32(&mut body, handle);
        }
        body
    }

    fn bspline_comp_float_interpolator_body(
        start_time: f32,
        stop_time: f32,
        spline_data_index: u32,
        basis_data_index: u32,
        value: f32,
        handle: u32,
        float_offset: f32,
        float_half_range: f32,
    ) -> Vec<u8> {
        let mut body = Vec::new();
        push_f32(&mut body, start_time);
        push_f32(&mut body, stop_time);
        push_u32(&mut body, spline_data_index);
        push_u32(&mut body, basis_data_index);
        push_f32(&mut body, value);
        push_u32(&mut body, handle);
        push_f32(&mut body, float_offset);
        push_f32(&mut body, float_half_range);
        body
    }

    #[test]
    fn bool_and_point3_and_spline_interpolators_decode_their_layouts() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &[
                "NiNode",
                "NiBoolInterpolator",
                "NiBoolData",
                "NiPoint3Interpolator",
                "NiBSplineTransformInterpolator",
                "NiBSplineCompFloatInterpolator",
            ],
            &[0, 1, 2, 3, 4, 5],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(bool_interpolator_body(2, 0xFFFF_FFFF));
        built.block(bool_data_body(5, &[(0.0, 1), (1.25, 0)]));
        built.block(point3_interpolator_body([1.0, -2.0, 3.5], 0xFFFF_FFFF));
        built.block(bspline_transform_interpolator_body(
            0.25,
            3.5,
            4,
            5,
            [1.0, 2.0, 3.0],
            [0.0, 0.0, 0.0, 1.0],
            2.0,
            [6, 7, 0xFFFF],
        ));
        built.block(bspline_comp_float_interpolator_body(
            0.0, 2.0, 8, 9, -1.5, 10, 11.0, 0.5,
        ));
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        for index in 1usize..=5 {
            assert_eq!(
                (parser.block_body_offset(index as u32), parser.block_body_end(index as u32)),
                ranges[index],
                "block {index} consumes exactly what the walker measured"
            );
        }

        let bool_interpolator = parser
            .parse_bool_interpolator()
            .expect("the bool interpolator exists");
        assert_eq!(bool_interpolator.value, 2);
        assert_eq!(bool_interpolator.data_index, 0xFFFF_FFFF);

        let bool_data = parser.parse_bool_data().expect("the bool data exists");
        assert_eq!(bool_data.interpolation, 5);
        assert_eq!(bool_data.keys.len(), 2);
        assert_eq!(bool_data.keys[0], BoolKey { time: 0.0, value: 1 });
        assert_eq!(bool_data.keys[1], BoolKey { time: 1.25, value: 0 });

        let point3 = parser
            .parse_point3_interpolator()
            .expect("the point3 interpolator exists");
        assert_eq!(
            point3.value,
            Vector3 {
                x: 1.0,
                y: -2.0,
                z: 3.5
            }
        );
        assert_eq!(point3.data_index, 0xFFFF_FFFF);

        let transform = parser
            .parse_spline_transform_interpolator()
            .expect("the bspline transform interpolator exists");
        assert_eq!(transform.start_time, 0.25);
        assert_eq!(transform.stop_time, 3.5);
        assert_eq!(transform.spline_data_index, 4);
        assert_eq!(transform.basis_data_index, 5);
        assert_eq!(
            transform.translation,
            Vector3 {
                x: 1.0,
                y: 2.0,
                z: 3.0
            }
        );
        assert_eq!(
            transform.rotation,
            Vector4 {
                x: 0.0,
                y: 0.0,
                z: 0.0,
                w: 1.0
            }
        );
        assert_eq!(transform.scale, 2.0);
        assert_eq!(transform.translation_handle, 6);
        assert_eq!(transform.rotation_handle, 7);
        assert_eq!(transform.scale_handle, 0xFFFF);

        let comp_float = parser
            .parse_spline_comp_float_interpolator()
            .expect("the bspline comp float interpolator exists");
        assert_eq!(comp_float.start_time, 0.0);
        assert_eq!(comp_float.stop_time, 2.0);
        assert_eq!(comp_float.spline_data_index, 8);
        assert_eq!(comp_float.basis_data_index, 9);
        assert_eq!(comp_float.value, -1.5);
        assert_eq!(comp_float.handle, 10);
        assert_eq!(comp_float.float_offset, 11.0);
        assert_eq!(comp_float.float_half_range, 0.5);
    }

    #[test]
    fn controller_sequence_reads_legacy_10_2_layout_with_phase() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 10.2.0.0",
            0x0A02_0000,
            10,
            9,
            &["NiControllerSequence", "NiTextKeyExtraData"],
            &[0, 1],
        );
        let mut body = sized("SpecialIdle_Graze");
        push_u32(&mut body, 1); // num controlled blocks
        push_u32(&mut body, 1); // array grow by
        body.extend_from_slice(&controlled_block_body(
            1,
            0xFFFF_FFFF,
            34,
            2,
            [0, 0xFFFF_FFFF, 6, 0xFFFF_FFFF, 0xFFFF_FFFF],
        ));
        push_f32(&mut body, 1.0); // weight
        push_u32(&mut body, 1); // text keys block
        push_u32(&mut body, 0); // cycle type: loop
        push_f32(&mut body, 1.0); // frequency
        push_f32(&mut body, 0.125); // phase
        push_f32(&mut body, 0.0); // start time
        push_f32(&mut body, 3.5); // stop time
        push_u32(&mut body, 0xFFFF_FFFF); // manager
        body.extend_from_slice(&sized("Bip01")); // accum root name
        push_u32(&mut body, 2); // string palette

        let mut built = Built::with_header(header);
        built.block(body);
        built.block(text_key_body(&[(0.0, "start")]));
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(
            (parser.block_body_offset(0), parser.block_body_end(0)),
            ranges[0]
        );
        let sequence = parser
            .parse_controller_sequence()
            .expect("the legacy 10.2 sequence exists");
        assert_eq!(sequence.name, "SpecialIdle_Graze");
        assert_eq!(sequence.target_name, "Bip01");
        assert_eq!(sequence.controlled_blocks.len(), 1);
        assert_eq!(sequence.frequency, 1.0);
        assert_eq!(sequence.phase, 0.125);
        assert_eq!(sequence.start_time, 0.0);
        assert_eq!(sequence.stop_time, 3.5);
        assert_eq!(sequence.duration, 3.5);
        assert!(sequence.is_loop);
        let block = &sequence.controlled_blocks[0];
        assert_eq!(block.interpolator_index, 1);
        assert_eq!(block.controller_index, 0xFFFF_FFFF);
        assert_eq!(block.priority, 34);
        assert_eq!(block.string_palette_index, 2);
        assert_eq!(
            [
                block.node_name_offset,
                block.property_type_offset,
                block.controller_type_offset,
                block.controller_id_offset,
                block.interpolator_id_offset,
            ],
            [0, 0xFFFF_FFFF, 6, 0xFFFF_FFFF, 0xFFFF_FFFF]
        );
        assert_eq!(sequence.text_keys.len(), 1);
    }

    #[test]
    fn controller_sequence_reads_legacy_10_1_106_layout_with_prefix_and_strings() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 10.1.0.106",
            0x0A01_006A,
            10,
            5,
            &["NiControllerSequence", "NiTextKeyExtraData"],
            &[0, 1],
        );
        let mut body = sized("SpecialIdle");
        push_u32(&mut body, 1); // num controlled blocks
        push_u32(&mut body, 1); // array grow by
        push_u32(&mut body, 1); // interpolator
        push_u32(&mut body, 0xFFFF_FFFF); // controller
        push_u32(&mut body, 0xFFFF_FFFF); // blend interpolator
        push_u16(&mut body, 0xFFFF); // blend index
        body.push(0); // priority
        for name in ["Bip01", "", "NiTransformController", "", ""] {
            body.extend_from_slice(&sized(name));
        }
        push_f32(&mut body, 1.0); // weight
        push_u32(&mut body, 1); // text keys block
        push_u32(&mut body, 2); // cycle type: clamp
        push_f32(&mut body, 1.0); // frequency
        push_f32(&mut body, 0.25); // phase
        push_f32(&mut body, 0.0); // start time
        push_f32(&mut body, 10.0); // stop time
        body.push(1); // play backwards
        push_u32(&mut body, 0xFFFF_FFFF); // manager
        body.extend_from_slice(&sized("Bip01")); // accum root name

        let mut built = Built::with_header(header);
        built.block(prefixed(body));
        built.block(prefixed(text_key_body(&[(0.0, "start")])));
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(
            (parser.block_body_offset(0), parser.block_body_end(0)),
            ranges[0]
        );
        let sequence = parser
            .parse_controller_sequence()
            .expect("the legacy 10.1.0.106 sequence exists");
        assert_eq!(sequence.name, "SpecialIdle");
        assert_eq!(sequence.target_name, "Bip01");
        assert_eq!(sequence.controlled_blocks.len(), 1);
        assert_eq!(sequence.frequency, 1.0);
        assert_eq!(sequence.phase, 0.25);
        assert_eq!(sequence.start_time, 0.0);
        assert_eq!(sequence.stop_time, 10.0);
        assert_eq!(sequence.duration, 10.0);
        assert!(!sequence.is_loop);
        let block = &sequence.controlled_blocks[0];
        assert_eq!(block.interpolator_index, 1);
        assert_eq!(block.controller_index, 0xFFFF_FFFF);
        assert_eq!(block.priority, 0);
        // The legacy layout stores literal strings and no palette; the typed
        // struct carries the sentinel in the offset fields.
        assert_eq!(block.string_palette_index, 0xFFFF_FFFF);
        assert_eq!(
            [
                block.node_name_offset,
                block.property_type_offset,
                block.controller_type_offset,
                block.controller_id_offset,
                block.interpolator_id_offset,
            ],
            [0xFFFF_FFFF; 5]
        );
        assert_eq!(sequence.text_keys.len(), 1);
    }

    #[test]
    fn float_data_reads_interleaved_keys_and_stays_in_step_with_the_walker() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiFloatData"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(float_data_body(1, &[(0.0, 0.5), (1.5, -2.0)]));
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        // The reader must consume exactly the body the walker measured.
        assert_eq!(
            (parser.block_body_offset(1), parser.block_body_end(1)),
            ranges[1]
        );

        let group = parser.parse_float_data().expect("the float block exists");
        assert_eq!(group.interpolation, 1);
        assert_eq!(group.keys.len(), 2);
        assert_eq!(group.keys[0].time, 0.0);
        assert_eq!(group.keys[0].value, 0.5);
        assert_eq!(group.keys[1].time, 1.5);
        assert_eq!(group.keys[1].value, -2.0);
        // Fields an interpolation does not carry stay at their defaults.
        assert_eq!(group.keys[0].forward_tangent, 0.0);
        assert_eq!(group.keys[0].tbc, [0.0; 3]);
    }

    #[test]
    fn float_data_zero_keys_skips_the_interpolation_word() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiFloatData", "NiPosData"],
            &[0, 1, 2],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        // No interpolation word follows a zero count; the next block must
        // still land where the walker put it.
        built.block(float_data_body(1, &[]));
        built.block(pos_data_body(1, &[]));
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(
            (parser.block_body_offset(1), parser.block_body_end(1)),
            ranges[1]
        );
        assert_eq!(
            (parser.block_body_offset(2), parser.block_body_end(2)),
            ranges[2]
        );

        let group = parser.parse_float_data().expect("the float block exists");
        assert_eq!(group.keys.len(), 0);
        let positions = parser.parse_pos_data().expect("the pos block exists");
        assert_eq!(positions.keys.len(), 0);
    }

    #[test]
    fn pos_data_reads_vector_values_and_tangents() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiPosData"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(pos_data_body(2, &[(0.25, [1.0, 2.0, 3.0])]));
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(
            (parser.block_body_offset(1), parser.block_body_end(1)),
            ranges[1]
        );

        let group = parser.parse_pos_data().expect("the pos block exists");
        assert_eq!(group.interpolation, 2);
        assert_eq!(group.keys.len(), 1);
        assert_eq!(group.keys[0].time, 0.25);
        assert_eq!(group.keys[0].value, Vector3 { x: 1.0, y: 2.0, z: 3.0 });
        // Interpolation 2 consumes the tangent pair the fixture wrote.
        assert_eq!(group.keys[0].forward_tangent, Vector3::default());
        assert_eq!(group.keys[0].backward_tangent, Vector3::default());
        assert_eq!(group.keys[0].tbc, [0.0; 3]);
    }

    #[test]
    fn key_data_interpolation_3_reads_the_tbc_triple() {
        // Interpolation 3 appends twelve bytes per key rather than a tangent
        // pair. The fixtures write known values there, so the assertions tell
        // a consumed TBC from one left at its default, and the offset checks
        // pin the stride against the walker.
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiFloatData", "NiPosData"],
            &[0, 1, 2],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(float_data_body(3, &[(0.5, -1.5)]));
        built.block(pos_data_body(3, &[(0.75, [7.0, 8.0, 9.0])]));
        let (bytes, ranges) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(
            (parser.block_body_offset(1), parser.block_body_end(1)),
            ranges[1]
        );
        assert_eq!(
            (parser.block_body_offset(2), parser.block_body_end(2)),
            ranges[2]
        );

        let floats = parser.parse_float_data().expect("the float block exists");
        assert_eq!(floats.interpolation, 3);
        assert_eq!(floats.keys.len(), 1);
        assert_eq!(floats.keys[0].value, -1.5);
        assert_eq!(floats.keys[0].tbc, [1.0, 2.0, 3.0]);
        // No tangent pair precedes the TBC at interpolation 3.
        assert_eq!(floats.keys[0].forward_tangent, 0.0);

        let positions = parser.parse_pos_data().expect("the pos block exists");
        assert_eq!(positions.interpolation, 3);
        assert_eq!(positions.keys.len(), 1);
        assert_eq!(
            positions.keys[0].value,
            Vector3 { x: 7.0, y: 8.0, z: 9.0 }
        );
        assert_eq!(positions.keys[0].tbc, [4.0, 5.0, 6.0]);
        assert_eq!(positions.keys[0].forward_tangent, Vector3::default());
    }

    #[test]
    fn standalone_key_data_absent_reports_none() {
        // A file with neither key-data family: the readers report absence
        // instead of inventing a block, exactly like parse_keyframe_data.
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.4",
            0x1400_0004,
            11,
            11,
            &["NiNode", "NiKeyframeData"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(keyframe_data_body(1, &[(0.5, [0.0, 0.0, 0.0, 1.0])], &[], &[]));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert!(parser.parse_float_data().is_none());
        assert!(parser.parse_pos_data().is_none());
        assert!(parser.parse_keyframe_data().is_some());
    }

    /// The retail goblin walk cycles carry seven NiFloatData blocks each —
    /// the file where the standalone float reader meets real bytes. A census
    /// of the 1843 shipped .kf files counts NiFloatData in 499 of them,
    /// NiPosData in 2, NiBoolData in 16 and NiRotData in none; the pos reader
    /// has its own retail test, and NiBoolData stays out of this unit because
    /// v350 leaves its version gate ruled as a residual point (V-350-5).
    /// Skipped when the extraction is not on this machine: point
    /// `OBLIVION_MESHES` at `meshes_extracted`.
    #[test]
    fn retail_float_data_reader_stays_in_range() {
        let root = std::env::var("OBLIVION_MESHES").unwrap_or_else(|_| {
            String::from(r"C:\Users\hiroki.kogarumai\Oblivion_Android\meshes_extracted")
        });
        let path = format!(r"{root}\meshes\creatures\goblin\idleanims\specialidle_dodge.kf");
        let mut parser = NifParser::new();
        if parser.parse_file(&path).is_err() {
            eprintln!("skipping: retail .kf not available at {path}");
            return;
        }
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());

        let group = parser
            .parse_float_data()
            .expect("the goblin walk cycle carries NiFloatData");
        assert!(!group.keys.is_empty());
        assert!(group.interpolation <= 3);
        for key in &group.keys {
            assert!(key.time.is_finite());
            assert!(key.value.is_finite());
            assert!(key.forward_tangent.is_finite());
            assert!(key.backward_tangent.is_finite());
            assert!(key.tbc.iter().all(|c| c.is_finite()));
        }
        // The reader consumed exactly the body the walker measured.
        let index = parser
            .find_blocks_of_type("NiFloatData")
            .first()
            .copied()
            .expect("a float block index");
        let (start, end) = (
            parser.block_body_offset(index),
            parser.block_body_end(index),
        );
        assert!(end > start, "the float body has bytes");
        assert!(end <= std::fs::metadata(&path).expect("stat").len() as usize);
        eprintln!(
            "retail NiFloatData: {} keys at interpolation {}, body {}..{}",
            group.keys.len(),
            group.interpolation,
            start,
            end
        );
    }

    /// The retail ascension cycle carries a NiPosData body at interpolation 2,
    /// one of the two shipped .kf files that hold the type at all — the file
    /// where the standalone pos reader meets real bytes, with a tangent pair
    /// per key that the walker has to measure as well.
    /// Skipped when the extraction is not on this machine: point
    /// `OBLIVION_MESHES` at `meshes_extracted`.
    #[test]
    fn retail_pos_data_reader_stays_in_range() {
        let root = std::env::var("OBLIVION_MESHES").unwrap_or_else(|_| {
            String::from(r"C:\Users\hiroki.kogarumai\Oblivion_Android\meshes_extracted")
        });
        let path = format!(r"{root}\meshes\characters\_male\idleanims\ascension.kf");
        let mut parser = NifParser::new();
        if parser.parse_file(&path).is_err() {
            eprintln!("skipping: retail .kf not available at {path}");
            return;
        }
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());

        let group = parser
            .parse_pos_data()
            .expect("the ascension cycle carries NiPosData");
        assert!(!group.keys.is_empty());
        assert!(group.interpolation <= 3);
        for key in &group.keys {
            assert!(key.time.is_finite());
            assert!(key.value.x.is_finite());
            assert!(key.value.y.is_finite());
            assert!(key.value.z.is_finite());
            assert!(key.forward_tangent.x.is_finite());
            assert!(key.backward_tangent.x.is_finite());
            assert!(key.tbc.iter().all(|c| c.is_finite()));
        }
        // The reader consumed exactly the body the walker measured: 8 bytes of
        // head plus one stride per key, 40 for interpolation 2.
        let index = parser
            .find_blocks_of_type("NiPosData")
            .first()
            .copied()
            .expect("a pos block index");
        let (start, end) = (
            parser.block_body_offset(index),
            parser.block_body_end(index),
        );
        let stride = 16 + usize::from(group.interpolation == 2) * 24
            + usize::from(group.interpolation == 3) * 12;
        assert_eq!(
            end - start,
            8 + stride * group.keys.len(),
            "the pos body is exactly the head plus one stride per key"
        );
        assert!(end <= std::fs::metadata(&path).expect("stat").len() as usize);
        eprintln!(
            "retail NiPosData: {} keys at interpolation {}, body {}..{}",
            group.keys.len(),
            group.interpolation,
            start,
            end
        );
    }

    fn retail_kf_root() -> Option<std::path::PathBuf> {
        if let Ok(root) = std::env::var("OBLIVION_KF_CORPUS") {
            let path = std::path::PathBuf::from(&root);
            assert!(
                path.exists(),
                "OBLIVION_KF_CORPUS is set but does not exist: {root}"
            );
            return Some(path);
        }
        let default_windows =
            String::from(r"C:\Users\hiroki.kogarumai\Oblivion_Android\meshes_extracted");
        for candidate in [std::env::var("OBLIVION_MESHES").ok(), Some(default_windows)] {
            if let Some(text) = candidate {
                let path = std::path::PathBuf::from(text);
                if path.exists() {
                    return Some(path);
                }
            }
        }
        eprintln!("skipping: KF corpus not available (set OBLIVION_KF_CORPUS)");
        None
    }

    fn collect_kf_files(dir: &Path, out: &mut Vec<std::path::PathBuf>) {
        let mut entries: Vec<_> = match std::fs::read_dir(dir) {
            Ok(iter) => iter.filter_map(Result::ok).collect(),
            Err(_) => return,
        };
        entries.sort_by_key(|entry| entry.path());
        for entry in entries {
            let path = entry.path();
            if path.is_dir() {
                collect_kf_files(&path, out);
            } else if path
                .extension()
                .and_then(|ext| ext.to_str())
                .map(|ext| ext.eq_ignore_ascii_case("kf"))
                .unwrap_or(false)
            {
                out.push(path);
            }
        }
    }

    fn find_kf_by_suffix(
        files: &[std::path::PathBuf],
        suffix: &str,
    ) -> Option<std::path::PathBuf> {
        let wanted = suffix.to_ascii_lowercase();
        files
            .iter()
            .find(|path| {
                path.to_string_lossy()
                    .replace('\\', "/")
                    .to_ascii_lowercase()
                    .ends_with(&wanted)
            })
            .cloned()
    }

    /// Every .kf of the corpus walks, and every file the v1027 expansion
    /// targets (the 6 new block types or the 10.2.0.0 / 10.1.0.106 legacy
    /// versions) also decodes through the typed readers. With the full 2457-entry
    /// corpus (`OBLIVION_KF_CORPUS` pointing at the extracted archives) the
    /// counts are pinned to v1027: 2448 / 8 / 1 versions, 207 / 89 / 17 / 1 / 3 / 3
    /// files for the six types, and 302 previously failing entries.
    #[test]
    fn retail_kf_expansion_walks_all_and_decodes_every_new_type() {
        let Some(root) = retail_kf_root() else {
            return;
        };
        let mut files = Vec::new();
        collect_kf_files(&root, &mut files);
        assert!(
            !files.is_empty(),
            "KF corpus {} contains no .kf files",
            root.display()
        );

        let mut version_20_0_0_4 = 0usize;
        let mut version_10_2_0_0 = 0usize;
        let mut version_10_1_0_106 = 0usize;
        let mut other_versions = 0usize;
        let mut legacy_files = 0usize;
        let mut new_type_files = 0usize;
        let mut previously_failing = 0usize;
        // NiBSplineCompFloatInterpolator, NiBoolInterpolator, NiBoolData,
        // NiBSplineTransformInterpolator, NiPoint3Interpolator, NiPosData.
        let mut type_files = [0usize; 6];

        for path in &files {
            let mut parser = NifParser::new();
            parser
                .parse_file(path)
                .unwrap_or_else(|error| panic!("{}: NIF parse failed: {error}", path.display()));
            assert!(
                parser.are_blocks_walked(),
                "{}: walk failed: {}",
                path.display(),
                parser.walk_error()
            );
            let version = parser.header().version;
            match version {
                0x1400_0004 => version_20_0_0_4 += 1,
                0x0A02_0000 => version_10_2_0_0 += 1,
                0x0A01_006A => version_10_1_0_106 += 1,
                _ => other_versions += 1,
            }
            let legacy = version != 0x1400_0004;
            if legacy {
                legacy_files += 1;
                assert!(
                    parser.has_block_type("NiControllerSequence"),
                    "{}: legacy .kf has no NiControllerSequence",
                    path.display()
                );
                assert!(
                    parser.parse_controller_sequence().is_some(),
                    "{}: legacy NiControllerSequence did not decode",
                    path.display()
                );
            }

            let mut has_new_type = false;
            if parser.has_block_type("NiBSplineCompFloatInterpolator") {
                has_new_type = true;
                type_files[0] += 1;
                assert!(
                    parser.parse_spline_comp_float_interpolator().is_some(),
                    "{}: NiBSplineCompFloatInterpolator did not decode",
                    path.display()
                );
            }
            if parser.has_block_type("NiBoolInterpolator") {
                has_new_type = true;
                type_files[1] += 1;
                assert!(
                    parser.parse_bool_interpolator().is_some(),
                    "{}: NiBoolInterpolator did not decode",
                    path.display()
                );
            }
            if parser.has_block_type("NiBoolData") {
                has_new_type = true;
                type_files[2] += 1;
                let group = parser.parse_bool_data().unwrap_or_else(|| {
                    panic!("{}: NiBoolData did not decode", path.display())
                });
                assert!(
                    !group.keys.is_empty(),
                    "{}: NiBoolData has no keys",
                    path.display()
                );
                assert_eq!(group.interpolation, 5, "{}", path.display());
            }
            if parser.has_block_type("NiBSplineTransformInterpolator") {
                has_new_type = true;
                type_files[3] += 1;
                assert!(
                    parser.parse_spline_transform_interpolator().is_some(),
                    "{}: NiBSplineTransformInterpolator did not decode",
                    path.display()
                );
            }
            if parser.has_block_type("NiPoint3Interpolator") {
                has_new_type = true;
                type_files[4] += 1;
                assert!(
                    parser.parse_point3_interpolator().is_some(),
                    "{}: NiPoint3Interpolator did not decode",
                    path.display()
                );
            }
            if parser.has_block_type("NiPosData") {
                has_new_type = true;
                type_files[5] += 1;
                let group = parser.parse_pos_data().unwrap_or_else(|| {
                    panic!("{}: NiPosData did not decode", path.display())
                });
                assert!(!group.keys.is_empty(), "{}: NiPosData has no keys", path.display());
                assert_eq!(group.interpolation, 2, "{}", path.display());
            }
            if has_new_type {
                new_type_files += 1;
            }
            if legacy || has_new_type {
                previously_failing += 1;
                assert!(
                    !(legacy && has_new_type),
                    "{}: legacy version and new block type overlap",
                    path.display()
                );
            }
        }

        eprintln!(
            "retail KF corpus: files={} v20.0.0.4={} v10.2.0.0={} v10.1.0.106={} other={} \
             new_type_files={} legacy_files={} previously_failing={} type_files={:?}",
            files.len(),
            version_20_0_0_4,
            version_10_2_0_0,
            version_10_1_0_106,
            other_versions,
            new_type_files,
            legacy_files,
            previously_failing,
            type_files
        );

        if files.len() == 2457 {
            assert_eq!(version_20_0_0_4, 2448);
            assert_eq!(version_10_2_0_0, 8);
            assert_eq!(version_10_1_0_106, 1);
            assert_eq!(other_versions, 0);
            assert_eq!(type_files, [207, 89, 17, 1, 3, 3]);
            assert_eq!(new_type_files, 293);
            assert_eq!(legacy_files, 9);
            assert_eq!(previously_failing, 302);
        }
        assert!(
            previously_failing > 0,
            "no v1027 target files were exercised in {}",
            root.display()
        );
    }

    /// The independent Python walker (`tools/kf_walker.py --values`) and the
    /// typed Rust readers agree on five representative files: the Bool /
    /// Point3 / PosData cluster, the compact float spline, the transform
    /// spline, and the two legacy sequence layouts.
    #[test]
    fn retail_kf_representative_values_match_walker() {
        let Some(root) = retail_kf_root() else {
            return;
        };
        let mut files = Vec::new();
        collect_kf_files(&root, &mut files);
        let full_corpus = files.len() == 2457;
        let mut exercised = 0usize;

        if let Some(path) = find_kf_by_suffix(&files, "creatures/wraith/death.kf") {
            let mut parser = NifParser::new();
            parser.parse_file(&path).expect("wraith/death.kf parses");
            assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
            let interpolator = parser
                .parse_bool_interpolator()
                .expect("NiBoolInterpolator exists");
            assert_eq!(interpolator.value, 1);
            assert_eq!(interpolator.data_index, 20);
            let bool_data = parser.parse_bool_data().expect("NiBoolData exists");
            assert_eq!(bool_data.interpolation, 5);
            assert_eq!(bool_data.keys.len(), 63);
            assert_eq!(
                bool_data.keys[0],
                BoolKey {
                    time: 0.0,
                    value: 1
                }
            );
            assert_eq!(bool_data.keys[1].value, 1);
            assert!((bool_data.keys[1].time - 0.033333335).abs() < 1e-6);
            let last = bool_data.keys.last().expect("keys are non-empty");
            assert_eq!(last.value, 0);
            assert!((last.time - 3.6666667).abs() < 1e-5);
            let point3 = parser
                .parse_point3_interpolator()
                .expect("NiPoint3Interpolator exists");
            assert_eq!(point3.value, Vector3::default());
            assert_eq!(point3.data_index, 44);
            let pos_data = parser.parse_pos_data().expect("NiPosData exists");
            assert_eq!(pos_data.interpolation, 2);
            assert_eq!(pos_data.keys.len(), 2);
            assert_eq!(pos_data.keys[0].time, 0.0);
            assert_eq!(pos_data.keys[0].value, Vector3::default());
            assert_eq!(pos_data.keys[1].value, Vector3::default());
            eprintln!(
                "representative wraith/death.kf: bool_interp=({},{}) bool_data={}x{} \
                 point3={:?}/{} pos_data={}x{}",
                interpolator.value,
                interpolator.data_index,
                bool_data.keys.len(),
                bool_data.interpolation,
                point3.value,
                point3.data_index,
                pos_data.keys.len(),
                pos_data.interpolation
            );
            exercised += 1;
        }

        if let Some(path) =
            find_kf_by_suffix(&files, "creatures/bear/handtohandattackrightpower.kf")
        {
            let mut parser = NifParser::new();
            parser
                .parse_file(&path)
                .expect("bear/handtohandattackrightpower.kf parses");
            assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
            let spline = parser
                .parse_spline_comp_float_interpolator()
                .expect("NiBSplineCompFloatInterpolator exists");
            assert_eq!(spline.start_time, 0.0);
            assert!((spline.stop_time - 1.3333334).abs() < 1e-6);
            assert_eq!(spline.spline_data_index, 4);
            assert_eq!(spline.basis_data_index, 5);
            assert_eq!(
                spline.value.to_bits(),
                (-1.343974316306879e20_f32).to_bits()
            );
            assert_eq!(spline.handle, 903);
            assert!((spline.float_offset - 0.509523).abs() < 1e-6);
            assert!((spline.float_half_range - 0.595617).abs() < 1e-6);
            eprintln!(
                "representative bear/handtohandattackrightpower.kf: spline=({:?},{:?}, \
                 spline={}, basis={}, value={}, handle={}, offset={}, half={})",
                spline.start_time,
                spline.stop_time,
                spline.spline_data_index,
                spline.basis_data_index,
                spline.value,
                spline.handle,
                spline.float_offset,
                spline.float_half_range
            );
            exercised += 1;
        }

        if let Some(path) =
            find_kf_by_suffix(&files, "creatures/baliwog/swimhandtohandattackbackpower.kf")
        {
            let mut parser = NifParser::new();
            parser
                .parse_file(&path)
                .expect("baliwog/swimhandtohandattackbackpower.kf parses");
            assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
            let spline = parser
                .parse_spline_transform_interpolator()
                .expect("NiBSplineTransformInterpolator exists");
            assert_eq!(spline.start_time, 0.0);
            assert!((spline.stop_time - 1.3333334).abs() < 1e-6);
            assert_eq!(spline.spline_data_index, 6);
            assert_eq!(spline.basis_data_index, 7);
            assert_eq!(
                spline.translation,
                Vector3 {
                    x: -f32::MAX,
                    y: -f32::MAX,
                    z: -f32::MAX,
                }
            );
            assert_eq!(
                spline.rotation,
                Vector4 {
                    x: -f32::MAX,
                    y: -f32::MAX,
                    z: -f32::MAX,
                    w: -f32::MAX,
                }
            );
            assert_eq!(spline.scale, -f32::MAX);
            assert_eq!(spline.translation_handle, 0);
            assert_eq!(spline.rotation_handle, 63);
            assert_eq!(spline.scale_handle, 0xFFFF);
            eprintln!(
                "representative baliwog/swimhandtohandattackbackpower.kf: transform=({:?},{:?}, \
                 spline={}, basis={}, handles=({},{},{}))",
                spline.start_time,
                spline.stop_time,
                spline.spline_data_index,
                spline.basis_data_index,
                spline.translation_handle,
                spline.rotation_handle,
                spline.scale_handle
            );
            exercised += 1;
        }

        if let Some(path) = find_kf_by_suffix(&files, "creatures/deer/idleanims/graze.kf") {
            let mut parser = NifParser::new();
            parser.parse_file(&path).expect("deer graze.kf parses");
            assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
            let sequence = parser
                .parse_controller_sequence()
                .expect("legacy 10.2 NiControllerSequence decodes");
            assert_eq!(sequence.name, "SpecialIdle_Graze");
            assert_eq!(sequence.target_name, "Bip01");
            assert_eq!(sequence.controlled_blocks.len(), 40);
            assert_eq!(sequence.phase, 0.0);
            assert_eq!(sequence.start_time, 0.0);
            assert!((sequence.stop_time - 3.3333335).abs() < 1e-6);
            assert_eq!(sequence.frequency, 1.0);
            assert!(sequence.is_loop);
            let block = &sequence.controlled_blocks[0];
            assert_eq!(block.interpolator_index, 1);
            assert_eq!(block.controller_index, 0xFFFF_FFFF);
            assert_eq!(block.priority, 34);
            assert_eq!(block.string_palette_index, 2);
            assert_eq!(
                [
                    block.node_name_offset,
                    block.property_type_offset,
                    block.controller_type_offset,
                    block.controller_id_offset,
                    block.interpolator_id_offset,
                ],
                [0, 0xFFFF_FFFF, 6, 0xFFFF_FFFF, 0xFFFF_FFFF]
            );
            eprintln!(
                "representative deer/idleanims/graze.kf: name={} ncb={} accum={} stop={}",
                sequence.name,
                sequence.controlled_blocks.len(),
                sequence.target_name,
                sequence.stop_time
            );
            exercised += 1;
        }

        if let Some(path) = find_kf_by_suffix(&files, "creatures/sheep/idleanims/sleep.kf") {
            let mut parser = NifParser::new();
            parser.parse_file(&path).expect("sheep sleep.kf parses");
            assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
            let sequence = parser
                .parse_controller_sequence()
                .expect("legacy 10.1.0.106 NiControllerSequence decodes");
            assert_eq!(sequence.name, "SpecialIdle");
            assert_eq!(sequence.target_name, "Bip01");
            assert_eq!(sequence.controlled_blocks.len(), 45);
            assert_eq!(sequence.phase, 0.0);
            assert_eq!(sequence.start_time, 0.0);
            assert_eq!(sequence.stop_time, 10.0);
            assert_eq!(sequence.frequency, 1.0);
            assert!(!sequence.is_loop);
            let block = &sequence.controlled_blocks[0];
            assert_eq!(block.interpolator_index, 1);
            assert_eq!(block.controller_index, 0xFFFF_FFFF);
            assert_eq!(block.priority, 0);
            assert_eq!(block.string_palette_index, 0xFFFF_FFFF);
            assert_eq!(
                [
                    block.node_name_offset,
                    block.property_type_offset,
                    block.controller_type_offset,
                    block.controller_id_offset,
                    block.interpolator_id_offset,
                ],
                [0xFFFF_FFFF; 5]
            );
            eprintln!(
                "representative sheep/idleanims/sleep.kf: name={} ncb={} accum={} stop={}",
                sequence.name,
                sequence.controlled_blocks.len(),
                sequence.target_name,
                sequence.stop_time
            );
            exercised += 1;
        }

        if full_corpus {
            assert_eq!(exercised, 5, "full corpus must exercise all five files");
        } else {
            assert!(
                exercised >= 4,
                "expected at least the four Oblivion representative files, got {exercised}"
            );
        }
    }

    #[test]
    fn controller_manager_resolves_sequences_and_text_keys() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &[
                "NiNode",
                "NiControllerManager",
                "NiControllerSequence",
                "NiTextKeyExtraData",
            ],
            &[0, 1, 2, 3],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(controller_manager_body(&[2], 0xFFFF_FFFF));
        built.block(controller_sequence_body(3, 0)); // cycle type 0 → loop
        built.block(text_key_body(&[(0.5, ""), (1.25, "start")]));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());

        let manager = parser
            .parse_controller_manager()
            .expect("the manager block is in the file");
        // The block carries no name and the original never writes one.
        assert_eq!(manager.name, "");
        assert_eq!(manager.controller_sequence_count, 1);
        assert_eq!(manager.object_palette_index, 0xFFFF_FFFF);
        assert_eq!(manager.last_time.to_bits(), 0.0f32.to_bits());
        assert_eq!(manager.sequences.len(), 1);

        let sequence = &manager.sequences[0];
        assert_eq!(sequence.name, "walk");
        assert_eq!(sequence.controller_manager_index, 1);
        assert_eq!(sequence.target_name, "root");
        assert_eq!(sequence.frequency.to_bits(), 1.5f32.to_bits());
        assert_eq!(sequence.start_time.to_bits(), 0.25f32.to_bits());
        assert_eq!(sequence.stop_time.to_bits(), 2.75f32.to_bits());
        assert_eq!(sequence.duration.to_bits(), 2.5f32.to_bits());
        assert_eq!(sequence.phase.to_bits(), 0.0f32.to_bits());
        assert!(sequence.is_loop);

        assert_eq!(sequence.controlled_blocks.len(), 1);
        let controlled = &sequence.controlled_blocks[0];
        assert_eq!(controlled.interpolator_index, 3);
        assert_eq!(controlled.controller_index, 7);
        assert_eq!(controlled.priority, 2);
        assert_eq!(controlled.string_palette_index, 0xFFFF_FFFF);
        assert_eq!(controlled.node_name_offset, 1);
        assert_eq!(controlled.property_type_offset, 2);
        assert_eq!(controlled.controller_type_offset, 3);
        assert_eq!(controlled.controller_id_offset, 4);
        assert_eq!(controlled.interpolator_id_offset, 5);
        // Seeded exactly as the original seeds them while reading.
        assert_eq!(controlled.keyframe_data_index, 7);
        assert_eq!(controlled.resolved_bone_index, -1);
        // Seeds only: the reader leaves them at the defaults; resolve reads
        // target_node_index back and fills resolved_bone_index and clip —
        // it never writes target_node_index itself.
        assert_eq!(controlled.target_node_index, 0);
        assert_eq!(controlled.clip.name, "");
        assert_eq!(controlled.clip.frequency.to_bits(), 1.0f32.to_bits());

        // Text keys: the original reads each value as a string *reference*
        // (readStringRef), so the length prefix becomes the placeholder — the
        // string itself is never consumed. The differential oracle compares
        // these placeholders byte for byte.
        assert_eq!(sequence.text_keys.len(), 2);
        assert_eq!(sequence.text_keys[0].time.to_bits(), 0.5f32.to_bits());
        assert_eq!(sequence.text_keys[0].value, "string_0");
        assert_eq!(sequence.text_keys[1].time.to_bits(), 1.25f32.to_bits());
        assert_eq!(sequence.text_keys[1].value, "string_5");

        // The S2 reader resolves the stored SizedStrings without touching the
        // placeholder path above.
        let real = parser
            .parse_controller_sequence_real_text_keys()
            .expect("the text key block is readable as SizedStrings");
        assert_eq!(real.len(), 2);
        assert_eq!(real[0].value, "");
        assert_eq!(real[1].time.to_bits(), 1.25f32.to_bits());
        assert_eq!(real[1].value, "start");

        // The standalone entry point finds the same block.
        let standalone = parser
            .parse_controller_sequence()
            .expect("the sequence block is in the file");
        assert_eq!(standalone, *sequence);
    }

    /// Four-block fixture (root, manager, sequence, text keys) shared by the
    /// resolve tests: one parsed sequence with two controlled blocks — the
    /// first seeded like the reader seeds it (keyframe index 7, target 0),
    /// the second with controller 0 so both of its indices start at 0.
    fn resolve_fixture() -> (NifParser, ControllerManager) {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &[
                "NiNode",
                "NiControllerManager",
                "NiControllerSequence",
                "NiTextKeyExtraData",
            ],
            &[0, 1, 2, 3],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(controller_manager_body(&[2], 0xFFFF_FFFF));
        built.block(controller_sequence_body_with_blocks(
            vec![
                controlled_block_body(3, 7, 2, 0xFFFF_FFFF, [1, 2, 3, 4, 5]),
                controlled_block_body(4, 0, 1, 0xFFFF_FFFF, [6, 7, 8, 9, 10]),
            ],
            3,
            0,
        ));
        built.block(text_key_body(&[(0.5, "")]));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        // The bounds check runs against the block array: one entry per block.
        assert_eq!(parser.nodes().len(), 4);
        let manager = parser
            .parse_controller_manager()
            .expect("the manager block is in the file");
        (parser, manager)
    }

    /// One keyframe-data entry with a rotation key at t=2 carrying a
    /// non-default quaternion (so a dropped or zeroed rotation fails a test)
    /// and a translation key at t=0.5, the array the resolve tests index
    /// into.
    fn resolve_keyframe_data() -> Vec<KeyframeData> {
        vec![KeyframeData {
            rotation_keys: vec![QuaternionKey {
                time: 2.0,
                value: Vector4 {
                    x: 0.1,
                    y: 0.2,
                    z: 0.3,
                    w: 0.9,
                },
                ..Default::default()
            }],
            translations: Vector3KeyGroup {
                interpolation: 1,
                keys: vec![Vector3Key {
                    time: 0.5,
                    value: Vector3 {
                        x: 1.0,
                        ..Default::default()
                    },
                    ..Default::default()
                }],
            },
            ..Default::default()
        }]
    }

    /// The single `NiStringPalette` block retail `demdooranim01.nif` ships:
    /// 67 bytes of NUL-separated names with `Length` repeating the size.
    fn retail_palette_body() -> Vec<u8> {
        let names = b"DEMdoorAnim01Door\0NiTransformController\0DEMdoorAnim01Door NonAccum\0";
        let mut body = (names.len() as u32).to_le_bytes().to_vec();
        body.extend_from_slice(names);
        body.extend_from_slice(&(names.len() as u32).to_le_bytes());
        body
    }

    /// Parses that palette and reads the three identifiers back by offset —
    /// the access pattern the engine uses — plus the three ways a lookup
    /// yields nothing: the `0xFFFF` sentinel, an offset at the end of the
    /// blob, and a block index that is not a palette.
    #[test]
    fn string_palette_reads_retail_names_by_offset() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiStringPalette"],
            &[0],
        );
        let mut built = Built::with_header(header);
        built.block(retail_palette_body());
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());

        let palette = parser
            .parse_string_palette(0)
            .expect("the palette block is the file's only block");
        assert_eq!(palette.palette.len(), 67);
        assert_eq!(palette.declared_length, 67);
        assert_eq!(palette.name_at(0), Some("DEMdoorAnim01Door"));
        assert_eq!(palette.name_at(18), Some("NiTransformController"));
        assert_eq!(palette.name_at(40), Some("DEMdoorAnim01Door NonAccum"));
        assert_eq!(palette.name_at(0xFFFF), None);
        assert_eq!(palette.name_at(67), None);
        assert!(parser.parse_string_palette(0xFFFF_FFFF).is_none());
    }

    #[test]
    fn resolve_controller_references_fills_in_range_references() {
        let (parser, mut manager) = resolve_fixture();
        {
            let block = &mut manager.sequences[0].controlled_blocks[0];
            // The reader left target_node_index at its default and seeded
            // keyframe_data_index at the controller index (7); retarget both
            // into range for this run.
            block.target_node_index = 1;
            block.keyframe_data_index = 0;
        }

        parser.resolve_controller_references(&mut manager, &resolve_keyframe_data());

        let first = &manager.sequences[0].controlled_blocks[0];
        assert_eq!(first.resolved_bone_index, 1);
        assert_eq!(first.clip.name, "");
        assert_eq!(first.clip.frequency.to_bits(), 1.0f32.to_bits());
        assert_eq!(first.clip.duration.to_bits(), 2.0f32.to_bits());
        assert_eq!(first.clip.keyframes.len(), 2);
        // Sorted by time: the translation key comes first.
        assert_eq!(first.clip.keyframes[0].time.to_bits(), 0.5f32.to_bits());
        assert_eq!(
            first.clip.keyframes[0].translation,
            Vector3 {
                x: 1.0,
                ..Default::default()
            }
        );
        assert_eq!(
            first.clip.keyframes[0].scale.to_bits(),
            1.0f32.to_bits() // NIFKeyframe's default scale
        );
        assert_eq!(first.clip.keyframes[1].time.to_bits(), 2.0f32.to_bits());
        // The rotation key's value travels into the clip unchanged, and the
        // translation-created keyframe keeps the default rotation.
        assert_eq!(
            first.clip.keyframes[1].rotation,
            Vector4 {
                x: 0.1,
                y: 0.2,
                z: 0.3,
                w: 0.9
            }
        );
        assert_eq!(first.clip.keyframes[0].rotation, Vector4::default());

        // The second block starts with both indices at 0: target 0 is in
        // range for a four-block file and keyframe index 0 selects the one
        // entry, so resolve fills it from its seeds alone.
        let second = &manager.sequences[0].controlled_blocks[1];
        assert_eq!(second.resolved_bone_index, 0);
        assert_eq!(second.clip, first.clip);
    }

    #[test]
    fn resolve_controller_references_keeps_out_of_range_blocks_untouched() {
        let (parser, mut manager) = resolve_fixture();
        // A clip the resolver must not touch: preset to something that is
        // not the default, so an implementation that resets an out-of-range
        // clip cannot pass this test.
        let preset = AnimationClip {
            name: "preset".to_string(),
            duration: 9.5,
            ..AnimationClip::default()
        };
        {
            let block = &mut manager.sequences[0].controlled_blocks[0];
            // nodes.len() == 4, so 4 is one past the last block; the array
            // below holds one entry, so index 1 is one past it too.
            block.target_node_index = 4;
            block.keyframe_data_index = 1;
            block.clip = preset.clone();
        }

        parser.resolve_controller_references(&mut manager, &resolve_keyframe_data());

        let block = &manager.sequences[0].controlled_blocks[0];
        assert_eq!(block.resolved_bone_index, -1);
        assert_eq!(block.clip, preset);

        // The same with every index at its maximum: both lookups stay out
        // and the preset clip survives again.
        {
            let block = &mut manager.sequences[0].controlled_blocks[0];
            block.target_node_index = u32::MAX;
            block.keyframe_data_index = u32::MAX;
        }
        parser.resolve_controller_references(&mut manager, &resolve_keyframe_data());
        let block = &manager.sequences[0].controlled_blocks[0];
        assert_eq!(block.resolved_bone_index, -1);
        assert_eq!(block.clip, preset);
    }

    #[test]
    fn resolve_controller_references_on_empty_inputs_is_a_no_op() {
        let (parser, mut manager) = resolve_fixture();
        // No keyframe data: every clip lookup misses and stays default, while
        // the in-range node targets still resolve.
        parser.resolve_controller_references(&mut manager, &[]);
        let first = &manager.sequences[0].controlled_blocks[0];
        assert_eq!(first.resolved_bone_index, 0); // default target 0 < 4
        assert_eq!(first.clip, AnimationClip::default());

        // No sequences at all: nothing to walk, nothing to panic on.
        let mut empty = ControllerManager::default();
        parser.resolve_controller_references(&mut empty, &resolve_keyframe_data());
        assert!(empty.sequences.is_empty());
    }

    #[test]
    fn keyframe_data_to_clip_merges_by_time_and_sorts() {
        let data = KeyframeData {
            rotation_keys: vec![
                QuaternionKey {
                    time: 1.0,
                    value: Vector4 {
                        x: 0.5,
                        y: 0.5,
                        z: 0.0,
                        w: 0.7071,
                    },
                    ..Default::default()
                },
                QuaternionKey {
                    time: 0.5,
                    ..Default::default()
                },
            ],
            translations: Vector3KeyGroup {
                interpolation: 1,
                keys: vec![
                    Vector3Key {
                        time: 0.5,
                        value: Vector3 {
                            x: 2.0,
                            ..Default::default()
                        },
                        ..Default::default()
                    },
                    // Within 0.001 of the 0.5 key: merges, overwriting the
                    // translation the earlier merge wrote, as the original's
                    // assignment does.
                    Vector3Key {
                        time: 0.5005,
                        value: Vector3 {
                            x: 3.0,
                            ..Default::default()
                        },
                        ..Default::default()
                    },
                    Vector3Key {
                        time: 0.6,
                        value: Vector3 {
                            x: 4.0,
                            ..Default::default()
                        },
                        ..Default::default()
                    },
                ],
            },
            scales: FloatKeyGroup {
                interpolation: 1,
                keys: vec![FloatKey {
                    time: 0.6,
                    value: 2.5,
                    ..Default::default()
                }],
            },
            ..Default::default()
        };

        let clip = data.to_clip();
        // Rotation at 0.5 and 1.0, translation at 0.5 (x2 then x3), a new
        // keyframe at 0.6 that its scale merges into: three in the end.
        assert_eq!(clip.keyframes.len(), 3);
        assert_eq!(clip.duration.to_bits(), 1.0f32.to_bits());
        assert_eq!(clip.name, "");
        assert_eq!(clip.frequency.to_bits(), 1.0f32.to_bits());

        assert_eq!(clip.keyframes[0].time.to_bits(), 0.5f32.to_bits());
        assert_eq!(
            clip.keyframes[0].translation,
            Vector3 {
                x: 3.0,
                ..Default::default()
            }
        );
        assert_eq!(clip.keyframes[0].scale.to_bits(), 1.0f32.to_bits());

        assert_eq!(clip.keyframes[1].time.to_bits(), 0.6f32.to_bits());
        assert_eq!(
            clip.keyframes[1].translation,
            Vector3 {
                x: 4.0,
                ..Default::default()
            }
        );
        assert_eq!(clip.keyframes[1].scale.to_bits(), 2.5f32.to_bits());

        assert_eq!(clip.keyframes[2].time.to_bits(), 1.0f32.to_bits());
        assert_eq!(clip.keyframes[2].translation, Vector3::default());
        assert_eq!(clip.keyframes[2].scale.to_bits(), 1.0f32.to_bits());
        // The rotation value arrives unchanged on the sorted keyframe.
        assert_eq!(
            clip.keyframes[2].rotation,
            Vector4 {
                x: 0.5,
                y: 0.5,
                z: 0.0,
                w: 0.7071
            }
        );
    }

    #[test]
    fn keyframe_data_to_clip_merge_epsilon_is_strict() {
        let data = KeyframeData {
            translations: Vector3KeyGroup {
                interpolation: 1,
                keys: vec![
                    Vector3Key {
                        time: 0.0,
                        value: Vector3 {
                            x: 1.0,
                            ..Default::default()
                        },
                        ..Default::default()
                    },
                    // An exact 0.001 gap fails the original's strict
                    // `abs(diff) < 0.001` test and stays a separate key.
                    Vector3Key {
                        time: 0.001,
                        value: Vector3 {
                            x: 2.0,
                            ..Default::default()
                        },
                        ..Default::default()
                    },
                ],
            },
            ..Default::default()
        };

        let clip = data.to_clip();
        assert_eq!(clip.keyframes.len(), 2);
        assert_eq!(clip.duration.to_bits(), 0.001f32.to_bits());
        assert_eq!(
            clip.keyframes[1].translation,
            Vector3 {
                x: 2.0,
                ..Default::default()
            }
        );
    }

    #[test]
    fn keyframe_data_to_clip_of_empty_data_is_an_empty_clip() {
        let clip = KeyframeData::default().to_clip();
        assert!(clip.keyframes.is_empty());
        assert_eq!(clip.duration.to_bits(), 0.0f32.to_bits());
        assert_eq!(clip.name, "");
        assert_eq!(clip.frequency.to_bits(), 1.0f32.to_bits());
    }

    #[test]
    fn controller_manager_is_absent_without_the_block() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode"],
            &[0],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.parse_controller_manager().is_none());
        assert!(parser.parse_controller_sequence().is_none());
    }

    #[test]
    fn controller_manager_over_the_sequence_limit_is_rejected() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode", "NiControllerManager"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        // One reference over MAX_CONTROLLER_SEQUENCES (4096): the walker still
        // measures the block, but the reader rejects it — as the original does.
        built.block(controller_manager_body(&[0u32; 4097], 0));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert!(parser.parse_controller_manager().is_none());
    }

    #[test]
    fn sequence_over_the_controlled_block_limit_is_dropped_not_fatal() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode", "NiControllerManager", "NiControllerSequence"],
            &[0, 1, 2],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Root"));
        built.block(controller_manager_body(&[2], 0xFFFF_FFFF));
        // One block over MAX_CONTROLLED_BLOCKS (4096): the original logs the
        // sequence off and keeps the manager — so the manager still parses,
        // with the over-limit sequence skipped.
        let oversized = vec![controlled_block_body(3, 7, 2, 0, [0; 5]); 4097];
        built.block(controller_sequence_body_with_blocks(
            oversized,
            0xFFFF_FFFF,
            0,
        ));
        let (bytes, _) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        let manager = parser
            .parse_controller_manager()
            .expect("the manager itself is well-formed");
        assert_eq!(manager.controller_sequence_count, 1);
        assert!(manager.sequences.is_empty());
    }

    /// Phase 30's animation consumers (`phase30_integration_test`,
    /// `world_loader`) run these readers over real Oblivion assets, so the
    /// round trip has to hold on retail data too — and the retail files also
    /// pin the alignment precondition of the original's u32 name read: a
    /// non-empty text key name would shift `numKeys` into the string bytes.
    #[test]
    fn retail_animation_readers_stay_in_range() {
        let root = std::env::var("OBLIVION_MESHES").unwrap_or_else(|_| {
            String::from(r"C:\Users\hiroki.kogarumai\Oblivion_Android\meshes_extracted")
        });
        if !std::path::Path::new(&root).exists() {
            eprintln!("skipping: retail extraction not available at {root}");
            return;
        }
        let candidates = [
            r"meshes\architecture\castle\kvatch\stonewallgatedoor01.nif",
            r"meshes\magiceffects\alteration.nif",
            r"meshes\magiceffects\binditem.nif",
        ];
        let mut exercised = 0;
        for relative in candidates {
            let path = format!(r"{root}\{relative}");
            let mut parser = NifParser::new();
            if parser.parse_file(&path).is_err() {
                eprintln!("skipping: retail mesh not available at {path}");
                continue;
            }

            // The original reads the text key block name as a bare u32, so it
            // only lands on Num Keys while the name is empty.
            let raw = std::fs::read(&path).expect("mesh re-readable");
            for index in parser.find_blocks_of_type("NiTextKeyExtraData") {
                let offset = parser
                    .locate_block_body(index)
                    .expect("walked text key block locates");
                let name_length = u32::from_le_bytes(raw[offset..offset + 4].try_into().unwrap());
                assert_eq!(name_length, 0, "{relative} text key block {index} named");
            }

            let manager = parser
                .parse_controller_manager()
                .expect("animated retail file carries a NiControllerManager");
            assert!(!manager.sequences.is_empty());
            assert!(manager.sequences.len() as u32 <= manager.controller_sequence_count);
            assert!(manager
                .sequences
                .iter()
                .any(|sequence| !sequence.text_keys.is_empty()));
            for sequence in &manager.sequences {
                // Retail sequences are never inverted (stop < start), but a
                // zero-span one exists: binditem.nif ships two sequences with
                // start = stop = 0, so "> 0" is not a retail invariant.
                assert!(!sequence.name.is_empty());
                assert!(sequence.duration.is_finite());
                assert!(sequence.duration >= 0.0);
                for key in &sequence.text_keys {
                    assert!(key.value.starts_with("string_"));
                    assert!(key.time.is_finite());
                }
            }

            // phase30 only checks the strict invariants on its first candidate
            // (the animated door) and only for its first five sequences.
            if relative.ends_with("stonewallgatedoor01.nif") {
                for sequence in manager.sequences.iter().take(5) {
                    assert!(!sequence.name.is_empty());
                    assert!(sequence.duration > 0.0);
                }
            }

            // The standalone entry point agrees with the manager's view.
            let standalone = parser
                .parse_controller_sequence()
                .expect("the sequence block is in the file");
            assert!(!standalone.name.is_empty());

            exercised += 1;
        }

        assert!(
            exercised > 0,
            "no animated retail meshes available; the extraction moved?"
        );
        eprintln!("retail animation readers exercised {exercised} file(s)");
    }

    /// bhkCylinderShape body (nif.xml, 64 B): Material | Radius | Unused01[8] |
    /// Vertex A | Vertex B | Cylinder Radius | Unused02[12].
    fn bhk_cylinder() -> Vec<u8> {
        let mut body = Vec::new();
        body.extend_from_slice(&0u32.to_le_bytes()); // Material
        body.extend_from_slice(&0.05f32.to_le_bytes()); // Radius (shell)
        body.extend_from_slice(&[0u8; 8]); // Unused 01
        for value in [0.0f32, 0.0, 0.0, 1.0] {
            body.extend_from_slice(&value.to_le_bytes()); // Vertex A
        }
        for value in [0.0f32, 0.0, 2.0, 1.0] {
            body.extend_from_slice(&value.to_le_bytes()); // Vertex B
        }
        body.extend_from_slice(&0.5f32.to_le_bytes()); // Cylinder Radius
        body.extend_from_slice(&[0u8; 12]); // Unused 02
        body
    }

    #[test]
    fn cylinder_shape_reads_the_nifxml_layout() {
        let header = gamebryo_header(
            "Gamebryo File Format, Version 20.0.0.5",
            0x1400_0005,
            11,
            11,
            &["NiNode", "bhkCylinderShape"],
            &[0, 1],
        );
        let mut built = Built::with_header(header);
        built.block(ninode_table("Scene"));
        built.block(bhk_cylinder());
        let (bytes, blocks) = built.trailer(&[0]);

        let parser = parse(&bytes);
        assert!(parser.are_blocks_walked(), "{}", parser.walk_error());
        assert_eq!(parser.block_body_offset(1), blocks[1].0);
        assert_eq!(parser.block_body_end(1), blocks[1].1);
        assert_eq!(blocks[1].1 - blocks[1].0, 64);

        let (shape, complete) = parser.parse_shape().expect("the file carries a cylinder");
        assert!(complete);
        assert_eq!(shape.shape_type, ShapeType::Cylinder);
        assert_eq!(shape.radius, 0.5);
        assert_eq!(shape.height, 2.0);
        assert_eq!(shape.center.z, 1.0);
        assert_eq!(shape.vertices.len(), 2);
        assert_eq!(shape.vertices[1].z, 2.0);
    }
}
