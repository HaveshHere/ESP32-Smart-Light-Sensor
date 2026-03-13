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