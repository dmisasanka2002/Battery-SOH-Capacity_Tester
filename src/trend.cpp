#include "trend.h"
#include "state.h"

void resetTrend()
{
  trendStart = trendLast = millis();

  trendBaseT = tb;

  peakV = 0;

  ndvSince = 0;
  ndvPending = false;

  trendVSum = trendTSum = 0;

  trendSamples = 0;
}

String chargeTrend(uint32_t now, bool &normal)
{
  normal = false;

  trendVSum += v;
  trendTSum += tb;

  trendSamples++;

  if (now - trendLast < TREND_UPDATE_MS)
    return "";

  float av = trendVSum / trendSamples;
  float at = trendTSum / trendSamples;

  trendVSum = trendTSum = 0;
  trendSamples = 0;

  trendLast = now;

  if (now - trendStart >= TREND_WINDOW_MS)
  {
    float rate =
        (at - trendBaseT) * 60000.0f /
        (now - trendStart);

    trendStart = now;
    trendBaseT = at;

    if (rate >= tempRate)
      return "Excessive battery temperature rise";
  }

  if (!ndvEnabled || now - phaseStart < ndvHoldoff)
    return "";

  if (av > peakV)
  {
    peakV = av;
    ndvPending = false;
  }

  if (peakV - av >= ndvDrop)
  {
    if (!ndvPending)
    {
      ndvPending = true;
      ndvSince = now;
    }
    else if (now - ndvSince >= ndvConfirm)
    {
      normal = true;
      return "Negative delta voltage cutoff";
    }
  }
  else
  {
    ndvPending = false;
  }

  return "";
}
