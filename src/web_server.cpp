#include <WebServer.h>
#include <SD.h>
#include <sys/time.h>
#include <time.h>
#include <math.h>
#include "web_server.h"
#include "web_page.h"
#include "state.h"
#include "sensors.h"
#include "logger.h"
#include "test_control.h"

static WebServer server(WEB_PORT);

// ============================================================
// CLOCK SYNCHRONIZATION
// ============================================================

static void syncClock()
{
  if (running)
  {
    server.send(409, "text/plain", "Stop test before setting clock");
    return;
  }

  double epoch = server.arg("epoch").toDouble();

  if (!isfinite(epoch) || epoch < MIN_EPOCH || epoch > MAX_EPOCH)
  {
    server.send(400, "text/plain", "Invalid clock");
    return;
  }

  struct timeval tv = {
      (time_t)epoch,
      (suseconds_t)((epoch - floor(epoch)) * 1000000)
  };

  clockSet = (settimeofday(&tv, nullptr) == 0);

  if (SERIAL_EVENTS)
    Serial.println(clockSet ? "# Clock synchronized" : "# Clock synchronization failed");

  server.send(
      clockSet ? 200 : 500,
      "text/plain",
      clockSet ? "Clock synchronized" : "Clock failed");
}

// ============================================================
// SERVE DASHBOARD
// ============================================================

static void serveDashboard()
{
  String page = PAGE;

  page.replace("%MODULE%", String(DEFAULT_MODULE));
  page.replace("%CYCLE%", String(DEFAULT_CYCLE));
  page.replace("%COUNT%", String(DEFAULT_COUNT));

  page.replace("%MAX_ID%", String(MAX_ID));
  page.replace("%MAX_SECONDS%", String(MAX_CONFIG_SECONDS));
  page.replace("%MAX_MIN%", String(MAX_CONFIG_SECONDS / 60));

  page.replace("%REST_CH%", String(MIN_CHARGE_REST_SEC / 60));
  page.replace("%REST_DIS%", String(MIN_DISCHARGE_REST_SEC / 60));

  page.replace("%D1%", String(DEFAULT_CHARGE_REST_SEC / 60));
  page.replace("%D3%", String(DEFAULT_DISCHARGE_REST_SEC / 60));

  page.replace("%HARD_V%", String(HARD_CHARGE_V, 2));
  page.replace("%FLOOR_V%", String(HARD_DISCHARGE_V, 2));

  page.replace("%HARD_T%", String(HARD_MAX_T, 1));
  page.replace("%MAX_I%", String(MAX_ALLOWED_I, 2));

  page.replace("%MAX_RATE%", String(MAX_TEMP_RATE, 1));
  page.replace("%RATE%", String(DEFAULT_TEMP_RATE, 1));

  page.replace("%NDV_CHECK%", DEFAULT_NDV ? "checked" : "");

  page.replace("%DROP%", String(DEFAULT_NDV_DROP * 1000, 0));
  page.replace("%MIN_DROP%", String(MIN_NDV_DROP * 1000, 0));

  page.replace("%HOLD%", String(DEFAULT_NDV_HOLDOFF_SEC));
  page.replace("%CONFIRM%", String(DEFAULT_NDV_CONFIRM_SEC));

  page.replace("%MIN_HOLD%", String(MIN_NDV_HOLDOFF_SEC));
  page.replace("%MIN_CONFIRM%", String(MIN_NDV_CONFIRM_SEC));

  page.replace("%CAP_SELECTED%", DEFAULT_CYCLING ? "" : "selected");
  page.replace("%CYC_SELECTED%", DEFAULT_CYCLING ? "selected" : "");

  page.replace("%minV%", String(DEFAULT_DISCHARGE_V, 2));
  page.replace("%maxV%", String(DEFAULT_CHARGE_V, 2));

  page.replace("%maxT%", DEFAULT_MAX_T > 0 ? String(DEFAULT_MAX_T) : String(""));
  page.replace("%maxI%", DEFAULT_MAX_I > 0 ? String(DEFAULT_MAX_I) : String(""));

  page.replace("%REFRESH%", String(WEB_REFRESH_MS));

  server.send(200, "text/html", page);
}

// ============================================================
// ARGUMENT VALIDATION
// ============================================================

static bool integerArg(const char *key, uint32_t lo, uint32_t hi, uint32_t &out)
{
  String s = server.arg(key);

  if (!s.length())
    return false;

  for (unsigned j = 0; j < s.length(); j++)
    if (!isDigit(s[j]))
      return false;

  double n = s.toDouble();

  if (n < lo || n > hi)
    return false;

  out = (uint32_t)n;

  return true;
}

static bool floatArg(const char *key, float &out)
{
  String s = server.arg(key);

  char *end;

  out = strtof(s.c_str(), &end);

  return s.length() &&
         end != s.c_str() &&
         *end == '\0' &&
         isfinite(out);
}

// ============================================================
// START TEST (/start, /charge, /discharge)
// ============================================================

static void startTest()
{
  const bool requestChargeHalf = server.uri() == "/charge";
  const bool requestDischargeHalf = server.uri() == "/discharge";
  const bool requestHalf = requestChargeHalf || requestDischargeHalf;

  if (running || !ready || !clockSet)
  {
    server.send(409, "text/plain",
                "Stop existing test; verify SD, ADC and clock");
    return;
  }

  uint32_t m, c, n, d1, d3, hold, confirm;

  float lo, hi, mt, mi, rate, drop;

  String mode = server.arg("mode");

  bool ok =
      integerArg("module", 1, MAX_ID, m) &&
      integerArg("cycle", 1, MAX_ID, c) &&
      integerArg("count", 1, MAX_ID, n) &&
      floatArg("minV", lo) &&
      floatArg("maxV", hi) &&
      floatArg("maxT", mt) &&
      floatArg("maxI", mi) &&
      floatArg("rate", rate) &&
      floatArg("drop", drop) &&
      integerArg("hold", MIN_NDV_HOLDOFF_SEC,
                 MAX_CONFIG_SECONDS, hold) &&
      integerArg("confirm", MIN_NDV_CONFIRM_SEC,
                 MAX_CONFIG_SECONDS, confirm);

  ok = integerArg("d1", MIN_CHARGE_REST_SEC / 60,
                  MAX_CONFIG_SECONDS / 60, d1) && ok;

  ok = integerArg("d3", MIN_DISCHARGE_REST_SEC / 60,
                  MAX_CONFIG_SECONDS / 60, d3) && ok;

  if (!ok ||
      !server.hasArg("verified") ||
      lo < HARD_DISCHARGE_V ||
      lo > 6.0f ||
      hi <= 6.0f ||
      hi > HARD_CHARGE_V ||
      mt <= 0 ||
      mt > HARD_MAX_T ||
      mi <= 0 ||
      mi > MAX_ALLOWED_I ||
      rate <= 0 ||
      rate > MAX_TEMP_RATE ||
      drop < MIN_NDV_DROP * 1000 ||
      drop > 1000 ||
      (mode != "Capacity Test" && mode != "Cycling Test") ||
      (mode == "Cycling Test" && n > MAX_ID - c + 1))
  {
    server.send(400, "text/plain",
                "Invalid settings or unconfirmed safety limits");
    return;
  }

  moduleNb = m;
  cycleNb = c;

  standaloneHalf = requestHalf;
  standaloneCharge = requestChargeHalf;

  // The normal Start test path retains its original cycling behaviour.
  cycling = !standaloneHalf && mode == "Cycling Test";

  totalCycles = standaloneHalf ? 1 : (cycling ? n : 1);

  completed = 0;

  dischargeV = lo;
  chargeV = hi;

  maxT = mt;
  maxI = mi;

  tempRate = rate;

  ndvDrop = drop / 1000;

  ndvEnabled = server.hasArg("ndv");

  ndvHoldoff = hold * 1000UL;
  ndvConfirm = confirm * 1000UL;

  // Only rest periods are timed. Charging and discharging
  // continue until their normal cutoff or safety stop conditions.
  durations[1] = d1 * 60000UL;
  durations[3] = d3 * 60000UL;

  phase = standaloneHalf ? (standaloneCharge ? 0 : 2) : 0;

  energized = false;

  lastTermination = "None";

  sample();

  String fault = safetyFault();

  if (fault.length())
  {
    server.send(400, "text/plain",
                "Initial sensor fault: " + fault);
    return;
  }

  if (!openCycleFile())
  {
    stopTest("Cannot create cycle CSV");

    server.send(500, "text/plain", status);

    return;
  }

  running = true;

  enterPhase(phase);

  lastLog = millis();

  server.send(200, "text/plain",
              "Test accepted; initial relay dead time");
}

// ============================================================
// SAFE FILE PATH
// ============================================================

static bool safePath(String path)
{
  if (!path.startsWith(MODULE_PREFIX) ||
      !path.endsWith(".csv") ||
      path.indexOf("..") >= 0)
    return false;

  int firstSlash = path.indexOf('/', 1);
  if (firstSlash < 0)
    return false;

  int secondSlash = path.indexOf('/', firstSlash + 1);
  if (secondSlash >= 0 && path.indexOf('/', secondSlash + 1) >= 0)
    return false;

  // Permit /Module_xxx/file.csv and /Module_xxx/CT_cycle/file.csv.
  if (secondSlash >= 0)
  {
    String cycleFolder = path.substring(firstSlash + 1, secondSlash);
    if (!cycleFolder.startsWith("CT_") || cycleFolder.length() <= 3)
      return false;
  }

  for (unsigned j = 1; j < path.length(); j++)
  {
    char c = path[j];
    if (!isAlphaNumeric(c) &&
        c != '_' &&
        c != '-' &&
        c != '.' &&
        c != '/')
      return false;
  }

  return true;
}

// ============================================================
// SERVE SD FILES
// ============================================================

static void sendModuleFiles(File &directory, const String &folder, uint8_t depth)
{
  for (File entry = directory.openNextFile(); entry; entry = directory.openNextFile())
  {
    String name = String(entry.name());
    int slash = name.lastIndexOf('/');
    if (slash >= 0)
      name = name.substring(slash + 1);

    if (entry.isDirectory())
    {
      // Only list CT_<cycle> subfolders directly inside a module.
      if (depth == 0 && name.startsWith("CT_"))
      {
        String subfolder = folder + "/" + name;
        server.sendContent("<h4>" + subfolder + "</h4><ul>");
        sendModuleFiles(entry, subfolder, 1);
        server.sendContent("</ul>");
      }
    }
    else
    {
      String path = folder + "/" + name;
      if (safePath(path))
      {
        server.sendContent(
            "<li>" + name +
            " (" + String((unsigned long)entry.size()) +
            " bytes) <a href='/download?path=" +
            path + "'>Download</a></li>");
      }
    }

    entry.close();
  }
}

static void serveFiles()
{
  if (running)
  {
    server.send(409, "text/plain",
                "Stop test before browsing files");
    return;
  }

  File root = SD.open("/");
  if (!root)
  {
    server.send(500, "text/plain", "SD unavailable");
    return;
  }

  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(
      200,
      "text/html",
      "<!doctype html><meta name='viewport' content='width=device-width'><h2>Saved CSV files</h2><a href='/'>Back to dashboard</a>");

  for (File dir = root.openNextFile(); dir; dir = root.openNextFile())
  {
    String folder = String(dir.name());
    if (!folder.startsWith("/"))
      folder = "/" + folder;

    if (dir.isDirectory() && folder.startsWith(MODULE_PREFIX))
    {
      bool valid = true;
      for (unsigned j = 1; j < folder.length(); j++)
        if (!isAlphaNumeric(folder[j]) && folder[j] != '_')
          valid = false;

      if (valid)
      {
        server.sendContent("<h3>" + folder + "</h3><ul>");
        sendModuleFiles(dir, folder, 0);
        server.sendContent("</ul>");
      }
    }

    dir.close();
  }

  root.close();
  server.sendContent("");
}

// ============================================================
// DOWNLOAD CSV
// ============================================================

static void downloadFile()
{
  if (running)
  {
    server.send(409, "text/plain",
                "Stop test before downloading");
    return;
  }

  String path = server.arg("path");

  if (!safePath(path))
  {
    server.send(400, "text/plain", "Invalid file path");
    return;
  }

  File f = SD.open(path, FILE_READ);

  if (!f || f.isDirectory())
  {
    if (f)
      f.close();

    server.send(404, "text/plain", "File not found");

    return;
  }

  server.sendHeader(
      "Content-Disposition",
      "attachment; filename=\"" +
          path.substring(path.lastIndexOf('/') + 1) + "\"");

  server.streamFile(f, "text/csv");

  f.close();
}

// ============================================================
// STOP and STATUS
// ============================================================

static void handleStop()
{
  stopTest("Stopped by operator");
  server.send(200, "text/plain", status);
}

static void handleStatus()
{
  server.send(
      200,
      "text/plain",
      status +
      "\nClock: " + (clockSet ? timestamp() : String("Not set")) +
      "\nModule: " + String(moduleNb) +
      " | Cycle: " + String(cycleNb) +
      "\nV: " + String(v, 3) +
      " | A: " + String(i, 4) +
      "\nBattery C: " + String(tb, 2) +
      " | Env C: " + String(te, 1) +
      " | Humidity: " + String(envHumidity, 1) +
      "\nLast termination: " + lastTermination +
      "\nRunning: " + String(running ? "YES" : "NO") +
      "\nCSV: " + filename);
}

// ============================================================
// PUBLIC API
// ============================================================

void webBegin()
{
  server.on("/", HTTP_GET, serveDashboard);

  server.on("/files", HTTP_GET, serveFiles);

  server.on("/download", HTTP_GET, downloadFile);

  server.on("/clock", HTTP_POST, syncClock);

  server.on("/start", HTTP_POST, startTest);
  server.on("/charge", HTTP_POST, startTest);
  server.on("/discharge", HTTP_POST, startTest);

  server.on("/stop", HTTP_POST, handleStop);

  server.on("/status", HTTP_GET, handleStatus);

  server.begin();
}

void webHandle()
{
  server.handleClient();
}
