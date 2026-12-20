#pragma once

#include <Arduino.h>

// "YYYY-MM-DD HH:MM:SS.mmm" in the configured time zone.
String timestamp();

// Creates the module/cycle folder and a new, never-overwritten CSV file.
bool openCycleFile();

// Writes one averaged row to the CSV (stops the test on SD errors).
void logData();

// Averaging accumulators
void resetAverage();
void accumulateSample();
