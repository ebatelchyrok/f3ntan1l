# bzl/dota_rules.bzl
#
# Shared build policy for the Fentanyl SDK.
# Keep compiler/preprocessor flags in one place; plugin targets are discovered
# from real sources instead of being enumerated by hand.

DOTA_WINDOWS_PREPROCESSOR_FLAGS = [
    "-D_ITERATOR_DEBUG_LEVEL=0",
    "-DWIN32_LEAN_AND_MEAN",
    "-DNOMINMAX",
]

DOTA_DLL_PREPROCESSOR_FLAGS = DOTA_WINDOWS_PREPROCESSOR_FLAGS + [
    "-DDOTA_BUILD_DLL=1",
    "-DDOTA_BACKEND_DIRECT=1",
]

DOTA_COFF_PREPROCESSOR_FLAGS = DOTA_WINDOWS_PREPROCESSOR_FLAGS + [
    "-DDOTA_BUILD_COFF=1",
    "-DDOTA_BACKEND_BRIDGE=1",
    "-D_HAS_EXCEPTIONS=0",
    "-D_MSVC_STL_HARDENING=1",
]

DOTA_BASE_COMPILER_FLAGS = [
    "/std:c++20",
    "/utf-8",
]

DOTA_DLL_COMPILER_FLAGS = DOTA_BASE_COMPILER_FLAGS + [
    "/O2",
    "/Z7",
    "/EHsc",
]

DOTA_COFF_COMPILER_FLAGS = DOTA_BASE_COMPILER_FLAGS + [
    "/O2",
    "/Os",
    "/GS-",
    "/EHs-c-",
    "/GR-",
    "/Zl",
    "/Gy",
]

DOTA_DLL_LINKER_FLAGS = [
    "/DEBUG",
    "user32.lib",
    "kernel32.lib",
]

DOTA_DLL_DEPS = [
    "//sdk:fentanyl_sdk",
    "//third_party/internal-sdk:headers",
]

DOTA_COFF_DEPS = [
    "//sdk:fentanyl_sdk",
]


def dota_plugin(name: str, src = None, deps: list[str] = []):
    """
    Build one plugin source in both supported modes:
      :<name>_dll -> DirectBackend shared library + PDB
      :<name>_coff -> CRT-free COFF library for hot reload
      :<name>_obj -> the .obj of _coff (each _coff lib compiles exactly
        one source, so the whole `objects` sub-target is that one .obj)

    Invariant: _coff libs MUST stay single-source (enforced by the fail()
    on `src` below and by the one-.obj-per-*_obj gate in
    tools/ci/obj_audit.py). A per-file key like `[objects][foo.cpp.obj]`
    would be needed for multi-source libs, but the prelude keys that dict
    by full artifact short_path
    (`<pkg>/__<lib>__/__objects__/<src>.obj`), not by bare filename, so a
    hardcoded per-file key never resolves.
    """

    actual_src = src if src else name + ".cpp"

    # Гейт инварианта (SAM-70): :<name>_coff собирается ровно из одного
    # исходника, поэтому :<name>_obj (alias на :<name>_coff[objects]) — это
    # всегда один .obj; аудит COFF (tools/ci/obj_audit.py) на это полагается.
    if type(actual_src) != "string" or not actual_src.endswith(".cpp"):
        fail("dota_plugin: src must be a single .cpp file, got: " + str(actual_src))

    native.cxx_library(
        name = name + "_dll",
        srcs = [actual_src],
        preferred_linkage = "shared",
        preprocessor_flags = DOTA_DLL_PREPROCESSOR_FLAGS,
        compiler_flags = DOTA_DLL_COMPILER_FLAGS,
        linker_flags = DOTA_DLL_LINKER_FLAGS,
        deps = DOTA_DLL_DEPS + deps,
        visibility = ["PUBLIC"],
    )

    native.cxx_library(
        name = name + "_coff",
        srcs = [actual_src],
        preferred_linkage = "static",
        preprocessor_flags = DOTA_COFF_PREPROCESSOR_FLAGS,
        compiler_flags = DOTA_COFF_COMPILER_FLAGS,
        deps = DOTA_COFF_DEPS + deps,
        visibility = ["PUBLIC"],
    )

    native.alias(
        name = name + "_obj",
        actual = ":" + name + "_coff[objects]",
        visibility = ["PUBLIC"],
    )


def dota_plugins(srcs: list[str]):
    """
    Register every plugin source in the current package and expose aggregates.
    Call with `glob(["*.cpp"])` from plugins/BUCK: adding a plugin file is enough.
    """

    dll_targets = []
    coff_targets = []

    for src in srcs:
        if not src.endswith(".cpp"):
            fail("dota_plugins expects .cpp sources, got: " + src)
        name = src[:-4]
        dota_plugin(name = name, src = src)
        dll_targets.append(":" + name + "_dll")
        coff_targets.append(":" + name + "_obj")

    native.filegroup(
        name = "all_plugins_dll",
        srcs = dll_targets,
        visibility = ["PUBLIC"],
    )
    native.filegroup(
        name = "all_plugins_coff",
        srcs = coff_targets,
        visibility = ["PUBLIC"],
    )
