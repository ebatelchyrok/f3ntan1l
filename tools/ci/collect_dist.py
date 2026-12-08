"""Collect dist/bin delivery artifacts from `buck2 build --show-output` (SAM-70).

Parses the show-output of `buck2 build //host:fentanyl_host //plugins/...`
and copies into an output dir:
- .dll/.exe/.pdb/.lib paths carried by show-output lines themselves, and
- one COFF .obj per dota_plugin group, resolved via resolve_group_obj from
  verify_sdk_production (the `:<name>_obj` aliases and the `all_plugins_*`
  filegroups carry no DefaultInfo default outputs, so show-output has no
  .obj lines for them; building aggregates alone silently ships a dist
  without the loader artefacts).

Fails loudly when no .obj resolves or no plugin .dll is collected: an empty
loader-artefact set must be red, not an empty-but-green dist.

Usage (from the repository root):
  buck2 build -j 4 //host:fentanyl_host //plugins/... --show-output > show.txt
  python tools/ci/collect_dist.py --show-output show.txt --out dist/bin
"""

import argparse
import hashlib
import os
import sys
from pathlib import Path

sys.path.insert(
    0,
    os.path.join(
        ".agents", "skills", "fentanyl-sdk-engineering", "scripts"
    ),
)

import verify_sdk_production as v

BIN_SUFFIXES = {".dll", ".exe", ".pdb", ".lib"}


def _sha256(path: Path) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Collect dist/bin from buck2 --show-output."
    )
    ap.add_argument("--show-output", required=True)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()

    repo = v.find_repo_root()
    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)

    with open(args.show_output, encoding="utf-8-sig") as f:
        text = f.read()
    outputs = v.parse_show_output(text, repo)

    copied: list[str] = []

    def place(src: Path, label: str) -> None:
        if not src.is_file():
            raise RuntimeError(f"missing build output for {label}: {src}")
        dest = out_dir / src.name
        if dest.exists() and _sha256(dest) != _sha256(src):
            raise RuntimeError(f"artifact collision: {src} -> {dest}")
        dest.write_bytes(src.read_bytes())
        copied.append(f"{label} -> {dest.name}")

    dll_from_plugins = 0
    for target, paths in sorted(outputs.items()):
        for p in paths:
            if p.suffix.lower() in BIN_SUFFIXES:
                place(p, target)
                if p.suffix.lower() == ".dll" and target.startswith("//plugins:"):
                    dll_from_plugins += 1

    groups = v.discover_coff_groups(outputs, ("//plugins",))
    if not groups:
        print(
            "[collect-dist] ERROR: no //plugins COFF groups in "
            "buck --show-output (build //plugins/... , not the "
            "all_plugins_* filegroups: those carry no outputs)",
        )
        return 1
    obj_count = 0
    for package, base in sorted(groups):
        try:
            obj_path = v.resolve_group_obj(
                outputs, package, base, groups[(package, base)]
            )
        except RuntimeError as exc:
            print(f"[collect-dist] ERROR: {exc}")
            return 1
        place(obj_path, f"{package}:{base}")
        obj_count += 1
    print(
        f"[collect-dist] auditing {obj_count} .obj files "
        f"from {obj_count} plugin groups"
    )

    if obj_count == 0 or dll_from_plugins == 0:
        print(
            "[collect-dist] ERROR: empty loader-artefact set "
            f"(.obj: {obj_count}, plugin .dll: {dll_from_plugins})"
        )
        return 1
    for line in copied:
        print(f"[collect-dist] OK {line}")
    print(
        f"[collect-dist] collected {len(copied)} files "
        f"({obj_count} .obj, {dll_from_plugins} plugin .dll)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
