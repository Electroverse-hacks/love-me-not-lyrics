// OLED video player for ESP8266 (NodeMCU / Wemos D1 mini)
// Wiring:  OLED SDA -> D2 (GPIO4)
//          OLED SCL -> D1 (GPIO5)
//          OLED VCC -> 3V3
//          OLED GND -> GND
#include <Wire.h>
#include <Adafruit_GFX.h>
#include "VideoFrame.h"

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

// ESP8266 default I2C pins (change here if you wired it differently)
#define I2C_SDA D2   // GPIO4
#define I2C_SCL D1   // GPIO5

// ========================================================
// CHOOSE YOUR OLED TYPE HERE (enable only one!)
// ========================================================
#define USE_SSD1306
//#define USE_SH1106
// ========================================================

#ifdef USE_SSD1306
  #include <Adafruit_SSD1306.h>
  Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
  #define SCREEN_COLOR WHITE
#elif defined(USE_SH1106)
  #include <Adafruit_SH110X.h>
  Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
  #define SCREEN_COLOR SH110X_WHITE
#endif

unsigned long previousMillis = 0;
int currentFrame = 0;

void setup() {
  Serial.begin(115200);

  // The ESP8266 needs its I2C pins set explicitly
  Wire.begin(I2C_SDA, I2C_SCL);

#ifdef USE_SSD1306
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 OLED not found. Check wiring."));
    for (;;) delay(10);          // delay() keeps the ESP8266 watchdog happy
  }
#elif defined(USE_SH1106)
  if (!display.begin(0x3C, true)) {
    Serial.println(F("SH1106 OLED not found. Check wiring."));
    for (;;) delay(10);
  }
#endif

  // 400 kHz is the safe maximum for the ESP8266's software I2C.
  // Set the clock AFTER begin(), because begin() resets it.
  Wire.setClock(400000);

  display.clearDisplay();
  display.display();
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= FRAME_DELAY) {
    previousMillis = currentMillis;

    display.clearDisplay();
    display.drawBitmap(0, 0, video_frames[currentFrame], SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_COLOR);
    display.display();

    currentFrame++;
    if (currentFrame >= TOTAL_FRAMES) currentFrame = 0;
  }
}
