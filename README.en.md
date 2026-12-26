# MC7580

**[Nederlands](README.md)** · **English**

Chat over a LoRa mesh, from your browser. MC7580 is firmware for the **Heltec V3** that turns the little device into a small chat server: you connect it to your own wifi, open a web page on your phone or computer and join **MeshCore** groups, or send a **private message** to someone else on the mesh. No app, account or internet is needed.

<p align="center">
<img src="docs/groep.png" width="23%" alt="A group chat">
<img src="docs/groepenlijst.png" width="23%" alt="The list of groups">
<img src="docs/berichten.png" width="23%" alt="The list of private chats">
<img src="docs/privebericht.png" width="23%" alt="A private message">
</p>

<sub>The example screens are anonymous: the names and messages are made up.</sub>

> **Note:** this documentation is in English, but the web interface itself is still in Dutch. An English interface is something we may add later, if it can be done without making things slower or less reliable. No promises or dates.
>
> The web interface is in Dutch. Names in *italics* are the labels as you see them on screen, with an English translation in brackets where it helps.

## What you need
- A **Heltec V3** with antenna (only this device is supported)
- A wifi network at home
- A phone or computer with a browser

## Quick start
1. **Flash the firmware.** Download `mc7580-merged.bin` from [Releases](../../releases) and put it on your Heltec V3 (step by step in [TECHNISCH.en.md](TECHNISCH.en.md#flashing-and-updating)).
2. **Connect to wifi.** On your phone choose the network `MC7580-Setup`, open <http://192.168.4.1> and pick your own wifi.
   If your wifi drops later (router or power off) and login with a password is on, the node starts an open emergency network `MC7580` after about a minute, reachable at <http://192.168.4.1>. Every 2 minutes it looks for your wifi (never while a phone is on the emergency network) and switches back as soon as it sees it. Without a password there is no emergency network.
3. **Chat.** Then open <http://mc7580.local> in your browser. Choose a name in the settings and you can join in.

Tip: put the page on your home screen (Share → Add to Home Screen) and it opens like an app.

## What you can do with it

### Groups (*Groepen*)
- Join hashtag groups (like `#hiking`) and `public`. Create a group with **+ Nieuwe groep** (new group).
- A **private group** with its own key can only be read by people who have the key.
- The **region** (for example `nl-ut`) decides how far your message travels into the mesh.
- You see how many new messages each group has. A **NIEUW** (new) line shows where you left off.
- Swipe a message to the left to reply. On every message you can see via how many repeaters it arrived.

### Messages (*Berichten*)
- Send a **private message** to one person with **+ Nieuw bericht** (new message). Only the two of you can read it.
- This works as soon as you have both received each other's **advert** (name and key). MC7580 sends your advert along automatically when you start a conversation. You can also send it yourself: open the list of your conversations (the *Berichten* tab) and tap *Mijn advert versturen* (send my advert) at the bottom. If an advert does not arrive, you can also enter the other person's name and key yourself under *Nieuw bericht*.
- Two ticks ✓✓ mean the message has arrived. If it fails, the node tries a few more times.
- Tap the name at the top of a conversation for the **contact card**: give someone a name of your own, copy the key or look at the route.
- Does an advert not arrive (for example because repeaters filter it or it only travels a few hops)? Choose *Naam en sleutel invoeren* (enter name and key) under **+ Nieuw bericht** and fill in the other person's name and public key yourself.
- At the bottom of the message list you find the **adverts** your node has heard.
- If a sender included a **location** in their advert, a small **globe** appears behind their name in the chat. Tap it to open the location on the map (OpenStreetMap). Without a known location there is no globe.

### Managing repeaters (optional)
Under Settings (*Instellingen*), in the **Expert** group, turn on **Repeaterbeheer** (repeater management). This also works with Expert off. A *Repeaters* tab then appears at the top of the settings.
- You see the repeaters you added yourself and the repeaters your node hears nearby (up to 3 hops). Search and filter are available.
- Tap a repeater for its **status** (voltage, uptime, airtime, noise floor, counters, alerts), its **version**, the **neighbours** it hears and a **ping**. This works for every repeater.
- With the **admin password** you can also **configure** the repeater: name and location, radio, behaviour, adverts, contact details, passwords and regions. Every card shows whether a change succeeded. If you know the MeshCore commands, you can also use the **CLI** (terminal).
- Every command to a repeater takes a few seconds, because each request and each answer travels over LoRa.
- The admin password is stored on the node, so you only enter it once. Your phone never sees it. The node logs in again by itself, also after a repeater restart and on another phone. You can erase it under the repeater with *Bewaard wachtwoord wissen* (erase saved password). Anyone who can open the page can then manage the repeater, so also turn on the *Inlogwachtwoord* (login password) under Settings → Beveiliging (security).

### Good to know
- Your phone keeps the latest messages, even if you switch the node off.
- In the settings you find your name, the radio, wifi and a backup of your key. The list of adverts you have heard (*Adverts bekijken*) is under your conversations.
- On the Heltec's small screen you see the wifi network and the address for the first 30 seconds.
- **Notifications:** go to Settings → *Meldingen*.
  - **Browser notifications** (*Browsermeldingen*): turn the switch on and you hear a tone and see the number of new messages in the tab title. This only works while the page is open. On an iPhone or iPad, iOS pauses the page as soon as you switch to another app or lock the screen.
  - **Push to your phone (optional):** if you also want a notification when the page is closed, you can use the free app **ntfy**, made by a third party. Install the app, enter a server (for example ntfy.sh) and a topic under *Push naar je telefoon*, and the node sends the notification there. Without those details the node does nothing with the internet.
    - **Per group or conversation:** for a group you only get a push when someone mentions you with @name (switch *Push bij @naam* in the group's expanded menu, on by default). A private conversation sends a push for every message if you turn it on there (off by default).
    - **Privacy:** the notification never contains the text or the sender, only "Je bent genoemd in #group" (you were mentioned) or "Nieuw privébericht" (new private message). The connection is encrypted, but the server's certificate is not checked.
- **Tidy settings:** the groups in Settings (Radio, Berichten, Meldingen, Weergave, Wifi, Beveiliging and Expert) are closed. Tap a group to open it; only one group is open at a time.
- **Login password** (*Inlogwachtwoord*): if you want only you to be able to use your node, turn on the *Inlogwachtwoord* switch under Settings → Beveiliging and type the password twice. After that you log in to the node again with the password you just made. Your phone remembers it, so you only do this once. With the lock at the top left (in the list of groups) you lock the page again; you then have to log in again. Lost the password? Unplug the node and plug it in again: for the first five minutes the login screen shows the button *Wachtwoord resetten* (reset password).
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
- A failed update can make the node unusable for a while. First make a backup of your key (Settings → key backup).

## Privacy in short
- The page loads **nothing from the internet**. Messages travel only over LoRa.
- The only internet use is the clock (NTP), so that messages get the right time.
- Your messages are stored on your own phone. The node only keeps them in working memory, and after a restart they are gone.
- The node does not send a location. An advert contains only your name and your public key.
- If you turn on **push (ntfy)** this changes: the node then connects to the ntfy server you enter. That service belongs to a third party and sees your IP address, your topic and when a notification comes. The notification itself never contains the message text or the sender, only "Je bent genoemd in #group" or "Nieuw privébericht". Choose a topic nobody can guess, because anyone who knows the topic can read along. Turn push off and the node again does nothing with the internet except the clock.
- A repeater password is, if you choose so, kept in your node's memory. You can erase it at any time.

All details are in [TECHNISCH.en.md](TECHNISCH.en.md#privacy).

## More information
[TECHNISCH.en.md](TECHNISCH.en.md) has everything for those who want to go deeper: flashing and updating, building, locking, the console, diagnostic pages, privacy in detail and how private messages work.

Want to read or change the code? [CODE.en.md](CODE.en.md) explains what each part does and why it is built that way.

## Thanks and licences
MC7580 is built on [MeshCore](https://github.com/meshcore-dev/MeshCore) (MIT, Scott Powell / rippleradios.com) and uses, among others, RadioLib, ESPAsyncWebServer, the Adafruit SSD1306/GFX libraries, Crypto, RTClib and Orson Peters' ed25519 (see `lib/ed25519/license.txt`), each under its own licence. All code in the web page is written from scratch. The design is inspired by well-known chat apps, but no code, font or imagery from other apps has been used, and MC7580 is not affiliated with them.
