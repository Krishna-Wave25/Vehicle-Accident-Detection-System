#ifndef DETECTOR_H
#define DETECTOR_H
#include <stdint.h>
#include <math.h>
class Detector {
public:
  enum State { MONITOR, COUNTDOWN, ALERT, LATCHED };
  State state = MONITOR;
  static constexpr float THRESHOLD_G = 3.0f;
  static constexpr uint32_t CANCEL_MS = 10000;
  static constexpr uint32_t SAMPLE_GAP_MS = 100;
  uint32_t started = 0, lastHit = 0;
  uint8_t hits = 0;
  float peak = 0;
  void sample(float g, uint32_t now) {
    if (state != MONITOR) return;
    if (!isfinite(g) || g < THRESHOLD_G) { hits = 0; return; }
    if (hits && uint32_t(now-lastHit) > SAMPLE_GAP_MS) hits = 0;
    if (!hits) peak = g;
    if (g > peak) peak = g;
    lastHit = now;
    if (++hits >= 2) { state = COUNTDOWN; started = now; hits = 0; }
  }
  void tick(uint32_t now, bool pressed) {
    if (state == COUNTDOWN) {
      if (pressed) { state = MONITOR; hits = 0; peak = 0; }
      else if (uint32_t(now-started) >= CANCEL_MS) state = ALERT;
    } else if (state == LATCHED && pressed) { state = MONITOR; hits = 0; peak = 0; }
  }
  void finish() { if (state == ALERT) state = LATCHED; }
};
#endif
