OLED video on ESP8266 (NodeMCU / Wemos D1 mini)

1. Arduino IDE > File > Preferences > Additional Boards Manager URLs:
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
   Then Tools > Board > Boards Manager > install "esp8266".
2. Install the libraries listed in libraries.txt (Library Manager).
3. Tools > Board: "NodeMCU 1.0 (ESP-12E Module)" or "LOLIN(WEMOS) D1 R2 & mini".
   Tools > Flash Size: "4MB (FS:2MB OTA:~1019KB)" works (the video needs ~250 KB).
4. Open ESP8266_OLED_Video.ino and upload.

Wiring:
  OLED SDA -> D2 (GPIO4)
  OLED SCL -> D1 (GPIO5)
  OLED VCC -> 3V3
  OLED GND -> GND

If the screen stays blank: the I2C address may be 0x3C or 0x3D, or your
display may be an SH1106 (switch the #define at the top of the .ino).
If playback looks slow, lower the frame rate when converting the video.
