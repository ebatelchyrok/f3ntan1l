#!/usr/bin/env python3
"""SAM-136: self-sufficiency/alias completeness gate.

Fails when the generated tree outgrows its probes:
1. every sdk/include/dota/generated/**/*.gen.hpp (plus omni_enums.hpp) is
   #included by at least one tests/gen_self/**/*.cpp standalone TU;
2. every dota- include inside a probe resolves to a file on disk;
3. every probe has gen_self_<relpath>_{direct,coff} targets in tests/BUCK;
4. every generated/heroes/<stem>.gen.hpp (except the all_heroes umbrella)
   has a thin sdk/include/dota/heroes/<stem>.hpp alias, and every heroes/items
   alias #includes an existing file.

Pure stdlib, runs on Linux and Windows. New hero/item/header without a
probe, BUCK entry or alias fails here instead of slipping through silently
(gen-check only covers 8 hermetic regen families).
"""

import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GEN = os.path.join(ROOT, "sdk", "include", "dota", "generated")
PROBES = os.path.join(ROOT, "tests", "gen_self")
BUCK = os.path.join(ROOT, "tests", "BUCK")
SDK = os.path.join(ROOT, "sdk", "include")

INC_RE = re.compile(r'#\s*include\s+"([^"]+)"')
TARGET_RE = re.compile(r'name\s*=\s*"(gen_self_[^"]+)"')
TARGET_SRCS_RE = re.compile(
    r'name\s*=\s*"(gen_self_[^"]+)"\s*,\s*srcs\s*=\s*\[([^\]]*)\]',
    re.DOTALL,
)


def walk_files(base, ext):
    out = []
    for dp, _, fs in os.walk(base):
        for f in fs:
            if f.endswith(ext):
                out.append(os.path.join(dp, f))
    return sorted(out)


def main():
    errors = []

    headers = walk_files(GEN, ".gen.hpp")
    omni = os.path.join(GEN, "omni_enums.hpp")
    if os.path.isfile(omni):
        headers.append(omni)
    headers = sorted(set(os.path.normpath(h) for h in headers))

    probes = walk_files(PROBES, ".cpp")

    # probe -> set of resolved dota includes
    probe_includes = {}
    for p in probes:
        with open(p, encoding="utf-8", errors="replace") as fh:
            txt = fh.read()
        incs = set()
        for m in INC_RE.finditer(txt):
            inc = m.group(1)
            if inc.startswith("dota/"):
                incs.add(os.path.normpath(os.path.join(SDK, inc)))
        probe_includes[p] = incs

    # 1. every generated header is covered by at least one probe
    covered = set()
    for incs in probe_includes.values():
        covered |= incs
    for h in headers:
        if h not in covered:
            errors.append(
                "no gen_self probe includes %s"
                % os.path.relpath(h, ROOT).replace(os.sep, "/")
            )

    # 2. every probe include resolves on disk
    for p, incs in sorted(probe_includes.items()):
        for inc in sorted(incs):
            if not os.path.isfile(inc):
                errors.append(
                    "%s includes missing %s"
                    % (
                        os.path.relpath(p, ROOT).replace(os.sep, "/"),
                        os.path.relpath(inc, ROOT).replace(os.sep, "/"),
                    )
                )

    # 3. every probe has direct+coff BUCK targets with the probe in srcs
    with open(BUCK, encoding="utf-8", errors="replace") as fh:
        buck_txt = fh.read()
    targets = set(TARGET_RE.findall(buck_txt))
    target_srcs = {
        m.group(1): m.group(2) for m in TARGET_SRCS_RE.finditer(buck_txt)
    }
    for p in probes:
        # BUCK target names collapse underscore runs: shard probes are
        # literally named e.g. abilities/_shared__10.cpp but the target is
        # gen_self_abilities_shared_10_{direct,coff}.
        rel = re.sub(
            r"_+",
            "_",
            os.path.relpath(p, PROBES)[: -len(".cpp")].replace(os.sep, "_"),
        )
        probe_rel = "gen_self/" + os.path.relpath(p, PROBES).replace(os.sep, "/")
        for suffix in ("direct", "coff"):
            name = "gen_self_%s_%s" % (rel, suffix)
            if name not in targets:
                errors.append("tests/BUCK lacks target %s (probe %s)" % (name, rel))
            elif probe_rel not in target_srcs.get(name, ""):
                errors.append(
                    "tests/BUCK target %s lacks %s in srcs" % (name, probe_rel)
                )

    # 4a. every per-hero shard has a thin alias
    heroes_gen = os.path.join(GEN, "heroes")
    heroes_alias = os.path.join(SDK, "dota", "heroes")
    if os.path.isdir(heroes_gen):
        for f in sorted(os.listdir(heroes_gen)):
            if not f.endswith(".gen.hpp") or f == "all_heroes.gen.hpp":
                continue
            alias = os.path.join(heroes_alias, f[: -len(".gen.hpp")] + ".hpp")
            if not os.path.isfile(alias):
                errors.append(
                    "missing thin alias %s for %s"
                    % (
                        os.path.relpath(alias, ROOT).replace(os.sep, "/"),
                        f,
                    )
                )

    # 4c. every item class in the items shards has a thin alias (kId -> alias).
    # Alias stems match ItemId names case-insensitively, ignoring underscores
    # (e.g. ItemId::Sheepstick -> Sheepstick.hpp, RecipeSheepstick_2 ->
    # recipe_sheepstick_2.hpp); generated face includes (lowercase) count too.
    items_gen = os.path.join(GEN, "items")
    items_alias = os.path.join(SDK, "dota", "items")
    if os.path.isdir(items_gen) and os.path.isdir(items_alias):
        kids = set()
        for f in sorted(os.listdir(items_gen)):
            if not f.endswith(".gen.hpp"):
                continue
            with open(
                os.path.join(items_gen, f), encoding="utf-8", errors="replace"
            ) as fh:
                kids.update(re.findall(r"kId\s*=\s*ItemId::(\w+)", fh.read()))
        alias_norm = set()
        for f in os.listdir(items_alias):
            if f.endswith(".hpp"):
                alias_norm.add(f[: -len(".hpp")].lower().replace("_", ""))
        for kid in sorted(kids):
            if kid.lower().replace("_", "") not in alias_norm:
                errors.append(
                    "missing thin alias dota/items/<name>.hpp for ItemId::%s" % kid
                )

    # 4b. every heroes/items alias points at an existing file
    for sub in ("heroes", "items"):
        alias_dir = os.path.join(SDK, "dota", sub)
        if not os.path.isdir(alias_dir):
            continue
        for f in sorted(os.listdir(alias_dir)):
            if not f.endswith(".hpp"):
                continue
            ap = os.path.join(alias_dir, f)
            with open(ap, encoding="utf-8", errors="replace") as fh:
                txt = fh.read()
            found = False
            for m in INC_RE.finditer(txt):
                inc = m.group(1)
                if inc.startswith("dota/"):
                    found = True
                    tgt = os.path.normpath(os.path.join(SDK, inc))
                    if not os.path.isfile(tgt):
                        errors.append(
                            "alias %s includes missing %s"
                            % (
                                os.path.relpath(ap, ROOT).replace(os.sep, "/"),
                                inc,
                            )
                        )
            if not found:
                errors.append(
                    "alias %s includes no dota/ header"
                    % os.path.relpath(ap, ROOT).replace(os.sep, "/")
                )

    if errors:
        print("gen-self-coverage FAIL:")
        for e in errors:
            print("  " + e)
        return 1
    print(
        "ok gen-self-coverage: %d generated headers, %d probes, aliases complete"
        % (len(headers), len(probes))
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
