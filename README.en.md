# MC7580

**[Nederlands](README.md)** · **English**

Chat over a LoRa mesh, from your browser. MC7580 is firmware for the **Heltec V3** that turns the little device into a small chat server: you connect it to your own wifi, open a web page on your phone or computer and join **MeshCore** groups, or send a **private message** to someone else on the mesh. No app, account or internet is needed.

> **About this project.** MC7580 is a personal project, made for myself on a **Heltec V3**: something I wanted to have. I share the code because others may enjoy it too, or can use it as an idea or a starting point for something better. It is not a product, and there is no warranty or support.
>
> **Only the Heltec V3 is tested.** Because people asked for it, a build for the **Heltec V4** (with OLED) is included as well. It is made with the pins and radio control from MeshCore, but **not tested on a real V4 yet**. Use it at your own risk, and feel free to report what works and what does not.

<p align="center">
<img src="docs/groep.png" width="23%" alt="A group chat">
<img src="docs/groepenlijst.png" width="23%" alt="The list of groups">
<img src="docs/berichten.png" width="23%" alt="The list of private chats">
<img src="docs/privebericht.png" width="23%" alt="A private message">
</p>

<sub>The example screens are anonymous: the names and messages are made up.</sub>

> **Note:** the web interface speaks English, German and Dutch. It follows the language of your browser, and you can choose one yourself in the settings under *Display*. The logs and the answers of the node itself are in Dutch.
>
> Names in *italics* are the labels as they appear on screen, with an English translation in brackets where it helps.

## What you need
- A **Heltec V3** with antenna (tested), or a **Heltec V4 with OLED** (not tested, see above)
- A wifi network at home
- A phone or computer with a browser

## Flashing
The first time, you install MC7580 with the MeshCore web flasher. There is nothing to install on your computer.

1. From [Releases](../../releases) download the file for your board: `mc7580-v3-merged.bin` or `mc7580-v4-merged.bin`.
2. Attach the antenna and connect your Heltec to your computer with a USB data cable.
3. Open <https://meshcore.io/flasher> in **Chrome** or **Edge**.
4. Click **Custom Firmware** at the top (on a narrow screen only the icon of a page with a question mark). Your files open right away: choose the `merged.bin` file you just downloaded.
5. The flasher tells you that it is a *merged* file and turns on **Erase Flash** by itself. That is right, leave it on and continue.
6. Click **Flash** and choose the USB port of your Heltec.
7. Done? Continue with *Connect to wifi* below.

**Note:** this erases the whole board, including your key and settings. Is MeshCore or MC7580 already on it and do you want to keep your key? Then save it first.

Board not found? Hold **PRG**, press **RST** briefly, release **PRG** and try again. After this you update without a cable, with the file that has `upgrade` in its name ([explanation](TECHNISCH.en.md#flashing-and-updating)).

## Quick start
1. **Flash the firmware**, see [Flashing](#flashing) above. Always use the file that belongs to your board: the files for the Heltec V3 and V4 (not tested) are not interchangeable.
2. **Connect to wifi.** On your phone choose the network `MC7580-Setup`, open <http://192.168.4.1> and pick your own wifi.
   If your wifi drops later (router or power off) and login with a password is on, the node starts an open emergency network `MC7580` after about a minute, reachable at <http://192.168.4.1>. Every 2 minutes it looks for your wifi (never while a phone is on the emergency network) and switches back as soon as it sees it. Without a password there is no emergency network: if your wifi gets another name or password while the node is running, unplug the node and plug it in again. It then starts `MC7580-Setup`, so you can enter the new details.
3. **Chat.** Then open <http://mc7580.local> in your browser. Choose a name in the settings and you can join in. Two nodes on one network? Give each its own host name (Settings → Wifi, with Expert on): with `dwst` the address is <http://dwst.local>. Empty means `mc7580`.

Tip: put the page on your home screen (Share → Add to Home Screen) and it opens like an app. On Android? See [As an app on your home screen](PROBLEMS.en.md#as-an-app-on-your-home-screen).

**Something not working**, such as the wifi? Look in [PROBLEMS.en.md](PROBLEMS.en.md). It tells you what to do for each problem, and what every line in the log means.

## What you can do with it

### Groups (*Groepen*)
- Join hashtag groups (like `#hiking`) and `public`. Create a group with **+ Nieuwe groep** (new group).
- A **private group** with its own key can only be read by people who have the key.
- The **region** (for example `nl-ut`) decides how far your message travels into the mesh. **Every group has its own region**: `#gelderland` can be `nl-ge`, `public` `nl` and `#markthuis` `nl-ut`. Choose it with the region button at the top of the group. That menu holds **one list of regions of your own, the same for every group**: you add one yourself (*Voeg toe*), tap a region to choose it for this group and remove it from the list with the cross. The region of every group is **kept**, also after the node restarts. At the bottom is the **default region**: private messages, adverts and groups without their own region use it (also shown under Settings → Messages).
- On your phone the app starts with the list of groups, so you first see what you missed.
- You see how many new messages each group has. A purple **@** next to the counter means someone mentioned you. A **NIEUW** (new) line shows where you left off. When you read back, the top shows which day the messages are from, and the arrow down shows how many have come in since.
- Swipe a message to the left to reply. Tap a message for its details: region, hops and, under **Gehoord via** (heard via), the repeaters it came through (ten at most; tap one of the first four for the path, up to 20 hops). Of older messages only the first copy is kept; the screen says so.

### Messages (*Berichten*)
- Send a **private message** to one person with **+ Nieuw bericht** (new message). Only the two of you can read it.
- This works as soon as you have both received each other's **advert** (name and key). MC7580 sends your advert along automatically when you start a conversation. You can also send it yourself: open the list of your conversations (the *Berichten* tab) and tap *Mijn advert versturen* (send my advert) at the bottom. If an advert does not arrive, you can also enter the other person's name and key yourself under *Nieuw bericht*, or paste the other person's `meshcore://` link there (name and key are filled in for you). You copy your own link with *Mijn contactlink kopiëren* (copy my contact link), under *Adverts* in the same list.
- Two ticks ✓✓ mean the message has arrived. If it fails, the node tries a few more times. If the attempts over a known route fail, the node erases that route and sends the message as a flood. On a failed message the repeat button (↻) does that straight away and then tries three more floods, with a longer pause each time.
- Tap the name at the top of a conversation for the **contact card**: give someone a name of your own, copy the key or look at the route.
- If an advert does not arrive (for example because repeaters filter it or it only travels a few hops), choose *Naam en sleutel invoeren* (enter name and key) under **+ Nieuw bericht** and fill in the other person's name and public key yourself.
- At the bottom of the message list you find the **adverts** your node has heard.
- If a sender included a **location** in their advert, a small **globe** appears behind their name in the chat. Tap it to open the location on the map (OpenStreetMap). Without a known location there is no globe.

### Managing repeaters (optional)
Under Settings (*Instellingen*), in the **Expert** group, turn on **Repeaterbeheer** (repeater management). This also works with Expert off. A *Repeaters* tab then appears at the top of the settings.
- You see the repeaters you added yourself and the repeaters your node hears nearby (all, direct, or nearby: 1 to 4 hops). You can also search.
- Tap a repeater for its **status** (voltage, uptime, airtime, noise floor, counters, alerts), its **version**, the **neighbours** it hears and a **ping**. This works for every repeater.
- With the **admin password** you can also **configure** the repeater: name and location, radio, behaviour, adverts, contact details, passwords and regions. Every card shows whether a change succeeded. If you know the MeshCore commands, you can also use the **CLI** (terminal).
- Every command to a repeater takes a few seconds, because each request and each answer travels over LoRa.
- **No answer?** The node waits as long as the MeshCore One app (a login or status up to 40 seconds) and sends the request again by itself within that time. If a request over a known path stays unanswered, one more try over flood follows after a short random pause (1 to 3 seconds). If the repeater then stays silent, you are logged out and the page tells you so. A saved password always stays (only the *Bewaard wachtwoord wissen* button removes it) and is used again by itself on the next request. Tap *Beheerder* to see whether your node is really logged in (red *uitgelogd* after the node restarted), whether a password is saved, to change the password or to log out. A wrong password gives no separate message: the repeater simply does not answer.
- **Notices in the status** are set by the repeater itself and stay until it restarts. They say that something happened at least once since the last restart, not that it is still going on:
  - *Geheugen vol* (memory full): the repeater briefly had no room left for a packet.
  - *Zond in drukte* (sent in busy air): it had to transmit while the channel was busy and waited too long.
  - *Radio even doof* (radio briefly deaf): the radio was not in receive mode for more than 8 seconds, for example after a long transmission or a lot of traffic. If the *Ontvangen* (received) count keeps rising afterwards it was a short hiccup. If it stands still while the mesh is busy, restart the repeater.
  - *Interne melding* (internal notice): another internal error flag of the repeater.
- The admin password is stored on the node, so you only enter it once. Your phone never sees it. The node logs in again by itself, also after a repeater restart and on another phone. You can erase it under the repeater with *Bewaard wachtwoord wissen* (erase saved password). Anyone who can open the page can then manage the repeater, so also turn on the *Inlogwachtwoord* (login password) under Settings → Beveiliging (security).

### Good to know
- Your phone keeps the latest messages, even if you switch the node off.
- In the settings you find your name, the radio, wifi and a backup of your key. The list of adverts you have heard (*Adverts bekijken*) is under your conversations.
- On the Heltec's small screen you see the wifi network and the address for the first 30 seconds. Choose another time, or always on, under Settings → Display → *Screen of the node*. The PRG button turns it on again.
- **Busy bar:** below the status line at the top there is a thin bar that shows how busy the air is. The node adds up the airtime of all packets it heard in the last minute, from all groups. The colour goes from green (under 5%) through yellow (5 to 10%) and orange (10 to 15%) to red (over 15%). It is an estimate of what your node receives, not a measurement of the whole network. On a computer you see the percentage when you hover over the bar.
- **Language:** the page is available in Dutch, English and German (Settings → Display → *Language*). On *Automatic* it follows the language of your phone. The choice applies per phone or computer. The log and some messages from the node itself stay in Dutch.
- **Enter key:** on a phone Enter starts a new line, on a computer it sends your message. You choose this yourself under Settings → Messages → *Enter sends*.
- **Clock:** the node gets the time from the internet (NTP), or from your router if the internet does not answer. If neither works, you see a red cross ✗ at the top instead of the green tick. The page then sets the node's clock to your phone's time. If the cross stays, [look here](PROBLEMS.en.md#the-clock-a-red-cross).
- **Notifications:** go to Settings → *Meldingen*.
  - **Browser notifications** (*Browsermeldingen*): turn the switch on and you hear a tone and see the number of new messages in the tab title. Music from other apps keeps playing; with your phone on silent you do not hear the tone. This only works while the page is open. On an iPhone or iPad, iOS pauses the page as soon as you switch to another app or lock the screen.
  - **Push to your phone (optional):** if you also want a notification when the page is closed, you can use the free app **ntfy**, made by a third party. Install the app, enter a server (for example ntfy.sh) and a topic under *Push naar je telefoon*, and the node sends the notification there. Without those details the node does nothing with the internet.
    - **Per group or conversation:** for a group you only get a push when someone mentions you with @name (switch *Push bij @naam* in the group's expanded menu, on by default). A private conversation sends a push for every message unless you turn it off there (on by default once push is on).
    - **Privacy:** the notification never contains the text or the sender, only "Je bent genoemd in #group" (you were mentioned) or "Nieuw privébericht" (new private message). The connection is encrypted, but the server's certificate is not checked.
- **Tidy settings:** the groups in Settings (Radio, Berichten, Meldingen, Weergave, Wifi, Beveiliging and Expert) are closed. Tap a group to open it; only one group is open at a time.
- **Save and restart:** what you change in the settings (switches and fields) only applies when you tap *Opslaan en herstarten* (save and restart). Leave the menu without saving and everything jumps back. Only rows marked *Werkt direct* (works directly: notifications in this browser, Expert, repeater management and the three security switches) apply directly. Dark mode changes on screen at once and is kept when you save.
- **Login password** (*Inlogwachtwoord*): if you want to be the only one who can use your node, turn on the *Inlogwachtwoord* switch under Settings → Beveiliging and type the password twice. After that, log in to the node again with the password you just created. Your phone remembers it, so you only do this once. With the lock at the top left (in the list of groups) you lock the page again, so you have to log in again. Lost the password? Unplug the node and plug it in again: for the first five minutes the login screen shows the button *Wachtwoord resetten* (reset password).
- **Expert** (Settings → Expert): turn on the *Expert instellingen* switch and the normal settings are extended with:
  - Radio: transmit power and channel check (CAD)
  - Berichten: path hash size
  - Beveiliging: cross-site protection and locking the settings
  - Tools (*Gereedschap*, below the groups): CLI, RX log, Log, Stats and the firmware update

## Please note: use at your own risk
This is a hobby project, provided as is (see `license.txt`: without any warranty).
- It is independent and not an official part of MeshCore.
- By default there is **no login**: anyone on your wifi can read and write. Do not use the node on a wifi network you do not trust. You can lock it (see [TECHNISCH.en.md](TECHNISCH.en.md#access-and-locking)).
- Messages in groups are not private: anyone who knows the group reads along. Do not send sensitive information.
- You are responsible for the radio settings (frequency, transmit power and airtime) within the rules of your country.
- A failed update can make the node unusable for a while. First make a backup of your key (Settings → tap your name → *Private sleutel*, private key).

## Privacy in short
- The page loads **nothing from the internet**. Messages travel only over LoRa.
- The only internet use is the clock (NTP), so that messages get the right time.
- Your messages are stored on your own phone. The node only keeps them in working memory, and after a restart they are gone.
- The node does not send a location. An advert contains only your name and your public key.
- If you turn on **push (ntfy)** this changes: the node then connects to the ntfy server you enter. That service belongs to a third party and sees your IP address, your topic and when a notification comes. The notification itself never contains the message text or the sender, only "Je bent genoemd in #group" or "Nieuw privébericht". Choose a topic nobody can guess, because anyone who knows the topic can read along. Turn push off and the node again does nothing with the internet except the clock.
- If you choose to, the node keeps a repeater password in its flash memory. You can erase it at any time.

All details are in [TECHNISCH.en.md](TECHNISCH.en.md#privacy).

## More information
If something does not work, [PROBLEMS.en.md](PROBLEMS.en.md) tells you how to solve it yourself. You also get there with the arrow behind the version number, at the bottom of the settings: it lists all documents.

[TECHNISCH.en.md](TECHNISCH.en.md) has everything for those who want to go deeper: flashing and updating, building, locking, the console, diagnostic pages, privacy in detail and how private messages work.

Want to read or change the code? [CODE.en.md](CODE.en.md) explains what each part does and why it is built that way.

## Thanks and licences
**Testers and contributors:**
- **KH**: testing and proofreading the English text
- **MSJL**: the remark about the Dutch NTP server
- **F242**: testing the clock behind a FRITZ!Box, which made the NTP function more robust
- **[HarmvandenBrink](https://github.com/HarmvandenBrink/MC7580)**: getting the Heltec V4 to work in his own fork, the fix for the small screen of the V4 and the idea to choose how long the screen stays on
- **Z80**: testing the repeater management, which led to it being worked out further and running more smoothly
- **Ton**: helping with the solution for difficult Wi-Fi networks and testing it
- **Claude** (Anthropic): the many hours together and the great discussions while building

MC7580 is built on [MeshCore](https://github.com/meshcore-dev/MeshCore) (MIT, Scott Powell / rippleradios.com) and uses, among others, RadioLib, ESPAsyncWebServer, the Adafruit SSD1306/GFX libraries, Crypto, RTClib and Orson Peters' ed25519 (see `lib/ed25519/license.txt`), each under its own licence. All code in the web page is written from scratch. The design is inspired by well-known chat apps, but no code, font or imagery from other apps has been used, and MC7580 is not affiliated with them.
