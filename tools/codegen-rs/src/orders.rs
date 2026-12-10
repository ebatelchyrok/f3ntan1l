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

/// CNPC unit-method name for an ability-less order (SAM-134). None (the
/// no-op placeholder) and ability/item orders (CastOn/CastAt live in K6
/// AbilityOf<>) stay free functions only.
fn unit_method_name(ident: &str, args: &[String]) -> Option<String> {
    if ident == "None" || args.iter().any(|a| a == "ability") {
        return None;
    }
    let renamed = match ident {
        "MoveToPosition" => "MoveTo",
        "AttackMove" => "AttackMoveTo",
        "HoldPosition" => "Hold",
        "PickupItem" => "PickUpItem",
        "PickupRune" => "PickUpRune",
        "VectorTargetCanceled" => "CancelVectorTarget",
        other => other,
    };
    Some(renamed.to_string())
}

fn unit_param(ident: &str, arg: &str) -> Result<&'static str, String> {
    match (ident, arg) {
        ("PurchaseItem", "num") => Ok("int32_t item_id"),
        ("TakeItemFromNeutralItemStash", "num") => Ok("int32_t slot"),
        ("PickupItem", "target") => Ok("CEntity item"),
        ("PickupRune", "target") => Ok("CEntity rune"),
        (_, "target") => Ok("const CNPC &target"),
        (_, "pos") => Ok("Vector pos"),
        (_, "dir") => Ok("Vector dir"),
        (_, "num") => Ok("int32_t num"),
        _ => Err(format!("unknown unit arg {arg} for order {ident}")),
    }
}

fn unit_fwd(ident: &str, arg: &str) -> Result<&'static str, String> {
    match (ident, arg) {
        ("PurchaseItem", "num") => Ok("item_id"),
        ("TakeItemFromNeutralItemStash", "num") => Ok("slot"),
        ("PickupItem", "target") => Ok("item"),
        ("PickupRune", "target") => Ok("rune"),
        (_, "target") => Ok("target"),
        (_, "pos") => Ok("pos"),
        (_, "dir") => Ok("dir"),
        (_, "num") => Ok("num"),
        _ => Err(format!("unknown unit arg {arg} for order {ident}")),
    }
}

pub fn render_orders(
    banner: &str,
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
    let mut units: Vec<String> = Vec::new();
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
        // New canonical form: named options instead of the positional tail.
        let mut opt_params = params.clone();
        opt_params.push("OrderOpts opts".to_string());
        let mut opt_body: Vec<String> =
            vec!["if (!issuer.IsValid()) return false;".to_string()];
        for a in &e.args {
            let chk = arg_check(a);
            if !chk.is_empty() {
                opt_body.push(chk.to_string());
            }
        }
        opt_body.push("TaggedOrderAbi req{};".to_string());
        opt_body.push(format!("req.order.order = Enum::UnitOrder::{};", e.ident));
        opt_body.push("req.order.issuer = issuer.Id();".to_string());
        opt_body.push("req.order.is_from_script = true;".to_string());
        for a in &e.args {
            opt_body.push(arg_field(a).to_string());
        }
        opt_body.push("req.tag_hash = opts.tag_hash;".to_string());
        opt_body.push(
            format!(
                "req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::{}));",
                e.prio
            ),
        );
        opt_body.push("req.dedup_window_sec = opts.dedup.ToSeconds().value();".to_string());
        opt_body.push("req.order.queue = opts.queue;".to_string());
        opt_body.push("return SubmitTagged(req);".to_string());
        builders.push(format!(
            "// {} ({}): {}\ninline bool {}({}) noexcept {{\n  {}\n}}",
            e.ident,
            e.schema,
            doc,
            e.ident,
            opt_params.join(", "),
            opt_body.join("\n  ")
        ));
        // No-opts overload: the IR default priority (canonical_orders.cue),
        // so a bare call keeps the previous defaults. A separate overload
        // (not a defaulted `opts = {}`) because the default is per-order and
        // a defaulted third parameter would make bare calls ambiguous.
        builders.push(format!(
            "// {} with the IR default priority ({}).\ninline bool {}({}) noexcept {{\n  return {}({}, OrderOpts{{.prio = Enum::OrderPriority::{}}});\n}}",
            e.ident,
            e.prio,
            e.ident,
            params.join(", "),
            e.ident,
            fwd.join(", "),
            e.prio
        ));
        // Retired positional tail: tag_hash stays required, the rest keeps the
        // old defaults (prio from the IR, 0.05 s dedup, no queue), so partial
        // tails like `X(issuer, args, tag)` keep compiling. A fully defaulted
        // tail would steal the bare `X(issuer, args)` call from the no-opts
        // overload above, so tag_hash must not default. Deprecated,
        // delegating to OrderOpts.
        builders.push(format!(
            "// {} ({}): {} (retired positional tail).\n[[deprecated(\"используйте OrderOpts\")]]\ninline bool {}({}, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::{}, float dedup_window_sec = 0.05f, bool queue = false) noexcept {{\n  return {}({}, OrderOpts{{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{{dedup_window_sec}}}});\n}}",
            e.ident,
            e.schema,
            doc,
            e.ident,
            params.join(", "),
            e.prio,
            e.ident,
            fwd.join(", ")
        ));
        if let Some(legacy) = &e.legacy {
            if !is_cpp_ident(legacy) {
                return Err(format!("bad legacy ident: {legacy}"));
            }
            let mut lparams: Vec<String> = vec!["CEntity issuer".to_string()];
            lparams.extend(e.args.iter().map(|a| arg_param(a).to_string()));
            lparams.push("Hash32 tag_hash = 0".to_string());
            lparams.push("float dedup_window_sec = 0.05f".to_string());
            builders.push(format!(
                "// Retired handwritten spelling of {} (identical defaults).\n[[deprecated(\"используйте orders::{} с OrderOpts\")]]\ninline bool {}({}) noexcept {{\n  return {}({}, OrderOpts{{.prio = Enum::OrderPriority::{}, .tag_hash = tag_hash, .dedup = Duration{{dedup_window_sec}}}});\n}}",
                e.ident,
                e.ident,
                legacy,
                lparams.join(", "),
                e.ident,
                fwd.join(", "),
                e.prio
            ));
        }
        // CNPC unit method over the helper above (ability-less orders only).
        if let Some(mname) = unit_method_name(&e.ident, &e.args) {
            let mut mparams: Vec<String> = Vec::new();
            for a in &e.args {
                mparams.push(unit_param(&e.ident, a)?.to_string());
            }
            let mut margs: Vec<String> = vec!["*this".to_string()];
            for a in &e.args {
                margs.push(unit_fwd(&e.ident, a)?.to_string());
            }
            let mut mdef = String::new();
            // No bare `Stop()`/`Taunt()`/`Continue()`/`CancelVectorTarget()`:
            // the legacy `M(bool queue = false)` overloads make a zero-arg
            // form ambiguous at every bare call site, so those four keep
            // only the OrderOpts form (bare calls stay on the legacy path).
            let has_legacy_bare = matches!(
                mname.as_str(),
                "Stop" | "Taunt" | "Continue" | "CancelVectorTarget"
            );
            if e.args.is_empty() && !has_legacy_bare {
                mdef.push_str(&format!(
                    "inline void CNPC::{mname}() const noexcept {{\n  orders::{ident}(*this);\n}}\n\n",
                    mname = mname,
                    ident = e.ident
                ));
            }
            let sig = if mparams.is_empty() {
                "orders::OrderOpts opts".to_string()
            } else {
                mparams.push("orders::OrderOpts opts".to_string());
                mparams.join(", ")
            };
            mdef.push_str(&format!(
                "inline void CNPC::{mname}({sig}) const noexcept {{\n  orders::{ident}({margs}, opts);\n}}",
                mname = mname,
                sig = sig,
                ident = e.ident,
                margs = margs.join(", ")
            ));
            units.push(mdef);
        }
    }

    let orders_hpp = format!(
        "#pragma once\n\n{banner}\n\n#include <array>\n#include <cstdint>\n\nnamespace dota::Enum {{\n\nenum class UnitOrder : uint32_t {{\n{}\n}};\n\n// Bitmask of OrderEvent fields populated by an order.\ninline constexpr uint8_t kOrderArgTarget = 1u;\ninline constexpr uint8_t kOrderArgPos = 2u;\ninline constexpr uint8_t kOrderArgDir = 4u;\ninline constexpr uint8_t kOrderArgAbility = 8u;\ninline constexpr uint8_t kOrderArgNum = 16u;\n\nstruct OrderDescriptor {{\n  UnitOrder id;\n  const char *schema_name;\n  uint8_t args;\n  const char *doc;\n}};\n\ninline constexpr OrderDescriptor kOrderDescriptors[{}] = {{\n{}\n}};\n\nconstexpr const OrderDescriptor *FindOrderDescriptor(UnitOrder id) noexcept {{\n  for (const auto &d : kOrderDescriptors) {{\n    if (d.id == id) return &d;\n  }}\n  return nullptr;\n}}\n\n}} // namespace dota::Enum\n",
        enum_rows.join("\n"),
        entries.len(),
        desc_rows.join("\n")
    );
    let issue_hpp = format!(
        "#pragma once\n\n{banner}\n\n#include \"dota/entities.hpp\"\n#include \"dota/generated/orders.gen.hpp\"\n#include \"dota/orders.hpp\"\n#include \"dota/types.hpp\"\n\nnamespace dota::orders {{\n\n// Forward declaration: defined in dota/orders.hpp (canonical home since\n// SAM-63, sec. 4.3; umbrella_parity.hpp is only a compat shim). Declared\n// here so the generated helpers below do not depend on include order.\ninline bool SubmitTagged(const TaggedOrderAbi &ord) noexcept;\n\n{}\n\n}} // namespace dota::orders\n\n// Unit methods (SAM-134): thin CNPC wrappers over the helpers above\n// (SubmitTagged transport), declared on CNPC in dota/entities.hpp.\n// Ability orders (CastOn/CastAt) stay free functions only (K6).\nnamespace dota {{\n\n{}\n\n}} // namespace dota\n",
        builders.join("\n\n"),
        units.join("\n\n")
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
    fn unit_param_rejects_unknown_args() {
        assert_eq!(unit_param("MoveToPosition", "pos").unwrap(), "Vector pos");
        assert!(unit_param("Stop", "wine").is_err());
        assert!(unit_fwd("Stop", "wine").is_err());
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
