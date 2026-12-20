#pragma once

#include <Arduino.h>

// Stops the test, forces both relays OFF, closes the CSV.
void stopTest(String why);

// Enters phase p (0 charge, 1 rest, 2 discharge, 3 rest), relays OFF.
void enterPhase(int p);

// One iteration of the running-test state machine.
void runTestStep();

// One iteration of the idle behaviour (serial monitor print + delay).
void idleStep();
