#!/usr/bin/env python3
"""SAM-51: automatic parity checklist for the vendored Octarine wrapper snapshot.

Source: third_party/wrapper-master.zip (reference data, not built).
Consumer: `just wrapper-coverage-check` (also in `just verify` and CI).

Checks (gate, exit 1 on failure):
  - every @WrapperClass ability under wrapper/Objects/Abilities resolves to a
    generated facade in sdk/include/dota/generated/{abilities,heroes}/*.gen.hpp
    directly, through canonicalAbilityClasses pins, or is listed in
    tools/codegen-cue/canonical_wrapper.cue (wrapperCoverage.excludedAbilities);
  - every @WrapperClass item resolves to generated/items/*.gen.hpp (the
    `item_` prefix is dropped on the wrapper name) or is listed in
    excludedItems;
  - every @WrapperClass hero (`CDOTA_Unit_Hero_*`) resolves to a generated
    heroes facade;
  - the snapshot is non-empty (vacuous pass is a failure).

Report (always written to build/wrapper-parity.md):
  - class coverage counts;
  - entity class gaps against generated/entities_roles.gen.hpp;
  - method gaps of the wrapper Base classes and octarine-core.d.ts
    interfaces against bridge_def.hpp verbs and the umbrella_parity headers.

Usage:
  python3 tools/check/wrapper_coverage.py
  python3 tools/check/wrapper_coverage.py --self-test
"""

from __future__ import annotations

import re
import sys
import tempfile
import zipfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
ZIP = Path("third_party/wrapper-master.zip")
GEN = Path("sdk/include/dota/generated")
CUE = Path("tools/codegen-cue")
BRIDGE_DEF = Path("sdk/include/dota/detail/bridge_def.hpp")
UMBRELLA = Path("sdk/include/dota/umbrella_parity.hpp")
REPORT = Path("build/wrapper-parity.md")
BASE_CLASSES = (
    "Entity.ts",
    "Unit.ts",
    "Hero.ts",
    "Ability.ts",
    "Item.ts",
    "Player.ts",
    "GameRules.ts",
    "GameManager.ts",
    "World.ts",
    "Rune.ts",
    "Tree.ts",
)
ENTITY_DIRS = ("Units", "Buildings", "Creeps")


def norm(text: str) -> str:
    return re.sub(r"[^a-z0-9]", "", text.lower())


def candidates(name: str) -> set[str]:
    n = norm(name)
    out = {n}
    for prefix in ("get", "is"):
        if n.startswith(prefix) and len(n) > len(prefix) + 2:
            out.add(n[len(prefix) :])
    return out


def read_zip_texts(zf: zipfile.ZipFile, prefix: str) -> list[tuple[str, str]]:
    out = []
    for n in zf.namelist():
        if n.startswith(prefix) and n.endswith(".ts") and not n.endswith("/index.ts"):
            out.append((n, zf.read(n).decode("utf-8", "replace")))
    return out


def wrapper_classes(
    zf: zipfile.ZipFile, subdir: str, *, skip_base: bool = False
) -> list[str]:
    prefix = f"wrapper-master/wrapper/Objects/{subdir}/"
    out = []
    for n, text in read_zip_texts(zf, prefix):
        if skip_base and "/Base/" in n:
            continue
        m = re.search(r'@WrapperClass\("([^"]+)"\)', text)
        if m:
            out.append(m.group(1))
    return sorted(set(out))


def cue_strings(root: Path, rel: str, key: str) -> list[str]:
    path = root / rel
    if not path.is_file():
        return []
    text = path.read_text(encoding="utf-8")
    # The schema declaration (`excludedAbilities: [...string]`) comes first in
    # the CUE file; only the concrete assignment lists actual exclusions.
    bodies = [
        m.group(1)
        for m in re.finditer(rf"\b{re.escape(key)}\s*:\s*\[([^\]]*)\]", text, re.S)
        if "..." not in m.group(1)
    ]
    if not bodies:
        return []
    return re.findall(r'"([^"]+)"', bodies[-1])


def cue_pins(root: Path) -> dict[str, str]:
    path = root / CUE / "canonical_abilities.cue"
    if not path.is_file():
        return {}
    text = path.read_text(encoding="utf-8")
    return {
        m.group(1): norm(m.group(2))
        for m in re.finditer(r'\{norm:\s*"([^"]+)",\s*cls:\s*"([^"]+)"\}', text)
    }


def generated_classes(root: Path, dirs: tuple[str, ...]) -> set[str]:
    out: set[str] = set()
    for d in dirs:
        for f in sorted((root / GEN / d).glob("*.gen.hpp")):
            text = f.read_text(encoding="utf-8")
            out |= set(re.findall(r"^class (\w+)", text, re.M))
    return out


def registry_names(root: Path) -> set[str]:
    path = root / GEN / "entities_roles.gen.hpp"
    if not path.is_file():
        return set()
    text = path.read_text(encoding="utf-8")
    return set(re.findall(r'\{"([^"]+)"', text))


def public_methods(text: str) -> set[str]:
    names = re.findall(
        r"^\tpublic (?:static )?(?:async )?(?:get |set )?([A-Za-z_]\w*)\s*\(",
        text,
        re.M,
    )
    return {
        n for n in names if n not in {"constructor", "if", "for", "while", "switch"}
    }


def dts_interfaces(zf: zipfile.ZipFile, member: str) -> dict[str, set[str]]:
    if member not in zf.namelist():
        return {}
    text = zf.read(member).decode("utf-8", "replace")
    out: dict[str, set[str]] = {}
    for m in re.finditer(
        r"declare (?:interface|class) (\w+)(?: extends \w+)? \{", text
    ):
        depth, i = 1, m.end()
        while i < len(text) and depth:
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
            i += 1
        body = text[m.end() : i - 1]
        methods = set(re.findall(r"^\t([A-Za-z_]\w*)\s*(?:<[^>]*>)?\s*\(", body, re.M))
        if methods:
            out[m.group(1)] = methods
    return out


def sdk_surface(root: Path) -> set[str]:
    """Normalized SDK method/verb names from bridge_def and umbrella homes."""
    names: set[str] = set()
    bridge = root / BRIDGE_DEF
    if bridge.is_file():
        for verb in re.findall(
            r"^\s*X\([^,]+,\s*(\w+)\s*,", bridge.read_text(encoding="utf-8"), re.M
        ):
            names |= candidates(verb)
            names.add(norm(verb.rsplit("_", 1)[-1]))
    headers: list[Path] = []
    umbrella = root / UMBRELLA
    if umbrella.is_file():
        for inc in re.findall(
            r'#include\s+"([^"]+)"', umbrella.read_text(encoding="utf-8")
        ):
            headers.append(root / "sdk/include" / inc)
    for extra in ("entities.hpp", "core_entities.hpp"):
        headers.append(root / "sdk/include/dota" / extra)
    method_re = re.compile(
        r"^\s*(?:\[\[[^\]]*\]\]\s*)?(?:static\s+|inline\s+|constexpr\s+|virtual\s+|explicit\s+)*"
        r"[A-Za-z_~][\w:<>,\s*&\[\]]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)"
        r"\s*(?:const\s*)?(?:noexcept\s*)?(?:override\s*)?(?:\{|;|=)",
        re.M,
    )
    for h in headers:
        if not h.is_file():
            continue
        for name in method_re.findall(h.read_text(encoding="utf-8")):
            if name not in {"if", "for", "while", "switch", "return", "sizeof"}:
                names |= candidates(name)
    return names


def check_tree(root: Path, report_rel: Path | None = None) -> tuple[list[str], str]:
    errors: list[str] = []
    zip_path = root / ZIP
    if not zip_path.is_file():
        return [f"missing {ZIP}"], ""
    try:
        zf = zipfile.ZipFile(zip_path)
    except zipfile.BadZipFile as exc:
        return [f"cannot open {ZIP}: {exc}"], ""

    with zf:
        abilities = wrapper_classes(zf, "Abilities", skip_base=True)
        items = wrapper_classes(zf, "Items")
        heroes = wrapper_classes(zf, "Heroes")
        entity_classes = {sub: wrapper_classes(zf, sub) for sub in ENTITY_DIRS}

        if not abilities or not items or not heroes:
            errors.append(
                f"non-vacuous: parsed abilities={len(abilities)} items={len(items)} "
                f"heroes={len(heroes)} from {ZIP}"
            )

        gen_ab = {norm(c) for c in generated_classes(root, ("abilities", "heroes"))}
        gen_items = {norm(c) for c in generated_classes(root, ("items",))}
        gen_heroes = {norm(c) for c in generated_classes(root, ("heroes",))}
        pins = cue_pins(root)
        ex_ab = {
            norm(x)
            for x in cue_strings(
                root, CUE / "canonical_wrapper.cue", "excludedAbilities"
            )
        }
        ex_items = {
            norm(x)
            for x in cue_strings(root, CUE / "canonical_wrapper.cue", "excludedItems")
        }

        def uncovered_abilities() -> list[str]:
            return [
                a
                for a in abilities
                if norm(a) not in gen_ab
                and pins.get(norm(a)) not in gen_ab
                and norm(a) not in ex_ab
            ]

        def uncovered_items() -> list[str]:
            return [
                i
                for i in items
                if norm(i).removeprefix("item") not in gen_items
                and norm(i) not in ex_items
            ]

        def uncovered_heroes() -> list[str]:
            return [
                h
                for h in heroes
                if norm(h).removeprefix("cdotaunithero") not in gen_heroes
            ]

        un_ab, un_items, un_heroes = (
            uncovered_abilities(),
            uncovered_items(),
            uncovered_heroes(),
        )
        if un_ab:
            errors.append(
                f"{len(un_ab)} wrapper abilities without generated facade or exclusion: "
                + ", ".join(un_ab[:20])
            )
        if un_items:
            errors.append(
                f"{len(un_items)} wrapper items without generated facade or exclusion: "
                + ", ".join(un_items[:20])
            )
        if un_heroes:
            errors.append(
                f"{len(un_heroes)} wrapper heroes without generated facade: "
                + ", ".join(un_heroes[:20])
            )

        registry = registry_names(root)
        entity_gaps = {
            sub: [c for c in vals if c not in registry]
            for sub, vals in entity_classes.items()
        }

        sdk_names = sdk_surface(root)
        method_gaps: dict[str, list[str]] = {}
        for fname in BASE_CLASSES:
            member = f"wrapper-master/wrapper/Objects/Base/{fname}"
            if member not in zf.namelist():
                continue
            methods = public_methods(zf.read(member).decode("utf-8", "replace"))
            missing = sorted(m for m in methods if not (candidates(m) & sdk_names))
            if missing:
                method_gaps[f"Base/{fname}"] = missing
        core = dts_interfaces(zf, "wrapper-master/octarine-core.d.ts")
        for iface, methods in sorted(core.items()):
            missing = sorted(m for m in methods if not (candidates(m) & sdk_names))
            if missing:
                method_gaps[f"octarine-core.d.ts::{iface}"] = missing

        lines = [
            "# Wrapper (Octarine) parity report (SAM-51)",
            "",
            f"Source: `{ZIP}`.",
            "",
            "## Classes",
            "",
            f"- abilities: {len(abilities) - len(un_ab)}/{len(abilities)} covered "
            f"(pins {len(pins)}, excluded {len(ex_ab)})",
            f"- items: {len(items) - len(un_items)}/{len(items)} covered "
            f"(excluded {len(ex_items)})",
            f"- heroes: {len(heroes) - len(un_heroes)}/{len(heroes)} covered",
            "- entity registry gaps (report):",
        ]
        for sub, gaps in entity_gaps.items():
            lines.append(
                f"  - {sub}: {len(gaps)}/{len(entity_classes[sub])} "
                + (", ".join(gaps) if gaps else "none")
            )
        lines += [
            "",
            "## Method gaps (report only)",
            "",
            "Wrapper method names missing from bridge_def verbs and umbrella_parity",
            "headers (name matching ignores case, non-alphanumerics and a leading",
            "`Get`/`Is`).",
            "",
        ]
        for owner_name, missing in method_gaps.items():
            lines.append(
                f"- `{owner_name}` ({len(missing)}): "
                + ", ".join(missing[:40])
                + (" ..." if len(missing) > 40 else "")
            )
        report_text = "\n".join(lines) + "\n"
        if report_rel is not None:
            out = root / report_rel
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(report_text, encoding="utf-8")
        return errors, report_text


def _write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def _cue_list(names: tuple[str, ...]) -> str:
    return "[" + ", ".join(f'"{n}"' for n in names) + "]"


def _fixture(
    root: Path,
    *,
    ability: str = "alpha_skill",
    pin: bool = False,
    item: str = "item_beta",
    hero: str = "CDOTA_Unit_Hero_Gamma",
    excluded_abilities: tuple[str, ...] = (),
    excluded_items: tuple[str, ...] = (),
) -> None:
    _write(
        root / CUE / "canonical_abilities.cue",
        "canonicalAbilityClasses: [...#X] & [\n"
        + (f'    {{norm: "{norm(ability)}", cls: "AlphaSkill"}},\n' if pin else "")
        + "]\n",
    )
    _write(
        root / CUE / "canonical_wrapper.cue",
        "package codegen\n\n"
        "wrapperCoverage: {\n"
        "    excludedAbilities: [...string]\n"
        "    excludedItems: [...string]\n"
        "}\n\n"
        "wrapperCoverage: {\n"
        f"    excludedAbilities: {_cue_list(excluded_abilities)}\n"
        f"    excludedItems: {_cue_list(excluded_items)}\n"
        "}\n",
    )
    _write(root / GEN / "abilities/a.gen.hpp", "class AlphaSkill { };\n")
    _write(root / GEN / "heroes/g.gen.hpp", "class Gamma : public HeroOf { };\n")
    _write(root / GEN / "items/i.gen.hpp", "class Beta { };\n")
    _write(
        root / GEN / "entities_roles.gen.hpp",
        '{"npc_dota_unit_one", 0x1u},\n{"CDOTA_Unit_Brewm", 0x2u};\n',
    )
    _write(
        root / BRIDGE_DEF,
        "#define DOTA_SDK_API_TABLE(X) \\\n  X(void, Engine_Ping, ()) \\\n",
    )
    _write(root / UMBRELLA, '#include "dota/foo.hpp"\n')
    _write(
        root / "sdk/include/dota/foo.hpp",
        "class Foo {\n  int Foo() const noexcept;\n};\n",
    )
    zpath = root / ZIP
    zpath.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(zpath, "w") as zf:
        zf.writestr(
            f"wrapper-master/wrapper/Objects/Abilities/X/{ability}.ts",
            f'@WrapperClass("{ability}")\nexport class X {{ }}\n',
        )
        if item:
            zf.writestr(
                "wrapper-master/wrapper/Objects/Items/i.ts",
                f'@WrapperClass("{item}")\nexport class I {{ }}\n',
            )
        if hero:
            zf.writestr(
                "wrapper-master/wrapper/Objects/Heroes/h.ts",
                f'@WrapperClass("{hero}")\nexport class H {{ }}\n',
            )
        zf.writestr(
            "wrapper-master/wrapper/Objects/Units/u.ts",
            '@WrapperClass("npc_dota_unit_one")\nexport class U { }\n',
        )
        zf.writestr(
            "wrapper-master/wrapper/Objects/Base/Entity.ts",
            "export class Entity {\n\tpublic Foo(): void { }\n\tpublic MissingMethod(): void { }\n}\n",
        )
        zf.writestr(
            "wrapper-master/octarine-core.d.ts",
            "declare interface ConVars {\n\tPing(): void\n\tNope(): void\n}\n",
        )


def self_test() -> int:
    cases = [
        ("clean", {}, False),
        ("missing ability", {"ability": "other_skill"}, True),
        ("pinned ability", {"ability": "other_skill", "pin": True}, False),
        (
            "excluded ability",
            {"ability": "other_skill", "excluded_abilities": ("other_skill",)},
            False,
        ),
        ("missing item", {"item": "item_other"}, True),
        (
            "excluded item",
            {"item": "item_other", "excluded_items": ("item_other",)},
            False,
        ),
        ("missing hero", {"hero": "CDOTA_Unit_Hero_Other"}, True),
        ("empty heroes", {"hero": None}, True),
        ("broken zip", {}, True),
        ("empty zip", {}, True),
    ]
    with tempfile.TemporaryDirectory(prefix="wrapper_gate_") as td:
        base = Path(td)
        for i, (name, kw, want_err) in enumerate(cases):
            root = base / str(i)
            _fixture(root, **kw)
            if name == "broken zip":
                (root / ZIP).write_bytes(b"not a zip")
            elif name == "empty zip":
                with zipfile.ZipFile(root / ZIP, "w"):
                    pass
            errs, report = check_tree(root, REPORT)
            if bool(errs) != want_err:
                print(
                    f"wrapper_coverage self-test FAILED: {name}: errors={errs}",
                    file=sys.stderr,
                )
                return 1
            if name in ("broken zip", "empty zip"):
                continue
            if not report or "MissingMethod" not in report or "Nope" not in report:
                print(
                    f"wrapper_coverage self-test FAILED: {name}: report lacks gaps",
                    file=sys.stderr,
                )
                return 1
            if not (root / REPORT).is_file():
                print(
                    f"wrapper_coverage self-test FAILED: {name}: report file missing",
                    file=sys.stderr,
                )
                return 1
    print(
        "wrapper_coverage self-test ok: clean passes, missing ability/item/hero fail, "
        "pin and exclusions resolve, broken/empty snapshot fails"
    )
    return 0


def main(argv: list[str]) -> int:
    if "--self-test" in argv:
        return self_test()
    errors, _ = check_tree(REPO, REPORT)
    if errors:
        print("wrapper-coverage-check FAIL:", file=sys.stderr)
        for e in errors:
            print("  - " + e, file=sys.stderr)
        return 1
    print(f"ok wrapper parity: report written to {REPORT}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
