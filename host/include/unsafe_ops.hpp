#pragma once

// SAM-206: хост-реализация вербов dota::raw (kCapRaw). Это тонкий мост
// между host_impl::* (C++20, schema_bridge_unsafe.cpp) и host/unsafe/
// unsafe_ops.cpp (C++23: safetyhook и libhat требуют std::expected).
// VMT-хуки реализует PolyHook (VTableSwapHook), inline-детуры — safetyhook.
//
// Заголовок самодостаточен: <cstdint>, <string_view> и POD из raw_abi.hpp,
// без типов safetyhook/libhat/PolyHook — иначе C++20-единицы хоста потащили
// бы C++23/STL вендоров.
// Только хост; в COFF-плагины не подключается.

#include "dota/raw_abi.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace host::unsafe_ops {

// `owner` — module_id плагина (0 для хоста/тестов): попадает в реестр причин
// и в владение хуками.

bool ReadGuarded(uint64_t owner, uint64_t addr, void *out, size_t n,
                 std::string_view reason, dota::UnsafeFault *fault) noexcept;
bool WriteGuarded(uint64_t owner, uint64_t addr, const void *in, size_t n,
                  std::string_view reason, dota::UnsafeFault *fault) noexcept;
// Выполняет thunk(ctx) в SEH-острове. false + fault при исключении.
bool Guard(uint64_t owner, void (*thunk)(void *), void *ctx, uint64_t addr_hint,
           std::string_view reason, dota::UnsafeFault *fault) noexcept;
bool ResolvePattern(uint64_t owner, uint32_t module_hash,
                    std::string_view signature, uint32_t flags,
                    std::string_view reason, dota::UnsafePatternResult *out,
                    dota::UnsafeFault *fault) noexcept;
bool ModuleInfo(uint64_t owner, uint32_t module_hash,
                std::string_view reason, dota::UnsafeModuleInfo *out) noexcept;

// Возвращают id хука (> 0) или 0 + fault. out_original получает адрес
// трамплина (для detour) или оригинальный метод (для VMT).
uint64_t InstallDetour(uint64_t owner, uint64_t target, void *destination,
                       void **out_original, std::string_view reason,
                       dota::UnsafeFault *fault) noexcept;
uint64_t InstallVmtHook(uint64_t owner, uint64_t object, uint32_t slot,
                        void *destination, void **out_original,
                        std::string_view reason,
                        dota::UnsafeFault *fault) noexcept;
// Один id-ряд на оба вида; false, если id неизвестен/уже снят.
bool RemoveHook(uint64_t id) noexcept;

size_t LedgerCount() noexcept;
bool LedgerAt(size_t index, dota::UnsafeLedgerEntry *out) noexcept;

// Диагностика для тестов: сколько хуков живо у владельца (0 — все).
size_t LiveHookCount(uint64_t owner) noexcept;

} // namespace host::unsafe_ops

namespace host {
// Снимает хуки модуля (вызывается из ClearCoffOwnership до освобождения
// образа: трамплин не должен вести в выгруженный код плагина).
void UnsafeRemoveHooks(const std::vector<uint64_t> &ids) noexcept;
} // namespace host
