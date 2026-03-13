# 💡 ESP32 Smart Light Sensor

Automatic LED control based on ambient light levels using an LDR sensor with real-time ADC readings displayed on an OLED screen with ESP32.

## 📸 Bright State

![Image](https://github.com/user-attachments/assets/b0523318-97ea-4aab-a774-fa29809710c9)

## 📸 Dark State

![Image](https://github.com/user-attachments/assets/b48a8566-4ad4-4ea0-8005-9bb7d8f06202)

## 🎥 Demo

https://github.com/user-attachments/assets/4e9c90cd-f0c2-4d6a-bb1a-bf103ec321bf


## 🛠️ Hardware Requirements

- ESP32 Development Board
- Photoresistive (LDR) Sensor Module
- LED (any color)
- 220Ω Resistor
- SSD1306 OLED Display (128x64, I2C)
- Breadboard
- Jumper Wires

## 🔌 Wiring Table

### OLED Display (SSD1306)

| OLED Pin | ESP32 Pin |
|----------|-----------|
| VCC      | 3.3V      |
| GND      | GND       |
| SDA      | GPIO 21   |
| SCL      | GPIO 22   |

### LDR Sensor Module

| LDR Pin          | ESP32 Pin   |
|------------------|-------------|
| VCC              | 3.3V        |
| GND              | GND         |
| AO (Analog Out)  | GPIO 4 (D4) |

### LED

| LED Pin          | ESP32 Pin              |
|------------------|------------------------|
| Long leg (+)     | GPIO 2                 |
| Short leg (-)    | GND (via 220Ω resistor)|

> **Tip:** Use the breadboard power rails (red = 3.3V, blue = GND) to share power across all components.

## 📦 Libraries Required

Install these via Arduino IDE → Library Manager:

- `Adafruit SSD1306`
- `Adafruit GFX Library`

## 💻 Code

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

#define LDR_PIN 4
#define LED_PIN 2
#define DARK_THRESHOLD 2500

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  pinMode(LED_PIN, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  display.clearDisplay();
  display.display();
}

void loop() {
  int raw = analogRead(LDR_PIN);
  float voltage = (raw / 4095.0) * 3.3;
  int percent = map(raw, 0, 4095, 0, 100);
  bool isDark = raw > DARK_THRESHOLD;

  digitalWrite(LED_PIN, isDark ? HIGH : LOW);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Row 1 - RAW
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("RAW: ");
  display.println(raw);

  // Row 2 - VOLT
  display.setCursor(0, 16);
  display.print("VOLT: ");
  display.print(voltage, 2);
  display.println("V");

  // Row 3 - STATE
  display.setCursor(0, 32);
  display.println(isDark ? "DARK" : "BRIGHT");

  // Row 4 - LED
  display.setCursor(0, 48);
  display.println(isDark ? "LED: ON" : "LED: OFF");

  display.display();

  delay(200);
}
```

## 🚦 Getting Started

1. Clone this repository.
2. Open the `.ino` file in Arduino IDE.
3. Install the required libraries via Library Manager.
4. Select your ESP32 board under **Tools → Board → ESP32 Dev Module**.
5. Connect your hardware following the wiring table above.
6. Upload the code — the LED will automatically turn on in dark conditions and off in bright light.
