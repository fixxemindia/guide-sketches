#include <SoftwareSerial.h>

const int BT_RX = 2;  // From the HC-05's TXD
const int BT_TX = 3;  // To the HC-05's RXD, through the divider
const long BT_BAUD = 9600;

const int ENA = 5;
const int IN1 = 7;
const int IN2 = 8;
const int IN3 = 9;
const int IN4 = 10;
const int ENB = 6;

// Keeps the average motor voltage near 5.6 V on a 9 V pack.
const int MAX_PWM = 200;

// The car stops when no drive command has arrived for this long.
const unsigned long COMMAND_TIMEOUT_MS = 500;

SoftwareSerial bluetooth(BT_RX, BT_TX);

int driveSpeed = 150;
char motion = 'S';
unsigned long lastCommandAt = 0;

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

void applyMotion() {
  switch (motion) {
    case 'F':
      drive(driveSpeed, driveSpeed);
      break;
    case 'B':
      drive(-driveSpeed, -driveSpeed);
      break;
    case 'L':
      drive(-driveSpeed, driveSpeed);
      break;
    case 'R':
      drive(driveSpeed, -driveSpeed);
      break;
    default:
      drive(0, 0);
      break;
  }
}

void handleCommand(char command) {
  switch (command) {
    case 'F':
    case 'f':
      motion = 'F';
      break;
    case 'B':
    case 'b':
      motion = 'B';
      break;
    case 'L':
    case 'l':
      motion = 'L';
      break;
    case 'R':
    case 'r':
      motion = 'R';
      break;
    case 'S':
    case 's':
      motion = 'S';
      break;
    default:
      if (command >= '0' && command <= '9') {
        driveSpeed = (command - '0') * MAX_PWM / 9;
        Serial.print("Speed: ");
        Serial.println(driveSpeed);
        applyMotion();
      }
      return;
  }

  lastCommandAt = millis();
  Serial.print("Command: ");
  Serial.println(motion);
  applyMotion();
}

void setup() {
  Serial.begin(9600);
  bluetooth.begin(BT_BAUD);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
  drive(0, 0);
  Serial.println("Ready");
}

void loop() {
  while (bluetooth.available() > 0) {
    handleCommand((char)bluetooth.read());
  }
  while (Serial.available() > 0) {
    handleCommand((char)Serial.read());
  }

  if (motion != 'S' && millis() - lastCommandAt > COMMAND_TIMEOUT_MS) {
    motion = 'S';
    applyMotion();
    Serial.println("No command: stop");
  }
}
