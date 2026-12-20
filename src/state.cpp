#include "state.h"

const char *methods[] = {
    "Charging",
    "Rest after charging",
    "Discharging",
    "Rest after discharging"
};

int32_t rawCounts[3] = {-32769, -32769, -32769};
String adcErrors[3];

File logFile;

float v = 0, i = 0, tb = 0;

float te = NAN;
float envHumidity = NAN;

uint32_t moduleNb = DEFAULT_MODULE;
uint32_t cycleNb = DEFAULT_CYCLE;
uint32_t totalCycles = DEFAULT_COUNT;
uint32_t completed = 0;

uint32_t durations[4] = {
    0,
    DEFAULT_CHARGE_REST_SEC * 1000UL,
    0,
    DEFAULT_DISCHARGE_REST_SEC * 1000UL
};

float dischargeV = DEFAULT_DISCHARGE_V;
float chargeV = DEFAULT_CHARGE_V;
float maxT = DEFAULT_MAX_T;
float maxI = DEFAULT_MAX_I;

float tempRate = DEFAULT_TEMP_RATE;
float ndvDrop = DEFAULT_NDV_DROP;

bool ndvEnabled = DEFAULT_NDV;

uint32_t ndvHoldoff = DEFAULT_NDV_HOLDOFF_SEC * 1000UL;
uint32_t ndvConfirm = DEFAULT_NDV_CONFIRM_SEC * 1000UL;

uint32_t trendStart = 0, trendLast = 0, ndvSince = 0;
bool ndvPending = false;
float trendBaseT = 0, peakV = 0;
double trendVSum = 0, trendTSum = 0;
uint32_t trendSamples = 0;

String lastTermination = "None";

bool energized = false;
bool adcReady = false;

uint32_t lastIdleSerial = 0;

bool cycling = DEFAULT_CYCLING;
bool standaloneHalf = false;
bool standaloneCharge = false;
bool ready = false;
bool running = false;
bool clockSet = false;

int phase = 0;

uint32_t phaseStart = 0;
uint32_t lastLog = 0;
uint32_t lastOff = 0;
uint32_t cycleStart = 0;
uint32_t lastFlush = 0;

double sums[5] = {};

uint32_t samples = 0;
uint32_t envSamples = 0;

String status = "Stopped";
String filename = "";
