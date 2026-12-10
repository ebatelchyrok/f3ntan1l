// SAM-86: consumer-TU probe — dota/shapes.hpp and fn/persist.hpp must compile
// standalone (not only via dota/omni.hpp). No main, never linked alone:
// every check is a static_assert, so a violation fails the //tests/... build
// in CI (same idiom as tests/static_typing.cpp for SAM-90).
#include <dota/shapes.hpp>
#include <fn/persist.hpp>

// Blocker 1 regression: Intersects(Line, Line) must instantiate in a TU that
// sees only shapes.hpp (the b.x/b.y typo broke every such TU).
static_assert(::dota::math::Intersects(
                  ::dota::math::Line{{0.0f, 0.0f}, {2.0f, 2.0f}, 0.0f},
                  ::dota::math::Line{{0.0f, 2.0f}, {2.0f, 0.0f}, 0.0f}),
              "crossing centerlines intersect");
static_assert(!::dota::math::Intersects(
                  ::dota::math::Line{{0.0f, 0.0f}, {1.0f, 0.0f}, 0.0f},
                  ::dota::math::Line{{0.0f, 1.0f}, {1.0f, 1.0f}, 0.0f}),
              "parallel centerlines never intersect");

// Blocker 2 regression: the typed persist roundtrip must stay a constant
// expression in a TU that sees only persist.hpp (different Store params than
// the header's own proof, so the template itself is pinned, not one instance).
static_assert(::fn::PersistKey("sam86.consumer") ==
                  ::fn::Fnv1a32("sam86.consumer"),
              "fn::PersistKey is FNV-1a");
constexpr bool Sam86ConsumerRoundtrip() {
  ::fn::Store<2, 16> s;
  const uint32_t k = ::fn::PersistKey("sam86.consumer");
  if (!s.Put(k, 1u, 600.0f))
    return false;
  float v = 0.0f;
  if (!s.Get(k, 1u, v) || v != 600.0f)
    return false;
  return s.Remove(k) && s.Size() == 0u;
}
static_assert(Sam86ConsumerRoundtrip(), "fn::Store constexpr roundtrip");
