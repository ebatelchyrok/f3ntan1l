// SAM-113: compile-time probes for fn::reflect (aggregate reflection without
// macros, Boost.PFR technique on pure C++20).
//
// Positive half: every check is a static_assert, so a violation fails the
// //tests/... build in CI (same idiom as tests/static_typing.cpp for SAM-90
// and tests/sam86_consumer.cpp for SAM-86). Wired in through the
// `reflect_probe` target in tests/BUCK (no main, never linked alone).
//
// Covers the acceptance list: structs with 0, 1, 2, 63 and 64 fields;
// mixed field types (Distance/Duration units, fn:: container, nested
// aggregate, std::array and C array, enum, pointer); exact field names and
// counts; non-const ForEachField mutation in a constant expression; const
// ForEachField read-only traversal. Negative half: static_assert on
// !fn::Reflectable for a private-member struct, a union wrapper and a
// 65-field struct — each must be rejected, and any direct use of those types
// fails with the header's static_assert hint (what to fix). Base-class
// children stay unsupported but cannot be pinned here: forming Tie for them
// is a hard error on every conforming compiler, and C++20 offers no
// SFINAE-clean way to detect a base.
//
// Bitfields are intentionally NOT probed here: a bitfield member makes
// Tie's structured binding ill-formed, but the language gives no way to
// detect a bitfield generically, so no static_assert can name it. Misuse
// still fails compilation (inside TieAsTuple::Get), just without the custom
// hint; docs/fn_runtime.md lists bitfields as unsupported input.
#include <dota/units.hpp>
#include <fn/reflect.hpp>
#include <fn/strbuf.hpp>

#include <array>
#include <cstdint>
#include <string_view>
#include <tuple>
#include <type_traits>

namespace {

// 0 / 1 / 2 fields.
struct ReflectEmpty {};
struct ReflectOne {
  int only;
};
struct ReflectTwo {
  int x;
  float y;
};

// 63 fields: one declaration per row, eight declarators each.
struct ReflectS63 {
  int f00, f01, f02, f03, f04, f05, f06, f07;
  int f08, f09, f10, f11, f12, f13, f14, f15;
  int f16, f17, f18, f19, f20, f21, f22, f23;
  int f24, f25, f26, f27, f28, f29, f30, f31;
  int f32, f33, f34, f35, f36, f37, f38, f39;
  int f40, f41, f42, f43, f44, f45, f46, f47;
  int f48, f49, f50, f51, f52, f53, f54, f55;
  int f56, f57, f58, f59, f60, f61, f62;
};

// 64 fields: the supported maximum.
struct ReflectS64 {
  int f00, f01, f02, f03, f04, f05, f06, f07;
  int f08, f09, f10, f11, f12, f13, f14, f15;
  int f16, f17, f18, f19, f20, f21, f22, f23;
  int f24, f25, f26, f27, f28, f29, f30, f31;
  int f32, f33, f34, f35, f36, f37, f38, f39;
  int f40, f41, f42, f43, f44, f45, f46, f47;
  int f48, f49, f50, f51, f52, f53, f54, f55;
  int f56, f57, f58, f59, f60, f61, f62, f63;
};

// Mixed field types: scalars, units, containers, nested aggregate, arrays.
struct ReflectInner {
  int a;
  float b;
};

enum class ReflectMode : uint8_t { Off, On };

struct ReflectMixed {
  int count;                    // 0
  float ratio;                  // 1
  ::dota::Distance dist;        // 2
  ::dota::Duration dur;         // 3
  std::array<int, 4> lut;       // 4
  int fixed[3];                 // 5
  ReflectInner inner;           // 6
  ::fn::StrBuf<32> tag;         // 7
  ReflectMode mode;             // 8
  int* ptr;                     // 9
};

// Negative shapes: private member, union, 65 fields. Any USE of these
// (FieldCount/Tie/FieldName/ForEachField) fails at the header's
// static_assert hint ("must be an aggregate struct with public fields only:
// ...", see FieldCountOf/Tie/NameOf in sdk/include/fn/reflect.hpp); the
// asserts below pin the concept side of the same contract. Base classes stay
// unsupported (a public base counts as one aggregate element in both the
// probe and the bindings) but cannot be asserted here: forming Tie for such
// a type is a hard error, not a substitution failure. Bitfields stay out of
// this file (see above).
struct ReflectPrivate {
  int a;

 private:
  int b;
};
union ReflectUnion {
  int a;
  float b;
};
struct ReflectBig {
  int f00, f01, f02, f03, f04, f05, f06, f07;
  int f08, f09, f10, f11, f12, f13, f14, f15;
  int f16, f17, f18, f19, f20, f21, f22, f23;
  int f24, f25, f26, f27, f28, f29, f30, f31;
  int f32, f33, f34, f35, f36, f37, f38, f39;
  int f40, f41, f42, f43, f44, f45, f46, f47;
  int f48, f49, f50, f51, f52, f53, f54, f55;
  int f56, f57, f58, f59, f60, f61, f62, f63;
  int f64;
};

// --- Field counts ---------------------------------------------------------
static_assert(::fn::reflect::FieldCount<ReflectEmpty> == 0u);
static_assert(::fn::reflect::FieldCount<ReflectOne> == 1u);
static_assert(::fn::reflect::FieldCount<ReflectTwo> == 2u);
static_assert(::fn::reflect::FieldCount<ReflectS63> == 63u);
static_assert(::fn::reflect::FieldCount<ReflectS64> == 64u);
static_assert(::fn::reflect::FieldCount<ReflectMixed> == 10u);
// cv-qualified spellings see the same count.
static_assert(::fn::reflect::FieldCount<const ReflectTwo> == 2u);

// --- Reflectable concept ---------------------------------------------------
static_assert(::fn::Reflectable<ReflectEmpty>);
static_assert(::fn::Reflectable<ReflectOne>);
static_assert(::fn::Reflectable<ReflectTwo>);
static_assert(::fn::Reflectable<ReflectS63>);
static_assert(::fn::Reflectable<ReflectS64>);
static_assert(::fn::Reflectable<ReflectMixed>);
static_assert(::fn::Reflectable<const ReflectTwo>);
static_assert(!::fn::Reflectable<ReflectPrivate>);
static_assert(!::fn::Reflectable<ReflectUnion>);
static_assert(!::fn::Reflectable<ReflectBig>);
static_assert(!::fn::Reflectable<int>);

// --- Field names -----------------------------------------------------------
static_assert(::fn::reflect::FieldName<ReflectOne, 0> == "only");
static_assert(::fn::reflect::FieldName<ReflectTwo, 0> == "x");
static_assert(::fn::reflect::FieldName<ReflectTwo, 1> == "y");
static_assert(::fn::reflect::FieldName<ReflectS63, 0> == "f00");
static_assert(::fn::reflect::FieldName<ReflectS63, 62> == "f62");
static_assert(::fn::reflect::FieldName<ReflectS64, 0> == "f00");
static_assert(::fn::reflect::FieldName<ReflectS64, 37> == "f37");
static_assert(::fn::reflect::FieldName<ReflectS64, 63> == "f63");
static_assert(::fn::reflect::FieldName<ReflectMixed, 0> == "count");
static_assert(::fn::reflect::FieldName<ReflectMixed, 1> == "ratio");
static_assert(::fn::reflect::FieldName<ReflectMixed, 2> == "dist");
static_assert(::fn::reflect::FieldName<ReflectMixed, 3> == "dur");
static_assert(::fn::reflect::FieldName<ReflectMixed, 4> == "lut");
static_assert(::fn::reflect::FieldName<ReflectMixed, 5> == "fixed");
static_assert(::fn::reflect::FieldName<ReflectMixed, 6> == "inner");
static_assert(::fn::reflect::FieldName<ReflectMixed, 7> == "tag");
static_assert(::fn::reflect::FieldName<ReflectMixed, 8> == "mode");
static_assert(::fn::reflect::FieldName<ReflectMixed, 9> == "ptr");

// --- Tie: declaration order; elements are references to the fields ---------
static_assert(std::is_same_v<
              std::tuple_element_t<0, decltype(::fn::reflect::Tie(
                                             std::declval<ReflectTwo&>()))>,
              int&>);
static_assert(std::is_same_v<
              std::tuple_element_t<1, decltype(::fn::reflect::Tie(
                                             std::declval<ReflectTwo&>()))>,
              float&>);
static_assert(std::tuple_size_v<decltype(::fn::reflect::Tie(
    std::declval<ReflectS64&>()))> == 64u);

// --- ForEachField: non-const version mutates, in order ----------------------
constexpr bool ReflectProbeMutate() {
  ReflectTwo t{1, 2.0f};
  int n = 0;
  ::fn::reflect::ForEachField(t, [&](std::string_view name, auto& field) {
    if (n == 0 && name != "x")
      return;
    if (n == 1 && name != "y")
      return;
    field += 10;
    ++n;
  });
  return n == 2 && t.x == 11 && t.y == 12.0f;
}
static_assert(ReflectProbeMutate(), "ForEachField must visit in order");

// --- ForEachField: const version only reads --------------------------------
constexpr bool ReflectProbeConst() {
  const ReflectTwo t{3, 4.0f};
  int n = 0;
  float sum = 0.0f;
  ::fn::reflect::ForEachField(t, [&](std::string_view, const auto& field) {
    sum += static_cast<float>(field);
    ++n;
  });
  return n == 2 && sum == 7.0f;
}
static_assert(ReflectProbeConst(), "const ForEachField must read all fields");

// Const traversal over the mixed struct visits every field exactly once.
constexpr bool ReflectProbeMixedConst() {
  const ReflectMixed m{};
  int n = 0;
  ::fn::reflect::ForEachField(m, [&](std::string_view, const auto&) { ++n; });
  return n == 10;
}
static_assert(ReflectProbeMixedConst());

}  // namespace
