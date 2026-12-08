// Generated with Claude Code (AI-assisted). Review before use.
// SHARED TAB: edit only in sonar_mapper/.
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "web.h"
#include "sweep.h"
#include "web_page.h"

static AsyncWebServer server(80);
static AsyncWebSocket ws("/ws");

// ---- outgoing messages (JSON, one per WebSocket text frame) ----

static void broadcast(const char* text) {
  ws.cleanupClients();
  if (ws.count() == 0) return;   // nobody listening
  ws.textAll(text);
}

void webSendReading(int sweep, int sensor, int mapAngle, int servoAngle, int dist, unsigned long t) {
  char buf[200];
  snprintf(buf, sizeof buf,
           "{\"type\":\"reading\",\"sweep\":%d,\"sensor\":%d,\"angle\":%d,\"servo\":%d,"
           "\"dist_cm\":%d,\"t\":%lu}",
           sweep, sensor, mapAngle, servoAngle, dist, t);
  broadcast(buf);
}

void webSendScan(const char* kind, int sweep, const SweepObject* objs, int n) {
  // up to MAX_SONARS * MAX_OBJECTS objects, about 50 bytes each
  static char buf[2048];
  int len = snprintf(buf, sizeof buf,
                     "{\"type\":\"scan\",\"kind\":\"%s\",\"sweep\":%d,\"objects\":[", kind, sweep);
  for (int i = 0; i < n && len < (int)sizeof(buf) - 80; i++) {
    len += snprintf(buf + len, sizeof(buf) - len,
                    "%s{\"angle\":%.1f,\"dist\":%d,\"n\":%d,\"sensor\":%d}",
                    i ? "," : "", objs[i].angle, objs[i].dist, objs[i].samples, objs[i].sensor);
  }
  snprintf(buf + len, sizeof(buf) - len, "]}");
  broadcast(buf);
}

void webSendStatus(const char* state, int angle, bool homed, int sweep) {
  char buf[160];
  snprintf(buf, sizeof buf,
           "{\"type\":\"status\",\"state\":\"%s\",\"angle\":%d,\"homed\":%s,\"sweep\":%d}",
           state, angle, homed ? "true" : "false", sweep);
  broadcast(buf);
}

void webSendTestResult(const TestResult& r) {
  char buf[320];
  snprintf(buf, sizeof buf,
           "{\"type\":\"test_result\",\"trial\":\"%s\",\"true_angle\":%d,\"true_dist\":%d,"
           "\"detected\":%s,\"disp_angle\":%.1f,\"disp_dist\":%d,\"angle_err\":%.1f,"
           "\"dist_err\":%d,\"pass\":%s}",
           r.trial, r.trueAngle, r.trueDist,
           r.detected ? "true" : "false", r.dispAngle, r.dispDist, r.angleErr,
           r.distErr, r.pass ? "true" : "false");
  broadcast(buf);
}

void webSendError(const char* msg) {
  char buf[160];
  snprintf(buf, sizeof buf, "{\"type\":\"error\",\"msg\":\"%s\"}", msg);
  broadcast(buf);
}

// ---- incoming commands ----
// Commands are small JSON objects, e.g. {"cmd":"test","trial":"R1","true_angle":0,"true_dist":50}.
// Parsed by hand to avoid another library.

static bool jsonValue(const char* json, const char* key, const char** out) {
  char pat[40];
  snprintf(pat, sizeof pat, "\"%s\"", key);
  const char* p = strstr(json, pat);
  if (!p) return false;
  p += strlen(pat);
  while (*p == ' ' || *p == ':') p++;
  *out = p;
  return true;
}

static bool jsonString(const char* json, const char* key, char* out, size_t n) {
  const char* v;
  if (!jsonValue(json, key, &v) || *v != '"') return false;
  v++;
  size_t i = 0;
  while (*v && *v != '"' && i < n - 1) out[i++] = *v++;
  out[i] = 0;
  return true;
}

static bool jsonInt(const char* json, const char* key, int* out) {
  const char* v;
  if (!jsonValue(json, key, &v)) return false;
  *out = atoi(v);
  return true;
}

static void handleCommand(const char* msg) {
  char cmd[16];
  if (!jsonString(msg, "cmd", cmd, sizeof cmd)) {
    webSendError("bad command");
    return;
  }

  if (strcmp(cmd, "start") == 0) {
    if (!sweepStartSweep()) webSendError("busy: wait for the current action");

  } else if (strcmp(cmd, "stop") == 0) {
    sweepStop();

  } else if (strcmp(cmd, "home") == 0) {
    if (!sweepGoHome()) webSendError("busy: wait for the current action");

  } else if (strcmp(cmd, "test") == 0) {
    if (!TEST_PANEL_ENABLED) { webSendError("test tools are not in this build"); return; }
    TestRequest req;
    int ta = 0, td = 0;
    if (!jsonString(msg, "trial", req.trial, sizeof req.trial) ||
        !jsonInt(msg, "true_angle", &ta) || !jsonInt(msg, "true_dist", &td)) {
      webSendError("bad test request");
      return;
    }
    req.trueAngle = ta;
    req.trueDist = td;
    if (!sweepStartTest(req)) webSendError("busy: wait for the current action");

  } else if (strcmp(cmd, "clearance") == 0) {
    if (!TEST_PANEL_ENABLED) { webSendError("test tools are not in this build"); return; }
    if (!sweepStartClearance()) webSendError("busy: wait for the current action");

  } else {
    webSendError("unknown command");
  }
}

static void onWsEvent(AsyncWebSocket*, AsyncWebSocketClient* client, AwsEventType type,
                      void* arg, uint8_t* data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    char buf[320];
    snprintf(buf, sizeof buf,
             "{\"type\":\"hello\",\"build\":\"%s\",\"fw\":\"%s\",\"test\":%s,"
             "\"map_cm\":%d,\"clearance_cm\":%d,\"sonars\":%d,\"offset2\":%d}",
             BUILD_NAME, FW_VERSION, TEST_PANEL_ENABLED ? "true" : "false",
             MAP_RANGE_CM, CLEARANCE_RANGE_CM, NUM_SONARS, SONAR2_ANGLE_OFFSET_DEG);
    client->text(buf);
    sweepSendStatus();
    Serial.printf("WebSocket client %u connected\n", client->id());

  } else if (type == WS_EVT_DATA) {
    AwsFrameInfo* info = (AwsFrameInfo*)arg;
    if (info->opcode != WS_TEXT || !info->final || info->index != 0 || info->len != len) return;
    char msg[256];
    size_t n = len < sizeof(msg) - 1 ? len : sizeof(msg) - 1;
    memcpy(msg, data, n);
    msg[n] = 0;
    handleCommand(msg);
  }
}

// ---- Wi-Fi (same setup as the original sonar_mapper.ino) ----

static void startWifi() {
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

void webBegin() {
  startWifi();
  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    String html = INDEX_HTML;
    html.replace("{{FW_VERSION}}", FW_VERSION);
    html.replace("{{BUILD_NAME}}", BUILD_NAME);
    request->send(200, "text/html", html);
  });
  server.onNotFound([](AsyncWebServerRequest* request) {
    request->send(404, "text/plain", "not found");
  });
  server.begin();
}

void webLoop() {
  ws.cleanupClients();
}
