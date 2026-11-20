#pragma once

#include "dota/reliability.hpp"

namespace sdk {

using ::dota::SemVer;
using ::dota::FlightRecordEntry;
using ::dota::FlightRecorder;

namespace Watchdog = ::dota::Watchdog;

namespace SDK {
    template <typename T>
    inline bool ExposeVersioned(const T* impl, SemVer version) noexcept {
        return ::dota::SDK::ExposeVersioned<T>(impl, version);
    }

    template <typename T>
    inline const T* UseVersioned(SemVer min_version, SemVer* out_actual_ver = nullptr) noexcept {
        return ::dota::SDK::UseVersioned<T>(min_version, out_actual_ver);
    }
} // namespace SDK

} // namespace sdk
