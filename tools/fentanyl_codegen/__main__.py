#!/usr/bin/env python3
"""PROTOTYPE / SPEC ONLY -- CLI for the additive Fentanyl generator IR model.

Production implementation is C++20. This CLI exists to exercise the reference
model and golden fixtures; it is not wired into ``just``/``regen``.

Commands::

    python -m fentanyl_codegen build [--out tools/fentanyl_codegen/manifest.json]
    python -m fentanyl_codegen check [--manifest <path>]
    python -m fentanyl_codegen diff  [--manifest <baseline>] [--current <path>]
                                     [--fail-on-diff]

``build`` loads the IR (dump JSON > committed headers > nothing), normalizes it
and writes manifest v2. ``check`` rebuilds and fails on drift from the committed
manifest. ``diff`` prints the same comparison without deciding for CI unless
``--fail-on-diff`` is passed.

Common source flags: ``--repo-root``, ``--dump-dir``, ``--vpk-dir``,
``--vpk-cache``.
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

if __package__ in (None, ""):  # direct `python tools/fentanyl_codegen/__main__.py`
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    from fentanyl_codegen.emit_manifest import (  # noqa: E402
        build_manifest,
        diff_manifests,
        load_manifest,
        render_manifest,
        write_manifest,
    )
    from fentanyl_codegen.ir_load import (  # noqa: E402
        DEFAULT_OUT_MANIFEST,
        load_ir,
    )
    from fentanyl_codegen.normalize import normalize_dump  # noqa: E402
else:
    from .emit_manifest import (
        build_manifest,
        diff_manifests,
        load_manifest,
        render_manifest,
        write_manifest,
    )
    from .ir_load import DEFAULT_OUT_MANIFEST, load_ir
    from .normalize import normalize_dump

DEFAULT_REPO_ROOT = Path(__file__).resolve().parents[2]


def _add_source_args(parser: argparse.ArgumentParser) -> None:
    parser.add_argument(
        "--repo-root",
        type=Path,
        default=DEFAULT_REPO_ROOT,
        help="repository root (default: inferred from this package)",
    )
    parser.add_argument("--dump-dir", type=Path, default=None)
    parser.add_argument("--vpk-dir", type=Path, default=None)
    parser.add_argument("--vpk-cache", type=Path, default=None)


def _load(repo_root: Path, args: argparse.Namespace):
    ir = load_ir(
        repo_root,
        dump_dir=args.dump_dir,
        vpk_dir=args.vpk_dir,
        vpk_cache=args.vpk_cache,
    )
    normalized, report = normalize_dump(ir)
    return normalized, report


def _summarize(ir, report) -> None:
    sources = dict(ir.meta.sources)
    counts = {
        "modules": len(ir.modules),
        "classes": len(ir.classes),
        "fields": sum(1 for field in ir.fields if not field.static),
        "enums": len(ir.enums),
        "globals": len(ir.globals),
        "netprops": len(ir.netprops),
        "vdata": len(ir.vdata),
        "events": len(ir.events),
        "loc": len(ir.loc),
    }
    detail = " ".join(f"{key}={value}" for key, value in counts.items())
    print(
        "[fentanyl_codegen] schema=%s id=0x%08x %s"
        % (sources.get("schema", "none"), ir.meta.schema_dump_id, detail)
    )
    print(
        "[fentanyl_codegen] sources: %s"
        % " ".join(f"{key}={value}" for key, value in ir.meta.sources)
    )
    if report.collisions:
        print(
            "[fentanyl_codegen] WARN: %d FNV-1a collision group(s); see manifest"
            % len(report.collisions),
            file=sys.stderr,
        )
    if report.problems:
        for problem in report.problems:
            print(f"[fentanyl_codegen] WARN: {problem}", file=sys.stderr)


def _cmd_build(args: argparse.Namespace) -> int:
    repo_root = args.repo_root.resolve()
    ir, report = _load(repo_root, args)
    manifest = build_manifest(ir, report)
    out = args.out if args.out.is_absolute() else repo_root / args.out
    write_manifest(out, manifest)
    _summarize(ir, report)
    print(
        "[fentanyl_codegen] wrote %s (%d modules, %d bytes)"
        % (
            out,
            len(manifest["modules"]),
            len(render_manifest(manifest).encode("utf-8")),
        )
    )
    if dict(ir.meta.sources).get("schema") == "none":
        print(
            "[fentanyl_codegen] WARN: no schema dump or committed manifest header; "
            "manifest carries VPK/header-only data",
            file=sys.stderr,
        )
    return 0


def _cmd_check(args: argparse.Namespace) -> int:
    repo_root = args.repo_root.resolve()
    baseline = (
        args.manifest if args.manifest.is_absolute() else repo_root / args.manifest
    )
    expected = load_manifest(baseline)
    if expected is None:
        print(
            "[fentanyl_codegen] ERROR: cannot read baseline manifest %s" % baseline,
            file=sys.stderr,
        )
        print(
            "[fentanyl_codegen] HINT: python -m fentanyl_codegen build",
            file=sys.stderr,
        )
        return 1

    ir, report = _load(repo_root, args)
    if dict(ir.meta.sources).get("schema") == "none":
        print(
            "[fentanyl_codegen] WARN: no schema source found; drift check skipped",
            file=sys.stderr,
        )
        return 0
    manifest = build_manifest(ir, report)
    rendered = render_manifest(manifest)
    try:
        pinned_text = baseline.read_text(encoding="utf-8")
    except OSError as exc:
        print(f"[fentanyl_codegen] ERROR: {exc}", file=sys.stderr)
        return 1
    if rendered == pinned_text:
        _summarize(ir, report)
        print("[fentanyl_codegen] manifest OK: %s" % baseline)
        return 0

    diffs = diff_manifests(expected, manifest)
    print(
        "[fentanyl_codegen] DRIFT DETECTED -- manifest differs from %s:" % baseline,
        file=sys.stderr,
    )
    for row in diffs:
        print(f"  - {row}", file=sys.stderr)
    print(
        "[fentanyl_codegen] ACTION: re-run `python -m fentanyl_codegen build` "
        "and review the diff before trusting generated artifacts.",
        file=sys.stderr,
    )
    return 1


def _cmd_diff(args: argparse.Namespace) -> int:
    repo_root = args.repo_root.resolve()
    baseline = (
        args.manifest if args.manifest.is_absolute() else repo_root / args.manifest
    )
    expected = load_manifest(baseline)
    if expected is None:
        print(
            "[fentanyl_codegen] ERROR: cannot read baseline manifest %s" % baseline,
            file=sys.stderr,
        )
        return 1

    if args.current is not None:
        current_path = (
            args.current if args.current.is_absolute() else repo_root / args.current
        )
        actual = load_manifest(current_path)
        if actual is None:
            print(
                "[fentanyl_codegen] ERROR: cannot read current manifest %s"
                % current_path,
                file=sys.stderr,
            )
            return 1
    else:
        ir, report = _load(repo_root, args)
        actual = build_manifest(ir, report)

    diffs = diff_manifests(expected, actual)
    if not diffs:
        print("[fentanyl_codegen] no differences against %s" % baseline)
        return 0
    print("[fentanyl_codegen] %d difference(s) against %s:" % (len(diffs), baseline))
    for row in diffs:
        print(f"  - {row}")
    return 1 if args.fail_on_diff else 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)

    build = sub.add_parser("build", help="load + normalize + write manifest v2")
    _add_source_args(build)
    build.add_argument(
        "--out",
        type=Path,
        default=DEFAULT_OUT_MANIFEST,
        help="manifest output (relative to --repo-root)",
    )
    build.set_defaults(func=_cmd_build)

    check = sub.add_parser("check", help="fail when the manifest drifted")
    _add_source_args(check)
    check.add_argument(
        "--manifest",
        type=Path,
        default=DEFAULT_OUT_MANIFEST,
        help="committed baseline manifest (relative to --repo-root)",
    )
    check.set_defaults(func=_cmd_check)

    diff = sub.add_parser("diff", help="print manifest differences")
    _add_source_args(diff)
    diff.add_argument(
        "--manifest",
        type=Path,
        default=DEFAULT_OUT_MANIFEST,
        help="baseline manifest (relative to --repo-root)",
    )
    diff.add_argument(
        "--current",
        type=Path,
        default=None,
        help="current manifest file; default builds the IR in memory",
    )
    diff.add_argument(
        "--fail-on-diff",
        action="store_true",
        help="return exit code 1 when differences exist",
    )
    diff.set_defaults(func=_cmd_diff)

    args = parser.parse_args(argv)
    return int(args.func(args))


if __name__ == "__main__":
    raise SystemExit(main())
