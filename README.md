# FIXXEM guide sketches

Arduino and ESP32 sketches from the FIXXEM build guides.

From FIXXEM: electronic parts and practical build guides for makers in India.

Each folder holds the sketches for one guide, with a README that names the board, the libraries and the guide's wiring section. Read every guide at [fixxem.com/guides](https://fixxem.com/guides), and how the guides are prepared and tested at [fixxem.com/how-we-test](https://fixxem.com/how-we-test).

## Arduino basics

Start from the topic guide: [Arduino for beginners in India: which board, what to buy, your first upload](https://fixxem.com/guides/arduino-for-beginners-in-india).

| Guide | Type | Level | Sketches |
| --- | --- | --- | --- |
| [Upload your first sketch to an Uno R3 compatible board: CH340 driver, port and Blink](blink-the-uno-r3-led/) | How-to | Beginner | `blink.ino` |
| [Turn a 28BYJ-48 stepper motor with the ULN2003 board](28byj-48-stepper-with-uno/) | How-to | Intermediate | `stepper-half-step.ino` |
| [Measure distance with an HC-SR04 and an Uno R3](hc-sr04-distance-with-uno/) | How-to | Beginner | `distance.ino` |
| [Detect movement with an HC-SR501 PIR sensor](hc-sr501-motion-alarm-with-uno/) | How-to | Beginner | `motion.ino` |
| [IR sensor with Arduino: wire an HW-201 module to an Uno R3 and read it](ir-sensor-with-arduino/) | How-to | Beginner | `ir-sensor.ino` |
| [Switch a low-voltage load with a relay module](relay-module-switching-with-uno/) | How-to | Intermediate | `relay-toggle.ino` |
| [Sweep an SG90 servo with an Uno R3](sg90-servo-sweep-with-uno/) | How-to | Beginner | `sweep.ino`, `set-angle.ino` |
| [Log temperature with a DS18B20 probe](ds18b20-temperature-logging-with-uno/) | Project | Beginner | `temperature-log.ino` |
| [Show the HC-SR04 distance on an OLED display](hc-sr04-distance-on-oled/) | Project | Intermediate | `distance-oled.ino` |

## ESP32

Start from the topic guide: [ESP32 in India: boards, setup, Wi-Fi and projects](https://fixxem.com/guides/esp32-in-india).

| Guide | Type | Level | Sketches |
| --- | --- | --- | --- |
| [Serve live temperature and humidity from an ESP32](esp32-dht22-web-dashboard/) | Project | Advanced | `dht22-dashboard.ino` |
| [Control the NodeMCU's LED from your phone over Wi-Fi](nodemcu-wifi-led-control/) | Project | Intermediate | `led-check.ino`, `wifi-led.ino` |

## Student projects

Start from the topic guide: [ESP32 final-year project ideas for ECE and EEE students](https://fixxem.com/guides/esp32-final-year-project-ideas).

| Guide | Type | Level | Sketches |
| --- | --- | --- | --- |
| [Build a gas leakage alarm with an MQ-2 sensor and an Uno R3](gas-leakage-detector-with-mq-2/) | Project | Intermediate | `mq2-readings.ino`, `gas-alarm.ino` |

## Robots

| Guide | Type | Level | Sketches |
| --- | --- | --- | --- |
| [Build a Bluetooth-controlled robot car with an HC-05 and an L298N](bluetooth-robot-car-with-hc-05/) | Project | Intermediate | `hc05-echo.ino`, `bluetooth-car.ino` |
| [Build a two-sensor line-following robot](line-following-robot-with-uno/) | Project | Advanced | `motor-test.ino`, `sensor-test.ino`, `line-follower.ino` |

## Using a sketch

Each sketch sits in a folder with its own name, so the Arduino IDE opens it as it is. Follow the guide for the wiring before you upload, and unplug the board before you change any wiring.

## Licence

MIT, see [LICENSE](LICENSE). Two sketches are based on Arduino examples that their authors placed in the public domain, and one follows a start-up check from an Adafruit library example under the BSD licence; each folder's NOTICE.md gives the source:

- [blink-the-uno-r3-led/NOTICE.md](blink-the-uno-r3-led/NOTICE.md)
- [sg90-servo-sweep-with-uno/NOTICE.md](sg90-servo-sweep-with-uno/NOTICE.md)
- [hc-sr04-distance-on-oled/NOTICE.md](hc-sr04-distance-on-oled/NOTICE.md)

The libraries the sketches use are not included; install them from the Arduino IDE under their own licences.
