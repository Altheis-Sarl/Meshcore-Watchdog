#include "RAK11310Board.h"

#include <Arduino.h>
#include <Wire.h>
#include <hardware/watchdog.h>

void RAK11310Board::begin() {
  // Capture reset reason before watchdog_enable() could alter the register.
  reset_reason = 0;
  if (watchdog_caused_reboot()) {
    reset_reason |= RP2040_RESET_WATCHDOG;
  } else {
    reset_reason |= RP2040_RESET_POWERON;
  }

  // for future use, sub-classes SHOULD call this from their begin()
  startup_reason = BD_STARTUP_NORMAL;

#ifdef P_LORA_TX_LED
  pinMode(P_LORA_TX_LED, OUTPUT);
#endif

#ifdef PIN_VBAT_READ
  pinMode(PIN_VBAT_READ, INPUT);
#endif

#if defined(PIN_BOARD_SDA) && defined(PIN_BOARD_SCL)
  Wire.setSDA(PIN_BOARD_SDA);
  Wire.setSCL(PIN_BOARD_SCL);
#endif

  Wire.begin();

  delay(10); // give sx1262 some time to power up
}

bool RAK11310Board::startOTAUpdate(const char *id, char reply[]) {
  return false;
}

const char* RAK11310Board::getResetReasonString(uint32_t reason) {
  if (reason & RP2040_RESET_WATCHDOG) return "Watchdog";
  if (reason & RP2040_RESET_SOFT)     return "Soft Reset";
  if (reason & RP2040_RESET_POWERON)  return "Power On";
  return "Unknown";
}
