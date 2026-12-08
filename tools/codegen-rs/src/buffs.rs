//! BuffId discovery + emission: exact port of the buff slice of
//! `discover_sources` (canonical table first, wrapper dump_mod_names.json,
//! schema modifier filenames, lua threat/tether names) and the BuffId
//! section of `write_domain_ids`.
//!
//! Only the section bytes are ported: `};`, blank, `enum BuffId`,
//! `Ident = 0xHASHu,` rows, `};`. Buffs carry no doc lines.

use crate::{ident, items};
use std::collections::{HashMap, HashSet};

#[derive(Debug, serde::Deserialize)]
pub struct CanonicalBuff {
    pub cls: String,
    #[serde(rename = "enumIdent")]
    pub enum_ident: String,
    pub name: String,
}

pub struct BuffDiscoveryInputs<'a> {
    pub canonical: &'a [CanonicalBuff],
    pub wrapper_zip: Option<&'a str>,
    pub schema_roots: Vec<String>,
    pub lua_mod_names: Vec<String>,
}

/// ensure_buff state: known raws/enums plus the norm set that mirrors
/// `buff_norm_to_meta` keys (canon pins count as taken, never appended).
#[derive(Default)]
struct BuffState {
    known_names: HashSet<String>,
    known_enum_low: HashSet<String>,
    norms: HashSet<String>,
}

impl BuffState {
    /// Mirror of `ensure_buff` trimmed to discovery state. Returns the
    /// (enum_ident, m_str) pair when a new extra_buffs row is appended.
    fn ensure(
        &mut self,
        enum_ident: &str,
        m_str: &str,
        canon_norms: &HashMap<String, String>,
    ) -> Option<(String, String)> {
        let raw = m_str.strip_prefix("modifier_").unwrap_or(m_str);
        let norm = items::norm_short(&raw.to_lowercase());
        if canon_norms.contains_key(&norm) {
            return None;
        }
        let appended = if !self.norms.contains(&norm) {
            self.norms.insert(norm);
            if !self.known_names.contains(m_str)
                && !self.known_enum_low.contains(&enum_ident.to_lowercase())
            {
                self.known_names.insert(m_str.to_string());
                self.known_enum_low.insert(enum_ident.to_lowercase());
                Some((enum_ident.to_string(), m_str.to_string()))
            } else {
                None
            }
        } else {
            None
        };
        appended
    }
}

/// `(enum_ident, modifier_name)` from dump_mod_names.json, file order.
fn wrapper_mod_names(zip_path: &str) -> Result<Vec<(String, String)>, String> {
    let file = std::fs::File::open(zip_path)
        .map_err(|e| format!("cannot open wrapper zip {zip_path}: {e}"))?;
    let mut zip = zip::ZipArchive::new(file)
        .map_err(|e| format!("cannot open wrapper zip {zip_path}: {e}"))?;
    const INNER: &str = "wrapper-master/tools/dumps/dump_mod_names.json";
    let mut names: Vec<String> = Vec::new();
    for s in zip.file_names() {
        names.push(
            s.map_err(|e| format!("bad zip name in {zip_path}: {e}"))?
                .into_owned(),
        );
    }
    if !names.iter().any(|n| n == INNER) {
        return Ok(Vec::new());
    }
    let mut entry = zip
        .by_name(INNER)
        .map_err(|e| format!("cannot read {INNER}: {e}"))?;
    let mut buf = Vec::new();
    use std::io::Read as _;
    entry
        .read_to_end(&mut buf)
        .map_err(|e| format!("cannot read {INNER}: {e}"))?;
    let text = crate::vpk::decode_ignore(&buf);
    let raw: serde_json::Value =
        serde_json::from_str(&text).map_err(|e| format!("cannot parse {INNER}: {e}"))?;
    let mut out = Vec::new();
    if let Some(arr) = raw.as_array() {
        for entry in arr {
            let m = match entry.as_array().and_then(|a| a.first()) {
                Some(v) => match v.as_str() {
                    Some(s) => s,
                    None => continue,
                },
                None => continue,
            };
            if !m.starts_with("modifier_") {
                continue;
            }
            let enum_ident = ident::sanitize_ident(&format!(
                "Modifier_{}",
                ident::to_pascal(&m["modifier_".len()..])
            ));
            out.push((enum_ident, m.to_string()));
        }
    }
    Ok(out)
}

/// Full extra_buffs in reference order.
pub fn discover_extra_buffs(inp: &BuffDiscoveryInputs) -> Result<Vec<(String, String)>, String> {
    let canon_norms: HashMap<String, String> = inp
        .canonical
        .iter()
        .map(|e| {
            (
                items::norm_short(
                    &e.name
                        .strip_prefix("modifier_")
                        .unwrap_or(&e.name)
                        .to_lowercase(),
                ),
                e.cls.clone(),
            )
        })
        .collect();
    let mut st = BuffState::default();
    for e in inp.canonical {
        st.known_names.insert(e.name.clone());
        st.known_enum_low.insert(e.enum_ident.to_lowercase());
    }
    let mut extras: Vec<(String, String)> = Vec::new();

    // 1. wrapper-master dump_mod_names.json (file order).
    if let Some(z) = inp.wrapper_zip {
        for (enum_ident, m) in wrapper_mod_names(z)? {
            if let Some(row) = st.ensure(&enum_ident, &m, &canon_norms) {
                extras.push(row);
            }
        }
    }

    // 2. schema CDOTA_Modifier_*.hpp filenames.
    for raw in items::schema_stems(&inp.schema_roots, &[("CDOTA_Modifier_", "CDOTA_Modifier_")]) {
        if raw.is_empty() {
            continue;
        }
        let enum_ident = ident::sanitize_ident(&format!("Modifier_{}", ident::to_pascal(&raw)));
        let m_str = format!("modifier_{}", ident::to_snake(&raw));
        if let Some(row) = st.ensure(&enum_ident, &m_str, &canon_norms) {
            extras.push(row);
        }
    }

    // 3. lua threat/tether modifier names.
    {
        let mut mnames = inp.lua_mod_names.clone();
        mnames.sort();
        let mut known_hashes: HashSet<u32> = inp
            .canonical
            .iter()
            .map(|e| crate::fnv1a_32(&e.name))
            .chain(extras.iter().map(|(_, n)| crate::fnv1a_32(n)))
            .collect();
        let mut used_low: HashSet<String> = inp
            .canonical
            .iter()
            .map(|e| e.enum_ident.to_lowercase())
            .chain(
                extras
                    .iter()
                    .map(|(c, _)| ident::sanitize_ident(c).to_lowercase()),
            )
            .collect();
        for mname in mnames {
            if !mname.starts_with("modifier_") {
                continue;
            }
            let h = crate::fnv1a_32(&mname);
            if known_hashes.contains(&h) {
                continue;
            }
            known_hashes.insert(h);
            let cls = items::unique_ident(
                &format!("Modifier_{}", ident::to_pascal(&mname["modifier_".len()..])),
                &mut used_low,
                "Modifier_Custom",
            );
            extras.push((cls, mname));
        }
    }

    Ok(extras)
}

/// Full buff class discovery: canonical field merges plus the sorted
/// `all_buff_structs` list, mirroring `ensure_buff` + the norm-sorted
/// drain + the Lua threat/tether tail of `augment_discovery_from_lua`.
/// `extra_buffs` rows are computed internally (hash seeding only);
/// `write_buffs_header` never emits them directly.
#[derive(Default)]
pub struct BuffClassDiscovery {
    pub structs: Vec<(String, String, Vec<crate::classes::SchemaFieldDef>)>,
    pub canon_fields: HashMap<String, Vec<crate::classes::SchemaFieldDef>>,
}

pub struct BuffClassInputs<'a> {
    pub canonical: &'a [CanonicalBuff],
    pub wrapper_zip: Option<&'a str>,
    pub schema_roots: Vec<String>,
    pub lua_mod_names: Vec<String>,
    pub class_tables: Option<&'a crate::classes::ClassTables>,
}

pub fn discover_buff_classes(inp: &BuffClassInputs) -> Result<BuffClassDiscovery, String> {
    let mut disc = BuffClassDiscovery::default();
    let canon_norms: HashMap<String, String> = inp
        .canonical
        .iter()
        .map(|e| {
            (
                items::norm_short(
                    &e.name
                        .strip_prefix("modifier_")
                        .unwrap_or(&e.name)
                        .to_lowercase(),
                ),
                e.cls.clone(),
            )
        })
        .collect();
    let mut known_names: HashSet<String> = inp.canonical.iter().map(|e| e.name.clone()).collect();
    let mut known_enum_low: HashSet<String> = inp
        .canonical
        .iter()
        .map(|e| e.enum_ident.to_lowercase())
        .collect();
    // norm -> (enum_ident, m_str, fields), mirroring buff_norm_to_meta.
    let mut meta: HashMap<String, (String, String, Vec<crate::classes::SchemaFieldDef>)> =
        HashMap::new();
    let mut extras: Vec<(String, String)> = Vec::new();
    let mut ensure =
        |enum_ident: &str,
         m_str: &str,
         fields: Option<Vec<crate::classes::SchemaFieldDef>>,
         disc: &mut BuffClassDiscovery,
         meta: &mut HashMap<String, (String, String, Vec<crate::classes::SchemaFieldDef>)>,
         known_names: &mut HashSet<String>,
         known_enum_low: &mut HashSet<String>,
         extras: &mut Vec<(String, String)>| {
            let raw = m_str.strip_prefix("modifier_").unwrap_or(m_str);
            let norm = items::norm_short(&raw.to_lowercase());
            if let Some(canon_cls) = canon_norms.get(&norm) {
                if let Some(f) = fields {
                    if !f.is_empty() {
                        let dst = disc.canon_fields.entry(canon_cls.clone()).or_default();
                        crate::classes::merge_fields(dst, &f);
                    }
                }
                return;
            }
            if !meta.contains_key(&norm) {
                if !known_names.contains(m_str)
                    && !known_enum_low.contains(&enum_ident.to_lowercase())
                {
                    known_names.insert(m_str.to_string());
                    known_enum_low.insert(enum_ident.to_lowercase());
                    extras.push((enum_ident.to_string(), m_str.to_string()));
                }
                meta.insert(
                    norm,
                    (
                        enum_ident.to_string(),
                        m_str.to_string(),
                        fields.unwrap_or_default(),
                    ),
                );
            } else if let Some(f) = fields {
                if let Some(slot) = meta.get_mut(&norm) {
                    crate::classes::merge_fields(&mut slot.2, &f);
                }
            }
        };

    // 1. wrapper-master dump_mod_names.json (file order, no fields).
    if let Some(z) = inp.wrapper_zip {
        for (enum_ident, m) in wrapper_mod_names(z)? {
            ensure(
                &enum_ident,
                &m,
                None,
                &mut disc,
                &mut meta,
                &mut known_names,
                &mut known_enum_low,
                &mut extras,
            );
        }
    }

    // 2. schema CDOTA_Modifier_*.hpp (per root, fields on structs roots).
    for root in &inp.schema_roots {
        let is_structs = {
            let mut parts = root.rsplit('/');
            matches!(parts.next(), Some("structs"))
        };
        for (stem, raw) in items::schema_stem_pairs(
            std::slice::from_ref(root),
            &[("CDOTA_Modifier_", "CDOTA_Modifier_")],
        ) {
            if raw.is_empty() {
                continue;
            }
            let enum_ident = ident::sanitize_ident(&format!("Modifier_{}", ident::to_pascal(&raw)));
            let m_str = format!("modifier_{}", ident::to_snake(&raw));
            let fields = if is_structs {
                match (
                    inp.class_tables,
                    std::fs::read(format!("{root}/{stem}.hpp")),
                ) {
                    (Some(tables), Ok(bytes)) => {
                        let text = crate::vpk::decode_ignore(&bytes);
                        let f = crate::classes::parse_schema_fields(&text, tables);
                        if f.is_empty() {
                            None
                        } else {
                            Some(f)
                        }
                    }
                    _ => None,
                }
            } else {
                None
            };
            ensure(
                &enum_ident,
                &m_str,
                fields,
                &mut disc,
                &mut meta,
                &mut known_names,
                &mut known_enum_low,
                &mut extras,
            );
        }
    }

    // 3. norm-sorted drain into all_buff_structs (canonical pins skipped).
    let mut seen_low: HashSet<String> =
        inp.canonical.iter().map(|e| e.cls.to_lowercase()).collect();
    let mut norms: Vec<String> = meta.keys().cloned().collect();
    norms.sort();
    for norm in norms {
        // Oracle stores (enum_ident, enum_ident, fields): struct name and
        // kId are the SAME Pascal ident, never the snake modifier name.
        let (s_cls, _, b_fields) = meta.remove(&norm).unwrap_or_default();
        if seen_low.contains(&s_cls.to_lowercase()) {
            continue;
        }
        seen_low.insert(s_cls.to_lowercase());
        disc.structs.push((s_cls.clone(), s_cls, b_fields));
    }

    // 4. Lua threat/tether tail (empty structs unless the class is taken).
    {
        let mut mnames = inp.lua_mod_names.clone();
        mnames.sort();
        let mut known_hashes: HashSet<u32> = inp
            .canonical
            .iter()
            .map(|e| crate::fnv1a_32(&e.name))
            .chain(extras.iter().map(|(_, n)| crate::fnv1a_32(n)))
            .collect();
        let mut used_enum_low: HashSet<String> = inp
            .canonical
            .iter()
            .map(|e| e.enum_ident.to_lowercase())
            .chain(
                extras
                    .iter()
                    .map(|(c, _)| ident::sanitize_ident(c).to_lowercase()),
            )
            .collect();
        let mut used_cls_low: HashSet<String> = disc
            .structs
            .iter()
            .map(|(c, _, _)| c.to_lowercase())
            .chain(inp.canonical.iter().map(|e| e.cls.to_lowercase()))
            .collect();
        for mname in mnames {
            if !mname.starts_with("modifier_") {
                continue;
            }
            let h = crate::fnv1a_32(&mname);
            if known_hashes.contains(&h) {
                continue;
            }
            known_hashes.insert(h);
            let enum_ident = items::unique_ident(
                &format!("Modifier_{}", ident::to_pascal(&mname["modifier_".len()..])),
                &mut used_enum_low,
                "Modifier_Custom",
            );
            if !used_cls_low.contains(&enum_ident.to_lowercase()) {
                used_cls_low.insert(enum_ident.to_lowercase());
                disc.structs
                    .push((enum_ident.clone(), enum_ident, Vec::new()));
            }
        }
    }

    Ok(disc)
}

/// Byte-exact `buffs.gen.hpp`: canonical structs (ArcFluxAlone pinned),
/// then every `all_buff_structs` row, one-line when fieldless.
pub fn render_buffs_header(
    canonical: &[CanonicalBuff],
    disc: &BuffClassDiscovery,
    tables: &crate::classes::ClassTables,
) -> Vec<String> {
    let reserved: HashSet<String> = tables.modifier_base_reserved.iter().cloned().collect();
    let win: HashSet<String> = tables.cpp_win_macros.iter().cloned().collect();
    let mut lines = vec![
        "#pragma once".to_string(),
        String::new(),
        "// Auto-generated by tools/gen/gen_domain_sdk.py — all 3697+ buffs & schema modifiers"
            .to_string(),
        String::new(),
        "#include \"dota/entities.hpp\"".to_string(),
        "#include \"dota/generated/domain_ids.gen.hpp\"".to_string(),
        String::new(),
        "namespace dota::buffs {".to_string(),
        String::new(),
    ];
    for e in canonical {
        let mut used: HashSet<String> = HashSet::from([e.cls.clone()]);
        lines.extend([
            format!("struct {} : CModifier {{", e.cls),
            "    using CModifier::CModifier;".to_string(),
            format!(
                "    static constexpr BuffId kId = BuffId::{};",
                e.enum_ident
            ),
        ]);
        if e.cls == "ArcFluxAlone" {
            used.insert("IsTargetAlone".to_string());
            lines.extend([
                "    bool IsTargetAlone() const noexcept {".to_string(),
                "        return low::GetField<float>(Id(), low::kClientMod(), Hash(\"m_flSoloBonus\")).ValueOr(1.0f) > 0.0f;"
                    .to_string(),
                "    }".to_string(),
            ]);
        }
        if let Some(cfields) = disc.canon_fields.get(&e.cls) {
            if !cfields.is_empty() {
                lines.extend(crate::classes::emit_schema_methods(
                    cfields,
                    &reserved,
                    &mut used,
                    &win,
                    &tables.field_prefixes,
                    "    ",
                ));
            }
        }
        lines.push("};".to_string());
    }
    lines.push(String::new());
    for (struct_cls, buff_enum, sfields) in &disc.structs {
        if sfields.is_empty() {
            lines.push(format!(
                "struct {struct_cls} : CModifier {{ using CModifier::CModifier; static constexpr BuffId kId = BuffId::{buff_enum}; }};"
            ));
        } else {
            lines.extend([
                format!("struct {struct_cls} : CModifier {{"),
                "    using CModifier::CModifier;".to_string(),
                format!("    static constexpr BuffId kId = BuffId::{buff_enum};"),
            ]);
            lines.extend(crate::classes::emit_schema_methods(
                sfields,
                &reserved,
                &mut HashSet::from([struct_cls.clone()]),
                &win,
                &tables.field_prefixes,
                "    ",
            ));
            lines.push("};".to_string());
        }
    }
    lines.push(String::new());
    lines.push("} // namespace dota::buffs".to_string());
    lines.push(String::new());
    lines
}

/// Byte-exact BuffId section: `};`, blank, enum, member rows, `};`.
pub fn emit_buff_ids(canonical: &[CanonicalBuff], extras: &[(String, String)]) -> (String, usize) {
    let mut out = String::from("};\n\nenum class BuffId : uint32_t {");
    let mut seen: HashSet<String> = HashSet::new();
    let mut count = 0usize;
    for e in canonical {
        seen.insert(e.enum_ident.to_lowercase());
        out.push_str(&format!(
            "\n    {} = 0x{:08X}u,",
            e.enum_ident,
            crate::fnv1a_32(&e.name)
        ));
        count += 1;
    }
    for (enum_ident, bname) in extras {
        let ident_ = ident::sanitize_ident(enum_ident);
        if seen.contains(&ident_.to_lowercase()) {
            continue;
        }
        seen.insert(ident_.to_lowercase());
        out.push_str(&format!(
            "\n    {ident_} = 0x{:08X}u,",
            crate::fnv1a_32(bname)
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
    fn buff_norm_matches_python() {
        // norm = strip non-alnum of the lowercased suffix.
        assert_eq!(
            items::norm_short(&"fountain_aura_buff".to_lowercase()),
            "fountainaurabuff"
        );
        assert_eq!(
            items::norm_short(&"rune_arcane".to_lowercase()),
            "runearcane"
        );
    }

    #[test]
    fn ensure_dedups_by_norm_then_name() {
        let mut st = BuffState::default();
        let canon = HashMap::from([("fountainaurabuff".to_string(), "FountainAura".to_string())]);
        // Canonical pin: never appended.
        assert!(st
            .ensure(
                "Modifier_FountainAuraBuff",
                "modifier_fountain_aura_buff",
                &canon
            )
            .is_none());
        // New norm: appended once, second call is a no-op.
        assert!(st
            .ensure("Modifier_X", "modifier_x_custom", &canon)
            .is_some());
        assert!(st
            .ensure("Modifier_X", "modifier_x_custom", &canon)
            .is_none());
    }
}
