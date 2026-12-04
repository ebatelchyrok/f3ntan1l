#!/usr/bin/env python3
"""Tests for the PROTOTYPE IR (P0). Production implementation is C++20.

Run from the repository root::

    python -m unittest discover -s tools/fentanyl_codegen/tests -t tools

``-t tools`` puts the ``tools`` directory on ``sys.path`` so
``fentanyl_codegen`` imports as a package.
"""

from __future__ import annotations

import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS_DIR = Path(__file__).resolve().parents[2]
REPO_ROOT = TOOLS_DIR.parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

from fentanyl_codegen.__main__ import main  # noqa: E402
from fentanyl_codegen.emit_manifest import (  # noqa: E402
    build_manifest,
    diff_manifests,
    render_manifest,
)
from fentanyl_codegen.ir import (  # noqa: E402
    ClassIR,
    DumpIR,
    FieldIR,
    MetaIR,
    ModuleIR,
    canonical_type,
    fnv1a_32,
)
from fentanyl_codegen.ir_load import (  # noqa: E402
    load_ir,
    parse_schema_manifest_header,
)
from fentanyl_codegen.normalize import normalize_dump  # noqa: E402

FIXTURES = Path(__file__).resolve().parent / "fixtures"
GOLDEN = FIXTURES / "golden"
FALLBACK = FIXTURES / "fallback_repo"


def _load_golden(repo_root: Path = GOLDEN) -> DumpIR:
    ir = load_ir(
        repo_root,
        dump_dir=GOLDEN / "dump",
        vpk_dir=GOLDEN / "missing-vpk",
        vpk_cache=GOLDEN / "vpk_cache",
        allow_env=False,
    )
    normalized, _ = normalize_dump(ir)
    return normalized


def _manifest_bytes(ir: DumpIR) -> bytes:
    _, report = normalize_dump(ir)
    return render_manifest(build_manifest(ir, report)).encode("utf-8")


class GoldenManifestTest(unittest.TestCase):
    def test_manifest_matches_golden(self) -> None:
        ir = _load_golden()
        _, report = normalize_dump(ir)
        actual = render_manifest(build_manifest(ir, report))
        expected = (GOLDEN / "expected" / "manifest.json").read_text(encoding="utf-8")
        self.assertEqual(actual, expected)

    def test_second_build_is_byte_identical(self) -> None:
        first = _manifest_bytes(_load_golden())
        second = _manifest_bytes(_load_golden())
        self.assertEqual(first, second)

    def test_schema_dump_id_matches_pinned_algorithm(self) -> None:
        from lib import schema_manifest

        data = json.loads(
            (GOLDEN / "dump" / "_all-modules.json").read_text(encoding="utf-8")
        )
        expected = schema_manifest.compute_manifest(GOLDEN / "dump", data)["dump_id"]
        self.assertEqual(_load_golden().meta.schema_dump_id, expected)

    def test_fnv_matches_project_hash(self) -> None:
        from lib import schema_manifest

        for text in ("client.dll", "C_Foo", "", "dota_player_begin_cast"):
            self.assertEqual(fnv1a_32(text), schema_manifest.fnv1a_32(text))

    def test_fixture_counts_are_data_driven(self) -> None:
        ir = _load_golden()
        self.assertEqual(
            [m.name for m in ir.modules], ["client.dll", "engine2.dll", "server.dll"]
        )
        self.assertEqual(
            [m.build for m in ir.modules], ["client", "external", "server"]
        )
        self.assertEqual(len(ir.classes), 3)
        self.assertEqual(len([f for f in ir.fields if not f.static]), 9)
        self.assertEqual(len([f for f in ir.fields if f.static]), 1)
        self.assertEqual(len(ir.netprops), 2)
        self.assertEqual(len(ir.events), 2)
        self.assertEqual(sum(len(e.keys) for e in ir.events), 3)
        self.assertEqual(len(ir.loc), 4)
        by_table: dict[str, int] = {}
        for entry in ir.vdata:
            by_table[entry.table] = by_table.get(entry.table, 0) + 1
        self.assertEqual(
            by_table,
            {"abilities": 1, "ability_ids": 2, "heroes": 1, "items": 2, "units": 1},
        )
        self.assertEqual(dict(ir.meta.sources)["vdata"], "cache")


class DriftTest(unittest.TestCase):
    def test_modified_dump_changes_manifest_and_diffs(self) -> None:
        ir = _load_golden()
        _, report = normalize_dump(ir)
        expected = build_manifest(ir, report)

        with tempfile.TemporaryDirectory() as raw:
            dump = Path(raw) / "dump"
            dump.mkdir()
            data = json.loads(
                (GOLDEN / "dump" / "_all-modules.json").read_text(encoding="utf-8")
            )
            data["modules"][0]["classes"][1]["fields"].append(
                {"name": "m_bDrifted", "type": "bool", "offset": 4, "size": 1}
            )
            (dump / "_all-modules.json").write_text(json.dumps(data), encoding="utf-8")
            drifted = load_ir(
                GOLDEN,
                dump_dir=dump,
                vpk_dir=GOLDEN / "missing-vpk",
                vpk_cache=GOLDEN / "vpk_cache",
                allow_env=False,
            )
            normalized, drifted_report = normalize_dump(drifted)
            actual = build_manifest(normalized, drifted_report)

        diffs = diff_manifests(expected, actual)
        self.assertTrue(diffs)
        self.assertTrue(any("counts.fields_ir" in row for row in diffs))
        self.assertTrue(any("module client.dll" in row for row in diffs))

    def test_check_cli_reports_drift(self) -> None:
        with tempfile.TemporaryDirectory() as raw:
            manifest_path = Path(raw) / "manifest.json"
            code = main(
                [
                    "build",
                    "--repo-root",
                    str(GOLDEN),
                    "--dump-dir",
                    str(GOLDEN / "dump"),
                    "--vpk-dir",
                    str(GOLDEN / "missing-vpk"),
                    "--vpk-cache",
                    str(GOLDEN / "vpk_cache"),
                    "--out",
                    str(manifest_path),
                ]
            )
            self.assertEqual(code, 0)
            code = main(
                [
                    "check",
                    "--repo-root",
                    str(GOLDEN),
                    "--dump-dir",
                    str(GOLDEN / "dump"),
                    "--vpk-dir",
                    str(GOLDEN / "missing-vpk"),
                    "--vpk-cache",
                    str(GOLDEN / "vpk_cache"),
                    "--manifest",
                    str(manifest_path),
                ]
            )
            self.assertEqual(code, 0)
            manifest_path.write_text("{}\n", encoding="utf-8")
            code = main(
                [
                    "check",
                    "--repo-root",
                    str(GOLDEN),
                    "--dump-dir",
                    str(GOLDEN / "dump"),
                    "--vpk-dir",
                    str(GOLDEN / "missing-vpk"),
                    "--vpk-cache",
                    str(GOLDEN / "vpk_cache"),
                    "--manifest",
                    str(manifest_path),
                ]
            )
            self.assertEqual(code, 1)


class FallbackTest(unittest.TestCase):
    def test_committed_header_fallback(self) -> None:
        ir = load_ir(
            FALLBACK,
            dump_dir=FALLBACK / "missing-dump",
            vpk_dir=FALLBACK / "missing-vpk",
            vpk_cache=FALLBACK / "missing-cache",
            allow_env=False,
        )
        normalized, report = normalize_dump(ir)
        sources = dict(normalized.meta.sources)
        self.assertEqual(sources["schema"], "manifest_header")
        self.assertEqual(sources["netprops"], "netprops_header")
        self.assertEqual(sources["globals"], "globals_header")
        self.assertEqual(sources["events"], "host_header")
        self.assertEqual(sources["loc"], "loc_header")
        self.assertEqual(sources["vdata"], "none")
        self.assertEqual(normalized.meta.schema_dump_id, 0x12345678)
        self.assertEqual(len(normalized.modules), 3)
        self.assertEqual(len(normalized.classes), 0)
        self.assertEqual(len(normalized.globals), 2)
        self.assertEqual(len(normalized.netprops), 2)
        self.assertEqual([e.name for e in normalized.events], ["evt_one"])
        self.assertEqual(len(normalized.loc), 2)

        manifest = build_manifest(normalized, report)
        self.assertIsNone(manifest["modules"][0]["counts"]["fields"])
        self.assertIsNone(manifest["modules"][0]["counts"]["vtables"])
        self.assertEqual(manifest["counts"]["fields"], 9)

    def test_missing_sources_are_graceful(self) -> None:
        with tempfile.TemporaryDirectory() as raw:
            empty = Path(raw)
            ir = load_ir(
                empty,
                dump_dir=empty / "missing",
                vpk_dir=empty / "missing",
                vpk_cache=empty / "missing",
                allow_env=False,
            )
            normalized, report = normalize_dump(ir)
            self.assertEqual(dict(normalized.meta.sources)["schema"], "none")
            self.assertEqual(len(normalized.modules), 0)
            manifest = build_manifest(normalized, report)
            self.assertEqual(manifest["counts"]["modules"], 0)
            self.assertTrue(render_manifest(manifest).startswith("{"))

    def test_header_parser_matches_project_tool(self) -> None:
        from check import check_schema_manifest

        path = FALLBACK / "third_party" / "internal-sdk" / "_schema_manifest.hpp"
        ours = parse_schema_manifest_header(path)
        theirs = check_schema_manifest.parse_manifest_header(path)
        self.assertEqual(ours["dump_id"], theirs["dump_id"])
        self.assertEqual(ours["timestamp"], theirs["timestamp"])
        self.assertEqual(ours["modules"], theirs["modules"])


class CanonicalTypeTest(unittest.TestCase):
    def test_engine_spellings(self) -> None:
        cases = {
            "int32": ("primitive", "int32_t", 4),
            "float32": ("primitive", "float", 4),
            "float64": ("primitive", "double", 8),
            "Vector": ("rich", "Vec3", 12),
            "Vector2D": ("rich", "Vec2", 8),
            "GameTick_t": ("alias", "int32_t", 4),
            "CHandle< C_Foo >": ("handle", "Handle", 8),
            "C_Foo*": ("pointer", "uintptr_t", 8),
            "bitfield:3": ("bitfield", "", -1),
            "EFoo": ("enum", "int32_t", 4),
        }
        for spelling, (kind, cpp, size) in cases.items():
            with self.subTest(spelling=spelling):
                got = canonical_type(spelling, {"EFoo": 4})
                self.assertEqual((got.kind, got.cpp, got.size), (kind, cpp, size))

    def test_arrays_and_templates(self) -> None:
        char_array = canonical_type("char[16]")
        self.assertEqual((char_array.kind, char_array.count), ("array", 16))
        fixed = canonical_type("int32[4]")
        self.assertEqual(
            (fixed.kind, fixed.cpp, fixed.size), ("array", "int32_t[4]", 16)
        )
        template = canonical_type("CUtlVector< C_Foo >")
        self.assertEqual(template.kind, "template")

    def test_unknown_never_guesses(self) -> None:
        self.assertEqual(canonical_type("").kind, "empty")
        self.assertEqual(canonical_type("SomeUnknown_t").kind, "unknown")


class NormalizeTest(unittest.TestCase):
    def test_collisions_and_duplicates(self) -> None:
        field = FieldIR(
            name="a",
            hash=1,
            type_name="int32",
            canonical=canonical_type("int32"),
            offset=0,
            wire_size=4,
            module="m",
            class_name="C",
        )
        other = FieldIR(
            name="b",
            hash=1,
            type_name="int32",
            canonical=canonical_type("int32"),
            offset=4,
            wire_size=4,
            module="m",
            class_name="C",
        )
        class_a = ClassIR(name="C", hash=1, module="m", fields=(field, other))
        class_b = ClassIR(name="D", hash=1, module="m")
        ir = DumpIR(
            meta=MetaIR(total_classes=2, schema_dump_id=1),
            modules=(ModuleIR(name="m", build="engine", classes=(class_a, class_b)),),
            classes=(class_a, class_b),
        )
        normalized, report = normalize_dump(ir)
        kinds = {collision.kind for collision in report.collisions}
        self.assertIn("field", kinds)
        self.assertIn("class", kinds)
        self.assertEqual(len(normalized.classes), 2)


class VpkReaderTest(unittest.TestCase):
    @staticmethod
    def _write_vpk(path: Path, files: dict[str, str]) -> None:
        """Minimal VPK v1 directory with inline (preload) entries."""
        tree = bytearray()
        grouped: dict[str, dict[str, dict[str, str]]] = {}
        for full, text in files.items():
            path_part, _, name_ext = full.rpartition("/")
            name, _, ext = name_ext.rpartition(".")
            grouped.setdefault(ext, {}).setdefault(path_part, {})[name] = text
        for ext in sorted(grouped):
            tree += ext.encode() + b"\x00"
            for path_part in sorted(grouped[ext]):
                tree += path_part.encode() + b"\x00"
                for name in sorted(grouped[ext][path_part]):
                    content = grouped[ext][path_part][name].encode()
                    tree += name.encode() + b"\x00"
                    tree += struct.pack(
                        "<IHHIIH", 0, len(content), 0x7FFF, 0, len(content), 0xFFFF
                    )
                    tree += content
                tree += b"\x00"
            tree += b"\x00"
        tree += b"\x00"
        path.write_bytes(struct.pack("<III", 0x55AA1234, 1, len(tree)) + bytes(tree))

    def test_binary_vpk_reader(self) -> None:
        with tempfile.TemporaryDirectory() as raw:
            vpk = Path(raw)
            self._write_vpk(
                vpk / "pak01_dir.vpk",
                {
                    "scripts/npc/items.txt": (
                        '"DOTAAbilities"\n{\n "item_x"\n {\n  "ItemCost" "1"\n }\n}\n'
                    ),
                    "resource/game.gameevents": (
                        '"gameevents"\n{\n "evt_x"\n {\n  "Key" "short"\n }\n}\n'
                    ),
                },
            )
            ir = load_ir(
                GOLDEN,
                dump_dir=GOLDEN / "dump",
                vpk_dir=vpk,
                vpk_cache=GOLDEN / "missing-cache",
                allow_env=False,
            )
            sources = dict(ir.meta.sources)
            self.assertEqual(sources["vdata"], "vpk")
            self.assertEqual(sources["events"], "vpk")
            self.assertEqual(sources["loc"], "none")
            self.assertIn("item_x", [entry.name for entry in ir.vdata])
            self.assertEqual([event.name for event in ir.events], ["evt_x"])


if __name__ == "__main__":
    unittest.main()
