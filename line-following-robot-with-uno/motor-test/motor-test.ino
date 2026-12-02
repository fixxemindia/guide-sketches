const int ENA = 5;
const int IN1 = 7;
const int IN2 = 8;
const int IN3 = 9;
const int IN4 = 10;
const int ENB = 6;

// Keeps the average motor voltage near 5.6 V on a 9 V pack.
const int MAX_PWM = 200;
const int TEST_SPEED = 150;

void setMotor(int enablePin, int pinA, int pinB, int speed) {
  speed = constrain(speed, -MAX_PWM, MAX_PWM);
  digitalWrite(pinA, speed > 0 ? HIGH : LOW);
  digitalWrite(pinB, speed < 0 ? HIGH : LOW);
  analogWrite(enablePin, abs(speed));
}

void runFor(const char* label, int left, int right) {
  Serial.println(label);
  setMotor(ENA, IN1, IN2, left);
  setMotor(ENB, IN3, IN4, right);
  delay(1000);
  setMotor(ENA, IN1, IN2, 0);
  setMotor(ENB, IN3, IN4, 0);
  delay(1000);
}

void setup() {
  Serial.begin(9600);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
}

void loop() {
  runFor("Left wheel forward", TEST_SPEED, 0);
  runFor("Left wheel back", -TEST_SPEED, 0);
  runFor("Right wheel forward", 0, TEST_SPEED);
  runFor("Right wheel back", 0, -TEST_SPEED);
  delay(2000);
}
