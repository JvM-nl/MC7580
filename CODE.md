# MC7580: de code uitgelegd

**Nederlands** · [English](CODE.en.md)

Dit document legt uit **wat** de code doet, **hoe** het in elkaar zit en **waarom** het zo is gebouwd. Het is bedoeld voor wie de code wil lezen, aanpassen of uitbreiden. Wil je alleen weten hoe je de node gebruikt of flasht? Zie de [README](README.md) en [TECHNISCH.md](TECHNISCH.md).

Regelnummers wisselen per versie. Daarom noem ik functies en constanten bij hun naam: zoek ze met je editor.

- [De grote lijn](#de-grote-lijn)
- [Bestanden en mappen](#bestanden-en-mappen)
- [Hoe de firmware draait: threads en overdracht](#hoe-de-firmware-draait-threads-en-overdracht)
- [Firmware, onderdeel voor onderdeel](#firmware-onderdeel-voor-onderdeel)
- [De reis van een bericht](#de-reis-van-een-bericht)
- [Opslag: wat staat waar](#opslag-wat-staat-waar)
- [De HTTP-routes](#de-http-routes)
- [De webpagina](#de-webpagina)
- [Ontwerpkeuzes: het waarom op een rij](#ontwerpkeuzes-het-waarom-op-een-rij)
- [Zo breid je iets uit](#zo-breid-je-iets-uit)
- [Valkuilen](#valkuilen)

## De grote lijn

MC7580 is één programma op één chip (ESP32-S3 op een Heltec V3) dat drie dingen tegelijk doet:

1. **Radio.** Het praat via LoRa met het MeshCore-netwerk: groepsberichten, privéberichten en adverts ontvangen en versturen.
2. **Webserver.** Het serveert één webpagina en een reeks kleine JSON-routes (`/api/...`) via wifi.
3. **Geheugenbeheer.** Het houdt berichten bij in het werkgeheugen en instellingen, sleutels en gesprekken in flash.

```
  telefoon / laptop                     de node (ESP32-S3)                         de lucht
 ┌──────────────────┐   wifi/HTTP   ┌──────────────────────────┐   LoRa    ┌──────────────┐
 │ webpagina        │◄─────────────►│ webserver (eigen taak)   │           │ andere nodes │
 │ (web_page.h)     │  JSON-routes  │   │ zet "pending_*"      │           │ en repeaters │
 │ localStorage:    │               │   ▼                      │           └──────▲───────┘
 │ geschiedenis,    │               │ loop(): the_mesh.loop()  │◄───────────────┘
 │ lijsten, gelezen │               │ stuurt/ontvangt radio    │
 └──────────────────┘               │ RAM: berichten  Flash: instellingen, sleutels, gesprekken
                                    └──────────────────────────┘
```

De node is bewust **dom en zuinig**: hij bewaart zo weinig mogelijk en de telefoon doet het onthouden. Dat past bij een chip met weinig geheugen, en het houdt je gegevens op je eigen apparaat.

## Bestanden en mappen

| Pad | Wat |
|---|---|
| `app/main.cpp` | Alle firmware van MC7580: configuratie, opslag, de mesh-klasse, de webroutes, het display, de lock, `setup()` en `loop()` |
| `app/web_page.h` | De hele webpagina (HTML, CSS en JavaScript) als één C++ raw string `WEB_PAGE` |
| `app/update_page.h` | De pagina op `/update` (kiezen, uploaden, wachten tot de node terug is) als raw string `UPDATE_PAGE` |
| `app/icon.h` | Het logo (180×180 PNG) als bytes, voor het beginscherm van de telefoon |
| `src/` | De MeshCore-kern (`Mesh`, `Dispatcher`, `Packet`, `Identity`) en `src/helpers/` (onder meer `BaseChatMesh`, de radio-aansturing, `IdentityStore`) |
| `variants/heltec_v3/` | Pinnen en radio-instellingen van de Heltec V3 (`target.h`) |
| `variants/heltec_v4/` | Idem voor de Heltec V4 (niet getest), met de aansturing van de zendversterker uit MeshCore |
| `boards/` | Bordbeschrijving voor PlatformIO (`heltec_v4.json`, uit MeshCore) |
| `lib/ed25519/` | Cryptografie voor sleutels en handtekeningen |
| `arch/esp32/` | Eigen kopie van AsyncElegantOTA (updaten via `/update`) |
| `platformio.ini` | Bouwinstellingen: board, radiopinnen, `-D`-vlaggen, bibliotheken |
| `scripts/gzip-page.py` | Pakt `web_page.h` en `update_page.h` bij het bouwen in met gzip en schrijft `web_page_gz.h` en `update_page_gz.h` in de bouwmap (niet in de repo) |
| `scripts/progname.py` | Zet de bestandsnaam `MC7580` en voegt de git-commit en bouwtijd toe als `GIT_COMMIT` en `BUILD_EPOCH` |
| `scripts/merge-bin.py` | Maakt `MC7580-merged.bin` (bootloader + partities + app in één bestand voor adres `0x0`) |
| `.github/workflows/build.yml` | Bouwt met PlatformIO op GitHub en maakt bij een tag een release |
| `README.md`, `TECHNISCH.md`, `CODE.md` (elk ook als `.en.md`), `docs/` | Documentatie (Nederlands en Engels) en voorbeeldschermen |

De build pakt van `app/` alleen `main.cpp` (zie `build_src_filter` in `platformio.ini`); `icon.h` komt mee via `#include`. De twee pagina's gaan eerst door `scripts/gzip-page.py`: `main.cpp` neemt de ingepakte `web_page_gz.h` en `update_page_gz.h` op, en `web_page.h` zelf wordt dus niet meer meegecompileerd.

**Waarom één bestand voor de pagina?** De pagina staat in het programma zelf (met gzip ingepakt, ongeveer 79 kB in plaats van 266 kB) en wordt direct uit het flashgeheugen verstuurd met `Content-Encoding: gzip`. Geen bestandssysteem, geen losse bestanden die uit de pas kunnen lopen, en geen enkel verzoek naar internet.

## Hoe de firmware draait: threads en overdracht

Dit is het belangrijkste om te begrijpen voordat je iets wijzigt.

Er lopen **twee soorten taken**:

- **`loop()`**: de hoofdtaak. Hij draait `the_mesh.loop()` (radio ontvangen en verzenden), de klok, de CPU-meting, het display en alle "klusjes" hieronder.
- **De webserver** (ESPAsyncWebServer) draait in een eigen taak. Alle route-handlers lopen **na elkaar in die ene taak**, nooit tegelijk met elkaar. Wel lopen ze tegelijk met `loop()`.

### Regel 1: een webroute raakt de mesh niet aan

De mesh-code (`BaseChatMesh`, de contactenlijst, de radio) is niet thread-safe. Daarom doet een route die iets moet laten gebeuren **niets zelf**: hij controleert de invoer, zet de gegevens in een `pending_*`-variabele, zet de vlag aan en antwoordt. `loop()` ziet de vlag, voert het uit en zet de vlag uit.

| Vlag | Gezet door | Uitgevoerd in `loop()` |
|---|---|---|
| `pending_send` + `pending_text` | `/api/send` | groepsbericht versturen, bericht toevoegen, auto-herhaling klaarzetten |
| `pending_conv` + `pc_op/pc_name/pc_key` | `/api/conv` | gesprek toevoegen (`op=1`) of verwijderen (`op=2`) |
| `pending_dm` + `pd_key/pd_text` | `/api/dm` | privébericht versturen (`dmSend`) |
| `pending_adv` | `/api/advert` | eigen advert versturen |
| `pending_card` / `card_ready` | `/api/card` | eigen advert als hex-tekst maken (contactlink); de lus maakt hem, `GET /api/card` geeft hem |
| `pending_switch` + `sw_*` | `/api/switch` | groep of regio wisselen (`applyChannel`) |
| `pending_store` + `store_pending` | `/api/store` | favoriete groepen op de achtergrond beluisteren |
| `pending_key` + `pk_*` | `/api/key` | privésleutel van een groep opslaan of wissen |
| `pending_idimport` + `pending_prv` | `/api/id/import` | identiteit importeren, daarna herstarten |
| `pending_save` + `pending_prefs` | `/api/settings` | instellingen opslaan, daarna herstarten |
| `pending_tx` | console (`set tx`) | zendvermogen instellen (de radio wordt alleen vanuit `loop()` aangeraakt) |
| `restart_at` | `/api/settings`, `/api/id/import` | herstart na 1,5 seconde, zodat het antwoord de telefoon nog bereikt |

Zolang een vlag nog openstaat, antwoordt een route met **429 "even wachten"** (bijvoorbeeld `/api/conv` en `/api/advert`). Zo kan een dubbele tik niets overschrijven.

### Regel 2: gedeelde tabellen zitten achter de mutex `mtx`

Berichten (`msgs`), gesprekken (`convs`), gehoorde adverts (`heard`), repeaternamen (`reps`), de kijklijsten (`wch`, `wrg`) en de sleutels (`key_*`) worden door beide taken gelezen en geschreven. Wie erbij wil, doet eerst `xSemaphoreTake(mtx, portMAX_DELAY)` en daarna `xSemaphoreGive(mtx)`.

Twee afspraken die fouten voorkomen:
- Houd de mutex **kort**. Een route die berichten opsomt, schrijft in een stroom (`AsyncResponseStream`) en laat de mutex los zodra de lijst klaar is.
- Roep nooit iets van de mesh aan terwijl je de mutex vasthoudt als dat zelf ook de mutex neemt. Kijk naar `loop()` bij `pc_op == 2`: daar wordt de mutex even losgelaten vóór `the_mesh.dmForget(...)`.

### Regel 3: flash schrijven gebeurt in `loop()`, niet in de handler, en niet te vaak

Flash slijt en schrijven blokkeert. Daarom zetten handlers alleen een vlag (`reps_dirty`, `convs_dirty`) en schrijft `loop()` later. Repeaternamen worden 10 minuten na de start weggeschreven, daarna hooguit **één keer per uur**, en vóór een herstart. `fileSave()` schrijft bovendien alleen als de inhoud echt anders is.

### Regel 4: de route wordt gekopieerd, niet gedeeld

De contactenlijst hoort bij de mesh-taak. Voor de pagina kopieert `dmTick()` één keer per seconde de geleerde route van elk gesprek naar `conv_path[]` (onder de mutex). `/api/convs` leest die kopie, en komt dus nooit in de contactenlijst zelf.

### Regel 5: de node moet maanden kunnen draaien

- `millis()` begint na 49,7 dagen opnieuw bij 0. Vergelijk daarom altijd een **verschil** (`millis() - begin > duur`). Een vergelijking op teken (`(int32_t)(moment - millis()) > 0`) mag alleen als `moment` nooit ouder dan 24 dagen wordt: daarna lijkt het weer in de toekomst te liggen. Voor de tijd sinds de start is er `upSecs()`.
- `careTick()` ruimt oude momenten op en herstart de node als de radio twee minuten niet luistert, als er een dag lang niets is gehoord (na eerder wel) of als het geheugen een kwartier lang bijna op is. De reden komt na de herstart in het log.
- Hangt `loop()` 30 seconden, dan herstart de taak-watchdog de node.

## Firmware, onderdeel voor onderdeel

### Configuratie en voorkeuren (`WebPrefs`)
`WebPrefs` bevat wifi, naam, groep, regio (scope) en de radio-instellingen. Ze staan in `/webchat_prefs` op de flash. `PREFS_MAGIC` beschermt tegen oude of kapotte bestanden: klopt het getal niet, dan worden de standaardwaarden gebruikt (`setDefaults`). De standaarden komen uit `-D`-vlaggen in `platformio.ini` (frequentie 869,618 MHz, bandbreedte 62,5 kHz, SF7, groep `public`, regio `nl`).

`normName()` maakt van wat iemand typt een geldige groepsnaam: kleine letters, geen spaties, met of zonder `#`.

### Het berichtenarchief (`ChatMsg`, `msgs[200]`)
Alle berichten, van alle groepen en gesprekken, delen **één vaste pool** van `MAX_MSGS` (200) plekken. Geen `malloc`, dus geen geheugenversnippering.

Elk bericht heeft een **tag** (`ch`): de eerste twee bytes van de sleutel van de groep. Voor een gesprek is dat de tag van `"@" + 8 hexcijfers van de sleutel` (`dmTag`). Zo hoort een bericht bij één lijst zonder dat de naam in elk bericht staat.

Is de pool vol, dan kiest `allocSlot` (volgens `dropRank`) steeds het **oudste** bericht van de eerste soort die er is:
1. berichten die een browser al heeft opgehaald (`got`); van elke groep blijven er wel 25 staan (`GRP_KEEP`),
2. berichten van de groep die het verst boven zijn deel zit,
3. privéberichten.

Het deel van een groep volgt uit zijn gewicht: een favoriet telt voor 3, een gewone groep voor 2. De groep met het hoogste aantal per gewicht levert in. Zo houdt een favoriet anderhalf keer zoveel berichten, kan een drukke groep een rustige niet leeg drukken, en gaat wat een stille groep niet gebruikt vanzelf naar de drukke groepen. `cls_gone[]` onthoudt per groep de tijd van het nieuwste ontvangen bericht dat zo verdween (`/api/seen`, veld `g`); ligt die na je leesplek, dan kleurt de pagina het aantal rood (`lost()`). `refreshChannels()` vult de tabel `cls_tag/cls_val` en roept `purgeExcept()` aan, dat berichten van groepen die je niet meer volgt meteen weggooit.

`rgIndex()` bewaart per bericht de naam van de regio waarin het is ontvangen of verstuurd (tabel van 8 namen). Is de tabel vol, dan krijgen berichten van de verdrongen naam "onbekende regio", zodat er nooit een verkeerde naam staat.

### Bezorgstatus en echo's
Een eigen bericht heeft `state`: 0 in de wachtrij, 1 verzonden, 2 teruggehoord via een repeater (of bij een privébericht: bevestigd). `echoes[]` bewaart tot tien gehoorde kopieën van de laatste vijf eigen berichten voor het detailscherm: de eerste vier met hun pad en SNR, de volgende zes alleen met de laatste repeater, het aantal hops en SNR (`copyAdd()`). Van een pad bewaren we overal de laatste 40 bytes (`PATH_KEEP`, 20 hops van 2 bytes); het echte aantal hops blijft bekend, dus de pagina toont de ontbrekende eerste hops als *Geen info beschikbaar*.
Ontvangen berichten krijgen hetzelfde via `rxc[]`: `logRx` (dus vóór het filteren van dubbelen) bewaart per pakkethash tot tien kopieën op dezelfde manier (alleen groeps- en privéberichten, 12 plekken, ongeveer 2,6 kB RAM; pakketten van kanalen die we niet hebben worden nooit gekoppeld en overschrijven alleen niet-gekoppelde plekken, zodat de kopieën van de laatste ongeveer elf getoonde berichten bewaard blijven). Zodra het bericht is opgeslagen koppelt `rxcLink()` de plek aan het bericht-id; `/api/msg` geeft ze als `e` terug, net als bij eigen berichten.

### Auto-herhalen (`RetrySlot`, `retryTick`)
Hoort niemand je bericht terug via een repeater, dan verstuurt de node het opnieuw: maximaal `RETRY_MAX` (3) keer, met `RETRY_SECS` (5) seconden wachten ná elke echte verzending. Het opnieuw versturen krijgt een nieuwe tijdstempel en dus een nieuwe pakket-hash; anders zouden repeaters het als dubbel weggooien. Aan of uit via `retry_prefs.on` (standaard uit; schakelaar in de instellingen).

### Repeaternamen (`reps[48]`)
Elke advert van een repeater levert een naam bij een korte sleutel (4 bytes). Het pad van een bericht bestaat uit zulke hashes, en zo kan de pagina "Utrecht-Noord" tonen in plaats van `a1b2`. Staat in flash (`/repnames`).

### Groepssleutels (`channelKey`)
- `public` heeft een vaste, bekende sleutel (`PUBLIC_PSK`).
- Een groep met een **eigen sleutel** (privé) zoekt die in `key_name/key_val` (flash, `/keys.txt`).
- Elke andere naam krijgt als sleutel de SHA-256 van de naam, zoals bij MeshCore-hashtagkanalen. Daarom kan iedereen die de naam kent meelezen.

### Groepen op de achtergrond beluisteren (`store_*`, `refreshChannels`)
De mesh heeft `MAX_GROUP_CHANNELS` plekken. Plek 0 is de groep waarop je verstuurt; de rest vult `refreshChannels()` met je favorieten (`store_names`, door de pagina aangeleverd). Ontvangst en ontsleuteling gebeuren zo voor meerdere groepen tegelijk, en daarom kan de lijst ongelezen tellers tonen.

### Kijklijsten en "gehoord"-tellers (`Watch`, `watchRx`)
Een node kan een groep waarvan hij de sleutel niet kent niet lezen, maar wel **herkennen**: een groepspakket begint met een hash van één byte van de sleutel. `wch[]` telt per bekende naam hoeveel pakketten daarbij passen; `w_other_ch` telt de rest. Bij regio's werkt het met de transportcode (zie hieronder) in `wrg[]`. De pagina vraagt dit op via `/api/seen` en toont "n berichten gehoord", ook voor groepen die je niet volgt. Het is **tellen, niet meelezen**.

### De ontvangststatistiek (`hs_tab[24]`)
Per repeater twee tellers, bijgehouden in `hopStat()` vanuit `logRx` (dus vóór het filteren van dubbele pakketten): `heard` telt de pakketten die via die repeater bij ons kwamen, `echo` telt de kopieën van onze eigen berichten die hij herhaalde. De repeater is de **laatste** hop van het pad van een flood-pakket, de enige die we echt rechtstreeks horen. Een pakket zonder pad komt rechtstreeks van de zender en telt in `hs_direct`. Directe pakketten (route direct) tellen niet mee: hun pad is de weg die nog te gaan is. Een nieuwe repeater neemt een lege plek of vervangt die met de laagste som. De tellers staan in het RAM en beginnen na een herstart opnieuw. `GET /api/hops` geeft ze met de naam erbij (zoeken in `reps`, zoals `pathJson`); de pagina rekent de procenten uit (`stPoll`). Andere nodes gebruiken een andere pad-hashgrootte, dus dezelfde repeater komt binnen als 1, 2 of 3 bytes en staat dan in meerdere slots. Is de naam bekend, dan geeft de node ook de sleutel (`k`) mee en voegt `stMerge` die rijen samen. Een onbekende repeater kan daardoor nog twee keer voorkomen.

### De RX-log (`rxlog[40]`)
Een ringbuffer met de laatste 40 ontvangen pakketten en hun koptekst-details (type, route, pad, SNR). Dit voedt het scherm RX-log in de console. `rx_seq` telt door; record `n` staat in slot `(n-1) % RX_N`, zodat de pagina precies kan vragen "alles na nummer x".

Voor het opslaan van de RX-log als JSON is er een tweede, optionele buffer (`rxraw`): standaard uit en dan is er niets gereserveerd. `POST /api/rxraw` (`on=1`) reserveert één blok van 16 kB (`rxRawSet`, weigert met 507 als er te weinig geheugen vrij is) en `logRxRaw` bewaart dan elk ontvangen pakket zoals het binnenkwam (`rxRawAdd`): een byte-ring met een index van 160 records, waarbij de oudste plaatsmaken. `GET /api/rxraw?after=` geeft ze terug, hoogstens 20 per keer (`more`). Na een herstart is het weer uit. De pagina verzamelt ze tot 500 en maakt er `[{timestamp, snr, packet}]` van, hetzelfde formaat als de MeshCore-app.

### Kanaalbelasting (`air_ms`, `airAdd`)
Elk ontvangen pakket telt zijn geschatte zendtijd (airtime) op in een emmer per seconde, over de laatste minuut. `airLoadTenths()` maakt daar een percentage van, dat de pagina als dun lijntje onder de statusbalk toont.

### De mesh-klasse `MyMesh` (de kern)
`MyMesh` erft van `BaseChatMesh` (MeshCore) en past gedrag aan met overschreven methoden:

| Methode | Wat en waarom |
|---|---|
| `allowPacketForward` → `false` | De node **herhaalt nooit** pakketten van anderen. Hij is een gebruiker, geen repeater |
| `getAirtimeBudgetFactor`, `getDutyCycleWindowMs` | Zendbudget: in geen enkel uur meer dan 6 minuten zenden (10%, de wettelijke grens). Er kan 33 seconden achter elkaar, daarna komt er per minuut ruim 5 seconden bij |
| `calcRxDelay` | Geen wachttijd, omdat de node toch niet doorstuurt |
| `isAutoAddEnabled` → `false` | Geen automatische contactenlijst; gesprekken beheer je zelf |
| `onDiscoveredContact` | Elke advert komt hier langs: tellen (`adv_all/adv_chat/adv_rep`), repeaternamen onthouden, in `heard[]` zetten, en `dmCatch()` aanroepen voor mensen |
| `onChannelMessageRecv` | Een groepsbericht: de regio bepalen (eigen scope of een naam uit de kijklijst) en met `addMsg` opslaan |
| `onMessageRecv` | Een privébericht (alleen mensen met sleutel zijn te ontsleutelen). Dubbele kopieën worden weggefilterd met `dm_seen[]` (zelfde afzender, tijdstempel en tekst-hash) |
| `processAck` | Een bevestiging van de ander: `dm_out[]` doorzoeken, bericht op "aangekomen" zetten |
| `logTx` | Een pakket heeft de radio echt verlaten: status "verzonden" en de wachttijd voor auto-herhalen start |
| `logRxRaw` | Eerste, ruwe ontvangst: signaalsterkte en airtime bijwerken |
| `logRx` | Elk ontvangen pakket, vóór het filteren op dubbelen: komt het eigen bericht terug, dan heeft een repeater het doorgestuurd (status "teruggehoord"); anders de kijklijsten bijwerken |
| `sendFloodScoped` / `floodOut` | **Alles** wat de node uitzendt gaat als flood met padhashes van `path_hash_bytes` bytes (standaard 2), en met de transportcode van de gekozen regio als er een is |
| `getCADEnabled` | "Luisteren voor zenden" aan of uit (console: `set cad on`) |

**Pakketten volgen (`tracks[16]`, `findTrack`).** Na het versturen onthoudt `trackLast()` de hash van het pakket bij het bericht-id. Zo herkent `logTx` wanneer het pakket de lucht in gaat en `logRx` wanneer een repeater het terugstuurt.

**Regio's (scope).** Een regio is een transportcode die uit de naam wordt afgeleid: de sleutel is de eerste 16 bytes van SHA-256 van `"#" + naam`. Repeaters (MeshCore 1.10 en hoger) laten een pakket met een regiocode alleen door als ze die regio kennen. De node zet de code op elk uitgaand flood-pakket (`applyChannel`, `floodOut`). **Per groep een eigen regio:** `prefs.scope` is de standaardregio (privéberichten, adverts, groepen zonder eigen regio). Daarnaast bewaart een tabel `gs_name[]`/`gs_scope[]` (max 16, bestand `/gscope`) de regio per groep. `groupScope(g)` geeft een **kopie** (`String`) van de regio van een groep, want de tabel kan verschuiven als er een regel verdwijnt; `gsSet`/`gsDel`/`gsFind` onderhouden hem. `applyChannel(kanaal, regio, standaard)` zet de regio van de groep waar je in zit, en `floodOut(pkt, vertraging, groep)` kiest bij elk uitgaand flood-pakket de regio van die groep (zonder groep: de standaardregio). `-` betekent bewust *geen regio*; leeg betekent *de standaardregio gebruiken*. Een antwoord op een binnengekomen flood (ACK en terugpad) gebruikt de regio van dat pakket (`reply_ctx`).

### Privéberichten (`Conv`, `dm*`)
Hier zit het meeste werk. De gedachte: een privébericht heeft de **publieke sleutel** van de ander nodig, en die zit alleen in diens advert.

- `convs[6]` (`CONV_MAX`): naam en sleutel van de mensen met wie je een gesprek hebt, in flash (`/convs`). Een gesprek zonder sleutel (`has_key = 0`) wacht op een advert.
- `heard[64]` (`HEARD_MAX`): alle adverts die de node hoort (mensen, repeaters, kamers, sensoren), alleen in RAM. Zit de lijst vol, dan verdwijnt eerst de oudste **repeater**, zodat mensen het langst blijven.
- `dmCatch()`: komt er een advert van een mens binnen waarvan de naam overeenkomt met een wachtend gesprek, dan neemt de node de sleutel over en bewaart die.
- `dmApplyContacts()`: zet de mensen uit `convs[]` als contact in de mesh (zonder bekende route: `OUT_PATH_UNKNOWN`). Wordt na elke wijziging aangeroepen.
- `dmSend()`: versturen via `sendMessage`. De mesh kiest zelf: heeft hij een geleerde route, dan gaat het bericht direct, anders als flood. Het bericht komt meteen in het archief als "verzonden".
- `dmTick()` (elke `loop()`): komt er binnen de verwachte tijd (+1 seconde) geen bevestiging, dan volgt een nieuwe poging. Met een bekende route zijn dat **vier pogingen**: twee over de route, daarna wist de node de route en gaan er twee als flood weg (de oude route kan verouderd zijn). Zonder route zijn het drie floods. Daarna staat het bericht als mislukt. De pagina toont een herhaalknop (↻); die wist de route meteen en verstuurt **drie floods** (`o.manual`, `o.max = 3`), met pogingnummer `o.base + o.n` (`base` = het aantal herhalingen tot dan toe plus één). De pauze groeit: `(est + dm_wait_extra) × (1 + 0,5 × n)`. De wachttijd van een flood houdt rekening met de afstand: `floodWait()` neemt de lengte van de laatst geleerde route (`conv_hops[]`, ook nadat die gewist is), of anders het aantal hops van de laatste advert (`heard[].hops`), en rekent dezelfde formule als bij een direct pad. Met pogingnummer 0 zou het pakket bit voor bit gelijk zijn aan het eerste, en elke repeater die dat zag, gooit het weg (`wasSeen`, 160 hashes over type en inhoud). Boven 3 zit het nummer in een extra staartbyte (`composeMsgPacket`); is de tekst daarvoor te lang, dan valt `dmSend` terug op `att & 3`.
- `onPeerDataRecv()`: een privébericht dat als flood binnenkomt, krijgt zijn bevestiging (ACK en terugpad) in **dezelfde regio**; kwam het zonder regio, dan gaat het antwoord zonder regio. Zo gaat een bevestiging niet verloren als beide nodes een andere standaardregio hebben. Alles wat de node zelf als privébericht of advert verstuurt, gaat met de standaardregio (`prefs.scope`); een groepsbericht met de regio van die groep (`gs_*`, bestand `/gscope`).
- `dm_out[4]` (`DM_OUT_MAX`): de berichten die op een bevestiging wachten. Zijn alle plekken bezet, dan geeft de oudste het op.
- `sendAdvert()`: eigen advert als flood (met de gekozen regio). Er zit **geen locatie** in, alleen naam en publieke sleutel.

Berichten van privégesprekken staan alleen in RAM op de node. De telefoon houdt ze bij (de nieuwste 120 per gesprek).

### Pad-hashgrootte (`path_hash_bytes`)
Het aantal bytes per repeater in het pad van een flood: 1, 2 of 3. `PATH_HASH_BYTES` (2) is alleen de standaard. De waarde staat in `/pathhash` (twee bytes: een vaste markering en de waarde) en is een eigen bestand, zodat het wijzigen van `WebPrefs` niet het wifi-wachtwoord wist. `floodOut` geeft de waarde aan `sendFlood`; de Mesh-klasse weigert alles buiten 1 tot 3. `POST /api/hash` met `v=1|2|3` zet hem, `GET /api/state` geeft hem terug als `ph`. De ping naar een repeater is een trace-pakket en heeft zijn eigen grootte (`rpt_psz`).

### Repeaters beheren (`rpt_*`, `rptTick`)
De node doet voor de pagina wat de officiële MeshCore-app voor een repeater doet. Alles volgt **regel 1**: de webroute zet een vlag, `loop()` roept `the_mesh.rptTick()` aan en praat met de mesh.

- **Aanvraag.** `POST /api/rpt` met `op` = `ping`, `login`, `status`, `cmd` of `nb`, de sleutel van de repeater (`k`, 64 hex), een argument (`a`) en een eventuele route (`v`, 2 tot 8 hex-tekens: 1 tot 4 repeaters). Er loopt hooguit één aanvraag tegelijk; is er nog één bezig, dan antwoordt de route met 409 en een foutmelding. De pagina kiest in de praktijk één repeater als route; de firmware accepteert er tot vier.
- **Antwoord.** De pagina vraagt `GET /api/rpt` tot `st` 2 (antwoord) of 3 (mislukt) is. Een antwoord heeft de soort (`op`), de repeater (`k`, 8 hex) en bijvoorbeeld de statuswaarden (`s`, met `ev` voor de meldingen), de buren (`nb`, `tot`) of de tekst van een opdracht (`txt`). De pagina kijkt eerst na 350 ms en daarna elke 500 ms.
- **Eén repeater als contact.** `rptTick` maakt van de repeater tijdelijk een contact (`ADV_TYPE_REPEATER`, zonder pad). Een andere repeater vervangt hem. Zo gebruiken we de `sendLogin`, `sendRequest` en `sendCommandData` van `BaseChatMesh`, en neemt de mesh de afhandeling van versleuteling, ACK's en pad over.
- **Inloggen volgt vanzelf.** Vraagt de pagina status of buren en is de node niet ingelogd, dan stuurt `rptTick` eerst een login (`rpt_chain` onthoudt wat daarna moet) en daarna de vraag.
- **Pad bewaren.** Het geleerde pad blijft in het contact staan, dus na het eerste antwoord gaat alles direct. Een handmatige route (`rpt_via`, 1 byte per hop) wordt bij een volgende aanvraag zonder route weer gewist (`rpt_via_set`). Komt er geen antwoord (`rpt_deadline`, gezet met `rptBudget`: login via flood 40 s, direct max(2,5×schatting, 5 s plus 5 s per hop) tot 40 s, status en buren 40 s, `cmd` max(10 s, 2×schatting) tot 40 s; een ping blijft schatting plus 4 s), dan wist `rptTick` het geleerde pad. Binnen het budget stuurt `rptTick` de vraag opnieuw (`rptSendReq`; `rptGap` geeft de tussentijd, `rpt_sends` telt: login hooguit 2, status en buren via flood hooguit 2, direct hooguit 8). `rpt_tags` onthoudt de tags van alle pogingen, zodat een laat antwoord op een eerdere poging ook telt (`rptTagOk`). Was er een pad, dan volgt na een pauze van 1 tot 3 s (`rpt_hold`) één nieuwe poging als flood (`rpt_retried`); een `cmd` wordt nooit herhaald. Blijft ook die stil, dan zet `rptTick` `rpt_logged` uit en, als we ingelogd waren, `rpt_lo`.
- **Wat de node weet.** `rpt_logged` en `rpt_lkey` onthouden bij welke repeater we zijn ingelogd. Na een eigen herstart of een time-out zijn ze weg. Dat is bedoeld: de repeater onthoudt het inloggen alleen in zijn werkgeheugen. `rpt_role` is de rol uit het login-antwoord. `GET /api/rpt` geeft de sessie die de node echt heeft als `lk` (eerste 4 bytes van de sleutel, 8 hex) en `lr` (rol), zodra `rpt_logged` waar is; bij een mislukte aanvraag (`st` 3) staan ook `lo` (1: de node is uitgelogd) en `ntp` (false: klok niet gesynchroniseerd) in het antwoord. Een `cmd` gaat alleen weg bij `rpt_role` van 2 of hoger; anders mislukt hij direct met *eerst inloggen als beheerder*, waarop de pagina zelf opnieuw inlogt. `POST /api/rptout` zet `rpt_logged` uit (409 als er een aanvraag loopt); het bewaarde wachtwoord blijft.
- **Beheerderswachtwoord op de node.** `/rppw` bevat regels `<64 hex sleutel> <wachtwoord>` (maximaal 8, platte tekst), alleen als de gebruiker *Bewaar op je node* kiest. `POST /api/rptpw` bewaart, of wist met een leeg `pw`; `GET /api/rptpw` geeft alleen de eerste 8 tekens van de sleutels die er een hebben, nooit een wachtwoord. Een `POST /api/rpt` met `op=login` en `s=1` laat de node het bewaarde wachtwoord zelf ophalen (`rpPwGet`); is er geen, dan antwoordt hij 409. De pagina logt daarmee vanzelf weer in als een repeater ons is vergeten.
- **Antwoordlimiet.** Een antwoord op een opdracht past in één pakket (ongeveer 160 tekens). Buren komen in stukken van `RPT_NB_PAGE` (6), tot `RPT_NB_MAX` (16).
- **Console.** `rptCmd` is de bijbehorende console-opdracht `rpt`, bedoeld voor onderzoek.

### Netwerk, klok en display
- `startWifi()`: probeert je wifi (20 seconden). Lukt dat niet en was het netwerk wel te horen, dan volgen in `wifiOtherWays()` twee pogingen van 15 seconden: alleen WPA2 (PMF uit, dus ook geen WPA3) en alleen WPA2 met 11 dBm. `wifi_way` onthoudt tot de herstart wat werkte. Bij die twee staat het automatisch herverbinden van de driver uit, want dat schrijft de instellingen opnieuw en zet PMF weer aan; `fbTick()` doet het dan elke 20 seconden met `wifiGo()`. Lukt niets, dan start de node de open toegangspunt `MC7580-Setup` voor de eerste instelling. Staat er een wifi-naam in en is er 5 minuten niemand op de setuppagina geweest, dan herstart de node om opnieuw te proberen (bijvoorbeeld na een stroomuitval waarbij de router nog opstart). Staat inloggen aan, dan start de node bij een mislukte start in plaats daarvan het noodnetwerk (zie `fbTick()`).
- `fbTick()` / `fbStart()` / `fbStop()`: noodnetwerk `MC7580` (open, alleen met inlogwachtwoord). Na 60 s zonder wifi: modus AP+STA, automatisch opnieuw verbinden uit. Elke 120 s een asynchrone scan, alleen als er geen telefoon op het noodnetwerk zit; wordt de opgeslagen wifi gezien dan `WiFi.begin()`, en bij verbinding gaat het noodnetwerk uit (NTP en mDNS opnieuw). Zonder inlogwachtwoord stopt het noodnetwerk. `ap_mode` (setupnetwerk) blijft apart; het "ap"-veld in `/api/state` blijft daaraan gekoppeld.
- `WiFi.setSleep(false)`: geen wifi-slaapstand, zodat de pagina direct antwoordt.
- De klok komt van NTP (`ntppool1.time.nl`, enz.; `ntpStart()`). `ntp_ok` wordt alleen gezet als een NTP-server echt antwoordt (terugroepfunctie van SNTP, `ntp_got`), niet omdat de systeemklok gevuld is: die krijgt bij het opstarten al een begindatum. Lukt het niet, dan vraagt `ntpStart()` steeds de volgende server uit `ntpName()` (time.nl, de router, pool.ntp.org), de eerste ronde om de 20 seconden en daarna elke 5 minuten; `ntpWhy()` zet na die ronde de reden in het log. Tot die tijd zet de pagina de klok op de tijd van de telefoon: via `/api/time` (`pending_set_time`) en bij het versturen (`pending_browser_time`).
- OLED (128×64): toont de naam, het wifi-netwerk en het IP-adres, zo lang als `oled_secs` (`set screen`, standaard 30 seconden, 0 = altijd aan). De tijd telt vanaf het einde van `setup()`, dus als de wifi-start klaar is. De PRG-knop wekt hem weer. Alleen opnieuw tekenen als er iets verandert (`oled_key`), om flikkeren en I²C-verkeer te sparen.

### Beveiliging van de webkant
- **`host_name` / `hostNorm()` / `hostLoad()` / `hostSave()`**: de hostnaam van de node op het netwerk (`<naam>.local`). Staat in een eigen bestand `/hostname` (leeg of weg = `mc7580`), zodat de opgeslagen instellingen niet veranderen. `hostNorm` laat alleen `a-z`, `0-9` en `-` over. Gebruikt door `WiFi.setHostname`, `MDNS.begin` en het OLED-scherm; de pagina zet hem met de rest van de instellingen en hij werkt na het herstarten. Een naam zonder punt of met `.local` slaagt in `crossSite()`.
- **`crossSite()` / `denyCross()`**: een pagina op internet zou je browser kunnen laten sturen naar `http://mc7580.local`. Verzoeken die van een andere site komen (`Sec-Fetch-Site`), met een vreemde `Origin`, of met een hostnaam die niet de node zelf is (tegen DNS-rebinding), worden geweigerd. Geldig zijn een IP-adres, `mc7580.local` of een naam zonder punt. Voor de schrijfroutes staat dit altijd aan. De leesroutes met berichten en gesprekken (`/api/messages`, `/api/msg`, `/api/convs`, `/api/adverts`) gaan door `denyRead()`, dat de controle alleen toepast als je `set crosssite on` in de console hebt gezet (`cross_read`, standaard uit, bewaard als derde byte van `/radiox`). Dat is een keuze omdat een hostnaam met een punt dan ook het lezen blokkeert; een IP-adres en `mc7580.local` werken altijd.
- **De lock** (`lock_on`, `isLocked`, `denyLocked`): vergrendeld laat de node alleen nog lezen, versturen en wisselen tussen bekende groepen en regio's toe. Het wachtwoord staat alleen als hash (SHA-256 met een voorvoegsel) in `/lock`. Een foute poging vertraagt 3 seconden (`lock_cool`). Ontgrendeld blijft 10 minuten geldig en wordt bij gebruik verlengd. Uitleg voor gebruikers staat in [TECHNISCH.md](TECHNISCH.md#toegang-en-vergrendelen).
- **`denyHeap(r)`**: zakt het vrije geheugen onder de 30 kB, dan weigeren de grotere routes met 503 in plaats van de node te laten vastlopen.
- **`sendFresh(r, type, tekst)`**: een antwoord dat de browser nooit mag bewaren (`Cache-Control: no-store`), voor sleutels, logins en de console.
- **Sleutels verlaten de node niet ongevraagd**: `/api/state` toont alleen de *namen* van privégroepen. Een groepssleutel opvragen (`/api/keyget`) of je identiteit exporteren (`/api/id/export`) zijn aparte POST-routes die achter de lock zitten.

### CPU-meting (`cpuTick`)
De ESP32-S3 heeft twee kernen. Een **idle-hook** telt hoe vaak de idle-taak draait; hoe minder, hoe drukker de kern. Een hook die "blijf draaien" vraagt houdt de kern wakker, dus dat staat maar 0,1 seconde per 5 seconden aan. Het 100%-referentiepunt wordt bij het opstarten gemeten en groeit mee met de hoogste idle-snelheid van de laatste vijf minuten, zodat een te lage start zichzelf corrigeert. De gemiddelden over 1, 5 en 15 minuten werken als de load averages op Linux. Dit bepaalt hoe vol de CPU-balkjes in de instellingen zijn.

### De console (`runCmd`)
De opdrachten (`help`, `advert`, `get`/`set`, `version`, `uptime`, `heap`, `flash`, `cpu`, `wifi`, `radio`, `msgs`, `status`, `reboot`, `settings.lock`/`unlock`, `get`/`set crosssite`, `get`/`set radio.rxgain`, op de V4 ook `radio.fem.rxgain`) zijn gewone tekstvergelijkingen. Wijzigende opdrachten (`set`, `reboot`) werken niet als de node vergrendeld is. De uitvoer komt in een ringbuffer (`LogPrint`, 6 kB) die tegelijk naar de seriële poort gaat; de pagina leest hem af via `/api/log?pos=`.

### `setup()` en `loop()` in volgorde
`setup()`: idle-hooks en CPU-ijking, mutex aanmaken, bord en radio starten, SPIFFS koppelen, alles inlezen (`loadPrefs`, `loadReps`, `loadConvs`, `loadRetryPrefs`, `loadStore`, `loadKeys`, `loadLock`), de mesh starten en gesprekken als contacten zetten, radio-instellingen toepassen, kijklijsten vullen, display en wifi starten, routes aanmelden.

`loop()` per ronde, in deze volgorde: mesh en klok, CPU en display, accu en temperatuur (elke 10 seconden), statusregel in het log (elke minuut), repeaternamen wegschrijven (na 10 minuten, daarna hooguit elk uur, en vóór een herstart), daarna de **pending-klusjes** (versturen, gesprekken, privébericht, advert), `dmTick()`, opslaan van gesprekken, `retryTick()`, zendvermogen, groep/regio wisselen, favorieten, privésleutels, identiteit importeren, instellingen opslaan, eventueel herstarten, wifi-herstel en NTP. De `delay(1)` aan het begin geeft de wifi-taken en de idle-taak lucht; een LoRa-pakket duurt toch tientallen milliseconden.

## De reis van een bericht

### Een groepsbericht versturen
1. Je tikt op verstuur. De pagina doet `POST /api/send` met de tekst en haar eigen tijd.
2. De route controleert de lengte en zet `pending_send`. (De tijd van de telefoon wordt alleen gebruikt als er geen NTP-klok is.)
3. `loop()` roept `the_mesh.sendText()` aan: de tekst wordt ingepakt met je naam (`naam: tekst`), versleuteld met de groepssleutel en als flood (met regiocode) in de wachtrij gezet.
4. Het bericht komt als `kind 1` (eigen bericht) in het archief. `trackLast()` koppelt de pakket-hash eraan en `retryAdd()` zet de auto-herhaling klaar.
5. `logTx` zet de status op **verzonden** (✓). Hoort de node het pakket daarna terug van een repeater, dan zet `logRx` het op **gehoord via repeater** en telt de echo's.
6. De pagina haalt dit binnen bij de volgende poll (`upd` in `/api/messages`).

### Een groepsbericht ontvangen
Radio → `logRxRaw` (signaal) → `logRx` (RX-log, kijklijsten) → de mesh ontsleutelt met de bekende groepssleutels → `onChannelMessageRecv` → `addMsg` (met regio en pad) → de pagina haalt het binnen bij de volgende poll.

### Een privébericht
1. Beide kanten hebben elkaars advert nodig. Bij "Nieuw bericht" kies je iemand uit de gehoorde adverts ("Chat"), of je tikt op "Chat" bij "nog geen advert" en de node wacht tot die advert binnenkomt (`dmCatch`). Kent de pagina de sleutel al, bijvoorbeeld omdat je naam en sleutel zelf invulde, dan gaat `dmStart` direct met `op=add` en `k=` naar `/api/conv`.
2. De pagina stuurt ook je eigen advert, hooguit één keer per minuut, zodat de ander jou ook kan vinden.
3. Versturen: `POST /api/dm` → `pending_dm` → `dmSend` → `sendMessage`.
4. De ander stuurt een bevestiging. `processAck` zet het bericht op **aangekomen** (✓✓). Zonder bevestiging volgen `dmTick`-pogingen: eerst over de route, daarna als flood.
5. Wat er over de lucht gaat (tijdstip, pogingnummer, ACK-hash, dubbele pakketten, regio) staat in `TECHNISCH.md`, onder *Privéberichten onder de motorkap*. Er is geen bericht-id: `DmOut.id` is het lokale nummer van de bubbel, `DmOut.ts` het tijdstip dat in alle pogingen gelijk blijft, `DmOut.acks[]` de verwachte ACK per poging.

## Opslag: wat staat waar

| Gegeven | Plek | Bestand of sleutel | Overleeft herstart? |
|---|---|---|---|
| Instellingen (wifi, naam, groep, regio, radio) | Node, flash | `/webchat_prefs` | ja |
| Identiteit (privésleutel) | Node, flash | `/identity` | ja |
| Gesprekken (naam + publieke sleutel, max 6) | Node, flash | `/convs` | ja |
| Repeaternamen (max 48) | Node, flash | `/repnames` | ja |
| Beheerderswachtwoorden van repeaters (max 8, alleen als de gebruiker het kiest) | Node, flash | `/rppw` | ja |
| Privésleutels van groepen (max 8) | Node, flash | `/keys.txt` | ja |
| Favoriete groepen die meeluisteren | Node, flash | `/storech` | ja |
| Vergrendeling (alleen een hash) | Node, flash | `/lock` | ja |
| Inlogwachtwoord (alleen een hash; het bestand bestaat = inloggen aan) en de sleutels van ingelogde telefoons (4 × 16 bytes) | Node, flash | `/loginpw`, `/sess` | ja |
| Auto-herhalen aan/uit | Node, flash | `/retry` | ja |
| Pad-hashgrootte (1 tot 3) | Node, flash | `/pathhash` (2 bytes) | ja |
| Hoe lang het schermpje aan blijft (seconden, 0 = altijd) | Node, flash | `/screen` (3 bytes) | ja |
| Radio-extra's (zendvermogen, CAD, `crosssite`, versterking: `radio.rxgain`, V4: `radio.fem.rxgain`) | Node, flash | `/radiox` (5 bytes) | ja |
| Favorieten (groepen) en je eigen lijst met regio's | Node, flash | `/favs.json` | ja |
| Regio per groep (`gs_name`/`gs_scope`, max `GS_MAX` = 16) | Node, flash | `/gscope` | ja |
| Push (ntfy): server en topic; stand per groep of gesprek | Node, flash | `/ntfy`, `/ntfyg` | ja |
| Berichten (max 200) | Node, RAM | `msgs[]` | **nee** |
| Gehoorde adverts (max 64) | Node, RAM | `heard[]` | **nee** |
| Gelezen-markering, favorieten, aliassen, geschiedenis | Telefoon | `localStorage` | ja, in die browser |

Alle bestanden van de node zelf gaan via `fileSave()`: eerst een volledige kopie (`naam~`, dan `naam!`), daarna pas het oude bestand weg. Valt de stroom uit, dan maakt `fileRestore()` het bij het opstarten af. Een bestand dat hetzelfde blijft, wordt niet geschreven. De identiteit (`/identity`) slaat MeshCore zelf op.

**localStorage-sleutels op de telefoon**

| Sleutel | Inhoud |
|---|---|
| `dwst.h.<groep>` | geschiedenis van een groep of gesprek: de nieuwste 120 berichten, bij eigen berichten ook de laatst bekende stand (vinkjes) |
| `dwst_rm` | waar je bent gebleven met lezen, per groep (tijd van het laatste gelezen bericht) |
| `dwst_rd` | tellerstand per groep op het moment dat je keek, voor de "nieuw"-tellers |
| `dwst_dmr` | idem voor privéberichten |
| `dwst_favs` | kopie van de favorieten (groepen en regio's, wat je toevoegde en uitzette); de node bewaart ze ook in `/favs.json` |
| `dwst_hd` | de lijst van namen die ooit zijn gehoord (hooguit 12 per soort; vol = de langst niet gehoorde gaat eruit). Staat alleen op de telefoon, nooit in het flashgeheugen van de node |
| `dwst_names` | recente afzenders voor de `@`-suggesties |
| `dwst_adv`, `dwst_advx`, `dwst_advz` | gehoorde adverts (max 400), wat je hebt verwijderd en wanneer je alles wiste |
| `dwst_alias` | namen die je zelf aan mensen gaf |
| `dwst_rpt` | repeaterbeheer aan of uit |
| `dwst_rpo` | je eigen repeaters: korte sleutel → naam (nooit een wachtwoord) |
| `dwst_rpv` | gekozen route per repeater |
| `dwst_ntf` | meldingen aan of uit |
| `dwst_ntm` | groepen waarvoor meldingen uit staan (lijst van namen, hooguit 50) |
| `dwst_xp` | Expert aan of uit |
| `dwst_cs` | welke groepen in Instellingen openstaan (naam → 1); standaard zijn alle dicht |

De voorvoegsels `dwst` stammen van de oude naam van het project. Ze zijn bewust niet veranderd, want anders zou iedereen bij een update zijn geschiedenis kwijtraken.

## De HTTP-routes

Alles wat de pagina nodig heeft. Alle POST-routes gaan door `denyCross`. Wat instellingen, sleutels of de firmware wijzigt (`retry`, `store`, `key`, `keyget`, `id/export`, `id/import`, `settings`, `conv`) gaat ook door `denyLocked`. Berichten lezen en versturen, adverts versturen, wisselen tussen bekende groepen en regio's (`switch`, `favs`) en de console (waarin de wijzigende opdrachten zelf op de lock letten) blijven open voor een vergrendelde node.

| Route | Wat |
|---|---|
| `GET /` | De pagina, met gzip. Met `ETag` (bouwdatum), zodat de browser hem bewaart en de node bij een gelijke versie met 304 antwoordt |
| `GET /icon.png`, `/apple-touch-icon*.png`, `/favicon.ico` | Het logo |
| `GET /ping` | Kleine test of de node bereikbaar is |
| `GET /api/state` | Naam, groep, regio, radio, wifi, klok, belasting, versie, geheugen (`ht` totaal, `hf` vrij, `hm` laagste vrije hoeveelheid sinds de start), `ph` pad-hashgrootte, `wf` waarom de wifi niet lukt (alleen op het eigen of noodnetwerk: 1 niet gevonden, 2 geweigerd, 3 anders), `tc` chiptemperatuur (tienden °C) en `bv` accuspanning (mV), beide elke 10 seconden in `loop()` gemeten (0 = nog niet), `tx`, `cad`, `xs` (cross-site) en `lo` (slot aan) voor de Expert-instellingen, CPU, namen van privégroepen |
| `GET /api/messages?after=&ch=` | Berichten van één groep of gesprek na een id, **hooguit 50** per keer (`more` zegt of er meer is), plus statusupdates (`upd`) van de laatste 30 eigen berichten |
| `GET /api/msg?i=` | Details van één bericht: pad, echo's, signaal |
| `GET /api/seen` | Wat de node op de radio hoort: tellers per groep en regio |
| `POST /api/watch` | De namen die de node moet herkennen |
| `GET/POST /api/push`, `POST /api/pushmode`, `POST /api/pushtest` | Push (ntfy): server en topic (`/ntfy`), stand per groep of gesprek (`/ntfyg`: `0`/`1`/`2` + naam, alleen wat afwijkt van de standaard: groep `2` = alleen bij @naam, gesprek `1`; een oude groepsstand `1` telt als `2`, gesprek = `@` + 8 hex), testmelding. `pushNote()` wordt aangeroepen na `addMsg` in beide ontvangsthaken; een kleine wachtrij (4) en een korte taak (`pushTask`, 10 kB stack) doen het versturen met `HTTPClient` (https zonder certificaatcontrole, `http://` kan ook). Er is geen RAM-tabel: de stand wordt per bericht uit het bestand gelezen |
| `GET/POST /api/favs` | Favorieten bewaren op de node (`/favs.json`), zodat ze op elke telefoon staan |
| `POST /api/store` | Welke groepen op de achtergrond meeluisteren |
| `POST /api/switch` | Van groep wisselen (`channel`), de regio van een groep instellen (`scopeset=1&scope=…&for=`) of de standaardregio (`defset=1&scope=…`) |
| `POST /api/key`, `/api/keyget` | Privésleutel van een groep zetten of opvragen |
| `GET /api/adverts` | De gehoorde adverts |
| `GET /api/convs` | De gesprekken met teller, laatste bericht en route |
| `POST /api/conv` | Gesprek toevoegen of verwijderen |
| `POST /api/dm` | Privébericht versturen (ook voor de knop "Opnieuw": de pagina stuurt de tekst nog eens) |
| `POST /api/advert` | Eigen advert versturen |
| `POST /api/card`, `GET /api/card` | Eigen advert als hex-tekst (de pagina zet `meshcore://` ervoor) |
| `POST /api/retry` | Auto-herhalen van groepsberichten aan of uit (`on=1`/`0`) |
| `POST /api/resend` | Eén keer met de hand herhalen (`id`); mag één keer per 2 s, de teller loopt door |
| `POST /api/hash` | Pad-hashgrootte zetten (`v=1`, `2` of `3`) |
| `GET/POST /api/rptpw` | Bewaard repeaterwachtwoord: POST bewaart of wist (`k`, `pw`), GET geeft alleen welke repeaters er een hebben. Bij `POST /api/rpt` met `op=login` en `s=1` gebruikt de node het bewaarde wachtwoord |
| `GET/POST /api/rpt` | Repeaterbeheer: POST doet een aanvraag (`op`, `k`, `a`, `v`), GET geeft de stand en het antwoord (met `lk` en `lr` voor de sessie die de node echt heeft) |
| `POST /api/rptout` | De node vergeet de sessie bij de repeater; het bewaarde wachtwoord blijft |
| `POST /api/send` | Groepsbericht versturen |
| `POST /api/settings` | Instellingen opslaan en herstarten |
| `GET /api/id/pub` | Alleen de publieke sleutel, voor het scherm Identiteit |
| `POST /api/time` | Tijd van de telefoon (`t`); telt alleen zolang NTP niet werkt |
| `POST /api/id/export`, `/api/id/import` | Back-up en herstel van de sleutel |
| `GET /api/auth`, `POST /api/login`, `/api/logout`, `/api/loginset` | Inloggen (eigen wachtwoord, los van `settings.lock`). Alle andere routes (behalve `/`, `/ping` en de icoontjes) geven `401` als inloggen aan staat en de cookie `mc` ontbreekt (`denyAuth` bovenaan elke route). In de pagina vangt een omwikkelde `fetch` elke `401` op en toont `#lgn`; `#lkb` is het slot links boven |
| `GET /api/log?after=`, `GET /api/rx`, `POST /api/cmd` | De console: log, RX-log en opdrachten |
| `GET /api/rxraw?after=`, `POST /api/rxraw` | Ruwe pakketten voor de JSON-export van de RX-log; aan of uit (`on=1`/`0`), standaard uit |
| `GET /api/hops`, `POST /api/hops` | Scherm Statistieken: tellers per repeater; POST wist ze |
| `GET /api` | Overzicht van de diagnose-routes. Staat **bewust als laatste**, anders vangt hij ook de routes eronder af |
| `/update` | De pagina komt uit `app/update_page.h` (een eigen pagina die vóór die van de bibliotheek wordt geregistreerd); het uploaden zelf (POST) doet AsyncElegantOTA. Achter `otaGate`: alleen als de node niet vergrendeld is, je ingelogd bent en het verzoek niet van een andere site komt. De pagina rekent de MD5 zelf uit (de bibliotheek eist die), controleert dat het bestand met de byte `0xE9` begint, volgt de voortgang en wacht met `/ping` tot de node weer terug is |

De nummering van berichten (`id`) loopt op tijdens een sessie en begint na een herstart opnieuw bij 1. De pagina onthoudt per groep het laatste id dat ze zag (`last`) en vraagt alleen wat daarna kwam. Een herstart herkent ze aan het moment waarop de node is gestart (klok van de telefoon min `up`, `bootAt`): ligt dat meer dan een minuut later dan eerst, dan begint ze opnieuw (`nodeNew()`). Zo werkt het ook als de telefoon tijdens de herstart sliep.

Een **privébericht** staat in de node zonder naam, als `": tekst"`: naam en tekst samen passen niet altijd in de 163 tekens. De pagina zet de naam er bij het ophalen weer voor, dus in de geschiedenis op de telefoon staat gewoon `Naam: tekst`.

## De webpagina

Alles in `app/web_page.h`: eerst `<style>`, dan de HTML, dan één groot `<script>`. Geen bibliotheken, geen build-stap, geen externe bestanden. Dat is ook de privacygarantie: er is niets om iets mee te laden.

### Opbouw van het script
Het script is geordend op onderwerp. Zoek op deze namen:

| Onderwerp | Belangrijkste functies en variabelen |
|---|---|
| **Berichten tonen** | `add(m)` maakt een rij, `fill()` zet de tekst met links en @-vermeldingen, `stat()` toont ✓/✓✓/mislukt, `glide()`/`bottom()` scrollen, `prune()` houdt de DOM op hoogstens 250 rijen |
| **Ophalen** | `poll()` (berichten), `state()` (status elke 5 s, bij stilte 15 s), `refreshSeen()` (elke 15 s), `tick()` zet het ritme |
| **Geschiedenis op de telefoon** | `histGet`, `remember`, `renderArch`: elk gezien bericht wordt bewaard, zodat na een herstart van de node de oude berichten uit de telefoon komen |
| **Gelezen en "NIEUW"** | `rm`, `readTick`, `markNew`, `nwUpdate`: de lijn "NIEUW" boven het eerste ongelezen bericht en de knop die ernaartoe springt |
| **Terugscrollen** | `fdUp`: de zwevende datum tijdens het scrollen; `dnUp`: het pijltje naar beneden met het aantal ongelezen berichten eronder. Alleen op de telefoon, zonder verkeer |
| **Groepenlijst** | `favs`, `cur`, `seen`, `buildInto`, `openDD`, `closeDD`, `doSwitch`, `toggleFav`, `forget` |
| **Berichtenlijst** | `dm`, `buildDm`, `dmLoad`, `dmStart`, `dmCatch`, `openNew`, `dmDel`, `dmRetry`, `dmMark` |
| **Adverts** | `adv`, `advSync`, `openAdv`, `advAutoSend` |
| **Kop** | `chips()` (de twee capsules Groepen/Berichten of de naam van het gesprek), `unreadElsewhere()`, `groupsUnread()`, `dmUnreadTotal()` |
| **Schermen over de pagina** | `openOv(titel, knoop, modus, thuis)`, `hideOv`, `ovBack` (waar je naar terugkeert) |
| **Gebaren** | de IIFE bij "swipes": links op een bericht = antwoorden; rechts in een chat = naar de lijst; in de lijsten (telefoon) Groepen naar links = Berichten, Berichten naar rechts = Groepen. De twee lijsten liggen als pagina's naast elkaar (`pgPeek`, `pgGo`). In een browser blijven de eerste 24 px van het scherm voor iOS |
| **Toetsenbord** | `fit()` en `follow()` laten de pagina meegroeien met `visualViewport` |
| **Console** | `conOpen`, `logPoll`, `rxPoll`, `cliAdd` |
| **Sleutel** | `openIdentity` (back-up en herstel) |
| **Repeaters** | `rpApply`, `rpTab`, `rpList` (lijst), `rpDet` (één repeater), `rpLogin` (het inlogscherm met de schakelaar *Bewaar op je node*), `rpSvLoad`/`rpPwSave` (bewaarde wachtwoorden), `rpReq`/`rpReq0` (aanvraag en wachten op het antwoord; `rpReq` logt met een bewaard wachtwoord vanzelf opnieuw in en toont dan via `rpBhSet` *bezig met inloggen…*), `rpSync` (vergelijkt bij het openen van een repeater de sessie op de node met de pagina en zet `rpLost`), `rpBeh` (de rij Beheerder: groen ingelogd, rood uitgelogd, oranje bezig; `rpLogin` toont ook de sessie, het bewaarde wachtwoord en Uitloggen), `rpPop` (melding *Uitgelogd*), `RPS` (de instellingenkaarten), `rgFetch` (regio's), de terminal met `rpPrevT`/`rpCurT` voor de terug-knop |
| **Push** | `push` (stand van de node), `loadPush`, `pushUi`, `pgSave`; de Push-regel in `mountInfo` (`pushRow`) en bij de contactgegevens van een gesprek, alleen zichtbaar als push aan staat |
| **Meldingen** | `ntOn`, `ntPop`, `ntBeep`, `ntCheck`, `ntCnt` (telt ongelezen, zonder groepen die je uitzette via `ntMute`), `ntHint`; het rechtsklikmenu `#cm` (alleen met een muis) |
| **Expert** | `xpOn`/`xpApply` (klasse `xon` op `#cfg` toont alle elementen met klasse `xi`; die staan in de gewone groepen), `xcmd` (stuurt een console-opdracht naar `/api/cmd`), `lkDraw`/`lkGet` (het slot), `conOpen(tab)` voor de knoppen CLI, RX-log, Log en Stats; de console heeft geen tabbladen meer, `conTabSet` zet alleen de weergave en de titel in `#cstt`, en `conBack` onthoudt of het kruisje terug naar de instellingen moet |
| **Instellingen** | `.cs` (groep) met `.csh` (kop) en `.csb` (inhoud); de klasse `o` betekent open, onthouden in `dwst_cs`; er is steeds maar één groep open (`csAll`, `csSh`). Let op: `.cb` is al de teller-bolletje, gebruik die naam niet |
| **Identiteit** | `openIdentity` bouwt het scherm met dezelfde klassen als de instellingen (`.gl`, `.grp`, `.fl`) onder `#idb`. Modus `idn` van `openOv`: het kruisje en het terug-gebaar gaan terug naar de instellingen (`cfgBack`) in plaats van de overlay te sluiten |

### Hoe de pagina met de node praat
Een eenvoudig ritme van **pollen**: de pagina vraagt, de node antwoordt. Geen WebSockets, want die kosten op de node geheugen en een open verbinding per apparaat.

- `poll()` elke 3 seconden; elke seconde in de minuut of halve minuut na het versturen of wisselen (`fast`), en elke 10 seconden als het tabblad verborgen is.
- Na 2 minuten zonder aanraking, toets, muisbeweging of nieuw bericht (`quiet()`) wordt dat elke 8 seconden en de status elke 15 seconden. De eerste aanraking (`act()`, `wake()`) vraagt meteen alles op en zet het ritme terug. Daar is bewust geen instelling voor.
- Schrijven naar `localStorage` gaat voor alles wat vaak verandert via `lsSave()`: hooguit één keer per minuut, en meteen (`lsFlush()`) zodra je de pagina verlaat. Dat spaart de accu en het flashgeheugen van de telefoon.
- Eén `poll()` tegelijk: de vlag `polling` voorkomt dubbele vragen. Wisselt de gebruiker van groep terwijl een antwoord nog onderweg is, dan wordt dat antwoord weggegooid en meteen opnieuw gevraagd.
- Een antwoord is hooguit 50 berichten; bij `more` vraagt de pagina na 40 ms opnieuw.
- De pagina onthoudt het laatste id (`last`) en vraagt `?after=<last>`. Zo gaat er per poll bijna niets over de lijn.

### Waarom de telefoon de geschiedenis bewaart
De node houdt berichten alleen in RAM. De pagina bewaart elk bericht dat ze ziet in `localStorage` (de nieuwste 120 per groep of gesprek). Na een herstart van de node, of een nieuwe pagina, tonen we eerst die kopie (`renderArch`, rijen met `a:1`) en vervangen die door de echte berichten zodra ze binnenkomen. Het resultaat: geen leeg scherm, en toch geen berichten op de node.

### Ongelezen-tellers
Er zijn twee manieren, passend bij waar de gegevens vandaan komen:
- **Groepen:** de node telt per naam hoeveel pakketten hij hoorde (`/api/seen`, veld `c`). De pagina onthoudt de teller van het moment dat je keek (`rd`) en toont het verschil (`fresh()`). Veld `m` is de stand van de teller bij de laatste vermelding van jou; ligt die boven `rd`, dan staat er een @ achter de teller (`atMe()`).
- **Gesprekken:** de node telt de ontvangen berichten per gesprek (`ci` in `/api/convs`). De pagina onthoudt die stand per gesprek (`dmr`) en toont het verschil (`dmUn()`).

De knop **Terug** (`#bk`) toont het totaal van alle groepen en gesprekken behalve het scherm waar je nu bent (`unreadElsewhere()`). Boven 99 staat `99+`; bij 0 verdwijnen de tellers.

### Lijsten en de blad-stijl
Op een telefoon is een lijst een **blad** (`#dd`, "sheet") dat van onderaf omhoog komt; op een brede schermen staat de lijst links en de chat rechts (`wide()`, media query vanaf 900 px). `ddType` zegt welke lijst open is: `ch` (groepen), `rg` (regio's) of `dm` (berichten). De lijst opent direct uit wat de pagina al weet en ververst daarna op de achtergrond; hij sorteert pas opnieuw als niemand eraan zit (`ddTouched`), anders springen rijen onder je vinger.

In de brede weergave ligt onderaan de lijst niets bovenop: de rijen schuiven onder de afgeronde hoek van de kolom door, en het laatste vlak (`.ddg.fill`) loopt door tot de voet van de kolom en heeft daar zijn eigen ronde hoeken.

### Schermen over de pagina (`openOv`)
Instellingen, nieuw bericht, adverts, nieuwe groep en contactkaart zijn één mechanisme: een scherm over de pagina met titel en sluitknop. In een browser zorgt een `history`-regel dat de veegbeweging "terug" van de telefoon het scherm sluit in plaats van de pagina te verlaten. Als app op het beginscherm van een iPhone is er geen geschiedenis (`HIS`); daar handelt de pagina de veeg vanaf de linkerrand zelf af. `ovBack` onthoudt welke lijst open stond toen je op het tandwiel tikte, zodat je daar weer uitkomt. Sluit je Adverts met het kruisje, dan sluit alles ineens (een dubbele sprong terug).

### Veilig tonen
Tekst van anderen gaat nooit als HTML de pagina in. `mk()` maakt elementen met `textContent`, en links worden uit gewone tekst opgebouwd. Een bericht kan dus geen script of opmaak injecteren. Namen die in de URL of in `localStorage` terechtkomen worden opgeschoond (`cleanList`, `normN`).

### Berichtlengte
De limiet voor een groepsbericht is 150 bytes minus je naam (`LIM`, via `nameBytes`); een privébericht heeft geen naam voor de tekst en mag 150 bytes zijn (`setLim`). Het zijn **bytes, geen tekens**: een emoji telt voor 4. `chk()` telt met `TextEncoder`.

### Donkere modus en vormgeving
De kleuren staan als CSS-variabelen (`--acc`, `--gc`, `--sgb`, `--sgp`, `--sgt`, ...) met een lichte en een donkere set. De donkere modus wordt per browser onthouden. Het uiterlijk is bewust rustig: lichte vlakken, ronde hoeken, één accentkleur (paars) alleen voor tellers en lijnen.

## Ontwerpkeuzes: het waarom op een rij

| Keuze | Reden |
|---|---|
| De node herhaalt nooit pakketten | Hij is een gebruiker. Een repeater hoort op een hoge plek, en een extra herhaler in huis vervuilt de lucht |
| Alles als flood met de gekozen regio | Een route leren kost verkeer; voor korte tekstberichten is flood met een regio eenvoudig en betrouwbaar. Eigen privéberichten gebruiken wel een geleerde route als die er is |
| Routes niet in flash | Routes verouderen snel. Opnieuw leren is goedkoper dan een verkeerde route vertrouwen |
| Berichten alleen in RAM | Flash slijt en berichten zijn vluchtig. De telefoon bewaart de kopie |
| Privéberichten niet op de node bewaren | De node is gedeeld wifi-apparaat; de gesprekken horen op jouw telefoon |
| Gesprekken in flash (naam + sleutel, max 6) | Zonder sleutel kan de node niets ontsleutelen, en de sleutel is niet geheim (het is een publieke sleutel) |
| Pollen in plaats van WebSockets | Minder geheugen, eenvoudiger, werkt achter elke proxy en overleeft slaapstand van de telefoon |
| Maximaal 50 berichten per antwoord | Een korte mutex-houdtijd en een klein antwoordbuffer |
| Vaste pools (`msgs[200]`, `heard[64]`, ...) | Geen `malloc` in de hoofdroute, dus geen geheugenversnippering na dagen aan |
| Eén mutex voor alles | Eenvoudig en genoeg: de kritieke stukken zijn kort |
| Flash schrijven hooguit af en toe | Flashgeheugen slijt; `reps_dirty` en `convs_dirty` bundelen schrijfacties |
| `pending_*` in plaats van direct aanroepen | De mesh is niet thread-safe; één thread raakt hem aan |
| Geen locatie in adverts | Privacy: een advert noemt alleen naam en publieke sleutel |
| Geen externe verbindingen op de pagina | Privacy en werkt zonder internet. Alleen een gewone link (wereldbolletje `locLink()` achter een naam, *Kaart* bij repeaters) opent OpenStreetMap als de gebruiker erop tikt; het bolletje zoekt de naam op in de adverts die op de telefoon staan (`adv`, met `la`/`lo`), dus zonder extra geheugen op de node |
| `dwst`-voorvoegsel in localStorage blijft | Anders raakt iedereen zijn geschiedenis kwijt bij een update |
| Eén bestand voor de pagina | Eén bron, één versie, geen bestandssysteem nodig |
| Repeaters: de pagina vraagt, de node wacht nooit | Een webroute mag de mesh niet blokkeren; een antwoord duurt seconden. De pagina kijkt om de halve seconde of het antwoord er is |
| Het pad naar een repeater blijft bewaard, tot er niets terugkomt | Direct is sneller en vraagt minder zendtijd dan flood. Een verouderd pad kost één mislukte poging, daarna leert de node een nieuw |
| Wachtwoord van een repeater op de node bewaard (`/rppw`, platte tekst, keuze van de gebruiker) | Eén keer invullen en nooit meer, ook na een herstart van de repeater. De pagina krijgt het nooit terug (alleen de eerste 8 tekens van de sleutel); wie de flash fysiek uitleest kan het wel lezen |
| Pad-hashgrootte in een eigen bestand | `WebPrefs` heeft een vaste lengte; een extra veld zou bij een update alle instellingen (ook het wifi-wachtwoord) wissen |
| Geen webpush; push alleen optioneel via ntfy | Webpush vraagt `https` en een eigen server op internet; de node en de pagina blijven standaard lokaal. Wie een melding bij een dichte pagina wil, zet zelf ntfy aan (server en topic van de gebruiker, nooit standaard) |
| Geen vingerafdruk-controle bij nieuwe gesprekken | Eenvoud boven theorie; je koppelt op een bekende naam of advert. Wil je zekerheid, controleer de sleutel op de contactkaart |

## Zo breid je iets uit

### Een nieuwe API-route
1. Voeg in `setupWeb()` een `server.on("/api/naam", HTTP_POST, ...)` toe, **boven** de `/api`-overzichtsroute.
2. Begin met `if (denyCross(r)) return;` en (als het iets wijzigt) `if (denyLocked(r)) return;`.
3. Controleer alle invoer (lengte, hex, tekens) vóór je iets opslaat.
4. Raakt het de mesh of flash? Zet het in een `pending_*`-variabele en handel het af in `loop()`. Meld "429 even wachten" als er nog een klus openstaat.
5. Bouw je een antwoord op uit gedeelde tabellen? Doe dat onder `mtx`, houd het kort en begin bij grote antwoorden met `if (denyHeap(r)) return;`.
6. Zet nooit een route onder de naam van een bestaande route: ESPAsyncWebServer laat `/api/x` ook `/api/x/...` afhandelen. Gebruik vlakke namen zoals `/api/pushtest` en `/api/rptpw`.

### Een nieuwe instelling
Voeg een veld toe aan `WebPrefs`, verhoog `PREFS_MAGIC` (dan vallen oude bestanden terug op de standaard), vul `setDefaults`, neem het mee in `/api/settings` en in de pagina (formulier in de instellingen en lezen uit `/api/state`).

### Iets nieuws op de pagina
Zoek het onderwerp in de tabel hierboven en volg de bestaande patronen: bouw met `mk()`, houd tellers in `localStorage` achter een `try/catch`, en laat een lijst alleen opnieuw tekenen als er niemand aanraakt. Test altijd smal (telefoon) en breed (laptop), licht en donker.

### Een nieuwe versie uitbrengen
Zie [TECHNISCH.md](TECHNISCH.md#bouwen). Het versienummer staat in `FIRMWARE_VER_TEXT` (en wordt bij een release gezet door het publicatiescript). Het opnieuw bouwen op GitHub is de enige echte controle van de C++; op de pagina kun je lokaal testen.

## Valkuilen

- **Nooit** de mesh of de contactenlijst aanraken vanuit een webroute. Alleen via `pending_*`.
- **Nooit** blokkeren in `loop()` (geen lange `delay`, geen wachten op het netwerk), want dan mist de radio pakketten.
- De pagina staat in één raw string: de reeks `)rawliteral"` mag nergens in de pagina voorkomen, anders eindigt de string te vroeg.
- Berichttekst is **bytes**, geen tekens; alles met een limiet moet bytes tellen en nooit midden in een UTF-8-teken afknippen (zie de voorbeeldtekst in `/api/convs`).
- De route `/api` moet de **laatste** zijn.
- `PREFS_MAGIC` verhogen wist de opgeslagen instellingen van iedereen. Doe dat alleen met een reden.
- De mesh-bibliotheek in `src/` komt van MeshCore. Pas die alleen aan als het echt moet, en schrijf het dan op, zodat een volgende MeshCore-versie te vergelijken blijft.
