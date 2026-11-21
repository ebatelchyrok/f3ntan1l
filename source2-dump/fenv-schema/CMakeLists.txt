cmake_minimum_required(VERSION 3.20)
project(fenv-schema VERSION 0.1.0 LANGUAGES CXX)

# Standalone C++20 tool: reads game DLLs as bytes, never loads or executes them.
# Build (Windows + MSVC x64):
#   cmake -S source2-dump/fenv-schema -B source2-dump/fenv-schema/build -G "Visual Studio 17 2022" -A x64
#   cmake --build source2-dump/fenv-schema/build --config Release
# Or via the repository recipes: `just fenv-schema-build` / `just fenv-schema`.

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(NOT MSVC)
    message(WARNING "fenv-schema targets MSVC x64 on Windows; other toolchains are untested")
endif()

# Verification build: AddressSanitizer catches any out-of-bounds read in the PE
# parser on malformed input. ASan requires the dynamic CRT, so it overrides the
# default static runtime.
option(FENV_SCHEMA_ASAN "Build with AddressSanitizer (verification only)" OFF)

add_executable(fenv-schema
    src/main.cpp
    src/pe_exports.cpp
    src/module_probe.cpp
    src/ir_json.cpp
    src/game_locate.cpp
)

target_include_directories(fenv-schema PRIVATE
    ${CMAKE_SOURCE_DIR}/include   # fenv/ir.hpp
    ${CMAKE_SOURCE_DIR}/src       # internal headers
)

if(MSVC)
    target_compile_options(fenv-schema PRIVATE /W4 /permissive- /utf-8 /EHsc /MP)
    target_compile_definitions(fenv-schema PRIVATE
        UNICODE
        _UNICODE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
    # Static CRT keeps the tool self-contained (no VC++ redistributable needed).
    set_property(TARGET fenv-schema PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

    if(FENV_SCHEMA_ASAN)
        target_compile_options(fenv-schema PRIVATE /fsanitize=address /Zi)
        target_link_options(fenv-schema PRIVATE /DEBUG)
        # The static CRT is incompatible with the ASan runtime.
        set_property(TARGET fenv-schema PROPERTY MSVC_RUNTIME_LIBRARY
            "$<$<CONFIG:Debug>:MultiThreadedDebugDLL>$<$<NOT:$<CONFIG:Debug>>:MultiThreadedDLL>")
    endif()
endif()

# advapi32: RegGetValueW for Steam discovery (game_locate.cpp).
# shell32: CommandLineToArgvW for exact Unicode argument parsing (main.cpp).
target_link_libraries(fenv-schema PRIVATE advapi32 shell32)
