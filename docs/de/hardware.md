#### [Nederlands](../nl/hardware.md) · [English](../hardware.md) · **Deutsch**

# Hardware

## Funkmodule

- **160 mW (M22S):** innere Pads, läuft an den 3,3 V des XIAO, 0,12 A aus dem Akku beim Senden
- **1 W (M30S, E22P M30S):** äußere Pads, 5-V-Wandler, USB 5 V 2 A, 1,1 A aus dem Akku
- **2 W (M33S):** äußere Pads, 5 V 3 A an 5V IN oder Akku, 2,1 A aus dem Akku

Leistungseinstellungen pro Modul: siehe [Firmware](../../firmware/README.de.md#leistungseinstellungen).

**E22 oder E22P?** Gleicher Footprint, beide 1 W. Der E22P hat einen SAW-Filter und Empfangsverstärker: an einer Dachantenne nahe DAB-Sendern blieb er ruhig, der E22 bekam 11 dB zusätzliches Rauschen. Der E22 ist sparsamer (14 statt 18 mA), günstiger und breitbandiger. HF-ruhiger Standort: E22. Städtischer oder besonders hoher Standort: E22P.

E22-900 deckt 868 und 915 MHz ab. E22-170 (150-170 MHz) passt auch, braucht aber eigene Firmware-Einstellungen und meist eine Lizenz.

## Pinbelegung

| XIAO-Pin | Funktion |
|---|---|
| D0 | Benutzertaster, oder Akkuspannung / 2 (Schiebeschalter) |
| D1 | DIO1 |
| D2 | NRST |
| D3 | BUSY |
| D4 | NSS |
| D5 | RXEN, über 1 kΩ |
| D6 / D7 | SDA / SCL |
| D8 / D9 / D10 | SCK / MISO / MOSI |

DIO2 schaltet TXEN. Ein 2N7002 an DIO2 zieht RXEN beim Senden auf low, sonst zieht 100 kΩ ihn auf high: das Modul empfängt also auch, wenn die Firmware D5 nicht ansteuert.

## Zusätzliche Anschlüsse

- **Zwei I2C-Anschlüsse (GND, 3V3, SCL, SDA):** Sensoren (BME280, INA219), Uhr oder zweites Display; bei der GPS-Version für den nRF52840 stattdessen ein GPS
- Der Displayanschluss ist ein dritter I2C-Anschluss am selben Bus
- **EXT-Leiste:** 5V (nur USB oder 5V IN), 3V3, GND, BAT (2,4-4,2 V), RST (nach GND = Reset), DIO und CLK
  - DIO/CLK am S3: GPIO41/40. Unser MeshCom: entweder ein 1-Wire-Sensor an DIO (4,7 kΩ von DIO nach 3V3) oder ein GPS (TX des GPS an DIO, RX an CLK), siehe [Firmware](../../firmware/README.de.md#meshcom). Am nRF52840: SWDIO/SWCLK; am C3: nicht verwenden
  - RST, DIO und CLK funktionieren erst, wenn die vier Löcher unter einem flachen XIAO mit Lötzinn gefüllt sind, siehe [Aufbau](build.md#aufbau)

## Stromversorgung

- Ein Akku gleichzeitig, mindestens 2000 mAh. Laden ca. 1 A, oder ca. 0,3 A mit verlöteten Pads „slow charge“.
- Schutz an jedem Akkueingang; trennt bei ca. 2,4 V und schaltet bei USB oder Sonne selbst wieder ein.
- JST: Pin 1 ist Plus (Adafruit/SparkFun), auch auf der Platine gedruckt.
- **5V IN:** max. 5,5 V (5,25 V mit USB am Computer). USB-Netzteile sind gut; ein blankes Solarpanel, ein 9-V- oder 12-V-Netzteil oder eine Autobatterie kann die Platine beschädigen. Läuft auch ohne USB und Akku.
- E22-900M33S: über 5V IN oder ein Netzteil versorgen, nicht über einen Computer-Port.
- Trennt der Computer USB beim Flashen mit ladendem Akku? „slow charge“ verlöten oder einen aktiven Hub nutzen.
- Messpunkte PWR (Wandlereingang) und 5V0 (Funkversorgung) sind neben den Bauteilen markiert.
- M3-Löcher liegen an Masse: im Metallgehäuse brauchen WLAN und Bluetooth eine Antenne außen. Außenantenne: Überspannungsschutz verwenden.

Beachte die Vorschriften zu Leistung, Duty Cycle und Frequenz in deinem Land.

**Leerer Akku (berechnet, nicht gemessen):** der nRF52840 läuft, bis der Schutz trennt; mit 1 W endet das Senden bei ca. 2,5-2,8 V und der Stick empfängt weiter. ESP32-XIAOs können in den letzten Prozent beim Senden neu starten.

## Schaltplan

[![Schaltplan](../../images/schematic.png)](../../hardware/schematic.pdf)

## Kupfer

![Kupfer](../../images/copper.png)
