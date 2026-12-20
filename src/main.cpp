#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include <time.h>
#include "config.h"
#include "state.h"
#include "adc.h"
#include "sensors.h"
#include "relays.h"
#include "test_control.h"
#include "web_server.h"

// ============================================================
// SETUP
// ============================================================

void setup()
{
  // Relays first: both OFF before anything else.
  relaysBegin();

  Serial.begin(SERIAL_BAUD);

  // DHT11
  sensorsBegin();

  // I2C + ADS1115 check
  bool a = adcBegin();

  adcReady = a;

  // SD card
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  bool s = SD.begin(SD_CS);

  ready = a && s;

  status = ready ? "Ready" : "ADC or SD initialization failed";

  // Time zone
  setenv("TZ", TIME_ZONE, 1);

  tzset();

  // Wi-Fi access point
  WiFi.mode(WIFI_AP);

  WiFi.softAP(WIFI_NAME, WIFI_PASSWORD);

  if (SERIAL_EVENTS)
  {
    Serial.println("\n# Battery Tester R6 Checked ADC + DHT11");

    Serial.println(a ? "# ADS1115: OK" : "# ADS1115: FAILED");

    Serial.println(s ? "# SD card: OK" : "# SD card: FAILED");

    Serial.println("# DHT11: Initialized on GPIO 4");

    Serial.print("# Dashboard: http://");

    Serial.println(WiFi.softAPIP());

    Serial.println("# Connect to Wi-Fi: " + String(WIFI_NAME));

    Serial.println("# Both relays OFF; waiting for test configuration");
  }

  webBegin();
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop()
{
  webHandle();

  if (!running)
  {
    idleStep();
    return;
  }

  runTestStep();
}
