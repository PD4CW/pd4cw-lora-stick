#### **Nederlands** · [English](../remote.md) · [Deutsch](../de/remote.md)

# Beheer op afstand met PoE en een Raspberry Pi

> [!NOTE]
> Getest op een Raspberry Pi 3B+ met PoE HAT: S3 met een 1 W-module aan één USB-kabel. De S3 wordt via USB bijgewerkt en gereset, een RST-draad is niet nodig.

Eén netwerkkabel naar de mast of zolder: een PoE-splitter voedt een Raspberry Pi en de stick. Via de Pi werk je bij, lees je het logboek en reset je de stick. Valt PoE uit, dan draait de stick door op zijn accu.

```mermaid
flowchart TD
    S[Netwerkkabel met PoE] --> P[PoE-splitter 5 V, 4 A]
    P -- 5 V en netwerk --> R[Raspberry Pi]
    P -- 5V IN --> L[LoRa Stick]
    R -- USB, alleen data --> L
    R -- GPIO naar RST --> L
```

- PoE-splitter: 5 V, minimaal 4 A (802.3at), met netwerkstekker voor de Pi
- USB-kabel Pi naar XIAO: alleen data (5 V-draad doorknippen)
- GPIO van de Pi naar EXT RST via 1 kΩ (eerst het RST-gaatje onder de XIAO met soldeer vullen)

**Voeding via de USB van de Pi?** Piekstroom op 5 V (A):

| | M22S | 1 W | 2 W |
|---|---|---|---|
| Zonder accu | 0,25 | 1,0 | 1,8 |
| Langzaam laden | 0,6 | 1,4 | 2,2 |
| Normaal laden | 1,25 | 2,0 | 2,8 |

Een Pi 4 levert 1,2 A over alle USB-poorten, een Pi 5 1,6 A (met 5 A-voeding). Met "slow charge" dicht werkt een M22S op beide en een 1 W-module op een Pi 5. Anders 5V IN gebruiken.

**Pi 3B+ via USB:** de USB valt uit boven 1,2 A. Een 1 W-module werkt alleen met wifi op laag vermogen of uit op de stick:
- in de app: Settings, WiFi TX Power, 2 dBm (getest; bijwerken met OTA blijft werken), of
- wifi uit: geen wifi-netwerk invullen in de app, of op de Pi `printf -- '--wifi off confirm\r\n' > /dev/ttyACM0`

Een 2 W-module altijd via 5V IN (draadjes van de 5V- en GND-pinnen van de Pi). Nog niet getest.

**Reset:** laat de GPIO een ingang, maak hem 0,2 s laag, nooit hoog sturen:

```bash
pinctrl set 17 op dl; sleep 0.2; pinctrl set 17 ip pn
```

**Bijwerken:** S3 en C3 met `esptool` over USB; nRF52840: twee keer snel resetten en het `.uf2`-bestand naar de schijf kopiëren.
