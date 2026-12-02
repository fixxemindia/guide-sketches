#include <OneWire.h>
#include <DallasTemperature.h>

const int ONE_WIRE_PIN = 2;
const unsigned long INTERVAL_MS = 1000;

OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature sensors(&oneWire);

unsigned long lastLog = 0;

void setup() {
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  // Count from the last log, so a slow reading does not stretch the interval.
  if (millis() - lastLog < INTERVAL_MS) {
    return;
  }
  lastLog += INTERVAL_MS;

  sensors.requestTemperatures();
  float celsius = sensors.getTempCByIndex(0);

  if (celsius == DEVICE_DISCONNECTED_C) {
    Serial.println("Probe not found");
    return;
  }

  // The "celsius:" label names the line in the Serial Plotter.
  Serial.print("celsius:");
  Serial.println(celsius);
}
