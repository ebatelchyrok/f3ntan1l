#pragma once
// REFGATE NEGATIVE FIXTURE (G6case): hand-written switch over codegen IDs
// (threat taxonomy by hand, П6). Must FAIL refgate.
namespace refgate::neg::g6case {
enum class ItemId : unsigned { Blink = 1, BlackKingBar = 2 };
inline bool IsEscapeItem(ItemId id) {
    switch (id) {
    case ItemId::Blink:
        return true;
    case ItemId::BlackKingBar:
        return false;
    }
    return false;
}
} // namespace refgate::neg::g6case
