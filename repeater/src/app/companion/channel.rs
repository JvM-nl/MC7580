//! Channel keys and the group-message cipher.
//!
//! A channel named `#name` has the key `sha256("#name")[..16]`; `public` has
//! a fixed well-known key. A group packet carries the first byte of
//! `sha256(key)`, a 2-byte HMAC-SHA256 over the ciphertext and the plaintext
//! encrypted with AES-128 in ECB mode (zero padded). A region scope is a key
//! derived from `sha256("#region")[..16]`.

use aes::{
    Aes128,
    cipher::{BlockCipherDecrypt, BlockCipherEncrypt, KeyInit},
};
use alloc::vec::Vec;
use hmac::{Hmac, Mac};
use sha2::{Digest, Sha256};

type HmacSha256 = Hmac<Sha256>;

/// The key of the well-known `public` channel (base64 `izOH6cXN6mrJ5e26oRXNcg==`).
pub const PUBLIC_PSK: [u8; 16] = [
    0x8b, 0x33, 0x87, 0xe9, 0xc5, 0xcd, 0xea, 0x6a, 0xc9, 0xe5, 0xed, 0xba, 0xa1, 0x15, 0xcd, 0x72,
];

fn sha256_16(data: &[u8]) -> [u8; 16] {
    let digest = Sha256::digest(data);
    let mut key = [0u8; 16];
    key.copy_from_slice(&digest[..16]);
    key
}

/// Channel name (already normalised: `public` or `#name`) to its key.
pub fn channel_key(name: &str) -> [u8; 16] {
    if name == "public" {
        PUBLIC_PSK
    } else {
        sha256_16(name.as_bytes())
    }
}

/// The one-byte channel hash that group packets carry.
pub fn key_hash(key: &[u8; 16]) -> u8 {
    Sha256::digest(key)[0]
}

/// Tag that marks the messages of a channel: the first two key bytes.
pub fn tag_of(key: &[u8; 16]) -> u16 {
    (u16::from(key[0]) << 8) | u16::from(key[1])
}

/// Key of a region scope; `name` is without the leading `#`.
pub fn region_key(name: &str) -> [u8; 16] {
    let mut hasher = Sha256::new();
    hasher.update(b"#");
    hasher.update(name.as_bytes());
    let digest = hasher.finalize();
    let mut key = [0u8; 16];
    key.copy_from_slice(&digest[..16]);
    key
}

fn mac_for(key: &[u8; 16], ciphertext: &[u8]) -> Option<[u8; 2]> {
    let mut mac = <HmacSha256 as KeyInit>::new_from_slice(key).ok()?;
    mac.update(ciphertext);
    let digest = mac.finalize().into_bytes();
    Some([digest[0], digest[1]])
}

/// Encrypts `plaintext` (zero padded to whole blocks) and returns the MAC and
/// the ciphertext.
pub fn encrypt(key: &[u8; 16], plaintext: &[u8]) -> Option<([u8; 2], Vec<u8>)> {
    let padded_len = plaintext.len().next_multiple_of(16);
    let mut ciphertext = Vec::with_capacity(padded_len);
    ciphertext.extend_from_slice(plaintext);
    ciphertext.resize(padded_len, 0);
    let cipher = Aes128::new_from_slice(key).ok()?;
    for block in ciphertext.as_chunks_mut::<16>().0 {
        cipher.encrypt_block(block.into());
    }
    let mac = mac_for(key, &ciphertext)?;
    Some((mac, ciphertext))
}

/// Checks the MAC and decrypts. `None` when the MAC or the length is wrong.
pub fn decrypt(key: &[u8; 16], mac: [u8; 2], ciphertext: &[u8]) -> Option<Vec<u8>> {
    if ciphertext.is_empty() || !ciphertext.len().is_multiple_of(16) {
        return None;
    }
    if mac_for(key, ciphertext)? != mac {
        return None;
    }
    let mut plaintext = ciphertext.to_vec();
    let cipher = Aes128::new_from_slice(key).ok()?;
    for block in plaintext.as_chunks_mut::<16>().0 {
        cipher.decrypt_block(block.into());
    }
    Some(plaintext)
}

#[cfg(test)]
mod tests {
    use super::*;

    // Vectors made with OpenSSL (AES-128-ECB, no padding) and Python's
    // hmac/hashlib, independent of this code.
    const GELDERLAND_KEY: [u8; 16] = [
        0x7c, 0x5f, 0x27, 0x6b, 0x6a, 0xce, 0x11, 0x17, 0x74, 0x27, 0xba, 0xe7, 0xf5, 0x19, 0x0b,
        0x61,
    ];
    const PLAINTEXT: &[u8] = &[
        0x00, 0xf1, 0x53, 0x65, 0x00, 0x57, 0x65, 0x62, 0x2d, 0x61, 0x62, 0x31, 0x32, 0x3a, 0x20,
        0x68, 0x61, 0x6c, 0x6c, 0x6f, 0x20, 0x77, 0x65, 0x72, 0x65, 0x6c, 0x64,
    ];
    const MAC: [u8; 2] = [0x65, 0x6b];
    const CIPHERTEXT: [u8; 32] = [
        0x59, 0x28, 0xcc, 0xc1, 0xe5, 0xf1, 0x8f, 0xb6, 0x0a, 0x8f, 0x4e, 0x3b, 0x64, 0x03, 0xd9,
        0x37, 0x45, 0xe9, 0x9b, 0x63, 0x03, 0x53, 0xc3, 0xb0, 0xf3, 0x5e, 0x61, 0xc8, 0x22, 0xf8,
        0x9a, 0x66,
    ];

    #[test]
    fn public_channel_matches_known_key_and_hash() {
        let key = channel_key("public");
        assert_eq!(key, PUBLIC_PSK);
        assert_eq!(key_hash(&key), 0x11);
        assert_eq!(tag_of(&key), 0x8b33);
    }

    #[test]
    fn hashtag_channel_key_is_sha256_prefix() {
        let key = channel_key("#gelderland");
        assert_eq!(key, GELDERLAND_KEY);
        assert_eq!(key_hash(&key), 30);
        assert_eq!(tag_of(&key), 0x7c5f);
    }

    #[test]
    fn region_key_matches_vector() {
        assert_eq!(
            region_key("nl"),
            [
                0xa8, 0x28, 0x9f, 0x73, 0x66, 0x5c, 0x28, 0x05, 0x7d, 0x4f, 0x38, 0x15, 0xa6,
                0x00, 0x29, 0x21
            ]
        );
    }

    #[test]
    fn encrypt_matches_openssl_vector() {
        let (mac, ciphertext) = encrypt(&GELDERLAND_KEY, PLAINTEXT).unwrap();
        assert_eq!(mac, MAC);
        assert_eq!(ciphertext, CIPHERTEXT);
    }

    #[test]
    fn decrypt_roundtrip_and_zero_padding() {
        let plain = decrypt(&GELDERLAND_KEY, MAC, &CIPHERTEXT).unwrap();
        assert_eq!(&plain[..PLAINTEXT.len()], PLAINTEXT);
        assert!(plain[PLAINTEXT.len()..].iter().all(|&b| b == 0));
    }

    #[test]
    fn decrypt_rejects_bad_mac_wrong_key_and_bad_length() {
        assert!(decrypt(&GELDERLAND_KEY, [0, 0], &CIPHERTEXT).is_none());
        assert!(decrypt(&PUBLIC_PSK, MAC, &CIPHERTEXT).is_none());
        assert!(decrypt(&GELDERLAND_KEY, MAC, &CIPHERTEXT[..31]).is_none());
        assert!(decrypt(&GELDERLAND_KEY, MAC, &[]).is_none());
    }
}
