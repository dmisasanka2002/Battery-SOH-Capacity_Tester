#pragma once

// Configures relay pins and forces both relays OFF.
void relaysBegin();

// Both relays OFF; records the time for the dead-time check.
void allOff();
