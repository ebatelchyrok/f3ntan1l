#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (scenesystem).

#include <cstdint>

namespace dota::schema_enum::scenesystem {

enum class AggregateInstanceStream_t : uint32_t {
    AGGREGATE_INSTANCE_STREAM_NONE = 0,
    AGGREGATE_INSTANCE_STREAM_LIGHTMAPUV_UNORM16 = 1,
    AGGREGATE_INSTANCE_STREAM_VERTEXTINT_UNORM8 = 2,
    AGGREGATE_INSTANCE_STREAM_VERTEXBLEND_UNORM8 = 4,
    AGGREGATE_INSTANCE_STREAM_COLOR_UNORM8 = 8,
};
inline constexpr size_t kAggregateInstanceStream_tMemberCount = 5;
static_assert(sizeof(AggregateInstanceStream_t) == sizeof(uint32_t), "AggregateInstanceStream_t width");

enum class DecalRtEncoding_t : uint32_t {
    kDecalInvalid = 255,
    kDecalMin = 0,
    kDecalBlood = 0,
    kDecalCloak = 1,
    kDecalMax = 2,
    kDecalDefault = 0,
};
inline constexpr size_t kDecalRtEncoding_tMemberCount = 6;
static_assert(sizeof(DecalRtEncoding_t) == sizeof(uint32_t), "DecalRtEncoding_t width");

enum class DisableShadows_t : uint32_t {
    kDisableShadows_None = 0,
    kDisableShadows_All = 1,
    kDisableShadows_Baked = 2,
    kDisableShadows_Realtime = 3,
    kDisableShadows_ReallyNone = 4,
};
inline constexpr size_t kDisableShadows_tMemberCount = 5;
static_assert(sizeof(DisableShadows_t) == sizeof(uint32_t), "DisableShadows_t width");

enum class ESceneObjectMeshletVisualization : uint32_t {
    SCENEOBJECT_MESHLET_VIS_NONE = 0,
    SCENEOBJECT_MESHLET_VIS_MESHLET = 1,
    SCENEOBJECT_MESHLET_VIS_CULLED = 2,
};
inline constexpr size_t kESceneObjectMeshletVisualizationMemberCount = 3;
static_assert(sizeof(ESceneObjectMeshletVisualization) == sizeof(uint32_t), "ESceneObjectMeshletVisualization width");

enum class ESceneObjectVisualization : uint32_t {
    SCENEOBJECT_VIS_NONE = 0,
    SCENEOBJECT_VIS_OBJECT = 1,
    SCENEOBJECT_VIS_MATERIAL = 2,
    SCENEOBJECT_VIS_TEXTURE_SIZE = 3,
    SCENEOBJECT_VIS_LOD = 4,
    SCENEOBJECT_VIS_INSTANCING = 5,
};
inline constexpr size_t kESceneObjectVisualizationMemberCount = 6;
static_assert(sizeof(ESceneObjectVisualization) == sizeof(uint32_t), "ESceneObjectVisualization width");

enum class ESceneViewDebugOverlaysListenerDataType_t : uint32_t {
    k_ESceneViewDebugOverlaysListenerDataType_Unknown = 0,
    k_ESceneViewDebugOverlaysListenerDataType_Sphere = 1,
    k_ESceneViewDebugOverlaysListenerDataType_Capsule = 2,
    k_ESceneViewDebugOverlaysListenerDataType_BoxAngles = 3,
    k_ESceneViewDebugOverlaysListenerDataType_Line = 4,
    k_ESceneViewDebugOverlaysListenerDataType_SolidBoxAngles = 5,
    k_ESceneViewDebugOverlaysListenerDataType_Text3D = 6,
};
inline constexpr size_t kESceneViewDebugOverlaysListenerDataType_tMemberCount = 7;
static_assert(sizeof(ESceneViewDebugOverlaysListenerDataType_t) == sizeof(uint32_t), "ESceneViewDebugOverlaysListenerDataType_t width");

enum class ESilhouetteType_t : uint32_t {
    SILHOUETTE_NONE = 0,
    SILHOUETTE_LIGHT = 1,
    SILHOUETTE_ENVMAP = 2,
    SILHOUETTE_LPV = 4,
};
inline constexpr size_t kESilhouetteType_tMemberCount = 4;
static_assert(sizeof(ESilhouetteType_t) == sizeof(uint32_t), "ESilhouetteType_t width");

enum class ObjectTypeFlags_t : uint32_t {
    OBJECT_TYPE_NONE = 0,
    OBJECT_TYPE_MODEL = 8,
    OBJECT_TYPE_BLOCK_LIGHT = 16,
    OBJECT_TYPE_NO_SHADOWS = 32,
    OBJECT_TYPE_WORLDSPACE_TEXURE_BLEND = 64,
    OBJECT_TYPE_DISABLED_IN_LOW_QUALITY = 128,
    OBJECT_TYPE_RENDER_WITH_DYNAMIC = 512,
    OBJECT_TYPE_RENDER_TO_CUBEMAPS = 1024,
    OBJECT_TYPE_MODEL_HAS_LODS = 2048,
    OBJECT_TYPE_OVERLAY = 8192,
    OBJECT_TYPE_PRECOMPUTED_VISMEMBERS = 16384,
    OBJECT_TYPE_STATIC_CUBE_MAP = 32768,
    OBJECT_TYPE_DISABLE_VIS_CULLING = 65536,
    OBJECT_TYPE_BAKED_GEOMETRY = 131072,
    OBJECT_TYPE_NEEDS_DYNAMIC_SHADOWS = 262144,
    OBJECT_TYPE_HAS_AGGREGATE_RTPROXY = 524288,
    OBJECT_TYPE_HAS_EMISSIVE_GI = 1048576,
    OBJECT_TYPE_RT_DYNAMIC_MATERIALS = 2097152,
};
inline constexpr size_t kObjectTypeFlags_tMemberCount = 18;
static_assert(sizeof(ObjectTypeFlags_t) == sizeof(uint32_t), "ObjectTypeFlags_t width");

enum class RTProxyInstanceFlags_t : uint32_t {
    RTPROXY_INSTANCE_FLAG_NONE = 0,
    RTPROXY_INSTANCE_UNIQUE_MESH = 1,
};
inline constexpr size_t kRTProxyInstanceFlags_tMemberCount = 2;
static_assert(sizeof(RTProxyInstanceFlags_t) == sizeof(uint32_t), "RTProxyInstanceFlags_t width");

enum class SceneStatsSections_t : uint32_t {
    SCENE_STATS_NONE = 0,
    SCENE_STATS_FRAME = 1,
    SCENE_STATS_GEOMETRY = 2,
    SCENE_STATS_CULLING = 4,
    SCENE_STATS_MATERIALS = 8,
    SCENE_STATS_LIGHTING = 16,
    SCENE_STATS_RAYTRACING = 32,
    SCENE_STATS_INTERNALS = 64,
    SCENE_STATS_RENDERDEVICE = 128,
    SCENE_STATS_ALL = 255,
    SCENE_STATS_DEFAULT = 127,
};
inline constexpr size_t kSceneStatsSections_tMemberCount = 11;
static_assert(sizeof(SceneStatsSections_t) == sizeof(uint32_t), "SceneStatsSections_t width");

} // namespace dota::schema_enum::scenesystem
