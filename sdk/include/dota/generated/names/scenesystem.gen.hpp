#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (scenesystem).
// Name(E) for schema enums of module 'scenesystem': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_scenesystem.gen.hpp"
#include <string_view>

namespace dota::schema_enum::scenesystem {

constexpr std::string_view Name(AggregateInstanceStream_t v) noexcept {
    switch (v) {
    case AggregateInstanceStream_t::AGGREGATE_INSTANCE_STREAM_NONE: return "AGGREGATE_INSTANCE_STREAM_NONE";
    case AggregateInstanceStream_t::AGGREGATE_INSTANCE_STREAM_LIGHTMAPUV_UNORM16: return "AGGREGATE_INSTANCE_STREAM_LIGHTMAPUV_UNORM16";
    case AggregateInstanceStream_t::AGGREGATE_INSTANCE_STREAM_VERTEXTINT_UNORM8: return "AGGREGATE_INSTANCE_STREAM_VERTEXTINT_UNORM8";
    case AggregateInstanceStream_t::AGGREGATE_INSTANCE_STREAM_VERTEXBLEND_UNORM8: return "AGGREGATE_INSTANCE_STREAM_VERTEXBLEND_UNORM8";
    case AggregateInstanceStream_t::AGGREGATE_INSTANCE_STREAM_COLOR_UNORM8: return "AGGREGATE_INSTANCE_STREAM_COLOR_UNORM8";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DecalRtEncoding_t v) noexcept {
    switch (v) {
    case DecalRtEncoding_t::kDecalInvalid: return "kDecalInvalid";
    case DecalRtEncoding_t::kDecalMin: return "kDecalMin";
    case DecalRtEncoding_t::kDecalCloak: return "kDecalCloak";
    case DecalRtEncoding_t::kDecalMax: return "kDecalMax";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DisableShadows_t v) noexcept {
    switch (v) {
    case DisableShadows_t::kDisableShadows_None: return "kDisableShadows_None";
    case DisableShadows_t::kDisableShadows_All: return "kDisableShadows_All";
    case DisableShadows_t::kDisableShadows_Baked: return "kDisableShadows_Baked";
    case DisableShadows_t::kDisableShadows_Realtime: return "kDisableShadows_Realtime";
    case DisableShadows_t::kDisableShadows_ReallyNone: return "kDisableShadows_ReallyNone";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESceneObjectMeshletVisualization v) noexcept {
    switch (v) {
    case ESceneObjectMeshletVisualization::SCENEOBJECT_MESHLET_VIS_NONE: return "SCENEOBJECT_MESHLET_VIS_NONE";
    case ESceneObjectMeshletVisualization::SCENEOBJECT_MESHLET_VIS_MESHLET: return "SCENEOBJECT_MESHLET_VIS_MESHLET";
    case ESceneObjectMeshletVisualization::SCENEOBJECT_MESHLET_VIS_CULLED: return "SCENEOBJECT_MESHLET_VIS_CULLED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESceneObjectVisualization v) noexcept {
    switch (v) {
    case ESceneObjectVisualization::SCENEOBJECT_VIS_NONE: return "SCENEOBJECT_VIS_NONE";
    case ESceneObjectVisualization::SCENEOBJECT_VIS_OBJECT: return "SCENEOBJECT_VIS_OBJECT";
    case ESceneObjectVisualization::SCENEOBJECT_VIS_MATERIAL: return "SCENEOBJECT_VIS_MATERIAL";
    case ESceneObjectVisualization::SCENEOBJECT_VIS_TEXTURE_SIZE: return "SCENEOBJECT_VIS_TEXTURE_SIZE";
    case ESceneObjectVisualization::SCENEOBJECT_VIS_LOD: return "SCENEOBJECT_VIS_LOD";
    case ESceneObjectVisualization::SCENEOBJECT_VIS_INSTANCING: return "SCENEOBJECT_VIS_INSTANCING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESceneViewDebugOverlaysListenerDataType_t v) noexcept {
    switch (v) {
    case ESceneViewDebugOverlaysListenerDataType_t::k_ESceneViewDebugOverlaysListenerDataType_Unknown: return "k_ESceneViewDebugOverlaysListenerDataType_Unknown";
    case ESceneViewDebugOverlaysListenerDataType_t::k_ESceneViewDebugOverlaysListenerDataType_Sphere: return "k_ESceneViewDebugOverlaysListenerDataType_Sphere";
    case ESceneViewDebugOverlaysListenerDataType_t::k_ESceneViewDebugOverlaysListenerDataType_Capsule: return "k_ESceneViewDebugOverlaysListenerDataType_Capsule";
    case ESceneViewDebugOverlaysListenerDataType_t::k_ESceneViewDebugOverlaysListenerDataType_BoxAngles: return "k_ESceneViewDebugOverlaysListenerDataType_BoxAngles";
    case ESceneViewDebugOverlaysListenerDataType_t::k_ESceneViewDebugOverlaysListenerDataType_Line: return "k_ESceneViewDebugOverlaysListenerDataType_Line";
    case ESceneViewDebugOverlaysListenerDataType_t::k_ESceneViewDebugOverlaysListenerDataType_SolidBoxAngles: return "k_ESceneViewDebugOverlaysListenerDataType_SolidBoxAngles";
    case ESceneViewDebugOverlaysListenerDataType_t::k_ESceneViewDebugOverlaysListenerDataType_Text3D: return "k_ESceneViewDebugOverlaysListenerDataType_Text3D";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESilhouetteType_t v) noexcept {
    switch (v) {
    case ESilhouetteType_t::SILHOUETTE_NONE: return "SILHOUETTE_NONE";
    case ESilhouetteType_t::SILHOUETTE_LIGHT: return "SILHOUETTE_LIGHT";
    case ESilhouetteType_t::SILHOUETTE_ENVMAP: return "SILHOUETTE_ENVMAP";
    case ESilhouetteType_t::SILHOUETTE_LPV: return "SILHOUETTE_LPV";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ObjectTypeFlags_t v) noexcept {
    switch (v) {
    case ObjectTypeFlags_t::OBJECT_TYPE_NONE: return "OBJECT_TYPE_NONE";
    case ObjectTypeFlags_t::OBJECT_TYPE_MODEL: return "OBJECT_TYPE_MODEL";
    case ObjectTypeFlags_t::OBJECT_TYPE_BLOCK_LIGHT: return "OBJECT_TYPE_BLOCK_LIGHT";
    case ObjectTypeFlags_t::OBJECT_TYPE_NO_SHADOWS: return "OBJECT_TYPE_NO_SHADOWS";
    case ObjectTypeFlags_t::OBJECT_TYPE_WORLDSPACE_TEXURE_BLEND: return "OBJECT_TYPE_WORLDSPACE_TEXURE_BLEND";
    case ObjectTypeFlags_t::OBJECT_TYPE_DISABLED_IN_LOW_QUALITY: return "OBJECT_TYPE_DISABLED_IN_LOW_QUALITY";
    case ObjectTypeFlags_t::OBJECT_TYPE_RENDER_WITH_DYNAMIC: return "OBJECT_TYPE_RENDER_WITH_DYNAMIC";
    case ObjectTypeFlags_t::OBJECT_TYPE_RENDER_TO_CUBEMAPS: return "OBJECT_TYPE_RENDER_TO_CUBEMAPS";
    case ObjectTypeFlags_t::OBJECT_TYPE_MODEL_HAS_LODS: return "OBJECT_TYPE_MODEL_HAS_LODS";
    case ObjectTypeFlags_t::OBJECT_TYPE_OVERLAY: return "OBJECT_TYPE_OVERLAY";
    case ObjectTypeFlags_t::OBJECT_TYPE_PRECOMPUTED_VISMEMBERS: return "OBJECT_TYPE_PRECOMPUTED_VISMEMBERS";
    case ObjectTypeFlags_t::OBJECT_TYPE_STATIC_CUBE_MAP: return "OBJECT_TYPE_STATIC_CUBE_MAP";
    case ObjectTypeFlags_t::OBJECT_TYPE_DISABLE_VIS_CULLING: return "OBJECT_TYPE_DISABLE_VIS_CULLING";
    case ObjectTypeFlags_t::OBJECT_TYPE_BAKED_GEOMETRY: return "OBJECT_TYPE_BAKED_GEOMETRY";
    case ObjectTypeFlags_t::OBJECT_TYPE_NEEDS_DYNAMIC_SHADOWS: return "OBJECT_TYPE_NEEDS_DYNAMIC_SHADOWS";
    case ObjectTypeFlags_t::OBJECT_TYPE_HAS_AGGREGATE_RTPROXY: return "OBJECT_TYPE_HAS_AGGREGATE_RTPROXY";
    case ObjectTypeFlags_t::OBJECT_TYPE_HAS_EMISSIVE_GI: return "OBJECT_TYPE_HAS_EMISSIVE_GI";
    case ObjectTypeFlags_t::OBJECT_TYPE_RT_DYNAMIC_MATERIALS: return "OBJECT_TYPE_RT_DYNAMIC_MATERIALS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RTProxyInstanceFlags_t v) noexcept {
    switch (v) {
    case RTProxyInstanceFlags_t::RTPROXY_INSTANCE_FLAG_NONE: return "RTPROXY_INSTANCE_FLAG_NONE";
    case RTProxyInstanceFlags_t::RTPROXY_INSTANCE_UNIQUE_MESH: return "RTPROXY_INSTANCE_UNIQUE_MESH";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SceneStatsSections_t v) noexcept {
    switch (v) {
    case SceneStatsSections_t::SCENE_STATS_NONE: return "SCENE_STATS_NONE";
    case SceneStatsSections_t::SCENE_STATS_FRAME: return "SCENE_STATS_FRAME";
    case SceneStatsSections_t::SCENE_STATS_GEOMETRY: return "SCENE_STATS_GEOMETRY";
    case SceneStatsSections_t::SCENE_STATS_CULLING: return "SCENE_STATS_CULLING";
    case SceneStatsSections_t::SCENE_STATS_MATERIALS: return "SCENE_STATS_MATERIALS";
    case SceneStatsSections_t::SCENE_STATS_LIGHTING: return "SCENE_STATS_LIGHTING";
    case SceneStatsSections_t::SCENE_STATS_RAYTRACING: return "SCENE_STATS_RAYTRACING";
    case SceneStatsSections_t::SCENE_STATS_INTERNALS: return "SCENE_STATS_INTERNALS";
    case SceneStatsSections_t::SCENE_STATS_RENDERDEVICE: return "SCENE_STATS_RENDERDEVICE";
    case SceneStatsSections_t::SCENE_STATS_ALL: return "SCENE_STATS_ALL";
    case SceneStatsSections_t::SCENE_STATS_DEFAULT: return "SCENE_STATS_DEFAULT";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::scenesystem
