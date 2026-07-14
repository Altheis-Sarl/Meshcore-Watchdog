#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/AutoDiscoverRTCClock.h>
#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <helpers/SensorManager.h>
#include <RAK11310Board.h>

#ifdef HAS_EXTERNAL_WATCHDOG
  #include <helpers/RP2040InternalWatchdog.h>
#endif

extern RAK11310Board board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
extern SensorManager sensors;

#ifdef HAS_EXTERNAL_WATCHDOG
  extern RP2040InternalWatchdog external_watchdog;
#endif

bool radio_init();
mesh::LocalIdentity radio_new_identity();

