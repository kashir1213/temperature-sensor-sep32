#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <Wire.h>

const int DHT_1_PIN = 4;
DHT dht_1(DHT_1_PIN, DHT22);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  dht_1.begin();
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
  }
  display.clearDisplay();
  display.display();
}

void loop() {
  static unsigned long lastRead = 0;
  if (millis() - lastRead >= 500) {   // read the sensors twice a second
    lastRead = millis();
    float dht_1_t = dht_1.readTemperature();
    float dht_1_h = dht_1.readHumidity();
    if (isnan(dht_1_t) || isnan(dht_1_h)) {
      Serial.println("DHT 1: read failed. Check the data wire.");
    } else {
      Serial.print("DHT 1: "); Serial.print(dht_1_t); Serial.print(" C, "); Serial.print(dht_1_h); Serial.println(" % humidity");
    }
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("BenchTwin Project 1");
    display.print("Temp: "); display.print(dht_1_t); display.println(" C");
    display.display();
  }
  delay(10);
}