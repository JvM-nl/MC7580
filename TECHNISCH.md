# MC7580: technische informatie

**Nederlands** · [English](TECHNISCH.en.md)

Dit document hoort bij de [README](README.md). Daar staat wat MC7580 is en hoe je begint. Hier staat alles voor wie dieper wil: flashen, bouwen, vergrendelen, de console, privacy tot in detail en hoe de privéberichten werken. De code zelf wordt uitgelegd in [CODE.md](CODE.md).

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
De eerste keer flash je het **volledige** bestand `mc7580-merged.bin` op adres `0x0` van de Heltec V3 (ESP32-S3), via USB. Dat kan met een webflasher die een eigen `.bin` accepteert, of met `esptool`:

```
esptool.py --chip esp32s3 write_flash 0x0 mc7580-merged.bin
```

Daarna kun je updaten zonder kabel: open `http://mc7580.local/update` (of het IP-adres van je node, of Instellingen → Expert → *Update*) en kies `mc7580-upgrade.bin`. De pagina laat zien welke versie er nu op staat, toont de voortgang en controleert het bestand (controlesom); als de node weer bereikbaar is, wordt de knop *Chat herladen* actief. Je instellingen, sleutel en gesprekken blijven dan bewaard. Berichten staan in het werkgeheugen en verdwijnen bij het herstarten.

**Eerste start:** verbind met wifi `MC7580-Setup`, ga naar <http://192.168.4.1> en kies je netwerk. Daarna is de node bereikbaar op <http://mc7580.local>.

**Noodnetwerk:** valt je wifi weg terwijl de node draait (en inloggen met wachtwoord staat aan), dan komt na ongeveer een minuut het open netwerk `MC7580` op <http://192.168.4.1>. De pagina blijft op slot. Elke 2 minuten zoekt de node je wifi en gaat terug zodra die er is; ntfy en NTP werken in de tussentijd niet.

Maak vóór een update een back-up van je sleutel (Instellingen → sleutel back-up). Een mislukte flash kan de node tijdelijk onbruikbaar maken.

## Bouwen
GitHub → Actions → **Build MC7580** → Run workflow. Download daarna het artefact `MC7580-heltec-v3`:
- `mc7580-merged.bin`: voor de eerste keer flashen (adres `0x0`)
- `mc7580-upgrade.bin`: voor updates via de webpagina (`/update`)

Bij een tag zoals `v3.0` maakt de workflow ook een release met beide bestanden. De code is C++ voor PlatformIO (Arduino, ESP32-S3) op basis van MeshCore 1.19. De webpagina zit als één bestand in `app/web_page.h` (gewone HTML, CSS en JavaScript, zonder externe bibliotheken).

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
- **Wachtwoord kwijt?** Haal de stroom van de node en zet hem weer aan. De eerste vijf minuten na het opstarten staat op het inlogscherm de knop *Wachtwoord resetten* (tik twee keer om te bevestigen). Dat zet het inlogwachtwoord uit, waarna je een nieuw wachtwoord kunt instellen. Na die vijf minuten verdwijnt de knop en weigert de node de reset. Binnen die vijf minuten kan iedereen op je wifi dit doen, dus het is bedoeld voor een node op een thuisnetwerk.
- Het is nog steeds gewoon http: op je eigen wifi is het wachtwoord en de cookie af te luisteren. Het houdt nieuwsgierige huisgenoten en andere apparaten buiten, geen aanvaller die op je netwerk meeluistert.

### Verzoeken van andere websites (cross-site)
Een website op internet kan je browser proberen te laten praten met je node (`mc7580.local` of het IP-adres). Daarom weigert de node **opdrachten** (berichten sturen, instellingen wijzigen) die van een andere site komen of waarbij de hostnaam niet de node zelf is. Geldig zijn een IP-adres, `mc7580.local` of een naam zonder punt.

Het **lezen** van berichten, gesprekken en adverts is standaard niet beperkt. Wil je dat ook beschermen (tegen een aanval via DNS-rebinding), zet het dan aan in de console:
- `set crosssite on` controleert ook het lezen op dezelfde manier; `set crosssite off` zet dat weer uit; `get crosssite` toont de stand
- Staat het aan, dan werkt de pagina niet meer via een hostnaam met een punt (bijvoorbeeld `mc7580.fritz.box` of een VPN-naam). Open de node dan via het IP-adres of `mc7580.local`
- Kom je niet meer bij de pagina? Open hem via het IP-adres en typ `set crosssite off`

## Netwerk en internet
De wifi wordt alleen lokaal gebruikt: de node verbindt met jouw wifi-netwerk en de webpagina is bereikbaar op het lokale netwerk. De pagina laadt niets van buiten (geen externe scripts, lettertypen of afbeeldingen) en berichten lopen uitsluitend via LoRa, niet via internet. Eén uitzondering: tik je zelf op het wereldbolletje achter een naam (of op *Kaart* bij een repeater), dan opent je browser OpenStreetMap in een nieuw tabblad. De pagina zelf maakt die verbinding niet.

Het enige dat de node standaard van internet gebruikt is de **kloksynchronisatie via NTP**, zodat berichten de juiste tijd krijgen (en alleen als jij push aan zet, de ntfy-server die je zelf invult, zie [Meldingen](#meldingen)). Voor de klok worden deze servers gebruikt (Nederlandse tijdservers van SIDN Labs, met de Nederlandse NTP-pool als reserve):
- `ntppool1.time.nl` en `ntppool2.time.nl` (TimeNL, [time.nl](https://time.nl))
- `nl.pool.ntp.org` (reserve)

Dat is een kleine UDP-aanvraag op poort 123, na het opstarten en daarna regelmatig. Is er geen internet, dan werkt alles gewoon, alleen staat de klok dan op de tijd van je browser (bij het versturen van een bericht) en toont de statusregel een `~` in plaats van een groen vinkje.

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
- **Bezorgen:** een bericht gaat met maximaal 3 pogingen weg. Eén vinkje ✓ betekent verstuurd, twee ✓✓ betekent dat de ander het bevestigd heeft. Bij de laatste poging wist de node de bekende route, zodat het bericht als flood gaat.
- **Route:** MeshCore leert zelf de route naar een contact zodra er over en weer berichten zijn geweest. De node bewaart die route alleen in het werkgeheugen (hij verandert vaak), en op het contactkaartje zie je hem zodra hij bekend is.
- **Contactkaartje:** tik in een gesprek op de naam. Je ziet de volledige publieke sleutel, kunt een eigen naam instellen (alleen op jouw telefoon) en het gesprek verwijderen.
- **Adverts bekijken:** onderaan de lijst met berichten staat *Adverts bekijken*. Dat toont alle adverts die je node gehoord heeft, inclusief repeaters. Je telefoon bewaart er maximaal 200.

## Groepen, regio en bereik
- Een hashtag-groep krijgt zijn sleutel uit de naam (`#wandelen`); een privégroep gebruikt een eigen sleutel. `public` is de openbare groep van MeshCore.
- De **regio** (scope) is een filter voor repeaters: een bericht met regio `nl-ut` wordt alleen doorgestuurd door repeaters die die regio kennen (MeshCore 1.10 of nieuwer). De node zet de gekozen regio op alles wat hij als flood verstuurt: groepsberichten, adverts en privéberichten die als flood gaan. Een privébericht dat via een bekende route gaat, heeft geen regio.
- Komen je adverts of berichten niet aan terwijl de ontvanger wel in bereik is, probeer dan dezelfde regio als de repeaters in jouw buurt.
- Een groep of regio waar je op dat moment in zit, kun je ook verwijderen. De pagina stapt dan eerst naar een andere groep (de eerste favoriet die aanstaat, anders `public`; bij een regio: geen regio) en wist daarna de oude.
- **Pad-hashgrootte** (Instellingen → Berichten, met Expert aan): een bericht dat als flood door de mesh gaat, noteert van elke repeater onderweg een stukje van zijn sleutel. Standaard 2 bytes per repeater, dus maximaal 32 hops (de ruimte voor het pad is 64 bytes). Met 1 byte zijn dat 64 hops, met 3 bytes 21. Meer bytes betekent minder kans dat twee repeaters met dezelfde hash door elkaar worden gehaald. Kies 1 byte als repeaters in jouw buurt je berichten niet doorgeven: oudere repeater-firmware kan met langere paden niet overweg.

## Repeaters beheren
Dit staat standaard uit. Zet bij Instellingen, in de groep *Expert*, *Repeaterbeheer* aan om het tabblad *Repeaters* te zien. Dat werkt los van de Expert-schakelaar.

**Wat het doet.** De node is dan ook een MeshCore-gebruiker die met een repeater praat, zoals de officiële app. Hij logt in met het beheerderswachtwoord, vraagt de status, de buren en de versie op en stuurt opdrachten uit de MeshCore-CLI. De pagina verbergt die opdrachten achter kaarten (identiteit en locatie, radio, gedrag, adverts, contactgegevens, toegang en regio's) en toont per kaart of de wijziging is gelukt. De CLI zelf (chip *CLI*) geeft je de ruwe opdrachtregel, met `help`.

**Gast of beheerder.** Een status, versie of buren opvragen kan elke repeater met een gastlogin zonder wachtwoord (staat er een gastwachtwoord op, dan lukt dat niet). Instellen kan alleen met het beheerderswachtwoord. Een repeater onthoudt dat je bent ingelogd in zijn werkgeheugen; herstart hij, dan moet je opnieuw inloggen. De pagina merkt dat en toont dan weer *Beheer*.

**Wat niet kan.** Een deel van de opdrachten werkt in de repeater alleen via de seriële poort en niet via de radio: `stats-core`, `stats-radio`, `stats-packets`, `get acl` en `log`. De status uit het tabblad *Status* bevat de meeste getallen die je daarvan zou willen. Meldingen van de repeater (geheugen vol, zond in drukte, radio even doof, interne melding) staan daar ook.

**Snelheid.** Elke vraag en elk antwoord gaat over LoRa, dus een stap duurt seconden. Een kaart uitlezen zijn meerdere stappen na elkaar (één `get` per waarde). Na het eerste antwoord onthoudt de node het pad naar de repeater en gaat alles direct in plaats van als flood. Komt een login, status of buren-vraag toch niet aan, dan wist de node dat pad en probeert hij het één keer opnieuw als flood. Een opdracht uit de CLI wordt nooit automatisch herhaald, omdat hij dan twee keer kon worden uitgevoerd.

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
- **Groep:** alleen een push als iemand jou met @naam noemt (schakelaar *Push bij @naam* in het uitklapmenu van de groep, standaard aan). **Privégesprek:** een push bij elk bericht als je dat in het uitklapmenu van het gesprek aanzet (standaard uit).
- De melding bevat nooit de berichttekst of de afzender, alleen "Je bent genoemd in #groep" of "Nieuw privébericht".
- De verbinding is versleuteld, maar het certificaat van de server wordt niet gecontroleerd; de node kan dus niet zien of hij met de echte server praat.
- Het topic werkt als wachtwoord: wie het kent, kan meelezen en nepmeldingen sturen. Kies een topic dat niemand kan raden.
- Server, topic en de standen per groep staan in flash (`/ntfy` en `/ntfyg`). Een @naam geeft ook zonder push altijd een toon in de pagina.

## Opslag en limieten
| Wat | Waar | Hoeveel |
|---|---|---|
| Groepsberichten | werkgeheugen van de node | 200 berichten samen; bij vol gaan eerst de oudste van gewone groepen weg, dan van favorieten |
| Groepen op de achtergrond | node | tot 8 groepen |
| Privégesprekken (naam en sleutel) | flash van de node | maximaal 6 |
| Pad-hashgrootte | flash van de node | 1, 2 of 3 bytes (standaard 2) |
| Privéberichten | werkgeheugen van de node; kopie op je telefoon | op de telefoon de nieuwste 120 per gesprek |
| Gehoorde adverts | werkgeheugen van de node; kopie op je telefoon | node 64, telefoon 200 |
| Instellingen, sleutel, favorieten | flash van de node | |

## Console
Zet bij Instellingen de schakelaar **Expert instellingen** aan en tik op *CLI*, *RX-log*, *Log* of *Stats* onder *Gereedschap* (onder de ingeklapte groepen, niet in de groep Expert zelf). Elke knop opent een eigen scherm met de naam in het kopje: de opdrachtregel, het RX-log, het live log of de *Ontvangst statistieken*. Het kruisje gaat terug naar de instellingen. *Update* gaat naar de pagina voor firmware-updates. Met Expert aan komen de dingen die je anders met `set tx`, `set cad`, `set crosssite` en `lock` doet in de gewone groepen: *Zendvermogen* en *Kanaal controleren (CAD)* bij Radio, en een groep *Beveiliging* met cross-site bescherming en de vergrendeling (aanzetten, ontgrendelen, wachtwoord wijzigen, uitzetten). De schakelaar Expert wordt alleen in deze browser onthouden. `help` toont alle opdrachten, onder meer `advert`, `lock`, `unlock`, `get`/`set` voor radio-instellingen zoals `cad` en `tx`, en `set crosssite on|off` (zie [Toegang en vergrendelen](#toegang-en-vergrendelen)).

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
| `/api/push` | push (ntfy): server, topic en stand per groep (GET); instellen (POST); `/api/pushmode` (stand) en `/api/pushtest` (testmelding) |
| `/api/log` | seriële log van de node (`?after=positie`) |
| `/api/rx` | ruwe lijst van ontvangen pakketten |
| `/api/hops` | ontvangststatistiek per repeater (GET); POST zet de tellers op nul |
| `/api/auth` | is inloggen aan en ben je ingelogd: `li`, `ok` (altijd bereikbaar) |
| `/api/login`, `/api/logout` | inloggen met het wachtwoord (geeft de cookie) en uitloggen (altijd bereikbaar; de rest geeft `401` zonder inlog) |
| `/api/loginset` | inlogwachtwoord aanzetten (`on=1`, `pw`, `pw2`) of uitzetten (`on=0`); werkt alleen als je ingelogd bent |
| `/api/rpt` | het laatste antwoord van een repeater (alleen bij repeaterbeheer): `st` 0 niets, 1 bezig, 2 antwoord, 3 mislukt |

Verder gebruikt de pagina opdrachten die je niet in de browserbalk opent (`/api/send`, `/api/dm`, `/api/conv`, `/api/advert`, `/api/hash`, `/api/rpt` en andere). Delen van de uitvoer van `/api/convs` en `/api/adverts` is veilig (alleen publieke sleutels). Deel nooit de uitvoer van de identiteit-export in de instellingen: daar staat je privésleutel in.
