# Build a Bluetooth-controlled robot car with an HC-05 and an L298N

Sketches from the FIXXEM guide [Build a Bluetooth-controlled robot car with an HC-05 and an L298N](https://fixxem.com/guides/bluetooth-robot-car-with-hc-05).

## Board

Uno R3 compatible board (in Arduino IDE: **Tools › Board › Arduino AVR Boards › Arduino Uno**)

## Libraries

- SoftwareSerial, which comes with the Arduino IDE

The guide names no library versions.

## Wiring

Wire the parts as shown in [Wiring](https://fixxem.com/guides/bluetooth-robot-car-with-hc-05#wiring) before you upload.

## Sketches

Upload them in this order. Each folder opens directly in the Arduino IDE.

| Sketch | Guide section |
| --- | --- |
| [`hc05-echo.ino`](hc05-echo/hc05-echo.ino) | [Step 1: check the Bluetooth link](https://fixxem.com/guides/bluetooth-robot-car-with-hc-05#step-1-check-the-bluetooth-link) |
| [`bluetooth-car.ino`](bluetooth-car/bluetooth-car.ino) | [Step 2: drive the car](https://fixxem.com/guides/bluetooth-robot-car-with-hc-05#step-2-drive-the-car) |
