#include <interface.h>
#include "core/powerSave.h"
#include "hal/device.h"

// Debounce / long-press tracking for single-button fallback + optional UP/DOWN switches
static unsigned long selPressStart = 0;
static bool selHandledLong = false;
static unsigned long lastNavPress = 0;

/***************************************************************************************
** Function name: _setup_gpio()
** Description:   Initial hardware setup before Bruce initializes the display.
***************************************************************************************/
void _setup_gpio() {
  // 1. Power up Vext rail (3.3V for ST7735 TFT + UC6580 GNSS)
  pinMode(VEXT_PIN, OUTPUT);
  digitalWrite(VEXT_PIN, HIGH);

  // 2. Turn on TFT backlight early
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // 3. Keep V2.3 KCT8103L PA/LNA front-end powered OFF until explicitly used
  pinMode(LORA_VFEM, OUTPUT);
  digitalWrite(LORA_VFEM, LOW);
  pinMode(LORA_PA_CSD, OUTPUT);
  digitalWrite(LORA_PA_CSD, LOW);
  pinMode(LORA_PA_CTX, OUTPUT);
  digitalWrite(LORA_PA_CTX, LOW);

  // Let Vext stabilize before TFT_eSPI runs its init sequence
  delay(100);

  // 4. Configure buttons (safe INPUT_PULLUP even if UP/DOWN aren't wired yet)
  pinMode(SEL_BTN, INPUT_PULLUP);
  pinMode(UP_BTN, INPUT_PULLUP);
  pinMode(DW_BTN, INPUT_PULLUP);

  // 5. Battery ADC control
  pinMode(ADC_CTRL_PIN, OUTPUT);
  digitalWrite(ADC_CTRL_PIN, LOW);

  // 6. Map Bruce runtime peripheral buses
  bruceConfigPins.i2c_bus  = {(gpio_num_t)GROVE_SDA, (gpio_num_t)GROVE_SCL};
  bruceConfigPins.uart_bus = {(gpio_num_t)GPS_RX_PIN, (gpio_num_t)GPS_TX_PIN};
  bruceConfigPins.gps_bus  = {(gpio_num_t)GPS_RX_PIN, (gpio_num_t)GPS_TX_PIN};

  bruceConfigPins.irTx = LED_IR_TX;
  bruceConfigPins.irRx = LED_IR_RX;
  bruceConfigPins.rfTx = -1;
  bruceConfigPins.rfRx = -1;

  // External SPI modules (CC1101 / NRF24 / SD) left unassigned until you wire them
  bruceConfigPins.outer_bus  = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};
  bruceConfigPins.PN532_bus  = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};
  bruceConfigPins.CC1101_bus = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};
  bruceConfigPins.NRF24_bus  = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};
  bruceConfigPins.SDCARD_bus = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};

  bruceConfigPins.rotation  = 1;
  bruceConfig.colorInverted = 0;
}

/***************************************************************************************
** Function name: _post_setup_gpio()
***************************************************************************************/
void _post_setup_gpio() {
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
}

/***************************************************************************************
** Function name: _setBrightness()
***************************************************************************************/
void _setBrightness(uint8_t brightval) {
  pinMode(TFT_BL, OUTPUT);
  if (brightval == 0) {
    digitalWrite(TFT_BL, LOW);
  } else {
    analogWrite(TFT_BL, map(brightval, 0, 100, 30, 255));
  }
}

/***************************************************************************************
** Function name: InputHandler()
** Description:   Short press USER = Select, Long press USER (>600ms) = Esc/Back.
**                UP_BTN = PrevPress, DW_BTN = NextPress.
***************************************************************************************/
void InputHandler(void) {
  unsigned long now = millis();

  // Onboard USER button (short press = Select, long press = Back/Esc)
  if (digitalRead(SEL_BTN) == BTN_ACT) {
    if (selPressStart == 0) {
      selPressStart = now;
      selHandledLong = false;
    } else if (!selHandledLong && (now - selPressStart) > 600) {
      EscPress = true;
      AnyKeyPress = true;
      selHandledLong = true;
    }
  } else if (selPressStart != 0) {
    if (!selHandledLong && (now - selPressStart) > 35) {
      SelPress = true;
      AnyKeyPress = true;
    }
    selPressStart = 0;
    selHandledLong = false;
  }

  // Optional external UP / DOWN tactile buttons wired to GND
  if ((now - lastNavPress) > 160) {
    if (digitalRead(UP_BTN) == BTN_ACT) {
      PrevPress = true;
      AnyKeyPress = true;
      lastNavPress = now;
    } else if (digitalRead(DW_BTN) == BTN_ACT) {
      NextPress = true;
      AnyKeyPress = true;
      lastNavPress = now;
    }
  }
}

/***************************************************************************************
** Function name: getBattery()
** Description:   Reads VBAT via GPIO 1 with ADC_CTRL (GPIO 2) pulsed HIGH.
***************************************************************************************/
int getBattery() {
  digitalWrite(ADC_CTRL_PIN, HIGH);
  delay(5);
  uint32_t mv = analogReadMilliVolts(VBAT_PIN);
  digitalWrite(ADC_CTRL_PIN, LOW);

  // Heltec V2 battery divider ratio (~4.9x on Tracker family; calibrate if reading is off)
  float volts = (mv * 4.9f) / 1000.0f;
  int pct = (int)((volts - 3.30f) / (4.20f - 3.30f) * 100.0f);
  if (pct > 100) pct = 100;
  if (pct < 0) pct = 0;
  return pct;
}

void powerOff() {
  digitalWrite(TFT_BL, LOW);
  digitalWrite(VEXT_PIN, LOW);
  esp_deep_sleep_start();
}

void checkReboot() {}
