void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("Pin is LOW");
  delay(3000);

  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("Pin is HIGH");
  delay(3000);
}
