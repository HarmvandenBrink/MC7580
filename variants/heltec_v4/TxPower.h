#pragma once
#include <stdint.h>

// Transmit power of the Heltec V4: from the power at the antenna (what the user sets) to the setting of the radio chip.
//
// The V4 has a power amplifier behind the SX1262. The chip itself takes -9..22 dBm and refuses anything higher, so 28
// can not be sent to it as such: 28 dBm at the antenna is chip setting 22 (MeshCore FAQ 7.7: 10 -> 22 dBm, 22 -> 28 dBm).
// Below the limit the gain is constant; near it the amplifier saturates and adds less and less.
// Gain as measured by Meshtastic: V4.2 (GC1109) 11 dB up to chip setting 15, V4.3 (KCT8103L) 13 dB up to 13.

#define V4_ANT_MAX      28    // dBm at the antenna, both amplifiers
#define V4_ANT_DEFAULT  22    // the same as the V3 and as MeshCore's default for the V4
#define V4_CHIP_MIN    (-9)
#define V4_CHIP_MAX     22

static inline int v4AntMin(bool kct8103l) { return V4_CHIP_MIN + (kct8103l ? 13 : 11); }

static inline int8_t v4ChipPower(int ant_dbm, bool kct8103l) {
  if (ant_dbm >= V4_ANT_MAX) return V4_CHIP_MAX;
  if (ant_dbm == 27) return kct8103l ? 16 : 18;        // saturating: 11 and 9 dB left
  int chip = ant_dbm - (kct8103l ? 13 : 11);
  return (int8_t)(chip < V4_CHIP_MIN ? V4_CHIP_MIN : chip);
}
