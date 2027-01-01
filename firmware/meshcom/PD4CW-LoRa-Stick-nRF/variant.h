#pragma once

#ifndef _VARIANT_PD4CW_NRF_
#define _VARIANT_PD4CW_NRF_

// PD4CW LoRa Stick with a Seeed XIAO nRF52840. Pin numbers = port * 32 + pin (P1.xx = 32 + xx).
#define PD4CW_NRF

#define VARIANT_MCK (64000000ul)
#define USE_LFRC

#include <Arduino.h>

#ifdef __cplusplus
extern "C"
{
#endif

// Battery divider of the XIAO (1 M / 510 k) on P0.31, enable P0.14 (low = on)
static const uint8_t PIN_VBAT_EN = 14;

// Unused WisBlock slot pins marked 0xFF; WB_A0 points to the battery ADC
static const uint8_t WB_IO1 = 0xFF;
static const uint8_t WB_IO2 = 0xFF;
static const uint8_t WB_IO3 = 0xFF;
static const uint8_t WB_IO4 = 0xFF;
static const uint8_t WB_IO5 = 0xFF;
static const uint8_t WB_IO6 = 0xFF;
static const uint8_t WB_A0  = 31;     // P0.31
static const uint8_t WB_A1  = 0xFF;

#define PINS_COUNT (48)
#define NUM_DIGITAL_PINS (48)
#define NUM_ANALOG_INPUTS (8)
#define NUM_ANALOG_OUTPUTS (0)

// XIAO LEDs, all active low: red P0.26, green P0.30, blue P0.06
#define PIN_LED1 (6)
#define PIN_LED2 (0xFF)
#define LED_BUILTIN PIN_LED1
#define LED_CONN    PIN_LED1
#define LED_GREEN   (30)
#define LED_BLUE    (6)
#define BOARD_LED   PIN_LED1
#define LED_STATE_ON 0

#define PIN_A0 (31)
#define PIN_VBAT (31)
static const uint8_t A0 = PIN_A0;
#define ADC_RESOLUTION 12

// XIAO D6/D7 are also the UART pins, here I2C (J3, J4, OLED)
#define PIN_SERIAL1_RX (44)
#define PIN_SERIAL1_TX (43)

#define SPI_INTERFACES_COUNT 1
#define PIN_SPI_MISO (46)   // D9  = P1.14
#define PIN_SPI_MOSI (47)   // D10 = P1.15
#define PIN_SPI_SCK  (45)   // D8  = P1.13

static const uint8_t SS   = 4;   // D4 = P0.04
static const uint8_t MOSI = PIN_SPI_MOSI;
static const uint8_t MISO = PIN_SPI_MISO;
static const uint8_t SCK  = PIN_SPI_SCK;

#define WIRE_INTERFACES_COUNT 1
#if defined(PD4CW_NRF_GPS)
// GPS version: D6/D7 (J3/J4) carry the GPS serial port (Serial1). I2C is parked on two nRF pins that the XIAO
// does not connect (P1.03/P1.04, Seeed schematic v1.1): every I2C user (display, sensors, I2C scan) finds an
// empty bus (internal pull-ups, address NACK) and never takes D6/D7.
#define PIN_WIRE_SDA (35)   // P1.03, not connected
#define PIN_WIRE_SCL (36)   // P1.04, not connected
#else
#define PIN_WIRE_SDA (43)   // D6 = P1.11
#define PIN_WIRE_SCL (44)   // D7 = P1.12
#endif

#define BUTTON_PIN (2)      // D0 = P0.02

#ifdef __cplusplus
}
#endif

#endif
