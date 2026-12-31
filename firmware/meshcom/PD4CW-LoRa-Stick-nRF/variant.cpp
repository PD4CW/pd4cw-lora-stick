#include "variant.h"
#include "wiring_constants.h"
#include "wiring_digital.h"
#include "nrf.h"

#ifdef __cplusplus
extern "C"
{
#endif

const uint32_t g_ADigitalPinMap[] =
{
    0,  1,  2,  3,  4,  5,  6,  7,
    8,  9,  10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23,
    24, 25, 26, 27, 28, 29, 30, 31,

    32, 33, 34, 35, 36, 37, 38, 39,
    40, 41, 42, 43, 44, 45, 46, 47
};

// The XIAO nRF52840 has a 2 MB QSPI flash (P25Q16H) that MeshCom does not use. After power-up it sits in standby
// (about 15-20 uA); put it in deep power-down (command 0xB9, about 1 uA). Pins from the Seeed schematic v1.1:
// CS P0.25, SCK P0.21, IO0 P0.20, IO1 P0.24, IO2/WP P0.22, IO3/HOLD P0.23. None of them is used on the stick.
// The chip wakes up again on the release command 0xAB or a power cycle; nothing in MeshCom or the bootloader needs it.
static void qspiFlashDeepPowerDown()
{
    const uint8_t CS = 25, SCK = 21, IO0 = 20, WP = 22, HOLD = 23;
    pinMode(WP, OUTPUT);   digitalWrite(WP, HIGH);
    pinMode(HOLD, OUTPUT); digitalWrite(HOLD, HIGH);
    pinMode(SCK, OUTPUT);  digitalWrite(SCK, LOW);
    pinMode(IO0, OUTPUT);  digitalWrite(IO0, LOW);
    pinMode(CS, OUTPUT);   digitalWrite(CS, HIGH);
    delayMicroseconds(50);
    digitalWrite(CS, LOW);
    const uint8_t cmd = 0xB9;   // deep power-down, SPI mode 0, MSB first
    for (int8_t b = 7; b >= 0; b--)
    {
        digitalWrite(IO0, (cmd >> b) & 1);
        delayMicroseconds(1);
        digitalWrite(SCK, HIGH);
        delayMicroseconds(1);
        digitalWrite(SCK, LOW);
    }
    digitalWrite(CS, HIGH);    // CS stays high (deselected)
    delayMicroseconds(5);
}

void initVariant()
{
    qspiFlashDeepPowerDown();

    // battery divider on (2.8 uA at 4.2 V)
    pinMode(PIN_VBAT_EN, OUTPUT);
    digitalWrite(PIN_VBAT_EN, LOW);

    // LEDs off (active low)
    pinMode(LED_BLUE, OUTPUT);
    digitalWrite(LED_BLUE, HIGH);
    pinMode(LED_GREEN, OUTPUT);
    digitalWrite(LED_GREEN, HIGH);
}

#ifdef __cplusplus
}
#endif
