#include "core/bus_HAL.h"
#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include <Arduino.h>
#include <interface.h>

static volatile int8_t encAccum = 0;
static volatile uint8_t encLastState = 0;

static void IRAM_ATTR encoderISR() {
    static const int8_t transTable[16] = {
         0, -1,  1,  0,
         1,  0,  0, -1,
        -1,  0,  0,  1,
         0,  1, -1,  0
    };
    uint8_t state = (digitalRead(ENCODER_INA) << 1) | digitalRead(ENCODER_INB);
    uint8_t idx = (encLastState << 2) | state;
    encAccum += transTable[idx & 0x0F];
    encLastState = state;
}

void _setup_gpio() {
    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)18}; // sda, scl (PN532 NFC)
    bruceConfigPins.irTx = 17;
    bruceConfigPins.irRx = 21;
    bruceConfigPins.rotation = 1;
    bruceConfigPins.badusb_bus = {(gpio_num_t)-1, (gpio_num_t)-1};

    // Onboard 1-bit SD_MMC slot (sck/CLK=39, miso/D0=40, mosi/CMD=38, cs=-1)
    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)SDCARD_SCK, (gpio_num_t)SDCARD_MISO, (gpio_num_t)SDCARD_MOSI, (gpio_num_t)-1
    };

    // Shared SPI bus (sck=12, miso=13, mosi=11)
    bruceConfigPins.outer_bus = {(gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)9};
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)9, (gpio_num_t)3, (gpio_num_t)-1
    }; // sck, miso, mosi, cs, gdo0, gdo2
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)NRF24_SS_PIN, (gpio_num_t)NRF24_CE_PIN
    }; // sck, miso, mosi, cs(ss), ce
    bruceConfigPins.PN532_bus = {
        (gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1, (gpio_num_t)-1
    }; // PN532 is on I2C, not SPI

    // Park all shared SPI CS lines HIGH (and nRF24 CE LOW) before display/radio init
    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);
    pinMode(CC1101_CS_PIN, OUTPUT);
    digitalWrite(CC1101_CS_PIN, HIGH);
    pinMode(NRF24_SS_PIN, OUTPUT);
    digitalWrite(NRF24_SS_PIN, HIGH);
    pinMode(NRF24_CE_PIN, OUTPUT);
    digitalWrite(NRF24_CE_PIN, LOW);
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);

    pinMode(ENCODER_INA, INPUT_PULLUP);
    pinMode(ENCODER_INB, INPUT_PULLUP);
    pinMode(ENCODER_KEY, INPUT_PULLUP);
    pinMode(BACK_BTN, INPUT_PULLUP);

    encLastState = (digitalRead(ENCODER_INA) << 1) | digitalRead(ENCODER_INB);
    attachInterrupt(digitalPinToInterrupt(ENCODER_INA), encoderISR, CHANGE);
    attachInterrupt(digitalPinToInterrupt(ENCODER_INB), encoderISR, CHANGE);
}

void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

void InputHandler(void) {
    // 1. EC11 Rotary Encoder (4 quadrature edges per click; change 4 -> 2 if half-step)
    if (encAccum >= 4) {
        encAccum -= 4;
        NextPress = true;
        AnyKeyPress = true;
    } else if (encAccum <= -4) {
        encAccum += 4;
        PrevPress = true;
        AnyKeyPress = true;
    }

    // 2. PSH Center Select Button (edge-detected + LongPress support)
    static bool selDown = false;
    static bool selLongFired = false;
    static unsigned long selPressTime = 0;

    bool selNow = (digitalRead(ENCODER_KEY) == BTN_ACT);
    if (selNow && !selDown) {
        selDown = true;
        selLongFired = false;
        selPressTime = millis();
    } else if (selNow && selDown && !selLongFired && (millis() - selPressTime >= 600)) {
        selLongFired = true;
        LongPress = true;
        SelPress = true;
        AnyKeyPress = true;
    } else if (!selNow && selDown) {
        if (!selLongFired && (millis() - selPressTime >= 30)) {
            SelPress = true;
            AnyKeyPress = true;
        }
        selDown = false;
    }

    // 3. K0 Back / Escape Button (edge-detected)
    static bool backDown = false;
    static unsigned long backPressTime = 0;

    bool backNow = (digitalRead(BACK_BTN) == BTN_ACT);
    if (backNow && !backDown) {
        backDown = true;
        backPressTime = millis();
    } else if (!backNow && backDown) {
        if (millis() - backPressTime >= 30) {
            EscPress = true;
            AnyKeyPress = true;
        }
        backDown = false;
    }
}

void powerOff() {}

void checkReboot() {}
