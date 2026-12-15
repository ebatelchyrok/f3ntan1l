// SAM-146: fn::Match over a hero with a generic (`auto`-param) handler must
// not compile: the handler shape cannot map to one hero type.
// EXPECT: [SAM146-E02]
#include "dota/hero_base.hpp"
#include "dota/heroes/lion.hpp"
#include "dota/heroes/tinker.hpp"

int Sam146E25GenericHandler(::dota::CHero hero) noexcept {
    return ::fn::Match(hero, [](auto h) { return 1; },
                       [](::dota::CHero) { return 0; });
}
