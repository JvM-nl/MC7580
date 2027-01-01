# MC7580: the code explained

**[Nederlands](CODE.md)** · **English**

This document explains **what** the code does, **how** it fits together and **why** it is built this way. It is meant for anyone who wants to read, change or extend the code. Do you only want to know how to use or flash the node? See the [README](README.en.md) and [TECHNISCH.en.md](TECHNISCH.en.md).

Line numbers change per version. That is why I refer to functions and constants by name: search for them with your editor.

The web interface speaks English, German and Dutch; many names in the code are Dutch (`dwst`, `Instellingen`, and so on). Dutch labels are shown in *italics* with a translation where it helps.

- [The big picture](#the-big-picture)
- [Files and folders](#files-and-folders)
- [How the firmware runs: threads and hand-over](#how-the-firmware-runs-threads-and-hand-over)
- [Firmware, part by part](#firmware-part-by-part)
- [A message's journey](#a-messages-journey)
- [Storage: what is where](#storage-what-is-where)
- [The HTTP routes](#the-http-routes)
- [The web page](#the-web-page)
- [Design choices: the why at a glance](#design-choices-the-why-at-a-glance)
- [How to extend something](#how-to-extend-something)
- [Pitfalls](#pitfalls)

## The big picture

MC7580 is one program on one chip (ESP32-S3 on a Heltec V3) that does three things at once:

1. **Radio.** It talks to the MeshCore network over LoRa: receiving and sending group messages, private messages and adverts.
2. **Web server.** It serves one web page and a series of small JSON routes (`/api/...`) over wifi.
3. **Memory management.** It keeps messages in working memory and settings, keys and conversations in flash.

```
  phone / laptop                        the node (ESP32-S3)                        the air
 ┌──────────────────┐   wifi/HTTP   ┌──────────────────────────┐   LoRa    ┌──────────────┐
 │ web page         │◄─────────────►│ web server (own task)    │           │ other nodes  │
 │ (web_page.h)     │  JSON routes  │   │ sets "pending_*"     │           │ and repeaters│
 │ localStorage:    │               │   ▼                      │           └──────▲───────┘
 │ history,         │               │ loop(): the_mesh.loop()  │◄───────────────┘
 │ lists, read      │               │ sends/receives radio     │
 └──────────────────┘               │ RAM: messages  Flash: settings, keys, conversations
                                    └──────────────────────────┘
```

The node is deliberately **dumb and frugal**: it keeps as little as possible and the phone does the remembering. That suits a chip with little memory, and it keeps your data on your own device.

## Files and folders

| Path | What |
|---|---|
| `app/main.cpp` | All of MC7580's firmware: configuration, storage, the mesh class, the web routes, the display, the lock, `setup()` and `loop()` |
| `app/web_page.h` | The whole web page (HTML, CSS and JavaScript) as one C++ raw string `WEB_PAGE` |
| `app/update_page.h` | The page at `/update` (choose, upload, wait until the node is back) as raw string `UPDATE_PAGE` |
| `app/icon.h` | The logo (180×180 PNG) as bytes, for the phone's home screen |
| `src/` | The MeshCore core (`Mesh`, `Dispatcher`, `Packet`, `Identity`) and `src/helpers/` (among others `BaseChatMesh`, the radio driver, `IdentityStore`) |
| `variants/heltec_v3/` | Pins and radio settings of the Heltec V3 (`target.h`) |
| `variants/heltec_v4/` | The same for the Heltec V4 (not tested), with the power-amplifier control from MeshCore |
| `boards/` | Board description for PlatformIO (`heltec_v4.json`, from MeshCore) |
| `lib/ed25519/` | Cryptography for keys and signatures |
| `arch/esp32/` | Own copy of AsyncElegantOTA (updating through `/update`) |
| `platformio.ini` | Build settings: board, radio pins, `-D` flags, libraries |
| `scripts/gzip-page.py` | Packs `web_page.h` and `update_page.h` with gzip during the build and writes `web_page_gz.h` and `update_page_gz.h` into the build folder (not in the repo) |
| `scripts/progname.py` | Sets the file name `MC7580` and adds the git commit and build time as `GIT_COMMIT` and `BUILD_EPOCH` |
| `scripts/merge-bin.py` | Makes `MC7580-merged.bin` (bootloader + partitions + app in one file for address `0x0`) |
| `.github/workflows/build.yml` | Builds with PlatformIO on GitHub and makes a release for a tag |
| `README.md`, `TECHNISCH.md`, `CODE.md` (each also as `.en.md`), `docs/` | Documentation (Dutch and English) and example screens |

From `app/` the build only takes `main.cpp` (see `build_src_filter` in `platformio.ini`); `icon.h` comes along through `#include`. The two pages first go through `scripts/gzip-page.py`: `main.cpp` includes the packed `web_page_gz.h` and `update_page_gz.h`, so `web_page.h` itself is no longer compiled.

**Why one file for the page?** The page is in the program itself (packed with gzip, about 79 kB instead of 266 kB) and is sent straight from flash memory with `Content-Encoding: gzip`. No file system, no loose files that can get out of step, and not a single request to the internet.

## How the firmware runs: threads and hand-over

This is the most important thing to understand before you change anything.

There are **two kinds of tasks**:

- **`loop()`**: the main task. It runs `the_mesh.loop()` (radio receive and send), the clock, the CPU measurement, the display and all the "jobs" below.
- **The web server** (ESPAsyncWebServer) runs in a task of its own. All route handlers run **one after the other in that one task**, never at the same time as each other. They do run at the same time as `loop()`.

### Rule 1: a web route does not touch the mesh

The mesh code (`BaseChatMesh`, the contact list, the radio) is not thread-safe. That is why a route that has to make something happen does **nothing itself**: it checks the input, puts the data in a `pending_*` variable, sets the flag and answers. `loop()` sees the flag, carries it out and clears the flag.

| Flag | Set by | Carried out in `loop()` |
|---|---|---|
| `pending_send` + `pending_text` | `/api/send` | send a group message, add the message, prepare auto-retry |
| `pending_conv` + `pc_op/pc_name/pc_key` | `/api/conv` | add a conversation (`op=1`) or delete it (`op=2`) |
| `pending_dm` + `pd_key/pd_text` | `/api/dm` | send a private message (`dmSend`) |
| `pending_adv` | `/api/advert` | send your own advert |
| `pending_card` / `card_ready` | `/api/card` | make your own advert as hex text (contact link); the loop makes it, `GET /api/card` returns it |
| `pending_switch` + `sw_*` | `/api/switch` | switch group or region (`applyChannel`) |
| `pending_store` + `store_pending` | `/api/store` | listen to favourite groups in the background |
| `pending_key` + `pk_*` | `/api/key` | store or erase a group's private key |
| `pending_idimport` + `pending_prv` | `/api/id/import` | import identity, then restart |
| `pending_save` + `pending_prefs` | `/api/settings` | save settings, then restart |
| `pending_tx` | console (`set tx`) | set transmit power (the radio is only touched from `loop()`) |
| `restart_at` | `/api/settings`, `/api/id/import` | restart after 1.5 seconds, so the answer still reaches the phone |

As long as a flag is still open, a route answers with **429 "even wachten"** (wait a moment; for example `/api/conv` and `/api/advert`). That way a double tap cannot overwrite anything.

### Rule 2: shared tables are behind the mutex `mtx`

Messages (`msgs`), conversations (`convs`), heard adverts (`heard`), repeater names (`reps`), the watch lists (`wch`, `wrg`) and the keys (`key_*`) are read and written by both tasks. Whoever wants access first does `xSemaphoreTake(mtx, portMAX_DELAY)` and afterwards `xSemaphoreGive(mtx)`.

Two agreements that prevent errors:
- Keep the mutex **short**. A route that lists messages writes into a stream (`AsyncResponseStream`) and releases the mutex as soon as the list is ready.
- Never call something of the mesh while holding the mutex if that itself also takes the mutex. Look at `loop()` at `pc_op == 2`: there the mutex is briefly released before `the_mesh.dmForget(...)`.

### Rule 3: writing flash happens in `loop()`, not in the handler, and not too often

Flash wears out and writing blocks. That is why handlers only set a flag (`reps_dirty`, `convs_dirty`) and `loop()` writes later. Repeater names are written 10 minutes after the start, then at most **once an hour**, and before a restart. `fileSave()` also only writes when the content really changed.

### Rule 4: the route is copied, not shared

The contact list belongs to the mesh task. For the page, `dmTick()` copies the learned route of each conversation to `conv_path[]` once a second (under the mutex). `/api/convs` reads that copy, and so never touches the contact list itself.

### Rule 5: the node must be able to run for months

- `millis()` starts again at 0 after 49.7 days. So always compare a **difference** (`millis() - start > duration`). A comparison by sign (`(int32_t)(moment - millis()) > 0`) is only allowed when `moment` never gets older than 24 days: after that it seems to lie in the future again. For the time since the start there is `upSecs()`.
- `careTick()` clears old moments and restarts the node when the radio has not listened for two minutes, when nothing was heard for a day (after hearing something before), or when the memory has been nearly full for a quarter of an hour. After the restart the log tells the reason.
- If `loop()` hangs for 30 seconds, the task watchdog restarts the node.

## Firmware, part by part

### Configuration and preferences (`WebPrefs`)
`WebPrefs` holds wifi, name, group, region (scope) and the radio settings. They are in `/webchat_prefs` on flash. `PREFS_MAGIC` protects against old or broken files: if the number does not match, the defaults are used (`setDefaults`). The defaults come from `-D` flags in `platformio.ini` (frequency 869.618 MHz, bandwidth 62.5 kHz, SF7, group `public`, region `nl`).

`normName()` turns what someone types into a valid group name: lower case, no spaces, with or without `#`.

### The message store (`ChatMsg`, `msgs[200]`)
All messages, from all groups and conversations, share **one fixed pool** of `MAX_MSGS` (200) slots. No `malloc`, so no memory fragmentation.

Every message has a **tag** (`ch`): the first two bytes of the group's key. For a conversation it is the tag of `"@" + 8 hex digits of the key` (`dmTag`). That way a message belongs to one list without the name being in every message.

When the pool is full, `allocSlot` (using `dropRank`) always picks the **oldest** message of the first kind there is:
1. messages a browser has already fetched (`got`); 25 of each group do stay (`GRP_KEEP`),
2. messages of the group that is furthest above its share,
3. private messages.

The share of a group follows from its weight: a favourite counts for 3, an ordinary group for 2. The group with the most messages per weight gives. So a favourite keeps one and a half times as many messages, a busy group cannot empty a quiet one, and what a quiet group does not use goes to the busy groups by itself. `cls_gone[]` remembers per group the time of the newest received message that disappeared this way (`/api/seen`, field `g`); if that is later than where you stopped reading, the page colours the number red (`lost()`). `refreshChannels()` fills the table `cls_tag/cls_val` and calls `purgeExcept()`, which throws away at once messages of groups you no longer follow.

`rgIndex()` keeps per message the name of the region in which it was received or sent (a table of 8 names). If the table is full, messages of the displaced name get "unknown region", so there is never a wrong name.

### Delivery status and echoes
Your own message has `state`: 0 queued, 1 sent, 2 heard back through a repeater (or, for a private message: confirmed). `echoes[]` keeps up to ten heard copies of the last five own messages for the detail screen: the first four with their path and SNR, the next six only with the last repeater, the number of hops and SNR (`copyAdd()`). Of every path we keep the last 40 bytes (`PATH_KEEP`, 20 hops of 2 bytes); the real number of hops stays known, so the page shows the missing first hops as *Geen info beschikbaar* (no info available).
Received messages get the same through `rxc[]`: `logRx` (so before duplicates are filtered) keeps per packet hash up to ten copies in the same way (only group and private messages, 12 slots, about 2.6 kB of RAM; packets from channels we do not have are never linked and only overwrite unlinked slots, so the copies of the last eleven or so displayed messages are kept). As soon as the message is stored, `rxcLink()` links the slot to the message id; `/api/msg` returns them as `e`, just as for own messages.

### Auto-retry (`RetrySlot`, `retryTick`)
If nobody hears your message back through a repeater, the node sends it again: at most `RETRY_MAX` (3) times, waiting `RETRY_SECS` (5) seconds after every real transmission. The resend gets a new timestamp and so a new packet hash; otherwise repeaters would throw it away as a duplicate. On or off through `retry_prefs.on` (off by default; switch in the settings).

### Repeater names (`reps[48]`)
Every advert from a repeater gives a name for a short key (4 bytes). A message's path consists of such hashes, and that is how the page can show "Utrecht-Noord" instead of `a1b2`. Stored in flash (`/repnames`).

### Group keys (`channelKey`)
- `public` has a fixed, well-known key (`PUBLIC_PSK`).
- A group with a **key of its own** (private) looks it up in `key_name/key_val` (flash, `/keys.txt`).
- Every other name gets as its key the SHA-256 of the name, as with MeshCore hashtag channels. That is why anyone who knows the name can read along.

### Listening to groups in the background (`store_*`, `refreshChannels`)
The mesh has `MAX_GROUP_CHANNELS` slots. Slot 0 is the group you send on; `refreshChannels()` fills the rest with your favourites (`store_names`, supplied by the page). Reception and decryption thus happen for several groups at once, which is why the list can show unread counters.

### Watch lists and "heard" counters (`Watch`, `watchRx`)
A node cannot read a group whose key it does not know, but it can **recognise** it: a group packet starts with a one-byte hash of the key. `wch[]` counts per known name how many packets match; `w_other_ch` counts the rest. For regions it works with the transport code (see below) in `wrg[]`. The page asks for this through `/api/seen` and shows "n messages heard", also for groups you do not follow. It is **counting, not reading along**.

### The reception statistics (`hs_tab[24]`)
Per repeater two counters, kept in `hopStat()` from `logRx` (so before duplicate packets are filtered): `heard` counts the packets that reached us through that repeater, `echo` counts the copies of our own messages that it repeated. The repeater is the **last** hop of a flood packet's path, the only one we really hear directly. A packet without a path comes directly from the sender and counts in `hs_direct`. Direct packets (route direct) do not count: their path is the way still to go. A new repeater takes an empty slot or replaces the one with the lowest sum. The counters are in RAM and start again after a restart. `GET /api/hops` returns them with the name (looked up in `reps`, like `pathJson`); the page works out the percentages (`stPoll`). Other nodes use a different path hash size, so the same repeater arrives as 1, 2 or 3 bytes and then sits in several slots. If the name is known, the node also returns the key (`k`) and `stMerge` merges those rows. An unknown repeater can therefore still appear up to two more times.

### The RX log (`rxlog[40]`)
A ring buffer with the last 40 received packets and their header details (type, route, path, SNR). This feeds the RX log screen in the console. `rx_seq` keeps counting; record `n` is in slot `(n-1) % RX_N`, so the page can ask exactly "everything after number x".

For saving the RX log as JSON there is a second, optional buffer (`rxraw`): off by default, and then nothing is reserved. `POST /api/rxraw` (`on=1`) reserves one block of 16 kB (`rxRawSet`, refuses with 507 when too little memory is free) and `logRxRaw` then keeps every received packet as it came in (`rxRawAdd`): a byte ring with an index of 160 records, the oldest making room. `GET /api/rxraw?after=` returns them, at most 20 at a time (`more`). After a restart it is off again. The page collects them up to 500 and turns them into `[{timestamp, snr, packet}]`, the same format as the MeshCore app.

### Channel load (`air_ms`, `airAdd`)
Every received packet adds its estimated transmission time (airtime) to a bucket per second, over the last minute. `airLoadTenths()` turns that into a percentage, which the page shows as a thin line under the status bar.

### The mesh class `MyMesh` (the core)
`MyMesh` inherits from `BaseChatMesh` (MeshCore) and changes behaviour with overridden methods:

| Method | What and why |
|---|---|
| `allowPacketForward` → `false` | The node **never repeats** other people's packets. It is a user, not a repeater |
| `getAirtimeBudgetFactor`, `getDutyCycleWindowMs` | Transmit budget: never more than 6 minutes of sending in any hour (10%, the legal limit). It allows 33 seconds in a row, after that a good 5 seconds per minute are added |
| `calcRxDelay` | No wait time, because the node does not forward anyway |
| `isAutoAddEnabled` → `false` | No automatic contact list; you manage conversations yourself |
| `onDiscoveredContact` | Every advert passes here: count (`adv_all/adv_chat/adv_rep`), remember repeater names, put in `heard[]`, and call `dmCatch()` for people |
| `onChannelMessageRecv` | A group message: determine the region (own scope or a name from the watch list) and store it with `addMsg` |
| `onMessageRecv` | A private message (only people with a key can be decrypted). Duplicate copies are filtered out with `dm_seen[]` (same sender, timestamp and text hash) |
| `processAck` | A confirmation from the other person: search `dm_out[]`, set the message to "arrived" |
| `logTx` | A packet has really left the radio: status "sent" and the wait time for auto-retry starts |
| `logRxRaw` | First, raw reception: update signal strength and airtime |
| `logRx` | Every received packet, before duplicates are filtered: if your own message comes back, a repeater has forwarded it (status "heard back"); otherwise update the watch lists |
| `sendFloodScoped` / `floodOut` | **Everything** the node transmits goes as a flood with path hashes of `path_hash_bytes` bytes (default 2), and with the transport code of the chosen region if there is one |
| `getCADEnabled` | "Listen before talk" on or off (console: `set cad on`) |

**Tracking packets (`tracks[16]`, `findTrack`).** After sending, `trackLast()` remembers the packet's hash with the message id. That is how `logTx` recognises when the packet goes on the air and `logRx` when a repeater sends it back.

**Regions (scope).** A region is a transport code derived from the name: the key is the first 16 bytes of the SHA-256 of `"#" + name`. Repeaters (MeshCore 1.10 and higher) only let a packet with a region code through if they know that region. The node puts the code on every outgoing flood packet (`applyChannel`, `floodOut`). **A region of its own per group:** `prefs.scope` is the default region (private messages, adverts, groups without their own region). A table `gs_name[]`/`gs_scope[]` (max 16, file `/gscope`) also keeps the region per group. `groupScope(g)` returns a **copy** (`String`) of the region of a group, because the table can shift when a row disappears; `gsSet`/`gsDel`/`gsFind` maintain it. `applyChannel(channel, scope, default)` sets the region of the group you are in, and `floodOut(pkt, delay, group)` picks, for every outgoing flood packet, the region of that group (without a group: the default region). `-` means *no region on purpose*; empty means *use the default region*. A reply to a flood that came in (ACK and return path) uses the region of that packet (`reply_ctx`).

### Private messages (`Conv`, `dm*`)
This is where most of the work is. The idea: a private message needs the other person's **public key**, and that is only in their advert.

- `convs[6]` (`CONV_MAX`): name and key of the people you have a conversation with, in flash (`/convs`). A conversation without a key (`has_key = 0`) waits for an advert.
- `heard[64]` (`HEARD_MAX`): all adverts the node hears (people, repeaters, rooms, sensors), in RAM only. If the list is full, the oldest **repeater** goes first, so people stay the longest.
- `dmCatch()`: if an advert from a person comes in whose name matches a waiting conversation, the node takes over the key and stores it.
- `dmApplyContacts()`: puts the people from `convs[]` into the mesh as contacts (without a known route: `OUT_PATH_UNKNOWN`). Called after every change.
- `dmSend()`: sending through `sendMessage`. The mesh chooses by itself: if it has a learned route, the message goes direct, otherwise as a flood. The message goes straight into the store as "sent".
- `dmTick()` (every `loop()`): if no confirmation comes within the expected time (+1 second), a new attempt follows. With a known route that is **four attempts**: two over the route, then the node erases the route and two go out as a flood (the old route may be out of date). Without a route it is three floods. After that the message is marked failed. The page shows a repeat button (↻); it erases the route at once and sends **three floods** (`o.manual`, `o.max = 3`), with attempt number `o.base + o.n` (`base` = the repeats so far plus one). The pause grows: `(est + dm_wait_extra) × (1 + 0.5 × n)`. The wait of a flood takes the distance into account: `floodWait()` uses the length of the last learned route (`conv_hops[]`, also after it was erased), or else the hops of the last advert (`heard[].hops`), and applies the same formula as for a direct path. With attempt number 0 the packet would be bit for bit equal to the first, and every repeater that saw that one drops it (`wasSeen`, 160 hashes over type and content). Above 3 the number sits in an extra tail byte (`composeMsgPacket`); if the text is too long for that, `dmSend` falls back to `att & 3`.
- `onPeerDataRecv()`: a private message that arrives as a flood gets its confirmation (ACK and return path) in the **same region**; if it came without a region, the answer goes without one. This way a confirmation is not lost when two nodes have a different default region. Everything the node sends itself as a private message or advert uses the default region (`prefs.scope`); a group message uses the region of that group (`gs_*`, file `/gscope`).
- `dm_out[4]` (`DM_OUT_MAX`): the messages waiting for a confirmation. If all slots are taken, the oldest gives up.
- `sendAdvert()`: your own advert as a flood (with the chosen region). It contains **no location**, only name and public key.

Messages of private conversations are only in RAM on the node. The phone keeps them (the newest 120 per conversation).

### Path hash size (`path_hash_bytes`)
The number of bytes per repeater in a flood's path: 1, 2 or 3. `PATH_HASH_BYTES` (2) is only the default. The value is in `/pathhash` (two bytes: a fixed marker and the value) and is a file of its own, so that changing `WebPrefs` does not erase the wifi password. `floodOut` passes the value to `sendFlood`; the Mesh class refuses anything outside 1 to 3. `POST /api/hash` with `v=1|2|3` sets it, `GET /api/state` returns it as `ph`. The ping to a repeater is a trace packet and has its own size (`rpt_psz`).

### Managing repeaters (`rpt_*`, `rptTick`)
For the page, the node does what the official MeshCore app does for a repeater. Everything follows **rule 1**: the web route sets a flag, `loop()` calls `the_mesh.rptTick()` and talks to the mesh.

- **Request.** `POST /api/rpt` with `op` = `ping`, `login`, `status`, `cmd` or `nb`, the repeater's key (`k`, 64 hex), an argument (`a`) and an optional route (`v`, 2 to 8 hex characters: 1 to 4 repeaters). At most one request runs at a time; if one is still busy, the route answers with 409 and an error message. In practice the page chooses one repeater as the route; the firmware accepts up to four.
- **Answer.** The page asks `GET /api/rpt` until `st` is 2 (answer) or 3 (failed). An answer has the kind (`op`), the repeater (`k`, 8 hex) and for instance the status values (`s`, with `ev` for the alerts), the neighbours (`nb`, `tot`) or the text of a command (`txt`). The page first looks after 350 ms and then every 500 ms.
- **One repeater as a contact.** `rptTick` temporarily makes the repeater a contact (`ADV_TYPE_REPEATER`, without path). Another repeater replaces it. That way we use `BaseChatMesh`'s `sendLogin`, `sendRequest` and `sendCommandData`, and the mesh takes care of encryption, ACKs and the path.
- **Logging in follows by itself.** If the page asks for status or neighbours and the node is not logged in, `rptTick` first sends a login (`rpt_chain` remembers what must follow) and then the question.
- **Keeping the path.** The learned path stays in the contact, so after the first answer everything goes direct. A manual route (`rpt_via`, 1 byte per hop) is erased again at the next request without a route (`rpt_via_set`). If no answer comes (`rpt_deadline`, set with `rptBudget`: login by flood 40 s, direct max(2.5×estimate, 5 s plus 5 s per hop) up to 40 s, status and neighbours 40 s, `cmd` max(10 s, 2×estimate) up to 40 s; a ping stays estimate plus 4 s), `rptTick` erases the learned path. Within the budget `rptTick` sends the request again (`rptSendReq`; `rptGap` gives the spacing, `rpt_sends` counts: login at most 2, status and neighbours by flood at most 2, direct at most 8). `rpt_tags` remembers the tags of all attempts, so a late answer to an earlier attempt counts too (`rptTagOk`). If there was a path, after a pause of 1 to 3 s (`rpt_hold`) one new attempt as a flood follows (`rpt_retried`); a `cmd` is never repeated. If that stays silent too, `rptTick` clears `rpt_logged` and, if we were logged in, sets `rpt_lo`.
- **What the node knows.** `rpt_logged` and `rpt_lkey` remember which repeater we are logged in to. After a restart of our own or a time-out they are gone. That is intended: the repeater only remembers the login in its working memory. `rpt_role` is the role from the login answer. `GET /api/rpt` returns the session the node really holds as `lk` (first 4 bytes of the key, 8 hex) and `lr` (role) as soon as `rpt_logged` is true; for a failed request (`st` 3) the answer also holds `lo` (1: the node is logged out) and `ntp` (false: clock not synchronised). A `cmd` is only sent with `rpt_role` of 2 or higher; otherwise it fails at once with *eerst inloggen als beheerder* (log in as admin first), and the page then logs in again by itself. `POST /api/rptout` clears `rpt_logged` (409 while a request is running); the saved password stays.
- **Admin password on the node.** `/rppw` holds lines of `<64 hex key> <password>` (at most 8, plain text), only if the user chooses *Bewaar op je node* (keep on your node). `POST /api/rptpw` stores or, with an empty `pw`, erases a password; `GET /api/rptpw` only returns the first 8 characters of the keys that have one, never a password. A `POST /api/rpt` with `op=login` and `s=1` makes the node fetch the saved password itself (`rpPwGet`); without one it answers 409. The page then logs in again by itself when a repeater has forgotten us.
- **Answer limit.** An answer to a command fits in one packet (about 160 characters). Neighbours come in pieces of `RPT_NB_PAGE` (6), up to `RPT_NB_MAX` (16).
- **Console.** `rptCmd` is the matching console command `rpt`, meant for investigation.

### Network, clock and display
- `startWifi()`: tries your wifi (20 seconds). If that fails while the network was heard, `wifiOtherWays()` makes two attempts of 15 seconds: WPA2 only (PMF off, so no WPA3 either) and WPA2 only at 11 dBm. `wifi_way` remembers until the restart what worked. For those two the driver's automatic reconnect is off, because it writes the settings again and turns PMF back on; `fbTick()` then does it every 20 seconds with `wifiGo()`. If nothing works, the node starts the open access point `MC7580-Setup` for the first setup. If a wifi name is stored and nobody has visited the setup page for 5 minutes, the node restarts to try again (for example after a power cut where the router is still starting up). If login is on, the node starts the emergency network instead after a failed start (see `fbTick()`).
- `fbTick()` / `fbStart()` / `fbStop()`: emergency network `MC7580` (open, only with a login password). After 60 s without wifi: AP+STA mode, automatic reconnect off. Every 120 s an asynchronous scan, only if no phone is on the emergency network; if the stored wifi is seen, `WiFi.begin()`, and once connected the emergency network goes off (NTP and mDNS again). Without a login password the emergency network stops. `ap_mode` (setup network) stays separate; the "ap" field in `/api/state` stays tied to that.
- `WiFi.setSleep(false)`: no wifi sleep mode, so the page answers immediately.
- The clock comes from NTP (`ntppool1.time.nl`, etc.; `ntpStart()`). `ntp_ok` is only set when an NTP server really answers (the SNTP callback, `ntp_got`), not because the system clock is filled in: that already gets a start date at boot. If it fails, `ntpStart()` asks the next server from `ntpName()` (time.nl, the router, pool.ntp.org), every 20 seconds in the first round and every 5 minutes after that; after that round `ntpWhy()` writes the reason to the log. Until then the page sets the clock to the phone's time: through `/api/time` (`pending_set_time`) and when sending (`pending_browser_time`).
- OLED (128×64): shows the name, the wifi network and the IP address for the time in `oled_secs` (`set screen`, 30 seconds by default, 0 = always on). The time counts from the end of `setup()`, so once the wifi start has finished. The PRG button wakes it again. Only redraw when something changes (`oled_key`), to spare flicker and I²C traffic.

### Security of the web side
- **`host_name` / `hostNorm()` / `hostLoad()` / `hostSave()`**: the name of the node on the network (`<name>.local`). It lives in its own file `/hostname` (empty or missing = `mc7580`), so the stored settings do not change. `hostNorm` keeps only `a-z`, `0-9` and `-`. Used by `WiFi.setHostname`, `MDNS.begin` and the OLED screen; the page sends it with the other settings and it takes effect after the restart. A name without a dot or ending in `.local` passes `crossSite()`.
- **`crossSite()` / `denyCross()`**: a page on the internet could make your browser send to `http://mc7580.local`. Requests that come from another site (`Sec-Fetch-Site`), with a foreign `Origin`, or with a host name that is not the node itself (against DNS rebinding), are refused. Valid are an IP address, `mc7580.local` or a name without a dot. For the write routes this is always on. The read routes with messages and conversations (`/api/messages`, `/api/msg`, `/api/convs`, `/api/adverts`) go through `denyRead()`, which only applies the check if you have set `set crosssite on` in the console (`cross_read`, off by default, stored as the third byte of `/radiox`). That is a choice because a host name with a dot then also blocks reading; an IP address and `mc7580.local` always work.
- **The lock** (`lock_on`, `isLocked`, `denyLocked`): when locked the node only allows reading, sending and switching between known groups and regions. The password is only a hash (SHA-256 with a prefix) in `/lock`. A wrong attempt delays 3 seconds (`lock_cool`). Unlocked stays valid for 10 minutes and is extended on use. The explanation for users is in [TECHNISCH.en.md](TECHNISCH.en.md#access-and-locking).
- **`denyHeap(r)`**: if free memory drops below 30 kB, the larger routes refuse with 503 instead of letting the node hang.
- **`sendFresh(r, type, text)`**: an answer the browser must never keep (`Cache-Control: no-store`), for keys, logins and the console.
- **Keys do not leave the node unasked**: `/api/state` only shows the *names* of private groups. Requesting a group key (`/api/keyget`) or exporting your identity (`/api/id/export`) are separate POST routes that sit behind the lock.

### CPU measurement (`cpuTick`)
The ESP32-S3 has two cores. An **idle hook** counts how often the idle task runs; the less often, the busier the core. A hook that asks to "keep running" keeps the core awake, so it is only on for 0.1 second every 5 seconds. The 100% reference point is measured at start-up and grows with the highest idle speed of the last five minutes, so a start that was too low corrects itself. The averages over 1, 5 and 15 minutes work like the load averages on Linux. This decides how full the CPU bars in the settings are.

### The console (`runCmd`)
The commands (`help`, `advert`, `get`/`set`, `version`, `uptime`, `heap`, `flash`, `cpu`, `wifi`, `radio`, `msgs`, `status`, `reboot`, `settings.lock`/`unlock`, `get`/`set crosssite`, `get`/`set radio.rxgain`, on the V4 also `radio.fem.rxgain`) are plain text comparisons. Commands that change something (`set`, `reboot`) do not work if the node is locked. The output goes into a ring buffer (`LogPrint`, 6 kB) that also goes to the serial port; the page reads it through `/api/log?pos=`.

### `setup()` and `loop()` in order
`setup()`: idle hooks and CPU calibration, create the mutex, start board and radio, mount SPIFFS, read everything in (`loadPrefs`, `loadReps`, `loadConvs`, `loadRetryPrefs`, `loadStore`, `loadKeys`, `loadLock`), start the mesh and set conversations as contacts, apply radio settings, fill the watch lists, start display and wifi, register routes.

`loop()` per round, in this order: mesh and clock, CPU and display, battery and temperature (every 10 seconds), status line in the log (every minute), write repeater names (after 10 minutes, then at most every hour, and before a restart), then the **pending jobs** (sending, conversations, private message, advert), `dmTick()`, saving conversations, `retryTick()`, transmit power, switching group/region, favourites, private keys, importing identity, saving settings, restarting if needed, wifi recovery and NTP. The `delay(1)` at the start gives the wifi tasks and the idle task some air; a LoRa packet takes tens of milliseconds anyway.

## A message's journey

### Sending a group message
1. You tap send. The page does `POST /api/send` with the text and its own time.
2. The route checks the length and sets `pending_send`. (The phone's time is only used if there is no NTP clock.)
3. `loop()` calls `the_mesh.sendText()`: the text is packed with your name (`name: text`), encrypted with the group key and queued as a flood (with region code).
4. The message enters the store as `kind 1` (own message). `trackLast()` links the packet hash to it and `retryAdd()` prepares auto-retry.
5. `logTx` sets the status to **sent** (✓). If the node then hears the packet back from a repeater, `logRx` sets it to **heard via repeater** and counts the echoes.
6. The page picks this up at the next poll (`upd` in `/api/messages`).

### Receiving a group message
Radio → `logRxRaw` (signal) → `logRx` (RX log, watch lists) → the mesh decrypts with the known group keys → `onChannelMessageRecv` → `addMsg` (with region and path) → the page picks it up at the next poll.

### A private message
1. Both sides need each other's advert. At "Nieuw bericht" (new message) you choose someone from the heard adverts ("Chat"), or you tap "Chat" at "nog geen advert" (no advert yet) and the node waits until that advert arrives (`dmCatch`). If the page already knows the key, for example because you entered name and key yourself, `dmStart` goes straight to `/api/conv` with `op=add` and `k=`.
2. The page also sends your own advert, at most once a minute, so the other person can find you too.
3. Sending: `POST /api/dm` → `pending_dm` → `dmSend` → `sendMessage`.
4. The other person sends a confirmation. `processAck` sets the message to **arrived** (✓✓). Without a confirmation `dmTick` attempts follow: first over the route, then as a flood.
5. What goes over the air (time stamp, attempt number, ACK hash, duplicate packets, region) is in `TECHNISCH.en.md`, under *Private messages under the hood*. There is no message id: `DmOut.id` is the local number of the bubble, `DmOut.ts` the time stamp that stays the same in all attempts, `DmOut.acks[]` the expected ACK per attempt.

## Storage: what is where

| Data | Place | File or key | Survives restart? |
|---|---|---|---|
| Settings (wifi, name, group, region, radio) | Node, flash | `/webchat_prefs` | yes |
| Identity (private key) | Node, flash | `/identity` | yes |
| Conversations (name + public key, max 6) | Node, flash | `/convs` | yes |
| Repeater names (max 48) | Node, flash | `/repnames` | yes |
| Repeaters' admin passwords (max 8, only if the user chooses so) | Node, flash | `/rppw` | yes |
| Private keys of groups (max 8) | Node, flash | `/keys.txt` | yes |
| Favourite groups that listen along | Node, flash | `/storech` | yes |
| Lock (only a hash) | Node, flash | `/lock` | yes |
| Login password (only a hash; the file exists = login on) and the keys of logged-in phones (4 × 16 bytes) | Node, flash | `/loginpw`, `/sess` | yes |
| Auto-retry on/off | Node, flash | `/retry` | yes |
| Path hash size (1 to 3) | Node, flash | `/pathhash` (2 bytes) | yes |
| Time the display stays on (seconds, 0 = always) | Node, flash | `/screen` (3 bytes) | yes |
| Radio extras (transmit power, CAD, `crosssite`, receive gain: `radio.rxgain`, V4: `radio.fem.rxgain`) | Node, flash | `/radiox` (5 bytes) | yes |
| Favourites (groups) and your own list of regions | Node, flash | `/favs.json` | yes |
| Region per group (`gs_name`/`gs_scope`, max `GS_MAX` = 16) | Node, flash | `/gscope` | yes |
| Push (ntfy): server and topic; state per group or conversation | Node, flash | `/ntfy`, `/ntfyg` | yes |
| Messages (max 200) | Node, RAM | `msgs[]` | **no** |
| Heard adverts (max 64) | Node, RAM | `heard[]` | **no** |
| Read marker, favourites, aliases, history | Phone | `localStorage` | yes, in that browser |

All of the node's own files go through `fileSave()`: first a complete copy (`name~`, then `name!`), only then the old file goes. After a power cut `fileRestore()` finishes the job at start-up. A file that stays the same is not written. The identity (`/identity`) is saved by MeshCore itself.

**localStorage keys on the phone**

| Key | Content |
|---|---|
| `dwst.h.<group>` | history of a group or conversation: the newest 120 messages, for own messages also the last known status (ticks) |
| `dwst_rm` | where you left off reading, per group (time of the last read message) |
| `dwst_rd` | counter value per group at the moment you looked, for the "new" counters |
| `dwst_dmr` | the same for private messages |
| `dwst_favs` | copy of the favourites (groups and regions, what you added and turned off); the node also keeps them in `/favs.json` |
| `dwst_hd` | the list of names ever heard (at most 12 per kind; when full the one not heard longest goes). Only on the phone, never in the node's flash memory |
| `dwst_names` | recent senders for the `@` suggestions |
| `dwst_adv`, `dwst_advx`, `dwst_advz` | heard adverts (max 400), what you deleted and when you erased everything |
| `dwst_alias` | names you gave to people yourself |
| `dwst_rpt` | repeater management on or off |
| `dwst_rpo` | your own repeaters: short key → name (never a password) |
| `dwst_rpv` | chosen route per repeater |
| `dwst_ntf` | notifications on or off |
| `dwst_ntm` | groups for which notifications are off (list of names, at most 50) |
| `dwst_xp` | Expert on or off |
| `dwst_cs` | which groups in Settings are open (name → 1); by default all are closed |

The `dwst` prefixes come from the project's old name. They were deliberately not changed, because otherwise everyone would lose their history at an update.

## The HTTP routes

Everything the page needs. All POST routes go through `denyCross`. Whatever changes settings, keys or the firmware (`retry`, `store`, `key`, `keyget`, `id/export`, `id/import`, `settings`, `conv`) also goes through `denyLocked`. Reading and sending messages, sending adverts, switching between known groups and regions (`switch`, `favs`) and the console (in which the commands that change something look at the lock themselves) stay open for a locked node.

| Route | What |
|---|---|
| `GET /` | The page, gzipped. With `ETag` (build date), so the browser keeps it and the node answers 304 for an equal version |
| `GET /icon.png`, `/apple-touch-icon*.png`, `/favicon.ico` | The logo |
| `GET /ping` | Small test whether the node is reachable |
| `GET /api/state` | Name, group, region, radio, wifi, clock, load, version, memory (`ht` total, `hf` free, `hm` lowest free amount since start), `ph` path hash size, `wf` why the wifi failed (only on the setup or emergency network: 1 not found, 2 refused, 3 other), `tc` chip temperature (tenths of °C) and `bv` battery voltage (mV), both measured in `loop()` every 10 seconds (0 = not yet), `tx`, `cad`, `xs` (cross-site) and `lo` (lock on) for the Expert settings, CPU, names of private groups |
| `GET /api/messages?after=&ch=` | Messages of one group or conversation after an id, **at most 50** at a time (`more` says whether there are more), plus status updates (`upd`) of the last 30 own messages |
| `GET /api/msg?i=` | Details of one message: path, echoes, signal |
| `GET /api/seen` | What the node hears on the radio: counters per group and region |
| `POST /api/watch` | The names the node must recognise |
| `GET/POST /api/push`, `POST /api/pushmode`, `POST /api/pushtest` | Push (ntfy): server and topic (`/ntfy`), state per group or conversation (`/ntfyg`: `0`/`1`/`2` + name, only what differs from the default: group `2` = only on @name, conversation `1`; an old group state `1` counts as `2`, conversation = `@` + 8 hex), test notification. `pushNote()` is called after `addMsg` in both receive hooks; a small queue (4) and a short task (`pushTask`, 10 kB stack) do the sending with `HTTPClient` (https without certificate check, `http://` also works). There is no RAM table: the state is read from the file for each message |
| `GET/POST /api/favs` | Keep favourites on the node (`/favs.json`), so they are on every phone |
| `POST /api/store` | Which groups listen along in the background |
| `POST /api/switch` | Switch group (`channel`), set the region of a group (`scopeset=1&scope=…&for=`) or the default region (`defset=1&scope=…`) |
| `POST /api/key`, `/api/keyget` | Set or request a group's private key |
| `GET /api/adverts` | The heard adverts |
| `GET /api/convs` | The conversations with counter, last message and route |
| `POST /api/conv` | Add or delete a conversation |
| `POST /api/dm` | Send a private message (also for the button "Opnieuw" (again): the page sends the text once more) |
| `POST /api/advert` | Send your own advert |
| `POST /api/card`, `GET /api/card` | Your own advert as hex text (the page puts `meshcore://` in front) |
| `POST /api/retry` | Auto-retry of group messages on or off (`on=1`/`0`) |
| `POST /api/resend` | Repeat once by hand (`id`); at most once per 2 s, the count keeps running |
| `POST /api/hash` | Set path hash size (`v=1`, `2` or `3`) |
| `GET/POST /api/rptpw` | Saved repeater password: POST stores or erases (`k`, `pw`), GET only says which repeaters have one. With `POST /api/rpt` and `op=login` and `s=1` the node uses the saved password |
| `GET/POST /api/rpt` | Repeater management: POST makes a request (`op`, `k`, `a`, `v`), GET returns the state and the answer (with `lk` and `lr` for the session the node really holds) |
| `POST /api/rptout` | The node forgets the session at the repeater; the saved password stays |
| `POST /api/send` | Send a group message |
| `POST /api/settings` | Save settings and restart |
| `GET /api/id/pub` | The public key only, for the identity screen |
| `POST /api/time` | The phone's time (`t`); only counts while NTP does not work |
| `POST /api/id/export`, `/api/id/import` | Backup and restore of the key |
| `GET /api/auth`, `POST /api/login`, `/api/logout`, `/api/loginset` | Logging in (own password, separate from `settings.lock`). All other routes (except `/`, `/ping` and the icons) return `401` if login is on and the cookie `mc` is missing (`denyAuth` at the top of every route). In the page a wrapped `fetch` catches every `401` and shows `#lgn`; `#lkb` is the lock at the top left |
| `GET /api/log?after=`, `GET /api/rx`, `POST /api/cmd` | The console: log, RX log and commands |
| `GET /api/rxraw?after=`, `POST /api/rxraw` | Raw packets for the JSON export of the RX log; on or off (`on=1`/`0`), off by default |
| `GET /api/hops`, `POST /api/hops` | Screen *Statistieken* (statistics): counters per repeater; POST erases them |
| `GET /api` | Overview of the diagnostic routes. **Deliberately last**, otherwise it also catches the routes below it |
| `/update` | The page comes from `app/update_page.h` (a page of its own registered before the library's); the upload itself (POST) is done by AsyncElegantOTA. Behind `otaGate`: only if the node is not locked, you are logged in and the request does not come from another site. The page works out the MD5 itself (the library demands it), checks that the file begins with the byte `0xE9`, follows the progress and waits with `/ping` until the node is back |

Message numbering (`id`) counts up during a session and starts again at 1 after a restart. The page remembers per group the last id it saw (`last`) and only asks for what came after. It recognises a restart by the moment the node started (the phone's clock minus `up`, `bootAt`): if that is more than a minute later than before, it starts again (`nodeNew()`). That also works when the phone was asleep during the restart.

A **private message** is kept in the node without the name, as `": text"`: name and text together do not always fit in the 163 characters. The page puts the name back when it fetches the message, so the history on the phone simply holds `Name: text`.

## The web page

Everything is in `app/web_page.h`: first `<style>`, then the HTML, then one large `<script>`. No libraries, no build step, no external files. That is also the privacy guarantee: there is nothing to load anything with.

### Structure of the script
The script is ordered by subject. Search for these names:

| Subject | Main functions and variables |
|---|---|
| **Showing messages** | `add(m)` makes a row, `fill()` sets the text with links and @-mentions, `stat()` shows ✓/✓✓/failed, `glide()`/`bottom()` scroll, `prune()` keeps the DOM at no more than 250 rows |
| **Fetching** | `poll()` (messages), `state()` (status every 5 s, 15 s when quiet), `refreshSeen()` (every 15 s), `tick()` sets the rhythm |
| **History on the phone** | `histGet`, `remember`, `renderArch`: every message seen is kept, so that after a restart of the node the old messages come from the phone |
| **Read and "NIEUW"** | `rm`, `readTick`, `markNew`, `nwUpdate`: the "NIEUW" (new) line above the first unread message and the button that jumps to it |
| **Scrolling back** | `fdUp`: the floating date while scrolling; `dnUp`: the arrow down with the number of unread messages below. On the phone only, no traffic |
| **Group list** | `favs`, `cur`, `seen`, `buildInto`, `openDD`, `closeDD`, `doSwitch`, `toggleFav`, `forget` |
| **Message list** | `dm`, `buildDm`, `dmLoad`, `dmStart`, `dmCatch`, `openNew`, `dmDel`, `dmRetry`, `dmMark` |
| **Adverts** | `adv`, `advSync`, `openAdv`, `advAutoSend` |
| **Header** | `chips()` (the two capsules Groepen/Berichten or the conversation's name), `unreadElsewhere()`, `groupsUnread()`, `dmUnreadTotal()` |
| **Screens over the page** | `openOv(title, node, mode, home)`, `hideOv`, `ovBack` (where you return to) |
| **Gestures** | the IIFE at "swipes": left on a message = reply; right in a chat = to the list; in the lists (phone) Groups to the left = Messages, Messages to the right = Groups. The two lists lie next to each other like pages (`pgPeek`, `pgGo`). In a browser the first 24 px of the screen are left for iOS |
| **Keyboard** | `fit()` and `follow()` let the page grow with `visualViewport` |
| **Console** | `conOpen`, `logPoll`, `rxPoll`, `cliAdd` |
| **Key** | `openIdentity` (backup and restore) |
| **Repeaters** | `rpApply`, `rpTab`, `rpList` (list), `rpDet` (one repeater), `rpLogin` (the login screen with the switch *Bewaar op je node*), `rpSvLoad`/`rpPwSave` (saved passwords), `rpReq`/`rpReq0` (request and waiting for the answer; `rpReq` logs in again by itself with a saved password and then shows *bezig met inloggen…* (logging in…) through `rpBhSet`), `rpSync` (when a repeater is opened, compares the session on the node with the page and sets `rpLost`), `rpBeh` (the Beheerder row: green logged in, red logged out, orange busy; `rpLogin` also shows the session, the saved password and Log out), `rpPop` (the *Uitgelogd* notice), `RPS` (the settings cards), `rgFetch` (regions), the terminal with `rpPrevT`/`rpCurT` for the back button |
| **Push** | `push` (the node's state), `loadPush`, `pushUi`, `pgSave`; the Push row in `mountInfo` (`pushRow`) and in a conversation's contact details, only visible if push is on |
| **Notifications** | `ntOn`, `ntPop`, `ntBeep`, `ntCheck`, `ntCnt` (counts unread, without groups you turned off through `ntMute`), `ntHint`; the right-click menu `#cm` (only with a mouse) |
| **Expert** | `xpOn`/`xpApply` (class `xon` on `#cfg` shows all elements with class `xi`; those sit in the normal groups), `xcmd` (sends a console command to `/api/cmd`), `lkDraw`/`lkGet` (the lock), `conOpen(tab)` for the buttons CLI, RX log, Log and Stats; the console no longer has tabs, `conTabSet` only sets the view and the title in `#cstt`, and `conBack` remembers whether the cross has to go back to the settings |
| **Settings** | `.cs` (group) with `.csh` (head) and `.csb` (body); the class `o` means open, remembered in `dwst_cs`; only one group is open at a time (`csAll`, `csSh`). Mind: `.cb` is already the counter bubble, do not use that name |
| **Identity** | `openIdentity` builds the screen with the same classes as the settings (`.gl`, `.grp`, `.fl`) under `#idb`. Mode `idn` of `openOv`: the cross and the back gesture go back to the settings (`cfgBack`) instead of closing the overlay |

### How the page talks to the node
A simple rhythm of **polling**: the page asks, the node answers. No WebSockets, because those cost the node memory and an open connection per device.

- `poll()` every 3 seconds; every second in the minute or half minute after sending or switching (`fast`), and every 10 seconds if the tab is hidden.
- After 2 minutes without a touch, key, mouse movement or new message (`quiet()`) that becomes every 8 seconds, and the status every 15 seconds. The first touch (`act()`, `wake()`) asks for everything at once and restores the rhythm. There is no setting for this on purpose.
- Writing to `localStorage` goes through `lsSave()` for everything that changes often: at most once a minute, and at once (`lsFlush()`) when you leave the page. That spares the phone's battery and flash memory.
- One `poll()` at a time: the flag `polling` prevents double questions. If the user switches group while an answer is still on its way, that answer is thrown away and asked again at once.
- An answer is at most 50 messages; with `more` the page asks again after 40 ms.
- The page remembers the last id (`last`) and asks `?after=<last>`. That way hardly anything goes over the line per poll.

### Why the phone keeps the history
The node keeps messages only in RAM. The page keeps every message it sees in `localStorage` (the newest 120 per group or conversation). After a restart of the node, or on a new page, we first show that copy (`renderArch`, rows with `a:1`) and replace it with the real messages as they come in. The result: no empty screen, and still no messages on the node.

### Unread counters
There are two ways, matching where the data comes from:
- **Groups:** the node counts per name how many packets it heard (`/api/seen`, field `c`). The page remembers the counter from the moment you looked (`rd`) and shows the difference (`fresh()`). Field `m` is the counter at the last mention of you; when it is above `rd`, an @ appears behind the count (`atMe()`).
- **Conversations:** the node counts the received messages per conversation (`ci` in `/api/convs`). The page remembers that state per conversation (`dmr`) and shows the difference (`dmUn()`).

The **Back** button (`#bk`) shows the total of all groups and conversations except the screen you are on now (`unreadElsewhere()`). Above 99 it says `99+`; at 0 the counters disappear.

### Lists and the sheet style
On a phone a list is a **sheet** (`#dd`) that comes up from the bottom; on wide screens the list is on the left and the chat on the right (`wide()`, media query from 900 px). `ddType` says which list is open: `ch` (groups), `rg` (regions) or `dm` (messages). The list opens straight from what the page already knows and then refreshes in the background; it only sorts again when nobody is touching it (`ddTouched`), otherwise rows jump under your finger.

In the wide layout nothing lies on top of the list at the bottom: the rows slide under the rounded corner of the column, and the last tile block (`.ddg.fill`) runs down to the foot of the column and has its own round corners there.

### Screens over the page (`openOv`)
Settings, new message, adverts, new group and contact card are one mechanism: a screen over the page with a title and a close button. In a browser a `history` entry makes the phone's "back" swipe close the screen instead of leaving the page. As an app on the iPhone home screen there is no history (`HIS`); there the page handles the swipe from the left edge itself. `ovBack` remembers which list was open when you tapped the gear, so that you come back there. If you close Adverts with the cross, everything closes at once (a double jump back).

### Showing things safely
Other people's text never goes into the page as HTML. `mk()` makes elements with `textContent`, and links are built from plain text. A message can therefore not inject script or markup. Names that end up in the URL or in `localStorage` are cleaned (`cleanList`, `normN`).

### Message length
The limit for a group message is 150 bytes minus your name (`LIM`, through `nameBytes`); a private message has no name in front of the text and may be 150 bytes (`setLim`). They are **bytes, not characters**: an emoji counts for 4. `chk()` counts with `TextEncoder`.

### Dark mode and design
The colours are CSS variables (`--acc`, `--gc`, `--sgb`, `--sgp`, `--sgt`, ...) with a light and a dark set. Dark mode is remembered per browser. The look is deliberately calm: light surfaces, round corners, one accent colour (purple) only for counters and lines.

## Design choices: the why at a glance

| Choice | Reason |
|---|---|
| The node never repeats packets | It is a user. A repeater belongs in a high place, and an extra repeater in the house pollutes the air |
| Everything as a flood with the chosen region | Learning a route costs traffic; for short text messages a flood with a region is simple and reliable. Own private messages do use a learned route if there is one |
| Routes not in flash | Routes go out of date quickly. Learning again is cheaper than trusting a wrong route |
| Messages only in RAM | Flash wears out and messages are volatile. The phone keeps the copy |
| Not keeping private messages on the node | The node is a shared wifi device; the conversations belong on your phone |
| Conversations in flash (name + key, max 6) | Without a key the node cannot decrypt anything, and the key is not secret (it is a public key) |
| Polling instead of WebSockets | Less memory, simpler, works behind any proxy and survives the phone's sleep mode |
| At most 50 messages per answer | A short mutex hold time and a small answer buffer |
| Fixed pools (`msgs[200]`, `heard[64]`, ...) | No `malloc` in the main path, so no memory fragmentation after days of running |
| One mutex for everything | Simple and enough: the critical parts are short |
| Writing flash only now and then | Flash memory wears out; `reps_dirty` and `convs_dirty` bundle write actions |
| `pending_*` instead of calling directly | The mesh is not thread-safe; one thread touches it |
| No location in adverts | Privacy: an advert only mentions name and public key |
| No external connections on the page | Privacy and works without internet. Only a plain link (globe `locLink()` behind a name, *Kaart* at repeaters) opens OpenStreetMap when the user taps it; the globe looks the name up in the adverts stored on the phone (`adv`, with `la`/`lo`), so without extra memory on the node |
| `dwst` prefix in localStorage stays | Otherwise everyone loses their history at an update |
| One file for the page | One source, one version, no file system needed |
| Repeaters: the page asks, the node never waits | A web route must not block the mesh; an answer takes seconds. The page checks every half second whether the answer is there |
| The path to a repeater is kept until nothing comes back | Direct is faster and needs less airtime than a flood. An outdated path costs one failed attempt, after which the node learns a new one |
| A repeater's password kept on the node (`/rppw`, plain text, the user's choice) | Enter it once and never again, also after a restart of the repeater. The page never gets it back (only the first 8 characters of the key); anyone who physically reads the flash can read it |
| Path hash size in a file of its own | `WebPrefs` has a fixed length; an extra field would erase all settings (also the wifi password) at an update |
| No web push; push only optionally through ntfy | Web push needs `https` and a server of its own on the internet; the node and the page stay local by default. Anyone who wants a notification with the page closed turns on ntfy themselves (the user's own server and topic, never a default) |
| No fingerprint check for new conversations | Simplicity over theory; you link on a known name or advert. If you want certainty, check the key on the contact card |

## How to extend something

### A new API route
1. In `setupWeb()` add a `server.on("/api/name", HTTP_POST, ...)`, **above** the `/api` overview route.
2. Start with `if (denyCross(r)) return;` and (if it changes something) `if (denyLocked(r)) return;`.
3. Check all input (length, hex, characters) before you store anything.
4. Does it touch the mesh or flash? Put it in a `pending_*` variable and handle it in `loop()`. Report "429 even wachten" (wait a moment) if a job is still open.
5. Building an answer from shared tables? Do it under `mtx`, keep it short and start big answers with `if (denyHeap(r)) return;`.
6. Never put a route under an existing route's name: ESPAsyncWebServer lets `/api/x` also match `/api/x/...`. Use flat names such as `/api/pushtest` and `/api/rptpw`.

### A new setting
Add a field to `WebPrefs`, raise `PREFS_MAGIC` (old files then fall back on the default), fill `setDefaults`, include it in `/api/settings` and in the page (form in the settings and reading from `/api/state`).

### Something new on the page
Find the subject in the table above and follow the existing patterns: build with `mk()`, keep counters in `localStorage` behind a `try/catch`, and let a list only redraw when nobody is touching it. Always test narrow (phone) and wide (laptop), light and dark.

### Releasing a new version
See [TECHNISCH.en.md](TECHNISCH.en.md#building). The version number is in `FIRMWARE_VER_TEXT` (and is set for a release by the publishing script). Building again on GitHub is the only real check of the C++; the page you can test locally.

## Pitfalls

- **Never** touch the mesh or the contact list from a web route. Only through `pending_*`.
- **Never** block in `loop()` (no long `delay`, no waiting for the network), because then the radio misses packets.
- The page is in one raw string: the sequence `)rawliteral"` must not appear anywhere in the page, otherwise the string ends too early.
- Message text is **bytes**, not characters; everything with a limit must count bytes and never cut in the middle of a UTF-8 character (see the example text in `/api/convs`).
- The route `/api` must be the **last** one.
- Raising `PREFS_MAGIC` erases everyone's stored settings. Only do that for a reason.
- The mesh library in `src/` comes from MeshCore. Only change it if you really must, and write it down, so that a next MeshCore version remains comparable.
