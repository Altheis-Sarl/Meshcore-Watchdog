#pragma once
#if defined(NRF52_PLATFORM)

#include <helpers/ExternalWatchdogManager.h>

#ifndef WDT_TIMEOUT_MS
  #define WDT_TIMEOUT_MS 120000UL
#endif

// NRF52 hardware watchdog — uses NRF_WDT peripheral (32.768 kHz clock).
// Once started it cannot be stopped; this is intentional for unattended relays.
class NRF52InternalWatchdog : public ExternalWatchdogManager {
public:
    bool begin() override;
    void loop() override;
    unsigned long getIntervalMs() const override;
    void feed() override;
};

#endif // NRF52_PLATFORM
