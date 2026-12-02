// Runs once when the board starts or is reset.
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

// Runs over and over again.
void loop() {
  digitalWrite(LED_BUILTIN, HIGH);  // LED on
  delay(1000);                      // wait one second
  digitalWrite(LED_BUILTIN, LOW);   // LED off
  delay(1000);                      // wait one second
}
