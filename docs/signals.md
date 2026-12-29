# Original LW15 signals

These findings come from one three-speed LW15. Check labels, voltages and behavior on your board before attaching the XIAO. The [board photograph](images/venta-mainboard.webp) is a reference, not a connector pinout. The [adapter connector order](layout.md#harness-and-xiao) is different from the original board's order.

| Signal | Observation |
|---|---|
| KPOW | Original power button pulls this line LOW; a short LOW simulates a press. It toggles power. |
| KFAN | Original fan button pulls this line LOW; presses cycle 1 → 2 → 3 → 1. |
| LPOW | About 5V inactive, about 0V when power indicator is active. |
| LOFF | About 5V inactive, about 0V during the water warning. |
| LFAN1, LFAN2 | Active LOW in recorded speed changes. Absolute voltages were not separately recorded in the early tests. |
| LFAN3 | Expected active-LOW third speed indicator. Not individually measured in the early captures; the completed retrofit was reported working. |
| 5V | Present while the Venta is on and in standby. Available current and long-term thermal margin are not established. |

H and L below are **electrical** HIGH and LOW at the original LED lines. The diode interface keeps the logic but changes the voltage at the ESP32 input.

| State | LPOW | LOFF | LFAN1 | LFAN2 | LFAN3 |
|---|---|---|---|---|---|
| Off | H | H | H | H | H |
| On, speed 1 | L | H | L | H | H |
| On, speed 2 | L | H | H | L | H |
| On, speed 3 | L | H | H | H | L |
| On, low water | L | L | H | H | H |

This matrix includes the inferred LFAN3 pattern; it is not a record of simultaneous voltage measurements of every row. During low water, LPOW stays active while the fan indicators go dark. When off, LOFF goes dark regardless of tank level, so **water status is unknown while off**. The signals do not measure actual motor speed or prove that the motor is running.

![Original water-level contact, not modified by the adapter](images/water-contact.webp)

The original contact and controller retain all water protection. An occasional blinking LPOW observed during investigation was not reproducible as a specific fault; do not infer a motor fault from it. Do not disconnect or block the motor for routine tests.
