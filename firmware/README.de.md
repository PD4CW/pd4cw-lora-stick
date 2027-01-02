#### [Nederlands](README.nl.md) · [English](README.md) · **Deutsch**

# Firmware

| | nRF52840 | ESP32-S3 | ESP32-C3 |
|---|---|---|---|
| **MeshCore** | [fertig zum Flashen](https://flasher.meshcore.io) | [fertig zum Flashen](https://flasher.meshcore.io) (nicht für E22-900M33S) | [fertig zum Flashen](https://flasher.meshcore.io) (nicht für E22-900M33S) |
| **Meshtastic** | [Funk läuft](https://flasher.meshtastic.org), Display braucht einen Build | [Build-Dateien in diesem Repo](meshtastic/pd4cw-lora-stick-s3), nicht gebaut oder getestet | - |
| **MeshCom** | [Browser-Installation](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=de), getestet | [Browser-Installation](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=de), getestet | - |

## Leistungseinstellungen

> [!CAUTION]
> **E22-900M33S: nie über 9 dBm.** Standard-Firmware für ESP32-S3 und C3 nutzt 22 dBm und kann ihn zerstören.

Die Einstellung steuert den Funkchip; der Verstärker im Modul macht den Rest (ein E22-900M33S macht aus 8 dBm 2 W).

| Modul | Volle Leistung | Max. in unserem MeshCom |
|---|---|---|
| E22-400M22S, E22-900M22S | 22 | 22 |
| E22-400M30S, E22-900M30S | 18 | 18 |
| E22P-433M30S | 12 | 15 |
| E22P-868M30S | 10 | 13 |
| E22P-915M30S | 13 | 16 |
| E22-400M33S | 21 | 21 |
| **E22-900M33S** | **8** | **9** |

Werte aus den Ebyte-Diagrammen ([E22](https://www.cdebyte.com/pdf-down.aspx?id=4216), [E22P](https://www.cdebyte.com/pdf-down.aspx?id=4270)). Über 18 bringt ein 1-W-Modul kaum mehr, nur Strom und Wärme. E22P-433: 12 = 1 W, 15 = ca. 1,15 W (gesättigt).

**Andere Firmware:** Leistung in der App senken oder mit dem Wert bauen:

- MeshCore nRF52840: Version `ikoka_stick_nrf` 33 dBm für den E22-900M33S; sonst `LORA_TX_POWER` in `variants/ikoka_stick_nrf/platformio.ini`
- MeshCore S3 / C3: `LORA_TX_POWER=22` in `variants/xiao_s3/` oder `variants/xiao_c3/platformio.ini`
- Meshtastic E22-900M33S: `seeed_xiao_nrf52840_e22_900m33s` (nRF) oder die Umgebung `-33dbm` aus diesem Repo (S3)

Vor dem Einbau eines E22-900M33S den ganzen Flash löschen: eine alte Einstellung kann ein Update überleben.

## MeshCore

[MeshCore-Flasher](https://flasher.meshcore.io) oder [Releases](https://github.com/meshcore-dev/MeshCore/releases): `companion_radio_ble`, `repeater` oder `room_server`.

- nRF52840: `ikoka_stick_nrf_22dbm` (M22S), `_30dbm` (M30S), `_33dbm` (E22-900M33S)
- ESP32-S3: `Xiao_S3` (nicht `Xiao_S3_WIO`); Display in der Companion-Version
- ESP32-C3: `Xiao_C3`, kein Display

## Meshtastic

- nRF52840: Version Seeed XIAO nRF52840 Kit; `kit_i2c` für Display und Taster bauen
- ESP32-S3: [pd4cw-lora-stick-s3](meshtastic/pd4cw-lora-stick-s3) nach `variants/esp32s3/diy/` kopieren; Standardumgebung (M22S) oder `-30dbm` (M30S). Noch nicht getestet.

## MeshCom

- **Installieren:** [Browser-Installation](https://pd4cw.github.io/pd4cw-lora-stick/flash/?lang=de) (Chrome, Edge oder Opera auf einem Computer). Beim ersten Mal Erase device anhaken. Schiebeschalter: rechts für S3, links für nRF52840.
- **In der App:** mit 000000 koppeln, Rufzeichen eintragen, **Auto reconnect** einschalten (Reiter Connect). Band und Leistung passen schon zu deinem Modul.
- **Taster** (nRF52840): in der App einschalten (Settings, BUTTON). Zweimal = Position senden. GPS-Version: dreimal = Track-Modus (verschlechtert den Empfang).
- **1-Wire-Temperatur** (S3): DS18B20 an der EXT-Leiste: 3V3, GND, Daten an DIO, dazu 4,7 kΩ zwischen DIO und 3V3. In der App: Settings, Sensor Settings (antippen zum Öffnen), One Wire. Das Feld OneWire Pin leer lassen.
- **GPS** (S3): Modul an der EXT-Leiste: 3V3, GND, TX des GPS an DIO, RX des GPS an CLK (vertauschte Drähte werden auch erkannt). In der App: Settings, Position and GPS, GPS. Entweder GPS oder 1-Wire, beide nutzen DIO. DIO und CLK funktionieren erst, wenn die vier Löcher unter dem XIAO gefüllt sind, siehe [Aufbau](../docs/de/build.md). Nimm ein u-blox-Modul: GPS in der App ausschalten lässt es dann schlafen.
- **GPS** (nRF52840): auf der Installationsseite die GPS-Version wählen. Modul an I2C-1 oder I2C-2: 3V3, GND, TX des GPS an SCL, RX des GPS an SDA. Display und I2C-Sensoren funktionieren in dieser Version nicht. Kein 1-Wire am nRF52840.
- **Aktualisieren** (S3, WLAN in der App eingerichtet): http://pd4cw.local/pd4cw auf Telefon oder Computer im selben WLAN öffnen (zeigt alle deine Sticks, Install tippen) oder in der App auf OTA Update (Settings, Utilities) tippen; eine neue Version installiert sich selbst, danach neu verbinden. Oder neu installieren (Einstellungen bleiben). nRF52840: [über Bluetooth aktualisieren](https://pd4cw.github.io/pd4cw-lora-stick/flash/ble.html?lang=de) von Telefon oder Computer (Chrome, Edge, Opera). Mindestens einmal im Jahr: MeshCom sendet 365 Tage nach dem Build-Datum nicht mehr.
- **Getestet:** Senden und Empfangen (S3 + E22-400M30S, S3 + E22P-433M30S, nRF52840 + E22-400M22S), Akkumessung nRF52840 und Taster. Noch nicht: GPS, nRF52840 + M30S.
- **Selbst bauen:** [MeshCom-Firmware](https://github.com/icssw-org/MeshCom-Firmware) Zweig `dev` (MeshCom 4.42a), `git apply` [meshcom-core.patch](meshcom/meshcom-core.patch) (S3) oder [meshcom-core-nrf.patch](meshcom/meshcom-core-nrf.patch) (nRF52840), Variantenordner aus [meshcom](meshcom) nach `variants/` kopieren, `PD4CW-LoRa-Stick-S3-<Modul>`, `PD4CW-Stick-S3-<E22P-Modul>` oder `PD4CW-Stick-nRF-<Modul>[-GPS]` bauen. Für den S3 auch `esp32-S3-safeboot-pd4cw` bauen (die Update-Seite, auf 0x10000).

Was die Patches ergänzen, nur für diese Platine: DIO2 als Sendeschalter, Light Sleep ohne TXEN-Pin, TCXO mit 1,8 V, die Befehle für RX-Boost und Rauschscan (Schreibfehler behoben), funktionierende Akkumessung und geringerer Ruhestrom am nRF52840, Rückmeldung an die App (Akkuzustand, echte Sendeleistung, kein falsches Band), die GPS-Version für den nRF52840 und das Aktualisieren mit dem OTA-Knopf (S3: Releases dieses Repositorys, eigene Update-Seite) oder über Bluetooth aus dem Browser (nRF52840: eigener Update-Dienst).

## E22P

- **868 und 915:** die Pads „E22P 868/915“ verlöten (Pin 6 muss high bleiben).
- **433:** Pads offen lassen; arbeitet wie ein normaler E22.
