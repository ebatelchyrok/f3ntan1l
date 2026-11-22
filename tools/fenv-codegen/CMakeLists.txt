cmake_minimum_required(VERSION 3.20)
project(fenv-codegen VERSION 0.4.0 LANGUAGES CXX)

# Host-side C++20 code-gen foundation for the Fentanyl SDK.
#
# Inputs: schema dump JSON (dezlock `_all-modules.json` or the project dumper's
# fenv DumpIR), VPK/VPK-snapshot gameplay tables, committed fallback headers.
# Output: deterministic manifest v2 (the prototype contract in
# tools/fentanyl_codegen/PROTOTYPE.md). No Python at runtime.
#
# Build (Windows + MSVC x64):
#   just fenv-codegen-build
# or:
#   cmake -S tools/fenv-codegen -B tools/fenv-codegen/build -G "Visual Studio 17 2022" -A x64
#   cmake --build tools/fenv-codegen/build --config Release --parallel

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(NOT MSVC)
    message(WARNING "fenv-codegen targets MSVC x64 on Windows; other toolchains are untested")
else()
    # CMake's default MSVC flags add /EHsc. Replace it (rather than appending)
    # so /EHsc- does not trigger D9025 and the tool really is built without
    # exception unwinding.
    string(REPLACE "/EHsc" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
    string(REPLACE "/EHs" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
endif()

add_executable(fenv-codegen
    src/main.cpp
    src/ir.cpp
    src/ir_load.cpp
    src/normalize.cpp
    src/emit_manifest.cpp
    src/schema_tables.cpp
    src/schema_parity.cpp
    src/emit_schema_fields.cpp
    src/emit_schema_arrays.cpp
    src/emit_schema_blobs.cpp
    src/emit_schema_strings.cpp
    src/emit_events.cpp
    src/emit_loc.cpp
    src/domain_tables.cpp
    src/canonical_tables.cpp
    src/lua_scan.cpp
    src/lua_values.cpp
    src/lua_fallback.cpp
    src/wrapper_archive.cpp
    src/emit_domain_ids.cpp
    src/emit_recipes.cpp
    src/emit_talents.cpp
    src/emit_facets.cpp
    src/emit_items.cpp
    src/emit_abilities.cpp
    src/emit_buffs.cpp
    src/emit_heroes.cpp
    src/emit_units_buildings.cpp
    src/emit_game_database.cpp
    src/emit_hud.cpp
    src/class_parity.cpp
    src/hero_parity.cpp
    src/emit_ability_specials.cpp
    src/emit_map.cpp
    src/interface_registry.cpp
    src/emit_engine_interfaces.cpp
    src/emit_netprops.cpp
    src/emit_wire_ids.cpp
    src/json_io.cpp
    src/kv.cpp
    src/text_io.cpp
)

# Reused contracts (no copy of the data model):
#   source2-dump/fenv-schema/include  -> fenv/ir.hpp (own dumper's DumpIR)
#   source2-dump/dezlock-dump/vendor  -> json.hpp    (vendored nlohmann/json)
target_include_directories(fenv-codegen PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/../../source2-dump/fenv-schema/include
)

if(MSVC)
    target_compile_options(fenv-codegen PRIVATE /W4 /permissive- /utf-8 /EHsc- /GR- /MP)
    target_compile_definitions(fenv-codegen PRIVATE
        UNICODE
        _UNICODE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
        _CRT_SECURE_NO_WARNINGS
        # nlohmann/json: replace throw with abort (the tool is built without
        # exception unwinding and never relies on exceptions for control flow).
        JSON_NOEXCEPTION
        JSON_USE_IMPLICIT_CONVERSIONS=0
    )
    # Static CRT keeps the tool a single self-contained binary.
    set_property(TARGET fenv-codegen PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

    # Vendored headers are not part of this project's warning policy.
    target_include_directories(fenv-codegen SYSTEM PRIVATE
        ${CMAKE_SOURCE_DIR}/../../source2-dump/dezlock-dump/vendor)
    target_compile_options(fenv-codegen PRIVATE /external:W0)
endif()
