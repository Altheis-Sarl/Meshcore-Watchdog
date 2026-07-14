#if defined(RP2040_PLATFORM)

#include "RP2040InternalWatchdog.h"
#include <hardware/watchdog.h>

// RP2040 hardware watchdog limit is ~8388 ms (Pico SDK silently caps at 0x7FFFFF us).
// We cap at 8000 ms to stay safely within the limit.
#define _RP2040_HW_MAX_MS    8000UL
#define _RP2040_HW_MS        ((unsigned long)(WDT_TIMEOUT_MS) > _RP2040_HW_MAX_MS \
                                  ? _RP2040_HW_MAX_MS : (unsigned long)(WDT_TIMEOUT_MS))
#define _WDT_FEED_INTERVAL_MS (_RP2040_HW_MS / 2UL)

bool RP2040InternalWatchdog::begin() {
    last_feed_watchdog = 0;
    // pause_on_debug=true: WDT pauses when debugger halts the core.
    watchdog_enable((uint32_t)_RP2040_HW_MS, true);
    feed();
    return true;
}

void RP2040InternalWatchdog::loop() {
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

unsigned long RP2040InternalWatchdog::getIntervalMs() const {
    unsigned long elapsed = (unsigned long)(millis() - last_feed_watchdog);
    if (elapsed >= _WDT_FEED_INTERVAL_MS) return 0UL;
    return _WDT_FEED_INTERVAL_MS - elapsed;
}

void RP2040InternalWatchdog::feed() {
    watchdog_update();
    last_feed_watchdog = millis();
}

#endif // RP2040_PLATFORM
