//! C++ identifier helpers: exact port of `sanitize_ident` /
//! `to_pascal` from tools/gen/gen_domain_sdk.py, including the
//! curated `CPP_KEYWORDS_AND_MACROS` set (transcribed verbatim;
//! end-to-end parity runs are the tripwire for drift).

/// Curated C++ keyword + Windows macro set (transcribed).
pub const CPP_KEYWORDS_AND_MACROS: &[&str] = &[
    "alignas",
    "alignof",
    "and",
    "and_eq",
    "asm",
    "auto",
    "bitand",
    "bitor",
    "bool",
    "break",
    "case",
    "catch",
    "char",
    "char8_t",
    "char16_t",
    "char32_t",
    "class",
    "compl",
    "concept",
    "const",
    "consteval",
    "constexpr",
    "constinit",
    "const_cast",
    "continue",
    "co_await",
    "co_return",
    "co_yield",
    "decltype",
    "default",
    "delete",
    "do",
    "double",
    "dynamic_cast",
    "else",
    "enum",
    "explicit",
    "export",
    "extern",
    "false",
    "float",
    "for",
    "friend",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "mutable",
    "namespace",
    "new",
    "noexcept",
    "not",
    "not_eq",
    "nullptr",
    "operator",
    "or",
    "or_eq",
    "private",
    "protected",
    "public",
    "register",
    "reinterpret_cast",
    "requires",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "static_assert",
    "static_cast",
    "struct",
    "switch",
    "template",
    "this",
    "thread_local",
    "throw",
    "true",
    "try",
    "typedef",
    "typeid",
    "typename",
    "union",
    "unsigned",
    "using",
    "virtual",
    "void",
    "volatile",
    "wchar_t",
    "while",
    "xor",
    "xor_eq",
    "min",
    "max",
    "near",
    "far",
    "interface",
    "IN",
    "OUT",
    "DELETE",
    "VOID",
    "Yield",
    "small",
    "relative",
    "absolute",
    "ignore",
    "ERROR",
    "NULL",
];

pub fn is_cpp_keyword_or_macro(s: &str) -> bool {
    CPP_KEYWORDS_AND_MACROS.contains(&s)
}

/// Replace every non-alphanumeric run with `_`; guard leading digits and
/// C++ keywords/macros with a trailing underscore.
pub fn sanitize_ident(s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    for ch in s.chars() {
        if ch.is_ascii_alphanumeric() || ch == '_' {
            out.push(ch);
        } else {
            out.push('_');
        }
    }
    let mut out = out;
    if out.starts_with(|c: char| c.is_ascii_digit()) {
        out.insert(0, '_');
    }
    if is_cpp_keyword_or_macro(&out) {
        out.push('_');
    }
    out
}

/// Mirror of Python `to_snake`: split `lower alnum` -> `Upper` with `_`,
/// then map every non-alphanumeric run to `_`, strip edge `_`, lowercase.
pub fn to_snake(s: &str) -> String {
    let chars: Vec<char> = s.chars().collect();
    let mut tmp = String::with_capacity(s.len() + 4);
    for (i, &c) in chars.iter().enumerate() {
        if i > 0
            && (chars[i - 1].is_ascii_lowercase() || chars[i - 1].is_ascii_digit())
            && c.is_ascii_uppercase()
        {
            tmp.push('_');
        }
        tmp.push(c);
    }
    let mut out = String::with_capacity(tmp.len());
    let mut prev_us = true; // collapse runs; strip leading `_`
    for c in tmp.chars() {
        if c.is_ascii_alphanumeric() {
            out.push(c.to_ascii_lowercase());
            prev_us = false;
        } else if !prev_us {
            out.push('_');
            prev_us = true;
        }
    }
    while out.ends_with('_') {
        out.pop();
    }
    out
}

/// Split on non-alphanumeric runs and CamelCase the fragments.
pub fn to_pascal(s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    for frag in s
        .split(|c: char| !c.is_ascii_alphanumeric())
        .filter(|f| !f.is_empty())
    {
        let mut chars = frag.chars();
        if let Some(first) = chars.next() {
            out.extend(first.to_uppercase());
            out.push_str(chars.as_str());
        }
    }
    if out.starts_with(|c: char| c.is_ascii_digit()) {
        out.insert(0, '_');
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn keyword_table_matches_reference_count() {
        assert_eq!(CPP_KEYWORDS_AND_MACROS.len(), 108);
        for w in [
            "class", "co_await", "nullptr", "min", "max", "NULL", "IN", "OUT",
        ] {
            assert!(is_cpp_keyword_or_macro(w), "{w} missing");
        }
        assert!(!is_cpp_keyword_or_macro("blink_range"));
    }

    #[test]
    fn sanitize_examples() {
        assert_eq!(sanitize_ident("blink_range"), "blink_range");
        assert_eq!(sanitize_ident("2fast"), "_2fast");
        assert_eq!(sanitize_ident("a-b c"), "a_b_c");
        assert_eq!(sanitize_ident("class"), "class_");
        assert_eq!(sanitize_ident("NULL"), "NULL_");
        assert_eq!(sanitize_ident(""), "");
    }

    #[test]
    fn pascal_examples() {
        assert_eq!(to_pascal("blink_range"), "BlinkRange");
        assert_eq!(to_pascal("item_blink"), "ItemBlink");
        assert_eq!(to_pascal("ability-special-bonus"), "AbilitySpecialBonus");
        assert_eq!(to_pascal("123abc"), "_123abc");
    }
}
