# MC7580

**Nederlands** · [English](README.en.md)

Chat via LoRa-mesh, vanuit je browser. MC7580 is firmware voor de **Heltec V3** die van het apparaatje een kleine chat-server maakt: je verbindt met je eigen wifi, opent een webpagina op je telefoon of computer en praat mee met **MeshCore**-groepen, of stuurt een **privébericht** naar iemand anders in de mesh. Er is geen app, account of internet voor nodig.

<p align="center">
<img src="docs/groep.png" width="23%" alt="Een groepsgesprek">
<img src="docs/groepenlijst.png" width="23%" alt="De lijst met groepen">
<img src="docs/berichten.png" width="23%" alt="De lijst met privégesprekken">
<img src="docs/privebericht.png" width="23%" alt="Een privébericht">
</p>

<sub>De voorbeeldschermen zijn anoniem: de namen en berichten zijn verzonnen.</sub>

## Wat heb je nodig
- Een **Heltec V3** met antenne (alleen dit apparaat wordt ondersteund)
- Een wifi-netwerk thuis
- Een telefoon of computer met een browser

## Snel starten
1. **Flash de firmware.** Download `mc7580-merged.bin` bij [Releases](../../releases) en zet die op je Heltec V3 (stap voor stap in [TECHNISCH.md](TECHNISCH.md#flashen-en-updaten)).
2. **Verbind met wifi.** Kies op je telefoon het netwerk `MC7580-Setup`, open <http://192.168.4.1> en kies je eigen wifi.
   Valt je wifi later weg (router of stroom uit) en staat inloggen met wachtwoord aan, dan zet de node na ongeveer een minuut een open noodnetwerk `MC7580` aan, bereikbaar op <http://192.168.4.1>. Elke 2 minuten zoekt hij je wifi (nooit zolang er een telefoon op het noodnetwerk zit) en schakelt terug zodra hij die ziet. Zonder wachtwoord komt er geen noodnetwerk.
3. **Chat.** Open daarna <http://mc7580.local> in je browser. Kies een naam bij de instellingen en je kunt meepraten.

Tip: zet de pagina op je beginscherm (Deel → Zet op beginscherm), dan opent hij als een app.

## Wat kun je ermee

### Groepen
- Praat mee in hashtag-groepen (zoals `#wandelen`) en in `public`. Een groep maak je met **+ Nieuwe groep**.
- Een **privégroep** met een eigen sleutel is alleen te lezen voor wie de sleutel heeft.
- De **regio** (bijvoorbeeld `nl-ut`) bepaalt hoe ver je bericht de mesh in gaat.
- Je ziet per groep hoeveel nieuwe berichten er zijn. Een **NIEUW**-lijn laat zien waar je gebleven was.
- Veeg een bericht naar links om erop te antwoorden. Bij elk bericht zie je via hoeveel repeaters het kwam.

### Berichten
- Stuur een **privébericht** aan één persoon met **+ Nieuw bericht**. Alleen jullie tweeën kunnen het lezen.
- Dit werkt zodra jullie elkaars **advert** (naam en sleutel) hebben ontvangen. MC7580 stuurt jouw advert automatisch mee als je een gesprek begint. Zelf sturen kan ook: open de lijst met je gesprekken (tabblad *Berichten*) en tik onderaan op *Mijn advert versturen*. Komt een advert niet aan, dan kun je de naam en sleutel van de ander ook zelf invullen bij *Nieuw bericht*.
- Twee vinkjes ✓✓ betekenen dat het bericht is aangekomen. Lukt het niet, dan probeert de node het een paar keer opnieuw.
- Tik bovenin een gesprek op de naam voor het **contactkaartje**: geef iemand een eigen naam, kopieer de sleutel of bekijk de route.
- Komt een advert niet aan (bijvoorbeeld omdat repeaters hem filteren of hij maar een paar hops ver komt)? Kies bij **+ Nieuw bericht** voor *Naam en sleutel invoeren* en vul de naam en de publieke sleutel van de ander zelf in.
- Onderaan de lijst met berichten staan de **adverts** die je node gehoord heeft.
- Heeft een afzender in zijn advert een **locatie** meegestuurd, dan staat er een klein **wereldbolletje** achter zijn naam in de chat. Tik erop om de locatie op de kaart (OpenStreetMap) te openen. Zonder bekende locatie zie je geen bolletje.

### Repeaters beheren (optioneel)
Zet bij Instellingen, in de groep **Expert**, **Repeaterbeheer** aan (dat kan ook met Expert uit). Bovenaan de instellingen verschijnt dan het tabblad *Repeaters*.
- Je ziet de repeaters die je zelf toevoegde en de repeaters die je node in de buurt hoort (tot 3 hops ver). Zoeken en filteren kan.
- Tik op een repeater voor de **status** (spanning, bedrijfstijd, zendtijd, ruisvloer, aantallen, meldingen), de **versie**, de **buren** die hij hoort en een **ping**. Dat werkt voor elke repeater.
- Met het **beheerderswachtwoord** kun je de repeater ook **instellen**: naam en plaats, radio, gedrag, adverts, contactgegevens, wachtwoorden en regio's. Elke kaart laat zien of een wijziging is gelukt. Wie de opdrachten van MeshCore kent, kan ook de **CLI** (terminal) gebruiken.
- Elke opdracht aan een repeater duurt een paar seconden, want vraag en antwoord gaan over LoRa.
- Het beheerderswachtwoord wordt op de node bewaard, dus je vult het maar één keer in. Je telefoon krijgt het nooit te zien. De node logt zelf weer in, ook na een herstart van de repeater en op een andere telefoon. Wissen kan onder de repeater met *Bewaard wachtwoord wissen*. Wie de pagina kan openen, kan de repeater dan beheren: zet daarom bij Instellingen → Beveiliging het *Inlogwachtwoord* aan.

### Handig om te weten
- Je telefoon bewaart de laatste berichten, ook als je de node uitzet.
- Bij de instellingen vind je je naam, de radio, wifi en een back-up van je sleutel. De lijst met adverts die je gehoord hebt (*Adverts bekijken*) staat onder je gesprekken.
- Op het kleine schermpje van de Heltec zie je de eerste 30 seconden het wifi-netwerk en het adres.
- **Meldingen:** ga naar Instellingen → Meldingen.
  - **Browsermeldingen:** zet de schakelaar aan en je hoort een toon en ziet het aantal nieuwe berichten in de titel van het tabblad. Dit werkt alleen zolang de pagina open staat. Op een iPhone of iPad pauzeert iOS de pagina zodra je naar een andere app gaat of het scherm vergrendelt.
  - **Push naar je telefoon (optioneel):** wil je ook een melding als de pagina dicht is, dan kan dat via de gratis app **ntfy** van een derde partij. Installeer de app, vul bij *Push naar je telefoon* een server (bijvoorbeeld ntfy.sh) en een topic in, en de node stuurt de melding daarheen. Zonder die gegevens doet de node niets met internet.
    - **Per groep of gesprek:** bij een groep krijg je alleen een push als iemand jou met @naam noemt (schakelaar *Push bij @naam* in het uitklapmenu van de groep, standaard aan). Een privégesprek stuurt bij elk bericht een push als je dat daar aanzet (standaard uit).
    - **Privacy:** de melding bevat nooit de tekst of de afzender, alleen "Je bent genoemd in #groep" of "Nieuw privébericht". De verbinding is versleuteld, maar het certificaat van de server wordt niet gecontroleerd.
- **Instellingen opgeruimd:** de groepen in Instellingen (Radio, Berichten, Meldingen, Weergave, Wifi, Beveiliging en Expert) staan dicht. Tik op een groep om hem open te klappen; er is steeds maar één groep open.
- **Inlogwachtwoord**: wil je dat alleen jij je node kunt gebruiken, zet dan bij Instellingen → Beveiliging de schakelaar *Inlogwachtwoord* aan en typ het wachtwoord twee keer. Daarna log je opnieuw in op de node met het wachtwoord dat je net hebt gemaakt. Je telefoon onthoudt het, dus dat doe je maar één keer. Met het slot links boven (in de lijst met groepen) vergrendel je de pagina weer; je moet dan opnieuw inloggen. Wachtwoord kwijt? Haal de stroom van de node en zet hem weer aan: de eerste vijf minuten staat op het inlogscherm de knop *Wachtwoord resetten*.
- **Expert** (Instellingen → Expert): zet de schakelaar *Expert instellingen* aan en de gewone instellingen worden uitgebreid met:
  - Radio: zendvermogen en kanaalcontrole (CAD)
  - Berichten: pad-hashgrootte
  - Beveiliging: cross-site bescherming en het vergrendelen van de instellingen
  - Gereedschap (onder de groepen): CLI, RX-log, Log, Stats en de firmware-update

## Let op: gebruik op eigen risico
Dit is een hobbyproject, aangeboden zoals het is (zie `license.txt`: zonder enige garantie).
- Het is onafhankelijk en geen officieel onderdeel van MeshCore.
- Standaard is er **geen inlog**: iedereen op jouw wifi kan lezen en schrijven. Gebruik de node niet op een wifi-netwerk dat je niet vertrouwt. Je kunt hem vergrendelen (zie [TECHNISCH.md](TECHNISCH.md#toegang-en-vergrendelen)).
- Berichten in groepen zijn niet privé: wie de groep kent, leest mee. Verstuur geen gevoelige informatie.
- Jij bent zelf verantwoordelijk voor de radio-instellingen (frequentie, zendvermogen en zendtijd) binnen de regels van jouw land.
- Een mislukte update kan de node tijdelijk onbruikbaar maken. Maak eerst een back-up van je sleutel (Instellingen → sleutel back-up).

## Privacy in het kort
- De pagina laadt **niets van internet**. Berichten lopen alleen via LoRa.
- Het enige internetgebruik is de klok (NTP), zodat berichten de juiste tijd krijgen.
- Je berichten staan op je eigen telefoon. De node houdt ze alleen in het werkgeheugen, en na een herstart zijn ze weg.
- De node verstuurt geen locatie. Een advert bevat alleen je naam en je publieke sleutel.
- Zet je **push (ntfy)** aan, dan verandert dit: de node maakt dan verbinding met de ntfy-server die jij invult. Die dienst is van een derde partij en ziet je IP-adres, je topic en wanneer er een melding komt. De melding zelf bevat nooit de berichttekst of de afzender, alleen "Je bent genoemd in #groep" of "Nieuw privébericht". Kies een topic dat niemand kan raden, want wie het topic kent, kan meelezen. Zet je push uit, dan doet de node weer niets met internet behalve de klok.
- Een repeaterwachtwoord staat, als je dat kiest, in het geheugen van je node. Je kunt het altijd wissen.

Alle details staan in [TECHNISCH.md](TECHNISCH.md#privacy).

## Meer weten
In [TECHNISCH.md](TECHNISCH.md) staat alles voor wie dieper wil: flashen en updaten, bouwen, vergrendelen, de console, diagnosepagina's, privacy tot in detail en hoe privéberichten werken.

Wil je de code lezen of aanpassen? In [CODE.md](CODE.md) staat wat elk onderdeel doet en waarom het zo is gebouwd.

## Dank en licenties
MC7580 is gebouwd op [MeshCore](https://github.com/meshcore-dev/MeshCore) (MIT, Scott Powell / rippleradios.com) en gebruikt onder meer RadioLib, ESPAsyncWebServer, de Adafruit SSD1306/GFX-bibliotheken, Crypto, RTClib en Orson Peters' ed25519 (zie `lib/ed25519/license.txt`), elk onder hun eigen licentie. Alle code in de webpagina is zelf geschreven. De vormgeving is geïnspireerd door bekende chat-apps, maar er is geen code, lettertype of beeldmateriaal van andere apps gebruikt, en MC7580 heeft er geen verband mee.
