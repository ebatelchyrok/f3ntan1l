#pragma once
// REFGATE NEGATIVE FIXTURE (G10math): hand-rolled armor formula in the style
// of the references (5 armor dialects, one wrong, П24). Must FAIL refgate.
namespace refgate::neg::g10math {
inline float ArmorMult(float armor) {
    return 1.0f - (0.06f * armor) / (1.0f + 0.06f * armor);
}
} // namespace refgate::neg::g10math
