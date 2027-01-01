#### [Nederlands](README.nl.md) · **English** · [Deutsch](README.de.md)

# PD4CW LoRa Stick

A do-it-yourself node for **MeshCore**, **Meshtastic** and **MeshCom**. The board arrives with charger, battery protection, radio power supply and all other small parts already fitted. You add a XIAO processor, an Ebyte radio and an antenna connector.

![PD4CW LoRa Stick](images/banner.png)

The idea started with the [Ikoka Stick by ndoo](https://github.com/ndoo/ikoka-stick-meshtastic-device). Along the way the radio layout, power supply, charger and battery protection were all redesigned, and it became a project of its own.

> **Status: v1.0 is being produced.** The design passes all design rule checks, but ordering now is at your own risk. Boards will also be available from PD4CW once they pass all tests.

## One board, three networks

**[MeshCore](https://meshcore.io)**<br>
Text messages through fixed repeaters. Your own node does not repeat, so the channel stays quiet. Use it as a companion for your phone, a repeater or a room server.<br>
*nRF52840, ESP32-S3 and ESP32-C3*

**[Meshtastic](https://meshtastic.org)**<br>
The best known mesh. Messages, positions and sensor data, and every node can help to pass them on.<br>
*nRF52840 and ESP32-S3*

**[MeshCom](https://icssw.org/en/meshcom/)**<br>
For licensed radio amateurs. Messages, positions and weather data under your own callsign, with gateways linked through HAMNET or the internet. GPS and 1-Wire temperature are possible.<br>
*ESP32-S3 and nRF52840*

The network is only a matter of firmware. Flash another one and the same stick joins another mesh on its band. What works today is listed under [Firmware](firmware/README.md). MeshCore: [flasher](https://flasher.meshcore.io). MeshCom: [install from the browser](https://pd4cw.github.io/pd4cw-lora-stick/flash/).

## LoRa APRS

Two ways to get on the [APRS](https://aprs.fi) map, both for licensed radio amateurs:

- **Through MeshCom:** MeshCom uses the APRS protocol and its server passes your position on to aprs.fi. With a BME280 sensor and Wi-Fi the stick can report as a weather station too.
- **Direct LoRa APRS on 433.775 MHz:** the open source [iGate and digipeater](https://github.com/richonguzman/LoRa_APRS_iGate) and [tracker](https://github.com/richonguzman/LoRa_APRS_Tracker) by CA2RXU already support the E22-400M30S. They need a small pin file for this board, which is not included yet. Use an ESP32-S3; the tracker also needs a GPS on the DIO and CLK pins.

## More ideas

These projects support the same processor and radio chip. They are not tested on this board.

- **[TinyGS](https://tinygs.com):** receive LoRa satellites and share the data. The pins are set in a template, without building firmware. ESP32-S3 with a 433 MHz module.
- **Meshtastic with GPS:** XIAO nRF52840 with a GPS module on D6/D7 (the I2C pins). The display and I2C sensors can then not be used. Needs a small change to the pin file.
- **[RNode](https://github.com/markqvist/RNode_Firmware) for [Reticulum](https://reticulum.network):** an encrypted network that also runs over LoRa. ESP32-S3; the RNode firmware needs a board definition for these pins.

## What is already on the board

These parts come fitted. Only the XIAO, the radio and the SMA connector are left to solder.

**Power**

- **TP4056 charger:** about 1 A, charges a 5000 mAh cell in about 6 hours. A XIAO ESP32-S3 alone would need about 55 hours.
- **Charge LED:** red "CHG" is on while the battery charges.
- **Slow charging (2N7002):** join two pads with solder to charge at 0.3 A, for a small battery or a weak USB port.
- **USB and battery switch (AO3401A, SS34):** changes over by itself. The node keeps running during a power cut.
- **Boost converter (MT3608, 6 A inductor):** a steady 5 V for the 1 W and 2 W radios, down to a battery that is almost empty (about 2.5 to 2.8 V resting voltage for 1 W). For 2 W use 5V IN (5 V, 3 A) or the battery.
- **Test points:** PWR and 5V0 are marked next to the parts to measure on.
- **Seven 47 µF capacitors:** deliver the current peaks when the radio transmits.
- **5 V input (SS34):** for a separate supply, such as a PoE splitter or a solar panel with a 5 V regulator (not a bare panel). The 160 mW radio runs from the XIAO's 3.3 V.

**Protection**

- **Two XySemi XB5606AJ on board** (separate chip for the holder and for the JST/wire input): overcharge, over-discharge, over-current and short-circuit protection. After deep discharge, plug in USB once to wake it. They stop at 2.4 V, 4.3 V, 9 A or a short circuit.
- **Reverse polarity (AO3401A):** battery the wrong way round? Nothing happens.

**Radio and controls**

- **50 Ω antenna line:** clear of the radio module and surrounded by ground, up to the SMA connector.
- **Automatic receive switch (2N7002):** the radio switches to receive by itself when it stops transmitting. Firmware that only uses DIO2 works too; with MeshCore, Meshtastic and MeshCom nothing changes.
- **Slide switch and button:** a button for the nRF52840, or battery voltage measurement for the ESP32-S3 and C3.

![What is where on the board: top side](images/overview.png)

## Choose your parts

- **Processor:** Seeed XIAO ESP32-S3, ESP32-C3 or nRF52840
- **Radio:** Ebyte E22 M22S (160 mW), M30S (1 W), M33S (2 W) or E22P M30S (1 W), for 433, 868 or 915 MHz
- **Battery:** 21700 cell in a holder, or a battery on JST-PH (2.0 mm) or wires
- **Extras:** 0.96" OLED, two I2C connections and an expansion header

**E22 or E22P?** Both 1 W on the same pads. The E22P adds a SAW filter and receive amplifier: on a roof antenna near DAB transmitters it stayed quiet, the E22 got 11 dB extra noise. The E22 uses less power, costs less and covers a wider band. RF-quiet location: E22. Urban or extra high location: E22P.

Which XIAO and which radio for your network: see the [quick choice](docs/build.md#which-xiao-and-which-radio).

The board measures 36 × 116 mm and has four grounded M3 holes.

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): never use standard firmware on an ESP32-S3 or C3.** It transmits at 22 dBm from the very first start. The limit for this module is **9 dBm**. See [power settings](firmware/README.md#power-settings).

![Versions](images/versions.png)

## Battery life

Days on one 5000 mAh cell, estimated, display off. Quiet mesh: 1% transmit time. Busy mesh: 5%.

| | Quiet | Busy |
|---|---|---|
| **nRF + 160 mW** | **22** | **15** |
| nRF + 1 W | 4.5 | 2.3 |
| nRF + 2 W | 4 | 1.5 |
| S3 + 1 W | 2.5 | 1.6 |

## Build one yourself

1. [Order the board](production/README.md): files and settings
2. [Buy the parts and solder](docs/build.md): shopping list and steps
3. [Flash the firmware](firmware/README.md): what works on which processor, and the right power setting

More information:

- [Hardware](docs/hardware.md): modules, pinout, power and limits
- [Remote management](docs/remote.md): PoE, updates and reset with a Raspberry Pi
- [Schematic (PDF)](hardware/schematic.pdf) and [KiCad 10 files](hardware)

Questions or ideas? Open an [issue](https://github.com/PD4CW/pd4cw-lora-stick/issues).

![Bottom](images/bottom.png)

## License

© PD4CW, [CC BY-NC-SA 4.0](LICENSE).

- **Allowed:** having boards made for yourself, changing the design, and sharing it with credit to PD4CW under the same license.
- **Not allowed without permission:** selling boards or using the design commercially.

The firmware variants keep the license of their own project: [MeshCom](firmware/meshcom/LICENSE) (MIT) and Meshtastic (GPL-3.0). The JLCPCB design rules come from [kicad-druid](hardware/LICENSE-kicad-druid.txt) (MIT).
