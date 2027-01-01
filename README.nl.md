#### **Nederlands** · [English](README.md) · [Deutsch](README.de.md)

# PD4CW LoRa Stick

Een doe-het-zelf-node voor **MeshCore**, **Meshtastic** en **MeshCom**. Het printje komt met lader, accubeveiliging, voeding voor de radio en alle andere kleine onderdelen al gemonteerd. Jij voegt een XIAO-processor, een Ebyte-radio en een antenneconnector toe.

![PD4CW LoRa Stick](images/banner.png)

Het idee begon met de [Ikoka Stick van ndoo](https://github.com/ndoo/ikoka-stick-meshtastic-device). Onderweg zijn de radio-indeling, de voeding, de lader en de accubeveiliging allemaal opnieuw ontworpen, en het werd een eigen project.

> **Status: v1.0 wordt geproduceerd.** Het ontwerp doorstaat alle design rule checks, maar nu bestellen is op eigen risico. Zodra de printjes alle tests doorstaan, zijn ze ook bij PD4CW te krijgen.

## Eén printje, drie netwerken

**[MeshCore](https://meshcore.io)**<br>
Tekstberichten via vaste repeaters. Je eigen node herhaalt niet, zodat het kanaal rustig blijft. Gebruik hem als companion voor je telefoon, als repeater of als room server.<br>
*nRF52840, ESP32-S3 en ESP32-C3*

**[Meshtastic](https://meshtastic.org)**<br>
Het bekendste mesh. Berichten, posities en sensordata, en elke node helpt ze door te geven.<br>
*nRF52840 en ESP32-S3*

**[MeshCom](https://icssw.org/en/meshcom/)**<br>
Voor gelicentieerde radioamateurs. Berichten, posities en weergegevens onder je eigen roepletters, met gateways via HAMNET of internet. Gps en 1-Wire-temperatuur zijn mogelijk.<br>
*ESP32-S3 en nRF52840*

Het netwerk is alleen een kwestie van firmware. Flash een andere firmware en dezelfde stick doet mee aan een ander mesh op zijn band. Wat nu werkt, staat onder [Firmware](firmware/README.nl.md). MeshCore: [flasher](https://flasher.meshcore.io). MeshCom: [installeren vanuit de browser](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=nl).

## LoRa APRS

Twee manieren om op de [APRS](https://aprs.fi)-kaart te komen, beide voor gelicentieerde radioamateurs:

- **Via MeshCom:** MeshCom gebruikt het APRS-protocol en zijn server geeft je positie door aan aprs.fi. Met een BME280-sensor en wifi kan de stick ook als weerstation melden.
- **Direct LoRa APRS op 433,775 MHz:** de opensource [iGate en digipeater](https://github.com/richonguzman/LoRa_APRS_iGate) en [tracker](https://github.com/richonguzman/LoRa_APRS_Tracker) van CA2RXU ondersteunen de E22-400M30S al. Ze hebben een klein pinbestand voor dit printje nodig, dat nog niet is meegeleverd. Gebruik een ESP32-S3; de tracker heeft ook een gps op de DIO- en CLK-pennen nodig.

## Meer ideeën

Deze projecten ondersteunen dezelfde processor en radiochip. Ze zijn niet getest op dit printje.

- **[TinyGS](https://tinygs.com):** ontvang LoRa-satellieten en deel de gegevens. De pennen stel je in met een sjabloon, zonder firmware te bouwen. ESP32-S3 met een 433 MHz-module.
- **Meshtastic met gps:** XIAO nRF52840 met een gps-module op D6/D7 (de I2C-pennen). Het scherm en I2C-sensoren kunnen dan niet gebruikt worden. Vraagt een kleine aanpassing van het pinbestand.
- **[RNode](https://github.com/markqvist/RNode_Firmware) voor [Reticulum](https://reticulum.network):** een versleuteld netwerk dat ook over LoRa loopt. ESP32-S3; de RNode-firmware heeft een boarddefinitie voor deze pennen nodig.

## Wat er al op het printje zit

Deze onderdelen zitten er al op. Alleen de XIAO, de radio en de SMA-connector moet je zelf solderen.

**Voeding**

- **TP4056-lader:** ca. 1 A, laadt een accu van 5000 mAh in ongeveer 6 uur. Een XIAO ESP32-S3 alleen zou ongeveer 55 uur nodig hebben.
- **Laad-led:** rood "CHG" brandt zolang de accu laadt.
- **Langzaam laden (2N7002):** verbind twee pads met soldeer om met 0,3 A te laden, voor een kleine accu of een zwakke USB-poort.
- **USB- en accuschakelaar (AO3401A, SS34):** schakelt zelf over. De node blijft draaien bij een stroomuitval.
- **Boostconverter (MT3608, spoel van 6 A):** een vaste 5 V voor de radio's van 1 W en 2 W, tot een bijna lege accu (ongeveer 2,5 tot 2,8 V rustspanning voor 1 W). Voor 2 W gebruik je 5V IN (5 V, 3 A) of de accu.
- **Meetpunten:** PWR en 5V0 staan naast de onderdelen waar je op meet.
- **Zeven condensatoren van 47 µF:** leveren de stroompieken als de radio zendt.
- **5 V-ingang (SS34):** voor een aparte voeding, zoals een PoE-splitter of een zonnepaneel met een 5 V-regelaar (geen kaal paneel). De radio van 160 mW draait op de 3,3 V van de XIAO.

**Beveiliging**

- **Twee XySemi XB5606AJ op het printje** (een aparte chip voor de houder en voor de JST/draad-ingang): beveiliging tegen overladen, te diep ontladen, overstroom en kortsluiting. Na een diepe ontlading steek je één keer USB in om hem wakker te maken. Ze slaan af bij 2,4 V, 4,3 V, 9 A of kortsluiting.
- **Omgekeerde polariteit (AO3401A):** accu verkeerd om aangesloten? Er gebeurt niets.

**Radio en bediening**

- **50 Ω-antennelijn:** vrij van de radiomodule en omgeven door massa, tot aan de SMA-connector.
- **Automatische ontvangstschakelaar (2N7002):** de radio schakelt zelf over op ontvangen als hij stopt met zenden. Firmware die alleen DIO2 gebruikt werkt ook; met MeshCore, Meshtastic en MeshCom verandert er niets.
- **Schuifschakelaar en knop:** een knop voor de nRF52840, of accuspanning meten voor de ESP32-S3 en C3.

![Wat zit waar op het printje: bovenkant](images/overview-nl.png)

## Kies je onderdelen

- **Processor:** Seeed XIAO ESP32-S3, ESP32-C3 of nRF52840
- **Radio:** Ebyte E22 M22S (160 mW), M30S (1 W), M33S (2 W) of E22P M30S (1 W), voor 433, 868 of 915 MHz
- **Accu:** 21700-cel in een houder, of een accu op JST-PH (2,0 mm) of draden
- **Extra's:** 0,96" OLED, twee I2C-aansluitingen en een uitbreidingsheader

**E22 of E22P?** Allebei 1 W op dezelfde pads. De E22P heeft een SAW-filter en ontvangstversterker: op een dakantenne bij DAB-zenders bleef hij stil, de E22 kreeg 11 dB extra ruis. De E22 is zuiniger, goedkoper en breedbandiger. RF-rustige locatie: E22. Stedelijke of extra hoge locatie: E22P.

Welke XIAO en welke radio voor jouw netwerk: zie de [snelle keuze](docs/nl/build.md#welke-xiao-en-welke-radio).

Het printje meet 36 × 116 mm en heeft vier M3-gaten die met massa verbonden zijn.

> [!CAUTION]
> **E22-900M33S (868/915 MHz, 2 W): gebruik nooit standaardfirmware op een ESP32-S3 of C3.** Hij zendt met 22 dBm vanaf de allereerste start. De limiet voor deze module is **9 dBm**. Zie [vermogensinstellingen](firmware/README.nl.md#vermogensinstellingen).

![Versies](images/versions.png)

## Accuduur

Dagen op één accu van 5000 mAh, geschat, scherm uit. Rustig mesh: 1% zendtijd. Druk mesh: 5%.

| | Rustig | Druk |
|---|---|---|
| **nRF + 160 mW** | **22** | **15** |
| nRF + 1 W | 4,5 | 2,3 |
| nRF + 2 W | 4 | 1,5 |
| S3 + 1 W | 2,5 | 1,6 |

## Bouw er zelf een

1. [Bestel het printje](production/README.nl.md): bestanden en instellingen
2. [Koop de onderdelen en soldeer](docs/nl/build.md): boodschappenlijst en stappen
3. [Flash de firmware](firmware/README.nl.md): wat werkt op welke processor, en de juiste vermogensinstelling

Meer informatie:

- [Hardware](docs/nl/hardware.md): modules, pinout, voeding en grenzen
- [Beheer op afstand](docs/nl/remote.md): PoE, updates en reset met een Raspberry Pi
- [Schema (pdf)](hardware/schematic.pdf) en [KiCad 10-bestanden](hardware)

Vragen of ideeën? Open een [issue](https://github.com/PD4CW/pd4cw-lora-stick/issues).

![Onderkant](images/bottom.png)

## Licentie

© PD4CW, [CC BY-NC-SA 4.0](LICENSE).

- **Toegestaan:** printjes voor jezelf laten maken, het ontwerp aanpassen en delen met vermelding van PD4CW onder dezelfde licentie.
- **Niet toegestaan zonder toestemming:** printjes verkopen of het ontwerp commercieel gebruiken.

De firmwarevarianten houden de licentie van hun eigen project: [MeshCom](firmware/meshcom/LICENSE) (MIT) en Meshtastic (GPL-3.0). De JLCPCB-ontwerpregels komen van [kicad-druid](hardware/LICENSE-kicad-druid.txt) (MIT).
