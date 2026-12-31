#### [Nederlands](README.nl.md) · [English](README.md) · **Deutsch**

# Firmware

**MeshCore**

- nRF52840: sofort flashbar
- ESP32-S3 und C3: sofort flashbar, aber nicht für einen E22-900M33S

**Meshtastic**

- nRF52840: das Funkmodul funktioniert mit der Standard-Firmware, für das Display ist ein Build nötig
- ESP32-S3: Variante in diesem Repository
- ESP32-C3: nicht verfügbar

**MeshCom**

- ESP32-S3: [aus dem Browser installieren](https://pd4cw.github.io/pd4cw-lora-stick/flash/) (jetzt das E22-400M30S, weitere Module folgen)
- nRF52840 und ESP32-C3: nicht verfügbar

## Leistungseinstellungen

> [!CAUTION]
> **Das Maximum für einen E22-900M33S beträgt 9 dBm. Standard-Firmware für den ESP32-S3 und C3 nutzt 22 dBm und kann das Modul zerstören.**

Die Leistungseinstellung steuert nur den Funkchip. Den Rest erledigt der Verstärker im Modul: im E22-900M33S macht er aus 8 dBm (6 mW) 33 dBm (2 W). Bei 22 dBm bekommt der Verstärker 20-mal mehr als an der Grenze von 9 dBm. Das Modul hat keinen Prozessor und kann das nicht korrigieren.

| Modul | Einstellen auf |
|---|---|
| E22-400M22S, E22-900M22S | 22 |
| E22-400M30S | 18 |
| E22-900M30S | 20 |
| E22P-433M30S | 12 |
| E22P-868M30S | 10 |
| E22P-915M30S | 13 |
| E22-400M33S | 21 |
| **E22-900M33S** | **8, niemals über 9** |

- **M22S:** die Standard-Firmware ist richtig.
- **M30S:** senke die Leistung in der App. Ein höherer Wert kann das Signal verzerren.
- **E22P-868 und 915:** senke die Leistung in der App. Das ergibt 1 W; bei 22 dBm liefern sie etwa 1,6 und 1,4 W.
- **E22P-433 und E22-400M33S:** baue die Firmware mit diesem Wert. Ebyte nennt keine höheren Werte.
- **E22-900M33S:** baue mit 8 oder nutze eine 33-dBm-Version.

### Mit anderer Leistungseinstellung bauen

- **nRF52840, MeshCore:** flashe die `ikoka_stick_nrf`-33-dBm-Version für einen E22-900M33S. Für andere Module ändere `LORA_TX_POWER` in `variants/ikoka_stick_nrf/platformio.ini`.
- **ESP32-S3, MeshCore:** ändere `LORA_TX_POWER=22` in `variants/xiao_s3/platformio.ini`.
- **ESP32-C3, MeshCore:** dieselbe Änderung in `variants/xiao_c3/platformio.ini`.
- **nRF52840, Meshtastic, E22-900M33S:** baue `seeed_xiao_nrf52840_e22_900m33s`.
- **ESP32-S3, Meshtastic, E22-900M33S:** baue die Umgebung `-33dbm` aus diesem Repository.
- **ESP32-S3, MeshCom:** der [Browser-Installer](https://pd4cw.github.io/pd4cw-lora-stick/flash/) hat das E22-400M30S mit der richtigen Einstellung; weitere Module folgen.

Lösche vor dem Einsetzen des Moduls den gesamten Flash, flashe die Firmware und prüfe die Leistungseinstellung. Eine alte Einstellung kann ein normales Update überstehen.

## MeshCore

Lade vom [MeshCore-Flasher](https://flasher.meshcore.io) oder von den [Releases](https://github.com/meshcore-dev/MeshCore/releases) herunter. Wähle `companion_radio_ble` für die Nutzung mit dem Smartphone, `repeater` oder `room_server`.

- **nRF52840:** `ikoka_stick_nrf_22dbm` (M22S), `_30dbm` (M30S) oder `_33dbm` (E22-900M33S)
- **ESP32-S3:** `Xiao_S3`. Das ist nicht dasselbe wie `Xiao_S3_WIO`.
- **ESP32-C3:** `Xiao_C3`

Das Display funktioniert auf dem nRF52840 und, in der Companion-Version, auf dem ESP32-S3. Die ESP32-C3-Version nutzt es nicht.

## Meshtastic

- **nRF52840:** die Version Seeed XIAO nRF52840 Kit betreibt das Funkmodul mit einem M22S oder M30S. Baue die Version `kit_i2c` für Display und Taster.
- **ESP32-S3:** kopiere [pd4cw-lora-stick-s3](meshtastic/pd4cw-lora-stick-s3) nach `variants/esp32s3/diy/`. Nutze die Standardumgebung für den M22S oder `-30dbm` für den M30S. Noch nicht kompiliert oder getestet.

## MeshCom

- **ESP32-S3, installieren:** öffne [den Installer](https://pd4cw.github.io/pd4cw-lora-stick/flash/), verbinde den XIAO per USB-C, wähle dein Modul und klicke auf Install. Beim ersten Mal Erase device anhaken. Das geht nur in Chrome, Edge oder Opera auf einem Computer (nicht Firefox oder Safari). Stelle den Schiebeschalter auf dem Stick nach rechts ("S3/C3>") für die Akkumessung. Kein Port? Halte die kleine Taste B (BOOT) auf dem XIAO selbst gedrückt, nicht die Taste auf dem Stick, während du USB einsteckst; R daneben ist Reset. Band und eine sichere Leistung sind pro Modul eingestellt: Er startet mit voller Leistung, und die App kann nicht über das Ebyte-Maximum gehen (18 dBm für die 1-W-Module: mehr bringt kaum zusätzliche Leistung). Bisher getestet: Senden und Empfangen mit dem E22-400M30S (S3) und dem E22-400M22S (nRF52840); Akkumessung nRF52840; Laden noch nicht. Schalte in der App Auto reconnect ein (Reiter Connect).
- **Selbst bauen:** klone [MeshCom-Firmware](https://github.com/icssw-org/MeshCom-Firmware) (Zweig `dev`), wende [meshcom-core.patch](meshcom/meshcom-core.patch) mit `git apply` an, kopiere [PD4CW-LoRa-Stick-S3](meshcom/PD4CW-LoRa-Stick-S3) nach `variants/` und baue `PD4CW-LoRa-Stick-S3-<Modul>`, zum Beispiel `PD4CW-LoRa-Stick-S3-E22-400M30S`. Die E22P-Versionen heißen `PD4CW-Stick-S3-<Modul>` (MeshCom erlaubt höchstens 31 Zeichen), zum Beispiel `PD4CW-Stick-S3-E22P-433M30S`.
- **Warum der Patch:** Auf dieser Platine steuert DIO2 den TXEN des Moduls. MeshCom nutzt DIO2 nur bei zwei anderen Boards als HF-Schalter, und sein Light Sleep erwartet einen Prozessorpin für TXEN. Der Patch ergänzt beides, nur für diese Platine. Alle MeshCom-Funktionen bleiben, auch der Light Sleep. Der Patch behebt außerdem einen Schreibfehler, der den RX-Boost-Befehl verbarg, und setzt die Versorgung des Taktgebers im Modul (TCXO) auf 1,8 V, wie Ebyte-Module und MeshCore sie verwenden, statt des Bibliotheks-Standards von 1,6 V. Außerdem schaltet er den Rauschscan ein (`--spectrum` in der Konsole oder "Scan now" auf der Webseite des Sticks, nicht in der App): MeshCom blendet ihn auf E22-S3-Boards wegen desselben Schreibfehlers aus, und der Scan öffnet den HF-Schalter des Ebyte-Moduls nicht, deshalb setzt der Patch RXEN während des Scans auf hoch. Ohne diese Zeile misst der Scan nur das Eigenrauschen des Chips.
- **Taster (nRF52840, Schiebeschalter links):** schalte ihn mit `--button on` in der Konsole ein. Zweimal drücken: Position senden. Dreimal drücken: Track-Modus an; MeshCom warnt, dass dies den Empfang verschlechtert, also nochmals dreimal drücken (oder `--track off`) zum Ausschalten. Einmal oder lang drücken steuert nur das Display. Beim S3 und C3 misst D0 den Akku (Schiebeschalter rechts), dort gibt es also keinen Taster.

## E22P

**868 und 915:** verbinde die zwei mit „E22P 868/915“ beschrifteten Pads mit Lötzinn. Pin 6 dieser Module ist ein Enable-Pin, der high bleiben muss, aber Standard-Firmware zieht diese Leitung beim Senden nach unten. Die Lötbrücke hält ihn high.

**433:** lass die Pads offen. Diese Version arbeitet wie ein normaler E22 (gemessen; Ebyte hat die Pinnamen im Handbuch v1.3, März 2026, korrigiert). Sein eingebauter SAW-Filter vor dem Empfangsverstärker hält starke Rundfunksignale (DAB, 174 bis 240 MHz) fern: an einer Dachantenne bekam der normale E22-400M30S davon 11 dB zusätzliches Rauschen, der E22P keines. Eine gute Wahl für hohe Standorte.
