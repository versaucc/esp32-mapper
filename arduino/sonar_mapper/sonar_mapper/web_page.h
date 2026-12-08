// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/. Included by web.cpp only.
// Placeholders {{FW_VERSION}} and {{BUILD_NAME}} are filled in by web.cpp when the page is served.
#pragma once

const char INDEX_HTML[] = R"PAGE(<!doctype html>
<html lang="en">
<head>
  <!-- Generated with Claude Code (AI-assisted). -->
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Sonar Mapper</title>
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
  --s1: #3fb950;     /* sensor 1 colour */
  --s2: #58a6ff;     /* sensor 2 colour */
}

* { box-sizing: border-box; }

[hidden] { display: none !important; }

body {
  margin: 0;
  padding: 0 16px 24px;
  background: var(--bg);
  color: var(--fg);
  font-family: system-ui, -apple-system, "Segoe UI", Roboto, sans-serif;
  line-height: 1.4;
}

button, input { font: inherit; }

button {
  background: var(--panel);
  color: var(--fg);
  border: 1px solid var(--muted);
  border-radius: 6px;
  padding: 8px 14px;
  cursor: pointer;
}
button:hover:not(:disabled), button:focus-visible { border-color: var(--accent); outline: none; }
button:disabled { opacity: 0.45; cursor: default; }
button.primary { border-color: var(--accent); color: var(--accent); font-weight: 600; }

input {
  background: var(--bg);
  color: var(--fg);
  border: 1px solid var(--line);
  border-radius: 6px;
  padding: 6px 8px;
  min-width: 0;
  width: 100%;
}
input:focus-visible { border-color: var(--accent); outline: none; }

.topbar {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 8px 12px;
  padding: 12px 0;
}
h1 { margin: 0; font-size: 1.25rem; margin-right: auto; }
h2 { font-size: 1rem; margin: 18px 0 8px; }
h3 { font-size: 0.95rem; margin: 16px 0 8px; }

.pill {
  font-size: 0.85rem;
  color: var(--muted);
  border: 1px solid var(--line);
  border-radius: 999px;
  padding: 2px 10px;
}
.pill[data-state="live"] { color: var(--accent); border-color: var(--accent); }
.pill[data-state="down"] { color: var(--bad); border-color: var(--bad); }
.pill[data-state="busy"] { color: var(--warn); border-color: var(--warn); }

.muted { color: var(--muted); font-size: 0.9rem; }

.controls {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  align-items: center;
  padding: 0 0 12px;
  border-bottom: 1px solid var(--line);
  margin-bottom: 16px;
}
.controls .spacer { flex: 1 1 auto; }

#notice {
  min-height: 1.2em;
  color: var(--bad);
  font-size: 0.9rem;
  margin: -8px 0 10px;
}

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

.map-wrap { position: relative; }
#radar {
  display: block;
  width: 100%;
  height: auto;
  background: var(--panel);
  border-radius: 8px;
  touch-action: manipulation;
}
.hint {
  position: absolute;
  left: 50%;
  top: 40%;
  transform: translate(-50%, -50%);
  color: var(--fg);
  background: rgba(13, 17, 23, 0.85);
  border: 1px solid var(--line);
  border-radius: 8px;
  padding: 10px 16px;
  text-align: center;
  pointer-events: none;
  max-width: 90%;
}
.tip {
  position: absolute;
  transform: translate(-50%, calc(-100% - 12px));
  background: var(--bg);
  border: 1px solid var(--accent);
  border-radius: 6px;
  padding: 4px 8px;
  font-size: 0.85rem;
  font-variant-numeric: tabular-nums;
  pointer-events: none;
  white-space: nowrap;
}

.legend {
  display: flex;
  flex-wrap: wrap;
  gap: 4px 16px;
  margin-top: 8px;
  font-size: 0.85rem;
  color: var(--muted);
}
.swatch {
  display: inline-block;
  width: 10px;
  height: 10px;
  border-radius: 50%;
  margin-right: 6px;
  vertical-align: middle;
  background: var(--s1);
}
.swatch.s2 { background: var(--s2); }

.nearest {
  background: var(--panel);
  border-radius: 8px;
  padding: 12px 16px;
  border-left: 4px solid var(--warn);
}
.nearest .label { color: var(--muted); font-size: 0.85rem; text-transform: uppercase; letter-spacing: 0.05em; }
.nearest .big { font-size: 2.4rem; font-weight: 700; font-variant-numeric: tabular-nums; line-height: 1.1; }

.stats {
  display: grid;
  grid-template-columns: max-content 1fr;
  gap: 6px 16px;
  margin: 12px 0 0;
  background: var(--panel);
  border-radius: 8px;
  padding: 12px 16px;
  font-variant-numeric: tabular-nums;
}
.stats dt { color: var(--muted); }
.stats dd { margin: 0; text-align: right; }

.table-wrap {
  max-height: 260px;
  overflow: auto;
  background: var(--panel);
  border-radius: 8px;
}
.table-wrap.tall { max-height: 420px; }
table {
  width: 100%;
  border-collapse: collapse;
  font-size: 0.9rem;
  font-variant-numeric: tabular-nums;
}
th, td {
  text-align: left;
  padding: 4px 10px;
  border-top: 1px solid var(--line);
  white-space: nowrap;
}
th {
  position: sticky;
  top: 0;
  background: var(--panel);
  color: var(--muted);
  font-weight: 500;
  border-top: none;
}
td input { padding: 3px 6px; font-size: 0.9rem; }
td.pass { color: var(--accent); font-weight: 600; }
td.fail { color: var(--bad); font-weight: 600; }

.test-panel {
  max-width: 1200px;
  margin: 28px auto 0;
  border-top: 1px solid var(--line);
  padding-top: 8px;
}
.test-panel .actions, .row-line {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  align-items: center;
  margin: 10px 0;
}
.test-panel label { color: var(--muted); font-size: 0.9rem; }
.row-line label { display: flex; align-items: center; gap: 6px; }
.row-line input { width: 110px; }
.overall { font-weight: 600; margin-left: auto; }

footer {
  max-width: 1200px;
  margin: 24px auto 0;
  color: var(--muted);
  font-size: 0.85rem;
}
footer code { color: var(--fg); }
  </style>
</head>
<body>
  <header class="topbar">
    <h1>Sonar Mapper</h1>
    <span id="homed" class="muted">Not homed</span>
    <span id="state" class="pill" data-state="busy">starting…</span>
    <span id="link" class="pill" data-state="down" role="status" aria-live="polite">connecting…</span>
  </header>

  <section class="controls" aria-label="Controls">
    <button id="btn-start" class="primary" type="button" disabled>Start Sweep</button>
    <button id="btn-stop" type="button" disabled>Stop</button>
    <button id="btn-clear" type="button">Clear Map</button>
    <span class="spacer"></span>
    <button id="btn-export" type="button">Export readings CSV</button>
  </section>
  <div id="notice" role="alert"></div>

  <main class="layout">
    <section aria-label="Map">
      <div class="map-wrap">
        <canvas id="radar" width="800" height="440" aria-label="Polar map of the room, 2 m radius"></canvas>
        <div id="hint" class="hint">Press Start Sweep to map the room</div>
        <div id="tip" class="tip" hidden></div>
      </div>
      <div id="legend" class="legend" hidden>
        <span><i class="swatch"></i>sensor 1: faces the servo angle</span>
        <span><i class="swatch s2"></i>sensor 2: faces the servo angle + <span id="legend-offset">180</span>°</span>
      </div>
    </section>

    <aside>
      <div class="nearest" aria-live="polite">
        <div class="label">Nearest object</div>
        <div id="nearest-dist" class="big">–</div>
        <div id="nearest-text" class="muted">No object yet</div>
      </div>

      <dl class="stats">
        <dt>angle now</dt><dd id="s-angle">–</dd>
        <dt>objects</dt><dd id="s-objects">0</dd>
        <dt>sweeps done</dt><dd id="s-sweeps">0</dd>
        <dt>sensor 1</dt><dd id="s-sensor1">–</dd>
        <dt id="row-sensor2" hidden>sensor 2</dt><dd id="s-sensor2" hidden>–</dd>
        <dt>last update</dt><dd id="s-age">–</dd>
      </dl>

      <h2>Objects (latest pass)</h2>
      <div class="table-wrap">
        <table>
          <thead><tr><th scope="col">#</th><th scope="col">angle</th><th scope="col">distance</th></tr></thead>
          <tbody id="obj-body"></tbody>
        </table>
      </div>

      <h2>Latest readings</h2>
      <div class="table-wrap">
        <table>
          <thead><tr><th scope="col">time</th><th scope="col">sensor</th><th scope="col">angle</th><th scope="col">distance</th></tr></thead>
          <tbody id="log-body"></tbody>
        </table>
      </div>
    </aside>
  </main>

  <section id="test-panel" class="test-panel" hidden aria-label="Test tools">
    <h2>Test tools (R1 accuracy)</h2>
    <p class="muted">Place the panel at the trial position, then press Run. Pass means angle error is within the R1 tolerance.</p>
    <div class="actions">
      <button id="btn-add-row" type="button">Add row</button>
      <button id="btn-download" type="button">Download CSV</button>
      <span id="overall" class="overall">Overall: not run</span>
    </div>
    <div class="table-wrap tall">
      <table>
        <thead>
          <tr>
            <th scope="col">Trial</th><th scope="col">True angle (°)</th><th scope="col">True distance (cm)</th>
            <th scope="col"></th><th scope="col">Displayed angle</th><th scope="col">Displayed distance</th>
            <th scope="col">Angle error</th><th scope="col">Pass/Fail</th>
          </tr>
        </thead>
        <tbody id="trial-body"></tbody>
      </table>
    </div>

    <h3>Clearance check</h3>
    <div class="row-line">
      <label>Sensor height (cm) <input id="height" type="number" min="0" step="0.5" inputmode="decimal"></label>
      <button id="btn-clearance" type="button">Run clearance check</button>
    </div>
    <div id="clearance-out" class="muted">Remove everything from in front of the sensor, type its height, then run the check. Any echo inside 150 cm is listed here.</div>
  </section>

  <footer>
    Sonar Mapper · firmware <code id="fw">{{FW_VERSION}}</code> · build <code id="build">{{BUILD_NAME}}</code>
  </footer>

  <script>
(() => {
  "use strict";

  const $ = (id) => document.getElementById(id);
  const canvas = $("radar");
  const ctx = canvas.getContext("2d");
  const linkEl = $("link");
  const stateEl = $("state");
  const homedEl = $("homed");
  const noticeEl = $("notice");
  const hintEl = $("hint");
  const tipEl = $("tip");
  const legendEl = $("legend");
  const btnStart = $("btn-start");
  const btnStop = $("btn-stop");
  const btnClear = $("btn-clear");
  const btnExport = $("btn-export");
  const objBody = $("obj-body");
  const logBody = $("log-body");
  const testPanel = $("test-panel");
  const trialBody = $("trial-body");
  const overallEl = $("overall");
  const heightIn = $("height");
  const clearOut = $("clearance-out");
  const el = {
    angle: $("s-angle"), objects: $("s-objects"), sweeps: $("s-sweeps"),
    sensor1: $("s-sensor1"), sensor2: $("s-sensor2"), age: $("s-age"),
    nearestDist: $("nearest-dist"), nearestText: $("nearest-text"),
  };

  const CONFIG = {
    mapCm: 200,            // replaced by the firmware's map_cm
    clearanceCm: 150,      // replaced by the firmware's clearance_cm
    offset2: 180,          // replaced by the firmware's offset2 (sensor 2 faces servo angle + this)
    ringStepCm: 50,
    fadeMs: 4000,
    logMax: 20000,
    tableRows: 15,
    reconnectMs: 2000,
    tickMs: 250,
    tipPx: 24,
    fullHeightPx: 600,     // ASSUMPTION: canvas height for the full circle (two sonars); the half circle keeps 440
    halfHeightPx: 440,     // canvas height for the half circle (one sonar)
  };

  // line colours by sensor (RGB, without alpha)
  const RGB = { 1: "63, 185, 80", 2: "88, 166, 255" };

  const DEFAULT_TRIALS = [
    ["R1", 0, 50], ["R2", 0, 150], ["R3", 90, 50], ["R4", 90, 150], ["R5", 180, 50], ["R6", 180, 150],
    ["A1", 30, 100], ["A2", 60, 100], ["A3", 90, 100], ["A4", 120, 100], ["A5", 150, 100], ["A6", 180, 100],
  ];

  // ---- state ----
  let socket = null;
  let retryTimer = null;
  let connected = false;
  let mode = "idle";
  let homed = false;
  let testEnabled = false;
  let fullCircle = false;   // true with two sonars: full 360 map instead of the half circle
  let sweepAngle = 90;      // servo angle, for the sweep line(s)
  let lastRx = 0;
  let stats = { total: 0, sweeps: 0 };
  const sensorStats = { 1: { rx: 0, noEcho: 0 }, 2: { rx: 0, noEcho: 0 } };
  const points = [];     // readings drawn on the map: { angle (map), dist, sensor, seen }
  const log = [];        // readings for CSV: { wall, espT, sensor, angle (map), dist }
  let objects = [];      // latest pass: { angle (map), dist, n, sensor }
  let clearance = null;  // { height, echoes: [...] }
  let pendingClearanceHeight = "";
  let tableDirty = true;
  let rows = DEFAULT_TRIALS.map(([id, ta, td]) => ({ id, ta, td, res: null }));
  let pendingId = null;
  let nextRowNo = 1;

  // ---- geometry ----
  // Angles increase counter-clockwise on screen: 0 = right edge, 90 = top, 180 = left edge, 270 = bottom.
  // This matches the servo: as the servo angle rises, the sweep line turns counter-clockwise.
  // ASSUMPTION: a rising servo angle is a counter-clockwise turn seen from above. If the bench shows
  // otherwise, flip the sign of theta in polarToXY and xyToPolar (and the labels below).
  // Half circle (one sonar): arc opens upward. Full circle (two sonars): centre is the middle of the canvas.
  const cx = () => canvas.width / 2;
  const cy = () => (fullCircle ? canvas.height / 2 : canvas.height - 20);
  const radius = () => (fullCircle ? canvas.height / 2 - 20 : cy() - 20);

  function polarToXY(angleDeg, distCm) {
    const r = (distCm / CONFIG.mapCm) * radius();
    const theta = Math.PI * angleDeg / 180;
    return [cx() + r * Math.cos(theta), cy() - r * Math.sin(theta)];
  }

  // Inverse of polarToXY. Returns angle in 0 to 360 and distance in cm.
  function xyToPolar(x, y) {
    const dx = x - cx();
    const dy = cy() - y;
    let angle = 180 * Math.atan2(dy, dx) / Math.PI;   // atan2 is -180..180, so this is folded into 0..360 below
    angle = ((angle % 360) + 360) % 360;
    const dist = (Math.hypot(dx, dy) / radius()) * CONFIG.mapCm;
    return { angle, dist };
  }

  // ---- drawing ----
  function drawGrid() {
    ctx.strokeStyle = "#30363d";
    ctx.fillStyle = "#8b949e";
    ctx.lineWidth = 1;
    ctx.font = "12px system-ui, sans-serif";
    for (let d = CONFIG.ringStepCm; d <= CONFIG.mapCm; d += CONFIG.ringStepCm) {
      const r = (d / CONFIG.mapCm) * radius();
      ctx.beginPath();
      if (fullCircle) ctx.arc(cx(), cy(), r, 0, 2 * Math.PI);
      else ctx.arc(cx(), cy(), r, Math.PI, 2 * Math.PI);
      ctx.stroke();
      ctx.fillText(`${d} cm`, cx() + 4, cy() - r - 2);
    }
    const spokes = fullCircle ? 12 : 7;     // every 30 degrees: 0..330, or 0..180
    for (let i = 0; i < spokes; i++) {
      const a = i * 30;
      const [x, y] = polarToXY(a, CONFIG.mapCm);
      ctx.beginPath();
      ctx.moveTo(cx(), cy());
      ctx.lineTo(x, y);
      ctx.stroke();
      const dx = a === 0 ? 6 : a === 180 ? -28 : 0;   // 0 is now on the right, 180 on the left
      const dy = a === 270 ? 14 : -6;      // the bottom label sits below its spoke
      ctx.fillText(`${a}°`, x + dx, y + dy);
    }
  }

  function drawPoints(now) {
    while (points.length && now - points[0].seen > CONFIG.fadeMs) points.shift();
    for (const p of points) {
      const alpha = 1 - (now - p.seen) / CONFIG.fadeMs;
      const [x, y] = polarToXY(p.angle, p.dist);
      ctx.fillStyle = `rgba(${RGB[p.sensor] || RGB[1]}, ${alpha.toFixed(3)})`;
      ctx.fillRect(x - 2, y - 2, 4, 4);
    }
  }

  function drawObjects() {
    const near = nearestObject();
    for (const o of objects) {
      const [x, y] = polarToXY(o.angle, o.dist);
      const isNear = o === near;
      ctx.beginPath();
      ctx.arc(x, y, isNear ? 10 : 7, 0, 2 * Math.PI);
      ctx.lineWidth = isNear ? 3 : 2;
      ctx.strokeStyle = isNear ? "#d29922" : "#3fb950";
      ctx.stroke();
      ctx.fillStyle = isNear ? "#d29922" : "#e6edf3";
      ctx.font = isNear ? "bold 13px system-ui, sans-serif" : "12px system-ui, sans-serif";
      ctx.fillText(`${o.dist} cm`, x + 12, y + 4);
    }
    ctx.lineWidth = 1;
  }

  function drawSpoke(deg, sensor) {
    const [x, y] = polarToXY(deg, CONFIG.mapCm);
    ctx.strokeStyle = `rgba(${RGB[sensor]}, 0.6)`;
    ctx.lineWidth = 2;
    ctx.beginPath();
    ctx.moveTo(cx(), cy());
    ctx.lineTo(x, y);
    ctx.stroke();
    ctx.lineWidth = 1;
  }

  // One line for the servo angle. With two sonars, a second line opposite it for sensor 2.
  function drawSweepLines() {
    drawSpoke(sweepAngle, 1);
    if (fullCircle) drawSpoke((sweepAngle + CONFIG.offset2) % 360, 2);
  }

  function render() {
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    drawGrid();
    drawPoints(performance.now());
    drawObjects();
    drawSweepLines();
    requestAnimationFrame(render);
  }

  function nearestObject() {
    let best = null;
    for (const o of objects) if (!best || o.dist < best.dist) best = o;
    return best;
  }

  // Switches between the half circle (one sonar) and the full circle (two sonars).
  function setLayout(full) {
    fullCircle = full;
    canvas.height = full ? CONFIG.fullHeightPx : CONFIG.halfHeightPx;
    legendEl.hidden = !full;
    $("row-sensor2").hidden = !full;
    el.sensor2.hidden = !full;
    $("legend-offset").textContent = String(CONFIG.offset2);
  }

  // ---- messages from the ESP32 ----
  function onHello(m) {
    CONFIG.mapCm = m.map_cm || CONFIG.mapCm;
    CONFIG.clearanceCm = m.clearance_cm || CONFIG.clearanceCm;
    if (typeof m.offset2 === "number") CONFIG.offset2 = m.offset2;
    testEnabled = !!m.test;
    testPanel.hidden = !testEnabled;
    $("fw").textContent = m.fw;
    $("build").textContent = m.build;
    setLayout(m.sonars === 2);
    renderTrials();
  }

  function onStatus(m) {
    mode = m.state;
    sweepAngle = m.angle;
    homed = !!m.homed;
    const labels = {
      idle: "idle",
      sweeping: "sweeping",
      testing: "running test",
      clearance: "clearance check",
      homing: "returning to 90°",
    };
    stateEl.textContent = labels[mode] || mode;
    stateEl.dataset.state = mode === "idle" ? "live" : "busy";
    homedEl.textContent = homed ? "Homed at 90°" : "Not homed";
    updateButtons();
    renderTrials();
  }

  function onReading(m) {
    const now = performance.now();
    sweepAngle = m.servo;
    lastRx = now;
    stats.total++;
    const sensor = m.sensor === 2 ? 2 : 1;
    const noEcho = m.dist_cm < 0;
    const sc = sensorStats[sensor];
    sc.rx++;
    if (noEcho) sc.noEcho++;
    log.push({ wall: Date.now(), espT: m.t, sensor, angle: m.angle, dist: m.dist_cm });
    if (log.length > CONFIG.logMax) log.shift();
    tableDirty = true;
    if (!noEcho && m.dist_cm <= CONFIG.mapCm) {
      points.push({ angle: m.angle, dist: m.dist_cm, sensor, seen: now });
    }
  }

  function onScan(m) {
    if (m.kind === "clearance") {
      const echoes = m.objects.filter((o) => o.dist <= CONFIG.clearanceCm);
      clearance = { height: pendingClearanceHeight, echoes };
      renderClearance();
      return;
    }
    objects = m.objects;
    if (m.kind === "sweep") stats.sweeps++;
    renderObjects();
  }

  function onTestResult(m) {
    const row = rows.find((r) => r.id === m.trial);
    pendingId = null;
    if (row) {
      row.res = {
        detected: m.detected,
        dispAngle: m.disp_angle,
        dispDist: m.disp_dist,
        angleErr: m.angle_err,
        pass: m.pass,
      };
    }
    renderTrials();
  }

  function onError(msg) {
    noticeEl.textContent = msg;
    if (pendingId) {
      pendingId = null;
      renderTrials();
    }
  }

  function handleMessage(m) {
    switch (m.type) {
      case "hello": onHello(m); break;
      case "status": onStatus(m); break;
      case "reading": onReading(m); break;
      case "scan": onScan(m); break;
      case "test_result": onTestResult(m); break;
      case "error": onError(m.msg); break;
    }
  }

  // ---- connection ----
  function setLink(text, state) {
    linkEl.textContent = text;
    linkEl.dataset.state = state;
  }

  function send(obj) {
    if (socket && socket.readyState === WebSocket.OPEN) {
      socket.send(JSON.stringify(obj));
    } else {
      onError("Not connected to the mapper yet");
    }
  }

  function connect() {
    clearTimeout(retryTimer);
    if (location.protocol === "file:") {
      setLink("open the page from the mapper's address", "down");
      return;
    }
    setLink("connecting…", "busy");
    const ws = new WebSocket(`ws://${location.host}/ws`);
    socket = ws;
    ws.onopen = () => {
      connected = true;
      setLink(`live · ${location.host}`, "live");
      updateButtons();
    };
    ws.onmessage = (ev) => {
      let m;
      try { m = JSON.parse(ev.data); } catch (err) { return; }
      handleMessage(m);
    };
    ws.onclose = () => {
      connected = false;
      socket = null;
      setLink("offline, retrying…", "down");
      updateButtons();
      retryTimer = setTimeout(connect, CONFIG.reconnectMs);
    };
  }

  // ---- buttons ----
  function updateButtons() {
    btnStart.disabled = !connected || mode !== "idle";
    btnStop.disabled = !connected || mode !== "sweeping";
    $("btn-clearance").disabled = !connected || mode !== "idle";
  }

  btnStart.addEventListener("click", () => { noticeEl.textContent = ""; send({ cmd: "start" }); });
  btnStop.addEventListener("click", () => send({ cmd: "stop" }));
  btnClear.addEventListener("click", () => {
    points.length = 0;
    objects = [];
    renderObjects();
  });

  // ---- objects and nearest ----
  function renderObjects() {
    const near = nearestObject();
    const frag = document.createDocumentFragment();
    objects.forEach((o, i) => {
      const tr = document.createElement("tr");
      const cells = [String(i + 1), `${o.angle.toFixed(1)}°`, `${o.dist} cm`];
      for (const text of cells) {
        const td = document.createElement("td");
        td.textContent = text;
        tr.appendChild(td);
      }
      if (o === near) tr.style.color = "#d29922";
      frag.appendChild(tr);
    });
    objBody.replaceChildren(frag);

    if (near) {
      el.nearestDist.textContent = `${near.dist} cm`;
      el.nearestText.textContent = `at ${near.angle.toFixed(1)}° from the start line`;
    } else {
      el.nearestDist.textContent = "–";
      el.nearestText.textContent = mode === "idle" ? "No object yet" : "Scanning…";
    }
    el.objects.textContent = String(objects.length);
  }

  // Hover (mouse) shows an object's position. A tap on any point shows its polar position.
  function pointerToCanvas(ev) {
    const rect = canvas.getBoundingClientRect();
    const scale = canvas.width / rect.width;
    return { x: (ev.clientX - rect.left) * scale, y: (ev.clientY - rect.top) * scale, rect };
  }

  // ASSUMPTION: a tap on empty map space shows its polar position, as the docs say ("tap any point").
  // Before this change only objects showed a tip.
  function showTip(ev, anyPoint) {
    const { x, y, rect } = pointerToCanvas(ev);
    const scale = rect.width / canvas.width;
    let hit = null;
    let bestPx = CONFIG.tipPx;
    for (const o of objects) {
      const [ox, oy] = polarToXY(o.angle, o.dist);
      const d = Math.hypot(ox - x, oy - y);
      if (d < bestPx) { bestPx = d; hit = o; }
    }
    let text, px, py;
    if (hit) {
      [px, py] = polarToXY(hit.angle, hit.dist);
      text = `${hit.angle.toFixed(1)}° · ${hit.dist} cm`;
    } else {
      if (!anyPoint) { tipEl.hidden = true; return; }
      const p = xyToPolar(x, y);
      if (p.dist > CONFIG.mapCm) { tipEl.hidden = true; return; }
      [px, py] = [x, y];
      text = `${p.angle.toFixed(1)}° · ${Math.round(p.dist)} cm`;
    }
    tipEl.hidden = false;
    tipEl.textContent = text;
    tipEl.style.left = `${px * scale}px`;
    tipEl.style.top = `${py * scale}px`;
  }

  canvas.addEventListener("pointerdown", (ev) => showTip(ev, true));
  canvas.addEventListener("pointermove", (ev) => { if (ev.pointerType === "mouse") showTip(ev, false); });
  canvas.addEventListener("pointerleave", () => { tipEl.hidden = true; });

  // ---- R1 test panel ----
  function resultCells(r) {
    const res = r.res;
    const cells = [];
    const td = (text, cls) => {
      const c = document.createElement("td");
      c.textContent = text;
      if (cls) c.className = cls;
      return c;
    };
    if (pendingId === r.id) {
      cells.push(td("running…", ""), td("", ""), td("", ""), td("", ""));
    } else if (!res) {
      cells.push(td("", ""), td("", ""), td("", ""), td("not run", ""));
    } else if (!res.detected) {
      cells.push(td("no object", "fail"), td("–", ""), td("–", ""), td("FAIL", "fail"));
    } else {
      cells.push(
        td(`${res.dispAngle.toFixed(1)}°`, ""),
        td(`${res.dispDist} cm`, ""),
        td(`${res.angleErr.toFixed(1)}°`, ""),
        td(res.pass ? "PASS" : "FAIL", res.pass ? "pass" : "fail"),
      );
    }
    return cells;
  }

  function numberInput(value, min, max, onChange) {
    const input = document.createElement("input");
    input.type = "number";
    input.min = String(min);
    input.max = String(max);
    input.value = String(value);
    input.inputMode = "numeric";
    input.addEventListener("change", () => {
      const v = parseInt(input.value, 10);
      if (Number.isFinite(v) && v >= min && v <= max) onChange(v);
      else input.value = String(value);
    });
    return input;
  }

  function renderTrials() {
    const frag = document.createDocumentFragment();
    rows.forEach((r) => {
      const tr = document.createElement("tr");
      const tId = document.createElement("td");
      tId.textContent = r.id;
      tr.appendChild(tId);

      const tAngle = document.createElement("td");
      tAngle.appendChild(numberInput(r.ta, 0, 180, (v) => { r.ta = v; r.res = null; renderTrials(); }));
      tr.appendChild(tAngle);

      const tDist = document.createElement("td");
      tDist.appendChild(numberInput(r.td, 1, 400, (v) => { r.td = v; r.res = null; renderTrials(); }));
      tr.appendChild(tDist);

      const tRun = document.createElement("td");
      const btn = document.createElement("button");
      btn.type = "button";
      btn.textContent = "Run";
      btn.disabled = !connected || mode !== "idle" || pendingId !== null;
      btn.addEventListener("click", () => {
        noticeEl.textContent = "";
        pendingId = r.id;
        send({ cmd: "test", trial: r.id, true_angle: r.ta, true_dist: r.td });
        renderTrials();
      });
      tRun.appendChild(btn);
      tr.appendChild(tRun);

      resultCells(r).forEach((c) => tr.appendChild(c));
      frag.appendChild(tr);
    });
    trialBody.replaceChildren(frag);
    overallEl.textContent = overallText();
  }

  function overallText() {
    const done = rows.filter((r) => r.res).length;
    if (!done) return "Overall: not run";
    if (done < rows.length) return `Overall: INCOMPLETE (${done} of ${rows.length} run)`;
    const allPass = rows.every((r) => r.res.pass && r.res.detected);
    return allPass ? "Overall: PASS" : "Overall: FAIL";
  }

  function addRow() {
    rows.push({ id: `X${nextRowNo++}`, ta: 90, td: 100, res: null });
    renderTrials();
  }

  function renderClearance() {
    if (!clearance) {
      clearOut.textContent = "Remove everything from in front of the sensor, type its height, then run the check. Any echo inside 150 cm is listed here.";
      return;
    }
    const h = clearance.height === "" ? "not typed" : `${clearance.height} cm`;
    const head = `Sensor height ${h}. `;
    if (!clearance.echoes.length) {
      clearOut.textContent = `${head}No echoes inside ${CONFIG.clearanceCm} cm.`;
      return;
    }
    const list = clearance.echoes.map((o) => `${o.angle.toFixed(1)}° at ${o.dist} cm`).join("; ");
    clearOut.textContent = `${head}Echoes inside ${CONFIG.clearanceCm} cm: ${list}`;
  }

  function saveText(text, name) {
    const blob = new Blob([text], { type: "text/csv" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = name;
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  }

  function stamp() {
    return new Date().toISOString().slice(0, 19).replace(/[:T]/g, "-");
  }

  function downloadTrialCsv() {
    const lines = ["Trial,True Angle,True Distance (cm),Displayed Angle,Displayed Distance,Angle Error,Pass/Fail"];
    for (const r of rows) {
      const x = r.res;
      if (!x) lines.push(`${r.id},${r.ta},${r.td},,,,NOT RUN`);
      else if (!x.detected) lines.push(`${r.id},${r.ta},${r.td},,,,FAIL`);
      else lines.push(`${r.id},${r.ta},${r.td},${x.dispAngle.toFixed(1)},${x.dispDist},${x.angleErr.toFixed(1)},${x.pass ? "PASS" : "FAIL"}`);
    }
    saveText(lines.join("\n") + "\n", `sonar-mapper-R1_${stamp()}.csv`);
  }

  $("btn-add-row").addEventListener("click", addRow);
  $("btn-download").addEventListener("click", downloadTrialCsv);
  $("btn-clearance").addEventListener("click", () => {
    noticeEl.textContent = "";
    pendingClearanceHeight = heightIn.value;
    send({ cmd: "clearance" });
  });

  // ---- readings table and CSV ----
  function renderTable() {
    if (!tableDirty) return;
    tableDirty = false;
    const rowsToShow = log.slice(-CONFIG.tableRows).reverse();
    const frag = document.createDocumentFragment();
    for (const r of rowsToShow) {
      const tr = document.createElement("tr");
      const cells = [
        new Date(r.wall).toLocaleTimeString(),
        String(r.sensor),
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

  function sensorLine(s) {
    return s.rx ? `${s.rx} readings · ${s.noEcho} no echo` : "–";
  }

  function renderStats() {
    const now = performance.now();
    el.angle.textContent = `${sweepAngle}°`;
    el.sweeps.textContent = String(stats.sweeps);
    el.sensor1.textContent = sensorLine(sensorStats[1]);
    el.sensor2.textContent = sensorLine(sensorStats[2]);
    el.age.textContent = lastRx ? `${((now - lastRx) / 1000).toFixed(1)} s ago` : "–";
    hintEl.hidden = stats.total > 0 || objects.length > 0;
    hintEl.textContent = mode === "idle" ? "Press Start Sweep to map the room" : "Sweeping… no objects yet";
  }

  function tick() {
    renderStats();
    renderTable();
  }

  btnExport.addEventListener("click", () => {
    const lines = ["time_iso,esp_t_ms,sensor,angle_deg,dist_cm"];
    for (const r of log) {
      lines.push(`${new Date(r.wall).toISOString()},${r.espT},${r.sensor},${r.angle},${r.dist}`);
    }
    saveText(lines.join("\n") + "\n", `sonar-mapper-readings_${stamp()}.csv`);
  });

  // ---- start ----
  updateButtons();
  renderTrials();
  renderObjects();
  connect();
  requestAnimationFrame(render);
  setInterval(tick, CONFIG.tickMs);
})();
  </script>
</body>
</html>
)PAGE";
