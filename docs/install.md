# Installation checks

Use this checklist on your own LW15. The circuit was built and reported working on one unit; these checks are not a record that every case below was measured on the reference unit.

1. Unplug the original power adapter. Identify the original KPOW, KFAN, LPOW, LOFF, LFAN1–3, GND and always-on 5V signals by label and measurement. Do not copy the [adapter connector order](layout.md#harness-and-xiao) to the original board. Check that the [signal behavior](signals.md) matches your revision.
2. Build the [perfboard wiring example](layout.md) or an equivalent circuit. With all power disconnected, test the 23 solder-side routes, distinct-net isolation, MOSFET terminals, diode directions, 3V3 pullups and 5V/GND for shorts. Keep J1 open until supply testing.
3. Flash the XIAO over USB with the harness **unplugged**. Check API and Wi-Fi reachability. Verify both MOSFET outputs idle LOW on boot.
4. Check the original Venta LED levels with a meter. Connect the harness only after verifying orientation, ground, supply, diode-interface GPIO voltage margins and an isolated low-voltage power source. For a USB-powered connected test, keep J1 open and power the Venta separately with its original adapter; if its isolation from mains is uncertain, disconnect USB and use a verified single-supply setup instead.
5. Operate the original buttons. Confirm that Home Assistant follows power and all three fan stages. Check the normal water warning without defeating the native sensor. On the tested unit, touching the accessible tank contact with a finger produced a water-level response; verify a safe low voltage first and keep clear of exposed electronics. Confirm that water status becomes unavailable when off and that switching off during a warning still works.
6. Test remote power, speed choices, Wi-Fi reconnect and restart. Missing or contradictory LED feedback must stop a command, without repeated blind pulses. A restart must not press either button.
7. For the final installed supply, disconnect USB and close J1. Measure voltage before and after the 1N5819 at standby, all fan speeds and Wi-Fi/OTA activity. Check for brownouts and assess the original regulator's current and thermal margin. Mount and insulate the adapter away from water, moving parts and hot components. Provide strain relief.

## Speed choices

Expected maximum confirmed KFAN presses for each request:

| Current / target | 1 | 2 | 3 |
|---|---:|---:|---:|
| 1 | 0 | 1 | 2 |
| 2 | 2 | 0 | 1 |
| 3 | 1 | 2 | 0 |

Confirm the indicated stage *after each* press, including the intermediate stage on a two-press command. Test all nine combinations. Also verify manual speed changes, off while water warning is active, refill behavior, power cycle, unknown or multiple active LED signals and a missing feedback signal. Do not disconnect or obstruct the running motor as a fault simulation. The original controller decides what happens after refill; this adapter observes it.

Do not leave a new build running unattended until the 5V supply and mounting have been checked. The working reference unit does not establish a safe regulator rating for every board revision.
