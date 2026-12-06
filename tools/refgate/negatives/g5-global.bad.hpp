#pragma once
// REFGATE NEGATIVE FIXTURE (G5): mutable cross-module global in the style of
// the references (П29: packages talk via globals, silent overwrite).
// Must FAIL refgate.
namespace refgate::neg::g5 {
static int g_last_target_player = -1;
inline void RememberTarget(int player) { g_last_target_player = player; }
} // namespace refgate::neg::g5
