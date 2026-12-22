#### [Nederlands](nl/remote.md) · **English** · [Deutsch](de/remote.md)

# Remote management with PoE and a Raspberry Pi

> [!NOTE]
> This is an idea that has not been tested yet.

One network cable to the mast or attic is enough. A PoE splitter powers a Raspberry Pi and the stick. Through the Pi you update the firmware, read the log and reset the stick, even with the battery fitted. If PoE fails, the stick keeps running on the battery.

```mermaid
flowchart TD
    S[Network cable with PoE] --> P[PoE splitter 5 V, 4 A]
    P -- 5 V and network --> R[Raspberry Pi]
    P -- 5V IN --> L[LoRa Stick]
    R -- USB, data only --> L
    R -- GPIO to RST --> L
```

- **PoE splitter to Pi:** 5 V, at least 4 A (802.3at), with a network plug for the Pi
- **PoE splitter to 5V IN:** powers the stick and charges the battery
- **Pi USB to XIAO, data only:** cut the 5 V wire in the USB cable, or the two supplies feed each other
- **Pi GPIO to EXT RST:** through 1 kΩ; fill the RST hole under the XIAO with solder first

## Can the Pi power the stick over USB?

Peak current at 5 V, in ampere:

| | M22S | 1 W | 2 W |
|---|---|---|---|
| No battery | 0.25 | 1.0 | 1.8 |
| Slow charging | 0.6 | 1.4 | 2.2 |
| Normal charging | 1.25 | 2.0 | 2.8 |

All USB ports together supply 1.2 A on a Pi 4, and 1.6 A on a Pi 5 with a 5 A supply. For slow charging, join the two pads marked "slow charge" on the stick with solder. Then an M22S works on both, and a 1 W module on a Pi 5. An ESP32-C3 takes about 0.3 A more while charging, because of its own charger.

If the Pi supplies enough, use a normal USB cable and leave 5V IN empty. In all other cases, power the stick through 5V IN.

## Reset

Leave the GPIO as an input. Pull it low for 0.2 s to reset, for example with GPIO17:

```bash
pinctrl set 17 op dl; sleep 0.2; pinctrl set 17 ip pn
```

Do not drive the pin high.

## Update

- **ESP32-S3 and C3:** use `esptool` over USB.
- **nRF52840:** reset twice quickly. The board then appears as a USB drive. Copy the `.uf2` file to it.
