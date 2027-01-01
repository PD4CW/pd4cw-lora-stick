/*
PD4CW LoRa Stick: XIAO ESP32-S3 + Ebyte E22 (M22S, M30S, M33S)
https://github.com/PD4CW/pd4cw-lora-stick
*/

#pragma once

#ifndef PD4CW_STICK   // also set as a build flag (-D PD4CW_STICK=1), so files that do not include this header see it too
#define PD4CW_STICK 1   // PD4CW LoRa Stick: board-specific app/band behaviour in the core patch (no change for other boards)
#endif

#include <Arduino.h>
#include <configuration_global.h>

// E22 specifig config
#define MODUL_HARDWARE ESP32_S3_EBYTE_E22
#define LORA_MODULE_PA_HINT   // the module may have its own amplifier: hint at the TX power on the setup page
#define RADIO_DIO2_RF_SWITCH  // TXEN (module pin 7) is wired to DIO2 on this board: DIO2 must drive it (needs the core patch)

// bleibt auch bei E22-900 --> BOARD_COUNTRY schaltet um
//

#ifndef BOARD_COUNTRY
#define BOARD_COUNTRY 5   // 868; set 433 in the app or with --setctry
#endif


//#define ENABLE_SOFTSER

#define SX126x_V3
// The chip depends on the band: 433 MHz modules (E22-400Mxx, E22P-433) have an SX1268, 868/915 MHz modules an SX1262.
// RadioLib compares the chip type, so a wrong choice gives "chip not found" (rc=-2). The 433 MHz environments set RADIO_SX1268.
#ifdef RADIO_SX1268
#define SX1268_E22  // E22 400M22S/400M30S/400M33S, E22P-433M30S
#else
#define SX1262_E22  // E22 900M22S/900M30S/900M33S, E22P-868/915M30S
#endif

#define CURRENT_LIMIT 140 // in mA +20dBm are about 120mA -> check if enough headroom 


#define WAIT_TX 5         // ticks waiting after Lora TX in doTX()


/**
 * RadioLib Coding Rate: Allowed values range from 5 to 8.
 * case 5: CR_4_5;
    case 6: CR_4_6;
    case 7: CR_4_7;
    case 8: CR_4_8;
*/

// RadioLib LoRa Bandwidth Setting in kHz

/** RadioLib Spreading Factor
 * case 6: SF_6;
    case 7: SF_7;
    case 8: SF_8;
    case 9: SF_9;
    case 10: SF_10;
    case 11: SF_11;
    case 12: SF_12;
*/

// =============================================
// Seeed XIAO ESP32-S3, D-numbers in the comments
// ===== GPIOs =====
#define USE_NEW_BATT              // neu batt_functions.cpp nehmen (kommt wenn alle Nodes umgestellt sind raus)
#define USE_BATT
#ifdef USE_BATT
  #define BATTERY_PIN             1 // A battery voltage measurement pin, voltage divider connected here to measure battery voltage
  #define BAT_VOLT_PIN            BATTERY_PIN
  #define BAT_ADC_PULLUP_RES      100000.0
  #define BAT_ADC_PULLDOWN_RES    100000.0
  #define BAT_MULTIPLIER (BAT_ADC_PULLUP_RES+BAT_ADC_PULLDOWN_RES)/BAT_ADC_PULLDOWN_RES
  #define BAT_MAX_VOLTAGE         4.1     //für Volt => Proz Umrechnung, definiert durch Akku
  #define BAT_MIN_VOLTAGE         3.3       //für Volt => Proz Umrechnung, definiert durch LDO
  #define BAT_VOLT_OFFSET         0         //offset
  #define BAT_VOLT_FACTOR         1      //factor
  #define BAT_ATTEN               ADC_11db
  #define BAT_WIDTH               12
#endif

#define ANALOG_REFRESH_INTERVAL 30 // sec messure intervall

#define BAT_VOL_COMPENSATION        (0.0)

#define BUTTON_PIN  0


#define BOARD_LED 21              // user LED on the XIAO (active low)
#define BOARD_LED_ACTIVE_LOW 1
#define OneWire_GPIO 41           // EXT DIO

// I2C GPIOs
#define I2C_SDA  43   // D6
#define I2C_SCL  44   // D7

// SPI GPIOs
#define SCK 7         // D8
#define MISO 8        // D9
#define MOSI 9        // D10
#define SS 5          // D4

// E22 Module
#define E22_RXEN 6    // D5
#define E22_TXEN 0xFFFFFFFF   // not connected (RADIOLIB_NC): TXEN is driven by DIO2 on the board
#define E22_DIO1 2    // D1
#define E22_BUSY 4    // D3
#define E22_NRST 3    // D2
#define E22_SCK SCK
#define E22_NSS SS
#define LORA_RST E22_NRST // do be compatible with other config.h  

// SX126x_V3 alternative definitions - duplicates 433MHz/868MHz
#define SX126x_CS E22_NSS
#define SX126x_IRQ E22_DIO1
#define SX126x_RST E22_NRST
#define SX126x_GPIO E22_BUSY

// Optional GPS module on J8 EXT (off by default; app: Settings > Position and GPS > GPS):
// GPS TX -> J8 pin 6 (DIO, GPIO41), GPS RX -> J8 pin 7 (CLK, GPIO40), power from J8 pin 2 (3V3) and pin 4 (GND).
// J8 pin 6 is also the default 1-Wire pin (OneWire_GPIO 41): use either GPS or 1-Wire, not both.
#define GPS_RX_PIN  41
#define GPS_TX_PIN  40
#define GPS_FALLBACK_RX_PIN 40    // crossed wires: a second scan with RX/TX swapped (once, only if the first finds nothing)
#define GPS_FALLBACK_TX_PIN 41

//#define GPS_BAUDRATE_SOFTCHECK        // GPS Baudratenermittlung wird mit Software Loop geprüft
//#define ENABLE_GPS_UBLOX_FIX          // UBLOX wird fix festgelegt und kein setup gemacht
//#define GPS_BAUDRATE_SETFIX 38400     // Die Baudrate für GPS wird auf FIXWERT gesetzt

// W7 (D6-01): die Flottenvorgaben stehen in src/configuration_default.h.
// Der Include gehoert ans ENDE: was diese Datei oben selbst setzt, hat es
// dann schon gesetzt, und die #ifndef-Waechter dort ueberspringen es.
#include <configuration_default.h>   // W7: Flottenvorgaben, #ifndef -- was oben steht, gewinnt
