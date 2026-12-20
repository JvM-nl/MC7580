//! MC7580: a web-chat companion mode for the repeater firmware.
//!
//! The node listens to a few group channels, keeps the last messages in RAM
//! and serves a small web page over Wi-Fi to read and post. It never
//! repeats, sends no adverts and has no direct messages. Everything here is
//! compiled only with the `companion` feature.
//!
//! * [`channel`]: channel keys and the group-message cipher.
//! * [`store`]: the shared pool of messages, and the echoes of our own.
//! * [`http`]: the routes of the web page and its JSON API.
//! * [`text`]: JSON, form and name helpers.

pub mod channel;
pub mod http;
pub mod store;
pub mod text;

use super::AppContext;
use crate::platform::{Platform, Storage};
use alloc::{collections::VecDeque, format, string::String, vec::Vec};
use core::{
    cell::{Cell, RefCell},
    fmt::{self, Write as _},
    sync::atomic::Ordering,
};
use defmt::{info, warn};
use embedded_hal_async::delay::DelayNs;
use mcrs_protocol::{
    AdvertNodeType, GroupEncryptedPayload, HashSize, MAX_TEXT_LEN, Packet, Path, Payload,
    PayloadKind, RoutePath, RouteType, TransportCodes, derive_transport_code,
};
use sha2::{Digest, Sha256};
use store::{
    KIND_MINE, KIND_RECEIVED, KIND_SYSTEM, NewMsg, STATE_REPEATED, STATE_TRANSMITTED, Store,
};

pub const DEFAULT_CHANNEL: &str = "public";
pub const DEFAULT_SCOPE: &str = "nl";
pub const AP_SSID: &str = "MC7580-Setup";
pub const AP_ADDRESS: &str = "192.168.4.1";

const PREFS_KEY: &str = "mc7580.prefs";
const FAVS_KEY: &str = "mc7580.favs";
const STORE_KEY: &str = "mc7580.store";
const FILE_BUFFER: usize = 4096;

const NAME_MAX: usize = 20;
const CHANNEL_MAX: usize = 31;
const STORE_NAME_MAX: usize = 23;
/// Favourite channels listened to in the background, next to the active one.
const STORE_MAX: usize = 7;
const WATCH_MAX: usize = 40;
const REP_MAX: usize = 48;
const SEEN_SIGS: usize = 64;
const TRACKS: usize = 16;
const RETRY_SLOTS: usize = 8;
const RETRY_MAX: u8 = 3;
const RETRY_AFTER_MS: u64 = 5_000;
const LOG_SIZE: usize = 6144;
const RESTART_DELAY_MS: u64 = 1_500;
const CLOCK_PLAUSIBLE: u32 = 1_700_000_000;

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Prefs {
    /// Sender name in `name: text`.
    pub name: String,
    /// The channel we send on: `public` or `#name`.
    pub channel: String,
    /// Region scope without `#`; empty for none.
    pub scope: String,
    pub auto_retry: bool,
}

impl Prefs {
    fn defaults() -> Self {
        Self {
            name: String::new(),
            channel: String::from(DEFAULT_CHANNEL),
            scope: String::from(DEFAULT_SCOPE),
            auto_retry: false,
        }
    }

    pub fn encode(&self) -> String {
        format!(
            "name={}\nchannel={}\nscope={}\nretry={}\n",
            self.name,
            self.channel,
            self.scope,
            u8::from(self.auto_retry)
        )
    }

    pub fn decode(input: &str) -> Self {
        let mut prefs = Self::defaults();
        for line in input.lines() {
            let Some((key, value)) = line.split_once('=') else {
                continue;
            };
            match key {
                "name" => prefs.name = text::clean_line(text::truncate_bytes(value, NAME_MAX)),
                "channel" => {
                    let c = text::normalize_name(value, true, CHANNEL_MAX);
                    if !c.is_empty() {
                        prefs.channel = c;
                    }
                }
                "scope" => prefs.scope = text::normalize_name(value, false, CHANNEL_MAX),
                "retry" => prefs.auto_retry = value.trim() == "1",
                _ => {}
            }
        }
        prefs
    }
}

#[derive(Clone)]
struct Chan {
    key: [u8; 16],
    hash: u8,
    tag: u16,
}

impl Chan {
    fn new(name: &str) -> Self {
        let key = channel::channel_key(name);
        Self {
            hash: channel::key_hash(&key),
            tag: channel::tag_of(&key),
            key,
        }
    }
}

struct Watch {
    name: String,
    hash: u8,
    key: [u8; 16],
    count: u32,
    last_ms: u64,
}

struct RepName {
    key: [u8; 4],
    name: String,
}

struct RetrySlot {
    id: u32,
    tries: u8,
    waiting: bool,
    last_tx_ms: u64,
    text: String,
    tag: u16,
}

/// A packet ready to be queued.
struct Prepared {
    packet: Vec<u8>,
    sig: [u8; 8],
    line: String,
    tag: u16,
}

pub(super) struct State {
    prefs: Prefs,
    store: Store,
    /// `[0]` is the channel we send on, the rest are favourites.
    channels: Vec<Chan>,
    scope_key: Option<[u8; 16]>,
    store_csv: String,
    favs: String,
    tracks: VecDeque<([u8; 8], u32)>,
    seen_sigs: VecDeque<[u8; 8]>,
    pending_tx: VecDeque<u32>,
    retry: Vec<RetrySlot>,
    last_ts: u32,
    sent_seen: u32,
    watch_ch: Vec<Watch>,
    watch_rg: Vec<Watch>,
    other_channel: u32,
    unscoped: u32,
    scoped_other: u32,
    reps: Vec<RepName>,
    rep_next: usize,
    last_rx: Option<(i16, i16, u64)>,
    air: [(u32, u32); 60],
    log: VecDeque<u8>,
    log_total: u32,
    restart_at_ms: Option<u64>,
    last_web_ms: u64,
    pub(super) nets: Vec<String>,
    last_beat_ms: u64,
    browser_clock: bool,
}

impl State {
    fn new(prefs: Prefs, store_csv: String, favs: String) -> Self {
        let mut state = Self {
            prefs,
            store: Store::new(),
            channels: Vec::new(),
            scope_key: None,
            store_csv: String::new(),
            favs,
            tracks: VecDeque::new(),
            seen_sigs: VecDeque::new(),
            pending_tx: VecDeque::new(),
            retry: Vec::new(),
            last_ts: 0,
            sent_seen: 0,
            watch_ch: Vec::new(),
            watch_rg: Vec::new(),
            other_channel: 0,
            unscoped: 0,
            scoped_other: 0,
            reps: Vec::new(),
            rep_next: 0,
            last_rx: None,
            air: [(0, 0); 60],
            log: VecDeque::new(),
            log_total: 0,
            restart_at_ms: None,
            last_web_ms: 0,
            nets: Vec::new(),
            last_beat_ms: 0,
            browser_clock: false,
        };
        state.set_store_csv(&store_csv);
        state.rebuild_channels();
        let channels = alloc::format!("public,{}", state.prefs.channel);
        state.watch_set(&channels, true);
        let scope = state.prefs.scope.clone();
        state.watch_set(&scope, false);
        state
    }

    // ---- log ----

    fn log(&mut self, now_ms: u64, args: fmt::Arguments<'_>) {
        let mut line = String::new();
        let _ = write!(line, "[{}s] ", now_ms / 1000);
        let _ = line.write_fmt(args);
        line.push('\n');
        for byte in line.bytes() {
            if self.log.len() == LOG_SIZE {
                self.log.pop_front();
            }
            self.log.push_back(byte);
            self.log_total = self.log_total.wrapping_add(1);
        }
    }

    /// The log from position `after` on (at most `max` bytes) and the new position.
    fn log_since(&self, after: u32, max: usize) -> (String, u32) {
        let total = self.log_total;
        let held = self.log.len() as u32;
        let oldest = total.wrapping_sub(held);
        let mut start = after;
        // The node restarted (position ahead of us) or the part we missed was overwritten.
        if start.wrapping_sub(oldest) > held {
            start = oldest;
        }
        let skip = start.wrapping_sub(oldest) as usize;
        let bytes: Vec<u8> = self.log.iter().skip(skip).take(max).copied().collect();
        let end = start.wrapping_add(bytes.len() as u32);
        (String::from_utf8_lossy(&bytes).into_owned(), end)
    }

    // ---- channels ----

    fn set_store_csv(&mut self, csv: &str) {
        self.store_csv = String::from(csv);
    }

    fn store_names(&self) -> Vec<String> {
        let mut names: Vec<String> = Vec::new();
        for item in self.store_csv.split(',') {
            let name = text::normalize_name(item, true, STORE_NAME_MAX);
            if name.is_empty() || names.contains(&name) {
                continue;
            }
            if names.len() == STORE_MAX {
                break;
            }
            names.push(name);
        }
        names
    }

    /// Slot 0 is the channel we send on, then the favourites.
    fn rebuild_channels(&mut self) {
        let active = Chan::new(&self.prefs.channel);
        let mut channels = Vec::new();
        for name in self.store_names() {
            if name != self.prefs.channel {
                channels.push(Chan::new(&name));
            }
        }
        channels.insert(0, active);
        self.channels = channels;
        self.scope_key = if self.prefs.scope.is_empty() {
            None
        } else {
            Some(channel::region_key(&self.prefs.scope))
        };
        let keep: Vec<u16> = self.channels.iter().map(|c| c.tag).collect();
        self.store.purge_except(&keep);
    }

    fn active_tag(&self) -> u16 {
        self.channels[0].tag
    }

    // ---- radio statistics ----

    fn note_rx(&mut self, now_ms: u64, rssi: i16, snr_q: i16, airtime_ms: u32) {
        self.last_rx = Some((rssi, snr_q, now_ms));
        let sec = (now_ms / 1000) as u32 + 1; // +1 so that 0 means "empty"
        let slot = &mut self.air[(sec % 60) as usize];
        if slot.0 != sec {
            *slot = (sec, 0);
        }
        slot.1 = slot.1.saturating_add(airtime_ms);
    }

    /// Airtime of everything heard in the last minute, 0..=1000 tenths of a percent.
    fn air_load_tenths(&self, now_ms: u64) -> u32 {
        let sec = (now_ms / 1000) as u32 + 1;
        let sum: u64 = self
            .air
            .iter()
            .filter(|(stamp, _)| *stamp != 0 && sec.wrapping_sub(*stamp) < 60)
            .map(|(_, ms)| u64::from(*ms))
            .sum();
        let window = now_ms.clamp(1, 60_000);
        ((sum * 1000) / window).min(1000) as u32
    }

    // ---- watch lists (which channels and regions are active on the air) ----

    fn watch_set(&mut self, csv: &str, is_channel: bool) {
        let mut list: Vec<Watch> = Vec::new();
        for item in csv.split(',') {
            let name = text::normalize_name(item, is_channel, STORE_NAME_MAX);
            if name.is_empty() || list.iter().any(|w| w.name == name) || list.len() == WATCH_MAX {
                continue;
            }
            let (key, hash) = if is_channel {
                let key = channel::channel_key(&name);
                (key, channel::key_hash(&key))
            } else {
                (channel::region_key(&name), 0)
            };
            list.push(Watch {
                name,
                hash,
                key,
                count: 0,
                last_ms: 0,
            });
        }
        let old = if is_channel {
            &self.watch_ch
        } else {
            &self.watch_rg
        };
        for w in &mut list {
            // keep the counters of names we already followed
            if let Some(o) = old.iter().find(|o| o.name == w.name) {
                w.count = o.count;
                w.last_ms = o.last_ms;
            }
        }
        if is_channel {
            self.watch_ch = list;
        } else {
            self.watch_rg = list;
        }
    }

    fn watch_rx(&mut self, packet: &Packet, payload_bytes: &[u8], now_ms: u64) {
        if let Payload::GroupText(g) = &packet.payload {
            let mut hit = false;
            for w in &mut self.watch_ch {
                if w.hash == g.channel_hash {
                    w.count += 1;
                    w.last_ms = now_ms;
                    hit = true;
                }
            }
            if !hit {
                self.other_channel += 1;
            }
        }
        if packet.route_type.is_flood() {
            match packet.transport_codes {
                None => self.unscoped += 1,
                Some(codes) => {
                    let kind = packet.payload.kind();
                    let mut hit = false;
                    for w in &mut self.watch_rg {
                        if derive_transport_code(&w.key, kind, payload_bytes) == codes.primary {
                            w.count += 1;
                            w.last_ms = now_ms;
                            hit = true;
                        }
                    }
                    if !hit {
                        self.scoped_other += 1;
                    }
                }
            }
        }
    }

    // ---- repeater names learned from adverts ----

    fn rep_add(&mut self, public_key: &[u8; 32], name: &str) {
        let mut key = [0u8; 4];
        key.copy_from_slice(&public_key[..4]);
        let name = String::from(text::truncate_bytes(name, 27));
        if let Some(r) = self.reps.iter_mut().find(|r| r.key == key) {
            if r.name != name {
                r.name = name;
            }
            return;
        }
        let entry = RepName { key, name };
        if self.reps.len() < REP_MAX {
            self.reps.push(entry);
            self.rep_next = self.reps.len() % REP_MAX;
        } else {
            self.reps[self.rep_next] = entry;
            self.rep_next = (self.rep_next + 1) % REP_MAX;
        }
    }

    fn rep_known(&self, public_key: &[u8; 32], name: &str) -> bool {
        self.reps
            .iter()
            .any(|r| r.key == public_key[..4] && r.name == text::truncate_bytes(name, 27))
    }

    /// The name of the repeater with this path hash, and how many match.
    fn rep_name(&self, hash: &[u8]) -> (Option<&str>, usize) {
        let mut found = None;
        let mut matches = 0;
        for r in &self.reps {
            if hash.len() <= r.key.len() && r.key[..hash.len()] == *hash {
                if found.is_none() {
                    found = Some(r.name.as_str());
                }
                matches += 1;
            }
        }
        (found, matches)
    }

    // ---- sent-message tracking ----

    fn track_add(&mut self, sig: [u8; 8], id: u32) {
        if self.tracks.len() == TRACKS {
            self.tracks.pop_front();
        }
        self.tracks.push_back((sig, id));
    }

    fn track_find(&self, sig: &[u8; 8]) -> Option<u32> {
        self.tracks.iter().find(|(s, _)| s == sig).map(|(_, id)| *id)
    }

    fn seen_before(&mut self, sig: [u8; 8]) -> bool {
        if self.seen_sigs.contains(&sig) {
            return true;
        }
        if self.seen_sigs.len() == SEEN_SIGS {
            self.seen_sigs.pop_front();
        }
        self.seen_sigs.push_back(sig);
        false
    }

    // ---- receiving ----

    fn on_group_text(
        &mut self,
        packet: &Packet,
        g: &GroupEncryptedPayload,
        sig: [u8; 8],
        now_s: u32,
        snr_q: i16,
    ) {
        let (hops, plen, path) = path_of(packet);
        let snr = snr_q.clamp(-128, 127) as i8;

        // Our own message coming back: a repeater forwarded it.
        if let Some(id) = self.track_find(&sig) {
            self.store.mark(id, STATE_REPEATED, true, hops);
            self.store.echo_add(id, plen, snr, &path);
            return;
        }
        if self.seen_before(sig) {
            return;
        }
        let Some(chan) = self.channels.iter().find(|c| c.hash == g.channel_hash) else {
            return;
        };
        let Some(plain) = channel::decrypt(&chan.key, g.mac, &g.ciphertext) else {
            return;
        };
        if plain.len() < 5 || plain[4] >> 2 != 0 {
            return; // too short, or not plain text
        }
        let body = &plain[5..];
        let end = body.iter().position(|&b| b == 0).unwrap_or(body.len());
        let line = String::from_utf8_lossy(&body[..end]).into_owned();
        let tag = chan.tag;
        self.store.add(NewMsg {
            ts: now_s,
            hops,
            kind: KIND_RECEIVED,
            text: &line,
            tag,
            plen,
            snr,
            path: &path,
        });
    }

    // ---- sending ----

    /// Builds the group packet for `text` on the channel we send on.
    fn prepare_send(&mut self, now_s: u32, text: &str) -> Option<Prepared> {
        // A new timestamp for every packet, so repeaters never drop a resend as a duplicate.
        let ts = now_s.max(self.last_ts.saturating_add(1));
        self.last_ts = ts;
        let chan = &self.channels[0];
        let name = if self.prefs.name.is_empty() {
            "MC7580"
        } else {
            &self.prefs.name
        };
        let line = format!("{name}: {text}");
        let line = String::from(text::truncate_bytes(&line, MAX_TEXT_LEN));
        let mut plain = Vec::with_capacity(5 + line.len());
        plain.extend_from_slice(&ts.to_le_bytes());
        plain.push(0); // plain text, first attempt
        plain.extend_from_slice(line.as_bytes());
        let (mac, ciphertext) = channel::encrypt(&chan.key, &plain)?;
        let payload = Payload::GroupText(GroupEncryptedPayload {
            channel_hash: chan.hash,
            mac,
            ciphertext,
        });
        let payload_bytes = payload.encode().ok()?;
        let (route_type, transport_codes) = match self.scope_key {
            Some(key) => (
                RouteType::TransportFlood,
                Some(TransportCodes::new(derive_transport_code(
                    &key,
                    PayloadKind::GroupText,
                    &payload_bytes,
                ))),
            ),
            None => (RouteType::Flood, None),
        };
        let packet = Packet {
            route_type,
            transport_codes,
            // 2-byte path hashes (up to 32 hops)
            path: RoutePath::Normal(Path::new(HashSize::Two, Vec::new()).ok()?),
            payload,
        };
        let encoded = packet.encode().ok()?;
        Some(Prepared {
            packet: encoded,
            sig: payload_sig(PayloadKind::GroupText, &payload_bytes),
            line,
            tag: chan.tag,
        })
    }

    fn system_note(&mut self, now_s: u32, note: &str) {
        let tag = self.active_tag();
        self.store.add(NewMsg {
            ts: now_s,
            hops: 0,
            kind: KIND_SYSTEM,
            text: note,
            tag,
            plen: 0,
            snr: 0,
            path: &[],
        });
    }

    /// Records a message that was queued for transmission.
    fn register_sent(&mut self, p: &Prepared, text: &str, now_s: u32) {
        let id = self.store.add(NewMsg {
            ts: now_s,
            hops: 0,
            kind: KIND_MINE,
            text: &p.line,
            tag: p.tag,
            plen: 0,
            snr: 0,
            path: &[],
        });
        self.store.echo_init(id);
        self.track_add(p.sig, id);
        self.pending_tx.push_back(id);
        if self.retry.len() == RETRY_SLOTS {
            self.retry.remove(0);
        }
        self.retry.push(RetrySlot {
            id,
            tries: 0,
            waiting: false,
            last_tx_ms: 0,
            text: String::from(text),
            tag: p.tag,
        });
    }
}

/// Hop count, raw path-length byte and the path bytes of a received packet.
fn path_of(packet: &Packet) -> (u8, u8, Vec<u8>) {
    match packet.normal_path() {
        Some(path) => {
            let hops = path.hop_count().min(63) as u8;
            let plen = (path.hash_size().code() << 6) | hops;
            let shown_hops = if packet.route_type.is_direct() { 0 } else { hops };
            (shown_hops, plen, path.bytes().to_vec())
        }
        None => (0, 0, Vec::new()),
    }
}

/// Identifies a payload regardless of the route it took: our own message
/// heard back from a repeater has the same signature as the one we sent, and
/// the same message heard twice is recognised.
fn payload_sig(kind: PayloadKind, payload_bytes: &[u8]) -> [u8; 8] {
    let mut hasher = Sha256::new();
    hasher.update([kind.to_nibble()]);
    hasher.update(payload_bytes);
    let digest = hasher.finalize();
    let mut sig = [0u8; 8];
    sig.copy_from_slice(&digest[..8]);
    sig
}

/// The companion's state, held by the [`AppContext`].
pub struct Companion {
    state: RefCell<State>,
    ap_mode: Cell<bool>,
    scan_due_ms: Cell<Option<u64>>,
}

impl Companion {
    /// Loads the saved settings. `public_key` names the sender when no name is saved.
    pub(super) fn load<S: Storage>(storage: &mut S, public_key: &[u8; 32]) -> Self {
        let mut buffer = alloc::vec![0u8; FILE_BUFFER];
        let mut read = |key: &str| -> Option<String> {
            let len = storage.read(key, &mut buffer).ok()?;
            Some(String::from_utf8_lossy(&buffer[..len]).into_owned())
        };
        let mut prefs = read(PREFS_KEY).map_or_else(Prefs::defaults, |t| Prefs::decode(&t));
        let store_csv = read(STORE_KEY).unwrap_or_default();
        let favs = read(FAVS_KEY).unwrap_or_default();
        if prefs.name.is_empty() {
            prefs.name = format!("Web-{:02x}{:02x}", public_key[0], public_key[1]);
        }
        Self {
            state: RefCell::new(State::new(prefs, store_csv, favs)),
            ap_mode: Cell::new(false),
            scan_due_ms: Cell::new(None),
        }
    }

    pub(super) fn state(&self) -> &RefCell<State> {
        &self.state
    }

    /// Set by the Wi-Fi task while it serves the setup access point.
    pub fn set_ap_mode(&self, enabled: bool) {
        self.ap_mode.set(enabled);
    }

    pub fn ap_mode(&self) -> bool {
        self.ap_mode.get()
    }

    /// Stores the names of the networks found by a scan (strongest first).
    pub fn set_networks(&self, names: Vec<String>) {
        self.state.borrow_mut().nets = names;
    }

    /// Notes web activity (used by the setup access point's idle timer).
    pub fn touch_web(&self, now_ms: u64) {
        self.state.borrow_mut().last_web_ms = now_ms;
    }

    /// Asks the Wi-Fi task for a new network scan (a moment from now, so the
    /// answer to the request still goes out first).
    pub fn request_scan(&self, now_ms: u64) {
        self.scan_due_ms.set(Some(now_ms + 1500));
    }

    /// Whether a requested scan should start now; clears the request.
    pub fn take_scan_request(&self, now_ms: u64) -> bool {
        match self.scan_due_ms.get() {
            Some(due) if now_ms >= due => {
                self.scan_due_ms.set(None);
                true
            }
            _ => false,
        }
    }

    /// Milliseconds since boot of the last request to the web page.
    pub fn last_web_ms(&self) -> u64 {
        self.state.borrow().last_web_ms
    }

    pub fn log(&self, now_ms: u64, args: fmt::Arguments<'_>) {
        self.state.borrow_mut().log(now_ms, args);
    }

    /// Reboots after a short delay, so the reply to the request can still go out.
    pub(super) fn schedule_restart(&self, now_ms: u64) {
        self.state.borrow_mut().restart_at_ms = Some(now_ms + RESTART_DELAY_MS);
    }

    /// Handles one decoded packet from the radio. Nothing is ever forwarded.
    pub(super) async fn on_packet<P: Platform, S: Storage>(
        &self,
        context: &AppContext<P, S>,
        packet: &Packet,
        raw_len: usize,
        rssi: i16,
        snr_q: i16,
        now_ms: u64,
    ) {
        let airtime = context
            .with_config(|config| config.radio().packet_airtime_ms(raw_len))
            .await;
        let now_s = context.platform.now_seconds();
        let Ok(payload_bytes) = packet.payload.encode() else {
            return;
        };
        let kind = packet.payload.kind();
        let sig = payload_sig(kind, &payload_bytes);

        let mut st = self.state.borrow_mut();
        st.note_rx(now_ms, rssi, snr_q, airtime);
        st.log(
            now_ms,
            format_args!("rx {raw_len}B snr {} rssi {rssi}", snr_q / 4),
        );
        match &packet.payload {
            Payload::GroupText(g) => {
                if st.track_find(&sig).is_none() {
                    st.watch_rx(packet, &payload_bytes, now_ms);
                }
                st.on_group_text(packet, g, sig, now_s, snr_q);
            }
            Payload::Advert(advert) => {
                st.watch_rx(packet, &payload_bytes, now_ms);
                let Some(app_data) = &advert.app_data else {
                    return;
                };
                if app_data.node_type != AdvertNodeType::Repeater {
                    return;
                }
                let Some(name) = &app_data.name else {
                    return;
                };
                // Verifying a signature is slow, so only do it for new or renamed repeaters.
                if !st.rep_known(&advert.public_key, name) && advert.verify_signature() {
                    st.rep_add(&advert.public_key, name);
                }
            }
            _ => st.watch_rx(packet, &payload_bytes, now_ms),
        }
    }

    /// Queues a message on the channel we send on.
    pub(super) fn send_text<P: Platform, S: Storage>(
        &self,
        context: &AppContext<P, S>,
        text: &str,
        browser_time: u32,
    ) -> Result<(), &'static str> {
        let now_ms = context.platform.now_millis();
        let mut st = self.state.borrow_mut();
        if browser_time > CLOCK_PLAUSIBLE
            && context.platform.now_seconds() < CLOCK_PLAUSIBLE
            && context.platform.set_wall_clock_if_forward(browser_time)
        {
            st.browser_clock = true;
        }
        let now_s = context.platform.now_seconds();
        let Some(prepared) = st.prepare_send(now_s, text) else {
            st.system_note(now_s, "(versturen mislukt, probeer opnieuw)");
            return Err("versturen mislukt");
        };
        match context.enqueue_outbound(prepared.packet.clone()) {
            Ok(()) => {
                st.log(now_ms, format_args!("tx queued {}B", prepared.packet.len()));
                st.register_sent(&prepared, text, now_s);
                Ok(())
            }
            Err(_) => {
                st.system_note(now_s, "(zendwachtrij vol, probeer opnieuw)");
                Err("zendwachtrij vol")
            }
        }
    }

    /// Runs once a second: delivery states, auto-repeat and scheduled restarts.
    fn tick<P: Platform, S: Storage>(&self, context: &AppContext<P, S>) {
        let now_ms = context.platform.now_millis();
        let now_s = context.platform.now_seconds();
        let sent = context.packets_sent.load(Ordering::Relaxed);
        let mut reboot = false;
        {
            let mut st = self.state.borrow_mut();

            // Packets that really left the radio are ours, in the order we queued them.
            let delta = sent.wrapping_sub(st.sent_seen);
            st.sent_seen = sent;
            for _ in 0..delta.min(16) {
                let Some(id) = st.pending_tx.pop_front() else {
                    break;
                };
                st.store.mark(id, STATE_TRANSMITTED, false, 0);
                if let Some(slot) = st.retry.iter_mut().find(|s| s.id == id) {
                    slot.waiting = true;
                    slot.last_tx_ms = now_ms;
                }
            }

            self.run_retries(&mut st, context, now_ms, now_s);

            if now_ms.saturating_sub(st.last_beat_ms) >= 10_000 {
                st.last_beat_ms = now_ms;
                let count = st.store.count();
                st.log(
                    now_ms,
                    format_args!(
                        "[MC7580] up={}s msgs={} ap={}",
                        now_ms / 1000,
                        count,
                        self.ap_mode.get()
                    ),
                );
            }
            if let Some(at) = st.restart_at_ms
                && now_ms >= at
            {
                reboot = true;
            }
        }
        if reboot {
            context.platform.reboot();
        }
    }

    /// Sends our own message again when no repeater copy was heard.
    fn run_retries<P: Platform, S: Storage>(
        &self,
        st: &mut State,
        context: &AppContext<P, S>,
        now_ms: u64,
        now_s: u32,
    ) {
        let mut i = 0;
        while i < st.retry.len() {
            let (id, tag, waiting, last_tx, tries) = {
                let s = &st.retry[i];
                (s.id, s.tag, s.waiting, s.last_tx_ms, s.tries)
            };
            let done = !st.prefs.auto_retry
                || tag != st.active_tag()
                || st.store.state_of(id) >= STATE_REPEATED;
            if done {
                st.retry.remove(i);
                continue;
            }
            if !waiting || now_ms.saturating_sub(last_tx) < RETRY_AFTER_MS {
                i += 1;
                continue;
            }
            if tries >= RETRY_MAX {
                st.store.set_retry_info(id, tries, 1);
                st.retry.remove(i);
                continue;
            }
            let text = st.retry[i].text.clone();
            let Some(prepared) = st.prepare_send(now_s, &text) else {
                i += 1;
                continue;
            };
            if context.enqueue_outbound(prepared.packet.clone()).is_ok() {
                st.track_add(prepared.sig, id);
                st.pending_tx.push_back(id);
                let slot = &mut st.retry[i];
                slot.tries += 1;
                slot.waiting = false;
                let tries = slot.tries;
                st.store.set_retry_info(id, tries, 0);
                st.log(
                    now_ms,
                    format_args!("[MC7580] auto-repeat {tries}/{RETRY_MAX} for message {id}"),
                );
            }
            i += 1;
        }
    }

    /// Saves the settings file.
    pub(super) async fn save_prefs<P: Platform, S: Storage>(&self, context: &AppContext<P, S>) {
        let data = self.state.borrow().prefs.encode();
        self.write_file(context, PREFS_KEY, data.as_bytes()).await;
    }

    pub(super) async fn write_file<P: Platform, S: Storage>(
        &self,
        context: &AppContext<P, S>,
        key: &str,
        data: &[u8],
    ) {
        let mut storage = context.storage.lock().await;
        if storage.write_atomic(key, data).is_err() {
            warn!("Companion: could not save {}", key);
        }
    }
}

/// The companion's background task: once a second it settles delivery
/// states, resends unrepeated messages and carries out scheduled restarts.
pub async fn background<P: Platform, S: Storage>(context: &AppContext<P, S>) -> ! {
    info!("Companion: started");
    let mut delay = context.platform.delay();
    loop {
        delay.delay_ms(1000).await;
        context.companion.tick(context);
    }
}
