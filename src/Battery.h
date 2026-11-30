#pragma once

#include <Arduino.h>

// ============================================================================
// BATTERY GAUGE — JC3248W535C Touch 3.5" only
//
// The module wires the LiPo rail to GPIO 5 through a 33K/100K divider. GPIO 5 is
// also channel CH04, so the gauge only runs while CH04 is set to "battery"; every
// function below is a no-op / returns false otherwise.
//
// On boards without a battery connector all of this compiles to nothing.
// ============================================================================

#ifdef BOARD_JC3248W535C

void initBattery();        // configure the ADC; no-op unless CH04 is set to "battery"
void batteryLoop();        // call from loop(); samples every 10 s, logs every 30 s
bool batteryAvailable();   // false when the gauge is off, or when no cell is connected
bool batteryNoCell();      // true when the pin rails: no cell connected / battery switch off
int  batteryPercent();     // 0..100
int  batteryMilliVolts();  // calibrated cell voltage — diagnostics / logging
bool batteryChanged();     // true once after the percentage changed (clears the flag)

#else

inline void initBattery() {}
inline void batteryLoop() {}
inline bool batteryAvailable() { return false; }
inline bool batteryNoCell()    { return false; }
inline int  batteryPercent()   { return 0; }
inline int  batteryMilliVolts(){ return 0; }
inline bool batteryChanged()   { return false; }

#endif  // BOARD_JC3248W535C
