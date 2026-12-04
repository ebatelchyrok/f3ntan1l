//! Valve Pak (VPK) directory reader: exact port of
//! `tools/gen/gen_domain_sdk.py::parse_vpk_npc_scripts` tree walk.
//!
//! Reads `pak01_dir.vpk` (the directory file; small) and fetches file
//! payloads on demand, following multi-archive indirection and inline
//! preload bytes. Decoding matches Python `errors="ignore"`.
use std::collections::HashMap;
use std::path::{Path, PathBuf};

const VPK_SIGNATURE: u32 = 0x55AA1234;
const VPK_SELF_ARCHIVE: u16 = 0x7FFF;

#[derive(Debug, Clone)]
pub struct VpkEntry {
    pub archive_index: u16,
    pub offset: u32,
    pub len: u32,
    pub preload: Vec<u8>,
}

pub struct VpkDir {
    root: PathBuf,
    entries: HashMap<String, VpkEntry>,
}

fn read_u16_le(data: &[u8], pos: usize) -> Option<u16> {
    data.get(pos..pos + 2)
        .map(|b| u16::from_le_bytes([b[0], b[1]]))
}

fn read_u32_le(data: &[u8], pos: usize) -> Option<u32> {
    data.get(pos..pos + 4)
        .map(|b| u32::from_le_bytes([b[0], b[1], b[2], b[3]]))
}

/// Decode like Python `errors="ignore"`: skip invalid byte sequences.
pub fn decode_ignore(bytes: &[u8]) -> String {
    let mut out = String::with_capacity(bytes.len());
    let mut i = 0;
    while i < bytes.len() {
        match std::str::from_utf8(&bytes[i..]) {
            Ok(valid) => {
                out.push_str(valid);
                break;
            }
            Err(e) => {
                let valid_up_to = e.valid_up_to();
                // valid_up_to is always a char boundary by Utf8Error contract.
                out.push_str(unsafe { std::str::from_utf8_unchecked(&bytes[i..i + valid_up_to]) });
                i += valid_up_to + e.error_len().unwrap_or(1);
            }
        }
    }
    out
}

fn read_cstr(data: &[u8], mut pos: usize) -> Option<(String, usize)> {
    let start = pos;
    loop {
        let b = *data.get(pos)?;
        if b == 0 {
            return Some((decode_ignore(&data[start..pos]), pos + 1));
        }
        pos += 1;
    }
}

impl VpkDir {
    /// Open `<dir>/pak01_dir.vpk` and index every archived file.
    pub fn open(dir: &Path) -> Result<Self, String> {
        let path = dir.join("pak01_dir.vpk");
        let data =
            std::fs::read(&path).map_err(|e| format!("cannot read {}: {e}", path.display()))?;
        if data.len() < 12 {
            return Err(format!("{}: truncated directory file", path.display()));
        }
        let sig = read_u32_le(&data, 0).unwrap_or(0);
        if sig != VPK_SIGNATURE {
            return Err(format!("{}: bad signature {sig:#x}", path.display()));
        }
        let ver = read_u32_le(&data, 4).unwrap_or(0);
        let tree_size = read_u32_le(&data, 8).unwrap_or(0) as usize;
        let mut p = 12 + if ver == 2 { 16 } else { 0 };
        let tree_end = std::cmp::min(data.len(), p + tree_size);
        let mut entries = HashMap::new();
        while p < tree_end {
            let (ext, np) = read_cstr(&data, p).ok_or("vpk tree: bad ext")?;
            p = np;
            if ext.is_empty() {
                break;
            }
            while p < tree_end {
                let (sub, np) = read_cstr(&data, p).ok_or("vpk tree: bad path")?;
                p = np;
                if sub.is_empty() {
                    break;
                }
                while p < tree_end {
                    let (name, np) = read_cstr(&data, p).ok_or("vpk tree: bad name")?;
                    p = np;
                    if name.is_empty() {
                        break;
                    }
                    let preload = read_u16_le(&data, p + 4).unwrap_or(0) as usize;
                    let arch = read_u16_le(&data, p + 6).unwrap_or(0);
                    let off = read_u32_le(&data, p + 8).unwrap_or(0);
                    let len = read_u32_le(&data, p + 12).unwrap_or(0);
                    p += 18;
                    let mut pre = Vec::with_capacity(preload);
                    if preload > 0 {
                        let end = std::cmp::min(data.len(), p + preload);
                        pre.extend_from_slice(&data[p..end]);
                    }
                    p += preload;
                    entries.insert(
                        format!("{sub}/{name}.{ext}"),
                        VpkEntry {
                            archive_index: arch,
                            offset: off,
                            len,
                            preload: pre,
                        },
                    );
                }
            }
        }
        Ok(Self {
            root: dir.to_path_buf(),
            entries,
        })
    }

    #[allow(dead_code)] // used by upcoming discovery passes; tested below
    /// Sorted paths of all entries under `prefix` (e.g. item/hero sweeps).
    pub fn list(&self, prefix: &str) -> Vec<String> {
        let mut out: Vec<String> = self
            .entries
            .keys()
            .filter(|k| k.starts_with(prefix))
            .cloned()
            .collect();
        out.sort();
        out
    }

    #[allow(dead_code)] // used by upcoming discovery pass; tested below
    pub fn contains(&self, vpk_path: &str) -> bool {
        self.entries.contains_key(vpk_path)
    }

    /// Raw payload bytes (preload prefix + archive body).
    pub fn read_bytes(&self, vpk_path: &str) -> Result<Vec<u8>, String> {
        let e = self
            .entries
            .get(vpk_path)
            .ok_or_else(|| format!("vpk entry missing: {vpk_path}"))?;
        if e.archive_index == VPK_SELF_ARCHIVE {
            return Ok(e.preload.clone());
        }
        let arch_path = self.root.join(format!("pak01_{:03}.vpk", e.archive_index));
        let arch = std::fs::read(&arch_path)
            .map_err(|e| format!("cannot read {}: {e}", arch_path.display()))?;
        let start = e.offset as usize;
        let end = start.saturating_add(e.len as usize).min(arch.len());
        if start > arch.len() || end < start {
            return Err(format!("vpk entry out of range: {vpk_path}"));
        }
        let mut out = Vec::with_capacity(e.preload.len() + (end - start));
        out.extend_from_slice(&e.preload);
        out.extend_from_slice(&arch[start..end]);
        Ok(out)
    }

    /// Decoded text, Python `errors="ignore"` semantics.
    pub fn read_text(&self, vpk_path: &str) -> Result<String, String> {
        Ok(decode_ignore(&self.read_bytes(vpk_path)?))
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::sync::atomic::{AtomicU64, Ordering};

    static NEXT_ID: AtomicU64 = AtomicU64::new(1);

    fn scratch_dir() -> PathBuf {
        let id = NEXT_ID.fetch_add(1, Ordering::SeqCst);
        let dir = std::env::temp_dir().join(format!("codegen-rs-vpk-test-{id}"));
        std::fs::create_dir_all(&dir).unwrap();
        dir
    }

    fn cstr(out: &mut Vec<u8>, s: &str) {
        out.extend_from_slice(s.as_bytes());
        out.push(0);
    }

    /// Build a minimal v1 directory + archive 0 on disk.
    /// entries: (path "a/b", ext "txt", name "c", archive or SELF, payload, preload).
    fn make_vpk(dir: &Path, files: &[(&str, &str, &str, u16, &[u8], &[u8])]) {
        let mut tree = Vec::new();
        let mut arch0: Vec<u8> = Vec::new();
        let mut exts: Vec<&str> = files.iter().map(|f| f.1).collect();
        exts.sort_unstable();
        exts.dedup();
        for ext in exts {
            cstr(&mut tree, ext);
            let mut paths: Vec<&str> = files.iter().filter(|f| f.1 == ext).map(|f| f.0).collect();
            paths.sort_unstable();
            paths.dedup();
            for path in paths {
                cstr(&mut tree, path);
                for f in files.iter().filter(|f| f.1 == ext && f.0 == path) {
                    cstr(&mut tree, f.2);
                    let off = arch0.len() as u32;
                    // u32 _ | u16 preload | u16 arch | u32 off | u32 len | u16 _
                    tree.extend_from_slice(&0u32.to_le_bytes());
                    tree.extend_from_slice(&(f.5.len() as u16).to_le_bytes());
                    tree.extend_from_slice(&f.3.to_le_bytes());
                    tree.extend_from_slice(&off.to_le_bytes());
                    tree.extend_from_slice(&(f.4.len() as u32).to_le_bytes());
                    tree.extend_from_slice(&0u16.to_le_bytes());
                    tree.extend_from_slice(f.5);
                    if f.3 != VPK_SELF_ARCHIVE {
                        arch0.extend_from_slice(f.4);
                    }
                }
                tree.push(0);
            }
            tree.push(0);
        }
        tree.push(0);
        let mut head = Vec::new();
        head.extend_from_slice(&VPK_SIGNATURE.to_le_bytes());
        head.extend_from_slice(&1u32.to_le_bytes());
        head.extend_from_slice(&(tree.len() as u32).to_le_bytes());
        head.extend_from_slice(&tree);
        std::fs::write(dir.join("pak01_dir.vpk"), &head).unwrap();
        std::fs::write(dir.join("pak01_000.vpk"), &arch0).unwrap();
    }

    #[test]
    fn rejects_bad_signature() {
        let dir = scratch_dir();
        std::fs::write(dir.join("pak01_dir.vpk"), b"too short").unwrap();
        assert!(VpkDir::open(&dir).is_err());
        let _ = std::fs::remove_dir_all(&dir);
    }

    #[test]
    fn decode_ignore_skips_bad_bytes() {
        assert_eq!(decode_ignore(b"ab\xff\xfecd"), "abcd");
        assert_eq!(decode_ignore("привет".as_bytes()), "привет");
        assert_eq!(decode_ignore(b""), "");
    }

    #[test]
    fn round_trips_archived_and_self_contained() {
        let dir = scratch_dir();
        make_vpk(
            &dir,
            &[
                ("scripts/npc", "txt", "items", 0, b"hello items", b""),
                (
                    "scripts/npc",
                    "txt",
                    "inline",
                    VPK_SELF_ARCHIVE,
                    b"",
                    b"pre-only",
                ),
                (
                    "scripts/npc/heroes",
                    "txt",
                    "antimage",
                    0,
                    "содержимое".as_bytes(),
                    b"PRE",
                ),
            ],
        );
        let vpk = VpkDir::open(&dir).unwrap();
        assert_eq!(
            vpk.read_text("scripts/npc/items.txt").unwrap(),
            "hello items"
        );
        assert_eq!(vpk.read_text("scripts/npc/inline.txt").unwrap(), "pre-only");
        assert_eq!(
            vpk.read_text("scripts/npc/heroes/antimage.txt").unwrap(),
            "PREсодержимое"
        );
        assert!(!vpk.contains("scripts/npc/missing.txt"));
        assert!(vpk.read_text("scripts/npc/missing.txt").is_err());
        let _ = std::fs::remove_dir_all(&dir);
    }
}
