import json
import os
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

    proc = subprocess.run([exe, *arguments], env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE)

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
