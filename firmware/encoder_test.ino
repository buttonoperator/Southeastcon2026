// Prints all four encoder counts. Send z to zero them.
// Turn each wheel 10 full turns by hand. Expect about 7000 counts.
#include <Encoder.h>
#include "pins.h"

Encoder enc[4] = {
  Encoder(PIN_ENC_A[0], PIN_ENC_B[0]), Encoder(PIN_ENC_A[1], PIN_ENC_B[1]),
  Encoder(PIN_ENC_A[2], PIN_ENC_B[2]), Encoder(PIN_ENC_A[3], PIN_ENC_B[3])};

void setup() {
  for (int i = 0; i < 4; i++) { pinMode(PIN_PWM[i], OUTPUT); digitalWrite(PIN_PWM[i], LOW); }
  Serial.begin(115200);
}

void loop() {
  if (Serial.read() == 'z') for (int i = 0; i < 4; i++) enc[i].write(0);
  for (int i = 0; i < 4; i++) {
    Serial.print(MOTOR_NAME[i]); Serial.print(": "); Serial.print(enc[i].read()); Serial.print("   ");
  }
  Serial.println();
  delay(200);
}
