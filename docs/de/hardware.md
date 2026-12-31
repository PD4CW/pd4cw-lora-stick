#### [Nederlands](../nl/hardware.md) · [English](../hardware.md) · **Deutsch**

# Hardware

## Funkmodule

Leistungseinstellung in dBm: für die volle Leistung und das Maximum.

| Modul | Voll | Max |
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

Die 1-W-Module (M30S, E22P) sind in unserer Firmware auf 18 dBm begrenzt: mehr bringt kaum zusätzliche Leistung, nur mehr Strom und Wärme. Die App kann nicht höher einstellen.

- **160 mW (M22S):** innere Pads, USB 5 V 2 A, 0,12 A aus dem Akku beim Senden
- **1 W (M30S):** äußere Pads, USB 5 V 2 A, 1,1 A aus dem Akku
- **2 W (M33S):** äußere Pads, 5 V 3 A an 5V IN oder dem Akku, 2,1 A aus dem Akku

Die Einstellungen stammen aus den Leistungsdiagrammen in den Ebyte-Handbüchern: [E22](https://www.cdebyte.com/pdf-down.aspx?id=4216) und [E22P](https://www.cdebyte.com/pdf-down.aspx?id=4270). Die Grenze von 9 dBm ist dort angegeben. Für den E22-400M33S ist das Maximum der höchste Wert im Diagramm. Das Diagramm des E22P-433 endet bei 12 (1 W); wir erlauben 15: gemessen etwa 1,7 dB mehr (ca. 1,15 W), dort ist er gesättigt.

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): nutze auf einem ESP32-S3 oder C3 niemals die Standard-Firmware.** Sie sendet ab dem allerersten Start mit 22 dBm. Die Grenze für dieses Modul liegt bei **9 dBm**. Siehe [Leistungseinstellungen](../../firmware/README.de.md#leistungseinstellungen).

### E22 oder E22P?

Beide liefern 1 W bei gleichem Footprint. Der E22P hat einen zusätzlichen Empfangsverstärker und Schutz vor elektrostatischer Entladung (noch nicht getestet). Der E22 verbraucht beim Empfangen weniger Strom (14 statt 18 mA), ist günstiger und deckt ein breiteres Band ab. Der E22P deckt nur 429-440, 863-873 oder 902-928 MHz ab. Für die meisten Sticks ist der E22 die bessere Wahl.

Die E22-900-Module decken sowohl 868 als auch 915 MHz ab. Die E22-170-Module (150-170 MHz) haben denselben Footprint, brauchen aber eigene Firmware-Einstellungen und in den meisten Ländern eine Lizenz.

## Pinbelegung

| XIAO-Pin | Funktion |
|---|---|
| D0 | Benutzertaster, oder Akkuspannung durch 2 geteilt |
| D1 | DIO1 |
| D2 | NRST |
| D3 | BUSY |
| D4 | NSS |
| D5 | RXEN, über 1 kΩ |
| D6 / D7 | SDA / SCL |
| D8 / D9 / D10 | SCK / MISO / MOSI |

DIO2 des Funkmoduls schaltet TXEN. Der Schiebeschalter wählt die Funktion von D0.

**Automatischer Empfangsumschalter:** ein 2N7002 an DIO2 zieht RXEN nach unten, solange das Funkmodul sendet, und 100 kΩ ziehen es sonst nach oben. Das Funkmodul empfängt also auch dann, wenn D5 nicht angesteuert wird, zum Beispiel bei Firmware, die nur DIO2 nutzt. Steuert die Firmware D5 an, wie MeshCore, Meshtastic und MeshCom es tun, gewinnt D5 immer und es ändert sich nichts.

## Zusätzliche Anschlüsse

**Zwei I2C-Anschlüsse (GND, 3V3, SCL, SDA)**<br>
Sensoren wie ein BME280 oder INA219, ein Uhrenmodul oder ein zweites Display. Mehrere gleichzeitig, jeweils mit eigener Adresse.

**EXT-Leiste**

- **5V:** 5 V von USB oder 5V IN; im Akkubetrieb nicht verfügbar
- **3V3 und GND:** Versorgung für ein kleines Modul, etwa ein GPS
- **BAT:** Akkuspannung (etwa 2,4 bis 4,2 V), für eine Akkuanzeige
- **RST:** Reset-Taster am Gehäuse, kurz mit GND verbinden
- **DIO und CLK**
  - ESP32-S3: zwei freie Pins (GPIO41 und GPIO40) für ein GPS oder einen Schalter, in der eigenen Firmware einzurichten
  - nRF52840: Programmierschnittstelle (SWDIO, SWCLK), um einen defekten Bootloader wiederherzustellen
  - ESP32-C3: nicht verwenden, mit dem Funkmodul geteilt

**RST, DIO und CLK sind noch nicht verbunden.** Sie funktionieren erst, nachdem du die vier kleinen Löcher unter dem XIAO (RST, DIO, CLK und ein zusätzliches GND) mit Lötzinn gefüllt hast. Das erfordert einen flach aufgelöteten XIAO und geht am einfachsten beim Aufbau, siehe [Aufbau](build.md). Miss danach mit einem Multimeter, dass jeder EXT-Pin mit seinem XIAO-Pad verbunden ist und kein Kurzschluss nach GND besteht.

## Stromversorgung

- Nutze immer nur einen Akku, mindestens 2000 mAh.
- Laden: etwa 1 A, plus die Ladeschaltung auf dem XIAO selbst. Verbinde die zwei mit „slow charge“ beschrifteten Pads mit Lötzinn für etwa 0,3 A: für einen kleinen Akku oder ein schwaches Netzteil.
- Rote „CHG“-LED: an beim Laden, aus wenn voll. Sie verbraucht nur Strom von USB.
- Messpunkte: miss an den mit PWR (Eingang des Aufwärtswandlers) und 5V0 (Versorgung des Funkmoduls) beschrifteten Bauteilen.
- Jeder Akkueingang hat Schutz vor Tiefentladung, Überladung, Überstrom, Kurzschluss und Verpolung.
- JST: Pin 1 ist Plus, wie bei Adafruit und SparkFun. Die Polarität ist auch auf der Platine aufgedruckt.
- 5V IN: maximal 5,5 V; maximal 5,25 V, solange USB zusätzlich an einen Computer angeschlossen ist. Übliche USB-Netzteile liefern 5 V und sind unbedenklich. Ein blankes Solarpanel (oft 6 bis 8 V oder mehr bei Sonne), ein 9-V- oder 12-V-Netzteil oder eine Autobatterie kann die Platine beschädigen: nutze ein Panel mit 5-V-Regler oder ein USB-Solarladegerät. Der Stick funktioniert auch allein an 5V IN, ohne USB und ohne Akku.
- Der 160-mW-M22S läuft mit den 3,3 V des XIAO, niemals mit dem 5-V-Aufwärtswandler. Die 1-W- und 2-W-Funkmodule laufen am Aufwärtswandler.
- E22-900M33S (2 W): versorge ihn über 5V IN oder ein Ladegerät. Ein USB-Port am Computer oder ein fast leerer Akku kann nicht genug liefern.
- Flashen an einem Computer, während der Akku lädt: trennt der Computer die USB-Verbindung, verbinde „slow charge“ oder nutze einen USB-Hub mit eigener Stromversorgung.
- Die M3-Löcher sind mit Masse verbunden. In einem Metallgehäuse brauchen WLAN und Bluetooth eine Antenne außerhalb des Gehäuses.
- Außenantenne: nutze einen Überspannungsschutz im Kabel.

Beachte die Vorschriften zu Leistung, Duty Cycle und Frequenz in deinem Land.

## Leerer Akku und Solar

Aus Datenblättern und dem Code der Standard-Firmware berechnet, noch nicht gemessen.

- Der Schutz trennt die Zelle bei etwa 2,4 V und schaltet sie von selbst wieder zu, sobald ein Ladegerät oder Solarpanel (5 V, 2 A) angeschlossen wird. Du musst nichts abziehen.
- Die Standard-Firmware von MeshCore und MeshCom unternimmt bei niedrigem Akkustand nichts Besonderes. Der **nRF52840** läuft weiter, bis der Schutz trennt (Brownout 1,6 V, Akku bei 2,4 V abgeschnitten). Mit einem 1-W-Funkmodul hört das Senden etwas früher auf (etwa 2,5 bis 2,8 V Ruhespannung der Zelle); der Stick empfängt weiter.
- Die **ESP32-XIAOs (S3, C3)** können beim Senden in den letzten Prozenten wiederholt zurücksetzen (Brownout etwa 2,4 bis 2,5 V), bis der Schutz trennt.
- Eine tiefentladene Zelle lädt zunächst langsam (etwa 0,1 A unter 2,9 V).
- Die letzten Prozent einer 5000-mAh-Zelle: etwa 16 % übrig bei 3,3 V, 9 % bei 3,1 V (der M22S wird schwächer), 6 bis 4 % bei 3,0 bis 2,9 V (ESP32 setzt beim Senden zurück), 2 % bei 2,8 V (der Aufwärtswandler kann bei einer alten oder kalten Zelle keine 1 W mehr liefern).

## Schaltplan

[![Schaltplan](../../images/schematic.png)](../../hardware/schematic.pdf)

## Kupfer

![Kupfer](../../images/copper.png)
