# Notice

`distance-oled/distance-oled.ino` starts the display the way Adafruit's `ssd1306_128x64_i2c` example does: `display.begin(SSD1306_SWITCHCAPVCC, address)`, and the message "SSD1306 allocation failed" when it returns false. That example is part of the Adafruit SSD1306 library, written by Limor Fried/Ladyada for Adafruit Industries and released under the BSD licence: https://github.com/adafruit/Adafruit_SSD1306

The Adafruit SSD1306 and Adafruit GFX libraries are not included here; install them from the Arduino IDE's Library Manager under their own licences.
