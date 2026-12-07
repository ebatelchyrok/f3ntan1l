#pragma once
// REFGATE NEGATIVE FIXTURE (G7): creation hook delivering full access
// (CHero instead of the narrow CEntity). Must FAIL refgate.
namespace refgate::neg::g7 {
struct CHeroFake {};
struct CNPCFake {};
template <typename ScriptT, typename Instance>
inline void AutoWireFake(Instance *instance) {
    if constexpr (requires(CHeroFake e) { instance->OnEntityCreate(e); }) {
    }
}
} // namespace refgate::neg::g7
