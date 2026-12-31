#### **Nederlands** · [English](../hardware.md) · [Deutsch](../de/hardware.md)

# Hardware

## Radiomodules

Vermogensinstelling in dBm: voor het volle vermogen, en het maximum.

| Module | Vol | Max |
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

De 1 W-modules (M30S, E22P) zijn in onze firmware begrensd op 18 dBm: meer geeft nauwelijks extra vermogen, alleen meer stroom en warmte. De app kan niet hoger.

- **160 mW (M22S):** binnenste pads, USB 5 V 2 A, 0,12 A uit de accu tijdens zenden
- **1 W (M30S):** buitenste pads, USB 5 V 2 A, 1,1 A uit de accu
- **2 W (M33S):** buitenste pads, 5 V 3 A op 5V IN of de accu, 2,1 A uit de accu

De instellingen komen uit de vermogensgrafieken in de Ebyte-handleidingen: [E22](https://www.cdebyte.com/pdf-down.aspx?id=4216) en [E22P](https://www.cdebyte.com/pdf-down.aspx?id=4270). De limiet van 9 dBm staat daar vermeld. Voor de E22-400M33S is het maximum de hoogste waarde in de grafiek. De grafiek van de E22P-433 stopt bij 12 (1 W); wij staan 15 toe: gemeten ongeveer 1,7 dB meer (ca. 1,15 W), daar zit hij vol.

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): gebruik nooit standaardfirmware op een ESP32-S3 of C3.** Hij zendt met 22 dBm vanaf de allereerste start. De limiet voor deze module is **9 dBm**. Zie [vermogensinstellingen](../../firmware/README.nl.md#vermogensinstellingen).

### E22 of E22P?

Beide geven 1 W met dezelfde footprint. De E22P heeft een extra ontvangstversterker en bescherming tegen statische ontlading (nog niet getest). De E22 gebruikt minder stroom bij ontvangen (14 in plaats van 18 mA), is goedkoper en dekt een bredere band. De E22P dekt alleen 429-440, 863-873 of 902-928 MHz. Voor de meeste sticks is de E22 de betere keuze.

De E22-900-modules dekken zowel 868 als 915 MHz. De E22-170-modules (150-170 MHz) hebben dezelfde footprint, maar hebben eigen firmware-instellingen nodig en in de meeste landen een vergunning.

## Pinout

| XIAO-pin | Functie |
|---|---|
| D0 | gebruikersknop, of accuspanning gedeeld door 2 |
| D1 | DIO1 |
| D2 | NRST |
| D3 | BUSY |
| D4 | NSS |
| D5 | RXEN, via 1 kΩ |
| D6 / D7 | SDA / SCL |
| D8 / D9 / D10 | SCK / MISO / MOSI |

DIO2 van de radio schakelt TXEN. De schuifschakelaar kiest de functie van D0.

**Automatische ontvangstschakelaar:** een 2N7002 op DIO2 trekt RXEN laag terwijl de radio zendt, en 100 kΩ trekt hem anders hoog. De radio ontvangt dus ook als D5 niet wordt aangestuurd, bijvoorbeeld door firmware die alleen DIO2 gebruikt. Stuurt de firmware D5 aan, zoals MeshCore, Meshtastic en MeshCom doen, dan wint D5 altijd en verandert er niets.

## Extra aansluitingen

**Twee I2C-aansluitingen (GND, 3V3, SCL, SDA)**<br>
Sensoren zoals een BME280 of INA219, een klokmodule of een tweede scherm. Meerdere tegelijk, elk met een eigen adres.

**EXT-header**

- **5V:** 5 V van USB of 5V IN; niet beschikbaar op accu
- **3V3 en GND:** voeding voor een kleine module, zoals een gps
- **BAT:** accuspanning (ongeveer 2,4 tot 4,2 V), voor een accumeter
- **RST:** resetknop op de behuizing, kort verbinden met GND
- **DIO en CLK**
  - ESP32-S3: twee vrije pennen (GPIO41 en GPIO40) voor een gps of schakelaar, in te stellen in je eigen firmware
  - nRF52840: programmeerpoort (SWDIO, SWCLK) om een kapotte bootloader te herstellen
  - ESP32-C3: niet gebruiken, gedeeld met de radio

**RST, DIO en CLK zijn nog niet verbonden.** Ze werken pas nadat je de vier kleine gaten onder de XIAO (RST, DIO, CLK en een extra GND) met soldeer hebt gevuld. Dit vraagt een platte XIAO en gaat het makkelijkst tijdens het bouwen, zie [Bouwen](build.md). Meet daarna met een multimeter dat elke EXT-pen verbonden is met zijn XIAO-pad en dat er geen kortsluiting met GND is.

## Voeding

- Gebruik één accu tegelijk, minstens 2000 mAh.
- Laden: ongeveer 1 A, plus de lader op de XIAO zelf. Verbind de twee pads met het opschrift "slow charge" met soldeer voor ongeveer 0,3 A: voor een kleine accu of een zwakke voeding.
- Rode "CHG"-led: aan tijdens het laden, uit als de accu vol is. Hij gebruikt alleen stroom van USB.
- Meetpunten: meet op de onderdelen met het opschrift PWR (boost-ingang) en 5V0 (radiovoeding).
- Elke accu-ingang heeft bescherming tegen te diep ontladen, overladen, overstroom, kortsluiting en omgekeerde polariteit.
- JST: pin 1 is plus, zoals Adafruit en SparkFun het doen. De polariteit staat ook op het printje.
- 5V IN: maximaal 5,5 V; maximaal 5,25 V zolang USB ook op een computer is aangesloten. Gewone USB-laders geven 5 V en zijn prima. Een kaal zonnepaneel (vaak 6 tot 8 V of meer in de zon), een 9 V- of 12 V-adapter of een autoaccu kan het printje beschadigen: gebruik een paneel met een 5 V-regelaar of een USB-zonnelader. De stick werkt ook op 5V IN alleen, zonder USB en zonder accu.
- De M22S van 160 mW draait op de 3,3 V van de XIAO, nooit op de 5 V-boost. De radio's van 1 W en 2 W draaien op de boost.
- E22-900M33S (2 W): voed hem via 5V IN of een lader. Een USB-poort van een computer of een bijna lege accu kan niet genoeg leveren.
- Flashen op een computer terwijl de accu laadt: als de computer de USB-verbinding verbreekt, verbind dan "slow charge" of gebruik een USB-hub met eigen voeding.
- De M3-gaten zijn met massa verbonden. In een metalen behuizing hebben wifi en Bluetooth een antenne buiten de kast nodig.
- Buitenantenne: gebruik een overspanningsbeveiliging in de kabel.

Volg de regels voor vermogen, duty cycle en frequentie in jouw land.

## Lege accu en zon

Berekend uit datasheets en de code van de standaardfirmware, nog niet gemeten.

- De beveiliging koppelt de cel los bij ongeveer 2,4 V en schakelt hem vanzelf weer in zodra een lader of zonnepaneel (5 V, 2 A) is aangesloten. Je hoeft niets los te halen.
- De standaardfirmware van MeshCore en MeshCom doet niets bijzonders bij een lage accu. De **nRF52840** blijft draaien tot de beveiliging loskoppelt (brownout 1,6 V, accu afgesneden bij 2,4 V). Met een radio van 1 W stopt het zenden iets eerder (ongeveer 2,5 tot 2,8 V rustspanning van de cel); de stick blijft ontvangen.
- De **ESP32-XIAO's (S3, C3)** kunnen herhaaldelijk resetten tijdens het zenden in de laatste procenten (brownout ongeveer 2,4 tot 2,5 V), tot de beveiliging loskoppelt.
- Een diep ontladen cel laadt eerst langzaam (ongeveer 0,1 A onder 2,9 V).
- De laatste procenten van een cel van 5000 mAh: ongeveer 16 % over bij 3,3 V, 9 % bij 3,1 V (de M22S wordt zwakker), 6 tot 4 % bij 3,0 tot 2,9 V (ESP32 reset tijdens zenden), 2 % bij 2,8 V (de boost kan geen 1 W meer leveren op een oude of koude cel).

## Schema

[![Schema](../../images/schematic.png)](../../hardware/schematic.pdf)

## Koper

![Koper](../../images/copper.png)
