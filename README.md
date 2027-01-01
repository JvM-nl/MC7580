# MC7580

**Nederlands** · [English](README.en.md)

Chat via LoRa-mesh, vanuit je browser. MC7580 is firmware voor de **Heltec V3** die van het apparaatje een kleine chat-server maakt: je verbindt met je eigen wifi, opent een webpagina op je telefoon of computer en praat mee met **MeshCore**-groepen, of stuurt een **privébericht** naar iemand anders in de mesh. Er is geen app, account of internet voor nodig.

> **Over dit project.** MC7580 is een eigen project, gemaakt voor mezelf op een **Heltec V3**: iets wat ik zelf graag wilde hebben. Ik deel de code omdat anderen er misschien ook plezier van hebben, of het kunnen gebruiken als idee of als beginpunt voor iets mooiers. Het is geen product en er is geen garantie of ondersteuning.
>
> **Getest is alleen de Heltec V3.** Omdat er naar gevraagd is, staat er ook een bouw voor de **Heltec V4** (met OLED) bij. Die is gemaakt met de pinnen en radio-aansturing uit MeshCore, maar **nog niet getest op een echte V4**. Gebruik hem op eigen risico, en laat gerust weten wat wel of niet werkt.

<p align="center">
<img src="docs/groep.png" width="23%" alt="Een groepsgesprek">
<img src="docs/groepenlijst.png" width="23%" alt="De lijst met groepen">
<img src="docs/berichten.png" width="23%" alt="De lijst met privégesprekken">
<img src="docs/privebericht.png" width="23%" alt="Een privébericht">
</p>

<sub>De voorbeeldschermen zijn anoniem: de namen en berichten zijn verzonnen.</sub>

## Wat heb je nodig
- Een **Heltec V3** met antenne (getest), of een **Heltec V4 met OLED** (niet getest, zie hierboven)
- Een wifi-netwerk thuis
- Een telefoon of computer met een browser

## Flashen
De eerste keer zet je MC7580 erop met de webflasher van MeshCore. Je hoeft niets te installeren.

1. Download bij [Releases](../../releases) het bestand voor je bord: `mc7580-v3-merged.bin` of `mc7580-v4-merged.bin`.
2. Sluit de antenne aan en verbind je Heltec met een USB-datakabel met je computer.
3. Open <https://meshcore.io/flasher> in **Chrome** of **Edge**.
4. Klik bovenin op **Custom Firmware** (op een smal scherm alleen het icoon van een blaadje met een vraagteken). Je bestanden openen meteen: kies het `merged.bin`-bestand dat je net hebt gedownload.
5. De flasher meldt dat het een *merged* bestand is en zet **Erase Flash** zelf aan. Dat klopt, laat het zo en ga door.
6. Klik op **Flash** en kies de USB-poort van je Heltec.
7. Klaar? Ga verder met *Verbind met wifi* hieronder.

**Let op:** hierbij wordt het hele bord gewist, ook je sleutel en instellingen. Staat er al MeshCore of MC7580 op en wil je je sleutel houden, bewaar die dan eerst.

Wordt het bord niet gevonden? Houd **PRG** ingedrukt, druk kort op **RST**, laat **PRG** los en probeer het opnieuw. Updaten doe je daarna zonder kabel, met het bestand waar `upgrade` in de naam staat ([uitleg](TECHNISCH.md#flashen-en-updaten)).

## Snel starten
1. **Flash de firmware**, zie [Flashen](#flashen) hierboven. Neem altijd het bestand dat bij jouw bord hoort: de bestanden voor de Heltec V3 en V4 (niet getest) zijn niet uitwisselbaar.
2. **Verbind met wifi.** Kies op je telefoon het netwerk `MC7580-Setup`, open <http://192.168.4.1> en kies je eigen wifi.
   Valt je wifi later weg (router of stroom uit) en staat inloggen met wachtwoord aan, dan zet de node na ongeveer een minuut een open noodnetwerk `MC7580` aan, bereikbaar op <http://192.168.4.1>. Elke 2 minuten zoekt hij je wifi (nooit zolang er een telefoon op het noodnetwerk zit) en schakelt terug zodra hij die ziet. Zonder wachtwoord komt er geen noodnetwerk: krijgt je wifi een andere naam of een ander wachtwoord terwijl de node draait, haal dan de stroom van de node en zet hem weer aan. Hij start dan `MC7580-Setup`, zodat je de nieuwe gegevens kunt invullen.
3. **Chat.** Open daarna <http://mc7580.local> in je browser. Kies een naam bij de instellingen en je kunt meepraten. Twee nodes op één netwerk? Geef ze elk een eigen hostnaam (Instellingen → Wifi, met Expert aan): bij `dwst` is het adres <http://dwst.local>. Leeg laten betekent `mc7580`.

Tip: zet de pagina op je beginscherm (Deel → Zet op beginscherm), dan opent hij als een app. Heb je Android? Zie [Als app op je startscherm](PROBLEMEN.md#als-app-op-je-startscherm).

**Lukt er iets niet**, bijvoorbeeld de wifi? Kijk in [PROBLEMEN.md](PROBLEMEN.md). Daar staat per probleem wat je kunt doen, en wat elke regel in het log betekent.

## Wat kun je ermee

### Groepen
- Praat mee in hashtag-groepen (zoals `#wandelen`) en in `public`. Een groep maak je met **+ Nieuwe groep**.
- Een **privégroep** met een eigen sleutel is alleen te lezen voor wie de sleutel heeft.
- De **regio** (bijvoorbeeld `nl-ut`) bepaalt hoe ver je bericht de mesh in gaat. **Elke groep heeft zijn eigen regio**: `#gelderland` kan `nl-ge` zijn, `public` `nl` en `#markthuis` `nl-ut`. Je kiest hem met de regio-knop bovenin de groep. Daar staat **één eigen lijst met regio's, voor alle groepen dezelfde**: je voegt er zelf een toe (*Voeg toe*), tikt op een regio om hem voor deze groep te kiezen en haalt hem met het kruisje weer uit de lijst. De regio van elke groep blijft **bewaard**, ook na een herstart van de node. Onderaan staat de **standaardregio**: die gebruiken privéberichten, adverts en groepen zonder eigen regio (ook te zien bij Instellingen → Berichten).
- Op je telefoon begint de app met de groepenlijst, zodat je eerst ziet wat je gemist hebt.
- Je ziet per groep hoeveel nieuwe berichten er zijn. Staat er een paarse **@** naast de teller, dan heeft iemand jou genoemd. Een **NIEUW**-lijn laat zien waar je gebleven was. Lees je iets terug, dan zie je bovenin van welke dag de berichten zijn, en op het pijltje naar beneden hoeveel er intussen zijn bijgekomen.
- Veeg een bericht naar links om erop te antwoorden. Tik op een bericht voor de details: regio, hops en onder **Gehoord via** de repeaters waarlangs het kwam (maximaal tien; tik op een van de eerste vier voor het pad, tot 20 hops). Van oudere berichten is alleen de eerste kopie bewaard; dat staat er dan bij.

### Berichten
- Stuur een **privébericht** aan één persoon met **+ Nieuw bericht**. Alleen jullie tweeën kunnen het lezen.
- Dit werkt zodra jullie elkaars **advert** (naam en sleutel) hebben ontvangen. MC7580 stuurt jouw advert automatisch mee als je een gesprek begint. Zelf sturen kan ook: open de lijst met je gesprekken (tabblad *Berichten*) en tik onderaan op *Mijn advert versturen*. Komt een advert niet aan, dan kun je de naam en sleutel van de ander ook zelf invullen bij *Nieuw bericht*, of daar de `meshcore://`-link van de ander plakken (naam en sleutel worden dan ingevuld). Jouw eigen link kopieer je met *Mijn contactlink kopiëren*, onder *Adverts* in dezelfde lijst.
- Twee vinkjes ✓✓ betekenen dat het bericht is aangekomen. Lukt het niet, dan probeert de node het een paar keer opnieuw. Zijn de pogingen over een bekende route mislukt, dan wist de node die route en gaat het bericht als flood. Bij een mislukt bericht doet de herhaalknop (↻) dat meteen en probeert daarna nog drie keer als flood, met steeds een langere pauze.
- Tik bovenin een gesprek op de naam voor het **contactkaartje**: geef iemand een eigen naam, kopieer de sleutel of bekijk de route.
- Komt een advert niet aan (bijvoorbeeld omdat repeaters hem filteren of hij maar een paar hops ver komt)? Kies bij **+ Nieuw bericht** voor *Naam en sleutel invoeren* en vul de naam en de publieke sleutel van de ander zelf in.
- Onderaan de lijst met berichten staan de **adverts** die je node gehoord heeft.
- Heeft een afzender in zijn advert een **locatie** meegestuurd, dan staat er een klein **wereldbolletje** achter zijn naam in de chat. Tik erop om de locatie op de kaart (OpenStreetMap) te openen. Zonder bekende locatie zie je geen bolletje.

### Repeaters beheren (optioneel)
Zet bij Instellingen, in de groep **Expert**, **Repeaterbeheer** aan (dat kan ook met Expert uit). Bovenaan de instellingen verschijnt dan het tabblad *Repeaters*.
- Je ziet de repeaters die je zelf toevoegde en de repeaters die je node in de buurt hoort (alle, direct, of dichtbij: 1 tot 4 hops). Zoeken kan ook.
- Tik op een repeater voor de **status** (spanning, bedrijfstijd, zendtijd, ruisvloer, aantallen, meldingen), de **versie**, de **buren** die hij hoort en een **ping**. Dat werkt voor elke repeater.
- Met het **beheerderswachtwoord** kun je de repeater ook **instellen**: naam en plaats, radio, gedrag, adverts, contactgegevens, wachtwoorden en regio's. Elke kaart laat zien of een wijziging is gelukt. Wie de opdrachten van MeshCore kent, kan ook de **CLI** (terminal) gebruiken.
- Elke opdracht aan een repeater duurt een paar seconden, want vraag en antwoord gaan over LoRa.
- **Geen antwoord?** De node wacht even lang als de MeshCore One-app (een login of status tot 40 seconden) en stuurt de vraag binnen die tijd zelf nog eens. Blijft een vraag over een bekend pad zonder antwoord, dan volgt na een korte willekeurige pauze (1 tot 3 seconden) nog een poging via flood. Blijft de repeater dan stil, dan ben je uitgelogd en zegt de pagina dat in een melding. Een bewaard wachtwoord blijft altijd staan (alleen de knop *Bewaard wachtwoord wissen* haalt het weg) en wordt bij de volgende vraag vanzelf weer gebruikt. Tik op *Beheerder* om te zien of je node echt is ingelogd (rood *uitgelogd* na een herstart van de node), of er een wachtwoord bewaard is, het wachtwoord te wijzigen of uit te loggen. Een fout wachtwoord geeft geen aparte melding: de repeater antwoordt dan gewoon niet.
- **Meldingen in de status** laat de repeater zelf zetten en ze blijven staan tot hij herstart. Ze zeggen dus dat iets sinds de laatste herstart minstens één keer is gebeurd, niet dat het nu nog speelt:
  - *Geheugen vol*: de repeater had even geen ruimte meer voor een pakket.
  - *Zond in drukte*: hij moest zenden terwijl het kanaal bezet was en wachtte te lang.
  - *Radio even doof*: de radio stond langer dan 8 seconden niet in ontvangst, bijvoorbeeld na een lange zending of veel verkeer. Loopt het getal bij *Ontvangen* daarna gewoon door, dan was het een korte hapering. Staat dat getal stil terwijl het druk is, herstart dan de repeater.
  - *Interne melding*: een andere interne foutmelding van de repeater.
- Het beheerderswachtwoord wordt op de node bewaard, dus je vult het maar één keer in. Je telefoon krijgt het nooit te zien. De node logt zelf weer in, ook na een herstart van de repeater en op een andere telefoon. Wissen kan onder de repeater met *Bewaard wachtwoord wissen*. Wie de pagina kan openen, kan de repeater dan beheren: zet daarom bij Instellingen → Beveiliging het *Inlogwachtwoord* aan.

### Handig om te weten
- Je telefoon bewaart de laatste berichten, ook als je de node uitzet.
- Bij de instellingen vind je je naam, de radio, wifi en een back-up van je sleutel. De lijst met adverts die je gehoord hebt (*Adverts bekijken*) staat onder je gesprekken.
- Op het kleine schermpje van de Heltec zie je de eerste 30 seconden het wifi-netwerk en het adres. Een andere tijd, of altijd aan, kies je bij Instellingen → Weergave → *Schermpje van de node*. De PRG-knop zet het weer aan.
- **Drukte-streep:** onder de statusregel bovenin zie je een dunne streep die laat zien hoe druk het in de lucht is. De node telt de zendtijd van alle pakketten die hij de laatste minuut hoorde, van alle groepen. De kleur gaat van groen (onder 5%) via geel (5 tot 10%) en oranje (10 tot 15%) naar rood (boven 15%). Het is een schatting van wat jouw node ontvangt, dus geen meting van het hele netwerk. Op een computer zie je het percentage als je de muis boven de streep houdt.
- **Taal:** de pagina is er in het Nederlands, Engels en Duits (Instellingen → Weergave → *Taal*). Op *Automatisch* volgt hij de taal van je telefoon. De keuze geldt per telefoon of computer. Het log en sommige meldingen van de node zelf blijven Nederlands.
- **Enter-toets:** op een telefoon begint Enter een nieuwe regel, op een computer verstuurt hij je bericht. Je kiest het zelf bij Instellingen → Berichten → *Enter verstuurt*.
- **Klok:** de node haalt de tijd via internet (NTP), of via je router als internet niet antwoordt. Werkt geen van beide, dan zie je bovenin een rood kruisje ✗ in plaats van het groene vinkje. De pagina zet dan de klok van de node op de tijd van je telefoon. Blijft het kruisje staan, [kijk dan hier](PROBLEMEN.md#de-klok-een-rood-kruisje).
- **Meldingen:** ga naar Instellingen → Meldingen.
  - **Browsermeldingen:** zet de schakelaar aan en je hoort een toon en ziet het aantal nieuwe berichten in de titel van het tabblad. Muziek van andere apps speelt gewoon door; staat je telefoon op stil, dan hoor je de toon niet. Dit werkt alleen zolang de pagina open staat. Op een iPhone of iPad pauzeert iOS de pagina zodra je naar een andere app gaat of het scherm vergrendelt.
  - **Push naar je telefoon (optioneel):** wil je ook een melding als de pagina dicht is, dan kan dat via de gratis app **ntfy** van een derde partij. Installeer de app, vul bij *Push naar je telefoon* een server (bijvoorbeeld ntfy.sh) en een topic in, en de node stuurt de melding daarheen. Zonder die gegevens doet de node niets met internet.
    - **Per groep of gesprek:** bij een groep krijg je alleen een push als iemand jou met @naam noemt (schakelaar *Push bij @naam* in het uitklapmenu van de groep, standaard aan). Een privégesprek stuurt bij elk bericht een push, tenzij je dat daar uitzet (standaard aan zodra push aan staat).
    - **Privacy:** de melding bevat nooit de tekst of de afzender, alleen "Je bent genoemd in #groep" of "Nieuw privébericht". De verbinding is versleuteld, maar het certificaat van de server wordt niet gecontroleerd.
- **Instellingen opgeruimd:** de groepen in Instellingen (Radio, Berichten, Meldingen, Weergave, Wifi, Beveiliging en Expert) staan dicht. Tik op een groep om hem open te klappen; er is steeds maar één groep open.
- **Opslaan en herstarten:** wat je in de instellingen aanpast (schuiven en velden) geldt pas als je op *Opslaan en herstarten* tikt. Verlaat je het menu zonder op te slaan, dan springt alles terug. Alleen wat er *Werkt direct* bij heeft (meldingen in deze browser, Expert, Repeaterbeheer en de drie beveiligingsschuiven) werkt direct. De donkere modus wisselt meteen op het scherm en wordt bewaard bij opslaan.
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
- Een mislukte update kan de node tijdelijk onbruikbaar maken. Maak eerst een back-up van je sleutel (Instellingen → tik op je naam → *Private sleutel*).

## Privacy in het kort
- De pagina laadt **niets van internet**. Berichten lopen alleen via LoRa.
- Het enige internetgebruik is de klok (NTP), zodat berichten de juiste tijd krijgen.
- Je berichten staan op je eigen telefoon. De node houdt ze alleen in het werkgeheugen, en na een herstart zijn ze weg.
- De node verstuurt geen locatie. Een advert bevat alleen je naam en je publieke sleutel.
- Zet je **push (ntfy)** aan, dan verandert dit: de node maakt dan verbinding met de ntfy-server die jij invult. Die dienst is van een derde partij en ziet je IP-adres, je topic en wanneer er een melding komt. De melding zelf bevat nooit de berichttekst of de afzender, alleen "Je bent genoemd in #groep" of "Nieuw privébericht". Kies een topic dat niemand kan raden, want wie het topic kent, kan meelezen. Zet je push uit, dan doet de node weer niets met internet behalve de klok.
- Een repeaterwachtwoord staat, als je dat kiest, in het geheugen van je node. Je kunt het altijd wissen.

Alle details staan in [TECHNISCH.md](TECHNISCH.md#privacy).

## Meer weten
Werkt er iets niet, dan staat in [PROBLEMEN.md](PROBLEMEN.md) hoe je het zelf oplost. Je komt er ook via het pijltje achter het versienummer, onderaan bij Instellingen: daar staan alle documenten bij elkaar.

In [TECHNISCH.md](TECHNISCH.md) staat alles voor wie dieper wil: flashen en updaten, bouwen, vergrendelen, de console, diagnosepagina's, privacy tot in detail en hoe privéberichten werken.

Wil je de code lezen of aanpassen? In [CODE.md](CODE.md) staat wat elk onderdeel doet en waarom het zo is gebouwd.

## Dank en licenties
**Testers en meedenkers:**
- **KH**: testen en het nalezen van de Engelse tekst
- **MSJL**: de opmerking over de Nederlandse NTP-server
- **F242**: het testen van de klok achter een FRITZ!Box, waardoor de NTP-functie nu robuuster is
- **[HarmvandenBrink](https://github.com/HarmvandenBrink/MC7580)**: het aan de praat krijgen van de Heltec V4 in zijn eigen fork, de oplossing voor het schermpje van de V4 en het idee om zelf te kiezen hoe lang het schermpje aan blijft
- **Z80**: het testen van het repeaterbeheer, waardoor dat verder is uitgewerkt en nu soepeler werkt
- **Ton**: het helpen aan de oplossing voor lastige wifinetwerken en het testen ervan
- **Claude** (Anthropic): de vele uren samen en de geweldige discussies tijdens het bouwen

MC7580 is gebouwd op [MeshCore](https://github.com/meshcore-dev/MeshCore) (MIT, Scott Powell / rippleradios.com) en gebruikt onder meer RadioLib, ESPAsyncWebServer, de Adafruit SSD1306/GFX-bibliotheken, Crypto, RTClib en Orson Peters' ed25519 (zie `lib/ed25519/license.txt`), elk onder hun eigen licentie. Alle code in de webpagina is zelf geschreven. De vormgeving is geïnspireerd door bekende chat-apps, maar er is geen code, lettertype of beeldmateriaal van andere apps gebruikt, en MC7580 heeft er geen verband mee.
