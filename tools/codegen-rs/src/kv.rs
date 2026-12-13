//! KeyValues text parser.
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

    // SAM-99: deterministic fuzz loop over the GameIR KeyValues parser.
    // Short CI run: default 2000 iterations (milliseconds). Scheduled long
    // run: FUZZ_KV_ITERS=200000. A crasher becomes a regression: paste its
    // bytes into the seeds array below as a new fixed case.
    fn xorshift64(s: &mut u64) -> u64 {
        *s ^= *s << 13;
        *s ^= *s >> 7;
        *s ^= *s << 17;
        *s
    }

    // shortcut: inputs past 256 KiB are truncated; schema dumps are text and
    // far smaller per fuzz unit, larger inputs only slow the loop.
    const FUZZ_MAX: usize = 262144;

    fn fuzz_once(bytes: &[u8]) {
        let end = bytes.len().min(FUZZ_MAX);
        let text = String::from_utf8_lossy(&bytes[..end]);
        let map = parse(&text);
        // Exercise every accessor over the whole tree; parse must be total
        // (no panic, terminates) on arbitrary bytes.
        let mut stack = vec![&map];
        let mut seen = 0usize;
        while let Some(m) = stack.pop() {
            for (_, v) in m.iter() {
                match v {
                    Kv::Str(_) => {}
                    Kv::Table(t) => stack.push(t),
                }
                seen += 1;
                assert!(seen < 1 << 24, "kv tree larger than its input");
            }
        }
    }

    #[test]
    fn fuzz_kv_no_panic_no_hang() {
        let iters: usize = std::env::var("FUZZ_KV_ITERS")
            .ok()
            .and_then(|v| v.parse().ok())
            .unwrap_or(2000);
        let seeds: &[&[u8]] = &[
            b"",
            b"{",
            b"}",
            b"\"",
            b"\"a\"",
            b"\"a\" { \"k\" \"v\" }",
            b"// only a comment\n",
            b"\"q\\\"q\" \"v\\\\v\"",
            b"{\"{{\"{{\"{",
            b"\"a\" \"1\" \"a\" \"2\" \"a\" \"3\"",
            b"\x00\x01\x02\xff\xfe\"{\"}\"\x7f",
        ];
        let mut rng: u64 = 0x9E3779B97F4A7C15;
        let mut buf = Vec::<u8>::new();
        for _ in 0..iters {
            let s = seeds[(xorshift64(&mut rng) as usize) % seeds.len()];
            buf.clear();
            buf.extend_from_slice(s);
            if !buf.is_empty() {
                match xorshift64(&mut rng) % 4 {
                    0 => buf[xorshift64(&mut rng) as usize % buf.len()] =
                        xorshift64(&mut rng) as u8,
                    1 => buf.truncate(xorshift64(&mut rng) as usize % (buf.len() + 1)),
                    2 => buf.insert(
                        xorshift64(&mut rng) as usize % (buf.len() + 1),
                        xorshift64(&mut rng) as u8,
                    ),
                    _ => {
                        let t = seeds[(xorshift64(&mut rng) as usize) % seeds.len()];
                        if !t.is_empty() && buf.len() + 4 <= FUZZ_MAX {
                            let at = xorshift64(&mut rng) as usize % (buf.len() + 1);
                            for _ in 0..4 {
                                buf.insert(
                                    at,
                                    t[xorshift64(&mut rng) as usize % t.len()],
                                );
                            }
                        }
                    }
                }
            } else {
                buf.push(xorshift64(&mut rng) as u8);
            }
            fuzz_once(&buf);
        }
    }
}
