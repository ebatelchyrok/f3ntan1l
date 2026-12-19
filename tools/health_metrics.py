#!/usr/bin/env python3
"""SAM-176 (plan_v3 V-16): project-health metrics as JSON per release.

One JSON object, hermetic inputs only (committed files + git). Anything not
measurable without CI or a release log is an explicit null with a reason,
never a fabricated number:

  generated_share         generated .hpp lines / all sdk .hpp lines.
  codegen_manual_overrides  `family:` delta entries in
                          tools/codegen-cue/overlays (manual steering on top
                          of families.cue; 0 on the zero-delta build 7004).
  catalog_coverage         mean of tools/coverage/baseline.json metric values
                          (components included; the 0.0 rows are tracked
                          open work, not a veto).
  edit_cycle_minutes       median of bench/edit_cycle.json probes in
                         minutes (SAM-221, plan U-07), else null.
  patch_to_host_hours      null: needs a release log with game-patch dates.
  broken_corpus_plugins   plugins/*.cpp files mentioning a verb removed
                          since base (0 today; null when base unreadable).
  expired_flags           expired rows in tools/host_flags.txt.

Usage:
  python tools/health_metrics.py [--out build/health.json]
  python tools/health_metrics.py --check [--metrics build/health.json]
  python tools/health_metrics.py --self-test
`--check` validates schema (required keys, types, 0..1 share ranges); the
first validated output on dev is committed as tools/health_baseline.json.
"""
from __future__ import annotations

import argparse
import datetime
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from changelog import parse_verbs as parse_bridge_verbs

REPO = Path(__file__).resolve().parents[1]
COVERAGE_BASELINE = REPO / "tools" / "coverage" / "baseline.json"
FLAGS = REPO / "tools" / "host_flags.txt"
EXPECTED = REPO / "source2-dump" / "EXPECTED_REVISION"
# Тот же порядок, что в tools/changelog.py: PR идут против dev.
BASE_REFS = ("origin/dev", "origin/master", "dev", "master")

REQUIRED: dict[str, type | tuple[type, ...]] = {
    "generated_at": str,
    "release": str,
    "generated_share": dict,
    "codegen_manual_overrides": int,
    "catalog_coverage": dict,
    "edit_cycle_minutes": (int, float, type(None)),
    "patch_to_host_hours": (int, float, type(None)),
    "broken_corpus_plugins": (int, type(None)),
    "expired_flags": int,
}


def count_lines(path: Path) -> int:
    try:
        with path.open(encoding="utf-8", errors="replace") as f:
            return sum(1 for _ in f)
    except OSError:
        return 0


def generated_share() -> dict:
    gen = num = 0
    for p in (REPO / "sdk" / "include").rglob("*.hpp"):
        n = count_lines(p)
        num += n
        if "generated" in p.parts:
            gen += n
    return {"value": round(gen / num, 4) if num else 0.0,
            "generated_lines": gen, "total_lines": num}


def codegen_manual_overrides() -> int:
    """Ручные обходы кодогенератора: `family:`-записи в overlays/ (дельты
    поверх families.cue). Комментарии и словарные токены (`"override"`)
    в canonical_*.cue — данные и словарь, а не обходы; current build 7004
    едет на нулевой дельте (`routing: {}`), значит метрика 0."""
    n = 0
    for p in (REPO / "tools" / "codegen-cue" / "overlays").glob("*.cue"):
        try:
            text = p.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        n += len(re.findall(r"(?m)^\s*[A-Za-z_]\w*\s*:\s*\{family:", text))
    return n


def catalog_coverage() -> dict:
    try:
        data = json.loads(COVERAGE_BASELINE.read_text(encoding="utf-8"))
        metrics = data.get("metrics", {})
        values = {k: v["value"] for k, v in metrics.items()
                  if isinstance(v, dict) and isinstance(v.get("value"),
                                                        (int, float))}
    except (OSError, ValueError):
        values = {}
    mean = sum(values.values()) / len(values) if values else 0.0
    return {"value": round(mean, 4),
            "components": values,
            "source": "tools/coverage/baseline.json"}


def git(args: list[str]) -> str | None:
    try:
        r = subprocess.run(["git", *args], cwd=REPO, capture_output=True,
                           timeout=60, text=True)
    except (OSError, subprocess.SubprocessError):
        return None
    return r.stdout if r.returncode == 0 else None


def pick_base(run) -> str | None:
    """First resolving ref wins (one bad ref must not hide the rest)."""
    for ref in BASE_REFS:
        out = run(["merge-base", "HEAD", ref])
        if out and out.strip():
            return out.strip().splitlines()[0]
    return None


def removed_verbs() -> set[str] | None:
    """Вербы, убитые с базы: тот же top-comma парсер, что в changelog.py.

    Свой строчный регэксп здесь раньше расходился с ним на многострочных
    X(...)-записях таблицы, поэтому наборы удалённых глаголов различались.
    """
    rev = pick_base(git)
    if rev is None:
        return None
    base = git(["show", f"{rev}:sdk/include/dota/detail/bridge_def.hpp"])
    if base is None:
        return None
    cur = (REPO / "sdk" / "include" / "dota" / "detail"
           / "bridge_def.hpp").read_text(encoding="utf-8")
    return set(parse_bridge_verbs(base)) - set(parse_bridge_verbs(cur))


def broken_corpus_plugins() -> int | None:
    removed = removed_verbs()
    if removed is None:
        return None
    if not removed:
        return 0
    needles = [re.compile(r"\b%s\b" % re.escape(v)) for v in removed]
    broken = 0
    for p in (REPO / "plugins").glob("*.cpp"):
        try:
            text = p.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        if any(rx.search(text) for rx in needles):
            broken += 1
    return broken


EDIT_CYCLE_PROBES = REPO / "bench" / "edit_cycle.json"


def edit_cycle_minutes() -> float | None:
    """What: медиана замеров цикла правки (save→sync→retest) в минутах.
    Low-level: bench/edit_cycle.json — JSON lines {"seconds": N} от
    `f3n watch --cycle-out` (U-07); медиана устойчива к выбросам.
    Cost: чтение одного маленького файла.
    Thread: any (CLI)."""
    try:
        rows = [json.loads(line) for line in
                EDIT_CYCLE_PROBES.read_text(encoding="utf-8").splitlines()
                if line.strip()]
    except (OSError, ValueError):
        return None
    secs = sorted(float(r["seconds"]) for r in rows
                  if isinstance(r, dict)
                  and isinstance(r.get("seconds"), (int, float))
                  and not isinstance(r.get("seconds"), bool))
    if not secs:
        return None
    mid = len(secs) // 2
    median = secs[mid] if len(secs) % 2 else (secs[mid - 1] + secs[mid]) / 2
    return round(median / 60, 4)


def expired_flags() -> int:
    try:
        text = FLAGS.read_text(encoding="utf-8")
    except OSError:
        return 0
    today = datetime.date.today()
    n = 0
    for line in text.splitlines():
        s = line.strip()
        if not s or s.startswith("#"):
            continue
        m = re.search(r"until:\s*(\d{4}-\d{2}-\d{2})", s)
        if m:
            try:
                if datetime.date.fromisoformat(m.group(1)) < today:
                    n += 1
            except ValueError:
                pass
    return n


def build_metrics() -> dict:
    try:
        release = EXPECTED.read_text(encoding="utf-8").strip()
    except OSError:
        release = "dev"
    broken = broken_corpus_plugins()
    edit_cycle = edit_cycle_minutes()
    return {
        "generated_at": datetime.date.today().isoformat(),
        "release": release or "dev",
        "generated_share": generated_share(),
        "codegen_manual_overrides": codegen_manual_overrides(),
        "catalog_coverage": catalog_coverage(),
        "edit_cycle_minutes": edit_cycle,
        "edit_cycle_note": ("median of bench/edit_cycle.json probes "
                            "(f3n watch --cycle-out)"
                            if edit_cycle is not None else
                            "needs CI timing data (plan U-07), "
                            "no bench/edit_cycle.json probes"),
        "patch_to_host_hours": None,
        "patch_to_host_note": "needs a release log with game-patch dates",
        "broken_corpus_plugins": broken,
        "broken_corpus_note": ("no base revision readable" if broken is None
                               else "corpus plugins mentioning removed verbs"),
        "expired_flags": expired_flags(),
    }


def is_num(v: object) -> bool:
    """Число для метрик: int/float, но не bool (True — не счётчик)."""
    return isinstance(v, (int, float)) and not isinstance(v, bool)


def validate(metrics: dict) -> list[str]:
    errors = []
    for key, want in REQUIRED.items():
        if key not in metrics:
            errors.append(f"health: missing key `{key}`")
        elif not isinstance(metrics[key], want):
            errors.append(f"health: `{key}` has wrong type "
                          f"({type(metrics[key]).__name__})")
        elif want is int and isinstance(metrics[key], bool):
            errors.append(f"health: `{key}` must be an int, not bool")
    share = metrics.get("generated_share")
    if isinstance(share, dict):
        v = share.get("value")
        if not is_num(v) or not 0.0 <= v <= 1.0:
            errors.append("health: generated_share.value must be in [0, 1]")
    cov = metrics.get("catalog_coverage")
    if isinstance(cov, dict):
        v = cov.get("value")
        if not is_num(v) or not 0.0 <= v <= 1.0:
            errors.append("health: catalog_coverage.value must be in [0, 1]")
        comps = cov.get("components")
        if isinstance(comps, dict):
            for name, cv in comps.items():
                if not is_num(cv) or not 0.0 <= cv <= 1.0:
                    errors.append(f"health: catalog_coverage.components"
                                  f"`{name}` must be in [0, 1]")
    for key in ("codegen_manual_overrides", "expired_flags"):
        v = metrics.get(key)
        if isinstance(v, int) and not isinstance(v, bool) and v < 0:
            errors.append(f"health: `{key}` must be >= 0")
    v = metrics.get("broken_corpus_plugins")
    if v is not None and (isinstance(v, bool)
                          or (isinstance(v, int) and v < 0)):
        errors.append("health: `broken_corpus_plugins` must be a "
                      "non-negative int or null")
    return errors


def run_generate(out: Path) -> int:
    metrics = build_metrics()
    errors = validate(metrics)
    if errors:
        for e in errors:
            print(f"::error::{e}")
        print(f"health-metrics FAILED: {len(errors)} schema problem(s)")
        return 1
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(metrics, indent=2) + "\n", encoding="utf-8")
    cov = metrics["catalog_coverage"]["value"]
    print(f"health-metrics OK (generated_share="
          f"{metrics['generated_share']['value']}, overrides="
          f"{metrics['codegen_manual_overrides']}, catalog={cov}, "
          f"broken_plugins={metrics['broken_corpus_plugins']}, "
          f"expired_flags={metrics['expired_flags']}) -> {out}")
    return 0


def run_check(path: Path) -> int:
    try:
        metrics = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        print(f"::error::health: cannot read {path}: {e}")
        return 1
    errors = validate(metrics if isinstance(metrics, dict) else {})
    if errors:
        for e in errors:
            print(f"::error::{e}")
        print(f"health-check FAILED: {len(errors)} schema problem(s)")
        return 1
    print(f"health-check OK ({path})")
    return 0


def self_test() -> int:
    failures = 0

    def check(cond: bool, what: str, detail: str = "") -> None:
        nonlocal failures
        print(("PASS" if cond else "FAIL") + f" self-test {what}"
              + (f": {detail}" if detail else ""))
        failures += not cond

    calls = []
    fake = lambda args: calls.append(args) or ("" if args[-1] == "origin/dev" else "abc123\n")
    check(pick_base(fake) == "abc123", "pick-base-skips-missing-ref", str(calls))
    check(pick_base(lambda args: None) is None, "pick-base-none")

    with tempfile.TemporaryDirectory() as tmp:
        good = Path(tmp) / "good.json"
        good.write_text(json.dumps(build_metrics()))
        check(validate(json.loads(good.read_text())) == [], "schema-good",
              good.read_text()[:120])
        bad = dict(json.loads(good.read_text()))
        bad["generated_share"] = {"value": 1.5}
        bad["expired_flags"] = -1
        del bad["catalog_coverage"]
        errs = validate(bad)
        check(any("generated_share.value" in e for e in errs), "schema-share-range",
              str(errs))
        check(any("expired_flags" in e for e in errs), "schema-nonneg", str(errs))
        check(any("catalog_coverage" in e and "missing" in e for e in errs),
              "schema-required", str(errs))
        # bool — не счётчик: True проходит isinstance(x, int), но схемой
        # отвергается; компоненты покрытия проверяются по диапазону.
        bad2 = dict(json.loads(good.read_text()))
        bad2["expired_flags"] = True
        bad2["codegen_manual_overrides"] = False
        comps = bad2["catalog_coverage"]
        comps["components"] = dict(comps["components"])
        comps["components"]["heroes"] = 1.5
        errs2 = validate(bad2)
        check(any("expired_flags" in e and "bool" in e for e in errs2),
              "schema-bool-expired", str(errs2))
        check(any("codegen_manual_overrides" in e and "bool" in e
                  for e in errs2), "schema-bool-overrides", str(errs2))
        check(any("components" in e and "heroes" in e for e in errs2),
              "schema-component-range", str(errs2))
        # Паритет с changelog: многострочная X-запись видна общему парсеру.
        multi = ("#define DOTA_SDK_API_TABLE(X) \\\n"
                 "  X(void *, Mem_Cpy, \\\n"
                 "    (void *dst, const void *src, size_t n)) \\\n"
                 "  X(void, Mem_Free, (void *ptr)) \\\n"
                 "#define DOTA_ABI_GROUPS(G)\n")
        check(set(parse_bridge_verbs(multi)) == {"Mem_Cpy", "Mem_Free"},
              "multiline-verb-parsed", str(sorted(parse_bridge_verbs(multi))))
        check(run_check(good) == 0, "check-good-passes")
        check(run_check(Path(tmp) / "nope.json") == 1, "check-missing-fails")
        # SAM-221 (U-07): медиана проб цикла правки, мусор/пусто — None.
        saved_probes = EDIT_CYCLE_PROBES
        try:
            probe = Path(tmp) / "edit_cycle.json"
            probe.write_text('{"seconds": 3.0, "note": "x"}\n'
                             '{"seconds": 1.0}\n{"seconds": 2.0}\n',
                             encoding="utf-8")
            globals()["EDIT_CYCLE_PROBES"] = probe
            check(edit_cycle_minutes() == round(2.0 / 60, 4),
                  "edit-cycle-median", str(edit_cycle_minutes()))
            probe.write_text("not json\n", encoding="utf-8")
            check(edit_cycle_minutes() is None, "edit-cycle-garbage-none")
            probe.unlink()
            check(edit_cycle_minutes() is None, "edit-cycle-missing-none")
        finally:
            globals()["EDIT_CYCLE_PROBES"] = saved_probes

    print("ok health_metrics self-test" if failures == 0
          else f"health_metrics self-test FAILED: {failures} case(s)")
    return 1 if failures else 0


def main() -> int:
    ap = argparse.ArgumentParser(description="health metrics JSON")
    ap.add_argument("--out", default="build/health.json")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--metrics", default="build/health.json")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()
    if args.self_test:
        return self_test()
    if args.check:
        return run_check(REPO / args.metrics)
    return run_generate(REPO / args.out)


if __name__ == "__main__":
    sys.exit(main())
