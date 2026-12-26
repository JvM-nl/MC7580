# MC7580: technical information

**[Nederlands](TECHNISCH.md)** · **English**

This document goes with the [README](README.en.md), which explains what MC7580 is and how to get started. Here you find everything for those who want to go deeper: flashing, building, locking, the console, privacy in detail and how private messages work. The code itself is explained in [CODE.en.md](CODE.en.md).

The web interface is in Dutch. Labels in *italics* are shown as on screen, with an English translation in brackets where it helps.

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
The first time you flash the **complete** file `mc7580-merged.bin` at address `0x0` of the Heltec V3 (ESP32-S3), over USB. You can do this with a web flasher that accepts your own `.bin`, or with `esptool`:

```
esptool.py --chip esp32s3 write_flash 0x0 mc7580-merged.bin
```

After that you can update without a cable: open `http://mc7580.local/update` (or your node's IP address, or Settings → Expert → *Update*) and choose `mc7580-upgrade.bin`. The page shows which version is installed now, shows the progress and checks the file (checksum); when the node is reachable again, the button *Chat herladen* (reload chat) becomes active. Your settings, key and conversations are kept. Messages are in working memory and disappear on restart.

**First start:** connect to the wifi `MC7580-Setup`, go to <http://192.168.4.1> and choose your network. After that the node is reachable at <http://mc7580.local>.

**Emergency network:** if your wifi drops while the node is running (and login with a password is on), the open network `MC7580` appears after about a minute at <http://192.168.4.1>. The page stays locked. Every 2 minutes the node looks for your wifi and switches back as soon as it is there; ntfy and NTP do not work in the meantime.

Make a backup of your key before an update (Settings → key backup). A failed flash can make the node unusable for a while.

## Building
GitHub → Actions → **Build MC7580** → Run workflow. Then download the artifact `MC7580-heltec-v3`:
- `mc7580-merged.bin`: for flashing the first time (address `0x0`)
- `mc7580-upgrade.bin`: for updates through the web page (`/update`)

For a tag such as `v3.0` the workflow also makes a release with both files. The code is C++ for PlatformIO (Arduino, ESP32-S3) based on MeshCore 1.19. The web page is a single file, `app/web_page.h` (plain HTML, CSS and JavaScript, without external libraries).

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
- **Lost the password?** Unplug the node and plug it in again. For the first five minutes after starting, the login screen shows the button *Wachtwoord resetten* (reset password; tap twice to confirm). That turns the login password off, after which you can set a new one. After those five minutes the button disappears and the node refuses the reset. Within those five minutes anyone on your wifi can do this, so it is meant for a node on a home network.
- It is still plain http: on your own wifi the password and the cookie can be overheard. It keeps out curious housemates and other devices, not an attacker listening on your network.

### Requests from other websites (cross-site)
A website on the internet can try to make your browser talk to your node (`mc7580.local` or the IP address). That is why the node refuses **commands** (sending messages, changing settings) that come from another site or where the host name is not the node itself. Valid are an IP address, `mc7580.local` or a name without a dot.

**Reading** messages, conversations and adverts is not restricted by default. If you also want to protect that (against a DNS-rebinding attack), turn it on in the console:
- `set crosssite on` checks reading in the same way; `set crosssite off` turns that off again; `get crosssite` shows the state
- When it is on, the page no longer works through a host name with a dot (for example `mc7580.fritz.box` or a VPN name). Open the node through the IP address or `mc7580.local` then
- Can you no longer reach the page? Open it through the IP address and type `set crosssite off`

## Network and internet
The wifi is only used locally: the node connects to your wifi network and the web page is reachable on the local network. The page loads nothing from outside (no external scripts, fonts or images) and messages travel exclusively over LoRa, not over the internet. One exception: if you yourself tap the globe behind a name (or *Kaart* (map) at a repeater), your browser opens OpenStreetMap in a new tab. The page itself does not make that connection.

The only thing the node uses from the internet by default is **clock synchronisation via NTP**, so that messages get the right time (and, only if you turn on push, the ntfy server you enter yourself, see [Notifications](#notifications)). For the clock these servers are used (Dutch time servers from SIDN Labs, with the Dutch NTP pool as a fallback):
- `ntppool1.time.nl` and `ntppool2.time.nl` (TimeNL, [time.nl](https://time.nl))
- `nl.pool.ntp.org` (fallback)

That is a small UDP request on port 123, after starting and then regularly. Without internet everything works as usual; the clock is then set to your browser's time (when you send a message) and the status line shows a `~` instead of a green tick.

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
- **Delivery:** a message is sent with at most 3 attempts. One tick ✓ means sent, two ✓✓ means the other person has confirmed it. At the last attempt the node erases the known route, so the message goes as a flood.
- **Route:** MeshCore learns the route to a contact by itself once messages have gone back and forth. The node only keeps that route in working memory (it changes often), and on the contact card you see it as soon as it is known.
- **Contact card:** tap the name in a conversation. You see the full public key, can set a name of your own (only on your phone) and delete the conversation.
- **Viewing adverts:** at the bottom of the message list is *Adverts bekijken* (view adverts). It shows all adverts your node has heard, including repeaters. Your phone keeps at most 200 of them.

## Groups, region and range
- A hashtag group gets its key from the name (`#hiking`); a private group uses a key of its own. `public` is MeshCore's public group.
- The **region** (scope) is a filter for repeaters: a message with region `nl-ut` is only forwarded by repeaters that know that region (MeshCore 1.10 or newer). The node puts the chosen region on everything it sends as a flood: group messages, adverts and private messages that go as a flood. A private message that goes through a known route has no region.
- If your adverts or messages do not arrive while the receiver is in range, try the same region as the repeaters in your neighbourhood.
- A group or region you are in at that moment can also be deleted. The page then first steps to another group (the first favourite that is on, otherwise `public`; for a region: no region) and then erases the old one.
- **Path hash size** (Settings → Berichten, with Expert on): a message that goes through the mesh as a flood notes a piece of each repeater's key along the way. By default 2 bytes per repeater, so at most 32 hops (the room for the path is 64 bytes). With 1 byte that is 64 hops, with 3 bytes 21. More bytes means less chance that two repeaters with the same hash are mixed up. Choose 1 byte if repeaters in your neighbourhood do not pass on your messages: older repeater firmware cannot handle longer paths.

## Managing repeaters
This is off by default. Under Settings, in the group *Expert*, turn on *Repeaterbeheer* (repeater management) to see the *Repeaters* tab. It works independently of the Expert switch.

**What it does.** The node then also acts as a MeshCore user talking to a repeater, like the official app. It logs in with the admin password, asks for the status, the neighbours and the version, and sends commands from the MeshCore CLI. The page hides those commands behind cards (identity and location, radio, behaviour, adverts, contact details, access and regions) and shows per card whether the change succeeded. The CLI itself (chip *CLI*) gives you the raw command line, with `help`.

**Guest or admin.** Any repeater with a guest login without a password lets you ask for a status, version or neighbours (if a guest password is set, that does not work). Configuring is only possible with the admin password. A repeater remembers that you are logged in in its working memory; if it restarts, you have to log in again. The page notices that and shows *Beheer* (manage) again.

**What is not possible.** Some commands only work in the repeater through the serial port and not over the radio: `stats-core`, `stats-radio`, `stats-packets`, `get acl` and `log`. The status in the *Status* tab contains most of the numbers you would want from them. Alerts from the repeater (memory full, transmitted in busy air, radio briefly deaf, internal alert) are shown there too.

**Speed.** Every request and every answer goes over LoRa, so a step takes seconds. Reading out a card is several steps in a row (one `get` per value). After the first answer the node remembers the path to the repeater and everything goes direct instead of as a flood. If a login, status or neighbours request still does not arrive, the node erases that path and tries once more as a flood. A command from the CLI is never repeated automatically, because it could then be executed twice.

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
- **Group:** only a push when someone mentions you with @name (switch *Push bij @naam* (push on @name) in the group's expanded menu, on by default). **Private conversation:** a push for every message if you turn that on in the conversation's expanded menu (off by default).
- The notification never contains the message text or the sender, only "Je bent genoemd in #group" (you were mentioned) or "Nieuw privébericht" (new private message).
- The connection is encrypted, but the server's certificate is not checked; the node therefore cannot see whether it is talking to the real server.
- The topic works as a password: anyone who knows it can read along and send fake notifications. Choose a topic nobody can guess.
- Server, topic and the state per group are in flash (`/ntfy` and `/ntfyg`). An @name always gives a tone in the page, with or without push.

## Storage and limits
| What | Where | How much |
|---|---|---|
| Group messages | node working memory | 200 messages in total; when full the oldest of ordinary groups go first, then of favourites |
| Groups in the background | node | up to 8 groups |
| Private conversations (name and key) | node flash | at most 6 |
| Path hash size | node flash | 1, 2 or 3 bytes (default 2) |
| Private messages | node working memory; copy on your phone | on the phone the newest 120 per conversation |
| Heard adverts | node working memory; copy on your phone | node 64, phone 200 |
| Settings, key, favourites | node flash | |

## Console
In Settings turn on the switch **Expert instellingen** and tap *CLI*, *RX-log*, *Log* or *Stats* under *Gereedschap* (tools; below the collapsed groups, not in the Expert group itself). Each button opens a screen of its own with the name in the heading: the command line, the RX log, the live log or the *Ontvangst statistieken* (reception statistics). The cross goes back to the settings. *Update* goes to the page for firmware updates. With Expert on, the things you would otherwise do with `set tx`, `set cad`, `set crosssite` and `lock` appear in the normal groups: *Zendvermogen* (transmit power) and *Kanaal controleren (CAD)* (channel check) under Radio, and a group *Beveiliging* with cross-site protection and the lock (turn on, unlock, change password, turn off). The Expert switch is only remembered in this browser. `help` shows all commands, among them `advert`, `lock`, `unlock`, `get`/`set` for radio settings such as `cad` and `tx`, and `set crosssite on|off` (see [Access and locking](#access-and-locking)).

## Diagnostics: API pages
The node has a few pages you can simply open in the browser (replace `<ip>` with your node's address). Useful when something is wrong. `/api` shows this list on the node itself too.

| Page | What you see |
|---|---|
| `/ping` | whether the node is alive |
| `/api/state` | status: radio, wifi, name, group, version |
| `/api/messages?ch=%23group` | messages of a group (`?after=number` for only new ones) |
| `/api/messages?ch=@a1b2c3d4` | messages of a private conversation (8 characters of the key) |
| `/api/msg?i=number` | details of one message |
| `/api/seen` | what the node has heard per group and region |
| `/api/adverts` | adverts the node has heard since it started |
| `/api/convs` | the private conversations (name, key, number of messages, route) |
| `/api/favs` | the page's favourites |
| `/api/push` | push (ntfy): server, topic and state per group (GET); set (POST); `/api/pushmode` (state) and `/api/pushtest` (test notification) |
| `/api/log` | the node's serial log (`?after=position`) |
| `/api/rx` | raw list of received packets |
| `/api/hops` | reception statistics per repeater (GET); POST resets the counters to zero |
| `/api/auth` | is login on and are you logged in: `li`, `ok` (always reachable) |
| `/api/login`, `/api/logout` | log in with the password (gives the cookie) and log out (always reachable; the rest returns `401` without a login) |
| `/api/loginset` | turn the login password on (`on=1`, `pw`, `pw2`) or off (`on=0`); only works if you are logged in |
| `/api/rpt` | a repeater's last answer (only with repeater management): `st` 0 nothing, 1 busy, 2 answer, 3 failed |

The page also uses commands you do not open in the browser bar (`/api/send`, `/api/dm`, `/api/conv`, `/api/advert`, `/api/hash`, `/api/rpt` and others). Sharing the output of `/api/convs` and `/api/adverts` is safe (public keys only). Never share the output of the identity export in the settings: it contains your private key.
