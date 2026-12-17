# 🌱 Smart Irrigation System (Arduino Uno)

A small machine that **waters your plant by itself**.

- Soil is **dry** → the pump turns **ON** and gives water 💧
- Soil is **wet enough** → the pump turns **OFF**
- The screen (OLED) shows soil moisture, temperature and humidity
- The buzzer **beeps** when watering starts, and **sounds an alarm** if the water tank is empty

---

## 📁 What is in this folder?

```
smart irrigation/
├── README.md                       ← you are reading this
├── Smart_Irrigation_Report.docx    ← project report (Word)
└── code/
    ├── 01_hardware_test/           ← STEP 1: upload this first (checks your wiring)
    ├── 02_calibrate_soil/          ← STEP 2: upload this second (sets up the soil sensor)
    └── 03_smart_irrigation/        ← STEP 3: the REAL project (upload this last)
```

> **Which one do I upload ("dump") to the Arduino?**
> All three, **one at a time, in order 1 → 2 → 3.**
> The final one that stays on your Arduino is **`03_smart_irrigation`**.

---

## 🧰 1. What you need

| Part | How many | Notes |
|---|---|---|
| Arduino Uno + USB cable | 1 | |
| DHT11 sensor | 1 | Temperature + humidity |
| Soil moisture sensor | 1 | The one with 2 metal prongs and a small board |
| 5V mini water pump | 1 | With a small tube |
| Buzzer | 1 | Active buzzer (beeps by itself when powered) |
| OLED display | 1 | 0.96", 4 pins (GND, VCC, SCL, SDA), I2C |
| Breadboard + jumper wires | – | |

### ⚠️ Three extra small parts you ALSO need (very cheap!)

The Arduino pin is too weak to run a pump directly — **it can damage your Arduino**.
So the pump is switched by a tiny electronic switch (a transistor):

| Part | How many |
|---|---|
| NPN transistor **BC547** (or 2N2222) | 1 |
| Resistor **1 kΩ** | 1 |
| Diode **1N4007** (protects the transistor) | 1 |

> 💡 If you have a **relay module** instead, you can use it — see [Using a relay instead](#-using-a-relay-module-instead).
> Also get a cup/bucket of water and a plant (or a pot of soil).

---

## 🔌 2. How to connect everything

**Connect with the USB cable UNPLUGGED.** Use the breadboard's **red (+) rail for 5V** and **blue (–) rail for GND**.

First: Arduino **5V pin → red rail**, Arduino **GND pin → blue rail**.

### 2.1 OLED display (4 wires)

| OLED pin | Connect to |
|---|---|
| GND | GND rail |
| VCC | 5V rail |
| SCL | Arduino **A5** |
| SDA | Arduino **A4** |

### 2.2 DHT11 sensor

Look at the DHT11: the 3-pin module has labels. (If it is the bare 4-pin one, use pins 1, 2 and 4 — pin 3 stays empty.)

| DHT11 pin | Connect to |
|---|---|
| VCC / + | 5V rail |
| DATA / OUT / S | Arduino **D2** |
| GND / – | GND rail |

### 2.3 Soil moisture sensor

Connect the small board to the prongs with its cable, then:

| Soil sensor pin | Connect to |
|---|---|
| VCC | 5V rail |
| GND | GND rail |
| **AO** (analog out) | Arduino **A0** |
| DO (digital out) | *leave empty* |

### 2.4 Buzzer

| Buzzer pin | Connect to |
|---|---|
| **+** (long leg) | Arduino **D8** |
| **–** (short leg) | GND rail |

### 2.5 Water pump (with transistor) — read slowly 🐢

The BC547 has a flat side and a round side. **Hold it with the flat side facing you and legs pointing down:**

```
   flat side facing you
       ┌─────┐
       │     │
       └─┬─┬─┬┘
         │ │ │
         C B E        (BC547:  Collector – Base – Emitter, left to right)
```

> If your transistor says **2N2222**, the legs may be in a different order (E-B-C). Search "2N2222 pinout" to check. When unsure, use BC547.

| Step | Connection |
|---|---|
| 1 | Pump **red wire (+)** → **5V rail** |
| 2 | Pump **black wire (–)** → transistor **C** (Collector) |
| 3 | Transistor **E** (Emitter) → **GND rail** |
| 4 | Arduino **D9** → **1 kΩ resistor** → transistor **B** (Base) |
| 5 | Diode **1N4007**: **silver stripe side → 5V rail**, other side → the pump black wire (Collector) |

Picture of the pump part:

```
  5V rail ──────┬───────────────┐
                │               │
             [ PUMP ]       diode 1N4007
                │          (stripe towards 5V)
                ├───────────────┘
                │
                C
  D9 ──[1kΩ]──  B   BC547
                E
                │
  GND rail ─────┘
```

### 2.6 Final pin table (check it once more ✅)

| Part | Arduino pin |
|---|---|
| DHT11 DATA | D2 |
| Soil sensor AO | A0 |
| Buzzer (+) | D8 |
| Pump (through transistor base + 1 kΩ) | D9 |
| OLED SDA | A4 |
| OLED SCL | A5 |
| All VCC | 5V |
| All GND | GND |

---

## 💻 3. Set up the software (do this once)

### 3.1 Install Arduino IDE
1. Go to **https://www.arduino.cc/en/software**
2. Download **Arduino IDE** and install it.

### 3.2 Install the 4 libraries
1. Open Arduino IDE.
2. Click **Sketch → Include Library → Manage Libraries…** (or the 📚 icon on the left).
3. Search each name below and click **Install** (if asked "install dependencies?" click **Install all**):

| Search for | Written by |
|---|---|
| `Adafruit SSD1306` | Adafruit |
| `Adafruit GFX Library` | Adafruit |
| `DHT sensor library` | Adafruit |
| `Adafruit Unified Sensor` | Adafruit |

### 3.3 Connect the Arduino
1. Plug the USB cable into the Arduino and your computer.
2. **Tools → Board → Arduino AVR Boards → Arduino Uno**
3. **Tools → Port →** choose the port that says *Arduino Uno* (on Windows `COM3`, `COM4`…; on Linux `/dev/ttyACM0`).

> 🐧 **Linux:** if "Permission denied" on the port, run `sudo usermod -a -G dialout $USER` and log out/in again.

---

## ▶️ 4. Run the code (3 steps)

For each step: **File → Open →** choose the `.ino` file → click the **➜ Upload** button (top-left arrow) → wait for "Done uploading".

### STEP 1 — `code/01_hardware_test/01_hardware_test.ino`
Checks all your wiring. Put the **pump into a cup of water** first!

Open **Tools → Serial Monitor** and set **9600 baud** at the bottom right. You should see/hear:

| What | Good result |
|---|---|
| Buzzer | 2 beeps |
| OLED | Shows "OLED OK", then temperature / humidity / soil |
| Pump | Runs for 2 seconds |
| Serial Monitor | Temperature, humidity and a soil number |

If something does not work, see [Problems?](#-5-problems-read-this-if-something-is-wrong).

### STEP 2 — `code/02_calibrate_soil/02_calibrate_soil.ino`
Teaches the project what "dry" and "wet" mean for **your** sensor.

1. Upload it, open Serial Monitor (9600).
2. **Hold the soil sensor in the air** → write down the number. This is your **DRY** value (example: 850).
3. **Dip the prongs in a glass of water** (only the prongs, not the small board!) → write down the number. This is your **WET** value (example: 400).

### STEP 3 — `code/03_smart_irrigation/03_smart_irrigation.ino` (final project)
1. Open the file and find these two lines near the top:
   ```cpp
   const int SOIL_DRY_VALUE = 850;   // ← put YOUR dry number
   const int SOIL_WET_VALUE = 400;   // ← put YOUR wet number
   ```
2. Replace the numbers with the ones you wrote down in Step 2.
3. Click **Upload**.
4. Put the soil sensor in the plant's soil and the pump in the water tank, with the pump tube pointing at the plant. 🎉

You can now unplug from the computer and power the Arduino with a **phone charger / power bank** (USB).

---

## 🖥️ 5. What you will see on the screen

```
 SMART IRRIGATION
 ----------------
 Soil : 22% DRY
 Temp : 29 C
 Humid: 61 %
 Pump : ON
```

| Buzzer sound | Meaning |
|---|---|
| 2 short beeps | System started |
| 1 beep | Pump started watering |
| 1 short beep | Pump stopped (soil is wet enough) |
| 3 beeps every 5 s | ⚠️ Pump ran 15 s but soil is still dry → **tank empty or pipe blocked** |

How it decides:
- Soil **below 30 %** → pump ON
- Soil **above 60 %** → pump OFF
- After watering it waits **30 seconds** so the water can soak down
- The pump never runs more than **15 seconds** at once (safety)

Want to change these? Edit the numbers at the top of `03_smart_irrigation.ino` (`START_BELOW_PERCENT`, `STOP_ABOVE_PERCENT`, `MAX_PUMP_TIME_MS`, `REST_TIME_MS`).

---

## 🛠️ 6. Problems? Read this if something is wrong

| Problem | Fix |
|---|---|
| Upload fails / no port | Try another USB cable (some only charge). Check Tools → Port. |
| OLED is blank | Swap SDA/SCL wires (SDA→A4, SCL→A5). Check VCC & GND. Try changing `0x3C` to `0x3D` in the code. |
| "DHT11 read error" | Check DATA wire is on **D2**. Check 5V and GND. Wait 2 seconds. |
| Soil % is always 0 or always 100 | You didn't do Step 2. Put your own DRY/WET numbers in the code. |
| Soil number is always ~1023 | Wire to **A0** is loose, or you used the **DO** pin instead of **AO**. |
| Pump never starts | Check transistor legs (C-B-E), the 1 kΩ resistor on D9, and that the soil % is below 30. |
| Pump is always ON | Transistor legs are probably wrong way round. |
| Pump hums but no water | Pump must be **fully under water**; the tube must have no kinks. |
| Arduino restarts when pump starts | Pump takes too much current from USB. Use a **separate 5V supply** for the pump (join its GND with the Arduino GND). |
| Buzzer is silent | You may have a *passive* buzzer — in the code, replace `digitalWrite(BUZZER_PIN, HIGH)` with `tone(BUZZER_PIN, 2000)` and `LOW` with `noTone(BUZZER_PIN)`. |
| Compile error "fatal error: Adafruit_SSD1306.h" | A library is not installed (see 3.2). |

---

## 🔁 Using a relay module instead

If you have a 1-channel relay module instead of the transistor:

| Relay pin | Connect to |
|---|---|
| VCC | 5V |
| GND | GND |
| IN | Arduino **D9** |
| COM | 5V rail |
| NO | Pump red (+) wire |

Pump black (–) wire → GND. Most relay modules turn ON with a **LOW** signal, so in the code change
`const bool PUMP_ON_LEVEL = HIGH;` → `const bool PUMP_ON_LEVEL = LOW;`
(in **both** `01_hardware_test` and `03_smart_irrigation`).

---

## ⚠️ Safety

- Keep **water away from the Arduino, breadboard and OLED**. Only the pump and the soil prongs go in water.
- Never connect the pump straight to an Arduino pin.
- Unplug USB before changing wires.
- The cheap soil sensor's prongs slowly rust. If you leave it in soil for weeks, power it only when measuring (an easy upgrade).

---

## 📚 Extra files
- **Smart_Irrigation_Report.docx** – full project report (introduction, components, circuit, working, results, conclusion).
- Every `.ino` file has comments in simple English explaining each part.

Made for an Arduino Uno college project. Good luck! 🌿
