//! Dumper IR (`fenv-ir.json`, produced by `source2-dump/fenv-schema`) as a
//! first-class codegen input.
//!
//! The dumper is the single source of facts; this module only
//!   1. loads and validates the document (`format_version`, `mode == live`,
//!      non-empty schema, additive keys ignored),
//!   2. parses field types into a tree instead of keeping strings (D-03),
//!   3. verifies class layouts (D-02/D-03): every rule below is an `Error`
//!      (a misread dump must fail, never silently pass): fields inside the
//!      class, offsets monotonic in document order, no partial overlaps,
//!      bases inside and no larger than the class, field-size union within
//!      the class size, no duplicate classes or fields, no duplicate enums
//!      and unique enumerator names (duplicate VALUES are legal Source2
//!      aliases, e.g. `DOTATeam_t`, and are not flagged), observation rows
//!      well-formed (`resource_names` names/kinds, `field_ranges` naming a
//!      known field with samples),
//!   4. fingerprints `type + size` per field (E-07) so a silent change of a
//!      field type between builds becomes a compile-time failure,
//!   5. renders self-contained `schema_layout_<module>.gen.hpp` headers with
//!      doc comments and `OnChanged` facts (from `MNetworkChangeCallback`
//!      and the `netprops` rows).
//!
//! Output is byte-deterministic: sorted, LF, no timestamps. Retrying a field
//! reference that is not yet in the IR (schema not fully registered) is the
//! dumper's job (D-07, `meta.schema_hash` + two-pass check); this side only
//! refuses documents it cannot prove consistent.

#[allow(unused_imports)]
use crate::ident;
use serde::Deserialize;
use std::collections::{BTreeMap, BTreeSet, HashMap};
use std::fmt::Write as _;

pub const SUPPORTED_FORMAT_VERSION: i64 = 1;

// ---------------------------------------------------------------------------
// IR (lenient: every key optional, unknown keys ignored)
// ---------------------------------------------------------------------------

#[derive(Debug, Default, Deserialize)]
pub struct Meta {
    #[serde(default)]
    pub format_version: i64,
    #[serde(default)]
    pub mode: String,
    #[serde(default)]
    pub build_id: String,
    #[serde(default)]
    pub schema_hash: String,
}

#[derive(Debug, Default, Deserialize)]
pub struct BaseClass {
    #[serde(default)]
    pub name: String,
    #[serde(default)]
    pub offset: u32,
}

#[derive(Debug, Default, Deserialize)]
pub struct Class {
    #[serde(default)]
    pub module: String,
    #[serde(default)]
    pub name: String,
    #[serde(default)]
    pub parent: String,
    #[serde(default)]
    pub size: u32,
    #[serde(default)]
    pub bases: Vec<BaseClass>,
    #[serde(default)]
    pub metadata: Vec<String>,
}

#[derive(Debug, Default, Deserialize)]
pub struct Field {
    #[serde(default)]
    pub module: String,
    // The dumper writes `"class"` here (`WriteField` in `ir_json.cpp`);
    // the alias also accepts the `"class_name"` spelling used by older
    // fixtures so both shapes load.
    #[serde(default, alias = "class")]
    pub class_name: String,
    #[serde(default)]
    pub name: String,
    #[serde(default, rename = "type")]
    pub type_: String,
    #[serde(default)]
    pub offset: u32,
    #[serde(default)]
    pub size: u32,
    #[serde(default)]
    pub metadata: Vec<String>,
}

#[derive(Debug, Default, Deserialize)]
pub struct Netprop {
    #[serde(default)]
    pub module: String,
    #[serde(default)]
    pub table: String,
    #[serde(default)]
    pub name: String,
    #[serde(default)]
    pub change_callback: String,
    #[serde(default)]
    pub change_tag: u32,
}

#[derive(Debug, Default, Deserialize)]
pub struct EnumValue {
    #[serde(default)]
    pub name: String,
    #[serde(default)]
    pub value: i64,
}

#[derive(Debug, Default, Deserialize)]
pub struct GameEnum {
    #[serde(default)]
    pub module: String,
    #[serde(default)]
    pub name: String,
    #[serde(default)]
    pub values: Vec<EnumValue>,
}

#[derive(Debug, Default, Deserialize)]
pub struct ResourceName {
    #[serde(default)]
    pub module: String,
    #[serde(default)]
    pub kind: String,
    #[serde(default)]
    pub name: String,
}

#[derive(Debug, Default, Deserialize)]
pub struct FieldRange {
    #[serde(default)]
    pub module: String,
    // Wire spellings are `"class"`/`"field"` (`WriteFieldRange`); the
    // aliases keep the struct names readable and accept both shapes.
    #[serde(default, alias = "class")]
    pub class_name: String,
    #[serde(default, alias = "field")]
    pub field_name: String,
    // Wire spellings are `"min"`/`"max"`/`"typical"` (`WriteFieldRange`);
    // the aliases accept both shapes so values never silently default to "".
    #[serde(default, alias = "min")]
    pub min_value: String,
    #[serde(default, alias = "max")]
    pub max_value: String,
    #[serde(default, alias = "typical")]
    pub typical_value: String,
    #[serde(default)]
    pub samples: u32,
}

#[derive(Debug, Default, Deserialize)]
pub struct FenvIr {
    #[serde(default)]
    pub meta: Meta,
    #[serde(default)]
    pub classes: Vec<Class>,
    #[serde(default)]
    pub fields: Vec<Field>,
    #[serde(default)]
    pub enums: Vec<GameEnum>,
    #[serde(default)]
    pub netprops: Vec<Netprop>,
    #[serde(default)]
    pub resource_names: Vec<ResourceName>,
    #[serde(default)]
    pub field_ranges: Vec<FieldRange>,
}

/// Closed `resource_names` kind vocabulary (mirrors `ResourceNameIR` in
/// `source2-dump/fenv-schema/include/fenv/ir.hpp`).
pub const RESOURCE_KINDS: [&str; 9] = [
    "ability",
    "item",
    "modifier",
    "particle",
    "sound",
    "talent",
    "facet",
    "unit",
    "gameevent",
];

/// Parse + validate a dumper document. Fail-closed: a static probe, an
/// unknown format version or an empty schema never reaches the emitters.
pub fn load(text: &str) -> Result<FenvIr, String> {
    let ir: FenvIr =
        serde_json::from_str(text).map_err(|e| format!("cannot parse fenv IR: {e}"))?;
    if ir.meta.format_version != SUPPORTED_FORMAT_VERSION {
        return Err(format!(
            "fenv IR format_version {} is not supported (expected {SUPPORTED_FORMAT_VERSION})",
            ir.meta.format_version
        ));
    }
    if ir.meta.mode != "live" {
        return Err(format!(
            "fenv IR mode is {:?}; codegen needs a live dump (static probe has no schema)",
            ir.meta.mode
        ));
    }
    if ir.classes.is_empty() {
        return Err("fenv IR has no schema classes (menu-state or failed dump)".to_string());
    }
    Ok(ir)
}

// ---------------------------------------------------------------------------
// Field type tree (D-03)
// ---------------------------------------------------------------------------

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum TypeTree {
    /// Scalar or class name, possibly qualified (`uint32`, `Vector`, `A::B`).
    Named(String),
    Pointer(Box<TypeTree>),
    Reference(Box<TypeTree>),
    /// `T[N]`
    Array(Box<TypeTree>, u32),
    /// `Name<A, B>`; arguments may be types or integer constants.
    Template(String, Vec<TypeTree>),
}

impl TypeTree {
    /// Canonical spelling: no spaces around punctuation, single spaces between
    /// words. Parsing the canonical form gives the same tree (round-trip).
    pub fn canonical(&self) -> String {
        match self {
            TypeTree::Named(n) => n.clone(),
            TypeTree::Pointer(t) => format!("{}*", t.canonical()),
            TypeTree::Reference(t) => format!("{}&", t.canonical()),
            TypeTree::Array(t, n) => format!("{}[{n}]", t.canonical()),
            TypeTree::Template(n, args) => {
                let a: Vec<String> = args.iter().map(|t| t.canonical()).collect();
                format!("{n}<{}>", a.join(","))
            }
        }
    }

    pub fn is_pointer(&self) -> bool {
        matches!(self, TypeTree::Pointer(_))
    }

    pub fn is_array(&self) -> bool {
        matches!(self, TypeTree::Array(..))
    }

    /// Outermost template name (`CUtlVector`, `CHandle`), if any.
    pub fn template_name(&self) -> Option<&str> {
        match self {
            TypeTree::Template(n, _) => Some(n),
            _ => None,
        }
    }

    /// Nesting depth of template/pointer/array wrappers (`float` = 0).
    pub fn depth(&self) -> usize {
        match self {
            TypeTree::Named(_) => 0,
            TypeTree::Pointer(t) | TypeTree::Reference(t) | TypeTree::Array(t, _) => 1 + t.depth(),
            TypeTree::Template(_, a) => 1 + a.iter().map(|t| t.depth()).max().unwrap_or(0),
        }
    }
}

struct TypeParser<'a> {
    b: &'a [u8],
    i: usize,
}

impl<'a> TypeParser<'a> {
    fn ws(&mut self) {
        while self.i < self.b.len() && self.b[self.i].is_ascii_whitespace() {
            self.i += 1;
        }
    }

    fn peek(&self) -> Option<u8> {
        self.b.get(self.i).copied()
    }

    /// Words joined by single spaces (`unsigned int`), `::` kept inside.
    fn name(&mut self) -> Result<String, String> {
        let mut words: Vec<String> = Vec::new();
        loop {
            self.ws();
            let start = self.i;
            while let Some(c) = self.peek() {
                if c.is_ascii_alphanumeric() || c == b'_' {
                    self.i += 1;
                } else if c == b':' && self.b.get(self.i + 1) == Some(&b':') {
                    self.i += 2;
                } else {
                    break;
                }
            }
            if self.i == start {
                break;
            }
            words.push(String::from_utf8_lossy(&self.b[start..self.i]).into_owned());
            // a following template/pointer/array ends the word list
            self.ws();
            match self.peek() {
                Some(c) if c.is_ascii_alphabetic() || c == b'_' => continue,
                _ => break,
            }
        }
        if words.is_empty() {
            return Err(format!("expected a type name at byte {}", self.i));
        }
        Ok(words.join(" "))
    }

    fn ty(&mut self) -> Result<TypeTree, String> {
        let name = self.name()?;
        self.ws();
        let mut t = if self.peek() == Some(b'<') {
            self.i += 1;
            let mut args = Vec::new();
            loop {
                self.ws();
                args.push(self.ty()?);
                self.ws();
                match self.peek() {
                    Some(b',') => self.i += 1,
                    Some(b'>') => {
                        self.i += 1;
                        break;
                    }
                    _ => return Err(format!("unterminated template at byte {}", self.i)),
                }
            }
            TypeTree::Template(name, args)
        } else {
            TypeTree::Named(name)
        };
        loop {
            self.ws();
            match self.peek() {
                Some(b'*') => {
                    self.i += 1;
                    t = TypeTree::Pointer(Box::new(t));
                }
                Some(b'&') => {
                    self.i += 1;
                    t = TypeTree::Reference(Box::new(t));
                }
                Some(b'[') => {
                    self.i += 1;
                    self.ws();
                    let s = self.i;
                    while self.peek().is_some_and(|c| c.is_ascii_digit()) {
                        self.i += 1;
                    }
                    let n: u32 = std::str::from_utf8(&self.b[s..self.i])
                        .ok()
                        .and_then(|v| v.parse().ok())
                        .ok_or_else(|| format!("array bound is not a number at byte {s}"))?;
                    self.ws();
                    if self.peek() != Some(b']') {
                        return Err(format!("missing ] at byte {}", self.i));
                    }
                    self.i += 1;
                    t = TypeTree::Array(Box::new(t), n);
                }
                _ => break,
            }
        }
        Ok(t)
    }
}

/// Template arguments may also be integer constants (`CUtlVectorFixed<T, 4>`).
fn parse_type_inner(s: &str) -> Result<TypeTree, String> {
    let mut p = TypeParser {
        b: s.as_bytes(),
        i: 0,
    };
    let t = p.ty()?;
    p.ws();
    if p.i != p.b.len() {
        return Err(format!("trailing input at byte {}", p.i));
    }
    Ok(t)
}

pub fn parse_type(s: &str) -> Result<TypeTree, String> {
    if s.trim().is_empty() {
        return Err("empty type".to_string());
    }
    parse_type_inner(s)
}

// ---------------------------------------------------------------------------
// Hashing / fingerprint (E-07)
// ---------------------------------------------------------------------------

pub fn fnv1a_32(s: &str) -> u32 {
    let mut h: u32 = 2166136261;
    for b in s.bytes() {
        h ^= b as u32;
        h = h.wrapping_mul(16777619);
    }
    h
}

/// Fingerprint of a field's type: FNV-1a 32 over `<canonical type>#<size>`.
/// An unparsable type falls back to the whitespace-stripped raw spelling, so
/// the fingerprint is always defined and still changes when the type does.
pub fn type_fingerprint(type_: &str, size: u32) -> u32 {
    let canon = match parse_type(type_) {
        Ok(t) => t.canonical(),
        Err(_) => type_.split_whitespace().collect::<Vec<_>>().join(""),
    };
    fnv1a_32(&format!("{canon}#{size}"))
}

// ---------------------------------------------------------------------------
// Layout verification (D-02)
// ---------------------------------------------------------------------------

#[derive(Debug, PartialEq, Eq)]
pub enum Severity {
    Error,
    Warn,
}

#[derive(Debug)]
pub struct Diag {
    pub severity: Severity,
    pub text: String,
}

fn diag(out: &mut Vec<Diag>, severity: Severity, text: String) {
    out.push(Diag { severity, text });
}

/// Checks that need no game: everything is derived from the IR itself.
/// Every rule below reports `Error`: a dump that misreads engine memory must
/// fail the run (`--emit ir-layout --strict`), never slide through as a
/// warning. The only warnings are unparsable type spellings (D-03 keeps a
/// whitespace-stripped fallback fingerprint for those).
pub fn verify_layout(ir: &FenvIr) -> Vec<Diag> {
    let mut out = Vec::new();
    let mut seen: BTreeSet<(&str, &str)> = BTreeSet::new();
    let mut by_class: HashMap<(&str, &str), Vec<&Field>> = HashMap::new();
    // Plan v3 §D-03: offsets are monotonic in walker declaration order.
    // Canonical files arrive sorted, so they always pass; an unsorted row
    // means an unsorted producer (or a hand edit), and the dump is rejected
    // before the geometric checks below sort a copy. Equal neighbours are
    // union/alias rows and stay legal.
    let mut last_offset: HashMap<(&str, &str), u32> = HashMap::new();
    let mut monotonic_reported: BTreeSet<(&str, &str)> = BTreeSet::new();
    // Field identity index for the observation-row checks below. It is built
    // up front because the class loop consumes `by_class` via `remove`.
    let mut field_set: BTreeSet<(&str, &str, &str)> = BTreeSet::new();
    for f in &ir.fields {
        let key = (f.module.as_str(), f.class_name.as_str());
        by_class.entry(key).or_default().push(f);
        field_set.insert((f.module.as_str(), f.class_name.as_str(), f.name.as_str()));
        if let Some(&prev) = last_offset.get(&key) {
            if f.offset < prev && monotonic_reported.insert(key) {
                diag(
                    &mut out,
                    Severity::Error,
                    format!(
                        "{}::{}: field {} at +{:#X} breaks monotonic order (previous +{:#X})",
                        f.module, f.class_name, f.name, f.offset, prev
                    ),
                );
            }
        }
        last_offset.insert(key, f.offset);
    }
    let known: BTreeSet<(&str, &str)> = ir
        .classes
        .iter()
        .map(|c| (c.module.as_str(), c.name.as_str()))
        .collect();
    let sizes: HashMap<(&str, &str), u32> = ir
        .classes
        .iter()
        .map(|c| ((c.module.as_str(), c.name.as_str()), c.size))
        .collect();
    for c in &ir.classes {
        if !seen.insert((c.module.as_str(), c.name.as_str())) {
            diag(
                &mut out,
                Severity::Error,
                format!("duplicate class {}::{}", c.module, c.name),
            );
            continue;
        }
        for b in &c.bases {
            if c.size != 0 && b.offset >= c.size {
                diag(
                    &mut out,
                    Severity::Error,
                    format!(
                        "{}::{}: base {} at +{:#X} is outside size {:#X}",
                        c.module, c.name, b.name, b.offset, c.size
                    ),
                );
            }
            // A base subobject cannot be larger than the class that embeds it.
            // Same-module first: within one module the (module, name) key is
            // the class itself (a same-module homonym would already be a
            // duplicate-class error above). Otherwise compare only when the
            // base name is unique across every module; an ambiguous or
            // absent cross-module base is skipped (its offset is still
            // checked), because guessing across scopes is worse than
            // skipping the rule for it.
            let same_module = sizes.get(&(c.module.as_str(), b.name.as_str()));
            let cross_unique: Option<(&str, u32)> = if same_module.is_none() {
                let mut found = sizes.iter().filter_map(|(k, v)| {
                    if k.1 == b.name.as_str() {
                        Some((k.0, *v))
                    } else {
                        None
                    }
                });
                match (found.next(), found.next()) {
                    (Some(one), None) => Some(one),
                    _ => None,
                }
            } else {
                None
            };
            if let Some((base_module, base_size)) = same_module
                .map(|&s| (c.module.as_str(), s))
                .or(cross_unique)
            {
                if c.size != 0 && base_size != 0 && base_size > c.size {
                    diag(
                        &mut out,
                        Severity::Error,
                        format!(
                            "{}::{}: base {} (defined in {}) size {:#X} is larger than derived size {:#X}",
                            c.module, c.name, b.name, base_module, base_size, c.size
                        ),
                    );
                }
            }
        }
        let mut fields: Vec<&Field> = by_class
            .remove(&(c.module.as_str(), c.name.as_str()))
            .unwrap_or_default();
        fields.sort_by(|a, b| (a.offset, &a.name).cmp(&(b.offset, &b.name)));
        let mut names: BTreeSet<&str> = BTreeSet::new();
        // Union-aware size union: same-offset fields are one storage slot
        // (union/alias rows exist in real dumps), so only the widest member of
        // each offset group counts towards the class size.
        let mut widest_at: BTreeMap<u32, u32> = BTreeMap::new();
        let mut prev_end: u32 = 0;
        let mut prev: Option<&Field> = None;
        for f in &fields {
            if !names.insert(&f.name) {
                diag(
                    &mut out,
                    Severity::Error,
                    format!("{}::{}: duplicate field {}", c.module, c.name, f.name),
                );
            }
            if f.size > 0 && c.size != 0 && f.offset.saturating_add(f.size) > c.size {
                diag(
                    &mut out,
                    Severity::Error,
                    format!(
                        "{}::{}.{}: +{:#X}..+{:#X} runs past class size {:#X}",
                        c.module,
                        c.name,
                        f.name,
                        f.offset,
                        f.offset + f.size,
                        c.size
                    ),
                );
            }
            widest_at
                .entry(f.offset)
                .and_modify(|w| *w = (*w).max(f.size))
                .or_insert(f.size);
            // Same offset = union/alias (metadata-only duplicates exist), allowed.
            // A field starting inside the previous field's range at another
            // offset is a partial overlap: the walker misread the layout, so
            // the dump is rejected instead of generating overlapping accessors.
            if let Some(p) = prev {
                if f.offset != p.offset && f.offset < prev_end {
                    diag(
                        &mut out,
                        Severity::Error,
                        format!(
                            "{}::{}: {} at +{:#X} overlaps {} (+{:#X}..+{:#X})",
                            c.module, c.name, f.name, f.offset, p.name, p.offset, prev_end
                        ),
                    );
                }
            }
            if f.offset.saturating_add(f.size) >= prev_end {
                prev_end = f.offset.saturating_add(f.size);
                prev = Some(f);
            }
            if let Err(e) = parse_type(&f.type_) {
                diag(
                    &mut out,
                    Severity::Warn,
                    format!(
                        "{}::{}.{}: type {:?}: {e}",
                        c.module, c.name, f.name, f.type_
                    ),
                );
            }
        }
        // Backstop: for in-bounds, non-overlapping rows the union cannot
        // exceed the class size, so this fires only together with the
        // boundary or overlap rule above. It stays because a single
        // aggregate number is the cheapest cross-check to eyeball in a log.
        let union_size: u64 = widest_at.values().map(|&s| s as u64).sum();
        if c.size != 0 && union_size > c.size as u64 {
            diag(
                &mut out,
                Severity::Error,
                format!(
                    "{}::{}: field sizes total {} exceed class size {:#X}",
                    c.module, c.name, union_size, c.size
                ),
            );
        }
    }
    // Enumerator rows come straight from engine memory: a repeated enum or a
    // repeated enumerator NAME means the stride walk drifted, so the dump is
    // rejected. Repeated VALUES are legal Source2 aliases, not drift: real
    // schema enums carry them on purpose (`DOTATeam_t::DOTA_TEAM_FIRST ==
    // DOTA_TEAM_GOODGUYS`, `DamageTypes_t::DMG_LASTGENERICFLAG == DMG_ACID`,
    // `Disposition_t::D_ER == D_ERROR`), and flagging them would keep every
    // live `--strict` run red. Only the names are checked.
    let mut seen_enums: BTreeSet<(&str, &str)> = BTreeSet::new();
    for e in &ir.enums {
        if !seen_enums.insert((e.module.as_str(), e.name.as_str())) {
            diag(
                &mut out,
                Severity::Error,
                format!("duplicate enum {}::{}", e.module, e.name),
            );
            continue;
        }
        let mut names: BTreeSet<&str> = BTreeSet::new();
        for v in &e.values {
            if !names.insert(v.name.as_str()) {
                diag(
                    &mut out,
                    Severity::Error,
                    format!("{}::{}: duplicate enumerator {}", e.module, e.name, v.name),
                );
            }
        }
    }
    // Observation rows are not schema facts, but a row that cannot be tied
    // back to the dump that carries it is a collector bug: a nameless row,
    // an off-vocabulary kind, or a range that names no known field (or
    // claims zero samples) fails the run like any other misread.
    for r in &ir.resource_names {
        if r.name.is_empty() {
            diag(
                &mut out,
                Severity::Error,
                format!("resource name with empty name (kind {:?})", r.kind),
            );
        } else if !RESOURCE_KINDS.contains(&r.kind.as_str()) {
            diag(
                &mut out,
                Severity::Error,
                format!(
                    "resource {:?} has unknown kind {:?} (expected one of {})",
                    r.name,
                    r.kind,
                    RESOURCE_KINDS.join("|")
                ),
            );
        }
    }
    for r in &ir.field_ranges {
        if r.module.is_empty() || r.class_name.is_empty() || r.field_name.is_empty() {
            diag(
                &mut out,
                Severity::Error,
                format!(
                    "field range with empty module/class/field: {:?}/{:?}/{:?}",
                    r.module, r.class_name, r.field_name
                ),
            );
            continue;
        }
        if !field_set.contains(&(
            r.module.as_str(),
            r.class_name.as_str(),
            r.field_name.as_str(),
        )) {
            diag(
                &mut out,
                Severity::Error,
                format!(
                    "field range for unknown field {}::{}::{}",
                    r.module, r.class_name, r.field_name
                ),
            );
        }
        if r.samples == 0 {
            diag(
                &mut out,
                Severity::Error,
                format!(
                    "field range {}::{}::{} recorded no samples",
                    r.module, r.class_name, r.field_name
                ),
            );
        }
    }
    let mut orphan: BTreeSet<(&str, &str)> = BTreeSet::new();
    for (k, _) in by_class {
        if !known.contains(&k) {
            orphan.insert(k);
        }
    }
    for (m, n) in orphan {
        diag(
            &mut out,
            Severity::Error,
            format!("fields for unknown class {m}::{n}"),
        );
    }
    out.sort_by(|a, b| a.text.cmp(&b.text));
    out
}

// ---------------------------------------------------------------------------
// Rendering
// ---------------------------------------------------------------------------

const FLAG_POINTER: u32 = 1;
const FLAG_ARRAY: u32 = 2;
const FLAG_TEMPLATE: u32 = 4;
const FLAG_NETWORKED: u32 = 8;
const FLAG_ON_CHANGED: u32 = 16;

pub struct Rendered {
    /// (file name, content), sorted by name.
    pub files: Vec<(String, String)>,
    pub diags: Vec<Diag>,
    pub classes: usize,
    pub fields: usize,
}

fn module_stem(module: &str) -> String {
    let m = module.strip_suffix(".dll").unwrap_or(module);
    ident::sanitize_ident(m)
}

fn doc_escape(s: &str) -> String {
    s.replace("*/", "* /").replace('\n', " ")
}

fn common_header(banner: &str) -> String {
    let mut s = String::new();
    let _ = writeln!(s, "#pragma once\n\n{banner}\n");
    s.push_str(
        "#include <cstdint>\n\nnamespace dota::gen::layout {\n\n\
/// Field type bit flags (derived from the parsed type tree and engine metadata).\n\
inline constexpr std::uint32_t kFieldPointer = 1u;    ///< outermost type is a pointer\n\
inline constexpr std::uint32_t kFieldArray = 2u;      ///< fixed-size array `T[N]`\n\
inline constexpr std::uint32_t kFieldTemplate = 4u;   ///< template instance, e.g. `CUtlVector<T>`\n\
inline constexpr std::uint32_t kFieldNetworked = 8u;  ///< carries `MNetworkEnable`\n\
inline constexpr std::uint32_t kFieldOnChanged = 16u; ///< has a network change callback\n\n\
/// Dumper facts about one class: FNV-1a name hash, parent hash (0 = root), byte size.\n\
struct ClassInfo {\n  std::uint32_t name_hash;\n  std::uint32_t parent_hash;\n  std::uint32_t size;\n  std::uint32_t field_count;\n};\n\n\
/// Dumper facts about one field. `type_fingerprint` is FNV-1a 32 of\n\
/// `<canonical type>#<size>`: compare it with the value a hand-written wrapper\n\
/// was built against to detect a silent type change between builds.\n\
struct FieldInfo {\n  std::uint32_t name_hash;\n  std::uint32_t offset;\n  std::uint32_t size;\n  std::uint32_t type_fingerprint;\n  std::uint32_t flags;\n  std::uint32_t on_changed_hash; ///< FNV-1a of the change-callback name, 0 if none\n};\n\n\
} // namespace dota::gen::layout\n",
    );
    s
}

pub fn render(banner: &str, ir: &FenvIr) -> Rendered {
    let mut diags = verify_layout(ir);

    // change callbacks from the flattened serializer rows: (table, field) -> (name, tag)
    let mut callbacks: HashMap<(&str, &str), (&str, u32)> = HashMap::new();
    for n in &ir.netprops {
        if !n.change_callback.is_empty() {
            callbacks
                .entry((n.table.as_str(), n.name.as_str()))
                .or_insert((n.change_callback.as_str(), n.change_tag));
        }
    }
    let mut fields_by: HashMap<(&str, &str), Vec<&Field>> = HashMap::new();
    for f in &ir.fields {
        fields_by
            .entry((f.module.as_str(), f.class_name.as_str()))
            .or_default()
            .push(f);
    }
    let mut classes_by_module: BTreeMap<&str, Vec<&Class>> = BTreeMap::new();
    for c in &ir.classes {
        classes_by_module.entry(&c.module).or_default().push(c);
    }

    let mut files: Vec<(String, String)> = vec![(
        "schema_layout_common.gen.hpp".to_string(),
        common_header(banner),
    )];
    let mut n_classes = 0usize;
    let mut n_fields = 0usize;
    let mut stems: BTreeMap<String, &str> = BTreeMap::new();

    for (module, mut classes) in classes_by_module {
        classes.sort_by(|a, b| a.name.cmp(&b.name));
        let stem = module_stem(module);
        if let Some(prev) = stems.insert(stem.clone(), module) {
            diag(
                &mut diags,
                Severity::Error,
                format!("modules {prev} and {module} map to one file stem {stem}"),
            );
        }
        let mut s = String::new();
        let _ = writeln!(s, "#pragma once\n\n{banner}\n");
        let _ = writeln!(s, "#include \"schema_layout_common.gen.hpp\"\n");
        let _ = writeln!(
            s,
            "/// Layout facts for module `{}` (dumper IR, schema hash {}).",
            doc_escape(module),
            if ir.meta.schema_hash.is_empty() {
                "n/a"
            } else {
                &ir.meta.schema_hash
            }
        );
        let _ = writeln!(s, "namespace dota::gen::layout::{stem} {{\n");
        let mut used: BTreeSet<String> = BTreeSet::new();
        for c in classes {
            if c.name.contains('<') || c.name.is_empty() {
                diag(
                    &mut diags,
                    Severity::Warn,
                    format!("{}::{}: template/empty class name skipped", module, c.name),
                );
                continue;
            }
            let cid = ident::sanitize_ident(&c.name.replace("::", "_"));
            if !used.insert(cid.clone()) {
                diag(
                    &mut diags,
                    Severity::Error,
                    format!("{module}: class identifier {cid} collides"),
                );
                continue;
            }
            let mut fields: Vec<&Field> = fields_by
                .remove(&(module, c.name.as_str()))
                .unwrap_or_default();
            fields.sort_by(|a, b| (a.offset, &a.name).cmp(&(b.offset, &b.name)));
            n_classes += 1;
            let parent_hash = if c.parent.is_empty() {
                0
            } else {
                fnv1a_32(&c.parent)
            };
            let _ = write!(s, "/// `{}`", doc_escape(&c.name));
            if !c.parent.is_empty() {
                let _ = write!(s, " : `{}`", doc_escape(&c.parent));
            }
            let _ = writeln!(s, " - {:#X} bytes, {} fields.", c.size, fields.len());
            if !c.metadata.is_empty() {
                let _ = writeln!(
                    s,
                    "/// Engine metadata: {}.",
                    doc_escape(&c.metadata.join(", "))
                );
            }
            for b in &c.bases {
                let _ = writeln!(s, "/// Base `{}` at +{:#X}.", doc_escape(&b.name), b.offset);
            }
            let _ = writeln!(s, "namespace {cid} {{");
            let _ = writeln!(
                s,
                "inline constexpr ClassInfo kClass{{{:#010X}u, {:#010X}u, {:#X}u, {}u}};",
                fnv1a_32(&c.name),
                parent_hash,
                c.size,
                fields.len()
            );
            let mut fused: BTreeSet<String> = BTreeSet::new();
            fused.insert("kClass".to_string());
            for f in fields {
                n_fields += 1;
                let mut fid = ident::sanitize_ident(&f.name);
                if fid.is_empty() || !fused.insert(fid.clone()) {
                    fid = format!(
                        "{}_{:08X}",
                        fid,
                        fnv1a_32(&format!("{}@{}", f.name, f.offset))
                    );
                    fused.insert(fid.clone());
                }
                let tree = parse_type(&f.type_).ok();
                let mut flags = 0u32;
                if let Some(t) = &tree {
                    if t.is_pointer() {
                        flags |= FLAG_POINTER;
                    }
                    if t.is_array() {
                        flags |= FLAG_ARRAY;
                    }
                    if t.template_name().is_some() {
                        flags |= FLAG_TEMPLATE;
                    }
                }
                if f.metadata.iter().any(|m| m == "MNetworkEnable") {
                    flags |= FLAG_NETWORKED;
                }
                let mut cb: Option<(&str, u32)> =
                    callbacks.get(&(c.name.as_str(), f.name.as_str())).copied();
                if cb.is_none() {
                    // metadata carries only the marker name; the callback name is
                    // unknown without a netprop row, so keep the marker as a fact.
                    if f.metadata.iter().any(|m| m == "MNetworkChangeCallback") {
                        flags |= FLAG_ON_CHANGED;
                    }
                } else {
                    flags |= FLAG_ON_CHANGED;
                }
                let canon = tree
                    .as_ref()
                    .map(|t| t.canonical())
                    .unwrap_or_else(|| f.type_.clone());
                let fp = type_fingerprint(&f.type_, f.size);
                let _ = writeln!(
                    s,
                    "/// `{}` @ +{:#X}, {} bytes. Type fingerprint {:#010X}.",
                    doc_escape(&canon),
                    f.offset,
                    f.size,
                    fp
                );
                if !f.metadata.is_empty() {
                    let _ = writeln!(
                        s,
                        "/// Engine metadata: {}.",
                        doc_escape(&f.metadata.join(", "))
                    );
                }
                if let Some((name, tag)) = cb {
                    let _ = writeln!(
                        s,
                        "/// OnChanged: network change callback `{}` (tag {tag}).",
                        doc_escape(name)
                    );
                }
                let on_changed = cb.take().map(|(n, _)| fnv1a_32(n)).unwrap_or(0);
                let _ = writeln!(
                    s,
                    "inline constexpr FieldInfo {fid}{{{:#010X}u, {:#X}u, {}u, {:#010X}u, {}u, {:#010X}u}};",
                    fnv1a_32(&f.name),
                    f.offset,
                    f.size,
                    fp,
                    flags,
                    on_changed
                );
                if f.size > 0 && c.size != 0 {
                    let _ = writeln!(
                        s,
                        "static_assert({fid}.offset + {fid}.size <= kClass.size);"
                    );
                }
            }
            let _ = writeln!(s, "}} // namespace {cid}\n");
        }
        let _ = writeln!(s, "}} // namespace dota::gen::layout::{stem}");
        files.push((format!("schema_layout_{stem}.gen.hpp"), s));
    }
    files.sort_by(|a, b| a.0.cmp(&b.0));
    Rendered {
        files,
        diags,
        classes: n_classes,
        fields: n_fields,
    }
}

// ---------------------------------------------------------------------------
// Tests
// ---------------------------------------------------------------------------

#[cfg(test)]
mod tests {
    use super::*;

    const DOC: &str = r#"{
      "meta": {"format_version": 1, "mode": "live", "schema_hash": "00ff", "future_key": 7},
      "classes": [
        {"module":"client.dll","name":"C_Base","parent":"","size":64,"metadata":["MNetworkVarNames"]},
        {"module":"client.dll","name":"C_Hero","parent":"C_Base","size":128,"bases":[{"name":"C_Base","offset":0}]}
      ],
      "fields": [
        {"module":"client.dll","class_name":"C_Base","name":"m_iHealth","type":"int32","offset":8,"size":4,"metadata":["MNetworkEnable","MNetworkChangeCallback"]},
        {"module":"client.dll","class_name":"C_Base","name":"m_hOwner","type":"CHandle< C_Base >","offset":16,"size":4},
        {"module":"client.dll","class_name":"C_Hero","name":"m_vec","type":"CUtlVector< CHandle< C_Base > >","offset":64,"size":24},
        {"module":"client.dll","class_name":"C_Hero","name":"m_pNode","type":"CGameSceneNode*","offset":96,"size":8},
        {"module":"client.dll","class_name":"C_Hero","name":"m_arr","type":"float32[3]","offset":104,"size":12}
      ],
      "netprops": [
        {"module":"client.dll","table":"C_Base","name":"m_iHealth","change_callback":"OnHealthChanged","change_tag":3}
      ]
    }"#;

    #[test]
    fn rejects_static_and_foreign_versions() {
        assert!(
            load(r#"{"meta":{"format_version":1,"mode":"static"},"classes":[{"name":"A"}]}"#)
                .is_err()
        );
        assert!(
            load(r#"{"meta":{"format_version":2,"mode":"live"},"classes":[{"name":"A"}]}"#)
                .is_err()
        );
        assert!(load(r#"{"meta":{"format_version":1,"mode":"live"}}"#).is_err());
        assert!(load(DOC).is_ok());
    }

    #[test]
    fn type_tree_round_trips() {
        for (src, canon) in [
            (
                "CUtlVector< CHandle< C_Base > >",
                "CUtlVector<CHandle<C_Base>>",
            ),
            ("float32[3]", "float32[3]"),
            ("CGameSceneNode *", "CGameSceneNode*"),
            ("unsigned int", "unsigned int"),
            ("A::B<C*, D[2]>", "A::B<C*,D[2]>"),
        ] {
            let t = parse_type(src).unwrap();
            assert_eq!(t.canonical(), canon, "{src}");
            assert_eq!(parse_type(&t.canonical()).unwrap(), t, "{src}");
        }
        assert!(parse_type("CUtlVector<").is_err());
        assert!(parse_type("").is_err());
        let t = parse_type("CUtlVector<CHandle<C_Base>>").unwrap();
        assert_eq!(t.template_name(), Some("CUtlVector"));
        assert_eq!(t.depth(), 2);
    }

    #[test]
    fn fingerprint_tracks_type_and_size_not_spacing() {
        let a = type_fingerprint("CHandle< C_Base >", 4);
        assert_eq!(a, type_fingerprint("CHandle<C_Base>", 4));
        assert_ne!(a, type_fingerprint("CHandle<C_Hero>", 4));
        assert_ne!(a, type_fingerprint("CHandle<C_Base>", 8));
    }

    #[test]
    fn layout_checks_catch_overrun_duplicates_and_orphans() {
        let ir = load(DOC).unwrap();
        assert!(verify_layout(&ir)
            .iter()
            .all(|d| d.severity != Severity::Error));
        let bad = load(
            r#"{"meta":{"format_version":1,"mode":"live"},
            "classes":[{"module":"m","name":"A","size":8},{"module":"m","name":"A","size":8}],
            "fields":[{"module":"m","class_name":"A","name":"x","type":"int","offset":6,"size":4},
                      {"module":"m","class_name":"Ghost","name":"y","type":"int","offset":0,"size":4}]}"#,
        )
        .unwrap();
        let d = verify_layout(&bad);
        assert!(d.iter().any(|d| d.text.contains("duplicate class")));
        assert!(d.iter().any(|d| d.text.contains("runs past class size")));
        assert!(d.iter().any(|d| d.text.contains("unknown class")));
    }

    // SAM-168 (plan_v3 §D-03): every self-check rule catches its own defect
    // on a corrupted fixture. Each bad document below trips the rule under
    // test (plus, where unavoidable, the rules it implies: the sum backstop
    // always fires together with the boundary rule by construction).
    #[test]
    fn self_checks_catch_each_defect() {
        for (name, doc, needle) in [
            (
                "field-size sum",
                r#"{"meta":{"format_version":1,"mode":"live"},
                "classes":[{"module":"m","name":"A","size":32}],
                "fields":[{"module":"m","class_name":"A","name":"x","type":"int32","offset":0,"size":12},
                          {"module":"m","class_name":"A","name":"y","type":"int32","offset":12,"size":12},
                          {"module":"m","class_name":"A","name":"z","type":"int32","offset":24,"size":12}]}"#,
                "field sizes total 36 exceed class size",
            ),
            (
                "non-monotonic offsets",
                r#"{"meta":{"format_version":1,"mode":"live"},
                "classes":[{"module":"m","name":"A","size":32}],
                "fields":[{"module":"m","class_name":"A","name":"first","type":"int32","offset":8,"size":4},
                          {"module":"m","class_name":"A","name":"second","type":"int32","offset":0,"size":4}]}"#,
                "breaks monotonic order",
            ),
            (
                "partial overlap",
                r#"{"meta":{"format_version":1,"mode":"live"},
                "classes":[{"module":"m","name":"A","size":64}],
                "fields":[{"module":"m","class_name":"A","name":"a","type":"int32","offset":0,"size":16},
                          {"module":"m","class_name":"A","name":"b","type":"int32","offset":8,"size":8}]}"#,
                "overlaps",
            ),
            (
                "base larger than derived",
                r#"{"meta":{"format_version":1,"mode":"live"},
                "classes":[{"module":"m","name":"Base","size":128},
                           {"module":"m","name":"Child","size":64,
                            "bases":[{"name":"Base","offset":0}]}]}"#,
                "larger than derived size",
            ),
            (
                "cross-module base larger than derived",
                r#"{"meta":{"format_version":1,"mode":"live"},
                "classes":[{"module":"m1","name":"Base","size":128},
                           {"module":"m2","name":"Child","size":64,
                            "bases":[{"name":"Base","offset":0}]}]}"#,
                "larger than derived size",
            ),
            (
                "duplicate enumerator names",
                r#"{"meta":{"format_version":1,"mode":"live"},
                "classes":[{"module":"m","name":"A","size":8}],
                "enums":[{"module":"m","name":"E","values":[
                    {"name":"DUP","value":3},{"name":"DUP","value":4}]}]}"#,
                "duplicate enumerator DUP",
            ),
            (
                "stale field range",
                r#"{"meta":{"format_version":1,"mode":"live"},
                "classes":[{"module":"m","name":"A","size":8}],
                "fields":[{"module":"m","class_name":"A","name":"x","type":"int32","offset":0,"size":4}],
                "field_ranges":[{"module":"m","class":"A","field":"gone",
                                 "min":"0","max":"1","typical":"0","samples":7}]}"#,
                "field range for unknown field",
            ),
        ] {
            let ir = load(doc).unwrap();
            let diags = verify_layout(&ir);
            assert!(
                diags
                    .iter()
                    .any(|d| d.severity == Severity::Error && d.text.contains(needle)),
                "{name}: no error containing {needle:?}: {diags:?}"
            );
        }
        // Same-offset union/alias rows must not trip the sum or overlap rules.
        let union_ok = load(
            r#"{"meta":{"format_version":1,"mode":"live"},
            "classes":[{"module":"m","name":"U","size":16}],
            "fields":[{"module":"m","class_name":"U","name":"wide","type":"int32","offset":0,"size":8},
                      {"module":"m","class_name":"U","name":"narrow","type":"int16","offset":0,"size":4}]}"#,
        )
        .unwrap();
        assert!(verify_layout(&union_ok).is_empty());
        // Intentional Source2 value aliases (DOTATeam_t, DamageTypes_t,
        // Disposition_t in the live game) are not drift and stay green.
        let aliases_ok = load(
            r#"{"meta":{"format_version":1,"mode":"live"},
            "classes":[{"module":"m","name":"A","size":8}],
            "enums":[{"module":"m","name":"DOTATeam_t","values":[
                {"name":"DOTA_TEAM_FIRST","value":2},
                {"name":"DOTA_TEAM_GOODGUYS","value":2},
                {"name":"DOTA_TEAM_CUSTOM_MIN","value":6},
                {"name":"DOTA_TEAM_CUSTOM_1","value":6}]}],
            "resource_names":[{"module":"","kind":"ability","name":"lion_impale"}],
            "field_ranges":[{"module":"m","class":"A","field":"x",
                             "min":"0","max":"9","typical":"1","samples":4}],
            "fields":[{"module":"m","class_name":"A","name":"x","type":"int32","offset":0,"size":4}]}"#,
        )
        .unwrap();
        assert!(verify_layout(&aliases_ok).is_empty());
    }

    // The dumper writes `"class"`/`"field"` keys while older fixtures use
    // `"class_name"`/`"field_name"`: both spellings must load and verify
    // identically, or every real dump fails as "unknown class".
    #[test]
    fn wire_spellings_verify_like_fixture_spellings() {
        let wire = load(
            r#"{"meta":{"format_version":1,"mode":"live"},
            "classes":[{"module":"m","name":"A","size":16}],
            "fields":[{"module":"m","class":"A","name":"x","type":"int32","offset":0,"size":8},
                      {"module":"m","class":"A","name":"y","type":"int16","offset":8,"size":4}],
            "field_ranges":[{"module":"m","class":"A","field":"x",
                             "min":"0","max":"9","typical":"1","samples":4}],
            "resource_names":[{"module":"","kind":"ability","name":"lion_impale"}]}"#,
        )
        .unwrap();
        assert_eq!(wire.fields[0].class_name, "A");
        assert_eq!(wire.field_ranges[0].field_name, "x");
        // Wire `"min"`/`"max"`/`"typical"` keys must land in the values,
        // not silently default to "" (writer spells them short).
        assert_eq!(wire.field_ranges[0].min_value, "0");
        assert_eq!(wire.field_ranges[0].max_value, "9");
        assert_eq!(wire.field_ranges[0].typical_value, "1");
        assert_eq!(wire.field_ranges[0].samples, 4);
        assert!(verify_layout(&wire).is_empty());
    }

    // SAM-168 (plan_v3 §D-03): two builds of one logical IR from shuffled
    // input rows serialize to byte-identical output (the `cmp` fixture).
    #[test]
    fn render_is_byte_identical_for_shuffled_input() {
        let fwd = load(DOC).unwrap();
        let rev = load(
            r#"{
      "meta": {"format_version": 1, "mode": "live", "schema_hash": "00ff", "future_key": 7},
      "classes": [
        {"module":"client.dll","name":"C_Hero","parent":"C_Base","size":128,"bases":[{"name":"C_Base","offset":0}]},
        {"module":"client.dll","name":"C_Base","parent":"","size":64,"metadata":["MNetworkVarNames"]}
      ],
      "fields": [
        {"module":"client.dll","class_name":"C_Hero","name":"m_arr","type":"float32[3]","offset":104,"size":12},
        {"module":"client.dll","class_name":"C_Hero","name":"m_pNode","type":"CGameSceneNode*","offset":96,"size":8},
        {"module":"client.dll","class_name":"C_Hero","name":"m_vec","type":"CUtlVector< CHandle< C_Base > >","offset":64,"size":24},
        {"module":"client.dll","class_name":"C_Base","name":"m_hOwner","type":"CHandle< C_Base >","offset":16,"size":4},
        {"module":"client.dll","class_name":"C_Base","name":"m_iHealth","type":"int32","offset":8,"size":4,"metadata":["MNetworkEnable","MNetworkChangeCallback"]}
      ],
      "netprops": [
        {"module":"client.dll","table":"C_Base","name":"m_iHealth","change_callback":"OnHealthChanged","change_tag":3}
      ]
    }"#,
        )
        .unwrap();
        // The shuffled input trips only the document-order rule (offsets
        // 104/96/64/8/16 are not monotonic); the canonical render is still
        // byte-identical, which is exactly the reproducibility guarantee.
        assert!(verify_layout(&fwd).is_empty());
        assert!(verify_layout(&rev)
            .iter()
            .any(|d| d.severity == Severity::Error && d.text.contains("breaks monotonic order")));
        let a = render("// b", &fwd);
        let b = render("// b", &rev);
        assert_eq!(a.files, b.files);
        assert!(!a.files.is_empty());
        for (_, body) in &a.files {
            assert!(!body.contains('\r'));
        }
    }

    #[test]
    fn render_is_deterministic_and_carries_facts() {
        let ir = load(DOC).unwrap();
        let a = render("// b", &ir);
        let b = render("// b", &ir);
        assert_eq!(a.files, b.files);
        assert_eq!(a.classes, 2);
        assert_eq!(a.fields, 5);
        let client = &a
            .files
            .iter()
            .find(|f| f.0 == "schema_layout_client.gen.hpp")
            .unwrap()
            .1;
        assert!(client.contains("namespace dota::gen::layout::client {"));
        assert!(client.contains("OnChanged: network change callback `OnHealthChanged` (tag 3)"));
        assert!(client.contains("`CUtlVector<CHandle<C_Base>>` @ +0x40, 24 bytes"));
        assert!(client.contains("static_assert(m_iHealth.offset + m_iHealth.size <= kClass.size);"));
        // m_iHealth: networked(8) | on-changed(16) = 24
        let line = client
            .lines()
            .find(|l| l.starts_with("inline constexpr FieldInfo m_iHealth"))
            .unwrap();
        assert!(
            line.ends_with(&format!("24u, {:#010X}u}};", fnv1a_32("OnHealthChanged"))),
            "{line}"
        );
        assert!(a
            .files
            .iter()
            .any(|f| f.0 == "schema_layout_common.gen.hpp"));
        assert!(!client.contains('\r'));
    }
}
