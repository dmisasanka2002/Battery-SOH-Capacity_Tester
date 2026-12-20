#include "test_control.h"
#include "state.h"
#include "adc.h"
#include "sensors.h"
#include "relays.h"
#include "trend.h"
#include "logger.h"

// ============================================================
// STOP TEST
// ============================================================

void stopTest(String why)
{
  energized = false;

  allOff();

  running = false;

  status = why;

  if (logFile)
  {
    logFile.flush();
    logFile.close();
  }

  if (SERIAL_EVENTS)
  {
    Serial.println("# STOP: " + why);

    Serial.println(
        "# Trip snapshot | Battery=" + String(tb, 3) +
        " C | Env=" + String(te, 3) +
        " C | Humidity=" + String(envHumidity, 1) +
        " % | Configured limit=" + String(maxT, 3) +
        " C | Hard limit=" + String(HARD_MAX_T, 3) +
        " C | V=" + String(v, 3) +
        " V | I=" + String(i, 4) + " A");

    for (int ch = 0; ch < 3; ++ch)
    {
      Serial.print("# A" + String(ch) + " raw=");
      Serial.print(rawCounts[ch]);

      if (rawCounts[ch] >= -32768 && rawCounts[ch] <= 32767)
        Serial.print(" | ADC V=" + String(rawCounts[ch] * ADC_LSB_V, 6));

      Serial.println(
          " | " + (adcErrors[ch].length()
                       ? adcErrors[ch]
                       : String("OK")));
    }

    Serial.println("# Both relays OFF | CSV: " + filename);
  }
}

// ============================================================
// ENTER PHASE
// ============================================================

void enterPhase(int p)
{
  energized = false;

  allOff();

  phase = p;

  phaseStart = lastLog = millis();

  resetAverage();

  status = methods[p];

  if (SERIAL_EVENTS)
  {
    Serial.println(
        "# Module " + String(moduleNb) +
        " | Cycle " + String(cycleNb) +
        " | " + status +
        " | Both relays OFF");
  }
}

// ============================================================
// IDLE
// ============================================================

void idleStep()
{
  energized = false;

  if (SERIAL_IDLE_OUTPUT &&
      adcReady &&
      millis() - lastIdleSerial >= SERIAL_IDLE_MS)
  {
    lastIdleSerial = millis();

    sample();

    Serial.print(
        "# IDLE | " +
        (clockSet ? timestamp() : String("Clock not set")));

    Serial.println(
        " | V=" + String(v, 3) +
        " V | I=" + String(i, 4) +
        " A | Battery=" + String(tb, 2) +
        " C | Env=" + String(te, 1) +
        " C | Humidity=" + String(envHumidity, 1) +
        " % | Both relays OFF");
  }

  delay(IDLE_DELAY_MS);
}

// ============================================================
// RUNNING TEST STEP
// ============================================================

void runTestStep()
{
  // ----------------------------------------------------------
  // SENSOR ACQUISITION
  // ----------------------------------------------------------

  sample();

  uint32_t now = millis();

  // ----------------------------------------------------------
  // SAFETY CHECK
  // ----------------------------------------------------------

  String fault = safetyFault();

  if (fault.length())
  {
    stopTest(fault);
    return;
  }

  // ----------------------------------------------------------
  // PHASE CONTROL
  // ----------------------------------------------------------

  bool activePhase = (phase % 2 == 0);

  bool phaseDone = false;

  String reason = "";

  if (activePhase && !energized)
  {
    // Never energize a path if its endpoint is already reached.

    if ((phase == 0 && v >= chargeV) ||
        (phase == 2 && v <= dischargeV))
    {
      phaseDone = true;

      reason = "Endpoint already reached before relay activation";
    }
    else if (now - lastOff >= DEAD_MS)
    {
      digitalWrite(
          phase == 0 ? CHARGE : DISCHARGE,
          RELAY_ON);

      energized = true;

      phaseStart = lastLog = millis();

      resetAverage();

      resetTrend();

      if (SERIAL_EVENTS)
      {
        Serial.println(
            phase == 0
                ? "# Charging relay ON | Discharging relay OFF"
                : "# Charging relay OFF | Discharging relay ON");
      }

      return;
    }
    else
    {
      return;
    }
  }

  if (activePhase && energized)
  {
    if (phase == 0 && v >= chargeV)
    {
      phaseDone = true;

      reason = "Charge voltage cutoff";
    }
    else if (phase == 2 && v <= dischargeV)
    {
      phaseDone = true;

      reason = "Discharge voltage cutoff";
    }
    else if (phase == 0)
    {
      bool normal = false;

      String r = chargeTrend(now, normal);

      if (r.length())
      {
        if (!normal)
        {
          stopTest(r);
          return;
        }

        phaseDone = true;

        reason = r;
      }
    }
  }
  else if (!activePhase &&
           now - phaseStart >= durations[phase])
  {
    phaseDone = true;

    reason = "Rest completed";
  }

  // ----------------------------------------------------------
  // TURN OFF RELAYS BEFORE LOGGING
  // ----------------------------------------------------------

  if (phaseDone)
  {
    allOff();

    energized = false;
  }

  // ----------------------------------------------------------
  // DATA AVERAGING
  // ----------------------------------------------------------

  accumulateSample();

  // ----------------------------------------------------------
  // 100 ms CSV LOGGING
  // ----------------------------------------------------------

  if (now - lastLog >= LOG_MS || phaseDone)
  {
    lastLog = now;

    logData();

    if (!running)
      return;
  }

  // ----------------------------------------------------------
  // PHASE TRANSITION
  // ----------------------------------------------------------

  if (phaseDone)
  {
    if (activePhase)
    {
      lastTermination = reason;

      if (SERIAL_EVENTS)
      {
        Serial.println(
            "# Endpoint: " + reason +
            " | V=" + String(v, 3) +
            " | T=" + String(tb, 2));
      }
    }

    // A manually requested half-cycle ends at its own cutoff.
    // It must not continue into a rest phase or the opposite process.
    if (standaloneHalf)
    {
      stopTest(
          String(standaloneCharge ? "Charging" : "Discharging") +
          " half completed: " + reason);
      return;
    }

    if (phase < 3)
    {
      enterPhase(phase + 1);
    }
    else
    {
      completed++;

      if (SERIAL_EVENTS)
      {
        Serial.println(
            "# Cycle completed: " + String(cycleNb) +
            " | Progress: " + String(completed) +
            "/" + String(totalCycles));
      }

      if (completed >= totalCycles)
      {
        stopTest("Test completed");
      }
      else
      {
        cycleNb++;

        if (!openCycleFile())
        {
          stopTest("Cannot create next cycle CSV");
          return;
        }

        enterPhase(0);
      }
    }
  }
}
