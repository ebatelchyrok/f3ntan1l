cmake_minimum_required(VERSION 3.20)
project(fenv-schema VERSION 0.1.0 LANGUAGES C CXX)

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

# bddisasm/bdshemu (vendored at third_party/bddisasm): offline disasm/emulation
# for the `disasm` command. Compiled straight into the host tool; never into
# the injected worker DLL (see the fenv_kananlib comment below).
set(BDDISASM_DIR "${CMAKE_SOURCE_DIR}/../../third_party/bddisasm")

add_executable(fenv-schema
    src/main.cpp
    src/pe_exports.cpp
    src/module_probe.cpp
    src/ir_json.cpp
    src/game_locate.cpp
    src/injector.cpp
    src/x86_decode.cpp
    ${BDDISASM_DIR}/bddisasm/bddisasm.c
    ${BDDISASM_DIR}/bddisasm/bdformat.c
    ${BDDISASM_DIR}/bddisasm/bdhelpers.c
    ${BDDISASM_DIR}/bddisasm/crt.c
    ${BDDISASM_DIR}/bdshemu/bdshemu.c
)

# The injector resolves fenv-schema-worker.dll from --worker, then
# $FENV_SCHEMA_WORKER, then its own directory, then this build output directory.
# Forward slashes keep the value a valid C string literal.
target_compile_definitions(fenv-schema PRIVATE
    "FENV_SCHEMA_WORKER_DIR=\"${CMAKE_BINARY_DIR}/bin/$<CONFIG>\"")
add_dependencies(fenv-schema fenv-schema-worker)

target_include_directories(fenv-schema PRIVATE
    ${CMAKE_SOURCE_DIR}/include   # fenv/ir.hpp
    ${CMAKE_SOURCE_DIR}/src       # internal headers
    ${BDDISASM_DIR}/inc
    ${BDDISASM_DIR}/bddisasm
    ${BDDISASM_DIR}/bdshemu
)
# Mirrors upstream bddisasm CMake: use the CRT memset/vsnprintf shims.
target_compile_definitions(fenv-schema PRIVATE
    BDDISASM_HAS_VSNPRINTF
    BDDISASM_HAS_MEMSET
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

# ---------------------------------------------------------------------------
# Live schema worker (injected DLL) + its synthetic self-test
#
# The worker shares include/fenv/ir.hpp and src/ir_json.cpp with the offline
# probe, but is otherwise standalone: it needs SEH, Psapi and a static CRT.
# fenv-schema dump manual-maps this DLL (src/injector.cpp); the walker itself is
# exercised by fenv-walker-self-test against in-memory fixtures.
# ---------------------------------------------------------------------------

function(fenv_apply_msvc_defaults target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8 /EHsc /MP)
        target_compile_definitions(${target} PRIVATE
            UNICODE
            _UNICODE
            WIN32_LEAN_AND_MEAN
            NOMINMAX
            _CRT_SECURE_NO_WARNINGS
        )
        # Static CRT keeps the DLL self-contained inside the game process.
        set_property(TARGET ${target} PROPERTY
            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    endif()
endfunction()

# libhat (vendored at third_party/libhat): SIMD signature scanning used by
# the worker's pattern_scan. Compiled here (not via Buck) so the worker DLL
# keeps its single-toolchain (CMake + MSVC) build. Upstream defaults:
# SSE + AVX512 scanners and the x86-64 scan hint on; AArch64 hint off
# (Windows x64-only build; other arch/OS TUs are not compiled).
set(LIBHAT_DIR "${CMAKE_SOURCE_DIR}/../../third_party/libhat")
add_library(libhat STATIC
    ${LIBHAT_DIR}/src/Scanner.cpp
    ${LIBHAT_DIR}/src/System.cpp
    ${LIBHAT_DIR}/src/arch/x86/AVX2.cpp
    ${LIBHAT_DIR}/src/arch/x86/AVX512.cpp
    ${LIBHAT_DIR}/src/arch/x86/SSE.cpp
    ${LIBHAT_DIR}/src/arch/x86/System.cpp
    ${LIBHAT_DIR}/src/os/win32/MemoryProtector.cpp
    ${LIBHAT_DIR}/src/os/win32/Process.cpp
    ${LIBHAT_DIR}/src/os/win32/Scanner.cpp
    ${LIBHAT_DIR}/src/os/win32/System.cpp
)
target_include_directories(libhat PUBLIC ${LIBHAT_DIR}/include)
target_compile_definitions(libhat PUBLIC
    LIBHAT_FEATURE_SSE=1
    LIBHAT_FEATURE_AVX512=1
    LIBHAT_HINT_X86_64=1
)
fenv_apply_msvc_defaults(libhat)

add_library(fenv_walker STATIC
    worker/src/schema_probe.cpp
    worker/src/seh_memory.cpp
    worker/src/worker_paths.cpp
    worker/src/worker_log.cpp
    worker/src/module_list.cpp
    worker/src/schema_walker.cpp
    worker/src/rtti_scan.cpp
    worker/src/netprops_collector.cpp
    worker/src/ir_builder.cpp
    # Interface-name-only engine globals collector (CreateInterface -> RTTI).
    worker/src/globals_collector.cpp
    # Read-only ConVar enumerator (VEngineCvar007 slots 18/19/44, SEH-guarded).
    worker/src/convars_collector.cpp
    # Read-only gameplay probes: signature-resolved anchors, entity walk,
    # order-queue/team/world-tree observation and descriptor capture.
    worker/src/pattern_scan.cpp
    worker/src/entity_call.cpp
    worker/src/entity_walk.cpp
    worker/src/encoding.cpp
    worker/src/wire_capture.cpp
    worker/src/game_probes.cpp
    # Reused deterministic IR writer; compiled once per consumer binary rather
    # than through a shared library so the ASan verification build of the
    # offline tool cannot force its runtime choice on the worker.
    src/ir_json.cpp
)
target_include_directories(fenv_walker PUBLIC
    ${CMAKE_SOURCE_DIR}/include   # fenv/ir.hpp
    ${CMAKE_SOURCE_DIR}/worker/src
    ${CMAKE_SOURCE_DIR}/src       # ir_json.hpp
)
target_link_libraries(fenv_walker PUBLIC libhat)
fenv_apply_msvc_defaults(fenv_walker)
if(MSVC)
    target_link_libraries(fenv_walker PUBLIC Psapi)
endif()

add_library(fenv-schema-worker SHARED
    worker/src/worker_entry.cpp
)
target_link_libraries(fenv-schema-worker PRIVATE fenv_walker)
set_target_properties(fenv-schema-worker PROPERTIES
    OUTPUT_NAME "fenv-schema-worker")
fenv_apply_msvc_defaults(fenv-schema-worker)

# kananlib (vendored at third_party/kananlib + bddisasm + spdlog): binary
# analysis for future string-anchored/emulated probes. Linked ONLY into the
# self-test binary, never into fenv-schema-worker.dll: bddisasm's tables
# would bloat the injected DLL, and no shipped probe needs kananlib yet.
# When a probe does, link it there too (same source list).
set(KANANLIB_DIR "${CMAKE_SOURCE_DIR}/../../third_party/kananlib")
set(SPDLOG_DIR "${CMAKE_SOURCE_DIR}/../../third_party/spdlog")
add_library(fenv_kananlib STATIC
    ${KANANLIB_DIR}/src/Address.cpp
    ${KANANLIB_DIR}/src/Config.cpp
    ${KANANLIB_DIR}/src/Emulation.cpp
    ${KANANLIB_DIR}/src/Input.cpp
    ${KANANLIB_DIR}/src/Memory.cpp
    ${KANANLIB_DIR}/src/Module.cpp
    ${KANANLIB_DIR}/src/Patch.cpp
    ${KANANLIB_DIR}/src/Pattern.cpp
    ${KANANLIB_DIR}/src/Registry.cpp
    ${KANANLIB_DIR}/src/RTTI.cpp
    ${KANANLIB_DIR}/src/Scan.cpp
    ${KANANLIB_DIR}/src/String.cpp
    ${KANANLIB_DIR}/src/Thread.cpp
    ${KANANLIB_DIR}/src/compat/WinCompat.cpp
    ${BDDISASM_DIR}/bddisasm/bddisasm.c
    ${BDDISASM_DIR}/bddisasm/bdformat.c
    ${BDDISASM_DIR}/bddisasm/bdhelpers.c
    ${BDDISASM_DIR}/bddisasm/crt.c
    ${BDDISASM_DIR}/bdshemu/bdshemu.c
)
target_include_directories(fenv_kananlib PUBLIC
    ${KANANLIB_DIR}/include
    ${BDDISASM_DIR}/inc
    ${BDDISASM_DIR}/bddisasm
    ${BDDISASM_DIR}/bdshemu
    ${SPDLOG_DIR}/include
)
# Mirrors upstream bddisasm CMake: use the CRT memset/vsnprintf shims.
target_compile_definitions(fenv_kananlib PUBLIC
    BDDISASM_HAS_VSNPRINTF
    BDDISASM_HAS_MEMSET
)
fenv_apply_msvc_defaults(fenv_kananlib)
# /EHa, not /EHsc: kananlib's KANANLIB_AV_TRY guards are plain
# try/catch(...), which only catch access violations under /EHa.
if(MSVC)
    target_compile_options(fenv_kananlib PRIVATE /EHa)
endif()

add_executable(fenv-walker-self-test
    worker/test/walker_self_test.cpp
)
target_link_libraries(fenv-walker-self-test PRIVATE fenv_walker fenv_kananlib)
fenv_apply_msvc_defaults(fenv-walker-self-test)

enable_testing()
add_test(NAME fenv-walker-self-test COMMAND fenv-walker-self-test)
