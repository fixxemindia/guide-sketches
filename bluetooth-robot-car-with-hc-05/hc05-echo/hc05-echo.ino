#include <SoftwareSerial.h>

const int BT_RX = 2;  // From the HC-05's TXD
const int BT_TX = 3;  // To the HC-05's RXD, through the divider
const long BT_BAUD = 9600;

SoftwareSerial bluetooth(BT_RX, BT_TX);

void setup() {
  Serial.begin(9600);
  bluetooth.begin(BT_BAUD);
  Serial.println("Ready. Send from the phone, or type here.");
}

void loop() {
  if (bluetooth.available() > 0) {
    Serial.write(bluetooth.read());
  }
  if (Serial.available() > 0) {
    bluetooth.write(Serial.read());
  }
}
