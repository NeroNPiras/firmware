#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

#define USB_VID 0x303a
#define USB_PID 0x1001

// Standard ESP32-S3 Arduino defaults
static const uint8_t TX = 43;
static const uint8_t RX = 44;

static const uint8_t SDA = 43;
static const uint8_t SCL = 44;

static const uint8_t SS   = 8;
static const uint8_t MOSI = 10;
static const uint8_t MISO = 11;
static const uint8_t SCK  = 9;

#define LED_BUILTIN 18

// ==================== Heltec Wireless Tracker V2.3 Hardware ====================
#define VEXT_PIN      3   // Active HIGH: powers ST7735 TFT + UC6580 GNSS
#define VBAT_PIN      1   // Battery voltage ADC input
#define ADC_CTRL_PIN  2   // Active HIGH: enables battery voltage divider

// KCT8103L PA/LNA FEM control pins (DO NOT reuse for external modules)
#define LORA_PA_CSD   4
#define LORA_PA_CTX   5
#define LORA_VFEM     7

// Onboard SX1262 LoRa
#define LORA_CS       8
#define LORA_SCK      9
#define LORA_MOSI     10
#define LORA_MISO     11
#define LORA_RST      12
#define LORA_BUSY     13
#define LORA_DIO1     14

// Onboard UC6580 GNSS
#define GPS_RX_PIN    33  // Connected to UC6580 TX
#define GPS_TX_PIN    34  // Connected to UC6580 RX

// ==================== Bruce UI & Expansion Pins ====================
// USER button is onboard (GPIO 0). Wire optional momentary switches to GND on 17 & 48.
#define SEL_BTN       0
#define UP_BTN        17
#define DW_BTN        48
#define BTN_ACT       LOW

// External I2C (e.g. PN532) — UART0 pins are free when using native USB-CDC
#define GROVE_SDA     43
#define GROVE_SCL     44

// Spare header GPIOs for IR LED / receiver (verify free pins on your V2.3 silkscreen)
#define LED_IR_TX     15
#define LED_IR_RX     16

#endif /* Pins_Arduino_h */
