#pragma once
// REFGATE NEGATIVE FIXTURE (G3a): -1 error sentinel in the style of the
// references (П30: pcall instead of error types). Must FAIL refgate.
namespace refgate::neg::g3neg {
inline int FindPlayer(const char *name) {
    if (!name)
        return -1;
    return 0;
}
} // namespace refgate::neg::g3neg
