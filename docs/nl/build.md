#### **Nederlands** · [English](../build.md) · [Deutsch](../de/build.md)

# Bouwhandleiding

## Welke XIAO en welke radio?

| Gebruik | XIAO | Radio |
|---|---|---|
| Accunode, langste looptijd | nRF52840 | E22-900M22S |
| MeshCore of Meshtastic, meer bereik | nRF52840 of S3 | E22-900M30S |
| MeshCom of LoRa APRS | ESP32-S3 of nRF52840 | E22-400M30S |
| Mast of dak, veel sterke zenders in de buurt | elke | E22P-433M30S |

- **nRF52840:** zuinigst. MeshCore, MeshCom; Meshtastic-radio werkt (scherm vraagt een eigen build).
- **ESP32-S3:** wifi, firmware voor alle drie de netwerken.
- **ESP32-C3:** goedkoopst, alleen MeshCore, geen scherm. (C6 past, maar heeft geen firmware.)

**Frequentie:** 433 MHz (E22-400, E22P-433) voor MeshCom en LoRa APRS, machtiging nodig · 868 MHz (E22-900, E22P-868) MeshCore/Meshtastic in Europa · 915 MHz (E22-900, E22P-915) Amerika en Australië.

**Vermogen:** M22S 160 mW (zuinigst, binnenste pads) · M30S 1 W (standaard) · M33S 2 W (via 5V IN; E22-900M33S nooit boven 9 dBm) · E22P M30S 1 W (SAW-filter, beste keus voor mast of dak; bij 868/915 de pads "E22P 868/915" dichtsolderen).

**Niet kopen:** E22-xxxT… (eigen processor, serieel), E22-xxxMM22S (andere pinout), E220 (andere chip).

## Onderdelen

Het printje komt met alle kleine onderdelen erop: [zelf bestellen](../../production/README.nl.md) of bij PD4CW. Prijzen per stuk incl. 21 % btw, zonder verzending (december 2026).

- **XIAO:** ESP32-S3 € 8,05, ESP32-C3 € 5,87, nRF52840 € 11,59
- **Ebyte-radio** (EBYTE Official Store, AliExpress): E22-400M22S € 5,49, E22-900M22S € 6,09, E22-400M30S € 6,49, E22-900M30S € 8,59, E22-400M33S / E22-900M33S € 14,19, E22P-433M30S / E22P-868M30S € 11,99
- **SMA:** Samtec SMA-J-P-H-ST-EM1 € 2,84
- **Optioneel:** houder Eagle 12BHC217S-GR € 3,99 (of Keystone 1122 € 8,23), cel BAK N21700CG-50E € 2,49 (NKON), 0,96" I2C-OLED GND-VCC-SCL-SDA ca. € 3, pinrijen 2,54 mm 2× 1x4 + 1× 1x7 € 0,83, JST B2B-PH-K-S € 0,13

Basisstick (S3, E22-900M30S, SMA) zonder printje ca. € 19; met accu, houder, scherm en connectoren ca. € 30.

## Montage

Gebruik goede flux en goed soldeer.

1. **XIAO, plat**
   - Optioneel, voor RST, DIO of CLK op de EXT-header (bijvoorbeeld een gps): vul ook de vier kleine gaten onder de XIAO (RST, DIO, CLK, GND) met soldeer, vanaf de onderkant. Een afgeknipt weerstandspootje helpt het soldeer vloeien.
   - Vertin de accupads onder de XIAO dun en plat.
   - Plaats en lijn de XIAO uit, soldeer één randpad.
   - Aan de onderkant: flux in de gaten **BAT+** en **BAT−**, vullen met soldeer tot het op pad en wand vloeit.
   - Controleer BAT+ en BAT− op kortsluiting (onderling en met GND), soldeer dan de overige randpads.

   **XIAO op pootjes:** twee draden van BAT en GND (EXT-header) naar de accupads van de XIAO.
2. **Radio:** M22S op de binnenste pads, alle andere op de buitenste pads. Kaptontape over de binnenste pads onder een grote module (altijd onder een E22P: die heeft pads aan de onderkant). Nooit twee modules. Controleer eerst de [vermogensinstellingen](../../firmware/README.nl.md#vermogensinstellingen).
3. **Alleen E22P-868 of -915:** pads "E22P 868/915" dichtsolderen vóór het scherm.
4. **SMA:** soldeerbout van 60 W of meer, boven en onder solderen.
5. **OLED, pinrijen, JST:** OLED-pootjes aan de onderkant vlak afknippen (de houder past erover).
6. **Accuhouder** als laatste.
7. **Controleer** op kortsluiting tussen 5V en GND, en BAT en GND.
8. **Schuifje:** links voor nRF52840, rechts voor ESP32-S3 en C3.
9. **Antenne vóór de voeding.** Start hij niet op een nieuwe accu? Steek één keer USB in.

## De accupads controleren

1. Zonder voeding: geen kortsluiting tussen BAT en GND (EXT-header).
2. Antenne erop, accu erin, één keer USB erin, dan USB en 5V IN eruit.
3. 3V3 op de EXT-header ca. 3,3 V en de XIAO draait: BAT+ is goed.
4. Geen 3,3 V maar wel accuspanning op BAT: flux en BAT+ opnieuw verwarmen.
5. BAT− is niet te meten (ook via GND verbonden): controleer met een loep.
