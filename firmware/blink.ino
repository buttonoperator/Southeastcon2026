// Blinks the onboard LED (pin 13) at 1 Hz and holds every motor PWM line low.
#include "pins.h"

void setup() {
  for (int i = 0; i < 4; i++) { pinMode(PIN_PWM[i], OUTPUT); digitalWrite(PIN_PWM[i], LOW); }
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  digitalToggle(LED_BUILTIN);
  Serial.println(millis() / 1000);
  delay(500);
}
