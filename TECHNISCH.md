# MC7580: technische informatie

**Nederlands** · [English](TECHNISCH.en.md)

Dit document hoort bij de [README](README.md). Daar staat wat MC7580 is en hoe je begint. Werkt er iets niet, kijk dan in [PROBLEMEN.md](PROBLEMEN.md). Hier staat alles voor wie dieper wil: flashen, bouwen, vergrendelen, de console, privacy tot in detail en hoe de privéberichten werken. De code zelf wordt uitgelegd in [CODE.md](CODE.md).

- [Flashen en updaten](#flashen-en-updaten)
- [Bouwen](#bouwen)
- [Toegang en vergrendelen](#toegang-en-vergrendelen)
- [Netwerk en internet](#netwerk-en-internet)
- [Privacy](#privacy)
- [Privéberichten: hoe het werkt](#privéberichten-hoe-het-werkt)
- [Groepen, regio en bereik](#groepen-regio-en-bereik)
- [Repeaters beheren](#repeaters-beheren)
- [Meldingen](#meldingen)
- [Opslag en limieten](#opslag-en-limieten)
- [Console](#console)
- [Diagnose: API-pagina's](#diagnose-api-paginas)

## Flashen en updaten
De eerste keer flash je het **volledige** bestand `mc7580-v3-merged.bin` op adres `0x0` van de Heltec V3 (ESP32-S3), via USB. Dat kan met een webflasher die een eigen `.bin` accepteert, of met `esptool`:

```
esptool.py --chip esp32s3 write_flash 0x0 mc7580-v3-merged.bin
```

**Heltec V4 (niet getest):** neem `mc7580-v4-merged.bin` (eerste keer) en `mc7580-v4-upgrade.bin` (updates). Flash altijd het bestand dat bij je bord hoort; een V3-bestand op een V4 (of andersom) werkt niet goed. Zie [Heltec V4](#heltec-v4-niet-getest).

Daarna kun je updaten zonder kabel: open `http://mc7580.local/update` (of het IP-adres van je node, of Instellingen → Expert → *Update*) en kies `mc7580-v3-upgrade.bin`. De pagina laat zien welke versie er nu op staat, toont de voortgang en controleert het bestand (controlesom); als de node weer bereikbaar is, wordt de knop *Chat herladen* actief. Stond de chat nog ergens open, op een andere telefoon of als app op je beginscherm, dan laadt die pagina zichzelf opnieuw zodra je hem weer bekijkt. Ben je aan het typen of staat er een ander scherm open, zoals Instellingen, dan wacht hij daarmee. Je instellingen, sleutel en gesprekken blijven dan bewaard. Berichten staan in het werkgeheugen en verdwijnen bij het herstarten.

**Eerste start:** verbind met wifi `MC7580-Setup`, ga naar <http://192.168.4.1> en kies je netwerk. Daarna is de node bereikbaar op <http://mc7580.local>.

**Noodnetwerk:** valt je wifi weg terwijl de node draait (en inloggen met wachtwoord staat aan), dan komt na ongeveer een minuut het open netwerk `MC7580` op <http://192.168.4.1>. De pagina blijft op slot. Elke 2 minuten zoekt de node je wifi en gaat terug zodra die er is; ntfy en NTP werken in de tussentijd niet.

Maak vóór een update een back-up van je sleutel (Instellingen → tik op je naam → *Private sleutel*). Een mislukte flash kan de node tijdelijk onbruikbaar maken.

## Bouwen
GitHub → Actions → **Build MC7580** → Run workflow. Download daarna het artefact `MC7580-heltec-v3`:
- `mc7580-v3-merged.bin`: voor de eerste keer flashen (adres `0x0`)
- `mc7580-v3-upgrade.bin`: voor updates via de webpagina (`/update`)

Dezelfde bouw maakt ook de Heltec V4 (artefact `MC7580-heltec-v4-NIET-GETEST` met `mc7580-v4-merged.bin` en `mc7580-v4-upgrade.bin`). Mislukt die bouw, dan gaan de V3-bouw en de release gewoon door.

Bij een tag zoals `v3.0` maakt de workflow ook een release met alle beschikbare bestanden. De code is C++ voor PlatformIO (Arduino, ESP32-S3) op basis van MeshCore 1.19. De webpagina zit als één bestand in `app/web_page.h` (gewone HTML, CSS en JavaScript, zonder externe bibliotheken). Bij het bouwen wordt de pagina met gzip ingepakt (ongeveer 3,4 keer kleiner) en zo in de firmware gezet; de browser pakt hem zelf weer uit.

## Heltec V4 (niet getest)
De V4-bouw (`MC7580_V4` in `platformio.ini`) is gemaakt met de pinnen en de aansturing van de zendversterker uit MeshCore (`variants/heltec_v4/`, overgenomen van MeshCore). Hij is **niet getest op een echte Heltec V4**: dat een V4 hem start, de radio werkt en het scherm aangaat is nog niet gezien. Alleen de variant met OLED is voorbereid, de TFT-variant niet.

Wat anders is dan op de V3:
- **Zendvermogen:** de V4 heeft een extra versterker. De waarde bij *Zendvermogen* is wat de radiochip uitgeeft; de versterker maakt er meer van. De standaard is daarom **10** (ongeveer 21 dBm bij de antenne) in plaats van 22 zoals op de V3. Een hogere waarde stuurt de versterker verder aan; let zelf op de toegestane zendvermogens.

  | Zendvermogen (chip) | Aan de antenne, volgens Heltec (868 MHz) | Gemeten door gebruikers | Stroom bij het zenden |
  |---|---|---|---|
  | 1 | 12,2 dBm | 7,0 dBm | |
  | 5 | 15,8 dBm | 12,2 dBm | |
  | 10 (standaard) | 21,3 dBm | 20,3 dBm | |
  | 12 | 23,2 dBm | 22,5 dBm | |
  | 14 | 24,6 dBm | 24,3 dBm | |
  | 16 | 26,6 dBm | 25,3 dBm | 468 mA |
  | 17 | 27,2 dBm | 27,1 dBm | 589 mA |
  | 18 | 27,9 dBm | 27,3 dBm | 605 mA |
  | 20 | 28,6 dBm | 27,7 dBm | 709 mA |
  | 22 (maximum) | 29,0 dBm | 28,4 dBm | 741 mA |

  Boven 17 krijg je dus nauwelijks meer vermogen, maar wel een veel hoger verbruik. De waarden verschillen per bord; welke V4-versie gemeten is, staat er niet bij. Bron: [MeshCore issue 1708](https://github.com/meshcore-dev/MeshCore/issues/1708) en de tabel van Heltec in Meshtastic #8070.
- **Scherm:** de voeding van het schermpje (Vext) gaat aan met een laag signaal, net als op de V3. Na afloop zet de V4 het scherm alleen in slaapstand; de V3 haalt er ook de voeding af.
- **Versterker:** de V4.2 en V4.3 hebben een andere versterkerchip. De firmware herkent die zelf bij het opstarten.
- **Ontvangstversterker:** alleen de V4.3 kan de extra ontvangstversterker (LNA) schakelen. Net als bij MeshCore staat hij **standaard uit**. Aan of uit zet je in de console met `set radio.fem.rxgain on` of `off` (`get radio.fem.rxgain` toont de stand), of met de schakelaar *Ontvangstversterker (V4.3)* bij Instellingen (met Expert aan). De keuze blijft bewaard. Op een V4.2 en op de V3 bestaat die schakelaar niet. Nog niet getest.
- Onder Instellingen staat bij de versie welk bord het is, en bij de V4 `niet getest op dit bord`.

Werkt er iets niet, meld het dan gerust.

## Toegang en vergrendelen
Standaard is er **geen inlog**: iedereen die op jouw wifi zit en het adres kent, kan lezen, schrijven en de instellingen wijzigen. Wil je dat niet, zet dan de vergrendeling aan in de [console](#console), of met de schakelaar *Instellingen vergrendelen* bij Instellingen → Beveiliging (zichtbaar met Expert aan):
- `settings.lock on <wachtwoord>` vergrendelt de instellingen. Daarna kan iedereen nog berichten lezen en sturen en wisselen tussen de groepen en regio's die al bekend zijn; instellingen, sleutel, nieuwe groepen en regio's, en firmware-updates zijn dan geblokkeerd
- `unlock <wachtwoord>` ontgrendelt voor 10 minuten (en blijft ontgrendeld zolang je bezig bent); `settings.lock on` vergrendelt direct weer; `settings.lock off` zet de vergrendeling helemaal uit

Dit is een eenvoudig slot voor thuisgebruik en geen echte beveiliging: de verbinding is gewoon http, dus het wachtwoord is op je eigen wifi af te luisteren, en de ontgrendeling geldt voor iedereen op het netwerk, niet alleen voor jouw apparaat.

### Inloggen
Los van het slot voor de instellingen kun je een **inlogwachtwoord** instellen (Instellingen → Beveiliging → *Inlogwachtwoord*). Je zet de schakelaar aan, typt het wachtwoord twee keer (het tweede veld is de controle) en daarna is het actief. Het is een eigen wachtwoord, niet dat van `settings.lock`. De pagina toont dan een wachtwoordscherm en de node geeft niets vrij zonder inlog: berichten, adverts, status, log en firmware-update geven dan `401`.
- Na het juiste wachtwoord krijgt de telefoon een willekeurige sleutel van 16 bytes in een cookie (`mc`, `HttpOnly`, `SameSite=Strict`). De node onthoudt er vier in het flashgeheugen (`/sess`), ook na een herstart; een vijfde telefoon vervangt de oudste.
- Het slot links boven (zichtbaar in de lijst met groepen en berichten) logt alleen deze telefoon uit. De telefoon blijft ingelogd tot je zelf op het slot tikt.
- De schakelaar uitzetten logt alle telefoons uit. Een ander wachtwoord instellen kan door de schakelaar uit en weer aan te zetten. Na een fout wachtwoord is een nieuwe poging pas na drie seconden mogelijk.
- **Wachtwoord kwijt?** Haal de stroom van de node en zet hem weer aan. De eerste vijf minuten daarna staat op het inlogscherm de knop *Wachtwoord resetten* (tik twee keer om te bevestigen). Dat zet het inlogwachtwoord uit, waarna je een nieuw wachtwoord kunt instellen. Na die vijf minuten verdwijnt de knop en weigert de node de reset. Na een gewone herstart (instellingen opslaan, een update) kan het niet, en op het open noodnetwerk ook niet. Start de node dus op je eigen wifi. Binnen die vijf minuten kan iedereen op je wifi dit doen, dus het is bedoeld voor een node op een thuisnetwerk.
- Het is nog steeds gewoon http: op je eigen wifi is het wachtwoord en de cookie af te luisteren. Het houdt nieuwsgierige huisgenoten en andere apparaten buiten, geen aanvaller die op je netwerk meeluistert.

### Verzoeken van andere websites (cross-site)
Een website op internet kan je browser proberen te laten praten met je node (`mc7580.local` of het IP-adres). Daarom weigert de node **opdrachten** (berichten sturen, instellingen wijzigen) die van een andere site komen of waarbij de hostnaam niet de node zelf is. Geldig zijn een IP-adres, `mc7580.local` of een naam zonder punt.

Het **lezen** van berichten, gesprekken en adverts is standaard niet beperkt. Wil je dat ook beschermen (tegen een aanval via DNS-rebinding), zet het dan aan in de console:
- `set crosssite on` controleert ook het lezen op dezelfde manier; `set crosssite off` zet dat weer uit; `get crosssite` toont de stand
- Staat het aan, dan werkt de pagina niet meer via een hostnaam met een punt (bijvoorbeeld `mc7580.fritz.box` of een VPN-naam). Open de node dan via het IP-adres of `mc7580.local`
- Kom je niet meer bij de pagina? Open hem via het IP-adres en typ `set crosssite off`

## Netwerk en internet
De wifi wordt alleen lokaal gebruikt: de node verbindt met jouw wifi-netwerk en de webpagina is bereikbaar op het lokale netwerk. De pagina laadt niets van buiten (geen externe scripts, lettertypen of afbeeldingen) en berichten lopen uitsluitend via LoRa, niet via internet. Eén uitzondering: tik je zelf op het wereldbolletje achter een naam (of op *Kaart* bij een repeater), dan opent je browser OpenStreetMap in een nieuw tabblad. Hetzelfde geldt voor het pijltje achter het versienummer, onderaan bij Instellingen: dat toont een lijstje met de documenten, en een tik op een ervan opent GitHub. De pagina zelf maakt die verbindingen niet.

Het enige dat de node standaard van internet gebruikt is de **kloksynchronisatie via NTP**, zodat berichten de juiste tijd krijgen (en alleen als jij push aan zet, de ntfy-server die je zelf invult, zie [Meldingen](#meldingen)). Voor de klok worden deze servers gebruikt (Nederlandse tijdservers van SIDN Labs, met de Nederlandse NTP-pool als reserve):
- `ntppool1.time.nl` en `ntppool2.time.nl` (TimeNL, [time.nl](https://time.nl))
- `nl.pool.ntp.org` (reserve)
- **je eigen router**: veel routers, zoals een FRITZ!Box, geven de tijd door in je thuisnetwerk. Dit verkeer gaat niet naar buiten.

De node vraagt ze één voor één: antwoordt er een niet binnen 20 seconden, dan is de volgende aan de beurt. Na een hele ronde zonder antwoord probeert hij elke 5 minuten de volgende. In het log (filter op *NTP*) staat welke server antwoordde.

Dat is een kleine UDP-aanvraag op poort 123, na het opstarten en daarna regelmatig. Is er geen internet, dan werkt alles gewoon, alleen staat de klok dan op de tijd van je browser (bij het versturen van een bericht) en toont de statusregel een rood kruisje ✗ in plaats van een groen vinkje.

## Privacy
**In de node (flash):** je instellingen, inclusief het wifi-wachtwoord (niet via de webpagina op te vragen), de identiteitssleutel, de sleutels van privégroepen, de favorieten, de naam en publieke sleutel van je privégesprekken (maximaal 6) en het slot (alleen als hash). Berichten staan alleen in het werkgeheugen en zijn na een herstart weg.

**In je browser:** de berichtgeschiedenis per groep en per privégesprek, je namen (ook de namen die je zelf aan contacten geeft), je favorieten en de adverts die je gehoord hebt staan op jouw apparaat. Een groep vergeten wist ook de geschiedenis van die groep; een privégesprek verwijderen wist ook de naam die je eraan gaf.

**Repeaterwachtwoord:** het beheerderswachtwoord van een repeater gaat versleuteld de lucht in. Wie je radiopakketten opvangt, ziet dat je met een repeater praat, maar niet het wachtwoord. Standaard bewaart je node het wachtwoord in zijn eigen flash (bestand `/rppw`, platte tekst, hooguit 8 repeaters), zodat je het maar één keer invult; dat kun je bij het inloggen uitzetten of later wissen. Op je telefoon staat het niet en de pagina krijgt het nooit terug. Wie de flash van de node fysiek uitleest, kan het wel lezen.

**Via de radio:** berichten op een openbare groep zoals `public` kan iedereen met een MeshCore-ontvanger lezen, en je naam staat bij elk bericht. Een **advert** bevat je naam en je publieke sleutel en kan door iedereen in bereik worden opgevangen. De node verstuurt geen locatie. Een advert gaat alleen weg als jij erom vraagt (onderaan de lijst met berichten → Mijn advert versturen, of de opdracht `advert`) of als je een nieuw privégesprek begint (dan hooguit één keer per minuut).

**Via internet:** standaard alleen NTP voor de klok (zie hierboven). Zet je push (ntfy) aan, dan maakt de node ook verbinding met de ntfy-server die je invult; die ziet het IP-adres van je netwerk, het topic en het moment van elke melding, maar nooit de berichttekst (zie [Meldingen](#meldingen)). De node zoekt die servernamen op via de DNS van je router; wil je daar een Europese of Nederlandse resolver, stel die dan in op de router. De server ziet het IP-adres van je netwerk, zoals bij elke tijdsynchronisatie.

**Andere websites:** de node weigert opdrachten die een andere website via jouw browser probeert te sturen (ook naar de firmware-upload), en bedient alleen verzoeken die naar het IP-adres, `mc7580.local` of een naam zonder punt gaan. Het IP-adres van bezoekers komt niet in het log.

**Eerste installatie:** het setup-netwerk `MC7580-Setup` is open, het wifi-wachtwoord gaat dus onversleuteld over de lucht. Doe de eerste installatie thuis.

## Privéberichten: hoe het werkt
Een privébericht is end-to-end versleuteld tussen twee MeshCore-identiteiten. Dat werkt alleen als beide kanten elkaars **advert** (naam en publieke sleutel) kennen.

- **Een gesprek beginnen:** met *+ Nieuw bericht* kies je een naam die je node al uit adverts kent (*Chat* bij "advert bekend"), of je tikt op *Chat* bij "nog geen advert" en je node wacht tot de ander zijn advert stuurt. Het gesprek staat dan gestippeld in de lijst met "Wacht op advert van …" en wordt vanzelf een gewoon gesprek zodra de advert binnen is.
- **Naam en sleutel zelf invoeren:** komt een advert niet aan, bijvoorbeeld omdat repeaters hem filteren of hij maar een paar hops ver gaat, dan open je op hetzelfde scherm *Naam en sleutel invoeren*. De sleutel is de publieke sleutel van de ander: 64 tekens (0-9 en a-f). Die staat bij hem onder Instellingen, achter het sleutel-icoon naast de naam. Het gesprek begint dan meteen, zonder advert. Het eerste bericht gaat als flood, want de node kent de route nog niet; hij leert die zodra de ander antwoordt.
- **Je eigen advert:** de ander moet jouw advert ook hebben. Bij een nieuw gesprek stuurt de node die automatisch (hooguit één keer per minuut). Daarnaast kun je hem sturen via *Mijn advert versturen*, onderaan de lijst met berichten. Adverts gaan als flood de mesh in, met het regiobereik dat je gekozen hebt.
- **Bezorgen:** een bericht gaat met maximaal 4 pogingen weg (met een bekende route: 2 over de route en 2 als flood; zonder route 3 als flood). Eén vinkje ✓ betekent verstuurd, twee ✓✓ betekent dat de ander het bevestigd heeft. Na de tweede poging wist de node de bekende route, zodat het bericht als flood gaat. Een bevestiging gaat terug in dezelfde regio als het bericht. Met de herhaalknop (↻) bij een mislukt bericht wist de node de route meteen en verstuurt hij een flood, en daarna nog twee keer als flood, met steeds een langere pauze (zie hieronder). In de bubbel staat onder de tekst wat er gebeurd is: *poging 2/4* terwijl hij bezig is, *na 3× opnieuw* bij een bevestigd bericht en een rode *Mislukt*-pil met de herhaalknop als niemand bevestigde.
- **Route:** MeshCore leert zelf de route naar een contact zodra er over en weer berichten zijn geweest. De node bewaart die route alleen in het werkgeheugen (hij verandert vaak), en op het contactkaartje zie je hem zodra hij bekend is.
- **Contactlink:** een MeshCore-contactlink (`meshcore://…`) bevat de advert van iemand. Plak hem bij *Nieuw bericht* in het sleutelveld: naam en sleutel worden ingevuld (ook de korte vorm `meshcore://contact/add?name=…&public_key=…` werkt). Jouw eigen link kopieer je met *Mijn contactlink kopiëren*, onder *Adverts* in de lijst met berichten. Zo kun je iemand toevoegen zonder dat zijn advert hoeft aan te komen.
- **Contactkaartje:** tik in een gesprek op de naam. Je ziet de volledige publieke sleutel, kunt een eigen naam instellen (alleen op jouw telefoon) en het gesprek verwijderen.
- **Adverts bekijken:** onderaan de lijst met berichten staat *Adverts bekijken*. Dat toont alle adverts die je node gehoord heeft, inclusief repeaters. Je telefoon bewaart er maximaal 200.

### Privéberichten onder de motorkap
Dit is wat er werkelijk over de lucht gaat. Wie vragen heeft over "waarom komt dit niet aan?", begint hier.

- **Er bestaat geen bericht-id.** Een privébericht wordt herkend aan het **tijdstip** van de zender (seconden, van zijn klok), de **tekst** en het **pogingnummer**. Het nummer dat de pagina in het archief gebruikt is alleen lokaal, voor de bubbel. Twee verschillende berichten in dezelfde seconde zijn verschillend door hun tekst.
- **Bevestiging (ACK).** De ontvanger rekent een korte hash (4 bytes) uit van tijdstip, pogingnummer, tekst en de sleutel van de zender, en stuurt die terug. De node kent de verwachte hash van elke poging en zet het bericht op ✓✓ zodra er één van binnenkomt. Elke poging heeft dus zijn eigen ACK; een late ACK van een eerdere poging telt ook.
- **Pogingen.** Poging 0 is het eerste pakket. Automatisch volgen poging 1, 2 en 3, steeds met **hetzelfde tijdstip** (zo ziet de ander dat het kopieën zijn en toont hij het bericht één keer) en een **nieuw pogingnummer**. Dat nummer staat in de versleutelde inhoud, dus elke poging is een ander pakket.
- **Dubbele pakketten.** Elke node, repeaters ook, onthoudt een korte hash van de laatste 160 pakketten die hij zag (type en inhoud; niet het pad en niet de regio). Zie je een pakket nog eens, dan gooi je het weg: zo gaat een flood niet eindeloos rond. Een herhaling met hetzelfde pogingnummer is daarom **hetzelfde pakket** en wordt door elke repeater die het eerder zag weggegooid. Daarom krijgt ook de herhaalknop een nieuw pogingnummer (boven 3 gaat het in een extra byte achteraan; oudere ontvangers negeren die). Op een druk net vergeet een repeater een pakket sneller.
- **Route of flood.** Kent de node een route naar het contact, dan gaat het bericht **direct** langs die repeaters, zonder regio. Anders gaat het als **flood**, met de **standaardregio** (Instellingen). Flood-berichten van MeshCore-apps leren de node de route: de ontvanger stuurt het pad terug samen met de ACK.
- **Regio bij het antwoord.** Komt er een privébericht als flood binnen, dan gaan de ACK en het terugpad in dezelfde regio terug, of zonder regio als het bericht er geen had. Zo gaat een bevestiging niet verloren als de twee kanten een andere standaardregio hebben. Een flood met een regio komt alleen door repeaters die die regio kennen: sta je in een andere regio dan de repeaters tussen jullie, dan loopt het dood.
- **Wachttijd.** De node wacht per poging op de ACK: de geschatte zendtijd van het pakket plus een extra seconde. Bij een bekende route groeit die tijd met het aantal hops (bericht heen en ACK terug). Een flood weet niet hoe ver de ander zit, maar heeft de node ooit een route naar dat contact geleerd, dan telt de lengte daarvan mee, ook nadat de route is gewist. Kent hij geen route (bijvoorbeeld na een herstart), dan telt het aantal hops van de laatst gehoorde advert van dat contact. Een ver contact krijgt zo meer tijd. Daarna volgt de volgende poging, of na de laatste staat het bericht als mislukt.
- **Handmatig herhalen.** Drie keer als flood, zonder route, met steeds het volgende pogingnummer en hetzelfde tijdstip. De pauze na elke poging is langer dan de vorige (1,5×, 2× en 2,5× de gewone wachttijd), zodat een druk net tijd krijgt om rustiger te worden. Tijdens het herhalen doet een tweede tik op de knop niets.
- **Ontvangen kopieën.** De node onthoudt de laatste 8 ontvangen privéberichten (afzender, tijdstip, tekst) en toont een kopie niet nog eens. De ACK gaat wel altijd terug, ook voor een kopie.
- **Beperkingen.** Een privébericht kan maximaal 160 bytes zijn (een herhaling met pogingnummer boven 3 maximaal 158, want de extra byte moet er ook bij; is de tekst langer, dan gebruikt de node het gewone nummer). Er wachten maximaal 4 berichten tegelijk op een bevestiging; zijn ze alle vier bezet, dan geeft het oudste het op. Het kost per poging zendtijd, dus op een druk net is een herhaling op een rustiger moment vaak beter dan meteen opnieuw.

## Groepen, regio en bereik
- Een hashtag-groep krijgt zijn sleutel uit de naam (`#wandelen`); een privégroep gebruikt een eigen sleutel. `public` is de openbare groep van MeshCore.
- De **regio** (scope) is een filter voor repeaters: een bericht met regio `nl-ut` wordt alleen doorgestuurd door repeaters die die regio kennen (MeshCore 1.10 of nieuwer). De node zet de gekozen regio op alles wat hij als flood verstuurt: groepsberichten, adverts en privéberichten die als flood gaan. Een privébericht dat via een bekende route gaat, heeft geen regio. **Elke groep heeft zijn eigen regio**: de node onthoudt per groep welke regio erbij hoort (in flash, `/gscope`, dus ook na een herstart). De **standaardregio** (Instellingen) geldt voor privéberichten, adverts en groepen zonder eigen regio. De lijst met regio's in het regiomenu is je eigen lijst, voor alle groepen dezelfde; hij staat bij de favorieten op de node (`/favs.json`), dus op elke telefoon hetzelfde.
- **Zendbudget.** In de band 869,4 tot 869,65 MHz mag een zender hooguit 10% van de tijd zenden: 6 minuten per uur. De node bewaakt dat zelf en komt er in geen enkel uur overheen, ook niet vlak na een herstart. Hij kan ongeveer een halve minuut achter elkaar zenden; daarna komt er per minuut ruim 5 seconden bij en wacht een bericht zo nodig even. Bij gewoon gebruik merk je dat niet: een bericht duurt op SF7 en 62,5 kHz minder dan een seconde. Dit is vast en geen instelling.
- Komen je adverts of berichten niet aan terwijl de ontvanger wel in bereik is, probeer dan dezelfde regio als de repeaters in jouw buurt.
- Een groep of regio waar je op dat moment in zit, kun je ook verwijderen. De pagina stapt dan eerst naar een andere groep (de eerste favoriet die aanstaat, anders `public`; bij een regio: geen regio) en wist daarna de oude.
- **Pad-hashgrootte** (Instellingen → Berichten, met Expert aan): een bericht dat als flood door de mesh gaat, noteert van elke repeater onderweg een stukje van zijn sleutel. Standaard 2 bytes per repeater, dus maximaal 32 hops (de ruimte voor het pad is 64 bytes). Met 1 byte zijn dat 64 hops, met 3 bytes 21. Meer bytes betekent minder kans dat twee repeaters met dezelfde hash door elkaar worden gehaald. Kies 1 byte als repeaters in jouw buurt je berichten niet doorgeven: oudere repeater-firmware kan met langere paden niet overweg.

## Repeaters beheren
Dit staat standaard uit. Zet bij Instellingen, in de groep *Expert*, *Repeaterbeheer* aan om het tabblad *Repeaters* te zien. Dat werkt los van de Expert-schakelaar.

**Wat het doet.** De node is dan ook een MeshCore-gebruiker die met een repeater praat, zoals de officiële app. Hij logt in met het beheerderswachtwoord, vraagt de status, de buren en de versie op en stuurt opdrachten uit de MeshCore-CLI. De pagina verbergt die opdrachten achter kaarten (identiteit en locatie, radio, gedrag, adverts, contactgegevens, toegang en regio's) en toont per kaart of de wijziging is gelukt. De CLI zelf (chip *CLI*) geeft je de ruwe opdrachtregel. Een repeater kent zelf geen lijst met opdrachten, dus `help` geeft links naar de lijsten van [MeshCore](https://docs.meshcore.io/cli_commands/) en [MCRS](https://github.com/neilalexander/mcrs/blob/main/CONFIG.md).

**Gast of beheerder.** Een status, versie of buren opvragen kan elke repeater met een gastlogin zonder wachtwoord (staat er een gastwachtwoord op, dan lukt dat niet). Instellen kan alleen met het beheerderswachtwoord. Een repeater onthoudt dat je bent ingelogd in zijn werkgeheugen; herstart hij, dan moet je opnieuw inloggen. De pagina vraagt de node zelf welke sessie hij echt heeft, zodra je een repeater opent: staat er *Beheerder ingelogd* (groen), dan klopt dat; is de node niet ingelogd, bijvoorbeeld na een herstart van de node, dan staat er rood *uitgelogd*. Terwijl de node met het bewaarde wachtwoord zelf inlogt, staat er oranje *bezig met inloggen…*. Tik op *Beheerder*: onder de naam zie je of je bent ingelogd en of er een wachtwoord bewaard is (*wachtwoord bewaard*), en je kunt het wachtwoord wijzigen of uitloggen. Uitloggen vergeet alleen de sessie; het bewaarde wachtwoord blijft staan. Opdrachten uit de CLI en de instellingenkaarten gaan alleen weg als de node als beheerder is ingelogd.

**Wat niet kan.** Een deel van de opdrachten werkt in de repeater alleen via de seriële poort en niet via de radio: `stats-core`, `stats-radio`, `stats-packets`, `get acl` en `log`. De status uit het tabblad *Status* bevat de meeste getallen die je daarvan zou willen. Meldingen van de repeater (geheugen vol, zond in drukte, radio even doof, interne melding) staan daar ook.

**Snelheid.** Elke vraag en elk antwoord gaat over LoRa, dus een stap duurt seconden. Een kaart uitlezen zijn meerdere stappen na elkaar (één `get` per waarde). Na het eerste antwoord onthoudt de node het pad naar de repeater en gaat alles direct in plaats van als flood. De node wacht even lang als de MeshCore One-app: een login via flood tot 40 seconden (direct: 2,5 keer de geschatte tijd, minstens 5 seconden plus 5 per hop, hooguit 40), een status- of buren-vraag 40 seconden, een opdracht 10 seconden tot hooguit 40. Binnen die tijd stuurt hij de vraag zelf nog eens. Blijft het stil over een bekend pad, dan wist de node dat pad en volgt na een willekeurige pauze van 1 tot 3 seconden één poging als flood. Blijft de repeater dan nog stil, dan is de node uitgelogd en meldt de pagina dat. Het bewaarde wachtwoord wordt nooit zelf gewist en wordt bij de volgende vraag weer gebruikt. Een fout wachtwoord geeft geen antwoord, dus ook geen aparte melding. Een opdracht uit de CLI wordt nooit automatisch herhaald, omdat hij dan twee keer kon worden uitgevoerd.

**Wat de node bewaart.** De node houdt hooguit één repeater tegelijk als contact in het werkgeheugen (de vorige gaat eruit). Het beheerderswachtwoord bewaart hij alleen in flash als jij dat kiest (schakelaar *Bewaar op je node*, standaard aan); daarmee logt hij zelf weer in, ook na een herstart van de repeater of de node. Op je telefoon staat de lijst *Jouw repeaters* (naam en korte sleutel) en een eventueel gekozen route, nooit een wachtwoord.

**Route.** Standaard zoekt de mesh zelf de weg. In het scherm van een repeater kun je onder *Route* één repeater kiezen waar het verkeer doorheen moet (handig als de directe weg niet lukt). Die keuze staat per repeater op je telefoon. Zet je het terug op *Automatisch*, dan vergeet de node de route en leert hij een nieuwe.

**Beperkingen.** Een antwoord van een repeater is hooguit ongeveer 160 tekens. Lange uitvoer, zoals de regiolijst, wordt daarom afgekapt en de pagina meldt dat. Ook de lijst met buren komt in stukken van zes, sterkste eerst, tot 16 stuks.

**Console.** In de [console](#console) bestaat de opdracht `rpt` (`rpt list`, `rpt ping`, `rpt login`, `rpt status`, `rpt cmd` en `rpt nb`): hetzelfde, maar met de hand. Handig als je iets wilt onderzoeken.

## Meldingen
Bij Instellingen staat *Browsermeldingen*. Staat dat aan, dan gebeurt dit zolang de pagina open is:
- het aantal nieuwe berichten staat voor de titel van het tabblad, zoals `(3) MC7580`;
- er klinkt een korte toon (je browser staat dat pas toe na je eerste tik of klik op de pagina);
- je meldt alles, maar per groep kun je het uitzetten: klap de groep open in de groepenlijst en zet *Meldingen* uit (de teller in de lijst blijft staan, alleen titel, toon en pop-up zwijgen). Die keuze staat alleen in deze browser;
- een pop-up van de browser verschijnt alleen als de pagina in een *beveiligde context* draait. Dat is `https`, of `localhost`. Op `http://mc7580.local` of een IP-adres is dat niet zo, en dan toont de browser geen pop-up.

**Wat kan niet.** Een browsermelding komt niet als de pagina dicht is of als het scherm op slot zit. Echte webpush op iOS vraagt een webapp op het beginscherm met `https` en een pushserver op internet. Een ESP32 in huis kan dat niet zijn, en de pagina laadt bewust niets van buiten. Wil je toch een melding bij een dichte pagina, gebruik dan **push via ntfy** (hieronder). Op de computer kan Chrome een gewoon http-adres toch als veilig behandelen via `chrome://flags/#unsafely-treat-insecure-origin-as-secure`; zet daar het adres van je node in.

Een tabblad op de achtergrond vraagt zelf niet om nieuwe berichten. Staat *Browsermeldingen* aan, dan kijkt de pagina daarom elke 5 seconden of er iets bij is gekomen. Dat kost de node bijna niets.

**Push (ntfy), optioneel.** Onder Instellingen → Meldingen vul je zelf een server (bijvoorbeeld `ntfy.sh`) en een topic in. De node stuurt dan zelf een https-verzoek naar die server en de ntfy-app van een derde partij op je telefoon toont de melding, ook als de pagina dicht is. Zonder server en topic doet de node niets met internet. Er zijn geen standaardwaarden.
- **Groep:** alleen een push als iemand jou met @naam noemt (schakelaar *Push bij @naam* in het uitklapmenu van de groep, standaard aan). **Privégesprek:** een push bij elk bericht, tenzij je dat in het uitklapmenu van het gesprek uitzet (standaard aan zodra push aan staat).
- De melding bevat nooit de berichttekst of de afzender, alleen "Je bent genoemd in #groep" of "Nieuw privébericht".
- De verbinding is versleuteld, maar het certificaat van de server wordt niet gecontroleerd; de node kan dus niet zien of hij met de echte server praat.
- Het topic werkt als wachtwoord: wie het kent, kan meelezen en nepmeldingen sturen. Kies een topic dat niemand kan raden.
- Server, topic en de standen per groep staan in flash (`/ntfy` en `/ntfyg`). Een @naam geeft ook zonder push altijd een toon in de pagina.

## Opslag en limieten
| Wat | Waar | Hoeveel |
|---|---|---|
| Groepsberichten | werkgeheugen van de node | 200 berichten samen; bij vol gaat eerst weg wat een telefoon al heeft opgehaald (die houdt zelf 120 per groep), daarna het oudste van de groep die het verst boven zijn deel zit. Een groep met een ster mag anderhalf keer zoveel houden als een gewone groep; wat een stille groep niet gebruikt, gaat naar de drukke groepen. Privéberichten blijven het langst. Een rood aantal in de lijst betekent dat er ongelezen berichten gewist zijn |
| Groepen op de achtergrond | node | tot 8 groepen |
| Privégesprekken (naam en sleutel) | flash van de node | maximaal 6 |
| Pad-hashgrootte | flash van de node | 1, 2 of 3 bytes (standaard 2) |
| Privéberichten | werkgeheugen van de node; kopie op je telefoon | op de telefoon de nieuwste 120 per gesprek |
| Gehoorde adverts | werkgeheugen van de node; kopie op je telefoon | node 64, telefoon 400 |
| Instellingen, sleutel, favorieten | flash van de node | |

## Console
Zet bij Instellingen de schakelaar **Expert instellingen** aan en tik op *CLI*, *RX-log*, *Log* of *Stats* onder *Gereedschap* (onder de ingeklapte groepen, niet in de groep Expert zelf). Elke knop opent een eigen scherm met de naam in het kopje: de opdrachtregel, het RX-log, het live log of de *Statistieken*. De pijl gaat terug naar de instellingen. In het RX-log tik je op een pakket voor de details (hash, pad, transportcodes); de knop met de schuifjes toont de opties, waaronder *Details altijd tonen* en *Ruwe pakketten bewaren*. *Update* gaat naar de pagina voor firmware-updates. Met Expert aan komen de dingen die je anders met `set tx`, `set cad`, `set crosssite` en `settings.lock` doet in de gewone groepen: *Zendvermogen* en *Kanaal controleren (CAD)* bij Radio, en een groep *Beveiliging* met cross-site bescherming en de vergrendeling (aanzetten, ontgrendelen, wachtwoord wijzigen, uitzetten). De schakelaar Expert wordt alleen in deze browser onthouden. `help` toont alle opdrachten in twee delen. Onder *MeshCore* staan de opdrachten die je ook van een repeater kent, met dezelfde naam: `advert`, `ver`, `reboot` en `get`/`set` voor `tx`, `cad` en `radio.rxgain`. Onder *MC7580* staat wat alleen deze firmware kent, zoals `status`, `rpt`, `set screen`, `settings.lock`, `unlock` en `set crosssite on|off` (zie [Toegang en vergrendelen](#toegang-en-vergrendelen)).

### CPU-belasting en de twee kernen

De ESP32-S3 heeft twee kernen. In *Instellingen* staat het gemiddelde van beide, over 1, 5 en 15 minuten. Per kern zie je het met de opdracht `cpu` in de console:

```
cpu 1m 2% 5m 2% 15m 3% | kern0 1% kern1 4%
```

(De getallen zijn een voorbeeld.)

| Waarde | Wat het is | Hoog? Kijk dan naar |
|---|---|---|
| `1m` / `5m` / `15m` | gemiddelde van beide kernen over 1, 5 en 15 minuten | alleen `1m` hoog is een korte piek; blijven ze alle drie hoog, dan is er iets aan de hand |
| `kern0` | vooral wifi en netwerk | veel verzoeken (meerdere open pagina's), slechte wifi of steeds opnieuw verbinden |
| `kern1` | de eigen code (`loop()`): radio, berichten, bewaren, display | een druk radionetwerk of een fout in de firmware |

- De webserver mag op beide kernen draaien. Een open pagina kan dus bij allebei meetellen.
- De waarden per kern zijn een gemiddelde over ongeveer 1 minuut.
- Het zijn percentages van één kern. Is `kern1` 100% en `kern0` 0%, dan staat het gemiddelde op 50%: een vastgelopen kern lijkt daar dus minder erg dan hij is. Kijk bij twijfel altijd per kern.
- De node meet 0,1 seconde per 5 seconden. Een piek van minder dan een paar seconden kan hij missen.

## Diagnose: API-pagina's
De node heeft een paar pagina's die je gewoon in de browser kunt openen (vervang `<ip>` door het adres van je node). Handig als er iets niet klopt. `/api` toont deze lijst ook op de node zelf.

| Pagina | Wat je ziet |
|---|---|
| `/ping` | of de node leeft |
| `/api/state` | status: radio, wifi, naam, groep, versie, chiptemperatuur (`tc`, tienden °C) en accuspanning (`bv`, mV) |
| `/api/messages?ch=%23groep` | berichten van een groep (`?after=nummer` voor alleen nieuwe) |
| `/api/messages?ch=@a1b2c3d4` | berichten van een privégesprek (8 tekens van de sleutel) |
| `/api/msg?i=nummer` | details van één bericht |
| `/api/seen` | wat de node gehoord heeft per groep en regio |
| `/api/switch` | van groep wisselen (`channel`), de regio van een groep instellen (`scopeset=1&scope=…&for=<groep>`) of de standaardregio instellen (`defset=1&scope=…`) |
| `/api/adverts` | adverts die de node sinds de start heeft gehoord |
| `/api/card` | je eigen advert als hex-tekst (POST vraagt hem aan, GET geeft hem); de contactlink is `meshcore://` + die tekst |
| `/api/convs` | de privégesprekken (naam, sleutel, aantal berichten, route) |
| `/api/favs` | favorieten van de pagina |
| `/api/push` | push (ntfy): server, topic en stand per groep (GET); instellen (POST); `/api/pushmode` (stand) en `/api/pushtest` (testmelding) |
| `/api/log` | seriële log van de node (`?after=positie`) |
| `/api/rx` | ruwe lijst van ontvangen pakketten |
| `/api/hops` | ontvangststatistiek per repeater (GET); POST zet de tellers op nul |
| `/api/auth` | is inloggen aan en ben je ingelogd: `li`, `ok` (altijd bereikbaar) |
| `/api/login`, `/api/logout` | inloggen met het wachtwoord (geeft de cookie) en uitloggen (altijd bereikbaar; de rest geeft `401` zonder inlog) |
| `/api/loginset` | inlogwachtwoord aanzetten (`on=1`, `pw`, `pw2`) of uitzetten (`on=0`); werkt alleen als je ingelogd bent |
| `/api/rpt` | het laatste antwoord van een repeater (alleen bij repeaterbeheer): `st` 0 niets, 1 bezig, 2 antwoord, 3 mislukt; is de node ingelogd, dan staan ook `lk` (de repeater, 8 hex) en `lr` (de rol) erbij |
| `/api/rptout` | de node vergeet de sessie bij de repeater (POST; het bewaarde wachtwoord blijft) |

Verder gebruikt de pagina opdrachten die je niet in de browserbalk opent (`/api/send`, `/api/dm`, `/api/conv`, `/api/advert`, `/api/hash`, `/api/rpt` en andere). Delen van de uitvoer van `/api/convs` en `/api/adverts` is veilig (alleen publieke sleutels). Deel nooit de uitvoer van de identiteit-export in de instellingen: daar staat je privésleutel in.
