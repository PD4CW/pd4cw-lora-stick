#### [Nederlands](nl/remote.md) · **English** · [Deutsch](de/remote.md)

# Remote management with PoE and a Raspberry Pi

> [!NOTE]
> Tested on a Raspberry Pi 3B+ with PoE HAT: S3 with a 1 W module on one USB cable. The S3 is updated and reset over USB, no RST wire needed.

One network cable to the mast or attic: a PoE splitter powers a Raspberry Pi and the stick. Through the Pi you update, read the log and reset the stick. If PoE fails, the stick runs on its battery.

```mermaid
flowchart TD
    S[Network cable with PoE] --> P[PoE splitter 5 V, 4 A]
    P -- 5 V and network --> R[Raspberry Pi]
    P -- 5V IN --> L[LoRa Stick]
    R -- USB, data only --> L
    R -- GPIO to RST --> L
```

- PoE splitter: 5 V, at least 4 A (802.3at), with a network plug for the Pi
- USB cable Pi to XIAO: data only (cut the 5 V wire)
- Pi GPIO to EXT RST through 1 kΩ (fill the RST hole under the XIAO first)

**Power from the Pi's USB instead?** Peak current at 5 V (A):

| | M22S | 1 W | 2 W |
|---|---|---|---|
| No battery | 0.25 | 1.0 | 1.8 |
| Slow charging | 0.6 | 1.4 | 2.2 |
| Normal charging | 1.25 | 2.0 | 2.8 |

A Pi 4 gives 1.2 A over all USB ports, a Pi 5 1.6 A (5 A supply). With "slow charge" joined, an M22S works on both and a 1 W module on a Pi 5. Otherwise use 5V IN.

**Pi 3B+ over USB:** its USB cuts out above 1.2 A. A 1 W module only works with Wi-Fi at low power or off on the stick:
- in the app: Settings, WiFi TX Power, 2 dBm (tested; updates with OTA keep working), or
- Wi-Fi off: enter no Wi-Fi network in the app, or on the Pi `printf -- '--wifi off confirm\r\n' > /dev/ttyACM0`

A 2 W module always needs 5V IN (wires from the Pi's 5 V and GND pins). Not tested.

**Reset:** keep the GPIO an input, pull it low for 0.2 s, never drive it high:

```bash
pinctrl set 17 op dl; sleep 0.2; pinctrl set 17 ip pn
```

**Update:** S3 and C3 with `esptool` over USB; nRF52840: reset twice quickly and copy the `.uf2` file to the drive.
