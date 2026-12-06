#pragma once
// REFGATE NEGATIVE FIXTURE (G1a): stringly-typed domain lookup in the style
// of the references (Umbrella GetAbility("tinker_laser")). Must FAIL refgate.
namespace refgate::neg::g1a {
struct CNPCFake {
    int GetAbility(const char *name) const;
};
} // namespace refgate::neg::g1a
