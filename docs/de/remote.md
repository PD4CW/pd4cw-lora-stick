#### [Nederlands](../nl/remote.md) · [English](../remote.md) · **Deutsch**

# Fernwartung mit PoE und einem Raspberry Pi

> [!NOTE]
> Eine Idee, noch nicht getestet.

Ein Netzwerkkabel zum Mast oder Dachboden: ein PoE-Splitter versorgt einen Raspberry Pi und den Stick. Über den Pi aktualisierst du, liest das Log und setzt den Stick zurück. Fällt PoE aus, läuft der Stick mit seinem Akku weiter.

```mermaid
flowchart TD
    S[Netzwerkkabel mit PoE] --> P[PoE-Splitter 5 V, 4 A]
    P -- 5 V und Netzwerk --> R[Raspberry Pi]
    P -- 5V IN --> L[LoRa Stick]
    R -- USB, nur Daten --> L
    R -- GPIO zu RST --> L
```

- PoE-Splitter: 5 V, mindestens 4 A (802.3at), mit Netzwerkstecker für den Pi
- USB-Kabel Pi zum XIAO: nur Daten (5-V-Ader durchtrennen)
- GPIO des Pi zu EXT RST über 1 kΩ (zuerst das RST-Loch unter dem XIAO mit Lötzinn füllen)

**Versorgung über den USB des Pi?** Spitzenstrom bei 5 V (A):

| | M22S | 1 W | 2 W |
|---|---|---|---|
| Ohne Akku | 0,25 | 1,0 | 1,8 |
| Langsam laden | 0,6 | 1,4 | 2,2 |
| Normal laden | 1,25 | 2,0 | 2,8 |

Ein Pi 4 liefert 1,2 A über alle USB-Ports, ein Pi 5 1,6 A (mit 5-A-Netzteil). Mit verlötetem „slow charge“ läuft ein M22S an beiden und ein 1-W-Modul an einem Pi 5. Sonst 5V IN verwenden.

**Reset:** GPIO als Eingang lassen, 0,2 s auf low ziehen, nie high treiben:

```bash
pinctrl set 17 op dl; sleep 0.2; pinctrl set 17 ip pn
```

**Aktualisieren:** S3 und C3 mit `esptool` über USB; nRF52840: zweimal schnell zurücksetzen und die `.uf2`-Datei auf das Laufwerk kopieren.
