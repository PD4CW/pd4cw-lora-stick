#### [Nederlands](../nl/remote.md) · [English](../remote.md) · **Deutsch**

# Fernwartung mit PoE und einem Raspberry Pi

> [!NOTE]
> Dies ist eine Idee, die noch nicht getestet wurde.

Ein einziges Netzwerkkabel zum Mast oder Dachboden genügt. Ein PoE-Splitter versorgt einen Raspberry Pi und den Stick. Über den Pi aktualisierst du die Firmware, liest das Log und setzt den Stick zurück, auch mit eingesetztem Akku. Fällt PoE aus, läuft der Stick mit dem Akku weiter.

```mermaid
flowchart TD
    S[Netzwerkkabel mit PoE] --> P[PoE-Splitter 5 V, 4 A]
    P -- 5 V und Netzwerk --> R[Raspberry Pi]
    P -- 5V IN --> L[LoRa Stick]
    R -- USB, nur Daten --> L
    R -- GPIO an RST --> L
```

- **PoE-Splitter zum Pi:** 5 V, mindestens 4 A (802.3at), mit einem Netzwerkstecker für den Pi
- **PoE-Splitter zu 5V IN:** versorgt den Stick und lädt den Akku
- **Pi-USB zum XIAO, nur Daten:** trenne die 5-V-Ader im USB-Kabel auf, sonst speisen sich die beiden Versorgungen gegenseitig
- **Pi-GPIO an EXT RST:** über 1 kΩ; fülle zuvor das RST-Loch unter dem XIAO mit Lötzinn

## Kann der Pi den Stick über USB versorgen?

Spitzenstrom bei 5 V, in Ampere:

| | M22S | 1 W | 2 W |
|---|---|---|---|
| Kein Akku | 0,25 | 1,0 | 1,8 |
| Langsames Laden | 0,6 | 1,4 | 2,2 |
| Normales Laden | 1,25 | 2,0 | 2,8 |

Alle USB-Ports zusammen liefern 1,2 A bei einem Pi 4 und 1,6 A bei einem Pi 5 mit 5-A-Netzteil. Verbinde für langsames Laden die zwei mit „slow charge“ beschrifteten Pads am Stick mit Lötzinn. Dann funktioniert ein M22S an beiden, und ein 1-W-Modul an einem Pi 5. Ein ESP32-C3 nimmt beim Laden wegen seiner eigenen Ladeschaltung etwa 0,3 A mehr auf.

Liefert der Pi genug, nutze ein normales USB-Kabel und lass 5V IN frei. In allen anderen Fällen versorge den Stick über 5V IN.

## Reset

Lass den GPIO ein Eingang. Ziehe ihn für 0,2 s nach unten, um zurückzusetzen, zum Beispiel mit GPIO17:

```bash
pinctrl set 17 op dl; sleep 0.2; pinctrl set 17 ip pn
```

Treibe den Pin niemals nach oben.

## Update

- **ESP32-S3 und C3:** nutze `esptool` über USB.
- **nRF52840:** setze zweimal schnell hintereinander zurück. Die Platine erscheint dann als USB-Laufwerk. Kopiere die `.uf2`-Datei darauf.
