#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

// Default I2C Bus (PN532 NFC + Aux I2C modules)
static const uint8_t SDA = 8;
static const uint8_t SCL = 18;

// Shared SPI Bus (2.0" TFT Display + CC1101 Transceiver)
static const uint8_t SS   = 10;
static const uint8_t MOSI = 11;
static const uint8_t MISO = 13;
static const uint8_t SCK  = 12;

// 2.0" TFT Display Driver (ST7789 240x320)
#define USER_SETUP_LOADED 1
#define ST7789_DRIVER 1
#define TFT_WIDTH 240
#define TFT_HEIGHT 320
#define TFT_MOSI 11 // Board silkscreen: SDA
#define TFT_SCLK 12 // Board silkscreen: SCL
#define TFT_CS   10 // Board silkscreen: CS
#define TFT_DC   14 // Board silkscreen: DC
#define TFT_RST  15 // Board silkscreen: RES
#define TFT_BL   16 // Board silkscreen: BLK
#define TFT_BACKLIGHT_ON HIGH
#define SPI_FREQUENCY 40000000
#define SPI_READ_FREQUENCY 20000000

// EC11 Rotary Encoder + K0 Dedicated Back Button
#define HAS_ENCODER 1
#define ENCODER_INA 4  // Board silkscreen: TRA
#define ENCODER_INB 5  // Board silkscreen: TRB
#define ENCODER_KEY 6  // Board silkscreen: PSH
#define SEL_BTN     6  // Board silkscreen: PSH
#define UP_BTN      4  // Board silkscreen: TRA
#define DW_BTN      5  // Board silkscreen: TRB
#define BACK_BTN    7  // Board silkscreen: K0
#define BTN_ACT     LOW

// CC1101 Sub-GHz Transceiver (Shared SPI)
#define USE_CC1101_VIA_SPI
#define CC1101_CS_PIN   9
#define CC1101_GDO0_PIN 3
#define CC1101_SCK_PIN  12
#define CC1101_MISO_PIN 13
#define CC1101_MOSI_PIN 11

// Infrared TX/RX (Harvested Flipper Hardware)
#define LED_PIN   17
#define RX_PIN    21
#define IR_TX_PIN 17
#define IR_RX_PIN 21

// Grove / Aux I2C Port Defaults
#define GROVE_SDA 8
#define GROVE_SCL 18

// Disable hardware battery PMIC checks (uses 100% fallback)
#define NO_BATTERY 1

#endif /* Pins_Arduino_h */
