#pragma once
#include <cstdint>

// Pure state decoding for the Venta LEDs. true means the line is LOW and the LED is active.
namespace venta {
constexpr uint32_t LED_STABILITY_MS = 2500;  // Since the last LED change; blinking patterns stay unknown

inline bool stable(uint32_t now_ms, uint32_t last_change_ms) {
  return static_cast<uint32_t>(now_ms - last_change_ms) >= LED_STABILITY_MS;
}

// Exactly one fan LED must be active. 0 means invalid or unknown.
inline int speed(bool fan1, bool fan2, bool fan3) {
  if (fan1 && !fan2 && !fan3) return 1;
  if (!fan1 && fan2 && !fan3) return 2;
  if (!fan1 && !fan2 && fan3) return 3;
  return 0;
}

struct Indicators {
  bool power_known, power_on;
  bool warning_known, warning_active, warning_stable;
  bool fan_known, fan_stable, fan1, fan2, fan3;
};

enum class DeviceStatus { UNKNOWN, OFF, ON, LOW_WATER };

inline bool warning_observable(const Indicators &a) {
  return a.power_known && a.power_on && a.warning_known && a.warning_stable;
}

inline int observed_speed(const Indicators &a) {
  if (!warning_observable(a) || a.warning_active || !a.fan_known || !a.fan_stable) return 0;
  return speed(a.fan1, a.fan2, a.fan3);
}

inline DeviceStatus device_status(const Indicators &a) {
  if (!a.power_known) return DeviceStatus::UNKNOWN;
  if (!a.power_on) {
    if (!a.warning_known || !a.warning_stable || !a.fan_known || !a.fan_stable ||
        a.warning_active || a.fan1 || a.fan2 || a.fan3) return DeviceStatus::UNKNOWN;
    return DeviceStatus::OFF;
  }
  if (!warning_observable(a)) return DeviceStatus::UNKNOWN;
  if (a.warning_active) return DeviceStatus::LOW_WATER;
  return observed_speed(a) ? DeviceStatus::ON : DeviceStatus::UNKNOWN;
}

inline int next_speed(int speed) { return speed >= 1 && speed <= 3 ? speed % 3 + 1 : 0; }

// Valid speed transitions require at most two button presses.
inline int steps(int from_speed, int to_speed) {
  if (from_speed < 1 || from_speed > 3 || to_speed < 1 || to_speed > 3) return -1;
  return (to_speed - from_speed + 3) % 3;
}
}  // namespace venta
