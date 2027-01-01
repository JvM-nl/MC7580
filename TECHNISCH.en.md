# MC7580: technical information

**[Nederlands](TECHNISCH.md)** · **English**

This document goes with the [README](README.en.md), which explains what MC7580 is and how to get started. If something does not work, look in [PROBLEMS.en.md](PROBLEMS.en.md). Here you find everything for those who want to go deeper: flashing, building, locking, the console, privacy in detail and how private messages work. The code itself is explained in [CODE.en.md](CODE.en.md).

The web interface speaks English, German and Dutch. Labels in *italics* are the Dutch ones, with an English translation in brackets where it helps.

- [Flashing and updating](#flashing-and-updating)
- [Building](#building)
- [Access and locking](#access-and-locking)
- [Network and internet](#network-and-internet)
- [Privacy](#privacy)
- [Private messages: how they work](#private-messages-how-they-work)
- [Groups, region and range](#groups-region-and-range)
- [Managing repeaters](#managing-repeaters)
- [Notifications](#notifications)
- [Storage and limits](#storage-and-limits)
- [Console](#console)
- [Diagnostics: API pages](#diagnostics-api-pages)

## Flashing and updating
The first time you flash the **complete** file `mc7580-v3-merged.bin` at address `0x0` of the Heltec V3 (ESP32-S3), over USB. You can do this with a web flasher that accepts your own `.bin`, or with `esptool`:

```
esptool.py --chip esp32s3 write_flash 0x0 mc7580-v3-merged.bin
```

**Heltec V4 (not tested):** use `mc7580-v4-merged.bin` (first time) and `mc7580-v4-upgrade.bin` (updates). Always flash the file that belongs to your board; a V3 file on a V4 (or the other way round) does not work properly. See [Heltec V4](#heltec-v4-not-tested).

After that you can update without a cable: open `http://mc7580.local/update` (or your node's IP address, or Settings → Expert → *Update*) and choose `mc7580-v3-upgrade.bin`. The page shows which version is installed now, shows the progress and checks the file (checksum); when the node is reachable again, the button *Chat herladen* (reload chat) becomes active. If the chat was still open somewhere, on another phone or as an app on your home screen, that page loads itself again as soon as you look at it. While you are typing or another screen is open, such as Settings, it waits. Your settings, key and conversations are kept. Messages are in working memory and disappear on restart.

**First start:** connect to the wifi `MC7580-Setup`, go to <http://192.168.4.1> and choose your network. After that the node is reachable at <http://mc7580.local>.

**Emergency network:** if your wifi drops while the node is running (and login with a password is on), the open network `MC7580` appears after about a minute at <http://192.168.4.1>. The page stays locked. Every 2 minutes the node looks for your wifi and switches back as soon as it is there; ntfy and NTP do not work in the meantime.

Make a backup of your key before an update (Settings → tap your name → *Private sleutel*, private key). A failed flash can make the node unusable for a while.

## Building
GitHub → Actions → **Build MC7580** → Run workflow. Then download the artifact `MC7580-heltec-v3`:
- `mc7580-v3-merged.bin`: for flashing the first time (address `0x0`)
- `mc7580-v3-upgrade.bin`: for updates through the web page (`/update`)

The same build also makes the Heltec V4 (artifact `MC7580-heltec-v4-NIET-GETEST` with `mc7580-v4-merged.bin` and `mc7580-v4-upgrade.bin`). If that build fails, the V3 build and the release still go ahead.

For a tag such as `v3.0` the workflow also makes a release with all available files. The code is C++ for PlatformIO (Arduino, ESP32-S3) based on MeshCore 1.19. The web page is a single file, `app/web_page.h` (plain HTML, CSS and JavaScript, without external libraries). During the build the page is packed with gzip (about 3.4 times smaller) and put in the firmware like that; the browser unpacks it by itself.

## Heltec V4 (not tested)
The V4 build (`MC7580_V4` in `platformio.ini`) is made with the pins and the power-amplifier control from MeshCore (`variants/heltec_v4/`, taken over from MeshCore). It is **not tested on a real Heltec V4**: that a V4 starts it, the radio works and the screen turns on has not been seen yet. Only the OLED variant is prepared, not the TFT one.

What differs from the V3:
- **Transmit power:** the V4 has an extra amplifier. The value at *Transmit power* is what the radio chip outputs; the amplifier makes more of it. The default is therefore **10** (about 21 dBm at the antenna) instead of 22 as on the V3. A higher value drives the amplifier harder; mind the transmit powers you are allowed to use.

  | Transmit power (chip) | At the antenna, according to Heltec (868 MHz) | Measured by users | Current while sending |
  |---|---|---|---|
  | 1 | 12.2 dBm | 7.0 dBm | |
  | 5 | 15.8 dBm | 12.2 dBm | |
  | 10 (default) | 21.3 dBm | 20.3 dBm | |
  | 12 | 23.2 dBm | 22.5 dBm | |
  | 14 | 24.6 dBm | 24.3 dBm | |
  | 16 | 26.6 dBm | 25.3 dBm | 468 mA |
  | 17 | 27.2 dBm | 27.1 dBm | 589 mA |
  | 18 | 27.9 dBm | 27.3 dBm | 605 mA |
  | 20 | 28.6 dBm | 27.7 dBm | 709 mA |
  | 22 (maximum) | 29.0 dBm | 28.4 dBm | 741 mA |

  Above 17 you gain hardly any power, but the consumption goes up a lot. The values differ per board; the V4 revision that was measured is not stated. Source: [MeshCore issue 1708](https://github.com/meshcore-dev/MeshCore/issues/1708) and Heltec's table in Meshtastic #8070.
- **Screen:** the power for the little screen (Vext) is switched on with a low signal, the same as on the V3. When the time is up the V4 only puts the screen to sleep; the V3 also cuts its power.
- **Amplifier:** the V4.2 and V4.3 have a different amplifier chip. The firmware recognises it by itself at start-up.
- **Receive amplifier:** only the V4.3 can switch the extra receive amplifier (LNA). As in MeshCore it is **off by default**. Switch it with `set radio.fem.rxgain on` or `off` in the console (`get radio.fem.rxgain` shows the state), or with the switch *Ontvangstversterker (V4.3)* (receive amplifier) under Settings (with Expert on). The choice is kept. The V4.2 and the V3 do not have that switch. Not tested yet.
- Under Settings the version line shows which board it is, and on the V4 `niet getest op dit bord` (not tested on this board).

If something does not work, feel free to report it.

## Access and locking
By default there is **no login**: anyone on your wifi who knows the address can read, write and change the settings. If you do not want that, turn on the lock in the [console](#console), or with the switch *Instellingen vergrendelen* (lock settings) under Settings → Beveiliging (security; visible with Expert on):
- `settings.lock on <password>` locks the settings. After that everyone can still read and send messages and switch between the groups and regions that are already known; settings, key, new groups and regions, and firmware updates are blocked
- `unlock <password>` unlocks for 10 minutes (and stays unlocked as long as you are busy); `settings.lock on` locks again immediately; `settings.lock off` turns the lock off completely

This is a simple lock for home use and not real security: the connection is plain http, so the password can be overheard on your own wifi, and the unlock applies to everyone on the network, not only to your device.

### Logging in
Separate from the settings lock you can set a **login password** (Settings → Beveiliging → *Inlogwachtwoord*). You turn the switch on, type the password twice (the second field is the check) and then it is active. It is a password of its own, not the one for `settings.lock`. The page then shows a password screen and the node gives nothing away without a login: messages, adverts, status, log and firmware update then return `401`.
- After the right password the phone receives a random 16-byte key in a cookie (`mc`, `HttpOnly`, `SameSite=Strict`). The node remembers four of them in flash memory (`/sess`), also after a restart; a fifth phone replaces the oldest.
- The lock at the top left (visible in the list of groups and messages) only logs out this phone. The phone stays logged in until you tap the lock yourself.
- Turning the switch off logs out all phones. You can set another password by turning the switch off and on again. After a wrong password a new attempt is only possible after three seconds.
- **Lost the password?** Unplug the node and plug it in again. For the first five minutes after that, the login screen shows the button *Wachtwoord resetten* (reset password; tap twice to confirm). That turns the login password off, after which you can set a new one. After those five minutes the button disappears and the node refuses the reset. It is not possible after a normal restart (saving the settings, an update), nor on the open emergency network. So start the node on your own wifi. Within those five minutes anyone on your wifi can do this, so it is meant for a node on a home network.
- It is still plain http: on your own wifi the password and the cookie can be overheard. It keeps out curious housemates and other devices, not an attacker listening on your network.

### Requests from other websites (cross-site)
A website on the internet can try to make your browser talk to your node (`mc7580.local` or the IP address). That is why the node refuses **commands** (sending messages, changing settings) that come from another site or where the host name is not the node itself. Valid are an IP address, `mc7580.local` or a name without a dot.

**Reading** messages, conversations and adverts is not restricted by default. If you also want to protect that (against a DNS-rebinding attack), turn it on in the console:
- `set crosssite on` checks reading in the same way; `set crosssite off` turns that off again; `get crosssite` shows the state
- When it is on, the page no longer works through a host name with a dot (for example `mc7580.fritz.box` or a VPN name). Open the node through the IP address or `mc7580.local` then
- Can you no longer reach the page? Open it through the IP address and type `set crosssite off`

## Network and internet
The wifi is only used locally: the node connects to your wifi network and the web page is reachable on the local network. The page loads nothing from outside (no external scripts, fonts or images) and messages travel exclusively over LoRa, not over the internet. One exception: if you yourself tap the globe behind a name (or *Kaart* (map) at a repeater), your browser opens OpenStreetMap in a new tab. The same goes for the arrow behind the version number, at the bottom of the settings: it shows a list of the documents, and a tap on one of them opens GitHub. The page itself does not make those connections.

The only thing the node uses from the internet by default is **clock synchronisation via NTP**, so that messages get the right time (and, only if you turn on push, the ntfy server you enter yourself, see [Notifications](#notifications)). For the clock these servers are used (Dutch time servers from SIDN Labs, with the Dutch NTP pool as a fallback):
- `ntppool1.time.nl` and `ntppool2.time.nl` (TimeNL, [time.nl](https://time.nl))
- `nl.pool.ntp.org` (fallback)
- **your own router**: many routers, such as a FRITZ!Box, hand out the time in your home network. This traffic does not leave your home.

The node asks them one by one: if one does not answer within 20 seconds, it is the next one's turn. After a full round without an answer it tries the next one every 5 minutes. The log (filter on *NTP*) shows which server answered.

That is a small UDP request on port 123, after starting and then regularly. Without internet everything works as usual; the clock is then set to your browser's time (when you send a message) and the status line shows a red cross ✗ instead of a green tick.

## Privacy
**In the node (flash):** your settings, including the wifi password (cannot be requested through the web page), the identity key, the keys of private groups, the favourites, the name and public key of your private conversations (at most 6) and the lock (only as a hash). Messages are only in working memory and are gone after a restart.

**In your browser:** the message history per group and per private conversation, your names (including the names you give to contacts yourself), your favourites and the adverts you have heard are on your device. Forgetting a group also erases the history of that group; deleting a private conversation also erases the name you gave it.

**Repeater password:** a repeater's admin password goes into the air encrypted. Anyone who picks up your radio packets sees that you are talking to a repeater, but not the password. By default your node keeps the password in its own flash (file `/rppw`, plain text, at most 8 repeaters), so that you only enter it once; you can turn that off when logging in or erase it later. It is not on your phone and the page never gets it back. Anyone who physically reads out the node's flash can read it.

**Over the radio:** messages in a public group such as `public` can be read by anyone with a MeshCore receiver, and your name is on every message. An **advert** contains your name and your public key and can be picked up by anyone in range. The node does not send a location. An advert is only sent when you ask for it (at the bottom of the message list → *Mijn advert versturen* (send my advert), or the command `advert`) or when you start a new private conversation (then at most once a minute).

**Over the internet:** by default only NTP for the clock (see above). If you turn on push (ntfy), the node also connects to the ntfy server you enter; it sees your network's IP address, the topic and the moment of each notification, but never the message text (see [Notifications](#notifications)). The node looks up the NTP server names through your router's DNS; if you want a European or Dutch resolver there, set it on the router. The server sees your network's IP address, as with any time synchronisation.

**Other websites:** the node refuses commands that another website tries to send through your browser (also to the firmware upload), and only serves requests that go to the IP address, `mc7580.local` or a name without a dot. Visitors' IP addresses do not end up in the log.

**First installation:** the setup network `MC7580-Setup` is open, so the wifi password travels over the air unencrypted. Do the first installation at home.

## Private messages: how they work
A private message is end-to-end encrypted between two MeshCore identities. That only works if both sides know each other's **advert** (name and public key).

- **Starting a conversation:** with *+ Nieuw bericht* (new message) you choose a name your node already knows from adverts (*Chat* at "advert bekend" (advert known)), or you tap *Chat* at "nog geen advert" (no advert yet) and your node waits until the other person sends their advert. The conversation then shows dotted in the list with "Wacht op advert van …" (waiting for advert from …) and becomes a normal conversation by itself as soon as the advert arrives.
- **Entering name and key yourself:** if an advert does not arrive, for example because repeaters filter it or it only goes a few hops, open *Naam en sleutel invoeren* (enter name and key) on the same screen. The key is the other person's public key: 64 characters (0-9 and a-f). It is shown on their side under Settings, behind the key icon next to the name. The conversation then starts immediately, without an advert. The first message goes as a flood, because the node does not know the route yet; it learns it as soon as the other person answers.
- **Your own advert:** the other person must also have your advert. For a new conversation the node sends it automatically (at most once a minute). You can also send it through *Mijn advert versturen*, at the bottom of the message list. Adverts go into the mesh as a flood, with the region range you chose.
- **Delivery:** a message is sent with at most 4 attempts (with a known route: 2 over the route and 2 as a flood; without a route 3 as a flood). One tick ✓ means sent, two ✓✓ means the other person has confirmed it. After the second attempt the node erases the known route, so the message goes as a flood. A confirmation goes back in the same region as the message. With the repeat button (↻) on a failed message the node erases the route at once and sends a flood, and then two more floods, each with a longer pause (see below). Under the text the bubble shows what happened: *poging 2/4* (attempt 2 of 4) while it is busy, *na 3× opnieuw* (after 3 repeats) on a confirmed message, and a red *Mislukt* (failed) pill with the repeat button when nobody confirmed.
- **Route:** MeshCore learns the route to a contact by itself once messages have gone back and forth. The node only keeps that route in working memory (it changes often), and on the contact card you see it as soon as it is known.
- **Contact link:** a MeshCore contact link (`meshcore://…`) holds someone's advert. Paste it into the key field at *Nieuw bericht* (new message): name and key are filled in (the short form `meshcore://contact/add?name=…&public_key=…` works too). You copy your own link with *Mijn contactlink kopiëren* (copy my contact link), under *Adverts* in the message list. That way you can add someone without waiting for their advert.
- **Contact card:** tap the name in a conversation. You see the full public key, can set a name of your own (only on your phone) and delete the conversation.
- **Viewing adverts:** at the bottom of the message list is *Adverts bekijken* (view adverts). It shows all adverts your node has heard, including repeaters. Your phone keeps at most 200 of them.

### Private messages under the hood
This is what really goes over the air. If you wonder "why does this not arrive?", start here.

- **There is no message id.** A private message is recognised by the sender's **time stamp** (seconds, from his clock), the **text** and the **attempt number**. The number the page uses in its archive is local only, for the bubble. Two different messages in the same second differ by their text.
- **Confirmation (ACK).** The receiver computes a short hash (4 bytes) of time stamp, attempt number, text and the sender's key, and sends it back. The node knows the expected hash of every attempt and sets the message to ✓✓ as soon as one arrives. So every attempt has its own ACK; a late ACK of an earlier attempt counts too.
- **Attempts.** Attempt 0 is the first packet. Automatically attempts 1, 2 and 3 follow, each with the **same time stamp** (so the other side sees they are copies and shows the message once) and a **new attempt number**. That number sits in the encrypted content, so every attempt is a different packet.
- **Duplicate packets.** Every node, repeaters too, remembers a short hash of the last 160 packets it saw (type and content; not the path and not the region). If it sees a packet again, it drops it: that is how a flood does not go round for ever. A repeat with the same attempt number is therefore **the same packet** and is dropped by every repeater that saw it before. That is why the repeat button also gets a new attempt number (above 3 it travels in an extra byte at the end; older receivers ignore it). On a busy network a repeater forgets a packet sooner.
- **Route or flood.** If the node knows a route to the contact, the message goes **direct** along those repeaters, without a region. Otherwise it goes as a **flood**, with the **default region** (Settings). Flood messages from MeshCore apps teach the node the route: the receiver sends the path back together with the ACK.
- **Region on the answer.** If a private message arrives as a flood, the ACK and the return path go back in the same region, or without a region if the message had none. That way a confirmation does not get lost when the two sides have a different default region. A flood with a region only passes repeaters that know that region: if you are in a different region than the repeaters between you, it dies out.
- **Waiting time.** Per attempt the node waits for the ACK: the estimated air time of the packet plus one extra second. With a known route that time grows with the number of hops (message there, ACK back). A flood does not know how far the other person is, but if the node ever learned a route to that contact, the length of it counts, even after the route was erased. If it knows no route (for example after a restart), the number of hops of that contact's last heard advert counts. A distant contact gets more time that way. Then the next attempt follows, or after the last one the message is marked failed.
- **Repeating by hand.** Three floods, without a route, each with the next attempt number and the same time stamp. The pause after each attempt is longer than the one before (1.5x, 2x and 2.5x the usual waiting time), so a busy network has time to quiet down. While it repeats, a second tap on the button does nothing.
- **Received copies.** The node remembers the last 8 received private messages (sender, time stamp, text) and does not show a copy twice. The ACK always goes back, also for a copy.
- **Limits.** A private message can be 160 bytes at most (a repeat with an attempt number above 3 at most 158, because the extra bytes must fit too; if the text is longer, the node uses the plain number). At most 4 messages wait for a confirmation at the same time; if all four are taken, the oldest gives up. Every attempt costs air time, so on a busy network a repeat at a quieter moment is often better than again at once.

## Groups, region and range
- A hashtag group gets its key from the name (`#hiking`); a private group uses a key of its own. `public` is MeshCore's public group.
- The **region** (scope) is a filter for repeaters: a message with region `nl-ut` is only forwarded by repeaters that know that region (MeshCore 1.10 or newer). The node puts the chosen region on everything it sends as a flood: group messages, adverts and private messages that go as a flood. A private message that goes through a known route has no region. **Every group has its own region**: the node remembers which region belongs to each group (in flash, `/gscope`, so also after a restart). The **default region** (Settings) applies to private messages, adverts and groups without their own region. The list of regions in the region menu is your own list, the same for every group; it is kept with the favourites on the node (`/favs.json`), so it is the same on every phone.
- **Transmit budget.** In the band 869.4 to 869.65 MHz a transmitter may send at most 10% of the time: 6 minutes per hour. The node guards this itself and never goes over it in any hour, not even right after a restart. It can send for about half a minute in a row; after that a good 5 seconds per minute are added and a message waits a moment if needed. In normal use you do not notice: a message takes less than a second at SF7 and 62.5 kHz. This is fixed and not a setting.
- If your adverts or messages do not arrive while the receiver is in range, try the same region as the repeaters in your neighbourhood.
- A group or region you are in at that moment can also be deleted. The page then first steps to another group (the first favourite that is on, otherwise `public`; for a region: no region) and then erases the old one.
- **Path hash size** (Settings → Berichten, with Expert on): a message that goes through the mesh as a flood notes a piece of each repeater's key along the way. By default 2 bytes per repeater, so at most 32 hops (the room for the path is 64 bytes). With 1 byte that is 64 hops, with 3 bytes 21. More bytes means less chance that two repeaters with the same hash are mixed up. Choose 1 byte if repeaters in your neighbourhood do not pass on your messages: older repeater firmware cannot handle longer paths.

## Managing repeaters
This is off by default. Under Settings, in the group *Expert*, turn on *Repeaterbeheer* (repeater management) to see the *Repeaters* tab. It works independently of the Expert switch.

**What it does.** The node then also acts as a MeshCore user talking to a repeater, like the official app. It logs in with the admin password, asks for the status, the neighbours and the version, and sends commands from the MeshCore CLI. The page hides those commands behind cards (identity and location, radio, behaviour, adverts, contact details, access and regions) and shows per card whether the change succeeded. The CLI itself (chip *CLI*) gives you the raw command line. A repeater has no list of commands of its own, so `help` gives links to the lists of [MeshCore](https://docs.meshcore.io/cli_commands/) and [MCRS](https://github.com/neilalexander/mcrs/blob/main/CONFIG.md).

**Guest or admin.** Any repeater with a guest login without a password lets you ask for a status, version or neighbours (if a guest password is set, that does not work). Configuring is only possible with the admin password. A repeater remembers that you are logged in in its working memory; if it restarts, you have to log in again. As soon as you open a repeater, the page asks the node which session it really holds: *Beheerder ingelogd* (green) is true; if the node is not logged in, for example after the node restarted, it shows *uitgelogd* in red. While the node logs in by itself with the saved password it shows *bezig met inloggen…* in orange. Tap *Beheerder*: below the name you see whether you are logged in and whether a password is saved (*wachtwoord bewaard*), and you can change the password or log out. Logging out only forgets the session; the saved password stays. CLI commands and the settings cards are only sent when the node is logged in as admin.

**What is not possible.** Some commands only work in the repeater through the serial port and not over the radio: `stats-core`, `stats-radio`, `stats-packets`, `get acl` and `log`. The status in the *Status* tab contains most of the numbers you would want from them. Alerts from the repeater (memory full, transmitted in busy air, radio briefly deaf, internal alert) are shown there too.

**Speed.** Every request and every answer goes over LoRa, so a step takes seconds. Reading out a card is several steps in a row (one `get` per value). After the first answer the node remembers the path to the repeater and everything goes direct instead of as a flood. The node waits as long as the MeshCore One app: a login by flood up to 40 seconds (direct: 2.5 times the estimated time, at least 5 seconds plus 5 per hop, at most 40), a status or neighbours request 40 seconds, a command 10 seconds up to at most 40. Within that time it sends the request again by itself. If a known path stays silent, the node erases that path and, after a random pause of 1 to 3 seconds, makes one attempt as a flood. If the repeater is still silent, the node is logged out and the page says so. The saved password is never erased by itself and is used again at the next request. A wrong password gives no answer, so no separate message. A command from the CLI is never repeated automatically, because it could then be executed twice.

**What the node keeps.** The node keeps at most one repeater at a time as a contact in working memory (the previous one goes). It only keeps the admin password in flash if you choose so (switch *Bewaar op je node* (keep on your node), on by default); with it, it logs in again by itself, also after a restart of the repeater or the node. On your phone are the list *Jouw repeaters* (your repeaters; name and short key) and a route if you chose one, never a password.

**Route.** By default the mesh finds its own way. In a repeater's screen you can choose under *Route* one repeater the traffic has to go through (useful if the direct way does not work). That choice is stored per repeater on your phone. If you set it back to *Automatisch* (automatic), the node forgets the route and learns a new one.

**Limitations.** A repeater's answer is at most about 160 characters. Long output, such as the region list, is therefore cut off and the page says so. The list of neighbours also comes in pieces of six, strongest first, up to 16.

**Console.** In the [console](#console) there is the command `rpt` (`rpt list`, `rpt ping`, `rpt login`, `rpt status`, `rpt cmd` and `rpt nb`): the same thing, but by hand. Useful if you want to investigate something.

## Notifications
Settings has *Browsermeldingen* (browser notifications). When it is on, this happens as long as the page is open:
- the number of new messages is in front of the tab title, like `(3) MC7580`;
- a short tone plays (your browser only allows that after your first tap or click on the page);
- you are notified of everything, but per group you can turn it off: open the group in the group list and turn *Meldingen* off (the counter in the list stays, only title, tone and pop-up are silent). That choice is only kept in this browser;
- a pop-up from the browser only appears if the page runs in a *secure context*. That is `https`, or `localhost`. On `http://mc7580.local` or an IP address it is not, and then the browser shows no pop-up.

**What is not possible.** A browser notification does not come when the page is closed or the screen is locked. Real web push on iOS needs a web app on the home screen with `https` and a push server on the internet. An ESP32 at home cannot be that, and the page deliberately loads nothing from outside. On a computer Chrome can still treat a plain http address as secure through `chrome://flags/#unsafely-treat-insecure-origin-as-secure`; enter your node's address there. If you do want a notification when the page is closed, use **push through ntfy** (below).

A background tab does not ask for new messages by itself. When *Browsermeldingen* is on, the page therefore checks every 5 seconds whether anything has been added. That costs the node almost nothing.

**Push (ntfy), optional.** Under Settings → Meldingen you enter a server (for example `ntfy.sh`) and a topic yourself. The node then sends an https request to that server itself, and the ntfy app from a third party on your phone shows the notification, also when the page is closed. Without a server and topic the node does nothing with the internet. There are no default values.
- **Group:** only a push when someone mentions you with @name (switch *Push bij @naam* (push on @name) in the group's expanded menu, on by default). **Private conversation:** a push for every message unless you turn that off in the conversation's expanded menu (on by default once push is on).
- The notification never contains the message text or the sender, only "Je bent genoemd in #group" (you were mentioned) or "Nieuw privébericht" (new private message).
- The connection is encrypted, but the server's certificate is not checked; the node therefore cannot see whether it is talking to the real server.
- The topic works as a password: anyone who knows it can read along and send fake notifications. Choose a topic nobody can guess.
- Server, topic and the state per group are in flash (`/ntfy` and `/ntfyg`). An @name always gives a tone in the page, with or without push.

## Storage and limits
| What | Where | How much |
|---|---|---|
| Group messages | node working memory | 200 messages in total; when full, what a phone has already fetched goes first (it keeps 120 per group itself), then the oldest of the group that is furthest above its share. A group with a star may keep one and a half times as many as an ordinary group; what a quiet group does not use goes to the busy groups. Private messages stay longest. A red number in the list means that unread messages were deleted |
| Groups in the background | node | up to 8 groups |
| Private conversations (name and key) | node flash | at most 6 |
| Path hash size | node flash | 1, 2 or 3 bytes (default 2) |
| Private messages | node working memory; copy on your phone | on the phone the newest 120 per conversation |
| Heard adverts | node working memory; copy on your phone | node 64, phone 400 |
| Settings, key, favourites | node flash | |

## Console
In Settings turn on the switch **Expert instellingen** and tap *CLI*, *RX-log*, *Log* or *Stats* under *Gereedschap* (tools; below the collapsed groups, not in the Expert group itself). Each button opens a screen of its own with the name in the heading: the command line, the RX log, the live log or the *Statistieken* (statistics). The arrow goes back to the settings. In the RX log you tap a packet for its details (hash, path, transport codes); the button with the sliders shows the options, among them *Details altijd tonen* (always show details) and *Ruwe pakketten bewaren* (keep raw packets). *Update* goes to the page for firmware updates. With Expert on, the things you would otherwise do with `set tx`, `set cad`, `set crosssite` and `settings.lock` appear in the normal groups: *Zendvermogen* (transmit power) and *Kanaal controleren (CAD)* (channel check) under Radio, and a group *Beveiliging* with cross-site protection and the lock (turn on, unlock, change password, turn off). The Expert switch is only remembered in this browser. `help` shows all commands in two parts. Under *MeshCore* are the commands you also know from a repeater, with the same name: `advert`, `ver`, `reboot` and `get`/`set` for `tx`, `cad` and `radio.rxgain`. Under *MC7580* is what only this firmware knows, such as `status`, `rpt`, `set screen`, `settings.lock`, `unlock` and `set crosssite on|off` (see [Access and locking](#access-and-locking)).

### CPU load and the two cores

The ESP32-S3 has two cores. The settings show the average of both, over 1, 5 and 15 minutes. The command `cpu` in the console shows them per core:

```
cpu 1m 2% 5m 2% 15m 3% | kern0 1% kern1 4%
```

(*kern* is Dutch for core; the numbers are an example.)

| Value | What it is | High? Then look at |
|---|---|---|
| `1m` / `5m` / `15m` | average of both cores over 1, 5 and 15 minutes | only `1m` high is a short peak; if all three stay high, something is going on |
| `kern0` | mostly wifi and network | many requests (several open pages), poor wifi or reconnecting all the time |
| `kern1` | our own code (`loop()`): radio, messages, saving, display | a busy radio network or a fault in the firmware |

- The web server may run on either core, so an open page can count for both.
- The values per core are an average over about 1 minute.
- They are percentages of one core. With `kern1` at 100% and `kern0` at 0% the average shows 50%, so a stuck core looks less bad there than it is. When in doubt, look per core.
- The node measures 0.1 second every 5 seconds. It can miss a peak shorter than a few seconds.

## Diagnostics: API pages
The node has a few pages you can simply open in the browser (replace `<ip>` with your node's address). Useful when something is wrong. `/api` shows this list on the node itself too.

| Page | What you see |
|---|---|
| `/ping` | whether the node is alive |
| `/api/state` | status: radio, wifi, name, group, version, chip temperature (`tc`, tenths of °C) and battery voltage (`bv`, mV) |
| `/api/messages?ch=%23group` | messages of a group (`?after=number` for only new ones) |
| `/api/messages?ch=@a1b2c3d4` | messages of a private conversation (8 characters of the key) |
| `/api/msg?i=number` | details of one message |
| `/api/seen` | what the node has heard per group and region |
| `/api/switch` | switch group (`channel`), set the region of a group (`scopeset=1&scope=…&for=<group>`) or set the default region (`defset=1&scope=…`) |
| `/api/adverts` | adverts the node has heard since it started |
| `/api/card` | your own advert as hex text (POST asks for it, GET returns it); the contact link is `meshcore://` + that text |
| `/api/convs` | the private conversations (name, key, number of messages, route) |
| `/api/favs` | the page's favourites |
| `/api/push` | push (ntfy): server, topic and state per group (GET); set (POST); `/api/pushmode` (state) and `/api/pushtest` (test notification) |
| `/api/log` | the node's serial log (`?after=position`) |
| `/api/rx` | raw list of received packets |
| `/api/hops` | reception statistics per repeater (GET); POST resets the counters to zero |
| `/api/auth` | is login on and are you logged in: `li`, `ok` (always reachable) |
| `/api/login`, `/api/logout` | log in with the password (gives the cookie) and log out (always reachable; the rest returns `401` without a login) |
| `/api/loginset` | turn the login password on (`on=1`, `pw`, `pw2`) or off (`on=0`); only works if you are logged in |
| `/api/rpt` | a repeater's last answer (only with repeater management): `st` 0 nothing, 1 busy, 2 answer, 3 failed; if the node is logged in, `lk` (the repeater, 8 hex) and `lr` (the role) are included |
| `/api/rptout` | the node forgets the session at the repeater (POST; the saved password stays) |

The page also uses commands you do not open in the browser bar (`/api/send`, `/api/dm`, `/api/conv`, `/api/advert`, `/api/hash`, `/api/rpt` and others). Sharing the output of `/api/convs` and `/api/adverts` is safe (public keys only). Never share the output of the identity export in the settings: it contains your private key.
