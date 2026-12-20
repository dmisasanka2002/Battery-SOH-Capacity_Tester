#pragma once

#include <Arduino.h>

void resetTrend();

// Temperature-rise protection and optional NiMH negative-delta-voltage
// detection. Returns "" normally, otherwise the termination reason.
// normal = true  -> normal endpoint (NDV cutoff)
// normal = false -> fault (excessive temperature rise)
String chargeTrend(uint32_t now, bool &normal);
