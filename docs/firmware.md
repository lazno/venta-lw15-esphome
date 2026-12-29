# Firmware and Home Assistant

[`venta-lw15.yaml`](../venta-lw15.yaml) is the working ESPHome configuration from the original project, with [`venta_state.h`](../venta_state.h) for state decoding. Entity labels, log messages and source identifiers are translated to English in this public copy. It uses the XIAO ESP32-C6, ESP-IDF, Wi-Fi, encrypted API and OTA. The node name is `venta-lw15`.

The original controller is authoritative. Firmware reads debounced LED inputs and only sends a button pulse when the requested power or speed differs from the observed state. It does not restore an old target after restart or regulate humidity.

| Setting | Value |
|---|---|
| MOSFET KPOW / KFAN pulse | 200 ms HIGH, then LOW |
| Input debounce | 50 ms |
| Fan and water LED stability window | 2500 ms |
| Power confirmation timeout | 2 s |
| Speed-step confirmation timeout | 6 s |
| Maximum fan pulses per command | 2 |

A command lock prevents overlapping power and speed actions. A power command checks LPOW before pulsing and waits for the actual new state. A speed command requires power on, no warning and one stable, unique LFAN indicator. Each KFAN pulse must advance to the *expected* next stage before another is allowed. Missing or contradictory feedback stops the command; it does not blindly retry. Speed requests never turn on the unit. The original buttons still work without Wi-Fi.

## Home Assistant entities

| Entity name | Meaning |
|---|---|
| `Venta Power` | State-based on/off switch; reads LPOW, no optimistic or restored state |
| `Venta powered on` | Observed LPOW status |
| `Low water` | LOFF warning; unavailable while off or not reliably observable |
| `Current fan speed` | Observed speed 1–3; unknown if LEDs cannot establish a stage |
| `Select fan speed 1/2/3` | Three command buttons, not a single selection entity |
| `Device status` | Off, On, Low water or Unknown |
| `Failed commands since boot` | Rejected commands and failed feedback |
| `Uptime`, `Wi-Fi signal` | Diagnostics |

Home Assistant assigns entity IDs when it imports the node; look up the actual IDs there. This public copy has English entity labels. If you update a device running the older firmware, supply its current IP address with `--device` for the first OTA upload. The new name and English entity labels can affect Home Assistant's device and entity registry; check automations afterward. KPOW and KFAN are not exposed as raw GPIO switches. The binary water sensor intentionally invalidates its previous state when the LED cannot show the water status; a blank value must not be interpreted as "water OK".

## Flash and test

Set up the four values in `secrets.yaml` from [`secrets.example.yaml`](../secrets.example.yaml). The first flash is over USB with the harness unplugged. For later OTA uploads use the device address. See [README](../README.md#build-and-install) for commands and [installation](install.md) for the hardware checklist.

The state decoder has a local test:

```sh
c++ -std=c++17 tests/venta_state_test.cpp -o /tmp/venta_test
/tmp/venta_test
```
