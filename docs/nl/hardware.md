#### **Nederlands** · [English](../hardware.md) · [Deutsch](../de/hardware.md)

# Hardware

## Radiomodules

- **160 mW (M22S):** binnenste pads, draait op de 3,3 V van de XIAO, 0,12 A uit de accu bij zenden
- **1 W (M30S, E22P M30S):** buitenste pads, 5 V-boost, USB 5 V 2 A, 1,1 A uit de accu
- **2 W (M33S):** buitenste pads, 5 V 3 A op 5V IN of de accu, 2,1 A uit de accu

Vermogensinstellingen per module: zie [Firmware](../../firmware/README.nl.md#vermogensinstellingen).

**E22 of E22P?** Zelfde footprint, allebei 1 W. De E22P heeft een SAW-filter en ontvangstversterker: op een dakantenne bij DAB-zenders bleef hij stil, de E22 kreeg 11 dB extra ruis. De E22 is zuiniger (14 tegen 18 mA), goedkoper en breedbandiger. RF-rustige locatie: E22. Stedelijke of extra hoge locatie: E22P.

E22-900 dekt 868 en 915 MHz. E22-170 (150-170 MHz) past ook, maar vraagt eigen firmware-instellingen en meestal een machtiging.

## Pinout

| XIAO-pen | Functie |
|---|---|
| D0 | gebruikersknop, of accuspanning / 2 (schuifje) |
| D1 | DIO1 |
| D2 | NRST |
| D3 | BUSY |
| D4 | NSS |
| D5 | RXEN, via 1 kΩ |
| D6 / D7 | SDA / SCL |
| D8 / D9 / D10 | SCK / MISO / MOSI |

DIO2 schakelt TXEN. Een 2N7002 op DIO2 maakt RXEN laag tijdens zenden en 100 kΩ maakt hem anders hoog, zodat de radio ook ontvangt als de firmware D5 niet stuurt.

## Extra aansluitingen

- **Twee I2C-aansluitingen (GND, 3V3, SCL, SDA):** sensoren (BME280, INA219), klok of tweede scherm; bij de gps-versie voor de nRF52840 in plaats daarvan een gps
- De schermaansluiting is een derde I2C-aansluiting op dezelfde bus
- **EXT-header:** 5V (alleen USB of 5V IN), 3V3, GND, BAT (2,4-4,2 V), RST (naar GND = reset), DIO en CLK
  - DIO/CLK op de S3: GPIO41/40. Onze MeshCom: óf een 1-Wire-sensor op DIO (4,7 kΩ van DIO naar 3V3) óf een gps (TX van de gps op DIO, RX op CLK), zie [Firmware](../../firmware/README.nl.md#meshcom). Op de nRF52840: SWDIO/SWCLK; op de C3: niet gebruiken
  - RST, DIO en CLK werken pas als de vier gaatjes onder een platte XIAO met soldeer gevuld zijn, zie [Montage](build.md#montage)

## Voeding

- Eén accu tegelijk, minimaal 2000 mAh. Laden ca. 1 A, of ca. 0,3 A met de pads "slow charge" dicht.
- Beveiliging op elke accu-ingang; die schakelt af bij ca. 2,4 V en weer in zodra er USB of zon is.
- JST: pen 1 is plus (Adafruit/SparkFun), ook op het printje gedrukt.
- **5V IN:** max 5,5 V (5,25 V met USB aan een computer). USB-laders zijn prima; een kaal zonnepaneel, 9 V- of 12 V-adapter of autoaccu kan het printje beschadigen. Werkt ook zonder USB en accu.
- E22-900M33S: voeden via 5V IN of een lader, niet via een computerpoort.
- Valt USB weg bij het flashen met een ladende accu? Soldeer "slow charge" dicht of gebruik een hub met voeding.
- Meetpunten PWR (ingang boost) en 5V0 (radiovoeding) staan naast de onderdelen.
- M3-gaten liggen aan massa: in een metalen kast hebben wifi en bluetooth een antenne buiten nodig. Buitenantenne: overspanningsbeveiliging gebruiken.

Houd je aan de regels voor vermogen, zendtijd en frequentie in jouw land.

**Lege accu (berekend, niet gemeten):** de nRF52840 draait tot de beveiliging afslaat; met 1 W stopt het zenden bij ca. 2,5-2,8 V en blijft de stick ontvangen. ESP32-XIAO's kunnen in de laatste procenten resetten tijdens zenden.

## Schema

[![Schema](../../images/schematic.png)](../../hardware/schematic.pdf)

## Koper

![Koper](../../images/copper.png)
