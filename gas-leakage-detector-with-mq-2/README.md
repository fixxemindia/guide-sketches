# Build a gas leakage alarm with an MQ-2 sensor and an Uno R3

Sketches from the FIXXEM guide [Build a gas leakage alarm with an MQ-2 sensor and an Uno R3](https://fixxem.com/guides/gas-leakage-detector-with-mq-2).

## Board

Uno R3 compatible board (in Arduino IDE: **Tools › Board › Arduino AVR Boards › Arduino Uno**)

## Libraries

None: the sketches use only the Arduino core.

The guide names no library versions.

## Wiring

Wire the parts as shown in [Wiring](https://fixxem.com/guides/gas-leakage-detector-with-mq-2#wiring) before you upload.

## Sketches

Upload them in this order. Each folder opens directly in the Arduino IDE.

| Sketch | Guide section |
| --- | --- |
| [`mq2-readings.ino`](mq2-readings/mq2-readings.ino) | [Watch the raw readings](https://fixxem.com/guides/gas-leakage-detector-with-mq-2#watch-the-raw-readings) |
| [`gas-alarm.ino`](gas-alarm/gas-alarm.ino) | [Upload the alarm sketch](https://fixxem.com/guides/gas-leakage-detector-with-mq-2#upload-the-alarm-sketch) |

## Safety

This is a learning project, not a certified gas detector or smoke alarm. Never use it in place of one, and never release gas from an LPG cylinder, a stove or a lighter to test it. The guide explains the safe test.
