"""PROTOTYPE / SPEC ONLY -- Fentanyl generator IR reference model.

Production code generation is required to be C++20. Nothing in this package is
the production generator, and nothing here is wired into ``just``/``regen``.

This package is additive: it reads existing sources/artifacts and writes only
its own reference manifest. It does not touch ``tools/gen_domain_sdk.py``
outputs or the SDK headers.

See ``PROTOTYPE.md`` (next to this file) for the C++20 port specification:
struct layout, dump/manifest JSON schemas and determinism rules.

Typical use (from the repository ``tools`` directory)::

    python -m fentanyl_codegen build
    python -m fentanyl_codegen check
    python -m fentanyl_codegen diff --manifest tools/fentanyl_codegen/manifest.json
"""

from __future__ import annotations

from .ir import (
    GENERATOR_NAME,
    GENERATOR_VERSION,
    IR_VERSION,
    MANIFEST_VERSION,
    ClassIR,
    DumpIR,
    EnumIR,
    EnumValueIR,
    EventIR,
    FieldIR,
    GlobalIR,
    LocTokenIR,
    MetaIR,
    ModuleIR,
    NetPropIR,
    VDataEntryIR,
    canonical_type,
    classify_build,
    fnv1a_32,
    module_stem,
)

__all__ = [
    "GENERATOR_NAME",
    "GENERATOR_VERSION",
    "IR_VERSION",
    "MANIFEST_VERSION",
    "ClassIR",
    "DumpIR",
    "EnumIR",
    "EnumValueIR",
    "EventIR",
    "FieldIR",
    "GlobalIR",
    "LocTokenIR",
    "MetaIR",
    "ModuleIR",
    "NetPropIR",
    "VDataEntryIR",
    "canonical_type",
    "classify_build",
    "fnv1a_32",
    "module_stem",
]
