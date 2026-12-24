# MC7580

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
- Dit werkt zodra jullie elkaars **advert** (naam en sleutel) hebben ontvangen. MC7580 stuurt jouw advert automatisch mee als je een gesprek begint, en je kunt hem ook zelf sturen bij de instellingen.
- Twee vinkjes ✓✓ betekenen dat het bericht is aangekomen. Lukt het niet, dan probeert de node het een paar keer opnieuw.
- Tik bovenin een gesprek op de naam voor het **contactkaartje**: geef iemand een eigen naam, kopieer de sleutel of bekijk de route.

### Handig om te weten
- Je telefoon bewaart de laatste berichten, ook als je de node uitzet.
- Bij de instellingen vind je je naam, de radio, wifi, een back-up van je sleutel en de lijst met adverts die je gehoord hebt.
- Op het kleine schermpje van de Heltec zie je de eerste 30 seconden het wifi-netwerk en het adres.

## Let op: gebruik op eigen risico
Dit is een hobbyproject, aangeboden zoals het is (zie `license.txt`: zonder enige garantie).
- Het is onafhankelijk en geen officieel onderdeel van MeshCore.
- Standaard is er **geen inlog**: iedereen op jouw wifi kan lezen en schrijven. Gebruik de node niet op een wifi-netwerk dat je niet vertrouwt. Je kunt hem vergrendelen (zie [TECHNISCH.md](TECHNISCH.md#toegang-en-vergrendelen)).
- Berichten in groepen zijn niet privé: wie de groep kent, leest mee. Verstuur geen gevoelige informatie.
- Jij bent zelf verantwoordelijk voor de radio-instellingen (frequentie, zendvermogen en zendtijd) binnen de regels van jouw land.
- Een mislukte update kan de node tijdelijk onbruikbaar maken. Maak eerst een back-up van je sleutel (Instellingen → sleutel back-up).

## Privacy in het kort
- De pagina laadt **niets van internet**. Berichten lopen alleen via de radio.
- Het enige internetgebruik is de klok (NTP), zodat berichten de juiste tijd krijgen.
- Je berichten staan op je eigen telefoon. De node houdt ze alleen in het werkgeheugen, en na een herstart zijn ze weg.
- De node verstuurt geen locatie. Een advert bevat alleen je naam en je publieke sleutel.

Alle details staan in [TECHNISCH.md](TECHNISCH.md#privacy).

## Meer weten
In [TECHNISCH.md](TECHNISCH.md) staat alles voor wie dieper wil: flashen en updaten, bouwen, vergrendelen, de console, diagnosepagina's, privacy tot in detail en hoe privéberichten werken.

Wil je de code lezen of aanpassen? In [CODE.md](CODE.md) staat wat elk onderdeel doet en waarom het zo is gebouwd.

## Dank en licenties
MC7580 is gebouwd op [MeshCore](https://github.com/meshcore-dev/MeshCore) (MIT, Scott Powell / rippleradios.com) en gebruikt onder meer RadioLib, ESPAsyncWebServer, de Adafruit SSD1306/GFX-bibliotheken, Crypto, RTClib en Orson Peters' ed25519 (zie `lib/ed25519/license.txt`), elk onder hun eigen licentie. Alle code in de webpagina is zelf geschreven. De vormgeving is geïnspireerd door bekende chat-apps, maar er is geen code, lettertype of beeldmateriaal van andere apps gebruikt, en MC7580 heeft er geen verband mee.
