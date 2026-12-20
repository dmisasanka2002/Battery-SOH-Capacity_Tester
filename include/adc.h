#pragma once

#include <Arduino.h>

// Initializes I2C and checks that the ADS1115 responds.
bool adcBegin();

bool adcWriteRegister(uint8_t reg, uint16_t value);
bool adcReadRegister(uint8_t reg, uint16_t &value);

// Records an error string for the channel and returns NAN.
float adcError(int ch, const char *reason);

// Single-ended read of A0..A2 in volts (NAN on fault).
float adc(int ch);

// Battery NTC temperature in deg C (NAN on fault).
float temperature(int ch);
