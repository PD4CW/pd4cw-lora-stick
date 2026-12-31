#### [Nederlands](../nl/build.md) · [English](../build.md) · **Deutsch**

# Bauanleitung

## Welcher XIAO und welches Funkmodul?

| Einsatz | XIAO | Funkmodul |
|---|---|---|
| Akku-Node, längste Laufzeit | nRF52840 | E22-900M22S |
| MeshCore oder Meshtastic, mehr Reichweite | nRF52840 oder S3 | E22-900M30S |
| MeshCom oder LoRa APRS | ESP32-S3 oder nRF52840 | E22-400M30S |
| Mast oder Dach, viele starke Sender in der Nähe | beliebig | E22P-433M30S |

- **nRF52840:** am sparsamsten. MeshCore, MeshCom; Meshtastic-Funk läuft (Display braucht einen eigenen Build).
- **ESP32-S3:** WLAN, Firmware für alle drei Netze.
- **ESP32-C3:** am günstigsten, nur MeshCore, kein Display. (C6 passt, hat aber keine Firmware.)

**Frequenz:** 433 MHz (E22-400, E22P-433) für MeshCom und LoRa APRS, Lizenz nötig · 868 MHz (E22-900, E22P-868) MeshCore/Meshtastic in Europa · 915 MHz (E22-900, E22P-915) Amerika und Australien.

**Leistung:** M22S 160 mW (sparsamstes, innere Pads) · M30S 1 W (Standard) · M33S 2 W (über 5V IN; E22-900M33S nie über 9 dBm) · E22P M30S 1 W (SAW-Filter, beste Wahl für Mast oder Dach; bei 868/915 die Pads „E22P 868/915“ verlöten).

**Nicht kaufen:** E22-xxxT… (eigener Prozessor, seriell), E22-xxxMM22S (andere Pinbelegung), E220 (anderer Chip).

## Teile

Die Platine kommt mit allen kleinen Bauteilen bestückt: [selbst bestellen](../../production/README.de.md) oder bei PD4CW. Preise pro Stück inkl. 21 % MwSt., ohne Versand (Dezember 2026).

- **XIAO:** ESP32-S3 8,05 €, ESP32-C3 5,87 €, nRF52840 11,59 €
- **Ebyte-Funkmodul** (EBYTE Official Store, AliExpress): E22-400M22S 5,49 €, E22-900M22S 6,09 €, E22-400M30S 6,49 €, E22-900M30S 8,59 €, E22-400M33S / E22-900M33S 14,19 €, E22P-433M30S / E22P-868M30S 11,99 €
- **SMA:** Samtec SMA-J-P-H-ST-EM1 2,84 €
- **Optional:** Halter Eagle 12BHC217S-GR 3,99 € (oder Keystone 1122 8,23 €), Zelle BAK N21700CG-50E 2,49 € (NKON), 0,96"-I2C-OLED GND-VCC-SCL-SDA ca. 3 €, Stiftleisten 2,54 mm 2× 1x4 + 1× 1x7 0,83 €, JST B2B-PH-K-S 0,13 €

Basis-Stick (S3, E22-900M30S, SMA) ohne Platine ca. 19 €; mit Akku, Halter, Display und Steckern ca. 30 €.

## Aufbau

Verwende gutes Flussmittel und gutes Lötzinn.

1. **XIAO, flach**
   - Optional, für RST, DIO oder CLK an der EXT-Leiste (zum Beispiel ein GPS): fülle auch die vier kleinen Löcher unter dem XIAO (RST, DIO, CLK, GND) von unten mit Lötzinn. Ein abgeschnittenes Widerstandsbein hilft dem Lot zu fließen.
   - Verzinne die Akkupads unter dem XIAO dünn und flach.
   - XIAO aufsetzen, ausrichten, ein Randpad löten.
   - Von unten: Flussmittel in die Löcher **BAT+** und **BAT−**, mit Lötzinn füllen, bis es auf Pad und Wand fließt.
   - BAT+ und BAT− auf Kurzschluss prüfen (untereinander und gegen GND), dann die übrigen Randpads löten.

   **XIAO auf Stiftleisten:** zwei Drähte von BAT und GND (EXT-Leiste) zu den Akkupads des XIAO.
2. **Funkmodul:** M22S auf die inneren Pads, alle anderen auf die äußeren. Kapton-Band über die inneren Pads unter einem großen Modul (immer unter einem E22P: er hat Pads an der Unterseite). Nie zwei Module. Prüfe zuerst die [Leistungseinstellungen](../../firmware/README.de.md#leistungseinstellungen).
3. **Nur E22P-868 oder -915:** Pads „E22P 868/915“ vor dem Display verlöten.
4. **SMA:** Lötkolben mit 60 W oder mehr, oben und unten löten.
5. **OLED, Stiftleisten, JST:** OLED-Pins unten bündig kürzen (der Halter passt darüber).
6. **Akkuhalter** zuletzt.
7. **Prüfe** auf Kurzschluss zwischen 5V und GND sowie BAT und GND.
8. **Schiebeschalter:** links für nRF52840, rechts für ESP32-S3 und C3.
9. **Antenne vor der Stromversorgung.** Startet er mit einem neuen Akku nicht? Einmal USB anstecken.

## Akkupads prüfen

1. Ohne Spannung: kein Kurzschluss zwischen BAT und GND (EXT-Leiste).
2. Antenne dran, Akku rein, einmal USB anstecken, dann USB und 5V IN ab.
3. 3V3 an der EXT-Leiste ca. 3,3 V und der XIAO läuft: BAT+ ist gut.
4. Keine 3,3 V, aber Akkuspannung an BAT: Flussmittel und BAT+ nachlöten.
5. BAT− ist nicht messbar (auch über GND verbunden): mit einer Lupe prüfen.
