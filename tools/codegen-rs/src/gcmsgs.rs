//! Per-message GC structs: roster (`cue export -e gcMessages`) joined against
//! the committed GameIR snapshots (protobuf `_fields` table + schema-enums
//! header). Fail-closed: an unknown message, an unknown id enum/member, a bad
//! identifier, or a duplicate entry aborts the render instead of emitting a
//! half-true struct. Only `protobuf_messages.gen.hpp` bytes are produced here.

#[derive(Debug, serde::Deserialize)]
#[serde(rename_all = "camelCase")]
struct RosterEntry {
    msg: String,
    id_enum: String,
    id_member: String,
}

fn is_cxx_ident(name: &str) -> bool {
    let mut chars = name.chars();
    match chars.next() {
        Some(c) if c.is_ascii_alphabetic() => (),
        _ => return false,
    }
    name.len() <= 64 && chars.all(|c| c.is_ascii_alphanumeric() || c == '_')
}

fn render(banner: &str, roster: &[RosterEntry]) -> Result<String, String> {
    let mut seen = std::collections::HashSet::new();
    for e in roster {
        for (label, name) in [
            ("msg", e.msg.as_str()),
            ("id_enum", e.id_enum.as_str()),
            ("id_member", e.id_member.as_str()),
        ] {
            if !is_cxx_ident(name) {
                return Err(format!("bad {label} name '{name}'"));
            }
        }
        if !seen.insert(&e.msg) {
            return Err(format!("duplicate msg '{}'", e.msg));
        }
    }
    let mut entries: Vec<&RosterEntry> = roster.iter().collect();
    entries.sort_by(|a, b| a.msg.cmp(&b.msg));
    let mut out = format!(
        "#pragma once\n\
         \n\
         {banner}\n\
         // Per-message GC structs over netmsg::GcMessage (SAM-62 section 2.3): one\n\
         // struct per rostered GameIR message, Send() through the L0 Net_RequestGC\n\
         // verb. Roster: tools/codegen-cue/gc_messages.cue (message + id-enum\n\
         // member); field numbers: dota::proto::*_fields (GameIR protobuf tables).\n\
         // No JSON anywhere in the public path. Messages without a known id get\n\
         // no struct: the type shows what the platform can route.\n\
         \n\
         #include <cstddef>\n\
         #include <cstdint>\n\
         \n\
         #include \"dota/generated/protobuf_fields.gen.hpp\"\n\
         #include \"dota/generated/schema_enums_server.gen.hpp\"\n\
         #include \"dota/net_messages.hpp\"\n\
         \n\
         namespace dota::gcmsg {{\n",
    );
    for e in &entries {
        out.push_str(&format!(
            "\n\
             struct {msg} {{\n\
             \x20 static constexpr uint32_t kMsgId =\n\
             \x20     static_cast<uint32_t>(schema_enum::server::{id_enum}::{id_member});\n\
             \x20 using Fields = proto::{msg}_fields;\n\
             \x20 template <size_t kReqSize, size_t kRespSize>\n\
             \x20 using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;\n\
             \x20 // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.\n\
             }};\n",
            msg = e.msg.as_str(),
            id_enum = e.id_enum.as_str(),
            id_member = e.id_member.as_str(),
        ));
    }
    out.push_str("\n} // namespace dota::gcmsg\n");
    Ok(out)
}

/// Pure core: fail-closed join of the roster against the two snapshot texts,
/// then the byte-exact render. Filesystem stays in `emit_gc_messages` so unit
/// tests exercise this same function without fixtures on disk.
fn check_and_render(
    banner: &str,
    roster: &[RosterEntry],
    fields_text: &str,
    enums_text: &str,
) -> Result<(String, usize), String> {
    if roster.is_empty() {
        return Err("gc roster is empty".to_string());
    }
    for e in roster {
        if !fields_text.contains(&format!("namespace {}_fields {{", e.msg)) {
            return Err(format!(
                "roster msg '{}' has no {}_fields namespace",
                e.msg, e.msg
            ));
        }
        if !enums_text.contains(&format!("enum class {}", e.id_enum)) {
            return Err(format!("roster id enum '{}' not found", e.id_enum));
        }
        if !enums_text.contains(&format!("{} =", e.id_member)) {
            return Err(format!("roster id member '{}' not found", e.id_member));
        }
    }
    let text = render(banner, roster)?;
    Ok((text, roster.len()))
}

/// Byte-exact `protobuf_messages.gen.hpp` from the roster JSON plus the two
/// committed snapshot headers (fields table knows the messages, schema-enums
/// header owns the route ids).
pub fn emit_gc_messages(
    banner: &str,
    roster_json: Option<String>,
    fields_hpp: Option<String>,
    enums_hpp: Option<String>,
) -> Result<(String, usize), String> {
    let roster_path = roster_json.ok_or("--emit gc-messages needs --gc-messages JSON")?;
    let roster_text = std::fs::read_to_string(&roster_path)
        .map_err(|e| format!("cannot read gc roster {roster_path}: {e}"))?;
    let roster: Vec<RosterEntry> = serde_json::from_str(&roster_text)
        .map_err(|e| format!("cannot parse gc roster {roster_path}: {e}"))?;
    let fields_path = fields_hpp.ok_or("--emit gc-messages needs --protobuf-fields HPP")?;
    let fields_text = std::fs::read_to_string(&fields_path)
        .map_err(|e| format!("cannot read protobuf fields {fields_path}: {e}"))?;
    let enums_path = enums_hpp.ok_or("--emit gc-messages needs --schema-enums HPP")?;
    let enums_text = std::fs::read_to_string(&enums_path)
        .map_err(|e| format!("cannot read schema enums {enums_path}: {e}"))?;
    check_and_render(banner, &roster, &fields_text, &enums_text)
}

#[cfg(test)]
mod tests {
    use super::*;

    // Fixed banner for render tests (production callers thread the real
    // `just gen` banner: `Args::banner()` from --ir-hash/--dota-build).
    const TEST_BANNER: &str = "// Сгенерировано: just gen (IR TEST, Dota build 0). Не править.";

    const FIELDS: &str = "namespace dota::proto {\n\nnamespace CMsgFoo_fields {\n    inline constexpr int bar = 1;\n} // namespace CMsgFoo_fields\n\nnamespace CMsgBar_fields {\n    inline constexpr int baz = 2;\n} // namespace CMsgBar_fields\n\n} // namespace dota::proto\n";
    const ENUMS: &str =
        "namespace dota::schema_enum::server {\nenum class EDOTAGCMsg : uint32_t {\n    k_EMsgGCFoo = 7001,\n    k_EMsgGCBar = 7002,\n};\n}\n";

    fn roster() -> Vec<RosterEntry> {
        vec![
            RosterEntry {
                msg: "CMsgFoo".to_string(),
                id_enum: "EDOTAGCMsg".to_string(),
                id_member: "k_EMsgGCFoo".to_string(),
            },
            RosterEntry {
                msg: "CMsgBar".to_string(),
                id_enum: "EDOTAGCMsg".to_string(),
                id_member: "k_EMsgGCBar".to_string(),
            },
        ]
    }

    #[test]
    fn golden_two_message_header() {
        let (text, count) = check_and_render(TEST_BANNER, &roster(), FIELDS, ENUMS).unwrap();
        assert_eq!(count, 2);
        let want = "#pragma once\n\
             \n\
             // Сгенерировано: just gen (IR TEST, Dota build 0). Не править.\n\
             // Per-message GC structs over netmsg::GcMessage (SAM-62 section 2.3): one\n\
             // struct per rostered GameIR message, Send() through the L0 Net_RequestGC\n\
             // verb. Roster: tools/codegen-cue/gc_messages.cue (message + id-enum\n\
             // member); field numbers: dota::proto::*_fields (GameIR protobuf tables).\n\
             // No JSON anywhere in the public path. Messages without a known id get\n\
             // no struct: the type shows what the platform can route.\n\
             \n\
             #include <cstddef>\n\
             #include <cstdint>\n\
             \n\
             #include \"dota/generated/protobuf_fields.gen.hpp\"\n\
             #include \"dota/generated/schema_enums_server.gen.hpp\"\n\
             #include \"dota/net_messages.hpp\"\n\
             \n\
             namespace dota::gcmsg {\n\
             \n\
             struct CMsgBar {\n\
             \x20 static constexpr uint32_t kMsgId =\n\
             \x20     static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCBar);\n\
             \x20 using Fields = proto::CMsgBar_fields;\n\
             \x20 template <size_t kReqSize, size_t kRespSize>\n\
             \x20 using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;\n\
             \x20 // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.\n\
             };\n\
             \n\
             struct CMsgFoo {\n\
             \x20 static constexpr uint32_t kMsgId =\n\
             \x20     static_cast<uint32_t>(schema_enum::server::EDOTAGCMsg::k_EMsgGCFoo);\n\
             \x20 using Fields = proto::CMsgFoo_fields;\n\
             \x20 template <size_t kReqSize, size_t kRespSize>\n\
             \x20 using Call = netmsg::GcMessage<kMsgId, kReqSize, kRespSize>;\n\
             \x20 // Low-level equivalent: netmsg::GcMessage<kMsgId, Req, Resp> by hand.\n\
             };\n\
             \n\
             } // namespace dota::gcmsg\n";
        assert_eq!(text, want);
    }

    #[test]
    fn roster_sorted_by_msg() {
        let mut r = roster();
        r.reverse();
        let (text, _) = check_and_render(TEST_BANNER, &r, FIELDS, ENUMS).unwrap();
        let bar = text.find("struct CMsgBar").unwrap();
        let foo = text.find("struct CMsgFoo").unwrap();
        assert!(bar < foo);
    }

    #[test]
    fn unknown_message_fails_closed() {
        let mut r = roster();
        r.push(RosterEntry {
            msg: "CMsgMissing".to_string(),
            id_enum: "EDOTAGCMsg".to_string(),
            id_member: "k_EMsgGCFoo".to_string(),
        });
        assert!(check_and_render(TEST_BANNER, &r, FIELDS, ENUMS).is_err());
    }

    #[test]
    fn unknown_id_member_fails_closed() {
        let mut r = roster();
        r[0].id_member = "k_EMsgGCNope".to_string();
        assert!(check_and_render(TEST_BANNER, &r, FIELDS, ENUMS).is_err());
    }

    #[test]
    fn unknown_id_enum_fails_closed() {
        let mut r = roster();
        r[0].id_enum = "ENoSuchEnum".to_string();
        assert!(check_and_render(TEST_BANNER, &r, FIELDS, ENUMS).is_err());
    }

    #[test]
    fn bad_ident_fails_closed() {
        let mut r = roster();
        r[0].msg = "not a msg!".to_string();
        assert!(check_and_render(TEST_BANNER, &r, FIELDS, ENUMS).is_err());
    }

    #[test]
    fn empty_roster_fails_closed() {
        let empty: Vec<RosterEntry> = Vec::new();
        assert!(check_and_render(TEST_BANNER, &empty, FIELDS, ENUMS).is_err());
    }

    #[test]
    fn render_rejects_bad_ident_directly() {
        let bad = vec![RosterEntry {
            msg: "0bad".to_string(),
            id_enum: "E".to_string(),
            id_member: "k".to_string(),
        }];
        assert!(render(TEST_BANNER, &bad).is_err());
    }

    #[test]
    fn duplicate_msg_fails_closed() {
        let mut r = roster();
        r.push(RosterEntry {
            msg: "CMsgFoo".to_string(),
            id_enum: "EDOTAGCMsg".to_string(),
            id_member: "k_EMsgGCFoo".to_string(),
        });
        assert!(check_and_render(TEST_BANNER, &r, FIELDS, ENUMS).is_err());
    }
}
