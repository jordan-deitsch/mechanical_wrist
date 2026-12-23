#pragma once
#include <Arduino.h>

// ---------------------------------------------------------------------------
// Wi-Fi settings
// ---------------------------------------------------------------------------
// WIFI_SSID / WIFI_PASSWORD live in secrets.h (git-ignored).
// Copy secrets.example.h to secrets.h and edit it.
#include "secrets.h"
#define WIFI_CONNECT_TIMEOUT_MS 15000     // then fall back to access-point mode

// Fallback access point (used if the router can't be reached).
// Password must be at least 8 characters.
#define AP_SSID          "ESP32-Robot"
#define AP_PASSWORD      "robot12345"

// Reachable as http://esp32-robot.local on most networks
#define MDNS_HOSTNAME    "esp32-robot"

// ---------------------------------------------------------------------------
// Pin assignments (avoid ESP32 strapping pins 0, 2, 12, 15 and flash pins 6-11)
// ---------------------------------------------------------------------------
// Bipolar stepper -> SparkFun Easy Driver
constexpr uint8_t EASY_STEP_PIN   = 14;
constexpr uint8_t EASY_DIR_PIN    = 27;
constexpr uint8_t EASY_MS1_PIN    = 26;
constexpr uint8_t EASY_MS2_PIN    = 25;
constexpr uint8_t EASY_ENABLE_PIN = 33;   // Easy Driver ENABLE is active LOW

// ---------------------------------------------------------------------------
// Motor speed and safety stop
// ---------------------------------------------------------------------------
// Easy Driver defaults to 1/8 microstepping (MS1/MS2 not connected).
// 200-step motor => 1600 pulses per revolution.
constexpr uint16_t EASY_MAX_SPS     = 2000;
constexpr uint16_t EASY_DEFAULT_SPS = 1000;   // speed after a reset

// While a direction button is held, the page repeats its run command every
// 250 ms. If none arrives for this long (Wi-Fi dropped, page closed), the
// motor stops by itself.
constexpr uint32_t RUN_TIMEOUT_MS = 700;
