#pragma once
// REFGATE NEGATIVE FIXTURE (G2): consecutive bool tail in the style of the
// references (Menu.Find 5 positional strings, П32). Must FAIL refgate.
namespace refgate::neg::g2bool {
inline void EnableFeature(bool fast = false, bool quiet = true) {}
} // namespace refgate::neg::g2bool
