#pragma once
#include <string_view>
// REFGATE NEGATIVE FIXTURE (G2): long positional option list with a
// stringly tail. Must FAIL refgate.
namespace refgate::neg::g2long {
inline void Configure(std::string_view name, int a, int b, int c,
                      bool fast = false, bool quiet = true) {}
} // namespace refgate::neg::g2long
