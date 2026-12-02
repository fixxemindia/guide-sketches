const int LEFT_SENSOR = 2;
const int RIGHT_SENSOR = 3;

const int ENA = 5;
const int IN1 = 7;
const int IN2 = 8;
const int IN3 = 9;
const int IN4 = 10;
const int ENB = 6;

// The reading sensor-test.ino gave over the black tape.
const int LINE = HIGH;

// Keeps the average motor voltage near 5.6 V on a 9 V pack.
const int MAX_PWM = 200;
const int BASE_SPEED = 140;
const int TURN_SPEED = 170;

void setMotor(int enablePin, int pinA, int pinB, int speed) {
  speed = constrain(speed, -MAX_PWM, MAX_PWM);
  digitalWrite(pinA, speed > 0 ? HIGH : LOW);
  digitalWrite(pinB, speed < 0 ? HIGH : LOW);
  analogWrite(enablePin, abs(speed));
}

void drive(int left, int right) {
  setMotor(ENA, IN1, IN2, left);
  setMotor(ENB, IN3, IN4, right);
}

void setup() {
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
  drive(0, 0);
  // Time to set the robot down on the line.
  delay(3000);
}

void loop() {
  bool leftOnLine = digitalRead(LEFT_SENSOR) == LINE;
  bool rightOnLine = digitalRead(RIGHT_SENSOR) == LINE;

  if (leftOnLine && rightOnLine) {
    drive(0, 0);
  } else if (leftOnLine) {
    drive(0, TURN_SPEED);
  } else if (rightOnLine) {
    drive(TURN_SPEED, 0);
  } else {
    drive(BASE_SPEED, BASE_SPEED);
  }
}
