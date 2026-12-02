#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;

// Most displays answer at 0x3C. Change this to 0x3D if yours does.
const uint8_t OLED_ADDRESS = 0x3C;

// The bar is full at this distance and empty at 0 cm.
const float BAR_FULL_CM = 100.0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Pass the address: left out, the library assumes 0x3D for a 128 × 64 display.
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    while (true) {
    }
  }
  display.setTextColor(SSD1306_WHITE);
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

  display.clearDisplay();
  display.setCursor(0, 0);

  if (distanceCm < 0) {
    display.setTextSize(2);
    display.print(F("No echo"));
  } else {
    display.setTextSize(3);
    display.print(distanceCm, 1);
    display.setTextSize(2);
    display.print(F(" cm"));

    int barWidth = constrain(distanceCm / BAR_FULL_CM * SCREEN_WIDTH, 0, SCREEN_WIDTH);
    display.drawRect(0, 44, SCREEN_WIDTH, 20, SSD1306_WHITE);
    display.fillRect(0, 44, barWidth, 20, SSD1306_WHITE);
  }

  display.display();
  delay(200);
}
