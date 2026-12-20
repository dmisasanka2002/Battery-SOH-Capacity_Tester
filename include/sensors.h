#pragma once

#include <Arduino.h>

// Initializes the DHT11 (call once in setup).
void sensorsBegin();

// Reads voltage, current, battery temperature and (1 Hz) DHT11.
void sample();

// Returns "" when safe, otherwise a description of the fault.
String safetyFault();
