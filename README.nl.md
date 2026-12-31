#### **Nederlands** · [English](README.md) · [Deutsch](README.de.md)

# PD4CW LoRa Stick

Een zelfbouw-node voor **MeshCore**, **Meshtastic** en **MeshCom**. Het printje komt met lader, accubeveiliging en radiovoeding erop. Jij voegt een XIAO, een Ebyte-radio en een SMA-connector toe.

![PD4CW LoRa Stick](images/banner.png)

Geïnspireerd op de [Ikoka Stick van ndoo](https://github.com/ndoo/ikoka-stick-meshtastic-device), uitgegroeid tot een eigen ontwerp.

> **Status: v1.0 wordt geproduceerd.** Nu bestellen is op eigen risico. Zodra de printjes alle tests doorstaan, zijn ze ook bij PD4CW te krijgen.

## Netwerken

- **[MeshCore](https://meshcore.io):** berichten via vaste repeaters. nRF52840, ESP32-S3, ESP32-C3.
- **[Meshtastic](https://meshtastic.org):** het bekendste mesh; elke node kan doorgeven. nRF52840, ESP32-S3.
- **[MeshCom](https://icssw.org/en/meshcom/):** voor zendamateurs, met gateways en APRS. ESP32-S3 en nRF52840: [installeren vanuit de browser](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=nl).

Het netwerk is alleen firmware: flash een andere en de stick doet mee in een ander mesh. Details: [Firmware](firmware/README.nl.md).

**Ook mogelijk (niet getest op dit printje):** direct LoRa APRS ([CA2RXU](https://github.com/richonguzman/LoRa_APRS_iGate), pinbestand nodig), [TinyGS](https://tinygs.com) en [RNode/Reticulum](https://github.com/markqvist/RNode_Firmware).

## Op het printje

- **Lader** TP4056, ca. 1 A (een cel van 5000 mAh in ca. 6 uur); pads "slow charge" voor ca. 0,3 A; rood CHG-lampje
- **USB en accu** schakelen vanzelf om; blijft draaien bij stroomuitval
- **5 V-boost** voor de radio's van 1 W en 2 W, tot een bijna lege cel
- **5V IN** voor een PoE-splitter of een geregelde zonnevoeding
- **Accubeveiliging** op houder en JST: overladen, diep ontladen, te hoge stroom, kortsluiting, ompolen
- **50 Ω-antennelijn** naar een SMA-connector in het midden
- **Automatische ontvangstschakelaar**, schuifje voor knop of accumeting, I2C en uitbreidingsheader

![Wat zit waar op het printje: bovenkant](images/overview-nl.png)

## Kies je onderdelen

- **Processor:** Seeed XIAO ESP32-S3, ESP32-C3 of nRF52840
- **Radio:** Ebyte E22 M22S (160 mW), M30S (1 W), M33S (2 W) of E22P M30S (1 W); 433, 868 of 915 MHz
- **Accu:** 21700-cel in een houder, of JST-PH (2,0 mm) of draden
- **Extra:** 0,96" OLED, twee I2C-aansluitingen, uitbreidingsheader

Printje 36 × 116 mm, vier M3-gaten aan massa. Welke XIAO en radio: [snelle keuze](docs/nl/build.md#welke-xiao-en-welke-radio).

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): nooit standaardfirmware op een ESP32-S3 of C3.** Die start op 22 dBm; de grens is **9 dBm**. Zie [vermogensinstellingen](firmware/README.nl.md#vermogensinstellingen).

![Versies](images/versions.png)

## Accuduur

Dagen op één cel van 5000 mAh, geschat, scherm uit (rustig net 1 % zendtijd, druk 5 %).

| | Rustig | Druk |
|---|---|---|
| **nRF + 160 mW** | **14** | **10** |
| nRF + 1 W | 4,5 | 2,3 |
| nRF + 2 W | 4 | 1,5 |
| S3 + 1 W | 2,5 | 1,6 |

## Zelf bouwen

1. [Printje bestellen](production/README.nl.md) bij JLCPCB
2. [Onderdelen en montage](docs/nl/build.md)
3. [Firmware](firmware/README.nl.md)

Meer: [Hardware](docs/nl/hardware.md) · [Beheer op afstand](docs/nl/remote.md) · [Overzicht (pdf)](docs/PD4CW-LoRa-Stick-NL.pdf) · [Schema (pdf)](hardware/schematic.pdf) · [KiCad 10-bestanden](hardware) · [Issues](https://github.com/PD4CW/pd4cw-lora-stick/issues)

![Onderkant](images/bottom.png)

## Licentie

© PD4CW, [CC BY-NC-SA 4.0](LICENSE): voor jezelf bouwen en aanpassen mag, delen met vermelding van PD4CW onder dezelfde licentie. Verkopen of commercieel gebruik alleen met toestemming. Firmwarevarianten houden hun eigen licentie: [MeshCom](firmware/meshcom/LICENSE) (MIT), Meshtastic (GPL-3.0). JLCPCB-ontwerpregels: [kicad-druid](hardware/LICENSE-kicad-druid.txt) (MIT).
