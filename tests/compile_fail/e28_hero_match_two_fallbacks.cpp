// SAM-146: fn::Match over a hero with two CHero fallbacks must not compile:
// exactly one fallback owns the unmatched heroes.
// EXPECT: [SAM146-E01]
#include "dota/hero_base.hpp"
#include "dota/heroes/lion.hpp"

int Sam146E28TwoFallbacks(::dota::CHero hero) noexcept {
    return ::fn::Match(hero, [](::dota::heroes::Lion) { return 1; },
                       [](::dota::CHero) { return 0; },
                       [](const ::dota::CHero &) { return -1; });
}
