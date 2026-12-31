#### [Nederlands](README.nl.md) · [English](README.md) · **Deutsch**

# PD4CW LoRa Stick

Ein Selbstbau-Node für **MeshCore**, **Meshtastic** und **MeshCom**. Die Platine kommt mit Ladegerät, Akkuschutz und Funkversorgung bestückt. Du ergänzt einen XIAO, ein Ebyte-Funkmodul und eine SMA-Buchse.

![PD4CW LoRa Stick](images/banner.png)

Inspiriert vom [Ikoka Stick von ndoo](https://github.com/ndoo/ikoka-stick-meshtastic-device), weiterentwickelt zu einem eigenen Design.

> **Status: v1.0 wird produziert.** Eine Bestellung erfolgt jetzt auf eigenes Risiko. Sobald die Platinen alle Tests bestehen, gibt es sie auch bei PD4CW.

## Netze

- **[MeshCore](https://meshcore.io):** Nachrichten über feste Repeater. nRF52840, ESP32-S3, ESP32-C3.
- **[Meshtastic](https://meshtastic.org):** das bekannteste Mesh; jeder Node kann weiterleiten. nRF52840, ESP32-S3.
- **[MeshCom](https://icssw.org/en/meshcom/):** für Funkamateure, mit Gateways und APRS. ESP32-S3 und nRF52840: [aus dem Browser installieren](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=de).

Das Netz ist nur Firmware: eine andere flashen, und der Stick ist in einem anderen Mesh. Details: [Firmware](firmware/README.de.md).

**Auch möglich (auf dieser Platine nicht getestet):** direktes LoRa APRS ([CA2RXU](https://github.com/richonguzman/LoRa_APRS_iGate), Pin-Datei nötig), [TinyGS](https://tinygs.com) und [RNode/Reticulum](https://github.com/markqvist/RNode_Firmware).

## Auf der Platine

- **Ladegerät** TP4056, ca. 1 A (eine 5000-mAh-Zelle in ca. 6 Stunden); Pads „slow charge“ für ca. 0,3 A; rote CHG-LED
- **USB und Akku** schalten selbst um; läuft bei Stromausfall weiter
- **5-V-Aufwärtswandler** für die 1-W- und 2-W-Module, bis zur fast leeren Zelle
- **5V IN** für einen PoE-Splitter oder eine geregelte Solarversorgung
- **Akkuschutz** an Halter und JST: Überladung, Tiefentladung, Überstrom, Kurzschluss, Verpolung
- **50-Ω-Antennenleitung** zu einer mittigen SMA-Buchse
- **Automatischer Empfangsschalter**, Schiebeschalter für Taster oder Akkumessung, I2C und Erweiterungsleiste

![Was ist wo auf der Platine: Oberseite](images/overview-de.png)

## Teile wählen

- **Prozessor:** Seeed XIAO ESP32-S3, ESP32-C3 oder nRF52840
- **Funkmodul:** Ebyte E22 M22S (160 mW), M30S (1 W), M33S (2 W) oder E22P M30S (1 W); 433, 868 oder 915 MHz
- **Akku:** 21700-Zelle im Halter, oder JST-PH (2,0 mm) oder Drähte
- **Extras:** 0,96"-OLED, zwei I2C-Anschlüsse, Erweiterungsleiste

Platine 36 × 116 mm, vier M3-Löcher an Masse. Welcher XIAO und welches Modul: [Schnellauswahl](docs/de/build.md#welcher-xiao-und-welches-funkmodul).

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): nie Standard-Firmware auf einem ESP32-S3 oder C3.** Sie startet mit 22 dBm; die Grenze ist **9 dBm**. Siehe [Leistungseinstellungen](firmware/README.de.md#leistungseinstellungen).

![Versionen](images/versions.png)

## Akkulaufzeit

Tage mit einer 5000-mAh-Zelle, geschätzt, Display aus (ruhiges Netz 1 % Sendezeit, belebt 5 %).

| | Ruhig | Belebt |
|---|---|---|
| **nRF + 160 mW** | **14** | **10** |
| nRF + 1 W | 4,5 | 2,3 |
| nRF + 2 W | 4 | 1,5 |
| S3 + 1 W | 2,5 | 1,6 |

## Selbst bauen

1. [Platine bestellen](production/README.de.md) bei JLCPCB
2. [Teile und Aufbau](docs/de/build.md)
3. [Firmware](firmware/README.de.md)

Mehr: [Hardware](docs/de/hardware.md) · [Fernwartung](docs/de/remote.md) · [Übersicht (PDF)](docs/PD4CW-LoRa-Stick-DE.pdf) · [Schaltplan (PDF)](hardware/schematic.pdf) · [KiCad-10-Dateien](hardware) · [Issues](https://github.com/PD4CW/pd4cw-lora-stick/issues)

![Unterseite](images/bottom.png)

## Lizenz

© PD4CW, [CC BY-NC-SA 4.0](LICENSE): für dich selbst bauen und ändern ist erlaubt, teilen mit Nennung von PD4CW unter derselben Lizenz. Verkauf oder kommerzielle Nutzung nur mit Erlaubnis. Firmware-Varianten behalten ihre eigene Lizenz: [MeshCom](firmware/meshcom/LICENSE) (MIT), Meshtastic (GPL-3.0). JLCPCB-Designregeln: [kicad-druid](hardware/LICENSE-kicad-druid.txt) (MIT).
