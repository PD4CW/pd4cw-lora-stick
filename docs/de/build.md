#### [Nederlands](../nl/build.md) · [English](../build.md) · **Deutsch**

# Bauanleitung

## Welcher XIAO und welches Funkmodul?

### Schnellauswahl

| Einsatz | XIAO | Funkmodul |
|---|---|---|
| Akku-Node, längste Laufzeit | nRF52840 | E22-900M22S |
| MeshCore oder Meshtastic, mehr Reichweite | nRF52840 oder S3 | E22-900M30S |
| MeshCom oder LoRa APRS | ESP32-S3 | E22-400M30S |

### XIAO

- **nRF52840:** verbraucht am wenigsten Strom: etwa 2 Wochen mit einer 5000-mAh-Zelle und einem M22S. MeshCore sofort flashbar. Meshtastic funktioniert; für das Display ist ein Build nötig. Kein MeshCom.
- **ESP32-S3:** WLAN, und der einzige mit Firmware für alle drei Netze. MeshCore sofort flashbar; Meshtastic- und MeshCom-Varianten in diesem Repository. Wähle diesen für MeshCom.
- **ESP32-C3:** der günstigste. Nur MeshCore, ohne Display.
- **ESP32-C6:** passt, aber es gibt keine Firmware dafür.

Andere Kombinationen funktionieren eventuell mit eigener Firmware, werden hier aber nicht unterstützt. Siehe [Firmware](../../firmware/README.de.md).

### Funkmodul: Frequenz

- **433 MHz (E22-400, E22P-433):** MeshCom und LoRa APRS (433,775 MHz). Amateurfunklizenz erforderlich.
- **868 MHz (E22-900, E22P-868):** MeshCore und Meshtastic in Europa.
- **915 MHz (E22-900, E22P-915):** MeshCore und Meshtastic in Amerika und Australien.

### Funkmodul: Leistung

- **M22S, 160 mW:** geringster Stromverbrauch; innere Pads, versorgt vom XIAO.
- **M30S, 1 W:** die Standardwahl.
- **M33S, 2 W:** größte Reichweite; nutze 5V IN. Beim E22-900M33S: niemals über der Einstellung von 9 dBm (siehe unten).
- **E22P M30S, 1 W:** zusätzlicher Empfangsverstärker und Schutz vor elektrostatischer Entladung, schmaleres Band. Noch nicht getestet. Verbinde bei 868 und 915 MHz die Pads „E22P 868/915“.

### Nicht kaufen

- **E22-xxxT…** (zum Beispiel E22-900T30S): ein Modul mit eigenem Prozessor und serieller Schnittstelle
- **E22-xxxMM22S:** ein kleineres Modul mit anderer Pinbelegung
- **E220-…:** ein anderer LoRa-Chip (LLCC68)

## Teile

Die Platine kommt mit allen kleinen Bauteilen bestückt: [bestelle sie selbst](../../production/README.de.md) oder hole eine bei PD4CW. Die folgenden Teile ergänzt du selbst. Preise gelten pro Stück, inklusive 21 % MwSt., ohne Versand (Dezember 2026).

- **Prozessor:** XIAO ESP32-S3 (8,05 €), ESP32-C3 (5,87 €) oder nRF52840 (11,59 €)
- **Funkmodul:** ein Ebyte-Modul, siehe [welches Funkmodul](#welcher-xiao-und-welches-funkmodul). EBYTE Official Store auf AliExpress, Dezember 2026:
  - E22-400M22S 5,49 €, E22-900M22S 6,09 € (160 mW)
  - E22-400M30S 6,49 €, E22-900M30S 8,59 € (1 W)
  - E22-400M33S 14,19 €, E22-900M33S 14,19 € (2 W)
  - E22P-433M30S 11,99 €, E22P-868M30S 11,99 € (1 W)
- **SMA-Buchse:** Samtec SMA-J-P-H-ST-EM1 (2,84 €)

Optional:

- **Akkuhalter:** Eagle 12BHC217S-GR (3,99 €)
- **Zelle:** BAK N21700CG-50E, 5000 mAh, von NKON (2,49 €)
- **Display:** 0,96"-I2C-OLED, Pinreihenfolge GND-VCC-SCL-SDA (ca. 3 €)
- **Stiftleisten:** 2,54 mm, 2 × 1x4 und 1 × 1x7 (0,83 €)
- **Akkustecker:** JST B2B-PH-K-S (0,13 €)

Ohne Platine kostet ein einfacher Stick (S3, E22-900M30S, SMA) ca. 19 €. Mit Akku, Halter, Display und Steckern sind es ca. 30 €.

### Passende 21700-Halter

- **Eagle 12BHC217S-GR** (3,99 €): passt direkt
- **Keystone 1122** (8,23 €): passt direkt

## Aufbau

Verwende gutes Flussmittel und gutes Lötzinn.

1. **XIAO, flach**

   (OPTIONAL: **RST, DIO oder CLK an der EXT-Leiste nötig (zum Beispiel für ein GPS)?** Fülle die vier kleinen Löcher unter dem XIAO (RST, DIO, CLK und ein zusätzliches GND) mit Lötzinn, auf dieselbe Weise wie die Akkupads. Sie haben kein Pad auf der Oberseite der Platine, ohne Lötzinn besteht also keine Verbindung. Löte sie von der Unterseite des Sticks (ein abgeschnittenes Widerstandsbein im Loch hilft dem Lot zu fließen). Prüfe mit einem Multimeter, dass jeder EXT-Pin mit seinem XIAO-Pad verbunden ist und kein Kurzschluss nach GND besteht.)
   - Verzinne die Akkupads unter dem XIAO dünn und flach, mit Flussmittel.
   - Setze den XIAO auf die Platine, richte ihn aus und löte ein Randpad auf der Oberseite an.
   - Prüfe die Position, auch die der Akkupads durch die Löcher an der Unterseite.
   - Drehe die Platine um, gib Flussmittel in die Löcher **BAT+** und **BAT−** und fülle sie mit Lötzinn. Halte die Spitze an das Pad und die Lochwand, bis das Lot gut fließt. Schließe die Fläche eben ab.
   - Prüfe, dass BAT+ und BAT− weder untereinander noch mit GND Kurzschluss haben, und löte dann die übrigen Randpads.

   **XIAO, auf Stiftleisten:** für Akkubetrieb füge zwei Drähte von BAT und GND an der EXT-Leiste zu den Akkupads des XIAO hinzu.
2. **Funkmodul:** der M22S kommt auf die inneren Pads, alle anderen Module auf die äußeren Pads. Klebe Kapton-Band über die inneren Pads, bevor du ein großes Modul einsetzt. Bestücke nie zwei Module.
   Prüfe zuerst die [Leistungseinstellungen](../../firmware/README.de.md#leistungseinstellungen), besonders bei einem **E22-900M33S**.
3. **Nur für einen E22P-868 oder E22P-915:** verbinde die zwei mit „E22P 868/915“ beschrifteten Pads mit Lötzinn, bevor du das Display einsetzt. Lass sie bei allen anderen Modulen offen.
4. **SMA:** nutze einen Lötkolben mit 60 W oder mehr und löte oben und unten.
5. **OLED, Stiftleisten und JST:** kürze die OLED-Pins an der Unterseite bündig, damit der Akkuhalter darüber passt.
6. **Akkuhalter:** setze ihn zuletzt ein.
7. **Prüfe** auf Kurzschlüsse zwischen 5V und GND sowie zwischen BAT und GND.
8. **Schiebeschalter:** links für nRF52840, rechts für ESP32-S3 und C3.
9. **Schließe die Antenne vor der Stromversorgung an.** Startet die Platine mit einem neuen Akku nicht, stecke einmal USB an.

## Akkupads des XIAO prüfen

1. Ohne Spannung: miss zwischen BAT und GND an der EXT-Leiste. Es darf kein Kurzschluss bestehen.
2. Setze die Antenne an, schließe den Akku an und stecke einmal USB an. Ziehe danach USB und 5V IN ab.
3. Miss zwischen 3V3 und GND an der EXT-Leiste. Sind es etwa 3,3 V und läuft der XIAO, ist BAT+ in Ordnung: im Akkubetrieb ist er seine einzige Versorgung.
4. Keine 3,3 V, aber Akkuspannung an BAT? Gib Flussmittel auf BAT+ und erhitze das Loch erneut.
5. BAT− lässt sich so nicht messen, weil es auch über das GND-Randpad verbunden ist. Prüfe es mit einer Lupe: das Lot muss sauber auf das XIAO-Pad und die Lochwand fließen.
