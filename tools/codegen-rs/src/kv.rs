//! KeyValues text parser: exact port of
//! `tools/gen/gen_domain_sdk.py::_parse_kv_text`.
//!
//! Tokenizer: whitespace, `//` line comments, `{`/`}` structural tokens,
//! `"..."` quoted strings with `\X` escapes (any char), and bare tokens
//! terminated by whitespace or `{}"`. Document order is preserved and
//! duplicate keys overwrite in place (Python `dict` semantics), because
//! discovery order feeds the generated enums.

use std::collections::HashMap;

#[derive(Debug, Clone, PartialEq)]
pub enum Kv {
    Str(String),
    Table(OrderedMap),
}

#[derive(Debug, Clone, Default, PartialEq)]
#[allow(dead_code)] // typed accessors land with the SpecialKey discovery pass
pub struct OrderedMap {
    keys: Vec<String>,
    index: HashMap<String, usize>,
    values: Vec<Kv>,
}

impl OrderedMap {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn len(&self) -> usize {
        self.keys.len()
    }

    pub fn is_empty(&self) -> bool {
        self.keys.is_empty()
    }

    pub fn get(&self, key: &str) -> Option<&Kv> {
        self.index.get(key).map(|&i| &self.values[i])
    }

    pub fn get_table(&self, key: &str) -> Option<&OrderedMap> {
        match self.get(key) {
            Some(Kv::Table(t)) => Some(t),
            _ => None,
        }
    }

    pub fn get_str(&self, key: &str) -> Option<&str> {
        match self.get(key) {
            Some(Kv::Str(s)) => Some(s),
            _ => None,
        }
    }

    pub fn iter(&self) -> impl Iterator<Item = (&str, &Kv)> {
        self.keys
            .iter()
            .zip(self.values.iter())
            .map(|(k, v)| (k.as_str(), v))
    }

    /// Insert or overwrite in place (position kept on overwrite).
    pub fn insert(&mut self, key: String, value: Kv) {
        match self.index.get(&key).copied() {
            Some(i) => self.values[i] = value,
            None => {
                self.index.insert(key.clone(), self.keys.len());
                self.keys.push(key);
                self.values.push(value);
            }
        }
    }
}

fn tokenize(text: &str) -> Vec<String> {
    let bytes = text.as_bytes();
    let n = bytes.len();
    let mut i = 0;
    let mut tokens = Vec::new();
    while i < n {
        let c = bytes[i] as char;
        if c == ' ' || c == '\t' || c == '\r' || c == '\n' {
            i += 1;
        } else if c == '/' && i + 1 < n && bytes[i + 1] as char == '/' {
            while i < n && bytes[i] as char != '\n' {
                i += 1;
            }
        } else if c == '{' || c == '}' {
            tokens.push(c.to_string());
            i += 1;
        } else if c == '"' {
            let mut buf = String::new();
            let mut j = i + 1;
            while j < n {
                let d = bytes[j] as char;
                if d == '\\' && j + 1 < n {
                    buf.push(bytes[j + 1] as char);
                    j += 2;
                } else if d == '"' {
                    j += 1;
                    break;
                } else {
                    buf.push(d);
                    j += 1;
                }
            }
            tokens.push(buf);
            i = j;
        } else {
            let mut j = i;
            while j < n {
                let d = bytes[j] as char;
                if d == ' '
                    || d == '\t'
                    || d == '\r'
                    || d == '\n'
                    || d == '{'
                    || d == '}'
                    || d == '"'
                {
                    break;
                }
                j += 1;
            }
            tokens.push(text[i..j].to_string());
            i = j;
        }
    }
    tokens
}

pub fn parse(text: &str) -> OrderedMap {
    let tokens = tokenize(text);
    // (pending key, frame). A named child attaches to its parent when its
    // closing brace is seen; an anonymous frame is discarded on pop.
    // Unclosed frames attach at EOF, so truncated input behaves exactly
    // like the Python reference (which attaches at `{`).
    let mut stack: Vec<(Option<String>, OrderedMap)> = vec![(None, OrderedMap::new())];
    let mut key: Option<String> = None;
    for tok in tokens {
        if tok == "{" {
            stack.push((key.take(), OrderedMap::new()));
        } else if tok == "}" {
            if stack.len() > 1 {
                let (k, frame) = stack.pop().expect("kv stack underflow");
                if let Some(k) = k {
                    stack
                        .last_mut()
                        .expect("kv stack underflow")
                        .1
                        .insert(k, Kv::Table(frame));
                }
            }
            key = None;
        } else if let Some(k) = key.take() {
            stack
                .last_mut()
                .expect("kv stack underflow")
                .1
                .insert(k, Kv::Str(tok));
        } else {
            key = Some(tok);
        }
    }
    while stack.len() > 1 {
        let (k, frame) = stack.pop().expect("kv stack underflow");
        if let Some(k) = k {
            stack
                .last_mut()
                .expect("kv stack underflow")
                .1
                .insert(k, Kv::Table(frame));
        }
    }
    stack.into_iter().next().map(|(_, m)| m).unwrap_or_default()
}

#[cfg(test)]
mod tests {
    use super::*;

    fn table<'a>(map: &'a OrderedMap, key: &str) -> &'a OrderedMap {
        map.get_table(key)
            .unwrap_or_else(|| panic!("missing table {key}"))
    }

    #[test]
    fn nested_comments_escapes_and_bare_tokens() {
        let m = parse(
            "// leading comment\n\"A\" {\n  bare 1\n  \"q\\\"q\" \"v\\\\v\"\n  // inner\n  Sub { x y }\n}\n",
        );
        let a = table(&m, "A");
        assert_eq!(a.get_str("bare"), Some("1"));
        assert_eq!(a.get_str("q\"q"), Some("v\\v"));
        assert_eq!(table(a, "Sub").get_str("x"), Some("y"));
    }

    #[test]
    fn duplicate_keys_overwrite_in_place() {
        let m = parse("\"a\" { \"k\" \"1\" \"z\" \"0\" \"k\" \"2\" }");
        let keys: Vec<&str> = m.get_table("a").unwrap().iter().map(|(k, _)| k).collect();
        assert_eq!(keys, vec!["k", "z"]);
        assert_eq!(m.get_table("a").unwrap().get_str("k"), Some("2"));
    }

    #[test]
    fn anonymous_blocks_are_dropped() {
        let m = parse("{ orphan 1 } \"a\" { \"k\" \"v\" }");
        assert_eq!(m.len(), 1);
        assert_eq!(m.get_table("a").unwrap().get_str("k"), Some("v"));
    }

    #[test]
    fn unbalanced_braces_do_not_panic() {
        let m = parse("\"a\" { \"k\" \"v\" ");
        assert_eq!(m.get_table("a").unwrap().get_str("k"), Some("v"));
        let m2 = parse("} \"a\" \"1\" } }");
        assert_eq!(m2.get_str("a"), Some("1"));
    }

    #[test]
    fn empty_and_trivial() {
        assert!(parse("").is_empty());
        assert!(parse("   // nothing\n  ").is_empty());
        let m = parse("\"k\" \"v\"");
        assert_eq!(m.get_str("k"), Some("v"));
    }
}
