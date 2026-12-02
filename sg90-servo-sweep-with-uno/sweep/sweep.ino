#include <Servo.h>

Servo myServo;

int pos = 0;

void setup() {
  myServo.attach(9);
}

void loop() {
  // 0° to 180°, one degree every 15 ms
  for (pos = 0; pos <= 180; pos += 1) {
    myServo.write(pos);
    delay(15);
  }
  // and back again
  for (pos = 180; pos >= 0; pos -= 1) {
    myServo.write(pos);
    delay(15);
  }
}
