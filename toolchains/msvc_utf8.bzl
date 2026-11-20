load("@prelude//os_lookup:defs.bzl", "ScriptLanguage")
load("@prelude//toolchains:cxx.bzl", "CxxToolsInfo")
load("@prelude//utils:cmd_script.bzl", "cmd_script")

def _msvc_utf8_tools_impl(ctx: AnalysisContext) -> list[Provider]:
    base = ctx.attrs.msvc_tools[CxxToolsInfo]
    cl_script = cmd_script(
        actions = ctx.actions,
        name = "cl_utf8",
        cmd = cmd_args(ctx.attrs.runner[RunInfo], ctx.attrs.cl_json[DefaultInfo].default_outputs),
        language = ScriptLanguage("bat"),
    )
    return [
        DefaultInfo(),
        CxxToolsInfo(
            archiver = base.archiver,
            archiver_type = base.archiver_type,
            asm_compiler = base.asm_compiler,
            asm_compiler_type = base.asm_compiler_type,
            compiler = cl_script,
            compiler_type = base.compiler_type,
            cvtres_compiler = base.cvtres_compiler,
            cxx_compiler = cl_script,
            linker = base.linker,
            linker_type = base.linker_type,
            rc_compiler = base.rc_compiler,
        ),
    ]

msvc_utf8_tools = rule(
    impl = _msvc_utf8_tools_impl,
    attrs = {
        "cl_json": attrs.dep(default = "prelude//toolchains/msvc:msvc_tools[cl.exe][json]"),
        "msvc_tools": attrs.dep(providers = [CxxToolsInfo], default = "prelude//toolchains/msvc:msvc_tools"),
        "runner": attrs.dep(providers = [RunInfo], default = "toolchains//:run_msvc_utf8"),
    },
)
