#### [Nederlands](README.nl.md) · **English** · [Deutsch](README.de.md)

# Firmware

| | nRF52840 | ESP32-S3 | ESP32-C3 |
|---|---|---|---|
| **MeshCore** | [ready to flash](https://flasher.meshcore.io) | [ready to flash](https://flasher.meshcore.io) (not for E22-900M33S) | [ready to flash](https://flasher.meshcore.io) (not for E22-900M33S) |
| **Meshtastic** | [radio works](https://flasher.meshtastic.org), display needs a build | [build files in this repo](meshtastic/pd4cw-lora-stick-s3), not built or tested | - |
| **MeshCom** | [browser install](https://pd4cw.github.io/pd4cw-lora-stick/flash/), tested | [browser install](https://pd4cw.github.io/pd4cw-lora-stick/flash/), tested | - |

## Power settings

> [!CAUTION]
> **E22-900M33S: never above 9 dBm.** Standard firmware for the ESP32-S3 and C3 uses 22 dBm and can destroy it.

The setting drives the radio chip; the amplifier in the module does the rest (an E22-900M33S turns 8 dBm into 2 W).

| Module | Full power | Max in our MeshCom |
|---|---|---|
| E22-400M22S, E22-900M22S | 22 | 22 |
| E22-400M30S, E22-900M30S | 18 | 18 |
| E22P-433M30S | 12 | 15 |
| E22P-868M30S | 10 | 13 |
| E22P-915M30S | 13 | 16 |
| E22-400M33S | 21 | 21 |
| **E22-900M33S** | **8** | **9** |

Values from the Ebyte charts ([E22](https://www.cdebyte.com/pdf-down.aspx?id=4216), [E22P](https://www.cdebyte.com/pdf-down.aspx?id=4270)). Above 18 a 1 W module gives hardly more, only current and heat. E22P-433: 12 = 1 W, 15 = about 1.15 W (saturated).

**Other firmware:** lower the power in the app, or build with the value:

- MeshCore nRF52840: `ikoka_stick_nrf` 33 dBm version for the E22-900M33S; otherwise `LORA_TX_POWER` in `variants/ikoka_stick_nrf/platformio.ini`
- MeshCore S3 / C3: `LORA_TX_POWER=22` in `variants/xiao_s3/` or `variants/xiao_c3/platformio.ini`
- Meshtastic E22-900M33S: `seeed_xiao_nrf52840_e22_900m33s` (nRF) or the `-33dbm` environment from this repo (S3)

Erase the whole flash before fitting an E22-900M33S: an old setting can survive an update.

## MeshCore

[MeshCore flasher](https://flasher.meshcore.io) or [releases](https://github.com/meshcore-dev/MeshCore/releases): `companion_radio_ble`, `repeater` or `room_server`.

- nRF52840: `ikoka_stick_nrf_22dbm` (M22S), `_30dbm` (M30S), `_33dbm` (E22-900M33S)
- ESP32-S3: `Xiao_S3` (not `Xiao_S3_WIO`); display in the companion version
- ESP32-C3: `Xiao_C3`, no display

## Meshtastic

- nRF52840: Seeed XIAO nRF52840 Kit version; build `kit_i2c` for display and button
- ESP32-S3: copy [pd4cw-lora-stick-s3](meshtastic/pd4cw-lora-stick-s3) to `variants/esp32s3/diy/`; standard environment (M22S) or `-30dbm` (M30S). Not tested yet.

## MeshCom

- **Install:** [browser installer](https://pd4cw.github.io/pd4cw-lora-stick/flash/) (Chrome, Edge or Opera on a computer). Tick Erase device the first time. Slide switch: right for S3, left for nRF52840.
- **In the app:** pair with 000000, set your call sign, switch on **Auto reconnect** (Connect tab). Band and power are already right for your module.
- **Button** (nRF52840): switch it on in the app (Settings, BUTTON). Twice = send position. GPS version: three times = track mode (reduces reception).
- **1-Wire temperature** (S3): DS18B20 on the EXT header: 3V3, GND, data to DIO, plus 4.7 kΩ between DIO and 3V3. In the app: Settings, Sensor Settings (tap to open), One Wire. Leave the OneWire pin empty.
- **GPS** (S3): module on the EXT header: 3V3, GND, GPS TX to DIO, GPS RX to CLK (swapped wires are found too). In the app: Settings, Position and GPS, GPS. Either GPS or 1-Wire, both use DIO. DIO and CLK need the four holes under the XIAO filled, see [Assembly](../docs/build.md#assembly). Use a u-blox module: switching GPS off in the app puts it to sleep.
- **GPS** (nRF52840): choose the GPS version on the install page. Module on I2C-1 or I2C-2: 3V3, GND, GPS TX to SCL, GPS RX to SDA. The display and I2C sensors do not work in that version. No 1-Wire on the nRF52840.
- **Update** (S3, Wi-Fi set up in the app): open http://pd4cw.local/pd4cw on a phone or computer on the same Wi-Fi (lists all your sticks, tap Install), or tap OTA Update in the app (Settings, Utilities); a new version installs by itself, then reconnect. Or install again (settings stay). nRF52840: [update over Bluetooth](https://pd4cw.github.io/pd4cw-lora-stick/flash/ble.html) from a phone or computer (Chrome, Edge, Opera). Update at least once a year: MeshCom stops transmitting 365 days after its build date.
- **Tested:** transmit and receive (S3 + E22-400M30S, S3 + E22P-433M30S, nRF52840 + E22-400M22S), nRF52840 battery reading and button. Not yet: GPS, nRF52840 + M30S.
- **Build it yourself:** [MeshCom-Firmware](https://github.com/icssw-org/MeshCom-Firmware) branch `dev` (MeshCom 4.42a), `git apply` [meshcom-core.patch](meshcom/meshcom-core.patch) (S3) or [meshcom-core-nrf.patch](meshcom/meshcom-core-nrf.patch) (nRF52840), copy the variant folder from [meshcom](meshcom) to `variants/`, build `PD4CW-LoRa-Stick-S3-<module>`, `PD4CW-Stick-S3-<E22P module>` or `PD4CW-Stick-nRF-<module>[-GPS]`. For the S3 also build `esp32-S3-safeboot-pd4cw` (the update page, flashed at 0x10000).

What the patches add, for this board only: DIO2 as transmit switch, light sleep without a TXEN pin, TCXO at 1.8 V, the RX boost and noise scan commands (spelling fix), a working battery reading and lower idle current on the nRF52840, app feedback (battery state, real TX power, no wrong band), the nRF52840 GPS version and the update with the OTA button (S3: releases of this repository, own update page) or over Bluetooth from the browser (nRF52840: own update service).

## E22P

- **868 and 915:** join the "E22P 868/915" pads (pin 6 must stay high).
- **433:** leave the pads open; works like a normal E22.
