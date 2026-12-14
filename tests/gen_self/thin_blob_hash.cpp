// SAM-136: drift guard for the CurrentOrder() blob-hash literal in
// dota/entities.hpp. That literal lets bridge thin TUs skip the blob
// registry; a regen that renames the field must fail the build here
// (and in dota/omni.hpp) instead of silently reading the wrong overlay.
// Thin entry point first, registry second: this is the exact thin-TU path
// (heroes/lion.hpp) that never sees dota/omni.hpp.
#include "dota/heroes/lion.hpp"
#include "dota/generated/schema_blob_hashes.gen.hpp"

static_assert(dota::schema::blob::m_CurrentQueuedOrder == 0xD6EBD48Du,
              "SAM-136: blob hash drifted, update the CurrentOrder() literal in dota/entities.hpp");
