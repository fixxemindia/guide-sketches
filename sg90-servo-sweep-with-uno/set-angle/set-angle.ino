#include <Servo.h>

const int SERVO_PIN = 9;

Servo myServo;

void setup() {
  Serial.begin(9600);
  myServo.attach(SERVO_PIN);
  myServo.write(90);
  Serial.println("Type an angle from 0 to 180");
}

void loop() {
  if (Serial.available() > 0) {
    // Skip anything that cannot start a number, such as an empty line.
    int next = Serial.peek();
    if (!isDigit(next) && next != '-') {
      Serial.read();
      return;
    }

    int angle = Serial.parseInt();
    // Throw away the line ending, so it is not read as a second number.
    while (Serial.available() > 0) {
      Serial.read();
    }

    angle = constrain(angle, 0, 180);
    myServo.write(angle);
    Serial.print("Angle: ");
    Serial.println(angle);
  }
}
