#pragma once
// REFGATE NEGATIVE FIXTURE (G3b): null-as-error in the style of the
// references (cast returns nil, П8). Must FAIL refgate.
namespace refgate::neg::g3null {
struct Ability {};
inline const Ability *FindAbility(int slot) {
    if (slot < 0)
        return nullptr;
    return nullptr;
}
} // namespace refgate::neg::g3null
