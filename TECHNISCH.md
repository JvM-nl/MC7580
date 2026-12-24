# MC7580: technische informatie

Dit document hoort bij de [README](README.md). Daar staat wat MC7580 is en hoe je begint. Hier staat alles voor wie dieper wil: flashen, bouwen, vergrendelen, de console, privacy tot in detail en hoe de privéberichten werken. De code zelf wordt uitgelegd in [CODE.md](CODE.md).

- [Flashen en updaten](#flashen-en-updaten)
- [Bouwen](#bouwen)
- [Toegang en vergrendelen](#toegang-en-vergrendelen)
- [Netwerk en internet](#netwerk-en-internet)
- [Privacy](#privacy)
- [Privéberichten: hoe het werkt](#privéberichten-hoe-het-werkt)
- [Groepen, regio en bereik](#groepen-regio-en-bereik)
- [Opslag en limieten](#opslag-en-limieten)
- [Console](#console)
- [Diagnose: API-pagina's](#diagnose-api-paginas)

## Flashen en updaten
De eerste keer flash je het **volledige** bestand `mc7580-merged.bin` op adres `0x0` van de Heltec V3 (ESP32-S3), via USB. Dat kan met een webflasher die een eigen `.bin` accepteert, of met `esptool`:

```
esptool.py --chip esp32s3 write_flash 0x0 mc7580-merged.bin
```

Daarna kun je updaten zonder kabel: open `http://mc7580.local/update` (of het IP-adres van je node) en kies `mc7580-upgrade.bin`. Je instellingen, sleutel en gesprekken blijven dan bewaard. Berichten staan in het werkgeheugen en verdwijnen bij het herstarten.

**Eerste start:** verbind met wifi `MC7580-Setup`, ga naar <http://192.168.4.1> en kies je netwerk. Daarna is de node bereikbaar op <http://mc7580.local>.

Maak vóór een update een back-up van je sleutel (Instellingen → sleutel back-up). Een mislukte flash kan de node tijdelijk onbruikbaar maken.

## Bouwen
GitHub → Actions → **Build MC7580** → Run workflow. Download daarna het artefact `MC7580-heltec-v3`:
- `mc7580-merged.bin`: voor de eerste keer flashen (adres `0x0`)
- `mc7580-upgrade.bin`: voor updates via de webpagina (`/update`)

Bij een tag zoals `v3.0` maakt de workflow ook een release met beide bestanden. De code is C++ voor PlatformIO (Arduino, ESP32-S3) op basis van MeshCore 1.19. De webpagina zit als één bestand in `app/web_page.h` (gewone HTML, CSS en JavaScript, zonder externe bibliotheken).

## Toegang en vergrendelen
Standaard is er **geen inlog**: iedereen die op jouw wifi zit en het adres kent, kan lezen, schrijven en de instellingen wijzigen. Wil je dat niet, zet dan de vergrendeling aan in de [console](#console):
- `lock on <wachtwoord>` vergrendelt. Daarna kan iedereen nog berichten lezen en sturen en wisselen tussen de groepen en regio's die al bekend zijn; instellingen, sleutel, nieuwe groepen en regio's, en firmware-updates zijn dan geblokkeerd
- `unlock <wachtwoord>` ontgrendelt voor 10 minuten (en blijft ontgrendeld zolang je bezig bent); `lock on` vergrendelt direct weer; `lock off` zet de vergrendeling helemaal uit

Dit is een eenvoudig slot voor thuisgebruik en geen echte beveiliging: de verbinding is gewoon http, dus het wachtwoord is op je eigen wifi af te luisteren, en de ontgrendeling geldt voor iedereen op het netwerk, niet alleen voor jouw apparaat.

### Verzoeken van andere websites (cross-site)
Een website op internet kan je browser proberen te laten praten met je node (`mc7580.local` of het IP-adres). Daarom weigert de node **opdrachten** (berichten sturen, instellingen wijzigen) die van een andere site komen of waarbij de hostnaam niet de node zelf is. Geldig zijn een IP-adres, `mc7580.local` of een naam zonder punt.

Het **lezen** van berichten, gesprekken en adverts is standaard niet beperkt. Wil je dat ook beschermen (tegen een aanval via DNS-rebinding), zet het dan aan in de console:
- `set crosssite on` controleert ook het lezen op dezelfde manier; `set crosssite off` zet dat weer uit; `get crosssite` toont de stand
- Staat het aan, dan werkt de pagina niet meer via een hostnaam met een punt (bijvoorbeeld `mc7580.fritz.box` of een VPN-naam). Open de node dan via het IP-adres of `mc7580.local`
- Kom je niet meer bij de pagina? Open hem via het IP-adres en typ `set crosssite off`

## Netwerk en internet
De wifi wordt alleen lokaal gebruikt: de node verbindt met jouw wifi-netwerk en de webpagina is bereikbaar op het lokale netwerk. De pagina laadt niets van buiten (geen externe scripts, lettertypen of afbeeldingen) en berichten lopen uitsluitend via LoRa, niet via internet.

Het enige dat de node van internet gebruikt is de **kloksynchronisatie via NTP**, zodat berichten de juiste tijd krijgen. Daarvoor worden deze servers gebruikt (Nederlandse tijdservers van SIDN Labs, met de Nederlandse NTP-pool als reserve):
- `ntppool1.time.nl` en `ntppool2.time.nl` (TimeNL, [time.nl](https://time.nl))
- `nl.pool.ntp.org` (reserve)

Dat is een kleine UDP-aanvraag op poort 123, na het opstarten en daarna regelmatig. Is er geen internet, dan werkt alles gewoon, alleen staat de klok dan op de tijd van je browser (bij het versturen van een bericht) en toont de statusregel een `~` in plaats van een groen vinkje.

## Privacy
**In de node (flash):** je instellingen, inclusief het wifi-wachtwoord (niet via de webpagina op te vragen), de identiteitssleutel, de sleutels van privégroepen, de favorieten, de naam en publieke sleutel van je privégesprekken (maximaal 6) en het slot (alleen als hash). Berichten staan alleen in het werkgeheugen en zijn na een herstart weg.

**In je browser:** de berichtgeschiedenis per groep en per privégesprek, je namen (ook de namen die je zelf aan contacten geeft), je favorieten en de adverts die je gehoord hebt staan op jouw apparaat. Een groep vergeten wist ook de geschiedenis van die groep; een privégesprek verwijderen wist ook de naam die je eraan gaf.

**Via de radio:** berichten op een openbare groep zoals `public` kan iedereen met een MeshCore-ontvanger lezen, en je naam staat bij elk bericht. Een **advert** bevat je naam en je publieke sleutel en kan door iedereen in bereik worden opgevangen. De node verstuurt geen locatie. Een advert gaat alleen weg als jij erom vraagt (Instellingen → Mijn advert versturen, of de opdracht `advert`) of als je een nieuw privégesprek begint (dan hooguit één keer per minuut).

**Via internet:** alleen NTP voor de klok (zie hierboven). De node zoekt die servernamen op via de DNS van je router; wil je daar een Europese of Nederlandse resolver, stel die dan in op de router. De server ziet het IP-adres van je netwerk, zoals bij elke tijdsynchronisatie.

**Andere websites:** de node weigert opdrachten die een andere website via jouw browser probeert te sturen (ook naar de firmware-upload), en bedient alleen verzoeken die naar het IP-adres, `mc7580.local` of een naam zonder punt gaan. Het IP-adres van bezoekers komt niet in het log.

**Eerste installatie:** het setup-netwerk `MC7580-Setup` is open, het wifi-wachtwoord gaat dus onversleuteld over de lucht. Doe de eerste installatie thuis.

## Privéberichten: hoe het werkt
Een privébericht is end-to-end versleuteld tussen twee MeshCore-identiteiten. Dat werkt alleen als beide kanten elkaars **advert** (naam en publieke sleutel) kennen.

- **Een gesprek beginnen:** met *+ Nieuw bericht* kies je een naam die je node al uit adverts kent (*Chat*), of je wacht tot de ander zijn advert stuurt (*Vang advert*). Het gesprek staat dan gestippeld in de lijst met "Wacht op advert van …" en wordt vanzelf een gewoon gesprek zodra de advert binnen is.
- **Je eigen advert:** de ander moet jouw advert ook hebben. Bij een nieuw gesprek stuurt de node die automatisch (hooguit één keer per minuut). Daarnaast kun je hem sturen via Instellingen → *Mijn advert versturen*. Adverts gaan als flood de mesh in, met het regiobereik dat je gekozen hebt.
- **Bezorgen:** een bericht gaat met maximaal 3 pogingen weg. Eén vinkje ✓ betekent verstuurd, twee ✓✓ betekent dat de ander het bevestigd heeft. Bij de laatste poging wist de node de bekende route, zodat het bericht als flood gaat.
- **Route:** MeshCore leert zelf de route naar een contact zodra er over en weer berichten zijn geweest. De node bewaart die route alleen in het werkgeheugen (hij verandert vaak), en op het contactkaartje zie je hem zodra hij bekend is.
- **Contactkaartje:** tik in een gesprek op de naam. Je ziet de volledige publieke sleutel, kunt een eigen naam instellen (alleen op jouw telefoon) en het gesprek verwijderen.
- **Adverts bekijken:** Instellingen → *Adverts bekijken* toont alle adverts die je node gehoord heeft, inclusief repeaters. Je telefoon bewaart er maximaal 200.

## Groepen, regio en bereik
- Een hashtag-groep krijgt zijn sleutel uit de naam (`#wandelen`); een privégroep gebruikt een eigen sleutel. `public` is de openbare groep van MeshCore.
- De **regio** (scope) is een filter voor repeaters: een bericht met regio `nl-ut` wordt alleen doorgestuurd door repeaters die die regio kennen (MeshCore 1.10 of nieuwer). De node zet de gekozen regio op alles wat hij als flood verstuurt: groepsberichten, adverts en privéberichten die als flood gaan. Een privébericht dat via een bekende route gaat, heeft geen regio.
- Komen je adverts of berichten niet aan terwijl de ontvanger wel in bereik is, probeer dan dezelfde regio als de repeaters in jouw buurt.

## Opslag en limieten
| Wat | Waar | Hoeveel |
|---|---|---|
| Groepsberichten | werkgeheugen van de node | 200 berichten samen; bij vol gaan eerst de oudste van gewone groepen weg, dan van favorieten |
| Groepen op de achtergrond | node | tot 8 groepen |
| Privégesprekken (naam en sleutel) | flash van de node | maximaal 6 |
| Privéberichten | werkgeheugen van de node; kopie op je telefoon | op de telefoon de nieuwste 120 per gesprek |
| Gehoorde adverts | werkgeheugen van de node; kopie op je telefoon | node 64, telefoon 200 |
| Instellingen, sleutel, favorieten | flash van de node | |

## Console
Tik 3 keer op het infovlak onderaan de instellingen. Je ziet het live log, het RX-log en een opdrachtregel. `help` toont alle opdrachten, onder meer `advert`, `lock`, `unlock`, `get`/`set` voor radio-instellingen zoals `cad` en `tx`, en `set crosssite on|off` (zie [Toegang en vergrendelen](#toegang-en-vergrendelen)).

## Diagnose: API-pagina's
De node heeft een paar pagina's die je gewoon in de browser kunt openen (vervang `<ip>` door het adres van je node). Handig als er iets niet klopt. `/api` toont deze lijst ook op de node zelf.

| Pagina | Wat je ziet |
|---|---|
| `/ping` | of de node leeft |
| `/api/state` | status: radio, wifi, naam, groep, versie |
| `/api/messages?ch=%23groep` | berichten van een groep (`?after=nummer` voor alleen nieuwe) |
| `/api/messages?ch=@a1b2c3d4` | berichten van een privégesprek (8 tekens van de sleutel) |
| `/api/msg?i=nummer` | details van één bericht |
| `/api/seen` | wat de node gehoord heeft per groep en regio |
| `/api/adverts` | adverts die de node sinds de start heeft gehoord |
| `/api/convs` | de privégesprekken (naam, sleutel, aantal berichten, route) |
| `/api/favs` | favorieten van de pagina |
| `/api/log` | seriële log van de node (`?after=positie`) |
| `/api/rx` | ruwe lijst van ontvangen pakketten |

Verder gebruikt de pagina opdrachten die je niet in de browserbalk opent (`/api/send`, `/api/dm`, `/api/conv`, `/api/advert` en andere). Delen van de uitvoer van `/api/convs` en `/api/adverts` is veilig (alleen publieke sleutels). Deel nooit de uitvoer van de identiteit-export in de instellingen: daar staat je privésleutel in.
