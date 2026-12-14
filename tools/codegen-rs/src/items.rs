//! ItemId discovery + emission: exact port of the item slice of
//! `discover_sources` (canonical table first, then wrapper item stems,
//! schema header filenames, VPK items, lua inames) and the ItemId section
//! of `write_domain_ids`.
//!
//! Only the section bytes are ported: `};`, blank, `enum class ItemId`,
//! `///` doc lines from localization, `Ident = 0xHASHu,` rows, `};`.

use crate::{ident, kv, vpk};
use std::collections::{HashMap, HashSet};

#[derive(Debug, serde::Deserialize)]
pub struct ItemSpecial {
    pub field: String,
    #[serde(rename = "type")]
    pub type_: String,
    pub key: String,
}

#[derive(Debug, serde::Deserialize)]
#[allow(dead_code)] // cls/class/specials feed future emitters; section needs enum+name
pub struct CanonicalItem {
    pub cls: String,
    #[serde(rename = "enumIdent")]
    pub enum_ident: String,
    pub name: String,
    pub class: String,
    pub specials: Vec<ItemSpecial>,
}

/// Mirror of `norm_key`: lowercase, drop everything outside `[a-z0-9]`.
pub fn norm_short(s: &str) -> String {
    s.chars()
        .flat_map(|c| c.to_lowercase())
        .filter(|c| c.is_ascii_alphanumeric())
        .collect()
}

/// Mirror of `unique_ident` (lua phase): sanitized candidate or prefix,
/// suffixed `_2`, `_3`, ... on collision. Mutates the used set exactly
/// like the Python reference.
pub fn unique_ident(cand_pascal: &str, used_low: &mut HashSet<String>, prefix: &str) -> String {
    let base = {
        let s = ident::sanitize_ident(cand_pascal);
        if s.is_empty() {
            prefix.to_string()
        } else {
            s
        }
    };
    if !used_low.contains(&base.to_lowercase()) {
        used_low.insert(base.to_lowercase());
        return base;
    }
    let mut n = 2u32;
    loop {
        let out = format!("{base}_{n}");
        if !used_low.contains(&out.to_lowercase()) {
            used_low.insert(out.to_lowercase());
            return out;
        }
        n += 1;
    }
}

/// Mirror of the `isdk_roots` resolution: `$dump/internal-sdk` (or the dump
/// dir itself) `client/structs, client, server/structs, server`, then the
/// repo `third_party/internal-sdk/client/structs` checkout.
pub fn schema_roots(dump_dir: Option<&str>, repo_root: &str) -> Vec<String> {
    let mut roots = Vec::new();
    if let Some(d) = dump_dir {
        let cand = format!("{d}/internal-sdk");
        let base = if std::path::Path::new(&cand).exists() {
            cand
        } else {
            d.to_string()
        };
        for sub in ["client/structs", "client", "server/structs", "server"] {
            let p = format!("{base}/{sub}");
            if std::path::Path::new(&p).exists() {
                roots.push(p);
            }
        }
    }
    let tp = format!("{repo_root}/third_party/internal-sdk/client/structs");
    if std::path::Path::new(&tp).exists() && !roots.contains(&tp) {
        roots.push(tp);
    }
    roots
}

/// Sorted stem list of `C_DOTA_Item_*.hpp` / `CDOTA_Item_*.hpp` per root,
/// patterns in reference order.
/// Sorted (filename stem, stripped raw) pairs for filename-based discovery
/// (schema headers). `pats` are (glob-marker, strip-prefix) in reference
/// order; sorting mirrors Python `sorted(glob)`: `Path` normcase
/// (case-insensitive).
pub(crate) fn schema_stem_pairs(roots: &[String], pats: &[(&str, &str)]) -> Vec<(String, String)> {
    let mut out = Vec::new();
    for root in roots {
        let dir = match std::fs::read_dir(root) {
            Ok(d) => d,
            Err(_) => continue,
        };
        let mut files: Vec<String> = Vec::new();
        for e in dir.flatten() {
            if let Some(n) = e.file_name().to_str() {
                files.push(n.to_string());
            }
        }
        // Python sorts `Path` objects (normcase: case-insensitive), NOT
        // strings. Byte order would misplace `Ring_Of_*` vs `RingOf*`.
        files.sort_by_key(|f| f.to_lowercase());
        for (marker, prefix) in pats {
            for f in &files {
                if f.starts_with(marker) && f.ends_with(".hpp") {
                    let stem = f.strip_suffix(".hpp").unwrap_or(f).to_string();
                    let raw = stem.strip_prefix(prefix).unwrap_or(&stem).to_string();
                    out.push((stem, raw));
                }
            }
        }
    }
    out
}

/// Sorted raw stems for filename-based discovery (schema headers).
/// `pats` are (glob-marker, strip-prefix) in reference order; sorting
/// mirrors Python `sorted(glob)`: `Path` normcase (case-insensitive).
pub(crate) fn schema_stems(roots: &[String], pats: &[(&str, &str)]) -> Vec<String> {
    schema_stem_pairs(roots, pats)
        .into_iter()
        .map(|(_, raw)| raw)
        .collect()
}

fn schema_item_stems(roots: &[String]) -> Vec<String> {
    schema_stems(
        roots,
        &[
            ("C_DOTA_Item_", "C_DOTA_Item_"),
            ("CDOTA_Item_", "CDOTA_Item_"),
        ],
    )
}

/// Sorted `item_*` stems of `Objects/Items/*.ts` in the wrapper zip.
fn wrapper_item_stems(zip_path: &str) -> Result<Vec<String>, String> {
    let file = std::fs::File::open(zip_path)
        .map_err(|e| format!("cannot open wrapper zip {zip_path}: {e}"))?;
    let mut zip = zip::ZipArchive::new(file)
        .map_err(|e| format!("cannot open wrapper zip {zip_path}: {e}"))?;
    let mut names: Vec<String> = Vec::new();
    for s in zip.file_names() {
        names.push(
            s.map_err(|e| format!("bad zip name in {zip_path}: {e}"))?
                .into_owned(),
        );
    }
    names.sort();
    let mut out = Vec::new();
    for n in names {
        if n.starts_with("wrapper-master/wrapper/Objects/Items/") && n.ends_with(".ts") {
            let stem = n.rsplit('/').next().unwrap_or(&n);
            let stem = stem.strip_suffix(".ts").unwrap_or(stem);
            if stem.starts_with("item_") {
                out.push(stem.to_string());
            }
        }
    }
    Ok(out)
}

/// VPK `scripts/npc/items.txt` blocks (same collect as SpecialKey).
fn vpk_items_map(vpk_dir: &str) -> Result<kv::OrderedMap, String> {
    let vpk = vpk::VpkDir::open(std::path::Path::new(vpk_dir))?;
    let mut items = kv::OrderedMap::new();
    if let Ok(t) = vpk.read_text("scripts/npc/items.txt") {
        crate::discover::collect_ability_blocks(&kv::parse(&t), &mut items);
    }
    Ok(items)
}

pub struct ItemDiscoveryInputs<'a> {
    pub canonical: &'a [CanonicalItem],
    pub wrapper_zip: Option<&'a str>,
    pub vpk_dir: Option<&'a str>,
    pub schema_roots: Vec<String>,
    pub lua_inames: Vec<String>,
    pub lua_behaviors: HashMap<String, Vec<String>>,
    pub class_tables: Option<&'a crate::classes::ClassTables>,
}

/// Full item discovery for the class headers: extras plus schema fields,
/// specials and behaviors keyed for lookup, in reference order.
/// `item_recipes` is the recipe component graph (result, alternatives with
/// consumed masks, recipe gold), in VPK sorted-name order.
#[derive(Default)]
pub struct ItemClassDiscovery {
    pub extras: Vec<(String, String)>,
    pub fields: HashMap<String, Vec<crate::classes::SchemaFieldDef>>,
    pub specials: HashMap<String, Vec<String>>,
    pub behaviors: HashMap<String, HashSet<String>>,
    pub item_recipes: Vec<(String, Vec<(Vec<String>, i64)>, i32)>,
}

impl ItemClassDiscovery {
    fn add_special(&mut self, key: &str, sps: &[String]) {
        if sps.is_empty() {
            return;
        }
        let dst = self.specials.entry(key.to_string()).or_default();
        for sp in sps {
            if !dst.contains(sp) {
                dst.push(sp.clone());
            }
        }
    }

    fn add_beh(&mut self, key: &str, beh: &HashSet<String>) {
        if beh.is_empty() {
            return;
        }
        self.behaviors
            .entry(key.to_string())
            .or_default()
            .extend(beh.iter().cloned());
    }
}

/// Full extra_items pipeline in reference order. Returns `(cls, iname)`
/// pairs plus the lua-phase `used` set state for tests.
pub fn discover_extra_items(inp: &ItemDiscoveryInputs) -> Result<Vec<(String, String)>, String> {
    let mut known_cls: HashSet<String> =
        inp.canonical.iter().map(|e| e.cls.to_lowercase()).collect();
    let mut known_names: HashSet<String> = inp.canonical.iter().map(|e| e.name.clone()).collect();
    let mut extras: Vec<(String, String)> = Vec::new();

    // 1. wrapper-master.zip item stems.
    if let Some(z) = inp.wrapper_zip {
        for iname in wrapper_item_stems(z)? {
            let cls = ident::sanitize_ident(&ident::to_pascal(&iname["item_".len()..]));
            if cls.is_empty() {
                continue;
            }
            if !known_cls.contains(&cls.to_lowercase()) {
                known_names.insert(iname.clone());
                known_cls.insert(cls.to_lowercase());
                extras.push((cls, iname));
            }
        }
    }

    // 2. schema header filenames.
    for raw in schema_item_stems(&inp.schema_roots) {
        let cls = ident::sanitize_ident(&ident::to_pascal(&raw));
        if cls.is_empty() {
            continue;
        }
        if !known_cls.contains(&cls.to_lowercase()) {
            let iname = format!("item_{}", ident::to_snake(&raw));
            known_cls.insert(cls.to_lowercase());
            if !known_names.contains(&iname) {
                known_names.insert(iname.clone());
            }
            extras.push((cls, iname));
        }
    }

    // 3. VPK items.
    if let Some(dir) = inp.vpk_dir {
        let items = vpk_items_map(dir)?;
        let mut aliases: HashMap<String, String> = HashMap::new();
        for e in inp.canonical {
            let short = norm_short(e.name.strip_prefix("item_").unwrap_or(&e.name));
            aliases.insert(short, e.cls.to_lowercase());
            aliases.insert(e.name.to_lowercase(), e.cls.to_lowercase());
        }
        let mut names: Vec<String> = items
            .iter()
            .filter(|(k, _)| k.starts_with("item_"))
            .map(|(k, _)| k.to_string())
            .collect();
        names.sort();
        for iname in names {
            let cls = ident::sanitize_ident(&ident::to_pascal(&iname["item_".len()..]));
            if cls.is_empty() {
                continue;
            }
            if iname.starts_with("item_recipe_") {
                continue;
            }
            let short = norm_short(&iname["item_".len()..]);
            if known_cls.contains(&cls.to_lowercase()) || aliases.contains_key(&short) {
                continue;
            }
            known_names.insert(iname.clone());
            known_cls.insert(cls.to_lowercase());
            extras.push((cls, iname));
        }
    }

    // 4. lua inames.
    {
        let mut inames = inp.lua_inames.clone();
        inames.sort();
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
        for iname in inames {
            if !iname.starts_with("item_") {
                continue;
            }
            let h = crate::fnv1a_32(&iname);
            if known_hashes.contains(&h) {
                continue;
            }
            known_hashes.insert(h);
            let raw = &iname["item_".len()..];
            let fallback: String = raw
                .chars()
                .map(|c| if c.is_ascii_alphanumeric() { c } else { '_' })
                .collect();
            let cls = unique_ident(
                &ident::to_pascal(raw),
                &mut used_low,
                &format!("Item_{fallback}"),
            );
            extras.push((cls, iname));
        }
    }

    Ok(extras)
}

/// Mirror of `item_lookup_keys`: (iname.lower, cls.lower, short).
pub fn item_lookup_keys(cls: &str, iname: &str) -> (String, String, String) {
    let stem = iname.strip_prefix("item_").unwrap_or(iname);
    (
        iname.to_lowercase(),
        cls.to_lowercase(),
        norm_short(&stem.to_lowercase()),
    )
}

fn hardcoded_item_methods(cls: &str, used: &mut HashSet<String>) -> Vec<String> {
    if cls == "BlinkDagger" {
        used.insert("BlinkTowards".to_string());
        return vec![
            "",
            "    bool BlinkTowards(WorldPos target) const noexcept {",
            "        if (!CanCast()) return false;",
            "        CNPC owner = Owner();",
            "        if (!owner) return false;",
            "        WorldPos cur = owner.Pos().ValueOr(Vector{});",
            "        float max_r = MaxBlinkRange().units;",
            "        if (max_r <= 0.0f) max_r = 1200.0f;",
            "        float clamp_r = ClampRange().units;",
            "        if (clamp_r <= 0.0f) clamp_r = 960.0f;",
            "        float dist = cur.Dist2D(target);",
            "        WorldPos dest = target;",
            "        if (dist > max_r && dist > 1.0f) {",
            "            float k = clamp_r / dist;",
            "            dest = WorldPos{cur.x + (target.x - cur.x) * k, cur.y + (target.y - cur.y) * k, target.z};",
            "        }",
            "        CastAt(dest);",
            "        return true;",
            "    }",
        ]
        .into_iter()
        .map(|s| s.to_string())
        .collect();
    }
    if cls == "Bottle" {
        used.insert("StoredRune".to_string());
        used.insert("HasRune".to_string());
        return vec![
            "",
            "    Enum::RuneType StoredRune() const noexcept {",
            "        int32_t r = ReadField<int32_t>(schema::FieldId::m_iStoredRuneType, -1);",
            "        return r >= 0 ? static_cast<Enum::RuneType>(r) : Enum::RuneType::Invalid;",
            "    }",
            "    bool HasRune() const noexcept { return StoredRune() != Enum::RuneType::Invalid; }",
        ]
        .into_iter()
        .map(|s| s.to_string())
        .collect();
    }
    if cls == "PowerTreads" {
        used.insert("ActiveAttribute".to_string());
        used.insert("SwitchTo".to_string());
        return vec![
            "",
            "    Enum::Attribute ActiveAttribute() const noexcept {",
            "        int32_t s = ReadField<int32_t>(schema::FieldId::m_iStat, 0);",
            "        return static_cast<Enum::Attribute>(s);",
            "    }",
            "    Task<void> SwitchTo(Enum::Attribute desired) const noexcept {",
            "        for (int i = 0; i < 3 && ActiveAttribute() != desired; ++i) {",
            "            if (CanTrigger()) Trigger();",
            "            co_await WaitTicks{1};",
            "        }",
            "    }",
        ]
        .into_iter()
        .map(|s| s.to_string())
        .collect();
    }
    Vec::new()
}

/// C*Item base -> K8 ItemOf Target spelling. None keeps the direct base
/// (CVectorTargetItem has no Target spelling; unknown bases stay as-is).
fn item_of_target(base_cls: &str) -> Option<&'static str> {
    match base_cls {
        "CNoTargetItem" => Some("Target::NoTarget"),
        "CTargetedUnitItem" => Some("Target::Unit"),
        "CTargetedPointItem" => Some("Target::Point"),
        "CTargetedPointOrUnitItem" => Some("Target::PointOrUnit"),
        "CToggleItem" => Some("Target::Toggle"),
        "CPassiveItem" => Some("Target::Passive"),
        _ => None,
    }
}

/// One canonical item class body (curated specials, hardcoded methods for
/// BlinkDagger/Bottle/PowerTreads, schema + special methods).
#[allow(clippy::too_many_arguments)]
pub fn render_canonical_item(
    cls: &str,
    enum_ident: &str,
    base_cls: &str,
    field_specs: &[(String, String, String)],
    fields: &[crate::classes::SchemaFieldDef],
    sp_keys: &[String],
    sp_map: &HashMap<String, String>,
    tables: &crate::classes::ClassTables,
    kinds: &crate::kinds::KindTables,
    game: &crate::kinds::GameFacts,
) -> Vec<String> {
    let mut used: HashSet<String> = HashSet::new();
    used.insert(cls.to_string());
    for (mname, _, _) in field_specs {
        used.insert(mname.clone());
    }
    // K8: items derive ItemOf (Target from the C*Item base); the static
    // facts (Cost()/Components()/NeutralTierOf()) and Charges() live in the base.
    let (base_decl, base_use) = match item_of_target(base_cls) {
        Some(t) => (
            format!("ItemOf<{cls}, ItemId::{enum_ident}, {t}>"),
            format!("ItemOf<{cls}, ItemId::{enum_ident}, {t}>"),
        ),
        None => (base_cls.to_string(), base_cls.to_string()),
    };
    let mut lines = vec![
        format!("class {cls} : public {base_decl} {{"),
        "public:".to_string(),
        format!("    static constexpr ItemId kId = ItemId::{enum_ident};"),
        format!("    using Base = {base_use};"),
        "    using Base::Base;".to_string(),
    ];
    // Canonical curated specials render WITHOUT lvl (oracle parity:
    // write_items_header emits the seed loop with no level argument).
    for (mname, rtype, sp_enum) in field_specs {
        lines.push(format!(
            "    {rtype} {mname}() const noexcept {{ return ReadSpecial<{rtype}>(SpecialKey::{sp_enum}); }}"
        ));
    }
    lines.extend(hardcoded_item_methods(cls, &mut used));
    let reserved: HashSet<String> = tables.item_base_reserved.iter().cloned().collect();
    let win: HashSet<String> = tables.cpp_win_macros.iter().cloned().collect();
    if !fields.is_empty() {
        lines.extend(crate::classes::emit_schema_methods(
            fields,
            &reserved,
            &mut used,
            &win,
            &tables.field_prefixes,
            "    ",
        ));
    }
    let pins: HashMap<&str, &str> = kinds
        .pins
        .iter()
        .map(|p| (p.key.as_str(), p.rtype.as_str()))
        .collect();
    let infer = |sp: &str| crate::kinds::infer_special_type(sp, &pins, game, kinds);
    let canon_seed: HashMap<String, (String, String)> = field_specs
        .iter()
        .map(|(m, r, e)| (e.clone(), (m.clone(), r.clone())))
        .collect();
    lines.extend(crate::classes::emit_special_methods(
        sp_keys,
        sp_map,
        &mut used,
        &reserved,
        &infer,
        Some(canon_seed),
        &tables.uniform_aliases,
        "    ",
    ));
    lines.push("};".to_string());
    lines.push("".to_string());
    lines
}

/// One extra item class body (inferred enum id, no curated seeds).
#[allow(clippy::too_many_arguments)]
pub fn render_extra_item(
    cls: &str,
    base_cls: &str,
    fields: &[crate::classes::SchemaFieldDef],
    sp_keys: &[String],
    sp_map: &HashMap<String, String>,
    tables: &crate::classes::ClassTables,
    kinds: &crate::kinds::KindTables,
    game: &crate::kinds::GameFacts,
) -> Vec<String> {
    let mut used: HashSet<String> = HashSet::new();
    used.insert(cls.to_string());
    // K8: same ItemOf base as canonical items (Target from the C*Item base).
    let (base_decl, base_use) = match item_of_target(base_cls) {
        Some(t) => (
            format!("ItemOf<{cls}, ItemId::{cls}, {t}>"),
            format!("ItemOf<{cls}, ItemId::{cls}, {t}>"),
        ),
        None => (base_cls.to_string(), base_cls.to_string()),
    };
    let mut lines = vec![
        format!("class {cls} : public {base_decl} {{"),
        "public:".to_string(),
        format!("    static constexpr ItemId kId = ItemId::{cls};"),
        format!("    using Base = {base_use};"),
        "    using Base::Base;".to_string(),
    ];
    let reserved: HashSet<String> = tables.item_base_reserved.iter().cloned().collect();
    let win: HashSet<String> = tables.cpp_win_macros.iter().cloned().collect();
    if !fields.is_empty() {
        lines.extend(crate::classes::emit_schema_methods(
            fields,
            &reserved,
            &mut used,
            &win,
            &tables.field_prefixes,
            "    ",
        ));
    }
    let pins: HashMap<&str, &str> = kinds
        .pins
        .iter()
        .map(|p| (p.key.as_str(), p.rtype.as_str()))
        .collect();
    let infer = |sp: &str| crate::kinds::infer_special_type(sp, &pins, game, kinds);
    lines.extend(crate::classes::emit_special_methods(
        sp_keys,
        sp_map,
        &mut used,
        &reserved,
        &infer,
        None,
        &tables.uniform_aliases,
        "    ",
    ));
    lines.push("};".to_string());
    lines
}

fn wrapper_item_details(
    zip_path: &str,
) -> Result<Vec<(String, Vec<String>, HashSet<String>)>, String> {
    let file = std::fs::File::open(zip_path)
        .map_err(|e| format!("cannot open wrapper zip {zip_path}: {e}"))?;
    let mut zip = zip::ZipArchive::new(file)
        .map_err(|e| format!("cannot open wrapper zip {zip_path}: {e}"))?;
    let mut names: Vec<String> = Vec::new();
    for s in zip.file_names() {
        names.push(
            s.map_err(|e| format!("bad zip name in {zip_path}: {e}"))?
                .into_owned(),
        );
    }
    names.sort();
    let mut out = Vec::new();
    for n in names {
        if !n.starts_with("wrapper-master/wrapper/Objects/Items/") || !n.ends_with(".ts") {
            continue;
        }
        let stem = n.rsplit('/').next().unwrap_or(&n);
        let stem = stem.strip_suffix(".ts").unwrap_or(stem);
        if !stem.starts_with("item_") {
            continue;
        }
        let mut entry = zip
            .by_name(&n)
            .map_err(|e| format!("cannot read {n}: {e}"))?;
        let mut buf = Vec::new();
        use std::io::Read as _;
        entry
            .read_to_end(&mut buf)
            .map_err(|e| format!("cannot read {n}: {e}"))?;
        let text = vpk::decode_ignore(&buf);
        out.push((
            stem.to_string(),
            crate::discover::find_get_special_value(&text),
            crate::abilities::find_behaviors(&text),
        ));
    }
    Ok(out)
}

/// Full item discovery for the class headers: extras plus schema fields,
/// specials and behaviors keyed for lookup, in reference order.
pub fn discover_item_classes(inp: &ItemDiscoveryInputs) -> Result<ItemClassDiscovery, String> {
    let mut disc = ItemClassDiscovery::default();
    let mut known_cls: HashSet<String> =
        inp.canonical.iter().map(|e| e.cls.to_lowercase()).collect();
    let mut known_names: HashSet<String> = inp.canonical.iter().map(|e| e.name.clone()).collect();
    let canon_aliases: HashMap<String, String> = {
        let mut m = HashMap::new();
        for e in inp.canonical {
            let short = norm_short(e.name.strip_prefix("item_").unwrap_or(&e.name));
            m.insert(short, e.cls.to_lowercase());
            m.insert(e.name.to_lowercase(), e.cls.to_lowercase());
        }
        m
    };

    // 1. wrapper-master.zip items: specials/behaviors keyed, then extras.
    if let Some(z) = inp.wrapper_zip {
        for (iname, sps, beh) in wrapper_item_details(z)? {
            let cls = ident::sanitize_ident(&ident::to_pascal(&iname["item_".len()..]));
            if cls.is_empty() {
                continue;
            }
            if !sps.is_empty() {
                for k in [&cls.to_lowercase(), &iname.to_lowercase()] {
                    disc.add_special(k, &sps);
                }
            }
            if !beh.is_empty() {
                for k in [&cls.to_lowercase(), &iname.to_lowercase()] {
                    disc.add_beh(k, &beh);
                }
            }
            if !known_cls.contains(&cls.to_lowercase()) {
                known_names.insert(iname.clone());
                known_cls.insert(cls.to_lowercase());
                disc.extras.push((cls, iname));
            }
        }
    }

    // 2. schema header filenames (per root: same sort scope as Python).
    for root in &inp.schema_roots {
        let is_structs = {
            let mut parts = root.rsplit('/');
            matches!(parts.next(), Some("structs"))
        };
        for (stem, raw) in schema_stem_pairs(
            std::slice::from_ref(root),
            &[
                ("C_DOTA_Item_", "C_DOTA_Item_"),
                ("CDOTA_Item_", "CDOTA_Item_"),
            ],
        ) {
            let cls = ident::sanitize_ident(&ident::to_pascal(&raw));
            if cls.is_empty() {
                continue;
            }
            if is_structs {
                if let (Some(tables), Ok(bytes)) = (
                    inp.class_tables,
                    std::fs::read(format!("{root}/{stem}.hpp")),
                ) {
                    let text = vpk::decode_ignore(&bytes);
                    let fields = crate::classes::parse_schema_fields(&text, tables);
                    if !fields.is_empty() {
                        let dst = disc.fields.entry(cls.to_lowercase()).or_default();
                        crate::classes::merge_fields(dst, &fields);
                    }
                }
            }
            if !known_cls.contains(&cls.to_lowercase()) {
                let iname = format!("item_{}", ident::to_snake(&raw));
                known_cls.insert(cls.to_lowercase());
                if !known_names.contains(&iname) {
                    known_names.insert(iname.clone());
                }
                disc.extras.push((cls, iname));
            }
        }
    }

    // 3. VPK items: specials/behaviors keyed by cls/short/iname (+alias),
    // then extras with the recipe/alias skips.
    if let Some(dir) = inp.vpk_dir {
        let items = vpk_items_map(dir)?;
        let mut names: Vec<String> = items
            .iter()
            .filter(|(k, _)| k.starts_with("item_"))
            .map(|(k, _)| k.to_string())
            .collect();
        names.sort();
        for iname in names {
            let block = match items.get(&iname) {
                Some(kv::Kv::Table(b)) => b.clone(),
                _ => continue,
            };
            let cls = ident::sanitize_ident(&ident::to_pascal(&iname["item_".len()..]));
            if cls.is_empty() {
                continue;
            }
            let short = norm_short(&iname["item_".len()..]);
            let beh = match block.get("AbilityBehavior") {
                Some(kv::Kv::Str(s)) => s
                    .split(|c: char| c == '|' || c.is_whitespace())
                    .filter(|t| !t.trim().is_empty())
                    .map(|t| t.trim().to_string())
                    .collect::<HashSet<String>>(),
                _ => HashSet::new(),
            };
            let tk_alias = canon_aliases.get(&short).cloned();
            let mut keys = vec![cls.to_lowercase(), short.clone(), iname.to_lowercase()];
            if let Some(a) = tk_alias {
                keys.push(a);
            }
            let sps = crate::discover::extract_kv_special_keys(&block);
            for k in &keys {
                disc.add_special(k, &sps);
                disc.add_beh(k, &beh);
            }
            // Recipe graph (mirrors the ItemRequirements block of the VPK step).
            if let (Some(req), Some(result)) = (
                block.get_table("ItemRequirements"),
                block.get_str("ItemResult"),
            ) {
                if result.starts_with("item_") && !result.starts_with("item_recipe_") {
                    let recipe_cost: i32 = block
                        .get_str("ItemCost")
                        .and_then(|s| s.trim().parse::<i32>().ok())
                        .unwrap_or(0);
                    let mut req_rows: Vec<(&str, &str)> = Vec::new();
                    for (k, v) in req.iter() {
                        if let crate::kv::Kv::Str(s) = v {
                            req_rows.push((k, s.as_str()));
                        }
                    }
                    req_rows.sort();
                    let mut alts: Vec<(Vec<String>, i64)> = Vec::new();
                    for (_, alt) in req_rows {
                        if alt.trim().is_empty() {
                            continue;
                        }
                        let mut comps: Vec<String> = Vec::new();
                        let mut mask: i64 = 0;
                        for p in alt.split(';') {
                            let mut part = p.trim().to_string();
                            if part.is_empty() {
                                continue;
                            }
                            if part.ends_with('*') {
                                mask |= 1i64 << comps.len().min(62);
                                part.pop();
                                part = part.trim().to_string();
                            }
                            if !part.is_empty() {
                                comps.push(part);
                            }
                        }
                        if !comps.is_empty() {
                            alts.push((comps, mask));
                        }
                    }
                    if !alts.is_empty() {
                        disc.item_recipes
                            .push((result.to_string(), alts, recipe_cost));
                    }
                }
            }
            if iname.starts_with("item_recipe_") {
                continue;
            }
            if known_cls.contains(&cls.to_lowercase()) || canon_aliases.contains_key(&short) {
                continue;
            }
            known_names.insert(iname.clone());
            known_cls.insert(cls.to_lowercase());
            disc.extras.push((cls, iname));
        }
    }

    // 4. lua inames (+behaviors keyed by iname/short).
    {
        let lua_beh = inp
            .class_tables
            .map(|t| {
                t.lua_behavior_flags
                    .iter()
                    .map(|e| (e.from.as_str(), e.to.as_str()))
                    .collect::<HashMap<&str, &str>>()
            })
            .unwrap_or_default();
        // Extras come from the item-name list (lua_db.items in the oracle);
        // the behaviors map only supplies behavior flags below.
        let mut inames: Vec<String> = inp.lua_inames.clone();
        inames.sort();
        let mut known_hashes: HashSet<u32> = inp
            .canonical
            .iter()
            .map(|e| crate::fnv1a_32(&e.name))
            .chain(disc.extras.iter().map(|(_, n)| crate::fnv1a_32(n)))
            .collect();
        let mut used_low: HashSet<String> = inp
            .canonical
            .iter()
            .map(|e| e.enum_ident.to_lowercase())
            .chain(
                disc.extras
                    .iter()
                    .map(|(c, _)| ident::sanitize_ident(c).to_lowercase()),
            )
            .collect();
        for iname in inames {
            if !iname.starts_with("item_") {
                continue;
            }
            if let Some(list) = inp.lua_behaviors.get(&iname) {
                let flags: HashSet<String> = list
                    .iter()
                    .filter_map(|b| lua_beh.get(b.as_str()).map(|f| f.to_string()))
                    .collect();
                if !flags.is_empty() {
                    let short = norm_short(&iname["item_".len()..]);
                    for k in [iname.to_lowercase(), short] {
                        disc.add_beh(&k, &flags);
                    }
                }
            }
            let h = crate::fnv1a_32(&iname);
            if known_hashes.contains(&h) {
                continue;
            }
            known_hashes.insert(h);
            let raw = &iname["item_".len()..];
            let fallback: String = raw
                .chars()
                .map(|c| if c.is_ascii_alphanumeric() { c } else { '_' })
                .collect();
            let cls = unique_ident(
                &ident::to_pascal(raw),
                &mut used_low,
                &format!("Item_{fallback}"),
            );
            disc.extras.push((cls, iname));
        }
    }

    Ok(disc)
}

/// Mirror of `_load_loc_texts`: `{0xHASHu, "c-escaped"}` rows, first wins.
pub fn load_loc(path: Option<&str>) -> HashMap<u32, String> {
    let mut out = HashMap::new();
    let p = match path {
        Some(p) => p,
        None => return out,
    };
    let bytes = match std::fs::read(p) {
        Ok(b) => b,
        Err(_) => return out,
    };
    let text = vpk::decode_ignore(&bytes);
    let b = text.as_bytes();
    let mut i = 0usize;
    while i + 11 < b.len() {
        if b[i] == b'{' && b[i + 1] == b'0' && (b[i + 2] == b'x' || b[i + 2] == b'X') {
            let hex: Vec<u8> = b[i + 3..i + 11].to_vec();
            if hex.iter().all(|c| c.is_ascii_hexdigit()) && b[i + 11] == b'u' && b[i + 12] == b',' {
                let mut j = i + 13;
                while j < b.len()
                    && (b[j] == b' ' || b[j] == b'\t' || b[j] == b'\r' || b[j] == b'\n')
                {
                    j += 1;
                }
                if j < b.len() && b[j] == b'"' {
                    j += 1;
                    let mut raw: Vec<u8> = Vec::new();
                    let mut closed = false;
                    while j < b.len() {
                        if b[j] == b'\\' && j + 1 < b.len() {
                            raw.push(b[j]);
                            raw.push(b[j + 1]);
                            j += 2;
                        } else if b[j] == b'"' {
                            closed = true;
                            j += 1;
                            break;
                        } else {
                            raw.push(b[j]);
                            j += 1;
                        }
                    }
                    if closed && j < b.len() && b[j] == b'}' {
                        let s = String::from_utf8_lossy(&raw).into_owned();
                        let s = s.replace("\\\"", "\"").replace("\\\\", "\\");
                        if let Ok(h) =
                            u32::from_str_radix(std::str::from_utf8(&hex).unwrap_or(""), 16)
                        {
                            out.entry(h).or_insert(s);
                        }
                        i = j + 1;
                        continue;
                    }
                }
            }
        }
        i += 1;
    }
    out
}

/// Mirror of `_loc_doc_comment`: `///` first sentence, ASCII, one line.
pub fn loc_doc_comment(text: &str) -> Option<String> {
    let t: String = text.split_whitespace().collect::<Vec<_>>().join(" ");
    if t.is_empty() || t.chars().any(|c| (c as u32) >= 128) {
        return None;
    }
    // First chunk before `[.!?;]` + whitespace.
    let chars: Vec<char> = t.chars().collect();
    let mut cut = chars.len();
    let mut k = 0usize;
    while k < chars.len() {
        if (chars[k] == '.' || chars[k] == '!' || chars[k] == '?' || chars[k] == ';')
            && k + 1 < chars.len()
            && chars[k + 1].is_whitespace()
        {
            cut = k;
            break;
        }
        k += 1;
    }
    let first: String = chars[..cut]
        .iter()
        .collect::<String>()
        .trim_matches(|c| c == ' ' || c == '-')
        .to_string();
    let line: String = if !first.is_empty() && first.chars().count() < t.chars().count() {
        first
    } else {
        t.clone()
    };
    let mut line = line;
    if line.chars().count() > 150 {
        let head: String = line.chars().take(147).collect();
        line = format!("{}...", head.trim_end());
    }
    line = line.replace("*/", "* /");
    if line.is_empty() {
        None
    } else {
        Some(format!("/// {line}"))
    }
}

/// Mirror of `_entity_doc`: first truthy localization hit wins.
pub fn entity_doc(loc: &HashMap<u32, String>, kind: &str, raw_name: &str) -> Option<String> {
    let cands: Vec<String> = match kind {
        "item" => vec![
            format!("DOTA_Tooltip_Ability_{raw_name}"),
            format!("DOTA_Tooltip_ability_{raw_name}"),
        ],
        "ability" => vec![
            format!("DOTA_Tooltip_ability_{raw_name}"),
            format!("DOTA_Tooltip_Ability_{raw_name}"),
        ],
        "hero" => {
            let short = raw_name.strip_prefix("npc_dota_hero_").unwrap_or(raw_name);
            vec![
                format!("npc_dota_hero_{short}"),
                format!("npc_dota_hero_{short}:n"),
            ]
        }
        _ => vec![],
    };
    for cand in cands {
        if cand.is_empty() {
            continue;
        }
        if let Some(hit) = loc.get(&crate::fnv1a_32(&cand)) {
            if !hit.is_empty() {
                return loc_doc_comment(hit);
            }
        }
    }
    None
}

/// Byte-exact ItemId section: `};`, blank, enum, doc/member rows, `};`.
pub fn emit_item_ids(
    canonical: &[CanonicalItem],
    extras: &[(String, String)],
    loc: &HashMap<u32, String>,
) -> (String, usize) {
    let mut out = String::from("};\n\nenum class ItemId : uint32_t {");
    let mut seen: HashSet<String> = HashSet::new();
    let mut count = 0usize;
    for e in canonical {
        seen.insert(e.enum_ident.to_lowercase());
        if let Some(doc) = entity_doc(loc, "item", &e.name) {
            out.push_str("\n    ");
            out.push_str(&doc);
        }
        out.push_str(&format!(
            "\n    {} = 0x{:08X}u,",
            e.enum_ident,
            crate::fnv1a_32(&e.name)
        ));
        count += 1;
    }
    for (cls, iname) in extras {
        let ident_ = ident::sanitize_ident(cls);
        if seen.contains(&ident_.to_lowercase()) {
            continue;
        }
        seen.insert(ident_.to_lowercase());
        if let Some(doc) = entity_doc(loc, "item", iname) {
            out.push_str("\n    ");
            out.push_str(&doc);
        }
        out.push_str(&format!(
            "\n    {ident_} = 0x{:08X}u,",
            crate::fnv1a_32(iname)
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
    fn snake_cases_match_python() {
        assert_eq!(ident::to_snake("BlinkDagger"), "blink_dagger");
        assert_eq!(ident::to_snake("C_DOTA_Item"), "c_dota_item");
        assert_eq!(ident::to_snake("arcane_boots"), "arcane_boots");
        assert_eq!(ident::to_snake("Already_snake"), "already_snake");
    }

    #[test]
    fn unique_ident_suffixes_on_collision() {
        let mut used = HashSet::from(["blink".to_string()]);
        assert_eq!(unique_ident("Blink", &mut used, "Item_x"), "Blink_2");
        assert_eq!(unique_ident("New", &mut used, "Item_x"), "New");
    }

    #[test]
    fn doc_comment_truncates_and_filters() {
        assert_eq!(
            loc_doc_comment("Blink Dagger. Teleports you. Extra words here"),
            Some("/// Blink Dagger".to_string())
        );
        assert_eq!(loc_doc_comment("кириллица"), None);
        assert_eq!(loc_doc_comment(""), None);
        let long = "x".repeat(200);
        let got = loc_doc_comment(&long).unwrap();
        assert!(got.len() <= 4 + 150);
        assert!(got.ends_with("..."));
    }

    #[test]
    fn schema_files_sort_like_python_paths() {
        // `sorted(glob)` compares normcase (case-insensitive): Basilius
        // before Aquila, unlike byte order.
        let dir = std::env::temp_dir().join("item_sort_probe");
        let _ = std::fs::remove_dir_all(&dir);
        std::fs::create_dir_all(&dir).unwrap();
        for n in [
            "C_DOTA_Item_Recipe_RingOfAquila.hpp",
            "C_DOTA_Item_Recipe_Ring_Of_Basilius.hpp",
        ] {
            std::fs::write(dir.join(n), "// x").unwrap();
        }
        let stems = schema_item_stems(&[dir.to_str().unwrap().to_string()]);
        assert_eq!(
            stems,
            vec!["Recipe_Ring_Of_Basilius", "Recipe_RingOfAquila"]
        );
        let _ = std::fs::remove_dir_all(&dir);
    }

    #[test]
    fn loc_row_parsing_unescapes_like_python() {
        let dir = std::env::temp_dir();
        let fp = dir.join("item_loc_probe.hpp");
        std::fs::write(
            &fp,
            "{0xBE43CF6Au, \"DOTA_Tooltip_Ability_item_blink\"}\n{0x00000001u, \"a\\\\b\\\"q\"}\n",
        )
        .unwrap();
        let loc = load_loc(Some(fp.to_str().unwrap()));
        assert_eq!(
            loc.get(&0xBE43CF6A),
            Some(&"DOTA_Tooltip_Ability_item_blink".to_string())
        );
        // Python: replace('\\"','"') then replace('\\\\','\\').
        assert_eq!(loc.get(&1), Some(&"a\\b\"q".to_string()));
    }
}
