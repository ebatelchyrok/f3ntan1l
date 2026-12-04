#include "fentanyl/codegen/ir.hpp"

// Non-I/O parts of the IR contract: canonical type classification, module build
// classification and enum/flag spellings. Kept in one TU so every stage agrees
// on what an engine spelling means.

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <utility>

namespace fentanyl::codegen {
namespace {

struct TypeMapping {
  std::string_view name;
  std::string_view cpp;
  std::int32_t size;
};

// Engine schema spelling -> (SDK canonical C++ type, SDK sizeof). Verified
// against dezlock-dump/src/import-schema.cpp RICH_TYPES and PRIMITIVE_MAP.
constexpr TypeMapping kRichTypes[] = {
    {"Vector", "Vec3", 12},
    {"VectorWS", "Vec3", 12},
    {"QAngle", "QAngle", 12},
    {"Color", "Color", 4},
    {"Vector2D", "Vec2", 8},
    {"Vector4D", "Vec4", 16},
};

constexpr TypeMapping kEnginePrimitives[] = {
    {"bool", "bool", 1},
    {"int8", "int8_t", 1},
    {"uint8", "uint8_t", 1},
    {"int16", "int16_t", 2},
    {"uint16", "uint16_t", 2},
    {"int32", "int32_t", 4},
    {"uint32", "uint32_t", 4},
    {"int64", "int64_t", 8},
    {"uint64", "uint64_t", 8},
    {"float32", "float", 4},
    {"float", "float", 4},
    {"float64", "double", 8},
};

// Scalar aliases from import-schema.cpp ALIAS_TABLE (non-empty cpp, not arrays,
// not pointers). Alias -> concrete width is data from the project's own dumper.
constexpr TypeMapping kAliasScalarTypes[] = {
    {"CUtlStringToken", "uint32_t", 4},
    {"GameTime_t", "float", 4},
    {"GameTick_t", "int32_t", 4},
    {"AnimationTimeFloat", "float", 4},
    {"AttachmentHandle_t", "uint8_t", 1},
    {"CAnimParamHandle", "uint16_t", 2},
    {"ModelConfigHandle_t", "uint16_t", 2},
    {"HitGroup_t", "int32_t", 4},
    {"RenderPrimitiveType_t", "int32_t", 4},
    {"MoveType_t", "uint8_t", 1},
    {"MoveCollide_t", "uint8_t", 1},
    {"SolidType_t", "uint8_t", 1},
    {"SurroundingBoundsType_t", "uint8_t", 1},
    {"RenderMode_t", "uint8_t", 1},
    {"RenderFx_t", "uint8_t", 1},
    {"EntityDisolveType_t", "int32_t", 4},
    {"NPC_STATE", "int32_t", 4},
    {"Hull_t", "int32_t", 4},
    {"Activity", "int32_t", 4},
    {"AnimValueSource", "int32_t", 4},
    {"AnimParamID", "uint32_t", 4},
    {"AnimScriptHandle", "uint16_t", 2},
    {"AnimNodeID", "uint32_t", 4},
    {"AnimNodeOutputID", "uint32_t", 4},
    {"AnimStateID", "uint32_t", 4},
    {"AnimComponentID", "uint32_t", 4},
    {"AnimTagID", "uint32_t", 4},
    {"BlendKeyType", "int32_t", 4},
    {"BinaryNodeTiming", "int32_t", 4},
    {"BinaryNodeChildOption", "int32_t", 4},
    {"DampingSpeedFunction", "int32_t", 4},
    {"HeroID_t", "int32_t", 4},
    {"HSequence", "int32_t", 4},
    {"CPlayerSlot", "int32_t", 4},
    {"WorldGroupId_t", "int32_t", 4},
    {"PulseDocNodeID_t", "int32_t", 4},
    {"PulseRuntimeChunkIndex_t", "int32_t", 4},
    {"ParticleTraceSet_t", "int32_t", 4},
    {"ParticleColorBlendType_t", "int32_t", 4},
    {"EventTypeSelection_t", "int32_t", 4},
    {"ThreeState_t", "int32_t", 4},
    {"ParticleAttachment_t", "int32_t", 4},
    {"EModifierValue", "int32_t", 4},
    {"ParticleOutputBlendMode_t", "int32_t", 4},
    {"Detail2Combo_t", "int32_t", 4},
    {"ParticleFalloffFunction_t", "int32_t", 4},
    {"ParticleHitboxBiasType_t", "int32_t", 4},
    {"ParticleEndcapMode_t", "int32_t", 4},
    {"ParticleLightingQuality_t", "int32_t", 4},
    {"ParticleSelection_t", "int32_t", 4},
    {"SpriteCardPerParticleScale_t", "int32_t", 4},
    {"ParticleAlphaReferenceType_t", "int32_t", 4},
    {"ParticleSequenceCropOverride_t", "int32_t", 4},
    {"ParticleLightTypeChoiceList_t", "int32_t", 4},
    {"ParticleDepthFeatheringMode_t", "int32_t", 4},
    {"ParticleFogType_t", "int32_t", 4},
    {"ParticleOmni2LightTypeChoiceList_t", "int32_t", 4},
    {"ParticleSortingChoiceList_t", "int32_t", 4},
    {"ParticleOrientationChoiceList_t", "int32_t", 4},
    {"TextureRepetitionMode_t", "int32_t", 4},
    {"SpriteCardShaderType_t", "int32_t", 4},
    {"ParticleDirectionNoiseType_t", "int32_t", 4},
    {"ParticleRotationLockType_t", "int32_t", 4},
    {"ParticlePostProcessPriorityGroup_t", "int32_t", 4},
    {"InheritableBoolType_t", "int32_t", 4},
    {"ClosestPointTestType_t", "int32_t", 4},
    {"ParticleColorBlendMode_t", "int32_t", 4},
    {"ParticleTopology_t", "int32_t", 4},
    {"PFuncVisualizationType_t", "int32_t", 4},
    {"ParticleVRHandChoiceList_t", "int32_t", 4},
    {"StandardLightingAttenuationStyle_t", "int32_t", 4},
    {"SnapshotIndexType_t", "int32_t", 4},
    {"PFNoiseType_t", "int32_t", 4},
    {"PFNoiseTurbulence_t", "int32_t", 4},
    {"PFNoiseModifier_t", "int32_t", 4},
    {"AnimVRHandMotionRange_t", "int32_t", 4},
    {"AnimVRFinger_t", "int32_t", 4},
    {"IKSolverType", "int32_t", 4},
    {"IKTargetSource", "int32_t", 4},
    {"JiggleBoneSimSpace", "int32_t", 4},
    {"AnimPoseControl", "int32_t", 4},
    {"FacingMode", "int32_t", 4},
    {"FieldNetworkOption", "int32_t", 4},
    {"StanceOverrideMode", "int32_t", 4},
    {"AimMatrixBlendMode", "int32_t", 4},
    {"SolveIKChainAnimNodeDebugSetting", "int32_t", 4},
    {"AnimNodeNetworkMode", "int32_t", 4},
    {"ChoiceMethod", "int32_t", 4},
    {"ChoiceBlendMethod", "int32_t", 4},
    {"ChoiceChangeMethod", "int32_t", 4},
    {"FootFallTagFoot_t", "int32_t", 4},
    {"MatterialAttributeTagType_t", "int32_t", 4},
    {"FootPinningTimingSource", "int32_t", 4},
    {"StepPhase", "int32_t", 4},
    {"FootLockSubVisualization", "int32_t", 4},
    {"ResetCycleOption", "int32_t", 4},
    {"IkEndEffectorType", "int32_t", 4},
    {"IkTargetType", "int32_t", 4},
    {"Comparison_t", "int32_t", 4},
    {"ComparisonValueType", "int32_t", 4},
    {"ConditionLogicOp", "int32_t", 4},
    {"EDemoBoneSelectionMode", "int32_t", 4},
    {"StateActionBehavior", "int32_t", 4},
    {"SeqPoseSetting_t", "int32_t", 4},
    {"StateComparisonValueType", "int32_t", 4},
    {"SelectionSource_t", "int32_t", 4},
    {"MoodType_t", "int32_t", 4},
    {"AnimParamButton_t", "int32_t", 4},
    {"AnimParamNetworkSetting", "int32_t", 4},
};

template <std::size_t N>
const TypeMapping *FindMapping(const TypeMapping (&table)[N],
                               std::string_view name) {
  for (const TypeMapping &mapping : table) {
    if (mapping.name == name) {
      return &mapping;
    }
  }
  return nullptr;
}

std::string_view TrimAscii(std::string_view text) {
  const auto is_space = [](char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' ||
           c == '\v';
  };
  std::size_t begin = 0;
  std::size_t end = text.size();
  while (begin < end && is_space(text[begin])) {
    ++begin;
  }
  while (end > begin && is_space(text[end - 1])) {
    --end;
  }
  return text.substr(begin, end - begin);
}

bool IsDigit(char c) { return c >= '0' && c <= '9'; }

// Python `_CHAR_ARRAY_RE` = ^char\[(\d+)\]$
bool ParseCharArray(std::string_view name, std::int32_t &count) {
  constexpr std::string_view kPrefix = "char[";
  if (!name.starts_with(kPrefix) || !name.ends_with(']')) {
    return false;
  }
  const std::string_view digits =
      name.substr(kPrefix.size(), name.size() - kPrefix.size() - 1);
  if (digits.empty()) {
    return false;
  }
  std::int64_t value = 0;
  for (const char c : digits) {
    if (!IsDigit(c)) {
      return false;
    }
    value = value * 10 + (c - '0');
    if (value > 0x7FFFFFFF) {
      return false;
    }
  }
  count = static_cast<std::int32_t>(value);
  return true;
}

bool IsCHandleBase(std::string_view base) {
  return base.starts_with("CHandle<") || base == "CEntityHandle";
}

bool IsStringCarrierBase(std::string_view base) {
  // Mirror-verified: dezlock records these element spellings as void*
  // (FIELD_ARRAY(m_x, void*, N)), so the SDK sees uintptr_t elements.
  return base == "CUtlString" || base == "CUtlSymbol" ||
         base == "CUtlSymbolLarge" || base == "CUtlSymbolToken";
}

bool IsFixedArrayBaseChar(char c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         (c >= '0' && c <= '9') || c == '_' || c == ':' || c == '<' ||
         c == '>' || c == ',' || c == ' ';
}

// Trailing [N] groups, multiplied: Foo[8][4] -> base=Foo, count=32.
// Mirrors the reference generator, which reads the same shape from the
// dump comment (`// CHandle< CBaseEntity >[8][4] (128)`), because the
// type spelling itself carries every dimension.
bool ParseFixedArray(std::string_view name, std::string_view &base,
                     std::int32_t &count) {
  const std::size_t first = name.find('[');
  if (first == std::string_view::npos || first == 0) {
    return false;
  }
  const std::string_view candidate = name.substr(0, first);
  const char first_ch = candidate.front();
  if (!((first_ch >= 'A' && first_ch <= 'Z') || (first_ch >= 'a' && first_ch <= 'z') ||
      first_ch == '_')) {
    return false;
  }
  for (const char c : candidate) {
    if (!IsFixedArrayBaseChar(c)) {
      return false;
    }
  }
  std::int64_t total = 1;
  std::size_t groups = 0;
  std::size_t pos = first;
  while (pos < name.size()) {
    if (name[pos] != '[') {
      return false;
    }
    ++pos;
    std::size_t close = pos;
    while (close < name.size() && IsDigit(name[close])) {
      ++close;
    }
    if (close == pos || close >= name.size() || name[close] != ']') {
      return false;
    }
    std::int64_t value = 0;
    for (std::size_t i = pos; i < close; ++i) {
      value = value * 10 + (name[i] - '0');
      if (value > 0x7FFFFFFF) {
        return false;
      }
    }
    if (value != 0 && total > 0x7FFFFFFF / value) {
      return false;
    }
    total *= value;
    ++groups;
    pos = close + 1;
  }
  if (groups > 1 && !IsCHandleBase(candidate)) {
    return false;
  }
  base = candidate;
  count = static_cast<std::int32_t>(total);
  return true;
}

CanonicalType MakeType(TypeKind kind, std::string_view cpp, std::int32_t size) {
  CanonicalType type;
  type.kind = kind;
  type.cpp = std::string(cpp);
  type.size = size;
  return type;
}

} // namespace

const char *ToString(TypeKind kind) noexcept {
  switch (kind) {
  case TypeKind::Empty:
    return "empty";
  case TypeKind::Primitive:
    return "primitive";
  case TypeKind::Rich:
    return "rich";
  case TypeKind::Alias:
    return "alias";
  case TypeKind::Handle:
    return "handle";
  case TypeKind::Pointer:
    return "pointer";
  case TypeKind::Bitfield:
    return "bitfield";
  case TypeKind::Array:
    return "array";
  case TypeKind::Template:
    return "template";
  case TypeKind::Enum:
    return "enum";
  case TypeKind::Unknown:
    break;
  }
  return "unknown";
}

const char *ToString(GlobalKind kind) noexcept {
  switch (kind) {
  case GlobalKind::Static:
    return "static";
  case GlobalKind::Pointer:
    return "pointer";
  case GlobalKind::Pattern:
    break;
  }
  return "pattern";
}

const char *ToString(ModuleBuild build) noexcept {
  switch (build) {
  case ModuleBuild::Client:
    return "client";
  case ModuleBuild::Server:
    return "server";
  case ModuleBuild::Engine:
    return "engine";
  case ModuleBuild::External:
    break;
  }
  return "external";
}

std::string ModuleStem(const std::string &name) {
  std::string stem;
  stem.reserve(name.size());
  for (const char c : TrimAscii(name)) {
    stem.push_back(
        static_cast<char>((c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c));
  }
  if (stem.size() >= 4 && stem.compare(stem.size() - 4, 4, ".dll") == 0) {
    stem.resize(stem.size() - 4);
  }
  return stem;
}

ModuleBuild ClassifyBuild(const std::string &module_name,
                          const std::map<std::string, bool> &engine_modules) {
  const std::string stem = ModuleStem(module_name);
  if (stem == "client") {
    return ModuleBuild::Client;
  }
  if (stem == "server") {
    return ModuleBuild::Server;
  }
  if (engine_modules.find(stem) != engine_modules.end()) {
    return ModuleBuild::Engine;
  }
  return ModuleBuild::External;
}

CanonicalType
ClassifyType(const std::string &type_name,
             const std::map<std::string, std::int32_t> &enum_sizes) {
  const std::string_view name = TrimAscii(type_name);
  if (name.empty()) {
    return MakeType(TypeKind::Empty, {}, -1);
  }
  if (const TypeMapping *mapping = FindMapping(kRichTypes, name)) {
    return MakeType(TypeKind::Rich, mapping->cpp, mapping->size);
  }
  if (const TypeMapping *mapping = FindMapping(kEnginePrimitives, name)) {
    return MakeType(TypeKind::Primitive, mapping->cpp, mapping->size);
  }
  if (const TypeMapping *mapping = FindMapping(kAliasScalarTypes, name)) {
    return MakeType(TypeKind::Alias, mapping->cpp, mapping->size);
  }
  if (name.ends_with('*')) {
    // Any pointer spelling becomes uintptr_t, mirroring the reference
    // pipeline: dezlock already canonicalizes raw dump spellings to void*
    // in the mirror headers Python reads (FIELD_PTR(m_x, void*)), so the
    // raw spelling must not leak extra/missing rows.
    return MakeType(TypeKind::Pointer, "uintptr_t", 8);
  }
  if (name.starts_with("bitfield:")) {
    return MakeType(TypeKind::Bitfield, {}, -1);
  }
  std::int32_t count = 0;
  if (ParseCharArray(name, count)) {
    CanonicalType type = MakeType(TypeKind::Array, {}, -1);
    type.cpp = "char[" + std::to_string(count) + "]";
    type.size = count;
    type.elements.push_back(MakeType(TypeKind::Primitive, "char", 1));
    type.count = count;
    return type;
  }
  std::string_view base;
  if (ParseFixedArray(name, base, count)) {
    CanonicalType element = ClassifyType(std::string(base), enum_sizes);
    if (element.kind == TypeKind::Unknown && IsStringCarrierBase(base)) {
      element = MakeType(TypeKind::Pointer, "uintptr_t", 8);
    }
    CanonicalType type = MakeType(TypeKind::Array, {}, -1);
    if (element.size > 0) {
      type.size = element.size * count;
    }
    if (!element.cpp.empty()) {
      type.cpp = element.cpp + "[" + std::to_string(count) + "]";
    }
    type.elements.push_back(std::move(element));
    type.count = count;
    return type;
  }
  if (name.starts_with("CHandle<") || name.starts_with("CEntityHandle")) {
    // Project Handle is the 8-byte SDK value type; plain handles (no array
    // brackets) stay scalar here. Array forms are classified above.
    return MakeType(TypeKind::Handle, "Handle", 8);
  }
  if (name.find('<') != std::string_view::npos) {
    // CUtlVector<...>, CNetworkUtlVectorBase<...>, CUtlOrderedMap<...>, ...
    // Record the shape without pretending it is a scalar.
    return MakeType(TypeKind::Template, {}, -1);
  }
  const auto enum_it = enum_sizes.find(std::string(name));
  if (enum_it != enum_sizes.end()) {
    const std::int32_t size = enum_it->second;
    std::string_view cpp;
    switch (size) {
    case 1:
      cpp = "uint8_t";
      break;
    case 2:
      cpp = "int16_t";
      break;
    case 4:
      cpp = "int32_t";
      break;
    case 8:
      cpp = "int64_t";
      break;
    default:
      break;
    }
    if (!cpp.empty()) {
      return MakeType(TypeKind::Enum, cpp, size);
    }
  }
  return MakeType(TypeKind::Unknown, {}, -1);
}

} // namespace fentanyl::codegen
