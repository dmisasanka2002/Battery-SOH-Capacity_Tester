#include <SD.h>
#include <sys/time.h>
#include <time.h>
#include <math.h>
#include "logger.h"
#include "state.h"
#include "test_control.h"

void resetAverage()
{
  for (int j = 0; j < 5; j++)
    sums[j] = 0;

  samples = 0;
  envSamples = 0;
}

void accumulateSample()
{
  sums[0] += v;
  sums[1] += i;
  sums[2] += tb;

  // Environmental temperature and humidity
  // are averaged together when both readings are valid.

  if (isfinite(te) && isfinite(envHumidity))
  {
    sums[3] += te;

    sums[4] += envHumidity;

    envSamples++;
  }

  samples++;
}

String timestamp()
{
  struct timeval tv;

  gettimeofday(&tv, nullptr);

  struct tm tmv;

  localtime_r(&tv.tv_sec, &tmv);

  char b[40];

  strftime(b, sizeof(b), "%Y-%m-%d %H:%M:%S", &tmv);

  char ms[5];

  snprintf(ms, sizeof(ms), ".%03ld",
           (long)(tv.tv_usec / 1000));

  return String(b) + ms;
}

bool openCycleFile()
{
  if (logFile)
  {
    logFile.flush();
    logFile.close();
  }

  char moduleId[16];

  snprintf(moduleId, sizeof(moduleId), "%03lu",
           (unsigned long)moduleNb);

  String folder = String(MODULE_PREFIX) + moduleId;

  if (!SD.exists(folder) && !SD.mkdir(folder))
    return false;

  // Independent charge/discharge runs share a CT_<cycle> folder.
  String dataFolder = folder;
  if (standaloneHalf)
  {
    dataFolder += "/CT_" + String(cycleNb);
    if (!SD.exists(dataFolder) && !SD.mkdir(dataFolder))
      return false;
  }

  struct tm tmv;

  time_t wall = time(nullptr);

  localtime_r(&wall, &tmv);

  char date[16];

  strftime(date, sizeof(date), "%Y-%m-%d", &tmv);

  String base =
      dataFolder + "/" + date + "_Module_" + moduleId + "_";

  if (standaloneHalf)
    base += standaloneCharge ? "Charging_half" : "Discharging_half";
  else
    base += String(cycling ? "Cycling_Test" : "Capacity_Test") +
            "_" + CYCLE_PREFIX + String(cycleNb);

  filename = base + ".csv";

  // Never overwrite existing data.
  for (uint32_t attempt = 2; SD.exists(filename); attempt++)
    filename = base + "_Run_" + String(attempt) + ".csv";

  logFile = SD.open(filename, FILE_WRITE);

  if (!logFile)
    return false;

  if (logFile.println(CSV_HEADER) != strlen(CSV_HEADER) + 2)
  {
    logFile.close();
    return false;
  }

  logFile.flush();

  cycleStart = lastFlush = millis();

  resetAverage();

  if (SERIAL_EVENTS)
    Serial.println("# CSV opened: " + filename);

  if (SERIAL_LIVE_OUTPUT)
    Serial.println(CSV_HEADER);

  return true;
}

void logData()
{
  if (!samples)
    return;

  uint32_t elapsed = millis() - cycleStart;

  String row =
      timestamp() + "," +
      String(elapsed) + "," +
      String(moduleNb) + "," +
      String(sums[0] / samples, 3) + "," +
      String(sums[1] / samples, 4) + "," +
      String(sums[2] / samples, 2) + "," +
      (envSamples ? String(sums[3] / envSamples, 1) : String("NaN")) + "," +
      (envSamples ? String(sums[4] / envSamples, 1) : String("NaN")) + "," +
      (standaloneHalf
           ? (standaloneCharge ? "Charge Half Test" : "Discharge Half Test")
           : (cycling ? "Cycling Test" : "Capacity Test")) + "," +
      methods[phase] + "," +
      String(cycleNb);

  resetAverage();

  if (SERIAL_LIVE_OUTPUT)
    Serial.println(row);

  if (!logFile || logFile.println(row) != row.length() + 2)
  {
    stopTest("SD write failed");
    return;
  }

  if (millis() - lastFlush >= SD_FLUSH_MS)
  {
    logFile.flush();

    if (logFile.getWriteError())
    {
      stopTest("SD flush/write error");
      return;
    }

    lastFlush = millis();
  }
}
