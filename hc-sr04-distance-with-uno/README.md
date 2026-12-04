# Measure distance with an HC-SR04 and an Uno R3

Sketches from the FIXXEM guide [Measure distance with an HC-SR04 and an Uno R3](https://fixxem.com/guides/hc-sr04-distance-with-uno).

## Board

Uno R3 compatible board (in Arduino IDE: **Tools › Board › Arduino AVR Boards › Arduino Uno**)

## Libraries

- `distance.ino` and `parking-alarm.ino`: none; they use only the Arduino core.
- `distance-oled.ino`: Adafruit SSD1306, from the Library Manager, and Adafruit GFX Library, installed with Adafruit SSD1306 as a dependency.

The guide names no library versions.

## Wiring

Wire the parts as shown in [Wiring](https://fixxem.com/guides/hc-sr04-distance-with-uno#wiring) before you upload. The display adds the wires in [Wire the display](https://fixxem.com/guides/hc-sr04-distance-with-uno#wire-the-display), and the alarm adds a buzzer as described in [Make a parking alarm](https://fixxem.com/guides/hc-sr04-distance-with-uno#make-a-parking-alarm).

## Sketches

Upload them in this order. Each folder opens directly in the Arduino IDE.

| Sketch | Guide section |
| --- | --- |
| [`distance.ino`](distance/distance.ino) | [Upload the sketch](https://fixxem.com/guides/hc-sr04-distance-with-uno#upload-the-sketch) |
| [`distance-oled.ino`](distance-oled/distance-oled.ino) | [Upload the display sketch](https://fixxem.com/guides/hc-sr04-distance-with-uno#upload-the-display-sketch) |
| [`parking-alarm.ino`](parking-alarm/parking-alarm.ino) | [Make a parking alarm](https://fixxem.com/guides/hc-sr04-distance-with-uno#make-a-parking-alarm) |

## Notice

See [NOTICE.md](NOTICE.md) for the example `distance-oled.ino` is based on.
