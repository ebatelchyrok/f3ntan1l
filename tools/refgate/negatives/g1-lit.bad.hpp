#pragma once
// REFGATE NEGATIVE FIXTURE (G1b): hand-written GameIR domain literal in the
// style of the references (95+ string lookups, П2). Must FAIL refgate.
namespace refgate::neg::g1b {
inline const char *kLaser = "tinker_laser";
inline const char *kBlink = "item_blink";
inline const char *kShield = "modifier_black_king_bar_immune";
} // namespace refgate::neg::g1b
