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

- ESP32-S3: variant in deze repository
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
- **ESP32-S3, MeshCom:** bouw de omgeving `-E22-400M33S` of `-E22-900M33S` uit deze repository.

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

- **ESP32-S3:** kopieer [PD4CW-LoRa-Stick-S3](meshcom/PD4CW-LoRa-Stick-S3) naar `variants/`. Hij compileert, maar is nog niet op een printje getest.

## E22P

**868 en 915:** verbind de twee pads met het opschrift "E22P 868/915" met soldeer. Pin 6 van deze modules is een enable-pin die hoog moet blijven, maar standaardfirmware trekt deze lijn tijdens het zenden laag. De soldeerbrug houdt hem hoog.

**433:** laat de pads open. Deze versie werkt als een gewone E22. De Engelse pdf-handleiding verwisselt de namen van pin 6 en 7; de Ebyte-productpagina toont de juiste volgorde.
