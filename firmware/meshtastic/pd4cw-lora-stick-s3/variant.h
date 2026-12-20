// PD4CW LoRa Stick: Seeed XIAO ESP32-S3 + Ebyte E22 on the XIAO header pins
// https://github.com/PD4CW/pd4cw-lora-stick

#define LED_POWER 21 // user LED on the XIAO, active low
#define LED_STATE_ON 0

#define BUTTON_PIN 0 // BOOT button on the XIAO
#define BUTTON_NEED_PULLUP

// Slide switch on S3/C3: D0 reads the battery through 100k / 100k
#define BATTERY_PIN 1
#define ADC_CHANNEL ADC1_GPIO1_CHANNEL
#define ADC_MULTIPLIER 2.0
#define BATTERY_SENSE_RESOLUTION_BITS 12

#define HAS_GPS 0

#define HAS_SCREEN 1
#define USE_SSD1306
#define I2C_SDA 43 // D6
#define I2C_SCL 44 // D7

#define USE_SX1262 // E22-900
#define USE_SX1268 // E22-400

#define LORA_SCK 7   // D8
#define LORA_MISO 8  // D9
#define LORA_MOSI 9  // D10
#define LORA_CS 5    // D4
#define LORA_RESET 3 // D2
#define LORA_DIO1 2  // D1
#define LORA_BUSY 4  // D3

#define SX126X_CS LORA_CS
#define SX126X_DIO1 LORA_DIO1
#define SX126X_BUSY LORA_BUSY
#define SX126X_RESET LORA_RESET
#define SX126X_RXEN 6 // D5
#define SX126X_TXEN RADIOLIB_NC
#define SX126X_DIO2_AS_RF_SWITCH // DIO2 drives TXEN on the board
#define SX126X_DIO3_TCXO_VOLTAGE 1.8
