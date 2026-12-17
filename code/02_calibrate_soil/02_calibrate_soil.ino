/*
  ============================================================
   STEP 2 : SOIL SENSOR CALIBRATION
  ============================================================
  Every soil sensor gives slightly different numbers.
  This sketch shows the raw number so YOU can find:

     SOIL_DRY_VALUE  -> number when sensor is in the AIR / dry soil
     SOIL_WET_VALUE  -> number when sensor is in a glass of WATER

  How to use:
    1. Upload this sketch.
    2. Tools > Serial Monitor (set 9600 baud) - or look at the OLED.
    3. Hold the sensor in the air  -> write down the number (DRY).
    4. Put the sensor tip in water (up to the line, not the electronics!)
       -> write down the number (WET).
    5. Type both numbers into 03_smart_irrigation.ino
       (SOIL_DRY_VALUE and SOIL_WET_VALUE).
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SOIL_PIN A0
Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool oledOk = false;

void setup() {
  Serial.begin(9600);
  oledOk = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}

void loop() {
  long sum = 0;
  for (int i = 0; i < 10; i++) { sum += analogRead(SOIL_PIN); delay(5); }
  int raw = sum / 10;

  Serial.print(F("Soil raw value = "));
  Serial.println(raw);

  if (oledOk) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("SOIL CALIBRATION"));
    display.setTextSize(3);
    display.setCursor(20, 25);
    display.print(raw);
    display.display();
  }
  delay(500);
}
