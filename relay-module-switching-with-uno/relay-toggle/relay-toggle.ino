const int RELAY_PINS[2] = {7, 8};

// The module's inputs are active low.
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 2; i++) {
    // Set the level before the pin becomes an output, so the relay stays off at reset.
    digitalWrite(RELAY_PINS[i], RELAY_OFF);
    pinMode(RELAY_PINS[i], OUTPUT);
  }
}

void loop() {
  for (int i = 0; i < 2; i++) {
    Serial.print("Relay ");
    Serial.print(i + 1);
    Serial.println(" on");
    digitalWrite(RELAY_PINS[i], RELAY_ON);
    delay(2000);

    Serial.print("Relay ");
    Serial.print(i + 1);
    Serial.println(" off");
    digitalWrite(RELAY_PINS[i], RELAY_OFF);
    delay(2000);
  }
}
