#!/usr/bin/env python3
"""Classify the full VScript inventory into bind buckets.

Inputs (source2-dump/vscript-api/):
  lua_server.json, lua_client.json, sweep_6996.tsv
Output: stdout TSV `name | class | side | binary | dx | bucket` + stderr summary.

Buckets:
  DROP      - absent from 6996 binaries (VR/scene/inlined/dropped).
  CLIENT    - in the client VM dump (natively client-callable).
  READ      - server-only but pure getter/query (bind via schema/host reads).
  SERVER    - server-only mutator (spawn/damage/modifiers/rules/orders...).
  HOLD      - ambiguous, needs per-item review.
dx column: EXACT / STEM / NO (identifier match in sdk/include/dota).
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
API = REPO / "source2-dump" / "vscript-api"


def load_entries(tag: str) -> dict[str, list[str]]:
    s = json.loads((API / f"{tag}.json").read_text(encoding="utf-8"))
    out: dict[str, list[str]] = {}
    for cls, body in s.items():
        if not isinstance(body, dict):
            continue
        for group in ("functions", "methods"):
            d = body.get(group, {})
            if isinstance(d, dict):
                for name in d:
                    out.setdefault(name, []).append(cls)
    return out


def load_sweep() -> dict[str, bool]:
    rows = (API / "sweep_6996.tsv").read_text(encoding="utf-8").splitlines()[1:]
    return {r.split("\t")[0]: (r.split("\t")[-1] != "0") for r in rows if r}


def dx_symbols() -> set[str]:
    syms: set[str] = set()
    for p in (REPO / "sdk" / "include" / "dota").rglob("*.hpp"):
        if "generated" in str(p):
            continue
        try:
            t = p.read_text(encoding="utf-8", errors="ignore")
        except OSError:
            continue
        syms.update(re.findall(r"[A-Za-z_]\w{3,}", t))
    return syms


GET_RE = re.compile(
    r"^(Get|Is|Has|Find|Can|Should|Num|Count|First|Next|Nearest|All|Nearest|EntIndex|Ents|WorldTo|GridPos|Angle|Dot|Cross|Lerp|Spline|Rotate|Roll|Random|Time|Frame|Local|System|Debug|Msg|Warning|Print|Do[A-Z]|Load|Make|Init|Append|SendToConsole|IsServer|IsClient|IsDedicated|Get[A-Z])"
)
MUT_RE = re.compile(
    r"^(Create|Spawn|Apply|Add|Set|Destroy|Remove|Kill|Precache|Emit|Stop|Start|Fire|Pause|Reload|Make|Force|Unload|Register|Unregister|Send|Show|Do|UTIL|Resolve|Link|Clear|Disconnect|Redirect|Connect|Toggle|Heal|Give|Take|Modify|Spend|Replace|Respawn|Buyback|Upgrade|Train|Purchase|Sell|Drop|Pick|Execute|Listen)"
)

# Explicit triage overrides (hand-reviewed against JSON signatures).
# Fail-closed default: anything not explicitly READ/COVERED/CLIENT and not
# a GET-shape pure query stays SERVER (unbindable from a client SDK).
READ_OVERRIDE = {
    "ActiveSequenceDuration",
    "AttackReady",
    "Attribute_GetFloatValue",
    "Attribute_GetIntValue",
    "BoundingRadius2D",
    "AreUnitsSharedWithPlayerID",
    "AreWeatherEffectsDisabled",
    "DidMatchSignoutTimeOut",
    "EstimateLength",
    "EyeAngles",
    "EyePosition",
    "GatherCriteria",
    "HaveAllPlayersJoined",
    "PlaysDefaultAnimWhenStolen",
    "ProcsMagicStick",
    "QueryColor",
    "QueryFloat",
    "QueryInt",
    "QueryNumber",
    "QueryString",
    "QueryVector",
    "ScriptLookupAttachment",
    "StacksWithOtherOwners",
    "TransformPointEntityToWorld",
    "TransformPointWorldToEntity",
    "VectorAngles",
    "WhoSelectedHero",
    "WillReincarnate",
    "PlayerHasCustomGameHostPrivileges",
    "RefCountsModifiers",
    "ResetToggleOnRespawn",
    "TriggerModifierDodge",
    "TriggerSpellAbsorb",
}
# Already covered by existing DX (mapped, never duplicated).
COVERED_OVERRIDE = {
    "Say",
    "MinimapEvent",
    "DisassembleItem",
    "EjectItemFromStash",
    "SwapItems",
}


def bucket(name: str, in_client: bool, present: bool) -> str:
    if not present:
        return "DROP"
    if name in COVERED_OVERRIDE:
        return "COVERED"
    if in_client:
        return "CLIENT"
    if name in READ_OVERRIDE:
        return "READ"
    if GET_RE.match(name):
        return "READ"
    # No HOLD bucket: not explicitly verified-readable and not a GET-shape
    # pure query => unbindable from a client SDK (fail closed).
    return "SERVER"


def main() -> int:
    server = load_entries("lua_server")
    client = load_entries("lua_client")
    sweep = load_sweep()
    syms = dx_symbols()
    stems = {s.lower().replace("_", "") for s in syms}

    def dx_cover(name: str) -> str:
        if name in syms:
            return "EXACT"
        if name.lower().replace("_", "") in stems:
            return "STEM"
        # camelCase core: FindUnitsInRadius -> findunitsinradius
        core = re.sub(r"^.*[.:]", "", name)
        if core.lower() in stems:
            return "STEM"
        return "NO"

    all_names = sorted(set(server) | set(client))
    buckets: dict[str, int] = {}
    cov: dict[str, int] = {}
    print("name\tclass\tside\tbinary\tdx\tbucket")
    for name in all_names:
        cls = (server.get(name) or client.get(name) or ["?"])[0]
        side = (
            "both"
            if name in server and name in client
            else ("client" if name in client else "server")
        )
        present = sweep.get(name, False)
        b = bucket(name, name in client, present)
        dx = dx_cover(name)
        buckets[b] = buckets.get(b, 0) + 1
        cov[f"{b}/{dx}"] = cov.get(f"{b}/{dx}", 0) + 1
        print(f"{name}\t{cls}\t{side}\t{'Y' if present else 'n'}\t{dx}\t{b}")
    print(f"buckets: {buckets}", file=sys.stderr)
    print(f"coverage: {dict(sorted(cov.items()))}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
