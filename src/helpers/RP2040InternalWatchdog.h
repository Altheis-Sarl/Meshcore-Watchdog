#pragma once
#if defined(RP2040_PLATFORM)

#include <helpers/ExternalWatchdogManager.h>

#ifndef WDT_TIMEOUT_MS
  #define WDT_TIMEOUT_MS 120000UL
#endif

// RP2040 hardware watchdog — uses the Pico SDK watchdog peripheral.
// Hardware maximum is ~8388 ms; values above are silently capped to 8000 ms.
// Once enabled it cannot be stopped; this is intentional for unattended relays.
class RP2040InternalWatchdog : public ExternalWatchdogManager {
public:
    bool begin() override;
    void loop() override;
    unsigned long getIntervalMs() const override;
    void feed() override;
};

#endif // RP2040_PLATFORM
