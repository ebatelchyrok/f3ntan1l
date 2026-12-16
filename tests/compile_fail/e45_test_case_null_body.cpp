// SAM-188: кейс с пустым телом — молча пропущенная проверка, не собирается.
// EXPECT: [SAM188-E02]
#include "fn/test.hpp"

inline constexpr fn::test::Case kSam188Bad{"bad", nullptr};
static_assert(kSam188Bad.run != nullptr,
              "[SAM188-E02] fn::test::Case требует указатель void(Ctx&): "
              "кейс без тела молча пропустил бы проверку.");
