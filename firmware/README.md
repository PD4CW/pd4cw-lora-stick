#### [Nederlands](README.nl.md) · **English** · [Deutsch](README.de.md)

# Firmware

**MeshCore**

- nRF52840: ready to flash
- ESP32-S3 and C3: ready to flash, but not for an E22-900M33S

**Meshtastic**

- nRF52840: the radio works with standard firmware, the display needs a build
- ESP32-S3: variant in this repository
- ESP32-C3: not available

**MeshCom**

- ESP32-S3: [install from the browser](https://pd4cw.github.io/pd4cw-lora-stick/flash/) (E22-400M30S now, other modules follow)
- nRF52840 and ESP32-C3: not available

## Power settings

> [!CAUTION]
> **The maximum for an E22-900M33S is 9 dBm. Standard firmware for the ESP32-S3 and C3 uses 22 dBm and can destroy the module.**

The power setting only controls the radio chip. The amplifier in the module does the rest: in an E22-900M33S it turns 8 dBm (6 mW) into 33 dBm (2 W). At 22 dBm the amplifier gets 20 times more than the 9 dBm limit. The module has no processor, so it cannot correct this.

| Module | Set to |
|---|---|
| E22-400M22S, E22-900M22S | 22 |
| E22-400M30S | 18 |
| E22-900M30S | 20 |
| E22P-433M30S | 12 |
| E22P-868M30S | 10 |
| E22P-915M30S | 13 |
| E22-400M33S | 21 |
| **E22-900M33S** | **8, never above 9** |

- **M22S:** standard firmware is right.
- **M30S:** lower the power in the app. A higher value can distort the signal.
- **E22P-868 and 915:** lower the power in the app. This gives 1 W; at 22 dBm they give about 1.6 and 1.4 W.
- **E22P-433 and E22-400M33S:** build the firmware with this value. Ebyte gives no values above it.
- **E22-900M33S:** build with 8 or use a 33 dBm version.

### Building with another power setting

- **nRF52840, MeshCore:** flash the `ikoka_stick_nrf` 33 dBm version for an E22-900M33S. For other modules, change `LORA_TX_POWER` in `variants/ikoka_stick_nrf/platformio.ini`.
- **ESP32-S3, MeshCore:** change `LORA_TX_POWER=22` in `variants/xiao_s3/platformio.ini`.
- **ESP32-C3, MeshCore:** the same change in `variants/xiao_c3/platformio.ini`.
- **nRF52840, Meshtastic, E22-900M33S:** build `seeed_xiao_nrf52840_e22_900m33s`.
- **ESP32-S3, Meshtastic, E22-900M33S:** build the `-33dbm` environment from this repository.
- **ESP32-S3, MeshCom:** the [browser installer](https://pd4cw.github.io/pd4cw-lora-stick/flash/) has the E22-400M30S with the right setting; other modules follow.

Before fitting the module, erase the whole flash, flash the firmware and check the power setting. An old setting can survive a normal update.

## MeshCore

Download from the [MeshCore flasher](https://flasher.meshcore.io) or the [releases](https://github.com/meshcore-dev/MeshCore/releases). Choose `companion_radio_ble` for use with your phone, `repeater` or `room_server`.

- **nRF52840:** `ikoka_stick_nrf_22dbm` (M22S), `_30dbm` (M30S) or `_33dbm` (E22-900M33S)
- **ESP32-S3:** `Xiao_S3`. This is not the same as `Xiao_S3_WIO`.
- **ESP32-C3:** `Xiao_C3`

The display works on the nRF52840 and, in the companion version, on the ESP32-S3. The ESP32-C3 version does not use it.

## Meshtastic

- **nRF52840:** the Seeed XIAO nRF52840 Kit version runs the radio with an M22S or M30S. Build the `kit_i2c` version for the display and button.
- **ESP32-S3:** copy [pd4cw-lora-stick-s3](meshtastic/pd4cw-lora-stick-s3) to `variants/esp32s3/diy/`. Use the standard environment for the M22S or `-30dbm` for the M30S. Not compiled or tested yet.

## MeshCom

- **ESP32-S3, install:** open [the installer](https://pd4cw.github.io/pd4cw-lora-stick/flash/), connect the XIAO with USB-C, choose your module and click Install. Tick Erase device the first time. Only Chrome, Edge or Opera on a computer can do this (not Firefox or Safari). Set the slide switch on the stick to the right ("S3/C3>") for the battery reading. No port? Hold the tiny button B (BOOT) on the XIAO itself, not the button on the stick, while plugging in USB; R next to it is reset. Band and a safe power are set per module: it starts at full output and the app cannot go above the Ebyte maximum (18 dBm for the 1 W modules: more gives hardly any extra power). Tested so far: transmitting and receiving with the E22-400M30S (S3) and the E22-400M22S (nRF52840); nRF52840 battery reading; charging not yet. In the app, switch on Auto reconnect (Connect tab).
- **Build it yourself:** clone [MeshCom-Firmware](https://github.com/icssw-org/MeshCom-Firmware) (branch `dev`), apply [meshcom-core.patch](meshcom/meshcom-core.patch) with `git apply`, copy [PD4CW-LoRa-Stick-S3](meshcom/PD4CW-LoRa-Stick-S3) to `variants/` and build `PD4CW-LoRa-Stick-S3-<module>`, for example `PD4CW-LoRa-Stick-S3-E22-400M30S`. The E22P versions are named `PD4CW-Stick-S3-<module>` (MeshCom allows at most 31 characters), for example `PD4CW-Stick-S3-E22P-433M30S`.
- **Why the patch:** on this board TXEN of the module is driven by DIO2. MeshCom only uses DIO2 as the RF switch on two other boards, and its light sleep expects a processor pin for TXEN. The patch adds both for this board only. All MeshCom functions stay, light sleep included. The patch also fixes a spelling error that hid the RX boost command, and sets the supply of the module's clock (TCXO) to 1.8 V as Ebyte modules and MeshCore use, instead of the library default of 1.6 V. It also switches on the noise scan (`--spectrum` in the console, or "Scan now" on the web page of the stick, not in the app): MeshCom hides it on E22-S3 boards because of the same spelling error, and the scan code does not open the RF switch of the Ebyte module, so the patch sets RXEN high during the scan. Without that line the scan only measures the chip's own noise.
- **Button (nRF52840, slide switch left):** switch it on with `--button on` in the console. Press twice: send your position. Press three times: track mode on; MeshCom warns that this degrades reception, so press three times again (or `--track off`) to switch it off. A single or long press only controls the display. On the S3 and C3, D0 reads the battery (slide switch right), so there is no button.

## E22P

**868 and 915:** join the two pads marked "E22P 868/915" with solder. Pin 6 of these modules is an enable pin that must stay high, but standard firmware pulls this line low during transmit. The solder bridge keeps it high.

**433:** leave the pads open. This version works like a normal E22 (measured; Ebyte corrected the pin names in manual v1.3, March 2026). Its built-in SAW filter in front of the receive amplifier keeps strong broadcast signals (DAB, 174 to 240 MHz) out: on a roof antenna the plain E22-400M30S got 11 dB of extra noise from them, the E22P none. A good choice for high sites.
