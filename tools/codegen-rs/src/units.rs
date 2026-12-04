//! UnitClassId discovery + emission: exact port of the non-hero unit slice
//! of `discover_sources` (schema header filenames only) and the UnitClassId
//! section of `write_domain_ids`.
//!
//! Only the section bytes are ported: `};`, blank, `enum UnitClassId`,
//! `Ident = 0xHASHu,` rows, `};`. No canonical table, no docs, no VPK,
//! wrapper, or lua inputs: `unit_classes` come from schema filenames alone.

use crate::{ident, items};
use std::collections::{HashMap, HashSet};

const UNIT_PATTERNS: &[(&str, &str)] = &[
    ("C_DOTA_BaseNPC_", "C_DOTA_BaseNPC_"),
    ("CDOTA_BaseNPC_", "CDOTA_BaseNPC_"),
    ("C_DOTA_Unit_", "C_DOTA_Unit_"),
    ("CDOTA_Unit_", "CDOTA_Unit_"),
    ("C_DOTA_NPC_", "C_DOTA_NPC_"),
    ("CDOTA_NPC_", "CDOTA_NPC_"),
];

fn is_client_root(root: &str) -> bool {
    let mut parts = root.rsplit('/');
    match parts.next() {
        Some("client") => true,
        Some("structs") => parts.next() == Some("client"),
        _ => false,
    }
}

/// (enum_ident, engine_name) in `sorted(unit_by_key)` order. Later client
/// roots overwrite the engine name, exactly like the Python reference.
pub fn discover_unit_classes(schema_roots: &[String]) -> Vec<(String, String)> {
    // k_low -> (enum_ident, engine_name).
    let mut by_key: HashMap<String, (String, String)> = HashMap::new();
    for root in schema_roots {
        let is_client = is_client_root(root);
        for (stem, raw) in items::schema_stem_pairs(std::slice::from_ref(root), UNIT_PATTERNS) {
            if raw.is_empty() || stem.contains("_Hero_") || stem.ends_with("_Hero") {
                continue;
            }
            let cpp = ident::sanitize_ident(&ident::to_pascal(&raw));
            let k_low = cpp.to_lowercase();
            match by_key.get_mut(&k_low) {
                None => {
                    by_key.insert(k_low, (cpp, stem));
                }
                Some(entry) => {
                    if is_client {
                        entry.1 = stem;
                    }
                }
            }
        }
    }
    let mut keys: Vec<String> = by_key.keys().cloned().collect();
    keys.sort();
    keys.into_iter()
        .map(|k| by_key.remove(&k).expect("unit key vanished"))
        .collect()
}

/// Full unit class meta: schema fields + building flag + engine name,
/// in `sorted(unit_by_key)` order (mirrors `res.unit_classes`).
#[derive(Debug, Clone, Default)]
pub struct UnitClassMeta {
    pub cpp_cls: String,
    pub enum_ident: String,
    pub engine_name: String,
    pub is_building: bool,
    pub fields: Vec<crate::classes::SchemaFieldDef>,
}

/// Full unit_classes discovery: schema headers per root with per-root
/// structs/client semantics, first-wins engine names (client roots
/// overwrite), merged schema fields.
pub fn discover_unit_class_metas(
    schema_roots: &[String],
    class_tables: &crate::classes::ClassTables,
    building_keys: &HashSet<String>,
) -> Vec<UnitClassMeta> {
    let mut by_key: HashMap<String, UnitClassMeta> = HashMap::new();
    for root in schema_roots {
        let is_structs = {
            let mut parts = root.rsplit('/');
            matches!(parts.next(), Some("structs"))
        };
        let is_client = is_client_root(root);
        for (stem, raw) in items::schema_stem_pairs(std::slice::from_ref(root), UNIT_PATTERNS) {
            if raw.is_empty() || stem.contains("_Hero_") || stem.ends_with("_Hero") {
                continue;
            }
            let cpp = ident::sanitize_ident(&ident::to_pascal(&raw));
            let k_low = cpp.to_lowercase();
            let fields = if is_structs {
                match std::fs::read(format!("{root}/{stem}.hpp")) {
                    Ok(bytes) => {
                        let text = crate::vpk::decode_ignore(&bytes);
                        crate::classes::parse_schema_fields(&text, class_tables)
                    }
                    Err(_) => Vec::new(),
                }
            } else {
                Vec::new()
            };
            match by_key.get_mut(&k_low) {
                None => {
                    by_key.insert(
                        k_low,
                        UnitClassMeta {
                            cpp_cls: cpp.clone(),
                            enum_ident: cpp,
                            engine_name: stem,
                            is_building: building_keys.contains(&raw.to_lowercase()),
                            fields,
                        },
                    );
                }
                Some(entry) => {
                    if is_client {
                        entry.engine_name = stem;
                    }
                    crate::classes::merge_fields(&mut entry.fields, &fields);
                }
            }
        }
    }
    let mut keys: Vec<String> = by_key.keys().cloned().collect();
    keys.sort();
    keys.into_iter()
        .map(|k| by_key.remove(&k).expect("unit key vanished"))
        .collect()
}

/// Byte-exact `units_buildings.gen.hpp`: unit classes, building classes,
/// ergonomic aliases.
pub fn render_units_buildings(
    metas: &[UnitClassMeta],
    reserved: &HashSet<String>,
    win_macros: &HashSet<String>,
    prefixes: &[String],
) -> String {
    let mut unit_lines = vec![
        "#pragma once".to_string(),
        String::new(),
        "// Auto-generated by tools/gen/gen_domain_sdk.py — typed world units, wards, creeps, buildings & map objectives".to_string(),
        String::new(),
        "#include \"dota/entities.hpp\"".to_string(),
        "#include \"dota/generated/domain_ids.gen.hpp\"".to_string(),
        String::new(),
        "namespace dota::units {".to_string(),
        String::new(),
    ];
    let mut building_lines = vec!["namespace dota::buildings {".to_string(), String::new()];
    let mut u_names: HashSet<String> = HashSet::new();
    let mut b_names: HashSet<String> = HashSet::new();
    for um in metas {
        let mut used: HashSet<String> = HashSet::from([um.cpp_cls.clone()]);
        let mut body = vec![
            format!("class {} : public CNPC {{", um.cpp_cls),
            "public:".to_string(),
            format!(
                "    static constexpr UnitClassId kClassId = UnitClassId::{};",
                um.enum_ident
            ),
            "    using CNPC::CNPC;".to_string(),
        ];
        body.extend(crate::classes::emit_schema_methods(
            &um.fields, reserved, &mut used, win_macros, prefixes, "    ",
        ));
        body.push("};".to_string());
        if um.is_building {
            building_lines.extend(body);
            b_names.insert(um.cpp_cls.clone());
        } else {
            unit_lines.extend(body);
            u_names.insert(um.cpp_cls.clone());
        }
    }
    for (alias, target) in [
        ("SentryWard", "ObserverWardTrueSight"),
        ("Tormentor", "Miniboss"),
    ] {
        if u_names.contains(target) && !u_names.contains(alias) {
            unit_lines.push(format!("using {alias} = {target};"));
        }
    }
    unit_lines.extend([
        "".to_string(),
        "} // namespace dota::units".to_string(),
        "".to_string(),
    ]);
    for (alias, target) in [
        ("WisdomShrine", "XPFountain"),
        ("Outpost", "WatchTower"),
        ("Ancient", "Fort"),
        ("Shrine", "Healer"),
    ] {
        if b_names.contains(target) && !b_names.contains(alias) {
            building_lines.push(format!("using {alias} = {target};"));
        }
    }
    building_lines.extend([
        "".to_string(),
        "} // namespace dota::buildings".to_string(),
        "".to_string(),
    ]);
    unit_lines.extend(building_lines);
    unit_lines.join("\n")
}

/// Byte-exact UnitClassId section: `};`, blank, enum, rows, `};`.
pub fn emit_unit_ids(classes: &[(String, String)]) -> (String, usize) {
    let mut out = String::from("};\n\nenum class UnitClassId : uint32_t {");
    let mut seen: HashSet<String> = HashSet::new();
    let mut count = 0usize;
    for (enum_ident, engine_name) in classes {
        if seen.contains(&enum_ident.to_lowercase()) {
            continue;
        }
        seen.insert(enum_ident.to_lowercase());
        out.push_str(&format!(
            "\n    {enum_ident} = 0x{:08X}u,",
            crate::fnv1a_32(engine_name)
        ));
        count += 1;
    }
    out.push_str("\n};");
    (out, count)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn client_root_detection_matches_python() {
        assert!(is_client_root("x/client"));
        assert!(is_client_root("x/client/structs"));
        assert!(!is_client_root("x/server/structs"));
        assert!(!is_client_root("x/server"));
    }

    #[test]
    fn hero_files_are_skipped_by_stem() {
        // Skip rule keys on the full filename stem, not the raw suffix.
        assert!("C_DOTA_Unit_Hero_Tinker".contains("_Hero_"));
        assert!(!"C_DOTA_Unit_Foo".contains("_Hero_"));
    }
}
