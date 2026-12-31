#### [Nederlands](nl/hardware.md) · **English** · [Deutsch](de/hardware.md)

# Hardware

## Radio modules

Power setting in dBm: for full output, and the maximum.

| Module | Full | Max |
|---|---|---|
| E22-400M22S | 22 | 22 |
| E22-900M22S | 22 | 22 |
| E22-400M30S | 18 | 18 |
| E22-900M30S | 18 | 18 |
| E22P-433M30S | 12 | 15 |
| E22P-868M30S | 10 | 18 |
| E22P-915M30S | 13 | 18 |
| E22-400M33S | 21 | 21 |
| **E22-900M33S** | **8** | **9** |

The 1 W modules (M30S, E22P) are capped at 18 dBm in our firmware: more gives hardly any extra power, only more current and heat. The app cannot set more.

- **160 mW (M22S):** inner pads, USB 5 V 2 A, 0.12 A from the battery while transmitting
- **1 W (M30S):** outer pads, USB 5 V 2 A, 1.1 A from the battery
- **2 W (M33S):** outer pads, 5 V 3 A on 5V IN or the battery, 2.1 A from the battery

The settings come from the power charts in the Ebyte manuals: [E22](https://www.cdebyte.com/pdf-down.aspx?id=4216) and [E22P](https://www.cdebyte.com/pdf-down.aspx?id=4270). The 9 dBm limit is stated there. For the E22-400M33S, the maximum is the highest value in the chart. The E22P-433 chart ends at 12 (1 W); we allow 15: measured about 1.7 dB more (about 1.15 W), where it saturates.

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): never use standard firmware on an ESP32-S3 or C3.** It transmits at 22 dBm from the very first start. The limit for this module is **9 dBm**. See [power settings](../firmware/README.md#power-settings).

### E22 or E22P?

Both give 1 W with the same footprint. The E22P has an extra receive amplifier and protection against static discharge (not tested yet). The E22 uses less power while receiving (14 instead of 18 mA), costs less and covers a wider band. The E22P only covers 429-440, 863-873 or 902-928 MHz. For most sticks, the E22 is the better choice.

The E22-900 modules cover both 868 and 915 MHz. The E22-170 modules (150-170 MHz) have the same footprint, but need their own firmware settings and, in most countries, a licence.

## Pinout

| XIAO pin | Function |
|---|---|
| D0 | user button, or battery voltage divided by 2 |
| D1 | DIO1 |
| D2 | NRST |
| D3 | BUSY |
| D4 | NSS |
| D5 | RXEN, through 1 kΩ |
| D6 / D7 | SDA / SCL |
| D8 / D9 / D10 | SCK / MISO / MOSI |

DIO2 of the radio switches TXEN. The slide switch selects the function of D0.

**Automatic receive switch:** a 2N7002 on DIO2 pulls RXEN low while the radio transmits, and 100 kΩ pulls it high otherwise. So the radio also receives when D5 is not driven, for example by firmware that only uses DIO2. When the firmware drives D5, as MeshCore, Meshtastic and MeshCom do, D5 always wins and nothing changes.

## Extra connections

**Two I2C connections (GND, 3V3, SCL, SDA)**<br>
Sensors such as a BME280 or INA219, a clock module or a second display. Several at once, each with its own address.

**EXT header**

- **5V:** 5 V from USB or 5V IN; not available on battery
- **3V3 and GND:** supply for a small module, such as a GPS
- **BAT:** battery voltage (about 2.4 to 4.2 V), for a battery meter
- **RST:** reset button on the case, connect briefly to GND
- **DIO and CLK**
  - ESP32-S3: two free pins (GPIO41 and GPIO40) for a GPS or switch, set up in your own firmware
  - nRF52840: programming port (SWDIO, SWCLK) to recover a broken bootloader
  - ESP32-C3: do not use, shared with the radio

**RST, DIO and CLK are not connected yet.** They only work after you fill the four small holes under the XIAO (RST, DIO, CLK and one extra GND) with solder. This requires a flat XIAO and is easiest to do during assembly, see [Assembly](build.md). Afterwards, measure with a multimeter that each EXT pin is connected to its XIAO pad and that nothing is shorted to GND.

## Power

- Use one battery at a time, at least 2000 mAh.
- Charging: about 1 A, plus the charger on the XIAO itself. Join the two pads marked "slow charge" with solder to get about 0.3 A: for a small battery or a weak supply.
- Red "CHG" LED: on while charging, off when full. It only uses power from USB.
- Test points: measure on the parts marked PWR (boost input) and 5V0 (radio supply).
- Every battery input has over-discharge, over-charge, over-current, short circuit and reverse polarity protection.
- JST: pin 1 is plus, as used by Adafruit and SparkFun. The polarity is also printed on the board.
- 5V IN: 5.5 V maximum; 5.25 V maximum while USB is also connected to a computer. Standard USB chargers give 5 V and are fine. A bare solar panel (often 6 to 8 V or more when the sun shines), a 9 V or 12 V adapter or a car battery can damage the board: use a panel with a 5 V regulator or a USB solar charger. The stick also works on 5V IN alone, without USB and without a battery.
- The 160 mW M22S runs from the 3.3 V of the XIAO, never from the 5 V boost. The 1 W and 2 W radios run from the boost.
- E22-900M33S (2 W): power it from 5V IN or a charger. A computer USB port or a nearly empty battery cannot supply enough.
- Flashing on a computer with a battery that is charging: if the computer drops the USB connection, join "slow charge" or use a powered USB hub.
- The M3 holes are connected to ground. In a metal enclosure, Wi-Fi and Bluetooth need an antenna outside the case.
- Outdoor antenna: use a surge protector in the cable.

Follow the rules for power, duty cycle and frequency in your country.

## Empty battery and solar

Calculated from datasheets and the stock firmware code, not measured yet.

- The protection disconnects the cell at about 2.4 V and switches it back on by itself as soon as a charger or solar panel (5 V, 2 A) is connected. You do not need to unplug anything.
- Stock MeshCore and MeshCom firmware do nothing special on a low battery. The **nRF52840** keeps running until the protection disconnects (brownout 1.6 V, battery cut at 2.4 V). With a 1 W radio, transmitting stops a little earlier (about 2.5 to 2.8 V resting cell voltage); the stick keeps receiving.
- The **ESP32 XIAOs (S3, C3)** can reset repeatedly while transmitting in the last few percent (brownout about 2.4 to 2.5 V), until the protection disconnects.
- A deeply discharged cell charges slowly at first (about 0.1 A below 2.9 V).
- Last few percent of a 5000 mAh cell: about 16 % left at 3.3 V, 9 % at 3.1 V (the M22S gets weaker), 6 to 4 % at 3.0 to 2.9 V (ESP32 resets while transmitting), 2 % at 2.8 V (the boost cannot give 1 W on an old or cold cell).

## Schematic

[![Schematic](../images/schematic.png)](../hardware/schematic.pdf)

## Copper

![Copper](../images/copper.png)
