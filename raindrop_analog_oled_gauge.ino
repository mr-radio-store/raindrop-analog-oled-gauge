/*
raindrop module analog output for graph

Wire Connection
1. Rain Sensor Module	Arduino	Notes
VCC	5V	Power supply
GND	GND	Ground
DO (digital out)	D2 (example)	HIGH when dry, LOW when wet
AO (analog out)	A0 (optional)	Returns analog moisture level

2. I2C OLED OLED 
OLED Pin	Arduino Uno / Mega
VCC	5V
GND	GND
SDA	A4 (Uno) / 20 (Mega)
SCL	A5 (Uno) / 21 (Mega)

*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

#define RAIN_SENSOR_AO_PIN A0
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Analog range
const int MAX_ANALOG = 700;

// Bigger gauge parameters
const int radius = 40;
const int centerX = SCREEN_WIDTH / 2;
const int centerY = SCREEN_HEIGHT - 5;  // shift up a bit for spacing

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED not found"));
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(20, 0);
  display.println("Rain Level Gauge");
  display.display();
  delay(1000);
}

void loop() {
  int rainValue = analogRead(RAIN_SENSOR_AO_PIN);
  int clamped = constrain(rainValue, 0, MAX_ANALOG);

  // Map value to angle (0 = left, MAX_ANALOG = right)
  float angle = map(clamped, 0, MAX_ANALOG, 135, 45);  // 135° to 45°
  float rad = angle * PI / 180.0;

  // Needle end point
  int needleX = centerX + radius * cos(rad);
  int needleY = centerY - radius * sin(rad);

  // Draw gauge
  display.clearDisplay();

  // Arc background
  for (int i = 45; i <= 135; i += 2) {
    float a = i * PI / 180.0;
    int x = centerX + radius * cos(a);
    int y = centerY - radius * sin(a);
    display.drawPixel(x, y, SSD1306_WHITE);
  }

  // Tick marks
  for (int i = 45; i <= 135; i += 15) {
    float a = i * PI / 180.0;
    int x1 = centerX + (radius - 4) * cos(a);
    int y1 = centerY - (radius - 4) * sin(a);
    int x2 = centerX + (radius + 2) * cos(a);
    int y2 = centerY - (radius + 2) * sin(a);
    display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
  }

  // Needle
  display.drawLine(centerX, centerY, needleX, needleY, SSD1306_WHITE);

  // Label
  display.setCursor(5, 5);
  display.print("Rain: ");
  display.print(rainValue);

  display.display();
  delay(200);
}
