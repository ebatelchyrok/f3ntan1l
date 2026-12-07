//! Unit-order descriptors + typed submit helpers.
//!
//! Inputs: the canonicalOrders CUE export (curated roster, arg shapes,
//! default prio, legacy aliases) and the committed
//! schema_enums_server.gen.hpp DOTA_UNIT_ORDER_* rows as the value
//! authority. The roster must match the schema set exactly: a game update
//! that adds, removes or renames an order fails the gate instead of
//! drifting silently.
//!
//! Outputs (out-dir): orders.gen.hpp (dota::Enum::UnitOrder + the
//! descriptor table; included by dota/types.hpp) and orders_issue.gen.hpp
//! (per-order typed Issue helpers over the host arbitration path;
//! canonical home dota/orders.hpp, included by dota/human.hpp).

use std::collections::{HashMap, HashSet};

#[derive(serde::Deserialize)]
struct OrderEntry {
    ident: String,
    schema: String,
    args: Vec<String>,
    prio: String,
    #[serde(default)]
    legacy: Option<String>,
    doc: String,
}

/// MOVE_TO_POSITION -> MoveToPosition (mirrors kinds.rs tokenize()).
fn pascal_case(screaming: &str) -> String {
    screaming
        .split('_')
        .filter(|w| !w.is_empty())
        .map(|w| {
            let mut c = w.chars();
            match c.next() {
                None => String::new(),
                Some(f) => f.to_ascii_uppercase().to_string() + &c.as_str().to_ascii_lowercase(),
            }
        })
        .collect()
}

/// Parse `DOTA_UNIT_ORDER_<NAME> = <NUM>,` rows from the committed schema
/// header (ASCII-only real headers; non-matching lines are skipped).
fn parse_schema_orders(text: &str) -> Result<Vec<(String, u32)>, String> {
    let mut rows = Vec::new();
    for line in text.lines() {
        let t = line.trim();
        let Some(rest) = t.strip_prefix("DOTA_UNIT_ORDER_") else {
            continue;
        };
        let Some((name, rhs)) = rest.split_once('=') else {
            continue;
        };
        let name = name.trim();
        if name.is_empty() || !name.bytes().all(|b| b.is_ascii_alphanumeric() || b == b'_') {
            continue;
        }
        let num: u32 = rhs
            .trim()
            .trim_end_matches(',')
            .trim()
            .parse()
            .map_err(|_| format!("bad order value row: {t}"))?;
        rows.push((name.to_string(), num));
    }
    if rows.is_empty() {
        return Err("no DOTA_UNIT_ORDER_* rows found".to_string());
    }
    Ok(rows)
}

fn arg_bit(arg: &str) -> Result<u8, String> {
    match arg {
        "target" => Ok(1),
        "pos" => Ok(2),
        "dir" => Ok(4),
        "ability" => Ok(8),
        "num" => Ok(16),
        other => Err(format!("unknown order arg: {other}")),
    }
}

fn arg_param(arg: &str) -> &'static str {
    match arg {
        "target" => "CEntity target",
        "pos" => "Vector pos",
        "dir" => "Vector dir",
        "ability" => "CAbility ability",
        "num" => "int32_t num",
        _ => "int32_t unknown",
    }
}

fn arg_field(arg: &str) -> &'static str {
    match arg {
        "target" => "req.order.target_unit = target.Id();",
        "pos" => "req.order.target_pos = pos;",
        "dir" => "req.order.vector_direction = dir;",
        "ability" => "req.order.ability = ability.Id();",
        "num" => "req.order.int_param = num;",
        _ => "",
    }
}

fn arg_check(arg: &str) -> &'static str {
    match arg {
        "target" => "if (!target.IsValid()) return false;",
        "ability" => "if (!ability.IsValid()) return false;",
        _ => "",
    }
}

fn is_cpp_ident(s: &str) -> bool {
    let mut c = s.chars();
    match c.next() {
        Some(f) if f.is_ascii_alphabetic() || f == '_' => (),
        _ => return false,
    }
    s.bytes().all(|b| b.is_ascii_alphanumeric() || b == b'_')
}

pub fn render_orders(
    out_dir: &str,
    orders_json: &str,
    schema_enums_path: &str,
) -> Result<usize, String> {
    let entries: Vec<OrderEntry> = serde_json::from_str(orders_json)
        .map_err(|e| format!("cannot parse canonical orders: {e}"))?;
    let schema_text = std::fs::read_to_string(schema_enums_path)
        .map_err(|e| format!("cannot read schema enums {schema_enums_path}: {e}"))?;
    let schema_rows = parse_schema_orders(&schema_text)?;

    // Fail-closed roster check: CUE set must equal the schema set exactly.
    let schema_names: HashSet<&str> = schema_rows.iter().map(|(n, _)| n.as_str()).collect();
    let cue_names: HashSet<&str> = entries
        .iter()
        .map(|e| {
            e.schema
                .strip_prefix("DOTA_UNIT_ORDER_")
                .unwrap_or(e.schema.as_str())
        })
        .collect();
    for n in &cue_names {
        if !schema_names.contains(n) {
            return Err(format!("canonical order {n} absent from schema enum"));
        }
    }
    for n in &schema_names {
        if !cue_names.contains(n) {
            return Err(format!("schema order {n} missing from canonicalOrders"));
        }
    }
    let values: HashMap<&str, u32> = schema_rows.iter().map(|(n, v)| (n.as_str(), *v)).collect();

    let mut enum_rows: Vec<String> = Vec::new();
    let mut desc_rows: Vec<String> = Vec::new();
    let mut builders: Vec<String> = Vec::new();
    for e in &entries {
        let suffix = e
            .schema
            .strip_prefix("DOTA_UNIT_ORDER_")
            .unwrap_or(e.schema.as_str());
        let expect = pascal_case(suffix);
        if e.ident != expect {
            return Err(format!(
                "order ident {} does not match schema name {} (want {expect})",
                e.ident, e.schema
            ));
        }
        if !is_cpp_ident(&e.prio) {
            return Err(format!("bad prio ident for {}: {}", e.ident, e.prio));
        }
        let value = values[suffix];
        let mut mask: u8 = 0;
        for a in &e.args {
            mask |= arg_bit(a)?;
        }
        enum_rows.push(format!("  {} = {},", e.ident, value));

        let doc = e.doc.replace("*/", "* /");
        desc_rows.push(format!(
            "  {{UnitOrder::{}, \"{}\", 0x{:02X}u, \"{}\"}},",
            e.ident, e.schema, mask, doc
        ));

        let mut params: Vec<String> = vec!["CEntity issuer".to_string()];
        params.extend(e.args.iter().map(|a| arg_param(a).to_string()));
        params.push("Hash32 tag_hash = 0".to_string());
        params.push(format!(
            "Enum::OrderPriority prio = Enum::OrderPriority::{}",
            e.prio
        ));
        params.push("float dedup_window_sec = 0.05f".to_string());
        params.push("bool queue = false".to_string());
        let mut body: Vec<String> = vec!["if (!issuer.IsValid()) return false;".to_string()];
        for a in &e.args {
            let chk = arg_check(a);
            if !chk.is_empty() {
                body.push(chk.to_string());
            }
        }
        body.push("TaggedOrderAbi req{};".to_string());
        body.push(format!("req.order.order = Enum::UnitOrder::{};", e.ident));
        body.push("req.order.issuer = issuer.Id();".to_string());
        body.push("req.order.is_from_script = true;".to_string());
        for a in &e.args {
            body.push(arg_field(a).to_string());
        }
        body.push("req.tag_hash = tag_hash;".to_string());
        body.push("req.priority = static_cast<int32_t>(prio);".to_string());
        body.push("req.dedup_window_sec = dedup_window_sec;".to_string());
        body.push("req.order.queue = queue;".to_string());
        body.push("return SubmitTagged(req);".to_string());
        builders.push(format!(
            "// {} ({}): {}\ninline bool {}({}) noexcept {{\n  {}\n}}",
            e.ident,
            e.schema,
            doc,
            e.ident,
            params.join(", "),
            body.join("\n  ")
        ));
        if let Some(legacy) = &e.legacy {
            if !is_cpp_ident(legacy) {
                return Err(format!("bad legacy ident: {legacy}"));
            }
            let mut fwd: Vec<String> = vec!["issuer".to_string()];
            fwd.extend(e.args.iter().map(|a| {
                match a.as_str() {
                    "target" => "target",
                    "pos" => "pos",
                    "dir" => "dir",
                    "ability" => "ability",
                    "num" => "num",
                    _ => "unknown",
                }
                .to_string()
            }));
            let mut lparams: Vec<String> = vec!["CEntity issuer".to_string()];
            lparams.extend(e.args.iter().map(|a| arg_param(a).to_string()));
            lparams.push("Hash32 tag_hash = 0".to_string());
            lparams.push("float dedup_window_sec = 0.05f".to_string());
            builders.push(format!(
                "// Retired handwritten spelling of {} (identical defaults).\ninline bool {}({}) noexcept {{\n  return {}({}, tag_hash, Enum::OrderPriority::{},\n             dedup_window_sec, false);\n}}",
                e.ident,
                legacy,
                lparams.join(", "),
                e.ident,
                fwd.join(", "),
                e.prio
            ));
        }
    }

    let orders_hpp = format!(
        "#pragma once\n\n// Auto-generated by just gen-orders -- do not edit.\n\n#include <array>\n#include <cstdint>\n\nnamespace dota::Enum {{\n\nenum class UnitOrder : uint32_t {{\n{}\n}};\n\n// Bitmask of OrderEvent fields populated by an order.\ninline constexpr uint8_t kOrderArgTarget = 1u;\ninline constexpr uint8_t kOrderArgPos = 2u;\ninline constexpr uint8_t kOrderArgDir = 4u;\ninline constexpr uint8_t kOrderArgAbility = 8u;\ninline constexpr uint8_t kOrderArgNum = 16u;\n\nstruct OrderDescriptor {{\n  UnitOrder id;\n  const char *schema_name;\n  uint8_t args;\n  const char *doc;\n}};\n\ninline constexpr OrderDescriptor kOrderDescriptors[{}] = {{\n{}\n}};\n\nconstexpr const OrderDescriptor *FindOrderDescriptor(UnitOrder id) noexcept {{\n  for (const auto &d : kOrderDescriptors) {{\n    if (d.id == id) return &d;\n  }}\n  return nullptr;\n}}\n\n}} // namespace dota::Enum\n",
        enum_rows.join("\n"),
        entries.len(),
        desc_rows.join("\n")
    );
    let issue_hpp = format!(
        "#pragma once\n\n// Auto-generated by just gen-orders -- do not edit.\n\n#include \"dota/entities.hpp\"\n#include \"dota/generated/orders.gen.hpp\"\n#include \"dota/types.hpp\"\n\nnamespace dota::orders {{\n\n// Forward declaration: defined in dota/orders.hpp (canonical home since\n// SAM-63, sec. 4.3; umbrella_parity.hpp is only a compat shim). Declared\n// here so the generated helpers below do not depend on include order.\ninline bool SubmitTagged(const TaggedOrderAbi &ord) noexcept;\n\n{}\n\n}} // namespace dota::orders\n",
        builders.join("\n\n")
    );
    let a = format!("{out_dir}/orders.gen.hpp");
    let b = format!("{out_dir}/orders_issue.gen.hpp");
    crate::write_text_file(&a, &orders_hpp)?;
    crate::write_text_file(&b, &issue_hpp)?;
    Ok(entries.len())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn pascal_case_matches_schema_idents() {
        assert_eq!(pascal_case("MOVE_TO_POSITION"), "MoveToPosition");
        assert_eq!(pascal_case("CAST_TOGGLE_AUTO"), "CastToggleAuto");
        assert_eq!(pascal_case("NONE"), "None");
        assert_eq!(
            pascal_case("TAKE_ITEM_FROM_NEUTRAL_ITEM_STASH"),
            "TakeItemFromNeutralItemStash"
        );
    }

    #[test]
    fn arg_bits_cover_order_event_fields() {
        assert_eq!(arg_bit("target").unwrap(), 1);
        assert_eq!(arg_bit("pos").unwrap(), 2);
        assert_eq!(arg_bit("dir").unwrap(), 4);
        assert_eq!(arg_bit("ability").unwrap(), 8);
        assert_eq!(arg_bit("num").unwrap(), 16);
        assert!(arg_bit("wine").is_err());
    }

    #[test]
    fn schema_row_parser_reads_committed_shape() {
        let rows = parse_schema_orders(
            "    DOTA_UNIT_ORDER_NONE = 0,\n    DOTA_UNIT_ORDER_MOVE_TO_POSITION = 1,\n",
        )
        .unwrap();
        assert_eq!(
            rows,
            vec![("NONE".to_string(), 0), ("MOVE_TO_POSITION".to_string(), 1)]
        );
        assert!(parse_schema_orders("enum class X {}").is_err());
    }
}
