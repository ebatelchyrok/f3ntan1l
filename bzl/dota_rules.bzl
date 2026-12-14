# bzl/dota_rules.bzl
#
# Shared build policy for the Fentanyl SDK.
# Keep compiler/preprocessor flags in one place; plugin targets are discovered
# from real sources instead of being enumerated by hand.

# SAM-U: релизная конфигурация (`buck2 build -c fentanyl.release=true`, шаг
# «Package dist» в CI) выключает kCapRaw по умолчанию для плагинов:
# dota::coff::kCapDefault не содержит бит при FENTANYL_RELEASE_BUILD.
DOTA_RELEASE_PREPROCESSOR_FLAGS = (
    ["-DFENTANYL_RELEASE_BUILD=1"]
    if read_config("fentanyl", "release", "false") == "true"
    else []
)

DOTA_WINDOWS_PREPROCESSOR_FLAGS = [
    "-D_ITERATOR_DEBUG_LEVEL=0",
    "-DWIN32_LEAN_AND_MEAN",
    "-DNOMINMAX",
] + DOTA_RELEASE_PREPROCESSOR_FLAGS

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
    # C1041 под -j: все cl.exe делят vc140.pdb по умолчанию; /FS
    # сериализует запись в PDB (совет из текста самой ошибки).
    "/FS",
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
    # SAM-125: PDB рядом с .obj (тот же stem, расширение .pdb): хост ищет его
    # по конвенции PdbPathForObj без ручных настроек (§8 вопрос 4).
    "/Zi",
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
      :<name>_obj -> the exact .obj selected from _coff[objects]
    """

    actual_src = src if src else name + ".cpp"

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
        # /Zi without /Fd makes every parallel cl share vc140.pdb in the build
        # root (C1041/C1090). One PDB per target instead.
        # shortcut: PDB lands in buck-out, not next to the .obj where the host's
        # PdbPathForObj looks; upgrade once the rule can name the .obj dir.
        compiler_flags = DOTA_COFF_COMPILER_FLAGS + ["/Fdbuck-out\\" + name + "_coff.pdb"],
        deps = DOTA_COFF_DEPS + deps,
        visibility = ["PUBLIC"],
    )

    native.alias(
        name = name + "_obj",
        actual = ":" + name + "_coff[objects][" + actual_src + ".obj]",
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
