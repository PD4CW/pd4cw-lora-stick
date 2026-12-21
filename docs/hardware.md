# Hardware

## Which XIAO and which radio?

### Quick choice

| Use | XIAO | Radio |
|---|---|---|
| Battery node, longest life | nRF52840 | E22-900M22S |
| MeshCore or Meshtastic, more range | nRF52840 or S3 | E22-900M30S |
| MeshCom or LoRa APRS | ESP32-S3 | E22-400M30S |
| Fixed repeater on a busy site | as above | E22P M30S |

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
- **E22P M30S, 1 W:** extra receive amplifier and protection against static discharge, narrower band. For a fixed repeater on a good location. On 868 and 915 MHz, join the "E22P 868/915" pads.

### Do not buy

- **E22-xxxT…** (for example E22-900T30S): a module with its own processor and a serial interface
- **E22-xxxMM22S:** a smaller module with a different pinout
- **E220-…:** a different LoRa chip (LLCC68)

## Radio modules

Power setting in dBm: for full output, and the maximum.

| Module | Full | Max |
|---|---|---|
| E22-400M22S | 22 | 22 |
| E22-900M22S | 22 | 22 |
| E22-400M30S | 18 | 22 |
| E22-900M30S | 20 | 22 |
| E22P-433M30S | 12 | 12 |
| E22P-868M30S | 10 | 22 |
| E22P-915M30S | 13 | 22 |
| E22-400M33S | 21 | 21 |
| **E22-900M33S** | **8** | **9** |

- **160 mW (M22S):** inner pads, USB 5 V 2 A, 0.12 A from the battery while transmitting
- **1 W (M30S):** outer pads, USB 5 V 2 A, 1.1 A from the battery
- **2 W (M33S):** outer pads, 5 V 3 A on 5V IN or the battery, 2.1 A from the battery

The settings come from the power charts in the Ebyte manuals: [E22](https://www.cdebyte.com/pdf-down.aspx?id=4216) and [E22P](https://www.cdebyte.com/pdf-down.aspx?id=4270). The 9 dBm limit is stated there. For the E22P-433 and E22-400M33S, the maximum is the highest value in the chart.

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): never use standard firmware on an ESP32-S3 or C3.** It transmits at 22 dBm from the very first start. The limit for this module is **9 dBm**. See [power settings](../firmware/README.md#power-settings).

### E22 or E22P?

Both give 1 W with the same footprint. The E22P has an extra receive amplifier and protection against static discharge, so it suits a repeater on a good location. The E22 uses less power while receiving (14 instead of 18 mA), costs less and covers a wider band. The E22P only covers 429-440, 863-873 or 902-928 MHz. For most sticks, the E22 is the better choice.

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
- **BAT:** battery voltage (3.0 to 4.2 V), for a battery meter
- **RST:** reset button on the case, connect briefly to GND
- **DIO and CLK**
  - ESP32-S3: two free pins (GPIO41 and GPIO40) for a GPS or switch, set up in your own firmware
  - nRF52840: programming port (SWDIO, SWCLK) to recover a broken bootloader
  - ESP32-C3: do not use, shared with the radio

RST, DIO and CLK only work after filling the four small holes under the XIAO with solder. This requires a flat XIAO.

## Power

- Use one battery at a time, at least 2000 mAh.
- Charging: about 1 A, plus the charger on the XIAO itself. Join the two pads marked "slow charge" with solder to get about 0.3 A: for a small battery or a weak supply.
- Red "CHG" LED: on while charging, off when full. It only uses power from USB.
- Test points: measure on the parts marked PWR (boost input) and 5V0 (radio supply).
- Every battery input has over-discharge, over-charge, over-current, short circuit and reverse polarity protection.
- JST: pin 1 is plus, as used by Adafruit and SparkFun. The polarity is also printed on the board.
- 5V IN: 5.5 V maximum; 5.25 V maximum while USB is also connected to a computer.
- E22-900M33S (2 W): power it from 5V IN or a charger. A computer USB port or a nearly empty battery cannot supply enough.
- Flashing on a computer with a battery that is charging: if the computer drops the USB connection, join "slow charge" or use a powered USB hub.
- The M3 holes are connected to ground. In a metal enclosure, Wi-Fi and Bluetooth need an antenna outside the case.
- Outdoor antenna: use a surge protector in the cable.

Follow the rules for power, duty cycle and frequency in your country.

## Schematic

[![Schematic](../images/schematic.png)](../hardware/schematic.pdf)

## Copper

![Copper](../images/copper.png)
