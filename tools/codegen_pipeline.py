#!/usr/bin/env python3
"""SAM-165: 11-stage dumper/codegen pipeline (plan_v3.md D-01).

Every stage reads/writes only JSON files under --workdir, so
`gen --stop-after=<stage>` stops anywhere for debugging. Cache key of a
stage = sha256(stage version + sorted input bytes + toolchain/oracle
fingerprints); an unchanged rerun is all `cached`. First red stage stops
the run (like `f3n patch-day`).

Stage 8 runs the real codegen-rs emitters with the same commands as
tools/codegen-gen.ps1 (Invoke-CodegenHermeticGen / Invoke-CodegenLiveGen /
Invoke-CodegenReport): hermetic outputs are installed into the tree exactly
like `just gen`, so `just gen-check` is empty afterwards. Stages 6-7 do not
reimplement owners: they assemble the exact JSON inputs the emitters consume
(kind tables / canonicals / modifier states) via `cue export`.

Exit codes: 0 = every ran stage ok/cached; 2 = some stage skipped (no oracle
on this machine, loud in `*.stage.json`, NOT green); 1 = a stage failed.

Hermetic Linux path (no game, needs cue + built codegen-rs):
  python3 tools/codegen_pipeline.py gen --from normalize --stop-after verify

Usage:
  python3 tools/codegen_pipeline.py gen [--workdir build/pipeline]
      [--stop-after S] [--from S] [--only S] [--diff OLD..NEW]
  python3 tools/codegen_pipeline.py ir find <ir.json> <substr>
  python3 tools/codegen_pipeline.py ir diff <old.json> <new.json>
  python3 tools/codegen_pipeline.py ir check <ir.json>
  python3 tools/codegen_pipeline.py ir from-fenv <fenv-ir.json>
      [--out 06-enriched/members.json]
  python3 tools/codegen_pipeline.py ir apply-overrides <ir.json>
      --overrides-dir tools/codegen-cue/ir-overrides [...]
      # (the enrich stage runs from-fenv + apply-overrides itself, D-26)
  python3 tools/codegen_pipeline.py --self-test   # real bodies, fake oracles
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
    "offline-dump": "v2",
    "online-dump": "v2",
    "reconcile": "v4",
    "kv-load": "v3",
    "normalize": "v2",
    "enrich": "v3",
    "api-model": "v2",
    "emit": "v3",
    "verify": "v3",
    "plugins": "v2",
    "live-check": "v2",
}

STAGES = list(STAGE_VERSIONS)

# cue expression -> api.json section assembled by enrich/api-model stages.
# Same expressions tools/codegen-gen.ps1 exports for the emitters.
ENRICH_EXPORTS = {
    "kind_tables": "specialKindTables",
    "special_keys": "canonicalSpecialKeys",
}
APIMODEL_EXPORTS = {
    "routing": "routing",
    "manifests": "manifests",
    "convars": "canonicalConvars",
    "concommands": "canonicalConCommands",
    "orders": "canonicalOrders",
    "schema_views": "schemaViews",
    "class_tables": "classTables",
    "gc_messages": "gcMessages",
    "abilities": "canonicalAbilities",
    "heroes": "canonicalHeroes",
    "items": "canonicalItems",
    "buffs": "canonicalBuffs",
    "modifier_states": "modifierStates",
    "ability_modifiers": "abilityModifiers",
}

# Live-VPK key/value tables codegen-rs readers consume (abilities.rs,
# heroes.rs, items.rs, kinds.rs, specials.rs). Per-hero files under
# scripts/npc/heroes/ have no list emitter: live emitters read the VPK
# directly at emit time; kv-model.json pins the five root tables.
KV_PATHS = [
    "scripts/npc/items.txt",
    "scripts/npc/npc_abilities.txt",
    "scripts/npc/npc_heroes.txt",
    "scripts/npc/npc_ability_ids.txt",
    "scripts/npc/npc_units.txt",
]


# SAM-168 (plan_v3 §D-02): KV file -> (vpk-kv JSON root, resource kind).
# `npc_ability_ids.txt` is intentionally absent: its values repeat names the
# ability/item tables already yield, keyed by number instead of by name.
RESOURCE_KV_ROOTS = {
    "npc_abilities.txt": ("DOTAAbilities", "ability"),
    "items.txt": ("DOTAItems", "item"),
    "npc_heroes.txt": ("DOTAHeroes", "unit"),
    "npc_units.txt": ("DOTAUnits", "unit"),
}

# Ability/item block predicate, mirroring
# `tools/codegen-rs/src/discover.rs::collect_ability_blocks`: a table that
# carries behaviour, values, specials or a cost — never the `Version`
# stamp or the `ability_base` template.
ABILITY_BLOCK_KEYS = frozenset(
    ["AbilityBehavior", "AbilityValues", "AbilitySpecial", "ItemCost"])


def extract_resource_names(files: dict[str, str]
                           ) -> tuple[list[dict], dict]:
    """KV name blocks -> sorted `ResourceNameIR`-shaped rows plus stats.

    `files` maps a VPK path to its `--emit vpk-kv` JSON text (see
    `tools/codegen-rs/src/kv.rs`). Only shapes stable across patches are
    read: entity tables by root, `special_bonus_*` talents by convention,
    nested `Modifiers` tables by exact key. Sounds, particles, facets and
    game events have no pinned shape in these five files and are not
    extracted here. Unparseable texts land in `stats["unparsed"]` — never
    fatal, so observation rows cannot break the schema stages.
    """
    rows: dict[tuple[str, str], dict] = {}
    stats: dict = {"files": 0, "rows": 0, "by_kind": {}, "unparsed": []}

    def add(kind: str, name: str) -> None:
        if not isinstance(name, str) or not name:
            return
        if (kind, name) not in rows:
            rows[(kind, name)] = {"module": "", "kind": kind, "name": name}

    def walk_modifiers(node) -> None:
        if isinstance(node, dict):
            for key, value in node.items():
                if key == "Modifiers" and isinstance(value, dict):
                    for mod in value:
                        add("modifier", mod)
                else:
                    walk_modifiers(value)
        elif isinstance(node, list):
            for value in node:
                walk_modifiers(value)

    def walk_ability_blocks(node, kind: str) -> None:
        if isinstance(node, dict):
            for key, value in node.items():
                if not isinstance(value, dict):
                    continue
                if (key not in ("Version", "ability_base") and
                        any(k in value for k in ABILITY_BLOCK_KEYS)):
                    add("talent" if key.startswith("special_bonus_") else kind,
                        key)
                else:
                    walk_ability_blocks(value, kind)
        elif isinstance(node, list):
            for value in node:
                walk_ability_blocks(value, kind)

    for vp, text in files.items():
        base = vp.rsplit("/", 1)[-1]
        if base not in RESOURCE_KV_ROOTS:
            continue
        root_key, kind = RESOURCE_KV_ROOTS[base]
        try:
            doc = json.loads(text)
        except ValueError:
            stats["unparsed"].append(vp)
            continue
        table = doc.get(root_key) if isinstance(doc, dict) else None
        if not isinstance(table, dict):
            stats["unparsed"].append(vp)
            continue
        stats["files"] += 1
        if kind in ("ability", "item"):
            # Abilities and items recurse: `collect_ability_blocks`
            # flattens nested blocks the same way.
            walk_ability_blocks(table, kind)
        else:
            # Flat entity tables: verbatim KV identities, minus the
            # `Version` stamp and `*_base` templates (`npc_dota_hero_base`
            # is not a real unit, like `ability_base` is not a spell).
            for name, body in table.items():
                if (name == "Version" or name.endswith("_base")
                        or not isinstance(body, dict)):
                    continue
                add(kind, name)
        walk_modifiers(table)
    ordered = sorted(rows.values(), key=lambda r: (r["kind"], r["name"]))
    by_kind: dict[str, int] = {}
    for row in ordered:
        by_kind[row["kind"]] = by_kind.get(row["kind"], 0) + 1
    stats["rows"] = len(ordered)
    stats["by_kind"] = by_kind
    return ordered, stats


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
    with open(p, "w", encoding="utf-8", newline="\n") as f:
        f.write(json.dumps(obj, ensure_ascii=False, sort_keys=True,
                           indent=2) + "\n")


def read_json(p: Path):
    return json.loads(p.read_text(encoding="utf-8"))


def rel(p: Path, work: Path | None = None) -> str:
    """Host-independent path for outputs (never absolute: determinism).

    Repo-first order keeps the default in-repo workdir byte-stable
    ("build/pipeline/..."); an outside workdir/tree resolves against
    work/tree_root(). Anything else is a loud Fail, never an absolute
    host path in a JSON file.
    """
    roots = (REPO,) if work is None else (REPO, work, tree_root())
    for root in roots:
        try:
            return p.relative_to(root).as_posix()
        except ValueError:
            continue
    raise Fail("path outside repo/work/tree: %s" % p)


def find_recorded(work: Path, relpath: str,
                  digest: str | None = None,
                  roots: tuple[Path, ...] | None = None) -> Path | None:
    """Resolve a recorded host-independent path against explicit roots.

    Absolute entries are legacy misses (force one recompute, never honor
    host paths). Callers pin the roots: work outputs resolve against
    (work, REPO), tree files against (tree_root(),) — a same-named file
    under a wrong root can never fake a cache hit.
    """
    if Path(relpath).is_absolute():
        return None
    for root in (tree_root(), work, REPO) if roots is None else roots:
        c = root / relpath
        if c.is_file() and (digest is None or sha256_file(c) == digest):
            return c
    return None


def tree_root() -> Path:
    """Install/diff root. Env override exists only for tests/CI (default repo)."""
    return Path(os.environ["FENTANYL_PIPELINE_TREE"]) if os.environ.get(
        "FENTANYL_PIPELINE_TREE") else REPO


def codegen_exe() -> Path | None:
    override = os.environ.get("CODEGEN_RS_EXE")
    if override and Path(override).is_file():
        return Path(override)
    suf = ".exe" if sys.platform == "win32" else ""
    for cand in (REPO / "tools/codegen-rs/target/debug/codegen-rs",
                 REPO / "tools/codegen-rs/target/release/codegen-rs"):
        exe = cand.with_suffix(suf) if suf else cand
        if exe.is_file():
            return exe
    return None


def fenv_schema_exe() -> Path | None:
    override = os.environ.get("FENV_SCHEMA_EXE")
    if override and Path(override).is_file():
        return Path(override)
    suf = ".exe" if sys.platform == "win32" else ""
    cand = REPO / "source2-dump/fenv-schema/build/bin/Release/fenv-schema"
    exe = cand.with_suffix(suf) if suf else cand
    return exe if exe.is_file() else None


def cue_bin() -> str | None:
    override = os.environ.get("FENTANYL_CUE_EXE")
    if override and Path(override).is_file():
        return override
    return shutil.which("cue")


def _exe_argv(exe: str) -> list[str]:
    """Argv prefix for an oracle exe that may be a POSIX script.

    Self-test fakes are extensionless `#!` scripts; Windows CreateProcess
    cannot run those (WinError 193) and PATHEXT lookup skips them, so on
    win32 route scripts through the running interpreter. Native binaries
    (.exe/MZ/ELF) run directly on every platform; off Windows the direct
    shebang path is kept (Linux behavior unchanged).
    """
    p = Path(exe)
    if sys.platform == "win32" and p.is_file() \
            and p.suffix.lower() not in (".exe", ".com"):
        try:
            with open(p, "rb") as f:
                head = f.read(2)
        except OSError:
            head = b""
        if head == b"#!" or p.suffix.lower() == ".py":
            return [sys.executable, exe]
    return [exe]


_cue_version: str | None = None


def cue_version() -> str:
    """`cue version` output for the cache key (one probe per process)."""
    global _cue_version
    if _cue_version is None:
        cue = cue_bin()
        if cue is None:
            _cue_version = "absent"
        else:
            try:
                r = subprocess.run(_exe_argv(cue) + ["version"], cwd=REPO,
                                   capture_output=True, text=True, timeout=60)
                _cue_version = (r.stdout.strip() or r.stderr.strip()
                                or "unknown") if r.returncode == 0 else "error"
            except (OSError, subprocess.TimeoutExpired):
                _cue_version = "error"
    return _cue_version


def cue_snapshot_hash() -> str:
    """Mirrors Get-CodegenIrHash: sha256 over tools/codegen-cue/**/*.cue,
    CR bytes stripped, sorted; first 16 hex chars."""
    h = hashlib.sha256()
    files = sorted((REPO / "tools/codegen-cue").rglob("*.cue"), key=str)
    if not files:
        return "absent"
    for f in files:
        h.update(f.read_bytes().replace(b"\r", b""))
    return h.hexdigest()[:16]


def banner_ir_hash() -> str:
    return cue_snapshot_hash()


def banner_dota_build() -> str:
    pin = REPO / "source2-dump/EXPECTED_REVISION"
    if not pin.is_file():
        raise Fail("no source2-dump/EXPECTED_REVISION (Dota build pin missing)")
    build = pin.read_text(encoding="utf-8").strip()
    if not build:
        raise Fail("source2-dump/EXPECTED_REVISION is empty")
    return build


def banner_args() -> list[str]:
    return ["--ir-hash", banner_ir_hash(), "--dota-build", banner_dota_build()]


def bin_dir() -> str:
    """Documented FENTANYL_DOTA2_BIN_DIR first, legacy FENTANYL_BIN_DIR alias."""
    return os.environ.get("FENTANYL_DOTA2_BIN_DIR") or os.environ.get(
        "FENTANYL_BIN_DIR", "")


def vpk_dir() -> str:
    return os.environ.get("FENTANYL_VPK_DIR", "")


_dir_cache: dict[str, str] = {}


def dir_manifest(path: str) -> str:
    """Oracle fingerprint: sorted relpath:sha256(content), no mtime.

    Memoized per run_pipeline call (cleared there): no stage writes to
    these oracle dirs mid-run, so one pass per dir per run instead of
    one per stage using it (kv-load/emit/verify share the VPK dir).
    """
    if path in _dir_cache:
        return _dir_cache[path]
    d = Path(path)
    if not path or not d.is_dir():
        return "absent"
    try:
        entries = sorted("%s:%s" % (p.relative_to(d).as_posix(),
                                    sha256_file(p))
                         for p in d.rglob("*") if p.is_file())
    except OSError:
        return "error"
    digest = hashlib.sha256("\n".join(entries).encode()).hexdigest()[:16]
    _dir_cache[path] = digest
    return digest


def codegen_fingerprint() -> str:
    """Built exe bytes, else hash of codegen-rs sources (cache key input)."""
    exe = codegen_exe()
    if exe is not None:
        return "exe:" + sha256_file(exe)[:16]
    src = sorted((REPO / "tools/codegen-rs/src").glob("*.rs"), key=str)
    if not src:
        return "absent"
    h = hashlib.sha256()
    for f in src:
        h.update(str(f.name).encode())
        h.update(sha256_file(f).encode())
    return "src:" + h.hexdigest()[:16]


def fenv_fingerprint() -> str:
    exe = fenv_schema_exe()
    return ("exe:" + sha256_file(exe)[:16]) if exe is not None else "absent"


def prov_hash(p: Path) -> str:
    """Provenance hash of an optional upstream file ('absent' when missing)."""
    return sha256_file(p)[:16] if p.is_file() else "absent"


def stage_inputs(slug: str, work: Path) -> list[Path]:
    """Required workdir/repo files of a stage (missing -> loud Skip)."""
    pin = REPO / "source2-dump/EXPECTED_REVISION"
    tree = tree_root()
    if slug == "offline-dump":
        return [pin]
    if slug == "online-dump":
        return [pin]
    if slug == "reconcile":
        return [work / "01-offline-dump/fenv-ir.json",
                work / "02-online-dump/fenv-ir.json"]
    if slug == "kv-load":
        return [pin]
    if slug == "normalize":
        return [pin]
    if slug == "enrich":
        return [work / "05-normalized/model.json", pin]
    if slug == "api-model":
        return [work / "06-enriched/enriched.json", pin]
    if slug == "emit":
        # schema_enums is an external emitter input (emit never rewrites
        # it, so no feedback loop). protobuf_fields IS rewritten by the
        # live protobuf family, so it must not be a key file: it is
        # tracked via the seeds snapshot in emit.json instead (round 2).
        return [work / "07-api-model/api.json", pin,
                tree / "sdk/include/dota/generated/schema_enums_server.gen.hpp",
                tree / "sdk/include/dota/generated/domain_ids.gen.hpp"]
    if slug == "verify":
        return [work / "07-api-model/api.json",
                work / "08-emit/emit.json", pin,
                tree / "sdk/include/dota/generated/domain_ids.gen.hpp"]
    if slug == "plugins":
        return [work / "08-emit/emit.json"]
    if slug == "live-check":
        return [work / "03-ir/fenv-ir.json"]
    raise Fail("unknown stage: %s" % slug)


def stage_extras(slug: str, work: Path) -> list[str]:
    """Non-file key inputs: toolchain + oracle fingerprints (never absolute)."""
    cue = ["cue_snapshot=" + cue_snapshot_hash(), "cue_version=" + cue_version()]
    if slug in ("offline-dump", "online-dump"):
        return ["bindir=" + dir_manifest(bin_dir()),
                "fenv=" + fenv_fingerprint()]
    if slug == "kv-load":
        return ["vpk=" + dir_manifest(vpk_dir()),
                "exe=" + codegen_fingerprint()]
    if slug in ("normalize", "enrich", "api-model"):
        extra = list(cue)
        if slug == "normalize":
            extra += ["ir=" + prov_hash(work / "03-ir/fenv-ir.json"),
                      "kv=" + prov_hash(work / "04-kv/kv-model.json")]
        if slug == "enrich":
            # SAM-169/D-26 member sidecar: a new dump or a new manual
            # fix must recompute enrich (never serve a stale members.json).
            extra += ["members=" + prov_hash(work / "03-ir/fenv-ir.json"),
                      "overrides=" + dir_manifest(
                          str(REPO / "tools/codegen-cue/ir-overrides"))]
        return extra
    if slug in ("emit", "verify"):
        # Both stages shell out with oracle paths (real_emit reads
        # FENTANYL_DUMP_DIR + wrapper zip, both read FENTANYL_VPK_DIR),
        # so the key pins their content, not just api.json (round 2).
        extra = cue + ["exe=" + codegen_fingerprint(),
                       "banner=" + banner_ir_hash() + "/" + banner_dota_build(),
                       "vpk=" + dir_manifest(vpk_dir()),
                       "wrapper=" + prov_hash(
                           tree_root() / "third_party/wrapper-master.zip")]
        if slug == "emit":
            dump = os.environ.get("FENTANYL_DUMP_DIR", "")
            extra.append("dump=" + dir_manifest(dump))
        else:
            # Verify never writes the tree, so the current tree bytes
            # are loop-free key material (fail-closed tree check).
            extra.append("tree=" + tree_state_digest(work))
        return extra
    return []


def tree_state_digest(work: Path) -> str:
    """Hash of the current tree bytes for manifest-listed files ('none'
    on a fresh workdir; a deleted file is named, so deletion shifts the
    key and the next verify fails closed on the missing header)."""
    entries = manifest_tree_entries(work)
    if not entries:
        return "none"
    h = hashlib.sha256()
    tree = tree_root()
    for relpath, _ in sorted(entries):
        p = find_recorded(work, relpath, roots=(tree,))
        h.update(relpath.encode())
        h.update(b"\x00missing" if p is None else sha256_file(p).encode())
    return h.hexdigest()[:16]


def stage_outputs(slug: str, work: Path) -> list[Path]:
    return {
        "offline-dump": [work / "01-offline-dump/fenv-ir.json"],
        "online-dump": [work / "02-online-dump/fenv-ir.json"],
        "reconcile": [work / "03-ir/fenv-ir.json",
                      work / "03-ir/reconcile.json"],
        "kv-load": [work / "04-kv/kv-model.json",
                    work / "04-kv/resource_names.json"],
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
            raise Skip("missing input %s" % rel(p, work))
        h.update(rel(p, work).encode())
        h.update(sha256_file(p).encode())
    for tag in sorted(stage_extras(slug, work)):
        h.update(tag.encode())
    return h.hexdigest()[:16]


def cache_path(work: Path, slug: str) -> Path:
    return work / ".cache" / (slug + ".json")


def output_hashes(slug: str, work: Path) -> dict[str, str]:
    return {rel(p, work): sha256_file(p) for p in stage_outputs(slug, work)}


def emit_manifest(work: Path) -> dict | None:
    """Previous emit manifest (None on a fresh workdir)."""
    try:
        m = read_json(work / "08-emit/emit.json")
    except (ValueError, OSError):
        return None
    return m if isinstance(m, dict) else None


# Tree dir holding the emitter seed headers.
GEN_DIR = "sdk/include/dota/generated"


def manifest_tree_entries(work: Path) -> list[tuple[str, str]]:
    """(relpath, sha256) the tree must still hold: emit manifest files
    plus the emitter seed snapshot. Empty on a fresh workdir."""
    m = emit_manifest(work)
    if m is None:
        return []
    out = [(e["path"], e["sha256"]) for e in m.get("files", [])
           if isinstance(e, dict) and "path" in e and "sha256" in e]
    seeds = m.get("seeds", {})
    if isinstance(seeds, dict):
        out += [(GEN_DIR + "/" + n, h) for n, h in seeds.items()
                if isinstance(n, str) and isinstance(h, str)]
    return out


def is_cached(slug: str, work: Path, digest: str | None = None) -> bool:
    c = cache_path(work, slug)
    if not c.is_file():
        return False
    try:
        rec = read_json(c)
    except ValueError:
        return False
    if digest is None:
        try:
            digest = input_hash(slug, work)
        except Skip:
            return False
    want = digest
    if rec.get("version") != STAGE_VERSIONS[slug]:
        return False
    if rec.get("input_hash") != want:
        return False
    saved = rec.get("outputs") or {}
    # Content check: an externally edited output invalidates the cache.
    # Work outputs resolve against (work, REPO) only: a same-named tree
    # file must never mask a missing/tampered workdir output.
    for relpath, digest in saved.items():
        if find_recorded(work, relpath, digest, roots=(work, REPO)) is None:
            return False
    if not all(find_recorded(work, o, roots=(work, REPO)) is not None
               for o in saved):
        return False
    if slug in ("emit", "verify"):
        # Fail-closed: the tree must still hold what emit installed.
        # Emit's own outputs cannot join its key (feedback loop: the
        # live protobuf family rewrites its seed), so the tree state
        # is pinned here instead; verify pins it in its key too. Tree
        # entries resolve against the tree only: a repo copy must never
        # mask a tree tamper when the tree is overridden.
        tree = tree_root()
        for relpath, digest in manifest_tree_entries(work):
            if find_recorded(work, relpath, digest, roots=(tree,)) is None:
                return False
    return True


def mark_cached(slug: str, work: Path, digest: str) -> dict:
    rec = {"stage": slug, "version": STAGE_VERSIONS[slug],
           "input_hash": digest, "status": "cached",
           "outputs": sorted(output_hashes(slug, work))}
    dump_json(work / (slug + ".stage.json"), rec)
    return rec


def mark_done(slug: str, work: Path, digest: str,
              status: str, note: str = "") -> dict:
    if status == "ok":
        dump_json(cache_path(work, slug),
                  {"version": STAGE_VERSIONS[slug], "input_hash": digest,
                   "outputs": output_hashes(slug, work)})
    # A skipped stage wrote no files: listing them would make stage.json
    # claim outputs that do not exist.
    outs = [] if status == "skipped" else sorted(
        rel(p, work) for p in stage_outputs(slug, work))
    rec = {"stage": slug, "version": STAGE_VERSIONS[slug],
           "input_hash": digest, "status": status, "outputs": outs}
    if note:
        rec["note"] = note
    dump_json(work / (slug + ".stage.json"), rec)
    return rec


# --- real stage bodies (mirror tools/codegen-gen.ps1 / just recipes) ---

def run_cmd(argv: list[str]) -> None:
    argv = _exe_argv(argv[0]) + list(argv[1:])
    r = subprocess.run(argv, cwd=REPO, capture_output=True, text=True)
    if r.returncode != 0:
        raise Fail("cmd failed: %s\n%s" % (" ".join(argv), r.stderr[-2000:]))


def cue_export(expr: str, out: Path) -> None:
    cue = cue_bin()
    if cue is None:
        raise Fail("no cue (go install cuelang.org/go/cmd/cue@latest)")
    out.parent.mkdir(parents=True, exist_ok=True)
    run_cmd([cue, "export", "./tools/codegen-cue", "-e", expr,
             "--out", "json", "-f", "-o", str(out)])


def provenance(work: Path) -> dict:
    return {"ir": prov_hash(work / "03-ir/fenv-ir.json"),
            "kv": prov_hash(work / "04-kv/kv-model.json"),
            "cue": cue_snapshot_hash(),
            "build": banner_dota_build()}


def real_run(slug: str, work: Path) -> str:
    if slug == "offline-dump":
        exe = fenv_schema_exe()
        bindir = bin_dir()
        if exe is None:
            raise Skip("no fenv-schema exe (MSVC build, Windows + game)")
        if not bindir or not Path(bindir).is_dir():
            raise Skip("no game bin dir "
                       "(FENTANYL_DOTA2_BIN_DIR or FENTANYL_BIN_DIR)")
        out = stage_outputs(slug, work)[0]
        out.parent.mkdir(parents=True, exist_ok=True)
        run_cmd([str(exe), "scan", "--bin-dir", bindir, "--out", str(out)])
        return "ok"
    if slug == "online-dump":
        exe = fenv_schema_exe()
        if exe is None:
            raise Skip("no fenv-schema exe (Windows + live game)")
        out = stage_outputs(slug, work)[0]
        out.parent.mkdir(parents=True, exist_ok=True)
        run_cmd([str(exe), "dump", "--out", str(out)])
        return "ok"
    if slug == "reconcile":
        # SAM-168 (plan_v3 §D-01, link 3): the offline PE probe never
        # carries schema rows (its live collections stay empty by
        # construction, asserted by `fenv-schema self-test`), so an offline
        # schema hash never exists to compare. The reachable cross-checks
        # are: the online dump really holds a schema, both dumps name the
        # same scanned build, and the hashes agree whenever the offline
        # side carries one (a future offline schema reader). The canonical
        # link-3 IR is the ONLINE document: the offline one is schema-empty
        # by construction, so publishing it would drop every class/field.
        a = read_json(work / "01-offline-dump/fenv-ir.json")
        b = read_json(work / "02-online-dump/fenv-ir.json")
        ha = (a.get("meta") or {}).get("schema_hash") or ""
        hb = (b.get("meta") or {}).get("schema_hash") or ""
        if not hb:
            raise Fail("reconcile: online schema_hash missing: "
                       "the online dump carries no schema (D-01)")
        if ha and ha != hb:
            raise Fail("IR mismatch: offline %s != online %s" % (ha, hb))
        ba = (a.get("meta") or {}).get("build_id") or ""
        bb = (b.get("meta") or {}).get("build_id") or ""
        if not ba or not bb:
            raise Fail("reconcile: build_id missing (offline=%r online=%r): "
                       "a dump is broken or stale (D-15)" % (ba, bb))
        if ba != bb:
            raise Fail("IR build mismatch: offline %s != online %s" % (ba, bb))
        dump_json(work / "03-ir/fenv-ir.json", b)
        dump_json(work / "03-ir/reconcile.json",
                  {"offline_hash": ha, "online_hash": hb,
                   "offline_build": ba, "online_build": bb,
                   "verdict": "match"})
        return "ok"
    if slug == "kv-load":
        vpk = vpk_dir()
        if not vpk or not Path(vpk).is_dir():
            raise Skip("no FENTANYL_VPK_DIR (game files)")
        if not (Path(vpk) / "pak01_dir.vpk").is_file():
            raise Skip("no pak01_dir.vpk in FENTANYL_VPK_DIR (game files)")
        exe = codegen_exe()
        if exe is None:
            raise Fail("need built codegen-rs for vpk-kv "
                       "(just codegen-rs-build)")
        files: dict[str, str] = {}
        missing: list[str] = []
        tmp = work / "04-kv/_vpk"
        tmp.mkdir(parents=True, exist_ok=True)
        for vp in KV_PATHS:
            dest = tmp / Path(vp).name
            r = subprocess.run(_exe_argv(str(exe)) + ["--emit", "vpk-kv",
                                "--vpk-dir", vpk, "--vpk-path", vp,
                                "--out", str(dest)],
                               cwd=REPO, capture_output=True, text=True)
            if r.returncode != 0 or not dest.is_file():
                missing.append(vp)
            else:
                files[vp] = dest.read_text(encoding="utf-8", errors="replace")
        # SAM-168 (plan_v3 §D-02): resource identities the plugins used
        # to spell as string literals, harvested from the same KV the
        # engine reads. Hash-exempt observations, like the dumper-side
        # `resource_names`: they never feed `schema_hash`.
        res_rows, res_stats = extract_resource_names(files)
        res_stats["missing"] = sorted(missing)
        dump_json(work / "04-kv/kv-model.json",
                  {"build": banner_dota_build(),
                   "vpk_manifest": dir_manifest(vpk),
                   "files": files, "missing": sorted(missing)})
        dump_json(work / "04-kv/resource_names.json",
                  {"rows": res_rows, "stats": res_stats})
        return "ok"
    if slug == "normalize":
        if cue_bin() is None:
            raise Fail("no cue (go install cuelang.org/go/cmd/cue@latest)")
        run_cmd([cue_bin(), "vet", "./tools/codegen-cue"])
        model = work / "05-normalized/model.json"
        cue_export("gameIR", work / "_cue/gameIR.json")
        game = read_json(work / "_cue/gameIR.json")
        if not isinstance(game, dict) or "tables" not in game:
            raise Fail("normalize: gameIR export has no tables")
        dump_json(model, {"gameIR": game, "provenance": provenance(work)})
        return "ok"
    if slug == "enrich":
        if cue_bin() is None:
            raise Fail("no cue (go install cuelang.org/go/cmd/cue@latest)")
        model = read_json(work / "05-normalized/model.json")
        game = model.get("gameIR") or {}
        if "tables" not in game:
            raise Fail("enrich: normalized model has no gameIR.tables")
        for key, expr in ENRICH_EXPORTS.items():
            cue_export(expr, work / ("_cue/%s.json" % expr))
        dump_json(work / "06-enriched/enriched.json",
                  {"tables": game["tables"],
                   "kind_tables": read_json(work / "_cue/specialKindTables.json"),
                   "special_keys": read_json(work / "_cue/canonicalSpecialKeys.json"),
                   "provenance": provenance(work)})
        # SAM-169/D-26: member sidecar on the enrich link. The raw dump
        # becomes member IR (tools/ir/ir.py from-fenv) and manual
        # ir-overrides/*.json apply here, never in generated code. No
        # dump on this machine (hermetic slice) means no member sidecar.
        fenv = work / "03-ir/fenv-ir.json"
        if fenv.is_file():
            members = work / "06-enriched/members.json"
            run_cmd([sys.executable, str(REPO / "tools/ir/ir.py"),
                     "from-fenv", str(fenv), "--out", str(members)])
            ovdir = REPO / "tools/codegen-cue/ir-overrides"
            if any(ovdir.glob("*.json")):
                report = work / "06-enriched/overrides-report.json"
                run_cmd([sys.executable, str(REPO / "tools/ir/ir.py"),
                         "apply-overrides", str(members),
                         "--overrides-dir", str(ovdir),
                         "--out", str(members), "--report", str(report)])
                rep = read_json(report)
                print("enrich: overrides %d applied, %d unused"
                      % (len(rep.get("applied", [])),
                         len(rep.get("unused", []))))
                for u in rep.get("unused", []):
                    print("enrich: unused override %s::%s (%s: %s)"
                          % (u.get("class"), u.get("field"),
                             u.get("file"), u.get("reason")))
        return "ok"
    if slug == "api-model":
        if cue_bin() is None:
            raise Fail("no cue (go install cuelang.org/go/cmd/cue@latest)")
        enr = read_json(work / "06-enriched/enriched.json")
        for key in ("tables", "kind_tables", "special_keys"):
            if key not in enr:
                raise Fail("api-model: enriched model has no %s" % key)
        api: dict = {"version": 1, "tables": enr["tables"],
                     "kind_tables": enr["kind_tables"],
                     "special_keys": enr["special_keys"]}
        for key, expr in APIMODEL_EXPORTS.items():
            cue_export(expr, work / ("_cue/%s.json" % expr))
            api[key] = read_json(work / ("_cue/%s.json" % expr))
        api["provenance"] = provenance(work)
        dump_json(work / "07-api-model/api.json", api)
        return "ok"
    if slug == "emit":
        return real_emit(work)
    if slug == "verify":
        return real_verify(work)
    if slug == "plugins":
        raise Skip("plugin build+tests run in the CI Windows job (just verify)")
    if slug == "live-check":
        raise Skip("needs a live match/demo for codegen-rs "
                   "--emit ir-layout (owner-check)")
    raise Fail("unknown stage: %s" % slug)


def real_emit(work: Path) -> str:
    """Hermetic emitters as in Invoke-CodegenHermeticGen + natvis; live ones
    only with oracles (like Invoke-CodegenLiveGen). Installs into the tree
    like `just gen`, so `just gen-check` is empty afterwards."""
    if cue_bin() is None:
        raise Fail("need cue + built codegen-rs (just codegen-rs-build)")
    exe = codegen_exe()
    if exe is None:
        raise Fail("need built codegen-rs (just codegen-rs-build)")
    api = read_json(work / "07-api-model/api.json")
    need = set(APIMODEL_EXPORTS) | {"tables"}
    missing = sorted(need - set(api))
    if missing:
        raise Fail("emit: api.json lacks %s" % ", ".join(missing))
    tree = tree_root()
    gen_tree = tree / "sdk/include/dota/generated"
    dest = work / "08-emit/generated"
    dest.mkdir(parents=True, exist_ok=True)
    # Fresh dest every run: `new` below must mean "everything emit owns",
    # not "changed since the last run's leftovers" — otherwise the
    # manifest shrinks to the last delta and the tree check goes blind.
    for stale in dest.glob("*.gen.hpp"):
        stale.unlink()
    for seed in ("schema_enums_server.gen.hpp", "protobuf_fields.gen.hpp"):
        if not (gen_tree / seed).is_file():
            raise Fail("emit: missing tree seed %s" % seed)
        shutil.copyfile(gen_tree / seed, dest / seed)
    # Seeds are emitter inputs (like gen-check's temp copies); a live family
    # may still regenerate one (protobuf), so track hashes, not just names.
    before = {p.name: sha256_file(p) for p in dest.glob("*.gen.hpp")}
    inp = work / "08-emit/inputs"
    inp.mkdir(parents=True, exist_ok=True)

    def section(key: str, expr: str) -> str:
        p = inp / (expr + ".json")
        dump_json(p, api[key])
        return str(p)

    banner = banner_args()
    calls = [
        ["--ir", section("routing", "routing"),
         "--out", str(dest / "entity_scan_families.gen.hpp")],
        ["--emit", "script-config", "--ir", section("manifests", "manifests"),
         "--script", "easy", "--out", str(dest / "easy_config.gen.hpp")],
        ["--emit", "convars", "--convars", section("convars", "convars"),
         "--out", str(dest / "convars.gen.hpp")],
        ["--emit", "concommands", "--concommands",
         section("concommands", "concommands"),
         "--out", str(dest / "concommands.gen.hpp")],
        ["--emit", "orders", "--out-dir", str(dest),
         "--orders", section("orders", "orders"),
         "--schema-enums", str(dest / "schema_enums_server.gen.hpp")],
        ["--emit", "schema-views",
         "--schema-views", section("schema_views", "schema_views"),
         "--class-tables", section("class_tables", "class_tables"),
         "--out", str(dest / "schema_views.gen.hpp")],
        ["--emit", "gc-messages",
         "--gc-messages", section("gc_messages", "gc_messages"),
         "--protobuf-fields", str(dest / "protobuf_fields.gen.hpp"),
         "--schema-enums", str(dest / "schema_enums_server.gen.hpp"),
         "--out", str(dest / "protobuf_messages.gen.hpp")],
    ]
    for args in calls:
        run_cmd([str(exe)] + banner + args + ["--strict"])
    natvis = work / "08-emit/fentanyl.natvis"
    run_cmd([str(exe)] + banner +
            ["--emit", "natvis", "--domain-ids",
             str(gen_tree / "domain_ids.gen.hpp"),
             "--out", str(natvis), "--strict"])

    skipped_live: list[str] = []
    vpk = vpk_dir()
    if vpk and (Path(vpk) / "pak01_dir.vpk").is_file():
        live_inp = {"special_keys": "specialKeys",
                    "kind_tables": "specialKindTables"}
        for key, name in live_inp.items():
            dump_json(inp / (name + ".json"), api[key])
        wrapper = tree / "third_party/wrapper-master.zip"
        extra = ["--wrapper-zip", str(wrapper)] if wrapper.is_file() else []
        run_cmd([str(exe)] + banner +
                ["--emit", "special-kinds",
                 "--canonical", str(inp / "specialKeys.json"),
                 "--canonical-kinds", str(inp / "specialKindTables.json"),
                 "--vpk-dir", vpk] + extra +
                ["--out", str(dest / "special_kinds.gen.hpp"), "--strict"])
        run_cmd([str(exe)] + banner +
                ["--emit", "ability-specials", "--vpk-dir", vpk,
                 "--out", str(dest / "ability_specials.gen.hpp"), "--strict"])
    else:
        skipped_live += ["special-kinds",
                         "ability-specials (no FENTANYL_VPK_DIR oracle)"]
    dump = os.environ.get("FENTANYL_DUMP_DIR", "")
    if dump and Path(dump).is_dir():
        run_cmd([str(exe)] + banner +
                ["--emit", "protobuf", "--dump-dir", dump,
                 "--out", str(dest / "protobuf_fields.gen.hpp"), "--strict"])
    else:
        skipped_live += ["protobuf (no FENTANYL_DUMP_DIR oracle)"]

    after = {p.name: sha256_file(p) for p in dest.glob("*.gen.hpp")}
    new = sorted(n for n, h in after.items() if before.get(n) != h)
    for name in new:
        shutil.copyfile(dest / name, gen_tree / name)
    shutil.copyfile(natvis, tree / "sdk/fentanyl.natvis")
    files = [{"path": rel(gen_tree / n, work),
              "sha256": sha256_file(dest / n)} for n in new]
    files.append({"path": rel(tree / "sdk/fentanyl.natvis", work),
                  "sha256": sha256_file(natvis)})
    files.sort(key=lambda e: e["path"])
    # Seed snapshot: emitter inputs from the tree. The live protobuf
    # family rewrites its seed, so seeds cannot join the cache key
    # (feedback loop); the snapshot pins them for the content check.
    seeds = {name: sha256_file(gen_tree / name)
             for name in ("schema_enums_server.gen.hpp",
                          "protobuf_fields.gen.hpp",
                          "domain_ids.gen.hpp")}
    dump_json(work / "08-emit/emit.json",
              {"files": files, "seeds": seeds,
               "ir_hash": banner_ir_hash(),
               "dota_build": banner_dota_build(),
               "skipped_live": skipped_live})
    return "ok"


def real_verify(work: Path) -> str:
    """Full codegen-report (same args as Invoke-CodegenReport) + fail-closed
    diff of the emit manifest against the tree."""
    exe = codegen_exe()
    if exe is None:
        raise Fail("need built codegen-rs for codegen-report")
    api = read_json(work / "07-api-model/api.json")
    manifest = read_json(work / "08-emit/emit.json")
    if not isinstance(manifest, dict) or not manifest.get("files"):
        raise Fail("verify: empty emit manifest (nothing to compare; "
                   "run emit first)")
    inp = work / "09-verify/inputs"
    inp.mkdir(parents=True, exist_ok=True)
    flags = {"special_keys": "--canonical",
             "kind_tables": "--canonical-kinds",
             "abilities": "--canonical-abilities",
             "heroes": "--canonical-heroes",
             "items": "--canonical-items",
             "buffs": "--canonical-buffs",
             "modifier_states": "--modifier-states",
             "ability_modifiers": "--ability-modifiers"}
    missing = sorted(set(flags) - set(api))
    if missing:
        raise Fail("verify: api.json lacks %s" % ", ".join(missing))
    args = [str(exe)] + banner_args() + ["--emit", "codegen-report"]
    for key, flag in sorted(flags.items()):
        p = inp / (key + ".json")
        dump_json(p, api[key])
        args += [flag, str(p)]
    tree = tree_root()
    args += ["--domain-ids",
             str(tree / "sdk/include/dota/generated/domain_ids.gen.hpp")]
    wrapper = tree / "third_party/wrapper-master.zip"
    if wrapper.is_file():
        args += ["--wrapper-zip", str(wrapper)]
    if vpk_dir() and Path(vpk_dir()).is_dir():
        args += ["--vpk-dir", vpk_dir()]
    report = work / "09-verify/codegen-report.md"
    run_cmd(args + ["--out", str(report)])
    tree_files = tree_root()
    mismatched = sorted(e["path"] for e in manifest.get("files", [])
                        if not (tree_files / e["path"]).is_file()
                        or sha256_file(tree_files / e["path"]) != e["sha256"])
    # Seed snapshot: emitter inputs from the tree (domain_ids and the
    # rest of seeds). A tampered seed with intact files must fail here,
    # otherwise --only verify would go green on a broken tree.
    seeds = manifest.get("seeds", {})
    seed_names = sorted(n for n in seeds
                        if isinstance(n, str) and isinstance(seeds[n], str)) \
        if isinstance(seeds, dict) else []
    for name in seed_names:
        p = tree_files / GEN_DIR / name
        if not p.is_file() or sha256_file(p) != seeds[name]:
            mismatched.append(GEN_DIR + "/" + name)
    mismatched.sort()
    dump_json(work / "09-verify/verify.json",
              {"report": rel(report, work),
               "report_hash": sha256_file(report),
               "ir_hash": banner_ir_hash(), "dota_build": banner_dota_build(),
               "compared": len(manifest.get("files", [])) + len(seed_names),
               "mismatched": mismatched})
    if mismatched:
        raise Fail("verify: tree differs from emit (%s); rerun emit and "
                   "commit" % ", ".join(mismatched))
    return "ok"


def run_pipeline(work: Path, stop_after: str | None = None,
                 from_: str | None = None,
                 only: str | None = None) -> list[dict]:
    if stop_after is not None and stop_after not in STAGES:
        raise Fail("unknown stage: %s" % stop_after)
    if from_ is not None and from_ not in STAGES:
        raise Fail("unknown stage: %s" % from_)
    if only is not None and only not in STAGES:
        raise Fail("unknown stage: %s" % only)
    if (stop_after is not None and from_ is not None
            and STAGES.index(stop_after) < STAGES.index(from_)):
        raise Fail("--stop-after %s is before --from %s: no stages selected"
                   % (stop_after, from_))
    # Oracle dir fingerprints are memoized for this run only: no stage
    # writes to those dirs mid-run, and the next run clears the cache.
    _dir_cache.clear()
    results = []
    for slug in STAGES:
        if only is not None and slug != only:
            continue
        if from_ is not None and STAGES.index(slug) < STAGES.index(from_):
            continue
        # Wall time is measured in memory only and printed by
        # print_timing; it is never written to files (determinism).
        t0 = time.perf_counter()
        try:
            digest = input_hash(slug, work)
        except Skip as e:
            # An upstream stage was skipped, so this stage's input is
            # missing: propagate the skip instead of failing.
            rec = mark_done(slug, work, "skipped", "skipped", str(e))
            results.append(rec)
            rec["elapsed_s"] = round(time.perf_counter() - t0, 3)
            if stop_after is not None and slug == stop_after:
                break
            continue
        if is_cached(slug, work, digest):
            rec = mark_cached(slug, work, digest)
            results.append(rec)
        else:
            try:
                status = real_run(slug, work)
            except Skip as e:
                rec = mark_done(slug, work, digest, "skipped", str(e))
                results.append(rec)
            except Fail:
                raise
            else:
                rec = mark_done(slug, work, digest, status)
                results.append(rec)
        rec["elapsed_s"] = round(time.perf_counter() - t0, 3)
        if stop_after is not None and slug == stop_after:
            break
    if not results:
        raise Fail("empty stage selection (--only is before --from: "
                   "no stages selected)")
    return results


def pipeline_exit(results: list[dict]) -> int:
    """0 = all ok/cached; 2 = some stage skipped (loud, NOT green)."""
    if any(r["status"] not in ("ok", "cached", "skipped") for r in results):
        return 1
    return 2 if any(r["status"] == "skipped" for r in results) else 0


def print_timing(results: list[dict]) -> None:
    """Per-stage time is measured in run_pipeline, printed here, and
    intentionally NOT stored in files (determinism)."""
    total = 0.0
    for r in results:
        el = float(r.get("elapsed_s", 0.0))
        total += el
        print("  %-13s %-8s  %s  %7.3fs" % (r["stage"], r["status"],
                                           r.get("input_hash"), el))
    print("pipeline: %d stages in %.3fs" % (len(results), total))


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


# --- self-test: real stage bodies against fake oracles (stdlib only) ---

FAKE_CUE = """\
import json, sys
args = sys.argv[1:]
if args[:1] == ["version"]:
    print("cue version v0.0-fake")
elif args[:1] == ["vet"]:
    sys.exit(0)
elif args[:1] == ["export"]:
    expr = args[args.index("-e") + 1]
    out = args[args.index("-o") + 1]
    if expr == "gameIR":
        obj = {"version": 2, "sources": {},
               "tables": {"abilities": {"a": 1}}}
    else:
        obj = {"_expr": expr, "rows": ["r1", "r2"]}
    with open(out, "w", encoding="utf-8") as f:
        json.dump(obj, f, ensure_ascii=False, sort_keys=True, indent=2)
        f.write("\\n")
else:
    sys.exit("fake cue: bad argv %r" % (args,))
"""

FAKE_CODEGEN = """\
import hashlib, os, sys
HEADER_EMITS = {"scan-families", "script-config", "convars", "concommands",
                "orders", "schema-views", "gc-messages", "special-kinds",
                "ability-specials", "protobuf", "natvis"}
args = sys.argv[1:]
vals, flags = {}, set()
i = 0
while i < len(args):
    a = args[i]
    if a.startswith("--") and i + 1 < len(args) and not args[i + 1].startswith("--"):
        vals[a] = args[i + 1]
        i += 2
    else:
        flags.add(a)
        i += 1
emit = vals.get("--emit", "scan-families")
if emit in HEADER_EMITS and ("--ir-hash" not in vals or "--dota-build" not in vals):
    sys.exit("fake codegen-rs: %s needs --ir-hash + --dota-build" % emit)
lines = ["fake-emit " + emit,
         "banner %s %s" % (vals.get("--ir-hash", "-"), vals.get("--dota-build", "-"))]
for flag in sorted(vals):
    if flag in ("--emit", "--out", "--out-dir", "--ir-hash", "--dota-build",
                "--script", "--strict", "--check", "--vpk-dir", "--vpk-path",
                "--dump-dir", "--wrapper-zip"):
        continue
    p = vals[flag]
    try:
        with open(p, "rb") as f:
            digest = hashlib.sha256(f.read()).hexdigest()[:16]
    except OSError:
        digest = "missing"
    lines.append("%s %s" % (flag, digest))
text = "\\n".join(lines) + "\\n"
if emit == "vpk-kv":
    text = "KV %s\\n" % vals.get("--vpk-path", "?")
if emit == "orders":
    outdir = vals.get("--out-dir", "")
    os.makedirs(outdir, exist_ok=True)
    for name in ("orders.gen.hpp", "orders_issue.gen.hpp"):
        with open(os.path.join(outdir, name), "w") as f:
            f.write(text)
    print("wrote %s/orders*.gen.hpp" % outdir)
elif emit == "codegen-report":
    with open(vals["--out"], "w") as f:
        f.write("# fake codegen-report\\n\\n" + text)
    print("fake codegen-report -> %s" % vals["--out"])
else:
    with open(vals["--out"], "w") as f:
        f.write(text)
    print("wrote %s" % vals["--out"])
"""

FAKE_FENV = """\
import json, os, sys
args = sys.argv[1:]
cmd = args[0]
out = args[args.index("--out") + 1]
h = "aa"
if cmd == "dump" and os.environ.get("FENV_FAKE_DIVERGE") == "1":
    h = "bb"
with open(out, "w", encoding="utf-8") as f:
    json.dump({"meta": {"build_id": "fake-1", "schema_hash": h,
                         "format_version": 1, "mode": "live"},
               "classes": [{"module": "server", "name": "C_DOTA_Hero",
                            "size": 8}],
               "fields": [{"module": "server", "class_name": "C_DOTA_Hero",
                           "name": "m_iHealth", "type": "int32",
                           "offset": 8, "size": 4, "metadata": []}]},
              f, sort_keys=True, indent=2)
    f.write("\\n")
"""

# Stage -> its JSON outputs (relative to workdir).
EXPECTED_OUTPUTS = {
    "offline-dump": ["01-offline-dump/fenv-ir.json"],
    "online-dump": ["02-online-dump/fenv-ir.json"],
    "reconcile": ["03-ir/fenv-ir.json", "03-ir/reconcile.json"],
    "kv-load": ["04-kv/kv-model.json", "04-kv/resource_names.json"],
    "normalize": ["05-normalized/model.json"],
    "enrich": ["06-enriched/enriched.json"],
    "api-model": ["07-api-model/api.json"],
    "emit": ["08-emit/emit.json"],
    "verify": ["09-verify/verify.json"],
    "plugins": ["10-plugins/plugins.json"],
    "live-check": ["11-live-check/live.json"],
}

# Output file -> keys the real stage body must always write.
REQUIRED_KEYS = {
    "01-offline-dump/fenv-ir.json": ["meta"],
    "02-online-dump/fenv-ir.json": ["meta"],
    "03-ir/fenv-ir.json": ["meta"],
    "03-ir/reconcile.json": ["offline_hash", "online_hash",
                             "offline_build", "online_build", "verdict"],
    "04-kv/kv-model.json": ["build", "vpk_manifest", "files"],
    "04-kv/resource_names.json": ["rows", "stats"],
    "05-normalized/model.json": ["gameIR", "provenance"],
    "06-enriched/enriched.json": ["tables", "kind_tables", "special_keys",
                                  "provenance"],
    "07-api-model/api.json": ["tables", "routing", "manifests", "convars",
                              "concommands", "orders", "schema_views",
                              "class_tables", "gc_messages", "abilities",
                              "heroes", "items", "buffs", "modifier_states",
                              "ability_modifiers", "provenance"],
    "08-emit/emit.json": ["files", "seeds", "ir_hash", "dota_build"],
    "09-verify/verify.json": ["report", "report_hash", "compared",
                              "mismatched"],
}

# self-test env keys this file owns (saved/restored, never leaked).
_TEST_ENV = ("PATH", "FENTANYL_DOTA2_BIN_DIR", "FENTANYL_BIN_DIR",
             "FENTANYL_VPK_DIR", "FENTANYL_DUMP_DIR", "FENTANYL_PIPELINE_TREE",
             "CODEGEN_RS_EXE", "FENV_SCHEMA_EXE", "FENV_FAKE_DIVERGE",
             "FENTANYL_CUE_EXE")


def self_test() -> int:
    failures: list[str] = []

    def check(cond: bool, what: str) -> None:
        print(("ok   " if cond else "FAIL ") + what)
        if not cond:
            failures.append(what)

    saved_env = {k: os.environ.get(k) for k in _TEST_ENV}
    saved_cue_version = _cue_version

    def valid_stage_json(work: Path, slug: str):
        try:
            r = read_json(work / (slug + ".stage.json"))
            good = (r["stage"] == slug and r["version"] == STAGE_VERSIONS[slug]
                    and r["input_hash"]
                    and r["status"] in ("ok", "cached", "skipped")
                    and isinstance(r["outputs"], list)
                    and "elapsed_s" not in r)
        except (ValueError, KeyError, OSError):
            return None
        return r if good else None

    def valid_outputs(work: Path, slug: str) -> bool:
        for name in EXPECTED_OUTPUTS[slug]:
            p = work / name
            try:
                obj = read_json(p)
            except (ValueError, OSError):
                return False
            for key in REQUIRED_KEYS.get(name, ()):
                if not isinstance(obj, dict) or key not in obj:
                    return False
        return True

    try:
        with tempfile.TemporaryDirectory() as td:
            t = Path(td)
            bindir = t / "bin"
            bindir.mkdir()
            (bindir / "server.dll").write_bytes(b"fake")
            fakebin = t / "fakebin"
            fakebin.mkdir()
            for name, src in (("cue", FAKE_CUE),
                              ("codegen-fake", FAKE_CODEGEN),
                              ("fenv-fake", FAKE_FENV)):
                p = fakebin / name
                p.write_text("#!/usr/bin/env python3\n" + src,
                             encoding="utf-8")
                p.chmod(0o755)
            vpk = t / "vpk"
            vpk.mkdir()
            (vpk / "pak01_dir.vpk").write_bytes(b"fake")
            tree = t / "tree"
            gen = tree / "sdk/include/dota/generated"
            gen.mkdir(parents=True)
            for seed in ("schema_enums_server.gen.hpp",
                         "protobuf_fields.gen.hpp", "domain_ids.gen.hpp"):
                (gen / seed).write_text("// fake seed\n", encoding="utf-8")
            (tree / "sdk").mkdir(parents=True, exist_ok=True)
            os.environ["PATH"] = str(fakebin) + os.pathsep + os.environ["PATH"]
            os.environ["FENTANYL_DOTA2_BIN_DIR"] = str(bindir)
            os.environ.pop("FENTANYL_BIN_DIR", None)
            os.environ["FENTANYL_VPK_DIR"] = str(vpk)
            os.environ.pop("FENTANYL_DUMP_DIR", None)
            os.environ["FENTANYL_PIPELINE_TREE"] = str(tree)
            os.environ["CODEGEN_RS_EXE"] = str(fakebin / "codegen-fake")
            os.environ["FENV_SCHEMA_EXE"] = str(fakebin / "fenv-fake")
            os.environ["FENTANYL_CUE_EXE"] = str(fakebin / "cue")
            os.environ.pop("FENV_FAKE_DIVERGE", None)

            def no_leak(work: Path, slug: str) -> bool:
                blob = (work / (slug + ".stage.json")).read_text(
                    encoding="utf-8")
                if slug in EXPECTED_OUTPUTS and (work / EXPECTED_OUTPUTS[slug][0]).is_file():
                    for name in EXPECTED_OUTPUTS[slug]:
                        blob += (work / name).read_text(
                            encoding="utf-8", errors="replace")
                # No masking: no absolute host path may reach any JSON,
                # even with the workdir and the tree outside the repo.
                return str(td) not in blob and "elapsed_s" not in blob

            # 1. full run with fake oracles: 9 ok + 2 loud skips.
            w = t / "w"
            res = run_pipeline(w)
            by = {r["stage"]: r["status"] for r in res}
            check([r["stage"] for r in res] == STAGES, "11 stages ran")
            check(all(by[s] == "ok" for s in STAGES[:9]),
                  "stages 1-9 ok with fake oracles")
            check(by["plugins"] == "skipped" and by["live-check"] == "skipped",
                  "game/CI stages skip loudly")
            check(all(valid_stage_json(w, s) for s in STAGES),
                  "every stage writes a valid *.stage.json")
            check(all(valid_outputs(w, s) for s in STAGES[:9]),
                  "ok stages write valid outputs with required keys")
            members = read_json(w / "06-enriched/members.json")
            check(members.get("ir_version") == "1.0.0"
                  and members["classes"][0]["name"] == "C_DOTA_Hero"
                  and members["classes"][0]["fields"][0]["name"]
                  == "m_iHealth",
                  "enrich writes the member IR sidecar from the dump")
            check(all(no_leak(w, s) for s in STAGES),
                  "no absolute paths / elapsed_s in outputs")
            emit = read_json(w / "08-emit/emit.json")
            check(all(set(e) == {"path", "sha256"} for e in emit["files"]),
                  "emit.json files are [{path, sha256}]")
            check(any("protobuf" in s for s in emit.get("skipped_live", []))
                  and not any("special-kinds" in s
                              for s in emit.get("skipped_live", [])),
                  "emit runs VPK live families, skips dump-only ones")
            check((t / "tree/sdk/fentanyl.natvis").is_file()
                  and len(list((t / "tree/sdk/include/dota/generated").glob(
                      "*.gen.hpp"))) >= 10,
                  "emit installs headers + natvis into the tree")
            verify = read_json(w / "09-verify/verify.json")
            check(verify["mismatched"] == [] and verify["compared"] > 0,
                  "verify diffs the emit manifest against the tree")
            check(pipeline_exit(res) == 2, "exit 2 when stages skipped")

            # 2. rerun without changes: everything cached, stage.json stable.
            check(all(isinstance(r.get("elapsed_s"), float)
                      and r["elapsed_s"] >= 0.0 for r in res),
                  "stage times measured in memory (stdout only)")
            check(read_json(w / "emit.stage.json")["outputs"]
                  == ["08-emit/emit.json"],
                  "stage.json outputs are work-relative, never absolute")
            res2 = run_pipeline(w)
            by2 = {r["stage"]: r["status"] for r in res2}
            check(all(by2[s] == "cached" for s in STAGES[:9]),
                  "rerun is all cached")
            before = {s: (w / (s + ".stage.json")).read_bytes()
                      for s in STAGES}
            run_pipeline(w)
            check(all((w / (s + ".stage.json")).read_bytes() == before[s]
                      for s in STAGES), "stage.json byte-stable on rerun")

            # 3a. externally edited output invalidates the cache (content check).
            ir3 = read_json(w / "03-ir/fenv-ir.json")
            ir3["classes"] = ir3.get("classes", []) + [{"name": "C_DOTA_Unit"}]
            dump_json(w / "03-ir/fenv-ir.json", ir3)
            res3 = run_pipeline(w)
            by3 = {r["stage"]: r["status"] for r in res3}
            check(by3["reconcile"] == "ok",
                  "tampered output recomputes (not cached)")
            check(read_json(w / "03-ir/fenv-ir.json")["classes"]
                  == [{"module": "server", "name": "C_DOTA_Hero", "size": 8}],
                  "recompute restores the true output")

            # 3b. input change of one stage recomputes it + dependents only.
            (vpk / "extra.dll").write_bytes(b"fake")
            res4 = run_pipeline(w)
            by4 = {r["stage"]: r["status"] for r in res4}
            check(all(by4[s] == "cached" for s in STAGES[:3]),
                  "stages 1-3 stay cached after kv input change")
            check(all(by4[s] == "ok" for s in STAGES[3:9]),
                  "stages 4-9 recompute after kv input change")
            (vpk / "extra.dll").unlink()
            run_pipeline(w)  # settle: 3b's kv change is reverted

            # 3c. externally edited TREE header recomputes only emit
            # (fail-closed manifest check); the recompute restores the
            # true header, so verify stays cached with a true claim.
            (tree / "sdk/include/dota/generated/convars.gen.hpp").write_text(
                "// tampered\n", encoding="utf-8")
            res5 = run_pipeline(w)
            by5 = {r["stage"]: r["status"] for r in res5}
            check(all(by5[s] == "cached" for s in STAGES[:7]),
                  "only emit notices the tree tamper")
            check(by5["emit"] == "ok",
                  "tampered tree header recomputes emit (not cached)")
            check((tree / "sdk/include/dota/generated/convars.gen.hpp").read_text(
                encoding="utf-8").startswith("fake-emit"),
                "recompute restores the tree header")
            check(read_json(w / "09-verify/verify.json")["mismatched"] == [],
                  "verify claim holds after the restore")

            # 4. --stop-after: every stage is a valid stop point, one workdir.
            wi = t / "wi"
            for i, slug in enumerate(STAGES):
                ri = run_pipeline(wi, stop_after=slug)
                check([r["stage"] for r in ri] == STAGES[:i + 1],
                      "stop-after=%s stops at the stage" % slug)
                for r in ri:
                    ok = valid_stage_json(wi, r["stage"]) is not None
                    if r["status"] == "ok":
                        ok = ok and valid_outputs(wi, r["stage"])
                    check(ok, "stop-after=%s: %s has valid JSON"
                          % (slug, r["stage"]))

            # 5. --from / --only.
            rf = run_pipeline(wi, from_="enrich")
            check([r["stage"] for r in rf] == STAGES[STAGES.index("enrich"):],
                  "--from reruns the tail")
            ro = run_pipeline(wi, only="emit")
            check([r["stage"] for r in ro] == ["emit"]
                  and ro[0]["status"] in ("ok", "cached")
                  and valid_outputs(wi, "emit"), "--only emit has valid JSON")
            wo = t / "wo"
            ro2 = run_pipeline(wo, only="emit")
            check([r["stage"] for r in ro2] == ["emit"]
                  and ro2[0]["status"] == "skipped",
                  "--only emit on empty workdir skips loudly")
            try:
                run_pipeline(t / "wempty", only="offline-dump",
                             from_="emit")
                empty_failed = False
            except Fail:
                empty_failed = True
            check(empty_failed, "--only before --from is a loud error")
            try:
                run_pipeline(wi, from_="emit", stop_after="normalize")
                order_failed = False
            except Fail:
                order_failed = True
            check(order_failed, "--stop-after before --from is a loud error")

            # 6. reconcile holes: each broken pair fails the run, and a
            # healthy pair (online hash present, both builds present and
            # equal; the offline probe legitimately lacks a schema hash)
            # writes the verdict with both pairs.
            wm_ok = t / "wm-ok"
            (wm_ok / "01-offline-dump").mkdir(parents=True)
            (wm_ok / "02-online-dump").mkdir(parents=True)
            dump_json(wm_ok / "01-offline-dump/fenv-ir.json",
                      {"meta": {"build_id": "b1"}, "classes": []})
            # The online side carries the schema; the offline probe is
            # schema-empty by construction. The canonical link-3 IR must
            # be this document, not the empty offline one.
            online = {"meta": {"build_id": "b1", "schema_hash": "aa",
                               "format_version": 1, "mode": "live"},
                      "classes": [{"module": "server", "name": "C_DOTA_Hero",
                                   "size": 8}],
                      "fields": [{"module": "server",
                                  "class_name": "C_DOTA_Hero",
                                  "name": "m_iHealth", "type": "int32",
                                  "offset": 8, "size": 4}]}
            dump_json(wm_ok / "02-online-dump/fenv-ir.json", online)
            check(run_pipeline(wm_ok, from_="reconcile")[0]["status"] == "ok",
                  "reconcile healthy pair (no offline hash) is ok")
            check(read_json(wm_ok / "03-ir/fenv-ir.json") == online,
                  "canonical IR is the online dump (keeps classes/fields)")
            rec = read_json(wm_ok / "03-ir/reconcile.json")
            check(rec["verdict"] == "match"
                  and rec["offline_build"] == "b1"
                  and rec["online_build"] == "b1"
                  and rec["online_hash"] == "aa",
                  "reconcile.json carries both pairs")
            for name, a, b in (
                    ("missing-online-hash",
                     {"meta": {"build_id": "b1"}, "classes": []},
                     {"meta": {"build_id": "b1"}, "classes": []}),
                    ("hash-mismatch",
                     {"meta": {"build_id": "b1", "schema_hash": "aa"},
                      "classes": []},
                     {"meta": {"build_id": "b1", "schema_hash": "bb"},
                      "classes": []}),
                    ("build-mismatch",
                     {"meta": {"build_id": "b1"}, "classes": []},
                     {"meta": {"build_id": "b2", "schema_hash": "aa"},
                      "classes": []}),
                    ("missing-build",
                     {"meta": {"schema_hash": "aa"}, "classes": []},
                     {"meta": {"build_id": "b1", "schema_hash": "aa"},
                      "classes": []})):
                wm = t / ("wm-" + name)
                (wm / "01-offline-dump").mkdir(parents=True)
                (wm / "02-online-dump").mkdir(parents=True)
                dump_json(wm / "01-offline-dump/fenv-ir.json", a)
                dump_json(wm / "02-online-dump/fenv-ir.json", b)
                try:
                    run_pipeline(wm, from_="reconcile")
                    failed = False
                except Fail:
                    failed = True
                check(failed, "reconcile %s fails the run" % name)

            # 6a. resource names: KV blocks -> rows split by kind, sorted
            # and deduped; talents and modifiers split out; templates,
            # stamps and the numeric id table skipped; garbage reported.
            fixture_files = {
                "scripts/npc/npc_abilities.txt": json.dumps({
                    "DOTAAbilities": {
                        "Version": "1",
                        "lion_impale": {
                            "AbilityBehavior": "DOTA_ABILITY_BEHAVIOR_POINT",
                            "AbilitySpecial": {"01": {"var_type": "x"}},
                            "Modifiers": {"modifier_lion_impale": {}}},
                        "special_bonus_unique_lion_8": {
                            "AbilityBehavior": "DOTA_ABILITY_BEHAVIOR_PASSIVE"},
                        "ability_base": {"AbilityBehavior": "x"}}}),
                "scripts/npc/items.txt": json.dumps({
                    "DOTAItems": {
                        "Version": "1",
                        "item_blink": {
                            "ItemCost": "2250",
                            "Modifiers": {"modifier_item_blink": {}}}}}),
                "scripts/npc/npc_heroes.txt": json.dumps({
                    "DOTAHeroes": {
                        "Version": "1",
                        "npc_dota_hero_base": {"Model": "x"},
                        "npc_dota_hero_lion": {"Model": "lion"}}}),
                "scripts/npc/npc_units.txt": json.dumps({
                    "DOTAUnits": {
                        "Version": "1",
                        "npc_dota_creep_goodguys_melee": {
                            "BaseClass": "..."}}}),
                "scripts/npc/npc_ability_ids.txt": json.dumps(
                    {"AbilityIDs": {"5000": "lion_impale"}}),
                "scripts/npc/bogus.txt": "not json",
            }
            rows6, stats6 = extract_resource_names(fixture_files)
            check([(r["kind"], r["name"]) for r in rows6] == [
                ("ability", "lion_impale"),
                ("item", "item_blink"),
                ("modifier", "modifier_item_blink"),
                ("modifier", "modifier_lion_impale"),
                ("talent", "special_bonus_unique_lion_8"),
                ("unit", "npc_dota_creep_goodguys_melee"),
                ("unit", "npc_dota_hero_lion")],
                "resource names: blocks split by kind, sorted, deduped")
            check(stats6["files"] == 4
                  and stats6["by_kind"] == {"ability": 1, "item": 1,
                                            "modifier": 2, "talent": 1,
                                            "unit": 2}
                  and stats6["unparsed"] == [],
                  "resource names: four tables read, id/bogus files ignored")
            check(all(set(r) == {"module", "kind", "name"}
                      and r["module"] == "" for r in rows6),
                  "resource names: file rows carry no module")
            rows6b, stats6b = extract_resource_names(
                {"scripts/npc/items.txt": "garbage {"})
            check(rows6b == []
                  and stats6b["unparsed"] == ["scripts/npc/items.txt"],
                  "resource names: unparseable file reported, never fatal")

            # 7. kv-load without pak01_dir.vpk skips with the reason.
            novpk = t / "novpk"
            novpk.mkdir()
            os.environ["FENTANYL_VPK_DIR"] = str(novpk)
            rk = run_pipeline(t / "wk", only="kv-load")
            check(rk[0]["status"] == "skipped"
                  and "pak01_dir.vpk" in rk[0].get("note", ""),
                  "kv-load without pak01_dir.vpk skips loudly")
            os.environ["FENTANYL_VPK_DIR"] = str(vpk)

            # 8. --diff on two mini IRs.
            dump_json(t / "old.json", {"version": 1, "tables": {"abilities": {}}})
            dump_json(t / "new.json", {"version": 1, "tables": {"abilities": {
                "lion_impale": {"damage": [80]}}}})
            rc = cmd_diff("%s..%s" % (t / "old.json", t / "new.json"), t / "wd")
            check(rc == 0 and (t / "wd/ir-diff.md").is_file(),
                  "--diff writes a report")

            # 8a. verify on an empty emit manifest fails closed.
            we = t / "we"
            (we / "07-api-model").mkdir(parents=True)
            (we / "08-emit").mkdir(parents=True)
            dump_json(we / "07-api-model/api.json",
                      read_json(w / "07-api-model/api.json"))
            dump_json(we / "08-emit/emit.json", {"files": []})
            try:
                run_pipeline(we, only="verify")
                verify_empty_ok = True
            except Fail:
                verify_empty_ok = False
            check(not verify_empty_ok,
                  "verify on an empty manifest fails")

            # 8a2. seed tamper with intact files: --only verify fails
            # closed and names the seed; restoring + rerun settles.
            seedp = (tree / "sdk/include/dota/generated/domain_ids.gen.hpp")
            saved_seed = seedp.read_text(encoding="utf-8")
            seedp.write_text("// tampered seed\n", encoding="utf-8")
            try:
                run_pipeline(w, only="verify")
                seed_tamper_ok = True
            except Fail:
                seed_tamper_ok = False
            check(not seed_tamper_ok,
                  "seed tamper fails --only verify")
            check(any("domain_ids" in m for m in
                      read_json(w / "09-verify/verify.json")["mismatched"]),
                  "seed tamper names the seed in mismatched")
            seedp.write_text(saved_seed, encoding="utf-8")
            (w / ".cache/verify.json").unlink(missing_ok=True)
            run_pipeline(w)  # settle: recompute verify on restored tree
            check(read_json(w / "09-verify/verify.json")["mismatched"] == [],
                  "verify claim holds after the seed restore")

            # 8b. with a dump oracle the live protobuf family regenerates its
            # seed file and the result is installed + manifested (like just
            # gen). Runs last: it mutates the shared fake tree seeds.
            dumpdir = t / "dump"
            dumpdir.mkdir()
            os.environ["FENTANYL_DUMP_DIR"] = str(dumpdir)
            wl = t / "wl"
            resl = run_pipeline(wl)
            byl = {r["stage"]: r["status"] for r in resl}
            emitl = read_json(wl / "08-emit/emit.json")
            live_paths = [e["path"] for e in emitl["files"]]
            check(all(byl[s] == "ok" for s in STAGES[:9]),
                  "live-oracle run: stages 1-9 ok")
            check(any(p.endswith("protobuf_fields.gen.hpp") for p in live_paths)
                  and emitl.get("skipped_live") == []
                  and (tree / "sdk/include/dota/generated/protobuf_fields.gen.hpp").read_text(
                      encoding="utf-8").startswith("fake-emit protobuf"),
                  "live protobuf reinstalls its seed and clears skipped_live")
            # 8c. live-oracle rerun is fully cached: the regenerated seed
            # is tracked by the snapshot, not by the key (no feedback loop).
            resl2 = run_pipeline(wl)
            check(all(r["status"] == "cached"
                      for r in resl2 if r["stage"] not in ("plugins",
                                                           "live-check")),
                  "live-oracle rerun is cached (no seed feedback loop)")
            # 8d. a changed dump recomputes emit even with api.json intact.
            (dumpdir / "patch_table.txt").write_bytes(b"v2")
            resd = run_pipeline(wl)
            check({r["stage"]: r["status"] for r in resd}["emit"] == "ok",
                  "dump change recomputes emit")
            (dumpdir / "patch_table.txt").unlink()
            os.environ.pop("FENTANYL_DUMP_DIR", None)

            # 9. exit codes through main().
            check(main(["gen", "--workdir", str(wi)]) == 2,
                  "main: full run with skips exits 2")
            check(main(["gen", "--workdir", str(t / "herm"),
                        "--from", "normalize",
                        "--stop-after", "verify"]) == 0,
                  "main: hermetic slice exits 0")
            os.environ["FENV_FAKE_DIVERGE"] = "1"
            check(main(["gen", "--workdir", str(t / "div")]) == 1,
                  "main: IR mismatch exits 1")
            os.environ.pop("FENV_FAKE_DIVERGE", None)
    finally:
        for k in _TEST_ENV:
            if saved_env[k] is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = saved_env[k]
        globals()["_cue_version"] = saved_cue_version

    if failures:
        print("pipeline self-test FAIL")
        return 1
    print("ok pipeline self-test")
    return 0


def cmd_ir(rest: list[str]) -> int:
    """SAM-169: `ir` link (find/diff/check/from-fenv/apply-overrides)."""
    r = subprocess.run([sys.executable, str(REPO / "tools/ir/ir.py")] + rest)
    return r.returncode


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", nargs="?", default="gen")
    ap.add_argument("--workdir", default="build/pipeline")
    ap.add_argument("--stop-after", default=None)
    ap.add_argument("--from", dest="from_", default=None)
    ap.add_argument("--only", default=None)
    ap.add_argument("--diff", default=None)
    ap.add_argument("--self-test", action="store_true")
    args, rest = ap.parse_known_args(argv)
    if args.cmd == "ir":
        if args.self_test:
            rest = rest + ["--self-test"]
        return cmd_ir(rest)
    if rest:
        print("unknown arguments: %s" % " ".join(rest), file=sys.stderr)
        return 2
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
    skipped = [r["stage"] for r in results if r["status"] == "skipped"]
    if skipped:
        print("pipeline INCOMPLETE (%d skipped, not green): %s"
              % (len(skipped), ", ".join(skipped)), file=sys.stderr)
    return pipeline_exit(results)


if __name__ == "__main__":
    sys.exit(main())
