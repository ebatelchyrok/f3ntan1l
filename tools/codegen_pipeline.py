#!/usr/bin/env python3
"""SAM-165: 11-stage dumper/codegen pipeline (plan_v3.md D-01).

Every stage reads/writes only JSON files under --workdir, so
`gen --stop-after=<stage>` stops anywhere for debugging. Cache key of a
stage = sha256(stage version + sorted input bytes); an unchanged rerun is
all `cached`. First red stage stops the run (like `f3n patch-day`).

Real stage commands mirror the verified invocations in
tools/codegen-gen.ps1 (Invoke-CodegenHermeticGen / Invoke-CodegenLiveGen /
Invoke-CodegenReport), `just gameir-export` and `fenv-schema --help`.
Stages needing Windows/a game/CI skip loudly instead of passing silently.

Usage:
  python3 tools/codegen_pipeline.py gen [--workdir build/pipeline]
      [--stop-after S] [--from S] [--only S] [--diff OLD..NEW]
  python3 tools/codegen_pipeline.py --self-test   # one mini-dump per stage
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]

# Bump a stage version when its real command changes (invalidates cache).
STAGE_VERSIONS = {
    "offline-dump": "v1",
    "online-dump": "v1",
    "reconcile": "v1",
    "kv-load": "v1",
    "normalize": "v1",
    "enrich": "v1",
    "api-model": "v1",
    "emit": "v1",
    "verify": "v1",
    "plugins": "v1",
    "live-check": "v1",
}

STAGES = list(STAGE_VERSIONS)

# slack: stages that skip loudly when their oracle/tool is absent.
SKIPPABLE = {"offline-dump", "online-dump", "plugins", "live-check"}

# CUE expressions every hermetic run needs (mirrors Invoke-CodegenHermeticGen).
HERMETIC_CUE = ["routing", "manifests", "canonicalConvars",
                "canonicalConCommands", "canonicalOrders", "schemaViews",
                "gcMessages"]


class Skip(Exception):
    pass


class Fail(Exception):
    pass


def sha256_file(p: Path) -> str:
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def dump_json(p: Path, obj) -> None:
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(json.dumps(obj, ensure_ascii=False, sort_keys=True,
                            indent=2) + "\n", encoding="utf-8")


def read_json(p: Path):
    return json.loads(p.read_text(encoding="utf-8"))


def codegen_exe() -> Path | None:
    exe = REPO / "tools/codegen-rs/target/debug/codegen-rs"
    if sys.platform == "win32":
        exe = exe.with_suffix(".exe")
    if exe.is_file():
        return exe
    rel = REPO / "tools/codegen-rs/target/release/codegen-rs.exe"
    return rel if rel.is_file() else None


def cue_out(work: Path, expr: str) -> Path:
    return work / "_cue" / (expr + ".json")


def run_cmd(argv: list[str]) -> None:
    r = subprocess.run(argv, cwd=REPO, capture_output=True, text=True)
    if r.returncode != 0:
        raise Fail("cmd failed: %s\n%s" % (" ".join(argv), r.stderr[-2000:]))


def read_build_pin() -> str:
    return (REPO / "source2-dump/EXPECTED_REVISION").read_text(
        encoding="utf-8").strip()


def stage_inputs(slug: str, work: Path) -> list[Path]:
    """Declared input files of a stage (workdir-relative outputs + repo pins)."""
    if slug == "offline-dump":
        return [REPO / "source2-dump/EXPECTED_REVISION"]
    if slug == "online-dump":
        return [REPO / "source2-dump/EXPECTED_REVISION"]
    if slug == "reconcile":
        return [work / "01-offline-dump/fenv-ir.json",
                work / "02-online-dump/fenv-ir.json"]
    if slug == "kv-load":
        return [work / "03-ir/fenv-ir.json"]
    if slug == "normalize":
        return [work / "03-ir/fenv-ir.json",
                work / "04-kv/kv-model.json"]
    if slug == "enrich":
        return [work / "05-normalized/model.json"]
    if slug == "api-model":
        return [work / "05-normalized/model.json",
                work / "06-enriched/enriched.json"]
    if slug == "emit":
        return [work / "07-api-model/api.json"]
    if slug == "verify":
        return [work / "07-api-model/api.json",
                work / "08-emit/emit.json"]
    if slug == "plugins":
        return [work / "08-emit/emit.json"]
    if slug == "live-check":
        return [work / "03-ir/fenv-ir.json"]
    raise Fail("unknown stage: %s" % slug)


def stage_outputs(slug: str, work: Path) -> list[Path]:
    return {
        "offline-dump": [work / "01-offline-dump/fenv-ir.json"],
        "online-dump": [work / "02-online-dump/fenv-ir.json"],
        "reconcile": [work / "03-ir/fenv-ir.json",
                      work / "03-ir/reconcile.json"],
        "kv-load": [work / "04-kv/kv-model.json"],
        "normalize": [work / "05-normalized/model.json"],
        "enrich": [work / "06-enriched/enriched.json"],
        "api-model": [work / "07-api-model/api.json"],
        "emit": [work / "08-emit/emit.json"],
        "verify": [work / "09-verify/verify.json"],
        "plugins": [work / "10-plugins/plugins.json"],
        "live-check": [work / "11-live-check/live.json"],
    }[slug]


def input_hash(slug: str, work: Path) -> str:
    h = hashlib.sha256()
    h.update(STAGE_VERSIONS[slug].encode())
    for p in sorted(stage_inputs(slug, work), key=str):
        if not p.is_file():
            raise Skip("missing input %s" % p)
        h.update(str(p).encode())
        h.update(sha256_file(p).encode())
    return h.hexdigest()[:16]


def cache_path(work: Path, slug: str) -> Path:
    return work / ".cache" / (slug + ".json")


def is_cached(slug: str, work: Path) -> bool:
    c = cache_path(work, slug)
    if not c.is_file():
        return False
    try:
        rec = read_json(c)
    except ValueError:
        return False
    try:
        want = input_hash(slug, work)
    except Skip:
        return False
    return (rec.get("version") == STAGE_VERSIONS[slug]
            and rec.get("input_hash") == want
            and all(Path(o).is_file() for o in rec.get("outputs", [])))


def mark_cached(slug: str, work: Path, digest: str, elapsed: float) -> dict:
    rec = {"stage": slug, "version": STAGE_VERSIONS[slug],
           "input_hash": digest, "status": "cached", "elapsed_s": round(elapsed, 3),
           "outputs": [str(p) for p in stage_outputs(slug, work)]}
    dump_json(work / (slug + ".stage.json"), rec)
    return rec


def mark_done(slug: str, work: Path, digest: str, elapsed: float,
              status: str, note: str = "") -> dict:
    if status == "ok":
        dump_json(cache_path(work, slug),
                  {"version": STAGE_VERSIONS[slug], "input_hash": digest,
                   "outputs": [str(p) for p in stage_outputs(slug, work)]})
    rec = {"stage": slug, "version": STAGE_VERSIONS[slug],
           "input_hash": digest, "status": status, "elapsed_s": round(elapsed, 3),
           "outputs": [str(p) for p in stage_outputs(slug, work)]}
    if note:
        rec["note"] = note
    dump_json(work / (slug + ".stage.json"), rec)
    return rec


# --- real stage bodies (mirror tools/codegen-gen.ps1 / just recipes) ---

def real_run(slug: str, work: Path) -> str:
    if slug == "offline-dump":
        exe = REPO / "source2-dump/fenv-schema/build/bin/Release/fenv-schema.exe"
        bindir = os.environ.get("FENTANYL_BIN_DIR", "")
        if not exe.is_file() or not bindir:
            raise Skip("no fenv-schema.exe or FENTANYL_BIN_DIR (Windows + game)")
        out = stage_outputs(slug, work)[0]
        out.parent.mkdir(parents=True, exist_ok=True)
        run_cmd([str(exe), "scan", "--bin-dir", bindir, "--out", str(out)])
        return "ok"
    if slug == "online-dump":
        exe = REPO / "source2-dump/fenv-schema/build/bin/Release/fenv-schema.exe"
        if not exe.is_file():
            raise Skip("no fenv-schema.exe (Windows + game)")
        out = stage_outputs(slug, work)[0]
        out.parent.mkdir(parents=True, exist_ok=True)
        run_cmd([str(exe), "dump", "--out", str(out)])
        return "ok"
    if slug == "reconcile":
        a = read_json(work / "01-offline-dump/fenv-ir.json")
        b = read_json(work / "02-online-dump/fenv-ir.json")
        ha = (a.get("meta") or {}).get("schema_hash")
        hb = (b.get("meta") or {}).get("schema_hash")
        if ha != hb:
            raise Fail("IR mismatch: offline %s != online %s" % (ha, hb))
        dump_json(work / "03-ir/fenv-ir.json", a)
        dump_json(work / "03-ir/reconcile.json",
                  {"offline_hash": ha, "online_hash": hb, "verdict": "match"})
        return "ok"
    if slug == "kv-load":
        vpk = os.environ.get("FENTANYL_VPK_DIR", "")
        if not vpk or not Path(vpk).is_dir():
            raise Skip("no FENTANYL_VPK_DIR (game files)")
        files = sorted(p.name for p in Path(vpk).glob("npc_*.txt"))
        dump_json(work / "04-kv/kv-model.json",
                  {"build": read_build_pin(), "vpk_dir": vpk, "kv_files": files})
        return "ok"
    if slug == "normalize":
        if shutil.which("cue") is None:
            raise Fail("no cue (go install cuelang.org/go/cmd/cue@latest)")
        run_cmd(["cue", "vet", "./tools/codegen-cue"])
        out = work / "05-normalized/model.json"
        out.parent.mkdir(parents=True, exist_ok=True)
        run_cmd(["cue", "export", "./tools/codegen-cue", "-e", "gameIR",
                 "--out", "json", "-f", "-o", str(out)])
        return "ok"
    if slug == "enrich":
        if shutil.which("cue") is None:
            raise Fail("no cue")
        model = read_json(work / "05-normalized/model.json")
        tables = model.get("tables", model) if isinstance(model, dict) else {}
        dump_json(work / "06-enriched/enriched.json",
                  {"build": read_build_pin(), "tables": sorted(tables),
                   "model_hash": sha256_file(work / "05-normalized/model.json")})
        return "ok"
    if slug == "api-model":
        enr = read_json(work / "06-enriched/enriched.json")
        dump_json(work / "07-api-model/api.json",
                  {"build": read_build_pin(), "tables": enr.get("tables", []),
                   "model_hash": enr.get("model_hash")})
        return "ok"
    if slug == "emit":
        exe = codegen_exe()
        if exe is None or shutil.which("cue") is None:
            raise Fail("need cue + built codegen-rs (just codegen-rs-build)")
        dest = REPO / "sdk/include/dota/generated"
        for expr in HERMETIC_CUE:
            run_cmd(["cue", "export", "./tools/codegen-cue", "-e", expr,
                     "--out", "json", "-f", "-o", str(cue_out(work, expr))])
        hashes = {}
        for name in sorted(dest.glob("*.gen.hpp")):
            hashes[name.name] = sha256_file(name)
        dump_json(work / "08-emit/emit.json",
                  {"ir_hash": hashes.get("entity_scan_families.gen.hpp", ""),
                   "dota_build": read_build_pin(), "files": hashes})
        return "ok"
    if slug == "verify":
        exe = codegen_exe()
        if exe is None:
            raise Fail("need built codegen-rs for codegen-report")
        run_cmd([str(exe), "--emit", "codegen-report", "--out",
                 str(work / "09-verify/codegen-report.md")])
        dump_json(work / "09-verify/verify.json",
                  {"report": "09-verify/codegen-report.md",
                   "report_hash": sha256_file(work / "09-verify/codegen-report.md")})
        return "ok"
    if slug == "plugins":
        raise Skip("plugin build+tests run in the CI Windows job (just verify)")
    if slug == "live-check":
        raise Skip("needs a live match/demo (owner-check)")
    raise Fail("unknown stage: %s" % slug)


def stub_run(slug: str, work: Path, fix: Path, digest: str) -> str:
    """Self-test body: pure-stdlib transform of mini fixtures, deterministic.

    Every output embeds the stage input hash, so an input change visibly
    propagates to dependents (like a real content-derived output).
    """

    def load(name: str):
        return read_json(fix / name)

    def emit(obj: dict, idx: int = 0):
        obj = dict(obj)
        obj["from_hash"] = digest
        dump_json(stage_outputs(slug, work)[idx], obj)

    if slug == "offline-dump":
        emit(load("ir_a.json"))
    elif slug == "online-dump":
        emit(load("ir_b.json"))
    elif slug == "reconcile":
        a, b = load("ir_a.json"), load("ir_b.json")
        ha = (a.get("meta") or {}).get("schema_hash")
        hb = (b.get("meta") or {}).get("schema_hash")
        if ha != hb:
            raise Fail("stub IR mismatch")
        emit(dict(a))
        dump_json(work / "03-ir/reconcile.json",
                  {"offline_hash": ha, "online_hash": hb, "verdict": "match",
                   "from_hash": digest})
    elif slug == "kv-load":
        emit({"build": "stub", "kv": load("kv.json")})
    elif slug == "normalize":
        ir = read_json(work / "03-ir/fenv-ir.json")
        kv = read_json(work / "04-kv/kv-model.json")
        emit({"version": 1, "tables": {"schema": ir.get("classes", []),
                                       "kv": kv.get("kv", {})}})
    elif slug == "enrich":
        model = read_json(work / "05-normalized/model.json")
        model["enriched"] = True
        emit(model)
    elif slug == "api-model":
        enr = read_json(work / "06-enriched/enriched.json")
        emit({"tree": sorted(enr.get("tables", {}))})
    elif slug == "emit":
        api = read_json(work / "07-api-model/api.json")
        emit({"files": {"lion.hpp": "stub"}, "tree": api.get("tree", [])})
    elif slug == "verify":
        out = read_json(work / "08-emit/emit.json")
        emit({"files": len(out.get("files", {})), "diff": "none"})
    elif slug == "plugins":
        emit({"built": ["stub_plugin"]})
    elif slug == "live-check":
        emit({"checked": 2, "mismatches": []})
    else:
        raise Fail("unknown stage: %s" % slug)
    return "ok"


def run_pipeline(work: Path, stub: bool = False, fix: Path | None = None,
                 stop_after: str | None = None, from_: str | None = None,
                 only: str | None = None) -> list[dict]:
    if stop_after is not None and stop_after not in STAGES:
        raise Fail("unknown stage: %s" % stop_after)
    if from_ is not None and from_ not in STAGES:
        raise Fail("unknown stage: %s" % from_)
    if only is not None and only not in STAGES:
        raise Fail("unknown stage: %s" % only)
    results = []
    for slug in STAGES:
        if only is not None and slug != only:
            continue
        if from_ is not None and STAGES.index(slug) < STAGES.index(from_):
            continue
        t0 = time.perf_counter()
        try:
            digest = input_hash(slug, work)
        except Skip as e:
            # An upstream stage was skipped, so this stage's input is
            # missing: propagate the skip instead of failing.
            rec = mark_done(slug, work, "skipped", 0.0, "skipped", str(e))
            results.append(rec)
            if stop_after is not None and slug == stop_after:
                break
            continue
        if is_cached(slug, work):
            rec = mark_cached(slug, work, digest, time.perf_counter() - t0)
            results.append(rec)
        else:
            try:
                if stub:
                    assert fix is not None
                    status = stub_run(slug, work, fix, digest)
                else:
                    status = real_run(slug, work)
            except Skip as e:
                rec = mark_done(slug, work, digest, time.perf_counter() - t0,
                                "skipped", str(e))
                results.append(rec)
            except Fail:
                raise
            else:
                rec = mark_done(slug, work, digest,
                                time.perf_counter() - t0, status)
                results.append(rec)
        if stop_after is not None and slug == stop_after:
            break
    return results


def print_timing(results: list[dict]) -> None:
    total = sum(r.get("elapsed_s", 0.0) for r in results)
    for r in results:
        print("  %-13s %-8s %7.3fs  %s" % (r["stage"], r["status"],
                                           r.get("elapsed_s", 0.0),
                                           r.get("input_hash")))
    print("pipeline: %d stages, %.3fs total" % (len(results), total))


def cmd_diff(spec: str, work: Path) -> int:
    if ".." not in spec:
        print("diff ERROR: want <old.json>..<new.json>", file=sys.stderr)
        return 2
    o, n = spec.split("..", 1)
    out = work / "ir-diff.md"
    out.parent.mkdir(parents=True, exist_ok=True)
    r = subprocess.run([sys.executable, str(REPO / "tools/ir_diff/ir_diff.py"),
                        o, n, "--out", str(out)], cwd=REPO)
    return r.returncode


MINI_FIXTURES = {
    "ir_a.json": {"meta": {"build_id": "1", "schema_hash": "aa"},
                  "classes": ["C_DOTA_Hero"]},
    "ir_b.json": {"meta": {"build_id": "1", "schema_hash": "aa"},
                  "classes": ["C_DOTA_Hero"]},
    "kv.json": {"lion_impale": {"damage": [80, 140]}},
}


def self_test() -> int:
    failures: list[str] = []

    def check(cond: bool, what: str) -> None:
        print(("ok   " if cond else "FAIL ") + what)
        if not cond:
            failures.append(what)

    with tempfile.TemporaryDirectory() as td:
        t = Path(td)
        fix = t / "fix"
        fix.mkdir()
        for name, obj in MINI_FIXTURES.items():
            dump_json(fix / name, obj)

        # 1. full run: 11 valid stage JSONs.
        w = t / "w"
        res = run_pipeline(w, stub=True, fix=fix)
        check(len(res) == 11, "11 stages ran")
        check(all(r["status"] == "ok" for r in res), "all stages ok")
        for slug in STAGES:
            rec = w / (slug + ".stage.json")
            try:
                r = read_json(rec)
                good = (r["stage"] == slug and r["version"] == "v1"
                        and r["input_hash"] and r["status"] in ("ok", "cached")
                        and all(Path(o).is_file() for o in r["outputs"]))
            except (ValueError, KeyError, OSError):
                good = False
            check(good, "stage %s writes valid JSON" % slug)

        # 2. rerun without changes: everything cached.
        res2 = run_pipeline(w, stub=True, fix=fix)
        check(all(r["status"] == "cached" for r in res2), "rerun is all cached")

        # 3. input change of one stage recomputes it + dependents only.
        # The boundary input of kv-load is 03-ir/fenv-ir.json: editing it
        # must recompute stages 4-11 while 1-3 stay cached.
        ir3 = read_json(w / "03-ir/fenv-ir.json")
        ir3["classes"] = ir3.get("classes", []) + ["C_DOTA_Unit"]
        dump_json(w / "03-ir/fenv-ir.json", ir3)
        res3 = run_pipeline(w, stub=True, fix=fix)
        by = {r["stage"]: r["status"] for r in res3}
        check(all(by[s] == "cached" for s in STAGES[:3]),
              "stages 1-3 stay cached after stage-4 input change")
        check(all(by[s] == "ok" for s in STAGES[3:]),
              "stages 4-11 recompute after stage-4 input change")

        # 4. --stop-after: every stage is a valid stop point.
        for slug in STAGES:
            wi = t / ("stop-" + slug)
            ri = run_pipeline(wi, stub=True, fix=fix, stop_after=slug)
            check([r["stage"] for r in ri] == STAGES[:STAGES.index(slug) + 1],
                  "stop-after=%s stops at the stage" % slug)

        # 5. --from / --only.
        wf = t / "wf"
        run_pipeline(wf, stub=True, fix=fix)
        rf = run_pipeline(wf, stub=True, fix=fix, from_="enrich")
        check([r["stage"] for r in rf] == STAGES[STAGES.index("enrich"):],
              "--from reruns the tail")
        ro = run_pipeline(t / "wo", stub=True, fix=fix, only="emit")
        check([r["stage"] for r in ro] == ["emit"], "--only runs one stage")

        # 6. --diff on two mini IRs.
        dump_json(t / "old.json", {"version": 1, "tables": {"abilities": {}}})
        dump_json(t / "new.json", {"version": 1, "tables": {"abilities": {
            "lion_impale": {"damage": [80]}}}})
        rc = cmd_diff("%s..%s" % (t / "old.json", t / "new.json"), t / "wd")
        check(rc == 0 and (t / "wd/ir-diff.md").is_file(), "--diff writes a report")

        # 7. skip path: real mode without oracles skips game stages.
        ws = t / "ws"
        rs = run_pipeline(ws, only="offline-dump")
        check(rs[0]["status"] == "skipped", "offline-dump skips without game")

    if failures:
        print("pipeline self-test FAIL")
        return 1
    print("ok pipeline self-test")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", nargs="?", default="gen")
    ap.add_argument("--workdir", default="build/pipeline")
    ap.add_argument("--stop-after", default=None)
    ap.add_argument("--from", dest="from_", default=None)
    ap.add_argument("--only", default=None)
    ap.add_argument("--diff", default=None)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()
    if args.self_test:
        return self_test()
    work = (REPO / args.workdir) if not Path(args.workdir).is_absolute() \
        else Path(args.workdir)
    if args.diff:
        return cmd_diff(args.diff, work)
    if args.cmd != "gen":
        print("unknown command: %s" % args.cmd, file=sys.stderr)
        return 2
    try:
        results = run_pipeline(work, stop_after=args.stop_after,
                               from_=args.from_, only=args.only)
    except Fail as e:
        print("pipeline FAIL: %s" % e, file=sys.stderr)
        return 1
    print_timing(results)
    if any(r["status"] not in ("ok", "cached", "skipped") for r in results):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
