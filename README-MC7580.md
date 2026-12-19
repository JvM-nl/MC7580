# MC7580 in Rust (op basis van MCRS)

Standalone MeshCore-webchat voor de Heltec V3. Geen app of telefoonkoppeling: de
node zet zelf een webpagina neer.

* Eerste start: wifi-netwerk `MC7580-Setup`, open http://192.168.4.1/, vul je wifi in bij Instellingen.
* Daarna: IP-adres staat in je router of in de pagina; geen mDNS.
* Standaard: kanaal `public`, regio `nl`, SF7 CR5, 869,618 MHz, 62,5 kHz.
* Firmware-update: `/update` op de pagina.

## Bouwen (GitHub Actions)
Push naar je eigen fork en draai de workflow "Build MC7580". Artifact `mc7580-heltec-v3`:
`*-merged.bin` voor de eerste keer flashen, `*-upgrade.bin` voor `/update`.

## Opbouw
* `repeater/src/app/companion/` kern: kanalen/crypto, berichtopslag, HTTP-API (`web_page.html` = ongewijzigde MC7580-UI).
* `platform/esp32/src/mc7580.rs` wifi (STA + setup-AP), webserver, OTA.
* `board/heltec_v3_mc7580.rs`, `profiles/mc7580.conf`, feature `companion`.

## Status
Nog niet gecompileerd op de Xtensa-toolchain; verwacht een paar CI-rondes met compilerfouten.
Alleen `text.rs` en `store.rs` zijn lokaal getest.
