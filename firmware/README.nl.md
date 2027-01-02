#### **Nederlands** · [English](README.md) · [Deutsch](README.de.md)

# Firmware

| | nRF52840 | ESP32-S3 | ESP32-C3 |
|---|---|---|---|
| **MeshCore** | [kant-en-klaar](https://flasher.meshcore.io) | [kant-en-klaar](https://flasher.meshcore.io) (niet voor E22-900M33S) | [kant-en-klaar](https://flasher.meshcore.io) (niet voor E22-900M33S) |
| **Meshtastic** | [radio werkt](https://flasher.meshtastic.org), scherm vraagt een build | [bouwbestanden in deze repo](meshtastic/pd4cw-lora-stick-s3), niet gebouwd of getest | - |
| **MeshCom** | [browserinstallatie](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=nl), getest | [browserinstallatie](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=nl), getest | - |

## Vermogensinstellingen

> [!CAUTION]
> **E22-900M33S: nooit boven 9 dBm.** Standaardfirmware voor de ESP32-S3 en C3 gebruikt 22 dBm en kan hem vernielen.

De instelling stuurt de radiochip; de versterker in de module doet de rest (een E22-900M33S maakt van 8 dBm 2 W).

| Module | Vol vermogen | Max in onze MeshCom |
|---|---|---|
| E22-400M22S, E22-900M22S | 22 | 22 |
| E22-400M30S, E22-900M30S | 18 | 18 |
| E22P-433M30S | 12 | 15 |
| E22P-868M30S | 10 | 13 |
| E22P-915M30S | 13 | 16 |
| E22-400M33S | 21 | 21 |
| **E22-900M33S** | **8** | **9** |

Waarden uit de Ebyte-grafieken ([E22](https://www.cdebyte.com/pdf-down.aspx?id=4216), [E22P](https://www.cdebyte.com/pdf-down.aspx?id=4270)). Boven 18 geeft een 1 W-module nauwelijks meer, alleen stroom en warmte. E22P-433: 12 = 1 W, 15 = ca. 1,15 W (verzadigd).

**Andere firmware:** zet het vermogen lager in de app, of bouw met de waarde:

- MeshCore nRF52840: versie `ikoka_stick_nrf` 33 dBm voor de E22-900M33S; anders `LORA_TX_POWER` in `variants/ikoka_stick_nrf/platformio.ini`
- MeshCore S3 / C3: `LORA_TX_POWER=22` in `variants/xiao_s3/` of `variants/xiao_c3/platformio.ini`
- Meshtastic E22-900M33S: `seeed_xiao_nrf52840_e22_900m33s` (nRF) of de omgeving `-33dbm` uit deze repo (S3)

Wis de hele flash voordat je een E22-900M33S plaatst: een oude instelling kan een update overleven.

## MeshCore

[MeshCore-flasher](https://flasher.meshcore.io) of [releases](https://github.com/meshcore-dev/MeshCore/releases): `companion_radio_ble`, `repeater` of `room_server`.

- nRF52840: `ikoka_stick_nrf_22dbm` (M22S), `_30dbm` (M30S), `_33dbm` (E22-900M33S)
- ESP32-S3: `Xiao_S3` (niet `Xiao_S3_WIO`); scherm in de companion-versie
- ESP32-C3: `Xiao_C3`, geen scherm

## Meshtastic

- nRF52840: versie Seeed XIAO nRF52840 Kit; bouw `kit_i2c` voor scherm en knop
- ESP32-S3: kopieer [pd4cw-lora-stick-s3](meshtastic/pd4cw-lora-stick-s3) naar `variants/esp32s3/diy/`; standaardomgeving (M22S) of `-30dbm` (M30S). Nog niet getest.

## MeshCom

- **Installeren:** [browserinstallatie](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=nl) (Chrome, Edge of Opera op een computer). Vink de eerste keer Erase device aan. Schuifje: rechts voor S3, links voor nRF52840.
- **In de app:** koppel met 000000, vul je roepnaam in, zet **Auto reconnect** aan (tabblad Connect). Band en vermogen staan al goed voor je module.
- **Knop** (nRF52840): zet hem aan in de app (Settings, BUTTON). Twee keer = positie zenden. Gps-versie: drie keer = track-stand (maakt de ontvangst slechter).
- **1-Wire-temperatuur** (S3): DS18B20 op de EXT-header: 3V3, GND, data op DIO, plus 4,7 kΩ tussen DIO en 3V3. In de app: Settings, Sensor Settings (aantikken om te openen), One Wire. Het veld OneWire Pin leeg laten.
- **Gps** (S3): module op de EXT-header: 3V3, GND, TX van de gps op DIO, RX van de gps op CLK (omgewisselde draden worden ook gevonden). In de app: Settings, Position and GPS, GPS. Óf gps óf 1-Wire, beide gebruiken DIO. DIO en CLK werken pas als de vier gaatjes onder de XIAO gevuld zijn, zie [Bouwen](../docs/nl/build.md). Neem een u-blox-module: gps uitzetten in de app laat hem dan slapen.
- **Gps** (nRF52840): kies de gps-versie op de installatiepagina. Module op I2C-1 of I2C-2: 3V3, GND, TX van de gps op SCL, RX van de gps op SDA. Scherm en I2C-sensoren werken in die versie niet. Geen 1-Wire op de nRF52840.
- **Bijwerken** (S3, wifi ingesteld in de app): open http://pd4cw.local/pd4cw op een telefoon of computer op dezelfde wifi (toont al je sticks, tik op Install), of tik in de app op OTA Update (Settings, Utilities); een nieuwe versie installeert zichzelf, daarna opnieuw verbinden. Of installeer opnieuw (instellingen blijven). nRF52840: [bijwerken via Bluetooth](https://pd4cw.github.io/pd4cw-lora-stick/flash/ble.html?lang=nl) vanaf een telefoon of computer (Chrome, Edge, Opera). Minstens één keer per jaar: MeshCom stopt met zenden 365 dagen na de bouwdatum.
- **Getest:** zenden en ontvangen (S3 + E22-400M30S, S3 + E22P-433M30S, nRF52840 + E22-400M22S), accumeting nRF52840 en knop. Nog niet: gps, nRF52840 + M30S.
- **Zelf bouwen:** [MeshCom-Firmware](https://github.com/icssw-org/MeshCom-Firmware) tak `dev` (MeshCom 4.42a), `git apply` [meshcom-core.patch](meshcom/meshcom-core.patch) (S3) of [meshcom-core-nrf.patch](meshcom/meshcom-core-nrf.patch) (nRF52840), kopieer de variantmap uit [meshcom](meshcom) naar `variants/`, bouw `PD4CW-LoRa-Stick-S3-<module>`, `PD4CW-Stick-S3-<E22P-module>` of `PD4CW-Stick-nRF-<module>[-GPS]`. Bouw voor de S3 ook `esp32-S3-safeboot-pd4cw` (de updatepagina, op 0x10000).

Wat de patches toevoegen, alleen voor dit printje: DIO2 als zendschakelaar, lichte slaap zonder TXEN-pen, TCXO op 1,8 V, de opdrachten voor RX-boost en ruisscan (schrijffout hersteld), een werkende accumeting en lager ruststroomverbruik op de nRF52840, terugmelding naar de app (accustatus, echt zendvermogen, geen verkeerde band), de gps-versie voor de nRF52840 en het bijwerken met de OTA-knop (S3: releases van deze repository, eigen updatepagina) of via Bluetooth vanuit de browser (nRF52840: eigen updatedienst).

## E22P

- **868 en 915:** soldeer de pads "E22P 868/915" dicht (pen 6 moet hoog blijven).
- **433:** laat de pads open; werkt als een gewone E22.
