const int SENSOR_PIN = 2;

int lastReading = -1;

void setup() {
  Serial.begin(9600);
  pinMode(SENSOR_PIN, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  int reading = digitalRead(SENSOR_PIN);

  // The board's LED copies the sensor's output.
  digitalWrite(LED_BUILTIN, reading);

  // Print only when the output changes, not on every pass.
  if (reading != lastReading) {
    Serial.println(reading == HIGH ? "OUT is HIGH" : "OUT is LOW");
    lastReading = reading;
  }

  delay(20);
}
