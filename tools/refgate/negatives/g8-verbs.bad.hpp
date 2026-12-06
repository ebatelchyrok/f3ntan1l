#pragma once
// REFGATE NEGATIVE FIXTURE (G8a): raw order verb from a non-reviewed file.
// New code must emit via orders::Submit/SubmitGated. Must FAIL refgate.
namespace refgate::neg::g8 {
struct Api {
    bool (*Order_Submit)(int ev, int prio, unsigned ttl);
};
inline Api *g_api;
inline void Shove(int ev) {
    if (g_api && g_api->Order_Submit)
        g_api->Order_Submit(ev, 0, 250u);
}
} // namespace refgate::neg::g8
