/*
 * Sonar Mapper: single-file sketch for the Arduino IDE.
 *
 * Sweeps an RCWL-1601 ultrasonic sensor across 0-180 degrees on a servo and
 * serves a live polar map. Open the map from a phone or laptop.
 *
 * Board:      ESP32 Dev Module (or any ESP32 DevKit)
 * Libraries (Library Manager, or Sketch > Include Library > Manage):
 *   - ESP32Servo
 *   - AsyncTCP                   (ESP32Async fork: https://github.com/ESP32Async/AsyncTCP)
 *   - ESPAsyncWebServer          (ESP32Async fork: https://github.com/ESP32Async/ESPAsyncWebServer)
 *
 * Wiring (same as firmware/include/config.h):
 *   RCWL-1601 VCC -> 3.3 V, GND -> GND, TRIG -> GPIO 26, ECHO -> GPIO 27
 *   Servo signal  -> GPIO 18, servo power and ground shared with the ESP32
 *
 * Use:
 *   1. Flash this sketch.
 *   2. On the phone, join Wi-Fi "sonar-mapper" (password below).
 *   3. Open http://192.168.4.1 in the browser.
 *
 * The web page is embedded below and is generated from web-prototype/draft/
 * (index.html, style.css, app.js). The only change is the footer text.
 */

#include <WiFi.h>
#include <cstring>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>

// ---------------------------------------------------------------------------
// Settings (keep in sync with firmware/include/config.h)
// ---------------------------------------------------------------------------
const int SERIAL_BAUD = 115200;

// Sonar: RCWL-1601 (trigger/echo mode, powered from the 3.3 V rail)
const int SONAR_TRIG_PIN = 26;               // output: 10 us HIGH pulse starts a ping
const int SONAR_ECHO_PIN = 27;               // input: HIGH for the round-trip time
const unsigned long SONAR_ECHO_TIMEOUT_US = 30000UL;  // ~5 m round trip
const int SONAR_MAX_CM = 400;                // readings beyond this are "no reading"

// Servo (PWM)
const int SERVO_PIN = 18;
const int SERVO_MIN_US = 500;                // pulse width at 0 degrees
const int SERVO_MAX_US = 2400;               // pulse width at 180 degrees

// Sweep
const int SWEEP_MIN_DEG = 0;
const int SWEEP_MAX_DEG = 180;
const int SWEEP_STEP_DEG = 2;                // degrees per step
const unsigned long SWEEP_DWELL_MS = 30;     // settle time before each reading

// Wi-Fi
// true  = the ESP32 creates its own network (phone joins it; map at http://192.168.4.1)
// false = the ESP32 joins an existing network named WIFI_STA_SSID
const bool WIFI_USE_AP = true;
const char* WIFI_AP_SSID = "sonar-mapper";
const char* WIFI_AP_PASS = "sonarmap123";    // 8+ characters, or "" for an open network
const char* WIFI_STA_SSID = "your-network";  // only used when WIFI_USE_AP is false
const char* WIFI_STA_PASS = "your-password";
const unsigned long WIFI_STA_TIMEOUT_MS = 15000;

// ---------------------------------------------------------------------------
// Sonar
// ---------------------------------------------------------------------------
const int SONAR_NO_READING = -1;

void sonarInit() {
  pinMode(SONAR_TRIG_PIN, OUTPUT);
  digitalWrite(SONAR_TRIG_PIN, LOW);
  pinMode(SONAR_ECHO_PIN, INPUT);
}

// Fires one ping and returns the distance in cm, or SONAR_NO_READING.
int sonarReadCm() {
  digitalWrite(SONAR_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(SONAR_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(SONAR_TRIG_PIN, LOW);

  // pulseIn returns 0 on timeout. The echo is the round trip, so halve it.
  unsigned long us = pulseIn(SONAR_ECHO_PIN, HIGH, SONAR_ECHO_TIMEOUT_US);
  if (us == 0) return SONAR_NO_READING;

  int cm = (int)(us * 0.0343f / 2.0f + 0.5f);
  if (cm > SONAR_MAX_CM) return SONAR_NO_READING;
  return cm;
}

// ---------------------------------------------------------------------------
// Servo sweep: 0 -> 180 -> 0, one step at a time
// ---------------------------------------------------------------------------
Servo servo;
int sweepPos = SWEEP_MIN_DEG;
int sweepDir = +1;
unsigned long lastMoveMs = 0;

void sweepInit() {
  servo.setPeriodHertz(50);  // standard hobby servo: 50 Hz
  servo.attach(SERVO_PIN, SERVO_MIN_US, SERVO_MAX_US);
  sweepPos = SWEEP_MIN_DEG;
  servo.write(sweepPos);
  lastMoveMs = millis();
}

bool sweepSettled() {
  return millis() - lastMoveMs >= SWEEP_DWELL_MS;
}

void sweepAdvance() {
  sweepPos += sweepDir * SWEEP_STEP_DEG;
  if (sweepPos >= SWEEP_MAX_DEG) {
    sweepPos = SWEEP_MAX_DEG;
    sweepDir = -1;
  } else if (sweepPos <= SWEEP_MIN_DEG) {
    sweepPos = SWEEP_MIN_DEG;
    sweepDir = +1;
  }
  servo.write(sweepPos);
  lastMoveMs = millis();
}

// ---------------------------------------------------------------------------
// Web server, WebSocket, and Wi-Fi
// ---------------------------------------------------------------------------
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
extern const char INDEX_HTML[];  // the page, defined at the bottom of this file

void startWifi() {
  if (WIFI_USE_AP) {
    WiFi.mode(WIFI_AP);
    // softAP needs an 8+ character password; nullptr makes the network open
    WiFi.softAP(WIFI_AP_SSID, strlen(WIFI_AP_PASS) > 0 ? WIFI_AP_PASS : nullptr);
    Serial.printf("Wi-Fi AP '%s' up, open http://%s\n", WIFI_AP_SSID,
                  WiFi.softAPIP().toString().c_str());
  } else {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASS);
    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_STA_TIMEOUT_MS) {
      delay(200);
    }
    if (WiFi.status() == WL_CONNECTED) {
      Serial.printf("Joined '%s', open http://%s\n", WIFI_STA_SSID,
                    WiFi.localIP().toString().c_str());
    } else {
      Serial.println("Wi-Fi join failed");
    }
  }
}

void onWsEvent(AsyncWebSocket*, AsyncWebSocketClient* client, AwsEventType type,
               void*, uint8_t*, size_t) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("WebSocket client %u connected\n", client->id());
  }
}

// Sends one reading to every open page: {"angle":<deg>,"dist_cm":<cm or -1>,"t":<ms>}
void netPublish(int angleDeg, int distCm, unsigned long tMs) {
  ws.cleanupClients();
  if (ws.count() == 0) return;  // nobody listening

  char buf[80];
  snprintf(buf, sizeof(buf), "{\"angle\":%d,\"dist_cm\":%d,\"t\":%lu}", angleDeg, distCm, tMs);
  ws.textAll(buf);
}

void netInit() {
  startWifi();

  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send(200, "text/html", INDEX_HTML);
  });
  server.onNotFound([](AsyncWebServerRequest* request) {
    request->send(404, "text/plain", "not found");
  });
  server.begin();
}

// ---------------------------------------------------------------------------
// Main program
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(SERIAL_BAUD);
  sonarInit();
  sweepInit();
  netInit();
}

void loop() {
  // Each step: wait for the servo to settle, take one reading, send it, then move on.
  if (sweepSettled()) {
    int angle = sweepPos;
    int distCm = sonarReadCm();
    netPublish(angle, distCm, millis());
    sweepAdvance();
  }
}

// ---------------------------------------------------------------------------
// Web page (generated from web-prototype/draft/; do not edit by hand)
// ---------------------------------------------------------------------------
extern const char INDEX_HTML[] = R"PAGE(<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Sonar Mapper (draft)</title>
  <style>
:root {
  --bg: #0d1117;
  --fg: #e6edf3;
  --muted: #8b949e;
  --line: #30363d;
  --accent: #3fb950;
  --warn: #d29922;
  --bad: #f85149;
  --panel: #161b22;
}

* { box-sizing: border-box; }

body {
  margin: 0;
  padding: 0 16px 24px;
  background: var(--bg);
  color: var(--fg);
  font-family: system-ui, -apple-system, "Segoe UI", Roboto, sans-serif;
  line-height: 1.4;
}

button, input {
  font: inherit;
}

button {
  background: var(--panel);
  color: var(--fg);
  border: 1px solid var(--muted);
  border-radius: 6px;
  padding: 6px 12px;
  cursor: pointer;
}

button:hover,
button:focus-visible { border-color: var(--accent); outline: none; }

button[aria-pressed="true"] { border-color: var(--warn); }

input {
  background: var(--bg);
  color: var(--fg);
  border: 1px solid var(--line);
  border-radius: 6px;
  padding: 6px 10px;
  min-width: 0;
  flex: 1 1 160px;
}

input:focus-visible { border-color: var(--accent); outline: none; }

/* ---- top bar ---- */
.topbar {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 8px 12px;
  padding: 12px 0;
}

h1 {
  margin: 0;
  font-size: 1.25rem;
  margin-right: auto;
}

.draft-tag {
  font-size: 0.7rem;
  font-weight: 600;
  text-transform: uppercase;
  letter-spacing: 0.06em;
  color: var(--warn);
  border: 1px solid var(--warn);
  border-radius: 4px;
  padding: 1px 6px;
  vertical-align: middle;
}

.status {
  color: var(--muted);
  font-size: 0.9rem;
}

.status[data-state="live"]       { color: var(--accent); }
.status[data-state="demo"]       { color: var(--warn); }
.status[data-state="down"]       { color: var(--bad); }

/* ---- connection row ---- */
.connect {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 8px;
  padding: 0 0 12px;
  border-bottom: 1px solid var(--line);
  margin-bottom: 16px;
}

.connect label {
  color: var(--muted);
  font-size: 0.9rem;
}

/* ---- layout ---- */
.layout {
  display: grid;
  grid-template-columns: minmax(0, 1fr);
  gap: 16px;
  max-width: 1200px;
  margin: 0 auto;
}

@media (min-width: 900px) {
  .layout { grid-template-columns: minmax(0, 2fr) minmax(260px, 1fr); }
}

#radar {
  display: block;
  width: 100%;
  height: auto;
  background: var(--panel);
  border-radius: 8px;
}

/* ---- side panel ---- */
.stats {
  display: grid;
  grid-template-columns: max-content 1fr;
  gap: 6px 16px;
  margin: 0;
  background: var(--panel);
  border-radius: 8px;
  padding: 12px 16px;
  font-variant-numeric: tabular-nums;
}

.stats dt { color: var(--muted); }
.stats dd { margin: 0; text-align: right; }

.actions {
  display: flex;
  gap: 8px;
  margin: 12px 0;
}

.table-wrap {
  max-height: 320px;
  overflow: auto;
  background: var(--panel);
  border-radius: 8px;
}

table {
  width: 100%;
  border-collapse: collapse;
  font-size: 0.9rem;
  font-variant-numeric: tabular-nums;
}

caption {
  text-align: left;
  color: var(--muted);
  padding: 8px 12px;
  font-size: 0.85rem;
}

th, td {
  text-align: left;
  padding: 4px 12px;
  border-top: 1px solid var(--line);
}

th {
  position: sticky;
  top: 0;
  background: var(--panel);
  color: var(--muted);
  font-weight: 500;
  border-top: none;
}

footer {
  max-width: 1200px;
  margin: 24px auto 0;
  color: var(--muted);
  font-size: 0.85rem;
}

footer code {
  color: var(--fg);
}
</style>
</head>
<body>
  <header class="topbar">
    <h1>Sonar Mapper <span class="draft-tag">draft</span></h1>
    <span id="status" class="status" data-state="connecting" role="status" aria-live="polite">connecting…</span>
  </header>

  <section class="connect" aria-label="Connection">
    <label for="host">ESP32 address</label>
    <input id="host" type="text" placeholder="192.168.4.1" autocomplete="off" spellcheck="false">
    <button id="connect" type="button">Connect</button>
    <button id="demo-toggle" type="button" aria-pressed="false">Demo mode</button>
  </section>

  <main class="layout">
    <section class="map-card">
      <canvas id="radar" width="800" height="440" aria-label="Live polar distance map"></canvas>
    </section>

    <aside class="side">
      <dl class="stats">
        <dt>angle</dt><dd id="s-angle">–</dd>
        <dt>distance</dt><dd id="s-dist">–</dd>
        <dt>rate (5 s avg)</dt><dd id="s-rate">–</dd>
        <dt>no echo</dt><dd id="s-noecho">–</dd>
        <dt>last update</dt><dd id="s-age">–</dd>
        <dt>readings</dt><dd id="s-count">0</dd>
      </dl>

      <div class="actions">
        <button id="clear" type="button">Clear</button>
        <button id="export" type="button">Export CSV</button>
      </div>

      <div class="table-wrap">
        <table>
          <caption>Latest readings</caption>
          <thead>
            <tr><th scope="col">time</th><th scope="col">angle</th><th scope="col">distance</th></tr>
          </thead>
          <tbody id="log-body"></tbody>
        </table>
      </div>
    </aside>
  </main>

  <footer>
    Live from the ESP32 over Wi-Fi.
  </footer>

  <script>
// Sonar Mapper draft UI. Same WebSocket protocol as firmware/data/app.js:
//   {"angle": <deg>, "dist_cm": <cm or -1>, "t": <ms>}
// Adds: a readings table, rate and no-echo stats, CSV export, and a box to
// type the ESP32 address (useful in station mode).
// TODO(web): start/stop sweep controls need firmware support (see TODO(net) in net.cpp).
(() => {
  "use strict";

  // ---- settings ----
  const CONFIG = {
    maxCm: 400,            // outer ring of the map (matches SONAR_MAX_CM)
    ringStepCm: 100,
    fadeMs: 4000,          // how long a point stays visible on the map
    maxPoints: 3000,       // points kept for drawing
    logMax: 20000,         // readings kept for CSV export
    tableRows: 15,         // rows shown in the readings table
    rateWindowMs: 5000,
    tickMs: 250,           // how often the side panel refreshes
    reconnectMs: 3000,
    demoAfterMs: 2000,     // wait this long for a WebSocket before demo starts
    demoStepMs: 30,        // matches SWEEP_DWELL_MS in firmware/include/config.h
    demoStepDeg: 2,        // matches SWEEP_STEP_DEG in firmware/include/config.h
  };
  const HOST_KEY = "sonar-mapper.host";

  // ---- DOM ----
  const $ = (id) => document.getElementById(id);
  const canvas = $("radar");
  const ctx = canvas.getContext("2d");
  const statusEl = $("status");
  const hostInput = $("host");
  const connectBtn = $("connect");
  const demoBtn = $("demo-toggle");
  const clearBtn = $("clear");
  const exportBtn = $("export");
  const logBody = $("log-body");
  const el = {
    angle: $("s-angle"),
    dist: $("s-dist"),
    rate: $("s-rate"),
    noEcho: $("s-noecho"),
    age: $("s-age"),
    count: $("s-count"),
  };

  // ---- state ----
  const points = [];     // drawn on the map: { angle, dist, seen }
  const log = [];        // every reading this session: { wall, espT, angle, dist }
  const recent = [];     // receive times (performance.now) for the rate figure
  let stats = { total: 0, noEcho: 0 };
  let lastRx = 0;
  let sweepAngle = 0;
  let tableDirty = false;
  let socket = null;
  let retryTimer = null;
  let demoTimer = null;
  let forcedDemo = new URLSearchParams(location.search).has("demo");

  // ---- geometry: angle 0 = left edge, 180 = right edge, arc opens upward ----
  const cx = () => canvas.width / 2;
  const cy = () => canvas.height - 20;
  const radius = () => cy() - 20;

  function polarToXY(angleDeg, distCm) {
    const r = (distCm / CONFIG.maxCm) * radius();
    const theta = Math.PI * (1 - angleDeg / 180);
    return [cx() + r * Math.cos(theta), cy() - r * Math.sin(theta)];
  }

  // ---- map drawing ----
  function drawGrid() {
    ctx.strokeStyle = "#30363d";
    ctx.fillStyle = "#8b949e";
    ctx.lineWidth = 1;
    ctx.font = "12px system-ui, sans-serif";

    for (let d = CONFIG.ringStepCm; d <= CONFIG.maxCm; d += CONFIG.ringStepCm) {
      const r = (d / CONFIG.maxCm) * radius();
      ctx.beginPath();
      ctx.arc(cx(), cy(), r, Math.PI, 2 * Math.PI);
      ctx.stroke();
      ctx.fillText(`${d} cm`, cx() + 4, cy() - r - 2);
    }

    for (let a = 0; a <= 180; a += 30) {
      const [x, y] = polarToXY(a, CONFIG.maxCm);
      ctx.beginPath();
      ctx.moveTo(cx(), cy());
      ctx.lineTo(x, y);
      ctx.stroke();
      ctx.fillText(`${a}°`, x + (a === 0 ? -28 : a === 180 ? 6 : 0), y - 6);
    }
  }

  function drawPoints(now) {
    while (points.length && now - points[0].seen > CONFIG.fadeMs) points.shift();
    for (const p of points) {
      const alpha = 1 - (now - p.seen) / CONFIG.fadeMs;
      const [x, y] = polarToXY(p.angle, p.dist);
      ctx.fillStyle = `rgba(63, 185, 80, ${alpha.toFixed(3)})`;
      ctx.fillRect(x - 2, y - 2, 4, 4);
    }
  }

  function drawSweepLine() {
    const [x, y] = polarToXY(sweepAngle, CONFIG.maxCm);
    ctx.strokeStyle = "rgba(63, 185, 80, 0.6)";
    ctx.lineWidth = 2;
    ctx.beginPath();
    ctx.moveTo(cx(), cy());
    ctx.lineTo(x, y);
    ctx.stroke();
  }

  function render() {
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    drawGrid();
    drawPoints(performance.now());
    drawSweepLine();
    requestAnimationFrame(render);
  }

  // ---- data handling ----
  function handleReading(msg) {
    if (typeof msg.angle !== "number" || typeof msg.dist_cm !== "number") return;

    const now = performance.now();
    sweepAngle = msg.angle;
    lastRx = now;
    recent.push(now);

    stats.total++;
    const noEcho = msg.dist_cm < 0;
    if (noEcho) stats.noEcho++;

    log.push({ wall: Date.now(), espT: msg.t ?? "", angle: msg.angle, dist: msg.dist_cm });
    if (log.length > CONFIG.logMax) log.shift();
    tableDirty = true;

    el.angle.textContent = `${msg.angle}°`;
    el.dist.textContent = noEcho ? "no echo" : `${msg.dist_cm} cm`;

    if (!noEcho && msg.dist_cm <= CONFIG.maxCm) {
      points.push({ angle: msg.angle, dist: msg.dist_cm, seen: now });
      if (points.length > CONFIG.maxPoints) points.shift();
    }
  }

  // ---- side panel (refreshed on a timer, not per message) ----
  function readingsPerSecond(now) {
    while (recent.length && now - recent[0] > CONFIG.rateWindowMs) recent.shift();
    return recent.length / (CONFIG.rateWindowMs / 1000);
  }

  function renderTable() {
    if (!tableDirty) return;
    tableDirty = false;
    const rows = log.slice(-CONFIG.tableRows).reverse();
    const frag = document.createDocumentFragment();
    for (const r of rows) {
      const tr = document.createElement("tr");
      const cells = [
        new Date(r.wall).toLocaleTimeString(),
        `${r.angle}°`,
        r.dist < 0 ? "no echo" : `${r.dist} cm`,
      ];
      for (const text of cells) {
        const td = document.createElement("td");
        td.textContent = text;
        tr.appendChild(td);
      }
      frag.appendChild(tr);
    }
    logBody.replaceChildren(frag);
  }

  function renderStats() {
    const now = performance.now();
    el.rate.textContent = `${readingsPerSecond(now).toFixed(1)} /s`;
    el.noEcho.textContent = stats.total
      ? `${Math.round((100 * stats.noEcho) / stats.total)} %`
      : "–";
    el.age.textContent = lastRx ? `${((now - lastRx) / 1000).toFixed(1)} s ago` : "–";
    el.count.textContent = String(stats.total);
  }

  function tick() {
    renderStats();
    renderTable();
  }

  function clearSession() {
    log.length = 0;
    points.length = 0;
    recent.length = 0;
    stats = { total: 0, noEcho: 0 };
    lastRx = 0;
    tableDirty = true;
    el.angle.textContent = "–";
    el.dist.textContent = "–";
    tick();
  }

  function exportCsv() {
    const lines = ["time_iso,esp_t_ms,angle_deg,dist_cm"];
    for (const r of log) {
      lines.push(`${new Date(r.wall).toISOString()},${r.espT},${r.angle},${r.dist}`);
    }
    const blob = new Blob([lines.join("\n") + "\n"], { type: "text/csv" });
    const stamp = new Date().toISOString().slice(0, 19).replace(/[:T]/g, "-");
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = `sonar-mapper_${stamp}.csv`;
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  }

  // ---- status ----
  // state: "live" | "demo" | "connecting" | "down"
  function setStatus(text, state) {
    statusEl.textContent = text;
    statusEl.dataset.state = state;
  }

  // ---- demo mode: fake sweep with a wall and one object ----
  let demoAngle = 0;
  let demoDir = 1;

  function demoTick() {
    demoAngle += demoDir * CONFIG.demoStepDeg;
    if (demoAngle >= 180) { demoAngle = 180; demoDir = -1; }
    if (demoAngle <= 0) { demoAngle = 0; demoDir = 1; }

    let dist = 150 + 40 * Math.sin((demoAngle * Math.PI) / 45);   // curved wall
    if (demoAngle >= 60 && demoAngle <= 75) dist = 70;            // "object"
    dist += (Math.random() - 0.5) * 4;                            // sensor noise
    if (Math.random() < 0.03) dist = -1;                          // occasional dropout

    handleReading({ angle: demoAngle, dist_cm: Math.round(dist), t: Math.round(performance.now()) });
  }

  function startDemo(label) {
    if (!demoTimer) demoTimer = setInterval(demoTick, CONFIG.demoStepMs);
    setStatus(label, "demo");
  }

  function stopDemo() {
    if (!demoTimer) return;
    clearInterval(demoTimer);
    demoTimer = null;
  }

  // ---- WebSocket connection ----
  function stopSocket() {
    clearTimeout(retryTimer);
    retryTimer = null;
    if (socket) {
      socket.onopen = socket.onmessage = socket.onclose = null;
      socket.close();
      socket = null;
    }
  }

  function scheduleRetry() {
    clearTimeout(retryTimer);
    retryTimer = setTimeout(connect, CONFIG.reconnectMs);
  }

  function connect() {
    clearTimeout(retryTimer);
    if (forcedDemo) return;

    const typed = hostInput.value.trim();

    // Opened from disk with no address typed: there is no ESP32 to reach.
    if (location.protocol === "file:" && !typed) {
      startDemo("demo (opened from file)");
      return;
    }

    const target = typed || location.host;
    setStatus(`connecting to ${target}…`, "connecting");

    let ws;
    try {
      ws = new WebSocket(`ws://${target}/ws`);
    } catch (err) {
      startDemo("demo (bad address)");
      scheduleRetry();
      return;
    }
    socket = ws;

    let opened = false;
    const fallback = setTimeout(() => {
      if (!opened) startDemo("demo (no ESP32 answering)");
    }, CONFIG.demoAfterMs);

    ws.onopen = () => {
      opened = true;
      clearTimeout(fallback);
      stopDemo();
      setStatus(`live · ${target}`, "live");
    };

    ws.onmessage = (ev) => {
      try {
        handleReading(JSON.parse(ev.data));
      } catch (err) {
        console.warn("bad message", ev.data);
      }
    };

    ws.onclose = () => {
      clearTimeout(fallback);
      socket = null;
      startDemo("demo · reconnecting…");
      scheduleRetry();
    };
  }

  // ---- buttons and inputs ----
  function updateButtons() {
    demoBtn.textContent = forcedDemo ? "Stop demo" : "Demo mode";
    demoBtn.setAttribute("aria-pressed", String(forcedDemo));
  }

  function loadHost() {
    try { return localStorage.getItem(HOST_KEY) || ""; } catch (err) { return ""; }
  }

  function saveHost(value) {
    try { localStorage.setItem(HOST_KEY, value); } catch (err) { /* private window: skip */ }
  }

  function connectNow() {
    forcedDemo = false;
    updateButtons();
    saveHost(hostInput.value.trim());
    stopSocket();
    stopDemo();
    connect();
  }

  connectBtn.addEventListener("click", connectNow);
  hostInput.addEventListener("keydown", (ev) => {
    if (ev.key === "Enter") connectNow();
  });

  demoBtn.addEventListener("click", () => {
    forcedDemo = !forcedDemo;
    updateButtons();
    if (forcedDemo) {
      stopSocket();
      startDemo("demo (forced)");
    } else {
      stopDemo();
      connect();
    }
  });

  clearBtn.addEventListener("click", clearSession);
  exportBtn.addEventListener("click", exportCsv);

  // ---- start ----
  hostInput.value = loadHost();
  updateButtons();
  if (forcedDemo) {
    startDemo("demo (forced)");
  } else {
    connect();
  }
  requestAnimationFrame(render);
  setInterval(tick, CONFIG.tickMs);
})();
</script>
</body>
</html>
)PAGE";
