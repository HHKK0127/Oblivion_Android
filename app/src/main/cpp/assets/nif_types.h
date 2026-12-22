#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <array>
#include <glm/glm.hpp>

// NIF file header constants
#define NIF_MAGIC "Gamebryo File Format, Version"
#define NIF_VERSION_OBLIVION "20.0.0.5"
#define NIF_VERSION_SKYRIM "20.2.0.7"

// NIF block type IDs (string-based, mapped via NIFBlockTypeMap)
enum class NIFBlockType : uint32_t {
    Unknown = 0,
    // Core scene graph
    NiNode,
    NiTriShape,
    NiTriStrips,
    NiTexturingProperty,
    NiMaterialProperty,
    NiAlphaProperty,
    NiVertexColorProperty,
    NiZBufferProperty,
    NiProperty,
    // Skinning
    NiSkinInstance,
    NiSkinData,
    NiSkinPartition,
    // Animation
    NiControllerManager,
    NiControllerSequence,
    NiKeyframeController,
    NiKeyframeData,
    NiTextKeyExtraData,
    NiTransformController,
    // Physics (Havok)
    bhkCollisionObject,
    bhkRigidBody,
    bhkRigidBodyCInfo,
    bhkShape,
    bhkBoxShape,
    bhkSphereShape,
    bhkCapsuleShape,
    bhkConvexVerticesShape,
    bhkMeshShape,
    bhkPackedNiTriStripsShape,
    bhkMoppBvTreeShape,
    bhkCollisionFilter,
    NumTypes
};

// NIF structures
//
// Header layout verified against 322 meshes sampled from Oblivion - Meshes.bsa,
// covering every family present in the archive:
//
//   Gamebryo File Format, Version 20.0.0.4 / 20.0.0.5   (u8 endian byte = 1)
//   Gamebryo File Format, Version 10.2.0.0 / 10.1.0.106 (no endian byte)
//   NetImmerse File Format, Version 10.0.1.0            (compact legacy header)
//
// Gamebryo layout:
//
//   magic line            "Gamebryo File Format, Version X.X.X.X\n" (39..41 bytes)
//   u32  version          e.g. 0x0A01006A = 10.1.0.106, 0x14000004 = 20.0.0.4
//   u8   endian           present only when version >= 0x14000000 (always 1)
//   u32  userVersion      10 or 11
//   u32  numObjects       block count of the NiObject array
//   u32  unknownField     unidentified; 11 for 20.0.0.4, 5 for 10.1.0.106, 6 for 10.2.0.0
//   bzstring creator      "ccafasso" / "cmeister" / empty
//   bzstring processScript
//   bzstring exportScript
//   u16  numBlockTypes
//   (u32 len + chars) x numBlockTypes   block type name table
//   u16  blockTypeIndices[numObjects]   one type index per block, all < numBlockTypes
//   u32  numGroups        0 in every sampled mesh
//   u32  groups[numGroups] always empty, so block 0 begins right after numGroups
//   <block 0 body>        begins with the inline object name, see below
//
// The inline object name of block 0 (and of every NiObjectNET-derived block) is
// always a SizedString: a u32 length followed by that many bytes. The bytes are
// not NUL terminated and the length counts them exactly, so a 18 byte length
// precedes an 18 byte name.
//
// NetImmerse legacy layout differs only in the preamble:
//
//   magic line            "NetImmerse File Format, Version 10.0.1.0\n"
//   u32  version          0x0A000100
//   u32  numObjects       block count, read straight after the version
//   u16  numBlockTypes    then the same type table, index array and string tail
struct NIFHeader {
    char magic[256] = {};      // "Gamebryo File Format, Version X.X.X.X"
    uint32_t version = 0;      // Version number
    uint8_t endian = 0;        // Endian byte, valid only when hasEndianByte is true
    bool hasEndianByte = false;// True for the 20.0.0.x family and later
    bool legacyNetImmerse = false; // True for the compact NetImmerse 10.0.1.0 header
    // False for the pre-5.0.0.1 meshes, which predate the block type table: the
    // header holds only the version and the block count, and every block body is
    // introduced by its own inline SizedString type name. nif.xml gates both
    // "Num Block Types" and "Block Type Index" at 5.0.0.1 and "User Version" at
    // 10.0.1.8, so nothing else sits between the block count and block 0.
    bool hasBlockTypeTable = true;
    uint32_t userVersion = 0;  // User version
    uint32_t numObjects = 0;   // Number of blocks in the file
    uint32_t unknownField = 0; // Block stream (BS) version: 11 for 20.0.0.4, 5 for 10.1.0.106, 6 for 10.2.0.0
    uint32_t numGroups = 0;    // Number of block groups; 0 in every sampled mesh
    std::string creator;       // Creator string
    std::string processScript; // Process script string
    std::string exportScript;  // Export script string
    std::vector<std::string> blockTypeNames;  // One entry per distinct block type
    std::vector<uint16_t> blockTypeIndices;   // One entry per block
    size_t blockDataOffset = 0; // File offset at which block 0 begins
};

struct NIFVector3 {
    float x, y, z;
    
    NIFVector3() : x(0), y(0), z(0) {}
    NIFVector3(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
    
    glm::vec3 toGLM() const {
        return glm::vec3(x, y, z);
    }
};

struct NIFVector4 {
    float x, y, z, w;
    
    NIFVector4() : x(0), y(0), z(0), w(1) {}
    NIFVector4(float vx, float vy, float vz, float vw) : x(vx), y(vy), z(vz), w(vw) {}
};

struct NIFMatrix3x3 {
    float m[3][3];
    
    NIFMatrix3x3() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                m[i][j] = (i == j) ? 1.0f : 0.0f;
            }
        }
    }
};

// NIF Block Header (for each block in the file)
struct NIFBlockHeader {
    std::string blockType;     // Type name (e.g., "NiNode", "NiTriShape")
    uint32_t blockSize;        // Size of the block data
    uint32_t blockIndex;       // Index in the object array
};

// NIF Transformation Matrix
struct NIFTransform {
    NIFMatrix3x3 rotation;
    NIFVector3 translation;
    float scale;
    
    NIFTransform() : scale(1.0f) {}
    
    glm::mat4 toGLMMatrix4() const {
        // Create identity matrix by translating at origin
        glm::mat4 result = glm::translate(glm::mat4(), glm::vec3(0.0f, 0.0f, 0.0f));

        // Set rotation (3x3 upper-left, with scale)
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                result[i][j] = rotation.m[i][j] * scale;
            }
        }

        // Set translation (last row, first 3 columns)
        result[3][0] = translation.x;
        result[3][1] = translation.y;
        result[3][2] = translation.z;

        return result;
    }
    
    NIFMatrix3x3 m;
};

// NIF Triangle Data
struct NIFTriangle {
    uint16_t v0, v1, v2;  // Vertex indices
};

// NIF Geometry Data (used by NiTriShape and NiTriStrips)
struct NIFGeometry {
    std::string name;
    NIFTransform transform;
    std::vector<NIFVector3> vertices;
    std::vector<NIFVector3> normals;
    std::vector<NIFVector4> colors;
    std::vector<glm::vec2> texCoords;
    std::vector<NIFTriangle> triangles;
    // #236: NiTriStripsData keeps its raw payload before triangle expansion.
    // `declaredVertexCount` is the on-disk Num Vertices (the array is absent
    // when Has Vertices is 0), `stripTriangleCount` is Num Triangles and the
    // two vectors are the strip lengths and point indices exactly as stored.
    uint32_t declaredVertexCount = 0;
    uint32_t stripTriangleCount = 0;
    std::vector<uint16_t> stripLengths;
    std::vector<uint16_t> stripPoints;
    
    // Material/Texture references
    std::string diffuseTexture;
    std::string normalTexture;
    // Block table indices of the attached properties, or 0xFFFFFFFF when the
    // scene block has none. Set by NIFParser::parseGeometryNode().
    uint32_t materialPropertyIndex = 0xFFFFFFFFu;
    uint32_t texturingPropertyIndex = 0xFFFFFFFFu;
};

// NIF Node (base structure)
struct NIFNode {
    std::string name;
    uint32_t nodeIndex = 0;
    int32_t parentIndex = -1;               // -1 if root
    std::vector<int32_t> childIndices;
    uint16_t blockTypeIndex = 0;            // Index into NIFHeader::blockTypeNames
    std::string blockTypeName;              // Resolved block type, e.g. "NiNode"

    // Node-specific data
    NIFTransform transform;
    bool hasGeometry = false;
    NIFGeometry geometry;
};

// ============================================
// Phase 30: Collision (bhkCollisionObject)
// ============================================

enum class CollisionShapeType : uint32_t {
    None = 0,
    Box,
    Sphere,
    Capsule,
    ConvexHull,
    TriMesh,
    MoppBvTree,
    List,
    // #236: appended so the existing numbers stay put; nif_ffi.h carries the
    // same numbering. Transform = bhkTransformShape, MultiSphere =
    // bhkMultiSphereShape.
    Transform,
    MultiSphere
};

struct CollisionShape {
    CollisionShapeType type = CollisionShapeType::None;
    NIFVector3 center;
    NIFVector3 halfExtents;
    float radius = 0.0f;
    float height = 0.0f;
    std::vector<NIFVector3> vertices;
    // Convex-hull planes (hkVector4: xyz=normal, w=offset). #236: the reader
    // used to skip them.
    std::vector<NIFVector4> planes;
    std::vector<NIFTriangle> triangles;
    std::vector<uint8_t> moppData;
    uint32_t moppDataSize = 0;
    uint32_t childShapeRef = 0;                     // bhkMoppBvTreeShape
    std::vector<uint32_t> stripsDataRefs;           // bhkNiTriStripsShape
    std::vector<uint32_t> subShapeRefs;             // bhkListShape
};

struct RigidBodyInfo {
    float mass = 1.0f;
    float friction = 0.5f;
    float restitution = 0.3f;
    NIFVector3 linearVelocity;
    NIFVector3 angularVelocity;
    NIFTransform transform;
    uint32_t collisionGroup = 0;
    uint32_t collisionFilter = 0;
    bool isTrigger = false;
    // #236: fields the reader used to skip. Kept so the oracle compares them.
    uint32_t collisionResponse = 0;
    float linearDamping = 0.0f;
    float angularDamping = 0.0f;
    float maxLinearVelocity = 0.0f;
    float maxAngularVelocity = 0.0f;
};

struct CollisionObject {
    uint32_t nodeIndex = 0;
    uint32_t rigidBodyIndex = 0;
    CollisionShape shape;
    RigidBodyInfo bodyInfo;
    std::string targetName;
};

// #236: one NiTriStripsData block, decoded without expanding its strips.
struct NIFTriStripsData {
    uint32_t bodySize = 0;          // measured body, past the per-block prefix
    uint32_t vertexCount = 0;       // Num Vertices as declared on disk
    std::vector<NIFVector3> vertices;
    uint32_t triangleCount = 0;     // Num Triangles as declared on disk
    std::vector<uint16_t> stripLengths;
    std::vector<uint16_t> stripPoints;
};

// ============================================
// Phase 30: Skinning (NiSkinInstance/Partition)
// ============================================

struct NIFVertexWeight {
    uint16_t vertexIndex = 0;
    float weight = 0.0f;
};

struct NIFBoneData {
    NIFTransform skinTransform;
    std::vector<NIFVertexWeight> vertexWeights;
};

struct NIFSkinData {
    std::string name;
    uint32_t numBones = 0;
    std::vector<NIFBoneData> boneData;
    NIFMatrix3x3 rootRotation;
    NIFVector3 rootTranslation;
    float rootScale = 1.0f;
};

// GPU packed data (4 bones per vertex)
struct GPUVertexWeight {
    uint16_t boneIndices[4] = {0, 0, 0, 0};
    float weights[4] = {0.0f, 0.0f, 0.0f, 0.0f};
};

struct GPUBonePalette {
    std::vector<uint16_t> bones;
};

struct NIFSkinPartition {
    struct Partition {
        GPUBonePalette bonePalette;
        std::vector<GPUVertexWeight> packedWeights;
        std::vector<uint16_t> indices;
        uint32_t numVertices = 0;
        uint32_t numTriangles = 0;
        std::vector<NIFTriangle> triangles;
    };
    std::vector<Partition> partitions;
    uint32_t maxBonesPerPartition = 4;
    uint32_t maxBonesPerVertex = 4;
};

struct NIFSkinInstance {
    uint32_t skinDataIndex = 0;
    uint32_t skinPartitionIndex = 0;
    uint32_t skeletonRootIndex = 0;
    std::vector<uint32_t> boneNodeIndices;
    std::string name;
};

struct NIFBone {
    std::string name;
    int32_t boneIndex = 0;
    int32_t parentBoneIndex = -1;
    NIFTransform localTransform;
    glm::mat4 inverseBindMatrix;  // default = identity
};

struct BoneState {
    glm::mat4 localTransform;     // default = identity
    glm::mat4 worldTransform;     // default = identity
    glm::mat4 skinningMatrix;     // default = identity
};

// ============================================
// Phase 30: Animation (NiControllerManager/Sequence)
// ============================================

enum class InterpolationType : uint32_t {
    Constant = 0,
    Linear = 1,
    Quadratic = 2,
    TBC = 3,
    XYZ = 4
};

struct NIFKeyframe {
    float time = 0.0f;
    NIFVector4 rotation;
    NIFVector3 translation;
    float scale = 1.0f;
    NIFVector4 forwardTangent;
    NIFVector4 backwardTangent;
    // Bit 0 / 1 / 2 = translation / rotation / scale supplied (spline or a
    // finite static value). A compact B-spline channel that carries neither
    // leaves its bit clear so the NPC runtime fills the skeleton rest value.
    uint8_t validMask = 0x07;
};

struct NIFTextKey {
    float time = 0.0f;
    std::string value;
};

struct NIFAnimationClip {
    std::string name;
    float duration = 0.0f;
    float frequency = 1.0f;
    std::vector<NIFKeyframe> keyframes;
};

// NiKeyframeData block (resolved from NIF file)
struct NIFKeyframeData {
    uint32_t index = 0;
    NIFAnimationClip clip;
};

struct NIFKeyframeController {
    uint32_t targetNodeIndex = 0;
    uint32_t keyframeDataIndex = 0;
    NIFAnimationClip clip;
    // Phase 30: resolved bone index for fast lookup
    int32_t resolvedBoneIndex = -1;
    // Name resolved from the sequence's NiStringPalette Node Name offset.
    // Empty when nodeNameOffset is the 0xFFFF sentinel or the palette lookup
    // did not resolve.
    std::string targetName;

    // Raw NiControllerSequence::ControlledBlock fields (version 20.0.0.4).
    // Node and controller names are not stored inline; they live in the
    // sequence's NiStringPalette and are addressed by these offsets.
    uint32_t interpolatorIndex = 0;
    uint32_t controllerIndex = 0;
    uint32_t stringPaletteIndex = 0;
    uint8_t priority = 0;
    uint32_t nodeNameOffset = 0;
    uint32_t propertyTypeOffset = 0;
    uint32_t controllerTypeOffset = 0;
    uint32_t controllerIdOffset = 0;
    uint32_t interpolatorIdOffset = 0;
};

struct NIFControllerSequence {
    std::string name;
    uint32_t controllerManagerIndex = 0;
    std::string targetName;
    float duration = 0.0f;
    float frequency = 1.0f;
    float phase = 0.0f;
    float startTime = 0.0f;
    float stopTime = 0.0f;
    bool loop = false;
    std::vector<NIFKeyframeController> controlledBlocks;
    // Placeholder values from the original reader's readStringRef path
    // ("string_<n>"). Kept as-is so existing consumers stay unchanged.
    std::vector<NIFTextKey> textKeys;
    // S2: the real SizedString note values stored in NiTextKeyExtraData
    // (filled by parseKFData through nif_parse_controller_sequence_real_text_keys).
    std::vector<NIFTextKey> realTextKeys;
};

struct NIFControllerManager {
    std::string name;
    uint32_t controllerSequenceCount = 0;
    std::vector<NIFControllerSequence> sequences;
    uint32_t objectPaletteIndex = 0;
    float lastTime = 0.0f;
};

struct NIFTransformController {
    uint32_t targetNodeIndex = 0;
    uint32_t interpolatorIndex = 0;
};
