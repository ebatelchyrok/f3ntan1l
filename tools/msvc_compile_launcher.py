"""CMake compiler launcher for the Ninja vehicle of tools/fenv-codegen.

Why this exists
---------------
tools/fenv-codegen/CMakeLists.txt adds ``/MP`` through
``target_compile_options``. A per-target option is appended *after*
``CMAKE_CXX_FLAGS``, so it cannot be removed from the command line:
``-DCMAKE_CXX_FLAGS=...`` only prepends flags, and MSVC has no ``/MP-``
form (cl.exe rejects it with D8021). Under Ninja every translation unit is
already one cl.exe invocation, so ``/MP`` only spawns a redundant worker set
per file. This launcher drops the flag from the real command line.

Usage (CMake, semicolon-separated launcher list)::

    -DCMAKE_CXX_COMPILER_LAUNCHER="<python>;<this file>"

CMake then invokes ``<python> <this file> <compiler> <args...>``.

Behaviour:
  * ``/MP`` and ``/MP<N>`` are removed unless FENTANYL_KEEP_MP=1;
  * when SCCACHE_DIR is set, the compiler is chained through sccache, the same
    contract toolchains/run_msvc_utf8.py uses for Buck;
  * the compiler's exit code is propagated unchanged; its stdout/stderr are
    inherited (no re-encoding) so Ninja diagnostics stay byte-exact.
"""

import os
import shutil
import subprocess
import sys


def is_mp_flag(argument: str) -> bool:
    lowered = argument.lower()
    if not (lowered.startswith("/mp") or lowered.startswith("-mp")):
        return False
    rest = lowered[3:]
    return rest == "" or rest.isdigit()


def strip_mp(arguments):
    return [argument for argument in arguments if not is_mp_flag(argument)]


def main() -> int:
    if len(sys.argv) < 2:
        sys.stderr.write("usage: msvc_compile_launcher.py <compiler> [args...]\n")
        return 2

    compiler = sys.argv[1]
    arguments = sys.argv[2:]

    if os.environ.get("FENTANYL_KEEP_MP") != "1":
        arguments = strip_mp(arguments)

    command = [compiler, *arguments]
    if os.environ.get("SCCACHE_DIR"):
        sccache = shutil.which(os.environ.get("SCCACHE") or "sccache")
        if sccache:
            command = [sccache, *command]
        else:
            sys.stderr.write(
                "msvc_compile_launcher: SCCACHE_DIR is set but sccache was not "
                "found; compiling directly\n"
            )

    return subprocess.run(command).returncode


if __name__ == "__main__":
    sys.exit(main())
