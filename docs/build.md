#### [Nederlands](nl/build.md) · **English** · [Deutsch](de/build.md)

# Build guide

## Which XIAO and which radio?

### Quick choice

| Use | XIAO | Radio |
|---|---|---|
| Battery node, longest life | nRF52840 | E22-900M22S |
| MeshCore or Meshtastic, more range | nRF52840 or S3 | E22-900M30S |
| MeshCom or LoRa APRS | ESP32-S3 | E22-400M30S |

### XIAO

- **nRF52840:** uses the least power: about 2 weeks on one 5000 mAh cell with an M22S. MeshCore ready to flash. Meshtastic works; the display needs a build. No MeshCom.
- **ESP32-S3:** Wi-Fi, and the only one with firmware for all three networks. MeshCore ready to flash; Meshtastic and MeshCom variants in this repository. Choose this one for MeshCom.
- **ESP32-C3:** the cheapest. MeshCore only, without display.
- **ESP32-C6:** fits, but there is no firmware for it.

Other combinations may work with your own firmware, but are not supported here. See [firmware](../firmware/README.md).

### Radio: frequency

- **433 MHz (E22-400, E22P-433):** MeshCom and LoRa APRS (433.775 MHz). Amateur radio licence needed.
- **868 MHz (E22-900, E22P-868):** MeshCore and Meshtastic in Europe.
- **915 MHz (E22-900, E22P-915):** MeshCore and Meshtastic in the Americas and Australia.

### Radio: power

- **M22S, 160 mW:** lowest power use; inner pads, powered from the XIAO.
- **M30S, 1 W:** the standard choice.
- **M33S, 2 W:** most range; use 5V IN. For the E22-900M33S: never above 9 dBm setting (see below).
- **E22P M30S, 1 W:** extra receive amplifier and protection against static discharge, narrower band. Not tested yet. On 868 and 915 MHz, join the "E22P 868/915" pads.

### Do not buy

- **E22-xxxT…** (for example E22-900T30S): a module with its own processor and a serial interface
- **E22-xxxMM22S:** a smaller module with a different pinout
- **E220-…:** a different LoRa chip (LLCC68)

## Parts

The board comes with all small parts fitted: [order it yourself](../production/README.md), or get one from PD4CW. Add these parts yourself. Prices are per piece, including 21% VAT, without shipping (December 2026).

- **Processor:** XIAO ESP32-S3 (€8.05), ESP32-C3 (€5.87) or nRF52840 (€11.59)
- **Radio:** one Ebyte module, see [which radio](#which-xiao-and-which-radio). EBYTE Official Store on AliExpress, December 2026:
  - E22-400M22S €5.49, E22-900M22S €6.09 (160 mW)
  - E22-400M30S €6.49, E22-900M30S €8.59 (1 W)
  - E22-400M33S €14.19, E22-900M33S €14.19 (2 W)
  - E22P-433M30S €11.99, E22P-868M30S €11.99 (1 W)
- **SMA connector:** Samtec SMA-J-P-H-ST-EM1 (€2.84)

Optional:

- **Battery holder:** Eagle 12BHC217S-GR (€3.99)
- **Cell:** BAK N21700CG-50E, 5000 mAh, from NKON (€2.49)
- **Display:** 0.96" I2C OLED, pin order GND-VCC-SCL-SDA (approx. €3)
- **Headers:** 2.54 mm, 2 × 1x4 and 1 × 1x7 (€0.83)
- **Battery connector:** JST B2B-PH-K-S (€0.13)

Without the board, a basic stick (S3, E22-900M30S, SMA) costs approx. €19. With battery, holder, display and connectors it is approx. €30.

### 21700 holders that fit

- **Eagle 12BHC217S-GR** (€3.99): drop-in
- **Keystone 1122** (€8.23): drop-in

## Assembly

Use good flux and good solder.

1. **XIAO, flat**
   (- OPTIONAL: **Want RST, DIO or CLK on the EXT header (for example for a GPS)?** Fill the four small holes under the XIAO (RST, DIO, CLK and one extra GND) with solder in the same way. They have no pad on top of the board, so without solder there is no connection. Then check with a multimeter that each EXT pin is connected to its XIAO pad and that nothing is shorted to GND.)
   - Tin the battery pads under the XIAO thin and flat, using flux.
   - Place the XIAO on the board, align it and solder one edge pad on the top side.
   - Check the position, also the battery pads through the holes at the bottom.
   - Turn the board over, put flux in the **BAT+** and **BAT−** holes and fill them with solder. Hold the tip against the pad and the wall of the hole until the solder flows well. Finish it flat.
   - Check that BAT+ and BAT− are not shorted to each other or to GND, then solder the other edge pads.
   - **Want RST, DIO or CLK on the EXT header (for example for a GPS)?** Fill the four small holes under the XIAO (RST, DIO, CLK and one extra GND) with solder in the same way. They have no pad on top of the board, so without solder there is no connection. Then check with a multimeter that each EXT pin is connected to its XIAO pad and that nothing is shorted to GND.

   **XIAO, on pins:** for battery use, add two wires from BAT and GND on the EXT header to the battery pads of the XIAO.
3. **Radio:** the M22S goes on the inner pads, all other modules on the outer pads. Put Kapton tape over the inner pads before fitting a large module. Never fit two modules.
   Check the [power settings](../firmware/README.md#power-settings) first, especially with an **E22-900M33S**.
4. **Only for an E22P-868 or E22P-915:** join the two pads marked "E22P 868/915" with solder, before fitting the OLED. Leave them open for all other modules.
5. **SMA:** use an iron of 60 W or more and solder top and bottom.
6. **OLED, headers and JST:** cut the pins of the OLED flush at the bottom, so the battery holder fits over them.
7. **Battery holder:** fit it last.
8. **Check** for shorts between 5V and GND, and between BAT and GND.
9. **Slide switch:** left for nRF52840, right for ESP32-S3 and C3.
10. **Connect the antenna before the power.** If the board does not start on a new battery, plug in USB once.

## Checking the XIAO battery pads

1. Without power: measure between BAT and GND on the EXT header. There must be no short.
2. Fit the antenna, connect the battery and plug in USB once. Then disconnect USB and 5V IN.
3. Measure between 3V3 and GND on the EXT header. If this is about 3.3 V and the XIAO runs, BAT+ is good: on battery this is its only supply.
4. No 3.3 V, but battery voltage on BAT? Add flux to BAT+ and reheat the hole.
5. BAT− cannot be measured this way, because it is also connected through the GND edge pad. Check it with a magnifier: the solder must flow smoothly onto the XIAO pad and the wall of the hole.
