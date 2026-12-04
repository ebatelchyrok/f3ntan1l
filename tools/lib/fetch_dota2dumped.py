#!/usr/bin/env python3
"""Keep the dota2dumped upstream module (engine interfaces / offsets source) part
of the Fentanyl SDK and auto-update it from GitHub.

The module lives at `dota2dumped-main` and is consumed by tools/gen/gen_domain_sdk.py
and tools/gen/generate_omni_types.py on every `just regen` / `just update-offsets`.
Game-binary offsets are NOT stored in the module: they are re-derived by pattern
scanning (`source2-dump/patterns.json`, scanned live from client.dll). So the
only hardcoded fact in this pipeline is the upstream URL, defined once here.

Behavior:
  * `dota2dumped-main` is a git repo -> fetch + reset to origin/HEAD (auto-update),
    and register the submodule in `.gitmodules` when the parent repo is a git repo
    and the entry is missing.
  * `dota2dumped-main` exists but is not a git repo -> warn (pass `--clone` to
    replace it with a fresh clone).
  * otherwise -> `git clone --depth 1 <url> dota2dumped-main`.

After the module updates, run `just update-offsets` to regenerate the SDK types.
"""
from __future__ import annotations

import os
import shutil
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
MODULE_DIR = REPO_ROOT / "dota2dumped-main"
MODULE_URL = "https://github.com/ikhsanprasetyo/dota2dumped"


def run(args: list[str], cwd: str | Path | None = None) -> subprocess.CompletedProcess:
    print("  $ " + " ".join(args))
    return subprocess.run(args, cwd=cwd, check=True)


def is_git_repo(path: Path) -> bool:
    return (path / ".git").exists()


def module_has_content() -> bool:
    return MODULE_DIR.is_dir() and any(MODULE_DIR.iterdir())


def clone_fresh() -> None:
    run(["git", "clone", "--depth", "1", MODULE_URL, str(MODULE_DIR)])
    print(f"OK   cloned {MODULE_URL} -> {MODULE_DIR}")


def replace_with_clone() -> None:
    if MODULE_DIR.exists() and any(MODULE_DIR.iterdir()):
        old = Path(str(MODULE_DIR) + ".old")
        if old.exists():
            shutil.rmtree(old)
        os.rename(MODULE_DIR, old)
        try:
            clone_fresh()
        finally:
            shutil.rmtree(old, ignore_errors=True)
    else:
        clone_fresh()


def register_submodule() -> None:
    gm = REPO_ROOT / ".gitmodules"
    has_entry = gm.exists() and MODULE_URL in gm.read_text(encoding="utf-8")
    if is_git_repo(REPO_ROOT):
        if not has_entry:
            run([
                "git", "-C", str(REPO_ROOT), "submodule", "add", "-f",
                "--depth", "1", "-b", "main", MODULE_URL, "dota2dumped-main",
            ])
        else:
            print("OK   submodule dota2dumped-main already registered")
    elif has_entry:
        print(f"NOTE .gitmodules already references {MODULE_URL}")


def update_existing() -> None:
    run(["git", "-C", str(MODULE_DIR), "fetch", "--depth", "1", "origin", "main"])
    run(["git", "-C", str(MODULE_DIR), "checkout", "--detach", "FETCH_HEAD"])
    sha = subprocess.run(
        ["git", "-C", str(MODULE_DIR), "rev-parse", "--short", "HEAD"],
        check=True, capture_output=True, text=True,
    ).stdout.strip()
    print(f"OK   dota2dumped-main updated to origin/main ({sha})")


def main() -> int:
    clone = "--clone" in sys.argv
    if not module_has_content():
        clone_fresh()
        return 0

    if not is_git_repo(MODULE_DIR):
        if clone:
            replace_with_clone()
        else:
            print(f"WARN dota2dumped-main exists but is not a git repo; re-run with --clone")
            print(f"     to replace it with a fresh clone from {MODULE_URL}")
        return 0

    update_existing()
    register_submodule()
    print("NOTE offsets in the game binary are re-derived by pattern scanning;")
    print("     run `just update-offsets` (or `just regen`) to regenerate the SDK types.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
