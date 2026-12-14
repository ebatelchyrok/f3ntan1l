// SAM-136: host-canonical globals table (data in host).
//
// The generated globals.gen.hpp (~1.9 MB of constexpr rows) lives in the
// host image through this dedicated TU, mirroring the
// ability_specials_lookup.cpp pattern: including the data header in a huge
// TU (schema_bridge_*.cpp) pushes MSVC into C1060, so the table gets its own
// tiny TU. Plugins read rows through the Data_FindGlobalSpec verb
// (DOTA_SDK_API_TABLE); the declaration lives in
// schema_bridge_internal.hpp and is bound into CoreApiTable automatically.

#include "dota/detail/bridge_def.hpp"
#include "dota/generated/globals.gen.hpp"

#include <cstddef>

namespace host_impl {

const dota::globals::GlobalSpec *Data_FindGlobalSpec(uint32_t name_hash) {
  return dota::globals::FindGlobal(name_hash);
}

// SAM-136 round-2: table row count without parsing globals.gen.hpp.
size_t Data_GlobalCount() { return dota::globals::kGlobalCount; }

} // namespace host_impl
