//! Wi-Fi and web server of the MC7580 companion.
//!
//! Without a saved network, or when it cannot be reached within a minute, the
//! board opens the access point `MC7580-Setup` (192.168.4.1) with the same web
//! page. With a saved network that fails, the board restarts after five
//! minutes without web activity and tries again.

use crate::{
    EspPlatform, EspStorage,
    heltec::{
        DHCP_PACKET_LEN, OTA_AP_IP, OTA_AP_PREFIX, OTA_DHCP_SERVER_PORT, OTA_HTTP_PORT,
        WifiResources, dhcp_server, ntp_loop,
    },
    ota::{
        INDEX_HTML, content_length, find_header_end, ota_error_body, receive_update,
        write_decimal_response, write_response,
    },
    ota_partitions,
};
use alloc::{boxed::Box, format, string::String, vec, vec::Vec};
use core::{convert::Infallible, cell::Cell, future::{Future, poll_fn}, pin::pin, task::Poll};
use defmt::{error, info, warn};
use embassy_futures::join::join4;
use embassy_time::{Duration, Timer};
use embedded_io_async::Write as _;
use esp_radio::wifi::{
    AuthenticationMethod, Config, ap::AccessPointConfig, scan::ScanConfig, sta::StationConfig,
};
use mcrs_repeater::{
    Platform as _, VERSION,
    app::{
        AppContext,
        companion::{
            AP_SSID,
            http::{self, Request, Response},
        },
    },
};

type Context = AppContext<EspPlatform, EspStorage>;

const STATION_CONNECT_SECONDS: u64 = 60;
const AP_IDLE_REBOOT_MS: u64 = 5 * 60 * 1000;
const WEB_WORKERS: usize = 4;
const HEADER_LEN: usize = 2048;
const MAX_BODY: usize = 8192;
const CHUNK: usize = 1024;

pub async fn wifi_task(wifi: &mut WifiResources, context: &Context) -> ! {
    loop {
        let ssid_set = context
            .with_config(|config| !config.wifi().ssid().is_empty())
            .await;

        if ssid_set {
            match esp_radio::wifi::new(wifi.wifi.reborrow(), Default::default()) {
                Ok((controller, interfaces)) => {
                    context.companion.set_ap_mode(false);
                    run_station(controller, interfaces.station, context).await;
                    // returns only when the network could not be reached
                    warn!("MC7580: network unreachable, opening setup access point");
                }
                Err(error) => {
                    error!("Wi-Fi: device init failed: {}", error);
                    Timer::after_secs(5).await;
                    continue;
                }
            }
        }

        match esp_radio::wifi::new(wifi.wifi.reborrow(), Default::default()) {
            Ok((controller, interfaces)) => {
                context.companion.set_ap_mode(true);
                run_access_point(controller, interfaces.access_point, context, ssid_set).await;
            }
            Err(error) => {
                error!("Wi-Fi: device init failed: {}", error);
                Timer::after_secs(5).await;
            }
        }
    }
}

// ---- network scan ----

fn note(context: &Context, args: core::fmt::Arguments<'_>) {
    context.companion.log(context.platform.now_millis(), args);
}

/// Looks for networks in the neighbourhood for the settings page. The
/// controller must be in a mode with a station for this.
async fn scan_only(controller: &mut esp_radio::wifi::WifiController<'_>, context: &Context) {
    match controller.scan_async(&ScanConfig::default()).await {
        Ok(found) => {
            let mut found: Vec<_> = found.into_iter().collect();
            found.sort_by(|a, b| b.signal_strength.cmp(&a.signal_strength));
            let mut names: Vec<String> = Vec::new();
            for network in found {
                let name = String::from(network.ssid.as_str());
                if !name.is_empty() && !names.contains(&name) {
                    names.push(name);
                }
                if names.len() >= 20 {
                    break;
                }
            }
            info!("Wi-Fi: scan found {} networks", names.len());
            note(context, format_args!("wifi-scan: {} netwerken gevonden", names.len()));
            context.companion.set_networks(names);
        }
        Err(error) => {
            warn!("Wi-Fi: scan failed: {}", error);
            note(context, format_args!("wifi-scan mislukt: {:?}", error));
        }
    }
}

/// Scan from station mode (before connecting).
async fn scan_networks(controller: &mut esp_radio::wifi::WifiController<'_>, context: &Context) {
    if let Err(error) = controller.set_config(&Config::Station(StationConfig::default())) {
        note(context, format_args!("wifi-scan: station starten mislukt: {:?}", error));
        return;
    }
    scan_only(controller, context).await;
}

// ---- station ----

/// Connects to the saved network. Returns only if that fails for a minute;
/// once connected it never returns.
async fn run_station<'a>(
    mut controller: esp_radio::wifi::WifiController<'a>,
    device: esp_radio::wifi::Interface<'a>,
    context: &Context,
) {
    // Exactly the sequence of the repeater firmware, which connects fine: no scan
    // before connecting (a scan can be requested later with the "scan" command).
    if let Err(error) = controller.set_power_saving(esp_radio::wifi::PowerSaveMode::Minimum) {
        warn!("Wi-Fi: power saving setup failed: {}", error);
    }
    let mut resources = Box::new(embassy_net::StackResources::<8>::new());
    let (stack, mut runner) = embassy_net::new(
        device,
        embassy_net::Config::dhcpv4(Default::default()),
        &mut *resources,
        context.platform.now_millis(),
    );
    let mut runner = pin!(runner.run());
    let ever_connected = Cell::new(false);

    let mut worker = pin!(async {
        loop {
            let wifi = context.with_config(|config| config.wifi().clone()).await;
            let ssid = String::from(wifi.ssid());
            let password = String::from(wifi.password());
            let config = StationConfig::default()
                .with_ssid(ssid.as_str())
                .with_password(password.clone())
                .with_auth_method(if password.is_empty() {
                    AuthenticationMethod::None
                } else {
                    AuthenticationMethod::Wpa2Personal
                });
            note(context, format_args!("wifi: verbinden met '{}'", ssid));
            if let Err(error) = controller.set_config(&Config::Station(config)) {
                note(context, format_args!("wifi: instellen mislukt: {:?}", error));
                Timer::after_secs(5).await;
                continue;
            }
            if let Err(error) = controller.connect_async().await {
                warn!("Wi-Fi: station connection failed");
                note(context, format_args!("wifi: verbinden mislukt: {:?}", error));
                Timer::after_secs(5).await;
                continue;
            }
            note(context, format_args!("wifi: verbonden met het netwerk, wacht op IP-adres"));
            let configured = {
                let mut wait_config = pin!(stack.wait_config_up());
                let mut disconnected = pin!(controller.wait_for_disconnect_async());
                poll_fn(|cx| {
                    if wait_config.as_mut().poll(cx).is_ready() {
                        Poll::Ready(true)
                    } else if disconnected.as_mut().poll(cx).is_ready() {
                        Poll::Ready(false)
                    } else {
                        Poll::Pending
                    }
                })
                .await
            };
            if !configured {
                note(context, format_args!("wifi: verbinding verbroken voor er een IP-adres was"));
                let _ = controller.disconnect_async().await;
                Timer::after_secs(5).await;
                continue;
            }
            let ip = stack.config_v4().map(|c| c.address.address());
            context
                .platform
                .set_wifi_status(Some((ssid.clone(), ip)));
            ever_connected.set(true);
            info!("Wi-Fi: connected, address {:?}", ip);
            note(context, format_args!("wifi: IP-adres {:?}", ip));

            let rescan = Cell::new(false);
            {
                let mut web = pin!(serve_web(stack, context));
                let mut ntp = pin!(ntp_loop(stack, context));
                let mut signal = pin!(context.platform.handle_wifi_signal_requests(&controller));
                let mut disconnected = pin!(controller.wait_for_disconnect_async());
                let mut scan_tick = pin!(async {
                    loop {
                        Timer::after_secs(1).await;
                        if context.companion.take_scan_request(context.platform.now_millis()) {
                            rescan.set(true);
                        }
                    }
                });
                poll_fn(|cx| {
                    let _ = signal.as_mut().poll(cx);
                    if let Poll::Ready(never) = web.as_mut().poll(cx) {
                        match never {}
                    }
                    if let Poll::Ready(never) = ntp.as_mut().poll(cx) {
                        match never {}
                    }
                    let _ = scan_tick.as_mut().poll(cx);
                    if rescan.get() {
                        return Poll::Ready(());
                    }
                    let current = stack.config_v4().map(|c| c.address.address());
                    if current != ip || disconnected.as_mut().poll(cx).is_ready() {
                        Poll::Ready(())
                    } else {
                        Poll::Pending
                    }
                })
                .await;
            }
            warn!("Wi-Fi: lost the network; reconnecting");
            let _ = controller.disconnect_async().await;
            context.platform.set_wifi_status(None);
            if rescan.get() {
                rescan.set(false);
                scan_networks(&mut controller, context).await;
            } else {
                Timer::after_secs(5).await;
            }
        }
    });
    let mut deadline = pin!(Timer::after_secs(STATION_CONNECT_SECONDS));
    poll_fn(|cx| {
        let _ = runner.as_mut().poll(cx);
        if let Poll::Ready(never) = worker.as_mut().poll(cx) {
            match never {}
        }
        if !ever_connected.get() && deadline.as_mut().poll(cx).is_ready() {
            Poll::Ready(())
        } else {
            Poll::Pending
        }
    })
    .await;
}

// ---- access point ----

/// Runs the setup access point. Without a saved network it runs for ever;
/// with one, the board restarts after five minutes of inactivity.
async fn run_access_point<'a>(
    mut controller: esp_radio::wifi::WifiController<'a>,
    device: esp_radio::wifi::Interface<'a>,
    context: &Context,
    reboot_when_idle: bool,
) {
    let mut resources = Box::new(embassy_net::StackResources::<6>::new());
    let (stack, mut runner) = embassy_net::new(
        device,
        embassy_net::Config::ipv4_static(embassy_net::StaticConfigV4 {
            address: embassy_net::Ipv4Cidr::new(OTA_AP_IP, OTA_AP_PREFIX),
            gateway: None,
            dns_servers: Default::default(),
        }),
        &mut *resources,
        context.platform.now_millis(),
    );
    let mut runner = pin!(runner.run());

    let mut rx_meta = [embassy_net::udp::PacketMetadata::EMPTY; 1];
    let mut tx_meta = [embassy_net::udp::PacketMetadata::EMPTY; 1];
    let mut rx_buffer = [0u8; 576];
    let mut tx_buffer = [0u8; DHCP_PACKET_LEN];
    let mut dhcp_socket = embassy_net::udp::UdpSocket::new(
        stack,
        &mut rx_meta,
        &mut rx_buffer,
        &mut tx_meta,
        &mut tx_buffer,
    );
    if dhcp_socket.bind(OTA_DHCP_SERVER_PORT).is_err() {
        error!("MC7580: DHCP bind failed");
        Timer::after_secs(5).await;
        return;
    }
    let mut dhcp = pin!(dhcp_server(&dhcp_socket));

    // Access point plus a station, so that scanning stays possible.
    if let Err(error) = controller.set_config(&Config::AccessPointStation(
        StationConfig::default(),
        AccessPointConfig::default()
            .with_ssid(AP_SSID)
            .with_ssid_hidden(false)
            .with_channel(1)
            .with_auth_method(AuthenticationMethod::None)
            .with_max_connections(2),
    )) {
        error!("MC7580: access point start failed: {}", error);
        Timer::after_secs(5).await;
        return;
    }
    info!("MC7580: access point {} on http://{}/", AP_SSID, OTA_AP_IP);
    note(context, format_args!("wifi: setup-accesspoint {} gestart", AP_SSID));
    scan_only(&mut controller, context).await;

    let started_ms = context.platform.now_millis();
    context.companion.touch_web(started_ms);
    let mut web = pin!(serve_web(stack, context));
    let mut idle = pin!(async {
        loop {
            Timer::after_secs(1).await;
            if context.companion.take_scan_request(context.platform.now_millis()) {
                scan_only(&mut controller, context).await;
            }
            if reboot_when_idle {
                let last = context.companion.last_web_ms().max(started_ms);
                if context.platform.now_millis().saturating_sub(last) > AP_IDLE_REBOOT_MS {
                    context.platform.reboot();
                }
            }
        }
    });
    poll_fn(|cx| {
        let _ = runner.as_mut().poll(cx);
        let _ = dhcp.as_mut().poll(cx);
        let _ = idle.as_mut().poll(cx);
        if let Poll::Ready(never) = web.as_mut().poll(cx) {
            match never {}
        }
        Poll::<()>::Pending
    })
    .await;
}

// ---- web server ----

async fn serve_web(stack: embassy_net::Stack<'_>, context: &Context) -> Infallible {
    let (a, _, _, _) = join4(
        web_worker(stack, context),
        web_worker(stack, context),
        web_worker(stack, context),
        web_worker(stack, context),
    )
    .await;
    const _: () = assert!(WEB_WORKERS == 4);
    a
}

async fn web_worker(stack: embassy_net::Stack<'_>, context: &Context) -> Infallible {
    // Buffers on the heap: the stack of the executor is small.
    let mut rx = vec![0u8; 1536];
    let mut tx = vec![0u8; 3072];
    let mut header = vec![0u8; HEADER_LEN];
    loop {
        let mut socket = embassy_net::tcp::TcpSocket::new(stack, &mut rx, &mut tx);
        socket.set_timeout(Some(Duration::from_secs(20)));
        if socket.accept(OTA_HTTP_PORT).await.is_ok() {
            if let Err(()) = handle_connection(context, &mut socket, &mut header).await {
                warn!("MC7580: request failed");
            }
            let _ = socket.flush().await;
        }
        socket.abort();
    }
}

async fn handle_connection(
    context: &Context,
    socket: &mut embassy_net::tcp::TcpSocket<'_>,
    header: &mut [u8],
) -> Result<(), ()> {
    // read the head of the request
    let mut len = 0;
    let body_start = loop {
        if len == header.len() {
            let _ = write_response(socket, "400 Bad Request", "text/plain", b"te lang\n").await;
            return Err(());
        }
        let count = socket.read(&mut header[len..]).await.map_err(|_| ())?;
        if count == 0 {
            return Err(());
        }
        len += count;
        if let Some(end) = find_header_end(&header[..len]) {
            break end;
        }
    };
    let head = &header[..body_start];
    let line_end = head.iter().position(|&b| b == b'\r').unwrap_or(head.len());
    let line = core::str::from_utf8(&head[..line_end]).map_err(|_| ())?;
    let mut parts = line.split(' ');
    let method = parts.next().ok_or(())?;
    let target = parts.next().ok_or(())?;
    let post = method == "POST";
    if !post && method != "GET" {
        let _ = write_response(socket, "400 Bad Request", "text/plain", b"onbekende methode\n")
            .await;
        return Err(());
    }
    let (path, query) = target.split_once('?').unwrap_or((target, ""));
    let content_len = if post { content_length(head).unwrap_or(0) } else { 0 };
    context.companion.touch_web(context.platform.now_millis());

    // firmware update page and upload: not part of the chat API
    match (post, path) {
        (false, "/update") => {
            return write_response(socket, "200 OK", "text/html", INDEX_HTML)
                .await
                .map_err(|_| ());
        }
        (false, "/status") => {
            let status = ota_partitions();
            let body = format!(
                "MC7580 {VERSION}\nGekozen voor volgende start: {}\nVolgende upload-partitie: {}\nCapaciteit: {} bytes\n",
                status.selected,
                status.next.unwrap_or("niet beschikbaar"),
                status.next_size,
            );
            return write_response(socket, "200 OK", "text/plain", body.as_bytes())
                .await
                .map_err(|_| ());
        }
        (true, "/reboot") => {
            let _ = write_response(socket, "200 OK", "text/plain", b"Herstart.\n").await;
            let _ = socket.flush().await;
            context.platform.reboot();
        }
        (true, "/update") => {
            let first = &header[body_start..len];
            return match receive_update(socket, first, content_len).await {
                Ok(bytes) => {
                    let mut out = [0u8; 64];
                    let n = write_decimal_response(
                        &mut out,
                        b"OK - ",
                        bytes,
                        b" bytes geschreven; herstart om te activeren\n",
                    );
                    write_response(socket, "200 OK", "text/plain", &out[..n])
                        .await
                        .map_err(|_| ())
                }
                Err(error) => {
                    let _ = write_response(
                        socket,
                        "400 Bad Request",
                        "text/plain",
                        ota_error_body(error),
                    )
                    .await;
                    Err(())
                }
            };
        }
        _ => {}
    }

    // read the body of a form post
    if content_len > MAX_BODY {
        let _ = write_response(socket, "400 Bad Request", "text/plain", b"te groot\n").await;
        return Err(());
    }
    let mut body: Vec<u8> = Vec::with_capacity(content_len);
    let first = &header[body_start..len];
    body.extend_from_slice(&first[..first.len().min(content_len)]);
    while body.len() < content_len {
        let mut buffer = [0u8; 512];
        let want = (content_len - body.len()).min(buffer.len());
        let count = socket.read(&mut buffer[..want]).await.map_err(|_| ())?;
        if count == 0 {
            return Err(());
        }
        body.extend_from_slice(&buffer[..count]);
    }
    let body = String::from_utf8_lossy(&body);

    let response = http::handle(
        context,
        &Request {
            post,
            path,
            query,
            body: &body,
        },
    )
    .await;
    send(socket, &response).await.map_err(|_| ())
}

async fn send(
    socket: &mut embassy_net::tcp::TcpSocket<'_>,
    response: &Response,
) -> Result<(), embassy_net::tcp::Error> {
    let body = response.body.as_slice();
    let mut head = format!(
        "HTTP/1.1 {} {}\r\nConnection: close\r\nCache-Control: {}\r\nContent-Type: {}\r\nContent-Length: {}\r\n",
        response.status,
        response.status_text(),
        response.cache,
        response.content_type,
        body.len()
    );
    if let Some(pos) = response.x_pos {
        head.push_str(&format!("X-Pos: {pos}\r\n"));
    }
    if let Some(location) = response.location {
        head.push_str(&format!("Location: {location}\r\n"));
    }
    head.push_str("\r\n");
    socket.write_all(head.as_bytes()).await?;
    for chunk in body.chunks(CHUNK) {
        socket.write_all(chunk).await?;
    }
    socket.flush().await
}
