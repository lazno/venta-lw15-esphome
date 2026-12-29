# Parts and wiring

The adapter leaves the original controls, motor and water protection in place. It presses KPOW and KFAN through MOSFETs and reads five LED lines through diodes. [A2 layout and solder paths](layout.md) give the exact positions.

| Part | Quantity | Use |
|---|---:|---|
| Seeed XIAO ESP32-C6 | 1 | ESPHome controller |
| 2N7000 | 2 | Button MOSFETs |
| 100 Ω | 2 | MOSFET gate series resistors |
| 10 kΩ | 7 | Two gate pulldowns, five independent input pullups |
| 1N4148 | 5 | Indicator inputs |
| 1N5819 | 1 | Series diode on 5V supply |
| 2-pin removable jumper | 1 | Positive supply link J1 |
| Individual-pad 15 × 15 perfboard, 2.54 mm | 1 | A2 adapter |
| Nine-wire insulated harness and connector | 1 | Connection to original board |

Use insulated wire and strain relief. Check the actual TO-92 transistor pinout before soldering.

## Connections

| Venta | XIAO | Circuit |
|---|---|---|
| KPOW | D0 / GPIO0 | 100 Ω to Q1 gate; 10 kΩ gate to GND; drain to KPOW; source to GND |
| KFAN | D1 / GPIO1 | Same circuit with Q2 and KFAN |
| LPOW | D2 / GPIO2 | 1N4148 cathode to LPOW, anode to GPIO; 10 kΩ GPIO to 3V3 |
| LOFF | D3 / GPIO21 | Same diode and pullup circuit |
| LFAN1 | D4 / GPIO22 | Same diode and pullup circuit |
| LFAN2 | D5 / GPIO23 | Same diode and pullup circuit |
| LFAN3 | D8 / GPIO19 | Same diode and pullup circuit |
| GND | GND | Common ground |
| Always-on 5V | 5V | J1, then 1N5819 anode toward Venta and banded cathode toward XIAO |

The five pullups go to **XIAO 3V3**, not 5V. A HIGH on D0 or D1 closes the respective MOSFET. External pulldowns keep both released during reset. With a low Venta LED signal, the input diode conducts and the GPIO reads LOW; with a high signal, the GPIO pullup holds HIGH. This circuit is **not** galvanically isolated and is not suitable for arbitrary 5V or 24V inputs. Measure both GPIO levels on your unit against the ESP32-C6 input limits before using it.

![Original main board used to identify the signals](images/venta-mainboard.webp)

## Supply and USB

The working unit uses the original always-on 5V rail through J1 and D6. The regulator's spare current, Wi-Fi peak-voltage margin and **long-term thermal margin are not established**. Measure these under standby, fan operation and Wi-Fi/OTA load before leaving a new build running unattended. A multimeter may miss short supply dips. If the rail is inadequate, use an appropriately rated, independently verified low-voltage supply.

Flash over USB with the **entire Venta harness unplugged**. In the installed, Venta-powered configuration close J1 and disconnect USB. For intentional USB-powered testing with the harness connected, first establish that the original adapter is isolated from mains; open J1 and power the Venta with its own supply. J1 only separates the positive rails, not ground. If isolation is uncertain, unplug the harness before USB. The diode blocks USB current toward the Venta 5V rail but does not prevent Venta power reaching a connected USB host.

Keep the board and wires out of the water path, clear of the fan and insulated from exposed conductors. Do not modify the mains adapter or original water protection.
