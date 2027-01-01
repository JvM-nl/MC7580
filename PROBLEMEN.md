# MC7580: problemen oplossen

**Nederlands** · [English](PROBLEMS.en.md)

Werkt er iets niet? De meeste problemen los je met deze pagina zelf op. Zoek hieronder wat je ziet. Staat het er niet bij, kijk dan in het [log](#het-log-lezen): daar zegt de node meestal zelf wat er aan de hand is. Hoe alles normaal werkt, staat in de [README](README.md).

- [Eerst dit proberen](#eerst-dit-proberen)
- [Ik kom niet op de pagina](#ik-kom-niet-op-de-pagina)
- [Als app op je startscherm](#als-app-op-je-startscherm)
- [Wifi](#wifi)
- [De klok: een rood kruisje](#de-klok-een-rood-kruisje)
- [Berichten](#berichten)
- [Repeaters](#repeaters)
- [Meldingen en geluid](#meldingen-en-geluid) (ook [push via ntfy](#push-komt-niet-aan))
- [Updaten en opnieuw opstarten](#updaten-en-opnieuw-opstarten)
- [Het log lezen](#het-log-lezen)
- [Alle logregels en wat ze betekenen](#alle-logregels-en-wat-ze-betekenen)
- [Foutmeldingen op de pagina](#foutmeldingen-op-de-pagina)
- [Kom je er niet uit?](#kom-je-er-niet-uit)

## Eerst dit proberen
1. **Sluit de pagina helemaal** en open hem opnieuw. Staat hij als app op je beginscherm, veeg hem dan weg. Zo weet je zeker dat je niet naar een oude versie kijkt.
2. **Haal de stroom van de node** en zet hem na tien seconden weer aan. Je instellingen blijven bewaard. De berichten op de node verdwijnen, maar je telefoon houdt zijn eigen kopie.
3. **Kijk op het schermpje.** De eerste 30 seconden staan daar het wifi-netwerk en het adres. Is het al uit, druk dan kort op de PRG-knop.

## Ik kom niet op de pagina

| Wat je ziet | Wat het meestal is | Wat je doet |
|---|---|---|
| `mc7580.local` werkt niet, de node staat wel aan | je telefoon of netwerk kent geen `.local`-namen; dat komt voor op oudere Android-toestellen, bij een VPN en op gastnetwerken | open het IP-adres dat op het schermpje staat, of zoek de node op in je router |
| Het werkte altijd en nu niet meer | de node heeft een ander IP-adres gekregen | gebruik `mc7580.local`, of geef de node in je router een vast adres |
| De node heeft een adres, maar de pagina laadt niet | je telefoon zit op een ander netwerk (mobiel internet, gastwifi, VPN) | zet je telefoon op dezelfde wifi als de node en zet de VPN uit |
| Alleen op de gastwifi werkt het niet | een gastnetwerk houdt apparaten van elkaar gescheiden | zet node en telefoon op het gewone netwerk |
| Je ziet het netwerk `MC7580-Setup` | de node kon niet op je wifi komen | zie [Wifi](#wifi) |
| Je ziet het netwerk `MC7580` | het noodnetwerk: je wifi viel weg terwijl de node aan stond | wacht tot je wifi terug is, of verbind ermee en open <http://192.168.4.1> |
| *inloggen nodig* of een wachtwoordscherm | het inlogwachtwoord staat aan | log in. Kwijt? Zie [Inloggen](TECHNISCH.md#inloggen) |

## Als app op je startscherm

**iPhone:** in Safari **Deel → Zet op beginscherm**. Dit opent als app, je hoeft niets in te stellen.

**Android:** de browser maakt meestal alleen een snelkoppeling die in een tabblad met adresbalk opent. Dat komt doordat de node met gewoon `http` werkt en niet met `https`. Schermvullend lukt wel met de gratis, open-source app [Native Alpha](https://github.com/cylonid/NativeAlphaForAndroid) (Android 9 of nieuwer, ook in Google Play):

1. Installeer Native Alpha en open de app.
2. Tik rechtsonder op **+**.
3. Vul onder *Add Web App* het adres van je node in: `http://mc7580.local`. Heb je zelf een hostnaam gekozen, gebruik dan die.
4. Druk op Enter. Je ziet het icoon van MC7580. Tik op **OK**.
5. Open de app via het nieuwe icoon. De eerste keer komt de melding *No HTTPS encryption*. Kies **Allow HTTP within this Web App**.

De melding klopt: het verkeer tussen je telefoon en de node is niet extra versleuteld. Gebruik dit dus op je eigen wifi. Werkt `mc7580.local` niet op jouw telefoon, vul dan het IP-adres van de node in en zet dat vast in je router.

Native Alpha is een app van iemand anders, niet van MC7580.

## Wifi

### Wat de node aankan
In de Heltec zit een ESP32-S3. Die chip is op wifi kieskeuriger dan je telefoon:

| | Werkt | Werkt niet |
|---|---|---|
| Band | 2,4 GHz | 5 GHz en 6 GHz |
| Beveiliging | WPA2, of WPA2 en WPA3 samen | alleen WPA3 geeft vaak problemen |
| Soort netwerk | een gewoon thuisnetwerk met naam en wachtwoord | een netwerk met een inlogpagina (hotel, camping) of met gebruikersnaam (werk, school) |
| Wachtwoord | tot 63 tekens; een lang wachtwoord is geen probleem | |

Je telefoon laat vaak maar één netwerknaam zien, terwijl de router die op 2,4 én 5 GHz uitzendt. Dat is prima, zolang 2,4 GHz maar aan staat.

### Hij verbindt niet
De node probeert eerst 20 seconden gewoon te verbinden. Ziet hij je netwerk wel maar lukt het niet, dan probeert hij het nog twee keer: met alleen WPA2, en daarna met alleen WPA2 en minder zendvermogen. Lukt niets, dan start hij na ongeveer een minuut zijn eigen netwerk `MC7580-Setup`. Verbind daarmee en open <http://192.168.4.1>. Sinds versie 4.3 staat bij Instellingen → Wifi waarom het niet lukte:

| Melding | Betekenis | Oplossing |
|---|---|---|
| *Netwerk '…' niet gevonden* | de node ziet je netwerk niet | controleer de naam (hoofdletters tellen), zet de node dichter bij de router en kijk of 2,4 GHz aan staat |
| *Verbinden met '…' is niet gelukt. Waarschijnlijk klopt het wachtwoord niet* | de router weigert de node | typ het wachtwoord opnieuw en lees mee met het oogje (let op 0 en O, l en I). Een extra netwerk op je router heeft vaak een eigen wachtwoord |
| *Verbinden met '…' is niet gelukt. Controleer het wachtwoord en kijk of je router werkt* | een andere reden | herstart de router. Helpt dat niet, kijk dan naar de instellingen hieronder |

### Instellingen in je router
Lukt het nog steeds niet, loop dan deze punten na. Ze heten per router net iets anders.

1. **2,4 GHz staat aan**, met 802.11 b/g/n (soms "compatibel" genoemd) en niet "alleen ax" of "alleen wifi 6".
2. **De beveiliging staat op WPA2**, of op WPA2/WPA3 gemengd. Heeft je router ook een instelling *PMF* (beveiligde management frames, 802.11w), zet die dan op *uit* of *optioneel*, niet op *verplicht*.
3. **Het netwerk is zichtbaar.** Met een verborgen naam kan de node je wifi na een storing niet zelf terugvinden.
4. **Er staat geen filter op nieuwe apparaten** (MAC-filter, toegangscontrole).
5. **Het kanaal is 1, 6 of 11** als de node het netwerk niet ziet.

Wil je de instellingen van je gewone wifi niet aanpassen? Veel routers kunnen een **extra netwerk** maken, alleen voor 2,4 GHz met WPA2. Zet dan wel uit dat apparaten van elkaar gescheiden worden, anders kan je telefoon er niet bij.

Bij de KPN Box 12 vind je dit onder *Wifinetwerk → Extra wifinetwerk*. Zet *Extra wifinetwerk 2,4 GHz* aan en kies bij *Beveiliging* voor WPA2-Personal.

### Wifi valt weg of is traag
- Het wifi-icoontje bovenin laat zien hoe goed de node je router hoort. Eén of twee streepjes is weinig: zet de node dan anders neer. Een halve meter kan al schelen.
- Viel de stroom uit, dan is de node vaak eerder klaar dan je router. Geduld is genoeg: na ongeveer 5 minuten start hij zelf opnieuw en probeert het nog eens.
- Kreeg je wifi een andere naam of een ander wachtwoord terwijl de node aan stond, haal dan de stroom eraf en zet hem weer aan. Dan komt `MC7580-Setup` vanzelf.

## De klok: een rood kruisje
Een groen vinkje ✓ achter de tijd betekent dat de node de juiste tijd van een tijdserver heeft. Bij een rood kruisje ✗ is dat nog niet gelukt en gebruikt hij de tijd van je telefoon. Chatten kan dan gewoon.

- **Vlak na het opstarten** is een kruisje normaal. De node vraagt eerst een server op internet en na 20 seconden je eigen router.
- **Blijft het langer dan twee minuten rood?** Open het log en typ `NTP` in het filter. De [regels die je dan ziet](#klok-ntp) zeggen waar het aan ligt.
- **Heeft je router een eigen tijdserver**, zet die dan aan. Bij een FRITZ!Box heet dat ongeveer *FRITZ!Box als tijdserver in het thuisnetwerk beschikbaar stellen*. Blokkeert je netwerk de tijd van internet, dan is dit de oplossing.
- **Repeaters:** een repeater kan een login weigeren als de klok van de node te ver afwijkt.

## Berichten

| Wat je ziet | Wat het betekent | Wat je doet |
|---|---|---|
| *✗ geen herhaling gehoord* bij een groepsbericht | je node hoorde geen repeater die je bericht doorgaf | het bericht kan toch zijn aangekomen. Gebeurt het steeds, controleer dan de antenne, de radio-instellingen en de regio |
| Je ziet niets binnenkomen | verkeerde radio-instellingen, of een andere groep | frequentie, bandbreedte, SF en CR moeten precies gelijk zijn aan die van de mensen om je heen. Kijk in de RX-log of er pakketten komen |
| De RX-log vult zich, maar de groep blijft leeg | je hoort verkeer van andere groepen | controleer de naam van de groep, en bij een privégroep de sleutel |
| Anderen in de buurt horen je wel, verder weg niet | de regio | kies bovenin de groep een regio die de repeaters bij jou doorsturen |
| *niet bezorgd* bij een privébericht | de node kreeg geen bevestiging, ook niet na een paar pogingen | tik op ↻. Blijft het zo, dan is de ander uit of buiten bereik |
| *nog geen advert* of *Wacht op advert van …* | je node kent de sleutel van de ander nog niet | laat de ander een advert sturen, of vul naam en sleutel zelf in bij *Nieuw bericht* |
| Oude berichten zijn weg op een andere telefoon | elke telefoon bewaart zijn eigen kopie | dit is normaal; de node zelf vergeet berichten bij een herstart |

## Repeaters

| Wat je ziet | Wat het betekent | Wat je doet |
|---|---|---|
| *Geen antwoord van de repeater* | te ver weg, uit, of het wachtwoord klopt niet: een repeater zegt niet dat een wachtwoord fout is, hij zwijgt | probeer eerst *Ping* op het scherm van de repeater. Antwoordt hij daarop, controleer dan het wachtwoord en de [klok](#de-klok-een-rood-kruisje) |
| *uitgelogd* in het rood | de node is de sessie kwijt, meestal na een herstart | is het wachtwoord bewaard, dan logt hij bij de volgende vraag zelf weer in. Anders: tik op *Beheerder* |
| *Ingelogd, maar niet als beheerder* | je gebruikte het gastwachtwoord | log in met het beheerderswachtwoord |
| *Geen bevestiging ontvangen* | de opdracht is verstuurd, maar het antwoord kwam niet terug | lees de instelling opnieuw uit voordat je hem nog eens verstuurt |

## Meldingen en geluid
- **Geen toon:** tik één keer op de pagina, want zonder tik staat de browser geen geluid toe. Op een iPhone telt ook de stille stand.
- **Geen melding als de pagina dicht is:** dat kan een browser hier niet. Gebruik daarvoor [push via ntfy](TECHNISCH.md#push-ntfy).

### Push komt niet aan
Tik bij Instellingen → Meldingen op **Stuur testmelding**. Wat je dan ziet, zegt waar je moet zoeken:

| Op de knop staat | Waar het zit | Wat je doet |
|---|---|---|
| *Verstuurd ✓*, maar je telefoon blijft stil | tussen de server en je telefoon | controleer in de ntfy-app of server én topic precies gelijk zijn (hoofdletters tellen), of de meldingen van de app aan staan en of je telefoon niet op *Niet storen* staat |
| *Geen verbinding met de server* | tussen de node en de server | controleer het adres, bijvoorbeeld `ntfy.sh`, en of de node internet heeft. Een groen vinkje bij de klok zegt daar niet alles over, want de tijd kan ook van je router komen |
| *Server zegt: fout …* | bij de server | zoek het nummer op bij [Push in het log](#push) |
| *zet push aan en vul server en topic in* | push is nog niet opgeslagen | vul beide in en sla op |
| *Duurt te lang; kijk in de Log* | nog onbekend | open het log en typ `push` in het filter |

Heb je een **eigen ntfy-server** en een iPhone? Komen de meldingen pas als je de app opent, kijk dan in de handleiding van ntfy naar `upstream-base-url`. Apple laat alleen op die manier meldingen meteen door.

## Updaten en opnieuw opstarten

| Wat je ziet | Wat je doet |
|---|---|
| *Dit is het bestand voor de eerste keer flashen* | kies het bestand met `upgrade` in de naam |
| *Dit bestand is voor de Heltec V4, maar deze node is een Heltec V3* (of andersom) | kies het bestand voor jouw bord |
| *De node reageert niet meer* tijdens een update | wacht twee minuten en open de pagina opnieuw. Blijft hij weg, haal dan de stroom er even af. Start hij daarna nog niet, flash hem dan via USB met het `merged`-bestand ([zo doe je dat](README.md#flashen)). Dat wist ook je sleutel en instellingen |
| De pagina is na een update nog de oude | sluit de pagina helemaal en open hem opnieuw |
| De node start steeds opnieuw | kijk in het log naar de regel [`herstart door`](#opstarten) |

## Het log lezen
**Zo open je het:** Instellingen → Expert → zet *Expert instellingen* aan. Tik daarna onder *Gereedschap* op **Log**. Onderin zit een filter: typ bijvoorbeeld `NTP`, `push` of `wifi`.

Handig om te weten:
- De node bewaart ongeveer de laatste 150 regels. Hoe drukker de radio, hoe minder ver je terug kunt kijken. Na een herstart begint het log opnieuw.
- Elke regel begint met de tijd sinds het opstarten: `[75s]` is na 75 seconden.
- Dit zijn de regels vanaf versie 4.4. In oudere versies staan sommige in het Engels en iets anders.
- Is de node onbereikbaar, dan kun je hetzelfde log lezen via USB (115200 baud).
- Er staan geen berichtteksten, wachtwoorden of adressen van bezoekers in. Wel de namen uit adverts en het IP-adres van de node in je eigen netwerk.

### Zo ziet een gezonde start eruit
```
[0s] start MC7580 v4.4 69863f1                            versie en bouwnummer
[0s] herstart door: stroom aan (code 1)                   waarom hij opnieuw begon
[3s] wifi: verbonden, adres 192.168.1.20, signaal -55 dBm, beveiliging WPA2, kanaal 6
[3s] web: pagina is bereikbaar
[4s] klaar, groep #gelderland, regio nl-ge
[9s] NTP: tijd gezet via internet (ntppool1.time.nl)
[25s] rx 108B snr 11.2 rssi -66                           de radio hoort iets
```

## Alle logregels en wat ze betekenen
De tijd vooraan laten we hier weg. ✅ is gewone informatie, ⚠️ is iets om naar te kijken, ❌ is een probleem.

### Opstarten
| Regel | | Betekenis en oplossing |
|---|---|---|
| `start MC7580 v… …` | ✅ | de versie en het bouwnummer |
| `herstart door: stroom aan` | ✅ | de stroom ging eraan |
| `herstart door: software-herstart` | ✅ | de node startte zelf opnieuw: na opslaan, na een update, of om je wifi nog eens te proberen |
| `de node herstartte zelf: …` | ⚠️ | de node merkte zelf dat er iets vastzat (radio, geheugen of een dag niets gehoord) en begon opnieuw. Komt het vaker voor, [meld het dan](#kom-je-er-niet-uit) |
| `herstart door: reset-knop` | ✅ | iemand drukte op de knop |
| `herstart door: spanning te laag (brownout)` | ❌ | te weinig stroom. Neem een andere USB-kabel (kort) en een andere adapter, en gebruik geen poort van een toetsenbord of hub |
| `herstart door: CRASH (…)` | ❌ | een fout in de firmware. Eén keer is geen ramp. Gebeurt het vaker, [meld het dan](#kom-je-er-niet-uit) met het log erbij |
| `laatste repeaterstap voor de crash: …` | ❌ | extra aanwijzing voor de maker; stuur deze regel mee |
| `herstart door: onbekend` of `deep sleep` | ⚠️ | de chip kon de reden niet geven. Alleen interessant als het vaker voorkomt |
| `web: pagina is bereikbaar` | ✅ | je kunt de pagina openen |
| `klaar, groep …, regio …` | ✅ | klaar voor gebruik, met de groep en de regio die gekozen zijn |

### Wifi
| Regel | | Betekenis en oplossing |
|---|---|---|
| `wifi: verbonden, adres …, signaal … dBm, beveiliging …, kanaal …` | ✅ | verbonden; dit is het adres van de node. Een signaal tot -67 is goed, onder -75 is zwak. De beveiliging is wat je router aanbiedt: bij `WPA2/WPA3` kiest de node een van de twee |
| `wifi: nog niet ingesteld` | ✅ | er is nog geen wifi gekozen. Normaal bij de eerste start |
| `wifi: gewoon verbinden lukt niet, …` | ⚠️ | de eerste poging mislukte. De node probeert het zelf nog op andere manieren. Achteraan staat hoeveel tekens het bewaarde wachtwoord heeft (nooit het wachtwoord zelf): klopt dat aantal niet, typ het dan opnieuw |
| `wifi: nog een poging (alleen WPA2)` | ⚠️ | staat er daarna `verbonden (alleen WPA2)`, dan gaat het verder goed. Je router en de node waren het niet eens over WPA3 of PMF |
| `wifi: nog een poging (alleen WPA2, minder zendvermogen)` | ⚠️ | lukt het hiermee, probeer dan ook eens een andere USB-kabel of adapter |
| `wifi: verbinden lukt niet, …` | ❌ | geen enkele poging lukte. De reden staat erachter, zie de tabel hieronder |
| `wifi: je netwerk is te horen: kanaal …, … dBm, beveiliging …` | ⚠️ | de node ziet je wifi wel, maar komt er niet op. Kijk naar de reden en naar de beveiliging. Meer regels = meer zenders met dezelfde naam |
| `wifi: je netwerk is niet te horen op 2,4 GHz (…)` | ❌ | te ver weg, 2,4 GHz staat uit, of de naam klopt niet precies (ook hoofdletters tellen) |
| `wifi: let op, het wachtwoord begint of eindigt met een spatie` | ⚠️ | vaak meegekomen met kopiëren. Typ het wachtwoord opnieuw |
| `wifi: eigen netwerk MC7580-Setup aan, open http://192.168.4.1` | ⚠️ | verbind met dat netwerk en open het adres om je wifi in te stellen |
| `wifi: verbinding weg, …` | ⚠️ | je wifi viel weg terwijl de node aan stond. De node probeert het zelf opnieuw |
| `wifi: weer verbonden` | ✅ | het is vanzelf goed gekomen. Zie je dit vaak, dan is het signaal zwak |
| `wifi: opnieuw verbinden` | ⚠️ | het lukte niet vanzelf, of het netwerk leek verbonden maar deed niets. De node probeert het zelf opnieuw, elke paar minuten |
| `wifi: al een minuut weg, noodnetwerk MC7580 aan, open http://192.168.4.1` | ⚠️ | de node is via zijn eigen netwerk bereikbaar en zoekt elke 2 minuten of je wifi terug is |
| `wifi: je netwerk is er weer, verbinden` | ✅ | de node probeert het |
| `wifi: terug, noodnetwerk uit` | ✅ | alles is weer normaal |

De reden achter `verbinden lukt niet` en `verbinding weg`:

| Reden | Wat je doet |
|---|---|
| `netwerk niet gevonden (naam, afstand of alleen 5 GHz)` | controleer de naam, zet de node dichterbij en kijk of 2,4 GHz aan staat |
| `geweigerd door de router, meestal een fout wachtwoord` | typ het wachtwoord opnieuw |
| `de beveiliging past niet (zet de router op WPA2 of WPA2/WPA3)` | pas de [beveiliging van je router](#instellingen-in-je-router) aan |
| `het signaal is te zwak` of `de router is niet meer te horen` | zet de node dichter bij de router |
| `er zitten al te veel apparaten op de router` | herstart de router of haal een apparaat eraf |
| `de router antwoordt niet` of `de router verbrak de verbinding` | herstart de router. Blijft het, loop dan de [routerinstellingen](#instellingen-in-je-router) na |

### Klok (NTP)
| Regel | | Betekenis en oplossing |
|---|---|---|
| `NTP: tijd gezet via internet (…)` | ✅ | de klok loopt gelijk |
| `NTP: tijd gezet via je router (…)` | ✅ | ook goed: internet antwoordde niet, je router wel |
| `NTP: vier uur geen antwoord, andere server` | ⚠️ | de klok loopt door. De node vraagt het aan een andere server en verbindt de wifi zo nodig opnieuw |
| `NTP: … antwoordt niet` | ⚠️ | deze server zweeg 20 seconden, de volgende is aan de beurt. Alleen een probleem als er geen `tijd gezet` op volgt |
| `NTP: klok voorlopig gezet via de telefoon` | ✅ | de pagina gaf de tijd van je telefoon door. Prima om mee te chatten; de node blijft een tijdserver zoeken |
| `NTP: … geeft een onmogelijke tijd, overgeslagen` | ⚠️ | die server, meestal je router, weet zelf niet hoe laat het is. Controleer de tijd in je router |
| `NTP: nog geen tijd: geen wifi` | ⚠️ | los eerst de wifi op |
| `NTP: nog geen tijd: wifi verbonden, maar geen DNS (geen internet?)` | ❌ | de node heeft geen internet. Kijk of je router online is en of kinderbeveiliging of een filter de node tegenhoudt |
| `NTP: nog geen tijd: DNS werkt, maar geen server antwoordt, ook de router niet (UDP 123 geblokkeerd?)` | ❌ | je netwerk houdt tijdverkeer tegen. Zet de tijdserver in je router aan, of sta UDP-poort 123 toe |

### Radio en berichten
| Regel | | Betekenis en oplossing |
|---|---|---|
| `rx 108B snr 11.2 rssi -66` | ✅ | een pakket ontvangen: de grootte, de kwaliteit en de sterkte. Een SNR boven 0 is goed, onder -10 is op het randje |
| `tx 60B` | ✅ | een pakket verzonden |
| nooit een regel met `rx` | ❌ | de radio hoort niets: controleer de antenne en de radio-instellingen |
| `advert van …: repeater, 1 hop` | ✅ | iemand liet zich horen: een persoon, een repeater, een room of iets anders |
| `bericht …: nog geen repeater gehoord, opnieuw verstuurd (1 van 3)` | ✅ | na 5 seconden had nog geen repeater je bericht doorgegeven, dus stuurt de node het opnieuw, hooguit 3 keer |
| `bericht …: met de hand opnieuw verstuurd` | ✅ | je tikte zelf op opnieuw sturen |

### Push
Elke melding die de node naar je ntfy-server stuurt, geeft één regel. Tussen haakjes staat de code: een getal van 200 of hoger komt van de server, een getal met een min ervoor betekent dat de node de server niet goed bereikte.

| Regel | | Betekenis en oplossing |
|---|---|---|
| `push: ok (200)` | ✅ | de server heeft de melding aangenomen. Zie je hem toch niet, kijk dan bij [Push komt niet aan](#push-komt-niet-aan) |
| `push: geen verbinding (-1 connection refused)` | ❌ | de server is niet gevonden of neemt niet op. Controleer het adres op typefouten. Bij een eigen server: staat hij aan en klopt de poort? |
| `push: geen verbinding (-2 …)`, `(-3 …)`, `(-4 …)` of `(-5 connection lost)` | ⚠️ | de verbinding viel halverwege weg. Meestal is het wifi-signaal zwak, of was de server even bezet |
| `push: geen verbinding (-7 no HTTP server)` | ❌ | op dat adres antwoordt iets anders dan een webserver. Controleer het adres en de poort |
| `push: geen verbinding (-8 too less ram)` | ⚠️ | te weinig geheugen op dat moment. Komt het terug, herstart dan de node |
| `push: geen verbinding (-11 read Timeout)` | ⚠️ | de server antwoordde niet binnen 6 seconden. De melding kan toch zijn aangekomen |
| `push: fout 301`, `302`, `307` of `308` | ❌ | de server stuurt door naar een ander adres. Vul het adres in zonder `http://` ervoor, dan gebruikt de node vanzelf https |
| `push: fout 400` | ❌ | de server begrijpt het verzoek niet. Controleer of er na het serveradres niets extra's staat |
| `push: fout 401` of `403` | ❌ | dit topic mag je niet gebruiken: het is van iemand anders, of je eigen server vraagt een login. De node kan niet inloggen op een server, dus kies een ander topic of sta schrijven zonder login toe |
| `push: fout 404` | ❌ | het adres klopt niet, of er draait geen ntfy op die server |
| `push: fout 429` | ⚠️ | te veel meldingen in korte tijd, of je limiet voor die dag is bereikt. Wacht even; blijft het, zet push dan alleen aan voor de gesprekken die je echt nodig hebt |
| `push: fout 500` tot en met `504` | ⚠️ | storing bij de server. Probeer het later opnieuw |
| `push: overgeslagen, geen wifi` | ⚠️ | de node had geen wifi. Gemiste meldingen stuurt hij later niet alsnog |
| `push: overgeslagen, er wachten er al vier` | ⚠️ | te veel meldingen tegelijk, of de server is traag |
| `push: overgeslagen, te weinig geheugen` | ⚠️ | deze melding is vervallen. Komt het vaker voor, herstart dan de node |

Zie je helemaal **geen** `push:`-regel terwijl je er wel een verwacht? Dan heeft de node niets verstuurd. Dat gebeurt als:
- push uit staat, of voor die groep of dat gesprek is uitgezet;
- het bericht in een groep je naam niet noemt met `@`. Je naam moet precies gelijk zijn aan de naam op je node.

### Pagina en status
| Regel | | Betekenis en oplossing |
|---|---|---|
| `web: pagina geopend` | ✅ | iemand opende de pagina |
| `web: bestaat niet (404) /…` | ✅ | een browser vroeg iets op wat er niet is, vaak een icoontje. Onschuldig |
| `status: …` | ✅ | elke minuut een overzicht, zie hieronder |

De statusregel uitgelegd: `status: wifi 192.168.1.20 -55 dBm, chip 54 C, accu 4034 mV, geheugen 129648 vrij (laagst 106492), 7 berichten`

| Deel | Betekenis | Let op als |
|---|---|---|
| `wifi … dBm` | het adres en hoe goed de node je router hoort | er `geen wifi`, `eigen netwerk` of `noodnetwerk` staat, of het signaal onder -75 komt |
| `chip` | temperatuur van de chip. Die is altijd warmer dan de kamer; 50 tot 60 graden is normaal | boven ongeveer 70: geef hem lucht of haal hem uit de zon |
| `accu` | spanning in mV | onder ongeveer 3500: laad de accu op |
| `geheugen … vrij` | normaal is rond de 125000 | hij steeds verder zakt. Onder 30000 weigert de node verzoeken |
| `laagst` | het laagste vrije geheugen sinds de start | het elke dag verder zakt |
| `berichten` | aantal berichten sinds de start | |

### Hoeveel geheugen is er nog?
Bij Instellingen staat onderaan *RAM geheugen* met twee percentages. Die tonen wat **in gebruik** is: het eerste nu, *piek* het hoogste sinds de start. In het log staat juist wat er **vrij** is, in bytes.

Zelf omrekenen gaat zo. Typ `heap` in de CLI, je krijgt dan bijvoorbeeld (de getallen verschillen per node):

`heap vrij 130000 van 240000, laagste ooit 89000, grootste blok 90000`

- **Vrij in procenten:** het laagste delen door het totaal, keer 100. Hier 89000 ÷ 240000 × 100 = 37%.
- **In gebruik (de piek):** 100 min dat getal. Hier 63%.

De piek loopt de eerste uren wat op en hoort daarna ongeveer gelijk te blijven. Stijgt hij dag na dag door, herstart de node dan en [meld het](#kom-je-er-niet-uit). Is er minder dan 30000 vrij, dan weigert de node verzoeken en toont de pagina *geheugen bijna vol*.

## Foutmeldingen op de pagina

| Melding | Betekenis en oplossing |
|---|---|
| *Geen verbinding met de node* | de telefoon bereikt de node niet. Zit je nog op dezelfde wifi? Zie [Ik kom niet op de pagina](#ik-kom-niet-op-de-pagina) |
| *even wachten*, *bezig*, *vorig bericht wordt nog verstuurd* | de node is nog met het vorige bezig. Probeer het na een paar seconden opnieuw |
| *niet verstuurd: de node staat op een andere groep* | een andere telefoon wisselde van groep. Kies je groep opnieuw en verstuur nog eens |
| *geheugen bijna vol* | minder dan 30 kB vrij. Sluit andere open pagina's; helpt dat niet, herstart dan de node |
| *vergrendeld: …* | de instellingen staan op slot. Ontgrendel ze bij Instellingen → Beveiliging, of typ `unlock <wachtwoord>` in de CLI |
| *verzoek van een andere website geweigerd* | je opende de pagina via een naam met een punt, zoals `mc7580.fritz.box`. Gebruik het IP-adres of `mc7580.local` |
| *maximaal 6 gesprekken*, *maximaal 8 privégroepen* | het is vol. Verwijder er eerst een |
| *bericht te lang* | maak het bericht korter; leestekens als é en emoji tellen voor meer dan één |
| *opslaan mislukt* | de node kon niet naar zijn geheugen schrijven. Herstart hem. Blijft het, [meld het dan](#kom-je-er-niet-uit) |
| *de node heeft geen internet* | nodig voor push. Zie [Wifi](#wifi) |

## Kom je er niet uit?
MC7580 is een hobbyproject zonder helpdesk. Loop daarom eerst dit na:

1. Heb je [de eerste drie stappen](#eerst-dit-proberen) gedaan?
2. Draait je node op de [nieuwste versie](../../releases)? Misschien is het al opgelost.
3. Heb je in het log de regels met ⚠️ en ❌ opgezocht in [de tabellen hierboven](#alle-logregels-en-wat-ze-betekenen)?
4. Staat het al bij [Issues](../../issues)? Zoek op de foutmelding.

**Is het een fout in de firmware**, zoals een crash die terugkomt? Meld die dan bij [Issues](../../issues). Er is geen belofte dat er snel iemand naar kijkt, maar zo heeft een melding de meeste kans:

- Open **Log** en tik op **Kopieer** voordat je de node herstart. Je hebt dan de versie, je bord, de radio-instellingen, de browser en het log op je klembord.
- Schrijf erbij wat je deed, wat je zag en wat je al geprobeerd hebt.

De knop laat met opzet weg: de naam van je wifi, je eigen naam, de naam van je groep en de namen uit adverts. Wachtwoorden en berichtteksten staan nooit in het log.

**Deel nooit** je private sleutel, je wifi-wachtwoord, de sleutel van een privégroep of het wachtwoord van een repeater.
