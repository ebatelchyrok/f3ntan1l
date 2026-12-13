import json
import os
import shutil
import subprocess
import sys


def prepend_env(env, key, entries):
    if not entries:
        return
    joined = ";".join(entries)
    if key in env and env[key]:
        env[key] = joined + ";" + env[key]
    else:
        env[key] = joined


def resolve_sccache(env):
    """Optional compile cache.

    Enabled only when SCCACHE_DIR is set: a runner must never silently switch
    the compiler to a cache that the caller did not ask for. SCCACHE may name
    an explicit executable, otherwise `sccache` is taken from PATH.
    """
    if not env.get("SCCACHE_DIR"):
        return None
    requested = env.get("SCCACHE") or "sccache"
    found = shutil.which(requested, path=env.get("PATH"))
    if not found:
        sys.stderr.write(
            "run_msvc_utf8: SCCACHE_DIR is set but %r was not found; compiling directly\n"
            % requested
        )
    return found


def split_windows_args(text):
    """Split a cl.exe-style response file body (CommandLineToArgvW rules)."""
    tokens = []
    index = 0
    length = len(text)
    while index < length:
        while index < length and text[index] in " \t\r\n":
            index += 1
        if index >= length:
            break
        token = []
        in_quotes = False
        while index < length:
            char = text[index]
            if char == "\\":
                start = index
                while index < length and text[index] == "\\":
                    index += 1
                backslashes = index - start
                if index < length and text[index] == '"':
                    token.append("\\" * (backslashes // 2))
                    if backslashes % 2:
                        token.append('"')
                        index += 1
                    continue
                token.append("\\" * backslashes)
                continue
            if char == '"':
                if in_quotes and index + 1 < length and text[index + 1] == '"':
                    token.append('"')
                    index += 2
                    continue
                in_quotes = not in_quotes
                index += 1
                continue
            if char in " \t\r\n" and not in_quotes:
                break
            token.append(char)
            index += 1
        tokens.append("".join(token))
    return tokens


def expand_response_files(arguments, depth=0):
    """Inline Buck's @argsfile chains.

    The MSVC prelude passes the real flag set through nested response files
    (`@file` referencing `@file`...). cl.exe expands them, but sccache 0.7.7
    reports such calls as non-cacheable ("Non-cacheable reasons: @"), so the
    cache would never be populated. Expansion is only done on the cached path
    and is semantically identical: the same flags reach the compiler.
    """
    if depth >= 4:
        return list(arguments)
    expanded = []
    for argument in arguments:
        if argument.startswith("@") and len(argument) > 1:
            path = argument[1:]
            if os.path.isfile(path):
                with open(path, encoding="utf-8", errors="replace") as f:
                    nested = split_windows_args(f.read())
                expanded.extend(expand_response_files(nested, depth + 1))
                continue
        expanded.append(argument)
    return expanded


def rewrite_for_sccache(arguments):
    """Work around sccache 0.7.7's MSVC argument table.

    Two Buck/project flags are not in sccache's slash-flag table, so it
    classifies them as input files and refuses to cache the whole call
    ("CannotCache(multiple input files ...)"):

    * ``/d2threads1`` - added by the prelude with ``/Brepro`` for reproducible
      Windows compiles;
    * ``/Zl`` - the COFF targets omit the default library name from the object.

    MSVC accepts both with a dash prefix, which sccache parses as an unknown
    (but cacheable) flag, so the cached path renames them. The compiler still
    receives the same options.
    """
    rewrites = {"/d2threads1": "-d2threads1", "/zl": "-Zl"}
    return [rewrites.get(argument.lower(), argument) for argument in arguments]


def normalize_output(data: bytes) -> bytes:
    if not data:
        return b""
    text = data.decode("cp866", errors="replace")
    text = text.replace("Примечание: включение файла:", "Note: including file:")
    return text.encode("utf-8")


def main():
    if len(sys.argv) < 2:
        sys.exit(1)

    tool_json = sys.argv[1]
    arguments = sys.argv[2:]

    with open(tool_json, encoding="utf-8") as f:
        tool = json.load(f)

    env = os.environ.copy()
    prepend_env(env, "LIB", tool.get("LIB", []))
    prepend_env(env, "PATH", tool.get("PATH", []))
    prepend_env(env, "INCLUDE", tool.get("INCLUDE", []))

    exe = tool.get("exe")
    if not exe:
        sys.stderr.write("Tool executable missing in JSON\n")
        sys.exit(1)

    # /FS (force synchronous PDB writes): every cl.exe shares the default
    # vc140.pdb in the action root (the prelude passes /Zi without /Fd), so
    # parallel Buck actions race on it (fatal C1041). /FS serializes PDB
    # access in-process; harmless without debug info (standard global flag).
    # It travels through sccache like any other compiler flag.
    arguments = ["/FS", *arguments]
    # sccache (when enabled) receives the real compiler and its arguments; the
    # compiler environment above is still what it needs to find headers/libs.
    sccache = resolve_sccache(env)
    if sccache:
        # sccache cannot cache @argsfile invocations; inline them first.
        arguments = rewrite_for_sccache(expand_response_files(arguments))
        command = [sccache, exe, *arguments]
    else:
        command = [exe, *arguments]

    proc = subprocess.run(
        command, env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE
    )

    out_bytes = normalize_output(proc.stdout)
    err_bytes = normalize_output(proc.stderr)
    if out_bytes:
        sys.stdout.buffer.write(out_bytes)
        sys.stdout.buffer.flush()
    if err_bytes:
        sys.stderr.buffer.write(err_bytes)
        sys.stderr.buffer.flush()

    sys.exit(proc.returncode)


if __name__ == "__main__":
    main()
