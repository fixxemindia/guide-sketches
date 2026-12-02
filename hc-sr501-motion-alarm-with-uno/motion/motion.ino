const int PIR_PIN = 2;

int lastState = LOW;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.println("Warming up, wait about a minute");
}

void loop() {
  int state = digitalRead(PIR_PIN);

  // Act only when the output changes, not on every pass.
  if (state != lastState) {
    if (state == HIGH) {
      Serial.println("Motion detected");
      digitalWrite(LED_BUILTIN, HIGH);
    } else {
      Serial.println("Motion ended");
      digitalWrite(LED_BUILTIN, LOW);
    }
    lastState = state;
  }

  delay(50);
}
