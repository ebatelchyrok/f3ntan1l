#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — opaque BLOB fields the static surface reads.

#include "dota/generated/schema_blob_hashes.gen.hpp"

namespace dota::blobs {

// 64B overlay struct (see CNPC::CurrentOrder).
inline constexpr Hash32 kCurrentQueuedOrder = schema::blob::m_CurrentQueuedOrder;

} // namespace dota::blobs
