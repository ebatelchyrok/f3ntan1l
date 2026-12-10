"""CI entry for the COFF .obj externals audit (SAM-102).

Reuses the repo oracle (verify_sdk_production.py) where dev already has it
(find_repo_root / load_safe_coff_externals / parse_show_output /
normalize_target / audit_coff_obj); group discovery and .obj resolution live
here, so this check never depends on oracle helpers dev does not have.

Coverage: one .obj per dota_plugin group (`_dll` + `_coff` + `_obj`) from
//plugins and //tests, picked up automatically via `//plugins/...` (no
manual list). No `*_obj` name filtering: show-output emits no lines for
`:name_obj` aliases, so that filter would silently zero the coverage. The
.obj is derived from the sibling `:name_coff` library (default output always
exists): `<target-dir>/__objects__/**/*.obj`, exactly one per group
(single-source invariant). Aggregates (`all_plugins_*`) are skipped.

Strictness: expected //plugins groups come from `plugins/*.cpp` and must
match EXACTLY (short = truncated output, extra = unknown target). Unparsable
lines are WARNINGs (coverage gates catch any loss); damaged paths raise loud
resolution errors. Reads as utf-8-sig.

Usage:
  buck2 build //tests:test_omni_plugin_coff //plugins/... --show-output > show.txt
  python tools/ci/obj_audit.py --show-output show.txt
"""

import argparse
import os
import sys
from pathlib import Path

sys.path.insert(
    0,
    os.path.join(".agents", "skills", "fentanyl-sdk-engineering", "scripts"),
)

import verify_sdk_production as v

COFF_OBJECTS_DIRNAME = "__objects__"
COFF_GROUP_KINDS = ("_dll", "_coff", "_obj")
COFF_AGGREGATE_TARGETS = frozenset(
    {"//plugins:all_plugins_dll", "//plugins:all_plugins_coff"}
)


def discover_coff_groups(outputs, packages):
    """Group dota_plugin outputs by (package, plugin name)."""
    groups = {}
    for target in outputs:
        t = v.normalize_target(target)
        if t in COFF_AGGREGATE_TARGETS or ":" not in t:
            continue
        package, name = t.split(":", 1)
        if package not in packages:
            continue
        for kind in COFF_GROUP_KINDS:
            if name.endswith(kind) and len(name) > len(kind):
                groups.setdefault((package, name[: -len(kind)]), {})[kind] = t
                break
    return groups


def resolve_group_obj(outputs, package, base, group):
    """Resolve the single COFF .obj of one dota_plugin group.

    Deduped union of .obj show-output lines under `_obj`/`_coff` and
    `__objects__/**/*.obj` next to the sibling `_coff` library. Anything
    but exactly one .obj is a loud error, never a narrowed audit.
    """
    candidates = [
        p
        for kind in ("_obj", "_coff")
        for p in outputs.get(group.get(kind, ""), [])
        if p.suffix.lower() == ".obj"
    ]
    coff_target = group.get("_coff")
    if coff_target is None:
        raise RuntimeError(
            f"{package}:{base}: no _coff output (have {sorted(group)}); "
            "refusing to audit a plugin without its COFF library"
        )
    lib_outputs = outputs.get(coff_target, [])
    if len(lib_outputs) != 1:
        raise RuntimeError(
            f"{coff_target}: want exactly one output, got {len(lib_outputs)}"
        )
    obj_dir = lib_outputs[0].parent / COFF_OBJECTS_DIRNAME
    if not obj_dir.is_dir():
        try:
            siblings = sorted(p.name for p in lib_outputs[0].parent.iterdir())
        except OSError:
            siblings = []
        raise RuntimeError(
            f"{coff_target}: no {COFF_OBJECTS_DIRNAME} under "
            f"{lib_outputs[0].parent} (contents: {siblings})"
        )
    derived = sorted(obj_dir.rglob("*.obj"))
    if len(derived) != 1:
        raise RuntimeError(
            f"{coff_target}: want exactly one .obj (single-source), got "
            f"{len(derived)}: {[str(p.relative_to(obj_dir)) for p in derived]}"
        )
    uniq, seen = [], set()
    for p in candidates + derived:
        key = str(p.resolve())
        if key not in seen:
            seen.add(key)
            uniq.append(p)
    if len(uniq) != 1:
        raise RuntimeError(
            f"{package}:{base}: want one COFF .obj, got {len(uniq)}: "
            f"{[str(p) for p in uniq]}"
        )
    return uniq[0]


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Audit built COFF .obj files against the safe-external whitelist."
    )
    ap.add_argument("--show-output", required=True)
    args = ap.parse_args()

    repo = v.find_repo_root()
    safe = v.load_safe_coff_externals(repo / "host" / "src" / "coff_loader.cpp")
    print(f"[obj-audit] whitelist entries: {len(safe)}")

    with open(args.show_output, encoding="utf-8-sig") as f:
        text = f.read()
    outputs = v.parse_show_output(text, repo)

    parsed_targets = set(outputs)
    for line in text.splitlines():
        s = line.strip()
        if not s:
            continue
        parts = s.split(None, 1)
        if len(parts) != 2 or v.normalize_target(parts[0]) not in parsed_targets:
            print(f"[obj-audit] WARNING: unparsed --show-output line: {s}")

    groups = discover_coff_groups(outputs, ("//plugins", "//tests"))
    if ("//tests", "test_omni_plugin") not in groups:
        print("[obj-audit] ERROR: missing //tests:test_omni_plugin_coff")
        return 1
    expected_plugins = sorted(
        p.stem for p in (repo / "plugins").glob("*.cpp") if p.is_file()
    )
    if not expected_plugins:
        print("[obj-audit] ERROR: no plugin sources in plugins/*.cpp")
        return 1
    actual_plugins = sorted(
        base for (package, base) in groups if package == "//plugins"
    )
    if actual_plugins != expected_plugins:
        print(
            "[obj-audit] ERROR: plugin group mismatch: want "
            f"{len(expected_plugins)} from plugins/*.cpp, got "
            f"{len(actual_plugins)}"
        )
        print(f"[obj-audit] missing: {sorted(set(expected_plugins) - set(actual_plugins))}")
        print(f"[obj-audit] unexpected: {sorted(set(actual_plugins) - set(expected_plugins))}")
        return 1

    resolved, resolution_errors = [], []
    for package, base in sorted(groups):
        try:
            obj_path = resolve_group_obj(
                outputs, package, base, groups[(package, base)]
            )
        except RuntimeError as exc:
            resolution_errors.append(str(exc))
            continue
        resolved.append((f"{package}:{base}", obj_path))
    if resolution_errors:
        print("[obj-audit] ERROR: failed to resolve COFF .obj for some groups:")
        for err in resolution_errors:
            print(f"[obj-audit] RESOLUTION FAILURE: {err}")
        return 1
    if not resolved:
        print("[obj-audit] ERROR: no .obj outputs in buck --show-output")
        return 1
    print(f"[obj-audit] auditing {len(resolved)} .obj files")

    failed = False
    for target, path in resolved:
        errs = v.audit_coff_obj(Path(path), safe)
        if errs:
            failed = True
            print(f"[obj-audit] FAIL {target} ({path}): " + "; ".join(errs))
        else:
            print(f"[obj-audit] OK {target} ({Path(path).name})")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
