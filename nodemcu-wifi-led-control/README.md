# Control the NodeMCU's LED from your phone over Wi-Fi

Sketches from the FIXXEM guide [Control the NodeMCU's LED from your phone over Wi-Fi](https://fixxem.com/guides/nodemcu-wifi-led-control).

## Board

NodeMCU ESP8266 with the CP2102 USB chip (in Arduino IDE: **Tools › Board › NodeMCU 1.0 (ESP-12E Module)**)

## Libraries

- The ESP8266 core, **esp8266 by ESP8266 Community**, from the Boards Manager

The guide names no library versions.

## Wiring

No wiring: the sketch uses the built-in LED on GPIO2 (D4). The parts of the board it uses are in [The board](https://fixxem.com/guides/nodemcu-wifi-led-control#the-board).

## Sketches

Upload them in this order. Each folder opens directly in the Arduino IDE.

| Sketch | Guide section |
| --- | --- |
| [`led-check.ino`](led-check/led-check.ino) | [Step 1: find which level lights the LED](https://fixxem.com/guides/nodemcu-wifi-led-control#step-1-find-which-level-lights-the-led) |
| [`wifi-led.ino`](wifi-led/wifi-led.ino) | [Step 2: upload the web server](https://fixxem.com/guides/nodemcu-wifi-led-control#step-2-upload-the-web-server) |

## Wi-Fi

Replace `YOUR_WIFI_NAME` and `YOUR_WIFI_PASSWORD` with your 2.4 GHz network's name and password before you upload, and remove them again before you share the sketch.
