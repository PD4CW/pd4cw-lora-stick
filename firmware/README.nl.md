#### **Nederlands** · [English](README.md) · [Deutsch](README.de.md)

# Firmware

**MeshCore**

- nRF52840: direct te flashen
- ESP32-S3 en C3: direct te flashen, maar niet voor een E22-900M33S

**Meshtastic**

- nRF52840: de radio werkt met standaardfirmware, voor het scherm is een build nodig
- ESP32-S3: variant in deze repository
- ESP32-C3: niet beschikbaar

**MeshCom**

- ESP32-S3: [installeren vanuit de browser](https://pd4cw.github.io/pd4cw-lora-stick/flash/) (nu de E22-400M30S, andere modules volgen)
- nRF52840 en ESP32-C3: niet beschikbaar

## Vermogensinstellingen

> [!CAUTION]
> **Het maximum voor een E22-900M33S is 9 dBm. Standaardfirmware voor de ESP32-S3 en C3 gebruikt 22 dBm en kan de module vernietigen.**

De vermogensinstelling stuurt alleen de radiochip aan. De versterker in de module doet de rest: in een E22-900M33S maakt hij van 8 dBm (6 mW) 33 dBm (2 W). Bij 22 dBm krijgt de versterker 20 keer meer dan bij de limiet van 9 dBm. De module heeft geen processor, dus hij kan dit niet corrigeren.

| Module | Instellen op |
|---|---|
| E22-400M22S, E22-900M22S | 22 |
| E22-400M30S | 18 |
| E22-900M30S | 20 |
| E22P-433M30S | 12 |
| E22P-868M30S | 10 |
| E22P-915M30S | 13 |
| E22-400M33S | 21 |
| **E22-900M33S** | **8, nooit boven 9** |

- **M22S:** standaardfirmware is goed.
- **M30S:** verlaag het vermogen in de app. Een hogere waarde kan het signaal vervormen.
- **E22P-868 en 915:** verlaag het vermogen in de app. Dit geeft 1 W; bij 22 dBm geven ze ongeveer 1,6 en 1,4 W.
- **E22P-433 en E22-400M33S:** bouw de firmware met deze waarde. Ebyte geeft geen waarden daarboven.
- **E22-900M33S:** bouw met 8 of gebruik een versie met 33 dBm.

### Bouwen met een andere vermogensinstelling

- **nRF52840, MeshCore:** flash de `ikoka_stick_nrf` 33 dBm-versie voor een E22-900M33S. Voor andere modules wijzig je `LORA_TX_POWER` in `variants/ikoka_stick_nrf/platformio.ini`.
- **ESP32-S3, MeshCore:** wijzig `LORA_TX_POWER=22` in `variants/xiao_s3/platformio.ini`.
- **ESP32-C3, MeshCore:** dezelfde wijziging in `variants/xiao_c3/platformio.ini`.
- **nRF52840, Meshtastic, E22-900M33S:** bouw `seeed_xiao_nrf52840_e22_900m33s`.
- **ESP32-S3, Meshtastic, E22-900M33S:** bouw de omgeving `-33dbm` uit deze repository.
- **ESP32-S3, MeshCom:** de [browser-installer](https://pd4cw.github.io/pd4cw-lora-stick/flash/) heeft de E22-400M30S met de juiste instelling; andere modules volgen.

Wis vóór het plaatsen van de module het hele flashgeheugen, flash de firmware en controleer de vermogensinstelling. Een oude instelling kan een gewone update overleven.

## MeshCore

Download van de [MeshCore-flasher](https://flasher.meshcore.io) of de [releases](https://github.com/meshcore-dev/MeshCore/releases). Kies `companion_radio_ble` voor gebruik met je telefoon, `repeater` of `room_server`.

- **nRF52840:** `ikoka_stick_nrf_22dbm` (M22S), `_30dbm` (M30S) of `_33dbm` (E22-900M33S)
- **ESP32-S3:** `Xiao_S3`. Dit is niet hetzelfde als `Xiao_S3_WIO`.
- **ESP32-C3:** `Xiao_C3`

Het scherm werkt op de nRF52840 en, in de companion-versie, op de ESP32-S3. De ESP32-C3-versie gebruikt het niet.

## Meshtastic

- **nRF52840:** de versie Seeed XIAO nRF52840 Kit laat de radio draaien met een M22S of M30S. Bouw de versie `kit_i2c` voor het scherm en de knop.
- **ESP32-S3:** kopieer [pd4cw-lora-stick-s3](meshtastic/pd4cw-lora-stick-s3) naar `variants/esp32s3/diy/`. Gebruik de standaardomgeving voor de M22S of `-30dbm` voor de M30S. Nog niet gecompileerd of getest.

## MeshCom

- **ESP32-S3, installeren:** open [de installer](https://pd4cw.github.io/pd4cw-lora-stick/flash/), sluit de XIAO aan met USB-C, kies je module en klik op Install. Vink de eerste keer Erase device aan. Dit kan alleen in Chrome, Edge of Opera op een computer (niet Firefox of Safari). Zet het schuifje op de stick naar rechts ("S3/C3>") voor de accumeting. Geen poort? Houd het kleine knopje B (BOOT) op de XIAO zelf ingedrukt, niet de knop op de stick, terwijl je USB insteekt; R ernaast is reset. Band en een veilig vermogen staan per module goed: hij start op vol vermogen en de app kan niet boven het Ebyte-maximum (18 dBm voor de 1 W-modules: meer geeft nauwelijks extra vermogen). Tot nu toe getest: zenden en ontvangen met de E22-400M30S (S3) en de E22-400M22S (nRF52840); accumeting nRF52840; laden nog niet. Zet in de app Auto reconnect aan (tabblad Connect).
- **Zelf bouwen:** clone [MeshCom-Firmware](https://github.com/icssw-org/MeshCom-Firmware) (tak `dev`), pas [meshcom-core.patch](meshcom/meshcom-core.patch) toe met `git apply`, kopieer [PD4CW-LoRa-Stick-S3](meshcom/PD4CW-LoRa-Stick-S3) naar `variants/` en bouw `PD4CW-LoRa-Stick-S3-<module>`, bijvoorbeeld `PD4CW-LoRa-Stick-S3-E22-400M30S`. De E22P-versies heten `PD4CW-Stick-S3-<module>` (MeshCom staat maximaal 31 tekens toe), bijvoorbeeld `PD4CW-Stick-S3-E22P-433M30S`.
- **Waarom de patch:** op dit printje stuurt DIO2 de TXEN van de module. MeshCom gebruikt DIO2 alleen bij twee andere bordjes als RF-schakelaar, en zijn lichte slaap verwacht een processorpen voor TXEN. De patch voegt beide toe, alleen voor dit printje. Alle MeshCom-functies blijven, ook de lichte slaap. De patch repareert ook een schrijffout die het RX boost-commando verborg, en zet de voeding van het klokje in de module (de TCXO) op 1,8 V, zoals Ebyte-modules en MeshCore die gebruiken, in plaats van de standaardwaarde 1,6 V van de bibliotheek. Ook zet hij de ruisscan aan (`--spectrum` in de console, of "Scan now" op de webpagina van de stick, niet in de app): MeshCom verbergt die op E22-S3-bordjes door dezelfde schrijffout, en de scan opent de RF-schakelaar van de Ebyte-module niet, dus de patch zet RXEN tijdens de scan hoog. Zonder die regel meet de scan alleen de eigen ruis van de chip.
- **Knop (nRF52840, schuifje naar links):** zet hem aan met `--button on` in de console. Twee keer drukken: je positie zenden. Drie keer drukken: track-stand aan; MeshCom waarschuwt dat dit de ontvangst slechter maakt, dus druk nog eens drie keer (of `--track off`) om hem uit te zetten. Eén keer of lang drukken bedient alleen het scherm. Bij de S3 en C3 meet D0 de accu (schuifje naar rechts), daar is dus geen knop.

## E22P

**868 en 915:** verbind de twee pads met het opschrift "E22P 868/915" met soldeer. Pin 6 van deze modules is een enable-pin die hoog moet blijven, maar standaardfirmware trekt deze lijn tijdens het zenden laag. De soldeerbrug houdt hem hoog.

**433:** laat de pads open. Deze versie werkt als een gewone E22 (gemeten; Ebyte heeft de pinnamen verbeterd in handleiding v1.3, maart 2026). Het ingebouwde SAW-filter vóór de ontvangstversterker houdt sterke omroepsignalen (DAB, 174 tot 240 MHz) buiten: op een dakantenne kreeg de gewone E22-400M30S er 11 dB extra ruis door, de E22P niets. Een goede keuze voor hoge plekken.
