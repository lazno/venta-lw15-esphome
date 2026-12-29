#include "../venta_state.h"
#include <cassert>
#include <cstdint>

int main() {
  // All nine current/target speed combinations in the 1 -> 2 -> 3 -> 1 cycle.
  const int expected[3][3] = {{0, 1, 2}, {2, 0, 1}, {1, 2, 0}};
  for (int actual = 1; actual <= 3; ++actual) {
    for (int requested = 1; requested <= 3; ++requested) {
      int n = venta::steps(actual, requested);
      assert(n == expected[actual - 1][requested - 1]);
      int speed = actual;
      for (int i = 0; i < n; ++i) speed = venta::next_speed(speed);
      assert(speed == requested);
    }
  }
  // State matrix, including low water and an unobservable water warning.
  venta::Indicators a{true, false, true, false, true, true, true, false, false, false};
  assert(venta::device_status(a) == venta::DeviceStatus::OFF);
  assert(!venta::warning_observable(a));
  assert(venta::observed_speed(a) == 0);
  a.power_on = true;
  for (int i = 1; i <= 3; ++i) {
    a.fan1 = i == 1;
    a.fan2 = i == 2;
    a.fan3 = i == 3;
    assert(venta::device_status(a) == venta::DeviceStatus::ON);
    assert(venta::warning_observable(a));
    assert(venta::observed_speed(a) == i);
  }
  a.warning_active = true;
  a.fan1 = a.fan2 = a.fan3 = false;
  assert(venta::device_status(a) == venta::DeviceStatus::LOW_WATER);
  assert(venta::observed_speed(a) == 0);
  a.warning_active = false;
  assert(venta::device_status(a) == venta::DeviceStatus::UNKNOWN); // All speed LEDs off without a water warning
  a.fan1 = a.fan2 = true;
  assert(venta::device_status(a) == venta::DeviceStatus::UNKNOWN); // Contradictory LEDs
  a.fan2 = false;
  a.fan_stable = false;
  assert(venta::device_status(a) == venta::DeviceStatus::UNKNOWN); // Transition or blinking
  a.fan_stable = true;
  a.warning_stable = false;
  assert(venta::device_status(a) == venta::DeviceStatus::UNKNOWN);
  assert(!venta::warning_observable(a));
  a.warning_stable = true;
  a.power_on = false;
  assert(venta::device_status(a) == venta::DeviceStatus::UNKNOWN); // Power off with an active fan LED
  a.fan1 = false;
  a.power_known = false;
  assert(venta::device_status(a) == venta::DeviceStatus::UNKNOWN);

  assert(venta::steps(0, 2) == -1);
  assert(venta::steps(2, 0) == -1);
  assert(venta::next_speed(0) == 0);

  // Do not infer speed from absent LEDs; multiple active LEDs are invalid.
  for (int mask = 0; mask < 8; ++mask) {
    int speed = venta::speed((mask & 1) != 0, (mask & 2) != 0, (mask & 4) != 0);
    if (mask == 1) assert(speed == 1);
    else if (mask == 2) assert(speed == 2);
    else if (mask == 4) assert(speed == 3);
    else assert(speed == 0);
  }
  assert(!venta::stable(2499, 0));
  assert(venta::stable(2500, 0));
  assert(!venta::stable(3010, 1000)); // Repeated changes keep the state unknown
  assert(venta::stable(3500, 1000));
  // Stability checks also work across millis() wraparound.
  assert(venta::stable(2500, UINT32_MAX - 100));
}
