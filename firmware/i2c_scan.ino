// Scans each sensor on its own. Expect red 0x29, blue 0x29, IMU 0x4A.
#include <Wire.h>
#include "pins.h"

void scan(TwoWire &bus, const char *label) {
  Serial.print(label); Serial.print(": ");
  int found = 0;
  for (uint8_t a = 8; a < 120; a++) {
    bus.beginTransmission(a);
    if (bus.endTransmission() == 0) { Serial.print("0x"); Serial.print(a, HEX); Serial.print(" "); found++; }
  }
  Serial.println(found ? "" : "nothing found");
}

void setup() {
  // LOW holds a ToF sensor in shutdown. HIGH on an open-drain pin only releases the line.
  pinMode(PIN_XSHUT_RED, OUTPUT_OPENDRAIN);  digitalWrite(PIN_XSHUT_RED, LOW);
  pinMode(PIN_XSHUT_BLUE, OUTPUT_OPENDRAIN); digitalWrite(PIN_XSHUT_BLUE, LOW);
  pinMode(PIN_IMU_INT, INPUT_PULLUP);
  pinMode(PIN_IMU_RST, OUTPUT_OPENDRAIN);    digitalWrite(PIN_IMU_RST, LOW);
  delay(10); digitalWrite(PIN_IMU_RST, HIGH); delay(500);
  Wire.begin(); Wire1.begin();
  Serial.begin(115200);
}

void loop() {
  digitalWrite(PIN_XSHUT_RED, HIGH);  delay(10); scan(Wire, "Red ToF (bus 0)");
  digitalWrite(PIN_XSHUT_RED, LOW);   delay(10);
  digitalWrite(PIN_XSHUT_BLUE, HIGH); delay(10); scan(Wire, "Blue ToF (bus 0)");
  digitalWrite(PIN_XSHUT_BLUE, LOW);  delay(10);
  scan(Wire1, "IMU (bus 1)");
  Serial.println();
  delay(2000);
}
