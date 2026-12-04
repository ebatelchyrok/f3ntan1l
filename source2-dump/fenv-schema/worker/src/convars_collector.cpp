/**
 * fenv-schema worker — ConVar enumerator (implementation)
 *
 * Calls the documented `ICvar` enumeration slots under SEH and nowhere else:
 * slot 18 `GetFirstConVar`, slot 19 `GetNextConVar`, slot 44 handle ->
 * `ConCommandBase*`. Every engine read (vtable slot, handle, record, name,
 * help, flags) goes through `seh_memory.hpp`; a fault in any vtable call
 * aborts the iteration and keeps the rows emitted so far.
 */
#include "convars_collector.hpp"

#include <set>
#include <string>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include "seh_memory.hpp"
#include "worker_log.hpp"

namespace fenv::worker {
namespace {

using CreateInterfaceFn = void *(*)(const char *, int *);

bool CallGetFirstGuarded(ConVarGetFirstFn fn, void *instance,
                         unsigned &out_handle) {
  __try {
    std::uint16_t handle = static_cast<std::uint16_t>(kCvarHandleInvalid);
    fn(instance, &handle);
    out_handle = handle;
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool CallGetNextGuarded(ConVarGetNextFn fn, void *instance, unsigned prev,
                        unsigned &out_handle) {
  __try {
    std::uint16_t handle = static_cast<std::uint16_t>(kCvarHandleInvalid);
    fn(instance, &handle, static_cast<int>(prev));
    out_handle = handle;
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool CallHandleToRecordGuarded(ConVarHandleToRecordFn fn, void *instance,
                               unsigned handle, void *&out_record) {
  __try {
    out_record = fn(instance, static_cast<std::uint16_t>(handle));
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    out_record = nullptr;
    return false;
  }
}

// --- live process boundary -----------------------------------------------

void *LiveResolveSingleton(void *) {
  HMODULE module = ::GetModuleHandleA(kCvarModuleName);
  if (module == nullptr)
    return nullptr;
  auto create_interface = reinterpret_cast<CreateInterfaceFn>(
      ::GetProcAddress(module, "CreateInterface"));
  if (create_interface == nullptr)
    return nullptr;
  int error = 0;
  void *instance = nullptr;
  __try {
    instance = create_interface(kCvarInterfaceName, &error);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    instance = nullptr;
  }
  return instance;
}

bool LiveReadVtableSlot(void *, void *instance, unsigned slot, void *&out) {
  out = nullptr;
  if (instance == nullptr)
    return false;
  __try {
    auto **vtable = *reinterpret_cast<std::uintptr_t ***>(instance);
    out = reinterpret_cast<void *>(vtable[slot]);
    return out != nullptr;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    out = nullptr;
    return false;
  }
}

bool LiveGetFirst(void *, void *slot_fn, void *instance,
                  unsigned &out_handle) {
  if (slot_fn == nullptr || instance == nullptr)
    return false;
  return CallGetFirstGuarded(reinterpret_cast<ConVarGetFirstFn>(slot_fn),
                             instance, out_handle);
}

bool LiveGetNext(void *, void *slot_fn, void *instance, unsigned prev,
                 unsigned &out_handle) {
  if (slot_fn == nullptr || instance == nullptr)
    return false;
  return CallGetNextGuarded(reinterpret_cast<ConVarGetNextFn>(slot_fn),
                            instance, prev, out_handle);
}

bool LiveHandleToRecord(void *, void *slot_fn, void *instance, unsigned handle,
                        void *&out_record) {
  if (slot_fn == nullptr || instance == nullptr)
    return false;
  return CallHandleToRecordGuarded(
      reinterpret_cast<ConVarHandleToRecordFn>(slot_fn), instance, handle,
      out_record);
}

constexpr std::size_t kNameCapacity = kMaxStringLength + 1;

} // namespace

ConVarHost MakeProcessConVarHost() {
  ConVarHost host;
  host.resolve_singleton = &LiveResolveSingleton;
  host.read_vtable_slot = &LiveReadVtableSlot;
  host.get_first = &LiveGetFirst;
  host.get_next = &LiveGetNext;
  host.handle_to_record = &LiveHandleToRecord;
  host.context = nullptr;
  return host;
}

void LogConVarsBegin(bool host_available) {
  LogLine("convars: begin host=%d", host_available ? 1 : 0);
}

void LogConVarsDone(const ConVarStats &stats) {
  LogLine("convars: done rows=%d singleton_missing=%d vtable_unreadable=%d "
          "slots_missing=%d first_failed=%d next_failed=%d handle_failed=%d "
          "record_unreadable=%d name_unreadable=%d duplicate=%d "
          "iterations_capped=%d",
          stats.rows, stats.singleton_missing, stats.vtable_unreadable,
          stats.slots_missing, stats.first_failed, stats.next_failed,
          stats.handle_failed, stats.record_unreadable,
          stats.name_unreadable, stats.duplicate, stats.iterations_capped);
}

ConVarCollector::ConVarCollector(const std::vector<LoadedModule> &modules,
                                 ConVarHost host)
    : modules_(modules), host_(host) {}

const LoadedModule *
ConVarCollector::ImageContaining(std::uintptr_t address) const {
  if (address < kMinValidAddress)
    return nullptr;
  for (const LoadedModule &module : modules_) {
    if (module.base == 0 || module.size == 0)
      continue;
    if (address >= module.base && address - module.base < module.size)
      return &module;
  }
  return nullptr;
}

void ConVarCollector::Collect(std::vector<fenv::ConVarIR> &out) {
  stats_ = ConVarStats{};
  if (host_.resolve_singleton == nullptr || host_.read_vtable_slot == nullptr ||
      host_.get_first == nullptr || host_.get_next == nullptr ||
      host_.handle_to_record == nullptr) {
    ++stats_.singleton_missing;
    LogLine("convars: skip=host-unavailable");
    return;
  }

  void *instance =
      host_.resolve_singleton(host_.context);
  if (instance == nullptr) {
    ++stats_.singleton_missing;
    LogLine("convars: skip=singleton-missing");
    return;
  }

  const std::uintptr_t address = reinterpret_cast<std::uintptr_t>(instance);
  if (address < kMinValidAddress || (address & 7u) != 0 ||
      ImageContaining(address) == nullptr) {
    ++stats_.singleton_missing;
    LogLine("convars: skip=instance-invalid");
    return;
  }

  std::uintptr_t vtable = 0;
  if (!ReadPtr(address, vtable) || vtable < kMinValidAddress ||
      (vtable & 7u) != 0) {
    ++stats_.vtable_unreadable;
    LogLine("convars: skip=vtable-unreadable");
    return;
  }

  void *first_fn = nullptr;
  void *next_fn = nullptr;
  void *record_fn = nullptr;
  if (!host_.read_vtable_slot(host_.context, instance, kCvarSlotGetFirstConVar,
                              first_fn) ||
      first_fn == nullptr ||
      !host_.read_vtable_slot(host_.context, instance, kCvarSlotGetNextConVar,
                              next_fn) ||
      next_fn == nullptr ||
      !host_.read_vtable_slot(host_.context, instance, kCvarSlotHandleToRecord,
                              record_fn) ||
      record_fn == nullptr) {
    ++stats_.slots_missing;
    LogLine("convars: skip=slots-missing");
    return;
  }

  std::set<std::string> seen;
  unsigned handle = kCvarHandleInvalid;
  if (!host_.get_first(host_.context, first_fn, instance, handle)) {
    ++stats_.first_failed;
    LogLine("convars: skip=first-failed");
    return;
  }

  for (unsigned step = 0; step < kCvarMaxIterations; ++step) {
    if (handle == kCvarHandleInvalid || handle > kCvarHandleMax)
      break; // `0xFFFF` terminator, or a handle that cannot be 16-bit.

    void *record = nullptr;
    if (!host_.handle_to_record(host_.context, record_fn, instance, handle,
                                record) ||
        record == nullptr) {
      ++stats_.handle_failed;
      LogLine("convars: skip=handle-failed handle=%u", handle);
      break;
    }
    const std::uintptr_t record_address =
        reinterpret_cast<std::uintptr_t>(record);
    // ConVar records are usually heap-allocated, so image containment
    // is not required. What matters is that all 56 bytes are readable
    // (a partial record would let the name/flags reads straddle an
    // unmapped page) and that the name validates below.
    unsigned char probe[kCvarRecordSize] = {};
    if (!ReadBytes(record_address, probe, sizeof(probe))) {
      ++stats_.record_unreadable;
      LogLine("convars: skip=record-unreadable handle=%u", handle);
      break;
    }

    std::uintptr_t name_ptr = 0;
    if (!ReadPtr(record_address + kCvarRecordNameOffset, name_ptr)) {
      ++stats_.name_unreadable;
      LogLine("convars: skip=name-unreadable handle=%u", handle);
      break;
    }
    char name[kNameCapacity] = {};
    if (!ReadStringCopy(name_ptr, name, sizeof(name))) {
      ++stats_.name_unreadable;
      LogLine("convars: skip=name-unreadable handle=%u", handle);
      break;
    }

    std::uint32_t flags = 0;
    // Flags are diagnostic (FCVAR_* bits); a fault here must not drop the
    // enumerated name, so they default to 0.
    (void)ReadU32(record_address + kCvarRecordFlagsOffset, flags);

    if (!seen.insert(name).second) {
      ++stats_.duplicate;
      LogLine("convars: skip=duplicate-identity name=%s", name);
    } else {
      fenv::ConVarIR row;
      row.module = kCvarModuleName;
      row.name = name;
      // Value access is STATUS-ONLY (§3.3): no slot yields the value or the
      // declared type, so both stay empty rather than carrying a guess.
      row.type = "";
      row.default_value = "";
      row.flags = static_cast<std::uint32_t>(flags);
      out.push_back(std::move(row));
      ++stats_.rows;
    }

    unsigned next = kCvarHandleInvalid;
    if (!host_.get_next(host_.context, next_fn, instance, handle, next)) {
      ++stats_.next_failed;
      LogLine("convars: skip=next-failed handle=%u", handle);
      break;
    }
    if (next == handle) { // corrupt chain that never advances.
      ++stats_.iterations_capped;
      LogLine("convars: skip=chain-stalled handle=%u", handle);
      break;
    }
    handle = next;
  }
  if (handle != kCvarHandleInvalid && handle <= kCvarHandleMax) {
    ++stats_.iterations_capped;
    LogLine("convars: skip=iteration-cap");
  }
}

} // namespace fenv::worker
