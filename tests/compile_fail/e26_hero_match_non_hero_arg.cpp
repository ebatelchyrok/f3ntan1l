// SAM-146: fn::Match over a hero with a non-hero handler argument (int)
// must not compile: only hero types with kHeroId or the CHero fallback
// are dispatchable.
// EXPECT: [SAM146-E03]
#include "dota/hero_base.hpp"
#include "dota/heroes/lion.hpp"

int Sam146E26NonHeroArg(::dota::CHero hero) noexcept {
    return ::fn::Match(hero, [](int) { return 1; },
                       [](::dota::CHero) { return 0; });
}
