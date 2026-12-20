#include <Wire.h>
#include <math.h>
#include "adc.h"
#include "state.h"

bool adcBegin()
{
  Wire.begin(I2C_SDA, I2C_SCL);

  Wire.setClock(I2C_CLOCK_HZ);

  Wire.setTimeOut(I2C_TIMEOUT_MS);

  uint16_t initialConfig = 0;

  return adcReadRegister(ADC_CONFIG_REG, initialConfig);
}

bool adcWriteRegister(uint8_t reg, uint16_t value)
{
  Wire.beginTransmission(ADC_ADDRESS);

  Wire.write(reg);
  Wire.write((uint8_t)(value >> 8));
  Wire.write((uint8_t)value);

  return Wire.endTransmission(true) == 0;
}

bool adcReadRegister(uint8_t reg, uint16_t &value)
{
  Wire.beginTransmission(ADC_ADDRESS);

  Wire.write(reg);

  if (Wire.endTransmission(false) != 0)
    return false;

  if (Wire.requestFrom((uint8_t)ADC_ADDRESS, (uint8_t)2, (uint8_t)true) != 2)
    return false;

  int hi = Wire.read();
  int lo = Wire.read();

  if (hi < 0 || lo < 0)
    return false;

  value = ((uint16_t)hi << 8) | (uint16_t)lo;

  return true;
}

float adcError(int ch, const char *reason)
{
  adcErrors[ch] = reason;
  return NAN;
}

float adc(int ch)
{
  if (ch < 0 || ch > 2)
    return NAN;

  rawCounts[ch] = -32769;
  adcErrors[ch] = "";

  // OS=start, MUX=single-ended channel, PGA=GAIN_ONE,
  // MODE=single shot, DR=475 SPS, comparator disabled.

  const uint16_t config =
      0x8000 |
      ((uint16_t)(4 + ch) << 12) |
      (uint16_t)ADS_GAIN |
      0x0100 |
      ADC_RATE |
      0x0003;

  if (!adcWriteRegister(ADC_CONFIG_REG, config))
    return adcError(ch, "I2C config write failed");

  uint32_t began = millis();

  uint16_t actual = 0;

  do
  {
    if (millis() - began >= ADC_CONVERSION_TIMEOUT_MS)
      return adcError(ch, "Conversion timeout");

    if (!adcReadRegister(ADC_CONFIG_REG, actual))
      return adcError(ch, "I2C config read failed");

    if ((actual & 0x7FFF) != (config & 0x7FFF))
      return adcError(ch, "Configuration mismatch");

    if (actual & 0x8000)
      break;

    delayMicroseconds(200);

  } while (true);

  uint16_t first, second;

  if (!adcReadRegister(ADC_DATA_REG, first) ||
      !adcReadRegister(ADC_DATA_REG, second))
    return adcError(ch, "I2C conversion read failed");

  rawCounts[ch] = (int16_t)first;

  if (first != second)
    return adcError(ch, "Conversion register mismatch");

  float x = rawCounts[ch] * ADC_LSB_V;

  if (x < -ADC_NEGATIVE_TOLERANCE_V ||
      x > ADC_SUPPLY_V + ADC_INPUT_TOLERANCE_V)
    return adcError(ch, "Single-ended ADC outside physical range");

  return x;
}

float temperature(int ch)
{
  float x = adc(ch);

  if (!isfinite(x))
    return NAN;

  if (x <= NTC_RAIL_MARGIN ||
      x >= NTC_SUPPLY - NTC_RAIL_MARGIN)
    return adcError(ch, "NTC open/short or rail reading");

  float r = NTC_FIXED * (NTC_SUPPLY - x) / x;

  float t =
      1.0f /
          (1.0f / NTC_T0 + logf(r / NTC_R0) / NTC_BETA) -
      273.15f;

  return isfinite(t)
             ? t
             : adcError(ch, "Invalid NTC conversion");
}
