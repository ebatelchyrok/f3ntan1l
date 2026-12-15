// SAM-146: fn::Match over a hero with two handlers for the same hero type
// must not compile: one branch per hero keeps dispatch unambiguous.
// EXPECT: [SAM146-E04]
#include "dota/hero_base.hpp"
#include "dota/heroes/lion.hpp"

int Sam146E27DuplicateHero(::dota::CHero hero) noexcept {
    return ::fn::Match(hero, [](::dota::heroes::Lion) { return 1; },
                       [](const ::dota::heroes::Lion &) { return 2; },
                       [](::dota::CHero) { return 0; });
}
