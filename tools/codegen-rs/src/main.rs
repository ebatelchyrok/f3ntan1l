//! Deterministic SDK header renderer (Rust + Askama).
//!
//! Reads CUE-exported IR (`cue export -e routing` for scan families,
//! `-e manifests` for script configs) and renders typed C++ headers
//! through Askama templates. Output is deterministic by construction:
//! entries are sorted, the render runs twice and must be byte-identical,
//! newlines are LF with exactly one trailing newline.
//!
//! Each header carries the unified pipeline banner
//! (`// Сгенерировано: just gen (IR <hash>, Dota build <N>). Не править.`):
//! the hash is computed by `just gen` from the normalized IR snapshot,
//! the build is the Dota build the inputs were taken from. The values
//! arrive as `--ir-hash`/`--dota-build` (fail-closed: every header emitter
//! requires both) and are threaded explicitly into each render function.

use askama::Template;
use serde::Deserialize;
use std::collections::{HashMap, HashSet};
use std::path::PathBuf;
use std::process::ExitCode;

mod abilities;
mod buffs;
mod classes;
mod concommands;
mod convars;
mod discover;
mod effects;
mod engine;
mod fact;
mod fenv_ir;
mod gamedb;
mod gcmsgs;
mod heroes;
#[allow(dead_code)] // ident is wired up by the SpecialKey discovery pass
mod ident;
mod items;
mod kinds;
mod kv;
mod natvis;
mod orders;
mod report;
mod schema;
mod specials;
mod tail;
mod units;
mod upgrades;
mod views;
mod vpk;

#[derive(Debug, Deserialize)]
struct FamilyRaw {
    family: String,
    class: String,
}

#[derive(Debug, Deserialize)]
struct PinRaw {
    name: String,
    class: String,
}

#[derive(Debug, Deserialize)]
struct RoutingIr {
    #[serde(default)]
    families: HashMap<String, FamilyRaw>,
    #[serde(default)]
    pins: HashMap<String, PinRaw>,
}

/// CUE `cue export -e manifests` output: script name -> manifest.
type ManifestsIr = HashMap<String, ScriptManifestRaw>;

#[derive(Debug, Deserialize)]
struct ScriptVarRaw {
    kind: String,
    path: String,
    #[serde(default)]
    default: Option<serde_json::Value>,
    #[serde(default)]
    min: Option<serde_json::Value>,
    #[serde(default)]
    max: Option<serde_json::Value>,
    #[serde(default)]
    vk: Option<i64>,
    #[serde(default)]
    mode: Option<String>,
}

#[derive(Debug, Deserialize)]
struct ScriptManifestRaw {
    name: String,
    page: String,
    #[serde(default)]
    vars: HashMap<String, ScriptVarRaw>,
}

#[derive(Debug)]
struct Entry {
    var: String,
    // Scan bucket ("hero", "courier", ...). Unused by the scan-families
    // header, which keys off var/class; consumed by the routing-table
    // render (same IR, second template).
    #[allow(dead_code)]
    family: String,
    class: String,
    hash_hex: String,
}

#[derive(Debug)]
struct PinEntry {
    var: String,
    name: String,
    class: String,
    hash_hex: String,
}

#[derive(Template)]
#[template(path = "scan_families.hpp", escape = "none")]
struct ScanFamilies<'a> {
    banner: &'a str,
    entries: &'a [Entry],
    pins: &'a [PinEntry],
    count: usize,
    pin_count: usize,
}

#[derive(Debug, Clone)]
struct ScriptVarEntry {
    member: String,
    cxx_ty: String,
    init: String,
}

#[derive(Template)]
#[template(path = "script_config.hpp", escape = "none")]
struct ScriptConfig<'a> {
    banner: &'a str,
    script_struct: String,
    vars: &'a [ScriptVarEntry],
}

/// FNV-1a 32-bit over UTF-8 bytes: the project hash (`dota::Hash32`,
/// `tools/fentanyl_codegen/ir.py::fnv1a_32`).
pub(crate) fn fnv1a_32(text: &str) -> u32 {
    let mut hash: u32 = 2166136261;
    for byte in text.as_bytes() {
        hash ^= u32::from(*byte);
        hash = hash.wrapping_mul(16777619);
    }
    hash
}

fn hex8(hash: u32) -> String {
    format!("{hash:08X}")
}

/// Unified header banner (SAM-132/K0). Every generated header starts with
/// exactly this line; the values come from `--ir-hash`/`--dota-build`,
/// which `just gen` computes from the normalized IR snapshot + Dota build.
pub(crate) fn banner(ir_hash: &str, dota_build: &str) -> String {
    format!("// Сгенерировано: just gen (IR {ir_hash}, Dota build {dota_build}). Не править.")
}

fn load_ir(path: &str) -> Result<RoutingIr, String> {
    let text = std::fs::read_to_string(path).map_err(|e| format!("cannot read IR {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse IR {path}: {e}"))
}

fn build_entries(ir: RoutingIr) -> Result<(Vec<Entry>, Vec<PinEntry>), String> {
    let mut entries: Vec<Entry> = ir
        .families
        .into_iter()
        .map(|(var, raw)| {
            if raw.family.is_empty() || raw.class.is_empty() {
                return Err(format!("family entry '{var}' needs family + class"));
            }
            Ok(Entry {
                var,
                family: raw.family.clone(),
                class: raw.class.clone(),
                hash_hex: hex8(fnv1a_32(&raw.class)),
            })
        })
        .collect::<Result<_, _>>()?;
    let mut pins: Vec<PinEntry> = ir
        .pins
        .into_iter()
        .map(|(var, raw)| {
            if raw.name.is_empty() || raw.class.is_empty() {
                return Err(format!("pin entry '{var}' needs name + class"));
            }
            Ok(PinEntry {
                var,
                name: raw.name.clone(),
                class: raw.class.clone(),
                hash_hex: hex8(fnv1a_32(&raw.class)),
            })
        })
        .collect::<Result<_, _>>()?;
    entries.sort_by(|a, b| a.class.cmp(&b.class));
    pins.sort_by(|a, b| a.class.cmp(&b.class));
    let mut seen = std::collections::HashSet::new();
    for var in entries
        .iter()
        .map(|e| &e.var)
        .chain(pins.iter().map(|p| &p.var))
    {
        if !seen.insert(var) {
            return Err(format!("duplicate var '{var}'"));
        }
    }
    Ok((entries, pins))
}

fn is_cxx_ident(name: &str) -> bool {
    let mut chars = name.chars();
    match chars.next() {
        Some(c) if c.is_ascii_alphabetic() => (),
        _ => return false,
    }
    name.len() <= 64 && chars.all(|c| c.is_ascii_alphanumeric() || c == '_')
}

fn float_lit(value: f64) -> Result<String, String> {
    if !value.is_finite() {
        return Err(format!("non-finite float literal: {value}"));
    }
    Ok(format!("{value:?}f"))
}

fn as_f64(label: &str, value: &Option<serde_json::Value>) -> Result<f64, String> {
    match value {
        Some(serde_json::Value::Number(n)) => n
            .as_f64()
            .ok_or_else(|| format!("{label} is not a finite number")),
        _ => Err(format!("{label} must be a number")),
    }
}

fn as_i64(label: &str, value: &Option<serde_json::Value>) -> Result<i64, String> {
    match value {
        Some(serde_json::Value::Number(n)) => {
            if n.is_i64() {
                Ok(n.as_i64().unwrap_or(0))
            } else {
                Err(format!("{label} must be an integer"))
            }
        }
        _ => Err(format!("{label} must be an integer")),
    }
}

fn as_bool(label: &str, value: &Option<serde_json::Value>) -> Result<bool, String> {
    match value {
        Some(serde_json::Value::Bool(b)) => Ok(*b),
        _ => Err(format!("{label} must be true or false")),
    }
}

fn struct_name_for(script: &str) -> Result<String, String> {
    if script.is_empty() || script.len() > 64 {
        return Err(format!("bad script name '{script}'"));
    }
    let mut chars = script.chars();
    let first = chars.next().unwrap_or('_').to_ascii_uppercase();
    let rest: String = chars.collect();
    Ok(format!("{first}{rest}Config"))
}

fn build_script_config(
    mut manifests: ManifestsIr,
    script: &str,
) -> Result<(String, Vec<ScriptVarEntry>), String> {
    let manifest = manifests
        .remove(script)
        .ok_or_else(|| format!("IR has no manifests.{script} (cue export -e manifests)"))?;
    let manifest_name = if manifest.name.is_empty() {
        script.to_string()
    } else {
        manifest.name.clone()
    };
    let page = manifest.page.clone();
    if page.is_empty() {
        return Err(format!("manifest '{script}' needs a page"));
    }
    let mut vars: Vec<ScriptVarEntry> = Vec::new();
    let mut seen = std::collections::HashSet::new();
    for (member, raw) in manifest.vars {
        if !is_cxx_ident(&member) {
            return Err(format!("bad member name '{member}' in '{script}'"));
        }
        if !seen.insert(member.clone()) {
            return Err(format!("duplicate member '{member}' in '{script}'"));
        }
        let want_prefix = format!("{page}/");
        if !raw.path.starts_with(&want_prefix) {
            return Err(format!(
                "var '{member}' path '{}' is outside page '{page}/'",
                raw.path
            ));
        }
        let (cxx_ty, init) = match raw.kind.as_str() {
            "toggle" => (
                "dx::Toggle".to_string(),
                format!("{{{:?}, {}}}", raw.path, as_bool("default", &raw.default)?),
            ),
            "slider" => {
                let (def, lo, hi) = (
                    as_f64("default", &raw.default)?,
                    as_f64("min", &raw.min)?,
                    as_f64("max", &raw.max)?,
                );
                if lo > hi {
                    return Err(format!("var '{member}': min > max"));
                }
                if def < lo || def > hi {
                    return Err(format!("var '{member}': default outside [min, max]"));
                }
                (
                    "dx::Slider".to_string(),
                    format!(
                        "{{{:?}, {}, {}, {}}}",
                        raw.path,
                        float_lit(def)?,
                        float_lit(lo)?,
                        float_lit(hi)?
                    ),
                )
            }
            "int" => {
                let (def, lo, hi) = (
                    as_i64("default", &raw.default)?,
                    as_i64("min", &raw.min)?,
                    as_i64("max", &raw.max)?,
                );
                if lo > hi {
                    return Err(format!("var '{member}': min > max"));
                }
                if def < lo || def > hi {
                    return Err(format!("var '{member}': default outside [min, max]"));
                }
                (
                    "UI::Var<std::int32_t>".to_string(),
                    format!("{{{:?}, {def}, {lo}, {hi}}}", raw.path),
                )
            }
            "key" => {
                let vk = match raw.vk {
                    Some(v) if (0..=255).contains(&v) => v,
                    _ => return Err(format!("var '{member}': vk must be 0..=255")),
                };
                let mode = match raw.mode.as_deref() {
                    Some("hold") => "UI::KeyMode::Hold",
                    Some("toggle") => "UI::KeyMode::Toggle",
                    _ => return Err(format!("var '{member}': mode must be hold|toggle")),
                };
                (
                    "dx::Key".to_string(),
                    format!("{{{:?}, 0x{vk:02X}, {mode}}}", raw.path),
                )
            }
            other => return Err(format!("var '{member}': unknown kind '{other}'")),
        };
        vars.push(ScriptVarEntry {
            member,
            cxx_ty,
            init,
        });
    }
    vars.sort_by(|a, b| a.member.cmp(&b.member));
    Ok((struct_name_for(&manifest_name)?, vars))
}

fn render_script_config(
    banner: &str,
    script_struct: &str,
    vars: &[ScriptVarEntry],
) -> Result<String, String> {
    let template = ScriptConfig {
        banner,
        script_struct: script_struct.to_string(),
        vars,
    };
    render_template(template)
}

fn render_template<T: Template>(template: T) -> Result<String, String> {
    let first = template
        .render()
        .map_err(|e| format!("template render failed: {e}"))?;
    let second = template
        .render()
        .map_err(|e| format!("template render failed: {e}"))?;
    if first != second {
        return Err("non-deterministic template".to_string());
    }
    let mut text = first.replace("\r\n", "\n");
    if !text.ends_with('\n') {
        text.push('\n');
    }
    Ok(text)
}

fn render(entries: &[Entry], pins: &[PinEntry], banner: &str) -> Result<String, String> {
    render_template(ScanFamilies {
        banner,
        entries,
        pins,
        count: entries.len(),
        pin_count: pins.len(),
    })
}

fn machine_dependent_lines(text: &str) -> Vec<String> {
    text.lines()
        .enumerate()
        .filter_map(|(i, line)| {
            // "://" is a URL scheme (xmlns), not a drive path.
            let probe = line.replace("://", "");
            let absolute = line.contains(":\\")
                || probe.contains(":/")
                || ["/home/", "/Users/", "/tmp/", "/var/"]
                    .iter()
                    .any(|marker| line.contains(marker));
            absolute.then(|| format!("line {}: absolute path in output", i + 1))
        })
        .collect()
}

struct Args {
    ir: Option<String>,
    ir_hash: Option<String>,
    dota_build: Option<String>,
    out: String,
    check: bool,
    strict: bool,
    emit: String,
    script: Option<String>,
    vpk_dir: Option<String>,
    vpk_path: Option<String>,
    canonical: Option<String>,
    wrapper_zip: Option<String>,
    prev_header: Option<String>,
    canonical_items: Option<String>,
    lua_items: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    loc: Option<String>,
    canonical_abilities: Option<String>,
    ability_classes: Option<String>,
    lua_abilities: Option<String>,
    canonical_heroes: Option<String>,
    lua_heroes: Option<String>,
    canonical_buffs: Option<String>,
    canonical_buff_facts: Option<String>,
    lua_buffs: Option<String>,
    d2d_dir: Option<String>,
    lua_facets: Option<String>,
    canonical_kinds: Option<String>,
    class_tables: Option<String>,
    out_dir: Option<String>,
    lua_behaviors: Option<String>,
    lua_hero_specs: Option<String>,
    ability_stems: Option<String>,
    schema_tables: Option<String>,
    suggested_out: Option<String>,
    lua_gamedb: Option<String>,
    game_tables: Option<String>,
    gc_messages: Option<String>,
    protobuf_fields: Option<String>,
    domain_ids: Option<String>,
    unit_tables: Option<String>,
    orders: Option<String>,
    schema_enums: Option<String>,
    convars: Option<String>,
    concommands: Option<String>,
    schema_views: Option<String>,
    modifier_states: Option<String>,
    ability_modifiers: Option<String>,
    semantic_methods: Option<String>,
    special_key_renames: Option<String>,
}

fn parse_args() -> Result<Args, String> {
    let mut ir = None;
    let mut ir_hash = None;
    let mut dota_build = None;
    let mut out = None;
    let mut check = false;
    let mut strict = false;
    let mut emit: Option<String> = None;
    let mut script: Option<String> = None;
    let mut vpk_dir: Option<String> = None;
    let mut vpk_path: Option<String> = None;
    let mut canonical: Option<String> = None;
    let mut wrapper_zip: Option<String> = None;
    let mut prev_header: Option<String> = None;
    let mut canonical_items: Option<String> = None;
    let mut lua_items: Option<String> = None;
    let mut dump_dir: Option<String> = None;
    let mut repo_root: Option<String> = None;
    let mut loc: Option<String> = None;
    let mut canonical_abilities: Option<String> = None;
    let mut ability_classes: Option<String> = None;
    let mut lua_abilities: Option<String> = None;
    let mut canonical_heroes: Option<String> = None;
    let mut lua_heroes: Option<String> = None;
    let mut canonical_buffs: Option<String> = None;
    let mut canonical_buff_facts: Option<String> = None;
    let mut lua_buffs: Option<String> = None;
    let mut d2d_dir: Option<String> = None;
    let mut lua_facets: Option<String> = None;
    let mut canonical_kinds: Option<String> = None;
    let mut class_tables: Option<String> = None;
    let mut out_dir: Option<String> = None;
    let mut lua_behaviors: Option<String> = None;
    let mut lua_hero_specs: Option<String> = None;
    let mut ability_stems: Option<String> = None;
    let mut schema_tables: Option<String> = None;
    let mut suggested_out: Option<String> = None;
    let mut lua_gamedb: Option<String> = None;
    let mut game_tables: Option<String> = None;
    let mut gc_messages: Option<String> = None;
    let mut protobuf_fields: Option<String> = None;
    let mut domain_ids: Option<String> = None;
    let mut unit_tables: Option<String> = None;
    let mut orders: Option<String> = None;
    let mut schema_enums: Option<String> = None;
    let mut schema_views: Option<String> = None;
    let mut convars: Option<String> = None;
    let mut concommands: Option<String> = None;
    let mut modifier_states: Option<String> = None;
    let mut ability_modifiers: Option<String> = None;
    let mut semantic_methods: Option<String> = None;
    let mut special_key_renames: Option<String> = None;
    let mut rest = std::env::args().skip(1);
    while let Some(arg) = rest.next() {
        match arg.as_str() {
            "--ir" => ir = rest.next(),
            "--ir-hash" => ir_hash = rest.next(),
            "--dota-build" => dota_build = rest.next(),
            "--out" => out = rest.next(),
            "--check" => check = true,
            "--strict" => strict = true,
            "--emit" => emit = rest.next(),
            "--script" => script = rest.next(),
            "--vpk-dir" => vpk_dir = rest.next(),
            "--vpk-path" => vpk_path = rest.next(),
            "--canonical" => canonical = rest.next(),
            "--wrapper-zip" => wrapper_zip = rest.next(),
            "--prev-header" => prev_header = rest.next(),
            "--canonical-items" => canonical_items = rest.next(),
            "--lua-items" => lua_items = rest.next(),
            "--dump-dir" => dump_dir = rest.next(),
            "--repo-root" => repo_root = rest.next(),
            "--loc" => loc = rest.next(),
            "--canonical-abilities" => canonical_abilities = rest.next(),
            "--ability-classes" => ability_classes = rest.next(),
            "--lua-abilities" => lua_abilities = rest.next(),
            "--canonical-heroes" => canonical_heroes = rest.next(),
            "--lua-heroes" => lua_heroes = rest.next(),
            "--canonical-buffs" => canonical_buffs = rest.next(),
            "--canonical-buff-facts" => canonical_buff_facts = rest.next(),
            "--lua-buffs" => lua_buffs = rest.next(),
            "--d2d-dir" => d2d_dir = rest.next(),
            "--lua-facets" => lua_facets = rest.next(),
            "--canonical-kinds" => canonical_kinds = rest.next(),
            "--class-tables" => class_tables = rest.next(),
            "--out-dir" => out_dir = rest.next(),
            "--lua-behaviors" => lua_behaviors = rest.next(),
            "--lua-hero-specs" => lua_hero_specs = rest.next(),
            "--ability-stems" => ability_stems = rest.next(),
            "--schema-tables" => schema_tables = rest.next(),
            "--suggested-out" => suggested_out = rest.next(),
            "--lua-gamedb" => lua_gamedb = rest.next(),
            "--game-tables" => game_tables = rest.next(),
            "--gc-messages" => gc_messages = rest.next(),
            "--protobuf-fields" => protobuf_fields = rest.next(),
            "--domain-ids" => domain_ids = rest.next(),
            "--unit-tables" => unit_tables = rest.next(),
            "--orders" => orders = rest.next(),
            "--schema-enums" => schema_enums = rest.next(),
            "--schema-views" => schema_views = rest.next(),
            "--convars" => convars = rest.next(),
            "--concommands" => concommands = rest.next(),
            "--modifier-states" => modifier_states = rest.next(),
            "--ability-modifiers" => ability_modifiers = rest.next(),
            "--semantic-methods" => semantic_methods = rest.next(),
            "--special-key-renames" => special_key_renames = rest.next(),
            "--help" | "-h" => {
                return Err("usage: codegen-rs --ir IR.json --out OUT [--emit EMIT] \
                    --ir-hash HASH --dota-build N \
                    (every header emitter requires --ir-hash + --dota-build: \
                    `just gen` computes them from the normalized IR snapshot \
                    + Dota build; EMIT is scan-families|script-config (needs --ir; \
                    script-config also needs --script NAME) or \
                    vpk-file|vpk-kv (needs --vpk-dir DIR --vpk-path P) or \
                    special-keys (needs --canonical JSON --wrapper-zip ZIP [--vpk-dir DIR]) or \
                    item-ids (needs --canonical-items JSON [--wrapper-zip ZIP] [--vpk-dir DIR] \
                    [--dump-dir DIR] [--repo-root DIR] [--lua-items JSON] [--loc HPP]) or \
                    natvis (needs --domain-ids HPP)"
                    .to_string())
            }
            other => return Err(format!("unknown argument: {other}")),
        }
    }
    let emit_name = emit.clone().unwrap_or_else(|| "scan-families".to_string());
    // Directory emitters write whole trees; they take --out-dir instead.
    let out = match out {
        Some(o) => o,
        None if emit_name == "abilities"
            || emit_name == "items"
            || emit_name == "heroes"
            || emit_name == "schema"
            || emit_name == "ir-layout"
            || emit_name == "orders" =>
        {
            String::new()
        }
        None => return Err("--out is required".to_string()),
    };
    Ok(Args {
        ir,
        ir_hash,
        dota_build,
        out,
        check,
        strict,
        emit: emit_name,
        script,
        vpk_dir,
        vpk_path,
        canonical,
        wrapper_zip,
        prev_header,
        canonical_items,
        lua_items,
        dump_dir,
        repo_root,
        loc,
        canonical_abilities,
        ability_classes,
        lua_abilities,
        canonical_heroes,
        lua_heroes,
        canonical_buffs,
        canonical_buff_facts,
        lua_buffs,
        d2d_dir,
        lua_facets,
        canonical_kinds,
        class_tables,
        out_dir,
        lua_behaviors,
        lua_hero_specs,
        ability_stems,
        schema_tables,
        suggested_out,
        lua_gamedb,
        game_tables,
        gc_messages,
        protobuf_fields,
        domain_ids,
        unit_tables,
        orders,
        schema_enums,
        convars,
        concommands,
        schema_views,
        modifier_states,
        ability_modifiers,
        semantic_methods,
        special_key_renames,
    })
}

impl Args {
    /// Unified header banner (SAM-132/K0), fail-closed: header emitters
    /// require both values; `just gen` supplies `--ir-hash` (sha256 of the
    /// normalized IR snapshot) and `--dota-build` (the Dota build).
    fn banner(&self) -> Result<String, String> {
        let hash = self.ir_hash.clone().ok_or(
            "--ir-hash HASH is required (just gen sets it from the normalized IR snapshot)"
                .to_string(),
        )?;
        let build = self.dota_build.clone().ok_or(
            "--dota-build N is required (just gen sets it from the Dota build under generation)"
                .to_string(),
        )?;
        Ok(banner(&hash, &build))
    }
}

/// `--emit ir-layout --ir fenv-ir.json --out-dir DIR`: self-contained
/// `schema_layout_*.gen.hpp` straight from the dumper IR. `--strict` fails on
/// any layout error; `--check` compares with the files on disk instead of
/// writing.
fn run_ir_layout(args: &Args, banner: &str) -> Result<(), String> {
    let ir_path = args
        .ir
        .clone()
        .ok_or("--emit ir-layout needs --ir fenv-ir.json")?;
    let dir = args
        .out_dir
        .clone()
        .ok_or("--emit ir-layout needs --out-dir DIR")?;
    let text =
        std::fs::read_to_string(&ir_path).map_err(|e| format!("cannot read IR {ir_path}: {e}"))?;
    let ir = fenv_ir::load(&text)?;
    let rendered = fenv_ir::render(banner, &ir);
    let mut errors = 0usize;
    for d in &rendered.diags {
        let tag = if d.severity == fenv_ir::Severity::Error {
            errors += 1;
            "error"
        } else {
            "warn"
        };
        eprintln!("ir-layout {tag}: {}", d.text);
    }
    if errors > 0 && args.strict {
        return Err(format!("ir-layout: {errors} layout error(s) (--strict)"));
    }
    let mut drift: Vec<String> = Vec::new();
    for (name, body) in &rendered.files {
        let path = std::path::Path::new(&dir).join(name);
        if args.check {
            if std::fs::read_to_string(&path).ok().as_deref() != Some(body.as_str()) {
                drift.push(name.clone());
            }
        } else {
            std::fs::create_dir_all(&dir).map_err(|e| format!("cannot create {dir}: {e}"))?;
            std::fs::write(&path, body)
                .map_err(|e| format!("cannot write {}: {e}", path.display()))?;
        }
    }
    if !drift.is_empty() {
        return Err(format!(
            "ir-layout --check: out of date: {}",
            drift.join(", ")
        ));
    }
    eprintln!(
        "ir-layout: {} classes, {} fields, {} files",
        rendered.classes,
        rendered.fields,
        rendered.files.len()
    );
    Ok(())
}

fn json_escape_into(out: &mut String, text: &str) {
    const BS: char = 92 as char;
    out.push('"');
    for ch in text.chars() {
        if ch == '"' {
            out.push(BS);
            out.push('"');
        } else if ch == BS {
            out.push(BS);
            out.push(BS);
        } else if (ch as u32) < 0x20 {
            const HEX: &[u8] = b"0123456789abcdef";
            let v = ch as u32;
            out.push(BS);
            out.push('u');
            out.push(HEX[((v >> 12) & 0xF) as usize] as char);
            out.push(HEX[((v >> 8) & 0xF) as usize] as char);
            out.push(HEX[((v >> 4) & 0xF) as usize] as char);
            out.push(HEX[(v & 0xF) as usize] as char);
        } else {
            out.push(ch);
        }
    }
    out.push('"');
}

/// Canonical JSON matching Python `json.dumps(obj, ensure_ascii=False)`:
/// `{"k": v, ...}` with insertion order, `", "` / `": "` separators.
fn kv_to_json(out: &mut String, value: &kv::Kv) {
    match value {
        kv::Kv::Str(s) => json_escape_into(out, s),
        kv::Kv::Table(map) => {
            out.push('{');
            let mut first = true;
            for (key, val) in map.iter() {
                if !first {
                    out.push_str(", ");
                }
                first = false;
                json_escape_into(out, key);
                out.push_str(": ");
                kv_to_json(out, val);
            }
            out.push('}');
        }
    }
}

fn emit_vpk_file(
    vpk_dir: Option<String>,
    vpk_path: Option<String>,
) -> Result<(Vec<u8>, usize), String> {
    let dir = vpk_dir.ok_or("--emit vpk-file needs --vpk-dir DIR")?;
    let path = vpk_path.ok_or("--emit vpk-file needs --vpk-path P")?;
    let vpk = vpk::VpkDir::open(std::path::Path::new(&dir))?;
    let data = vpk.read_bytes(&path)?;
    let len = data.len();
    Ok((data, len))
}

fn emit_vpk_kv(
    vpk_dir: Option<String>,
    vpk_path: Option<String>,
) -> Result<(String, usize), String> {
    let dir = vpk_dir.ok_or("--emit vpk-kv needs --vpk-dir DIR")?;
    let path = vpk_path.ok_or("--emit vpk-kv needs --vpk-path P")?;
    let vpk = vpk::VpkDir::open(std::path::Path::new(&dir))?;
    let text = vpk.read_text(&path)?;
    let parsed = kv::parse(&text);
    let mut out = String::new();
    kv_to_json(&mut out, &kv::Kv::Table(parsed));
    Ok((out, 0))
}

fn write_bytes_checked(out: &str, data: &[u8]) -> Result<(), String> {
    if let Some(parent) = PathBuf::from(out).parent() {
        if !parent.as_os_str().is_empty() {
            std::fs::create_dir_all(parent)
                .map_err(|e| format!("cannot create {}: {e}", parent.display()))?;
        }
    }
    std::fs::write(out, data).map_err(|e| format!("cannot write {out}: {e}"))
}

fn run_vpk(args: &Args) -> Result<(), String> {
    let (payload, _): (Vec<u8>, usize) = if args.emit == "vpk-file" {
        emit_vpk_file(args.vpk_dir.clone(), args.vpk_path.clone())?
    } else {
        let (text, _) = emit_vpk_kv(args.vpk_dir.clone(), args.vpk_path.clone())?;
        (text.into_bytes(), 0)
    };
    write_bytes_checked(&args.out, &payload)?;
    println!("wrote {} ({} bytes)", args.out, payload.len());
    Ok(())
}

fn emit_scan_families(ir: RoutingIr, banner: &str) -> Result<(String, usize), String> {
    let (entries, pins) = build_entries(ir)?;
    let count = entries.len();
    Ok((render(&entries, &pins, banner)?, count))
}

fn load_manifests_ir(path: &str) -> Result<ManifestsIr, String> {
    let text = std::fs::read_to_string(path).map_err(|e| format!("cannot read IR {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse IR {path}: {e}"))
}

fn emit_script_config(
    path: &str,
    script: Option<String>,
    banner: &str,
) -> Result<(String, usize), String> {
    let name = script.ok_or("--emit script-config requires --script NAME")?;
    let ir = load_manifests_ir(path)?;
    let (struct_name, vars) = build_script_config(ir, &name)?;
    let count = vars.len();
    Ok((render_script_config(banner, &struct_name, &vars)?, count))
}

/// Mirror of `_read_prev_special_members`: member names of the previously
/// generated SpecialKey enum (None when the header is absent/unparsable,
/// which disables NEW markers exactly like the Python reference).
fn read_prev_special_members(
    header_path: Option<String>,
) -> Option<std::collections::HashSet<String>> {
    let path = header_path?;
    let bytes = std::fs::read(&path).ok()?;
    let text = vpk::decode_ignore(&bytes);
    let marker = "enum class SpecialKey";
    let mut pos = text.find(marker)?;
    pos += marker.len();
    let rest = &text[pos..];
    let brace = rest.find('{')?;
    let body = &rest[brace + 1..];
    let end = body.find("};")?;
    let mut out = std::collections::HashSet::new();
    for line in body[..end].lines() {
        let t = line.trim_start();
        let mut chars = t.chars();
        match chars.next() {
            Some(c) if c.is_ascii_alphabetic() || c == '_' => {}
            _ => continue,
        }
        let len: usize = t
            .chars()
            .take_while(|c| c.is_ascii_alphanumeric() || *c == '_')
            .map(|c| c.len_utf8())
            .sum();
        let name = &t[..len];
        if t[len..].trim_start().starts_with('=') {
            out.insert(name.to_string());
        }
    }
    Some(out)
}

/// Full SpecialKey discovery in reference order: canonical table first,
/// then wrapper TS (items + abilities interleaved by namelist), then VPK
/// items, then VPK abilities. The order decides `_2` suffixes and the
/// global raw->enum map, so class emitters must reuse this exact pass.
/// K6 curated inputs: CUE `semanticMethods` / `specialKeyRenames` exports.
fn load_semantic_pins(path: &str) -> Result<Vec<abilities::SemanticPin>, String> {
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read semantic methods {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse semantic methods {path}: {e}"))
}

fn load_special_renames(path: &str) -> Result<Vec<discover::SpecialRename>, String> {
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read special key renames {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse special key renames {path}: {e}"))
}

fn load_opt_semantic_pins(path: Option<String>) -> Result<Vec<abilities::SemanticPin>, String> {
    match path {
        Some(p) => load_semantic_pins(&p),
        None => Ok(Vec::new()),
    }
}

fn load_opt_special_renames(path: Option<String>) -> Result<Vec<discover::SpecialRename>, String> {
    match path {
        Some(p) => load_special_renames(&p),
        None => Ok(Vec::new()),
    }
}

fn discover_special_names(
    canonical: &[(String, String)],
    wrapper_zip: Option<&str>,
    vpk_dir: Option<&str>,
    renames: &[discover::SpecialRename],
) -> Result<discover::SpecialSet, String> {
    let mut found = discover::SpecialSet::new();
    found.set_renames(renames);
    for (name, raw) in canonical {
        found.insert_canonical(name, raw);
    }
    if let Some(zip) = wrapper_zip {
        for name in read_wrapper_names(zip)? {
            found.register(&name);
        }
    }
    if let Some(dir) = vpk_dir {
        let vpk = vpk::VpkDir::open(std::path::Path::new(&dir))?;
        collect_vpk_specials(&vpk, &mut found)?;
    }
    Ok(found)
}

/// Shared VPK half of SpecialKey discovery (items, abilities, per-hero
/// files, mono layout): one combined map per table, single sorted pass.
fn collect_vpk_specials(vpk: &vpk::VpkDir, found: &mut discover::SpecialSet) -> Result<(), String> {
    let mut items = kv::OrderedMap::new();
    if let Ok(t) = vpk.read_text("scripts/npc/items.txt") {
        discover::collect_ability_blocks(&kv::parse(&t), &mut items);
    }
    let mut item_names: Vec<String> = items
        .iter()
        .filter(|(k, _)| k.starts_with("item_"))
        .map(|(k, _)| k.to_string())
        .collect();
    item_names.sort();
    let mut abs = kv::OrderedMap::new();
    if let Ok(t) = vpk.read_text("scripts/npc/npc_abilities.txt") {
        discover::collect_ability_blocks(&kv::parse(&t), &mut abs);
    }
    for rel in vpk.list("scripts/npc/heroes/") {
        if let Ok(t) = vpk.read_text(&rel) {
            discover::collect_ability_blocks(&kv::parse(&t), &mut abs);
        }
    }
    if vpk.contains("scripts/npc/npc_heroes.txt") {
        if let Ok(t) = vpk.read_text("scripts/npc/npc_heroes.txt") {
            discover::collect_ability_blocks(&kv::parse(&t), &mut abs);
        }
    }
    let mut abs_names: Vec<String> = abs
        .iter()
        .filter_map(|(k, _)| {
            if k == "Version" || k == "ability_base" {
                None
            } else {
                Some(k.to_string())
            }
        })
        .collect();
    abs_names.sort();
    for name in &item_names {
        if let Some(kv::Kv::Table(b)) = items.get(name) {
            for sp in discover::extract_kv_special_keys(b) {
                found.register(&sp);
            }
        }
    }
    for name in &abs_names {
        // Talents carry no specials in the Python loop (continue before
        // register); same skip here for byte parity.
        if name.starts_with("special_bonus_") {
            continue;
        }
        if let Some(kv::Kv::Table(b)) = abs.get(name) {
            for sp in discover::extract_kv_special_keys(b) {
                found.register(&sp);
            }
        }
    }
    Ok(())
}

fn emit_special_keys(
    vpk_dir: Option<String>,
    canonical_path: Option<String>,
    wrapper_zip: Option<String>,
    prev_header: Option<String>,
    special_key_renames: Option<String>,
    banner: &str,
) -> Result<(String, usize), String> {
    let canon_path = canonical_path.ok_or("--emit special-keys needs --canonical JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical {canon_path}: {e}"))?;
    #[derive(serde::Deserialize)]
    struct CanonicalEntry {
        name: String,
        value: String,
        #[serde(default)]
        deprecated: Option<String>,
    }
    let canon: Vec<CanonicalEntry> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical {canon_path}: {e}"))?;
    let canon_pairs: Vec<(String, String)> = canon
        .iter()
        .map(|e| (e.name.clone(), e.value.clone()))
        .collect();
    // SAM-143/K6: old spellings stay one release as deprecated aliases.
    let deprecated: HashMap<&str, &str> = canon
        .iter()
        .filter_map(|e| e.deprecated.as_deref().map(|d| (e.name.as_str(), d)))
        .collect();
    let renames = load_opt_special_renames(special_key_renames)?;
    let found = discover_special_names(
        &canon_pairs,
        wrapper_zip.as_deref(),
        vpk_dir.as_deref(),
        &renames,
    )?;

    // Byte-exact mirror of the SpecialKey section of write_domain_ids:
    // lines[0..=first "};"], joined with "\n", no trailing newline.
    let prev = read_prev_special_members(prev_header);
    let mut out = format!(
        "#pragma once\n\n{banner}\n// 0 runtime strings in COFF modules!\n\n#include <cstdint>\n\nnamespace dota {{\n\nenum class SpecialKey : uint32_t {{"
    );
    for (ident, raw) in found.entries() {
        let marker = match &prev {
            Some(set) if !set.contains(ident) => " // NEW: needs canonical review",
            _ => "",
        };
        let attr = match deprecated.get(ident.as_str()) {
            Some(d) => format!("[[deprecated(\"{d}\")]] "),
            None => String::new(),
        };
        out.push_str(&format!(
            "\n    {attr}{ident} = 0x{:08X}u,{marker}",
            fnv1a_32(raw)
        ));
    }
    out.push_str("\n};");
    let count = found.entries().len();
    Ok((out, count))
}

fn emit_ability_ids(
    canonical_abilities: Option<String>,
    ability_classes: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_abilities: Option<String>,
    loc: Option<String>,
) -> Result<(String, usize), String> {
    let canon_path =
        canonical_abilities.ok_or("--emit ability-ids needs --canonical-abilities JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical abilities {canon_path}: {e}"))?;
    let canon: Vec<abilities::CanonicalAbility> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical abilities {canon_path}: {e}"))?;
    let cls_path = ability_classes.ok_or("--emit ability-ids needs --ability-classes JSON")?;
    let cls_text = std::fs::read_to_string(&cls_path)
        .map_err(|e| format!("cannot read ability classes {cls_path}: {e}"))?;
    let pins: Vec<abilities::AbilityClassPin> = serde_json::from_str(&cls_text)
        .map_err(|e| format!("cannot parse ability classes {cls_path}: {e}"))?;
    let lua_names: Vec<String> = match lua_abilities {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua abilities {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua abilities {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let inp = abilities::AbilityDiscoveryInputs {
        canonical: &canon,
        class_pins: &pins,
        // AbilityId section never renders specials; no canonical seeding.
        special_keys: &[],
        wrapper_zip: wrapper_zip.as_deref(),
        vpk_dir: vpk_dir.as_deref(),
        schema_roots: roots,
        lua_anames: lua_names,
        lua_behaviors: HashMap::new(),
        class_tables: None,
        ability_modifier_pins: None,
        modifier_semantics: None,
        semantic_pins: &[],
        special_renames: &[],
        loc: None,
    };
    let disc = abilities::discover_abilities(&inp)?;
    if loc.is_none() {
        eprintln!("WARN: no --loc localization table, doc comments skipped");
    }
    let loc_map = items::load_loc(loc.as_deref());
    Ok(abilities::emit_ability_ids(&canon, &disc, &loc_map))
}

fn emit_hero_ids(
    canonical_heroes: Option<String>,
    wrapper_zip: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_heroes: Option<String>,
    loc: Option<String>,
) -> Result<(String, usize), String> {
    let canon_path = canonical_heroes.ok_or("--emit hero-ids needs --canonical-heroes JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical heroes {canon_path}: {e}"))?;
    let canon: Vec<heroes::CanonicalHero> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical heroes {canon_path}: {e}"))?;
    let lua_names: Vec<String> = match lua_heroes {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua heroes {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua heroes {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let inp = heroes::HeroDiscoveryInputs {
        canonical: &canon,
        wrapper_zip: wrapper_zip.as_deref(),
        schema_roots: roots,
        lua_hnames: lua_names,
    };
    let extras = heroes::discover_extra_heroes(&inp)?;
    if loc.is_none() {
        eprintln!("WARN: no --loc localization table, doc comments skipped");
    }
    let loc_map = items::load_loc(loc.as_deref());
    Ok(heroes::emit_hero_ids(&canon, &extras, &loc_map))
}

fn emit_buff_ids(
    canonical_buffs: Option<String>,
    wrapper_zip: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_buffs: Option<String>,
) -> Result<(String, usize), String> {
    let canon_path = canonical_buffs.ok_or("--emit buff-ids needs --canonical-buffs JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical buffs {canon_path}: {e}"))?;
    let canon: Vec<buffs::CanonicalBuff> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical buffs {canon_path}: {e}"))?;
    let lua_names: Vec<String> = match lua_buffs {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua buffs {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua buffs {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let inp = buffs::BuffDiscoveryInputs {
        canonical: &canon,
        wrapper_zip: wrapper_zip.as_deref(),
        schema_roots: roots,
        lua_mod_names: lua_names,
    };
    let extras = buffs::discover_extra_buffs(&inp)?;
    Ok(buffs::emit_buff_ids(&canon, &extras))
}

fn emit_buffs(
    out: &str,
    canonical_buffs: Option<String>,
    canonical_buff_facts: Option<String>,
    wrapper_zip: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_buffs: Option<String>,
    class_tables: Option<String>,
    modifier_states: Option<String>,
    banner: &str,
) -> Result<usize, String> {
    let canon_path = canonical_buffs.ok_or("--emit buffs needs --canonical-buffs JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical buffs {canon_path}: {e}"))?;
    let canon: Vec<buffs::CanonicalBuff> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical buffs {canon_path}: {e}"))?;
    // SAM-141/K7: curated buff facts (`cue export -e canonicalBuffFacts`).
    // Absent without the flag: header renders the plain CModifier form.
    let facts: Vec<buffs::BuffFact> = match canonical_buff_facts {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read buff facts {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse buff facts {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let lua_names: Vec<String> = match lua_buffs {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua buffs {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua buffs {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let tables_path = class_tables.ok_or("--emit buffs needs --class-tables JSON")?;
    let tables = load_class_tables(&tables_path)?;
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let inp = buffs::BuffClassInputs {
        canonical: &canon,
        wrapper_zip: wrapper_zip.as_deref(),
        schema_roots: roots,
        lua_mod_names: lua_names,
        class_tables: Some(&tables),
    };
    let disc = buffs::discover_buff_classes(&inp)?;
    // K4 modifierStates keyed by modifier name; kStates renders only rows
    // present here (absent without the flag: "no fact, no member").
    let sem = match modifier_states {
        Some(p) => load_modifier_states(&p)?,
        None => effects::ModifierSemanticsTable::new(),
    };
    let states: HashMap<String, Vec<String>> =
        sem.into_iter().map(|(k, v)| (k, v.states)).collect();
    let lines = buffs::render_buffs_header(banner, &canon, &disc, &tables, &facts, &states)?;
    write_text_file(out, &lines.join("\n"))?;
    Ok(disc.structs.len())
}

#[allow(clippy::too_many_arguments)]
fn emit_heroes(
    out_dir: &str,
    canonical: Option<String>,
    canonical_abilities: Option<String>,
    ability_classes: Option<String>,
    canonical_heroes: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_abilities: Option<String>,
    lua_behaviors: Option<String>,
    lua_hero_specs: Option<String>,
    canonical_kinds: Option<String>,
    class_tables: Option<String>,
    ability_stems: Option<String>,
    banner: &str,
) -> Result<(usize, usize, usize), String> {
    #[derive(serde::Deserialize)]
    struct CanonicalEntry {
        name: String,
        value: String,
    }
    let sp_canon_path = canonical.ok_or("--emit heroes needs --canonical JSON")?;
    let sp_canon_text = std::fs::read_to_string(&sp_canon_path)
        .map_err(|e| format!("cannot read canonical {sp_canon_path}: {e}"))?;
    let sp_canon: Vec<CanonicalEntry> = serde_json::from_str(&sp_canon_text)
        .map_err(|e| format!("cannot parse canonical {sp_canon_path}: {e}"))?;
    let sp_pairs: Vec<(String, String)> = sp_canon
        .iter()
        .map(|e| (e.name.clone(), e.value.clone()))
        .collect();
    let canon_path = canonical_abilities.ok_or("--emit heroes needs --canonical-abilities JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical abilities {canon_path}: {e}"))?;
    let canon: Vec<abilities::CanonicalAbility> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical abilities {canon_path}: {e}"))?;
    let cls_path = ability_classes.ok_or("--emit heroes needs --ability-classes JSON")?;
    let cls_text = std::fs::read_to_string(&cls_path)
        .map_err(|e| format!("cannot read ability classes {cls_path}: {e}"))?;
    let pins: Vec<abilities::AbilityClassPin> = serde_json::from_str(&cls_text)
        .map_err(|e| format!("cannot parse ability classes {cls_path}: {e}"))?;
    let hero_canon_path = canonical_heroes.ok_or("--emit heroes needs --canonical-heroes JSON")?;
    let hero_canon_text = std::fs::read_to_string(&hero_canon_path)
        .map_err(|e| format!("cannot read canonical heroes {hero_canon_path}: {e}"))?;
    let hero_canon: Vec<heroes::CanonicalHero> = serde_json::from_str(&hero_canon_text)
        .map_err(|e| format!("cannot parse canonical heroes {hero_canon_path}: {e}"))?;
    let lua_names: Vec<String> = match lua_abilities {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua abilities {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua abilities {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let lua_beh: HashMap<String, Vec<String>> = match lua_behaviors {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua behaviors {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua behaviors {p}: {e}"))?
        }
        None => HashMap::new(),
    };
    #[derive(serde::Deserialize, Default)]
    struct LuaSpecs {
        #[serde(default)]
        heroes: HashMap<String, HashMap<String, serde_json::Value>>,
        #[serde(default)]
        abilities: HashMap<String, HashMap<String, serde_json::Value>>,
    }
    let specs: LuaSpecs = match lua_hero_specs {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua hero specs {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua hero specs {p}: {e}"))?
        }
        None => LuaSpecs::default(),
    };
    let stems: HashMap<String, String> = match ability_stems {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read ability stems {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse ability stems {p}: {e}"))?
        }
        None => HashMap::new(),
    };
    let tables_path = class_tables.ok_or("--emit heroes needs --class-tables JSON")?;
    let tables = load_class_tables(&tables_path)?;
    let kinds_path = canonical_kinds.ok_or("--emit heroes needs --canonical-kinds JSON")?;
    let kinds_text = std::fs::read_to_string(&kinds_path)
        .map_err(|e| format!("cannot read kind tables {kinds_path}: {e}"))?;
    let kind_tables: kinds::KindTables = serde_json::from_str(&kinds_text)
        .map_err(|e| format!("cannot parse kind tables {kinds_path}: {e}"))?;
    let game = kinds::collect_game_facts(vpk_dir.as_deref())?;
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let ab_inp = abilities::AbilityDiscoveryInputs {
        canonical: &canon,
        class_pins: &pins,
        special_keys: &sp_pairs,
        wrapper_zip: wrapper_zip.as_deref(),
        vpk_dir: vpk_dir.as_deref(),
        schema_roots: roots.clone(),
        lua_anames: lua_names,
        lua_behaviors: lua_beh,
        class_tables: Some(&tables),
        ability_modifier_pins: None,
        modifier_semantics: None,
        semantic_pins: &[],
        special_renames: &[],
        loc: None,
    };
    let ab_disc = abilities::discover_abilities(&ab_inp)?;
    let mut lua_hnames: Vec<String> = specs.heroes.keys().cloned().collect();
    lua_hnames.sort();
    let hero_inp = heroes::HeroDiscoveryInputs {
        canonical: &hero_canon,
        wrapper_zip: wrapper_zip.as_deref(),
        schema_roots: roots.clone(),
        lua_hnames,
    };
    let extra_heroes = heroes::discover_extra_heroes(&hero_inp)?;
    let class_map: HashMap<String, String> = pins
        .iter()
        .map(|p| (p.norm.clone(), p.cls.clone()))
        .collect();
    let h_inp = heroes::HeroClassInputs {
        abilities: &ab_disc,
        class_map,
        canonical_heroes: &hero_canon,
        extra_heroes,
        schema_roots: roots,
        vpk_dir: vpk_dir.as_deref(),
        lua_heroes: specs.heroes,
        lua_abilities: specs.abilities,
        ability_stems: stems,
        class_tables: Some(&tables),
    };
    let h_disc = heroes::discover_hero_classes(&h_inp)?;
    let out = heroes::render_heroes(banner, &h_inp, &h_disc, &kind_tables, &game);
    for (rel, content) in &out.files {
        write_text_file(&format!("{out_dir}/{rel}"), content)?;
    }
    Ok((out.ability_links, out.rich, out.thin))
}

fn load_schema_tables(path: &str) -> Result<schema::SchemaTables, String> {
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read schema tables {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse schema tables {path}: {e}"))
}

fn emit_schema(
    out_dir: &str,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    schema_tables: Option<String>,
    class_tables: Option<String>,
    suggested_out: Option<String>,
    banner: &str,
) -> Result<usize, String> {
    let repo = repo_root.clone().unwrap_or_else(|| ".".to_string());
    let st_path = schema_tables.ok_or("--emit schema needs --schema-tables JSON")?;
    let st = load_schema_tables(&st_path)?;
    let ct_path = class_tables.ok_or("--emit schema needs --class-tables JSON")?;
    let ct = load_class_tables(&ct_path)?;
    let out_path = suggested_out.ok_or("--emit schema needs --suggested-out PATH")?;
    let win: HashSet<String> = ct.cpp_win_macros.iter().cloned().collect();
    let modules = schema::parse_all_schema_enums(&repo, &st, &win);
    let enums_out = schema::render_schema_enums(banner, &modules);
    for (rel, content) in &enums_out.files {
        write_text_file(&format!("{out_dir}/{rel}"), content)?;
        if let Some(module) = rel
            .strip_prefix("schema_enums_")
            .and_then(|r| r.strip_suffix(".gen.hpp"))
        {
            if let Some(names) = schema::render_enum_names(banner, module, content) {
                write_text_file(&format!("{out_dir}/names/{module}.gen.hpp"), &names)?;
            }
        }
    }
    let fields_out = schema::render_schema_fields(
        banner,
        dump_dir.as_deref(),
        &repo,
        &st,
        &ct.field_prefixes,
        &win,
        &enums_out.index,
        &enums_out.widths,
        &enums_out.suggested,
    )?;
    for (rel, content) in &fields_out.files {
        write_text_file(&format!("{out_dir}/{rel}"), content)?;
    }
    write_text_file(&out_path, &fields_out.suggested_final)?;
    Ok(enums_out.files.len() + fields_out.files.len())
}

#[derive(serde::Deserialize)]
#[serde(rename_all = "camelCase")]
struct UnitTables {
    building_keys: Vec<String>,
}

fn load_unit_tables(path: &str) -> Result<UnitTables, String> {
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read unit tables {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse unit tables {path}: {e}"))
}

fn emit_units(
    out: &str,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    class_tables: Option<String>,
    unit_tables: Option<String>,
    banner: &str,
) -> Result<usize, String> {
    let tables_path = class_tables.ok_or("--emit units needs --class-tables JSON")?;
    let tables = load_class_tables(&tables_path)?;
    let ut_path = unit_tables.ok_or("--emit units needs --unit-tables JSON")?;
    let ut = load_unit_tables(&ut_path)?;
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let keys: HashSet<String> = ut.building_keys.iter().cloned().collect();
    let metas = units::discover_unit_class_metas(&roots, &tables, &keys);
    let mut reserved: HashSet<String> = tables.hero_base_reserved.iter().cloned().collect();
    reserved.insert("kClassId".to_string());
    let win: HashSet<String> = tables.cpp_win_macros.iter().cloned().collect();
    let text =
        units::render_units_buildings(banner, &metas, &reserved, &win, &tables.field_prefixes);
    write_text_file(out, &text)?;
    Ok(metas.len())
}

fn load_game_tables(path: &str) -> Result<gamedb::GameTables, String> {
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read game tables {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse game tables {path}: {e}"))
}

#[derive(serde::Deserialize, Default)]
struct LuaGameDbJson {
    #[serde(default)]
    items: HashMap<String, HashMap<String, serde_json::Value>>,
    #[serde(default)]
    abilities: HashMap<String, HashMap<String, serde_json::Value>>,
    #[serde(default)]
    heroes: HashMap<String, HashMap<String, serde_json::Value>>,
    #[serde(default)]
    threat_profiles: HashMap<String, HashMap<String, serde_json::Value>>,
    #[serde(default)]
    tether_ranges: HashMap<String, serde_json::Value>,
    #[serde(default)]
    threats_on_self: HashMap<String, HashMap<String, serde_json::Value>>,
    #[serde(default)]
    save_kinds: HashMap<String, Vec<serde_json::Value>>,
    #[serde(default)]
    save_geometry: HashMap<String, HashMap<String, serde_json::Value>>,
}

#[allow(clippy::too_many_arguments)]
fn emit_game_database(
    out: &str,
    canonical: Option<String>,
    canonical_abilities: Option<String>,
    ability_classes: Option<String>,
    canonical_heroes: Option<String>,
    canonical_items: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_abilities: Option<String>,
    lua_behaviors: Option<String>,
    lua_gamedb: Option<String>,
    game_tables: Option<String>,
    domain_ids: Option<String>,
    class_tables: Option<String>,
    banner: &str,
) -> Result<String, String> {
    #[derive(serde::Deserialize)]
    struct CanonicalEntry {
        name: String,
        value: String,
    }
    let sp_canon_path = canonical.ok_or("--emit game-database needs --canonical JSON")?;
    let sp_canon_text = std::fs::read_to_string(&sp_canon_path)
        .map_err(|e| format!("cannot read canonical {sp_canon_path}: {e}"))?;
    let sp_canon: Vec<CanonicalEntry> = serde_json::from_str(&sp_canon_text)
        .map_err(|e| format!("cannot parse canonical {sp_canon_path}: {e}"))?;
    let sp_pairs: Vec<(String, String)> = sp_canon
        .iter()
        .map(|e| (e.name.clone(), e.value.clone()))
        .collect();
    let canon_path =
        canonical_abilities.ok_or("--emit game-database needs --canonical-abilities JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical abilities {canon_path}: {e}"))?;
    let canon: Vec<abilities::CanonicalAbility> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical abilities {canon_path}: {e}"))?;
    let cls_path = ability_classes.ok_or("--emit game-database needs --ability-classes JSON")?;
    let cls_text = std::fs::read_to_string(&cls_path)
        .map_err(|e| format!("cannot read ability classes {cls_path}: {e}"))?;
    let pins: Vec<abilities::AbilityClassPin> = serde_json::from_str(&cls_text)
        .map_err(|e| format!("cannot parse ability classes {cls_path}: {e}"))?;
    let hero_canon_path =
        canonical_heroes.ok_or("--emit game-database needs --canonical-heroes JSON")?;
    let hero_canon_text = std::fs::read_to_string(&hero_canon_path)
        .map_err(|e| format!("cannot read canonical heroes {hero_canon_path}: {e}"))?;
    let hero_canon: Vec<heroes::CanonicalHero> = serde_json::from_str(&hero_canon_text)
        .map_err(|e| format!("cannot parse canonical heroes {hero_canon_path}: {e}"))?;
    let item_canon_path =
        canonical_items.ok_or("--emit game-database needs --canonical-items JSON")?;
    let item_canon_text = std::fs::read_to_string(&item_canon_path)
        .map_err(|e| format!("cannot read canonical items {item_canon_path}: {e}"))?;
    let item_canon: Vec<items::CanonicalItem> = serde_json::from_str(&item_canon_text)
        .map_err(|e| format!("cannot parse canonical items {item_canon_path}: {e}"))?;
    let lua_names: Vec<String> = match lua_abilities {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua abilities {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua abilities {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let lua_beh: HashMap<String, Vec<String>> = match lua_behaviors {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua behaviors {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua behaviors {p}: {e}"))?
        }
        None => HashMap::new(),
    };
    let gdb_path = lua_gamedb.ok_or("--emit game-database needs --lua-gamedb JSON")?;
    let gdb_text = std::fs::read_to_string(&gdb_path)
        .map_err(|e| format!("cannot read lua gamedb {gdb_path}: {e}"))?;
    let gdb_json: LuaGameDbJson = serde_json::from_str(&gdb_text)
        .map_err(|e| format!("cannot parse lua gamedb {gdb_path}: {e}"))?;
    let gt_path = game_tables.ok_or("--emit game-database needs --game-tables JSON")?;
    let gt = load_game_tables(&gt_path)?;
    let dom_path = domain_ids.ok_or("--emit game-database needs --domain-ids FILE")?;
    let dom_text = std::fs::read_to_string(&dom_path)
        .map_err(|e| format!("cannot read domain ids {dom_path}: {e}"))?;
    let tables_path = class_tables.ok_or("--emit game-database needs --class-tables JSON")?;
    let tables = load_class_tables(&tables_path)?;
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let ab_inp = abilities::AbilityDiscoveryInputs {
        canonical: &canon,
        class_pins: &pins,
        special_keys: &sp_pairs,
        wrapper_zip: wrapper_zip.as_deref(),
        vpk_dir: vpk_dir.as_deref(),
        schema_roots: roots.clone(),
        lua_anames: lua_names,
        lua_behaviors: lua_beh,
        class_tables: Some(&tables),
        ability_modifier_pins: None,
        modifier_semantics: None,
        semantic_pins: &[],
        special_renames: &[],
        loc: None,
    };
    let ab_disc = abilities::discover_abilities(&ab_inp)?;
    let item_inp = items::ItemDiscoveryInputs {
        canonical: &item_canon,
        wrapper_zip: wrapper_zip.as_deref(),
        vpk_dir: vpk_dir.as_deref(),
        schema_roots: roots.clone(),
        lua_inames: Vec::new(),
        lua_behaviors: HashMap::new(),
        class_tables: Some(&tables),
    };
    let item_disc = items::discover_item_classes(&item_inp)?;
    let mut lua_hnames: Vec<String> = gdb_json.heroes.keys().cloned().collect();
    lua_hnames.sort();
    let hero_inp = heroes::HeroDiscoveryInputs {
        canonical: &hero_canon,
        wrapper_zip: wrapper_zip.as_deref(),
        schema_roots: roots.clone(),
        lua_hnames,
    };
    let extra_heroes = heroes::discover_extra_heroes(&hero_inp)?;
    let h_inp = heroes::HeroClassInputs {
        abilities: &ab_disc,
        class_map: HashMap::new(),
        canonical_heroes: &hero_canon,
        extra_heroes: extra_heroes.clone(),
        schema_roots: roots,
        vpk_dir: vpk_dir.as_deref(),
        lua_heroes: HashMap::new(),
        lua_abilities: HashMap::new(),
        ability_stems: HashMap::new(),
        class_tables: None,
    };
    let h_disc = heroes::discover_hero_classes(&h_inp)?;
    let mut tether: HashMap<String, f64> = HashMap::new();
    for (k, v) in &gdb_json.tether_ranges {
        if let Some(n) = v.as_f64() {
            tether.insert(k.clone(), n);
        }
    }
    let mut save_kinds: HashMap<String, Vec<String>> = HashMap::new();
    for (k, v) in &gdb_json.save_kinds {
        save_kinds.insert(
            k.clone(),
            v.iter()
                .filter_map(|x| x.as_str().map(|s| s.to_string()))
                .collect(),
        );
    }
    let lua = gamedb::LuaGameDb {
        items: gdb_json.items,
        abilities: gdb_json.abilities,
        heroes: gdb_json.heroes,
        threat_profiles: gdb_json.threat_profiles,
        tether_ranges: tether,
        threats_on_self: gdb_json.threats_on_self,
        save_kinds,
        save_geometry: gdb_json.save_geometry,
    };
    let item_enum_map = gamedb::read_enum_hash_map(&dom_text, "ItemId");
    let ab_enum_map = gamedb::read_enum_hash_map(&dom_text, "AbilityId");
    let hero_enum_map = gamedb::read_enum_hash_map(&dom_text, "HeroId");
    let buff_enum_map = gamedb::read_enum_hash_map(&dom_text, "BuffId");
    let g_inp = gamedb::GameDbInputs {
        abilities: &ab_disc,
        item_recipes: &item_disc.item_recipes,
        canonical_heroes: &hero_canon,
        extra_heroes: &extra_heroes,
        hero_raw: &h_disc.hero_raw,
        unit_raw: &h_disc.unit_raw,
        lua: &lua,
        item_enum_map: &item_enum_map,
        ab_enum_map: &ab_enum_map,
        hero_enum_map: &hero_enum_map,
        buff_enum_map: &buff_enum_map,
        tables: &gt,
    };
    let (text, spec_text, hero_text) = gamedb::render_game_database(banner, &g_inp);
    write_text_file(out, &text)?;
    // SAM-136: the spec shard travels next to the tables header so thin TUs
    // can include the row types without parsing the tables.
    let spec_out = if out.ends_with("game_database.gen.hpp") {
        out.replace("game_database.gen.hpp", "game_database_spec.gen.hpp")
    } else {
        format!("{out}.spec.hpp")
    };
    write_text_file(&spec_out, &spec_text)?;
    // SAM-136: the heroes-domain shard travels next to the tables header so
    // thin hero TUs (kSpec + per-hero lookups) parse ~93 KB, not 0.9 MB.
    let hero_out = if out.ends_with("game_database.gen.hpp") {
        out.replace("game_database.gen.hpp", "game_database_heroes.gen.hpp")
    } else {
        format!("{out}.heroes.hpp")
    };
    write_text_file(&hero_out, &hero_text)?;
    Ok(format!(
        "game_database rendered ({} bytes) + spec ({} bytes) + heroes ({} bytes)",
        text.len(),
        spec_text.len(),
        hero_text.len()
    ))
}

fn emit_engine_interfaces(d2d_dir: Option<String>, banner: &str) -> Result<String, String> {
    let interfaces = read_d2d_file(d2d_dir.as_deref(), "interfaces.hpp")
        .map(|t| engine::parse_nested_symbols(&t, "interfaces"))
        .unwrap_or_default();
    let offsets = read_d2d_file(d2d_dir.as_deref(), "offsets.hpp")
        .map(|t| engine::parse_nested_symbols(&t, "offsets"))
        .unwrap_or_default();
    let buttons = read_d2d_file(d2d_dir.as_deref(), "buttons.hpp")
        .map(|t| engine::parse_buttons(&t))
        .unwrap_or_default();
    if interfaces.is_empty() && offsets.is_empty() && buttons.is_empty() {
        return Err("no dota2dumped input (interfaces/offsets/buttons all empty)".to_string());
    }
    Ok(engine::render_engine_interfaces(
        banner,
        &interfaces,
        &offsets,
        &buttons,
    ))
}

fn emit_protobuf(dump_dir: Option<String>, banner: &str) -> Result<String, String> {
    let dir = dump_dir.ok_or("--emit protobuf needs --dump-dir DIR")?;
    schema::render_protobuf_fields(banner, &dir)
        .ok_or_else(|| "no _protobuf input in dump; refusing to emit emptiness".to_string())
}

fn emit_ability_stems(
    canonical: Option<String>,
    canonical_abilities: Option<String>,
    ability_classes: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_abilities: Option<String>,
    lua_behaviors: Option<String>,
    canonical_kinds: Option<String>,
    class_tables: Option<String>,
    semantic_methods: Option<String>,
    special_key_renames: Option<String>,
    loc: Option<String>,
) -> Result<HashMap<String, String>, String> {
    #[derive(serde::Deserialize)]
    struct CanonicalEntry {
        name: String,
        value: String,
    }
    let sp_canon_path = canonical.ok_or("--emit ability-stems needs --canonical JSON")?;
    let sp_canon_text = std::fs::read_to_string(&sp_canon_path)
        .map_err(|e| format!("cannot read canonical {sp_canon_path}: {e}"))?;
    let sp_canon: Vec<CanonicalEntry> = serde_json::from_str(&sp_canon_text)
        .map_err(|e| format!("cannot parse canonical {sp_canon_path}: {e}"))?;
    let sp_pairs: Vec<(String, String)> = sp_canon
        .iter()
        .map(|e| (e.name.clone(), e.value.clone()))
        .collect();
    let canon_path =
        canonical_abilities.ok_or("--emit ability-stems needs --canonical-abilities JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical abilities {canon_path}: {e}"))?;
    let canon: Vec<abilities::CanonicalAbility> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical abilities {canon_path}: {e}"))?;
    let cls_path = ability_classes.ok_or("--emit ability-stems needs --ability-classes JSON")?;
    let cls_text = std::fs::read_to_string(&cls_path)
        .map_err(|e| format!("cannot read ability classes {cls_path}: {e}"))?;
    let pins: Vec<abilities::AbilityClassPin> = serde_json::from_str(&cls_text)
        .map_err(|e| format!("cannot parse ability classes {cls_path}: {e}"))?;
    let lua_names: Vec<String> = match lua_abilities {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua abilities {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua abilities {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let lua_beh: HashMap<String, Vec<String>> = match lua_behaviors {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua behaviors {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua behaviors {p}: {e}"))?
        }
        None => HashMap::new(),
    };
    let tables_path = class_tables.ok_or("--emit ability-stems needs --class-tables JSON")?;
    let tables = load_class_tables(&tables_path)?;
    let kinds_path = canonical_kinds.ok_or("--emit ability-stems needs --canonical-kinds JSON")?;
    let kinds_text = std::fs::read_to_string(&kinds_path)
        .map_err(|e| format!("cannot read kind tables {kinds_path}: {e}"))?;
    let kind_tables: kinds::KindTables = serde_json::from_str(&kinds_text)
        .map_err(|e| format!("cannot parse kind tables {kinds_path}: {e}"))?;
    let game = kinds::collect_game_facts(vpk_dir.as_deref())?;
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    // SAM-143/K6: CUE pins and doc lines feed the same render the live
    // header emitter uses, so stems match the shipped shards.
    let sem_pins = load_opt_semantic_pins(semantic_methods)?;
    let renames = load_opt_special_renames(special_key_renames)?;
    if loc.is_none() {
        eprintln!("WARN: no --loc localization table, doc comments skipped");
    }
    let loc_map = items::load_loc(loc.as_deref());
    let inp = abilities::AbilityDiscoveryInputs {
        canonical: &canon,
        class_pins: &pins,
        special_keys: &sp_pairs,
        wrapper_zip: wrapper_zip.as_deref(),
        vpk_dir: vpk_dir.as_deref(),
        schema_roots: roots,
        lua_anames: lua_names,
        lua_behaviors: lua_beh,
        class_tables: Some(&tables),
        ability_modifier_pins: None,
        modifier_semantics: None,
        semantic_pins: &sem_pins,
        special_renames: &renames,
        loc: Some(&loc_map),
    };
    let disc = abilities::discover_abilities(&inp)?;
    // Same map the oracle feeds write_abilities_header (discovery-local),
    // so grouping/packing — and therefore stems — match exactly.
    let sp_map = disc.special_str_to_enum.clone();
    // Group classes (encounter order = sorted k_low), then shard —
    // identical to emit_abilities so stems match the shards.
    let mut groups: Vec<(String, Vec<(String, Vec<String>)>)> = Vec::new();
    let mut group_idx: HashMap<String, usize> = HashMap::new();
    // canon_metas render exactly like discovered metas: pinned canonical
    // abilities (class pins) get the same facades, otherwise the pin set
    // silently drops them from the generated surface (SAM-51).
    // Stems ignore kData (no VPK oracle here by design).
    let no_upgrades: HashMap<String, upgrades::SpecialUpgrade> = HashMap::new();
    for (_k, meta) in disc.metas.iter().chain(disc.canon_metas.iter()) {
        let (gkey, body) = abilities::render_ability_class(
            meta,
            &sp_map,
            &tables,
            &kind_tables,
            &game,
            &no_upgrades,
        );
        match group_idx.get(&gkey).copied() {
            Some(i) => groups[i].1.push((meta.cpp_cls.clone(), body)),
            None => {
                group_idx.insert(gkey.clone(), groups.len());
                groups.push((gkey, vec![(meta.cpp_cls.clone(), body)]));
            }
        }
    }
    groups.sort_by(|a, b| a.0.cmp(&b.0));
    let packed = classes::pack_ability_shards(&groups);
    let mut stems: HashMap<String, String> = HashMap::new();
    for (stem, chunks) in &packed {
        for (cls, _) in chunks {
            stems.insert(cls.to_lowercase(), stem.clone());
        }
    }
    Ok(stems)
}

fn emit_unit_ids(
    dump_dir: Option<String>,
    repo_root: Option<String>,
) -> Result<(String, usize), String> {
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let classes = units::discover_unit_classes(&roots);
    Ok(units::emit_unit_ids(&classes))
}

fn read_d2d_file(d2d_dir: Option<&str>, name: &str) -> Option<String> {
    let dir = d2d_dir?;
    let p = format!("{dir}/{name}");
    if !std::path::Path::new(&p).exists() {
        return None;
    }
    std::fs::read(&p).ok().map(|b| vpk::decode_ignore(&b))
}

fn emit_engine_ids(
    d2d_dir: Option<String>,
    prev_header: Option<String>,
) -> Result<(String, usize), String> {
    let interfaces = read_d2d_file(d2d_dir.as_deref(), "interfaces.hpp")
        .map(|t| engine::parse_nested_symbols(&t, "interfaces"))
        .unwrap_or_default();
    let offsets = read_d2d_file(d2d_dir.as_deref(), "offsets.hpp")
        .map(|t| engine::parse_nested_symbols(&t, "offsets"))
        .unwrap_or_default();
    let buttons = read_d2d_file(d2d_dir.as_deref(), "buttons.hpp")
        .map(|t| engine::parse_buttons(&t))
        .unwrap_or_default();
    Ok(engine::emit_engine_ids(
        &interfaces,
        &offsets,
        &buttons,
        prev_header.as_deref(),
    ))
}

fn emit_tail_ids(
    vpk_dir: Option<String>,
    dump_dir: Option<String>,
    lua_facets: Option<String>,
) -> Result<(String, usize), String> {
    let lua_names: Vec<String> = match lua_facets {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua facets {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua facets {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let inp = tail::TailInputs {
        vpk_dir,
        dump_dir,
        lua_facets: lua_names,
    };
    tail::emit_tail(&inp)
}

fn emit_special_kinds(
    canonical: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    canonical_kinds: Option<String>,
    special_key_renames: Option<String>,
    banner: &str,
) -> Result<(String, usize), String> {
    // Same discovery as --emit special-keys (the table keys on raw strings).
    let canon_path = canonical.ok_or("--emit special-kinds needs --canonical JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical {canon_path}: {e}"))?;
    #[derive(serde::Deserialize)]
    struct CanonicalEntry {
        name: String,
        value: String,
    }
    let canon: Vec<CanonicalEntry> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical {canon_path}: {e}"))?;
    let canon_pairs: Vec<(String, String)> = canon
        .iter()
        .map(|e| (e.name.clone(), e.value.clone()))
        .collect();
    let renames = load_opt_special_renames(special_key_renames)?;
    let found = discover_special_names(
        &canon_pairs,
        wrapper_zip.as_deref(),
        vpk_dir.as_deref(),
        &renames,
    )?;
    let kinds_path = canonical_kinds.ok_or("--emit special-kinds needs --canonical-kinds JSON")?;
    let kinds_text = std::fs::read_to_string(&kinds_path)
        .map_err(|e| format!("cannot read kind tables {kinds_path}: {e}"))?;
    let tables: kinds::KindTables = serde_json::from_str(&kinds_text)
        .map_err(|e| format!("cannot parse kind tables {kinds_path}: {e}"))?;
    let game = kinds::collect_game_facts(vpk_dir.as_deref())?;
    kinds::emit_kinds(banner, found.entries(), &tables, &game)
}

fn load_class_tables(path: &str) -> Result<classes::ClassTables, String> {
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read class tables {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse class tables {path}: {e}"))
}

fn load_kind_tables(path: &str) -> Result<kinds::KindTables, String> {
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read kind tables {path}: {e}"))?;
    serde_json::from_str(&text).map_err(|e| format!("cannot parse kind tables {path}: {e}"))
}

/// SAM-138/K4: `cue export -e modifierStates` (array of
/// `{modifier, states, roles}`) as a modifier → semantics map.
/// Fail-closed on unknown states/roles; duplicate rows merge.
fn load_modifier_states(path: &str) -> Result<effects::ModifierSemanticsTable, String> {
    #[derive(serde::Deserialize)]
    struct Row {
        modifier: String,
        #[serde(default)]
        states: Vec<String>,
        #[serde(default)]
        roles: Vec<String>,
    }
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read modifier states {path}: {e}"))?;
    let rows: Vec<Row> = serde_json::from_str(&text)
        .map_err(|e| format!("cannot parse modifier states {path}: {e}"))?;
    let mut out = effects::ModifierSemanticsTable::new();
    for r in rows {
        for s in &r.states {
            if !effects::MODIFIER_STATES.contains(&s.as_str()) {
                return Err(format!("modifier states {path}: unknown state {s}"));
            }
        }
        for role in &r.roles {
            if !["Shield", "HealthRestore", "ManaRestore"].contains(&role.as_str()) {
                return Err(format!("modifier states {path}: unknown role {role}"));
            }
        }
        let e = out.entry(r.modifier.clone()).or_default();
        e.states.extend(r.states);
        e.roles.extend(r.roles);
    }
    for e in out.values_mut() {
        e.states.sort();
        e.states.dedup();
        e.roles.sort();
        e.roles.dedup();
    }
    Ok(out)
}

/// SAM-138/K4: `cue export -e abilityModifiers` (array of
/// `{ability, modifiers}`) as an ability → modifiers map.
fn load_ability_pins(path: &str) -> Result<effects::AbilityModifierPins, String> {
    #[derive(serde::Deserialize)]
    struct Row {
        ability: String,
        #[serde(default)]
        modifiers: Vec<String>,
    }
    let text = std::fs::read_to_string(path)
        .map_err(|e| format!("cannot read ability modifiers {path}: {e}"))?;
    let rows: Vec<Row> = serde_json::from_str(&text)
        .map_err(|e| format!("cannot parse ability modifiers {path}: {e}"))?;
    let mut out = effects::AbilityModifierPins::new();
    for r in rows {
        let e = out.entry(r.ability.clone()).or_insert_with(Vec::new);
        e.extend(r.modifiers);
    }
    for v in out.values_mut() {
        v.sort();
        v.dedup();
    }
    Ok(out)
}

/// Thin public header `dota/<kind>/<name>.hpp` that forwards to the generated shard
/// `dota/generated/<kind>/<stem>.gen.hpp`.
pub(crate) fn face_include(banner: &str, kind: &str, stem: &str) -> String {
    format!(
        "#pragma once\n\n{banner}\n// Face include: forwards to generated/{kind}/{stem}.gen.hpp\n\n#include \"dota/generated/{kind}/{stem}.gen.hpp\"\n"
    )
}

fn write_text_file(path: &str, text: &str) -> Result<(), String> {
    if let Some(parent) = std::path::PathBuf::from(path).parent() {
        if !parent.as_os_str().is_empty() {
            std::fs::create_dir_all(parent)
                .map_err(|e| format!("cannot create {}: {e}", parent.display()))?;
        }
    }
    std::fs::write(path, text.as_bytes()).map_err(|e| format!("cannot write {path}: {e}"))
}

fn emit_abilities(
    out_dir: &str,
    canonical: Option<String>,
    canonical_abilities: Option<String>,
    ability_classes: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_abilities: Option<String>,
    lua_behaviors: Option<String>,
    canonical_kinds: Option<String>,
    class_tables: Option<String>,
    modifier_states: Option<String>,
    ability_modifiers: Option<String>,
    semantic_methods: Option<String>,
    special_key_renames: Option<String>,
    loc: Option<String>,
    banner: &str,
) -> Result<usize, String> {
    #[derive(serde::Deserialize)]
    struct CanonicalEntry {
        name: String,
        value: String,
    }
    let sp_canon_path = canonical
        .clone()
        .ok_or("--emit abilities needs --canonical JSON")?;
    let sp_canon_text = std::fs::read_to_string(&sp_canon_path)
        .map_err(|e| format!("cannot read canonical {sp_canon_path}: {e}"))?;
    let sp_canon: Vec<CanonicalEntry> = serde_json::from_str(&sp_canon_text)
        .map_err(|e| format!("cannot parse canonical {sp_canon_path}: {e}"))?;
    let sp_pairs: Vec<(String, String)> = sp_canon
        .iter()
        .map(|e| (e.name.clone(), e.value.clone()))
        .collect();
    // SAM-143/K6: curated pins rename exact SpecialKey ties and add
    // semantic accessors; `--loc` feeds class + special doc lines.
    let sem_pins = load_opt_semantic_pins(semantic_methods)?;
    let renames = load_opt_special_renames(special_key_renames)?;
    if loc.is_none() {
        eprintln!("WARN: no --loc localization table, doc comments skipped");
    }
    let loc_map = items::load_loc(loc.as_deref());
    let sp_set = discover_special_names(
        &sp_pairs,
        wrapper_zip.as_deref(),
        vpk_dir.as_deref(),
        &renames,
    )?;
    let canon_path =
        canonical_abilities.ok_or("--emit abilities needs --canonical-abilities JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical abilities {canon_path}: {e}"))?;
    let canon: Vec<abilities::CanonicalAbility> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical abilities {canon_path}: {e}"))?;
    let cls_path = ability_classes.ok_or("--emit abilities needs --ability-classes JSON")?;
    let cls_text = std::fs::read_to_string(&cls_path)
        .map_err(|e| format!("cannot read ability classes {cls_path}: {e}"))?;
    let pins: Vec<abilities::AbilityClassPin> = serde_json::from_str(&cls_text)
        .map_err(|e| format!("cannot parse ability classes {cls_path}: {e}"))?;
    let lua_names: Vec<String> = match lua_abilities {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua abilities {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua abilities {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let tables_path = class_tables.ok_or("--emit abilities needs --class-tables JSON")?;
    let tables = load_class_tables(&tables_path)?;
    let kinds_path = canonical_kinds.ok_or("--emit abilities needs --canonical-kinds JSON")?;
    let kinds_text = std::fs::read_to_string(&kinds_path)
        .map_err(|e| format!("cannot read kind tables {kinds_path}: {e}"))?;
    let kind_tables: kinds::KindTables = serde_json::from_str(&kinds_text)
        .map_err(|e| format!("cannot parse kind tables {kinds_path}: {e}"))?;
    let game = kinds::collect_game_facts(vpk_dir.as_deref())?;
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let lua_beh: HashMap<String, Vec<String>> = match lua_behaviors {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua behaviors {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua behaviors {p}: {e}"))?
        }
        None => HashMap::new(),
    };
    let sem = match modifier_states {
        Some(p) => load_modifier_states(&p)?,
        None => effects::ModifierSemanticsTable::new(),
    };
    let pins_k4 = match ability_modifiers {
        Some(p) => load_ability_pins(&p)?,
        None => effects::AbilityModifierPins::new(),
    };
    let inp = abilities::AbilityDiscoveryInputs {
        canonical: &canon,
        class_pins: &pins,
        special_keys: &sp_pairs,
        wrapper_zip: wrapper_zip.as_deref(),
        vpk_dir: vpk_dir.as_deref(),
        schema_roots: roots,
        lua_anames: lua_names,
        lua_behaviors: lua_beh,
        class_tables: Some(&tables),
        ability_modifier_pins: Some(&pins_k4),
        modifier_semantics: Some(&sem),
        semantic_pins: &sem_pins,
        special_renames: &renames,
        loc: Some(&loc_map),
    };
    let disc = abilities::discover_abilities(&inp)?;
    let sp_map = sp_set.str_to_enum();
    // K5 kData (SAM-140): per-ability upgrade rows from the VPK oracle;
    // empty without it, so hermetic runs render no kData lines.
    let mut upgrade_by_ability: HashMap<String, HashMap<String, upgrades::SpecialUpgrade>> =
        HashMap::new();
    for (ab, key, up) in upgrades::load_upgrades(vpk_dir.as_deref())? {
        upgrade_by_ability.entry(ab).or_default().insert(key, up);
    }
    let no_upgrades: HashMap<String, upgrades::SpecialUpgrade> = HashMap::new();
    // Group classes (encounter order = sorted k_low), then shard.
    let mut groups: Vec<(String, Vec<(String, Vec<String>)>)> = Vec::new();
    let mut group_idx: HashMap<String, usize> = HashMap::new();
    for (_k, meta) in disc.metas.iter().chain(disc.canon_metas.iter()) {
        let ups = upgrade_by_ability
            .get(&meta.raw_name)
            .unwrap_or(&no_upgrades);
        let (gkey, body) =
            abilities::render_ability_class(meta, &sp_map, &tables, &kind_tables, &game, ups);
        match group_idx.get(&gkey).copied() {
            Some(i) => groups[i].1.push((meta.cpp_cls.clone(), body)),
            None => {
                group_idx.insert(gkey.clone(), groups.len());
                groups.push((gkey, vec![(meta.cpp_cls.clone(), body)]));
            }
        }
    }
    groups.sort_by(|a, b| a.0.cmp(&b.0));
    let packed = classes::pack_ability_shards(&groups);
    let mut names: Vec<String> = Vec::new();
    for (stem, entries) in &packed {
        names.push(stem.clone());
        let mut body: Vec<String> = Vec::new();
        for (_, class_lines) in entries {
            body.extend(class_lines.iter().cloned());
        }
        // NOTE: stem rides on the SAME line (adjacent literals concatenate).
        let mut text = format!("#pragma once\n\n{banner}\n// ability group '{stem}' (per-hero split; umbrella: abilities.gen.hpp)\n\n");
        text.push_str("#include \"dota/ability_base.hpp\"\n#include \"dota/core_entities.hpp\"\n\nnamespace dota::abilities {\n\n");
        text.push_str(&classes::with_layout_asserts(&body.join("\n")));
        text.push_str("\n\n} // namespace dota::abilities\n");
        write_text_file(&format!("{out_dir}/abilities/{stem}.gen.hpp"), &text)?;
    }
    names.sort();
    let mut umbrella = format!(
        "#pragma once\n\n{banner}\n// ALL abilities with behavioral bases, roles, schema fields & SpecialKeys\n//\n// Per-hero split: each class lives in abilities/<group>.gen.hpp; this\n// umbrella keeps the full surface for code that includes it directly.\n\n"
    );
    for inc in classes::group_include_lines(&names, "abilities") {
        umbrella.push_str(&inc);
        umbrella.push('\n');
    }
    write_text_file(&format!("{out_dir}/abilities.gen.hpp"), &umbrella)?;
    Ok(disc.metas.len() + disc.canon_metas.len())
}

fn split_item_classes(lines: &[String]) -> Vec<(String, Vec<String>)> {
    let mut entries: Vec<(String, Vec<String>)> = Vec::new();
    let mut cur: Option<Vec<String>> = None;
    let mut alias: Option<String> = None;
    for ln in lines {
        if cur.is_none() && ln.starts_with("class ") {
            cur = Some(vec![ln.clone()]);
        } else if let Some(c) = cur.as_mut() {
            c.push(ln.clone());
            if ln == "};" {
                c.push(String::new());
                let name = c[0].split_whitespace().nth(1).unwrap_or("").to_string();
                entries.push((name, std::mem::take(c)));
                cur = None;
            }
        } else if ln.starts_with("using ") {
            alias = Some(ln.clone());
        }
    }
    if let Some(a) = alias {
        for (name, body) in entries.iter_mut() {
            if name == "Sheepstick" {
                body.push(a);
                body.push(String::new());
                break;
            }
        }
    }
    entries
}

fn emit_items(
    out_dir: &str,
    canonical: Option<String>,
    canonical_items: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_items: Option<String>,
    lua_behaviors: Option<String>,
    canonical_kinds: Option<String>,
    class_tables: Option<String>,
    banner: &str,
) -> Result<usize, String> {
    let sp_canon_path = canonical.ok_or("--emit items needs --canonical JSON")?;
    let sp_canon_text = std::fs::read_to_string(&sp_canon_path)
        .map_err(|e| format!("cannot read canonical {sp_canon_path}: {e}"))?;
    #[derive(serde::Deserialize)]
    struct CanonicalEntry {
        name: String,
        value: String,
    }
    let sp_canon: Vec<CanonicalEntry> = serde_json::from_str(&sp_canon_text)
        .map_err(|e| format!("cannot parse canonical {sp_canon_path}: {e}"))?;
    let sp_pairs: Vec<(String, String)> = sp_canon
        .iter()
        .map(|e| (e.name.clone(), e.value.clone()))
        .collect();
    let sp_found =
        discover_special_names(&sp_pairs, wrapper_zip.as_deref(), vpk_dir.as_deref(), &[])?;
    let sp_map = sp_found.str_to_enum();
    let canon_path = canonical_items.ok_or("--emit items needs --canonical-items JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical items {canon_path}: {e}"))?;
    let canon: Vec<items::CanonicalItem> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical items {canon_path}: {e}"))?;
    let tables_path = class_tables.ok_or("--emit items needs --class-tables JSON")?;
    let tables = load_class_tables(&tables_path)?;
    let kinds_path = canonical_kinds.ok_or("--emit items needs --canonical-kinds JSON")?;
    let kinds_text = std::fs::read_to_string(&kinds_path)
        .map_err(|e| format!("cannot read kind tables {kinds_path}: {e}"))?;
    let kind_tables: kinds::KindTables = serde_json::from_str(&kinds_text)
        .map_err(|e| format!("cannot parse kind tables {kinds_path}: {e}"))?;
    let game = kinds::collect_game_facts(vpk_dir.as_deref())?;
    let lua_beh: HashMap<String, Vec<String>> = match lua_behaviors {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua behaviors {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua behaviors {p}: {e}"))?
        }
        None => HashMap::new(),
    };
    let lua_names: Vec<String> = match lua_items {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua items {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua items {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let inp = items::ItemDiscoveryInputs {
        canonical: &canon,
        wrapper_zip: wrapper_zip.as_deref(),
        vpk_dir: vpk_dir.as_deref(),
        schema_roots: roots,
        lua_inames: lua_names,
        lua_behaviors: lua_beh,
        class_tables: Some(&tables),
    };
    let disc = items::discover_item_classes(&inp)?;
    let mut lines: Vec<String> = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// All items with behavioral bases, schema + SpecialKey getters.".to_string(),
        String::new(),
        "#include \"dota/core_entities.hpp\"".to_string(),
        "#include \"dota/async.hpp\"".to_string(),
        String::new(),
        "namespace dota::items {".to_string(),
        String::new(),
    ];
    let mut seen_item_cls: HashSet<String> = canon.iter().map(|e| e.cls.to_lowercase()).collect();
    for e in &canon {
        let (k0, k1, k2) = items::item_lookup_keys(&e.cls, &e.name);
        let mut beh: HashSet<String> = HashSet::new();
        for k in [&k0, &k1, &k2] {
            if let Some(b) = disc.behaviors.get(k) {
                beh.extend(b.iter().cloned());
            }
        }
        let base = if beh.is_empty() {
            e.class.clone()
        } else {
            crate::classes::classify_ability_base(&beh, true).to_string()
        };
        let mut fields: Vec<crate::classes::SchemaFieldDef> = Vec::new();
        for k in [&k0, &k1, &k2] {
            if let Some(f) = disc.fields.get(k) {
                crate::classes::merge_fields(&mut fields, f);
            }
        }
        if e.cls == "Bottle" {
            if let Some(f) = disc.fields.get("emptybottle") {
                crate::classes::merge_fields(&mut fields, f);
            }
        }
        let mut sp_keys: Vec<String> = Vec::new();
        let mut seen: HashSet<String> = HashSet::new();
        for k in [&k0, &k1, &k2] {
            if let Some(list) = disc.specials.get(k) {
                for sp in list {
                    if seen.insert(sp.clone()) {
                        sp_keys.push(sp.clone());
                    }
                }
            }
        }
        let specs: Vec<(String, String, String)> = e
            .specials
            .iter()
            .map(|s| (s.field.clone(), s.type_.clone(), s.key.clone()))
            .collect();
        lines.extend(items::render_canonical_item(
            &e.cls,
            &e.enum_ident,
            &base,
            &specs,
            &fields,
            &sp_keys,
            &sp_map,
            &tables,
            &kind_tables,
            &game,
        ));
    }
    lines.push("using ScytheOfVyse = Sheepstick;".to_string());
    lines.push(String::new());
    for (cls, iname) in &disc.extras {
        let ident = ident::sanitize_ident(cls);
        if seen_item_cls.contains(&ident.to_lowercase()) {
            continue;
        }
        seen_item_cls.insert(ident.to_lowercase());
        let (k0, k1, k2) = items::item_lookup_keys(&ident, iname);
        let mut beh: HashSet<String> = HashSet::new();
        for k in [&k0, &k1, &k2] {
            if let Some(b) = disc.behaviors.get(k) {
                beh.extend(b.iter().cloned());
            }
        }
        let base = crate::classes::classify_ability_base(&beh, true).to_string();
        let mut fields: Vec<crate::classes::SchemaFieldDef> = Vec::new();
        for k in [&k0, &k1, &k2] {
            if let Some(f) = disc.fields.get(k) {
                crate::classes::merge_fields(&mut fields, f);
            }
        }
        let mut sp_keys: Vec<String> = Vec::new();
        let mut seen: HashSet<String> = HashSet::new();
        for k in [&k0, &k1, &k2] {
            if let Some(list) = disc.specials.get(k) {
                for sp in list {
                    if seen.insert(sp.clone()) {
                        sp_keys.push(sp.clone());
                    }
                }
            }
        }
        lines.extend(items::render_extra_item(
            &ident,
            &base,
            &fields,
            &sp_keys,
            &sp_map,
            &tables,
            &kind_tables,
            &game,
        ));
    }
    let entries = split_item_classes(&lines);
    let mut groups: Vec<(String, Vec<(String, Vec<String>)>)> =
        vec![("items".to_string(), entries)];
    groups.sort_by(|a, b| a.0.cmp(&b.0));
    let packed = classes::pack_ability_shards(&groups);
    let mut names: Vec<String> = Vec::new();
    for (stem, chunks) in &packed {
        names.push(stem.clone());
        let mut body: Vec<String> = vec![
            "#pragma once".to_string(),
            String::new(),
            banner.to_string(),
            "// shard of the items.gen.hpp umbrella".to_string(),
            String::new(),
            "#include \"dota/core_entities.hpp\"".to_string(),
            "#include \"dota/async.hpp\"".to_string(),
            String::new(),
            "namespace dota::items {".to_string(),
            String::new(),
        ];
        for (_, chunk) in chunks {
            body.extend(chunk.iter().cloned());
        }
        body.push(String::new());
        body.push("} // namespace dota::items".to_string());
        body.push(String::new());
        write_text_file(
            &format!("{out_dir}/items/{stem}.gen.hpp"),
            &classes::with_layout_asserts(&body.join("\n")),
        )?;
        // Face includes `dota/items/<item>.hpp`: one thin header per item class.
        for (cls, _) in chunks {
            write_text_file(
                &format!("{out_dir}/../items/{}.hpp", ident::to_snake(cls)),
                &face_include(banner, "items", stem),
            )?;
        }
    }
    names.sort();
    let mut umbrella = vec![
        "#pragma once".to_string(),
        String::new(),
        banner.to_string(),
        "// items umbrella; classes live in items/*.gen.hpp shards".to_string(),
        String::new(),
    ];
    for inc in classes::group_include_lines(&names, "items") {
        umbrella.push(inc);
    }
    umbrella.push(String::new());
    write_text_file(&format!("{out_dir}/items.gen.hpp"), &umbrella.join("\n"))?;
    Ok(disc.extras.len())
}

fn emit_item_ids(
    canonical_items: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    dump_dir: Option<String>,
    repo_root: Option<String>,
    lua_items: Option<String>,
    loc: Option<String>,
) -> Result<(String, usize), String> {
    let canon_path = canonical_items.ok_or("--emit item-ids needs --canonical-items JSON")?;
    let canon_text = std::fs::read_to_string(&canon_path)
        .map_err(|e| format!("cannot read canonical items {canon_path}: {e}"))?;
    let canon: Vec<items::CanonicalItem> = serde_json::from_str(&canon_text)
        .map_err(|e| format!("cannot parse canonical items {canon_path}: {e}"))?;
    let lua_names: Vec<String> = match lua_items {
        Some(p) => {
            let t = std::fs::read_to_string(&p)
                .map_err(|e| format!("cannot read lua items {p}: {e}"))?;
            serde_json::from_str(&t).map_err(|e| format!("cannot parse lua items {p}: {e}"))?
        }
        None => Vec::new(),
    };
    let roots = items::schema_roots(dump_dir.as_deref(), repo_root.as_deref().unwrap_or("."));
    let inp = items::ItemDiscoveryInputs {
        canonical: &canon,
        wrapper_zip: wrapper_zip.as_deref(),
        vpk_dir: vpk_dir.as_deref(),
        schema_roots: roots,
        lua_inames: lua_names,
        lua_behaviors: HashMap::new(),
        class_tables: None,
    };
    let extras = items::discover_extra_items(&inp)?;
    if loc.is_none() {
        eprintln!("WARN: no --loc localization table, doc comments skipped");
    }
    let loc_map = items::load_loc(loc.as_deref());
    Ok(items::emit_item_ids(&canon, &extras, &loc_map))
}

fn read_wrapper_names(zip_path: &str) -> Result<Vec<String>, String> {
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
    let mut found = Vec::new();
    for name in names {
        let is_items =
            name.starts_with("wrapper-master/wrapper/Objects/Items/") && name.ends_with(".ts");
        let is_abilities =
            name.starts_with("wrapper-master/wrapper/Objects/Abilities/") && name.ends_with(".ts");
        if !is_items && !is_abilities {
            continue;
        }
        // File stem (Python: Path(n).stem): items without item_ prefix and
        // the Abilities/Base/ folder are skipped before any registration.
        let stem = name.rsplit('/').next().unwrap_or(&name);
        let stem = stem.strip_suffix(".ts").unwrap_or(stem);
        if is_items && !stem.starts_with("item_") {
            continue;
        }
        if is_abilities && name.starts_with("wrapper-master/wrapper/Objects/Abilities/Base/") {
            continue;
        }
        let mut entry = zip
            .by_name(&name)
            .map_err(|e| format!("cannot read {name}: {e}"))?;
        let mut buf = Vec::new();
        use std::io::Read as _;
        entry
            .read_to_end(&mut buf)
            .map_err(|e| format!("cannot read {name}: {e}"))?;
        // Python decodes with errors="ignore".
        let text = vpk::decode_ignore(&buf);
        found.extend(discover::find_get_special_value(&text));
    }
    Ok(found)
}

fn write_or_check(
    out: &str,
    text: &str,
    count: usize,
    strict: bool,
    check: bool,
) -> Result<(), String> {
    if strict {
        let problems = machine_dependent_lines(text);
        if !problems.is_empty() {
            return Err(problems.join("\n"));
        }
    }
    if check {
        let current = std::fs::read_to_string(out).unwrap_or_default();
        if current != text {
            return Err(format!("CHECK-FAIL: {out} differs"));
        }
        println!("ok {out} (byte-identical)");
        return Ok(());
    }
    if let Some(parent) = std::path::PathBuf::from(out).parent() {
        if !parent.as_os_str().is_empty() {
            std::fs::create_dir_all(parent)
                .map_err(|e| format!("cannot create {}: {e}", parent.display()))?;
        }
    }
    std::fs::write(out, text.as_bytes()).map_err(|e| format!("cannot write {out}: {e}"))?;
    println!("wrote {out} ({} bytes, {count} entries)", text.len());
    Ok(())
}

fn load_name_value(path: &str) -> Result<Vec<(String, String)>, String> {
    #[derive(serde::Deserialize)]
    struct NameValue {
        #[serde(default)]
        name: String,
        #[serde(default)]
        value: String,
    }
    let text =
        std::fs::read_to_string(path).map_err(|e| format!("cannot read canonical {path}: {e}"))?;
    let rows: Vec<NameValue> =
        serde_json::from_str(&text).map_err(|e| format!("cannot parse canonical {path}: {e}"))?;
    Ok(rows.into_iter().map(|r| (r.name, r.value)).collect())
}

fn load_names(path: &str) -> Result<Vec<String>, String> {
    Ok(load_name_value(path)?
        .into_iter()
        .map(|(n, _)| n)
        .filter(|s| !s.is_empty())
        .collect())
}

fn empty_kind_tables() -> kinds::KindTables {
    kinds::KindTables {
        pins: Vec::new(),
        force_float: Vec::new(),
        bool_prefixes: Vec::new(),
        qualifiers: Vec::new(),
        duration_nouns: Vec::new(),
        duration_pairs: Vec::new(),
        generic_excludes: Vec::new(),
        distance_nouns: Vec::new(),
        speed_nouns: Vec::new(),
    }
}

/// SAM-135/K1: deterministic `build/codegen-report.md`.
#[allow(clippy::too_many_arguments)]
fn emit_report(
    out: &str,
    ir_hash: Option<String>,
    dota_build: Option<String>,
    canonical: Option<String>,
    canonical_kinds: Option<String>,
    canonical_abilities: Option<String>,
    canonical_heroes: Option<String>,
    canonical_items: Option<String>,
    canonical_buffs: Option<String>,
    wrapper_zip: Option<String>,
    vpk_dir: Option<String>,
    domain_ids: Option<String>,
    modifier_states: Option<String>,
    ability_modifiers: Option<String>,
    special_key_renames: Option<String>,
) -> Result<(), String> {
    let pairs = match canonical {
        Some(p) => load_name_value(&p)?,
        None => Vec::new(),
    };
    let tables = match canonical_kinds {
        Some(p) => load_kind_tables(&p)?,
        None => empty_kind_tables(),
    };
    let game = kinds::collect_game_facts(vpk_dir.as_deref())?;
    let pins: HashMap<&str, &str> = tables
        .pins
        .iter()
        .map(|p| (p.key.as_str(), p.rtype.as_str()))
        .collect();
    // SAM-143/K6: curated renames resolve exact ties; every decision and
    // every still-open legacy tail lands in the report.
    let renames = load_opt_special_renames(special_key_renames)?;
    let found =
        discover_special_names(&pairs, wrapper_zip.as_deref(), vpk_dir.as_deref(), &renames)?;
    let special_resolutions = found.resolutions().to_vec();
    let mut kind_facts = Vec::new();
    for (ident, raw) in found.entries() {
        let f = kinds::infer_special_type_fact(raw, &pins, &game, &tables);
        let kind = kinds::member_for(&f.value)?.to_string();
        kind_facts.push(report::KindFact {
            ident: ident.clone(),
            raw: raw.clone(),
            kind,
            source: f.source.as_str().to_string(),
            detail: f.detail.clone(),
        });
    }
    let dom_text = match domain_ids {
        Some(p) => {
            std::fs::read_to_string(&p).map_err(|e| format!("cannot read domain ids {p}: {e}"))?
        }
        None => String::new(),
    };
    let ability_idents: HashSet<String> = report::parse_enum_idents(&dom_text, "AbilityId")
        .into_iter()
        .collect();
    let mut role_facts = Vec::new();
    let mut wrapper_roles: HashMap<String, [bool; 5]> = HashMap::new();
    let wrapper_present = wrapper_zip.is_some();
    if let Some(zip) = wrapper_zip.clone() {
        for w in abilities::wrapper_abilities(&zip)? {
            let expected = ident::sanitize_ident(&ident::to_pascal(&w.raw));
            let in_api = ability_idents.contains(&expected);
            wrapper_roles.insert(w.raw.clone(), w.roles);
            for (on, iface) in abilities::wrapper_role_facts(&w)
                .iter()
                .map(|f| f.value)
                .zip(abilities::WRAPPER_ROLE_IFACES)
            {
                if on {
                    role_facts.push(report::RoleFact {
                        ability: w.raw.clone(),
                        iface: iface.to_string(),
                        in_public_api: in_api,
                    });
                }
            }
        }
    }
    // K4 verdicts: fact-derived roles (pins + naming convention, no KV here;
    // Nuke is not fact-evaluated without VPK) versus the wrapper baseline.
    // Fail-closed: every pinned/applied modifier must name a BuffId.
    let sem = match modifier_states {
        Some(p) => load_modifier_states(&p)?,
        None => effects::ModifierSemanticsTable::new(),
    };
    let pins_k4 = match ability_modifiers {
        Some(p) => load_ability_pins(&p)?,
        None => effects::AbilityModifierPins::new(),
    };
    let buff_idents: HashSet<String> = report::parse_enum_idents(&dom_text, "BuffId")
        .into_iter()
        .collect();
    for m in sem.keys().chain(pins_k4.values().flatten()) {
        let stem = m.strip_prefix("modifier_").unwrap_or(m);
        let want = format!("Modifier_{}", ident::to_pascal(stem));
        if !buff_idents.contains(&want) {
            return Err(format!(
                "codegen-report: K4 table names unknown modifier {m}"
            ));
        }
    }
    let mut known_snake: Vec<String> = buff_idents
        .iter()
        .filter_map(|b| b.strip_prefix("Modifier_").map(|s| ident::to_snake(s)))
        .map(|s| format!("modifier_{s}"))
        .chain(sem.keys().cloned())
        .chain(pins_k4.values().flatten().cloned())
        .collect();
    known_snake.sort();
    known_snake.dedup();
    let known = effects::known_modifier_map(known_snake);
    let mut roster: Vec<String> = wrapper_roles.keys().cloned().collect();
    if let Some(p) = canonical_abilities.clone() {
        roster.extend(load_names(&p)?);
    }
    roster.sort();
    roster.dedup();
    let mut fact_roles = Vec::new();
    for raw in &roster {
        let before = wrapper_roles.get(raw).copied().unwrap_or([false; 5]);
        let links = effects::ability_modifier_links(raw, None, &pins_k4, &known);
        let inf = effects::roles_from_effects(raw, &links, &sem);
        let expected = ident::sanitize_ident(&ident::to_pascal(raw));
        let in_api = ability_idents.contains(&expected);
        for (i, role) in ["Disable", "Shield", "HealthRestore", "ManaRestore"]
            .iter()
            .enumerate()
        {
            let f = &inf.roles[i + 1];
            if f.source.is_trusted() && f.value != before[i + 1] {
                fact_roles.push(report::FactRole {
                    ability: raw.clone(),
                    role: role.to_string(),
                    before: before[i + 1],
                    after: f.value,
                    source: f.source.as_str().to_string(),
                    states: if *role == "Disable" {
                        inf.disables.join(",")
                    } else {
                        String::new()
                    },
                    in_public_api: in_api,
                });
            }
        }
    }
    // Nuke is KV-only: without VPK there is nothing to verdict; the zip
    // stays the fallback (removal needs a VPK-backed coverage proof).
    let mut data = report::ReportData {
        ir_hash: ir_hash.unwrap_or_else(|| "unknown".to_string()),
        dota_build: dota_build.unwrap_or_else(|| "unknown".to_string()),
        vpk_present: vpk_dir.is_some(),
        wrapper_present,
        abilities: canonical_abilities
            .map(|p| load_names(&p))
            .transpose()?
            .unwrap_or_default(),
        heroes: canonical_heroes
            .map(|p| load_names(&p))
            .transpose()?
            .unwrap_or_default(),
        items: canonical_items
            .map(|p| load_names(&p))
            .transpose()?
            .unwrap_or_default(),
        buffs: canonical_buffs
            .map(|p| load_names(&p))
            .transpose()?
            .unwrap_or_default(),
        talents: Vec::new(),
        kinds: kind_facts,
        roles: role_facts,
        fact_roles,
        upgrades: Vec::new(),
        extra: Vec::new(),
        unnamed: Vec::new(),
        collisions: Vec::new(),
        special_resolutions,
        prev_text: None,
    };
    for v in [
        &mut data.abilities,
        &mut data.heroes,
        &mut data.items,
        &mut data.buffs,
    ] {
        v.sort();
    }
    let specials = report::parse_enum_idents(&dom_text, "SpecialKey");
    data.collisions = report::collision_tails(&specials);
    data.talents = report::parse_enum_idents(&dom_text, "AbilityId")
        .into_iter()
        .filter(|i| {
            let l = i.to_lowercase();
            l.contains("specialbonus") || l.contains("talent")
        })
        .collect();
    data.talents.sort();
    data.unnamed = pairs
        .iter()
        .filter(|(n, _)| n.is_empty())
        .map(|(_, v)| format!("special:{v}"))
        .collect();
    // K5 upgrade facts (SAM-140): talent/scepter/shard/facet deltas and
    // Requires* gates, every fact sourced. Empty without a VPK oracle.
    for (ability, key, up) in upgrades::load_upgrades(vpk_dir.as_deref())? {
        let src = up.source().as_str().to_string();
        let mut push = |kind: &str, detail: String| {
            data.upgrades.push(report::UpgradeEntry {
                ability: ability.clone(),
                key: key.clone(),
                kind: kind.to_string(),
                detail,
                source: src.clone(),
            });
        };
        if let Some(name) = &up.talent_name {
            push("talent", format!("{name} ({})", up.talent_op));
        } else if let Some(link) = &up.linked_bonus {
            push("talent", format!("{link} (linked, no value run)"));
        }
        if !up.scepter.is_empty() {
            push("scepter", "delta run".to_string());
        }
        if !up.shard.is_empty() {
            push("shard", "delta run".to_string());
        }
        for f in &up.facets {
            push("facet", format!("{} ({})", f.name, f.op));
        }
        if up.requires_scepter {
            push("requires", "RequiresScepter".to_string());
        }
        if up.requires_shard {
            push("requires", "RequiresShard".to_string());
        }
    }
    data.prev_text = std::fs::read_to_string(out).ok();
    let text = report::render(&data);
    if let Some(parent) = PathBuf::from(out).parent() {
        if !parent.as_os_str().is_empty() {
            std::fs::create_dir_all(parent)
                .map_err(|e| format!("cannot create {}: {e}", parent.display()))?;
        }
    }
    std::fs::write(out, text.as_bytes()).map_err(|e| format!("cannot write {out}: {e}"))?;
    let (mut h, mut t) = (0, 0);
    for k in &data.kinds {
        if k.source == "heuristic" {
            h += 1;
        }
        if k.source == "thirdparty" {
            t += 1;
        }
    }
    println!(
        "codegen-report: entities={} kinds={} heuristic={} thirdparty={} -> {out}",
        data.abilities.len() + data.heroes.len() + data.items.len() + data.buffs.len(),
        data.kinds.len(),
        h,
        t + data.roles.len(),
    );
    Ok(())
}

fn run() -> Result<(), String> {
    let args = parse_args()?;
    if args.emit == "vpk-file" || args.emit == "vpk-kv" {
        return run_vpk(&args);
    }
    if args.emit == "codegen-report" {
        return emit_report(
            &args.out,
            args.ir_hash.clone(),
            args.dota_build.clone(),
            args.canonical.clone(),
            args.canonical_kinds.clone(),
            args.canonical_abilities.clone(),
            args.canonical_heroes.clone(),
            args.canonical_items.clone(),
            args.canonical_buffs.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.domain_ids.clone(),
            args.modifier_states.clone(),
            args.ability_modifiers.clone(),
            args.special_key_renames.clone(),
        );
    }
    // Unified banner for every header emitter below (SAM-132/K0).
    let banner = args.banner()?;
    if args.emit == "ir-layout" {
        return run_ir_layout(&args, &banner);
    }
    if args.emit == "special-keys" {
        let (text, count) = emit_special_keys(
            args.vpk_dir.clone(),
            args.canonical.clone(),
            args.wrapper_zip.clone(),
            args.prev_header.clone(),
            args.special_key_renames.clone(),
            &banner,
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "ability-ids" {
        let (text, count) = emit_ability_ids(
            args.canonical_abilities.clone(),
            args.ability_classes.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_abilities.clone(),
            args.loc.clone(),
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "hero-ids" {
        let (text, count) = emit_hero_ids(
            args.canonical_heroes.clone(),
            args.wrapper_zip.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_heroes.clone(),
            args.loc.clone(),
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "buff-ids" {
        let (text, count) = emit_buff_ids(
            args.canonical_buffs.clone(),
            args.wrapper_zip.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_buffs.clone(),
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "buffs" {
        let count = emit_buffs(
            &args.out,
            args.canonical_buffs.clone(),
            args.canonical_buff_facts.clone(),
            args.wrapper_zip.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_buffs.clone(),
            args.class_tables.clone(),
            args.modifier_states.clone(),
            &banner,
        )?;
        println!("wrote {} ({count} structs)", args.out);
        return Ok(());
    }
    if args.emit == "heroes" {
        let out_dir = args
            .out_dir
            .clone()
            .ok_or("--emit heroes needs --out-dir DIR")?;
        let (links, rich, thin) = emit_heroes(
            &out_dir,
            args.canonical.clone(),
            args.canonical_abilities.clone(),
            args.ability_classes.clone(),
            args.canonical_heroes.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_abilities.clone(),
            args.lua_behaviors.clone(),
            args.lua_hero_specs.clone(),
            args.canonical_kinds.clone(),
            args.class_tables.clone(),
            args.ability_stems.clone(),
            &banner,
        )?;
        println!("wrote {out_dir}/heroes + umbrella ({links} links, {rich} rich, {thin} thin)");
        return Ok(());
    }
    if args.emit == "schema" {
        let out_dir = args
            .out_dir
            .clone()
            .ok_or("--emit schema needs --out-dir DIR")?;
        let count = emit_schema(
            &out_dir,
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.schema_tables.clone(),
            args.class_tables.clone(),
            args.suggested_out.clone(),
            &banner,
        )?;
        println!("wrote {out_dir}/schema*.gen.hpp ({count} files)");
        return Ok(());
    }
    if args.emit == "orders" {
        let out_dir = args
            .out_dir
            .clone()
            .ok_or("--emit orders needs --out-dir DIR")?;
        let orders_json = args
            .orders
            .clone()
            .ok_or("--emit orders needs --orders JSON")?;
        let schema_enums = args
            .schema_enums
            .clone()
            .ok_or("--emit orders needs --schema-enums HPP")?;
        let text = std::fs::read_to_string(&orders_json)
            .map_err(|e| format!("cannot read orders {orders_json}: {e}"))?;
        let count = orders::render_orders(&banner, &out_dir, &text, &schema_enums)?;
        println!("wrote {out_dir}/orders*.gen.hpp ({count} orders)");
        return Ok(());
    }
    if args.emit == "convars" {
        let path = args
            .convars
            .clone()
            .ok_or("--emit convars needs --convars JSON")?;
        let text = std::fs::read_to_string(&path)
            .map_err(|e| format!("cannot read convars {path}: {e}"))?;
        let (out, count) = convars::render_convars(&banner, &text)?;
        return write_or_check(&args.out, &out, count, args.strict, args.check);
    }
    if args.emit == "concommands" {
        let path = args
            .concommands
            .clone()
            .ok_or("--emit concommands needs --concommands JSON")?;
        let text = std::fs::read_to_string(&path)
            .map_err(|e| format!("cannot read concommands {path}: {e}"))?;
        let (out, count) = concommands::render_concommands(&banner, &text)?;
        return write_or_check(&args.out, &out, count, args.strict, args.check);
    }
    if args.emit == "game-database" {
        let summary = emit_game_database(
            &args.out,
            args.canonical.clone(),
            args.canonical_abilities.clone(),
            args.ability_classes.clone(),
            args.canonical_heroes.clone(),
            args.canonical_items.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_abilities.clone(),
            args.lua_behaviors.clone(),
            args.lua_gamedb.clone(),
            args.game_tables.clone(),
            args.domain_ids.clone(),
            args.class_tables.clone(),
            &banner,
        )?;
        println!("wrote {} ({summary})", args.out);
        return Ok(());
    }
    if args.emit == "units" {
        let count = emit_units(
            &args.out,
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.class_tables.clone(),
            args.unit_tables.clone(),
            &banner,
        )?;
        println!("wrote {} ({count} unit classes)", args.out);
        return Ok(());
    }
    if args.emit == "engine-interfaces" {
        let text = emit_engine_interfaces(args.d2d_dir.clone(), &banner)?;
        write_or_check(&args.out, &text, text.len(), args.strict, args.check)?;
        return Ok(());
    }
    if args.emit == "protobuf" {
        let text = emit_protobuf(args.dump_dir.clone(), &banner)?;
        write_or_check(&args.out, &text, text.len(), args.strict, args.check)?;
        return Ok(());
    }
    if args.emit == "gc-messages" {
        let (text, count) = gcmsgs::emit_gc_messages(
            &banner,
            args.gc_messages.clone(),
            args.protobuf_fields.clone(),
            args.schema_enums.clone(),
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "ability-stems" {
        let stems = emit_ability_stems(
            args.canonical.clone(),
            args.canonical_abilities.clone(),
            args.ability_classes.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_abilities.clone(),
            args.lua_behaviors.clone(),
            args.canonical_kinds.clone(),
            args.class_tables.clone(),
            args.semantic_methods.clone(),
            args.special_key_renames.clone(),
            args.loc.clone(),
        )?;
        let mut keys: Vec<&String> = stems.keys().collect();
        keys.sort();
        let mut out = String::from("{");
        for (i, k) in keys.iter().enumerate() {
            if i > 0 {
                out.push(',');
            }
            out.push('"');
            out.push_str(k);
            out.push_str("\":\"");
            out.push_str(&stems[*k]);
            out.push('"');
        }
        out.push('}');
        write_text_file(&args.out, &out)?;
        println!("wrote {} ({} stems)", args.out, stems.len());
        return Ok(());
    }
    if args.emit == "unit-ids" {
        let (text, count) = emit_unit_ids(args.dump_dir.clone(), args.repo_root.clone())?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "engine-ids" {
        let (text, count) = emit_engine_ids(args.d2d_dir.clone(), args.prev_header.clone())?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "tail-ids" {
        let (text, count) = emit_tail_ids(
            args.vpk_dir.clone(),
            args.dump_dir.clone(),
            args.lua_facets.clone(),
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "special-kinds" {
        let (text, count) = emit_special_kinds(
            args.canonical.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.canonical_kinds.clone(),
            args.special_key_renames.clone(),
            &banner,
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "ability-specials" {
        let (text, count) = specials::emit_specials(args.vpk_dir.as_deref(), &banner)?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "natvis" {
        let ids_path = args
            .domain_ids
            .clone()
            .ok_or("--emit natvis needs --domain-ids HPP")?;
        let ids_text = std::fs::read_to_string(&ids_path)
            .map_err(|e| format!("cannot read domain ids {ids_path}: {e}"))?;
        let (text, count) = natvis::render_natvis(&ids_text)?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "schema-views" {
        let (text, count) = views::emit_schema_views(
            &banner,
            args.schema_views.clone(),
            args.class_tables.clone(),
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    if args.emit == "abilities" {
        let out_dir = args
            .out_dir
            .clone()
            .ok_or("--emit abilities needs --out-dir DIR")?;
        let count = emit_abilities(
            &out_dir,
            args.canonical.clone(),
            args.canonical_abilities.clone(),
            args.ability_classes.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_abilities.clone(),
            args.lua_behaviors.clone(),
            args.canonical_kinds.clone(),
            args.class_tables.clone(),
            args.modifier_states.clone(),
            args.ability_modifiers.clone(),
            args.semantic_methods.clone(),
            args.special_key_renames.clone(),
            args.loc.clone(),
            &banner,
        )?;
        println!("wrote {out_dir}/abilities.gen.hpp + shards ({count} classes)");
        return Ok(());
    }
    if args.emit == "items" {
        let out_dir = args
            .out_dir
            .clone()
            .ok_or("--emit items needs --out-dir DIR")?;
        let count = emit_items(
            &out_dir,
            args.canonical.clone(),
            args.canonical_items.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_items.clone(),
            args.lua_behaviors.clone(),
            args.canonical_kinds.clone(),
            args.class_tables.clone(),
            &banner,
        )?;
        println!("wrote {out_dir}/items.gen.hpp + shards ({count} extras)");
        return Ok(());
    }
    if args.emit == "item-ids" {
        let (text, count) = emit_item_ids(
            args.canonical_items.clone(),
            args.wrapper_zip.clone(),
            args.vpk_dir.clone(),
            args.dump_dir.clone(),
            args.repo_root.clone(),
            args.lua_items.clone(),
            args.loc.clone(),
        )?;
        return write_or_check(&args.out, &text, count, args.strict, args.check);
    }
    let ir_path = args
        .ir
        .as_deref()
        .ok_or("--emit scan-families|script-config needs --ir IR")?;
    let (text, count) = match args.emit.as_str() {
        "scan-families" => emit_scan_families(load_ir(ir_path)?, &banner)?,
        "script-config" => emit_script_config(ir_path, args.script, &banner)?,
        other => {
            return Err(format!(
                "unknown --emit '{other}' (want scan-families|script-config)"
            ))
        }
    };
    if args.strict {
        let problems = machine_dependent_lines(&text);
        if !problems.is_empty() {
            return Err(problems.join("\n"));
        }
    }
    if args.check {
        let current = std::fs::read_to_string(&args.out)
            .map(|s| s.replace("\r\n", "\n"))
            .unwrap_or_default();
        if current != text {
            return Err(format!(
                "CHECK-FAIL: {} differs; run without --check",
                args.out
            ));
        }
        println!("ok {} (byte-identical)", args.out);
        return Ok(());
    }
    if let Some(parent) = PathBuf::from(&args.out).parent() {
        if !parent.as_os_str().is_empty() {
            std::fs::create_dir_all(parent)
                .map_err(|e| format!("cannot create {}: {e}", parent.display()))?;
        }
    }
    std::fs::write(&args.out, text.as_bytes())
        .map_err(|e| format!("cannot write {}: {e}", args.out))?;
    println!(
        "wrote {} ({} bytes, {} entries)",
        args.out,
        text.len(),
        count
    );
    Ok(())
}

fn main() -> ExitCode {
    match run() {
        Ok(()) => ExitCode::SUCCESS,
        Err(e) => {
            eprintln!("ERROR: {e}");
            ExitCode::FAILURE
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    // Oracle: committed census row for C_DOTA_BaseNPC_Hero (dump-derived,
    // independent of this implementation).
    const HERO_HASH: u32 = 0x08E5954F;

    #[test]
    fn machine_dependent_lines_ignores_urls_flags_paths() {
        assert!(machine_dependent_lines(r#"xmlns="http://schemas.example/x""#).is_empty());
        assert_eq!(machine_dependent_lines(r"C:\Users\x").len(), 1);
        assert_eq!(machine_dependent_lines("D:/a/b").len(), 1);
    }

    #[test]
    fn fnv_matches_project_hash() {
        assert_eq!(fnv1a_32("C_DOTA_BaseNPC_Hero"), HERO_HASH);
        assert_eq!(hex8(HERO_HASH), "08E5954F");
    }

    #[test]
    fn entries_sort_by_class_and_hash() {
        let ir: RoutingIr = serde_json::from_str(
            r#"{"families": {
                "Rune": {"family": "rune", "class": "C_DOTA_Item_Rune"},
                "Hero": {"family": "hero", "class": "C_DOTA_BaseNPC_Hero"}
            }, "pins": {}}"#,
        )
        .unwrap();
        let (entries, pins) = build_entries(ir).unwrap();
        assert!(pins.is_empty());
        assert_eq!(entries.len(), 2);
        assert!(entries[0].class < entries[1].class);
        let hero = entries.iter().find(|e| e.var == "Hero").unwrap();
        assert_eq!(hero.hash_hex, "08E5954F");
    }

    // Fixed banner for render tests (production callers thread the real
    // `just gen` banner: `Args::banner()` from --ir-hash/--dota-build).
    const TEST_BANNER: &str = "// Сгенерировано: just gen (IR TEST, Dota build 0). Не править.";

    #[test]
    fn render_is_deterministic_with_trailing_newline() {
        let entries = vec![Entry {
            var: "Hero".to_string(),
            family: "hero".to_string(),
            class: "C_DOTA_BaseNPC_Hero".to_string(),
            hash_hex: hex8(HERO_HASH),
        }];
        let text = render(&entries, &[], TEST_BANNER).unwrap();
        assert!(text.ends_with('\n') && !text.ends_with("\n\n"));
        assert!(!text.contains('\r'));
        assert!(text.contains("kScanHero = 0x08E5954Fu;  // C_DOTA_BaseNPC_Hero"));
        assert!(text.contains("kScanFamilyCount = 1u"));
        assert!(text.contains("namespace dota::scan"));
    }

    #[test]
    fn duplicate_var_is_rejected() {
        let ir: RoutingIr = serde_json::from_str(
            r#"{"families": {"Hero": {"family": "hero", "class": "C_DOTA_BaseNPC_Hero"}},
                "pins": {"Hero": {"name": "x", "class": "C_DOTAGamerules"}}}"#,
        )
        .unwrap();
        assert!(build_entries(ir).is_err());
    }

    #[test]
    fn empty_fields_are_rejected() {
        let ir: RoutingIr = serde_json::from_str(
            r#"{"families": {"Hero": {"family": "", "class": "C_DOTA_BaseNPC_Hero"}},
                "pins": {}}"#,
        )
        .unwrap();
        assert!(build_entries(ir).is_err());
    }

    fn script_ir() -> ManifestsIr {
        serde_json::from_str(
            r#"{"easy": {
                "name": "easy", "page": "easy",
                "vars": {
                    "radius": {"kind": "slider", "path": "easy/radius",
                               "default": 900.0, "min": 100.0, "max": 1500.0},
                    "enabled": {"kind": "toggle", "path": "easy/enabled", "default": true},
                    "count": {"kind": "int", "path": "easy/count",
                              "default": 3, "min": 0, "max": 9},
                    "ult": {"kind": "key", "path": "easy/ult", "vk": 88, "mode": "hold"}
                }}}"#,
        )
        .unwrap()
    }

    #[test]
    fn script_config_renders_typed_members_sorted() {
        let (name, vars) = build_script_config(script_ir(), "easy").unwrap();
        assert_eq!(name, "EasyConfig");
        assert_eq!(vars.len(), 4);
        assert!(vars.windows(2).all(|w| w[0].member < w[1].member));
        let by_member = |m: &str| vars.iter().find(|v| v.member == m).unwrap().clone();
        let enabled = by_member("enabled");
        assert_eq!(
            (enabled.cxx_ty.as_str(), enabled.init.as_str()),
            ("dx::Toggle", "{\"easy/enabled\", true}")
        );
        let radius = by_member("radius");
        assert_eq!(
            (radius.cxx_ty.as_str(), radius.init.as_str()),
            ("dx::Slider", "{\"easy/radius\", 900.0f, 100.0f, 1500.0f}")
        );
        let count = by_member("count");
        assert_eq!(
            (count.cxx_ty.as_str(), count.init.as_str()),
            ("UI::Var<std::int32_t>", "{\"easy/count\", 3, 0, 9}")
        );
        let ult = by_member("ult");
        assert_eq!(
            (ult.cxx_ty.as_str(), ult.init.as_str()),
            ("dx::Key", "{\"easy/ult\", 0x58, UI::KeyMode::Hold}")
        );
        let text = render_script_config(TEST_BANNER, &name, &vars).unwrap();
        // Self-sufficiency: dx:: members need dota/dx.hpp, not only menu_and_callbacks.hpp.
        assert!(text.contains("#include <dota/dx.hpp>"));
        assert!(text.contains("struct EasyConfig {"));
        assert!(text.contains("namespace dota::script::config"));
        assert!(text.contains("dx::Toggle enabled_{\"easy/enabled\", true};"));
        assert!(text.contains("dx::Slider radius_{\"easy/radius\", 900.0f, 100.0f, 1500.0f};"));
        assert!(text.ends_with('\n') && !text.ends_with("\n\n"));
    }

    #[test]
    fn script_config_rejects_bad_input() {
        // unknown script
        assert!(build_script_config(script_ir(), "nope").is_err());
        // unknown kind
        let mut ir = script_ir();
        ir.get_mut("easy").unwrap().vars.insert(
            "bad".to_string(),
            ScriptVarRaw {
                kind: "mystery".to_string(),
                path: "easy/bad".to_string(),
                default: None,
                min: None,
                max: None,
                vk: None,
                mode: None,
            },
        );
        assert!(build_script_config(ir, "easy").is_err());
        // path outside the page
        let mut ir = script_ir();
        ir.get_mut("easy").unwrap().vars.insert(
            "stray".to_string(),
            ScriptVarRaw {
                kind: "toggle".to_string(),
                path: "other/stray".to_string(),
                default: Some(serde_json::Value::Bool(true)),
                min: None,
                max: None,
                vk: None,
                mode: None,
            },
        );
        assert!(build_script_config(ir, "easy").is_err());
        // default outside [min, max]
        let mut ir = script_ir();
        if let Some(v) = ir.get_mut("easy").unwrap().vars.get_mut("radius") {
            v.default = Some(serde_json::Value::from(99999.0));
        }
        assert!(build_script_config(ir, "easy").is_err());
        // bad member name
        let mut ir = script_ir();
        ir.get_mut("easy").unwrap().vars.insert(
            "has-dash".to_string(),
            ScriptVarRaw {
                kind: "toggle".to_string(),
                path: "easy/has-dash".to_string(),
                default: Some(serde_json::Value::Bool(true)),
                min: None,
                max: None,
                vk: None,
                mode: None,
            },
        );
        assert!(build_script_config(ir, "easy").is_err());
    }

    #[test]
    fn float_literals_always_carry_f_suffix() {
        assert_eq!(float_lit(900.0).unwrap(), "900.0f");
        assert_eq!(float_lit(0.6).unwrap(), "0.6f");
        assert_eq!(float_lit(-1.5).unwrap(), "-1.5f");
        assert!(float_lit(f64::INFINITY).is_err());
    }
}
