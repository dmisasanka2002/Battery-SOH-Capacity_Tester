#include <math.h>
#include <DHT.h>
#include "sensors.h"
#include "adc.h"
#include "state.h"

static DHT dht(DHTPIN, DHTTYPE);

static uint32_t lastDHTRead = 0;

void sensorsBegin()
{
  dht.begin();

  // Permit the first reading immediately.
  lastDHTRead = millis() - DHT_INTERVAL_MS;
}

void sample()
{
  // Battery voltage from ADS1115 A0
  float x = adc(VOLTAGE_CH);

  v = isfinite(x)
          ? VOLTAGE_CALIBRATION_SLOPE * rawCounts[VOLTAGE_CH] +
                VOLTAGE_CALIBRATION_INTERCEPT
          : NAN;

  // Battery current from ADS1115 A1
  i = (adc(CURRENT_CH) *
           (1 + ACS_R_TOP / ACS_R_BOTTOM) -
       acsZeroVoltage) /
      ACS_SENSITIVITY * currentCalibration;

  // Battery temperature from ADS1115 A2
  tb = temperature(BATTERY_NTC_CH);

  // Environmental measurements from DHT11, once every 1000 ms.

  if (!isfinite(v) || !isfinite(i) || !isfinite(tb))
  {
    te = NAN;
    envHumidity = NAN;
  }
  else
  {
    uint32_t now = millis();

    if (now - lastDHTRead >= DHT_INTERVAL_MS)
    {
      lastDHTRead = now;

      float newHumidity = dht.readHumidity();
      float newTemperature = dht.readTemperature();

      if (isfinite(newHumidity) && isfinite(newTemperature))
      {
        te = newTemperature;
        envHumidity = newHumidity;
      }
      else
      {
        te = NAN;
        envHumidity = NAN;
      }
    }
  }
}

String safetyFault()
{
  if (!isfinite(v))
    return "A0 voltage acquisition fault: " + adcErrors[VOLTAGE_CH];

  if (!isfinite(i))
    return "A1 current acquisition fault: " + adcErrors[CURRENT_CH];

  if (!isfinite(tb))
    return "A2 battery temperature acquisition fault: " + adcErrors[BATTERY_NTC_CH];

  if (v < HARD_DISCHARGE_V)
    return "Voltage below hard discharge floor";

  if (v > HARD_CHARGE_V && !(phase == 0 && energized))
    return "Voltage above hard charge ceiling";

  if (tb >= maxT || tb >= HARD_MAX_T)
    return "Battery overtemperature";

  if (fabsf(i) > maxI)
    return "Overcurrent";

  return "";
}
