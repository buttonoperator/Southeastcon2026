// Prints the start button state and the battery voltage from the divider.
#include "pins.h"

void setup() {
  pinMode(PIN_START, INPUT_PULLUP);
  analogReadResolution(12);
  Serial.begin(115200);
}

void loop() {
  float v = analogRead(PIN_VBAT) * 3.3f / 4095.0f * VBAT_PER_VOLT;
  Serial.print(digitalRead(PIN_START) == LOW ? "start: pressed   " : "start: open      ");
  Serial.print("battery: "); Serial.print(v, 2); Serial.println(" V");
  delay(200);
}
