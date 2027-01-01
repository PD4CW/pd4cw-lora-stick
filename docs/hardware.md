#### [Nederlands](nl/hardware.md) · **English** · [Deutsch](de/hardware.md)

# Hardware

## Radio modules

- **160 mW (M22S):** inner pads, runs from the XIAO's 3.3 V, 0.12 A from the battery while transmitting
- **1 W (M30S, E22P M30S):** outer pads, 5 V boost, USB 5 V 2 A, 1.1 A from the battery
- **2 W (M33S):** outer pads, 5 V 3 A on 5V IN or the battery, 2.1 A from the battery

Power settings per module: see [Firmware](../firmware/README.md#power-settings).

**E22 or E22P?** Same footprint, both 1 W. The E22P adds a SAW filter and receive amplifier: on a roof antenna near DAB transmitters it stayed quiet, the E22 got 11 dB extra noise. The E22 uses less power (14 vs 18 mA), costs less and covers a wider band. RF-quiet location: E22. Urban or extra high location: E22P.

E22-900 covers 868 and 915 MHz. E22-170 (150-170 MHz) fits too, but needs its own firmware settings and usually a licence.

## Pinout

| XIAO pin | Function |
|---|---|
| D0 | user button, or battery voltage / 2 (slide switch) |
| D1 | DIO1 |
| D2 | NRST |
| D3 | BUSY |
| D4 | NSS |
| D5 | RXEN, through 1 kΩ |
| D6 / D7 | SDA / SCL |
| D8 / D9 / D10 | SCK / MISO / MOSI |

DIO2 switches TXEN. A 2N7002 on DIO2 pulls RXEN low while transmitting and 100 kΩ pulls it high otherwise, so the radio also receives when the firmware does not drive D5.

## Extra connections

- **Two I2C connections (GND, 3V3, SCL, SDA):** sensors (BME280, INA219), clock or second display; on the nRF52840 GPS version a GPS instead
- The display connector is a third I2C connection on the same bus
- **EXT header:** 5V (USB or 5V IN only), 3V3, GND, BAT (2.4-4.2 V), RST (to GND = reset), DIO and CLK
  - DIO/CLK on the S3: GPIO41/40. Our MeshCom: either a 1-Wire sensor on DIO (4.7 kΩ from DIO to 3V3) or a GPS (GPS TX to DIO, GPS RX to CLK), see [Firmware](../firmware/README.md#meshcom). On the nRF52840: SWDIO/SWCLK; on the C3: do not use
  - RST, DIO and CLK only work after filling the four holes under a flat XIAO with solder, see [Assembly](build.md#assembly)

## Power

- One battery at a time, at least 2000 mAh. Charging about 1 A, or about 0.3 A with the "slow charge" pads joined.
- Protection on every battery input; it disconnects at about 2.4 V and reconnects by itself on USB or solar.
- JST: pin 1 is plus (Adafruit/SparkFun), also printed on the board.
- **5V IN:** max 5.5 V (5.25 V with USB on a computer). USB chargers are fine; a bare solar panel, 9 V or 12 V adapter or car battery can damage the board. Works without USB and battery.
- E22-900M33S: power from 5V IN or a charger, not from a computer port.
- Computer drops USB while flashing with a charging battery? Join "slow charge" or use a powered hub.
- Test points PWR (boost input) and 5V0 (radio supply) are marked next to the parts.
- M3 holes are grounded: in a metal case, Wi-Fi and Bluetooth need an outside antenna. Outdoor antenna: use a surge protector.

Follow the rules for power, duty cycle and frequency in your country.

**Low battery (calculated, not measured):** the nRF52840 runs until the protection cuts off; with 1 W, transmitting stops at about 2.5-2.8 V and the stick keeps receiving. ESP32 XIAOs can reset while transmitting in the last few percent.

## Schematic

[![Schematic](../images/schematic.png)](../hardware/schematic.pdf)

## Copper

![Copper](../images/copper.png)
