# Venta LW15 with ESPHome

The Venta LW15 has no smart-home interface. This ESPHome project connects it to Home Assistant through a Seeed XIAO ESP32-C6 that presses the original buttons and reads their status LEDs. The firmware and documentation were developed with AI assistance; check the wiring and behavior on your own unit.

Tested on one three-speed LW15 with the [perfboard wiring example](docs/layout.md). Other board revisions need their own voltage and pin checks. The long-term thermal margin of the Venta's internal 5 V supply is **not yet measured**.

![Perfboard wiring example, component and mirrored solder sides](docs/images/perfboard-wiring.webp)

## Build and install

1. Check that your board has KPOW, KFAN, LPOW, LOFF, LFAN1–3, GND and an always-on 5 V line. Read the [signal measurements](docs/signals.md). Do not assume the same voltages from the model name alone.
2. Build the [perfboard wiring example](docs/layout.md) or an equivalent circuit. Check every connection with power removed.
3. Copy `secrets.example.yaml` to `secrets.yaml` and replace all values. Generate the 32-byte API key with `python3 -c 'import base64,os; print(base64.b64encode(os.urandom(32)).decode())'`.
4. Flash over USB with the Venta harness disconnected. The ESPHome node name is `venta-lw15`.
5. Follow the [commissioning checks](docs/install.md) before connecting the adapter to the Venta or relying on Home Assistant commands.

```sh
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
.venv/bin/esphome config venta-lw15.yaml
.venv/bin/esphome run venta-lw15.yaml --device /dev/cu.usbmodemXXXX
# Later, over Wi-Fi:
.venv/bin/esphome run venta-lw15.yaml --device venta-lw15.local --no-logs
```

Replace the serial port or hostname with your device's address. The [firmware guide](docs/firmware.md) lists the Home Assistant entities and how commands are confirmed.

## Safety

This is an unofficial modification of an appliance used near water. Work only with the appliance unplugged. Do not modify the mains adapter, motor drive or native water protection. Check the original signal voltages, grounding and XIAO input levels on your unit. Never feed an ESP32 GPIO directly from 5 V or 24 V. Disconnect USB before using the internal 5 V feed; the supply diode alone does not isolate a connected USB host. See [power and wiring](docs/build.md).

The wiring diagram and board photo describe one working unit, not a safety certification. This project is independent of Venta, Seeed Studio, ESPHome and Home Assistant.

## Files

- [`venta-lw15.yaml`](venta-lw15.yaml), [`venta_state.h`](venta_state.h): firmware and state decoder.
- [`docs/build.md`](docs/build.md): BOM, circuits and power checks.
- [`docs/layout.md`](docs/layout.md): perfboard coordinates, connector order and solder-side wiring.
- [`docs/signals.md`](docs/signals.md): measured and inferred original-controller behavior.
- [`docs/install.md`](docs/install.md): first power-up and functional checklist.
- [`tests/venta_state_test.cpp`](tests/venta_state_test.cpp): state and fan-cycle tests. Run with `c++ -std=c++17 tests/venta_state_test.cpp -o /tmp/venta_test && /tmp/venta_test`.

Code, text and included images are available under the [MIT License](LICENSE).
