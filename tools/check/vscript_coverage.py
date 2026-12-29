#!/usr/bin/env python3
"""SAM-50: consumer gate for the vendored VScript API dump (source2-dump/vscript-api).

The dump is codegen input (sweeps + p1..p5 disposition review per game build).
This gate is the automatic consumer, run by `just vscript-coverage-check` and
CI:

  1. sweep_<build>.tsv and buckets_<build>.tsv carry the same build number and
     the same name set (one row per VScript function, no duplicates);
  2. every p*_disposition.tsv row names a function from the sweep (no orphan
     review rows) and has a known disposition;
  3. every `facade` row resolves to an implemented symbol in the committed SDK
     headers: `path:N` rows mention the name near the pinned line (a 31-line
     window), `path::..::Symbol` rows define `Symbol(` in that header;
  4. freshness: source2-dump/vscript-api/EXPECTED_REVISION (SourceRevision the
     sweeps were dumped from) must equal source2-dump/EXPECTED_REVISION (the
     game build pinned by the SDK). A mismatch is a loud WARN, not a failure:
     the data still covers the committed headers, but on patch-day the sweeps
     must be re-dumped together with the pin (docs/post-patch-runbook.md).

Usage:
  python3 tools/check/vscript_coverage.py              # gate over the tree
  python3 tools/check/vscript_coverage.py --self-test  # gate must flag bad samples
"""

from __future__ import annotations

import re
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
VDIR = Path("source2-dump/vscript-api")
EXPECTED_REVISION = Path("source2-dump/EXPECTED_REVISION")
HEADERS = Path("sdk/include")
DISPOSITIONS = tuple(f"p{i}_disposition.tsv" for i in range(1, 6))
KNOWN_DISPOSITIONS = {"facade", "mapped", "held", "server", "held-server"}
WINDOW = 15


def read_tsv(path: Path) -> list[dict[str, str]]:
    lines = [ln for ln in path.read_text(encoding="utf-8").splitlines() if ln.strip()]
    if not lines:
        return []
    header = lines[0].split("\t")
    rows = []
    for ln in lines[1:]:
        cells = ln.split("\t")
        rows.append(
            {k: (cells[i] if i < len(cells) else "") for i, k in enumerate(header)}
        )
    return rows


def check_tree(root: Path) -> tuple[list[str], list[str], int]:
    """(errors, warnings, facade_count) for a repository tree rooted at root."""
    errors: list[str] = []
    warnings: list[str] = []
    vdir = root / VDIR

    sweeps = sorted(vdir.glob("sweep_*.tsv"))
    buckets = sorted(vdir.glob("buckets_*.tsv"))
    if len(sweeps) != 1 or len(buckets) != 1:
        errors.append(
            f"expected one sweep_<build>.tsv and one buckets_<build>.tsv, got {len(sweeps)}/{len(buckets)}"
        )
        return errors, warnings, 0
    sb = sweeps[0].stem.split("_", 1)[1]
    bb = buckets[0].stem.split("_", 1)[1]
    if sb != bb:
        errors.append(f"sweep build {sb} != buckets build {bb}")

    sweep_names = [r.get("name", "") for r in read_tsv(sweeps[0])]
    if len(sweep_names) != len(set(sweep_names)):
        errors.append(f"{sweeps[0].name}: duplicate function names")
    bucket_names = [r.get("name", "") for r in read_tsv(buckets[0])]
    if len(bucket_names) != len(set(bucket_names)):
        errors.append(f"{buckets[0].name}: duplicate function names")
    if set(sweep_names) != set(bucket_names):
        missing = sorted(set(sweep_names) - set(bucket_names))[:5]
        extra = sorted(set(bucket_names) - set(sweep_names))[:5]
        errors.append(
            f"sweep/buckets name mismatch: only-sweep={missing} only-buckets={extra}"
        )
    sweep_set = set(sweep_names)

    facades = 0
    for name in DISPOSITIONS:
        path = vdir / name
        if not path.is_file():
            errors.append(f"missing disposition table {path.relative_to(root)}")
            continue
        for row in read_tsv(path):
            fn = row.get("name", "")
            disp = row.get("disposition", "")
            target = row.get("target", "")
            if not fn:
                errors.append(f"{name}: row without name")
                continue
            if fn not in sweep_set:
                errors.append(f"{name}: {fn} not in {sweeps[0].name}")
            if disp not in KNOWN_DISPOSITIONS:
                errors.append(f"{name}: {fn} unknown disposition {disp!r}")
            if disp != "facade":
                continue
            facades += 1
            err = resolve_facade(root, fn, target)
            if err:
                errors.append(f"{name}: {err}")

    if facades == 0:
        errors.append("no facade rows found (disposition data missing or mis-parsed)")

    data_pin = (
        (vdir / "EXPECTED_REVISION").read_text(encoding="utf-8").strip()
        if (vdir / "EXPECTED_REVISION").is_file()
        else ""
    )
    game_pin = (
        (root / EXPECTED_REVISION).read_text(encoding="utf-8").strip()
        if (root / EXPECTED_REVISION).is_file()
        else ""
    )
    if not data_pin:
        errors.append(
            f"missing {VDIR}/EXPECTED_REVISION (source revision of the sweep data)"
        )
    elif data_pin != game_pin:
        warnings.append(
            f"stale vscript-api sweeps: data SourceRevision {data_pin} (build {sb}) != game pin {game_pin}; "
            "re-dump and re-anchor on patch-day"
        )
    return errors, warnings, facades


def resolve_facade(root: Path, fn: str, target: str) -> str | None:
    m = re.match(r"^(\S+\.hpp):(\d+)\s*(.*)$", target)
    if m:
        rel, line_no = m.group(1), int(m.group(2))
        path = safe_header(root, rel)
        if path is None:
            return f"{fn}: bad header path {rel}"
        if not path.is_file():
            return f"{fn}: missing file sdk/include/{rel}"
        lines = path.read_text(encoding="utf-8").splitlines()
        lo = max(0, line_no - 1 - WINDOW)
        window = "\n".join(lines[lo : line_no - 1 + WINDOW + 1])
        if not re.search(r"\b" + re.escape(fn) + r"\b", window):
            return f"{fn}: not found near sdk/include/{rel}:{line_no}"
        return None
    head = re.split(r"[\s(]", target, maxsplit=1)[0]
    if "::" not in head:
        return f"{fn}: unparsable target {target!r}"
    rel = head[: head.index("::")]
    sym = head[head.rfind("::") + 2 :]
    if not sym:
        return f"{fn}: empty symbol in target {target!r}"
    path = safe_header(root, rel)
    if path is None:
        return f"{fn}: bad header path {rel}"
    if not path.is_file():
        return f"{fn}: missing file sdk/include/{rel}"
    text = path.read_text(encoding="utf-8")
    if not re.search(r"\b" + re.escape(sym) + r"\s*\(", text):
        return f"{fn}: no {sym}(...) in sdk/include/{rel}"
    return None


def safe_header(root: Path, rel: str) -> Path | None:
    if rel.startswith("/") or ".." in Path(rel).parts:
        return None
    return root / HEADERS / rel


def _write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def _fixture(
    root: Path, detail: str = "facade", sweep: str = "F", header: str = "void F() {}\n"
) -> None:
    _write(root / "source2-dump/EXPECTED_REVISION", "100\n")
    _write(root / VDIR / "EXPECTED_REVISION", "100\n")
    _write(root / VDIR / "sweep_7000.tsv", f"name\tserver\ttotal\n{sweep}\t1\t1\n")
    _write(root / VDIR / "buckets_7000.tsv", f"name\tclass\tside\n{sweep}\tC\tx\n")
    for n in DISPOSITIONS:
        _write(root / VDIR / n, "name\tdisposition\ttarget\n")
    _write(
        root / VDIR / "p1_disposition.tsv",
        f"name\tdisposition\ttarget\nF\t{detail}\tdota/fake.hpp::C::F (fake.hpp:5)\n",
    )
    _write(root / HEADERS / "dota/fake.hpp", header)


def self_test() -> int:
    cases = [
        ("clean", {}, False, False),
        ("missing symbol", {"header": "void G() {}\n"}, True, False),
        ("stale pin", {"pin": "99"}, False, True),
        ("orphan disposition", {"sweep": "X"}, True, False),
        ("unknown disposition", {"detail": "maybe"}, True, False),
    ]
    with tempfile.TemporaryDirectory(prefix="vscript_gate_") as td:
        base = Path(td)
        for i, (name, over, want_err, want_warn) in enumerate(cases):
            root = base / str(i)
            _fixture(root, **{k: v for k, v in over.items() if k != "pin"})
            if "pin" in over:
                _write(root / VDIR / "EXPECTED_REVISION", over["pin"] + "\n")
            errs, warns, _ = check_tree(root)
            if bool(errs) != want_err or bool(warns) != want_warn:
                print(
                    f"vscript_coverage self-test FAILED: {name}: errors={errs} warnings={warns}",
                    file=sys.stderr,
                )
                return 1
    print(
        "vscript_coverage self-test ok: bad samples fail, stale pin warns, clean passes"
    )
    return 0


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        return self_test()
    errors, warnings, facades = check_tree(REPO)
    for w in warnings:
        print("WARN: " + w, file=sys.stderr)
    if errors:
        print("vscript-coverage-check FAIL:", file=sys.stderr)
        for e in errors[:20]:
            print("  - " + e, file=sys.stderr)
        print(f"({len(errors)} problems)", file=sys.stderr)
        return 1
    print(
        f"ok vscript coverage: {facades} facade rows implemented"
        + (f" ({len(warnings)} warning(s))" if warnings else "")
    )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
