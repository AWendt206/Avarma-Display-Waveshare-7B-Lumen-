#pragma once
#include <cmath>
#include <cstdint>

// Reine Darstellungslogik, ohne Netzwerk, GPIO, HA-Schreibzugriff oder LVGL.
// source_fresh wird vom Adapter aus realem HA-/Gateway-Status und Datenalter geliefert.
namespace lumen {
enum class Phase { UNKNOWN, FAULT, DEFROST, RUNNING, IDLE, OFF };
struct Inputs {
  bool source_fresh = false;
  bool flags_complete = false;
  bool fault = false;
  bool alarm = false;
  bool defrost = false;
  bool compressor = false;
  bool operation_on = false;
};
inline Phase resolve(const Inputs &x) {
  if (!x.source_fresh || !x.flags_complete) return Phase::UNKNOWN;
  if (x.fault || x.alarm) return Phase::FAULT;
  if (x.defrost) return Phase::DEFROST;
  if (!x.operation_on) return x.compressor ? Phase::UNKNOWN : Phase::OFF;
  return x.compressor ? Phase::RUNNING : Phase::IDLE;
}
inline bool source_fresh(bool ha_connected, bool gateway_known,
                         bool gateway_online, float age_seconds,
                         float maximum_age_seconds = 300.0f) {
  return ha_connected && gateway_known && gateway_online &&
         std::isfinite(age_seconds) && age_seconds >= 0.0f &&
         age_seconds <= maximum_age_seconds;
}
inline uint32_t phase_color(Phase p) {
  switch (p) {
    case Phase::RUNNING: return 0xB48BE5;
    case Phase::DEFROST: return 0x6CCFF6;
    case Phase::FAULT: return 0xF2B766;
    case Phase::IDLE: return 0x655A74;
    case Phase::OFF: return 0x4D4657;
    default: return 0x797581;
  }
}
inline bool ring_moving(Phase p, bool visible, bool dimmed, bool reduced_motion) {
  return visible && !dimmed && !reduced_motion &&
         (p == Phase::RUNNING || p == Phase::DEFROST);
}
inline bool can_submit(Phase p) { return p != Phase::UNKNOWN && p != Phase::FAULT; }
inline bool valid_setpoint(float value) {
  return std::isfinite(value) && value >= 25.0f && value <= 45.0f &&
         std::floor(value) == value;
}
inline uint32_t mix_color(uint32_t a, uint32_t b, float t) {
  t = std::fmax(0.0f, std::fmin(1.0f, t));
  uint32_t out = 0;
  for (int shift = 16; shift >= 0; shift -= 8) {
    const float av = float((a >> shift) & 255), bv = float((b >> shift) & 255);
    out |= uint32_t(av + (bv - av) * t + 0.5f) << shift;
  }
  return out;
}
inline uint32_t sensor_color(float temperature, bool valid, bool fresh) {
  if (!valid || !fresh || !std::isfinite(temperature)) return 0x655F6D;
  // Reine, dokumentierte Anzeigeskala; keine Bewertung oder Herstellergrenzwerte.
  if (temperature <= 35.0f)
    return mix_color(0x71BFE4, 0xB48BE5, (temperature - 20.0f) / 15.0f);
  return mix_color(0xB48BE5, 0xF0BE7F, (temperature - 35.0f) / 15.0f);
}
}  // namespace lumen
