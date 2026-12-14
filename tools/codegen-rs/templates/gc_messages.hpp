#pragma once

{{ banner }}
// Per-message GC structs over netmsg::GcMessage (SAM-62 section 2.3): one
// struct per rostered GameIR message, Send() through the L0 Net_RequestGC
// verb. Roster: tools/codegen-cue/gc_messages.cue (message + id-enum
// member); field numbers: dota::proto::*_fields (GameIR protobuf tables).
// No JSON anywhere in the public path. Messages without a known id get
// no struct: the type shows what the platform can route.

#include <cstddef>
#include <cstdint>

#include "dota/generated/protobuf_fields.gen.hpp"
#include "dota/generated/schema_enums_server.gen.hpp"
#include "dota/net_messages.hpp"

namespace dota::gcmsg {
{%- for e in entries %}

struct {{ e.msg }} {
  static constexpr uint32_t kMsgId =
      static_cast<uint32_t>(schema_enum::server::{{ e.id_enum }}::{{ e.id_member }});
  template <size_t kReqSize, size_t kRespSize>
  using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;
  // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.
};
{%- endfor %}

} // namespace dota::gcmsg

