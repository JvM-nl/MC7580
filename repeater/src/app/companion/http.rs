//! The routes of the MC7580 web page and its JSON API. The board's network
//! task parses HTTP and calls [`handle`]; this module knows nothing of sockets.

use super::{
    AP_ADDRESS, Prefs, State, channel, store::KIND_MINE, store::MAX_PATH_BYTES,
    text::{self, form_get, form_u32, json_escape},
};
use crate::{
    VERSION,
    app::{
        AppContext,
        config::{Bandwidth, CodingRate, RadioConfig, SpreadingFactor},
        identity::PrivateKey,
    },
    platform::{Platform, Storage},
};
use alloc::{format, string::String, vec::Vec};
use core::fmt::Write as _;

const WEB_PAGE: &[u8] = include_bytes!("web_page.html");
const ICON_PNG: &[u8] = include_bytes!("icon.png");
const BUILD_EPOCH: &str = env!("MCRS_BUILD_EPOCH");
const MESSAGES_PER_ANSWER: usize = 50;
const LOG_CHUNK: usize = 3072;
const MAX_FAVS_LEN: usize = 3000;
const MAX_STORE_LEN: usize = 300;
const MAX_WATCH_LEN: usize = 900;

pub struct Request<'a> {
    pub post: bool,
    pub path: &'a str,
    pub query: &'a str,
    /// The decoded-as-text body of a POST (urlencoded form data).
    pub body: &'a str,
}

pub enum Body {
    Static(&'static [u8]),
    Owned(Vec<u8>),
}

impl Body {
    pub fn as_slice(&self) -> &[u8] {
        match self {
            Body::Static(s) => s,
            Body::Owned(v) => v,
        }
    }
}

pub struct Response {
    pub status: u16,
    pub content_type: &'static str,
    pub body: Body,
    pub cache: &'static str,
    /// Value of the `X-Pos` header (position in the log).
    pub x_pos: Option<u32>,
    /// Value of the `Location` header.
    pub location: Option<&'static str>,
}

impl Response {
    fn new(status: u16, content_type: &'static str, body: Body) -> Self {
        Self {
            status,
            content_type,
            body,
            cache: "no-store",
            x_pos: None,
            location: None,
        }
    }

    fn text(status: u16, text: &str) -> Self {
        Self::new(
            status,
            "text/plain; charset=utf-8",
            Body::Owned(text.as_bytes().to_vec()),
        )
    }

    fn json(json: String) -> Self {
        Self::new(200, "application/json", Body::Owned(json.into_bytes()))
    }

    fn ok() -> Self {
        Self::text(200, "ok")
    }

    pub fn status_text(&self) -> &'static str {
        match self.status {
            200 => "OK",
            302 => "Found",
            400 => "Bad Request",
            404 => "Not Found",
            429 => "Too Many Requests",
            503 => "Service Unavailable",
            _ => "OK",
        }
    }
}

pub async fn handle<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let c = &context.companion;
    let now_ms = context.platform.now_millis();
    c.state().borrow_mut().last_web_ms = now_ms;

    match (req.post, req.path) {
        (false, "/") => {
            let mut r = Response::new(200, "text/html; charset=utf-8", Body::Static(WEB_PAGE));
            r.cache = "no-store";
            r
        }
        (false, "/icon.png" | "/apple-touch-icon.png" | "/apple-touch-icon-precomposed.png")
        | (false, "/favicon.ico") => {
            let mut r = Response::new(200, "image/png", Body::Static(ICON_PNG));
            r.cache = "public, max-age=86400";
            r
        }
        (false, "/ping") => Response::text(200, "MC7580 ok"),
        (false, "/api/log") => api_log(context, req),
        (true, "/api/cmd") => api_cmd(context, req).await,
        (false, "/api/state") => api_state(context).await,
        (false, "/api/messages") => api_messages(context, req),
        (false, "/api/msg") => api_msg(context, req),
        (true, "/api/id/export") => api_id_export(context).await,
        (true, "/api/id/import") => api_id_import(context, req).await,
        (true, "/api/store") => api_store(context, req).await,
        (true, "/api/switch") => api_switch(context, req).await,
        (false, "/api/seen") => api_seen(context),
        (true, "/api/watch") => api_watch(context, req),
        (false, "/api/favs") => {
            let favs = c.state().borrow().favs.clone();
            Response::json(if favs.is_empty() { String::from("{}") } else { favs })
        }
        (true, "/api/favs") => api_favs_post(context, req).await,
        (true, "/api/retry") => api_retry(context, req).await,
        (true, "/api/send") => api_send(context, req),
        (true, "/api/settings") => api_settings(context, req).await,
        _ => {
            if c.ap_mode() {
                // captive-portal style: every unknown address leads to the page
                let mut r = Response::text(302, "");
                r.location = Some("/");
                r
            } else {
                Response::text(404, "niet gevonden")
            }
        }
    }
}

// ---- number formatting without floats ----

fn push_tenths(out: &mut String, value: i32) {
    let sign = if value < 0 { "-" } else { "" };
    let a = value.unsigned_abs();
    let _ = write!(out, "{sign}{}.{}", a / 10, a % 10);
}

/// Quarter dB to tenths of a dB, rounded half away from zero.
fn snr_tenths(quarters: i32) -> i32 {
    let hundredths = quarters * 25;
    if hundredths >= 0 {
        (hundredths + 5) / 10
    } else {
        -((-hundredths + 5) / 10)
    }
}

fn push_freq(out: &mut String, hz: u32) {
    let _ = write!(out, "{}.{:03}", hz / 1_000_000, (hz % 1_000_000) / 1000);
}

fn push_bandwidth(out: &mut String, hz: u32) {
    let _ = write!(out, "{}.{}", hz / 1000, (hz % 1000) / 100);
}

/// Parses a decimal such as `869.618` into units of `10^-decimals`.
fn parse_scaled(input: &str, decimals: u32) -> Option<u64> {
    let input = input.trim();
    let (whole, frac) = input.split_once('.').unwrap_or((input, ""));
    if whole.is_empty() && frac.is_empty() {
        return None;
    }
    if !whole.bytes().all(|b| b.is_ascii_digit()) || !frac.bytes().all(|b| b.is_ascii_digit()) {
        return None;
    }
    let whole: u64 = if whole.is_empty() { 0 } else { whole.parse().ok()? };
    let mut value = whole.checked_mul(10u64.pow(decimals))?;
    let mut scale = 10u64.pow(decimals);
    for digit in frac.bytes().take(decimals as usize) {
        scale /= 10;
        value = value.checked_add(u64::from(digit - b'0') * scale)?;
    }
    Some(value)
}

// ---- log and console ----

fn api_log<P: Platform, S: Storage>(context: &AppContext<P, S>, req: &Request<'_>) -> Response {
    let after = form_u32(req.query, "after");
    let (text, end) = context.companion.state().borrow().log_since(after, LOG_CHUNK);
    let mut r = Response::text(200, &text);
    r.x_pos = Some(end);
    r
}

async fn api_cmd<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let Some(command) = form_get(req.body, "c") else {
        return Response::text(400, "geen opdracht\n");
    };
    if command.len() > 80 {
        return Response::text(400, "te lang\n");
    }
    Response::text(200, &console(context, &command).await)
}

async fn console<P: Platform, S: Storage>(context: &AppContext<P, S>, command: &str) -> String {
    let command = command.trim().to_ascii_lowercase();
    let now_ms = context.platform.now_millis();
    match command.as_str() {
        "" => String::new(),
        "help" | "?" => String::from(
            "help      deze lijst\nget tx    zendvermogen in dbm\nset tx N  zendvermogen, -9..22 dbm (herstart nodig)\nstatus    overzicht van de node\nscan      zoek wifi-netwerken opnieuw\nwifi      wifi-gegevens\nradio     radio-instellingen en drukte\nmsgs      aantal opgeslagen berichten\nuptime    hoe lang de node draait\nversion   versie\nreboot    node herstarten\nclear     scherm leegmaken\n",
        ),
        "version" => format!("MC7580 {VERSION}, gebouwd {BUILD_EPOCH} (unix)\n"),
        "uptime" => {
            let u = now_ms / 1000;
            format!(
                "{}d {:02}h {:02}m {:02}s\n",
                u / 86400,
                (u / 3600) % 24,
                (u / 60) % 60,
                u % 60
            )
        }
        "msgs" => msgs_line(context),
        "wifi" => wifi_line(context).await,
        "radio" => radio_line(context).await,
        "status" => {
            let (channel, scope) = {
                let st = context.companion.state().borrow();
                (st.prefs.channel.clone(), st.prefs.scope.clone())
            };
            let scope = if scope.is_empty() { "(geen)" } else { scope.as_str() };
            let mut out = format!("MC7580 {VERSION} | kanaal {channel} scope {scope}\n");
            out.push_str(&radio_line(context).await);
            out.push_str(&wifi_line(context).await);
            out.push_str(&msgs_line(context));
            let _ = writeln!(
                out,
                "klok {}",
                if context.platform.clock_synced() {
                    "ntp"
                } else {
                    "niet gesynchroniseerd"
                }
            );
            out
        }
        "reboot" => {
            context.companion.schedule_restart(now_ms);
            String::from("herstart over 1 seconde\n")
        }
        "get tx" => {
            let tx = context.with_config(|c| c.radio().transmit_power_dbm).await;
            format!("tx {tx} dbm\n")
        }
        "scan" => {
            context.companion.request_scan(now_ms);
            String::from("scan gestart; kijk over ongeveer 10 seconden in de lijst (de verbinding valt even weg)\n")
        }
        "get cad" => String::from("cad on (altijd aan in deze firmware)\n"),
        other => {
            if let Some(value) = other.strip_prefix("set tx ") {
                match value.trim().parse::<i32>() {
                    Ok(v) if (-9..=22).contains(&v) => {
                        let saved = context
                            .update_config(|c| c.set_transmit_power_dbm(v))
                            .await;
                        match saved {
                            Ok(()) => format!("tx {v} dbm (bewaard, herstart om toe te passen)\n"),
                            Err(error) => format!("{error}\n"),
                        }
                    }
                    Ok(_) => String::from("tx moet tussen -9 en 22 dbm liggen\n"),
                    Err(_) => String::from("set tx -9..22\n"),
                }
            } else {
                String::from("onbekende opdracht, typ help\n")
            }
        }
    }
}

fn msgs_line<P: Platform, S: Storage>(context: &AppContext<P, S>) -> String {
    let count = context.companion.state().borrow().store.count();
    format!("{count} van {} berichten in het geheugen\n", super::store::MAX_MSGS)
}

async fn wifi_line<P: Platform, S: Storage>(context: &AppContext<P, S>) -> String {
    if context.companion.ap_mode() {
        return format!("access point ssid {} ip {AP_ADDRESS}\n", super::AP_SSID);
    }
    let ssid = context.with_config(|c| String::from(c.wifi().ssid())).await;
    match context.platform.wifi_status().await {
        Some((name, ip, rssi)) => format!(
            "station ssid {name} ip {} rssi {}\n",
            ip.map_or(String::from("-"), |a| format!("{a}")),
            rssi.unwrap_or(0)
        ),
        None => format!("station ssid {ssid} niet verbonden\n"),
    }
}

async fn radio_line<P: Platform, S: Storage>(context: &AppContext<P, S>) -> String {
    let radio = context.with_config(|c| c.radio()).await;
    let now_ms = context.platform.now_millis();
    let (load, last) = {
        let st = context.companion.state().borrow();
        (st.air_load_tenths(now_ms), st.last_rx)
    };
    let mut out = String::new();
    push_freq(&mut out, radio.receive_frequency_hz);
    let _ = write!(
        out,
        " MHz SF{} BW",
        radio.spreading_factor.factor()
    );
    push_bandwidth(&mut out, radio.bandwidth.hz());
    let _ = write!(
        out,
        " CR{}, tx {} dbm, drukte ",
        radio.coding_rate.denominator(),
        radio.transmit_power_dbm
    );
    push_tenths(&mut out, load as i32);
    out.push('%');
    if let Some((rssi, snr_q, _)) = last {
        let _ = write!(out, ", laatste rssi {rssi} snr ");
        push_tenths(&mut out, snr_tenths(i32::from(snr_q)));
    }
    out.push('\n');
    out
}

// ---- state ----

async fn api_state<P: Platform, S: Storage>(context: &AppContext<P, S>) -> Response {
    let c = &context.companion;
    let now_ms = context.platform.now_millis();
    let radio = context.with_config(|c| c.radio()).await;
    let config_ssid = context.with_config(|c| String::from(c.wifi().ssid())).await;
    let ap = c.ap_mode();
    let (ip, wifi_rssi) = if ap {
        (String::from(AP_ADDRESS), 0)
    } else {
        match context.platform.wifi_status().await {
            Some((_, ip, rssi)) => (
                ip.map_or_else(String::new, |a| format!("{a}")),
                rssi.unwrap_or(0),
            ),
            None => (String::new(), 0),
        }
    };
    let public_key = context.public_key().await;
    let now_s = context.platform.now_seconds();
    let ntp = context.platform.clock_synced();

    let (heap_total, heap_free) = context.platform.heap_usage().unwrap_or((0, 0));
    let st = c.state().borrow();
    let mut j = String::with_capacity(768);
    j.push_str("{\"name\":\"");
    json_escape(&mut j, &st.prefs.name);
    j.push_str("\",\"channel\":\"");
    json_escape(&mut j, &st.prefs.channel);
    j.push_str("\",\"scope\":\"");
    json_escape(&mut j, &st.prefs.scope);
    j.push_str("\",\"freq\":");
    push_freq(&mut j, radio.receive_frequency_hz);
    j.push_str(",\"bw\":");
    push_bandwidth(&mut j, radio.bandwidth.hz());
    let _ = write!(
        j,
        ",\"sf\":{},\"cr\":{},\"ssid\":\"",
        radio.spreading_factor.factor(),
        radio.coding_rate.denominator()
    );
    json_escape(&mut j, &config_ssid);
    let _ = write!(
        j,
        "\",\"ap\":{ap},\"ntp\":{ntp},\"t\":{now_s},\"ld\":{},\"wr\":{wifi_rssi},",
        st.air_load_tenths(now_ms)
    );
    if let Some((rssi, snr_q, at_ms)) = st.last_rx {
        let _ = write!(j, "\"lr\":{rssi},\"ls\":");
        push_tenths(&mut j, snr_tenths(i32::from(snr_q)));
        let _ = write!(j, ",\"la\":{},", now_ms.saturating_sub(at_ms) / 1000);
    }
    let _ = write!(
        j,
        "\"id\":\"{:02x}{:02x}{:02x}{:02x}\",\"ip\":\"{ip}\",\"ar\":{},\"up\":{},",
        public_key[0],
        public_key[1],
        public_key[2],
        public_key[3],
        st.prefs.auto_retry,
        now_ms / 1000
    );
    j.push_str("\"gc\":\"");
    json_escape(&mut j, VERSION);
    let _ = write!(
        j,
        "\",\"gb\":{BUILD_EPOCH},\"ht\":{heap_total},\"hf\":{heap_free},\"c1\":0,\"c5\":0,\"c15\":0,\"fw\":0,\"fs\":0,\"k0\":0,\"k1\":0,\"nets\":["
    );
    for (k, name) in st.nets.iter().enumerate() {
        if k > 0 {
            j.push(',');
        }
        j.push('"');
        json_escape(&mut j, name);
        j.push('"');
    }
    j.push_str("]}");
    Response::json(j)
}

// ---- messages ----

fn api_messages<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let after = form_u32(req.query, "after");
    let st = context.companion.state().borrow();
    let mut tag = st.active_tag();
    if let Some(ch) = form_get(req.query, "ch") {
        let name = text::normalize_name(&ch, true, super::CHANNEL_MAX);
        if !name.is_empty() {
            tag = channel::tag_of(&channel::channel_key(&name));
        }
    }
    let ord = st.store.ordered(tag);
    let mut start = 0;
    while start < ord.len() && st.store.at(ord[start]).id <= after {
        start += 1;
    }
    let mut count = ord.len() - start;
    let more = count > MESSAGES_PER_ANSWER;
    count = count.min(MESSAGES_PER_ANSWER);
    let last = if count > 0 {
        st.store.at(ord[start + count - 1]).id
    } else {
        after
    };
    let mut j = String::with_capacity(256 + count * 120);
    let _ = write!(j, "{{\"last\":{last},\"more\":{},\"msgs\":[", u8::from(more));
    for (k, &index) in ord[start..start + count].iter().enumerate() {
        let m = st.store.at(index);
        if k > 0 {
            j.push(',');
        }
        let _ = write!(
            j,
            "{{\"i\":{},\"t\":{},\"h\":{},\"k\":{},\"s\":{},\"n\":{},\"r\":{},\"f\":{},\"x\":\"",
            m.id, m.ts, m.hops, m.kind, m.state, m.echo, m.retries, m.fail
        );
        json_escape(&mut j, &m.text);
        j.push_str("\"}");
    }
    // status updates for our own recent messages
    j.push_str("],\"upd\":[");
    let mut comma = false;
    for &index in &ord[ord.len().saturating_sub(30)..] {
        let m = st.store.at(index);
        if m.kind != KIND_MINE {
            continue;
        }
        if comma {
            j.push(',');
        }
        comma = true;
        let _ = write!(
            j,
            "{{\"i\":{},\"s\":{},\"n\":{},\"r\":{},\"f\":{}}}",
            m.id, m.state, m.echo, m.retries, m.fail
        );
    }
    j.push_str("]}");
    Response::json(j)
}

/// The repeaters on a path as JSON, with names learned from adverts.
fn push_path(out: &mut String, st: &State, plen: u8, path: &[u8]) {
    let hash_size = usize::from(plen >> 6) + 1;
    let mut hops = usize::from(plen & 63);
    if hash_size > 4 || hops * hash_size > MAX_PATH_BYTES || path.len() < hops * hash_size {
        hops = 0;
    }
    out.push('[');
    for i in 0..hops {
        let hash = &path[i * hash_size..(i + 1) * hash_size];
        if i > 0 {
            out.push(',');
        }
        out.push_str("{\"h\":\"");
        text::hex(out, hash);
        out.push('"');
        if let (Some(name), matches) = st.rep_name(hash) {
            out.push_str(",\"n\":\"");
            json_escape(out, name);
            let _ = write!(out, "\",\"a\":{}", u8::from(matches > 1));
        }
        out.push('}');
    }
    out.push(']');
}

fn api_msg<P: Platform, S: Storage>(context: &AppContext<P, S>, req: &Request<'_>) -> Response {
    let id = form_u32(req.query, "i");
    let st = context.companion.state().borrow();
    let Some(m) = st.store.get(id) else {
        return Response::text(404, "bericht niet meer beschikbaar");
    };
    let mut j = String::with_capacity(1200);
    let _ = write!(
        j,
        "{{\"i\":{},\"t\":{},\"k\":{},\"s\":{},\"n\":{},\"h\":{},\"r\":{},\"f\":{},\"snr\":",
        m.id, m.ts, m.kind, m.state, m.echo, m.hops, m.retries, m.fail
    );
    push_tenths(&mut j, snr_tenths(i32::from(m.snr)));
    j.push_str(",\"x\":\"");
    json_escape(&mut j, &m.text);
    j.push_str("\",\"p\":");
    push_path(&mut j, &st, m.plen, &m.path);
    j.push_str(",\"e\":[");
    if m.kind == KIND_MINE
        && let Some(slot) = st.store.echoes_of(id)
    {
        for (k, e) in slot.recs.iter().enumerate() {
            if k > 0 {
                j.push(',');
            }
            let _ = write!(j, "{{\"h\":{},\"snr\":", e.plen & 63);
            push_tenths(&mut j, snr_tenths(i32::from(e.snr)));
            j.push_str(",\"p\":");
            push_path(&mut j, &st, e.plen, &e.path);
            j.push('}');
        }
    }
    j.push_str("]}");
    Response::json(j)
}

// ---- identity ----

async fn api_id_export<P: Platform, S: Storage>(context: &AppContext<P, S>) -> Response {
    let public_key = context.public_key().await;
    let expanded = context
        .with_config(|c| c.private_key().expanded_bytes())
        .await;
    let mut j = String::from("{\"pub\":\"");
    text::hex(&mut j, &public_key);
    j.push_str("\",\"prv\":\"");
    text::hex(&mut j, &expanded);
    j.push_str("\"}");
    Response::json(j)
}

async fn api_id_import<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let key: String = form_get(req.body, "k")
        .unwrap_or_default()
        .chars()
        .filter(|c| !c.is_whitespace())
        .collect();
    if key.len() != 128 {
        return Response::text(400, "een privésleutel heeft 128 hex-tekens");
    }
    if !key.bytes().all(|b| text::hex_val(b).is_some()) {
        return Response::text(400, "alleen hex-tekens (0-9, a-f)");
    }
    let Some(private_key) = PrivateKey::from_hex(&key) else {
        return Response::text(400, "geen geldige MeshCore-privésleutel");
    };
    match context
        .update_config(|c| {
            c.set_private_key(private_key);
            Ok(())
        })
        .await
    {
        Ok(()) => {
            context
                .companion
                .schedule_restart(context.platform.now_millis());
            Response::ok()
        }
        Err(error) => Response::text(400, &format!("{error}")),
    }
}

// ---- channels, favourites, scope ----

async fn api_store<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let csv = form_get(req.body, "ch").unwrap_or_default();
    if csv.len() > MAX_STORE_LEN {
        return Response::text(400, "te lang");
    }
    let changed = {
        let mut st = context.companion.state().borrow_mut();
        if st.store_csv == csv {
            false
        } else {
            st.set_store_csv(&csv);
            st.rebuild_channels();
            true
        }
    };
    if changed {
        context
            .companion
            .write_file(context, super::STORE_KEY, csv.as_bytes())
            .await;
    }
    Response::ok()
}

async fn api_switch<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let has_channel = form_get(req.body, "channel").is_some();
    let has_scope = form_get(req.body, "scopeset").is_some();
    if !has_channel && !has_scope {
        return Response::text(400, "niets te wisselen");
    }
    {
        let mut st = context.companion.state().borrow_mut();
        if has_channel {
            let name = text::normalize_name(
                &form_get(req.body, "channel").unwrap_or_default(),
                true,
                super::CHANNEL_MAX,
            );
            if name.is_empty() {
                return Response::text(400, "ongeldige kanaalnaam");
            }
            st.prefs.channel = name;
        }
        if has_scope {
            st.prefs.scope = text::normalize_name(
                &form_get(req.body, "scope").unwrap_or_default(),
                false,
                super::CHANNEL_MAX,
            );
        }
        st.retry.clear(); // pending resends belong to the old channel
        st.rebuild_channels();
    }
    context.companion.save_prefs(context).await;
    Response::ok()
}

fn api_watch<P: Platform, S: Storage>(context: &AppContext<P, S>, req: &Request<'_>) -> Response {
    let ch = form_get(req.body, "ch").unwrap_or_default();
    let rg = form_get(req.body, "rg").unwrap_or_default();
    if ch.len() > MAX_WATCH_LEN || rg.len() > MAX_WATCH_LEN {
        return Response::text(400, "te lang");
    }
    let mut st = context.companion.state().borrow_mut();
    let channels = format!("{ch},{}", st.prefs.channel);
    let regions = format!("{rg},{}", st.prefs.scope);
    st.watch_set(&channels, true);
    st.watch_set(&regions, false);
    Response::ok()
}

fn api_seen<P: Platform, S: Storage>(context: &AppContext<P, S>) -> Response {
    let now_ms = context.platform.now_millis();
    let st = context.companion.state().borrow();
    let mut j = String::from("{\"ch\":[");
    for (pass, list) in [&st.watch_ch, &st.watch_rg].into_iter().enumerate() {
        if pass == 1 {
            j.push_str("],\"rg\":[");
        }
        for (k, w) in list.iter().enumerate() {
            if k > 0 {
                j.push(',');
            }
            j.push_str("{\"n\":\"");
            json_escape(&mut j, &w.name);
            let ago = if w.count > 0 {
                (now_ms.saturating_sub(w.last_ms) / 1000) as i64
            } else {
                -1
            };
            let _ = write!(j, "\",\"c\":{},\"a\":{ago}}}", w.count);
        }
    }
    let _ = write!(
        j,
        "],\"oc\":{},\"ur\":{},\"sr\":{}}}",
        st.other_channel, st.unscoped, st.scoped_other
    );
    Response::json(j)
}

async fn api_favs_post<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let v = form_get(req.body, "v").unwrap_or_default();
    if v.is_empty() || v.len() > MAX_FAVS_LEN {
        return Response::text(400, "ongeldig");
    }
    context.companion.state().borrow_mut().favs = v.clone();
    context
        .companion
        .write_file(context, super::FAVS_KEY, v.as_bytes())
        .await;
    Response::ok()
}

async fn api_retry<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let on = form_u32(req.body, "on") != 0;
    {
        let mut st = context.companion.state().borrow_mut();
        st.prefs.auto_retry = on;
        if !on {
            st.retry.clear();
        }
    }
    context.companion.save_prefs(context).await;
    Response::ok()
}

fn api_send<P: Platform, S: Storage>(context: &AppContext<P, S>, req: &Request<'_>) -> Response {
    let text = form_get(req.body, "text").unwrap_or_default();
    let text = text.trim();
    if text.is_empty() {
        return Response::text(400, "leeg bericht");
    }
    let browser_time = form_u32(req.body, "t");
    match context.companion.send_text(context, text, browser_time) {
        Ok(()) => Response::ok(),
        Err(message) => Response::text(503, message),
    }
}

// ---- settings ----

async fn api_settings<P: Platform, S: Storage>(
    context: &AppContext<P, S>,
    req: &Request<'_>,
) -> Response {
    let body = req.body;
    let mut prefs: Prefs = context.companion.state().borrow().prefs.clone();

    if let Some(name) = form_get(body, "name") {
        let name = name.replace(':', "");
        let name = text::clean_line(text::truncate_bytes(&name, super::NAME_MAX));
        if !name.is_empty() {
            prefs.name = name;
        }
    }
    if let Some(channel) = form_get(body, "channel") {
        let channel = text::normalize_name(&channel, true, super::CHANNEL_MAX);
        if !channel.is_empty() {
            prefs.channel = channel;
        }
    }
    if form_get(body, "scopeset").is_some() {
        prefs.scope = text::normalize_name(
            &form_get(body, "scope").unwrap_or_default(),
            false,
            super::CHANNEL_MAX,
        );
    }

    let mut radio: RadioConfig = context.with_config(|c| c.radio()).await;
    if let Some(value) = form_get(body, "freq") {
        match parse_scaled(&value, 6) {
            Some(hz) if (400_000_000..=1_000_000_000).contains(&hz) => {
                radio.receive_frequency_hz = hz as u32;
            }
            _ => {}
        }
    }
    if let Some(value) = form_get(body, "bw") {
        match parse_scaled(&value, 3) {
            Some(hz) if (7_000..=600_000).contains(&hz) => match Bandwidth::from_hz(hz as u32) {
                Some(bandwidth) => radio.bandwidth = bandwidth,
                None => return Response::text(400, "ongeldige bandbreedte"),
            },
            _ => {}
        }
    }
    if let Some(sf) = form_get(body, "sf").and_then(|v| v.trim().parse::<u8>().ok())
        && let Some(sf) = SpreadingFactor::from_factor(sf)
    {
        radio.spreading_factor = sf;
    }
    if let Some(cr) = form_get(body, "cr").and_then(|v| v.trim().parse::<u8>().ok())
        && let Some(cr) = CodingRate::from_denominator(cr)
    {
        radio.coding_rate = cr;
    }

    let current_ssid = context.with_config(|c| String::from(c.wifi().ssid())).await;
    let wifi = form_get(body, "ssid").and_then(|ssid| {
        let ssid = String::from(ssid.trim());
        let pass = form_get(body, "pass").unwrap_or_default();
        (ssid != current_ssid || !pass.is_empty()).then_some((ssid, pass))
    });

    let saved = context
        .update_config(|c| {
            c.set_radio(radio)?;
            if let Some((ssid, pass)) = &wifi {
                c.set_wifi_ssid(ssid)?;
                c.set_wifi_password(pass)?;
            }
            Ok(())
        })
        .await;
    if let Err(error) = saved {
        return Response::text(400, &format!("{error}"));
    }

    context.companion.state().borrow_mut().prefs = prefs;
    context.companion.save_prefs(context).await;
    // like the first version: restart to apply radio and wifi settings
    context
        .companion
        .schedule_restart(context.platform.now_millis());
    Response::ok()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn scaled_decimals() {
        assert_eq!(parse_scaled("869.618", 6), Some(869_618_000));
        assert_eq!(parse_scaled("869.6185", 6), Some(869_618_500));
        assert_eq!(parse_scaled("868", 6), Some(868_000_000));
        assert_eq!(parse_scaled("62.5", 3), Some(62_500));
        assert_eq!(parse_scaled("125", 3), Some(125_000));
        assert_eq!(parse_scaled(" 7.8 ", 3), Some(7_800));
        assert_eq!(parse_scaled("1.2345678", 6), Some(1_234_567));
        assert_eq!(parse_scaled("", 3), None);
        assert_eq!(parse_scaled("abc", 3), None);
        assert_eq!(parse_scaled("-1", 3), None);
        assert_eq!(parse_scaled("1,5", 3), None);
    }

    #[test]
    fn number_formatting() {
        let mut s = String::new();
        push_freq(&mut s, 869_618_000);
        assert_eq!(s, "869.618");
        s.clear();
        push_bandwidth(&mut s, 62_500);
        assert_eq!(s, "62.5");
        s.clear();
        push_bandwidth(&mut s, 125_000);
        assert_eq!(s, "125.0");
        s.clear();
        push_tenths(&mut s, -18);
        assert_eq!(s, "-1.8");
        s.clear();
        push_tenths(&mut s, 5);
        assert_eq!(s, "0.5");
        assert_eq!(snr_tenths(7), 18);
        assert_eq!(snr_tenths(-7), -18);
        assert_eq!(snr_tenths(0), 0);
        assert_eq!(snr_tenths(40), 100);
    }
}
