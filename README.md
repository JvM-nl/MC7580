# MC7580

Web-chat companion voor de **Heltec V3**, gebaseerd op [MeshCore](https://github.com/meshcore-dev/MeshCore) 1.19 (MIT-licentie, zie `license.txt`).

De node draait LoRa-mesh, wifi en een eigen webpagina waarop je kanalen leest en berichten stuurt. Alles draait op de Heltec zelf.

## Let op: gebruik op eigen risico
Dit is een hobbyproject, aangeboden zoals het is (zie `license.txt`: zonder enige garantie). Gebruik het op eigen risico.
- Het is onafhankelijk en geen officieel onderdeel van MeshCore.
- Standaard heeft de node **geen inlog**: iedereen op jouw wifi kan berichten lezen en sturen. Zie "Toegang en vergrendelen" hieronder voor de optionele vergrendeling, en gebruik de node niet op een wifi-netwerk dat je niet vertrouwt.
- Berichten in de mesh zijn niet privé: iedereen die het kanaal kent, kan ze lezen. Verstuur geen gevoelige informatie.
- Jij bent zelf verantwoordelijk voor de radio-instellingen (frequentie, zendvermogen en zendtijd) en dat die binnen de regels van jouw land blijven.
- Een firmware-update of een mislukte flash kan de node tijdelijk onbruikbaar maken. Bewaar je sleutel-back-up (Instellingen → sleutel back-up) voordat je gaat updaten.

## Wat het doet
- Chat in hashtag-kanalen en `public`: kanaal en regio-scope wissel je bovenin, met favorieten (de favoriete kanalen worden ook op de achtergrond bewaard)
- Berichten als bubbels, gegroepeerd per afzender, met dagaanduiding, @-vermeldingen en klikbare links; op een telefoon, tablet of laptop
- Per bericht het ontvangstpad via de repeaters, en bij je eigen berichten of en hoe vaak een repeater ze herhaald heeft (auto-herhalen is instelbaar)
- Statusregel met wifi, klok (NTP), radio-instellingen, ontvangst en drukte op het kanaal
- Berichten staan in het werkgeheugen van de node (200 stuks, verdeeld over de bewaarde kanalen); je browser bewaart daarnaast zelf de laatste berichten per kanaal
- Instellingen voor naam, radio, wifi, auto-herhalen, back-up en herstel van de sleutel, versie en systeeminfo
- Console (3 keer tikken op het infovlak onderaan de instellingen) met drie tabbladen: live log, RX-log van alle ontvangen pakketten, en een opdrachtregel (`help` toont de opdrachten)
- Kleine OLED op de Heltec: de eerste 30 seconden na het opstarten het wifi-netwerk en het adres
- Geen repeater, geen DM en geen adverts

## Toegang en vergrendelen
Standaard is er **geen inlog**: iedereen die op jouw wifi zit en het adres kent, kan lezen, schrijven en de instellingen wijzigen. Wil je dat niet, zet dan de vergrendeling aan in de console:
- `lock on <wachtwoord>` vergrendelt. Daarna kan iedereen nog berichten lezen en sturen en wisselen tussen de kanalen en regio's die al bekend zijn; instellingen, sleutel, nieuwe kanalen en regio's, en firmware-updates zijn dan geblokkeerd
- `unlock <wachtwoord>` ontgrendelt voor 10 minuten (en blijft ontgrendeld zolang je bezig bent); `lock on` vergrendelt direct weer; `lock off` zet de vergrendeling helemaal uit

Dit is een eenvoudige slot voor thuisgebruik en geen echte beveiliging: de verbinding is gewoon http, dus het wachtwoord is op je eigen wifi af te luisteren, en de ontgrendeling geldt voor iedereen op het netwerk, niet alleen voor jouw apparaat.

## Bouwen
GitHub > Actions > **Build MC7580** > Run workflow. Download `MC7580-heltec-v3`:
- `mc7580-merged.bin`: voor de eerste keer flashen (adres `0x0`)
- `mc7580-upgrade.bin`: voor updates via de webpagina (`/update`); je instellingen en sleutel blijven bewaard (berichten staan in het werkgeheugen en verdwijnen bij een herstart)

## Eerste start
Verbind met wifi `MC7580-Setup`, ga naar http://192.168.4.1 en kies je netwerk. Daarna bereikbaar op http://mc7580.local.

## Netwerk en internet
De wifi wordt alleen lokaal gebruikt: de node verbindt met jouw wifi-netwerk en de webpagina is bereikbaar op het lokale netwerk. De pagina laadt niets van buiten (geen externe scripts, lettertypen of afbeeldingen) en berichten lopen uitsluitend via LoRa, niet via internet.

Het enige dat de node van internet gebruikt is de **kloksynchronisatie via NTP**, zodat berichten de juiste tijd krijgen. Daarvoor worden twee servers gebruikt:
- `pool.ntp.org`
- `time.cloudflare.com`

Dat is een kleine UDP-aanvraag op poort 123, na het opstarten en daarna regelmatig. Is er geen internet, dan werkt alles gewoon, alleen staat de klok dan op de tijd van je browser (bij het versturen van een bericht) en toont de statusregel een `~` in plaats van een groen vinkje.
