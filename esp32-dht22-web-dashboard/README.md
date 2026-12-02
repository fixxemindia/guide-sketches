# Serve live temperature and humidity from an ESP32

Sketches from the FIXXEM guide [Serve live temperature and humidity from an ESP32](https://fixxem.com/guides/esp32-dht22-web-dashboard).

## Board

ESP32 DevKit V1 (in Arduino IDE: **Tools › Board › esp32 › DOIT ESP32 DEVKIT V1**)

## Libraries

- The ESP32 core, **esp32 by Espressif Systems**, from the Boards Manager
- DHT sensor library by Adafruit, from the Library Manager
- Adafruit Unified Sensor, installed with the DHT sensor library

The guide names no library versions.

## Wiring

Wire the parts as shown in [Wiring](https://fixxem.com/guides/esp32-dht22-web-dashboard#wiring) before you upload.

## Sketches

Upload them in this order. Each folder opens directly in the Arduino IDE.

| Sketch | Guide section |
| --- | --- |
| [`dht22-dashboard.ino`](dht22-dashboard/dht22-dashboard.ino) | [Upload the sketch](https://fixxem.com/guides/esp32-dht22-web-dashboard#upload-the-sketch) |

## Wi-Fi

Replace `YOUR_WIFI_NAME` and `YOUR_WIFI_PASSWORD` with your 2.4 GHz network's name and password before you upload, and remove them again before you share the sketch.
