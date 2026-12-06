#pragma once
#include <span>
// REFGATE NEGATIVE FIXTURE (G4): mutable view into internal storage; the
// caller can corrupt the next query (П13: hand-rolled last-seen stores).
// Must FAIL refgate.
namespace refgate::neg::g4 {
struct Ability {};
inline std::span<Ability> AllAbilities() {
    static Ability buf[8]{};
    return {buf, 8};
}
} // namespace refgate::neg::g4
