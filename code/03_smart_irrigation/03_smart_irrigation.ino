/*
  ============================================================
   SMART IRRIGATION SYSTEM  -  MAIN PROGRAM  (upload this last)
  ============================================================
  Board   : Arduino Uno
  Sensors : DHT11 (temperature + humidity), Soil moisture sensor
  Output  : 0.96" OLED (I2C), Buzzer, 5V mini water pump
            (pump is switched through an NPN transistor)

  What it does:
    1. Reads soil moisture, air temperature and air humidity.
    2. Shows everything on the OLED.
    3. If the soil is DRY  -> pump turns ON (+ short beep).
    4. When the soil is WET enough -> pump turns OFF.
    5. Safety: if the pump runs too long and the soil is still dry
       (empty tank / pipe blocked) -> pump stops, buzzer alarm.

  Libraries needed (Sketch > Include Library > Manage Libraries):
    - Adafruit SSD1306
    - Adafruit GFX Library
    - DHT sensor library   (by Adafruit)
    - Adafruit Unified Sensor
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ---------------- PIN CONNECTIONS ----------------
#define DHT_PIN     2     // DHT11 DATA pin
#define SOIL_PIN    A0    // Soil sensor AO (analog out)
#define BUZZER_PIN  8     // Buzzer (+)
#define PUMP_PIN    9     // Goes to transistor base through 1k resistor
// OLED uses I2C: SDA = A4, SCL = A5  (fixed on Arduino Uno)

// ---------------- SETTINGS YOU CAN CHANGE ----------------
// Run the 02_calibrate_soil sketch and put YOUR numbers here:
const int SOIL_DRY_VALUE = 850;   // reading when sensor is in AIR (dry)
const int SOIL_WET_VALUE = 400;   // reading when sensor is in WATER (wet)

const int START_BELOW_PERCENT = 30;  // soil below this %  -> pump ON
const int STOP_ABOVE_PERCENT  = 60;  // soil above this %  -> pump OFF

const unsigned long MAX_PUMP_TIME_MS = 15000UL;  // safety: max 15 s per watering
const unsigned long REST_TIME_MS     = 30000UL;  // wait 30 s after watering (water needs time to soak in)

// Use LOW here if you use a relay module that turns on with LOW signal.
const bool PUMP_ON_LEVEL = HIGH;

// ---------------- OLED + DHT SETUP ----------------
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS  0x3C        // if screen stays blank try 0x3D
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// ---------------- VARIABLES ----------------
bool pumpOn = false;
bool tankWarning = false;           // true when pump ran too long without effect
bool oledOk = false;
unsigned long pumpStartTime = 0;
unsigned long lastPumpStopTime = 0;
bool hasWateredBefore = false;
unsigned long lastReadTime = 0;
float temperatureC = 0;
float humidity = 0;
bool dhtOk = false;
int soilPercent = 0;
int soilRaw = 0;

// ---------------- HELPER FUNCTIONS ----------------
void beep(int times, int ms) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(ms);
    digitalWrite(BUZZER_PIN, LOW);
    if (i < times - 1) delay(ms);
  }
}

void setPump(bool on) {
  pumpOn = on;
  digitalWrite(PUMP_PIN, on ? PUMP_ON_LEVEL : !PUMP_ON_LEVEL);
}

int readSoilRaw() {                  // average of 10 readings = less noise
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SOIL_PIN);
    delay(5);
  }
  return sum / 10;
}

int rawToPercent(int raw) {
  int p = map(raw, SOIL_DRY_VALUE, SOIL_WET_VALUE, 0, 100);
  return constrain(p, 0, 100);
}

void readSensors() {
  soilRaw = readSoilRaw();
  soilPercent = rawToPercent(soilRaw);

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    dhtOk = false;                   // keep the old numbers
  } else {
    dhtOk = true;
    temperatureC = t;
    humidity = h;
  }
}

void drawScreen() {
  if (!oledOk) return;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(10, 0);
  display.println(F("SMART IRRIGATION"));
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display.setCursor(0, 15);
  display.print(F("Soil : "));
  display.print(soilPercent);
  display.print(F("% "));
  if (soilPercent < START_BELOW_PERCENT)      display.print(F("DRY"));
  else if (soilPercent > STOP_ABOVE_PERCENT)  display.print(F("WET"));
  else                                        display.print(F("OK"));

  display.setCursor(0, 27);
  if (dhtOk) {
    display.print(F("Temp : "));
    display.print(temperatureC, 0);
    display.print(F(" C"));
    display.setCursor(0, 39);
    display.print(F("Humid: "));
    display.print(humidity, 0);
    display.print(F(" %"));
  } else {
    display.print(F("DHT11 read error"));
  }

  display.setCursor(0, 52);
  if (tankWarning) {
    display.print(F("!! CHECK WATER TANK"));
  } else {
    display.print(F("Pump : "));
    display.print(pumpOn ? F("ON") : F("OFF"));
  }
  display.display();
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PUMP_PIN, OUTPUT);
  setPump(false);                    // pump OFF at start
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  oledOk = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  if (!oledOk) {
    Serial.println(F("OLED not found - check wires (SDA/SCL)"));
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(10, 20);
    display.println(F("SMART IRRIGATION"));
    display.setCursor(30, 35);
    display.println(F("Starting..."));
    display.display();
  }
  beep(2, 100);                      // 2 beeps = system ready
  delay(2000);                       // DHT11 needs ~1-2 s to warm up
}

// ---------------- MAIN LOOP ----------------
void loop() {
  unsigned long now = millis();

  // Read sensors + update screen every 2 seconds
  if (now - lastReadTime >= 2000) {
    lastReadTime = now;
    readSensors();

    // ---- Pump control ----
    if (!pumpOn) {
      bool restOver = !hasWateredBefore || (now - lastPumpStopTime >= REST_TIME_MS);
      if (soilPercent < START_BELOW_PERCENT && restOver) {
        setPump(true);
        pumpStartTime = now;
        beep(1, 200);                // 1 beep = watering started
      }
    } else {
      if (soilPercent > STOP_ABOVE_PERCENT) {          // soil is wet enough
        setPump(false);
        lastPumpStopTime = now;
        hasWateredBefore = true;
        beep(1, 100);
      } else if (now - pumpStartTime >= MAX_PUMP_TIME_MS) {   // safety stop
        setPump(false);
        lastPumpStopTime = now;
        hasWateredBefore = true;
        if (soilPercent < START_BELOW_PERCENT) tankWarning = true;
      }
    }

    // Clear the warning once soil is no longer dry
    if (tankWarning && soilPercent >= START_BELOW_PERCENT) tankWarning = false;

    drawScreen();

    // Same info on Serial Monitor (9600 baud) - useful for the report
    Serial.print(F("Soil raw=")); Serial.print(soilRaw);
    Serial.print(F(" soil%="));  Serial.print(soilPercent);
    Serial.print(F(" temp="));    Serial.print(temperatureC, 1);
    Serial.print(F("C hum="));    Serial.print(humidity, 0);
    Serial.print(F("% pump="));   Serial.println(pumpOn ? F("ON") : F("OFF"));
  }

  // Alarm: 3 quick beeps every 5 seconds while the tank warning is active
  static unsigned long lastAlarm = 0;
  if (tankWarning && now - lastAlarm >= 5000) {
    lastAlarm = now;
    beep(3, 150);
  }
}
