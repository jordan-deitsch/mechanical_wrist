#pragma once
#include <Arduino.h>
#include <WebServer.h>
#include "StepperBase.h"

class WebApp {
public:
  explicit WebApp(StepperBase& stepper);
  void begin();     // connect Wi-Fi (or start AP) and start HTTP server
  void handle();    // call from loop()

private:
  void connectWifi();
  void sendStatus();
  void handleStepper();

  WebServer _server{80};
  StepperBase& _stepper;
  uint32_t _lastRunMs = 0;   // when the last run command arrived
};
