#pragma once
#include <stdint.h>
#include <math.h>
inline uint16_t noteFrequency(uint8_t midi) {
  if (!midi) return 0;
  return uint16_t(440.0 * pow(2.0, (int(midi) - 69) / 12.0) + 0.5);
}
inline uint32_t noteDuration(uint8_t ticks, uint16_t bpm) {
  return bpm ? uint32_t(ticks) * 30000UL / bpm : 0;
}
inline uint8_t envelope(uint8_t brightness, uint32_t elapsed, uint32_t gate) {
  return gate && elapsed < gate ? uint8_t(uint32_t(brightness) * (gate - elapsed) / gate) : 0;
}
inline int8_t songCommand(char c) {
  if (c >= '4' && c <= '8') return c - '4';
  if (c >= 'a' && c <= 'e') return c - 'a';
  if (c >= 'A' && c <= 'E') return c - 'A';
  return -1;
}
inline bool motionTrigger(bool enabled, bool ready, bool high, bool previous, bool playing, bool seen, uint32_t now, uint32_t last, uint32_t cooldown) {
  return enabled && ready && high && !previous && !playing && (!seen || uint32_t(now - last) >= cooldown);
}

// Echo time for round trip: approximately 58 microseconds/cm at room temperature.
// Hysteresis: enter at <=20 cm, leave beyond 25 cm; no echo is not a detection.
inline bool proximityNear(uint32_t echoUs, bool wasNear) {
  if (!echoUs) return false;
  return echoUs <= (wasNear ? 1450UL : 1160UL);
}
