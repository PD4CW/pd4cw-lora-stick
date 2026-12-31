#### **Nederlands** · [English](../build.md) · [Deutsch](../de/build.md)

# Bouwhandleiding

## Welke XIAO en welke radio?

### Snelle keuze

| Gebruik | XIAO | Radio |
|---|---|---|
| Accunode, langste levensduur | nRF52840 | E22-900M22S |
| MeshCore of Meshtastic, meer bereik | nRF52840 of S3 | E22-900M30S |
| MeshCom of LoRa APRS | ESP32-S3 | E22-400M30S |

### XIAO

- **nRF52840:** gebruikt het minste stroom: ongeveer 2 weken op één accu van 5000 mAh met een M22S. MeshCore direct te flashen. Meshtastic werkt; voor het scherm is een build nodig. Geen MeshCom.
- **ESP32-S3:** wifi, en de enige met firmware voor alle drie de netwerken. MeshCore direct te flashen; Meshtastic- en MeshCom-varianten in deze repository. Kies deze voor MeshCom.
- **ESP32-C3:** de goedkoopste. Alleen MeshCore, zonder scherm.
- **ESP32-C6:** past, maar er is geen firmware voor.

Andere combinaties werken misschien met je eigen firmware, maar worden hier niet ondersteund. Zie [firmware](../../firmware/README.nl.md).

### Radio: frequentie

- **433 MHz (E22-400, E22P-433):** MeshCom en LoRa APRS (433,775 MHz). Zendmachtiging voor radioamateurs nodig.
- **868 MHz (E22-900, E22P-868):** MeshCore en Meshtastic in Europa.
- **915 MHz (E22-900, E22P-915):** MeshCore en Meshtastic in Amerika en Australië.

### Radio: vermogen

- **M22S, 160 mW:** laagste stroomverbruik; binnenste pads, gevoed vanuit de XIAO.
- **M30S, 1 W:** de standaardkeuze.
- **M33S, 2 W:** meeste bereik; gebruik 5V IN. Voor de E22-900M33S: nooit boven de instelling van 9 dBm (zie hieronder).
- **E22P M30S, 1 W:** extra ontvangstversterker en bescherming tegen statische ontlading, smallere band. Nog niet getest. Verbind bij 868 en 915 MHz de pads "E22P 868/915".

### Niet kopen

- **E22-xxxT…** (bijvoorbeeld E22-900T30S): een module met een eigen processor en een seriële interface
- **E22-xxxMM22S:** een kleinere module met een andere pinout
- **E220-…:** een andere LoRa-chip (LLCC68)

## Onderdelen

Het printje komt met alle kleine onderdelen gemonteerd: [bestel het zelf](../../production/README.nl.md), of haal er een bij PD4CW. De volgende onderdelen voeg je zelf toe. Prijzen zijn per stuk, inclusief 21% btw, zonder verzendkosten (december 2026).

- **Processor:** XIAO ESP32-S3 (€ 8,05), ESP32-C3 (€ 5,87) of nRF52840 (€ 11,59)
- **Radio:** één Ebyte-module, zie [welke radio](#welke-xiao-en-welke-radio). EBYTE Official Store op AliExpress, december 2026:
  - E22-400M22S € 5,49, E22-900M22S € 6,09 (160 mW)
  - E22-400M30S € 6,49, E22-900M30S € 8,59 (1 W)
  - E22-400M33S € 14,19, E22-900M33S € 14,19 (2 W)
  - E22P-433M30S € 11,99, E22P-868M30S € 11,99 (1 W)
- **SMA-connector:** Samtec SMA-J-P-H-ST-EM1 (€ 2,84)

Optioneel:

- **Accuhouder:** Eagle 12BHC217S-GR (€ 3,99)
- **Cel:** BAK N21700CG-50E, 5000 mAh, van NKON (€ 2,49)
- **Scherm:** 0,96" I2C OLED, pinvolgorde GND-VCC-SCL-SDA (ca. € 3)
- **Headers:** 2,54 mm, 2 × 1x4 en 1 × 1x7 (€ 0,83)
- **Accuconnector:** JST B2B-PH-K-S (€ 0,13)

Zonder printje kost een basisstick (S3, E22-900M30S, SMA) ca. € 19. Met accu, houder, scherm en connectors is dat ca. € 30.

### 21700-houders die passen

- **Eagle 12BHC217S-GR** (€ 3,99): past zo
- **Keystone 1122** (€ 8,23): past zo

## Montage

Gebruik goede flux en goed soldeer.

1. **XIAO, plat**

   (OPTIONEEL: **RST, DIO of CLK nodig op de EXT-header (bijvoorbeeld voor een GPS)?** Vul de vier kleine gaten onder de XIAO (RST, DIO, CLK en een extra GND) met soldeer, op dezelfde manier als de accupads. Ze hebben geen pad aan de bovenkant van het printje, dus zonder soldeer is er geen verbinding. Soldeer ze vanaf de onderkant van de stick (een afgeknipt weerstandspootje in het gat helpt het soldeer vloeien). Controleer met een multimeter dat elke EXT-pen verbonden is met zijn XIAO-pad en dat er geen kortsluiting met GND is.)
   - Vertin de accupads onder de XIAO dun en plat, met flux.
   - Plaats de XIAO op het printje, lijn hem uit en soldeer één randpad aan de bovenkant.
   - Controleer de positie, ook van de accupads door de gaten aan de onderkant.
   - Draai het printje om, doe flux in de gaten **BAT+** en **BAT−** en vul ze met soldeer. Houd de punt tegen de pad en de wand van het gat tot het soldeer goed vloeit. Werk het vlak af.
   - Controleer dat BAT+ en BAT− geen kortsluiting hebben met elkaar of met GND, en soldeer dan de overige randpads.

   **XIAO, op pootjes:** voor accugebruik voeg je twee draden toe van BAT en GND op de EXT-header naar de accupads van de XIAO.
2. **Radio:** de M22S komt op de binnenste pads, alle andere modules op de buitenste pads. Plak Kapton-tape over de binnenste pads voordat je een grote module plaatst. Monteer nooit twee modules.
   Controleer eerst de [vermogensinstellingen](../../firmware/README.nl.md#vermogensinstellingen), vooral bij een **E22-900M33S**.
3. **Alleen voor een E22P-868 of E22P-915:** verbind de twee pads met het opschrift "E22P 868/915" met soldeer, voordat je het scherm plaatst. Laat ze open voor alle andere modules.
4. **SMA:** gebruik een soldeerbout van 60 W of meer en soldeer boven en onder.
5. **OLED, headers en JST:** knip de pootjes van de OLED aan de onderkant af, zodat de accuhouder erover past.
6. **Accuhouder:** plaats die als laatste.
7. **Controleer** op kortsluiting tussen 5V en GND, en tussen BAT en GND.
8. **Schuifschakelaar:** links voor nRF52840, rechts voor ESP32-S3 en C3.
9. **Sluit de antenne aan vóór de voeding.** Start het printje niet op een nieuwe accu, steek dan één keer USB in.

## De accupads van de XIAO controleren

1. Zonder voeding: meet tussen BAT en GND op de EXT-header. Er mag geen kortsluiting zijn.
2. Plaats de antenne, sluit de accu aan en steek één keer USB in. Haal daarna USB en 5V IN eraf.
3. Meet tussen 3V3 en GND op de EXT-header. Is dat ongeveer 3,3 V en draait de XIAO, dan is BAT+ goed: op accu is dit zijn enige voeding.
4. Geen 3,3 V, maar wel accuspanning op BAT? Voeg flux toe aan BAT+ en verhit het gat opnieuw.
5. BAT− kun je zo niet meten, omdat het ook via het GND-randpad verbonden is. Controleer het met een loep: het soldeer moet soepel op de XIAO-pad en de wand van het gat vloeien.
