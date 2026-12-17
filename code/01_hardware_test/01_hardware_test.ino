/*
  ============================================================
   STEP 1 : HARDWARE TEST  (upload this FIRST)
  ============================================================
  Checks every part one by one, so you know your wiring is OK
  before running the real project.

  Open Serial Monitor (9600 baud) to see the results.

  Test order:
    1. Buzzer  - you should hear 2 beeps
    2. OLED    - shows "OLED OK"
    3. DHT11   - temperature + humidity are printed
    4. Soil    - raw number is printed
    5. Pump    - runs for 2 seconds (keep the pump in water!)
  Then it repeats the sensor readings forever.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define DHT_PIN    2
#define SOIL_PIN   A0
#define BUZZER_PIN 8
#define PUMP_PIN   9
const bool PUMP_ON_LEVEL = HIGH;   // use LOW for active-LOW relay modules

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT11);

void showOled(const __FlashStringHelper* line1, const __FlashStringHelper* line2) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println(line1);
  display.setCursor(0, 30);
  display.println(line2);
  display.display();
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, !PUMP_ON_LEVEL);
  dht.begin();

  // 1. Buzzer
  Serial.println(F("1) Buzzer test - 2 beeps"));
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(200);
    digitalWrite(BUZZER_PIN, LOW);  delay(200);
  }

  // 2. OLED
  if (display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("2) OLED OK"));
    showOled(F("OLED OK"), F("Testing pump..."));
  } else {
    Serial.println(F("2) OLED NOT FOUND - check SDA(A4) / SCL(A5) / VCC / GND"));
  }

  // 5. Pump (done here once, 2 seconds)
  Serial.println(F("5) Pump test - ON for 2 seconds (keep pump in water!)"));
  digitalWrite(PUMP_PIN, PUMP_ON_LEVEL);
  delay(2000);
  digitalWrite(PUMP_PIN, !PUMP_ON_LEVEL);
  Serial.println(F("   Pump OFF"));
  delay(2000);   // DHT11 warm up
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int soil = analogRead(SOIL_PIN);

  Serial.print(F("3) DHT11: "));
  if (isnan(t) || isnan(h)) Serial.print(F("ERROR (check pin D2 / wiring)"));
  else { Serial.print(t, 1); Serial.print(F(" C, ")); Serial.print(h, 0); Serial.print(F(" %")); }
  Serial.print(F("   |   4) Soil raw: "));
  Serial.println(soil);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);  display.println(F("HARDWARE TEST"));
  display.setCursor(0, 20); display.print(F("Temp : ")); display.print(t, 0); display.println(F(" C"));
  display.setCursor(0, 32); display.print(F("Humid: ")); display.print(h, 0); display.println(F(" %"));
  display.setCursor(0, 44); display.print(F("Soil : ")); display.println(soil);
  display.display();

  delay(2000);
}
