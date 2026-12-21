// SAM-205: точечная арифметика WorldPos запрещена (точка минус точка —
// dota::Delta, точка плюс/минус вектор — свободные операторы).
// EXPECT: [SAM205-E02]
#include "dota/spaces.hpp"

static_assert(requires(dota::WorldPos a, dota::WorldPos b) { a + b; } &&
              requires(dota::WorldPos a, dota::WorldPos b) { a - b; } &&
              requires(dota::WorldPos a) { a * 2.0f; },
              "[SAM205-E02] point arithmetic must not compile: use "
              "dota::Delta(a, b) for point-point and point +/- WorldVec");
