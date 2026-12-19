// One servo at a time. Serial commands:
//   1 red floor   2 blue lift   3 flag   c center (1500 us)   + -  move 10 us   0  release
// Center each servo before its horn goes on. Write down the pulse at each end of travel.
#include <Servo.h>
#include "pins.h"

const uint8_t PIN_SV[3] = {PIN_SERVO_RED, PIN_SERVO_BLUE, PIN_SERVO_FLAG};
const char *const NAME[3] = {"SV1 red floor", "SV2 blue lift", "SV3 flag"};
Servo sv;
int sel = -1, us = 1500;

void apply() {
  if (sel < 0) return;
  us = constrain(us, 1000, 2000);
  sv.writeMicroseconds(us);
  Serial.print(NAME[sel]); Serial.print(" "); Serial.print(us); Serial.println(" us");
}

void setup() { Serial.begin(115200); }

void loop() {
  int c = Serial.read();
  if (c >= '1' && c <= '3') {
    if (sv.attached()) sv.detach();
    sel = c - '1'; us = 1500;
    sv.attach(PIN_SV[sel]); apply();
  }
  else if (c == 'c') { us = 1500; apply(); }
  else if (c == '+') { us += 10; apply(); }
  else if (c == '-') { us -= 10; apply(); }
  else if (c == '0') { if (sv.attached()) sv.detach(); sel = -1; Serial.println("released"); }
}
