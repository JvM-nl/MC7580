# MC7580: solving problems

**[Nederlands](PROBLEMEN.md)** · **English**

Is something not working? You can solve most problems yourself with this page. Look up what you see below. If it is not there, look in the [log](#reading-the-log): the node usually says there what is going on. How everything normally works is in the [README](README.en.md).

> The names of buttons and screens are the ones you see with the page in English. The log and the messages from the node itself are in Dutch, so those lines are shown as they appear, with their meaning next to them.

- [Try this first](#try-this-first)
- [I cannot open the page](#i-cannot-open-the-page)
- [As an app on your home screen](#as-an-app-on-your-home-screen)
- [Wifi](#wifi)
- [The clock: a red cross](#the-clock-a-red-cross)
- [Messages](#messages)
- [Repeaters](#repeaters)
- [Notifications and sound](#notifications-and-sound) (also [push through ntfy](#push-does-not-arrive))
- [Updating and restarting](#updating-and-restarting)
- [Reading the log](#reading-the-log)
- [All log lines and what they mean](#all-log-lines-and-what-they-mean)
- [Error messages on the page](#error-messages-on-the-page)
- [Still stuck?](#still-stuck)

## Try this first
1. **Close the page completely** and open it again. If it is on your home screen as an app, swipe it away. Then you can be sure you are not looking at an old version.
2. **Unplug the node** and plug it in again after ten seconds. Your settings are kept. The messages on the node are gone, but your phone keeps its own copy.
3. **Look at the small screen.** For the first 30 seconds it shows the wifi network and the address. If it is already off, press the PRG button briefly.

## I cannot open the page

| What you see | What it usually is | What to do |
|---|---|---|
| `mc7580.local` does not work, but the node is on | your phone or network does not know `.local` names; this happens on older Android devices, with a VPN and on guest networks | open the IP address shown on the small screen, or look up the node in your router |
| It always worked and now it does not | the node got a different IP address | use `mc7580.local`, or give the node a fixed address in your router |
| The node has an address, but the page does not load | your phone is on another network (mobile data, guest wifi, VPN) | put your phone on the same wifi as the node and turn the VPN off |
| It only fails on the guest wifi | a guest network keeps devices apart | put the node and the phone on the normal network |
| You see the network `MC7580-Setup` | the node could not join your wifi | see [Wifi](#wifi) |
| You see the network `MC7580` | the emergency network: your wifi dropped while the node was on | wait until your wifi is back, or connect to it and open <http://192.168.4.1> |
| A password screen (*This node is locked*) | the login password is on | log in. Lost it? See [Logging in](TECHNISCH.en.md#logging-in) |

## As an app on your home screen

**iPhone:** in Safari **Share → Add to Home Screen**. It opens as an app, there is nothing to set.

**Android:** the browser usually only makes a shortcut that opens in a tab with an address bar. That is because the node uses plain `http` and not `https`. Full screen does work with the free, open source app [Native Alpha](https://github.com/cylonid/NativeAlphaForAndroid) (Android 9 or newer, also in Google Play):

1. Install Native Alpha and open the app.
2. Tap **+** at the bottom right.
3. Under *Add Web App* enter the address of your node: `http://mc7580.local`. If you chose a host name yourself, use that one.
4. Press Enter. You see the icon of MC7580. Tap **OK**.
5. Open the app with the new icon. The first time you get the message *No HTTPS encryption*. Choose **Allow HTTP within this Web App**.

The message is right: the traffic between your phone and the node is not encrypted separately. So use this on your own wifi. If `mc7580.local` does not work on your phone, enter the IP address of the node and give it a fixed address in your router.

Native Alpha is someone else's app, not part of MC7580.

## Wifi

### What the node can handle
The Heltec contains an ESP32-S3. That chip is pickier about wifi than your phone:

| | Works | Does not work |
|---|---|---|
| Band | 2.4 GHz | 5 GHz and 6 GHz |
| Security | WPA2, or WPA2 and WPA3 together | WPA3 only often causes trouble |
| Kind of network | a normal home network with a name and a password | a network with a login page (hotel, campsite) or with a user name (work, school) |
| Password | up to 63 characters; a long password is no problem | |

Your phone often shows only one network name while the router sends it out on both 2.4 and 5 GHz. That is fine, as long as 2.4 GHz is on.

### It does not connect
The node first tries to connect the normal way for 20 seconds. If it hears your network but cannot join, it tries twice more: with WPA2 only, and then with WPA2 only and less transmit power. If nothing works, it starts its own network `MC7580-Setup` after about a minute. Connect to it and open <http://192.168.4.1>. Since version 4.3, Settings → Wi-Fi tells you why it failed:

| The page says | Solution |
|---|---|
| the network was not found | check the name (capitals matter), move the node closer to the router and see whether 2.4 GHz is on |
| the password is probably wrong | type the password again and check it with the eye button (watch 0 and O, l and I). An extra network on your router often has its own password |
| could not connect, check the password and whether your router works | restart the router. If that does not help, look at the settings below |

### Settings in your router
If it still does not work, go through these points. Every router calls them something slightly different.

1. **2.4 GHz is on**, with 802.11 b/g/n (sometimes called "compatible") and not "ax only" or "wifi 6 only".
2. **Security is set to WPA2**, or to WPA2/WPA3 mixed. If your router also has a *PMF* setting (protected management frames, 802.11w), set it to *off* or *optional*, not to *required*.
3. **The network is visible.** With a hidden name the node cannot find your wifi again by itself after a failure.
4. **There is no filter for new devices** (MAC filter, access control).
5. **The channel is 1, 6 or 11** if the node does not see the network.

Do you prefer not to change your normal wifi? Many routers can create an **extra network**, only for 2.4 GHz with WPA2. Do turn off the option that keeps devices apart, otherwise your phone cannot reach the node.

On the KPN Box 12 (Netherlands) this is under *Wifinetwerk → Extra wifinetwerk*. Turn on *Extra wifinetwerk 2,4 GHz* and choose WPA2-Personal under *Beveiliging*.

### Wifi drops or is slow
- The wifi icon at the top shows how well the node hears your router. One or two bars is little: put the node somewhere else. Half a metre can already make a difference.
- After a power cut the node is often ready before your router. Patience is enough: after about 5 minutes it restarts by itself and tries again.
- Did your wifi get another name or password while the node was on? Unplug the node and plug it in again. `MC7580-Setup` then appears by itself.

## The clock: a red cross
A green tick ✓ behind the time means the node got the right time from a time server. A red cross ✗ means that has not worked yet and it uses the time of your phone. You can chat as usual.

- **Right after starting** a cross is normal. The node first asks a server on the internet and after 20 seconds your own router.
- **Still red after two minutes?** Open the log and type `NTP` in the filter. The [lines you then see](#clock-ntp) say what is wrong.
- **Does your router have its own time server?** Turn it on. On a FRITZ!Box it is called something like *Provide FRITZ!Box as a time server in the home network*. If your network blocks the time from the internet, this is the solution.
- **Repeaters:** a repeater can refuse a login if the node's clock is too far off.

## Messages

| What you see | What it means | What to do |
|---|---|---|
| *✗ no repeat heard* on a group message | your node heard no repeater pass your message on | the message may still have arrived. If it keeps happening, check the antenna, the radio settings and the region |
| Nothing comes in | wrong radio settings, or another group | frequency, bandwidth, SF and CR must be exactly the same as those of the people around you. Look in the RX log to see whether packets arrive |
| The RX log fills up, but the group stays empty | you hear traffic from other groups | check the name of the group and, for a private group, the key |
| People nearby hear you, further away they do not | the region | at the top of the group, choose a region that the repeaters near you pass on |
| *not delivered* on a private message | the node got no confirmation, not even after a few tries | tap ↻. If it stays that way, the other person is off or out of range |
| *no advert yet* or *Waiting for advert from …* | your node does not know the other person's key yet | let the other person send an advert, or enter the name and key yourself under *New message* |
| Old messages are missing on another phone | every phone keeps its own copy | this is normal; the node itself forgets messages when it restarts |

## Repeaters

| What you see | What it means | What to do |
|---|---|---|
| *No answer from the repeater* | too far away, off, or the password is wrong: a repeater does not say that a password is wrong, it stays silent | first try *Ping* on the screen of the repeater. If it answers that, check the password and the [clock](#the-clock-a-red-cross) |
| *logged out* in red | the node lost the session, usually after a restart | if the password is saved, it logs in again by itself on the next request. Otherwise tap *Admin* |
| *Logged in, but not as admin* | you used the guest password | log in with the admin password |
| *No confirmation received* | the command was sent, but the answer did not come back | read the setting again before you send it once more |

## Notifications and sound
- **No tone:** tap the page once, because without a tap the browser does not allow sound. On an iPhone the silent mode counts too.
- **No notification while the page is closed:** a browser cannot do that here. Use [push through ntfy](TECHNISCH.en.md#push-ntfy) for that.

### Push does not arrive
Under Settings → Notifications, tap **Send test notification**. What you see then tells you where to look:

| The button says | Where the problem is | What to do |
|---|---|---|
| *Sent ✓*, but your phone stays silent | between the server and your phone | check in the ntfy app that both the server and the topic are exactly the same (capitals matter), that notifications for the app are on and that your phone is not on *Do not disturb* |
| *No connection to the server* | between the node and the server | check the address, for example `ntfy.sh`, and whether the node has internet. A green tick at the clock does not prove that, because the time can also come from your router |
| *Server says: fout …* | at the server | look up the number under [Push in the log](#push) |
| *zet push aan en vul server en topic in* (turn push on and enter a server and topic) | push has not been saved yet | fill in both and save |
| *Takes too long; check the Log* | not known yet | open the log and type `push` in the filter |

Do you have your **own ntfy server** and an iPhone? If notifications only arrive when you open the app, look up `upstream-base-url` in the ntfy manual. Apple only lets notifications through immediately that way.

## Updating and restarting

| What you see | What to do |
|---|---|
| The page says this is the file for flashing the first time | choose the file with `upgrade` in its name |
| The page says the file is for another board (V3 or V4) | choose the file for your board |
| The node stops responding during an update | wait two minutes and open the page again. If it stays away, unplug the node for a moment. If it still does not start, flash it over USB with the `merged` file ([how to](README.en.md#flashing)). That also erases your key and settings |
| After an update the page is still the old one | close the page completely and open it again |
| The node keeps restarting | look in the log for the line [`herstart door`](#starting) |

## Reading the log
**How to open it:** Settings → Expert → turn on *Expert settings*. Then tap **Log** under *Tools*. At the bottom there is a filter: type for example `NTP`, `push` or `wifi`.

Good to know:
- The node keeps about the last 150 lines. The busier the radio, the less far back you can look. After a restart the log starts again.
- Every line starts with the time since the start: `[75s]` is after 75 seconds.
- These are the lines from version 4.4 on. In older versions some are a little different.
- If you cannot reach the node, you can read the same log over USB (115200 baud).
- It contains no message texts, passwords or addresses of visitors. It does contain the names from adverts and the IP address of the node in your own network.

### What a healthy start looks like
```
[0s] start MC7580 v4.4 69863f1                            version and build number
[0s] herstart door: stroom aan (code 1)                   why it started: power on
[3s] wifi: verbonden, adres 192.168.1.20, signaal -55 dBm, beveiliging WPA2, kanaal 6   on your wifi, with this address
[3s] web: pagina is bereikbaar                            the page can be opened
[4s] klaar, groep #gelderland, regio nl-ge                ready, with this group and region
[9s] NTP: tijd gezet via internet (ntppool1.time.nl)      the clock is right
[25s] rx 108B snr 11.2 rssi -66                           the radio hears something
```

## All log lines and what they mean
The time in front is left out here. ✅ is normal information, ⚠️ is something to look at, ❌ is a problem.

### Starting
| Line | | Meaning and solution |
|---|---|---|
| `start MC7580 v… …` | ✅ | the version and the build number |
| `herstart door: stroom aan` | ✅ | the power was switched on |
| `herstart door: software-herstart` | ✅ | the node restarted by itself: after saving, after an update, or to try your wifi again |
| `de node herstartte zelf: …` | ⚠️ | the node noticed that something was stuck (radio, memory, or nothing heard for a day) and started again. If it happens more often, [report it](#still-stuck) |
| `herstart door: reset-knop` | ✅ | someone pressed the button |
| `herstart door: spanning te laag (brownout)` | ❌ | too little power. Use another (short) USB cable and another adapter, and do not use the port of a keyboard or hub |
| `herstart door: CRASH (…)` | ❌ | an error in the firmware. Once is no disaster. If it happens more often, [report it](#still-stuck) together with the log |
| `laatste repeaterstap voor de crash: …` | ❌ | an extra clue for the maker; include this line in your report |
| `herstart door: onbekend` or `deep sleep` | ⚠️ | the chip could not give the reason. Only interesting if it happens more often |
| `web: pagina is bereikbaar` | ✅ | you can open the page |
| `klaar, groep …, regio …` | ✅ | ready for use, with the chosen group and region |

### Wifi in the log
| Line | | Meaning and solution |
|---|---|---|
| `wifi: verbonden, adres …, signaal … dBm, beveiliging …, kanaal …` | ✅ | connected; this is the address of the node. A signal down to -67 is good, below -75 is weak. The security is what your router offers: with `WPA2/WPA3` the node chooses one of the two |
| `wifi: nog niet ingesteld` | ✅ | no wifi has been chosen yet. Normal at the first start |
| `wifi: gewoon verbinden lukt niet, …` | ⚠️ | the first attempt failed. The node tries other ways by itself. The end of the line tells how many characters the saved password has (never the password itself): if that number is wrong, type it again |
| `wifi: nog een poging (alleen WPA2)` | ⚠️ | another attempt, WPA2 only. If `verbonden (alleen WPA2)` follows, all is well: your router and the node did not agree on WPA3 or PMF |
| `wifi: nog een poging (alleen WPA2, minder zendvermogen)` | ⚠️ | another attempt, WPA2 only and less transmit power. If this works, also try another USB cable or adapter |
| `wifi: verbinden lukt niet, …` | ❌ | none of the attempts worked. The reason follows, see the table below |
| `wifi: je netwerk is te horen: kanaal …, … dBm, beveiliging …` | ⚠️ | the node does hear your wifi but cannot join. Look at the reason and at the security. More lines = more access points with the same name |
| `wifi: je netwerk is niet te horen op 2,4 GHz (…)` | ❌ | your network is not heard: too far away, 2.4 GHz is off, or the name is not exactly right (capitals count) |
| `wifi: let op, het wachtwoord begint of eindigt met een spatie` | ⚠️ | the password starts or ends with a space, often picked up when copying. Type it again |
| `wifi: eigen netwerk MC7580-Setup aan, open http://192.168.4.1` | ⚠️ | connect to that network and open the address to set up your wifi |
| `wifi: verbinding weg, …` | ⚠️ | your wifi dropped while the node was on. The node keeps trying by itself |
| `wifi: weer verbonden` | ✅ | it solved itself. If you see this often, the signal is weak |
| `wifi: opnieuw verbinden` | ⚠️ | it did not come back by itself, or the network looked connected but did nothing. The node tries again on its own, every few minutes |
| `wifi: al een minuut weg, noodnetwerk MC7580 aan, open http://192.168.4.1` | ⚠️ | the node can be reached on its own network and looks every 2 minutes whether your wifi is back |
| `wifi: je netwerk is er weer, verbinden` | ✅ | your network is back and the node is trying it |
| `wifi: terug, noodnetwerk uit` | ✅ | everything is back to normal |

The reason behind `verbinden lukt niet` (cannot connect) and `verbinding weg` (connection lost):

| Reason | Meaning | What to do |
|---|---|---|
| `netwerk niet gevonden (naam, afstand of alleen 5 GHz)` | network not found | check the name, move the node closer and see whether 2.4 GHz is on |
| `geweigerd door de router, meestal een fout wachtwoord` | refused by the router, usually a wrong password | type the password again |
| `de beveiliging past niet (zet de router op WPA2 of WPA2/WPA3)` | the security does not match | change the [security of your router](#settings-in-your-router) |
| `het signaal is te zwak` or `de router is niet meer te horen` | the signal is too weak, or the router can no longer be heard | move the node closer to the router |
| `er zitten al te veel apparaten op de router` | too many devices on the router | restart the router or remove a device |
| `de router antwoordt niet` or `de router verbrak de verbinding` | the router does not answer, or ended the connection | restart the router. If it stays, go through the [router settings](#settings-in-your-router) |

### Clock (NTP)
| Line | | Meaning and solution |
|---|---|---|
| `NTP: tijd gezet via internet (…)` | ✅ | the clock is right |
| `NTP: tijd gezet via je router (…)` | ✅ | also fine: the internet did not answer, your router did |
| `NTP: vier uur geen antwoord, andere server` | ⚠️ | the clock keeps running. The node asks another server and reconnects the wifi if needed |
| `NTP: … antwoordt niet` | ⚠️ | this server stayed silent for 20 seconds, the next one gets its turn. Only a problem if no `tijd gezet` follows |
| `NTP: klok voorlopig gezet via de telefoon` | ✅ | the page passed on the time of your phone. Fine for chatting; the node keeps looking for a time server |
| `NTP: … geeft een onmogelijke tijd, overgeslagen` | ⚠️ | that server, usually your router, does not know the time itself. Check the time in your router |
| `NTP: nog geen tijd: geen wifi` | ⚠️ | solve the wifi first |
| `NTP: nog geen tijd: wifi verbonden, maar geen DNS (geen internet?)` | ❌ | the node has no internet. See whether your router is online and whether parental controls or a filter block the node |
| `NTP: nog geen tijd: DNS werkt, maar geen server antwoordt, ook de router niet (UDP 123 geblokkeerd?)` | ❌ | your network blocks time traffic. Turn on the time server in your router, or allow UDP port 123 |

### Radio and messages
| Line | | Meaning and solution |
|---|---|---|
| `rx 108B snr 11.2 rssi -66` | ✅ | received a packet: its size, quality and strength. An SNR above 0 is good, below -10 is on the edge |
| `tx 60B` | ✅ | sent a packet |
| never a line with `rx` | ❌ | the radio hears nothing: check the antenna and the radio settings |
| `advert van …: repeater, 1 hop` | ✅ | someone announced themselves: a person (`persoon`), a repeater, a room or something else (`overig`) |
| `bericht …: nog geen repeater gehoord, opnieuw verstuurd (1 van 3)` | ✅ | after 5 seconds no repeater had passed your message on, so the node sends it again, at most 3 times |
| `bericht …: met de hand opnieuw verstuurd` | ✅ | you tapped send again yourself |

### Push
Every notification the node sends to your ntfy server gives one line. The code is in brackets: a number of 200 or higher comes from the server, a number with a minus means the node did not reach the server properly.

| Line | | Meaning and solution |
|---|---|---|
| `push: ok (200)` | ✅ | the server accepted the notification. If you do not see it, look at [Push does not arrive](#push-does-not-arrive) |
| `push: geen verbinding (-1 connection refused)` | ❌ | the server was not found or does not answer. Check the address for typing errors. With your own server: is it on and is the port right? |
| `push: geen verbinding (-2 …)`, `(-3 …)`, `(-4 …)` or `(-5 connection lost)` | ⚠️ | the connection dropped halfway. Usually the wifi signal is weak, or the server was busy for a moment |
| `push: geen verbinding (-7 no HTTP server)` | ❌ | something other than a web server answers at that address. Check the address and the port |
| `push: geen verbinding (-8 too less ram)` | ⚠️ | too little memory at that moment. If it comes back, restart the node |
| `push: geen verbinding (-11 read Timeout)` | ⚠️ | the server did not answer within 6 seconds. The notification may still have arrived |
| `push: fout 301`, `302`, `307` or `308` | ❌ | the server redirects to another address. Enter the address without `http://` in front, then the node uses https by itself |
| `push: fout 400` | ❌ | the server does not understand the request. Check that there is nothing extra after the server address |
| `push: fout 401` or `403` | ❌ | you may not use this topic: it belongs to someone else, or your own server wants a login. The node cannot log in to a server, so choose another topic or allow writing without a login |
| `push: fout 404` | ❌ | the address is wrong, or there is no ntfy on that server |
| `push: fout 429` | ⚠️ | too many notifications in a short time, or your limit for the day is reached. Wait a while; if it stays, only turn push on for the conversations you really need |
| `push: fout 500` up to `504` | ⚠️ | a fault at the server. Try again later |
| `push: overgeslagen, geen wifi` | ⚠️ | skipped: the node had no wifi. It does not send missed notifications later |
| `push: overgeslagen, er wachten er al vier` | ⚠️ | skipped: four were already waiting. Too many at once, or the server is slow |
| `push: overgeslagen, te weinig geheugen` | ⚠️ | skipped: too little memory. If it happens more often, restart the node |

Do you see **no** `push:` line at all while you expected one? Then the node sent nothing. That happens when:
- push is off, or turned off for that group or conversation;
- the message in a group does not mention your name with `@`. Your name must be exactly the same as the name on your node.

### Page and status
| Line | | Meaning and solution |
|---|---|---|
| `web: pagina geopend` | ✅ | someone opened the page |
| `web: bestaat niet (404) /…` | ✅ | a browser asked for something that does not exist, often an icon. Harmless |
| `status: …` | ✅ | an overview every minute, see below |

The status line explained: `status: wifi 192.168.1.20 -55 dBm, chip 54 C, accu 4034 mV, geheugen 129648 vrij (laagst 106492), 7 berichten`

| Part | Meaning | Take note if |
|---|---|---|
| `wifi … dBm` | the address and how well the node hears your router | it says `geen wifi` (no wifi), `eigen netwerk` (own network) or `noodnetwerk` (emergency network), or the signal is below -75 |
| `chip` | temperature of the chip. It is always warmer than the room; 50 to 60 degrees is normal | above about 70: give it air or take it out of the sun |
| `accu` | battery voltage in mV | below about 3500: charge the battery |
| `geheugen … vrij` | free memory. Around 125000 is normal | it keeps dropping. Below 30000 the node refuses requests |
| `laagst` | the lowest free memory since the start | it drops further every day |
| `berichten` | number of messages since the start | |

### How much memory is left?
At the bottom of the settings, *RAM usage* shows two percentages. They tell what is **in use**: the first one now, *peak* the highest since the start. The log shows what is **free**, in bytes.

This is how you convert it. Type `heap` in the CLI. You get, for example (the numbers differ per node):

`heap vrij 130000 van 240000, laagste ooit 89000, grootste blok 90000`

That is: free, total, lowest ever and largest block.

- **Free in percent:** the lowest divided by the total, times 100. Here 89000 ÷ 240000 × 100 = 37%.
- **In use (the peak):** 100 minus that number. Here 63%.

The peak rises a little in the first hours and should then stay about the same. If it keeps rising day after day, restart the node and [report it](#still-stuck). With less than 30000 free the node refuses requests and the page shows *geheugen bijna vol*.

## Error messages on the page
Messages from the node itself appear in Dutch.

| Message | Meaning and solution |
|---|---|
| *No connection to the node* | the phone cannot reach the node. Are you still on the same wifi? See [I cannot open the page](#i-cannot-open-the-page) |
| *even wachten*, *bezig*, *vorig bericht wordt nog verstuurd* | the node is still busy with the previous thing. Try again after a few seconds |
| *niet verstuurd: de node staat op een andere groep* | not sent: another phone switched groups. Choose your group again and send it once more |
| *geheugen bijna vol* | less than 30 kB of free memory. Close other open pages; if that does not help, restart the node |
| *vergrendeld: …* | the settings are locked. Unlock them under Settings → Security, or type `unlock <password>` in the CLI |
| *verzoek van een andere website geweigerd* | you opened the page through a name with a dot, such as `mc7580.fritz.box`. Use the IP address or `mc7580.local` |
| *maximaal 6 gesprekken*, *maximaal 8 privégroepen* | it is full (at most 6 conversations, at most 8 private groups). Delete one first |
| *bericht te lang* | make the message shorter; characters like é and emoji count for more than one |
| *opslaan mislukt* | saving failed: the node could not write to its memory. Restart it. If it stays, [report it](#still-stuck) |
| *de node heeft geen internet* | the node has no internet, which push needs. See [Wifi](#wifi) |

## Still stuck?
MC7580 is a hobby project without a help desk. So go through this first:

1. Did you do [the first three steps](#try-this-first)?
2. Does your node run the [latest version](../../releases)? It may already be solved.
3. Did you look up the lines with ⚠️ and ❌ from the log in [the tables above](#all-log-lines-and-what-they-mean)?
4. Is it already listed under [Issues](../../issues)? Search for the error message.

**Is it an error in the firmware**, such as a crash that keeps coming back? Then report it under [Issues](../../issues). There is no promise that someone will look at it soon, but this gives a report the best chance:

- Open **Log** and tap **Copy** before you restart the node. You then have the version, your board, the radio settings, the browser and the log on your clipboard.
- Write down what you did, what you saw and what you already tried.

The button leaves out on purpose: the name of your wifi, your own name, the name of your group and the names from adverts. Passwords and message texts are never in the log.

**Never share** your private key, your wifi password, the key of a private group or the password of a repeater.
