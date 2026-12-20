#pragma once

#include <Arduino.h>
#include <SD.h>
#include "config.h"

// ============================================================
// RUNTIME STATE (defined in state.cpp)
// ============================================================

// ADS1115 uses only A0, A1 and A2.
extern int32_t rawCounts[3];
extern String adcErrors[3];

extern File logFile;

// Battery measurements
extern float v, i, tb;

// DHT11 environmental measurements
extern float te;
extern float envHumidity;

// Test configuration
extern uint32_t moduleNb;
extern uint32_t cycleNb;
extern uint32_t totalCycles;
extern uint32_t completed;

// Only the two rest phases use durations (index 1 and 3).
extern uint32_t durations[4];

extern float dischargeV;
extern float chargeV;
extern float maxT;
extern float maxI;

extern float tempRate;
extern float ndvDrop;

extern bool ndvEnabled;

extern uint32_t ndvHoldoff;
extern uint32_t ndvConfirm;

// Trend detection
extern uint32_t trendStart, trendLast, ndvSince;
extern bool ndvPending;
extern float trendBaseT, peakV;
extern double trendVSum, trendTSum;
extern uint32_t trendSamples;

extern String lastTermination;

extern bool energized;
extern bool adcReady;

extern uint32_t lastIdleSerial;

extern bool cycling;
// True only for an independently requested charge/discharge half-cycle.
extern bool standaloneHalf;
extern bool standaloneCharge;
extern bool ready;
extern bool running;
extern bool clockSet;

extern int phase;

extern uint32_t phaseStart;
extern uint32_t lastLog;
extern uint32_t lastOff;
extern uint32_t cycleStart;
extern uint32_t lastFlush;

// Averaging accumulators:
// 0 = Voltage, 1 = Current, 2 = Battery temp,
// 3 = Environmental temp, 4 = Environmental humidity
extern double sums[5];

extern uint32_t samples;
extern uint32_t envSamples;

extern String status;
extern String filename;
