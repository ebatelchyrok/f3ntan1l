#pragma once
// REFGATE NEGATIVE FIXTURE (G10scrape): Panorama UI-tree scraping for game
// state in the style of cooldown.lua (П15). Must FAIL refgate.
namespace refgate::neg::g10scrape {
struct Panel {};
inline Panel *FindChild(Panel *root, const char *name);
inline float ReadCooldown(Panel *root) {
    Panel *p = FindChild(root, "CooldownLabel");
    return p ? 1.0f : 0.0f;
}
} // namespace refgate::neg::g10scrape
