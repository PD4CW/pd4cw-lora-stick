#### **Nederlands** · [English](../remote.md) · [Deutsch](../de/remote.md)

# Beheer op afstand met PoE en een Raspberry Pi

> [!NOTE]
> Dit is een idee dat nog niet is getest.

Eén netwerkkabel naar de mast of zolder is genoeg. Een PoE-splitter voedt een Raspberry Pi en de stick. Via de Pi update je de firmware, lees je het log en reset je de stick, ook met de accu erin. Valt PoE uit, dan draait de stick door op de accu.

```mermaid
flowchart TD
    S[Netwerkkabel met PoE] --> P[PoE-splitter 5 V, 4 A]
    P -- 5 V en netwerk --> R[Raspberry Pi]
    P -- 5V IN --> L[LoRa Stick]
    R -- USB, alleen data --> L
    R -- GPIO naar RST --> L
```

- **PoE-splitter naar Pi:** 5 V, minstens 4 A (802.3at), met een netwerkstekker voor de Pi
- **PoE-splitter naar 5V IN:** voedt de stick en laadt de accu
- **Pi-USB naar XIAO, alleen data:** knip de 5 V-draad in de USB-kabel door, anders voeden de twee voedingen elkaar
- **Pi-GPIO naar EXT RST:** via 1 kΩ; vul eerst het RST-gat onder de XIAO met soldeer

## Kan de Pi de stick via USB voeden?

Piekstroom bij 5 V, in ampère:

| | M22S | 1 W | 2 W |
|---|---|---|---|
| Geen accu | 0,25 | 1,0 | 1,8 |
| Langzaam laden | 0,6 | 1,4 | 2,2 |
| Normaal laden | 1,25 | 2,0 | 2,8 |

Alle USB-poorten samen leveren 1,2 A op een Pi 4 en 1,6 A op een Pi 5 met een voeding van 5 A. Verbind voor langzaam laden de twee pads met het opschrift "slow charge" op de stick met soldeer. Dan werkt een M22S op beide, en een module van 1 W op een Pi 5. Een ESP32-C3 neemt tijdens het laden ongeveer 0,3 A meer, vanwege zijn eigen lader.

Levert de Pi genoeg, gebruik dan een gewone USB-kabel en laat 5V IN leeg. Voed de stick in alle andere gevallen via 5V IN.

## Reset

Laat de GPIO een ingang. Trek hem 0,2 s laag om te resetten, bijvoorbeeld met GPIO17:

```bash
pinctrl set 17 op dl; sleep 0.2; pinctrl set 17 ip pn
```

Stuur de pin nooit hoog.

## Update

- **ESP32-S3 en C3:** gebruik `esptool` via USB.
- **nRF52840:** reset twee keer snel achter elkaar. Het printje verschijnt dan als USB-schijf. Kopieer het `.uf2`-bestand erheen.
