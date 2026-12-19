// Wheels off the ground. Serial commands:
//   1 2 3 4  run one motor     a  run all four     r  reverse     + -  duty by 5 %     s or space  stop
// Every run ends after 3 s. A motor that gives no counts for 0.5 s stops everything.
#include <Encoder.h>
#include "pins.h"

Encoder enc[4] = {
  Encoder(PIN_ENC_A[0], PIN_ENC_B[0]), Encoder(PIN_ENC_A[1], PIN_ENC_B[1]),
  Encoder(PIN_ENC_A[2], PIN_ENC_B[2]), Encoder(PIN_ENC_A[3], PIN_ENC_B[3])};

int dutyPct = 10;
bool reverseDir = false;
bool running[4] = {false, false, false, false};
long lastCount[4];
elapsedMillis sinceStart, sinceCheck;

void stopAll(const char *why) {
  for (int i = 0; i < 4; i++) { analogWrite(PIN_PWM[i], 0); running[i] = false; }
  Serial.print("stop: "); Serial.println(why);
}

void start(int first, int last) {
  stopAll("new command");
  for (int i = first; i <= last; i++) {
    enc[i].write(0); lastCount[i] = 0; running[i] = true;
    digitalWrite(PIN_DIR[i], reverseDir ? HIGH : LOW);
    analogWrite(PIN_PWM[i], dutyPct * 255 / 100);
  }
  sinceStart = 0; sinceCheck = 0;
}

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(PIN_DIR[i], OUTPUT); pinMode(PIN_PWM[i], OUTPUT);
    analogWriteFrequency(PIN_PWM[i], PWM_HZ);
    analogWrite(PIN_PWM[i], 0);
  }
  Serial.begin(115200);
}

void loop() {
  int c = Serial.read();
  if (c >= '1' && c <= '4') start(c - '1', c - '1');
  else if (c == 'a') start(0, 3);
  else if (c == 'r') { reverseDir = !reverseDir; stopAll(reverseDir ? "DIR now high" : "DIR now low"); }
  else if (c == '+') { dutyPct = min(dutyPct + 5, 40); Serial.println(dutyPct); }
  else if (c == '-') { dutyPct = max(dutyPct - 5, 5); Serial.println(dutyPct); }
  else if (c == 's' || c == ' ') stopAll("command");

  bool any = running[0] || running[1] || running[2] || running[3];
  if (!any) return;
  if (sinceStart > 3000) { stopAll("3 s limit"); return; }
  if (sinceCheck > 500) {
    sinceCheck = 0;
    for (int i = 0; i < 4; i++) {
      if (!running[i]) continue;
      long n = enc[i].read();
      Serial.print(MOTOR_NAME[i]); Serial.print(": "); Serial.print(n);
      Serial.print(" counts, "); Serial.print((n - lastCount[i]) * 120.0f / COUNTS_PER_REV, 0); Serial.println(" rpm");
      if (n == lastCount[i]) { stopAll("no counts, stalled motor or open encoder wire"); return; }
      lastCount[i] = n;
    }
  }
}
