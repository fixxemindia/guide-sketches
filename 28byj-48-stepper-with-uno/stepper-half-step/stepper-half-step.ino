const int IN_PINS[4] = {8, 9, 10, 11};
const long HALF_STEPS_PER_TURN = 4096;

// Milliseconds per half step. 2 is a starting value: raise it if the motor stalls, never go below 1.
const unsigned int STEP_DELAY_MS = 2;

// Columns are IN1 to IN4. Rows are A, AB, B, BC, C, CD, D, DA.
const byte SEQUENCE[8][4] = {
  {1, 0, 0, 0},
  {1, 1, 0, 0},
  {0, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 1},
  {1, 0, 0, 1},
};

int phase = 0;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(IN_PINS[i], OUTPUT);
  }
  release();
}

void loop() {
  turnDegrees(90);
  release();
  delay(1000);

  turnDegrees(-90);
  release();
  delay(1000);
}

// direction is 1 for one way, -1 for the other.
void stepMotor(int direction) {
  phase = (phase + direction + 8) % 8;
  for (int i = 0; i < 4; i++) {
    digitalWrite(IN_PINS[i], SEQUENCE[phase][i]);
  }
  delay(STEP_DELAY_MS);
}

void turnDegrees(float angle) {
  long steps = lround(fabs(angle) * HALF_STEPS_PER_TURN / 360.0);
  int direction = angle < 0 ? -1 : 1;
  for (long i = 0; i < steps; i++) {
    stepMotor(direction);
  }
}

// Switch every coil off so the motor stops drawing current.
void release() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(IN_PINS[i], LOW);
  }
}
