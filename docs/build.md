#### [Nederlands](nl/build.md) · **English** · [Deutsch](de/build.md)

# Build guide

## Which XIAO and which radio?

| Use | XIAO | Radio |
|---|---|---|
| Battery node, longest life | nRF52840 | E22-900M22S |
| MeshCore or Meshtastic, more range | nRF52840 or S3 | E22-900M30S |
| MeshCom or LoRa APRS | ESP32-S3 or nRF52840 | E22-400M30S |
| Mast or roof, many strong transmitters nearby | any | E22P-433M30S |

- **nRF52840:** lowest power. MeshCore, MeshCom; Meshtastic radio works (display needs a build).
- **ESP32-S3:** Wi-Fi, firmware for all three networks.
- **ESP32-C3:** cheapest, MeshCore only, no display. (C6 fits, but has no firmware.)

**Frequency:** 433 MHz (E22-400, E22P-433) for MeshCom and LoRa APRS, licence needed · 868 MHz (E22-900, E22P-868) MeshCore/Meshtastic in Europe · 915 MHz (E22-900, E22P-915) Americas and Australia.

**Power:** M22S 160 mW (lowest use, inner pads) · M30S 1 W (standard) · M33S 2 W (use 5V IN; E22-900M33S never above 9 dBm) · E22P M30S 1 W (SAW filter, best for mast or roof; on 868/915 join the "E22P 868/915" pads).

**Do not buy:** E22-xxxT… (own processor, serial), E22-xxxMM22S (other pinout), E220 (other chip).

## Parts

The board comes with all small parts fitted: [order it](../production/README.md) or get one from PD4CW. Prices per piece incl. 21 % VAT, without shipping (December 2026).

- **XIAO:** ESP32-S3 €8.05, ESP32-C3 €5.87, nRF52840 €11.59
- **Ebyte radio** (EBYTE Official Store, AliExpress): E22-400M22S €5.49, E22-900M22S €6.09, E22-400M30S €6.49, E22-900M30S €8.59, E22-400M33S / E22-900M33S €14.19, E22P-433M30S / E22P-868M30S €11.99
- **SMA:** Samtec SMA-J-P-H-ST-EM1 €2.84
- **Optional:** holder Eagle 12BHC217S-GR €3.99 (or Keystone 1122 €8.23), cell BAK N21700CG-50E €2.49 (NKON), 0.96" I2C OLED GND-VCC-SCL-SDA approx. €3, headers 2.54 mm 2× 1x4 + 1× 1x7 €0.83, JST B2B-PH-K-S €0.13

Basic stick (S3, E22-900M30S, SMA) without board approx. €19; with battery, holder, display and connectors approx. €30.

## Assembly

Use good flux and good solder.

1. **XIAO, flat**
   - Optional, for RST, DIO or CLK on the EXT header (for example a GPS): also fill the four small holes under the XIAO (RST, DIO, CLK, GND) with solder, from the bottom. A cut-off resistor lead helps the solder flow.
   - Tin the battery pads under the XIAO thin and flat.
   - Place and align the XIAO, solder one edge pad.
   - From the bottom: flux in the **BAT+** and **BAT−** holes, fill with solder until it flows onto pad and wall.
   - Check BAT+ and BAT− for shorts (to each other and GND), then solder the other edge pads.

   **XIAO on pins:** add two wires from BAT and GND (EXT header) to the battery pads of the XIAO.
2. **Radio:** M22S on the inner pads, all others on the outer pads. Kapton tape over the inner pads under a large module (always under an E22P: it has pads on its bottom). Never two modules. Check the [power settings](../firmware/README.md#power-settings) first.
3. **E22P-868 or -915 only:** join the "E22P 868/915" pads before fitting the OLED.
4. **SMA:** iron of 60 W or more, solder top and bottom.
5. **OLED, headers, JST:** cut the OLED pins flush at the bottom (the holder fits over them).
6. **Battery holder** last.
7. **Check** for shorts between 5V and GND, and BAT and GND.
8. **Slide switch:** left for nRF52840, right for ESP32-S3 and C3.
9. **Antenna before power.** Does it not start on a new battery? Plug in USB once.

## Checking the battery pads

1. Without power: no short between BAT and GND (EXT header).
2. Antenna on, battery in, USB in once, then USB and 5V IN out.
3. 3V3 on the EXT header about 3.3 V and the XIAO runs: BAT+ is good.
4. No 3.3 V but battery voltage on BAT: flux and reheat BAT+.
5. BAT− cannot be measured (also connected through GND): check it with a magnifier.
