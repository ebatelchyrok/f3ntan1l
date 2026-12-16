// SAM-184: MinBy needs a member object pointer or a scorer callable; a plain
// value is a compile error with a hint.
// EXPECT: [SAM184-E03]
#include "fn/algo.hpp"

#include <span>

struct Sam184Item {
    int hp;
};

void Sam184E43() {
    Sam184Item items[2] = {{1}, {2}};
    const Sam184Item* m = fn::MinBy(std::span<const Sam184Item>(items), 42);
    (void)m;
}
