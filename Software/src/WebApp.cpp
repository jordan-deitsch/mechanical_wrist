#include "WebApp.h"
#include <WiFi.h>
#include <ESPmDNS.h>
#include "config.h"
#include "WebUI.h"

WebApp::WebApp(StepperBase& stepper) : _stepper(stepper) {}

void WebApp::connectWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.printf("Connecting to \"%s\"", WIFI_SSID);

  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < WIFI_CONNECT_TIMEOUT_MS) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("Connected. Open http://%s/\n", WiFi.localIP().toString().c_str());
    if (MDNS.begin(MDNS_HOSTNAME)) {
      Serial.printf("Also try http://%s.local/\n", MDNS_HOSTNAME);
    }
  } else {
    Serial.println("Wi-Fi failed - starting access point instead.");
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASSWORD);
    Serial.printf("Join Wi-Fi \"%s\" then open http://%s/\n", AP_SSID,
                  WiFi.softAPIP().toString().c_str());
  }
}

void WebApp::begin() {
  connectWifi();

  _server.on("/", HTTP_GET, [this]() {
    _server.send_P(200, "text/html", INDEX_HTML);
  });
  _server.on("/api/status", HTTP_GET, [this]() { sendStatus(); });
  _server.on("/api/stepper", HTTP_GET, [this]() { handleStepper(); });
  _server.onNotFound([this]() { _server.send(404, "text/plain", "Not found"); });
  // By default the idle server sleeps 1 ms per loop, which bunches up steps
  // at 1000 steps/s and above.
  _server.enableDelay(false);
  _server.begin();
}

void WebApp::handle() {
  _server.handleClient();

  // The page repeats run=1 while a button is held. If that stops arriving
  // without a run=0, the release was lost, so stop here.
  if (_stepper.running() && millis() - _lastRunMs > RUN_TIMEOUT_MS) {
    _stepper.setRunning(false);
  }
}

void WebApp::sendStatus() {
  String j;
  j.reserve(160);
  j += "{\"name\":\"";    j += _stepper.name();
  j += "\",\"running\":"; j += _stepper.running() ? "true" : "false";
  j += ",\"hold\":";     j += _stepper.hold() ? "true" : "false";
  j += ",\"cw\":";       j += _stepper.clockwise() ? "true" : "false";
  j += ",\"speed\":";    j += _stepper.speed();
  j += ",\"max\":";      j += _stepper.maxSpeed();
  j += ",\"pos\":";      j += _stepper.position();
  j += '}';
  _server.send(200, "application/json", j);
}

void WebApp::handleStepper() {
  if (_server.hasArg("speed")) _stepper.setSpeed((uint16_t)constrain(_server.arg("speed").toInt(), 1, 65535));
  if (_server.hasArg("dir"))   _stepper.setClockwise(_server.arg("dir") == "cw");
  if (_server.hasArg("hold"))  _stepper.setHold(_server.arg("hold") == "1");
  if (_server.hasArg("run")) {
    const bool run = _server.arg("run") == "1";
    if (run) _lastRunMs = millis();
    _stepper.setRunning(run);
  }
  sendStatus();
}
