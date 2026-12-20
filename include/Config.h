#pragma once

#include <Arduino.h>
#include <Adafruit_ADS1X15.h>

// ============================================================
// USER CONFIGURATION - edit settings here before uploading
// ============================================================

// DHT11 configuration
#define DHTPIN 4
#define DHTTYPE DHT11

const uint32_t DHT_INTERVAL_MS = 1000;

// Main hardware configuration
const int CHARGE = 27, DISCHARGE = 26, SD_CS = 5;
const int I2C_SDA = 22, I2C_SCL = 21, SD_SCK = 18, SD_MISO = 19, SD_MOSI = 23;

const int RELAY_ON = LOW, RELAY_OFF = HIGH;

// ADS1115 channels
// A3 environmental NTC has been removed.
const int VOLTAGE_CH = 0, CURRENT_CH = 1, BATTERY_NTC_CH = 2;

constexpr adsGain_t ADS_GAIN = GAIN_ONE;
static_assert(ADS_GAIN == GAIN_ONE, "Recalibrate A0 before changing gain");

// A0 calibration
const float ACS_R_TOP = 20000, ACS_R_BOTTOM = 10000, ACS_SENSITIVITY = 0.100f;

constexpr float VOLTAGE_CALIBRATION_SLOPE = 0.000396f;
constexpr float VOLTAGE_CALIBRATION_INTERCEPT = -0.010184f;

const float currentCalibration = 1, acsZeroVoltage = 2.500;

const uint16_t ADC_RATE = RATE_ADS1115_475SPS;
const uint32_t SD_FLUSH_MS = 1000;

// NTC configuration (battery temperature only)
const float NTC_R0 = 100000, NTC_FIXED = 100000, NTC_BETA = 3950;
const float NTC_T0 = 298.15f, NTC_SUPPLY = 3.3f;
const float NTC_RAIL_MARGIN = 0.001f;

const uint32_t DEAD_MS = 5000, LOG_MS = 100, IDLE_DELAY_MS = 2;

const uint32_t DEFAULT_MODULE = 1, DEFAULT_CYCLE = 1, DEFAULT_COUNT = 1;
const bool DEFAULT_CYCLING = false;

// Battery test defaults
const float DEFAULT_CHARGE_V = 8.6f, DEFAULT_DISCHARGE_V = 6.0f;
const float HARD_CHARGE_V = 8.6f, HARD_DISCHARGE_V = 5.9f, HARD_MAX_T = 40.0f;

const uint32_t MIN_CHARGE_REST_SEC = 120, MIN_DISCHARGE_REST_SEC = 300;

const uint32_t DEFAULT_CHARGE_REST_SEC = 900;
const uint32_t DEFAULT_DISCHARGE_REST_SEC = 300;

const float DEFAULT_MAX_I = 5.0f;
const float DEFAULT_MAX_T = 40.0f, DEFAULT_TEMP_RATE = 1.0f;

const bool DEFAULT_NDV = false;
const float DEFAULT_NDV_DROP = 0.030f;

const uint32_t DEFAULT_NDV_HOLDOFF_SEC = 300, DEFAULT_NDV_CONFIRM_SEC = 30;

const uint32_t TREND_WINDOW_MS = 60000, TREND_UPDATE_MS = 1000;

const float MAX_TEMP_RATE = 1.0f, MIN_NDV_DROP = 0.010f;

const uint32_t MIN_NDV_HOLDOFF_SEC = 300, MIN_NDV_CONFIRM_SEC = 30;

const uint32_t MAX_ID = 1000000, MAX_CONFIG_SECONDS = 86400;

const float MAX_ALLOWED_I = 5.0f;

const char WIFI_NAME[] = "BatteryTester";
const char WIFI_PASSWORD[] = "battery123";

const char TIME_ZONE[] = "IST-5:30";

const char MODULE_PREFIX[] = "/Module_";
const char CYCLE_PREFIX[] = "Cycle_";

// Updated CSV header
const char CSV_HEADER[] =
    "Timestamp,Elapsed Time (ms),Module Nb.,Voltage,Current,"
    "Battery Temperature,Env. Temperature,Env. Humidity (%),"
    "Mode,Method,Cycle Nb.";

const uint16_t WEB_PORT = 80, I2C_TIMEOUT_MS = 10;

const uint32_t I2C_CLOCK_HZ = 100000;
const uint32_t ADC_CONVERSION_TIMEOUT_MS = 20;

const uint8_t ADC_ADDRESS = 0x48;
const uint8_t ADC_CONFIG_REG = 0x01;
const uint8_t ADC_DATA_REG = 0x00;

const float ADC_LSB_V = 0.000125f;
const float ADC_SUPPLY_V = 3.3f;

const float ADC_NEGATIVE_TOLERANCE_V = 0.002f;
const float ADC_INPUT_TOLERANCE_V = 0.01f;

static_assert(GAIN_ONE == 0x0200, "Unexpected ADS1115 gain encoding");

const uint32_t SERIAL_BAUD = 115200;
const uint32_t WEB_REFRESH_MS = 1000;

const bool SERIAL_LIVE_OUTPUT = true;
const bool SERIAL_IDLE_OUTPUT = true;
const bool SERIAL_EVENTS = true;

const uint32_t SERIAL_IDLE_MS = 1000;

const double MIN_EPOCH = 1700000000.0;
const double MAX_EPOCH = 4102444800.0;

// Phase names (defined in state.cpp)
extern const char *methods[];
