#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (engine2).
// Name(E) for schema enums of module 'engine2': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_engine2.gen.hpp"
#include <string_view>

namespace dota::schema_enum::engine2 {

constexpr std::string_view Name(EntityDormancyType_t v) noexcept {
    switch (v) {
    case EntityDormancyType_t::ENTITY_NOT_DORMANT: return "ENTITY_NOT_DORMANT";
    case EntityDormancyType_t::ENTITY_DORMANT: return "ENTITY_DORMANT";
    case EntityDormancyType_t::ENTITY_SUSPENDED: return "ENTITY_SUSPENDED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EntityIOTargetType_t v) noexcept {
    switch (v) {
    case EntityIOTargetType_t::ENTITY_IO_TARGET_INVALID: return "ENTITY_IO_TARGET_INVALID";
    case EntityIOTargetType_t::ENTITY_IO_TARGET_ENTITYNAME: return "ENTITY_IO_TARGET_ENTITYNAME";
    case EntityIOTargetType_t::ENTITY_IO_TARGET_EHANDLE: return "ENTITY_IO_TARGET_EHANDLE";
    case EntityIOTargetType_t::ENTITY_IO_TARGET_ENTITYNAME_OR_CLASSNAME: return "ENTITY_IO_TARGET_ENTITYNAME_OR_CLASSNAME";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::engine2
