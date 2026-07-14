#if defined(NRF52_PLATFORM)

#include "NRF52InternalWatchdog.h"
#include <nrf.h>

// Feed at half the timeout to guarantee margin before expiry.
#define _WDT_FEED_INTERVAL_MS ((unsigned long)(WDT_TIMEOUT_MS) / 2UL)

bool NRF52InternalWatchdog::begin() {
    last_feed_watchdog = 0;

    // CRV = timeout_ms * 32768 Hz / 1000 ms - 1
    // Safe for WDT_TIMEOUT_MS up to ~131 000 ms before uint32_t overflow.
    uint32_t crv = (uint32_t)((unsigned long)(WDT_TIMEOUT_MS) * 32768UL / 1000UL) - 1U;

    // Keep running during CPU sleep (SLEEP=Run); don't pause on debugger halt.
    NRF_WDT->CONFIG = (WDT_CONFIG_SLEEP_Run << WDT_CONFIG_SLEEP_Pos);
    NRF_WDT->CRV    = crv;
    // Enable reload register 0.
    NRF_WDT->RREN   = (WDT_RREN_RR0_Enabled << WDT_RREN_RR0_Pos);
    // Start — cannot be stopped after this.
    NRF_WDT->TASKS_START = 1UL;

    feed();
    return true;
}

void NRF52InternalWatchdog::loop() {
#ifdef WDT_TEST_DEADLOCK_SECS
    // Debug: deliberately hang after N seconds to verify the WDT fires.
    if (millis() >= (unsigned long)(WDT_TEST_DEADLOCK_SECS) * 1000UL) {
        while (1) { }
    }
#endif
    if ((unsigned long)(millis() - last_feed_watchdog) >= _WDT_FEED_INTERVAL_MS) {
        feed();
    }
}

unsigned long NRF52InternalWatchdog::getIntervalMs() const {
    unsigned long elapsed = (unsigned long)(millis() - last_feed_watchdog);
    if (elapsed >= _WDT_FEED_INTERVAL_MS) return 0UL;
    return _WDT_FEED_INTERVAL_MS - elapsed;
}

void NRF52InternalWatchdog::feed() {
    NRF_WDT->RR[0] = WDT_RR_RR_Reload;
    last_feed_watchdog = millis();
}

#endif // NRF52_PLATFORM
