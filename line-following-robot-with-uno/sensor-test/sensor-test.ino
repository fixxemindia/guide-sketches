const int LEFT_SENSOR = 2;
const int RIGHT_SENSOR = 3;

void setup() {
  Serial.begin(9600);
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);
}

void loop() {
  Serial.print("Left: ");
  Serial.print(digitalRead(LEFT_SENSOR) == HIGH ? "HIGH" : "LOW");
  Serial.print("   Right: ");
  Serial.println(digitalRead(RIGHT_SENSOR) == HIGH ? "HIGH" : "LOW");
  delay(200);
}
