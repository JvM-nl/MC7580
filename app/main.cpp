// MC7580: a MeshCore companion with its own web page. Everything runs on the board: LoRa mesh, wifi and the page
// (group chats, private messages, managing repeaters). It never repeats traffic of others. What does what: see CODE.md.

#include <Arduino.h>
#include <Mesh.h>
#include <SPIFFS.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ESPmDNS.h>
#include <time.h>
#include <esp_sntp.h>
#include <esp_task_wdt.h>
#include <esp_timer.h>
#include <strings.h>
#include <esp_freertos_hooks.h>
#include <esp_system.h>
#include <ESPAsyncWebServer.h>
#include <AsyncElegantOTA.h>

#include <helpers/ArduinoHelpers.h>
#include <helpers/StaticPoolPacketManager.h>
#include <helpers/SimpleMeshTables.h>
#include <helpers/IdentityStore.h>
#include <helpers/TransportKeyStore.h>
#include <target.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#define SSD1306_NO_SPLASH
#include <Adafruit_SSD1306.h>
#include <helpers/BaseChatMesh.h>

#include "web_page_gz.h"      // made at build time from web_page.h (gzip), see scripts/gzip-page.py
#include "icon.h"
#include "update_page_gz.h"   // idem, from update_page.h

/* ---- saving a file so that a power cut can never leave half of it ----
   The new text goes to "<name>~" first. Only when that is complete it becomes "<name>!", then the old file goes and "!" takes its place.
   At start-up fileRestore() finishes what was interrupted: a "!" file is complete and wins, a "~" file may be half and is thrown away.
   A file that would stay the same is not written at all (that spares the flash). */
static bool fileSame(const char* path, const uint8_t* d, size_t n) {
  File f = SPIFFS.open(path, "r");
  if (!f) return false;
  bool same = f.size() == n;
  uint8_t b[64];
  for (size_t at = 0; same && at < n; ) {
    size_t k = n - at < sizeof(b) ? n - at : sizeof(b);
    if ((size_t)f.read(b, k) != k || memcmp(b, d + at, k) != 0) same = false;
    at += k;
  }
  f.close();
  return same;
}
static bool fileSave(const char* path, const void* data, size_t n) {
  const uint8_t* d = (const uint8_t*)data;
  if (SPIFFS.exists(path) && fileSame(path, d, n)) return true;
  char half[32], full[32];
  snprintf(half, sizeof(half), "%s~", path);
  snprintf(full, sizeof(full), "%s!", path);
  File f = SPIFFS.open(half, "w");
  if (!f) return false;
  size_t w = n ? f.write(d, n) : 0;
  f.close();
  if (w != n) { SPIFFS.remove(half); return false; }   // no room: the old file stays as it was
  if (SPIFFS.exists(full)) SPIFFS.remove(full);
  if (!SPIFFS.rename(half, full)) { SPIFFS.remove(half); return false; }
  if (SPIFFS.exists(path)) SPIFFS.remove(path);
  return SPIFFS.rename(full, path);
}
static bool fileSave(const char* path, const String& t) { return fileSave(path, t.c_str(), t.length()); }
static void fileRestore() {
  String todo[8];   // first look, then change: the list must not shift while we walk through it
  int n = 0;
  File root = SPIFFS.open("/");
  if (!root) return;
  for (File f = root.openNextFile(); f; f = root.openNextFile()) {
    String p = f.path();
    if (n < 8 && (p.endsWith("~") || p.endsWith("!"))) todo[n++] = p;
  }
  root.close();
  for (int i = 0; i < n; i++) {
    if (todo[i].endsWith("~")) { SPIFFS.remove(todo[i]); continue; }
    String p = todo[i].substring(0, todo[i].length() - 1);
    if (SPIFFS.exists(p)) SPIFFS.remove(p);
    SPIFFS.rename(todo[i], p);
  }
}

/* ---- radio extras set from the console: TX power and channel activity detection (CAD, listen before talk) ---- */
#define RADIOX_FILE "/radiox"
static volatile bool cad_on = false;                 // read by the mesh (getCADEnabled)
static int8_t tx_dbm = LORA_TX_POWER;
static volatile bool cross_read = false;             // console: set crosssite on = reading messages also needs the cross-site check (see denyRead)
static volatile int pending_tx = -100;               // applied by loop(), the radio is only touched from there
static bool rx_boost = true;                         // SX126x boosted receive gain (MeshCore: radio.rxgain), on by default like the build setting
static volatile int pending_boost = -1;              // applied by loop(): -1 nothing, 0 off, 1 on
#ifdef HELTEC_LORA_V4
static bool fem_rx = false;                          // V4.3: receive amplifier of the board (MeshCore: radio.fem.rxgain), off by default like MeshCore
static volatile int pending_fem = -1;                // applied by loop(): -1 nothing, 0 off, 1 on
#endif
static void loadRadioX() {
  File f = SPIFFS.open(RADIOX_FILE, "r");
  if (!f) return;
  int8_t t = 0; uint8_t c = 0;
  if (f.read((uint8_t*)&t, 1) == 1 && f.read(&c, 1) == 1) {
    if (t >= -9 && t <= 22) tx_dbm = t;
    cad_on = c ? true : false;
    uint8_t g = 0;
    if (f.read(&g, 1) == 1) cross_read = g ? true : false;   // older files have no third byte: off
    uint8_t h = 0;
    if (f.read(&h, 1) == 1) {                                // fourth byte: receive amplifier of the V4 (other boards write 0); older files have none: off
#ifdef HELTEC_LORA_V4
      fem_rx = h ? true : false;
#endif
      uint8_t r = 1;
      if (f.read(&r, 1) == 1) rx_boost = r ? true : false;   // fifth byte: boosted gain; missing: on
    }
  }
  f.close();
}
static void saveRadioX() {
  uint8_t b[5] = {(uint8_t)tx_dbm, (uint8_t)(cad_on ? 1 : 0), (uint8_t)(cross_read ? 1 : 0), 0, (uint8_t)(rx_boost ? 1 : 0)};
#ifdef HELTEC_LORA_V4
  b[3] = fem_rx ? 1 : 0;
#endif
  fileSave(RADIOX_FILE, b, sizeof(b));
}

/* ---- log: everything printed goes to the serial port AND into a ring buffer that the web console reads ---- */
// seconds since the start. millis() starts again at 0 after 49.7 days, this one does not
static uint32_t upSecs() { return (uint32_t)(esp_timer_get_time() / 1000000LL); }

#define LOG_SIZE 6144
static char log_buf[LOG_SIZE];
static volatile uint32_t log_total = 0;            // bytes written since boot; the buffer holds the last LOG_SIZE of them
static portMUX_TYPE log_mux = portMUX_INITIALIZER_UNLOCKED;
class LogPrint : public Print {
 public:
  using Print::write;
  size_t write(uint8_t c) override { return write(&c, 1); }
  size_t write(const uint8_t* b, size_t n) override {   // every line starts with the seconds since the start: [75s]
    char pre[16];
    int pn = snprintf(pre, sizeof(pre), "[%us] ", (unsigned)upSecs());
    size_t from = 0;
    for (size_t i = 0; i < n; i++) {
      if (bol_ser && b[i] != '\n' && b[i] != '\r') {
        if (i > from) Serial.write(b + from, i - from);
        Serial.write((const uint8_t*)pre, pn);
        from = i;
      }
      bol_ser = b[i] == '\n' || (bol_ser && b[i] == '\r');
    }
    if (n > from) Serial.write(b + from, n - from);
    portENTER_CRITICAL(&log_mux);
    for (size_t i = 0; i < n; i++) {
      if (bol_buf && b[i] != '\n' && b[i] != '\r')
        for (int k = 0; k < pn; k++) log_buf[(log_total++) % LOG_SIZE] = pre[k];
      bol_buf = b[i] == '\n' || (bol_buf && b[i] == '\r');
      log_buf[(log_total++) % LOG_SIZE] = (char)b[i];
    }
    portEXIT_CRITICAL(&log_mux);
    return n;
  }
 private:
  bool bol_ser = true, bol_buf = true;   // at the beginning of a line
};
static LogPrint DLOG;

static volatile int chip_t10 = 0;         // chip temperature in tenths of a degree C, sampled every 10 s in loop() (0 = not read yet)
static volatile int bat_mv = 0;           // battery voltage in mV, sampled every 10 s in loop() (0 = not read yet)
static float cpu_avg[3] = {0, 0, 0};      // percent busy: 1, 5, 15 minutes (used by /api/state)
static float cpu_core[2] = {0, 0};        // percent busy per core, 1 minute average (console: cpu)

/* ------------------------------ CONFIGURATION ------------------------------ */

#define FIRMWARE_VER_TEXT "MC7580 v4.4.1"
#ifndef GIT_COMMIT
  #define GIT_COMMIT "onbekend"      // set by scripts/progname.py
#endif
#ifndef BUILD_EPOCH
  #define BUILD_EPOCH 0
#endif

#ifndef LORA_FREQ
  #define LORA_FREQ 869.618
#endif
#ifndef LORA_BW
  #define LORA_BW 62.5
#endif
#ifndef LORA_SF
  #define LORA_SF 7
#endif
#ifndef LORA_CR
  #define LORA_CR 5
#endif
#ifndef LORA_TX_POWER
  #define LORA_TX_POWER 20
#endif
#ifndef DEFAULT_CHANNEL
  #define DEFAULT_CHANNEL "public"
#endif
#ifndef DEFAULT_SCOPE
  #define DEFAULT_SCOPE "nl"
#endif

#define MAX_MSGS        200     // ring buffer in RAM
#define PATH_HASH_BYTES 2       // 2-byte path hashes (max 32 hops)
#define AP_SSID         "MC7580-Setup"
#define FB_SSID         "MC7580"        // emergency network when the saved wifi is gone (only with a login password)
#define PREFS_FILE      "/webchat_prefs"
#define PREFS_MAGIC     0x57434832   // bump = stored settings reset to defaults

/* ------------------------------ PREFS ------------------------------ */

struct WebPrefs {
  uint32_t magic;
  char ssid[33];
  char pass[65];
  char name[32];
  char channel[32];   // always starts with '#'
  char scope[32];     // without '#', empty = no scope
  float freq, bw;
  uint8_t sf, cr;
};

static WebPrefs prefs;

// the name of this node on the network (http://<host>.local). Own file, so the settings above stay as they are.
// Empty setting = mc7580.
#define HOST_FILE "/hostname"
static char host_name[32] = "mc7580";
static char pending_host[32];
static volatile bool pending_host_set = false;
static void hostNorm(const char* in, char* out, size_t n) {   // a-z, 0-9 and '-' (not at the start or the end)
  size_t o = 0;
  bool dash = false;
  for (; *in && o < n - 2; in++) {
    char c = tolower((unsigned char)*in);
    if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
      if (dash && o) out[o++] = '-';
      dash = false;
      out[o++] = c;
    } else dash = true;
  }
  while (o && out[o - 1] == '-') o--;
  out[o] = 0;
}
static void hostLoad() {
  File f = SPIFFS.open(HOST_FILE, "r");
  if (!f) return;
  String v = f.readString();
  f.close();
  char t[32];
  hostNorm(v.c_str(), t, sizeof(t));
  if (t[0]) strcpy(host_name, t);
}
static void hostSave(const char* v) {   // "" = back to mc7580
  if (!v[0]) { SPIFFS.remove(HOST_FILE); return; }
  fileSave(HOST_FILE, v, strlen(v));
}

static void setDefaults(WebPrefs& p) {
  memset(&p, 0, sizeof(p));
  p.magic = PREFS_MAGIC;
  strcpy(p.channel, DEFAULT_CHANNEL);
  strcpy(p.scope, DEFAULT_SCOPE);
  p.freq = LORA_FREQ;
  p.bw = LORA_BW;
  p.sf = LORA_SF;
  p.cr = LORA_CR;
}

static void loadPrefs() {
  setDefaults(prefs);
  File f = SPIFFS.open(PREFS_FILE, "r");
  if (f) {
    WebPrefs tmp;
    if (f.read((uint8_t*)&tmp, sizeof(tmp)) == sizeof(tmp) && tmp.magic == PREFS_MAGIC) {
      tmp.ssid[sizeof(tmp.ssid) - 1] = 0;
      tmp.pass[sizeof(tmp.pass) - 1] = 0;
      tmp.name[sizeof(tmp.name) - 1] = 0;
      tmp.channel[sizeof(tmp.channel) - 1] = 0;
      tmp.scope[sizeof(tmp.scope) - 1] = 0;
      prefs = tmp;
    }
    f.close();
  }
}

static void savePrefs(const WebPrefs& p) {
  fileSave(PREFS_FILE, &p, sizeof(p));
}

// lowercase + trim; optionally force a leading '#', or strip it
static void normName(char* dst, size_t dst_size, const String& src, bool want_hash) {
  String s = src;
  s.trim();
  s.toLowerCase();
  s.replace(" ", "-");
  { String t;   // only letters, digits and . _ - (the page does the same); anything else, quotes included, is dropped
    t.reserve(s.length());
    for (unsigned i = 0; i < s.length(); i++) {
      char ch = s[i];
      if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '.' || ch == '_' || ch == '-') t += ch;
    }
    s = t; }
  if (s.length() == 0) { dst[0] = 0; return; }
  if (want_hash && s != "public") s = "#" + s;   // "public" is the well-known default channel
  strncpy(dst, s.c_str(), dst_size - 1);
  dst[dst_size - 1] = 0;
}

/* ------------------------------ MESSAGE STORE ------------------------------ */

// Of a path we keep the last PATH_KEEP bytes: 20 repeaters of 2 bytes (40 of 1 byte, 13 of 3 bytes). The hop count in plen stays the real one.
#define PATH_KEEP 40

struct ChatMsg {
  uint32_t id;       // 0 = free slot
  uint32_t ts;
  uint16_t ch;       // channel tag: first 2 bytes of the channel key
  uint8_t hops;
  uint8_t kind;      // 0 = received, 1 = mine, 2 = system note
  uint8_t state;     // own messages: 0 = queued, 1 = transmitted, 2 = heard back via a repeater
  uint8_t echo;      // own messages: how many repeated copies we heard
  uint8_t retries;   // own messages: how many times auto-repeat sent it again
  uint8_t fail;      // own messages: 1 = auto-repeat gave up, no repeater copy ever heard
  uint8_t plen;      // received messages: raw path_len (hash count + hash size bits)
  int8_t snr;        // received messages: SNR of the last hop, x4
  uint16_t rc;       // transport code of the region (0 = none)
  uint8_t got;       // 1 = a browser has fetched it (and keeps its own copy): the first to go when the pool is full
  uint8_t rg;        // region: 0 = none (no scope), 1 = a scope we do not know, 2.. = rg_tab[rg - 2]
  uint8_t path[PATH_KEEP];   // repeater hashes the message passed through (the last ones, see pathKeep)
  char text[164];
};

static ChatMsg msgs[MAX_MSGS];   // static: no heap fragmentation. One pool shared by all stored channels.
static uint32_t next_id = 1;
static SemaphoreHandle_t mtx;
static uint16_t active_tag = 0;   // tag of the channel we send on

// how many repeaters of a path with this path_len we hold in PATH_KEEP bytes
static int pathHeld(uint8_t plen) {
  int hs = (plen >> 6) + 1, cnt = plen & 63;
  if (hs > 3 || cnt * hs > MAX_PATH_SIZE) return 0;
  return cnt * hs > PATH_KEEP ? PATH_KEEP / hs : cnt;
}
// store the end of the path (the repeaters nearest to us); a longer path loses its first hops
static void pathKeep(uint8_t* to, const mesh::Packet* pkt) {
  int hs = ((uint8_t)pkt->path_len >> 6) + 1, held = pathHeld((uint8_t)pkt->path_len);
  memcpy(to, pkt->path + ((pkt->path_len & 63) - held) * hs, held * hs);
}

// the message with this id, or NULL when it is gone. Call with mtx held.
static ChatMsg* slotOf(uint32_t id) {
  if (!id) return NULL;
  for (int i = 0; i < MAX_MSGS; i++) if (msgs[i].id == id) return &msgs[i];
  return NULL;
}

// How much a stored message is worth when the pool of MAX_MSGS is full: 0 = a normal channel, 1 = a favourite
// (2 = the private conversations). The table is filled by purgeExcept() whenever the channel list changes.
#define CLS_N     16
#define GRP_KEEP  25     // a group keeps this many, also when a browser already has them
static uint16_t cls_tag[CLS_N];
static uint8_t cls_val[CLS_N];
static uint32_t cls_gone[CLS_N];   // time of the newest received message that was dropped because the pool was full (0 = none)
static int cls_n = 0;
static int clsAt(uint16_t tag) {   // place in the table, -1 = not there
  for (int k = 0; k < cls_n; k++) if (cls_tag[k] == tag) return k;
  return -1;
}

// how soon a message may go, highest first. First what a browser already has (but a group keeps GRP_KEEP of those).
// Then the group that is the most above its share gives: a favourite may hold one and a half times as many as a normal
// group (cnt/3 against cnt/2). What a quiet group does not use goes to the busy ones by itself. Private messages go last.
static uint16_t dropRank(const ChatMsg& m, const uint8_t* cnt) {
  int k = clsAt(m.ch);
  if (k < 0) return 65535;
  if (cls_val[k] >= 2) return 0;
  if (m.got && cnt[k] > GRP_KEEP) return 65535;
  return cnt[k] * (cls_val[k] ? 2 : 3);
}

// a slot for a new message: a free one if there is any, otherwise the oldest one with the highest rank. Call with mtx held.
static ChatMsg* allocSlot() {
  uint8_t cnt[CLS_N] = {0};
  for (int i = 0; i < MAX_MSGS; i++) {
    if (msgs[i].id == 0) return &msgs[i];
    int k = clsAt(msgs[i].ch);
    if (k >= 0) cnt[k]++;
  }
  ChatMsg* o = &msgs[0];
  uint16_t top = dropRank(*o, cnt);
  for (int i = 1; i < MAX_MSGS; i++) {
    uint16_t r = dropRank(msgs[i], cnt);
    if (r > top || (r == top && msgs[i].id < o->id)) { top = r; o = &msgs[i]; }
  }
  int k = clsAt(o->ch);
  if (k >= 0 && o->kind == 0 && o->ts > cls_gone[k]) cls_gone[k] = o->ts;
  return o;
}

// names of the regions that messages were received or sent in (the details screen shows them). A message holds an index.
static char rg_tab[8][24];
static uint8_t rg_next = 0;
// index for a region name (2..9). Takes the lock itself. When the table is full the oldest name goes and the
// messages that pointed at it become "unknown region" (1), so a message never shows a wrong name.
static uint8_t rgIndex(const char* name) {
  uint8_t idx = 1;
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < 8; i++)
    if (strcmp(rg_tab[i], name) == 0) { idx = 2 + i; break; }
  if (idx == 1) {
    int i = rg_next;
    rg_next = (rg_next + 1) % 8;
    for (int k = 0; k < MAX_MSGS; k++) if (msgs[k].id && msgs[k].rg == 2 + i) msgs[k].rg = 1;
    strncpy(rg_tab[i], name, 23);
    rg_tab[i][23] = 0;
    idx = 2 + i;
  }
  xSemaphoreGive(mtx);
  return idx;
}

static uint32_t addMsg(uint32_t ts, uint8_t hops, uint8_t kind, const char* text, const mesh::Packet* pkt, uint16_t tag, uint8_t rg = 0, uint16_t rc = 0) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  ChatMsg& m = *allocSlot();
  uint32_t id = next_id++;
  m.id = id;
  m.ts = ts;
  m.ch = tag;
  m.hops = hops;
  m.kind = kind;
  m.state = 0;
  m.echo = 0;
  m.retries = 0;
  m.fail = 0;
  m.got = 0;
  m.plen = 0;
  m.snr = 0;
  m.rg = rg;
  m.rc = rc;
  if (pkt) {
    m.plen = (uint8_t)pkt->path_len;
    m.snr = pkt->_snr;
    pathKeep(m.path, pkt);
  }
  strncpy(m.text, text, sizeof(m.text) - 1);
  m.text[sizeof(m.text) - 1] = 0;
  xSemaphoreGive(mtx);
  return id;
}

// drop the stored messages of channels that are no longer wanted (not active, not on the stored list) and note how much each kept channel is worth
static void purgeExcept(const uint16_t* keep, const uint8_t* cls, int n) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  if (n > CLS_N) n = CLS_N;
  uint32_t gone[CLS_N];
  for (int j = 0; j < n; j++) { int k = clsAt(keep[j]); gone[j] = k < 0 ? 0 : cls_gone[k]; }   // the order can change: the times move along
  cls_n = n;
  for (int j = 0; j < n; j++) { cls_tag[j] = keep[j]; cls_val[j] = cls[j]; cls_gone[j] = gone[j]; }
  for (int i = 0; i < MAX_MSGS; i++) {
    if (!msgs[i].id) continue;
    bool k = false;
    for (int j = 0; j < n; j++) if (msgs[i].ch == keep[j]) k = true;
    if (!k) msgs[i].id = 0;
  }
  xSemaphoreGive(mtx);
}

// update delivery status of one of our own messages
static void markMsg(uint32_t id, uint8_t state, bool is_echo, uint8_t hops) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  ChatMsg* m = slotOf(id);
  if (m && m->kind == 1) {
    if (state > m->state) m->state = state;
    if (is_echo) {
      if (m->echo == 0) m->hops = hops;
      if (m->echo < 99) m->echo++;
    }
  }
  xSemaphoreGive(mtx);
}

static uint8_t msgState(uint32_t id) {
  uint8_t st = 2;   // a message that is gone counts as done
  xSemaphoreTake(mtx, portMAX_DELAY);
  const ChatMsg* m = slotOf(id);
  if (m) st = m->state;
  xSemaphoreGive(mtx);
  return st;
}

// a failed own message is tried again as the same bubble: back to "sent", no failure; gives its time stamp (0 = message not found)
static uint32_t msgReset(uint32_t id, uint8_t* retries = NULL) {
  uint32_t ts = 0;
  xSemaphoreTake(mtx, portMAX_DELAY);
  ChatMsg* m = slotOf(id);
  if (m && m->kind == 1) { ts = m->ts; if (retries) *retries = m->retries; m->state = 1; m->retries = 0; m->fail = 0; }
  xSemaphoreGive(mtx);
  return ts;
}
static void msgRetryInfo(uint32_t id, uint8_t retries, uint8_t fail) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  ChatMsg* m = slotOf(id);
  if (m && m->kind == 1) { m->retries = retries; m->fail = fail; }
  xSemaphoreGive(mtx);
}

/* ---- auto repeat: send our own message again when no repeater copy was heard ---- */
#define RETRY_FILE "/retry"
#define RETRY_MAX  3          // at most 3 extra sends per message
#define RETRY_SECS 5          // wait 5 s after each transmission before sending again
struct RetryPrefs { uint8_t magic; uint8_t on; uint16_t secs; };   // only "on" is used; layout kept for the saved file
static RetryPrefs retry_prefs = {0x52, 0, RETRY_SECS};

static void saveRetryPrefs() {
  fileSave(RETRY_FILE, &retry_prefs, sizeof(retry_prefs));
}

static void loadRetryPrefs() {
  File f = SPIFFS.open(RETRY_FILE, "r");
  if (f) {
    RetryPrefs tmp;
    if (f.read((uint8_t*)&tmp, sizeof(tmp)) == sizeof(tmp) && tmp.magic == 0x52) retry_prefs.on = tmp.on ? 1 : 0;
    f.close();
  }
}

/* ---- path hash size: bytes of each repeater that are written in a flood message (1 = 64 hops, 2 = 32 hops, 3 = 21 hops) ---- */
#define HASH_FILE "/pathhash"
static uint8_t path_hash_bytes = PATH_HASH_BYTES;   // default 2

static void savePathHash() {
  uint8_t b[2] = {0x48, path_hash_bytes};
  fileSave(HASH_FILE, b, sizeof(b));
}

static void loadPathHash() {
  File f = SPIFFS.open(HASH_FILE, "r");
  if (f) {
    uint8_t b[2];
    if (f.read(b, sizeof(b)) == sizeof(b) && b[0] == 0x48 && b[1] >= 1 && b[1] <= 3) path_hash_bytes = b[1];
    f.close();
  }
}

// only the main loop touches these slots (logTx runs inside the_mesh.loop()), so no lock is needed
struct RetrySlot { uint32_t id; uint8_t tries; bool waiting; bool manual; uint32_t last_tx; char text[161]; };   // manual: sent by hand from the page, the slot only waits and then reports a failure
static RetrySlot rslots[8];
static uint8_t rslot_next = 0;

static void retryAdd(uint32_t id, const char* text, uint8_t tries = 0, bool manual = false) {
  RetrySlot& s = rslots[rslot_next];
  rslot_next = (rslot_next + 1) % 8;
  memset(&s, 0, sizeof(s));
  s.id = id;
  s.tries = tries;
  s.manual = manual;
  strncpy(s.text, text, sizeof(s.text) - 1);
}

// a packet of this message really left the radio: start waiting for a repeater copy
static void retryTxDone(uint32_t id) {
  for (int i = 0; i < 8; i++) {
    if (rslots[i].id == id) { rslots[i].waiting = true; rslots[i].last_tx = millis(); }
  }
}

static void retryClearAll() { memset(rslots, 0, sizeof(rslots)); }

// Copies of a message, in the order we heard them: the first 4 with their path, the next 6 only with the repeater we heard them from.
#define CP_PATH 4
#define CP_LAST 6
struct EchoRec { uint8_t plen; int8_t snr; uint8_t path[PATH_KEEP]; };
struct EchoLast { uint8_t plen; int8_t snr; uint8_t h[3]; };
struct Copies { uint8_t n; EchoRec e[CP_PATH]; EchoLast x[CP_LAST]; };

static void copyAdd(Copies& c, const mesh::Packet* pkt) {   // call with mtx held
  uint8_t pl = (uint8_t)pkt->path_len;
  if (c.n < CP_PATH) {
    EchoRec& r = c.e[c.n++];
    r.plen = pl;
    r.snr = pkt->_snr;
    pathKeep(r.path, pkt);
  } else if (c.n < CP_PATH + CP_LAST) {
    EchoLast& r = c.x[c.n++ - CP_PATH];
    r.plen = pl;
    r.snr = pkt->_snr;
    if (pathHeld(pl)) { int hs = (pl >> 6) + 1; memcpy(r.h, pkt->path + ((pl & 63) - 1) * hs, hs); }
  }
}

// copies of our own messages heard back from repeaters (last 5 messages)
#define ECHO_N 5
struct EchoSlot { uint32_t id; Copies c; };
static EchoSlot echoes[ECHO_N];
static uint8_t echo_next = 0;

static void echoInit(uint32_t id) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  EchoSlot& sl = echoes[echo_next];
  echo_next = (echo_next + 1) % ECHO_N;
  memset(&sl, 0, sizeof(sl));
  sl.id = id;
  xSemaphoreGive(mtx);
}

static void echoAdd(uint32_t id, const mesh::Packet* pkt) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < ECHO_N; i++) {
    if (echoes[i].id == id) { copyAdd(echoes[i].c, pkt); break; }
  }
  xSemaphoreGive(mtx);
}

// received messages: every copy of a chat packet we hear (the same message arrives via several repeaters), kept for the details screen.
// Slots are tied to the packet hash; when the message is stored (addMsg) the slot gets its id. 12 slots, in RAM.
// Packets of channels we do not have are never linked: they only recycle unlinked slots, so the copies of the last ~11 shown messages stay.
#define RXC_N 12
struct RxCopySlot { uint8_t hash[MAX_HASH_SIZE]; uint32_t id; uint32_t seq; Copies c; };
static RxCopySlot rxc[RXC_N];
static uint32_t rxc_seq = 0;

static void rxcAdd(const mesh::Packet* pkt) {
  uint8_t pt = pkt->getPayloadType();
  if (pt != PAYLOAD_TYPE_GRP_TXT && pt != PAYLOAD_TYPE_TXT_MSG) return;
  uint8_t h[MAX_HASH_SIZE];
  pkt->calculatePacketHash(h);
  xSemaphoreTake(mtx, portMAX_DELAY);
  RxCopySlot* sl = NULL;
  for (int i = 0; i < RXC_N; i++) {
    if (rxc[i].c.n && memcmp(rxc[i].hash, h, MAX_HASH_SIZE) == 0) { sl = &rxc[i]; break; }
  }
  if (!sl) {   // a free slot, else the oldest unlinked one, else the oldest linked one
    int v = -1;
    for (int i = 0; i < RXC_N; i++) {
      if (!rxc[i].c.n) { v = i; break; }
      bool ul = rxc[i].id == 0;
      if (v < 0) { v = i; continue; }
      bool vl = rxc[v].id == 0;
      if ((ul && !vl) || (ul == vl && rxc[i].seq < rxc[v].seq)) v = i;
    }
    sl = &rxc[v];
    memset(sl, 0, sizeof(*sl));
    sl->seq = ++rxc_seq;
    memcpy(sl->hash, h, MAX_HASH_SIZE);
  }
  copyAdd(sl->c, pkt);
  xSemaphoreGive(mtx);
}

// the message with this id was just stored: tie it to the copies we collected of its packet
static void rxcLink(const mesh::Packet* pkt, uint32_t id) {
  uint8_t h[MAX_HASH_SIZE];
  pkt->calculatePacketHash(h);
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < RXC_N; i++) {
    if (rxc[i].c.n && memcmp(rxc[i].hash, h, MAX_HASH_SIZE) == 0) { rxc[i].id = id; break; }
  }
  xSemaphoreGive(mtx);
}

// reception statistics per repeater = the last hop of a flooded packet (the one we hear directly).
// heard: packets that came to us through it; echo: copies of our own messages it repeated. In RAM, restart at boot.
#define HS_MAX 24
struct HopStat { uint8_t sz; uint8_t h[3]; uint32_t heard; uint32_t echo; int8_t snr; };   // 32 bits: 65535 packets is only a week or so in a busy mesh
static HopStat hs_tab[HS_MAX];
static uint32_t hs_direct = 0;      // flooded packets that came straight from the sender, no repeater in between

static void hopStat(const mesh::Packet* p, bool own) {
  if (p->isRouteDirect()) return;   // the path of a direct packet is the way still to go, not the way it came
  int cnt = p->path_len & 63, sz = (p->path_len >> 6) + 1;
  if (sz > 3 || cnt * sz > MAX_PATH_SIZE) return;
  xSemaphoreTake(mtx, portMAX_DELAY);
  if (cnt == 0) {
    if (!own) hs_direct++;
  } else {
    const uint8_t* h = p->path + (cnt - 1) * sz;
    int at = -1, empty = -1, low = 0;
    for (int i = 0; i < HS_MAX; i++) {
      const HopStat& c = hs_tab[i];
      if (c.sz == sz && memcmp(c.h, h, sz) == 0) { at = i; break; }
      if (c.sz == 0) { if (empty < 0) empty = i; }
      else if ((c.heard + c.echo) < (hs_tab[low].heard + hs_tab[low].echo) || hs_tab[low].sz == 0) low = i;
    }
    if (at < 0) at = empty >= 0 ? empty : low;   // a new repeater takes a free slot, or replaces the one we hardly hear
    HopStat& e = hs_tab[at];
    if (e.sz != sz || memcmp(e.h, h, sz) != 0) { memset(&e, 0, sizeof(e)); e.sz = sz; memcpy(e.h, h, sz); }
    if (own) e.echo++;
    else { e.heard++; e.snr = p->_snr; }
  }
  xSemaphoreGive(mtx);
}

// repeater names, learned from adverts we hear (path hashes -> names). Kept in flash.
#define REP_MAX  48
#define REP_FILE "/repnames"
struct RepName { uint8_t used; uint8_t key[4]; char name[28]; };
static RepName reps[REP_MAX];
static uint8_t rep_next = 0;
static volatile bool reps_dirty = false;
static volatile bool reps_now = false;   // write them now: somebody opened the update page, a restart is near

static void saveReps() {
  fileSave(REP_FILE, reps, sizeof(reps));
}

static void loadReps() {
  File f = SPIFFS.open(REP_FILE, "r");
  if (f) {
    if (f.size() == sizeof(reps)) f.read((uint8_t*)reps, sizeof(reps));
    f.close();
  }
  rep_next = 0;
  for (int i = 0; i < REP_MAX; i++) {
    if (!reps[i].used) { rep_next = i; return; }
  }
}

static void repAdd(const uint8_t* pub_key, const char* name) {
  bool changed = false;
  xSemaphoreTake(mtx, portMAX_DELAY);
  int found = -1;
  for (int i = 0; i < REP_MAX; i++) {
    if (reps[i].used && memcmp(reps[i].key, pub_key, 4) == 0) { found = i; break; }
  }
  if (found < 0) {
    found = rep_next;
    rep_next = (rep_next + 1) % REP_MAX;
    memset(&reps[found], 0, sizeof(RepName));
    reps[found].used = 1;
    memcpy(reps[found].key, pub_key, 4);
    strncpy(reps[found].name, name, sizeof(reps[found].name) - 1);
    changed = true;
  } else if (strncmp(reps[found].name, name, sizeof(reps[found].name) - 1) != 0) {
    memset(reps[found].name, 0, sizeof(reps[found].name));
    strncpy(reps[found].name, name, sizeof(reps[found].name) - 1);
    changed = true;
  }
  xSemaphoreGive(mtx);
  if (changed) reps_dirty = true;   // written to flash later, see loop()
}

// favourite channels that are listened to (and stored) in the background; the page sends them, kept in flash
#define STORE_FILE "/storech"
#define STORE_MAX  8                  // the list may hold the active channel too; at most 8 channels in all = MAX_GROUP_CHANNELS
static char store_names[STORE_MAX][24];
static bool store_fav[STORE_MAX];     // favourite (kept longest) or just a channel that was set up
static int store_n = 0;
static String store_csv;              // as last applied
static String store_pending;          // from the web task, taken over by loop()
static volatile bool pending_store = false;

/* region per group: every group can have its own region (scope). A group without an entry uses the default region (prefs.scope),
   which private messages use as well. Kept in flash (/gscope, one "group=region" per line; an empty region = no scope). */
#define GS_FILE "/gscope"
#define GS_MAX  16
static char gs_name[GS_MAX][24];
static char gs_scope[GS_MAX][24];
static int gs_n = 0;

static int gsFind(const char* g) {
  for (int i = 0; i < gs_n; i++)
    if (strcmp(gs_name[i], g) == 0) return i;
  return -1;
}

// the region a group sends with (callers on the web side hold mtx)
static String groupScope(const char* g) {   // a copy: the table can shift when a region is removed
  int i = gsFind(g);
  return String(i >= 0 ? gs_scope[i] : prefs.scope);
}

static void gsSave() {
  String t;
  for (int i = 0; i < gs_n; i++) { t += gs_name[i]; t += '='; t += gs_scope[i]; t += '\n'; }
  fileSave(GS_FILE, t);
}

static void gsLoad() {
  File f = SPIFFS.open(GS_FILE, "r");
  if (!f) return;
  while (f.available() && gs_n < GS_MAX) {
    String l = f.readStringUntil('\n');
    l.trim();
    int e = l.indexOf('=');
    if (e < 1 || e > 23) continue;
    char nm[24], sc[24];
    normName(nm, sizeof(nm), l.substring(0, e), true);
    normName(sc, sizeof(sc), l.substring(e + 1), false);
    if (!nm[0] || gsFind(nm) >= 0) continue;
    strcpy(gs_name[gs_n], nm);
    strcpy(gs_scope[gs_n++], sc);
  }
  f.close();
}

// set (or change) the region of a group; when the table is full an entry of a group that is no longer in the list makes room
static void gsSet(const char* g, const char* sc) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  int i = gsFind(g);
  if (i < 0 && gs_n >= GS_MAX) {
    for (int k = 0; k < gs_n && i < 0; k++) {
      bool used = strcmp(gs_name[k], prefs.channel) == 0 || strcmp(gs_name[k], "public") == 0;
      for (int m = 0; m < store_n && !used; m++) if (strcmp(gs_name[k], store_names[m]) == 0) used = true;
      if (!used) i = k;
    }
  }
  if (i < 0 && gs_n < GS_MAX) i = gs_n++;
  if (i >= 0) {
    strncpy(gs_name[i], g, 23);
    gs_name[i][23] = 0;
    strncpy(gs_scope[i], sc, 23);
    gs_scope[i][23] = 0;
  }
  xSemaphoreGive(mtx);
  gsSave();
}

// a group without an entry follows the default region again
static void gsDel(const char* g) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  int i = gsFind(g);
  if (i >= 0) {
    for (int k = i; k < gs_n - 1; k++) { memcpy(gs_name[k], gs_name[k + 1], 24); memcpy(gs_scope[k], gs_scope[k + 1], 24); }
    gs_n--;
  }
  xSemaphoreGive(mtx);
  gsSave();
}

// every region we send with, for the list of regions that are recognised on the air
static String gsAllScopes() {
  String v = prefs.scope;
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < gs_n; i++) { v += ","; v += gs_scope[i]; }
  xSemaphoreGive(mtx);
  return v;
}

// the well-known key of the default "Public" channel (base64 izOH6cXN6mrJ5e26oRXNcg==)
static const uint8_t PUBLIC_PSK[16] = {0x8b, 0x33, 0x87, 0xe9, 0xc5, 0xcd, 0xea, 0x6a, 0xc9, 0xe5, 0xed, 0xba, 0xa1, 0x15, 0xcd, 0x72};

/* private channels: a channel name can have its own random 16 byte key instead of the key derived from its name.
   Kept in flash (/keys.txt, one "name=hex" per line). Only the main loop changes them (pending_key). */
#define KEY_MAX 8
#define KEY_FILE "/keys.txt"
static char key_name[KEY_MAX][24];
static uint8_t key_val[KEY_MAX][16];
static int key_n = 0;

static int keyFind(const char* name) {
  for (int i = 0; i < key_n; i++)
    if (strcmp(key_name[i], name) == 0) return i;
  return -1;
}

// val == nullptr removes the key (the channel is then derived from its name again). false = no room.
static bool keySet(const char* name, const uint8_t* val) {
  int i = keyFind(name);
  if (!val) {
    if (i < 0) return true;
    for (int k = i; k < key_n - 1; k++) { memcpy(key_name[k], key_name[k + 1], 24); memcpy(key_val[k], key_val[k + 1], 16); }
    key_n--;
    return true;
  }
  if (i < 0) {
    if (key_n >= KEY_MAX) return false;
    i = key_n++;
    strncpy(key_name[i], name, 23);
    key_name[i][23] = 0;
  }
  memcpy(key_val[i], val, 16);
  return true;
}

static void saveKeys() {
  String t;
  for (int i = 0; i < key_n; i++) {
    char h[33];
    for (int j = 0; j < 16; j++) snprintf(h + 2 * j, 3, "%02x", key_val[i][j]);
    t += key_name[i];
    t += '=';
    t += h;
    t += "\r\n";
  }
  fileSave(KEY_FILE, t);
}

// one hex character as a number, -1 when it is not one
static int hexVal(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

static void loadKeys() {
  key_n = 0;
  File f = SPIFFS.open(KEY_FILE, "r");
  if (!f) return;
  while (f.available() && key_n < KEY_MAX) {
    String l = f.readStringUntil('\n');
    l.trim();
    int e = l.indexOf('=');
    if (e < 1 || e > 23 || (int)l.length() != e + 33) continue;
    uint8_t v[16];
    bool ok = true;
    for (int i = 0; i < 16 && ok; i++) {
      int a = hexVal(l[e + 1 + 2 * i]), b = hexVal(l[e + 2 + 2 * i]);
      if (a < 0 || b < 0) ok = false; else v[i] = (a << 4) | b;
    }
    if (!ok) continue;
    strncpy(key_name[key_n], l.substring(0, e).c_str(), 23);
    key_name[key_n][23] = 0;
    memcpy(key_val[key_n], v, 16);
    key_n++;
  }
  f.close();
}

// channel name -> 16 byte key ("public" = fixed key, a private channel = its own random key, "#name" = sha256 of the name)
static void channelKey(const char* name, uint8_t* key16) {
  if (strcmp(name, "public") == 0) { memcpy(key16, PUBLIC_PSK, 16); return; }
  int ki = keyFind(name);
  if (ki >= 0) { memcpy(key16, key_val[ki], 16); return; }
  mesh::Utils::sha256(key16, 16, (const uint8_t*)name, strlen(name));
}

// tag that marks the messages of a channel: first 2 bytes of its key
static uint16_t tagOf(const char* name) {
  uint8_t k[16];
  channelKey(name, k);
  return ((uint16_t)k[0] << 8) | k[1];
}

/* ------------------------------ DIRECT MESSAGES: DATA ------------------------------ */
/* Conversations: at most CONV_MAX people. A conversation needs the public key of the other person (from an advert).
   Name + key are kept in flash (/convs), the messages only in RAM. A conversation without a key yet ("pending") waits
   for an advert with that name: the node picks the key up when it hears it.
   Heard adverts: every chat advert the node hears stays in RAM (name + key); the page keeps its own copy on the phone. */
#define CONV_MAX   6
#define CONV_FILE  "/convs"
struct Conv { uint8_t used; uint8_t has_key; uint8_t key[32]; char name[32]; };
static Conv convs[CONV_MAX];
struct ConvPath { uint8_t ok; uint8_t len; uint8_t b[MAX_PATH_SIZE]; };   // the route to a person that the mesh code has learned (a copy, refreshed once a second)
static ConvPath conv_path[CONV_MAX];
static uint8_t conv_hops[CONV_MAX];   // hops + 1 of the last route learned to a person (0 = none yet): a hint how long an ACK may take, also after that route was erased
static volatile bool convs_dirty = false;

#define DM_OUT_MAX 4
#define HEARD_MAX  64
struct Heard { uint8_t used; uint8_t hops; uint8_t type; uint8_t hasloc; uint8_t key[32]; char name[32]; uint32_t at; int32_t lat, lon; };   // lat/lon: micro-degrees from the advert, when the owner set a location
static Heard heard[HEARD_MAX];
static uint32_t adv_all = 0, adv_chat = 0, adv_rep = 0;   // adverts heard since boot: all types / people / repeaters (diagnosis)

// 8 hex characters of the public key name a conversation on the page (the "channel" of its messages is "@" + that)
static void dmId(const uint8_t* key, char* out9) { snprintf(out9, 9, "%02x%02x%02x%02x", key[0], key[1], key[2], key[3]); }
static uint16_t dmTagId(const char* id8) {
  char nm[12];
  snprintf(nm, sizeof(nm), "@%s", id8);
  return tagOf(nm);
}
static uint16_t dmTag(const uint8_t* key) {
  char id[9];
  dmId(key, id);
  return dmTagId(id);
}

/* ------------------------------ PUSH (ntfy) ------------------------------ */
// Optional and empty by default: when you fill in a server and a topic, the node tells your phone through an ntfy server that a message
// arrived. Only a short text leaves the node ("Je bent genoemd in #naam", "Nieuw privébericht"), never the message, the sender or a name of a person.
// Settings in /ntfy (on, server, topic); per chat the mode in /ntfyg: "0 name" = off, "1 name" = every message (private chats), "2 name" = only when @[our name] is in it (groups: a group not listed = mentions only, a private chat not listed = every message)
// (a group: the group name; a private chat: "@" + 8 hex characters). The sending runs in a short-lived task, so nothing waits for the network.
#define PUSH_FILE  "/ntfy"
#define PUSHG_FILE "/ntfyg"
static bool push_on = false;
static char push_srv[64], push_top[40];
struct PushJob { char txt[72]; };
static PushJob push_q[4];
static uint8_t push_qn = 0;
static bool push_busy = false;
static char push_res[24];   // outcome of the last send: "" = not known yet, "ok", "geen verbinding", "fout <code>"
static portMUX_TYPE push_mux = portMUX_INITIALIZER_UNLOCKED;

static void pushLoad() {
  push_on = false;
  push_srv[0] = 0;
  push_top[0] = 0;
  File f = SPIFFS.open(PUSH_FILE, "r");
  if (!f) return;
  String a = f.readStringUntil('\n'), sv = f.readStringUntil('\n'), tp = f.readStringUntil('\n');
  f.close();
  a.trim(); sv.trim(); tp.trim();
  if (sv.length() < sizeof(push_srv)) strcpy(push_srv, sv.c_str());
  if (tp.length() < sizeof(push_top)) strcpy(push_top, tp.c_str());
  push_on = a == "1" && push_srv[0] && push_top[0];
}
static bool pushSave(bool on, String sv, String tp) {
  sv.trim(); tp.trim();
  while (sv.endsWith("/")) sv.remove(sv.length() - 1);
  if (!on && !sv.length() && !tp.length()) { SPIFFS.remove(PUSH_FILE); pushLoad(); return true; }
  if (!fileSave(PUSH_FILE, String(on ? "1" : "0") + "\n" + sv + "\n" + tp + "\n")) return false;
  pushLoad();
  return true;
}
// 0 = off, 1 = every message, 2 = only when we are mentioned
static uint8_t pushDefault(const char* key) { return key[0] == '@' ? 1 : 2; }   // a group tells you when you are mentioned ("2") and a private chat every message ("1"), until set to off (only used when push itself is on)
static uint8_t pushMode(const char* key) {
  uint8_t m = pushDefault(key);
  File f = SPIFFS.open(PUSHG_FILE, "r");
  if (!f) return m;
  while (f.available()) {
    String l = f.readStringUntil('\n');
    l.trim();
    if (l.length() > 2 && l[1] == ' ' && strcmp(l.c_str() + 2, key) == 0) { m = l[0] - '0'; break; }
  }
  f.close();
  if (m > 2) return pushDefault(key);
  return (key[0] != '@' && m == 1) ? 2 : m;   // a group has no "every message" any more; an old setting counts as mentions only
}
static void pushSetMode(const char* key, uint8_t m) {
  String out;
  int n = 0;
  File f = SPIFFS.open(PUSHG_FILE, "r");
  if (f) {
    while (f.available()) {
      String l = f.readStringUntil('\n');
      l.trim();
      if (l.length() > 2 && l[1] == ' ' && strcmp(l.c_str() + 2, key) != 0 && n < 31) { out += l + "\n"; n++; }
    }
    f.close();
  }
  if (m != pushDefault(key)) out += String((int)m) + " " + key + "\n";   // only what differs from the default is stored
  if (!out.length()) { SPIFFS.remove(PUSHG_FILE); return; }
  fileSave(PUSHG_FILE, out);
}

static void pushTask(void*) {
  for (;;) {
    PushJob j;
    bool have = false;
    portENTER_CRITICAL(&push_mux);
    if (push_qn) {
      j = push_q[0];
      for (uint8_t i = 1; i < push_qn; i++) push_q[i - 1] = push_q[i];
      push_qn--;
      have = true;
    } else {
      push_busy = false;
    }
    portEXIT_CRITICAL(&push_mux);
    if (!have) break;
    String url = push_srv;
    if (!url.startsWith("http://") && !url.startsWith("https://")) url = "https://" + url;
    url += String("/") + push_top;
    HTTPClient http;
    WiFiClientSecure* sc = NULL;   // only the kind that is needed: the secure one is the big one
    WiFiClient* pl = NULL;
    if (url.startsWith("https://")) {
      sc = new WiFiClientSecure;
      sc->setInsecure();   // encrypted, but the server's certificate is not checked
      sc->setHandshakeTimeout(8);
    } else {
      pl = new WiFiClient;
    }
    int code = -1;
    if (sc ? http.begin(*sc, url) : http.begin(*pl, url)) {
      http.setReuse(false);
      http.setConnectTimeout(6000);
      http.setTimeout(6000);
      http.addHeader("Title", "MC7580");
      http.addHeader("Content-Type", "text/plain; charset=utf-8");
      code = http.POST((uint8_t*)j.txt, strlen(j.txt));
      http.end();
    }
    delete sc;
    delete pl;
    if (code >= 200 && code < 300) strcpy(push_res, "ok");
    else if (code <= 0) strcpy(push_res, "geen verbinding");
    else snprintf(push_res, sizeof(push_res), "fout %d", code);
    DLOG.printf("push: %s (%d%s%s)\n", push_res, code, code < 0 ? " " : "", code < 0 ? HTTPClient::errorToString(code).c_str() : "");
    vTaskDelay(pdMS_TO_TICKS(1500));   // do not flood the server
  }
  vTaskDelete(NULL);
}
static void pushSend(const char* txt) {
  if (!push_on) return;
  if (WiFi.status() != WL_CONNECTED) { DLOG.println("push: overgeslagen, geen wifi"); return; }
  bool start = false, full = false;
  portENTER_CRITICAL(&push_mux);
  if (push_qn < 4) {
    strncpy(push_q[push_qn].txt, txt, sizeof(push_q[0].txt) - 1);
    push_q[push_qn].txt[sizeof(push_q[0].txt) - 1] = 0;
    push_qn++;
  } else full = true;
  if (!push_busy) { push_busy = true; start = true; }
  portEXIT_CRITICAL(&push_mux);
  if (full) DLOG.println("push: overgeslagen, er wachten er al vier");
  if (start && xTaskCreate(pushTask, "push", 10240, NULL, 1, NULL) != pdPASS) {
    DLOG.printf("push: overgeslagen, te weinig geheugen (%u vrij)\n", (unsigned)ESP.getFreeHeap());
    portENTER_CRITICAL(&push_mux);
    push_busy = false;
    push_qn = 0;
    portEXIT_CRITICAL(&push_mux);
  }
}
static bool mentionsMe(const char* text) {
  char me[48];
  snprintf(me, sizeof(me), "@[%s]", prefs.name);
  return strstr(text, me) != NULL;
}

// a message arrived in chat "key" (a group name, or "@" + id for a private chat): tell the phone when that chat is set for it
static void pushNote(const char* key, bool dm, const char* text) {
  if (!push_on) return;
  char b[72];
  if (dm) {
    snprintf(b, sizeof(b), "Nieuw privébericht");
  } else {   // a group: only when we are mentioned, also when that group is open on the phone
    if (!mentionsMe(text)) return;
    snprintf(b, sizeof(b), "Je bent genoemd in %s", key);
  }
  if (!pushMode(key)) return;   // last: this reads a file, and most group messages never get here
  pushSend(b);
}

static void saveConvs() {
  fileSave(CONV_FILE, convs, sizeof(convs));
}

static void loadConvs() {
  File f = SPIFFS.open(CONV_FILE, "r");
  if (f) {
    if (f.size() == sizeof(convs)) f.read((uint8_t*)convs, sizeof(convs));
    f.close();
  }
  for (int i = 0; i < CONV_MAX; i++) convs[i].name[sizeof(convs[i].name) - 1] = 0;
}

static void heardAdd(const uint8_t* key, const char* name, uint8_t hops, uint8_t type, int32_t lat = 0, int32_t lon = 0) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  int slot = -1, free_slot = -1, old = 0;
  uint32_t now = millis();
  for (int i = 0; i < HEARD_MAX; i++) {
    if (!heard[i].used) { if (free_slot < 0) free_slot = i; continue; }
    if (memcmp(heard[i].key, key, 32) == 0) { slot = i; break; }
    // when full, the oldest repeater goes first: people (the ones you can chat with) are kept longest
    bool i_chat = heard[i].type == ADV_TYPE_CHAT, old_chat = heard[old].type == ADV_TYPE_CHAT;
    bool better = i_chat != old_chat
      ? (!i_chat && old_chat)
      : (uint32_t)(now - heard[i].at) > (uint32_t)(now - heard[old].at);
    if (better) old = i;
  }
  bool fresh = slot < 0;   // a new entry (a free slot, or one that takes over the oldest)
  if (slot < 0) slot = free_slot >= 0 ? free_slot : old;
  Heard& h = heard[slot];
  h.used = 1;
  h.hops = hops;
  h.type = type;
  memcpy(h.key, key, 32);
  memset(h.name, 0, sizeof(h.name));
  strncpy(h.name, name, sizeof(h.name) - 1);
  h.at = now ? now : 1;
  if (lat || lon) { h.hasloc = 1; h.lat = lat; h.lon = lon; }   // an advert without a location keeps the one we had
  else if (fresh) h.hasloc = 0;   // a new entry that took over another slot
  xSemaphoreGive(mtx);
}

/* Private messages, to try out from the console ("dmack", "dmwacht"): both are lost at a restart.
   dm_ack_adj: milliseconds added to (or taken from) the wait for the ACK of a message sent along a known path.
   dm_wait_extra: extra wait after that before the message is sent again (was fixed at 1000). */
static int32_t dm_ack_adj = 0;
static uint32_t dm_wait_extra = 1000;
static String dmTimeCmd(const String& arg, bool ack) {
  String a = arg; a.trim();
  if (a.length()) {
    if (a == "0" && ack) dm_ack_adj = 0;
    else if (a == "reset") { if (ack) dm_ack_adj = 0; else dm_wait_extra = 1000; }
    else if (ack) {
      long v = a.toInt();
      if (v == 0 || (a[0] != '+' && a[0] != '-')) return "gebruik: dmack +500 | dmack -200 | dmack 0\n";
      long n = dm_ack_adj + v;
      dm_ack_adj = (int32_t)(n < -400 ? -400 : n > 30000 ? 30000 : n);
    } else {
      long v = a.toInt();
      if (a[0] != '+' && a[0] != '-' && a != "0") return "gebruik: dmwacht +500 | dmwacht -200 | dmwacht 0 (0 = geen extra wachttijd) | dmwacht reset\n";
      long n = (a[0] == '+' || a[0] == '-') ? (long)dm_wait_extra + v : 0;
      dm_wait_extra = (uint32_t)(n < 0 ? 0 : n > 30000 ? 30000 : n);
    }
  }
  return ack ? String("wachttijd op de ACK (direct pad): ") + (dm_ack_adj >= 0 ? "+" : "") + String(dm_ack_adj) + " ms t.o.v. de berekende tijd\n"
             : String("extra wachttijd voor opnieuw sturen: ") + String((unsigned)dm_wait_extra) + " ms (standaard 1000)\n";
}

/* Repeater test (console "rpt ..."): the console asks, loop() talks to the repeater, "rpt" shows the last answer.
   One request at a time. Nothing is stored: the password goes into the one login packet and is gone. */
static volatile uint8_t rpt_req = 0;    // asked by the console, taken by loop(): 1 ping, 2 login, 3 status, 4 command
static volatile uint8_t rpt_wait = 0;   // 1 = sent, waiting for the answer (loop() only)
static uint8_t rpt_key[32];
static char rpt_name[32];
static char rpt_arg[84];                // password or command
static uint8_t rpt_psz = 1;             // ping: path hash size, 0 = 1 byte, 1 = 2 bytes
static char rpt_txt[176];               // the text the repeater answered to the last command (for the web page)
static char rpt_out[640];               // the last answer (under mtx)
static volatile uint8_t rpt_state = 0;  // for the web page: 0 nothing, 1 busy, 2 answer, 3 failed
static uint8_t rpt_op = 0;              // what the answer is about (1 ping, 2 login, 3 status, 4 command)
static uint8_t rpt_role = 0, rpt_fwl = 0;
static float rpt_snr_out = 0, rpt_snr_back = 0;
static uint32_t rpt_ms = 0;
static uint8_t rpt_via[4];                // manual route: 1-byte hashes of the repeaters in between (empty = let the mesh find it)
static uint8_t rpt_via_n = 0;
static bool rpt_via_set = false;         // the path in the repeater contact is a manual route (so it must go when the route is set back to automatic)
static uint8_t rpt_retried = 0;         // an unanswered login, status or neighbours request is sent once more (after a short random pause; a learned path is forgotten first)
static bool ntp_ok = false;             // the clock was set from internet time (declared here: the repeater code below reports it)
static volatile uint8_t rpt_lo = 0;     // the last failure made us forget the login (for the web page: tell the person)
static uint32_t rpt_hold = 0;           // moment before which a repeated request waits (random 1-3 s: two retries should not collide again)
static bool rpt_logged = false;         // we are logged in at rpt_lkey (a repeater forgets us after a restart)
static uint8_t rpt_lkey[32];
static volatile uint8_t rpt_chain = 0;  // status (3) or neighbours (5) was asked: log in first, then ask
#define RPT_NB_MAX 16
#define RPT_NB_PAGE 6   // one page of neighbours per request, strongest first; the page asks for the next ones with an offset
static uint8_t rpt_nb_id[RPT_NB_MAX][4];   // neighbours of a repeater: first 4 bytes of the key, seconds since heard, SNR x 4
static uint32_t rpt_nb_ago[RPT_NB_MAX];
static int8_t rpt_nb_snr[RPT_NB_MAX];
static uint8_t rpt_nb_n = 0;
static uint16_t rpt_nb_total = 0, rpt_nb_off = 0;

/* A note that survives a crash/restart (RTC memory is kept over a reset): which repeater step was running. The next boot logs it. */
static RTC_NOINIT_ATTR uint32_t crumb_magic;
static RTC_NOINIT_ATTR uint8_t crumb_step;
// why the node restarted itself (kept over the restart, told in the log)
static RTC_NOINIT_ATTR uint32_t self_magic;
static RTC_NOINIT_ATTR uint8_t self_why;
static void selfRestart(uint8_t why) {   // from loop() only
  self_magic = 0x5E1F0042;
  self_why = why;
  if (reps_dirty) saveReps();
  ESP.restart();
}
static inline void crumb(uint8_t s) { crumb_magic = 0xC0FFEE42; crumb_step = s; }
static void rptSay(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
static void rptSay(const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  xSemaphoreTake(mtx, portMAX_DELAY);
  vsnprintf(rpt_out, sizeof(rpt_out), fmt, ap);
  xSemaphoreGive(mtx);
  va_end(ap);
}
#define RPT_FAIL(...) do { rptSay(__VA_ARGS__); rpt_state = 3; } while (0)

// the numbers of RepeaterStats are copied as the repeater sends them (same field order as MeshCore)
struct RptStats {
  uint16_t batt_mv, tx_queue;
  int16_t noise_floor, last_rssi;
  uint32_t n_recv, n_sent, air_secs, up_secs;
  uint32_t sent_flood, sent_direct, recv_flood, recv_direct;
  uint16_t err_events;
  int16_t last_snr;   // x 4
  uint16_t dup_direct, dup_flood;
  uint32_t rx_air_secs, n_recv_errors;
};
static RptStats rpt_stats;

static void parseStore(const String& csv) {
  store_n = 0;
  int pos = 0;
  while (pos <= (int)csv.length() && store_n < STORE_MAX) {
    int comma = csv.indexOf(',', pos);
    if (comma < 0) comma = csv.length();
    String item = csv.substring(pos, comma);
    pos = comma + 1;
    bool fv = item.length() && item[0] == '*';   // the page marks favourites with a leading *
    if (fv) item = item.substring(1);
    char nm[24];
    normName(nm, sizeof(nm), item, true);
    if (!nm[0]) continue;
    bool dup = false;
    for (int i = 0; i < store_n; i++) if (strcmp(store_names[i], nm) == 0) dup = true;
    if (dup) continue;
    store_fav[store_n] = fv;
    strcpy(store_names[store_n++], nm);
  }
  store_csv = csv;
}

static void loadStore() {
  File f = SPIFFS.open(STORE_FILE, "r");
  if (f) {
    String v = f.readString();
    f.close();
    if (v.length() < 400) parseStore(v);
  }
}

static void saveStore() {
  fileSave(STORE_FILE, store_csv);
}

// Which channels / region scopes are active on the air? We cannot decrypt other channels, but we can
// recognise them: a group packet carries a 1 byte channel hash, a scoped packet a code that only
// matches when computed with that region's key. Names to look for come from the web page.
#define WATCH_MAX 40
struct Watch { uint8_t used; uint8_t hash; uint8_t key[16]; char name[24]; uint32_t count; uint32_t last; uint32_t at; };   // at: the counter when we were last mentioned (0 = not)
static Watch wch[WATCH_MAX];   // channels
static Watch wrg[WATCH_MAX];   // regions
static uint32_t w_other_ch = 0, w_unscoped = 0, w_scoped_other = 0;
// signal of the last LoRa packet heard (any packet, any channel)
static float lora_rssi = 0, lora_snr = 0;
static uint32_t lora_rx_ms = 0;      // 0 = nothing heard yet
// channel load: estimated airtime of ALL received packets, any channel, in 1-second buckets (last minute)
static uint32_t air_ms[60], air_stamp[60];
static void airAdd(uint32_t ms) {
  uint32_t sec = millis() / 1000 + 1;          // +1 so that 0 means "empty"
  int i = sec % 60;
  if (air_stamp[i] != sec) { air_stamp[i] = sec; air_ms[i] = 0; }
  air_ms[i] += ms;
}
static int airLoadTenths() {                   // 0..1000 = 0.0..100.0 % of the last minute
  uint32_t now = millis();
  uint32_t sec = now / 1000 + 1;
  uint32_t sum = 0;
  for (int i = 0; i < 60; i++) if (air_stamp[i] && sec - air_stamp[i] < 60) sum += air_ms[i];
  uint32_t win = now < 60000 ? (now ? now : 1) : 60000;
  uint32_t t = (uint64_t)sum * 1000 / win;
  return t > 1000 ? 1000 : (int)t;
}

static void watchSet(Watch* arr, const String& csv, bool is_channel) {
  Watch* tmp = (Watch*)calloc(WATCH_MAX, sizeof(Watch));   // ~2 KB: a lot of stack for the web task, and only needed here for a moment
  if (!tmp) return;   // no memory right now: the list stays as it was
  int n = 0;
  int pos = 0;
  while (pos <= (int)csv.length() && n < WATCH_MAX) {
    int comma = csv.indexOf(',', pos);
    if (comma < 0) comma = csv.length();
    String item = csv.substring(pos, comma);
    pos = comma + 1;
    char nm[24];
    normName(nm, sizeof(nm), item, is_channel);
    if (!nm[0]) continue;
    bool dup = false;
    for (int i = 0; i < n; i++) if (strcmp(tmp[i].name, nm) == 0) dup = true;
    if (dup) continue;
    Watch& w = tmp[n++];
    w.used = 1;
    strncpy(w.name, nm, sizeof(w.name) - 1);
    if (is_channel) {
      channelKey(nm, w.key);
      mesh::Utils::sha256(&w.hash, 1, w.key, 16);
    } else {
      char t[28];
      snprintf(t, sizeof(t), "#%s", nm);
      mesh::Utils::sha256(w.key, 16, (const uint8_t*)t, strlen(t));
    }
  }
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < n; i++) {   // keep the counters of names we already followed
    for (int k = 0; k < WATCH_MAX; k++) {
      if (arr[k].used && strcmp(arr[k].name, tmp[i].name) == 0) { tmp[i].count = arr[k].count; tmp[i].last = arr[k].last; tmp[i].at = arr[k].at; }
    }
  }
  memcpy(arr, tmp, WATCH_MAX * sizeof(Watch));
  xSemaphoreGive(mtx);
  free(tmp);
}

// we are mentioned in this group: the page shows an @ behind its counter until those messages are read
static void watchAt(const char* name) {
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < WATCH_MAX; i++) if (wch[i].used && strcmp(wch[i].name, name) == 0) wch[i].at = wch[i].count;
  xSemaphoreGive(mtx);
}

/* The same message often arrives several times (via different repeaters). The counters per group should count it once,
   so the last 48 packet hashes are remembered and a copy of one of them is not counted again. */
#define WSEEN_N 48
static uint8_t wseen[WSEEN_N][8];
static uint8_t wseen_next = 0;
static bool watchDup(const mesh::Packet* p) {
  uint8_t h[MAX_HASH_SIZE];
  p->calculatePacketHash(h);
  for (int i = 0; i < WSEEN_N; i++) if (memcmp(wseen[i], h, 8) == 0) return true;
  memcpy(wseen[wseen_next], h, 8);
  wseen_next = (wseen_next + 1) % WSEEN_N;
  return false;
}

static void watchRx(const mesh::Packet* p) {
  if (watchDup(p)) return;
  xSemaphoreTake(mtx, portMAX_DELAY);
  uint32_t now = millis();
  if (p->getPayloadType() == PAYLOAD_TYPE_GRP_TXT && p->payload_len > 0) {
    bool hit = false;
    for (int i = 0; i < WATCH_MAX; i++) {
      if (wch[i].used && wch[i].hash == p->payload[0]) { wch[i].count++; wch[i].last = now; hit = true; }
    }
    if (!hit) w_other_ch++;
  }
  if (p->isRouteFlood()) {
    if (!p->hasTransportCodes()) {
      w_unscoped++;
    } else {
      bool hit = false;
      TransportKey k;
      for (int i = 0; i < WATCH_MAX; i++) {
        if (!wrg[i].used) continue;
        memcpy(k.key, wrg[i].key, 16);
        if (k.calcTransportCode(p) == p->transport_codes[0]) { wrg[i].count++; wrg[i].last = now; hit = true; }
      }
      if (!hit) w_scoped_other++;
    }
  }
  xSemaphoreGive(mtx);
}

/* ---- RX log: the last received packets with their header details (like the MeshCore app's Rx Log) ---- */
#define RX_N 40
struct RxRec {
  uint32_t seq, t;
  uint16_t len, tc0, tc1;
  uint8_t route, ptype, plen;
  int8_t snr4;                      // SNR x4
  uint8_t pa, pb;                   // first two payload bytes (channel hash, or destination and source hash)
  uint8_t hash[MAX_HASH_SIZE];
  uint8_t path[MAX_PATH_SIZE];
};
static RxRec rxlog[RX_N];
static uint32_t rx_seq = 0;         // packets seen since boot; record number n lives in slot (n - 1) % RX_N
static void rxLogAdd(const mesh::Packet* p, int len) {
  uint8_t h[MAX_HASH_SIZE];
  p->calculatePacketHash(h);
  xSemaphoreTake(mtx, portMAX_DELAY);
  RxRec& r = rxlog[rx_seq % RX_N];
  rx_seq++;
  r.seq = rx_seq;
  r.t = rtc_clock.getCurrentTime();
  r.len = (uint16_t)len;
  r.route = p->getRouteType();
  r.ptype = p->getPayloadType();
  r.plen = (uint8_t)p->path_len;
  r.snr4 = p->_snr;
  r.tc0 = p->hasTransportCodes() ? p->transport_codes[0] : 0;
  r.tc1 = p->hasTransportCodes() ? p->transport_codes[1] : 0;
  r.pa = p->payload_len > 0 ? p->payload[0] : 0;
  r.pb = p->payload_len > 1 ? p->payload[1] : 0;
  memcpy(r.hash, h, MAX_HASH_SIZE);
  int n = p->getPathByteLen();
  if (n > MAX_PATH_SIZE) n = MAX_PATH_SIZE;
  memset(r.path, 0, sizeof(r.path));
  memcpy(r.path, p->path, n);
  xSemaphoreGive(mtx);
}

/* ---- raw packets for the RX-log export (JSON). Off by default: nothing is kept and no memory is reserved then. ----
   One block of 16 kB (a byte ring) plus a small index; the oldest packets make room for new ones. Gone after a restart. */
#define RXRAW_SZ  16384
#define RXRAW_IDX 160
struct RawRec { uint32_t seq, t; uint16_t off, len; int8_t snr4; };
static uint8_t* rxraw = NULL;       // NULL = off
static RawRec* rawidx = NULL;       // chronological ring: raw_first = oldest, raw_cnt records; lies behind the bytes in the same block, so it takes no memory while this is off
static uint16_t raw_first = 0, raw_cnt = 0, raw_head = 0;   // raw_head = next free byte in rxraw
static uint32_t raw_seq = 0;        // packets kept since it was switched on
static void rawPop() { raw_first = (raw_first + 1) % RXRAW_IDX; raw_cnt--; }
static void rxRawAdd(float snr, const uint8_t* d, int len) {
  if (!rxraw || len <= 0 || len > 255) return;
  xSemaphoreTake(mtx, portMAX_DELAY);
  if (rxraw) {
    if ((int)raw_head + len > RXRAW_SZ) {                    // does not fit at the end: start at the front again
      while (raw_cnt && rawidx[raw_first].off >= raw_head) rawPop();   // what still lies behind the end is the oldest
      raw_head = 0;
    }
    while (raw_cnt && (raw_cnt >= RXRAW_IDX || (rawidx[raw_first].off < raw_head + len && raw_head < rawidx[raw_first].off + rawidx[raw_first].len))) rawPop();   // all slots used, or the oldest lies where we write
    memcpy(rxraw + raw_head, d, len);
    RawRec& r = rawidx[(raw_first + raw_cnt) % RXRAW_IDX];
    raw_cnt++;
    raw_seq++;
    r.seq = raw_seq;
    r.t = rtc_clock.getCurrentTime();
    r.off = raw_head;
    r.len = (uint16_t)len;
    float s4 = snr * 4.0f;
    r.snr4 = s4 > 127 ? 127 : s4 < -128 ? -128 : (int8_t)lroundf(s4);
    raw_head += len;
  }
  xSemaphoreGive(mtx);
}
// switch on (reserves the block; false = not enough free memory) or off (gives it back)
static bool rxRawSet(bool on) {
  if (on) {
    if (rxraw) return true;
    const uint32_t need = RXRAW_SZ + RXRAW_IDX * sizeof(RawRec);
    if (ESP.getMaxAllocHeap() < need + 30000) return false;
    uint8_t* b = (uint8_t*)malloc(need);
    if (!b) return false;
    xSemaphoreTake(mtx, portMAX_DELAY);
    raw_first = raw_cnt = raw_head = 0;
    raw_seq = 0;
    rawidx = (RawRec*)(b + RXRAW_SZ);
    rxraw = b;
    xSemaphoreGive(mtx);
  } else {
    xSemaphoreTake(mtx, portMAX_DELAY);
    uint8_t* b = rxraw;
    rxraw = NULL;
    rawidx = NULL;
    raw_cnt = 0;
    xSemaphoreGive(mtx);
    free(b);
  }
  return true;
}

/* ------------------------------ MESH ------------------------------ */

class MyMesh : public BaseChatMesh {
  TransportKey scope_key;     // region of the group we send on
  bool has_scope;
  char cur_scope[32];
  TransportKey dscope_key;    // default region: private messages
  bool has_dscope;
  // while a private message is being handled (its ACK and return path are sent from inside): how to answer
  bool reply_ctx;
  uint8_t reply_mode;         // 0 = default region, 1 = no region (the message came without one), 2 = reply_key
  TransportKey reply_key;
  char sender_name[32];
  char cur_channel[32];

  // remember the hash of our last sent messages, to see when they are transmitted / repeated
  struct SentTrack { uint8_t hash[MAX_HASH_SIZE]; uint32_t msg_id; };
  SentTrack tracks[16];
  uint8_t track_next;
  uint8_t last_hash[MAX_HASH_SIZE];

  uint32_t findTrack(const mesh::Packet* pkt) {
    if (pkt->getPayloadType() != PAYLOAD_TYPE_GRP_TXT) return 0;
    uint8_t h[MAX_HASH_SIZE];
    pkt->calculatePacketHash(h);
    for (int i = 0; i < 16; i++) {
      if (tracks[i].msg_id && memcmp(tracks[i].hash, h, MAX_HASH_SIZE) == 0) return tracks[i].msg_id;
    }
    return 0;
  }

protected:
  // the law (NL/EU, 869.4-869.65 MHz): send at most 10% of the time, 6 minutes per hour. A share of 1/(1+10) with a store of 6 minutes x 1/11:
  // 33 s + 1/11 of an hour = 6 minutes, so no hour can go over it, not even the first one after a restart
  float getAirtimeBudgetFactor() const override { return 10.0f; }
  unsigned long getDutyCycleWindowMs() const override { return 360000; }
  int calcRxDelay(float score, uint32_t air_time) const override { return 0; }
  // nothing heard for 10 minutes: recalibrate the receiver every 10 minutes (an SX1262 can become deaf after a strong signal). In a busy mesh this never runs
  int getAGCResetInterval() const override { return millis() - lora_rx_ms > 600000UL ? 600000 : 0; }
  bool allowPacketForward(const mesh::Packet* packet) override { return false; }   // never repeat

  bool isAutoAddEnabled() const override { return false; }   // no contacts, but we learn repeater names
  bool shouldAutoAddContactType(uint8_t type) const override { return false; }
  void onDiscoveredContact(ContactInfo& contact, bool is_new, uint8_t path_len, const uint8_t* path) override {
    adv_all++;
    DLOG.printf("advert van %s: %s, %u hop%s\n", contact.name, contact.type == ADV_TYPE_CHAT ? "persoon" : contact.type == ADV_TYPE_REPEATER ? "repeater" : contact.type == ADV_TYPE_ROOM ? "room" : "overig",
                path_len & 63, (path_len & 63) == 1 ? "" : "s");
    if (contact.type == ADV_TYPE_REPEATER) { adv_rep++; repAdd(contact.id.pub_key, contact.name); }
    else if (contact.type == ADV_TYPE_CHAT) adv_chat++;
    if (contact.type == ADV_TYPE_NONE) return;
    heardAdd(contact.id.pub_key, contact.name, path_len & 63, contact.type, contact.gps_lat, contact.gps_lon);   // every kind: people, repeaters, rooms, sensors
    if (contact.type == ADV_TYPE_CHAT) dmCatch(contact);
  }
  void onContactPathUpdated(const ContactInfo& contact) override {}
  // a private message arrived (only people we have a key for can be decrypted)
  void onMessageRecv(const ContactInfo& from, mesh::Packet* pkt, uint32_t sender_timestamp, const char* text) override {
    // the sender repeats a message when it missed our ack: show it once (same sender, same send time, same text)
    uint32_t th = 5381;
    for (const char* q = text; *q; q++) th = th * 33 + (uint8_t)*q;
    for (int i = 0; i < 8; i++) {
      if (dm_seen[i].ts == sender_timestamp && dm_seen[i].h == th && memcmp(dm_seen[i].key, from.id.pub_key, 4) == 0) return;
    }
    memcpy(dm_seen[dm_seen_next].key, from.id.pub_key, 4);
    dm_seen[dm_seen_next].ts = sender_timestamp;
    dm_seen[dm_seen_next].h = th;
    dm_seen_next = (dm_seen_next + 1) % 8;
    char line[200];
    snprintf(line, sizeof(line), ": %s", text);   // without the name (the page knows whose conversation it is): name + text would not fit and lose its end
    // 255 = it came over a known route: every repeater takes itself off that path, so the number of hops cannot be seen here (it is not "direct")
    rxcLink(pkt, addMsg(getRTCClock()->getCurrentTime(), pkt->isRouteDirect() ? 255 : (pkt->path_len & 63), 0, line, pkt, dmTag(from.id.pub_key)));
    if (push_on) {
      char k[12];
      k[0] = '@';
      dmId(from.id.pub_key, k + 1);
      pushNote(k, true, text);
    }
  }
  // the other side confirms a private message: delivered
  ContactInfo* processAck(const uint8_t* data) override {
    for (int i = 0; i < DM_OUT_MAX; i++) {
      DmOut& o = dm_out[i];
      if (!o.used) continue;
      for (int a = 0; a < o.n; a++) {
        if (memcmp(&o.acks[a], data, 4) != 0) continue;
        ContactInfo* c = lookupContactByPubKey(o.key, 4);
        markMsg(o.id, 2, false, 0);
        msgRetryInfo(o.id, o.base + o.n - 1, 0);
        o.used = 0;
        return c;
      }
    }
    return NULL;
  }
  // the reply to a command we sent to a repeater
  void onCommandDataRecv(const ContactInfo& from, mesh::Packet* pkt, uint32_t sender_timestamp, const char* text) override {
    if (!rpt_wait || rpt_kind != 4 || memcmp(from.id.pub_key, rpt_key, 32) != 0) return;
    rpt_wait = 0;
    xSemaphoreTake(mtx, portMAX_DELAY);
    strncpy(rpt_txt, text, sizeof(rpt_txt) - 1);
    rpt_txt[sizeof(rpt_txt) - 1] = 0;
    xSemaphoreGive(mtx);
    rptSay("%s: %s\n", rpt_name, text);
    rpt_state = 2;
  }
  void onCLICommandRecv(const ContactInfo& contact, mesh::Packet* pkt, uint32_t sender_timestamp, const char* text, char* reply) override {}
  void onSignedMessageRecv(const ContactInfo& from, mesh::Packet* pkt, uint32_t sender_timestamp, const uint8_t* sender_prefix, const char* text) override {}
  uint8_t onContactRequest(const ContactInfo& contact, uint32_t sender_timestamp, const uint8_t* data, uint8_t len, uint8_t* reply) override { return 0; }
  // ---- repeater test ----
  uint8_t rpt_kind = 0;        // what we wait for: 1 ping, 2 login, 3 status, 4 command
  uint32_t rpt_tag = 0, rpt_auth = 0, rpt_t0 = 0, rpt_deadline = 0;
  // How long we wait and when we send again follows the MeshCore One app (read from its source): one budget per request, inside it the same request goes out again
  uint32_t rpt_end = 0, rpt_next = 0, rpt_gap = 0;   // end of the budget, moment of the next send, spacing between sends (ms)
  uint8_t rpt_sends = 0, rpt_route = 0;              // sends so far, route of the first send (flood or direct)
  uint32_t rpt_tags[8];                              // the tag of every send: an answer to an earlier send still counts
  uint8_t rpt_ntags = 0;
  bool rptTagOk(uint32_t tg) const {
    if (tg == rpt_tag) return true;
    for (uint8_t i = 0; i < rpt_ntags; i++) if (rpt_tags[i] == tg) return true;
    return false;
  }
  uint8_t rpt_ckey[32];        // the repeater contact we added ourselves (only one at a time)
  bool rpt_has_contact = false;
  static const char* rptRole(uint8_t perm) {
    switch (perm & 3) { case 3: return "beheerder"; case 2: return "lezen en schrijven"; case 1: return "alleen lezen"; default: return "gast"; }
  }
  void onContactResponse(const ContactInfo& contact, const uint8_t* data, uint8_t len) override {
    if (!rpt_wait || memcmp(contact.id.pub_key, rpt_key, 32) != 0) return;
    crumb(5);   // an answer is being handled
    if (rpt_kind == 2 && len >= 8 && data[4] == RESP_SERVER_LOGIN_OK) {
      rpt_wait = 0;
      rpt_logged = true;
      rpt_retried = 0;            // logged in: a lost request after this gets its own second try
      memcpy(rpt_lkey, rpt_key, 32);
      rpt_role = data[7] & 3;
      rpt_fwl = len >= 13 ? data[12] : 0;
      if (rpt_chain) {            // status or neighbours were asked: now that we are in, ask for it
        rpt_req = rpt_chain;
        rpt_chain = 0;
        return;
      }
      rptSay("%s: ingelogd als %s (rechten %u), firmware-niveau %u\n", rpt_name, rptRole(data[7]), (unsigned)data[7], (unsigned)rpt_fwl);
      rpt_state = 2;
    } else if (rpt_kind == 5 && len >= 8) {
      uint32_t tg;
      memcpy(&tg, data, 4);
      if (!rptTagOk(tg)) return;
      rpt_wait = 0;
      uint16_t total, got;
      memcpy(&total, data + 4, 2);
      memcpy(&got, data + 6, 2);
      rpt_nb_total = total;
      for (uint16_t i = 0; i < got && rpt_nb_n < RPT_NB_MAX && 8 + (i + 1) * 9 <= len; i++) {
        const uint8_t* e = data + 8 + i * 9;
        memcpy(rpt_nb_id[rpt_nb_n], e, 4);
        memcpy(&rpt_nb_ago[rpt_nb_n], e + 4, 4);
        rpt_nb_snr[rpt_nb_n] = (int8_t)e[8];
        rpt_nb_n++;
      }
      String o = String(rpt_name) + ": buren " + String(rpt_nb_off + 1) + "-" + String(rpt_nb_off + rpt_nb_n) + " van " + String(total) + "\n";
      for (int i = 0; i < rpt_nb_n; i++) {
        char b[60];
        snprintf(b, sizeof(b), "%02x%02x%02x%02x  %.2f dB  %us\n", rpt_nb_id[i][0], rpt_nb_id[i][1], rpt_nb_id[i][2], rpt_nb_id[i][3], rpt_nb_snr[i] / 4.0f, (unsigned)rpt_nb_ago[i]);
        if (o.length() + strlen(b) < sizeof(rpt_out) - 1) o += b;
      }
      rptSay("%s", o.c_str());
      rpt_state = 2;
    } else if (rpt_kind == 3 && len >= 4) {
      uint32_t tg;
      memcpy(&tg, data, 4);
      if (!rptTagOk(tg)) return;
      rpt_wait = 0;
      if (len < 4 + sizeof(RptStats)) {
        char hex[100];
        int n = len > 40 ? 40 : len;
        for (int i = 0; i < n; i++) sprintf(&hex[i * 2], "%02x", data[i]);
        RPT_FAIL("%s: antwoord te kort (%u bytes): %s\n", rpt_name, (unsigned)len, hex);
        return;
      }
      RptStats st;
      memcpy(&st, data + 4, sizeof(st));
      rpt_stats = st;
      float txp = st.up_secs ? st.air_secs * 100.0f / st.up_secs : 0, rxp = st.up_secs ? st.rx_air_secs * 100.0f / st.up_secs : 0;
      rptSay("%s status:\nUptime: %us\nPackets received: %u\nPackets sent: %u\nSent (Direct): %u\nSent (Flood): %u\n"
             "Received (Direct): %u\nReceived (Flood): %u\nDuplicates: %u (Direct: %u, Flood: %u)\n"
             "TX airtime: %us (%.2f%%)\nRX airtime: %us (%.2f%%)\nPacket errors: %u\nOutbound queue: %u\n"
             "Noise floor: %d dBm\nBattery: %umV\nLast RSSI: %d dBm, SNR %.2f dB\n",
             rpt_name, (unsigned)st.up_secs, (unsigned)st.n_recv, (unsigned)st.n_sent, (unsigned)st.sent_direct, (unsigned)st.sent_flood,
             (unsigned)st.recv_direct, (unsigned)st.recv_flood, (unsigned)st.dup_direct + st.dup_flood, (unsigned)st.dup_direct, (unsigned)st.dup_flood,
             (unsigned)st.air_secs, txp, (unsigned)st.rx_air_secs, rxp, (unsigned)st.n_recv_errors, (unsigned)st.tx_queue,
             (int)st.noise_floor, (unsigned)st.batt_mv, (int)st.last_rssi, st.last_snr / 4.0f);
      rpt_state = 2;
    }
  }
  void onTraceRecv(mesh::Packet* packet, uint32_t tag, uint32_t auth_code, uint8_t flags, const uint8_t* path_snrs, const uint8_t* path_hashes, uint8_t path_len) override {
    if (!rpt_wait || rpt_kind != 1 || tag != rpt_tag) return;
    rpt_wait = 0;
    if ((path_len >> (flags & 3)) < 1) { RPT_FAIL("%s: ping kwam terug zonder hop\n", rpt_name); return; }
    rpt_snr_out = ((int8_t)path_snrs[0]) / 4.0f;
    rpt_snr_back = packet->getSNR();
    rpt_ms = millis() - rpt_t0;
    rpt_state = 2;
    rptSay("%s: direct bereik. SNR heen %.1f dB, terug %.1f dB, %u ms\n", rpt_name, ((int8_t)path_snrs[0]) / 4.0f, packet->getSNR(), (unsigned)(millis() - rpt_t0));
  }
  uint32_t calcFloodTimeoutMillisFor(uint32_t pkt_airtime_millis) const override { return 500 + 16.0f * pkt_airtime_millis; }
  // direct: every hop of the path needs time to send the message and, afterwards, to bring the ACK back (the same formula as the MeshCore apps use).
  // Before, the wait did not grow with the path, so on a 4-hop path the retry left while the ACK was still on its way: extra traffic and collisions.
  uint32_t calcDirectTimeoutMillisFor(uint32_t pkt_airtime_millis, uint8_t path_len) const override {
    uint8_t hops = (path_len == OUT_PATH_UNKNOWN) ? 0 : (path_len & 63);
    int32_t t = 500 + (int32_t)((pkt_airtime_millis * 6.0f + 250.0f) * (hops + 1)) + (path_len == OUT_PATH_UNKNOWN ? 0 : dm_ack_adj);
    return (uint32_t)(t < 500 ? 500 : t);
  }
  void onSendTimeout() override {}

  void onChannelMessageRecv(const mesh::GroupChannel& channel, mesh::Packet* pkt, uint32_t timestamp, const char* text) override {
    uint16_t tag = ((uint16_t)channel.secret[0] << 8) | channel.secret[1];
    // region: scoped flood packets carry a code; we can name it when it is our own scope or one on the watch list
    uint8_t rg = 0;
    if (pkt->hasTransportCodes()) {
      rg = 1;
      if (has_scope && scope_key.calcTransportCode(pkt) == pkt->transport_codes[0]) {
        rg = rgIndex(cur_scope);
      } else {
        char found[24];
        found[0] = 0;
        xSemaphoreTake(mtx, portMAX_DELAY);
        for (int i = 0; i < WATCH_MAX && !found[0]; i++) {
          if (!wrg[i].used) continue;
          TransportKey k;
          memcpy(k.key, wrg[i].key, 16);
          if (k.calcTransportCode(pkt) == pkt->transport_codes[0]) strcpy(found, wrg[i].name);
        }
        xSemaphoreGive(mtx);
        if (found[0]) rg = rgIndex(found);
      }
    }
    rxcLink(pkt, addMsg(getRTCClock()->getCurrentTime(), pkt->isRouteDirect() ? 0 : (pkt->path_len & 63), 0, text, pkt, tag, rg, pkt->hasTransportCodes() ? pkt->transport_codes[0] : 0));
    if (mentionsMe(text)) {   // which group was it? the one we have open, or one from the stored list
      char nm[32];
      nm[0] = 0;
      xSemaphoreTake(mtx, portMAX_DELAY);
      if (cur_channel[0] && tagOf(cur_channel) == tag) strncpy(nm, cur_channel, sizeof(nm) - 1);
      else for (int i = 0; i < store_n; i++) if (tagOf(store_names[i]) == tag) { strncpy(nm, store_names[i], sizeof(nm) - 1); break; }
      xSemaphoreGive(mtx);
      nm[sizeof(nm) - 1] = 0;
      if (nm[0]) { watchAt(nm); pushNote(nm, false, text); }
    }
  }

  bool getCADEnabled() const override { return cad_on; }

  // packet really left the radio -> "transmitted"
  void logTx(mesh::Packet* packet, int len) override {
    DLOG.printf("tx %dB\n", len);
    uint32_t id = findTrack(packet);
    if (id) {
      markMsg(id, 1, false, 0);
      retryTxDone(id);
    }
  }

  void logRxRaw(float snr, float rssi, const uint8_t raw[], int len) override {
    lora_snr = snr;
    lora_rssi = rssi;
    lora_rx_ms = millis() ? millis() : 1;
    rxRawAdd(snr, raw, len);   // only does something while the RX-log export is switched on
    DLOG.printf("rx %dB snr %.1f rssi %d\n", len, snr, (int)rssi);
    airAdd(_radio->getEstAirtimeFor(len));
  }

  // every received packet, before duplicate filtering: our own message coming back = a repeater forwarded it
  void logRx(mesh::Packet* packet, int len, float score) override {
    rxLogAdd(packet, len);
    uint32_t id = findTrack(packet);
    if (id) {
      markMsg(id, 2, true, packet->isRouteDirect() ? 0 : (packet->path_len & 63));
      echoAdd(id, packet);
      hopStat(packet, true);
    } else {
      rxcAdd(packet);
      watchRx(packet);
      hopStat(packet, false);
    }
  }

  // the region of a flooded private message, when we know its key (our own groups, the default region, or a region on the watch list)
  bool replyKeyFor(mesh::Packet* pkt) {
    uint16_t want = pkt->transport_codes[0];
    if (has_scope && scope_key.calcTransportCode(pkt) == want) { reply_key = scope_key; return true; }
    if (has_dscope && dscope_key.calcTransportCode(pkt) == want) { reply_key = dscope_key; return true; }
    bool hit = false;
    xSemaphoreTake(mtx, portMAX_DELAY);
    for (int i = 0; i < WATCH_MAX && !hit; i++) {
      if (!wrg[i].used) continue;
      TransportKey k;
      memcpy(k.key, wrg[i].key, 16);
      if (k.calcTransportCode(pkt) == want) { reply_key = k; hit = true; }
    }
    xSemaphoreGive(mtx);
    return hit;
  }
  // a private message that came by flood is answered (ACK, return path) in the same region, or without one when it had none
  void onPeerDataRecv(mesh::Packet* packet, uint8_t type, int sender_idx, const uint8_t* secret, uint8_t* data, size_t len) override {
    reply_ctx = false;
    if (type == PAYLOAD_TYPE_TXT_MSG && packet->isRouteFlood()) {
      if (!packet->hasTransportCodes() || packet->transport_codes[0] == 0) reply_mode = 1;
      else reply_mode = replyKeyFor(packet) ? 2 : 0;
      reply_ctx = true;
    }
    BaseChatMesh::onPeerDataRecv(packet, type, sender_idx, secret, data, len);
    reply_ctx = false;
  }

  // all outgoing flood traffic: path hash of 1, 2 (default) or 3 bytes, plus the region of the group (private messages: the default region) when configured
  void sendFloodScoped(const mesh::GroupChannel& channel, mesh::Packet* pkt, uint32_t delay_millis = 0) override {
    pkt->calculatePacketHash(last_hash);   // trackLast() ties this hash to the message
    floodOut(pkt, delay_millis, true);
  }
  void sendFloodScoped(const ContactInfo& recipient, mesh::Packet* pkt, uint32_t delay_millis = 0) override {
    floodOut(pkt, delay_millis, false);
  }
  // grp: a group message goes out with the region of its group, a private message with the default region
  void floodOut(mesh::Packet* pkt, uint32_t delay_millis, bool grp) {
    if (!grp && reply_ctx && reply_mode) {   // the answer to a private message goes back the way the message came: same region, or none
      if (reply_mode == 1) {
        sendFlood(pkt, delay_millis, path_hash_bytes);
      } else {
        uint16_t codes[2];
        codes[0] = reply_key.calcTransportCode(pkt);
        codes[1] = 0;
        sendFlood(pkt, codes, delay_millis, path_hash_bytes);
      }
      return;
    }
    if (grp ? has_scope : has_dscope) {
      uint16_t codes[2];
      codes[0] = (grp ? scope_key : dscope_key).calcTransportCode(pkt);
      codes[1] = 0;
      sendFlood(pkt, codes, delay_millis, path_hash_bytes);
    } else {
      sendFlood(pkt, delay_millis, path_hash_bytes);
    }
  }

  // private messages we sent and wait for an ack of (4 tries with a known path: 2 direct, then 2 by flood; 3 by flood without a path)
  struct DmOut { uint8_t used; uint8_t n; uint8_t base; uint8_t manual; uint8_t key[4]; uint32_t id; uint32_t ts; uint32_t deadline; uint32_t acks[4]; uint8_t max; char text[161]; };
  DmOut dm_out[DM_OUT_MAX];
  struct DmSeen { uint8_t key[4]; uint32_t ts; uint32_t h; };
  DmSeen dm_seen[8];   // the last private messages received, to drop repeated copies
  uint8_t dm_seen_next;

  // someone we wait for (a conversation without key) just sent an advert: keep its key
  void dmCatch(const ContactInfo& c) {
    bool hit = false;
    xSemaphoreTake(mtx, portMAX_DELAY);
    bool known = false;
    for (int i = 0; i < CONV_MAX; i++) if (convs[i].used && convs[i].has_key && memcmp(convs[i].key, c.id.pub_key, 32) == 0) known = true;
    for (int i = 0; i < CONV_MAX && !known && !hit; i++) {
      if (!convs[i].used || convs[i].has_key) continue;
      if (strcasecmp(convs[i].name, c.name) != 0) continue;
      memcpy(convs[i].key, c.id.pub_key, 32);
      convs[i].has_key = 1;
      hit = true;
    }
    xSemaphoreGive(mtx);
    if (hit) {
      convs_dirty = true;
      dmApplyContacts();
      refreshChannels();
    }
  }

public:
  MyMesh(mesh::Radio& radio, StdRNG& rng, mesh::RTCClock& rtc, SimpleMeshTables& tables)
    : BaseChatMesh(radio, *new ArduinoMillis(), rng, rtc, *new StaticPoolPacketManager(16), tables) {
    has_scope = false;
    has_dscope = false;
    reply_ctx = false;
    reply_mode = 0;
    sender_name[0] = 0;
    cur_channel[0] = 0;
    memset(tracks, 0, sizeof(tracks));
    memset(last_hash, 0, sizeof(last_hash));
    memset(dm_out, 0, sizeof(dm_out));
    memset(dm_seen, 0, sizeof(dm_seen));
    dm_seen_next = 0;
    track_next = 0;
  }

  // call right after sendText(): ties the packet just queued to a message id
  void trackLast(uint32_t msg_id) {
    memcpy(tracks[track_next].hash, last_hash, MAX_HASH_SIZE);
    tracks[track_next].msg_id = msg_id;
    track_next = (track_next + 1) % 16;
  }

  void begin(FILESYSTEM& fs, const WebPrefs& p) {
    BaseChatMesh::begin();

    // identity: generated once, kept in flash
    IdentityStore store(fs, "/identity");
    char legacy_name[32];
    if (!store.load("_main", self_id, legacy_name, sizeof(legacy_name))) {
      self_id = mesh::LocalIdentity(getRNG());
      int count = 0;
      while (count < 10 && (self_id.pub_key[0] == 0x00 || self_id.pub_key[0] == 0xFF)) {   // reserved hashes
        self_id = mesh::LocalIdentity(getRNG());
        count++;
      }
      store.save("_main", self_id);
    }

    applyChannel(p.channel, groupScope(p.channel).c_str(), p.scope);

    strncpy(sender_name, p.name, sizeof(sender_name) - 1);
  }

  // (re)configure the one channel and the region scope; can be done while running
  void applyChannel(const char* channel, const char* scope, const char* dscope) {
    ChannelDetails cd;
    memset(&cd, 0, sizeof(cd));
    strncpy(cd.name, channel, sizeof(cd.name) - 1);
    channelKey(channel, cd.channel.secret);
    setChannel(0, cd);
    strncpy(cur_channel, channel, sizeof(cur_channel) - 1);
    active_tag = tagOf(channel);

    // region scope: key = first 16 bytes of sha256("#region")
    has_scope = scope[0] != 0;
    strncpy(cur_scope, scope, sizeof(cur_scope) - 1);
    cur_scope[sizeof(cur_scope) - 1] = 0;
    if (has_scope) {
      char tmp[34];
      snprintf(tmp, sizeof(tmp), "#%s", scope);
      mesh::Utils::sha256(scope_key.key, 16, (const uint8_t*)tmp, strlen(tmp));
    }
    has_dscope = dscope[0] != 0;
    if (has_dscope) {
      char tmp[34];
      snprintf(tmp, sizeof(tmp), "#%s", dscope);
      mesh::Utils::sha256(dscope_key.key, 16, (const uint8_t*)tmp, strlen(tmp));
    }
    refreshChannels();
  }

  // slot 0 = the channel we send on, slots 1.. = favourites that are listened to in the background
  void refreshChannels() {
    uint16_t keep[STORE_MAX + 1 + CONV_MAX];
    uint8_t cls[STORE_MAX + 1 + CONV_MAX];
    int nk = 0;
    keep[nk] = active_tag;
    cls[nk] = 0;
    for (int i = 0; i < store_n; i++) if (strcmp(store_names[i], cur_channel) == 0 && store_fav[i]) cls[nk] = 1;
    nk++;
    int idx = 1;
    for (int i = 0; i < store_n && idx < MAX_GROUP_CHANNELS; i++) {
      if (strcmp(store_names[i], cur_channel) == 0) continue;
      ChannelDetails cd;
      memset(&cd, 0, sizeof(cd));
      strncpy(cd.name, store_names[i], sizeof(cd.name) - 1);
      channelKey(store_names[i], cd.channel.secret);
      setChannel(idx++, cd);
      keep[nk] = tagOf(store_names[i]);
      cls[nk] = store_fav[i] ? 1 : 0;
      nk++;
    }
    for (; idx < MAX_GROUP_CHANNELS; idx++) {
      ChannelDetails cd;
      memset(&cd, 0, sizeof(cd));
      setChannel(idx, cd);
    }
    uint8_t ck[CONV_MAX][32];
    int nc = 0;
    xSemaphoreTake(mtx, portMAX_DELAY);
    for (int i = 0; i < CONV_MAX; i++) if (convs[i].used && convs[i].has_key) memcpy(ck[nc++], convs[i].key, 32);
    xSemaphoreGive(mtx);
    for (int i = 0; i < nc; i++) { keep[nk] = dmTag(ck[i]); cls[nk] = 2; nk++; }   // private conversations: kept longest
    purgeExcept(keep, cls, nk);
  }

  const uint8_t* myPubKey() const { return self_id.pub_key; }

  // make the mesh know the people of our conversations (call after boot and after every change)
  void dmApplyContacts() {
    for (int i = 0; i < CONV_MAX; i++) {
      uint8_t key[32];
      char name[32];
      bool ok = false;
      xSemaphoreTake(mtx, portMAX_DELAY);
      if (convs[i].used && convs[i].has_key) { memcpy(key, convs[i].key, 32); memcpy(name, convs[i].name, 32); ok = true; }
      xSemaphoreGive(mtx);
      if (!ok) continue;
      ContactInfo* c = lookupContactByPubKey(key, 32);
      if (c) { strncpy(c->name, name, sizeof(c->name) - 1); continue; }
      ContactInfo ci;
      memset((void*)&ci, 0, sizeof(ci));   // all zero on purpose (as MeshCore does); the cast keeps the compiler quiet
      ci.id = mesh::Identity(key);
      strncpy(ci.name, name, sizeof(ci.name) - 1);
      ci.type = ADV_TYPE_CHAT;
      ci.out_path_len = OUT_PATH_UNKNOWN;
      ci.lastmod = getRTCClock()->getCurrentTime();
      addContact(ci);
    }
  }

  // forget the key of one person (the conversation itself is removed by the caller)
  void dmForget(const uint8_t* key) {
    ContactInfo* c = lookupContactByPubKey(key, 32);
    if (c) removeContact(*c);
    for (int i = 0; i < DM_OUT_MAX; i++) if (dm_out[i].used && memcmp(dm_out[i].key, key, 4) == 0) dm_out[i].used = 0;
  }

  // a flood does not know how far the other person is, so its wait is generic. When a route to this person was learned before (or an advert of him was heard), its length says
  // how long message and ACK need (the same formula as for a direct path): wait at least that long
  uint32_t floodWait(const uint8_t* key4, uint32_t est) {
    uint8_t h = 0;
    xSemaphoreTake(mtx, portMAX_DELAY);
    for (int i = 0; i < CONV_MAX; i++) {
      if (!convs[i].used || !convs[i].has_key || memcmp(convs[i].key, key4, 4) != 0) continue;
      h = conv_hops[i];
      if (!h) for (int j = 0; j < HEARD_MAX; j++) if (heard[j].used && memcmp(heard[j].key, convs[i].key, 32) == 0) { h = heard[j].hops + 1; break; }   // no route (after a restart, or never): the advert of this person says how far he is
      break;
    }
    xSemaphoreGive(mtx);
    if (!h || est < 500) return est;
    float t = (est - 500) / 16.0f;   // back to the air time (flood: 500 + 16 x air time)
    uint32_t e2 = 500 + (uint32_t)((t * 6.0f + 250.0f) * h);
    return e2 > est ? e2 : est;
  }
  // send a private message to the conversation with this key
  bool dmSend(const uint8_t* key, const char* text, uint32_t now, uint32_t reuse = 0) {
    uint16_t tag = dmTag(key);
    if (reuse) for (int i = 0; i < DM_OUT_MAX; i++) if (dm_out[i].used && dm_out[i].id == reuse) return false;   // still being sent: a second tap does nothing
    ContactInfo* c = lookupContactByPubKey(key, 32);
    if (!c) { addMsg(now, 0, 2, "(nog geen advert van deze persoon)", NULL, tag); return false; }
    int slot = -1;
    for (int i = 0; i < DM_OUT_MAX; i++) if (!dm_out[i].used) { slot = i; break; }
    if (slot < 0) {   // all busy: the oldest gives up
      slot = 0;
      for (int i = 1; i < DM_OUT_MAX; i++) if (dm_out[i].id < dm_out[slot].id) slot = i;
      msgRetryInfo(dm_out[slot].id, dm_out[slot].base + (dm_out[slot].n ? dm_out[slot].n - 1 : 0), 1);
    }
    uint32_t ack = 0, est = 0;
    uint8_t prev = 0;   // repeats so far: a repeat by hand goes on counting
    uint32_t old_ts = reuse ? msgReset(reuse, &prev) : 0;   // retry from the page: same bubble, same time stamp (the other side then sees it is a copy)
    if (old_ts) now = old_ts; else reuse = 0;
    bool had_path = c->out_path_len != OUT_PATH_UNKNOWN;
    if (reuse) c->out_path_len = OUT_PATH_UNKNOWN;   // by hand: the path let us down, so this one floods (and learns a new path)
    // a repeat by hand carries the next attempt number: the same time stamp with attempt 0 would be bit for bit the first packet,
    // and every repeater that heard that one drops it as a duplicate (attempts above 3 ride in an extra tail byte, older receivers ignore it)
    uint8_t att = reuse ? (prev < 250 ? prev + 1 : prev) : 0;
    int rc = sendMessage(*c, now, att, text, ack, est);
    if (rc == MSG_SEND_FAILED && att > 3) rc = sendMessage(*c, now, att & 3, text, ack, est);   // a text too long for the tail byte
    if (rc == MSG_SEND_FAILED) { if (reuse) msgRetryInfo(reuse, prev, 1); else addMsg(now, 0, 2, "(versturen mislukt, bericht te lang?)", NULL, tag); return false; }
    if (rc == MSG_SEND_SENT_FLOOD) est = floodWait(key, est);
    uint32_t id = reuse;
    if (!id) {
      char line[200];
      snprintf(line, sizeof(line), ": %s", text);   // without our name, see onMessageRecv
      id = addMsg(now, 0, 1, line, NULL, tag);
      markMsg(id, 1, false, 0);
    }
    DmOut& o = dm_out[slot];
    memset(&o, 0, sizeof(o));
    o.used = 1;
    o.n = 1;
    o.max = had_path && !reuse ? 4 : 3;   // with a path: 2 direct, then 2 by flood; without: 3 by flood
    if (reuse) { o.manual = 1; o.base = prev < 250 ? prev + 1 : prev; msgRetryInfo(id, o.base, 0); }   // by hand: 3 floods in all, each wait longer than the one before
    memcpy(o.key, key, 4);
    o.id = id;
    o.ts = now;
    o.acks[0] = ack;
    o.deadline = millis() + (uint32_t)((est + dm_wait_extra) * (o.manual ? 1.5f : 1.0f));
    strncpy(o.text, text, sizeof(o.text) - 1);
    return true;
  }

  // no ack in time: send again (4 tries with a known path: 2 direct, forget the path, 2 by flood; 3 by flood without), then give up
  void dmTick() {
    uint32_t t = millis();
    static uint32_t path_t = 0;
    if ((uint32_t)(t - path_t) > 1000) {   // copy the learned routes for the page (the contact list belongs to this thread)
      path_t = t;
      xSemaphoreTake(mtx, portMAX_DELAY);
      for (int i = 0; i < CONV_MAX; i++) {
        conv_path[i].ok = 0;
        if (!convs[i].used || !convs[i].has_key) { conv_hops[i] = 0; continue; }
        ContactInfo* c = lookupContactByPubKey(convs[i].key, 32);
        if (!c || c->out_path_len == OUT_PATH_UNKNOWN) continue;
        uint8_t pl = c->out_path_len;
        size_t nb = (size_t)(pl & 63) * ((pl >> 6) + 1);
        if (nb > sizeof(conv_path[i].b)) continue;
        memcpy(conv_path[i].b, c->out_path, nb);
        conv_path[i].len = pl;
        conv_path[i].ok = 1;
        conv_hops[i] = (pl & 63) + 1;
      }
      xSemaphoreGive(mtx);
    }
    for (int i = 0; i < DM_OUT_MAX; i++) {
      DmOut& o = dm_out[i];
      if (!o.used || (int32_t)(t - o.deadline) < 0) continue;
      ContactInfo* c = lookupContactByPubKey(o.key, 4);
      if (!c || o.n >= o.max) { msgRetryInfo(o.id, o.base + (o.n ? o.n - 1 : 0), 1); o.used = 0; continue; }
      if (o.n == 2) c->out_path_len = OUT_PATH_UNKNOWN;   // two tries on the path did not get through: it may be stale, flood from here on
      uint32_t ack = 0, est = 0;
      uint8_t att = o.base + o.n;   // by hand the numbering goes on after the earlier tries
      int rc = sendMessage(*c, o.ts, att, o.text, ack, est);
      if (rc == MSG_SEND_FAILED && att > 3) rc = sendMessage(*c, o.ts, att & 3, o.text, ack, est);
      if (rc == MSG_SEND_FAILED) { msgRetryInfo(o.id, o.base + o.n - 1, 1); o.used = 0; continue; }
      if (rc == MSG_SEND_SENT_FLOOD) est = floodWait(o.key, est);
      o.acks[o.n++] = ack;
      o.deadline = millis() + (uint32_t)((est + dm_wait_extra) * (o.manual ? 1.0f + 0.5f * o.n : 1.0f));   // by hand: 1.5x, 2x, 2.5x
      msgRetryInfo(o.id, o.base + o.n - 1, 0);
    }
  }

  // one send of a login, status, neighbours request or command (also used for the resends inside the budget)
  int rptSendReq(ContactInfo& c, uint8_t req, uint32_t& est) {
    int rc;
    if (req == 2) rc = sendLogin(c, rpt_arg, est);
    else if (req == 3) rc = sendRequest(c, (uint8_t)0x01, rpt_tag, est);   // REQ_TYPE_GET_STATUS
    else if (req == 5) {   // REQ_TYPE_GET_NEIGHBOURS: version 0, RPT_NB_PAGE per answer, from offset, strongest first, 4 bytes of each key, 4 random bytes
      uint8_t rq[11] = { 0x06, 0, RPT_NB_PAGE, (uint8_t)(rpt_nb_off & 255), (uint8_t)(rpt_nb_off >> 8), 2, 4, 0, 0, 0, 0 };
      getRNG()->random(rq + 7, 4);
      rc = sendRequest(c, rq, sizeof(rq), rpt_tag, est);
    }
    else rc = sendCommandData(c, getRTCClock()->getCurrentTimeUnique(), 0, TXT_TYPE_CLI_DATA, rpt_arg, est);
    if ((req == 3 || req == 5) && rc != MSG_SEND_FAILED && rpt_ntags < 8) rpt_tags[rpt_ntags++] = rpt_tag;
    return rc;
  }
  // total wait per request (ms): login 40 s over flood, over a path 5 s + 5 s per hop (or 2.5 x the radio estimate, whichever is more), at most 40 s;
  // status and neighbours 40 s; a command 10 s or 2 x the estimate, at most 40 s
  static uint32_t rptBudget(uint8_t kind, int rc, uint32_t est, uint8_t plen) {
    uint32_t hops = (plen == OUT_PATH_UNKNOWN) ? 0 : (plen & 63);
    uint32_t b;
    if (kind == 2) {
      if (rc == MSG_SEND_SENT_FLOOD) return 40000;
      b = est * 5 / 2;
      if (b < 5000 + 5000 * hops) b = 5000 + 5000 * hops;
    } else if (kind == 4) {
      b = est * 2;
      if (b < 10000) b = 10000;
    } else return 40000;
    return b > 40000 ? 40000 : b;
  }
  // spacing between two sends of the same request: login 1.25 x estimate (over flood at least 15 s), status and neighbours 2 x estimate (at least 1 s)
  static uint32_t rptGap(uint8_t kind, int rc, uint32_t est) {
    uint32_t g;
    if (kind == 2) {
      g = est * 5 / 4;
      uint32_t fl = (rc == MSG_SEND_SENT_FLOOD) ? 15000 : 1000;
      return g < fl ? fl : g;
    }
    g = est * 2;
    return g < 1000 ? 1000 : g;
  }

  // repeater test: take the request the console left, send it, and give up when no answer comes
  void rptTick() {
    uint32_t t = millis();
    if (rpt_wait && rpt_next && (int32_t)(t - rpt_next) >= 0) {   // time to send the same request again (login 2 sends; status and neighbours 2 over flood, over a path as often as fits)
      uint8_t maxs = (rpt_kind == 2 || rpt_route == MSG_SEND_SENT_FLOOD) ? 2 : 8;
      if (rpt_sends < maxs && (int32_t)(rpt_end - t) >= (int32_t)(rpt_gap / 2)) {   // enough time left to wait for an answer
        ContactInfo* c2 = lookupContactByPubKey(rpt_key, 32);
        uint32_t e2 = 0;
        if (c2 && rptSendReq(*c2, rpt_kind, e2) != MSG_SEND_FAILED) {
          rpt_sends++;
          if (rpt_sends >= maxs) {
            rpt_next = 0;
            if (rpt_kind != 2 && rpt_route == MSG_SEND_SENT_FLOOD && (int32_t)(rpt_deadline - (t + rpt_gap)) > 0) rpt_deadline = t + rpt_gap;   // last send over flood: wait one more spacing, then give up
          } else rpt_next = t + rpt_gap;
        } else rpt_next = t + rpt_gap;
      } else rpt_next = 0;
    }
    if (rpt_wait && (int32_t)(t - rpt_deadline) >= 0) {
      rpt_wait = 0;
      uint8_t ch = rpt_chain;
      ContactInfo* cc = lookupContactByPubKey(rpt_key, 32);
      bool had_path = cc && !rpt_via_set && cc->out_path_len != OUT_PATH_UNKNOWN;   // a learned path may be stale: forget it, the next send floods and learns a new one
      if (had_path) cc->out_path_len = OUT_PATH_UNKNOWN;
      rpt_chain = 0;
      bool again = !rpt_retried && had_path && (rpt_kind == 2 || rpt_kind == 3 || rpt_kind == 5);   // like the MeshCore One app: a request over a learned path that stays unanswered is tried once more over flood (a command is not repeated)
      if (rpt_kind == 2) rpt_logged = false;
      else if ((rpt_kind == 3 || rpt_kind == 5) && !again) {   // silent twice: the repeater may have forgotten us. Only now forget the login, a lost packet alone is no reason to log in again
        if (rpt_logged) rpt_lo = 1;
        rpt_logged = false;
      }
      if (again) {
        rpt_retried = 1;
        rpt_req = (rpt_kind == 2 && ch) ? ch : rpt_kind;
        uint32_t rnd;
        getRNG()->random((uint8_t*)&rnd, 4);
        rpt_hold = (t + 1000 + rnd % 2000) | 1;   // never 0: 0 means no pause
      } else {
        RPT_FAIL("%s: geen antwoord na %u s (%s)%s%s\n", rpt_name, (unsigned)((t - rpt_t0) / 1000), rpt_kind == 1 ? "ping" : rpt_kind == 2 ? "login" : rpt_kind == 3 ? "status" : rpt_kind == 5 ? "buren" : "opdracht",
                 rpt_lo ? ", uitgelogd" : "", ntp_ok ? "" : ", klok niet gesynchroniseerd");
      }
    }
    if (rpt_req && rpt_hold && (int32_t)(t - rpt_hold) < 0) return;   // a repeated request waits for its random pause
    rpt_hold = 0;
    uint8_t req = rpt_req;
    if (!req) return;
    rpt_req = 0;
    if ((req == 3 || req == 5) && !(rpt_logged && memcmp(rpt_lkey, rpt_key, 32) == 0)) { rpt_chain = req; req = 2; }   // status needs a login first (a guest login with a blank password also works)
    if (req == 4 && !(rpt_logged && rpt_role >= 2 && memcmp(rpt_lkey, rpt_key, 32) == 0)) { RPT_FAIL("%s: eerst inloggen als beheerder\n", rpt_name); return; }
    crumb(1);   // start of a repeater request
    ContactInfo* c = lookupContactByPubKey(rpt_key, 32);
    if (!c) {   // one repeater contact at a time: the old one goes
      if (rpt_has_contact) {
        ContactInfo* old = lookupContactByPubKey(rpt_ckey, 32);
        if (old) removeContact(*old);
        rpt_has_contact = false;
      }
      crumb(2);   // replacing the repeater contact
      ContactInfo ci;
      memset((void*)&ci, 0, sizeof(ci));   // all zero on purpose (as MeshCore does); the cast keeps the compiler quiet
      ci.id = mesh::Identity(rpt_key);
      strncpy(ci.name, rpt_name, sizeof(ci.name) - 1);
      ci.type = ADV_TYPE_REPEATER;
      ci.out_path_len = OUT_PATH_UNKNOWN;
      ci.lastmod = getRTCClock()->getCurrentTime();
      if (!addContact(ci)) { RPT_FAIL("%s: geen plek voor nog een contact\n", rpt_name); return; }
      c = lookupContactByPubKey(rpt_key, 32);
      if (!c) { RPT_FAIL("%s: contact niet gevonden\n", rpt_name); return; }
      memcpy(rpt_ckey, rpt_key, 32);
      rpt_has_contact = true;
      rpt_via_set = false;
    }
    if (rpt_via_n) { c->out_path_len = rpt_via_n; memcpy(c->out_path, rpt_via, rpt_via_n); rpt_via_set = true; }   // 1 byte per hop
    else if (rpt_via_set) { c->out_path_len = OUT_PATH_UNKNOWN; rpt_via_set = false; }   // back to automatic: flood once, the repeater answers with the path
    // otherwise the path the mesh learned stays: after the first answer every request goes direct (faster, less airtime)
    crumb(3);   // sending
    uint32_t est = 0;
    rpt_kind = req;
    rpt_t0 = t;
    if (req == 1) {
      getRNG()->random((uint8_t*)&rpt_tag, 4);
      getRNG()->random((uint8_t*)&rpt_auth, 4);
      mesh::Packet* pkt = createTrace(rpt_tag, rpt_auth, rpt_psz);
      if (!pkt) { RPT_FAIL("%s: geen pakket beschikbaar\n", rpt_name); return; }
      sendDirect(pkt, rpt_key, 1 << rpt_psz);
      est = 6000;
    } else {
      if ((req == 3 || req == 5) && !rpt_retried) rpt_ntags = 0;   // a new request: forget the tags of the previous one
      int rc = rptSendReq(*c, req, est);
      if (rc == MSG_SEND_FAILED) { RPT_FAIL("%s: versturen mislukt\n", rpt_name); return; }
      rpt_route = (uint8_t)rc;
      rpt_sends = 1;
      rpt_end = millis() + rptBudget(req, rc, est, c->out_path_len);
      rpt_gap = rptGap(req, rc, est);
      rpt_next = (req == 4) ? 0 : millis() + rpt_gap;   // a command is sent once
    }
    crumb(4);   // sent, waiting for the answer
    if (req == 1) { rpt_end = millis() + est + 4000; rpt_next = 0; }   // a ping: the time the radio gives plus a margin
    rpt_deadline = rpt_end;
    rpt_wait = 1;
  }

  // our own advert: lets others (who wait for it) pick up our key
  bool sendAdvert() {
    mesh::Packet* p = createSelfAdvert(sender_name);
    if (!p) return false;
    floodOut(p, 0, false);   // an advert goes out with the default region, like a private message
    return true;
  }

  // our own advert as hex text (the packet as it would go on air): the page puts meshcore:// in front, that is the contact link of the MeshCore apps
  bool makeCard(char* out, size_t cap) {
    mesh::Packet* p = createSelfAdvert(sender_name);
    if (!p) return false;
    p->header &= ~PH_ROUTE_MASK;   // a fresh packet has no route type yet (sendFlood sets it): write it as the apps do, a plain flood without transport codes
    p->header |= ROUTE_TYPE_FLOOD;
    p->setPathHashSizeAndCount(1, 0);
    uint8_t raw[256];
    uint8_t n = p->writeTo(raw);
    releasePacket(p);   // never sent: back to the pool
    if ((size_t)n * 2 + 1 > cap) return false;
    static const char hx[] = "0123456789abcdef";
    for (uint8_t i = 0; i < n; i++) { out[i * 2] = hx[raw[i] >> 4]; out[i * 2 + 1] = hx[raw[i] & 15]; }
    out[n * 2] = 0;
    return true;
  }

  // the private key (64 bytes): same format as the MeshCore apps use for their prv.key backup
  void exportPrv(uint8_t* out64) { self_id.writeTo(out64, 64); }

  void setSenderName(const char* n) {
    strncpy(sender_name, n, sizeof(sender_name) - 1);
    sender_name[sizeof(sender_name) - 1] = 0;
  }

  bool sendText(const char* text) {
    ChannelDetails cd;
    if (!getChannel(0, cd)) return false;
    return sendGroupMessage(getRTCClock()->getCurrentTime(), cd.channel, sender_name, text, strlen(text));
  }
};

StdRNG fast_rng;
SimpleMeshTables tables;
MyMesh the_mesh(radio_driver, fast_rng, rtc_clock, tables);

/* ------------------------------ WEB / WIFI ------------------------------ */

static AsyncWebServer server(80);
static bool ap_mode = false;
static bool fb_ap = false;   // emergency access point is on next to the (lost) wifi connection
static String net_list;     // JSON array of scanned SSIDs
static volatile uint8_t wifi_why = 0;   // why the saved wifi failed: 1 = network not seen, 2 = refused (nearly always the password), 3 = something else

// hand-over from the web task to loop()
static volatile bool pending_send = false;
static volatile uint32_t pending_resend = 0;   // own group message that the page wants to send again by hand (0 = none)
static uint32_t resend_last = 0;               // millis() of the last hand-made resend: at most one every 2 s
static char pending_text[161];
static uint32_t pending_browser_time = 0;
static volatile uint32_t pending_set_time = 0;   // the page found the node clock wrong while NTP does not work: set it (done in loop())
static volatile bool pending_save = false;
static WebPrefs pending_prefs;
static volatile uint32_t restart_at = 0;
static uint8_t pending_prv[64];            // identity to import (checked by the web handler, saved by loop())
static volatile bool pending_idimport = false;
static volatile bool pending_switch = false;
static volatile bool pending_key = false;   // a private channel key from the web page
static char pk_name[24];
static uint8_t pk_val[16];
static bool pk_remove = false;
static char sw_channel[32];
static char sw_scope[32];
static bool sw_set_channel = false, sw_set_scope = false, sw_set_def = false;
static char sw_for[24];   // the group a region is meant for; empty = the open group
static volatile uint32_t last_web = 0;   // last time a page polled us

// private messages: hand-over from the web task to loop()
static volatile bool pending_conv = false;   // add or remove a conversation
static uint8_t pc_op = 0;                    // 1 = add, 2 = remove
static char pc_name[32];
static uint8_t pc_key[32];
static bool pc_has_key = false;
static volatile bool pending_dm = false;     // a private message to send
static uint8_t pd_key[32];
static char pd_text[161];
static uint32_t pd_time = 0;
static uint32_t pd_mid = 0;   // retry of this own message (0 = a new message)
static volatile bool pending_adv = false;    // send our own advert
static volatile bool pending_card = false;   // make our own advert as text (contact link)
static volatile bool card_ready = false;     // card_hex holds a fresh one
static char card_hex[520];

// refuse the bigger answers when memory is nearly gone, instead of crashing
static bool denyHeap(AsyncWebServerRequest* r) {
  if (ESP.getFreeHeap() >= 30000) return false;
  r->send(503, "text/plain", "geheugen bijna vol");
  return true;
}
// an answer that the browser must never keep: an old one would show the wrong state, or a key
static void sendFresh(AsyncWebServerRequest* r, const char* type, const String& body) {
  AsyncWebServerResponse* resp = r->beginResponse(200, type, body);
  resp->addHeader("Cache-Control", "no-store");
  r->send(resp);
}

static String jsonEsc(const char* s) {
  String o;
  o.reserve(strlen(s) + 8);   // one allocation instead of a growing string (less heap fragmentation)
  for (; *s; s++) {
    unsigned char c = *s;
    if (c == '"' || c == '\\') { o += '\\'; o += (char)c; }
    else if (c < 0x20) { char b[8]; snprintf(b, sizeof(b), "\\u%04x", c); o += b; }
    else o += (char)c;
  }
  return o;
}

static String hexStr(const uint8_t* p, int n) {
  String s;
  s.reserve(n * 2 + 1);
  char b[4];
  for (int i = 0; i < n; i++) { snprintf(b, sizeof(b), "%02x", p[i]); s += b; }
  return s;
}

// JSON list of the repeaters we hold of a path (see pathKeep), names resolved from heard adverts. Call with mtx held.
static String pathJson(uint8_t plen, const uint8_t* path) {
  int hs = (plen >> 6) + 1;
  int cnt = pathHeld(plen);
  String j;
  j.reserve(4 + cnt * 54);
  j = "[";
  for (int i = 0; i < cnt; i++) {
    const uint8_t* h = path + i * hs;
    int matches = 0;
    const RepName* f = NULL;
    for (int k = 0; k < REP_MAX; k++) {
      if (reps[k].used && memcmp(reps[k].key, h, hs) == 0) { if (!f) f = &reps[k]; matches++; }
    }
    if (i) j += ",";
    j += "{\"h\":\"" + hexStr(h, hs) + "\"";
    if (f) j += ",\"n\":\"" + jsonEsc(f->name) + "\",\"a\":" + String(matches > 1 ? 1 : 0);
    j += "}";
  }
  return j + "]";
}

static String param(AsyncWebServerRequest* r, const char* name) {
  if (r->hasParam(name, true)) return r->getParam(name, true)->value();
  return String();
}

// Protection against other websites: a page on the internet could make your browser send commands to this node
// (or to its firmware upload). A request is refused when the browser says it comes from another site, or when its
// Origin is not this node itself. The Host name must also be this node (an IP address, mc7580.local or a name
// without dots): that stops "DNS rebinding", where another site pretends to be the node.
static bool crossSite(AsyncWebServerRequest* r) {
  String sf = r->header("Sec-Fetch-Site");
  if (sf == "cross-site" || sf == "same-site") return true;
  String h = r->host();
  if (!h.length()) h = r->header("Host");
  h.toLowerCase();
  String o = r->header("Origin");
  if (o.length()) {
    int p = o.indexOf("://");
    if (p >= 0) o = o.substring(p + 3);
    o.toLowerCase();
    if (h.length() && o != h) return true;
  }
  int c = h.indexOf(':');
  if (c >= 0) h = h.substring(0, c);
  if (!h.length() || h.charAt(0) == '[' || c == 0) return false;   // no name, or an IPv6 address
  bool ip = true;
  for (unsigned i = 0; i < h.length(); i++) if (!isDigit(h.charAt(i)) && h.charAt(i) != '.') ip = false;
  if (ip || h.indexOf('.') < 0 || h.endsWith(".local")) return false;
  return true;
}
static bool denyCross(AsyncWebServerRequest* r) {
  if (!crossSite(r)) return false;
  r->send(403, "text/plain", "verzoek van een andere website geweigerd");
  return true;
}
// the routes that show messages and conversations: only checked when "set crosssite on" (a host name with dots, like
// mc7580.fritz.box, is refused then; an IP address and mc7580.local always work)
static bool denyRead(AsyncWebServerRequest* r) { return cross_read && denyCross(r); }

static const char* wifiSec(wifi_auth_mode_t a) {
  switch (a) {
    case WIFI_AUTH_OPEN: return "open";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
    case WIFI_AUTH_WPA3_PSK: return "alleen WPA3";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2 zakelijk";
    default: return "onbekend";
  }
}
// also tells the log how the wanted network looks from here: that is where to start when connecting fails
static void scanNetworks() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(100);
  int n = WiFi.scanNetworks();
  net_list = "[";
  int added = 0;
  bool seen = false;
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i);
    if (prefs.ssid[0] && s == prefs.ssid) {
      seen = true;
      DLOG.printf("wifi: je netwerk is te horen: kanaal %d, %d dBm, beveiliging %s\n", (int)WiFi.channel(i), (int)WiFi.RSSI(i), wifiSec(WiFi.encryptionType(i)));
    }
    if (added >= 15) continue;
    if (s.length() == 0) continue;
    if (added++) net_list += ",";
    net_list += "\"" + jsonEsc(s.c_str()) + "\"";
  }
  net_list += "]";
  WiFi.scanDelete();
  if (prefs.ssid[0] && !seen) DLOG.printf("wifi: je netwerk is niet te horen op 2,4 GHz (%d andere wel)\n", n < 0 ? 0 : n);
  size_t pl = strlen(prefs.pass);
  if (pl && (prefs.pass[0] == ' ' || prefs.pass[pl - 1] == ' ')) DLOG.println("wifi: let op, het wachtwoord begint of eindigt met een spatie");
}

// Some routers and this chip do not agree on WPA3, or on protected management frames (PMF). So there are three ways to connect:
// 0 = the normal one (the chip picks the best security), 1 = WPA2 only (PMF off, and without PMF there is no WPA3), 2 = WPA2 only with less wifi power.
static uint8_t wifi_way = 0;
static volatile bool wifi_gone = false;   // the driver told that the attempt failed (or the connection broke)
static uint32_t wifi_go_at = 0;           // when the last attempt started
static const char* wifiWay() { return wifi_way == 0 ? "" : wifi_way == 1 ? " (alleen WPA2)" : " (alleen WPA2, minder zendvermogen)"; }

// start one attempt the way wifi_way says; does not wait for the result
static void wifiGo() {
  wifi_gone = false;
  wifi_go_at = millis();
  WiFi.setAutoReconnect(wifi_way == 0);   // the driver's own reconnect writes the settings again and so forgets "WPA2 only": then fbTick() does it
  if (wifi_way == 0) { WiFi.begin(prefs.ssid, prefs.pass); return; }
  WiFi.begin(prefs.ssid, prefs.pass, 0, NULL, false);   // only write the settings
  esp_wifi_disable_pmf_config(WIFI_IF_STA);             // has to come after the settings and before the start of the wifi
  esp_wifi_stop();
  esp_wifi_start();
  WiFi.setSleep(false);
  esp_wifi_set_max_tx_power(wifi_way == 2 ? 44 : 78);   // in 0.25 dBm: 11 dBm, or the normal 19.5
  esp_wifi_connect();
}

static bool wifiWait(uint32_t ms) {
  uint32_t t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < ms) {
    if (wifi_way && wifi_gone && millis() - wifi_go_at > 5000) { wifi_gone = false; wifi_go_at = millis(); esp_wifi_connect(); }
    delay(250);
  }
  return WiFi.status() == WL_CONNECTED;
}

static bool connectWifi() {
  if (!prefs.ssid[0]) return false;
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(host_name);
  WiFi.setSleep(false);   // no wifi power saving: the radio listens all the time, so the web page answers at once instead of waiting for the router's next beacon (about +20 mA; this node runs on USB power)
  WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);   // several access points with one name (mesh, pods): look at all of them and take the strongest, not the first one heard
  wifi_way = 0;
  wifiGo();
  return wifiWait(20000);
}

// Internet time. The system clock is also set at boot (a start date), by the phone and by a restored backup,
// so "the clock has a valid time" says nothing about NTP: only this callback does.
static volatile bool ntp_got = false;   // an NTP server answered; handled in loop()
// One server at a time, the next one at every attempt: so it is known who answered, and one silent server never holds up the others.
// The second one is the router itself: many routers (FRITZ!Box, for one) hand out the time at home, also where the internet time is blocked.
static char ntp_gw[16] = "";             // the router's address; SNTP keeps the pointer, so it has to stay
static uint8_t ntp_try = 0;              // which one is being asked now
static uint32_t ntp_at = 0;              // when that one was asked
static const char* ntpName(uint8_t i) {
  switch (i & 3) {
    case 0: return "ntppool1.time.nl";
    case 1: return ntp_gw[0] ? ntp_gw : "ntppool2.time.nl";
    case 2: return "nl.pool.ntp.org";
    default: return "ntppool2.time.nl";
  }
}
static void ntpStart() {
  IPAddress g = WiFi.gatewayIP();
  sntp_stop();                           // before the address may change
  if (g[0]) snprintf(ntp_gw, sizeof(ntp_gw), "%u.%u.%u.%u", g[0], g[1], g[2], g[3]);
  else ntp_gw[0] = 0;
  sntp_set_time_sync_notification_cb([](struct timeval*) { ntp_got = true; });
  configTime(0, 0, ntpName(ntp_try));
  ntp_at = millis();
}
static void ntpWhy(void*) {   // a task of its own: a failing DNS lookup takes seconds, and the radio must not wait for it
  IPAddress ip;
  if (WiFi.hostByName("ntppool1.time.nl", ip) != 1) DLOG.println("NTP: nog geen tijd: wifi verbonden, maar geen DNS (geen internet?)");
  else DLOG.println("NTP: nog geen tijd: DNS werkt, maar geen server antwoordt, ook de router niet (UDP 123 geblokkeerd?)");
  vTaskDelete(NULL);
}

// the wifi driver tells why a connection failed; the page turns it into a sentence (only while the node is on its own network), the log keeps it too
static volatile uint8_t wifi_code = 0;                     // the driver's own number, for the log
static volatile bool wifi_up = false, wifi_was = false;    // connected now / has been connected since the start
static const char* wifiReason(uint8_t c) {
  switch (c) {
    case 0: return "de router antwoordt niet";
    case WIFI_REASON_NO_AP_FOUND: return "netwerk niet gevonden (naam, afstand of alleen 5 GHz)";
    case WIFI_REASON_BEACON_TIMEOUT: return "de router is niet meer te horen";
    case WIFI_REASON_AUTH_EXPIRE: case WIFI_REASON_AUTH_FAIL: case WIFI_REASON_MIC_FAILURE:
    case WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT: case WIFI_REASON_HANDSHAKE_TIMEOUT: return "geweigerd door de router, meestal een fout wachtwoord";
    case WIFI_REASON_ASSOC_TOOMANY: return "er zitten al te veel apparaten op de router";
    case 210: case 211: return "de beveiliging past niet (zet de router op WPA2 of WPA2/WPA3)";
    case 212: return "het signaal is te zwak";
    default: return "de router verbrak de verbinding";
  }
}
static void wifiWhyInit() {
  WiFi.onEvent([](WiFiEvent_t e, WiFiEventInfo_t info) {
    uint8_t why = info.wifi_sta_disconnected.reason;
    if (why == WIFI_REASON_ASSOC_LEAVE || why == WIFI_REASON_AUTH_LEAVE) return;   // that was us
    if (why == WIFI_REASON_NO_AP_FOUND || why == WIFI_REASON_BEACON_TIMEOUT) wifi_why = 1;
    else if (why == WIFI_REASON_AUTH_EXPIRE || why == WIFI_REASON_AUTH_FAIL || why == WIFI_REASON_MIC_FAILURE ||
             why == WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT || why == WIFI_REASON_HANDSHAKE_TIMEOUT) wifi_why = 2;
    else if (!wifi_why) wifi_why = 3;
    wifi_code = why;
    wifi_gone = true;
    if (wifi_up) {   // only the moment it goes: the driver tries again every few seconds and says the same each time
      wifi_up = false;
      DLOG.printf("wifi: verbinding weg, %s (code %u)\n", wifiReason(why), why);
    }
  }, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  WiFi.onEvent([](WiFiEvent_t e, WiFiEventInfo_t info) {
    wifi_why = 0;
    if (wifi_was && !wifi_up) DLOG.println("wifi: weer verbonden");
    wifi_up = wifi_was = true;
  }, ARDUINO_EVENT_WIFI_STA_GOT_IP);
}

// the normal way did not work: try the other two. Not when the network was not heard at all, that is not about security.
static bool wifiOtherWays() {
  if (!prefs.ssid[0] || !prefs.pass[0] || wifi_code == WIFI_REASON_NO_AP_FOUND) return false;
  uint8_t code = wifi_code, why = wifi_why;   // what the normal way said is the best explanation, the others may give a misleading one
#if defined(CONFIG_ESP32_WIFI_ENABLE_WPA3_SAE) || defined(CONFIG_ESP_WIFI_ENABLE_WPA3_SAE)
  const char* w3 = "met WPA3";
#else
  const char* w3 = "zonder WPA3";
#endif
  DLOG.printf("wifi: gewoon verbinden lukt niet, %s (code %u, wifi-software %s, bewaard wachtwoord: %u tekens)\n", wifiReason(code), code, w3, (unsigned)strlen(prefs.pass));
  for (uint8_t w = 1; w <= 2; w++) {
    WiFi.setAutoReconnect(false);
    WiFi.disconnect(false, false);
    delay(200);
    wifi_way = w;
    DLOG.printf("wifi: nog een poging%s\n", wifiWay());
    wifiGo();
    if (wifiWait(15000)) return true;
  }
  wifi_way = 0;
  esp_wifi_set_max_tx_power(78);
  wifi_code = code;
  wifi_why = why;
  return false;
}

static void startWifi() {
  wifiWhyInit();
  if (connectWifi() || wifiOtherWays()) {
    wifi_ap_record_t ap;   // what the access point offers; with "WPA2/WPA3" the chip chose one of the two
    bool got = esp_wifi_sta_get_ap_info(&ap) == ESP_OK;
    DLOG.printf("wifi: verbonden%s, adres %s, signaal %d dBm, beveiliging %s, kanaal %d\n", wifiWay(), WiFi.localIP().toString().c_str(), (int)WiFi.RSSI(),
                got ? wifiSec(ap.authmode) : "onbekend", got ? ap.primary : 0);
    ntpStart();
    MDNS.begin(host_name);   // http://<host>.local
  } else {
    if (!prefs.ssid[0]) DLOG.println("wifi: nog niet ingesteld");
    else DLOG.printf("wifi: verbinden lukt niet, %s (code %u)\n", wifiReason(wifi_code), wifi_code);
    ap_mode = true;
    scanNetworks();
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID);   // open network, only meant for first-time setup
    DLOG.printf("wifi: eigen netwerk %s aan, open http://%s\n", AP_SSID, WiFi.softAPIP().toString().c_str());
  }
}

// ---- OLED (128x64, I2C): shows the wifi name and ip address after start, for as long as set (oled_secs) ----
#define OLED_ADDR   0x3C
#define OLED_RESET  21
#ifdef HELTEC_LORA_V4
  #define HW_TESTED false   // built from the MeshCore pin definitions, not tried on a real Heltec V4 yet
#else
  #define HW_TESTED true
#endif
#define OLED_VEXT   36          // the pin that powers the display (and other extras)
#define OLED_VEXT_ON  LOW       // LOW = on, on the V3 and on the V4
// how long the display stays on, in seconds (0 = always). A file of its own: a fixed marker and the value, low byte first
#define OLED_FILE   "/screen"
static const uint16_t OLED_CHOICES[] = {10, 30, 60, 300, 0};   // the page offers the same list (f_os)
static volatile uint16_t oled_secs = 30;
static bool oledSecsOk(long v) {
  for (uint16_t c : OLED_CHOICES) if (v == (long)c) return true;
  return false;
}
static bool oledSave() {
  uint8_t b[3] = {0x53, (uint8_t)(oled_secs & 0xFF), (uint8_t)(oled_secs >> 8)};
  return fileSave(OLED_FILE, b, sizeof(b));
}
static void oledLoad() {
  File f = SPIFFS.open(OLED_FILE, "r");
  if (!f) return;
  uint8_t b[3];
  if (f.read(b, sizeof(b)) == sizeof(b) && b[0] == 0x53) {
    uint16_t v = b[1] | (b[2] << 8);
    if (oledSecsOk(v)) oled_secs = v;
  }
  f.close();
}
static String oledSecsText() { return oled_secs ? String((unsigned)oled_secs) + " seconden" : String("altijd aan"); }
static Adafruit_SSD1306 oled(128, 64, &Wire, OLED_RESET);
static bool oled_on = false;
static bool oled_ready = false;           // wifi start-up has finished
static volatile bool oled_wake = false;   // asked from the console or the PRG button
static uint32_t oled_until = 0;
static String oled_key;

static void oledOn() {
  if (oled_on) return;
  pinMode(OLED_VEXT, OUTPUT);
  digitalWrite(OLED_VEXT, OLED_VEXT_ON);
  delay(50);
  Wire.setClock(400000);
  oled_on = oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR, true, false);
  oled_key = "";
}

static void oledOff() {
  if (!oled_on) return;
  oled.ssd1306_command(SSD1306_DISPLAYOFF);
#ifndef HELTEC_LORA_V4          // the V4 only puts the display to sleep and leaves this power on, as MeshCore does
  digitalWrite(OLED_VEXT, !OLED_VEXT_ON);
#endif
  oled_on = false;
}

static void oledText(int y, uint8_t size, const String& t) {
  oled.setTextSize(size);
  oled.setCursor(0, y);
  oled.print(t.substring(0, size == 1 ? 21 : 10));
}

static void oledDraw() {
  if (!oled_on) return;
  bool ap = ap_mode || fb_ap;
  bool conn = !ap && oled_ready && WiFi.status() == WL_CONNECTED;
  String ssid = ap ? String(fb_ap ? FB_SSID : AP_SSID) : String(prefs.ssid);
  String ip = ap ? WiFi.softAPIP().toString() : (conn ? WiFi.localIP().toString() : String(""));
  String key = String(ap ? "A" : conn ? "C" : "W") + ssid + ip;
  if (key == oled_key) return;   // nothing changed: do not touch the display
  oled_key = key;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oledText(0, 1, FIRMWARE_VER_TEXT);
  oledText(14, 1, ap ? "Kies dit wifi-netwerk" : conn ? "Verbonden met wifi" : "Verbinden met wifi...");
  oledText(26, ssid.length() <= 10 ? 2 : 1, ssid);
  if (ap) {
    oledText(48, 1, "http://" + ip);
  } else if (conn) {
    oledText(48, 1, ip);
    oledText(56, 1, String(host_name) + ".local");
  }
  oled.display();
}

static void oledInit() {
  oledOn();
  oled_until = millis() + oled_secs * 1000UL;
  pinMode(0, INPUT_PULLUP);   // PRG button wakes the display again
  if (oled_on) {
    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);
    oledText(0, 1, FIRMWARE_VER_TEXT);
    oledText(26, 2, "Starten...");
    oled.display();
  }
}

static void oledTick() {
  static uint32_t last = 0;
  if (millis() - last < 500) return;
  last = millis();
  if (oled_wake || digitalRead(0) == LOW) {
    oled_wake = false;
    oled_until = millis() + oled_secs * 1000UL;
    oledOn();
  }
  if (!oled_on) return;
  if (oled_secs && (int32_t)(millis() - oled_until) > 0) { oledOff(); return; }
  oledDraw();
}

static int msgCount() {
  int n = 0;
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < MAX_MSGS; i++) if (msgs[i].id) n++;
  xSemaphoreGive(mtx);
  return n;
}

// flash use: the firmware against its partition, and the file storage (settings, favourites, identity)
// The size of the firmware only changes with an update (and that restarts the node), and measuring it walks through the whole image: once is enough.
static uint32_t fwSize() { static const uint32_t n = ESP.getSketchSize(); return n; }
static int flashFwTenths() {
  uint32_t part = ESP.getFreeSketchSpace();            // size of the update partition
  return part ? (int)((uint64_t)fwSize() * 1000 / part) : 0;
}
static int flashFsTenths() {
  size_t tot = SPIFFS.totalBytes();
  return tot ? (int)((uint64_t)SPIFFS.usedBytes() * 1000 / tot) : 0;
}

/* ---- lock: when on, the node only lets people read and send messages; no settings, key export or update ----
   Console: "settings.lock on <password>" (first time sets the password), "unlock <password>" unlocks for 10 minutes,
   "settings.lock on" locks again at once, "settings.lock pw <new>", "settings.lock off". The password is stored as a hash only. */
#define LOCK_FILE   "/lock"
#define UNLOCK_SECS 600
static bool lock_on = false;
static uint8_t lock_hash[32];
static uint32_t unlock_until = 0;    // millis() until which the node is unlocked; 0 = not unlocked
static uint32_t lock_cool = 0;       // no new password attempt before this moment
// is that moment still to come? Only 3 s ahead counts: compared with the sign alone, an old value lies "in the future" again after 25 days
static bool cooling(uint32_t until) { uint32_t d = until - millis(); return d && d <= 3000; }
static void lockHash(const char* pw, uint8_t* out) {
  String s = String("dwst-lock:") + pw;
  mesh::Utils::sha256(out, 32, (const uint8_t*)s.c_str(), s.length());
}
static void loadLock() {
  File f = SPIFFS.open(LOCK_FILE, "r");
  if (f) {
    if (f.size() == 32 && f.read(lock_hash, 32) == 32) lock_on = true;
    f.close();
  }
}
static void saveLock() {
  if (!lock_on) { SPIFFS.remove(LOCK_FILE); return; }
  fileSave(LOCK_FILE, lock_hash, 32);
}
static bool isLocked() {
  if (!lock_on) return false;
  return !(unlock_until && (int32_t)(unlock_until - millis()) > 0);
}
// repeater admin passwords that the person chose to keep on the node: one line "<64 hex key> <password>" each, newest last, at most 8.
// They are only ever used by the node itself (login with s=1); they are never sent back to the page.
#define RPPW_FILE "/rppw"
#define RPPW_MAX  8
static bool hexKey64(const String& k) {
  if (k.length() != 64) return false;
  for (unsigned i = 0; i < 64; i++) if (!isxdigit((unsigned char)k[i])) return false;
  return true;
}
static String rpPwRead() {
  File f = SPIFFS.open(RPPW_FILE, "r");
  if (!f) return String();
  String t = f.readString();
  f.close();
  return t;
}
static bool rpPwGet(const String& k, String& pw) {
  String t = rpPwRead();
  int pos = 0;
  while (pos < (int)t.length()) {
    int e = t.indexOf('\n', pos);
    if (e < 0) e = t.length();
    if (e - pos > 65 && t[pos + 64] == ' ' && t.substring(pos, pos + 64).equalsIgnoreCase(k)) { pw = t.substring(pos + 65, e); return pw.length() > 0; }
    pos = e + 1;
  }
  return false;
}
static void rpPwPut(const String& k, const String& pw) {   // empty password = forget
  String t = rpPwRead(), out;
  int pos = 0, n = 0;
  while (pos < (int)t.length()) {
    int e = t.indexOf('\n', pos);
    if (e < 0) e = t.length();
    String line = t.substring(pos, e);
    pos = e + 1;
    if (line.length() > 65 && !line.substring(0, 64).equalsIgnoreCase(k)) { out += line; out += '\n'; n++; }
  }
  if (pw.length()) { out += k; out += ' '; out += pw; out += '\n'; n++; }
  while (n > RPPW_MAX) { out = out.substring(out.indexOf('\n') + 1); n--; }
  if (!out.length()) { SPIFFS.remove(RPPW_FILE); return; }
  fileSave(RPPW_FILE, out);
}

// a locked node refuses the request; an unlocked one stays unlocked as long as it is being used
static bool denyLocked(AsyncWebServerRequest* r) {
  if (isLocked()) { r->send(403, "text/plain", "vergrendeld: instellingen zijn niet te wijzigen"); return true; }
  if (lock_on) unlock_until = (millis() + UNLOCK_SECS * 1000UL) | 1;
  return false;
}
// a locked node still lets you switch between names it already knows; adding new ones stays behind the lock
static bool favsHas(const char* name) {
  File f = SPIFFS.open("/favs.json", "r");
  if (!f) return false;
  String v = f.readString();
  f.close();
  return v.indexOf(String("\"") + name + "\"") >= 0;
}
static bool channelKnown(const char* name) {
  if (strcmp(name, "public") == 0 || strcmp(name, prefs.channel) == 0) return true;
  bool ok = false;
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < store_n; i++)
    if (strcmp(store_names[i], name) == 0) ok = true;
  xSemaphoreGive(mtx);
  return ok;
}
static bool scopeKnown(const char* name) {
  return !name[0] || strcmp(name, "-") == 0 || strcmp(name, prefs.scope) == 0 || favsHas(name);
}
/* ---- login: when on, the page and its data need a password, once per phone ----
   Its own password (not the one of the lock). A phone that gives the right password gets a random 16-byte token
   in a cookie; the node remembers 4 tokens in flash. The lock button on the page removes the token again. */
#define LOGIN_FILE "/loginpw"            // the hash of the login password; the file existing = login on
#define SESS_FILE  "/sess"
static bool login_on = false;
static uint8_t login_hash[32];
static uint8_t sess[4][16];          // all zero = free slot
static uint8_t sess_next = 0;
static uint32_t login_cool = 0;      // no new password attempt before this moment
static bool lreset_open = false;     // the login password can be reset: the first five minutes after the power came back (see setup and loop), so not after a restart by itself
// never on the emergency network: that one is open to everybody, and after a power cut it is up in exactly those five minutes
static bool lresetOk() { return lreset_open && !fb_ap; }
static void loginHash(const char* pw, uint8_t* out) {
  String s = String("dwst-login:") + pw;
  mesh::Utils::sha256(out, 32, (const uint8_t*)s.c_str(), s.length());
}
// the keys count at once (they are in RAM); writing them takes a moment, so loop() does that after the answer has gone out
static volatile uint32_t sess_save_at = 0;
static void saveSess() { sess_save_at = (millis() + 400) | 1; }
static void sessTick() {
  if (!sess_save_at || (int32_t)(millis() - sess_save_at) < 0) return;
  sess_save_at = 0;
  if (login_on) fileSave(SESS_FILE, sess, sizeof(sess));
}
static void loadLogin() {
  File f = SPIFFS.open(LOGIN_FILE, "r");
  if (!f) return;
  if (f.size() == 32 && f.read(login_hash, 32) == 32) login_on = true;
  f.close();
  if (!login_on) return;
  f = SPIFFS.open(SESS_FILE, "r");
  if (f) { if (f.size() == sizeof(sess)) f.read(&sess[0][0], sizeof(sess)); f.close(); }
}
static void setLogin(bool on, const char* pw) {   // switching it signs every phone out
  login_on = on;
  memset(sess, 0, sizeof(sess));
  sess_next = 0;
  if (on) {
    loginHash(pw, login_hash);
    fileSave(LOGIN_FILE, login_hash, 32);
    saveSess();
  } else {
    memset(login_hash, 0, sizeof(login_hash));
    SPIFFS.remove(LOGIN_FILE);
    sess_save_at = 0;
    SPIFFS.remove(SESS_FILE);
  }
}
static bool cookieTok(AsyncWebServerRequest* r, uint8_t* out) {
  String c = r->header("Cookie");
  int p = c.indexOf("mc=");
  while (p > 0 && c[p - 1] != ' ' && c[p - 1] != ';') p = c.indexOf("mc=", p + 1);
  if (p < 0 || c.length() < (unsigned)p + 35) return false;
  for (int i = 0; i < 16; i++) {
    int a = hexVal(c[p + 3 + 2 * i]), b = hexVal(c[p + 4 + 2 * i]);
    if (a < 0 || b < 0) return false;
    out[i] = (uint8_t)(a * 16 + b);
  }
  return true;
}
static int sessFind(const uint8_t* t) {
  static const uint8_t zero[16] = {0};
  if (memcmp(t, zero, 16) == 0) return -1;
  for (int i = 0; i < 4; i++) {
    uint8_t d = 0;
    for (int k = 0; k < 16; k++) d |= sess[i][k] ^ t[k];
    if (d == 0) return i;
  }
  return -1;
}
static bool authOk(AsyncWebServerRequest* r) {
  if (!login_on) return true;
  uint8_t t[16];
  return cookieTok(r, t) && sessFind(t) >= 0;
}
static bool denyAuth(AsyncWebServerRequest* r) {
  if (authOk(r)) return false;
  r->send(401, "text/plain", "inloggen nodig");
  return true;
}
// a new phone: random token into a free slot (when all four are taken one of them goes) and into the cookie
static void sessIssue(AsyncWebServerResponse* resp) {
  uint8_t t[16];
  for (int i = 0; i < 16; i += 4) { uint32_t x = esp_random(); memcpy(t + i, &x, 4); }
  static const uint8_t zero[16] = {0};
  int at = -1;
  for (int i = 0; i < 4 && at < 0; i++) if (memcmp(sess[i], zero, 16) == 0) at = i;
  if (at < 0) { at = sess_next; sess_next = (sess_next + 1) & 3; }   // all four taken: they go in turn
  memcpy(sess[at], t, 16);
  saveSess();
  resp->addHeader("Set-Cookie", String("mc=") + hexStr(t, 16) + "; Path=/; Max-Age=315360000; HttpOnly; SameSite=Strict");
}
static bool otaGate(AsyncWebServerRequest* r) { return !isLocked() && !crossSite(r) && authOk(r); }
static bool lockPwOk(const String& pw) {
  String l = pw;
  l.toLowerCase();
  return pw.length() >= 3 && pw.length() <= 32 && l != "on" && l != "off" && l != "pw";
}
static String unlockCmd(String a) {
  a.trim();
  uint32_t now = millis();
  if (!a.length()) return "unlock <wachtwoord>\n";
  if (!lock_on) return "settings.lock staat uit\n";
  if (cooling(lock_cool)) return "even wachten voor een nieuwe poging\n";
  uint8_t h[32];
  lockHash(a.c_str(), h);
  if (memcmp(h, lock_hash, 32) == 0) {
    unlock_until = (now + UNLOCK_SECS * 1000UL) | 1;
    return "ontgrendeld voor 10 minuten, daarna weer vergrendeld\n";
  }
  lock_cool = now + 3000;
  return "onjuist wachtwoord\n";
}

static String lockCmd(String a) {
  a.trim();
  String la = a;
  la.toLowerCase();
  char b[96];
  uint32_t now = millis();
  if (a.length() == 0) {
    if (!lock_on) return "settings.lock staat uit. Aanzetten: settings.lock on <wachtwoord>\n";
    if (isLocked()) return "vergrendeld. Ontgrendelen: unlock <wachtwoord>\n";
    snprintf(b, sizeof(b), "ontgrendeld, nog %u min; daarna weer vergrendeld. Helemaal uit: settings.lock off\n", (unsigned)((unlock_until - now) / 60000 + 1));
    return b;
  }
  if (la == "on" || la.startsWith("on ")) {
    String pw = la.length() > 3 ? a.substring(3) : String("");
    pw.trim();
    if (lock_on) {
      if (isLocked()) return "al vergrendeld\n";
      unlock_until = 0;
      return "vergrendeld\n";
    }
    if (!pw.length()) return "kies een wachtwoord: settings.lock on <wachtwoord>\n";
    if (!lockPwOk(pw)) return "wachtwoord: 3 tot 32 tekens, niet on, off of pw\n";
    lockHash(pw.c_str(), lock_hash);
    lock_on = true;
    unlock_until = 0;
    saveLock();
    return "vergrendeld. Ontgrendelen: unlock <wachtwoord>, uitzetten: settings.lock off\n";
  }
  if (la == "off") {
    if (!lock_on) return "settings.lock staat al uit\n";
    if (isLocked()) return "eerst ontgrendelen: unlock <wachtwoord>\n";
    lock_on = false;
    unlock_until = 0;
    memset(lock_hash, 0, sizeof(lock_hash));
    saveLock();
    return "settings.lock uit, wachtwoord gewist\n";
  }
  if (la.startsWith("pw ")) {
    String pw = a.substring(3);
    pw.trim();
    if (!lock_on) return "zet eerst settings.lock aan: settings.lock on <wachtwoord>\n";
    if (isLocked()) return "eerst ontgrendelen: unlock <wachtwoord>\n";
    if (!lockPwOk(pw)) return "wachtwoord: 3 tot 32 tekens, niet on, off of pw\n";
    lockHash(pw.c_str(), lock_hash);
    saveLock();
    return "wachtwoord gewijzigd\n";
  }
  return unlockCmd(a);   // "settings.lock <password>" still works too
}

// "rpt ...": talk to a repeater from the console (test of repeater management)
static String rptCmd(String a) {
  a.trim();
  if (isLocked()) return "vergrendeld: typ eerst unlock <wachtwoord>\n";
  if (!a.length()) {
    if (rpt_req || rpt_wait) return "wacht op antwoord, typ rpt over een paar seconden\n";
    String o;
    xSemaphoreTake(mtx, portMAX_DELAY);
    o = rpt_out[0] ? String(rpt_out) : String("nog niets gevraagd, probeer: rpt list\n");
    xSemaphoreGive(mtx);
    return o;
  }
  int sp = a.indexOf(' ');
  String sub = sp < 0 ? a : a.substring(0, sp);
  String rest = sp < 0 ? String("") : a.substring(sp + 1);
  rest.trim();
  sub.toLowerCase();
  if (sub == "list") {
    String o;
    char b[100];
    int n = 0;
    xSemaphoreTake(mtx, portMAX_DELAY);
    for (int i = 0; i < HEARD_MAX && n < 20; i++) {
      if (!heard[i].used || heard[i].type != ADV_TYPE_REPEATER) continue;
      uint32_t ago = (millis() - heard[i].at) / 60000;
      snprintf(b, sizeof(b), "%02x%02x%02x %s (%s, %u min)\n", heard[i].key[0], heard[i].key[1], heard[i].key[2], heard[i].name,
               heard[i].hops ? "via anderen" : "direct", (unsigned)ago);
      o += b;
      n++;
    }
    xSemaphoreGive(mtx);
    return n ? o + "gebruik de eerste 6 tekens: rpt ping 7f3a9c\n" : String("geen repeaters gehoord\n");
  }
  if (sub != "ping" && sub != "login" && sub != "status" && sub != "cmd" && sub != "nb") return "rpt list | rpt ping X [2] | rpt login X [ww] | rpt status X | rpt nb X | rpt cmd X opdracht | rpt\n";
  if (rpt_req || rpt_wait) return "er loopt nog een verzoek, wacht op het antwoord (rpt)\n";
  int sp2 = rest.indexOf(' ');
  String id = sp2 < 0 ? rest : rest.substring(0, sp2);
  String arg = sp2 < 0 ? String("") : rest.substring(sp2 + 1);
  arg.trim();
  id.toLowerCase();
  if (id.length() != 64 && (id.length() < 4 || id.length() > 8 || (id.length() & 1))) return "geef 4, 6 of 8 hex-tekens van de sleutel (zie rpt list), of de hele sleutel (64)\n";
  uint8_t want[32];
  int wn = id.length() / 2;
  for (int i = 0; i < wn; i++) {
    char h[3] = { id[i * 2], id[i * 2 + 1], 0 };
    char* e = NULL;
    long v = strtol(h, &e, 16);
    if (*e) return "de sleutel moet uit hex-tekens bestaan (0-9, a-f)\n";
    want[i] = (uint8_t)v;
  }
  int hit = -1, hits = 0;
  bool full = (wn == 32);   // the whole key: also fine when the repeater was not heard since the node started (the page remembers adverts, the node does not)
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < HEARD_MAX; i++) {
    if (heard[i].used && (full || heard[i].type == ADV_TYPE_REPEATER) && memcmp(heard[i].key, want, wn) == 0) { hit = i; hits++; }
  }
  if (full && hits == 0) {
    memcpy(rpt_key, want, 32);
    memset(rpt_name, 0, sizeof(rpt_name));
    snprintf(rpt_name, sizeof(rpt_name), "%02x%02x%02x%02x", want[0], want[1], want[2], want[3]);
    hits = 1;
  } else if (hits == 1) {
    memcpy(rpt_key, heard[hit].key, 32);
    memset(rpt_name, 0, sizeof(rpt_name));
    strncpy(rpt_name, heard[hit].name, sizeof(rpt_name) - 1);
  }
  xSemaphoreGive(mtx);
  if (hits == 0) return "die repeater is niet gehoord (rpt list)\n";
  if (hits > 1) return "meerdere repeaters passen, geef meer tekens\n";
  uint8_t req = sub == "ping" ? 1 : sub == "login" ? 2 : sub == "status" ? 3 : sub == "nb" ? 5 : 4;
  if (req == 4 && !arg.length()) return "welke opdracht? bijvoorbeeld: rpt cmd 7f3a9c ver\n";
  if (req == 1) rpt_psz = (arg == "2") ? 1 : 0;   // default: 1-byte hash, "2" = 2 bytes
  memset(rpt_arg, 0, sizeof(rpt_arg));
  if (req == 2 || req == 4) strncpy(rpt_arg, arg.c_str(), sizeof(rpt_arg) - 1);   // only the password or the command: this is also the password when status or neighbours log in first, and there it has to stay blank
  xSemaphoreTake(mtx, portMAX_DELAY);
  rpt_out[0] = 0;
  xSemaphoreGive(mtx);
  rpt_op = req;
  rpt_retried = 0;
  rpt_lo = 0;
  rpt_hold = 0;
  rpt_chain = 0;
  if (req == 5) { rpt_nb_n = 0; rpt_nb_total = 0; int nbo = arg.toInt(); rpt_nb_off = (nbo > 0 && nbo < 4000) ? nbo : 0; }   // arg = where to start (0 = the strongest)
  rpt_state = 1;
  rpt_req = req;
  return String("verstuurd naar ") + rpt_name + ", typ rpt voor het antwoord\n";
}

// the console's command line: short text answers
static String runCmd(String c) {
  c.trim();
  { String lw = c; lw.toLowerCase();
    if (lw == "rpt" || lw.startsWith("rpt ")) return rptCmd(c.length() > 3 ? c.substring(4) : String(""));
    if (lw == "dmack" || lw.startsWith("dmack ")) return dmTimeCmd(c.length() > 5 ? c.substring(6) : String(""), true);
    if (lw == "dmwacht" || lw.startsWith("dmwacht ")) return dmTimeCmd(c.length() > 7 ? c.substring(8) : String(""), false);
    if (lw == "settings.lock" || lw.startsWith("settings.lock ")) return lockCmd(c.length() > 13 ? c.substring(14) : String(""));
    if (lw == "unlock" || lw.startsWith("unlock ")) return unlockCmd(c.length() > 6 ? c.substring(7) : String("")); }
  c.toLowerCase();
  char b[200];
  String o;
  if (c == "help" || c == "?") {
    o =
      "MESHCORE\n"
      "dezelfde opdrachten als op een repeater\n"
      "  advert              eigen advert sturen\n"
      "  ver                 versie en bouwtijd\n"
      "  reboot              herstarten\n"
      "  get|set tx N        vermogen, -9 tot 22 dBm\n"
      "  get|set cad         on|off, eerst luisteren\n"
      "  get|set radio.rxgain\n"
      "                      on|off, radiochip\n"
#ifdef HELTEC_LORA_V4
      "  get|set radio.fem.rxgain\n"
      "                      on|off, versterker V4.3\n"
#endif
      "\n"
      "MC7580: OVERZICHT\n"
      "  status              alles in een keer\n"
      "  radio               radio en drukte\n"
      "  wifi                wifi-gegevens\n"
      "  msgs                aantal berichten\n"
      "  uptime              looptijd\n"
      "  cpu                 processorbelasting\n"
      "  heap                geheugen\n"
      "  flash               flashgebruik\n"
      "\n"
      "MC7580: INSTELLEN\n"
      "  get|set crosssite   on|off, lezen door\n"
      "                      andere websites\n"
      "  get|set screen      10|30|60|300 sec,\n"
      "                      0 = altijd aan\n"
      "  dmack [+/-ms]       wachttijd op een ACK\n"
      "  dmwacht [+/-ms]     extra wachttijd (1000)\n"
      "\n"
      "MC7580: SLOT\n"
      "  settings.lock       stand van het slot\n"
      "  settings.lock on <ww>\n"
      "                      vergrendelen\n"
      "  settings.lock pw <ww>\n"
      "                      nieuw wachtwoord\n"
      "  settings.lock off   slot uitzetten\n"
      "  unlock <ww>         10 min ontgrendelen\n"
      "\n"
      "MC7580: REPEATER OP AFSTAND\n"
      "  rpt                 stand en antwoord\n"
      "  rpt list            gehoorde repeaters\n"
      "  rpt ping X [2]      direct bereik\n"
      "  rpt login X [ww]    inloggen\n"
      "  rpt status X        status opvragen\n"
      "  rpt nb X [van]      buren, 6 per keer\n"
      "  rpt cmd X ..        opdracht sturen\n"
      "\n"
      "MC7580: CONSOLE\n"
      "  help                deze lijst\n"
      "  clear               scherm leegmaken\n"
      "  display             schermpje aanzetten\n"
      "  update              firmware-update\n"
      ;
  } else if (c == "advert") {
    pending_adv = true;   // loop() sends it
    o = "advert wordt verstuurd\n";
  } else if (c == "get" || c.startsWith("get ")) {
    String k = c.length() > 4 ? c.substring(4) : String("");
    k.trim();
    if (k == "cad") { snprintf(b, sizeof(b), "cad %s\n", cad_on ? "on" : "off"); o = b; }
    else if (k == "tx") { snprintf(b, sizeof(b), "tx %d dbm\n", (int)tx_dbm); o = b; }
    else if (k == "screen") o = "screen " + oledSecsText() + "\n";
    else if (k == "crosssite") { snprintf(b, sizeof(b), "crosssite %s\n", cross_read ? "on" : "off"); o = b; }
    else if (k == "radio.rxgain") { snprintf(b, sizeof(b), "radio.rxgain %s\n", rx_boost ? "on" : "off"); o = b; }
#ifdef HELTEC_LORA_V4
    else if (k == "radio.fem.rxgain") { o = board.femLnaControllable() ? (String("radio.fem.rxgain ") + (fem_rx ? "on" : "off") + "\n") : String("radio.fem.rxgain: deze V4 heeft geen schakelbare ontvangstversterker\n"); }
    else o = "get cad | get tx | get screen | get crosssite | get radio.rxgain | get radio.fem.rxgain\n";
#else
    else o = "get cad | get tx | get screen | get crosssite | get radio.rxgain\n";
#endif
  } else if (c.startsWith("set ") && isLocked()) {
    o = "vergrendeld: typ eerst unlock <wachtwoord>\n";
  } else if (c.startsWith("set ")) {
    String k = c.substring(4);
    k.trim();
    int sp = k.indexOf(' ');
    String key = sp < 0 ? k : k.substring(0, sp);
    String val = sp < 0 ? String("") : k.substring(sp + 1);
    val.trim();
    if (key == "cad" && (val == "on" || val == "1" || val == "off" || val == "0")) {
      cad_on = (val == "on" || val == "1");
      saveRadioX();
      snprintf(b, sizeof(b), "cad %s (bewaard)\n", cad_on ? "on" : "off");
      o = b;
    } else if (key == "crosssite" && (val == "on" || val == "1" || val == "off" || val == "0")) {
      cross_read = (val == "on" || val == "1");
      saveRadioX();
      snprintf(b, sizeof(b), "crosssite %s (bewaard)\n", cross_read ? "on" : "off");
      o = b;
    } else if (key == "screen" && val.length()) {
      char* endp = NULL;
      long v = strtol(val.c_str(), &endp, 10);
      if (endp == val.c_str() || *endp || !oledSecsOk(v)) o = "screen moet 10, 30, 60, 300 of 0 (altijd aan) zijn\n";
      else {
        oled_secs = (uint16_t)v;
        bool ok = oledSave();
        oled_wake = true;   // loop() turns the display on and starts counting
        o = "screen " + oledSecsText() + (ok ? " (bewaard)\n" : " (bewaren mislukt)\n");
      }
    } else if (key == "tx" && val.length()) {
      char* endp = NULL;
      long v = strtol(val.c_str(), &endp, 10);
      if (endp == val.c_str() || *endp) o = "tx moet een heel getal zijn, bijvoorbeeld set tx 14\n";
      else if (v < -9 || v > 22) o = "tx moet tussen -9 en 22 dbm liggen\n";
      else {
        tx_dbm = (int8_t)v;
        pending_tx = (int)v;
        saveRadioX();
        snprintf(b, sizeof(b), "tx %d dbm (bewaard)\n", (int)v);
        o = b;
      }
    } else if (key == "radio.rxgain" && (val == "on" || val == "1" || val == "off" || val == "0")) {
      rx_boost = (val == "on" || val == "1");
      pending_boost = rx_boost ? 1 : 0;
      saveRadioX();
      snprintf(b, sizeof(b), "radio.rxgain %s (bewaard)\n", rx_boost ? "on" : "off");
      o = b;
#ifdef HELTEC_LORA_V4
    } else if (key == "radio.fem.rxgain" && (val == "on" || val == "1" || val == "off" || val == "0")) {
      if (!board.femLnaControllable()) o = "radio.fem.rxgain: deze V4 heeft geen schakelbare ontvangstversterker\n";
      else {
        fem_rx = (val == "on" || val == "1");
        pending_fem = fem_rx ? 1 : 0;
        saveRadioX();
        snprintf(b, sizeof(b), "radio.fem.rxgain %s (bewaard)\n", fem_rx ? "on" : "off");
        o = b;
      }
    } else o = "set cad on|off | set tx -9..22 | set screen 10|30|60|300|0 | set crosssite on|off | set radio.rxgain on|off | set radio.fem.rxgain on|off\n";
#else
    } else o = "set cad on|off | set tx -9..22 | set screen 10|30|60|300|0 | set crosssite on|off | set radio.rxgain on|off\n";
#endif
  } else if (c == "ver" || c == "version") {   // ver: the name MeshCore uses
    snprintf(b, sizeof(b), "%s commit %s, gebouwd %lu (unix)\n", FIRMWARE_VER_TEXT, GIT_COMMIT, (unsigned long)BUILD_EPOCH);
    o = b;
  } else if (c == "display") {
    oled_wake = true;
    o = "scherm gaat aan (" + oledSecsText() + ")\n";
  } else if (c == "uptime") {
    unsigned u = upSecs();
    snprintf(b, sizeof(b), "%ud %02uh %02um %02us\n", u / 86400, (u / 3600) % 24, (u / 60) % 60, u % 60);
    o = b;
  } else if (c == "heap") {
    snprintf(b, sizeof(b), "heap vrij %u van %u, laagste ooit %u, grootste blok %u\n", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getHeapSize(),
             (unsigned)ESP.getMinFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
    o = b;
  } else if (c == "flash") {
    snprintf(b, sizeof(b), "firmware %u van %u KB (%.1f%%), opslag %u van %u KB (%.1f%%)\n", (unsigned)(fwSize() / 1024),
             (unsigned)(ESP.getFreeSketchSpace() / 1024), flashFwTenths() / 10.0f, (unsigned)(SPIFFS.usedBytes() / 1024),
             (unsigned)(SPIFFS.totalBytes() / 1024), flashFsTenths() / 10.0f);
    o = b;
  } else if (c == "cpu") {
    snprintf(b, sizeof(b), "cpu 1m %.0f%% 5m %.0f%% 15m %.0f%% | kern0 %.0f%% kern1 %.0f%%\n", cpu_avg[0], cpu_avg[1], cpu_avg[2], cpu_core[0], cpu_core[1]);
    o = b;
  } else if (c == "wifi") {
    bool a = ap_mode || fb_ap;
    snprintf(b, sizeof(b), "%s ssid %s ip %s rssi %d\n", fb_ap ? "noodnetwerk" : ap_mode ? "access point" : "station", fb_ap ? FB_SSID : ap_mode ? AP_SSID : prefs.ssid,
             (a ? WiFi.softAPIP() : WiFi.localIP()).toString().c_str(), a ? 0 : (int)WiFi.RSSI());
    o = b;
  } else if (c == "radio") {
    snprintf(b, sizeof(b), "%.3f MHz SF%u BW%.1f CR%u, tx %d dbm, cad %s, drukte %.1f%%, laatste rssi %d snr %.1f\n", prefs.freq, (unsigned)prefs.sf, prefs.bw,
             (unsigned)prefs.cr, (int)tx_dbm, cad_on ? "on" : "off", airLoadTenths() / 10.0f, (int)lora_rssi, lora_snr);
    o = b;
  } else if (c == "msgs") {
    snprintf(b, sizeof(b), "%d van %d berichten in het geheugen\n", msgCount(), MAX_MSGS);
    o = b;
  } else if (c == "status") {
    snprintf(b, sizeof(b), "%s %s | groep %s scope %s\n", FIRMWARE_VER_TEXT, GIT_COMMIT, prefs.channel, groupScope(prefs.channel).length() ? groupScope(prefs.channel).c_str() : "(geen)");
    o = b;
    o += runCmd("settings.lock") + runCmd("radio") + runCmd("wifi") + runCmd("cpu") + runCmd("heap") + runCmd("flash") + runCmd("msgs");
    snprintf(b, sizeof(b), "klok %s\n", ntp_ok ? "ntp" : "niet gesynchroniseerd");
    o += b;
  } else if (c == "reboot" && isLocked()) {
    o = "vergrendeld: typ eerst unlock <wachtwoord>\n";
  } else if (c == "reboot") {
    restart_at = millis() + 1000;
    o = "herstart over 1 seconde\n";
  } else if (c.length()) {
    o = "onbekende opdracht, typ help\n";
  }
  return o;
}

// changes with every build, so a new firmware always brings its new page
static const char PAGE_ETAG[] = "\"" __DATE__ " " __TIME__ "\"";
static void setupWeb() {
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* r) {
    DLOG.println("web: pagina geopend");
    if (r->header("If-None-Match") == PAGE_ETAG) { r->send(304); return; }   // the browser has this version already
    AsyncWebServerResponse* resp = r->beginResponse(200, "text/html", WEB_PAGE_GZ, WEB_PAGE_GZ_LEN);
    resp->addHeader("Content-Encoding", "gzip");
    resp->addHeader("Vary", "Accept-Encoding");
    resp->addHeader("Cache-Control", "no-cache");
    resp->addHeader("ETag", PAGE_ETAG);
    r->send(resp);
  });

  // home-screen icon (iPhone looks for these names by itself)
  auto icon = [](AsyncWebServerRequest* r) {
    AsyncWebServerResponse* resp = r->beginResponse(200, "image/png", ICON_PNG, sizeof(ICON_PNG));
    resp->addHeader("Cache-Control", "public, max-age=86400");
    r->send(resp);
  };
  server.on("/icon.png", HTTP_GET, icon);
  server.on("/apple-touch-icon.png", HTTP_GET, icon);
  server.on("/apple-touch-icon-precomposed.png", HTTP_GET, icon);
  server.on("/favicon.ico", HTTP_GET, icon);

  server.on("/ping", HTTP_GET, [](AsyncWebServerRequest* r) {
    r->send(200, "text/plain", "MC7580 ok");
  });

  // login: /api/auth says whether it is needed, /api/login checks the password and gives the phone its cookie,
  // /api/logout removes it, /api/loginset switches login on (password twice) or off
  server.on("/api/auth", HTTP_GET, [](AsyncWebServerRequest* r) {
    r->send(200, "application/json", String("{\"li\":") + (login_on ? "true" : "false") + ",\"ok\":" + (authOk(r) ? "true" : "false") + ",\"rs\":" + (lresetOk() ? "true" : "false") + "}");
  });
  server.on("/api/login", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyCross(r)) return;
    if (!login_on) { r->send(200, "text/plain", "inloggen staat uit"); return; }
    uint32_t now = millis();
    if (cooling(login_cool)) { r->send(429, "text/plain", "even wachten voor een nieuwe poging"); return; }
    uint8_t h[32];
    loginHash(param(r, "pw").c_str(), h);
    if (memcmp(h, login_hash, 32) != 0) { login_cool = now + 3000; r->send(403, "text/plain", "onjuist wachtwoord"); return; }
    AsyncWebServerResponse* resp = r->beginResponse(200, "text/plain", "ok");
    sessIssue(resp);
    r->send(resp);
  });
  server.on("/api/logout", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyCross(r)) return;
    uint8_t t[16];
    if (cookieTok(r, t)) {
      int i = sessFind(t);
      if (i >= 0) { memset(sess[i], 0, 16); saveSess(); }
    }
    AsyncWebServerResponse* resp = r->beginResponse(200, "text/plain", "ok");
    resp->addHeader("Set-Cookie", "mc=; Path=/; Max-Age=0; HttpOnly; SameSite=Strict");
    r->send(resp);
  });
  server.on("/api/loginset", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyCross(r)) return;
    if (denyAuth(r)) return;
    if (denyLocked(r)) return;   // a setting like the others: else anybody on the wifi could lock the owner out of a locked node
    if (param(r, "on") != "1") {
      setLogin(false, "");
      r->send(200, "text/plain", "inlogwachtwoord staat uit");
      return;
    }
    String pw = param(r, "pw"), pw2 = param(r, "pw2");
    if (pw.length() < 3 || pw.length() > 32) { r->send(400, "text/plain", "wachtwoord: 3 tot 32 tekens"); return; }
    if (pw != pw2) { r->send(400, "text/plain", "de twee wachtwoorden zijn niet gelijk"); return; }
    setLogin(true, pw.c_str());
    AsyncWebServerResponse* resp = r->beginResponse(200, "text/plain", "inlogwachtwoord staat aan");
    sessIssue(resp);   // this phone stays signed in
    r->send(resp);
  });
  server.on("/api/lreset", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyCross(r)) return;
    if (!lresetOk()) { r->send(403, "text/plain", "nee"); return; }
    setLogin(false, "");
    r->send(200, "text/plain", "ok");
  });

  server.on("/api/log", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyHeap(r)) return;
    uint32_t after = r->hasParam("after") ? (uint32_t)strtoul(r->getParam("after")->value().c_str(), NULL, 10) : 0;
    const uint32_t MAXN = 3072;
    char* tmp = (char*)malloc(MAXN + 1);
    if (!tmp) { r->send(503, "text/plain", "geheugen bijna vol"); return; }
    uint32_t start, n;
    portENTER_CRITICAL(&log_mux);
    uint32_t total = log_total;
    start = after;
    if (start > total) start = total > LOG_SIZE ? total - LOG_SIZE : 0;      // node restarted: begin again at the oldest line
    if (total - start > LOG_SIZE) start = total - LOG_SIZE;                 // the part we missed was overwritten
    n = total - start;
    if (n > MAXN) n = MAXN;
    for (uint32_t i = 0; i < n; i++) tmp[i] = log_buf[(start + i) % LOG_SIZE];
    portEXIT_CRITICAL(&log_mux);
    tmp[n] = 0;
    for (uint32_t i = 0; i < n; i++) if (!tmp[i]) tmp[i] = ' ';
    String body(tmp);
    free(tmp);
    AsyncWebServerResponse* resp = r->beginResponse(200, "text/plain; charset=utf-8", body);
    resp->addHeader("X-Pos", String((unsigned long)(start + n)));
    resp->addHeader("Cache-Control", "no-store");
    r->send(resp);
  });

  // the RX log: packets received after number `after`, oldest first (at most the last RX_N)
  server.on("/api/rx", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyHeap(r)) return;
    uint32_t after = r->hasParam("after") ? strtoul(r->getParam("after")->value().c_str(), NULL, 10) : 0;
    AsyncResponseStream* out = r->beginResponseStream("application/json");
    xSemaphoreTake(mtx, portMAX_DELAY);
    uint32_t total = rx_seq;
    uint32_t oldest = total > RX_N ? total - RX_N : 0;      // records oldest+1 .. total are still in the ring
    uint32_t from = after > oldest ? after : oldest;
    out->printf("{\"n\":%u,\"p\":[", (unsigned)total);
    for (uint32_t s = from; s < total; s++) {
      const RxRec& x = rxlog[s % RX_N];
      if (s > from) out->print(",");
      out->printf("{\"q\":%u,\"t\":%u,\"n\":%u,\"r\":%u,\"y\":%u,\"s\":%d,\"l\":%u,\"c\":[%u,%u],\"a\":%u,\"b\":%u,\"h\":\"", (unsigned)x.seq, (unsigned)x.t,
                  (unsigned)x.len, x.route, x.ptype, (int)x.snr4, x.plen, x.tc0, x.tc1, x.pa, x.pb);
      out->print(hexStr(x.hash, MAX_HASH_SIZE));
      out->print("\",\"p\":\"");
      int pn = (x.plen & 63) * ((x.plen >> 6) + 1);
      if (pn > MAX_PATH_SIZE) pn = 0;
      out->print(hexStr(x.path, pn));
      out->print("\"}");
    }
    xSemaphoreGive(mtx);
    out->print("]}");
    r->send(out);
  });

  // raw received packets for the JSON export of the RX log (see rxRawAdd); at most 20 per answer, "more":1 = ask again
  server.on("/api/rxraw", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyHeap(r)) return;
    uint32_t after = r->hasParam("after") ? strtoul(r->getParam("after")->value().c_str(), NULL, 10) : 0;
    AsyncResponseStream* out = r->beginResponseStream("application/json");
    xSemaphoreTake(mtx, portMAX_DELAY);
    out->printf("{\"on\":%u,\"n\":%u,\"p\":[", rxraw ? 1u : 0u, (unsigned)raw_seq);
    int sent = 0;
    bool more = false;
    for (uint16_t i = 0; rxraw && i < raw_cnt; i++) {
      const RawRec& x = rawidx[(raw_first + i) % RXRAW_IDX];
      if (x.seq <= after) continue;
      if (sent >= 20) { more = true; break; }
      if (sent) out->print(",");
      out->printf("{\"q\":%u,\"t\":%u,\"s\":%d,\"w\":\"", (unsigned)x.seq, (unsigned)x.t, (int)x.snr4);
      out->print(hexStr(rxraw + x.off, x.len));
      out->print("\"}");
      sent++;
    }
    xSemaphoreGive(mtx);
    out->print(more ? "],\"more\":1}" : "],\"more\":0}");
    r->send(out);
  });

  server.on("/api/rxraw", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    bool on = param(r, "on").toInt() != 0;
    if (!rxRawSet(on)) { r->send(507, "text/plain", "te weinig geheugen vrij"); return; }
    r->send(200, "text/plain", on ? "aan" : "uit");
  });

  server.on("/api/hops", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    if (denyHeap(r)) return;
    AsyncResponseStream* out = r->beginResponseStream("application/json");
    xSemaphoreTake(mtx, portMAX_DELAY);
    out->printf("{\"d\":%u,\"h\":[", (unsigned)hs_direct);
    bool first = true;
    for (int i = 0; i < HS_MAX; i++) {
      const HopStat& e = hs_tab[i];
      if (!e.sz) continue;
      int matches = 0;
      const RepName* f = NULL;
      for (int k = 0; k < REP_MAX; k++)
        if (reps[k].used && memcmp(reps[k].key, e.h, e.sz) == 0) { if (!f) f = &reps[k]; matches++; }
      if (!first) out->print(",");
      first = false;
      out->printf("{\"h\":\"%s\",\"r\":%u,\"e\":%u,\"s\":%d", hexStr(e.h, e.sz).c_str(), e.heard, e.echo, (int)e.snr);
      if (f) out->printf(",\"n\":\"%s\",\"a\":%d", jsonEsc(f->name).c_str(), matches > 1 ? 1 : 0);
      if (f && matches == 1) out->printf(",\"k\":\"%s\"", hexStr(f->key, 4).c_str());   // the same repeater heard with a 1, 2 or 3 byte hash is one row
      out->print("}");
    }
    xSemaphoreGive(mtx);
    out->print("]}");
    r->send(out);
  });

  server.on("/api/hops", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    xSemaphoreTake(mtx, portMAX_DELAY);
    memset(hs_tab, 0, sizeof(hs_tab));
    hs_direct = 0;
    xSemaphoreGive(mtx);
    r->send(200, "text/plain", "ok\n");
  });

  server.on("/api/cmd", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (!r->hasParam("c", true)) { r->send(400, "text/plain", "geen opdracht\n"); return; }
    String c = r->getParam("c", true)->value();
    if (c.length() > 80) { r->send(400, "text/plain", "te lang\n"); return; }
    sendFresh(r, "text/plain; charset=utf-8", runCmd(c));
  });

  // repeater management for the page: POST asks (op = ping | login | status | cmd, k = key, a = password or command),
  // GET gives the state: st 0 nothing, 1 busy, 2 answer, 3 failed. Never waits: the answer is fetched by asking again.
  server.on("/api/rpt", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (!r->hasParam("op", true) || !r->hasParam("k", true)) { r->send(400, "text/plain", "onvolledig\n"); return; }
    String op = r->getParam("op", true)->value(), k = r->getParam("k", true)->value();
    String a = r->hasParam("a", true) ? r->getParam("a", true)->value() : String("");
    if (op == "login" && r->hasParam("s", true) && r->getParam("s", true)->value() == "1") {   // log in with the password kept on the node
      if (!hexKey64(k) || !rpPwGet(k, a)) { r->send(409, "application/json", "{\"err\":\"geen bewaard wachtwoord\"}"); return; }
    }
    if (op.length() > 6 || k.length() != 64 || a.length() > 80) { r->send(400, "text/plain", "ongeldig\n"); return; }
    if (!rpt_req && !rpt_wait) {   // optional route: v = 2, 4, 6 or 8 hex characters (1 to 4 repeaters), empty = automatic
      String v = r->hasParam("v", true) ? r->getParam("v", true)->value() : String("");
      uint8_t vn = 0, vb[4];
      bool vok = v.length() <= 8 && !(v.length() & 1);
      for (unsigned i = 0; vok && i < v.length(); i += 2) {
        char h[3] = { v[i], v[i + 1], 0 };
        char* e = NULL;
        long x = strtol(h, &e, 16);
        if (*e) vok = false; else vb[vn++] = (uint8_t)x;
      }
      if (!vok) { r->send(400, "text/plain", "ongeldige route\n"); return; }
      memcpy(rpt_via, vb, vn);
      rpt_via_n = vn;
    }
    String res = rptCmd(op + " " + k + (a.length() ? " " + a : String("")));
    AsyncWebServerResponse* resp;
    if (res.startsWith("verstuurd")) resp = r->beginResponse(200, "application/json", "{\"ok\":1}");
    else resp = r->beginResponse(409, "application/json", "{\"err\":\"" + jsonEsc(res.c_str()) + "\"}");
    resp->addHeader("Cache-Control", "no-store");
    r->send(resp);
  });

  server.on("/api/rptout", HTTP_POST, [](AsyncWebServerRequest* r) {   // forget the session at the repeater (the saved password stays)
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (rpt_req || rpt_wait) { r->send(409, "text/plain", "er loopt nog een verzoek\n"); return; }
    rpt_logged = false;
    r->send(200, "application/json", "{\"ok\":1}");
  });

  server.on("/api/rptpw", HTTP_POST, [](AsyncWebServerRequest* r) {   // keep (or forget, with an empty pw) a repeater password on the node
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    if (!r->hasParam("k", true)) { r->send(400, "text/plain", "onvolledig\n"); return; }
    String k = r->getParam("k", true)->value();
    String pw = r->hasParam("pw", true) ? r->getParam("pw", true)->value() : String("");
    if (!hexKey64(k) || pw.length() > 60 || pw.indexOf('\n') >= 0 || pw.indexOf('\r') >= 0) { r->send(400, "text/plain", "ongeldig\n"); return; }
    k.toLowerCase();
    rpPwPut(k, pw);
    r->send(200, "text/plain", "ok\n");
  });

  server.on("/api/rptpw", HTTP_GET, [](AsyncWebServerRequest* r) {   // which repeaters have a kept password (first 8 characters of the key), never the password
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    String t = rpPwRead(), j = "[";
    int pos = 0;
    while (pos < (int)t.length()) {
      int e = t.indexOf('\n', pos);
      if (e < 0) e = t.length();
      if (e - pos > 65) { if (j.length() > 1) j += ','; j += "\"" + t.substring(pos, pos + 8) + "\""; }
      pos = e + 1;
    }
    j += "]";
    sendFresh(r, "application/json", j);
  });

  server.on("/api/rpt", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    last_web = millis();
    char b[1200];
    uint8_t st = rpt_state, op = rpt_op;
    int n = snprintf(b, sizeof(b), "{\"st\":%u,\"op\":%u,\"k\":\"%s\"", st, op, hexStr(rpt_key, 4).c_str());
    if (rpt_logged) n += snprintf(b + n, sizeof(b) - n, ",\"lk\":\"%s\",\"lr\":%u", hexStr(rpt_lkey, 4).c_str(), rpt_role);   // the session the node really holds
    if (st == 2 && op == 1) n += snprintf(b + n, sizeof(b) - n, ",\"so\":%.1f,\"sb\":%.1f,\"ms\":%u", rpt_snr_out, rpt_snr_back, (unsigned)rpt_ms);
    if (st == 2 && op == 2) n += snprintf(b + n, sizeof(b) - n, ",\"role\":%u,\"fw\":%u", rpt_role, rpt_fwl);
    if (st == 2 && op == 3) {
      const RptStats& t = rpt_stats;
      n += snprintf(b + n, sizeof(b) - n, ",\"role\":%u,\"fw\":%u,\"s\":{\"up\":%u,\"mv\":%u,\"nf\":%d,\"q\":%u,\"rx\":%u,\"tx\":%u,\"sd\":%u,\"sf\":%u,\"rd\":%u,\"rf\":%u,\"dd\":%u,\"df\":%u,\"txa\":%u,\"rxa\":%u,\"er\":%u,\"ev\":%u,\"rssi\":%d,\"snr\":%.1f}",
        rpt_role, rpt_fwl, (unsigned)t.up_secs, (unsigned)t.batt_mv, (int)t.noise_floor, (unsigned)t.tx_queue, (unsigned)t.n_recv, (unsigned)t.n_sent,
        (unsigned)t.sent_direct, (unsigned)t.sent_flood, (unsigned)t.recv_direct, (unsigned)t.recv_flood, (unsigned)t.dup_direct, (unsigned)t.dup_flood,
        (unsigned)t.air_secs, (unsigned)t.rx_air_secs, (unsigned)t.n_recv_errors, (unsigned)t.err_events, (int)t.last_rssi, t.last_snr / 4.0f);
    }
    if (st == 2 && op == 4) {
      String e;
      xSemaphoreTake(mtx, portMAX_DELAY);
      e = String(rpt_txt);
      xSemaphoreGive(mtx);
      n += snprintf(b + n, sizeof(b) - n, ",\"txt\":\"%s\"", jsonEsc(e.c_str()).c_str());
    }
    if (st == 2 && op == 5) {
      n += snprintf(b + n, sizeof(b) - n, ",\"tot\":%u,\"off\":%u,\"nb\":[", (unsigned)rpt_nb_total, (unsigned)rpt_nb_off);
      for (int i = 0; i < rpt_nb_n && n < (int)sizeof(b) - 60; i++)
        n += snprintf(b + n, sizeof(b) - n, "%s[\"%02x%02x%02x%02x\",%u,%d]", i ? "," : "", rpt_nb_id[i][0], rpt_nb_id[i][1], rpt_nb_id[i][2], rpt_nb_id[i][3], (unsigned)rpt_nb_ago[i], (int)rpt_nb_snr[i]);
      n += snprintf(b + n, sizeof(b) - n, "]");
    }
    if (n > (int)sizeof(b) - 1) n = (int)sizeof(b) - 1;   // snprintf says what it would have written: keep sizeof(b)-n above zero
    if (st == 3) {
      n += snprintf(b + n, sizeof(b) - n, ",\"lo\":%u,\"ntp\":%s", (unsigned)rpt_lo, ntp_ok ? "true" : "false");
      String e;
      xSemaphoreTake(mtx, portMAX_DELAY);
      e = String(rpt_out);
      xSemaphoreGive(mtx);
      e.trim();
      n += snprintf(b + n, sizeof(b) - n, ",\"err\":\"%s\"", jsonEsc(e.substring(0, 120).c_str()).c_str());
    }
    if (n > (int)sizeof(b) - 1) n = (int)sizeof(b) - 1;
    snprintf(b + n, sizeof(b) - n, "}");
    sendFresh(r, "application/json", b);
  });

  server.on("/api/state", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    last_web = millis();
    char id[9];
    snprintf(id, sizeof(id), "%02x%02x%02x%02x", the_mesh.myPubKey()[0], the_mesh.myPubKey()[1], the_mesh.myPubKey()[2], the_mesh.myPubKey()[3]);
    String ip = (ap_mode || fb_ap) ? WiFi.softAPIP().toString() : WiFi.localIP().toString();
    String j;
    j.reserve(2200 + net_list.length());
    j += "{";
    j += "\"name\":\"" + jsonEsc(prefs.name) + "\",";
    j += "\"channel\":\"" + jsonEsc(prefs.channel) + "\",";
    xSemaphoreTake(mtx, portMAX_DELAY);
    j += "\"scope\":\"" + jsonEsc(groupScope(prefs.channel).c_str()) + "\",\"dscope\":\"" + jsonEsc(prefs.scope) + "\",\"gs\":{";
    for (int i = 0; i < gs_n; i++) { if (i) j += ","; j += "\"" + jsonEsc(gs_name[i]) + "\":\"" + jsonEsc(gs_scope[i]) + "\""; }
    j += "},";
    xSemaphoreGive(mtx);
    j += "\"freq\":" + String(prefs.freq, 3) + ",\"bw\":" + String(prefs.bw, 1) + ",";
    j += "\"sf\":" + String(prefs.sf) + ",\"cr\":" + String(prefs.cr) + ",";
    j += "\"ssid\":\"" + jsonEsc(prefs.ssid) + "\",\"host\":\"" + (strcmp(host_name, "mc7580") ? host_name : "") + "\",";
    j += "\"ap\":" + String(ap_mode ? "true" : "false") + ",";
    if ((ap_mode || fb_ap) && prefs.ssid[0]) j += "\"wf\":" + String(wifi_why ? (int)wifi_why : 3) + ",";
    j += "\"ntp\":" + String(ntp_ok ? "true" : "false") + ",";
    j += "\"t\":" + String((unsigned)rtc_clock.getCurrentTime()) + ",\"ld\":" + String(airLoadTenths()) + ",";
    j += "\"wr\":" + String((!ap_mode && WiFi.status() == WL_CONNECTED) ? WiFi.RSSI() : 0) + ",";
    if (lora_rx_ms) j += "\"lr\":" + String((int)lora_rssi) + ",\"ls\":" + String(lora_snr, 1) + ",\"la\":" + String((unsigned)((millis() - lora_rx_ms) / 1000)) + ",";
    j += "\"id\":\"" + String(id) + "\",\"ip\":\"" + ip + "\",";
    j += "\"ph\":" + String(path_hash_bytes) + ",";
    j += "\"os\":" + String((unsigned)oled_secs) + ",";   // display: seconds, 0 = always on
    j += "\"tx\":" + String((int)tx_dbm) + ",\"cad\":" + String(cad_on ? "true" : "false") + ",\"xs\":" + String(cross_read ? "true" : "false") + ",\"lo\":" + String(lock_on ? "true" : "false") + ",\"li\":" + String(login_on ? "true" : "false") + ",";
#ifdef HELTEC_LORA_V4
    if (board.femLnaControllable()) j += "\"fe\":" + String(fem_rx ? "true" : "false") + ",";   // only present when the board can switch its receive amplifier
#endif
    j += "\"ar\":" + String(retry_prefs.on ? "true" : "false") + ",\"lk\":" + String(isLocked() ? "true" : "false") + ",";
    j += "\"up\":" + String((unsigned)upSecs()) + ",";
    j += "\"gv\":\"" FIRMWARE_VER_TEXT "\",";
    j += "\"hw\":\"" + String(board.getManufacturerName()) + "\"" + (HW_TESTED ? "" : ",\"hwt\":0") + ",";   // which board this is; hwt:0 = not tested on this board
    j += "\"gc\":\"" GIT_COMMIT "\",\"gb\":" + String((unsigned long)BUILD_EPOCH) + ",";
    j += "\"ht\":" + String((unsigned)ESP.getHeapSize()) + ",\"hf\":" + String((unsigned)ESP.getFreeHeap()) + ",\"hm\":" + String((unsigned)ESP.getMinFreeHeap()) + ",";
    j += "\"c1\":" + String((int)(cpu_avg[0] * 10)) + ",\"c5\":" + String((int)(cpu_avg[1] * 10)) + ",\"c15\":" + String((int)(cpu_avg[2] * 10)) + ",\"fw\":" + String(flashFwTenths()) + ",\"fs\":" + String(flashFsTenths()) + ",\"fsk\":" + String((unsigned)(SPIFFS.usedBytes() / 1024)) + ",\"tc\":" + String((int)chip_t10) + ",\"bv\":" + String((int)bat_mv) + ",";
    j += "\"pk\":[";   // names of the private channels (never their keys)
    xSemaphoreTake(mtx, portMAX_DELAY);
    for (int i = 0; i < key_n; i++) { if (i) j += ","; j += "\"" + jsonEsc(key_name[i]) + "\""; }
    xSemaphoreGive(mtx);
    j += "],";
    j += "\"nets\":" + (net_list.length() ? net_list : String("[]"));
    j += "}";
    r->send(200, "application/json", j);
  });

  server.on("/api/messages", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    last_web = millis();
    if (denyHeap(r)) return;
    uint32_t after = 0;
    if (r->hasParam("after")) after = strtoul(r->getParam("after")->value().c_str(), NULL, 10);
    static uint8_t ord[MAX_MSGS];   // slots of one channel, oldest first (the web task is a single task)
    AsyncResponseStream* out = r->beginResponseStream("application/json");
    xSemaphoreTake(mtx, portMAX_DELAY);
    uint16_t tag = active_tag;
    if (r->hasParam("ch")) {
      String chv = r->getParam("ch")->value();
      if (chv.length() == 9 && chv[0] == '@') {   // a private conversation: "@" + 8 hex characters of the key
        char id8[9];
        bool okh = true;
        for (int i = 0; i < 8; i++) {
          int hv = hexVal(chv[1 + i]);
          if (hv < 0) okh = false;
          id8[i] = "0123456789abcdef"[hv < 0 ? 0 : hv];
        }
        id8[8] = 0;
        tag = okh ? dmTagId(id8) : 0;
      } else {
        char nm[32];
        normName(nm, sizeof(nm), chv, true);
        if (nm[0]) tag = tagOf(nm);
      }
    }
    int n = 0;
    for (int i = 0; i < MAX_MSGS; i++) if (msgs[i].id && msgs[i].ch == tag) ord[n++] = i;
    for (int a = 1; a < n; a++) {   // insertion sort on id
      uint8_t v = ord[a];
      uint32_t idv = msgs[v].id;
      int b = a - 1;
      while (b >= 0 && msgs[ord[b]].id > idv) { ord[b + 1] = ord[b]; b--; }
      ord[b + 1] = v;
    }
    int start = 0;
    while (start < n && msgs[ord[start]].id <= after) start++;
    // at most 50 messages per answer: keeps the buffer small and the lock short; the page asks again
    int cnt = n - start;
    bool more = false;
    if (cnt > 50) { cnt = 50; more = true; }
    uint32_t last = cnt ? msgs[ord[start + cnt - 1]].id : after;
    out->printf("{\"last\":%u,\"more\":%u,\"msgs\":[", (unsigned)last, more ? 1 : 0);
    for (int k = 0; k < cnt; k++) {
      ChatMsg& m = msgs[ord[start + k]];
      m.got = 1;
      if (k) out->print(",");
      out->printf("{\"i\":%u,\"t\":%u,\"h\":%u,\"k\":%u,\"s\":%u,\"n\":%u,\"r\":%u,\"f\":%u,\"x\":\"", (unsigned)m.id, (unsigned)m.ts, m.hops, m.kind, m.state, m.echo, m.retries, m.fail);
      out->print(jsonEsc(m.text));
      out->print("\"}");
    }
    // status updates for our own recent messages (already delivered to the page earlier)
    out->print("],\"upd\":[");
    bool comma = false;
    for (int k = (n > 30 ? n - 30 : 0); k < n; k++) {
      const ChatMsg& m = msgs[ord[k]];
      if (m.kind != 1) continue;
      if (comma) out->print(",");
      comma = true;
      out->printf("{\"i\":%u,\"s\":%u,\"n\":%u,\"r\":%u,\"f\":%u}", (unsigned)m.id, m.state, m.echo, m.retries, m.fail);
    }
    xSemaphoreGive(mtx);
    out->print("]}");
    r->send(out);
  });

  // details of one message: text, receive path (repeaters) or the repeated copies of our own message
  server.on("/api/msg", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    uint32_t id = r->hasParam("i") ? strtoul(r->getParam("i")->value().c_str(), NULL, 10) : 0;
    if (denyHeap(r)) return;
    String j;
    xSemaphoreTake(mtx, portMAX_DELAY);
    const ChatMsg* pm = slotOf(id);
    if (!pm) {
      xSemaphoreGive(mtx);
      r->send(404, "text/plain", "bericht niet meer beschikbaar");
      return;
    }
    const ChatMsg& m = *pm;
    const Copies* cp = NULL;   // own message: the repeated copies we heard back; received message: every copy that reached us
    if (m.kind == 1) {
      for (int i = 0; i < ECHO_N; i++) if (echoes[i].id == id) { cp = &echoes[i].c; break; }
    } else if (m.kind == 0) {
      for (int i = 0; i < RXC_N; i++) if (rxc[i].id == id && rxc[i].c.n) { cp = &rxc[i].c; break; }
    }
    int hops = pathHeld(m.plen);
    for (int k = 0; cp && k < cp->n; k++) hops += k < CP_PATH ? pathHeld(cp->e[k].plen) + 1 : 2;
    j.reserve(600 + hops * 54);   // one piece of memory: ten routes with names are about 5 kB, and a string that grows bit by bit leaves holes
    j += "{\"i\":" + String(m.id) + ",\"t\":" + String(m.ts) + ",\"k\":" + String(m.kind);
    j += ",\"s\":" + String(m.state) + ",\"n\":" + String(m.echo) + ",\"h\":" + String(m.hops);
    j += ",\"r\":" + String(m.retries) + ",\"f\":" + String(m.fail);
    j += ",\"snr\":" + String(m.snr / 4.0f, 1);
    String g;   // region: "" = no scope, "?" = a scope we cannot name
    if (m.rg == 1) g = "?";
    else if (m.rg >= 2 && m.rg < 10) g = jsonEsc(rg_tab[m.rg - 2]);
    j += ",\"g\":\"" + g + "\",\"c\":" + String(m.rc);
    j += ",\"x\":\"" + jsonEsc(m.text) + "\"";
    j += ",\"p\":" + pathJson(m.plen, m.path);
    j += ",\"e\":[";
    for (int k = 0; cp && k < cp->n; k++) {   // h = the real number of hops, l = only the last repeater is known
      bool lst = k >= CP_PATH;
      uint8_t pl = lst ? cp->x[k - CP_PATH].plen : cp->e[k].plen;
      int8_t snr = lst ? cp->x[k - CP_PATH].snr : cp->e[k].snr;
      if (k) j += ",";
      j += "{\"h\":" + String(pl & 63) + ",\"snr\":" + String(snr / 4.0f, 1);
      if (lst) j += ",\"l\":1,\"p\":" + pathJson(pathHeld(pl) ? (pl & 0xC0) | 1 : 0, cp->x[k - CP_PATH].h) + "}";
      else j += ",\"p\":" + pathJson(pl, cp->e[k].path) + "}";
    }
    j += "]}";
    xSemaphoreGive(mtx);
    r->send(200, "application/json", j);
  });

  // the public key alone (not secret): shown on the identity screen without touching the private key
  server.on("/api/id/pub", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    String j = "{\"pub\":\"" + hexStr(the_mesh.myPubKey(), 32) + "\"}";
    sendFresh(r, "application/json", j);
  });
  // identity: show the keys, or replace the identity with a backup (private key, 128 hex characters)
  server.on("/api/id/export", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    uint8_t prv[64];
    the_mesh.exportPrv(prv);
    String j = "{\"pub\":\"" + hexStr(the_mesh.myPubKey(), 32) + "\",\"prv\":\"" + hexStr(prv, 64) + "\"}";
    memset(prv, 0, sizeof(prv));
    sendFresh(r, "application/json", j);
  });
  server.on("/api/id/import", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    String k = param(r, "k");
    k.trim();
    k.replace(" ", "");
    k.replace("\n", "");
    k.replace("\r", "");
    if (k.length() != 128) { r->send(400, "text/plain", "een privésleutel heeft 128 hex-tekens"); return; }
    uint8_t prv[64];
    for (int i = 0; i < 64; i++) {
      int a = hexVal(k[2 * i]), b = hexVal(k[2 * i + 1]);
      if (a < 0 || b < 0) { r->send(400, "text/plain", "alleen hex-tekens (0-9, a-f)"); return; }
      prv[i] = (a << 4) | b;
    }
    if (!mesh::LocalIdentity::validatePrivateKey(prv)) { r->send(400, "text/plain", "geen geldige MeshCore-privésleutel"); return; }
    if (pending_idimport) { r->send(429, "text/plain", "bezig"); return; }
    memcpy(pending_prv, prv, 64);
    memset(prv, 0, sizeof(prv));
    pending_idimport = true;
    r->send(200, "text/plain", "ok");
  });

  // favourite channels to listen to and store in the background (comma separated)
  server.on("/api/store", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    String ch = param(r, "ch");
    if (ch.length() > 300) { r->send(400, "text/plain", "te lang"); return; }
    xSemaphoreTake(mtx, portMAX_DELAY);
    store_pending = ch;
    pending_store = true;
    xSemaphoreGive(mtx);
    r->send(200, "text/plain", "ok");
  });

  // switch channel and/or region scope on the fly (no restart)
  server.on("/api/switch", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    bool lk = isLocked();                       // locked: only names the node already knows
    if (!lk && lock_on) unlock_until = (millis() + UNLOCK_SECS * 1000UL) | 1;
    if (pending_switch) { r->send(429, "text/plain", "bezig"); return; }
    bool has_ch = r->hasParam("channel", true), has_sc = r->hasParam("scopeset", true), has_df = r->hasParam("defset", true);
    if (!has_ch && !has_sc && !has_df) { r->send(400, "text/plain", "niets te wisselen"); return; }
    sw_set_channel = false;
    sw_set_scope = false;
    sw_set_def = false;
    sw_for[0] = 0;
    if (has_ch) {
      normName(sw_channel, sizeof(sw_channel), param(r, "channel"), true);
      if (!sw_channel[0]) { r->send(400, "text/plain", "ongeldige groepsnaam"); return; }
      if (lk && !channelKnown(sw_channel)) { r->send(403, "text/plain", "vergrendeld: nieuwe groepen toevoegen kan niet"); return; }
      sw_set_channel = true;
    }
    if (has_sc || has_df) {   // scopeset: the region of a group (the open one, or the one named in "for"); defset: the default region
      normName(sw_scope, sizeof(sw_scope), param(r, "scope"), false);
      if (lk && !scopeKnown(sw_scope)) { sw_set_channel = false; r->send(403, "text/plain", "vergrendeld: nieuwe regio's toevoegen kan niet"); return; }
      if (has_df) sw_set_def = true;
      else {
        String f = param(r, "for");
        if (f.length()) {
          normName(sw_for, sizeof(sw_for), f, true);
          if (!sw_for[0] || (lk && !channelKnown(sw_for))) { sw_set_channel = false; sw_for[0] = 0; r->send(403, "text/plain", "ongeldige of onbekende groep"); return; }
        }
        sw_set_scope = true;
      }
    }
    pending_switch = true;
    r->send(200, "text/plain", "ok");
  });

  // private channels (the lock in the channel list): set, make or remove the key of a channel.
  // k = 32 hex characters, "new" (the node makes one) or empty (remove: the channel is open again). The answer is the key.
  server.on("/api/key", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    char nm[24];
    normName(nm, sizeof(nm), param(r, "ch"), true);
    if (!nm[0] || strcmp(nm, "public") == 0) { r->send(400, "text/plain", "ongeldige groepsnaam"); return; }
    String k = param(r, "k");
    k.trim();
    k.toLowerCase();
    uint8_t v[16];
    bool rm = (k.length() == 0);
    if (k == "new") {
      for (int i = 0; i < 16; i += 4) { uint32_t x = esp_random(); memcpy(v + i, &x, 4); }
    } else if (!rm) {
      if (k.length() != 32) { r->send(400, "text/plain", "een sleutel heeft 32 hex-tekens"); return; }
      for (int i = 0; i < 16; i++) {
        int a = hexVal(k[2 * i]), b = hexVal(k[2 * i + 1]);
        if (a < 0 || b < 0) { r->send(400, "text/plain", "alleen hex-tekens (0-9, a-f)"); return; }
        v[i] = (a << 4) | b;
      }
    }
    if (pending_key) { r->send(429, "text/plain", "bezig"); return; }
    if (!rm && keyFind(nm) < 0 && key_n >= KEY_MAX) { r->send(400, "text/plain", "maximaal 8 privégroepen"); return; }
    xSemaphoreTake(mtx, portMAX_DELAY);
    strcpy(pk_name, nm);
    memcpy(pk_val, v, 16);
    pk_remove = rm;
    pending_key = true;
    xSemaphoreGive(mtx);
    r->send(200, "text/plain", rm ? String("") : hexStr(v, 16));
    memset(v, 0, sizeof(v));
  });
  // the key of a private channel (empty answer: the channel is not private). A POST, so another website cannot read it.
  server.on("/api/keyget", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    char nm[24];
    normName(nm, sizeof(nm), param(r, "ch"), true);
    String out;
    xSemaphoreTake(mtx, portMAX_DELAY);
    int i = keyFind(nm);
    if (i >= 0) out = hexStr(key_val[i], 16);
    xSemaphoreGive(mtx);
    sendFresh(r, "text/plain", out);
  });

  // channels / regions recognised on the radio (counts since the names were added to the watch list)
  server.on("/api/seen", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyHeap(r)) return;
    String j;
    j.reserve(1500);
    j = "{\"ch\":[";
    xSemaphoreTake(mtx, portMAX_DELAY);
    uint32_t now = millis();
    for (int pass = 0; pass < 2; pass++) {
      Watch* arr = pass == 0 ? wch : wrg;
      if (pass == 1) j += "],\"rg\":[";
      bool comma = false;
      for (int i = 0; i < WATCH_MAX; i++) {
        if (!arr[i].used) continue;
        if (comma) j += ",";
        comma = true;
        j += "{\"n\":\"" + jsonEsc(arr[i].name) + "\",\"c\":" + String(arr[i].count);
        j += ",\"a\":" + String(arr[i].count ? (long)((now - arr[i].last) / 1000) : -1L);
        if (arr[i].at) j += ",\"m\":" + String(arr[i].at);
        int k = pass == 0 ? clsAt(((uint16_t)arr[i].key[0] << 8) | arr[i].key[1]) : -1;   // the same tag as tagOf(name)
        if (k >= 0 && cls_gone[k]) j += ",\"g\":" + String(cls_gone[k]);
        j += "}";
      }
    }
    j += "],\"oc\":" + String(w_other_ch) + ",\"ur\":" + String(w_unscoped) + ",\"sr\":" + String(w_scoped_other) + "}";
    xSemaphoreGive(mtx);
    r->send(200, "application/json", j);
  });

  // names the page wants recognised (comma separated)
  server.on("/api/watch", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    String ch = param(r, "ch"), rg = param(r, "rg");
    if (ch.length() > 900 || rg.length() > 900) { r->send(400, "text/plain", "te lang"); return; }
    watchSet(wch, ch + "," + prefs.channel, true);
    watchSet(wrg, rg + "," + gsAllScopes(), false);
    r->send(200, "text/plain", "ok");
  });

  // favourites: the page keeps a small JSON blob here (shared between your devices)
  server.on("/api/favs", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    File f = SPIFFS.open("/favs.json", "r");
    String v = "{}";
    if (f) { v = f.readString(); f.close(); }
    r->send(200, "application/json", v);
  });
  server.on("/api/favs", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    String v = param(r, "v");
    if (v.length() == 0 || v.length() > 3000) { r->send(400, "text/plain", "ongeldig"); return; }
    if (isLocked()) {                           // locked: removing is fine, a name that is not in the list yet is not
      String old;
      File g = SPIFFS.open("/favs.json", "r");
      if (g) { old = g.readString(); g.close(); }
      int p = 0;
      while ((p = v.indexOf('"', p)) >= 0) {
        int q = v.indexOf('"', p + 1);
        if (q < 0) break;
        String tok = v.substring(p + 1, q);
        p = q + 1;
        if (tok.length() && old.indexOf(String("\"") + tok + "\"") < 0) { r->send(403, "text/plain", "vergrendeld: nieuwe namen toevoegen kan niet"); return; }
      }
    }
    if (!fileSave("/favs.json", v)) { r->send(500, "text/plain", "opslaan mislukt"); return; }
    r->send(200, "text/plain", "ok");
  });

  // push naar je telefoon (ntfy): leeg en uit tot je zelf een server en topic invult
  server.on("/api/push", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    String j = String("{\"on\":") + (push_on ? 1 : 0) + ",\"s\":\"" + jsonEsc(push_srv) + "\",\"t\":\"" + jsonEsc(push_top) + "\",\"r\":\"" + push_res + "\",\"g\":{";
    File f = SPIFFS.open(PUSHG_FILE, "r");
    if (f) {
      bool comma = false;
      while (f.available()) {
        String l = f.readStringUntil('\n');
        l.trim();
        if (l.length() > 2 && l[1] == ' ') {
          if (comma) j += ",";
          comma = true;
          j += "\"" + jsonEsc(l.c_str() + 2) + "\":" + String((int)(l[0] - '0'));
        }
      }
      f.close();
    }
    sendFresh(r, "application/json", j + "}}");
  });
  server.on("/api/push", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    String sv = param(r, "s"), tp = param(r, "t");
    bool on = param(r, "on") == "1";
    sv.trim(); tp.trim();
    if (sv.length() > 60 || tp.length() > 36) { r->send(400, "text/plain", "te lang"); return; }
    for (unsigned i = 0; i < sv.length(); i++) if ((uint8_t)sv[i] <= 32 || sv[i] == '"' || sv[i] == '\\') { r->send(400, "text/plain", "ongeldig serveradres"); return; }
    for (unsigned i = 0; i < tp.length(); i++) if (!isalnum((uint8_t)tp[i]) && tp[i] != '_' && tp[i] != '-') { r->send(400, "text/plain", "topic: alleen letters, cijfers, - en _"); return; }
    if (on && (!sv.length() || !tp.length())) { r->send(400, "text/plain", "vul server en topic in"); return; }
    if (!pushSave(on, sv, tp)) { r->send(500, "text/plain", "opslaan mislukt"); return; }
    r->send(200, "text/plain", "ok");
  });
  server.on("/api/pushmode", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    String k = param(r, "k"), m = param(r, "m");
    if (!k.length() || k.length() > 31 || m.length() != 1 || m[0] < '0' || m[0] > '2') { r->send(400, "text/plain", "ongeldig"); return; }
    for (unsigned i = 0; i < k.length(); i++) if ((uint8_t)k[i] < 32) { r->send(400, "text/plain", "ongeldig"); return; }
    pushSetMode(k.c_str(), m[0] - '0');
    r->send(200, "text/plain", "ok");
  });
  server.on("/api/pushtest", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (!push_on) { r->send(400, "text/plain", "zet push aan en vul server en topic in"); return; }
    if (WiFi.status() != WL_CONNECTED) { r->send(400, "text/plain", "de node heeft geen internet"); return; }
    push_res[0] = 0;
    pushSend("Test van MC7580");
    r->send(200, "text/plain", "ok");
  });

  // ---- private conversations ----
  // every chat advert heard since boot (name, key, hops, seconds ago); the page saves them on the phone
  server.on("/api/adverts", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    last_web = millis();
    if (denyHeap(r)) return;
    AsyncResponseStream* out = r->beginResponseStream("application/json");
    xSemaphoreTake(mtx, portMAX_DELAY);
    out->printf("{\"all\":%u,\"chat\":%u,\"rep\":%u,\"a\":[", (unsigned)adv_all, (unsigned)adv_chat, (unsigned)adv_rep);   // counts since boot: all, people, repeaters
    uint32_t now = millis();
    bool comma = false;
    for (int i = 0; i < HEARD_MAX; i++) {
      if (!heard[i].used) continue;
      if (comma) out->print(",");
      comma = true;
      out->printf("{\"k\":\"%s\",\"n\":\"", hexStr(heard[i].key, 32).c_str());
      out->print(jsonEsc(heard[i].name));
      out->printf("\",\"y\":%u,\"h\":%u,\"a\":%u", heard[i].type, heard[i].hops, (unsigned)((now - heard[i].at) / 1000));
      if (heard[i].hasloc) out->printf(",\"la\":%.5f,\"lo\":%.5f", heard[i].lat / 1e6, heard[i].lon / 1e6);
      out->print("}");
    }
    xSemaphoreGive(mtx);
    out->print("]}");
    r->send(out);
  });

  // the conversations: id (8 hex of the key, empty while we still wait for an advert), name, key, number of stored
  // messages, id and time of the last one
  server.on("/api/convs", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    last_web = millis();
    if (denyHeap(r)) return;
    String j;
    j.reserve(2400);   // one piece of memory instead of a string that grows
    j = "{\"max\":" + String(CONV_MAX) + ",\"c\":[";
    xSemaphoreTake(mtx, portMAX_DELAY);
    bool comma = false;
    for (int i = 0; i < CONV_MAX; i++) {
      if (!convs[i].used) continue;
      uint32_t cnt = 0, last = 0, lts = 0, cin = 0;
      uint8_t lkind = 0, lstate = 0, lfail = 0;
      char lx[64];
      lx[0] = 0;
      char id8[9];
      id8[0] = 0;
      if (convs[i].has_key) {
        dmId(convs[i].key, id8);
        uint16_t tag = dmTag(convs[i].key);
        for (int k = 0; k < MAX_MSGS; k++) {
          if (!msgs[k].id || msgs[k].ch != tag) continue;
          cnt++;
          if (msgs[k].kind == 0) cin++;
          if (msgs[k].id > last) {
            last = msgs[k].id; lts = msgs[k].ts;
            lkind = msgs[k].kind; lstate = msgs[k].state; lfail = msgs[k].fail;
            const char* tx = msgs[k].text;
            const char* sep = strstr(tx, ": ");
            if (sep && sep - tx < 40) tx = sep + 2;   // the preview is the text without the sender name
            size_t n = strlen(tx);
            if (n > 60) { n = 60; while (n > 0 && (((uint8_t)tx[n]) & 0xC0) == 0x80) n--; }   // do not cut a character in two
            memcpy(lx, tx, n);
            lx[n] = 0;
          }
        }
      }
      if (comma) j += ",";
      comma = true;
      j += "{\"id\":\"" + String(id8) + "\",\"n\":\"" + jsonEsc(convs[i].name) + "\",\"p\":" + String(convs[i].has_key ? 0 : 1);
      j += ",\"k\":\"" + (convs[i].has_key ? hexStr(convs[i].key, 32) : String("")) + "\"";
      j += ",\"c\":" + String((unsigned)cnt) + ",\"l\":" + String((unsigned)last) + ",\"t\":" + String((unsigned)lts);
      // for the list on the page: messages received, and the last message (kind, state, failed, text)
      j += ",\"ci\":" + String((unsigned)cin) + ",\"lk\":" + String(lkind) + ",\"ls\":" + String(lstate) + ",\"lf\":" + String(lfail) + ",\"lx\":\"" + jsonEsc(lx) + "\"";
      // the route: 255 = not known yet (the first message goes as flood), else hops (low 6 bits) and hash size (top 2 bits), plus the hash bytes
      if (convs[i].has_key && conv_path[i].ok) {
        uint8_t pl = conv_path[i].len;
        j += ",\"pl\":" + String((unsigned)pl) + ",\"pp\":\"" + hexStr(conv_path[i].b, (pl & 63) * ((pl >> 6) + 1)) + "\"}";
      } else {
        j += ",\"pl\":255,\"pp\":\"\"}";
      }
    }
    xSemaphoreGive(mtx);
    j += "]}";
    r->send(200, "application/json", j);
  });

  // op=add: n = name, k = key (64 hex) when known; without key the node waits for an advert with that name.
  // op=del: id = the 8 hex characters, or n = name for one that still waits.
  server.on("/api/conv", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    if (pending_conv) { r->send(429, "text/plain", "even wachten"); return; }
    String op = param(r, "op");
    String nm = param(r, "n");
    nm.trim();
    if (nm.length() > 31) nm = nm.substring(0, 31);
    for (unsigned i = 0; i < nm.length(); i++) if ((uint8_t)nm[i] < 0x20) { r->send(400, "text/plain", "ongeldige naam"); return; }
    if (op == "add") {
      if (nm.length() == 0) { r->send(400, "text/plain", "naam ontbreekt"); return; }
      String k = param(r, "k");
      uint8_t key[32];
      bool hk = k.length() > 0;
      if (hk) {
        if (k.length() != 64) { r->send(400, "text/plain", "een sleutel heeft 64 hex-tekens"); return; }
        bool nz = false;
        for (int i = 0; i < 32; i++) {
          int a = hexVal(k[2 * i]), b = hexVal(k[2 * i + 1]);
          if (a < 0 || b < 0) { r->send(400, "text/plain", "alleen hex-tekens (0-9, a-f)"); return; }
          key[i] = (uint8_t)(a * 16 + b);
          if (key[i]) nz = true;
        }
        if (!nz || memcmp(key, the_mesh.myPubKey(), 32) == 0) { r->send(400, "text/plain", "ongeldige sleutel"); return; }
      }
      xSemaphoreTake(mtx, portMAX_DELAY);
      int used = 0;
      bool dup = false;
      for (int i = 0; i < CONV_MAX; i++) {
        if (!convs[i].used) continue;
        used++;
        if (hk && convs[i].has_key && memcmp(convs[i].key, key, 32) == 0) dup = true;
        if (!convs[i].has_key && strcasecmp(convs[i].name, nm.c_str()) == 0) dup = true;   // with a key: the waiting entry gets it, no new place needed
      }
      xSemaphoreGive(mtx);
      if (!dup && used >= CONV_MAX) { r->send(409, "text/plain", "maximaal 6 gesprekken"); return; }
      strncpy(pc_name, nm.c_str(), sizeof(pc_name) - 1);
      pc_name[sizeof(pc_name) - 1] = 0;
      pc_has_key = hk;
      if (hk) memcpy(pc_key, key, 32);
      pc_op = 1;
      pending_conv = true;
      char id8[9];
      id8[0] = 0;
      if (hk) dmId(key, id8);
      r->send(200, "text/plain", String(id8));
    } else if (op == "del") {
      String id = param(r, "id");
      if (id.length() == 8) {
        for (int i = 0; i < 8; i++) if (hexVal(id[i]) < 0) { r->send(400, "text/plain", "ongeldig id"); return; }
        id.toLowerCase();
      } else if (id.length() != 0) { r->send(400, "text/plain", "ongeldig id"); return; }
      else if (nm.length() == 0) { r->send(400, "text/plain", "id of naam ontbreekt"); return; }
      strncpy(pc_name, nm.c_str(), sizeof(pc_name) - 1);
      pc_name[sizeof(pc_name) - 1] = 0;
      memset(pc_key, 0, sizeof(pc_key));
      pc_has_key = id.length() == 8;
      for (int i = 0; i < 4 && pc_has_key; i++) pc_key[i] = (uint8_t)(hexVal(id[2 * i]) * 16 + hexVal(id[2 * i + 1]));   // only the first 4 bytes
      pc_op = 2;
      pending_conv = true;
      r->send(200, "text/plain", "ok");
    } else {
      r->send(400, "text/plain", "onbekende actie");
    }
  });

  // the phone tells the time while the node has no internet time (the node never trusts it when NTP works)
  server.on("/api/time", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    uint32_t t = strtoul(param(r, "t").c_str(), NULL, 10);
    if (t > 1700000000 && !ntp_ok) pending_set_time = t;
    r->send(204);
  });
  // a private message: id = the 8 hex characters of the conversation
  server.on("/api/dm", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    String id = param(r, "id");
    String text = param(r, "text");
    text.trim();
    if (text.length() == 0) { r->send(400, "text/plain", "leeg bericht"); return; }
    if (text.length() > 150) { r->send(400, "text/plain", "bericht te lang"); return; }
    if (id.length() != 8) { r->send(400, "text/plain", "ongeldig id"); return; }
    uint8_t p4[4];
    for (int i = 0; i < 4; i++) {
      int a = hexVal(id[2 * i]), b = hexVal(id[2 * i + 1]);
      if (a < 0 || b < 0) { r->send(400, "text/plain", "ongeldig id"); return; }
      p4[i] = (uint8_t)(a * 16 + b);
    }
    if (pending_dm) { r->send(429, "text/plain", "vorig bericht wordt nog verstuurd"); return; }
    if (param(r, "mid").toInt() && resend_last && millis() - resend_last < 2000) { r->send(429, "text/plain", "even wachten"); return; }   // a repeat by hand: at most one every 2 s
    bool found = false;
    xSemaphoreTake(mtx, portMAX_DELAY);
    for (int i = 0; i < CONV_MAX; i++) {
      if (convs[i].used && convs[i].has_key && memcmp(convs[i].key, p4, 4) == 0) { memcpy(pd_key, convs[i].key, 32); found = true; break; }
    }
    xSemaphoreGive(mtx);
    if (!found) { r->send(404, "text/plain", "onbekend gesprek of nog geen advert"); return; }
    strncpy(pd_text, text.c_str(), sizeof(pd_text) - 1);
    pd_text[sizeof(pd_text) - 1] = 0;
    pd_time = strtoul(param(r, "t").c_str(), NULL, 10);
    pd_mid = strtoul(param(r, "mid").c_str(), NULL, 10);
    pending_dm = true;
    r->send(200, "text/plain", "ok");
  });

  // send our own advert (so people who wait for us get our key)
  server.on("/api/advert", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (pending_adv) { r->send(429, "text/plain", "even wachten"); return; }
    pending_adv = true;
    r->send(200, "text/plain", "ok");
  });

  // contact link: POST asks the loop to make our advert as hex text, GET gives it (202 = not ready yet)
  server.on("/api/card", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (pending_card) { r->send(429, "text/plain", "even wachten"); return; }
    card_ready = false;
    pending_card = true;
    r->send(200, "text/plain", "ok");
  });

  server.on("/api/card", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyRead(r)) return;
    if (!card_ready) { r->send(202, "text/plain", "wacht"); return; }
    r->send(200, "text/plain", card_hex);
  });

  // auto-repeat settings, applied immediately (no restart)
  server.on("/api/retry", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    retry_prefs.on = param(r, "on").toInt() ? 1 : 0;
    saveRetryPrefs();
    r->send(200, "text/plain", "ok");
  });

  server.on("/api/hash", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    int v = param(r, "v").toInt();
    if (v < 1 || v > 3) { r->send(400, "text/plain", "1, 2 of 3\n"); return; }
    path_hash_bytes = (uint8_t)v;
    savePathHash();
    r->send(200, "text/plain", "ok");
  });

  server.on("/api/send", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    String text = param(r, "text");
    text.trim();
    if (text.length() == 0) { r->send(400, "text/plain", "leeg bericht"); return; }
    if (pending_send) { r->send(429, "text/plain", "vorig bericht wordt nog verstuurd"); return; }
    if (pending_switch) { r->send(429, "text/plain", "de groep wordt nog gewisseld"); return; }   // else it would still go to the old group
    if (r->hasParam("ch", true)) {   // the group the page shows: another phone may have switched the node in the meantime
      char ch[32];
      normName(ch, sizeof(ch), param(r, "ch"), true);
      if (ch[0] && strcmp(ch, prefs.channel) != 0) { r->send(409, "text/plain", "niet verstuurd: de node staat op een andere groep. Kies de groep opnieuw"); return; }
    }
    strncpy(pending_text, text.c_str(), sizeof(pending_text) - 1);
    pending_text[sizeof(pending_text) - 1] = 0;
    pending_browser_time = strtoul(param(r, "t").c_str(), NULL, 10);
    pending_send = true;
    r->send(200, "text/plain", "ok");
  });

  // one tap on the repeat button of a group message = send it once more (the count keeps running); at most one every 2 s
  server.on("/api/resend", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    uint32_t id = strtoul(param(r, "id").c_str(), NULL, 10);
    if (!id) { r->send(400, "text/plain", "geen bericht"); return; }
    if (pending_send || pending_resend || (resend_last && millis() - resend_last < 2000)) { r->send(429, "text/plain", "even wachten"); return; }
    pending_resend = id;
    r->send(200, "text/plain", "ok");
  });

  server.on("/api/settings", HTTP_POST, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (denyCross(r)) return;
    if (denyLocked(r)) return;
    if (pending_save) { r->send(429, "text/plain", "bezig"); return; }
    WebPrefs p = prefs;
    if (r->hasParam("name", true)) {
      String n = param(r, "name");
      n.trim();
      n.replace(":", "");
      if (n.length()) {
        size_t cut = n.length() > 20 ? 20 : n.length();
        while (cut > 0 && cut < n.length() && (n[cut] & 0xC0) == 0x80) cut--;   // never cut a multi-byte character in half
        memset(p.name, 0, sizeof(p.name));
        memcpy(p.name, n.c_str(), cut);
      }
    }
    if (r->hasParam("channel", true)) {
      char tmp[32];
      normName(tmp, sizeof(tmp), param(r, "channel"), true);
      if (tmp[0]) strcpy(p.channel, tmp);
    }
    if (r->hasParam("scopeset", true)) {
      normName(p.scope, sizeof(p.scope), param(r, "scope"), false);
      if (strcmp(p.scope, "-") == 0) p.scope[0] = 0;   // a dash means no region, not a region called "-"
    }
    if (r->hasParam("freq", true)) {
      float f = param(r, "freq").toFloat();
      if (f >= 400 && f <= 960) p.freq = f;
    }
    if (r->hasParam("bw", true)) {
      float b = param(r, "bw").toFloat();
      static const float BWS[] = {7.8f, 10.4f, 15.6f, 20.8f, 31.25f, 41.7f, 62.5f, 125.0f, 250.0f, 500.0f};   // SX1262 bandwidths in kHz
      for (float ok : BWS) if (fabsf(b - ok) < 0.06f) p.bw = ok;
    }
    if (r->hasParam("sf", true)) {
      int s = param(r, "sf").toInt();
      if (s >= 5 && s <= 12) p.sf = s;
    }
    if (r->hasParam("cr", true)) {
      int c = param(r, "cr").toInt();
      if (c >= 5 && c <= 8) p.cr = c;
    }
    if (r->hasParam("ssid", true)) {
      String s = param(r, "ssid");
      s.trim();
      String pw = param(r, "pass");
      if (s.length() && (s != String(p.ssid) || pw.length())) {   // an empty name never wipes the saved wifi (a page that could not load sends empty fields)
        strncpy(p.ssid, s.c_str(), sizeof(p.ssid) - 1);
        p.ssid[sizeof(p.ssid) - 1] = 0;
        strncpy(p.pass, pw.c_str(), sizeof(p.pass) - 1);
        p.pass[sizeof(p.pass) - 1] = 0;
      }
    }
    if (r->hasParam("host", true)) {
      hostNorm(param(r, "host").c_str(), pending_host, sizeof(pending_host));
      pending_host_set = true;
    }
    pending_prefs = p;
    pending_save = true;
    r->send(200, "text/plain", "ok");
  });

  // overview of the API pages, handy for diagnosis (also in the README).
  // MUST stay the LAST route: the web server lets "/api" also answer every "/api/..." address that is registered after it.
  server.on("/api", HTTP_GET, [](AsyncWebServerRequest* r) {
    if (denyAuth(r)) return;
    if (r->url() != "/api" && r->url() != "/api/") { r->send(404, "text/plain", "onbekende pagina, zie /api"); return; }   // only the overview itself
    r->send(200, "text/plain; charset=utf-8",
      "MC7580 API (GET: open in de browser; POST: alleen via de pagina)\n"
      "GET  /ping            leeft de node\n"
      "GET  /api/auth        is inloggen nodig en ben je ingelogd\n"
      "GET  /api/state       status: radio, wifi, naam, groep, versie\n"
      "GET  /api/messages    berichten (?ch=#groep of @id, ?after=nummer)\n"
      "GET  /api/msg         details van een bericht (?i=nummer)\n"
      "GET  /api/seen        wat de node gehoord heeft per groep en regio\n"
      "GET  /api/adverts     adverts die de node heeft gehoord (naam, sleutel)\n"
      "GET  /api/card        eigen advert als hex (de contactlink is meshcore:// + dit)\n"
      "GET  /api/convs       gesprekken (directe berichten)\n"
      "GET  /api/favs        favorieten van de pagina\n"
      "GET  /api/push        push (ntfy): instellingen en stand per groep\n"
      "GET  /api/log         seriele log (?after=positie)\n"
      "GET  /api/rx          ontvangen pakketten (ruwe lijst)\n"
      "GET  /api/rxraw       ruwe pakketten voor de JSON-export (?after=nummer)\n"
      "GET  /api/hops        ontvangststatistiek per repeater\n"
      "GET  /api/rpt         repeaterbeheer: stand en antwoord\n"
      "GET  /api/rptpw       repeaters met een bewaard wachtwoord (nooit het wachtwoord)\n"
      "GET  /api/id/pub      publieke sleutel\n"
      "POST /api/send /api/dm /api/conv /api/advert /api/card /api/switch /api/store /api/key /api/watch /api/settings /api/retry /api/resend /api/rxraw /api/hash /api/cmd /api/hops /api/time /api/push /api/pushmode /api/pushtest /api/favs /api/keyget /api/rpt /api/rptout /api/rptpw /api/id/export /api/id/import /api/login /api/logout /api/loginset /api/lreset\n");
  });

  server.onNotFound([](AsyncWebServerRequest* r) {
    DLOG.printf("web: bestaat niet (404) %s\n", r->url().c_str());
    if (ap_mode) r->redirect("/");   // captive-portal style
    else r->send(404, "text/plain", "niet gevonden");
  });

  // the page for /update comes first, so it is used instead of the library's own page; the library still takes the upload (POST /update)
  server.on("/update", HTTP_GET, [](AsyncWebServerRequest* r) {
    reps_now = true;
    if (!authOk(r)) { r->redirect("/"); return; }
    if (!otaGate(r)) { r->send(403, "text/plain; charset=utf-8", "Vergrendeld: ontgrendel eerst de instellingen in de chat (opdracht unlock <wachtwoord>) en open deze pagina opnieuw."); return; }
    AsyncWebServerResponse* resp = r->beginResponse(200, "text/html", UPDATE_PAGE_GZ, UPDATE_PAGE_GZ_LEN);
    resp->addHeader("Content-Encoding", "gzip");
    resp->addHeader("Cache-Control", "no-store");
    r->send(resp);
  });

  asyncOtaGate = otaGate;
  AsyncElegantOTA.setID("MC7580");
  AsyncElegantOTA.begin(&server);   // firmware upload at /update
  server.begin();
  DLOG.println("web: pagina is bereikbaar");
}

/* ------------------------------ ARDUINO ------------------------------ */

void halt() { delay(30000); selfRestart(1); }   // the radio did not start: try again, do not wait for somebody to pull the plug

/* ---- CPU load, both cores: how much of the time the idle task does NOT run ----
   An idle hook counts how often the idle task runs. A hook that asks to keep spinning gives a count that is
   proportional to idle time, but it keeps the core from sleeping, so it is only switched on for 0.1 s every
   5 seconds (sampling). The count rate of a quiet system is measured once at boot as the 100 % idle reference.
   Averages over 1, 5 and 15 minutes, like the load averages on Linux. */
static volatile uint32_t idle_cnt[2];
static volatile bool idle_spin = false;
static bool IRAM_ATTR idleHook0() { idle_cnt[0]++; return !idle_spin; }   // true = the core may sleep
static bool IRAM_ATTR idleHook1() { idle_cnt[1]++; return !idle_spin; }
static float idle_ref[2] = {1, 1};        // idle hook calls per ms when nothing runs
static bool cpu_seeded = false;

static void cpuCalibrate(uint32_t ms) {
  uint32_t a0 = idle_cnt[0], a1 = idle_cnt[1];
  uint32_t t = micros();
  idle_spin = true;
  delay(ms);
  idle_spin = false;
  float el = (micros() - t) / 1000.0f;
  idle_ref[0] = (idle_cnt[0] - a0) / el;
  idle_ref[1] = (idle_cnt[1] - a1) / el;
  if (idle_ref[0] < 1) idle_ref[0] = 1;
  if (idle_ref[1] < 1) idle_ref[1] = 1;
}

static void cpuTick() {
  static uint32_t next = 0, w0 = 0, a0 = 0, a1 = 0;
  static bool win = false;
  if (!win) {
    if ((int32_t)(millis() - next) < 0) return;
    a0 = idle_cnt[0];
    a1 = idle_cnt[1];
    w0 = micros();
    idle_spin = true;
    win = true;
    return;
  }
  if (micros() - w0 < 100000) return;
  float el = (micros() - w0) / 1000.0f;
  uint32_t d0 = idle_cnt[0] - a0, d1 = idle_cnt[1] - a1;
  idle_spin = false;
  win = false;
  next = millis() + 4900;
  // the reference grows along with the highest idle rate ever seen, so a too low boot reference corrects itself
  float r0 = d0 / el, r1 = d1 / el;
  static float mx[2][6];                 // highest idle rate per minute, last 5 minutes + current
  static uint32_t mx_t = 0;
  if (mx_t == 0) mx_t = millis();
  if (millis() - mx_t > 60000) {
    mx_t = millis();
    for (int c = 0; c < 2; c++) { for (int k = 0; k < 5; k++) mx[c][k] = mx[c][k + 1]; mx[c][5] = 0; }
  }
  if (r0 > mx[0][5]) mx[0][5] = r0;
  if (r1 > mx[1][5]) mx[1][5] = r1;
  for (int c = 0; c < 2; c++) { float m = 0; for (int k = 0; k < 6; k++) if (mx[c][k] > m) m = mx[c][k]; idle_ref[c] = m > 1 ? m : 1; }
  float b0 = 1.0f - r0 / idle_ref[0], b1 = 1.0f - r1 / idle_ref[1];
  if (b0 < 0) b0 = 0;
  if (b1 < 0) b1 = 0;
  if (b0 > 1) b0 = 1;
  if (b1 > 1) b1 = 1;
  float busy = (b0 + b1) * 50.0f;   // average of the two cores, in percent
  if (!cpu_seeded) { cpu_avg[0] = cpu_avg[1] = cpu_avg[2] = busy; cpu_core[0] = b0 * 100; cpu_core[1] = b1 * 100; cpu_seeded = true; return; }
  cpu_core[0] += (b0 * 100 - cpu_core[0]) / 12.0f;
  cpu_core[1] += (b1 * 100 - cpu_core[1]) / 12.0f;
  cpu_avg[0] += (busy - cpu_avg[0]) / 12.0f;      // one sample every 5 seconds: 12 a minute
  cpu_avg[1] += (busy - cpu_avg[1]) / 60.0f;
  cpu_avg[2] += (busy - cpu_avg[2]) / 180.0f;
}

// resend own messages that were not repeated by anyone within the configured time
static void retryTick() {
  static uint32_t last = 0;
  if (millis() - last < 1000) return;
  last = millis();
  for (int i = 0; i < 8; i++) {
    RetrySlot& s = rslots[i];
    if (!s.id) continue;
    if (!retry_prefs.on || msgState(s.id) >= 2) { s.id = 0; continue; }   // switched off, or a repeater copy was heard
    if (!s.waiting) continue;                                                // not transmitted yet
    if (millis() - s.last_tx < (uint32_t)RETRY_SECS * 1000UL) continue;
    if (s.tries >= RETRY_MAX || s.manual) {                                  // all resends used up (or a hand-made one: nothing is sent by itself)
      msgRetryInfo(s.id, s.tries, 1);
      s.id = 0;
      continue;
    }
    if (the_mesh.sendText(s.text)) {      // new timestamp -> new packet hash, so repeaters do not drop it as a duplicate
      the_mesh.trackLast(s.id);
      s.tries++;
      s.waiting = false;
      msgRetryInfo(s.id, s.tries, 0);
      DLOG.printf("bericht %u: nog geen repeater gehoord, opnieuw verstuurd (%u van %u)\n", (unsigned)s.id, s.tries, RETRY_MAX);
    }
  }
}

// ---- emergency network: the saved wifi is gone (router/power cut) -> open network "MC7580" so the node stays reachable.
// Only with a login password set (the page is then locked). The node scans for the saved network every 2 minutes
// (never while a phone is connected to the emergency network) and goes back to it as soon as it is seen.
static uint32_t fb_lost = 0, fb_scan = 0, fb_try = 0;
static bool fb_scanning = false;

static void fbStart() {
  WiFi.setAutoReconnect(false);
  WiFi.disconnect(false, false);
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(FB_SSID);
  fb_ap = true;
  fb_scanning = false;
  fb_scan = millis();
  fb_try = 0;
  DLOG.printf("wifi: al een minuut weg, noodnetwerk %s aan, open http://%s\n", FB_SSID, WiFi.softAPIP().toString().c_str());
}

static void fbStop(bool connected) {
  fb_ap = false;
  fb_scanning = false;
  fb_lost = 0;
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(wifi_way == 0);
  WiFi.setSleep(false);
  if (connected) {
    ntpStart();
    MDNS.end();
    MDNS.begin(host_name);
    DLOG.println("wifi: terug, noodnetwerk uit");
  } else {
    wifiGo();   // no open network any more (login password off): try the saved wifi again
  }
}

static void wifiAgain() {
  DLOG.println("wifi: opnieuw verbinden");
  WiFi.disconnect(false, false);
  wifiGo();
}

static void fbTick() {
  if (ap_mode || !prefs.ssid[0]) return;
  uint32_t now = millis();
  static uint32_t last = 0;
  if (now - last < 500) return;   // twice a second is plenty
  last = now;
  if (WiFi.status() == WL_CONNECTED) {
    fb_lost = 0;
    if (fb_ap) fbStop(true);
    return;
  }
  if (wifi_way && !fb_ap && now - wifi_go_at > 20000) wifiGo();   // ways 1 and 2 have no reconnect of the driver itself
  if (!login_on) {                       // no password: no open network
    if (fb_ap) { fbStop(false); return; }
    // the driver tries again by itself, but gives up after some reasons: start it again every 5 minutes
    if (!fb_lost) fb_lost = now ? now : 1;
    else if (!wifi_way && now - fb_lost > 300000UL) { fb_lost = now ? now : 1; wifiAgain(); }
    return;
  }
  bool idle = WiFi.softAPgetStationNum() == 0 || now - last_web > 600000UL;   // a phone that only hangs on the open network and does not use the page must not keep us here
  if (!fb_ap) {
    if (!fb_lost) fb_lost = now ? now : 1;
    else if (now - fb_lost > 60000) fbStart();
    return;
  }
  if (fb_scanning) {
    int n = WiFi.scanComplete();
    if (n == WIFI_SCAN_RUNNING) return;
    fb_scanning = false;
    bool found = false;
    for (int i = 0; i < n; i++) if (WiFi.SSID(i) == prefs.ssid) { found = true; break; }
    WiFi.scanDelete();
    if (found && idle) {
      DLOG.println("wifi: je netwerk is er weer, verbinden");
      if (!wifi_was && fb_try) {         // seen before and never connected since the start: try the next way
        wifi_way = (wifi_way + 1) % 3;
        if (wifi_way) DLOG.printf("wifi: nog een poging%s\n", wifiWay());
        else esp_wifi_set_max_tx_power(78);
      }
      wifiGo();
      WiFi.setAutoReconnect(false);      // while the emergency network is on we decide when to try
      fb_try = now ? now : 1;
    }
    return;
  }
  if (fb_try && now - fb_try < 25000) return;   // still trying to connect
  if (now - fb_scan > 120000 && idle) {
    fb_scan = now;
    WiFi.scanNetworks(true);
    fb_scanning = true;
  }
}

void setup() {
  Serial.begin(115200);
  esp_register_freertos_idle_hook_for_cpu(idleHook0, 0);
  esp_register_freertos_idle_hook_for_cpu(idleHook1, 1);
  cpuCalibrate(300);   // 0.3 s of a quiet system = the 100 % idle reference
  DLOG.println("\nstart " FIRMWARE_VER_TEXT " " GIT_COMMIT);
  {
    esp_reset_reason_t rr = esp_reset_reason();
    const char* rn = rr == ESP_RST_POWERON ? "stroom aan" : rr == ESP_RST_SW ? "software-herstart" : rr == ESP_RST_PANIC ? "CRASH (panic)" :
                     rr == ESP_RST_INT_WDT ? "CRASH (interrupt-watchdog)" : rr == ESP_RST_TASK_WDT ? "CRASH (taak-watchdog)" : rr == ESP_RST_WDT ? "CRASH (watchdog)" :
                     rr == ESP_RST_BROWNOUT ? "spanning te laag (brownout)" : rr == ESP_RST_EXT ? "reset-knop" : rr == ESP_RST_DEEPSLEEP ? "deep sleep" : "onbekend";
    DLOG.printf("herstart door: %s (code %d)\n", rn, (int)rr);
    if ((rr == ESP_RST_PANIC || rr == ESP_RST_INT_WDT || rr == ESP_RST_TASK_WDT || rr == ESP_RST_WDT) && crumb_magic == 0xC0FFEE42)
      DLOG.printf("laatste repeaterstap voor de crash: %u (1 start, 2 contact wisselen, 3 versturen, 4 wachten, 5 antwoord verwerken)\n", (unsigned)crumb_step);
    crumb_magic = 0;
    if (rr == ESP_RST_SW && self_magic == 0x5E1F0042)
      DLOG.printf("de node herstartte zelf: %s\n", self_why == 1 ? "de radio startte niet" : self_why == 2 ? "de radio luisterde niet meer" : self_why == 3 ? "een dag lang niets gehoord" : "te weinig geheugen");
    self_magic = 0;
    lreset_open = rr == ESP_RST_POWERON || rr == ESP_RST_EXT;   // the power was off, or somebody pressed the reset button: that person is at the node
  }
  mtx = xSemaphoreCreateMutex();

  board.begin();
  if (!radio_init()) halt();
  fast_rng.begin(radio_driver.getRngSeed());

  SPIFFS.begin(true);
  fileRestore();   // a save that a power cut interrupted
  loadPrefs();
  hostLoad();
  pushLoad();
  loadReps();
  loadConvs();
  loadRetryPrefs();
  loadPathHash();
  oledLoad();
  loadStore();
  gsLoad();
  loadKeys();
  loadLock();
  loadLogin();

  the_mesh.begin(SPIFFS, prefs);
  the_mesh.dmApplyContacts();
  if (!prefs.name[0]) {   // first boot: default name from the generated id
    snprintf(prefs.name, sizeof(prefs.name), "Web-%02x%02x", the_mesh.myPubKey()[0], the_mesh.myPubKey()[1]);
    savePrefs(prefs);
    the_mesh.setSenderName(prefs.name);
  }

  radio_driver.setParams(prefs.freq, prefs.bw, prefs.sf, prefs.cr);
  loadRadioX();
  radio_driver.setTxPower(tx_dbm);
  if (!rx_boost) radio_driver.setRxBoostedGainMode(false);   // the build default is on
#ifdef HELTEC_LORA_V4
  if (fem_rx && board.femLnaControllable()) board.setLoRaFemLnaEnabled(true);
#endif

  watchSet(wch, String("public,") + prefs.channel, true);
  watchSet(wrg, gsAllScopes(), false);

  oledInit();
  if (prefs.ssid[0]) oledDraw();   // "verbinden met ..." while the (blocking) wifi start-up runs
  startWifi();
  if (ap_mode && prefs.ssid[0] && login_on) { ap_mode = false; fbStart(); }   // wifi was not found at start: emergency network instead of the setup network
  oled_ready = true;
  oled_until = millis() + oled_secs * 1000UL;   // count from here: a slow wifi start must not use up the time the address is shown
  oledDraw();
  setupWeb();
  esp_task_wdt_init(30, true);   // loop() hangs for 30 s: restart by itself. From here on, the start itself may take longer
  esp_task_wdt_add(NULL);
  DLOG.printf("klaar, groep %s, regio %s\n", prefs.channel, groupScope(prefs.channel).length() ? groupScope(prefs.channel).c_str() : "geen");
}

// Once a minute: things that go wrong only after weeks, or that nobody is there to repair
static void careTick() {
  static uint32_t last = 0, rx_ok = 0;
  uint32_t now = millis();
  if (!rx_ok || radio_driver.isInRecvMode()) rx_ok = now;
  else if (now - rx_ok > 120000UL) selfRestart(2);   // sending takes seconds: two minutes without listening means the radio is stuck
  uint32_t u = unlock_until;   // forget the end of an unlock that is over: after 25 days it would count as "in the future" again
  if (u && (int32_t)(u - now) <= 0 && unlock_until == u) unlock_until = 0;
  if (now - last < 60000UL) return;
  last = now;
  if (lora_rx_ms && now - lora_rx_ms > 86400000UL) selfRestart(3);   // heard packets before, and then nothing for a day: the radio chip may have lost its settings
  static uint8_t low = 0;
  if (ESP.getFreeHeap() < 20000 || ESP.getMaxAllocHeap() < 6000) { if (++low >= 15) selfRestart(4); }   // 15 minutes in a row: the page does not work any more
  else low = 0;
  const uint32_t old = 40UL * 86400000UL;   // an age can be 49 days at most, then it starts again at 0: stop at 40
  xSemaphoreTake(mtx, portMAX_DELAY);
  for (int i = 0; i < HEARD_MAX; i++) if (now - heard[i].at > old) heard[i].at = now - old;
  for (int i = 0; i < WATCH_MAX; i++) {
    if (now - wch[i].last > old) wch[i].last = now - old;
    if (now - wrg[i].last > old) wrg[i].last = now - old;
  }
  xSemaphoreGive(mtx);
}

void loop() {
  esp_task_wdt_reset();
  if (lreset_open && millis() > 300000UL) lreset_open = false;
  the_mesh.loop();
  careTick();
  fbTick();
  rtc_clock.tick();
  cpuTick();
  oledTick();
  sessTick();
  delay(1);   // give the wifi / web tasks and the idle task room; a LoRa packet takes tens of ms anyway

  // temperature and battery every 10 s, status line every minute
  static uint32_t last_beat = 0;
  if (millis() - last_beat > 10000) {
    last_beat = millis();
    chip_t10 = (int)(board.getMCUTemperature() * 10.0f);   // read here, in loop(): the ADC pin is toggled by the battery read
    bat_mv = (int)board.getBattMilliVolts();
    static uint8_t beat = 0;
    if (beat == 0)   // in the log once a minute: it holds only 6 kB, and the lines that matter must not be pushed out
    {
      char net[64];
      if (ap_mode || fb_ap) snprintf(net, sizeof(net), "%s %s, verbonden apparaten: %d", fb_ap ? "noodnetwerk" : "eigen netwerk", WiFi.softAPIP().toString().c_str(), (int)WiFi.softAPgetStationNum());
      else if (WiFi.status() == WL_CONNECTED) snprintf(net, sizeof(net), "wifi %s %d dBm", WiFi.localIP().toString().c_str(), (int)WiFi.RSSI());
      else strcpy(net, "geen wifi");
      DLOG.printf("status: %s, chip %d C, accu %u mV, geheugen %u vrij (laagst %u), %u berichten\n", net, (int)(chip_t10 / 10), (unsigned)bat_mv,
                  (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMinFreeHeap(), (unsigned)(next_id - 1));
    }
    beat = (beat + 1) % 6;
  }

  // repeater names learned from adverts: written after the first 10 minutes, then at most once an hour, and before a restart
  static uint32_t last_rep_save = 0;
  if (reps_dirty && (reps_now || restart_at || millis() - last_rep_save > (last_rep_save ? 3600000UL : 600000UL))) {
    reps_dirty = false;
    last_rep_save = millis();
    saveReps();
  }
  reps_now = false;

  if (pending_set_time) {
    uint32_t t = pending_set_time;
    pending_set_time = 0;
    if (!ntp_ok) {
      uint32_t cur = rtc_clock.getCurrentTime();
      if ((t > cur ? t - cur : cur - t) > 3) {
        rtc_clock.setCurrentTime(t);
        DLOG.println("NTP: klok voorlopig gezet via de telefoon");
      }
    }
  }

  // send request from web page
  if (pending_send) {
    if (!ntp_ok && pending_browser_time > 1700000000) rtc_clock.setCurrentTime(pending_browser_time);
    uint32_t now = rtc_clock.getCurrentTime();
    if (the_mesh.sendText(pending_text)) {
      char line[200];
      snprintf(line, sizeof(line), "%s: %s", prefs.name, pending_text);
      uint32_t id = addMsg(now, 0, 1, line, NULL, active_tag, groupScope(prefs.channel).length() ? rgIndex(groupScope(prefs.channel).c_str()) : 0);
      echoInit(id);
      the_mesh.trackLast(id);
      retryAdd(id, pending_text);
    } else {
      addMsg(now, 0, 2, "(versturen mislukt, probeer opnieuw)", NULL, active_tag);
    }
    pending_send = false;
  }
  // a repeat by hand from the page: same text, new packet (new time stamp), the count of repeats goes on
  if (pending_resend) {
    uint32_t id = pending_resend;
    pending_resend = 0;
    char text[161];
    text[0] = 0;
    uint8_t rt = 0;
    xSemaphoreTake(mtx, portMAX_DELAY);
    ChatMsg* m = slotOf(id);
    if (m && m->kind == 1 && m->state < 2) {
      const char* sep = strstr(m->text, ": ");   // stored as "name: text"; a name never holds a colon
      if (sep) { strncpy(text, sep + 2, sizeof(text) - 1); text[sizeof(text) - 1] = 0; rt = m->retries; }
    }
    xSemaphoreGive(mtx);
    if (text[0]) {
      if (rt < 250) rt++;
      if (the_mesh.sendText(text)) {
        resend_last = millis();
        the_mesh.trackLast(id);
        msgRetryInfo(id, rt, 0);
        retryAdd(id, text, rt, true);
        DLOG.printf("bericht %u: met de hand opnieuw verstuurd (%u)\n", (unsigned)id, (unsigned)rt);
      } else {
        msgRetryInfo(id, rt, 1);
      }
    }
  }
  // private conversations from the web page
  if (pending_conv) {
    bool changed = false;
    xSemaphoreTake(mtx, portMAX_DELAY);
    if (pc_op == 1) {
      int slot = -1, free_slot = -1;
      for (int i = 0; i < CONV_MAX; i++) {
        if (!convs[i].used) { if (free_slot < 0) free_slot = i; continue; }
        if (pc_has_key ? (convs[i].has_key && memcmp(convs[i].key, pc_key, 32) == 0)
                       : (!convs[i].has_key && strcasecmp(convs[i].name, pc_name) == 0)) { slot = i; break; }
        // a key for a person who was waiting under that name: the waiting entry becomes the real one, unless this key is already in the list
        if (slot < 0 && pc_has_key && !convs[i].has_key && strcasecmp(convs[i].name, pc_name) == 0) slot = i;
      }
      if (slot < 0) slot = free_slot;
      if (slot >= 0) {
        conv_path[slot].ok = 0;
        convs[slot].used = 1;
        memset(convs[slot].name, 0, sizeof(convs[slot].name));
        strncpy(convs[slot].name, pc_name, sizeof(convs[slot].name) - 1);
        if (pc_has_key) { convs[slot].has_key = 1; memcpy(convs[slot].key, pc_key, 32); }
        else if (!convs[slot].has_key) { convs[slot].has_key = 0; memset(convs[slot].key, 0, 32); }
        changed = true;
      }
    } else if (pc_op == 2) {
      for (int i = 0; i < CONV_MAX; i++) {
        if (!convs[i].used) continue;
        bool hit = pc_has_key ? (convs[i].has_key && memcmp(convs[i].key, pc_key, 4) == 0)
                              : (!convs[i].has_key && strcasecmp(convs[i].name, pc_name) == 0);
        if (!hit) continue;
        if (convs[i].has_key) { uint8_t kk[32]; memcpy(kk, convs[i].key, 32); xSemaphoreGive(mtx); the_mesh.dmForget(kk); xSemaphoreTake(mtx, portMAX_DELAY); }
        memset(&convs[i], 0, sizeof(convs[i]));   // the key is gone from the node too
        conv_path[i].ok = 0;                      // and so is its route
        changed = true;
        break;
      }
    }
    pending_conv = false;
    xSemaphoreGive(mtx);
    if (changed) {
      saveConvs();
      the_mesh.dmApplyContacts();
      the_mesh.refreshChannels();   // new tags are kept, messages of a removed conversation are dropped
    }
  }

  if (pending_dm) {
    if (!ntp_ok && pd_time > 1700000000) rtc_clock.setCurrentTime(pd_time);
    the_mesh.dmSend(pd_key, pd_text, rtc_clock.getCurrentTime(), pd_mid);
    if (pd_mid) resend_last = millis();
    pending_dm = false;
  }
  if (pending_adv) {
    the_mesh.sendAdvert();
    pending_adv = false;
  }
  if (pending_card) {
    bool ok = the_mesh.makeCard(card_hex, sizeof(card_hex));
    card_ready = ok;
    pending_card = false;
  }
  the_mesh.dmTick();
  the_mesh.rptTick();
  if (convs_dirty) { convs_dirty = false; saveConvs(); }

  retryTick();

  if (pending_tx != -100) {
    radio_driver.setTxPower((int8_t)pending_tx);
    pending_tx = -100;
  }
  if (pending_boost >= 0) {
    radio_driver.setRxBoostedGainMode(pending_boost == 1);
    pending_boost = -1;
  }
#ifdef HELTEC_LORA_V4
  if (pending_fem >= 0) {
    board.setLoRaFemLnaEnabled(pending_fem == 1);
    pending_fem = -1;
  }
#endif

  // channel / region switch from the web page
  if (pending_switch) {
    if (sw_set_channel) strcpy(prefs.channel, sw_channel);
    if (sw_set_def) strcpy(prefs.scope, strcmp(sw_scope, "-") == 0 ? "" : sw_scope);   // "-" (no region) is an empty default region
    if (sw_set_scope) {   // empty: the group follows the default region again; "-": explicitly no region
      const char* g = sw_for[0] ? sw_for : prefs.channel;
      if (!sw_scope[0]) gsDel(g);
      else if (strcmp(sw_scope, "-") == 0) gsSet(g, "");
      else gsSet(g, sw_scope);
    }
    if (sw_set_channel || sw_set_def || (sw_set_scope && (!sw_for[0] || strcmp(sw_for, prefs.channel) == 0))) retryClearAll();   // pending resends belong to the old channel or region
    the_mesh.applyChannel(prefs.channel, groupScope(prefs.channel).c_str(), prefs.scope);
    savePrefs(prefs);
    pending_switch = false;
  }

  // favourite channels from the web page: listen to them in the background
  if (pending_store) {
    xSemaphoreTake(mtx, portMAX_DELAY);
    String v = store_pending;
    pending_store = false;
    xSemaphoreGive(mtx);
    if (v != store_csv) {
      xSemaphoreTake(mtx, portMAX_DELAY);   // the web task reads this list
      parseStore(v);
      xSemaphoreGive(mtx);
      saveStore();
      the_mesh.refreshChannels();
    }
  }

  // private channel key from the web page: keep it, and listen on the channel with its new key
  if (pending_key) {
    char nm[24];
    uint8_t v[16];
    xSemaphoreTake(mtx, portMAX_DELAY);
    strcpy(nm, pk_name);
    memcpy(v, pk_val, 16);
    bool rm = pk_remove;
    pending_key = false;
    keySet(nm, rm ? nullptr : v);
    xSemaphoreGive(mtx);
    memset(v, 0, sizeof(v));
    saveKeys();
    if (strcmp(nm, prefs.channel) == 0) retryClearAll();   // pending resends were meant for the old key
    the_mesh.applyChannel(prefs.channel, groupScope(prefs.channel).c_str(), prefs.scope);
  }

  // identity import from the web page: save, then restart (the new identity is read at boot)
  if (pending_idimport) {
    mesh::LocalIdentity id;
    id.readFrom(pending_prv, 64);   // the public key is derived from the private one
    IdentityStore store(SPIFFS, "/identity");
    store.save("_main", id);
    memset(pending_prv, 0, sizeof(pending_prv));
    pending_idimport = false;
    restart_at = millis() + 1500;
  }

  // settings from web page
  if (pending_save) {
    savePrefs(pending_prefs);
    if (pending_host_set) { hostSave(pending_host); pending_host_set = false; }
    pending_save = false;
    restart_at = millis() + 1500;
  }
  if (restart_at && (int32_t)(millis() - restart_at) > 0) ESP.restart();

  // wifi was down at boot (e.g. router still starting after a power cut): retry by rebooting,
  // but only when saved credentials exist and nobody is using the setup page
  if (ap_mode && prefs.ssid[0] && millis() > 300000 && millis() - last_web > 300000) ESP.restart();

  // clock: only a real answer from an NTP server counts (see ntpStart), never "the clock looks filled in"
  static uint8_t ntp_n = 0;     // attempts that got no answer
  static uint32_t ntp_last = 0; // the last answer; after the first one SNTP asks again every hour by itself
  static uint8_t ntp_quiet = 0;
  if (ntp_got) {
    ntp_got = false;
    ntp_last = millis();
    ntp_quiet = 0;
    uint32_t t = (uint32_t)time(nullptr);
    if (t > 1700000000UL && t < 4000000000UL && t + 86400UL > (uint32_t)BUILD_EPOCH) {   // a router that has no time itself could hand out nonsense: never before this firmware was built
      rtc_clock.setCurrentTime(t);
      if (!ntp_ok) DLOG.printf("NTP: tijd gezet via %s (%s)\n", (ntp_try & 3) == 1 && ntp_gw[0] ? "je router" : "internet", ntpName(ntp_try));
      ntp_ok = true;
    } else DLOG.printf("NTP: %s geeft een onmogelijke tijd, overgeslagen\n", ntpName(ntp_try));
  } else if (!ntp_ok && millis() - ntp_at > (ntp_n < 4 ? 20000UL : 300000UL)) {
    ntp_at = millis();   // no answer: the next server. The first round quickly (20 s each), after that one every 5 minutes. The log says why (filter on NTP).
    if (WiFi.status() != WL_CONNECTED) { if (ntp_n < 255) ntp_n++; DLOG.println("NTP: nog geen tijd: geen wifi"); }
    else {
      DLOG.printf("NTP: %s antwoordt niet\n", ntpName(ntp_try));
      if (ntp_n < 255) ntp_n++;
      if (ntp_n == 4) xTaskCreate(ntpWhy, "ntpwhy", 4096, NULL, 1, NULL);   // everybody was asked once
      ntp_try++;
      ntpStart();
    }
  } else if (ntp_ok && millis() - ntp_last > 4 * 3600000UL) {   // four hours without an answer: another server, and the next time also a new wifi connection (it can look connected and be dead)
    ntp_last = millis();
    if (WiFi.status() == WL_CONNECTED) {
      DLOG.println("NTP: vier uur geen antwoord, andere server");
      ntp_try++;
      ntpStart();
      if (ntp_quiet < 250) ntp_quiet++;
      if (ntp_quiet >= 2 && millis() - last_web > 600000UL) wifiAgain();   // not while somebody uses the page: then the wifi works
    }
  }
}
