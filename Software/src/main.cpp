// Mechanical Wrist - web-controlled bipolar stepper on an Easy Driver
// (Arduino IDE users: rename this file to Mechanical_Wrist.ino)
#include <Arduino.h>
#include "config.h"
#include "EasyDriverStepper.h"
#include "WebApp.h"

EasyDriverStepper stepper("Bipolar stepper (Easy Driver)", EASY_STEP_PIN, EASY_DIR_PIN, EASY_ENABLE_PIN,
                          EASY_MAX_SPS, EASY_DEFAULT_SPS);
WebApp web(stepper);

void setup() {
  stepper.begin();   // first, so the driver is disabled as early as possible

  Serial.begin(115200);
  delay(200);
  Serial.println("\nMechanical Wrist starting");

  web.begin();
}

void loop() {
  stepper.update();
  web.handle();
}
