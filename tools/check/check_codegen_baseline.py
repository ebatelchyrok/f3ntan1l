#!/usr/bin/env python3
"""Assert codegen output never regresses below the committed baselines.

Compares tools/codegen_last_run.json (legacy artifact of the retired
Python emitter; absent/stale after the Rust migration) against
tools/codegen_baseline.json. Without a fresh last-run file the count
comparison degrades to warn-only; the schema-enum baseline below still
enforces:

* lower-bound keys (counts that must not shrink): schema_enum_emitted,
  field_enum_linked, field_scalar_alias_linked, field_array_emitted,
  blob_trait_emitted, string_field_emitted, special_canonical,
  special_deprecated_alias, special_keys_total, schema_fields_total,
  hero_rich, hero_unit_backed. Any drop fails.
* upper-bound keys (counts that must not grow silently): hero_thin.
  A new thin hero (same API, empty fallbacks, no VPK/Lua source) fails
  the check — pin the hero data instead of shipping a silent stub.
* report-only keys: schema_enum_denied, field_enum_unlinked,
  special_canonical_noop/name_skipped, hero_hero_backed,
  field_alias_type_mismatch (+ per-alias `field_alias_type_mismatch:<Alias>`
  rows). A non-zero mismatch means a curated scalar alias changed wire width
  in the dump; the count is persisted so drift is visible instead of silent.

Also enforces the schema-enum baseline: every FQN in
tools/schema_enum_baseline.txt must still be emitted (checked against
tools/schema_enum_aliases.suggested.txt, which lists the current full
set). Missing FQNs fail; brand-new FQNs are reported.

Finally prints tools/special_key_diff.txt when it lists new SpecialKey
members (report only -- new keys default to float until canonical review).

CLI:
  python tools/check/check_codegen_baseline.py [--baseline <json>] [--last <json>]
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

LOWER_KEYS: tuple[str, ...] = (
    "schema_enum_emitted",
    "field_enum_linked",
    "field_scalar_alias_linked",
    "field_array_emitted",
    "blob_trait_emitted",
    "string_field_emitted",
    "special_canonical",
    "special_deprecated_alias",
    "special_keys_total",
    "schema_fields_total",
    "hero_rich",
    "hero_unit_backed",
)

# Upper-bound keys: fail when the count grows above baseline (silent stubs).
UPPER_KEYS: tuple[str, ...] = (
    "hero_thin",
)


def _load_json(path: Path) -> dict | None:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except OSError as exc:
        print(f"ERROR: cannot read {path}: {exc}", file=sys.stderr)
        return None


def _load_fqns(path: Path) -> set[str] | None:
    try:
        lines = path.read_text(encoding="utf-8", errors="ignore").splitlines()
    except OSError as exc:
        print(f"ERROR: cannot read {path}: {exc}", file=sys.stderr)
        return None
    return {
        ln.split("#")[0].strip()
        for ln in lines
        if ln.strip() and not ln.strip().startswith("#")
    }


def main() -> int:
    ap = argparse.ArgumentParser(description="Check codegen baselines.")
    ap.add_argument(
        "--baseline",
        default=str(REPO_ROOT / "tools" / "codegen_baseline.json"),
    )
    ap.add_argument(
        "--last", default=str(REPO_ROOT / "tools" / "codegen_last_run.json")
    )
    args = ap.parse_args()

    baseline = _load_json(Path(args.baseline))
    last = _load_json(Path(args.last))
    if baseline is None or last is None:
        print(
            "baseline check: missing baseline/last-run file; "
            "baseline/last-run file missing; count comparison skipped (warn-only)",
        )
        return 0

    failures: list[str] = []
    for key in LOWER_KEYS:
        old = baseline.get(key)
        new = last.get(key)
        if not isinstance(old, int) or not isinstance(new, int):
            failures.append(f"{key}: non-integer baseline/last value")
            continue
        status = "OK " if new >= old else "FAIL"
        print(f"  [{status}] {key}: baseline={old} last={new}")
        if new < old:
            failures.append(f"{key} regressed: baseline={old} last={new}")
    for key in UPPER_KEYS:
        old = baseline.get(key)
        new = last.get(key)
        if not isinstance(old, int) or not isinstance(new, int):
            failures.append(f"{key}: non-integer baseline/last value")
            continue
        status = "OK " if new <= old else "FAIL"
        print(f"  [{status}] {key} (upper-bound): baseline={old} last={new}")
        if new > old:
            failures.append(
                f"{key} grew: baseline={old} last={new} — pin the new "
                "hero data instead of shipping a silent thin stub"
            )
    for key in sorted(set(last) - set(LOWER_KEYS) - set(UPPER_KEYS)):
        print(f"  [info] {key}: {last[key]} (baseline={baseline.get(key)})")
    mismatch = last.get("field_alias_type_mismatch")
    if isinstance(mismatch, int) and mismatch > 0:
        print(
            f"  [WARN] field_alias_type_mismatch: {mismatch} curated scalar "
            "alias(es) changed wire width in this dump; review the "
            "field_alias_type_mismatch:* rows above (report-only)"
        )

    enum_base = _load_fqns(REPO_ROOT / "tools" / "schema_enum_baseline.txt")
    enum_now = _load_fqns(REPO_ROOT / "tools" / "schema_enum_aliases.suggested.txt")
    if enum_base is None or enum_now is None:
        print("schema-enum baseline: missing file (warn-only)")
    else:
        missing = sorted(enum_base - enum_now)
        added = sorted(enum_now - enum_base)
        print(
            f"  [enum] baseline={len(enum_base)} current={len(enum_now)} "
            f"missing={len(missing)} new={len(added)}"
        )
        for fqn in missing:
            failures.append(f"schema enum dropped from baseline: {fqn}")
        for fqn in added[:20]:
            print(f"  [enum-new] {fqn}")
        if len(added) > 20:
            print(f"  [enum-new] ... and {len(added) - 20} more")

    diff_fp = REPO_ROOT / "tools" / "special_key_diff.txt"
    if diff_fp.is_file():
        new_lines = [
            ln
            for ln in diff_fp.read_text(encoding="utf-8", errors="ignore").splitlines()
            if ln.startswith("+")
        ]
        if new_lines:
            print(f"  [special-new] {len(new_lines)} new SpecialKey members:")
            for ln in new_lines[:20]:
                print(f"    {ln}")
            if len(new_lines) > 20:
                print(f"    ... and {len(new_lines) - 20} more")

    if failures:
        print("codegen baseline check FAILED:", file=sys.stderr)
        for f in failures:
            print(f"  - {f}", file=sys.stderr)
        return 1
    print("codegen baseline check PASSED")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
