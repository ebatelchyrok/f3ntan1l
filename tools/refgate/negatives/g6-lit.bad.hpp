#pragma once
// REFGATE NEGATIVE FIXTURE (G1b/G6): hand-written entity table with domain
// literals (threat_data 4176 lines by hand, П6). Must FAIL refgate (G1b).
namespace refgate::neg::g6lit {
struct ThreatRow {
    const char *modifier;
    int severity;
};
inline constexpr ThreatRow kThreats[] = {
    {"modifier_stunned", 3},
    {"npc_dota_hero_lina", 1},
};
} // namespace refgate::neg::g6lit
