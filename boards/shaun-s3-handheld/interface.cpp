#include "interface.h"
#include "pins_arduino.h"
#include <Arduino.h>

static int lastStateA = HIGH;
static unsigned long lastDebounceMs = 0;

void initControls() {
    pinMode(ENCODER_INA, INPUT_PULLUP);
    pinMode(ENCODER_INB, INPUT_PULLUP);
    pinMode(ENCODER_KEY, INPUT_PULLUP);
    pinMode(BACK_BTN, INPUT_PULLUP);
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, TFT_BACKLIGHT_ON);
    lastStateA = digitalRead(ENCODER_INA);
}

// Returns direction/key state cleanly with basic bounce filtering
int readEncoderDelta() {
    int stateA = digitalRead(ENCODER_INA);
    int delta = 0;
    if (stateA != lastStateA && stateA == LOW) {
        if (digitalRead(ENCODER_INB) != stateA) {
            delta = 1;  // Clockwise
        } else {
            delta = -1; // Counter-clockwise
        }
    }
    lastStateA = stateA;
    return delta;
}

bool readSelectPressed() {
    if (digitalRead(SEL_BTN) == BTN_ACT) {
        if (millis() - lastDebounceMs > 180) {
            lastDebounceMs = millis();
            return true;
        }
    }
    return false;
}

bool readBackPressed() {
    if (digitalRead(BACK_BTN) == BTN_ACT) {
        if (millis() - lastDebounceMs > 180) {
            lastDebounceMs = millis();
            return true;
        }
    }
    return false;
}
