#include <Arduino.h>
#include "relays.h"
#include "state.h"

void relaysBegin()
{
  digitalWrite(CHARGE, RELAY_OFF);
  digitalWrite(DISCHARGE, RELAY_OFF);

  pinMode(CHARGE, OUTPUT);
  pinMode(DISCHARGE, OUTPUT);

  allOff();
}

void allOff()
{
  digitalWrite(CHARGE, RELAY_OFF);
  digitalWrite(DISCHARGE, RELAY_OFF);

  lastOff = millis();
}
