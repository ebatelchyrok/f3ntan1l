#!/usr/bin/env python3
"""PROTOTYPE / SPEC ONLY -- canonical, immutable IR for the Fentanyl generator.

Production code generation is required to be C++20. This Python package is the
executable reference model of the IR contract (data shapes, source precedence,
normalization rules, deterministic manifest v2). It is deliberately *not* wired
into ``just``/``regen`` and does not emit SDK headers. See ``PROTOTYPE.md`` for
the C++20 port spec.

The IR is the single snapshot a later generator stage consumes:

* schema modules/classes/fields/enums/globals/netprops from a dezlock dump
  (``_all-modules.json``) or, when no dump is present on the machine, from
  the committed internal-SDK headers;
* VPK-derived gameplay tables (items/abilities/heroes/units/ability ids),
  game events and localization tokens.

Nothing here guesses an engine offset: values keep the spelling the dump or
VPK gave them, plus an explicitly classified :class:`CanonicalType` so later
stages decide once instead of re-parsing strings.

Every identifier is also hashed with FNV-1a 32-bit, matching
``tools/schema_manifest.py`` and ``dota::Hash32`` (COFF-safe domain ids).
"""

from __future__ import annotations

import re
from dataclasses import dataclass
from typing import Final

IR_VERSION: Final[int] = 1
MANIFEST_VERSION: Final[int] = 2
GENERATOR_NAME: Final[str] = "fentanyl_codegen"
GENERATOR_VERSION: Final[str] = "0.1.0"

FNV1A_OFFSET_BASIS: Final[int] = 2166136261
FNV1A_PRIME: Final[int] = 16777619
_U32_MASK: Final[int] = 0xFFFFFFFF

#: Canonical source labels recorded in ``meta.sources`` / manifest ``sources``.
SOURCE_CATEGORIES: Final[tuple[str, ...]] = (
    "schema",
    "netprops",
    "globals",
    "interfaces",
    "vdata",
    "events",
    "loc",
)


def fnv1a_32(text: str) -> int:
    """FNV-1a 32-bit over UTF-8 bytes (project hash, not a new one)."""
    h = FNV1A_OFFSET_BASIS
    for byte in text.encode("utf-8"):
        h ^= byte
        h = (h * FNV1A_PRIME) & _U32_MASK
    return h


# ---------------------------------------------------------------------------
# Canonical types
# ---------------------------------------------------------------------------


@dataclass(frozen=True, slots=True)
class CanonicalType:
    """Normalized field type.

    ``kind`` is one of ``empty/primitive/rich/alias/handle/pointer/bitfield/
    array/template/enum/unknown``. ``cpp`` is the project's canonical C++ type
    when the dump/VPK wording maps unambiguously (``""`` otherwise, never a
    guessed type). ``size`` is the canonical SDK size in bytes (-1 unknown);
    the dump's own wire size stays on :class:`FieldIR`.
    """

    kind: str
    cpp: str = ""
    size: int = -1
    element: CanonicalType | None = None
    count: int = 0


CANONICAL_EMPTY: Final[CanonicalType] = CanonicalType("empty")
CANONICAL_UNKNOWN: Final[CanonicalType] = CanonicalType("unknown")

# Engine schema spelling -> (SDK canonical C++ type, SDK sizeof).
# Verified against dezlock-dump/src/import-schema.cpp RICH_TYPES and
# PRIMITIVE_MAP; the C++-side values are the SDK types this project compiles.
RICH_TYPES: Final[dict[str, tuple[str, int]]] = {
    "Vector": ("Vec3", 12),
    "VectorWS": ("Vec3", 12),
    "QAngle": ("QAngle", 12),
    "Color": ("Color", 4),
    "Vector2D": ("Vec2", 8),
    "Vector4D": ("Vec4", 16),
}

ENGINE_PRIMITIVES: Final[dict[str, tuple[str, int]]] = {
    "bool": ("bool", 1),
    "int8": ("int8_t", 1),
    "uint8": ("uint8_t", 1),
    "int16": ("int16_t", 2),
    "uint16": ("uint16_t", 2),
    "int32": ("int32_t", 4),
    "uint32": ("uint32_t", 4),
    "int64": ("int64_t", 8),
    "uint64": ("uint64_t", 8),
    "float32": ("float", 4),
    "float": ("float", 4),
    "float64": ("double", 8),
}

# Scalar aliases from import-schema.cpp ALIAS_TABLE (cpp type is non-empty,
# not an array and not a pointer). Alias -> concrete width is data from the
# project's own dumper, not an invented re-typing.
ALIAS_SCALAR_TYPES: Final[dict[str, tuple[str, int]]] = {
    "CUtlStringToken": ("uint32_t", 4),
    "GameTime_t": ("float", 4),
    "GameTick_t": ("int32_t", 4),
    "AnimationTimeFloat": ("float", 4),
    "AttachmentHandle_t": ("uint8_t", 1),
    "CAnimParamHandle": ("uint16_t", 2),
    "ModelConfigHandle_t": ("uint16_t", 2),
    "HitGroup_t": ("int32_t", 4),
    "RenderPrimitiveType_t": ("int32_t", 4),
    "MoveType_t": ("uint8_t", 1),
    "MoveCollide_t": ("uint8_t", 1),
    "SolidType_t": ("uint8_t", 1),
    "SurroundingBoundsType_t": ("uint8_t", 1),
    "RenderMode_t": ("uint8_t", 1),
    "RenderFx_t": ("uint8_t", 1),
    "EntityDisolveType_t": ("int32_t", 4),
    "NPC_STATE": ("int32_t", 4),
    "Hull_t": ("int32_t", 4),
    "Activity": ("int32_t", 4),
    "AnimValueSource": ("int32_t", 4),
    "AnimParamID": ("uint32_t", 4),
    "AnimScriptHandle": ("uint16_t", 2),
    "AnimNodeID": ("uint32_t", 4),
    "AnimNodeOutputID": ("uint32_t", 4),
    "AnimStateID": ("uint32_t", 4),
    "AnimComponentID": ("uint32_t", 4),
    "AnimTagID": ("uint32_t", 4),
    "BlendKeyType": ("int32_t", 4),
    "BinaryNodeTiming": ("int32_t", 4),
    "BinaryNodeChildOption": ("int32_t", 4),
    "DampingSpeedFunction": ("int32_t", 4),
    "HeroID_t": ("int32_t", 4),
    "HSequence": ("int32_t", 4),
    "CPlayerSlot": ("int32_t", 4),
    "WorldGroupId_t": ("int32_t", 4),
    "PulseDocNodeID_t": ("int32_t", 4),
    "PulseRuntimeChunkIndex_t": ("int32_t", 4),
    "ParticleTraceSet_t": ("int32_t", 4),
    "ParticleColorBlendType_t": ("int32_t", 4),
    "EventTypeSelection_t": ("int32_t", 4),
    "ThreeState_t": ("int32_t", 4),
    "ParticleAttachment_t": ("int32_t", 4),
    "EModifierValue": ("int32_t", 4),
    "ParticleOutputBlendMode_t": ("int32_t", 4),
    "Detail2Combo_t": ("int32_t", 4),
    "ParticleFalloffFunction_t": ("int32_t", 4),
    "ParticleHitboxBiasType_t": ("int32_t", 4),
    "ParticleEndcapMode_t": ("int32_t", 4),
    "ParticleLightingQuality_t": ("int32_t", 4),
    "ParticleSelection_t": ("int32_t", 4),
    "SpriteCardPerParticleScale_t": ("int32_t", 4),
    "ParticleAlphaReferenceType_t": ("int32_t", 4),
    "ParticleSequenceCropOverride_t": ("int32_t", 4),
    "ParticleLightTypeChoiceList_t": ("int32_t", 4),
    "ParticleDepthFeatheringMode_t": ("int32_t", 4),
    "ParticleFogType_t": ("int32_t", 4),
    "ParticleOmni2LightTypeChoiceList_t": ("int32_t", 4),
    "ParticleSortingChoiceList_t": ("int32_t", 4),
    "ParticleOrientationChoiceList_t": ("int32_t", 4),
    "TextureRepetitionMode_t": ("int32_t", 4),
    "SpriteCardShaderType_t": ("int32_t", 4),
    "ParticleDirectionNoiseType_t": ("int32_t", 4),
    "ParticleRotationLockType_t": ("int32_t", 4),
    "ParticlePostProcessPriorityGroup_t": ("int32_t", 4),
    "InheritableBoolType_t": ("int32_t", 4),
    "ClosestPointTestType_t": ("int32_t", 4),
    "ParticleColorBlendMode_t": ("int32_t", 4),
    "ParticleTopology_t": ("int32_t", 4),
    "PFuncVisualizationType_t": ("int32_t", 4),
    "ParticleVRHandChoiceList_t": ("int32_t", 4),
    "StandardLightingAttenuationStyle_t": ("int32_t", 4),
    "SnapshotIndexType_t": ("int32_t", 4),
    "PFNoiseType_t": ("int32_t", 4),
    "PFNoiseTurbulence_t": ("int32_t", 4),
    "PFNoiseModifier_t": ("int32_t", 4),
    "AnimVRHandMotionRange_t": ("int32_t", 4),
    "AnimVRFinger_t": ("int32_t", 4),
    "IKSolverType": ("int32_t", 4),
    "IKTargetSource": ("int32_t", 4),
    "JiggleBoneSimSpace": ("int32_t", 4),
    "AnimPoseControl": ("int32_t", 4),
    "FacingMode": ("int32_t", 4),
    "FieldNetworkOption": ("int32_t", 4),
    "StanceOverrideMode": ("int32_t", 4),
    "AimMatrixBlendMode": ("int32_t", 4),
    "SolveIKChainAnimNodeDebugSetting": ("int32_t", 4),
    "AnimNodeNetworkMode": ("int32_t", 4),
    "ChoiceMethod": ("int32_t", 4),
    "ChoiceBlendMethod": ("int32_t", 4),
    "ChoiceChangeMethod": ("int32_t", 4),
    "FootFallTagFoot_t": ("int32_t", 4),
    "MatterialAttributeTagType_t": ("int32_t", 4),
    "FootPinningTimingSource": ("int32_t", 4),
    "StepPhase": ("int32_t", 4),
    "FootLockSubVisualization": ("int32_t", 4),
    "ResetCycleOption": ("int32_t", 4),
    "IkEndEffectorType": ("int32_t", 4),
    "IkTargetType": ("int32_t", 4),
    "Comparison_t": ("int32_t", 4),
    "ComparisonValueType": ("int32_t", 4),
    "ConditionLogicOp": ("int32_t", 4),
    "EDemoBoneSelectionMode": ("int32_t", 4),
    "StateActionBehavior": ("int32_t", 4),
    "SeqPoseSetting_t": ("int32_t", 4),
    "StateComparisonValueType": ("int32_t", 4),
    "SelectionSource_t": ("int32_t", 4),
    "MoodType_t": ("int32_t", 4),
    "AnimParamButton_t": ("int32_t", 4),
    "AnimParamNetworkSetting": ("int32_t", 4),
}

# import-schema.cpp enum_int_type(): enum width -> canonical C++ type.
ENUM_INT_TYPES: Final[dict[int, str]] = {
    1: "uint8_t",
    2: "int16_t",
    4: "int32_t",
    8: "int64_t",
}

_CHAR_ARRAY_RE = re.compile(r"^char\[(\d+)\]$")
_FIXED_ARRAY_RE = re.compile(r"^([A-Za-z_][A-Za-z0-9_:<>, ]*)\[(\d+)\]$")


def canonical_type(
    type_name: str, enum_sizes: dict[str, int] | None = None
) -> CanonicalType:
    """Classify a dump/VPK type spelling without inventing a C++ type.

    Resolution order mirrors dezlock-dump/src/import-schema.cpp: rich types,
    primitives, scalar aliases, handles, pointers, bitfields, fixed arrays,
    templates, enum names, else ``unknown`` (counted by the loader/normalizer).
    """
    name = (type_name or "").strip()
    if not name:
        return CANONICAL_EMPTY
    if name in RICH_TYPES:
        cpp, size = RICH_TYPES[name]
        return CanonicalType("rich", cpp, size)
    if name in ENGINE_PRIMITIVES:
        cpp, size = ENGINE_PRIMITIVES[name]
        return CanonicalType("primitive", cpp, size)
    if name in ALIAS_SCALAR_TYPES:
        cpp, size = ALIAS_SCALAR_TYPES[name]
        return CanonicalType("alias", cpp, size)
    if name.startswith("CHandle<") or name.startswith("CEntityHandle"):
        # Project Handle is the 8-byte SDK value type; the dump wire size (4)
        # stays in FieldIR.wire_size so readers can widen explicitly.
        return CanonicalType("handle", "Handle", 8)
    if name.endswith("*"):
        return CanonicalType("pointer", "uintptr_t", 8)
    if name.startswith("bitfield:"):
        return CanonicalType("bitfield")
    char_array = _CHAR_ARRAY_RE.match(name)
    if char_array:
        count = int(char_array.group(1))
        return CanonicalType(
            "array",
            f"char[{count}]",
            count,
            CanonicalType("primitive", "char", 1),
            count,
        )
    fixed = _FIXED_ARRAY_RE.match(name)
    if fixed and not fixed.group(1).endswith((">", "]")):
        base = canonical_type(fixed.group(1), enum_sizes)
        count = int(fixed.group(2))
        size = base.size * count if base.size > 0 else -1
        cpp = f"{base.cpp}[{count}]" if base.cpp else ""
        return CanonicalType("array", cpp, size, base, count)
    if "<" in name:
        # CUtlVector<...>, CNetworkUtlVectorBase<...>, CUtlOrderedMap<...>, ...
        # The dump names a container; P0 records the shape without pretending
        # it is a scalar. Later stages read containers through SDK helpers.
        return CanonicalType("template")
    if enum_sizes and name in enum_sizes:
        size = enum_sizes[name]
        cpp = ENUM_INT_TYPES.get(size)
        if cpp:
            return CanonicalType("enum", cpp, size)
    return CANONICAL_UNKNOWN


# ---------------------------------------------------------------------------
# Schema IR
# ---------------------------------------------------------------------------


@dataclass(frozen=True, slots=True)
class FieldIR:
    name: str
    hash: int
    type_name: str
    canonical: CanonicalType
    offset: int
    wire_size: int
    module: str
    class_name: str
    metadata: tuple[str, ...] = ()
    static: bool = False


@dataclass(frozen=True, slots=True)
class ClassIR:
    name: str
    hash: int
    module: str
    size: int = 0
    parent: str = ""
    inheritance: tuple[str, ...] = ()
    metadata: tuple[str, ...] = ()
    components: tuple[tuple[str, int], ...] = ()
    fields: tuple[FieldIR, ...] = ()
    static_fields: tuple[FieldIR, ...] = ()
    vtable_rva: int = 0
    vtable_functions: int = 0


@dataclass(frozen=True, slots=True)
class EnumValueIR:
    name: str
    hash: int
    value: int


@dataclass(frozen=True, slots=True)
class EnumIR:
    name: str
    hash: int
    module: str
    size: int = 0
    values: tuple[EnumValueIR, ...] = ()


@dataclass(frozen=True, slots=True)
class GlobalIR:
    name: str
    hash: int
    module: str
    # "static" | "pointer" (dump-discovered singleton) or "pattern"
    # (source2-dump/patterns.json resolver).
    kind: str = "pattern"
    rva: int = 0
    vtable_rva: int = 0
    has_schema: bool = False
    parent: str = ""
    function_count: int = 0


@dataclass(frozen=True, slots=True)
class NetPropIR:
    class_name: str
    class_hash: int
    field_name: str
    field_hash: int
    meta: str
    meta_hash: int


@dataclass(frozen=True, slots=True)
class ModuleIR:
    name: str
    build: str  # client | server | engine | external
    class_count: int = 0
    enum_count: int = 0
    field_count: int = 0
    vtable_count: int = 0
    global_count: int = 0
    interfaces: tuple[str, ...] = ()
    classes: tuple[ClassIR, ...] = ()


# ---------------------------------------------------------------------------
# VPK-derived IR
# ---------------------------------------------------------------------------


@dataclass(frozen=True, slots=True)
class VDataEntryIR:
    table: str  # items | abilities | heroes | units | ability_ids
    name: str
    hash: int
    fields: tuple[tuple[str, str], ...] = ()


@dataclass(frozen=True, slots=True)
class EventIR:
    name: str
    hash: int
    keys: tuple[tuple[str, str], ...] = ()  # (key name, gameevents type)


@dataclass(frozen=True, slots=True)
class LocTokenIR:
    token: str  # empty when reconstructed from the hash-only SDK header
    hash: int
    kind: int = 0  # 0=name, 1=description, 2=icon (gen_localization Kind)
    internal_hash: int = 0


# ---------------------------------------------------------------------------
# Root
# ---------------------------------------------------------------------------


@dataclass(frozen=True, slots=True)
class MetaIR:
    ir_version: int = IR_VERSION
    dump_timestamp: str = ""
    schema_dump_id: int = 0
    total_classes: int = 0
    total_enums: int = 0
    total_fields: int = 0
    total_static_fields: int = 0
    total_enumerators: int = 0
    sources: tuple[tuple[str, str], ...] = ()
    skips: tuple[tuple[str, int], ...] = ()


@dataclass(frozen=True, slots=True)
class DumpIR:
    meta: MetaIR = MetaIR()
    modules: tuple[ModuleIR, ...] = ()
    classes: tuple[ClassIR, ...] = ()
    fields: tuple[FieldIR, ...] = ()
    enums: tuple[EnumIR, ...] = ()
    globals: tuple[GlobalIR, ...] = ()
    netprops: tuple[NetPropIR, ...] = ()
    vdata: tuple[VDataEntryIR, ...] = ()
    events: tuple[EventIR, ...] = ()
    loc: tuple[LocTokenIR, ...] = ()


# ---------------------------------------------------------------------------
# Module naming / builds
# ---------------------------------------------------------------------------


def module_stem(name: str) -> str:
    """``client.dll`` -> ``client`` (dump and header spellings coexist)."""
    stem = name.strip().lower()
    if stem.endswith(".dll"):
        stem = stem[:-4]
    return stem


def classify_build(name: str, engine_modules: frozenset[str]) -> str:
    """Classify a dump module for the manifest's ``build`` column.

    ``engine_modules`` comes from the committed internal-SDK tree, so this
    stays data-driven: unknown DLLs (Steam/OS RTTI-only modules) are
    ``external``, never silently mixed with game modules.
    """
    stem = module_stem(name)
    if stem == "client":
        return "client"
    if stem == "server":
        return "server"
    if stem in engine_modules:
        return "engine"
    return "external"
