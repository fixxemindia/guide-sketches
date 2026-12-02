const int GAS_PIN = A0;
const int DO_PIN = 2;
const unsigned long WARMUP_SECONDS = 120;
const unsigned long INTERVAL_MS = 1000;

unsigned long lastPrint = 0;

void setup() {
  Serial.begin(9600);
  // Harmless if the module already pulls DO up; needed if it does not.
  pinMode(DO_PIN, INPUT_PULLUP);
}

void loop() {
  if (millis() - lastPrint < INTERVAL_MS) {
    return;
  }
  lastPrint += INTERVAL_MS;

  unsigned long seconds = millis() / 1000;
  if (seconds < WARMUP_SECONDS) {
    Serial.print("warmup_s:");
    Serial.println(WARMUP_SECONDS - seconds);
    return;
  }

  int gas = analogRead(GAS_PIN);
  int doLevel = digitalRead(DO_PIN);

  // The "gas:" and "do:" labels name the lines in the Serial Plotter.
  Serial.print("gas:");
  Serial.print(gas);
  Serial.print(",do:");
  Serial.println(doLevel);
}
