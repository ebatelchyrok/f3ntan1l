#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (engine2).

#include <cstdint>

namespace dota::schema_enum::engine2 {

enum class EntityDormancyType_t : uint32_t {
    ENTITY_NOT_DORMANT = 0,
    ENTITY_DORMANT = 1,
    ENTITY_SUSPENDED = 2,
};
inline constexpr size_t kEntityDormancyType_tMemberCount = 3;
static_assert(sizeof(EntityDormancyType_t) == sizeof(uint32_t), "EntityDormancyType_t width");

enum class EntityIOTargetType_t : int32_t {
    ENTITY_IO_TARGET_INVALID = -1,
    ENTITY_IO_TARGET_ENTITYNAME = 2,
    ENTITY_IO_TARGET_EHANDLE = 6,
    ENTITY_IO_TARGET_ENTITYNAME_OR_CLASSNAME = 7,
};
inline constexpr size_t kEntityIOTargetType_tMemberCount = 4;
static_assert(sizeof(EntityIOTargetType_t) == sizeof(int32_t), "EntityIOTargetType_t width");

} // namespace dota::schema_enum::engine2
