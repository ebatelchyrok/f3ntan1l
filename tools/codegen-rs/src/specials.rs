//! Ability-special value table: exact port of `write_ability_specials_header`
//! (VPK `AbilityValues` tables, talent/scepter/shard delta runs, shared
//! float pool) plus the value tokenizer/parser helpers.
//!
//! Only the `ability_specials.gen.hpp` bytes are ported. Inputs: VPK
//! `scripts/npc/items.txt` + `npc_abilities.txt` + heroes + mono (the same
//! collected maps as the discovery passes).

use crate::{discover, kv, vpk};
use std::collections::HashMap;

/// Mirror of `_ability_value_tokens`: commas to spaces, whitespace split.
fn value_tokens(raw: &str) -> Vec<String> {
    raw.replace(',', " ")
        .split_whitespace()
        .map(|s| s.to_string())
        .collect()
}

fn is_digit(c: u8) -> bool {
    (c as char).is_ascii_digit()
}

/// Mirror of `_ABILITY_VALUE_NUM_RE`:
/// `^[-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?$`.
fn is_num(s: &str) -> bool {
    let b = s.as_bytes();
    let mut i = 0usize;
    if i < b.len() && (b[i] == b'+' || b[i] == b'-') {
        i += 1;
    }
    let mut ok = false;
    let ds = i;
    while i < b.len() && is_digit(b[i]) {
        i += 1;
    }
    if i > ds {
        ok = true;
        if i < b.len() && b[i] == b'.' {
            i += 1;
            while i < b.len() && is_digit(b[i]) {
                i += 1;
            }
        }
    } else if i < b.len() && b[i] == b'.' {
        i += 1;
        let ds2 = i;
        while i < b.len() && is_digit(b[i]) {
            i += 1;
        }
        if i > ds2 {
            ok = true;
        }
    }
    if !ok {
        return false;
    }
    if i < b.len() && (b[i] == b'e' || b[i] == b'E') {
        i += 1;
        if i < b.len() && (b[i] == b'+' || b[i] == b'-') {
            i += 1;
        }
        let ds3 = i;
        while i < b.len() && is_digit(b[i]) {
            i += 1;
        }
        if i == ds3 {
            return false;
        }
    }
    i == b.len()
}

/// Mirror of `_ABILITY_VALUE_DELTA_RE`:
/// `^([+-=xX*]?)([-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?)(%)?$`.
/// Returns (op, value, percent).
pub(crate) fn parse_delta(tok: &str) -> Option<(char, f64, bool)> {
    let b = tok.as_bytes();
    let mut i = 0usize;
    let mut op = '\0';
    if i < b.len() && matches!(b[i], b'+' | b'-' | b'=' | b'x' | b'X' | b'*') {
        op = b[i] as char;
        i += 1;
    }
    let rest = &tok[i..];
    // Numeric core with optional leading sign and optional trailing %.
    let mut core = rest;
    let mut pct = false;
    if core.ends_with('%') {
        pct = true;
        core = &core[..core.len() - 1];
    }
    if !is_num(core) {
        return None;
    }
    // is_num rejects a bare sign; core is well-formed here.
    let val: f64 = core.parse().ok()?;
    Some((op, val, pct))
}

/// Mirror of `_ability_value_base`: per-level run, None when any token is
/// not a plain number. `=0` (literal default) strips one leading `=`.
pub(crate) fn parse_base(raw: &str) -> Option<Vec<f64>> {
    let mut out = Vec::new();
    for tok in value_tokens(raw) {
        let core = tok.strip_prefix('=').unwrap_or(&tok);
        if !is_num(core) {
            return None;
        }
        out.push(core.parse::<f64>().ok()?);
    }
    Some(out)
}

/// Mirror of `_ability_value_deltas`: additive offsets against `base`.
/// `x`/`=`/bare forms resolve at generation time; `%` is relative to the
/// same level (last level repeated past the end); None = not statically
/// evaluable.
pub(crate) fn parse_deltas(raw: &str, base: &[f64]) -> Option<Vec<f64>> {
    let mut out = Vec::new();
    for (i, tok) in value_tokens(raw).iter().enumerate() {
        let (mut op, val, pct) = parse_delta(tok)?;
        op = op.to_ascii_lowercase();
        let base_at = if base.is_empty() {
            0.0
        } else if i < base.len() {
            base[i]
        } else {
            base[base.len() - 1]
        };
        if pct {
            let amount = base_at * (val.abs() / 100.0);
            out.push(if op == '-' { -amount } else { amount });
        } else if op == '=' {
            out.push(val - base_at);
        } else if op == 'x' || op == '*' {
            out.push(base_at * val - base_at);
        } else if op == '-' {
            out.push(-val);
        } else {
            out.push(val);
        }
    }
    Some(out)
}

/// Mirror of `_cpp_f32_literal`: Python `repr` with an `f` suffix.
/// Rust `{:?}` matches CPython shortest-round-trip output except exponent
/// punctuation (`1e16` vs `1e+16`, `1e-5` vs `1e-05`), normalized here.
pub(crate) fn cpp_f32_literal(v: f64) -> String {
    let mut text = format!("{v:?}");
    if let Some(e) = text.find('e') {
        let (mant, exp) = text.split_at(e);
        let exp = &exp[1..];
        let (sign, digits) = match exp.strip_prefix('-') {
            Some(d) => ("-", d),
            None => ("+", exp.strip_prefix('+').unwrap_or(exp)),
        };
        let mut dig = digits.to_string();
        while dig.len() < 2 {
            dig.insert(0, '0');
        }
        text = format!("{mant}e{sign}{dig}");
    }
    if text.contains('.') || text.contains('e') {
        text + "f"
    } else {
        text + ".0f"
    }
}

struct WorkRow {
    ability_hash: u32,
    key_hash: u32,
    talent_hash: u32,
    base: Vec<f64>,
    talent: Vec<f64>,
    scepter: Vec<f64>,
    shard: Vec<f64>,
}

/// Collect (av_name, AbilityValues-table) pairs from VPK items + abilities.
/// Insertion order (items first) mirrors the Python reference; the final
/// row sort makes it irrelevant, but duplicate names overwrite in place.
pub(crate) fn collect_ability_values(vpk_dir: &str) -> Result<kv::OrderedMap, String> {
    let vpk = vpk::VpkDir::open(std::path::Path::new(vpk_dir))?;
    let mut items = kv::OrderedMap::new();
    if let Ok(t) = vpk.read_text("scripts/npc/items.txt") {
        discover::collect_ability_blocks(&kv::parse(&t), &mut items);
    }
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
    let mut out = kv::OrderedMap::new();
    for (name, block) in items.iter().chain(abs.iter()) {
        if let kv::Kv::Table(b) = block {
            if let Some(kv::Kv::Table(av)) = b.get("AbilityValues") {
                out.insert(name.to_string(), kv::Kv::Table(av.clone()));
            }
        }
    }
    Ok(out)
}

/// Byte-exact `ability_specials.gen.hpp`.
pub fn emit_specials(vpk_dir: Option<&str>, banner: &str) -> Result<(String, usize), String> {
    let dir = vpk_dir.ok_or("--emit ability-specials needs --vpk-dir DIR")?;
    let values = collect_ability_values(dir)?;
    let mut names: Vec<String> = values.iter().map(|(k, _)| k.to_string()).collect();
    names.sort();
    let mut rows: Vec<WorkRow> = Vec::new();
    for av_name in names {
        let ability_hash = crate::fnv1a_32(&av_name);
        let av = match values.get(&av_name) {
            Some(kv::Kv::Table(t)) => t,
            _ => continue,
        };
        for (key_name, node) in av.iter() {
            let mut base: Vec<f64> = Vec::new();
            let mut deltas: HashMap<String, (u32, Vec<f64>)> = HashMap::new();
            match node {
                kv::Kv::Table(map) => {
                    if kv_truthy(map.get("dynamic_value")) {
                        continue;
                    }
                    if let Some(v) = map.get("value") {
                        let s = match v {
                            kv::Kv::Str(s) => s.clone(),
                            kv::Kv::Table(_) => continue,
                        };
                        match parse_base(&s) {
                            Some(b) => base = b,
                            None => continue,
                        }
                    }
                    let mut ambiguous = false;
                    for (dk, dv) in map.iter() {
                        if !dk.starts_with("special_bonus_") {
                            continue;
                        }
                        let dv = match dv {
                            kv::Kv::Str(s) => s,
                            kv::Kv::Table(_) => continue,
                        };
                        let category = if dk == "special_bonus_scepter" {
                            "scepter"
                        } else if dk == "special_bonus_shard" {
                            "shard"
                        } else if dk.starts_with("special_bonus_facet_") {
                            continue;
                        } else {
                            "talent"
                        };
                        if deltas.contains_key(category) {
                            ambiguous = true;
                            break;
                        }
                        match parse_deltas(dv, &base) {
                            Some(run) => {
                                let _ =
                                    deltas.insert(category.to_string(), (crate::fnv1a_32(dk), run));
                            }
                            None => {
                                ambiguous = true;
                                break;
                            }
                        }
                    }
                    if ambiguous {
                        continue;
                    }
                }
                kv::Kv::Str(s) => match parse_base(s) {
                    Some(b) => base = b,
                    None => continue,
                },
            }
            if base.is_empty() && deltas.is_empty() {
                continue;
            }
            let (talent_hash, talent_run) = deltas.remove("talent").unwrap_or((0, Vec::new()));
            let (_, scepter_run) = deltas.remove("scepter").unwrap_or((0, Vec::new()));
            let (_, shard_run) = deltas.remove("shard").unwrap_or((0, Vec::new()));
            rows.push(WorkRow {
                ability_hash,
                key_hash: crate::fnv1a_32(key_name),
                talent_hash,
                base,
                talent: talent_run,
                scepter: scepter_run,
                shard: shard_run,
            });
        }
    }
    rows.sort_by_key(|r| (r.ability_hash, r.key_hash));
    let mut pool: Vec<f64> = Vec::new();
    let mut spans: Vec<[(usize, usize); 4]> = Vec::new();
    for r in &rows {
        let mut run_spans = [(0usize, 0usize); 4];
        for (i, run) in [&r.base, &r.talent, &r.scepter, &r.shard]
            .into_iter()
            .enumerate()
        {
            if run.is_empty() {
                continue;
            }
            let off = pool.len();
            pool.extend(run.iter().copied());
            run_spans[i] = (off, run.len());
        }
        spans.push(run_spans);
    }
    let mut out = String::from("#pragma once\n\n");
    out.push_str(banner);
    out.push_str(
        "\n// VPK AbilityValues table.\n// Rows are sorted by (ability_hash, key_hash); ability_hash is\n// Hash(Ability_GetName(handle)) and key_hash is the SpecialKey FNV-1a hash.\n// Each PoolSpan indexes kAbilitySpecialValuePool; count 0 = absent run.\n\n#include <cstddef>\n#include <cstdint>\n\nnamespace dota::ability_specials {\n\nstruct PoolSpan {\n    uint32_t offset;\n    uint16_t count;\n};\n\nstruct AbilitySpecialRow {\n    uint32_t ability_hash;\n    uint32_t key_hash;\n    uint32_t talent_hash;  // 0 = no talent-gated delta\n    PoolSpan base;         // per-level base values\n    PoolSpan talent;       // additive talent delta (gated by talent_hash)\n    PoolSpan scepter;      // additive Aghanim's Scepter delta\n    PoolSpan shard;        // additive Aghanim's Shard delta\n};\n\ninline constexpr float kAbilitySpecialValuePool[] = {",
    );
    let mut i = 0usize;
    while i < pool.len() {
        let chunk: Vec<String> = pool[i..(i + 8).min(pool.len())]
            .iter()
            .map(|v| cpp_f32_literal(*v))
            .collect();
        out.push_str(&format!("\n    {},", chunk.join(", ")));
        i += 8;
    }
    out.push_str("\n};\n\ninline constexpr AbilitySpecialRow kAbilitySpecialRows[] = {");
    for (r, sp) in rows.iter().zip(spans.iter()) {
        out.push_str(&format!(
            "\n    {{0x{:08X}u, 0x{:08X}u, 0x{:08X}u, {{{}u, {}u}}, {{{}u, {}u}}, {{{}u, {}u}}, {{{}u, {}u}}}},",
            r.ability_hash,
            r.key_hash,
            r.talent_hash,
            sp[0].0,
            sp[0].1,
            sp[1].0,
            sp[1].1,
            sp[2].0,
            sp[2].1,
            sp[3].0,
            sp[3].1,
        ));
    }
    out.push_str(
        "\n};\n\ninline constexpr size_t kAbilitySpecialRowCount =\n    sizeof(kAbilitySpecialRows) / sizeof(kAbilitySpecialRows[0]);\n\ninline constexpr const AbilitySpecialRow *FindAbilitySpecial(\n    uint32_t ability_hash, uint32_t key_hash) noexcept {\n    size_t lo = 0;\n    size_t hi = kAbilitySpecialRowCount;\n    while (lo < hi) {\n        size_t mid = lo + ((hi - lo) >> 1);\n        const AbilitySpecialRow &row = kAbilitySpecialRows[mid];\n        if (row.ability_hash < ability_hash ||\n            (row.ability_hash == ability_hash && row.key_hash < key_hash)) {\n            lo = mid + 1;\n        } else if (row.ability_hash == ability_hash &&\n                   row.key_hash == key_hash) {\n            return &row;\n        } else {\n            hi = mid;\n        }\n    }\n    return nullptr;\n}\n\n} // namespace dota::ability_specials\n",
    );
    Ok((out, rows.len()))
}

fn kv_truthy(v: Option<&kv::Kv>) -> bool {
    match v {
        None => false,
        Some(kv::Kv::Str(s)) => !s.is_empty(),
        Some(kv::Kv::Table(t)) => !t.is_empty(),
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn num_regex_mirrors_python() {
        for good in ["1", "-2", "+3", "4.", ".5", "6.25", "1e3", "2E-2", "-.5e+1"] {
            assert!(is_num(good), "{good}");
        }
        for bad in ["", "abc", "1,2", "inf", "--1", "1e", "0x10", "=", "1.2.3"] {
            assert!(!is_num(bad), "{bad}");
        }
    }

    #[test]
    fn delta_forms_resolve_like_python() {
        assert_eq!(parse_delta("+5"), Some(('+', 5.0, false)));
        assert_eq!(parse_delta("x2"), Some(('x', 2.0, false)));
        assert_eq!(parse_delta("=10"), Some(('=', 10.0, false)));
        assert_eq!(parse_delta("25%"), Some(('\0', 25.0, true)));
        assert_eq!(parse_delta("-10%"), Some(('-', 10.0, true)));
        assert!(parse_delta("abc").is_none());
        assert_eq!(parse_deltas("+5 -3", &[100.0]), Some(vec![5.0, -3.0]));
        assert_eq!(parse_deltas("=150", &[100.0]), Some(vec![50.0]));
        assert_eq!(parse_deltas("x2", &[100.0]), Some(vec![100.0]));
        assert_eq!(parse_deltas("50%", &[200.0]), Some(vec![100.0]));
        assert_eq!(parse_deltas("-50%", &[200.0]), Some(vec![-100.0]));
        assert_eq!(parse_base("=0"), Some(vec![0.0]));
        assert!(parse_base("1 two").is_none());
    }

    #[test]
    fn f32_literals_match_python_repr() {
        assert_eq!(cpp_f32_literal(1.0), "1.0f");
        assert_eq!(cpp_f32_literal(0.5), "0.5f");
        assert_eq!(cpp_f32_literal(-2.25), "-2.25f");
        assert_eq!(cpp_f32_literal(1e16), "1e+16f");
        assert_eq!(cpp_f32_literal(1e-5), "1e-05f");
    }
}
