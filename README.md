#### [Nederlands](README.nl.md) · **English** · [Deutsch](README.de.md)

# PD4CW LoRa Stick

A do-it-yourself node for **MeshCore**, **Meshtastic** and **MeshCom**. The board arrives with charger, battery protection and radio supply fitted. You add a XIAO, an Ebyte radio and an SMA connector.

![PD4CW LoRa Stick](images/banner.png)

Inspired by the [Ikoka Stick by ndoo](https://github.com/ndoo/ikoka-stick-meshtastic-device), redesigned into a project of its own.

> **Status: v1.0 is being produced.** Ordering now is at your own risk. Boards will also be available from PD4CW once they pass all tests.

## Networks

- **[MeshCore](https://meshcore.io):** messages through fixed repeaters. nRF52840, ESP32-S3, ESP32-C3.
- **[Meshtastic](https://meshtastic.org):** the best known mesh; every node can relay. nRF52840, ESP32-S3.
- **[MeshCom](https://icssw.org/en/meshcom/):** for licensed radio amateurs, with gateways and APRS. ESP32-S3 and nRF52840: [install from the browser](https://pd4cw.github.io/pd4cw-lora-stick/flash/).

The network is just firmware: flash another one and the stick joins another mesh. Details: [Firmware](firmware/README.md).

**Also possible (not tested on this board):** direct LoRa APRS ([CA2RXU](https://github.com/richonguzman/LoRa_APRS_iGate), needs a pin file), [TinyGS](https://tinygs.com) and [RNode/Reticulum](https://github.com/markqvist/RNode_Firmware).

## On the board

- **Charger** TP4056, about 1 A (a 5000 mAh cell in about 6 hours); "slow charge" pads for about 0.3 A; red CHG LED
- **USB and battery** switch over by themselves; keeps running during a power cut
- **5 V boost** for the 1 W and 2 W radios, down to an almost empty cell
- **5V IN** for a PoE splitter or a regulated solar supply
- **Battery protection** on holder and JST: over-charge, over-discharge, over-current, short circuit, reverse polarity
- **50 Ω antenna line** to a centred SMA connector
- **Automatic receive switch**, slide switch for button or battery reading, I2C and expansion header

![What is where on the board: top side](images/overview.png)

## Choose your parts

- **Processor:** Seeed XIAO ESP32-S3, ESP32-C3 or nRF52840
- **Radio:** Ebyte E22 M22S (160 mW), M30S (1 W), M33S (2 W) or E22P M30S (1 W); 433, 868 or 915 MHz
- **Battery:** 21700 cell in a holder, or JST-PH (2.0 mm) or wires
- **Extras:** 0.96" OLED, two I2C connections, expansion header

Board 36 × 116 mm, four grounded M3 holes. Which XIAO and radio: [quick choice](docs/build.md#which-xiao-and-which-radio).

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): never use standard firmware on an ESP32-S3 or C3.** It starts at 22 dBm; the limit is **9 dBm**. See [power settings](firmware/README.md#power-settings).

![Versions](images/versions.png)

## Battery life

Days on one 5000 mAh cell, estimated, display off (quiet mesh 1 % transmit time, busy 5 %).

| | Quiet | Busy |
|---|---|---|
| **nRF + 160 mW** | **14** | **10** |
| nRF + 1 W | 4.5 | 2.3 |
| nRF + 2 W | 4 | 1.5 |
| S3 + 1 W | 2.5 | 1.6 |

## Build one

1. [Order the board](production/README.md) at JLCPCB
2. [Parts and assembly](docs/build.md)
3. [Firmware](firmware/README.md)

More: [Hardware](docs/hardware.md) · [Remote management](docs/remote.md) · [Overview (PDF)](docs/PD4CW-LoRa-Stick.pdf) · [Schematic (PDF)](hardware/schematic.pdf) · [KiCad 10 files](hardware) · [Issues](https://github.com/PD4CW/pd4cw-lora-stick/issues)

![Bottom](images/bottom.png)

## License

© PD4CW, [CC BY-NC-SA 4.0](LICENSE): building and changing for yourself is fine, share with credit under the same license. Selling or commercial use only with permission. Firmware variants keep their own license: [MeshCom](firmware/meshcom/LICENSE) (MIT), Meshtastic (GPL-3.0). JLCPCB design rules: [kicad-druid](hardware/LICENSE-kicad-druid.txt) (MIT).
