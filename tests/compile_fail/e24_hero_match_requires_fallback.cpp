// SAM-146: fn::Match over a hero without the mandatory CHero fallback must
// not compile: an unhandled hero would silently fall through instead of
// taking a deliberate branch.
// EXPECT: [SAM146-E01]
#include "dota/hero_base.hpp"
#include "dota/heroes/lion.hpp"
#include "dota/heroes/tinker.hpp"

int Sam146E24MissingFallback(::dota::CHero hero) noexcept {
    return ::fn::Match(hero, [](::dota::heroes::Lion) { return 1; },
                       [](::dota::heroes::Tinker) { return 2; });
}
