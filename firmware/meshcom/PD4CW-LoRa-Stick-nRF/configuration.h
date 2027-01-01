/*
PD4CW LoRa Stick: XIAO nRF52840 + Ebyte E22 (433 MHz: SX1268; M22S, M30S)
https://github.com/PD4CW/pd4cw-lora-stick
*/

#pragma once

#ifndef PD4CW_STICK   // also set as a build flag (-D PD4CW_STICK=1), so files that do not include this header see it too
#define PD4CW_STICK 1   // PD4CW LoRa Stick: board-specific app/band behaviour in the core patch (no change for other boards)
#endif

#include <Arduino.h>
#include <configuration_global.h>

#define MODUL_HARDWARE EBYTE_E22
#define RF_FREQUENCY 433175000
#define LORA_APRS_FREQUENCY 433775000
#define TX_POWER_MIN 2
#define ENABLE_SHT21_DISABLED
#define LORA_MODULE_PA_HINT   // the module may have its own amplifier: hint at the TX power on the setup page

#if defined(PD4CW_NRF_GPS)
#define ENABLE_RAK_GPS   // GPS version: serial GPS on XIAO D6/D7 (J3/J4: GPS TX -> SCL/D7, GPS RX -> SDA/D6), no display/I2C
#else
#define OLED
#endif
#define USE_RAK4630

// D0: user button (SW2 on the left) to GND, pull-up in the chip
#ifndef BUTTON_PIN
#define BUTTON_PIN 2        // D0 = P0.02
#endif

#define ENABLE_GPS_DISABLED

#define LORA_APRS_BANDWIDTH 0
#define LORA_APRS_SPREADING_FACTOR 12
#define LORA_APRS_CODINGRATE 1
#define LORA_APRS_PREAMBLE_LENGTH 8

#define LORA_BANDWIDTH 1
#define LORA_CR 2

#define LORA_SYMBOL_TIMEOUT 0
#define LORA_FIX_LENGTH_PAYLOAD_ON false
#define LORA_IQ_INVERSION_ON false
#define RX_TIMEOUT_VALUE 0
#define TX_TIMEOUT_VALUE 3000

#define ETH_CS SS
#define MAX_DEVICE_ID 0xfFfFfFfFfFfF

#include <configuration_default.h>
