#### [Nederlands](README.nl.md) · [English](README.md) · **Deutsch**

# PD4CW LoRa Stick

Ein Selbstbau-Node für **MeshCore**, **Meshtastic** und **MeshCom**. Die Platine wird mit Ladeschaltung, Akkuschutz, Spannungsversorgung für das Funkmodul und allen anderen kleinen Bauteilen bereits bestückt geliefert. Du ergänzt einen XIAO-Prozessor, ein Ebyte-Funkmodul und einen Antennenanschluss.

![PD4CW LoRa Stick](images/banner.png)

Die Idee entstand mit dem [Ikoka Stick von ndoo](https://github.com/ndoo/ikoka-stick-meshtastic-device). Unterwegs wurden Funklayout, Spannungsversorgung, Ladeschaltung und Akkuschutz komplett neu entworfen, und es wurde ein eigenständiges Projekt.

> **Status: v1.0 wird gerade gefertigt.** Das Design besteht alle Design-Rule-Checks, aber eine Bestellung jetzt erfolgt auf eigenes Risiko. Sobald die Platinen alle Tests bestanden haben, gibt es sie auch bei PD4CW.

## Eine Platine, drei Netze

**[MeshCore](https://meshcore.io)**<br>
Textnachrichten über feste Repeater. Dein eigener Node wiederholt nicht, sodass der Kanal ruhig bleibt. Nutze ihn als Companion für dein Smartphone, als Repeater oder als Room Server.<br>
*nRF52840, ESP32-S3 und ESP32-C3*

**[Meshtastic](https://meshtastic.org)**<br>
Das bekannteste Mesh. Nachrichten, Positionen und Sensordaten, und jeder Node hilft beim Weiterleiten.<br>
*nRF52840 und ESP32-S3*

**[MeshCom](https://icssw.org/en/meshcom/)**<br>
Für lizenzierte Funkamateure. Nachrichten, Positionen und Wetterdaten unter deinem eigenen Rufzeichen, mit Gateways über HAMNET oder das Internet. GPS und 1-Wire-Temperatur sind möglich.<br>
*ESP32-S3 und nRF52840*

Das Netz ist nur eine Frage der Firmware. Flash eine andere Firmware, und derselbe Stick nimmt an einem anderen Mesh auf seinem Band teil. Was heute funktioniert, steht unter [Firmware](firmware/README.de.md). MeshCore: [Flasher](https://flasher.meshcore.io). MeshCom: [aus dem Browser installieren](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=de).

## LoRa APRS

Zwei Wege auf die [APRS](https://aprs.fi)-Karte, beide für lizenzierte Funkamateure:

- **Über MeshCom:** MeshCom nutzt das APRS-Protokoll, und sein Server leitet deine Position an aprs.fi weiter. Mit einem BME280-Sensor und WLAN kann der Stick auch als Wetterstation melden.
- **Direktes LoRa APRS auf 433,775 MHz:** der Open-Source-[iGate und -Digipeater](https://github.com/richonguzman/LoRa_APRS_iGate) sowie der [Tracker](https://github.com/richonguzman/LoRa_APRS_Tracker) von CA2RXU unterstützen den E22-400M30S bereits. Sie brauchen eine kleine Pin-Datei für diese Platine, die noch nicht enthalten ist. Nutze einen ESP32-S3; der Tracker braucht außerdem ein GPS an den Pins DIO und CLK.

## Weitere Ideen

Diese Projekte unterstützen denselben Prozessor und Funkchip. Sie sind auf dieser Platine nicht getestet.

- **[TinyGS](https://tinygs.com):** LoRa-Satelliten empfangen und die Daten teilen. Die Pins werden in einer Vorlage gesetzt, ohne Firmware zu bauen. ESP32-S3 mit einem 433-MHz-Modul.
- **Meshtastic mit GPS:** XIAO nRF52840 mit einem GPS-Modul an D6/D7 (den I2C-Pins). Display und I2C-Sensoren sind dann nicht nutzbar. Erfordert eine kleine Änderung an der Pin-Datei.
- **[RNode](https://github.com/markqvist/RNode_Firmware) für [Reticulum](https://reticulum.network):** ein verschlüsseltes Netz, das auch über LoRa läuft. ESP32-S3; die RNode-Firmware braucht eine Board-Definition für diese Pins.

## Was schon auf der Platine ist

Diese Teile sind bereits bestückt. Nur XIAO, Funkmodul und SMA-Buchse musst du selbst löten.

**Stromversorgung**

- **TP4056-Ladeschaltung:** etwa 1 A, lädt einen 5000-mAh-Akku in etwa 6 Stunden. Ein XIAO ESP32-S3 allein bräuchte etwa 55 Stunden.
- **Lade-LED:** rotes „CHG“ leuchtet, solange der Akku lädt.
- **Langsames Laden (2N7002):** verbinde zwei Pads mit Lötzinn, um mit 0,3 A zu laden, für einen kleinen Akku oder einen schwachen USB-Port.
- **USB-/Akku-Umschalter (AO3401A, SS34):** schaltet selbstständig um. Der Node läuft bei einem Stromausfall weiter.
- **Aufwärtswandler (MT3608, 6-A-Spule):** konstante 5 V für die 1-W- und 2-W-Funkmodule, bis herunter zu einem fast leeren Akku (etwa 2,5 bis 2,8 V Ruhespannung für 1 W). Für 2 W nutze 5V IN (5 V, 3 A) oder den Akku.
- **Messpunkte:** PWR und 5V0 sind neben den Bauteilen markiert, an denen du misst.
- **Sieben 47-µF-Kondensatoren:** liefern die Stromspitzen beim Senden.
- **5-V-Eingang (SS34):** für eine separate Versorgung, etwa einen PoE-Splitter oder ein Solarpanel mit 5-V-Regler (kein blankes Panel). Das 160-mW-Funkmodul läuft mit den 3,3 V des XIAO.

**Schutz**

- **Zwei XySemi XB5606AJ auf der Platine** (ein eigener Chip für den Halter und für den JST-/Kabel-Eingang): Schutz vor Überladung, Tiefentladung, Überstrom und Kurzschluss. Nach einer Tiefentladung einmal USB anstecken, um ihn zu wecken. Sie schalten bei 2,4 V, 4,3 V, 9 A oder Kurzschluss ab.
- **Verpolschutz (AO3401A):** Akku falsch herum angeschlossen? Es passiert nichts.

**Funk und Bedienung**

- **50-Ω-Antennenleitung:** frei vom Funkmodul und von Masse umgeben, bis zur SMA-Buchse.
- **Automatischer Empfangsumschalter (2N7002):** das Funkmodul schaltet selbst auf Empfang, wenn es mit dem Senden aufhört. Firmware, die nur DIO2 nutzt, funktioniert ebenfalls; mit MeshCore, Meshtastic und MeshCom ändert sich nichts.
- **Schiebeschalter und Taster:** ein Taster für den nRF52840, oder Akkuspannungsmessung für den ESP32-S3 und C3.

![Was wo auf der Platine ist: Oberseite](images/overview-de.png)

## Teile auswählen

- **Prozessor:** Seeed XIAO ESP32-S3, ESP32-C3 oder nRF52840
- **Funkmodul:** Ebyte E22 M22S (160 mW), M30S (1 W), M33S (2 W) oder E22P M30S (1 W), für 433, 868 oder 915 MHz
- **Akku:** 21700-Zelle im Halter, oder ein Akku an JST-PH (2,0 mm) oder Kabeln
- **Extras:** 0,96"-OLED, zwei I2C-Anschlüsse und eine Erweiterungsleiste

**E22 oder E22P?** Beide 1 W auf denselben Pads. Der E22P hat einen SAW-Filter und Empfangsverstärker: an einer Dachantenne nahe DAB-Sendern blieb er ruhig, der E22 bekam 11 dB zusätzliches Rauschen. Der E22 ist sparsamer, günstiger und breitbandiger. HF-ruhiger Standort: E22. Städtischer oder besonders hoher Standort: E22P.

Welcher XIAO und welches Funkmodul für dein Netz: siehe die [Schnellauswahl](docs/de/build.md#welcher-xiao-und-welches-funkmodul).

Die Platine misst 36 × 116 mm und hat vier M3-Löcher, die mit Masse verbunden sind.

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): nutze auf einem ESP32-S3 oder C3 niemals die Standard-Firmware.** Sie sendet ab dem allerersten Start mit 22 dBm. Die Grenze für dieses Modul liegt bei **9 dBm**. Siehe [Leistungseinstellungen](firmware/README.de.md#leistungseinstellungen).

![Versionen](images/versions.png)

## Akkulaufzeit

Tage mit einer 5000-mAh-Zelle, geschätzt, Display aus. Ruhiges Mesh: 1 % Sendezeit. Belebtes Mesh: 5 %.

| | Ruhig | Belebt |
|---|---|---|
| **nRF + 160 mW** | **22** | **15** |
| nRF + 1 W | 4,5 | 2,3 |
| nRF + 2 W | 4 | 1,5 |
| S3 + 1 W | 2,5 | 1,6 |

## Selbst bauen

1. [Platine bestellen](production/README.de.md): Dateien und Einstellungen
2. [Teile kaufen und löten](docs/de/build.md): Einkaufsliste und Schritte
3. [Firmware flashen](firmware/README.de.md): was auf welchem Prozessor läuft, und die richtige Leistungseinstellung

Weitere Informationen:

- [Hardware](docs/de/hardware.md): Module, Pinbelegung, Stromversorgung und Grenzen
- [Fernwartung](docs/de/remote.md): PoE, Updates und Reset mit einem Raspberry Pi
- [Schaltplan (PDF)](hardware/schematic.pdf) und [KiCad-10-Dateien](hardware)

Fragen oder Ideen? Eröffne ein [Issue](https://github.com/PD4CW/pd4cw-lora-stick/issues).

![Unterseite](images/bottom.png)

## Lizenz

© PD4CW, [CC BY-NC-SA 4.0](LICENSE).

- **Erlaubt:** Platinen für dich selbst fertigen lassen, das Design ändern und es unter Nennung von PD4CW unter derselben Lizenz weitergeben.
- **Nicht erlaubt ohne Genehmigung:** Platinen verkaufen oder das Design kommerziell nutzen.

Die Firmware-Varianten behalten die Lizenz ihres jeweiligen Projekts: [MeshCom](firmware/meshcom/LICENSE) (MIT) und Meshtastic (GPL-3.0). Die JLCPCB-Designregeln stammen von [kicad-druid](hardware/LICENSE-kicad-druid.txt) (MIT).
