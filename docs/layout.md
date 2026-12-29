# Perfboard wiring example

This is one working layout, not a required board design. It uses a Seeed XIAO ESP32-C6 on **individual-pad** 15 × 15 perfboard at 2.54 mm pitch, not stripboard.

The left drawing shows the component side from above. Its thin colored lines indicate connections **underneath**, not extra top-side wires. The right drawing shows the solder side, already mirrored for the view after turning the board over. A coordinate names the same physical hole on both sides. The solder paths are listed below the drawing. Check every path and component orientation with a meter before applying power. The drawing is not a safety certification.

![Component side and mirrored solder side of the perfboard](images/perfboard-wiring.webp)

## Harness and XIAO

The adapter's nine-pin connector runs from C15 to K15, viewed from the component side with the USB socket on the left. **This is not the pin order of the original Venta connector.** Trace and label each wire on your own unit.

| Pad | C15 | D15 | E15 | F15 | G15 | H15 | I15 | J15 | K15 |
|---|---|---|---|---|---|---|---|---|---|
| Signal | 5V | KPOW | GND | KFAN | LPOW | LOFF | LFAN1 | LFAN2 | LFAN3 |

| Pad | E1 | F1 | G1 | H1 | I1 | J1 | K1 | E7 | F7 | G7 | H7 | I7 | J7 | K7 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| XIAO | 5V | GND | 3V3 | D10 | D9 | D8 | D7 | D0 | D1 | D2 | D3 | D4 | D5 | D6 |

The XIAO's D6, D7, D9 and D10 are unused. Hole J1 and the supply link J1 have the same label but are different things. Likewise, XIAO D6 is not diode D6.

## Component positions

A = anode, K = banded cathode. S/G/D on the MOSFETs are source, gate and drain. Confirm the pinout of your actual 2N7000; do not infer it from the package shape.

| Part | Value | Connection at pads |
|---|---|---|
| Q1 | 2N7000 | S D12, G D13, D D14 |
| Q2 | 2N7000 | S D11, G E11, D F11 |
| R1 | 100 Ω | B8–E8 |
| R2 | 100 Ω | F8–F9 |
| R3 | 10 kΩ | C10–C11 |
| R4 | 10 kΩ | D9–E9 |
| R5 | 10 kΩ | M4–N4 |
| R6 | 10 kΩ | M5–N5 |
| R7 | 10 kΩ | M6–M7 |
| R8 | 10 kΩ | J8–M8 |
| R9 | 10 kΩ | N7–N10 |
| D1 | 1N4148, LPOW | A G9, K G12 |
| D2 | 1N4148, LOFF | A H11, K H14 |
| D3 | 1N4148, LFAN1 | A I8, K I11 |
| D4 | 1N4148, LFAN2 | A J11, K J14 |
| D5 | 1N4148, LFAN3 | A N13, K K13 |
| D6 | 1N5819, supply | A A13, K A9 |
| J1 | Removable 5V link | A14–A15; keep open for isolated USB tests |

R2–R7 stand upright. Insulate exposed bent leads. Keep the XIAO underside and antenna clear of conductors and metal parts.

## Solder-side links

Each route is continuous through its intermediate pads. Join branches that share a coordinate. Separate routes do not connect merely because they share a color in the drawing. **Never bridge across a resistor or diode.** Add J1 separately when appropriate.

| Net | Route |
|---|---|
| Venta 5V | C15 → A15 |
| 5V before D6 | A14 → A13 |
| XIAO 5V | A9 → A1 → E1 |
| GND main | F1 → F6 → D6 → D12 → E12 → E15 |
| GND branch | D10 → C10 |
| 3V3 main | G1 → G3 → N3 → N7 |
| 3V3 branch | N7 → M7 → M8 |
| D0 to R1 | E7 → E8 |
| Q1 gate | B8 → B11 → C11 → C13 → D13 |
| KPOW | D14 → D15 |
| D1 to R2 | F7 → F8 |
| Q2 gate | F9 → E9 → E11 |
| KFAN | F11 → F15 |
| LPOW input | M4 → G4 → G9 |
| LPOW harness | G12 → G15 |
| LOFF input | M5 → H5 → H11 |
| LOFF harness | H14 → H15 |
| LFAN1 input | M6 → I6 → I8 |
| LFAN1 harness | I11 → I15 |
| LFAN2 input | J7 → J11 |
| LFAN2 harness | J14 → J15 |
| LFAN3 input | J1 → J2 → O2 → O10 → N10 → N13 |
| LFAN3 harness | K13 → K15 |

Check continuity, diode direction and isolation before connecting power. The link J1 only disconnects positive Venta 5V; it does not isolate ground or make simultaneous USB and Venta power safe.
