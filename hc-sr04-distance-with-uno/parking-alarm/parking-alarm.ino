const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int BUZZER_PIN = 8;

// Beeping starts below WARN_CM and turns into a steady tone at STOP_CM.
const float WARN_CM = 100.0;
const float STOP_CM = 20.0;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

float measureCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Give up after 30 ms: about 10 m there and back, or 5 m to the object.
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1;
  }
  return duration * 0.0343 / 2;
}

void loop() {
  float distanceCm = measureCm();

  if (distanceCm < 0 || distanceCm >= WARN_CM) {
    Serial.println("Clear");
    digitalWrite(BUZZER_PIN, LOW);
    delay(200);
  } else if (distanceCm <= STOP_CM) {
    Serial.println("Stop");
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
  } else {
    Serial.print("Distance: ");
    Serial.print(distanceCm);
    Serial.println(" cm");
    // The pause between beeps shrinks from 500 ms at WARN_CM to 50 ms at STOP_CM.
    long pauseMs = map(distanceCm, STOP_CM, WARN_CM, 50, 500);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(50);
    digitalWrite(BUZZER_PIN, LOW);
    delay(pauseMs);
  }
}
