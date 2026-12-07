#pragma once
// Negative fixture for G11: a NEW Abi-typed callback branch must fail.
template <typename ScriptT> void WireZorg(ScriptT *instance) noexcept {
  if constexpr (requires(const ZorgEventAbi &ev) {
                  instance->OnZorgBlip(ev);
                }) {
  }
}
