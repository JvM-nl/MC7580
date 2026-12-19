//! Small text helpers: JSON escaping, form decoding, hex and name clean-up.
//! No dependencies besides `alloc`, so they can be tested on the host.

use alloc::{string::String, vec::Vec};
use core::fmt::Write;

/// Appends `s` to `out` with JSON string escaping (no surrounding quotes).
pub fn json_escape(out: &mut String, s: &str) {
    for c in s.chars() {
        match c {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            c if (c as u32) < 0x20 => {
                let _ = write!(out, "\\u{:04x}", c as u32);
            }
            c => out.push(c),
        }
    }
}

pub fn hex_val(c: u8) -> Option<u8> {
    match c {
        b'0'..=b'9' => Some(c - b'0'),
        b'a'..=b'f' => Some(c - b'a' + 10),
        b'A'..=b'F' => Some(c - b'A' + 10),
        _ => None,
    }
}

pub fn hex(out: &mut String, bytes: &[u8]) {
    for b in bytes {
        let _ = write!(out, "{b:02x}");
    }
}

/// Decodes `application/x-www-form-urlencoded` text: `+` is a space and
/// `%XX` is a byte. Invalid UTF-8 is replaced.
pub fn url_decode(input: &str) -> String {
    let bytes = input.as_bytes();
    let mut out = Vec::with_capacity(bytes.len());
    let mut i = 0;
    while i < bytes.len() {
        match bytes[i] {
            b'+' => {
                out.push(b' ');
                i += 1;
            }
            b'%' if i + 2 < bytes.len() => {
                match (hex_val(bytes[i + 1]), hex_val(bytes[i + 2])) {
                    (Some(a), Some(b)) => {
                        out.push((a << 4) | b);
                        i += 3;
                    }
                    _ => {
                        out.push(b'%');
                        i += 1;
                    }
                }
            }
            b => {
                out.push(b);
                i += 1;
            }
        }
    }
    String::from_utf8_lossy(&out).into_owned()
}

/// The decoded value of `key` in a urlencoded `body` or query string.
pub fn form_get(body: &str, key: &str) -> Option<String> {
    for pair in body.split('&') {
        let (k, v) = match pair.split_once('=') {
            Some(kv) => kv,
            None => (pair, ""),
        };
        if url_decode(k) == key {
            return Some(url_decode(v));
        }
    }
    None
}

/// `u32` value of `key`, or 0 when missing or not a number (like `strtoul`).
pub fn form_u32(body: &str, key: &str) -> u32 {
    form_get(body, key)
        .and_then(|v| v.trim().parse::<u32>().ok())
        .unwrap_or(0)
}

/// The longest prefix of `s` that is at most `max` bytes and ends on a
/// character boundary.
pub fn truncate_bytes(s: &str, max: usize) -> &str {
    if s.len() <= max {
        return s;
    }
    let mut end = max;
    while end > 0 && !s.is_char_boundary(end) {
        end -= 1;
    }
    &s[..end]
}

/// Removes control characters and trims.
pub fn clean_line(s: &str) -> String {
    let filtered: String = s.chars().filter(|c| !c.is_control()).collect();
    String::from(filtered.trim())
}

/// Lowercases ASCII, strips leading `#`s, turns spaces into `-`. With
/// `want_hash` the result gets a leading `#`, except for the well-known
/// `public` channel. Empty input gives an empty string.
pub fn normalize_name(src: &str, want_hash: bool, max_bytes: usize) -> String {
    let lowered = clean_line(src).to_ascii_lowercase();
    let trimmed = lowered.trim_start_matches('#');
    let mut name: String = trimmed.replace(' ', "-");
    if name.is_empty() {
        return name;
    }
    if want_hash && name != "public" {
        name.insert(0, '#');
    }
    String::from(truncate_bytes(&name, max_bytes))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn json_escape_handles_quotes_backslash_and_controls() {
        let mut out = String::new();
        json_escape(&mut out, "a\"b\\c\nd\u{1}é");
        assert_eq!(out, "a\\\"b\\\\c\\u000ad\\u0001é");
    }

    #[test]
    fn url_decode_basics() {
        assert_eq!(url_decode("a+b%20c%3A%C3%A9"), "a b c:é");
        assert_eq!(url_decode("100%"), "100%");
        assert_eq!(url_decode("%zz"), "%zz");
        assert_eq!(url_decode("%4"), "%4");
        assert_eq!(url_decode("%41"), "A");
    }

    #[test]
    fn form_get_finds_keys() {
        let body = "text=hallo+wereld&t=1700000000&empty=&x";
        assert_eq!(form_get(body, "text").as_deref(), Some("hallo wereld"));
        assert_eq!(form_u32(body, "t"), 1_700_000_000);
        assert_eq!(form_get(body, "empty").as_deref(), Some(""));
        assert_eq!(form_get(body, "x").as_deref(), Some(""));
        assert_eq!(form_get(body, "nope"), None);
        assert_eq!(form_u32(body, "text"), 0);
    }

    #[test]
    fn normalize_matches_cpp_rules() {
        assert_eq!(normalize_name("  #Gelderland ", true, 31), "#gelderland");
        assert_eq!(normalize_name("##Mijn Kanaal", true, 31), "#mijn-kanaal");
        assert_eq!(normalize_name("Public", true, 31), "public");
        assert_eq!(normalize_name("NL", false, 31), "nl");
        assert_eq!(normalize_name("#nl-ge", false, 31), "nl-ge");
        assert_eq!(normalize_name("   ", true, 31), "");
        assert_eq!(normalize_name("#", true, 31), "");
    }

    #[test]
    fn truncate_respects_char_boundaries() {
        assert_eq!(truncate_bytes("héllo", 2), "h");
        assert_eq!(truncate_bytes("héllo", 3), "hé");
        assert_eq!(truncate_bytes("abc", 10), "abc");
    }

    #[test]
    fn hex_roundtrip() {
        let mut s = String::new();
        hex(&mut s, &[0x00, 0xab, 0xff]);
        assert_eq!(s, "00abff");
        assert_eq!(hex_val(b'F'), Some(15));
        assert_eq!(hex_val(b'g'), None);
    }
}
